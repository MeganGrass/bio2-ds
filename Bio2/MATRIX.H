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

#define ANGLE_360   4096                    // one full turn: angles run 0-4095
#define ANGLE_270   (ANGLE_360 * 3 / 4)     // 3072
#define ANGLE_180   (ANGLE_360 / 2)         // 2048
#define ANGLE_90    (ANGLE_360 / 4)         // 1024
#define ANGLE_45    (ANGLE_360 / 8)         // 512
#define ANGLE_MASK  (ANGLE_360 - 1)         // wraps an angle into one turn

#endif      // _MATRIX_H_

// outside the include guard: MAIN.C defines MATRIX_TU_DATA, whatever included this header first
#if defined(MATRIX_TU_DATA) && !defined(_MATRIX_DATA_)
#define _MATRIX_DATA_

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

#endif      // MATRIX_TU_DATA
