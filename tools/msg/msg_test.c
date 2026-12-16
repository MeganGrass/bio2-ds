/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *  SLES-00975 (Leon), SLES-10975 (Claire)
 *  SLES-00974 (Leon), SLES-10974 (Claire)
 *  SLES-00973 (Leon), SLES-10973 (Claire)
 *
 *  tools\msg\msg_test.c
 */

/*
    The automation mode: msg --gui-test <script> [--gui-log <file>] runs a script against the real window.
    A driver thread sends each line to the window thread (WM_APP_TEST). The log has one line per
    command: OK <n> <command> or FAIL <n> <command>: <why>; the exit code is the number of failed
    commands (99 when the time limit passed).

    The window is off the screen and never activated, messages go only to windows of this process,
    nothing is injected into the input queues, the clipboard, Explorer and the common dialogs are not
    used, and a watchdog ends the process after 30 s. The log is written under the rules of
    msg_write_file; when it may not be, the run ends with exit code 2 before the script starts.

    One command per line, # starts a comment, arguments are quoted with "; in the quoted text of
    type and settext, \n is a line break and \" a quote:

        open <path> [table]       room <PLn/ROOMxxxx> | <file name>     table <name>       entry <n>
        click <PLn/ROOMxxxx> (selects the tree item)   key escape [bytes|output]   endsession
        type <text>               settext <text>       caret <n>        cmd <name>         insert <row>
        page <n>                  stage <0..7>         item <n>         tab <name>         theme light|dark
        dlg set <text> | dlg setq <text> | dlg <button>   pick <path>      save <path>        import <path>
        export text|raw|png <path>                     result <row>     problem <row>      tick
        screenshot <path> [dialog]
        expect dirty|errors|problems|warnings|entry|pages|results|probentry <n>      expect tree <substring>
        expect text|title|status|info|output|dialognote <substring>    expect dialog 0|1
        expect exists <path> 0|1  expect same <a> <b>  expect no-foreground
    A leading ! says that the command is expected to fail.
*/

#include "msg_gui.h"

#define TEST_LIMIT_MS 30000     /* the watchdog ends the process after this time */

typedef struct
{
    char line[2048];            /* script line, without a leading ! */
    int rc;                     /* 0 when the command succeeded */
    char msg[600];              /* why it failed */
} TestCall;

static FILE* g_log;
static char g_script[MAXP];

static int grab(const char* path, HWND h)
{
    RECT r;
    BITMAPINFO bi;
    void* bits = NULL;
    void* drawn = NULL;
    HDC dc;
    HDC mem;
    HBITMAP bmp;
    HBITMAP bmp2;
    HGDIOBJ old;
    POINT org = {0, 0};
    RECT client;
    unsigned char* rgb;
    MsgBuf png = {0};
    char err[MSG_ERR];
    int w;
    int hh;
    int x;
    int y;
    int ok = 0;
    GetWindowRect(h, &r);
    w = r.right - r.left;
    hh = r.bottom - r.top;
    memset(&bi, 0, sizeof(bi));
    bi.bmiHeader.biSize = sizeof(bi.bmiHeader);
    bi.bmiHeader.biWidth = w;
    bi.bmiHeader.biHeight = -hh;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    dc = GetDC(NULL);
    mem = CreateCompatibleDC(dc);
    bmp = CreateDIBSection(dc, &bi, DIB_RGB_COLORS, &bits, NULL, 0);
    bmp2 = CreateDIBSection(dc, &bi, DIB_RGB_COLORS, &drawn, NULL, 0);
    old = SelectObject(mem, bmp);
    for (x = 0; x < 2; x++)
    {
        DwmFlush();
        Sleep(30);
        PrintWindow(h, mem, 2);
    }
    /* the client area is what the controls draw themselves, the frame comes from the compositor */
    GetClientRect(h, &client);
    ClientToScreen(h, &org);
    SelectObject(mem, bmp2);
    PrintWindow(h, mem, 0);
    GdiFlush();
    if (bits && drawn && org.x >= r.left && org.y >= r.top && org.x - r.left + client.right <= w
        && org.y - r.top + client.bottom <= hh)
    {
        for (y = org.y - r.top; y < org.y - r.top + client.bottom; y++)
        {
            size_t at = ((size_t)y * (size_t)w + (size_t)(org.x - r.left)) * 4;
            memcpy((unsigned char*)bits + at, (unsigned char*)drawn + at, (size_t)client.right * 4);
        }
    }
    rgb = (unsigned char*)malloc((size_t)w * (size_t)hh * 3);
    if (rgb && bits)
    {
        const unsigned char* s = (const unsigned char*)bits;
        for (x = 0; x < w * hh; x++)
        {
            rgb[x * 3] = s[x * 4 + 2];
            rgb[x * 3 + 1] = s[x * 4 + 1];
            rgb[x * 3 + 2] = s[x * 4];
        }
        msg_png(rgb, w, hh, 1, &png);
        ok = msg_write_file(path, png.p, png.n, ui_guard_root(), err);
    }
    free(rgb);
    msg_buf_free(&png);
    SelectObject(mem, old);
    DeleteObject(bmp);
    DeleteObject(bmp2);
    DeleteDC(mem);
    ReleaseDC(NULL, dc);
    return ok;
}

static int tokenize(const char* line, char* buf, size_t cap, char** argv, int max)
{
    int n = 0;
    size_t k = 0;
    const char* p = line;
    while (*p && n < max)
    {
        int inq = 0;
        int escapes;
        while (*p == ' ' || *p == '\t')
        {
            p++;
        }
        if (!*p)
        {
            break;
        }
        /* only the text of type and settext has escapes: paths keep their backslashes */
        escapes = n && (!strcmp(argv[0], "type") || !strcmp(argv[0], "settext") || !strcmp(argv[0], "memo"));
        argv[n++] = buf + k;
        while (*p && (inq || (*p != ' ' && *p != '\t')) && k + 2 < cap)
        {
            if (*p == '"')
            {
                inq = !inq;
                p++;
            }
            else if (inq && escapes && *p == '\\' && (p[1] == 'n' || p[1] == '"'))
            {
                p++;
                if (*p == 'n')
                {
                    buf[k++] = '\r';
                    buf[k++] = '\n';
                }
                else
                {
                    buf[k++] = '"';
                }
                p++;
            }
            else
            {
                buf[k++] = *p++;
            }
        }
        buf[k++] = 0;
    }
    return n;
}

static int window_has(HWND h, const char* what, char* msg, size_t cap)
{
    int n = GetWindowTextLengthW(h);
    wchar_t* w = (wchar_t*)malloc((size_t)(n + 1) * sizeof(wchar_t));
    char* u = (char*)malloc((size_t)n * 4 + 1);
    int ok = 0;
    if (w && u)
    {
        w[0] = 0;
        GetWindowTextW(h, w, n + 1);
        wu8(w, u, n * 4 + 1);
        ok = strstr(u, what) != NULL;
        if (!ok)
        {
            snprintf(msg, cap, "no \"%s\" in \"%.300s\"", what, u);
        }
    }
    free(w);
    free(u);
    return ok;
}

static int number_is(const char* what, int have, const char* want, char* msg, size_t cap)
{
    if (have != atoi(want))
    {
        snprintf(msg, cap, "%s is %d", what, have);
        return 0;
    }
    return 1;
}

static int expect(int argc, char** argv, char* msg, size_t cap)
{
    const char* k = argv[1];
    const char* v = argc > 2 ? argv[2] : "";
    int errors = doc_errors();
    if (!strcmp(k, "probentry"))
    {
        return number_is(k, A.nprob ? A.prob[0].entry : -1, v, msg, cap);
    }
    if (!strcmp(k, "tree"))
    {
        TVITEMW it;
        wchar_t w[200];
        char u[600];
        memset(&it, 0, sizeof(it));
        it.mask = TVIF_TEXT;
        it.hItem = TreeView_GetSelection(A.tree);
        it.pszText = w;
        it.cchTextMax = 200;
        w[0] = 0;
        if (it.hItem)
        {
            SendMessageW(A.tree, TVM_GETITEMW, 0, (LPARAM)&it);
        }
        wu8(it.pszText, u, sizeof(u));
        snprintf(msg, cap, "the tree is on \"%.300s\"", u);
        return strstr(u, v) != NULL;
    }
    if (!strcmp(k, "dirty"))
    {
        return number_is(k, doc_dirty(), v, msg, cap);
    }
    if (!strcmp(k, "errors"))
    {
        return number_is(k, errors, v, msg, cap);
    }
    if (!strcmp(k, "warnings"))
    {
        return number_is(k, A.nprob - errors, v, msg, cap);
    }
    if (!strcmp(k, "problems"))
    {
        return number_is(k, A.nprob, v, msg, cap);
    }
    if (!strcmp(k, "entry"))
    {
        return number_is(k, A.cur_entry, v, msg, cap);
    }
    if (!strcmp(k, "pages"))
    {
        return number_is(k, A.layout_info.pages, v, msg, cap);
    }
    if (!strcmp(k, "results"))
    {
        return number_is(k, A.nres, v, msg, cap);
    }
    if (!strcmp(k, "dialog"))
    {
        return number_is(k, A.dlg != NULL, v, msg, cap);
    }
    if (!strcmp(k, "dialognote"))
    {
        return A.dlg && window_has(GetDlgItem(A.dlg, 12), v, msg, cap);
    }
    if (!strcmp(k, "text"))
    {
        return window_has(A.edit, v, msg, cap);
    }
    if (!strcmp(k, "title"))
    {
        return window_has(A.hwnd, v, msg, cap);
    }
    if (!strcmp(k, "info"))
    {
        return window_has(A.info, v, msg, cap);
    }
    if (!strcmp(k, "output"))
    {
        return window_has(A.output, v, msg, cap);
    }
    if (!strcmp(k, "status"))
    {
        wchar_t w[700];
        char u[1400];
        w[0] = 0;
        SendMessageW(A.status, SB_GETTEXTW, 0, (LPARAM)w);
        wu8(w, u, sizeof(u));
        snprintf(msg, cap, "status is \"%.400s\"", u);
        if (!strstr(u, v))
        {
            return 0;
        }
        msg[0] = 0;
        return 1;
    }
    if (!strcmp(k, "exists") && argc > 3)
    {
        return number_is(k, GetFileAttributesA(v) != INVALID_FILE_ATTRIBUTES, argv[3], msg, cap);
    }
    if (!strcmp(k, "same") && argc > 3)
    {
        unsigned char* a = NULL;
        unsigned char* b = NULL;
        long an = 0;
        long bn = 0;
        char err[MSG_ERR];
        int ok = msg_read_file(v, &a, &an, err) && msg_read_file(argv[3], &b, &bn, err) && an == bn
                 && !memcmp(a, b, (size_t)an);
        free(a);
        free(b);
        snprintf(msg, cap, "%s", ok ? "" : "the files differ");
        return ok;
    }
    if (!strcmp(k, "no-foreground"))
    {
        /* only the process id of the foreground window is read */
        DWORD pid = 0;
        HWND fg = GetForegroundWindow();
        if (fg)
        {
            GetWindowThreadProcessId(fg, &pid);
        }
        return pid != GetCurrentProcessId();
    }
    snprintf(msg, cap, "unknown expectation");
    return 0;
}

static int table_index(const char* name)
{
    int i;
    for (i = 0; A.doc.loaded && i < A.doc.file.ntab; i++)
    {
        if (!_stricmp(A.doc.file.tab[i].name, name))
        {
            return i;
        }
    }
    return -1;
}

/* 1 on success */
static int run(int argc, char** argv, char* msg, size_t cap)
{
    const char* c = argv[0];
    const char* v = argc > 1 ? argv[1] : "";
    wchar_t w[2048];
    if (!strcmp(c, "expect") && argc > 1)
    {
        return expect(argc, argv, msg, cap);
    }
    if (!strcmp(c, "screenshot") && argc > 1)
    {
        HWND h = argc > 2 ? A.dlg : A.hwnd;
        RedrawWindow(A.hwnd, NULL, NULL, RDW_INVALIDATE | RDW_ALLCHILDREN | RDW_UPDATENOW);
        return h && grab(v, h);
    }
    if (!strcmp(c, "theme"))
    {
        ui_command(!strcmp(v, "dark") ? ID_THEME_DARK : ID_THEME_LIGHT);
        return 1;
    }
    if (!strcmp(c, "pick"))
    {
        snprintf(A.pick_path, MAXP, "%s", v);
        return 1;
    }
    if (!strcmp(c, "dlg") && argc > 1)
    {
        if (!strcmp(v, "setq") && argc > 2)
        {
            char quoted[MAXP + 3];
            snprintf(quoted, sizeof(quoted), "\"%s\"", argv[2]);
            return dlg_set(quoted);
        }
        return !strcmp(v, "set") ? dlg_set(argc > 2 ? argv[2] : "") : dlg_press(v);
    }
    if (!strcmp(c, "memo") && argc > 2)
    {
        return dlg_memo_set(v, argv[2]);
    }
    if (!strcmp(c, "fieldkey") && argc > 1)
    {
        /* Ctrl+key on the text field of the memo window, or of the editor without one */
        HWND e = A.dlg ? GetDlgItem(A.dlg, 10) : A.edit;
        unsigned vk = !_stricmp(v, "backspace") ? VK_BACK : !_stricmp(v, "delete") ? VK_DELETE
                                                     : (unsigned)(v[0] & ~0x20);
        if (argc > 2)
        {
            SendMessageW(e, EM_SETSEL, (WPARAM)atoi(argv[2]), (LPARAM)atoi(argv[2]));
        }
        return e && ui_edit_key(e, vk, 1, 0);
    }
    if (!strcmp(c, "cmd"))
    {
        int id = ui_command_by_name(v);
        if (id)
        {
            ui_command(id);
        }
        return id != 0;
    }
    /* the rest acts on the main window, which a dialog disables */
    if (A.dlg && !IsWindowEnabled(A.hwnd))
    {
        snprintf(msg, cap, "a dialog is open");
        return 0;
    }
    if (!strcmp(c, "open") && argc > 1)
    {
        doc_open(v, argc > 2 ? argv[2] : "");
        return A.doc.loaded && (A.dlg || !_stricmp(A.doc.file.path, v));
    }
    if ((!strcmp(c, "room") || !strcmp(c, "click")) && argc > 1)
    {
        int i;
        char want[MAXP];
        char* s;
        snprintf(want, MAXP, "\\%s", v);
        for (s = want; *s; s++)
        {
            *s = *s == '/' ? '\\' : *s;
        }
        for (i = 0; i < A.nnode; i++)
        {
            char have[MAXP];
            char* dot;
            snprintf(have, MAXP, "%s", A.node[i].path);
            dot = strrchr(have, '.');
            if (dot && !_stricmp(dot, ".rdt"))
            {
                *dot = 0;
                dot = strstr(have, "\\RDT\\");
                if (dot)
                {
                    memmove(dot, dot + 4, strlen(dot + 4) + 1);
                }
            }
            if (strlen(have) >= strlen(want) && !_stricmp(have + strlen(have) - strlen(want), want))
            {
                if (c[0] == 'c')
                {
                    TreeView_SelectItem(A.tree, A.node[i].item);
                }
                else
                {
                    doc_open(A.node[i].path, A.node[i].table);
                }
                return 1;
            }
        }
        snprintf(msg, cap, "not in the tree");
        return 0;
    }
    if (!strcmp(c, "table"))
    {
        int t = table_index(v);
        if (t >= 0)
        {
            view_select(t, 0);
        }
        return t >= 0;
    }
    if (!strcmp(c, "entry"))
    {
        int e = atoi(v);
        view_select(A.cur_table, e);
        return A.cur_entry == e;
    }
    if (!strcmp(c, "type") || !strcmp(c, "settext"))
    {
        if (c[0] == 's')
        {
            SendMessageW(A.edit, EM_SETSEL, 0, -1);
        }
        u8w(v, w, 2048);
        SendMessageW(A.edit, EM_REPLACESEL, TRUE, (LPARAM)w);
        return 1;
    }
    if (!strcmp(c, "tick"))
    {
        doc_undo_break();
        return 1;
    }
    if (!strcmp(c, "key") && !strcmp(v, "escape"))
    {
        /* posted to the tool's own control, so that it passes through the message loop */
        const char* to = argc > 2 ? argv[2] : "";
        HWND h = !strcmp(to, "bytes") ? A.bytes : !strcmp(to, "output") ? A.output : A.edit;
        return PostMessageW(h, WM_KEYDOWN, VK_ESCAPE, 0) != 0;
    }
    if (!strcmp(c, "endsession"))
    {
        /* succeeds when the window allows the session to end */
        return SendMessageW(A.hwnd, WM_QUERYENDSESSION, 0, 0) != 0;
    }
    if (!strcmp(c, "caret"))
    {
        SendMessageW(A.edit, EM_SETSEL, (WPARAM)atoi(v), (LPARAM)atoi(v));
        return 1;
    }
    if (!strcmp(c, "insert"))
    {
        view_insert_code(atoi(v));
        return 1;
    }
    if (!strcmp(c, "page"))
    {
        view_set_page(atoi(v) - 1);
        return A.page == atoi(v) - 1;
    }
    if (!strcmp(c, "stage"))
    {
        ui_command(ID_STAGE_AUTO + atoi(v));
        return 1;
    }
    if (!strcmp(c, "item"))
    {
        A.item_no = atoi(v);
        SendMessageW(A.item, CB_SETCURSEL, (WPARAM)A.item_no, 0);
        view_preview_update();
        return 1;
    }
    if (!strcmp(c, "tab"))
    {
        static const char* const tabs[TAB_COUNT] = {"problems", "codes", "bytes", "output", "results"};
        int i;
        for (i = 0; i < TAB_COUNT; i++)
        {
            if (!strcmp(v, tabs[i]))
            {
                view_show_tab(i);
                return 1;
            }
        }
        return 0;
    }
    if (!strcmp(c, "save") && argc > 1)
    {
        return doc_save(v);
    }
    if (!strcmp(c, "import") && argc > 1)
    {
        return doc_import(v);
    }
    if (!strcmp(c, "export") && argc > 2)
    {
        return doc_export(!strcmp(v, "text") ? ID_EXPORT_TEXT : !strcmp(v, "raw") ? ID_EXPORT_RAW : ID_EXPORT_PNG, argv[2]);
    }
    if (!strcmp(c, "result"))
    {
        view_open_result(atoi(v));
        return 1;
    }
    if (!strcmp(c, "problem"))
    {
        view_open_problem(atoi(v));
        return atoi(v) < A.nprob;
    }
    snprintf(msg, cap, "unknown command");
    return 0;
}

LRESULT test_dispatch(LPARAM lp)
{
    TestCall* t = (TestCall*)lp;
    char buf[4096];
    char* argv[8];
    int argc = tokenize(t->line, buf, sizeof(buf), argv, 8);
    t->msg[0] = 0;
    t->rc = argc ? !run(argc, argv, t->msg, sizeof(t->msg)) : 0;
    ui_refresh();
    return 0;
}

static void log_line(const char* fmt, ...)
{
    char b[3000];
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

static DWORD WINAPI watchdog(LPVOID p)
{
    (void)p;
    Sleep(TEST_LIMIT_MS);
    log_line("TIMEOUT: the %d ms limit of the session passed", TEST_LIMIT_MS);
    ExitProcess(99);
}

static DWORD WINAPI driver(LPVOID p)
{
    unsigned char* data = NULL;
    long n;
    char err[MSG_ERR];
    char* ln;
    char* save = NULL;
    static TestCall tc;
    int num = 0;
    int fails = 0;
    DWORD pid = 0;
    (void)p;
    Sleep(200);
    GetWindowThreadProcessId(A.hwnd, &pid);
    if (pid != GetCurrentProcessId())
    {
        ExitProcess(98);
    }
    if (!msg_read_file(g_script, &data, &n, err))
    {
        log_line("FAIL 0 %s", err);
        fails = 1;
    }
    for (ln = data ? strtok_s((char*)data, "\r\n", &save) : NULL; ln; ln = strtok_s(NULL, "\r\n", &save))
    {
        const char* s = ln;
        int inverted;
        while (*s == ' ' || *s == '\t')
        {
            s++;
        }
        if (!*s || *s == '#')
        {
            continue;
        }
        num++;
        inverted = *s == '!';
        snprintf(tc.line, sizeof(tc.line), "%s", s + inverted);
        SendMessageW(A.hwnd, WM_APP_TEST, 0, (LPARAM)&tc);
        if ((tc.rc != 0) != inverted)
        {
            fails++;
            log_line("FAIL %d %s: %s", num, s, tc.msg);
        }
        else
        {
            log_line("OK %d %s", num, s);
        }
        Sleep(20);
    }
    log_line("DONE: %d commands, %d failed", num, fails);
    free(data);
    A.cmd_result = fails;
    A.force_close = 1;
    PostMessageW(A.hwnd, WM_CLOSE, 0, 0);
    return 0;
}

int test_start_driver(const char* script)
{
    wchar_t w[MAXP];
    char err[MSG_ERR];
    snprintf(g_script, MAXP, "%s", script);
    if (A.test_log_path[0])
    {
        /*
            The guarded writer first puts a new empty file at the path, so that appending cannot reach a
            file inside a disc folder through a hard link.
        */
        if (!msg_write_file(A.test_log_path, "", 0, ui_guard_root(), err))
        {
            fprintf(stderr, "msg: %s: %s\n", A.test_log_path, err);
            return 0;
        }
        u8w(A.test_log_path, w, MAXP);
        g_log = _wfopen(w, L"ab");
    }
    CloseHandle(CreateThread(NULL, 0, watchdog, NULL, 0, NULL));
    CloseHandle(CreateThread(NULL, 0, driver, NULL, 0, NULL));
    return 1;
}
