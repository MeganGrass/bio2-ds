/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\spl\SPL_0E.H
 */

#ifndef _SPL_0E_H_
#define _SPL_0E_H_

// move type routines, indexed by Type & 0xF (unchecked; 11 entries declared)
CODE_PTR Aida_Move_type[11] =
{
    Aida_Move_type00,  // 0 //
    Aida_Move_type01,  // 1 //
    Aida_Move_type02,  // 2 //
    Aida_Move_type03,  // 3 //
    Aida_Move_type04,  // 4 //
    Aida_Move_type05,  // 5 //
    Aida_Move_type06,  // 6 //
    Aida_Move_type07,  // 7 //
    Aida_Move_type08,  // 8 //
    Aida_Move_type09,  // 9 //
    Aida_Move_type0a,  // 10 //
};

// goal-mode bits OR'd into SplFree Flg when the move type changes
UCHAR Aida_St_pos[11] =
{
    0x00,    // 0 //
    0x00,    // 1 //
    0x00,    // 2 //
    0x02,    // 3 //
    0x02,    // 4 //
    0x00,    // 5 //
    0x00,    // 6 //
    0x02,    // 7 //
    0x02,    // 8 //
    0x02,    // 9 //
    0x02,    // 10 //
};

static UCHAR Spl_pos_ck_timer = 0xF;    // frames until the next move type re-check

// decision step per Routine_1, move type 0
CODE_PTR Aida_mv_br_type00[] =
{
    Aida_mv00_br,  // 0 //
    Aida_mv01_br_1,  // 1 //
    Aida_mv02_br_1,  // 2 //
    Aida_mv03_br,  // 3 //
    Aida_mv04_br,  // 4 //
    Aida_mv05_br,  // 5 //
    Aida_mv06_br,  // 6 //
    Aida_mv07_br,  // 7 //
    Aida_mv08_br,  // 8 //
    Aida_mv09_br,  // 9 //
    Aida_mv0a_br,  // 10 //
    Aida_mv0a,  // 11 //
    Aida_mv0b,  // 12 //
    Aida_mv0c_br,  // 13 //
};

// motion step per Routine_1, shared by all move types
CODE_PTR Aida_mv_type00[] =
{
    Aida_mv00,  // 0 //
    Aida_mv01,  // 1 //
    Aida_mv02,  // 2 //
    Aida_mv03,  // 3 //
    Aida_mv04,  // 4 //
    Aida_mv05,  // 5 //
    Aida_mv06,  // 6 //
    Aida_mv07,  // 7 //
    Aida_mv08,  // 8 //
    Aida_mv09,  // 9 //
    Aida_mv_nop_br,  // 10 //
    Aida_mv04,  // 11 //
    Aida_mv03,  // 12 //
    Aida_mv04,  // 13 //
};

// decision step per Routine_1, move type 1
CODE_PTR Aida_mv_br_type01[] =
{
    Aida_mv00_br_1,  // 0 //
    Aida_mv01_br,  // 1 //
    Aida_mv02_br,  // 2 //
    Aida_mv03_br,  // 3 //
    Aida_mv04_br,  // 4 //
    Aida_mv05_br,  // 5 //
    Aida_mv06_br,  // 6 //
    Aida_mv07_br,  // 7 //
    Aida_mv08_br,  // 8 //
    Aida_mv09_br,  // 9 //
    Aida_mv0a_br,  // 10 //
    Aida_mv0a,  // 11 //
    Aida_mv0b_br_1,  // 12 //
    Aida_mv0c_br,  // 13 //
};

// decision step per Routine_1, move type 2
CODE_PTR Aida_mv_br_type02[] =
{
    Aida_mv00_br,  // 0 //
    Aida_mv01_br,  // 1 //
    Aida_mv02_br,  // 2 //
    Aida_mv03_br,  // 3 //
    Aida_mv04_br,  // 4 //
    Aida_mv05_br,  // 5 //
    Aida_mv06_br,  // 6 //
    Aida_mv07_br,  // 7 //
    Aida_mv08_br,  // 8 //
    Aida_mv09_br,  // 9 //
    Aida_mv0a_br,  // 10 //
    Aida_mv0a,  // 11 //
    Aida_mv0b_br_1,  // 12 //
    Aida_mv0c_br,  // 13 //
};

// decision step per Routine_1, move type 3
CODE_PTR Aida_mv_br_type03[] =
{
    Aida_mv00_br_1,  // 0 //
    Aida_mv01_br,  // 1 //
    Aida_mv02_br,  // 2 //
    Aida_mv03_br,  // 3 //
    Aida_mv04_br,  // 4 //
    Aida_mv05_br,  // 5 //
    Aida_mv06_br,  // 6 //
    Aida_mv07_br,  // 7 //
    Aida_mv08_br,  // 8 //
    Aida_mv09_br,  // 9 //
    Aida_mv0a_br,  // 10 //
    Aida_mv0b_br,  // 11 //
    Aida_mv0b_br_1,  // 12 //
    Aida_mv0c_br,  // 13 //
};

// decision step per Routine_1, move type 4
CODE_PTR Aida_mv_br_type04[] =
{
    Aida_mv00_br,  // 0 //
    Aida_mv01_br,  // 1 //
    Aida_mv02_br,  // 2 //
    Aida_mv03_br,  // 3 //
    Aida_mv04_br,  // 4 //
    Aida_mv05_br,  // 5 //
    Aida_mv06_br,  // 6 //
    Aida_mv07_br,  // 7 //
    Aida_mv08_br,  // 8 //
    Aida_mv09_br,  // 9 //
    Aida_mv0a_br,  // 10 //
    Aida_mv0b_br,  // 11 //
    Aida_mv0b_br_1,  // 12 //
    Aida_mv0c_br,  // 13 //
};

// decision step per Routine_1, move type 5
CODE_PTR Aida_mv_br_type05[] =
{
    Aida_mv00_br_1,  // 0 //
    Aida_mv01_br,  // 1 //
    Aida_mv02_br,  // 2 //
    Aida_mv03_br,  // 3 //
    Aida_mv04_br,  // 4 //
    Aida_mv05_br,  // 5 //
    Aida_mv06_br,  // 6 //
    Aida_mv07_br,  // 7 //
    Aida_mv08_br,  // 8 //
    Aida_mv09_br,  // 9 //
    Aida_mv0a_br,  // 10 //
    Aida_mv0a,  // 11 //
    Aida_mv0b_br_1,  // 12 //
    Aida_mv0c_br,  // 13 //
};

// decision step per Routine_1, move type 6
CODE_PTR Aida_mv_br_type06[] =
{
    Aida_mv00_br,  // 0 //
    Aida_mv01_br,  // 1 //
    Aida_mv02_br,  // 2 //
    Aida_mv03_br,  // 3 //
    Aida_mv04_br,  // 4 //
    Aida_mv05_br,  // 5 //
    Aida_mv06_br,  // 6 //
    Aida_mv07_br,  // 7 //
    Aida_mv08_br,  // 8 //
    Aida_mv09_br,  // 9 //
    Aida_mv0a_br,  // 10 //
    Aida_mv0a,  // 11 //
    Aida_mv0b_br_1,  // 12 //
    Aida_mv0c_br,  // 13 //
};

// decision step per Routine_1, move type 7
CODE_PTR Aida_mv_br_type07[] =
{
    Aida_mv00_br_1,  // 0 //
    Aida_mv01_br,  // 1 //
    Aida_mv02_br,  // 2 //
    Aida_mv03_br,  // 3 //
    Aida_mv04_br,  // 4 //
    Aida_mv05_br,  // 5 //
    Aida_mv06_br,  // 6 //
    Aida_mv07_br,  // 7 //
    Aida_mv08_br,  // 8 //
    Aida_mv09_br,  // 9 //
    Aida_mv0a_br,  // 10 //
    Aida_mv0b_br,  // 11 //
    Aida_mv0b_br_1,  // 12 //
    Aida_mv0c_br,  // 13 //
};

// decision step per Routine_1, move type 8
CODE_PTR Aida_mv_br_type08[] =
{
    Aida_mv00_br,  // 0 //
    Aida_mv01_br,  // 1 //
    Aida_mv02_br,  // 2 //
    Aida_mv03_br,  // 3 //
    Aida_mv04_br,  // 4 //
    Aida_mv05_br,  // 5 //
    Aida_mv06_br,  // 6 //
    Aida_mv07_br,  // 7 //
    Aida_mv08_br,  // 8 //
    Aida_mv09_br,  // 9 //
    Aida_mv0a_br,  // 10 //
    Aida_mv0b_br,  // 11 //
    Aida_mv0b_br_1,  // 12 //
    Aida_mv0c_br,  // 13 //
};

// decision step per Routine_1, move type 9
CODE_PTR Aida_mv_br_type09[] =
{
    Aida_mv00_br_1,  // 0 //
    Aida_mv01_br,  // 1 //
    Aida_mv02_br,  // 2 //
    Aida_mv03_br,  // 3 //
    Aida_mv04_br,  // 4 //
    Aida_mv05_br,  // 5 //
    Aida_mv06_br,  // 6 //
    Aida_mv07_br,  // 7 //
    Aida_mv08_br,  // 8 //
    Aida_mv09_br,  // 9 //
    Aida_mv0a_br,  // 10 //
    Aida_mv0b_br,  // 11 //
    Aida_mv0b_br_1,  // 12 //
    Aida_mv0c_br,  // 13 //
};

// decision step per Routine_1, move type 10
CODE_PTR Aida_mv_br_type0a[] =
{
    Aida_mv00_br,  // 0 //
    Aida_mv01_br,  // 1 //
    Aida_mv02_br,  // 2 //
    Aida_mv03_br,  // 3 //
    Aida_mv04_br,  // 4 //
    Aida_mv05_br,  // 5 //
    Aida_mv06_br,  // 6 //
    Aida_mv07_br,  // 7 //
    Aida_mv08_br,  // 8 //
    Aida_mv09_br,  // 9 //
    Aida_mv0a_br,  // 10 //
    Aida_mv0b_br,  // 11 //
    Aida_mv0b_br_1,  // 12 //
    Aida_mv0c_br,  // 13 //
};

// attack handler selector per enemy Id - 0x10: 0 em10, 1 em25, 2 em26 (Aida_em_at05 has no entry 2)
UCHAR E_A_at_tbl[48] =
{
    0x00,    // 0 //
    0x00,    // 1 //
    0x00,    // 2 //
    0x00,    // 3 //
    0x00,    // 4 //
    0x00,    // 5 //
    0x00,    // 6 //
    0x00,    // 7 //
    0x00,    // 8 //
    0x00,    // 9 //
    0x00,    // 10 //
    0x00,    // 11 //
    0x00,    // 12 //
    0x00,    // 13 //
    0x00,    // 14 //
    0x00,    // 15 //
    0x00,    // 16 //
    0x00,    // 17 //
    0x00,    // 18 //
    0x00,    // 19 //
    0x00,    // 20 //
    0x01,    // 21 //
    0x02,    // 22 //
    0x00,    // 23 //
    0x00,    // 24 //
    0x00,    // 25 //
    0x00,    // 26 //
    0x00,    // 27 //
    0x00,    // 28 //
    0x00,    // 29 //
    0x00,    // 30 //
    0x00,    // 31 //
    0x00,    // 32 //
    0x00,    // 33 //
    0x00,    // 34 //
    0x00,    // 35 //
    0x00,    // 36 //
    0x00,    // 37 //
    0x00,    // 38 //
    0x00,    // 39 //
    0x00,    // 40 //
    0x00,    // 41 //
    0x00,    // 42 //
    0x00,    // 43 //
    0x00,    // 44 //
    0x00,    // 45 //
    0x00,    // 46 //
    0x00,    // 47 //
};

// attack handler by selector, used by Aida_mv00_br
CODE_PTR Aida_em_at00_pl[] =
{
    Aida_em10_at00_pl,  // 0 //
    Aida_em25_at00_pl,  // 1 //
    Aida_em26_at00_pl,  // 2 //
};

// attack handler by selector, used by Aida_mv00_br_1
CODE_PTR Aida_em_at00_spl[] =
{
    Aida_em10_at00_spl,  // 0 //
    Aida_em25_at00_spl,  // 1 //
    Aida_em26_at00_spl,  // 2 //
};

// attack handler by selector, used by Aida_mv01_br
CODE_PTR Aida_em_at01[] =
{
    Aida_em10_at01,  // 0 //
    Aida_em25_at01,  // 1 //
    Aida_em26_at01,  // 2 //
};

// Aida_mv05 decision step per Routine_2
CODE_PTR Aida_mv05_w1_br_tbl[] =
{
    Aida_mv05_w1_t0_br,  // 0 //
    Aida_mv05_w1_t1_br,  // 1 //
    Aida_mv05_w1_t2_br,  // 2 //
    Aida_mv05_w1_t3_br,  // 3 //
    Aida_mv05_w1_t4_br,  // 4 //
    Aida_mv05_w1_t5_br,  // 5 //
};

// Aida_mv05 motion step per Routine_2
CODE_PTR Aida_mv05_w1_tbl[] =
{
    Aida_mv05_w1_t0,  // 0 //
    Aida_mv05_w1_t1,  // 1 //
    Aida_mv05_w1_t2,  // 2 //
    Aida_mv05_w1_t3,  // 3 //
    Aida_mv05_w1_t4,  // 4 //
    Aida_mv05_w1_t5,  // 5 //
};

// attack handler by selector, used by Aida_mv05_w1_t1_br
CODE_PTR Aida_em_at05[] =
{
    Aida_em10_at05,  // 0 //
    Aida_em10_at05,  // 1 //
};

#endif      // _SPL_0E_H_
