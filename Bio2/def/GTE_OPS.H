/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\def\GTE_OPS.H
 */

#ifndef GTE_OPS_H
#define GTE_OPS_H

#include "TYPES.H"

/*
    The SDK (PSYQ.H -> LIBGTE.H, INLINE_C.H, GTEMAC.H) provides every gte_
    macro the project uses except gte_ldIR0, which loads GTE data register 8
    (IR0) from a CPU register. mtc2 writes the CPU register into GTE data
    register 8; the SDK has no macro for this, so it is written out here.
 */
#define gte_ldIR0(r0) __asm__ volatile ( \
    "mtc2   %0, $8"                      \
    :                                    \
    : "r"(r0) )

// GTE commands issued as the real cop2 words with no nop padding (the INLINE_C.H macros add nops or leave a placeholder word)
#define Gte_rtps_cop2()   __asm__ volatile ("cop2 0x0180001")
#define Gte_rtpt_cop2()   __asm__ volatile ("cop2 0x0280030")
#define Gte_rtv0tr_cop2() __asm__ volatile ("cop2 0x0480012")
#define Gte_avsz3_cop2()  __asm__ volatile ("cop2 0x158002D")
#define Gte_avsz4_cop2()  __asm__ volatile ("cop2 0x168002E")
#define Gte_gpf12_cop2()  __asm__ volatile ("cop2 0x198003D")
#define Gte_gpl12_cop2()  __asm__ volatile ("cop2 0x1A8003E")

#endif // GTE_OPS_H
