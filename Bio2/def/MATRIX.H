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

// LIBGS unit matrix; defined here so PSYLINK does not pull GS_123 from LIBGS.LIB
MATRIX GsIDMATRIX =
{
    { { 4096, 0, 0 }, { 0, 4096, 0 }, { 0, 0, 4096 } },
    { 0, 0, 0 }
};

MATRIX LIGHTMATRIX =
{
    { { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 } },
    { 0, 0, 0 }
};

MATRIX COLORMATRIX =
{
    { { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 } },
    { 0, 0, 0 }
};

#endif      // _MATRIX_H_
