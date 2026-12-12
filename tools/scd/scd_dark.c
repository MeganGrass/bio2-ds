/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  tools\scd\scd_dark.c
 */

/*
    The dark theme of the parts Windows draws light: menu bar, drop-down menus, toolbar, tab controls, list
    headers, status bar, control borders, tooltips and dialogs. Every hook passes the message on untouched
    while the light theme is active, so the light theme is drawn by Windows alone.

    Documented means are used where they exist: custom draw (toolbar, check boxes), window subclassing with
    own painting (tabs, headers, status bar, borders) and WM_CTLCOLOR* (dialogs). The theme class names
    "DarkMode_Explorer" and "DarkMode_CFD" (dark scrollbars, buttons and combo boxes) and DWM attribute 20
    (title bar) are used by Windows itself but not documented for applications. Two further things are
    undocumented and are used only as follows:

        uxtheme.dll ordinals 133, 135, 136   dark drop-down and context menus; looked up at run time and only
                                             on Windows 10 build 18362 or later, else the menus stay light
        WM_UAHDRAWMENU, WM_UAHDRAWMENUITEM   menu bar painting; a Windows that does not send them leaves the
                                             menu bar light
 */

#include "scd_gui.h"
#include <uxtheme.h>

#define WM_UAHDRAWMENU 0x0091
#define WM_UAHDRAWMENUITEM 0x0092

typedef struct
{
    HMENU hmenu;                /* menu being drawn */
    HDC hdc;                    /* device context to draw into */
    DWORD flags;                /* menu flags */
} UahMenu;

typedef struct
{
    DRAWITEMSTRUCT dis;         /* item rectangle and state */
    UahMenu um;                 /* menu and device context */
    int position;               /* first member of the item record that follows: the index of the item */
} UahDrawItem;

#define SUB_TAB 1
#define SUB_STATUS 2
#define SUB_HEADER 3
#define SUB_FRAME 4
#define SUB_DIALOG 5
#define SUB_GROUP 6

#define DK_BACK RGB(0x1E, 0x1E, 0x1E)
#define DK_PANEL RGB(0x25, 0x25, 0x26)
#define DK_CHROME RGB(0x2D, 0x2D, 0x30)
#define DK_HOT RGB(0x3E, 0x3E, 0x42)
#define DK_DOWN RGB(0x55, 0x55, 0x5A)
#define DK_BORDER RGB(0x46, 0x46, 0x4A)
#define DK_TEXT RGB(0xD4, 0xD4, 0xD4)
#define DK_DIM RGB(0x80, 0x80, 0x80)
#define DK_ACCENT RGB(0x4E, 0xA1, 0xE8)

static HIMAGELIST g_tb_light;
static HIMAGELIST g_tb_dark;
static HIMAGELIST g_tb_off;
static int g_app_dark;                  /* the application mode of uxtheme was set to dark */
static int g_hooked;                    /* the dark theme has been active in this session */
static HBRUSH g_br_panel;
static HBRUSH g_br_back;

static void fill(HDC dc, const RECT* r, COLORREF c)
{
    SetDCBrushColor(dc, c);
    FillRect(dc, r, (HBRUSH)GetStockObject(DC_BRUSH));
}

static void frame(HDC dc, const RECT* r, COLORREF c)
{
    SetDCBrushColor(dc, c);
    FrameRect(dc, r, (HBRUSH)GetStockObject(DC_BRUSH));
}

static void text(HDC dc, const wchar_t* s, RECT* r, COLORREF c, UINT format)
{
    SetBkMode(dc, TRANSPARENT);
    SetTextColor(dc, c);
    DrawTextW(dc, s, -1, r, format);
}

/* ----------------------------------------------------------------------- drop-down menus */

static void menu_mode(int dark)
{
    typedef int(WINAPI * SetModeFn)(int);
    typedef void(WINAPI * FlushFn)(void);
    typedef BOOL(WINAPI * AllowFn)(HWND, BOOL);
    typedef LONG(WINAPI * VersionFn)(OSVERSIONINFOW*);
    VersionFn version = (VersionFn)(void*)GetProcAddress(GetModuleHandleW(L"ntdll.dll"), "RtlGetVersion");
    OSVERSIONINFOW v;
    HMODULE ux;
    SetModeFn set_mode;
    FlushFn flush;
    AllowFn allow;
    /* a light session never touches the application mode */
    if (!dark && !g_app_dark)
    {
        return;
    }
    memset(&v, 0, sizeof(v));
    v.dwOSVersionInfoSize = sizeof(v);
    if (!version || version(&v) != 0 || v.dwMajorVersion < 10 || v.dwBuildNumber < 18362)
    {
        return;
    }
    ux = GetModuleHandleW(L"uxtheme.dll");
    if (!ux)
    {
        return;
    }
    allow = (AllowFn)(void*)GetProcAddress(ux, MAKEINTRESOURCEA(133));
    set_mode = (SetModeFn)(void*)GetProcAddress(ux, MAKEINTRESOURCEA(135));
    flush = (FlushFn)(void*)GetProcAddress(ux, MAKEINTRESOURCEA(136));
    if (!set_mode || !flush)
    {
        return;
    }
    /* 0 is the mode a program starts in, 2 forces dark */
    set_mode(dark ? 2 : 0);
    if (allow)
    {
        allow(A.hwnd, dark ? TRUE : FALSE);
    }
    flush();
    g_app_dark = dark;
}

/* --------------------------------------------------------------------------------- menu bar */

static void menubar_line(HWND h)
{
    /* the line Windows draws between the menu bar and the client area */
    MENUBARINFO mbi;
    RECT win;
    RECT cli;
    RECT line;
    POINT p = {0, 0};
    HDC dc;
    memset(&mbi, 0, sizeof(mbi));
    mbi.cbSize = sizeof(mbi);
    if (!GetMenuBarInfo(h, OBJID_MENU, 0, &mbi))
    {
        return;
    }
    GetClientRect(h, &cli);
    ClientToScreen(h, &p);
    GetWindowRect(h, &win);
    line.left = p.x - win.left;
    line.right = line.left + cli.right;
    line.bottom = p.y - win.top;
    line.top = line.bottom - 1;
    dc = GetWindowDC(h);
    fill(dc, &line, DK_CHROME);
    ReleaseDC(h, dc);
}

int dark_main_message(HWND h, UINT m, WPARAM wp, LPARAM lp, LRESULT* res)
{
    if (!A.dark)
    {
        return 0;
    }
    if (m == WM_UAHDRAWMENU)
    {
        UahMenu* u = (UahMenu*)lp;
        MENUBARINFO mbi;
        RECT win;
        RECT r;
        memset(&mbi, 0, sizeof(mbi));
        mbi.cbSize = sizeof(mbi);
        if (!GetMenuBarInfo(h, OBJID_MENU, 0, &mbi))
        {
            return 0;
        }
        GetWindowRect(h, &win);
        r = mbi.rcBar;
        OffsetRect(&r, -win.left, -win.top);
        fill(u->hdc, &r, DK_CHROME);
        *res = TRUE;
        return 1;
    }
    if (m == WM_UAHDRAWMENUITEM)
    {
        UahDrawItem* u = (UahDrawItem*)lp;
        wchar_t s[64];
        UINT st = u->dis.itemState;
        UINT format = DT_CENTER | DT_VCENTER | DT_SINGLELINE;
        RECT r = u->dis.rcItem;
        s[0] = 0;
        GetMenuStringW(u->um.hmenu, (UINT)u->position, s, 64, MF_BYPOSITION);
        if (st & ODS_NOACCEL)
        {
            format |= DT_HIDEPREFIX;
        }
        fill(u->um.hdc, &r, (st & ODS_SELECTED) ? DK_DOWN : (st & ODS_HOTLIGHT) ? DK_HOT : DK_CHROME);
        text(u->um.hdc, s, &r, (st & (ODS_GRAYED | ODS_DISABLED | ODS_INACTIVE)) ? DK_DIM : DK_TEXT, format);
        *res = TRUE;
        return 1;
    }
    if (m == WM_NCPAINT || m == WM_NCACTIVATE)
    {
        *res = DefWindowProcW(h, m, wp, lp);
        menubar_line(h);
        return 1;
    }
    if (m == WM_ERASEBKGND)
    {
        RECT r;
        GetClientRect(h, &r);
        fill((HDC)wp, &r, DK_PANEL);
        *res = 1;
        return 1;
    }
    return 0;
}

/* ---------------------------------------------------------------------------------- toolbar */

/*
    builds the dark variant of the standard toolbar images: grey pixels (outlines, paper) have their
    lightness inverted, coloured pixels are brightened. Alpha is recovered by drawing each image on black
    and on white.

    src       image list of the light theme
    disabled  nonzero builds the disabled set (grey and faint)
    returns   new image list
 */
static HIMAGELIST images_variant(HIMAGELIST src, int disabled)
{
    int cx = 0;
    int cy = 0;
    int n = ImageList_GetImageCount(src);
    int i;
    HIMAGELIST out;
    BITMAPINFO bi;
    HDC dc;
    HBITMAP bmp[3];
    unsigned char* bits[3];
    ImageList_GetIconSize(src, &cx, &cy);
    out = ImageList_Create(cx, cy, ILC_COLOR32, n, 0);
    memset(&bi, 0, sizeof(bi));
    bi.bmiHeader.biSize = sizeof(bi.bmiHeader);
    bi.bmiHeader.biWidth = cx;
    bi.bmiHeader.biHeight = -cy;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    dc = CreateCompatibleDC(NULL);
    for (i = 0; i < 3; i++)
    {
        bmp[i] = CreateDIBSection(dc, &bi, DIB_RGB_COLORS, (void**)&bits[i], NULL, 0);
    }
    for (i = 0; i < n; i++)
    {
        HGDIOBJ old;
        RECT r = {0, 0, 0, 0};
        int k;
        int p;
        r.right = cx;
        r.bottom = cy;
        for (k = 0; k < 2; k++)
        {
            old = SelectObject(dc, bmp[k]);
            fill(dc, &r, k ? RGB(255, 255, 255) : RGB(0, 0, 0));
            ImageList_Draw(src, i, dc, 0, 0, ILD_TRANSPARENT);
            SelectObject(dc, old);
        }
        GdiFlush();
        for (p = 0; p < cx * cy; p++)
        {
            const unsigned char* b = bits[0] + p * 4;
            const unsigned char* w = bits[1] + p * 4;
            unsigned char* o = bits[2] + p * 4;
            int a = 255 - (w[1] - b[1]);
            int c[3];
            int lo;
            int hi;
            if (a <= 0)
            {
                o[0] = o[1] = o[2] = o[3] = 0;
                continue;
            }
            a = a > 255 ? 255 : a;
            for (k = 0; k < 3; k++)
            {
                c[k] = b[k] * 255 / a;
                c[k] = c[k] > 255 ? 255 : c[k];
            }
            lo = c[0] < c[1] ? (c[0] < c[2] ? c[0] : c[2]) : (c[1] < c[2] ? c[1] : c[2]);
            hi = c[0] > c[1] ? (c[0] > c[2] ? c[0] : c[2]) : (c[1] > c[2] ? c[1] : c[2]);
            if (hi - lo < 48)
            {
                int v = 224 - (c[0] + c[1] + c[2]) / 3 * 176 / 255;
                c[0] = c[1] = c[2] = v;
            }
            else
            {
                for (k = 0; k < 3; k++)
                {
                    c[k] += (255 - c[k]) / 4;
                }
            }
            if (disabled)
            {
                int v = (c[0] + c[1] + c[2]) / 3;
                c[0] = c[1] = c[2] = v;
                a = a * 2 / 5;
            }
            o[0] = (unsigned char)c[0];
            o[1] = (unsigned char)c[1];
            o[2] = (unsigned char)c[2];
            o[3] = (unsigned char)a;
        }
        ImageList_Add(out, bmp[2], NULL);
    }
    for (i = 0; i < 3; i++)
    {
        DeleteObject(bmp[i]);
    }
    DeleteDC(dc);
    return out;
}

static void toolbar_images(void)
{
    /* without a theme the control does not cross-fade hover states over what custom draw paints */
    SetWindowTheme(A.tb, A.dark ? L"" : NULL, A.dark ? L"" : NULL);
    if (!g_tb_light)
    {
        g_tb_light = (HIMAGELIST)SendMessageW(A.tb, TB_GETIMAGELIST, 0, 0);
    }
    if (!g_tb_light)
    {
        return;
    }
    if (A.dark && !g_tb_dark)
    {
        g_tb_dark = images_variant(g_tb_light, 0);
        g_tb_off = images_variant(g_tb_light, 1);
    }
    SendMessageW(A.tb, TB_SETIMAGELIST, 0, (LPARAM)(A.dark ? g_tb_dark : g_tb_light));
    SendMessageW(A.tb, TB_SETDISABLEDIMAGELIST, 0, (LPARAM)(A.dark ? g_tb_off : NULL));
}

LRESULT dark_toolbar_draw(NMTBCUSTOMDRAW* cd)
{
    HDC dc = cd->nmcd.hdc;
    RECT r;
    if (!A.dark)
    {
        return CDRF_DODEFAULT;
    }
    GetClientRect(A.tb, &r);
    if (cd->nmcd.dwDrawStage == CDDS_PREERASE)
    {
        fill(dc, &r, DK_CHROME);
        return CDRF_SKIPDEFAULT;
    }
    if (cd->nmcd.dwDrawStage == CDDS_PREPAINT)
    {
        fill(dc, &r, DK_CHROME);
        return CDRF_NOTIFYITEMDRAW | CDRF_NOTIFYPOSTPAINT;
    }
    if (cd->nmcd.dwDrawStage == CDDS_ITEMPREPAINT)
    {
        int id = (int)cd->nmcd.dwItemSpec;
        int enabled = (SendMessageW(A.tb, TB_GETSTATE, (WPARAM)id, 0) & TBSTATE_ENABLED) != 0;
        int down = (cd->nmcd.uItemState & (CDIS_SELECTED | CDIS_CHECKED)) != 0;
        int hot = (cd->nmcd.uItemState & CDIS_HOT) != 0;
        TBBUTTONINFOW bi;
        RECT b = cd->nmcd.rc;
        memset(&bi, 0, sizeof(bi));
        bi.cbSize = sizeof(bi);
        bi.dwMask = TBIF_IMAGE;
        SendMessageW(A.tb, TB_GETBUTTONINFOW, (WPARAM)id, (LPARAM)&bi);
        fill(dc, &b, DK_CHROME);
        if (enabled && (down || hot))
        {
            fill(dc, &b, down ? DK_DOWN : DK_HOT);
            frame(dc, &b, down ? DK_ACCENT : DK_BORDER);
        }
        if (bi.iImage >= 0)
        {
            HIMAGELIST il = enabled ? g_tb_dark : g_tb_off;
            int cx = 0;
            int cy = 0;
            ImageList_GetIconSize(il, &cx, &cy);
            ImageList_Draw(il, bi.iImage, dc, (b.left + b.right - cx) / 2, (b.top + b.bottom - cy) / 2, ILD_TRANSPARENT);
        }
        else
        {
            wchar_t s[64];
            HGDIOBJ old = SelectObject(dc, (HFONT)SendMessageW(A.tb, WM_GETFONT, 0, 0));
            s[0] = 0;
            SendMessageW(A.tb, TB_GETBUTTONTEXTW, (WPARAM)id, (LPARAM)s);
            text(dc, s, &b, enabled ? DK_TEXT : DK_DIM, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
            SelectObject(dc, old);
        }
        return CDRF_SKIPDEFAULT;
    }
    if (cd->nmcd.dwDrawStage == CDDS_POSTPAINT)
    {
        int n = (int)SendMessageW(A.tb, TB_BUTTONCOUNT, 0, 0);
        int i;
        for (i = 0; i < n; i++)
        {
            TBBUTTON b;
            RECT s;
            if (SendMessageW(A.tb, TB_GETBUTTON, (WPARAM)i, (LPARAM)&b) && (b.fsStyle & BTNS_SEP) &&
                SendMessageW(A.tb, TB_GETITEMRECT, (WPARAM)i, (LPARAM)&s))
            {
                fill(dc, &s, DK_CHROME);
                s.left = (s.left + s.right) / 2;
                s.right = s.left + 1;
                InflateRect(&s, 0, -dp(3));
                fill(dc, &s, DK_BORDER);
            }
        }
    }
    return CDRF_DODEFAULT;
}

/* ------------------------------------------------------------------- own painting: common */

typedef void (*PaintFn)(HWND h, HDC dc, const RECT* rc, int hot);

/* paints through a memory bitmap */
static void buffered(HWND h, HDC target, PaintFn paint, int hot)
{
    PAINTSTRUCT ps;
    HDC dc = target ? target : BeginPaint(h, &ps);
    RECT rc;
    HDC mem;
    HBITMAP bmp;
    HGDIOBJ old;
    HGDIOBJ oldf;
    HFONT font = (HFONT)SendMessageW(h, WM_GETFONT, 0, 0);
    GetClientRect(h, &rc);
    mem = CreateCompatibleDC(dc);
    bmp = CreateCompatibleBitmap(dc, rc.right ? rc.right : 1, rc.bottom ? rc.bottom : 1);
    old = SelectObject(mem, bmp);
    oldf = SelectObject(mem, font ? font : A.ui_font);
    paint(h, mem, &rc, hot);
    BitBlt(dc, 0, 0, rc.right, rc.bottom, mem, 0, 0, SRCCOPY);
    SelectObject(mem, oldf);
    SelectObject(mem, old);
    DeleteObject(bmp);
    DeleteDC(mem);
    if (!target)
    {
        EndPaint(h, &ps);
    }
}

/* ------------------------------------------------------------------------------------- tabs */

static void tab_paint(HWND h, HDC dc, const RECT* rc, int hot)
{
    int n = (int)SendMessageW(h, TCM_GETITEMCOUNT, 0, 0);
    int sel = (int)SendMessageW(h, TCM_GETCURSEL, 0, 0);
    int i;
    int strip = 0;
    RECT r;
    fill(dc, rc, DK_PANEL);
    for (i = 0; i < n; i++)
    {
        TCITEMW it;
        wchar_t s[80];
        if (!SendMessageW(h, TCM_GETITEMRECT, (WPARAM)i, (LPARAM)&r))
        {
            continue;
        }
        strip = r.bottom > strip ? r.bottom : strip;
        s[0] = 0;
        memset(&it, 0, sizeof(it));
        it.mask = TCIF_TEXT;
        it.pszText = s;
        it.cchTextMax = 80;
        SendMessageW(h, TCM_GETITEMW, (WPARAM)i, (LPARAM)&it);
        if (i == sel)
        {
            RECT a;
            InflateRect(&r, dp(1), dp(1));
            fill(dc, &r, DK_BACK);
            a = r;
            a.bottom = a.top + dp(2);
            fill(dc, &a, DK_ACCENT);
        }
        else
        {
            fill(dc, &r, i == hot ? DK_HOT : DK_CHROME);
        }
        text(dc, s, &r, i == sel || i == hot ? RGB(0xFF, 0xFF, 0xFF) : DK_TEXT, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
    }
    r = *rc;
    r.top = strip;
    frame(dc, &r, DK_BORDER);
}

/* ------------------------------------------------------------------------------ list header */

static void header_paint(HWND h, HDC dc, const RECT* rc, int hot)
{
    int n = (int)SendMessageW(h, HDM_GETITEMCOUNT, 0, 0);
    int i;
    RECT bottom = *rc;
    fill(dc, rc, DK_CHROME);
    for (i = 0; i < n; i++)
    {
        HDITEMW it;
        wchar_t s[80];
        RECT r;
        RECT line;
        UINT format = DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX;
        if (!SendMessageW(h, HDM_GETITEMRECT, (WPARAM)i, (LPARAM)&r))
        {
            continue;
        }
        s[0] = 0;
        memset(&it, 0, sizeof(it));
        it.mask = HDI_TEXT | HDI_FORMAT;
        it.pszText = s;
        it.cchTextMax = 80;
        SendMessageW(h, HDM_GETITEMW, (WPARAM)i, (LPARAM)&it);
        if (i == hot)
        {
            fill(dc, &r, (GetKeyState(VK_LBUTTON) < 0) ? DK_DOWN : DK_HOT);
        }
        line = r;
        line.left = line.right - 1;
        fill(dc, &line, DK_BORDER);
        r.left += dp(6);
        r.right -= dp(6);
        format |= (it.fmt & HDF_JUSTIFYMASK) == HDF_RIGHT ? DT_RIGHT : (it.fmt & HDF_JUSTIFYMASK) == HDF_CENTER ? DT_CENTER : DT_LEFT;
        text(dc, s, &r, DK_TEXT, format);
    }
    bottom.top = bottom.bottom - 1;
    fill(dc, &bottom, DK_BORDER);
}

/* ------------------------------------------------------------------------------- status bar */

static void status_paint(HWND h, HDC dc, const RECT* rc, int hot)
{
    int n = (int)SendMessageW(h, SB_GETPARTS, 0, 0);
    int i;
    RECT top = *rc;
    (void)hot;
    fill(dc, rc, DK_CHROME);
    for (i = 0; i < n; i++)
    {
        RECT r;
        DWORD info;
        if (!SendMessageW(h, SB_GETRECT, (WPARAM)i, (LPARAM)&r))
        {
            continue;
        }
        if (i)
        {
            RECT line = r;
            line.right = line.left + 1;
            fill(dc, &line, DK_BORDER);
        }
        r.left += dp(3);
        info = (DWORD)SendMessageW(h, SB_GETTEXTLENGTHW, (WPARAM)i, 0);
        if (HIWORD(info) & SBT_OWNERDRAW)
        {
            /* the same request the control makes: the window draws its own part */
            DRAWITEMSTRUCT d;
            int saved = SaveDC(dc);
            memset(&d, 0, sizeof(d));
            d.CtlID = ID_CTL_STATUS;
            d.itemID = (UINT)i;
            d.hwndItem = h;
            d.hDC = dc;
            d.rcItem = r;
            SendMessageW(GetParent(h), WM_DRAWITEM, ID_CTL_STATUS, (LPARAM)&d);
            RestoreDC(dc, saved);
        }
        else
        {
            wchar_t s[600];
            s[0] = 0;
            if (LOWORD(info) < 600)
            {
                SendMessageW(h, SB_GETTEXTW, (WPARAM)i, (LPARAM)s);
            }
            text(dc, s, &r, DK_TEXT, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
        }
    }
    top.bottom = top.top + 1;
    fill(dc, &top, DK_BORDER);
    if (!IsZoomed(GetParent(h)))
    {
        /* size grip: three rows of dots in the corner */
        int d = dp(2);
        int x;
        int y;
        for (y = 0; y < 3; y++)
        {
            for (x = 2 - y; x < 3; x++)
            {
                RECT g;
                g.right = rc->right - dp(2) - (2 - x) * d * 2;
                g.bottom = rc->bottom - dp(2) - (2 - y) * d * 2;
                g.left = g.right - d;
                g.top = g.bottom - d;
                fill(dc, &g, DK_DIM);
            }
        }
    }
}

/* ---------------------------------------------------------------------------- the subclass */

static int item_at(HWND h, UINT_PTR kind, LPARAM lp)
{
    if (kind == SUB_TAB)
    {
        TCHITTESTINFO t;
        t.pt.x = (short)LOWORD(lp);
        t.pt.y = (short)HIWORD(lp);
        return (int)SendMessageW(h, TCM_HITTEST, 0, (LPARAM)&t);
    }
    else
    {
        HDHITTESTINFO t;
        t.pt.x = (short)LOWORD(lp);
        t.pt.y = (short)HIWORD(lp);
        return (int)SendMessageW(h, HDM_HITTEST, 0, (LPARAM)&t);
    }
}

/* ref holds the hot item of a tab control or header plus 1 */
static LRESULT CALLBACK paint_proc(HWND h, UINT m, WPARAM wp, LPARAM lp, UINT_PTR kind, DWORD_PTR ref)
{
    PaintFn paint = kind == SUB_TAB ? tab_paint : kind == SUB_STATUS ? status_paint : header_paint;
    if (m == WM_NCDESTROY)
    {
        RemoveWindowSubclass(h, paint_proc, kind);
    }
    else if (A.dark)
    {
        if (m == WM_PAINT || m == WM_PRINTCLIENT)
        {
            buffered(h, (HDC)wp, paint, (int)ref - 1);
            return 0;
        }
        if (m == WM_ERASEBKGND)
        {
            return 1;
        }
        if (kind != SUB_STATUS && (m == WM_MOUSEMOVE || m == WM_MOUSELEAVE))
        {
            int hot = m == WM_MOUSEMOVE ? item_at(h, kind, lp) : -1;
            if (hot != (int)ref - 1)
            {
                SetWindowSubclass(h, paint_proc, kind, (DWORD_PTR)(hot + 1));
                InvalidateRect(h, NULL, FALSE);
            }
            if (m == WM_MOUSEMOVE)
            {
                TRACKMOUSEEVENT t;
                t.cbSize = sizeof(t);
                t.dwFlags = TME_LEAVE;
                t.hwndTrack = h;
                t.dwHoverTime = 0;
                TrackMouseEvent(&t);
            }
        }
    }
    return DefSubclassProc(h, m, wp, lp);
}

/* the one pixel border of a control with WS_BORDER */
static LRESULT CALLBACK frame_proc(HWND h, UINT m, WPARAM wp, LPARAM lp, UINT_PTR kind, DWORD_PTR ref)
{
    (void)ref;
    if (m == WM_NCDESTROY)
    {
        RemoveWindowSubclass(h, frame_proc, kind);
    }
    else if (A.dark && m == WM_NCPAINT)
    {
        LRESULT res = DefSubclassProc(h, m, wp, lp);
        RECT r;
        POINT p = {0, 0};
        HDC dc = GetWindowDC(h);
        int edge;
        int i;
        GetWindowRect(h, &r);
        ClientToScreen(h, &p);
        edge = p.x - r.left;
        OffsetRect(&r, -r.left, -r.top);
        for (i = 0; i < edge && i < 3; i++)
        {
            frame(dc, &r, i ? DK_BACK : DK_BORDER);
            InflateRect(&r, -1, -1);
        }
        ReleaseDC(h, dc);
        return res;
    }
    return DefSubclassProc(h, m, wp, lp);
}

static void frame_hook(HWND h)
{
    if (GetWindowLongPtrW(h, GWL_STYLE) & WS_BORDER || GetWindowLongPtrW(h, GWL_EXSTYLE) & WS_EX_CLIENTEDGE)
    {
        SetWindowSubclass(h, frame_proc, SUB_FRAME, 0);
    }
}

static void tooltip_theme(HWND owner, UINT msg)
{
    HWND tip = (HWND)SendMessageW(owner, msg, 0, 0);
    if (tip)
    {
        SetWindowTheme(tip, A.dark ? L"DarkMode_Explorer" : NULL, NULL);
    }
}

void dark_popup_theme(HWND list)
{
    if (!A.dark && !g_hooked)
    {
        return;
    }
    SetWindowTheme(list, A.dark ? L"DarkMode_Explorer" : NULL, NULL);
    frame_hook(list);
    SetWindowPos(list, NULL, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
}

/*
    applies the current theme to the main window controls; does nothing in a session that was never dark
 */
void dark_apply(void)
{
    HWND lists[4];
    HWND boxes[6];
    int i;
    lists[0] = A.oplist;
    lists[1] = A.clist;
    lists[2] = A.problems;
    lists[3] = A.bytes_list;
    boxes[0] = A.tree;
    boxes[1] = A.opfilter;
    boxes[2] = A.opdoc;
    boxes[3] = A.cfilter;
    boxes[4] = A.output;
    boxes[5] = A.bytes_hex;
    if (!A.dark && !g_hooked)
    {
        return;
    }
    g_hooked = 1;
    menu_mode(A.dark);
    SetWindowSubclass(A.tabl, paint_proc, SUB_TAB, 0);
    SetWindowSubclass(A.tabb, paint_proc, SUB_TAB, 0);
    SetWindowSubclass(A.status, paint_proc, SUB_STATUS, 0);
    for (i = 0; i < 4; i++)
    {
        HWND hd = (HWND)SendMessageW(lists[i], LVM_GETHEADER, 0, 0);
        if (hd)
        {
            SetWindowSubclass(hd, paint_proc, SUB_HEADER, 0);
        }
        frame_hook(lists[i]);
        tooltip_theme(lists[i], LVM_GETTOOLTIPS);
    }
    for (i = 0; i < 6; i++)
    {
        frame_hook(boxes[i]);
    }
    SetWindowTheme(A.bytes_hex, A.dark ? L"DarkMode_Explorer" : NULL, NULL);
    {
        COMBOBOXINFO ci;
        ci.cbSize = sizeof(ci);
        if (GetComboBoxInfo(A.cgroup, &ci) && ci.hwndList)
        {
            dark_popup_theme(ci.hwndList);
        }
    }
    tooltip_theme(A.tree, TVM_GETTOOLTIPS);
    tooltip_theme(A.tb, TB_GETTOOLTIPS);
    toolbar_images();
    if (A.find_dlg)
    {
        dark_dialog(A.find_dlg);
    }
    DrawMenuBar(A.hwnd);
    RedrawWindow(A.hwnd, NULL, NULL, RDW_INVALIDATE | RDW_ERASE | RDW_FRAME | RDW_ALLCHILDREN);
}

/* ---------------------------------------------------------------------------------- dialogs */

/* a group box: only its lines and label are drawn, the buttons inside it are its siblings */
static LRESULT CALLBACK group_proc(HWND h, UINT m, WPARAM wp, LPARAM lp, UINT_PTR kind, DWORD_PTR ref)
{
    (void)ref;
    if (m == WM_NCDESTROY)
    {
        RemoveWindowSubclass(h, group_proc, kind);
    }
    else if (A.dark && m == WM_PAINT)
    {
        PAINTSTRUCT ps;
        HDC dc = BeginPaint(h, &ps);
        HGDIOBJ old = SelectObject(dc, (HFONT)SendMessageW(h, WM_GETFONT, 0, 0));
        TEXTMETRICW tm;
        RECT r;
        RECT label;
        wchar_t s[100];
        GetClientRect(h, &r);
        GetTextMetricsW(dc, &tm);
        label = r;
        r.top += tm.tmHeight / 2;
        frame(dc, &r, DK_BORDER);
        s[0] = 0;
        GetWindowTextW(h, s, 100);
        label.left += dp(6);
        DrawTextW(dc, s, -1, &label, DT_CALCRECT | DT_SINGLELINE);
        SetBkColor(dc, DK_PANEL);
        SetBkMode(dc, OPAQUE);
        SetTextColor(dc, DK_TEXT);
        DrawTextW(dc, s, -1, &label, DT_LEFT | DT_SINGLELINE);
        SelectObject(dc, old);
        EndPaint(h, &ps);
        return 0;
    }
    return DefSubclassProc(h, m, wp, lp);
}

static int button_kind(HWND h)
{
    wchar_t cls[16];
    LONG_PTR t;
    GetClassNameW(h, cls, 16);
    if (_wcsicmp(cls, L"Button"))
    {
        return -1;
    }
    t = GetWindowLongPtrW(h, GWL_STYLE) & BS_TYPEMASK;
    if (t == BS_CHECKBOX || t == BS_AUTOCHECKBOX || t == BS_3STATE || t == BS_AUTO3STATE)
    {
        return 1;
    }
    if (t == BS_RADIOBUTTON || t == BS_AUTORADIOBUTTON)
    {
        return 2;
    }
    return t == BS_GROUPBOX ? 3 : 0;
}

/* check boxes and radio buttons: the themed ones draw their label black */
static void check_draw(NMCUSTOMDRAW* cd, int kind)
{
    HWND h = cd->hdr.hwndFrom;
    HDC dc = cd->hdc;
    RECT r = cd->rc;
    RECT box;
    RECT label;
    wchar_t s[200];
    int side = GetSystemMetrics(SM_CXMENUCHECK) - 2;
    int on = SendMessageW(h, BM_GETCHECK, 0, 0) == BST_CHECKED;
    int enabled = IsWindowEnabled(h);
    HGDIOBJ old = SelectObject(dc, (HFONT)SendMessageW(h, WM_GETFONT, 0, 0));
    fill(dc, &r, DK_PANEL);
    box.left = r.left;
    box.top = (r.top + r.bottom - side) / 2;
    box.right = box.left + side;
    box.bottom = box.top + side;
    if (kind == 2)
    {
        HGDIOBJ ob = SelectObject(dc, GetStockObject(DC_BRUSH));
        HGDIOBJ op = SelectObject(dc, GetStockObject(DC_PEN));
        SetDCPenColor(dc, DK_DIM);
        SetDCBrushColor(dc, DK_BACK);
        Ellipse(dc, box.left, box.top, box.right, box.bottom);
        if (on)
        {
            SetDCPenColor(dc, DK_ACCENT);
            SetDCBrushColor(dc, DK_ACCENT);
            Ellipse(dc, box.left + side / 4, box.top + side / 4, box.right - side / 4, box.bottom - side / 4);
        }
        SelectObject(dc, op);
        SelectObject(dc, ob);
    }
    else
    {
        fill(dc, &box, DK_BACK);
        frame(dc, &box, on ? DK_ACCENT : DK_DIM);
        if (on)
        {
            HPEN pen = CreatePen(PS_SOLID, side / 8 + 1, DK_ACCENT);
            HGDIOBJ op = SelectObject(dc, pen);
            MoveToEx(dc, box.left + side / 5, box.top + side / 2, NULL);
            LineTo(dc, box.left + side * 2 / 5, box.top + side * 7 / 10);
            LineTo(dc, box.left + side * 4 / 5, box.top + side * 3 / 10);
            SelectObject(dc, op);
            DeleteObject(pen);
        }
    }
    s[0] = 0;
    GetWindowTextW(h, s, 200);
    label = r;
    label.left = box.right + side / 2;
    text(dc, s, &label, enabled ? DK_TEXT : DK_DIM, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
    if ((cd->uItemState & CDIS_FOCUS) && !(SendMessageW(h, WM_QUERYUISTATE, 0, 0) & UISF_HIDEFOCUS))
    {
        RECT f = label;
        DrawTextW(dc, s, -1, &f, DT_CALCRECT | DT_SINGLELINE);
        OffsetRect(&f, 0, (r.top + r.bottom - f.bottom - f.top) / 2);
        frame(dc, &f, DK_DIM);
    }
    SelectObject(dc, old);
}

static BOOL CALLBACK dialog_child(HWND h, LPARAM lp)
{
    wchar_t cls[32];
    const wchar_t* th = A.dark ? L"DarkMode_Explorer" : NULL;
    int kind = button_kind(h);
    (void)lp;
    GetClassNameW(h, cls, 32);
    if (kind == 3)
    {
        SetWindowSubclass(h, group_proc, SUB_GROUP, 0);
    }
    else if (kind >= 0)
    {
        SetWindowTheme(h, th, NULL);
    }
    else if (!_wcsicmp(cls, L"Edit") || !_wcsicmp(cls, L"ListBox"))
    {
        SetWindowTheme(h, th, NULL);
        frame_hook(h);
    }
    else if (!_wcsicmp(cls, L"ComboBox"))
    {
        COMBOBOXINFO ci;
        SetWindowTheme(h, A.dark ? L"DarkMode_CFD" : NULL, NULL);
        ci.cbSize = sizeof(ci);
        if (GetComboBoxInfo(h, &ci) && ci.hwndList)
        {
            SetWindowTheme(ci.hwndList, th, NULL);
        }
    }
    else if (!_wcsicmp(cls, PROGRESS_CLASSW))
    {
        SetWindowTheme(h, A.dark ? L"" : NULL, A.dark ? L"" : NULL);
        SendMessageW(h, PBM_SETBKCOLOR, 0, (LPARAM)(A.dark ? DK_BACK : CLR_DEFAULT));
        SendMessageW(h, PBM_SETBARCOLOR, 0, (LPARAM)(A.dark ? DK_ACCENT : CLR_DEFAULT));
    }
    return TRUE;
}

static LRESULT CALLBACK dialog_proc(HWND h, UINT m, WPARAM wp, LPARAM lp, UINT_PTR kind, DWORD_PTR ref)
{
    (void)ref;
    if (m == WM_NCDESTROY)
    {
        RemoveWindowSubclass(h, dialog_proc, kind);
    }
    else if (A.dark)
    {
        if (m == WM_CTLCOLORDLG || m == WM_CTLCOLORSTATIC || m == WM_CTLCOLORBTN || m == WM_CTLCOLOREDIT || m == WM_CTLCOLORLISTBOX)
        {
            int field = m == WM_CTLCOLOREDIT || m == WM_CTLCOLORLISTBOX;
            SetTextColor((HDC)wp, DK_TEXT);
            SetBkColor((HDC)wp, field ? DK_BACK : DK_PANEL);
            return (LRESULT)(field ? g_br_back : g_br_panel);
        }
        if (m == WM_NOTIFY && ((NMHDR*)lp)->code == NM_CUSTOMDRAW)
        {
            NMCUSTOMDRAW* cd = (NMCUSTOMDRAW*)lp;
            int k = button_kind(cd->hdr.hwndFrom);
            if ((k == 1 || k == 2) && cd->dwDrawStage == CDDS_PREPAINT)
            {
                check_draw(cd, k);
                return CDRF_SKIPDEFAULT;
            }
        }
    }
    return DefSubclassProc(h, m, wp, lp);
}

/*
    themes a dialog and its controls; in the light theme a dialog that was never dark is left alone

    h  dialog window
 */
void dark_dialog(HWND h)
{
    BOOL dark = A.dark ? TRUE : FALSE;
    DWORD_PTR ref;
    if (!A.dark && !GetWindowSubclass(h, dialog_proc, SUB_DIALOG, &ref))
    {
        return;
    }
    if (!g_br_panel)
    {
        g_br_panel = CreateSolidBrush(DK_PANEL);
        g_br_back = CreateSolidBrush(DK_BACK);
    }
    SetWindowSubclass(h, dialog_proc, SUB_DIALOG, 0);
    DwmSetWindowAttribute(h, 20, &dark, sizeof(dark));
    EnumChildWindows(h, dialog_child, 0);
    RedrawWindow(h, NULL, NULL, RDW_INVALIDATE | RDW_ERASE | RDW_FRAME | RDW_ALLCHILDREN);
}
