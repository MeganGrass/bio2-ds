/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\SPL_AUTO.C
 */
#include "DEF\TYPES.H"
#include "CD.H"
#include "MAIN.H"
#include "PL_WEP2.H"
#include <LIBGPU.H>
#include <LIBGS.H>
#include <LIBGTE.H>
#include <MEMORY.H>
#include "SPL_AUTO.H"
#include "EM_SUB.H"
#include "ESP.H"
#include "JOINT.H"
#include "OMA.H"
#include "PL_WEP.H"
#include "ROOT_CK.H"
#include "SCA.H"
#include "SND.H"
#include "SPL.H"
#include "SUB.H"
#include "ESP_R.H"
#include "DEF\RND.H"
#include "DEF\FLAG.H"
#include "DEF\DIV_CK.H"
#include "SPL_TBL.H"

// Spl_pos_ck_timer is file-local state; every function prototype is declared in SPL_AUTO.H.
static UCHAR Spl_pos_ck_timer;

VOID Spl_Root_ck_sys(register ENEMY_WORK* pEm)
{
    INT dx;    // X offset from pEm to its goal
    INT dz;    // Z offset from pEm to its goal
    INT sel;    // Spl_r_pos row: 1 for the Sherry set (Id 0x45/0x4F), else 0
    VECTOR vec;    // destination handed to Root_ck
    SVECTOR svec;    // position picked beside the player by Spl_soba_pos_set

    sel = 0;
    if ((pEm->Id == 0x45) || (pEm->Id == 0x4F))
    {
        sel = 1;
    }
    if (((G.Status_flg & STAT_SUB_PLAYER) == 0) || (pEm != G.pEnemy[1]))
    {
        vec.vx = (LONG)pEm->Sce_free2;
        vec.vz = (LONG)pEm->Sce_free3;
        vec.vy = 0;
        Root_ck(pEm, &vec, 0, 0);
        return;
    }
    switch (SPL_FREE(pEm)->Flg & 3)
    {
    case 0:
        Spl_soba_pos_set(Spl_r_pos[sel][0], Spl_r_pos[sel][1], Spl_r_pos[sel][2], &svec);
        break;
    case 1:
        vec.vx = (LONG)SPL_FREE(pEm)->Goal_x;
        vec.vy = 0;
        vec.vz = (LONG)SPL_FREE(pEm)->Goal_z;
        goto guide_ck;
    case 2:
        Spl_soba_pos_set(Spl_r_pos[sel][3], Spl_r_pos[sel][4], Spl_r_pos[sel][5], &svec);
        break;
    default:
        goto guide_ck;
    }
    /*
        Goal_x/Goal_z and vec.vx/vec.vz are stored from one chained assignment per axis; splitting the
        Goal_x/Goal_z store into its own statement widens this function's stack frame by 8 bytes per axis.
    */
    SPL_FREE(pEm)->Goal_x = vec.vx = svec.vx;
    vec.vy = (LONG)svec.vy;
    SPL_FREE(pEm)->Goal_z = vec.vz = svec.vz;
guide_ck:
    if (((LONG (*)())Guide_check)(vec.vx, vec.vz) == 0xFF)
    {
        SPL_FREE(pEm)->Goal_x = (SHORT)G.Player.Pos_x;
        SPL_FREE(pEm)->Goal_z = (SHORT)G.Player.Pos_z;
        vec.vx = G.Player.Pos_x;
        vec.vz = G.Player.Pos_z;
    }
    Root_ck(pEm, &vec, 0, 0);
    dx = pEm->Pos_x - (INT)SPL_FREE(pEm)->Goal_x;
    dz = pEm->Pos_z - (INT)SPL_FREE(pEm)->Goal_z;
    pEm->pEnemy_neck = &G.Player.Be_flg;
    SPL_FREE(pEm)->Dist = (USHORT)SquareRoot0(dx * dx + dz * dz);
}

VOID Spl_Auto(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    ULONG blink;    // 7-bit counter of consecutive frames with At_em_flg bit 15 set; bit 7 stored once it exceeds 0x3C
    CHAR cool;    // remaining cool-down frames before the next attack lock

    if (pEm->At_em_flg & 0x8000)
    {
        blink = (UCHAR)((SPL_FREE(pEm)->Blink + 1) & 0x7F);
        SPL_FREE(pEm)->Blink = blink;
        if (0x3C < blink)
        {
            SPL_FREE(pEm)->Blink = blink | 0x80;
        }
    }
    else
    {
        SPL_FREE(pEm)->Blink = 0;
    }
    cool = (CHAR)SPL_FREE(pEm)->Cool;
    if (cool != 0)
    {
        SPL_FREE(pEm)->Cool = (UCHAR)(cool - 1);
    }
    if ((pEm->Id == 0x45) || (pEm->Id == 0x4F))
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
    USHORT type_old;    // Type & 0xF before the position re-check
    ULONG type_bits;    // new position bits from Spl_em_pos_ck
    USHORT flg;    // working copy of SPL_FREE Flg

    Spl_enemy_ck(pEm);
    if (Spl_pos_ck_timer == 0)
    {
        type_old = pEm->Type & 0xF;
        pEm->Type = pEm->Type & 0xFF00;
        type_bits = Spl_em_pos_ck(pEm, 3000);
        flg = SPL_FREE(pEm)->Flg;
        pEm->Type = pEm->Type | (USHORT)type_bits;
        SPL_FREE(pEm)->Flg = flg & 0x7FFF;
        if (type_old != (pEm->Type & 0xF))
        {
            flg &= 0x7FFC;
            SPL_FREE(pEm)->Flg = flg;
            SPL_FREE(pEm)->Flg = flg | Aida_St_pos[pEm->Type & 0xF] | 0x8000;
        }
        Spl_pos_ck_timer = 0xF;
    }
    else
    {
        // Timer is not zero here: it counts down by one for the next frame.
        Spl_pos_ck_timer--;
    }
    ((CODE_PTR)(Aida_Move_type[pEm->Type & 0xF]))(pEm, Kan, Seq);
}

static VOID Aida_Move_type00(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    ((CODE_PTR)(Aida_mv_br_type00[pEm->Routine_1]))(pEm);
    ((CODE_PTR)(Aida_mv_type00[pEm->Routine_1]))(pEm, Kan, Seq);
}

static VOID Aida_Move_type01(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    ((CODE_PTR)(Aida_mv_br_type01[pEm->Routine_1]))(pEm);
    ((CODE_PTR)(Aida_mv_type00[pEm->Routine_1]))(pEm, Kan, Seq);
}

static VOID Aida_Move_type02(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    ((CODE_PTR)(Aida_mv_br_type02[pEm->Routine_1]))(pEm);
    ((CODE_PTR)(Aida_mv_type00[pEm->Routine_1]))(pEm, Kan, Seq);
}

static VOID Aida_Move_type03(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    ((CODE_PTR)(Aida_mv_br_type03[pEm->Routine_1]))(pEm);
    ((CODE_PTR)(Aida_mv_type00[pEm->Routine_1]))(pEm, Kan, Seq);
}

static VOID Aida_Move_type04(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    ((CODE_PTR)(Aida_mv_br_type04[pEm->Routine_1]))(pEm);
    ((CODE_PTR)(Aida_mv_type00[pEm->Routine_1]))(pEm, Kan, Seq);
}

static VOID Aida_Move_type05(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    ((CODE_PTR)(Aida_mv_br_type05[pEm->Routine_1]))(pEm);
    ((CODE_PTR)(Aida_mv_type00[pEm->Routine_1]))(pEm, Kan, Seq);
}

static VOID Aida_Move_type06(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    ((CODE_PTR)(Aida_mv_br_type06[pEm->Routine_1]))(pEm);
    ((CODE_PTR)(Aida_mv_type00[pEm->Routine_1]))(pEm, Kan, Seq);
}

static VOID Aida_Move_type07(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    ((CODE_PTR)(Aida_mv_br_type07[pEm->Routine_1]))(pEm);
    ((CODE_PTR)(Aida_mv_type00[pEm->Routine_1]))(pEm, Kan, Seq);
}

static VOID Aida_Move_type08(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    ((CODE_PTR)(Aida_mv_br_type08[pEm->Routine_1]))(pEm);
    ((CODE_PTR)(Aida_mv_type00[pEm->Routine_1]))(pEm, Kan, Seq);
}

static VOID Aida_Move_type09(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    ((CODE_PTR)(Aida_mv_br_type09[pEm->Routine_1]))(pEm);
    ((CODE_PTR)(Aida_mv_type00[pEm->Routine_1]))(pEm, Kan, Seq);
}

static VOID Aida_Move_type0a(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    ((CODE_PTR)(Aida_mv_br_type0a[pEm->Routine_1]))(pEm);
    ((CODE_PTR)(Aida_mv_type00[pEm->Routine_1]))(pEm, Kan, Seq);
}

static VOID Aida_em10_at00_pl(register ENEMY_WORK* pEm, register ULONG Type)
{
    ENEMY_WORK* pYo;    // attack target candidate; starts as the nearest enemy

    pYo = pSpl_near_em[0];
    if (SPL_FREE(pEm)->Cool == 0)
    {
        if ((Type & 0xF) == 10)
        {
            pYo = (ENEMY_WORK*)Spl_em_cdir_ck(pEm);
            if (pYo == NULL)
            {
                return;
            }
            if ((pYo->Life < 0) || ((pYo->Type & 0x2000) != 0))
            {
                pYo = (ENEMY_WORK*)Spl_pllock_get(pEm, pYo);
            }
        }
        if ((pYo != NULL) && (pYo->Life >= 0))
        {
            if ((pYo->Type & 0x2000) == 0)
            {
                SPL_SET_ROUTINE(pEm, 0x0501);
                pEm->pEnemy_ptr = (ULONG*)pYo;
                pEm->Status_flg = (pEm->Status_flg & 0x1FFF) | 0x4000;
            }
            else
            {
                if ((pYo->Type & 1) == 0)
                {
                    return;
                }
                if ((pYo->Be_flg & 0x4000000) == 0)
                {
                    return;
                }
                SPL_SET_ROUTINE(pEm, 0x0501);
                pEm->pEnemy_ptr = (ULONG*)pYo;
                pEm->Status_flg = (pEm->Status_flg & 0x1FFF) | 0x2000;
            }
        }
    }
}

static VOID Aida_em10_at00_spl(register ENEMY_WORK* pEm)
{
    ENEMY_WORK* pYo;    // attack target candidate; starts as the nearest enemy
    USHORT len;    // distance to the second-nearest enemy (Em_l[1])

    pYo = pSpl_near_em[0];
    if (SPL_FREE(pEm)->Cool != 0)
    {
        return;
    }
    if ((pYo != NULL) && (pYo->Life >= 0))
    {
        if ((pYo->Type & 0x2000) == 0)
        {
            goto lock_target;
        }
        if (((pYo->Type & 1) != 0) && ((pYo->Be_flg & 0x4000000) != 0))
        {
            SPL_SET_ROUTINE(pEm, 0x0501);
            pEm->pEnemy_ptr = (ULONG*)pYo;
            pEm->Status_flg = (pEm->Status_flg & 0x1FFF) | 0x2000;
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
    if ((pYo->Type & 0x2000) != 0)
    {
        return;
    }
    if (len > 2999)
    {
        return;
    }
lock_target:
    SPL_SET_ROUTINE(pEm, 0x0501);
    pEm->pEnemy_ptr = (ULONG*)pYo;
    pEm->Status_flg = (pEm->Status_flg & 0x1FFF) | 0x4000;
}

static VOID Aida_em25_at00_pl(register ENEMY_WORK* pEm, register ULONG Type)
{
    USHORT status;    // Status_flg saved before the routine is reset
    USHORT em_l0;    // distance to the nearest enemy (Em_l[0])
    ENEMY_WORK* pYo;    // attack target candidate; starts as the nearest enemy
    UINT dy_u;    // dy + 4999 masked to 16 bits, for the unsigned vertical range tests
    INT dy;    // target height minus own height (Pos_y)

    em_l0 = Em_l[0];
    pYo = pSpl_near_em[0];
    if ((Type & 0xF) == 10)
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
        dy_u = (UINT)(dy + 4999) & 0xFFFF;
        if (dy_u < 6999)
        {
            status = pEm->Status_flg;
            SPL_SET_ROUTINE(pEm, 0x0501);
            pEm->pEnemy_ptr = (ULONG*)pYo;
            pEm->Status_flg = (status & 0x1FFF) | 0x4000;
            if (dy_u < 2999)
            {
                pEm->Status_flg = (pEm->Status_flg & 0x1FFF) | 0x8000;
            }
            if (((UINT)(dy + 499) & 0xFFFF) < 0x9C3)
            {
                pEm->Status_flg = (pEm->Status_flg & 0x1FFF) | 0x2000;
            }
        }
    }
}

static VOID Aida_em25_at00_spl(register ENEMY_WORK* pEm)
{
    USHORT em_l1;    // distance to the second-nearest enemy (Em_l[1])
    ENEMY_WORK* pNear0;    // nearest enemy
    ENEMY_WORK* pNear1;    // second-nearest enemy
    INT dy;    // second-nearest enemy height minus own height (Pos_y)
    INT dy0;    // nearest enemy height minus own height (Pos_y)
    UINT dy_u;    // dy + 4999 masked to 16 bits, for the unsigned vertical range tests

    pNear0 = pSpl_near_em[0];
    if (pNear0 != NULL)
    {
        dy0 = pNear0->Pos_y - pEm->Pos_y;
        if ((pNear0->Life >= 0) && ((pNear0->Type & 0x2000) == 0) && (((UINT)(dy0 + 4999) & 0xFFFF) < 0x1B57))
        {
            SPL_SET_ROUTINE(pEm, 0x0501);
            pEm->pEnemy_ptr = (ULONG*)pNear0;
            pEm->Status_flg = (pEm->Status_flg & 0x1FFF) | 0x4000;
            dy0 = pNear0->Pos_y - pEm->Pos_y;
            if (((UINT)(dy0 + 4999) & 0xFFFF) < 2999)
            {
                pEm->Status_flg = (pEm->Status_flg & 0x1FFF) | 0x8000;
            }
            if (((UINT)(dy0 + 499) & 0xFFFF) < 0x9C3)
            {
                pEm->Status_flg = (pEm->Status_flg & 0x1FFF) | 0x2000;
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
    if ((pNear1->Type & 0x2000) != 0)
    {
        return;
    }
    if (em_l1 > 1999)
    {
        return;
    }
    dy_u = (UINT)(dy + 4999) & 0xFFFF;
    if (dy_u > 0x1B56)
    {
        return;
    }
    SPL_SET_ROUTINE(pEm, 0x0501);
    pEm->pEnemy_ptr = (ULONG*)pNear1;
    pEm->Status_flg = (pEm->Status_flg & 0x1FFF) | 0x4000;
    if (dy_u < 2999)
    {
        pEm->Status_flg = (pEm->Status_flg & 0x1FFF) | 0x8000;
    }
    if (((UINT)(dy + 499) & 0xFFFF) < 0x9C3)
    {
        pEm->Status_flg = (pEm->Status_flg & 0x1FFF) | 0x2000;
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
    USHORT dist;    // distance to the current goal (SPL_FREE Dist)
    ENEMY_WORK* pNear0;    // nearest enemy (pSpl_near_em[0]); NULL if none
    LONG cdir_ck;    // Cdir_ck2 result for the player (0 lets the routine switch to 0x0301)
    LONG goto_res;    // Goto00_ck/Goto01_ck result (0 once the target is reached)
    INT life_shift;    // Life << 12, the fixed-point dividend
    INT life_max;    // Max_life, the divisor
    INT life_rate;    // Life / Max_life in 1/4096 units; picks D_life_u

    if (pEm->Routine_2 == 0)
    {
        pEm->D_life_u = 0;
        life_max = pEm->Max_life;
        life_shift = pEm->Life << 12;
        DIV_S(life_rate, life_shift, life_max);  // div with break checks
        if ((G.SaveData.Dummy1[1] & 1) != 0)
        {
            pEm->D_life_u = 1;
        }
        if (life_rate < 2000)
        {
            pEm->D_life_u = 1;
        }
        if (life_rate < 800)
        {
            pEm->D_life_u = 2;
        }
    }
    pNear0 = pSpl_near_em[0];
    if ((pNear0 != NULL) && ((G.Room_player_flg & 1) != 0))
    {
        ((CODE_PTR)(Aida_em_at00_pl[E_A_at_tbl[pNear0->Id - 0x10]]))(pEm, pEm->Type);
    }
    goto_res = Goto00_ck(pEm, SPL_FREE(pEm)->Goal_x, SPL_FREE(pEm)->Goal_z, 0x400);
    if ((SPL_FREE(pEm)->Flg & 0x8000) != 0)
    {
        SPL_SET_ROUTINE(pEm, (goto_res != 0) ? 0x0C01 : 0x0101);
        return;
    }
    if (((pEm->Type & 0xF) == 10) && (500 < SPL_FREE(pEm)->Dist))
    {
        SPL_SET_ROUTINE(pEm, (goto_res != 0) ? 0x0C01 : 0x0101);
        return;
    }
    dist = SPL_FREE(pEm)->Dist;
    if (dist >= 0xBB9)
    {
        SPL_SET_ROUTINE(pEm, (goto_res != 0) ? 0x0C01 : 0x0101);
        return;
    }
    if (dist >= 0x1771)
    {
        SPL_SET_ROUTINE(pEm, (goto_res != 0) ? 0x0D01 : 0x0201);
        return;
    }
    if ((pEm->L_pl < 4000) && (G.Player.Routine_1 == 2))
    {
        cdir_ck = ((LONG (*)())Cdir_ck2)(pEm, (ENEMY_WORK*)&G.Player);
        if (cdir_ck == 0)
        {
            goto_res = Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x200);
            if (goto_res == 0)
            {
                SPL_SET_ROUTINE(pEm, 0x0301);
                return;
            }
        }
    }
    if (pEm->L_pl > 999)
    {
        return;
    }
    if (G.Player.Routine_1 != 1)
    {
        return;
    }
    cdir_ck = ((LONG (*)())Cdir_ck2)(pEm, (ENEMY_WORK*)&G.Player);
    if (cdir_ck != 0)
    {
        return;
    }
    goto_res = Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x200);
    if (goto_res != 0)
    {
        return;
    }
    SPL_SET_ROUTINE(pEm, 0x0301);
}

static VOID Aida_mv00_br_1(register ENEMY_WORK* pEm)
{
    USHORT dist;    // distance to the current goal (SPL_FREE Dist)
    ENEMY_WORK* pNear0;    // nearest enemy (pSpl_near_em[0]); NULL if none
    LONG goto_res;    // Goto00_ck/Goto01_ck result (0 once the target is reached)
    ULONG routine;    // routine word handed to SPL_SET_ROUTINE
    INT life_shift;    // Life << 12, the fixed-point dividend
    INT life_max;    // Max_life, the divisor
    INT life_rate;    // Life / Max_life in 1/4096 units; picks D_life_u

    pNear0 = pSpl_near_em[0];
    if (pEm->Routine_2 == 0)
    {
        pEm->D_life_u = 0;
        life_max = pEm->Max_life;
        life_shift = pEm->Life << 12;
        DIV_S(life_rate, life_shift, life_max);  // div with break checks
        if ((G.SaveData.Dummy1[1] & 1) != 0)
        {
            pEm->D_life_u = 1;
        }
        if (life_rate < 2000)
        {
            pEm->D_life_u = 1;
        }
        if (life_rate < 800)
        {
            pEm->D_life_u = 2;
        }
    }
    if (pNear0 != NULL)
    {
        ((CODE_PTR)(Aida_em_at00_spl[E_A_at_tbl[pNear0->Id - 0x10]]))(pEm, pEm->Type);
    }
    goto_res = Goto00_ck(pEm, SPL_FREE(pEm)->Goal_x, SPL_FREE(pEm)->Goal_z, 0x400);
    dist = SPL_FREE(pEm)->Dist;
    if (dist >= 0xBB9)
    {
        routine = 0x0C01;
        if (goto_res == 0)
        {
            routine = 0x0101;
        }
    }
    else
    {
        if (dist < 0x1771)
        {
            return;
        }
        routine = 0x0D01;
        if (goto_res == 0)
        {
            routine = 0x0201;
        }
    }
    SPL_SET_ROUTINE(pEm, routine);
}

static VOID Aida_mv00(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    USHORT Pl_taiki_mot[3] = { 2, 5, 8 };  // initialiser template for Spl_mv_taiki_rom
    ULONG move;    // motion number picked from Pl_taiki_mot by D_life_u

    switch (pEm->Routine_2)
    {
    case 0:
        move = Pl_taiki_mot[pEm->D_life_u];
        pEm->Routine_2 = 1;
        *(INT*)&pEm->Move_no = move + 0x70000;
        /*
            The first pass sets Routine_2 to 1 and falls through into the
            Joint_move call of case 1 on the same frame.
        */
    case 1:
        Joint_move(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr, 0x200);
        break;
    }
}

static VOID Aida_em10_at01(register ENEMY_WORK* pEm)
{
    ENEMY_WORK* pNear0;    // nearest enemy (pSpl_near_em[0]); NULL if none
    USHORT em_l0;    // distance to the nearest enemy (Em_l[0])

    pNear0 = pSpl_near_em[0];
    em_l0 = Em_l[0];
    if ((SPL_FREE(pEm)->Cool == 0) && (pNear0 != NULL) && (pNear0->Life >= 0))
    {
        if (((pNear0->Type & 0x2000) == 0) && (em_l0 < 0x9C4))
        {
            SPL_SET_ROUTINE(pEm, 0x0501);
            pEm->pEnemy_ptr = (ULONG*)pNear0;
            pEm->Status_flg = (pEm->Status_flg & 0x1FFF) | 0x4000;
        }
        else
        {
            if (pNear0->Life < 0)
            {
                return;
            }
            if ((pNear0->Type & 1) == 0)
            {
                return;
            }
            if ((pNear0->Be_flg & 0x4000000) == 0)
            {
                return;
            }
            SPL_SET_ROUTINE(pEm, 0x0501);
            pEm->pEnemy_ptr = (ULONG*)pNear0;
            pEm->Status_flg = (pEm->Status_flg & 0x1FFF) | 0x2000;
        }
    }
}

static VOID Aida_em25_at01(register ENEMY_WORK* pEm)
{
    USHORT em_l0;    // distance to the nearest enemy (Em_l[0])
    ENEMY_WORK* pNear0;    // nearest enemy (pSpl_near_em[0]); NULL if none
    UINT dy_u;    // dy + 4999 masked to 16 bits, for the unsigned vertical range tests
    INT dy;    // nearest enemy height minus own height (Pos_y)

    pNear0 = pSpl_near_em[0];
    em_l0 = Em_l[0];
    if (pNear0 == NULL)
    {
        return;
    }
    dy = pNear0->Pos_y - pEm->Pos_y;
    if ((pNear0->Life >= 0) && ((pNear0->Type & 0x2000) == 0) && (em_l0 < 0x9C4))
    {
        dy_u = (UINT)(dy + 4999) & 0xFFFF;
        if (dy_u < 6999)
        {
            SPL_SET_ROUTINE(pEm, 0x0501);
            pEm->pEnemy_ptr = (ULONG*)pNear0;
            pEm->Status_flg = (pEm->Status_flg & 0x1FFF) | 0x4000;
            if (dy_u < 2999)
            {
                pEm->Status_flg = (pEm->Status_flg & 0x1FFF) | 0x8000;
            }
            if (((UINT)(dy + 499) & 0xFFFF) < 0x9C3)
            {
                pEm->Status_flg = (pEm->Status_flg & 0x1FFF) | 0x2000;
            }
        }
    }
}

static VOID Aida_em26_at01(VOID)
{
}

static VOID Aida_mv01_br(register ENEMY_WORK* pEm)
{
    USHORT dist;    // distance to the current goal (SPL_FREE Dist)
    ENEMY_WORK* pTa;    // nearest enemy (pSpl_near_em[0]); NULL if none
    LONG rnd_a;    // random draw whose bit picks the turn side
    LONG rnd_b;    // random draw whose low 2 bits give the shift count
    SHORT s_work;    // scratch: Timer4 count, then the turn offset
    UINT L;    // distance to the nearest enemy (Em_l[0])

    pTa = pSpl_near_em[0];
    L = (UINT)Em_l[0];
    if ((pEm->Sca_info & 1) != 0)
    {
        if (((SPL_FREE(pEm)->Flg & 0x1000) == 0) && ((s_work = SPL_FREE(pEm)->Timer4 + 1, SPL_FREE(pEm)->Timer4 = s_work, s_work > 0x3C)))
        {
            SPL_FREE(pEm)->Flg = SPL_FREE(pEm)->Flg | 0x1000;
            rnd_a = Rnd_s32();
            rnd_b = Rnd_s32();
            SPL_FREE(pEm)->Timer4 = 0x1E;
            s_work = ((rnd_a >> (rnd_b & 3)) & 1) * 0x100 - 0x880;
            SPL_FREE(pEm)->Turn_dir = pEm->Cdir_y - s_work;
            return;
        }
        if ((pEm->Sca_info & 1) != 0)
        {
            goto turn_ck;
        }
    }
    if ((SPL_FREE(pEm)->Flg & 0x1000) == 0)
    {
        SPL_FREE(pEm)->Timer4 = 0;
        goto turn_ck;
    }
    goto timer_ck;
turn_ck:
    if ((SPL_FREE(pEm)->Flg & 0x1000) == 0)
    {
        goto dist_ck;
    }
timer_ck:
    if (SPL_FREE(pEm)->Timer4 != 0)
    {
        Goto01(pEm, SPL_FREE(pEm)->Turn_dir, 0x28);
        s_work = SPL_FREE(pEm)->Timer4 - 1;
        SPL_FREE(pEm)->Timer4 = s_work;
        if (s_work != 0)
        {
            return;
        }
        SPL_FREE(pEm)->Flg = SPL_FREE(pEm)->Flg & 0xEFFF;
        return;
    }
dist_ck:
    if (pTa != NULL)
    {
        if (pEm->D_life_u != 0)
        {
            ((CODE_PTR)(Aida_em_at01[E_A_at_tbl[pTa->Id - 0x10]]))(pEm, pEm->Type);
        }
        if ((L < 2000) && (L < pEm->L_pl))
        {
            ((CODE_PTR)(Aida_em_at01[E_A_at_tbl[pTa->Id - 0x10]]))(pEm, pEm->Type);
        }
    }
    dist = SPL_FREE(pEm)->Dist;
    if (dist < 300)
    {
        SPL_SET_ROUTINE(pEm, 0x0B01);
        return;
    }
    if (dist >= 0x1389)
    {
        SPL_SET_ROUTINE(pEm, 0x0201);
        return;
    }
    if ((dist < 2000) && (G.Player.Routine_1 == 2) && (((LONG (*)())Cdir_ck2)(pEm, (ENEMY_WORK*)&G.Player) == 0))
    {
        SPL_SET_ROUTINE(pEm, 0x0301);
        return;
    }
    // Each branch calls Goto00 itself; a single Goto00 call after the if/else compiles to different delay-slot code.
    if ((L < 1500) && (Goto00_ck(pEm, pTa->Pos_x, pTa->Pos_z, 1200) == 0) && ((pEm->Sca_info & 1) == 0))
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
    USHORT dist;    // distance to the current goal (SPL_FREE Dist)
    LONG rnd_a;    // random draw whose bit picks the turn side
    LONG rnd_b;    // random draw whose low 2 bits give the shift count
    SHORT s_work;    // scratch: Timer4 count, then the turn offset

    if ((pEm->Sca_info & 1) != 0)
    {
        if (((SPL_FREE(pEm)->Flg & 0x1000) == 0) && ((s_work = SPL_FREE(pEm)->Timer4 + 1, SPL_FREE(pEm)->Timer4 = s_work, s_work > 0x3C)))
        {
            SPL_FREE(pEm)->Flg = SPL_FREE(pEm)->Flg | 0x1000;
            rnd_a = Rnd_s32();
            rnd_b = Rnd_s32();
            SPL_FREE(pEm)->Timer4 = 0x1E;
            s_work = ((rnd_a >> (rnd_b & 3)) & 1) * 0x100 - 0x880;
            SPL_FREE(pEm)->Turn_dir = pEm->Cdir_y - s_work;
            return;
        }
        if ((pEm->Sca_info & 1) != 0)
        {
            goto turn_ck;
        }
    }
    if ((SPL_FREE(pEm)->Flg & 0x1000) == 0)
    {
        SPL_FREE(pEm)->Timer4 = 0;
        goto turn_ck;
    }
    goto timer_ck;
turn_ck:
    if ((SPL_FREE(pEm)->Flg & 0x1000) == 0)
    {
        goto dist_ck;
    }
timer_ck:
    if (SPL_FREE(pEm)->Timer4 != 0)
    {
        Goto01(pEm, SPL_FREE(pEm)->Turn_dir, 0x28);
        s_work = SPL_FREE(pEm)->Timer4 - 1;
        SPL_FREE(pEm)->Timer4 = s_work;
        if (s_work != 0)
        {
            return;
        }
        SPL_FREE(pEm)->Flg = SPL_FREE(pEm)->Flg & 0xEFFF;
        return;
    }
dist_ck:
    dist = SPL_FREE(pEm)->Dist;
    if (dist < 300)
    {
        SPL_SET_ROUTINE(pEm, 0x0B01);
        return;
    }
    if (dist >= 0x1389)
    {
        SPL_SET_ROUTINE(pEm, 0x0201);
        return;
    }
    if ((dist < 2000) && (G.Player.Routine_1 == 2) && (((LONG (*)())Cdir_ck2)(pEm, (ENEMY_WORK*)&G.Player) == 0))
    {
        SPL_SET_ROUTINE(pEm, 0x0301);
        return;
    }
    Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x28);
    Oma_Spl_updown_ck(pEm);
}

static VOID Aida_mv01(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    SHORT s_work;    // Spd_x scratch for the wading slow-down
    LONG m_work;    // lh result of the Mot table read
    SHORT Mot[3] = { 0, 3, 6 };  // initialiser template for Spl_mv01_rom

    switch (pEm->Routine_2)
    {
    case 0:
        m_work = Mot[pEm->D_life_u];
        pEm->Routine_2 = 1;
        pEm->Timer0 = 0x3C;
        pEm->Timer1 = 0x3C;
        *(INT*)&pEm->Move_no = m_work + 0x70000;
        // fall through
    case 1:
        Spd_get(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr, 0);
        Joint_move(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr, 0x200);
        if ((*pEm->pNow_seq & 0x4000) != 0)
        {
            Snd_se_walk(0, (SHORT)((*pEm->pNow_seq & 0x2000) >> 0xD) * 3 + 4, pEm);
        }
        if ((SPL_FREE(pEm)->Dist < 0x5DC) && ((pEm->Sca_info & 1) != 0))
        {
            if (--pEm->Timer0 == 0)
            {
                SPL_SET_ROUTINE(pEm, 0x0401);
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
                SPL_SET_ROUTINE(pEm, 0x0401);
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
    ENEMY_WORK* pTa;    // nearest enemy (pSpl_near_em[0]); NULL if none
    ULONG L;    // distance to the nearest enemy (Em_l[0])
    LONG rnd_a;    // random draw whose bit picks the turn side
    LONG rnd_b;    // random draw whose low 2 bits give the shift count
    SHORT s_work;    // scratch: Timer4 count, then the turn offset

    pTa = pSpl_near_em[0];
    L = Em_l[0];
    if ((pEm->Sca_info & 1) != 0)
    {
        if (((SPL_FREE(pEm)->Flg & 0x1000) == 0) && ((s_work = SPL_FREE(pEm)->Timer4 + 1, SPL_FREE(pEm)->Timer4 = s_work, s_work > 0x3C)))
        {
            SPL_FREE(pEm)->Flg = SPL_FREE(pEm)->Flg | 0x1000;
            rnd_a = Rnd_s32();
            rnd_b = Rnd_s32();
            SPL_FREE(pEm)->Timer4 = 0x0F;
            s_work = ((rnd_a >> (rnd_b & 3)) & 1) * 0x100 - 0x880;
            SPL_FREE(pEm)->Turn_dir = pEm->Cdir_y - s_work;
            return;
        }
        if ((pEm->Sca_info & 1) != 0)
        {
            goto turn_ck;
        }
    }
    if ((SPL_FREE(pEm)->Flg & 0x1000) == 0)
    {
        SPL_FREE(pEm)->Timer4 = 0;
        goto turn_ck;
    }
    goto timer_ck;
turn_ck:
    if ((SPL_FREE(pEm)->Flg & 0x1000) == 0)
    {
        goto dist_ck;
    }
timer_ck:
    if (SPL_FREE(pEm)->Timer4 != 0)
    {
        Goto01(pEm, SPL_FREE(pEm)->Turn_dir, 0x50);
        s_work = SPL_FREE(pEm)->Timer4 - 1;
        SPL_FREE(pEm)->Timer4 = s_work;
        if (s_work != 0)
        {
            return;
        }
        SPL_FREE(pEm)->Flg = SPL_FREE(pEm)->Flg & 0xEFFF;
        return;
    }
dist_ck:
    if (SPL_FREE(pEm)->Dist < 3000)
    {
        SPL_SET_ROUTINE(pEm, 0x0101);
        return;
    }
    // Both branches call Goto00 themselves rather than hoisting one call after the if/else.
    if (L < 2000 && Goto00_ck(pEm, pTa->Pos_x, pTa->Pos_z, 1024) == 0 && !(pEm->Sca_info & 1))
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
    LONG rnd_a;    // random draw whose bit picks the turn side
    LONG rnd_b;    // random draw whose low 2 bits give the shift count
    SHORT s_work;    // scratch: Timer4 count, then the turn offset

    if ((pEm->Sca_info & 1) != 0)
    {
        if (((SPL_FREE(pEm)->Flg & 0x1000) == 0) && ((s_work = SPL_FREE(pEm)->Timer4 + 1, SPL_FREE(pEm)->Timer4 = s_work, s_work > 0x3C)))
        {
            SPL_FREE(pEm)->Flg = SPL_FREE(pEm)->Flg | 0x1000;
            rnd_a = Rnd_s32();
            rnd_b = Rnd_s32();
            SPL_FREE(pEm)->Timer4 = 0x0F;
            s_work = ((rnd_a >> (rnd_b & 3)) & 1) * 0x100 - 0x880;
            SPL_FREE(pEm)->Turn_dir = pEm->Cdir_y - s_work;
            return;
        }
        if ((pEm->Sca_info & 1) != 0)
        {
            goto turn_ck;
        }
    }
    if ((SPL_FREE(pEm)->Flg & 0x1000) == 0)
    {
        SPL_FREE(pEm)->Timer4 = 0;
        goto turn_ck;
    }
    goto timer_ck;
turn_ck:
    if ((SPL_FREE(pEm)->Flg & 0x1000) == 0)
    {
        goto dist_ck;
    }
timer_ck:
    if (SPL_FREE(pEm)->Timer4 != 0)
    {
        Goto01(pEm, SPL_FREE(pEm)->Turn_dir, 0x50);
        s_work = SPL_FREE(pEm)->Timer4 - 1;
        SPL_FREE(pEm)->Timer4 = s_work;
        if (s_work != 0)
        {
            return;
        }
        SPL_FREE(pEm)->Flg = SPL_FREE(pEm)->Flg & 0xEFFF;
        return;
    }
dist_ck:
    if (SPL_FREE(pEm)->Dist < 3000)
    {
        SPL_SET_ROUTINE(pEm, 0x0101);
        return;
    }
    Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x38);
    Oma_Spl_updown_ck(pEm);
}

static VOID Aida_mv02(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    UCHAR mv_no;    // run motion number picked from Pl_run_mot by D_life_u
    SHORT spd_x;    // Spd_x scratch for the wading slow-down
    USHORT lr;    // Snd_se_walk foot index: 4 or 7 from the sequence foot bit
    UCHAR Pl_run_mot[3] = { 1, 4, 7 };  // initialiser template for Spl_mv02_rom

    switch (pEm->Routine_2)
    {
    case 0:
        mv_no = Pl_run_mot[pEm->D_life_u];
        pEm->Routine_2 = 1;
        SPL_SET_MOVE(pEm, (UINT)mv_no + 0x70000);
        // fall through
    case 1:
        Spd_get(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr, 0);
        Joint_move(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr, 0x200);
        if ((*pEm->pNow_seq & 0x4000) != 0)
        {
            lr = ((*pEm->pNow_seq & 0x2000) >> 0xD) * 3 + 4;
            Snd_se_walk(1, lr, pEm);
        }
        break;
    }
    if (pEm->Hokan_flg != 0)
    {
        pEm->Spd_x >>= 1;
    }
    if ((INT)pEm->Water < pEm->Ground - 500)
    {
        // x - ((x * 0x55555556) >> 32) - (x >> 31) computes truncating x / 3 for every SHORT x.
        spd_x = pEm->Spd_x;
        pEm->Spd_x = spd_x - spd_x / 3;
    }
    Add_speedXZ(pEm, 0);
}

static VOID Aida_mv03_br(register ENEMY_WORK* pEm)
{
    /*
        The Goto00_ck result is scaled straight into Timer1 with no separate local; the zero test reads
        the SHORT just stored. Timer2 is read signed, so both Timer2 tests cast to SCHAR.
    */
    if (pEm->Routine_2 == 0)
    {
        if ((pEm->Timer1 = Goto00_ck((ENEMY_WORK*)&G.Player, pEm->Pos_x, pEm->Pos_z, 1) * 0x60) == 0)
        {
            pEm->Timer1 = 0x60;
        }
        pEm->Timer2 = 0;
    }
    if ((Goto01_ck(pEm, G.Player.Cdir_y, 0x200) == 0) && ((SCHAR)pEm->Timer2 > 5))
    {
        SPL_SET_ROUTINE(pEm, 0x0001);
    }
    if ((SCHAR)pEm->Timer2 > 0x78)
    {
        SPL_SET_ROUTINE(pEm, 0x0001);
    }
    pEm->Cdir_y += pEm->Timer1;
}

static VOID Aida_mv03(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    UCHAR mv_no;    // back-walk motion number picked from Pl_backwalk_mot by D_life_u
    USHORT lr;    // Snd_se_walk foot index: 4 or 7 from the sequence foot bit
    UCHAR Pl_backwalk_mot[3] = { 0, 9, 9 };  // initialiser template for Spl_mv03_rom

    switch (pEm->Routine_2)
    {
    case 0:
        mv_no = Pl_backwalk_mot[pEm->D_life_u];
        pEm->Routine_2 = 1;
        pEm->Timer2 = 0;
        SPL_SET_MOVE(pEm, (UINT)mv_no + 0x70000);
        if ((pEm->Timer1 = Goto00_ck((ENEMY_WORK*)&G.Player, pEm->Pos_x, pEm->Pos_z, 1) << 7) == 0)
        {
            pEm->Timer1 = 0x80;
        }
        pEm->Timer0 = 0x3C;
        // falls through to the walk step on the same frame
    case 1:
        Spd_get(pEm, Kan, Seq, 0);
        Joint_move(pEm, Kan, Seq, 0x200);
        if ((*pEm->pNow_seq & 0x4000) != 0)
        {
            lr = ((*pEm->pNow_seq & 0x2000) >> 0xD) * 3 + 4;
            Snd_se_walk(0, lr, pEm);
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
    /*
        G.Player is read directly rather than through a pointer local, since both Goto00_ck and
        Goto00 end up reading Pos_x and Pos_z as separate absolute loads either way.
    */
    if (Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x50) == 0)
    {
        SPL_SET_ROUTINE(pEm, 0x0001);
    }
    else
    {
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x50);
    }
}

static VOID Aida_mv04(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    SHORT Pl_rot_mot[3] = { 0, 3, 6 };  // initialiser template for Spl_mv01_rom
    UINT mv_no;    // rotate motion number picked from Pl_rot_mot by D_life_u

    if (pEm->Routine_2 != 0)
    {
        if (pEm->Routine_2 == 1)
        {
            // Routine 1 is the running motion: skip the start-up block and go to the joint move.
            goto Joint_run;
        }
        return;
    }
    else
    {
        mv_no = Pl_rot_mot[pEm->D_life_u];
        pEm->Routine_2 = 1;
        pEm->Spd_z = *(ULONG*)&pEm->Spd_x = 0;
        SPL_SET_MOVE(pEm, (ULONG)(mv_no + 0x70000));
    }
    // Joint_run: target of the routine 1 jump; the start-up block above is skipped.
Joint_run:
    Joint_move(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr, 0x200);
    if ((*pEm->pNow_seq & 0x4000) != 0)
    {
        Snd_se_walk(0, (SHORT)((*pEm->pNow_seq & 0x2000) >> 0xD) * 3 + 4, pEm);
    }
}

static VOID Aida_mv05_br(register ENEMY_WORK* pEm)
{
    ((CODE_PTR)(Aida_mv05_w1_br_tbl[pEm->Routine_2]))(pEm);
}

static VOID Aida_mv05(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    Aida_mv05_w1(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr);
    if ((pEm->Routine_2 != 0) || (pEm->Hokan_flg == 0))
    {
        Foot_set_pl(pEm, 0, 1);
    }
}

static VOID Aida_mv05_w1(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    ((CODE_PTR)(Aida_mv05_w1_tbl[pEm->Routine_2]))(pEm, Kan, Seq);
}

static VOID Aida_mv05_w1_t0_br(VOID)
{
}

static VOID Aida_mv05_w1_t0(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    LONG water;    // Water level, nonzero when the enemy stands in water
    ENEMY_WORK* pTarget;    // enemy to walk toward (pEnemy_ptr)
    ULONG joint_res;    // Joint_move result: nonzero when the motion finished

    switch (pEm->Routine_3)
    {
    case 0:
        pEm->Routine_3 = 1;
        SPL_SET_MOVE(pEm, 0x70009);
        pEm->Timer3 = 6;
        pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH;
        water = (SHORT)pEm->Water;
        SPL_FREE(pEm)->Flg = SPL_FREE(pEm)->Flg | 0x4000;
        if ((water != 0) && (water < pEm->Ground))
        {
            Pl_water(pEm);
        }
        // fall through
    case 1:
        pTarget = (ENEMY_WORK*)pEm->pEnemy_ptr;
        if (pTarget != pEm)
        {
            Goto00(pEm, pTarget->Pos_x, pTarget->Pos_z, 0xD8);
        }
        joint_res = Joint_move(pEm, Kan, Seq, 0x200);
        pEm->Routine_3 = pEm->Routine_3 + (CHAR)joint_res;
        break;
    case 2:
        *(USHORT*)&pEm->Routine_2 = 0x0001;    // Routine_2 1, Routine_3 0
        pEm->Hokan_flg = 7;
        break;
    default:
        break;
    }
}

static VOID Aida_em10_at05(register ENEMY_WORK* pEm)
{
    SCHAR timer3_next;    // Timer3 after the countdown step; negative once expired
    ENEMY_WORK* pTarget;    // locked target enemy (pEnemy_ptr)

    pTarget = (ENEMY_WORK*)pEm->pEnemy_ptr;
    if ((pTarget->Damage_cnt == 0) && (pTarget->Life >= 0))
    {
        if ((pTarget->Type & 0x2000) == 0)
        {
            timer3_next = (SCHAR)(pEm->Timer3 - 1);
            pEm->Timer3 = timer3_next;
            if (timer3_next >= 0)
            {
                *(USHORT*)&pEm->Routine_2 = 0x0002;    // Routine_2 2, Routine_3 0
                return;
            }
            goto timer3_reset;
        }
        if (((pEm->Type & 1) != 0) && ((pEm->Status_flg & 0x2000) != 0))
        {
            timer3_next = (SCHAR)(pEm->Timer3 - 1);
            pEm->Timer3 = timer3_next;
            if (timer3_next >= 0)
            {
                *(USHORT*)&pEm->Routine_2 = 0x0002;
                return;
            }
timer3_reset:
            *(USHORT*)&pEm->Routine_2 = 0x0002;    // Routine_2 2, Routine_3 0
            pEm->Timer3 = 0x0D;
            return;
        }
        if ((pTarget->Life >= 0) && ((pTarget->Type & 0x2000) == 0))
        {
            return;
        }
    }
    *(USHORT*)&pEm->Routine_2 = 0x0003;    // Routine_2 3, Routine_3 0
}

static VOID Aida_mv05_w1_t1_br(register ENEMY_WORK* pEm)
{
    if ((SPL_FREE(pEm)->Flg & 0x4000) == 0)
    {
        *(USHORT*)&pEm->Routine_2 = 0x0003;    // Routine_2 3, Routine_3 0
    }
    else if (((pEm->Status_flg & 0xA000) == 0) || (pEm->Hokan_flg == 0))
    {
        ((CODE_PTR)(Aida_em_at05[E_A_at_tbl[((ENEMY_WORK*)pEm->pEnemy_ptr)->Id - 0x10]]))(pEm, pEm->Type);
    }
}

static VOID Aida_mv05_w1_t1(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    UINT move_no;    // packed move number: 0x70000 plus the Gun_taiki_mot entry
    register SHORT timer0_new;    // Timer0 after the countdown step
    USHORT mot_idx;    // Status_flg >> 13: target state index into Gun_taiki_mot
    // initialiser template for Spl_mv05_t1_rom
    SHORT Gun_taiki_mot[5] =
    {
        0,     // 0 //
        15,    // 1 //
        11,    // 2 //
        0,     // 3 //
        13,    // 4 //
    };

    mot_idx = pEm->Status_flg >> 13;
    if (pEm->Routine_3 == 0)
    {
        pEm->Routine_3 = 1;
        move_no = 0x70000 + Gun_taiki_mot[mot_idx];
        pEm->Timer0 = 0x1E;
        SPL_SET_MOVE(pEm, move_no);
    }
    Joint_move(pEm, Kan, Seq, 0x200);
    timer0_new = pEm->Timer0 - 1;
    pEm->Timer0 = timer0_new;
    if (timer0_new == 0)
    {
        *(USHORT*)&pEm->Routine_2 = 0x0003;    // Routine_2 3, Routine_3 0
    }
}

static VOID Aida_mv05_w1_t2_br(VOID)
{
}

static VOID Aida_mv05_w1_t2(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    UCHAR Tmp_id;    // saved Id; Id is set to 1 only for the Hand_ck call
    ULONG Ck;    // Weapon_at_ck result; 0 and 0xFF mean no hit
    MATRIX* pmat;    // work matrix of part 11 (hand) the muzzle effects attach to
    // initialiser template for Spl_mv05_t2_rom
    struct mv_tbl
    {
        SHORT w[5];    // motion id per Status_flg >> 13
    } Gun_at_mot =
    {
        {
            0,     // 0 //
            14,    // 1 //
            10,    // 2 //
            0,     // 3 //
            12,    // 4 //
        }
    };
    SVECTOR Sv;    // Esp_call offset for the muzzle effects

    if (pEm->Routine_3 == 0)
    {
        /*
            Id is read, Routine_3 is stored, and the table entry is loaded before Id is set to 1, so
            the move number is written before the Id store here; the entry is not kept in a local.
        */
        Tmp_id = pEm->Id;
        pEm->Routine_3 = 1;
        SPL_SET_MOVE(pEm, Gun_at_mot.w[pEm->Status_flg >> 13] + 0x70000);
        pEm->Id = 1;
        Hand_ck(pEm, pEm->pSin_parts_ptr[0xE].Workm.t[1], 3);
        pEm->Id = Tmp_id;
        init_Weapon_at(pEm, Pl_weapon_tbl[2] + Gun_jtg_bit[pEm->Be_flg >> 0x1D]);
        SPL_FREE(pEm)->Flg = SPL_FREE(pEm)->Flg & 0xBFFF;
        if ((pEm->Water != 0) && (pEm->Water < pEm->Ground))
        {
            Pl_water(pEm);
        }
        // The part-11 matrix pointer is loaded before the three Sv stores.
        pmat = &pEm->pSin_parts_ptr[0xB].Workm;
        Sv.vx = 0x8A;
        Sv.vy = 0x267;
        Sv.vz = 8;
        Esp_call(0x30A0E00, 0, pmat, &Sv);
        Esp[Esp_call(0x1000E00, 0, pmat, &Sv)].Padd0 = 1;
    }
    Ck = Weapon_at_ck(pEm, (pEm->Be_flg >> 0x1D) | 0x20000, Pl_weapon_tbl[2] + Gun_jtg_bit[pEm->Be_flg >> 0x1D]);
    if ((Ck != 0) && (Ck != 0xFF))
    {
        SPL_FREE(pEm)->Flg = SPL_FREE(pEm)->Flg | 0x4000;
    }
    if (Joint_move(pEm, Kan, Seq, 0x200) != 0)
    {
        *(USHORT*)&pEm->Routine_2 = 1;
    }
}

static VOID Aida_mv05_w1_t3_br(VOID)
{
}

static VOID Aida_mv05_w1_t3(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    UCHAR neck_flg;    // scratch copy of Neck_flg for the lock-bit update
    ULONG res;    // Joint_move result: nonzero when the motion finished

    if (pEm->Routine_3 == 0)
    {
        pEm->Routine_3 = 1;
        SPL_SET_MOVE(pEm, 0xF0109);
    }
    res = Joint_move(pEm, Kan, Seq, 0x10100);
    if (res != 0)
    {
        SPL_SET_ROUTINE(pEm, 0x0001);
        neck_flg = pEm->Neck_flg;
        SPL_FREE(pEm)->Cool = 0x1E;
        pEm->Neck_flg = neck_flg & ~(NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH);
    }
}

static VOID Aida_mv05_w1_t4_br(VOID)
{
}

static VOID Aida_mv05_w1_t4(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    ULONG res;    // Joint_move result: nonzero when the motion finished

    if (pEm->Routine_3 == 0)
    {
        pEm->Routine_3 = 1;
        SPL_SET_MOVE(pEm, 0x70010);
    }
    res = Joint_move(pEm, Kan, Seq, 0x200);
    if (res != 0)
    {
        *(USHORT*)&pEm->Routine_2 = 0x0001;    // Routine_2 1, Routine_3 0
    }
}

static VOID Aida_mv05_w1_t5_br(VOID)
{
}

static VOID Aida_mv05_w1_t5(register ENEMY_WORK* pEm)
{
    switch (pEm->Routine_3)
    {
    case 0:
        pEm->Routine_3 = 1;
        SPL_SET_MOVE(pEm, 0xF0309);
        // fall through
    case 1:
        {
            register ENEMY_WORK* pTa;  // target enemy

            pTa = (ENEMY_WORK*)pEm->pEnemy_ptr;
            Goto00(pEm, pTa->Pos_x, pTa->Pos_z, 0xD8);
            if (Goto00_ck(pEm, pTa->Pos_x, pTa->Pos_z, 0x10) == 0)
            {
                *(USHORT*)&pEm->Routine_2 = 0x0001;    // Routine_2 1, Routine_3 0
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
    ULONG res;    // Joint_move result: nonzero when the motion finished

    switch (pEm->Routine_2)
    {
    case 0:
        SPL_SET_MOVE(pEm, 0x70006);
        pEm->Routine_2 = 1;
        *(ULONG*)&pEm->Spd_x = 0;
        // fall through
    case 1:
        res = Joint_move(pEm, Kan, Seq, 0x200);
        pEm->Routine_2 = pEm->Routine_2 + (CHAR)res;
        break;
    case 2:
        pEm->Routine_2 = 4;
        break;
    case 4:
        SPL_SET_MOVE(pEm, 0x70006);
        pEm->Routine_2 = 5;
        // fall through
    case 5:
        res = Joint_move(pEm, Kan, Seq, 0x10200);
        pEm->Routine_2 = pEm->Routine_2 + (CHAR)res;
        break;
    case 6:
        SPL_SET_ROUTINE(pEm, 0x0001);
        break;
    }
}

static VOID Aida_mv07_br(VOID)
{
}

VOID Aida_mv07(register ENEMY_WORK* pEm)
{
    UCHAR mv_no;    // base motion number picked from Mot by Timer2
    SHORT timer1_cur;    // Timer1 (remaining step count) after the decrement
    LONG goto_res;    // Goto01_ck result: 0 once facing Timer0
    ULONG res;    // Joint_move result: nonzero when the motion finished
    UCHAR nfloor_new;    // nFloor after the first floor step
    UCHAR Mot[2] = { 0, 3 };    // motion numbers, indexed by Timer2
    USHORT lr;    // Snd_se_walk foot index: 4 or 7 from the sequence foot bit; USHORT matches Spl_sce_mv01's form

    switch (pEm->Routine_2)
    {
    case 0:
        SPL_SET_MOVE(pEm, 0x70000);
        pEm->Routine_2 = 1;
        pEm->Damage_cnt |= 0x80;
        // fall through
    case 1:
        Goto01(pEm, pEm->Timer0, 0x50);
        goto_res = Goto01_ck(pEm, pEm->Timer0, 0x28);
        if (goto_res == 0)
        {
            pEm->Routine_2 = 2;
            Goto01(pEm, pEm->Timer0, 0x50);
        }
        Joint_move(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr, 0x200);
        break;
    case 2:
        nfloor_new = (UCHAR)(pEm->nFloor + (CHAR)pEm->Timer1);
        mv_no = Mot[(SCHAR)pEm->Timer2];
        pEm->Routine_2 = 3;
        pEm->nFloor = nfloor_new;
        SPL_SET_MOVE(pEm, (UINT)mv_no + 0x30000);
        if ((SCHAR)pEm->Timer2 != 0)
        {
            pEm->nFloor = (UCHAR)(nfloor_new + (CHAR)pEm->Timer1 * -2);
        }
        // fall through
    case 3:
        Spd_get(pEm, (ULONG)pEm->pRoom_kan_t_ptr, (ULONG)pEm->pRoom_seq_t_ptr, 0);
        res = Joint_move(pEm, (ULONG)pEm->pRoom_kan_t_ptr, (ULONG)pEm->pRoom_seq_t_ptr, 0x400);
        if (res != 0)
        {
            pEm->Routine_2 = 4;
            SPL_SET_MOVE(pEm, (UINT)Mot[(SCHAR)pEm->Timer2] + 1);
            timer1_cur = pEm->Timer1;
            timer1_cur--;
            pEm->Timer1 = timer1_cur;
            if (timer1_cur == 0)
            {
                pEm->Routine_2 = 5;
                SPL_SET_MOVE(pEm, (UINT)Mot[(SCHAR)pEm->Timer2] + 2);
            }
        }
        Add_speedXYZ(pEm, 0, 0);
        break;
    case 4:
        Spd_get(pEm, (ULONG)pEm->pRoom_kan_t_ptr, (ULONG)pEm->pRoom_seq_t_ptr, 0);
        res = Joint_move(pEm, (ULONG)pEm->pRoom_kan_t_ptr, (ULONG)pEm->pRoom_seq_t_ptr, 0x200);
        if ((res != 0) && ((timer1_cur = pEm->Timer1 - 1, pEm->Timer1 = timer1_cur, timer1_cur == 0)))
        {
            pEm->Routine_2 = 5;
            SPL_SET_MOVE(pEm, (UINT)Mot[(SCHAR)pEm->Timer2] + 2);
        }
        Add_speedXYZ(pEm, 0, 0);
        break;
    case 5:
        Spd_get(pEm, (ULONG)pEm->pRoom_kan_t_ptr, (ULONG)pEm->pRoom_seq_t_ptr, 0);
        res = Joint_move(pEm, (ULONG)pEm->pRoom_kan_t_ptr, (ULONG)pEm->pRoom_seq_t_ptr, 0x200);
        if (res != 0)
        {
            pEm->Be_flg &= 0xFFFFFFF7;
            pEm->Damage_cnt &= 0x7F;
            Flg_on(G.SaveData.Room_flg, (UINT)pEm->Set_flg_no);
            pEm->Routine_1 = 6;
            pEm->Routine_2 = 0;
        }
        Add_speedXYZ(pEm, 0, 0);
        break;
    default:
        break;
    }
    if ((*pEm->pNow_seq & 0x4000) != 0)
    {
        lr = ((*pEm->pNow_seq & 0x2000) >> 0xD) * 3 + 4;
        Snd_se_walk(1, lr, pEm);
        G.Room_player_flg |= 4;
    }
}

static VOID Aida_mv08_br(VOID)
{
}

VOID Aida_mv08(register ENEMY_WORK* pEm)
{
    USHORT cdir_y;    // Cdir_y read before the damped update
    ULONG res;    // Joint_move result: nonzero when the motion finished
    UINT id;    // enemy Id; 0x45 and 0x4F select the Sherry timing

    switch (pEm->Routine_3)
    {
    case 0:
        pEm->Routine_3 = 1;
        pEm->Move_no = 6;
        if ((pEm->Routine_2 & 2) != 0)
        {
            pEm->Move_no = 7;
        }
        pEm->Hokan_flg = 7;
        pEm->Move_cnt = 0;
        SPL_SET_MOVE(pEm, 0x70000);
        pEm->Spd_x = 0x32;
        pEm->Cdir_y = (SHORT)*(USHORT*)&SPL_FREE(pEm)->Step;
        pEm->Be_flg |= 4;
        // fall through
    case 1:
        Joint_move(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr, 0x200);
        cdir_y = pEm->Cdir_y;
        pEm->Cdir_y = ((cdir_y & 0x200) != 0) ? cdir_y + ((cdir_y >> 2) & 0xFF) : cdir_y - ((cdir_y >> 2) & 0xFF);
        if ((pEm->Cdir_y & 0x3E0) == 0)
        {
            pEm->Cdir_y &= 0xFF00;
            pEm->Routine_3 = 2;
            if ((pEm->Routine_2 & 2) != 0)
            {
                pEm->Routine_3 = 0;
                pEm->Routine_1++;
            }
        }
        return;
    case 2:
        pEm->Routine_3 = 3;
        pEm->Move_no = 6;
        pEm->Hokan_flg = 3;
        // fall through
    case 3:
        if (pEm->Move_cnt == 0x11)
        {
            pEm->Damage_cnt |= 0x80;
        }
        id = pEm->Id;
        if ((id == 0x45) || (id == 0x4F))
        {
            if (pEm->Move_cnt == 99)
            {
                pEm->Hokan_flg = 0;
                if (pEm->Id < 0x10)
                {
                    pEm->Spd_x = Up_add_Spl_tbl[pEm->Id + 0x10];
                }
                else
                {
                    pEm->Spd_x = Up_add_Spl_tbl[pEm->Id - 0x40];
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
                pEm->Damage_cnt &= 0x7F;
                pEm->Be_flg &= 0xFFFFFFFB;
            }
        }
        else
        {
            if (pEm->Move_cnt == 0x1D)
            {
                if (pEm->Id < 0x10)
                {
                    pEm->Spd_x = Up_add_Spl_tbl[pEm->Id + 0x10];
                }
                else
                {
                    pEm->Spd_x = Up_add_Spl_tbl[pEm->Id - 0x40];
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
                pEm->Damage_cnt &= 0x7F;
                pEm->Be_flg &= 0xFFFFFFFB;
            }
        }
        res = Joint_move(pEm, (ULONG)pEm->pRoom_kan_t_ptr, (ULONG)pEm->pRoom_seq_t_ptr, 0x400);
        pEm->Routine_3 = pEm->Routine_3 + (CHAR)res;
        break;
    case 4:
        if (((G.Status_flg & STAT_SUB_PLAYER) == 0) || (pEm != G.pEnemy[1]))
        {
            // next_state: __real__-only; both if/else branches store the new Routine_1 value into the
            // same register through next_state's real half, so the single read below reuses that
            // register for the store back to Routine_1 instead of re-deriving it per branch.
            __complex__ unsigned char next_state;

            if (pEm->Routine_1 == 0x16)
            {
                __real__ next_state = (pEm->Routine_1 = 4);
            }
            else
            {
                __real__ next_state = (pEm->Routine_1 = 5);
            }
            pEm->Routine_1 = __real__ next_state;
        }
        else
        {
            pEm->Routine_1 = 0;
        }
        pEm->Routine_2 = 0;
        pEm->Routine_3 = 0;
        return;
    }
    if ((*pEm->pNow_seq & 0x4000) != 0)
    {
        Snd_se_walk(1, (SHORT)((*pEm->pNow_seq & 0x2000) >> 0xD) * 3 + 4, pEm);
        G.Room_player_flg |= 4;
    }
}

static VOID Aida_mv09_br(VOID)
{
}

VOID Aida_mv09(register ENEMY_WORK* pEm)
{
    // next_state: __real__-only; case 6's if/else branches both store the new Routine_1 value into the
    // same register through next_state's real half, so the single read after the if/else reuses that
    // register for the store back to Routine_1 instead of re-deriving it per branch.
    __complex__ unsigned char next_state;
    UCHAR cnt;    // Move_cnt read after Joint_move
    SHORT tick;    // Timer0 before the increment; scales the fall step
    UCHAR tgt;    // Move_cnt value at which the descent starts: 0x1D for the Sherry set, else 0x0E
    ULONG res;    // Joint_move result: nonzero when the motion finished
    UINT id;    // enemy Id used to index Down_add_Spl_tbl

    switch (pEm->Routine_3)
    {
    case 0:
        pEm->Routine_3 = 1;
        pEm->Move_no = 7;
        pEm->Hokan_flg = 7;
        pEm->Move_cnt = 0;
        pEm->Be_flg |= 4;
        // fall through
    case 1:
        Joint_move(pEm, (ULONG)pEm->pRoom_kan_t_ptr, (ULONG)pEm->pRoom_seq_t_ptr, 0x200);
        if (pEm->Id == 0x45 || pEm->Id == 0x4F)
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
            pEm->Routine_3 = 2;
        }
        break;
    case 2:
        pEm->Routine_3 = 3;
        pEm->Move_no = 8;
        id = pEm->Id;
        pEm->Move_cnt = 0;
        pEm->Hokan_flg = 0;
        pEm->Timer0 = 0;
        pEm->Damage_cnt |= 0x80;
        if (id < 0x10)
        {
            pEm->Spd_x = Down_add_Spl_tbl[id + 0x10];
        }
        else
        {
            pEm->Spd_x = Down_add_Spl_tbl[id - 0x40];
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
    case 3:
        tick = pEm->Timer0;
        pEm->Timer0 = tick + 1;
        pEm->Pos_y = pEm->Pos_y + tick * 0x1E;
        pEm->Ground = Sca_get_ground((VECTOR*)&pEm->Pos_x, 400, 0x8000, 1);
        // The same Pos_y / -0x708 quotient is reused directly below as a shift amount.
        pEm->nFloor = (CHAR)(pEm->Pos_y / -0x708);
        pEm->Old_x = pEm->Sca_old_x = pEm->Pos_x;
        pEm->Old_z = pEm->Sca_old_z = pEm->Pos_z;
        pEm->Old_y = pEm->Pos_y;
        Sca_ck_hit((VECTOR*)&pEm->Pos_x, 400, 1 << (pEm->Pos_y / -0x708), 0x8000);
        Joint_move(pEm, (ULONG)pEm->pRoom_kan_t_ptr, (ULONG)pEm->pRoom_seq_t_ptr, 0x200);
        if (pEm->Ground - 300 < pEm->Pos_y)
        {
            pEm->Routine_3 = 4;
        }
        break;
    case 4:
        pEm->Routine_3 = 5;
        pEm->Move_no = 9;
        if (4 < (pEm->Routine_2 & 0xC))
        {
            pEm->Move_no = 7;
        }
        pEm->Move_cnt = 4;
        pEm->Hokan_flg = 7;
        pEm->Pos_y = pEm->Ground;
        pEm->Damage_cnt &= 0x7F;
        pEm->Be_flg &= 0xFFFFFFFB;
        Snd_se_walk(1, 4, pEm);
        G.Room_player_flg |= 4;
        // fall through
    case 5:
        pEm->nFloor = (CHAR)(pEm->Pos_y / -0x708);
        res = Joint_move(pEm, (ULONG)pEm->pRoom_kan_t_ptr, (ULONG)pEm->pRoom_seq_t_ptr, 0x200);
        pEm->Routine_3 = pEm->Routine_3 + (CHAR)res;
        break;
    case 6:
        if (((G.Status_flg & STAT_SUB_PLAYER) == 0) || (pEm != G.pEnemy[1]))
        {
            if (pEm->Routine_1 == 0x17)
            {
                __real__ next_state = (pEm->Routine_1 = 4);
            }
            else
            {
                __real__ next_state = (pEm->Routine_1 = 5);
            }
            pEm->Routine_1 = __real__ next_state;
        }
        else
        {
            pEm->Routine_1 = 0;
        }
        pEm->Routine_2 = 0;
        pEm->Routine_3 = 0;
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
    /*
        A pointer local caches the address of the player's Cdir_y for the whole routine rather than
        reading G.Player.Cdir_y directly before each call.
    */
    register SHORT* pCdir = &G.Player.Cdir_y; // local alias for the player's Cdir_y

    if (Goto01_ck(pEm, *pCdir, 0x50) == 0)
    {
        SPL_SET_ROUTINE(pEm, 0x0001);
    }
    else
    {
        Goto01(pEm, *pCdir, 0xA0);
    }
}

static VOID Aida_mv0b_br(register ENEMY_WORK* pEm)
{
    LONG goto_res;    // Goto00_ck/Goto01_ck result (0 once the target is reached)

    /*
        Cdir_y + 0x800 is passed with no narrowing to a halfword, so both calls go through function-
        pointer casts with LONG direction arguments; Goto01 and Goto01_ck still narrow them themselves.
    */
    goto_res = ((LONG (*)(ENEMY_WORK*, LONG, LONG))Goto01_ck)(pEm, G.Player.Cdir_y + 0x800, 0x50);
    if (goto_res == 0)
    {
        SPL_SET_ROUTINE(pEm, 0x0001);
        return;
    }
    ((VOID (*)(ENEMY_WORK*, LONG, LONG))Goto01)(pEm, G.Player.Cdir_y + 0x800, 0xA0);
}

static VOID Aida_mv0b_nop(VOID)
{
}

static VOID Aida_mv0b_br_1(register ENEMY_WORK* pEm)
{
    USHORT dist;    // distance to the current goal (SPL_FREE Dist)
    USHORT em_l0;    // distance to the nearest enemy (Em_l[0])
    ENEMY_WORK* pNear0;    // nearest enemy (pSpl_near_em[0]); NULL if none

    // pNear0 is read before em_l0.
    pNear0 = pSpl_near_em[0];
    em_l0 = Em_l[0];
    if (pEm->Routine_2 == 0)
    {
        pEm->Timer0 = 0x3C;
    }
    if (pEm->Timer0 != 0)
    {
        pEm->Timer0--;
    }
    dist = SPL_FREE(pEm)->Dist;
    if (dist < 200)
    {
        SPL_SET_ROUTINE(pEm, 0x0B01);
    }
    else if ((pEm->Timer0 < 0x1E) && (dist > 1000))
    {
        SPL_SET_ROUTINE(pEm, 0x0D01);
    }
    else
    {
        if ((SPL_FREE(pEm)->Dist > 700) && (G.Player.Spd_x > 100))
        {
            SPL_SET_ROUTINE(pEm, 0x0D01);
        }
        if (pEm->Timer0 == 0)
        {
            SPL_SET_ROUTINE(pEm, 0x0D01);
        }
        if ((em_l0 < 0x5DC) && ((pEm->Sca_info & 1) == 0))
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
    USHORT dist;    // distance to the current goal (SPL_FREE Dist)

    if (pEm->Routine_2 == 0)
    {
        pEm->Timer0 = 0x3C;
    }
    if (pEm->Timer0 != 0)
    {
        pEm->Timer0--;
    }
    dist = SPL_FREE(pEm)->Dist;
    if (dist < 200)
    {
        SPL_SET_ROUTINE(pEm, 0x0B01);
    }
    else if ((pEm->Timer0 < 0x1E) && (dist > 1000))
    {
        SPL_SET_ROUTINE(pEm, 0x0D01);
    }
    else
    {
        if ((SPL_FREE(pEm)->Dist > 700) && (G.Player.Spd_x > 100))
        {
            SPL_SET_ROUTINE(pEm, 0x0D01);
        }
        if (pEm->Timer0 == 0)
        {
            SPL_SET_ROUTINE(pEm, 0x0D01);
        }
        Goto00(pEm, pEm->Dest_x, pEm->Dest_z, -0x30);
    }
}

static VOID Aida_mv0c_br(register ENEMY_WORK* pEm)
{
    LONG goto_res;    // Goto00_ck/Goto01_ck result (0 once the target is reached)

    goto_res = Goto00_ck(pEm, SPL_FREE(pEm)->Goal_x, SPL_FREE(pEm)->Goal_z, 0x50);
    if (goto_res == 0)
    {
        SPL_SET_ROUTINE(pEm, 0x0101);
    }
    else
    {
        Goto00(pEm, SPL_FREE(pEm)->Goal_x, SPL_FREE(pEm)->Goal_z, 0xA0);
    }
}

static VOID Sherry_move(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    UCHAR Type;    // Type & 0xF before the position re-check
    ULONG type_bits;    // new position bits from Spl_em_pos_ck
    USHORT flg;    // working copy of SPL_FREE Flg

    Spl_enemy_ck(pEm);
    if (Spl_pos_ck_timer == 0)
    {
        Type = pEm->Type & 0xF;
        pEm->Type &= 0xFF00;
        type_bits = Spl_em_pos_ck(pEm, 3000);
        flg = SPL_FREE(pEm)->Flg;
        pEm->Type = pEm->Type | (USHORT)type_bits;
        SPL_FREE(pEm)->Flg = flg & 0x7FFF;
        if (Type != (pEm->Type & 0xF))
        {
            flg &= 0x7FFC;
            SPL_FREE(pEm)->Flg = flg;
            SPL_FREE(pEm)->Flg = flg | Sherry_St_pos[pEm->Type & 0xF] | 0x8000;
        }
        Spl_pos_ck_timer = 0xF;
    }
    else
    {
        Spl_pos_ck_timer--;
    }
    ((CODE_PTR)(Sherry_Move_type[pEm->Type & 0xF]))(pEm, Kan, Seq);
}

static VOID Sherry_Move_type00(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    ((CODE_PTR)(Sherry_mv_br_type00[pEm->Routine_1]))(pEm);
    if (pEm->Routine_1 == 0)
    {
        Sherry_mv00(pEm, Kan, Seq);
    }
    else
    {
        ((CODE_PTR)(Aida_mv_type00[pEm->Routine_1]))(pEm, Kan, Seq);
    }
}

static VOID Sherry_Move_type01(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    ((CODE_PTR)(Sherry_mv_br_type01[pEm->Routine_1]))(pEm);
    if (pEm->Routine_1 == 0)
    {
        Sherry_mv00(pEm, Kan, Seq);
    }
    else
    {
        ((CODE_PTR)(Aida_mv_type00[pEm->Routine_1]))(pEm, Kan, Seq);
    }
}

static VOID Sherry_Move_type02(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    ((CODE_PTR)(Sherry_mv_br_type02[pEm->Routine_1]))(pEm);
    if (pEm->Routine_1 == 0)
    {
        Sherry_mv00(pEm, Kan, Seq);
    }
    else
    {
        ((CODE_PTR)(Aida_mv_type00[pEm->Routine_1]))(pEm, Kan, Seq);
    }
}

static VOID Sherry_Move_type03(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    ((CODE_PTR)(Sherry_mv_br_type03[pEm->Routine_1]))(pEm);
    if (pEm->Routine_1 == 0)
    {
        Sherry_mv00(pEm, Kan, Seq);
    }
    else
    {
        ((CODE_PTR)(Aida_mv_type00[pEm->Routine_1]))(pEm, Kan, Seq);
    }
}

static VOID Sherry_Move_type04(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    ((CODE_PTR)(Sherry_mv_br_type04[pEm->Routine_1]))(pEm);
    if (pEm->Routine_1 == 0)
    {
        Sherry_mv00(pEm, Kan, Seq);
    }
    else
    {
        ((CODE_PTR)(Aida_mv_type00[pEm->Routine_1]))(pEm, Kan, Seq);
    }
}

static VOID Sherry_Move_type05(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    ((CODE_PTR)(Sherry_mv_br_type05[pEm->Routine_1]))(pEm);
    if (pEm->Routine_1 == 0)
    {
        Sherry_mv00(pEm, Kan, Seq);
    }
    else
    {
        ((CODE_PTR)(Aida_mv_type00[pEm->Routine_1]))(pEm, Kan, Seq);
    }
}

static VOID Sherry_Move_type06(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    ((CODE_PTR)(Sherry_mv_br_type06[pEm->Routine_1]))(pEm);
    if (pEm->Routine_1 == 0)
    {
        Sherry_mv00(pEm, Kan, Seq);
    }
    else
    {
        ((CODE_PTR)(Aida_mv_type00[pEm->Routine_1]))(pEm, Kan, Seq);
    }
}

static VOID Sherry_Move_type07(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    ((CODE_PTR)(Sherry_mv_br_type07[pEm->Routine_1]))(pEm);
    if (pEm->Routine_1 == 0)
    {
        Sherry_mv00(pEm, Kan, Seq);
    }
    else
    {
        ((CODE_PTR)(Aida_mv_type00[pEm->Routine_1]))(pEm, Kan, Seq);
    }
}

static VOID Sherry_Move_type08(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    ((CODE_PTR)(Sherry_mv_br_type08[pEm->Routine_1]))(pEm);
    if (pEm->Routine_1 == 0)
    {
        Sherry_mv00(pEm, Kan, Seq);
    }
    else
    {
        ((CODE_PTR)(Aida_mv_type00[pEm->Routine_1]))(pEm, Kan, Seq);
    }
}

static VOID Sherry_Move_type09(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    ((CODE_PTR)(Sherry_mv_br_type09[pEm->Routine_1]))(pEm);
    if (pEm->Routine_1 == 0)
    {
        Sherry_mv00(pEm, Kan, Seq);
    }
    else
    {
        ((CODE_PTR)(Aida_mv_type00[pEm->Routine_1]))(pEm, Kan, Seq);
    }
}

static VOID Sherry_Move_type0a(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    ((CODE_PTR)(Sherry_mv_br_type0a[pEm->Routine_1]))(pEm);
    if (pEm->Routine_1 == 0)
    {
        Sherry_mv00(pEm, Kan, Seq);
    }
    else
    {
        ((CODE_PTR)(Aida_mv_type00[pEm->Routine_1]))(pEm, Kan, Seq);
    }
}

static VOID Sherry_mv00_br(register ENEMY_WORK* pEm)
{
    ENEMY_WORK* pNear0;    // nearest enemy (pSpl_near_em[0]); NULL if none
    USHORT L;    // distance to the nearest enemy (Em_l[0])
    LONG goto_res;    // Goto00_ck result toward the goal (nonzero while not there)
    INT life_shift;    // Life << 12, the fixed-point dividend
    INT life_max;    // Max_life, the divisor
    INT life_rate;    // Life / Max_life in 1/4096 units; picks D_life_u

    pNear0 = pSpl_near_em[0];
    L = Em_l[0];
    goto_res = Goto00_ck(pEm, SPL_FREE(pEm)->Goal_x, SPL_FREE(pEm)->Goal_z, 0x400);
    if (pEm->Routine_2 == 0)
    {
        pEm->D_life_u = 0;
        life_max = pEm->Max_life;
        life_shift = pEm->Life << 12;
        DIV_S(life_rate, life_shift, life_max);  // div with break checks
        if ((G.SaveData.Dummy1[1] & 1) != 0)
        {
            pEm->D_life_u = 1;
        }
        if (life_rate < 2000)
        {
            pEm->D_life_u = 1;
        }
        if (life_rate < 800)
        {
            pEm->D_life_u = 2;
        }
    }
    if ((SPL_FLG(pEm) & 0x2000) != 0)
    {
        if ((pNear0 != NULL) && (L < 6000))
        {
            SPL_SET_ROUTINE(pEm, 0x0101);
        }
        if (SPL_DIST(pEm) > 2999)
        {
            return;
        }
        if (pEm->Routine_2 == 5)
        {
            pEm->Routine_2 = 6;
        }
        if (pEm->Routine_2 != 1)
        {
            return;
        }
        pEm->Routine_2 = 0;
        SPL_FLG(pEm) &= 0xDFFF;
        return;
    }
    if (SPL_DIST(pEm) < 8000)
    {
        if (SPL_DIST(pEm) > 0x5DC)
        {
            if (goto_res != 0)
            {
                SPL_SET_ROUTINE(pEm, 0x0C01);
            }
            else
            {
                SPL_SET_ROUTINE(pEm, 0x0101);
            }
            return;
        }
        if (SPL_DIST(pEm) > 2000)
        {
            if (goto_res != 0)
            {
                SPL_SET_ROUTINE(pEm, 0x0D01);
            }
            else
            {
                SPL_SET_ROUTINE(pEm, 0x0201);
            }
            return;
        }
    }
    else
    {
        SPL_FLG(pEm) |= 0x2000;
        pEm->Timer0 = 0;
        SPL_FLG(pEm) &= 0xEFFF;
    }
    if ((SPL_DIST(pEm) < 200) && (pEm->Routine_2 < 2))
    {
        SPL_SET_ROUTINE(pEm, 0x00020001);
    }
    if ((SPL_DIST(pEm) > 400) && (pEm->Routine_2 >= 2))
    {
        SPL_SET_ROUTINE(pEm, 0x0001);
    }
}

static VOID Sherry_mv00(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    USHORT u_work;    // distance to the goal (SPL_FREE Dist)
    LONG goto_res;    // Goto00_ck result toward the player; its sign picks the turn-side motion
    UCHAR neck_flg;    // Neck_flg with the lock bits cleared
    ULONG res;    // Joint_move result: nonzero when the motion finished
    USHORT Mot[3] = { 2, 5, 8 };  // initialiser template for Spl_mv_taiki_rom

    switch (pEm->Routine_2)
    {
    case 0:
        SPL_SET_MOVE(pEm, Mot[pEm->D_life_u] + 0x70000);
        pEm->Routine_2 = 1;
        pEm->Neck_flg &= ~(NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH);
        if ((SPL_FLG(pEm) & 0x2000) != 0)
        {
            SPL_SET_MOVE(pEm, 0x70006);
            pEm->Routine_2 = 4;
            *(ULONG*)&pEm->Spd_x = 0;
            pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH;
            if ((pEm->Water != 0) && (pEm->Water < pEm->Ground - 500))
            {
                SPL_SET_MOVE(pEm, Mot[pEm->D_life_u] + 0x70000);
                pEm->Routine_2 = 1;
            }
            break;
        }
        // fall through
    case 1:
        Joint_move(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr, 0x200);
        break;
    case 2:
        goto_res = Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 1);
        SPL_SET_MOVE(pEm, 0x70009);
        if ((goto_res << 16) < 0)
        {
            SPL_SET_MOVE(pEm, 0x7000B);
        }
        pEm->Routine_2 = 3;
        pEm->Timer3 = 0;
        // fall through
    case 3:
        res = Joint_move(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr, 0x200);
        if ((res != 0) && (pEm->Timer3 == 0))
        {
            pEm->Timer3 = 1;
            pEm->Move_no++;
        }
        break;
    case 4:
        res = 0x200;
        res = Joint_move(pEm, Kan, Seq, res);
        pEm->Routine_2 = pEm->Routine_2 + (CHAR)res;
        break;
    case 5:
        u_work = SPL_FREE(pEm)->Dist;
        neck_flg = pEm->Neck_flg & ~(NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH);
        pEm->Neck_flg = neck_flg;
        if (u_work > 6000)
        {
            pEm->Neck_flg = neck_flg | NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH;
        }
        SPL_SET_MOVE(pEm, 0x70006);
        break;
    case 6:
        res = 0x10200;
        res = Joint_move(pEm, Kan, Seq, res);
        pEm->Routine_2 = pEm->Routine_2 + (CHAR)res;
        break;
    case 7:
        pEm->Routine_2 = 0;
        SPL_FLG(pEm) &= 0xDFFF;
        break;
    }
}

static VOID Sherry_mv01_br(register ENEMY_WORK* pEm)
{
    USHORT dist;    // distance to the current goal (SPL_FREE Dist)
    ENEMY_WORK* pTa;    // nearest enemy (pSpl_near_em[0]); NULL if none
    ULONG L;    // distance to the nearest enemy (Em_l[0])
    LONG rnd_a;    // random draw whose bit picks the turn side
    LONG rnd_b;    // random draw whose low 2 bits give the shift count
    SHORT s_work;    // scratch: Timer4 count, then the turn offset

    pTa = pSpl_near_em[0];
    L = Em_l[0];
    if ((pEm->Sca_info & 1) != 0)
    {
        if (((SPL_FREE(pEm)->Flg & 0x1000) == 0) && ((s_work = SPL_FREE(pEm)->Timer4 + 1, SPL_FREE(pEm)->Timer4 = s_work, s_work > 0x3C)))
        {
            {
                SPL_FREE(pEm)->Flg = SPL_FREE(pEm)->Flg | 0x1000;
                rnd_a = Rnd_s32();
                rnd_b = Rnd_s32();
                SPL_FREE(pEm)->Timer4 = 0x0F;
                s_work = ((rnd_a >> (rnd_b & 3)) & 1) * 0x100 - 0x880;
                SPL_FREE(pEm)->Turn_dir = pEm->Cdir_y - s_work;
                if ((pTa != NULL) && (L < 3000))
                {
                    s_work = Direction_ck(pEm->Pos_x, pEm->Pos_z, pTa->Pos_x, pTa->Pos_z);
                    SPL_FREE(pEm)->Turn_dir = s_work;
                    SPL_FREE(pEm)->Timer4 = 0x1E;
                }
                SPL_SET_ROUTINE(pEm, 0x0201);
                return;
            }
        }
    }
    if ((pEm->Sca_info & 1) == 0)
    {
        if ((SPL_FREE(pEm)->Flg & 0x1000) == 0)
        {
            SPL_FREE(pEm)->Timer4 = 0;
        }
    }
    if ((SPL_FREE(pEm)->Flg & 0x2000) != 0)
    {
        if (pTa != NULL)
        {
            if (L < 5000)
            {
                SPL_SET_ROUTINE(pEm, 0x0201);
                return;
            }
            if (L > 7000)
            {
                SPL_SET_ROUTINE(pEm, 0x0001);
                return;
            }
            Goto00(pEm, pTa->Pos_x, pTa->Pos_z, -40);
        }
        if (SPL_FREE(pEm)->Dist < 4000)
        {
            SPL_FREE(pEm)->Flg = SPL_FREE(pEm)->Flg & 0xDFFF;
        }
        return;
    }
    dist = SPL_FREE(pEm)->Dist;
    if (dist > 8000)
    {
        SPL_SET_ROUTINE(pEm, 0x0001);
        SPL_FREE(pEm)->Flg |= 0x2000;
        pEm->Timer0 = 0;
        SPL_FREE(pEm)->Flg &= 0xEFFF;
        return;
    }
    if (dist < 0x96)
    {
        SPL_SET_ROUTINE(pEm, 0x0B01);
        return;
    }
    if (dist >= 0x7D1)
    {
        SPL_SET_ROUTINE(pEm, 0x0201);
        return;
    }
    if ((dist < 2000) && (G.Player.Routine_1 == 2) && (((LONG (*)())Cdir_ck2)(pEm, (ENEMY_WORK*)&G.Player) == 0))
    {
        SPL_SET_ROUTINE(pEm, 0x0301);
        return;
    }
    if (pTa != NULL)
    {
        if ((L < 0x5DC) && (Goto00_ck(pEm, pTa->Pos_x, pTa->Pos_z, 0x4B0) == 0) && ((pEm->Sca_info & 1) == 0))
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
    ENEMY_WORK* pNear0;    // nearest enemy (pSpl_near_em[0]); NULL if none
    USHORT em_l0;    // distance to the nearest enemy (Em_l[0])
    LONG rnd_a;    // random draw whose bit picks the turn side
    LONG rnd_b;    // random draw whose low 2 bits give the shift count
    SHORT s_work;    // scratch: Timer4 count, then the turn offset

    pNear0 = pSpl_near_em[0];
    em_l0 = Em_l[0];
    if ((pEm->Sca_info & 1) != 0)
    {
        if ((SPL_FREE(pEm)->Flg & 0x1000) == 0)
        {
            s_work = SPL_FREE(pEm)->Timer4 + 1;
            SPL_FREE(pEm)->Timer4 = s_work;
            if (s_work > 0x3C)
            {
                SPL_FREE(pEm)->Flg = SPL_FREE(pEm)->Flg | 0x1000;
                rnd_a = Rnd_s32();
                rnd_b = Rnd_s32();
                SPL_FREE(pEm)->Timer4 = 0x0F;
                s_work = ((rnd_a >> (rnd_b & 3)) & 1) * 0x100 - 0x880;
                SPL_FREE(pEm)->Turn_dir = pEm->Cdir_y - s_work;
                if ((pNear0 != NULL) && (em_l0 < 3000))
                {
                    s_work = Direction_ck(pEm->Pos_x, pEm->Pos_z, pNear0->Pos_x, pNear0->Pos_z);
                    SPL_FREE(pEm)->Turn_dir = s_work;
                    SPL_FREE(pEm)->Timer4 = 0x1E;
                }
                SPL_SET_ROUTINE(pEm, 0x0201);
                return;
            }
        }
    }
    if ((pEm->Sca_info & 1) == 0)
    {
        if ((SPL_FREE(pEm)->Flg & 0x1000) == 0)
        {
            SPL_FREE(pEm)->Timer4 = 0;
        }
    }
    if ((SPL_FREE(pEm)->Flg & 0x1000) != 0)
    {
        if (SPL_FREE(pEm)->Timer4 != 0)
        {
            Goto01(pEm, SPL_FREE(pEm)->Turn_dir, 0x50);
            if (--SPL_FREE(pEm)->Timer4 != 0)
            {
                return;
            }
            SPL_FREE(pEm)->Flg = SPL_FREE(pEm)->Flg & 0xEFFF;
            return;
        }
    }
    if ((SPL_FREE(pEm)->Flg & 0x2000) != 0)
    {
        if (pNear0 != NULL)
        {
            if (em_l0 > 7000)
            {
                SPL_SET_ROUTINE(pEm, 0x0001);
                return;
            }
            Goto00(pEm, pNear0->Pos_x, pNear0->Pos_z, -0x38);
        }
        if (SPL_FREE(pEm)->Dist < 3000)
        {
            SPL_FREE(pEm)->Flg &= 0xDFFF;
        }
        return;
    }
    if (SPL_FREE(pEm)->Dist > 8000)
    {
        SPL_SET_ROUTINE(pEm, 0x0001);
        SPL_FREE(pEm)->Flg |= 0x2000;
        pEm->Timer0 = 0;
        SPL_FREE(pEm)->Flg &= 0xEFFF;
        return;
    }
    if (SPL_FREE(pEm)->Dist < 1000)
    {
        SPL_SET_ROUTINE(pEm, 0x0101);
        return;
    }
    if (pNear0 != NULL)
    {
        if ((em_l0 < 2000) && (Goto00_ck(pEm, pNear0->Pos_x, pNear0->Pos_z, 0x400) == 0) && ((pEm->Sca_info & 1) == 0))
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
    ULONG res;    // Joint_move result: nonzero when the motion finished

    switch (pEm->Routine_2)
    {
    case 0:
        SPL_SET_MOVE(pEm, 0x70006);
        pEm->Routine_2 = 1;
        *(ULONG*)&pEm->Spd_x = 0;
        // fall through
    case 1:
        res = Joint_move(pEm, Kan, Seq, 0x200);
        pEm->Routine_2 = pEm->Routine_2 + (CHAR)res;
        break;
    case 2:
        pEm->Routine_2 = 4;
        break;
    case 4:
        SPL_SET_MOVE(pEm, 0x70006);
        pEm->Routine_2 = 5;
        // fall through
    case 5:
        res = Joint_move(pEm, Kan, Seq, 0x10200);
        pEm->Routine_2 = pEm->Routine_2 + (CHAR)res;
        break;
    case 6:
        SPL_SET_ROUTINE(pEm, 0x0001);
        break;
    }
}

static VOID Sherry_mv06(register ENEMY_WORK* pEm)
{
    /*
        The direction is read through a pointer local caching the address of G.Player.Cdir_y, rather than
        reading the field directly before each of the two calls.
    */
    register SHORT* pDir = &G.Player.Cdir_y; // local alias for the player's Cdir_y

    if (Goto01_ck(pEm, *pDir, 0x50) == 0)
    {
        SPL_SET_ROUTINE(pEm, 0x0001);
    }
    else
    {
        Goto01(pEm, *pDir, 0xA0);
    }
}

static VOID Sherry_mv0b_br(register ENEMY_WORK* pEm)
{
    USHORT dist;    // distance to the current goal (SPL_FREE Dist)
    USHORT em_l0;    // distance to the nearest enemy (Em_l[0])
    ENEMY_WORK* pNear0;    // nearest enemy (pSpl_near_em[0]); NULL if none

    pNear0 = pSpl_near_em[0];
    em_l0 = Em_l[0];
    if (pEm->Routine_2 == 0)
    {
        pEm->Timer0 = 0x32;
    }
    if (pEm->Timer0 != 0)
    {
        pEm->Timer0--;
    }
    dist = SPL_FREE(pEm)->Dist;
    if (dist < 100)
    {
        SPL_SET_ROUTINE(pEm, 0x0B01);
    }
    else if ((pEm->Timer0 < 0x1E) && (dist > 1000))
    {
        SPL_SET_ROUTINE(pEm, 0x0D01);
    }
    else
    {
        if (pEm->Timer0 == 0)
        {
            SPL_SET_ROUTINE(pEm, 0x0D01);
        }
        /*
            Near enemy within 1500 (Em_l[0], read at entry) and Sca_info bit 0 clear: head for the near
            enemy X with own Z, turn step 0x30. Otherwise head for Dest_x/Dest_z with turn step -0x30.
        */
        if ((em_l0 < 0x5DC) && ((pEm->Sca_info & 1) == 0))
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
    ULONG res;    // Joint_move result: nonzero when the motion finished

    switch (pEm->Routine_2)
    {
    case 0:
        SPL_SET_MOVE(pEm, 0x30005);
        pEm->Routine_2 = 1;
        *(ULONG*)&pEm->Spd_x = 0;
        pEm->Spd_z = 0;
        pEm->Damage_cnt |= 0x80;
        pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH;
        Snd_se_enem(0, pEm);
        pEm->Be_flg &= 0xFFFFFFFB;
    case 1:
        res = Joint_move(pEm, Kan, Seq, 0x400);
        pEm->Routine_2 = pEm->Routine_2 + (CHAR)res;
        break;
    case 2:
        SPL_SET_ROUTINE(pEm, 0x0001);
        pEm->Damage_cnt = 0;
        pEm->Neck_flg &= ~(NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH);
        break;
    }
}

VOID Spl_dm01(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    ULONG res;    // Joint_move result: nonzero when the motion finished
    LONG v;    // packed Spd_x/Spd_y: sideways speed of -200 or +200 by Routine_1 parity

    switch (pEm->Routine_2)
    {
    case 0:
        pEm->Routine_2 = 1;
        pEm->Spd_z = 0;
        SPL_SET_MOVE(pEm, (UINT)((pEm->Routine_1 & 1) + 0x30003));
        v = (pEm->Routine_1 & 1) * 400 - 200;
        *(LONG*)&pEm->Spd_x = v;    // Spd_x low half, Spd_y high half
        pEm->Damage_cnt |= 0x80;
        pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH;
        ((VOID (*)())Snd_se_enem)(pEm->Routine_2 - 1, pEm);
        pEm->Be_flg &= 0xFFFFFFFB;
        // fall through
    case 1:
        if (pEm->Hokan_flg != 0)
        {
            Add_speedXZ(pEm, 0);
        }
        res = Joint_move(pEm, Kan, Seq, 0x400);
        pEm->Routine_2 = pEm->Routine_2 + (CHAR)res;
        break;
    case 2:
        SPL_SET_ROUTINE(pEm, 0x0001);
        pEm->Damage_cnt = 0;
        pEm->Neck_flg &= ~(NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH);
        break;
    default:
        break;
    }
}

VOID Spl_die00(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    ULONG res;    // Joint_move result: nonzero when the motion finished

    switch (pEm->Routine_2)
    {
    case 0:
        SPL_SET_MOVE(pEm, 0x70002);
        pEm->Routine_2 = 1;
        *(ULONG*)&pEm->Spd_x = 0;
        pEm->Spd_z = 0;
        pEm->Neck_flg = NECK_FLG_DISABLE;
        pEm->Damage_cnt |= 0x80;
        Snd_se_enem(3, pEm);
        G.System_flg |= SYS_GAME_OVER;
        // fall through
    case 1:
        res = Joint_move(pEm, Kan, Seq, 0x200);
        pEm->Routine_2 = pEm->Routine_2 + (CHAR)res;
        break;
    case 2:
        SPL_SET_ROUTINE(pEm, 0x0007);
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
    MATRIX Tm;    // rotation matrix about Y for the candidate direction
    SVECTOR Tsv0;    // Y rotation angle (player Cdir_y plus dir or dir2)
    SVECTOR Tsv1;    // offset of length ll along X, before rotation
    SVECTOR Tsv2;    // rotated offset for dir
    SVECTOR Tsv3;    // rotated offset for dir2
    ULONG L_max;    // distance from G.pEm to the best candidate so far
    ULONG Tmp;    // distance from G.pEm to the dir2 candidate
    SHORT dx;    // X offset from G.pEm to the candidate position
    SHORT dz;    // Z offset from G.pEm to the candidate position

    Tsv0.vy = (*(GLOBAL*)(CHAR*)&G).Player.Cdir_y + dir;  // indirect view: keeps this access direct so the address is not cached across the calls below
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
    // Finds the three living enemies nearest to pEm; L0max to L2max hold their distances, nearest first.
    GLOBAL* pG = &G;    // local alias for the global game state G
    ENEMY_WORK** ppEm;    // walks the enemy slot pointers from G.pEnemy[2]
    LONG x;    // X offset from pEm to the scanned enemy
    LONG z;    // Z offset from pEm to the scanned enemy
    ULONG L0max = 0x7FFFFFFF;    // distance to the nearest enemy so far
    ULONG L1max = 0x7FFFFFFF;    // distance to the second-nearest enemy so far
    ULONG L2max = 0x7FFFFFFF;    // distance to the third-nearest enemy so far
    ULONG Dist;    // distance from pEm to the scanned enemy
    ULONG res;    // Sca_ck_line result: 0 when the line of sight is clear
    ENEMY_WORK* pAem;    // enemy currently scanned
    ENEMY_WORK* pNear_em[3] = { NULL, NULL, NULL };    // three nearest visible enemies, nearest first

    pSpl_near_em[0] = NULL;
    pSpl_near_em[1] = NULL;
    pSpl_near_em[2] = NULL;

    if (pG->Enemy_num != 0)
    {
        ppEm = &pG->pEnemy[2];
        // ppEm is incremented inside each of the three update arms below, and once more on the common path.
        do
        {
            pAem = *ppEm;
            if (!(pAem->Be_flg & 1))
            {
                ppEm++;
                continue;
            }
            if (pAem->Type & 0xC000)
            {
                ppEm++;
                continue;
            }

            x = pAem->Pos_x - pEm->Pos_x;
            z = pAem->Pos_z - pEm->Pos_z;
            Dist = SquareRoot0(x * x + z * z);
            pAem->L_spl = Dist;

            res = Sca_ck_line(pEm->pSin_parts_ptr[pEm->Neck_no].Workm.t, pAem->pSin_parts_ptr[pAem->Neck_no].Workm.t, 0x2080, 1);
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
            pNear_em[0]->L_spl |= 0x40000000;
            pNear_em[0]->Dir_spl = (Em_dir[0] + 0x800) & 0xFFF;
        }

        if (pNear_em[1] != NULL)
        {
            Em_dir[1] = Direction_ck(pEm->Pos_x, pEm->Pos_z, pNear_em[1]->Pos_x, pNear_em[1]->Pos_z);
            pNear_em[1]->L_spl |= 0x80000000;
            pNear_em[1]->Dir_spl = (Em_dir[1] + 0x800) & 0xFFF;
        }

        if (pNear_em[2] != NULL)
        {
            Em_dir[2] = Direction_ck(pEm->Pos_x, pEm->Pos_z, pNear_em[2]->Pos_x, pNear_em[2]->Pos_z);
            pNear_em[2]->L_spl |= 0xC0000000;
            pNear_em[2]->Dir_spl = (Em_dir[2] + 0x800) & 0xFFF;
        }
    }
}

ULONG Spl_em_pos_ck(register ENEMY_WORK* pEm, register ULONG Lim)
{
    LONG goto_res;    // Goto00_ck result toward the near enemy (0 when in range)
    ENEMY_WORK* pNear;    // near enemy being tested
    ULONG ret_bits;    // result bits: 1/2 from the player test, 0x10000/0x20000 from the pEm test
    ULONG near_cnt;    // number of non-NULL pSpl_near_em slots
    ULONG cnt;    // loop counter
    ULONG lim_cnt;    // number of near enemies closer than Lim
    ULONG j;    // index of the near enemy being tested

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
                // 0x10000 when the Goto00_ck test from pEm is 0, else 0x20000; counted in lim_cnt
                goto_res = Goto00_ck(pEm, pNear->Pos_x, pNear->Pos_z, 0x400);
                if (goto_res == 0)
                {
                    ret_bits |= 0x10000;
                }
                else
                {
                    ret_bits |= 0x20000;
                }
                lim_cnt++;
            }
            // 1 when the Goto00_ck test from the player is 0, else 2
            goto_res = Goto00_ck(&G.Player, pNear->Pos_x, pNear->Pos_z, 0x400);
            if (goto_res == 0)
            {
                ret_bits |= 1;
            }
            else
            {
                ret_bits |= 2;
            }
            j++;
        } while (cnt-- > 0);
    }
    if (near_cnt == 0)
    {
        return 0;
    }
    // Upper half set: at least one near enemy with Em_l below Lim
    if ((ret_bits & 0xFFFF0000) != 0)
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
    // Ok_lim/Ng_lim are kept in named locals rather than compared against literal constants directly.
    register UINT Ok_lim = 0x7FFFFFFF;    // distance limit for the clear-path candidate
    register UINT Ng_lim = 0x7FFFFFFF;    // distance limit for the blocked candidate
    LONG goto_res;    // Goto00_ck result toward the near enemy (0 when clear)
    ENEMY_WORK* pNear;    // near enemy being tested
    USHORT* pDist;    // walks Em_l in step with ppNear
    ENEMY_WORK** ppNear;    // walks pSpl_near_em
    INT idx;    // loop counter
    ENEMY_WORK* pCdirOk;    // last near enemy found with a clear path
    ENEMY_WORK* pCdirNg;    // last near enemy found with a blocked path

    pCdirOk = NULL;
    pCdirNg = NULL;
    idx = 2;
    pDist = Em_l;
    ppNear = pSpl_near_em;
    /*
        Up to three near enemies (idx 2, 1, 0), stopping at the first NULL slot. Writing the NULL test
        as an if with an else-break keeps the slot load out of the loop tail.
    */
    do
    {
        pNear = *ppNear;
        if (pNear != NULL)
        {
            goto_res = Goto00_ck(pEm, pNear->Pos_x, pNear->Pos_z, 0x400);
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
    // The clear-path (Ok) enemy wins; otherwise the blocked (Ng) one, which may be NULL.
    if (pCdirOk != NULL)
    {
        return (ULONG)pCdirOk;
    }
    return (ULONG)pCdirNg;
}

ULONG Spl_pllock_get(register ENEMY_WORK* pEm, register ENEMY_WORK* pYo)
{
    ULONG found_pl;    // 1 once the player's current target is among the near enemies
    ENEMY_WORK* pNear;    // near enemy being tested
    ENEMY_WORK** ppNear;    // walks pSpl_near_em
    INT idx;    // loop counter
    ENEMY_WORK* pRet;    // replacement target: a near enemy that is neither the player's target nor pYo
    ULONG** ppPl;    // address of G.Player.pEnemy_ptr, kept for the loop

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
    ENEMY_WORK* pSpl;    // sub-player enemy slot (G.pEnemy[1]) that takes the life loss

    pSpl = G.pEnemy[1];
    if (pSpl->Damage_cnt != 0)
    {
        return pSpl->Damage_cnt;
    }
    pSpl->Life -= Down_life;
    G.SaveData.Dummy[0] -= Down_life;
    SPL_SET_ROUTINE(pSpl, 0x0002);
    if (Mode & 2)
    {
        pSpl->Routine_1 = 2;
    }
    pSpl->Routine_1 += Cdir_ck(pEm, pSpl);
    if (Mode & 1)
    {
        if (pSpl->Life < 0)
        {
            pSpl->Life = 0;
            G.SaveData.Dummy[0] = 0;
        }
        return 0;
    }
    // This path (Mode non-zero with bit 0 clear) falls through with no explicit return statement.
    if (Mode == 0)
    {
        if (pSpl->Life < 0)
        {
            SPL_SET_ROUTINE(pSpl, 0x0003);
            return 2;
        }
        return 0;
    }
}

SHORT Spl_r_pos[2][6] =
{
    { 1000, 1300, -1300, 800, 1920, 1920 },    // 0 //
    { 700, 1100, -1100, 600, 2176, 1920 }      // 1 //
};

// Aida_move indexes this table with Type & 0xF, with no bound check; the declared extent is 11.
VOID* Aida_Move_type[11] =
{
    (VOID*)Aida_Move_type00,  // 0 //
    (VOID*)Aida_Move_type01,  // 1 //
    (VOID*)Aida_Move_type02,  // 2 //
    (VOID*)Aida_Move_type03,  // 3 //
    (VOID*)Aida_Move_type04,  // 4 //
    (VOID*)Aida_Move_type05,  // 5 //
    (VOID*)Aida_Move_type06,  // 6 //
    (VOID*)Aida_Move_type07,  // 7 //
    (VOID*)Aida_Move_type08,  // 8 //
    (VOID*)Aida_Move_type09,  // 9 //
    (VOID*)Aida_Move_type0a,  // 10 //
};

// 11 one-byte start states, OR'd into the sprite flag; the declared extent is 11.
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

static UCHAR Spl_pos_ck_timer = 0xF;    // initialiser for the tentative declaration above

VOID* Aida_mv_br_type00[] =
{
    (VOID*)Aida_mv00_br,  // 0 //
    (VOID*)Aida_mv01_br_1,  // 1 //
    (VOID*)Aida_mv02_br_1,  // 2 //
    (VOID*)Aida_mv03_br,  // 3 //
    (VOID*)Aida_mv04_br,  // 4 //
    (VOID*)Aida_mv05_br,  // 5 //
    (VOID*)Aida_mv06_br,  // 6 //
    (VOID*)Aida_mv07_br,  // 7 //
    (VOID*)Aida_mv08_br,  // 8 //
    (VOID*)Aida_mv09_br,  // 9 //
    (VOID*)Aida_mv0a_br,  // 10 //
    (VOID*)Aida_mv0a,  // 11 //
    (VOID*)Aida_mv0b,  // 12 //
    (VOID*)Aida_mv0c_br,  // 13 //
};

VOID* Aida_mv_type00[] =
{
    (VOID*)Aida_mv00,  // 0 //
    (VOID*)Aida_mv01,  // 1 //
    (VOID*)Aida_mv02,  // 2 //
    (VOID*)Aida_mv03,  // 3 //
    (VOID*)Aida_mv04,  // 4 //
    (VOID*)Aida_mv05,  // 5 //
    (VOID*)Aida_mv06,  // 6 //
    (VOID*)Aida_mv07,  // 7 //
    (VOID*)Aida_mv08,  // 8 //
    (VOID*)Aida_mv09,  // 9 //
    (VOID*)Aida_mv_nop_br,  // 10 //
    (VOID*)Aida_mv04,  // 11 //
    (VOID*)Aida_mv03,  // 12 //
    (VOID*)Aida_mv04,  // 13 //
};

VOID* Aida_mv_br_type01[] =
{
    (VOID*)Aida_mv00_br_1,  // 0 //
    (VOID*)Aida_mv01_br,  // 1 //
    (VOID*)Aida_mv02_br,  // 2 //
    (VOID*)Aida_mv03_br,  // 3 //
    (VOID*)Aida_mv04_br,  // 4 //
    (VOID*)Aida_mv05_br,  // 5 //
    (VOID*)Aida_mv06_br,  // 6 //
    (VOID*)Aida_mv07_br,  // 7 //
    (VOID*)Aida_mv08_br,  // 8 //
    (VOID*)Aida_mv09_br,  // 9 //
    (VOID*)Aida_mv0a_br,  // 10 //
    (VOID*)Aida_mv0a,  // 11 //
    (VOID*)Aida_mv0b_br_1,  // 12 //
    (VOID*)Aida_mv0c_br,  // 13 //
};

VOID* Aida_mv_br_type02[] =
{
    (VOID*)Aida_mv00_br,  // 0 //
    (VOID*)Aida_mv01_br,  // 1 //
    (VOID*)Aida_mv02_br,  // 2 //
    (VOID*)Aida_mv03_br,  // 3 //
    (VOID*)Aida_mv04_br,  // 4 //
    (VOID*)Aida_mv05_br,  // 5 //
    (VOID*)Aida_mv06_br,  // 6 //
    (VOID*)Aida_mv07_br,  // 7 //
    (VOID*)Aida_mv08_br,  // 8 //
    (VOID*)Aida_mv09_br,  // 9 //
    (VOID*)Aida_mv0a_br,  // 10 //
    (VOID*)Aida_mv0a,  // 11 //
    (VOID*)Aida_mv0b_br_1,  // 12 //
    (VOID*)Aida_mv0c_br,  // 13 //
};

VOID* Aida_mv_br_type03[] =
{
    (VOID*)Aida_mv00_br_1,  // 0 //
    (VOID*)Aida_mv01_br,  // 1 //
    (VOID*)Aida_mv02_br,  // 2 //
    (VOID*)Aida_mv03_br,  // 3 //
    (VOID*)Aida_mv04_br,  // 4 //
    (VOID*)Aida_mv05_br,  // 5 //
    (VOID*)Aida_mv06_br,  // 6 //
    (VOID*)Aida_mv07_br,  // 7 //
    (VOID*)Aida_mv08_br,  // 8 //
    (VOID*)Aida_mv09_br,  // 9 //
    (VOID*)Aida_mv0a_br,  // 10 //
    (VOID*)Aida_mv0b_br,  // 11 //
    (VOID*)Aida_mv0b_br_1,  // 12 //
    (VOID*)Aida_mv0c_br,  // 13 //
};

VOID* Aida_mv_br_type04[] =
{
    (VOID*)Aida_mv00_br,  // 0 //
    (VOID*)Aida_mv01_br,  // 1 //
    (VOID*)Aida_mv02_br,  // 2 //
    (VOID*)Aida_mv03_br,  // 3 //
    (VOID*)Aida_mv04_br,  // 4 //
    (VOID*)Aida_mv05_br,  // 5 //
    (VOID*)Aida_mv06_br,  // 6 //
    (VOID*)Aida_mv07_br,  // 7 //
    (VOID*)Aida_mv08_br,  // 8 //
    (VOID*)Aida_mv09_br,  // 9 //
    (VOID*)Aida_mv0a_br,  // 10 //
    (VOID*)Aida_mv0b_br,  // 11 //
    (VOID*)Aida_mv0b_br_1,  // 12 //
    (VOID*)Aida_mv0c_br,  // 13 //
};

VOID* Aida_mv_br_type05[] =
{
    (VOID*)Aida_mv00_br_1,  // 0 //
    (VOID*)Aida_mv01_br,  // 1 //
    (VOID*)Aida_mv02_br,  // 2 //
    (VOID*)Aida_mv03_br,  // 3 //
    (VOID*)Aida_mv04_br,  // 4 //
    (VOID*)Aida_mv05_br,  // 5 //
    (VOID*)Aida_mv06_br,  // 6 //
    (VOID*)Aida_mv07_br,  // 7 //
    (VOID*)Aida_mv08_br,  // 8 //
    (VOID*)Aida_mv09_br,  // 9 //
    (VOID*)Aida_mv0a_br,  // 10 //
    (VOID*)Aida_mv0a,  // 11 //
    (VOID*)Aida_mv0b_br_1,  // 12 //
    (VOID*)Aida_mv0c_br,  // 13 //
};

VOID* Aida_mv_br_type06[] =
{
    (VOID*)Aida_mv00_br,  // 0 //
    (VOID*)Aida_mv01_br,  // 1 //
    (VOID*)Aida_mv02_br,  // 2 //
    (VOID*)Aida_mv03_br,  // 3 //
    (VOID*)Aida_mv04_br,  // 4 //
    (VOID*)Aida_mv05_br,  // 5 //
    (VOID*)Aida_mv06_br,  // 6 //
    (VOID*)Aida_mv07_br,  // 7 //
    (VOID*)Aida_mv08_br,  // 8 //
    (VOID*)Aida_mv09_br,  // 9 //
    (VOID*)Aida_mv0a_br,  // 10 //
    (VOID*)Aida_mv0a,  // 11 //
    (VOID*)Aida_mv0b_br_1,  // 12 //
    (VOID*)Aida_mv0c_br,  // 13 //
};

VOID* Aida_mv_br_type07[] =
{
    (VOID*)Aida_mv00_br_1,  // 0 //
    (VOID*)Aida_mv01_br,  // 1 //
    (VOID*)Aida_mv02_br,  // 2 //
    (VOID*)Aida_mv03_br,  // 3 //
    (VOID*)Aida_mv04_br,  // 4 //
    (VOID*)Aida_mv05_br,  // 5 //
    (VOID*)Aida_mv06_br,  // 6 //
    (VOID*)Aida_mv07_br,  // 7 //
    (VOID*)Aida_mv08_br,  // 8 //
    (VOID*)Aida_mv09_br,  // 9 //
    (VOID*)Aida_mv0a_br,  // 10 //
    (VOID*)Aida_mv0b_br,  // 11 //
    (VOID*)Aida_mv0b_br_1,  // 12 //
    (VOID*)Aida_mv0c_br,  // 13 //
};

VOID* Aida_mv_br_type08[] =
{
    (VOID*)Aida_mv00_br,  // 0 //
    (VOID*)Aida_mv01_br,  // 1 //
    (VOID*)Aida_mv02_br,  // 2 //
    (VOID*)Aida_mv03_br,  // 3 //
    (VOID*)Aida_mv04_br,  // 4 //
    (VOID*)Aida_mv05_br,  // 5 //
    (VOID*)Aida_mv06_br,  // 6 //
    (VOID*)Aida_mv07_br,  // 7 //
    (VOID*)Aida_mv08_br,  // 8 //
    (VOID*)Aida_mv09_br,  // 9 //
    (VOID*)Aida_mv0a_br,  // 10 //
    (VOID*)Aida_mv0b_br,  // 11 //
    (VOID*)Aida_mv0b_br_1,  // 12 //
    (VOID*)Aida_mv0c_br,  // 13 //
};

VOID* Aida_mv_br_type09[] =
{
    (VOID*)Aida_mv00_br_1,  // 0 //
    (VOID*)Aida_mv01_br,  // 1 //
    (VOID*)Aida_mv02_br,  // 2 //
    (VOID*)Aida_mv03_br,  // 3 //
    (VOID*)Aida_mv04_br,  // 4 //
    (VOID*)Aida_mv05_br,  // 5 //
    (VOID*)Aida_mv06_br,  // 6 //
    (VOID*)Aida_mv07_br,  // 7 //
    (VOID*)Aida_mv08_br,  // 8 //
    (VOID*)Aida_mv09_br,  // 9 //
    (VOID*)Aida_mv0a_br,  // 10 //
    (VOID*)Aida_mv0b_br,  // 11 //
    (VOID*)Aida_mv0b_br_1,  // 12 //
    (VOID*)Aida_mv0c_br,  // 13 //
};

VOID* Aida_mv_br_type0a[] =
{
    (VOID*)Aida_mv00_br,  // 0 //
    (VOID*)Aida_mv01_br,  // 1 //
    (VOID*)Aida_mv02_br,  // 2 //
    (VOID*)Aida_mv03_br,  // 3 //
    (VOID*)Aida_mv04_br,  // 4 //
    (VOID*)Aida_mv05_br,  // 5 //
    (VOID*)Aida_mv06_br,  // 6 //
    (VOID*)Aida_mv07_br,  // 7 //
    (VOID*)Aida_mv08_br,  // 8 //
    (VOID*)Aida_mv09_br,  // 9 //
    (VOID*)Aida_mv0a_br,  // 10 //
    (VOID*)Aida_mv0b_br,  // 11 //
    (VOID*)Aida_mv0b_br_1,  // 12 //
    (VOID*)Aida_mv0c_br,  // 13 //
};

/*
    Aida attack selector per enemy, indexed by enemy Id - 0x10. 0 = em10 handler, 1 = em25 (Id 0x25),
    2 = em26 (Id 0x26).
*/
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

VOID* Aida_em_at00_pl[] =
{
    (VOID*)Aida_em10_at00_pl,  // 0 //
    (VOID*)Aida_em25_at00_pl,  // 1 //
    (VOID*)Aida_em26_at00_pl,  // 2 //
};

VOID* Aida_em_at00_spl[] =
{
    (VOID*)Aida_em10_at00_spl,  // 0 //
    (VOID*)Aida_em25_at00_spl,  // 1 //
    (VOID*)Aida_em26_at00_spl,  // 2 //
};

VOID* Aida_em_at01[] =
{
    (VOID*)Aida_em10_at01,  // 0 //
    (VOID*)Aida_em25_at01,  // 1 //
    (VOID*)Aida_em26_at01,  // 2 //
};

VOID* Aida_mv05_w1_br_tbl[] =
{
    (VOID*)Aida_mv05_w1_t0_br,  // 0 //
    (VOID*)Aida_mv05_w1_t1_br,  // 1 //
    (VOID*)Aida_mv05_w1_t2_br,  // 2 //
    (VOID*)Aida_mv05_w1_t3_br,  // 3 //
    (VOID*)Aida_mv05_w1_t4_br,  // 4 //
    (VOID*)Aida_mv05_w1_t5_br,  // 5 //
};

VOID* Aida_mv05_w1_tbl[] =
{
    (VOID*)Aida_mv05_w1_t0,  // 0 //
    (VOID*)Aida_mv05_w1_t1,  // 1 //
    (VOID*)Aida_mv05_w1_t2,  // 2 //
    (VOID*)Aida_mv05_w1_t3,  // 3 //
    (VOID*)Aida_mv05_w1_t4,  // 4 //
    (VOID*)Aida_mv05_w1_t5,  // 5 //
};

VOID* Aida_em_at05[] =
{
    (VOID*)Aida_em10_at05,  // 0 //
    (VOID*)Aida_em10_at05,  // 1 //
};

// Sherry_move indexes this table with Type & 0xF, with no bound check; the declared extent is 11.
VOID* Sherry_Move_type[11] =
{
    (VOID*)Sherry_Move_type00,  // 0 //
    (VOID*)Sherry_Move_type01,  // 1 //
    (VOID*)Sherry_Move_type02,  // 2 //
    (VOID*)Sherry_Move_type03,  // 3 //
    (VOID*)Sherry_Move_type04,  // 4 //
    (VOID*)Sherry_Move_type05,  // 5 //
    (VOID*)Sherry_Move_type06,  // 6 //
    (VOID*)Sherry_Move_type07,  // 7 //
    (VOID*)Sherry_Move_type08,  // 8 //
    (VOID*)Sherry_Move_type09,  // 9 //
    (VOID*)Sherry_Move_type0a,  // 10 //
};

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

VOID* Sherry_mv_br_type00[] =
{
    (VOID*)Sherry_mv00_br,  // 0 //
    (VOID*)Sherry_mv01_br,  // 1 //
    (VOID*)Sherry_mv02_br,  // 2 //
    (VOID*)Aida_mv03_br,  // 3 //
    (VOID*)Aida_mv04_br,  // 4 //
    (VOID*)Aida_mv05_br,  // 5 //
    (VOID*)Spl_nop_br,  // 6 //
    (VOID*)Aida_mv07_br,  // 7 //
    (VOID*)Aida_mv08_br,  // 8 //
    (VOID*)Aida_mv09_br,  // 9 //
    (VOID*)Aida_mv0a_br,  // 10 //
    (VOID*)Sherry_mv06,  // 11 //
    (VOID*)Sherry_mv0b_br,  // 12 //
    (VOID*)Aida_mv0c_br,  // 13 //
};

VOID* Sherry_mv_br_type01[] =
{
    (VOID*)Sherry_mv00_br,  // 0 //
    (VOID*)Sherry_mv01_br,  // 1 //
    (VOID*)Sherry_mv02_br,  // 2 //
    (VOID*)Aida_mv03_br,  // 3 //
    (VOID*)Aida_mv04_br,  // 4 //
    (VOID*)Aida_mv05_br,  // 5 //
    (VOID*)Spl_nop_br,  // 6 //
    (VOID*)Aida_mv07_br,  // 7 //
    (VOID*)Aida_mv08_br,  // 8 //
    (VOID*)Aida_mv09_br,  // 9 //
    (VOID*)Aida_mv0a_br,  // 10 //
    (VOID*)Sherry_mv06,  // 11 //
    (VOID*)Sherry_mv0b_br,  // 12 //
    (VOID*)Aida_mv0c_br,  // 13 //
};

VOID* Sherry_mv_br_type02[] =
{
    (VOID*)Sherry_mv00_br,  // 0 //
    (VOID*)Sherry_mv01_br,  // 1 //
    (VOID*)Sherry_mv02_br,  // 2 //
    (VOID*)Aida_mv03_br,  // 3 //
    (VOID*)Aida_mv04_br,  // 4 //
    (VOID*)Aida_mv05_br,  // 5 //
    (VOID*)Spl_nop_br,  // 6 //
    (VOID*)Aida_mv07_br,  // 7 //
    (VOID*)Aida_mv08_br,  // 8 //
    (VOID*)Aida_mv09_br,  // 9 //
    (VOID*)Aida_mv0a_br,  // 10 //
    (VOID*)Sherry_mv06,  // 11 //
    (VOID*)Sherry_mv0b_br,  // 12 //
    (VOID*)Aida_mv0c_br,  // 13 //
};

VOID* Sherry_mv_br_type03[] =
{
    (VOID*)Sherry_mv00_br,  // 0 //
    (VOID*)Sherry_mv01_br,  // 1 //
    (VOID*)Sherry_mv02_br,  // 2 //
    (VOID*)Aida_mv03_br,  // 3 //
    (VOID*)Aida_mv04_br,  // 4 //
    (VOID*)Aida_mv05_br,  // 5 //
    (VOID*)Spl_nop_br,  // 6 //
    (VOID*)Aida_mv07_br,  // 7 //
    (VOID*)Aida_mv08_br,  // 8 //
    (VOID*)Aida_mv09_br,  // 9 //
    (VOID*)Aida_mv0a_br,  // 10 //
    (VOID*)Sherry_mv06,  // 11 //
    (VOID*)Sherry_mv0b_br,  // 12 //
    (VOID*)Aida_mv0c_br,  // 13 //
};

VOID* Sherry_mv_br_type04[] =
{
    (VOID*)Sherry_mv00_br,  // 0 //
    (VOID*)Sherry_mv01_br,  // 1 //
    (VOID*)Sherry_mv02_br,  // 2 //
    (VOID*)Aida_mv03_br,  // 3 //
    (VOID*)Aida_mv04_br,  // 4 //
    (VOID*)Aida_mv05_br,  // 5 //
    (VOID*)Spl_nop_br,  // 6 //
    (VOID*)Aida_mv07_br,  // 7 //
    (VOID*)Aida_mv08_br,  // 8 //
    (VOID*)Aida_mv09_br,  // 9 //
    (VOID*)Aida_mv0a_br,  // 10 //
    (VOID*)Sherry_mv06,  // 11 //
    (VOID*)Sherry_mv0b_br,  // 12 //
    (VOID*)Aida_mv0c_br,  // 13 //
};

VOID* Sherry_mv_br_type05[] =
{
    (VOID*)Sherry_mv00_br,  // 0 //
    (VOID*)Sherry_mv01_br,  // 1 //
    (VOID*)Sherry_mv02_br,  // 2 //
    (VOID*)Aida_mv03_br,  // 3 //
    (VOID*)Aida_mv04_br,  // 4 //
    (VOID*)Aida_mv05_br,  // 5 //
    (VOID*)Spl_nop_br,  // 6 //
    (VOID*)Aida_mv07_br,  // 7 //
    (VOID*)Aida_mv08_br,  // 8 //
    (VOID*)Aida_mv09_br,  // 9 //
    (VOID*)Aida_mv0a_br,  // 10 //
    (VOID*)Sherry_mv06,  // 11 //
    (VOID*)Sherry_mv0b_br,  // 12 //
    (VOID*)Aida_mv0c_br,  // 13 //
};

VOID* Sherry_mv_br_type06[] =
{
    (VOID*)Sherry_mv00_br,  // 0 //
    (VOID*)Sherry_mv01_br,  // 1 //
    (VOID*)Sherry_mv02_br,  // 2 //
    (VOID*)Aida_mv03_br,  // 3 //
    (VOID*)Aida_mv04_br,  // 4 //
    (VOID*)Aida_mv05_br,  // 5 //
    (VOID*)Spl_nop_br,  // 6 //
    (VOID*)Aida_mv07_br,  // 7 //
    (VOID*)Aida_mv08_br,  // 8 //
    (VOID*)Aida_mv09_br,  // 9 //
    (VOID*)Aida_mv0a_br,  // 10 //
    (VOID*)Sherry_mv06,  // 11 //
    (VOID*)Sherry_mv0b_br,  // 12 //
    (VOID*)Aida_mv0c_br,  // 13 //
};

VOID* Sherry_mv_br_type07[] =
{
    (VOID*)Sherry_mv00_br,  // 0 //
    (VOID*)Sherry_mv01_br,  // 1 //
    (VOID*)Sherry_mv02_br,  // 2 //
    (VOID*)Aida_mv03_br,  // 3 //
    (VOID*)Aida_mv04_br,  // 4 //
    (VOID*)Aida_mv05_br,  // 5 //
    (VOID*)Spl_nop_br,  // 6 //
    (VOID*)Aida_mv07_br,  // 7 //
    (VOID*)Aida_mv08_br,  // 8 //
    (VOID*)Aida_mv09_br,  // 9 //
    (VOID*)Aida_mv0a_br,  // 10 //
    (VOID*)Sherry_mv06,  // 11 //
    (VOID*)Sherry_mv0b_br,  // 12 //
    (VOID*)Aida_mv0c_br,  // 13 //
};

VOID* Sherry_mv_br_type08[] =
{
    (VOID*)Sherry_mv00_br,  // 0 //
    (VOID*)Sherry_mv01_br,  // 1 //
    (VOID*)Sherry_mv02_br,  // 2 //
    (VOID*)Aida_mv03_br,  // 3 //
    (VOID*)Aida_mv04_br,  // 4 //
    (VOID*)Aida_mv05_br,  // 5 //
    (VOID*)Spl_nop_br,  // 6 //
    (VOID*)Aida_mv07_br,  // 7 //
    (VOID*)Aida_mv08_br,  // 8 //
    (VOID*)Aida_mv09_br,  // 9 //
    (VOID*)Aida_mv0a_br,  // 10 //
    (VOID*)Sherry_mv06,  // 11 //
    (VOID*)Sherry_mv0b_br,  // 12 //
    (VOID*)Aida_mv0c_br,  // 13 //
};

VOID* Sherry_mv_br_type09[] =
{
    (VOID*)Sherry_mv00_br,  // 0 //
    (VOID*)Sherry_mv01_br,  // 1 //
    (VOID*)Sherry_mv02_br,  // 2 //
    (VOID*)Aida_mv03_br,  // 3 //
    (VOID*)Aida_mv04_br,  // 4 //
    (VOID*)Aida_mv05_br,  // 5 //
    (VOID*)Spl_nop_br,  // 6 //
    (VOID*)Aida_mv07_br,  // 7 //
    (VOID*)Aida_mv08_br,  // 8 //
    (VOID*)Aida_mv09_br,  // 9 //
    (VOID*)Aida_mv0a_br,  // 10 //
    (VOID*)Sherry_mv06,  // 11 //
    (VOID*)Sherry_mv0b_br,  // 12 //
    (VOID*)Aida_mv0c_br,  // 13 //
};

VOID* Sherry_mv_br_type0a[] =
{
    (VOID*)Sherry_mv00_br,  // 0 //
    (VOID*)Sherry_mv01_br,  // 1 //
    (VOID*)Sherry_mv02_br,  // 2 //
    (VOID*)Aida_mv03_br,  // 3 //
    (VOID*)Aida_mv04_br,  // 4 //
    (VOID*)Aida_mv05_br,  // 5 //
    (VOID*)Spl_nop_br,  // 6 //
    (VOID*)Aida_mv07_br,  // 7 //
    (VOID*)Aida_mv08_br,  // 8 //
    (VOID*)Aida_mv09_br,  // 9 //
    (VOID*)Aida_mv0a_br,  // 10 //
    (VOID*)Sherry_mv06,  // 11 //
    (VOID*)Sherry_mv0b_br,  // 12 //
    (VOID*)Aida_mv0c_br,  // 13 //
};

SHORT Em_dir[3];    // direction from the scanning enemy to each near enemy

ENEMY_WORK* pSpl_near_em[3];    // nearest 3 enemies found by the proximity scan

USHORT Em_l[3];    // distance to each near enemy, same index as pSpl_near_em
