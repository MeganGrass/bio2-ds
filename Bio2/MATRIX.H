/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\def\MATRIX.H
 */

#ifndef _MATRIX_H_
#define _MATRIX_H_

// 1.0 in GTE fixed point (12-bit fraction)
#ifndef ONE
#define ONE             4096
#endif

MATRIX GsIDMATRIX =    // identity matrix; defined here so the link does not pull GS_123 from LIBGS.LIB
{
    { { ONE, 0, 0 }, { 0, ONE, 0 }, { 0, 0, ONE } },
    { 0, 0, 0 }
};

MATRIX LIGHTMATRIX =   // light direction matrix, all zero
{
    { { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 } },
    { 0, 0, 0 }
};

MATRIX COLORMATRIX =   // light colour matrix, all zero
{
    { { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 } },
    { 0, 0, 0 }
};

#endif      // _MATRIX_H_
