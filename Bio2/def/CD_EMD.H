/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\def\CD_EMD.H
 */

#ifndef _CD_EMD_H_
#define _CD_EMD_H_

#if defined(LOCALE_JA_JP)
#ifdef DISC2
#include "DEF\ja-jp\CLAIRE\CD_EMD.H"
#else
#include "DEF\ja-jp\LEON\CD_EMD.H"
#endif
#elif defined(LOCALE_EN_US) || defined(LOCALE_EN_GB) || defined(LOCALE_FR_FR) || defined(LOCALE_DE_DE) || defined(LOCALE_IT_IT) || defined(LOCALE_ES_ES)
// the PAL builds read the enemy archive of the en-us disc
#ifdef DISC2
#include "DEF\en-us\CLAIRE\CD_EMD.H"
#else
#include "DEF\en-us\LEON\CD_EMD.H"
#endif
#else
#error missing CD_EMD.H for this locale
#endif

#endif      // _CD_EMD_H_
