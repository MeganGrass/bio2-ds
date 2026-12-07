/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\def\MSG_MESS.H
 */

#ifndef _MSG_MESS_H_
#define _MSG_MESS_H_


/*
 *  Message encoding and comment notation (the other MSG_*.H headers refer to this legend).
 *
 *  Glyph codes
 *    0x00-0xED   one-byte glyph of the TEX_TIM font sheet:
 *                  0x00 space                0x01 '.'
 *                  0x0C-0x15 '0'-'9'         0x1D-0x36 'A'-'Z'
 *                  0x3D-0x56 'a'-'z' (the ASCII code - 0x24)
 *                  0x57 and up: kana and symbols
 *    0xEE n      two-byte glyph, glyph 234 + n of the same sheet
 *    0xEF n      two-byte glyph on the second page (ST1_FONT_TIM onward), mostly kanji
 *    0xF0 n      same, second page
 *  A few second-page glyphs differ between the stage fonts; the comments give the glyph that reads in the sentence.
 *  With LOCALE_IT_IT, LOCALE_DE_DE, LOCALE_FR_FR or LOCALE_ES_ES the glyph codes are those of the TEX_PAL font
 *  instead; its legend is in def\it-it\MSG_MESS.H. The control codes are the same.
 *
 *  Control codes, as written in the comments
 *    {nl}          0xFC     new line
 *    {page}        0xFD 00  wait for the confirm key, then start a new page
 *    {page_n}      0xFD n   start a new page by itself after n frames
 *    {end}         0xFE 00  end of message; the confirm key closes it
 *    {end_n}       0xFE n   end of message that closes by itself after n frames
 *    {item}        0xF8 00  name of the current item ({item 0xnn}: that item)
 *    {rgb_n}       0xF9 n   text colour
 *    {spd_n}       0xFA n   typing speed; after {spd_0} the text up to the next {spd_n} appears at once
 *    {brn_0xnn}    0xFB nn  choice prompt; the low nibble selects the Branch_tbl entry
 *    {F5}          0xF5     no glyph
 *    0xF7 ends an item name.
 *
 *  Strings
 *    In Mess_print strings 0xFE or 0xF7 ends the string, whatever follows.
 *    Japanese strings are marked (Japanese).
 *    Each data comment starts with the offset table entries that point at the string and its byte offset.
 */


// every build holds both message sets: mess_tbl (Japanese text, the same in every locale, held once in ja-jp) and
// mess_u (English text in the en-US, ja-JP and en-GB builds; every locale has its own copy)
#include "DEF\ja-jp\MSG_MESS_JP.H"

#if defined(LOCALE_JA_JP)
#include "DEF\ja-jp\MSG_MESS.H"
#elif defined(LOCALE_EN_US)
#include "DEF\en-us\MSG_MESS.H"
#elif defined(LOCALE_EN_GB)
#include "DEF\en-gb\MSG_MESS.H"
#elif defined(LOCALE_FR_FR)
#include "DEF\fr-fr\MSG_MESS.H"
#elif defined(LOCALE_DE_DE)
#include "DEF\de-de\MSG_MESS.H"
#elif defined(LOCALE_IT_IT)
#include "DEF\it-it\MSG_MESS.H"
#elif defined(LOCALE_ES_ES)
#include "DEF\es-es\MSG_MESS.H"
#else
#error missing MSG_MESS.H for this locale
#endif

#endif      // _MSG_MESS_H_
