/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\def\FILEDATA.H
 */

#ifndef _FILEDATA_H_
#define _FILEDATA_H_

#if defined(LOCALE_JA_JP)
#include "DEF\ja-jp\FILEDATA.H"
#elif defined(LOCALE_EN_US)
#include "DEF\en-us\FILEDATA.H"
#elif defined(LOCALE_EN_GB)
#include "DEF\en-gb\FILEDATA.H"
#elif defined(LOCALE_FR_FR)
#include "DEF\fr-fr\FILEDATA.H"
#elif defined(LOCALE_DE_DE)
#include "DEF\de-de\FILEDATA.H"
#elif defined(LOCALE_IT_IT)
#include "DEF\it-it\FILEDATA.H"
#elif defined(LOCALE_ES_ES)
#include "DEF\es-es\FILEDATA.H"
#else
#error missing FILEDATA.H for this locale
#endif

#endif      // _FILEDATA_H_
