/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\def\FPOS_MAP.H
 */

#ifndef _FPOS_MAP_H_
#define _FPOS_MAP_H_

// every locale has its own copy of the table; the MAPS.PIX of the it-IT, de-DE, fr-FR and es-ES builds has other checksums
#if defined(LOCALE_JA_JP)
#include "DEF\ja-jp\FPOS_MAP.H"
#elif defined(LOCALE_EN_US)
#include "DEF\en-us\FPOS_MAP.H"
#elif defined(LOCALE_EN_GB)
#include "DEF\en-gb\FPOS_MAP.H"
#elif defined(LOCALE_FR_FR)
#include "DEF\fr-fr\FPOS_MAP.H"
#elif defined(LOCALE_DE_DE)
#include "DEF\de-de\FPOS_MAP.H"
#elif defined(LOCALE_IT_IT)
#include "DEF\it-it\FPOS_MAP.H"
#elif defined(LOCALE_ES_ES)
#include "DEF\es-es\FPOS_MAP.H"
#else
#error missing FPOS_MAP.H for this locale
#endif

#endif      // _FPOS_MAP_H_
