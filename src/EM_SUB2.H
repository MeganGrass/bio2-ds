/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\EM_SUB2.H
 */

#ifndef EM_SUB2_H
#define EM_SUB2_H

#include "TYPES.H"

#include "EM_SUB.H"
#include "JOINT.H"

#define BRANCH_BAND_0       0   // Branch result: N < A
#define BRANCH_BAND_1       1   // A <= N < B
#define BRANCH_BAND_2       2   // B <= N < C
#define BRANCH_BAND_3       3   // N >= C

/*
    moves pPos toward pDest in XZ; when a step flips the sign of either
    delta, snaps onto pDest. a delta that goes from positive to exactly 0
    does not count as a flip

    pPos      position, updated in place
    pDest     destination
    Spd       step length per call
    returns   1 when it snapped onto pDest, else 0
 */
#ifdef EM_SUB2_TU_ALT_DECL
INT Approach(LONG* pPos, VECTOR* pDest, SHORT Spd);
#else
ULONG Approach(VECTOR* pPos, VECTOR* pDest, SHORT Spd);
#endif

/*
    one-value version of Approach: steps *pX toward Dx. a step down that
    lands exactly on Dx returns 0; the next call returns 1

    pX        value, updated in place
    Dx        destination
    Spd       step size per call
    returns   1 when it snapped onto Dx, else 0
 */
#ifdef EM_SUB2_TU_ALT_DECL
INT Approach_one(LONG* pX, LONG Dx, SHORT Spd);
#else
ULONG Approach_one(LONG* pX, LONG Dx, SHORT Spd);
#endif

/*
    plays motion No through JointMove, blending over Hokan steps (step
    ONE / (Hokan + 1)). a new motion number restarts the motion counter

    pEm       enemy work
    No        motion number
    Hokan     blend length in steps
    Flg       JOINT_FWD or JOINT_REV
    returns   1 once the motion has ended, else 0
 */
#ifdef EM_SUB2_TU_ALT_DECL
INT Mot_play();
#else
ULONG Mot_play(ENEMY_WORK* pEm, ULONG No, ULONG Hokan, ULONG Flg);
#endif

/*
    as Mot_play, using JointMove2

    pEm       enemy work
    No        motion number
    Hokan     blend length in steps
    Flg       JOINT_FWD or JOINT_REV
    returns   1 once the motion has ended, else 0
 */
#ifdef EM_SUB2_TU_ALT_DECL
INT Mot_play2(ENEMY_WORK* pEm, ULONG No, ULONG Hokan, ULONG Flg);
#else
ULONG Mot_play2(ENEMY_WORK* pEm, ULONG No, ULONG Hokan, ULONG Flg);
#endif

/*
    forces a motion restart (Move_no = 0xFF) when Routine_0..Routine_2
    differ from Routine_bak; Routine_3 is not compared

    pEm           enemy work
    Routine_bak   saved routine word
    returns       always 0xFF
 */
#ifdef EM_SUB2_TU_ALT_DECL
INT Mot_play_init(ENEMY_WORK* pEm, ULONG Routine_bak);
#else
ULONG Mot_play_init(ENEMY_WORK* pEm, ULONG Routine_bak);
#endif

/*
    as Mot_play, with root-motion speed: reads it with Spd_get and moves pEm
    in XZ while the motion is still playing

    pEm       enemy work
    No        motion number
    Hokan     blend length in steps
    Flg       JOINT_FWD or JOINT_REV
    returns   1 once the motion has ended, else 0
 */
#ifdef EM_SUB2_TU_ALT_DECL
INT Mot_play_sp(ENEMY_WORK* pEm, ULONG No, ULONG Hokan, ULONG Flg);
#else
ULONG Mot_play_sp(ENEMY_WORK* pEm, ULONG No, ULONG Hokan, ULONG Flg);
#endif

/*
    as Mot_play2, with root-motion speed: moves pEm in XYZ through its super
    matrix while the motion is still playing

    pEm       enemy work
    No        motion number
    Hokan     blend length in steps
    Flg       JOINT_FWD or JOINT_REV
    returns   1 once the motion has ended, else 0
 */
#ifdef EM_SUB2_TU_ALT_DECL
INT Mot_play2_sp(ENEMY_WORK* pEm, ULONG No, ULONG Hokan, ULONG Flg);
#else
ULONG Mot_play2_sp(ENEMY_WORK* pEm, ULONG No, ULONG Hokan, ULONG Flg);
#endif

/*
    as Mot_play2, with root-motion speed: moves pEm in XZ while the motion
    is still playing

    pEm       enemy work
    No        motion number
    Hokan     blend length in steps
    Flg       JOINT_FWD or JOINT_REV
    returns   1 once the motion has ended, else 0
 */
#ifdef EM_SUB2_TU_ALT_DECL
INT Mot_play2_spxz(ENEMY_WORK* pEm, ULONG No, ULONG Hokan, ULONG Flg);
#else
ULONG Mot_play2_spxz(ENEMY_WORK* pEm, ULONG No, ULONG Hokan, ULONG Flg);
#endif

/*
    zeroes pEm's super rotation vector and rebuilds the rotation of its
    super matrix from it

    pEm       enemy work
 */
#ifdef EM_SUB2_TU_ALT_DECL
INT Em_init_super(ENEMY_WORK* pEm);
#else
VOID Em_init_super(ENEMY_WORK* pEm);
#endif

/*
    sorts N into one of four bands by the ascending thresholds A, B and C
    (compared as unsigned); enemy code switches on the result for the
    distance to the player (pEm->L_pl) and the angle to the player

    N         value to classify
    A         first threshold
    B         second threshold
    C         third threshold
    returns   BRANCH_BAND_0..BRANCH_BAND_3
 */
#ifdef EM_SUB2_TU_ALT_DECL
INT Branch(ULONG N, ULONG A, ULONG B, ULONG C);
#else
ULONG Branch(ULONG N, ULONG A, ULONG B, ULONG C);
#endif

/*
    counts the enabled works in the G.pEnemy table with enemy id Id, other
    than pEm, and stores up to Max of them

    pEm       work to leave out
    ppWk      array receiving the matching works, or NULL
    Id        enemy id to match
    Max       capacity of ppWk
    returns   number of matches, which can exceed Max
 */
ULONG Ck_em_id(ENEMY_WORK* pEm, ENEMY_WORK** ppWk, ULONG Id, ULONG Max);

/*
    turns pEm's Cdir_y toward pVec by Add_dir, measured in the plane that
    Get_axis2 picks for the super matrix; no turn when already within Add_dir

    pEm       enemy work
    pVec      target position
    Add_dir   turn step per call
 */
#ifdef EM_SUB2_TU_ALT_DECL
INT Goto00_super(ENEMY_WORK* pEm, VECTOR* pVec, SHORT Add_dir);
#else
VOID Goto00_super(ENEMY_WORK* pEm, VECTOR* pVec, SHORT Add_dir);
#endif

/*
    as Goto00_super, turning toward the in-plane angle Dir

    pEm       enemy work
    Dir       target angle, 4096 = full turn
    Add_dir   turn step per call
 */
#ifdef EM_SUB2_TU_ALT_DECL
INT Goto01_super(ENEMY_WORK* pEm, LONG Dir, SHORT Add_dir);
#else
VOID Goto01_super(ENEMY_WORK* pEm, LONG Dir, SHORT Add_dir);
#endif

/*
    sums the Cdir of pEm and of pParts and its parents, up to and including
    pEm->pSin_parts_ptr, into pVec

    pEm       enemy work
    pParts    part to start from
    pVec      receives the summed direction
 */
VOID Get_parts_world_dir(ENEMY_WORK* pEm, PARTS_W* pParts, SVECTOR* pVec);

#endif      // EM_SUB2_H
