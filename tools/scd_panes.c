/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  tools\scd_panes.c
 */

/*
    The docked panes: the outline, the opcode and constant browsers on the left; the problem list, the
    output log and the bytes view at the bottom. Every pane is a plain Win32 control that is shown or
    hidden by its tab, and fed from the result of the last check.
*/

#include <ctype.h>
#include <wctype.h>

#include "scd_gui.h"

#define HEX_ROW 74
#define LV_STYLE (WS_CHILD | WS_CLIPSIBLINGS | WS_BORDER | LVS_REPORT | LVS_SINGLESEL | LVS_SHOWSELALWAYS)

static HFONT g_mono;
static int g_tree_sync;
static int g_lv_sync;
static HTREEITEM g_root_init;
static HTREEITEM g_root_event;
static HTREEITEM g_root_other;

typedef struct
{
    char name[64];
    int len;
    int nparam;
    char summary[160];
    int construct;              /* 0 opcode, 1 language construct */
    int pred;
} OpRow;

static OpRow* g_ops;
static int g_nops;
static int* g_ops_vis;
static int g_nops_vis;

typedef struct
{
    char name[64];
    long val;
    char group[40];
    char doc[200];
    int bit_wrapped;
} ConstRow;

static ConstRow* g_consts;
static int g_nconsts;
static int* g_consts_vis;
static int g_nconsts_vis;
static char** g_group_names;
static int g_ngroups;

static int* g_prob_map;
static int g_nprob;

static ScdInsn* g_insn;
static int g_ninsn;
static int g_bytes_script = -1;
static int g_bytes_dirty = 1;
static int g_hex_base;
static int g_hex_rows;
static int g_hex_row_chars;

/* ----------------------------------------------------------------------------- helpers */

static void lv_col(HWND h, int i, const wchar_t* text, int w, int fmt)
{
    LVCOLUMNW c;
    memset(&c, 0, sizeof(c));
    c.mask = LVCF_TEXT | LVCF_WIDTH | LVCF_FMT;
    c.pszText = (LPWSTR)text;
    c.cx = dp(w);
    c.fmt = fmt;
    SendMessageW(h, LVM_INSERTCOLUMNW, (WPARAM)i, (LPARAM)&c);
}

static void lv_set(HWND h, int row, int col, const char* text)
{
    wchar_t w[600];
    LVITEMW it;
    u8w(text, w, 600);
    memset(&it, 0, sizeof(it));
    it.iItem = row;
    it.iSubItem = col;
    it.mask = LVIF_TEXT;
    it.pszText = w;
    if (col == 0)
    {
        SendMessageW(h, LVM_INSERTITEMW, 0, (LPARAM)&it);
    }
    else
    {
        SendMessageW(h, LVM_SETITEMW, 0, (LPARAM)&it);
    }
}

static HWND mk_list(int id)
{
    HWND h = CreateWindowExW(0, WC_LISTVIEWW, NULL, LV_STYLE, 0, 0, 0, 0, A.hwnd, (HMENU)(INT_PTR)id, A.hinst, NULL);
    SendMessageW(h, LVM_SETEXTENDEDLISTVIEWSTYLE, 0, LVS_EX_FULLROWSELECT | LVS_EX_DOUBLEBUFFER | LVS_EX_LABELTIP);
    return h;
}

static HWND mk_edit(int id, DWORD style)
{
    return CreateWindowExW(0, L"EDIT", NULL, WS_CHILD | WS_CLIPSIBLINGS | WS_BORDER | style, 0, 0, 0, 0, A.hwnd, (HMENU)(INT_PTR)id, A.hinst, NULL);
}

static void tab_add(HWND tab, int i, const wchar_t* text)
{
    TCITEMW t;
    memset(&t, 0, sizeof(t));
    t.mask = TCIF_TEXT;
    t.pszText = (LPWSTR)text;
    SendMessageW(tab, TCM_INSERTITEMW, (WPARAM)i, (LPARAM)&t);
}

static void copy_to_clipboard(const char* text)
{
    int wl;
    wchar_t* w = u8_to_w(text, -1, &wl);
    HGLOBAL g;
    if (!w)
    {
        return;
    }
    g = GlobalAlloc(GMEM_MOVEABLE, (size_t)wl * sizeof(wchar_t));
    if (g)
    {
        wchar_t* p = (wchar_t*)GlobalLock(g);
        if (p)
        {
            memcpy(p, w, (size_t)wl * sizeof(wchar_t));
            GlobalUnlock(g);
        }
        if (p && !A.test_mode && OpenClipboard(A.hwnd))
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

static int ci_contains(const char* hay, const char* needle)
{
    size_t n = strlen(hay);
    size_t m = strlen(needle);
    size_t i;
    size_t k;
    if (!m)
    {
        return 1;
    }
    for (i = 0; i + m <= n; i++)
    {
        for (k = 0; k < m; k++)
        {
            if (tolower((unsigned char)hay[i + k]) != tolower((unsigned char)needle[k]))
            {
                break;
            }
        }
        if (k == m)
        {
            return 1;
        }
    }
    return 0;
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

static char* crlf_dup(const char* s)
{
    size_t n = strlen(s);
    char* o = (char*)malloc(n * 2 + 1);
    size_t i;
    size_t k = 0;
    if (!o)
    {
        return NULL;
    }
    for (i = 0; i < n; i++)
    {
        if (s[i] == '\n')
        {
            o[k++] = '\r';
        }
        o[k++] = s[i];
    }
    o[k] = 0;
    return o;
}

static void set_edit_text(HWND h, const char* s)
{
    char* c = crlf_dup(s);
    wchar_t* w;
    if (!c)
    {
        return;
    }
    w = u8_to_w(c, -1, NULL);
    if (w)
    {
        SetWindowTextW(h, w);
        free(w);
    }
    free(c);
}

/* ------------------------------------------------------------------------------ outline */

static int fn_cmp_name(const OutFn* a, const OutFn* b)
{
    if (a->kind != b->kind)
    {
        return a->kind - b->kind;
    }
    return a->idx - b->idx;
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

void pn_outline_scan(void)
{
    int n;
    const wchar_t* t;
    int nl;
    int line;
    int depth = 0;
    int cap = 0;
    OutFn* v = NULL;
    int cnt = 0;
    int i;
    if (!A.edit)
    {
        return;
    }
    t = ed_text(&n);
    nl = ed_line_count();
    for (line = 0; line < nl; line++)
    {
        int s = ed_line_start(line);
        int l = ed_line_len(line);
        int d0 = depth;
        int j;
        if (d0 == 0 && l > 6 && !wcsncmp(t + s, L"void ", 5) && ed_cls_at(s) != C_COMMENT)
        {
            int p = s + 5;
            int e;
            int brace = -1;
            char nm[64];
            while (p < s + l && t[p] == L' ')
            {
                p++;
            }
            e = p;
            while (e < s + l && (iswalnum(t[e]) || t[e] == L'_'))
            {
                e++;
            }
            if (e > p && e - p < 60)
            {
                int q = e;
                int steps = 0;
                w_to_a(t + p, e - p, nm, sizeof(nm));
                /* a definition has { before any ; */
                while (q < n && steps < 600)
                {
                    int k = ed_cls_at(q);
                    if (k != C_COMMENT && k != C_PREPROC)
                    {
                        if (t[q] == L'{')
                        {
                            brace = q;
                            break;
                        }
                        if (t[q] == L';')
                        {
                            break;
                        }
                    }
                    q++;
                    steps++;
                }
                if (brace >= 0)
                {
                    int dd = 0;
                    int k;
                    int endpos = brace;
                    for (k = brace; k < n; k++)
                    {
                        int c = ed_cls_at(k);
                        if (c == C_COMMENT || c == C_PREPROC || c == C_STRING)
                        {
                            continue;
                        }
                        if (t[k] == L'{')
                        {
                            dd++;
                        }
                        else if (t[k] == L'}')
                        {
                            dd--;
                            if (dd == 0)
                            {
                                endpos = k;
                                break;
                            }
                        }
                    }
                    if (cnt >= cap)
                    {
                        OutFn* nv;
                        cap = cap ? cap * 2 : 32;
                        nv = (OutFn*)realloc(v, (size_t)cap * sizeof(OutFn));
                        if (!nv)
                        {
                            break;
                        }
                        v = nv;
                    }
                    memset(&v[cnt], 0, sizeof(OutFn));
                    snprintf(v[cnt].name, sizeof(v[cnt].name), "%s", nm);
                    v[cnt].kind = scd_script_kind(nm, &v[cnt].idx);
                    if (v[cnt].kind < 0)
                    {
                        v[cnt].idx = 0;
                    }
                    v[cnt].line = line + 1;
                    v[cnt].line_end = ed_line_of(endpos) + 1;
                    v[cnt].bytes = -1;
                    cnt++;
                }
            }
        }
        for (j = s; j < s + l; j++)
        {
            int c = ed_cls_at(j);
            if (c == C_COMMENT || c == C_PREPROC || c == C_STRING)
            {
                continue;
            }
            if (t[j] == L'{')
            {
                depth++;
            }
            else if (t[j] == L'}')
            {
                depth--;
            }
        }
    }
    free(A.fn);
    A.fn = v;
    A.n_fn = cnt;
    /* sizes and errors */
    for (i = 0; i < cnt; i++)
    {
        int k;
        if (A.good)
        {
            for (k = 0; k < A.good->n_scripts; k++)
            {
                if (!strcmp(A.good->scripts[k].name, A.fn[i].name))
                {
                    A.fn[i].bytes = A.good->scripts[k].len;
                }
            }
        }
        if (A.cur)
        {
            for (k = 0; k < A.diags.n; k++)
            {
                const ScdDiag* d = &A.diags.v[k];
                if (d->sev == SCD_SEV_ERROR && d->line >= A.fn[i].line && d->line <= A.fn[i].line_end &&
                    (!d->file[0] || !strcmp(d->file, A.doc.path[0] ? A.doc.path : "<untitled>")))
                {
                    A.fn[i].has_err = 1;
                }
            }
        }
    }
    /* index gaps within each block */
    {
        int kind;
        for (kind = 0; kind < 2; kind++)
        {
            int expect = 0;
            int pass;
            for (pass = 0; pass < cnt; pass++)
            {
                int best = -1;
                int b;
                for (b = 0; b < cnt; b++)
                {
                    if (A.fn[b].kind == kind && A.fn[b].idx >= expect && (best < 0 || fn_cmp_name(&A.fn[b], &A.fn[best]) < 0))
                    {
                        best = b;
                    }
                }
                if (best < 0)
                {
                    break;
                }
                if (A.fn[best].idx > expect)
                {
                    A.fn[best].missing = 1;
                }
                expect = A.fn[best].idx + 1;
            }
        }
    }
}

int pn_outline_count(void)
{
    return A.n_fn;
}

int pn_outline_find(const char* name, int* bytes)
{
    int i;
    for (i = 0; i < A.n_fn; i++)
    {
        if (!strcmp(A.fn[i].name, name))
        {
            if (bytes)
            {
                *bytes = A.fn[i].bytes;
            }
            return 1;
        }
    }
    return 0;
}

int pn_fn_at_line(int line)
{
    int i;
    for (i = 0; i < A.n_fn; i++)
    {
        if (line >= A.fn[i].line && line <= A.fn[i].line_end)
        {
            return i;
        }
    }
    return -1;
}

static HTREEITEM tree_add(HTREEITEM parent, const char* text, LPARAM lp)
{
    TVINSERTSTRUCTW is;
    wchar_t w[200];
    u8w(text, w, 200);
    memset(&is, 0, sizeof(is));
    is.hParent = parent;
    is.hInsertAfter = TVI_LAST;
    is.item.mask = TVIF_TEXT | TVIF_PARAM;
    is.item.pszText = w;
    is.item.lParam = lp;
    return (HTREEITEM)SendMessageW(A.tree, TVM_INSERTITEMW, 0, (LPARAM)&is);
}

void pn_update_outline(void)
{
    int i;
    int ni = 0;
    int ne = 0;
    int no = 0;
    int nv = 0;
    char t[120];
    char keep[64] = "";
    int order[256];
    int n = 0;
    int kind;
    if (!A.tree)
    {
        return;
    }
    {
        HTREEITEM sel = (HTREEITEM)SendMessageW(A.tree, TVM_GETNEXTITEM, TVGN_CARET, 0);
        if (sel)
        {
            TVITEMW it;
            memset(&it, 0, sizeof(it));
            it.mask = TVIF_PARAM;
            it.hItem = sel;
            SendMessageW(A.tree, TVM_GETITEMW, 0, (LPARAM)&it);
            if (it.lParam >= 0 && it.lParam < A.n_fn)
            {
                snprintf(keep, sizeof(keep), "%s", A.fn[it.lParam].name);
            }
        }
    }
    g_tree_sync++;
    SendMessageW(A.tree, WM_SETREDRAW, FALSE, 0);
    SendMessageW(A.tree, TVM_DELETEITEM, 0, (LPARAM)TVI_ROOT);
    for (i = 0; i < A.n_fn; i++)
    {
        if (A.fn[i].kind == 0)
        {
            ni++;
        }
        else if (A.fn[i].kind == 1)
        {
            ne++;
        }
        else if (A.fn[i].kind == 2)
        {
            nv++;
        }
        else
        {
            no++;
        }
    }
    /* groups: block 0, block 1 (RE2 event / RE1 main), RE1 event scripts, other functions */
    for (kind = 0; kind < 4; kind++)
    {
        int k = kind == 3 ? -1 : kind;
        HTREEITEM root;
        int cnt = kind == 0 ? ni : kind == 1 ? ne : kind == 2 ? nv : no;
        int pass;
        const char* l1 = scd_block_label(1);
        if (!cnt && kind >= 2)
        {
            continue;
        }
        snprintf(t, sizeof(t), "%s (%d)", kind == 0 ? "Init block" : kind == 1 ? (l1 && !strcmp(l1, "main") ? "Main block" : "Event block")
                 : kind == 2 ? "Event scripts" : "Other functions", cnt);
        root = tree_add(TVI_ROOT, t, -1);
        if (kind == 0)
        {
            g_root_init = root;
        }
        else if (kind == 1)
        {
            g_root_event = root;
        }
        else
        {
            g_root_other = root;
        }
        n = 0;
        for (i = 0; i < A.n_fn && n < 256; i++)
        {
            if (A.fn[i].kind == k)
            {
                order[n++] = i;
            }
        }
        for (pass = 0; pass < n; pass++)
        {
            int best = pass;
            int b;
            for (b = pass + 1; b < n; b++)
            {
                if (fn_cmp_name(&A.fn[order[b]], &A.fn[order[best]]) < 0 || (A.fn[order[b]].kind < 0 && A.fn[order[b]].line < A.fn[order[best]].line))
                {
                    best = b;
                }
            }
            {
                int tmp = order[pass];
                order[pass] = order[best];
                order[best] = tmp;
            }
        }
        for (pass = 0; pass < n; pass++)
        {
            const OutFn* f = &A.fn[order[pass]];
            char sz[40] = "";
            HTREEITEM it;
            if (f->bytes >= 0)
            {
                snprintf(sz, sizeof(sz), "   %d B", f->bytes);
            }
            snprintf(t, sizeof(t), "%s%s%s%s", f->name, sz, f->has_err ? "   !" : "", f->missing ? "   (index gap)" : "");
            it = tree_add(root, t, order[pass]);
            if (keep[0] && !strcmp(keep, f->name))
            {
                SendMessageW(A.tree, TVM_SELECTITEM, TVGN_CARET, (LPARAM)it);
            }
        }
        SendMessageW(A.tree, TVM_EXPAND, TVE_EXPAND, (LPARAM)root);
    }
    SendMessageW(A.tree, WM_SETREDRAW, TRUE, 0);
    InvalidateRect(A.tree, NULL, TRUE);
    g_tree_sync--;
}

static HTREEITEM tree_find_fn(int idx)
{
    HTREEITEM root = (HTREEITEM)SendMessageW(A.tree, TVM_GETNEXTITEM, TVGN_ROOT, 0);
    while (root)
    {
        HTREEITEM ch = (HTREEITEM)SendMessageW(A.tree, TVM_GETNEXTITEM, TVGN_CHILD, (LPARAM)root);
        while (ch)
        {
            TVITEMW it;
            memset(&it, 0, sizeof(it));
            it.mask = TVIF_PARAM;
            it.hItem = ch;
            SendMessageW(A.tree, TVM_GETITEMW, 0, (LPARAM)&it);
            if (it.lParam == idx)
            {
                return ch;
            }
            ch = (HTREEITEM)SendMessageW(A.tree, TVM_GETNEXTITEM, TVGN_NEXT, (LPARAM)ch);
        }
        root = (HTREEITEM)SendMessageW(A.tree, TVM_GETNEXTITEM, TVGN_NEXT, (LPARAM)root);
    }
    return NULL;
}

void pn_follow_caret(void)
{
    int line = ed_caret_line(NULL);
    int f = pn_fn_at_line(line);
    if (f >= 0 && A.tree)
    {
        HTREEITEM it = tree_find_fn(f);
        if (it)
        {
            g_tree_sync++;
            SendMessageW(A.tree, TVM_SELECTITEM, TVGN_CARET, (LPARAM)it);
            g_tree_sync--;
        }
    }
}

static int selected_fn(void)
{
    HTREEITEM sel = (HTREEITEM)SendMessageW(A.tree, TVM_GETNEXTITEM, TVGN_CARET, 0);
    TVITEMW it;
    if (!sel)
    {
        return -1;
    }
    memset(&it, 0, sizeof(it));
    it.mask = TVIF_PARAM;
    it.hItem = sel;
    SendMessageW(A.tree, TVM_GETITEMW, 0, (LPARAM)&it);
    return it.lParam >= 0 && it.lParam < A.n_fn ? (int)it.lParam : -1;
}

static void outline_dup(void)
{
    int f = selected_fn();
    int i;
    int max = -1;
    int kind;
    char nn[64];
    int n;
    const wchar_t* t;
    int a;
    int b;
    wchar_t* body;
    wchar_t wold[64];
    wchar_t wnew[64];
    wchar_t* hit;
    int total;
    if (f < 0 || A.fn[f].kind < 0)
    {
        return;
    }
    kind = A.fn[f].kind;
    for (i = 0; i < A.n_fn; i++)
    {
        if (A.fn[i].kind == kind && A.fn[i].idx > max)
        {
            max = A.fn[i].idx;
        }
    }
    snprintf(nn, sizeof(nn), "sce_%s_%02d", scd_block_label(kind) ? scd_block_label(kind) : "event", max + 1);
    t = ed_text(&n);
    a = ed_line_start(A.fn[f].line - 1);
    b = ed_line_start(A.fn[f].line_end - 1) + ed_line_len(A.fn[f].line_end - 1);
    body = (wchar_t*)malloc(((size_t)(b - a) + 4) * sizeof(wchar_t));
    if (!body)
    {
        return;
    }
    memcpy(body, t + a, (size_t)(b - a) * sizeof(wchar_t));
    body[b - a] = 0;
    u8w(A.fn[f].name, wold, 64);
    u8w(nn, wnew, 64);
    hit = wcsstr(body, wold);
    SendMessageW(A.edit, EM_STOPGROUPTYPING, 0, 0);
    total = n;
    {
        wchar_t* out = (wchar_t*)malloc(((size_t)(b - a) + 200) * sizeof(wchar_t));
        if (out && hit)
        {
            int k = 0;
            out[k++] = L'\n';
            if (n > 0 && t[n - 1] != L'\n')
            {
                out[k++] = L'\n';
            }
            memcpy(out + k, body, (size_t)(hit - body) * sizeof(wchar_t));
            k += (int)(hit - body);
            wcscpy(out + k, wnew);
            k += (int)wcslen(wnew);
            wcscpy(out + k, hit + wcslen(wold));
            k += (int)wcslen(hit + wcslen(wold));
            out[k++] = L'\n';
            ed_replace_range(total, total, out, k);
        }
        free(out);
    }
    free(body);
    SendMessageW(A.edit, EM_STOPGROUPTYPING, 0, 0);
    check_now();
    out_printf("Duplicated %s as %s (add a forward declaration if the compiler asks)", A.fn[f].name, nn);
}

static void outline_delete(void)
{
    int f = selected_fn();
    int i;
    int a;
    int b;
    char m[200];
    if (f < 0 || A.fn[f].kind < 0)
    {
        return;
    }
    for (i = 0; i < A.n_fn; i++)
    {
        if (A.fn[i].kind == A.fn[f].kind && A.fn[i].idx > A.fn[f].idx)
        {
            ui_msg("Only the last script of a block can be deleted: deleting a script in the middle would renumber the scripts the others refer to.",
                   "Delete script", MB_OK | MB_ICONINFORMATION);
            return;
        }
    }
    snprintf(m, sizeof(m), "Delete %s?", A.fn[f].name);
    if (ui_msg(m, "Delete script", MB_YESNO | MB_ICONQUESTION) != IDYES)
    {
        return;
    }
    a = ed_line_start(A.fn[f].line - 1);
    b = ed_line_start(A.fn[f].line_end - 1) + ed_line_len(A.fn[f].line_end - 1) + 1;
    {
        int n;
        const wchar_t* t = ed_text(&n);
        wchar_t decl[100];
        const wchar_t* d;
        wchar_t wn[64];
        u8w(A.fn[f].name, wn, 64);
        swprintf(decl, 100, L"void %ls(void);", wn);
        int da = -1;
        int dl = 0;
        d = wcsstr(t, decl);
        if (d && (int)(d - t) < a)
        {
            da = (int)(d - t);
            dl = (int)wcslen(decl);
            if (da > 0 && t[da - 1] == L'\n')
            {
                da--;
                dl++;
            }
        }
        SendMessageW(A.edit, EM_STOPGROUPTYPING, 0, 0);
        if (b > n)
        {
            b = n;
        }
        /* the later range first, so the earlier one keeps its position; t is not read after the first edit */
        ed_replace_range(a, b, L"", 0);
        if (da >= 0)
        {
            ed_replace_range(da, da + dl, L"", 0);
        }
        SendMessageW(A.edit, EM_STOPGROUPTYPING, 0, 0);
    }
    check_now();
}

/* -------------------------------------------------------------------------------- opcodes */

static const char* const kConstructs[][2] = {
    {"if / else", "if (term && term) { } else if (...) { } else { }    Ifel_ck, Else_ck, Endif"},
    {"while", "while (term && term || term) { }    While, Ewhile"},
    {"do / while", "do { } while (term && term || term);    Do, Edwhile"},
    {"for", "for (sce_i = 0; sce_i < N; sce_i++) { }    For, Next"},
    {"switch", "switch (V) { case N: ... break; default: ... }    Switch, Case, Default, Eswitch, Break"},
    {"goto / label", "goto L_xxxx;  L_xxxx:    Goto"},
    {"return", "return;    Return"},
    {"raw", "raw(...): the bytes of a script that cannot be written as structured code"},
};


static void ops_show_doc(int vis);

static void ops_filter(void)
{
    wchar_t wf[120];
    char f[120];
    int i;
    int pred_only = 0;
    const char* q;
    int row = 0;
    GetWindowTextW(A.opfilter, wf, 120);
    wu8(wf, f, sizeof(f));
    q = f;
    if (!strncmp(q, "p:", 2))
    {
        pred_only = 1;
        q += 2;
        while (*q == ' ')
        {
            q++;
        }
    }
    g_lv_sync++;
    SendMessageW(A.oplist, WM_SETREDRAW, FALSE, 0);
    SendMessageW(A.oplist, LVM_DELETEALLITEMS, 0, 0);
    free(g_ops_vis);
    g_ops_vis = (int*)malloc(((size_t)g_nops + 1) * sizeof(int));
    g_nops_vis = 0;
    for (i = 0; i < g_nops; i++)
    {
        char nm[16];
        if (pred_only && !g_ops[i].pred)
        {
            continue;
        }
        if (q[0] && !ci_contains(g_ops[i].name, q) && !ci_contains(g_ops[i].summary, q))
        {
            continue;
        }
        g_ops_vis[g_nops_vis++] = i;
        lv_set(A.oplist, row, 0, g_ops[i].name);
        if (g_ops[i].construct)
        {
            nm[0] = 0;
        }
        else
        {
            snprintf(nm, sizeof(nm), "%d", g_ops[i].len);
        }
        lv_set(A.oplist, row, 1, nm);
        snprintf(nm, sizeof(nm), "%d", g_ops[i].nparam);
        lv_set(A.oplist, row, 2, g_ops[i].construct ? "" : nm);
        lv_set(A.oplist, row, 3, g_ops[i].summary);
        row++;
    }
    SendMessageW(A.oplist, WM_SETREDRAW, TRUE, 0);
    g_lv_sync--;
    ops_show_doc(-1);
}

static void ops_build(void)
{
    int i;
    int n = scd_op_count();
    free(g_ops);
    g_ops = (OpRow*)calloc((size_t)n + 16, sizeof(OpRow));
    g_nops = 0;
    if (!g_ops)
    {
        return;
    }
    for (i = 0; i < n; i++)
    {
        const ScdOpDesc* d = scd_op_at(i);
        const ScdOpDoc* od;
        OpRow* r;
        if (!d->has_call)
        {
            continue;
        }
        r = &g_ops[g_nops++];
        snprintf(r->name, sizeof(r->name), "%s", d->name);
        r->len = d->len;
        r->nparam = d->nparam;
        r->pred = d->is_pred;
        od = scd_op_doc(d->name);
        first_sentence(od ? od->summary : NULL, r->summary, sizeof(r->summary));
    }
    for (i = 0; i < (int)(sizeof(kConstructs) / sizeof(kConstructs[0])); i++)
    {
        OpRow* r = &g_ops[g_nops++];
        snprintf(r->name, sizeof(r->name), "%s", kConstructs[i][0]);
        snprintf(r->summary, sizeof(r->summary), "%s", kConstructs[i][1]);
        r->construct = 1;
    }
}

static void ops_show_doc(int vis)
{
    char* buf;
    size_t cap = 6000;
    int k = 0;
    const OpRow* r;
    if (vis < 0 || vis >= g_nops_vis)
    {
        SetWindowTextW(A.opdoc, g_nops_vis ? L"Select an opcode to see its prototype, parameters and byte layout.\r\nDouble-click or Enter inserts a call at the caret."
                                           : L"No opcode matches the filter.");
        return;
    }
    r = &g_ops[g_ops_vis[vis]];
    buf = (char*)malloc(cap);
    if (!buf)
    {
        return;
    }
    buf[0] = 0;
    if (r->construct)
    {
        const char* ov = scd_overview_doc();
        k += snprintf(buf + k, cap - (size_t)k, "%s\n%s\n", r->name, r->summary);
        if (ov)
        {
            k += snprintf(buf + k, cap - (size_t)k, "\n%.4000s", ov);
        }
    }
    else
    {
        const ScdOpDoc* od = scd_op_doc(r->name);
        const ScdOpDesc* d = scd_op_find(r->name);
        if (d)
        {
            int i;
            k += snprintf(buf + k, cap - (size_t)k, "%s %s(", d->ret ? d->ret : "void", d->name);
            for (i = 0; i < d->nparam; i++)
            {
                k += snprintf(buf + k, cap - (size_t)k, "%s%s", i ? ", " : "", d->param[i].name);
            }
            k += snprintf(buf + k, cap - (size_t)k, ");   opcode 0x%02X, %d bytes\n\n", d->op, d->len);
        }
        if (od && od->full)
        {
            k += snprintf(buf + k, cap - (size_t)k, "%.5000s", od->full);
        }
        else if (od)
        {
            k += snprintf(buf + k, cap - (size_t)k, "%s\n", od->summary ? od->summary : "");
        }
        else
        {
            k += snprintf(buf + k, cap - (size_t)k, "(no documentation entry in SCD_OP.H)");
        }
    }
    set_edit_text(A.opdoc, buf);
    free(buf);
}

void pn_op_select(const char* name)
{
    int i;
    for (i = 0; i < g_nops_vis; i++)
    {
        if (!strcmp(g_ops[g_ops_vis[i]].name, name))
        {
            LVITEMW it;
            memset(&it, 0, sizeof(it));
            it.stateMask = LVIS_SELECTED | LVIS_FOCUSED;
            it.state = LVIS_SELECTED | LVIS_FOCUSED;
            SendMessageW(A.oplist, LVM_SETITEMSTATE, (WPARAM)i, (LPARAM)&it);
            SendMessageW(A.oplist, LVM_ENSUREVISIBLE, (WPARAM)i, FALSE);
            ops_show_doc(i);
            return;
        }
    }
}

void pn_filter_ops(const char* text)
{
    wchar_t w[120];
    u8w(text, w, 120);
    SetWindowTextW(A.opfilter, w);
    ops_filter();
}

void pn_opcodes_insert_selected(void)
{
    int sel = (int)SendMessageW(A.oplist, LVM_GETNEXTITEM, (WPARAM)-1, LVNI_SELECTED);
    const OpRow* r;
    if (sel < 0 || sel >= g_nops_vis)
    {
        return;
    }
    r = &g_ops[g_ops_vis[sel]];
    if (r->construct)
    {
        int id = 0;
        if (!strcmp(r->name, "if / else"))
        {
            id = ID_INS_IFELSE;
        }
        else if (!strcmp(r->name, "while"))
        {
            id = ID_INS_WHILE;
        }
        else if (!strcmp(r->name, "do / while"))
        {
            id = ID_INS_DO;
        }
        else if (!strcmp(r->name, "for"))
        {
            id = ID_INS_FOR;
        }
        else if (!strcmp(r->name, "switch"))
        {
            id = ID_INS_SWITCH;
        }
        else if (!strcmp(r->name, "goto / label"))
        {
            id = ID_INS_GOTO;
        }
        if (id)
        {
            ed_insert_snippet(id);
        }
        return;
    }
    ed_insert_call(r->name);
}

/* ------------------------------------------------------------------------------ constants */

static int cmp_const(const void* a, const void* b)
{
    const ConstRow* x = (const ConstRow*)a;
    const ConstRow* y = (const ConstRow*)b;
    int g = strcmp(x->group, y->group);
    if (g)
    {
        return g;
    }
    if (x->val != y->val)
    {
        return x->val < y->val ? -1 : 1;
    }
    return strcmp(x->name, y->name);
}

static void consts_filter(void)
{
    wchar_t wf[120];
    char f[120];
    int i;
    int row = 0;
    int gsel = (int)SendMessageW(A.cgroup, CB_GETCURSEL, 0, 0);
    const char* gname = gsel > 0 && gsel - 1 < g_ngroups ? g_group_names[gsel - 1] : NULL;
    GetWindowTextW(A.cfilter, wf, 120);
    wu8(wf, f, sizeof(f));
    g_lv_sync++;
    SendMessageW(A.clist, WM_SETREDRAW, FALSE, 0);
    SendMessageW(A.clist, LVM_DELETEALLITEMS, 0, 0);
    free(g_consts_vis);
    g_consts_vis = (int*)malloc(((size_t)g_nconsts + 1) * sizeof(int));
    g_nconsts_vis = 0;
    for (i = 0; i < g_nconsts && g_consts_vis; i++)
    {
        char v[64];
        const ConstRow* c = &g_consts[i];
        if (gname && strcmp(c->group, gname))
        {
            continue;
        }
        if (f[0] && !ci_contains(c->name, f) && !ci_contains(c->doc, f))
        {
            continue;
        }
        g_consts_vis[g_nconsts_vis++] = i;
        lv_set(A.clist, row, 0, c->name);
        if (c->val < -0x10000L || c->val > 0xFFFFL)
        {
            /* masks and addresses are read in hex; the decimal form would not fit the column */
            snprintf(v, sizeof(v), "0x%lX", (unsigned long)c->val);
        }
        else
        {
            snprintf(v, sizeof(v), "%ld (0x%lX)", c->val, (unsigned long)c->val);
        }
        lv_set(A.clist, row, 1, v);
        lv_set(A.clist, row, 2, c->group);
        lv_set(A.clist, row, 3, c->doc);
        row++;
    }
    SendMessageW(A.clist, WM_SETREDRAW, TRUE, 0);
    g_lv_sync--;
}

static void consts_build(void)
{
    const ScdSymbol* sy = NULL;
    int ns;
    int nf;
    ScdFlagName* fn;
    int i;
    int k = 0;
    int ng;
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
    free(g_consts);
    g_consts = (ConstRow*)calloc((size_t)(ns + nf + 1), sizeof(ConstRow));
    g_nconsts = 0;
    if (g_consts)
    {
        for (i = 0; i < ns; i++)
        {
            const char* dc = scd_const_doc(sy[i].name);
            ConstRow* c = &g_consts[k++];
            snprintf(c->name, sizeof(c->name), "%s", sy[i].name);
            c->val = sy[i].val;
            snprintf(c->group, sizeof(c->group), "%s", sy[i].group_name ? sy[i].group_name : "");
            if (dc)
            {
                first_sentence(dc, c->doc, sizeof(c->doc));
            }
        }
        for (i = 0; i < nf; i++)
        {
            ConstRow* c;
            int dup = 0;
            int j;
            for (j = 0; j < ns; j++)
            {
                if (!strcmp(sy[j].name, fn[i].name))
                {
                    dup = 1;
                    break;
                }
            }
            if (dup)
            {
                continue;
            }
            c = &g_consts[k++];
            snprintf(c->name, sizeof(c->name), "%s", fn[i].name);
            c->val = fn[i].bit;
            snprintf(c->group, sizeof(c->group), "FLAG bank %d", fn[i].bank);
            snprintf(c->doc, sizeof(c->doc), "bit index %d%s", fn[i].bit, fn[i].shift < 0 ? "" : " (written BIT(name))");
        }
        g_nconsts = k;
        qsort(g_consts, (size_t)k, sizeof(ConstRow), cmp_const);
    }
    /* group list */
    for (i = 0; i < g_ngroups; i++)
    {
        free(g_group_names[i]);
    }
    free(g_group_names);
    g_group_names = NULL;
    g_ngroups = 0;
    {
        char** names = (char**)calloc((size_t)g_nconsts + 1, sizeof(char*));
        for (i = 0; i < g_nconsts && names; i++)
        {
            int j;
            int have = 0;
            if (!g_consts[i].group[0])
            {
                continue;
            }
            for (j = 0; j < g_ngroups; j++)
            {
                if (!strcmp(names[j], g_consts[i].group))
                {
                    have = 1;
                    break;
                }
            }
            if (!have)
            {
                names[g_ngroups++] = _strdup(g_consts[i].group);
            }
        }
        g_group_names = names;
    }
    ng = scd_group_count();
    (void)ng;
    scd_unlock();
    free(fn);
    SendMessageW(A.cgroup, CB_RESETCONTENT, 0, 0);
    SendMessageW(A.cgroup, CB_ADDSTRING, 0, (LPARAM)L"(all groups)");
    for (i = 0; i < g_ngroups; i++)
    {
        wchar_t w[60];
        u8w(g_group_names[i], w, 60);
        SendMessageW(A.cgroup, CB_ADDSTRING, 0, (LPARAM)w);
    }
    SendMessageW(A.cgroup, CB_SETCURSEL, 0, 0);
}

static void consts_insert_selected(void)
{
    int sel = (int)SendMessageW(A.clist, LVM_GETNEXTITEM, (WPARAM)-1, LVNI_SELECTED);
    const ConstRow* c;
    char txt[100];
    int bank;
    int bit;
    int shift;
    if (sel < 0 || sel >= g_nconsts_vis)
    {
        return;
    }
    c = &g_consts[g_consts_vis[sel]];
    if (scd_flag_name_bit(c->name, &bank, &bit, &shift) && shift >= 0 && !strncmp(c->group, "FLAG", 4))
    {
        snprintf(txt, sizeof(txt), "BIT(%s)", c->name);
    }
    else
    {
        snprintf(txt, sizeof(txt), "%s", c->name);
    }
    ed_insert_text_at_caret(txt);
    ed_focus();
}

void pn_headers_loaded(void)
{
    ed_headers_changed();
    if (!A.oplist)
    {
        return;
    }
    ops_build();
    ops_filter();
    consts_build();
    consts_filter();
}

/* ------------------------------------------------------------------------------- problems */

static int prob_cmp(const void* a, const void* b)
{
    const ScdDiag* x = &A.diags.v[*(const int*)a];
    const ScdDiag* y = &A.diags.v[*(const int*)b];
    const char* label = A.doc.path[0] ? A.doc.path : "<untitled>";
    int fx = x->file[0] && strcmp(x->file, label) != 0;
    int fy = y->file[0] && strcmp(y->file, label) != 0;
    if (fx != fy)
    {
        return fx - fy;
    }
    if (x->line != y->line)
    {
        return x->line - y->line;
    }
    return x->col - y->col;
}

int pn_problem_count(int sev)
{
    return A.cur ? scd_diag_count(&A.diags, (ScdSeverity)sev) : 0;
}

int pn_problem_row_count(void)
{
    return g_nprob;
}

void pn_problem_row(int row, int* line, int* col, char* msg, size_t cap)
{
    if (row < 0 || row >= g_nprob)
    {
        return;
    }
    {
        const ScdDiag* d = &A.diags.v[g_prob_map[row]];
        if (line)
        {
            *line = d->line;
        }
        if (col)
        {
            *col = d->col;
        }
        if (msg)
        {
            snprintf(msg, cap, "%s", d->msg);
        }
    }
}

void pn_tab_labels(void)
{
    TCITEMW t;
    wchar_t w[40];
    int ne = pn_problem_count(SCD_SEV_ERROR);
    int nw = pn_problem_count(SCD_SEV_WARNING);
    int tot = ne + nw;
    if (!A.tabb)
    {
        return;
    }
    if (tot)
    {
        swprintf(w, 40, L"Problems (%d)", tot);
    }
    else
    {
        wcscpy(w, L"Problems");
    }
    memset(&t, 0, sizeof(t));
    t.mask = TCIF_TEXT;
    t.pszText = w;
    SendMessageW(A.tabb, TCM_SETITEMW, 0, (LPARAM)&t);
}

void pn_fill_problems(void)
{
    int i;
    int row = 0;
    const char* label = A.doc.path[0] ? A.doc.path : "<untitled>";
    free(g_prob_map);
    g_prob_map = NULL;
    g_nprob = 0;
    g_lv_sync++;
    SendMessageW(A.problems, WM_SETREDRAW, FALSE, 0);
    SendMessageW(A.problems, LVM_DELETEALLITEMS, 0, 0);
    if (A.cur && A.diags.n)
    {
        g_prob_map = (int*)malloc((size_t)A.diags.n * sizeof(int));
        for (i = 0; i < A.diags.n && g_prob_map; i++)
        {
            g_prob_map[i] = i;
        }
        g_nprob = g_prob_map ? A.diags.n : 0;
        if (g_prob_map)
        {
            qsort(g_prob_map, (size_t)g_nprob, sizeof(int), prob_cmp);
        }
        for (i = 0; i < g_nprob; i++)
        {
            const ScdDiag* d = &A.diags.v[g_prob_map[i]];
            char t[32];
            lv_set(A.problems, row, 0, d->sev == SCD_SEV_ERROR ? "error" : d->sev == SCD_SEV_WARNING ? "warning" : "note");
            snprintf(t, sizeof(t), "%d", d->line);
            lv_set(A.problems, row, 1, d->line ? t : "");
            snprintf(t, sizeof(t), "%d", d->col);
            lv_set(A.problems, row, 2, d->col ? t : "");
            if (!strncmp(d->msg, "cannot find include file", 24))
            {
                char hint[700];
                snprintf(hint, sizeof(hint), "%s  (set the header folder in Tools > Options)", d->msg);
                lv_set(A.problems, row, 3, hint);
            }
            else
            {
                lv_set(A.problems, row, 3, d->msg);
            }
            lv_set(A.problems, row, 4, !d->file[0] || !strcmp(d->file, label) ? path_name(label) : path_name(d->file));
            row++;
        }
    }
    SendMessageW(A.problems, WM_SETREDRAW, TRUE, 0);
    g_lv_sync--;
    pn_tab_labels();
}

static void problem_activate(int row)
{
    const ScdDiag* d;
    const char* label = A.doc.path[0] ? A.doc.path : "<untitled>";
    if (row < 0 || row >= g_nprob)
    {
        return;
    }
    d = &A.diags.v[g_prob_map[row]];
    if (!d->file[0] || !strcmp(d->file, label))
    {
        if (d->line > 0)
        {
            ed_goto(d->line, d->col, d->len);
        }
    }
    else if (!A.test_mode)
    {
        wchar_t w[MAXP + 20];
        wchar_t p[MAXP];
        u8w(d->file, p, MAXP);
        swprintf(w, MAXP + 20, L"/select,\"%ls\"", p);
        ShellExecuteW(NULL, L"open", L"explorer.exe", w, NULL, SW_SHOWNORMAL);
    }
}

void pn_select_problem(int row)
{
    LVITEMW it;
    if (row < 0 || row >= g_nprob)
    {
        return;
    }
    memset(&it, 0, sizeof(it));
    it.stateMask = LVIS_SELECTED | LVIS_FOCUSED;
    it.state = LVIS_SELECTED | LVIS_FOCUSED;
    g_lv_sync++;
    SendMessageW(A.problems, LVM_SETITEMSTATE, (WPARAM)row, (LPARAM)&it);
    SendMessageW(A.problems, LVM_ENSUREVISIBLE, (WPARAM)row, FALSE);
    g_lv_sync--;
    problem_activate(row);
}

void pn_next_problem(int dir)
{
    int line = ed_caret_line(NULL);
    int i;
    int pick = -1;
    if (g_nprob == 0)
    {
        status_msg("No problems");
        return;
    }
    if (dir > 0)
    {
        for (i = 0; i < g_nprob; i++)
        {
            const ScdDiag* d = &A.diags.v[g_prob_map[i]];
            if (d->line > line)
            {
                pick = i;
                break;
            }
        }
        if (pick < 0)
        {
            pick = 0;
        }
    }
    else
    {
        for (i = g_nprob - 1; i >= 0; i--)
        {
            const ScdDiag* d = &A.diags.v[g_prob_map[i]];
            if (d->line > 0 && d->line < line)
            {
                pick = i;
                break;
            }
        }
        if (pick < 0)
        {
            pick = g_nprob - 1;
        }
    }
    pn_select_problem(pick);
}

/* --------------------------------------------------------------------------------- output */

void pn_output_append(const char* text)
{
    wchar_t* w;
    int len;
    if (!A.output)
    {
        return;
    }
    w = u8_to_w(text, -1, NULL);
    if (!w)
    {
        return;
    }
    len = GetWindowTextLengthW(A.output);
    if (len > 400000)
    {
        SendMessageW(A.output, EM_SETSEL, 0, 100000);
        SendMessageW(A.output, EM_REPLACESEL, FALSE, (LPARAM)L"");
        len = GetWindowTextLengthW(A.output);
    }
    SendMessageW(A.output, EM_SETSEL, (WPARAM)len, (LPARAM)len);
    SendMessageW(A.output, EM_REPLACESEL, FALSE, (LPARAM)w);
    SendMessageW(A.output, EM_SCROLLCARET, 0, 0);
    free(w);
}

void pn_output_clear(void)
{
    if (A.output)
    {
        SetWindowTextW(A.output, L"");
    }
}

char* pn_output_text(void)
{
    int n = GetWindowTextLengthW(A.output);
    wchar_t* w = (wchar_t*)malloc(((size_t)n + 2) * sizeof(wchar_t));
    char* u;
    if (!w)
    {
        return NULL;
    }
    GetWindowTextW(A.output, w, n + 1);
    u = w_to_u8(w, -1, NULL);
    free(w);
    return u;
}

/* ---------------------------------------------------------------------------------- bytes */

static void hex_apply_theme(void)
{
    CHARFORMAT2W cf;
    SendMessageW(A.bytes_hex, EM_SETBKGNDCOLOR, 0, (LPARAM)ed_color(0));
    memset(&cf, 0, sizeof(cf));
    cf.cbSize = sizeof(cf);
    cf.dwMask = CFM_COLOR | CFM_FACE | CFM_SIZE;
    cf.crTextColor = ed_color(1);
    wcscpy(cf.szFaceName, L"Consolas");
    cf.yHeight = 180;
    SendMessageW(A.bytes_hex, EM_SETCHARFORMAT, SCF_ALL, (LPARAM)&cf);
    SendMessageW(A.bytes_hex, EM_SETCHARFORMAT, 0, (LPARAM)&cf);
}

/* The sections of the hex dump: the two blocks, then the RE1 event section (when there is one). */
static const ScdBuf* hex_blk(const ScdCompiled* c, int b)
{
    return b < 2 ? &c->blk[b] : &c->evt;
}

static void hex_title(int b, char* out, size_t cap)
{
    const char* l = scd_block_label(b);
    snprintf(out, cap, b < 2 ? "%s block" : "%s section", l ? l : (b ? "event" : "init"));
}

char* pn_hex_dump_text(void)
{
    size_t cap = 256;
    char* s;
    size_t k = 0;
    int b;
    int off = 0;
    const ScdCompiled* c = A.good;
    if (!c)
    {
        return _strdup("(no successful check yet)\n");
    }
    for (b = 0; b < 3; b++)
    {
        cap += (size_t)hex_blk(c, b)->n * 5 + 200;
    }
    s = (char*)malloc(cap);
    if (!s)
    {
        return NULL;
    }
    s[0] = 0;
    for (b = 0; b < 3; b++)
    {
        int i;
        char nm[40];
        const ScdBuf* bb = hex_blk(c, b);
        if (b == 2 && !bb->n)
        {
            break;
        }
        hex_title(b, nm, sizeof(nm));
        k += (size_t)snprintf(s + k, cap - k, "---- %s: %d bytes ----\n", nm, bb->n);
        for (i = 0; i < bb->n; i += 16)
        {
            int j;
            k += (size_t)snprintf(s + k, cap - k, "%04X: ", off + i);
            for (j = 0; j < 16; j++)
            {
                if (i + j < bb->n)
                {
                    k += (size_t)snprintf(s + k, cap - k, "%02X ", bb->p[i + j]);
                }
                else
                {
                    k += (size_t)snprintf(s + k, cap - k, "   ");
                }
            }
            k += (size_t)snprintf(s + k, cap - k, " |");
            for (j = 0; j < 16 && i + j < bb->n; j++)
            {
                unsigned char ch = bb->p[i + j];
                s[k++] = ch >= 32 && ch < 127 ? (char)ch : '.';
            }
            k += (size_t)snprintf(s + k, cap - k, "|\n");
        }
        off += bb->n;
    }
    return s;
}

/* character index in the hex dump text of the byte at SCD offset o */
static int hex_char_of(const char* text, int o, int* blk_out)
{
    const ScdCompiled* c = A.good;
    int b;
    int off = 0;
    int pos = 0;
    (void)text;
    for (b = 0; b < 3; b++)
    {
        int hdr;
        char line[100];
        char nm[40];
        const ScdBuf* bb = hex_blk(c, b);
        if (b == 2 && !bb->n)
        {
            break;
        }
        hex_title(b, nm, sizeof(nm));
        hdr = snprintf(line, sizeof(line), "---- %s: %d bytes ----\n", nm, bb->n);
        pos += hdr;
        if (o < off + bb->n)
        {
            int rel = o - off;
            int row = rel / 16;
            int col = rel % 16;
            if (blk_out)
            {
                *blk_out = b;
            }
            return pos + row * HEX_ROW + 6 + col * 3;
        }
        {
            int rows = (bb->n + 15) / 16;
            int last = bb->n - (rows ? (rows - 1) * 16 : 0);
            pos += (rows ? (rows - 1) : 0) * HEX_ROW;
            if (rows)
            {
                pos += 6 + 48 + 2 + last + 2;
                if (last < 16)
                {
                    /* the ascii field is written only for the bytes that exist */
                }
            }
        }
        off += bb->n;
    }
    return -1;
}

static int script_index_for_caret(void)
{
    int line = ed_caret_line(NULL);
    int f = pn_fn_at_line(line);
    int k;
    if (f < 0 || !A.good)
    {
        return -1;
    }
    for (k = 0; k < A.good->n_scripts; k++)
    {
        if (!strcmp(A.good->scripts[k].name, A.fn[f].name))
        {
            return k;
        }
    }
    return -1;
}

static void bytes_clear(void)
{
    SendMessageW(A.bytes_list, LVM_DELETEALLITEMS, 0, 0);
    free(g_insn);
    g_insn = NULL;
    g_ninsn = 0;
}

void pn_bytes_update(void)
{
    int sk;
    const ScdScriptInfo* si;
    char hdr[300];
    int blk0;
    int i;
    int rows = 0;
    if (!A.bytes_list)
    {
        return;
    }
    if (!IsWindowVisible(A.bytes_list) && A.S.bottomtab != 2)
    {
        g_bytes_dirty = 1;
        return;
    }
    g_bytes_dirty = 0;
    bytes_clear();
    if (!A.good)
    {
        SetWindowTextW(A.bytes_hdr, L"No successful check yet");
        SetWindowTextW(A.bytes_hex, L"");
        return;
    }
    sk = script_index_for_caret();
    g_lv_sync++;
    /* hex dump of the whole SCD */
    {
        char* txt = pn_hex_dump_text();
        if (txt)
        {
            wchar_t* w = u8_to_w(txt, -1, NULL);
            SETTEXTEX st;
            if (w)
            {
                int j;
                for (j = 0; w[j]; j++)
                {
                    if (w[j] == L'\n')
                    {
                        w[j] = L'\r';
                    }
                }
                st.flags = ST_DEFAULT;
                st.codepage = 1200;
                SendMessageW(A.bytes_hex, EM_SETTEXTEX, (WPARAM)&st, (LPARAM)w);
                hex_apply_theme();
                free(w);
            }
            free(txt);
        }
    }
    blk0 = A.good->blk[0].n;
    if (sk >= 0)
    {
        wchar_t wh[400];
        int ni = 0;
        int ne = 0;
        int k;
        si = &A.good->scripts[sk];
        for (k = 0; k < A.good->n_scripts; k++)
        {
            if (A.good->scripts[k].blk == 0)
            {
                ni++;
            }
            else if (A.good->scripts[k].blk == 1)
            {
                ne++;
            }
        }
        snprintf(hdr, sizeof(hdr), "%s - %s block, script %d - SCD offset 0x%04X, %d bytes (0x%X)%s", si->name,
                 scd_block_label(si->blk) ? scd_block_label(si->blk) : "event", si->idx,
                 (si->blk == 2 ? blk0 + A.good->blk[1].n : si->blk ? blk0 : 0) + si->off, si->len, si->len,
                 A.cur_ok ? "" : "    (from last successful check)");
        u8w(hdr, wh, 400);
        SetWindowTextW(A.bytes_hdr, wh);
        g_bytes_script = sk;
        if (si->blk < 2 && scd_disasm(A.good->blk[si->blk].p + si->off, si->len, si->blk, ni, ne, &g_insn, &g_ninsn) == 0 && g_insn)
        {
            for (i = 0; i < g_ninsn; i++)
            {
                char t[64];
                char hx[100];
                int j;
                int hk = 0;
                int nb = g_insn[i].len < 12 ? g_insn[i].len : 12;
                snprintf(t, sizeof(t), "0x%04X", g_insn[i].off);
                lv_set(A.bytes_list, rows, 0, t);
                snprintf(t, sizeof(t), "0x%04X", (si->blk ? blk0 : 0) + si->off + g_insn[i].off);
                lv_set(A.bytes_list, rows, 1, t);
                for (j = 0; j < nb; j++)
                {
                    hk += snprintf(hx + hk, sizeof(hx) - (size_t)hk, "%02X ", A.good->blk[si->blk].p[si->off + g_insn[i].off + j]);
                }
                if (g_insn[i].len > 12)
                {
                    snprintf(hx + hk, sizeof(hx) - (size_t)hk, "...");
                }
                lv_set(A.bytes_list, rows, 2, hx);
                lv_set(A.bytes_list, rows, 3, g_insn[i].text);
                rows++;
            }
        }
        /* highlight the script in the hex dump */
        {
            int a = (si->blk ? blk0 : 0) + si->off;
            int e = a + si->len;
            int o;
            CHARFORMAT2W cf;
            int row_end = -1;
            int first_vis = -1;
            memset(&cf, 0, sizeof(cf));
            cf.cbSize = sizeof(cf);
            cf.dwMask = CFM_BACKCOLOR;
            cf.crBackColor = ed_color(9);
            SendMessageW(A.bytes_hex, WM_SETREDRAW, FALSE, 0);
            for (o = a; o < e;)
            {
                int bb;
                int ch = hex_char_of(NULL, o, &bb);
                int sb = o;
                int rel;
                int r_end;
                if (ch < 0)
                {
                    break;
                }
                if (first_vis < 0)
                {
                    first_vis = ch;
                }
                /* extend to the end of this row or of the script */
                rel = (o - (bb ? blk0 : 0)) % 16;
                r_end = o + (16 - rel);
                if (r_end > e)
                {
                    r_end = e;
                }
                if (bb == 0 && r_end > blk0)
                {
                    r_end = blk0;
                }
                {
                    CHARRANGE cr;
                    cr.cpMin = ch;
                    cr.cpMax = ch + (r_end - sb) * 3 - 1;
                    SendMessageW(A.bytes_hex, EM_EXSETSEL, 0, (LPARAM)&cr);
                    SendMessageW(A.bytes_hex, EM_SETCHARFORMAT, SCF_SELECTION, (LPARAM)&cf);
                }
                o = r_end;
                row_end = o;
            }
            (void)row_end;
            if (first_vis >= 0)
            {
                CHARRANGE cr;
                cr.cpMin = first_vis;
                cr.cpMax = first_vis;
                SendMessageW(A.bytes_hex, EM_EXSETSEL, 0, (LPARAM)&cr);
                SendMessageW(A.bytes_hex, EM_SCROLLCARET, 0, 0);
            }
            SendMessageW(A.bytes_hex, WM_SETREDRAW, TRUE, 0);
            InvalidateRect(A.bytes_hex, NULL, TRUE);
        }
    }
    else
    {
        SetWindowTextW(A.bytes_hdr, L"Put the caret in a script to see its instructions");
        g_bytes_script = -1;
    }
    g_lv_sync--;
}

void pn_bytes_follow_caret(void)
{
    const ScdCompiled* c = A.good;
    int line;
    int col;
    int sk;
    int best = -1;
    int i;
    if (!c || !IsWindowVisible(A.bytes_list))
    {
        return;
    }
    sk = script_index_for_caret();
    if (sk != g_bytes_script || g_bytes_dirty)
    {
        pn_bytes_update();
    }
    if (sk < 0)
    {
        return;
    }
    line = ed_caret_line(&col);
    for (i = 0; i < c->n_map; i++)
    {
        const ScdMapEntry* m = &c->map[i];
        if (m->blk == c->scripts[sk].blk && m->idx == c->scripts[sk].idx)
        {
            if (m->line < line || (m->line == line && m->col <= col))
            {
                best = i;
            }
        }
    }
    if (best >= 0)
    {
        int off = c->map[best].off;
        for (i = 0; i < g_ninsn; i++)
        {
            if (off >= g_insn[i].off && off < g_insn[i].off + g_insn[i].len)
            {
                LVITEMW it;
                memset(&it, 0, sizeof(it));
                it.stateMask = LVIS_SELECTED | LVIS_FOCUSED;
                it.state = LVIS_SELECTED | LVIS_FOCUSED;
                g_lv_sync++;
                SendMessageW(A.bytes_list, LVM_SETITEMSTATE, (WPARAM)i, (LPARAM)&it);
                SendMessageW(A.bytes_list, LVM_ENSUREVISIBLE, (WPARAM)i, FALSE);
                g_lv_sync--;
                break;
            }
        }
    }
}

static void bytes_row_activate(int row)
{
    const ScdCompiled* c = A.good;
    int i;
    if (!c || row < 0 || row >= g_ninsn || g_bytes_script < 0)
    {
        return;
    }
    for (i = 0; i < c->n_map; i++)
    {
        const ScdMapEntry* m = &c->map[i];
        if (m->blk == c->scripts[g_bytes_script].blk && m->idx == c->scripts[g_bytes_script].idx && m->off == g_insn[row].off)
        {
            ed_goto(m->line, m->col, 0);
            return;
        }
    }
}

void pn_check_done(void)
{
    pn_update_outline();
    pn_fill_problems();
    pn_bytes_update();
    if (g_bytes_dirty == 0)
    {
        pn_bytes_follow_caret();
    }
}

/* -------------------------------------------------------------------------------- layout */

static void tab_display_rect(HWND tab, const RECT* rc, RECT* out)
{
    SetWindowPos(tab, NULL, rc->left, rc->top, rc->right - rc->left, rc->bottom - rc->top, SWP_NOZORDER);
    *out = *rc;
    out->right -= rc->left;
    out->bottom -= rc->top;
    out->left = 0;
    out->top = 0;
    SendMessageW(tab, TCM_ADJUSTRECT, FALSE, (LPARAM)out);
    out->left += rc->left;
    out->right += rc->left;
    out->top += rc->top;
    out->bottom += rc->top;
}

static void put(HWND h, int x, int y, int w, int hh)
{
    SetWindowPos(h, NULL, x, y, w > 0 ? w : 0, hh > 0 ? hh : 0, SWP_NOZORDER);
}

/* makes column col as wide as the list leaves it (at least minw), so the last columns are not cut off */
static void lv_fill(HWND h, int col, int minw)
{
    RECT rc;
    int used = 0;
    int c;
    int w;
    HWND hdr = (HWND)SendMessageW(h, LVM_GETHEADER, 0, 0);
    int ncol = hdr ? (int)SendMessageW(hdr, HDM_GETITEMCOUNT, 0, 0) : 0;
    GetClientRect(h, &rc);
    for (c = 0; c < ncol; c++)
    {
        if (c != col)
        {
            used += (int)SendMessageW(h, LVM_GETCOLUMNWIDTH, (WPARAM)c, 0);
        }
    }
    w = rc.right - used;
    if (w < dp(minw))
    {
        w = dp(minw);
    }
    if ((int)SendMessageW(h, LVM_GETCOLUMNWIDTH, (WPARAM)col, 0) != w)
    {
        SendMessageW(h, LVM_SETCOLUMNWIDTH, (WPARAM)col, (LPARAM)w);
    }
}

void pn_layout_left(RECT* rc)
{
    RECT d;
    int fh = dp(24);
    int w;
    int docH;
    tab_display_rect(A.tabl, rc, &d);
    w = d.right - d.left;
    put(A.tree, d.left, d.top, w, d.bottom - d.top);
    docH = (d.bottom - d.top) * 36 / 100;
    put(A.opfilter, d.left, d.top, w, fh);
    put(A.oplist, d.left, d.top + fh, w, d.bottom - d.top - fh - docH);
    put(A.opdoc, d.left, d.bottom - docH, w, docH);
    put(A.cfilter, d.left, d.top, w * 55 / 100, fh);
    put(A.cgroup, d.left + w * 55 / 100, d.top, w - w * 55 / 100, d.bottom - d.top < dp(300) ? d.bottom - d.top : dp(300));
    put(A.clist, d.left, d.top + fh, w, d.bottom - d.top - fh);
    lv_fill(A.oplist, 3, 120);
    lv_fill(A.clist, 3, 220);
}

void pn_layout_bottom(RECT* rc)
{
    RECT d;
    int w;
    int hh = dp(22);
    int lw;
    tab_display_rect(A.tabb, rc, &d);
    w = d.right - d.left;
    put(A.problems, d.left, d.top, w, d.bottom - d.top);
    put(A.output, d.left, d.top, w, d.bottom - d.top);
    put(A.bytes_hdr, d.left + dp(4), d.top, w - dp(8), hh);
    lw = w * 58 / 100;
    put(A.bytes_list, d.left, d.top + hh, lw, d.bottom - d.top - hh);
    put(A.bytes_hex, d.left + lw, d.top + hh, w - lw, d.bottom - d.top - hh);
    lv_fill(A.problems, 3, 240);
    lv_fill(A.bytes_list, 3, 200);
}

void pn_show_left(int tab)
{
    if (tab < 0 || tab > 2)
    {
        tab = 0;
    }
    A.S.lefttab = tab;
    SendMessageW(A.tabl, TCM_SETCURSEL, (WPARAM)tab, 0);
    ShowWindow(A.tree, tab == 0 ? SW_SHOW : SW_HIDE);
    ShowWindow(A.opfilter, tab == 1 ? SW_SHOW : SW_HIDE);
    ShowWindow(A.oplist, tab == 1 ? SW_SHOW : SW_HIDE);
    ShowWindow(A.opdoc, tab == 1 ? SW_SHOW : SW_HIDE);
    ShowWindow(A.cfilter, tab == 2 ? SW_SHOW : SW_HIDE);
    ShowWindow(A.cgroup, tab == 2 ? SW_SHOW : SW_HIDE);
    ShowWindow(A.clist, tab == 2 ? SW_SHOW : SW_HIDE);
    if (!A.S.showleft)
    {
        A.S.showleft = 1;
        layout();
    }
}

void pn_show_bottom(int tab)
{
    if (tab < 0 || tab > 2)
    {
        tab = 0;
    }
    A.S.bottomtab = tab;
    SendMessageW(A.tabb, TCM_SETCURSEL, (WPARAM)tab, 0);
    ShowWindow(A.problems, tab == 0 ? SW_SHOW : SW_HIDE);
    ShowWindow(A.output, tab == 1 ? SW_SHOW : SW_HIDE);
    ShowWindow(A.bytes_hdr, tab == 2 ? SW_SHOW : SW_HIDE);
    ShowWindow(A.bytes_list, tab == 2 ? SW_SHOW : SW_HIDE);
    ShowWindow(A.bytes_hex, tab == 2 ? SW_SHOW : SW_HIDE);
    if (!A.S.showbottom)
    {
        A.S.showbottom = 1;
        layout();
    }
    if (tab == 2)
    {
        pn_bytes_update();
    }
}

/* --------------------------------------------------------------------------- font, theme */

void pn_apply_font(void)
{
    LOGFONTW lf;
    if (g_mono)
    {
        DeleteObject(g_mono);
    }
    memset(&lf, 0, sizeof(lf));
    lf.lfHeight = -MulDiv(9, dpi_of(), 72);
    lf.lfCharSet = DEFAULT_CHARSET;
    lf.lfQuality = CLEARTYPE_QUALITY;
    wcscpy(lf.lfFaceName, L"Consolas");
    g_mono = CreateFontIndirectW(&lf);
    SendMessageW(A.output, WM_SETFONT, (WPARAM)g_mono, TRUE);
    SendMessageW(A.opdoc, WM_SETFONT, (WPARAM)g_mono, TRUE);
    SendMessageW(A.bytes_list, WM_SETFONT, (WPARAM)g_mono, TRUE);
    hex_apply_theme();
}

void pn_apply_theme(void)
{
    HWND lists[4];
    int i;
    const wchar_t* th = L"Explorer";
    COLORREF bg = ed_color(0);
    COLORREF fg = ed_color(1);
    if (!A.tree)
    {
        return;
    }
    SetWindowTheme(A.tree, th, NULL);
    SetWindowTheme(A.output, th, NULL);
    SetWindowTheme(A.opdoc, th, NULL);
    SetWindowTheme(A.cfilter, th, NULL);
    SetWindowTheme(A.opfilter, th, NULL);
    SetWindowTheme(A.cgroup, th, NULL);
    SendMessageW(A.tree, TVM_SETBKCOLOR, 0, (LPARAM)bg);
    SendMessageW(A.tree, TVM_SETTEXTCOLOR, 0, (LPARAM)fg);
    lists[0] = A.oplist;
    lists[1] = A.clist;
    lists[2] = A.problems;
    lists[3] = A.bytes_list;
    for (i = 0; i < 4; i++)
    {
        HWND hd = (HWND)SendMessageW(lists[i], LVM_GETHEADER, 0, 0);
        SetWindowTheme(lists[i], th, NULL);
        if (hd)
        {
            SetWindowTheme(hd, L"Explorer", NULL);
        }
        SendMessageW(lists[i], LVM_SETBKCOLOR, 0, (LPARAM)bg);
        SendMessageW(lists[i], LVM_SETTEXTBKCOLOR, 0, (LPARAM)bg);
        SendMessageW(lists[i], LVM_SETTEXTCOLOR, 0, (LPARAM)fg);
    }
    hex_apply_theme();
    g_bytes_dirty = 1;
    if (A.S.bottomtab == 2)
    {
        pn_bytes_update();
    }
    RedrawWindow(A.hwnd, NULL, NULL, RDW_INVALIDATE | RDW_ALLCHILDREN);
}

/* ------------------------------------------------------------------------ notifications */

static LRESULT lv_customdraw(NMLVCUSTOMDRAW* cd)
{
    if (cd->nmcd.dwDrawStage == CDDS_PREPAINT)
    {
        return CDRF_NOTIFYITEMDRAW;
    }
    if (cd->nmcd.dwDrawStage == CDDS_ITEMPREPAINT && cd->nmcd.hdr.hwndFrom == A.problems)
    {
        int row = (int)cd->nmcd.dwItemSpec;
        if (row >= 0 && row < g_nprob)
        {
            const ScdDiag* d = &A.diags.v[g_prob_map[row]];
            const char* label = A.doc.path[0] ? A.doc.path : "<untitled>";
            if (d->file[0] && strcmp(d->file, label) != 0)
            {
                cd->clrText = ed_color(10);
            }
            else if (d->sev == SCD_SEV_ERROR)
            {
                cd->clrText = ed_color(7);
            }
            else if (d->sev == SCD_SEV_WARNING)
            {
                cd->clrText = ed_color(8);
            }
        }
    }
    return CDRF_DODEFAULT;
}

int pn_notify(NMHDR* h, LRESULT* res)
{
    *res = 0;
    if (h->hwndFrom == A.tabl && h->code == TCN_SELCHANGE)
    {
        pn_show_left((int)SendMessageW(A.tabl, TCM_GETCURSEL, 0, 0));
        return 1;
    }
    if (h->hwndFrom == A.tabb && h->code == TCN_SELCHANGE)
    {
        pn_show_bottom((int)SendMessageW(A.tabb, TCM_GETCURSEL, 0, 0));
        return 1;
    }
    if (h->hwndFrom == A.tree)
    {
        if (h->code == NM_CUSTOMDRAW)
        {
            NMTVCUSTOMDRAW* cd = (NMTVCUSTOMDRAW*)h;
            if (cd->nmcd.dwDrawStage == CDDS_PREPAINT)
            {
                *res = CDRF_NOTIFYITEMDRAW;
            }
            else if (cd->nmcd.dwDrawStage == CDDS_ITEMPREPAINT && (cd->nmcd.uItemState & CDIS_SELECTED))
            {
                /* the selection of an unfocused tree is drawn in the colours of the theme, which are unreadable on dark */
                cd->nmcd.uItemState &= ~(UINT)(CDIS_SELECTED | CDIS_FOCUS);
                cd->clrText = RGB(0xFF, 0xFF, 0xFF);
                cd->clrTextBk = A.dark ? RGB(0x2A, 0x4F, 0x7A) : RGB(0x30, 0x6B, 0xB0);
                *res = CDRF_NEWFONT;
            }
            return 1;
        }
        if (h->code == TVN_SELCHANGEDW)
        {
            NMTREEVIEWW* t = (NMTREEVIEWW*)h;
            if (!g_tree_sync && (t->action == TVC_BYMOUSE || t->action == TVC_BYKEYBOARD) && t->itemNew.lParam >= 0 && t->itemNew.lParam < A.n_fn)
            {
                goto_line_col(A.fn[t->itemNew.lParam].line, 1, 0);
            }
            return 1;
        }
        if (h->code == NM_DBLCLK)
        {
            int f = selected_fn();
            if (f >= 0)
            {
                goto_line_col(A.fn[f].line, 1, 0);
                ed_focus();
            }
            return 1;
        }
        if (h->code == NM_RETURN)
        {
            int f = selected_fn();
            if (f >= 0)
            {
                goto_line_col(A.fn[f].line, 1, 0);
            }
            return 1;
        }
    }
    if (h->hwndFrom == A.oplist)
    {
        if (h->code == LVN_ITEMCHANGED && !g_lv_sync)
        {
            NMLISTVIEW* n = (NMLISTVIEW*)h;
            if ((n->uChanged & LVIF_STATE) && (n->uNewState & LVIS_SELECTED))
            {
                ops_show_doc(n->iItem);
            }
            return 1;
        }
        if (h->code == NM_DBLCLK)
        {
            pn_opcodes_insert_selected();
            return 1;
        }
        if (h->code == LVN_KEYDOWN && ((NMLVKEYDOWN*)h)->wVKey == VK_RETURN)
        {
            pn_opcodes_insert_selected();
            return 1;
        }
        if (h->code == NM_CUSTOMDRAW)
        {
            *res = lv_customdraw((NMLVCUSTOMDRAW*)h);
            return 1;
        }
    }
    if (h->hwndFrom == A.clist)
    {
        if (h->code == NM_DBLCLK)
        {
            consts_insert_selected();
            return 1;
        }
        if (h->code == LVN_KEYDOWN && ((NMLVKEYDOWN*)h)->wVKey == VK_RETURN)
        {
            consts_insert_selected();
            return 1;
        }
    }
    if (h->hwndFrom == A.problems)
    {
        if (h->code == NM_DBLCLK || h->code == NM_RETURN)
        {
            int row = (int)SendMessageW(A.problems, LVM_GETNEXTITEM, (WPARAM)-1, LVNI_SELECTED);
            problem_activate(row);
            return 1;
        }
        if (h->code == LVN_KEYDOWN && ((NMLVKEYDOWN*)h)->wVKey == VK_RETURN)
        {
            int row = (int)SendMessageW(A.problems, LVM_GETNEXTITEM, (WPARAM)-1, LVNI_SELECTED);
            problem_activate(row);
            return 1;
        }
        if (h->code == NM_CUSTOMDRAW)
        {
            *res = lv_customdraw((NMLVCUSTOMDRAW*)h);
            return 1;
        }
    }
    if (h->hwndFrom == A.bytes_list)
    {
        if (h->code == LVN_ITEMCHANGED && !g_lv_sync)
        {
            NMLISTVIEW* n = (NMLISTVIEW*)h;
            if ((n->uChanged & LVIF_STATE) && (n->uNewState & LVIS_SELECTED) && GetFocus() == A.bytes_list)
            {
                bytes_row_activate(n->iItem);
            }
            return 1;
        }
    }
    return 0;
}

int pn_command(WPARAM wp, LPARAM lp)
{
    int id = LOWORD(wp);
    int code = HIWORD(wp);
    if (lp && code == EN_CHANGE && (HWND)lp == A.opfilter)
    {
        ops_filter();
        return 1;
    }
    if (lp && code == EN_CHANGE && (HWND)lp == A.cfilter)
    {
        consts_filter();
        return 1;
    }
    if (lp && code == CBN_SELCHANGE && (HWND)lp == A.cgroup)
    {
        consts_filter();
        return 1;
    }
    switch (id)
    {
    case ID_OUTPUT_CLEAR:
        pn_output_clear();
        return 1;
    case ID_OUTPUT_COPY:
    {
        char* t = pn_output_text();
        if (t)
        {
            copy_to_clipboard(t);
            free(t);
        }
        return 1;
    }
    case ID_OUTPUT_SAVE:
        doc_export("log", NULL);
        return 1;
    case ID_PROB_COPY:
    {
        int row = (int)SendMessageW(A.problems, LVM_GETNEXTITEM, (WPARAM)-1, LVNI_SELECTED);
        if (row >= 0 && row < g_nprob)
        {
            copy_to_clipboard(A.diags.v[g_prob_map[row]].msg);
        }
        return 1;
    }
    case ID_PROB_COPYALL:
    {
        size_t cap = 1;
        char* s;
        int i;
        for (i = 0; i < g_nprob; i++)
        {
            cap += strlen(A.diags.v[g_prob_map[i]].msg) + 40;
        }
        s = (char*)malloc(cap);
        if (s)
        {
            size_t k = 0;
            s[0] = 0;
            for (i = 0; i < g_nprob; i++)
            {
                const ScdDiag* d = &A.diags.v[g_prob_map[i]];
                k += (size_t)snprintf(s + k, cap - k, "%d:%d: %s\n", d->line, d->col, d->msg);
            }
            copy_to_clipboard(s);
            free(s);
        }
        return 1;
    }
    case ID_OUTLINE_GOTO:
    {
        int f = selected_fn();
        if (f >= 0)
        {
            goto_line_col(A.fn[f].line, 1, 0);
        }
        return 1;
    }
    case ID_OUTLINE_DUP:
        outline_dup();
        return 1;
    case ID_OUTLINE_DELETE:
        outline_delete();
        return 1;
    case ID_OUTLINE_COPY:
    {
        int f = selected_fn();
        if (f >= 0)
        {
            copy_to_clipboard(A.fn[f].name);
        }
        return 1;
    }
    default:
        break;
    }
    return 0;
}

void pn_context_menu(HWND from, int x, int y)
{
    HMENU m = CreatePopupMenu();
    int cmd;
    POINT p;
    if (x == -1 && y == -1)
    {
        RECT r;
        GetWindowRect(from, &r);
        x = r.left + 20;
        y = r.top + 20;
    }
    p.x = x;
    p.y = y;
    if (from == A.tree)
    {
        AppendMenuW(m, MF_STRING, ID_OUTLINE_GOTO, L"Go to");
        AppendMenuW(m, MF_STRING, ID_OUTLINE_DUP, L"Duplicate script");
        AppendMenuW(m, MF_STRING, ID_OUTLINE_DELETE, L"Delete script");
        AppendMenuW(m, MF_STRING, ID_OUTLINE_COPY, L"Copy name");
    }
    else if (from == A.problems)
    {
        AppendMenuW(m, MF_STRING, ID_PROB_COPY, L"Copy message");
        AppendMenuW(m, MF_STRING, ID_PROB_COPYALL, L"Copy all");
    }
    else if (from == A.output)
    {
        AppendMenuW(m, MF_STRING, ID_OUTPUT_CLEAR, L"Clear");
        AppendMenuW(m, MF_STRING, ID_OUTPUT_COPY, L"Copy");
        AppendMenuW(m, MF_STRING, ID_OUTPUT_SAVE, L"Save log...");
    }
    else
    {
        DestroyMenu(m);
        return;
    }
    cmd = (int)TrackPopupMenu(m, TPM_RETURNCMD | TPM_RIGHTBUTTON, p.x, p.y, 0, A.hwnd, NULL);
    DestroyMenu(m);
    if (cmd)
    {
        pn_command((WPARAM)cmd, 0);
    }
}

/* ----------------------------------------------------------------------------- dumping */

static char* dump_text(const char* what)
{
    size_t cap = 1 << 16;
    char* s;
    size_t k = 0;
    int i;
    if (!strcmp(what, "text"))
    {
        int len;
        return ed_get_utf8(&len);
    }
    if (!strcmp(what, "output"))
    {
        char* t = pn_output_text();
        return t;
    }
    if (!strcmp(what, "bytes"))
    {
        return pn_hex_dump_text();
    }
    s = (char*)malloc(cap);
    if (!s)
    {
        return NULL;
    }
    s[0] = 0;
    if (!strcmp(what, "problems"))
    {
        for (i = 0; i < g_nprob && k + 600 < cap; i++)
        {
            const ScdDiag* d = &A.diags.v[g_prob_map[i]];
            k += (size_t)snprintf(s + k, cap - k, "%s\t%d\t%d\t%d\t%s\n", d->sev == SCD_SEV_ERROR ? "error" : d->sev == SCD_SEV_WARNING ? "warning" : "note",
                                  d->line, d->col, d->len, d->msg);
        }
    }
    else if (!strcmp(what, "tree"))
    {
        /* the outline as shown: group titles, then their items indented */
        HTREEITEM r = (HTREEITEM)SendMessageW(A.tree, TVM_GETNEXTITEM, TVGN_ROOT, 0);
        for (; r && k + 600 < cap; r = (HTREEITEM)SendMessageW(A.tree, TVM_GETNEXTITEM, TVGN_NEXT, (LPARAM)r))
        {
            HTREEITEM c = r;
            int depth = 0;
            while (c && k + 600 < cap)
            {
                TVITEMW it;
                wchar_t wt[200];
                char t8[400];
                memset(&it, 0, sizeof(it));
                it.mask = TVIF_TEXT;
                it.hItem = c;
                it.pszText = wt;
                it.cchTextMax = 200;
                SendMessageW(A.tree, TVM_GETITEMW, 0, (LPARAM)&it);
                wu8(wt, t8, sizeof(t8));
                k += (size_t)snprintf(s + k, cap - k, "%s%s\n", depth ? "    " : "", t8);
                if (!depth)
                {
                    c = (HTREEITEM)SendMessageW(A.tree, TVM_GETNEXTITEM, TVGN_CHILD, (LPARAM)r);
                    depth = 1;
                }
                else
                {
                    c = (HTREEITEM)SendMessageW(A.tree, TVM_GETNEXTITEM, TVGN_NEXT, (LPARAM)c);
                }
            }
        }
    }
    else if (!strcmp(what, "outline"))
    {
        for (i = 0; i < A.n_fn && k + 300 < cap; i++)
        {
            k += (size_t)snprintf(s + k, cap - k, "%s\t%d\t%d\t%d\t%d\t%s%s\n", A.fn[i].name, A.fn[i].kind, A.fn[i].idx, A.fn[i].bytes, A.fn[i].line,
                                  A.fn[i].has_err ? "error " : "", A.fn[i].missing ? "gap" : "");
        }
    }
    else if (!strcmp(what, "opcodes"))
    {
        for (i = 0; i < g_nops_vis && k + 400 < cap; i++)
        {
            const OpRow* r = &g_ops[g_ops_vis[i]];
            k += (size_t)snprintf(s + k, cap - k, "%s\t%d\t%d\t%s\n", r->name, r->len, r->nparam, r->summary);
        }
    }
    else if (!strcmp(what, "constants"))
    {
        for (i = 0; i < g_nconsts_vis && k + 400 < cap; i++)
        {
            const ConstRow* r = &g_consts[g_consts_vis[i]];
            k += (size_t)snprintf(s + k, cap - k, "%s\t%ld\t%s\t%s\n", r->name, r->val, r->group, r->doc);
        }
    }
    else if (!strcmp(what, "disasm"))
    {
        for (i = 0; i < g_ninsn && k + 500 < cap; i++)
        {
            k += (size_t)snprintf(s + k, cap - k, "0x%04X\t%s\n", g_insn[i].off, g_insn[i].text);
        }
    }
    else if (!strcmp(what, "status"))
    {
        for (i = 0; i < 6; i++)
        {
            wchar_t w[300];
            char u[600];
            if (i == 2)
            {
                wcsncpy(w, status_check_text(), 299);
                w[299] = 0;
            }
            else
            {
                SendMessageW(A.status, SB_GETTEXTW, (WPARAM)i, (LPARAM)w);
            }
            wu8(w, u, sizeof(u));
            k += (size_t)snprintf(s + k, cap - k, "%d\t%s\n", i, u);
        }
    }
    else
    {
        free(s);
        return NULL;
    }
    return s;
}

void pn_dump(const char* what, const char* path)
{
    char* t = dump_text(what);
    if (t)
    {
        file_write_atomic(path, t, (long)strlen(t));
        free(t);
    }
}

int pn_probe_state(const char* what, char* out, size_t cap)
{
    char* t = dump_text(what);
    if (!t)
    {
        return 0;
    }
    snprintf(out, cap, "%s", t);
    free(t);
    return 1;
}

/* ------------------------------------------------------------------------------ creation */

void pn_create(HWND parent)
{
    (void)parent;
    A.tabl = CreateWindowExW(0, WC_TABCONTROLW, NULL, WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS | TCS_FOCUSNEVER, 0, 0, 0, 0, A.hwnd,
                             (HMENU)(INT_PTR)ID_CTL_TABL, A.hinst, NULL);
    tab_add(A.tabl, 0, L"Outline");
    tab_add(A.tabl, 1, L"Opcodes");
    tab_add(A.tabl, 2, L"Constants");
    A.tabb = CreateWindowExW(0, WC_TABCONTROLW, NULL, WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS | TCS_FOCUSNEVER, 0, 0, 0, 0, A.hwnd,
                             (HMENU)(INT_PTR)ID_CTL_TABB, A.hinst, NULL);
    tab_add(A.tabb, 0, L"Problems");
    tab_add(A.tabb, 1, L"Output");
    tab_add(A.tabb, 2, L"Bytes");

    A.tree = CreateWindowExW(0, WC_TREEVIEWW, NULL, WS_CHILD | WS_CLIPSIBLINGS | WS_BORDER | TVS_HASLINES | TVS_LINESATROOT | TVS_HASBUTTONS | TVS_SHOWSELALWAYS, 0,
                             0, 0, 0, A.hwnd, (HMENU)(INT_PTR)ID_CTL_TREE, A.hinst, NULL);
    A.opfilter = mk_edit(ID_CTL_OPFILTER, ES_AUTOHSCROLL);
    SendMessageW(A.opfilter, EM_SETCUEBANNER, TRUE, (LPARAM)L"Filter opcodes (p: predicates only)");
    A.oplist = mk_list(ID_CTL_OPLIST);
    lv_col(A.oplist, 0, L"Name", 110, LVCFMT_LEFT);
    lv_col(A.oplist, 1, L"Len", 40, LVCFMT_RIGHT);
    lv_col(A.oplist, 2, L"Args", 42, LVCFMT_RIGHT);
    lv_col(A.oplist, 3, L"Summary", 400, LVCFMT_LEFT);
    A.opdoc = mk_edit(ID_CTL_OPDOC, ES_MULTILINE | ES_READONLY | ES_AUTOVSCROLL | WS_VSCROLL);
    A.cfilter = mk_edit(ID_CTL_CFILTER, ES_AUTOHSCROLL);
    SendMessageW(A.cfilter, EM_SETCUEBANNER, TRUE, (LPARAM)L"Filter constants");
    A.cgroup = CreateWindowExW(0, L"COMBOBOX", NULL, WS_CHILD | WS_CLIPSIBLINGS | WS_VSCROLL | CBS_DROPDOWNLIST, 0, 0, 0, 0, A.hwnd,
                               (HMENU)(INT_PTR)ID_CTL_CGROUP, A.hinst, NULL);
    A.clist = mk_list(ID_CTL_CLIST);
    lv_col(A.clist, 0, L"Name", 150, LVCFMT_LEFT);
    lv_col(A.clist, 1, L"Value", 100, LVCFMT_LEFT);
    lv_col(A.clist, 2, L"Group", 90, LVCFMT_LEFT);
    lv_col(A.clist, 3, L"Meaning", 300, LVCFMT_LEFT);

    A.problems = mk_list(ID_CTL_PROBLEMS);
    lv_col(A.problems, 0, L"", 60, LVCFMT_LEFT);
    lv_col(A.problems, 1, L"Line", 50, LVCFMT_RIGHT);
    lv_col(A.problems, 2, L"Col", 44, LVCFMT_RIGHT);
    lv_col(A.problems, 3, L"Message", 640, LVCFMT_LEFT);
    lv_col(A.problems, 4, L"File", 140, LVCFMT_LEFT);
    A.output = mk_edit(ID_CTL_OUTPUT, ES_MULTILINE | ES_READONLY | ES_AUTOVSCROLL | WS_VSCROLL | WS_HSCROLL | ES_AUTOHSCROLL);
    SendMessageW(A.output, EM_SETLIMITTEXT, 0x7FFFFFF, 0);
    A.bytes_hdr = CreateWindowExW(0, L"STATIC", NULL, WS_CHILD | WS_CLIPSIBLINGS | SS_LEFT | SS_CENTERIMAGE | SS_ENDELLIPSIS, 0, 0, 0, 0, A.hwnd, NULL,
                                  A.hinst, NULL);
    A.bytes_list = mk_list(ID_CTL_BYTES_LIST);
    lv_col(A.bytes_list, 0, L"Offset", 60, LVCFMT_LEFT);
    lv_col(A.bytes_list, 1, L"SCD", 60, LVCFMT_LEFT);
    lv_col(A.bytes_list, 2, L"Bytes", 230, LVCFMT_LEFT);
    lv_col(A.bytes_list, 3, L"Disassembly", 420, LVCFMT_LEFT);
    A.bytes_hex = CreateWindowExW(0, L"RICHEDIT50W", NULL,
                                  WS_CHILD | WS_CLIPSIBLINGS | WS_BORDER | WS_VSCROLL | WS_HSCROLL | ES_MULTILINE | ES_READONLY | ES_AUTOVSCROLL | ES_AUTOHSCROLL | ES_NOHIDESEL,
                                  0, 0, 0, 0, A.hwnd, (HMENU)(INT_PTR)ID_CTL_BYTES_HEX, A.hinst, NULL);
    SendMessageW(A.bytes_hex, EM_SETTARGETDEVICE, 0, 1);
    /* a child window is created below its siblings: the tab controls must be under the panes they carry */
    SetWindowPos(A.tabl, HWND_BOTTOM, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
    SetWindowPos(A.tabb, HWND_BOTTOM, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
    pn_show_left(0);
    pn_show_bottom(0);
}
