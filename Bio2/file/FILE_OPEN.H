/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\file\FILE_OPEN.H
 */

#ifndef _FILE_OPEN_H_
#define _FILE_OPEN_H_

// TIM file codes: 0-3 mapped on entry, 4 mapped in scene 3, 5 7 8 loaded to OPENING_TEX_BUF, 6 9 to OPENING_SCENE_TIM_BUF
USHORT Opening_cd_no[10] =
{
    OPEN00_TIM,    // 0 //
    OPEN01_TIM,    // 1 //
    OPEN02_TIM,    // 2 //
    OPEN03_TIM,    // 3 //
    OPEN04_TIM,    // 4 //
    OPEN10_TIM,    // 5 //
    OPEN11_TIM,    // 6 //
    OPEN12_TIM,    // 7 //
    OPEN13_TIM,    // 8 //
    OPEN14_TIM     // 9 //
};

#endif      // _FILE_OPEN_H_
