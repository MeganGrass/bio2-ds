/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\EM_SUB2.H
 */

#ifndef EM_SUB2_H
#define EM_SUB2_H

#include "DEF\TYPES.H"

/*
    moves pPos toward pDest (XZ) by Spd; when the step changes the sign bit
    of either delta, snaps x/z onto pDest and returns 1, else returns 0. A
    delta that goes from positive to exactly 0 does not count as a change
 */
ULONG Approach(VECTOR* pPos, VECTOR* pDest, SHORT Spd);

/*
    one-value version of Approach: steps *pX toward Dx by Spd; when the
    sign bit of (*pX - Dx) changes, sets *pX to Dx and returns 1, else
    returns 0. A step down that lands exactly on Dx returns 0; the next
    call returns 1
 */
ULONG Approach_one(LONG* pX, LONG Dx, SHORT Spd);

/*
    plays motion No through Joint_move, blending over Hokan steps;
    returns 1 once the motion has ended. A new motion number restarts
    the counter; the blend step is 0x1000 / (Hokan + 1), and Flg is
    packed into the high half of that Joint_move argument
 */
ULONG Mot_play(ENEMY_WORK* pEm, ULONG No, ULONG Hokan, ULONG Flg);

/*
    as Mot_play, using Joint_move2
 */
ULONG Mot_play2(ENEMY_WORK* pEm, ULONG No, ULONG Hokan, ULONG Flg);

/*
    forces a motion restart when Routine_0..Routine_2 differ from the
    saved routine word Routine_bak; always returns 0xFF. Only the low
    three bytes take part (Routine_0 in the lowest); Routine_3 is masked
    out of both words
 */
ULONG Mot_play_init(ENEMY_WORK* pEm, ULONG Routine_bak);

/*
    Mot_play with root-motion speed: moves pEm in XZ while the motion
    is still playing
 */
ULONG Mot_play_sp(ENEMY_WORK* pEm, ULONG No, ULONG Hokan, ULONG Flg);

/*
    Mot_play2 with root-motion speed: while the motion is still playing,
    moves pEm in XYZ by its speed taken through the super matrix
 */
ULONG Mot_play2_sp(ENEMY_WORK* pEm, ULONG No, ULONG Hokan, ULONG Flg);

/*
    Mot_play2 with root-motion speed applied in XZ while the motion is
    still playing
 */
ULONG Mot_play2_spxz(ENEMY_WORK* pEm, ULONG No, ULONG Hokan, ULONG Flg);

/*
    zeroes pEm's super rotation vector and rebuilds the rotation part of
    its super matrix from it (identity orientation)
 */
VOID Em_init_super(ENEMY_WORK* pEm);

/*
    returns 0 for N < A, 1 for A <= N < B, 2 for B <= N < C, 3 for N >= C
 */
ULONG Branch(ULONG N, ULONG A, ULONG B, ULONG C);

/*
    counts active works in the G.pEnemy table with enemy id Id, other than
    pEm; stores up to Max of them into ppWk when not NULL and returns the
    total count
 */
ULONG Ck_em_id(ENEMY_WORK* pEm, ENEMY_WORK** ppWk, ULONG Id, ULONG Max);

/*
    turns pEm's Cdir_y by Add_dir toward pVec, measuring in the plane that
    Get_axis2 picks for the super matrix; no change (and no snap) when
    already within Add_dir
 */
VOID Goto00_super(ENEMY_WORK* pEm, VECTOR* pVec, SHORT Add_dir);

/*
    as Goto00_super, turning toward the in-plane direction Dir
 */
VOID Goto01_super(ENEMY_WORK* pEm, LONG Dir, SHORT Add_dir);

/*
    sums the Cdir of pParts and all its parents up to the root part,
    plus the body Cdir, into pVec
 */
VOID Get_parts_world_dir(ENEMY_WORK* pEm, PARTS_W* pParts, SVECTOR* pVec);

#endif // EM_SUB2_H
