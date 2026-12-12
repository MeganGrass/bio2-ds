/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\movie\MOVIE_TBL.H
 */

#ifndef _MOVIE_TBL_H_
#define _MOVIE_TBL_H_

#include "REGION_PAL.H"

// per-locale movie table; PAL timings when REGION_PAL is set
#if defined(LOCALE_JA_JP)
#include "LOCALE\ja-jp\MOVIE_TBL.H"
#elif defined(LOCALE_EN_US)
#include "LOCALE\en-us\MOVIE_TBL.H"
#elif defined(LOCALE_EN_GB)
#include "LOCALE\en-gb\MOVIE_TBL.H"
#elif defined(LOCALE_FR_FR)
#include "LOCALE\fr-fr\MOVIE_TBL.H"
#elif defined(LOCALE_DE_DE)
#include "LOCALE\de-de\MOVIE_TBL.H"
#elif defined(LOCALE_IT_IT)
#include "LOCALE\it-it\MOVIE_TBL.H"
#elif defined(LOCALE_ES_ES)
#include "LOCALE\es-es\MOVIE_TBL.H"
#else
#error missing MOVIE_TBL.H for this locale
#endif

#endif      // _MOVIE_TBL_H_
