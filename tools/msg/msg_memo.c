/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  tools\msg\msg_memo.c
 */

/*
    Reading, drawing and building the documents of FILES.TIM (msg_memo.h).
*/

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "msg_memo.h"
#include "msg_text.h"

#define SECTOR      0x800
#define TEXT_HEAD   64          /* header, palette block and pixel block header of a text TIM */

static unsigned rd16(const unsigned char* p)
{
    return p[0] | (unsigned)p[1] << 8;
}

static unsigned rd32(const unsigned char* p)
{
    return rd16(p) | rd16(p + 2) << 16;
}

static void wr16(unsigned char* p, unsigned v)
{
    p[0] = (unsigned char)v;
    p[1] = (unsigned char)(v >> 8);
}

static void wr32(unsigned char* p, unsigned v)
{
    wr16(p, v & 0xFFFF);
    wr16(p + 2, v >> 16);
}

/* bytes of the TIM at p, or -1 when there is none */
static long tim_bytes(const unsigned char* p, long n)
{
    long at = 8;
    unsigned len;
    if (n < 20 || rd32(p) != 0x10 || rd32(p + 4) > 9)
    {
        return -1;
    }
    if (p[4] & 8)
    {
        len = rd32(p + at);
        if (len < 12 || len > (unsigned long)(n - at - 12))
        {
            return -1;
        }
        at += (long)len;
    }
    len = rd32(p + at);
    if (len < 12 || len > (unsigned long)(n - at))
    {
        return -1;
    }
    return at + (long)len;
}

/* height of the pixel block of a TIM that passed tim_bytes */
static int tim_height(const unsigned char* p)
{
    long at = 8 + (p[4] & 8 ? (long)rd32(p + 8) : 0);
    return (int)rd16(p + at + 10);
}

void memo_close(MemoSet* s)
{
    free(s->d);
    memset(s, 0, sizeof(*s));
}

int memo_open(MemoSet* s, const char* path, char* err)
{
    long at = 0;
    memset(s, 0, sizeof(*s));
    if (!msg_read_file(path, &s->d, &s->n, err))
    {
        return 0;
    }
    while (at + 20 <= s->n)
    {
        long size = tim_bytes(s->d + at, s->n - at);
        int picture;
        if (size < 0 || s->nent == MEMO_ENTRIES)
        {
            goto bad;
        }
        picture = (s->d[at + 4] & 3) == 1;
        if (picture)
        {
            long more = tim_bytes(s->d + at + size, s->n - at - size);
            MemoDoc* doc = &s->doc[s->ndoc];
            if (more < 0 || s->ndoc == MEMO_DOCS)
            {
                goto bad;
            }
            doc->first = s->nent;
            doc->h = tim_height(s->d + at + size);
            if (doc->h < 16 || doc->h > 256 || more != TEXT_HEAD + (long)doc->h * (MEMO_W / 2))
            {
                goto bad;
            }
            s->ndoc++;
            size += more;
        }
        if (!s->ndoc)
        {
            goto bad;
        }
        s->doc[s->ndoc - 1].count++;
        s->at[s->nent] = at;
        s->size[s->nent] = size;
        s->nent++;
        at += (size + SECTOR - 1) / SECTOR * SECTOR;
    }
    if (at != s->n || !s->ndoc)
    {
        goto bad;
    }
    return 1;
bad:
    memo_close(s);
    snprintf(err, MSG_ERR, "%s is not a file menu archive (FILES.TIM)", path);
    return 0;
}

void memo_free(Memo* m)
{
    free(m->pix);
    memset(m, 0, sizeof(*m));
}

static void warn(Memo* m, const char* what)
{
    size_t n = strlen(m->warn);
    if (n + strlen(what) + 2 < sizeof(m->warn))
    {
        snprintf(m->warn + n, sizeof(m->warn) - n, "%s%s", n ? " " : "", what);
    }
}

/*
    Draws the lines text[0..len) into a page. centre: every line and the block are centred, as the title
    pages of the game are.
*/
static int draw_page(const MsgFont* f, int lang, const char* text, int len, int centre, unsigned char* pix, Memo* m,
                     int page, char* err)
{
    int lines = 1;
    int line = 0;
    int start = 0;
    int i;
    int y;
    char what[120];
    char name[24];              /* "Title page" or "Page n", as the editor numbers them */
    for (i = 0; i < len; i++)
    {
        lines += text[i] == '\n';
    }
    snprintf(name, sizeof(name), page ? "Page %d" : "Title page", page);
    y = centre ? (m->h - lines * MEMO_LINE_H) / 2 + 1 : MEMO_TEXT_Y;
    for (i = 0; i <= len; i++)
    {
        MsgBuf code = {0};
        MsgDrawOpt opt;
        MsgLayout info;
        char why[MSG_ERR];
        int pos = 0;
        if (i < len && text[i] != '\n')
        {
            continue;
        }
        if (i > start)
        {
            if (!msg_encode(text + start, i - start, f->stage, lang, &code, &pos, why))
            {
                snprintf(err, MSG_ERR, "%s, line %d: %s", name, line + 1, why);
                msg_buf_free(&code);
                return 0;
            }
            msg_buf_byte(&code, 0xFE);
            msg_buf_byte(&code, 0);
            memset(&opt, 0, sizeof(opt));
            opt.lang = lang;
            opt.prop = lang == MSG_LANG_ENGLISH;
            opt.kind = MSG_DRAW_SET;
            opt.x = MEMO_TEXT_X;
            opt.y = y + line * MEMO_LINE_H;
            if (centre)
            {
                msg_draw_index(f, code.p, code.n, &opt, NULL, MEMO_W, m->h, &info);
                opt.x = (MEMO_W - (info.max_right - MEMO_TEXT_X)) / 2;
                if (opt.x < 0)
                {
                    opt.x = 0;
                }
            }
            msg_draw_index(f, code.p, code.n, &opt, pix, MEMO_W, m->h, &info);
            if (info.max_right > MEMO_W)
            {
                snprintf(what, sizeof(what), "%s, line %d is too wide.", name, line + 1);
                warn(m, what);
            }
            if (info.max_lines > 1 || info.pages > 1)
            {
                snprintf(err, MSG_ERR, "%s, line %d: {nl} and {page} are written as line breaks here", name, line + 1);
                msg_buf_free(&code);
                return 0;
            }
            if (opt.y < 0 || opt.y + 14 > m->h)
            {
                snprintf(what, sizeof(what), "%s, line %d is below the page.", name, line + 1);
                warn(m, what);
            }
        }
        msg_buf_free(&code);
        start = i + 1;
        line++;
    }
    return 1;
}

int memo_render(const MsgFont* f, int lang, const char* title, const char* body, int h, Memo* m, char* err)
{
    static const char mark[] = "{page}";
    char* text;
    char* p;
    char* w;
    const char* r;
    int start[MEMO_PAGES];
    int len[MEMO_PAGES];
    int npage = 1;
    int i;
    int n;
    memset(m, 0, sizeof(*m));
    m->h = h;
    text = (char*)malloc(strlen(body) + 1);
    if (!text)
    {
        snprintf(err, MSG_ERR, "out of memory");
        return 0;
    }
    for (w = text, r = body; *r; r++)
    {
        if (*r != '\r')
        {
            *w++ = *r;
        }
    }
    while (w > text && w[-1] == '\n')
    {
        w--;
    }
    *w = 0;
    /* split at the lines that hold only the page mark */
    start[0] = 0;
    for (p = text; (p = strstr(p, mark)) != NULL; p += sizeof(mark) - 1)
    {
        char* end = p + sizeof(mark) - 1;
        if ((p != text && p[-1] != '\n') || (*end && *end != '\n'))
        {
            continue;
        }
        if (npage == MEMO_PAGES - 1)
        {
            snprintf(err, MSG_ERR, "a memo has at most %d text pages", MEMO_PAGES - 1);
            free(text);
            return 0;
        }
        len[npage - 1] = (int)(p - text) - start[npage - 1];
        if (len[npage - 1] > 0)
        {
            len[npage - 1]--;
        }
        start[npage] = (int)(end - text) + (*end == '\n');
        npage++;
    }
    n = (int)strlen(text);
    if (start[npage - 1] > n)
    {
        start[npage - 1] = n;
    }
    len[npage - 1] = n - start[npage - 1];
    m->npage = npage + 1;
    m->pix = (unsigned char*)calloc((size_t)m->npage, (size_t)MEMO_W * h);
    if (!m->pix)
    {
        snprintf(err, MSG_ERR, "out of memory");
        free(text);
        memo_free(m);
        return 0;
    }
    {
        int tn = (int)strlen(title);
        char* t = (char*)malloc((size_t)tn + 1);
        int k = 0;
        for (i = 0; t && i < tn; i++)
        {
            if (title[i] != '\r')
            {
                t[k++] = title[i];
            }
        }
        while (k && t[k - 1] == '\n')
        {
            k--;
        }
        if (!t || !draw_page(f, lang, t, k, 1, m->pix, m, 0, err))
        {
            free(t);
            free(text);
            memo_free(m);
            return 0;
        }
        free(t);
    }
    for (i = 0; i < npage; i++)
    {
        if (!draw_page(f, lang, text + start[i], len[i] > 0 ? len[i] : 0, 0,
                       m->pix + (size_t)(i + 1) * MEMO_W * h, m, i + 1, err))
        {
            free(text);
            memo_free(m);
            return 0;
        }
    }
    free(text);
    return 1;
}

static void pad_sector(MsgBuf* out)
{
    static const unsigned char zero[SECTOR] = {0};
    int over = out->n % SECTOR;
    if (over)
    {
        msg_buf_put(out, zero, SECTOR - over);
    }
}

/* appends a 4 bit text TIM with the colours clut and the pixels pix (NULL: blank) */
static void put_text_tim(MsgBuf* out, const unsigned short* clut, const unsigned char* pix, int h)
{
    unsigned char head[TEXT_HEAD];
    unsigned char row[MEMO_W / 2];
    int x;
    int y;
    memset(head, 0, sizeof(head));
    wr32(head, 0x10);
    wr32(head + 4, 8);              /* 4 bit with a palette */
    wr32(head + 8, 12 + 32);
    wr16(head + 14, 480);           /* palette position */
    wr16(head + 16, 16);
    wr16(head + 18, 1);
    for (x = 0; x < 16; x++)
    {
        wr16(head + 20 + 2 * x, clut[x]);
    }
    wr32(head + 52, 12 + (unsigned)h * (MEMO_W / 2));
    wr16(head + 60, MEMO_W / 4);    /* width in VRAM words */
    wr16(head + 62, (unsigned)h);
    msg_buf_put(out, head, TEXT_HEAD);
    for (y = 0; y < h; y++)
    {
        for (x = 0; x < MEMO_W / 2; x++)
        {
            row[x] = pix ? (unsigned char)(pix[y * MEMO_W + 2 * x] | pix[y * MEMO_W + 2 * x + 1] << 4) : 0;
        }
        msg_buf_put(out, row, MEMO_W / 2);
    }
}

int memo_build(const MemoSet* s, int slot, const MsgBuf* pic, const Memo* m, const unsigned short* clut, MsgBuf* out,
               char* err)
{
    int total;
    int doc;
    int i;
    if (slot < 0 || slot > s->ndoc || slot >= MEMO_DOCS)
    {
        snprintf(err, MSG_ERR, "the file number is 0..%d", s->ndoc);
        return 0;
    }
    /* cover, then the title again and the text pages */
    total = m->npage + 1;
    if (slot < s->ndoc && total < s->doc[slot].count)
    {
        total = s->doc[slot].count;
    }
    if (s->nent - (slot < s->ndoc ? s->doc[slot].count : 0) + total > MEMO_ENTRIES)
    {
        snprintf(err, MSG_ERR, "FILES.TIM would have more than %d entries", MEMO_ENTRIES);
        return 0;
    }
    for (doc = 0; doc <= s->ndoc; doc++)
    {
        if (doc != slot)
        {
            if (doc < s->ndoc)
            {
                long from = s->at[s->doc[doc].first];
                int next = s->doc[doc].first + s->doc[doc].count;
                long to = next < s->nent ? s->at[next] : s->n;
                msg_buf_put(out, s->d + from, (int)(to - from));
            }
            continue;
        }
        msg_buf_put(out, pic->p, pic->n);
        put_text_tim(out, clut, m->pix, m->h);
        pad_sector(out);
        for (i = 0; i + 1 < total; i++)
        {
            put_text_tim(out, clut, i < m->npage ? m->pix + (size_t)i * MEMO_W * m->h : NULL, m->h);
            pad_sector(out);
        }
    }
    return 1;
}

/* ------------------------------------------------------------------ the picture */

/* the GDI+ flat functions that read an image file */
typedef struct
{
    UINT32 GdiplusVersion;
    void* DebugEventCallback;
    BOOL SuppressBackgroundThread;
    BOOL SuppressExternalCodecs;
} GpInput;

int __stdcall GdiplusStartup(ULONG_PTR* token, const GpInput* input, void* output);
void __stdcall GdiplusShutdown(ULONG_PTR token);
int __stdcall GdipCreateBitmapFromFile(const WCHAR* path, void** bitmap);
int __stdcall GdipGetImageWidth(void* image, UINT* width);
int __stdcall GdipGetImageHeight(void* image, UINT* height);
int __stdcall GdipBitmapGetPixel(void* bitmap, int x, int y, UINT32* argb);
int __stdcall GdipDisposeImage(void* image);

#pragma comment(lib, "gdiplus.lib")

#define IMAGE_MAX   4096        /* largest source image side */
#define TRANSPARENT_TEXEL   -1

/*
    Reads the image of path, scaled to fit MEMO_PIC_W x h with its aspect kept, centred and on the bottom
    edge, as 15 bit colours; TRANSPARENT_TEXEL where there is none.
*/
static int load_image(const char* path, int h, int* out, char* err)
{
    GpInput in = {1, NULL, FALSE, FALSE};
    ULONG_PTR token;
    WCHAR w[MSG_PATH];
    void* bmp = NULL;
    UINT sw = 0;
    UINT sh = 0;
    int dw;
    int dh;
    int x;
    int y;
    int ok = 0;
    for (x = 0; x < MEMO_PIC_W * h; x++)
    {
        out[x] = TRANSPARENT_TEXEL;
    }
    if (!MultiByteToWideChar(CP_UTF8, 0, path, -1, w, MSG_PATH) || GdiplusStartup(&token, &in, NULL))
    {
        snprintf(err, MSG_ERR, "cannot read %s", path);
        return 0;
    }
    if (GdipCreateBitmapFromFile(w, &bmp) || GdipGetImageWidth(bmp, &sw) || GdipGetImageHeight(bmp, &sh) || !sw || !sh
        || sw > IMAGE_MAX || sh > IMAGE_MAX)
    {
        snprintf(err, MSG_ERR, "%s is not a picture this tool reads (at most %d pixels a side)", path, IMAGE_MAX);
        goto done;
    }
    dw = MEMO_PIC_W;
    dh = (int)((unsigned long long)sh * MEMO_PIC_W / sw);
    if (dh > h)
    {
        dh = h;
        dw = (int)((unsigned long long)sw * (unsigned)h / sh);
    }
    dw = dw < 1 ? 1 : dw;
    dh = dh < 1 ? 1 : dh;
    for (y = 0; y < dh; y++)
    {
        int y0 = (int)((unsigned long long)y * sh / (unsigned)dh);
        int y1 = (int)((unsigned long long)(y + 1) * sh / (unsigned)dh);
        for (x = 0; x < dw; x++)
        {
            int x0 = (int)((unsigned long long)x * sw / (unsigned)dw);
            int x1 = (int)((unsigned long long)(x + 1) * sw / (unsigned)dw);
            unsigned long long r = 0;
            unsigned long long g = 0;
            unsigned long long b = 0;
            unsigned long long solid = 0;
            unsigned long long all = 0;
            int i;
            int j;
            for (j = y0; j <= y0 || j < y1; j++)
            {
                for (i = x0; i <= x0 || i < x1; i++)
                {
                    UINT32 c = 0;
                    GdipBitmapGetPixel(bmp, i, j, &c);
                    all++;
                    if (c >> 24 >= 128)
                    {
                        solid++;
                        r += c >> 16 & 255;
                        g += c >> 8 & 255;
                        b += c & 255;
                    }
                }
            }
            if (solid * 2 >= all)
            {
                out[(h - dh + y) * MEMO_PIC_W + (MEMO_PIC_W - dw) / 2 + x] =
                    (int)(r / solid >> 3 | g / solid >> 3 << 5 | b / solid >> 3 << 10);
            }
        }
    }
    ok = 1;
done:
    if (bmp)
    {
        GdipDisposeImage(bmp);
    }
    GdiplusShutdown(token);
    return ok;
}

typedef struct
{
    int first;                  /* colours of the list in this box */
    int count;
} Box;

static int g_axis;              /* channel the colours are sorted by */

static int by_channel(const void* a, const void* b)
{
    int x = *(const int*)a >> g_axis & 31;
    int y = *(const int*)b >> g_axis & 31;
    return x != y ? x - y : *(const int*)a - *(const int*)b;
}

/*
    Appends the picture TIM (8 bit, MEMO_PIC_W x MEMO_PIC_H) with the colours of tex in its bottom h rows.
    Colour 0 is the transparent one; more than 255 colours are reduced by median cut.
*/
static int put_picture_tim(MsgBuf* out, const int* tex, int h)
{
    static unsigned long weight[0x8000];
    static unsigned char index[0x8000];
    static int list[0x8000];
    Box box[MEMO_COLORS - 1];
    unsigned short clut[MEMO_COLORS];
    unsigned char head[8 + 12 + 2 * MEMO_COLORS + 12];
    unsigned char row[MEMO_PIC_W];
    int ncol = 0;
    int nbox = 0;
    int x;
    int y;
    int i;
    memset(weight, 0, sizeof(weight));
    for (i = 0; i < MEMO_PIC_W * h; i++)
    {
        if (tex[i] != TRANSPARENT_TEXEL && !weight[tex[i]]++)
        {
            list[ncol++] = tex[i];
        }
    }
    if (ncol)
    {
        box[0].first = 0;
        box[0].count = ncol;
        nbox = 1;
    }
    while (nbox && nbox < MEMO_COLORS - 1)
    {
        /* split the box that is widest in a channel */
        int best = -1;
        int best_range = 0;
        int best_axis = 0;
        for (i = 0; i < nbox; i++)
        {
            int axis;
            for (axis = 0; axis <= 10; axis += 5)
            {
                int lo = 31;
                int hi = 0;
                int k;
                for (k = box[i].first; k < box[i].first + box[i].count; k++)
                {
                    int v = list[k] >> axis & 31;
                    lo = v < lo ? v : lo;
                    hi = v > hi ? v : hi;
                }
                if (hi - lo > best_range)
                {
                    best = i;
                    best_range = hi - lo;
                    best_axis = axis;
                }
            }
        }
        if (best < 0 || ncol <= MEMO_COLORS - 1)
        {
            break;
        }
        {
            unsigned long long sum = 0;
            unsigned long long run = 0;
            int k;
            g_axis = best_axis;
            qsort(list + box[best].first, (size_t)box[best].count, sizeof(int), by_channel);
            for (k = 0; k < box[best].count; k++)
            {
                sum += weight[list[box[best].first + k]];
            }
            for (k = 0; k < box[best].count - 1; k++)
            {
                run += weight[list[box[best].first + k]];
                if (run * 2 >= sum)
                {
                    break;
                }
            }
            k = k >= box[best].count - 1 ? box[best].count - 2 : k;
            box[nbox].first = box[best].first + k + 1;
            box[nbox].count = box[best].count - k - 1;
            box[best].count = k + 1;
            nbox++;
        }
    }
    memset(clut, 0, sizeof(clut));
    if (ncol <= MEMO_COLORS - 1)
    {
        for (i = 0; i < ncol; i++)
        {
            clut[i + 1] = (unsigned short)list[i];
            index[list[i]] = (unsigned char)(i + 1);
        }
    }
    else
    {
        for (i = 0; i < nbox; i++)
        {
            unsigned long long r = 0;
            unsigned long long g = 0;
            unsigned long long b = 0;
            unsigned long long n = 0;
            int k;
            for (k = box[i].first; k < box[i].first + box[i].count; k++)
            {
                unsigned long wt = weight[list[k]];
                r += (unsigned long long)(list[k] & 31) * wt;
                g += (unsigned long long)(list[k] >> 5 & 31) * wt;
                b += (unsigned long long)(list[k] >> 10 & 31) * wt;
                n += wt;
                index[list[k]] = (unsigned char)(i + 1);
            }
            clut[i + 1] = (unsigned short)(r / n | g / n << 5 | b / n << 10);
        }
    }
    for (i = 1; i < MEMO_COLORS; i++)
    {
        /* 0x0000 is not drawn, so black is the darkest grey above it */
        if (!clut[i])
        {
            clut[i] = 0x0421;
        }
    }
    memset(head, 0, sizeof(head));
    wr32(head, 0x10);
    wr32(head + 4, 9);              /* 8 bit with a palette */
    wr32(head + 8, 12 + 2 * MEMO_COLORS);
    wr16(head + 14, 480);
    wr16(head + 16, MEMO_COLORS);
    wr16(head + 18, 1);
    for (i = 0; i < MEMO_COLORS; i++)
    {
        wr16(head + 20 + 2 * i, clut[i]);
    }
    wr32(head + 20 + 2 * MEMO_COLORS, 12 + MEMO_PIC_W * MEMO_PIC_H);
    wr16(head + 28 + 2 * MEMO_COLORS, MEMO_PIC_W / 2);
    wr16(head + 30 + 2 * MEMO_COLORS, MEMO_PIC_H);
    msg_buf_put(out, head, (int)sizeof(head));
    for (y = 0; y < MEMO_PIC_H; y++)
    {
        for (x = 0; x < MEMO_PIC_W; x++)
        {
            int t = y >= MEMO_PIC_H - h ? tex[(y - (MEMO_PIC_H - h)) * MEMO_PIC_W + x] : TRANSPARENT_TEXEL;
            row[x] = t == TRANSPARENT_TEXEL ? 0 : index[t];
        }
        msg_buf_put(out, row, MEMO_PIC_W);
    }
    return 1;
}

int memo_cover(const MemoSet* disc, const MemoCover* cover, MsgBuf* pic, int* h, char* err)
{
    static int tex[MEMO_PIC_W * MEMO_PIC_H];
    int back_h = cover->back_h;
    int i;
    if (cover->doc >= 0)
    {
        const unsigned char* p;
        long at;
        if (cover->doc >= disc->ndoc)
        {
            snprintf(err, MSG_ERR, "the picture is taken from file 0..%d", disc->ndoc - 1);
            return 0;
        }
        at = disc->at[disc->doc[cover->doc].first];
        p = disc->d + at;
        *h = disc->doc[cover->doc].h;
        msg_buf_put(pic, p, (int)tim_bytes(p, disc->n - at));
        return 1;
    }
    if (back_h != 80 && back_h != 112 && back_h != 128 && back_h != 144)
    {
        snprintf(err, MSG_ERR, "the picture height is 80, 112, 128 or 144");
        return 0;
    }
    if (cover->image && cover->image[0])
    {
        if (!load_image(cover->image, back_h, tex, err))
        {
            return 0;
        }
    }
    else
    {
        for (i = 0; i < MEMO_PIC_W * back_h; i++)
        {
            tex[i] = TRANSPARENT_TEXEL;
        }
    }
    *h = 256 - back_h;
    return put_picture_tim(pic, tex, back_h);
}

static void screen_texel(unsigned char* rgb, int x, int y, unsigned c)
{
    if (c && x >= 0 && x < MSG_SCREEN_W && y >= 0 && y < MSG_SCREEN_H)
    {
        unsigned char* d = rgb + 3 * (y * MSG_SCREEN_W + x);
        d[0] = (unsigned char)((c & 31) << 3);
        d[1] = (unsigned char)((c >> 5 & 31) << 3);
        d[2] = (unsigned char)((c >> 10 & 31) << 3);
    }
}

void memo_preview(const Memo* m, const MsgBuf* pic, const unsigned short* clut, int page, unsigned char* rgb)
{
    int back_h = 256 - m->h;
    int x;
    int y;
    memset(rgb, 0, MSG_SCREEN_W * MSG_SCREEN_H * 3);
    if (pic->n >= 8 + 12 + 2 * MEMO_COLORS + 12 + MEMO_PIC_W * MEMO_PIC_H)
    {
        const unsigned char* texel = pic->p + 8 + rd32(pic->p + 8) + 12;
        for (y = 0; y < back_h; y++)
        {
            for (x = 0; x < MEMO_PIC_W; x++)
            {
                int t = texel[(MEMO_PIC_H - back_h + y) * MEMO_PIC_W + x];
                screen_texel(rgb, MEMO_PIC_X + x, MEMO_PIC_Y + y, rd16(pic->p + 20 + 2 * t));
            }
        }
    }
    if (page < 0 || page >= m->npage)
    {
        return;
    }
    for (y = 0; y < m->h; y++)
    {
        for (x = 0; x < MEMO_W; x++)
        {
            screen_texel(rgb, MEMO_SCREEN_X + x, MEMO_SCREEN_Y + y, clut[m->pix[((size_t)page * m->h + y) * MEMO_W + x]]);
        }
    }
}

/* the lines of MEMO_TABLES.TXT: what to change in the game source for the file now */
static void tables(const MemoSet* disc, const MemoSet* now, MsgBuf* t)
{
    char line[200];
    int moved = disc->ndoc != now->ndoc;
    int i;
    msg_buf_str(t, "Table lines for the new FILES.TIM. Copy them into the project of your locale.\n\n"
                   "1. Bio2\\locale\\<locale>\\MEMO_FPOS.H: replace fits_floc.\n\n");
    snprintf(line, sizeof(line), "fpos fits_floc[%d] =\n{\n", now->nent);
    msg_buf_str(t, line);
    for (i = 0; i < now->nent; i++)
    {
        long sector = now->at[i] / SECTOR;
        snprintf(line, sizeof(line), "    { 0x%08lX, 0x%04lX, 0x%02lX, 0x%02X }%s  // %d //\n", now->size[i],
                 sector & 0xFFFF, sector >> 16 & 0xFF, msg_checksum8(now->d + now->at[i], now->size[i]),
                 i + 1 < now->nent ? "," : "", i);
        msg_buf_str(t, line);
    }
    msg_buf_str(t, "};\n\n2. Bio2\\locale\\<locale>\\MEMO_DATA.H: set these rows of File_data { Page_max, Back_h }.\n");
    if (now->ndoc > MEMO_ORIGINAL)
    {
        snprintf(line, sizeof(line), "   File_data now has %d rows.\n", now->ndoc);
        msg_buf_str(t, line);
    }
    msg_buf_str(t, "\n");
    for (i = 0; i < now->ndoc; i++)
    {
        const MemoDoc* d = &now->doc[i];
        const unsigned char* a = now->d + now->at[d->first + 1];
        int same = i < disc->ndoc && disc->doc[i].count == d->count && disc->doc[i].h == d->h
                   && disc->size[disc->doc[i].first + 1] == now->size[d->first + 1]
                   && !memcmp(disc->d + disc->at[disc->doc[i].first + 1], a, (size_t)now->size[d->first + 1]);
        if (i < disc->ndoc && !moved && disc->doc[i].first != d->first)
        {
            moved = 1;
        }
        if (!same)
        {
            /* a document that keeps spare blank entries counts only up to its last page with text */
            int pages = d->count - 2;
            while (pages > 0)
            {
                long at = now->at[d->first + 1 + pages] + TEXT_HEAD;
                long k = 0;
                while (k < (long)d->h * (MEMO_W / 2) && !now->d[at + k])
                {
                    k++;
                }
                if (k < (long)d->h * (MEMO_W / 2))
                {
                    break;
                }
                pages--;
            }
            snprintf(line, sizeof(line), "    { 0x%04X, 0x%04X }, // %d //\n", pages, 256 - d->h, i);
            msg_buf_str(t, line);
        }
    }
    msg_buf_str(t, "\n3. src\\ST_SUB00.C, file_moji_load, File_offset of your locale: ");
    if (!moved)
    {
        msg_buf_str(t, "no change.\n");
    }
    else
    {
        snprintf(line, sizeof(line), "replace the table.\n\n    static UCHAR File_offset[%d] =\n    {\n", now->ndoc);
        msg_buf_str(t, line);
        for (i = 0; i < now->ndoc; i++)
        {
            snprintf(line, sizeof(line), "        0x%02X%s // %d //\n", now->doc[i].first,
                     i + 1 < now->ndoc ? "," : " ", i);
            msg_buf_str(t, line);
        }
        msg_buf_str(t, "    };\n");
    }
    snprintf(line, sizeof(line), "\n4. FILES.TIM is %ld bytes (the disc's is %ld). Put it at COMMON\\DATA\\FILES.TIM of the disc you\n"
             "   build; when it is larger, the file table (FILE_LOC.H) of the build must be made again.\n", now->n,
             disc->n);
    msg_buf_str(t, line);
    if (now->ndoc > MEMO_ORIGINAL)
    {
        snprintf(line, sizeof(line), "\n5. File %d is item %d: give it a name (namelist entry %d, editable in msg) and place the item\n"
                 "   in a room script (scd) so it can be picked up.\n", MEMO_ORIGINAL, 104 + MEMO_ORIGINAL,
                 104 + MEMO_ORIGINAL);
        msg_buf_str(t, line);
    }
}

/* appends s without carriage returns, ending in a line break */
static void put_lines(MsgBuf* b, const char* s)
{
    int last = 0;
    for (; *s; s++)
    {
        if (*s != '\r')
        {
            msg_buf_byte(b, *s);
            last = *s;
        }
    }
    if (last != '\n')
    {
        msg_buf_byte(b, '\n');
    }
}

static int put_file(const char* dir, const char* name, const MsgBuf* b, const char* root, char* err)
{
    char path[MSG_PATH];
    snprintf(path, sizeof(path), "%s\\%s", dir, name);
    return msg_write_file(path, b->p, b->n, root, err);
}

int memo_export(const char* root, const char* outdir, int stage, int lang, int slot, const MemoCover* cover,
                const char* title, const char* body, char* report, int cap, char* err)
{
    static MemoSet disc;
    static MemoSet prior;
    static MemoSet now;
    static MsgFont font;
    Memo m = {0};
    MsgBuf tim = {0};
    MsgBuf pic = {0};
    MsgBuf text = {0};
    char path[MSG_PATH];
    const MemoSet* base = &disc;
    DWORD at;
    int ok = 0;
    int h = 0;
    at = GetFileAttributesA(outdir);
    if (at == INVALID_FILE_ATTRIBUTES || !(at & FILE_ATTRIBUTE_DIRECTORY))
    {
        snprintf(err, MSG_ERR, "%s is not a folder", outdir);
        return 0;
    }
    snprintf(path, sizeof(path), "%s\\FILES.TIM", outdir);
    if (!msg_path_writable(path, root, err) || !msg_font_load(&font, root, stage, err))
    {
        return 0;
    }
    if (GetFileAttributesA(path) != INVALID_FILE_ATTRIBUTES)
    {
        if (!memo_open(&prior, path, err))
        {
            return 0;
        }
        base = &prior;
    }
    snprintf(path, sizeof(path), "%s\\COMMON\\DATA\\FILES.TIM", root);
    if (!memo_open(&disc, path, err))
    {
        goto done;
    }
    if (slot > MEMO_ORIGINAL)
    {
        snprintf(err, MSG_ERR, "the file number is 0..%d", MEMO_ORIGINAL);
        goto done;
    }
    if (!title[strspn(title, "\r\n ")] || !body[strspn(body, "\r\n ")])
    {
        snprintf(err, MSG_ERR, !title[strspn(title, "\r\n ")] ? "the memo has no title" : "the memo has no text");
        goto done;
    }
    if (!memo_cover(&disc, cover, &pic, &h, err) || !memo_render(&font, lang, title, body, h, &m, err)
        || !memo_build(base, slot, &pic, &m, lang == MSG_LANG_ITALIAN ? font.pal_clut[0] : font.clut[0], &tim, err)
        || !put_file(outdir, "FILES.TIM", &tim, root, err))
    {
        goto done;
    }
    snprintf(path, sizeof(path), "%s\\FILES.TIM", outdir);
    memo_close(&now);
    if (!memo_open(&now, path, err))
    {
        goto done;
    }
    tables(&disc, &now, &text);
    if (!put_file(outdir, "MEMO_TABLES.TXT", &text, root, err))
    {
        goto done;
    }
    {
        static const char* const names[] = {"japanese", "english", "english", "italian"};
        char name[32];
        char head[MSG_PATH + 200];
        char pick[MSG_PATH];
        if (cover->doc >= 0)
        {
            snprintf(pick, sizeof(pick), "%d", cover->doc);
        }
        else
        {
            snprintf(pick, sizeof(pick), "%s", cover->image && cover->image[0] ? cover->image : "none");
        }
        text.n = 0;
        snprintf(head, sizeof(head), "file %d\npicture %s\nheight %d\nstage %d\nlanguage %s\ntitle:\n", slot, pick,
                 256 - h, stage, names[lang & 3]);
        msg_buf_str(&text, head);
        put_lines(&text, title);
        msg_buf_str(&text, "text:\n");
        put_lines(&text, body);
        snprintf(name, sizeof(name), "MEMO_%02d.TXT", slot);
        if (!put_file(outdir, name, &text, root, err))
        {
            goto done;
        }
    }
    snprintf(report, (size_t)cap, "File %d written with %d text page(s) to %s: FILES.TIM and MEMO_TABLES.TXT.%s%s%s",
             slot, m.npage - 1, outdir, slot >= 23 && slot < MEMO_ORIGINAL
             ? " The story sets the page count of this file in STATUS.C." : "", m.warn[0] ? " " : "", m.warn);
    ok = 1;
done:
    memo_close(&disc);
    memo_close(&prior);
    memo_close(&now);
    memo_free(&m);
    msg_buf_free(&tim);
    msg_buf_free(&pic);
    msg_buf_free(&text);
    return ok;
}

int memo_run(const char* spec, const char* root, const char* outdir, int lang, char* report, int cap, char* err)
{
    MsgBuf title = {0};
    MsgBuf body = {0};
    MsgBuf* into = NULL;
    MemoCover cover = {-1, NULL, 112};
    char image[MSG_PATH];
    const char* p = spec;
    int slot = -1;
    int stage = 1;
    int line = 0;
    int ok = 0;
    image[0] = 0;
    if (!memcmp(p, "\xEF\xBB\xBF", 3))
    {
        p += 3;
    }
    while (*p)
    {
        const char* end = strchr(p, '\n');
        int n = (int)(end ? end - p : (long long)strlen(p));
        int len = n && p[n - 1] == '\r' ? n - 1 : n;
        char one[MSG_PATH];
        line++;
        snprintf(one, sizeof(one), "%.*s", len, p);
        if (!strcmp(one, "title:"))
        {
            into = &title;
        }
        else if (!strcmp(one, "text:"))
        {
            into = &body;
        }
        else if (into)
        {
            msg_buf_put(into, p, len);
            msg_buf_byte(into, '\n');
        }
        else if (!strncmp(one, "file ", 5))
        {
            slot = atoi(one + 5);
        }
        else if (!strncmp(one, "picture ", 8))
        {
            const char* v = one + 8;
            if (*v >= '0' && *v <= '9' && strlen(v) <= 2)
            {
                cover.doc = atoi(v);
            }
            else if (strcmp(v, "none"))
            {
                snprintf(image, sizeof(image), "%s", v);
                cover.image = image;
            }
        }
        else if (!strncmp(one, "height ", 7))
        {
            cover.back_h = atoi(one + 7);
        }
        else if (!strncmp(one, "stage ", 6))
        {
            stage = atoi(one + 6);
        }
        else if (!strncmp(one, "language ", 9))
        {
            lang = !strcmp(one + 9, "japanese") ? MSG_LANG_JAPANESE
                   : !strcmp(one + 9, "italian") ? MSG_LANG_ITALIAN
                                                 : MSG_LANG_ENGLISH;
        }
        else if (*one)
        {
            snprintf(err, MSG_ERR, "line %d of the memo file is not understood: %.60s", line, one);
            goto done;
        }
        p = end ? end + 1 : p + n;
    }
    if (slot < 0 || !title.n || !body.n)
    {
        snprintf(err, MSG_ERR, "the memo file needs a \"file n\" line, a title: and a text:");
        goto done;
    }
    msg_buf_byte(&title, 0);
    msg_buf_byte(&body, 0);
    ok = memo_export(root, outdir, stage, lang, slot, &cover, (const char*)title.p, (const char*)body.p, report, cap,
                     err);
done:
    msg_buf_free(&title);
    msg_buf_free(&body);
    return ok;
}
