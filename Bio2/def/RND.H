/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\def\RND.H
 */

#include "TYPES.H"
#include "EM_SUB.H"

// Rnd() is masked to 0..255 and declared UCHAR (EM_SUB.H); some callers divide its
// result with a signed multiply-high sequence, so those calls go through
// Rnd_s32() (Rnd seen as LONG-returning). Others need it zero-extended
// through an unsigned-returning type instead, via Rnd_u32() (ULONG-returning).
#define Rnd_s32() (((LONG (*)(VOID))Rnd)())
#define Rnd_u32() (((ULONG (*)(VOID))Rnd)())
