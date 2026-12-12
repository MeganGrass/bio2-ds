/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\msg\MSG_EX_BATTLE.H
 */

#ifndef _MSG_EX_BATTLE_H_
#define _MSG_EX_BATTLE_H_

#if defined(LOCALE_JA_JP)
#include "LOCALE\ja-jp\MSG_EX_BATTLE.H"
#elif defined(LOCALE_EN_US)
#include "LOCALE\en-us\MSG_EX_BATTLE.H"
#elif defined(LOCALE_EN_GB)
#include "LOCALE\en-gb\MSG_EX_BATTLE.H"
#elif defined(LOCALE_FR_FR)
#include "LOCALE\fr-fr\MSG_EX_BATTLE.H"
#elif defined(LOCALE_DE_DE)
#include "LOCALE\de-de\MSG_EX_BATTLE.H"
#elif defined(LOCALE_IT_IT)
#include "LOCALE\it-it\MSG_EX_BATTLE.H"
#elif defined(LOCALE_ES_ES)
#include "LOCALE\es-es\MSG_EX_BATTLE.H"
#else
#error missing MSG_EX_BATTLE.H for this locale
#endif

#define ExBattleMessage(Msg) (Stage6_msg_ptr_tbl[Msg])   // string Msg: entry Msg of Stage6_msg_ptr_tbl

#endif      // _MSG_EX_BATTLE_H_
