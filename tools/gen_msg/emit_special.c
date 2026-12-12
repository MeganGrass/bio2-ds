/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  tools\gen_msg\emit_special.c
 */

/*
    emitters of the headers whose arrays are not a plain pool and offset table: TITLE (opening messages),
    ENDING (credit lines), EX_BATTLE (briefing text, pointer table and typing delays) and DOOR_EX (the four
    result screen messages in a struct initialiser)

    Every family is one @array section whose entries are the messages. The bytes come from msg_encode; offsets,
    sizes, counts, titles, row wrapping and the quoted comment lines are derived (gen_msg.c holds the comment
    texts and the facts of each array). The text file carries the messages and, for EX_BATTLE, the typing delay
    of every character. DOOR_EX member sizes and descriptions, and the names of the EX_BATTLE tables, are here.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "gen_msg.h"

#define SP_ROW_WIDTH 20             // bytes per hex row

#define SP_EX_BATTLE_PAGE 10        // lines per page of the EX_BATTLE screen, blank lines included

/* ---- shared ---- */

typedef struct
{
    const GmEntry* e;       // the parsed entry
    int lang;               // language the text is encoded with
    MsgBuf b;               // the encoded text; empty for a [blank] entry of EX_BATTLE
    int off;                // offset of the first byte in the array
    char* shown;            // the text without its final {end}, as the comments show it
} SpEntry;

#define SP_NUMBERED 1       // sp_load: the label of entry i must be [i]
#define SP_END_ONLY 2       // sp_load: the terminator must be {end} (bytes FE 00), not {end_n}
#define SP_BLANK    4       // sp_load: an entry [blank] has no text (EX_BATTLE)

static void sp_free(SpEntry* v, int n)
{
    int i;
    if (!v)
    {
        return;
    }
    for (i = 0; i < n; i++)
    {
        msg_buf_free(&v[i].b);
        free(v[i].shown);
    }
    free(v);
}

/* tells whether the last code of b is 0xFE with its argument (0x00 as well when need_zero) */
static int sp_terminated(const unsigned char* b, int n, int need_zero)
{
    int i = 0;
    int last = -1;
    while (i < n)
    {
        last = i;
        i += msg_code_len(b + i, n - i);
    }
    return last >= 0 && b[last] == 0xFE && n - last == 2 && (!need_zero || b[last + 1] == 0);
}

/*
    reads and encodes the entries of a section

    d         the text file
    s         the section
    a         its array; gives the language
    known     directives an entry may have
    mode      SP_* flags
    returns   the entries (the caller frees them with sp_free), NULL on error
 */
static SpEntry* sp_load(const GmDoc* d, const GmSect* s, const GmArrayDef* a, const char* known, int mode)
{
    SpEntry* v = (SpEntry*)calloc((size_t)s->nent, sizeof *v);
    int i;
    int off = 0;
    if (!v)
    {
        gm_err(d, s->line, "out of memory");
        return NULL;
    }
    if ((mode & SP_NUMBERED) && !gm_check_numbered(d, s))
    {
        sp_free(v, s->nent);
        return NULL;
    }
    for (i = 0; i < s->nent; i++)
    {
        SpEntry* x = &v[i];
        const GmEntry* e = &s->ent[i];
        x->e = e;
        x->shown = _strdup("");
        if (!gm_check_attrs(d, &e->attr, known))
        {
            goto fail;
        }
        if ((mode & SP_BLANK) && !strcmp(e->label, "blank"))
        {
            if (e->text || e->attr.n)
            {
                gm_err(d, e->line, "entry [blank] is an empty line of the screen: it has no text");
                goto fail;
            }
            continue;
        }
        if (!e->text)
        {
            gm_err(d, e->line, "entry [%s] has no text", e->label);
            goto fail;
        }
        x->lang = gm_default_lang(d, a, e);
        if (!gm_encode(d, e, x->lang, &x->b))
        {
            goto fail;
        }
        if (!sp_terminated(x->b.p, x->b.n, (mode & SP_END_ONLY) != 0))
        {
            gm_err(d, e->line, "entry [%s] does not end with %s", e->label, (mode & SP_END_ONLY) ? "{end}" : "{end} or {end_n}");
            goto fail;
        }
        x->off = off;
        off += x->b.n;
        free(x->shown);
        x->shown = (mode & SP_END_ONLY) ? gm_strip_end_tag(e->text) : _strdup(e->text);
    }
    return v;
fail:
    sp_free(v, s->nent);
    return NULL;
}

/*
    checks the directives of the file and of its one @array section

    d         the text file
    s         receives the section
    a         receives its array
    returns   1 on success
 */
static int sp_section(const GmDoc* d, const GmSect** s, const GmArrayDef** a)
{
    if (!gm_check_attrs(d, &d->attr, "note"))
    {
        return 0;
    }
    if (d->nsect != 1)
    {
        return gm_err(d, 0, "MSG_%s.TXT needs exactly one @array section, has %d", d->stem, d->nsect);
    }
    *s = &d->sect[0];
    if (!gm_check_attrs(d, &(*s)->attr, "note"))
    {
        return 0;
    }
    *a = gm_array_def(d, *s);
    if (!*a)
    {
        return 0;
    }
    if (!(*s)->nent)
    {
        return gm_err(d, (*s)->line, "@array %s has no entries", (*s)->name);
    }
    return 1;
}

/* writes the text as the quoted comment lines of the header show it */
static void sp_quoted(GmOut* o, const char* indent, const char* shown)
{
    GmList l;
    memset(&l, 0, sizeof l);
    gm_split_text(shown, &l);
    gm_quoted_lines(o, indent, &l);
    gm_list_free(&l);
}

/*
    writes the offset table "USHORT <name>[n] =" with one row per entry: offset and the comment "i: \"text\""

    name      table name
    s         the section
    v         the entries
    dec       1 for decimal offsets
    strip     1 to trim leading blanks of the comment text
    sym       prefix of symbolic values "<sym>i" instead of offsets, NULL for offsets
    o         output
    returns   1
 */
static int sp_ofs_table(const char* name, const GmSect* s, SpEntry* v, int dec, int strip, const char* sym, GmOut* o)
{
    int i;
    gm_out_printf(o, "USHORT %s[%d] =\n{\n", name, s->nent);
    for (i = 0; i < s->nent; i++)
    {
        char val[32];
        char* t = strip ? gm_trim_spaces(v[i].shown, 1) : _strdup(v[i].shown);
        GmOut cm;
        memset(&cm, 0, sizeof cm);
        gm_out_printf(&cm, "%d: \"%s\"", i, t);
        free(t);
        if (sym)
        {
            snprintf(val, sizeof val, "%s%d", sym, i);
        }
        else if (dec)
        {
            snprintf(val, sizeof val, "%3d", v[i].off);
        }
        else
        {
            snprintf(val, sizeof val, "0x%04X", v[i].off);
        }
        /* decimal rows: three blanks after the value or its comma */
        gm_ofs_row(o, val, i < s->nent - 1, sym ? 24 : dec ? (i < s->nent - 1 ? 11 : 10) : 0, cm.p);
        gm_out_free(&cm);
    }
    gm_out_str(o, "};\n\n");
    return 1;
}

/* checks that an array of total bytes fits an offset table of USHORT */
static int sp_fits(const GmDoc* d, const GmSect* s, int total)
{
    if (total > 0xFFFF)
    {
        return gm_err(d, s->line, "@array %s is %d bytes, offsets are USHORT", s->name, total);
    }
    return 1;
}

/* writes the bytes as one row "    0xHH, 0xHH" without a newline */
static void sp_row(GmOut* o, const unsigned char* b, int n)
{
    int k;
    gm_out_str(o, "   ");
    for (k = 0; k < n; k++)
    {
        gm_out_printf(o, k ? ", 0x%02X" : " 0x%02X", b[k]);
    }
}

/* ---- MSG_TITLE.TXT ---- */

int gen_title(const GmDoc* d, GmOut* o)
{
    const GmSect* s;
    const GmArrayDef* a;
    SpEntry* v;
    int total = 0;
    int i;
    if (!sp_section(d, &s, &a))
    {
        return 0;
    }
    v = sp_load(d, s, a, "", SP_NUMBERED);
    if (!v)
    {
        return 0;
    }
    for (i = 0; i < s->nent; i++)
    {
        total += v[i].b.n;
    }
    if (!sp_fits(d, s, total) || !gm_comment_block(d, s, "title", v[0].lang, s->nent, 0, o))
    {
        sp_free(v, s->nent);
        return 0;
    }
    gm_out_printf(o, "UCHAR %s[%d] =\n{\n", s->name, total);
    for (i = 0; i < s->nent; i++)
    {
        gm_out_printf(o, "    // [%d] +0x%04X\n", i, v[i].off);
        sp_quoted(o, "    ", v[i].shown);
        if (gm_hex_rows(d, s->ent[i].line, o, v[i].b.p, v[i].b.n, 4, SP_ROW_WIDTH, GM_ROW_TOKEN | GM_ROW_LINES, NULL, 0, i < s->nent - 1) < 0)
        {
            sp_free(v, s->nent);
            return 0;
        }
        if (i < s->nent - 1)
        {
            gm_out_str(o, "\n");
        }
    }
    gm_out_str(o, "};\n\n");
    if (!gm_comment_block(d, s, "ptr-title", v[0].lang, s->nent, 0, o))
    {
        sp_free(v, s->nent);
        return 0;
    }
    gm_out_printf(o, "USHORT %s[%d] =\n{\n", a->ofs, s->nent);
    for (i = 0; i < s->nent; i++)
    {
        char val[16];
        char* summary = gm_summary(s->ent[i].text, 0);
        GmOut cm;
        snprintf(val, sizeof val, "0x%04X", v[i].off);
        memset(&cm, 0, sizeof cm);
        gm_out_printf(&cm, "%d: \"%s\"", i, summary);
        gm_ofs_row(o, val, i < s->nent - 1, 0, cm.p);
        gm_out_free(&cm);
        free(summary);
    }
    gm_out_str(o, "};\n\n");
    sp_free(v, s->nent);
    return 1;
}

/* ---- MSG_ENDING.TXT ---- */

#define ENDING_OFS_PREFIX   "ENDING_MSG_OFS_"     // names of the line offsets, in the enum and in Ending_msg_ofs_tbl

int gen_ending(const GmDoc* d, GmOut* o)
{
    const GmSect* s;
    const GmArrayDef* a;
    SpEntry* v;
    int total = 0;
    int declared;
    int unused;
    int i;
    if (!sp_section(d, &s, &a))
    {
        return 0;
    }
    v = sp_load(d, s, a, "", SP_NUMBERED | SP_END_ONLY);
    if (!v)
    {
        return 0;
    }
    for (i = 0; i < s->nent; i++)
    {
        total += v[i].b.n;
    }
    if (!gm_array_size(d, s, a, total, &declared, &unused))
    {
        sp_free(v, s->nent);
        return 0;
    }
    if (!sp_fits(d, s, declared) || !gm_comment_block(d, s, "title", v[0].lang, s->nent, 0, o))
    {
        sp_free(v, s->nent);
        return 0;
    }
    gm_out_printf(o, "UCHAR %s[%d] =\n{\n", s->name, declared);
    for (i = 0; i < s->nent; i++)
    {
        int more = i < s->nent - 1 || unused;
        gm_out_printf(o, "    // [%d] +0x%04X\n", i, v[i].off);
        sp_quoted(o, "    ", v[i].shown);
        if (gm_hex_rows(d, s->ent[i].line, o, v[i].b.p, v[i].b.n, 4, SP_ROW_WIDTH, GM_ROW_TOKEN, NULL, 0, more) < 0)
        {
            sp_free(v, s->nent);
            return 0;
        }
        if (more)
        {
            gm_out_str(o, "\n");
        }
    }
    if (unused)
    {
        unsigned char zero[64];
        memset(zero, 0, sizeof zero);
        gm_out_printf(o, "    // +0x%04X unused\n", total);
        gm_hex_rows(d, s->line, o, zero, unused, 4, SP_ROW_WIDTH, 0, NULL, 0, 0);
    }
    gm_out_str(o, "};\n\n");
    gm_out_str(o, "// Offset of each line in Ending_msg_text, for Ending_msg_row_tbl.\nenum\n{\n");
    for (i = 0; i < s->nent; i++)
    {
        char* t = gm_trim_spaces(v[i].shown, 1);
        gm_out_printf(o, "    " ENDING_OFS_PREFIX "%d = 0x%04X%s    // \"%s\"\n", i, v[i].off, i < s->nent - 1 ? "," : " ", t);
        free(t);
    }
    gm_out_str(o, "};\n\n");
    if (!gm_comment_block(d, s, "ofs-title", v[0].lang, s->nent, 0, o) || !sp_ofs_table(a->ofs, s, v, 0, 1, ENDING_OFS_PREFIX, o))
    {
        sp_free(v, s->nent);
        return 0;
    }
    sp_free(v, s->nent);
    return 1;
}

/* ---- MSG_EX_BATTLE.TXT ---- */

#define EX_BATTLE_PTR_TBL    "Stage6_msg_ptr_tbl"        // the lines in screen order
#define EX_BATTLE_BLANK      "Stage6_msg_blank"          // the line with no characters
#define EX_BATTLE_DELAY_TBL  "Stage6_msg_delay_tbl"      // typing delay of every character

/* replaces the curly double quotes U+201C and U+201D by '"' (row comments of the text array) */
static char* sp_ascii_quotes(const char* s)
{
    char* r = (char*)gm_alloc(strlen(s) + 1);
    char* w = r;
    while (*s)
    {
        if (!strncmp(s, "\xE2\x80\x9C", 3) || !strncmp(s, "\xE2\x80\x9D", 3))
        {
            *w++ = '"';
            s += 3;
        }
        else
        {
            *w++ = *s++;
        }
    }
    *w = 0;
    return r;
}

/*
    reads the @delay digits of an entry, one hex digit per character ("5A53")

    d         the text file
    e         the entry
    out       receives the digits as bytes
    n         digits wanted
    returns   1 on success; 0 and an error when the count differs
 */
static int sp_delay_digits(const GmDoc* d, const GmEntry* e, unsigned char* out, int n)
{
    const GmAttr* t = gm_attr_nth(&e->attr, "delay", 0);
    int i;
    if (!t)
    {
        return gm_err(d, e->line, "entry [%s] needs @delay, one hex digit (the typing delay) per character", e->label);
    }
    for (i = 0; t->value[i]; i++)
    {
        int c = (unsigned char)t->value[i];
        int x = c >= '0' && c <= '9' ? c - '0' : c >= 'A' && c <= 'F' ? c - 'A' + 10 : c >= 'a' && c <= 'f' ? c - 'a' + 10 : -1;
        if (x < 0)
        {
            return gm_err(d, t->line, "@delay \"%s\": '%c' is not a hex digit", t->value, c);
        }
        if (i < n)
        {
            out[i] = (unsigned char)x;
        }
    }
    if (i != n)
    {
        return gm_err(d, t->line, "@delay has %d digits but entry [%s] has %d characters", i, e->label, n);
    }
    return 1;
}

/*
    finds the entry of each text line; the text entries are numbered 0..n-1 in the order of the text array
    (each number once), [blank] entries are empty lines of the screen

    d         the text file
    s         the section
    line      receives the entry index of text line j
    ntext     receives the number of text lines
    returns   1 on success
 */
static int sp_ex_battle_layout(const GmDoc* d, const GmSect* s, int* line, int* ntext)
{
    int i;
    int n = 0;
    for (i = 0; i < s->nent; i++)
    {
        if (strcmp(s->ent[i].label, "blank"))
        {
            n++;
        }
    }
    if (s->nent % SP_EX_BATTLE_PAGE)
    {
        return gm_err(d, s->line, "the screen shows pages of %d lines, blanks included: @array %s has %d entries", SP_EX_BATTLE_PAGE, s->name, s->nent);
    }
    if (!n)
    {
        return gm_err(d, s->line, "@array %s has no text line", s->name);
    }
    for (i = 0; i < n; i++)
    {
        line[i] = -1;
    }
    for (i = 0; i < s->nent; i++)
    {
        const GmEntry* e = &s->ent[i];
        int j;
        if (!strcmp(e->label, "blank"))
        {
            continue;
        }
        if (!(e->nidx == 1 && !e->delta[0] && e->idx[0] < n))
        {
            return gm_err(d, e->line, "entry [%s] must be [blank] or a line number from 0 to %d", e->label, n - 1);
        }
        j = e->idx[0];
        if (line[j] >= 0)
        {
            return gm_err(d, e->line, "line number %d is written twice", j);
        }
        line[j] = i;
    }
    *ntext = n;
    return 1;
}

int gen_ex_battle(const GmDoc* d, GmOut* o)
{
    const GmSect* s;
    const GmArrayDef* a;
    SpEntry* v = NULL;
    int line[256];
    int ntext;
    int total = 0;
    int dtotal = 0;
    int i;
    int lang;               // language the text is encoded with
    MsgBuf blankb;
    if (!sp_section(d, &s, &a))
    {
        return 0;
    }
    if (s->nent > 256)
    {
        return gm_err(d, s->line, "@array %s has more than 256 entries", s->name);
    }
    if (!sp_ex_battle_layout(d, s, line, &ntext) || !(v = sp_load(d, s, a, "delay", SP_END_ONLY | SP_BLANK)))
    {
        return 0;
    }
    lang = v[line[0]].lang;
    /* offsets in the order of the text array */
    for (i = 0; i < ntext; i++)
    {
        SpEntry* x = &v[line[i]];
        unsigned char dl[256];
        if (x->b.n - 2 > (int)sizeof dl)
        {
            gm_err(d, x->e->line, "entry [%s] is too long", x->e->label);
            goto fail;
        }
        if (!sp_delay_digits(d, x->e, dl, x->b.n - 2))
        {
            goto fail;
        }
        x->off = total;
        total += x->b.n;
        dtotal += x->b.n - 2;
    }
    if (!sp_fits(d, s, total))
    {
        goto fail;
    }
    if (!gm_comment_block(d, s, "text-comment", lang, ntext, 1, o))
    {
        goto fail;
    }
    gm_out_printf(o, "UCHAR %s[%d] =\n{\n", s->name, total);
    for (i = 0; i < ntext; i++)
    {
        const SpEntry* x = &v[line[i]];
        char* t = sp_ascii_quotes(x->shown);
        sp_row(o, x->b.p, x->b.n);
        gm_out_printf(o, "%s   // %d // %s\n", i < ntext - 1 ? "," : "", i, t);
        free(t);
    }
    gm_out_str(o, "};\n\n");
    /* the offset table: one row per text line */
    {
        SpEntry* w = (SpEntry*)calloc((size_t)ntext, sizeof *w);
        GmSect t = *s;
        if (!w)
        {
            gm_err(d, s->line, "out of memory");
            goto fail;
        }
        for (i = 0; i < ntext; i++)
        {
            w[i] = v[line[i]];
        }
        t.nent = ntext;
        if (!gm_comment_block(d, s, "ofs-title", lang, ntext, 0, o))
        {
            free(w);
            goto fail;
        }
        sp_ofs_table(a->ofs, &t, w, 1, 0, NULL, o);
        free(w);
    }
    /* the blank line array */
    memset(&blankb, 0, sizeof blankb);
    if (!gm_comment_block(d, s, "blank-title", lang, ntext, 0, o) || !gm_encode_text(d, s->line, "{end}", lang, &blankb))
    {
        goto fail;
    }
    gm_out_printf(o, "UCHAR %s[%d] = {", EX_BATTLE_BLANK, blankb.n);
    for (i = 0; i < blankb.n; i++)
    {
        gm_out_printf(o, i ? ", 0x%02X" : " 0x%02X", blankb.p[i]);
    }
    gm_out_str(o, " };\n\n");
    msg_buf_free(&blankb);
    /* the pointer table: the screen order, a blank entry points at the blank line */
    if (!gm_comment_block(d, s, "ptr-title", lang, ntext, 0, o))
    {
        goto fail;
    }
    gm_out_printf(o, "UCHAR* %s[%d] =\n{\n", EX_BATTLE_PTR_TBL, s->nent);
    for (i = 0; i < s->nent; i++)
    {
        GmOut e;
        GmOut cm;
        int more = i < s->nent - 1;
        memset(&e, 0, sizeof e);
        memset(&cm, 0, sizeof cm);
        if (!strcmp(s->ent[i].label, "blank"))
        {
            gm_out_printf(&e, "%s%s", EX_BATTLE_BLANK, more ? "," : "");
            gm_out_printf(&cm, "%d: blank line", i);
        }
        else
        {
            gm_out_printf(&e, "%s + 0x%03X%s", s->name, v[i].off, more ? "," : "");
            gm_out_printf(&cm, "%d: line %d \"%s\"", i, s->ent[i].idx[0], v[i].shown);
        }
        gm_out_printf(o, "    %-28s// %s\n", e.p, cm.p);
        gm_out_free(&e);
        gm_out_free(&cm);
    }
    gm_out_str(o, "};\n\n");
    /* the typing delays, one row per text line */
    if (!gm_comment_block(d, s, "delay-comment", lang, ntext, 1, o))
    {
        goto fail;
    }
    gm_out_printf(o, "UCHAR %s[%d] =\n{\n", EX_BATTLE_DELAY_TBL, dtotal);
    {
        int pos = 0;
        for (i = 0; i < ntext; i++)
        {
            const SpEntry* x = &v[line[i]];
            unsigned char dl[256];
            int dn = x->b.n - 2;
            sp_delay_digits(d, x->e, dl, dn);
            sp_row(o, dl, dn);
            gm_out_printf(o, "%s   // %d // line %d, entries %d-%d\n", i < ntext - 1 ? "," : "", i, i, pos, pos + dn - 1);
            pos += dn;
        }
    }
    gm_out_str(o, "};\n\n");
    sp_free(v, s->nent);
    return 1;
fail:
    sp_free(v, s->nent);
    return 0;
}

/* ---- MSG_DOOR_EX.TXT ---- */

#define DOOR_EX_TYPE "DOOR_EX_MESS"

/* the members of struct DOOR_EX_MESS in order; the text is zero padded up to size, the {end} counts */
static const struct
{
    const char* name;       // member name
    int size;               // bytes, the {end} included
    const char* desc;       // what the text is
} g_door_ex_members[] =
{
    {"Time",   0x15, "\"clear time\" line"},
    {"Push",   0x12, "\"press button\" prompt"},
    {"Line1a", 0x1F, "second line, (Door_exb_work.flg & 0x1F) == 0"},
    {"Line1b", 0x1E, "second line, (Door_exb_work.flg & 0x1F) != 0"},
};

#define DOOR_EX_MEMBERS ((int)(sizeof g_door_ex_members / sizeof g_door_ex_members[0]))

int gen_door_ex(const GmDoc* d, GmOut* o)
{
    const GmSect* s;
    const GmArrayDef* a;
    SpEntry* v;
    int total = 0;
    int i;
    int pad[DOOR_EX_MEMBERS];
    if (!sp_section(d, &s, &a))
    {
        return 0;
    }
    if (s->nent != DOOR_EX_MEMBERS)
    {
        return gm_err(d, s->line, "@array %s needs the %d members of struct %s, not %d entries", s->name, DOOR_EX_MEMBERS, DOOR_EX_TYPE, s->nent);
    }
    for (i = 0; i < DOOR_EX_MEMBERS; i++)
    {
        if (strcmp(s->ent[i].label, g_door_ex_members[i].name))
        {
            return gm_err(d, s->ent[i].line, "entry %d of @array %s is the member %s: write [%s], not [%s]", i, s->name, g_door_ex_members[i].name,
                          g_door_ex_members[i].name, s->ent[i].label);
        }
    }
    v = sp_load(d, s, a, "", SP_END_ONLY);
    if (!v)
    {
        return 0;
    }
    for (i = 0; i < DOOR_EX_MEMBERS; i++)
    {
        pad[i] = g_door_ex_members[i].size - v[i].b.n;
        if (pad[i] < 0)
        {
            gm_err(d, s->ent[i].line, "member %s is %d bytes but its text takes %d", g_door_ex_members[i].name, g_door_ex_members[i].size, v[i].b.n);
            goto fail;
        }
        v[i].off = total;
        total += g_door_ex_members[i].size;
    }
    if (!sp_fits(d, s, total) || !gm_comment_block(d, s, "title", v[0].lang, s->nent, 0, o))
    {
        goto fail;
    }
    gm_out_printf(o, "%s %s =\n{\n", DOOR_EX_TYPE, s->name);
    for (i = 0; i < s->nent; i++)
    {
        const GmEntry* e = &s->ent[i];
        gm_out_printf(o, "    // %s: %s\n", e->label, g_door_ex_members[i].desc);
        sp_quoted(o, "    ", v[i].shown);
        gm_out_str(o, "    {\n");
        if (gm_hex_rows(d, e->line, o, v[i].b.p, v[i].b.n, 8, SP_ROW_WIDTH, GM_ROW_TOKEN, NULL, 0, pad[i] > 0) < 0)
        {
            goto fail;
        }
        if (pad[i])
        {
            unsigned char zero[64];
            GmOut note;
            char* p;
            memset(zero, 0, sizeof zero);
            memset(&note, 0, sizeof note);
            if (!gm_comment_block(d, s, "pad-note", v[i].lang, s->nent, 0, &note))
            {
                goto fail;
            }
            for (p = note.p; p && *p;)
            {
                char* nl = strchr(p, '\n');
                gm_out_str(o, "        ");
                gm_out_put(o, p, (size_t)(nl - p) + 1);
                p = nl + 1;
            }
            gm_out_free(&note);
            gm_hex_rows(d, e->line, o, zero, pad[i], 8, SP_ROW_WIDTH, 0, NULL, 0, 0);
        }
        gm_out_printf(o, "    }%s\n", i < s->nent - 1 ? "," : "");
    }
    gm_out_str(o, "};\n\n");
    if (!gm_comment_block(d, s, "ofs-title", v[0].lang, s->nent, 0, o) || !sp_ofs_table(a->ofs, s, v, 0, 0, NULL, o))
    {
        goto fail;
    }
    sp_free(v, s->nent);
    return 1;
fail:
    sp_free(v, s->nent);
    return 0;
}
