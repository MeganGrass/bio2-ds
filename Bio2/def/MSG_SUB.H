/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\def\MSG_SUB.H
 */

#ifndef _MSG_SUB_H_
#define _MSG_SUB_H_

// mess_sub_data, the Japanese messages, are the same in every locale and held once in ja-jp; the
// locale header that follows has mess_sub_u_data, the messages of the locale
#include "DEF\ja-jp\MSG_SUB_JP.H"

#if defined(LOCALE_JA_JP)
#include "DEF\ja-jp\MSG_SUB.H"
#elif defined(LOCALE_EN_US)
#include "DEF\en-us\MSG_SUB.H"
#elif defined(LOCALE_EN_GB)
#include "DEF\en-gb\MSG_SUB.H"
#elif defined(LOCALE_FR_FR)
#include "DEF\fr-fr\MSG_SUB.H"
#elif defined(LOCALE_DE_DE)
#include "DEF\de-de\MSG_SUB.H"
#elif defined(LOCALE_IT_IT)
#include "DEF\it-it\MSG_SUB.H"
#elif defined(LOCALE_ES_ES)
#include "DEF\es-es\MSG_SUB.H"
#else
#error missing MSG_SUB.H for this locale
#endif

#endif      // _MSG_SUB_H_
