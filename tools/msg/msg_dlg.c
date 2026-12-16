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
    The dialogs: root folder, unsaved changes, import confirmation, find, plain text and new memo (msg_memo.h). Each is a modeless window over the
    disabled main window (find leaves it enabled), one at a time. In test mode they are placed off the
    screen with the main window and never activated.
*/

#include "msg_gui.h"
#include "msg_memo.h"

enum
{
    DLG_ROOT,
    DLG_UNSAVED,
    DLG_FIND,
    DLG_TEXT,
    DLG_CONFIRM,
    DLG_MEMO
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
#define DID_SLOT    20
#define DID_PICTURE 21
#define DID_IMAGE   22
#define DID_CHOOSE  23
#define DID_HEIGHT  24
#define DID_TITLE   25
#define DID_PAGE    26

#define MEMO_W_DLG  1040    /* client size of the memo window */
#define MEMO_H_DLG  564
#define MEMO_VIEW_X 386     /* the preview: the game screen, twice its size */
#define MEMO_VIEW_Y 14
#define PICK_NONE   0       /* rows of the picture list; the documents follow */
#define PICK_IMAGE  1
#define PICK_FIRST  2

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

/* ------------------------------------------------------------------ the new memo window */

/*
    The window keeps what was typed while the editor runs, so that closing it loses nothing.
*/
static struct
{
    MemoSet disc;               /* FILES.TIM of the root */
    MsgFont font;
    MsgBuf pic;                 /* picture TIM of the choice */
    Memo memo;
    int lang;
    int stage;
    int h;                      /* text height */
    int page;
    int ready;                  /* controls are filled */
    int slot, pick, height;     /* rows of the lists */
    int drafted;                /* slot, pick and height hold a choice */
    wchar_t image[MAXP];
    wchar_t title[512];
    wchar_t body[16384];
    char fault[MSG_ERR];        /* why there is no preview */
    unsigned char rgb[MSG_SCREEN_W * MSG_SCREEN_H * 3];
} g_memo;

static const int kHeights[4] = {80, 112, 128, 144};

static void memo_keep(void)
{
    GetDlgItemTextW(A.dlg, DID_IMAGE, g_memo.image, MAXP);
    GetDlgItemTextW(A.dlg, DID_TITLE, g_memo.title, 512);
    GetDlgItemTextW(A.dlg, DID_EDIT, g_memo.body, 16384);
    g_memo.slot = (int)SendDlgItemMessageW(A.dlg, DID_SLOT, CB_GETCURSEL, 0, 0);
    g_memo.pick = (int)SendDlgItemMessageW(A.dlg, DID_PICTURE, CB_GETCURSEL, 0, 0);
    g_memo.height = (int)SendDlgItemMessageW(A.dlg, DID_HEIGHT, CB_GETCURSEL, 0, 0);
    g_memo.drafted = 1;
}

static void memo_choice(MemoCover* c, char* image)
{
    wu8(g_memo.image, image, MAXP);
    unquote(image);
    c->doc = g_memo.pick >= PICK_FIRST ? g_memo.pick - PICK_FIRST : -1;
    c->image = g_memo.pick == PICK_IMAGE ? image : NULL;
    c->back_h = kHeights[g_memo.height >= 0 && g_memo.height < 4 ? g_memo.height : 1];
}

static void memo_redraw(void)
{
    RECT r;
    SetRect(&r, dp(MEMO_VIEW_X), dp(MEMO_VIEW_Y), dp(MEMO_VIEW_X + 2 * MSG_SCREEN_W),
            dp(MEMO_VIEW_Y + 2 * MSG_SCREEN_H));
    InvalidateRect(A.dlg, &r, FALSE);
}

/* draws the pages again from the controls; picture: the picture choice changed too */
static void memo_update(int picture)
{
    static char title[1536];
    static char body[49152];
    char image[MAXP];
    char note_text[500];
    wchar_t w[500];
    MemoCover c;
    const unsigned short* clut = g_memo.lang == MSG_LANG_ITALIAN ? g_memo.font.pal_clut[0] : g_memo.font.clut[0];
    if (!g_memo.ready)
    {
        return;
    }
    memo_keep();
    memo_choice(&c, image);
    if (c.doc >= 0 && c.doc < g_memo.disc.ndoc)
    {
        /* a picture of the disc brings its height; the list shows it */
        int i;
        for (i = 0; i < 4; i++)
        {
            if (kHeights[i] == 256 - g_memo.disc.doc[c.doc].h)
            {
                SendDlgItemMessageW(A.dlg, DID_HEIGHT, CB_SETCURSEL, (WPARAM)i, 0);
            }
        }
    }
    EnableWindow(GetDlgItem(A.dlg, DID_HEIGHT), c.doc < 0);
    EnableWindow(GetDlgItem(A.dlg, DID_IMAGE), g_memo.pick == PICK_IMAGE);
    EnableWindow(GetDlgItem(A.dlg, DID_CHOOSE), g_memo.pick == PICK_IMAGE);
    if (picture)
    {
        g_memo.pic.n = 0;
        g_memo.fault[0] = 0;
        if (g_memo.pick == PICK_IMAGE && !image[0])
        {
            c.image = NULL;
        }
        if (!memo_cover(&g_memo.disc, &c, &g_memo.pic, &g_memo.h, g_memo.fault))
        {
            g_memo.pic.n = 0;
            g_memo.h = 256 - c.back_h;
        }
    }
    wu8(g_memo.title, title, sizeof(title));
    wu8(g_memo.body, body, sizeof(body));
    memo_free(&g_memo.memo);
    note_text[0] = 0;
    memset(g_memo.rgb, 0, sizeof(g_memo.rgb));
    if (!memo_render(&g_memo.font, g_memo.lang, title, body, g_memo.h, &g_memo.memo, note_text))
    {
        memo_free(&g_memo.memo);
    }
    else
    {
        g_memo.page = g_memo.page >= g_memo.memo.npage ? g_memo.memo.npage - 1 : g_memo.page;
        memo_preview(&g_memo.memo, &g_memo.pic, clut, g_memo.page, g_memo.rgb);
        snprintf(note_text, sizeof(note_text), "%s",
                 g_memo.memo.warn[0]  ? g_memo.memo.warn
                 : !title[0]          ? "Saving needs a title as well."
                 : !body[0]           ? "Saving needs some text as well. A line holding only {page} starts a new page."
                                      : "");
    }
    u8w(g_memo.fault[0] ? g_memo.fault : note_text, w, 500);
    SetDlgItemTextW(A.dlg, DID_NOTE, w);
    if (!g_memo.memo.npage)
    {
        w[0] = 0;
    }
    else if (g_memo.page)
    {
        swprintf(w, 500, L"Page %d of %d", g_memo.page, g_memo.memo.npage - 1);
    }
    else
    {
        swprintf(w, 500, L"Title page");
    }
    SetDlgItemTextW(A.dlg, DID_PAGE, w);
    memo_redraw();
}

/* asks for the output folder; test mode takes the picked path */
static int memo_folder(char* out)
{
    BROWSEINFOW bi;
    PIDLIST_ABSOLUTE id;
    wchar_t path[MAX_PATH];
    if (A.test_mode)
    {
        return dlg_pick(1, L"", "", out);
    }
    memset(&bi, 0, sizeof(bi));
    bi.hwndOwner = A.dlg;
    bi.lpszTitle = L"Choose the folder for the new FILES.TIM (not inside a game disc folder)";
    bi.ulFlags = BIF_RETURNONLYFSDIRS | BIF_NEWDIALOGSTYLE;
    id = SHBrowseForFolderW(&bi);
    if (!id)
    {
        return 0;
    }
    path[0] = 0;
    SHGetPathFromIDListW(id, path);
    CoTaskMemFree(id);
    wu8(path, out, MAXP);
    return path[0] != 0;
}

static void memo_save(void)
{
    static char title[1536];
    static char body[49152];
    char image[MAXP];
    char folder[MAXP];
    char report[MSG_PATH + 600];
    char err[MSG_ERR];
    MemoCover c;
    memo_keep();
    memo_choice(&c, image);
    wu8(g_memo.title, title, sizeof(title));
    wu8(g_memo.body, body, sizeof(body));
    if (g_memo.pick == PICK_IMAGE && !image[0])
    {
        note("Choose an image file, or another picture.");
        return;
    }
    if (!memo_folder(folder))
    {
        return;
    }
    if (!memo_export(A.S.root, folder, g_memo.stage, g_memo.lang, g_memo.slot, &c, title, body, report,
                     (int)sizeof(report), err))
    {
        note(err);
        return;
    }
    out_printf("%s", report);
    note(report);
}

/* shows the page the keyboard is on: the title page, or the page of the caret in the text */
static void memo_follow(int id)
{
    static wchar_t text[16384];
    DWORD at = 0;
    DWORD end = 0;
    DWORD i;
    int page = 0;
    if (id == DID_EDIT)
    {
        SendDlgItemMessageW(A.dlg, id, EM_GETSEL, (WPARAM)&at, (LPARAM)&end);
        GetDlgItemTextW(A.dlg, id, text, 16384);
        page = 1;
        for (i = 0; i + 6 <= end && text[i]; i++)
        {
            if ((!i || text[i - 1] == L'\n') && !wcsncmp(text + i, L"{page}", 6)
                && (!text[i + 6] || text[i + 6] == L'\r' || text[i + 6] == L'\n'))
            {
                page++;
            }
        }
    }
    g_memo.page = page;
}

static void memo_command(int id, int code)
{
    char path[MAXP];
    wchar_t w[MAXP];
    if (id == DID_CANCEL && code == BN_CLICKED)
    {
        memo_keep();
        dlg_close();
        ui_refresh();
    }
    else if (id == DID_OK && code == BN_CLICKED)
    {
        memo_save();
    }
    else if ((id == DID_PREV || id == DID_NEXT) && code == BN_CLICKED)
    {
        int page = g_memo.page + (id == DID_NEXT ? 1 : -1);
        if (page >= 0 && page < g_memo.memo.npage)
        {
            g_memo.page = page;
            memo_update(0);
        }
    }
    else if (id == DID_CHOOSE && code == BN_CLICKED)
    {
        if (dlg_pick(0, L"Pictures\0*.png;*.bmp;*.jpg;*.jpeg;*.gif\0All files\0*.*\0", "", path))
        {
            u8w(path, w, MAXP);
            SetDlgItemTextW(A.dlg, DID_IMAGE, w);
            memo_update(1);
        }
    }
    else if ((id == DID_PICTURE || id == DID_HEIGHT) && code == CBN_SELCHANGE)
    {
        memo_update(1);
    }
    else if (id == DID_IMAGE && code == EN_KILLFOCUS)
    {
        memo_update(1);
    }
    else if ((id == DID_TITLE || id == DID_EDIT) && (code == EN_CHANGE || code == EN_SETFOCUS) && g_memo.ready)
    {
        memo_follow(id);
        memo_update(0);
    }
}

static void memo_paint(HWND h)
{
    BITMAPINFO bi;
    static unsigned char bgr[MSG_SCREEN_H * MSG_SCREEN_W * 3];
    PAINTSTRUCT ps;
    HDC dc = BeginPaint(h, &ps);
    int i;
    for (i = 0; i < MSG_SCREEN_W * MSG_SCREEN_H; i++)
    {
        bgr[3 * i] = g_memo.rgb[3 * i + 2];
        bgr[3 * i + 1] = g_memo.rgb[3 * i + 1];
        bgr[3 * i + 2] = g_memo.rgb[3 * i];
    }
    memset(&bi, 0, sizeof(bi));
    bi.bmiHeader.biSize = sizeof(bi.bmiHeader);
    bi.bmiHeader.biWidth = MSG_SCREEN_W;
    bi.bmiHeader.biHeight = -MSG_SCREEN_H;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 24;
    SetStretchBltMode(dc, COLORONCOLOR);
    StretchDIBits(dc, dp(MEMO_VIEW_X), dp(MEMO_VIEW_Y), dp(2 * MSG_SCREEN_W), dp(2 * MSG_SCREEN_H), 0, 0,
                  MSG_SCREEN_W, MSG_SCREEN_H, bgr, &bi, DIB_RGB_COLORS, SRCCOPY);
    EndPaint(h, &ps);
}

static LRESULT CALLBACK dlg_proc(HWND h, UINT m, WPARAM wp, LPARAM lp)
{
    if (m == WM_PAINT && g_kind == DLG_MEMO)
    {
        memo_paint(h);
        return 0;
    }
    if (m == WM_COMMAND)
    {
        int id = LOWORD(wp);
        if (g_kind == DLG_MEMO)
        {
            if (h == A.dlg)
            {
                memo_command(id, HIWORD(wp));
            }
            return 0;
        }
        if (HIWORD(wp) == BN_CLICKED && id >= DID_OK && id <= DID_BROWSE && h == A.dlg)
        {
            press(id);
        }
        return 0;
    }
    if (m == WM_CLOSE)
    {
        if (g_kind == DLG_MEMO)
        {
            memo_command(DID_CANCEL, BN_CLICKED);
            return 0;
        }
        press(DID_CANCEL);
        return 0;
    }
    if (m == WM_ERASEBKGND)
    {
        RECT r;
        GetClientRect(h, &r);
        FillRect((HDC)wp, &r, A.br_panel);
        return 1;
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
    e = control(L"Edit", w, WS_TABSTOP | ES_AUTOHSCROLL, 14, 58, 508, 24, DID_EDIT);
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
    e = control(L"Edit", w, WS_TABSTOP | ES_AUTOHSCROLL, 58, 14, 368, 24, DID_EDIT);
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

/* "Replace file 2: Operation Report" for the list rows, with the item name of the executable when it is loaded */
static void memo_name(int doc, const char* lead, wchar_t* out, int cap)
{
    char s[200];
    const MsgTable* t = NULL;
    int item = 104 + doc;
    if (A.exe_loaded)
    {
        t = msg_file_table(&A.exe, g_memo.lang == MSG_LANG_JAPANESE ? "namelist" : "namelist_u");
    }
    if (t && item < t->nent && doc < MEMO_ORIGINAL)
    {
        const MsgSeg* seg = &t->seg[t->ent[item]];
        MsgBuf b = {0};
        char* end;
        msg_decode(seg->p, seg->body, g_memo.stage, g_memo.lang, 0, &b);
        msg_buf_byte(&b, 0);
        end = strchr((const char*)b.p, '{');
        if (end)
        {
            *end = 0;
        }
        snprintf(s, sizeof(s), "%s %d: %s", lead, doc, (const char*)b.p);
        msg_buf_free(&b);
    }
    else
    {
        snprintf(s, sizeof(s), "%s %d", lead, doc);
    }
    u8w(s, out, cap);
}

void dlg_memo(void)
{
    char path[MAXP];
    char err[MSG_ERR];
    wchar_t w[240];
    HWND slot;
    HWND pick;
    HWND height;
    HWND body;
    int version;
    int i;
    if (!A.S.root[0] || !root_valid(A.S.root, err))
    {
        dlg_text(L"New memo", L"Choose the root folder of a game disc first (File > Change root folder).");
        return;
    }
    version = msg_version_of_root(A.S.root);
    g_memo.lang = version < 0 ? MSG_LANG_ENGLISH
                  : version / 2 == MSG_REGION_JP ? MSG_LANG_JAPANESE
                  : MSG_REGION_FOREIGN(version / 2) ? MSG_LANG_ITALIAN
                                                    : MSG_LANG_ENGLISH;
    g_memo.stage = view_stage();
    g_memo.ready = 0;
    g_memo.page = !g_memo.title[0] && g_memo.body[0];
    memo_close(&g_memo.disc);
    snprintf(path, sizeof(path), "%s\\COMMON\\DATA\\FILES.TIM", A.S.root);
    if (!memo_open(&g_memo.disc, path, err) || !msg_font_load(&g_memo.font, A.S.root, g_memo.stage, err))
    {
        wchar_t we[MSG_ERR];
        u8w(err, we, MSG_ERR);
        dlg_text(L"New memo", we);
        return;
    }
    open_dialog(DLG_MEMO, L"New memo (file)", MEMO_W_DLG, MEMO_H_DLG);
    control(L"Static", L"Save as", 0, 14, 18, 60, 20, 0);
    slot = control(L"ComboBox", L"", WS_TABSTOP | CBS_DROPDOWNLIST | WS_VSCROLL, 80, 14, 292, 320, DID_SLOT);
    for (i = 0; i < g_memo.disc.ndoc && i < MEMO_ORIGINAL; i++)
    {
        memo_name(i, "Replace file", w, 240);
        SendMessageW(slot, CB_ADDSTRING, 0, (LPARAM)w);
    }
    SendMessageW(slot, CB_ADDSTRING, 0, (LPARAM)L"A new file (25)");
    control(L"Static", L"Picture", 0, 14, 52, 60, 20, 0);
    pick = control(L"ComboBox", L"", WS_TABSTOP | CBS_DROPDOWNLIST | WS_VSCROLL, 80, 48, 292, 320, DID_PICTURE);
    SendMessageW(pick, CB_ADDSTRING, 0, (LPARAM)L"No picture");
    SendMessageW(pick, CB_ADDSTRING, 0, (LPARAM)L"From an image file");
    for (i = 0; i < g_memo.disc.ndoc; i++)
    {
        memo_name(i, "As in file", w, 240);
        SendMessageW(pick, CB_ADDSTRING, 0, (LPARAM)w);
    }
    control(L"Static", L"Image", 0, 14, 86, 60, 20, 0);
    control(L"Edit", g_memo.image, WS_TABSTOP | ES_AUTOHSCROLL, 80, 82, 190, 26, DID_IMAGE);
    button(L"C&hoose...", 276, 81, DID_CHOOSE, 0);
    control(L"Static", L"Height", 0, 14, 120, 60, 20, 0);
    height = control(L"ComboBox", L"", WS_TABSTOP | CBS_DROPDOWNLIST, 80, 116, 292, 200, DID_HEIGHT);
    SendMessageW(height, CB_ADDSTRING, 0, (LPARAM)L"Picture 80, text 176 (11 lines)");
    SendMessageW(height, CB_ADDSTRING, 0, (LPARAM)L"Picture 112, text 144 (9 lines)");
    SendMessageW(height, CB_ADDSTRING, 0, (LPARAM)L"Picture 128, text 128 (8 lines)");
    SendMessageW(height, CB_ADDSTRING, 0, (LPARAM)L"Picture 144, text 112 (7 lines)");
    control(L"Static", L"Title", 0, 14, 152, 358, 18, 0);
    control(L"Edit", g_memo.title, WS_TABSTOP | ES_MULTILINE | ES_WANTRETURN | ES_AUTOVSCROLL | ES_AUTOHSCROLL, 14,
            172, 358, 46, DID_TITLE);
    control(L"Static", L"Text ({page} on its own line starts a new page)", 0, 14, 226, 358, 18, 0);
    body = control(L"Edit", g_memo.body,
                   WS_TABSTOP | ES_MULTILINE | ES_WANTRETURN | ES_AUTOVSCROLL | ES_AUTOHSCROLL | WS_VSCROLL, 14, 246,
                   358, 248, DID_EDIT);
    SendMessageW(body, EM_SETLIMITTEXT, 16383, 0);
    control(L"Static", L"", SS_NOPREFIX, 14, 504, 540, 48, DID_NOTE);
    control(L"Static", L"", SS_CENTER, 772, 500, 254, 18, DID_PAGE);
    button(L"< Pa&ge", 560, 524, DID_PREV, 0);
    button(L"Pag&e >", 660, 524, DID_NEXT, 0);
    control(L"Button", L"&Save to folder...", WS_TABSTOP | BS_PUSHBUTTON, 796, 524, 128, 28, DID_OK);
    button(L"Close", 930, 524, DID_CANCEL, 0);
    if (!g_memo.drafted)
    {
        g_memo.slot = g_memo.disc.ndoc < MEMO_ORIGINAL ? g_memo.disc.ndoc : MEMO_ORIGINAL;
        g_memo.pick = PICK_NONE;
        g_memo.height = 1;
    }
    SendMessageW(slot, CB_SETCURSEL, (WPARAM)g_memo.slot, 0);
    SendMessageW(pick, CB_SETCURSEL, (WPARAM)g_memo.pick, 0);
    SendMessageW(height, CB_SETCURSEL, (WPARAM)g_memo.height, 0);
    show(GetDlgItem(A.dlg, DID_TITLE));
    g_memo.ready = 1;
    memo_update(1);
}

int dlg_memo_set(const char* field, const char* value)
{
    wchar_t w[2048];
    int id;
    int combo = 0;
    if (!A.dlg || g_kind != DLG_MEMO)
    {
        return 0;
    }
    if (!strcmp(field, "slot") || !strcmp(field, "picture") || !strcmp(field, "height"))
    {
        combo = 1;
        id = *field == 's' ? DID_SLOT : *field == 'p' ? DID_PICTURE : DID_HEIGHT;
        SendDlgItemMessageW(A.dlg, id, CB_SETCURSEL, (WPARAM)atoi(value), 0);
    }
    else
    {
        id = !strcmp(field, "image") ? DID_IMAGE : !strcmp(field, "title") ? DID_TITLE
             : !strcmp(field, "text") ? DID_EDIT : 0;
        if (!id)
        {
            return 0;
        }
        u8w(value, w, 2048);
        SetDlgItemTextW(A.dlg, id, w);
    }
    if (id == DID_TITLE || id == DID_EDIT)
    {
        /* a multiline edit does not report a change made for it */
        memo_follow(id);
    }
    memo_update(combo || id == DID_IMAGE);
    return 1;
}

int dlg_press(const char* name)
{
    static const char* const names[] = {"ok", "cancel", "discard", "next", "prev", "all", "browse"};
    int i;
    for (i = 0; A.dlg && i < 7; i++)
    {
        if (!strcmp(name, names[i]))
        {
            if (g_kind == DLG_MEMO)
            {
                memo_command(i + 1, BN_CLICKED);
            }
            else
            {
                press(i + 1);
            }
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
