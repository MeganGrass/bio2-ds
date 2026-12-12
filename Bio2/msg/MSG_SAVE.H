/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\msg\MSG_SAVE.H
 */

#ifndef _MSG_SAVE_H_
#define _MSG_SAVE_H_

#if defined(LOCALE_JA_JP)
#include "LOCALE\ja-jp\MSG_SAVE.H"
#elif defined(LOCALE_EN_US) || defined(LOCALE_EN_GB) || defined(LOCALE_FR_FR) || defined(LOCALE_DE_DE) || defined(LOCALE_IT_IT) || defined(LOCALE_ES_ES)
// every locale except ja-jp uses the en-us save titles
#include "LOCALE\en-us\MSG_SAVE.H"
#else
#error missing MSG_SAVE.H for this locale
#endif

#endif      // _MSG_SAVE_H_
