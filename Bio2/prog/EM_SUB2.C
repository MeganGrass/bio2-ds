/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\EM_SUB2.C
 */

#include "DEF\TYPES.H"
#include "MAIN.H"
#include <LIBGPU.H>
#include <LIBGS.H>
#include <LIBGTE.H>
#include "EM_SUB2.H"
#include "EM_SUB.H"
#include "JOINT.H"
#include "SCA.H"
#include "SUB.H"
#include "DEF\DIV_CK.H"

// forward unit vector used by the super-matrix turning helpers
static const SVECTOR Super_front = { 0x7FFF, 0, 0, 0 };

ULONG Approach(VECTOR* pPos, VECTOR* pDest, SHORT Spd)
{
    SVECTOR Add;       // step vector rotated toward the destination
    ULONG Pos_info;    // sign bits of the X/Z deltas before and after the step

    Add.vx = Spd;
    Add.vz = 0;
    Add.vy = 0;

    // remember the sign bit of each delta (X in bit 31, Z in bit 30) before
    // stepping; if either delta changes sign the enemy has overshot, so the
    // position is snapped onto the destination below
    Pos_info = ((pPos->vx - pDest->vx) & 0x80000000) |
               (((pPos->vz - pDest->vz) & 0x80000000) >> 1);

    Rot_vector(Direction_ck(pPos->vx, pPos->vz, pDest->vx, pDest->vz), &Add, &Add);
    pPos->vx += Add.vx;
    pPos->vz += Add.vz;

    Pos_info ^= (pPos->vx - pDest->vx) & 0x80000000;
    Pos_info ^= ((pPos->vz - pDest->vz) & 0x80000000) >> 1;
    if (Pos_info != 0)
    {
        pPos->vx = pDest->vx;
        pPos->vz = pDest->vz;
        return 1;
    }
    return 0;
}

ULONG Approach_one(LONG* pX, LONG Dx, SHORT Spd)
{
    ULONG Pos_info;  // sign bit of (*pX - Dx), before and after the step

    // step toward Dx: the sign bit of (*pX - Dx) picks the direction
    // (0 means *pX is still above Dx)
    Pos_info = (*pX - Dx) & 0x80000000;
    if (Pos_info != 0)
    {
        *pX += Spd;
    }
    else
    {
        *pX -= Spd;
    }

    // same sign as before the step: still short of Dx; otherwise snap onto
    // it and report arrival
    Pos_info ^= (*pX - Dx) & 0x80000000;
    if (Pos_info != 0)
    {
        *pX = Dx;
        return 1;
    }
    return 0;
}

ULONG Mot_play(ENEMY_WORK* pEm, ULONG No, ULONG Hokan, ULONG Flg)
{
    ULONG Div;          // blend step, 0x1000 / (Hokan + 1)

    // a new motion number restarts the counter; Div = 0x1000 / (Hokan + 1)
    // sets the blend step from Hokan, and Flg is packed into the high half
    // of the argument passed to Joint_move
    if (pEm->Move_no != No)
    {
        pEm->Move_no = (UCHAR)No;
        pEm->Move_cnt = 0;
        pEm->Hokan_flg = (UCHAR)Hokan;
    }
    DIV_U(Div, 0x1000, Hokan + 1);  // unsigned divide with a zero check
    return Joint_move(pEm, (ULONG)pEm->pKan_t_ptr, (ULONG)pEm->pSeq_t_ptr, (Div) | (Flg << 16)) != 0;
}

ULONG Mot_play2(ENEMY_WORK* pEm, ULONG No, ULONG Hokan, ULONG Flg)
{
    ULONG Div;         // blend step, 0x1000 / (Hokan + 1)

    if (pEm->Move_no != No)
    {
        pEm->Move_no = (UCHAR)No;
        pEm->Move_cnt = 0;
        pEm->Hokan_flg = (UCHAR)Hokan;
    }
    DIV_U(Div, 0x1000, Hokan + 1);  // unsigned divide with a zero check
    return Joint_move2(pEm, (ULONG)pEm->pKan_t_ptr, (ULONG)pEm->pSeq_t_ptr, (Div) | (Flg << 16)) != 0;
}

ULONG Mot_play_init(ENEMY_WORK* pEm, ULONG Routine_bak)
{
    ULONG Ret;          // return value, always 0xFF

    // only Routine_0..Routine_2 take part (low three bytes, Routine_0 in
    // the lowest); Routine_3 is masked out of both words. Ret is 0xFF on
    // either path, but the mismatch path also restarts the motion
    if ((*(ULONG*)&pEm->Routine_0 & 0xFFFFFF) != (Routine_bak & 0xFFFFFF))
    {
        Ret = 0xFF;
        pEm->Move_no = Ret;
    }
    else
    {
        Ret = 0xFF;
    }
    return Ret;
}

ULONG Mot_play_sp(ENEMY_WORK* pEm, ULONG No, ULONG Hokan, ULONG Flg)
{
    ULONG Div;         // blend step, 0x1000 / (Hokan + 1)
    ULONG End;         // Joint_move result: nonzero once the motion has ended

    if (pEm->Move_no != No)
    {
        pEm->Move_no = (UCHAR)No;
        pEm->Move_cnt = 0;
        pEm->Hokan_flg = (UCHAR)Hokan;
    }
    Spd_get(pEm, (ULONG)pEm->pKan_t_ptr, (ULONG)pEm->pSeq_t_ptr, 0);
    DIV_U(Div, 0x1000, Hokan + 1);  // unsigned divide with a zero check
    End = Joint_move(pEm, (ULONG)pEm->pKan_t_ptr, (ULONG)pEm->pSeq_t_ptr, (Div) | (Flg << 16));
    if (End != 0)
    {
        return 1;
    }
    // apply the XZ root speed only while the motion is still running, so
    // the enemy stops moving once its motion ends
    Add_speedXZ(pEm, 0, 0);
    return 0;
}

ULONG Mot_play2_sp(ENEMY_WORK* pEm, ULONG No, ULONG Hokan, ULONG Flg)
{
    ULONG Div;         // blend step, 0x1000 / (Hokan + 1)
    ULONG End;         // Joint_move2 result: nonzero once the motion has ended

    if (pEm->Move_no != No)
    {
        pEm->Move_no = (UCHAR)No;
        pEm->Move_cnt = 0;
        pEm->Hokan_flg = (UCHAR)Hokan;
    }
    Spd_get(pEm, (ULONG)pEm->pKan_t_ptr, (ULONG)pEm->pSeq_t_ptr, 0);
    DIV_U(Div, 0x1000, Hokan + 1);  // unsigned divide with a zero check
    End = Joint_move2(pEm, (ULONG)pEm->pKan_t_ptr, (ULONG)pEm->pSeq_t_ptr, (Div) | (Flg << 16));
    if (End != 0)
    {
        return 1;
    }
    Add_speedXYZsuper(pEm, 0, 0);
    return 0;
}

ULONG Mot_play2_spxz(ENEMY_WORK* pEm, ULONG No, ULONG Hokan, ULONG Flg)
{
    ULONG Div;         // blend step, 0x1000 / (Hokan + 1)
    ULONG End;         // Joint_move2 result: nonzero once the motion has ended

    if (pEm->Move_no != No)
    {
        pEm->Move_no = (UCHAR)No;
        pEm->Move_cnt = 0;
        pEm->Hokan_flg = (UCHAR)Hokan;
    }
    Spd_get(pEm, (ULONG)pEm->pKan_t_ptr, (ULONG)pEm->pSeq_t_ptr, 0);
    DIV_U(Div, 0x1000, Hokan + 1);  // unsigned divide with a zero check
    End = Joint_move2(pEm, (ULONG)pEm->pKan_t_ptr, (ULONG)pEm->pSeq_t_ptr, (Div) | (Flg << 16));
    if (End != 0)
    {
        return 1;
    }
    Add_speedXZ(pEm, 0, 0);
    return 0;
}

VOID Em_init_super(ENEMY_WORK* pEm)
{
    pEm->Super_vector.vx = 0;
    pEm->Super_vector.vy = 0;
    pEm->Super_vector.vz = 0;
    RotMatrix(&pEm->Super_vector, &pEm->Super_matrix);
}

ULONG Branch(ULONG N, ULONG A, ULONG B, ULONG C)
{
    if (N < A)
    {
        return 0;
    }
    if (N < B)
    {
        return 1;
    }
    if (N < C)
    {
        return 2;
    }
    return 3;
}

ULONG Ck_em_id(ENEMY_WORK* pEm, ENEMY_WORK** ppWk, ULONG Id, ULONG Max)
{
    ULONG total;        // matching-enemy count, also the return value
    ENEMY_WORK* pWk;    // enemy being tested this iteration
    ENEMY_WORK** ppEm;  // walking cursor over G.pEnemy, from slot 0 to G.ppEnemy_end

    total = 0;
    for (ppEm = G.pEnemy; ppEm != G.ppEnemy_end; ppEm++)
    {
        pWk = *ppEm;
        if ((pWk->Be_flg & 1) && pWk->Id == Id && pWk != pEm)
        {
            total++;
            if (ppWk != NULL && Max != 0)
            {
                *ppWk++ = pWk;
                Max--;
            }
        }
    }
    return total;
}

VOID Goto00_super(ENEMY_WORK* pEm, VECTOR* pVec, SHORT Add_dir)
{
    LONG Dir;        // facing-relative turn direction toward pVec, in the super's local axis
    LONG Rot;        // Dir biased by Add_dir, wrapped to 0..0xFFF, tested against the turn step
    SVECTOR Svec;    // super's local "front" axis, rotated into world space
    // Direction_ck's result is always in 0..0xFFF and is used here exactly
    // as returned, unsigned, with no narrowing in between

    Svec = Super_front;
    Rot_vector_super(pEm->Cdir_y, (MATRIX*)pEm->pSuper, &Svec, &Svec);

    switch (Get_axis2((MATRIX*)pEm->pSuper))
    {
    case 0:
        Dir  = Direction_ck(pEm->Pos_x, pEm->Pos_z, pVec->vx, pVec->vz);
        Dir -= Direction_ck(0, 0, Svec.vx, Svec.vz);
        break;
    case 1:
        Dir  = -Direction_ck(pEm->Pos_x, pEm->Pos_z, pVec->vx, pVec->vz);
        Dir += Direction_ck(0, 0, Svec.vx, Svec.vz);
        break;
    case 2:
        Dir  = Direction_ck(pEm->Pos_z, pEm->Pos_y, pVec->vz, pVec->vy);
        Dir -= Direction_ck(0, 0, Svec.vz, Svec.vy);
        break;
    case 3:
        Dir  = -Direction_ck(pEm->Pos_z, pEm->Pos_y, pVec->vz, pVec->vy);
        Dir += Direction_ck(0, 0, Svec.vz, Svec.vy);
        break;
    case 4:
        Dir  = Direction_ck(pEm->Pos_y, pEm->Pos_x, pVec->vy, pVec->vx);
        Dir -= Direction_ck(0, 0, Svec.vy, Svec.vx);
        break;
    case 5:
        Dir  = -Direction_ck(pEm->Pos_y, pEm->Pos_x, pVec->vy, pVec->vx);
        Dir += Direction_ck(0, 0, Svec.vy, Svec.vx);
        break;
    }

    Rot = (Dir + Add_dir) & 0xFFF;
    if (Rot >= Add_dir * 2)
    {
        if (Rot <= 0x800)
        {
            pEm->Cdir_y += Add_dir;
        }
        else
        {
            pEm->Cdir_y -= Add_dir;
        }
    }
}

VOID Goto01_super(ENEMY_WORK* pEm, LONG Dir, SHORT Add_dir)
{
    LONG Rot;        // Dir biased by Add_dir, wrapped to 0..0xFFF, tested against the turn step
    SVECTOR Svec;    // super's local "front" axis, rotated into world space
    // Direction_ck's result is always in 0..0xFFF and is used here exactly
    // as returned, unsigned, with no narrowing in between

    Svec = Super_front;
    Rot_vector_super(pEm->Cdir_y, (MATRIX*)pEm->pSuper, &Svec, &Svec);

    switch (Get_axis2((MATRIX*)pEm->pSuper))
    {
    case 0:
        Dir = Dir - Direction_ck(0, 0, Svec.vx, Svec.vz);
        break;
    case 1:
        Dir = Direction_ck(0, 0, Svec.vx, Svec.vz) - Dir;
        break;
    case 2:
        Dir = Dir - Direction_ck(0, 0, Svec.vz, Svec.vy);
        break;
    case 3:
        Dir = Direction_ck(0, 0, Svec.vz, Svec.vy) - Dir;
        break;
    case 4:
        Dir = Dir - Direction_ck(0, 0, Svec.vy, Svec.vx);
        break;
    case 5:
        Dir = Direction_ck(0, 0, Svec.vy, Svec.vx) - Dir;
        break;
    }

    Rot = (Dir + Add_dir) & 0xFFF;
    if (Rot >= Add_dir * 2)
    {
        if (Rot <= 0x800)
        {
            pEm->Cdir_y += Add_dir;
        }
        else
        {
            pEm->Cdir_y -= Add_dir;
        }
    }
}

VOID Get_parts_world_dir(ENEMY_WORK* pEm, PARTS_W* pParts, SVECTOR* pVec)
{
    pVec->vx = pEm->Cdir_x;
    pVec->vy = pEm->Cdir_y;
    pVec->vz = pEm->Cdir_z;
    for (;;)
    {
        pVec->vx += pParts->Cdir_x;
        pVec->vy += pParts->Cdir_y;
        pVec->vz += pParts->Cdir_z;
        if (pParts == pEm->pSin_parts_ptr)
        {
            break;
        }
        pParts = (PARTS_W*)pParts->pOya_parts;
    }
}
