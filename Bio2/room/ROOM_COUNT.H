/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\room\ROOM_COUNT.H
 */

#ifndef _ROOM_COUNT_H_
#define _ROOM_COUNT_H_

#include "ROOM\ROOM.H"

// first Bgm_tbl slot of each stage, indexed by Stage_no
UCHAR nroom[8] =
{
    RDT_STAGE1,   // 0 //
    RDT_STAGE2,   // 1 //
    RDT_STAGE3,   // 2 //
    RDT_STAGE4,   // 3 //
    RDT_STAGE5,   // 4 //
    RDT_STAGE6,   // 5 //
    RDT_STAGE7,   // 6 //
    0             // 7 //
};

#endif      // _ROOM_COUNT_H_
