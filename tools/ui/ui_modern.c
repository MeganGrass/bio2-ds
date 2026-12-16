/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  tools\ui\ui_modern.c
 */

/*
    Rounded shapes are drawn with the flat C interface of GDI+, which anti-aliases them; its few functions
    are declared here because the GDI+ headers are C++ only. Icons come from the Segoe Fluent Icons font of
    Windows 11, or Segoe MDL2 Assets on Windows 10, so no image resources are needed.
*/

#define WIN32_LEAN_AND_MEAN
#define _WIN32_WINNT 0x0A00

#pragma warning(push)
#pragma warning(disable : 4201 4204 4214)
#include <windows.h>
#include <windowsx.h>
#include <commctrl.h>
#include <dwmapi.h>
#include <uxtheme.h>
#pragma warning(pop)

#include <stdlib.h>
#include <string.h>

#include "ui_modern.h"

#pragma comment(lib, "gdiplus.lib")

/* ------------------------------------------------------------------------------------ GDI+ */

typedef struct
{
    UINT32 version;
    void* debug_callback;
    BOOL no_background_thread;
    BOOL no_external_codecs;
} GpStartup;

int __stdcall GdiplusStartup(ULONG_PTR* token, const GpStartup* input, void* output);
int __stdcall GdipCreateFromHDC(HDC dc, void** graphics);
int __stdcall GdipDeleteGraphics(void* graphics);
int __stdcall GdipSetSmoothingMode(void* graphics, int mode);
int __stdcall GdipSetPixelOffsetMode(void* graphics, int mode);
int __stdcall GdipCreatePath(int fill_mode, void** path);
int __stdcall GdipAddPathArc(void* path, float x, float y, float w, float h, float start, float sweep);
int __stdcall GdipClosePathFigure(void* path);
int __stdcall GdipDeletePath(void* path);
int __stdcall GdipCreateSolidFill(DWORD argb, void** brush);
int __stdcall GdipFillPath(void* graphics, void* brush, void* path);
int __stdcall GdipDeleteBrush(void* brush);
int __stdcall GdipCreatePen1(DWORD argb, float width, int unit, void** pen);
int __stdcall GdipDrawPath(void* graphics, void* pen, void* path);
int __stdcall GdipDeletePen(void* pen);

#define GP_SMOOTH_ANTIALIAS 4
#define GP_OFFSET_HALF 4
#define GP_UNIT_PIXEL 2

/* ----------------------------------------------------------------------------------- state */

#define BAR_MAX 24
#define SUB_COMBO 41
#define SUB_BUTTON 42

typedef struct
{
    const UiItem* items;
    int count;
    int vertical;
    int expanded;
    int hot;                    // item under the mouse, -1 for none
    int down;                   // item pressed, -1 for none
    int checked[BAR_MAX];
    int disabled[BAR_MAX];
    HWND tip;
    int tip_dark;               // the tooltip has the dark theme
} Bar;

static const wchar_t kBarClass[] = L"Bio2ToolBar";
static const wchar_t kBackProp[] = L"Bio2UiBack";

static const COLORREF kDark[UI_C_COUNT] = {
    RGB(24, 24, 24), RGB(30, 30, 30), RGB(42, 42, 44), RGB(55, 55, 58), RGB(72, 72, 77),
    RGB(54, 54, 57), RGB(212, 212, 212), RGB(125, 125, 128), RGB(78, 161, 232)};

static const COLORREF kLight[UI_C_COUNT] = {
    RGB(236, 236, 239), RGB(255, 255, 255), RGB(246, 246, 248), RGB(226, 228, 233), RGB(210, 213, 220),
    RGB(214, 214, 219), RGB(31, 31, 31), RGB(135, 135, 140), RGB(0, 95, 184)};

static int g_dark;
static int g_dpi = 96;
static HFONT g_icon_font;
static HFONT g_label_font;
static int g_font_dpi;

/* --------------------------------------------------------------------------------- drawing */

void ui_set_look(int dark, int dpi)
{
    g_dark = dark;
    g_dpi = dpi ? dpi : 96;
}

COLORREF ui_color(UiColor c)
{
    return g_dark ? kDark[c] : kLight[c];
}

int ui_px(int v)
{
    return MulDiv(v, g_dpi, 96);
}

static DWORD argb(COLORREF c)
{
    return 0xFF000000u | ((DWORD)GetRValue(c) << 16) | ((DWORD)GetGValue(c) << 8) | GetBValue(c);
}

static void gdiplus_start(void)
{
    static ULONG_PTR token;
    if (!token)
    {
        GpStartup in = {1, NULL, FALSE, FALSE};
        GdiplusStartup(&token, &in, NULL);
    }
}

void ui_round(HDC dc, const RECT* r, int radius, COLORREF fill, COLORREF line)
{
    void* g = NULL;
    void* path = NULL;
    void* brush = NULL;
    void* pen = NULL;
    float x = (float)r->left + 0.5f;
    float y = (float)r->top + 0.5f;
    float w = (float)(r->right - r->left) - 1.0f;
    float h = (float)(r->bottom - r->top) - 1.0f;
    float d = (float)(radius * 2);
    if (w <= 0 || h <= 0)
    {
        return;
    }
    d = d > w ? w : d;
    d = d > h ? h : d;
    d = d < 1 ? 1 : d;
    gdiplus_start();
    GdiFlush();
    if (GdipCreateFromHDC(dc, &g))
    {
        return;
    }
    GdipSetSmoothingMode(g, GP_SMOOTH_ANTIALIAS);
    GdipSetPixelOffsetMode(g, GP_OFFSET_HALF);
    GdipCreatePath(0, &path);
    GdipAddPathArc(path, x, y, d, d, 180, 90);
    GdipAddPathArc(path, x + w - d, y, d, d, 270, 90);
    GdipAddPathArc(path, x + w - d, y + h - d, d, d, 0, 90);
    GdipAddPathArc(path, x, y + h - d, d, d, 90, 90);
    GdipClosePathFigure(path);
    GdipCreateSolidFill(argb(fill), &brush);
    GdipFillPath(g, brush, path);
    GdipDeleteBrush(brush);
    GdipCreatePen1(argb(line), 1.0f, GP_UNIT_PIXEL, &pen);
    GdipDrawPath(g, pen, path);
    GdipDeletePen(pen);
    GdipDeletePath(path);
    GdipDeleteGraphics(g);
}

void ui_card(HDC dc, const RECT* r)
{
    ui_round(dc, r, ui_px(UI_RADIUS), ui_color(UI_C_CARD), ui_color(UI_C_BORDER));
}

void ui_round_window(HWND h, int popup)
{
    int pref = popup ? 3 : 2;   // DWMWCP_ROUNDSMALL, DWMWCP_ROUND
    DwmSetWindowAttribute(h, 33, &pref, sizeof(pref));
}

static void fill_rect(HDC dc, const RECT* r, COLORREF c)
{
    SetDCBrushColor(dc, c);
    FillRect(dc, r, (HBRUSH)GetStockObject(DC_BRUSH));
}

static void draw_text(HDC dc, HFONT font, const wchar_t* s, int n, RECT* r, COLORREF c, UINT format)
{
    HGDIOBJ old = SelectObject(dc, font);
    SetBkMode(dc, TRANSPARENT);
    SetTextColor(dc, c);
    DrawTextW(dc, s, n, r, format);
    SelectObject(dc, old);
}

/* a font of the given face, or NULL when Windows would substitute another */
static HFONT exact_font(const wchar_t* face, int height)
{
    HFONT f = CreateFontW(height, 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, face);
    HDC dc = GetDC(NULL);
    HGDIOBJ old = SelectObject(dc, f);
    wchar_t got[LF_FACESIZE] = L"";
    GetTextFaceW(dc, LF_FACESIZE, got);
    SelectObject(dc, old);
    ReleaseDC(NULL, dc);
    if (_wcsicmp(got, face))
    {
        DeleteObject(f);
        return NULL;
    }
    return f;
}

static void fonts(void)
{
    if (g_font_dpi == g_dpi)
    {
        return;
    }
    if (g_icon_font)
    {
        DeleteObject(g_icon_font);
        DeleteObject(g_label_font);
    }
    g_icon_font = exact_font(L"Segoe Fluent Icons", -ui_px(20));
    if (!g_icon_font)
    {
        g_icon_font = exact_font(L"Segoe MDL2 Assets", -ui_px(20));
    }
    g_label_font = CreateFontW(-ui_px(13), 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, L"Segoe UI");
    g_font_dpi = g_dpi;
}

/* paints through a memory bitmap, into the given device context of WM_PRINTCLIENT or a paint of its own */
static void buffered(HWND h, HDC target, void (*paint)(HWND, HDC, const RECT*, int), int arg)
{
    PAINTSTRUCT ps;
    HDC dc = target ? target : BeginPaint(h, &ps);
    RECT rc;
    HDC mem;
    HBITMAP bmp;
    HGDIOBJ old;
    GetClientRect(h, &rc);
    mem = CreateCompatibleDC(dc);
    bmp = CreateCompatibleBitmap(dc, rc.right ? rc.right : 1, rc.bottom ? rc.bottom : 1);
    old = SelectObject(mem, bmp);
    paint(h, mem, &rc, arg);
    BitBlt(dc, 0, 0, rc.right, rc.bottom, mem, 0, 0, SRCCOPY);
    SelectObject(mem, old);
    DeleteObject(bmp);
    DeleteDC(mem);
    if (!target)
    {
        EndPaint(h, &ps);
    }
}

static void track_leave(HWND h)
{
    TRACKMOUSEEVENT t;
    t.cbSize = sizeof(t);
    t.dwFlags = TME_LEAVE;
    t.hwndTrack = h;
    t.dwHoverTime = 0;
    TrackMouseEvent(&t);
}

/* ------------------------------------------------------------------- activity bar, toolbar */

static Bar* bar_of(HWND h)
{
    return (Bar*)GetWindowLongPtrW(h, GWLP_USERDATA);
}

static int bar_index(const Bar* b, int id)
{
    int i;
    for (i = 0; i < b->count; i++)
    {
        if (b->items[i].id == id && id)
        {
            return i;
        }
    }
    return -1;
}

/* width of one button of the toolbar widget */
static int pill_item_width(const Bar* b, int i, HDC dc)
{
    const UiItem* it = &b->items[i];
    SIZE sz = {0, 0};
    HGDIOBJ old;
    if (!it->id)
    {
        return ui_px(11);
    }
    if (!it->label)
    {
        return ui_px(36);
    }
    old = SelectObject(dc, g_label_font);
    GetTextExtentPoint32W(dc, it->label, (int)wcslen(it->label), &sz);
    SelectObject(dc, old);
    return sz.cx + ui_px(it->glyph ? 48 : 24);
}

/*
    rectangle of an item. The activity bar shrinks its rows when the window is too low for them; items
    marked bottom count up from the lower edge.
*/
static void bar_item_rect(HWND h, const Bar* b, int i, RECT* r)
{
    RECT c;
    int k;
    GetClientRect(h, &c);
    fonts();
    if (b->vertical)
    {
        int rows = 0;
        int seps = 0;
        int sep = ui_px(9);
        int edge = ui_px(6);
        int row = ui_px(48);
        int fit;
        int y;
        for (k = 0; k < b->count; k++)
        {
            rows += b->items[k].id != 0;
            seps += b->items[k].id == 0;
        }
        fit = rows ? (c.bottom - 2 * edge - seps * sep) / rows : row;
        row = fit < row ? (fit > ui_px(28) ? fit : ui_px(28)) : row;
        r->left = 0;
        r->right = c.right;
        if (b->items[i].bottom)
        {
            y = c.bottom - edge;
            for (k = b->count - 1; k >= i; k--)
            {
                y -= b->items[k].id ? row : sep;
            }
        }
        else
        {
            y = edge;
            for (k = 0; k < i; k++)
            {
                y += b->items[k].id ? row : sep;
            }
        }
        r->top = y;
        r->bottom = y + (b->items[i].id ? row : sep);
    }
    else
    {
        HDC dc = GetDC(h);
        int x = ui_px(4);
        for (k = 0; k < i; k++)
        {
            x += pill_item_width(b, k, dc);
        }
        r->left = x;
        r->right = x + pill_item_width(b, i, dc);
        r->top = ui_px(4);
        r->bottom = c.bottom - ui_px(4);
        ReleaseDC(h, dc);
    }
}

static void bar_paint(HWND h, HDC dc, const RECT* rc, int unused)
{
    Bar* b = bar_of(h);
    int i;
    (void)unused;
    fonts();
    fill_rect(dc, rc, ui_color(UI_C_WINDOW));
    if (!b->vertical)
    {
        ui_round(dc, rc, ui_px(10), ui_color(UI_C_WIDGET), ui_color(UI_C_BORDER));
    }
    for (i = 0; i < b->count; i++)
    {
        const UiItem* it = &b->items[i];
        RECT r;
        RECT s;
        RECT t;
        COLORREF ink;
        int hot = b->hot == i && !b->disabled[i];
        int down = b->down == i && !b->disabled[i];
        bar_item_rect(h, b, i, &r);
        if (!it->id)
        {
            s = r;
            if (b->vertical)
            {
                s.top = (r.top + r.bottom) / 2;
                s.bottom = s.top + 1;
                InflateRect(&s, -ui_px(14), 0);
            }
            else
            {
                s.left = (r.left + r.right) / 2;
                s.right = s.left + 1;
                InflateRect(&s, 0, -ui_px(5));
            }
            fill_rect(dc, &s, ui_color(UI_C_BORDER));
            continue;
        }
        ink = b->disabled[i] ? ui_color(UI_C_DIM) : ui_color(UI_C_TEXT);
        if (b->vertical && !b->disabled[i] && !b->checked[i] && !hot && !down)
        {
            /* idle icons of the activity bar are quieter than the active and hovered ones */
            ink = g_dark ? RGB(160, 160, 164) : RGB(85, 85, 90);
        }
        if (hot || down)
        {
            s = r;
            if (b->vertical)
            {
                InflateRect(&s, -ui_px(6), -ui_px(2));
            }
            ui_round(dc, &s, ui_px(8), ui_color(down ? UI_C_DOWN : UI_C_HOT), ui_color(down ? UI_C_DOWN : UI_C_HOT));
        }
        if (b->vertical && b->checked[i])
        {
            s = r;
            s.right = r.left + ui_px(4);
            s.left = r.left + ui_px(1);
            InflateRect(&s, 0, -ui_px(10));
            ui_round(dc, &s, ui_px(2), ui_color(UI_C_ACCENT), ui_color(UI_C_ACCENT));
        }
        t = r;
        if (b->vertical)
        {
            t.right = ui_px(UI_RAIL_W);
        }
        else
        {
            t.left += ui_px(10);
            t.right = it->label ? t.left + ui_px(20) : r.right - ui_px(10);
        }
        if (it->glyph && g_icon_font)
        {
            draw_text(dc, g_icon_font, &it->glyph, 1, &t, ink, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX | DT_NOCLIP);
        }
        if (it->label && (!b->vertical || rc->right > ui_px(UI_RAIL_W + 8) || !g_icon_font))
        {
            t = r;
            t.left = b->vertical ? (g_icon_font ? ui_px(UI_RAIL_W) : ui_px(10)) : r.left + ui_px(it->glyph ? 36 : 12);
            draw_text(dc, g_label_font, it->label, -1, &t, ink, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX | (b->vertical ? 0 : DT_END_ELLIPSIS));
        }
    }
}

/* index of the enabled item under a point, or -1 */
static int bar_hit(HWND h, const Bar* b, int x, int y)
{
    POINT p;
    int i;
    p.x = x;
    p.y = y;
    for (i = 0; i < b->count; i++)
    {
        RECT r;
        bar_item_rect(h, b, i, &r);
        if (b->items[i].id && !b->disabled[i] && PtInRect(&r, p))
        {
            return i;
        }
    }
    return -1;
}

static void bar_tools(HWND h, Bar* b)
{
    int i;
    if (!b->tip)
    {
        return;
    }
    for (i = 0; i < b->count; i++)
    {
        TTTOOLINFOW t;
        if (!b->items[i].id || !b->items[i].tip)
        {
            continue;
        }
        memset(&t, 0, sizeof(t));
        t.cbSize = TTTOOLINFOW_V2_SIZE;
        t.uFlags = TTF_SUBCLASS;
        t.hwnd = h;
        t.uId = (UINT_PTR)i + 1;
        bar_item_rect(h, b, i, &t.rect);
        t.lpszText = (wchar_t*)b->items[i].tip;
        SendMessageW(b->tip, TTM_DELTOOLW, 0, (LPARAM)&t);
        SendMessageW(b->tip, TTM_ADDTOOLW, 0, (LPARAM)&t);
    }
}

static LRESULT CALLBACK bar_proc(HWND h, UINT m, WPARAM wp, LPARAM lp)
{
    Bar* b = bar_of(h);
    if (!b)
    {
        return DefWindowProcW(h, m, wp, lp);
    }
    switch (m)
    {
    case WM_PAINT:
    case WM_PRINTCLIENT:
        buffered(h, m == WM_PRINTCLIENT ? (HDC)wp : NULL, bar_paint, 0);
        return 0;
    case WM_ERASEBKGND:
        return 1;
    case WM_SIZE:
        bar_tools(h, b);
        InvalidateRect(h, NULL, FALSE);
        return 0;
    case WM_MOUSEMOVE:
    {
        int hot = bar_hit(h, b, GET_X_LPARAM(lp), GET_Y_LPARAM(lp));
        if (hot != b->hot)
        {
            if (b->tip_dark != g_dark)
            {
                b->tip_dark = g_dark;
                SetWindowTheme(b->tip, g_dark ? L"DarkMode_Explorer" : NULL, NULL);
            }
            b->hot = hot;
            InvalidateRect(h, NULL, FALSE);
        }
        track_leave(h);
        return 0;
    }
    case WM_MOUSELEAVE:
        b->hot = -1;
        InvalidateRect(h, NULL, FALSE);
        return 0;
    case WM_LBUTTONDOWN:
        b->down = bar_hit(h, b, GET_X_LPARAM(lp), GET_Y_LPARAM(lp));
        if (b->down >= 0)
        {
            SetCapture(h);
            InvalidateRect(h, NULL, FALSE);
        }
        return 0;
    case WM_LBUTTONUP:
    {
        int was = b->down;
        b->down = -1;
        if (GetCapture() == h)
        {
            ReleaseCapture();
        }
        InvalidateRect(h, NULL, FALSE);
        if (was >= 0 && bar_hit(h, b, GET_X_LPARAM(lp), GET_Y_LPARAM(lp)) == was)
        {
            SendMessageW(GetParent(h), WM_COMMAND, MAKEWPARAM(b->items[was].id, BN_CLICKED), (LPARAM)h);
        }
        return 0;
    }
    case WM_NCDESTROY:
        SetWindowLongPtrW(h, GWLP_USERDATA, 0);
        free(b);
        break;
    default:
        break;
    }
    return DefWindowProcW(h, m, wp, lp);
}

HWND ui_bar_create(HWND parent, HINSTANCE inst, int ctl_id, const UiItem* items, int count, int vertical)
{
    static int registered;
    Bar* b;
    HWND h;
    if (!registered)
    {
        WNDCLASSW wc;
        memset(&wc, 0, sizeof(wc));
        wc.lpfnWndProc = bar_proc;
        wc.hInstance = inst;
        wc.hCursor = LoadCursorW(NULL, MAKEINTRESOURCEW(32512));
        wc.lpszClassName = kBarClass;
        registered = RegisterClassW(&wc) != 0;
    }
    b = (Bar*)calloc(1, sizeof(Bar));
    if (!b)
    {
        return NULL;
    }
    b->items = items;
    b->count = count > BAR_MAX ? BAR_MAX : count;
    b->vertical = vertical;
    b->hot = -1;
    b->down = -1;
    h = CreateWindowExW(0, kBarClass, NULL, WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS, 0, 0, 0, 0, parent, (HMENU)(INT_PTR)ctl_id, inst,
                        NULL);
    if (!h)
    {
        free(b);
        return NULL;
    }
    SetWindowLongPtrW(h, GWLP_USERDATA, (LONG_PTR)b);
    b->tip = CreateWindowExW(WS_EX_TOPMOST, TOOLTIPS_CLASSW, NULL, WS_POPUP | TTS_ALWAYSTIP | TTS_NOANIMATE | TTS_NOFADE | TTS_NOPREFIX, 0, 0, 0, 0, h, NULL, inst,
                             NULL);
    return h;
}

void ui_bar_enable(HWND h, int id, int on)
{
    Bar* b = h ? bar_of(h) : NULL;
    int i = b ? bar_index(b, id) : -1;
    if (i >= 0 && b->disabled[i] != !on)
    {
        b->disabled[i] = !on;
        InvalidateRect(h, NULL, FALSE);
    }
}

void ui_bar_check(HWND h, int id, int on)
{
    Bar* b = h ? bar_of(h) : NULL;
    int i = b ? bar_index(b, id) : -1;
    if (i >= 0 && b->checked[i] != !!on)
    {
        b->checked[i] = !!on;
        InvalidateRect(h, NULL, FALSE);
    }
}

void ui_bar_expand(HWND h, int expanded)
{
    Bar* b = h ? bar_of(h) : NULL;
    if (b)
    {
        b->expanded = expanded;
        if (b->tip)
        {
            SendMessageW(b->tip, TTM_POP, 0, 0);
        }
        InvalidateRect(h, NULL, FALSE);
    }
}

/*
    Puts an owned popup over the client area that shows the present picture, so that what is painted under it is
    not seen. Returns NULL when there is nothing to cover or the popup cannot be shown.
*/
static HWND cover_raise(HWND window)
{
    RECT c;
    POINT at = {0, 0};
    POINT zero = {0, 0};
    SIZE size;
    HDC src;
    HDC mem;
    HBITMAP bmp;
    HGDIOBJ old;
    HWND cover;
    HWND above;
    BOOL off = TRUE;
    BOOL ok;
    UINT flags = SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOOWNERZORDER | SWP_SHOWWINDOW;
    if (!IsWindowVisible(window) || IsIconic(window))
    {
        return NULL;
    }
    GetClientRect(window, &c);
    ClientToScreen(window, &at);
    size.cx = c.right;
    size.cy = c.bottom;
    if (size.cx <= 0 || size.cy <= 0)
    {
        return NULL;
    }
    cover = CreateWindowExW(WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW, L"STATIC", NULL,
                            WS_POPUP, at.x, at.y, size.cx, size.cy, window, NULL, NULL, NULL);
    if (!cover)
    {
        return NULL;
    }
    DwmSetWindowAttribute(cover, 3, &off, sizeof(off));     /* no show or hide animation */
    src = GetDCEx(window, NULL, DCX_CACHE);                 /* not clipped: the children are wanted */
    mem = CreateCompatibleDC(src);
    bmp = CreateCompatibleBitmap(src, size.cx, size.cy);
    old = SelectObject(mem, bmp);
    ok = BitBlt(mem, 0, 0, size.cx, size.cy, src, 0, 0, SRCCOPY)
         && UpdateLayeredWindow(cover, NULL, &at, &size, mem, &zero, 0, NULL, ULW_OPAQUE);
    SelectObject(mem, old);
    DeleteObject(bmp);
    DeleteDC(mem);
    ReleaseDC(window, src);
    if (ok)
    {
        if (!IsZoomed(window))
        {
            /* rounded bottom corners like the window's; the top of the region lies above the popup */
            int d = ui_px(16);
            SetWindowRgn(cover, CreateRoundRectRgn(0, -d, size.cx + 1, size.cy + 1, d, d), FALSE);
        }
        /* directly above the window, so that other programs and the tool's own popups stay above */
        above = GetWindow(window, GW_HWNDPREV);
        if (above == cover)
        {
            flags |= SWP_NOZORDER;
        }
        if (!above || (GetWindowLongPtrW(above, GWL_EXSTYLE) & WS_EX_TOPMOST)
            || !SetWindowPos(cover, above, 0, 0, 0, 0, flags))
        {
            SetWindowPos(cover, HWND_TOP, 0, 0, 0, 0, flags);
        }
        ok = IsWindowVisible(cover);
    }
    if (!ok)
    {
        DestroyWindow(cover);
        return NULL;
    }
    /* gives the compositor two frames to take up the popup before anything under it changes */
    GdiFlush();
    DwmFlush();
    DwmFlush();
    return cover;
}

void ui_relayout(HWND window)
{
    static int busy;
    HWND cover = busy ? NULL : cover_raise(window);
    busy++;
    SendMessageW(window, UI_WM_RELAYOUT, 0, 0);
    if (IsWindowVisible(window))
    {
        RedrawWindow(window, NULL, NULL, RDW_INVALIDATE | RDW_ERASE | RDW_FRAME | RDW_ALLCHILDREN | RDW_UPDATENOW);
        /* what the first pass invalidated while it painted */
        RedrawWindow(window, NULL, NULL, RDW_ALLCHILDREN | RDW_UPDATENOW);
    }
    if (cover)
    {
        GdiFlush();
        DwmFlush();
        DwmFlush();
        DestroyWindow(cover);
    }
    busy--;
}

int ui_bar_width(HWND h)
{
    Bar* b = h ? bar_of(h) : NULL;
    int w;
    int i;
    HDC dc;
    if (!b)
    {
        return 0;
    }
    if (b->vertical)
    {
        return ui_px(b->expanded ? UI_RAIL_OPEN_W : UI_RAIL_W);
    }
    fonts();
    dc = GetDC(h);
    w = ui_px(8);
    for (i = 0; i < b->count; i++)
    {
        w += pill_item_width(b, i, dc);
    }
    ReleaseDC(h, dc);
    return w;
}

int ui_bar_show_state(HWND h, int index, int pressed)
{
    Bar* b = h ? bar_of(h) : NULL;
    if (!b || index >= b->count || (index >= 0 && !b->items[index].id))
    {
        return 0;
    }
    b->hot = index;
    b->down = pressed ? index : -1;
    InvalidateRect(h, NULL, FALSE);
    UpdateWindow(h);
    return 1;
}

/* ------------------------------------------------------------------------------------ tabs */

void ui_paint_tabs(HWND h, HDC dc, const RECT* rc, int hot)
{
    int n = (int)SendMessageW(h, TCM_GETITEMCOUNT, 0, 0);
    int sel = (int)SendMessageW(h, TCM_GETCURSEL, 0, 0);
    HFONT font = (HFONT)SendMessageW(h, WM_GETFONT, 0, 0);
    int i;
    fill_rect(dc, rc, ui_color(UI_C_CARD));
    for (i = 0; i < n; i++)
    {
        TCITEMW it;
        wchar_t s[80];
        RECT r;
        COLORREF c;
        if (!SendMessageW(h, TCM_GETITEMRECT, (WPARAM)i, (LPARAM)&r))
        {
            continue;
        }
        s[0] = 0;
        memset(&it, 0, sizeof(it));
        it.mask = TCIF_TEXT;
        it.pszText = s;
        it.cchTextMax = 80;
        SendMessageW(h, TCM_GETITEMW, (WPARAM)i, (LPARAM)&it);
        InflateRect(&r, -ui_px(1), 0);
        if (i == sel || i == hot)
        {
            c = ui_color(i == sel ? UI_C_HOT : UI_C_WIDGET);
            ui_round(dc, &r, ui_px(8), c, c);
        }
        draw_text(dc, font, s, -1, &r, ui_color(i == sel || i == hot ? UI_C_TEXT : UI_C_DIM),
                  DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
        if (i == sel)
        {
            RECT a = r;
            a.top = a.bottom - ui_px(2);
            InflateRect(&a, -ui_px(10), 0);
            ui_round(dc, &a, ui_px(1), ui_color(UI_C_ACCENT), ui_color(UI_C_ACCENT));
        }
    }
}

/* ------------------------------------------------------------------- combo box and button */

/* the colour behind the rounded corners of a control */
static COLORREF behind(HWND h)
{
    int back = (int)(INT_PTR)GetPropW(h, kBackProp);
    return ui_color(back ? (UiColor)(back - 1) : UI_C_WINDOW);
}

void ui_set_back(HWND control, UiColor back)
{
    SetPropW(control, kBackProp, (HANDLE)(INT_PTR)(back + 1));
}

static void combo_paint(HWND h, HDC dc, const RECT* rc, int hot)
{
    wchar_t s[200] = L"";
    int sel = (int)SendMessageW(h, CB_GETCURSEL, 0, 0);
    int dropped = (int)SendMessageW(h, CB_GETDROPPEDSTATE, 0, 0);
    int focus = GetFocus() == h;
    COLORREF ink = ui_color(IsWindowEnabled(h) ? UI_C_TEXT : UI_C_DIM);
    RECT r = *rc;
    RECT t;
    HPEN pen;
    HGDIOBJ old;
    int cx;
    int cy;
    fill_rect(dc, rc, behind(h));
    ui_round(dc, &r, ui_px(7), ui_color(hot || dropped ? UI_C_HOT : UI_C_CARD), ui_color(focus ? UI_C_ACCENT : UI_C_BORDER));
    if (sel >= 0 && SendMessageW(h, CB_GETLBTEXTLEN, (WPARAM)sel, 0) < 200)
    {
        SendMessageW(h, CB_GETLBTEXT, (WPARAM)sel, (LPARAM)s);
    }
    t = r;
    t.left += ui_px(9);
    t.right -= ui_px(24);
    draw_text(dc, (HFONT)SendMessageW(h, WM_GETFONT, 0, 0), s, -1, &t, ink, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX | DT_END_ELLIPSIS);
    cx = r.right - ui_px(14);
    cy = (r.top + r.bottom) / 2 - ui_px(2);
    pen = CreatePen(PS_SOLID, ui_px(1) > 0 ? ui_px(1) : 1, ink);
    old = SelectObject(dc, pen);
    MoveToEx(dc, cx - ui_px(4), cy, NULL);
    LineTo(dc, cx, cy + ui_px(4));
    LineTo(dc, cx + ui_px(4) + 1, cy - 1);
    SelectObject(dc, old);
    DeleteObject(pen);
}

/* ref is nonzero while the mouse is over the combo box */
static LRESULT CALLBACK combo_proc(HWND h, UINT m, WPARAM wp, LPARAM lp, UINT_PTR id, DWORD_PTR ref)
{
    LRESULT res;
    switch (m)
    {
    case WM_PAINT:
    case WM_PRINTCLIENT:
        buffered(h, (HDC)wp, combo_paint, (int)ref);
        return 0;
    case WM_ERASEBKGND:
    case WM_NCPAINT:
        return m == WM_ERASEBKGND;
    case WM_CTLCOLORLISTBOX:
        ui_round_window((HWND)lp, 1);
        break;
    case WM_MOUSEMOVE:
        if (!ref)
        {
            SetWindowSubclass(h, combo_proc, id, 1);
            track_leave(h);
            InvalidateRect(h, NULL, FALSE);
        }
        break;
    case WM_MOUSELEAVE:
        SetWindowSubclass(h, combo_proc, id, 0);
        InvalidateRect(h, NULL, FALSE);
        break;
    case WM_NCDESTROY:
        RemoveWindowSubclass(h, combo_proc, id);
        RemovePropW(h, kBackProp);
        break;
    default:
        break;
    }
    res = DefSubclassProc(h, m, wp, lp);
    /* the control also draws outside WM_PAINT when these change it */
    if (m == CB_SETCURSEL || m == WM_SETFOCUS || m == WM_KILLFOCUS || m == WM_ENABLE || m == WM_KEYDOWN || m == WM_MOUSEWHEEL ||
        m == WM_COMMAND || m == CB_SHOWDROPDOWN || m == WM_LBUTTONDOWN || m == WM_LBUTTONUP)
    {
        InvalidateRect(h, NULL, FALSE);
    }
    return res;
}

void ui_hook_combo(HWND combo)
{
    COMBOBOXINFO ci;
    SetWindowSubclass(combo, combo_proc, SUB_COMBO, 0);
    ci.cbSize = sizeof(ci);
    if (GetComboBoxInfo(combo, &ci) && ci.hwndList)
    {
        ui_round_window(ci.hwndList, 1);
    }
    InvalidateRect(combo, NULL, TRUE);
}

static void button_paint(HWND h, HDC dc, const RECT* rc, int hot)
{
    wchar_t s[128] = L"";
    LRESULT state = SendMessageW(h, BM_GETSTATE, 0, 0);
    LONG_PTR style = GetWindowLongPtrW(h, GWL_STYLE) & BS_TYPEMASK;
    int def = style == BS_DEFPUSHBUTTON;
    int down = (state & BST_PUSHED) != 0;
    int focus = (state & BST_FOCUS) != 0 && !(SendMessageW(h, WM_QUERYUISTATE, 0, 0) & UISF_HIDEFOCUS);
    COLORREF face = ui_color(down ? UI_C_DOWN : hot ? UI_C_HOT : UI_C_CARD);
    RECT r = *rc;
    fill_rect(dc, rc, behind(h));
    ui_round(dc, &r, ui_px(7), face, ui_color(def || focus ? UI_C_ACCENT : UI_C_BORDER));
    GetWindowTextW(h, s, 128);
    draw_text(dc, (HFONT)SendMessageW(h, WM_GETFONT, 0, 0), s, -1, &r, ui_color(IsWindowEnabled(h) ? UI_C_TEXT : UI_C_DIM),
              DT_CENTER | DT_VCENTER | DT_SINGLELINE);
}

/* ref is nonzero while the mouse is over the button */
static LRESULT CALLBACK button_proc(HWND h, UINT m, WPARAM wp, LPARAM lp, UINT_PTR id, DWORD_PTR ref)
{
    LRESULT res;
    switch (m)
    {
    case WM_PAINT:
    case WM_PRINTCLIENT:
        buffered(h, (HDC)wp, button_paint, (int)ref);
        return 0;
    case WM_ERASEBKGND:
        return 1;
    case WM_MOUSEMOVE:
        if (!ref)
        {
            SetWindowSubclass(h, button_proc, id, 1);
            track_leave(h);
            InvalidateRect(h, NULL, FALSE);
        }
        break;
    case WM_MOUSELEAVE:
        SetWindowSubclass(h, button_proc, id, 0);
        InvalidateRect(h, NULL, FALSE);
        break;
    case WM_NCDESTROY:
        RemoveWindowSubclass(h, button_proc, id);
        RemovePropW(h, kBackProp);
        break;
    default:
        break;
    }
    res = DefSubclassProc(h, m, wp, lp);
    if (m == BM_SETSTATE || m == BM_SETSTYLE || m == WM_SETFOCUS || m == WM_KILLFOCUS || m == WM_ENABLE || m == WM_SETTEXT ||
        m == WM_LBUTTONDOWN || m == WM_LBUTTONUP || m == WM_UPDATEUISTATE)
    {
        InvalidateRect(h, NULL, FALSE);
    }
    return res;
}

void ui_hook_button(HWND button)
{
    SetWindowSubclass(button, button_proc, SUB_BUTTON, 0);
    InvalidateRect(button, NULL, TRUE);
}

/* ------------------------------------------------------------------------------ input field */

#define SUB_FIELD 43

/* the rounded box around the text of a single line edit control, drawn in its non-client area */
static void field_frame(HWND h, HDC dc)
{
    RECT w;
    RECT c;
    POINT p = {0, 0};
    GetWindowRect(h, &w);
    GetClientRect(h, &c);
    ClientToScreen(h, &p);
    OffsetRect(&c, p.x - w.left, p.y - w.top);
    OffsetRect(&w, -w.left, -w.top);
    ExcludeClipRect(dc, c.left, c.top, c.right, c.bottom);
    fill_rect(dc, &w, behind(h));
    ui_round(dc, &w, ui_px(7), ui_color(UI_C_CARD), ui_color(GetFocus() == h ? UI_C_ACCENT : UI_C_BORDER));
    SelectClipRgn(dc, NULL);
}

static LRESULT CALLBACK field_proc(HWND h, UINT m, WPARAM wp, LPARAM lp, UINT_PTR id, DWORD_PTR ref)
{
    LRESULT res;
    (void)ref;
    switch (m)
    {
    case WM_NCCALCSIZE:
    {
        RECT* r = wp ? &((NCCALCSIZE_PARAMS*)lp)->rgrc[0] : (RECT*)lp;
        InflateRect(r, -ui_px(7), -ui_px(4));
        return 0;
    }
    case WM_NCPAINT:
    {
        HDC dc = GetWindowDC(h);
        field_frame(h, dc);
        ReleaseDC(h, dc);
        return 0;
    }
    case WM_PRINT:
        res = DefSubclassProc(h, m, wp, lp);
        field_frame(h, (HDC)wp);
        return res;
    case WM_NCDESTROY:
        RemoveWindowSubclass(h, field_proc, id);
        RemovePropW(h, kBackProp);
        break;
    default:
        break;
    }
    res = DefSubclassProc(h, m, wp, lp);
    if (m == WM_SETFOCUS || m == WM_KILLFOCUS)
    {
        RedrawWindow(h, NULL, NULL, RDW_FRAME | RDW_INVALIDATE);
    }
    return res;
}

void ui_hook_field(HWND edit)
{
    SetWindowLongPtrW(edit, GWL_STYLE, GetWindowLongPtrW(edit, GWL_STYLE) & ~(LONG_PTR)WS_BORDER);
    SetWindowLongPtrW(edit, GWL_EXSTYLE, GetWindowLongPtrW(edit, GWL_EXSTYLE) & ~(LONG_PTR)WS_EX_CLIENTEDGE);
    SetWindowSubclass(edit, field_proc, SUB_FIELD, 0);
    SetWindowPos(edit, NULL, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
}

/* ------------------------------------------------------------------ keyboard in text fields and lists */

static int is_class(HWND h, const wchar_t* name)
{
    wchar_t cls[64];
    return GetClassNameW(h, cls, 64) && !_wcsicmp(cls, name);
}

/* what Ctrl+Backspace and Ctrl+Delete take as a word */
static int word_char(wchar_t c)
{
    return c == L'_' || IsCharAlphaNumericW(c);
}

static int blank_char(wchar_t c)
{
    return c == L' ' || c == L'\t';
}

/* removes the word before (dir -1) or after (dir 1) the caret of an edit control, or the selection */
static void delete_word(HWND h, int dir)
{
    DWORD a = 0;
    DWORD z = 0;
    int n = GetWindowTextLengthW(h);
    wchar_t* s;
    if (GetWindowLongPtrW(h, GWL_STYLE) & ES_READONLY)
    {
        return;
    }
    SendMessageW(h, EM_GETSEL, (WPARAM)&a, (LPARAM)&z);
    if (a == z)
    {
        s = (wchar_t*)HeapAlloc(GetProcessHeap(), 0, ((size_t)n + 1) * sizeof(wchar_t));
        if (!s)
        {
            return;
        }
        GetWindowTextW(h, s, n + 1);
        if (dir < 0)
        {
            if (a > 0 && s[a - 1] == L'\n')
            {
                /* at the start of a line only the line break goes */
                a -= a > 1 && s[a - 2] == L'\r' ? 2 : 1;
            }
            else
            {
                while (a > 0 && blank_char(s[a - 1]))
                {
                    a--;
                }
                if (a > 0 && word_char(s[a - 1]))
                {
                    while (a > 0 && word_char(s[a - 1]))
                    {
                        a--;
                    }
                }
                else
                {
                    while (a > 0 && !word_char(s[a - 1]) && !blank_char(s[a - 1]) && s[a - 1] != L'\n')
                    {
                        a--;
                    }
                }
            }
        }
        else
        {
            if ((int)z < n && (s[z] == L'\r' || s[z] == L'\n'))
            {
                z += s[z] == L'\r' && (int)z + 1 < n && s[z + 1] == L'\n' ? 2 : 1;
            }
            else
            {
                if ((int)z < n && word_char(s[z]))
                {
                    while ((int)z < n && word_char(s[z]))
                    {
                        z++;
                    }
                }
                else
                {
                    while ((int)z < n && !word_char(s[z]) && !blank_char(s[z]) && s[z] != L'\r' && s[z] != L'\n')
                    {
                        z++;
                    }
                }
                while ((int)z < n && blank_char(s[z]))
                {
                    z++;
                }
            }
        }
        HeapFree(GetProcessHeap(), 0, s);
        SendMessageW(h, EM_SETSEL, a, z);
    }
    SendMessageW(h, EM_REPLACESEL, TRUE, (LPARAM)L"");
    SendMessageW(h, EM_SCROLLCARET, 0, 0);
}

/* copies the selected rows of a list view to the clipboard, cells separated by tabs */
static void copy_rows(HWND list)
{
    int cols = Header_GetItemCount(ListView_GetHeader(list));
    size_t cap = 65536;
    size_t len = 0;
    int row = -1;
    wchar_t cell[2048];
    HGLOBAL g = GlobalAlloc(GMEM_MOVEABLE, cap * sizeof(wchar_t));
    wchar_t* out = g ? (wchar_t*)GlobalLock(g) : NULL;
    if (!out)
    {
        return;
    }
    cols = cols < 1 ? 1 : cols;
    while ((row = ListView_GetNextItem(list, row, LVNI_SELECTED)) >= 0)
    {
        int col;
        for (col = 0; col < cols; col++)
        {
            size_t k;
            {
                LVITEMW item;
                memset(&item, 0, sizeof(item));
                item.iSubItem = col;
                item.pszText = cell;
                item.cchTextMax = 2048;
                cell[0] = 0;
                SendMessageW(list, LVM_GETITEMTEXTW, (WPARAM)row, (LPARAM)&item);
            }
            k = wcslen(cell);
            if (len + k + 3 >= cap)
            {
                break;
            }
            memcpy(out + len, cell, k * sizeof(wchar_t));
            len += k;
            out[len++] = col + 1 < cols ? L'\t' : L'\r';
        }
        if (len + 2 >= cap)
        {
            break;
        }
        out[len++] = L'\n';
    }
    out[len] = 0;
    GlobalUnlock(g);
    if (len && OpenClipboard(list))
    {
        EmptyClipboard();
        if (SetClipboardData(CF_UNICODETEXT, g))
        {
            g = NULL;
        }
        CloseClipboard();
    }
    if (g)
    {
        GlobalFree(g);
    }
}

int ui_edit_key(HWND focus, unsigned vk, int ctrl, int shift)
{
    if (!focus || !ctrl || shift)
    {
        return 0;
    }
    if (is_class(focus, L"Edit"))
    {
        switch (vk)
        {
        case 'A':
            SendMessageW(focus, EM_SETSEL, 0, -1);
            return 1;
        case 'C':
        case VK_INSERT:
            SendMessageW(focus, WM_COPY, 0, 0);
            return 1;
        case 'X':
            SendMessageW(focus, WM_CUT, 0, 0);
            return 1;
        case 'V':
            SendMessageW(focus, WM_PASTE, 0, 0);
            return 1;
        case VK_BACK:
            delete_word(focus, -1);
            return 1;
        case VK_DELETE:
            delete_word(focus, 1);
            return 1;
        default:
            return 0;
        }
    }
    if (is_class(focus, WC_LISTVIEWW))
    {
        if (vk == 'C' || vk == VK_INSERT)
        {
            copy_rows(focus);
            return 1;
        }
        if (vk == 'A' && !(GetWindowLongPtrW(focus, GWL_STYLE) & LVS_SINGLESEL))
        {
            ListView_SetItemState(focus, -1, LVIS_SELECTED, LVIS_SELECTED);
            return 1;
        }
    }
    return 0;
}

int ui_edit_message(const MSG* msg)
{
    if (msg->message != WM_KEYDOWN || GetKeyState(VK_MENU) < 0)
    {
        return 0;
    }
    return ui_edit_key(msg->hwnd, (unsigned)msg->wParam, GetKeyState(VK_CONTROL) < 0, GetKeyState(VK_SHIFT) < 0);
}
