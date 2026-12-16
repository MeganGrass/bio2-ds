/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  tools\scd\scd_assist.c
 */

/*
    The help the editor gives while a script is written: autocomplete, signature help, hover tooltips,
    call templates and code snippets. All of it is driven by one scan backwards from the caret
    (ctx_at), which finds the call the caret is inside and the argument it is in; the candidates for an
    operand come from the core (scd_field_candidates), so the operand groups are defined in one place.
*/

#include <ctype.h>
#include <wctype.h>

#include "scd_gui.h"

#define MAX_ITEMS 400

typedef struct
{
    char text[72];              /* name shown and matched */
    char insert[100];           /* text written when accepted */
    char detail[120];           /* description after the name */
    int is_op;                  /* inserting it writes a whole call */
} Item;

typedef struct
{
    int word_start;             /* offset of the word the caret is in or after */
    int word_len;               /* its length up to the caret */
    char word[64];              /* its text */
    int in_comment;             /* inside a comment */
    int in_preproc;             /* inside a preprocessor line */
    int call;                   /* inside the parentheses of an opcode call */
    char op[64];                /* that opcode */
    int op_start;               /* offset of the opcode name */
    int paren;                  /* not set */
    int arg;                    /* index of the argument the caret is in */
    int nprev;                  /* number of complete arguments before it */
    char prev[8][128];          /* their text, last one first */
    int in_cond;                /* inside the parentheses of if / while / for / switch */
    int after_goto;             /* the word follows "goto" */
    int depth;                 /* brace depth at the caret */
} Ctx;

static Item* g_items;
static int g_nitems;
static HWND g_list;
static HWND g_sig;
static HWND g_hov;
static int g_list_word_start = -1;
static int g_sig_op_start = -1;
static HFONT g_pfont;
static HFONT g_pbold;

typedef struct
{
    wchar_t sig[300];           /* first line, the signature */
    int bold_a, bold_b;         /* range of sig drawn bold */
    wchar_t body[2000];         /* text under the signature */
    int shown;                  /* the tip window is visible */
} Tip;

static Tip g_tip_sig;
static Tip g_tip_hov;
static int g_hov_x = -100;
static int g_hov_y = -100;

/* template session */
static int g_tm_active;
static int g_tm_start;
static int g_tm_idx;

static const wchar_t kTipClass[] = L"ScdTip";

/* ------------------------------------------------------------------------------ helpers */

static int idc(wchar_t c)
{
    return (c >= L'a' && c <= L'z') || (c >= L'A' && c <= L'Z') || (c >= L'0' && c <= L'9') || c == L'_';
}

int ed_word_at(int pos, int* a, int* b)
{
    int n;
    const wchar_t* t = ed_text(&n);
    int s = pos;
    int e = pos;
    if (pos < 0 || pos > n)
    {
        return 0;
    }
    while (s > 0 && idc(t[s - 1]))
    {
        s--;
    }
    while (e < n && idc(t[e]))
    {
        e++;
    }
    if (e <= s)
    {
        return 0;
    }
    *a = s;
    *b = e;
    return 1;
}

static void w_to_a(const wchar_t* w, int n, char* out, size_t cap)
{
    int i;
    int k = 0;
    for (i = 0; i < n && (size_t)k + 1 < cap; i++)
    {
        out[k++] = w[i] < 127 ? (char)w[i] : '?';
    }
    out[k] = 0;
}

static void first_sentence(const char* s, char* out, size_t cap)
{
    size_t i = 0;
    size_t k = 0;
    if (!s)
    {
        out[0] = 0;
        return;
    }
    while (s[i] && k + 1 < cap)
    {
        char c = s[i];
        if (c == '\n')
        {
            c = ' ';
        }
        if (c == '.' && (s[i + 1] == ' ' || s[i + 1] == '\n' || s[i + 1] == 0))
        {
            break;
        }
        if (c == ' ' && k && out[k - 1] == ' ')
        {
            i++;
            continue;
        }
        out[k++] = c;
        i++;
    }
    out[k] = 0;
}

static int brace_depth_at(int pos)
{
    int n;
    const wchar_t* t = ed_text(&n);
    int i;
    int d = 0;
    for (i = 0; i < pos && i < n; i++)
    {
        int k = ed_cls_at(i);
        if (k == C_COMMENT || k == C_PREPROC || k == C_STRING)
        {
            continue;
        }
        if (t[i] == L'{')
        {
            d++;
        }
        else if (t[i] == L'}')
        {
            d--;
        }
    }
    return d;
}

static void ctx_at(int pos, Ctx* c)
{
    int n;
    const wchar_t* t = ed_text(&n);
    int i;
    int depth = 0;
    int commas[16];
    int ncomma = 0;
    int paren = -1;
    memset(c, 0, sizeof(*c));
    if (pos > n)
    {
        pos = n;
    }
    i = pos;
    while (i > 0 && idc(t[i - 1]))
    {
        i--;
    }
    c->word_start = i;
    c->word_len = pos - i;
    w_to_a(t + i, c->word_len < 63 ? c->word_len : 63, c->word, sizeof(c->word));
    if (pos > 0)
    {
        int k = ed_cls_at(pos - 1);
        if (k == C_COMMENT)
        {
            c->in_comment = 1;
        }
        if (k == C_PREPROC)
        {
            c->in_preproc = 1;
        }
    }
    c->depth = brace_depth_at(pos);
    /* previous word: goto */
    {
        int j = c->word_start;
        while (j > 0 && (t[j - 1] == L' ' || t[j - 1] == L'\t'))
        {
            j--;
        }
        if (j >= 4 && !wcsncmp(t + j - 4, L"goto", 4) && (j == 4 || !idc(t[j - 5])))
        {
            c->after_goto = 1;
        }
    }
    for (i = c->word_start - 1; i >= 0 && c->word_start - i < 6000; i--)
    {
        int k = ed_cls_at(i);
        wchar_t ch = t[i];
        if (k == C_COMMENT || k == C_PREPROC)
        {
            continue;
        }
        if (ch == L')')
        {
            depth++;
        }
        else if (ch == L'(')
        {
            if (depth > 0)
            {
                depth--;
                continue;
            }
            {
                int e = i;
                int s;
                char nm[64];
                int ln;
                while (e > 0 && (t[e - 1] == L' ' || t[e - 1] == L'\t'))
                {
                    e--;
                }
                s = e;
                while (s > 0 && idc(t[s - 1]))
                {
                    s--;
                }
                ln = e - s;
                w_to_a(t + s, ln < 63 ? ln : 63, nm, sizeof(nm));
                if (!strcmp(nm, "BIT"))
                {
                    ncomma = 0;
                    continue;
                }
                if (!strcmp(nm, "if") || !strcmp(nm, "while") || !strcmp(nm, "for") || !strcmp(nm, "switch"))
                {
                    c->in_cond = 1;
                    paren = i;
                    break;
                }
                if (scd_op_find(nm))
                {
                    c->call = 1;
                    snprintf(c->op, sizeof(c->op), "%s", nm);
                    c->op_start = s;
                    paren = i;
                }
            }
            break;
        }
        else if (ch == L',' && depth == 0)
        {
            if (ncomma < 16)
            {
                commas[ncomma++] = i;
            }
        }
        else if ((ch == L';' || ch == L'{' || ch == L'}') && depth == 0)
        {
            break;
        }
    }
    if (c->call && paren >= 0)
    {
        int a = paren + 1;
        int k;
        c->arg = ncomma;
        c->nprev = 0;
        for (k = ncomma - 1; k >= 0 && c->nprev < 8; k--)
        {
            int e = commas[k];
            int s = a;
            while (s < e && (t[s] == L' ' || t[s] == L'\t' || t[s] == L'\n'))
            {
                s++;
            }
            while (e > s && (t[e - 1] == L' ' || t[e - 1] == L'\t' || t[e - 1] == L'\n'))
            {
                e--;
            }
            w_to_a(t + s, e - s < 127 ? e - s : 127, c->prev[c->nprev], sizeof(c->prev[0]));
            c->nprev++;
            a = commas[k] + 1;
        }
    }
}

/* ----------------------------------------------------------------------- tip windows */

static Tip* tip_of(HWND h)
{
    return h == g_sig ? &g_tip_sig : &g_tip_hov;
}

static int sig_width(HDC dc, const Tip* t, int* h)
{
    SIZE a;
    SIZE b;
    SIZE c;
    int sl = (int)wcslen(t->sig);
    HGDIOBJ old = SelectObject(dc, g_pfont);
    int ba = t->bold_a;
    int bb = t->bold_b;
    if (bb <= ba || bb > sl)
    {
        GetTextExtentPoint32W(dc, t->sig, sl, &a);
        SelectObject(dc, old);
        *h = a.cy;
        return a.cx;
    }
    GetTextExtentPoint32W(dc, t->sig, ba, &a);
    SelectObject(dc, g_pbold);
    GetTextExtentPoint32W(dc, t->sig + ba, bb - ba, &b);
    SelectObject(dc, g_pfont);
    GetTextExtentPoint32W(dc, t->sig + bb, sl - bb, &c);
    SelectObject(dc, old);
    *h = a.cy > b.cy ? a.cy : b.cy;
    return a.cx + b.cx + c.cx;
}

static LRESULT CALLBACK tip_proc(HWND h, UINT m, WPARAM wp, LPARAM lp)
{
    if (m == WM_PAINT)
    {
        PAINTSTRUCT ps;
        HDC dc = BeginPaint(h, &ps);
        RECT rc;
        Tip* t = tip_of(h);
        HBRUSH br;
        int x = dp(6);
        int y = dp(4);
        int sl = (int)wcslen(t->sig);
        HGDIOBJ old;
        int hh;
        GetClientRect(h, &rc);
        br = CreateSolidBrush(A.dark ? RGB(0x25, 0x25, 0x26) : RGB(0xFF, 0xFF, 0xE1));
        FillRect(dc, &rc, br);
        DeleteObject(br);
        br = CreateSolidBrush(A.dark ? RGB(0x60, 0x60, 0x60) : RGB(0x80, 0x80, 0x80));
        FrameRect(dc, &rc, br);
        DeleteObject(br);
        SetBkMode(dc, TRANSPARENT);
        SetTextColor(dc, A.dark ? RGB(0xD4, 0xD4, 0xD4) : RGB(0x1E, 0x1E, 0x1E));
        old = SelectObject(dc, g_pfont);
        if (sl)
        {
            SIZE s;
            int ba = t->bold_a;
            int bb = t->bold_b;
            if (bb > ba && bb <= sl)
            {
                TextOutW(dc, x, y, t->sig, ba);
                GetTextExtentPoint32W(dc, t->sig, ba, &s);
                x += s.cx;
                SelectObject(dc, g_pbold);
                TextOutW(dc, x, y, t->sig + ba, bb - ba);
                GetTextExtentPoint32W(dc, t->sig + ba, bb - ba, &s);
                x += s.cx;
                SelectObject(dc, g_pfont);
                TextOutW(dc, x, y, t->sig + bb, sl - bb);
            }
            else
            {
                TextOutW(dc, x, y, t->sig, sl);
            }
            sig_width(dc, t, &hh);
            y += hh + dp(3);
        }
        if (t->body[0])
        {
            RECT tr;
            tr.left = dp(6);
            tr.top = y;
            tr.right = rc.right - dp(6);
            tr.bottom = rc.bottom - dp(4);
            SetTextColor(dc, A.dark ? RGB(0xB0, 0xB0, 0xB0) : RGB(0x40, 0x40, 0x40));
            DrawTextW(dc, t->body, -1, &tr, DT_LEFT | DT_TOP | DT_WORDBREAK | DT_NOPREFIX);
        }
        SelectObject(dc, old);
        EndPaint(h, &ps);
        return 0;
    }
    if (m == WM_ERASEBKGND)
    {
        return 1;
    }
    if (m == WM_MOUSEACTIVATE)
    {
        return MA_NOACTIVATE;
    }
    return DefWindowProcW(h, m, wp, lp);
}

static void tip_show(HWND h, int sx, int sy, int above)
{
    Tip* t = tip_of(h);
    HDC dc = GetDC(h);
    int sh;
    int sw = 0;
    int w;
    int total;
    RECT tr;
    int maxw = dp(520);
    HGDIOBJ old;
    int bh = 0;
    RECT work;
    if (t->sig[0])
    {
        sw = sig_width(dc, t, &sh);
    }
    else
    {
        sh = 0;
    }
    w = sw;
    total = dp(8);
    if (t->sig[0])
    {
        total += sh + dp(3);
    }
    if (t->body[0])
    {
        old = SelectObject(dc, g_pfont);
        tr.left = 0;
        tr.top = 0;
        tr.right = (sw > dp(280) ? (sw < maxw ? sw : maxw) : dp(280));
        tr.bottom = 0;
        DrawTextW(dc, t->body, -1, &tr, DT_LEFT | DT_TOP | DT_WORDBREAK | DT_NOPREFIX | DT_CALCRECT);
        SelectObject(dc, old);
        bh = tr.bottom - tr.top;
        if (tr.right - tr.left > w)
        {
            w = tr.right - tr.left;
        }
        total += bh;
    }
    ReleaseDC(h, dc);
    w += dp(14);
    if (w > maxw + dp(14))
    {
        w = maxw + dp(14);
    }
    SystemParametersInfoW(SPI_GETWORKAREA, 0, &work, 0);
    {
        POINT mp = {sx, sy};
        HMONITOR mon = MonitorFromPoint(mp, MONITOR_DEFAULTTONEAREST);
        MONITORINFO mi;
        mi.cbSize = sizeof(mi);
        if (GetMonitorInfoW(mon, &mi))
        {
            work = mi.rcWork;
        }
    }
    if (above)
    {
        sy -= total + dp(4);
    }
    if (sx + w > work.right)
    {
        sx = work.right - w;
    }
    if (sx < work.left)
    {
        sx = work.left;
    }
    if (sy + total > work.bottom)
    {
        sy = work.bottom - total;
    }
    if (sy < work.top)
    {
        sy = work.top;
    }
    SetWindowPos(h, HWND_TOPMOST, sx, sy, w, total, SWP_NOACTIVATE | SWP_SHOWWINDOW);
    InvalidateRect(h, NULL, TRUE);
    t->shown = 1;
}

static void tip_hide(HWND h)
{
    if (h && IsWindowVisible(h))
    {
        ShowWindow(h, SW_HIDE);
    }
    if (h)
    {
        tip_of(h)->shown = 0;
    }
}

void ed_popup_capture_list(HWND* out, int max, int* n)
{
    *n = 0;
    if (g_list && IsWindowVisible(g_list) && *n < max)
    {
        out[(*n)++] = g_list;
    }
    if (g_sig && IsWindowVisible(g_sig) && *n < max)
    {
        out[(*n)++] = g_sig;
    }
    if (g_hov && IsWindowVisible(g_hov) && *n < max)
    {
        out[(*n)++] = g_hov;
    }
}

/* -------------------------------------------------------------------------- op formatting */

static void op_signature(const ScdOpDesc* d, int cur, wchar_t* out, int cap, int* ba, int* bb)
{
    char s[600];
    int k = 0;
    int i;
    *ba = *bb = 0;
    k += snprintf(s + k, sizeof(s) - (size_t)k, "%s %s(", d->ret ? d->ret : "void", d->name);
    for (i = 0; i < d->nparam && k < (int)sizeof(s) - 64; i++)
    {
        if (i)
        {
            k += snprintf(s + k, sizeof(s) - (size_t)k, ", ");
        }
        if (i == cur)
        {
            *ba = k;
        }
        k += snprintf(s + k, sizeof(s) - (size_t)k, "%s", d->param[i].name);
        if (i == cur)
        {
            *bb = k;
        }
    }
    if (k > (int)sizeof(s) - 2)
    {
        k = (int)sizeof(s) - 2;
    }
    snprintf(s + k, sizeof(s) - (size_t)k, ")");
    u8w(s, out, cap);
    /* the offsets above are byte offsets of ASCII text: the same as wide offsets */
}

static const ScdParamDoc* param_doc(const ScdOpDesc* d, int i)
{
    const ScdOpDoc* od = scd_op_doc(d->name);
    int k;
    if (!od)
    {
        return NULL;
    }
    for (k = 0; k < od->nparam; k++)
    {
        if (!strcmp(od->param[k].name, d->param[i].name))
        {
            return &od->param[k];
        }
    }
    return NULL;
}

/* ----------------------------------------------------------------------- signature help */

static void sig_update(void)
{
    Ctx c;
    const ScdOpDesc* d;
    int pos = ed_sel(NULL, NULL);
    ctx_at(pos, &c);
    if (!c.call || !(d = scd_op_find(c.op)) || !d->has_call)
    {
        tip_hide(g_sig);
        g_sig_op_start = -1;
        return;
    }
    {
        int cur = c.arg < d->nparam ? c.arg : d->nparam - 1;
        char body[1600];
        const ScdParamDoc* pd = cur >= 0 && cur < d->nparam ? param_doc(d, cur) : NULL;
        POINT pt;
        int line_h;
        memset(&g_tip_sig, 0, sizeof(g_tip_sig));
        op_signature(d, c.arg < d->nparam ? c.arg : -1, g_tip_sig.sig, 300, &g_tip_sig.bold_a, &g_tip_sig.bold_b);
        body[0] = 0;
        if (pd)
        {
            snprintf(body, sizeof(body), "%s (%s): %s", pd->name, pd->where ? pd->where : "", pd->text ? pd->text : "");
        }
        else if (cur >= 0 && cur < d->nparam)
        {
            snprintf(body, sizeof(body), "%s", d->param[cur].name);
        }
        u8w(body, g_tip_sig.body, 2000);
        g_sig_op_start = c.op_start;
        line_h = dp(2);
        ed_screen_pos(pos, &pt);
        pt.y -= line_h;
        tip_show(g_sig, pt.x, pt.y, 1);
    }
}

void ed_show_sighelp(void)
{
    sig_update();
}

/* --------------------------------------------------------------------------- candidates */

static void add_item(const char* text, const char* insert, const char* detail, int is_op)
{
    Item* it;
    if (g_nitems >= MAX_ITEMS)
    {
        return;
    }
    it = &g_items[g_nitems++];
    snprintf(it->text, sizeof(it->text), "%s", text);
    snprintf(it->insert, sizeof(it->insert), "%s", insert);
    snprintf(it->detail, sizeof(it->detail), "%s", detail ? detail : "");
    it->is_op = is_op;
}

static int prefix_ci(const char* s, const char* p)
{
    while (*p)
    {
        if (tolower((unsigned char)*s) != tolower((unsigned char)*p))
        {
            return 0;
        }
        s++;
        p++;
    }
    return 1;
}

static int substr_ci(const char* s, const char* p)
{
    size_t n = strlen(s);
    size_t m = strlen(p);
    size_t i;
    if (m > n)
    {
        return 0;
    }
    for (i = 0; i + m <= n; i++)
    {
        if (prefix_ci(s + i, p))
        {
            return 1;
        }
    }
    return 0;
}

static void labels_of_function(int pos, Item* dummy)
{
    int n;
    const wchar_t* t = ed_text(&n);
    int i = 0;
    (void)dummy;
    (void)pos;
    while (i < n)
    {
        if (t[i] == L'L' && i + 1 < n && t[i + 1] == L'_' && (i == 0 || !idc(t[i - 1])))
        {
            int j = i;
            char nm[64];
            while (j < n && idc(t[j]))
            {
                j++;
            }
            if (j < n && t[j] == L':')
            {
                int ln = j - i;
                w_to_a(t + i, ln < 63 ? ln : 63, nm, sizeof(nm));
                add_item(nm, nm, "label", 0);
            }
            i = j;
        }
        else
        {
            i++;
        }
    }
}

static void build_candidates(const Ctx* c)
{
    int i;
    free(g_items);
    g_items = (Item*)calloc(MAX_ITEMS, sizeof(Item));
    g_nitems = 0;
    if (!g_items || c->in_comment || c->in_preproc)
    {
        return;
    }
    if (c->after_goto)
    {
        labels_of_function(0, NULL);
        return;
    }
    if (c->call)
    {
        ScdCand* cand = (ScdCand*)calloc(MAX_ITEMS, sizeof(ScdCand));
        const char* prev[8];
        int np;
        if (!cand)
        {
            return;
        }
        for (i = 0; i < c->nprev && i < 8; i++)
        {
            prev[i] = c->prev[i];
        }
        np = c->nprev;
        np = scd_field_candidates(c->op, c->arg, prev, np, cand, MAX_ITEMS);
        for (i = 0; i < np && i < MAX_ITEMS; i++)
        {
            char det[120];
            snprintf(det, sizeof(det), "= %ld (0x%lX)  %s", cand[i].val, cand[i].val, cand[i].group);
            add_item(cand[i].text, cand[i].insert, det, 0);
        }
        free(cand);
        return;
    }
    if (c->in_cond)
    {
        for (i = 0; i < scd_op_count(); i++)
        {
            const ScdOpDesc* d = scd_op_at(i);
            if (d->has_call && d->is_pred)
            {
                char sm[100];
                const ScdOpDoc* od = scd_op_doc(d->name);
                first_sentence(od ? od->summary : NULL, sm, sizeof(sm));
                add_item(d->name, d->name, sm, 0);
            }
        }
        return;
    }
    if (c->depth <= 0)
    {
        char nm[40];
        add_item("void", "void", "keyword", 0);
        for (i = 0; i < 100; i++)
        {
            int n;
            const wchar_t* t = ed_text(&n);
            snprintf(nm, sizeof(nm), "sce_event_%02d", i);
            {
                wchar_t wn[40];
                u8w(nm, wn, 40);
                if (!wcsstr(t, wn))
                {
                    add_item(nm, nm, "next free event script", 0);
                    break;
                }
            }
        }
        add_item("sce_init", "sce_init", "init script", 0);
        return;
    }
    for (i = 0; i < scd_op_count(); i++)
    {
        const ScdOpDesc* d = scd_op_at(i);
        if (d->has_call && !d->is_pred)
        {
            char sm[100];
            const ScdOpDoc* od = scd_op_doc(d->name);
            first_sentence(od ? od->summary : NULL, sm, sizeof(sm));
            add_item(d->name, d->name, sm, 1);
        }
    }
    {
        static const char* const kw[] = {"if", "else", "while", "do", "for", "switch", "goto", "return", "break", "case", "default"};
        for (i = 0; i < (int)(sizeof(kw) / sizeof(kw[0])); i++)
        {
            add_item(kw[i], kw[i], "keyword", 0);
        }
    }
    labels_of_function(0, NULL);
}

/* keeps the items that match the word; prefix matches first */
static int filter_items(const char* word)
{
    Item* tmp;
    int k = 0;
    int i;
    int pass;
    if (!g_nitems)
    {
        return 0;
    }
    tmp = (Item*)malloc((size_t)g_nitems * sizeof(Item));
    if (!tmp)
    {
        return 0;
    }
    for (pass = 0; pass < 2; pass++)
    {
        for (i = 0; i < g_nitems; i++)
        {
            int m = !word[0] ? (pass == 0) : pass == 0 ? prefix_ci(g_items[i].text, word) : (!prefix_ci(g_items[i].text, word) && substr_ci(g_items[i].text, word));
            if (m)
            {
                tmp[k++] = g_items[i];
            }
        }
    }
    memcpy(g_items, tmp, (size_t)k * sizeof(Item));
    g_nitems = k;
    free(tmp);
    return k;
}

static void list_hide(void)
{
    if (g_list && IsWindowVisible(g_list))
    {
        ShowWindow(g_list, SW_HIDE);
    }
    g_list_word_start = -1;
}

int ed_complete_visible(void)
{
    return g_list && IsWindowVisible(g_list);
}

void ed_complete_items(char* out, size_t cap)
{
    int i;
    size_t k = 0;
    out[0] = 0;
    for (i = 0; i < g_nitems; i++)
    {
        size_t l = strlen(g_items[i].text);
        if (k + l + 2 >= cap)
        {
            break;
        }
        memcpy(out + k, g_items[i].text, l);
        k += l;
        out[k++] = '|';
        out[k] = 0;
    }
}

static void list_show(const Ctx* c)
{
    int i;
    int n = g_nitems;
    POINT pt;
    int shown;
    int ih;
    int w = dp(430);
    if (!g_list || n == 0)
    {
        list_hide();
        return;
    }
    SendMessageW(g_list, WM_SETREDRAW, FALSE, 0);
    SendMessageW(g_list, LB_RESETCONTENT, 0, 0);
    for (i = 0; i < n; i++)
    {
        char s[260];
        wchar_t ws[260];
        snprintf(s, sizeof(s), "%s\t%s", g_items[i].text, g_items[i].detail);
        u8w(s, ws, 260);
        SendMessageW(g_list, LB_ADDSTRING, 0, (LPARAM)ws);
    }
    SendMessageW(g_list, LB_SETCURSEL, 0, 0);
    SendMessageW(g_list, WM_SETREDRAW, TRUE, 0);
    ih = (int)SendMessageW(g_list, LB_GETITEMHEIGHT, 0, 0);
    shown = n < 10 ? n : 10;
    ed_screen_pos(c->word_start, &pt);
    {
        HDC dc = GetDC(A.edit);
        TEXTMETRICW tm;
        HGDIOBJ old = SelectObject(dc, g_pfont);
        GetTextMetricsW(dc, &tm);
        SelectObject(dc, old);
        ReleaseDC(A.edit, dc);
        pt.y += tm.tmHeight + dp(12);
    }
    {
        POINT mp = pt;
        HMONITOR mon = MonitorFromPoint(mp, MONITOR_DEFAULTTONEAREST);
        MONITORINFO mi;
        mi.cbSize = sizeof(mi);
        if (GetMonitorInfoW(mon, &mi))
        {
            if (pt.x + w > mi.rcWork.right)
            {
                pt.x = mi.rcWork.right - w;
            }
            if (pt.y + shown * ih + 4 > mi.rcWork.bottom)
            {
                pt.y -= shown * ih + dp(30);
            }
        }
    }
    SetWindowPos(g_list, HWND_TOPMOST, pt.x, pt.y, w, shown * ih + 4, SWP_NOACTIVATE | SWP_SHOWWINDOW);
    g_list_word_start = c->word_start;
}

void ed_show_complete(int manual)
{
    Ctx c;
    int pos = ed_sel(NULL, NULL);
    ctx_at(pos, &c);
    if (c.in_comment || c.in_preproc)
    {
        list_hide();
        return;
    }
    if (!manual && c.word_len < 2)
    {
        list_hide();
        return;
    }
    build_candidates(&c);
    filter_items(c.word);
    if (g_nitems == 1 && !strcmp(g_items[0].text, c.word) && !manual)
    {
        list_hide();
        return;
    }
    if (g_nitems == 0)
    {
        list_hide();
        return;
    }
    list_show(&c);
}

/* ---------------------------------------------------------------------------- templates */

typedef struct
{
    int a, b;                   /* start and end offset of an argument */
} Range;

static int tm_args(Range* r, int max, int* close_out)
{
    int n;
    const wchar_t* t = ed_text(&n);
    int i = g_tm_start;
    int depth = 0;
    int cnt = 0;
    int s;
    while (i < n && t[i] != L'(')
    {
        if (t[i] == L';' || t[i] == L'\n')
        {
            return -1;
        }
        i++;
    }
    if (i >= n)
    {
        return -1;
    }
    s = i + 1;
    for (; i < n; i++)
    {
        if (t[i] == L'(')
        {
            depth++;
        }
        else if (t[i] == L')')
        {
            depth--;
            if (depth == 0)
            {
                break;
            }
        }
        else if (t[i] == L',' && depth == 1)
        {
            if (cnt < max)
            {
                r[cnt].a = s;
                r[cnt].b = i;
            }
            cnt++;
            s = i + 1;
        }
        else if (t[i] == L'\n' || t[i] == L';')
        {
            return -1;
        }
    }
    if (i >= n)
    {
        return -1;
    }
    if (cnt < max)
    {
        r[cnt].a = s;
        r[cnt].b = i;
    }
    cnt++;
    if (close_out)
    {
        *close_out = i;
    }
    /* trim */
    {
        int k;
        for (k = 0; k < cnt && k < max; k++)
        {
            while (r[k].a < r[k].b && (t[r[k].a] == L' '))
            {
                r[k].a++;
            }
            while (r[k].b > r[k].a && (t[r[k].b - 1] == L' '))
            {
                r[k].b--;
            }
        }
    }
    return cnt;
}

static void tm_select(int idx)
{
    Range r[40];
    int n = tm_args(r, 40, NULL);
    if (n <= 0)
    {
        g_tm_active = 0;
        return;
    }
    if (idx >= n)
    {
        int close = 0;
        tm_args(r, 40, &close);
        g_tm_active = 0;
        ed_select(close + 2, close + 2);
        return;
    }
    if (idx < 0)
    {
        idx = 0;
    }
    g_tm_idx = idx;
    ed_select(r[idx].a, r[idx].b);
}

void ed_insert_call(const char* op)
{
    const ScdOpDesc* d = scd_op_find(op);
    char txt[800];
    int k;
    int i;
    int pos;
    int line;
    int ls;
    int le;
    int indent;
    int at;
    int n;
    const wchar_t* t;
    wchar_t* w;
    int wl;
    int ws_only = 1;
    if (!d || !d->has_call)
    {
        return;
    }
    t = ed_text(&n);
    pos = ed_sel(NULL, NULL);
    line = ed_line_of(pos);
    ls = ed_line_start(line);
    le = ls + ed_line_len(line);
    indent = ed_indent_width(line);
    for (i = ls; i < le; i++)
    {
        if (t[i] != L' ' && t[i] != L'\t')
        {
            ws_only = 0;
            break;
        }
    }
    k = snprintf(txt, sizeof(txt), "%s(", d->name);
    for (i = 0; i < d->nparam && k < (int)sizeof(txt) - 64; i++)
    {
        k += snprintf(txt + k, sizeof(txt) - (size_t)k, "%s%s", i ? ", " : "", d->param[i].name);
    }
    if (k > (int)sizeof(txt) - 4)
    {
        k = (int)sizeof(txt) - 4;
    }
    snprintf(txt + k, sizeof(txt) - (size_t)k, ");");
    SendMessageW(A.edit, EM_STOPGROUPTYPING, 0, 0);
    if (ws_only)
    {
        char full[900];
        snprintf(full, sizeof(full), "%*s%s", indent, "", txt);
        w = u8_to_w(full, -1, &wl);
        ed_replace_range(ls, le, w, wl - 1);
        at = ls + indent;
        free(w);
    }
    else
    {
        char full[900];
        snprintf(full, sizeof(full), "\n%*s%s", indent, "", txt);
        w = u8_to_w(full, -1, &wl);
        ed_replace_range(le, le, w, wl - 1);
        at = le + 1 + indent;
        free(w);
    }
    SendMessageW(A.edit, EM_STOPGROUPTYPING, 0, 0);
    g_tm_start = at;
    g_tm_active = 1;
    if (d->nparam == 0)
    {
        int e = at + (int)strlen(txt);
        g_tm_active = 0;
        ed_select(e, e);
    }
    else
    {
        tm_select(0);
    }
    SetFocus(A.edit);
}

static void tm_move(int dir)
{
    Range r[40];
    int n = tm_args(r, 40, NULL);
    if (n <= 0)
    {
        g_tm_active = 0;
        return;
    }
    {
        /* the argument the selection is in, so edits inside a placeholder cannot desynchronise it */
        int a;
        int cur = g_tm_idx;
        int i;
        ed_sel(&a, NULL);
        for (i = 0; i < n; i++)
        {
            if (a >= r[i].a && a <= r[i].b + 1)
            {
                cur = i;
                break;
            }
        }
        tm_select(cur + dir);
    }
}

void ed_insert_snippet(int id)
{
    const char* s;
    char buf[800];
    int line;
    int ls;
    int le;
    int indent;
    int i;
    int k = 0;
    int pos;
    int n;
    const wchar_t* t;
    int ws_only = 1;
    int sel_a = -1;
    int sel_b = -1;
    int base;
    int wl;
    wchar_t* w;
    char out[1200];
    int o = 0;
    switch (id)
    {
    case ID_INS_IF:
        s = "if (\x01term\x02)\n{\n    \n}";
        break;
    case ID_INS_IFELSE:
        s = "if (\x01term\x02)\n{\n    \n}\nelse\n{\n    \n}";
        break;
    case ID_INS_WHILE:
        s = "while (\x01term\x02)\n{\n    \n}";
        break;
    case ID_INS_DO:
        s = "do\n{\n    \n}\nwhile (\x01term\x02);";
        break;
    case ID_INS_FOR:
        s = "for (sce_i = 0; sce_i < \x01N\x02; sce_i++)\n{\n    \n}";
        break;
    case ID_INS_SWITCH:
        s = "switch (\x01V\x02)\n{\n    case 0:\n        break;\n    default:\n        break;\n}";
        break;
    default:
        s = "goto \x01L_0000\x02;";
        break;
    }
    t = ed_text(&n);
    pos = ed_sel(NULL, NULL);
    line = ed_line_of(pos);
    ls = ed_line_start(line);
    le = ls + ed_line_len(line);
    indent = ed_indent_width(line);
    if (indent > 100)
    {
        indent = 100;
    }
    for (i = ls; i < le; i++)
    {
        if (t[i] != L' ' && t[i] != L'\t')
        {
            ws_only = 0;
            break;
        }
    }
    (void)k;
    if (!ws_only)
    {
        out[o++] = '\n';
    }
    base = o;
    for (i = 0; i < indent; i++)
    {
        out[o++] = ' ';
    }
    for (; *s && o < (int)sizeof(buf) - 2; s++)
    {
        if (*s == '\x01')
        {
            sel_a = o;
            continue;
        }
        if (*s == '\x02')
        {
            sel_b = o;
            continue;
        }
        out[o++] = *s;
        if (*s == '\n')
        {
            for (i = 0; i < indent; i++)
            {
                out[o++] = ' ';
            }
        }
    }
    out[o] = 0;
    (void)base;
    w = u8_to_w(out, -1, &wl);
    if (!w)
    {
        return;
    }
    SendMessageW(A.edit, EM_STOPGROUPTYPING, 0, 0);
    if (ws_only)
    {
        ed_replace_range(ls, le, w, wl - 1);
        if (sel_a >= 0)
        {
            ed_select(ls + sel_a, ls + sel_b);
        }
    }
    else
    {
        ed_replace_range(le, le, w, wl - 1);
        if (sel_a >= 0)
        {
            ed_select(le + sel_a, le + sel_b);
        }
    }
    SendMessageW(A.edit, EM_STOPGROUPTYPING, 0, 0);
    free(w);
    SetFocus(A.edit);
}

void ed_new_script(int event)
{
    int n;
    const wchar_t* t;
    int i;
    int max_ev = -1;
    int max_in = -1;
    char name[40];
    char fn[200];
    char decl[100];
    wchar_t* w;
    int wl;
    int last_decl_end = -1;
    int last_inc_end = -1;
    int total;
    pn_outline_scan();
    for (i = 0; i < A.n_fn; i++)
    {
        if (A.fn[i].kind == 1 && A.fn[i].idx > max_ev)
        {
            max_ev = A.fn[i].idx;
        }
        if (A.fn[i].kind == 0 && A.fn[i].idx > max_in)
        {
            max_in = A.fn[i].idx;
        }
    }
    if (event)
    {
        snprintf(name, sizeof(name), "sce_event_%02d", max_ev + 1);
    }
    else if (max_in < 0)
    {
        snprintf(name, sizeof(name), "sce_init");
    }
    else
    {
        snprintf(name, sizeof(name), "sce_init_%02d", max_in + 1);
    }
    snprintf(decl, sizeof(decl), "void %s(void);", name);
    snprintf(fn, sizeof(fn), "void %s(void)\n{\n    Evt_end();\n}\n", name);
    t = ed_text(&n);
    for (i = 0; i < ed_line_count(); i++)
    {
        int s = ed_line_start(i);
        int l = ed_line_len(i);
        if (l > 8 && !wcsncmp(t + s, L"void sce_", 9) && t[s + l - 1] == L';')
        {
            last_decl_end = s + l;
        }
        if (l > 8 && !wcsncmp(t + s, L"#include", 8))
        {
            last_inc_end = s + l;
        }
    }
    SendMessageW(A.edit, EM_STOPGROUPTYPING, 0, 0);
    /* the function goes to the end of the text, then the forward declaration after the last one */
    {
        char full[300];
        total = n;
        snprintf(full, sizeof(full), "%s\n%s", (total > 0 && t[total - 1] == L'\n') ? "" : "\n", fn);
        w = u8_to_w(full, -1, &wl);
        ed_replace_range(total, total, w, wl - 1);
        free(w);
    }
    {
        int at = last_decl_end >= 0 ? last_decl_end : last_inc_end;
        if (at >= 0)
        {
            char d2[130];
            snprintf(d2, sizeof(d2), "\n%s%s", last_decl_end >= 0 ? "" : "\n", decl);
            w = u8_to_w(d2, -1, &wl);
            ed_replace_range(at, at, w, wl - 1);
            free(w);
        }
    }
    SendMessageW(A.edit, EM_STOPGROUPTYPING, 0, 0);
    {
        int len;
        const wchar_t* t2 = ed_text(&len);
        wchar_t wn[60];
        const wchar_t* hit;
        u8w(fn, wn, 60);
        {
            wchar_t* nl = wcschr(wn, L'\n');
            if (nl)
            {
                *nl = 0;
            }
        }
        hit = wcsstr(t2, wn);
        if (hit)
        {
            int p = (int)(hit - t2);
            const wchar_t* ev = wcsstr(t2 + p, L"Evt_end();");
            if (ev)
            {
                int q = (int)(ev - t2);
                ed_select(q, q + 10);
            }
        }
    }
    SetFocus(A.edit);
    check_now();
}

/* ------------------------------------------------------------------------- key / char hooks */

extern int ed_shift(void);

static void list_accept(void)
{
    int sel = (int)SendMessageW(g_list, LB_GETCURSEL, 0, 0);
    Ctx c;
    int pos = ed_sel(NULL, NULL);
    Item it;
    if (sel < 0 || sel >= g_nitems)
    {
        list_hide();
        return;
    }
    it = g_items[sel];
    ctx_at(pos, &c);
    list_hide();
    SendMessageW(A.edit, EM_STOPGROUPTYPING, 0, 0);
    if (it.is_op && c.depth > 0 && !c.call)
    {
        /* the word typed so far goes; the call template replaces it */
        ed_set_sel(c.word_start, pos);
        ed_replace_range(c.word_start, pos, L"", 0);
        ed_insert_call(it.insert);
        return;
    }
    {
        int wl;
        wchar_t* w = u8_to_w(it.insert, -1, &wl);
        if (w)
        {
            ed_replace_range(c.word_start, pos, w, wl - 1);
            free(w);
        }
    }
    SendMessageW(A.edit, EM_STOPGROUPTYPING, 0, 0);
}

int ed_assist_key(WPARAM vk)
{
    if (ed_complete_visible())
    {
        int cnt = (int)SendMessageW(g_list, LB_GETCOUNT, 0, 0);
        int cur = (int)SendMessageW(g_list, LB_GETCURSEL, 0, 0);
        switch (vk)
        {
        case VK_DOWN:
            SendMessageW(g_list, LB_SETCURSEL, (WPARAM)(cur + 1 < cnt ? cur + 1 : cur), 0);
            return 1;
        case VK_UP:
            SendMessageW(g_list, LB_SETCURSEL, (WPARAM)(cur > 0 ? cur - 1 : 0), 0);
            return 1;
        case VK_NEXT:
            SendMessageW(g_list, LB_SETCURSEL, (WPARAM)(cur + 9 < cnt ? cur + 9 : cnt - 1), 0);
            return 1;
        case VK_PRIOR:
            SendMessageW(g_list, LB_SETCURSEL, (WPARAM)(cur > 9 ? cur - 9 : 0), 0);
            return 1;
        case VK_RETURN:
        case VK_TAB:
            list_accept();
            return 1;
        case VK_ESCAPE:
            list_hide();
            return 1;
        case VK_LEFT:
        case VK_RIGHT:
        case VK_HOME:
        case VK_END:
            list_hide();
            return 0;
        default:
            break;
        }
    }
    if (vk == VK_ESCAPE)
    {
        int had = g_tm_active || (g_sig && IsWindowVisible(g_sig)) || (g_hov && IsWindowVisible(g_hov));
        g_tm_active = 0;
        tip_hide(g_sig);
        tip_hide(g_hov);
        return had;
    }
    if (vk == VK_TAB && g_tm_active)
    {
        tm_move(ed_shift() ? -1 : 1);
        return 1;
    }
    return 0;
}

void ed_assist_char(wchar_t c)
{
    if (A.in_set)
    {
        return;
    }
    tip_hide(g_hov);
    if (c == L';')
    {
        g_tm_active = 0;
    }
    if (c == L'(' || c == L',')
    {
        sig_update();
        list_hide();
        return;
    }
    if (c == L')')
    {
        sig_update();
        list_hide();
        return;
    }
    if (idc(c) || c == L'\b')
    {
        if (ed_complete_visible() || c != L'\b')
        {
            ed_show_complete(0);
        }
        return;
    }
    list_hide();
}

void ed_assist_hover_hide(void)
{
    list_hide();
    tip_hide(g_hov);
}

void ed_assist_hide(void)
{
    list_hide();
    tip_hide(g_sig);
    tip_hide(g_hov);
}

void ed_assist_selchange(void)
{
    if (g_tm_active)
    {
        int pos = ed_sel(NULL, NULL);
        Range r[40];
        int close = 0;
        int n = tm_args(r, 40, &close);
        if (n <= 0 || pos < g_tm_start || pos > close + 2)
        {
            g_tm_active = 0;
        }
    }
    if (g_sig && IsWindowVisible(g_sig))
    {
        sig_update();
    }
}

/* ------------------------------------------------------------------------------- hover */

static const char* diag_at(int pos)
{
    return ed_mark_message(pos);
}

static void describe_word(int a, int b, Tip* tip)
{
    int n;
    const wchar_t* t = ed_text(&n);
    char nm[96];
    int ln = b - a;
    const ScdOpDesc* d;
    int idx;
    w_to_a(t + a, ln < 95 ? ln : 95, nm, sizeof(nm));
    memset(tip, 0, sizeof(*tip));
    d = scd_op_find(nm);
    if (d)
    {
        const ScdOpDoc* od = scd_op_doc(nm);
        char body[1900];
        char sm[400];
        int k;
        op_signature(d, -1, tip->sig, 300, &tip->bold_a, &tip->bold_b);
        first_sentence(od ? od->summary : NULL, sm, sizeof(sm));
        k = snprintf(body, sizeof(body), "%s", sm);
        if (od && od->length_line)
        {
            k += snprintf(body + k, sizeof(body) - (size_t)k, "\n%s", od->length_line);
        }
        else
        {
            k += snprintf(body + k, sizeof(body) - (size_t)k, "\nRecord length %d bytes, opcode 0x%02X", d->len, d->op);
        }
        (void)k;
        u8w(body, tip->body, 2000);
        return;
    }
    {
        const ScdSymbol* sy = NULL;
        int ns;
        int i;
        scd_lock();
        ns = scd_symbols(&sy);
        for (i = 0; i < ns; i++)
        {
            if (!strcmp(sy[i].name, nm))
            {
                char sg[200];
                char body[600];
                const char* dc = scd_const_doc(nm);
                snprintf(sg, sizeof(sg), "%s = %ld (0x%lX)", nm, sy[i].val, sy[i].val);
                u8w(sg, tip->sig, 300);
                snprintf(body, sizeof(body), "%s%s%s", sy[i].group_name ? "group " : "", sy[i].group_name ? sy[i].group_name : "",
                         dc ? "" : "");
                if (dc)
                {
                    size_t l = strlen(body);
                    snprintf(body + l, sizeof(body) - l, "%s%s", l ? "\n" : "", dc);
                }
                u8w(body, tip->body, 2000);
                scd_unlock();
                return;
            }
        }
        scd_unlock();
    }
    {
        int bank;
        int bit;
        int shift;
        if (scd_flag_name_bit(nm, &bank, &bit, &shift))
        {
            char sg[200];
            char body[200];
            snprintf(sg, sizeof(sg), "%s", nm);
            u8w(sg, tip->sig, 300);
            snprintf(body, sizeof(body), "flag bank %d, bit index %d%s", bank, bit, shift < 0 ? " (written as a bare index name)" : "");
            u8w(body, tip->body, 2000);
            return;
        }
    }
    if (scd_script_kind(nm, &idx) >= 0)
    {
        int i;
        for (i = 0; i < A.n_fn; i++)
        {
            if (!strcmp(A.fn[i].name, nm))
            {
                char sg[200];
                char body[200];
                snprintf(sg, sizeof(sg), "%s", nm);
                u8w(sg, tip->sig, 300);
                if (A.fn[i].bytes >= 0)
                {
                    snprintf(body, sizeof(body), "%s script %d, %d bytes, defined at line %d", A.fn[i].kind ? "event" : "init", idx, A.fn[i].bytes,
                             A.fn[i].line);
                }
                else
                {
                    snprintf(body, sizeof(body), "%s script %d, defined at line %d", A.fn[i].kind ? "event" : "init", idx, A.fn[i].line);
                }
                u8w(body, tip->body, 2000);
                return;
            }
        }
    }
}

void ed_hover_at(int x, int y)
{
    POINTL p;
    LRESULT c;
    int pos;
    int a;
    int b;
    const char* dm;
    POINT sp;
    {
        POINT scr = {x, y};
        ClientToScreen(A.edit, &scr);
        if (WindowFromPoint(scr) != A.edit || (g_list && IsWindowVisible(g_list)))
        {
            return;
        }
        sp = scr;
    }
    p.x = x;
    p.y = y;
    c = SendMessageW(A.edit, EM_CHARFROMPOS, 0, (LPARAM)&p);
    pos = (int)(c & 0xFFFFFFFF);
    {
        POINT cp;
        int n;
        ed_text(&n);
        if (pos >= n)
        {
            return;
        }
        SendMessageW(A.edit, EM_POSFROMCHAR, (WPARAM)&cp, (LPARAM)pos);
        if (abs(cp.x - x) > dp(40) || abs(cp.y - y) > dp(40))
        {
            return;
        }
    }
    dm = diag_at(pos);
    memset(&g_tip_hov, 0, sizeof(g_tip_hov));
    if (dm)
    {
        u8w(dm, g_tip_hov.body, 2000);
    }
    else if (ed_word_at(pos, &a, &b))
    {
        describe_word(a, b, &g_tip_hov);
    }
    if (!g_tip_hov.sig[0] && !g_tip_hov.body[0])
    {
        tip_hide(g_hov);
        return;
    }
    tip_show(g_hov, sp.x + dp(12), sp.y + dp(18), 0);
}

void ed_assist_mouse(int x, int y)
{
    if (abs(x - g_hov_x) > 2 || abs(y - g_hov_y) > 2)
    {
        g_hov_x = x;
        g_hov_y = y;
        tip_hide(g_hov);
        SetTimer(A.hwnd, TM_HOVER, 400, NULL);
    }
}

/* ----------------------------------------------------------------- help for the status bar */

int ed_op_at_caret(char* name, size_t cap)
{
    Ctx c;
    int pos = ed_sel(NULL, NULL);
    int n;
    ed_text(&n);
    ctx_at(pos, &c);
    if (c.word[0] && scd_op_find(c.word))
    {
        snprintf(name, cap, "%s", c.word);
        return 1;
    }
    {
        int a;
        int b;
        if (pos < n && ed_word_at(pos, &a, &b))
        {
            const wchar_t* t = ed_text(&n);
            char nm[64];
            w_to_a(t + a, b - a < 63 ? b - a : 63, nm, sizeof(nm));
            if (scd_op_find(nm))
            {
                snprintf(name, cap, "%s", nm);
                return 1;
            }
        }
    }
    if (c.call)
    {
        snprintf(name, cap, "%s", c.op);
        return 1;
    }
    return 0;
}

int ed_status_help(char* out, size_t cap)
{
    char op[64];
    const ScdOpDesc* d;
    const ScdOpDoc* od;
    char sm[200];
    int k;
    int i;
    if (!ed_op_at_caret(op, sizeof(op)))
    {
        return 0;
    }
    d = scd_op_find(op);
    if (!d)
    {
        return 0;
    }
    od = scd_op_doc(op);
    first_sentence(od ? od->summary : NULL, sm, sizeof(sm));
    k = snprintf(out, cap, "%s(", d->name);
    for (i = 0; i < d->nparam && k + 64 < (int)cap; i++)
    {
        k += snprintf(out + k, cap - (size_t)k, "%s%s", i ? ", " : "", d->param[i].name);
    }
    if (k > (int)cap - 2)
    {
        k = (int)cap - 2;
    }
    snprintf(out + k, cap - (size_t)k, ")%s%s", sm[0] ? " - " : "", sm);
    return 1;
}

int ed_assist_state(const char* what, char* out, size_t cap)
{
    out[0] = 0;
    if (!strcmp(what, "complete"))
    {
        if (!ed_complete_visible())
        {
            return 0;
        }
        ed_complete_items(out, cap);
        return 1;
    }
    if (!strcmp(what, "sighelp"))
    {
        if (!(g_sig && IsWindowVisible(g_sig)))
        {
            return 0;
        }
        {
            char a[400];
            char b[1000];
            wu8(g_tip_sig.sig, a, sizeof(a));
            wu8(g_tip_sig.body, b, sizeof(b));
            snprintf(out, cap, "%s\n%s", a, b);
        }
        return 1;
    }
    if (!strcmp(what, "hover"))
    {
        if (!(g_hov && IsWindowVisible(g_hov)))
        {
            return 0;
        }
        {
            char a[400];
            char b[1000];
            wu8(g_tip_hov.sig, a, sizeof(a));
            wu8(g_tip_hov.body, b, sizeof(b));
            snprintf(out, cap, "%s\n%s", a, b);
        }
        return 1;
    }
    if (!strcmp(what, "template"))
    {
        snprintf(out, cap, "%d %d", g_tm_active, g_tm_idx);
        return g_tm_active;
    }
    return 0;
}

/* ------------------------------------------------------------------------------ creation */

void ed_assist_theme(void)
{
    if (g_list)
    {
        dark_popup_theme(g_list);
        InvalidateRect(g_list, NULL, TRUE);
    }
}

void ed_assist_create(HWND parent)
{
    WNDCLASSEXW c;
    LOGFONTW lf;
    int px = MulDiv(9, dpi_of(), 72);
    memset(&c, 0, sizeof(c));
    c.cbSize = sizeof(c);
    c.hInstance = A.hinst;
    c.lpfnWndProc = tip_proc;
    c.hCursor = LoadCursorW(NULL, CURSOR_ARROW);
    c.lpszClassName = kTipClass;
    RegisterClassExW(&c);
    memset(&lf, 0, sizeof(lf));
    lf.lfHeight = -px;
    lf.lfCharSet = DEFAULT_CHARSET;
    lf.lfQuality = CLEARTYPE_QUALITY;
    wcscpy(lf.lfFaceName, L"Segoe UI");
    g_pfont = CreateFontIndirectW(&lf);
    lf.lfWeight = FW_BOLD;
    g_pbold = CreateFontIndirectW(&lf);
    g_list = CreateWindowExW(WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW | WS_EX_TOPMOST, L"LISTBOX", NULL,
                             WS_POPUP | WS_BORDER | WS_VSCROLL | LBS_NOTIFY | LBS_NOINTEGRALHEIGHT | LBS_USETABSTOPS | LBS_HASSTRINGS, 0, 0, 100, 100,
                             parent, NULL, A.hinst, NULL);
    SendMessageW(g_list, WM_SETFONT, (WPARAM)g_pfont, 0);
    {
        int tab = 100;
        SendMessageW(g_list, LB_SETTABSTOPS, 1, (LPARAM)&tab);
    }
    g_sig = CreateWindowExW(WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW | WS_EX_TOPMOST, kTipClass, NULL, WS_POPUP, 0, 0, 10, 10, parent, NULL, A.hinst, NULL);
    g_hov = CreateWindowExW(WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW | WS_EX_TOPMOST, kTipClass, NULL, WS_POPUP, 0, 0, 10, 10, parent, NULL, A.hinst, NULL);
    ui_round_window(g_list, 1);
    ui_round_window(g_sig, 1);
    ui_round_window(g_hov, 1);
}
