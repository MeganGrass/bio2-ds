/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\sprite\SPR_CONFIG.H
 */

#ifndef _SPR_CONFIG_H_
#define _SPR_CONFIG_H_

#if defined(LOCALE_JA_JP)
#include "LOCALE\ja-jp\SPR_CONFIG.H"
#elif defined(LOCALE_EN_US)
#include "LOCALE\en-us\SPR_CONFIG.H"
#elif defined(LOCALE_EN_GB)
#include "LOCALE\en-gb\SPR_CONFIG.H"
#elif defined(LOCALE_FR_FR)
#include "LOCALE\fr-fr\SPR_CONFIG.H"
#elif defined(LOCALE_DE_DE)
#include "LOCALE\de-de\SPR_CONFIG.H"
#elif defined(LOCALE_IT_IT)
#include "LOCALE\it-it\SPR_CONFIG.H"
#elif defined(LOCALE_ES_ES)
#include "LOCALE\es-es\SPR_CONFIG.H"
#else
#error missing SPR_CONFIG.H for this locale
#endif

#endif      // _SPR_CONFIG_H_
