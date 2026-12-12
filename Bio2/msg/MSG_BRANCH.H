/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\msg\MSG_BRANCH.H
 */

#ifndef _MSG_BRANCH_H_
#define _MSG_BRANCH_H_

#if defined(LOCALE_JA_JP)
#include "LOCALE\ja-jp\MSG_BRANCH.H"
#elif defined(LOCALE_EN_US)
#include "LOCALE\en-us\MSG_BRANCH.H"
#elif defined(LOCALE_EN_GB)
#include "LOCALE\en-gb\MSG_BRANCH.H"
#elif defined(LOCALE_FR_FR)
#include "LOCALE\fr-fr\MSG_BRANCH.H"
#elif defined(LOCALE_DE_DE)
#include "LOCALE\de-de\MSG_BRANCH.H"
#elif defined(LOCALE_IT_IT)
#include "LOCALE\it-it\MSG_BRANCH.H"
#elif defined(LOCALE_ES_ES)
#include "LOCALE\es-es\MSG_BRANCH.H"
#else
#error missing MSG_BRANCH.H for this locale
#endif

#define BranchMessage(Msg) (&branch_data[branch_ofs[Msg]])   // address of string Msg in branch_data; Msg is an index into branch_ofs

#endif      // _MSG_BRANCH_H_
