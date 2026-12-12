/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\lib\GTE_OPS.H
 */

#ifndef GTE_OPS_H
#define GTE_OPS_H

#define gte_ldIR0(r0) __asm__ volatile ( \
    "mtc2   %0, $8"                      \
    :                                    \
    : "r"(r0) )   // mtc2 r0 into GTE data register 8 (IR0); the SDK has no macro

#define Gte_rtps_cop2()   __asm__ volatile ("cop2 0x0180001")   // RTPS: perspective transform, one vertex; the cop2 commands omit the INLINE_C.H nop padding
#define Gte_rtpt_cop2()   __asm__ volatile ("cop2 0x0280030")   // RTPT: perspective transform, three vertices
#define Gte_gpf12_cop2()  __asm__ volatile ("cop2 0x198003D")   // GPF: IR1-3 * IR0 >> 12
#define Gte_gpl12_cop2()  __asm__ volatile ("cop2 0x1A8003E")   // GPL: MAC1-3 + IR1-3 * IR0 >> 12

#endif      // GTE_OPS_H
