/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\memo\MEMO_DATA.H
 */

#ifndef _MEMO_DATA_H_
#define _MEMO_DATA_H_

#if defined(LOCALE_JA_JP)
#include "LOCALE\ja-jp\MEMO_DATA.H"
#elif defined(LOCALE_EN_US)
#include "LOCALE\en-us\MEMO_DATA.H"
#elif defined(LOCALE_EN_GB)
#include "LOCALE\en-gb\MEMO_DATA.H"
#elif defined(LOCALE_FR_FR)
#include "LOCALE\fr-fr\MEMO_DATA.H"
#elif defined(LOCALE_DE_DE)
#include "LOCALE\de-de\MEMO_DATA.H"
#elif defined(LOCALE_IT_IT)
#include "LOCALE\it-it\MEMO_DATA.H"
#elif defined(LOCALE_ES_ES)
#include "LOCALE\es-es\MEMO_DATA.H"
#else
#error missing MEMO_DATA.H for this locale
#endif

#endif      // _MEMO_DATA_H_
