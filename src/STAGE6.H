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

#include "TYPES.H"

/*
    points the BS size, checksum and XA sector tables at stage 6's data and stores Ex_Battle_main in
    pEx_battle (Extreme Battle), then ends the task
 */
VOID Stage6(VOID);

#endif      // STAGE6_H
