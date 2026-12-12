/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\msg\MSG_SUB.H
 */

#ifndef _MSG_SUB_H_
#define _MSG_SUB_H_

// mess_sub_data, the Japanese messages, are the same in every locale and held once in ja-jp; the
// locale header that follows has mess_sub_u_data, the messages of the locale
#include "LOCALE\ja-jp\MSG_SUB_JP.H"

#if defined(LOCALE_JA_JP)
#include "LOCALE\ja-jp\MSG_SUB.H"
#elif defined(LOCALE_EN_US)
#include "LOCALE\en-us\MSG_SUB.H"
#elif defined(LOCALE_EN_GB)
#include "LOCALE\en-gb\MSG_SUB.H"
#elif defined(LOCALE_FR_FR)
#include "LOCALE\fr-fr\MSG_SUB.H"
#elif defined(LOCALE_DE_DE)
#include "LOCALE\de-de\MSG_SUB.H"
#elif defined(LOCALE_IT_IT)
#include "LOCALE\it-it\MSG_SUB.H"
#elif defined(LOCALE_ES_ES)
#include "LOCALE\es-es\MSG_SUB.H"
#else
#error missing MSG_SUB.H for this locale
#endif

#define SubMessage(Msg) (&mess_sub_u_data[mess_sub_u_ofs[Msg]])   // address of string Msg in mess_sub_u_data; Msg is an index into mess_sub_u_ofs

#endif      // _MSG_SUB_H_
