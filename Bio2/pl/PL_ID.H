/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\pl\PL_ID.H
 */

#ifndef PL_ID_H
#define PL_ID_H

#define PLD_00     0x00  // Leon
#define PLD_01     0x01  // Claire
#define PLD_02     0x02  // Leon variant
#define PLD_03     0x03  // Claire variant
#define PLD_04     0x04  // Leon variant
#define PLD_05     0x05  // Claire variant
#define PLD_06     0x06  // Leon variant
#define PLD_07     0x07  // Claire variant
#define PLD_08     0x08  // Leon variant
#define PLD_09     0x09  // Claire variant
#define PLD_0A     0x0A  // Leon variant
#define PLD_0B     0x0B  // Chris
#define PLD_0C     0x0C  // Hunk
#define PLD_0D     0x0D  // Tofu
#define PLD_0E     0x0E  // Ada
#define PLD_0F     0x0F  // Sherry
#define PLD_10     0x10  // Extra Battle player

#define PLD_COUNT  0x10  // number of player Ids; Ids from here up are enemies (EM_ID.H)
#define PLD_CLAIRE 0x01  // Id bit 0: marks Claire for Ids below 0x0A

#endif     // PL_ID_H
