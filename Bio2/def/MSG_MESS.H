/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\def\MSG_MESS.H
 */

#ifndef _MSG_MESS_H_
#define _MSG_MESS_H_

/* Message encoding and comment notation (the other MSG_*.H headers refer to this legend).
   A code below 0xEE is a glyph of the TEX_TIM font sheet: 0x00 space, 0x01 '.', 0x0C-0x15 '0'-'9',
   0x1D-0x36 'A'-'Z', 0x3D-0x56 'a'-'z' (letters are ASCII - 0x24), 0x57 and up kana and symbols.
   Two-byte glyphs: 0xEE n is glyph 234 + n of the same sheet; 0xEF n and 0xF0 n are on the second
   page (ST1_FONT_TIM onward), mostly kanji. A few of those differ between the stage fonts; the
   comments give the glyph that reads in the sentence.
   Control codes, as written in the comments:
     {nl}              0xFC     new line
     {page}            0xFD 00  wait for the confirm key, then start a new page
     {page after n}    0xFD n   start a new page after a timed wait of n
     {end}             0xFE 00  end of message; the key press closes it
     {end after n}     0xFE n   end of message; it closes after a timed wait of n
     {item}            0xF8 00  name of the current item ({item 0xnn}: that item)
     {color n}         0xF9 n   text colour
     {speed n}         0xFA n   typing speed; after 0xFA 00 the text up to the next 0xFA appears at once
     {branch 0xnn}     0xFB nn  choice prompt; the low nibble selects the Branch_tbl entry
     {F5}              0xF5     no glyph
     0xF7 ends an item name.
   In Mess_print strings 0xFE or 0xF7 ends the string, whatever follows. Japanese strings are marked;
   outside def\ja-jp an English translation follows (EN:). Each data comment starts with the offset table
   entries that point at the string and its byte offset. */

// every build holds both message sets: mess_tbl (Japanese text) and mess_u (English text)
#include "DEF\ja-jp\MSG_MESS.H"
#include "DEF\en-us\MSG_MESS.H"

#endif      // _MSG_MESS_H_
