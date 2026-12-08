/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\def\SPR_ECG.H
 */

#ifndef _SPR_ECG_H_
#define _SPR_ECG_H_

// per condition (PL_COND_*): r, g, b, then the amount each drops per trailing segment
UCHAR Ecg_col_tbl[PL_COND_NUM][6] =
{
    { 0x20, 0xFF, 0x20, 0x01, 0x08, 0x01 }, // PL_COND_FINE //
    { 0xFF, 0xFF, 0x20, 0x08, 0x08, 0x01 }, // PL_COND_CAUTION0 //
    { 0xFF, 0x80, 0x20, 0x08, 0x04, 0x01 }, // PL_COND_CAUTION1 //
    { 0xFF, 0x20, 0x20, 0x08, 0x01, 0x01 }, // PL_COND_DANGER //
    { 0xFF, 0x20, 0xFF, 0x08, 0x01, 0x08 } // PL_COND_POISON //
};

// ECG trace tables, indexed by condition (PL_COND_*)
ECG_POINT* Ecg_line_tbl[PL_COND_NUM] =
{
    Ecg_normal_tbl, // PL_COND_FINE //
    Ecg_caution0_tbl, // PL_COND_CAUTION0 //
    Ecg_caution1_tbl, // PL_COND_CAUTION1 //
    Ecg_danger_tbl, // PL_COND_DANGER //
    Ecg_poison_tbl // PL_COND_POISON //
};

// ECG panel texture rects (u, v, w, h): row 0 the panel frame, row 1 the condition label (St_disp_ECG
// replaces its u and v)
static UCHAR ECG_char_tbl[2][4] =
{
    {0, 92, 99, 46}, // 0 //
    {0, 0, 46, 11} // 1 //
};

#endif      // _SPR_ECG_H_
