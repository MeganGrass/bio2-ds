/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\msg\MSG_NAMELIST.H
 */

#ifndef _MSG_NAMELIST_H_
#define _MSG_NAMELIST_H_

// namelist_data, the Japanese item names, are the same in every locale and held once in ja-jp; the
// locale header that follows has namelist_u_data, the names of the locale
#include "LOCALE\ja-jp\MSG_NAMELIST_JP.H"

#if defined(LOCALE_JA_JP)
#include "LOCALE\ja-jp\MSG_NAMELIST.H"
#elif defined(LOCALE_EN_US)
#include "LOCALE\en-us\MSG_NAMELIST.H"
#elif defined(LOCALE_EN_GB)
#include "LOCALE\en-gb\MSG_NAMELIST.H"
#elif defined(LOCALE_FR_FR)
#include "LOCALE\fr-fr\MSG_NAMELIST.H"
#elif defined(LOCALE_DE_DE)
#include "LOCALE\de-de\MSG_NAMELIST.H"
#elif defined(LOCALE_IT_IT)
#include "LOCALE\it-it\MSG_NAMELIST.H"
#elif defined(LOCALE_ES_ES)
#include "LOCALE\es-es\MSG_NAMELIST.H"
#else
#error missing MSG_NAMELIST.H for this locale
#endif

#define NamelistMessage(Msg) (&namelist_u_data[namelist_u_ofs[Msg]])   // address of string Msg in namelist_u_data; Msg is an index into namelist_u_ofs

#endif      // _MSG_NAMELIST_H_
