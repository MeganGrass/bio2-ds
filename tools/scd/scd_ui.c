/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  tools\scd\scd_ui.c
 */

/*
    main window of the editor: menus, toolbar, status bar, splitters, layout, settings, the command
    dispatcher and the message loop; the document is in scd_doc.c, the editor control in scd_edit.c, the
    docked panes in scd_panes.c, the dialogs in scd_dlg.c and the automation driver in scd_test.c
 */

#include "scd_gui.h"

#pragma comment(lib, "user32.lib")
#pragma comment(lib, "gdi32.lib")
#pragma comment(lib, "comctl32.lib")
#pragma comment(lib, "comdlg32.lib")
#pragma comment(lib, "shell32.lib")
#pragma comment(lib, "ole32.lib")
#pragma comment(lib, "oleaut32.lib")
#pragma comment(lib, "uuid.lib")
#pragma comment(lib, "advapi32.lib")
#pragma comment(lib, "dwmapi.lib")
#pragma comment(lib, "uxtheme.lib")

App A;
HWND g_modeless;

static const wchar_t kMainClass[] = L"ScdMainWnd";
static const wchar_t kSplitClass[] = L"ScdSplit";
static const wchar_t kCapClass[] = L"ScdCaption";
static const wchar_t kGutterClass[] = L"ScdGutter";

/* ------------------------------------------------------------------------------- strings */

int u8w_fits(const char* s, int cap)
{
    int n = MultiByteToWideChar(CP_UTF8, 0, s, -1, NULL, 0);
    return n > 0 && n <= cap;
}

void u8w(const char* s, wchar_t* w, int cap)
{
    if (cap <= 0)
    {
        return;
    }
    if (!MultiByteToWideChar(CP_UTF8, 0, s, -1, w, cap))
    {
        w[0] = 0;
    }
    w[cap - 1] = 0;
}

void wu8(const wchar_t* w, char* s, int cap)
{
    if (cap <= 0)
    {
        return;
    }
    if (!WideCharToMultiByte(CP_UTF8, 0, w, -1, s, cap, NULL, NULL))
    {
        s[0] = 0;
    }
    s[cap - 1] = 0;
}

char* w_to_u8(const wchar_t* w, int wlen, int* outlen)
{
    int n = WideCharToMultiByte(CP_UTF8, 0, w, wlen, NULL, 0, NULL, NULL);
    char* s = (char*)malloc((size_t)n + 1);
    if (!s)
    {
        return NULL;
    }
    if (n > 0)
    {
        WideCharToMultiByte(CP_UTF8, 0, w, wlen, s, n, NULL, NULL);
    }
    s[n] = 0;
    if (outlen)
    {
        *outlen = n;
    }
    return s;
}

wchar_t* u8_to_w(const char* s, int len, int* outlen)
{
    int n = MultiByteToWideChar(CP_UTF8, 0, s, len, NULL, 0);
    wchar_t* w = (wchar_t*)malloc(((size_t)n + 1) * sizeof(wchar_t));
    if (!w)
    {
        return NULL;
    }
    if (n > 0)
    {
        MultiByteToWideChar(CP_UTF8, 0, s, len, w, n);
    }
    w[n] = 0;
    if (outlen)
    {
        *outlen = n;
    }
    return w;
}

const char* path_name(const char* p)
{
    const char* a = strrchr(p, '\\');
    const char* b = strrchr(p, '/');
    if (b > a)
    {
        a = b;
    }
    return a ? a + 1 : p;
}

void path_dir(const char* p, char* out, size_t cap)
{
    const char* n = path_name(p);
    size_t l = (size_t)(n - p);
    if (l && l < cap)
    {
        /* the root of a drive keeps its separator: "C:" alone names the current directory of that drive */
        size_t keep = (l == 3 && p[1] == ':') ? l : l - 1;
        memcpy(out, p, keep);
        out[keep] = 0;
    }
    else
    {
        out[0] = 0;
    }
}

int dpi_of(void)
{
    return A.dpi ? A.dpi : 96;
}

int dp(int v)
{
    return MulDiv(v, dpi_of(), 96);
}

/* ------------------------------------------------------------------------------- settings */

static int ini_int(const wchar_t* sec, const wchar_t* key, int def)
{
    wchar_t w[MAXP];
    return GetPrivateProfileIntW(sec, key, def, (u8w(A.ini_path, w, MAXP), w));
}

static void ini_str(const wchar_t* sec, const wchar_t* key, char* out, size_t cap, const char* def)
{
    wchar_t ini[MAXP];
    wchar_t v[MAXP];
    wchar_t d[MAXP];
    u8w(A.ini_path, ini, MAXP);
    u8w(def, d, MAXP);
    GetPrivateProfileStringW(sec, key, d, v, MAXP, ini);
    wu8(v, out, (int)cap);
}

static void ini_put_str(const wchar_t* sec, const wchar_t* key, const char* v)
{
    wchar_t ini[MAXP];
    wchar_t w[MAXP];
    u8w(A.ini_path, ini, MAXP);
    u8w(v, w, MAXP);
    WritePrivateProfileStringW(sec, key, w, ini);
}

static void ini_put_int(const wchar_t* sec, const wchar_t* key, int v)
{
    wchar_t ini[MAXP];
    wchar_t w[32];
    u8w(A.ini_path, ini, MAXP);
    swprintf(w, 32, L"%d", v);
    WritePrivateProfileStringW(sec, key, w, ini);
}

static void settings_defaults(void)
{
    Settings* s = &A.S;
    memset(s, 0, sizeof(*s));
    wcscpy(s->font, L"Consolas");
    s->font_size = 10;
    s->theme = 0;
    s->linenums = 1;
    s->wordwrap = 0;
    s->autoindent = 1;
    s->livecheck = 1;
    s->debounce = 350;
    s->zoom = 100;
    s->backup = 1;
    s->sidecar = 0;
    s->recent_max = 10;
    s->win_x = CW_USEDEFAULT;
    s->win_y = CW_USEDEFAULT;
    s->win_w = 1280;
    s->win_h = 800;
    s->leftw = 320;
    s->bottomh = 150;
    s->showleft = 1;
    s->showbottom = 1;
    s->railopen = 0;
    s->showstatus = 1;
}

void settings_load(void)
{
    Settings* s = &A.S;
    int i;
    char buf[MAXP];
    wchar_t key[32];
    if (!A.ini_path[0])
    {
        return;
    }
    ini_str(L"Paths", L"DefDir", s->defdir, sizeof(s->defdir), "");
    for (i = 0; i < SCD_MAX_INC; i++)
    {
        swprintf(key, 32, L"Include%d", i);
        ini_str(L"Paths", key, buf, sizeof(buf), "");
        if (buf[0] && s->n_inc < SCD_MAX_INC)
        {
            snprintf(s->inc[s->n_inc++], MAXP, "%s", buf);
        }
    }
    ini_str(L"Paths", L"Disc", buf, sizeof(buf), "Auto");
    s->disc = !_stricmp(buf, "Leon") ? 1 : !_stricmp(buf, "Claire") ? 2 : 0;
    ini_str(L"Paths", L"Region", buf, sizeof(buf), "Auto");
    s->region = !_stricmp(buf, "USA") ? FLOC_USA : !_stricmp(buf, "Japan") ? FLOC_JAPAN : !_stricmp(buf, "Italy") ? FLOC_ITALY : !_stricmp(buf, "Germany") ? FLOC_GERMANY : !_stricmp(buf, "France") ? FLOC_FRANCE : !_stricmp(buf, "Spain") ? FLOC_SPAIN : !_stricmp(buf, "UK") ? FLOC_UK : 0;
    ini_str(L"Paths", L"LastOpenDir", s->last_open_dir, sizeof(s->last_open_dir), "");
    ini_str(L"Paths", L"LastSaveDir", s->last_save_dir, sizeof(s->last_save_dir), "");
    ini_str(L"Paths", L"LastBaseRdt", s->last_base, sizeof(s->last_base), "");
    ini_str(L"Paths", L"LastVerifyDir", s->last_verify_dir, sizeof(s->last_verify_dir), "");
    {
        wchar_t ini[MAXP];
        u8w(A.ini_path, ini, MAXP);
        GetPrivateProfileStringW(L"Editor", L"Font", L"Consolas", s->font, 40, ini);
    }
    s->font_size = ini_int(L"Editor", L"FontSize", s->font_size);
    ini_str(L"Editor", L"Theme", buf, sizeof(buf), "Auto");
    s->theme = !_stricmp(buf, "Light") ? 1 : !_stricmp(buf, "Dark") ? 2 : 0;
    s->linenums = ini_int(L"Editor", L"LineNumbers", s->linenums);
    s->wordwrap = ini_int(L"Editor", L"WordWrap", s->wordwrap);
    s->autoindent = ini_int(L"Editor", L"AutoIndent", s->autoindent);
    s->livecheck = ini_int(L"Editor", L"LiveCheck", s->livecheck);
    s->debounce = ini_int(L"Editor", L"DebounceMs", s->debounce);
    s->zoom = ini_int(L"Editor", L"Zoom", s->zoom);
    s->backup = ini_int(L"Save", L"BackupOnFirstSave", s->backup);
    s->sidecar = ini_int(L"Save", L"WriteCSidecar", s->sidecar);
    s->recent_max = ini_int(L"Editor", L"RecentCount", s->recent_max);
    s->win_x = ini_int(L"Window", L"X", s->win_x);
    s->win_y = ini_int(L"Window", L"Y", s->win_y);
    s->win_w = ini_int(L"Window", L"W", s->win_w);
    s->win_h = ini_int(L"Window", L"H", s->win_h);
    s->maximized = ini_int(L"Window", L"Maximized", 0);
    s->leftw = ini_int(L"Window", L"LeftW", s->leftw);
    s->bottomh = ini_int(L"Window", L"BottomH", s->bottomh);
    s->lefttab = ini_int(L"Window", L"LeftTab", 0);
    s->bottomtab = ini_int(L"Window", L"BottomTab", 0);
    s->showleft = ini_int(L"Window", L"ShowLeft", 1);
    s->showbottom = ini_int(L"Window", L"ShowBottom", 1);
    s->railopen = ini_int(L"Window", L"RailOpen", 0);
    s->showstatus = ini_int(L"Window", L"ShowStatus", 1);
    for (i = 0; i < 10; i++)
    {
        swprintf(key, 32, L"File%d", i);
        ini_str(L"Recent", key, s->recent[i], MAXP, "");
    }
    if (s->font_size < 6 || s->font_size > 48)
    {
        s->font_size = 10;
    }
    if (s->debounce < 20 || s->debounce > 5000)
    {
        s->debounce = 350;
    }
    if (s->recent_max < 1 || s->recent_max > 10)
    {
        s->recent_max = 10;
    }
    for (i = s->recent_max; i < 10; i++)
    {
        s->recent[i][0] = 0;
    }
    if (s->zoom < 20 || s->zoom > 500)
    {
        s->zoom = 100;
    }
}

void settings_save(void)
{
    Settings* s = &A.S;
    int i;
    wchar_t key[32];
    wchar_t ini[MAXP];
    if (!A.ini_path[0])
    {
        return;
    }
    {
        /* the ini directory must exist when it is under %APPDATA% */
        char dir[MAXP];
        wchar_t wd[MAXP];
        path_dir(A.ini_path, dir, sizeof(dir));
        u8w(dir, wd, MAXP);
        if (dir[0])
        {
            CreateDirectoryW(wd, NULL);
        }
    }
    u8w(A.ini_path, ini, MAXP);
    ini_put_str(L"Paths", L"DefDir", s->defdir);
    for (i = 0; i < SCD_MAX_INC; i++)
    {
        swprintf(key, 32, L"Include%d", i);
        ini_put_str(L"Paths", key, i < s->n_inc ? s->inc[i] : "");
    }
    ini_put_str(L"Paths", L"Disc", s->disc == 1 ? "Leon" : s->disc == 2 ? "Claire" : "Auto");
    ini_put_str(L"Paths", L"Region", s->region == FLOC_USA ? "USA" : s->region == FLOC_JAPAN ? "Japan" : s->region == FLOC_ITALY ? "Italy" : s->region == FLOC_GERMANY ? "Germany" : s->region == FLOC_FRANCE ? "France" : s->region == FLOC_SPAIN ? "Spain" : s->region == FLOC_UK ? "UK" : "Auto");
    ini_put_str(L"Paths", L"LastOpenDir", s->last_open_dir);
    ini_put_str(L"Paths", L"LastSaveDir", s->last_save_dir);
    ini_put_str(L"Paths", L"LastBaseRdt", s->last_base);
    ini_put_str(L"Paths", L"LastVerifyDir", s->last_verify_dir);
    WritePrivateProfileStringW(L"Editor", L"Font", s->font, ini);
    ini_put_int(L"Editor", L"FontSize", s->font_size);
    ini_put_str(L"Editor", L"Theme", s->theme == 1 ? "Light" : s->theme == 2 ? "Dark" : "Auto");
    ini_put_int(L"Editor", L"LineNumbers", s->linenums);
    ini_put_int(L"Editor", L"WordWrap", s->wordwrap);
    ini_put_int(L"Editor", L"AutoIndent", s->autoindent);
    ini_put_int(L"Editor", L"LiveCheck", s->livecheck);
    ini_put_int(L"Editor", L"DebounceMs", s->debounce);
    ini_put_int(L"Editor", L"Zoom", s->zoom);
    ini_put_int(L"Save", L"BackupOnFirstSave", s->backup);
    ini_put_int(L"Save", L"WriteCSidecar", s->sidecar);
    ini_put_int(L"Editor", L"RecentCount", s->recent_max);
    ini_put_int(L"Window", L"X", s->win_x);
    ini_put_int(L"Window", L"Y", s->win_y);
    ini_put_int(L"Window", L"W", s->win_w);
    ini_put_int(L"Window", L"H", s->win_h);
    ini_put_int(L"Window", L"Maximized", s->maximized);
    ini_put_int(L"Window", L"LeftW", s->leftw);
    ini_put_int(L"Window", L"BottomH", s->bottomh);
    ini_put_int(L"Window", L"LeftTab", s->lefttab);
    ini_put_int(L"Window", L"BottomTab", s->bottomtab);
    ini_put_int(L"Window", L"ShowLeft", s->showleft);
    ini_put_int(L"Window", L"ShowBottom", s->showbottom);
    ini_put_int(L"Window", L"RailOpen", s->railopen);
    ini_put_int(L"Window", L"ShowStatus", s->showstatus);
    for (i = 0; i < 10; i++)
    {
        swprintf(key, 32, L"File%d", i);
        ini_put_str(L"Recent", key, s->recent[i]);
    }
}

void recent_add(const char* path)
{
    char (*r)[MAXP] = A.S.recent;
    int i;
    int at = 9;
    for (i = 0; i < 10; i++)
    {
        if (!_stricmp(r[i], path))
        {
            at = i;
            break;
        }
    }
    for (i = at; i > 0; i--)
    {
        memcpy(r[i], r[i - 1], MAXP);
    }
    snprintf(r[0], MAXP, "%s", path);
    for (i = A.S.recent_max; i < 10; i++)
    {
        r[i][0] = 0;
    }
}

void make_default_def(void)
{
    char rel[MAXP];
    char full[MAXP];
    snprintf(rel, sizeof(rel), "%s\\..\\..\\Bio2\\locale", A.exe_dir);
    if (GetFullPathNameA(rel, sizeof(full), full, NULL))
    {
        snprintf(A.default_def, sizeof(A.default_def), "%s", full);
    }
    else
    {
        snprintf(A.default_def, sizeof(A.default_def), "%s", rel);
    }
}

int reload_headers(void)
{
    ScdConfig cfg;
    int i;
    memset(&cfg, 0, sizeof(cfg));
    cfg.def_dir = A.S.defdir[0] ? A.S.defdir : A.default_def;
    cfg.tool_dir = A.exe_dir;
    for (i = 0; i < A.S.n_inc && i < SCD_MAX_INC; i++)
    {
        cfg.inc_dir[cfg.n_inc++] = A.S.inc[i];
    }
    if (scd_configure(&cfg) < 0)
    {
        return 0;
    }
    floc_reset();
    {
        char dir[MAXP] = "";
        if (A.doc.path[0])
        {
            path_dir(A.doc.path, dir, sizeof(dir));
        }
        scd_load_headers(dir[0] ? dir : NULL);
    }
    pn_headers_loaded();
    if (A.edit)
    {
        ed_highlight(1);
    }
    return 1;
}

/* --------------------------------------------------------------------------- output, status */

int ui_msg(const char* text, const char* caption, UINT flags)
{
    if (A.test_mode)
    {
        int type = flags & 0xF;
        int r = type == MB_OK ? IDOK : A.answer == 1 ? IDYES : A.answer == 2 ? IDCANCEL : IDNO;
        if (type == MB_OKCANCEL)
        {
            r = A.answer == 2 || A.answer == 0 ? IDCANCEL : IDOK;
        }
        if (type == MB_YESNO && A.answer == 2)
        {
            r = IDNO;
        }
        out_printf("[dialog] %s: %s -> %s", caption, text, r == IDYES ? "yes" : r == IDNO ? "no" : r == IDOK ? "ok" : "cancel");
        return r;
    }
    {
        wchar_t wt[2048];
        wchar_t wc[128];
        u8w(text, wt, 2048);
        u8w(caption, wc, 128);
        /* the system message box has no dark form */
        return A.dark ? message_dialog(wt, wc, flags) : MessageBoxW(A.hwnd, wt, wc, flags);
    }
}

void out_printf(const char* fmt, ...)
{
    char buf[4096];
    char line[4200];
    va_list ap;
    SYSTEMTIME st;
    va_start(ap, fmt);
    vsnprintf(buf, sizeof(buf), fmt, ap);
    va_end(ap);
    GetLocalTime(&st);
    snprintf(line, sizeof(line), "[%02d:%02d:%02d] %s\r\n", st.wHour, st.wMinute, st.wSecond, buf);
    pn_output_append(line);
}

void out_clear(void)
{
    pn_output_clear();
}

static wchar_t g_check_text[64];
static wchar_t g_st_text[6][160];
static int g_st_narrow;                 // the window is too narrow for the encoding part of the status bar

static void status_parts(void);

void status_set(int part, const char* text)
{
    wchar_t w[512];
    if (!A.status)
    {
        return;
    }
    u8w(text, w, 512);
    if (part == 2)
    {
        /* an owner drawn part keeps no text: the text is kept here and drawn in the colour of the state */
        wcsncpy(g_check_text, w, 63);
        g_check_text[63] = 0;
        SendMessageW(A.status, SB_SETTEXTW, (WPARAM)(2 | SBT_OWNERDRAW), (LPARAM)g_check_text);
        status_parts();
        return;
    }
    if (part >= 0 && part < 6)
    {
        wcsncpy(g_st_text[part], w, 159);
        g_st_text[part][159] = 0;
    }
    SendMessageW(A.status, SB_SETTEXTW, (WPARAM)part, (LPARAM)(part == 5 && g_st_narrow ? L"" : w));
    if (part != 0)
    {
        status_parts();
    }
}

/*
    measures a status bar text in pixels

    w        text
    f        font, NULL for the UI font
    returns  width
 */
static int status_text_w(const wchar_t* w, HFONT f)
{
    HDC dc = GetDC(A.status);
    HGDIOBJ old = SelectObject(dc, f ? f : A.ui_font);
    SIZE sz = {0, 0};
    GetTextExtentPoint32W(dc, w, (int)wcslen(w), &sz);
    SelectObject(dc, old);
    ReleaseDC(A.status, dc);
    return sz.cx;
}

const wchar_t* status_check_text(void)
{
    return g_check_text;
}

void status_msg(const char* fmt, ...)
{
    char buf[512];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(buf, sizeof(buf), fmt, ap);
    va_end(ap);
    status_set(0, buf);
}

static void commas(long v, char* out, size_t cap)
{
    char t[32];
    int n;
    int i;
    int o = 0;
    snprintf(t, sizeof(t), "%ld", v < 0 ? -v : v);
    n = (int)strlen(t);
    if (v < 0 && cap > 1)
    {
        out[o++] = '-';
    }
    for (i = 0; i < n && (size_t)o + 2 < cap; i++)
    {
        if (i && (n - i) % 3 == 0)
        {
            out[o++] = ',';
        }
        out[o++] = t[i];
    }
    out[o] = 0;
}

/*
    tests whether the full texts of the size parts leave room for the message part of the status bar

    s3       text of the SCD size part
    s4       text of the RDT size part
    returns  1 when they fit
 */
static int status_fits(const char* s3, const char* s4)
{
    wchar_t a[160];
    wchar_t b[160];
    RECT rc;
    GetClientRect(A.hwnd, &rc);
    u8w(s3, a, 160);
    u8w(s4, b, 160);
    return dp(130) + dp(90) + dp(90) + dp(28) + status_text_w(a, NULL) + status_text_w(b, NULL) <= rc.right - dp(220);
}

void status_caret(void)
{
    char b[64];
    int line;
    int col;
    int s;
    int e;
    if (!A.status || !A.edit)
    {
        return;
    }
    line = ed_caret_line(&col);
    ed_sel(&s, &e);
    if (e > s)
    {
        snprintf(b, sizeof(b), "Ln %d, Col %d (%d selected)", line, col, e - s);
    }
    else
    {
        snprintf(b, sizeof(b), "Ln %d, Col %d", line, col);
    }
    status_set(1, b);
}

void status_refresh(void)
{
    char b[300];
    char a[32];
    char c[32];
    int ne;
    if (!A.status || !A.edit)
    {
        return;
    }
    status_caret();
    ne = A.cur ? scd_diag_count(&A.diags, SCD_SEV_ERROR) : 0;
    if (A.gen_checked != A.gen_edit && A.S.livecheck)
    {
        status_set(2, "Checking...");
    }
    else if (!A.cur || A.doc.plain)
    {
        status_set(2, "");
    }
    else if (ne)
    {
        snprintf(b, sizeof(b), "%d error%s", ne, ne == 1 ? "" : "s");
        status_set(2, b);
    }
    else
    {
        status_set(2, "OK");
    }
    if (A.cur && A.cur->ok && !A.doc.plain)
    {
        commas(A.cur->blk[0].n + A.cur->blk[1].n, a, sizeof(a));
        snprintf(b, sizeof(b), "SCD %s B (init %d + event %d)", a, A.cur->blk[0].n, A.cur->blk[1].n);
    }
    else
    {
        b[0] = 0;
    }
    {
        /* the size and checksum are the numbers the game checks: a narrow window drops the wordy parts, never these */
        char s3[300];
        char s4[300];
        snprintf(s3, sizeof(s3), "%s", b);
        s4[0] = 0;
        if (A.live.valid && A.doc.kind == DOC_RDT)
        {
            commas(A.live.info.new_size, a, sizeof(a));
            snprintf(c, sizeof(c), "%+ld", A.live.info.delta);
            snprintf(s4, sizeof(s4), "RDT %s B (%s)  sum %02X->%02X  sectors %ld (%s)", a, A.live.info.delta ? c : "=", A.live.info.old_sum,
                     A.live.info.new_sum, A.live.info.new_sectors, A.live.info.new_sectors == A.live.info.old_sectors ? "=" : "changed");
        }
        if (!status_fits(s3, s4))
        {
            char* p = strstr(s3, " (init");
            if (p)
            {
                *p = 0;
            }
            p = strstr(s4, "  sectors");
            if (p)
            {
                *p = 0;
            }
        }
        status_set(3, s3);
        status_set(4, s4);
    }
    status_set(5, "UTF-8 LF");
    tb_state_update();
}

/* ------------------------------------------------------------------------------- title */

int get_dirty(void)
{
    return A.edit ? ed_get_modify() : 0;
}

void doc_update_title(void)
{
    wchar_t t[MAXP + 32];
    wchar_t n[MAXP];
    u8w(A.doc.path[0] ? path_name(A.doc.path) : "Untitled", n, MAXP);
    swprintf(t, MAXP + 32, L"%ls%ls - scd", get_dirty() ? L"*" : L"", n);
    SetWindowTextW(A.hwnd, t);
    if (A.caption)
    {
        InvalidateRect(A.caption, NULL, FALSE);
    }
}

/* ---------------------------------------------------------------------------------- menus */

static void add_item(HMENU m, int id, const wchar_t* text)
{
    AppendMenuW(m, MF_STRING, (UINT_PTR)id, text);
}

static HMENU build_menu(void)
{
    HMENU bar = CreateMenu();
    HMENU m;
    HMENU sub;
    m = CreatePopupMenu();
    add_item(m, ID_FILE_NEW, L"&New\tCtrl+N");
    add_item(m, ID_FILE_OPEN, L"&Open...\tCtrl+O");
    sub = CreatePopupMenu();
    AppendMenuW(m, MF_POPUP, (UINT_PTR)sub, L"Open &Recent");
    AppendMenuW(m, MF_SEPARATOR, 0, NULL);
    add_item(m, ID_FILE_SAVE, L"&Save\tCtrl+S");
    sub = CreatePopupMenu();
    add_item(sub, ID_FILE_SAVEAS, L"&Save As...\tCtrl+Shift+S");
    add_item(sub, ID_FILE_SAVEAS_RDT, L"As &RDT...");
    add_item(sub, ID_FILE_SAVEAS_SCD, L"As bare &SCD...");
    add_item(sub, ID_FILE_SAVEAS_C, L"As &C source...");
    AppendMenuW(m, MF_POPUP, (UINT_PTR)sub, L"Save &As");
    sub = CreatePopupMenu();
    add_item(sub, ID_EXPORT_SCD, L"Bare &SCD...");
    add_item(sub, ID_EXPORT_C, L"&C source...");
    add_item(sub, ID_EXPORT_HEX, L"&Hex dump...");
    add_item(sub, ID_EXPORT_FLOC, L"Copy &floc line");
    AppendMenuW(m, MF_POPUP, (UINT_PTR)sub, L"&Export");
    add_item(m, ID_FILE_REVERT, L"Re&vert");
    AppendMenuW(m, MF_SEPARATOR, 0, NULL);
    add_item(m, ID_FILE_EXIT, L"E&xit\tAlt+F4");
    AppendMenuW(bar, MF_POPUP, (UINT_PTR)m, L"&File");

    m = CreatePopupMenu();
    add_item(m, ID_EDIT_UNDO, L"&Undo\tCtrl+Z");
    add_item(m, ID_EDIT_REDO, L"&Redo\tCtrl+Y");
    AppendMenuW(m, MF_SEPARATOR, 0, NULL);
    add_item(m, ID_EDIT_CUT, L"Cu&t\tCtrl+X");
    add_item(m, ID_EDIT_COPY, L"&Copy\tCtrl+C");
    add_item(m, ID_EDIT_PASTE, L"&Paste\tCtrl+V");
    add_item(m, ID_EDIT_SELALL, L"Select &All\tCtrl+A");
    AppendMenuW(m, MF_SEPARATOR, 0, NULL);
    add_item(m, ID_EDIT_FIND, L"&Find...\tCtrl+F");
    add_item(m, ID_EDIT_FINDNEXT, L"Find &Next\tF3");
    add_item(m, ID_EDIT_FINDPREV, L"Find Pre&vious\tShift+F3");
    add_item(m, ID_EDIT_REPLACE, L"R&eplace...\tCtrl+H");
    add_item(m, ID_EDIT_GOTO, L"&Go to Line...\tCtrl+G");
    add_item(m, ID_EDIT_GOTOSCRIPT, L"Go to &Script...\tCtrl+Shift+G");
    AppendMenuW(m, MF_SEPARATOR, 0, NULL);
    add_item(m, ID_EDIT_COMMENT, L"Toggle C&omment\tCtrl+/");
    add_item(m, ID_EDIT_INDENT, L"&Indent\tTab");
    add_item(m, ID_EDIT_OUTDENT, L"O&utdent\tShift+Tab");
    add_item(m, ID_EDIT_DUPLINE, L"&Duplicate Line\tCtrl+D");
    add_item(m, ID_EDIT_BRACKET, L"Go to Matching &Bracket\tCtrl+]");
    AppendMenuW(bar, MF_POPUP, (UINT_PTR)m, L"&Edit");

    m = CreatePopupMenu();
    add_item(m, ID_VIEW_OUTLINE, L"&Outline\tCtrl+1");
    add_item(m, ID_VIEW_OPCODES, L"Op&codes\tCtrl+2");
    add_item(m, ID_VIEW_CONSTS, L"&Constants\tCtrl+3");
    AppendMenuW(m, MF_SEPARATOR, 0, NULL);
    add_item(m, ID_VIEW_PROBLEMS, L"&Problems\tCtrl+4");
    add_item(m, ID_VIEW_OUTPUT, L"O&utput\tCtrl+5");
    add_item(m, ID_VIEW_BYTES, L"&Bytes\tCtrl+6");
    AppendMenuW(m, MF_SEPARATOR, 0, NULL);
    add_item(m, ID_VIEW_SHOWLEFT, L"Show Left &Pane");
    add_item(m, ID_VIEW_SHOWBOTTOM, L"Show Bottom Pa&ne");
    add_item(m, ID_VIEW_RAIL, L"Activity Bar La&bels");
    add_item(m, ID_VIEW_LINENUMS, L"&Line Numbers");
    add_item(m, ID_VIEW_WORDWRAP, L"&Word Wrap");
    add_item(m, ID_VIEW_STATUSBAR, L"&Status Bar");
    sub = CreatePopupMenu();
    add_item(sub, ID_VIEW_THEME_AUTO, L"&Auto");
    add_item(sub, ID_VIEW_THEME_LIGHT, L"&Light");
    add_item(sub, ID_VIEW_THEME_DARK, L"&Dark");
    AppendMenuW(m, MF_POPUP, (UINT_PTR)sub, L"&Theme");
    AppendMenuW(m, MF_SEPARATOR, 0, NULL);
    add_item(m, ID_VIEW_ZOOMIN, L"Zoom &In\tCtrl+=");
    add_item(m, ID_VIEW_ZOOMOUT, L"Zoom &Out\tCtrl+-");
    add_item(m, ID_VIEW_ZOOMRESET, L"&Reset Zoom\tCtrl+0");
    AppendMenuW(m, MF_SEPARATOR, 0, NULL);
    add_item(m, ID_VIEW_RELOAD, L"Re&load Headers\tCtrl+F5");
    AppendMenuW(bar, MF_POPUP, (UINT_PTR)m, L"&View");

    m = CreatePopupMenu();
    add_item(m, ID_SCRIPT_CHECK, L"&Check Now\tF5");
    add_item(m, ID_SCRIPT_NEXTPROB, L"&Next Problem\tF8");
    add_item(m, ID_SCRIPT_PREVPROB, L"&Previous Problem\tShift+F8");
    AppendMenuW(m, MF_SEPARATOR, 0, NULL);
    sub = CreatePopupMenu();
    add_item(sub, ID_SCRIPT_NEW_INIT, L"&Init script");
    add_item(sub, ID_SCRIPT_NEW_EVENT, L"&Event script\tCtrl+Shift+N");
    AppendMenuW(m, MF_POPUP, (UINT_PTR)sub, L"&New Script");
    add_item(m, ID_SCRIPT_INSERTOP, L"Insert &Opcode Call...\tCtrl+J");
    sub = CreatePopupMenu();
    add_item(sub, ID_INS_IF, L"&if");
    add_item(sub, ID_INS_IFELSE, L"if / &else");
    add_item(sub, ID_INS_WHILE, L"&while");
    add_item(sub, ID_INS_DO, L"&do / while");
    add_item(sub, ID_INS_FOR, L"&for");
    add_item(sub, ID_INS_SWITCH, L"&switch");
    add_item(sub, ID_INS_GOTO, L"&goto + label");
    AppendMenuW(m, MF_POPUP, (UINT_PTR)sub, L"&Insert");
    add_item(m, ID_SCRIPT_COMPLETE, L"&Autocomplete\tCtrl+Space");
    add_item(m, ID_SCRIPT_SIGHELP, L"&Signature Help\tCtrl+Shift+Space");
    AppendMenuW(m, MF_SEPARATOR, 0, NULL);
    add_item(m, ID_SCRIPT_BUILDRDT, L"&Build RDT...\tF6");
    add_item(m, ID_SCRIPT_COMPARE, L"Co&mpare with Original");
    add_item(m, ID_SCRIPT_REDECOMP, L"Re-&decompile Original");
    AppendMenuW(bar, MF_POPUP, (UINT_PTR)m, L"&Script");

    m = CreatePopupMenu();
    add_item(m, ID_TOOLS_VERIFY, L"Verify &Folder Round-trip...");
    add_item(m, ID_TOOLS_VERIFYFILE, L"Verify This &File Round-trip");
    AppendMenuW(m, MF_SEPARATOR, 0, NULL);
    add_item(m, ID_TOOLS_OPTIONS, L"&Options...");
    AppendMenuW(bar, MF_POPUP, (UINT_PTR)m, L"&Tools");

    m = CreatePopupMenu();
    add_item(m, ID_HELP_OPREF, L"&Opcode Reference\tF1");
    add_item(m, ID_HELP_SHORTCUTS, L"&Keyboard Shortcuts");
    add_item(m, ID_HELP_ABOUT, L"&About scd");
    AppendMenuW(bar, MF_POPUP, (UINT_PTR)m, L"&Help");
    return bar;
}

void menu_refresh(void)
{
    HMENU bar = GetMenu(A.hwnd);
    HMENU file;
    HMENU rec;
    int i;
    int rdt = A.doc.kind == DOC_RDT;
    if (!bar)
    {
        return;
    }
    file = GetSubMenu(bar, 0);
    rec = GetSubMenu(file, 2);
    while (GetMenuItemCount(rec) > 0)
    {
        DeleteMenu(rec, 0, MF_BYPOSITION);
    }
    for (i = 0; i < A.S.recent_max; i++)
    {
        if (A.S.recent[i][0])
        {
            wchar_t w[MAXP + 8];
            wchar_t n[MAXP];
            u8w(A.S.recent[i], n, MAXP);
            swprintf(w, MAXP + 8, L"&%d  %ls", (i + 1) % 10, n);
            AppendMenuW(rec, MF_STRING, (UINT_PTR)(ID_RECENT_0 + i), w);
        }
    }
    if (GetMenuItemCount(rec) == 0)
    {
        AppendMenuW(rec, MF_STRING | MF_GRAYED, 0, L"(none)");
    }
    EnableMenuItem(bar, ID_FILE_REVERT, MF_BYCOMMAND | (A.doc.path[0] ? MF_ENABLED : MF_GRAYED));
    EnableMenuItem(bar, ID_EXPORT_FLOC, MF_BYCOMMAND | (rdt && A.live.valid ? MF_ENABLED : MF_GRAYED));
    EnableMenuItem(bar, ID_SCRIPT_COMPARE, MF_BYCOMMAND | (rdt ? MF_ENABLED : MF_GRAYED));
    EnableMenuItem(bar, ID_SCRIPT_REDECOMP, MF_BYCOMMAND | (A.doc.orig ? MF_ENABLED : MF_GRAYED));
    EnableMenuItem(bar, ID_TOOLS_VERIFYFILE, MF_BYCOMMAND | (A.doc.orig ? MF_ENABLED : MF_GRAYED));
    EnableMenuItem(bar, ID_EDIT_UNDO, MF_BYCOMMAND | (SendMessageW(A.edit, EM_CANUNDO, 0, 0) ? MF_ENABLED : MF_GRAYED));
    EnableMenuItem(bar, ID_EDIT_REDO, MF_BYCOMMAND | (SendMessageW(A.edit, EM_CANREDO, 0, 0) ? MF_ENABLED : MF_GRAYED));
    CheckMenuItem(bar, ID_VIEW_LINENUMS, MF_BYCOMMAND | (A.S.linenums ? MF_CHECKED : MF_UNCHECKED));
    CheckMenuItem(bar, ID_VIEW_WORDWRAP, MF_BYCOMMAND | (A.S.wordwrap ? MF_CHECKED : MF_UNCHECKED));
    CheckMenuItem(bar, ID_VIEW_STATUSBAR, MF_BYCOMMAND | (A.S.showstatus ? MF_CHECKED : MF_UNCHECKED));
    CheckMenuItem(bar, ID_VIEW_SHOWLEFT, MF_BYCOMMAND | (A.S.showleft ? MF_CHECKED : MF_UNCHECKED));
    CheckMenuItem(bar, ID_VIEW_SHOWBOTTOM, MF_BYCOMMAND | (A.S.showbottom ? MF_CHECKED : MF_UNCHECKED));
    CheckMenuRadioItem(bar, ID_VIEW_THEME_AUTO, ID_VIEW_THEME_DARK, (UINT)(ID_VIEW_THEME_AUTO + A.S.theme), MF_BYCOMMAND);
}

static ACCEL kAccel[] = {
    {FVIRTKEY | FCONTROL, 'N', ID_FILE_NEW},
    {FVIRTKEY | FCONTROL, 'O', ID_FILE_OPEN},
    {FVIRTKEY | FCONTROL, 'S', ID_FILE_SAVE},
    {FVIRTKEY | FCONTROL | FSHIFT, 'S', ID_FILE_SAVEAS},
    {FVIRTKEY | FCONTROL, 'F', ID_EDIT_FIND},
    {FVIRTKEY, VK_F3, ID_EDIT_FINDNEXT},
    {FVIRTKEY | FSHIFT, VK_F3, ID_EDIT_FINDPREV},
    {FVIRTKEY | FCONTROL, 'H', ID_EDIT_REPLACE},
    {FVIRTKEY | FCONTROL, 'G', ID_EDIT_GOTO},
    {FVIRTKEY | FCONTROL | FSHIFT, 'G', ID_EDIT_GOTOSCRIPT},
    {FVIRTKEY | FCONTROL, VK_OEM_2, ID_EDIT_COMMENT},
    {FVIRTKEY | FCONTROL, 'D', ID_EDIT_DUPLINE},
    {FVIRTKEY | FCONTROL, VK_OEM_6, ID_EDIT_BRACKET},
    {FVIRTKEY | FCONTROL, '1', ID_VIEW_OUTLINE},
    {FVIRTKEY | FCONTROL, '2', ID_VIEW_OPCODES},
    {FVIRTKEY | FCONTROL, '3', ID_VIEW_CONSTS},
    {FVIRTKEY | FCONTROL, '4', ID_VIEW_PROBLEMS},
    {FVIRTKEY | FCONTROL, '5', ID_VIEW_OUTPUT},
    {FVIRTKEY | FCONTROL, '6', ID_VIEW_BYTES},
    {FVIRTKEY | FCONTROL, VK_OEM_PLUS, ID_VIEW_ZOOMIN},
    {FVIRTKEY | FCONTROL, VK_ADD, ID_VIEW_ZOOMIN},
    {FVIRTKEY | FCONTROL, VK_OEM_MINUS, ID_VIEW_ZOOMOUT},
    {FVIRTKEY | FCONTROL, VK_SUBTRACT, ID_VIEW_ZOOMOUT},
    {FVIRTKEY | FCONTROL, '0', ID_VIEW_ZOOMRESET},
    {FVIRTKEY, VK_F5, ID_SCRIPT_CHECK},
    {FVIRTKEY, VK_F7, ID_SCRIPT_CHECK},
    {FVIRTKEY | FCONTROL, VK_F5, ID_VIEW_RELOAD},
    {FVIRTKEY, VK_F8, ID_SCRIPT_NEXTPROB},
    {FVIRTKEY | FSHIFT, VK_F8, ID_SCRIPT_PREVPROB},
    {FVIRTKEY | FCONTROL | FSHIFT, 'N', ID_SCRIPT_NEW_EVENT},
    {FVIRTKEY | FCONTROL, 'J', ID_SCRIPT_INSERTOP},
    {FVIRTKEY | FCONTROL, VK_SPACE, ID_SCRIPT_COMPLETE},
    {FVIRTKEY | FCONTROL | FSHIFT, VK_SPACE, ID_SCRIPT_SIGHELP},
    {FVIRTKEY, VK_F6, ID_SCRIPT_BUILDRDT},
    {FVIRTKEY, VK_F1, ID_HELP_OPREF},
};

int accel_lookup(int vk, int ctrl, int shift)
{
    int i;
    for (i = 0; i < (int)(sizeof(kAccel) / sizeof(kAccel[0])); i++)
    {
        if (kAccel[i].key == vk && ((kAccel[i].fVirt & FCONTROL) != 0) == (ctrl != 0) && ((kAccel[i].fVirt & FSHIFT) != 0) == (shift != 0))
        {
            return kAccel[i].cmd;
        }
    }
    return 0;
}

/* ----------------------------------------------------------------- activity bar, toolbar */

/* the activity bar: file and edit actions, under them the switches of the panels */
static const UiItem kRail[] = {
    {ID_VIEW_RAIL, 0xE700, L"Collapse", L"Show or hide labels", 0},
    {0},
    {ID_FILE_NEW, 0xE8A5, L"New", L"New (Ctrl+N)", 0},
    {ID_FILE_OPEN, 0xE8E5, L"Open file", L"Open (Ctrl+O)", 0},
    {ID_FILE_SAVE, 0xE74E, L"Save", L"Save (Ctrl+S)", 0},
    {ID_EDIT_UNDO, 0xE7A7, L"Undo", L"Undo (Ctrl+Z)", 0},
    {ID_EDIT_REDO, 0xE7A6, L"Redo", L"Redo (Ctrl+Y)", 0},
    {ID_EDIT_FIND, 0xE721, L"Find", L"Find (Ctrl+F)", 0},
    {ID_EDIT_REPLACE, 0xE8AB, L"Replace", L"Replace (Ctrl+H)", 0},
    {0},
    {ID_RAIL_OUTLINE, 0xE8FD, L"Outline", L"Scripts of the room", 0},
    {ID_RAIL_OPCODES, 0xE943, L"Opcodes", L"Opcode list", 0},
    {ID_RAIL_CONSTS, 0xE8EC, L"Constants", L"Constants of the headers", 0},
    {ID_VIEW_SHOWBOTTOM, 0xE90E, L"Panel", L"Show or hide the bottom panel", 1},
};

/* the toolbar widget: what is done with the script */
static const UiItem kTool[] = {
    {ID_SCRIPT_CHECK, 0xE73E, L"Check", L"Compile the script now (F5)", 0},
    {ID_SCRIPT_BUILDRDT, 0xE90F, L"Build RDT...", L"Compile and write a room file (F6)", 0},
    {ID_SCRIPT_COMPARE, 0xE89A, L"Compare", L"Show what saving would change in the room file", 0},
    {0},
    {ID_TOOLS_VERIFY, 0xE9D5, L"Verify folder...", L"Round-trip every room of a folder", 0},
};

static void toolbar_create(void)
{
    ui_set_look(A.dark, dpi_of());
    A.rail = ui_bar_create(A.hwnd, A.hinst, ID_CTL_RAIL, kRail, (int)(sizeof(kRail) / sizeof(kRail[0])), 1);
    A.tool = ui_bar_create(A.hwnd, A.hinst, ID_CTL_TOOL, kTool, (int)(sizeof(kTool) / sizeof(kTool[0])), 0);
    ui_bar_expand(A.rail, A.S.railopen);
}

void tb_state_update(void)
{
    if (!A.rail || !A.edit)
    {
        return;
    }
    ui_bar_enable(A.rail, ID_EDIT_UNDO, SendMessageW(A.edit, EM_CANUNDO, 0, 0) != 0);
    ui_bar_enable(A.rail, ID_EDIT_REDO, SendMessageW(A.edit, EM_CANREDO, 0, 0) != 0);
    ui_bar_enable(A.tool, ID_SCRIPT_COMPARE, A.doc.kind == DOC_RDT);
}

void rail_update(void)
{
    ui_bar_check(A.rail, ID_RAIL_OUTLINE, A.S.showleft && A.S.lefttab == 0);
    ui_bar_check(A.rail, ID_RAIL_OPCODES, A.S.showleft && A.S.lefttab == 1);
    ui_bar_check(A.rail, ID_RAIL_CONSTS, A.S.showleft && A.S.lefttab == 2);
    ui_bar_check(A.rail, ID_VIEW_SHOWBOTTOM, A.S.showbottom);
}

/* a panel button of the activity bar opens its tab of the left pane, or closes the pane it shows */
static void rail_left(int tab)
{
    if (A.S.showleft && A.S.lefttab == tab)
    {
        A.S.showleft = 0;
        ui_relayout(A.hwnd);
    }
    else
    {
        pn_show_left(tab);
    }
    rail_update();
}

/* ---------------------------------------------------------------------- fonts and themes */

static void fonts_create(void)
{
    NONCLIENTMETRICSW ncm;
    LOGFONTW lf;
    if (A.ui_font)
    {
        DeleteObject(A.ui_font);
    }
    if (A.ui_bold)
    {
        DeleteObject(A.ui_bold);
    }
    memset(&ncm, 0, sizeof(ncm));
    ncm.cbSize = sizeof(ncm);
    if (!SystemParametersInfoForDpi(SPI_GETNONCLIENTMETRICS, sizeof(ncm), &ncm, 0, (UINT)dpi_of()))
    {
        SystemParametersInfoW(SPI_GETNONCLIENTMETRICS, sizeof(ncm), &ncm, 0);
    }
    lf = ncm.lfMessageFont;
    A.ui_font = CreateFontIndirectW(&lf);
    lf.lfWeight = FW_BOLD;
    A.ui_bold = CreateFontIndirectW(&lf);
}

static BOOL CALLBACK set_font_cb(HWND h, LPARAM lp)
{
    SendMessageW(h, WM_SETFONT, (WPARAM)lp, TRUE);
    return TRUE;
}

static int system_dark(void)
{
    DWORD v = 1;
    DWORD sz = sizeof(v);
    if (RegGetValueW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize", L"AppsUseLightTheme",
                     RRF_RT_REG_DWORD, NULL, &v, &sz) != ERROR_SUCCESS)
    {
        return 0;
    }
    return v == 0;
}

void apply_theme(void)
{
    BOOL dark;
    A.dark = A.S.theme == 2 || (A.S.theme == 0 && system_dark());
    dark = A.dark ? TRUE : FALSE;
    DwmSetWindowAttribute(A.hwnd, 20, &dark, sizeof(dark));
    ui_set_look(A.dark, dpi_of());
    if (A.bk_brush)
    {
        DeleteObject(A.bk_brush);
    }
    A.bk_brush = CreateSolidBrush(ed_color(0));
    ed_apply_theme();
    pn_apply_theme();
    SetWindowTheme(A.tabl, A.dark ? L"DarkMode_Explorer" : L"Explorer", NULL);
    SetWindowTheme(A.tabb, A.dark ? L"DarkMode_Explorer" : L"Explorer", NULL);
    dark_apply();
    InvalidateRect(A.hwnd, NULL, TRUE);
    RedrawWindow(A.hwnd, NULL, NULL, RDW_INVALIDATE | RDW_ALLCHILDREN | RDW_UPDATENOW);
}

void apply_settings(void)
{
    ed_set_font();
    ed_word_wrap(A.S.wordwrap);
    layout();
}

/* ---------------------------------------------------------------------------------- layout */

static RECT g_card[3];          /* the panels behind the controls */
static int g_ncard;

static int split_w(void)
{
    return dp(UI_GAP);
}

void layout(void)
{
    RECT rc;
    int sbh = 0;
    int y0;
    int y1;
    int x0;
    int right;
    int lw = 0;
    int bh = 0;
    int sp = split_w();
    int pad = dp(UI_PAD);
    int cap = dp(24);
    int ex;
    int ey;
    int gw;
    int toolw;
    RECT r;
    if (!A.hwnd || !A.edit || A.closing)
    {
        return;
    }
    ui_set_look(A.dark, dpi_of());
    GetClientRect(A.hwnd, &rc);
    if (A.S.showstatus)
    {
        ShowWindow(A.status, SW_SHOW);
        SendMessageW(A.status, WM_SIZE, 0, 0);
        GetWindowRect(A.status, &r);
        sbh = r.bottom - r.top;
    }
    else
    {
        ShowWindow(A.status, SW_HIDE);
    }
    x0 = ui_bar_width(A.rail);
    SetWindowPos(A.rail, NULL, 0, 0, x0, rc.bottom - sbh, SWP_NOZORDER);
    right = rc.right - dp(UI_GAP);
    toolw = ui_bar_width(A.tool);
    toolw = toolw > right - x0 ? right - x0 : toolw;
    SetWindowPos(A.tool, NULL, x0, dp(UI_GAP), toolw, dp(UI_TOOLBAR_H), SWP_NOZORDER);
    y0 = dp(UI_GAP) + dp(UI_TOOLBAR_H) + dp(UI_GAP);
    y1 = rc.bottom - sbh - dp(UI_GAP);
    if (y1 < y0 + 50)
    {
        y1 = y0 + 50;
    }
    if (A.S.showleft)
    {
        lw = dp(A.S.leftw);
        if (lw < dp(160))
        {
            lw = dp(160);
        }
        if (lw > (right - x0) / 2)
        {
            lw = (right - x0) / 2;
        }
    }
    if (A.S.showbottom)
    {
        bh = dp(A.S.bottomh);
        if (bh < dp(96))
        {
            bh = dp(96);
        }
        if (bh > (y1 - y0) * 6 / 10)
        {
            bh = (y1 - y0) * 6 / 10;
        }
    }
    {
        int top_h = y1 - y0 - (bh ? bh + sp : 0);
        RECT lr;
        RECT br;
        g_ncard = 0;
        ShowWindow(A.tabl, lw ? SW_SHOW : SW_HIDE);
        ShowWindow(A.split_l, lw ? SW_SHOW : SW_HIDE);
        if (lw)
        {
            SetRect(&lr, x0, y0, x0 + lw, y0 + top_h);
            g_card[g_ncard++] = lr;
            InflateRect(&lr, -pad, -pad);
            pn_layout_left(&lr);
            SetWindowPos(A.split_l, NULL, x0 + lw, y0, sp, top_h, SWP_NOZORDER);
        }
        else
        {
            pn_hide_left();
        }
        ex = lw ? x0 + lw + sp : x0;
        SetRect(&r, ex, y0, right, y0 + top_h);
        g_card[g_ncard++] = r;
        InflateRect(&r, -pad, -pad);
        SetWindowPos(A.caption, NULL, r.left, r.top, r.right - r.left, cap, SWP_NOZORDER);
        gw = A.S.linenums ? ed_gutter_width() : 0;
        ey = r.top + cap;
        ShowWindow(A.gutter, gw ? SW_SHOW : SW_HIDE);
        SetWindowPos(A.gutter, NULL, r.left, ey, gw, r.bottom - ey, SWP_NOZORDER);
        ed_layout(r.left + gw, ey, r.right - r.left - gw, r.bottom - ey);
        ShowWindow(A.split_b, bh ? SW_SHOW : SW_HIDE);
        ShowWindow(A.tabb, bh ? SW_SHOW : SW_HIDE);
        if (bh)
        {
            SetWindowPos(A.split_b, NULL, x0, y0 + top_h, right - x0, sp, SWP_NOZORDER);
            SetRect(&br, x0, y0 + top_h + sp, right, y1);
            g_card[g_ncard++] = br;
            InflateRect(&br, -pad, -pad);
            pn_layout_bottom(&br);
        }
        else
        {
            pn_hide_bottom();
        }
    }
    rail_update();
    InvalidateRect(A.hwnd, NULL, TRUE);
}

/* the window behind the cards, painted on WM_ERASEBKGND */
static void paint_background(HDC dc)
{
    RECT r;
    int i;
    ui_set_look(A.dark, dpi_of());
    GetClientRect(A.hwnd, &r);
    SetDCBrushColor(dc, ui_color(UI_C_WINDOW));
    FillRect(dc, &r, (HBRUSH)GetStockObject(DC_BRUSH));
    for (i = 0; i < g_ncard; i++)
    {
        ui_card(dc, &g_card[i]);
    }
}

/* -------------------------------------------------------------------------- custom windows */

static LRESULT CALLBACK split_proc(HWND h, UINT m, WPARAM wp, LPARAM lp)
{
    int vertical = (int)GetWindowLongPtrW(h, GWLP_USERDATA);
    switch (m)
    {
    case WM_SETCURSOR:
        SetCursor(LoadCursorW(NULL, vertical ? CURSOR_SIZEWE : CURSOR_SIZENS));
        return TRUE;
    case WM_LBUTTONDOWN:
        SetCapture(h);
        return 0;
    case WM_MOUSEMOVE:
        if (GetCapture() == h)
        {
            POINT p;
            RECT rc;
            GetCursorPos(&p);
            ScreenToClient(A.hwnd, &p);
            GetClientRect(A.hwnd, &rc);
            if (vertical)
            {
                A.S.leftw = (p.x - ui_bar_width(A.rail)) * 96 / dpi_of();
            }
            else
            {
                RECT sb;
                int sbh = 0;
                if (A.S.showstatus)
                {
                    GetWindowRect(A.status, &sb);
                    sbh = sb.bottom - sb.top;
                }
                A.S.bottomh = (rc.bottom - sbh - dp(UI_GAP) - p.y) * 96 / dpi_of();
            }
            layout();
        }
        return 0;
    case WM_LBUTTONUP:
        if (GetCapture() == h)
        {
            ReleaseCapture();
        }
        return 0;
    case WM_LBUTTONDBLCLK:
        if (vertical)
        {
            A.S.leftw = A.S.leftw > 200 ? 160 : 320;
        }
        else
        {
            A.S.bottomh = A.S.bottomh > 120 ? 80 : 150;
        }
        ui_relayout(A.hwnd);
        return 0;
    case WM_ERASEBKGND:
    {
        RECT rc;
        HBRUSH br = CreateSolidBrush(ui_color(UI_C_WINDOW));
        GetClientRect(h, &rc);
        FillRect((HDC)wp, &rc, br);
        DeleteObject(br);
        return 1;
    }
    default:
        break;
    }
    return DefWindowProcW(h, m, wp, lp);
}

static void caption_paint(HWND h)
{
    PAINTSTRUCT ps;
    HDC screen = BeginPaint(h, &ps);
    HDC dc = CreateCompatibleDC(screen);
    HBITMAP bmp;
    HGDIOBJ old;
    RECT rc;
    HBRUSH br;
    char t[MAXP + 64];
    wchar_t w[MAXP + 64];
    const char* badge;
    int ne;
    GetClientRect(h, &rc);
    bmp = CreateCompatibleBitmap(screen, rc.right ? rc.right : 1, rc.bottom ? rc.bottom : 1);
    old = SelectObject(dc, bmp);
    br = CreateSolidBrush(ed_color(6));
    FillRect(dc, &rc, br);
    DeleteObject(br);
    SelectObject(dc, A.ui_font);
    SetBkMode(dc, TRANSPARENT);
    badge = A.doc.kind == DOC_RDT ? "[RDT]" : A.doc.kind == DOC_SCD ? "[SCD]" : A.doc.kind == DOC_C ? "[C]" : "[new]";
    snprintf(t, sizeof(t), "%s  %s%s", A.doc.path[0] ? path_name(A.doc.path) : "Untitled", badge, get_dirty() ? "   * modified" : "");
    u8w(t, w, MAXP + 64);
    SetTextColor(dc, ed_color(1));
    {
        RECT tr = rc;
        tr.left += dp(8);
        DrawTextW(dc, w, -1, &tr, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
    }
    ne = A.cur ? scd_diag_count(&A.diags, SCD_SEV_ERROR) : 0;
    if (!A.doc.plain && A.cur)
    {
        RECT tr = rc;
        tr.right -= dp(10);
        if (ne)
        {
            snprintf(t, sizeof(t), "%d error%s", ne, ne == 1 ? "" : "s");
            SetTextColor(dc, ed_color(7));
        }
        else
        {
            snprintf(t, sizeof(t), "OK");
            SetTextColor(dc, A.dark ? RGB(0x6A, 0xC0, 0x6A) : RGB(0x1E, 0x7A, 0x1E));
        }
        u8w(t, w, 64);
        DrawTextW(dc, w, -1, &tr, DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
    }
    if ((A.doc.kind == DOC_RDT || A.doc.kind == DOC_SCD) && !A.doc.rt_ok && A.cur && A.cur->ok == 1 && A.doc.orig)
    {
        RECT tr = rc;
        tr.left += dp(300);
        tr.right -= dp(90);
        SetTextColor(dc, ed_color(7));
        DrawTextW(dc, L"decompiled text does not reproduce the original", -1, &tr, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
    }
    BitBlt(screen, 0, 0, rc.right, rc.bottom, dc, 0, 0, SRCCOPY);
    SelectObject(dc, old);
    DeleteObject(bmp);
    DeleteDC(dc);
    EndPaint(h, &ps);
}

static LRESULT CALLBACK caption_proc(HWND h, UINT m, WPARAM wp, LPARAM lp)
{
    if (m == WM_PAINT)
    {
        caption_paint(h);
        return 0;
    }
    if (m == WM_ERASEBKGND)
    {
        return 1;
    }
    return DefWindowProcW(h, m, wp, lp);
}

static LRESULT CALLBACK gutter_proc(HWND h, UINT m, WPARAM wp, LPARAM lp)
{
    switch (m)
    {
    case WM_PAINT:
    {
        PAINTSTRUCT ps;
        HDC dc = BeginPaint(h, &ps);
        RECT rc;
        GetClientRect(h, &rc);
        ed_paint_gutter(dc, &rc);
        EndPaint(h, &ps);
        return 0;
    }
    case WM_ERASEBKGND:
        return 1;
    case WM_LBUTTONDOWN:
        SetCapture(h);
        ed_click_gutter((short)HIWORD(lp), 0);
        return 0;
    case WM_MOUSEMOVE:
        if (GetCapture() == h)
        {
            ed_click_gutter((short)HIWORD(lp), 1);
        }
        return 0;
    case WM_LBUTTONUP:
        ReleaseCapture();
        return 0;
    case WM_MOUSEWHEEL:
        SendMessageW(A.edit, WM_MOUSEWHEEL, wp, lp);
        return 0;
    default:
        break;
    }
    return DefWindowProcW(h, m, wp, lp);
}

/* ----------------------------------------------------------------------------- commands */

static const char* const kCmdNames[] = {
#define X(n) #n,
    CMD_LIST(X)
#undef X
};

int cmd_by_name(const char* name)
{
    int i;
    for (i = 0; i < (int)(sizeof(kCmdNames) / sizeof(kCmdNames[0])); i++)
    {
        if (!_stricmp(kCmdNames[i], name))
        {
            return ID_CMD_BASE + 1 + i;
        }
    }
    return 0;
}

static void pick_open(void)
{
    OPENFILENAMEW ofn;
    wchar_t w[MAXP] = L"";
    wchar_t dir[MAXP];
    char p[MAXP];
    if (A.test_mode)
    {
        return;
    }
    u8w(A.S.last_open_dir, dir, MAXP);
    memset(&ofn, 0, sizeof(ofn));
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = A.hwnd;
    ofn.lpstrFilter = L"Room scripts (*.rdt;*.scd;*.c)\0*.rdt;*.scd;*.c\0RDT files (*.rdt)\0*.rdt\0SCD files (*.scd)\0*.scd\0C files (*.c)\0*.c\0All files\0*.*\0";
    ofn.lpstrFile = w;
    ofn.nMaxFile = MAXP;
    ofn.lpstrInitialDir = dir;
    ofn.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR;
    if (GetOpenFileNameW(&ofn))
    {
        wu8(w, p, sizeof(p));
        doc_open(p);
    }
}

static void redecompile(void)
{
    ScdBuf text;
    ScdDecompInfo di;
    ScdDiagList dg;
    char dir[MAXP];
    if (!A.doc.orig)
    {
        return;
    }
    if (ui_msg("Replace the text by a fresh decompile of the original file?", "Re-decompile", MB_YESNO | MB_ICONQUESTION) != IDYES)
    {
        return;
    }
    memset(&dg, 0, sizeof(dg));
    path_dir(A.doc.path, dir, sizeof(dir));
    if (scd_decompile(A.doc.orig, A.doc.orig_n, path_name(A.doc.path), dir, &text, &di, &dg) == 0)
    {
        ed_set_utf8((const char*)text.p, text.n);
        A.gen_edit++;
        check_now();
        ed_set_modify(1);
        doc_update_title();
    }
    scd_buf_free(&text);
    scd_diag_free(&dg);
}

static void verify_file(void)
{
    ScdRoundtrip rt;
    ScdDiagList dg;
    char dir[MAXP];
    if (!A.doc.orig)
    {
        return;
    }
    memset(&dg, 0, sizeof(dg));
    path_dir(A.doc.path, dir, sizeof(dir));
    if (scd_roundtrip(A.doc.orig, A.doc.orig_n, dir, &rt, &dg) == 0)
    {
        out_printf("Verify %s: %s (%d scripts, %d raw)%s%s", path_name(A.doc.path), rt.ok ? "PASS" : "FAIL", rt.scripts, rt.raw,
                   rt.ok ? "" : ": ", rt.ok ? "" : rt.err);
    }
    else
    {
        out_printf("Verify %s: could not run", path_name(A.doc.path));
    }
    scd_diag_free(&dg);
    pn_show_bottom(1);
}

static void pick_verify(void)
{
    if (A.test_mode)
    {
        if (A.S.last_verify_dir[0])
        {
            verify_folder(A.S.last_verify_dir);
        }
        return;
    }
    {
        BROWSEINFOW bi;
        wchar_t name[MAXP];
        PIDLIST_ABSOLUTE pidl;
        memset(&bi, 0, sizeof(bi));
        bi.hwndOwner = A.hwnd;
        bi.pszDisplayName = name;
        bi.lpszTitle = L"Choose the folder of RDT files to verify";
        bi.ulFlags = BIF_RETURNONLYFSDIRS | BIF_NEWDIALOGSTYLE;
        pidl = SHBrowseForFolderW(&bi);
        if (pidl)
        {
            wchar_t path[MAXP];
            if (SHGetPathFromIDListW(pidl, path))
            {
                wu8(path, A.S.last_verify_dir, MAXP);
                verify_folder(A.S.last_verify_dir);
            }
            CoTaskMemFree(pidl);
        }
    }
}

static void copy_floc_line(void)
{
    char line[300];
    char* p;
    HGLOBAL g;
    if (!A.live.valid || !A.live.floc_found)
    {
        out_printf("No floc entry to copy");
        return;
    }
    snprintf(line, sizeof(line), "{ 0x%08lX, 0x%04X, 0x%02X, 0x%02X },     // %s", A.live.info.new_size, A.live.floc_sector,
             A.live.floc_high, A.live.info.new_sum, A.live.floc_name);
    g = GlobalAlloc(GMEM_MOVEABLE, strlen(line) + 1);
    if (!g)
    {
        return;
    }
    p = (char*)GlobalLock(g);
    if (p)
    {
        memcpy(p, line, strlen(line) + 1);
        GlobalUnlock(g);
    }
    if (p && !A.test_mode && OpenClipboard(A.hwnd))
    {
        EmptyClipboard();
        SetClipboardData(CF_TEXT, g);
        CloseClipboard();
    }
    else
    {
        GlobalFree(g);
    }
    out_printf("Copied: %s", line);
}

void show_floc_report(int modal)
{
    char rep[2000];
    char lines[2000];
    format_floc_report(rep, sizeof(rep));
    {
        char* p = lines;
        snprintf(lines, sizeof(lines), "%s", rep);
        while (*p)
        {
            char* e = strchr(p, '\n');
            if (e)
            {
                *e = 0;
            }
            out_printf("%s", p);
            if (!e)
            {
                break;
            }
            p = e + 1;
        }
    }
    if (modal)
    {
        ui_msg(rep, "floc report", MB_OK | MB_ICONINFORMATION);
    }
}

static void edit_target(UINT msg)
{
    HWND t = GetFocus();
    if (!t || !IsChild(A.hwnd, t))
    {
        t = A.edit;
    }
    if (A.test_mode && (msg == WM_CUT || msg == WM_COPY || msg == WM_PASTE))
    {
        return;
    }
    SendMessageW(t, msg, 0, 0);
}

void cmd_dispatch(int id)
{
    switch (id)
    {
    case ID_FILE_NEW:
        doc_new();
        break;
    case ID_FILE_OPEN:
        pick_open();
        break;
    case ID_FILE_SAVE:
        doc_save();
        break;
    case ID_FILE_SAVEAS:
        doc_save_as(NULL, NULL, NULL);
        break;
    case ID_FILE_SAVEAS_RDT:
        doc_save_as(NULL, "rdt", NULL);
        break;
    case ID_FILE_SAVEAS_SCD:
        doc_save_as(NULL, "scd", NULL);
        break;
    case ID_FILE_SAVEAS_C:
        doc_save_as(NULL, "c", NULL);
        break;
    case ID_EXPORT_SCD:
        doc_export("scd", NULL);
        break;
    case ID_EXPORT_C:
        doc_export("c", NULL);
        break;
    case ID_EXPORT_HEX:
        doc_export("hex", NULL);
        break;
    case ID_EXPORT_FLOC:
        copy_floc_line();
        break;
    case ID_FILE_REVERT:
        doc_revert();
        break;
    case ID_FILE_EXIT:
        PostMessageW(A.hwnd, WM_CLOSE, 0, 0);
        break;
    case ID_EDIT_UNDO:
        SendMessageW(A.edit, EM_UNDO, 0, 0);
        break;
    case ID_EDIT_REDO:
        SendMessageW(A.edit, EM_REDO, 0, 0);
        break;
    case ID_EDIT_CUT:
        edit_target(WM_CUT);
        break;
    case ID_EDIT_COPY:
        edit_target(WM_COPY);
        break;
    case ID_EDIT_PASTE:
        edit_target(WM_PASTE);
        break;
    case ID_EDIT_SELALL:
    {
        HWND t = GetFocus();
        if (t && IsChild(A.hwnd, t) && t != A.edit)
        {
            SendMessageW(t, EM_SETSEL, 0, -1);
        }
        else
        {
            ed_select(0, -1);
        }
        break;
    }
    case ID_EDIT_FIND:
    case ID_EDIT_FINDNEXT:
    case ID_EDIT_FINDPREV:
    case ID_EDIT_REPLACE:
        ed_find_command(id);
        break;
    case ID_EDIT_GOTO:
        goto_dialog();
        break;
    case ID_EDIT_GOTOSCRIPT:
        goto_script_dialog();
        break;
    case ID_EDIT_COMMENT:
    case ID_EDIT_INDENT:
    case ID_EDIT_OUTDENT:
    case ID_EDIT_DUPLINE:
    case ID_EDIT_BRACKET:
        ed_cmd(id);
        break;
    case ID_VIEW_OUTLINE:
        pn_show_left(0);
        SetFocus(A.tree);
        break;
    case ID_VIEW_OPCODES:
        pn_show_left(1);
        SetFocus(A.opfilter);
        break;
    case ID_VIEW_CONSTS:
        pn_show_left(2);
        SetFocus(A.cfilter);
        break;
    case ID_VIEW_PROBLEMS:
        pn_show_bottom(0);
        SetFocus(A.problems);
        break;
    case ID_VIEW_OUTPUT:
        pn_show_bottom(1);
        SetFocus(A.output);
        break;
    case ID_VIEW_BYTES:
        pn_show_bottom(2);
        break;
    case ID_VIEW_LINENUMS:
        A.S.linenums = !A.S.linenums;
        ui_relayout(A.hwnd);
        break;
    case ID_VIEW_WORDWRAP:
        A.S.wordwrap = !A.S.wordwrap;
        ed_word_wrap(A.S.wordwrap);
        break;
    case ID_VIEW_STATUSBAR:
        A.S.showstatus = !A.S.showstatus;
        ui_relayout(A.hwnd);
        break;
    case ID_VIEW_RAIL:
        A.S.railopen = !A.S.railopen;
        ui_bar_expand(A.rail, A.S.railopen);
        ui_relayout(A.hwnd);
        break;
    case ID_RAIL_OUTLINE:
    case ID_RAIL_OPCODES:
    case ID_RAIL_CONSTS:
        rail_left(id - ID_RAIL_OUTLINE);
        break;
    case ID_VIEW_SHOWLEFT:
        A.S.showleft = !A.S.showleft;
        ui_relayout(A.hwnd);
        break;
    case ID_VIEW_SHOWBOTTOM:
        A.S.showbottom = !A.S.showbottom;
        ui_relayout(A.hwnd);
        break;
    case ID_VIEW_THEME_AUTO:
    case ID_VIEW_THEME_LIGHT:
    case ID_VIEW_THEME_DARK:
        A.S.theme = id - ID_VIEW_THEME_AUTO;
        apply_theme();
        break;
    case ID_VIEW_ZOOMIN:
        ed_zoom(1);
        break;
    case ID_VIEW_ZOOMOUT:
        ed_zoom(-1);
        break;
    case ID_VIEW_ZOOMRESET:
        ed_zoom(0);
        break;
    case ID_VIEW_RELOAD:
        reload_headers();
        check_now();
        out_printf("Headers reloaded");
        break;
    case ID_SCRIPT_CHECK:
        check_now();
        break;
    case ID_SCRIPT_NEXTPROB:
        pn_next_problem(1);
        break;
    case ID_SCRIPT_PREVPROB:
        pn_next_problem(-1);
        break;
    case ID_SCRIPT_NEW_INIT:
        ed_new_script(0);
        break;
    case ID_SCRIPT_NEW_EVENT:
        ed_new_script(1);
        break;
    case ID_SCRIPT_INSERTOP:
        pn_show_left(1);
        SetFocus(A.opfilter);
        break;
    case ID_INS_IF:
    case ID_INS_IFELSE:
    case ID_INS_WHILE:
    case ID_INS_DO:
    case ID_INS_FOR:
    case ID_INS_SWITCH:
    case ID_INS_GOTO:
        ed_insert_snippet(id);
        break;
    case ID_SCRIPT_COMPLETE:
        ed_show_complete(1);
        break;
    case ID_SCRIPT_SIGHELP:
        ed_show_sighelp();
        break;
    case ID_SCRIPT_BUILDRDT:
        doc_save_as(NULL, "rdt", NULL);
        break;
    case ID_SCRIPT_REDECOMP:
        redecompile();
        break;
    case ID_SCRIPT_COMPARE:
        doc_compare();
        break;
    case ID_TOOLS_VERIFY:
        pick_verify();
        break;
    case ID_TOOLS_VERIFYFILE:
        verify_file();
        break;
    case ID_TOOLS_OPTIONS:
        options_dialog();
        break;
    case ID_HELP_OPREF:
    {
        char op[64];
        pn_show_left(1);
        if (ed_op_at_caret(op, sizeof(op)))
        {
            pn_op_select(op);
        }
        break;
    }
    case ID_HELP_SHORTCUTS:
        shortcuts_dialog();
        break;
    case ID_HELP_ABOUT:
        about_dialog();
        break;
    case ID_OUTPUT_CLEAR:
    case ID_OUTPUT_COPY:
    case ID_OUTPUT_SAVE:
    case ID_PROB_COPY:
    case ID_PROB_COPYALL:
    case ID_OUTLINE_GOTO:
    case ID_OUTLINE_DUP:
    case ID_OUTLINE_DELETE:
    case ID_OUTLINE_COPY:
        pn_command((WPARAM)id, 0);
        break;
    default:
        if (id >= ID_RECENT_0 && id <= ID_RECENT_9)
        {
            char p[MAXP];
            int i = id - ID_RECENT_0;
            snprintf(p, sizeof(p), "%s", A.S.recent[i]);
            if (p[0])
            {
                if (file_mtime(p) == 0)
                {
                    int k;
                    ui_msg("The file no longer exists.", "scd", MB_OK | MB_ICONWARNING);
                    for (k = i; k < 9; k++)
                    {
                        memcpy(A.S.recent[k], A.S.recent[k + 1], MAXP);
                    }
                    A.S.recent[9][0] = 0;
                }
                else
                {
                    doc_open(p);
                }
            }
        }
        break;
    }
    tb_state_update();
}

/* ------------------------------------------------------------------------- main window */

static void open_dropped(HDROP drop)
{
    wchar_t w[MAXP];
    char p[MAXP];
    if (DragQueryFileW(drop, 0, w, MAXP))
    {
        wu8(w, p, sizeof(p));
        doc_open(p);
    }
    DragFinish(drop);
}

static int main_create(HWND h)
{
    static const int parts[] = {0, 1, 2, 3, 4, 5};
    (void)parts;
    A.hwnd = h;
    A.dpi = A.dpi ? A.dpi : (int)GetDpiForWindow(h);
    fonts_create();
    SetMenu(h, build_menu());
    toolbar_create();
    A.status = CreateWindowExW(0, STATUSCLASSNAMEW, NULL, WS_CHILD | WS_VISIBLE | SBARS_SIZEGRIP, 0, 0, 0, 0, h, (HMENU)(INT_PTR)ID_CTL_STATUS,
                               A.hinst, NULL);
    A.split_l = CreateWindowExW(0, kSplitClass, NULL, WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS, 0, 0, 0, 0, h, NULL, A.hinst, NULL);
    SetWindowLongPtrW(A.split_l, GWLP_USERDATA, 1);
    A.split_b = CreateWindowExW(0, kSplitClass, NULL, WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS, 0, 0, 0, 0, h, NULL, A.hinst, NULL);
    SetWindowLongPtrW(A.split_b, GWLP_USERDATA, 0);
    A.caption = CreateWindowExW(0, kCapClass, NULL, WS_CHILD | WS_VISIBLE, 0, 0, 0, 0, h, NULL, A.hinst, NULL);
    A.gutter = CreateWindowExW(0, kGutterClass, NULL, WS_CHILD | WS_VISIBLE, 0, 0, 0, 0, h, (HMENU)(INT_PTR)ID_CTL_GUTTER, A.hinst, NULL);
    if (!ed_create(h))
    {
        return 0;
    }
    pn_create(h);
    A.accel = CreateAcceleratorTableW(kAccel, (int)(sizeof(kAccel) / sizeof(kAccel[0])));
    {
        HWND c = GetWindow(h, GW_CHILD);
        while (c)
        {
            if (c != A.edit && c != A.gutter)
            {
                SendMessageW(c, WM_SETFONT, (WPARAM)A.ui_font, TRUE);
            }
            c = GetWindow(c, GW_HWNDNEXT);
        }
    }
    pn_apply_font();
    {
        int w[6];
        RECT rc;
        GetClientRect(h, &rc);
        w[5] = rc.right;
        w[4] = rc.right - dp(80);
        w[3] = w[4] - dp(330);
        w[2] = w[3] - dp(250);
        w[1] = w[2] - dp(70);
        w[0] = w[1] - dp(110);
        SendMessageW(A.status, SB_SETPARTS, 6, (LPARAM)w);
    }
    DragAcceptFiles(h, TRUE);
    return 1;
}

static void status_parts(void)
{
    /* every part but the first is as wide as its text; the first (messages, signature help) takes the rest */
    static int last[6];
    int w[6];
    int pw[6];
    RECT rc;
    int right;
    int k;
    int sum = 0;
    if (!A.status || !A.hwnd)
    {
        return;
    }
    GetClientRect(A.hwnd, &rc);
    right = rc.right;
    pw[1] = status_text_w(g_st_text[1], NULL) + dp(16);
    pw[2] = status_text_w(g_check_text, A.ui_bold) + dp(16);
    pw[3] = g_st_text[3][0] ? status_text_w(g_st_text[3], NULL) + dp(16) : dp(8);
    pw[4] = g_st_text[4][0] ? status_text_w(g_st_text[4], NULL) + dp(16) : dp(8);
    pw[5] = status_text_w(g_st_text[5], NULL) + dp(36);    /* the size grip takes the last 20 pixels */
    if (pw[1] < dp(130))
    {
        pw[1] = dp(130);
    }
    if (pw[2] < dp(90))
    {
        pw[2] = dp(90);
    }
    for (k = 1; k < 6; k++)
    {
        sum += pw[k];
    }
    g_st_narrow = right - sum < dp(100);
    if (g_st_narrow)
    {
        /* a narrow window gives up the encoding part first, then the spare room of the position and check parts */
        sum -= pw[5] - dp(24);
        pw[5] = dp(24);
        if (right - sum < dp(100))
        {
            pw[1] = status_text_w(g_st_text[1], NULL) + dp(12);
            pw[2] = status_text_w(g_check_text, A.ui_bold) + dp(12);
            sum = pw[1] + pw[2] + pw[3] + pw[4] + pw[5];
        }
    }
    w[0] = right - sum;
    if (w[0] < dp(100))
    {
        w[0] = dp(100);
    }
    for (k = 1; k < 5; k++)
    {
        w[k] = w[k - 1] + pw[k];
    }
    w[5] = -1;
    if (!memcmp(last, w, sizeof(w)))
    {
        return;
    }
    memcpy(last, w, sizeof(w));
    SendMessageW(A.status, SB_SETPARTS, 6, (LPARAM)w);
    for (k = 1; k < 6; k++)
    {
        if (k == 2)
        {
            SendMessageW(A.status, SB_SETTEXTW, (WPARAM)(2 | SBT_OWNERDRAW), (LPARAM)g_check_text);
        }
        else
        {
            SendMessageW(A.status, SB_SETTEXTW, (WPARAM)k, (LPARAM)(k == 5 && g_st_narrow ? L"" : g_st_text[k]));
        }
    }
}

static void draw_status_part(DRAWITEMSTRUCT* d)
{
    wchar_t w[64];
    int ne = A.cur ? scd_diag_count(&A.diags, SCD_SEV_ERROR) : 0;
    COLORREF c = ne ? (A.dark ? RGB(0xF4, 0x87, 0x71) : RGB(0xC0, 0, 0)) : (A.dark ? RGB(0x6A, 0xC0, 0x6A) : RGB(0x1E, 0x7A, 0x1E));
    wcsncpy(w, g_check_text, 63);
    w[63] = 0;
    if (!wcscmp(w, L"Checking..."))
    {
        c = A.dark ? ed_color(10) : GetSysColor(COLOR_GRAYTEXT);
    }
    SetBkMode(d->hDC, TRANSPARENT);
    SetTextColor(d->hDC, c);
    SelectObject(d->hDC, A.ui_bold);
    DrawTextW(d->hDC, w, -1, &d->rcItem, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
}

static LRESULT CALLBACK main_proc(HWND h, UINT m, WPARAM wp, LPARAM lp)
{
    LRESULT drawn = 0;
    if (dark_main_message(h, m, wp, lp, &drawn))
    {
        return drawn;
    }
    switch (m)
    {
    case WM_CREATE:
        return main_create(h) ? 0 : -1;
    case WM_SIZE:
        if (A.edit)
        {
            if (wp != SIZE_MINIMIZED)
            {
                status_refresh();
                status_parts();
                layout();
                if (wp == SIZE_MAXIMIZED)
                {
                    A.S.maximized = 1;
                }
                else if (wp == SIZE_RESTORED)
                {
                    A.S.maximized = 0;
                }
            }
        }
        return 0;
    case WM_GETMINMAXINFO:
    {
        MINMAXINFO* mi = (MINMAXINFO*)lp;
        mi->ptMinTrackSize.x = dp(560);
        mi->ptMinTrackSize.y = dp(540);
        return 0;
    }
    case WM_DPICHANGED:
    {
        RECT* r = (RECT*)lp;
        A.dpi = HIWORD(wp);
        SetWindowPos(h, NULL, r->left, r->top, r->right - r->left, r->bottom - r->top, SWP_NOZORDER | SWP_NOACTIVATE);
        fonts_create();
        EnumChildWindows(h, set_font_cb, (LPARAM)A.ui_font);
        ed_set_font();
        pn_apply_font();
        layout();
        return 0;
    }
    case UI_WM_RELAYOUT:
        /* popups placed on the editor would stay behind when it moves */
        ed_assist_hide();
        layout();
        /* what would else be drawn late, after the new arrangement is shown */
        KillTimer(h, TM_HL);
        ed_highlight(0);
        if (A.S.showbottom && A.S.bottomtab == 2)
        {
            pn_bytes_flush();
        }
        return 0;
    case WM_ERASEBKGND:
        paint_background((HDC)wp);
        return 1;
    case WM_COMMAND:
    {
        int id = LOWORD(wp);
        int code = HIWORD(wp);
        if (id > ID_CMD_BASE && id < ID_CMD_LAST && (lp == 0 || (HWND)lp == A.rail || (HWND)lp == A.tool))
        {
            cmd_dispatch(id);
            return 0;
        }
        if ((HWND)lp == A.edit)
        {
            if (code == EN_CHANGE)
            {
                ed_text_changed();
            }
            else if (code == EN_VSCROLL || code == EN_HSCROLL)
            {
                ed_scrolled();
            }
            else if (code == EN_UPDATE)
            {
                InvalidateRect(A.gutter, NULL, FALSE);
            }
            return 0;
        }
        pn_command(wp, lp);
        return 0;
    }
    case WM_NOTIFY:
    {
        NMHDR* n = (NMHDR*)lp;
        LRESULT res = 0;
        if (n->hwndFrom == A.edit)
        {
            if (n->code == EN_SELCHANGE)
            {
                ed_caret_changed();
            }
            return 0;
        }
        if (n->hwndFrom == A.status)
        {
            if (n->code == NM_CLICK || n->code == NM_DBLCLK)
            {
                NMMOUSE* mm = (NMMOUSE*)lp;
                if (mm->dwItemSpec == 4)
                {
                    show_floc_report(1);
                }
            }
            return 0;
        }
        if (pn_notify(n, &res))
        {
            return res;
        }
        return 0;
    }
    case WM_DRAWITEM:
        if (wp == ID_CTL_STATUS)
        {
            DRAWITEMSTRUCT* d = (DRAWITEMSTRUCT*)lp;
            if (d->itemID == 2)
            {
                draw_status_part(d);
                return TRUE;
            }
        }
        break;
    case WM_TIMER:
        switch (wp)
        {
        case TM_CHECK:
            check_now();
            break;
        case TM_HL:
            KillTimer(h, TM_HL);
            ed_highlight(0);
            break;
        case TM_OUTLINE:
            KillTimer(h, TM_OUTLINE);
            pn_follow_caret();
            break;
        case TM_BYTES:
            KillTimer(h, TM_BYTES);
            pn_bytes_follow_caret();
            break;
        case TM_HOVER:
            KillTimer(h, TM_HOVER);
            {
                POINT p;
                GetCursorPos(&p);
                ScreenToClient(A.edit, &p);
                ed_hover_at(p.x, p.y);
            }
            break;
        default:
            break;
        }
        return 0;
    case WM_INITMENUPOPUP:
        menu_refresh();
        break;
    case WM_DROPFILES:
        open_dropped((HDROP)wp);
        return 0;
    case WM_CONTEXTMENU:
        if ((HWND)wp == A.tree || (HWND)wp == A.problems || (HWND)wp == A.output)
        {
            pn_context_menu((HWND)wp, (short)LOWORD(lp), (short)HIWORD(lp));
            return 0;
        }
        break;
    case WM_ACTIVATEAPP:
        if (wp && A.edit && !A.closing && scd_headers_stale())
        {
            reload_headers();
            check_now();
            out_printf("A header file changed on disk: headers reloaded");
        }
        break;
    case WM_SETTINGCHANGE:
        if (A.S.theme == 0 && A.edit && lp && !wcscmp((const wchar_t*)lp, L"ImmersiveColorSet"))
        {
            apply_theme();
        }
        break;
    case WM_CTLCOLOREDIT:
    case WM_CTLCOLORLISTBOX:
    case WM_CTLCOLORSTATIC:
        if (A.bk_brush)
        {
            SetTextColor((HDC)wp, ed_color(1));
            SetBkColor((HDC)wp, ed_color(0));
            return (LRESULT)A.bk_brush;
        }
        break;
    case WM_QUERYENDSESSION:
        /* Windows is shutting down: unsaved edits get the same question as a close */
        return doc_confirm_discard() ? TRUE : FALSE;
    case WM_ENDSESSION:
        if (wp)
        {
            settings_save();
        }
        return 0;
    case WM_CLOSE:
        if (!A.force_close && !doc_confirm_discard())
        {
            return 0;
        }
        {
            RECT r;
            WINDOWPLACEMENT wpl;
            wpl.length = sizeof(wpl);
            if (GetWindowPlacement(h, &wpl) && !A.offscreen)
            {
                r = wpl.rcNormalPosition;
                A.S.win_x = r.left;
                A.S.win_y = r.top;
                A.S.win_w = r.right - r.left;
                A.S.win_h = r.bottom - r.top;
                A.S.maximized = wpl.showCmd == SW_SHOWMAXIMIZED;
            }
        }
        A.closing = 1;
        DestroyWindow(h);
        return 0;
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    case WM_APP_TEST:
    {
        /* the messages above WM_APP carry pointers of this process: a message from another process must not reach them */
        return A.test_mode ? test_dispatch(wp, lp) : 0;
    }
    case WM_APP_VERIFY:
    {
        if (g_verify_running)
        {
            dlg_verify_message(wp, lp);
        }
        return 0;
    }
    default:
        break;
    }
    if (A.find_msg && m == A.find_msg)
    {
        ed_handle_findmsg(lp);
        return 0;
    }
    return DefWindowProcW(h, m, wp, lp);
}

static int register_classes(void)
{
    WNDCLASSEXW c;
    memset(&c, 0, sizeof(c));
    c.cbSize = sizeof(c);
    c.hInstance = A.hinst;
    c.hCursor = LoadCursorW(NULL, CURSOR_ARROW);
    c.lpfnWndProc = main_proc;
    c.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    c.lpszClassName = kMainClass;
    c.hIcon = LoadIconW(NULL, ICON_APP);
    if (!RegisterClassExW(&c))
    {
        return 0;
    }
    c.hIcon = NULL;
    c.hbrBackground = NULL;
    c.style = CS_DBLCLKS;
    c.lpfnWndProc = split_proc;
    c.lpszClassName = kSplitClass;
    if (!RegisterClassExW(&c))
    {
        return 0;
    }
    c.style = CS_HREDRAW | CS_VREDRAW;
    c.lpfnWndProc = caption_proc;
    c.lpszClassName = kCapClass;
    if (!RegisterClassExW(&c))
    {
        return 0;
    }
    c.style = 0;
    c.lpfnWndProc = gutter_proc;
    c.lpszClassName = kGutterClass;
    c.hCursor = LoadCursorW(NULL, CURSOR_ARROW);
    return RegisterClassExW(&c) ? 1 : 0;
}

int pump_messages_once(void)
{
    MSG msg;
    while (PeekMessageW(&msg, NULL, 0, 0, PM_REMOVE))
    {
        if (msg.message == WM_QUIT)
        {
            return 0;
        }
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    return 1;
}

int gui_main(int argc, char** argv)
{
    int a;
    const char* script = NULL;
    const char* logp = NULL;
    const char* ini = NULL;
    int sw = 0;
    int sh = 0;
    int dpi_override = 0;
    char** files = (char**)calloc((size_t)argc + 1, sizeof(char*));
    int nfiles = 0;
    INITCOMMONCONTROLSEX icc;
    MSG msg;
    int x;
    int y;
    int w;
    int hgt;
    DWORD exstyle = 0;
    int rc = 0;
    memset(&A, 0, sizeof(A));
    A.hinst = GetModuleHandleW(NULL);
    {
        char exe[MAXP];
        DWORD n = GetModuleFileNameA(NULL, exe, sizeof(exe));
        if (n == 0 || n >= sizeof(exe))
        {
            exe[0] = 0;
        }
        path_dir(exe, A.exe_dir, sizeof(A.exe_dir));
    }
    make_default_def();
    settings_defaults();
    for (a = 1; a < argc; a++)
    {
        if (!strncmp(argv[a], "-I", 2))
        {
            const char* d = argv[a][2] ? argv[a] + 2 : a + 1 < argc ? argv[++a] : NULL;
            if (d && A.S.n_inc < SCD_MAX_INC)
            {
                snprintf(A.S.inc[A.S.n_inc++], MAXP, "%s", d);
            }
        }
        else if (!strcmp(argv[a], "--gui-test") && a + 1 < argc)
        {
            script = argv[++a];
            A.test_mode = 1;
        }
        else if (!strcmp(argv[a], "--gui-log") && a + 1 < argc)
        {
            logp = argv[++a];
        }
        else if (!strcmp(argv[a], "--ini") && a + 1 < argc)
        {
            ini = argv[++a];
        }
        else if (!strcmp(argv[a], "--size") && a + 1 < argc)
        {
            sscanf(argv[++a], "%dx%d", &sw, &sh);
        }
        else if (!strcmp(argv[a], "--dpi") && a + 1 < argc)
        {
            dpi_override = atoi(argv[++a]);
            dpi_override = dpi_override * 96 / 100;
        }
        else if (!strcmp(argv[a], "--offscreen"))
        {
            A.offscreen = 1;
        }
        else if (!strcmp(argv[a], "--detached") || !strcmp(argv[a], "--wait") || !strcmp(argv[a], "--gui"))
        {
            continue;
        }
        else if (argv[a][0] != '-')
        {
            files[nfiles++] = argv[a];
        }
    }
    /* settings: an explicit ini, else scd.ini beside the executable, else %APPDATA%\scd\scd.ini; a test run keeps none */
    if (ini)
    {
        snprintf(A.ini_path, sizeof(A.ini_path), "%s", ini);
    }
    else if (!A.test_mode)
    {
        char p[MAXP];
        snprintf(p, sizeof(p), "%s\\scd.ini", A.exe_dir);
        if (file_mtime(p))
        {
            snprintf(A.ini_path, sizeof(A.ini_path), "%s", p);
        }
        else
        {
            char ad[MAXP];
            if (GetEnvironmentVariableA("APPDATA", ad, sizeof(ad)))
            {
                snprintf(A.ini_path, sizeof(A.ini_path), "%s\\scd\\scd.ini", ad);
            }
        }
    }
    if (A.ini_path[0] && (file_mtime(A.ini_path) || ini))
    {
        int keep = A.S.n_inc;
        char saved[SCD_MAX_INC][MAXP];
        int i;
        for (i = 0; i < keep; i++)
        {
            snprintf(saved[i], MAXP, "%s", A.S.inc[i]);
        }
        A.S.n_inc = 0;
        settings_load();
        for (i = 0; i < keep && A.S.n_inc < SCD_MAX_INC; i++)
        {
            /* a -I directory that an earlier run stored in the ini is not added a second time */
            int k;
            int have = 0;
            for (k = 0; k < A.S.n_inc; k++)
            {
                if (!_stricmp(A.S.inc[k], saved[i]))
                {
                    have = 1;
                    break;
                }
            }
            if (!have)
            {
                snprintf(A.S.inc[A.S.n_inc++], MAXP, "%s", saved[i]);
            }
        }
    }
    A.dpi = dpi_override;
    CoInitializeEx(NULL, COINIT_APARTMENTTHREADED);
    OleInitialize(NULL);
    icc.dwSize = sizeof(icc);
    icc.dwICC = ICC_BAR_CLASSES | ICC_TAB_CLASSES | ICC_LISTVIEW_CLASSES | ICC_TREEVIEW_CLASSES | ICC_PROGRESS_CLASS | ICC_STANDARD_CLASSES |
                ICC_COOL_CLASSES;
    InitCommonControlsEx(&icc);
    if (!LoadLibraryW(L"Msftedit.dll"))
    {
        MessageBoxW(NULL, L"Msftedit.dll (RichEdit 5) is not available.", L"scd", MB_OK | MB_ICONERROR);
        free(files);
        return 1;
    }
    if (scd_init() < 0)
    {
        free(files);
        return 1;
    }
    if (!register_classes())
    {
        free(files);
        return 1;
    }
    A.find_msg = RegisterWindowMessageW(FINDMSGSTRINGW);
    reload_headers();
    x = A.S.win_x;
    y = A.S.win_y;
    w = sw ? sw : A.S.win_w;
    hgt = sh ? sh : A.S.win_h;
    if (x != CW_USEDEFAULT && y != CW_USEDEFAULT)
    {
        /* a saved position on a monitor that is gone (or an off-screen test session) would hide the window */
        RECT want;
        want.left = x;
        want.top = y;
        want.right = x + (w > 0 ? w : 1);
        want.bottom = y + (hgt > 0 ? hgt : 1);
        if (!MonitorFromRect(&want, MONITOR_DEFAULTTONULL))
        {
            x = CW_USEDEFAULT;
            y = CW_USEDEFAULT;
        }
    }
    /* the automation mode never takes the focus or covers the user's windows: it is always created off screen */
    if (A.test_mode)
    {
        A.offscreen = 1;
    }
    if (A.offscreen)
    {
        x = -32000;
        y = -32000;
        exstyle = WS_EX_NOACTIVATE;
    }
    {
        int eff = dpi_override ? dpi_override : 96;
        if (dpi_override)
        {
            w = w * eff / 96;
            hgt = hgt * eff / 96;
        }
    }
    A.hwnd = CreateWindowExW(exstyle, kMainClass, L"scd", WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN, x, y, w, hgt, NULL, NULL, A.hinst, NULL);
    if (!A.hwnd)
    {
        free(files);
        return 1;
    }
    apply_theme();
    pn_headers_loaded();
    /* the panes come back as they were left: the tabs are selected, layout shows what is open */
    SendMessageW(A.tabl, TCM_SETCURSEL, (WPARAM)A.S.lefttab, 0);
    SendMessageW(A.tabb, TCM_SETCURSEL, (WPARAM)A.S.bottomtab, 0);
    layout();
    rail_update();
    ed_zoom(-1000);
    ShowWindow(A.hwnd, A.offscreen ? SW_SHOWNOACTIVATE : (A.S.maximized && !A.test_mode ? SW_SHOWMAXIMIZED : SW_SHOW));
    UpdateWindow(A.hwnd);
    if (nfiles == 0 && !A.test_mode)
    {
        doc_new();
    }
    else if (nfiles == 0)
    {
        A.doc.kind = DOC_NEW;
        A.doc.rt_ok = 1;
        out_printf("scd test session");
    }
    for (a = 0; a < nfiles; a++)
    {
        if (a == 0)
        {
            doc_open(files[a]);
        }
    }
    if (nfiles > 1)
    {
        out_printf("Only %s was opened: the editor holds one document (%d other file%s ignored).", path_name(files[0]), nfiles - 1, nfiles == 2 ? "" : "s");
    }
    status_refresh();
    doc_update_title();
    if (!A.test_mode)
    {
        headers_prompt();
    }
    if (script)
    {
        snprintf(A.test_log_path, sizeof(A.test_log_path), "%s", logp ? logp : "");
        test_start_driver(script);
    }
    while (GetMessageW(&msg, NULL, 0, 0) > 0)
    {
        if (ui_edit_message(&msg))
        {
            continue;
        }
        if (A.find_dlg && IsDialogMessageW(A.find_dlg, &msg))
        {
            continue;
        }
        if (g_modeless && IsDialogMessageW(g_modeless, &msg))
        {
            continue;
        }
        if (A.accel && TranslateAcceleratorW(A.hwnd, A.accel, &msg))
        {
            continue;
        }
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    rc = A.cmd_result;
    settings_save();
    free(files);
    ed_destroy();
    OleUninitialize();
    return rc;
}
