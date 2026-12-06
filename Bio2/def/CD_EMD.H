/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\def\CD_EMD.H
 */

#ifndef _CD_EMD_H_
#define _CD_EMD_H_

#ifdef LOCALE_JA_JP
#ifdef DISC2
#include "DEF\ja-jp\CLAIRE\CD_EMD.H"
#else
#include "DEF\ja-jp\LEON\CD_EMD.H"
#endif
#else
#ifdef DISC2
#include "DEF\en-us\CLAIRE\CD_EMD.H"
#else
#include "DEF\en-us\LEON\CD_EMD.H"
#endif
#endif

#endif      // _CD_EMD_H_
