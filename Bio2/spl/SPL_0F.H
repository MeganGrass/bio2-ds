/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\spl\SPL_0F.H
 */

#ifndef _SPL_0F_H_
#define _SPL_0F_H_

// move type routines, indexed by Type & 0xF (unchecked; 11 entries declared)
CODE_PTR Sherry_Move_type[11] =
{
    Sherry_Move_type00,  // 0 //
    Sherry_Move_type01,  // 1 //
    Sherry_Move_type02,  // 2 //
    Sherry_Move_type03,  // 3 //
    Sherry_Move_type04,  // 4 //
    Sherry_Move_type05,  // 5 //
    Sherry_Move_type06,  // 6 //
    Sherry_Move_type07,  // 7 //
    Sherry_Move_type08,  // 8 //
    Sherry_Move_type09,  // 9 //
    Sherry_Move_type0a,  // 10 //
};

// goal-mode bits OR'd into SplFree Flg when the move type changes (12 entries declared)
UCHAR Sherry_St_pos[12] =
{
    0,    // 0 //
    2,    // 1 //
    2,    // 2 //
    0,    // 3 //
    0,    // 4 //
    2,    // 5 //
    2,    // 6 //
    0,    // 7 //
    0,    // 8 //
    2,    // 9 //
    2,    // 10 //
    0,    // 11 //
};

// decision step per Routine_1, move type 0
CODE_PTR Sherry_mv_br_type00[] =
{
    Sherry_mv00_br,  // 0 //
    Sherry_mv01_br,  // 1 //
    Sherry_mv02_br,  // 2 //
    Aida_mv03_br,  // 3 //
    Aida_mv04_br,  // 4 //
    Aida_mv05_br,  // 5 //
    Spl_nop_br,  // 6 //
    Aida_mv07_br,  // 7 //
    Aida_mv08_br,  // 8 //
    Aida_mv09_br,  // 9 //
    Aida_mv0a_br,  // 10 //
    Sherry_mv06,  // 11 //
    Sherry_mv0b_br,  // 12 //
    Aida_mv0c_br,  // 13 //
};

// decision step per Routine_1, move type 1
CODE_PTR Sherry_mv_br_type01[] =
{
    Sherry_mv00_br,  // 0 //
    Sherry_mv01_br,  // 1 //
    Sherry_mv02_br,  // 2 //
    Aida_mv03_br,  // 3 //
    Aida_mv04_br,  // 4 //
    Aida_mv05_br,  // 5 //
    Spl_nop_br,  // 6 //
    Aida_mv07_br,  // 7 //
    Aida_mv08_br,  // 8 //
    Aida_mv09_br,  // 9 //
    Aida_mv0a_br,  // 10 //
    Sherry_mv06,  // 11 //
    Sherry_mv0b_br,  // 12 //
    Aida_mv0c_br,  // 13 //
};

// decision step per Routine_1, move type 2
CODE_PTR Sherry_mv_br_type02[] =
{
    Sherry_mv00_br,  // 0 //
    Sherry_mv01_br,  // 1 //
    Sherry_mv02_br,  // 2 //
    Aida_mv03_br,  // 3 //
    Aida_mv04_br,  // 4 //
    Aida_mv05_br,  // 5 //
    Spl_nop_br,  // 6 //
    Aida_mv07_br,  // 7 //
    Aida_mv08_br,  // 8 //
    Aida_mv09_br,  // 9 //
    Aida_mv0a_br,  // 10 //
    Sherry_mv06,  // 11 //
    Sherry_mv0b_br,  // 12 //
    Aida_mv0c_br,  // 13 //
};

// decision step per Routine_1, move type 3
CODE_PTR Sherry_mv_br_type03[] =
{
    Sherry_mv00_br,  // 0 //
    Sherry_mv01_br,  // 1 //
    Sherry_mv02_br,  // 2 //
    Aida_mv03_br,  // 3 //
    Aida_mv04_br,  // 4 //
    Aida_mv05_br,  // 5 //
    Spl_nop_br,  // 6 //
    Aida_mv07_br,  // 7 //
    Aida_mv08_br,  // 8 //
    Aida_mv09_br,  // 9 //
    Aida_mv0a_br,  // 10 //
    Sherry_mv06,  // 11 //
    Sherry_mv0b_br,  // 12 //
    Aida_mv0c_br,  // 13 //
};

// decision step per Routine_1, move type 4
CODE_PTR Sherry_mv_br_type04[] =
{
    Sherry_mv00_br,  // 0 //
    Sherry_mv01_br,  // 1 //
    Sherry_mv02_br,  // 2 //
    Aida_mv03_br,  // 3 //
    Aida_mv04_br,  // 4 //
    Aida_mv05_br,  // 5 //
    Spl_nop_br,  // 6 //
    Aida_mv07_br,  // 7 //
    Aida_mv08_br,  // 8 //
    Aida_mv09_br,  // 9 //
    Aida_mv0a_br,  // 10 //
    Sherry_mv06,  // 11 //
    Sherry_mv0b_br,  // 12 //
    Aida_mv0c_br,  // 13 //
};

// decision step per Routine_1, move type 5
CODE_PTR Sherry_mv_br_type05[] =
{
    Sherry_mv00_br,  // 0 //
    Sherry_mv01_br,  // 1 //
    Sherry_mv02_br,  // 2 //
    Aida_mv03_br,  // 3 //
    Aida_mv04_br,  // 4 //
    Aida_mv05_br,  // 5 //
    Spl_nop_br,  // 6 //
    Aida_mv07_br,  // 7 //
    Aida_mv08_br,  // 8 //
    Aida_mv09_br,  // 9 //
    Aida_mv0a_br,  // 10 //
    Sherry_mv06,  // 11 //
    Sherry_mv0b_br,  // 12 //
    Aida_mv0c_br,  // 13 //
};

// decision step per Routine_1, move type 6
CODE_PTR Sherry_mv_br_type06[] =
{
    Sherry_mv00_br,  // 0 //
    Sherry_mv01_br,  // 1 //
    Sherry_mv02_br,  // 2 //
    Aida_mv03_br,  // 3 //
    Aida_mv04_br,  // 4 //
    Aida_mv05_br,  // 5 //
    Spl_nop_br,  // 6 //
    Aida_mv07_br,  // 7 //
    Aida_mv08_br,  // 8 //
    Aida_mv09_br,  // 9 //
    Aida_mv0a_br,  // 10 //
    Sherry_mv06,  // 11 //
    Sherry_mv0b_br,  // 12 //
    Aida_mv0c_br,  // 13 //
};

// decision step per Routine_1, move type 7
CODE_PTR Sherry_mv_br_type07[] =
{
    Sherry_mv00_br,  // 0 //
    Sherry_mv01_br,  // 1 //
    Sherry_mv02_br,  // 2 //
    Aida_mv03_br,  // 3 //
    Aida_mv04_br,  // 4 //
    Aida_mv05_br,  // 5 //
    Spl_nop_br,  // 6 //
    Aida_mv07_br,  // 7 //
    Aida_mv08_br,  // 8 //
    Aida_mv09_br,  // 9 //
    Aida_mv0a_br,  // 10 //
    Sherry_mv06,  // 11 //
    Sherry_mv0b_br,  // 12 //
    Aida_mv0c_br,  // 13 //
};

// decision step per Routine_1, move type 8
CODE_PTR Sherry_mv_br_type08[] =
{
    Sherry_mv00_br,  // 0 //
    Sherry_mv01_br,  // 1 //
    Sherry_mv02_br,  // 2 //
    Aida_mv03_br,  // 3 //
    Aida_mv04_br,  // 4 //
    Aida_mv05_br,  // 5 //
    Spl_nop_br,  // 6 //
    Aida_mv07_br,  // 7 //
    Aida_mv08_br,  // 8 //
    Aida_mv09_br,  // 9 //
    Aida_mv0a_br,  // 10 //
    Sherry_mv06,  // 11 //
    Sherry_mv0b_br,  // 12 //
    Aida_mv0c_br,  // 13 //
};

// decision step per Routine_1, move type 9
CODE_PTR Sherry_mv_br_type09[] =
{
    Sherry_mv00_br,  // 0 //
    Sherry_mv01_br,  // 1 //
    Sherry_mv02_br,  // 2 //
    Aida_mv03_br,  // 3 //
    Aida_mv04_br,  // 4 //
    Aida_mv05_br,  // 5 //
    Spl_nop_br,  // 6 //
    Aida_mv07_br,  // 7 //
    Aida_mv08_br,  // 8 //
    Aida_mv09_br,  // 9 //
    Aida_mv0a_br,  // 10 //
    Sherry_mv06,  // 11 //
    Sherry_mv0b_br,  // 12 //
    Aida_mv0c_br,  // 13 //
};

// decision step per Routine_1, move type 10
CODE_PTR Sherry_mv_br_type0a[] =
{
    Sherry_mv00_br,  // 0 //
    Sherry_mv01_br,  // 1 //
    Sherry_mv02_br,  // 2 //
    Aida_mv03_br,  // 3 //
    Aida_mv04_br,  // 4 //
    Aida_mv05_br,  // 5 //
    Spl_nop_br,  // 6 //
    Aida_mv07_br,  // 7 //
    Aida_mv08_br,  // 8 //
    Aida_mv09_br,  // 9 //
    Aida_mv0a_br,  // 10 //
    Sherry_mv06,  // 11 //
    Sherry_mv0b_br,  // 12 //
    Aida_mv0c_br,  // 13 //
};

#endif      // _SPL_0F_H_
