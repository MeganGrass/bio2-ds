/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\msg\MSG_DOOR_EX.H
 */

#ifndef _MSG_DOOR_EX_H_
#define _MSG_DOOR_EX_H_

#if defined(LOCALE_JA_JP)
#include "LOCALE\ja-jp\MSG_DOOR_EX.H"
#elif defined(LOCALE_EN_US)
#include "LOCALE\en-us\MSG_DOOR_EX.H"
#elif defined(LOCALE_EN_GB)
#include "LOCALE\en-gb\MSG_DOOR_EX.H"
#elif defined(LOCALE_FR_FR)
#include "LOCALE\fr-fr\MSG_DOOR_EX.H"
#elif defined(LOCALE_DE_DE)
#include "LOCALE\de-de\MSG_DOOR_EX.H"
#elif defined(LOCALE_IT_IT)
#include "LOCALE\it-it\MSG_DOOR_EX.H"
#elif defined(LOCALE_ES_ES)
#include "LOCALE\es-es\MSG_DOOR_EX.H"
#else
#error missing MSG_DOOR_EX.H for this locale
#endif

#define DoorExMessage(Msg) ((UCHAR*)&Door_ex_mess + Door_ex_mess_ptr[Msg])   // address of string Msg in Door_ex_mess; Msg is an index into Door_ex_mess_ptr

#endif      // _MSG_DOOR_EX_H_
