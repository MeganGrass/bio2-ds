/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\msg\MSG_ENDING.H
 */

#ifndef _MSG_ENDING_H_
#define _MSG_ENDING_H_

#if defined(LOCALE_JA_JP)
#include "LOCALE\ja-jp\MSG_ENDING.H"
#elif defined(LOCALE_EN_US)
#include "LOCALE\en-us\MSG_ENDING.H"
#elif defined(LOCALE_EN_GB)
#include "LOCALE\en-gb\MSG_ENDING.H"
#elif defined(LOCALE_FR_FR)
#include "LOCALE\fr-fr\MSG_ENDING.H"
#elif defined(LOCALE_DE_DE)
#include "LOCALE\de-de\MSG_ENDING.H"
#elif defined(LOCALE_IT_IT)
#include "LOCALE\it-it\MSG_ENDING.H"
#elif defined(LOCALE_ES_ES)
#include "LOCALE\es-es\MSG_ENDING.H"
#else
#error missing MSG_ENDING.H for this locale
#endif

#define EndingMessage(Msg) (&Ending_msg_text[Ending_msg_ofs_tbl[Msg]])   // address of string Msg in Ending_msg_text; Msg is an index into Ending_msg_ofs_tbl

#endif      // _MSG_ENDING_H_
