/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\STAGE6.H
 */

#ifndef STAGE6_H
#define STAGE6_H

#include "DEF\TYPES.H"

/*
    stage 6 overlay entry, run each time the stage is loaded: points the BS
    size, checksum and XA tables at stage 6's data as the other stages do,
    and also stores Ex_Battle_main (EX_BATTLE.C) in pEx_battle for Extreme Battle.
 */
VOID Stage6(VOID);

#endif // STAGE6_H
