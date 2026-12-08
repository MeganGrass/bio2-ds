/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\def\MOVIE_TBL.H
 */

#ifndef _MOVIE_TBL_H_
#define _MOVIE_TBL_H_

#include "DEF\REGION_PAL.H"

// The movie tables are NTSC unless REGION_PAL is set (Bio2\def\REGION_PAL.H, PAL regions only). The it-IT, de-DE,
// fr-FR and es-ES files hold both: the table of the retail European discs of the language for REGION_PAL, and for
// the NTSC movies the table of en-us with the captions of the language. The en-GB file has the table of the original
// UK discs for REGION_PAL (those discs have no captions) and the NTSC table of en-us otherwise. The PAL locales add
// the Virgin logo movie, which the NTSC tables of en-us and ja-jp do not have, in rows 18 and 19.

#if defined(LOCALE_JA_JP)
#include "DEF\ja-jp\MOVIE_TBL.H"
#elif defined(LOCALE_EN_US)
#include "DEF\en-us\MOVIE_TBL.H"
#elif defined(LOCALE_EN_GB)
#include "DEF\en-gb\MOVIE_TBL.H"
#elif defined(LOCALE_FR_FR)
#include "DEF\fr-fr\MOVIE_TBL.H"
#elif defined(LOCALE_DE_DE)
#include "DEF\de-de\MOVIE_TBL.H"
#elif defined(LOCALE_IT_IT)
#include "DEF\it-it\MOVIE_TBL.H"
#elif defined(LOCALE_ES_ES)
#include "DEF\es-es\MOVIE_TBL.H"
#else
#error missing MOVIE_TBL.H for this locale
#endif

#endif      // _MOVIE_TBL_H_
