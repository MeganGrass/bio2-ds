/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\def\MSG_BRANCH.H
 */

#ifndef _MSG_BRANCH_H_
#define _MSG_BRANCH_H_

#if defined(LOCALE_JA_JP)
#include "DEF\ja-jp\MSG_BRANCH.H"
#elif defined(LOCALE_EN_US)
#include "DEF\en-us\MSG_BRANCH.H"
#elif defined(LOCALE_EN_GB)
#include "DEF\en-gb\MSG_BRANCH.H"
#elif defined(LOCALE_FR_FR)
#include "DEF\fr-fr\MSG_BRANCH.H"
#elif defined(LOCALE_DE_DE)
#include "DEF\de-de\MSG_BRANCH.H"
#elif defined(LOCALE_IT_IT)
#include "DEF\it-it\MSG_BRANCH.H"
#elif defined(LOCALE_ES_ES)
#include "DEF\es-es\MSG_BRANCH.H"
#else
#error missing MSG_BRANCH.H for this locale
#endif

#endif      // _MSG_BRANCH_H_
