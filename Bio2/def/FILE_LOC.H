/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\def\FILE_LOC.H
 *
 *  note: this file is auto-generated before executable build process
 */

#ifndef _FILE_LOC_H_
#define _FILE_LOC_H_

#if defined(LOCALE_JA_JP)
#ifdef DISC2
#include "DEF\ja-jp\CLAIRE\FILE_LOC.H"
#else
#include "DEF\ja-jp\LEON\FILE_LOC.H"
#endif
#elif defined(LOCALE_EN_US)
#ifdef DISC2
#include "DEF\en-us\CLAIRE\FILE_LOC.H"
#else
#include "DEF\en-us\LEON\FILE_LOC.H"
#endif
#elif defined(LOCALE_EN_GB)
#ifdef DISC2
#include "DEF\en-gb\CLAIRE\FILE_LOC.H"
#else
#include "DEF\en-gb\LEON\FILE_LOC.H"
#endif
#elif defined(LOCALE_FR_FR)
#ifdef DISC2
#include "DEF\fr-fr\CLAIRE\FILE_LOC.H"
#else
#include "DEF\fr-fr\LEON\FILE_LOC.H"
#endif
#elif defined(LOCALE_DE_DE)
#ifdef DISC2
#include "DEF\de-de\CLAIRE\FILE_LOC.H"
#else
#include "DEF\de-de\LEON\FILE_LOC.H"
#endif
#elif defined(LOCALE_IT_IT)
#ifdef DISC2
#include "DEF\it-it\CLAIRE\FILE_LOC.H"
#else
#include "DEF\it-it\LEON\FILE_LOC.H"
#endif
#elif defined(LOCALE_ES_ES)
#ifdef DISC2
#include "DEF\es-es\CLAIRE\FILE_LOC.H"
#else
#include "DEF\es-es\LEON\FILE_LOC.H"
#endif
#else
#error missing FILE_LOC.H for this locale
#endif

#endif      // _FILE_LOC_H_
