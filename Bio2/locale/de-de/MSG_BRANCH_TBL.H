/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLES-00974 (Leon)
 *
 *  D:\Bio2\def\de-de\MSG_BRANCH_TBL.H
 */

#ifndef _MSG_BRANCH_TBL_DE_DE_H_
#define _MSG_BRANCH_TBL_DE_DE_H_

#include "MOJIDISP.H"

// choice prompt layouts, row = branch number (BRANCH_NO_MASK); used unless SYS_WESTERN_VER is set and SYS_JAPAN_VER is clear
BRANCH_TBL Branch_tbl[7] =
{
    { 2, 0xC2, 0x28, 0, 0x0000 },   // 0 //
    { 3, 0x72, 0x40, 0, 0x0002 },   // 1 //
    { 6, 0x62, 0x20, 0, 0x0005 },   // 2 //
    { 2, 0xAA, 0x38, 0, 0x000B },   // 3 //
    { 3, 0x5A, 0x48, 0, 0x000D },   // 4 //
    { 3, 0x62, 0x38, 0, 0x0010 },   // 5 //
    { 2, 0x4A, 0x98, 0, 0x0013 }    // 6 //
};

// same values, used when SYS_WESTERN_VER is set and SYS_JAPAN_VER is clear
BRANCH_TBL Branch_u_tbl[7] =
{
    { 2, 0xC2, 0x28, 0, 0x0000 },   // 0 //
    { 3, 0x72, 0x40, 0, 0x0002 },   // 1 //
    { 6, 0x62, 0x20, 0, 0x0005 },   // 2 //
    { 2, 0xAA, 0x38, 0, 0x000B },   // 3 //
    { 3, 0x5A, 0x48, 0, 0x000D },   // 4 //
    { 3, 0x62, 0x38, 0, 0x0010 },   // 5 //
    { 2, 0x4A, 0x98, 0, 0x0013 }    // 6 //
};

#endif      // _MSG_BRANCH_TBL_DE_DE_H_
