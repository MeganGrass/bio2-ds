/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  tools\gen_msg\emit_pool.c
 */

/*
    emitters of the headers that hold a pool of encoded strings and the table of offsets into it: DOOR, CARD,
    PC, BRANCH (small pools) and MESS, SUB, NAMELIST (big pools)

    A text file lists the strings of each array with the offset table numbers that point at them. Arrays, offset
    tables, titles, sizes, pads and glyph sheets come from the defaults of gen_msg.c; what differs per family and
    locale in the comments is g_small_policy below.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "gen_msg.h"

/* tells whether word is one of the blank separated names of list; an empty list holds for every word */
static int word_in(const char* list, const char* word)
{
    size_t n = strlen(word);
    const char* p = list;
    if (!*list)
    {
        return 1;
    }
    while ((p = strstr(p, word)) != NULL)
    {
        if ((p == list || p[-1] == ' ') && (p[n] == 0 || p[n] == ' '))
        {
            return 1;
        }
        p++;
    }
    return 0;
}

/* terminates the buffer text; the buffer may only be freed afterwards */
static char* out_take(GmOut* o)
{
    gm_out_put(o, "", 1);
    return o->p;
}

/* ---- small pool: one UCHAR array of strings, one USHORT table of offsets ---- */

typedef struct
{
    const GmEntry* e;       // the parsed entry
    int lang;               // language the text is encoded with
    int off;                // offset of the first byte in the pool
    MsgBuf bytes;           // encoded text
} SmallEntry;

typedef struct
{
    int entry;              // index into the entries
    int delta;              // bytes into that entry the slot points
    int first;              // 1 for the first number of the entry, 0 for the later numbers of the same entry
} SmallSlot;

#define SP_NO_END       0x01    // the quoted comment lines drop the final {end}
#define SP_TRIM         0x02    // the quoted comment lines lose trailing spaces
#define SP_END_HIDDEN   0x04    // the entries of GM_CARD_PAL_ENGLISH drop the {end} even when the others show it
#define SP_OFS_NO_END   0x08    // the offset table comments drop the final {end}
#define SP_OFS_KEEP     0x10    // the offset table comments keep the blanks at both ends
#define SP_OFS_DEC      0x20    // offsets as decimal numbers, else 0x%04X
#define SP_SIZE_HEX     0x40    // the declared size of the array as 0x%02X, else decimal
#define SP_DUP_NOTE     0x80    // later numbers of an entry say "(same string as entry n)"

#define PAL_LOCALES     "de-de es-es fr-fr it-it"

/* flags of the comment style of each small pool per family and locales; all flags of the matching rows are set */
static const struct
{
    const char* stem;       // family
    const char* locales;    // blank separated locales of the row; "" for every locale
    unsigned flags;         // SP_*
} g_small_policy[] =
{
    {"BRANCH", "en-gb en-us ja-jp",      SP_NO_END},
    {"BRANCH", PAL_LOCALES,              SP_OFS_NO_END},
    {"CARD",   "en-us en-gb",            SP_NO_END},
    {"CARD",   "ja-jp",                  SP_NO_END | SP_TRIM | SP_OFS_KEEP},
    {"CARD",   "it-it",                  SP_NO_END | SP_TRIM},
    {"CARD",   "de-de es-es fr-fr",      SP_TRIM | SP_END_HIDDEN},
    {"DOOR",   "",                       SP_OFS_DEC | SP_SIZE_HEX},
    {"DOOR",   "en-gb en-us",            SP_NO_END | SP_DUP_NOTE},
    {"DOOR",   "ja-jp",                  SP_NO_END | SP_OFS_KEEP},
    {"DOOR",   PAL_LOCALES,              SP_OFS_NO_END | SP_DUP_NOTE},
    {"PC",     "ja-jp",                  SP_NO_END},
    {"PC",     PAL_LOCALES,              SP_OFS_NO_END},
};

static unsigned small_policy(const GmDoc* d)
{
    unsigned f = 0;
    size_t i;
    for (i = 0; i < sizeof g_small_policy / sizeof g_small_policy[0]; i++)
    {
        if (!strcmp(g_small_policy[i].stem, d->stem) && word_in(g_small_policy[i].locales, d->locale))
        {
            f |= g_small_policy[i].flags;
        }
    }
    return f;
}

/* the two entries whose hex rows are not split by the usual rule: the first row holds 19 bytes, the second the rest */
static const struct
{
    const char* stem;               // family
    const char* locale;
    int slot;                       // first offset table number of the entry
} g_small_rows19[] =
{
    {"CARD", "en-us", 5},
    {"PC",   "ja-jp", 7},
};

static int small_rows(const GmDoc* d, const GmEntry* e, int* rowlen)
{
    size_t i;
    for (i = 0; i < sizeof g_small_rows19 / sizeof g_small_rows19[0]; i++)
    {
        if (!strcmp(g_small_rows19[i].stem, d->stem) && !strcmp(g_small_rows19[i].locale, d->locale) && e->idx[0] == g_small_rows19[i].slot)
        {
            rowlen[0] = 19;
            rowlen[1] = 2;
            return 2;
        }
    }
    return 0;
}

/* makes the text of an entry as the header comment shows it */
static char* small_display(const GmDoc* d, unsigned pol, const GmEntry* e, const char* text, int* bad)
{
    char* t;
    int hide = (pol & SP_NO_END) != 0;
    if (!hide && (pol & SP_END_HIDDEN))
    {
        hide = gm_in_list(d, 0, GM_CARD_PAL_ENGLISH, e->idx[0], bad);
    }
    t = hide ? gm_strip_end_tag(text) : _strdup(text);
    if (pol & SP_TRIM)
    {
        char* u = gm_trim_spaces(t, 0);
        free(t);
        t = u;
    }
    return t;
}

/* makes the text of the offset table comment of a slot from the displayed text */
static char* small_ofs_text(unsigned pol, const char* shown)
{
    char* t = (pol & SP_OFS_NO_END) ? gm_strip_end_tag(shown) : _strdup(shown);
    if (!(pol & SP_OFS_KEEP))
    {
        char* u = gm_trim_spaces(t, 1);
        free(t);
        t = u;
    }
    return t;
}

static void small_free(SmallEntry* se, int n, SmallSlot* slots)
{
    int i;
    for (i = 0; i < n; i++)
    {
        msg_buf_free(&se[i].bytes);
    }
    free(se);
    free(slots);
}

static int emit_small_pool(const GmDoc* d, GmOut* out)
{
    const GmSect* s;
    const GmArrayDef* a;
    const char* ofs_name;
    unsigned pol = small_policy(d);
    SmallEntry* se;
    SmallSlot* slots = NULL;
    int nslots = 0;
    int i;
    int j;
    int total = 0;
    int pad = 0;
    int size;
    int lang;
    int ok = 0;

    if (!gm_check_attrs(d, &d->attr, "note"))
    {
        return 0;
    }
    if (d->nsect != 1)
    {
        return gm_err(d, 0, "MSG_%s.TXT needs exactly one @array section, has %d", d->stem, d->nsect);
    }
    s = &d->sect[0];
    a = gm_array_def(d, s);
    if (!a || !gm_check_attrs(d, &s->attr, "note pad"))
    {
        return 0;
    }
    if (!s->nent)
    {
        return gm_err(d, s->line, "@array %s has no entries", s->name);
    }
    ofs_name = gm_ofs_name(d, s);
    lang = gm_lang(d, s, NULL);
    if (!ofs_name || lang < 0 || !gm_slot_count(d, s, &nslots))
    {
        return 0;
    }

    se = (SmallEntry*)calloc((size_t)s->nent, sizeof *se);
    slots = (SmallSlot*)malloc((size_t)nslots * sizeof *slots);
    if (!se || !slots)
    {
        small_free(se, s->nent, slots);
        return gm_err(d, 0, "out of memory");
    }
    for (i = 0; i < nslots; i++)
    {
        slots[i].entry = -1;
        slots[i].delta = 0;
        slots[i].first = 0;
    }

    /* bytes and offsets of every entry, and the entry each table number points into */
    for (i = 0; i < s->nent; i++)
    {
        const GmEntry* e = &s->ent[i];
        se[i].e = e;
        if (!gm_check_attrs(d, &e->attr, "note"))
        {
            goto done;
        }
        if (!e->nidx || e->delta[0])
        {
            gm_err(d, e->line, "entry [%s]: the label starts with the offset table number of the string itself", e->label);
            goto done;
        }
        se[i].lang = gm_lang(d, s, e);
        if (se[i].lang < 0 || !gm_encode(d, e, se[i].lang, &se[i].bytes))
        {
            goto done;
        }
        if (se[i].bytes.n < 2 || se[i].bytes.p[se[i].bytes.n - 2] != 0xFE)
        {
            gm_err(d, e->line, "entry [%s]: the text does not end with the terminator {end}", e->label);
            goto done;
        }
        se[i].off = total;
        total += se[i].bytes.n;
        if (total > 0x10000)
        {
            gm_err(d, e->line, "the pool is %d bytes, offsets are USHORT", total);
            goto done;
        }
        for (j = 0; j < e->nidx; j++)
        {
            if (e->delta[j] >= se[i].bytes.n)
            {
                gm_err(d, e->line, "entry [%s]: number %d points %d bytes into a string of %d bytes", e->label, e->idx[j], e->delta[j], se[i].bytes.n);
                goto done;
            }
            slots[e->idx[j]].entry = i;
            slots[e->idx[j]].delta = e->delta[j];
            slots[e->idx[j]].first = j == 0;
        }
    }

    if (!gm_array_size(d, s, a, total, &size, &pad))
    {
        goto done;
    }

    /* the pool */
    if (!gm_comment_block(d, s, "title", lang, s->nent, 0, out))
    {
        goto done;
    }
    if (pol & SP_SIZE_HEX)
    {
        gm_out_printf(out, "UCHAR %s[0x%02X] =\n{\n", s->name, size);
    }
    else
    {
        gm_out_printf(out, "UCHAR %s[%d] =\n{\n", s->name, size);
    }
    for (i = 0; i < s->nent; i++)
    {
        const GmEntry* e = se[i].e;
        GmList lines;
        char* shown;
        int bad = 0;
        int rowlen[2];
        int nrow;
        int last = i == s->nent - 1 && !pad;

        memset(&lines, 0, sizeof lines);
        if (!e->text)
        {
            gm_err(d, e->line, "entry [%s] has no text", e->label);
            goto done;
        }
        gm_out_str(out, "    // [");
        for (j = 0; j < e->nidx; j++)
        {
            if (!e->delta[j])
            {
                gm_out_printf(out, j ? ", %d" : "%d", e->idx[j]);
            }
        }
        gm_out_printf(out, "] +0x%04X", se[i].off);
        if (gm_flag_japanese(se[i].lang, (const unsigned char*)se[i].bytes.p, se[i].bytes.n))
        {
            gm_out_str(out, " (Japanese)");
        }
        gm_out_str(out, "\n");

        shown = small_display(d, pol, e, e->text, &bad);
        if (bad)
        {
            free(shown);
            goto done;
        }
        gm_split_text(shown, &lines);
        gm_quoted_lines(out, "    ", &lines);
        gm_list_free(&lines);
        free(shown);
        gm_put_notes(out, &e->attr, "    //   ");

        for (j = 0; j < e->nidx; j++)
        {
            const char* rest;
            char* sub;
            if (!e->delta[j])
            {
                continue;
            }
            if (!gm_text_skip(d, e->line, e->text, se[i].lang, e->delta[j], &rest))
            {
                goto done;
            }
            sub = small_display(d, pol, e, rest, &bad);
            if (bad)
            {
                free(sub);
                goto done;
            }
            gm_out_printf(out, "    // [%d] +0x%04X points into this string: \"%s\"\n", e->idx[j], se[i].off + e->delta[j], sub);
            free(sub);
        }

        nrow = small_rows(d, e, rowlen);
        if (gm_hex_rows(d, e->line, out, (const unsigned char*)se[i].bytes.p, se[i].bytes.n, 4, 20, 0, rowlen, nrow, !last) < 0)
        {
            goto done;
        }
        if (i < s->nent - 1 || pad)
        {
            gm_out_str(out, "\n");
        }
    }
    if (pad)
    {
        gm_out_printf(out, "    // +0x%04X unused\n    ", total);
        for (j = 0; j < pad; j++)
        {
            gm_out_str(out, j ? ", 0x00" : "0x00");
        }
        gm_out_str(out, "\n");
    }
    gm_out_str(out, "};\n\n");

    /* the offset table */
    if (!gm_comment_block(d, s, "ofs-title", lang, nslots, 0, out))
    {
        goto done;
    }
    gm_out_printf(out, "USHORT %s[%d] =\n{\n", ofs_name, nslots);
    for (i = 0; i < nslots; i++)
    {
        const SmallEntry* x = &se[slots[i].entry];
        char value[16];
        GmOut comment;
        char* shown;
        char* t;
        int bad = 0;
        int ofs = x->off + slots[i].delta;
        const char* rest = x->e->text;

        if (slots[i].delta && !gm_text_skip(d, x->e->line, x->e->text, x->lang, slots[i].delta, &rest))
        {
            goto done;
        }
        shown = small_display(d, pol, x->e, rest, &bad);
        if (bad)
        {
            free(shown);
            goto done;
        }
        t = small_ofs_text(pol, shown);
        free(shown);
        if (pol & SP_OFS_DEC)
        {
            snprintf(value, sizeof value, "%d", ofs);
        }
        else
        {
            snprintf(value, sizeof value, "0x%04X", ofs);
        }
        memset(&comment, 0, sizeof comment);
        gm_out_printf(&comment, "%d: \"%s\"", i, t);
        free(t);
        if (slots[i].delta)
        {
            gm_out_printf(&comment, " (mid-string, %d bytes into entry %d)", slots[i].delta, x->e->idx[0]);
        }
        else if (!slots[i].first && (pol & SP_DUP_NOTE))
        {
            gm_out_printf(&comment, " (same string as entry %d)", x->e->idx[0]);
        }
        gm_ofs_row(out, value, i < nslots - 1, 0, out_take(&comment));
        gm_out_free(&comment);
    }
    gm_out_str(out, "};\n\n");
    ok = 1;

done:
    small_free(se, s->nent, slots);
    return ok;
}

/* ---- MSG_DOOR.TXT ---- */

int gen_door(const GmDoc* doc, GmOut* out)
{
    return emit_small_pool(doc, out);
}

/* ---- MSG_CARD.TXT ---- */

int gen_card(const GmDoc* doc, GmOut* out)
{
    return emit_small_pool(doc, out);
}

/* ---- MSG_PC.TXT: the caption lines of Computer200 ---- */

int gen_pc(const GmDoc* doc, GmOut* out)
{
    return emit_small_pool(doc, out);
}

/* ---- MSG_BRANCH.TXT: the branch prompt option strings ---- */

int gen_branch(const GmDoc* doc, GmOut* out)
{
    return emit_small_pool(doc, out);
}

/* ---- big pools: MESS, SUB, NAMELIST ---- */

/*
    One header holds one or more arrays (the @array sections), each a UCHAR pool of strings followed by the USHORT
    table of their offsets. Every string has comment lines above its bytes: the header line "[n] +0xOFFSET (Japanese)",
    the quoted lines of its text and its notes. Every table row says what its string is in about 60 characters.
 */

typedef struct
{
    int terminator_f7;      // names: the text ends with {F7}, which the quoted lines leave out
    unsigned row_flags;     // the line ends of the hex rows
} BigFamily;

static const BigFamily g_big_mess = { 0, GM_ROW_LINES };
static const BigFamily g_big_sub = { 0, GM_ROW_LINES };
static const BigFamily g_big_namelist = { 1, GM_ROW_LINES | GM_ROW_F7 };

typedef struct
{
    const GmEntry* e;       // the parsed entry
    int lang;               // language the text is encoded with
    int off;                // offset of the first byte
    int off2;               // the same in the DISC2 build
    int hdr;                // the offset the header line shows
    int has2;               // the entry has a DISC2 text
    MsgBuf bytes;           // encoded text
    MsgBuf bytes2;          // encoded DISC2 text
    char* text2;            // DISC2 text, NULL when none
} BigEntry;

static void big_free(BigEntry* be, int n, int* slot_entry)
{
    int i;
    for (i = 0; i < n; i++)
    {
        msg_buf_free(&be[i].bytes);
        msg_buf_free(&be[i].bytes2);
        free(be[i].text2);
    }
    free(be);
    free(slot_entry);
}

/* joins the text between the quotes of the @disc2 lines of an entry; NULL and an error when malformed */
static char* big_disc2_text(const GmDoc* d, const GmEntry* e)
{
    GmOut o;
    int i;
    int n = gm_attr_count(&e->attr, "disc2");
    memset(&o, 0, sizeof o);
    for (i = 0; i < n; i++)
    {
        const GmAttr* a = gm_attr_nth(&e->attr, "disc2", i);
        size_t len = strlen(a->value);
        if (len < 2 || a->value[0] != '"' || a->value[len - 1] != '"')
        {
            gm_err(d, a->line, "@disc2 needs the text line in quotes");
            gm_out_free(&o);
            return NULL;
        }
        gm_out_put(&o, a->value + 1, len - 2);
    }
    return out_take(&o);
}

/* tells whether the bytes hold a terminator code: {end} (FE nn), or F7 for names */
static int big_has_terminator(const BigFamily* f, const unsigned char* b, int n)
{
    int i = 0;
    while (i < n)
    {
        int len = msg_code_len(b + i, n - i);
        if (f->terminator_f7 ? b[i] == 0xF7 : (b[i] == 0xFE && len == 2))
        {
            return 1;
        }
        i += len;
    }
    return 0;
}

static void big_quoted(GmOut* out, const char* shown)
{
    GmList lines;
    memset(&lines, 0, sizeof lines);
    gm_split_text(shown, &lines);
    gm_quoted_lines(out, "    ", &lines);
    gm_list_free(&lines);
}

/* makes the text of an entry as its quoted lines show it */
static char* big_shown(const BigFamily* f, const char* text)
{
    size_t n = strlen(text);
    GmOut o;
    memset(&o, 0, sizeof o);
    if (f->terminator_f7 && n >= 4 && !strcmp(text + n - 4, "{F7}"))
    {
        n -= 4;
    }
    gm_out_put(&o, text, n);
    return out_take(&o);
}

/* writes the rows from..to-1 of the offset table of nslots rows; disc2 selects the offsets of the DISC2 build */
static void big_ofs_rows(const BigFamily* fam, const BigEntry* be, const int* slot_entry, int from, int to, int nslots, int disc2, int pal,
                         GmOut* out)
{
    int i;
    for (i = from; i < to; i++)
    {
        const BigEntry* x = &be[slot_entry[i]];
        GmOut c;
        char value[16];
        char* shown;
        char* t;

        memset(&c, 0, sizeof c);
        shown = big_shown(fam, x->e->text);
        t = gm_summary(shown, pal);
        free(shown);
        gm_out_printf(&c, "%d: \"%s\"", i, t);
        free(t);
        if (x->has2)
        {
            gm_out_str(&c, " (the text differs on disc 2)");
        }
        snprintf(value, sizeof value, "0x%04X", disc2 ? x->off2 : x->off);
        gm_ofs_row(out, value, i < nslots - 1, 0, out_take(&c));
        gm_out_free(&c);
    }
}

/* writes the zero bytes of a pad as the line of hex that follows "// +0xOFFSET unused" */
static void big_pad_bytes(GmOut* out, int n)
{
    int j;
    for (j = 0; j < n; j++)
    {
        gm_out_str(out, j ? ", 0x00" : "0x00");
    }
}

static int big_section(const GmDoc* d, const GmSect* s, const BigFamily* fam, GmOut* out)
{
    const GmArrayDef* a;
    BigEntry* be;
    int* slot_entry = NULL;
    int nslots = 0;
    int i;
    int j;
    int total = 0;
    int total2 = 0;
    int unused = 0;
    int pad2 = 0;
    int size;
    int size2;
    int any2 = 0;
    int ok = 0;
    int flags = (int)fam->row_flags;
    int lang;
    int pal;
    int running = 0;
    int first_diff = -1;
    const char* ofs_name;

    a = gm_array_def(d, s);
    if (!a || !gm_check_attrs(d, &s->attr, "note pad"))
    {
        return 0;
    }
    if (!s->nent)
    {
        return gm_err(d, s->line, "@array %s has no entries", s->name);
    }
    ofs_name = gm_ofs_name(d, s);
    lang = gm_lang(d, s, NULL);
    if (!ofs_name || lang < 0 || !gm_slot_count(d, s, &nslots))
    {
        return 0;
    }
    pal = lang == MSG_LANG_ITALIAN;
    flags |= pal ? 0 : GM_ROW_TOKEN;

    be = (BigEntry*)calloc((size_t)s->nent, sizeof *be);
    slot_entry = (int*)malloc((size_t)nslots * sizeof *slot_entry);
    if (!be || !slot_entry)
    {
        free(be);
        free(slot_entry);
        return gm_err(d, 0, "out of memory");
    }

    /* bytes, offsets and table numbers of every entry */
    for (i = 0; i < s->nent; i++)
    {
        const GmEntry* e = &s->ent[i];
        be[i].e = e;
        if (!gm_check_attrs(d, &e->attr, "note disc2 trailing-bytes usa-size"))
        {
            goto done;
        }
        if (!e->text)
        {
            gm_err(d, e->line, "entry [%s] has no text", e->label);
            goto done;
        }
        be[i].lang = gm_lang(d, s, e);
        if (be[i].lang < 0 || !gm_encode(d, e, be[i].lang, &be[i].bytes))
        {
            goto done;
        }
        if (!big_has_terminator(fam, (const unsigned char*)be[i].bytes.p, be[i].bytes.n))
        {
            gm_err(d, e->line, "entry [%s]: the text has no terminator (%s)", e->label, fam->terminator_f7 ? "{F7}" : "{end}");
            goto done;
        }
        if (fam->terminator_f7 && (strlen(e->text) < 4 || strcmp(e->text + strlen(e->text) - 4, "{F7}")))
        {
            gm_err(d, e->line, "entry [%s]: an item name text must end with {F7}; bytes after it are @trailing-bytes", e->label);
            goto done;
        }
        be[i].off = total;
        total += be[i].bytes.n;
        if (total > 0x10000)
        {
            gm_err(d, e->line, "the pool is %d bytes, offsets are USHORT", total);
            goto done;
        }
        if (gm_attr_count(&e->attr, "disc2"))
        {
            if (gm_attr_count(&e->attr, "trailing-bytes") || gm_attr_count(&e->attr, "note"))
            {
                gm_err(d, e->line, "entry [%s]: @disc2 cannot be combined with @trailing-bytes or @note", e->label);
                goto done;
            }
            be[i].text2 = big_disc2_text(d, e);
            if (!be[i].text2 || !gm_encode_text(d, gm_attr_line(&e->attr, "disc2"), be[i].text2, be[i].lang, &be[i].bytes2))
            {
                goto done;
            }
            be[i].has2 = 1;
            any2 = 1;
        }
        be[i].off2 = total2;
        total2 += be[i].has2 ? be[i].bytes2.n : be[i].bytes.n;
        for (j = 0; j < e->nidx; j++)
        {
            if (e->delta[j])
            {
                gm_err(d, e->line, "entry [%s]: a table number cannot point into a string in %s", e->label, s->name);
                goto done;
            }
            slot_entry[e->idx[j]] = i;
        }
    }

    /* the offsets of the header lines: those of the USA build, where an entry has @usa-size */
    for (i = 0; i < s->nent; i++)
    {
        const GmAttr* u = gm_attr_nth(&s->ent[i].attr, "usa-size", 0);
        int usa = 0;
        be[i].hdr = be[i].off + (u ? 0 : running);
        if (u)
        {
            if (!gm_parse_int(u->value, &usa))
            {
                gm_err(d, u->line, "@usa-size must be a number of bytes, not \"%s\"", u->value);
                goto done;
            }
            running += usa - be[i].bytes.n;
        }
    }

    if (!gm_array_size(d, s, a, total, &size, &unused))
    {
        goto done;
    }
    size2 = size;
    if (any2)
    {
        int declared2 = 0;
        if (unused)
        {
            gm_err(d, s->line, "@array %s has a @disc2 text and a pad: the pad of the disc 2 array would not be known", s->name);
            goto done;
        }
        if (!gm_array_size(d, s, a, total2, &declared2, &pad2))
        {
            goto done;
        }
        size2 = declared2;
    }

    /* the pool */
    if (!gm_comment_block(d, s, "title", lang, s->nent, 0, out))
    {
        goto done;
    }
    if (any2)
    {
        gm_out_printf(out, "#ifdef DISC2\nUCHAR %s[%d] =\n#else\nUCHAR %s[%d] =\n#endif\n{\n", s->name, size2, s->name, size);
    }
    else
    {
        gm_out_printf(out, "UCHAR %s[%d] =\n{\n", s->name, size);
    }
    for (i = 0; i < s->nent; i++)
    {
        const GmEntry* e = be[i].e;
        char* shown;
        int last = i == s->nent - 1 && !unused && !pad2;

        if (e->nidx)
        {
            gm_out_str(out, "    // [");
            for (j = 0; j < e->nidx; j++)
            {
                gm_out_printf(out, j ? ", %d" : "%d", e->idx[j]);
            }
            gm_out_str(out, "]");
        }
        else
        {
            gm_out_printf(out, "    // [not in %s]", ofs_name);
        }
        gm_out_printf(out, " +0x%04X", be[i].hdr);
        if (gm_flag_japanese(be[i].lang, (const unsigned char*)be[i].bytes.p, be[i].bytes.n))
        {
            gm_out_str(out, " (Japanese)");
        }
        gm_out_str(out, "\n");

        if (be[i].has2)
        {
            gm_out_str(out, "#ifdef DISC2\n");
            shown = big_shown(fam, be[i].text2);
            big_quoted(out, shown);
            free(shown);
            if (gm_hex_rows(d, e->line, out, (const unsigned char*)be[i].bytes2.p, be[i].bytes2.n, 4, 20, (unsigned)flags, NULL, 0, !last) < 0)
            {
                goto done;
            }
            gm_out_str(out, "#else\n");
        }
        shown = big_shown(fam, e->text);
        big_quoted(out, shown);
        free(shown);
        gm_put_notes(out, &e->attr, "    //   ");
        if (gm_hex_rows(d, e->line, out, (const unsigned char*)be[i].bytes.p, be[i].bytes.n, 4, 20, (unsigned)flags, NULL, 0, !last) < 0)
        {
            goto done;
        }
        if (be[i].has2)
        {
            gm_out_str(out, "#endif\n");
        }
        if (i < s->nent - 1 || unused)
        {
            gm_out_str(out, "\n");
        }
    }
    if (unused)
    {
        gm_out_printf(out, "    // +0x%04X unused\n    ", total);
        big_pad_bytes(out, unused);
        gm_out_str(out, "\n");
    }
    if (pad2)
    {
        gm_out_str(out, "#ifdef DISC2\n    ");
        big_pad_bytes(out, pad2);
        gm_out_str(out, "      // padding\n#endif\n");
    }
    gm_out_str(out, "};\n\n");

    /* the offset table */
    if (!gm_comment_block(d, s, "ofs-title", lang, nslots, 0, out))
    {
        goto done;
    }
    gm_out_printf(out, "USHORT %s[%d] =\n{\n", ofs_name, nslots);
    for (i = 0; i < nslots; i++)
    {
        if (be[slot_entry[i]].off != be[slot_entry[i]].off2)
        {
            first_diff = i;
            break;
        }
    }
    if (first_diff < 0)
    {
        big_ofs_rows(fam, be, slot_entry, 0, nslots, nslots, 0, pal, out);
    }
    else
    {
        big_ofs_rows(fam, be, slot_entry, 0, first_diff, nslots, 0, pal, out);
        gm_out_str(out, "#ifdef DISC2\n");
        big_ofs_rows(fam, be, slot_entry, first_diff, nslots, nslots, 1, pal, out);
        gm_out_str(out, "#else\n");
        big_ofs_rows(fam, be, slot_entry, first_diff, nslots, nslots, 0, pal, out);
        gm_out_str(out, "#endif\n");
    }
    gm_out_str(out, "};\n\n");

    ok = 1;

done:
    big_free(be, s->nent, slot_entry);
    return ok;
}

static int big_pool(const GmDoc* d, const BigFamily* fam, GmOut* out)
{
    int i;
    if (!gm_check_attrs(d, &d->attr, "note"))
    {
        return 0;
    }
    if (!d->nsect)
    {
        return gm_err(d, 0, "MSG_%s.TXT needs at least one @array section", d->stem);
    }
    for (i = 0; i < d->nsect; i++)
    {
        if (!big_section(d, &d->sect[i], fam, out))
        {
            return 0;
        }
    }
    return 1;
}

/* ---- MSG_MESS.TXT ---- */

int gen_mess(const GmDoc* doc, GmOut* out)
{
    return big_pool(doc, &g_big_mess, out);
}

/* ---- MSG_SUB.TXT ---- */

int gen_sub(const GmDoc* doc, GmOut* out)
{
    return big_pool(doc, &g_big_sub, out);
}

/* ---- MSG_NAMELIST.TXT ---- */

int gen_namelist(const GmDoc* doc, GmOut* out)
{
    return big_pool(doc, &g_big_namelist, out);
}
