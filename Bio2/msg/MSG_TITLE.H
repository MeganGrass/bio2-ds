/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\msg\MSG_TITLE.H
 */

#ifndef _MSG_TITLE_H_
#define _MSG_TITLE_H_

#if defined(LOCALE_JA_JP)
#include "LOCALE\ja-jp\MSG_TITLE.H"
#elif defined(LOCALE_EN_US)
#include "LOCALE\en-us\MSG_TITLE.H"
#elif defined(LOCALE_EN_GB)
#include "LOCALE\en-gb\MSG_TITLE.H"
#elif defined(LOCALE_FR_FR)
#include "LOCALE\fr-fr\MSG_TITLE.H"
#elif defined(LOCALE_DE_DE)
#include "LOCALE\de-de\MSG_TITLE.H"
#elif defined(LOCALE_IT_IT)
#include "LOCALE\it-it\MSG_TITLE.H"
#elif defined(LOCALE_ES_ES)
#include "LOCALE\es-es\MSG_TITLE.H"
#else
#error missing MSG_TITLE.H for this locale
#endif

#define OpeningMessage(Msg) (&Open_msg_00[Open_msg_ptr[Msg]])   // address of string Msg in Open_msg_00; Msg is an index into Open_msg_ptr

#endif      // _MSG_TITLE_H_
