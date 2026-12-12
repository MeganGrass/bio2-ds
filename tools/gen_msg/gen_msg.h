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
    shared declarations of gen_msg: the parsed form of a message text file (Bio2\data\message\<locale>\MSG_X.TXT),
    the emitters that turn one into Bio2\locale\<locale>\MSG_X.H, and the helpers every emitter uses

    A function that can fail returns 1 on success, or 0 after printing "file(line): message" to stderr.
    Text is UTF-8. gen_msg frees a document after its header is written; nothing else frees what a document owns.
 */

#ifndef GEN_MSG_H
#define GEN_MSG_H

#include <stddef.h>

#include "msg_text.h"

/* ---- output buffer ---- */

typedef struct
{
    char* p;                // the text, NUL terminated; NULL while empty
    size_t n;               // length in bytes
    size_t cap;             // allocated size
} GmOut;

/*
    allocates like malloc and ends the program with a message when memory is exhausted

    n         size in bytes
    returns   the block
 */
void* gm_alloc(size_t n);

/*
    frees the buffer and resets it

    o         the buffer
 */
void gm_out_free(GmOut* o);

/*
    appends bytes, keeping the buffer NUL terminated

    o         the buffer
    s         the bytes
    n         number of bytes
 */
void gm_out_put(GmOut* o, const char* s, size_t n);

/*
    appends a string

    o         the buffer
    s         the string
 */
void gm_out_str(GmOut* o, const char* s);

/*
    appends formatted text

    o         the buffer
    fmt       printf format
    ...       its arguments
 */
void gm_out_printf(GmOut* o, const char* fmt, ...);

/* ---- string list ---- */

typedef struct
{
    char** v;               // the strings
    int n;                  // their count
    int cap;                // allocated count
} GmList;

/*
    appends a copy of n bytes of s as a new string

    l         the list
    s         the bytes
    n         number of bytes
 */
void gm_list_add(GmList* l, const char* s, size_t n);

/*
    frees the strings and the list

    l         the list
 */
void gm_list_free(GmList* l);

/* ---- parsed document ---- */

typedef struct
{
    char* name;             // directive name without the '@'
    char* value;            // text after the first separator, trailing blanks removed; "" when none
    int line;               // source line
} GmAttr;

typedef struct
{
    GmAttr* v;              // the directives
    int n;                  // their count
    int cap;                // allocated count
} GmAttrs;

typedef struct
{
    int line;               // line of the [..] header
    char* label;            // text between the brackets, trimmed
    int nidx;               // numbers of the label "n, m, ..."; 0 for "[]" or a label that is not a number list
    int idx[16];            // the numbers
    int delta[16];          // bytes into this string where table slot idx[i] points: the k of the label item "m+k", else 0
    int nlines;             // quoted text lines
    char** lines;           // text between the quotes of each line
    int* lineno;            // source line of each quoted line
    char* text;             // the quoted lines joined, NULL when there are none
    GmAttrs attr;           // directives of the entry
} GmEntry;

typedef struct
{
    int line;               // line of the @array directive
    char* name;             // the value of @array
    GmAttrs attr;           // directives before the first entry
    int nent;               // entries
    int capent;             // allocated entries
    GmEntry* ent;           // the entries
} GmSect;

typedef struct
{
    char* path;             // the text file as it was opened, for messages
    const char* locale;     // "en-us" ... "en-gb", "" for a file directly under the message root
    char stem[32];          // "DOOR" for MSG_DOOR.TXT
    GmAttrs attr;           // directives before the first @array
    int nsect;              // sections
    int capsect;            // allocated sections
    GmSect* sect;           // the sections
} GmDoc;

typedef struct
{
    const char* name;       // "en-us"
    const char* upper;      // "EN_US"
    const char* product[2]; // banner lines after "Sony PlayStation (1994)"; NULL ends
    int pal;                // 1 when the text is drawn with the TEX_PAL sheet (it-it, de-de, fr-fr, es-es)
    const char* language;   // "Italian" ... for comments
} GmLocale;

/*
    finds a locale

    name      folder name such as "en-us"; NULL or "" for the message root
    returns   the locale, NULL when unknown
 */
const GmLocale* gm_locale(const char* name);

/* ---- emitters (one per MSG_X.TXT) ---- */

typedef int (*GmEmitter)(const GmDoc* doc, GmOut* out);

/*
    gen_xxx appends the whole header of one text file to out

    doc       the parsed text file
    out       receives the header text
    returns   1 on success
 */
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

/*
    prints "file(line): message" to stderr ("file: message" for line 0)

    d         the text file, NULL for a message of the tool itself
    line      source line, 0 for none
    fmt       printf format of the message
    returns   0
 */
int gm_err(const GmDoc* d, int line, const char* fmt, ...);

/* ---- directives ---- */

const char* gm_attr(const GmAttrs* a, const char* name);                // value of the first directive of that name, NULL when absent
int gm_attr_count(const GmAttrs* a, const char* name);                  // number of directives of that name
const GmAttr* gm_attr_nth(const GmAttrs* a, const char* name, int n);   // n-th (from 0) directive of that name, NULL when absent
int gm_attr_line(const GmAttrs* a, const char* name);                   // line of the first directive of that name, 0 when absent

/*
    reads a yes/no directive

    d         the text file, for messages
    a         the directives
    name      directive name
    v         receives 1 or 0; left alone when the directive is absent
    returns   0 and an error for any other value
 */
int gm_attr_bool(const GmDoc* d, const GmAttrs* a, const char* name, int* v);

/*
    reads an integer directive (decimal or 0x hex)

    d         the text file, for messages
    a         the directives
    name      directive name
    v         receives the number; left alone when the directive is absent
    returns   0 and an error when malformed
 */
int gm_attr_int(const GmDoc* d, const GmAttrs* a, const char* name, int* v);

/*
    tests n against a list of entry numbers like "30, 37-41, 61-75"

    d         the text file, for messages
    line      source line of the list
    list      the list
    n         number to look for
    bad       receives 1 when the list is malformed
    returns   1 when n is in the list, 0 otherwise (and an error when malformed)
 */
int gm_in_list(const GmDoc* d, int line, const char* list, int n, int* bad);

/* ---- language and encoding ---- */

#define GM_LANG_PAIRS   MSG_LANG_PAIRS      // only as a table language: the entry's first number even is Japanese, odd English

/*
    gets the language of an entry: the default of its array (gm_default_lang), PAIRS resolved by the entry number

    d         the text file
    s         the section of the entry
    e         the entry
    returns   the language, -1 when the section is not a known array
 */
int gm_lang(const GmDoc* d, const GmSect* s, const GmEntry* e);

/*
    encodes the entry text with msg_encode (stage 0), then appends the bytes of its @trailing-bytes directives
    an entry without text must have such bytes; errors name the text line and column

    d         the text file
    e         the entry
    lang      language of the text
    out       receives the bytes
    returns   1 on success
 */
int gm_encode(const GmDoc* d, const GmEntry* e, int lang, MsgBuf* out);

/*
    encodes a text that is not an entry's

    d         the text file
    line      source line used in messages
    text      the text
    lang      language of the text
    out       receives the bytes
    returns   1 on success
 */
int gm_encode_text(const GmDoc* d, int line, const char* text, int lang, MsgBuf* out);

/*
    skips the tokens (characters, tags) of a text that encode to the first nbytes bytes

    d         the text file
    line      source line used in messages
    text      the text
    lang      language of the text
    nbytes    bytes to skip
    rest      receives the position in text after the skipped tokens
    returns   0 and an error when no token boundary lies at nbytes
 */
int gm_text_skip(const GmDoc* d, int line, const char* text, int lang, int nbytes, const char** rest);

/* ---- comment text ---- */

/*
    splits a text where the header comments break a message into quoted lines: after {nl}, {page} and {page_n}, and
    after a terminator tag ({end}, {end_n}, {F7}) when more text follows

    text      the text
    lines     receives the pieces
 */
void gm_split_text(const char* text, GmList* lines);

/*
    removes the final tag {end}

    text      the text
    returns   a copy without the tag (or unchanged), the caller frees it
 */
char* gm_strip_end_tag(const char* text);

/*
    removes trailing spaces, and leading ones too when lead is 1

    text      the text
    lead      1 to trim the start as well
    returns   the trimmed copy, the caller frees it
 */
char* gm_trim_spaces(const char* text, int lead);

/*
    writes one line "<indent>//   \"<line>\"" for each element of lines

    o         output
    indent    text before each "//"
    lines     the lines
 */
void gm_quoted_lines(GmOut* o, const char* indent, const GmList* lines);

/*
    tests whether a string gets the "(Japanese)" mark: it is drawn with a TEX_TIM sheet (lang is not MSG_LANG_ITALIAN)
    and holds a Japanese glyph: the single byte kana, the EF and F0 pairs, the codes 0xEE n of the kana and kanji
    (not 0xEE 12 '&', 16 {L1}, 17 {R1}, 1A 'x')

    lang      language of the string
    b         encoded bytes
    n         number of bytes
    returns   1 when the string is marked
 */
int gm_flag_japanese(int lang, const unsigned char* b, int n);

/* ---- hex rows ---- */

#define GM_ROW_TOKEN    1       // a two byte code (EE EF F0 F8-FB FD FE and its argument) is never split across rows
#define GM_ROW_NL       2       // a row ends after 0xFC when more bytes follow
#define GM_ROW_PAGE     4       // a row ends after 0xFD nn when more bytes follow
#define GM_ROW_END      8       // a row ends after 0xFE nn when more bytes follow
#define GM_ROW_F7       16      // a row ends after 0xF7 when more bytes follow
#define GM_ROW_LINES    (GM_ROW_NL | GM_ROW_PAGE | GM_ROW_END)

/*
    writes bytes as rows "indent spaces, 0xHH, 0xHH ..." of at most width bytes
    a row ends before the byte that would pass width (with GM_ROW_TOKEN: before a two byte code that would pass it)
    and at the line ends named by flags; every row ends with "," except the last one when last_comma is 0

    d           the text file, for messages
    line        source line used in messages
    o           output
    b           the bytes
    n           number of bytes
    indent      blanks before each row
    width       most bytes in a row
    flags       GM_ROW_* line ends
    rowlen      byte counts of the first rows, which override the rule
    nrowlen     number of entries of rowlen (an error when one is longer than what is left of its line)
    last_comma  1 to put "," after the last row too
    returns     the number of rows, -1 on error
 */
int gm_hex_rows(const GmDoc* d, int line, GmOut* o, const unsigned char* b, int n, int indent, int width,
                unsigned flags, const int* rowlen, int nrowlen, int last_comma);

/*
    reads the directive @rows "19 2" of an entry

    d         the text file
    e         the entry
    rowlen    receives the row byte counts
    max       size of rowlen
    returns   the count, -1 on error
 */
int gm_entry_rows(const GmDoc* d, const GmEntry* e, int* rowlen, int max);

/* ---- offset table rows ---- */

/*
    writes "    value," padded with blanks to a column, then "// comment" and a newline

    o         output
    value     the offset text
    comma     0 for no "," after value
    col       column of the comment, 14 when 0 (at least one blank)
    comment   the comment text
 */
void gm_ofs_row(GmOut* o, const char* value, int comma, int col, const char* comment);

/* ---- header frame ---- */

/*
    writes the banner (product lines of every Dual Shock build that compiles the header, the "auto-generated ...
    DO NOT MODIFY" note, the source text file), the include guard, the introduction comment of the locale and
    family (the font legend of a TEX_PAL MESS header, else the pointer to it) and the file's @note lines
    ends with a blank line, so every array that follows is its text and a blank line

    d         the text file
    o         output
    returns   1 on success
 */
int gm_open_header(const GmDoc* d, GmOut* o);

/*
    writes the closing "#endif      // guard" after the blank line of the last array

    d         the text file
    o         output
 */
void gm_close_header(const GmDoc* d, GmOut* o);

/*
    checks that every directive name is in a list, so that a misspelt directive is never ignored

    d         the text file, for messages
    a         the directives
    known     blank separated directive names
    returns   0 and an error for a directive that is not in the list
 */
int gm_check_attrs(const GmDoc* d, const GmAttrs* a, const char* known);

/*
    builds the guard macro name, "_MSG_DOOR_EN_US_H_"

    d         the text file
    out       receives the name
    cap       size of out
 */
void gm_guard(const GmDoc* d, char* out, size_t cap);

/* ---- defaults of the generator: what the text files do not say ---- */

#define GM_SRC_LOCALE   0       // text of the locale: PAL sheet in a PAL locale, else English; Japanese in ja-jp
#define GM_SRC_JAPANESE 1       // the Japanese strings: TEX_TIM sheet in every locale
#define GM_SRC_ALT      2       // the alternate (English) strings of the "_u" arrays: PAL sheet in a PAL locale, else English
#define GM_PAD_ALIGN4   (-1)    // default pad: zero bytes up to a multiple of 4

typedef struct
{
    const char* name;           // "mess_sub_u_data"
    const char* stem;           // the family it belongs to: "SUB"
    const char* ofs;            // C name of its offset table: "mess_sub_u_ofs"
    int source;                 // GM_SRC_*
    int pairs;                  // 1: entry numbers are option pairs, the first number even is Japanese, odd English (branch_data of en-us)
    int pad;                    // zero bytes after the last string: GM_PAD_ALIGN4 or a count
} GmArrayDef;

/*
    gets the facts of a C array that only its name tells

    d         the text file
    s         the section
    returns   the facts; 0 and an error when the array is not one of the file's family (the message lists the arrays)
 */
const GmArrayDef* gm_array_def(const GmDoc* d, const GmSect* s);

/*
    gets the C name of the offset table of a section: the default of its array

    d         the text file
    s         the section
    returns   the name, NULL after an error
 */
const char* gm_ofs_name(const GmDoc* d, const GmSect* s);

/*
    gets the language an entry is encoded with

    d         the text file
    a         the array of the entry
    e         the entry, NULL for the language of the array in this locale
    returns   the language
 */
int gm_default_lang(const GmDoc* d, const GmArrayDef* a, const GmEntry* e);

/*
    computes the size of the C array of a section
    the pad is the section's @pad n (a retail array whose pad is not the alignment), else the default of the array
    (GmArrayDef.pad); in the ja-jp "_u" arrays of SUB and NAMELIST the retail array declares the aligned size but
    holds no pad byte

    d           the text file
    s           the section
    a           the array of the section
    text_bytes  bytes the strings take
    declared    receives the declared size
    written     receives the zero bytes the header lists after the last string
    returns     1 on success; 0 and an error when @pad is not a number from 0 to 64
 */
int gm_array_size(const GmDoc* d, const GmSect* s, const GmArrayDef* a, int text_bytes, int* declared, int* written);

#define GM_CARD_PAL_ENGLISH "30, 37-41, 61-75"      // the English cards of the CARD arrays in the Italian, German, French and Spanish builds

/*
    writes the comment text above an array or offset table, looked up by array and locale in the generator's own table
    "// line" lines, or one block comment when block is 1; {n} becomes n, {code X} the font code of the character X
    "title" is followed by the section's @note lines

    d         the text file
    s         the section
    kind      "title", "ofs-title", "text-comment", "blank-title", "ptr-title", "delay-comment" or "pad-note"
    lang      language used for {code X}
    n         value of {n}
    block     1 for one block comment
    o         output
    returns   1 on success; 0 and an error when no text exists
 */
int gm_comment_block(const GmDoc* d, const GmSect* s, const char* kind, int lang, int n, int block, GmOut* o);

/*
    tests whether gm_comment_block has a text of a kind for a section

    d         the text file
    s         the section
    kind      comment kind
    returns   1 when it has
 */
int gm_has_comment(const GmDoc* d, const GmSect* s, const char* kind);

/*
    replaces {n} and {code X} as gm_comment_block does

    d         the text file
    line      source line used in messages
    lang      language used for {code X}
    s         the text
    n         value of {n}
    returns   the new text, the caller frees it; NULL after an error
 */
char* gm_expand(const GmDoc* d, int line, int lang, const char* s, int n);

/*
    writes the @note lines of one level (file, section or entry) as comment lines: prefix then the text
    an empty note is the prefix alone

    o         output
    a         the directives of the level
    prefix    text before each note
 */
void gm_put_notes(GmOut* o, const GmAttrs* a, const char* prefix);

/*
    makes the text of an offset table comment: tags dropped, lines joined with one blank, cut to 57 characters and
    "..." above 60

    text      the text
    pal       1 to collapse blanks the way the PAL tables do
    returns   the comment text, the caller frees it
 */
char* gm_summary(const char* text, int pal);

/*
    counts the table slots of a pool section (highest label number + 1)
    every number 0..highest must be claimed exactly once and every label is a number list or empty

    d         the text file
    s         the section
    nslots    receives the count
    returns   1 on success; 0 and an error otherwise
 */
int gm_slot_count(const GmDoc* d, const GmSect* s, int* nslots);

/*
    checks that entry i of a section of a special family is written [i]; the entry count is s->nent

    d         the text file
    s         the section
    returns   1 on success; 0 and an error otherwise
 */
int gm_check_numbered(const GmDoc* d, const GmSect* s);

/* ---- sections ---- */

const GmSect* gm_find_sect(const GmDoc* d, const char* name);   // NULL when absent

/*
    parses a decimal or 0x hex number without sign or trailing text

    s         the text
    v         receives the number
    returns   1 when s is one
 */
int gm_parse_int(const char* s, int* v);

#endif      // GEN_MSG_H
