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
    moves pPos toward pDest (XZ) by Spd; returns 1 once the destination
    has been reached
 */
ULONG Approach(VECTOR* pPos, VECTOR* pDest, SHORT Spd);

/*
    one-axis version of Approach
 */
ULONG Approach_one(LONG* pX, LONG Dx, SHORT Spd);

/*
    plays motion No through Joint_move, blending over Hokan steps;
    returns 1 once the motion has ended
 */
ULONG Mot_play(ENEMY_WORK* pEm, ULONG No, ULONG Hokan, ULONG Flg);

/*
    as Mot_play, using Joint_move2
 */
ULONG Mot_play2(ENEMY_WORK* pEm, ULONG No, ULONG Hokan, ULONG Flg);

/*
    forces a motion restart when Routine_0..Routine_2 differ from the
    saved routine word Routine_bak; always returns 0xFF
 */
ULONG Mot_play_init(ENEMY_WORK* pEm, ULONG Routine_bak);

/*
    Mot_play with root-motion speed: moves pEm in XZ while the motion
    is still playing
 */
ULONG Mot_play_sp(ENEMY_WORK* pEm, ULONG No, ULONG Hokan, ULONG Flg);

/*
    Mot_play2 with root-motion speed through the super matrix
 */
ULONG Mot_play2_sp(ENEMY_WORK* pEm, ULONG No, ULONG Hokan, ULONG Flg);

/*
    Mot_play2 with XZ root-motion speed
 */
ULONG Mot_play2_spxz(ENEMY_WORK* pEm, ULONG No, ULONG Hokan, ULONG Flg);

/*
    resets pEm's super matrix to the identity orientation
 */
VOID Em_init_super(ENEMY_WORK* pEm);

/*
    returns 0 for N < A, 1 for A <= N < B, 2 for B <= N < C, 3 for N >= C
 */
ULONG Branch(ULONG N, ULONG A, ULONG B, ULONG C);

/*
    counts active enemies of type Id other than pEm; stores up to Max of
    them into ppWk when not NULL and returns the total count
 */
ULONG Ck_em_id(ENEMY_WORK* pEm, ENEMY_WORK** ppWk, ULONG Id, ULONG Max);

/*
    turns pEm toward pVec, in the plane selected by the dominant axis
    of the super matrix
 */
VOID Goto00_super(ENEMY_WORK* pEm, VECTOR* pVec, SHORT Add_dir);

/*
    turns pEm toward the absolute direction Dir, in the plane selected
    by the super matrix
 */
VOID Goto01_super(ENEMY_WORK* pEm, LONG Dir, SHORT Add_dir);

/*
    sums the Cdir of pParts and all its parents up to the root part,
    plus the body Cdir, into pVec
 */
VOID Get_parts_world_dir(ENEMY_WORK* pEm, PARTS_W* pParts, SVECTOR* pVec);

#endif // EM_SUB2_H
