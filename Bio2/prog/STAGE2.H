/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\STAGE2.H
 */

#ifndef STAGE2_H
#define STAGE2_H

#include "DEF\TYPES.H"

 /*
     stage 2 setup: points the BS size, checksum and XA tables at this
     stage's data, then ends the task
 */
VOID Stage2(VOID);

#endif // STAGE2_H
