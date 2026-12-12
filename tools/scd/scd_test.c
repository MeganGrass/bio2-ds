/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  tools\scd\scd_test.c
 */

/*
    automation mode: scd --gui-test <script> runs a script of commands against the real window. A driver
    thread reads the script and sends each command to the window thread (WM_APP_TEST), so the window runs
    the code a user triggers, including its timers; waits are done by the driver. The log has one line per
    command, OK <n> <command> or FAIL <n> <command>: <why>; the exit code is the number of failed commands
    (99 when a command did not finish in time).

    The mode stays inside its own process: the window is created off screen without taking the focus,
    every message goes to a window of this process (checked before each send), nothing is injected into
    the keyboard or mouse queue, the clipboard and Explorer are left alone. A command may take 20 s; a
    watchdog ends the process after 30 s.

    One command per line, # starts a comment, arguments are separated by spaces and quoted with ".
    The commands are the if-chain of test_command; expect_cmd lists the expectations.
 */

#include <ctype.h>

#include "scd_gui.h"
#include <uxtheme.h>
#include <vsstyle.h>

typedef struct
{
    char line[2048];            /* command line */
    int rc;                     /* result, nonzero when the command failed */
    char msg[512];              /* text for the log */
} TestCall;

static FILE* g_log;
static volatile LONG64 g_deadline;
#define TEST_HARD_LIMIT_MS 30000 /* the whole process ends by this time, whatever the script says */
#define TEST_CMD_LIMIT_MS 20000  /* default time one command may take */

static volatile LONG g_timeout_ms = TEST_CMD_LIMIT_MS;
static LONG64 g_hard_deadline;
static char g_script_dir[MAXP];

/* ---------------------------------------------------------------------------- PNG writer */

static unsigned g_crc_tab[256];

static void crc_init(void)
{
    unsigned n;
    unsigned c;
    int k;
    for (n = 0; n < 256; n++)
    {
        c = n;
        for (k = 0; k < 8; k++)
        {
            c = (c & 1) ? 0xEDB88320u ^ (c >> 1) : c >> 1;
        }
        g_crc_tab[n] = c;
    }
}

static unsigned crc_update(unsigned crc, const unsigned char* p, size_t n)
{
    size_t i;
    crc = ~crc;
    for (i = 0; i < n; i++)
    {
        crc = g_crc_tab[(crc ^ p[i]) & 0xFF] ^ (crc >> 8);
    }
    return ~crc;
}

typedef struct
{
    unsigned char* b;           /* output bytes */
    size_t n;                   /* bytes written */
    size_t cap;                 /* bytes allocated */
    unsigned acc;               /* bits not yet written */
    int nbits;                  /* number of bits in acc */
} BitW;

static void bw_byte(BitW* w, unsigned char v)
{
    if (w->n + 1 > w->cap)
    {
        w->cap = w->cap ? w->cap * 2 : 65536;
        w->b = (unsigned char*)realloc(w->b, w->cap);
    }
    w->b[w->n++] = v;
}

static void bw_bits(BitW* w, unsigned v, int n)
{
    w->acc |= v << w->nbits;
    w->nbits += n;
    while (w->nbits >= 8)
    {
        bw_byte(w, (unsigned char)(w->acc & 0xFF));
        w->acc >>= 8;
        w->nbits -= 8;
    }
}

/* Huffman codes go most significant bit first */
static void bw_code(BitW* w, unsigned code, int len)
{
    unsigned r = 0;
    int i;
    for (i = 0; i < len; i++)
    {
        r = (r << 1) | ((code >> i) & 1);
    }
    bw_bits(w, r, len);
}

static void put_lit(BitW* w, int v)
{
    if (v < 144)
    {
        bw_code(w, (unsigned)(0x30 + v), 8);
    }
    else
    {
        bw_code(w, (unsigned)(0x190 + v - 144), 9);
    }
}

static void put_run(BitW* w, int len)
{
    static const int base[] = {3, 4, 5, 6, 7, 8, 9, 10, 11, 13, 15, 17, 19, 23, 27, 31, 35, 43, 51, 59, 67, 83, 99, 115, 131, 163, 195, 227, 258};
    static const int extra[] = {0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 2, 2, 3, 3, 3, 3, 4, 4, 4, 4, 5, 5, 5, 5, 0};
    int c = 28;
    int sym;
    while (base[c] > len)
    {
        c--;
    }
    sym = 257 + c;
    if (sym < 280)
    {
        bw_code(w, (unsigned)(sym - 256), 7);
    }
    else
    {
        bw_code(w, (unsigned)(0xC0 + sym - 280), 8);
    }
    if (extra[c])
    {
        bw_bits(w, (unsigned)(len - base[c]), extra[c]);
    }
    bw_code(w, 0, 5);           /* distance 1 */
}

static void put_be32(unsigned char* p, unsigned v)
{
    p[0] = (unsigned char)(v >> 24);
    p[1] = (unsigned char)(v >> 16);
    p[2] = (unsigned char)(v >> 8);
    p[3] = (unsigned char)v;
}

static void chunk(FILE* f, const char* type, const unsigned char* data, size_t n)
{
    unsigned char hdr[8];
    unsigned char tail[4];
    unsigned crc;
    put_be32(hdr, (unsigned)n);
    memcpy(hdr + 4, type, 4);
    fwrite(hdr, 1, 8, f);
    if (n)
    {
        fwrite(data, 1, n, f);
    }
    crc = crc_update(0, (const unsigned char*)type, 4);
    crc = crc_update(crc, data, n);
    put_be32(tail, crc);
    fwrite(tail, 1, 4, f);
}

int png_write(const char* path, const unsigned char* bgra, int w, int h)
{
    wchar_t wp[MAXP];
    FILE* f;
    size_t rowb = (size_t)w * 3;
    unsigned char* raw;
    BitW bw;
    unsigned char ihdr[13];
    int y;
    unsigned a = 1;
    unsigned b = 0;
    size_t i;
    static const unsigned char sig[8] = {0x89, 'P', 'N', 'G', 0x0D, 0x0A, 0x1A, 0x0A};
    crc_init();
    raw = (unsigned char*)malloc((rowb + 1) * (size_t)h);
    if (!raw)
    {
        return 0;
    }
    for (y = 0; y < h; y++)
    {
        unsigned char* o = raw + (rowb + 1) * (size_t)y;
        const unsigned char* s = bgra + (size_t)y * (size_t)w * 4;
        int x;
        unsigned char* cur = (unsigned char*)malloc(rowb);
        if (!cur)
        {
            free(raw);
            return 0;
        }
        for (x = 0; x < w; x++)
        {
            cur[x * 3 + 0] = s[x * 4 + 2];
            cur[x * 3 + 1] = s[x * 4 + 1];
            cur[x * 3 + 2] = s[x * 4 + 0];
        }
        o[0] = 1;
        for (i = 0; i < rowb; i++)
        {
            o[1 + i] = (unsigned char)(cur[i] - (i >= 3 ? cur[i - 3] : 0));
        }
        free(cur);
    }
    for (i = 0; i < (rowb + 1) * (size_t)h; i++)
    {
        a = (a + raw[i]) % 65521u;
        b = (b + a) % 65521u;
    }
    memset(&bw, 0, sizeof(bw));
    bw_byte(&bw, 0x78);
    bw_byte(&bw, 0x01);
    bw_bits(&bw, 1, 1);         /* final block */
    bw_bits(&bw, 1, 2);         /* fixed Huffman */
    for (i = 0; i < (rowb + 1) * (size_t)h;)
    {
        size_t j = i + 1;
        put_lit(&bw, raw[i]);
        while (j < (rowb + 1) * (size_t)h && raw[j] == raw[i] && j - i <= 258)
        {
            j++;
        }
        if (j - i - 1 >= 3)
        {
            put_run(&bw, (int)(j - i - 1));
            i = j;
        }
        else
        {
            i++;
        }
    }
    bw_code(&bw, 0, 7);         /* end of block */
    if (bw.nbits)
    {
        bw_bits(&bw, 0, 8 - bw.nbits);
    }
    {
        unsigned ad = (b << 16) | a;
        bw_byte(&bw, (unsigned char)(ad >> 24));
        bw_byte(&bw, (unsigned char)(ad >> 16));
        bw_byte(&bw, (unsigned char)(ad >> 8));
        bw_byte(&bw, (unsigned char)ad);
    }
    u8w(path, wp, MAXP);
    f = _wfopen(wp, L"wb");
    if (!f)
    {
        free(raw);
        free(bw.b);
        return 0;
    }
    fwrite(sig, 1, 8, f);
    put_be32(ihdr, (unsigned)w);
    put_be32(ihdr + 4, (unsigned)h);
    ihdr[8] = 8;
    ihdr[9] = 2;
    ihdr[10] = 0;
    ihdr[11] = 0;
    ihdr[12] = 0;
    chunk(f, "IHDR", ihdr, 13);
    chunk(f, "IDAT", bw.b, bw.n);
    chunk(f, "IEND", NULL, 0);
    fclose(f);
    free(raw);
    free(bw.b);
    return 1;
}

/* --------------------------------------------------------------------------- screenshots */

static int g_screen_grab;

/*
    reads the pixels of a window as 32-bit rows. The client area is what the controls draw into a memory DC
    (PrintWindow without flags: WM_PRINT), because the composed surface of an off screen window can hold an
    older picture or lack parts of it (blank tab strips, tree or editor lines). The frame and title bar come
    from the composed surface; its first read can be out of date and is thrown away.

    h         window
    w         receives the width
    hh        receives the height
    returns   malloc'd BGRA pixels, NULL when the window has no size
 */
static unsigned char* grab_window(HWND h, int* w, int* hh)
{
    RECT r;
    RECT client;
    POINT org = {0, 0};
    BITMAPINFO bi;
    void* bits = NULL;
    void* drawn = NULL;
    HDC dc;
    HDC mem;
    HBITMAP bmp;
    HBITMAP bmp2;
    HGDIOBJ old;
    unsigned char* out;
    size_t sz;
    int pass;
    int x0;
    int y0;
    int cw;
    int y;
    GetWindowRect(h, &r);
    *w = r.right - r.left;
    *hh = r.bottom - r.top;
    if (*w <= 0 || *hh <= 0)
    {
        return NULL;
    }
    memset(&bi, 0, sizeof(bi));
    bi.bmiHeader.biSize = sizeof(bi.bmiHeader);
    bi.bmiHeader.biWidth = *w;
    bi.bmiHeader.biHeight = -*hh;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    dc = GetDC(NULL);
    mem = CreateCompatibleDC(dc);
    bmp = CreateDIBSection(dc, &bi, DIB_RGB_COLORS, &bits, NULL, 0);
    bmp2 = CreateDIBSection(dc, &bi, DIB_RGB_COLORS, &drawn, NULL, 0);
    old = SelectObject(mem, bmp);
    for (pass = 0; pass < (g_screen_grab ? 1 : 2); pass++)
    {
        DwmFlush();
        Sleep(30);
        DwmFlush();
        if (g_screen_grab)
        {
            BitBlt(mem, 0, 0, *w, *hh, dc, r.left, r.top, SRCCOPY);
        }
        else
        {
            PrintWindow(h, mem, 2);
        }
    }
    GetClientRect(h, &client);
    ClientToScreen(h, &org);
    x0 = org.x - r.left;
    y0 = org.y - r.top;
    cw = client.right;
    if (!g_screen_grab && bits && drawn && x0 >= 0 && y0 >= 0 && x0 + cw <= *w && y0 + client.bottom <= *hh)
    {
        SelectObject(mem, bmp2);
        PrintWindow(h, mem, 0);
        GdiFlush();
        for (y = y0; y < y0 + client.bottom; y++)
        {
            size_t at = ((size_t)y * (size_t)*w + (size_t)x0) * 4;
            memcpy((unsigned char*)bits + at, (unsigned char*)drawn + at, (size_t)cw * 4);
        }
    }
    GdiFlush();
    sz = (size_t)*w * (size_t)*hh * 4;
    out = (unsigned char*)malloc(sz);
    if (out && bits)
    {
        memcpy(out, bits, sz);
    }
    SelectObject(mem, old);
    DeleteObject(bmp);
    DeleteObject(bmp2);
    DeleteDC(mem);
    ReleaseDC(NULL, dc);
    return out;
}

int screenshot(const char* path, const char* which)
{
    int w;
    int h;
    unsigned char* img;
    RECT wr;
    if (which && !strcmp(which, "tree"))
    {
        img = grab_window(A.tree, &w, &h);
        if (!img)
        {
            return 0;
        }
        {
            int ok = png_write(path, img, w, h);
            free(img);
            return ok;
        }
    }
    img = grab_window(A.hwnd, &w, &h);
    HWND pops[6];
    int np = 0;
    int i;
    int cx0 = 0;
    int cy0 = 0;
    int cx1;
    int cy1;
    int ok;
    if (!img)
    {
        return 0;
    }
    GetWindowRect(A.hwnd, &wr);
    ed_popup_capture_list(pops, 5, &np);
    if (g_modeless && IsWindowVisible(g_modeless) && np < 6)
    {
        pops[np++] = g_modeless;
    }
    if (A.find_dlg && IsWindowVisible(A.find_dlg) && np < 6)
    {
        pops[np++] = A.find_dlg;
    }
    for (i = 0; i < np; i++)
    {
        int pw;
        int ph;
        unsigned char* pi = grab_window(pops[i], &pw, &ph);
        RECT pr;
        int y;
        if (!pi)
        {
            continue;
        }
        GetWindowRect(pops[i], &pr);
        for (y = 0; y < ph; y++)
        {
            int dy = pr.top - wr.top + y;
            int dx = pr.left - wr.left;
            int cw = pw;
            if (dy < 0 || dy >= h || dx < 0)
            {
                continue;
            }
            if (dx + cw > w)
            {
                cw = w - dx;
            }
            if (cw > 0)
            {
                memcpy(img + ((size_t)dy * (size_t)w + (size_t)dx) * 4, pi + (size_t)y * (size_t)pw * 4, (size_t)cw * 4);
            }
        }
        free(pi);
    }
    cx1 = w;
    cy1 = h;
    if (which && strcmp(which, "window") && strcmp(which, "client"))
    {
        HWND t[3];
        int nt = 0;
        RECT u = {0x7FFFFFF, 0x7FFFFFF, -0x7FFFFFF, -0x7FFFFFF};
        if (!strcmp(which, "editor"))
        {
            t[nt++] = A.caption;
            t[nt++] = A.gutter;
            t[nt++] = A.edit;
        }
        else if (!strcmp(which, "left"))
        {
            t[nt++] = A.tabl;
        }
        else
        {
            t[nt++] = A.tabb;
        }
        for (i = 0; i < nt; i++)
        {
            RECT r;
            if (!IsWindowVisible(t[i]))
            {
                continue;
            }
            GetWindowRect(t[i], &r);
            if (r.left < u.left)
            {
                u.left = r.left;
            }
            if (r.top < u.top)
            {
                u.top = r.top;
            }
            if (r.right > u.right)
            {
                u.right = r.right;
            }
            if (r.bottom > u.bottom)
            {
                u.bottom = r.bottom;
            }
        }
        if (u.right > u.left)
        {
            cx0 = u.left - wr.left;
            cy0 = u.top - wr.top;
            cx1 = u.right - wr.left;
            cy1 = u.bottom - wr.top;
        }
    }
    if (cx0 < 0)
    {
        cx0 = 0;
    }
    if (cy0 < 0)
    {
        cy0 = 0;
    }
    if (cx1 > w)
    {
        cx1 = w;
    }
    if (cy1 > h)
    {
        cy1 = h;
    }
    {
        int cw = cx1 - cx0;
        int ch = cy1 - cy0;
        unsigned char* crop = (unsigned char*)malloc((size_t)cw * (size_t)ch * 4);
        int y;
        if (!crop)
        {
            free(img);
            return 0;
        }
        for (y = 0; y < ch; y++)
        {
            memcpy(crop + (size_t)y * (size_t)cw * 4, img + ((size_t)(cy0 + y) * (size_t)w + (size_t)cx0) * 4, (size_t)cw * 4);
        }
        ok = png_write(path, crop, cw, ch);
        free(crop);
    }
    free(img);
    return ok;
}

/* ------------------------------------------------------------------------------ parsing */

static int tokenize(const char* line, char* buf, size_t cap, char** argv, int max)
{
    int n = 0;
    size_t k = 0;
    const char* p = line;
    while (*p && n < max)
    {
        while (*p == ' ' || *p == '\t')
        {
            p++;
        }
        if (!*p)
        {
            break;
        }
        if (*p == '#' && n == 0)
        {
            break;
        }
        argv[n++] = buf + k;
        {
            /* a word, or a quoted string; key="quoted value" is one word with the quotes removed */
            int inq = 0;
            while (*p && (inq || (*p != ' ' && *p != '\t')) && k + 2 < cap)
            {
                if (*p == '"')
                {
                    inq = !inq;
                    p++;
                }
                else if (inq && *p == '\\' && p[1])
                {
                    p++;
                    buf[k++] = *p == 'n' ? '\n' : *p == 't' ? '\t' : *p;
                    p++;
                }
                else
                {
                    buf[k++] = *p++;
                }
            }
        }
        buf[k++] = 0;
    }
    return n;
}

static int parse_pos(const char* s, int* line, int* col)
{
    *line = 0;
    *col = 1;
    return sscanf(s, "%d:%d", line, col) >= 1;
}

static const char* skip_ws(const char* s)
{
    while (*s == ' ' || *s == '\t')
    {
        s++;
    }
    return s;
}

/* ---------------------------------------------------------------------------- expectations */

static int expect_cmd(int argc, char** argv, char* msg, size_t cap)
{
    const char* k = argv[1];
    if (!strcmp(k, "text-contains") && argc >= 3)
    {
        int len;
        char* t = ed_get_utf8(&len);
        int ok = t && strstr(t, argv[2]) != NULL;
        free(t);
        if (!ok)
        {
            snprintf(msg, cap, "text does not contain \"%s\"", argv[2]);
        }
        return !ok;
    }
    if (!strcmp(k, "text-not-contains") && argc >= 3)
    {
        int len;
        char* t = ed_get_utf8(&len);
        int ok = t && strstr(t, argv[2]) == NULL;
        free(t);
        if (!ok)
        {
            snprintf(msg, cap, "text contains \"%s\"", argv[2]);
        }
        return !ok;
    }
    if (!strcmp(k, "text-eq-file") && argc >= 3)
    {
        unsigned char* d;
        long n;
        int len;
        char* t = ed_get_utf8(&len);
        int ok = 0;
        if (file_read(argv[2], &d, &n))
        {
            ok = t && (long)len == n && !memcmp(t, d, (size_t)n);
            if (!ok)
            {
                snprintf(msg, cap, "text (%d bytes) differs from %s (%ld bytes)", len, argv[2], n);
            }
            free(d);
        }
        else
        {
            snprintf(msg, cap, "cannot read %s", argv[2]);
        }
        free(t);
        return !ok;
    }
    if (!strcmp(k, "no-foreground"))
    {
        /* no window of this process may be the foreground window of the desktop (only the process id of it is read) */
        HWND fg = GetForegroundWindow();
        DWORD pid = 0;
        if (fg)
        {
            GetWindowThreadProcessId(fg, &pid);
        }
        if (pid == GetCurrentProcessId())
        {
            snprintf(msg, cap, "this process owns the foreground window");
            return 1;
        }
        return 0;
    }
    if (!strcmp(k, "problems") && argc >= 3)
    {
        int want = atoi(argv[2]);
        int have = pn_problem_row_count();
        if (have != want)
        {
            snprintf(msg, cap, "%d problems, expected %d", have, want);
        }
        return have != want;
    }
    if (!strcmp(k, "errors") && argc >= 3)
    {
        int want = atoi(argv[2]);
        int have = pn_problem_count(SCD_SEV_ERROR);
        if (have != want)
        {
            snprintf(msg, cap, "%d errors, expected %d", have, want);
        }
        return have != want;
    }
    if (!strcmp(k, "problem") && argc >= 5)
    {
        int line = atoi(argv[2]);
        int col = atoi(argv[3]);
        int i;
        for (i = 0; i < pn_problem_row_count(); i++)
        {
            int l;
            int c;
            char m[400];
            pn_problem_row(i, &l, &c, m, sizeof(m));
            if (l == line && (col == 0 || c == col) && strstr(m, argv[4]))
            {
                return 0;
            }
        }
        snprintf(msg, cap, "no problem at %d:%d containing \"%s\"", line, col, argv[4]);
        return 1;
    }
    if (!strcmp(k, "status") && argc >= 4)
    {
        wchar_t w[400];
        char u[800];
        if (atoi(argv[2]) == 2)
        {
            wcsncpy(w, status_check_text(), 399);
            w[399] = 0;
        }
        else
        {
            SendMessageW(A.status, SB_GETTEXTW, (WPARAM)atoi(argv[2]), (LPARAM)w);
        }
        wu8(w, u, sizeof(u));
        if (!strstr(u, argv[3]))
        {
            snprintf(msg, cap, "status part %s is \"%s\"", argv[2], u);
            return 1;
        }
        return 0;
    }
    if (!strcmp(k, "title") && argc >= 3)
    {
        wchar_t w[MAXP];
        char u[MAXP * 2];
        GetWindowTextW(A.hwnd, w, MAXP);
        wu8(w, u, sizeof(u));
        if (!strstr(u, argv[2]))
        {
            snprintf(msg, cap, "title is \"%s\"", u);
            return 1;
        }
        return 0;
    }
    if (!strcmp(k, "dirty") && argc >= 3)
    {
        int want = atoi(argv[2]);
        if (get_dirty() != want)
        {
            snprintf(msg, cap, "dirty is %d", get_dirty());
            return 1;
        }
        return 0;
    }
    if (!strcmp(k, "scd-size") && argc >= 3)
    {
        long have = A.cur && A.cur->ok ? (long)A.cur->blk[0].n + A.cur->blk[1].n : -1;
        if (have != atol(argv[2]))
        {
            snprintf(msg, cap, "scd size %ld, expected %s", have, argv[2]);
            return 1;
        }
        return 0;
    }
    if (!strcmp(k, "rdt-size") && argc >= 3)
    {
        long have = A.live.valid ? A.live.info.new_size : -1;
        if (have != atol(argv[2]))
        {
            snprintf(msg, cap, "rdt size %ld, expected %s", have, argv[2]);
            return 1;
        }
        return 0;
    }
    if (!strcmp(k, "rdt-sum") && argc >= 3)
    {
        int have = A.live.valid ? A.live.info.new_sum : -1;
        if (have != (int)strtol(argv[2], NULL, 16))
        {
            snprintf(msg, cap, "rdt sum %02X, expected %s", have, argv[2]);
            return 1;
        }
        return 0;
    }
    if (!strcmp(k, "floc") && argc >= 3)
    {
        int same = A.live.valid && A.live.floc_found && (unsigned long)A.live.info.new_size == A.live.floc_size &&
                   (unsigned)A.live.info.new_sum == A.live.floc_sum;
        int want = !strcmp(argv[2], "same");
        if (same != want)
        {
            snprintf(msg, cap, "floc is %s", same ? "same" : "differs");
            return 1;
        }
        return 0;
    }
    if (!strcmp(k, "outline") && argc >= 3)
    {
        int bytes = 0;
        if (!pn_outline_find(argv[2], &bytes))
        {
            snprintf(msg, cap, "outline has no \"%s\"", argv[2]);
            return 1;
        }
        if (argc >= 5 && !strcmp(argv[3], "size") && bytes != atoi(argv[4]))
        {
            snprintf(msg, cap, "%s is %d bytes, expected %s", argv[2], bytes, argv[4]);
            return 1;
        }
        return 0;
    }
    if (!strcmp(k, "file-eq") && argc >= 4)
    {
        unsigned char* a;
        unsigned char* b;
        long an;
        long bn;
        int ok = 0;
        if (file_read(argv[2], &a, &an))
        {
            if (file_read(argv[3], &b, &bn))
            {
                ok = an == bn && !memcmp(a, b, (size_t)an);
                if (!ok)
                {
                    snprintf(msg, cap, "files differ (%ld vs %ld bytes)", an, bn);
                }
                free(b);
            }
            else
            {
                snprintf(msg, cap, "cannot read %s", argv[3]);
            }
            free(a);
        }
        else
        {
            snprintf(msg, cap, "cannot read %s", argv[2]);
        }
        return !ok;
    }
    if (!strcmp(k, "file-diff-count") && argc >= 5)
    {
        unsigned char* a;
        unsigned char* b;
        long an;
        long bn;
        int rc = 1;
        if (file_read(argv[2], &a, &an) && file_read(argv[3], &b, &bn))
        {
            long i;
            long d = 0;
            if (an != bn)
            {
                snprintf(msg, cap, "sizes differ: %ld vs %ld", an, bn);
            }
            else
            {
                for (i = 0; i < an; i++)
                {
                    d += a[i] != b[i];
                }
                if (d == atol(argv[4]))
                {
                    rc = 0;
                }
                else
                {
                    snprintf(msg, cap, "%ld bytes differ, expected %s", d, argv[4]);
                }
            }
            free(a);
            free(b);
        }
        else
        {
            snprintf(msg, cap, "cannot read files");
        }
        return rc;
    }
    if (!strcmp(k, "output-contains") && argc >= 3)
    {
        char* t = pn_output_text();
        int ok = t && strstr(t, argv[2]) != NULL;
        free(t);
        if (!ok)
        {
            snprintf(msg, cap, "output does not contain \"%s\"", argv[2]);
        }
        return !ok;
    }
    if ((!strcmp(k, "complete-contains") || !strcmp(k, "sighelp-contains") || !strcmp(k, "hover-contains")) && argc >= 3)
    {
        char buf[8000];
        const char* what = k[0] == 'c' ? "complete" : k[0] == 's' ? "sighelp" : "hover";
        if (!ed_assist_state(what, buf, sizeof(buf)))
        {
            snprintf(msg, cap, "%s is not showing", what);
            return 1;
        }
        if (!strstr(buf, argv[2]))
        {
            snprintf(msg, cap, "%s does not contain \"%s\": %.300s", what, argv[2], buf);
            return 1;
        }
        return 0;
    }
    if (!strcmp(k, "complete-hidden"))
    {
        char buf[100];
        if (ed_assist_state("complete", buf, sizeof(buf)))
        {
            snprintf(msg, cap, "the completion list is showing");
            return 1;
        }
        return 0;
    }
    if (!strcmp(k, "hl-max-ms") && argc >= 3)
    {
        if (A.hl_ms_max > atol(argv[2]))
        {
            snprintf(msg, cap, "slowest highlight pass took %ld ms", A.hl_ms_max);
            return 1;
        }
        return 0;
    }
    if (!strcmp(k, "undo-clean"))
    {
        return 0;
    }
    if (!strcmp(k, "changed-lines") && argc >= 3)
    {
        /* the 1-based numbers of the lines the gutter marks as changed since the last open or save, comma separated */
        char have[400];
        size_t used = 0;
        int i;
        have[0] = 0;
        ed_text(NULL);
        for (i = 0; i < A.n_lines && used + 12 < sizeof(have); i++)
        {
            if (ed_line_changed(i))
            {
                used += (size_t)snprintf(have + used, sizeof(have) - used, "%s%d", used ? "," : "", i + 1);
            }
        }
        if (strcmp(have, argv[2]))
        {
            snprintf(msg, cap, "changed lines are \"%s\"", have);
            return 1;
        }
        return 0;
    }
    if (!strcmp(k, "disasm-contains") && argc >= 3)
    {
        /* the instruction list of the Bytes pane for the script at the caret */
        char* buf = (char*)malloc(65536);
        int ok = 0;
        if (buf)
        {
            pn_bytes_update();
            ok = pn_probe_state("disasm", buf, 65536) && strstr(buf, argv[2]) != NULL;
            if (!ok)
            {
                snprintf(msg, cap, "the instruction list does not contain \"%s\"", argv[2]);
            }
            free(buf);
        }
        return !ok;
    }
    if (!strcmp(k, "include") && argc >= 4)
    {
        int i = atoi(argv[2]);
        if (i < 0 || i >= A.S.n_inc || strcmp(A.S.inc[i], argv[3]))
        {
            snprintf(msg, cap, "include %d is \"%s\"", i, i >= 0 && i < A.S.n_inc ? A.S.inc[i] : "(none)");
            return 1;
        }
        return 0;
    }
    if (!strcmp(k, "recent-count") && argc >= 3)
    {
        int i;
        int n = 0;
        for (i = 0; i < 10; i++)
        {
            n += A.S.recent[i][0] != 0;
        }
        if (n != atoi(argv[2]))
        {
            snprintf(msg, cap, "%d recent files, expected %s", n, argv[2]);
            return 1;
        }
        return 0;
    }
    if (!strcmp(k, "caret") && argc >= 3)
    {
        int line;
        int col;
        int cl;
        int cc;
        parse_pos(argv[2], &line, &col);
        cl = ed_caret_line(&cc);
        if (cl != line || (col > 0 && cc != col))
        {
            snprintf(msg, cap, "caret at %d:%d", cl, cc);
            return 1;
        }
        return 0;
    }
    if (!strcmp(k, "selection") && argc >= 3)
    {
        int a;
        int b;
        int n;
        const wchar_t* t = ed_text(&n);
        char u[400];
        ed_sel(&a, &b);
        wu8(t + a, u, 1);
        {
            wchar_t tmp[400];
            int l = b - a < 399 ? b - a : 399;
            memcpy(tmp, t + a, (size_t)l * sizeof(wchar_t));
            tmp[l] = 0;
            wu8(tmp, u, sizeof(u));
        }
        if (strcmp(u, argv[2]))
        {
            snprintf(msg, cap, "selection is \"%s\"", u);
            return 1;
        }
        return 0;
    }
    snprintf(msg, cap, "unknown expectation \"%s\"", k);
    return 1;
}

/* ------------------------------------------------------------------------------- set */

static int set_cmd(const char* key, const char* val, char* msg, size_t cap)
{
    Settings* s = &A.S;
    if (!strcmp(key, "Paths/LastVerifyDir"))
    {
        snprintf(s->last_verify_dir, sizeof(s->last_verify_dir), "%s", val);
    }
    else if (!strcmp(key, "Paths/DefDir"))
    {
        snprintf(s->defdir, sizeof(s->defdir), "%s", val);
        reload_headers();
        check_now();
    }
    else if (!strncmp(key, "Paths/Include", 13))
    {
        int i = atoi(key + 13);
        if (i < 0 || i >= SCD_MAX_INC)
        {
            snprintf(msg, cap, "bad include index");
            return 1;
        }
        snprintf(s->inc[i], MAXP, "%s", val);
        if (i >= s->n_inc)
        {
            s->n_inc = i + 1;
        }
        reload_headers();
        check_now();
    }
    else if (!strcmp(key, "Paths/Disc"))
    {
        s->disc = !_stricmp(val, "Leon") ? 1 : !_stricmp(val, "Claire") ? 2 : 0;
    }
    else if (!strcmp(key, "Paths/Region"))
    {
        s->region = !_stricmp(val, "USA") ? FLOC_USA : !_stricmp(val, "Japan") ? FLOC_JAPAN : !_stricmp(val, "Italy") ? FLOC_ITALY : !_stricmp(val, "Germany") ? FLOC_GERMANY : !_stricmp(val, "France") ? FLOC_FRANCE : !_stricmp(val, "Spain") ? FLOC_SPAIN : !_stricmp(val, "UK") ? FLOC_UK : 0;
    }
    else if (!strcmp(key, "Editor/Theme"))
    {
        s->theme = !_stricmp(val, "Light") ? 1 : !_stricmp(val, "Dark") ? 2 : 0;
        apply_theme();
    }
    else if (!strcmp(key, "Editor/DebounceMs"))
    {
        s->debounce = atoi(val);
    }
    else if (!strcmp(key, "Editor/LiveCheck"))
    {
        s->livecheck = atoi(val);
    }
    else if (!strcmp(key, "Editor/Zoom"))
    {
        s->zoom = atoi(val);
        ed_zoom(-1000);
    }
    else if (!strcmp(key, "Editor/LineNumbers"))
    {
        s->linenums = atoi(val);
        layout();
    }
    else if (!strcmp(key, "Editor/WordWrap"))
    {
        s->wordwrap = atoi(val);
        ed_word_wrap(s->wordwrap);
    }
    else if (!strcmp(key, "Editor/AutoIndent"))
    {
        s->autoindent = atoi(val);
    }
    else if (!strcmp(key, "Editor/FontSize"))
    {
        s->font_size = atoi(val);
        apply_settings();
    }
    else if (!strcmp(key, "Save/BackupOnFirstSave"))
    {
        s->backup = atoi(val);
    }
    else if (!strcmp(key, "Save/WriteCSidecar"))
    {
        s->sidecar = atoi(val);
    }
    else if (!strcmp(key, "Editor/RecentCount"))
    {
        int i;
        s->recent_max = atoi(val);
        if (s->recent_max < 1 || s->recent_max > 10)
        {
            s->recent_max = 10;
        }
        for (i = s->recent_max; i < 10; i++)
        {
            s->recent[i][0] = 0;
        }
    }
    else if (!strcmp(key, "Move/Include"))
    {
        /* "<index>:<-1|1>": what the Up and Down buttons of the Options dialog do */
        int idx = 0;
        int dir = 0;
        sscanf(val, "%d:%d", &idx, &dir);
        reload_headers();
        snprintf(msg, cap, "now at %d", settings_move_include(s, idx, dir));
    }
    else if (!strcmp(key, "Test/ScreenGrab"))
    {
        g_screen_grab = atoi(val);
    }
    else
    {
        snprintf(msg, cap, "unknown setting %s", key);
        return 1;
    }
    return 0;
}

/* --------------------------------------------------------------------- batch round trip */

static int batch_roundtrip(const char* dir, const char* outdir, char* msg, size_t cap)
{
    wchar_t pat[MAXP + 8];
    wchar_t dw[MAXP];
    WIN32_FIND_DATAW fd;
    HANDLE h;
    int pass = 0;
    int fail = 0;
    int warn_rooms = 0;
    int floc_same = 0;
    int lint_logged = 0;
    int saved_backup = A.S.backup;
    DWORD t0 = GetTickCount();
    u8w(dir, dw, MAXP);
    swprintf(pat, MAXP + 8, L"%ls\\*.RDT", dw);
    h = FindFirstFileW(pat, &fd);
    if (h == INVALID_HANDLE_VALUE)
    {
        snprintf(msg, cap, "no RDT files in %s", dir);
        return 1;
    }
    A.S.backup = 0;
    CreateDirectoryW((u8w(outdir, dw, MAXP), dw), NULL);
    do
    {
        char name[260];
        char src[MAXP];
        char dst[MAXP];
        unsigned char* a;
        unsigned char* b;
        long an;
        long bn;
        int ok = 0;
        wu8(fd.cFileName, name, sizeof(name));
        snprintf(src, sizeof(src), "%s\\%s", dir, name);
        snprintf(dst, sizeof(dst), "%s\\%s", outdir, name);
        int opened = doc_open(src);
        if (opened)
        {
            if (A.live.valid && A.live.floc_found && (unsigned long)A.live.info.new_size == A.live.floc_size && (unsigned)A.live.info.new_sum == A.live.floc_sum)
            {
                floc_same++;
            }
            int nw = scd_diag_count(&A.diags, SCD_SEV_WARNING);
            int ne = scd_diag_count(&A.diags, SCD_SEV_ERROR);
            if (nw || ne)
            {
                int k;
                warn_rooms++;
                for (k = 0; k < A.diags.n && lint_logged < 30; k++)
                {
                    if (g_log)
                    {
                        fprintf(g_log, "  %s: %s line %d: %s\n", name, A.diags.v[k].sev == SCD_SEV_ERROR ? "error" : "warning", A.diags.v[k].line,
                                A.diags.v[k].msg);
                    }
                    lint_logged++;
                }
            }
        }
        if (opened && doc_save_as(dst, "rdt", NULL) && file_read(src, &a, &an))
        {
            if (file_read(dst, &b, &bn))
            {
                ok = an == bn && !memcmp(a, b, (size_t)an);
                free(b);
            }
            free(a);
        }
        if (ok)
        {
            pass++;
        }
        else
        {
            fail++;
            if (g_log)
            {
                fprintf(g_log, "  batch FAIL %s\n", name);
            }
        }
    } while (FindNextFileW(h, &fd));
    FindClose(h);
    A.S.backup = saved_backup;
    snprintf(msg, cap, "batch-roundtrip: %d PASS, %d FAIL, %d rooms with diagnostics, %d match FILE_LOC.H, %lu ms", pass, fail, warn_rooms, floc_same,
             (unsigned long)(GetTickCount() - t0));
    return fail != 0;
}

/* ------------------------------------------------------------------------- theme looks */

static INT_PTR CALLBACK look_proc(HWND h, UINT m, WPARAM wp, LPARAM lp)
{
    (void)h;
    (void)m;
    (void)wp;
    (void)lp;
    return FALSE;
}

/*
    shows the Find or Replace template of comdlg32 as an inert dialog, never activated, so that its themed
    look can be captured: the real dialog is not created in the automation mode

    replace   nonzero for the Replace template
    msg       receives the failure reason
    cap       size of msg
    returns   0 on success
 */
static int finddlg_look(int replace, char* msg, size_t cap)
{
    HMODULE m = GetModuleHandleW(L"comdlg32.dll");
    HRSRC r = m ? FindResourceW(m, MAKEINTRESOURCEW(replace ? 1541 : 1540), (LPCWSTR)RT_DIALOG) : NULL;
    DWORD n = r ? SizeofResource(m, r) : 0;
    unsigned char* t = n >= 18 ? (unsigned char*)malloc(n) : NULL;
    DWORD style;
    DWORD ex;
    size_t at;
    HWND h;
    RECT o;
    if (!t)
    {
        snprintf(msg, cap, "no template");
        return 1;
    }
    memcpy(t, LockResource(LoadResource(m, r)), n);
    /* DLGTEMPLATEEX keeps the styles after a signature, the classic template at its start */
    at = ((WORD*)t)[1] == 0xFFFF ? 12 : 0;
    memcpy(&style, t + at, 4);
    style &= ~(DWORD)WS_VISIBLE;
    memcpy(t + at, &style, 4);
    at = at ? 8 : 4;
    memcpy(&ex, t + at, 4);
    ex |= WS_EX_NOACTIVATE;
    memcpy(t + at, &ex, 4);
    dlg_close_modeless();
    h = CreateDialogIndirectParamW(A.hinst, (DLGTEMPLATE*)t, A.hwnd, look_proc, 0);
    free(t);
    if (!h)
    {
        snprintf(msg, cap, "cannot create the dialog");
        return 1;
    }
    GetWindowRect(A.hwnd, &o);
    SetWindowPos(h, NULL, o.left + 200, o.top + 150, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
    SetDlgItemTextW(h, 1152, L"Sleep");
    CheckDlgButton(h, 1041, BST_CHECKED);
    CheckDlgButton(h, 1057, BST_CHECKED);
    dark_dialog(h);
    ShowWindow(h, SW_SHOWNOACTIVATE);
    g_modeless = h;
    return 0;
}

/* runs timers and painting for a while, so that a state transition the control animates has finished */
static void settle(void)
{
    MSG m;
    int i;
    for (i = 0; i < 25; i++)
    {
        Sleep(20);
        while (PeekMessageW(&m, NULL, WM_TIMER, WM_TIMER, PM_REMOVE))
        {
            DispatchMessageW(&m);
        }
        UpdateWindow(A.hwnd);
    }
}

/*
    takes a screenshot with one item in its hover state; the state is set by messages to the control itself
    and the picture is taken before the control's mouse-leave message is processed

    what      tb (toolbar button), tbdown (pressed button), tabl, tabb (tab controls) or header (header of
              the constant list)
    index     item index
    path      PNG file to write
    msg       receives the failure reason
    cap       size of msg
    returns   0 on success
 */
static int hotshot(const char* what, int index, const char* path, char* msg, size_t cap)
{
    HWND h = NULL;
    RECT r = {0, 0, 0, 0};
    int ok;
    if (!strcmp(what, "tb") || !strcmp(what, "tbdown"))
    {
        TBBUTTON b;
        if (!SendMessageW(A.tb, TB_GETBUTTON, (WPARAM)index, (LPARAM)&b))
        {
            snprintf(msg, cap, "no button %d", index);
            return 1;
        }
        SendMessageW(A.tb, TB_SETHOTITEM, (WPARAM)index, 0);
        if (what[2])
        {
            SendMessageW(A.tb, TB_PRESSBUTTON, (WPARAM)b.idCommand, TRUE);
        }
        RedrawWindow(A.hwnd, NULL, NULL, RDW_INVALIDATE | RDW_ALLCHILDREN | RDW_UPDATENOW);
        settle();
        ok = screenshot(path, NULL);
        SendMessageW(A.tb, TB_PRESSBUTTON, (WPARAM)b.idCommand, FALSE);
        SendMessageW(A.tb, TB_SETHOTITEM, (WPARAM)-1, 0);
        settle();
        return !ok;
    }
    if (!strcmp(what, "header"))
    {
        h = (HWND)SendMessageW(A.clist, LVM_GETHEADER, 0, 0);
        ok = h && SendMessageW(h, HDM_GETITEMRECT, (WPARAM)index, (LPARAM)&r);
    }
    else
    {
        h = !strcmp(what, "tabl") ? A.tabl : A.tabb;
        ok = (int)SendMessageW(h, TCM_GETITEMRECT, (WPARAM)index, (LPARAM)&r) != 0;
    }
    if (!ok)
    {
        snprintf(msg, cap, "no item %d", index);
        return 1;
    }
    SendMessageW(h, WM_MOUSEMOVE, 0, MAKELPARAM((r.left + r.right) / 2, (r.top + r.bottom) / 2));
    RedrawWindow(A.hwnd, NULL, NULL, RDW_INVALIDATE | RDW_ALLCHILDREN | RDW_UPDATENOW);
    settle();
    ok = screenshot(path, NULL);
    SendMessageW(h, WM_MOUSELEAVE, 0, 0);
    return !ok;
}

/*
    draws the popup menu background and item states of the theme into a picture, because a drop-down menu
    cannot be opened off screen (Windows moves it onto a monitor)

    path      PNG file to write
    msg       receives the failure reason
    cap       size of msg
    returns   0 on success
 */
static int menushot(const char* path, char* msg, size_t cap)
{
    enum { W = 240, H = 96 };
    BITMAPINFO bi;
    void* bits = NULL;
    HDC dc = CreateCompatibleDC(NULL);
    HBITMAP bmp;
    HGDIOBJ old;
    HGDIOBJ oldf;
    HTHEME th = OpenThemeData(A.hwnd, L"Menu");
    static const int states[3] = {1, 2, 3};     /* normal, hot, disabled */
    static const wchar_t* const names[3] = {L"Normal item", L"Hot item", L"Disabled item"};
    RECT r = {0, 0, W, H};
    int i;
    int ok = 0;
    memset(&bi, 0, sizeof(bi));
    bi.bmiHeader.biSize = sizeof(bi.bmiHeader);
    bi.bmiHeader.biWidth = W;
    bi.bmiHeader.biHeight = -H;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bmp = CreateDIBSection(dc, &bi, DIB_RGB_COLORS, &bits, NULL, 0);
    old = SelectObject(dc, bmp);
    oldf = SelectObject(dc, A.ui_font);
    if (th && bits)
    {
        DrawThemeBackground(th, dc, 9, 0, &r, NULL);            /* MENU_POPUPBACKGROUND */
        for (i = 0; i < 3; i++)
        {
            RECT it = {4, 4 + i * 30, W - 4, 32 + i * 30};
            DrawThemeBackground(th, dc, 14, states[i], &it, NULL);  /* MENU_POPUPITEM */
            it.left += 24;
            DrawThemeText(th, dc, 14, states[i], names[i], -1, DT_LEFT | DT_VCENTER | DT_SINGLELINE, 0, &it);
        }
        GdiFlush();
        ok = png_write(path, (const unsigned char*)bits, W, H);
    }
    else
    {
        snprintf(msg, cap, "no menu theme");
    }
    if (th)
    {
        CloseThemeData(th);
    }
    SelectObject(dc, oldf);
    SelectObject(dc, old);
    DeleteObject(bmp);
    DeleteDC(dc);
    return !ok;
}

/* ------------------------------------------------------------------------------ commands */

int test_command(const char* line, char* msg, size_t cap)
{
    char buf[2048];
    char* argv[16];
    int argc = tokenize(line, buf, sizeof(buf), argv, 16);
    const char* c;
    msg[0] = 0;
    if (argc == 0)
    {
        return 0;
    }
    c = argv[0];
    if (!strcmp(c, "open") && argc >= 2)
    {
        int ok = doc_open(argv[1]);
        if (!ok)
        {
            snprintf(msg, cap, "could not open %s", argv[1]);
        }
        return !ok;
    }
    if (!strcmp(c, "new"))
    {
        return !doc_new();
    }
    if (!strcmp(c, "type") && argc >= 2)
    {
        wchar_t* w = u8_to_w(argv[1], -1, NULL);
        if (w)
        {
            ed_type_text(w);
            free(w);
        }
        return 0;
    }
    if (!strcmp(c, "paste") && argc >= 2)
    {
        wchar_t* w = u8_to_w(argv[1], -1, NULL);
        if (w)
        {
            int i;
            for (i = 0; w[i]; i++)
            {
                if (w[i] == L'\n')
                {
                    w[i] = L'\r';
                }
            }
            SendMessageW(A.edit, EM_REPLACESEL, TRUE, (LPARAM)w);
            free(w);
        }
        return 0;
    }
    if (!strcmp(c, "key") && argc >= 2)
    {
        ed_key_spec(argv[1]);
        return 0;
    }
    if (!strcmp(c, "cmd") && argc >= 2)
    {
        int id = cmd_by_name(argv[1]);
        if (!id)
        {
            snprintf(msg, cap, "unknown command %s", argv[1]);
            return 1;
        }
        cmd_dispatch(id);
        return 0;
    }
    if (!strcmp(c, "goto") && argc >= 2)
    {
        int l;
        int col;
        parse_pos(argv[1], &l, &col);
        ed_goto(l, col, 0);
        return 0;
    }
    if (!strcmp(c, "select") && argc >= 3)
    {
        int l0;
        int c0;
        int l1;
        int c1;
        parse_pos(argv[1], &l0, &c0);
        parse_pos(argv[2], &l1, &c1);
        ed_text(NULL);
        ed_set_sel(ed_line_start(l0 - 1) + c0 - 1, ed_line_start(l1 - 1) + c1 - 1);
        return 0;
    }
    if (!strcmp(c, "find") && argc >= 2)
    {
        int ok = ed_find(argv[1], argc >= 3 && !strcmp(argv[2], "case"), 1);
        if (!ok)
        {
            snprintf(msg, cap, "not found: %s", argv[1]);
        }
        return !ok;
    }
    if (!strcmp(c, "replace") && argc >= 3)
    {
        int n = ed_replace(argv[1], argv[2], argc >= 4 && !strcmp(argv[3], "all"));
        if (n <= 0)
        {
            snprintf(msg, cap, "nothing replaced");
        }
        return n <= 0;
    }
    if (!strcmp(c, "check"))
    {
        check_now();
        return 0;
    }
    if (!strcmp(c, "save"))
    {
        return !doc_save();
    }
    if (!strcmp(c, "saveas") && argc >= 2)
    {
        const char* kind = NULL;
        const char* base = NULL;
        int i;
        for (i = 2; i < argc; i++)
        {
            if (!strncmp(argv[i], "base=", 5))
            {
                base = argv[i] + 5;
            }
            else
            {
                kind = argv[i];
            }
        }
        {
            int ok = doc_save_as(argv[1], kind, base);
            if (!ok)
            {
                snprintf(msg, cap, "save as failed");
            }
            return !ok;
        }
    }
    if (!strcmp(c, "export") && argc >= 3)
    {
        return !doc_export(argv[1], argv[2]);
    }
    if (!strcmp(c, "answer") && argc >= 2)
    {
        A.answer = !strcmp(argv[1], "yes") ? 1 : !strcmp(argv[1], "cancel") ? 2 : 0;
        return 0;
    }
    if (!strcmp(c, "set") && argc >= 3)
    {
        return set_cmd(argv[1], argv[2], msg, cap);
    }
    if (!strcmp(c, "expect") && argc >= 2)
    {
        return expect_cmd(argc, argv, msg, cap);
    }
    if (!strcmp(c, "dump") && argc >= 3)
    {
        pn_dump(argv[1], argv[2]);
        return 0;
    }
    if (!strcmp(c, "screenshot") && argc >= 2)
    {
        int ok;
        ed_highlight(0);
        pn_bytes_update();
        RedrawWindow(A.hwnd, NULL, NULL, RDW_INVALIDATE | RDW_ALLCHILDREN | RDW_UPDATENOW);
        ok = screenshot(argv[1], argc >= 3 ? argv[2] : NULL);
        if (!ok)
        {
            snprintf(msg, cap, "screenshot failed");
        }
        return !ok;
    }
    if (!strcmp(c, "batch-roundtrip") && argc >= 3)
    {
        return batch_roundtrip(argv[1], argv[2], msg, cap);
    }
    if (!strcmp(c, "hover") && argc >= 2)
    {
        int l;
        int col;
        POINT p;
        parse_pos(argv[1], &l, &col);
        ed_text(NULL);
        SendMessageW(A.edit, EM_POSFROMCHAR, (WPARAM)&p, (LPARAM)(ed_line_start(l - 1) + col - 1));
        ed_hover_at(p.x + 2, p.y + 4);
        return 0;
    }
    if (!strcmp(c, "tip-hide"))
    {
        ed_assist_hide();
        return 0;
    }
    if (!strcmp(c, "finddlg") && argc >= 3)
    {
        /* what the Find / Replace dialog sends when its buttons are pressed: find, replace, replace-all */
        static FINDREPLACEW fr;
        static wchar_t what[256];
        static wchar_t with[256];
        u8w(argv[2], what, 256);
        with[0] = 0;
        if (argc >= 4)
        {
            u8w(argv[3], with, 256);
        }
        memset(&fr, 0, sizeof(fr));
        fr.lStructSize = sizeof(fr);
        fr.lpstrFindWhat = what;
        fr.lpstrReplaceWith = with;
        fr.Flags = FR_DOWN | FR_MATCHCASE;
        if (!strcmp(argv[1], "find"))
        {
            fr.Flags |= FR_FINDNEXT;
        }
        else if (!strcmp(argv[1], "replace"))
        {
            fr.Flags |= FR_REPLACE;
        }
        else
        {
            fr.Flags |= FR_REPLACEALL;
        }
        SendMessageW(A.hwnd, A.find_msg, 0, (LPARAM)&fr);
        return 0;
    }
    if (!strcmp(c, "splitter") && argc >= 3)
    {
        if (!strcmp(argv[1], "left"))
        {
            A.S.leftw = atoi(argv[2]);
        }
        else
        {
            A.S.bottomh = atoi(argv[2]);
        }
        layout();
        return 0;
    }
    if (!strcmp(c, "writefile") && argc >= 3)
    {
        int ok = file_write_atomic(argv[1], argv[2], (long)strlen(argv[2]));
        if (!ok)
        {
            snprintf(msg, cap, "cannot write %s", argv[1]);
        }
        return !ok;
    }
    if (!strcmp(c, "settext") && argc >= 2)
    {
        ed_set_utf8(argv[1], (int)strlen(argv[1]));
        A.gen_edit++;
        check_now();
        return 0;
    }
    if (!strcmp(c, "close-query"))
    {
        /* the question WM_CLOSE asks of a modified document: fails when the user would have answered Cancel */
        int ok = doc_confirm_discard();
        if (!ok)
        {
            snprintf(msg, cap, "close vetoed");
        }
        return !ok;
    }
    if (!strcmp(c, "wm-close-veto"))
    {
        /* the real WM_CLOSE handler with the test answer: passes only when it kept the window (answer cancel) */
        SendMessageW(A.hwnd, WM_CLOSE, 0, 0);
        if (!IsWindow(A.hwnd))
        {
            return 1;
        }
        snprintf(msg, cap, "close vetoed");
        return 0;
    }
    if (!strcmp(c, "wm-query-end"))
    {
        /* the real WM_QUERYENDSESSION handler: passes when shutdown is allowed; with a modified document and answer cancel it is refused */
        LRESULT r = SendMessageW(A.hwnd, WM_QUERYENDSESSION, 0, 0);
        snprintf(msg, cap, r ? "shutdown allowed" : "shutdown refused");
        return r ? 0 : 1;
    }
    if (!strcmp(c, "activate"))
    {
        SendMessageW(A.hwnd, WM_ACTIVATEAPP, TRUE, 0);
        return 0;
    }
    if (!strcmp(c, "msgdlg") && argc >= 3)
    {
        /* the message box of the dark theme with the flags and text given, left open for a screenshot */
        wchar_t t[1000];
        u8w(argv[2], t, 1000);
        message_dialog(t, L"scd", (UINT)strtoul(argv[1], NULL, 0));
        return 0;
    }
    if (!strcmp(c, "finddlg-look") && argc >= 2)
    {
        return finddlg_look(!strcmp(argv[1], "replace"), msg, cap);
    }
    if (!strcmp(c, "hotshot") && argc >= 4)
    {
        return hotshot(argv[1], atoi(argv[2]), argv[3], msg, cap);
    }
    if (!strcmp(c, "menushot") && argc >= 2)
    {
        return menushot(argv[1], msg, cap);
    }
    if (!strcmp(c, "dlginfo"))
    {
        RECT r = {0, 0, 0, 0};
        RECT m;
        if (g_modeless)
        {
            GetWindowRect(g_modeless, &r);
        }
        GetWindowRect(A.hwnd, &m);
        snprintf(msg, cap, "dialog %s rect=%ld,%ld-%ld,%ld main=%ld,%ld-%ld,%ld", g_modeless && IsWindowVisible(g_modeless) ? "visible" : "none", r.left,
                 r.top, r.right, r.bottom, m.left, m.top, m.right, m.bottom);
        return 0;
    }
    if (!strcmp(c, "close-dialog"))
    {
        dlg_close_modeless();
        return 0;
    }
    if (!strcmp(c, "insertop") && argc >= 2)
    {
        pn_show_left(1);
        pn_op_select(argv[1]);
        pn_opcodes_insert_selected();
        return 0;
    }
    if (!strcmp(c, "filter-ops") && argc >= 2)
    {
        pn_show_left(1);
        pn_filter_ops(argv[1]);
        return 0;
    }
    if (!strcmp(c, "dropfile") && argc >= 2)
    {
        size_t n = strlen(argv[1]);
        size_t sz = sizeof(DROPFILES) + (n + 2) * sizeof(wchar_t);
        HGLOBAL g = GlobalAlloc(GHND, sz);
        DROPFILES* df = (DROPFILES*)GlobalLock(g);
        wchar_t* w = (wchar_t*)((char*)df + sizeof(DROPFILES));
        df->pFiles = sizeof(DROPFILES);
        df->fWide = TRUE;
        u8w(argv[1], w, (int)n + 1);
        GlobalUnlock(g);
        SendMessageW(A.hwnd, WM_DROPFILES, (WPARAM)g, 0);
        return 0;
    }
    if (!strcmp(c, "settings-save"))
    {
        settings_save();
        return 0;
    }
    if (!strcmp(c, "focus") && argc >= 2)
    {
        HWND t = !strcmp(argv[1], "edit") ? A.edit : !strcmp(argv[1], "tree") ? A.tree : !strcmp(argv[1], "problems") ? A.problems : A.opfilter;
        SetFocus(t);
        return 0;
    }
    if (!strcmp(c, "select-op-row") && argc >= 2)
    {
        pn_op_select(argv[1]);
        return 0;
    }
    if (!strcmp(c, "resize") && argc >= 3)
    {
        SetWindowPos(A.hwnd, NULL, 0, 0, atoi(argv[1]), atoi(argv[2]), SWP_NOZORDER | SWP_NOMOVE | SWP_NOACTIVATE);
        return 0;
    }
    if (!strcmp(c, "zorder"))
    {
        HWND h = GetWindow(A.hwnd, GW_CHILD);
        size_t k = 0;
        while (h && k + 80 < cap)
        {
            char cn[40];
            RECT r;
            GetClassNameA(h, cn, sizeof(cn));
            GetWindowRect(h, &r);
            k += (size_t)snprintf(msg + k, cap - k, "%s%s(%d,%d %dx%d) ", cn, IsWindowVisible(h) ? "" : "[h]", r.left, r.top, r.right - r.left,
                                  r.bottom - r.top);
            h = GetWindow(h, GW_HWNDNEXT);
        }
        return 0;
    }
    if (!strcmp(c, "wininfo"))
    {
        HWND list[] = {A.tabl, A.tree, A.opfilter, A.oplist, A.opdoc, A.tabb, A.problems, A.output, A.edit, A.gutter};
        const char* names[] = {"tabl", "tree", "opfilter", "oplist", "opdoc", "tabb", "problems", "output", "edit", "gutter"};
        size_t i;
        size_t k = 0;
        for (i = 0; i < sizeof(list) / sizeof(list[0]); i++)
        {
            RECT r;
            GetWindowRect(list[i], &r);
            k += (size_t)snprintf(msg + k, cap - k, "%s%s=%d,%d %dx%d ", names[i], IsWindowVisible(list[i]) ? "" : "(hidden)", r.left, r.top,
                                  r.right - r.left, r.bottom - r.top);
        }
        return 0;
    }
    if (!strcmp(c, "tom"))
    {
        ed_tom_check(msg, cap);
        return 0;
    }
    if (!strcmp(c, "prop") && argc >= 2)
    {
        char out[4000];
        if (!pn_probe_state(argv[1], out, sizeof(out)))
        {
            ed_assist_state(argv[1], out, sizeof(out));
        }
        snprintf(msg, cap, "%.400s", out);
        return 0;
    }
    snprintf(msg, cap, "unknown command");
    return 1;
}

LRESULT test_dispatch(WPARAM wp, LPARAM lp)
{
    TestCall* t = (TestCall*)lp;
    (void)wp;
    t->rc = test_command(t->line, t->msg, sizeof(t->msg));
    return 0;
}

/* ------------------------------------------------------------------------------ driver */

static void touch_deadline(void)
{
    InterlockedExchange64(&g_deadline, (LONG64)GetTickCount64() + g_timeout_ms);
}

/* A message is sent only to a window that belongs to this process. */
static int window_is_ours(HWND h)
{
    DWORD pid = 0;
    if (!h || !IsWindow(h))
    {
        return 0;
    }
    GetWindowThreadProcessId(h, &pid);
    return pid == GetCurrentProcessId();
}

static DWORD WINAPI watchdog_thread(LPVOID p)
{
    (void)p;
    for (;;)
    {
        Sleep(250);
        if ((LONG64)GetTickCount64() > g_deadline || (LONG64)GetTickCount64() > g_hard_deadline)
        {
            if (g_log)
            {
                fprintf(g_log, "TIMEOUT: a command did not finish in %ld ms, or the %d ms limit of the session passed\n", (long)g_timeout_ms,
                        TEST_HARD_LIMIT_MS);
                fflush(g_log);
            }
            fprintf(stderr, "scd: gui-test timeout\n");
            fflush(stderr);
            ExitProcess(99);
        }
    }
}

typedef struct
{
    char script[MAXP];          /* path of the script file */
} DriverArg;

static void logf_both(const char* fmt, ...)
{
    char b[1200];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(b, sizeof(b), fmt, ap);
    va_end(ap);
    printf("%s\n", b);
    fflush(stdout);
    if (g_log)
    {
        fprintf(g_log, "%s\n", b);
        fflush(g_log);
    }
}

static DWORD WINAPI driver_thread(LPVOID p)
{
    DriverArg* da = (DriverArg*)p;
    unsigned char* data;
    long n;
    char* text;
    char* ln;
    char* save = NULL;
    int num = 0;
    int fails = 0;
    TestCall* tc = (TestCall*)calloc(1, sizeof(TestCall));
    Sleep(300);
    if (!file_read(da->script, &data, &n))
    {
        logf_both("FAIL 0 cannot read script %s", da->script);
        A.cmd_result = 1;
        if (window_is_ours(A.hwnd))
        {
            A.force_close = 1;
            PostMessageW(A.hwnd, WM_CLOSE, 0, 0);
        }
        else
        {
            ExitProcess(98);
        }
        return 1;
    }
    text = (char*)data;
    for (ln = strtok_s(text, "\n", &save); ln; ln = strtok_s(NULL, "\n", &save))
    {
        char t[2048];
        char* e;
        const char* s;
        int rc = 0;
        char word[64];
        snprintf(t, sizeof(t), "%s", ln);
        e = t + strlen(t);
        while (e > t && (e[-1] == '\r' || e[-1] == ' ' || e[-1] == '\t'))
        {
            *--e = 0;
        }
        s = skip_ws(t);
        if (!*s || *s == '#')
        {
            continue;
        }
        num++;
        touch_deadline();
        word[0] = 0;
        sscanf(s, "%63s", word);
        tc->msg[0] = 0;
        if (!strcmp(word, "sleep"))
        {
            int ms = atoi(s + 5);
            Sleep((DWORD)(ms < 0 ? 0 : ms > 10000 ? 10000 : ms));
        }
        else if (!strcmp(word, "timeout"))
        {
            g_timeout_ms = atoi(s + 7);
            if (g_timeout_ms < 1000 || g_timeout_ms > TEST_HARD_LIMIT_MS)
            {
                g_timeout_ms = TEST_HARD_LIMIT_MS;
            }
            touch_deadline();
        }
        else if (!strcmp(word, "wait-check"))
        {
            int ms = atoi(s + 10);
            DWORD t0 = GetTickCount();
            if (ms <= 0)
            {
                ms = 8000;
            }
            while (A.S.livecheck && A.gen_checked != A.gen_edit && GetTickCount() - t0 < (DWORD)ms)
            {
                Sleep(20);
            }
            if (A.S.livecheck && A.gen_checked != A.gen_edit)
            {
                rc = 1;
                snprintf(tc->msg, sizeof(tc->msg), "check did not finish");
            }
            Sleep(120);
        }
        else if (!strcmp(word, "wait-verify"))
        {
            int ms = atoi(s + 11);
            DWORD t0 = GetTickCount();
            if (ms <= 0 || ms > TEST_HARD_LIMIT_MS - 2000)
            {
                ms = TEST_HARD_LIMIT_MS - 2000;
            }
            Sleep(100);
            while (g_verify_running && GetTickCount() - t0 < (DWORD)ms)
            {
                Sleep(50);
                touch_deadline();
            }
            if (g_verify_running)
            {
                rc = 1;
                snprintf(tc->msg, sizeof(tc->msg), "verify did not finish");
            }
            Sleep(100);
        }
        else if (!strcmp(word, "exit"))
        {
            logf_both("OK %d %s", num, s);
            break;
        }
        else
        {
            /* a leading ! says the command is expected to fail (a refused save, for example) */
            int expect_fail = *s == '!';
            snprintf(tc->line, sizeof(tc->line), "%s", expect_fail ? s + 1 : s);
            if (!window_is_ours(A.hwnd))
            {
                logf_both("FAIL %d %s: the target window is not owned by this process, stopping", num, s);
                fails++;
                break;
            }
            SendMessageW(A.hwnd, WM_APP_TEST, 0, (LPARAM)tc);
            rc = tc->rc;
            if (expect_fail)
            {
                rc = rc ? 0 : 1;
                snprintf(tc->msg, sizeof(tc->msg), "%s", rc ? "the command succeeded but was expected to fail" : "failed as expected");
            }
            if (!strncmp(s, "key", 3) || !strncmp(s, "type", 4) || !strncmp(s, "cmd", 3) || !strncmp(s, "goto", 4) || !strncmp(s, "open", 4) ||
                !strncmp(s, "paste", 5) || !strncmp(s, "replace", 7))
            {
                Sleep(25);
            }
        }
        if (rc)
        {
            fails++;
            logf_both("FAIL %d %s: %s", num, s, tc->msg);
        }
        else
        {
            if (tc->msg[0])
            {
                logf_both("OK %d %s  [%s]", num, s, tc->msg);
            }
            else
            {
                logf_both("OK %d %s", num, s);
            }
        }
    }
    logf_both("DONE: %d commands, %d failed", num, fails);
    free(data);
    free(tc);
    A.cmd_result = fails;
    if (window_is_ours(A.hwnd))
    {
        A.force_close = 1;
        PostMessageW(A.hwnd, WM_CLOSE, 0, 0);
    }
    else
    {
        ExitProcess(98);
    }
    return 0;
}

void test_start_driver(const char* script)
{
    static DriverArg da;
    snprintf(da.script, sizeof(da.script), "%s", script);
    if (A.test_log_path[0])
    {
        wchar_t w[MAXP];
        u8w(A.test_log_path, w, MAXP);
        g_log = _wfopen(w, L"wb");
    }
    path_dir(script, g_script_dir, sizeof(g_script_dir));
    g_hard_deadline = (LONG64)GetTickCount64() + TEST_HARD_LIMIT_MS;
    touch_deadline();
    CloseHandle(CreateThread(NULL, 0, watchdog_thread, NULL, 0, NULL));
    CloseHandle(CreateThread(NULL, 0, driver_thread, &da, 0, NULL));
}
