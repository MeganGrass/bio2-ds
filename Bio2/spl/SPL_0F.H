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

#include "FLAG\FLAG_SPL.H"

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

// goal-mode bits OR'd into SplFree Move_flg when the move type changes (12 entries declared)
UCHAR Sherry_St_pos[12] =
{
    SPL_FLG_GOAL_SIDE,      // 0 //
    SPL_FLG_GOAL_BEHIND,    // 1 //
    SPL_FLG_GOAL_BEHIND,    // 2 //
    SPL_FLG_GOAL_SIDE,      // 3 //
    SPL_FLG_GOAL_SIDE,      // 4 //
    SPL_FLG_GOAL_BEHIND,    // 5 //
    SPL_FLG_GOAL_BEHIND,    // 6 //
    SPL_FLG_GOAL_SIDE,      // 7 //
    SPL_FLG_GOAL_SIDE,      // 8 //
    SPL_FLG_GOAL_BEHIND,    // 9 //
    SPL_FLG_GOAL_BEHIND,    // 10 //
    SPL_FLG_GOAL_SIDE,      // 11 //
};

// decision step per Routine_1, move type 0
CODE_PTR Sherry_mv_br_type00[] =
{
    Sherry_mv00_br,  // PL_R1_MV_STAND //
    Sherry_mv01_br,  // PL_R1_MV_WALK //
    Sherry_mv02_br,  // PL_R1_MV_RUN //
    Aida_mv03_br,  // PL_R1_MV_BACK //
    Aida_mv04_br,  // PL_R1_MV_TURN //
    Aida_mv05_br,  // PL_R1_MV_AIM //
    Spl_nop_br,  // PL_R1_MV_ITEM_GET //
    Aida_mv07_br,  // PL_R1_MV_STAIRS //
    Aida_mv08_br,  // PL_R1_MV_CLIMB //
    Aida_mv09_br,  // PL_R1_MV_JUMP_DOWN //
    Aida_mv0a_br,  // SPL_R1_NOP //
    Sherry_mv06,  // SPL_R1_FACE_PLAYER //
    Sherry_mv0b_br,  // SPL_R1_BACK_GOAL //
    Aida_mv0c_br,  // SPL_R1_FACE_GOAL //
};

// decision step per Routine_1, move type 1
CODE_PTR Sherry_mv_br_type01[] =
{
    Sherry_mv00_br,  // PL_R1_MV_STAND //
    Sherry_mv01_br,  // PL_R1_MV_WALK //
    Sherry_mv02_br,  // PL_R1_MV_RUN //
    Aida_mv03_br,  // PL_R1_MV_BACK //
    Aida_mv04_br,  // PL_R1_MV_TURN //
    Aida_mv05_br,  // PL_R1_MV_AIM //
    Spl_nop_br,  // PL_R1_MV_ITEM_GET //
    Aida_mv07_br,  // PL_R1_MV_STAIRS //
    Aida_mv08_br,  // PL_R1_MV_CLIMB //
    Aida_mv09_br,  // PL_R1_MV_JUMP_DOWN //
    Aida_mv0a_br,  // SPL_R1_NOP //
    Sherry_mv06,  // SPL_R1_FACE_PLAYER //
    Sherry_mv0b_br,  // SPL_R1_BACK_GOAL //
    Aida_mv0c_br,  // SPL_R1_FACE_GOAL //
};

// decision step per Routine_1, move type 2
CODE_PTR Sherry_mv_br_type02[] =
{
    Sherry_mv00_br,  // PL_R1_MV_STAND //
    Sherry_mv01_br,  // PL_R1_MV_WALK //
    Sherry_mv02_br,  // PL_R1_MV_RUN //
    Aida_mv03_br,  // PL_R1_MV_BACK //
    Aida_mv04_br,  // PL_R1_MV_TURN //
    Aida_mv05_br,  // PL_R1_MV_AIM //
    Spl_nop_br,  // PL_R1_MV_ITEM_GET //
    Aida_mv07_br,  // PL_R1_MV_STAIRS //
    Aida_mv08_br,  // PL_R1_MV_CLIMB //
    Aida_mv09_br,  // PL_R1_MV_JUMP_DOWN //
    Aida_mv0a_br,  // SPL_R1_NOP //
    Sherry_mv06,  // SPL_R1_FACE_PLAYER //
    Sherry_mv0b_br,  // SPL_R1_BACK_GOAL //
    Aida_mv0c_br,  // SPL_R1_FACE_GOAL //
};

// decision step per Routine_1, move type 3
CODE_PTR Sherry_mv_br_type03[] =
{
    Sherry_mv00_br,  // PL_R1_MV_STAND //
    Sherry_mv01_br,  // PL_R1_MV_WALK //
    Sherry_mv02_br,  // PL_R1_MV_RUN //
    Aida_mv03_br,  // PL_R1_MV_BACK //
    Aida_mv04_br,  // PL_R1_MV_TURN //
    Aida_mv05_br,  // PL_R1_MV_AIM //
    Spl_nop_br,  // PL_R1_MV_ITEM_GET //
    Aida_mv07_br,  // PL_R1_MV_STAIRS //
    Aida_mv08_br,  // PL_R1_MV_CLIMB //
    Aida_mv09_br,  // PL_R1_MV_JUMP_DOWN //
    Aida_mv0a_br,  // SPL_R1_NOP //
    Sherry_mv06,  // SPL_R1_FACE_PLAYER //
    Sherry_mv0b_br,  // SPL_R1_BACK_GOAL //
    Aida_mv0c_br,  // SPL_R1_FACE_GOAL //
};

// decision step per Routine_1, move type 4
CODE_PTR Sherry_mv_br_type04[] =
{
    Sherry_mv00_br,  // PL_R1_MV_STAND //
    Sherry_mv01_br,  // PL_R1_MV_WALK //
    Sherry_mv02_br,  // PL_R1_MV_RUN //
    Aida_mv03_br,  // PL_R1_MV_BACK //
    Aida_mv04_br,  // PL_R1_MV_TURN //
    Aida_mv05_br,  // PL_R1_MV_AIM //
    Spl_nop_br,  // PL_R1_MV_ITEM_GET //
    Aida_mv07_br,  // PL_R1_MV_STAIRS //
    Aida_mv08_br,  // PL_R1_MV_CLIMB //
    Aida_mv09_br,  // PL_R1_MV_JUMP_DOWN //
    Aida_mv0a_br,  // SPL_R1_NOP //
    Sherry_mv06,  // SPL_R1_FACE_PLAYER //
    Sherry_mv0b_br,  // SPL_R1_BACK_GOAL //
    Aida_mv0c_br,  // SPL_R1_FACE_GOAL //
};

// decision step per Routine_1, move type 5
CODE_PTR Sherry_mv_br_type05[] =
{
    Sherry_mv00_br,  // PL_R1_MV_STAND //
    Sherry_mv01_br,  // PL_R1_MV_WALK //
    Sherry_mv02_br,  // PL_R1_MV_RUN //
    Aida_mv03_br,  // PL_R1_MV_BACK //
    Aida_mv04_br,  // PL_R1_MV_TURN //
    Aida_mv05_br,  // PL_R1_MV_AIM //
    Spl_nop_br,  // PL_R1_MV_ITEM_GET //
    Aida_mv07_br,  // PL_R1_MV_STAIRS //
    Aida_mv08_br,  // PL_R1_MV_CLIMB //
    Aida_mv09_br,  // PL_R1_MV_JUMP_DOWN //
    Aida_mv0a_br,  // SPL_R1_NOP //
    Sherry_mv06,  // SPL_R1_FACE_PLAYER //
    Sherry_mv0b_br,  // SPL_R1_BACK_GOAL //
    Aida_mv0c_br,  // SPL_R1_FACE_GOAL //
};

// decision step per Routine_1, move type 6
CODE_PTR Sherry_mv_br_type06[] =
{
    Sherry_mv00_br,  // PL_R1_MV_STAND //
    Sherry_mv01_br,  // PL_R1_MV_WALK //
    Sherry_mv02_br,  // PL_R1_MV_RUN //
    Aida_mv03_br,  // PL_R1_MV_BACK //
    Aida_mv04_br,  // PL_R1_MV_TURN //
    Aida_mv05_br,  // PL_R1_MV_AIM //
    Spl_nop_br,  // PL_R1_MV_ITEM_GET //
    Aida_mv07_br,  // PL_R1_MV_STAIRS //
    Aida_mv08_br,  // PL_R1_MV_CLIMB //
    Aida_mv09_br,  // PL_R1_MV_JUMP_DOWN //
    Aida_mv0a_br,  // SPL_R1_NOP //
    Sherry_mv06,  // SPL_R1_FACE_PLAYER //
    Sherry_mv0b_br,  // SPL_R1_BACK_GOAL //
    Aida_mv0c_br,  // SPL_R1_FACE_GOAL //
};

// decision step per Routine_1, move type 7
CODE_PTR Sherry_mv_br_type07[] =
{
    Sherry_mv00_br,  // PL_R1_MV_STAND //
    Sherry_mv01_br,  // PL_R1_MV_WALK //
    Sherry_mv02_br,  // PL_R1_MV_RUN //
    Aida_mv03_br,  // PL_R1_MV_BACK //
    Aida_mv04_br,  // PL_R1_MV_TURN //
    Aida_mv05_br,  // PL_R1_MV_AIM //
    Spl_nop_br,  // PL_R1_MV_ITEM_GET //
    Aida_mv07_br,  // PL_R1_MV_STAIRS //
    Aida_mv08_br,  // PL_R1_MV_CLIMB //
    Aida_mv09_br,  // PL_R1_MV_JUMP_DOWN //
    Aida_mv0a_br,  // SPL_R1_NOP //
    Sherry_mv06,  // SPL_R1_FACE_PLAYER //
    Sherry_mv0b_br,  // SPL_R1_BACK_GOAL //
    Aida_mv0c_br,  // SPL_R1_FACE_GOAL //
};

// decision step per Routine_1, move type 8
CODE_PTR Sherry_mv_br_type08[] =
{
    Sherry_mv00_br,  // PL_R1_MV_STAND //
    Sherry_mv01_br,  // PL_R1_MV_WALK //
    Sherry_mv02_br,  // PL_R1_MV_RUN //
    Aida_mv03_br,  // PL_R1_MV_BACK //
    Aida_mv04_br,  // PL_R1_MV_TURN //
    Aida_mv05_br,  // PL_R1_MV_AIM //
    Spl_nop_br,  // PL_R1_MV_ITEM_GET //
    Aida_mv07_br,  // PL_R1_MV_STAIRS //
    Aida_mv08_br,  // PL_R1_MV_CLIMB //
    Aida_mv09_br,  // PL_R1_MV_JUMP_DOWN //
    Aida_mv0a_br,  // SPL_R1_NOP //
    Sherry_mv06,  // SPL_R1_FACE_PLAYER //
    Sherry_mv0b_br,  // SPL_R1_BACK_GOAL //
    Aida_mv0c_br,  // SPL_R1_FACE_GOAL //
};

// decision step per Routine_1, move type 9
CODE_PTR Sherry_mv_br_type09[] =
{
    Sherry_mv00_br,  // PL_R1_MV_STAND //
    Sherry_mv01_br,  // PL_R1_MV_WALK //
    Sherry_mv02_br,  // PL_R1_MV_RUN //
    Aida_mv03_br,  // PL_R1_MV_BACK //
    Aida_mv04_br,  // PL_R1_MV_TURN //
    Aida_mv05_br,  // PL_R1_MV_AIM //
    Spl_nop_br,  // PL_R1_MV_ITEM_GET //
    Aida_mv07_br,  // PL_R1_MV_STAIRS //
    Aida_mv08_br,  // PL_R1_MV_CLIMB //
    Aida_mv09_br,  // PL_R1_MV_JUMP_DOWN //
    Aida_mv0a_br,  // SPL_R1_NOP //
    Sherry_mv06,  // SPL_R1_FACE_PLAYER //
    Sherry_mv0b_br,  // SPL_R1_BACK_GOAL //
    Aida_mv0c_br,  // SPL_R1_FACE_GOAL //
};

// decision step per Routine_1, move type 10
CODE_PTR Sherry_mv_br_type0a[] =
{
    Sherry_mv00_br,  // PL_R1_MV_STAND //
    Sherry_mv01_br,  // PL_R1_MV_WALK //
    Sherry_mv02_br,  // PL_R1_MV_RUN //
    Aida_mv03_br,  // PL_R1_MV_BACK //
    Aida_mv04_br,  // PL_R1_MV_TURN //
    Aida_mv05_br,  // PL_R1_MV_AIM //
    Spl_nop_br,  // PL_R1_MV_ITEM_GET //
    Aida_mv07_br,  // PL_R1_MV_STAIRS //
    Aida_mv08_br,  // PL_R1_MV_CLIMB //
    Aida_mv09_br,  // PL_R1_MV_JUMP_DOWN //
    Aida_mv0a_br,  // SPL_R1_NOP //
    Sherry_mv06,  // SPL_R1_FACE_PLAYER //
    Sherry_mv0b_br,  // SPL_R1_BACK_GOAL //
    Aida_mv0c_br,  // SPL_R1_FACE_GOAL //
};

#endif      // _SPL_0F_H_
