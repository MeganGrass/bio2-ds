/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\def\FPOS_FITS.H
 */

#ifndef _FPOS_FITS_H_
#define _FPOS_FITS_H_

#if defined(LOCALE_JA_JP)
#include "DEF\ja-jp\FPOS_FITS.H"
#elif defined(LOCALE_EN_US)
#include "DEF\en-us\FPOS_FITS.H"
#elif defined(LOCALE_EN_GB)
#include "DEF\en-gb\FPOS_FITS.H"
#elif defined(LOCALE_FR_FR)
#include "DEF\fr-fr\FPOS_FITS.H"
#elif defined(LOCALE_DE_DE)
#include "DEF\de-de\FPOS_FITS.H"
#elif defined(LOCALE_IT_IT)
#include "DEF\it-it\FPOS_FITS.H"
#elif defined(LOCALE_ES_ES)
#include "DEF\es-es\FPOS_FITS.H"
#else
#error missing FPOS_FITS.H for this locale
#endif

#endif      // _FPOS_FITS_H_
