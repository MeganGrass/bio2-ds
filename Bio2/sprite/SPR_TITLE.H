/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\sprite\SPR_TITLE.H
 */

#ifndef _SPR_TITLE_H_
#define _SPR_TITLE_H_

#if defined(LOCALE_JA_JP)
#include "LOCALE\ja-jp\SPR_TITLE.H"
#elif defined(LOCALE_EN_US)
#include "LOCALE\en-us\SPR_TITLE.H"
#elif defined(LOCALE_EN_GB)
#include "LOCALE\en-gb\SPR_TITLE.H"
#elif defined(LOCALE_FR_FR)
#include "LOCALE\fr-fr\SPR_TITLE.H"
#elif defined(LOCALE_DE_DE)
#include "LOCALE\de-de\SPR_TITLE.H"
#elif defined(LOCALE_IT_IT)
#include "LOCALE\it-it\SPR_TITLE.H"
#elif defined(LOCALE_ES_ES)
#include "LOCALE\es-es\SPR_TITLE.H"
#else
#error missing SPR_TITLE.H for this locale
#endif

#endif      // _SPR_TITLE_H_
