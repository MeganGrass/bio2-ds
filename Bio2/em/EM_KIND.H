/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\em\EM_KIND.H
 */

#ifndef _EM_KIND_H_
#define _EM_KIND_H_

#include "EM\EM_ID.H"

// (Id, kind) rows read by Em_kind_search, which tests only row 0 (its loop continues only on an Id of 0xFF); the last row has Id 0xFF
UCHAR Em_kind_tbl[116] =
{
    EMD_10, EMD_10,    // 0 //
    EMD_11, EMD_10,    // 1 //
    EMD_12, EMD_10,    // 2 //
    EMD_13, EMD_10,    // 3 //
    EMD_15, EMD_10,    // 4 //
    EMD_16, EMD_10,    // 5 //
    EMD_17, EMD_10,    // 6 //
    EMD_18, EMD_10,    // 7 //
    EMD_1E, EMD_10,    // 8 //
    EMD_1F, EMD_10,    // 9 //
    EMD_20, EMD_20,    // 10 //
    EMD_21, EMD_21,    // 11 //
    EMD_22, EMD_22,    // 12 //
    EMD_23, EMD_23,    // 13 //
    EMD_25, EMD_25,    // 14 //
    EMD_26, EMD_26,    // 15 //
    EMD_27, EMD_27,    // 16 //
    EMD_28, EMD_28,    // 17 //
    EMD_29, EMD_29,    // 18 //
    EMD_2A, EMD_2A,    // 19 //
    EMD_2B, EMD_2B,    // 20 //
    EMD_2C, EMD_2C,    // 21 //
    EMD_2D, EMD_2D,    // 22 //
    EMD_2E, EMD_2E,    // 23 //
    EMD_2F, EMD_2F,    // 24 //
    EMD_30, EMD_30,    // 25 //
    EMD_31, EMD_31,    // 26 //
    EMD_33, EMD_33,    // 27 //
    EMD_34, EMD_34,    // 28 //
    EMD_36, EMD_36,    // 29 //
    EMD_37, EMD_37,    // 30 //
    EMD_39, EMD_39,    // 31 //
    EMD_3A, EMD_3A,    // 32 //
    EMD_3B, EMD_3B,    // 33 //
    EMD_3E, EMD_3E,    // 34 //
    EMD_3F, EMD_3F,    // 35 //
    EMD_40, EMD_40,    // 36 //
    EMD_41, EMD_51,    // 37 //
    EMD_42, EMD_50,    // 38 //
    EMD_43, EMD_51,    // 39 //
    EMD_44, EMD_50,    // 40 //
    EMD_45, EMD_45,    // 41 //
    EMD_46, EMD_50,    // 42 //
    EMD_47, EMD_51,    // 43 //
    EMD_48, EMD_50,    // 44 //
    EMD_49, EMD_51,    // 45 //
    EMD_4A, EMD_10,    // 46 //
    EMD_4B, EMD_51,    // 47 //
    EMD_4F, EMD_45,    // 48 //
    EMD_50, EMD_50,    // 49 //
    EMD_51, EMD_51,    // 50 //
    EMD_54, EMD_50,    // 51 //
    EMD_55, EMD_51,    // 52 //
    EMD_58, EMD_50,    // 53 //
    EMD_59, EMD_51,    // 54 //
    EMD_5A, EMD_50,    // 55 //
    EMD_5B, EMD_51,    // 56 //
    0xFF, 0x00         // 57 //
};

#endif      // _EM_KIND_H_
