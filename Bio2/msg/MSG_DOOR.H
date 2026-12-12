/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\msg\MSG_DOOR.H
 */

#ifndef _MSG_DOOR_H_
#define _MSG_DOOR_H_

#if defined(LOCALE_JA_JP)
#include "LOCALE\ja-jp\MSG_DOOR.H"
#elif defined(LOCALE_EN_US)
#include "LOCALE\en-us\MSG_DOOR.H"
#elif defined(LOCALE_EN_GB)
#include "LOCALE\en-gb\MSG_DOOR.H"
#elif defined(LOCALE_FR_FR)
#include "LOCALE\fr-fr\MSG_DOOR.H"
#elif defined(LOCALE_DE_DE)
#include "LOCALE\de-de\MSG_DOOR.H"
#elif defined(LOCALE_IT_IT)
#include "LOCALE\it-it\MSG_DOOR.H"
#elif defined(LOCALE_ES_ES)
#include "LOCALE\es-es\MSG_DOOR.H"
#else
#error missing MSG_DOOR.H for this locale
#endif

#define DoorMessage(Msg) (&door_msg[door_msg_ptr[Msg]])   // address of string Msg in door_msg; Msg is an index into door_msg_ptr

#endif      // _MSG_DOOR_H_
