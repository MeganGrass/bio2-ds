/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\msg\MSG_PC.H
 */

#ifndef _MSG_PC_H_
#define _MSG_PC_H_

// the it-IT, de-DE, fr-FR and es-ES builds have translated captions of their own; the ja-JP, en-GB and en-US builds
// all use the Japanese ones, which are held once in ja-jp
#if defined(LOCALE_JA_JP)
#include "LOCALE\ja-jp\MSG_PC.H"
#elif defined(LOCALE_EN_US)
#include "LOCALE\ja-jp\MSG_PC.H"
#elif defined(LOCALE_EN_GB)
#include "LOCALE\ja-jp\MSG_PC.H"
#elif defined(LOCALE_FR_FR)
#include "LOCALE\fr-fr\MSG_PC.H"
#elif defined(LOCALE_DE_DE)
#include "LOCALE\de-de\MSG_PC.H"
#elif defined(LOCALE_IT_IT)
#include "LOCALE\it-it\MSG_PC.H"
#elif defined(LOCALE_ES_ES)
#include "LOCALE\es-es\MSG_PC.H"
#else
#error missing MSG_PC.H for this locale
#endif

#define ComputerMessage(Msg) (&pc_mes_data[pc_mes_ofs[Msg]])   // address of string Msg in pc_mes_data; Msg is an index into pc_mes_ofs (MES_*)

#endif      // _MSG_PC_H_
