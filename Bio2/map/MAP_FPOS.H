/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\map\MAP_FPOS.H
 */

#ifndef _MAP_FPOS_H_
#define _MAP_FPOS_H_

// maps_floc, one copy per locale
#if defined(LOCALE_JA_JP)
#include "LOCALE\ja-jp\MAP_FPOS.H"
#elif defined(LOCALE_EN_US)
#include "LOCALE\en-us\MAP_FPOS.H"
#elif defined(LOCALE_EN_GB)
#include "LOCALE\en-gb\MAP_FPOS.H"
#elif defined(LOCALE_FR_FR)
#include "LOCALE\fr-fr\MAP_FPOS.H"
#elif defined(LOCALE_DE_DE)
#include "LOCALE\de-de\MAP_FPOS.H"
#elif defined(LOCALE_IT_IT)
#include "LOCALE\it-it\MAP_FPOS.H"
#elif defined(LOCALE_ES_ES)
#include "LOCALE\es-es\MAP_FPOS.H"
#else
#error missing MAP_FPOS.H for this locale
#endif

#endif      // _MAP_FPOS_H_
