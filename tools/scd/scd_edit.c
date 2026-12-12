/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  tools\scd\scd_edit.c
 */

/*
    The editor control: a RichEdit 5 window that holds the script as plain text, coloured by this file.
    The text the core sees is UTF-8 with LF line ends; RichEdit holds UTF-16 with CR paragraph marks, and
    the conversion happens in ed_get_utf8, ed_set_utf8 and refresh_text only.

    Colouring never enters the undo stack (ITextDocument suspends undo while it formats) and only the
    characters whose style changed since the last pass are formatted: A.applied holds the style of every
    character, and an edit carries it over (the unchanged head and tail of the text keep their styles, the
    changed middle becomes unknown and is formatted again).
*/

#include <wctype.h>
#include <ctype.h>

#include "scd_gui.h"

/* ---------------------------------------------------------------------------- palette */

typedef struct
{
    COLORREF color;  // text colour
    int bold;        // 1 when drawn bold
    int italic;      // 1 when drawn italic
} ClassStyle;

static const ClassStyle kLight[C_NCLASS] = {
    {RGB(0x1E, 0x1E, 0x1E), 0, 0}, {RGB(0x00, 0x00, 0xC8), 0, 0}, {RGB(0x00, 0x70, 0x70), 0, 0}, {RGB(0xB3, 0x5A, 0x00), 0, 0},
    {RGB(0x7B, 0x2F, 0xA8), 0, 0}, {RGB(0x1E, 0x1E, 0x1E), 1, 0}, {RGB(0x80, 0x60, 0x00), 0, 0}, {RGB(0x2B, 0x7A, 0x2B), 0, 0},
    {RGB(0x7A, 0x7A, 0x7A), 0, 1}, {RGB(0xA0, 0x26, 0x7C), 0, 0}, {RGB(0xC0, 0x00, 0x00), 0, 0}, {RGB(0x2B, 0x7A, 0x2B), 0, 0}};

static const ClassStyle kDark[C_NCLASS] = {
    {RGB(0xD4, 0xD4, 0xD4), 0, 0}, {RGB(0x56, 0x9C, 0xD6), 0, 0}, {RGB(0x4E, 0xC9, 0xB0), 0, 0}, {RGB(0xE0, 0xA0, 0x60), 0, 0},
    {RGB(0xC5, 0x86, 0xC0), 0, 0}, {RGB(0xFF, 0xFF, 0xFF), 1, 0}, {RGB(0xD7, 0xBA, 0x7D), 0, 0}, {RGB(0xB5, 0xCE, 0xA8), 0, 0},
    {RGB(0x6A, 0x99, 0x55), 0, 1}, {RGB(0xBD, 0x63, 0xC5), 0, 0}, {RGB(0xF4, 0x87, 0x71), 0, 0}, {RGB(0xCE, 0x91, 0x78), 0, 0}};

COLORREF ed_color(int what)
{
    static const COLORREF light[] = {RGB(0xFF, 0xFF, 0xFF), RGB(0x1E, 0x1E, 0x1E), RGB(0xF3, 0xF3, 0xF3), RGB(0x8A, 0x8A, 0x8A),
                                     RGB(0x1E, 0x1E, 0x1E), RGB(0xD0, 0xD0, 0xD0), RGB(0xEE, 0xEE, 0xF2), RGB(0xE5, 0x14, 0x00),
                                     RGB(0xC8, 0xA0, 0x00), RGB(0xD8, 0xE8, 0xFF), RGB(0x66, 0x66, 0x66)};
    static const COLORREF dark[] = {RGB(0x1E, 0x1E, 0x1E), RGB(0xD4, 0xD4, 0xD4), RGB(0x25, 0x25, 0x26), RGB(0x85, 0x85, 0x85),
                                    RGB(0xC6, 0xC6, 0xC6), RGB(0x3C, 0x3C, 0x3C), RGB(0x2D, 0x2D, 0x30), RGB(0xF1, 0x4C, 0x4C),
                                    RGB(0xCC, 0xA7, 0x00), RGB(0x3A, 0x4A, 0x66), RGB(0x9A, 0x9A, 0x9A)};
    if (what < 0 || what > 10)
    {
        what = 1;
    }
    return A.dark ? dark[what] : light[what];
}

COLORREF ed_class_color(int cls)
{
    if (cls < 0 || cls >= C_NCLASS)
    {
        cls = 0;
    }
    return (A.dark ? kDark : kLight)[cls].color;
}

/* ------------------------------------------------------------------------------ state */

static WNDPROC g_old;
static const GUID kIID_ITextDocument = {0x8CC497C0, 0xA1DF, 0x11CE, {0x80, 0x98, 0x00, 0xAA, 0x00, 0x47, 0xBE, 0x5D}};
static ITextDocument* g_tom;
static int g_fmt;
static int g_swallow;
static int g_shift_sim;
static HFONT g_gfont;
static int g_gw;
static CHARRANGE g_sel0;
static int g_first0;
static POINT g_scroll0;
static int g_mod0;
static int g_tom_undo_ok = 1;
static unsigned long g_hl_ms;
static int g_fresh_text;
static unsigned g_clean_hash;
static int g_clean_pending;
static int g_force_dirty;
static unsigned text_hash(void);

/* hashes of the lines at the last open or save, and the lines of the current text that differ from them */
static unsigned* g_clean_lines;
static int g_clean_nlines;
static unsigned char* g_linemod;
static int g_linemod_n;
static int g_linemod_valid;
static void snapshot_clean_lines(void);

typedef struct
{
    int a, b;  // character range [a, b)
    int sev;   // SCD_SEV_*
    int line;  // 0-based line
    int diag;  // index into A.diags
} Mark;

static Mark* g_marks;
static int g_nmarks;
static int g_br[2] = {-1, -1};
static int g_br_bad;

static char** g_names;
static int g_nnames;

static const char* const kKeywords[] = {"if",     "else",  "for",    "while",  "do",    "switch", "case",   "default", "goto",
                                        "return", "break", "void",   "int",    "const", "unsigned", "char", "enum",    "extern",
                                        "continue", "static", "short", "long"};

/* ----------------------------------------------------------------------- name tables */

static int name_cmp(const void* a, const void* b)
{
    return strcmp(*(char* const*)a, *(char* const*)b);
}

void ed_headers_changed(void)
{
    const ScdSymbol* sy = NULL;
    int ns;
    int nf;
    ScdFlagName* fn;
    int i;
    int k = 0;
    for (i = 0; i < g_nnames; i++)
    {
        free(g_names[i]);
    }
    free(g_names);
    g_names = NULL;
    g_nnames = 0;
    scd_lock();
    ns = scd_symbols(&sy);
    nf = scd_flag_names(-1, NULL, 0);
    fn = (ScdFlagName*)calloc((size_t)nf + 1, sizeof(ScdFlagName));
    if (fn)
    {
        nf = scd_flag_names(-1, fn, nf);
    }
    else
    {
        nf = 0;
    }
    g_names = (char**)calloc((size_t)(ns + nf + 2), sizeof(char*));
    if (g_names)
    {
        for (i = 0; i < ns; i++)
        {
            g_names[k++] = _strdup(sy[i].name);
        }
        for (i = 0; i < nf; i++)
        {
            g_names[k++] = _strdup(fn[i].name);
        }
        g_names[k++] = _strdup("BIT");
        g_nnames = k;
        qsort(g_names, (size_t)k, sizeof(char*), name_cmp);
    }
    scd_unlock();
    free(fn);
}

int ed_is_const_name(const char* name)
{
    char* key = (char*)name;
    return g_nnames && bsearch(&key, g_names, (size_t)g_nnames, sizeof(char*), name_cmp) != NULL;
}

/* -------------------------------------------------------------------------- scanning */

static int is_idc(wchar_t c)
{
    return (c >= L'a' && c <= L'z') || (c >= L'A' && c <= L'Z') || (c >= L'0' && c <= L'9') || c == L'_';
}

static void fill(unsigned char* cls, int a, int b, int v)
{
    while (a < b)
    {
        cls[a++] = (unsigned char)v;
    }
}

static int classify_ident(const wchar_t* t, int a, int b)
{
    char nm[96];
    int i;
    int n = b - a;
    int idx;
    const ScdOpDesc* od;
    if (n >= (int)sizeof(nm) || n <= 0)
    {
        return C_TEXT;
    }
    for (i = 0; i < n; i++)
    {
        if (t[a + i] > 126)
        {
            return C_TEXT;
        }
        nm[i] = (char)t[a + i];
    }
    nm[n] = 0;
    for (i = 0; i < (int)(sizeof(kKeywords) / sizeof(kKeywords[0])); i++)
    {
        if (!strcmp(nm, kKeywords[i]))
        {
            return C_KEYWORD;
        }
    }
    if (nm[0] == 'L' && nm[1] == '_')
    {
        return C_LABEL;
    }
    if (scd_script_kind(nm, &idx) >= 0)
    {
        return C_SCRIPT;
    }
    od = scd_op_find(nm);
    if (od)
    {
        return od->is_pred ? C_PRED : C_OPCODE;
    }
    if (ed_is_const_name(nm))
    {
        return C_CONST;
    }
    return C_TEXT;
}

static void hl_scan(const wchar_t* t, int n, unsigned char* cls)
{
    int i = 0;
    int bol = 1;
    int start;
    while (i < n)
    {
        wchar_t c = t[i];
        if (c == L'\n')
        {
            cls[i++] = C_TEXT;
            bol = 1;
            continue;
        }
        if (c == L' ' || c == L'\t' || c == L'\r')
        {
            cls[i++] = C_TEXT;
            continue;
        }
        if (c == L'/' && i + 1 < n && t[i + 1] == L'/')
        {
            start = i;
            while (i < n && t[i] != L'\n')
            {
                i++;
            }
            fill(cls, start, i, C_COMMENT);
            continue;
        }
        if (c == L'/' && i + 1 < n && t[i + 1] == L'*')
        {
            start = i;
            i += 2;
            while (i < n && !(t[i] == L'*' && i + 1 < n && t[i + 1] == L'/'))
            {
                i++;
            }
            i = i < n ? i + 2 : n;
            fill(cls, start, i, C_COMMENT);
            bol = 0;
            continue;
        }
        if (c == L'#' && bol)
        {
            start = i;
            while (i < n && t[i] != L'\n')
            {
                if (t[i] == L'/' && i + 1 < n && (t[i + 1] == L'/' || t[i + 1] == L'*'))
                {
                    break;
                }
                i++;
            }
            fill(cls, start, i, C_PREPROC);
            bol = 0;
            continue;
        }
        bol = 0;
        if ((c >= L'a' && c <= L'z') || (c >= L'A' && c <= L'Z') || c == L'_')
        {
            start = i;
            while (i < n && is_idc(t[i]))
            {
                i++;
            }
            fill(cls, start, i, classify_ident(t, start, i));
            continue;
        }
        if (c >= L'0' && c <= L'9')
        {
            start = i;
            while (i < n && (is_idc(t[i]) || t[i] == L'.'))
            {
                i++;
            }
            fill(cls, start, i, C_NUMBER);
            continue;
        }
        if (c == L'"' || c == L'\'')
        {
            wchar_t q = c;
            start = i++;
            while (i < n && t[i] != q && t[i] != L'\n')
            {
                if (t[i] == L'\\' && i + 1 < n)
                {
                    i++;
                }
                i++;
            }
            if (i < n && t[i] == q)
            {
                i++;
            }
            fill(cls, start, i, q == L'\'' ? C_NUMBER : C_STRING);
            continue;
        }
        cls[i++] = C_TEXT;
    }
}

/* ------------------------------------------------------------------------------ text */

static void free_text_state(void)
{
    free(A.wtext);
    free(A.cls);
    free(A.applied);
    free(A.line_start);
    A.wtext = NULL;
    A.cls = NULL;
    A.applied = NULL;
    A.line_start = NULL;
    A.wlen = 0;
    A.applied_n = 0;
    A.n_lines = 0;
}

static void refresh_text(int force)
{
    GETTEXTLENGTHEX gl;
    GETTEXTEX gt;
    LRESULT n;
    wchar_t* w;
    int i;
    unsigned short* na;
    int p;
    int s;
    int nl;
    if (!force && A.wtext && A.wtext_gen == A.gen_edit)
    {
        return;
    }
    gl.flags = GTL_DEFAULT;
    gl.codepage = 1200;
    n = SendMessageW(A.edit, EM_GETTEXTLENGTHEX, (WPARAM)&gl, 0);
    if (n < 0)
    {
        n = 0;
    }
    w = (wchar_t*)malloc(((size_t)n + 2) * sizeof(wchar_t));
    if (!w)
    {
        return;
    }
    memset(&gt, 0, sizeof(gt));
    gt.cb = (DWORD)((n + 1) * (LRESULT)sizeof(wchar_t));
    gt.flags = GT_DEFAULT;
    gt.codepage = 1200;
    w[0] = 0;
    SendMessageW(A.edit, EM_GETTEXTEX, (WPARAM)&gt, (LPARAM)w);
    for (i = 0; i < (int)n; i++)
    {
        if (w[i] == L'\r' || w[i] == 0x0B)
        {
            w[i] = L'\n';
        }
    }
    w[n] = 0;
    /* carry the styles over an edit: unchanged head and tail keep theirs */
    na = (unsigned short*)malloc(((size_t)n + 1) * sizeof(unsigned short));
    if (!na)
    {
        free(w);
        return;
    }
    /* text that was just set carries the default format, which is the style of plain text */
    for (i = 0; i < (int)n; i++)
    {
        na[i] = g_fresh_text ? (unsigned short)C_TEXT : (unsigned short)ST_UNKNOWN;
    }
    g_fresh_text = 0;
    if (A.wtext && A.applied && A.applied_n == A.wlen)
    {
        int on = A.wlen;
        p = 0;
        while (p < on && p < (int)n && A.wtext[p] == w[p])
        {
            p++;
        }
        s = 0;
        while (s < on - p && s < (int)n - p && A.wtext[on - 1 - s] == w[n - 1 - s])
        {
            s++;
        }
        for (i = 0; i < p; i++)
        {
            na[i] = A.applied[i];
        }
        for (i = 0; i < s; i++)
        {
            na[n - 1 - i] = A.applied[on - 1 - i];
        }
    }
    free(A.wtext);
    free(A.applied);
    free(A.cls);
    free(A.line_start);
    A.wtext = w;
    A.wlen = (int)n;
    A.applied = na;
    A.applied_n = (int)n;
    A.cls = (unsigned char*)calloc((size_t)n + 1, 1);
    if (A.cls)
    {
        hl_scan(w, (int)n, A.cls);
    }
    nl = 1;
    for (i = 0; i < (int)n; i++)
    {
        if (w[i] == L'\n')
        {
            nl++;
        }
    }
    A.line_start = (int*)malloc(((size_t)nl + 1) * sizeof(int));
    if (A.line_start)
    {
        int k = 0;
        A.line_start[k++] = 0;
        for (i = 0; i < (int)n; i++)
        {
            if (w[i] == L'\n')
            {
                A.line_start[k++] = i + 1;
            }
        }
        A.line_start[k] = (int)n + 1;
        A.n_lines = nl;
    }
    A.wtext_gen = A.gen_edit;
}

const wchar_t* ed_text(int* len)
{
    refresh_text(0);
    if (len)
    {
        *len = A.wlen;
    }
    return A.wtext ? A.wtext : L"";
}

int ed_cls_at(int pos)
{
    refresh_text(0);
    if (!A.cls || pos < 0 || pos >= A.wlen)
    {
        return C_TEXT;
    }
    return A.cls[pos];
}

int ed_line_of(int pos)
{
    int lo = 0;
    int hi;
    refresh_text(0);
    if (!A.line_start || A.n_lines <= 0)
    {
        return 0;
    }
    hi = A.n_lines - 1;
    while (lo < hi)
    {
        int mid = (lo + hi + 1) / 2;
        if (A.line_start[mid] <= pos)
        {
            lo = mid;
        }
        else
        {
            hi = mid - 1;
        }
    }
    return lo;
}

int ed_line_start(int line)
{
    refresh_text(0);
    if (!A.line_start || line < 0)
    {
        return 0;
    }
    if (line >= A.n_lines)
    {
        return A.wlen;
    }
    return A.line_start[line];
}

int ed_line_len(int line)
{
    int s;
    int e;
    refresh_text(0);
    if (!A.line_start || line < 0 || line >= A.n_lines)
    {
        return 0;
    }
    s = A.line_start[line];
    e = line + 1 < A.n_lines ? A.line_start[line + 1] - 1 : A.wlen;
    return e - s;
}

int ed_indent_width(int line)
{
    int s = ed_line_start(line);
    int l = ed_line_len(line);
    int i = 0;
    while (i < l && A.wtext[s + i] == L' ')
    {
        i++;
    }
    return i;
}

int ed_line_count(void)
{
    refresh_text(0);
    return A.n_lines;
}

int ed_sel(int* a, int* b)
{
    CHARRANGE cr;
    SendMessageW(A.edit, EM_EXGETSEL, 0, (LPARAM)&cr);
    if (a)
    {
        *a = cr.cpMin;
    }
    if (b)
    {
        *b = cr.cpMax;
    }
    return cr.cpMax;
}

void ed_set_sel(int a, int b)
{
    CHARRANGE cr;
    cr.cpMin = a;
    cr.cpMax = b;
    SendMessageW(A.edit, EM_EXSETSEL, 0, (LPARAM)&cr);
}

void ed_select(int a, int b)
{
    ed_set_sel(a, b);
    SendMessageW(A.edit, EM_SCROLLCARET, 0, 0);
}

int ed_caret_line(int* col)
{
    int pos = ed_sel(NULL, NULL);
    int line = ed_line_of(pos);
    if (col)
    {
        *col = pos - ed_line_start(line) + 1;
    }
    return line + 1;
}

char* ed_get_utf8(int* len)
{
    int wl;
    const wchar_t* w;
    char* s;
    refresh_text(1);
    w = ed_text(&wl);
    s = w_to_u8(w, wl, len);
    return s;
}

void ed_set_utf8(const char* text, int len)
{
    int wl;
    wchar_t* w = u8_to_w(text, len, &wl);
    SETTEXTEX st;
    int i;
    if (!w)
    {
        return;
    }
    for (i = 0; i < wl; i++)
    {
        if (w[i] == L'\n')
        {
            w[i] = L'\r';
        }
    }
    st.flags = ST_DEFAULT;
    st.codepage = 1200;
    A.in_set++;
    ed_assist_hide();
    SendMessageW(A.edit, EM_SETTEXTEX, (WPARAM)&st, (LPARAM)w);
    SendMessageW(A.edit, EM_EMPTYUNDOBUFFER, 0, 0);
    SendMessageW(A.edit, EM_SETMODIFY, FALSE, 0);
    ed_set_sel(0, 0);
    SendMessageW(A.edit, EM_LINESCROLL, 0, -1000000);
    A.in_set--;
    g_clean_pending = 0;
    g_force_dirty = 0;
    free(w);
    free_text_state();
    free(g_marks);
    g_marks = NULL;
    g_nmarks = 0;
    g_br[0] = g_br[1] = -1;
    A.wtext_gen = (unsigned)-1;
    g_fresh_text = 1;
    ed_highlight(0);
    g_clean_hash = text_hash();
    snapshot_clean_lines();
    /* no notifications are handled while the text is set */
    status_caret();
    InvalidateRect(A.gutter, NULL, FALSE);
    layout();
}

/* hashes the text: the document is modified when the hash differs from the one at the last open or save, so
   undoing every edit makes it clean again */
static unsigned text_hash(void)
{
    unsigned h = 2166136261u;
    int i;
    refresh_text(0);
    for (i = 0; i < A.wlen; i++)
    {
        h = (h ^ (unsigned)A.wtext[i]) * 16777619u;
    }
    return h ^ (unsigned)A.wlen;
}

int ed_get_modify(void)
{
    unsigned h = text_hash();
    if (g_clean_pending)
    {
        g_clean_hash = h;
        g_clean_pending = 0;
    }
    return h != g_clean_hash || g_force_dirty;
}

void ed_set_modify(int m)
{
    if (m)
    {
        g_force_dirty = 1;
    }
    else
    {
        g_force_dirty = 0;
        g_clean_hash = text_hash();
        g_clean_pending = 0;
        snapshot_clean_lines();
        InvalidateRect(A.gutter, NULL, FALSE);
    }
    doc_update_title();
}

void ed_replace_range(int a, int b, const wchar_t* w, int wl)
{
    wchar_t* t = (wchar_t*)malloc(((size_t)wl + 1) * sizeof(wchar_t));
    int i;
    if (!t)
    {
        return;
    }
    for (i = 0; i < wl; i++)
    {
        t[i] = w[i] == L'\n' ? L'\r' : w[i];
    }
    t[wl] = 0;
    ed_set_sel(a, b);
    SendMessageW(A.edit, EM_REPLACESEL, TRUE, (LPARAM)t);
    free(t);
}

void ed_insert_text_at_caret(const char* text)
{
    int wl;
    wchar_t* w;
    int a;
    int b;
    if (!text)
    {
        return;
    }
    w = u8_to_w(text, -1, &wl);
    if (!w)
    {
        return;
    }
    ed_sel(&a, &b);
    ed_replace_range(a, b, w, wl > 0 ? wl - 1 : 0);
    free(w);
}

/* ------------------------------------------------------------------------ formatting */

static void begin_format(void)
{
    g_fmt++;
    g_mod0 = (int)SendMessageW(A.edit, EM_GETMODIFY, 0, 0);
    SendMessageW(A.edit, WM_SETREDRAW, FALSE, 0);
    SendMessageW(A.edit, EM_EXGETSEL, 0, (LPARAM)&g_sel0);
    g_first0 = (int)SendMessageW(A.edit, EM_GETFIRSTVISIBLELINE, 0, 0);
    SendMessageW(A.edit, EM_GETSCROLLPOS, 0, (LPARAM)&g_scroll0);
    SendMessageW(A.edit, EM_HIDESELECTION, TRUE, 0);
    if (g_tom)
    {
        long cnt = 0;
        ITextDocument_Undo(g_tom, tomSuspend, &cnt);
    }
}

static void end_format(void)
{
    int first;
    POINT pos;
    SendMessageW(A.edit, EM_EXSETSEL, 0, (LPARAM)&g_sel0);
    SendMessageW(A.edit, EM_HIDESELECTION, FALSE, 0);
    /* selecting the runs scrolls the view in both directions: put it back where it was */
    SendMessageW(A.edit, EM_GETSCROLLPOS, 0, (LPARAM)&pos);
    if (pos.x != g_scroll0.x || pos.y != g_scroll0.y)
    {
        SendMessageW(A.edit, EM_SETSCROLLPOS, 0, (LPARAM)&g_scroll0);
    }
    /* the first visible line is checked as well */
    first = (int)SendMessageW(A.edit, EM_GETFIRSTVISIBLELINE, 0, 0);
    if (first != g_first0)
    {
        SendMessageW(A.edit, EM_LINESCROLL, 0, g_first0 - first);
    }
    if (g_tom)
    {
        long cnt = 0;
        ITextDocument_Undo(g_tom, tomResume, &cnt);
    }
    SendMessageW(A.edit, EM_SETMODIFY, (WPARAM)g_mod0, 0);
    SendMessageW(A.edit, WM_SETREDRAW, TRUE, 0);
    InvalidateRect(A.edit, NULL, FALSE);
    g_fmt--;
}

static void fmt_run(int a, int b, unsigned short st)
{
    CHARRANGE cr;
    CHARFORMAT2W cf;
    const ClassStyle* cs;
    int cls = st & 0xFF;
    if (cls >= C_NCLASS)
    {
        cls = 0;
    }
    cs = &(A.dark ? kDark : kLight)[cls];
    cr.cpMin = a;
    cr.cpMax = b;
    SendMessageW(A.edit, EM_EXSETSEL, 0, (LPARAM)&cr);
    memset(&cf, 0, sizeof(cf));
    cf.cbSize = sizeof(cf);
    cf.dwMask = CFM_COLOR | CFM_BOLD | CFM_ITALIC | CFM_UNDERLINE | CFM_UNDERLINETYPE | CFM_BACKCOLOR;
    cf.crTextColor = cs->color;
    cf.dwEffects = (cs->bold ? CFE_BOLD : 0) | (cs->italic ? CFE_ITALIC : 0);
    if (st & ST_BRACKET)
    {
        cf.crBackColor = ed_color(9);
    }
    else if (st & ST_BAD_BRACKET)
    {
        cf.crBackColor = A.dark ? RGB(0x70, 0x20, 0x20) : RGB(0xFF, 0xC8, 0xC8);
    }
    else
    {
        cf.dwEffects |= CFE_AUTOBACKCOLOR;
    }
    if (st & (ST_ERR | ST_WARN))
    {
        cf.dwEffects |= CFE_UNDERLINE;
        cf.bUnderlineType = CFU_UNDERLINEWAVE;
        cf.bUnderlineColor = (BYTE)((st & ST_ERR) ? 6 : 7);
    }
    else
    {
        cf.bUnderlineType = CFU_UNDERLINENONE;
    }
    SendMessageW(A.edit, EM_SETCHARFORMAT, SCF_SELECTION, (LPARAM)&cf);
}

static int visible_char_range(int* a, int* b)
{
    RECT rc;
    POINTL p0;
    POINTL p1;
    LRESULT c0;
    LRESULT c1;
    GetClientRect(A.edit, &rc);
    p0.x = 0;
    p0.y = 0;
    p1.x = 0;
    p1.y = rc.bottom;
    c0 = SendMessageW(A.edit, EM_CHARFROMPOS, 0, (LPARAM)&p0);
    c1 = SendMessageW(A.edit, EM_CHARFROMPOS, 0, (LPARAM)&p1);
    *a = (int)(c0 & 0xFFFFFFFF);
    *b = (int)(c1 & 0xFFFFFFFF);
    return 1;
}

static int is_wsc(wchar_t c)
{
    return c == L' ' || c == L'\t' || c == L'\n' || c == L'\r';
}

/*
    formats the characters of [lo, hi) whose style differs from the wanted one

    want      wanted style of every character, starting at character a
    a         character index of want[0]
    lo, hi    character range to format
    deadline  tick count after which to stop, 0 for none
    returns   0 when the deadline stopped it early
 */
static int apply_runs(const unsigned short* want, int a, int lo, int hi, DWORD deadline)
{
    int i = lo;
    while (i < hi)
    {
        int j;
        int k;
        if (A.applied[i] == want[i - a])
        {
            i++;
            continue;
        }
        if (deadline && GetTickCount() > deadline)
        {
            return 0;
        }
        j = i + 1;
        while (j < hi && want[j - a] == want[i - a] && A.applied[j] != want[j - a])
        {
            j++;
        }
        fmt_run(i, j, want[i - a]);
        for (k = i; k < j; k++)
        {
            A.applied[k] = want[i - a];
        }
        i = j;
    }
    return 1;
}

void ed_highlight(int full)
{
    int a = 0;
    int b;
    int i;
    int n;
    int vis_a;
    int vis_b;
    unsigned short* want;
    unsigned short* ov;
    int base;
    DWORD t0 = GetTickCount();
    if (g_fmt || A.in_set || !A.edit)
    {
        return;
    }
    refresh_text(0);
    n = A.wlen;
    if (n <= 0 || !A.cls || !A.applied)
    {
        return;
    }
    b = n;
    vis_a = 0;
    vis_b = n;
    if (!full)
    {
        int c0;
        int c1;
        int l0;
        int l1;
        visible_char_range(&c0, &c1);
        vis_a = A.line_start[ed_line_of(c0)];
        vis_b = A.line_start[ed_line_of(c1) + 1 <= A.n_lines ? ed_line_of(c1) + 1 : A.n_lines];
        if (vis_b > n)
        {
            vis_b = n;
        }
        l0 = ed_line_of(c0) - 25;
        l1 = ed_line_of(c1) + 25;
        if (l0 < 0)
        {
            l0 = 0;
        }
        if (l1 >= A.n_lines)
        {
            l1 = A.n_lines - 1;
        }
        a = A.line_start[l0];
        b = l1 + 1 < A.n_lines ? A.line_start[l1 + 1] : n;
        if (b > n)
        {
            b = n;
        }
    }
    want = (unsigned short*)malloc(((size_t)(b - a) + 1) * sizeof(unsigned short));
    ov = (unsigned short*)calloc((size_t)(b - a) + 1, sizeof(unsigned short));
    if (!want || !ov)
    {
        free(want);
        free(ov);
        return;
    }
    for (i = 0; i < g_nmarks; i++)
    {
        int k;
        for (k = g_marks[i].a; k < g_marks[i].b; k++)
        {
            if (k >= a && k < b)
            {
                ov[k - a] |= (unsigned short)(g_marks[i].sev == SCD_SEV_ERROR ? ST_ERR : ST_WARN);
            }
        }
    }
    for (i = 0; i < 2; i++)
    {
        if (g_br[i] >= a && g_br[i] < b)
        {
            ov[g_br[i] - a] |= (unsigned short)(g_br_bad ? ST_BAD_BRACKET : ST_BRACKET);
        }
    }
    /* whitespace takes the class of the character before it, so runs are as long as the tokens */
    base = C_TEXT;
    for (i = a - 1; i >= 0 && i > a - 400; i--)
    {
        if (!is_wsc(A.wtext[i]))
        {
            base = A.cls[i];
            break;
        }
    }
    for (i = a; i < b; i++)
    {
        if (is_wsc(A.wtext[i]))
        {
            want[i - a] = (unsigned short)(base | ov[i - a]);
        }
        else
        {
            base = A.cls[i];
            want[i - a] = (unsigned short)(base | ov[i - a]);
        }
    }
    {
        int need = 0;
        for (i = a; i < b; i++)
        {
            if (A.applied[i] != want[i - a])
            {
                need = 1;
                break;
            }
        }
        if (need)
        {
            int done;
            DWORD deadline = t0 + 45;
            begin_format();
            /* the visible lines first, then the margin below and above while the time budget lasts */
            done = apply_runs(want, a, vis_a, vis_b, 0);
            if (done)
            {
                done = apply_runs(want, a, vis_b, b, deadline);
            }
            if (done)
            {
                done = apply_runs(want, a, a, vis_a, deadline);
            }
            end_format();
            if (!done)
            {
                SetTimer(A.hwnd, TM_HL, 4, NULL);
            }
        }
    }
    free(want);
    free(ov);
    g_hl_ms = GetTickCount() - t0;
    if ((long)g_hl_ms > A.hl_ms_max)
    {
        A.hl_ms_max = (long)g_hl_ms;
    }
}

static int key_down(int vk);

/* converts a 1-based UTF-8 byte column of a 0-based line to a character index of the text */
static int col_to_char(int line0, int col)
{
    int s = ed_line_start(line0);
    int l = ed_line_len(line0);
    int bytes = 0;
    int i = 0;
    while (i < l && bytes < col - 1)
    {
        wchar_t c = A.wtext[s + i];
        bytes += c < 0x80 ? 1 : c < 0x800 ? 2 : (c >= 0xD800 && c < 0xDC00) ? 4 : (c >= 0xDC00 && c < 0xE000) ? 0 : 3;
        i++;
    }
    return s + i;
}

void ed_set_marks(void)
{
    int i;
    const ScdDiagList* dl;
    char label[MAXP];
    free(g_marks);
    g_marks = NULL;
    g_nmarks = 0;
    if (!A.cur)
    {
        ed_highlight(0);
        return;
    }
    dl = &A.diags;
    snprintf(label, sizeof(label), "%s", A.doc.path[0] ? A.doc.path : "<untitled>");
    refresh_text(0);
    g_marks = (Mark*)calloc((size_t)dl->n + 1, sizeof(Mark));
    if (!g_marks)
    {
        return;
    }
    for (i = 0; i < dl->n; i++)
    {
        const ScdDiag* d = &dl->v[i];
        int l0;
        int a;
        int b;
        if (d->line <= 0 || d->sev == SCD_SEV_NOTE || (d->file[0] && strcmp(d->file, label) != 0))
        {
            continue;
        }
        l0 = d->line - 1;
        if (l0 >= A.n_lines)
        {
            continue;
        }
        if (d->col > 0)
        {
            a = col_to_char(l0, d->col);
            b = d->len > 0 ? col_to_char(l0, d->col + d->len) : a + 1;
        }
        else
        {
            a = ed_line_start(l0) + ed_indent_width(l0);
            b = ed_line_start(l0) + ed_line_len(l0);
        }
        if (b <= a)
        {
            b = a + 1;
        }
        if (b > A.wlen)
        {
            b = A.wlen;
        }
        if (a >= b)
        {
            continue;
        }
        g_marks[g_nmarks].a = a;
        g_marks[g_nmarks].b = b;
        g_marks[g_nmarks].sev = d->sev;
        g_marks[g_nmarks].line = l0;
        g_marks[g_nmarks].diag = i;
        g_nmarks++;
    }
    ed_highlight(0);
}

const char* ed_mark_message(int pos)
{
    int i;
    if (!A.cur)
    {
        return NULL;
    }
    for (i = 0; i < g_nmarks; i++)
    {
        if (pos >= g_marks[i].a && pos < g_marks[i].b && g_marks[i].diag < A.diags.n)
        {
            return A.diags.v[g_marks[i].diag].msg;
        }
    }
    return NULL;
}

int ed_shift(void)
{
    return key_down(VK_SHIFT) || g_shift_sim;
}

void ed_clear_squiggles(void)
{
    free(g_marks);
    g_marks = NULL;
    g_nmarks = 0;
}

/* --------------------------------------------------------------------- bracket matching */

static int bracket_partner(int pos)
{
    wchar_t c = A.wtext[pos];
    int dir;
    wchar_t open;
    wchar_t close;
    int depth = 0;
    int i;
    int steps = 0;
    if (c == L'(' || c == L'{' || c == L'[')
    {
        dir = 1;
        open = c;
        close = c == L'(' ? L')' : c == L'{' ? L'}' : L']';
    }
    else
    {
        dir = -1;
        close = c;
        open = c == L')' ? L'(' : c == L'}' ? L'{' : L'[';
    }
    for (i = pos; i >= 0 && i < A.wlen && steps < 400000; i += dir, steps++)
    {
        int k = A.cls[i];
        if (k == C_COMMENT || k == C_PREPROC || k == C_STRING)
        {
            continue;
        }
        if (A.wtext[i] == (dir > 0 ? open : close))
        {
            depth++;
        }
        else if (A.wtext[i] == (dir > 0 ? close : open))
        {
            depth--;
            if (depth == 0)
            {
                return i;
            }
        }
    }
    return -1;
}

static int is_bracket(wchar_t c)
{
    return c == L'(' || c == L')' || c == L'{' || c == L'}' || c == L'[' || c == L']';
}

static void update_brackets(void)
{
    int pos = ed_sel(NULL, NULL);
    int at = -1;
    g_br[0] = g_br[1] = -1;
    g_br_bad = 0;
    refresh_text(0);
    if (!A.wtext || !A.cls)
    {
        return;
    }
    if (pos < A.wlen && is_bracket(A.wtext[pos]) && A.cls[pos] != C_COMMENT && A.cls[pos] != C_STRING)
    {
        at = pos;
    }
    else if (pos > 0 && pos <= A.wlen && is_bracket(A.wtext[pos - 1]) && A.cls[pos - 1] != C_COMMENT && A.cls[pos - 1] != C_STRING)
    {
        at = pos - 1;
    }
    if (at < 0)
    {
        return;
    }
    {
        int p = bracket_partner(at);
        g_br[0] = at;
        if (p >= 0)
        {
            g_br[1] = p;
        }
        else
        {
            g_br_bad = 1;
        }
    }
}

/* ------------------------------------------------------------------------------ changed lines */

static unsigned* hash_lines(int* count)
{
    unsigned* v;
    int i;
    refresh_text(0);
    *count = 0;
    if (!A.line_start || !A.wtext)
    {
        return NULL;
    }
    v = (unsigned*)malloc(((size_t)A.n_lines + 1) * sizeof(unsigned));
    if (!v)
    {
        return NULL;
    }
    for (i = 0; i < A.n_lines; i++)
    {
        unsigned h = 2166136261u;
        int k;
        for (k = A.line_start[i]; k < A.line_start[i + 1] - 1; k++)
        {
            h = (h ^ (unsigned)A.wtext[k]) * 16777619u;
        }
        v[i] = h;
    }
    *count = A.n_lines;
    return v;
}

static void snapshot_clean_lines(void)
{
    free(g_clean_lines);
    g_clean_lines = hash_lines(&g_clean_nlines);
    g_linemod_valid = 0;
}

/* marks the lines that are not part of the longest common subsequence of lines of the saved and the current
   text; the unchanged head and tail are trimmed first, and a very large middle part is marked as a whole */
static void compute_linemod(void)
{
    int n;
    unsigned* cur = hash_lines(&n);
    int m = g_clean_nlines;
    int p = 0;
    int s = 0;
    int nm;
    int mm;
    int i;
    free(g_linemod);
    g_linemod = (unsigned char*)calloc((size_t)n + 1, 1);
    g_linemod_n = n;
    g_linemod_valid = 1;
    if (!g_linemod || !cur)
    {
        free(cur);
        return;
    }
    while (p < n && p < m && cur[p] == g_clean_lines[p])
    {
        p++;
    }
    while (s < n - p && s < m - p && cur[n - 1 - s] == g_clean_lines[m - 1 - s])
    {
        s++;
    }
    nm = n - p - s;
    mm = m - p - s;
    if (nm == 0)
    {
        if (mm > 0 && p < n)
        {
            g_linemod[p] = 1;
        }
    }
    else if (mm == 0 || (double)nm * (double)mm > 6000000.0)
    {
        for (i = 0; i < nm; i++)
        {
            g_linemod[p + i] = 1;
        }
    }
    else
    {
        size_t w = (size_t)mm + 1;
        unsigned short* t = (unsigned short*)calloc((size_t)(nm + 1) * w, sizeof(unsigned short));
        const unsigned* a = cur + p;
        const unsigned* b = g_clean_lines + p;
        int j;
        if (!t)
        {
            for (i = 0; i < nm; i++)
            {
                g_linemod[p + i] = 1;
            }
        }
        else
        {
            for (i = nm - 1; i >= 0; i--)
            {
                for (j = mm - 1; j >= 0; j--)
                {
                    unsigned short down = t[(size_t)(i + 1) * w + (size_t)j];
                    unsigned short right = t[(size_t)i * w + (size_t)j + 1];
                    t[(size_t)i * w + (size_t)j] = a[i] == b[j] ? (unsigned short)(t[(size_t)(i + 1) * w + (size_t)j + 1] + 1) : (down > right ? down : right);
                }
            }
            i = 0;
            j = 0;
            while (i < nm)
            {
                if (j < mm && a[i] == b[j])
                {
                    i++;
                    j++;
                }
                else if (j >= mm || t[(size_t)(i + 1) * w + (size_t)j] >= t[(size_t)i * w + (size_t)j + 1])
                {
                    g_linemod[p + i] = 1;
                    i++;
                }
                else
                {
                    j++;
                }
            }
            free(t);
        }
    }
    free(cur);
}

int ed_line_changed(int line)
{
    if (!g_linemod_valid)
    {
        compute_linemod();
    }
    return g_linemod && line >= 0 && line < g_linemod_n && g_linemod[line];
}

/* ------------------------------------------------------------------------------ gutter */

static int char_w(void)
{
    HDC dc = GetDC(A.gutter);
    SIZE sz;
    HGDIOBJ old = SelectObject(dc, g_gfont ? g_gfont : A.ui_font);
    GetTextExtentPoint32W(dc, L"0", 1, &sz);
    SelectObject(dc, old);
    ReleaseDC(A.gutter, dc);
    return sz.cx;
}

int ed_gutter_width(void)
{
    int n = ed_line_count();
    int digits = 3;
    while (n >= 1000)
    {
        digits++;
        n /= 10;
    }
    g_gw = digits * char_w() + dp(26);
    return g_gw;
}

void ed_paint_gutter(HDC dc, RECT* rc)
{
    HBRUSH br = CreateSolidBrush(ed_color(2));
    int pos = ed_sel(NULL, NULL);
    int cur = ed_line_of(pos);
    POINTL p0;
    LRESULT c0;
    int line;
    HGDIOBJ old;
    TEXTMETRICW tm;
    int lh;
    int right;
    FillRect(dc, rc, br);
    DeleteObject(br);
    {
        HPEN pen = CreatePen(PS_SOLID, 1, ed_color(5));
        HGDIOBJ op = SelectObject(dc, pen);
        MoveToEx(dc, rc->right - 1, rc->top, NULL);
        LineTo(dc, rc->right - 1, rc->bottom);
        SelectObject(dc, op);
        DeleteObject(pen);
    }
    if (!A.line_start)
    {
        return;
    }
    old = SelectObject(dc, g_gfont ? g_gfont : A.ui_font);
    SetBkMode(dc, TRANSPARENT);
    GetTextMetricsW(dc, &tm);
    lh = tm.tmHeight;
    right = rc->right - dp(8);
    p0.x = 0;
    p0.y = 0;
    c0 = SendMessageW(A.edit, EM_CHARFROMPOS, 0, (LPARAM)&p0);
    line = ed_line_of((int)(c0 & 0xFFFFFFFF));
    for (; line < A.n_lines; line++)
    {
        POINT pt;
        wchar_t num[16];
        RECT tr;
        int i;
        int mark = -1;
        SendMessageW(A.edit, EM_POSFROMCHAR, (WPARAM)&pt, (LPARAM)A.line_start[line]);
        if (pt.y > rc->bottom)
        {
            break;
        }
        for (i = 0; i < g_nmarks; i++)
        {
            if (g_marks[i].line == line && (mark < 0 || g_marks[i].sev < mark))
            {
                mark = g_marks[i].sev;
            }
        }
        if (mark >= 0)
        {
            HBRUSH mb = CreateSolidBrush(mark == SCD_SEV_ERROR ? ed_color(7) : ed_color(8));
            HGDIOBJ ob = SelectObject(dc, mb);
            HGDIOBJ op = SelectObject(dc, GetStockObject(NULL_PEN));
            int d = dp(9);
            Ellipse(dc, dp(4), pt.y + (lh - d) / 2, dp(4) + d, pt.y + (lh - d) / 2 + d + 1);
            SelectObject(dc, op);
            SelectObject(dc, ob);
            DeleteObject(mb);
        }
        if (ed_line_changed(line))
        {
            HBRUSH cb = CreateSolidBrush(A.dark ? RGB(0x4E, 0xA1, 0xE8) : RGB(0x1F, 0x78, 0xD1));
            RECT bar;
            bar.left = rc->right - dp(5);
            bar.right = rc->right - dp(2);
            bar.top = pt.y;
            bar.bottom = pt.y + lh;
            FillRect(dc, &bar, cb);
            DeleteObject(cb);
        }
        swprintf(num, 16, L"%d", line + 1);
        SetTextColor(dc, line == cur ? ed_color(4) : ed_color(3));
        tr.left = 0;
        tr.right = right;
        tr.top = pt.y;
        tr.bottom = pt.y + lh;
        DrawTextW(dc, num, -1, &tr, DT_RIGHT | DT_TOP | DT_SINGLELINE | DT_NOPREFIX);
    }
    SelectObject(dc, old);
}

void ed_click_gutter(int y, int drag)
{
    POINTL p;
    LRESULT c;
    int line;
    int pos;
    static int anchor;
    p.x = 0;
    p.y = y;
    c = SendMessageW(A.edit, EM_CHARFROMPOS, 0, (LPARAM)&p);
    pos = (int)(c & 0xFFFFFFFF);
    line = ed_line_of(pos);
    if (!drag)
    {
        anchor = line;
    }
    {
        int l0 = line < anchor ? line : anchor;
        int l1 = line < anchor ? anchor : line;
        int a = ed_line_start(l0);
        int b = ed_line_start(l1) + ed_line_len(l1) + 1;
        if (b > A.wlen + 1)
        {
            b = A.wlen;
        }
        ed_set_sel(a, b);
    }
    SetFocus(A.edit);
}

int ed_screen_pos(int pos, POINT* pt)
{
    POINT p;
    SendMessageW(A.edit, EM_POSFROMCHAR, (WPARAM)&p, (LPARAM)pos);
    ClientToScreen(A.edit, &p);
    *pt = p;
    return 1;
}

/* ------------------------------------------------------------------------ editor commands */

static void block_lines(int* l0, int* l1)
{
    int a;
    int b;
    ed_sel(&a, &b);
    *l0 = ed_line_of(a);
    *l1 = ed_line_of(b);
    if (b > a && *l1 > *l0 && b == ed_line_start(*l1))
    {
        (*l1)--;
    }
}

/*
    indents, outdents or comments the selected lines

    mode      0 indent, 1 outdent, 2 toggle comment
 */
static void block_edit(int mode)
{
    int l0;
    int l1;
    int l;
    wchar_t* out;
    int on = 0;
    int a;
    int b;
    int all_comment = 1;
    int min_ind = 1 << 20;
    int any = 0;
    refresh_text(0);
    block_lines(&l0, &l1);
    a = ed_line_start(l0);
    b = ed_line_start(l1) + ed_line_len(l1);
    out = (wchar_t*)malloc(((size_t)(b - a) + (size_t)(l1 - l0 + 1) * 8 + 8) * sizeof(wchar_t));
    if (!out)
    {
        return;
    }
    if (mode == 2)
    {
        for (l = l0; l <= l1; l++)
        {
            int ind = ed_indent_width(l);
            int s = ed_line_start(l) + ind;
            if (ed_line_len(l) == ind)
            {
                continue;
            }
            any = 1;
            if (ind < min_ind)
            {
                min_ind = ind;
            }
            if (!(A.wtext[s] == L'/' && A.wtext[s + 1] == L'/'))
            {
                all_comment = 0;
            }
        }
        if (!any)
        {
            free(out);
            return;
        }
    }
    for (l = l0; l <= l1; l++)
    {
        int s = ed_line_start(l);
        int len = ed_line_len(l);
        int ind = ed_indent_width(l);
        int k;
        if (mode == 0)
        {
            if (len > 0)
            {
                for (k = 0; k < 4; k++)
                {
                    out[on++] = L' ';
                }
            }
            memcpy(out + on, A.wtext + s, (size_t)len * sizeof(wchar_t));
            on += len;
        }
        else if (mode == 1)
        {
            int rm = ind < 4 ? ind : 4;
            memcpy(out + on, A.wtext + s + rm, (size_t)(len - rm) * sizeof(wchar_t));
            on += len - rm;
        }
        else if (all_comment && len != ind)
        {
            int cs = s + ind;
            int rm = 2;
            if (len > ind + 2 && A.wtext[cs + 2] == L' ')
            {
                rm = 3;
            }
            memcpy(out + on, A.wtext + s, (size_t)ind * sizeof(wchar_t));
            on += ind;
            memcpy(out + on, A.wtext + cs + rm, (size_t)(len - ind - rm) * sizeof(wchar_t));
            on += len - ind - rm;
        }
        else if (len == ind)
        {
            memcpy(out + on, A.wtext + s, (size_t)len * sizeof(wchar_t));
            on += len;
        }
        else
        {
            memcpy(out + on, A.wtext + s, (size_t)min_ind * sizeof(wchar_t));
            on += min_ind;
            out[on++] = L'/';
            out[on++] = L'/';
            out[on++] = L' ';
            memcpy(out + on, A.wtext + s + min_ind, (size_t)(len - min_ind) * sizeof(wchar_t));
            on += len - min_ind;
        }
        if (l < l1)
        {
            out[on++] = L'\n';
        }
    }
    SendMessageW(A.edit, EM_STOPGROUPTYPING, 0, 0);
    ed_replace_range(a, b, out, on);
    ed_set_sel(a, a + on);
    SendMessageW(A.edit, EM_STOPGROUPTYPING, 0, 0);
    free(out);
}

static void dup_line(void)
{
    int l0;
    int l1;
    int a;
    int b;
    wchar_t* t;
    int n;
    refresh_text(0);
    block_lines(&l0, &l1);
    a = ed_line_start(l0);
    b = ed_line_start(l1) + ed_line_len(l1);
    n = b - a;
    t = (wchar_t*)malloc(((size_t)n + 2) * sizeof(wchar_t));
    if (!t)
    {
        return;
    }
    t[0] = L'\n';
    memcpy(t + 1, A.wtext + a, (size_t)n * sizeof(wchar_t));
    SendMessageW(A.edit, EM_STOPGROUPTYPING, 0, 0);
    ed_replace_range(b, b, t, n + 1);
    ed_set_sel(b + 1, b + 1 + n);
    SendMessageW(A.edit, EM_STOPGROUPTYPING, 0, 0);
    free(t);
}

static void goto_bracket(void)
{
    int pos;
    int at = -1;
    int p;
    refresh_text(0);
    pos = ed_sel(NULL, NULL);
    if (pos < A.wlen && is_bracket(A.wtext[pos]))
    {
        at = pos;
    }
    else if (pos > 0 && is_bracket(A.wtext[pos - 1]))
    {
        at = pos - 1;
    }
    if (at < 0)
    {
        return;
    }
    p = bracket_partner(at);
    if (p >= 0)
    {
        ed_select(p + 1, p + 1);
    }
}

void ed_cmd(int id)
{
    switch (id)
    {
    case ID_EDIT_COMMENT:
        block_edit(2);
        break;
    case ID_EDIT_INDENT:
        block_edit(0);
        break;
    case ID_EDIT_OUTDENT:
        block_edit(1);
        break;
    case ID_EDIT_DUPLINE:
        dup_line();
        break;
    case ID_EDIT_BRACKET:
        goto_bracket();
        break;
    default:
        break;
    }
}

/* ----------------------------------------------------------------------- notifications */

void ed_text_changed(void)
{
    int w;
    if (g_fmt || A.in_set)
    {
        return;
    }
    A.gen_edit++;
    g_linemod_valid = 0;
    /* the control reports the new selection before the change: only now is the line table read again */
    status_caret();
    ed_clear_squiggles();
    SetTimer(A.hwnd, TM_HL, 60, NULL);
    check_schedule();
    doc_update_title();
    w = g_gw;
    if (A.S.linenums)
    {
        refresh_text(0);
        if (ed_gutter_width() != w)
        {
            layout();
        }
    }
    InvalidateRect(A.gutter, NULL, FALSE);
    tb_state_update();
}

void ed_scrolled(void)
{
    if (g_fmt || A.in_set)
    {
        return;
    }
    InvalidateRect(A.gutter, NULL, FALSE);
    SetTimer(A.hwnd, TM_HL, 30, NULL);
    ed_assist_hover_hide();
}

void ed_caret_changed(void)
{
    if (g_fmt || A.in_set)
    {
        return;
    }
    update_brackets();
    SetTimer(A.hwnd, TM_HL, 40, NULL);
    SetTimer(A.hwnd, TM_OUTLINE, 150, NULL);
    SetTimer(A.hwnd, TM_BYTES, 100, NULL);
    InvalidateRect(A.gutter, NULL, FALSE);
    {
        char b[200];
        if (ed_status_help(b, sizeof(b)))
        {
            status_set(0, b);
        }
        else
        {
            status_set(0, "Ready");
        }
    }
    status_refresh();
    ed_assist_selchange();
}

/* --------------------------------------------------------------------------- go to */

void ed_goto(int line, int col, int len)
{
    int l0 = line - 1;
    int a;
    int b;
    refresh_text(0);
    if (l0 < 0)
    {
        l0 = 0;
    }
    if (l0 >= A.n_lines)
    {
        l0 = A.n_lines - 1;
    }
    a = col > 0 ? col_to_char(l0, col) : ed_line_start(l0);
    b = len > 0 ? col_to_char(l0, col + len) : a;
    ed_set_sel(a, b);
    SendMessageW(A.edit, EM_SCROLLCARET, 0, 0);
    SetFocus(A.edit);
}

void goto_line_col(int line, int col, int len)
{
    int first;
    int cur;
    ed_goto(line, col, len);
    /* a function opens near the top of the view */
    first = (int)SendMessageW(A.edit, EM_GETFIRSTVISIBLELINE, 0, 0);
    cur = (int)SendMessageW(A.edit, EM_LINEFROMCHAR, (WPARAM)ed_line_start(line - 1), 0);
    if (cur < first || cur > first + 40)
    {
        SendMessageW(A.edit, EM_LINESCROLL, 0, cur - first - 3);
    }
}

/* ------------------------------------------------------------------------- find/replace */

static int wchar_eq(wchar_t a, wchar_t b, int mc)
{
    if (mc)
    {
        return a == b;
    }
    return towlower(a) == towlower(b);
}

static int do_find(const wchar_t* what, int flags)
{
    FINDTEXTEXW ft;
    CHARRANGE sel;
    LRESULT r;
    int down = (flags & FR_DOWN) != 0;
    if (!what[0])
    {
        return 0;
    }
    SendMessageW(A.edit, EM_EXGETSEL, 0, (LPARAM)&sel);
    memset(&ft, 0, sizeof(ft));
    ft.lpstrText = what;
    if (down)
    {
        ft.chrg.cpMin = sel.cpMax;
        ft.chrg.cpMax = -1;
    }
    else
    {
        ft.chrg.cpMin = sel.cpMin;
        ft.chrg.cpMax = 0;
    }
    r = SendMessageW(A.edit, EM_FINDTEXTEXW, (WPARAM)(flags & (FR_DOWN | FR_MATCHCASE | FR_WHOLEWORD)), (LPARAM)&ft);
    if (r < 0)
    {
        int len;
        ed_text(&len);
        if (down)
        {
            ft.chrg.cpMin = 0;
            ft.chrg.cpMax = -1;
        }
        else
        {
            ft.chrg.cpMin = len;
            ft.chrg.cpMax = 0;
        }
        r = SendMessageW(A.edit, EM_FINDTEXTEXW, (WPARAM)(flags & (FR_DOWN | FR_MATCHCASE | FR_WHOLEWORD)), (LPARAM)&ft);
        if (r >= 0)
        {
            status_msg("Search wrapped around");
        }
    }
    if (r < 0)
    {
        status_msg("Not found: %ls", what);
        return 0;
    }
    ed_set_sel(ft.chrgText.cpMin, ft.chrgText.cpMax);
    SendMessageW(A.edit, EM_SCROLLCARET, 0, 0);
    return 1;
}

static int sel_matches(const wchar_t* what, int flags)
{
    int a;
    int b;
    int i;
    int n = (int)wcslen(what);
    ed_sel(&a, &b);
    refresh_text(0);
    if (b - a != n || n == 0)
    {
        return 0;
    }
    for (i = 0; i < n; i++)
    {
        if (!wchar_eq(A.wtext[a + i], what[i], (flags & FR_MATCHCASE) != 0))
        {
            return 0;
        }
    }
    return 1;
}

static int replace_all(const wchar_t* what, const wchar_t* with, int flags)
{
    int n;
    int wl = (int)wcslen(what);
    int rl = (int)wcslen(with);
    const wchar_t* t = ed_text(&n);
    wchar_t* out;
    int o = 0;
    int i = 0;
    int count = 0;
    SETTEXTEX st;
    if (wl == 0)
    {
        return 0;
    }
    out = (wchar_t*)malloc(((size_t)n + 1) * sizeof(wchar_t) + (size_t)(n / wl + 1) * (size_t)(rl + 1) * sizeof(wchar_t));
    if (!out)
    {
        return 0;
    }
    while (i < n)
    {
        int k = 0;
        int hit = 0;
        if (i + wl <= n)
        {
            hit = 1;
            for (k = 0; k < wl; k++)
            {
                if (!wchar_eq(t[i + k], what[k], (flags & FR_MATCHCASE) != 0))
                {
                    hit = 0;
                    break;
                }
            }
            if (hit && (flags & FR_WHOLEWORD))
            {
                if ((i > 0 && is_idc(t[i - 1])) || (i + wl < n && is_idc(t[i + wl])))
                {
                    hit = 0;
                }
            }
        }
        if (hit)
        {
            memcpy(out + o, with, (size_t)rl * sizeof(wchar_t));
            o += rl;
            i += wl;
            count++;
        }
        else
        {
            out[o++] = t[i++];
        }
    }
    out[o] = 0;
    if (count)
    {
        int j;
        for (j = 0; j < o; j++)
        {
            if (out[j] == L'\n')
            {
                out[j] = L'\r';
            }
        }
        SendMessageW(A.edit, EM_STOPGROUPTYPING, 0, 0);
        ed_set_sel(0, -1);
        st.flags = ST_KEEPUNDO | ST_SELECTION;
        st.codepage = 1200;
        SendMessageW(A.edit, EM_SETTEXTEX, (WPARAM)&st, (LPARAM)out);
        ed_set_sel(0, 0);
        SendMessageW(A.edit, EM_STOPGROUPTYPING, 0, 0);
    }
    free(out);
    status_msg("%d replacement%s", count, count == 1 ? "" : "s");
    return count;
}

int ed_find(const char* what, int match_case, int down)
{
    wchar_t w[256];
    u8w(what, w, 256);
    return do_find(w, (down ? FR_DOWN : 0) | (match_case ? FR_MATCHCASE : 0));
}

int ed_replace(const char* what, const char* with, int all)
{
    wchar_t a[256];
    wchar_t b[256];
    u8w(what, a, 256);
    u8w(with, b, 256);
    if (all)
    {
        return replace_all(a, b, FR_DOWN | FR_MATCHCASE);
    }
    if (!sel_matches(a, FR_MATCHCASE))
    {
        if (!do_find(a, FR_DOWN | FR_MATCHCASE))
        {
            return 0;
        }
    }
    {
        int s;
        int e;
        ed_sel(&s, &e);
        ed_replace_range(s, e, b, (int)wcslen(b));
    }
    return 1;
}

void ed_find_command(int id)
{
    if (id == ID_EDIT_FINDNEXT || id == ID_EDIT_FINDPREV)
    {
        if (!A.findbuf[0])
        {
            ed_find_command(ID_EDIT_FIND);
            return;
        }
        do_find(A.findbuf, (A.fr.Flags & (FR_MATCHCASE | FR_WHOLEWORD)) | (id == ID_EDIT_FINDNEXT ? FR_DOWN : 0));
        return;
    }
    {
        int a;
        int b;
        ed_sel(&a, &b);
        if (b > a && b - a < 200 && ed_line_of(a) == ed_line_of(b))
        {
            refresh_text(0);
            memcpy(A.findbuf, A.wtext + a, (size_t)(b - a) * sizeof(wchar_t));
            A.findbuf[b - a] = 0;
        }
    }
    if (A.find_dlg)
    {
        DestroyWindow(A.find_dlg);
        A.find_dlg = NULL;
    }
    if (A.test_mode)
    {
        return;
    }
    memset(&A.fr, 0, sizeof(A.fr));
    A.fr.lStructSize = sizeof(A.fr);
    A.fr.hwndOwner = A.hwnd;
    A.fr.Flags = FR_DOWN;
    A.fr.lpstrFindWhat = A.findbuf;
    A.fr.wFindWhatLen = 256;
    A.fr.lpstrReplaceWith = A.replbuf;
    A.fr.wReplaceWithLen = 256;
    A.find_dlg = id == ID_EDIT_REPLACE ? ReplaceTextW(&A.fr) : FindTextW(&A.fr);
    if (A.find_dlg)
    {
        dark_dialog(A.find_dlg);
    }
}

void ed_handle_findmsg(LPARAM lp)
{
    FINDREPLACEW* f = (FINDREPLACEW*)lp;
    if (f->Flags & FR_DIALOGTERM)
    {
        A.find_dlg = NULL;
        return;
    }
    if (f->Flags & FR_REPLACEALL)
    {
        replace_all(f->lpstrFindWhat, f->lpstrReplaceWith, f->Flags);
        return;
    }
    if (f->Flags & FR_REPLACE)
    {
        if (sel_matches(f->lpstrFindWhat, f->Flags))
        {
            int a;
            int b;
            ed_sel(&a, &b);
            ed_replace_range(a, b, f->lpstrReplaceWith, (int)wcslen(f->lpstrReplaceWith));
        }
        do_find(f->lpstrFindWhat, f->Flags | FR_DOWN);
        return;
    }
    if (f->Flags & FR_FINDNEXT)
    {
        do_find(f->lpstrFindWhat, f->Flags);
    }
}

/* ---------------------------------------------------------------------------- zoom, font */

void ed_zoom(int delta)
{
    static const int levels[] = {50, 67, 80, 90, 100, 110, 125, 150, 175, 200, 250, 300, 400};
    int i;
    int cur = 4;
    if (delta == 0)
    {
        A.S.zoom = 100;
    }
    else if (delta != -1000)
    {
        for (i = 0; i < (int)(sizeof(levels) / sizeof(levels[0])); i++)
        {
            if (levels[i] <= A.S.zoom)
            {
                cur = i;
            }
        }
        cur += delta;
        if (cur < 0)
        {
            cur = 0;
        }
        if (cur >= (int)(sizeof(levels) / sizeof(levels[0])))
        {
            cur = (int)(sizeof(levels) / sizeof(levels[0])) - 1;
        }
        A.S.zoom = levels[cur];
    }
    SendMessageW(A.edit, EM_SETZOOM, (WPARAM)A.S.zoom, 100);
    ed_set_font();
    layout();
    InvalidateRect(A.gutter, NULL, FALSE);
    ed_scrolled();
}

void ed_set_font(void)
{
    CHARFORMAT2W cf;
    LOGFONTW lf;
    int px;
    memset(&cf, 0, sizeof(cf));
    cf.cbSize = sizeof(cf);
    cf.dwMask = CFM_FACE | CFM_SIZE | CFM_CHARSET;
    wcsncpy(cf.szFaceName, A.S.font, LF_FACESIZE - 1);
    cf.yHeight = A.S.font_size * 20;
    cf.bCharSet = DEFAULT_CHARSET;
    cf.bPitchAndFamily = FIXED_PITCH | FF_MODERN;
    SendMessageW(A.edit, EM_SETCHARFORMAT, 0, (LPARAM)&cf);
    /* the font of the whole text is not an edit: it must not take an undo step or count as a change */
    g_fmt++;
    if (g_tom)
    {
        long cnt = 0;
        ITextDocument_Undo(g_tom, tomSuspend, &cnt);
    }
    SendMessageW(A.edit, EM_SETCHARFORMAT, SCF_ALL, (LPARAM)&cf);
    if (g_tom)
    {
        long cnt = 0;
        ITextDocument_Undo(g_tom, tomResume, &cnt);
    }
    g_fmt--;
    if (g_gfont)
    {
        DeleteObject(g_gfont);
    }
    memset(&lf, 0, sizeof(lf));
    px = MulDiv(A.S.font_size * A.S.zoom / 100, dpi_of(), 72);
    lf.lfHeight = -px;
    lf.lfCharSet = DEFAULT_CHARSET;
    lf.lfQuality = CLEARTYPE_QUALITY;
    wcsncpy(lf.lfFaceName, A.S.font, LF_FACESIZE - 1);
    g_gfont = CreateFontIndirectW(&lf);
    SendMessageW(A.edit, EM_SETMARGINS, EC_LEFTMARGIN, MAKELONG(dp(6), 0));
    InvalidateRect(A.gutter, NULL, FALSE);
}

void ed_word_wrap(int on)
{
    SendMessageW(A.edit, EM_SETTARGETDEVICE, 0, on ? 0 : 1);
    ed_scrolled();
}

void ed_apply_theme(void)
{
    CHARFORMAT2W cf;
    SendMessageW(A.edit, EM_SETBKGNDCOLOR, 0, (LPARAM)ed_color(0));
    memset(&cf, 0, sizeof(cf));
    cf.cbSize = sizeof(cf);
    cf.dwMask = CFM_COLOR;
    cf.crTextColor = ed_class_color(C_TEXT);
    SendMessageW(A.edit, EM_SETCHARFORMAT, 0, (LPARAM)&cf);
    SetWindowTheme(A.edit, A.dark ? L"DarkMode_Explorer" : L"Explorer", NULL);
    if (A.applied)
    {
        int i;
        for (i = 0; i < A.applied_n; i++)
        {
            A.applied[i] = ST_UNKNOWN;
        }
    }
    ed_assist_theme();
    ed_highlight(0);
    InvalidateRect(A.gutter, NULL, TRUE);
    InvalidateRect(A.caption, NULL, TRUE);
}

void ed_layout(int x, int y, int w, int h)
{
    SetWindowPos(A.edit, NULL, x, y, w, h, SWP_NOZORDER);
}

void ed_focus(void)
{
    SetFocus(A.edit);
}

void ed_destroy(void)
{
    if (g_tom)
    {
        ITextDocument_Release(g_tom);
        g_tom = NULL;
    }
    free_text_state();
    free(g_marks);
    g_marks = NULL;
}

/* ------------------------------------------------------------------------ key handling */

static int key_down(int vk)
{
    return (GetKeyState(vk) & 0x8000) != 0;
}

static void do_enter(void)
{
    int a;
    int b;
    int line;
    int ind;
    int s;
    int i;
    wchar_t prev = 0;
    wchar_t next = 0;
    wchar_t buf[400];
    int n = 0;
    int extra = 0;
    int between;
    refresh_text(0);
    ed_sel(&a, &b);
    line = ed_line_of(a);
    s = ed_line_start(line);
    ind = A.S.autoindent ? ed_indent_width(line) : 0;
    if (ind > a - s)
    {
        ind = a - s;
    }
    for (i = a - 1; i >= s; i--)
    {
        if (A.wtext[i] != L' ' && A.wtext[i] != L'\t')
        {
            prev = A.wtext[i];
            break;
        }
    }
    for (i = b; i < s + ed_line_len(line); i++)
    {
        if (A.wtext[i] != L' ' && A.wtext[i] != L'\t')
        {
            next = A.wtext[i];
            break;
        }
    }
    if (A.S.autoindent && prev == L'{')
    {
        extra = 4;
    }
    between = A.S.autoindent && prev == L'{' && next == L'}';
    if (ind + extra > 120)
    {
        ind = 120 - extra;
    }
    buf[n++] = L'\n';
    for (i = 0; i < ind + extra; i++)
    {
        buf[n++] = L' ';
    }
    if (between)
    {
        buf[n++] = L'\n';
        for (i = 0; i < ind; i++)
        {
            buf[n++] = L' ';
        }
    }
    SendMessageW(A.edit, EM_STOPGROUPTYPING, 0, 0);
    ed_replace_range(a, b, buf, n);
    if (between)
    {
        int p = a + 1 + ind + extra;
        ed_set_sel(p, p);
    }
    SendMessageW(A.edit, EM_STOPGROUPTYPING, 0, 0);
}

static void do_tab(int shift)
{
    int a;
    int b;
    refresh_text(0);
    ed_sel(&a, &b);
    if (shift)
    {
        block_edit(1);
        return;
    }
    if (ed_line_of(a) != ed_line_of(b))
    {
        block_edit(0);
        return;
    }
    {
        int s = ed_line_start(ed_line_of(a));
        int col = a - s;
        int n = 4 - col % 4;
        wchar_t sp[9] = L"        ";
        ed_replace_range(a, b, sp, n);
    }
}

static int do_backspace(void)
{
    int a;
    int b;
    int s;
    int i;
    refresh_text(0);
    ed_sel(&a, &b);
    if (a != b || !A.S.autoindent)
    {
        return 0;
    }
    s = ed_line_start(ed_line_of(a));
    if (a - s < 4 || (a - s) % 4 != 0)
    {
        return 0;
    }
    for (i = s; i < a; i++)
    {
        if (A.wtext[i] != L' ')
        {
            return 0;
        }
    }
    ed_replace_range(a - 4, a, L"", 0);
    return 1;
}

static void do_close_brace(void)
{
    int a;
    int b;
    int s;
    int i;
    refresh_text(0);
    ed_sel(&a, &b);
    if (a != b || !A.S.autoindent)
    {
        return;
    }
    s = ed_line_start(ed_line_of(a));
    if (a - s < 4)
    {
        return;
    }
    for (i = s; i < a; i++)
    {
        if (A.wtext[i] != L' ')
        {
            return;
        }
    }
    ed_replace_range(a - 4, a, L"", 0);
}

static LRESULT CALLBACK ed_proc(HWND h, UINT m, WPARAM wp, LPARAM lp)
{
    LRESULT r;
    switch (m)
    {
    case WM_PASTE:
        SendMessageW(h, EM_PASTESPECIAL, CF_UNICODETEXT, 0);
        return 0;
    case WM_KEYDOWN:
    {
        int ctrl = key_down(VK_CONTROL);
        int shift = key_down(VK_SHIFT);
        if (ed_assist_key(wp))
        {
            MSG msg;
            while (PeekMessageW(&msg, h, WM_CHAR, WM_CHAR, PM_REMOVE))
            {
            }
            return 0;
        }
        if (ctrl && (wp == 'B' || wp == 'I' || wp == 'U' || wp == 'E' || wp == 'L' || wp == 'R' || wp == 'K' || wp == 'Q' || wp == 'J'))
        {
            return 0;
        }
        if (ctrl && shift && wp != 'A' && wp != VK_LEFT && wp != VK_RIGHT && wp != VK_HOME && wp != VK_END && wp != VK_UP && wp != VK_DOWN)
        {
            return 0;
        }
        if (wp == VK_BACK && !ctrl && do_backspace())
        {
            return 0;
        }
        if (wp == VK_RETURN && shift)
        {
            return 0;
        }
        break;
    }
    case WM_CHAR:
        if (wp == L'\r')
        {
            do_enter();
            ed_assist_hide();
            return 0;
        }
        if (wp == L'\t')
        {
            do_tab(key_down(VK_SHIFT) || g_shift_sim);
            return 0;
        }
        if (wp == L'}')
        {
            do_close_brace();
        }
        if (wp == 0x7F || (wp < 32 && wp != L'\b'))
        {
            break;
        }
        r = CallWindowProcW(g_old, h, m, wp, lp);
        if (wp != L'\b')
        {
            ed_assist_char((wchar_t)wp);
        }
        else
        {
            ed_assist_char(L'\b');
        }
        return r;
    case WM_MOUSEWHEEL:
        if (key_down(VK_CONTROL))
        {
            ed_zoom((short)HIWORD(wp) > 0 ? 1 : -1);
            return 0;
        }
        r = CallWindowProcW(g_old, h, m, wp, lp);
        ed_scrolled();
        return r;
    case WM_VSCROLL:
    case WM_HSCROLL:
        r = CallWindowProcW(g_old, h, m, wp, lp);
        ed_scrolled();
        return r;
    case WM_MOUSEMOVE:
        ed_assist_mouse((short)LOWORD(lp), (short)HIWORD(lp));
        break;
    case WM_LBUTTONDOWN:
    case WM_RBUTTONDOWN:
        ed_assist_hide();
        break;
    case WM_KILLFOCUS:
        ed_assist_hide();
        break;
    case WM_DROPFILES:
        return SendMessageW(A.hwnd, WM_DROPFILES, wp, lp);
    case WM_SIZE:
        r = CallWindowProcW(g_old, h, m, wp, lp);
        InvalidateRect(A.gutter, NULL, FALSE);
        return r;
    default:
        break;
    }
    return CallWindowProcW(g_old, h, m, wp, lp);
}

void ed_key_spec(const char* spec)
{
    char s[64];
    char* p;
    int ctrl = 0;
    int shift = 0;
    int alt = 0;
    int vk = 0;
    snprintf(s, sizeof(s), "%s", spec);
    p = s;
    for (;;)
    {
        if (!_strnicmp(p, "ctrl+", 5))
        {
            ctrl = 1;
            p += 5;
        }
        else if (!_strnicmp(p, "shift+", 6))
        {
            shift = 1;
            p += 6;
        }
        else if (!_strnicmp(p, "alt+", 4))
        {
            alt = 1;
            p += 4;
        }
        else
        {
            break;
        }
    }
    if (!_stricmp(p, "Enter"))
    {
        vk = VK_RETURN;
    }
    else if (!_stricmp(p, "Tab"))
    {
        vk = VK_TAB;
    }
    else if (!_stricmp(p, "Esc") || !_stricmp(p, "Escape"))
    {
        vk = VK_ESCAPE;
    }
    else if (!_stricmp(p, "Space"))
    {
        vk = VK_SPACE;
    }
    else if (!_stricmp(p, "Backspace"))
    {
        vk = VK_BACK;
    }
    else if (!_stricmp(p, "Delete"))
    {
        vk = VK_DELETE;
    }
    else if (!_stricmp(p, "Up"))
    {
        vk = VK_UP;
    }
    else if (!_stricmp(p, "Down"))
    {
        vk = VK_DOWN;
    }
    else if (!_stricmp(p, "Left"))
    {
        vk = VK_LEFT;
    }
    else if (!_stricmp(p, "Right"))
    {
        vk = VK_RIGHT;
    }
    else if (!_stricmp(p, "Home"))
    {
        vk = VK_HOME;
    }
    else if (!_stricmp(p, "End"))
    {
        vk = VK_END;
    }
    else if ((p[0] == 'F' || p[0] == 'f') && p[1] >= '1' && p[1] <= '9')
    {
        vk = VK_F1 + atoi(p + 1) - 1;
    }
    else if (strlen(p) == 1)
    {
        vk = toupper((unsigned char)p[0]);
    }
    if (!vk)
    {
        return;
    }
    (void)alt;
    g_shift_sim = shift;
    SetFocus(A.edit);
    if (ctrl && !shift && vk == 'Z')
    {
        SendMessageW(A.edit, EM_UNDO, 0, 0);
        return;
    }
    if (ctrl && !shift && vk == 'Y')
    {
        SendMessageW(A.edit, EM_REDO, 0, 0);
        return;
    }
    if (ctrl || (vk >= VK_F1 && vk <= VK_F12))
    {
        int id = accel_lookup(vk, ctrl, shift);
        if (id)
        {
            cmd_dispatch(id);
        }
        return;
    }
    if (ed_assist_key((WPARAM)vk))
    {
        return;
    }
    g_shift_sim = shift;
    if (vk == VK_RETURN)
    {
        SendMessageW(A.edit, WM_CHAR, L'\r', 0);
    }
    else if (vk == VK_TAB)
    {
        SendMessageW(A.edit, WM_CHAR, L'\t', 0);
    }
    else if (vk == VK_SPACE)
    {
        SendMessageW(A.edit, WM_CHAR, L' ', 0);
    }
    else
    {
        SendMessageW(A.edit, WM_KEYDOWN, (WPARAM)vk, 0);
        SendMessageW(A.edit, WM_KEYUP, (WPARAM)vk, 0);
    }
    g_shift_sim = 0;
}

void ed_type_text(const wchar_t* w)
{
    SetFocus(A.edit);
    for (; *w; w++)
    {
        SendMessageW(A.edit, WM_CHAR, *w == L'\n' ? L'\r' : *w, 0);
    }
}

void ed_tom_check(char* out, size_t cap)
{
    snprintf(out, cap, "tom=%s undo_suspend=%s", g_tom ? "yes" : "no", g_tom_undo_ok ? "yes" : "no");
}

/* ----------------------------------------------------------------------------- creation */

int ed_create(HWND parent)
{
    IRichEditOle* ole = NULL;
    LRESULT opts;
    A.edit = CreateWindowExW(0, L"RICHEDIT50W", L"", WS_CHILD | WS_VISIBLE | WS_VSCROLL | WS_HSCROLL | ES_MULTILINE | ES_AUTOVSCROLL | ES_AUTOHSCROLL | ES_NOHIDESEL | ES_WANTRETURN,
                             0, 0, 0, 0, parent, (HMENU)(INT_PTR)ID_CTL_EDIT, A.hinst, NULL);
    if (!A.edit)
    {
        return 0;
    }
    SendMessageW(A.edit, EM_EXLIMITTEXT, 0, 0x7FFFFFF0);
    SendMessageW(A.edit, EM_SETTEXTMODE, TM_RICHTEXT | TM_MULTILEVELUNDO, 0);
    SendMessageW(A.edit, EM_SETUNDOLIMIT, 2000, 0);
    SendMessageW(A.edit, EM_SETEVENTMASK, 0, ENM_CHANGE | ENM_SELCHANGE | ENM_SCROLL | ENM_UPDATE);
    SendMessageW(A.edit, EM_AUTOURLDETECT, FALSE, 0);
    opts = SendMessageW(A.edit, EM_GETLANGOPTIONS, 0, 0);
    opts &= ~(LRESULT)(IMF_AUTOFONT | IMF_DUALFONT | IMF_AUTOKEYBOARD);
    SendMessageW(A.edit, EM_SETLANGOPTIONS, 0, opts);
    SendMessageW(A.edit, EM_SETTARGETDEVICE, 0, 1);
    SendMessageW(A.edit, EM_SETOPTIONS, ECOOP_OR, ECO_NOHIDESEL);
    DragAcceptFiles(A.edit, TRUE);
    g_old = (WNDPROC)SetWindowLongPtrW(A.edit, GWLP_WNDPROC, (LONG_PTR)ed_proc);
    if (SendMessageW(A.edit, EM_GETOLEINTERFACE, 0, (LPARAM)&ole) && ole)
    {
        ole->lpVtbl->QueryInterface(ole, &kIID_ITextDocument, (void**)&g_tom);
        ole->lpVtbl->Release(ole);
    }
    ed_headers_changed();
    ed_set_font();
    ed_assist_create(parent);
    g_clean_hash = text_hash();
    snapshot_clean_lines();
    return 1;
}
