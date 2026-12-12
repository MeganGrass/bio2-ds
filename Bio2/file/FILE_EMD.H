/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\file\FILE_EMD.H
 */

#ifndef _FILE_EMD_H_
#define _FILE_EMD_H_

#if defined(LOCALE_JA_JP)
#ifdef DISC2
#include "LOCALE\ja-jp\CLAIRE\FILE_EMD.H"
#else
#include "LOCALE\ja-jp\LEON\FILE_EMD.H"
#endif
#elif defined(LOCALE_EN_US) || defined(LOCALE_EN_GB) || defined(LOCALE_FR_FR) || defined(LOCALE_DE_DE) || defined(LOCALE_IT_IT) || defined(LOCALE_ES_ES)
#ifdef DISC2
#include "LOCALE\en-us\CLAIRE\FILE_EMD.H"
#else
#include "LOCALE\en-us\LEON\FILE_EMD.H"
#endif
#else
#error missing FILE_EMD.H for this locale
#endif

#endif      // _FILE_EMD_H_
