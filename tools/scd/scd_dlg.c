/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  tools\scd\scd_dlg.c
 */

/*
    The dialogs of the editor. They are built in memory (no resource script): a DLGTEMPLATE is written
    by dlg_begin and dlg_ctrl and run with DialogBoxIndirectParam. This file also holds the folder
    verification, which runs the round trip of every room of a folder on a worker thread.
*/

#include "scd_gui.h"

volatile LONG g_verify_running;
int g_verify_total;
int g_verify_fail;

/* ------------------------------------------------------------------------ dialog builder */

typedef struct
{
    unsigned char* b;
    size_t n;
    size_t cap;
    size_t count_at;
    WORD count;
} DlgB;

static void dput(DlgB* d, const void* p, size_t n)
{
    if (d->n + n > d->cap)
    {
        d->cap = (d->n + n) * 2 + 256;
        d->b = (unsigned char*)realloc(d->b, d->cap);
    }
    memcpy(d->b + d->n, p, n);
    d->n += n;
}

static void dalign(DlgB* d)
{
    static const unsigned char z[4] = {0, 0, 0, 0};
    size_t pad = (4 - (d->n & 3)) & 3;
    if (pad)
    {
        dput(d, z, pad);
    }
}

static void dwstr(DlgB* d, const wchar_t* s)
{
    dput(d, s, (wcslen(s) + 1) * sizeof(wchar_t));
}

static void dlg_begin(DlgB* d, const wchar_t* title, int x, int y, int w, int h)
{
    DLGTEMPLATE t;
    WORD z = 0;
    WORD pt = 9;
    memset(d, 0, sizeof(*d));
    t.style = DS_SETFONT | DS_MODALFRAME | WS_POPUP | WS_CAPTION | WS_SYSMENU | (A.test_mode ? 0 : DS_CENTER);
    /* the automation mode must never take the foreground: its dialogs cannot be activated */
    t.dwExtendedStyle = A.test_mode ? WS_EX_NOACTIVATE : 0;
    t.cdit = 0;
    t.x = (short)x;
    t.y = (short)y;
    t.cx = (short)w;
    t.cy = (short)h;
    d->count_at = offsetof(DLGTEMPLATE, cdit);
    dput(d, &t, sizeof(t));
    dput(d, &z, 2);
    dput(d, &z, 2);
    dwstr(d, title);
    dput(d, &pt, 2);
    dwstr(d, L"Segoe UI");
}

static void dlg_ctrl(DlgB* d, const wchar_t* cls, WORD atom, const wchar_t* text, int id, int x, int y, int w, int h, DWORD style)
{
    DLGITEMTEMPLATE it;
    WORD ffff = 0xFFFF;
    WORD z = 0;
    dalign(d);
    it.style = style | WS_CHILD | WS_VISIBLE;
    it.dwExtendedStyle = 0;
    it.x = (short)x;
    it.y = (short)y;
    it.cx = (short)w;
    it.cy = (short)h;
    it.id = (WORD)id;
    dput(d, &it, sizeof(it));
    if (cls)
    {
        dwstr(d, cls);
    }
    else
    {
        dput(d, &ffff, 2);
        dput(d, &atom, 2);
    }
    dwstr(d, text ? text : L"");
    dput(d, &z, 2);
    d->count++;
}

#define BTN 0x0080
#define EDT 0x0081
#define STC 0x0082
#define LBX 0x0083
#define CMB 0x0085

static DLGTEMPLATE* dlg_finish(DlgB* d)
{
    ((DLGTEMPLATE*)d->b)->cdit = d->count;
    return (DLGTEMPLATE*)d->b;
}

static void center_dlg(HWND h)
{
    RECT o;
    RECT d;
    int x;
    int y;
    GetWindowRect(A.hwnd, &o);
    GetWindowRect(h, &d);
    x = o.left + ((o.right - o.left) - (d.right - d.left)) / 2;
    y = o.top + ((o.bottom - o.top) - (d.bottom - d.top)) / 2;
    SetWindowPos(h, NULL, x, y, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
}

/*
    A dialog runs modal for a user. In the automation mode it is created modeless instead, so that a script
    can take its screenshot and close it with close-dialog; the dialog then counts as cancelled.
*/
static INT_PTR run_dialog(DLGTEMPLATE* t, DLGPROC proc, LPARAM param)
{
    if (A.test_mode)
    {
        HWND h;
        if (g_modeless)
        {
            DestroyWindow(g_modeless);
            g_modeless = NULL;
        }
        h = CreateDialogIndirectParamW(A.hinst, t, A.hwnd, proc, param);
        if (h)
        {
            ShowWindow(h, SW_SHOWNOACTIVATE);
            g_modeless = h;
        }
        return IDCANCEL;
    }
    return DialogBoxIndirectParamW(A.hinst, t, A.hwnd, proc, param);
}

void dlg_close_modeless(void)
{
    if (g_modeless)
    {
        DestroyWindow(g_modeless);
        g_modeless = NULL;
    }
}

/* ----------------------------------------------------------------------------- message box */

/*
    The message box of the dark theme: the buttons, icon, sound, default button and Esc behaviour of
    MessageBoxW for the flags scd uses, in a dialog that can be themed.
*/
typedef struct
{
    const wchar_t* text;
    const wchar_t* caption;
    UINT flags;
} MsgBox;

static int msg_buttons(UINT flags, int* ids)
{
    switch (flags & MB_TYPEMASK)
    {
    case MB_OKCANCEL:
        ids[0] = IDOK;
        ids[1] = IDCANCEL;
        return 2;
    case MB_YESNO:
        ids[0] = IDYES;
        ids[1] = IDNO;
        return 2;
    case MB_YESNOCANCEL:
        ids[0] = IDYES;
        ids[1] = IDNO;
        ids[2] = IDCANCEL;
        return 3;
    default:
        ids[0] = IDOK;
        return 1;
    }
}

static void msg_layout(HWND h, const MsgBox* mb)
{
    int ids[3];
    int n = msg_buttons(mb->flags, ids);
    int def = (int)((mb->flags & MB_DEFMASK) >> 8);
    UINT icon = mb->flags & MB_ICONMASK;
    int m = dp(14);
    int bw = dp(80);
    int bh = dp(26);
    int iw = icon ? GetSystemMetrics(SM_CXICON) : 0;
    HDC dc = GetDC(h);
    HGDIOBJ old = SelectObject(dc, (HFONT)SendMessageW(h, WM_GETFONT, 0, 0));
    RECT t = {0, 0, 0, 0};
    RECT win;
    int tx = m + (icon ? iw + m : 0);
    int cw;
    int body;
    int i;
    t.right = dp(520);
    DrawTextW(dc, mb->text, -1, &t, DT_CALCRECT | DT_WORDBREAK | DT_EXPANDTABS | DT_NOPREFIX | DT_EDITCONTROL);
    SelectObject(dc, old);
    ReleaseDC(h, dc);
    cw = tx + t.right + m;
    if (cw < n * (bw + dp(8)) + m * 2)
    {
        cw = n * (bw + dp(8)) + m * 2;
    }
    body = t.bottom > iw ? t.bottom : iw;
    if (icon)
    {
        LPCWSTR name = icon == MB_ICONERROR ? (LPCWSTR)IDI_ERROR : icon == MB_ICONQUESTION ? (LPCWSTR)IDI_QUESTION :
                       icon == MB_ICONWARNING ? (LPCWSTR)IDI_WARNING : (LPCWSTR)IDI_INFORMATION;
        SendDlgItemMessageW(h, 301, STM_SETICON, (WPARAM)LoadIconW(NULL, name), 0);
        SetWindowPos(GetDlgItem(h, 301), NULL, m, m, iw, iw, SWP_NOZORDER);
    }
    SetWindowPos(GetDlgItem(h, 302), NULL, tx, m, cw - tx - m, t.bottom, SWP_NOZORDER);
    SetDlgItemTextW(h, 302, mb->text);
    for (i = 0; i < n; i++)
    {
        SetWindowPos(GetDlgItem(h, ids[i]), NULL, cw - m - (n - i) * bw - (n - 1 - i) * dp(8), m + body + m, bw, bh, SWP_NOZORDER);
    }
    win.left = 0;
    win.top = 0;
    win.right = cw;
    win.bottom = m + body + m + bh + m;
    AdjustWindowRectEx(&win, (DWORD)GetWindowLongPtrW(h, GWL_STYLE), FALSE, (DWORD)GetWindowLongPtrW(h, GWL_EXSTYLE));
    SetWindowPos(h, NULL, 0, 0, win.right - win.left, win.bottom - win.top, SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
    SendMessageW(h, DM_SETDEFID, (WPARAM)ids[def < n ? def : 0], 0);
    if ((mb->flags & MB_TYPEMASK) == MB_YESNO)
    {
        /* there is no answer Esc or the close button could give */
        EnableMenuItem(GetSystemMenu(h, FALSE), SC_CLOSE, MF_BYCOMMAND | MF_GRAYED);
    }
    if (!A.test_mode)
    {
        SetFocus(GetDlgItem(h, ids[def < n ? def : 0]));
    }
}

static INT_PTR CALLBACK message_proc(HWND h, UINT m, WPARAM wp, LPARAM lp)
{
    switch (m)
    {
    case WM_INITDIALOG:
    {
        const MsgBox* mb = (const MsgBox*)lp;
        SetWindowLongPtrW(h, DWLP_USER, (LONG_PTR)mb->flags);
        SetWindowTextW(h, mb->caption);
        msg_layout(h, mb);
        center_dlg(h);
        dark_dialog(h);
        if (!A.test_mode)
        {
            MessageBeep(mb->flags & MB_ICONMASK);
        }
        return FALSE;
    }
    case WM_COMMAND:
    {
        /* the flags are kept in the window, so that a box opened over this one cannot change them */
        int type = (int)((UINT)GetWindowLongPtrW(h, DWLP_USER) & MB_TYPEMASK);
        int id = LOWORD(wp);
        if (id == IDCANCEL && type == MB_YESNO)
        {
            return TRUE;
        }
        if (id == IDCANCEL && type == MB_OK)
        {
            id = IDOK;
        }
        if (id == IDOK || id == IDCANCEL || id == IDYES || id == IDNO)
        {
            EndDialog(h, id);
            return TRUE;
        }
        break;
    }
    default:
        break;
    }
    return FALSE;
}

/* Runs the message box; in the automation mode it stays open modeless until close-dialog. */
int message_dialog(const wchar_t* text, const wchar_t* caption, UINT flags)
{
    MsgBox mb;
    DlgB d;
    int ids[3];
    int n = msg_buttons(flags, ids);
    int i;
    INT_PTR r;
    mb.text = text;
    mb.caption = caption;
    mb.flags = flags;
    dlg_begin(&d, L"", 0, 0, 200, 80);
    if (flags & MB_ICONMASK)
    {
        dlg_ctrl(&d, NULL, STC, L"", 301, 0, 0, 20, 20, SS_ICON);
    }
    dlg_ctrl(&d, NULL, STC, L"", 302, 0, 0, 10, 10, SS_LEFT | SS_NOPREFIX | SS_EDITCONTROL);
    for (i = 0; i < n; i++)
    {
        const wchar_t* label = ids[i] == IDOK ? L"OK" : ids[i] == IDCANCEL ? L"Cancel" : ids[i] == IDYES ? L"&Yes" : L"&No";
        dlg_ctrl(&d, NULL, BTN, label, ids[i], 0, 0, 10, 10, BS_PUSHBUTTON | WS_TABSTOP);
    }
    r = run_dialog(dlg_finish(&d), message_proc, (LPARAM)&mb);
    free(d.b);
    return (int)r;
}

/* ------------------------------------------------------------------------------ go to line */

static char g_goto_text[64];

static INT_PTR CALLBACK goto_proc(HWND h, UINT m, WPARAM wp, LPARAM lp)
{
    (void)lp;
    switch (m)
    {
    case WM_INITDIALOG:
    {
        center_dlg(h);
        dark_dialog(h);
        wchar_t w[64];
        swprintf(w, 64, L"%d", ed_caret_line(NULL));
        SetDlgItemTextW(h, 101, w);
        SendDlgItemMessageW(h, 101, EM_SETSEL, 0, -1);
        if (!A.test_mode)
        {
            SetFocus(GetDlgItem(h, 101));
        }
        return FALSE;
    }
    case WM_COMMAND:
        if (LOWORD(wp) == IDOK)
        {
            wchar_t w[64];
            GetDlgItemTextW(h, 101, w, 64);
            wu8(w, g_goto_text, sizeof(g_goto_text));
            EndDialog(h, IDOK);
            return TRUE;
        }
        if (LOWORD(wp) == IDCANCEL)
        {
            EndDialog(h, IDCANCEL);
            return TRUE;
        }
        break;
    default:
        break;
    }
    return FALSE;
}

void goto_dialog(void)
{
    DlgB d;
    INT_PTR r;
    dlg_begin(&d, L"Go to Line", 0, 0, 150, 56);
    dlg_ctrl(&d, NULL, STC, L"Line (or line:column):", 100, 8, 8, 134, 10, SS_LEFT);
    dlg_ctrl(&d, NULL, EDT, L"", 101, 8, 20, 134, 12, ES_AUTOHSCROLL | WS_TABSTOP | WS_BORDER);
    dlg_ctrl(&d, NULL, BTN, L"OK", IDOK, 38, 37, 50, 14, BS_DEFPUSHBUTTON | WS_TABSTOP);
    dlg_ctrl(&d, NULL, BTN, L"Cancel", IDCANCEL, 92, 37, 50, 14, BS_PUSHBUTTON | WS_TABSTOP);
    r = run_dialog(dlg_finish(&d), goto_proc, 0);
    free(d.b);
    if (r == IDOK)
    {
        int line = 0;
        int col = 0;
        sscanf(g_goto_text, "%d:%d", &line, &col);
        if (line > 0)
        {
            ed_goto(line, col, 0);
        }
    }
}

/* ---------------------------------------------------------------------------- go to script */

static int g_script_pick = -1;

static INT_PTR CALLBACK script_proc(HWND h, UINT m, WPARAM wp, LPARAM lp)
{
    (void)lp;
    switch (m)
    {
    case WM_INITDIALOG:
    {
        center_dlg(h);
        dark_dialog(h);
        int i;
        for (i = 0; i < A.n_fn; i++)
        {
            wchar_t w[100];
            wchar_t n[64];
            u8w(A.fn[i].name, n, 64);
            swprintf(w, 100, L"%ls    (line %d)", n, A.fn[i].line);
            SendDlgItemMessageW(h, 101, LB_ADDSTRING, 0, (LPARAM)w);
        }
        SendDlgItemMessageW(h, 101, LB_SETCURSEL, (WPARAM)(pn_fn_at_line(ed_caret_line(NULL)) >= 0 ? pn_fn_at_line(ed_caret_line(NULL)) : 0), 0);
        return !A.test_mode;
    }
    case WM_COMMAND:
        if (LOWORD(wp) == IDOK || (LOWORD(wp) == 101 && HIWORD(wp) == LBN_DBLCLK))
        {
            g_script_pick = (int)SendDlgItemMessageW(h, 101, LB_GETCURSEL, 0, 0);
            EndDialog(h, IDOK);
            return TRUE;
        }
        if (LOWORD(wp) == IDCANCEL)
        {
            EndDialog(h, IDCANCEL);
            return TRUE;
        }
        break;
    default:
        break;
    }
    return FALSE;
}

void goto_script_dialog(void)
{
    DlgB d;
    INT_PTR r;
    if (A.n_fn == 0)
    {
        return;
    }
    dlg_begin(&d, L"Go to Script", 0, 0, 190, 150);
    dlg_ctrl(&d, NULL, LBX, L"", 101, 8, 8, 174, 112, LBS_NOTIFY | WS_VSCROLL | WS_TABSTOP | WS_BORDER);
    dlg_ctrl(&d, NULL, BTN, L"OK", IDOK, 78, 128, 50, 14, BS_DEFPUSHBUTTON | WS_TABSTOP);
    dlg_ctrl(&d, NULL, BTN, L"Cancel", IDCANCEL, 132, 128, 50, 14, BS_PUSHBUTTON | WS_TABSTOP);
    g_script_pick = -1;
    r = run_dialog(dlg_finish(&d), script_proc, 0);
    free(d.b);
    if (r == IDOK && g_script_pick >= 0 && g_script_pick < A.n_fn)
    {
        goto_line_col(A.fn[g_script_pick].line, 1, 0);
    }
}

/* ----------------------------------------------------------------------------------- about */

void about_dialog(void)
{
    char t[800 + 2 * MAXP];
    snprintf(t, sizeof(t),
             "scd - room script editor for Resident Evil 2 / BioHazard 2 (USA, Japanese, Italian, German, French and Spanish discs)\n\n"
             "Opens an RDT, a bare SCD or a C file; edits the script as C; saves only the SCD of a room "
             "(every other byte of the RDT is kept, only the pointers that move with the script are fixed).\n\n"
             "The same executable is the command line tool: scd -d, -c, -x, -i, -t, -g, -v.\n"
             "Game headers: %s\n"
             "Script headers (SCD_DEF.H, SCD_OP.H): %s",
             A.S.defdir[0] ? A.S.defdir : A.default_def, A.exe_dir);
    ui_msg(t, "About scd", MB_OK | MB_ICONINFORMATION);
}

void shortcuts_dialog(void)
{
    ui_msg("File\n"
           "  Ctrl+N  New        Ctrl+O  Open        Ctrl+S  Save        Ctrl+Shift+S  Save As\n\n"
           "Edit\n"
           "  Ctrl+Z / Ctrl+Y  Undo / Redo        Ctrl+X / C / V  Cut / Copy / Paste        Ctrl+A  Select all\n"
           "  Ctrl+F  Find        F3 / Shift+F3  Find next / previous        Ctrl+H  Replace\n"
           "  Ctrl+G  Go to line        Ctrl+Shift+G  Go to script        Ctrl+]  Matching bracket\n"
           "  Ctrl+/  Toggle comment        Tab / Shift+Tab  Indent / outdent        Ctrl+D  Duplicate line\n\n"
           "View\n"
           "  Ctrl+1 .. Ctrl+6  Outline, Opcodes, Constants, Problems, Output, Bytes\n"
           "  Ctrl+= / Ctrl+- / Ctrl+0  Zoom in / out / reset        Ctrl+F5  Reload headers\n\n"
           "Script\n"
           "  F5 or F7  Check now        F8 / Shift+F8  Next / previous problem        F6  Build RDT\n"
           "  Ctrl+Shift+N  New event script        Ctrl+J  Insert opcode call\n"
           "  Ctrl+Space  Autocomplete        Ctrl+Shift+Space  Signature help\n\n"
           "Help\n"
           "  F1  Opcode reference for the opcode at the caret",
           "scd - keyboard shortcuts", MB_OK | MB_ICONINFORMATION);
}

/* --------------------------------------------------------------------------------- options */

static Settings g_edit;

static void fill_list(HWND h)
{
    int i;
    SendDlgItemMessageW(h, 102, LB_RESETCONTENT, 0, 0);
    for (i = 0; i < g_edit.n_inc; i++)
    {
        wchar_t w[MAXP];
        u8w(g_edit.inc[i], w, MAXP);
        SendDlgItemMessageW(h, 102, LB_ADDSTRING, 0, (LPARAM)w);
    }
}

/* Moves include directory idx one place up (dir -1) or down (dir 1); returns the new index, or idx when it cannot move. */
int settings_move_include(Settings* s, int idx, int dir)
{
    int to = idx + dir;
    char tmp[MAXP];
    if (idx < 0 || idx >= s->n_inc || to < 0 || to >= s->n_inc)
    {
        return idx;
    }
    memcpy(tmp, s->inc[idx], MAXP);
    memcpy(s->inc[idx], s->inc[to], MAXP);
    memcpy(s->inc[to], tmp, MAXP);
    return to;
}

static void choose_font(HWND h)
{
    LOGFONTW lf;
    CHOOSEFONTW cf;
    wchar_t name[40];
    BOOL ok;
    UINT pts = GetDlgItemInt(h, 108, &ok, FALSE);
    memset(&lf, 0, sizeof(lf));
    GetDlgItemTextW(h, 107, name, 40);
    wcsncpy(lf.lfFaceName, name, LF_FACESIZE - 1);
    lf.lfHeight = -MulDiv(ok && pts >= 6 && pts <= 48 ? (int)pts : 10, 96, 72);
    lf.lfCharSet = DEFAULT_CHARSET;
    memset(&cf, 0, sizeof(cf));
    cf.lStructSize = sizeof(cf);
    cf.hwndOwner = h;
    cf.lpLogFont = &lf;
    cf.Flags = CF_SCREENFONTS | CF_FIXEDPITCHONLY | CF_INITTOLOGFONTSTRUCT | CF_NOSCRIPTSEL | CF_FORCEFONTEXIST;
    if (ChooseFontW(&cf))
    {
        lf.lfFaceName[39] = 0;
        SetDlgItemTextW(h, 107, lf.lfFaceName);
        SetDlgItemInt(h, 108, (UINT)(cf.iPointSize / 10), FALSE);
    }
}

static int browse_folder(HWND owner, char* out, size_t cap)
{
    BROWSEINFOW bi;
    wchar_t name[MAXP];
    PIDLIST_ABSOLUTE pidl;
    int ok = 0;
    if (A.test_mode)
    {
        return 0;
    }
    memset(&bi, 0, sizeof(bi));
    bi.hwndOwner = owner;
    bi.pszDisplayName = name;
    bi.lpszTitle = L"Choose a folder";
    bi.ulFlags = BIF_RETURNONLYFSDIRS | BIF_NEWDIALOGSTYLE;
    pidl = SHBrowseForFolderW(&bi);
    if (pidl)
    {
        wchar_t path[MAXP];
        if (SHGetPathFromIDListW(pidl, path))
        {
            wu8(path, out, (int)cap);
            ok = 1;
        }
        CoTaskMemFree(pidl);
    }
    return ok;
}

static INT_PTR CALLBACK options_proc(HWND h, UINT m, WPARAM wp, LPARAM lp)
{
    (void)lp;
    switch (m)
    {
    case WM_INITDIALOG:
    {
        center_dlg(h);
        dark_dialog(h);
        wchar_t w[MAXP];
        u8w(g_edit.defdir, w, MAXP);
        SetDlgItemTextW(h, 101, w);
        fill_list(h);
        SendDlgItemMessageW(h, 105, CB_ADDSTRING, 0, (LPARAM)L"Auto");
        SendDlgItemMessageW(h, 105, CB_ADDSTRING, 0, (LPARAM)L"Leon");
        SendDlgItemMessageW(h, 105, CB_ADDSTRING, 0, (LPARAM)L"Claire");
        SendDlgItemMessageW(h, 105, CB_SETCURSEL, (WPARAM)g_edit.disc, 0);
        SendDlgItemMessageW(h, 128, CB_ADDSTRING, 0, (LPARAM)L"Auto");
        SendDlgItemMessageW(h, 128, CB_ADDSTRING, 0, (LPARAM)L"USA");
        SendDlgItemMessageW(h, 128, CB_ADDSTRING, 0, (LPARAM)L"Japan");
        SendDlgItemMessageW(h, 128, CB_ADDSTRING, 0, (LPARAM)L"Italy");
        SendDlgItemMessageW(h, 128, CB_ADDSTRING, 0, (LPARAM)L"Germany");
        SendDlgItemMessageW(h, 128, CB_ADDSTRING, 0, (LPARAM)L"France");
        SendDlgItemMessageW(h, 128, CB_ADDSTRING, 0, (LPARAM)L"Spain");
        SendDlgItemMessageW(h, 128, CB_ADDSTRING, 0, (LPARAM)L"UK");
        SendDlgItemMessageW(h, 128, CB_SETCURSEL, (WPARAM)g_edit.region, 0);
        SendDlgItemMessageW(h, 106, CB_ADDSTRING, 0, (LPARAM)L"Auto");
        SendDlgItemMessageW(h, 106, CB_ADDSTRING, 0, (LPARAM)L"Light");
        SendDlgItemMessageW(h, 106, CB_ADDSTRING, 0, (LPARAM)L"Dark");
        SendDlgItemMessageW(h, 106, CB_SETCURSEL, (WPARAM)g_edit.theme, 0);
        SetDlgItemTextW(h, 107, g_edit.font);
        SetDlgItemInt(h, 108, (UINT)g_edit.font_size, FALSE);
        SetDlgItemInt(h, 109, (UINT)g_edit.debounce, FALSE);
        CheckDlgButton(h, 110, g_edit.livecheck ? BST_CHECKED : BST_UNCHECKED);
        CheckDlgButton(h, 111, g_edit.backup ? BST_CHECKED : BST_UNCHECKED);
        CheckDlgButton(h, 112, g_edit.sidecar ? BST_CHECKED : BST_UNCHECKED);
        CheckDlgButton(h, 113, g_edit.autoindent ? BST_CHECKED : BST_UNCHECKED);
        CheckDlgButton(h, 114, g_edit.wordwrap ? BST_CHECKED : BST_UNCHECKED);
        SetDlgItemInt(h, 124, (UINT)g_edit.recent_max, FALSE);
        return !A.test_mode;
    }
    case WM_COMMAND:
        switch (LOWORD(wp))
        {
        case 115:
        {
            char p[MAXP];
            if (browse_folder(h, p, sizeof(p)))
            {
                wchar_t w[MAXP];
                u8w(p, w, MAXP);
                SetDlgItemTextW(h, 101, w);
            }
            return TRUE;
        }
        case 103:
        {
            char p[MAXP];
            if (g_edit.n_inc < SCD_MAX_INC && browse_folder(h, p, sizeof(p)))
            {
                snprintf(g_edit.inc[g_edit.n_inc++], MAXP, "%s", p);
                fill_list(h);
            }
            return TRUE;
        }
        case 104:
        {
            int sel = (int)SendDlgItemMessageW(h, 102, LB_GETCURSEL, 0, 0);
            if (sel >= 0 && sel < g_edit.n_inc)
            {
                int i;
                for (i = sel; i + 1 < g_edit.n_inc; i++)
                {
                    memcpy(g_edit.inc[i], g_edit.inc[i + 1], MAXP);
                }
                g_edit.n_inc--;
                fill_list(h);
            }
            return TRUE;
        }
        case 122:
        case 123:
        {
            int sel = (int)SendDlgItemMessageW(h, 102, LB_GETCURSEL, 0, 0);
            int to = settings_move_include(&g_edit, sel, LOWORD(wp) == 122 ? -1 : 1);
            if (to != sel)
            {
                fill_list(h);
                SendDlgItemMessageW(h, 102, LB_SETCURSEL, (WPARAM)to, 0);
            }
            return TRUE;
        }
        case 127:
            choose_font(h);
            return TRUE;
        case IDOK:
        {
            wchar_t w[MAXP];
            BOOL ok;
            UINT v;
            GetDlgItemTextW(h, 101, w, MAXP);
            wu8(w, g_edit.defdir, MAXP);
            g_edit.disc = (int)SendDlgItemMessageW(h, 105, CB_GETCURSEL, 0, 0);
            g_edit.region = (int)SendDlgItemMessageW(h, 128, CB_GETCURSEL, 0, 0);
            g_edit.theme = (int)SendDlgItemMessageW(h, 106, CB_GETCURSEL, 0, 0);
            GetDlgItemTextW(h, 107, g_edit.font, 40);
            v = GetDlgItemInt(h, 108, &ok, FALSE);
            if (ok && v >= 6 && v <= 48)
            {
                g_edit.font_size = (int)v;
            }
            v = GetDlgItemInt(h, 109, &ok, FALSE);
            if (ok && v >= 20 && v <= 5000)
            {
                g_edit.debounce = (int)v;
            }
            v = GetDlgItemInt(h, 124, &ok, FALSE);
            if (ok && v >= 1 && v <= 10)
            {
                g_edit.recent_max = (int)v;
            }
            g_edit.livecheck = IsDlgButtonChecked(h, 110) == BST_CHECKED;
            g_edit.backup = IsDlgButtonChecked(h, 111) == BST_CHECKED;
            g_edit.sidecar = IsDlgButtonChecked(h, 112) == BST_CHECKED;
            g_edit.autoindent = IsDlgButtonChecked(h, 113) == BST_CHECKED;
            g_edit.wordwrap = IsDlgButtonChecked(h, 114) == BST_CHECKED;
            EndDialog(h, IDOK);
            return TRUE;
        }
        case IDCANCEL:
            EndDialog(h, IDCANCEL);
            return TRUE;
        default:
            break;
        }
        break;
    default:
        break;
    }
    return FALSE;
}

void options_dialog(void)
{
    DlgB d;
    INT_PTR r;
    g_edit = A.S;
    dlg_begin(&d, L"Options", 0, 0, 310, 254);
    dlg_ctrl(&d, NULL, STC, L"Header directory (empty: ..\\..\\Bio2\\def next to scd.exe):", 100, 8, 6, 294, 10, SS_LEFT);
    dlg_ctrl(&d, NULL, EDT, L"", 101, 8, 18, 250, 12, ES_AUTOHSCROLL | WS_TABSTOP | WS_BORDER);
    dlg_ctrl(&d, NULL, BTN, L"Browse...", 115, 262, 17, 40, 14, BS_PUSHBUTTON | WS_TABSTOP);
    dlg_ctrl(&d, NULL, STC, L"Include directories (the -I option, searched before the header directory):", 116, 8, 36, 294, 10, SS_LEFT);
    dlg_ctrl(&d, NULL, LBX, L"", 102, 8, 48, 250, 62, LBS_NOTIFY | WS_VSCROLL | WS_TABSTOP | WS_BORDER);
    dlg_ctrl(&d, NULL, BTN, L"Add...", 103, 262, 48, 40, 14, BS_PUSHBUTTON | WS_TABSTOP);
    dlg_ctrl(&d, NULL, BTN, L"Remove", 104, 262, 66, 40, 14, BS_PUSHBUTTON | WS_TABSTOP);
    dlg_ctrl(&d, NULL, BTN, L"Up", 122, 262, 84, 40, 14, BS_PUSHBUTTON | WS_TABSTOP);
    dlg_ctrl(&d, NULL, BTN, L"Down", 123, 262, 102, 40, 14, BS_PUSHBUTTON | WS_TABSTOP);
    dlg_ctrl(&d, NULL, STC, L"Disc, region for floc:", 117, 8, 124, 90, 10, SS_LEFT);
    dlg_ctrl(&d, NULL, CMB, L"", 105, 100, 122, 38, 60, CBS_DROPDOWNLIST | WS_TABSTOP | WS_VSCROLL);
    dlg_ctrl(&d, NULL, CMB, L"", 128, 140, 122, 36, 60, CBS_DROPDOWNLIST | WS_TABSTOP | WS_VSCROLL);
    dlg_ctrl(&d, NULL, STC, L"Theme:", 118, 180, 124, 30, 10, SS_LEFT);
    dlg_ctrl(&d, NULL, CMB, L"", 106, 214, 122, 60, 60, CBS_DROPDOWNLIST | WS_TABSTOP | WS_VSCROLL);
    dlg_ctrl(&d, NULL, STC, L"Editor font:", 119, 8, 144, 90, 10, SS_LEFT);
    dlg_ctrl(&d, NULL, EDT, L"", 107, 100, 142, 70, 12, ES_AUTOHSCROLL | WS_TABSTOP | WS_BORDER);
    dlg_ctrl(&d, NULL, BTN, L"Choose...", 127, 174, 141, 40, 14, BS_PUSHBUTTON | WS_TABSTOP);
    dlg_ctrl(&d, NULL, STC, L"Size:", 120, 220, 144, 20, 10, SS_LEFT);
    dlg_ctrl(&d, NULL, EDT, L"", 108, 242, 142, 30, 12, ES_NUMBER | WS_TABSTOP | WS_BORDER);
    dlg_ctrl(&d, NULL, STC, L"Check delay (ms):", 121, 8, 164, 90, 10, SS_LEFT);
    dlg_ctrl(&d, NULL, EDT, L"", 109, 100, 162, 40, 12, ES_NUMBER | WS_TABSTOP | WS_BORDER);
    dlg_ctrl(&d, NULL, STC, L"Recent files (1-10):", 125, 160, 164, 70, 10, SS_LEFT);
    dlg_ctrl(&d, NULL, EDT, L"", 124, 232, 162, 24, 12, ES_NUMBER | WS_TABSTOP | WS_BORDER);
    dlg_ctrl(&d, NULL, BTN, L"Check the script while typing", 110, 8, 182, 140, 10, BS_AUTOCHECKBOX | WS_TABSTOP);
    dlg_ctrl(&d, NULL, BTN, L"Keep a .bak of a file on the first save", 111, 8, 194, 160, 10, BS_AUTOCHECKBOX | WS_TABSTOP);
    dlg_ctrl(&d, NULL, BTN, L"Also write a .c file beside a saved RDT", 112, 8, 206, 160, 10, BS_AUTOCHECKBOX | WS_TABSTOP);
    dlg_ctrl(&d, NULL, BTN, L"Auto-indent", 113, 8, 218, 100, 10, BS_AUTOCHECKBOX | WS_TABSTOP);
    dlg_ctrl(&d, NULL, BTN, L"Word wrap", 114, 120, 218, 100, 10, BS_AUTOCHECKBOX | WS_TABSTOP);
    dlg_ctrl(&d, NULL, BTN, L"OK", IDOK, 198, 234, 50, 14, BS_DEFPUSHBUTTON | WS_TABSTOP);
    dlg_ctrl(&d, NULL, BTN, L"Cancel", IDCANCEL, 252, 234, 50, 14, BS_PUSHBUTTON | WS_TABSTOP);
    r = run_dialog(dlg_finish(&d), options_proc, 0);
    free(d.b);
    if (r == IDOK)
    {
        A.S = g_edit;
        settings_save();
        apply_settings();
        reload_headers();
        apply_theme();
        check_now();
    }
}

/*
    At start: when the headers are not found, say where scd looked. For the game headers it offers to
    choose their folder; the script headers belong beside scd.exe or in an include directory.
*/
void headers_prompt(void)
{
    char found[MAXP];
    char dir[MAXP];
    char msg[MAXP + 600];
    if (scd_find_header("SCENARIO.H", NULL, found, sizeof(found)))
    {
        if (!scd_find_header("SCD_OP.H", NULL, found, sizeof(found)) || !scd_find_header("SCD_DEF.H", NULL, found, sizeof(found)))
        {
            snprintf(msg, sizeof(msg),
                     "scd cannot find its script headers (SCD_OP.H, SCD_DEF.H). Without them a script cannot be checked, and the opcode "
                     "list stays empty.\n\nThey are in tools\\scd of the decompilation tree. scd looked beside scd.exe:\n%s\n\nKeep "
                     "scd.exe in tools\\scd, or add that folder to the include directories in Tools > Options.",
                     A.exe_dir);
            ui_msg(msg, "scd - header folder", MB_OK | MB_ICONWARNING);
        }
        return;
    }
    snprintf(msg, sizeof(msg),
             "scd cannot find the game headers (SCENARIO.H, FLAG.H, CONTROLLER.H). Without them a script cannot be checked, and the "
             "constant list stays empty.\n\nThey are in Bio2\\def of the decompilation tree. scd looked in:\n%s\n\nChoose the "
             "folder that holds them now? It can be changed later in Tools > Options.",
             A.S.defdir[0] ? A.S.defdir : A.default_def);
    if (ui_msg(msg, "scd - header folder", MB_YESNO | MB_ICONWARNING) != IDYES || !browse_folder(A.hwnd, dir, sizeof(dir)))
    {
        return;
    }
    snprintf(A.S.defdir, sizeof(A.S.defdir), "%s", dir);
    reload_headers();
    if (!scd_find_header("SCENARIO.H", NULL, found, sizeof(found)))
    {
        ui_msg("SCENARIO.H is not in that folder. Use Tools > Options to choose another folder.", "scd - header folder", MB_OK | MB_ICONWARNING);
        A.S.defdir[0] = 0;
        reload_headers();
        return;
    }
    settings_save();
    check_now();
}

/* ------------------------------------------------------------------------ verify a folder */

typedef struct
{
    int type;                   /* 0 start, 1 one file, 2 done */
    int index, total;
    int ok, raw, scripts;
    char name[260];
    char err[256];
} VerifyMsg;

typedef struct
{
    char dir[MAXP];
    volatile LONG cancel;
} VerifyJob;

static VerifyJob g_job;
static HWND g_vdlg;
static int g_vpass, g_vfail, g_vraw, g_vscripts, g_vtotal;
static char g_vreport[40000];

/* Hands a copy of *src to the window. When no memory is left for the copy the message is posted without a body and its
   WPARAM says what it was (1 a result that is lost and counts as a failure, 3 the end), so the run still ends. */
static void vpost(const VerifyMsg* src)
{
    VerifyMsg* m = (VerifyMsg*)malloc(sizeof(VerifyMsg));
    if (m)
    {
        *m = *src;
        if (!PostMessageW(A.hwnd, WM_APP_VERIFY, 0, (LPARAM)m))
        {
            free(m);
        }
        return;
    }
    if (src->type == 1 || src->type == 2)
    {
        PostMessageW(A.hwnd, WM_APP_VERIFY, (WPARAM)(src->type == 1 ? 1 : 3), 0);
    }
}

static DWORD WINAPI verify_thread(LPVOID p)
{
    VerifyJob* job = (VerifyJob*)p;
    wchar_t pat[MAXP + 8];
    wchar_t dirw[MAXP];
    WIN32_FIND_DATAW fd;
    HANDLE h;
    int total = 0;
    int idx = 0;
    char** names;
    int cap = 64;
    int short_of_memory = 0;
    VerifyMsg m;
    u8w(job->dir, dirw, MAXP);
    swprintf(pat, MAXP + 8, L"%ls\\*.RDT", dirw);
    names = (char**)malloc((size_t)cap * sizeof(char*));
    memset(&fd, 0, sizeof(fd));
    h = names ? FindFirstFileW(pat, &fd) : INVALID_HANDLE_VALUE;
    if (h != INVALID_HANDLE_VALUE)
    {
        do
        {
            char u[260];
            char* dup;
            if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
            {
                continue;
            }
            wu8(fd.cFileName, u, sizeof(u));
            if (total >= cap)
            {
                char** bigger = (char**)realloc(names, (size_t)cap * 2 * sizeof(char*));
                if (!bigger)
                {
                    short_of_memory = 1;
                    break;
                }
                names = bigger;
                cap *= 2;
            }
            dup = _strdup(u);
            if (!dup)
            {
                short_of_memory = 1;
                break;
            }
            names[total++] = dup;
        } while (FindNextFileW(h, &fd));
        FindClose(h);
    }
    memset(&m, 0, sizeof(m));
    m.type = 0;
    m.total = total;
    vpost(&m);
    for (idx = 0; idx < total && !job->cancel; idx++)
    {
        char path[MAXP];
        unsigned char* d;
        long n;
        ScdRoundtrip rt;
        ScdDiagList dg;
        VerifyMsg r;
        snprintf(path, sizeof(path), "%s\\%s", job->dir, names[idx]);
        memset(&r, 0, sizeof(r));
        r.type = 1;
        r.index = idx + 1;
        r.total = total;
        snprintf(r.name, sizeof(r.name), "%s", names[idx]);
        memset(&dg, 0, sizeof(dg));
        memset(&rt, 0, sizeof(rt));
        if (!file_read(path, &d, &n))
        {
            snprintf(r.err, sizeof(r.err), "cannot read");
        }
        else
        {
            if (scd_roundtrip(d, n, NULL, &rt, &dg) == 0)
            {
                r.ok = rt.ok;
                r.raw = rt.raw;
                r.scripts = rt.scripts;
                snprintf(r.err, sizeof(r.err), "%s", rt.err);
            }
            else
            {
                snprintf(r.err, sizeof(r.err), "round trip could not run");
            }
            free(d);
        }
        scd_diag_free(&dg);
        vpost(&r);
    }
    for (idx = 0; idx < total; idx++)
    {
        free(names[idx]);
    }
    free(names);
    if (short_of_memory)
    {
        /* the list of files was cut short: the report must not read as a complete run */
        memset(&m, 0, sizeof(m));
        m.type = 1;
        m.index = total;
        m.total = total;
        snprintf(m.name, sizeof(m.name), "(folder)");
        snprintf(m.err, sizeof(m.err), "out of memory: the file list is incomplete");
        vpost(&m);
    }
    memset(&m, 0, sizeof(m));
    m.type = 2;
    m.total = total;
    m.index = job->cancel ? 1 : 0;
    vpost(&m);
    return 0;
}

static void verify_finish_ui(int cancelled)
{
    char t[300];
    snprintf(t, sizeof(t), "TOTAL: %d PASS, %d FAIL; %d of %d scripts needed raw bytes%s", g_vpass, g_vfail, g_vraw, g_vscripts,
             cancelled ? " (cancelled)" : "");
    out_printf("%s", t);
    g_verify_total = g_vpass + g_vfail;
    g_verify_fail = g_vfail;
    if (g_vdlg)
    {
        wchar_t w[300];
        u8w(t, w, 300);
        SetDlgItemTextW(g_vdlg, 201, w);
        SetDlgItemTextW(g_vdlg, IDCANCEL, L"Close");
    }
    snprintf(g_vreport + strlen(g_vreport), sizeof(g_vreport) - strlen(g_vreport), "%s\n", t);
    InterlockedExchange(&g_verify_running, 0);
}

void dlg_verify_message(WPARAM wp, LPARAM lp)
{
    VerifyMsg* m = (VerifyMsg*)lp;
    if (!m)
    {
        /* a message whose body could not be allocated */
        if (wp == 1)
        {
            g_vfail++;
            snprintf(g_vreport + strlen(g_vreport), sizeof(g_vreport) - strlen(g_vreport), "FAIL (a file): out of memory\n");
        }
        else if (wp == 3)
        {
            verify_finish_ui(0);
        }
        return;
    }
    if (m->type == 0)
    {
        g_vtotal = m->total;
        if (g_vdlg)
        {
            SendDlgItemMessageW(g_vdlg, 202, PBM_SETRANGE32, 0, m->total);
        }
    }
    else if (m->type == 1)
    {
        if (m->ok)
        {
            g_vpass++;
        }
        else
        {
            g_vfail++;
            if (g_vdlg)
            {
                wchar_t w[400];
                char t[400];
                snprintf(t, sizeof(t), "%s: %s", m->name, m->err);
                u8w(t, w, 400);
                SendDlgItemMessageW(g_vdlg, 203, LB_ADDSTRING, 0, (LPARAM)w);
            }
            snprintf(g_vreport + strlen(g_vreport), sizeof(g_vreport) - strlen(g_vreport), "FAIL %s: %s\n", m->name, m->err);
        }
        g_vraw += m->raw;
        g_vscripts += m->scripts;
        if (g_vdlg)
        {
            wchar_t w[200];
            char t[200];
            snprintf(t, sizeof(t), "%d / %d   %s   (%d pass, %d fail)", m->index, m->total, m->name, g_vpass, g_vfail);
            u8w(t, w, 200);
            SetDlgItemTextW(g_vdlg, 201, w);
            SendDlgItemMessageW(g_vdlg, 202, PBM_SETPOS, (WPARAM)m->index, 0);
        }
    }
    else
    {
        verify_finish_ui(m->index);
    }
    free(m);
}

static INT_PTR CALLBACK verify_proc(HWND h, UINT m, WPARAM wp, LPARAM lp)
{
    (void)lp;
    switch (m)
    {
    case WM_INITDIALOG:
        center_dlg(h);
        dark_dialog(h);
        return !A.test_mode;
    case WM_COMMAND:
        if (LOWORD(wp) == IDCANCEL)
        {
            if (g_verify_running)
            {
                InterlockedExchange(&g_job.cancel, 1);
            }
            else
            {
                DestroyWindow(h);
            }
            return TRUE;
        }
        if (LOWORD(wp) == 205)
        {
            int wl;
            wchar_t* w = u8_to_w(g_vreport, -1, &wl);
            if (w)
            {
                HGLOBAL g = GlobalAlloc(GMEM_MOVEABLE, (size_t)wl * sizeof(wchar_t));
                if (g)
                {
                    void* gp = GlobalLock(g);
                    if (gp)
                    {
                        memcpy(gp, w, (size_t)wl * sizeof(wchar_t));
                        GlobalUnlock(g);
                    }
                    if (gp && !A.test_mode && OpenClipboard(h))
                    {
                        EmptyClipboard();
                        SetClipboardData(CF_UNICODETEXT, g);
                        CloseClipboard();
                    }
                    else
                    {
                        GlobalFree(g);
                    }
                }
                free(w);
            }
            return TRUE;
        }
        break;
    case WM_CLOSE:
        if (g_verify_running)
        {
            InterlockedExchange(&g_job.cancel, 1);
        }
        else
        {
            DestroyWindow(h);
        }
        return TRUE;
    case WM_DESTROY:
        if (g_modeless == h)
        {
            g_modeless = NULL;
        }
        g_vdlg = NULL;
        return TRUE;
    default:
        break;
    }
    return FALSE;
}

void verify_folder(const char* dir)
{
    DlgB d;
    wchar_t w[MAXP];
    if (g_verify_running)
    {
        return;
    }
    memset(&g_job, 0, sizeof(g_job));
    snprintf(g_job.dir, sizeof(g_job.dir), "%s", dir);
    g_vpass = g_vfail = g_vraw = g_vscripts = g_vtotal = 0;
    g_vreport[0] = 0;
    g_verify_total = g_verify_fail = 0;
    InterlockedExchange(&g_verify_running, 1);
    out_printf("Verify folder %s", dir);
    pn_show_bottom(1);
    dlg_begin(&d, L"Verify folder round-trip", 0, 0, 280, 170);
    dlg_ctrl(&d, NULL, STC, L"", 200, 8, 6, 264, 10, SS_LEFT | SS_ENDELLIPSIS);
    dlg_ctrl(&d, NULL, STC, L"starting...", 201, 8, 18, 264, 10, SS_LEFT | SS_ENDELLIPSIS);
    dlg_ctrl(&d, L"msctls_progress32", 0, L"", 202, 8, 32, 264, 10, 0);
    dlg_ctrl(&d, NULL, LBX, L"", 203, 8, 48, 264, 94, LBS_NOTIFY | WS_VSCROLL | WS_BORDER | LBS_NOINTEGRALHEIGHT);
    dlg_ctrl(&d, NULL, BTN, L"Copy report", 205, 8, 148, 56, 14, BS_PUSHBUTTON | WS_TABSTOP);
    dlg_ctrl(&d, NULL, BTN, L"Cancel", IDCANCEL, 222, 148, 50, 14, BS_PUSHBUTTON | WS_TABSTOP);
    g_vdlg = CreateDialogIndirectParamW(A.hinst, dlg_finish(&d), A.hwnd, verify_proc, 0);
    free(d.b);
    if (g_vdlg)
    {
        u8w(dir, w, MAXP);
        SetDlgItemTextW(g_vdlg, 200, w);
        g_modeless = g_vdlg;
        ShowWindow(g_vdlg, SW_SHOWNOACTIVATE);
    }
    {
        HANDLE th = CreateThread(NULL, 0, verify_thread, &g_job, 0, NULL);
        if (th)
        {
            CloseHandle(th);
        }
        else
        {
            out_printf("Cannot start the verification thread");
            InterlockedExchange(&g_verify_running, 0);
        }
    }
}
