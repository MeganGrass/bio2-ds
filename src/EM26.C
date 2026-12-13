/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\EM26.C
 */

#define EM_SUB_TU_RND_ALT_DECL      // EM_SUB.H: declarations the matching build needs
#include "EM26.H"
#include <LIBGS.H>
#include "EM_SUB.H"
#include "ESP.H"
#include "JOINT.H"
#include "MAIN.H"
#include "OBA.H"
#include "PAD.H"
#include "PLAYER.H"
#include "SCA.H"
#include "SCE_AT.H"
#include "SND.H"
#include "SPL_AUTO.H"
#include "MATRIX.H"
#include "EM\EM_BE.H"
#include "FLAG\FLAG_ROOM_PL.H"
#include "FLAG\FLAG_STATUS.H"
#include "FLAG\FLAG_STOP.H"
#include "PL\PL_BE.H"
#include "SCE\SCE_OM.H"

#define EF ((EM26_FREE*)EM_FREE_AREA(pEm))    // this enemy's EM26_FREE

// top-level routines, indexed by Routine_0; entries 5 and 6 are null
static CODE_PTR Em26_routine_0[8] =
{
    &Em26_Init,         // EM_R0_INIT //
    &Em26_Move,         // EM_R0_MOVE //
    &Em26_Damage,       // EM_R0_DAMAGE //
    &Em26_Die,          // EM_R0_DIE //
    &Em26_Scenario,     // EM_R0_SCENARIO //
    0,                  // 5 //
    0,                  // 6 //
    &Em26_Dead,         // EM_R0_DEAD //
};

// starting movement routine (Routine_1), indexed by the low byte of Type
static UCHAR routine_tbl[6] =
{
    EM26_R1_IDLE,       // 0 //
    EM26_R1_IDLE,       // 1 //
    EM26_R1_WALK,       // 2 //
    EM26_R1_SWIM,       // 3 //
    EM26_R1_FALL,       // 4 //
    EM26_R1_FALL,       // 5 //
};

// movement routines, indexed by Routine_1
static CODE_PTR em26_move_tbl[5] =
{
    &Em26_Mv_dummy,     // EM26_R1_IDLE //
    &Em26_Mv_walk,      // EM26_R1_WALK //
    &Em26_Mv_fall,      // EM26_R1_FALL //
    &Em26_Mv_jump,      // EM26_R1_JUMP //
    &Em26_Mv_swim,      // EM26_R1_SWIM //
};

// walk sub-states, indexed by Routine_2
static CODE_PTR mv_walk_tbl[2] =
{
    &Em26_Mv_walk00,    // EM26_WALK_PAUSE //
    &Em26_Mv_walk10,    // EM26_WALK_MOVE //
};

// Set_blood type used on death, indexed by Routine_1 - 1
static UCHAR dieblood_type_tbl[20] =
{
    0, // 0 //
    0, // 1 //
    0, // 2 //
    0, // 3 //
    0, // 4 //
    0, // 5 //
    0, // 6 //
    0, // 7 //
    0, // 8 //
    3, // 9 //
    4, // 10 //
    0, // 11 //
    0, // 12 //
    0, // 13 //
    0, // 14 //
    3, // 15 //
    0, // 16 //
    0, // 17 //
    0, // 18 //
    0, // 19 //
};

// { Id, Type, Dir, Zoom } effect settings, indexed by Set_blood type & EM26_BLOOD_ROW
static BLOOD_DIR_TBL blood_id_tbl[5] =
{
    { 0,  ESP_TYPE(1, 3), 0,         ONE  }, // 0 //
    { 0,  ESP_TYPE(1, 0), ANGLE_180, 2048 }, // 1 //
    { 26, ESP_TYPE(0, 0), 0,         1024 }, // 2 //
    { 5,  ESP_TYPE(4, 0), 0,         ONE  }, // 3 //
    { 4,  ESP_TYPE(7, 1), 0,         3072 }, // 4 //
};

VOID EM_MAIN(ENEMY_WORK* pEm)
{
    if (!StopFlag(STOP_EM))
    {
        if (pEm->Damage_cnt & DAMAGE_CNT_MASK)
        {
            pEm->Damage_cnt--;
        }

        Em26_routine_0[pEm->Routine_0](pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr);

        pEm->nFloor = -pEm->Pos_y / 1800;

        if (pEm->Be_flg)
        {
            Oba_ck_em(pEm);
            Sca_ck_em(pEm, SCA_EM);
        }
    }
}

static VOID Em26_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register ULONG i;

    pEm->Life = 1;

    pEm->Damage_flg = 0;
    pEm->Sce_flg = SCE_FLG_CLEAR;
    pEm->Down_cnt = 0;
    for (i = 0; i < 12; i++)
    {
        ((ULONG*)EM_FREE_AREA(pEm))[i] = 0;
    }

    SetMove(pEm, 0, 0, 15);

    pEm->Be_flg |= (EM_BE_EFF_CLUT_LO | EM_BE_EFF_CLUT_HI | EM_BE_HIT_PART0);
    pEm->Neck_flg = 0;
    pEm->Neck_no = 0;

    EF->kasakasarot = 0x78;
    EF->No_catch_cnt = Rnd() & 0x1F;
    EF->pTarget_pl = &G.Player;

    pEm->nOba = 1;
    pEm->Atd[0].Ofs_x = 0;
    pEm->Atd[0].Ofs_y = -10;
    pEm->Atd[0].Ofs_z = 0;
    pEm->Atd[0].At_w = 10;
    pEm->Atd[0].At_h = 10;
    pEm->Atd[0].At_d = 10;
    pEm->Atd[0].W = 10;
    pEm->Atd[0].D = 10;
    pEm->Eff_at_r = 20;

    pEm->Spd_x = 0;
    pEm->Spd_y = 0;
    pEm->Spd_z = 0;

    pEm->Cdir_x = 0;
    pEm->Cdir_z = 0;

    pEm->Damage_cnt = 6;
    pEm->Timer0 = 0;

    *(ULONG*)&pEm->Routine_0 = (routine_tbl[(UCHAR)pEm->Type] << 8) + EM_R0_MOVE;

    switch ((UCHAR)pEm->Type)
    {
    case TYPE_26_HIDDEN:
        pEm->Be_flg |= (EM_BE_DYING | SC_AT | EM_BE_OBJ_INTERACT | KAGE_MASK | DISP_OFF);

        pEm->Life = -1;
        pEm->Type |= EM_TYPE_SCE_FLG;
        break;

    case TYPE_26_IDLE:
    case TYPE_26_WALK:
    case TYPE_26_SWIM:
        break;

    case TYPE_26_FALL:
    case TYPE_26_FALL_WATER:
        pEm->Be_flg &= ~EM_BE_HIT_PART_MASK;
        pEm->Be_flg |= EM_BE_DYING;
        pEm->Spd_x = 200;
        break;
    }

    Kage_work_set(&pEm->pKage_work, 0, 0xC800C8, 0, &pEm->Pos_x);

    if (Water_ck(pEm->Pos_x, pEm->Pos_z))
    {
        pEm->Be_flg |= KAGE_MASK;
    }
}

static VOID Em26_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    em26_move_tbl[pEm->Routine_1](pEm, Kan, Seq);
}

static VOID Em26_Mv_dummy(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x400);
}

static VOID Em26_Mv_walk(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PLAYER_WORK* pTg;    // chased player
    register LONG Dir0;           // Goto00_ck turn result; 0 once facing the target
    register LONG dist;           // distance to pTg (L_spl unmasked)

    mv_walk_tbl[pEm->Routine_2](pEm, Kan, Seq);

    pTg = EF->pTarget_pl;

    Dir0 = Goto00_ck(pEm, pTg->Pos_x, pTg->Pos_z, 0x100);

    if (EF->No_catch_cnt)
    {
        EF->No_catch_cnt--;
    }

    dist = (pTg == &G.Player) ? pEm->L_pl : pEm->L_spl;
    if (dist < 2000 && !Dir0)
    {
        if (!EF->No_catch_cnt && !(pTg->Damage_cnt & DAMAGE_CNT_HOLD))
        {
            pEm->Routine_1 = EM26_R1_JUMP;
            *(USHORT*)&pEm->Routine_2 = RNO_INIT;
        }
    }

    if (pEm->L_pl < 500 && (G.Room_player_flg & (ROOM_PF_STATE_B | ROOM_PF_LOUD_STEP)) && pEm->nFloor == G.Player.nFloor)
    {
        if (*(USHORT*)&G.Player.Routine_0 == SetActorSubState(PL_R0_MOVE, PL_R1_MV_WALK) || *(USHORT*)&G.Player.Routine_0 == SetActorSubState(PL_R0_MOVE, PL_R1_MV_RUN) ||
            *(USHORT*)&G.Player.Routine_0 == SetActorSubState(PL_R0_MOVE, PL_R1_MV_BACK) || *(USHORT*)&G.Player.Routine_0 == SetActorSubState(PL_R0_MOVE, PL_R1_MV_TURN))
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_DIE, RNO_INIT, RNO_INIT);
            Pad_vib_set0(1, 0);
            Pad_vib_set1(3, 80, 0);
        }
    }

    if (StatFlag(STAT_SUB_PLAYER))
    {
        pTg = (PLAYER_WORK*)G.pEnemy[1];
        if (pEm->nFloor == pTg->nFloor)
        {
            if (SplDist(pEm) < 500)
            {
                if (*(USHORT*)&pTg->Routine_0 == SetActorSubState(PL_R0_MOVE, PL_R1_MV_WALK) || *(USHORT*)&pTg->Routine_0 == SetActorSubState(PL_R0_MOVE, PL_R1_MV_RUN) ||
                    *(USHORT*)&pTg->Routine_0 == SetActorSubState(PL_R0_MOVE, PL_R1_MV_BACK) || *(USHORT*)&pTg->Routine_0 == SetActorSubState(PL_R0_MOVE, PL_R1_MV_TURN))
                {
                    *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_DIE, RNO_INIT, RNO_INIT);
                }
            }
        }
    }

    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x400);
}

static VOID Em26_Mv_walk00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_3)
    {
    case RNO_INIT:
        pEm->Routine_3 = EM26_WALK_WAIT;

        pEm->Timer0 = (Rnd() + 0x1E) & (EF->Atck_flg * 30 + 0x3F);
        EF->Atck_flg = 0;
        *(SCHAR*)&EF->Chase_rot = ((0x1111 >> (Rnd() & 0xF)) & 1) ? -0x40 : 0x40;

        if (StatFlag(STAT_SUB_PLAYER))
        {
            if (pEm->L_pl < SplDist(pEm))
            {
                EF->pTarget_pl = &G.Player;
            }
            else
            {
                EF->pTarget_pl = (PLAYER_WORK*)G.pEnemy[1];
            }
        }

    case EM26_WALK_WAIT:
        if ((USHORT)pEm->Timer0-- == 0)
        {
            *(USHORT*)&pEm->Routine_2 = SetActorSubState(EM26_WALK_MOVE, RNO_INIT);
        }
    }

    if (!Get_sc_hit(pEm))
    {
        pEm->Routine_1 = EM26_R1_FALL;
        *(USHORT*)&pEm->Routine_2 = RNO_INIT;
    }
}

static VOID Em26_Mv_walk10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PLAYER_WORK* pTg;    // chased player

    pTg = EF->pTarget_pl;

    switch (pEm->Routine_3)
    {
    case RNO_INIT:
        pEm->Routine_3 = EM26_WALK_STEP;

        pEm->Spd_x = (Rnd() & 0x3F) + 0x5A;

        pEm->Spd_z = 0;

        pEm->Timer0 = Rnd() & 0x4E;

    case EM26_WALK_STEP:
        Goto00(pEm, pTg->Pos_x, pTg->Pos_z, (SCHAR)EF->Chase_rot);

        pEm->Cdir_y += (SCHAR)EF->kasakasarot;
        *(SCHAR*)&EF->kasakasarot *= -1;

        if ((USHORT)pEm->Timer0-- == 0)
        {
            *(USHORT*)&pEm->Routine_2 = RNO_INIT;
        }
    }

    Add_speedXZ(pEm, (SCHAR)EF->kasakasarot);

    if (Water_ck(pEm->Pos_x, pEm->Pos_z))
    {
        pEm->Pos_x = pEm->Old_x;
        pEm->Pos_y = pEm->Old_y;
        pEm->Pos_z = pEm->Old_z;
    }
    else
    {
        if (!Get_sc_hit(pEm))
        {
            pEm->Routine_1 = EM26_R1_FALL;
            *(USHORT*)&pEm->Routine_2 = RNO_INIT;
        }
    }
}

static VOID Em26_Mv_fall(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register LONG hit;    // Get_sc_hit result: 0 airborne, 1 on ground, negative water level

    if (!pEm->Routine_2)
    {
        pEm->Routine_2 = EM26_FALL_AIR;
        pEm->Spd_y = 40;
        pEm->Be_flg |= EM_BE_DYING;
        EF->Jump_flg = 1;
    }

    Add_speedXYZ(pEm, 0, 0);
    if (pEm->Spd_y < 800)
    {
        pEm->Spd_y += 40;
    }
    else
    {
        pEm->Spd_y = 800;
    }

    pEm->Damage_cnt = DAMAGE_CNT_HOLD | DAMAGE_CNT_MASK;

    hit = Get_sc_hit(pEm);
    if (hit)
    {
        pEm->Damage_cnt = DAMAGE_CNT_NONE;
        pEm->Be_flg &= ~EM_BE_DYING;
        pEm->Be_flg |= EM_BE_HIT_PART0;
        EF->Jump_flg = 0;

        if (hit < 0)
        {
            pEm->Pos_y = hit + 10;
            pEm->Routine_1 = EM26_R1_SWIM;
            Set_blood(pEm, 0, EM26_BLOOD_AT_WATER | 2);
            pEm->Be_flg |= KAGE_MASK;
        }
        else
        {
            pEm->Pos_y = pEm->Ground;
            pEm->Routine_1 = EM26_R1_WALK;
            pEm->Be_flg &= ~KAGE_MASK;
        }
        *(USHORT*)&pEm->Routine_2 = RNO_INIT;
    }

    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x400);
}

static VOID Em26_Mv_jump(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register LONG hit;          // Get_sc_hit result: 0 airborne, 1 on ground, negative water level
    register EM26_FREE* pFp;    // alias of EF

    pFp = (EM26_FREE*)EM_FREE_AREA(pEm);

    if (!pEm->Routine_2)
    {
        pEm->Routine_2 = EM26_JUMP_AIR;

        pEm->Spd_x = (Rnd() & 0x3F) + 0x5A;
        pEm->Spd_y = -300;
        pEm->Be_flg |= EM_BE_HIT_PART1;

        pFp->Atck_flg = 0;
        pFp->Jump_flg = 1;
    }

    Add_speedXYZ(pEm, 0, 0);
    pEm->Spd_y += 40;

    if (!Em26_atck_ck(pEm, 0))
    {
        if (StatFlag(STAT_SUB_PLAYER))
        {
            Em26_atck_ck(pEm, 1);
        }
    }

    hit = Get_sc_hit(pEm);
    if (hit)
    {
        pEm->Be_flg &= ~EM_BE_HIT_PART1;
        pFp->Jump_flg = 0;
        if (hit < 0)
        {
            Set_blood(pEm, 0, EM26_BLOOD_AT_WATER | 2);
            pEm->Life = -1;
            pEm->Pos_y = hit + 10;
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_DIE, RNO_INIT, RNO_INIT);
            pEm->Be_flg |= KAGE_MASK;
        }
        else
        {
            pEm->Routine_1 = EM26_R1_WALK;
            *(USHORT*)&pEm->Routine_2 = RNO_INIT;
            pFp->No_catch_cnt = (Rnd() & 0x1F) + 0x1E;
            pEm->Be_flg &= ~KAGE_MASK;
            pEm->Pos_y = pEm->Ground;
        }
    }
}

static VOID Em26_Mv_swim(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PLAYER_WORK* pTg;    // chased player
    register LONG Dir0;           // Goto00_ck turn result; 0 once facing the target
    register LONG dist;           // distance to pTg

    pTg = EF->pTarget_pl;

    if (!pEm->Routine_2)
    {
        pEm->Routine_2 = EM26_SWIM_ON;
        pEm->Timer0 = 450;
        pEm->Timer1 = (Rnd() & 1) ? 0x20 : -0x20;
        pEm->Timer2 = Rnd() & 0x1F;
        pEm->Be_flg |= (EM_BE_HIT_PART0 | EM_BE_HIT_PART1);
    }

    Dir0 = Goto00_ck(pEm, pTg->Pos_x, pTg->Pos_z, 0x100);

    pEm->Cdir_y += (SCHAR)EF->kasakasarot + pEm->Timer1;
    *(SCHAR*)&EF->kasakasarot *= -1;

    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x400);
    if (!(++pEm->Timer2 & 0xF))
    {
        Set_blood(pEm, 0, EM26_BLOOD_AT_WATER | 2);
        pEm->Timer2 += Rnd() & 7;
    }

    dist = (EF->pTarget_pl == &G.Player) ? pEm->L_pl : pEm->L_spl;
    if (dist < 2000 && !Dir0)
    {
        if (!(pTg->Damage_cnt & DAMAGE_CNT_HOLD))
        {
            pEm->Routine_1 = EM26_R1_JUMP;
            *(USHORT*)&pEm->Routine_2 = RNO_INIT;
        }
    }

    pEm->Pos_y = pEm->Water + 10;

    if (Get_sc_hit(pEm) >= 0)
    {
        pEm->Routine_1 = EM26_R1_WALK;

        *(USHORT*)&pEm->Routine_2 = RNO_INIT;
    }
    else
    {
        if (!--pEm->Timer0)
        {
            pEm->Life = -1;
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_DIE, RNO_INIT, RNO_INIT);
        }
    }
}

static VOID Em26_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
}

static VOID Em26_dm00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        pEm->Routine_2 = EM26_DM00_HOLD;
    case EM26_DM00_HOLD:
        break;
    case EM26_DM00_END:
        break;
    }

    return;
}

static VOID Em26_dm01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
}

static VOID Em26_dm02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
}

static VOID Em26_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (Water_ck(pEm->Pos_x, pEm->Pos_z) >= pEm->Ground || EF->Jump_flg)
    {
        Em26_Die00(pEm, Kan, Seq);
    }
    else
    {
        Em26_Die10(pEm, Kan, Seq);
    }
}

static VOID Em26_Die00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register KAGE_WORK* pKage;    // shadow work

    if (!pEm->Routine_2)
    {
        pEm->Routine_2 = EM26_DIE_FREE;
        pKage = pEm->pKage_work;

        if (!EF->Jump_flg)
        {
            *(ULONG*)&pKage->Prim[0].r0 &= 0xFF000000;
            *(ULONG*)&pKage->Prim[0].r0 |= 0xBF10BF;
            *(ULONG*)&pKage->Prim[1].r0 &= 0xFF000000;
            *(ULONG*)&pKage->Prim[1].r0 |= 0xBF10BF;
        }
        else
        {
            pEm->Be_flg |= KAGE_MASK;
        }

        Snd_se_enem(7, pEm);
        Set_blood(pEm, 0, dieblood_type_tbl[pEm->Routine_1 - 1]);
    }
    else
    {
        Kill_enemy_work(pEm);
    }
}

static VOID Em26_Die10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    pEm->Be_flg |= EM_BE_DYING;

    pEm->Pos_y += 30;
    pEm->Cdir_y += 0x20;
    pEm->Cdir_z += 0x40;
    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x400);

    if (pEm->Pos_y >= pEm->Ground || pEm->Pos_y < pEm->Water)
    {
        Kill_enemy_work(pEm);
    }
}

static VOID Em26_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
}

static VOID Em26_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
}

VOID PLDAMAGE_EM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
}

static ULONG Em26_atck_ck(ENEMY_WORK* pEm, ULONG pl)
{
    register ULONG dist;          // distance to the target
    register PLAYER_WORK* pPl;    // target: player or sub player
    register EM26_FREE* pFp;      // alias of EF

    pFp = (EM26_FREE*)EM_FREE_AREA(pEm);

    if (!pl)
    {
        pPl = &G.Player;
        dist = pEm->L_pl;
    }
    else
    {
        pPl = (PLAYER_WORK*)G.pEnemy[1];
        dist = SplDist(pEm);
    }

    if (dist < pPl->Atd[0].At_w + 10 && (ULONG)(pPl->Pos_y - pEm->Pos_y) < 3000 && !pFp->Atck_flg)
    {
        if (!(pPl->Damage_cnt & DAMAGE_CNT_HOLD))
        {
            if (!pl)
            {
                Em26_Pl_to_dmg(pPl, Cdir_ck(pEm, pPl));
                Pl_life_down(1, 1);
                Pad_vib_set0(3, 0);
            }
            else
            {
                Spl_life_down(pEm, 1, 1);
            }

            Set_blood(pEm, 0, 1);
            pFp->Atck_flg = 1;
            pEm->Spd_x = 0x5A;
            pEm->Cdir_y += ANGLE_180;
            return 1;
        }
    }

    return 0;
}

static VOID Set_blood(ENEMY_WORK* pTg, UCHAR parts, UCHAR type)
{
    register PARTS_W* pP_ptr;       // body part the blood spawns from
    SVECTOR Sv;                     // spawn position
    register LONG dir;              // effect direction
    register BLOOD_DIR_TBL* tbl;    // blood_id_tbl row of type

    tbl = &blood_id_tbl[type & EM26_BLOOD_ROW];

    dir = pTg->Cdir_y + tbl->Dir;

    pP_ptr = pTg->pSin_parts_ptr;
    pP_ptr += parts;

    Sv.vx = pP_ptr->Workm.t[0];
    Sv.vy = pP_ptr->Workm.t[1];
    if ((type & EM26_BLOOD_AT_WATER) && pTg->Water < pTg->Ground)
    {
        Sv.vy = pTg->Water + 10;
    }

    Sv.vz = pP_ptr->Workm.t[2];
    EspCallT(tbl->Id, tbl->Type, tbl->Zoom, dir, &GsIDMATRIX, &Sv);
}

static VOID Em26_Pl_to_dmg(PLAYER_WORK* pPl, UCHAR dir)
{
    pPl->Routine_0 = PL_R0_DAMAGE;
    pPl->Routine_1 = dir;
    pPl->Routine_2 = RNO_INIT;
    pPl->Routine_3 = RNO_INIT;
    pPl->Damage_cnt |= DAMAGE_CNT_HOLD;
}

static LONG Get_sc_hit(ENEMY_WORK* pEm)
{
    register LONG wat;    // Water_ck level at the enemy's X/Z

    wat = Water_ck(pEm->Pos_x, pEm->Pos_z);

    if (pEm->Pos_y >= pEm->Ground)
    {
        return 1;
    }

    if (pEm->Pos_y - 10 >= wat)
    {
        return wat;
    }

    return 0;
}
