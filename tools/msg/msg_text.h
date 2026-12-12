/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *  SLES-00975 (Leon), SLES-10975 (Claire)
 *  SLES-00974 (Leon), SLES-10974 (Claire)
 *  SLES-00973 (Leon), SLES-10973 (Claire)
 *
 *  tools\msg\msg_text.h
 */

/*
    Message bytes and their editable form. The form is lossless: a glyph is its character or {g:XXXX},
    every control code is a tag in the notation of the legend in Bio2\msg\MSG_MESS.H, and any other byte
    is {byte 0xnn}. Only tags and characters make bytes; line breaks in the text are ignored.

    Tags:  {nl} {page} {page_n} {end} {end_n} {item} {item 0xnn} {rgb_n} {spd_n}
           {brn_0xnn} {F5} {F6} {F7} {g:XXXX} {byte 0xnn}
    {page_n} and {end_n} wait n frames; the spellings {speed n}, {page n}, {page after n}, {end n}
    and {end after n}, {color n} and {branch 0xnn} are accepted too ({rgb_n}, {brn_0xnn}).
    A few characters of the table are themselves written in braces ({L1}, {R1}).

    stage is 1..7 for text drawn with that stage's font, 0 when it is not known. Some codes of the
    second page are different glyphs in different stage fonts; such a code reads as its character only
    in the stages whose font has that glyph.
*/

#ifndef MSG_TEXT_H
#define MSG_TEXT_H

#include "msg_core.h"

#define MSG_DRAW_SET    0       /* Mess_set / Mess_disp: rooms and message tables */
#define MSG_DRAW_PRINT  1       /* Mess_print: no waits, colours, line breaks or choices */
#define MSG_DRAW_TYPED  2       /* Mess_print of a line typed out through a 32 byte buffer */
#define MSG_DRAW_NAME   3       /* Name_disp: an item name */

#define MSG_ITEMS       101     /* entries of Item_data_tbl (Bio2\item\ITEM_MIX.H) */
#define MSG_BRANCHES    7       /* entries of Branch_tbl (Bio2\msg\MSG_BRANCH_TBL.H) */
#define MSG_LINE_MAX    31      /* bytes of a typed line: the buffer also takes the 0xFE */

typedef struct
{
    unsigned short code;    /* 0x00..0xED, or 0xEE00..0xF0FF */
    const char* text;       /* UTF-8 */
} MsgChar;

extern const MsgChar msg_chars[];
extern const int msg_nchars;
extern const MsgChar msg_chars_it[];
extern const int msg_nchars_it;

/*
    tells whether a stage font has the glyph the character table names for a code

    code     message code
    stage    font stage 1..7; 0 means any
    returns  1 when the glyph is there
 */
int msg_code_in_stage(int code, int stage);

/*
    appends the tagged text of message bytes

    p        message bytes
    n        number of bytes
    stage    font stage 1..7, 0 when not known
    lang     MSG_LANG_ value of the string
    breaks   1 adds a line break after {nl} and {page} for reading
    out      receives the text
 */
void msg_decode(const unsigned char* p, int n, int stage, int lang, int breaks, MsgBuf* out);

/*
    appends the message bytes of tagged text

    text     tagged text
    len      length of text
    stage    font stage 1..7, 0 when not known
    lang     MSG_LANG_ value of the string
    out      receives the bytes
    errpos   receives the byte offset of the fault on failure, may be NULL
    err      receives the error text (MSG_ERR bytes)
    returns  1 on success
 */
int msg_encode(const char* text, int len, int stage, int lang, MsgBuf* out, int* errpos, char* err);

/*
    gets the way the game draws the strings of a table

    t        message table
    returns  MSG_DRAW_ value
 */
int msg_draw_kind(const MsgTable* t);

/*
    checks a body for what the game cannot cope with: no terminator, bytes after it, codes the renderer
    has no case for, a {spd_0} without a closing speed code, a choice or item number outside its table,
    and a typed line too long for its buffer; 0xFB nn ends a message with or without a following 0xFE

    p         body bytes
    n         number of bytes
    draw      MSG_DRAW_ value the body is drawn with
    open_end  1 when the retail string has no terminator, so none is asked for
    err       receives the error text (MSG_ERR bytes)
    returns   1 when there is nothing to report
 */
int msg_validate(const unsigned char* p, int n, int draw, int open_end, char* err);

/*
    checks the limits the caller of one entry adds: the lengths MEM_CARD.C copies, the digits it and
    DOOR_EX.C write into a string, and no two byte code in a line typed byte by byte

    t        message table
    entry    entry of the table
    p        body bytes
    n        number of bytes
    err      receives the error text (MSG_ERR bytes)
    returns  1 when the body passes
 */
int msg_check_entry(const MsgTable* t, int entry, const unsigned char* p, int n, char* err);

#endif      // MSG_TEXT_H
