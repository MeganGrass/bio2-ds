/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLES-00972 (Leon), SLES-10972 (Claire)
 *
 *  D:\Bio2\def\en-gb\MSG_BRANCH_TBL.H
 */

#ifndef _MSG_BRANCH_TBL_EN_GB_H_
#define _MSG_BRANCH_TBL_EN_GB_H_

#include "MOJIDISP.H"

// choice prompt layouts, row = branch number (BRANCH_NO_MASK); used unless SYS_WESTERN_VER is set and SYS_JAPAN_VER is clear
BRANCH_TBL Branch_tbl[7] =
{
    { 2, 0xBC, 0x46, 0, 0x0000 },   // 0 //
    { 3, 0x92, 0x2A, 0, 0x0002 },   // 1 //
    { 6, 0x84, 0x1C, 0, 0x0005 },   // 2 //
    { 2, 0xCA, 0x2A, 0, 0x000B },   // 3 //
    { 3, 0x84, 0x2A, 0, 0x000D },   // 4 //
    { 3, 0x5A, 0x46, 0, 0x0010 },   // 5 //
    { 2, 0x5A, 0x62, 0, 0x0013 }    // 6 //
};

// alternate layouts, used when SYS_WESTERN_VER is set and SYS_JAPAN_VER is clear
BRANCH_TBL Branch_u_tbl[7] =
{
    { 2, 0xD2, 0x32, 0, 0x0000 },   // 0 //
    { 3, 0x7E, 0x46, 0, 0x0002 },   // 1 //
    { 6, 0x84, 0x1C, 0, 0x0005 },   // 2 //
    { 2, 0xC4, 0x2A, 0, 0x000B },   // 3 //
    { 3, 0x5A, 0x46, 0, 0x000D },   // 4 //
    { 3, 0x70, 0x38, 0, 0x0010 },   // 5 //
    { 2, 0x30, 0x90, 0, 0x0013 }    // 6 //
};

#endif      // _MSG_BRANCH_TBL_EN_GB_H_
