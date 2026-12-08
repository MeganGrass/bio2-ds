/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\STAGE1.H
 */

#ifndef STAGE1_H
#define STAGE1_H

#include "DEF\TYPES.H"

 /*
     sets up stage 1: points the BS size, checksum, and XA sector tables at this stage's data, then ends the task
 */
VOID Stage1(VOID);

#endif // STAGE1_H
