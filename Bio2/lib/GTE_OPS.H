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

#define gte_SetRotTransMatrix(m)        { gte_SetRotMatrix(m); gte_SetTransMatrix(m); }    // loads the rotation, then the translation of m
#define gte_ScaleSv12(w, v)             { gte_lddp(w); gte_ldsv(v); gte_gpf12(); }         // accumulator = v (SVECTOR) * w >> 12
#define gte_ScaleLv12(w, v)             { gte_lddp(w); gte_ldlvl(v); gte_gpf12(); }        // accumulator = v (long vector) * w >> 12
#define gte_AddScaleSv12(w, v)          { gte_lddp(w); gte_ldsv(v); gte_gpl12(); }         // accumulator += v (SVECTOR) * w >> 12
#define gte_RtpsSxy(v, sxy)             { gte_ldv0(v); gte_rtps(); gte_stsxy(sxy); }       // transforms one vertex and stores its screen point
#define gte_RtptSxy3(v0, v1, v2, sxy0, sxy1, sxy2)  { gte_ldv3(v0, v1, v2); gte_rtpt(); gte_stsxy3(sxy0, sxy1, sxy2); }  // transforms three vertices and stores their screen points

#define gte_CompMatrixStaged(m0, src, dst, tr, pSrc, pDst1, pDst2, v)   \
{                                                                       \
    gte_SetRotTransMatrix(m0);                                          \
    gte_ldclmv(src);                                                    \
    gte_rtir();                                                         \
    pSrc = (VOID*)((UCHAR*)(src) + 2);                                  \
    pDst1 = (VOID*)((UCHAR*)(dst) + 2);                                 \
    gte_stclmv(dst);                                                    \
    gte_ldclmv(pSrc);                                                   \
    gte_rtir();                                                         \
    pSrc = (VOID*)((UCHAR*)(src) + 4);                                  \
    pDst2 = (VOID*)((UCHAR*)(dst) + 4);                                 \
    gte_stclmv(pDst1);                                                  \
    gte_ldclmv(pSrc);                                                   \
    gte_rtir();                                                         \
    v = (VECTOR*)(tr);                                                  \
    gte_stclmv(pDst2);                                                  \
    gte_ldlv0(v);                                                       \
    gte_rt();                                                           \
    v = (VECTOR*)(dst)->t;                                              \
    gte_stlvnl(v);                                                      \
}   // dst = m0 x src, tr taken through m0 into dst->t; pSrc, pDst1, pDst2, v are caller temporaries set between the GTE calls

#endif      // GTE_OPS_H
