/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\def\STG8_XA.H
 */

#ifndef _STG8_XA_H_
#define _STG8_XA_H_

// XA file 08 segment table, the Extreme Battle voices: Xa_play uses it for Stage_no 7
USHORT Xa_sector08[3][3] =
{
    { 1, 131, 66 },     // 0 // stage clear (DOOR_EX.C)
    { 1, 0, 131 },      // 1 //
    { 0, 0, 469 }       // 2 // opening briefing (EX_BATTLE.C): the whole of channel 0
};

#endif      // _STG8_XA_H_
