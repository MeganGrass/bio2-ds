/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  tools\scd\scd_docs.c
 */

/*
    Reads the comments of the headers for the opcode and constant browsers. scd_core.c strips every comment
    before it reads a header, so a second scanner reads them here; it never influences a compile.

    SCD_OP.H: a block comment whose first line is "0xNN  Name" documents one opcode. The lines after it are
    the description paragraphs, "Length:", "Handler:", "Parameters:" (one "Name (+offset, type): text" item
    each, continuation lines indented further) and "Notes:". A run of "//" lines directly above a
    declaration or a function-like #define documents that name (raw, sce_i, goto_ex, BIT). The first block
    comment that is not an opcode entry is the overview of the language.

    Constants: the "//" comment after an object-like #define is the comment of that constant. A constant
    without one takes the block comment directly above its #define, when "/ *" and "* /" are on lines of
    their own (written here with a space). The "//" lines above a "// @scd <group> <enum|flags>" tag
    are the comment of the group.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "scd_core.h"

typedef struct
{
    char* name;     /* constant, group or opcode name */
    char* text;     /* its comment */
} NameDoc;

typedef struct
{
    NameDoc* v;     /* entries, sorted by name once sorted is set */
    int n;          /* entries in use */
    int cap;        /* entries allocated */
    int sorted;     /* nonzero when v is sorted */
} NameTab;

typedef struct
{
    const char* p;  /* first character of the line, without the line break */
    int n;          /* length of the line */
} Line;

static ScdOpDoc* g_op;
static int g_nop;
static int g_capop;
static NameTab g_const;
static NameTab g_group;
static char* g_overview;

static char* dupn(const char* s, size_t n)
{
    char* p = (char*)scd_xrealloc(NULL, n + 1);
    memcpy(p, s, n);
    p[n] = 0;
    return p;
}

static char* dups(const char* s)
{
    return dupn(s, strlen(s));
}

typedef struct
{
    char* p;        /* text, always terminated */
    size_t n;       /* length */
    size_t cap;     /* bytes allocated */
} Txt;

static void txt_put(Txt* t, const char* s, size_t n)
{
    if (t->n + n + 1 > t->cap)
    {
        t->cap = t->cap ? t->cap * 2 : 256;
        while (t->cap < t->n + n + 1)
        {
            t->cap *= 2;
        }
        t->p = (char*)scd_xrealloc(t->p, t->cap);
    }
    memcpy(t->p + t->n, s, n);
    t->n += n;
    t->p[t->n] = 0;
}

/*
    appends a line to a text

    t    text to extend
    sep  put in front of the line when the text is not empty
    s    line
    n    length of s
 */
static void txt_line(Txt* t, const char* sep, const char* s, size_t n)
{
    if (t->n)
    {
        txt_put(t, sep, strlen(sep));
    }
    txt_put(t, s, n);
}

/* hands over the text as an owned string ("" when empty) and empties the Txt */
static char* txt_take(Txt* t)
{
    char* r = t->p ? t->p : dups("");
    t->p = NULL;
    t->n = 0;
    t->cap = 0;
    return r;
}

static void tab_free(NameTab* t)
{
    int i;
    for (i = 0; i < t->n; i++)
    {
        scd_xfree(t->v[i].name);
        scd_xfree(t->v[i].text);
    }
    scd_xfree(t->v);
    memset(t, 0, sizeof(*t));
}

static void tab_add(NameTab* t, const char* name, size_t nlen, const char* text)
{
    if (t->n >= t->cap)
    {
        t->cap = t->cap ? t->cap * 2 : 256;
        t->v = (NameDoc*)scd_xrealloc(t->v, (size_t)t->cap * sizeof(NameDoc));
    }
    t->v[t->n].name = dupn(name, nlen);
    t->v[t->n].text = dups(text);
    t->n++;
    t->sorted = 0;
}

static int tab_cmp(const void* a, const void* b)
{
    return strcmp(((const NameDoc*)a)->name, ((const NameDoc*)b)->name);
}

static const char* tab_find(NameTab* t, const char* name)
{
    NameDoc key;
    NameDoc* hit;
    if (!t->n || !name)
    {
        return NULL;
    }
    if (!t->sorted)
    {
        qsort(t->v, (size_t)t->n, sizeof(NameDoc), tab_cmp);
        t->sorted = 1;
    }
    key.name = (char*)name;
    key.text = NULL;
    hit = (NameDoc*)bsearch(&key, t->v, (size_t)t->n, sizeof(NameDoc), tab_cmp);
    return hit ? hit->text : NULL;
}

void scd_docs_reset(void)
{
    int i;
    for (i = 0; i < g_nop; i++)
    {
        int k;
        ScdOpDoc* d = &g_op[i];
        scd_xfree((void*)d->name);
        scd_xfree((void*)d->summary);
        scd_xfree((void*)d->length_line);
        scd_xfree((void*)d->handler);
        scd_xfree((void*)d->description);
        scd_xfree((void*)d->notes);
        scd_xfree((void*)d->full);
        for (k = 0; k < d->nparam; k++)
        {
            scd_xfree((void*)d->param[k].name);
            scd_xfree((void*)d->param[k].where);
            scd_xfree((void*)d->param[k].text);
        }
        scd_xfree((void*)d->param);
    }
    scd_xfree(g_op);
    g_op = NULL;
    g_nop = 0;
    g_capop = 0;
    tab_free(&g_const);
    tab_free(&g_group);
    scd_xfree(g_overview);
    g_overview = NULL;
}

/* ------------------------------------------------------------------ line helpers */

static const char* ltrim(const char* s, const char* e)
{
    while (s < e && (*s == ' ' || *s == '\t'))
    {
        s++;
    }
    return s;
}

static const char* rtrim(const char* s, const char* e)
{
    while (e > s && (e[-1] == ' ' || e[-1] == '\t' || e[-1] == '\r'))
    {
        e--;
    }
    return e;
}

static int starts(const char* s, const char* e, const char* word)
{
    size_t n = strlen(word);
    return (size_t)(e - s) >= n && !strncmp(s, word, n);
}

static int is_id_char(int c)
{
    return isalnum(c) || c == '_';
}

/*
    strips the " *" marker of a block comment line and up to two spaces after the asterisk

    s      start of the line
    e      end of the line
    out_s  receives the start of the text
    out_e  receives the end of the text, trailing blanks removed
 */
static void strip_marker(const char* s, const char* e, const char** out_s, const char** out_e)
{
    s = ltrim(s, e);
    if (s < e && *s == '*')
    {
        s++;
        if (s < e && *s == ' ')
        {
            s++;
        }
        if (s < e && *s == ' ')
        {
            s++;
        }
    }
    *out_s = s;
    *out_e = rtrim(s, e);
}

static int leading_spaces(const char* s, const char* e)
{
    int n = 0;
    while (s < e && *s == ' ')
    {
        s++;
        n++;
    }
    return n;
}

/* copies the first sentence: up to and including the first period followed by a space or the end */
static char* first_sentence(const char* s)
{
    const char* p = s;
    while (*p)
    {
        if (*p == '.' && (p[1] == ' ' || p[1] == 0 || p[1] == '\n'))
        {
            return dupn(s, (size_t)(p - s) + 1);
        }
        p++;
    }
    return dups(s);
}

/* ------------------------------------------------------------------ opcode entries */

static ScdOpDoc* op_new(void)
{
    ScdOpDoc* d;
    if (g_nop >= g_capop)
    {
        g_capop = g_capop ? g_capop * 2 : 160;
        g_op = (ScdOpDoc*)scd_xrealloc(g_op, (size_t)g_capop * sizeof(ScdOpDoc));
    }
    d = &g_op[g_nop++];
    memset(d, 0, sizeof(*d));
    d->op = -1;
    return d;
}

/*
    splits an opcode title ("0x21  Ck" gives 0x21 and the name)

    s        start of the line
    e        end of the line
    op       receives the opcode
    name     receives the start of the name
    nlen     receives the length of the name
    returns  1 for a title, 0 when the line is not one
 */
static int parse_title(const char* s, const char* e, int* op, const char** name, size_t* nlen)
{
    char* end;
    long v;
    if (!starts(s, e, "0x"))
    {
        return 0;
    }
    v = strtol(s, &end, 16);
    if (end == s + 2 || end >= e || v < 0 || v > 255)
    {
        return 0;
    }
    s = ltrim(end, e);
    if (s >= e || !(isalpha((unsigned char)*s) || *s == '_'))
    {
        return 0;
    }
    *name = s;
    while (s < e && is_id_char((unsigned char)*s))
    {
        s++;
    }
    *nlen = (size_t)(s - *name);
    *op = (int)v;
    return 1;
}

typedef struct
{
    char* name;     /* parameter name */
    char* where;    /* the "(+offset, type)" part */
    Txt text;       /* description, continuation lines joined */
} PBuild;

/*
    builds the entry of one opcode from the stripped lines of its comment block

    d   entry to fill
    ln  lines after the title
    n   number of lines
 */
static void build_entry(ScdOpDoc* d, const Line* ln, int n)
{
    Txt full = {0};
    Txt desc = {0};
    Txt para = {0};
    Txt len = {0};
    Txt hnd = {0};
    Txt notes = {0};
    PBuild* pb = NULL;
    int npb = 0;
    int cap = 0;
    int i;
    int mode = 0;       /* 0 description, 1 length, 2 handler, 3 parameters, 4 notes */
    int in_desc = 0;
    for (i = 0; i < n; i++)
    {
        const char* s = ln[i].p;
        const char* e = ln[i].p + ln[i].n;
        const char* t = ltrim(s, e);
        int ind = leading_spaces(s, e);
        txt_line(&full, "\n", s, (size_t)(e - s));
        if (t == e)
        {
            if (para.n)
            {
                txt_line(&desc, "\n\n", para.p, para.n);
                para.n = 0;
            }
            if (mode != 4)
            {
                mode = 0;
            }
            else
            {
                txt_put(&notes, "\n", 1);
            }
            in_desc = 0;
            continue;
        }
        if (mode == 4)
        {
            txt_line(&notes, "\n", s, (size_t)(e - s));
            continue;
        }
        if (ind == 0 && starts(t, e, "Length:"))
        {
            mode = 1;
            txt_line(&len, " ", t, (size_t)(e - t));
            continue;
        }
        if (ind == 0 && starts(t, e, "Handler:"))
        {
            mode = 2;
            txt_line(&hnd, " ", t, (size_t)(e - t));
            continue;
        }
        if (ind == 0 && starts(t, e, "Parameters:"))
        {
            mode = 3;
            continue;
        }
        if (ind == 0 && starts(t, e, "Notes:"))
        {
            const char* r = ltrim(t + 6, e);
            mode = 4;
            if (r < e)
            {
                txt_line(&notes, "\n", r, (size_t)(e - r));
            }
            continue;
        }
        if (mode == 1 && ind >= 2)
        {
            txt_line(&len, " ", t, (size_t)(e - t));
            continue;
        }
        if (mode == 2 && ind >= 2)
        {
            txt_line(&hnd, " ", t, (size_t)(e - t));
            continue;
        }
        if (mode == 3)
        {
            if (ind <= 2)
            {
                /* Name (+off, type): text */
                const char* q = t;
                const char* nameend;
                const char* open;
                const char* close;
                while (q < e && is_id_char((unsigned char)*q))
                {
                    q++;
                }
                nameend = q;
                q = ltrim(q, e);
                if (nameend > t && q < e && *q == '(')
                {
                    open = q + 1;
                    close = open;
                    while (close < e && *close != ')')
                    {
                        close++;
                    }
                    if (close < e)
                    {
                        const char* tx = close + 1;
                        if (tx < e && *tx == ':')
                        {
                            tx++;
                        }
                        tx = ltrim(tx, e);
                        if (npb >= cap)
                        {
                            cap = cap ? cap * 2 : 8;
                            pb = (PBuild*)scd_xrealloc(pb, (size_t)cap * sizeof(PBuild));
                        }
                        memset(&pb[npb], 0, sizeof(PBuild));
                        pb[npb].name = dupn(t, (size_t)(nameend - t));
                        pb[npb].where = dupn(open, (size_t)(close - open));
                        txt_put(&pb[npb].text, tx, (size_t)(e - tx));
                        npb++;
                        continue;
                    }
                }
            }
            if (npb > 0)
            {
                txt_line(&pb[npb - 1].text, " ", t, (size_t)(e - t));
            }
            continue;
        }
        in_desc = 1;
        txt_line(&para, " ", t, (size_t)(e - t));
    }
    (void)in_desc;
    if (para.n)
    {
        txt_line(&desc, "\n\n", para.p, para.n);
    }
    d->full = txt_take(&full);
    d->description = txt_take(&desc);
    d->length_line = len.n ? txt_take(&len) : NULL;
    d->handler = hnd.n ? txt_take(&hnd) : NULL;
    d->notes = notes.n ? txt_take(&notes) : NULL;
    {
        /* the paragraph that says "Language construct" is a classification, not what the opcode does */
        const char* s = d->description;
        if (starts(s, s + strlen(s), "Language construct") && strstr(s, "\n\n"))
        {
            s = strstr(s, "\n\n") + 2;
        }
        d->summary = first_sentence(s);
    }
    if (npb)
    {
        ScdParamDoc* arr = (ScdParamDoc*)scd_xrealloc(NULL, (size_t)npb * sizeof(ScdParamDoc));
        for (i = 0; i < npb; i++)
        {
            arr[i].name = pb[i].name;
            arr[i].where = pb[i].where;
            arr[i].text = txt_take(&pb[i].text);
        }
        d->param = arr;
        d->nparam = npb;
    }
    scd_xfree(pb);
    scd_xfree(full.p);
    scd_xfree(desc.p);
    scd_xfree(para.p);
    scd_xfree(len.p);
    scd_xfree(hnd.p);
    scd_xfree(notes.p);
}

/*
    records a block comment as an opcode entry or as the overview of the language

    all        lines of the file
    i          first line of the comment
    j          last line of the comment
    is_opfile  nonzero for SCD_OP.H
 */
static void do_block(const Line* all, int i, int j, int is_opfile)
{
    Line* in = (Line*)scd_xrealloc(NULL, (size_t)(j - i + 1) * sizeof(Line));
    int n = 0;
    int k;
    int first = 1;
    for (k = i; k <= j; k++)
    {
        const char* s = all[k].p;
        const char* e = all[k].p + all[k].n;
        const char* a;
        const char* b;
        if (k == i)
        {
            const char* t = ltrim(s, e);
            s = t + 2;
        }
        if (k == j)
        {
            const char* t = s;
            const char* hit = NULL;
            while (t + 1 < e)
            {
                if (t[0] == '*' && t[1] == '/')
                {
                    hit = t;
                    break;
                }
                t++;
            }
            if (hit)
            {
                e = hit;
            }
        }
        strip_marker(s, e, &a, &b);
        if (first && a == b)
        {
            continue;
        }
        first = 0;
        in[n].p = a;
        in[n].n = (int)(b - a);
        n++;
    }
    while (n > 0 && in[n - 1].n == 0)
    {
        n--;
    }
    if (n > 0)
    {
        int op;
        const char* name;
        size_t nlen;
        if (parse_title(in[0].p, in[0].p + in[0].n, &op, &name, &nlen))
        {
            ScdOpDoc* d = op_new();
            d->op = op;
            d->name = dupn(name, nlen);
            build_entry(d, in + 1, n - 1);
        }
        else if (is_opfile && !g_overview && !starts(in[0].p, in[0].p + in[0].n, "Resident Evil") && in[0].n > 0)
        {
            Txt t = {0};
            for (k = 0; k < n; k++)
            {
                txt_line(&t, "\n", in[k].p, (size_t)in[k].n);
            }
            g_overview = txt_take(&t);
        }
    }
    scd_xfree(in);
}

/* ------------------------------------------------------------- "//" runs and #define lines */

static void run_text(const Line* all, int i, int k, Txt* t)
{
    int m;
    for (m = i; m < k; m++)
    {
        const char* s = ltrim(all[m].p, all[m].p + all[m].n);
        const char* e = rtrim(s, all[m].p + all[m].n);
        s += 2;
        if (s < e && *s == ' ')
        {
            s++;
        }
        txt_line(t, " ", s, (size_t)(e - s));
    }
}

/*
    finds the identifier a declaration line introduces: the one before '(', '[' or ';'

    s        start of the line
    e        end of the line
    name     receives the start of the identifier
    nlen     receives its length
    returns  1 when found
 */
static int decl_name(const char* s, const char* e, const char** name, size_t* nlen)
{
    const char* p = s;
    const char* stop = NULL;
    while (p < e)
    {
        if (*p == '(' || *p == ';' || *p == '[')
        {
            stop = p;
            break;
        }
        p++;
    }
    if (!stop)
    {
        return 0;
    }
    p = rtrim(s, stop);
    *nlen = 0;
    while (p > s && is_id_char((unsigned char)p[-1]))
    {
        p--;
        (*nlen)++;
    }
    *name = p;
    return *nlen > 0;
}

static void do_run(const Line* all, int nl, int i, int k, int is_opfile)
{
    int m;
    int tag = -1;
    Txt t = {0};
    for (m = i; m < k; m++)
    {
        const char* s = ltrim(all[m].p, all[m].p + all[m].n);
        const char* e = all[m].p + all[m].n;
        s = ltrim(s + 2, e);
        if (starts(s, e, "@scd "))
        {
            tag = m;
            break;
        }
    }
    if (tag >= 0)
    {
        const char* s = ltrim(all[tag].p, all[tag].p + all[tag].n);
        const char* e = rtrim(s, all[tag].p + all[tag].n);
        const char* nm;
        const char* ne;
        s = ltrim(ltrim(s + 2, e) + 5, e);
        nm = s;
        while (s < e && !isspace((unsigned char)*s))
        {
            s++;
        }
        ne = s;
        if (tag > i && ne > nm)
        {
            char* txt;
            char* name;
            run_text(all, i, tag, &t);
            txt = txt_take(&t);
            name = dupn(nm, (size_t)(ne - nm));
            tab_add(&g_group, name, (size_t)(ne - nm), txt);
            scd_xfree(name);
            scd_xfree(txt);
        }
        scd_xfree(t.p);
        return;
    }
    if (k < nl && all[k].n > 0)
    {
        const char* s = ltrim(all[k].p, all[k].p + all[k].n);
        const char* e = rtrim(s, all[k].p + all[k].n);
        const char* name = NULL;
        size_t nlen = 0;
        int ok = 0;
        if (starts(s, e, "#define"))
        {
            const char* q = ltrim(s + 7, e);
            const char* r = q;
            while (r < e && is_id_char((unsigned char)*r))
            {
                r++;
            }
            if (r < e && *r == '(' && r > q)
            {
                name = q;
                nlen = (size_t)(r - q);
                ok = 1;
            }
        }
        else if (is_opfile && *s != '#' && *s != '/' && *s != '*')
        {
            ok = decl_name(s, e, &name, &nlen);
        }
        if (ok)
        {
            ScdOpDoc* d = op_new();
            d->name = dupn(name, nlen);
            run_text(all, i, k, &t);
            d->full = txt_take(&t);
            d->description = dups(d->full);
            d->summary = first_sentence(d->full);
            return;
        }
    }
    scd_xfree(t.p);
}

/*
    records the "//" comment of an object-like #define

    s  just after the word "define"
    e  end of the line
 */
static void do_define(const char* s, const char* e)
{
    const char* q = ltrim(s, e);
    const char* r = q;
    const char* c;
    while (r < e && is_id_char((unsigned char)*r))
    {
        r++;
    }
    if (r == q || (r < e && *r == '('))
    {
        return;
    }
    for (c = r; c + 1 < e; c++)
    {
        if (c[0] == '/' && c[1] == '/')
        {
            const char* a = ltrim(c + 2, e);
            const char* b = rtrim(a, e);
            if (b > a)
            {
                char* txt = dupn(a, (size_t)(b - a));
                tab_add(&g_const, q, (size_t)(r - q), txt);
                scd_xfree(txt);
            }
            return;
        }
    }
}

/*
    records the block comment of lines i..j (opened and closed on lines of their own) directly above an
    object-like #define that has no "//" comment; its text, joined into one line, documents that constant

    all  lines of the file
    nl   number of lines
    i    first line of the comment
    j    last line of the comment
 */
static void do_block_define(const Line* all, int nl, int i, int j)
{
    const char* s;
    const char* e;
    const char* q;
    const char* r;
    const char* c;
    Txt t = {0};
    char* txt;
    int k;
    if (j <= i + 1 || j + 1 >= nl)
    {
        return;
    }
    s = ltrim(all[i].p, all[i].p + all[i].n);
    if (rtrim(s, all[i].p + all[i].n) != s + 2)
    {
        return;
    }
    s = ltrim(all[j].p, all[j].p + all[j].n);
    e = rtrim(s, all[j].p + all[j].n);
    if (e != s + 2 || !starts(s, e, "*/"))
    {
        return;
    }
    s = ltrim(all[j + 1].p, all[j + 1].p + all[j + 1].n);
    e = all[j + 1].p + all[j + 1].n;
    if (!starts(s, e, "#"))
    {
        return;
    }
    s = ltrim(s + 1, e);
    if (!starts(s, e, "define"))
    {
        return;
    }
    q = ltrim(s + 6, e);
    r = q;
    while (r < e && is_id_char((unsigned char)*r))
    {
        r++;
    }
    if (r == q || (r < e && *r == '('))
    {
        return;
    }
    for (c = r; c + 1 < e; c++)
    {
        if (c[0] == '/' && c[1] == '/')
        {
            return;
        }
    }
    for (k = i + 1; k < j; k++)
    {
        const char* a = ltrim(all[k].p, all[k].p + all[k].n);
        const char* b = rtrim(a, all[k].p + all[k].n);
        if (b > a)
        {
            txt_line(&t, " ", a, (size_t)(b - a));
        }
    }
    txt = txt_take(&t);
    if (txt[0])
    {
        tab_add(&g_const, q, (size_t)(r - q), txt);
    }
    scd_xfree(txt);
}

static int ends_with_nocase(const char* s, const char* suffix)
{
    size_t a = strlen(s);
    size_t b = strlen(suffix);
    size_t i;
    if (a < b)
    {
        return 0;
    }
    for (i = 0; i < b; i++)
    {
        if (tolower((unsigned char)s[a - b + i]) != tolower((unsigned char)suffix[i]))
        {
            return 0;
        }
    }
    return 1;
}

int scd_docs_scan(const char* path)
{
    FILE* f = fopen(path, "rb");
    long size;
    char* buf;
    Line* ln;
    int nl = 0;
    int cap = 0;
    int i;
    long pos;
    int is_opfile = ends_with_nocase(path, "scd_op.h");
    if (!f)
    {
        return -1;
    }
    fseek(f, 0, SEEK_END);
    size = ftell(f);
    fseek(f, 0, SEEK_SET);
    if (size < 0 || size > SCD_MAX_FILE)
    {
        fclose(f);
        return -1;
    }
    buf = (char*)scd_xrealloc(NULL, (size_t)size + 1);
    if (size > 0 && fread(buf, 1, (size_t)size, f) != (size_t)size)
    {
        scd_xfree(buf);
        fclose(f);
        return -1;
    }
    fclose(f);
    buf[size] = 0;
    ln = NULL;
    for (pos = 0; pos < size;)
    {
        long e = pos;
        while (e < size && buf[e] != '\n')
        {
            e++;
        }
        if (nl >= cap)
        {
            cap = cap ? cap * 2 : 1024;
            ln = (Line*)scd_xrealloc(ln, (size_t)cap * sizeof(Line));
        }
        ln[nl].p = buf + pos;
        ln[nl].n = (int)(e - pos);
        while (ln[nl].n > 0 && ln[nl].p[ln[nl].n - 1] == '\r')
        {
            ln[nl].n--;
        }
        nl++;
        pos = e + 1;
    }
    for (i = 0; i < nl;)
    {
        const char* s = ltrim(ln[i].p, ln[i].p + ln[i].n);
        const char* e = ln[i].p + ln[i].n;
        if (starts(s, e, "/*"))
        {
            int j = i;
            for (;;)
            {
                const char* a = j == i ? s + 2 : ln[j].p;
                const char* b = ln[j].p + ln[j].n;
                int found = 0;
                while (a + 1 < b)
                {
                    if (a[0] == '*' && a[1] == '/')
                    {
                        found = 1;
                        break;
                    }
                    a++;
                }
                if (found || j + 1 >= nl)
                {
                    break;
                }
                j++;
            }
            do_block(ln, i, j, is_opfile);
            if (!is_opfile)
            {
                do_block_define(ln, nl, i, j);
            }
            i = j + 1;
            continue;
        }
        if (starts(s, e, "//"))
        {
            int k = i;
            while (k < nl && starts(ltrim(ln[k].p, ln[k].p + ln[k].n), ln[k].p + ln[k].n, "//"))
            {
                k++;
            }
            do_run(ln, nl, i, k, is_opfile);
            i = k;
            continue;
        }
        if (starts(s, e, "#"))
        {
            const char* d = ltrim(s + 1, e);
            if (starts(d, e, "define"))
            {
                do_define(d + 6, e);
            }
        }
        i++;
    }
    scd_xfree(ln);
    scd_xfree(buf);
    return 0;
}

/* ---------------------------------------------------------------------- lookups */

const ScdOpDoc* scd_op_doc(const char* name)
{
    const ScdOpDoc* r = NULL;
    int i;
    scd_lock();
    for (i = 0; name && i < g_nop; i++)
    {
        if (!strcmp(g_op[i].name, name))
        {
            r = &g_op[i];
            break;
        }
    }
    scd_unlock();
    return r;
}

const ScdOpDoc* scd_op_doc_by_code(int op)
{
    const ScdOpDoc* r = NULL;
    int i;
    scd_lock();
    for (i = 0; op >= 0 && i < g_nop; i++)
    {
        if (g_op[i].op == op)
        {
            r = &g_op[i];
            break;
        }
    }
    scd_unlock();
    return r;
}

int scd_op_doc_count(void)
{
    return g_nop;
}

const ScdOpDoc* scd_op_doc_at(int i)
{
    return i >= 0 && i < g_nop ? &g_op[i] : NULL;
}

const char* scd_const_doc(const char* name)
{
    const char* r;
    scd_lock();
    r = tab_find(&g_const, name);
    scd_unlock();
    return r;
}

const char* scd_group_doc(const char* name)
{
    const char* r;
    scd_lock();
    r = tab_find(&g_group, name);
    scd_unlock();
    return r;
}

const char* scd_overview_doc(void)
{
    return g_overview;
}
