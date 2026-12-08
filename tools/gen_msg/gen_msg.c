/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  tools\gen_msg\gen_msg.c
 */

/*
    Writes the message headers Bio2\def\<locale>\MSG_X.H from the text files Bio2\data\message\<locale>\MSG_X.TXT
    Runs at the start of every `make` build, next to gen_serial, before any file is compiled. A header is
    rewritten only when its content changes, so an unchanged text file keeps the timestamp of its header and nothing recompiles.

    This file holds the command line, the directory walk, the text file reader, the dispatch table from file
    name to emitter, and the helpers every emitter shares (encoding through the codec of tools\msg, comment
    lines, hex rows, offset table rows, the header frame) and the defaults a text file does not repeat: the
    product lines of every header, the introduction and legend comments, the offset table and comment text of
    every array. The emitters are in emit_pool.c (tables of strings and an offset table) and emit_special.c
    (title, ending, stage 6 and door result messages).

    usage: gen_msg [-q] [-i <message root>] [-o <def root>]   (run from the project root, like the Makefile does)
        -i  the folder that holds <locale>\MSG_X.TXT         (default Bio2\data\message)
        -o  the folder that gets <locale>\MSG_X.H            (default Bio2\def)
        -q  no output but errors
    Exits 1 after printing "file(line): message" for every file it could not process; no header of such a file
    is written.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <ctype.h>
#include <io.h>
#include <direct.h>
#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#include "gen_msg.h"

#define PATH_MAX_GM 512      /* longest path the tool builds */

/* ---- memory and strings ---- */

static void* xalloc(size_t n)
{
    void* p = malloc(n ? n : 1);
    if (!p)
    {
        fprintf(stderr, "gen_msg: out of memory\n");
        exit(1);
    }
    return p;
}

static void* xrealloc(void* p, size_t n)
{
    void* q = realloc(p, n ? n : 1);
    if (!q)
    {
        fprintf(stderr, "gen_msg: out of memory\n");
        exit(1);
    }
    return q;
}

static char* xdup(const char* s, size_t n)
{
    char* d = (char*)xalloc(n + 1);
    memcpy(d, s, n);
    d[n] = 0;
    return d;
}

void* gm_alloc(size_t n)
{
    return xalloc(n);
}

/* ---- output buffer ---- */

void gm_out_free(GmOut* o)
{
    free(o->p);
    o->p = NULL;
    o->n = 0;
    o->cap = 0;
}

void gm_out_put(GmOut* o, const char* s, size_t n)
{
    if (o->n + n + 1 > o->cap)
    {
        size_t cap = o->cap ? o->cap : 4096;
        while (o->n + n + 1 > cap)
        {
            cap *= 2;
        }
        o->p = (char*)xrealloc(o->p, cap);
        o->cap = cap;
    }
    memcpy(o->p + o->n, s, n);
    o->n += n;
    o->p[o->n] = 0;
}

void gm_out_str(GmOut* o, const char* s)
{
    gm_out_put(o, s, strlen(s));
}

void gm_out_printf(GmOut* o, const char* fmt, ...)
{
    char buf[2048];
    char* big = NULL;
    va_list ap;
    int n;
    va_start(ap, fmt);
    n = vsnprintf(buf, sizeof buf, fmt, ap);
    va_end(ap);
    if (n < 0)
    {
        fprintf(stderr, "gen_msg: internal error: bad format \"%s\"\n", fmt);
        exit(1);
    }
    if (n >= (int)sizeof buf)
    {
        /* longer than the stack buffer: format again into a buffer of the exact size */
        big = (char*)xalloc((size_t)n + 1);
        va_start(ap, fmt);
        vsnprintf(big, (size_t)n + 1, fmt, ap);
        va_end(ap);
        gm_out_put(o, big, (size_t)n);
        free(big);
        return;
    }
    gm_out_put(o, buf, (size_t)n);
}

/* ---- string list ---- */

void gm_list_add(GmList* l, const char* s, size_t n)
{
    if (l->n == l->cap)
    {
        l->cap = l->cap ? l->cap * 2 : 8;
        l->v = (char**)xrealloc(l->v, (size_t)l->cap * sizeof(char*));
    }
    l->v[l->n++] = xdup(s, n);
}

void gm_list_free(GmList* l)
{
    int i;
    for (i = 0; i < l->n; i++)
    {
        free(l->v[i]);
    }
    free(l->v);
    l->v = NULL;
    l->n = 0;
    l->cap = 0;
}

/* ---- errors ---- */

int gm_err(const GmDoc* d, int line, const char* fmt, ...)
{
    va_list ap;
    if (d && d->path)
    {
        if (line > 0)
        {
            fprintf(stderr, "%s(%d): ", d->path, line);
        }
        else
        {
            fprintf(stderr, "%s: ", d->path);
        }
    }
    else
    {
        fprintf(stderr, "gen_msg: ");
    }
    va_start(ap, fmt);
    vfprintf(stderr, fmt, ap);
    va_end(ap);
    fputc('\n', stderr);
    return 0;
}

/* ---- locales ---- */

static const GmLocale g_locales[] =
{
    {"en-us", "EN_US", {"SLUS-00748 (Leon), SLUS-00756 (Claire)", NULL}, 0, "English"},
    {"ja-jp", "JA_JP", {"SLPS-01510 (Leon), SLPS-01511 (Claire)", NULL}, 0, "Japanese"},
    {"it-it", "IT_IT", {"SLES-00975 (Leon)", NULL}, 1, "Italian"},
    {"de-de", "DE_DE", {"SLES-00974 (Leon)", NULL}, 1, "German"},
    {"fr-fr", "FR_FR", {"SLES-00973 (Leon)", NULL}, 1, "French"},
    {"es-es", "ES_ES", {"SLES-00976 (Leon)", NULL}, 1, "Spanish"},
    {"en-gb", "EN_GB", {"SLES-00972 (Leon), SLES-10972 (Claire)", NULL}, 0, "English"},
};

/* the files directly under the message root belong to no locale: product line of the executable of the USA discs */
static const GmLocale g_root_locale =
{
    "", "", {"SLUS-00748 (Leon), SLUS-00756 (Claire)", NULL}, 0, "English"
};

const GmLocale* gm_locale(const char* name)
{
    size_t i;
    if (!name || !*name)
    {
        return &g_root_locale;
    }
    for (i = 0; i < sizeof g_locales / sizeof g_locales[0]; i++)
    {
        if (!strcmp(g_locales[i].name, name))
        {
            return &g_locales[i];
        }
    }
    return NULL;
}

/* ---- directives ---- */

const char* gm_attr(const GmAttrs* a, const char* name)
{
    int i;
    for (i = 0; i < a->n; i++)
    {
        if (!strcmp(a->v[i].name, name))
        {
            return a->v[i].value;
        }
    }
    return NULL;
}

int gm_attr_count(const GmAttrs* a, const char* name)
{
    int i;
    int c = 0;
    for (i = 0; i < a->n; i++)
    {
        if (!strcmp(a->v[i].name, name))
        {
            c++;
        }
    }
    return c;
}

const GmAttr* gm_attr_nth(const GmAttrs* a, const char* name, int n)
{
    int i;
    for (i = 0; i < a->n; i++)
    {
        if (!strcmp(a->v[i].name, name) && n-- == 0)
        {
            return &a->v[i];
        }
    }
    return NULL;
}

int gm_attr_line(const GmAttrs* a, const char* name)
{
    const GmAttr* t = gm_attr_nth(a, name, 0);
    return t ? t->line : 0;
}

int gm_attr_bool(const GmDoc* d, const GmAttrs* a, const char* name, int* v)
{
    const GmAttr* t = gm_attr_nth(a, name, 0);
    if (!t)
    {
        return 1;
    }
    if (!strcmp(t->value, "yes"))
    {
        *v = 1;
    }
    else if (!strcmp(t->value, "no"))
    {
        *v = 0;
    }
    else
    {
        return gm_err(d, t->line, "@%s must be yes or no, not \"%s\"", name, t->value);
    }
    return 1;
}

int gm_parse_int(const char* s, int* v)
{
    char* end;
    long x;
    int base = 10;
    if (!isdigit((unsigned char)*s))
    {
        return 0;
    }
    if (s[0] == '0' && (s[1] == 'x' || s[1] == 'X'))
    {
        base = 16;
        s += 2;
        if (!isxdigit((unsigned char)*s))
        {
            return 0;
        }
    }
    x = strtol(s, &end, base);
    if (*end || x < 0 || x > 0x7FFFFFF)
    {
        return 0;
    }
    *v = (int)x;
    return 1;
}

int gm_attr_int(const GmDoc* d, const GmAttrs* a, const char* name, int* v)
{
    const GmAttr* t = gm_attr_nth(a, name, 0);
    if (!t)
    {
        return 1;
    }
    if (!gm_parse_int(t->value, v))
    {
        return gm_err(d, t->line, "@%s must be a number, not \"%s\"", name, t->value);
    }
    return 1;
}

/* the directives that may appear more than once (comment lines, lists); every other one is single valued */
static const char g_repeatable[] = " note disc2 trailing-bytes ";

static int is_repeatable(const char* name)
{
    char key[48];
    if (snprintf(key, sizeof key, " %s ", name) >= (int)sizeof key)
    {
        return 0;
    }
    return strstr(g_repeatable, key) != NULL;
}

int gm_check_attrs(const GmDoc* d, const GmAttrs* a, const char* known)
{
    int i;
    for (i = 0; i < a->n; i++)
    {
        size_t n = strlen(a->v[i].name);
        const char* p = known;
        int hit = 0;
        while ((p = strstr(p, a->v[i].name)) != NULL)
        {
            if ((p == known || p[-1] == ' ') && (p[n] == 0 || p[n] == ' '))
            {
                hit = 1;
                break;
            }
            p++;
        }
        if (!hit)
        {
            return gm_err(d, a->v[i].line, "unknown directive @%s here (known: %s)", a->v[i].name, known);
        }
        if (!is_repeatable(a->v[i].name) && gm_attr_count(a, a->v[i].name) > 1)
        {
            return gm_err(d, a->v[i].line, "@%s appears more than once here", a->v[i].name);
        }
    }
    return 1;
}

int gm_in_list(const GmDoc* d, int line, const char* list, int n, int* bad)
{
    const char* p = list;
    int hit = 0;
    *bad = 0;
    while (*p)
    {
        char* end;
        long lo;
        long hi;
        while (*p == ' ' || *p == ',')
        {
            p++;
        }
        if (!*p)
        {
            break;
        }
        lo = strtol(p, &end, 10);
        if (end == p)
        {
            *bad = 1;
            gm_err(d, line, "malformed number list \"%s\"", list);
            return 0;
        }
        hi = lo;
        p = end;
        if (*p == '-')
        {
            p++;
            hi = strtol(p, &end, 10);
            if (end == p || hi < lo)
            {
                *bad = 1;
                gm_err(d, line, "malformed number list \"%s\"", list);
                return 0;
            }
            p = end;
        }
        if (n >= lo && n <= hi)
        {
            hit = 1;
        }
        if (*p && *p != ' ' && *p != ',')
        {
            *bad = 1;
            gm_err(d, line, "malformed number list \"%s\"", list);
            return 0;
        }
    }
    return hit;
}

const GmSect* gm_find_sect(const GmDoc* d, const char* name)
{
    int i;
    for (i = 0; i < d->nsect; i++)
    {
        if (!strcmp(d->sect[i].name, name))
        {
            return &d->sect[i];
        }
    }
    return NULL;
}

static void attrs_add(GmAttrs* a, const char* name, size_t nn, const char* value, size_t nv, int line)
{
    if (a->n == a->cap)
    {
        a->cap = a->cap ? a->cap * 2 : 8;
        a->v = (GmAttr*)xrealloc(a->v, (size_t)a->cap * sizeof(GmAttr));
    }
    a->v[a->n].name = xdup(name, nn);
    a->v[a->n].value = xdup(value, nv);
    a->v[a->n].line = line;
    a->n++;
}

static void attrs_free(GmAttrs* a)
{
    int i;
    for (i = 0; i < a->n; i++)
    {
        free(a->v[i].name);
        free(a->v[i].value);
    }
    free(a->v);
    a->v = NULL;
    a->n = 0;
    a->cap = 0;
}

/* ---- languages and encoding ---- */

int gm_lang(const GmDoc* d, const GmSect* s, const GmEntry* e)
{
    const GmArrayDef* a = s ? gm_array_def(d, s) : NULL;
    return a ? gm_default_lang(d, a, e) : -1;
}

static int hexval(int c)
{
    if (c >= '0' && c <= '9')
    {
        return c - '0';
    }
    if (c >= 'a' && c <= 'f')
    {
        return c - 'a' + 10;
    }
    if (c >= 'A' && c <= 'F')
    {
        return c - 'A' + 10;
    }
    return -1;
}

/* appends the bytes of "0x1F 02, 0xFE" style text */
static int append_hex(const GmDoc* d, int line, const char* s, MsgBuf* out)
{
    const char* p = s;
    while (*p)
    {
        int v = 0;
        int digits = 0;
        while (*p == ' ' || *p == '\t' || *p == ',')
        {
            p++;
        }
        if (!*p)
        {
            break;
        }
        if (p[0] == '0' && (p[1] == 'x' || p[1] == 'X'))
        {
            p += 2;
        }
        while (hexval((unsigned char)*p) >= 0)
        {
            v = v * 16 + hexval((unsigned char)*p);
            digits++;
            p++;
        }
        if (digits < 1 || digits > 2 || (*p && *p != ' ' && *p != '\t' && *p != ','))
        {
            return gm_err(d, line, "bad hex byte in \"%s\"", s);
        }
        msg_buf_byte(out, v);
    }
    return 1;
}

int gm_encode_text(const GmDoc* d, int line, const char* text, int lang, MsgBuf* out)
{
    int errpos = 0;
    char err[MSG_ERR];
    if (!msg_encode(text, (int)strlen(text), 0, lang, out, &errpos, err))
    {
        return gm_err(d, line, "%s (column %d of the text)", err, errpos + 1);
    }
    return 1;
}

int gm_encode(const GmDoc* d, const GmEntry* e, int lang, MsgBuf* out)
{
    int i;
    int ntail = gm_attr_count(&e->attr, "trailing-bytes");
    if (e->text)
    {
        int errpos = 0;
        char err[MSG_ERR];
        if (!msg_encode(e->text, (int)strlen(e->text), 0, lang, out, &errpos, err))
        {
            int at = 0;
            int l = 0;
            while (l + 1 < e->nlines && errpos >= at + (int)strlen(e->lines[l]))
            {
                at += (int)strlen(e->lines[l]);
                l++;
            }
            return gm_err(d, e->lineno[l], "%s (column %d)", err, errpos - at + 1);
        }
    }
    else if (!ntail)
    {
        return gm_err(d, e->line, "entry [%s] has no text and no @trailing-bytes", e->label);
    }
    for (i = 0; i < ntail; i++)
    {
        const GmAttr* t = gm_attr_nth(&e->attr, "trailing-bytes", i);
        if (!append_hex(d, t->line, t->value, out))
        {
            return 0;
        }
    }
    return 1;
}

int gm_text_skip(const GmDoc* d, int line, const char* text, int lang, int nbytes, const char** rest)
{
    size_t len = strlen(text);
    size_t j;
    if (nbytes == 0)
    {
        *rest = text;
        return 1;
    }
    for (j = 1; j <= len; j++)
    {
        MsgBuf b;
        char err[MSG_ERR];
        int errpos = 0;
        int ok;
        int got;
        if (j < len && ((unsigned char)text[j] & 0xC0) == 0x80)
        {
            continue;
        }
        memset(&b, 0, sizeof b);
        ok = msg_encode(text, (int)j, 0, lang, &b, &errpos, err);
        got = ok ? b.n : -1;
        msg_buf_free(&b);
        if (got == nbytes)
        {
            *rest = text + j;
            return 1;
        }
        if (got > nbytes)
        {
            break;
        }
    }
    return gm_err(d, line, "no character or tag of the text ends after %d bytes", nbytes);
}

/* ---- comment text ---- */

/* the tag at s ("{...}") when s starts a known tag: its length and name; 0 otherwise */
static int tag_at(const char* s, char* name, size_t cap)
{
    const char* e;
    size_t n;
    if (*s != '{')
    {
        return 0;
    }
    e = strchr(s, '}');
    if (!e)
    {
        return 0;
    }
    n = (size_t)(e - s) - 1;
    if (n == 0 || n >= cap)
    {
        return 0;
    }
    memcpy(name, s + 1, n);
    name[n] = 0;
    return (int)(e - s) + 1;
}

/* the text with the former tag spellings {speed n}, {page after n}, {end after n}, {color n}, {branch 0xnn} written as {spd_n}, {page_n},
   {end_n}, {rgb_n}, {brn_0xnn}, so the comment lines of a header show one notation whatever the text file used */
static char* canonical_tags(const char* text)
{
    static const struct
    {
        const char* old;
        const char* now;
    } map[] = {{"{speed ", "{spd_"}, {"{page after ", "{page_"}, {"{end after ", "{end_"}, {"{color ", "{rgb_"}, {"{clr_", "{rgb_"}, {"{branch ", "{brn_"}};
    char* r = (char*)xalloc(strlen(text) + 1);
    char* w = r;
    while (*text)
    {
        size_t i;
        int hit = 0;
        for (i = 0; i < sizeof map / sizeof map[0] && !hit; i++)
        {
            size_t n = strlen(map[i].old);
            if (!strncmp(text, map[i].old, n))
            {
                size_t d = n;
                while ((text[d] >= '0' && text[d] <= '9') || (!strcmp(map[i].now, "{brn_") && (text[d] == 'x' || (text[d] >= 'a' && text[d] <= 'f'))))
                {
                    d++;
                }
                if (d > n && text[d] == '}')
                {
                    strcpy(w, map[i].now);
                    w += strlen(map[i].now);
                    text += n;
                    hit = 1;
                }
            }
        }
        if (!hit)
        {
            *w++ = *text++;
        }
    }
    *w = 0;
    return r;
}

void gm_split_text(const char* original, GmList* lines)
{
    char* canon = canonical_tags(original);
    const char* text = canon;
    const char* start = text;
    const char* p = text;
    while (*p)
    {
        char tag[40];
        int tl = tag_at(p, tag, sizeof tag);
        if (tl)
        {
            int brk = !strcmp(tag, "nl") || !strcmp(tag, "page") || !strncmp(tag, "page_", 5) || !strncmp(tag, "page ", 5) ||
                      !strcmp(tag, "end") || !strncmp(tag, "end_", 4) || !strncmp(tag, "end ", 4) || !strcmp(tag, "F7");
            p += tl;
            if (brk && *p)
            {
                gm_list_add(lines, start, (size_t)(p - start));
                start = p;
            }
        }
        else
        {
            p++;
        }
    }
    gm_list_add(lines, start, (size_t)(p - start));
    free(canon);
}

char* gm_strip_end_tag(const char* text)
{
    size_t n = strlen(text);
    if (n >= 5 && !strcmp(text + n - 5, "{end}"))
    {
        n -= 5;
    }
    return xdup(text, n);
}

char* gm_trim_spaces(const char* text, int lead)
{
    size_t n = strlen(text);
    while (lead && *text == ' ')
    {
        text++;
        n--;
    }
    while (n && text[n - 1] == ' ')
    {
        n--;
    }
    return xdup(text, n);
}

void gm_quoted_lines(GmOut* o, const char* indent, const GmList* lines)
{
    int i;
    for (i = 0; i < lines->n; i++)
    {
        gm_out_printf(o, "%s//   \"%s\"\n", indent, lines->v[i]);
    }
}

/* 1 when the bytes have a glyph only the Japanese sheet has: a single byte code in 0x57..0xED, EF or F0 pairs, 0x03, 0x04, 0x17 */
static int is_japanese_glyph(const unsigned char* b, int n)
{
    int i = 0;
    while (i < n)
    {
        int c = b[i];
        int len = msg_code_len(b + i, n - i);
        if (len == 2 && (c == 0xEF || c == 0xF0))
        {
            return 1;
        }
        if (len == 1 && ((c >= 0x57 && c <= 0xED) || c == 0x03 || c == 0x04 || c == 0x17))
        {
            return 1;
        }
        i += len;
    }
    return 0;
}

int gm_flag_japanese(int lang, const unsigned char* b, int n)
{
    int i = 0;
    if (lang == MSG_LANG_ITALIAN)
    {
        return 0;
    }
    while (i < n)
    {
        int len = msg_code_len(b + i, n - i);
        /* 0xEE n is glyph 234 + n of the TEX_TIM sheet: kana and kanji, except the four the English text uses ('&', {L1}, {R1}, 'x') */
        if (len == 2 && b[i] == 0xEE && b[i + 1] != 0x12 && b[i + 1] != 0x16 && b[i + 1] != 0x17 && b[i + 1] != 0x1A)
        {
            return 1;
        }
        i += len;
    }
    return is_japanese_glyph(b, n);
}

/* ---- hex rows and offset rows ---- */

int gm_entry_rows(const GmDoc* d, const GmEntry* e, int* rowlen, int max)
{
    const GmAttr* t = gm_attr_nth(&e->attr, "rows", 0);
    const char* p;
    int n = 0;
    if (!t)
    {
        return 0;
    }
    p = t->value;
    while (*p)
    {
        char* end;
        long v;
        while (*p == ' ' || *p == ',')
        {
            p++;
        }
        if (!*p)
        {
            break;
        }
        v = strtol(p, &end, 10);
        if (end == p || v < 1 || v > 64 || n >= max)
        {
            gm_err(d, t->line, "bad @rows \"%s\"", t->value);
            return -1;
        }
        rowlen[n++] = (int)v;
        p = end;
    }
    return n;
}

int gm_hex_rows(const GmDoc* d, int line, GmOut* o, const unsigned char* b, int n, int indent, int width,
                unsigned flags, const int* rowlen, int nrowlen, int last_comma)
{
    int i = 0;
    int ri = 0;
    while (i < n)
    {
        int j = i;
        int lend = n;
        int k;
        while (j < n)
        {
            int c = b[j];
            int len = msg_code_len(b + j, n - j);
            int brk;
            j += len;
            brk = (c == 0xFC && (flags & GM_ROW_NL)) || (c == 0xFD && len == 2 && (flags & GM_ROW_PAGE)) ||
                  (c == 0xFE && len == 2 && (flags & GM_ROW_END)) || (c == 0xF7 && (flags & GM_ROW_F7));
            if (brk && j < n)
            {
                lend = j;
                break;
            }
        }
        while (i < lend)
        {
            int take = lend - i;
            if (ri < nrowlen)
            {
                take = rowlen[ri];
                if (take > lend - i)
                {
                    gm_err(d, line, "@rows: row %d is %d bytes but only %d are left in the line", ri + 1, take, lend - i);
                    return -1;
                }
            }
            else if (take > width)
            {
                take = width;
                if (flags & GM_ROW_TOKEN)
                {
                    k = i;
                    while (k < i + width)
                    {
                        int len = msg_code_len(b + k, lend - k);
                        if (k + len > i + width)
                        {
                            break;
                        }
                        k += len;
                    }
                    take = k - i;
                }
            }
            gm_out_printf(o, "%*s", indent, "");
            for (k = 0; k < take; k++)
            {
                gm_out_printf(o, k ? ", 0x%02X" : "0x%02X", b[i + k]);
            }
            i += take;
            ri++;
            if (i < n || last_comma)
            {
                gm_out_str(o, ",");
            }
            gm_out_str(o, "\n");
        }
    }
    if (ri < nrowlen)
    {
        gm_err(d, line, "@rows lists %d rows but the entry has %d", nrowlen, ri);
        return -1;
    }
    return ri;
}

void gm_ofs_row(GmOut* o, const char* value, int comma, int col, const char* comment)
{
    char head[64];
    int len;
    int pad;
    if (!col)
    {
        col = 14;
    }
    len = snprintf(head, sizeof head, "    %s%s", value, comma ? "," : "");
    pad = col - len;
    if (pad < 1)
    {
        pad = 1;
    }
    gm_out_printf(o, "%s%*s// %s\n", head, pad, "", comment);
}

/* ---- header frame ---- */

void gm_guard(const GmDoc* d, char* out, size_t cap)
{
    const GmLocale* l = gm_locale(d->locale);
    if (l && *l->upper)
    {
        snprintf(out, cap, "_MSG_%s_%s_H_", d->stem, l->upper);
    }
    else
    {
        snprintf(out, cap, "_MSG_%s_H_", d->stem);
    }
}

#define BUILD_USA   1       /* the build of the USA discs (no LOCALE_ macro) compiles the header */
#define BUILD_JAPAN 2       /* the build of the Japanese discs (LOCALE_JA_JP) compiles the header */

/*
    Which Dual Shock builds compile each generated header of en-us and ja-jp, from the dispatchers Bio2\def\MSG_X.H:
    every dispatcher has a branch for each locale, so the USA build compiles the en-us header and the Japanese build the
    ja-jp header of every family. The Japanese text files of ja-jp (MESS_JP, SUB_JP, NAMELIST_JP) and the PC captions of\n    ja-jp are included by the dispatchers of every locale, so both builds compile them.
    The PAL locales and en-gb are compiled by their own builds only and list their own products.
*/
static const struct
{
    const char* stem;
    const char* locale;
    int builds;
} g_builds[] =
{
    {"BRANCH",   "en-us", BUILD_USA},
    {"BRANCH",   "ja-jp", BUILD_JAPAN},
    {"CARD",     "en-us", BUILD_USA},
    {"CARD",     "ja-jp", BUILD_JAPAN},
    {"DOOR",     "en-us", BUILD_USA},
    {"DOOR",     "ja-jp", BUILD_JAPAN},
    {"DOOR_EX",  "en-us", BUILD_USA},
    {"DOOR_EX",  "ja-jp", BUILD_JAPAN},
    {"ENDING",   "en-us", BUILD_USA},
    {"ENDING",   "ja-jp", BUILD_JAPAN},
    {"MESS",     "en-us", BUILD_USA},
    {"MESS",     "ja-jp", BUILD_JAPAN},
    {"NAMELIST", "en-us", BUILD_USA},
    {"NAMELIST", "ja-jp", BUILD_JAPAN},
    {"NAMELIST_JP", "ja-jp", BUILD_USA | BUILD_JAPAN},
    {"MESS_JP",  "ja-jp", BUILD_USA | BUILD_JAPAN},
    {"SUB_JP",   "ja-jp", BUILD_USA | BUILD_JAPAN},
    {"PC",       "ja-jp", BUILD_USA | BUILD_JAPAN},
    {"EX_BATTLE", "en-us", BUILD_USA},
    {"EX_BATTLE", "ja-jp", BUILD_JAPAN},
    {"SUB",      "en-us", BUILD_USA},
    {"SUB",      "ja-jp", BUILD_JAPAN},
    {"TITLE",    "en-us", BUILD_USA},
    {"TITLE",    "ja-jp", BUILD_JAPAN},
};

/* the product lines of the banner of this header; 0 and an error when a header of en-us or ja-jp has no row in g_builds */
static int banner_products(const GmDoc* d, const GmLocale* l, const char** line, int* nline)
{
    size_t i;
    int builds = 0;
    *nline = 0;
    if (!*d->locale || !strcmp(d->locale, "en-us") || !strcmp(d->locale, "ja-jp"))
    {
        if (*d->locale)
        {
            for (i = 0; i < sizeof g_builds / sizeof g_builds[0]; i++)
            {
                if (!strcmp(g_builds[i].stem, d->stem) && !strcmp(g_builds[i].locale, d->locale))
                {
                    builds = g_builds[i].builds;
                }
            }
            if (!builds)
            {
                return gm_err(d, 0, "no row for MSG_%s of %s in the table of builds (g_builds in gen_msg.c)", d->stem, d->locale);
            }
        }
        else
        {
            builds = BUILD_USA | BUILD_JAPAN;
        }
        if (builds & BUILD_USA)
        {
            line[(*nline)++] = gm_locale("en-us")->product[0];
        }
        if (builds & BUILD_JAPAN)
        {
            line[(*nline)++] = gm_locale("ja-jp")->product[0];
        }
        return 1;
    }
    for (i = 0; i < 2 && l->product[i]; i++)
    {
        line[(*nline)++] = l->product[i];
    }
    return 1;
}

/* prefix and t, with %L replaced by the locale name and %N by the language name, without the line end */
static void put_text(GmOut* o, const char* prefix, const char* t, const GmLocale* l)
{
    gm_out_str(o, prefix);
    while (*t)
    {
        if (t[0] == '%' && t[1] == 'L')
        {
            gm_out_str(o, l->name);
            t += 2;
        }
        else if (t[0] == '%' && t[1] == 'N')
        {
            gm_out_str(o, l->language);
            t += 2;
        }
        else
        {
            gm_out_put(o, t, 1);
            t++;
        }
    }
}

static void put_template(GmOut* o, const char* prefix, const char* t, const GmLocale* l)
{
    put_text(o, prefix, t, l);
    gm_out_str(o, "\n");
}

/* the families whose text is English in the TEX_PAL locales: there is no translation to write */
static int english_only(const char* stem)
{
    return !strcmp(stem, "TITLE") || !strcmp(stem, "ENDING") || !strcmp(stem, "EX_BATTLE") || !strcmp(stem, "DOOR_EX");
}

/* The font legend of the TEX_PAL locales: a block comment at the head of MSG_MESS.H of the locale, which every other header of the locale refers to. */
static const char* const g_pal_legend[] =
{
    "Font codes of the %N message strings (the other def\\%L MSG_*.H headers refer to this",
    "legend). Glyphs come from the TEX_PAL_TIM font sheet, 8x14 cells, 18 to a row:",
    "  00 space   01 blank (not '.')   02 right arrow",
    "  03-0A button symbols L2 R2 L1 R1 triangle circle cross square   0B down arrow",
    "  0C-15 '0'-'9'   16 ':'   17 ';'   18 ','   19 closing quote   1A '!'   1B '?'   1C \"!?\"",
    "  1D-36 'A'-'Z'   37 '('   38 '/'   39 ')'   3A apostrophe   3B '-'   3C middle dot",
    "  3D-56 'a'-'z' (letters are ASCII - 0x24)",
    "  57-5D Ä ä Ö ö Ü ü ß      5E-63 À à Â â È è      64-6B É é Ê ê Ï ï Î î",
    "  6C-73 Ô ô Ù ù Û û Ç ç    74-77 \"S.\" \"T.\" \"A.\" \"R.\"",
    "  78 opening quote   79 '.'   7A-7C leader and dashes   7D '+'   7E '='   7F '&'",
    "  80-89 Ch ch Ll ll Ñ ñ Ë ë ° ª      8A-93 Á á Í í Ó ó Ú ú ¿ ¡",
    "  94-9D Ì ì Ò ò $ * „ “ ‘ œ          9E up arrow   9F left arrow",
    "The control codes (0xF5, 0xF7-0xFE) and the way the comments write them are those of the legend",
    "in MSG_MESS.H. Strings marked \"English\" have no %N source.",
};

/* the introduction comment: the pointer to the font legend and what is special about the text of the family in this locale */
static void put_intro(const GmDoc* d, const GmLocale* l, GmOut* o)
{
    if (l->pal && !strcmp(d->stem, "MESS"))
    {
        size_t i;
        size_t n = sizeof g_pal_legend / sizeof g_pal_legend[0];
        for (i = 0; i < n; i++)
        {
            put_text(o, i ? "   " : "/* ", g_pal_legend[i], l);
            gm_out_str(o, i == n - 1 ? " */\n" : "\n");
        }
    }
    else if (l->pal)
    {
        put_template(o, "// ", "Font codes (TEX_PAL sheet) and the comment notation: see the legend in %L\\MSG_MESS.H.", l);
        if (english_only(d->stem))
        {
            put_template(o, "// ", "The text is English (no %N source).", l);
        }
        else if (!strcmp(d->stem, "CARD"))
        {
            put_template(o, "// ", "In this sheet '.' is 0x79 and 0x01 is a blank.", l);
            put_template(o, "// ", "Messages " GM_CARD_PAL_ENGLISH " have no %N text and are in English.", l);
        }
    }
    else
    {
        put_template(o, "// ", "Font codes and the comment notation: see the legend in MSG_MESS.H.", l);
    }
    gm_put_notes(o, &d->attr, "// ");
}

int gm_open_header(const GmDoc* d, GmOut* o)
{
    const GmLocale* l = gm_locale(d->locale);
    char guard[96];
    int i;
    const char* line[4];
    int nline;
    if (!l)
    {
        return gm_err(d, 0, "unknown locale \"%s\"", d->locale);
    }
    if (!banner_products(d, l, line, &nline))
    {
        return 0;
    }
    gm_guard(d, guard, sizeof guard);
    gm_out_str(o,
        "/*\n"
        " *  Resident Evil 2 DUAL SHOCK Version (1998)\n"
        " *  Complete Decompilation (MIPS R3000A ASM -> C)\n"
        " *\n"
        " *  Sony PlayStation (1994)\n");
    for (i = 0; i < nline; i++)
    {
        gm_out_printf(o, " *  %s\n", line[i]);
    }
    gm_out_str(o, " *\n");
    if (*d->locale)
    {
        gm_out_printf(o, " *  D:\\Bio2\\def\\%s\\MSG_%s.H\n", d->locale, d->stem);
    }
    else
    {
        gm_out_printf(o, " *  D:\\Bio2\\def\\MSG_%s.H\n", d->stem);
    }
    gm_out_str(o, " *\n");
    gm_out_str(o, " *  note: this file is auto-generated before executable build process -- DO NOT MODIFY\n");
    if (*d->locale)
    {
        gm_out_printf(o, " *  source: Bio2\\data\\message\\%s\\MSG_%s.TXT\n", d->locale, d->stem);
    }
    else
    {
        gm_out_printf(o, " *  source: Bio2\\data\\message\\MSG_%s.TXT\n", d->stem);
    }
    gm_out_str(o, " */\n\n");
    gm_out_printf(o, "#ifndef %s\n#define %s\n\n", guard, guard);
    put_intro(d, l, o);
    gm_out_str(o, "\n");
    return 1;
}

void gm_close_header(const GmDoc* d, GmOut* o)
{
    char guard[96];
    gm_guard(d, guard, sizeof guard);
    gm_out_printf(o, "#endif      // %s\n", guard);
}

/* ---- defaults of the generator: what the text files do not say ---- */

/*
    Every array the generator writes: its offset table, which glyph sheet it is drawn with and how many zero bytes follow
    its last string. The text files name the array (@array) and nothing else of this.
*/
static const GmArrayDef g_arrays[] =
{
    /* name              stem        offset table                 source            pairs  pad */
    {"branch_data",      "BRANCH",   "branch_ofs",                GM_SRC_LOCALE,    1,     GM_PAD_ALIGN4},
    {"card_mes_data",    "CARD",     "card_mes_ofs",              GM_SRC_LOCALE,    0,     GM_PAD_ALIGN4},
    {"door_msg",         "DOOR",     "door_msg_ptr",              GM_SRC_LOCALE,    0,     GM_PAD_ALIGN4},
    {"pc_mes_data",      "PC",       "pc_mes_ofs",                GM_SRC_LOCALE,    0,     GM_PAD_ALIGN4},
    {"mess_u_data",      "MESS",     "mess_u_ofs",                GM_SRC_ALT,       0,     GM_PAD_ALIGN4},
    {"mess_tbl_data",    "MESS_JP",  "mess_tbl_ofs",              GM_SRC_JAPANESE,  0,     GM_PAD_ALIGN4},
    {"mess_sub_data",    "SUB_JP",   "mess_sub_ofs",              GM_SRC_JAPANESE,  0,     GM_PAD_ALIGN4},
    {"mess_sub_u_data",  "SUB",      "mess_sub_u_ofs",            GM_SRC_ALT,       0,     GM_PAD_ALIGN4},
    {"namelist_data",    "NAMELIST_JP", "namelist_ofs",              GM_SRC_JAPANESE,  0,     GM_PAD_ALIGN4},
    {"namelist_u_data",  "NAMELIST", "namelist_u_ofs",            GM_SRC_ALT,       0,     GM_PAD_ALIGN4},
    {"Open_msg_00",      "TITLE",    "Open_msg_ptr",              GM_SRC_LOCALE,    0,     0},
    {"Ending_msg_text",  "ENDING",   "Ending_msg_ofs_tbl",        GM_SRC_LOCALE,    0,     1},
    {"Stage6_msg_text",  "EX_BATTLE", "Stage6_unused_msg_ofs_tbl", GM_SRC_LOCALE,    0,     0},
    {"Door_ex_mess",     "DOOR_EX",  "Door_ex_mess_ptr",          GM_SRC_LOCALE,    0,     0},
};

static const GmArrayDef* find_array(const char* name)
{
    size_t i;
    for (i = 0; i < sizeof g_arrays / sizeof g_arrays[0]; i++)
    {
        if (!strcmp(g_arrays[i].name, name))
        {
            return &g_arrays[i];
        }
    }
    return NULL;
}

const GmArrayDef* gm_array_def(const GmDoc* d, const GmSect* s)
{
    const GmArrayDef* a = find_array(s->name);
    size_t i;
    char known[160];
    if (a && !strcmp(a->stem, d->stem))
    {
        return a;
    }
    known[0] = 0;
    for (i = 0; i < sizeof g_arrays / sizeof g_arrays[0]; i++)
    {
        if (!strcmp(g_arrays[i].stem, d->stem))
        {
            size_t n = strlen(known);
            snprintf(known + n, sizeof known - n, "%s%s", n ? ", " : "", g_arrays[i].name);
        }
    }
    gm_err(d, s->line, "@array %s is not an array of MSG_%s.TXT (its arrays: %s)", s->name, d->stem, known);
    return NULL;
}

const char* gm_ofs_name(const GmDoc* d, const GmSect* s)
{
    const GmArrayDef* a = gm_array_def(d, s);
    return a ? a->ofs : NULL;
}

/* The text of a file the locale of which does not say its language: the PC captions are Japanese in every locale
   (the PAL ones are translated), the ja-jp files of the families that keep the English text are English. */
static int locale_text_japanese(const GmDoc* d)
{
    if (!strcmp(d->stem, "PC"))
    {
        return 1;
    }
    if (strcmp(d->locale, "ja-jp"))
    {
        return 0;
    }
    return strcmp(d->stem, "DOOR_EX") && strcmp(d->stem, "ENDING") && strcmp(d->stem, "EX_BATTLE") && strcmp(d->stem, "TITLE");
}

int gm_default_lang(const GmDoc* d, const GmArrayDef* a, const GmEntry* e)
{
    const GmLocale* l = gm_locale(d->locale);
    if (a->source == GM_SRC_JAPANESE)
    {
        return MSG_LANG_JAPANESE;
    }
    if (l && l->pal)
    {
        return MSG_LANG_ITALIAN;
    }
    if (a->pairs)
    {
        return e && e->nidx >= 1 && !(e->idx[0] & 1) ? MSG_LANG_JAPANESE : MSG_LANG_ENGLISH;
    }
    return a->source == GM_SRC_LOCALE && locale_text_japanese(d) ? MSG_LANG_JAPANESE : MSG_LANG_ENGLISH;
}

int gm_array_size(const GmDoc* d, const GmSect* s, const GmArrayDef* a, int text_bytes, int* declared, int* written)
{
    int pad = a->pad == GM_PAD_ALIGN4 ? (-text_bytes) & 3 : a->pad;
    const GmAttr* t = gm_attr_nth(&s->attr, "pad", 0);
    int implicit = 0;
    if (t)
    {
        if (!gm_parse_int(t->value, &pad) || pad > 64)
        {
            return gm_err(d, t->line, "@pad must be a number of zero bytes from 0 to 64, not \"%s\"", t->value);
        }
    }
    else if (a->source == GM_SRC_ALT && !strcmp(d->locale, "ja-jp") && (!strcmp(a->stem, "SUB") || !strcmp(a->stem, "NAMELIST")))
    {
        implicit = 1;
    }
    *declared = text_bytes + pad;
    *written = implicit ? 0 : pad;
    return 1;
}

/*
    The comment texts above the arrays and tables, one row per (array, kind, locales); a row with locales ""
    holds for every locale, otherwise for the listed ones. Lines keep the hard breaks of the former text files.
    {n} is the number of entries, {code X} the font code of the character X.
*/
typedef struct
{
    const char* array;
    const char* kind;
    const char* locales;
    const char* line[8];
} CommentRow;

static const CommentRow g_comments[] =
{
    {"branch_data", "title", "",
        {"branch-prompt option glyph strings, each ending in 0xFE", NULL}},
    {"branch_data", "ofs-title", "de-de es-es fr-fr it-it",
        {"byte offsets into branch_data, one per option: there is no second set of strings for Mode 1", NULL}},
    {"branch_data", "ofs-title", "en-gb en-us ja-jp",
        {"byte offsets into branch_data, in pairs indexed by Mode", NULL}},
    {"card_mes_data", "title", "",
        {"message string pool", NULL}},
    {"card_mes_data", "ofs-title", "",
        {"per-message pool offsets", NULL}},
    {"door_msg", "title", "",
        {"packed lock-message glyph strings (see door_msg_ptr)", NULL}},
    {"door_msg", "ofs-title", "de-de es-es",
        {"offsets into door_msg for the three lock messages; messages 1 and 2 are the first and second line of one text", NULL}},
    {"door_msg", "ofs-title", "fr-fr it-it",
        {"offsets into door_msg for the three lock messages; message 1, the first line of the pair, is empty", NULL}},
    {"door_msg", "ofs-title", "en-gb en-us",
        {"offsets into door_msg for the three lock messages", NULL}},
    {"door_msg", "ofs-title", "ja-jp",
        {"offsets into door_msg for the two lock messages", NULL}},
    {"pc_mes_data", "title", "de-de es-es fr-fr it-it",
        {"byte data indexed via pc_mes_ofs: the caption lines of Computer200", NULL}},
    {"pc_mes_data", "title", "en-gb en-us ja-jp",
        {"byte data indexed via pc_mes_ofs; Computer200 stores pointers into it, which only the Japanese",
        "build reads, to draw the strings as captions", NULL}},
    {"pc_mes_data", "ofs-title", "",
        {"byte offsets into pc_mes_data used by Computer200", NULL}},
    {"mess_u_data", "title", "",
        {"message strings, Mess_set table mess_tbl (alternate text source)", NULL}},
    {"mess_u_data", "ofs-title", "",
        {"byte offsets into mess_u_data", NULL}},
    {"mess_tbl_data", "title", "",
        {"message strings, Mess_set table mess_tbl (normal text source)", NULL}},
    {"mess_tbl_data", "ofs-title", "",
        {"byte offsets into mess_tbl_data", NULL}},
    {"mess_sub_data", "title", "",
        {"message strings, Mess_set table mess_sub (normal text source)", NULL}},
    {"mess_sub_data", "ofs-title", "",
        {"byte offsets into mess_sub_data", NULL}},
    {"mess_sub_u_data", "title", "",
        {"message strings, Mess_set table mess_sub (alternate text source)",
        "Where the two locales differ, the Japanese build has its own strings. The entry numbers and byte",
        "offsets in the comments outside those blocks are the USA ones: the Japanese table has one more",
        "entry, 36, so every later entry is numbered one higher there.", NULL}},
    {"mess_sub_u_data", "ofs-title", "",
        {"byte offsets into mess_sub_u_data", NULL}},
    {"namelist_data", "title", "",
        {"item name glyph strings (normal text source)", NULL}},
    {"namelist_data", "ofs-title", "",
        {"byte offsets into namelist_data by name number; 0x82-0x8B are the Item_attribute alternates", NULL}},
    {"namelist_u_data", "title", "",
        {"item name glyph strings (alternate text source)",
        "Entries 36 and 87 differ in the Japanese build. The byte offsets in the other comments are the USA",
        "ones; the Japanese offsets are listed in its namelist_u_ofs.", NULL}},
    {"namelist_u_data", "ofs-title", "",
        {"byte offsets into namelist_u_data, numbered like namelist_ofs", NULL}},
    {"Open_msg_00", "title", "",
        {"opening-message text/control-code data, indexed through Open_msg_ptr", NULL}},
    {"Open_msg_00", "ptr-title", "",
        {"byte offset into Open_msg_00 of each opening message", NULL}},
    {"Ending_msg_text", "title", "",
        {"Ending message text: one packed array, each line a run of font codes ending at the 0xFE",
        "terminator and followed by a 0x00 byte (Ending_main copies a line up to the 0xFE). The 0x00",
        "bytes inside a line are word breaks. Line offsets are in Ending_msg_ofs_tbl; Ending_msg_row_tbl",
        "points at the lines through the ENDING_MSG_OFS_n constants.", NULL}},
    {"Ending_msg_text", "ofs-title", "",
        {"Offset of each of the {n} lines in Ending_msg_text; no code reads this table.", NULL}},
    {"Stage6_msg_text", "ofs-title", "",
        {"byte offset of each text line in Stage6_msg_text; not read by any code", NULL}},
    {"Stage6_msg_text", "text-comment", "",
        {"Opening briefing, {n} lines of font codes: 0x00 space, {code .} '.', {code “} / {code ”} opening / closing",
        "double quote, 0x0C-0x15 '0'-'9', 0x18 ',', 0x1A '!', letters ASCII - 0x24. 0xFE ends a line and",
        "one 0x00 follows it. The lines of page 1 come first, then those of page 2.", NULL}},
    {"Stage6_msg_text", "blank-title", "",
        {"message line with no characters", NULL}},
    {"Stage6_msg_text", "ptr-title", "",
        {"the lines of both pages in screen order, 10 per page", NULL}},
    {"Stage6_msg_text", "delay-comment", "",
        {"Typing delay per character: a character stays the newest one for value + 1 frames. The table",
        "has one entry per character of the {n} lines (one row each), but the index restarts at 0 on page",
        "2, so page 2 reads the entries of the first page lines again and the entries of the page 2 lines are",
        "never read.", NULL}},
    {"Door_ex_mess", "title", "",
        {"the four result-screen messages (see DOOR_EX_MESS)", NULL}},
    {"Door_ex_mess", "ofs-title", "",
        {"byte offset of each message within Door_ex_mess (Time, Push, Line1a, Line1b); no code reads it", NULL}},
    {"Door_ex_mess", "pad-note", "",
        {"pad to 2-byte alignment ahead of Door_ex_mess_ptr", NULL}},
};

static const CommentRow* find_comment(const GmDoc* d, const GmSect* s, const char* kind)
{
    size_t i;
    for (i = 0; i < sizeof g_comments / sizeof g_comments[0]; i++)
    {
        const CommentRow* r = &g_comments[i];
        if (strcmp(r->array, s->name) || strcmp(r->kind, kind))
        {
            continue;
        }
        if (!*r->locales)
        {
            return r;
        }
        {
            size_t n = strlen(d->locale);
            const char* p = r->locales;
            while ((p = strstr(p, d->locale)) != NULL)
            {
                if ((p == r->locales || p[-1] == ' ') && (p[n] == 0 || p[n] == ' '))
                {
                    return r;
                }
                p++;
            }
        }
    }
    return NULL;
}

int gm_has_comment(const GmDoc* d, const GmSect* s, const char* kind)
{
    return find_comment(d, s, kind) != NULL;
}

char* gm_expand(const GmDoc* d, int line, int lang, const char* s, int n)
{
    GmOut o;
    memset(&o, 0, sizeof o);
    while (*s)
    {
        if (!strncmp(s, "{n}", 3))
        {
            gm_out_printf(&o, "%d", n);
            s += 3;
        }
        else if (!strncmp(s, "{code ", 6))
        {
            const char* e = strchr(s, '}');
            char* x;
            MsgBuf b;
            int ok;
            if (!e)
            {
                gm_err(d, line, "{code is not closed in \"%s\"", s);
                gm_out_free(&o);
                return NULL;
            }
            x = (char*)gm_alloc((size_t)(e - s) - 5);
            memcpy(x, s + 6, (size_t)(e - s) - 6);
            x[(e - s) - 6] = 0;
            memset(&b, 0, sizeof b);
            ok = gm_encode_text(d, line, x, lang, &b);
            free(x);
            if (ok && b.n != 1)
            {
                ok = gm_err(d, line, "{code} needs a character that is one byte of the font, \"%.*s\" is %d", (int)(e - s) - 6, s + 6, b.n);
            }
            if (!ok)
            {
                msg_buf_free(&b);
                gm_out_free(&o);
                return NULL;
            }
            gm_out_printf(&o, "0x%02X", b.p[0]);
            msg_buf_free(&b);
            s = e + 1;
        }
        else
        {
            gm_out_put(&o, s, 1);
            s++;
        }
    }
    if (!o.p)
    {
        gm_out_str(&o, "");
    }
    return o.p;
}

void gm_put_notes(GmOut* o, const GmAttrs* a, const char* prefix)
{
    int i;
    int n = gm_attr_count(a, "note");
    for (i = 0; i < n; i++)
    {
        const char* v = gm_attr_nth(a, "note", i)->value;
        if (*v)
        {
            gm_out_printf(o, "%s%s\n", prefix, v);
        }
        else
        {
            size_t k = strlen(prefix);
            while (k && prefix[k - 1] == ' ')
            {
                k--;
            }
            gm_out_put(o, prefix, k);
            gm_out_str(o, "\n");
        }
    }
}

int gm_comment_block(const GmDoc* d, const GmSect* s, const char* kind, int lang, int n, int block, GmOut* o)
{
    const CommentRow* r = find_comment(d, s, kind);
    int count = 0;
    int i;
    if (!r)
    {
        return gm_err(d, s->line, "no comment text \"%s\" for @array %s in %s", kind, s->name, d->locale);
    }
    while (count < 8 && r->line[count])
    {
        count++;
    }
    for (i = 0; i < count; i++)
    {
        char* t = gm_expand(d, s->line, lang, r->line[i], n);
        if (!t)
        {
            return 0;
        }
        if (block)
        {
            gm_out_printf(o, "%s%s%s\n", i ? "   " : "/* ", t, i == count - 1 ? " */" : "");
        }
        else if (*t)
        {
            gm_out_printf(o, "// %s\n", t);
        }
        else
        {
            gm_out_str(o, "//\n");
        }
        free(t);
    }
    if (!strcmp(kind, "title"))
    {
        gm_put_notes(o, &s->attr, "// ");
    }
    return 1;
}

/* ---- the offset table comment of a text ---- */

static int cp_is_cont(unsigned char c)
{
    return (c & 0xC0) == 0x80;
}

static int cp_count(const char* s, size_t n)
{
    int c = 0;
    size_t i;
    for (i = 0; i < n; i++)
    {
        if (!cp_is_cont((unsigned char)s[i]))
        {
            c++;
        }
    }
    return c;
}

/* bytes of the first cps code points of s */
static size_t cp_bytes(const char* s, int cps)
{
    size_t i = 0;
    int c = 0;
    while (s[i])
    {
        if (!cp_is_cont((unsigned char)s[i]))
        {
            if (c == cps)
            {
                break;
            }
            c++;
        }
        i++;
    }
    return i;
}

/* 1 when t is a non empty run of digits */
static int all_digits(const char* t)
{
    if (!*t)
    {
        return 0;
    }
    while (*t >= '0' && *t <= '9')
    {
        t++;
    }
    return !*t;
}

/* length of the tag "{...}" at s when the table comments drop it ({item}, {g:..} and {byte ..} stay), else 0; *color is 1 for {rgb_n} */
static int drop_tag(const char* s, int* color)
{
    const char* e;
    char c[40];
    size_t n;
    const char* a = NULL;
    *color = 0;
    if (*s != '{')
    {
        return 0;
    }
    e = strchr(s, '}');
    if (!e || e - s > 24)
    {
        return 0;
    }
    n = (size_t)(e - s) - 1;
    memcpy(c, s + 1, n);
    c[n] = 0;
    if (!strcmp(c, "end") || !strcmp(c, "nl") || !strcmp(c, "page") || !strcmp(c, "F5") || !strcmp(c, "F6") || !strcmp(c, "F7"))
    {
        return (int)(e - s) + 1;
    }
    if (!strncmp(c, "color ", 6) || !strncmp(c, "rgb_", 4) || !strncmp(c, "clr_", 4))
    {
        a = c + (c[1] == 'o' ? 6 : 4);
        *color = 1;
    }
    else
    {
        /* tags with a number: {speed n} {page after n} {end after n} and their short spellings */
        static const char* const prefix[] = {"speed ", "spd_", "page after ", "page_", "end after ", "end_"};
        size_t i;
        for (i = 0; i < sizeof prefix / sizeof prefix[0]; i++)
        {
            if (!strncmp(c, prefix[i], strlen(prefix[i])))
            {
                a = c + strlen(prefix[i]);
                break;
            }
        }
    }
    if (a)
    {
        if (!all_digits(a))
        {
            *color = 0;
            return 0;
        }
        return (int)(e - s) + 1;
    }
    if ((!strncmp(c, "branch 0x", 9) && strlen(c) == 11) || (!strncmp(c, "brn_0x", 6) && strlen(c) == 8))
    {
        return (int)(e - s) + 1;
    }
    return 0;
}

char* gm_summary(const char* text, int pal)
{
    GmList lines;
    GmOut o;
    char* r;
    int i;
    memset(&lines, 0, sizeof lines);
    memset(&o, 0, sizeof o);
    gm_split_text(text, &lines);
    for (i = 0; i < lines.n; i++)
    {
        const char* s = lines.v[i];
        GmOut part;
        char* t;
        size_t a = 0;
        size_t b;
        memset(&part, 0, sizeof part);
        while (*s)
        {
            int color;
            int tl = drop_tag(s, &color);
            if (tl)
            {
                if (color && pal)
                {
                    gm_out_put(&part, " ", 1);
                }
                s += tl;
            }
            else
            {
                gm_out_put(&part, s, 1);
                s++;
            }
        }
        gm_out_put(&part, "", 1);
        t = part.p;
        b = strlen(t);
        while (a < b && t[a] == ' ')
        {
            a++;
        }
        if (a < b)
        {
            if (o.n)
            {
                gm_out_put(&o, " ", 1);
            }
            if (pal)
            {
                gm_out_put(&o, t, b);
            }
            else
            {
                while (t[b - 1] == ' ')
                {
                    b--;
                }
                gm_out_put(&o, t + a, b - a);
            }
        }
        gm_out_free(&part);
    }
    gm_list_free(&lines);
    gm_out_put(&o, "", 1);
    r = o.p;
    if (pal)
    {
        /* collapse runs of blanks, trim */
        size_t w = 0;
        size_t k;
        size_t n = strlen(r);
        for (k = 0; k < n; k++)
        {
            if (r[k] == ' ' && (w == 0 || r[w - 1] == ' '))
            {
                continue;
            }
            r[w++] = r[k];
        }
        while (w && r[w - 1] == ' ')
        {
            w--;
        }
        r[w] = 0;
    }
    if (cp_count(r, strlen(r)) > 60)
    {
        size_t cut = cp_bytes(r, 57);
        if (!pal)
        {
            while (cut && r[cut - 1] == ' ')
            {
                cut--;
            }
        }
        memcpy(r + cut, "...", 4);
    }
    return r;
}

/* ---- numbering of the entries ---- */

int gm_slot_count(const GmDoc* d, const GmSect* s, int* nslots)
{
    int i;
    int j;
    int max = -1;
    int* claimed;
    for (i = 0; i < s->nent; i++)
    {
        const GmEntry* e = &s->ent[i];
        if (!e->nidx && *e->label)
        {
            return gm_err(d, e->line, "entry [%s]: an entry label is a list of table numbers (\"3\", \"0, 9\", \"42, 43+4\") or empty", e->label);
        }
        for (j = 0; j < e->nidx; j++)
        {
            if (e->idx[j] > max)
            {
                max = e->idx[j];
            }
        }
    }
    claimed = (int*)calloc((size_t)(max + 2), sizeof *claimed);
    if (!claimed)
    {
        return gm_err(d, 0, "out of memory");
    }
    for (i = 0; i < s->nent; i++)
    {
        const GmEntry* e = &s->ent[i];
        for (j = 0; j < e->nidx; j++)
        {
            if (claimed[e->idx[j]]++)
            {
                gm_err(d, e->line, "offset table number %d is claimed twice", e->idx[j]);
                free(claimed);
                return 0;
            }
        }
    }
    for (i = 0; i <= max; i++)
    {
        if (!claimed[i])
        {
            int at = s->line;
            for (j = 0; j < s->nent; j++)
            {
                int k;
                for (k = 0; k < s->ent[j].nidx; k++)
                {
                    if (s->ent[j].idx[k] > i)
                    {
                        at = s->ent[j].line;
                        break;
                    }
                }
                if (at != s->line)
                {
                    break;
                }
            }
            gm_err(d, at, "no entry [%d]: the numbers of @array %s must run 0, 1, 2, ... without a gap (renumber the entries after a deleted one)", i, s->name);
            free(claimed);
            return 0;
        }
    }
    free(claimed);
    *nslots = max + 1;
    return 1;
}

int gm_check_numbered(const GmDoc* d, const GmSect* s)
{
    int i;
    for (i = 0; i < s->nent; i++)
    {
        const GmEntry* e = &s->ent[i];
        if (!(e->nidx == 1 && e->idx[0] == i && !e->delta[0]))
        {
            return gm_err(d, e->line, "entry [%s] is entry %d of @array %s and must be written [%d]", e->label, i, s->name, i);
        }
    }
    return 1;
}

/* ---- text file reader ---- */

static int utf8_ok(const unsigned char* s, size_t n, size_t* bad)
{
    size_t i = 0;
    while (i < n)
    {
        unsigned c = s[i];
        size_t len = c == 0 ? 0 : c < 0x80 ? 1 : (c >> 5) == 6 ? 2 : (c >> 4) == 14 ? 3 : (c >> 3) == 30 ? 4 : 0;
        size_t k;
        if (!len || i + len > n || (len == 2 && c < 0xC2))
        {
            *bad = i;
            return 0;
        }
        for (k = 1; k < len; k++)
        {
            if ((s[i + k] & 0xC0) != 0x80)
            {
                *bad = i;
                return 0;
            }
        }
        i += len;
    }
    return 1;
}

/* the numbers of "3, 7, 9" or "42, 43+4" (slot 43 points 4 bytes into the string): 1 when label is such a list (at most max numbers) */
static int parse_numbers(const char* label, int* idx, int* delta, int max, int* count)
{
    const char* p = label;
    int n = 0;
    while (*p)
    {
        char* end;
        long v;
        if (!isdigit((unsigned char)*p) || n >= max)
        {
            return 0;
        }
        v = strtol(p, &end, 10);
        if (v > 0xFFFF)
        {
            return 0;
        }
        delta[n] = 0;
        idx[n++] = (int)v;
        p = end;
        if (*p == '+')
        {
            long k;
            p++;
            if (!isdigit((unsigned char)*p))
            {
                return 0;
            }
            k = strtol(p, &end, 10);
            if (k < 1 || k > 0xFFFF)
            {
                return 0;
            }
            delta[n - 1] = (int)k;
            p = end;
        }
        while (*p == ' ')
        {
            p++;
        }
        if (*p == ',')
        {
            p++;
            while (*p == ' ')
            {
                p++;
            }
            if (!*p)
            {
                return 0;
            }
        }
        else if (*p)
        {
            return 0;
        }
    }
    *count = n;
    return 1;
}

static void doc_free(GmDoc* d)
{
    int i;
    int j;
    int k;
    for (i = 0; i < d->nsect; i++)
    {
        GmSect* s = &d->sect[i];
        for (j = 0; j < s->nent; j++)
        {
            GmEntry* e = &s->ent[j];
            for (k = 0; k < e->nlines; k++)
            {
                free(e->lines[k]);
            }
            free(e->lines);
            free(e->lineno);
            free(e->label);
            free(e->text);
            attrs_free(&e->attr);
        }
        free(s->ent);
        free(s->name);
        attrs_free(&s->attr);
    }
    free(d->sect);
    attrs_free(&d->attr);
    free(d->path);
}

static int parse_doc(GmDoc* d, const unsigned char* data, size_t n)
{
    size_t pos = 0;
    int lineno = 0;
    int ok = 1;
    GmSect* sect = NULL;
    GmEntry* ent = NULL;
    size_t bad;
    if (n >= 3 && data[0] == 0xEF && data[1] == 0xBB && data[2] == 0xBF)
    {
        pos = 3;
    }
    if (!utf8_ok(data + pos, n - pos, &bad))
    {
        int l = 1;
        size_t i;
        for (i = pos; i < pos + bad; i++)
        {
            l += data[i] == '\n';
        }
        return gm_err(d, l, "not valid UTF-8 (or holds a NUL byte)");
    }
    while (pos < n)
    {
        size_t eol = pos;
        const char* s;
        size_t len;
        lineno++;
        while (eol < n && data[eol] != '\n')
        {
            eol++;
        }
        len = eol - pos;
        s = (const char*)data + pos;
        pos = eol < n ? eol + 1 : n;
        if (len && s[len - 1] == '\r')
        {
            len--;
        }
        if (memchr(s, '\r', len))
        {
            ok = gm_err(d, lineno, "stray carriage return");
            continue;
        }
        while (len && (*s == ' ' || *s == '\t'))
        {
            s++;
            len--;
        }
        while (len && (s[len - 1] == ' ' || s[len - 1] == '\t'))
        {
            len--;
        }
        if (!len || *s == '#')
        {
            continue;
        }
        if (*s == '@')
        {
            size_t nn = 1;
            const char* val;
            size_t nv;
            while (nn < len && (isalnum((unsigned char)s[nn]) || s[nn] == '-' || s[nn] == '_'))
            {
                nn++;
            }
            if (nn == 1)
            {
                ok = gm_err(d, lineno, "a directive needs a name after '@'");
                continue;
            }
            if (nn < len && s[nn] != ' ' && s[nn] != '\t')
            {
                ok = gm_err(d, lineno, "a blank must follow the directive name");
                continue;
            }
            val = s + (nn < len ? nn + 1 : nn);
            nv = (size_t)(s + len - val);
            if (nn == 6 && !strncmp(s + 1, "array", 5))
            {
                size_t k;
                for (k = 0; k < nv; k++)
                {
                    if (val[k] == ' ' || val[k] == '\t')
                    {
                        break;
                    }
                }
                if (!nv || k < nv)
                {
                    ok = gm_err(d, lineno, "@array needs one name");
                    continue;
                }
                if (d->nsect == d->capsect)
                {
                    d->capsect = d->capsect ? d->capsect * 2 : 4;
                    d->sect = (GmSect*)xrealloc(d->sect, (size_t)d->capsect * sizeof(GmSect));
                }
                sect = &d->sect[d->nsect++];
                memset(sect, 0, sizeof *sect);
                sect->line = lineno;
                sect->name = xdup(val, nv);
                ent = NULL;
                continue;
            }
            attrs_add(ent ? &ent->attr : sect ? &sect->attr : &d->attr, s + 1, nn - 1, val, nv, lineno);
            continue;
        }
        if (*s == '[')
        {
            const char* close = memchr(s, ']', len);
            char* label;
            const char* lp;
            size_t ln;
            if (!sect)
            {
                ok = gm_err(d, lineno, "an entry before the first @array");
                continue;
            }
            if (!close || (size_t)(close - s) + 1 != len)
            {
                ok = gm_err(d, lineno, "an entry line is \"[number, ...]\" and nothing else");
                continue;
            }
            lp = s + 1;
            ln = (size_t)(close - lp);
            while (ln && *lp == ' ')
            {
                lp++;
                ln--;
            }
            while (ln && lp[ln - 1] == ' ')
            {
                ln--;
            }
            label = xdup(lp, ln);
            if (sect->nent == sect->capent)
            {
                sect->capent = sect->capent ? sect->capent * 2 : 16;
                sect->ent = (GmEntry*)xrealloc(sect->ent, (size_t)sect->capent * sizeof(GmEntry));
            }
            ent = &sect->ent[sect->nent++];
            memset(ent, 0, sizeof *ent);
            ent->line = lineno;
            ent->label = label;
            if (!parse_numbers(label, ent->idx, ent->delta, 16, &ent->nidx))
            {
                ent->nidx = 0;
            }
            continue;
        }
        if (*s == '"')
        {
            size_t k;
            if (!ent)
            {
                ok = gm_err(d, lineno, "a quoted text line outside an entry");
                continue;
            }
            if (len < 2 || s[len - 1] != '"')
            {
                ok = gm_err(d, lineno, "a quoted text line must end with a double quote");
                continue;
            }
            for (k = 1; k + 1 < len; k++)
            {
                if (s[k] == '"')
                {
                    break;
                }
            }
            if (k + 1 < len)
            {
                ok = gm_err(d, lineno, "a double quote cannot be part of a message text");
                continue;
            }
            ent->lines = (char**)xrealloc(ent->lines, (size_t)(ent->nlines + 1) * sizeof(char*));
            ent->lineno = (int*)xrealloc(ent->lineno, (size_t)(ent->nlines + 1) * sizeof(int));
            ent->lines[ent->nlines] = xdup(s + 1, len - 2);
            ent->lineno[ent->nlines] = lineno;
            ent->nlines++;
            continue;
        }
        ok = gm_err(d, lineno, "unrecognised line (a directive starts with '@', an entry with '[', a text line with '\"')");
    }
    if (ok)
    {
        int i;
        int j;
        int k;
        for (i = 0; i < d->nsect; i++)
        {
            for (j = 0; j < d->sect[i].nent; j++)
            {
                GmEntry* e = &d->sect[i].ent[j];
                size_t total = 0;
                if (!e->nlines)
                {
                    continue;
                }
                for (k = 0; k < e->nlines; k++)
                {
                    total += strlen(e->lines[k]);
                }
                e->text = (char*)xalloc(total + 1);
                e->text[0] = 0;
                for (k = 0; k < e->nlines; k++)
                {
                    strcat(e->text, e->lines[k]);
                }
            }
        }
    }
    return ok;
}

/* ---- files ---- */

static int read_file(const char* path, unsigned char** data, size_t* n)
{
    FILE* f = fopen(path, "rb");
    long sz;
    if (!f)
    {
        return 0;
    }
    fseek(f, 0, SEEK_END);
    sz = ftell(f);
    fseek(f, 0, SEEK_SET);
    if (sz < 0)
    {
        fclose(f);
        return 0;
    }
    *data = (unsigned char*)xalloc((size_t)sz + 1);
    *n = fread(*data, 1, (size_t)sz, f);
    fclose(f);
    return 1;
}

/* creates every level of the folder part of path that does not exist yet */
static void make_dirs(const char* path)
{
    char part[512];
    size_t n = strlen(path);
    size_t i;
    if (n >= sizeof part)
    {
        return;
    }
    memcpy(part, path, n + 1);
    for (i = 1; i < n; i++)
    {
        if ((part[i] == '\\' || part[i] == '/') && part[i - 1] != ':')
        {
            part[i] = 0;
            _mkdir(part);
            part[i] = '\\';
        }
    }
}

/* writes the file unless it already holds exactly these bytes; 1 written, 0 unchanged, -1 failed */
static int write_if_changed(const char* path, const GmOut* o)
{
    unsigned char* old = NULL;
    size_t on = 0;
    FILE* f;
    char tmp[PATH_MAX_GM + 8];
    if (read_file(path, &old, &on) && on == o->n && !memcmp(old, o->p, o->n))
    {
        free(old);
        return 0;
    }
    free(old);
    make_dirs(path);
    /* the new content goes to a side file first, so that a failed write never leaves a truncated header */
    snprintf(tmp, sizeof tmp, "%s.tmp", path);
    f = fopen(tmp, "wb");
    if (!f)
    {
        fprintf(stderr, "%s: cannot write\n", path);
        return -1;
    }
    if (fwrite(o->p, 1, o->n, f) != o->n || fclose(f) != 0)
    {
        remove(tmp);
        fprintf(stderr, "%s: write failed\n", path);
        return -1;
    }
    if (!MoveFileExA(tmp, path, MOVEFILE_REPLACE_EXISTING))
    {
        remove(tmp);
        fprintf(stderr, "%s: cannot replace\n", path);
        return -1;
    }
    return 1;
}

static const struct
{
    const char* stem;
    GmEmitter emit;
} g_emitters[] =
{
    {"BRANCH", gen_branch},
    {"CARD", gen_card},
    {"DOOR", gen_door},
    {"DOOR_EX", gen_door_ex},
    {"ENDING", gen_ending},
    {"MESS", gen_mess},
    {"MESS_JP", gen_mess},
    {"NAMELIST", gen_namelist},
    {"NAMELIST_JP", gen_namelist},
    {"PC", gen_pc},
    {"EX_BATTLE", gen_ex_battle},
    {"SUB", gen_sub},
    {"SUB_JP", gen_sub},
    {"TITLE", gen_title},
};

static int g_quiet;
static int g_written;
static int g_unchanged;

/* one text file: parse, emit, write; 1 on success */
static int process(const char* inroot, const char* outroot, const char* locale, const char* name)
{
    char path[PATH_MAX_GM];
    char outpath[PATH_MAX_GM];
    char stem[32];
    unsigned char* data = NULL;
    size_t n = 0;
    GmDoc d;
    GmOut out;
    size_t i;
    int ok;
    int w;
    GmEmitter emit = NULL;
    size_t nl = strlen(name);

    memset(&d, 0, sizeof d);
    memset(&out, 0, sizeof out);
    if (snprintf(path, sizeof path, "%s%s%s%s%s", inroot, *locale ? "\\" : "", locale, "\\", name) >= (int)sizeof path)
    {
        fprintf(stderr, "gen_msg: path too long: %s, %s, %s\n", inroot, locale, name);
        return 0;
    }
    d.path = xdup(path, strlen(path));
    d.locale = gm_locale(locale) ? gm_locale(locale)->name : NULL;
    if (nl < 9 || nl - 8 >= sizeof stem || _stricmp(name + nl - 4, ".TXT"))
    {
        ok = gm_err(&d, 0, "unusable file name");
        doc_free(&d);
        return ok;
    }
    memcpy(stem, name + 4, nl - 8);
    stem[nl - 8] = 0;
    for (i = 0; stem[i]; i++)
    {
        stem[i] = (char)toupper((unsigned char)stem[i]);
    }
    strcpy(d.stem, stem);
    if (!d.locale)
    {
        ok = gm_err(&d, 0, "unknown locale folder \"%s\"", locale);
        doc_free(&d);
        return ok;
    }
    for (i = 0; i < sizeof g_emitters / sizeof g_emitters[0]; i++)
    {
        if (!strcmp(g_emitters[i].stem, stem))
        {
            emit = g_emitters[i].emit;
        }
    }
    if (!emit)
    {
        ok = gm_err(&d, 0, "no message family MSG_%s", stem);
        doc_free(&d);
        return ok;
    }
    if (!read_file(path, &data, &n))
    {
        ok = gm_err(&d, 0, "cannot read");
        doc_free(&d);
        return ok;
    }
    ok = parse_doc(&d, data, n);
    free(data);
    if (ok)
    {
        ok = gm_open_header(&d, &out) && emit(&d, &out);
    }
    if (ok)
    {
        gm_close_header(&d, &out);
        if (snprintf(outpath, sizeof outpath, "%s%s%s%sMSG_%s.H", outroot, *locale ? "\\" : "", locale, "\\", stem) >= (int)sizeof outpath)
        {
            w = -1;
            fprintf(stderr, "gen_msg: path too long: %s, %s, MSG_%s.H\n", outroot, locale, stem);
        }
        else
        {
            w = write_if_changed(outpath, &out);
        }

        if (w < 0)
        {
            ok = 0;
        }
        else if (w)
        {
            g_written++;
            if (!g_quiet)
            {
                printf("gen_msg: wrote %s\n", outpath);
            }
        }
        else
        {
            g_unchanged++;
        }
    }
    gm_out_free(&out);
    doc_free(&d);
    return ok;
}

static int cmp_names(const void* a, const void* b)
{
    return strcmp(*(char* const*)a, *(char* const*)b);
}

typedef struct
{
    char** v;
    int n;
} Names;

/* the names in dir matching pattern, sorted; dirs selects folders (1) or files (0). 0 and a message when the path is too long */
static int list_dir(const char* dir, const char* pattern, int dirs, Names* out)
{
    char spec[PATH_MAX_GM];
    struct _finddata_t fd;
    intptr_t h;
    int cap = 0;
    out->v = NULL;
    out->n = 0;
    if (snprintf(spec, sizeof spec, "%s\\%s", dir, pattern) >= (int)sizeof spec)
    {
        fprintf(stderr, "gen_msg: path too long: %s\n", dir);
        return 0;
    }
    h = _findfirst(spec, &fd);
    if (h == -1)
    {
        return 1;
    }
    do
    {
        int is_dir = (fd.attrib & _A_SUBDIR) != 0;
        if (is_dir != dirs || fd.name[0] == '.')
        {
            continue;
        }
        if (out->n == cap)
        {
            cap = cap ? cap * 2 : 16;
            out->v = (char**)xrealloc(out->v, (size_t)cap * sizeof(char*));
        }
        out->v[out->n++] = xdup(fd.name, strlen(fd.name));
    } while (_findnext(h, &fd) == 0);
    _findclose(h);
    qsort(out->v, (size_t)out->n, sizeof(char*), cmp_names);
    return 1;
}

static void free_names(Names* nm)
{
    int i;
    for (i = 0; i < nm->n; i++)
    {
        free(nm->v[i]);
    }
    free(nm->v);
}

int main(int argc, char** argv)
{
    const char* inroot = "Bio2\\data\\message";
    const char* outroot = "Bio2\\def";
    Names dirs;
    Names files;
    int i;
    int j;
    int errors = 0;
    int found = 0;

    for (i = 1; i < argc; i++)
    {
        if (!strcmp(argv[i], "-q"))
        {
            g_quiet = 1;
        }
        else if (!strcmp(argv[i], "-i") && i + 1 < argc)
        {
            inroot = argv[++i];
        }
        else if (!strcmp(argv[i], "-o") && i + 1 < argc)
        {
            outroot = argv[++i];
        }
        else
        {
            fprintf(stderr, "usage: gen_msg [-q] [-i <message root>] [-o <def root>]\n");
            return 2;
        }
    }
    if (_access(inroot, 0) != 0)
    {
        fprintf(stderr, "gen_msg: message folder %s not found\n", inroot);
        return 1;
    }

    errors += !list_dir(inroot, "MSG_*.TXT", 0, &files);
    found += files.n;
    for (j = 0; j < files.n; j++)
    {
        errors += !process(inroot, outroot, "", files.v[j]);
    }
    free_names(&files);

    errors += !list_dir(inroot, "*", 1, &dirs);
    for (i = 0; i < dirs.n; i++)
    {
        char sub[PATH_MAX_GM];
        if (snprintf(sub, sizeof sub, "%s\\%s", inroot, dirs.v[i]) >= (int)sizeof sub)
        {
            fprintf(stderr, "gen_msg: path too long: %s, %s\n", inroot, dirs.v[i]);
            errors++;
            continue;
        }
        errors += !list_dir(sub, "MSG_*.TXT", 0, &files);
        found += files.n;
        for (j = 0; j < files.n; j++)
        {
            errors += !process(inroot, outroot, dirs.v[i], files.v[j]);
        }
        free_names(&files);
    }
    free_names(&dirs);
    if (!found)
    {
        fprintf(stderr, "gen_msg: no MSG_*.TXT file under %s\n", inroot);
        return 1;
    }

    if (!g_quiet)
    {
        printf("gen_msg: %d header(s) written, %d unchanged%s\n", g_written, g_unchanged, errors ? ", with errors" : "");
    }
    return errors ? 1 : 0;
}
