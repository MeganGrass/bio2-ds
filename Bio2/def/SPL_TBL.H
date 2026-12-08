/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\def\SPL_TBL.H
 */

#ifndef SPL_TBL_H
#define SPL_TBL_H
#include "DEF\TYPES.H"

// included by DIEDEMO.C, EM10.C, OMA.C, PLAYER.C, SCA.C, SCE1.C, SCE2.C, SPL.C, SPL_AUTO.C, SPL_SCE.C,
// SPL_SP.C, and TITLE.C. The tables are static, so every including file gets its own copy in its .data,
// placed by where the include sits: Subpl_walk, Subpl_back, Subpl_dir, Subpl_ato, Subpl_run (UCHAR[32][2]
// each) and Em4a_zobiparts_tbl (UCHAR[7][2]) sit back to back in that order, word-aligned after the last
// one. A file that does not use every table still carries the whole copy, so each definition is marked
// __attribute__ ((unused)) to keep -Wall quiet about the ones it skips.

// Subpl_walk: forward-walk {speed, turn step} pairs. the row is the enemy Id + 0x10 for Id < 0x10,
// else Id - 0x40. column 0 is loaded into Spd_x (SPL_SCE.C), column 1 into Sce_free0 (SCE2.C
// Plc_dest), which the walking routines pass to Goto00 as the turn step
static UCHAR Subpl_walk[32][2] __attribute__ ((unused)) =
{
    { 0x14, 0x10 },   // 0 //
    { 0x46, 0x30 },   // 1 //
    { 0x14, 0x10 },   // 2 //
    { 0x46, 0x30 },   // 3 //
    { 0x3C, 0x30 },   // 4 //
    { 0x32, 0x30 },   // 5 //
    { 0x3C, 0x30 },   // 6 //
    { 0x41, 0x30 },   // 7 //
    { 0x3C, 0x30 },   // 8 //
    { 0x41, 0x30 },   // 9 //
    { 0x1E, 0x10 },   // 10 //
    { 0x00, 0x00 },   // 11 //
    { 0x00, 0x00 },   // 12 //
    { 0x00, 0x00 },   // 13 //
    { 0x00, 0x00 },   // 14 //
    { 0x32, 0x30 },   // 15 //
    { 0x4B, 0x30 },   // 16 //
    { 0x46, 0x30 },   // 17 //
    { 0x4B, 0x30 },   // 18 //
    { 0x46, 0x30 },   // 19 //
    { 0x4B, 0x30 },   // 20 //
    { 0x46, 0x30 },   // 21 //
    { 0x4B, 0x30 },   // 22 //
    { 0x46, 0x30 },   // 23 //
    { 0x4B, 0x30 },   // 24 //
    { 0x46, 0x30 },   // 25 //
    { 0x4B, 0x30 },   // 26 //
    { 0x4B, 0x30 },   // 27 //
    { 0x4B, 0x30 },   // 28 //
    { 0x4B, 0x30 },   // 29 //
    { 0x46, 0x30 },   // 30 //
    { 0x32, 0x30 },   // 31 //
};

// Subpl_back: backward-walk {speed, turn step} pairs, same indexing as Subpl_walk
static UCHAR Subpl_back[32][2] __attribute__ ((unused)) =
{
    { 0x19, 0x10 },   // 0 //
    { 0x37, 0x30 },   // 1 //
    { 0x19, 0x10 },   // 2 //
    { 0x37, 0x30 },   // 3 //
    { 0x37, 0x30 },   // 4 //
    { 0x23, 0x30 },   // 5 //
    { 0x37, 0x30 },   // 6 //
    { 0x37, 0x30 },   // 7 //
    { 0x37, 0x30 },   // 8 //
    { 0x37, 0x30 },   // 9 //
    { 0x19, 0x10 },   // 10 //
    { 0x00, 0x00 },   // 11 //
    { 0x00, 0x00 },   // 12 //
    { 0x00, 0x00 },   // 13 //
    { 0x00, 0x00 },   // 14 //
    { 0x23, 0x30 },   // 15 //
    { 0x46, 0x30 },   // 16 //
    { 0x41, 0x30 },   // 17 //
    { 0x46, 0x30 },   // 18 //
    { 0x41, 0x30 },   // 19 //
    { 0x46, 0x30 },   // 20 //
    { 0x41, 0x30 },   // 21 //
    { 0x46, 0x30 },   // 22 //
    { 0x41, 0x30 },   // 23 //
    { 0x46, 0x30 },   // 24 //
    { 0x41, 0x30 },   // 25 //
    { 0x46, 0x30 },   // 26 //
    { 0x46, 0x30 },   // 27 //
    { 0x46, 0x30 },   // 28 //
    { 0x46, 0x30 },   // 29 //
    { 0x37, 0x30 },   // 30 //
    { 0x23, 0x30 },   // 31 //
};

// Subpl_dir: pairs for Plc_dest mode 9, same indexing as Subpl_walk; only column 1 (turn step) is read
static UCHAR Subpl_dir[32][2] __attribute__ ((unused)) =
{
    { 0x00, 0x20 },   // 0 //
    { 0x00, 0x58 },   // 1 //
    { 0x00, 0x20 },   // 2 //
    { 0x00, 0x58 },   // 3 //
    { 0x00, 0x58 },   // 4 //
    { 0x00, 0x50 },   // 5 //
    { 0x00, 0x58 },   // 6 //
    { 0x00, 0x58 },   // 7 //
    { 0x00, 0x58 },   // 8 //
    { 0x00, 0x58 },   // 9 //
    { 0x00, 0x20 },   // 10 //
    { 0x00, 0x00 },   // 11 //
    { 0x00, 0x00 },   // 12 //
    { 0x00, 0x00 },   // 13 //
    { 0x00, 0x00 },   // 14 //
    { 0x00, 0x50 },   // 15 //
    { 0x00, 0x60 },   // 16 //
    { 0x00, 0x60 },   // 17 //
    { 0x00, 0x60 },   // 18 //
    { 0x00, 0x60 },   // 19 //
    { 0x00, 0x60 },   // 20 //
    { 0x00, 0x60 },   // 21 //
    { 0x00, 0x60 },   // 22 //
    { 0x00, 0x60 },   // 23 //
    { 0x00, 0x60 },   // 24 //
    { 0x00, 0x60 },   // 25 //
    { 0x00, 0x60 },   // 26 //
    { 0x00, 0x60 },   // 27 //
    { 0x00, 0x60 },   // 28 //
    { 0x00, 0x60 },   // 29 //
    { 0x00, 0x58 },   // 30 //
    { 0x00, 0x50 },   // 31 //
};

// Subpl_ato: slow-backward (DEST_SBACK) {speed, turn step} pairs, same indexing as Subpl_walk
static UCHAR Subpl_ato[32][2] __attribute__ ((unused)) =
{
    { 0x0A, 0x08 },   // 0 //
    { 0x2D, 0x30 },   // 1 //
    { 0x0A, 0x08 },   // 2 //
    { 0x2D, 0x30 },   // 3 //
    { 0x28, 0x30 },   // 4 //
    { 0x1E, 0x28 },   // 5 //
    { 0x28, 0x30 },   // 6 //
    { 0x28, 0x28 },   // 7 //
    { 0x28, 0x28 },   // 8 //
    { 0x28, 0x28 },   // 9 //
    { 0x0A, 0x08 },   // 10 //
    { 0x00, 0x00 },   // 11 //
    { 0x00, 0x00 },   // 12 //
    { 0x00, 0x00 },   // 13 //
    { 0x00, 0x00 },   // 14 //
    { 0x1E, 0x28 },   // 15 //
    { 0x28, 0x30 },   // 16 //
    { 0x2D, 0x30 },   // 17 //
    { 0x28, 0x30 },   // 18 //
    { 0x2D, 0x30 },   // 19 //
    { 0x28, 0x30 },   // 20 //
    { 0x2D, 0x30 },   // 21 //
    { 0x28, 0x30 },   // 22 //
    { 0x2D, 0x30 },   // 23 //
    { 0x28, 0x30 },   // 24 //
    { 0x2D, 0x30 },   // 25 //
    { 0x28, 0x30 },   // 26 //
    { 0x28, 0x30 },   // 27 //
    { 0x28, 0x30 },   // 28 //
    { 0x28, 0x30 },   // 29 //
    { 0x2D, 0x30 },   // 30 //
    { 0x1E, 0x28 },   // 31 //
};

// Subpl_run: run {speed, turn step} pairs, same indexing as Subpl_walk
static UCHAR Subpl_run[32][2] __attribute__ ((unused)) =
{
    { 0x1E, 0x1E },   // 0 //
    { 0xDC, 0x48 },   // 1 //
    { 0x1E, 0x1E },   // 2 //
    { 0xDC, 0x48 },   // 3 //
    { 0xBE, 0x48 },   // 4 //
    { 0x78, 0x40 },   // 5 //
    { 0xBE, 0x48 },   // 6 //
    { 0xAA, 0x48 },   // 7 //
    { 0xA0, 0x3C },   // 8 //
    { 0xAA, 0x48 },   // 9 //
    { 0x1E, 0x1E },   // 10 //
    { 0x00, 0x00 },   // 11 //
    { 0x00, 0x00 },   // 12 //
    { 0x00, 0x00 },   // 13 //
    { 0x00, 0x00 },   // 14 //
    { 0x78, 0x40 },   // 15 //
    { 0xC8, 0x48 },   // 16 //
    { 0xD2, 0x48 },   // 17 //
    { 0xC8, 0x48 },   // 18 //
    { 0xD2, 0x48 },   // 19 //
    { 0xC8, 0x48 },   // 20 //
    { 0xD2, 0x48 },   // 21 //
    { 0xC8, 0x48 },   // 22 //
    { 0xD2, 0x48 },   // 23 //
    { 0xC8, 0x48 },   // 24 //
    { 0xD2, 0x48 },   // 25 //
    { 0xC8, 0x48 },   // 26 //
    { 0xC8, 0x48 },   // 27 //
    { 0xC8, 0x48 },   // 28 //
    { 0xC8, 0x48 },   // 29 //
    { 0xDC, 0x48 },   // 30 //
    { 0x78, 0x40 },   // 31 //
};

// Em4a_zobiparts_tbl: pairs of pSin_parts_ptr indices {part, partner} for Id 0x4A; SPL.C copies or swaps
// the partner's model pointers into the first part
static UCHAR Em4a_zobiparts_tbl[7][2] __attribute__ ((unused)) =
{
    { 0x08, 0x11 },   // 0 //
    { 0x0C, 0x12 },   // 1 //
    { 0x0D, 0x0F },   // 2 //
    { 0x0E, 0x13 },   // 3 //
    { 0x09, 0x14 },   // 4 //
    { 0x0A, 0x15 },   // 5 //
    { 0x0B, 0x16 },   // 6 //
};

#endif // SPL_TBL_H
