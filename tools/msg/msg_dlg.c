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
 *  tools\msg\msg_dlg.c
 */

/*
    The dialogs: root folder, unsaved changes, import confirmation, find and plain text. Each is a modeless window over the
    disabled main window (find leaves it enabled), one at a time. In test mode they are placed off the
    screen with the main window and never activated.
*/

#include "msg_gui.h"

enum
{
    DLG_ROOT,
    DLG_UNSAVED,
    DLG_FIND,
    DLG_TEXT,
    DLG_CONFIRM
};

#define DID_OK      1
#define DID_CANCEL  2
#define DID_DISCARD 3
#define DID_NEXT    4
#define DID_PREV    5
#define DID_ALL     6
#define DID_BROWSE  7
#define DID_EDIT    10
#define DID_CASE    11
#define DID_NOTE    12

static const wchar_t kDlgClass[] = L"MsgToolDialog";
static int g_kind;
static DlgDone g_done;

void dlg_close(void)
{
    HWND d = A.dlg;
    if (!d)
    {
        return;
    }
    A.dlg = NULL;
    EnableWindow(A.hwnd, TRUE);
    DestroyWindow(d);
}

static void note(const char* text)
{
    wchar_t w[600];
    u8w(text, w, 600);
    SetDlgItemTextW(A.dlg, DID_NOTE, w);
}

static void edit_text(char* out, int cap)
{
    wchar_t w[MAXP];
    w[0] = 0;
    GetDlgItemTextW(A.dlg, DID_EDIT, w, MAXP);
    wu8(w, out, cap);
}

static void browse(void)
{
    BROWSEINFOW bi;
    PIDLIST_ABSOLUTE id;
    wchar_t path[MAX_PATH];
    if (A.test_mode)
    {
        note("The folder browser is not shown in test mode.");
        return;
    }
    memset(&bi, 0, sizeof(bi));
    bi.hwndOwner = A.dlg;
    bi.lpszTitle = L"Choose the root folder of the game disc";
    bi.ulFlags = BIF_RETURNONLYFSDIRS | BIF_NEWDIALOGSTYLE;
    id = SHBrowseForFolderW(&bi);
    if (id)
    {
        if (SHGetPathFromIDListW(id, path))
        {
            SetDlgItemTextW(A.dlg, DID_EDIT, path);
        }
        CoTaskMemFree(id);
    }
}

/* removes the blanks and the quotes around a pasted path */
static void unquote(char* s)
{
    size_t n = strlen(s);
    size_t a = 0;
    while (n && (s[n - 1] == ' ' || s[n - 1] == '\t' || s[n - 1] == '"'))
    {
        n--;
    }
    while (a < n && (s[a] == ' ' || s[a] == '\t' || s[a] == '"'))
    {
        a++;
    }
    memmove(s, s + a, n - a);
    s[n - a] = 0;
}

static void press(int id)
{
    DlgDone done = g_done;
    char text[MAXP];
    char err[MSG_ERR];
    if (g_kind == DLG_ROOT)
    {
        if (id == DID_BROWSE)
        {
            browse();
            return;
        }
        if (id == DID_OK)
        {
            edit_text(text, MAXP);
            unquote(text);
            if (!root_valid(text, err))
            {
                note(err);
                return;
            }
            dlg_close();
            ui_set_root(text);
            ui_refresh();
            return;
        }
        dlg_close();
        if (!A.S.root[0] || !root_valid(A.S.root, err))
        {
            status_msg("No root folder. Choose one with File > Change root folder.");
        }
        return;
    }
    if (g_kind == DLG_UNSAVED)
    {
        if (id == DID_OK)
        {
            dlg_close();
            if (doc_save(NULL) && done)
            {
                done();
            }
        }
        else if (id == DID_DISCARD)
        {
            /* the changes are dropped when done replaces the document, so a later cancel keeps them */
            dlg_close();
            if (done)
            {
                done();
            }
        }
        else
        {
            dlg_close();
        }
        /* a cancelled or failed answer leaves the tree on the file that is still open */
        view_sync_tree();
        ui_refresh();
        return;
    }
    if (g_kind == DLG_CONFIRM)
    {
        dlg_close();
        if (id == DID_OK && done)
        {
            done();
        }
        ui_refresh();
        return;
    }
    if (g_kind == DLG_FIND && (id == DID_NEXT || id == DID_PREV || id == DID_ALL || id == DID_OK))
    {
        edit_text(A.find_text, sizeof(A.find_text));
        A.find_case = IsDlgButtonChecked(A.dlg, DID_CASE) == BST_CHECKED;
        if (id == DID_ALL)
        {
            int n = doc_find_all(A.find_text, A.find_case);
            snprintf(text, sizeof(text), "%d message(s) listed under Search results.", n);
            note(text);
        }
        else
        {
            note(doc_find(id == DID_PREV ? -1 : 1) ? "" : "Not found in this file.");
        }
        return;
    }
    dlg_close();
}

static LRESULT CALLBACK dlg_proc(HWND h, UINT m, WPARAM wp, LPARAM lp)
{
    if (m == WM_COMMAND)
    {
        int id = LOWORD(wp);
        if (HIWORD(wp) == BN_CLICKED && id >= DID_OK && id <= DID_BROWSE && h == A.dlg)
        {
            press(id);
        }
        return 0;
    }
    if (m == WM_CLOSE)
    {
        press(DID_CANCEL);
        return 0;
    }
    if (m == WM_ERASEBKGND)
    {
        RECT r;
        GetClientRect(h, &r);
        FillRect((HDC)wp, &r, A.dark ? A.br_panel : GetSysColorBrush(COLOR_BTNFACE));
        return 1;
    }
    if (m == WM_CTLCOLORSTATIC && !A.dark)
    {
        SetBkMode((HDC)wp, TRANSPARENT);
        return (LRESULT)GetSysColorBrush(COLOR_BTNFACE);
    }
    return DefWindowProcW(h, m, wp, lp);
}

static HWND control(const wchar_t* cls, const wchar_t* text, DWORD style, int x, int y, int w, int h, int id)
{
    HWND c = CreateWindowExW(0, cls, text, WS_CHILD | WS_VISIBLE | style, dp(x), dp(y), dp(w), dp(h), A.dlg,
                             (HMENU)(INT_PTR)id, A.hinst, NULL);
    SendMessageW(c, WM_SETFONT, (WPARAM)A.ui_font, TRUE);
    return c;
}

static void button(const wchar_t* text, int x, int y, int id, int def)
{
    control(L"Button", text, WS_TABSTOP | (def ? BS_DEFPUSHBUTTON : BS_PUSHBUTTON), x, y, 96, 28, id);
}

/* an empty dialog of client size w x h, centred on the main window */
static void open_dialog(int kind, const wchar_t* title, int w, int h)
{
    static int registered;
    RECT r;
    RECT main;
    DWORD style = WS_POPUP | WS_CAPTION | WS_SYSMENU;
    dlg_close();
    if (!registered)
    {
        WNDCLASSW wc;
        memset(&wc, 0, sizeof(wc));
        wc.lpfnWndProc = dlg_proc;
        wc.hInstance = A.hinst;
        wc.lpszClassName = kDlgClass;
        wc.hCursor = LoadCursorW(NULL, MAKEINTRESOURCEW(32512));
        RegisterClassW(&wc);
        registered = 1;
    }
    SetRect(&r, 0, 0, dp(w), dp(h));
    AdjustWindowRectEx(&r, style, FALSE, 0);
    GetWindowRect(A.hwnd, &main);
    A.dlg = CreateWindowExW(A.offscreen ? WS_EX_NOACTIVATE : 0, kDlgClass, title, style,
                            main.left + (main.right - main.left - (r.right - r.left)) / 2,
                            main.top + (main.bottom - main.top - (r.bottom - r.top)) / 3, r.right - r.left,
                            r.bottom - r.top, A.hwnd, NULL, A.hinst, NULL);
    g_kind = kind;
    g_done = NULL;
}

static void show(HWND focus)
{
    dark_dialog(A.dlg);
    if (g_kind != DLG_FIND)
    {
        EnableWindow(A.hwnd, FALSE);
    }
    ShowWindow(A.dlg, A.offscreen ? SW_SHOWNOACTIVATE : SW_SHOW);
    if (!A.test_mode && focus)
    {
        SetFocus(focus);
    }
}

void dlg_root(void)
{
    HWND e;
    wchar_t w[MAXP];
    open_dialog(DLG_ROOT, L"Root folder", 640, 168);
    control(L"Static", L"Game disc folder: holds SLUS_007.48 / .56 (USA), SLPS_015.10 / .11 (Japan) SLES_009.75 / SLES_109.75 (Italy), SLES_009.74 / SLES_109.74 (Germany), SLES_009.73 / SLES_109.73 (France) SLES_009.76 / SLES_109.76 (Spain) or SLES_009.72 / SLES_109.72 (UK).\n"
                       L"It is only read; nothing is ever written inside it.", 0, 14, 12, 612, 38, 0);
    u8w(A.S.root, w, MAXP);
    e = control(L"Edit", w, WS_TABSTOP | WS_BORDER | ES_AUTOHSCROLL, 14, 58, 508, 24, DID_EDIT);
    button(L"&Browse...", 530, 56, DID_BROWSE, 0);
    control(L"Static", L"", SS_NOPREFIX, 14, 92, 612, 30, DID_NOTE);
    button(L"OK", 428, 128, DID_OK, 1);
    button(L"Cancel", 530, 128, DID_CANCEL, 0);
    show(e);
}

void dlg_unsaved(DlgDone done)
{
    char s[MAXP + 100];
    wchar_t w[MAXP + 100];
    open_dialog(DLG_UNSAVED, L"Unsaved changes", 440, 120);
    g_done = done;
    snprintf(s, sizeof(s), "%s has changes that are not saved.", path_name(A.doc.file.path));
    u8w(s, w, MAXP + 100);
    control(L"Static", w, SS_NOPREFIX, 14, 16, 412, 40, 0);
    button(L"&Save", 124, 78, DID_OK, 1);
    button(L"&Discard", 228, 78, DID_DISCARD, 0);
    button(L"Cancel", 332, 78, DID_CANCEL, 0);
    show(NULL);
}

void dlg_confirm(const char* text, DlgDone done)
{
    wchar_t w[MAXP * 2];
    open_dialog(DLG_CONFIRM, L"Import text", 440, 130);
    g_done = done;
    u8w(text, w, MAXP * 2);
    control(L"Static", w, SS_NOPREFIX, 14, 14, 412, 56, 0);
    button(L"&Import", 228, 88, DID_OK, 0);
    button(L"Cancel", 332, 88, DID_CANCEL, 1);
    show(NULL);
}

void dlg_find(void)
{
    HWND e;
    wchar_t w[256];
    open_dialog(DLG_FIND, L"Find", 440, 140);
    control(L"Static", L"Text:", 0, 14, 17, 40, 20, 0);
    u8w(A.find_text, w, 256);
    e = control(L"Edit", w, WS_TABSTOP | WS_BORDER | ES_AUTOHSCROLL, 58, 14, 368, 24, DID_EDIT);
    control(L"Button", L"Match &case", WS_TABSTOP | BS_AUTOCHECKBOX, 58, 46, 140, 20, DID_CASE);
    CheckDlgButton(A.dlg, DID_CASE, A.find_case ? BST_CHECKED : BST_UNCHECKED);
    control(L"Static", L"", SS_NOPREFIX, 14, 72, 412, 20, DID_NOTE);
    button(L"Find &next", 14, 100, DID_NEXT, 1);
    button(L"Find &previous", 118, 100, DID_PREV, 0);
    button(L"All &files", 222, 100, DID_ALL, 0);
    button(L"Close", 330, 100, DID_CANCEL, 0);
    show(e);
}

void dlg_text(const wchar_t* title, const wchar_t* body)
{
    int tab = 160;
    HWND s;
    open_dialog(DLG_TEXT, title, 460, 250);
    s = control(L"Edit", body, ES_MULTILINE | ES_READONLY, 14, 14, 432, 186, 0);
    SendMessageW(s, EM_SETTABSTOPS, 1, (LPARAM)&tab);
    button(L"OK", 350, 210, DID_CANCEL, 1);
    show(NULL);
}

int dlg_press(const char* name)
{
    static const char* const names[] = {"ok", "cancel", "discard", "next", "prev", "all", "browse"};
    int i;
    for (i = 0; A.dlg && i < 7; i++)
    {
        if (!strcmp(name, names[i]))
        {
            press(i + 1);
            return 1;
        }
    }
    return 0;
}

int dlg_set(const char* text)
{
    wchar_t w[MAXP];
    if (!A.dlg || !GetDlgItem(A.dlg, DID_EDIT))
    {
        return 0;
    }
    u8w(text, w, MAXP);
    SetDlgItemTextW(A.dlg, DID_EDIT, w);
    return 1;
}

int dlg_pick(int save, const wchar_t* filter, const char* name, char* out)
{
    OPENFILENAMEW of;
    wchar_t file[MAXP];
    wchar_t dir[MAXP];
    if (A.test_mode)
    {
        snprintf(out, MAXP, "%s", A.pick_path);
        A.pick_path[0] = 0;
        return out[0] != 0;
    }
    u8w(name, file, MAXP);
    u8w(A.S.last_dir, dir, MAXP);
    memset(&of, 0, sizeof(of));
    of.lStructSize = sizeof(of);
    of.hwndOwner = A.hwnd;
    of.lpstrFilter = filter;
    of.lpstrFile = file;
    of.nMaxFile = MAXP;
    of.lpstrInitialDir = dir[0] ? dir : NULL;
    of.Flags = OFN_NOCHANGEDIR | OFN_HIDEREADONLY | (save ? OFN_OVERWRITEPROMPT : OFN_FILEMUSTEXIST);
    if (!(save ? GetSaveFileNameW(&of) : GetOpenFileNameW(&of)))
    {
        return 0;
    }
    wu8(file, out, MAXP);
    return 1;
}
