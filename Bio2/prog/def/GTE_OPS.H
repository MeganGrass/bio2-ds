/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\def\GTE_OPS.H
 */

#ifndef GTE_OPS_H
#define GTE_OPS_H

#include "TYPES.H"

#if defined(_MSC_VER)
/*
    Visual Studio parses sources with MSVC, which has no __asm__ keyword, so the
    SDK's GCC inline-asm gte_ macros are invisible to IntelliSense. These no-op
    stubs only keep IntelliSense quiet. The real build uses CCPSX (Makefile).
 */
#undef gte_ldIR0
#define gte_ldIR0(...) ((VOID)0)

#undef gte_ApplyRotMatrix
#define gte_ApplyRotMatrix(...) ((VOID)0)
#undef gte_ReadRotMatrix
#define gte_ReadRotMatrix(...) ((VOID)0)
#undef gte_SetBackColor
#define gte_SetBackColor(...) ((VOID)0)
#undef gte_SetColorMatrix
#define gte_SetColorMatrix(...) ((VOID)0)
#undef gte_SetLightMatrix
#define gte_SetLightMatrix(...) ((VOID)0)
#undef gte_SetRotMatrix
#define gte_SetRotMatrix(...) ((VOID)0)
#undef gte_SetTransMatrix
#define gte_SetTransMatrix(...) ((VOID)0)
#undef gte_avsz3
#define gte_avsz3(...) ((VOID)0)
#undef gte_avsz3_b
#define gte_avsz3_b(...) ((VOID)0)
#undef gte_avsz4
#define gte_avsz4(...) ((VOID)0)
#undef gte_avsz4_b
#define gte_avsz4_b(...) ((VOID)0)
#undef gte_gpf12
#define gte_gpf12(...) ((VOID)0)
#undef gte_gpf12_b
#define gte_gpf12_b(...) ((VOID)0)
#undef gte_gpl12
#define gte_gpl12(...) ((VOID)0)
#undef gte_gpl12_b
#define gte_gpl12_b(...) ((VOID)0)
#undef gte_ldclmv
#define gte_ldclmv(...) ((VOID)0)
#undef gte_ldlv0
#define gte_ldlv0(...) ((VOID)0)
#undef gte_ldlvl
#define gte_ldlvl(...) ((VOID)0)
#undef gte_ldrgb
#define gte_ldrgb(...) ((VOID)0)
#undef gte_ldsv
#define gte_ldsv(...) ((VOID)0)
#undef gte_ldv0
#define gte_ldv0(...) ((VOID)0)
#undef gte_ldv3
#define gte_ldv3(...) ((VOID)0)
#undef gte_ldv3c
#define gte_ldv3c(...) ((VOID)0)
#undef gte_nccs
#define gte_nccs(...) ((VOID)0)
#undef gte_ncct
#define gte_ncct(...) ((VOID)0)
#undef gte_nclip
#define gte_nclip(...) ((VOID)0)
#undef gte_nclip_b
#define gte_nclip_b(...) ((VOID)0)
#undef gte_rt
#define gte_rt(...) ((VOID)0)
#undef gte_rtir
#define gte_rtir(...) ((VOID)0)
#undef gte_rtps
#define gte_rtps(...) ((VOID)0)
#undef gte_rtps_b
#define gte_rtps_b(...) ((VOID)0)
#undef gte_rtpt
#define gte_rtpt(...) ((VOID)0)
#undef gte_rtpt_b
#define gte_rtpt_b(...) ((VOID)0)
#undef gte_rtv0
#define gte_rtv0(...) ((VOID)0)
#undef gte_rtv0_b
#define gte_rtv0_b(...) ((VOID)0)
#undef gte_rtv0tr
#define gte_rtv0tr(...) ((VOID)0)
#undef gte_stclmv
#define gte_stclmv(...) ((VOID)0)
#undef gte_stlvl
#define gte_stlvl(...) ((VOID)0)
#undef gte_stlvnl
#define gte_stlvnl(...) ((VOID)0)
#undef gte_stopz
#define gte_stopz(...) ((VOID)0)
#undef gte_stotz
#define gte_stotz(...) ((VOID)0)
#undef gte_strgb
#define gte_strgb(...) ((VOID)0)
#undef gte_strgb3_gt3
#define gte_strgb3_gt3(...) ((VOID)0)
#undef gte_stsv
#define gte_stsv(...) ((VOID)0)
#undef gte_stsxy
#define gte_stsxy(...) ((VOID)0)
#undef gte_stsxy3
#define gte_stsxy3(...) ((VOID)0)
#undef gte_stsxy3_gt3
#define gte_stsxy3_gt3(...) ((VOID)0)
#undef gte_stsz
#define gte_stsz(...) ((VOID)0)
#undef gte_stszotz
#define gte_stszotz(...) ((VOID)0)
#else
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
#endif // _MSC_VER

#endif // GTE_OPS_H
