/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\SPL_AUTO.C
 */

#define _SPL_AUTO_C_

#define EM_SUB_TU_RND_ALT_DECL
#define EM_SUB_TU_GOTO01_ALT_DECL
#define ROOT_CK_TU_ALT_DECL

#include "EM\EM_BE.H"
#include "PL\PL_BE.H"
#include "TYPES.H"
#include <LIBGS.H>
#include <LIBGTE.H>
#include <MEMORY.H>
#include "SPL_AUTO.H"
#include "EM_SUB.H"
#include "ESP.H"
#include "JOINT.H"
#include "MAIN.H"
#include "OMA.H"
#include "PL_WEP.H"
#include "ROOT_CK.H"
#include "SCA.H"
#include "SCE1.H"
#include "SND.H"
#include "SPL.H"
#include "SUB.H"
#include "MATRIX.H"
#include "LIB\DIV_CK.H"
#include "EM\EM_ID.H"
#include "FLAG\FLAG_SPL.H"
#include "FLAG\FLAG_ROOM_PL.H"
#include "FLAG\FLAG_ANIM.H"
#include "FLAG\FLAG_STATUS.H"
#include "FLAG\FLAG_SYSTEM.H"
#include "ITEM\ITEM.H"
#include "PL\PL_ID.H"
#include "SCE\SCE_PLC.H"
#include "SPL\SPL_TBL.H"

// Spl_soba_pos_set (length, angle, angle) triples for SPL_FLG_GOAL_SIDE and _BEHIND; row 1 is for Ids 0x45/0x4F
SHORT Spl_r_pos[2][6] =
{
    { 1000, 1300, -1300, 800, (ANGLE_180 - 128), (ANGLE_180 - 128) },    // 0 //
    { 700, 1100, -1100, 600, (ANGLE_180 + 128), (ANGLE_180 - 128) }      // 1 //
};

#include "SPL\SPL_0E.H"    // position of this include fixes the data order within the object
#include "SPL\SPL_0F.H"    // position of this include fixes the data order within the object

SHORT Em_dir[3];                // direction from the scanning enemy to each near enemy
ENEMY_WORK* pSpl_near_em[3];    // the three nearest enemies, nearest first
USHORT Em_l[3];                 // XZ distance to each near enemy, same index as pSpl_near_em

VOID Spl_Root_ck_sys(register ENEMY_WORK* pEm)
{
    INT dx;          // X offset to the goal
    INT dz;          // Z offset to the goal
    INT sel;         // Spl_r_pos row: 1 for Ids 0x45/0x4F, else 0
    VECTOR vec;      // Root_ck target
    SVECTOR svec;    // Spl_soba_pos_set point

    sel = 0;
    if ((pEm->Id == EMD_45) || (pEm->Id == EMD_4F))
    {
        sel = 1;
    }
    if (!StatFlag(STAT_SUB_PLAYER) || (pEm != G.pEnemy[1]))
    {
        vec.vx = (LONG)pEm->Sce_free2;
        vec.vz = (LONG)pEm->Sce_free3;
        vec.vy = 0;
        Root_ck(pEm, &vec, 0, 0);
        return;
    }
    switch (SplFree(pEm)->Move_flg & SPL_FLG_GOAL_MASK)
    {
    case SPL_FLG_GOAL_SIDE:
        Spl_soba_pos_set(Spl_r_pos[sel][0], Spl_r_pos[sel][1], Spl_r_pos[sel][2], &svec);
        break;
    case SPL_FLG_GOAL_POS:
        vec.vx = (LONG)SplFree(pEm)->Dest_x;
        vec.vy = 0;
        vec.vz = (LONG)SplFree(pEm)->Dest_z;
        goto guide_ck;
    case SPL_FLG_GOAL_BEHIND:
        Spl_soba_pos_set(Spl_r_pos[sel][3], Spl_r_pos[sel][4], Spl_r_pos[sel][5], &svec);
        break;
    default:
        goto guide_ck;
    }
    // one chained assignment per axis; a separate Dest_x/Dest_z store widens the stack frame by 8 bytes per axis
    SplFree(pEm)->Dest_x = vec.vx = svec.vx;
    vec.vy = (LONG)svec.vy;
    SplFree(pEm)->Dest_z = vec.vz = svec.vz;
guide_ck:
    if (Guide_check(vec.vx, vec.vz) == 0xFF)
    {
        SplFree(pEm)->Dest_x = (SHORT)G.Player.Pos_x;
        SplFree(pEm)->Dest_z = (SHORT)G.Player.Pos_z;
        vec.vx = G.Player.Pos_x;
        vec.vz = G.Player.Pos_z;
    }
    Root_ck(pEm, &vec, 0, 0);
    dx = pEm->Pos_x - (INT)SplFree(pEm)->Dest_x;
    dz = pEm->Pos_z - (INT)SplFree(pEm)->Dest_z;
    pEm->pEnemy_neck = &G.Player.Be_flg;
    SplFree(pEm)->Dest_ll = (USHORT)SquareRoot0(dx * dx + dz * dz);
}

VOID Spl_Auto(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    ULONG blink;    // frames with AT_EM_PL set, 7 bits
    CHAR cool;      // frames left before the next shot

    if (AtEm(pEm, AT_EM_PL))
    {
        blink = (UCHAR)((SplFree(pEm)->Blink + 1) & 0x7F);
        SplFree(pEm)->Blink = blink;
        if (0x3C < blink)
        {
            SplFree(pEm)->Blink = blink | 0x80;
        }
    }
    else
    {
        SplFree(pEm)->Blink = 0;
    }
    cool = (CHAR)SplFree(pEm)->Cool;
    if (cool != 0)
    {
        SplFree(pEm)->Cool = (UCHAR)(cool - 1);
    }
    if ((pEm->Id == EMD_45) || (pEm->Id == EMD_4F))
    {
        Sherry_move(pEm, Kan, Seq);
    }
    else
    {
        Aida_move(pEm, Kan, Seq);
    }
}

VOID Aida(register ENEMY_WORK* pEm)
{
}

static VOID Aida_move(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    USHORT type_old;    // move type before the re-check
    ULONG type_bits;    // new move type
    USHORT flg;         // copy of SplFree Move_flg

    Spl_enemy_ck(pEm);
    if (Spl_pos_ck_timer == 0)
    {
        type_old = pEm->Type & PL_TYPE_MOVE_MASK;
        pEm->Type = pEm->Type & PL_TYPE_MOVE_KEEP;
        type_bits = Spl_em_pos_ck(pEm, 3000);
        flg = SplFree(pEm)->Move_flg;
        pEm->Type = pEm->Type | (USHORT)type_bits;
        SplFree(pEm)->Move_flg = flg & ~SPL_FLG_TYPE_CHANGED;
        if (type_old != (pEm->Type & PL_TYPE_MOVE_MASK))
        {
            flg &= ~(SPL_FLG_TYPE_CHANGED | SPL_FLG_GOAL_MASK);
            SplFree(pEm)->Move_flg = flg;
            SplFree(pEm)->Move_flg = flg | Aida_St_pos[pEm->Type & PL_TYPE_MOVE_MASK] | SPL_FLG_TYPE_CHANGED;
        }
        Spl_pos_ck_timer = 0xF;
    }
    else
    {
        Spl_pos_ck_timer--;
    }
    Aida_Move_type[pEm->Type & PL_TYPE_MOVE_MASK](pEm, Kan, Seq);
}

static VOID Aida_Move_type00(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    Aida_mv_br_type00[pEm->Routine_1](pEm);
    Aida_mv_type00[pEm->Routine_1](pEm, Kan, Seq);
}

static VOID Aida_Move_type01(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    Aida_mv_br_type01[pEm->Routine_1](pEm);
    Aida_mv_type00[pEm->Routine_1](pEm, Kan, Seq);
}

static VOID Aida_Move_type02(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    Aida_mv_br_type02[pEm->Routine_1](pEm);
    Aida_mv_type00[pEm->Routine_1](pEm, Kan, Seq);
}

static VOID Aida_Move_type03(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    Aida_mv_br_type03[pEm->Routine_1](pEm);
    Aida_mv_type00[pEm->Routine_1](pEm, Kan, Seq);
}

static VOID Aida_Move_type04(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    Aida_mv_br_type04[pEm->Routine_1](pEm);
    Aida_mv_type00[pEm->Routine_1](pEm, Kan, Seq);
}

static VOID Aida_Move_type05(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    Aida_mv_br_type05[pEm->Routine_1](pEm);
    Aida_mv_type00[pEm->Routine_1](pEm, Kan, Seq);
}

static VOID Aida_Move_type06(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    Aida_mv_br_type06[pEm->Routine_1](pEm);
    Aida_mv_type00[pEm->Routine_1](pEm, Kan, Seq);
}

static VOID Aida_Move_type07(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    Aida_mv_br_type07[pEm->Routine_1](pEm);
    Aida_mv_type00[pEm->Routine_1](pEm, Kan, Seq);
}

static VOID Aida_Move_type08(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    Aida_mv_br_type08[pEm->Routine_1](pEm);
    Aida_mv_type00[pEm->Routine_1](pEm, Kan, Seq);
}

static VOID Aida_Move_type09(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    Aida_mv_br_type09[pEm->Routine_1](pEm);
    Aida_mv_type00[pEm->Routine_1](pEm, Kan, Seq);
}

static VOID Aida_Move_type0a(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    Aida_mv_br_type0a[pEm->Routine_1](pEm);
    Aida_mv_type00[pEm->Routine_1](pEm, Kan, Seq);
}

static VOID Aida_em10_at00_pl(register ENEMY_WORK* pEm, register ULONG Type)
{
    ENEMY_WORK* pYo;    // starts as the nearest enemy

    pYo = pSpl_near_em[0];
    if (SplFree(pEm)->Cool == 0)
    {
        if ((Type & PL_TYPE_MOVE_MASK) == PL_TYPE_MOVE_CDIR)
        {
            pYo = (ENEMY_WORK*)Spl_em_cdir_ck(pEm);
            if (pYo == NULL)
            {
                return;
            }
            if ((pYo->Life < 0) || ((pYo->Type & EM_TYPE_LOW_PRIO_FLG) != 0))
            {
                pYo = (ENEMY_WORK*)Spl_pllock_get(pEm, pYo);
            }
        }
        if ((pYo != NULL) && (pYo->Life >= 0))
        {
            if ((pYo->Type & EM_TYPE_LOW_PRIO_FLG) == 0)
            {
                SplRoutine(pEm, PL_R0_MOVE, PL_R1_MV_AIM, RNO_INIT);
                pEm->pEnemy_ptr = (ULONG*)pYo;
                pEm->Status_flg = (pEm->Status_flg & (USHORT)~STATUS_FLG_AIM_MASK) | STATUS_FLG_AIM_LEVEL;
            }
            else
            {
                if ((pYo->Type & EM_TYPE_AIM_DOWN) == 0)
                {
                    return;
                }
                if ((pYo->Be_flg & EM_BE_HIT_PART0) == 0)
                {
                    return;
                }
                SplRoutine(pEm, PL_R0_MOVE, PL_R1_MV_AIM, RNO_INIT);
                pEm->pEnemy_ptr = (ULONG*)pYo;
                pEm->Status_flg = (pEm->Status_flg & (USHORT)~STATUS_FLG_AIM_MASK) | STATUS_FLG_AIM_DOWN;
            }
        }
    }
}

static VOID Aida_em10_at00_spl(register ENEMY_WORK* pEm)
{
    ENEMY_WORK* pYo;    // starts as the nearest enemy
    USHORT len;         // Em_l[1]

    pYo = pSpl_near_em[0];
    if (SplFree(pEm)->Cool != 0)
    {
        return;
    }
    if ((pYo != NULL) && (pYo->Life >= 0))
    {
        if ((pYo->Type & EM_TYPE_LOW_PRIO_FLG) == 0)
        {
            goto lock_target;
        }
        if (((pYo->Type & EM_TYPE_AIM_DOWN) != 0) && ((pYo->Be_flg & EM_BE_HIT_PART0) != 0))
        {
            SplRoutine(pEm, PL_R0_MOVE, PL_R1_MV_AIM, RNO_INIT);
            pEm->pEnemy_ptr = (ULONG*)pYo;
            pEm->Status_flg = (pEm->Status_flg & (USHORT)~STATUS_FLG_AIM_MASK) | STATUS_FLG_AIM_DOWN;
        }
    }
    pYo = pSpl_near_em[1];
    len = Em_l[1];
    if (pYo == NULL)
    {
        return;
    }
    if (pYo->Life < 0)
    {
        return;
    }
    if ((pYo->Type & EM_TYPE_LOW_PRIO_FLG) != 0)
    {
        return;
    }
    if (len > 2999)
    {
        return;
    }
lock_target:
    SplRoutine(pEm, PL_R0_MOVE, PL_R1_MV_AIM, RNO_INIT);
    pEm->pEnemy_ptr = (ULONG*)pYo;
    pEm->Status_flg = (pEm->Status_flg & (USHORT)~STATUS_FLG_AIM_MASK) | STATUS_FLG_AIM_LEVEL;
}

static VOID Aida_em25_at00_pl(register ENEMY_WORK* pEm, register ULONG Type)
{
    USHORT status;      // Status_flg saved before the routine is reset
    USHORT em_l0;       // Em_l[0]
    ENEMY_WORK* pYo;    // starts as the nearest enemy
    INT dy;             // target Pos_y minus own Pos_y

    em_l0 = Em_l[0];
    pYo = pSpl_near_em[0];
    if ((Type & PL_TYPE_MOVE_MASK) == PL_TYPE_MOVE_CDIR)
    {
        pYo = (ENEMY_WORK*)Spl_em_cdir_ck(pEm);
        if (pYo == NULL)
        {
            return;
        }
        if (pYo->Life >= 0)
        {
            goto height_ck;
        }
        pYo = (ENEMY_WORK*)Spl_pllock_get(pEm, pYo);
    }
    if (pYo == NULL)
    {
        return;
    }
height_ck:
    dy = pYo->Pos_y - pEm->Pos_y;
    if ((pYo->Life >= 0) && (em_l0 < 0x5DC))
    {
        if ((SHORT)dy >= -4999 && (SHORT)dy <= 1999)
        {
            status = pEm->Status_flg;
            SplRoutine(pEm, PL_R0_MOVE, PL_R1_MV_AIM, RNO_INIT);
            pEm->pEnemy_ptr = (ULONG*)pYo;
            pEm->Status_flg = (status & (USHORT)~STATUS_FLG_AIM_MASK) | STATUS_FLG_AIM_LEVEL;
            if ((SHORT)dy >= -4999 && (SHORT)dy <= -2001)
            {
                pEm->Status_flg = (pEm->Status_flg & (USHORT)~STATUS_FLG_AIM_MASK) | STATUS_FLG_AIM_UP;
            }
            if ((SHORT)dy >= -499 && (SHORT)dy <= 1999)
            {
                pEm->Status_flg = (pEm->Status_flg & (USHORT)~STATUS_FLG_AIM_MASK) | STATUS_FLG_AIM_DOWN;
            }
        }
    }
}

static VOID Aida_em25_at00_spl(register ENEMY_WORK* pEm)
{
    USHORT em_l1;          // Em_l[1]
    ENEMY_WORK* pNear0;    // pSpl_near_em[0]
    ENEMY_WORK* pNear1;    // pSpl_near_em[1]
    INT dy;                // second-nearest Pos_y minus own Pos_y
    INT dy0;               // nearest Pos_y minus own Pos_y

    pNear0 = pSpl_near_em[0];
    if (pNear0 != NULL)
    {
        dy0 = pNear0->Pos_y - pEm->Pos_y;
        if ((pNear0->Life >= 0) && ((pNear0->Type & EM_TYPE_LOW_PRIO_FLG) == 0) && ((SHORT)dy0 >= -4999 && (SHORT)dy0 <= 1999))
        {
            SplRoutine(pEm, PL_R0_MOVE, PL_R1_MV_AIM, RNO_INIT);
            pEm->pEnemy_ptr = (ULONG*)pNear0;
            pEm->Status_flg = (pEm->Status_flg & (USHORT)~STATUS_FLG_AIM_MASK) | STATUS_FLG_AIM_LEVEL;
            dy0 = pNear0->Pos_y - pEm->Pos_y;
            if ((SHORT)dy0 >= -4999 && (SHORT)dy0 <= -2001)
            {
                pEm->Status_flg = (pEm->Status_flg & (USHORT)~STATUS_FLG_AIM_MASK) | STATUS_FLG_AIM_UP;
            }
            if ((SHORT)dy0 >= -499 && (SHORT)dy0 <= 1999)
            {
                pEm->Status_flg = (pEm->Status_flg & (USHORT)~STATUS_FLG_AIM_MASK) | STATUS_FLG_AIM_DOWN;
            }
            return;
        }
    }
    pNear1 = pSpl_near_em[1];
    em_l1 = Em_l[1];
    if (pNear1 == NULL)
    {
        return;
    }
    dy = pNear1->Pos_y - pEm->Pos_y;
    if (pNear1->Life < 0)
    {
        return;
    }
    if ((pNear1->Type & EM_TYPE_LOW_PRIO_FLG) != 0)
    {
        return;
    }
    if (em_l1 > 1999)
    {
        return;
    }
    if ((SHORT)dy < -4999 || (SHORT)dy > 1999)
    {
        return;
    }
    SplRoutine(pEm, PL_R0_MOVE, PL_R1_MV_AIM, RNO_INIT);
    pEm->pEnemy_ptr = (ULONG*)pNear1;
    pEm->Status_flg = (pEm->Status_flg & (USHORT)~STATUS_FLG_AIM_MASK) | STATUS_FLG_AIM_LEVEL;
    if ((SHORT)dy >= -4999 && (SHORT)dy <= -2001)
    {
        pEm->Status_flg = (pEm->Status_flg & (USHORT)~STATUS_FLG_AIM_MASK) | STATUS_FLG_AIM_UP;
    }
    if ((SHORT)dy >= -499 && (SHORT)dy <= 1999)
    {
        pEm->Status_flg = (pEm->Status_flg & (USHORT)~STATUS_FLG_AIM_MASK) | STATUS_FLG_AIM_DOWN;
    }
}

static VOID Aida_em26_at00_pl(VOID)
{
}

static VOID Aida_em26_at00_spl(VOID)
{
}

static VOID Aida_mv00_br(register ENEMY_WORK* pEm)
{
    USHORT dist;           // SplFree Dest_ll
    ENEMY_WORK* pNear0;    // pSpl_near_em[0]
    LONG cdir_ck;          // Cdir_ck2 result for the player; 0 allows PL_R1_MV_BACK
    LONG goto_res;         // 0 once the heading is within the step
    INT life_shift;        // Life << 12
    INT life_max;          // Max_life
    INT life_rate;         // Life / Max_life in 1/4096 units

    if (pEm->Routine_2 == RNO_INIT)
    {
        pEm->D_life_u = PL_DLIFE_FINE;
        life_max = pEm->Max_life;
        life_shift = pEm->Life << 12;
        DIV_S(life_rate, life_shift, life_max);  // div with break checks
        if ((G.SaveData.Spl_poison & 1) != 0)
        {
            pEm->D_life_u = PL_DLIFE_CAUTION;
        }
        if (life_rate < 2000)
        {
            pEm->D_life_u = PL_DLIFE_CAUTION;
        }
        if (life_rate < 800)
        {
            pEm->D_life_u = PL_DLIFE_DANGER;
        }
    }
    pNear0 = pSpl_near_em[0];
    if ((pNear0 != NULL) && ((G.Room_player_flg & ROOM_PF_STATE_A) != 0))
    {
        Aida_em_at00_pl[E_A_at_tbl[pNear0->Id - PLD_COUNT]](pEm, pEm->Type);
    }
    goto_res = Goto00_ck(pEm, SplFree(pEm)->Dest_x, SplFree(pEm)->Dest_z, ANGLE_90);
    if ((SplFree(pEm)->Move_flg & SPL_FLG_TYPE_CHANGED) != 0)
    {
        SplRoutine(pEm, PL_R0_MOVE, (goto_res != 0) ? SPL_R1_BACK_GOAL : PL_R1_MV_WALK, RNO_INIT);
        return;
    }
    if (((pEm->Type & PL_TYPE_MOVE_MASK) == PL_TYPE_MOVE_CDIR) && (500 < SplFree(pEm)->Dest_ll))
    {
        SplRoutine(pEm, PL_R0_MOVE, (goto_res != 0) ? SPL_R1_BACK_GOAL : PL_R1_MV_WALK, RNO_INIT);
        return;
    }
    dist = SplFree(pEm)->Dest_ll;
    if (dist >= 0xBB9)
    {
        SplRoutine(pEm, PL_R0_MOVE, (goto_res != 0) ? SPL_R1_BACK_GOAL : PL_R1_MV_WALK, RNO_INIT);
        return;
    }
    if (dist >= 0x1771)
    {
        SplRoutine(pEm, PL_R0_MOVE, (goto_res != 0) ? SPL_R1_FACE_GOAL : PL_R1_MV_RUN, RNO_INIT);
        return;
    }
    if ((pEm->L_pl < 4000) && (G.Player.Routine_1 == PL_R1_MV_RUN))
    {
        cdir_ck = Cdir_ck2(pEm, (ENEMY_WORK*)&G.Player);
        if (cdir_ck == 0)
        {
            goto_res = Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, ANGLE_45);
            if (goto_res == 0)
            {
                SplRoutine(pEm, PL_R0_MOVE, PL_R1_MV_BACK, RNO_INIT);
                return;
            }
        }
    }
    if (pEm->L_pl > 999)
    {
        return;
    }
    if (G.Player.Routine_1 != PL_R1_MV_WALK)
    {
        return;
    }
    cdir_ck = Cdir_ck2(pEm, (ENEMY_WORK*)&G.Player);
    if (cdir_ck != 0)
    {
        return;
    }
    goto_res = Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, ANGLE_45);
    if (goto_res != 0)
    {
        return;
    }
    SplRoutine(pEm, PL_R0_MOVE, PL_R1_MV_BACK, RNO_INIT);
}

static VOID Aida_mv00_br_1(register ENEMY_WORK* pEm)
{
    USHORT dist;           // SplFree Dest_ll
    ENEMY_WORK* pNear0;    // pSpl_near_em[0]
    LONG goto_res;         // 0 once the heading is within the step
    INT life_shift;        // Life << 12
    INT life_max;          // Max_life
    INT life_rate;         // Life / Max_life in 1/4096 units

    pNear0 = pSpl_near_em[0];
    if (pEm->Routine_2 == RNO_INIT)
    {
        pEm->D_life_u = PL_DLIFE_FINE;
        life_max = pEm->Max_life;
        life_shift = pEm->Life << 12;
        DIV_S(life_rate, life_shift, life_max);  // div with break checks
        if ((G.SaveData.Spl_poison & 1) != 0)
        {
            pEm->D_life_u = PL_DLIFE_CAUTION;
        }
        if (life_rate < 2000)
        {
            pEm->D_life_u = PL_DLIFE_CAUTION;
        }
        if (life_rate < 800)
        {
            pEm->D_life_u = PL_DLIFE_DANGER;
        }
    }
    if (pNear0 != NULL)
    {
        Aida_em_at00_spl[E_A_at_tbl[pNear0->Id - PLD_COUNT]](pEm, pEm->Type);
    }
    goto_res = Goto00_ck(pEm, SplFree(pEm)->Dest_x, SplFree(pEm)->Dest_z, ANGLE_90);
    dist = SplFree(pEm)->Dest_ll;
    if (dist >= 0xBB9)
    {
        if (goto_res == 0)
        {
            SplRoutine(pEm, PL_R0_MOVE, PL_R1_MV_WALK, RNO_INIT);
        }
        else
        {
            SplRoutine(pEm, PL_R0_MOVE, SPL_R1_BACK_GOAL, RNO_INIT);
        }
    }
    else
    {
        if (dist < 0x1771)
        {
            return;
        }
        if (goto_res == 0)
        {
            SplRoutine(pEm, PL_R0_MOVE, PL_R1_MV_RUN, RNO_INIT);
        }
        else
        {
            SplRoutine(pEm, PL_R0_MOVE, SPL_R1_FACE_GOAL, RNO_INIT);
        }
    }
}

static VOID Aida_mv00(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    USHORT Pl_taiki_mot[3] = { PL_WMOT_IDLE, PL_WMOT_IDLE_CAUTION, PL_WMOT_IDLE_DANGER };    // idle motion numbers, indexed by D_life_u
    ULONG move;                              // Pl_taiki_mot[D_life_u]

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        move = Pl_taiki_mot[pEm->D_life_u];
        pEm->Routine_2 = PL_MV_LOOP;
        SetMove(pEm, move, 0, PL_HOKAN_NORMAL);
        // fall through
    case PL_MV_LOOP:
        JointMove(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr, JOINT_FWD, 0x200);
        break;
    }
}

static VOID Aida_em10_at01(register ENEMY_WORK* pEm)
{
    ENEMY_WORK* pNear0;    // pSpl_near_em[0]
    USHORT em_l0;          // Em_l[0]

    pNear0 = pSpl_near_em[0];
    em_l0 = Em_l[0];
    if ((SplFree(pEm)->Cool == 0) && (pNear0 != NULL) && (pNear0->Life >= 0))
    {
        if (((pNear0->Type & EM_TYPE_LOW_PRIO_FLG) == 0) && (em_l0 < 0x9C4))
        {
            SplRoutine(pEm, PL_R0_MOVE, PL_R1_MV_AIM, RNO_INIT);
            pEm->pEnemy_ptr = (ULONG*)pNear0;
            pEm->Status_flg = (pEm->Status_flg & (USHORT)~STATUS_FLG_AIM_MASK) | STATUS_FLG_AIM_LEVEL;
        }
        else
        {
            if (pNear0->Life < 0)
            {
                return;
            }
            if ((pNear0->Type & EM_TYPE_AIM_DOWN) == 0)
            {
                return;
            }
            if ((pNear0->Be_flg & EM_BE_HIT_PART0) == 0)
            {
                return;
            }
            SplRoutine(pEm, PL_R0_MOVE, PL_R1_MV_AIM, RNO_INIT);
            pEm->pEnemy_ptr = (ULONG*)pNear0;
            pEm->Status_flg = (pEm->Status_flg & (USHORT)~STATUS_FLG_AIM_MASK) | STATUS_FLG_AIM_DOWN;
        }
    }
}

static VOID Aida_em25_at01(register ENEMY_WORK* pEm)
{
    USHORT em_l0;          // Em_l[0]
    ENEMY_WORK* pNear0;    // pSpl_near_em[0]
    INT dy;                // nearest Pos_y minus own Pos_y

    pNear0 = pSpl_near_em[0];
    em_l0 = Em_l[0];
    if (pNear0 == NULL)
    {
        return;
    }
    dy = pNear0->Pos_y - pEm->Pos_y;
    if ((pNear0->Life >= 0) && ((pNear0->Type & EM_TYPE_LOW_PRIO_FLG) == 0) && (em_l0 < 0x9C4))
    {
        if ((SHORT)dy >= -4999 && (SHORT)dy <= 1999)
        {
            SplRoutine(pEm, PL_R0_MOVE, PL_R1_MV_AIM, RNO_INIT);
            pEm->pEnemy_ptr = (ULONG*)pNear0;
            pEm->Status_flg = (pEm->Status_flg & (USHORT)~STATUS_FLG_AIM_MASK) | STATUS_FLG_AIM_LEVEL;
            if ((SHORT)dy >= -4999 && (SHORT)dy <= -2001)
            {
                pEm->Status_flg = (pEm->Status_flg & (USHORT)~STATUS_FLG_AIM_MASK) | STATUS_FLG_AIM_UP;
            }
            if ((SHORT)dy >= -499 && (SHORT)dy <= 1999)
            {
                pEm->Status_flg = (pEm->Status_flg & (USHORT)~STATUS_FLG_AIM_MASK) | STATUS_FLG_AIM_DOWN;
            }
        }
    }
}

static VOID Aida_em26_at01(VOID)
{
}

static VOID Aida_mv01_br(register ENEMY_WORK* pEm)
{
    USHORT dist;        // SplFree Dest_ll
    ENEMY_WORK* pTa;    // pSpl_near_em[0]
    LONG rnd_a;         // shifted bit picks the turn side
    LONG rnd_b;         // low 2 bits give the shift count
    SHORT s_work;       // Sake_timer count, then the turn offset
    UINT L;             // Em_l[0]

    pTa = pSpl_near_em[0];
    L = (UINT)Em_l[0];
    if ((pEm->Sca_info & SCA_HIT_SOLID) != 0)
    {
        if (((SplFree(pEm)->Move_flg & SPL_FLG_AVOID_TURN) == 0) && ((s_work = SplFree(pEm)->Sake_timer + 1, SplFree(pEm)->Sake_timer = s_work, s_work > 0x3C)))
        {
            SplFree(pEm)->Move_flg = SplFree(pEm)->Move_flg | SPL_FLG_AVOID_TURN;
            rnd_a = Rnd();
            rnd_b = Rnd();
            SplFree(pEm)->Sake_timer = 0x1E;
            s_work = ((rnd_a >> (rnd_b & 3)) & 1) * 0x100 - (ANGLE_180 + 128);
            SplFree(pEm)->Sake_dir = pEm->Cdir_y - s_work;
            return;
        }
        if ((pEm->Sca_info & SCA_HIT_SOLID) != 0)
        {
            goto turn_ck;
        }
    }
    if ((SplFree(pEm)->Move_flg & SPL_FLG_AVOID_TURN) == 0)
    {
        SplFree(pEm)->Sake_timer = 0;
        goto turn_ck;
    }
    goto timer_ck;
turn_ck:
    if ((SplFree(pEm)->Move_flg & SPL_FLG_AVOID_TURN) == 0)
    {
        goto dist_ck;
    }
timer_ck:
    if (SplFree(pEm)->Sake_timer != 0)
    {
        Goto01(pEm, SplFree(pEm)->Sake_dir, 0x28);
        s_work = SplFree(pEm)->Sake_timer - 1;
        SplFree(pEm)->Sake_timer = s_work;
        if (s_work != 0)
        {
            return;
        }
        SplFree(pEm)->Move_flg = SplFree(pEm)->Move_flg & ~SPL_FLG_AVOID_TURN;
        return;
    }
dist_ck:
    if (pTa != NULL)
    {
        if (pEm->D_life_u != PL_DLIFE_FINE)
        {
            Aida_em_at01[E_A_at_tbl[pTa->Id - PLD_COUNT]](pEm, pEm->Type);
        }
        if ((L < 2000) && (L < pEm->L_pl))
        {
            Aida_em_at01[E_A_at_tbl[pTa->Id - PLD_COUNT]](pEm, pEm->Type);
        }
    }
    dist = SplFree(pEm)->Dest_ll;
    if (dist < 300)
    {
        SplRoutine(pEm, PL_R0_MOVE, SPL_R1_FACE_PLAYER, RNO_INIT);
        return;
    }
    if (dist >= 0x1389)
    {
        SplRoutine(pEm, PL_R0_MOVE, PL_R1_MV_RUN, RNO_INIT);
        return;
    }
    if ((dist < 2000) && (G.Player.Routine_1 == PL_R1_MV_RUN) && (Cdir_ck2(pEm, (ENEMY_WORK*)&G.Player) == 0))
    {
        SplRoutine(pEm, PL_R0_MOVE, PL_R1_MV_BACK, RNO_INIT);
        return;
    }
    // each branch calls Goto00 itself; one call after the if/else changes the delay-slot code
    if ((L < 1500) && (Goto00_ck(pEm, pTa->Pos_x, pTa->Pos_z, 1200) == 0) && ((pEm->Sca_info & SCA_HIT_SOLID) == 0))
    {
        Goto00(pEm, pTa->Pos_x, pTa->Pos_z, -40);
    }
    else
    {
        Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 40);
    }
    Oma_Spl_updown_ck(pEm);
}

static VOID Aida_mv01_br_1(register ENEMY_WORK* pEm)
{
    USHORT dist;     // SplFree Dest_ll
    LONG rnd_a;      // shifted bit picks the turn side
    LONG rnd_b;      // low 2 bits give the shift count
    SHORT s_work;    // Sake_timer count, then the turn offset

    if ((pEm->Sca_info & SCA_HIT_SOLID) != 0)
    {
        if (((SplFree(pEm)->Move_flg & SPL_FLG_AVOID_TURN) == 0) && ((s_work = SplFree(pEm)->Sake_timer + 1, SplFree(pEm)->Sake_timer = s_work, s_work > 0x3C)))
        {
            SplFree(pEm)->Move_flg = SplFree(pEm)->Move_flg | SPL_FLG_AVOID_TURN;
            rnd_a = Rnd();
            rnd_b = Rnd();
            SplFree(pEm)->Sake_timer = 0x1E;
            s_work = ((rnd_a >> (rnd_b & 3)) & 1) * 0x100 - (ANGLE_180 + 128);
            SplFree(pEm)->Sake_dir = pEm->Cdir_y - s_work;
            return;
        }
        if ((pEm->Sca_info & SCA_HIT_SOLID) != 0)
        {
            goto turn_ck;
        }
    }
    if ((SplFree(pEm)->Move_flg & SPL_FLG_AVOID_TURN) == 0)
    {
        SplFree(pEm)->Sake_timer = 0;
        goto turn_ck;
    }
    goto timer_ck;
turn_ck:
    if ((SplFree(pEm)->Move_flg & SPL_FLG_AVOID_TURN) == 0)
    {
        goto dist_ck;
    }
timer_ck:
    if (SplFree(pEm)->Sake_timer != 0)
    {
        Goto01(pEm, SplFree(pEm)->Sake_dir, 0x28);
        s_work = SplFree(pEm)->Sake_timer - 1;
        SplFree(pEm)->Sake_timer = s_work;
        if (s_work != 0)
        {
            return;
        }
        SplFree(pEm)->Move_flg = SplFree(pEm)->Move_flg & ~SPL_FLG_AVOID_TURN;
        return;
    }
dist_ck:
    dist = SplFree(pEm)->Dest_ll;
    if (dist < 300)
    {
        SplRoutine(pEm, PL_R0_MOVE, SPL_R1_FACE_PLAYER, RNO_INIT);
        return;
    }
    if (dist >= 0x1389)
    {
        SplRoutine(pEm, PL_R0_MOVE, PL_R1_MV_RUN, RNO_INIT);
        return;
    }
    if ((dist < 2000) && (G.Player.Routine_1 == PL_R1_MV_RUN) && (Cdir_ck2(pEm, (ENEMY_WORK*)&G.Player) == 0))
    {
        SplRoutine(pEm, PL_R0_MOVE, PL_R1_MV_BACK, RNO_INIT);
        return;
    }
    Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x28);
    Oma_Spl_updown_ck(pEm);
}

static VOID Aida_mv01(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    SHORT s_work;    // Spd_x for the wading slow-down
    LONG m_work;
    SHORT Mot[3] = { PL_WMOT_WALK, PL_WMOT_WALK_CAUTION, PL_WMOT_WALK_DANGER };    // walk motion numbers, indexed by D_life_u

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        m_work = Mot[pEm->D_life_u];
        pEm->Routine_2 = PL_MV_LOOP;
        pEm->Timer0 = 0x3C;
        pEm->Timer1 = 0x3C;
        SetMove(pEm, m_work, 0, PL_HOKAN_NORMAL);
        // fall through
    case PL_MV_LOOP:
        Spd_get(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr, JOINT_FWD);
        JointMove(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr, JOINT_FWD, 0x200);
        if (MoveFlag(pEm, SEQ_STEP))
        {
            Snd_se_walk(STEP_WALK, PartsFootMv(pEm), pEm);
        }
        if ((SplFree(pEm)->Dest_ll < 0x5DC) && ((pEm->Sca_info & SCA_HIT_SOLID) != 0))
        {
            if (--pEm->Timer0 == 0)
            {
                SplRoutine(pEm, PL_R0_MOVE, PL_R1_MV_TURN, RNO_INIT);
            }
        }
        else
        {
            pEm->Timer0 = 0x3C;
        }
        if (pEm->L_pl < 0x5DC)
        {
            if (--pEm->Timer1 == 0)
            {
                SplRoutine(pEm, PL_R0_MOVE, PL_R1_MV_TURN, RNO_INIT);
            }
        }
        else
        {
            pEm->Timer1 = 0x3C;
        }
        break;
    }
    if ((INT)pEm->Water < pEm->Ground - 500)
    {
        s_work = pEm->Spd_x;
        pEm->Spd_x = s_work - s_work / 3;
    }
    Add_speedXZ(pEm, 0);
}

static VOID Aida_mv02_br(register ENEMY_WORK* pEm)
{
    ENEMY_WORK* pTa;    // pSpl_near_em[0]
    ULONG L;            // Em_l[0]
    LONG rnd_a;         // shifted bit picks the turn side
    LONG rnd_b;         // low 2 bits give the shift count
    SHORT s_work;       // Sake_timer count, then the turn offset

    pTa = pSpl_near_em[0];
    L = Em_l[0];
    if ((pEm->Sca_info & SCA_HIT_SOLID) != 0)
    {
        if (((SplFree(pEm)->Move_flg & SPL_FLG_AVOID_TURN) == 0) && ((s_work = SplFree(pEm)->Sake_timer + 1, SplFree(pEm)->Sake_timer = s_work, s_work > 0x3C)))
        {
            SplFree(pEm)->Move_flg = SplFree(pEm)->Move_flg | SPL_FLG_AVOID_TURN;
            rnd_a = Rnd();
            rnd_b = Rnd();
            SplFree(pEm)->Sake_timer = 0x0F;
            s_work = ((rnd_a >> (rnd_b & 3)) & 1) * 0x100 - (ANGLE_180 + 128);
            SplFree(pEm)->Sake_dir = pEm->Cdir_y - s_work;
            return;
        }
        if ((pEm->Sca_info & SCA_HIT_SOLID) != 0)
        {
            goto turn_ck;
        }
    }
    if ((SplFree(pEm)->Move_flg & SPL_FLG_AVOID_TURN) == 0)
    {
        SplFree(pEm)->Sake_timer = 0;
        goto turn_ck;
    }
    goto timer_ck;
turn_ck:
    if ((SplFree(pEm)->Move_flg & SPL_FLG_AVOID_TURN) == 0)
    {
        goto dist_ck;
    }
timer_ck:
    if (SplFree(pEm)->Sake_timer != 0)
    {
        Goto01(pEm, SplFree(pEm)->Sake_dir, 0x50);
        s_work = SplFree(pEm)->Sake_timer - 1;
        SplFree(pEm)->Sake_timer = s_work;
        if (s_work != 0)
        {
            return;
        }
        SplFree(pEm)->Move_flg = SplFree(pEm)->Move_flg & ~SPL_FLG_AVOID_TURN;
        return;
    }
dist_ck:
    if (SplFree(pEm)->Dest_ll < 3000)
    {
        SplRoutine(pEm, PL_R0_MOVE, PL_R1_MV_WALK, RNO_INIT);
        return;
    }
    // each branch calls Goto00 itself; one call after the if/else changes the code
    if (L < 2000 && Goto00_ck(pEm, pTa->Pos_x, pTa->Pos_z, ANGLE_90) == 0 && !(pEm->Sca_info & SCA_HIT_SOLID))
    {
        Goto00(pEm, pTa->Pos_x, pTa->Pos_z, -56);
    }
    else
    {
        Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 56);
    }
    Oma_Spl_updown_ck(pEm);
}

static VOID Aida_mv02_br_1(register ENEMY_WORK* pEm)
{
    LONG rnd_a;      // shifted bit picks the turn side
    LONG rnd_b;      // low 2 bits give the shift count
    SHORT s_work;    // Sake_timer count, then the turn offset

    if ((pEm->Sca_info & SCA_HIT_SOLID) != 0)
    {
        if (((SplFree(pEm)->Move_flg & SPL_FLG_AVOID_TURN) == 0) && ((s_work = SplFree(pEm)->Sake_timer + 1, SplFree(pEm)->Sake_timer = s_work, s_work > 0x3C)))
        {
            SplFree(pEm)->Move_flg = SplFree(pEm)->Move_flg | SPL_FLG_AVOID_TURN;
            rnd_a = Rnd();
            rnd_b = Rnd();
            SplFree(pEm)->Sake_timer = 0x0F;
            s_work = ((rnd_a >> (rnd_b & 3)) & 1) * 0x100 - (ANGLE_180 + 128);
            SplFree(pEm)->Sake_dir = pEm->Cdir_y - s_work;
            return;
        }
        if ((pEm->Sca_info & SCA_HIT_SOLID) != 0)
        {
            goto turn_ck;
        }
    }
    if ((SplFree(pEm)->Move_flg & SPL_FLG_AVOID_TURN) == 0)
    {
        SplFree(pEm)->Sake_timer = 0;
        goto turn_ck;
    }
    goto timer_ck;
turn_ck:
    if ((SplFree(pEm)->Move_flg & SPL_FLG_AVOID_TURN) == 0)
    {
        goto dist_ck;
    }
timer_ck:
    if (SplFree(pEm)->Sake_timer != 0)
    {
        Goto01(pEm, SplFree(pEm)->Sake_dir, 0x50);
        s_work = SplFree(pEm)->Sake_timer - 1;
        SplFree(pEm)->Sake_timer = s_work;
        if (s_work != 0)
        {
            return;
        }
        SplFree(pEm)->Move_flg = SplFree(pEm)->Move_flg & ~SPL_FLG_AVOID_TURN;
        return;
    }
dist_ck:
    if (SplFree(pEm)->Dest_ll < 3000)
    {
        SplRoutine(pEm, PL_R0_MOVE, PL_R1_MV_WALK, RNO_INIT);
        return;
    }
    Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x38);
    Oma_Spl_updown_ck(pEm);
}

static VOID Aida_mv02(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    UCHAR mv_no;                          // Pl_run_mot[D_life_u]
    SHORT spd_x;                          // Spd_x for the wading slow-down
    USHORT lr;                            // Snd_se_walk side: PARTS_FOOT_R or _L from the sequence foot bit
    UCHAR Pl_run_mot[3] = { PL_WMOT_RUN, PL_WMOT_RUN_CAUTION, PL_WMOT_RUN_DANGER };    // run motion numbers, indexed by D_life_u

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        mv_no = Pl_run_mot[pEm->D_life_u];
        pEm->Routine_2 = PL_MV_LOOP;
        SetMove(pEm, mv_no, 0, PL_HOKAN_NORMAL);
        // fall through
    case PL_MV_LOOP:
        Spd_get(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr, JOINT_FWD);
        JointMove(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr, JOINT_FWD, 0x200);
        if (MoveFlag(pEm, SEQ_STEP))
        {
            lr = PartsFootMv(pEm);
            Snd_se_walk(STEP_RUN, lr, pEm);
        }
        break;
    }
    if (pEm->Hokan_flg != 0)
    {
        pEm->Spd_x >>= 1;
    }
    if ((INT)pEm->Water < pEm->Ground - 500)
    {
        spd_x = pEm->Spd_x;
        pEm->Spd_x = spd_x - spd_x / 3;
    }
    Add_speedXZ(pEm, 0);
}

static VOID Aida_mv03_br(register ENEMY_WORK* pEm)
{
    if (pEm->Routine_2 == RNO_INIT)
    {
        if ((pEm->Timer1 = Goto00_ck((ENEMY_WORK*)&G.Player, pEm->Pos_x, pEm->Pos_z, 1) * 0x60) == 0)
        {
            pEm->Timer1 = 0x60;
        }
        pEm->Timer2 = 0;
    }
    if ((Goto01_ck(pEm, G.Player.Cdir_y, ANGLE_45) == 0) && ((SCHAR)pEm->Timer2 > 5))
    {
        SplRoutine(pEm, PL_R0_MOVE, PL_R1_MV_STAND, RNO_INIT);
    }
    if ((SCHAR)pEm->Timer2 > 0x78)
    {
        SplRoutine(pEm, PL_R0_MOVE, PL_R1_MV_STAND, RNO_INIT);
    }
    pEm->Cdir_y += pEm->Timer1;
}

static VOID Aida_mv03(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    UCHAR mv_no;                               // Pl_backwalk_mot[D_life_u]
    USHORT lr;                                 // Snd_se_walk side: PARTS_FOOT_R or _L from the sequence foot bit
    UCHAR Pl_backwalk_mot[3] = { PL_MOT_BACK, PL_MOT_BACK_CAUTION, PL_MOT_BACK_CAUTION };    // back-walk motion numbers, indexed by D_life_u

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        mv_no = Pl_backwalk_mot[pEm->D_life_u];
        pEm->Routine_2 = PL_MV_LOOP;
        pEm->Timer2 = 0;
        SetMove(pEm, mv_no, 0, PL_HOKAN_NORMAL);
        if ((pEm->Timer1 = Goto00_ck((ENEMY_WORK*)&G.Player, pEm->Pos_x, pEm->Pos_z, 1) << 7) == 0)
        {
            pEm->Timer1 = 0x80;
        }
        pEm->Timer0 = 0x3C;
        // fall through
    case PL_MV_LOOP:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
        if (MoveFlag(pEm, SEQ_STEP))
        {
            lr = PartsFootMv(pEm);
            Snd_se_walk(STEP_WALK, lr, pEm);
        }
        pEm->Timer2++;
    }
    if (pEm->Hokan_flg != 0)
    {
        pEm->Spd_x >>= 1;
    }
    Add_speedXZ(pEm, 0);
}

static VOID Aida_mv04_br(register ENEMY_WORK* pEm)
{
    if (Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x50) == 0)
    {
        SplRoutine(pEm, PL_R0_MOVE, PL_R1_MV_STAND, RNO_INIT);
    }
    else
    {
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x50);
    }
}

static VOID Aida_mv04(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    SHORT Pl_rot_mot[3] = { PL_WMOT_WALK, PL_WMOT_WALK_CAUTION, PL_WMOT_WALK_DANGER };    // motion numbers, indexed by D_life_u
    UINT mv_no;                           // Pl_rot_mot[D_life_u]

    if (pEm->Routine_2 != RNO_INIT)
    {
        if (pEm->Routine_2 == PL_MV_LOOP)
        {
            goto Joint_run;
        }
        return;
    }
    else
    {
        mv_no = Pl_rot_mot[pEm->D_life_u];
        pEm->Routine_2 = PL_MV_LOOP;
        pEm->Spd_z = *(ULONG*)&pEm->Spd_x = 0;
        SetMove(pEm, mv_no, 0, PL_HOKAN_NORMAL);
    }
Joint_run:
    JointMove(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr, JOINT_FWD, 0x200);
    if (MoveFlag(pEm, SEQ_STEP))
    {
        Snd_se_walk(STEP_WALK, PartsFootMv(pEm), pEm);
    }
}

static VOID Aida_mv05_br(register ENEMY_WORK* pEm)
{
    Aida_mv05_w1_br_tbl[pEm->Routine_2](pEm);
}

static VOID Aida_mv05(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    Aida_mv05_w1(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr);
    if ((pEm->Routine_2 != PL_AIM_RAISE) || (pEm->Hokan_flg == 0))
    {
        Foot_set_pl(pEm, 0, 1);
    }
}

static VOID Aida_mv05_w1(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    Aida_mv05_w1_tbl[pEm->Routine_2](pEm, Kan, Seq);
}

static VOID Aida_mv05_w1_t0_br(VOID)
{
}

static VOID Aida_mv05_w1_t0(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    LONG water;             // Water, 0 = none
    ENEMY_WORK* pTarget;    // pEnemy_ptr
    ULONG joint_res;        // JointMove result, nonzero when the motion ends

    switch (pEm->Routine_3)
    {
    case RNO_INIT:
        pEm->Routine_3 = PL_AIM_RUN;
        SetMove(pEm, PL_WMOT_AIM_RAISE, 0, PL_HOKAN_NORMAL);
        pEm->Timer3 = 6;
        pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH;
        water = (SHORT)pEm->Water;
        SplFree(pEm)->Move_flg = SplFree(pEm)->Move_flg | SPL_FLG_KEEP_AIM;
        if ((water != 0) && (water < pEm->Ground))
        {
            Pl_water(pEm);
        }
        // fall through
    case PL_AIM_RUN:
        pTarget = (ENEMY_WORK*)pEm->pEnemy_ptr;
        if (pTarget != pEm)
        {
            Goto00(pEm, pTarget->Pos_x, pTarget->Pos_z, 0xD8);
        }
        joint_res = JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
        pEm->Routine_3 = pEm->Routine_3 + (CHAR)joint_res;
        break;
    case PL_AIM_RAISE_END:
        *(USHORT*)&pEm->Routine_2 = SetActorSubState(PL_AIM_READY, RNO_INIT);
        pEm->Hokan_flg = PL_HOKAN_NORMAL;
        break;
    default:
        break;
    }
}

static VOID Aida_em10_at05(register ENEMY_WORK* pEm)
{
    SCHAR timer3_next;      // Timer3 after the countdown step; negative once expired
    ENEMY_WORK* pTarget;    // pEnemy_ptr

    pTarget = (ENEMY_WORK*)pEm->pEnemy_ptr;
    if ((pTarget->Damage_cnt == DAMAGE_CNT_NONE) && (pTarget->Life >= 0))
    {
        if ((pTarget->Type & EM_TYPE_LOW_PRIO_FLG) == 0)
        {
            timer3_next = (SCHAR)(pEm->Timer3 - 1);
            pEm->Timer3 = timer3_next;
            if (timer3_next >= 0)
            {
                *(USHORT*)&pEm->Routine_2 = SetActorSubState(PL_AIM_FIRE, RNO_INIT);
                return;
            }
            goto timer3_reset;
        }
        if (((pEm->Type & PL_TYPE_MOVE_NEAR) != 0) && ((pEm->Status_flg & STATUS_FLG_AIM_DOWN) != 0))
        {
            timer3_next = (SCHAR)(pEm->Timer3 - 1);
            pEm->Timer3 = timer3_next;
            if (timer3_next >= 0)
            {
                *(USHORT*)&pEm->Routine_2 = SetActorSubState(PL_AIM_FIRE, RNO_INIT);
                return;
            }
timer3_reset:
            *(USHORT*)&pEm->Routine_2 = SetActorSubState(PL_AIM_FIRE, RNO_INIT);
            pEm->Timer3 = 0x0D;
            return;
        }
        if ((pTarget->Life >= 0) && ((pTarget->Type & EM_TYPE_LOW_PRIO_FLG) == 0))
        {
            return;
        }
    }
    *(USHORT*)&pEm->Routine_2 = SetActorSubState(PL_AIM_LOWER, RNO_INIT);
}

static VOID Aida_mv05_w1_t1_br(register ENEMY_WORK* pEm)
{
    if ((SplFree(pEm)->Move_flg & SPL_FLG_KEEP_AIM) == 0)
    {
        *(USHORT*)&pEm->Routine_2 = SetActorSubState(PL_AIM_LOWER, RNO_INIT);
    }
    else if (((pEm->Status_flg & (STATUS_FLG_AIM_DOWN | STATUS_FLG_AIM_UP)) == 0) || (pEm->Hokan_flg == 0))
    {
        Aida_em_at05[E_A_at_tbl[((ENEMY_WORK*)pEm->pEnemy_ptr)->Id - PLD_COUNT]](pEm, pEm->Type);
    }
}

static VOID Aida_mv05_w1_t1(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    UINT move_no;                 // motion word of the aiming-pose motion
    register SHORT timer0_new;    // Timer0 after the countdown step
    USHORT mot_idx;               // Status_flg >> STATUS_FLG_AIM_SHIFT, index into Gun_taiki_mot
    // aiming-pose motion numbers, indexed by Status_flg >> STATUS_FLG_AIM_SHIFT (1 down, 2 level, 4 up)
    SHORT Gun_taiki_mot[5] =
    {
        0,                  // 0 //
        PL_WMOT_AIM_DOWN,   // 1 //
        PL_WMOT_AIM_LEVEL,  // 2 //
        0,                  // 3 //
        PL_WMOT_AIM_UP,     // 4 //
    };

    mot_idx = pEm->Status_flg >> STATUS_FLG_AIM_SHIFT;
    if (pEm->Routine_3 == RNO_INIT)
    {
        pEm->Routine_3 = PL_AIM_RUN;
        move_no = MOVE_WORD(Gun_taiki_mot[mot_idx], 0, PL_HOKAN_NORMAL);
        pEm->Timer0 = 0x1E;
        SET_MOVE_WORD(pEm, move_no);
    }
    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
    timer0_new = pEm->Timer0 - 1;
    pEm->Timer0 = timer0_new;
    if (timer0_new == 0)
    {
        *(USHORT*)&pEm->Routine_2 = SetActorSubState(PL_AIM_LOWER, RNO_INIT);
    }
}

static VOID Aida_mv05_w1_t2_br(VOID)
{
}

static VOID Aida_mv05_w1_t2(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    UCHAR Tmp_id;    // saved Id; Id is PLD_01 only for the Hand_ck call
    ULONG Ck;        // Weapon_at_ck result; 0 and 0xFF mean no hit
    MATRIX* pmat;    // part 11 work matrix, target of the two effects
    // firing motion numbers, indexed like Gun_taiki_mot
    mv_tbl Gun_at_mot =
    {
        {
            0,                  // 0 //
            PL_WMOT_FIRE_DOWN,  // 1 //
            PL_WMOT_FIRE_LEVEL, // 2 //
            0,                  // 3 //
            PL_WMOT_FIRE_UP,    // 4 //
        }
    };
    SVECTOR Sv;    // Esp_call offset for the two effects

    if (pEm->Routine_3 == RNO_INIT)
    {
        // the table entry is not kept in a local, for code generation
        Tmp_id = pEm->Id;
        pEm->Routine_3 = PL_AIM_RUN;
        SetMove(pEm, Gun_at_mot.w[pEm->Status_flg >> STATUS_FLG_AIM_SHIFT], 0, PL_HOKAN_NORMAL);
        pEm->Id = PLD_01;
        Hand_ck(pEm, pEm->pSin_parts_ptr[0xE].Workm.t[1], ITEM_03);
        pEm->Id = Tmp_id;
        init_Weapon_at(pEm, Pl_weapon_tbl[ITEM_03 - 1] + Gun_jtg_bit[pEm->Be_flg >> EM_BE_AIM_SHIFT]);
        SplFree(pEm)->Move_flg = SplFree(pEm)->Move_flg & ~SPL_FLG_KEEP_AIM;
        if ((pEm->Water != 0) && (pEm->Water < pEm->Ground))
        {
            Pl_water(pEm);
        }
        // pmat is loaded before the Sv stores
        pmat = &pEm->pSin_parts_ptr[0xB].Workm;
        Sv.vx = 0x8A;
        Sv.vy = 0x267;
        Sv.vz = 8;
        EspCall(0x03, 2, 1, 0xE00, 0, pmat, &Sv);
        Esp[EspCall(0x01, 0, 0, 0xE00, 0, pmat, &Sv)].Padd0 = 1;
    }
    Ck = Weapon_at_ck(pEm, WEP_AT(ITEM_03, pEm->Be_flg >> EM_BE_AIM_SHIFT), Pl_weapon_tbl[ITEM_03 - 1] + Gun_jtg_bit[pEm->Be_flg >> EM_BE_AIM_SHIFT]);
    if ((Ck != 0) && (Ck != 0xFF))
    {
        SplFree(pEm)->Move_flg = SplFree(pEm)->Move_flg | SPL_FLG_KEEP_AIM;
    }
    if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200) != 0)
    {
        *(USHORT*)&pEm->Routine_2 = SetActorSubState(PL_AIM_READY, RNO_INIT);
    }
}

static VOID Aida_mv05_w1_t3_br(VOID)
{
}

static VOID Aida_mv05_w1_t3(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    UCHAR neck_flg;    // copy of Neck_flg
    ULONG res;         // JointMove result, nonzero when the motion ends

    if (pEm->Routine_3 == RNO_INIT)
    {
        pEm->Routine_3 = PL_AIM_RUN;
        SetMove(pEm, PL_WMOT_AIM_RAISE, 1, PL_HOKAN_LONG);
    }
    res = JointMove(pEm, Kan, Seq, JOINT_REV, 0x100);
    if (res != 0)
    {
        SplRoutine(pEm, PL_R0_MOVE, PL_R1_MV_STAND, RNO_INIT);
        neck_flg = pEm->Neck_flg;
        SplFree(pEm)->Cool = 0x1E;
        pEm->Neck_flg = neck_flg & ~(NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH);
    }
}

static VOID Aida_mv05_w1_t4_br(VOID)
{
}

static VOID Aida_mv05_w1_t4(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    ULONG res;    // JointMove result, nonzero when the motion ends

    if (pEm->Routine_3 == RNO_INIT)
    {
        pEm->Routine_3 = PL_AIM_RUN;
        SetMove(pEm, PL_WMOT_RELOAD, 0, PL_HOKAN_NORMAL);
    }
    res = JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
    if (res != 0)
    {
        *(USHORT*)&pEm->Routine_2 = SetActorSubState(PL_AIM_READY, RNO_INIT);
    }
}

static VOID Aida_mv05_w1_t5_br(VOID)
{
}

static VOID Aida_mv05_w1_t5(register ENEMY_WORK* pEm)
{
    switch (pEm->Routine_3)
    {
    case RNO_INIT:
        pEm->Routine_3 = PL_AIM_RUN;
        SetMove(pEm, PL_WMOT_AIM_RAISE, 3, PL_HOKAN_LONG);
        // fall through
    case PL_AIM_RUN:
        {
            register ENEMY_WORK* pTa;

            pTa = (ENEMY_WORK*)pEm->pEnemy_ptr;
            Goto00(pEm, pTa->Pos_x, pTa->Pos_z, 0xD8);
            if (Goto00_ck(pEm, pTa->Pos_x, pTa->Pos_z, 0x10) == 0)
            {
                *(USHORT*)&pEm->Routine_2 = SetActorSubState(PL_AIM_READY, RNO_INIT);
            }
        }
        break;
    }
}

static VOID Aida_mv06_br(VOID)
{
}

static VOID Aida_mv06(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    ULONG res;    // JointMove result, nonzero when the motion ends

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, 6, 0, PL_HOKAN_NORMAL);
        pEm->Routine_2 = PL_MV06_KNEEL;
        *(ULONG*)&pEm->Spd_x = 0;
        // fall through
    case PL_MV06_KNEEL:
        res = JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
        pEm->Routine_2 = pEm->Routine_2 + (CHAR)res;
        break;
    case PL_MV06_OPEN_STATUS:
        pEm->Routine_2 = PL_MV06_RISE_START;
        break;
    case PL_MV06_RISE_START:
        SetMove(pEm, 6, 0, PL_HOKAN_NORMAL);
        pEm->Routine_2 = PL_MV06_RISE;
        // fall through
    case PL_MV06_RISE:
        res = JointMove(pEm, Kan, Seq, JOINT_REV, 0x200);
        pEm->Routine_2 = pEm->Routine_2 + (CHAR)res;
        break;
    case PL_MV06_END:
        SplRoutine(pEm, PL_R0_MOVE, PL_R1_MV_STAND, RNO_INIT);
        break;
    }
}

static VOID Aida_mv07_br(VOID)
{
}

VOID Aida_mv07(register ENEMY_WORK* pEm)
{
    UCHAR mv_no;                // Mot[Timer2]
    SHORT timer1_cur;           // Timer1 (remaining step count) after the decrement
    LONG goto_res;              // Goto01_ck result: 0 once facing Timer0
    ULONG res;                  // JointMove result, nonzero when the motion ends
    UCHAR nfloor_new;           // nFloor after the first floor step
    UCHAR Mot[2] = { 0, 3 };    // motion numbers, indexed by Timer2
    USHORT lr;                  // Snd_se_walk side: PARTS_FOOT_R or _L; USHORT for code generation

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, PL_WMOT_WALK, 0, PL_HOKAN_NORMAL);
        pEm->Routine_2 = PL_MV07_APPROACH;
        pEm->Damage_cnt |= DAMAGE_CNT_HOLD;
        // fall through
    case PL_MV07_APPROACH:
        Goto01(pEm, pEm->Timer0, 0x50);
        goto_res = Goto01_ck(pEm, pEm->Timer0, 0x28);
        if (goto_res == 0)
        {
            pEm->Routine_2 = PL_MV07_ENTER;
            Goto01(pEm, pEm->Timer0, 0x50);
        }
        JointMove(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr, JOINT_FWD, 0x200);
        break;
    case PL_MV07_ENTER:
        nfloor_new = (UCHAR)(pEm->nFloor + (CHAR)pEm->Timer1);
        mv_no = Mot[(SCHAR)pEm->Timer2];
        pEm->Routine_2 = PL_MV07_FIRST_STEP;
        pEm->nFloor = nfloor_new;
        SetMove(pEm, mv_no, 0, PL_HOKAN_SHORT);
        if ((SCHAR)pEm->Timer2 != 0)
        {
            pEm->nFloor = (UCHAR)(nfloor_new + (CHAR)pEm->Timer1 * -2);
        }
        // fall through
    case PL_MV07_FIRST_STEP:
        Spd_get(pEm, (ULONG)pEm->pRoom_kan_t_ptr, (ULONG)pEm->pRoom_seq_t_ptr, JOINT_FWD);
        res = JointMove(pEm, (ULONG)pEm->pRoom_kan_t_ptr, (ULONG)pEm->pRoom_seq_t_ptr, JOINT_FWD, 0x400);
        if (res != 0)
        {
            pEm->Routine_2 = PL_MV07_STEPS;
            SetMove(pEm, Mot[(SCHAR)pEm->Timer2] + 1, 0, PL_HOKAN_NONE);
            timer1_cur = pEm->Timer1;
            timer1_cur--;
            pEm->Timer1 = timer1_cur;
            if (timer1_cur == 0)
            {
                pEm->Routine_2 = PL_MV07_LAST_STEP;
                SetMove(pEm, Mot[(SCHAR)pEm->Timer2] + 2, 0, PL_HOKAN_NONE);
            }
        }
        Add_speedXYZ(pEm, 0, 0);
        break;
    case PL_MV07_STEPS:
        Spd_get(pEm, (ULONG)pEm->pRoom_kan_t_ptr, (ULONG)pEm->pRoom_seq_t_ptr, JOINT_FWD);
        res = JointMove(pEm, (ULONG)pEm->pRoom_kan_t_ptr, (ULONG)pEm->pRoom_seq_t_ptr, JOINT_FWD, 0x200);
        if ((res != 0) && ((timer1_cur = pEm->Timer1 - 1, pEm->Timer1 = timer1_cur, timer1_cur == 0)))
        {
            pEm->Routine_2 = PL_MV07_LAST_STEP;
            SetMove(pEm, Mot[(SCHAR)pEm->Timer2] + 2, 0, PL_HOKAN_NONE);
        }
        Add_speedXYZ(pEm, 0, 0);
        break;
    case PL_MV07_LAST_STEP:
        Spd_get(pEm, (ULONG)pEm->pRoom_kan_t_ptr, (ULONG)pEm->pRoom_seq_t_ptr, JOINT_FWD);
        res = JointMove(pEm, (ULONG)pEm->pRoom_kan_t_ptr, (ULONG)pEm->pRoom_seq_t_ptr, JOINT_FWD, 0x200);
        if (res != 0)
        {
            pEm->Be_flg &= ~SC_AT;
            pEm->Damage_cnt &= ~DAMAGE_CNT_HOLD;
            Flg_on(G.SaveData.Room_flg, (UINT)pEm->Set_flg_no);
            pEm->Routine_1 = DEST_IDLE;
            pEm->Routine_2 = RNO_INIT;
        }
        Add_speedXYZ(pEm, 0, 0);
        break;
    default:
        break;
    }
    if (MoveFlag(pEm, SEQ_STEP))
    {
        lr = PartsFootMv(pEm);
        Snd_se_walk(STEP_RUN, lr, pEm);
        G.Room_player_flg |= ROOM_PF_LOUD_STEP;
    }
}

static VOID Aida_mv08_br(VOID)
{
}

VOID Aida_mv08(register ENEMY_WORK* pEm)
{
    USHORT cdir_y;    // Cdir_y read before the damped update
    ULONG res;        // JointMove result, nonzero when the motion ends
    UINT id;          // Id; 0x45 and 0x4F select the Sherry timing

    switch (pEm->Routine_3)
    {
    case RNO_INIT:
        pEm->Routine_3 = PL_MV08_TURN;
        // these stores are overwritten by SetMove
        pEm->Move_no = 6;
        if ((pEm->Routine_2 & PL_R2_CLIMB_DOWN) != 0)
        {
            pEm->Move_no = 7;
        }
        pEm->Hokan_flg = PL_HOKAN_NORMAL;
        pEm->Move_cnt = 0;
        SetMove(pEm, PL_WMOT_WALK, 0, PL_HOKAN_NORMAL);
        pEm->Spd_x = 0x32;
        pEm->Cdir_y = (SHORT)*(USHORT*)&SplClimbDir(pEm);
        pEm->Be_flg |= EM_BE_FALLING;
        // fall through
    case PL_MV08_TURN:
        JointMove(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr, JOINT_FWD, 0x200);
        cdir_y = pEm->Cdir_y;
        pEm->Cdir_y = ((cdir_y & ANGLE_45) != 0) ? cdir_y + ((cdir_y >> 2) & 0xFF) : cdir_y - ((cdir_y >> 2) & 0xFF);
        if ((pEm->Cdir_y & 0x3E0) == 0)
        {
            pEm->Cdir_y &= 0xFF00;
            pEm->Routine_3 = PL_MV08_CLIMB_START;
            if ((pEm->Routine_2 & PL_R2_CLIMB_DOWN) != 0)
            {
                pEm->Routine_3 = RNO_INIT;
                pEm->Routine_1++;
            }
        }
        return;
    case PL_MV08_CLIMB_START:
        pEm->Routine_3 = PL_MV08_CLIMB;
        pEm->Move_no = 6;
        pEm->Hokan_flg = PL_HOKAN_SHORT;
        // fall through
    case PL_MV08_CLIMB:
        if (pEm->Move_cnt == 0x11)
        {
            pEm->Damage_cnt |= DAMAGE_CNT_HOLD;
        }
        id = pEm->Id;
        if ((id == EMD_45) || (id == EMD_4F))
        {
            if (pEm->Move_cnt == 99)
            {
                pEm->Hokan_flg = PL_HOKAN_NONE;
                if (pEm->Id < PLD_COUNT)
                {
                    pEm->Spd_x = Up_add_Spl_tbl[pEm->Id + PLD_COUNT];
                }
                else
                {
                    pEm->Spd_x = Up_add_Spl_tbl[pEm->Id - EMD_40];
                }
                Add_speedXZ(pEm, 0);
                pEm->Pos_y -= 0x708;
                pEm->Ground -= 0x708;
                pEm->nFloor++;
                pEm->Old_x = pEm->Sca_old_x = (SHORT)pEm->Pos_x;
                pEm->Old_z = pEm->Sca_old_z = (SHORT)pEm->Pos_z;
                pEm->Old_y = (SHORT)pEm->Pos_y;
            }
            if (pEm->Move_cnt == 119)
            {
                pEm->Damage_cnt &= ~DAMAGE_CNT_HOLD;
                pEm->Be_flg &= ~EM_BE_FALLING;
            }
        }
        else
        {
            if (pEm->Move_cnt == 0x1D)
            {
                if (pEm->Id < PLD_COUNT)
                {
                    pEm->Spd_x = Up_add_Spl_tbl[pEm->Id + PLD_COUNT];
                }
                else
                {
                    pEm->Spd_x = Up_add_Spl_tbl[pEm->Id - EMD_40];
                }
                Add_speedXZ(pEm, 0);
                pEm->Pos_y -= 0x708;
                pEm->Ground -= 0x708;
                pEm->nFloor++;
                pEm->Old_x = pEm->Sca_old_x = (SHORT)pEm->Pos_x;
                pEm->Old_z = pEm->Sca_old_z = (SHORT)pEm->Pos_z;
                pEm->Old_y = (SHORT)pEm->Pos_y;
            }
            if (pEm->Move_cnt == 49)
            {
                pEm->Damage_cnt &= ~DAMAGE_CNT_HOLD;
                pEm->Be_flg &= ~EM_BE_FALLING;
            }
        }
        res = JointMove(pEm, (ULONG)pEm->pRoom_kan_t_ptr, (ULONG)pEm->pRoom_seq_t_ptr, JOINT_FWD, 0x400);
        pEm->Routine_3 = pEm->Routine_3 + (CHAR)res;
        break;
    case PL_MV08_END:
        if (!StatFlag(STAT_SUB_PLAYER) || (pEm != G.pEnemy[1]))
        {
            UCHAR next_state;    // new Routine_1, stored again after the if/else

            if (pEm->Routine_1 == PL_R1_SCE_CLIMB_WALK)
            {
                next_state = (pEm->Routine_1 = DEST_WALK);
            }
            else
            {
                next_state = (pEm->Routine_1 = DEST_RUN);
            }
            pEm->Routine_1 = next_state;
        }
        else
        {
            pEm->Routine_1 = PL_R1_MV_STAND;
        }
        pEm->Routine_2 = RNO_INIT;
        pEm->Routine_3 = RNO_INIT;
        return;
    }
    if (MoveFlag(pEm, SEQ_STEP))
    {
        Snd_se_walk(STEP_RUN, PartsFootMv(pEm), pEm);
        G.Room_player_flg |= ROOM_PF_LOUD_STEP;
    }
}

static VOID Aida_mv09_br(VOID)
{
}

VOID Aida_mv09(register ENEMY_WORK* pEm)
{
    UCHAR next_state;    // new Routine_1, stored again after the if/else
    UCHAR cnt;           // Move_cnt after Joint_move
    SHORT tick;          // Timer0 before the increment; scales the fall step
    UCHAR tgt;           // Move_cnt at which the descent starts: 0x1D for Ids 0x45/0x4F, else 0x0E
    ULONG res;           // JointMove result, nonzero when the motion ends
    UINT id;             // Id, indexes Down_add_Spl_tbl

    switch (pEm->Routine_3)
    {
    case RNO_INIT:
        pEm->Routine_3 = PL_MV09_STEP_OFF;
        pEm->Move_no = 7;
        pEm->Hokan_flg = PL_HOKAN_NORMAL;
        pEm->Move_cnt = 0;
        pEm->Be_flg |= EM_BE_FALLING;
        // fall through
    case PL_MV09_STEP_OFF:
        JointMove(pEm, (ULONG)pEm->pRoom_kan_t_ptr, (ULONG)pEm->pRoom_seq_t_ptr, JOINT_FWD, 0x200);
        if (pEm->Id == EMD_45 || pEm->Id == EMD_4F)
        {
            cnt = pEm->Move_cnt;
            tgt = 0x1D;
        }
        else
        {
            cnt = pEm->Move_cnt;
            tgt = 0x0E;
        }
        if (cnt == tgt)
        {
            pEm->Routine_3 = PL_MV09_FALL_START;
        }
        break;
    case PL_MV09_FALL_START:
        pEm->Routine_3 = PL_MV09_FALL;
        pEm->Move_no = 8;
        id = pEm->Id;
        pEm->Move_cnt = 0;
        pEm->Hokan_flg = PL_HOKAN_NONE;
        pEm->Timer0 = 0;
        pEm->Damage_cnt |= DAMAGE_CNT_HOLD;
        if (id < PLD_COUNT)
        {
            pEm->Spd_x = Down_add_Spl_tbl[id + PLD_COUNT];
        }
        else
        {
            pEm->Spd_x = Down_add_Spl_tbl[id - EMD_40];
        }
        pEm->Spd_z = 0;
        Add_speedXZ(pEm, 0);
        pEm->Pos_y += 0x226;
        pEm->nFloor -= 1;
        pEm->Old_x = pEm->Sca_old_x = pEm->Pos_x;
        pEm->Old_z = pEm->Sca_old_z = pEm->Pos_z;
        pEm->Old_y = pEm->Pos_y;
        pEm->Timer0 = 5;
        // fall through
    case PL_MV09_FALL:
        tick = pEm->Timer0;
        pEm->Timer0 = tick + 1;
        pEm->Pos_y = pEm->Pos_y + tick * 0x1E;
        pEm->Ground = Sca_get_ground((VECTOR*)&pEm->Pos_x, 400, SCA_PL, SCA_GROUND_MAP);
        pEm->nFloor = (CHAR)(pEm->Pos_y / -0x708);
        pEm->Old_x = pEm->Sca_old_x = pEm->Pos_x;
        pEm->Old_z = pEm->Sca_old_z = pEm->Pos_z;
        pEm->Old_y = pEm->Pos_y;
        Sca_ck_hit((VECTOR*)&pEm->Pos_x, 400, 1 << (pEm->Pos_y / -0x708), SCA_PL);
        JointMove(pEm, (ULONG)pEm->pRoom_kan_t_ptr, (ULONG)pEm->pRoom_seq_t_ptr, JOINT_FWD, 0x200);
        if (pEm->Ground - 300 < pEm->Pos_y)
        {
            pEm->Routine_3 = PL_MV09_LAND_START;
        }
        break;
    case PL_MV09_LAND_START:
        pEm->Routine_3 = PL_MV09_LAND;
        pEm->Move_no = 9;
        if (4 < (pEm->Routine_2 & 0xC))
        {
            pEm->Move_no = 7;
        }
        pEm->Move_cnt = 4;
        pEm->Hokan_flg = PL_HOKAN_NORMAL;
        pEm->Pos_y = pEm->Ground;
        pEm->Damage_cnt &= ~DAMAGE_CNT_HOLD;
        pEm->Be_flg &= ~EM_BE_FALLING;
        Snd_se_walk(STEP_RUN, PARTS_FOOT_R, pEm);
        G.Room_player_flg |= ROOM_PF_LOUD_STEP;
        // fall through
    case PL_MV09_LAND:
        pEm->nFloor = (CHAR)(pEm->Pos_y / -0x708);
        res = JointMove(pEm, (ULONG)pEm->pRoom_kan_t_ptr, (ULONG)pEm->pRoom_seq_t_ptr, JOINT_FWD, 0x200);
        pEm->Routine_3 = pEm->Routine_3 + (CHAR)res;
        break;
    case PL_MV09_END:
        if (!StatFlag(STAT_SUB_PLAYER) || (pEm != G.pEnemy[1]))
        {
            if (pEm->Routine_1 == PL_R1_SCE_DROP_WALK)
            {
                next_state = (pEm->Routine_1 = DEST_WALK);
            }
            else
            {
                next_state = (pEm->Routine_1 = DEST_RUN);
            }
            pEm->Routine_1 = next_state;
        }
        else
        {
            pEm->Routine_1 = PL_R1_MV_STAND;
        }
        pEm->Routine_2 = RNO_INIT;
        pEm->Routine_3 = RNO_INIT;
        break;
    }
}

static VOID Aida_mv0a_br(VOID)
{
}

static VOID Aida_mv_nop_br(VOID)
{
}

static VOID Aida_mv0a(register ENEMY_WORK* pEm)
{
    register SHORT* pCdir = &G.Player.Cdir_y;    // pointer kept for code generation

    if (Goto01_ck(pEm, *pCdir, 0x50) == 0)
    {
        SplRoutine(pEm, PL_R0_MOVE, PL_R1_MV_STAND, RNO_INIT);
    }
    else
    {
        Goto01(pEm, *pCdir, 0xA0);
    }
}

static VOID Aida_mv0b_br(register ENEMY_WORK* pEm)
{
    LONG goto_res;    // 0 once the heading is within the step

    // Cdir_y + 0x800 is passed unnarrowed, so Goto01_ck goes through a function-pointer cast with LONG arguments
    goto_res = ((LONG (*)(ENEMY_WORK*, LONG, LONG))Goto01_ck)(pEm, G.Player.Cdir_y + ANGLE_180, 0x50);
    if (goto_res == 0)
    {
        SplRoutine(pEm, PL_R0_MOVE, PL_R1_MV_STAND, RNO_INIT);
        return;
    }
    Goto01(pEm, G.Player.Cdir_y + ANGLE_180, 0xA0);
}

static VOID Aida_mv0b_nop(VOID)
{
}

static VOID Aida_mv0b_br_1(register ENEMY_WORK* pEm)
{
    USHORT dist;           // SplFree Dest_ll
    USHORT em_l0;          // Em_l[0]
    ENEMY_WORK* pNear0;    // pSpl_near_em[0]

    pNear0 = pSpl_near_em[0];
    em_l0 = Em_l[0];
    if (pEm->Routine_2 == RNO_INIT)
    {
        pEm->Timer0 = 0x3C;
    }
    if (pEm->Timer0 != 0)
    {
        pEm->Timer0--;
    }
    dist = SplFree(pEm)->Dest_ll;
    if (dist < 200)
    {
        SplRoutine(pEm, PL_R0_MOVE, SPL_R1_FACE_PLAYER, RNO_INIT);
    }
    else if ((pEm->Timer0 < 0x1E) && (dist > 1000))
    {
        SplRoutine(pEm, PL_R0_MOVE, SPL_R1_FACE_GOAL, RNO_INIT);
    }
    else
    {
        if ((SplFree(pEm)->Dest_ll > 700) && (G.Player.Spd_x > 100))
        {
            SplRoutine(pEm, PL_R0_MOVE, SPL_R1_FACE_GOAL, RNO_INIT);
        }
        if (pEm->Timer0 == 0)
        {
            SplRoutine(pEm, PL_R0_MOVE, SPL_R1_FACE_GOAL, RNO_INIT);
        }
        if ((em_l0 < 0x5DC) && ((pEm->Sca_info & SCA_HIT_SOLID) == 0))
        {
            Goto00(pEm, pNear0->Pos_x, pEm->Pos_z, 0x30);
        }
        else
        {
            Goto00(pEm, pEm->Dest_x, pEm->Dest_z, -0x30);
        }
    }
}

static VOID Aida_mv0b(register ENEMY_WORK* pEm)
{
    USHORT dist;    // SplFree Dest_ll

    if (pEm->Routine_2 == RNO_INIT)
    {
        pEm->Timer0 = 0x3C;
    }
    if (pEm->Timer0 != 0)
    {
        pEm->Timer0--;
    }
    dist = SplFree(pEm)->Dest_ll;
    if (dist < 200)
    {
        SplRoutine(pEm, PL_R0_MOVE, SPL_R1_FACE_PLAYER, RNO_INIT);
    }
    else if ((pEm->Timer0 < 0x1E) && (dist > 1000))
    {
        SplRoutine(pEm, PL_R0_MOVE, SPL_R1_FACE_GOAL, RNO_INIT);
    }
    else
    {
        if ((SplFree(pEm)->Dest_ll > 700) && (G.Player.Spd_x > 100))
        {
            SplRoutine(pEm, PL_R0_MOVE, SPL_R1_FACE_GOAL, RNO_INIT);
        }
        if (pEm->Timer0 == 0)
        {
            SplRoutine(pEm, PL_R0_MOVE, SPL_R1_FACE_GOAL, RNO_INIT);
        }
        Goto00(pEm, pEm->Dest_x, pEm->Dest_z, -0x30);
    }
}

static VOID Aida_mv0c_br(register ENEMY_WORK* pEm)
{
    LONG goto_res;    // 0 once the heading is within the step

    goto_res = Goto00_ck(pEm, SplFree(pEm)->Dest_x, SplFree(pEm)->Dest_z, 0x50);
    if (goto_res == 0)
    {
        SplRoutine(pEm, PL_R0_MOVE, PL_R1_MV_WALK, RNO_INIT);
    }
    else
    {
        Goto00(pEm, SplFree(pEm)->Dest_x, SplFree(pEm)->Dest_z, 0xA0);
    }
}

static VOID Sherry_move(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    UCHAR Type;         // move type before the re-check
    ULONG type_bits;    // new move type
    USHORT flg;         // copy of SplFree Move_flg

    Spl_enemy_ck(pEm);
    if (Spl_pos_ck_timer == 0)
    {
        Type = pEm->Type & PL_TYPE_MOVE_MASK;
        pEm->Type &= PL_TYPE_MOVE_KEEP;
        type_bits = Spl_em_pos_ck(pEm, 3000);
        flg = SplFree(pEm)->Move_flg;
        pEm->Type = pEm->Type | (USHORT)type_bits;
        SplFree(pEm)->Move_flg = flg & ~SPL_FLG_TYPE_CHANGED;
        if (Type != (pEm->Type & PL_TYPE_MOVE_MASK))
        {
            flg &= ~(SPL_FLG_TYPE_CHANGED | SPL_FLG_GOAL_MASK);
            SplFree(pEm)->Move_flg = flg;
            SplFree(pEm)->Move_flg = flg | Sherry_St_pos[pEm->Type & PL_TYPE_MOVE_MASK] | SPL_FLG_TYPE_CHANGED;
        }
        Spl_pos_ck_timer = 0xF;
    }
    else
    {
        Spl_pos_ck_timer--;
    }
    Sherry_Move_type[pEm->Type & PL_TYPE_MOVE_MASK](pEm, Kan, Seq);
}

static VOID Sherry_Move_type00(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    Sherry_mv_br_type00[pEm->Routine_1](pEm);
    if (pEm->Routine_1 == PL_R1_MV_STAND)
    {
        Sherry_mv00(pEm, Kan, Seq);
    }
    else
    {
        Aida_mv_type00[pEm->Routine_1](pEm, Kan, Seq);
    }
}

static VOID Sherry_Move_type01(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    Sherry_mv_br_type01[pEm->Routine_1](pEm);
    if (pEm->Routine_1 == PL_R1_MV_STAND)
    {
        Sherry_mv00(pEm, Kan, Seq);
    }
    else
    {
        Aida_mv_type00[pEm->Routine_1](pEm, Kan, Seq);
    }
}

static VOID Sherry_Move_type02(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    Sherry_mv_br_type02[pEm->Routine_1](pEm);
    if (pEm->Routine_1 == PL_R1_MV_STAND)
    {
        Sherry_mv00(pEm, Kan, Seq);
    }
    else
    {
        Aida_mv_type00[pEm->Routine_1](pEm, Kan, Seq);
    }
}

static VOID Sherry_Move_type03(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    Sherry_mv_br_type03[pEm->Routine_1](pEm);
    if (pEm->Routine_1 == PL_R1_MV_STAND)
    {
        Sherry_mv00(pEm, Kan, Seq);
    }
    else
    {
        Aida_mv_type00[pEm->Routine_1](pEm, Kan, Seq);
    }
}

static VOID Sherry_Move_type04(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    Sherry_mv_br_type04[pEm->Routine_1](pEm);
    if (pEm->Routine_1 == PL_R1_MV_STAND)
    {
        Sherry_mv00(pEm, Kan, Seq);
    }
    else
    {
        Aida_mv_type00[pEm->Routine_1](pEm, Kan, Seq);
    }
}

static VOID Sherry_Move_type05(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    Sherry_mv_br_type05[pEm->Routine_1](pEm);
    if (pEm->Routine_1 == PL_R1_MV_STAND)
    {
        Sherry_mv00(pEm, Kan, Seq);
    }
    else
    {
        Aida_mv_type00[pEm->Routine_1](pEm, Kan, Seq);
    }
}

static VOID Sherry_Move_type06(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    Sherry_mv_br_type06[pEm->Routine_1](pEm);
    if (pEm->Routine_1 == PL_R1_MV_STAND)
    {
        Sherry_mv00(pEm, Kan, Seq);
    }
    else
    {
        Aida_mv_type00[pEm->Routine_1](pEm, Kan, Seq);
    }
}

static VOID Sherry_Move_type07(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    Sherry_mv_br_type07[pEm->Routine_1](pEm);
    if (pEm->Routine_1 == PL_R1_MV_STAND)
    {
        Sherry_mv00(pEm, Kan, Seq);
    }
    else
    {
        Aida_mv_type00[pEm->Routine_1](pEm, Kan, Seq);
    }
}

static VOID Sherry_Move_type08(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    Sherry_mv_br_type08[pEm->Routine_1](pEm);
    if (pEm->Routine_1 == PL_R1_MV_STAND)
    {
        Sherry_mv00(pEm, Kan, Seq);
    }
    else
    {
        Aida_mv_type00[pEm->Routine_1](pEm, Kan, Seq);
    }
}

static VOID Sherry_Move_type09(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    Sherry_mv_br_type09[pEm->Routine_1](pEm);
    if (pEm->Routine_1 == PL_R1_MV_STAND)
    {
        Sherry_mv00(pEm, Kan, Seq);
    }
    else
    {
        Aida_mv_type00[pEm->Routine_1](pEm, Kan, Seq);
    }
}

static VOID Sherry_Move_type0a(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    Sherry_mv_br_type0a[pEm->Routine_1](pEm);
    if (pEm->Routine_1 == PL_R1_MV_STAND)
    {
        Sherry_mv00(pEm, Kan, Seq);
    }
    else
    {
        Aida_mv_type00[pEm->Routine_1](pEm, Kan, Seq);
    }
}

static VOID Sherry_mv00_br(register ENEMY_WORK* pEm)
{
    ENEMY_WORK* pNear0;    // pSpl_near_em[0]
    USHORT L;              // Em_l[0]
    LONG goto_res;         // Goto00_ck toward the goal, nonzero while off by more than the step
    INT life_shift;        // Life << 12
    INT life_max;          // Max_life
    INT life_rate;         // Life / Max_life in 1/4096 units

    pNear0 = pSpl_near_em[0];
    L = Em_l[0];
    goto_res = Goto00_ck(pEm, SplFree(pEm)->Dest_x, SplFree(pEm)->Dest_z, ANGLE_90);
    if (pEm->Routine_2 == RNO_INIT)
    {
        pEm->D_life_u = PL_DLIFE_FINE;
        life_max = pEm->Max_life;
        life_shift = pEm->Life << 12;
        DIV_S(life_rate, life_shift, life_max);  // div with break checks
        if ((G.SaveData.Spl_poison & 1) != 0)
        {
            pEm->D_life_u = PL_DLIFE_CAUTION;
        }
        if (life_rate < 2000)
        {
            pEm->D_life_u = PL_DLIFE_CAUTION;
        }
        if (life_rate < 800)
        {
            pEm->D_life_u = PL_DLIFE_DANGER;
        }
    }
    if ((SPL_FLG(pEm) & SPL_FLG_LEFT_BEHIND) != 0)
    {
        if ((pNear0 != NULL) && (L < 6000))
        {
            SplRoutine(pEm, PL_R0_MOVE, PL_R1_MV_WALK, RNO_INIT);
        }
        if (SPL_DIST(pEm) > 2999)
        {
            return;
        }
        if (pEm->Routine_2 == SHERRY_STAND_CROUCH_WAIT)
        {
            pEm->Routine_2 = SHERRY_STAND_RISE;
        }
        if (pEm->Routine_2 != SHERRY_STAND_IDLE)
        {
            return;
        }
        pEm->Routine_2 = RNO_INIT;
        SPL_FLG(pEm) &= ~SPL_FLG_LEFT_BEHIND;
        return;
    }
    if (SPL_DIST(pEm) < 8000)
    {
        if (SPL_DIST(pEm) > 0x5DC)
        {
            if (goto_res != 0)
            {
                SplRoutine(pEm, PL_R0_MOVE, SPL_R1_BACK_GOAL, RNO_INIT);
            }
            else
            {
                SplRoutine(pEm, PL_R0_MOVE, PL_R1_MV_WALK, RNO_INIT);
            }
            return;
        }
        if (SPL_DIST(pEm) > 2000)
        {
            if (goto_res != 0)
            {
                SplRoutine(pEm, PL_R0_MOVE, SPL_R1_FACE_GOAL, RNO_INIT);
            }
            else
            {
                SplRoutine(pEm, PL_R0_MOVE, PL_R1_MV_RUN, RNO_INIT);
            }
            return;
        }
    }
    else
    {
        SPL_FLG(pEm) |= SPL_FLG_LEFT_BEHIND;
        pEm->Timer0 = 0;
        SPL_FLG(pEm) &= ~SPL_FLG_AVOID_TURN;
    }
    if ((SPL_DIST(pEm) < 200) && (pEm->Routine_2 < SHERRY_STAND_SIDE_START))
    {
        SplRoutine(pEm, PL_R0_MOVE, PL_R1_MV_STAND, SHERRY_STAND_SIDE_START);
    }
    if ((SPL_DIST(pEm) > 400) && (pEm->Routine_2 >= SHERRY_STAND_SIDE_START))
    {
        SplRoutine(pEm, PL_R0_MOVE, PL_R1_MV_STAND, RNO_INIT);
    }
}

static VOID Sherry_mv00(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    USHORT u_work;                  // SplFree Dest_ll
    LONG goto_res;                  // Goto00_ck result toward the player; its sign picks the turn-side motion
    UCHAR neck_flg;                 // Neck_flg with the lock bits cleared
    ULONG res;                      // JointMove result, nonzero when the motion ends
    USHORT Mot[3] = { PL_WMOT_IDLE, PL_WMOT_IDLE_CAUTION, PL_WMOT_IDLE_DANGER };    // idle motion numbers, indexed by D_life_u

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, Mot[pEm->D_life_u], 0, PL_HOKAN_NORMAL);
        pEm->Routine_2 = SHERRY_STAND_IDLE;
        pEm->Neck_flg &= ~(NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH);
        if ((SPL_FLG(pEm) & SPL_FLG_LEFT_BEHIND) != 0)
        {
            SetMove(pEm, 6, 0, PL_HOKAN_NORMAL);
            pEm->Routine_2 = SHERRY_STAND_CROUCH;
            *(ULONG*)&pEm->Spd_x = 0;
            pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH;
            if ((pEm->Water != 0) && (pEm->Water < pEm->Ground - 500))
            {
                SetMove(pEm, Mot[pEm->D_life_u], 0, PL_HOKAN_NORMAL);
                pEm->Routine_2 = SHERRY_STAND_IDLE;
            }
            break;
        }
        // fall through
    case SHERRY_STAND_IDLE:
        JointMove(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr, JOINT_FWD, 0x200);
        break;
    case SHERRY_STAND_SIDE_START:
        goto_res = Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 1);
        SetMove(pEm, 9, 0, PL_HOKAN_NORMAL);
        if ((goto_res << 16) < 0)
        {
            SetMove(pEm, 11, 0, PL_HOKAN_NORMAL);
        }
        pEm->Routine_2 = SHERRY_STAND_SIDE;
        pEm->Timer3 = 0;
        // fall through
    case SHERRY_STAND_SIDE:
        res = JointMove(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr, JOINT_FWD, 0x200);
        if ((res != 0) && (pEm->Timer3 == 0))
        {
            pEm->Timer3 = 1;
            pEm->Move_no++;
        }
        break;
    case SHERRY_STAND_CROUCH:
        res = JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
        pEm->Routine_2 = pEm->Routine_2 + (CHAR)res;
        break;
    case SHERRY_STAND_CROUCH_WAIT:
        u_work = SplFree(pEm)->Dest_ll;
        neck_flg = pEm->Neck_flg & ~(NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH);
        pEm->Neck_flg = neck_flg;
        if (u_work > 6000)
        {
            pEm->Neck_flg = neck_flg | NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH;
        }
        SetMove(pEm, 6, 0, PL_HOKAN_NORMAL);
        break;
    case SHERRY_STAND_RISE:
        res = JointMove(pEm, Kan, Seq, JOINT_REV, 0x200);
        pEm->Routine_2 = pEm->Routine_2 + (CHAR)res;
        break;
    case SHERRY_STAND_RISE_END:
        pEm->Routine_2 = RNO_INIT;
        SPL_FLG(pEm) &= ~SPL_FLG_LEFT_BEHIND;
        break;
    }
}

static VOID Sherry_mv01_br(register ENEMY_WORK* pEm)
{
    USHORT dist;        // SplFree Dest_ll
    ENEMY_WORK* pTa;    // pSpl_near_em[0]
    ULONG L;            // Em_l[0]
    LONG rnd_a;         // shifted bit picks the turn side
    LONG rnd_b;         // low 2 bits give the shift count
    SHORT s_work;       // Sake_timer count, then the turn offset

    pTa = pSpl_near_em[0];
    L = Em_l[0];
    if ((pEm->Sca_info & SCA_HIT_SOLID) != 0)
    {
        if (((SplFree(pEm)->Move_flg & SPL_FLG_AVOID_TURN) == 0) && ((s_work = SplFree(pEm)->Sake_timer + 1, SplFree(pEm)->Sake_timer = s_work, s_work > 0x3C)))
        {
            {
                SplFree(pEm)->Move_flg = SplFree(pEm)->Move_flg | SPL_FLG_AVOID_TURN;
                rnd_a = Rnd();
                rnd_b = Rnd();
                SplFree(pEm)->Sake_timer = 0x0F;
                s_work = ((rnd_a >> (rnd_b & 3)) & 1) * 0x100 - (ANGLE_180 + 128);
                SplFree(pEm)->Sake_dir = pEm->Cdir_y - s_work;
                if ((pTa != NULL) && (L < 3000))
                {
                    s_work = Direction_ck(pEm->Pos_x, pEm->Pos_z, pTa->Pos_x, pTa->Pos_z);
                    SplFree(pEm)->Sake_dir = s_work;
                    SplFree(pEm)->Sake_timer = 0x1E;
                }
                SplRoutine(pEm, PL_R0_MOVE, PL_R1_MV_RUN, RNO_INIT);
                return;
            }
        }
    }
    if ((pEm->Sca_info & SCA_HIT_SOLID) == 0)
    {
        if ((SplFree(pEm)->Move_flg & SPL_FLG_AVOID_TURN) == 0)
        {
            SplFree(pEm)->Sake_timer = 0;
        }
    }
    if ((SplFree(pEm)->Move_flg & SPL_FLG_LEFT_BEHIND) != 0)
    {
        if (pTa != NULL)
        {
            if (L < 5000)
            {
                SplRoutine(pEm, PL_R0_MOVE, PL_R1_MV_RUN, RNO_INIT);
                return;
            }
            if (L > 7000)
            {
                SplRoutine(pEm, PL_R0_MOVE, PL_R1_MV_STAND, RNO_INIT);
                return;
            }
            Goto00(pEm, pTa->Pos_x, pTa->Pos_z, -40);
        }
        if (SplFree(pEm)->Dest_ll < 4000)
        {
            SplFree(pEm)->Move_flg = SplFree(pEm)->Move_flg & ~SPL_FLG_LEFT_BEHIND;
        }
        return;
    }
    dist = SplFree(pEm)->Dest_ll;
    if (dist > 8000)
    {
        SplRoutine(pEm, PL_R0_MOVE, PL_R1_MV_STAND, RNO_INIT);
        SplFree(pEm)->Move_flg |= SPL_FLG_LEFT_BEHIND;
        pEm->Timer0 = 0;
        SplFree(pEm)->Move_flg &= ~SPL_FLG_AVOID_TURN;
        return;
    }
    if (dist < 0x96)
    {
        SplRoutine(pEm, PL_R0_MOVE, SPL_R1_FACE_PLAYER, RNO_INIT);
        return;
    }
    if (dist >= 0x7D1)
    {
        SplRoutine(pEm, PL_R0_MOVE, PL_R1_MV_RUN, RNO_INIT);
        return;
    }
    if ((dist < 2000) && (G.Player.Routine_1 == PL_R1_MV_RUN) && (Cdir_ck2(pEm, (ENEMY_WORK*)&G.Player) == 0))
    {
        SplRoutine(pEm, PL_R0_MOVE, PL_R1_MV_BACK, RNO_INIT);
        return;
    }
    if (pTa != NULL)
    {
        if ((L < 0x5DC) && (Goto00_ck(pEm, pTa->Pos_x, pTa->Pos_z, 0x4B0) == 0) && ((pEm->Sca_info & SCA_HIT_SOLID) == 0))
        {
            Goto00(pEm, pTa->Pos_x, pTa->Pos_z, -40);
        }
        else
        {
            Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 40);
        }
    }
    else
    {
        Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 40);
    }
    Oma_Spl_updown_ck(pEm);
}

static VOID Sherry_mv02_br(register ENEMY_WORK* pEm)
{
    ENEMY_WORK* pNear0;    // pSpl_near_em[0]
    USHORT em_l0;          // Em_l[0]
    LONG rnd_a;            // shifted bit picks the turn side
    LONG rnd_b;            // low 2 bits give the shift count
    SHORT s_work;          // Sake_timer count, then the turn offset

    pNear0 = pSpl_near_em[0];
    em_l0 = Em_l[0];
    if ((pEm->Sca_info & SCA_HIT_SOLID) != 0)
    {
        if ((SplFree(pEm)->Move_flg & SPL_FLG_AVOID_TURN) == 0)
        {
            s_work = SplFree(pEm)->Sake_timer + 1;
            SplFree(pEm)->Sake_timer = s_work;
            if (s_work > 0x3C)
            {
                SplFree(pEm)->Move_flg = SplFree(pEm)->Move_flg | SPL_FLG_AVOID_TURN;
                rnd_a = Rnd();
                rnd_b = Rnd();
                SplFree(pEm)->Sake_timer = 0x0F;
                s_work = ((rnd_a >> (rnd_b & 3)) & 1) * 0x100 - (ANGLE_180 + 128);
                SplFree(pEm)->Sake_dir = pEm->Cdir_y - s_work;
                if ((pNear0 != NULL) && (em_l0 < 3000))
                {
                    s_work = Direction_ck(pEm->Pos_x, pEm->Pos_z, pNear0->Pos_x, pNear0->Pos_z);
                    SplFree(pEm)->Sake_dir = s_work;
                    SplFree(pEm)->Sake_timer = 0x1E;
                }
                SplRoutine(pEm, PL_R0_MOVE, PL_R1_MV_RUN, RNO_INIT);
                return;
            }
        }
    }
    if ((pEm->Sca_info & SCA_HIT_SOLID) == 0)
    {
        if ((SplFree(pEm)->Move_flg & SPL_FLG_AVOID_TURN) == 0)
        {
            SplFree(pEm)->Sake_timer = 0;
        }
    }
    if ((SplFree(pEm)->Move_flg & SPL_FLG_AVOID_TURN) != 0)
    {
        if (SplFree(pEm)->Sake_timer != 0)
        {
            Goto01(pEm, SplFree(pEm)->Sake_dir, 0x50);
            if (--SplFree(pEm)->Sake_timer != 0)
            {
                return;
            }
            SplFree(pEm)->Move_flg = SplFree(pEm)->Move_flg & ~SPL_FLG_AVOID_TURN;
            return;
        }
    }
    if ((SplFree(pEm)->Move_flg & SPL_FLG_LEFT_BEHIND) != 0)
    {
        if (pNear0 != NULL)
        {
            if (em_l0 > 7000)
            {
                SplRoutine(pEm, PL_R0_MOVE, PL_R1_MV_STAND, RNO_INIT);
                return;
            }
            Goto00(pEm, pNear0->Pos_x, pNear0->Pos_z, -0x38);
        }
        if (SplFree(pEm)->Dest_ll < 3000)
        {
            SplFree(pEm)->Move_flg &= ~SPL_FLG_LEFT_BEHIND;
        }
        return;
    }
    if (SplFree(pEm)->Dest_ll > 8000)
    {
        SplRoutine(pEm, PL_R0_MOVE, PL_R1_MV_STAND, RNO_INIT);
        SplFree(pEm)->Move_flg |= SPL_FLG_LEFT_BEHIND;
        pEm->Timer0 = 0;
        SplFree(pEm)->Move_flg &= ~SPL_FLG_AVOID_TURN;
        return;
    }
    if (SplFree(pEm)->Dest_ll < 1000)
    {
        SplRoutine(pEm, PL_R0_MOVE, PL_R1_MV_WALK, RNO_INIT);
        return;
    }
    if (pNear0 != NULL)
    {
        if ((em_l0 < 2000) && (Goto00_ck(pEm, pNear0->Pos_x, pNear0->Pos_z, ANGLE_90) == 0) && ((pEm->Sca_info & SCA_HIT_SOLID) == 0))
        {
            Goto00(pEm, pNear0->Pos_x, pNear0->Pos_z, -72);
        }
        else
        {
            Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 72);
        }
    }
    else
    {
        Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 72);
    }
    Oma_Spl_updown_ck(pEm);
}

static VOID Spl_nop_br(VOID)
{
}

static VOID Sherry_mv06_br(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    ULONG res;    // JointMove result, nonzero when the motion ends

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, 6, 0, PL_HOKAN_NORMAL);
        pEm->Routine_2 = PL_MV06_KNEEL;
        *(ULONG*)&pEm->Spd_x = 0;
        // fall through
    case PL_MV06_KNEEL:
        res = JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
        pEm->Routine_2 = pEm->Routine_2 + (CHAR)res;
        break;
    case PL_MV06_OPEN_STATUS:
        pEm->Routine_2 = PL_MV06_RISE_START;
        break;
    case PL_MV06_RISE_START:
        SetMove(pEm, 6, 0, PL_HOKAN_NORMAL);
        pEm->Routine_2 = PL_MV06_RISE;
        // fall through
    case PL_MV06_RISE:
        res = JointMove(pEm, Kan, Seq, JOINT_REV, 0x200);
        pEm->Routine_2 = pEm->Routine_2 + (CHAR)res;
        break;
    case PL_MV06_END:
        SplRoutine(pEm, PL_R0_MOVE, PL_R1_MV_STAND, RNO_INIT);
        break;
    }
}

static VOID Sherry_mv06(register ENEMY_WORK* pEm)
{
    register SHORT* pDir = &G.Player.Cdir_y;    // pointer kept for code generation

    if (Goto01_ck(pEm, *pDir, 0x50) == 0)
    {
        SplRoutine(pEm, PL_R0_MOVE, PL_R1_MV_STAND, RNO_INIT);
    }
    else
    {
        Goto01(pEm, *pDir, 0xA0);
    }
}

static VOID Sherry_mv0b_br(register ENEMY_WORK* pEm)
{
    USHORT dist;           // SplFree Dest_ll
    USHORT em_l0;          // Em_l[0]
    ENEMY_WORK* pNear0;    // pSpl_near_em[0]

    pNear0 = pSpl_near_em[0];
    em_l0 = Em_l[0];
    if (pEm->Routine_2 == RNO_INIT)
    {
        pEm->Timer0 = 0x32;
    }
    if (pEm->Timer0 != 0)
    {
        pEm->Timer0--;
    }
    dist = SplFree(pEm)->Dest_ll;
    if (dist < 100)
    {
        SplRoutine(pEm, PL_R0_MOVE, SPL_R1_FACE_PLAYER, RNO_INIT);
    }
    else if ((pEm->Timer0 < 0x1E) && (dist > 1000))
    {
        SplRoutine(pEm, PL_R0_MOVE, SPL_R1_FACE_GOAL, RNO_INIT);
    }
    else
    {
        if (pEm->Timer0 == 0)
        {
            SplRoutine(pEm, PL_R0_MOVE, SPL_R1_FACE_GOAL, RNO_INIT);
        }
        if ((em_l0 < 0x5DC) && ((pEm->Sca_info & SCA_HIT_SOLID) == 0))
        {
            Goto00(pEm, pNear0->Pos_x, pEm->Pos_z, 0x30);
        }
        else
        {
            Goto00(pEm, pEm->Dest_x, pEm->Dest_z, -0x30);
        }
    }
}

VOID Spl_dm00(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    ULONG res;    // JointMove result, nonzero when the motion ends

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, 5, 0, PL_HOKAN_SHORT);
        pEm->Routine_2 = PL_DM_PLAY;
        *(ULONG*)&pEm->Spd_x = 0;
        pEm->Spd_z = 0;
        pEm->Damage_cnt |= DAMAGE_CNT_HOLD;
        pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH;
        Snd_se_enem(0, pEm);
        pEm->Be_flg &= ~EM_BE_FALLING;
    case PL_DM_PLAY:
        res = JointMove(pEm, Kan, Seq, JOINT_FWD, 0x400);
        pEm->Routine_2 = pEm->Routine_2 + (CHAR)res;
        break;
    case PL_DM_END:
        SplRoutine(pEm, PL_R0_MOVE, PL_R1_MV_STAND, RNO_INIT);
        pEm->Damage_cnt = DAMAGE_CNT_NONE;
        pEm->Neck_flg &= ~(NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH);
        break;
    }
}

VOID Spl_dm01(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    ULONG res;    // JointMove result, nonzero when the motion ends
    LONG v;       // Spd_x/Spd_y word: Spd_x -200 or 200, Spd_y -1 for -200

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        pEm->Routine_2 = PL_DM_PLAY;
        pEm->Spd_z = 0;
        SetMove(pEm, (pEm->Routine_1 & 1) + 3, 0, PL_HOKAN_SHORT);
        v = (pEm->Routine_1 & 1) * 400 - 200;
        *(LONG*)&pEm->Spd_x = v;    // Spd_x low half, Spd_y high half
        pEm->Damage_cnt |= DAMAGE_CNT_HOLD;
        pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH;
        ((CODE_PTR)Snd_se_enem)(pEm->Routine_2 - 1, pEm);
        pEm->Be_flg &= ~EM_BE_FALLING;
        // fall through
    case PL_DM_PLAY:
        if (pEm->Hokan_flg != 0)
        {
            Add_speedXZ(pEm, 0);
        }
        res = JointMove(pEm, Kan, Seq, JOINT_FWD, 0x400);
        pEm->Routine_2 = pEm->Routine_2 + (CHAR)res;
        break;
    case PL_DM_END:
        SplRoutine(pEm, PL_R0_MOVE, PL_R1_MV_STAND, RNO_INIT);
        pEm->Damage_cnt = DAMAGE_CNT_NONE;
        pEm->Neck_flg &= ~(NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH);
        break;
    default:
        break;
    }
}

VOID Spl_die00(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    ULONG res;    // JointMove result, nonzero when the motion ends

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, 2, 0, PL_HOKAN_NORMAL);
        pEm->Routine_2 = PL_DIE_FALL;
        *(ULONG*)&pEm->Spd_x = 0;
        pEm->Spd_z = 0;
        pEm->Neck_flg = NECK_FLG_DISABLE;
        pEm->Damage_cnt |= DAMAGE_CNT_HOLD;
        Snd_se_enem(3, pEm);
        G.System_flg |= SYS_GAME_OVER;
        // fall through
    case PL_DIE_FALL:
        res = JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
        pEm->Routine_2 = pEm->Routine_2 + (CHAR)res;
        break;
    case PL_DIE_END:
        SplRoutine(pEm, PL_R0_DEAD, PL_R1_DEAD_START, RNO_INIT);
        break;
    default:
        break;
    }
    if (pEm->Hokan_flg == 0)
    {
        Foot_set_pl(pEm, 0, 1);
    }
}

VOID Aida_before(register ENEMY_WORK* pEm)
{
    Aida_Jh_move(pEm);
}

VOID Aida_after(register ENEMY_WORK* pEm)
{
}

ULONG Spl_soba_pos_set(SHORT ll, SHORT dir, SHORT dir2, SVECTOR* pPos)
{
    MATRIX Tm;       // rotation about Y
    SVECTOR Tsv0;    // Y rotation angle (player Cdir_y plus dir or dir2)
    SVECTOR Tsv1;    // offset of length ll along X, before rotation
    SVECTOR Tsv2;    // rotated offset for dir
    SVECTOR Tsv3;    // rotated offset for dir2
    ULONG L_max;     // distance from G.pEm to the best candidate so far
    ULONG Tmp;       // distance from G.pEm to the dir2 candidate
    SHORT dx;        // X offset from G.pEm to the candidate position
    SHORT dz;        // Z offset from G.pEm to the candidate position

    // the cast view keeps this access direct, so the address is not cached across the calls below
    Tsv0.vy = (*(GLOBAL*)(CHAR*)&G).Player.Cdir_y + dir;
    Tsv0.vx = Tsv0.vz = 0;
    RotMatrix(&Tsv0, &Tm);
    Tsv1.vx = ll;
    Tsv1.vy = Tsv1.vz = 0;
    ApplyMatrixSV(&Tm, &Tsv1, &Tsv2);
    dx = G.pEm->Pos_x - (Tsv2.vx + G.Player.Pos_x);
    dz = G.pEm->Pos_z - (Tsv2.vz + G.Player.Pos_z);
    L_max = SquareRoot0((SHORT)dx * (SHORT)dx + (SHORT)dz * (SHORT)dz);
    Tsv0.vy = G.Player.Cdir_y + dir2;
    RotMatrix(&Tsv0, &Tm);
    ApplyMatrixSV(&Tm, &Tsv1, &Tsv3);
    dx = G.pEm->Pos_x - (Tsv3.vx + G.Player.Pos_x);
    dz = G.pEm->Pos_z - (Tsv3.vz + G.Player.Pos_z);
    Tmp = SquareRoot0((SHORT)dx * (SHORT)dx + (SHORT)dz * (SHORT)dz);
    pPos->vx = Tsv2.vx + G.Player.Pos_x;
    pPos->vz = Tsv2.vz + G.Player.Pos_z;
    if (Tmp < L_max)
    {
        pPos->vx = Tsv3.vx + G.Player.Pos_x;
        pPos->vz = Tsv3.vz + G.Player.Pos_z;
        L_max = Tmp;
    }
    return L_max;
}

VOID Spl_enemy_ck(register ENEMY_WORK* pEm)
{
    GLOBAL* pG = &G;             // alias of G
    ENEMY_WORK** ppEm;           // walks the enemy slot pointers from G.pEnemy[2]
    LONG x;                      // X offset from pEm to the scanned enemy
    LONG z;                      // Z offset from pEm to the scanned enemy
    ULONG L0max = 0x7FFFFFFF;    // distance to the nearest enemy so far
    ULONG L1max = 0x7FFFFFFF;    // distance to the second-nearest enemy so far
    ULONG L2max = 0x7FFFFFFF;    // distance to the third-nearest enemy so far
    ULONG Dist;                  // distance from pEm to the scanned enemy
    ULONG res;                   // Sca_ck_line result: 0 when the line of sight is clear
    ENEMY_WORK* pAem;
    ENEMY_WORK* pNear_em[3] = { NULL, NULL, NULL };    // three nearest visible enemies, nearest first

    pSpl_near_em[0] = NULL;
    pSpl_near_em[1] = NULL;
    pSpl_near_em[2] = NULL;

    if (pG->Enemy_num != 0)
    {
        ppEm = &pG->pEnemy[2];
        // every branch advances ppEm itself
        do
        {
            pAem = *ppEm;
            if (!(pAem->Be_flg & EM_BE_ENABLED))
            {
                ppEm++;
                continue;
            }
            if (pAem->Type & (EM_TYPE_STOP_FLG | EM_TYPE_SCE_FLG))
            {
                ppEm++;
                continue;
            }

            x = pAem->Pos_x - pEm->Pos_x;
            z = pAem->Pos_z - pEm->Pos_z;
            Dist = SquareRoot0(x * x + z * z);
            pAem->L_spl = Dist;

            res = Sca_ck_line(pEm->pSin_parts_ptr[pEm->Neck_no].Workm.t, pAem->pSin_parts_ptr[pAem->Neck_no].Workm.t, SCA_ESP | SCA_WEP, SCA_LINE_3D);
            if (res == 0 && pAem->Life >= 0)
            {
                if (Dist < L0max)
                {
                    L2max = L1max;
                    pNear_em[2] = pNear_em[1];
                    L1max = L0max;
                    pNear_em[1] = pNear_em[0];
                    pNear_em[0] = pAem;
                    ppEm++;
                    L0max = Dist;
                    continue;
                }

                if (Dist < L1max)
                {
                    L2max = L1max;
                    pNear_em[2] = pNear_em[1];
                    pNear_em[1] = pAem;
                    ppEm++;
                    L1max = Dist;
                    continue;
                }

                if (Dist < L2max)
                {
                    pNear_em[2] = pAem;
                    ppEm++;
                    L2max = Dist;
                    continue;
                }
            }

            ppEm++;
        } while (ppEm != pG->ppEnemy_end);

        Em_l[0] = L0max;
        Em_l[1] = L1max;
        Em_l[2] = L2max;

        pSpl_near_em[0] = pNear_em[0];
        pSpl_near_em[1] = pNear_em[1];
        pSpl_near_em[2] = pNear_em[2];

        if (pNear_em[0] != NULL)
        {
            Em_dir[0] = Direction_ck(pEm->Pos_x, pEm->Pos_z, pNear_em[0]->Pos_x, pNear_em[0]->Pos_z);
            pNear_em[0]->L_spl |= L_SPL_RANK1;
            pNear_em[0]->Dir_spl = (Em_dir[0] + ANGLE_180) & ANGLE_MASK;
        }

        if (pNear_em[1] != NULL)
        {
            Em_dir[1] = Direction_ck(pEm->Pos_x, pEm->Pos_z, pNear_em[1]->Pos_x, pNear_em[1]->Pos_z);
            pNear_em[1]->L_spl |= L_SPL_RANK2;
            pNear_em[1]->Dir_spl = (Em_dir[1] + ANGLE_180) & ANGLE_MASK;
        }

        if (pNear_em[2] != NULL)
        {
            Em_dir[2] = Direction_ck(pEm->Pos_x, pEm->Pos_z, pNear_em[2]->Pos_x, pNear_em[2]->Pos_z);
            pNear_em[2]->L_spl |= L_SPL_RANK3;
            pNear_em[2]->Dir_spl = (Em_dir[2] + ANGLE_180) & ANGLE_MASK;
        }
    }
}

ULONG Spl_em_pos_ck(register ENEMY_WORK* pEm, register ULONG Lim)
{
    LONG goto_res;    // 0 when within the step
    ENEMY_WORK* pNear;
    ULONG ret_bits;    // SPL_EM_* bits
    ULONG near_cnt;    // number of non-NULL pSpl_near_em slots
    ULONG cnt;
    ULONG lim_cnt;    // number of near enemies closer than Lim
    ULONG j;          // index of the near enemy being tested

    ret_bits = 0;
    near_cnt = 0;
    cnt = 3;
    do
    {
        if (pSpl_near_em[cnt - 1] != 0)
        {
            near_cnt++;
        }
    } while (--cnt != 0);
    lim_cnt = 0;
    cnt = near_cnt - 1;
    if (near_cnt != 0)
    {
        j = 0;
        do
        {
            pNear = pSpl_near_em[j];
            if (Em_l[j] < Lim)
            {
                goto_res = Goto00_ck(pEm, pNear->Pos_x, pNear->Pos_z, ANGLE_90);
                if (goto_res == 0)
                {
                    ret_bits |= SPL_EM_SELF_AHEAD;
                }
                else
                {
                    ret_bits |= SPL_EM_SELF_BEHIND;
                }
                lim_cnt++;
            }
            goto_res = Goto00_ck(&G.Player, pNear->Pos_x, pNear->Pos_z, ANGLE_90);
            if (goto_res == 0)
            {
                ret_bits |= SPL_EM_PL_AHEAD;
            }
            else
            {
                ret_bits |= SPL_EM_PL_BEHIND;
            }
            j++;
        } while (cnt-- > 0);
    }
    if (near_cnt == 0)
    {
        return 0;
    }
    // some Em_l is below Lim; ret_bits >> 15 is 2 (ahead), 4 (behind) or 6 (both)
    if ((ret_bits & SPL_EM_SELF_MASK) != 0)
    {
        if (lim_cnt > 1)
        {
            return (ret_bits >> 15) + 3;
        }
        return (ret_bits >> 15) - 1;
    }
    if (near_cnt < 2)
    {
        return ret_bits * 2;
    }
    return ret_bits * 2 + 4;
}

ULONG Spl_em_cdir_ck(register ENEMY_WORK* pEm)
{
    // Ok_lim and Ng_lim are never lowered, so both distance tests pass and a later slot replaces an earlier one
    register UINT Ok_lim = 0x7FFFFFFF;    // distance limit for the ahead candidate
    register UINT Ng_lim = 0x7FFFFFFF;    // distance limit for the other candidate
    LONG goto_res;                        // 0 when within the step
    ENEMY_WORK* pNear;
    USHORT* pDist;          // walks Em_l in step with ppNear
    ENEMY_WORK** ppNear;    // walks pSpl_near_em
    INT idx;
    ENEMY_WORK* pCdirOk;    // last near enemy with goto_res 0
    ENEMY_WORK* pCdirNg;    // last near enemy with goto_res nonzero

    pCdirOk = NULL;
    pCdirNg = NULL;
    idx = 2;
    pDist = Em_l;
    ppNear = pSpl_near_em;
    // the NULL test is an if with an else-break, to keep the slot load out of the loop tail
    do
    {
        pNear = *ppNear;
        if (pNear != NULL)
        {
            goto_res = Goto00_ck(pEm, pNear->Pos_x, pNear->Pos_z, ANGLE_90);
            if (goto_res == 0)
            {
                if (*pDist < Ok_lim)
                {
                    pCdirOk = pNear;
                }
            }
            else if (*pDist < Ng_lim)
            {
                pCdirNg = pNear;
            }
            pDist++;
            ppNear++;
        }
        else
        {
            break;
        }
    } while (idx-- != 0);
    if (pCdirOk != NULL)
    {
        return (ULONG)pCdirOk;
    }
    return (ULONG)pCdirNg;
}

ULONG Spl_pllock_get(register ENEMY_WORK* pEm, register ENEMY_WORK* pYo)
{
    ULONG found_pl;    // 1 once the player's current target is among the near enemies
    ENEMY_WORK* pNear;
    ENEMY_WORK** ppNear;    // walks pSpl_near_em
    INT idx;
    ENEMY_WORK* pRet;    // neither the player's target nor pYo
    ULONG** ppPl;        // address of G.Player.pEnemy_ptr, kept for the loop

    found_pl = 0;
    pRet = NULL;
    idx = 2;
    ppPl = &G.Player.pEnemy_ptr;
    ppNear = pSpl_near_em;
    do
    {
        pNear = *ppNear;
        if (pNear != NULL)
        {
            if ((ENEMY_WORK*)*ppPl == pNear)
            {
                ppNear++;
                found_pl = 1;
                continue;
            }
            else if (pYo != pNear)
            {
                pRet = pNear;
            }
        }
        ppNear++;
    } while (idx-- != 0);
    if (pRet != NULL)
    {
        return (ULONG)pRet;
    }
    if (found_pl != 0)
    {
        return (ULONG)G.Player.pEnemy_ptr;
    }
    return 0;
}

ULONG Spl_life_down(register ENEMY_WORK* pEm, register LONG Down_life, register ULONG Mode)
{
    ENEMY_WORK* pSpl;    // G.pEnemy[1]

    pSpl = G.pEnemy[1];
    if (pSpl->Damage_cnt != DAMAGE_CNT_NONE)
    {
        return pSpl->Damage_cnt;
    }
    pSpl->Life -= Down_life;
    G.SaveData.Spl_life -= Down_life;
    SplRoutine(pSpl, PL_R0_DAMAGE, PL_R1_DM_FLINCH_0, RNO_INIT);
    if (Mode & 2)
    {
        pSpl->Routine_1 = PL_R1_DM_STAGGER_0;
    }
    pSpl->Routine_1 += Cdir_ck(pEm, pSpl);
    if (Mode & 1)
    {
        if (pSpl->Life < 0)
        {
            pSpl->Life = 0;
            G.SaveData.Spl_life = 0;
        }
        return 0;
    }
    // Mode non-zero with bit 0 clear: no return statement
    if (Mode == 0)
    {
        if (pSpl->Life < 0)
        {
            SplRoutine(pSpl, PL_R0_DIE, PL_R1_DIE, RNO_INIT);
            return 2;
        }
        return 0;
    }
}
