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
 *  tools\msg\msg_view.c
 */

/*
    The controls of the main window: the tree of the root folder, the message list, the text editor, the
    320x240 preview and the Problems, Control codes, Bytes, Output and Search results panes.
*/

#include "msg_gui.h"

static const wchar_t kPreviewClass[] = L"MsgToolPreview";
static HTREEITEM g_opened;

/* the Control codes pane: the tags of msg_text.h */
static const struct
{
    const wchar_t* tag;
    const wchar_t* bytes;
    const wchar_t* what;
} g_codes[] = {
    {L"{nl}", L"FC", L"Next line (16 pixels down)"},
    {L"{page}", L"FD 00", L"New page after a key press"},
    {L"{page_60}", L"FD nn", L"New page after nn frames"},
    {L"{end}", L"FE 00", L"End; the message closes on a key press"},
    {L"{end_60}", L"FE nn", L"End; the message closes after nn frames"},
    {L"{rgb_1}", L"F9 nn", L"Text colour: 0 white, 1 green, 2 red, 3 grey, 4 blue"},
    {L"{spd_2}", L"FA nn", L"Printing speed; also restarts the game's line counter"},
    {L"{item}", L"F8 00", L"Name of the current item"},
    {L"{item 0x01}", L"F8 nn", L"Name of item nn"},
    {L"{brn_0x00}", L"FB nn", L"Choice and end of message: low digit 0-6 picks the set; 0x80 options after the text; 0x20 or 0x40 confirm sound, 0x20 silent on the first"},
    {L"{F5}", L"F5", L"14 pixel blank in a message; nothing, no advance, in Mess_print tables"},
    {L"{F6}", L"F6", L"7 pixel space in Mess_print tables; hangs the game in a message (as F1-F4, FF)"},
    {L"{F7}", L"F7", L"End of an item name"},
    {L"{g:EE00}", L"EE nn", L"A glyph by its code, for glyphs that have no character"},
    {L"{byte 0xF1}", L"nn", L"Any other byte"}
};

static void column(HWND list, int i, const wchar_t* name, int width)
{
    LVCOLUMNW c;
    memset(&c, 0, sizeof(c));
    c.mask = LVCF_TEXT | LVCF_WIDTH;
    c.pszText = (wchar_t*)name;
    c.cx = dp(width);
    SendMessageW(list, LVM_INSERTCOLUMNW, (WPARAM)i, (LPARAM)&c);
}

static HWND make_list(HWND parent, int id)
{
    HWND h = CreateWindowExW(0, WC_LISTVIEWW, L"", WS_CHILD | WS_TABSTOP | LVS_REPORT | LVS_SINGLESEL | LVS_SHOWSELALWAYS,
                             0, 0, 0, 0, parent, (HMENU)(INT_PTR)id, A.hinst, NULL);
    ListView_SetExtendedListViewStyle(h, LVS_EX_FULLROWSELECT | LVS_EX_DOUBLEBUFFER);
    return h;
}

static void cell(HWND list, int row, int col, const wchar_t* text)
{
    LVITEMW it;
    memset(&it, 0, sizeof(it));
    it.mask = LVIF_TEXT;
    it.iItem = row;
    it.iSubItem = col;
    it.pszText = (wchar_t*)text;
    if (col == 0 && row >= ListView_GetItemCount(list))
    {
        SendMessageW(list, LVM_INSERTITEMW, 0, (LPARAM)&it);
    }
    else
    {
        SendMessageW(list, LVM_SETITEMW, 0, (LPARAM)&it);
    }
}

static void cell_u8(HWND list, int row, int col, const char* text)
{
    wchar_t w[600];
    u8w(text, w, 600);
    cell(list, row, col, w);
}

static LRESULT CALLBACK preview_proc(HWND h, UINT m, WPARAM wp, LPARAM lp)
{
    if (m == WM_ERASEBKGND)
    {
        return 1;
    }
    if (m == WM_PAINT || m == WM_PRINTCLIENT)
    {
        PAINTSTRUCT ps;
        HDC dc = m == WM_PAINT ? BeginPaint(h, &ps) : (HDC)wp;
        static unsigned char bgr[MSG_SCREEN_W * MSG_SCREEN_H * 4];
        BITMAPINFO bi;
        RECT r;
        RECT img;
        int scale;
        int i;
        GetClientRect(h, &r);
        scale = r.right / MSG_SCREEN_W;
        if (r.bottom / MSG_SCREEN_H < scale)
        {
            scale = r.bottom / MSG_SCREEN_H;
        }
        scale = scale < 1 ? 1 : scale;
        img.left = (r.right - MSG_SCREEN_W * scale) / 2;
        img.right = img.left + MSG_SCREEN_W * scale;
        img.top = 0;
        img.bottom = MSG_SCREEN_H * scale;
        if (img.right - img.left > r.right || img.bottom > r.bottom)
        {
            /* too small for whole pixels: shrink, keeping the shape */
            int w = r.right * MSG_SCREEN_H < r.bottom * MSG_SCREEN_W ? r.right : r.bottom * MSG_SCREEN_W / MSG_SCREEN_H;
            img.left = (r.right - w) / 2;
            img.right = img.left + w;
            img.bottom = w * MSG_SCREEN_H / MSG_SCREEN_W;
        }
        for (i = 0; i < MSG_SCREEN_W * MSG_SCREEN_H; i++)
        {
            bgr[i * 4] = A.rgb[i * 3 + 2];
            bgr[i * 4 + 1] = A.rgb[i * 3 + 1];
            bgr[i * 4 + 2] = A.rgb[i * 3];
        }
        memset(&bi, 0, sizeof(bi));
        bi.bmiHeader.biSize = sizeof(bi.bmiHeader);
        bi.bmiHeader.biWidth = MSG_SCREEN_W;
        bi.bmiHeader.biHeight = -MSG_SCREEN_H;
        bi.bmiHeader.biPlanes = 1;
        bi.bmiHeader.biBitCount = 32;
        ExcludeClipRect(dc, img.left, img.top, img.right, img.bottom);
        SetDCBrushColor(dc, ui_color(UI_C_CARD));
        FillRect(dc, &r, (HBRUSH)GetStockObject(DC_BRUSH));
        SelectClipRgn(dc, NULL);
        /* whole multiples keep the pixels; a shrunk picture is averaged */
        SetStretchBltMode(dc, img.right - img.left < MSG_SCREEN_W ? HALFTONE : COLORONCOLOR);
        StretchDIBits(dc, img.left, img.top, img.right - img.left, img.bottom - img.top, 0, 0, MSG_SCREEN_W, MSG_SCREEN_H,
                      bgr, &bi, DIB_RGB_COLORS, SRCCOPY);
        if (m == WM_PAINT)
        {
            EndPaint(h, &ps);
        }
        return 0;
    }
    return DefWindowProcW(h, m, wp, lp);
}

static void show_pane(int tab);

static HWND make(HWND parent, const wchar_t* cls, const wchar_t* text, DWORD style, int id)
{
    return CreateWindowExW(0, cls, text, WS_CHILD | WS_VISIBLE | style, 0, 0, 0, 0, parent, (HMENU)(INT_PTR)id, A.hinst, NULL);
}

void view_create(HWND parent)
{
    static const wchar_t* tabs[TAB_COUNT] = {L"Problems", L"Control codes", L"Bytes", L"Output", L"Search results"};
    WNDCLASSW wc;
    TCITEMW ti;
    wchar_t s[32];
    int i;
    memset(&wc, 0, sizeof(wc));
    wc.lpfnWndProc = preview_proc;
    wc.hInstance = A.hinst;
    wc.lpszClassName = kPreviewClass;
    wc.hCursor = LoadCursorW(NULL, MAKEINTRESOURCEW(32512));
    RegisterClassW(&wc);
    A.tree = make(parent, WC_TREEVIEWW, L"", WS_TABSTOP | TVS_HASLINES | TVS_LINESATROOT | TVS_HASBUTTONS | TVS_SHOWSELALWAYS, ID_CTL_TREE);
    A.table_label = make(parent, L"Static", L"Table:", 0, 0);
    A.table = make(parent, L"ComboBox", L"", WS_TABSTOP | WS_VSCROLL | CBS_DROPDOWNLIST, ID_CTL_TABLE);
    A.list = make_list(parent, ID_CTL_LIST);
    ShowWindow(A.list, SW_SHOWNA);
    column(A.list, 0, L"No.", 46);
    column(A.list, 1, L"Bytes", 48);
    column(A.list, 2, L"State", 62);
    column(A.list, 3, L"Text", 900);
    A.edit_label = make(parent, L"Static", L"", SS_ENDELLIPSIS | SS_NOPREFIX, 0);
    A.edit = make(parent, L"Edit", L"", WS_TABSTOP | WS_VSCROLL | ES_MULTILINE | ES_AUTOVSCROLL | ES_WANTRETURN | ES_NOHIDESEL, ID_CTL_EDIT);
    SendMessageW(A.edit, EM_SETLIMITTEXT, 0x20000, 0);
    A.stage_label = make(parent, L"Static", L"Font stage:", 0, 0);
    A.stage = make(parent, L"ComboBox", L"", WS_TABSTOP | WS_VSCROLL | CBS_DROPDOWNLIST, ID_CTL_STAGE);
    SendMessageW(A.stage, CB_ADDSTRING, 0, (LPARAM)L"Auto");
    for (i = 1; i <= 7; i++)
    {
        swprintf(s, 32, L"%d", i);
        SendMessageW(A.stage, CB_ADDSTRING, 0, (LPARAM)s);
    }
    SendMessageW(A.stage, CB_SETCURSEL, 0, 0);
    A.prev = make(parent, L"Button", L"<", WS_TABSTOP, ID_CTL_PREVPAGE);
    A.page_label = make(parent, L"Static", L"", SS_CENTER, 0);
    A.next = make(parent, L"Button", L">", WS_TABSTOP, ID_CTL_NEXTPAGE);
    A.item_label = make(parent, L"Static", L"Item:", 0, 0);
    A.item = make(parent, L"ComboBox", L"", WS_TABSTOP | WS_VSCROLL | CBS_DROPDOWNLIST, ID_CTL_ITEM);
    A.preview = make(parent, kPreviewClass, L"", 0, 0);
    A.info = make(parent, L"Static", L"", SS_NOPREFIX, 0);
    A.tabb = make(parent, WC_TABCONTROLW, L"", WS_TABSTOP | WS_CLIPSIBLINGS, ID_CTL_TABB);
    SendMessageW(A.tabb, TCM_SETPADDING, 0, MAKELPARAM(dp(12), dp(5)));
    for (i = 0; i < TAB_COUNT; i++)
    {
        memset(&ti, 0, sizeof(ti));
        ti.mask = TCIF_TEXT;
        ti.pszText = (wchar_t*)tabs[i];
        SendMessageW(A.tabb, TCM_INSERTITEMW, (WPARAM)i, (LPARAM)&ti);
    }
    A.problems = make_list(parent, ID_CTL_PROBLEMS);
    column(A.problems, 0, L"Kind", 70);
    column(A.problems, 1, L"Message", 120);
    column(A.problems, 2, L"Description", 900);
    A.codes = make_list(parent, ID_CTL_CODES);
    column(A.codes, 0, L"Tag (double-click inserts)", 180);
    column(A.codes, 1, L"Bytes", 70);
    column(A.codes, 2, L"Meaning", 900);
    for (i = 0; i < (int)(sizeof(g_codes) / sizeof(g_codes[0])); i++)
    {
        cell(A.codes, i, 0, g_codes[i].tag);
        cell(A.codes, i, 1, g_codes[i].bytes);
        cell(A.codes, i, 2, g_codes[i].what);
    }
    A.bytes = CreateWindowExW(0, L"Edit", L"", WS_CHILD | WS_VSCROLL | ES_MULTILINE | ES_READONLY, 0, 0, 0, 0,
                              parent, (HMENU)ID_CTL_BYTES, A.hinst, NULL);
    A.output = CreateWindowExW(0, L"Edit", L"", WS_CHILD | WS_VSCROLL | ES_MULTILINE | ES_READONLY, 0, 0, 0, 0,
                               parent, (HMENU)ID_CTL_OUTPUT, A.hinst, NULL);
    SendMessageW(A.output, EM_SETLIMITTEXT, 0x100000, 0);
    A.results = make_list(parent, ID_CTL_RESULTS);
    column(A.results, 0, L"File", 150);
    column(A.results, 1, L"Message", 120);
    column(A.results, 2, L"Folder", 700);
    ui_hook_combo(A.table);
    ui_hook_combo(A.stage);
    ui_hook_combo(A.item);
    ui_hook_button(A.prev);
    ui_hook_button(A.next);
    ui_set_back(A.table, UI_C_WIDGET);
    ui_set_back(A.stage, UI_C_WIDGET);
    ui_set_back(A.item, UI_C_WIDGET);
    ui_set_back(A.prev, UI_C_WIDGET);
    ui_set_back(A.next, UI_C_WIDGET);
    show_pane(TAB_PROBLEMS);
}

static HFONT font_of(const wchar_t* face, int points)
{
    return CreateFontW(-MulDiv(points, A.dpi ? A.dpi : 96, 72), 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET, 0, 0,
                       CLEARTYPE_QUALITY, 0, face);
}

static BOOL CALLBACK set_font(HWND h, LPARAM lp)
{
    SendMessageW(h, WM_SETFONT, (WPARAM)lp, TRUE);
    return TRUE;
}

void view_fonts(void)
{
    HFONT ui = A.ui_font;
    HFONT mono = A.mono_font;
    HFONT text = A.text_font;
    A.ui_font = font_of(L"Segoe UI", 9);
    A.mono_font = font_of(L"Consolas", 10);
    A.text_font = font_of(L"MS Gothic", 12);
    EnumChildWindows(A.hwnd, set_font, (LPARAM)A.ui_font);
    SendMessageW(A.edit, WM_SETFONT, (WPARAM)A.text_font, TRUE);
    SendMessageW(A.bytes, WM_SETFONT, (WPARAM)A.mono_font, TRUE);
    SendMessageW(A.output, WM_SETFONT, (WPARAM)A.mono_font, TRUE);
    if (ui)
    {
        DeleteObject(ui);
        DeleteObject(mono);
        DeleteObject(text);
    }
}

/* ------------------------------------------------------------------------------- tree */

static HTREEITEM tree_add(HTREEITEM parent, const char* text, int node)
{
    wchar_t w[200];
    TVINSERTSTRUCTW is;
    HTREEITEM h;
    u8w(text, w, 200);
    memset(&is, 0, sizeof(is));
    is.hParent = parent;
    is.hInsertAfter = TVI_LAST;
    is.item.mask = TVIF_TEXT | TVIF_PARAM;
    is.item.pszText = w;
    is.item.lParam = node;
    h = (HTREEITEM)SendMessageW(A.tree, TVM_INSERTITEMW, 0, (LPARAM)&is);
    if (node >= 0)
    {
        A.node[node].item = h;
    }
    return h;
}

static int add_node(const char* path, const char* table)
{
    if (A.nnode == A.node_cap)
    {
        A.node_cap = A.node_cap * 2 + 128;
        A.node = (Node*)realloc(A.node, (size_t)A.node_cap * sizeof(Node));
        if (!A.node)
        {
            abort();
        }
    }
    snprintf(A.node[A.nnode].path, MAXP, "%s", path);
    snprintf(A.node[A.nnode].table, sizeof(A.node[0].table), "%s", table);
    return A.nnode++;
}

/* a room has messages when its header word 0x3C, the first message block offset, is not zero */
static int room_has_messages(const char* path)
{
    FILE* f = fopen(path, "rb");
    unsigned char h[0x44];
    int ok;
    if (!f)
    {
        return 0;
    }
    ok = fread(h, 1, sizeof(h), f) == sizeof(h) && (h[0x3C] | h[0x3D] | h[0x3E] | h[0x3F]);
    fclose(f);
    return ok;
}

static void add_rooms(HTREEITEM top, int pl)
{
    char spec[MAXP + 64];
    char path[MAXP + 64];
    char label[64];
    WIN32_FIND_DATAA fd;
    HANDLE h;
    HTREEITEM player;
    HTREEITEM stage = NULL;
    int last = 0;
    snprintf(spec, sizeof(spec), "%s\\PL%d\\RDT\\ROOM*.RDT", A.S.root, pl);
    h = FindFirstFileA(spec, &fd);
    if (h == INVALID_HANDLE_VALUE)
    {
        return;
    }
    player = tree_add(top, pl ? "PL1" : "PL0", -1);
    do
    {
        int c = toupper((unsigned char)fd.cFileName[4]);
        snprintf(path, sizeof(path), "%s\\PL%d\\RDT\\%s", A.S.root, pl, fd.cFileName);
        if (!room_has_messages(path))
        {
            continue;
        }
        if (c != last)
        {
            if (c >= 'A')
            {
                snprintf(label, sizeof(label), "Stage %c (Extreme Battle, font %d)", c, c - 'A' + 1);
            }
            else
            {
                snprintf(label, sizeof(label), "Stage %c", c);
            }
            stage = tree_add(player, label, -1);
            last = c;
        }
        snprintf(label, sizeof(label), "%.*s", (int)strcspn(fd.cFileName, "."), fd.cFileName);
        tree_add(stage, label, add_node(path, ""));
    } while (FindNextFileA(h, &fd));
    FindClose(h);
    TreeView_Expand(A.tree, player, TVE_EXPAND);
}

/* a node per table of a disc file */
static void add_tables(HTREEITEM parent, const char* path)
{
    MsgFile f;
    char err[MSG_ERR];
    int i;
    HTREEITEM file;
    if (!msg_file_load(&f, path, err))
    {
        return;
    }
    file = tree_add(parent, path_name(path), add_node(path, ""));
    for (i = 0; i < f.ntab; i++)
    {
        tree_add(file, f.tab[i].name, add_node(path, f.tab[i].name));
    }
    msg_file_free(&f);
}

void view_fill_tree(void)
{
    char path[MAXP + 64];
    HTREEITEM rooms;
    HTREEITEM exe;
    HTREEITEM ovl;
    int i;
    int k;
    A.in_set = 1;
    TreeView_DeleteAllItems(A.tree);
    A.nnode = 0;
    g_opened = NULL;
    rooms = tree_add(TVI_ROOT, "Rooms", -1);
    add_rooms(rooms, 0);
    add_rooms(rooms, 1);
    exe = tree_add(TVI_ROOT, "Executable", -1);
    k = msg_version_of_root(A.S.root);
    snprintf(path, sizeof(path), "%s\\%s", A.S.root, msg_exe_names[k < 0 ? 0 : k]);
    add_tables(exe, path);
    ovl = tree_add(TVI_ROOT, "Overlays", -1);
    for (i = 0; i < msg_nsources; i++)
    {
        for (k = 0; k < i && (!msg_sources[k].file || !msg_sources[i].file || strcmp(msg_sources[k].file, msg_sources[i].file)); k++)
        {
        }
        if (msg_sources[i].file && k == i && msg_root_has_overlays(A.S.root))
        {
            snprintf(path, sizeof(path), "%s\\COMMON\\BIN\\%s", A.S.root, msg_sources[i].file);
            add_tables(ovl, path);
        }
    }
    TreeView_Expand(A.tree, rooms, TVE_EXPAND);
    TreeView_Expand(A.tree, exe, TVE_EXPAND);
    TreeView_Expand(A.tree, ovl, TVE_EXPAND);
    TreeView_EnsureVisible(A.tree, rooms);
    A.in_set = 0;

    /* item names for {item} */
    SendMessageW(A.item, CB_RESETCONTENT, 0, 0);
    if (A.exe_loaded)
    {
        /* the names in the language the discs of the root show */
        int version = msg_version_of_root(A.S.root);
        int jp = version >= 0 && version >> 1 == MSG_REGION_JP;
        int lang = jp ? MSG_LANG_JAPANESE : version >= 0 && MSG_REGION_FOREIGN(version >> 1) ? MSG_LANG_ITALIAN : MSG_LANG_ENGLISH;
        MsgTable* t = msg_file_table(&A.exe, jp ? "namelist" : "namelist_u");
        for (i = 0; t && i < t->nent; i++)
        {
            const MsgSeg* s = &t->seg[t->ent[i]];
            MsgBuf b = {0};
            char line[200];
            wchar_t w[200];
            int n = s->body > 0 && s->p[s->body - 1] == 0xF7 ? s->body - 1 : s->body;
            msg_decode(s->p, n, 0, lang, 0, &b);
            snprintf(line, sizeof(line), "%d  %s", i, b.p ? (const char*)b.p : "");
            u8w(line, w, 200);
            SendMessageW(A.item, CB_ADDSTRING, 0, (LPARAM)w);
            msg_buf_free(&b);
        }
        A.item_no = 1;
        SendMessageW(A.item, CB_SETCURSEL, 1, 0);
    }
}

void view_sync_tree(void)
{
    const char* table;
    int best = -1;
    int i;
    if (!A.doc.loaded)
    {
        return;
    }
    table = A.cur_table < A.doc.file.ntab ? A.doc.file.tab[A.cur_table].name : "";
    for (i = 0; i < A.nnode; i++)
    {
        if (!_stricmp(A.node[i].path, A.doc.file.path)
            && (best < 0 || !strcmp(A.node[i].table, table)))
        {
            best = i;
        }
    }
    if (best >= 0)
    {
        A.in_set = 1;
        TreeView_SelectItem(A.tree, A.node[best].item);
        A.in_set = 0;
    }
}

void view_add_opened(const char* path)
{
    int i;
    for (i = 0; i < A.nnode; i++)
    {
        if (!_stricmp(A.node[i].path, path))
        {
            return;
        }
    }
    if (!g_opened)
    {
        g_opened = tree_add(TVI_ROOT, "Opened files", -1);
    }
    tree_add(g_opened, path_name(path), add_node(path, ""));
    TreeView_Expand(A.tree, g_opened, TVE_EXPAND);
}

/* ------------------------------------------------------------------------------- list */

static const MsgTable* cur_table(void)
{
    return A.doc.loaded && A.cur_table >= 0 && A.cur_table < A.doc.file.ntab ? &A.doc.file.tab[A.cur_table] : NULL;
}

static void list_row(int e)
{
    const MsgTable* t = cur_table();
    int s = t->ent[e];
    const MsgSeg* g = &t->seg[s];
    MsgBuf b = {0};
    char num[16];
    char* text;
    snprintf(num, sizeof(num), "%d", e);
    cell_u8(A.list, e, 0, num);
    snprintf(num, sizeof(num), "%d", g->body);
    cell_u8(A.list, e, 1, num);
    cell(A.list, e, 2, A.doc.seg[A.cur_table][s].err[0] ? L"error" : doc_seg_changed(A.cur_table, s) ? L"changed" : L"");
    msg_decode(g->p, g->body, A.doc.file.stage, msg_entry_lang(t, e), 0, &b);
    text = b.p ? (char*)b.p : "";
    /* a list cell shows 259 characters; cut at a character boundary */
    if (b.n > 500)
    {
        int n = 500;
        while (n > 0 && (text[n] & 0xC0) == 0x80)
        {
            n--;
        }
        text[n] = 0;
    }
    cell_u8(A.list, e, 3, text);
    msg_buf_free(&b);
}

static void fill_list(void)
{
    const MsgTable* t = cur_table();
    int e;
    A.in_set = 1;
    SendMessageW(A.list, WM_SETREDRAW, FALSE, 0);
    ListView_DeleteAllItems(A.list);
    for (e = 0; t && e < t->nent; e++)
    {
        list_row(e);
    }
    SendMessageW(A.list, WM_SETREDRAW, TRUE, 0);
    InvalidateRect(A.list, NULL, TRUE);
    A.in_set = 0;
}

static void editor_load(void)
{
    const MsgTable* t = cur_table();
    wchar_t* w = NULL;
    char label[600];
    wchar_t wl[600];
    A.in_set = 1;
    if (t && A.cur_entry < t->nent)
    {
        int s = t->ent[A.cur_entry];
        char* text = doc_text(A.cur_table, s);
        size_t n = strlen(text);
        char* crlf = (char*)malloc(n * 2 + 1);
        size_t i;
        size_t k = 0;
        int wn;
        int e;
        for (i = 0; crlf && i < n; i++)
        {
            if (text[i] == '\n')
            {
                crlf[k++] = '\r';
            }
            crlf[k++] = text[i];
        }
        if (crlf)
        {
            crlf[k] = 0;
            wn = MultiByteToWideChar(CP_UTF8, 0, crlf, -1, NULL, 0);
            w = (wchar_t*)malloc((size_t)wn * sizeof(wchar_t));
            if (w)
            {
                MultiByteToWideChar(CP_UTF8, 0, crlf, -1, w, wn);
            }
        }
        free(crlf);
        free(text);
        snprintf(label, sizeof(label), "[%s %d]  %s", t->name, A.cur_entry,
                 msg_entry_lang(t, A.cur_entry) == MSG_LANG_ENGLISH ? "English (proportional)"
                 : msg_entry_lang(t, A.cur_entry) == MSG_LANG_ITALIAN
                     ? "Italian, German, French or Spanish (fixed width, 8 pixel cells)"
                     : "Japanese (fixed width)");
        for (e = 0; e < t->nent; e++)
        {
            if (e != A.cur_entry && t->ent[e] == s)
            {
                size_t l = strlen(label);
                snprintf(label + l, sizeof(label) - l, "  - shares its string with %d", e);
                break;
            }
        }
        if (t->seg[s].n > t->seg[s].body)
        {
            size_t l = strlen(label);
            snprintf(label + l, sizeof(label) - l, "  - %d byte(s) after the terminator are kept", t->seg[s].n - t->seg[s].body);
        }
    }
    else
    {
        snprintf(label, sizeof(label), "%s", A.doc.loaded ? "This file has no messages." : "Choose a file in the tree.");
    }
    SetWindowTextW(A.edit, w ? w : L"");
    SendMessageW(A.edit, EM_SETREADONLY, !(t && A.cur_entry < t->nent), 0);
    u8w(label, wl, 600);
    SetWindowTextW(A.edit_label, wl);
    free(w);
    A.in_set = 0;
}

static void bytes_update(void)
{
    const MsgTable* t = cur_table();
    MsgBuf b = {0};
    wchar_t* w;
    int wn;
    if (t && A.cur_entry < t->nent)
    {
        const MsgSeg* s = &t->seg[t->ent[A.cur_entry]];
        char line[160];
        int i;
        snprintf(line, sizeof(line), "%d byte(s), body %d.  Table %s: %d entries, %ld bytes in the file at 0x%lX.\r\n",
                 s->n, s->body, t->name, t->nent, t->data_cap, t->data_off);
        msg_buf_str(&b, line);
        for (i = 0; i < s->n; i++)
        {
            if (!(i & 15))
            {
                snprintf(line, sizeof(line), "%s%04X ", i ? "\r\n" : "", i);
                msg_buf_str(&b, line);
            }
            snprintf(line, sizeof(line), "%s%02X", i == s->body ? " | " : " ", s->p[i]);
            msg_buf_str(&b, line);
        }
    }
    wn = MultiByteToWideChar(CP_UTF8, 0, b.p ? (const char*)b.p : "", -1, NULL, 0);
    w = (wchar_t*)malloc((size_t)wn * sizeof(wchar_t));
    if (w)
    {
        MultiByteToWideChar(CP_UTF8, 0, b.p ? (const char*)b.p : "", -1, w, wn);
        SetWindowTextW(A.bytes, w);
        free(w);
    }
    msg_buf_free(&b);
}

void view_doc_loaded(void)
{
    int i;
    A.in_set = 1;
    SendMessageW(A.table, CB_RESETCONTENT, 0, 0);
    for (i = 0; A.doc.loaded && i < A.doc.file.ntab; i++)
    {
        const MsgTable* t = &A.doc.file.tab[i];
        char s[100];
        wchar_t w[100];
        snprintf(s, sizeof(s), "%s  (%d entries%s)", t->name, t->nent,
                 A.doc.file.kind == MSG_KIND_RDT ? (t->lang == MSG_LANG_ENGLISH ? ", English" : t->lang == MSG_LANG_ITALIAN
                                                                                                          ? ", Italian, German, French or Spanish"
                                                                                                          : ", Japanese") : "");
        u8w(s, w, 100);
        SendMessageW(A.table, CB_ADDSTRING, 0, (LPARAM)w);
    }
    SendMessageW(A.table, CB_SETCURSEL, (WPARAM)A.cur_table, 0);
    A.in_set = 0;
    if (A.doc.loaded)
    {
        view_add_opened(A.doc.file.path);
    }
    fill_list();
    view_select(A.cur_table, A.cur_entry);
    doc_check();
    view_fill_problems();
}

void view_select(int table, int entry)
{
    const MsgTable* t;
    if (A.doc.loaded && table >= 0 && table < A.doc.file.ntab && table != A.cur_table)
    {
        A.cur_table = table;
        SendMessageW(A.table, CB_SETCURSEL, (WPARAM)table, 0);
        fill_list();
    }
    t = cur_table();
    A.cur_entry = t && entry >= 0 && entry < t->nent ? entry : 0;
    A.page = 0;
    if (t)
    {
        A.in_set = 1;
        ListView_SetItemState(A.list, A.cur_entry, LVIS_SELECTED | LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);
        ListView_EnsureVisible(A.list, A.cur_entry, FALSE);
        A.in_set = 0;
    }
    editor_load();
    view_preview_update();
    bytes_update();
    ui_refresh();
}

void view_changed(void)
{
    const MsgTable* t = cur_table();
    int e;
    if (t)
    {
        for (e = 0; e < t->nent; e++)
        {
            if (t->ent[e] == t->ent[A.cur_entry])
            {
                list_row(e);
            }
        }
    }
    doc_check();
    view_fill_problems();
    view_preview_update();
    bytes_update();
    ui_refresh();
}

void view_reload(void)
{
    int keep = A.cur_entry;
    fill_list();
    view_select(A.cur_table, keep);
    view_changed();
}

void view_edit_changed(void)
{
    const MsgTable* t = cur_table();
    int wn;
    wchar_t* w;
    char* u;
    int n;
    int i;
    int k = 0;
    if (A.in_set || !t || A.cur_entry >= t->nent)
    {
        return;
    }
    wn = GetWindowTextLengthW(A.edit);
    w = (wchar_t*)malloc((size_t)(wn + 1) * sizeof(wchar_t));
    if (!w)
    {
        return;
    }
    GetWindowTextW(A.edit, w, wn + 1);
    n = WideCharToMultiByte(CP_UTF8, 0, w, -1, NULL, 0, NULL, NULL);
    u = (char*)malloc((size_t)n);
    if (u)
    {
        WideCharToMultiByte(CP_UTF8, 0, w, -1, u, n, NULL, NULL);
        for (i = 0; u[i]; i++)
        {
            if (u[i] != '\r')
            {
                u[k++] = u[i];
            }
        }
        u[k] = 0;
        doc_set_text(A.cur_table, t->ent[A.cur_entry], u, 1);
        view_changed();
        free(u);
    }
    free(w);
}

/* ---------------------------------------------------------------------------- preview */

int view_stage(void)
{
    if (A.stage_choice)
    {
        return A.stage_choice;
    }
    return A.doc.loaded && A.doc.file.stage ? A.doc.file.stage : A.S.stage;
}

void view_preview_update(void)
{
    const MsgTable* t = cur_table();
    char info[900] = "";
    wchar_t w[900];
    char err[MSG_ERR];
    char page[40];
    int stage = view_stage();
    int pages = 1;
    memset(A.rgb, 0, sizeof(A.rgb));
    memset(&A.layout_info, 0, sizeof(A.layout_info));
    if (A.S.root[0] && A.font_stage != stage)
    {
        A.font_stage = 0;
        if (msg_font_load(&A.font, A.S.root, stage, err))
        {
            A.font_stage = stage;
        }
        else
        {
            snprintf(info, sizeof(info), "%s", err);
        }
    }
    if (t && A.cur_entry < t->nent && A.font_stage)
    {
        int s = t->ent[A.cur_entry];
        const MsgSeg* g = &t->seg[s];
        MsgDrawOpt opt;
        MsgLayout* l = &A.layout_info;
        MsgFile* names = A.doc.file.kind == MSG_KIND_FIXED && msg_file_table(&A.doc.file, "namelist_u") ? &A.doc.file
                         : A.exe_loaded ? &A.exe : NULL;
        MsgShow show;
        memset(&opt, 0, sizeof(opt));
        msg_show(t, A.cur_entry, &show);
        msg_show_opt(t, A.cur_entry, &show, 0, &opt);
        opt.item = A.item_no;
        if (names)
        {
            opt.names = msg_file_table(names, opt.lang == MSG_LANG_ENGLISH || opt.lang == MSG_LANG_ITALIAN ? "namelist_u" : "namelist");
            opt.branch = msg_file_table(names, "branch");
        }
        msg_draw(NULL, g->p, g->body, &opt, NULL, l);
        pages = l->pages;
        if (A.page >= pages)
        {
            A.page = pages - 1;
        }
        opt.page = A.page;
        msg_draw(&A.font, g->p, g->body, &opt, A.rgb, l);
        pages = l->pages;
        snprintf(info, sizeof(info), "Stage %d font.  %d line(s) on this page, rightmost pixel %d of %d.%s%s", stage,
                 l->lines, l->max_right, MSG_SCREEN_W,
                 A.doc.seg[A.cur_table][s].err[0] ? "\r\nThe text has an error; the preview shows the original: " : "",
                 A.doc.seg[A.cur_table][s].err);
        if (t->src)
        {
            size_t n = strlen(info);
            int i;
            int two = 0;
            for (i = 0; i + 1 < g->body; i += msg_code_len(g->p + i, g->body - i))
            {
                two |= g->p[i] == 0xEF || g->p[i] == 0xF0;
            }
            snprintf(info + n, sizeof(info) - n, "\r\n%s%s\r\n%s", show.note,
                     show.n ? "" : " Drawn here at the room position.",
                     two ? "Uses the second font page: the game has the font of the last stage loaded."
                         : "Uses TEX.TIM glyphs only: the stage font does not matter.");
        }
    }
    snprintf(page, sizeof(page), "Page %d / %d", A.page + 1, pages);
    u8w(page, w, 40);
    SetWindowTextW(A.page_label, w);
    EnableWindow(A.prev, A.page > 0);
    EnableWindow(A.next, A.page < pages - 1);
    u8w(info, w, 900);
    SetWindowTextW(A.info, w);
    InvalidateRect(A.preview, NULL, FALSE);
}

void view_set_page(int page)
{
    if (page >= 0 && page < A.layout_info.pages)
    {
        A.page = page;
        view_preview_update();
    }
}

/* ------------------------------------------------------------------------------ panes */

static void show_pane(int tab)
{
    HWND panes[TAB_COUNT];
    int i;
    panes[TAB_PROBLEMS] = A.problems;
    panes[TAB_CODES] = A.codes;
    panes[TAB_BYTES] = A.bytes;
    panes[TAB_OUTPUT] = A.output;
    panes[TAB_RESULTS] = A.results;
    if (tab < 0 || tab >= TAB_COUNT)
    {
        return;
    }
    TabCtrl_SetCurSel(A.tabb, tab);
    for (i = 0; i < TAB_COUNT; i++)
    {
        ShowWindow(panes[i], i == tab ? SW_SHOWNA : SW_HIDE);
    }
}

void view_show_tab(int tab)
{
    if (!A.S.showbottom)
    {
        /* the panel opens with the pane already chosen; ui_layout shows it */
        if (tab >= 0 && tab < TAB_COUNT)
        {
            TabCtrl_SetCurSel(A.tabb, tab);
        }
        A.S.showbottom = 1;
        ui_relayout(A.hwnd);
    }
    else
    {
        show_pane(tab);
    }
    ui_refresh_rail();
}

void view_insert_code(int row)
{
    if (row >= 0 && row < (int)(sizeof(g_codes) / sizeof(g_codes[0])) && cur_table())
    {
        doc_undo_break();
        SendMessageW(A.edit, EM_REPLACESEL, TRUE, (LPARAM)g_codes[row].tag);
        doc_undo_break();
        SendMessageW(A.edit, EM_SCROLLCARET, 0, 0);
        if (!A.test_mode)
        {
            SetFocus(A.edit);
        }
    }
}

void view_fill_problems(void)
{
    int i;
    char s[80];
    ListView_DeleteAllItems(A.problems);
    for (i = 0; i < A.nprob; i++)
    {
        cell(A.problems, i, 0, A.prob[i].error ? L"Error" : L"Warning");
        snprintf(s, sizeof(s), "[%s %d]", A.doc.file.tab[A.prob[i].table].name, A.prob[i].entry);
        cell_u8(A.problems, i, 1, s);
        cell_u8(A.problems, i, 2, A.prob[i].text);
    }
}

void view_fill_results(void)
{
    int i;
    char s[MAXP];
    size_t root = strlen(A.S.root);
    ListView_DeleteAllItems(A.results);
    for (i = 0; i < A.nres; i++)
    {
        const char* name = path_name(A.res[i].path);
        cell_u8(A.results, i, 0, name);
        snprintf(s, sizeof(s), "[%s %d]", A.res[i].table, A.res[i].entry);
        cell_u8(A.results, i, 1, s);
        if (!_strnicmp(A.res[i].path, A.S.root, root) && A.res[i].path[root] == '\\')
        {
            snprintf(s, sizeof(s), "%.*s", (int)(name - A.res[i].path - (ptrdiff_t)root - 1), A.res[i].path + root + 1);
        }
        else
        {
            snprintf(s, sizeof(s), "%.*s", (int)(name - A.res[i].path), A.res[i].path);
        }
        if (s[0] && s[strlen(s) - 1] == '\\')
        {
            s[strlen(s) - 1] = 0;
        }
        cell_u8(A.results, i, 2, s);
    }
}

static int g_goto_entry;
static char g_goto_table[24];
static char g_goto_path[MAXP];

void view_open_result(int row)
{
    int i;
    if (row < 0 || row >= A.nres)
    {
        return;
    }
    snprintf(g_goto_path, MAXP, "%s", A.res[row].path);
    snprintf(g_goto_table, sizeof(g_goto_table), "%s", A.res[row].table);
    g_goto_entry = A.res[row].entry;
    if (!A.doc.loaded || _stricmp(A.doc.file.path, g_goto_path))
    {
        /* with unsaved changes the file opens, and the entry is selected, after the dialog */
        doc_open_at(g_goto_path, g_goto_table, g_goto_entry);
    }
    else
    {
        for (i = 0; i < A.doc.file.ntab; i++)
        {
            if (!strcmp(A.doc.file.tab[i].name, g_goto_table))
            {
                view_select(i, g_goto_entry);
            }
        }
    }
}

void view_open_problem(int row)
{
    if (row >= 0 && row < A.nprob)
    {
        ListView_SetItemState(A.problems, row, LVIS_SELECTED, LVIS_SELECTED);
        view_select(A.prob[row].table, A.prob[row].entry);
    }
}

int view_notify(NMHDR* h, LRESULT* res)
{
    *res = 0;
    if (h->hwndFrom == A.tree && h->code == TVN_SELCHANGEDW && !A.in_set)
    {
        const NMTREEVIEWW* n = (const NMTREEVIEWW*)h;
        int i = (int)n->itemNew.lParam;
        if (i >= 0 && i < A.nnode)
        {
            if (A.doc.loaded && !_stricmp(A.doc.file.path, A.node[i].path))
            {
                int t;
                for (t = 0; t < A.doc.file.ntab; t++)
                {
                    if (!strcmp(A.doc.file.tab[t].name, A.node[i].table))
                    {
                        view_select(t, 0);
                    }
                }
            }
            else
            {
                char path[MAXP];
                char table[24];
                snprintf(path, MAXP, "%s", A.node[i].path);
                snprintf(table, sizeof(table), "%s", A.node[i].table);
                doc_open(path, table);
            }
        }
        return 1;
    }
    if (h->hwndFrom == A.list && h->code == LVN_ITEMCHANGED && !A.in_set)
    {
        const NMLISTVIEW* n = (const NMLISTVIEW*)h;
        if ((n->uNewState & LVIS_SELECTED) && !(n->uOldState & LVIS_SELECTED))
        {
            view_select(A.cur_table, n->iItem);
        }
        return 1;
    }
    if (h->code == NM_DBLCLK || h->code == NM_RETURN)
    {
        int row = ListView_GetNextItem(h->hwndFrom, -1, LVNI_SELECTED);
        if (h->hwndFrom == A.problems)
        {
            view_open_problem(row);
            return 1;
        }
        if (h->hwndFrom == A.codes)
        {
            view_insert_code(row);
            return 1;
        }
        if (h->hwndFrom == A.results)
        {
            view_open_result(row);
            return 1;
        }
    }
    if (h->hwndFrom == A.tabb && h->code == TCN_SELCHANGE)
    {
        view_show_tab(TabCtrl_GetCurSel(A.tabb));
        return 1;
    }
    return 0;
}
