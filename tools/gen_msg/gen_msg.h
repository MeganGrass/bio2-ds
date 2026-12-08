/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  tools\gen_msg\gen_msg.h
 */

/*
    Shared declarations of gen_msg: the parsed form of a message text file (Bio2\data\message\<locale>\MSG_X.TXT),
    the emitters that turn one into Bio2\def\<locale>\MSG_X.H, and the
    line level helpers every emitter uses.

    Conventions: a function that can fail returns 1 on success and 0 on failure after printing
    "file(line): message" to stderr. Text is UTF-8. Nothing here frees memory a document owns; gen_msg frees a
    document after its header is written.
*/

#ifndef GEN_MSG_H
#define GEN_MSG_H

#include <stddef.h>

#include "msg_text.h"

/* ---- output buffer ---- */

typedef struct
{
    char* p;
    size_t n;
    size_t cap;
} GmOut;

/* malloc that ends the program with a message when memory is exhausted */
void* gm_alloc(size_t n);

void gm_out_free(GmOut* o);
void gm_out_put(GmOut* o, const char* s, size_t n);
void gm_out_str(GmOut* o, const char* s);
void gm_out_printf(GmOut* o, const char* fmt, ...);

/* ---- string list ---- */

typedef struct
{
    char** v;
    int n;
    int cap;
} GmList;

void gm_list_add(GmList* l, const char* s, size_t n);
void gm_list_free(GmList* l);

/* ---- parsed document ---- */

typedef struct
{
    char* name;             /* directive name without the '@' */
    char* value;            /* text after the first separator, trailing blanks removed; "" when none */
    int line;
} GmAttr;

typedef struct
{
    GmAttr* v;
    int n;
    int cap;
} GmAttrs;

typedef struct
{
    int line;               /* line of the [..] header */
    char* label;            /* text between the brackets, trimmed */
    int nidx;               /* numbers of the label "n, m, ..."; 0 for "[]" or a label that is not a number list */
    int idx[16];
    int delta[16];          /* bytes into this string where table slot idx[i] points: the k of the label item "m+k", else 0 */
    int nlines;             /* quoted text lines */
    char** lines;           /* text between the quotes of each line */
    int* lineno;            /* source line of each quoted line */
    char* text;             /* the quoted lines joined, NULL when there are none */
    GmAttrs attr;
} GmEntry;

typedef struct
{
    int line;               /* line of the @array directive */
    char* name;             /* the value of @array */
    GmAttrs attr;           /* directives before the first entry */
    int nent;
    int capent;
    GmEntry* ent;
} GmSect;

typedef struct
{
    char* path;             /* the text file as it was opened, for messages */
    const char* locale;     /* "en-us" ... "en-gb", "" for a file directly under the message root */
    char stem[32];          /* "DOOR" for MSG_DOOR.TXT */
    GmAttrs attr;           /* directives before the first @array */
    int nsect;
    int capsect;
    GmSect* sect;
} GmDoc;

/* locales: the guard and path names, the product lines of the banner, the font sheet */
typedef struct
{
    const char* name;       /* "en-us" */
    const char* upper;      /* "EN_US" */
    const char* product[2]; /* banner lines after "Sony PlayStation (1994)"; NULL ends */
    int pal;                /* 1 when the text is drawn with the TEX_PAL sheet (it-it, de-de, fr-fr, es-es) */
    const char* language;   /* "Italian" ... for comments */
} GmLocale;

const GmLocale* gm_locale(const char* name);

/* ---- emitters (one per MSG_X.TXT), each appends the whole header to out ---- */

typedef int (*GmEmitter)(const GmDoc* doc, GmOut* out);

int gen_door(const GmDoc* doc, GmOut* out);
int gen_card(const GmDoc* doc, GmOut* out);
int gen_mess(const GmDoc* doc, GmOut* out);
int gen_sub(const GmDoc* doc, GmOut* out);
int gen_namelist(const GmDoc* doc, GmOut* out);
int gen_pc(const GmDoc* doc, GmOut* out);
int gen_branch(const GmDoc* doc, GmOut* out);
int gen_title(const GmDoc* doc, GmOut* out);
int gen_ending(const GmDoc* doc, GmOut* out);
int gen_ex_battle(const GmDoc* doc, GmOut* out);
int gen_door_ex(const GmDoc* doc, GmOut* out);

/* ---- errors ---- */

/* prints "file(line): message" to stderr (line 0: "file: message") and returns 0 */
int gm_err(const GmDoc* d, int line, const char* fmt, ...);

/* ---- directives ---- */

const char* gm_attr(const GmAttrs* a, const char* name);                /* value of the first directive of that name, NULL when absent */
int gm_attr_count(const GmAttrs* a, const char* name);
const GmAttr* gm_attr_nth(const GmAttrs* a, const char* name, int n);   /* n-th (from 0) directive of that name, NULL when absent */
int gm_attr_line(const GmAttrs* a, const char* name);                   /* line of the first directive of that name, 0 when absent */

/* yes/no directive: *v is 1 or 0, *v is left alone when absent; 0 and an error for any other value */
int gm_attr_bool(const GmDoc* d, const GmAttrs* a, const char* name, int* v);

/* integer directive (decimal or 0x hex): *v is left alone when absent; 0 and an error when malformed */
int gm_attr_int(const GmDoc* d, const GmAttrs* a, const char* name, int* v);

/* list "30, 37-41, 61-75" of entry numbers: 1 when n is in it; 0 and an error when the list is malformed (*bad = 1) */
int gm_in_list(const GmDoc* d, int line, const char* list, int n, int* bad);

/* ---- language and encoding ---- */

#define GM_LANG_PAIRS   MSG_LANG_PAIRS      /* only as a table language: the entry's first number even is Japanese, odd English */

/* the language of an entry: the default of its array (gm_default_lang), PAIRS resolved by the entry number.
   Returns -1 when the section is not a known array. */
int gm_lang(const GmDoc* d, const GmSect* s, const GmEntry* e);

/* Encodes the entry text of lang with msg_encode (stage 0), then appends the bytes of its @trailing-bytes
   directives. An entry without text must have such bytes. Errors name the text line and column. */
int gm_encode(const GmDoc* d, const GmEntry* e, int lang, MsgBuf* out);

/* same for a text that is not an entry's: line is the source line used in messages */
int gm_encode_text(const GmDoc* d, int line, const char* text, int lang, MsgBuf* out);

/* The text with the tokens (characters, tags) that encode to the first nbytes bytes removed. *rest points
   into text. 0 and an error when no token boundary lies at nbytes. */
int gm_text_skip(const GmDoc* d, int line, const char* text, int lang, int nbytes, const char** rest);

/* ---- comment text ---- */

/* Splits a text at the places the header comments break a message into quoted lines: after {nl}, after
   {page} and {page_n} ({page after n}), and after a terminator tag ({end}, {end_n} ({end after n}), {F7}) when more text follows. */
void gm_split_text(const char* text, GmList* lines);

/* the text without the final tag {end}; the same string when it has none. Caller frees. */
char* gm_strip_end_tag(const char* text);

/* the text without trailing spaces; leading ones too when lead is 1. Caller frees. */
char* gm_trim_spaces(const char* text, int lead);

/* one line "<indent>//   \"<line>\"" for each element of lines */
void gm_quoted_lines(GmOut* o, const char* indent, const GmList* lines);

/* the "(Japanese)" mark of a string: 1 when it is drawn with a TEX_TIM sheet (lang is not MSG_LANG_ITALIAN) and holds a
   Japanese glyph: the single byte kana, the EF and F0 pairs plus the codes 0xEE n of the kana and kanji (not 0xEE 12 '&', 16 {L1}, 17 {R1}, 1A 'x') */
int gm_flag_japanese(int lang, const unsigned char* b, int n);

/* ---- hex rows ---- */

#define GM_ROW_TOKEN    1       /* a two byte code (EE EF F0 F8-FB FD FE and its argument) is never split across rows */
#define GM_ROW_NL       2       /* a row ends after 0xFC when more bytes follow */
#define GM_ROW_PAGE     4       /* a row ends after 0xFD nn when more bytes follow */
#define GM_ROW_END      8       /* a row ends after 0xFE nn when more bytes follow */
#define GM_ROW_F7       16      /* a row ends after 0xF7 when more bytes follow */
#define GM_ROW_LINES    (GM_ROW_NL | GM_ROW_PAGE | GM_ROW_END)

/*
    Writes b[0..n) as rows of "indent spaces, 0xHH, 0xHH ..." of at most width bytes. A row ends before the
    byte that would pass width (with GM_ROW_TOKEN: before a two byte code that would pass it) and at the line
    ends flags names. rowlen[0..nrowlen) are the byte counts of the first rows, which override the rule
    (0 and an error when one is longer than what is left of its line). Every row ends with "," except the
    last one when last_comma is 0. Returns the number of rows, -1 on error.
*/
int gm_hex_rows(const GmDoc* d, int line, GmOut* o, const unsigned char* b, int n, int indent, int width,
                unsigned flags, const int* rowlen, int nrowlen, int last_comma);

/* reads the directive @rows "19 2" of an entry into rowlen (at most max); returns the count, -1 on error */
int gm_entry_rows(const GmDoc* d, const GmEntry* e, int* rowlen, int max);

/* ---- offset table rows ---- */

/*
    "    value," (no comma when comma is 0) padded with blanks to column col (14 when col is 0, at least one blank),
    then "// comment" and a newline.
*/
void gm_ofs_row(GmOut* o, const char* value, int comma, int col, const char* comment);

/* ---- header frame ---- */

/*
    Banner (the product lines of every Dual Shock build that compiles the header, the note "this file is
    auto-generated ... DO NOT MODIFY" and the source text file), the include guard and the introduction comment
    of the locale and family (the font legend of a TEX_PAL MESS header, else the pointer to it), then the
    file's @note lines. Ends with a blank line, so every array that follows is written as its text and a blank line.
*/
int gm_open_header(const GmDoc* d, GmOut* o);

/* the closing "#endif      // guard" after the blank line of the last array */
void gm_close_header(const GmDoc* d, GmOut* o);

/* 0 and an error for a directive of a whose name is not in the blank separated list known, so that a misspelt directive is never ignored */
int gm_check_attrs(const GmDoc* d, const GmAttrs* a, const char* known);

/* the guard macro name, "_MSG_DOOR_EN_US_H_" */
void gm_guard(const GmDoc* d, char* out, size_t cap);

/* ---- defaults of the generator: what the text files do not say ---- */

#define GM_SRC_LOCALE   0       /* text of the locale: PAL sheet in a PAL locale, else English; Japanese in ja-jp */
#define GM_SRC_JAPANESE 1       /* the Japanese strings: TEX_TIM sheet in every locale */
#define GM_SRC_ALT      2       /* the alternate (English) strings of the "_u" arrays: PAL sheet in a PAL locale, else English */
#define GM_PAD_ALIGN4   (-1)    /* default pad: zero bytes up to a multiple of 4 */

/* the facts of one C array that only its name tells */
typedef struct
{
    const char* name;           /* "mess_sub_u_data" */
    const char* stem;           /* the family it belongs to: "SUB" */
    const char* ofs;            /* C name of its offset table: "mess_sub_u_ofs" */
    int source;                 /* GM_SRC_* */
    int pairs;                  /* 1: entry numbers are option pairs, the first number even is Japanese, odd English (branch_data of en-us) */
    int pad;                    /* zero bytes after the last string: GM_PAD_ALIGN4 or a count */
} GmArrayDef;

/* the facts of section s; 0 and an error when the array is not one of the file's family (the message lists the arrays) */
const GmArrayDef* gm_array_def(const GmDoc* d, const GmSect* s);

/* C name of the offset table of section s: the default of the array; NULL after an error */
const char* gm_ofs_name(const GmDoc* d, const GmSect* s);

/* the language an entry is encoded with: e may be NULL (the language of the array in this locale) */
int gm_default_lang(const GmDoc* d, const GmArrayDef* a, const GmEntry* e);

/*
    The size of the C array of section s whose strings take text_bytes: *written = zero bytes the header lists after the last string,
    *declared = the declared size. The pad is the section's @pad n (a retail array whose pad is not the alignment), else the default of the
    array (GmArrayDef.pad: GM_PAD_ALIGN4 up to a multiple of 4, or a fixed count). In the ja-jp "_u" arrays of SUB and NAMELIST the retail array
    declares the aligned size but holds no pad byte (*written = 0). 0 and an error when @pad is not a number from 0 to 64.
*/
int gm_array_size(const GmDoc* d, const GmSect* s, const GmArrayDef* a, int text_bytes, int* declared, int* written);

/* the Italian, German, French and Spanish builds list the English cards of the CARD arrays as: */
#define GM_CARD_PAL_ENGLISH "30, 37-41, 61-75"

/*
    Comment texts above the arrays and offset tables. kind is "title", "ofs-title", "text-comment", "blank-title",
    "ptr-title", "delay-comment" or "pad-note", looked up by array and locale in the generator's own table. Writes
    "// line" lines, or one block comment when block is 1; {n} is replaced by n, {code X} by the
    font code of the character X. "title" is followed by the section's @note lines. 0 and an error when no text exists.
*/
int gm_comment_block(const GmDoc* d, const GmSect* s, const char* kind, int lang, int n, int block, GmOut* o);

/* 1 when gm_comment_block has a text of that kind for the section */
int gm_has_comment(const GmDoc* d, const GmSect* s, const char* kind);

/* s with {n} and {code X} replaced as in gm_comment_block; caller frees; NULL after an error */
char* gm_expand(const GmDoc* d, int line, int lang, const char* s, int n);

/* the @note lines of one level (file, section or entry) as comment lines: prefix then the text, an empty note is the prefix alone */
void gm_put_notes(GmOut* o, const GmAttrs* a, const char* prefix);

/* The text of an offset table comment: tags dropped, lines joined with one blank, cut to 57 characters and "..." above 60. pal 1 collapses
   blanks the way the PAL tables do. Caller frees. */
char* gm_summary(const char* text, int pal);

/* Pool entries: the number of table slots (highest label number + 1) of section s. Every number 0..highest must be claimed exactly once
   and every label is a number list or empty; otherwise 0 and an error. */
int gm_slot_count(const GmDoc* d, const GmSect* s, int* nslots);

/* Special families: entry i of the section is written [i]; 0 and an error otherwise. The entry count is s->nent. */
int gm_check_numbered(const GmDoc* d, const GmSect* s);

/* ---- sections ---- */

const GmSect* gm_find_sect(const GmDoc* d, const char* name);   /* NULL when absent */

/* a decimal or 0x hex number without sign or trailing text: 1 when s is one */
int gm_parse_int(const char* s, int* v);

#endif      /* GEN_MSG_H */
