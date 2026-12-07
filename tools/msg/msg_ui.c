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
 *  tools\msg\msg_ui.c
 */

/*
    The main window of the editor: menus, toolbar, status bar, layout and splitters, settings, theme,
    the root folder and the command dispatch.

    Settings are in the file of --ini, else msg.ini beside the executable when it exists, else
    %APPDATA%\msg\msg.ini. A test run uses only the file of --ini.
*/

#include <ctype.h>
#include <stdarg.h>

#include "msg_gui.h"

App A;

static const wchar_t kMainClass[] = L"MsgToolMain";
static int g_drag;              /* 1 left, 2 right, 3 bottom, 4 editor splitter */
static RECT g_split[4];

void u8w(const char* s, wchar_t* w, int cap)
{
    if (!MultiByteToWideChar(CP_UTF8, 0, s, -1, w, cap))
    {
        w[cap - 1] = 0;
    }
}

void wu8(const wchar_t* w, char* s, int cap)
{
    if (!WideCharToMultiByte(CP_UTF8, 0, w, -1, s, cap, NULL, NULL))
    {
        s[cap - 1] = 0;
    }
}

int dp(int v)
{
    return MulDiv(v, A.dpi ? A.dpi : 96, 96);
}

const char* path_name(const char* p)
{
    const char* s = p + strlen(p);
    while (s > p && s[-1] != '\\' && s[-1] != '/')
    {
        s--;
    }
    return s;
}

void out_printf(const char* fmt, ...)
{
    char b[2048];
    wchar_t w[2048];
    int n;
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(b, sizeof(b) - 2, fmt, ap);
    va_end(ap);
    strcat(b, "\r\n");
    u8w(b, w, 2048);
    n = GetWindowTextLengthW(A.output);
    SendMessageW(A.output, EM_SETSEL, (WPARAM)n, (LPARAM)n);
    SendMessageW(A.output, EM_REPLACESEL, FALSE, (LPARAM)w);
}

void status_msg(const char* fmt, ...)
{
    char b[600];
    wchar_t w[600];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(b, sizeof(b), fmt, ap);
    va_end(ap);
    u8w(b, w, 600);
    SendMessageW(A.status, SB_SETTEXTW, 0, (LPARAM)w);
}

static void enable(int id, int on)
{
    EnableMenuItem(GetMenu(A.hwnd), (UINT)id, MF_BYCOMMAND | (on ? MF_ENABLED : MF_GRAYED));
    SendMessageW(A.tb, TB_ENABLEBUTTON, (WPARAM)id, MAKELPARAM(on, 0));
}

const char* ui_guard_root(void)
{
    DWORD e;
    if (!A.S.root[0] || GetFileAttributesA(A.S.root) != INVALID_FILE_ATTRIBUTES)
    {
        return A.S.root;
    }
    e = GetLastError();
    return e == ERROR_FILE_NOT_FOUND || e == ERROR_PATH_NOT_FOUND || e == ERROR_NOT_READY || e == ERROR_BAD_NETPATH
           || e == ERROR_BAD_NET_NAME ? "" : A.S.root;
}

void ui_refresh(void)
{
    wchar_t title[MAXP * 2];
    char t[MAXP * 2];
    int dirty = doc_dirty();
    int on = A.doc.loaded;
    int errors = doc_errors();
    HMENU m = GetMenu(A.hwnd);
    if (on && A.doc.save_path[0] && _stricmp(A.doc.save_path, A.doc.file.path))
    {
        /* after Save As the title names the file Save writes first */
        snprintf(t, sizeof(t), "%s%s (from %s) - msg", dirty ? "*" : "", path_name(A.doc.save_path),
                 path_name(A.doc.file.path));
    }
    else if (on)
    {
        snprintf(t, sizeof(t), "%s%s - msg", dirty ? "*" : "", path_name(A.doc.file.path));
    }
    else
    {
        snprintf(t, sizeof(t), "msg");
    }
    u8w(t, title, MAXP * 2);
    SetWindowTextW(A.hwnd, title);
    snprintf(t, sizeof(t), "%d error(s), %d warning(s)", errors, A.nprob - errors);
    u8w(t, title, 128);
    SendMessageW(A.status, SB_SETTEXTW, 1, (LPARAM)title);
    {
        static const char* const discs[MSG_VERSIONS] = {"Leon disc", "Claire disc", "Japanese Leon disc",
                                                        "Japanese Claire disc", "Italian Leon disc",
                                                        "Italian Claire disc", "Italian release Leon disc",
                                                        "Italian release Claire disc", "German Leon disc",
                                                        "German Claire disc", "German release Leon disc",
                                                        "German release Claire disc", "French Leon disc",
                                                        "French Claire disc", "French release Leon disc",
                                                        "French release Claire disc", "Spanish Leon disc", "Spanish Claire disc",
                                                        "Spanish release Leon disc", "Spanish release Claire disc", "UK English Leon disc",
                                                        "UK English Claire disc", "UK English release Leon disc",
                                                        "UK English release Claire disc"};
        int version = A.S.root[0] ? msg_version_of_root(A.S.root) : -1;
        snprintf(t, sizeof(t), "%s  |  %s", dirty ? "Modified" : "Unmodified",
                 !A.S.root[0] ? "no root folder" : version < 0 ? "root folder not found" : discs[version]);
    }
    u8w(t, title, 128);
    SendMessageW(A.status, SB_SETTEXTW, 2, (LPARAM)title);
    enable(ID_SAVE, on);
    enable(ID_SAVEAS, on);
    enable(ID_EXPORT_TEXT, on);
    enable(ID_IMPORT_TEXT, on);
    enable(ID_EXPORT_RAW, on && A.doc.file.kind != MSG_KIND_FIXED);
    enable(ID_EXPORT_PNG, on);
    enable(ID_REVERT, on && dirty);
    enable(ID_REVERT_MSG, on && A.doc.file.ntab && doc_seg_changed(A.cur_table, A.doc.file.tab[A.cur_table].ent[A.cur_entry]));
    enable(ID_UNDO, on && A.doc.undo_pos > 0);
    enable(ID_REDO, on && A.doc.undo_pos < A.doc.nundo);
    enable(ID_FINDNEXT, on);
    enable(ID_FINDPREV, on);
    CheckMenuRadioItem(m, ID_THEME_AUTO, ID_THEME_DARK, (UINT)(ID_THEME_AUTO + A.S.theme), MF_BYCOMMAND);
    CheckMenuRadioItem(m, ID_STAGE_AUTO, ID_STAGE_7, (UINT)(ID_STAGE_AUTO + A.stage_choice), MF_BYCOMMAND);
}

/* ------------------------------------------------------------------------------ settings */

static void settings_defaults(void)
{
    memset(&A.S, 0, sizeof(A.S));
    A.S.stage = 1;
    A.S.win_x = A.S.win_y = CW_USEDEFAULT;
    A.S.win_w = 1440;
    A.S.win_h = 900;
    A.S.leftw = 210;
    A.S.rightw = 660;
    A.S.bottomh = 200;
    A.S.edith = 240;
}

#define INT_SETTINGS(X)                                                                                          \
    X(theme) X(stage) X(win_x) X(win_y) X(win_w) X(win_h) X(maximized) X(leftw) X(rightw) X(bottomh) X(edith)

static void settings_load(void)
{
    wchar_t ini[MAXP];
    wchar_t v[MAXP];
    u8w(A.ini_path, ini, MAXP);
    if (!A.ini_path[0] || GetFileAttributesW(ini) == INVALID_FILE_ATTRIBUTES)
    {
        return;
    }
#define X(n) A.S.n = (int)GetPrivateProfileIntW(L"msg", L## #n, A.S.n, ini);
    INT_SETTINGS(X)
#undef X
    GetPrivateProfileStringW(L"msg", L"root", L"", v, MAXP, ini);
    wu8(v, A.S.root, MAXP);
    GetPrivateProfileStringW(L"msg", L"last_dir", L"", v, MAXP, ini);
    wu8(v, A.S.last_dir, MAXP);
    if (A.S.theme < 0 || A.S.theme > 2)
    {
        A.S.theme = 0;
    }
    if (A.S.stage < 1 || A.S.stage > 7)
    {
        A.S.stage = 1;
    }
}

void settings_save(void)
{
    wchar_t ini[MAXP];
    wchar_t v[MAXP];
    char dir[MAXP];
    char err[MSG_ERR];
    char* slash;
    if (!A.ini_path[0])
    {
        return;
    }
    snprintf(dir, sizeof(dir), "%s", A.ini_path);
    slash = strrchr(dir, '\\');
    if (slash)
    {
        *slash = 0;
        u8w(dir, v, MAXP);
        CreateDirectoryW(v, NULL);
    }
    /* the ini obeys the same rule as every other file the tool writes */
    if (!msg_path_writable(A.ini_path, ui_guard_root(), err))
    {
        return;
    }
    u8w(A.ini_path, ini, MAXP);
#define X(n)                                                                                                     \
    swprintf(v, MAXP, L"%d", A.S.n);                                                                             \
    WritePrivateProfileStringW(L"msg", L## #n, v, ini);
    INT_SETTINGS(X)
#undef X
    u8w(A.S.root, v, MAXP);
    WritePrivateProfileStringW(L"msg", L"root", v, ini);
    u8w(A.S.last_dir, v, MAXP);
    WritePrivateProfileStringW(L"msg", L"last_dir", v, ini);
}

/* ---------------------------------------------------------------------------- root folder */

int root_valid(const char* dir, char* err)
{
    char p[MAXP + 64];
    int version = dir[0] ? msg_version_of_root(dir) : -1;
    if (version < 0)
    {
        snprintf(err, MSG_ERR, "The folder has none of SLUS_007.48, SLUS_007.56, SLPS_015.10, SLPS_015.11, SLES_009.75, SLES_109.75,"
                 " SLES_009.74, SLES_109.74, SLES_009.73, SLES_109.73, SLES_009.76, SLES_109.76, SLES_009.72 and SLES_109.72.");
        return 0;
    }
    snprintf(p, sizeof(p), "%s\\COMMON\\DATA\\TEX.TIM", dir);
    if (GetFileAttributesA(p) == INVALID_FILE_ATTRIBUTES)
    {
        snprintf(err, MSG_ERR, "The folder has no COMMON\\DATA\\TEX.TIM.");
        return 0;
    }
    snprintf(p, sizeof(p), "%s\\PL%d\\RDT", dir, version & 1);
    if (GetFileAttributesA(p) == INVALID_FILE_ATTRIBUTES)
    {
        snprintf(err, MSG_ERR, "The folder has no PL%d\\RDT.", version & 1);
        return 0;
    }
    return 1;
}

void ui_set_root(const char* dir)
{
    char p[MAXP + 32];
    char err[MSG_ERR];
    int n;
    snprintf(A.S.root, MAXP, "%s", dir);
    n = (int)strlen(A.S.root);
    while (n > 3 && (A.S.root[n - 1] == '\\' || A.S.root[n - 1] == '/'))
    {
        A.S.root[--n] = 0;
    }
    if (A.exe_loaded)
    {
        msg_file_free(&A.exe);
        A.exe_loaded = 0;
    }
    /* a folder without an executable fails to load under the first name */
    n = msg_version_of_root(A.S.root);
    snprintf(p, sizeof(p), "%s\\%s", A.S.root, msg_exe_names[n < 0 ? 0 : n]);
    A.exe_loaded = msg_file_load(&A.exe, p, err);
    if (!A.exe_loaded)
    {
        out_printf("Item names and branch options are not available: %s", err);
    }
    A.font_stage = 0;
    doc_close();
    /* search results name files of the old root */
    A.nres = 0;
    view_fill_results();
    view_fill_tree();
    view_doc_loaded();
    settings_save();
    out_printf("Root folder: %s (read only)", A.S.root);
}

/* --------------------------------------------------------------------------------- theme */

static int system_dark(void)
{
    DWORD v = 1;
    DWORD n = sizeof(v);
    if (RegGetValueW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                     L"AppsUseLightTheme", RRF_RT_REG_DWORD, NULL, &v, &n) != ERROR_SUCCESS)
    {
        return 0;
    }
    return v == 0;
}

void ui_apply_theme(void)
{
    BOOL dark;
    COLORREF back;
    COLORREF fore;
    HWND lists[4];
    int i;
    A.dark = A.S.theme == 2 || (A.S.theme == 0 && system_dark());
    dark = A.dark;
    back = A.dark ? RGB(0x1E, 0x1E, 0x1E) : GetSysColor(COLOR_WINDOW);
    fore = A.dark ? RGB(0xD4, 0xD4, 0xD4) : GetSysColor(COLOR_WINDOWTEXT);
    DwmSetWindowAttribute(A.hwnd, 20, &dark, sizeof(dark));
    lists[0] = A.list;
    lists[1] = A.problems;
    lists[2] = A.codes;
    lists[3] = A.results;
    for (i = 0; i < 4; i++)
    {
        SetWindowTheme(lists[i], A.dark ? L"DarkMode_Explorer" : L"Explorer", NULL);
        ListView_SetBkColor(lists[i], back);
        ListView_SetTextBkColor(lists[i], back);
        ListView_SetTextColor(lists[i], fore);
    }
    SetWindowTheme(A.tree, A.dark ? L"DarkMode_Explorer" : L"Explorer", NULL);
    TreeView_SetBkColor(A.tree, back);
    TreeView_SetTextColor(A.tree, fore);
    SetWindowTheme(A.edit, A.dark ? L"DarkMode_Explorer" : NULL, NULL);
    SetWindowTheme(A.output, A.dark ? L"DarkMode_Explorer" : NULL, NULL);
    SetWindowTheme(A.bytes, A.dark ? L"DarkMode_Explorer" : NULL, NULL);
    SetWindowTheme(A.table, A.dark ? L"DarkMode_CFD" : NULL, NULL);
    SetWindowTheme(A.stage, A.dark ? L"DarkMode_CFD" : NULL, NULL);
    SetWindowTheme(A.item, A.dark ? L"DarkMode_CFD" : NULL, NULL);
    SetWindowTheme(A.prev, A.dark ? L"DarkMode_Explorer" : NULL, NULL);
    SetWindowTheme(A.next, A.dark ? L"DarkMode_Explorer" : NULL, NULL);
    dark_apply();
    if (A.dlg)
    {
        dark_dialog(A.dlg);
    }
    RedrawWindow(A.hwnd, NULL, NULL, RDW_INVALIDATE | RDW_ERASE | RDW_FRAME | RDW_ALLCHILDREN);
    ui_refresh();
}

/* -------------------------------------------------------------------------------- layout */

static void place(HWND h, int x, int y, int w, int hh)
{
    MoveWindow(h, x, y, w > 0 ? w : 0, hh > 0 ? hh : 0, TRUE);
}

void ui_layout(void)
{
    RECT c;
    RECT r;
    int top;
    int bottom;
    int w;
    int gap = dp(5);
    int row = dp(26);
    int head;
    int lw;
    int rw;
    int bh;
    int eh;
    int cx;
    int cw;
    int x;
    int y;
    int upper;
    int parts[3];
    int pw;
    int ph;
    RECT page;
    HWND panes[TAB_COUNT];
    int i;
    if (!A.status)
    {
        return;
    }
    GetClientRect(A.hwnd, &c);
    SendMessageW(A.tb, TB_AUTOSIZE, 0, 0);
    GetWindowRect(A.tb, &r);
    top = r.bottom - r.top + dp(2);
    SendMessageW(A.status, WM_SIZE, 0, 0);
    GetWindowRect(A.status, &r);
    bottom = c.bottom - (r.bottom - r.top);
    w = c.right;
    parts[0] = w - dp(420);
    parts[1] = w - dp(230);
    parts[2] = -1;
    SendMessageW(A.status, SB_SETPARTS, 3, (LPARAM)parts);

    lw = dp(A.S.leftw);
    rw = dp(A.S.rightw);
    bh = dp(A.S.bottomh);
    lw = lw > w / 4 ? w / 4 : lw;
    /* a narrow window gives the message list room before the tree and the preview */
    if (w < dp(1100) && lw > dp(160))
    {
        lw = dp(160);
    }
    rw = rw > w - lw - 2 * gap - dp(420) ? w - lw - 2 * gap - dp(420) : rw;
    rw = rw < dp(332) ? dp(332) : rw;
    /* under this width the item box takes a second row */
    head = rw < dp(440) ? 2 * row : row;
    bh = bh > (bottom - top) / 2 ? (bottom - top) / 2 : bh;
    /* a small window gives up bottom pane height before the preview falls under 320x240 */
    upper = bottom - top - gap - head - MSG_SCREEN_H - dp(72);
    if (bh > upper)
    {
        bh = upper > dp(80) ? upper : dp(80);
    }
    upper = bottom - top - bh - gap;

    place(A.tree, 0, top, lw, upper);
    SetRect(&g_split[0], lw, top, lw + gap, top + upper);
    cx = lw + gap;
    cw = w - cx - rw - gap;
    SetRect(&g_split[1], cx + cw, top, cx + cw + gap, top + upper);
    SetRect(&g_split[2], 0, top + upper, w, top + upper + gap);

    eh = dp(A.S.edith);
    eh = eh > upper - dp(180) ? upper - dp(180) : eh;
    eh = eh < dp(80) ? dp(80) : eh;
    place(A.table_label, cx, top + dp(4), dp(44), row - dp(4));
    place(A.table, cx + dp(46), top, cw - dp(46), dp(300));
    place(A.list, cx, top + row + dp(2), cw, upper - eh - gap - row - dp(2));
    y = top + upper - eh - gap;
    SetRect(&g_split[3], cx, y, cx + cw, y + gap);
    y += gap;
    place(A.edit_label, cx, y, cw, dp(20));
    place(A.edit, cx, y + dp(20), cw, eh - dp(20));

    x = cx + cw + gap;
    place(A.stage_label, x, top + dp(4), dp(64), row - dp(4));
    place(A.stage, x + dp(66), top, dp(80), dp(300));
    place(A.prev, x + dp(154), top, dp(28), row - dp(2));
    place(A.page_label, x + dp(186), top + dp(4), dp(74), row - dp(4));
    place(A.next, x + dp(262), top, dp(28), row - dp(2));
    if (head > row)
    {
        place(A.item_label, x, top + row + dp(4), dp(64), row - dp(4));
        place(A.item, x + dp(66), top + row, dp(224), dp(400));
    }
    else
    {
        place(A.item_label, x + dp(298), top + dp(4), dp(32), row - dp(4));
        place(A.item, x + dp(332), top, rw - dp(332) > dp(200) ? dp(200) : rw - dp(332), dp(400));
    }
    pw = rw;
    ph = pw * MSG_SCREEN_H / MSG_SCREEN_W;
    if (ph > upper - head - dp(70))
    {
        ph = upper - head - dp(70);
    }
    /* the smallest window keeps the whole picture and gives up room of the line under it */
    if (ph < MSG_SCREEN_H && pw >= MSG_SCREEN_W && upper - head - dp(36) >= MSG_SCREEN_H)
    {
        ph = MSG_SCREEN_H;
    }
    place(A.preview, x, top + head + dp(2), pw, ph);
    place(A.info, x + dp(4), top + head + ph + dp(6), pw - dp(8), upper - head - ph - dp(6));

    y = top + upper + gap;
    place(A.tabb, 0, y, w, bottom - y);
    SetRect(&page, 0, y, w, bottom);
    TabCtrl_AdjustRect(A.tabb, FALSE, &page);
    panes[TAB_PROBLEMS] = A.problems;
    panes[TAB_CODES] = A.codes;
    panes[TAB_BYTES] = A.bytes;
    panes[TAB_OUTPUT] = A.output;
    panes[TAB_RESULTS] = A.results;
    for (i = 0; i < TAB_COUNT; i++)
    {
        SetWindowPos(panes[i], HWND_TOP, page.left, page.top, page.right - page.left, page.bottom - page.top, SWP_NOACTIVATE);
    }
    InvalidateRect(A.hwnd, NULL, TRUE);
}

static int split_at(int x, int y)
{
    POINT p;
    int i;
    p.x = x;
    p.y = y;
    for (i = 0; i < 4; i++)
    {
        if (PtInRect(&g_split[i], p))
        {
            return i + 1;
        }
    }
    return 0;
}

static void drag_to(int x, int y)
{
    RECT c;
    int dpi = A.dpi ? A.dpi : 96;
    int v;
    GetClientRect(A.hwnd, &c);
    if (g_drag == 1)
    {
        v = MulDiv(x, 96, dpi);
        A.S.leftw = v < 100 ? 100 : v;
    }
    else if (g_drag == 2)
    {
        v = MulDiv(c.right - x, 96, dpi);
        A.S.rightw = v < 332 ? 332 : v;
    }
    else if (g_drag == 3)
    {
        RECT s;
        GetWindowRect(A.status, &s);
        v = MulDiv(c.bottom - (s.bottom - s.top) - y, 96, dpi);
        A.S.bottomh = v < 80 ? 80 : v;
    }
    else if (g_drag == 4)
    {
        v = MulDiv(g_split[2].top - y, 96, dpi);
        A.S.edith = v < 80 ? 80 : v;
    }
    ui_layout();
}

/* ------------------------------------------------------------------------------ commands */

static const char* const g_cmd_names[] = {
#define X(n) #n,
    CMD_LIST(X)
#undef X
};

int ui_command_by_name(const char* name)
{
    int i;
    for (i = 0; i < (int)(sizeof(g_cmd_names) / sizeof(g_cmd_names[0])); i++)
    {
        if (!_stricmp(name, g_cmd_names[i]))
        {
            return ID_NONE + 1 + i;
        }
    }
    return 0;
}

static void open_command(void)
{
    char path[MAXP];
    if (dlg_pick(0, L"Message files\0*.RDT;SLUS_007.*;SLPS_015.*;SLES_*;*.BIN;*.msg\0All files\0*.*\0", "", path))
    {
        doc_open(path, "");
    }
}

static void clipboard(UINT m)
{
    /* the test mode never touches the clipboard */
    if (A.test_mode)
    {
        status_msg("The clipboard is not used in test mode.");
        return;
    }
    doc_undo_break();
    SendMessageW(A.edit, m, 0, 0);
    doc_undo_break();
}

static void step_entry(int dir)
{
    if (A.doc.loaded && A.doc.file.ntab)
    {
        int e = A.cur_entry + dir;
        if (e >= 0 && e < A.doc.file.tab[A.cur_table].nent)
        {
            view_select(A.cur_table, e);
        }
    }
}

static void close_now(void)
{
    A.force_close = 1;
    PostMessageW(A.hwnd, WM_CLOSE, 0, 0);
}

void ui_command(int id)
{
    char path[MAXP];
    /* a dialog that disables the window holds back everything but the theme; the find dialog does not */
    if (A.dlg && !IsWindowEnabled(A.hwnd) && (id < ID_THEME_AUTO || id > ID_THEME_DARK))
    {
        return;
    }
    if (id >= ID_STAGE_AUTO && id <= ID_STAGE_7)
    {
        A.stage_choice = id - ID_STAGE_AUTO;
        if (A.stage_choice)
        {
            A.S.stage = A.stage_choice;
        }
        SendMessageW(A.stage, CB_SETCURSEL, (WPARAM)A.stage_choice, 0);
        view_preview_update();
        ui_refresh();
        return;
    }
    switch (id)
    {
    case ID_OPEN:
        open_command();
        break;
    case ID_ROOT:
        if (doc_dirty())
        {
            dlg_unsaved(dlg_root);
        }
        else
        {
            dlg_root();
        }
        break;
    case ID_SAVE:
        doc_save(NULL);
        break;
    case ID_SAVEAS:
        doc_save_as();
        break;
    case ID_EXPORT_TEXT:
    case ID_EXPORT_RAW:
    case ID_EXPORT_PNG:
        doc_export(id, NULL);
        break;
    case ID_IMPORT_TEXT:
        if (dlg_pick(0, L"Message text\0*.txt\0All files\0*.*\0", "", path))
        {
            doc_import(path);
        }
        break;
    case ID_REVERT:
        doc_revert_all();
        break;
    case ID_EXIT:
        SendMessageW(A.hwnd, WM_CLOSE, 0, 0);
        break;
    case ID_UNDO:
        doc_undo(0);
        break;
    case ID_REDO:
        doc_undo(1);
        break;
    case ID_CUT:
        clipboard(WM_CUT);
        break;
    case ID_COPY:
        clipboard(WM_COPY);
        break;
    case ID_PASTE:
        clipboard(WM_PASTE);
        break;
    case ID_SELALL:
        SendMessageW(A.edit, EM_SETSEL, 0, -1);
        break;
    case ID_FIND:
        dlg_find();
        break;
    case ID_FINDNEXT:
    case ID_FINDPREV:
        if (!A.find_text[0])
        {
            dlg_find();
        }
        else
        {
            doc_find(id == ID_FINDNEXT ? 1 : -1);
        }
        break;
    case ID_REVERT_MSG:
        if (A.doc.loaded && A.doc.file.ntab)
        {
            int s = A.doc.file.tab[A.cur_table].ent[A.cur_entry];
            char* o;
            const MsgSeg* g = &A.doc.orig.tab[A.cur_table].seg[s];
            MsgBuf b = {0};
            msg_decode(g->p, g->body, A.doc.orig.stage, msg_entry_lang(&A.doc.orig.tab[A.cur_table], A.cur_entry), 1, &b);
            o = b.p ? (char*)b.p : NULL;
            doc_set_text(A.cur_table, s, o ? o : "", 2);
            msg_buf_free(&b);
            view_reload();
        }
        break;
    case ID_NEXTMSG:
        step_entry(1);
        break;
    case ID_PREVMSG:
        step_entry(-1);
        break;
    case ID_NEXTPAGE:
        view_set_page(A.page + 1);
        break;
    case ID_PREVPAGE:
        view_set_page(A.page - 1);
        break;
    case ID_NEXTPROB:
        if (A.nprob)
        {
            int i;
            for (i = 0; i < A.nprob; i++)
            {
                if (A.prob[i].table > A.cur_table || (A.prob[i].table == A.cur_table && A.prob[i].entry > A.cur_entry))
                {
                    break;
                }
            }
            view_show_tab(TAB_PROBLEMS);
            view_open_problem(i < A.nprob ? i : 0);
        }
        break;
    case ID_THEME_AUTO:
    case ID_THEME_LIGHT:
    case ID_THEME_DARK:
        A.S.theme = id - ID_THEME_AUTO;
        ui_apply_theme();
        break;
    case ID_TAB_PROBLEMS:
    case ID_TAB_CODES:
    case ID_TAB_BYTES:
    case ID_TAB_OUTPUT:
    case ID_TAB_RESULTS:
        view_show_tab(id - ID_TAB_PROBLEMS);
        break;
    case ID_SHORTCUTS:
        dlg_text(L"Keyboard shortcuts",
                 L"Ctrl+O\tOpen a file\r\nCtrl+S\tSave\r\nCtrl+Shift+S\tSave as\r\nCtrl+Z / Ctrl+Y\tUndo / redo\r\n"
                 L"Ctrl+F\tFind\r\nF3 / Shift+F3\tFind next / previous\r\nCtrl+Up / Ctrl+Down\tPrevious / next message\r\n"
                 L"Ctrl+PgUp / Ctrl+PgDn\tPrevious / next preview page\r\nF8\tNext problem\r\nF1\tControl codes");
        break;
    case ID_ABOUT:
        dlg_text(L"About msg",
                 L"msg - Resident Evil 2 message editor\r\n\r\nReads the root folder and never writes inside it or any "
                 L"other game disc folder.\r\nThe fonts of the preview are read from the root folder.");
        break;
    }
    ui_refresh();
}

/* ---------------------------------------------------------------------------- menu, bars */

static void item(HMENU m, int id, const wchar_t* text)
{
    AppendMenuW(m, id ? MF_STRING : MF_SEPARATOR, (UINT_PTR)id, text);
}

static HMENU make_menu(void)
{
    HMENU bar = CreateMenu();
    HMENU f = CreatePopupMenu();
    HMENU e = CreatePopupMenu();
    HMENU v = CreatePopupMenu();
    HMENU th = CreatePopupMenu();
    HMENU st = CreatePopupMenu();
    HMENU h = CreatePopupMenu();
    wchar_t s[32];
    int i;
    item(f, ID_OPEN, L"&Open file...\tCtrl+O");
    item(f, ID_ROOT, L"Change &root folder...");
    item(f, 0, NULL);
    item(f, ID_SAVE, L"&Save\tCtrl+S");
    item(f, ID_SAVEAS, L"Save &as...\tCtrl+Shift+S");
    item(f, 0, NULL);
    item(f, ID_IMPORT_TEXT, L"&Import text...");
    item(f, ID_EXPORT_TEXT, L"Export &text...");
    item(f, ID_EXPORT_RAW, L"Export table as .&msg...");
    item(f, ID_EXPORT_PNG, L"Export &preview as PNG...");
    item(f, 0, NULL);
    item(f, ID_REVERT, L"Re&vert file");
    item(f, ID_EXIT, L"E&xit");
    item(e, ID_UNDO, L"&Undo\tCtrl+Z");
    item(e, ID_REDO, L"&Redo\tCtrl+Y");
    item(e, 0, NULL);
    item(e, ID_CUT, L"Cu&t\tCtrl+X");
    item(e, ID_COPY, L"&Copy\tCtrl+C");
    item(e, ID_PASTE, L"&Paste\tCtrl+V");
    item(e, ID_SELALL, L"Select &all\tCtrl+A");
    item(e, 0, NULL);
    item(e, ID_FIND, L"&Find...\tCtrl+F");
    item(e, ID_FINDNEXT, L"Find &next\tF3");
    item(e, ID_FINDPREV, L"Find pre&vious\tShift+F3");
    item(e, 0, NULL);
    item(e, ID_REVERT_MSG, L"Revert &message");
    item(th, ID_THEME_AUTO, L"&Follow Windows");
    item(th, ID_THEME_LIGHT, L"&Light");
    item(th, ID_THEME_DARK, L"&Dark");
    item(st, ID_STAGE_AUTO, L"&From the file");
    for (i = 1; i <= 7; i++)
    {
        swprintf(s, 32, L"Stage &%d", i);
        item(st, ID_STAGE_AUTO + i, s);
    }
    AppendMenuW(v, MF_POPUP, (UINT_PTR)th, L"&Theme");
    AppendMenuW(v, MF_POPUP, (UINT_PTR)st, L"Preview &font");
    item(v, 0, NULL);
    item(v, ID_PREVMSG, L"Previous message\tCtrl+Up");
    item(v, ID_NEXTMSG, L"Next message\tCtrl+Down");
    item(v, ID_PREVPAGE, L"Previous page\tCtrl+PgUp");
    item(v, ID_NEXTPAGE, L"Next page\tCtrl+PgDn");
    item(v, ID_NEXTPROB, L"Next problem\tF8");
    item(v, 0, NULL);
    item(v, ID_TAB_PROBLEMS, L"&Problems");
    item(v, ID_TAB_CODES, L"&Control codes\tF1");
    item(v, ID_TAB_BYTES, L"&Bytes");
    item(v, ID_TAB_OUTPUT, L"&Output");
    item(v, ID_TAB_RESULTS, L"Search &results");
    item(h, ID_TAB_CODES, L"&Control codes\tF1");
    item(h, ID_SHORTCUTS, L"&Keyboard shortcuts");
    item(h, ID_ABOUT, L"&About msg");
    AppendMenuW(bar, MF_POPUP, (UINT_PTR)f, L"&File");
    AppendMenuW(bar, MF_POPUP, (UINT_PTR)e, L"&Edit");
    AppendMenuW(bar, MF_POPUP, (UINT_PTR)v, L"&View");
    AppendMenuW(bar, MF_POPUP, (UINT_PTR)h, L"&Help");
    return bar;
}

static HACCEL make_accel(void)
{
    static ACCEL a[] = {
        {FCONTROL | FVIRTKEY, 'O', ID_OPEN},
        {FCONTROL | FVIRTKEY, 'S', ID_SAVE},
        {FCONTROL | FSHIFT | FVIRTKEY, 'S', ID_SAVEAS},
        {FCONTROL | FVIRTKEY, 'Z', ID_UNDO},
        {FCONTROL | FVIRTKEY, 'Y', ID_REDO},
        {FCONTROL | FVIRTKEY, 'A', ID_SELALL},
        {FCONTROL | FVIRTKEY, 'F', ID_FIND},
        {FVIRTKEY, VK_F3, ID_FINDNEXT},
        {FSHIFT | FVIRTKEY, VK_F3, ID_FINDPREV},
        {FCONTROL | FVIRTKEY, VK_UP, ID_PREVMSG},
        {FCONTROL | FVIRTKEY, VK_DOWN, ID_NEXTMSG},
        {FCONTROL | FVIRTKEY, VK_PRIOR, ID_PREVPAGE},
        {FCONTROL | FVIRTKEY, VK_NEXT, ID_NEXTPAGE},
        {FVIRTKEY, VK_F8, ID_NEXTPROB},
        {FVIRTKEY, VK_F1, ID_TAB_CODES},
    };
    return CreateAcceleratorTableW(a, (int)(sizeof(a) / sizeof(a[0])));
}

/* the images of src, each size pixels square */
static HIMAGELIST scaled_images(HIMAGELIST src, int size)
{
    int n = ImageList_GetImageCount(src);
    HIMAGELIST il = ImageList_Create(size, size, ILC_COLOR32 | ILC_MASK, n, 0);
    int i;
    for (i = 0; il && i < n; i++)
    {
        HICON icon = ImageList_GetIcon(src, i, ILD_TRANSPARENT);
        HICON big = (HICON)CopyImage(icon, IMAGE_ICON, size, size, 0);
        ImageList_AddIcon(il, big ? big : icon);
        if (big)
        {
            DestroyIcon(big);
        }
        DestroyIcon(icon);
    }
    return il;
}

static void make_toolbar(HWND h)
{
    static const struct
    {
        int image;
        int id;
        const wchar_t* tip;
    } btn[] = {{STD_FILEOPEN, ID_OPEN, L"Open file (Ctrl+O)"}, {STD_FILESAVE, ID_SAVE, L"Save (Ctrl+S)"}, {-1, 0, NULL},
               {STD_UNDO, ID_UNDO, L"Undo (Ctrl+Z)"}, {STD_REDOW, ID_REDO, L"Redo (Ctrl+Y)"}, {-1, 0, NULL},
               {STD_FIND, ID_FIND, L"Find (Ctrl+F)"}, {STD_HELP, ID_TAB_CODES, L"Control codes (F1)"}};
    TBADDBITMAP std;
    TBBUTTON b[8];
    HIMAGELIST il;
    HIMAGELIST src;
    int i;
    A.tb = CreateWindowExW(0, TOOLBARCLASSNAMEW, NULL, WS_CHILD | WS_VISIBLE | TBSTYLE_FLAT | TBSTYLE_TOOLTIPS | CCS_NODIVIDER,
                           0, 0, 0, 0, h, (HMENU)ID_CTL_TB, A.hinst, NULL);
    SendMessageW(A.tb, TB_BUTTONSTRUCTSIZE, sizeof(TBBUTTON), 0);
    SendMessageW(A.tb, TB_SETEXTENDEDSTYLE, 0, TBSTYLE_EX_MIXEDBUTTONS);
    std.hInst = HINST_COMMCTRL;
    std.nID = IDB_STD_SMALL_COLOR;
    SendMessageW(A.tb, TB_ADDBITMAP, 0, (LPARAM)&std);
    /* the standard images become an image list, scaled to the DPI, that the dark theme can recolour */
    src = (HIMAGELIST)SendMessageW(A.tb, TB_GETIMAGELIST, 0, 0);
    il = src ? scaled_images(src, dp(16)) : NULL;
    if (il)
    {
        SendMessageW(A.tb, TB_SETIMAGELIST, 0, (LPARAM)il);
    }
    memset(b, 0, sizeof(b));
    for (i = 0; i < 8; i++)
    {
        b[i].iBitmap = btn[i].image < 0 ? 6 : btn[i].image;
        b[i].idCommand = btn[i].id;
        b[i].fsState = TBSTATE_ENABLED;
        b[i].fsStyle = btn[i].image < 0 ? BTNS_SEP : BTNS_BUTTON | BTNS_AUTOSIZE;
        b[i].iString = (INT_PTR)btn[i].tip;
    }
    SendMessageW(A.tb, TB_SETMAXTEXTROWS, 0, 0);
    SendMessageW(A.tb, TB_ADDBUTTONSW, 8, (LPARAM)b);
}

/* ------------------------------------------------------------------------------- window */

static LRESULT CALLBACK main_proc(HWND h, UINT m, WPARAM wp, LPARAM lp)
{
    LRESULT res = 0;
    if (dark_main_message(h, m, wp, lp, &res))
    {
        return res;
    }
    switch (m)
    {
    case WM_CREATE:
        A.hwnd = h;
        SetMenu(h, make_menu());
        make_toolbar(h);
        A.status = CreateWindowExW(0, STATUSCLASSNAMEW, NULL, WS_CHILD | WS_VISIBLE | SBARS_SIZEGRIP, 0, 0, 0, 0, h,
                                   (HMENU)ID_CTL_STATUS, A.hinst, NULL);
        view_create(h);
        view_fonts();
        return 0;
    case WM_SIZE:
        ui_layout();
        return 0;
    case WM_GETMINMAXINFO:
        ((MINMAXINFO*)lp)->ptMinTrackSize.x = dp(900);
        ((MINMAXINFO*)lp)->ptMinTrackSize.y = dp(560);
        return 0;
    case WM_SETCURSOR:
        if ((HWND)wp == h && LOWORD(lp) == HTCLIENT)
        {
            POINT p;
            int s;
            GetCursorPos(&p);
            ScreenToClient(h, &p);
            s = split_at(p.x, p.y);
            if (s)
            {
                SetCursor(LoadCursorW(NULL, s <= 2 ? MAKEINTRESOURCEW(32644) : MAKEINTRESOURCEW(32645)));
                return TRUE;
            }
        }
        break;
    case WM_LBUTTONDOWN:
        g_drag = split_at(GET_X_LPARAM(lp), GET_Y_LPARAM(lp));
        if (g_drag)
        {
            SetCapture(h);
        }
        return 0;
    case WM_MOUSEMOVE:
        if (g_drag)
        {
            drag_to(GET_X_LPARAM(lp), GET_Y_LPARAM(lp));
        }
        return 0;
    case WM_LBUTTONUP:
        if (g_drag)
        {
            g_drag = 0;
            ReleaseCapture();
        }
        return 0;
    case WM_COMMAND:
        if ((HWND)lp == A.edit && HIWORD(wp) == EN_CHANGE)
        {
            view_edit_changed();
        }
        else if ((HWND)lp == A.table && HIWORD(wp) == CBN_SELCHANGE)
        {
            view_select((int)SendMessageW(A.table, CB_GETCURSEL, 0, 0), 0);
        }
        else if ((HWND)lp == A.stage && HIWORD(wp) == CBN_SELCHANGE)
        {
            ui_command(ID_STAGE_AUTO + (int)SendMessageW(A.stage, CB_GETCURSEL, 0, 0));
        }
        else if ((HWND)lp == A.item && HIWORD(wp) == CBN_SELCHANGE)
        {
            A.item_no = (int)SendMessageW(A.item, CB_GETCURSEL, 0, 0);
            view_preview_update();
        }
        else if (LOWORD(wp) == ID_CTL_PREVPAGE && HIWORD(wp) == BN_CLICKED)
        {
            view_set_page(A.page - 1);
        }
        else if (LOWORD(wp) == ID_CTL_NEXTPAGE && HIWORD(wp) == BN_CLICKED)
        {
            view_set_page(A.page + 1);
        }
        else if (LOWORD(wp) > ID_NONE && LOWORD(wp) < ID_CMD_LAST)
        {
            ui_command(LOWORD(wp));
        }
        return 0;
    case WM_NOTIFY:
    {
        NMHDR* n = (NMHDR*)lp;
        if (n->hwndFrom == A.tb && n->code == NM_CUSTOMDRAW)
        {
            return dark_toolbar_draw((NMTBCUSTOMDRAW*)lp);
        }
        if (view_notify(n, &res))
        {
            return res;
        }
        break;
    }
    case WM_CTLCOLORSTATIC:
    case WM_CTLCOLOREDIT:
    case WM_CTLCOLORLISTBOX:
    case WM_CTLCOLORBTN:
        if (A.dark)
        {
            /* a read-only edit control asks with WM_CTLCOLORSTATIC */
            int field = m == WM_CTLCOLOREDIT || m == WM_CTLCOLORLISTBOX || (HWND)lp == A.output || (HWND)lp == A.bytes;
            SetTextColor((HDC)wp, RGB(0xD4, 0xD4, 0xD4));
            SetBkColor((HDC)wp, field ? RGB(0x1E, 0x1E, 0x1E) : RGB(0x25, 0x25, 0x26));
            return (LRESULT)(field ? A.br_back : A.br_panel);
        }
        if ((HWND)lp == A.output || (HWND)lp == A.bytes)
        {
            SetBkColor((HDC)wp, GetSysColor(COLOR_WINDOW));
            return (LRESULT)GetSysColorBrush(COLOR_WINDOW);
        }
        break;
    case WM_SETTINGCHANGE:
        if (A.S.theme == 0 && A.status)
        {
            ui_apply_theme();
        }
        break;
    case WM_DPICHANGED:
    {
        const RECT* r = (const RECT*)lp;
        A.dpi = HIWORD(wp);
        view_fonts();
        SetWindowPos(h, NULL, r->left, r->top, r->right - r->left, r->bottom - r->top, SWP_NOZORDER | SWP_NOACTIVATE);
        return 0;
    }
    case WM_APP_TEST:
        return test_dispatch(lp);
    case WM_QUERYENDSESSION:
        /* a logoff or shutdown is held back while there are changes to ask about */
        if (!A.force_close && doc_dirty())
        {
            dlg_unsaved(close_now);
            return FALSE;
        }
        return TRUE;
    case WM_CLOSE:
        if (!A.force_close && doc_dirty())
        {
            dlg_unsaved(close_now);
            return 0;
        }
        if (!A.test_mode)
        {
            WINDOWPLACEMENT wpl;
            wpl.length = sizeof(wpl);
            if (GetWindowPlacement(h, &wpl))
            {
                A.S.maximized = wpl.showCmd == SW_SHOWMAXIMIZED;
                A.S.win_x = wpl.rcNormalPosition.left;
                A.S.win_y = wpl.rcNormalPosition.top;
                A.S.win_w = MulDiv(wpl.rcNormalPosition.right - wpl.rcNormalPosition.left, 96, A.dpi);
                A.S.win_h = MulDiv(wpl.rcNormalPosition.bottom - wpl.rcNormalPosition.top, 96, A.dpi);
            }
        }
        settings_save();
        DestroyWindow(h);
        return 0;
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(h, m, wp, lp);
}

int gui_main(int argc, char** argv)
{
    int a;
    const char* script = NULL;
    const char* ini = NULL;
    const char* file = NULL;
    char err[MSG_ERR];
    int sw = 0;
    int sh = 0;
    int dpi_percent = 0;
    int x;
    int y;
    int w;
    int h;
    DWORD exstyle = 0;
    WNDCLASSEXW wc;
    INITCOMMONCONTROLSEX icc;
    MSG msg;
    memset(&A, 0, sizeof(A));
    A.hinst = GetModuleHandleW(NULL);
    {
        wchar_t exe[MAXP];
        char* slash;
        exe[0] = 0;
        GetModuleFileNameW(NULL, exe, MAXP);
        wu8(exe, A.exe_dir, MAXP);
        slash = strrchr(A.exe_dir, '\\');
        if (slash)
        {
            *slash = 0;
        }
    }
    settings_defaults();
    for (a = 1; a < argc; a++)
    {
        if (!strcmp(argv[a], "--gui-test") && a + 1 < argc)
        {
            script = argv[++a];
            A.test_mode = 1;
        }
        else if (!strcmp(argv[a], "--gui-log") && a + 1 < argc)
        {
            snprintf(A.test_log_path, MAXP, "%s", argv[++a]);
        }
        else if (!strcmp(argv[a], "--ini") && a + 1 < argc)
        {
            ini = argv[++a];
        }
        else if (!strcmp(argv[a], "--size") && a + 1 < argc)
        {
            if (sscanf(argv[++a], "%dx%d", &sw, &sh) != 2)
            {
                sw = sh = 0;
            }
        }
        else if (!strcmp(argv[a], "--dpi") && a + 1 < argc)
        {
            dpi_percent = atoi(argv[++a]);
        }
        else if (argv[a][0] != '-')
        {
            file = argv[a];
        }
    }
    if (ini)
    {
        GetFullPathNameA(ini, MAXP, A.ini_path, NULL);
    }
    else if (!A.test_mode)
    {
        char ad[MAXP];
        snprintf(A.ini_path, MAXP, "%s\\msg.ini", A.exe_dir);
        if (GetFileAttributesA(A.ini_path) == INVALID_FILE_ATTRIBUTES)
        {
            A.ini_path[0] = 0;
            if (GetEnvironmentVariableA("APPDATA", ad, sizeof(ad)))
            {
                snprintf(A.ini_path, MAXP, "%s\\msg\\msg.ini", ad);
            }
        }
    }
    settings_load();
    A.offscreen = A.test_mode;
    CoInitializeEx(NULL, COINIT_APARTMENTTHREADED);
    icc.dwSize = sizeof(icc);
    icc.dwICC = ICC_BAR_CLASSES | ICC_TAB_CLASSES | ICC_LISTVIEW_CLASSES | ICC_TREEVIEW_CLASSES | ICC_STANDARD_CLASSES;
    InitCommonControlsEx(&icc);
    A.br_panel = CreateSolidBrush(RGB(0x25, 0x25, 0x26));
    A.br_back = CreateSolidBrush(RGB(0x1E, 0x1E, 0x1E));
    A.dpi = dpi_percent ? dpi_percent * 96 / 100 : (int)GetDpiForSystem();
    memset(&wc, 0, sizeof(wc));
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = main_proc;
    wc.hInstance = A.hinst;
    wc.hCursor = LoadCursorW(NULL, MAKEINTRESOURCEW(32512));
    wc.hIcon = LoadIconW(NULL, MAKEINTRESOURCEW(32512));
    wc.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);
    wc.lpszClassName = kMainClass;
    RegisterClassExW(&wc);
    x = A.S.win_x;
    y = A.S.win_y;
    w = dp(sw ? sw : A.S.win_w);
    h = dp(sh ? sh : A.S.win_h);
    if (x != CW_USEDEFAULT && y != CW_USEDEFAULT)
    {
        RECT want;
        SetRect(&want, x, y, x + w, y + h);
        if (!MonitorFromRect(&want, MONITOR_DEFAULTTONULL))
        {
            x = y = CW_USEDEFAULT;
        }
    }
    /* the automation mode never takes the focus or covers anything: the window is off the screen */
    if (A.offscreen)
    {
        x = y = -32000;
        exstyle = WS_EX_NOACTIVATE;
    }
    if (!CreateWindowExW(exstyle, kMainClass, L"msg", WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN, x, y, w, h, NULL, NULL,
                         A.hinst, NULL))
    {
        return 1;
    }
    if (!A.test_mode && !dpi_percent)
    {
        A.dpi = (int)GetDpiForWindow(A.hwnd);
        view_fonts();
    }
    A.accel = make_accel();
    ui_apply_theme();
    ui_layout();
    ShowWindow(A.hwnd, A.offscreen ? SW_SHOWNOACTIVATE : A.S.maximized ? SW_SHOWMAXIMIZED : SW_SHOW);
    UpdateWindow(A.hwnd);
    if (root_valid(A.S.root, err))
    {
        char root[MAXP];
        snprintf(root, MAXP, "%s", A.S.root);
        ui_set_root(root);
        if (file)
        {
            doc_open(file, "");
        }
    }
    else
    {
        view_doc_loaded();
        dlg_root();
    }
    ui_refresh();
    if (script && !test_start_driver(script))
    {
        DestroyWindow(A.hwnd);
        A.cmd_result = 2;
    }
    while (GetMessageW(&msg, NULL, 0, 0) > 0)
    {
        /* a multiline edit answers Escape with WM_CLOSE to its parent, which would close the editor */
        if (msg.message == WM_KEYDOWN && msg.wParam == VK_ESCAPE
            && (msg.hwnd == A.edit || msg.hwnd == A.bytes || msg.hwnd == A.output))
        {
            continue;
        }
        if (A.dlg && IsDialogMessageW(A.dlg, &msg))
        {
            continue;
        }
        if (A.accel && TranslateAcceleratorW(A.hwnd, A.accel, &msg))
        {
            continue;
        }
        if (IsDialogMessageW(A.hwnd, &msg))
        {
            continue;
        }
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    doc_close();
    if (A.exe_loaded)
    {
        msg_file_free(&A.exe);
    }
    CoUninitialize();
    return A.cmd_result;
}
