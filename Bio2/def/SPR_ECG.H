/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\def\SPR_ECG.H
 */

#ifndef _SPR_ECG_H_
#define _SPR_ECG_H_

// per trace type: r, g, b, then the amount each drops per trailing segment
UCHAR Ecg_col_tbl[5][6] =
{
    { 0x20, 0xFF, 0x20, 0x01, 0x08, 0x01 }, // 0 //
    { 0xFF, 0xFF, 0x20, 0x08, 0x08, 0x01 }, // 1 //
    { 0xFF, 0x80, 0x20, 0x08, 0x04, 0x01 }, // 2 //
    { 0xFF, 0x20, 0x20, 0x08, 0x01, 0x01 }, // 3 //
    { 0xFF, 0x20, 0xFF, 0x08, 0x01, 0x08 } // 4 //
};

// ECG trace tables, indexed by trace type
ECG_POINT* Ecg_line_tbl[5] =
{
    Ecg_normal_tbl, // 0 //
    Ecg_caution0_tbl, // 1 //
    Ecg_caution1_tbl, // 2 //
    Ecg_danger_tbl, // 3 //
    Ecg_poison_tbl // 4 //
};

// ECG panel texture rects (u, v, w, h): row 0 the panel frame, row 1 the condition label (St_disp_ECG
// replaces its u and v)
static UCHAR ECG_char_tbl[2][4] =
{
    {0, 92, 99, 46}, // 0 //
    {0, 0, 46, 11} // 1 //
};

#endif      // _SPR_ECG_H_
