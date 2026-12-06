/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  tools\msg\msg_text.h
 */

/*
    Message bytes and their editable form. The form is lossless: a glyph is its character or {g:XXXX},
    every control code is a tag in the notation of the legend in Bio2\def\MSG_MESS.H, and any other byte
    is {byte 0xnn}. Only tags and characters make bytes; line breaks in the text are ignored.

    Tags:  {nl} {page} {page after n} {end} {end after n} {item} {item 0xnn} {color n} {speed n}
           {branch 0xnn} {F5} {F6} {F7} {g:XXXX} {byte 0xnn}
    {page n} and {end n} are accepted too.
    A few characters of the table are themselves written in braces ({L1}, {R1}).

    stage is 1..7 for text drawn with that stage's font, 0 when it is not known. Some codes of the
    second page are different glyphs in different stage fonts; such a code reads as its character only
    in the stages whose font has that glyph.
*/

#ifndef MSG_TEXT_H
#define MSG_TEXT_H

#include "msg_core.h"

/* how the game draws a table's strings */
#define MSG_DRAW_SET    0       /* Mess_set / Mess_disp: rooms and message tables */
#define MSG_DRAW_PRINT  1       /* Mess_print: no waits, colours, line breaks or choices */
#define MSG_DRAW_TYPED  2       /* Mess_print of a line typed out through a 32 byte buffer */
#define MSG_DRAW_NAME   3       /* Name_disp: an item name */

#define MSG_ITEMS       101     /* entries of Item_data_tbl (Bio2\def\ITEM_MIX.H) */
#define MSG_BRANCHES    7       /* entries of Branch_tbl (Bio2\def\BRANCH_TBL.H) */
#define MSG_LINE_MAX    31      /* bytes of a typed line: the buffer also takes the 0xFE */

typedef struct
{
    unsigned short code;    /* 0x00..0xED, or 0xEE00..0xF0FF */
    const char* text;       /* UTF-8 */
} MsgChar;

/* ---- msg_chars.c ---- */

extern const MsgChar msg_chars[];
extern const int msg_nchars;

/* ---- msg_text.c ---- */

/* 1 when stage's font (0: any) has the glyph the character table names for code */
int msg_code_in_stage(int code, int stage);

/* appends the text of p[0..n); breaks adds a line break after {nl} and {page} for reading */
void msg_decode(const unsigned char* p, int n, int stage, int lang, int breaks, MsgBuf* out);

/* appends the bytes of text[0..len); on failure *errpos is the byte offset of the fault */
int msg_encode(const char* text, int len, int stage, MsgBuf* out, int* errpos, char* err);

/* the MSG_DRAW_ value of a table */
int msg_draw_kind(const MsgTable* t);

/*
    What the game cannot cope with in a body drawn as draw says: no terminator, bytes after it, codes the
    renderer has no case for, a {speed 0} without a closing speed code, a choice or item number outside
    its table, and a typed line too long for its buffer. 0xFB nn ends a message with or without a following 0xFE. open_end: the retail string has no terminator,
    so none is asked for. 1 when there is nothing to report.
*/
int msg_validate(const unsigned char* p, int n, int draw, int open_end, char* err);

/*
    The limits the caller of one entry adds: the lengths MEM_CARD.C copies, the digits it and DOOR_EX.C
    write into a string, and no two byte code in a line that is typed byte by byte. 1 when body passes.
*/
int msg_check_entry(const MsgTable* t, int entry, const unsigned char* p, int n, char* err);

#endif      /* MSG_TEXT_H */
