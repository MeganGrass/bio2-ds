/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\msg\MSG_MESS.H
 */

#ifndef _MSG_MESS_H_
#define _MSG_MESS_H_

/*
 *  Message encoding legend (the other MSG_*.H headers refer to it).
 *  Glyph codes (TEX_TIM font sheet)
 *    0x00-0xED   one-byte glyph: 0x00 space, 0x01 '.', 0x0C-0x15 '0'-'9', 0x1D-0x36 'A'-'Z',
 *                0x3D-0x56 'a'-'z' (ASCII code - 0x24), 0x57 and up kana and symbols
 *    0xEE n      two-byte glyph, glyph 234 + n of the same sheet
 *    0xEF n, 0xF0 n   two-byte glyph on the second page (ST1_FONT_TIM onward), mostly kanji
 *  The comments give the second-page glyph that reads in the sentence (it differs between stage fonts).
 *  it-IT, de-DE, fr-FR and es-ES use the TEX_PAL font glyph codes (legend in locale\it-it\MSG_MESS.H).
 *
 *  Control codes (same in all locales)
 *    {nl} 0xFC new line;  {F5} 0xF5 no glyph
 *    {page} 0xFD 00  wait for the confirm key, then new page;  {page_n} 0xFD n  new page after n frames
 *    {end} 0xFE 00  end of message, confirm key closes it;  {end_n} 0xFE n  closes itself after n frames
 *    {item} 0xF8 00  name of the current item ({item 0xnn}: that item);  0xF7 ends an item name
 *    {rgb_n} 0xF9 n  text colour
 *    {spd_n} 0xFA n  typing speed; after {spd_0} text up to the next {spd_n} appears at once
 *    {brn_0xnn} 0xFB nn  choice prompt; low nibble selects the Branch_tbl entry
 *
 *  Mess_print strings end at 0xFE or 0xF7. Japanese strings are marked (Japanese).
 *  Each data comment gives the offset table entries pointing at the string and its byte offset.
 */

// every build holds both message sets: mess_tbl (Japanese text, the same in every locale, held once in ja-jp) and
// mess_u (English text in the en-US, ja-JP and en-GB builds; every locale has its own copy)
#include "LOCALE\ja-jp\MSG_MESS_JP.H"

#if defined(LOCALE_JA_JP)
#include "LOCALE\ja-jp\MSG_MESS.H"
#elif defined(LOCALE_EN_US)
#include "LOCALE\en-us\MSG_MESS.H"
#elif defined(LOCALE_EN_GB)
#include "LOCALE\en-gb\MSG_MESS.H"
#elif defined(LOCALE_FR_FR)
#include "LOCALE\fr-fr\MSG_MESS.H"
#elif defined(LOCALE_DE_DE)
#include "LOCALE\de-de\MSG_MESS.H"
#elif defined(LOCALE_IT_IT)
#include "LOCALE\it-it\MSG_MESS.H"
#elif defined(LOCALE_ES_ES)
#include "LOCALE\es-es\MSG_MESS.H"
#else
#error missing MSG_MESS.H for this locale
#endif

#define MainMessage(Msg) (&mess_u_data[mess_u_ofs[Msg]])   // address of string Msg in mess_u_data; Msg indexes mess_u_ofs
#define MainMessageJP(Msg) (&mess_tbl_data[mess_tbl_ofs[Msg]])   // address of string Msg in mess_tbl_data; Msg indexes mess_tbl_ofs

#endif      // _MSG_MESS_H_
