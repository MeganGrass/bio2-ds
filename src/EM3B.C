/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\EM3B.C
 */

// enemy 3B; linked into two overlays from the same source (EM3B01 and EM3B00),
// only the enemy-number-specific entry name differs (Em13b/Em23b), selected
// by OVL_3C

#define EM_SUB_TU_RND_ALT_DECL    // enables the matching-build declarations in EM_SUB.H
#include "EM3B.H"
#include <LIBGS.H>
#include "MATRIX.H"
#include "EM_SUB.H"
#include "EM_SUB2.H"
#include "ESP.H"
#include "JOINT.H"
#include "MAIN.H"
#include "OBA.H"
#include "PLAYER.H"
#include "ROOT_CK.H"
#include "SCA.H"
#include "SND.H"
#include "SUB.H"
#include "EM\EM_ID.H"
#include "EM\EM_BE.H"
#include "FLAG\FLAG_ROOM_EM.H"
#include "FLAG\FLAG_STOP.H"
#include "ITEM\ITEM.H"
#include "PL\PL_BE.H"
#include "SCE\SCE_OM.H"
#include "FLAG\FLAG_ROOM.H"

#define EF    ((EM3B_FREE*)EmFree(pEm))        // pEm's Free[] area as EM3B_FREE

// life tables of enemies 23, 2A and 2B and their flg40 variants; not read in this object
static USHORT Em23_life = 0x12C;         // Em23
static USHORT Em23_life_easy = 0x12C;    // Em23, easy
static USHORT Em2a_life[10] =    // Em2a
{
    0xFA,     // 0 //
    0x1C2,    // 1 //
    0x12C,    // 2 //
    0x12C,    // 3 //
    0xDC,     // 4 //
    0x12C,    // 5 //
    0x190,    // 6 //
    0x12C,    // 7 //
    0x190,    // 8 //
    0x15E     // 9 //
};
static USHORT Em2a_life_easy[10] =    // Em2a, easy
{
    0xB4,     // 0 //
    0x154,    // 1 //
    0xDC,     // 2 //
    0xF0,     // 3 //
    0xAF,     // 4 //
    0xF0,     // 5 //
    0x136,    // 6 //
    0xF0,     // 7 //
    0x136,    // 8 //
    0x12C     // 9 //
};
static USHORT Em2b_life = 0xFA;               // Em2b
static USHORT Em2b_life_easy = 0xC8;          // Em2b, easy
static USHORT Em23_life_flg40 = 0xF0;         // Em23, flg40
static USHORT Em23_life_easy_flg40 = 0xF0;    // Em23, easy, flg40
static USHORT Em2a_life_flg40[10] =    // Em2a, flg40
{
    0xFA,     // 0 //
    0x1C2,    // 1 //
    0x12C,    // 2 //
    0x12C,    // 3 //
    0xDC,     // 4 //
    0x12C,    // 5 //
    0x190,    // 6 //
    0x12C,    // 7 //
    0x190,    // 8 //
    0x15E     // 9 //
};
static USHORT Em2a_life_easy_flg40[10] =    // Em2a, easy, flg40
{
    0xB4,     // 0 //
    0x154,    // 1 //
    0xDC,     // 2 //
    0xF0,     // 3 //
    0xAF,     // 4 //
    0xF0,     // 5 //
    0x136,    // 6 //
    0xF0,     // 7 //
    0x136,    // 8 //
    0x12C     // 9 //
};
static USHORT Em2b_life_flg40 = 0xFA;         // Em2b, flg40
static USHORT Em2b_life_easy_flg40 = 0xC8;    // Em2b, easy, flg40

static CODE_PTR Em3b_routine_0[8] =    // indexed by Routine_0
{
    &Em3b_Init,        // EM_R0_INIT //
    &Em3b_Move,        // EM_R0_MOVE //
    &Em3b_Damage,      // EM_R0_DAMAGE //
    &Em3b_Die,         // EM_R0_DIE //
    &Em3b_Scenario,    // EM_R0_SCENARIO //
    0,                 // 5 //
    0,                 // 6 //
    &Em3b_Dead         // EM_R0_DEAD //
};

static UCHAR init_routine_tbl[12] =    // starting Routine_1, indexed by Type & 0xF
{
    EM3B_R1_MOVE,       // 0 //
    EM3B_R1_FALL,       // 1 //
    EM3B_R1_PARENT,     // 2 //
    EM3B_R1_WALL,       // 3 //
    EM3B_R1_WALL,       // 4 //
    EM3B_R1_WALL,       // 5 //
    EM3B_R1_WALL,       // 6 //
    EM3B_R1_PARENT2,    // 7 //
    EM3B_R1_LOOP,       // 8 //
    EM3B_R1_MOVE,       // 9 //
    EM3B_R1_MOVE,       // 10 //
    EM3B_R1_MOVE        // 11 //
};

static UCHAR set_max_tbl[4] =    // a parent's Set_max, indexed by the number of other active enemy 0x3A works
{
    24,    // 0 //
    20,    // 1 //
    13,    // 2 //
    0      // 3 //
};

static CODE_PTR em3b_move_tbl[6] =    // indexed by Routine_1
{
    &Em3b_Move_move,    // EM3B_R1_MOVE //
    &Em3b_Move_fall,    // EM3B_R1_FALL //
    &Em3b_Move_oya,     // EM3B_R1_PARENT //
    &Em3b_Move_wall,    // EM3B_R1_WALL //
    &Em3b_Move_oya2,    // EM3B_R1_PARENT2 //
    &Em3b_Move_loop     // EM3B_R1_LOOP //
};

static CODE_PTR move_oya_tbl[3] =    // indexed by Routine_2
{
    &Em3b_mv_oya00,    // EM3B_OYA_WAIT //
    &Em3b_mv_oya10,    // EM3B_OYA_SPAWN //
    &Em3b_mv_oya20     // EM3B_OYA_RESET //
};

static UCHAR set_int_tbl[8] =    // random delay in frames after each child spawn (0 = none)
{
    0,    // 0 //
    2,    // 1 //
    0,    // 2 //
    0,    // 3 //
    0,    // 4 //
    1,    // 5 //
    2,    // 6 //
    0     // 7 //
};

static CODE_PTR move_oya2_tbl[3] =    // indexed by Routine_2
{
    &Em3b_mv_oya200,    // EM3B_OYA_WAIT //
    &Em3b_mv_oya10,     // EM3B_OYA_SPAWN //
    &Em3b_mv_oya220     // EM3B_OYA_RESET //
};

static UCHAR dieblood_type_tbl[20] =    // blood_id_tbl entry used by Em3b_Die, indexed by Routine_1 - 1
{
    0,    // 0 //
    0,    // 1 //
    0,    // 2 //
    0,    // 3 //
    0,    // 4 //
    0,    // 5 //
    0,    // 6 //
    0,    // 7 //
    0,    // 8 //
    3,    // 9 //
    4,    // 10 //
    0,    // 11 //
    0,    // 12 //
    0,    // 13 //
    0,    // 14 //
    3,    // 15 //
    0,    // 16 //
    0,    // 17 //
    0,    // 18 //
    0     // 19 //
};

static UCHAR die_time_tbl[20] =    // frames Em3b_Dead waits before shrinking, indexed by Routine_1 - 1
{
    1,     // 0 //
    1,     // 1 //
    1,     // 2 //
    1,     // 3 //
    1,     // 4 //
    1,     // 5 //
    1,     // 6 //
    1,     // 7 //
    5,     // 8 //
    15,    // 9 //
    5,     // 10 //
    45,    // 11 //
    1,     // 12 //
    15,    // 13 //
    1,     // 14 //
    15,    // 15 //
    1,     // 16 //
    1,     // 17 //
    1,     // 18 //
    5      // 19 //
};

static BLOOD_PAL_TBL blood_id_tbl[5] =    // { Id, Type, Pal, Zoom } for Set_blood
{
    { 0, ESP_TYPE(1, 0), ESP_TYPE(0, 1), 0x1800 }, // 0 //
    { 0, ESP_TYPE(1, 0), ESP_TYPE(0, 0), ONE    }, // 1 //
    { 0, ESP_TYPE(1, 0), ESP_TYPE(0, 1), 0x2000 }, // 2 //
    { 5, ESP_TYPE(4, 0), ESP_TYPE(0, 0), ONE    }, // 3 //
    { 4, ESP_TYPE(7, 1), ESP_TYPE(0, 0), 0xC00  }  // 4 //
};

VOID EM_MAIN(ENEMY_WORK* pEm)
{
    if (!StopFlag(STOP_EM))
    {
        if (pEm->Damage_cnt & DAMAGE_CNT_MASK)
        {
            pEm->Damage_cnt--;
        }

        Em3b_routine_0[pEm->Routine_0](pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr);

        Oba_ck_em(pEm);
        Sca_ck_em(pEm, SCA_EM);
    }
}

static VOID Em3b_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register EM3B_FREE* pFp;
    register ULONG i;

    *(LONG*)&pEm->Routine_0 = (init_routine_tbl[pEm->Type & EM_TYPE_RTN_MASK] << 8) + EM_R0_MOVE;    // Routine_1 from the table

    pFp = (EM3B_FREE*)EmFree(pEm);

    pEm->Damage_flg = 0;
    pEm->Sce_flg = SCE_FLG_CLEAR;
    pEm->Down_cnt = 0;
    for (i = 0; i < 12; i++)
    { // clears 12 words from Free[1]: the last lands in Stride_pad
        EmFree(pEm)[i] = 0;
    }

    pEm->Life = 1;
    pEm->D_life_u = 13;
    pEm->D_life_c = 13;
    pEm->D_life_d = 13;

    pEm->Be_flg |= (EM_BE_DYING | EM_BE_EFF_CLUT_LO | EM_BE_HIT_PART0);

    Kage_work_set(&pEm->pKage_work, 0, 0xC801F4, 0, &pEm->Pos_x);

    pEm->pEnemy_ptr = (ENEMY_WORK*)&G.Player;
    pEm->Neck_flg = 1;
    pEm->Neck_no = 0;

    pEm->nOba = 1;
    pEm->Atd[0].Ofs_x = 0;
    pEm->Atd[0].Ofs_y = -200;
    pEm->Atd[0].Ofs_z = 0;
    pEm->Atd[0].At_w = 100;
    pEm->Atd[0].At_d = 100;
    pEm->Atd[0].At_h = 200;
    pEm->Atd[0].W = 200;
    pEm->Atd[0].D = 200;
    pEm->Eff_at_r = 200;
    pEm->nFloor = 0;

    pFp->Set_cnt = 0;
    pFp->Ck_cnt = 15;
    pFp->No_atck = 0;

    SetMove(pEm, 0, Rnd() & 0xF, 0);
    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x80);

    pEm->Be_flg |= EM_BE_EFF_CLUT_LO;
    switch (pEm->Type)
    {
    case (EM_TYPE_SCE_FLG | EM_TYPE_LOW_PRIO_FLG | TYPE_3B_CHILD):    // child spawned by Em3b_mv_oya10; Spd_x/z arrive holding Keep_x/z
        pEm->Be_flg |= KAGE_MASK;
        pEm->Old_x = pEm->Spd_x;
        pEm->Old_z = pEm->Spd_z;
        pEm->Cdir_x = pEm->Cdir_z = 0;

        pEm->Cdir_y = Rnd() << 4;
        break;

    case (EM_TYPE_SCE_FLG | EM_TYPE_LOW_PRIO_FLG | TYPE_3B_PARENT):    // parent; set_max_tbl is indexed without a bound

        pEm->Be_flg |= (KAGE_MASK | DISP_OFF);
        pFp->Set_max = set_max_tbl[Ck_em_id(pEm, 0, EMD_3A, 0)];
        break;

    case (EM_TYPE_LOW_PRIO_FLG | TYPE_3B_WALL_Z_POS):

        Em3b_Init_wall(pEm, Rnd() << 4, 0, ANGLE_90);
        break;

    case (EM_TYPE_LOW_PRIO_FLG | TYPE_3B_WALL_X_POS):

        Em3b_Init_wall(pEm, ANGLE_90, (Rnd() << 4) + ANGLE_90, 0);
        break;

    case (EM_TYPE_LOW_PRIO_FLG | TYPE_3B_WALL_Z_NEG):

        Em3b_Init_wall(pEm, Rnd() << 4, 0, -ANGLE_90);
        break;

    case (EM_TYPE_LOW_PRIO_FLG | TYPE_3B_WALL_X_NEG):

        Em3b_Init_wall(pEm, -ANGLE_90, (Rnd() << 4) + ANGLE_90, 0);
        break;

    case (EM_TYPE_LOW_PRIO_FLG | TYPE_3B_LOOP):

        EF->Flgset = 1;

    default:

        pEm->Cdir_y = Rnd() << 4;
    }
    pEm->Spd_x = 0;
    pEm->Spd_y = 0;
    pEm->Spd_z = 0;
}

static VOID Em3b_Init_wall(ENEMY_WORK* pEm, SHORT rx, SHORT ry, SHORT rz)
{
    pEm->Cdir_x = rx;
    pEm->Cdir_y = ry;
    pEm->Cdir_z = rz;
    pEm->Be_flg |= (EM_BE_FALLING | SC_AT | KAGE_MASK | EM_BE_HIT_PART1);
    pEm->Atd[0].Ofs_y = 0;
    pEm->Eff_at_r = 400;
    EF->Flgset = 1;

    if (G.Player.Pos_y - 3600 < pEm->Pos_y)
    { // not more than 3600 above the player; Em3b_Init has already set this bit
        pEm->Be_flg |= EM_BE_HIT_PART0;
    }
}

static VOID Em3b_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register EM3B_FREE* pFp;

    pFp = (EM3B_FREE*)EmFree(pEm);

    if (pFp->No_atck)
    {
        if (!--pFp->No_atck)
        {
            G.Room_enemy_flg &= ~ROOM_EF_04;
        }
    }

    if (pFp->No_set)
    {
        pFp->No_set--;
    }

    em3b_move_tbl[pEm->Routine_1](pEm, Kan, Seq);
}

static VOID Em3b_Move_move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (Flg_ck(G.SaveData.Room_flg, ROOM_FLG_31))
    {
        return;
    }

    if (!pEm->Routine_2)
    {
        Em3b_mv_move00(pEm, Kan, Seq);
    }
    else
    {
        Em3b_mv_move10(pEm, Kan, Seq);
    }
}

static VOID Em3b_mv_move00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register SHORT dir;         // heading change from Goto00_ck, 0 = no turn
    register EM3B_FREE* pFp;
    VECTOR goal;                // player position; vy is set only for Root_ck

    goal.vx = G.Player.Pos_x;
    goal.vz = G.Player.Pos_z;
    pFp = (EM3B_FREE*)EmFree(pEm);
    switch (pEm->Routine_3)
    {
    case RNO_INIT:
        pEm->Routine_3 = EM3B_CHASE_RUN;

        pEm->Spd_x = 2;
        pEm->Timer2 = (Rnd() + 1) & 7;

    case EM3B_CHASE_RUN:

        if (!*(SCHAR*)&pEm->Timer2)
        {
            dir = Goto00_ck(pEm, goal.vx, goal.vz, 2);
            pEm->Timer2 = 4;
        }
        else
        {
            dir = 0;
        }
        break;

    case EM3B_CHASE_ROUTE:    // nothing in this file sets Routine_3 to EM3B_CHASE_ROUTE

        goal.vy = 0;
        Root_ck(pEm, &goal, 0, 0);
        dir = Goto00_ck(pEm, pEm->Dest_x, pEm->Dest_z, 2);
        if (!--pEm->Timer0)
        {
            pEm->Routine_3 = EM3B_CHASE_RUN;
        }
    }

    pEm->Timer2--;
    pEm->Cdir_y += !pFp->No_atck ? dir : -dir;
    Add_speedXZ(pEm, 0);

    if (!EF->No_atck && !(G.Room_enemy_flg & ROOM_EF_04))
    {
        if (!Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x100))
        {
            if (pEm->L_pl < 1800 && ((0x27E4 >> (Rnd() & 0xF)) & 1))
            {
                G.Room_enemy_flg |= ROOM_EF_04;
                pFp->No_atck = 90;
                *(SHORT*)&pEm->Routine_2 = SetActorSubState(EM3B_MOVE_ATTACK, RNO_INIT);
            }
        }
    }

    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x80);
}

static VOID Em3b_mv_move10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    SVECTOR Ofs;             // zero offset
    SVECTOR Rot;             // zero rotation
    register PARTS_W* pP;    // part 2, anchors the effect

    switch (pEm->Routine_3)
    {
    case RNO_INIT:
        pEm->Routine_3 = EM3B_ATCK_WAIT;
        SetMove(pEm, 1, 0, 63);
        pEm->Timer0 = 30;

    case EM3B_ATCK_WAIT:
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x40);
        if (!--pEm->Timer0)
        {
            pEm->Routine_3 = EM3B_ATCK_SPAWN;
        }

        break;

    case EM3B_ATCK_SPAWN:
        pEm->Routine_3 = EM3B_ATCK_END;
        pP = pEm->pSin_parts_ptr + 2;
        Ofs.vx = 0;
        Ofs.vy = 0;
        Ofs.vz = 0;
        Rot.vx = 0;
        Rot.vy = 0;
        Rot.vz = 0;
        EspCall3D(0x2B, 0, 0, ONE, pEm->Cdir_y, &pP->Workm, &Ofs, &Rot);
        SetMove(pEm, 0, 0, 63);
        Snd_se_enem(0, pEm);

    case EM3B_ATCK_END:
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x40);
        if (!pEm->Hokan_flg)
        {
            *(SHORT*)&pEm->Routine_2 = RNO_INIT;
        }
    }
}

static VOID Em3b_Move_fall(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (Flg_ck(G.SaveData.Room_flg, ROOM_FLG_31))
    {
        return;
    }

    if (!pEm->Routine_2)
    {
        pEm->Routine_2 = EM3B_FALL_DROP;
        pEm->Spd_x = pEm->Spd_z = 0;
        pEm->Spd_y = 40;

        pEm->Cdir_z = ANGLE_45;
        pEm->Damage_cnt |= DAMAGE_CNT_HOLD;
        pEm->Type &= ~EM_TYPE_SCE_FLG;
    }

    if (pEm->Spd_y < 600)
    {
        pEm->Spd_y += 40;
    }

    Add_speedXYZ(pEm, 0, -pEm->Cdir_z);    // cancels the roll

    if (pEm->Pos_y >= pEm->Ground)
    {
        pEm->Pos_y = pEm->Ground;
        pEm->Cdir_z = 0;
        pEm->Routine_1 = EM3B_R1_MOVE;
        *(SHORT*)&pEm->Routine_2 = RNO_INIT;
        pEm->Damage_cnt &= ~DAMAGE_CNT_HOLD;
        Snd_se_enem(1, pEm);
    }
    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x80);
}

static VOID Em3b_Move_oya(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    move_oya_tbl[pEm->Routine_2](pEm, Kan, Seq);

    Ck_total(pEm);
}

static VOID Em3b_mv_oya00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PLAYER_WORK* pTg;    // player, whose position seeds the spawn
    register EM3B_FREE* pFp;

    pTg = &G.Player;

    pFp = (EM3B_FREE*)EmFree(pEm);

    if (!pEm->Routine_3)
    {
        pEm->Routine_3 = EM3B_OYA_COUNT;
        pEm->Timer0 = 300 - (Rnd() & 0x1F);
    }

    if (pEm->Sce_free0)
    {
        if (*(USHORT*)&G.Player.Routine_0 == SetActorSubState(PL_R0_MOVE, PL_R1_MV_WALK) || *(USHORT*)&G.Player.Routine_0 == SetActorSubState(PL_R0_MOVE, PL_R1_MV_BACK))
        {
            pEm->Timer0 -= 10;
        }
        else if (*(USHORT*)&G.Player.Routine_0 == SetActorSubState(PL_R0_MOVE, PL_R1_MV_RUN))
        {
            pEm->Timer0 -= 15;
        }

        if (--pEm->Timer0 <= 0 || pTg->Life < 0)
        {
            if ((0x5335 >> (Rnd() & 0xF)) & 1)
            {
                pFp->Em_keep = ((0x990 >> (Rnd() & 0xF)) & 1) ? 5 : 2;
                pFp->Keep_x = pTg->Pos_x;
                pFp->Keep_z = pTg->Pos_z;
                *(SHORT*)&pEm->Routine_2 = SetActorSubState(EM3B_OYA_SPAWN, RNO_INIT);
            }
            pEm->Timer0 = 0;
        }
    }
}

static VOID Em3b_mv_oya10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register ENEMY_WORK* pWk;    // new child
    register EM3B_FREE* pFp;
    register LONG x;             // spawn x, Keep_x with jitter
    LONG z;                      // spawn z, Keep_z with jitter

    pFp = (EM3B_FREE*)EmFree(pEm);

    if (!pEm->Routine_3)
    {
        while (pFp->Em_keep-- > 0)
        { // the failing test also wraps Em_keep to 255
            x = pFp->Keep_x + (((Rnd() & 0xF) - 7) << 4);
            z = pFp->Keep_z + (((Rnd() & 0xF) - 7) << 4);
            if ((pWk = Set_child(pEm, (EM_TYPE_SCE_FLG | EM_TYPE_LOW_PRIO_FLG | TYPE_3B_CHILD), x, z)))
            {
                pWk->Spd_x = pFp->Keep_x;
                pWk->Spd_z = pFp->Keep_z;
            }
            else
            {
                pEm->Routine_2++;
                pEm->Routine_3 = RNO_INIT;
                return;
            }

            pEm->Timer0 = set_int_tbl[Rnd() & 7];
            if (pEm->Timer0)
            {
                pEm->Routine_3 = EM3B_OYA_DELAY;
                return;
            }
        }
        pEm->Routine_2++;
        pEm->Routine_3 = RNO_INIT;
    }
    else
    {
        if (!--pEm->Timer0)
        {
            pEm->Routine_3 = RNO_INIT;
        }
    }
}

static VOID Em3b_mv_oya20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    *(SHORT*)&pEm->Routine_2 = RNO_INIT;
}

static VOID Ck_total(ENEMY_WORK* pEm)
{
    if (!EF->Ck_cnt)
    {
        EF->Set_cnt = Ck_em_id(pEm, 0, EMD_3B, 0);

        EF->Ck_cnt = 15;
    }
    else
    {
        EF->Ck_cnt--;
    }
}

static VOID Em3b_Move_wall(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x80);
}

static VOID Em3b_Move_loop(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register EM3B_FREE* pFp;

    pFp = (EM3B_FREE*)EmFree(pEm);

    if (!pEm->Routine_2)
    {
        pEm->Routine_2 = EM3B_LOOP_RUN;
        pEm->Spd_x = 2;
        pEm->Spd_y = pEm->Spd_z = 0;
        pFp->Keep_x = (Rnd() & 1) ? 2 : -2;
        pEm->Timer0 = 0x1000;
    }

    pEm->Cdir_y += pFp->Keep_x;
    Add_speedXZ(pEm, 0);
    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x80);

    pEm->Timer0 -= 2;
    if (pEm->Timer0 < 0)
    {
        pFp->Keep_x *= -1;
        pEm->Timer0 = 0x1000;
    }

    if (G.Player.Type == ITEM_17)
    {
        pEm->Atd[0].Ofs_y = pEm->Pos_y;
        pEm->Atd[0].At_h = -pEm->Pos_y;
    }
    else
    {
        pEm->Atd[0].Ofs_y = -200;
        pEm->Atd[0].At_h = 200;
    }
}

static VOID Em3b_Move_oya2(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    move_oya2_tbl[pEm->Routine_2](pEm, Kan, Seq);

    Ck_total(pEm);
}

static VOID Em3b_mv_oya200(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register EM3B_FREE* pFp;

    pFp = (EM3B_FREE*)EmFree(pEm);

    if (pEm->Sce_free0)
    {
        pEm->Sce_free0 = 0;
        pFp->Em_keep = 5;
        pFp->Keep_x = pEm->Pos_x;
        pFp->Keep_z = pEm->Pos_z;
        *(SHORT*)&pEm->Routine_2 = SetActorSubState(EM3B_OYA_SPAWN, RNO_INIT);
    }
}

static VOID Em3b_mv_oya220(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    *(SHORT*)&pEm->Routine_2 = RNO_INIT;
}

static VOID Em3b_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
}

static VOID Em3b_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register KAGE_WORK* pKage;
    register PARTS_W* pP_ptr;
    register ULONG i;

    pKage = (KAGE_WORK*)pEm->pKage_work;

    if (!pEm->Routine_2)
    {
        pEm->Routine_2 = EM3B_DIE_FLATTEN;
        SetMove(pEm, 0, 0, 0);
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x80);
        Set_blood(pEm, 0, dieblood_type_tbl[pEm->Routine_1 - 1]);

        *(LONG*)&pKage->Prim[0].r0 &= 0xFF000000;
        *(LONG*)&pKage->Prim[0].r0 |= 0xAF4FAF;
        *(LONG*)&pKage->Prim[1].r0 &= 0xFF000000;
        *(LONG*)&pKage->Prim[1].r0 |= 0xAF4FAF;

        if (EF->Flgset)
        {
            Em_dead_flg_on(pEm);
        }

        pEm->Timer0 = 0x1000;

        for (i = 0; i < 3; i++)
        {
            pP_ptr = pEm->pSin_parts_ptr + i;
            pP_ptr->Be_flg |= PARTS_BE_COLOR_PLUS | PARTS_BE_SCALE_SIZE;
            pP_ptr->Size_x = ONE;
            pP_ptr->Size_y = ONE;
            pP_ptr->Size_z = ONE;
            PartsColor(pP_ptr)->Color1 = RGB(0, 64, 0);
            PartsColor(pP_ptr)->Color2 = RGB(16, 16, 16);
        }
    }
    else
    {
        for (i = 0; i < 3; i++)
        {
            pP_ptr = pEm->pSin_parts_ptr + i;
            pP_ptr->Size_y = pEm->Timer0;
        }
        pEm->Timer0 -= 0x200;
        pKage->Half_z += 0x20;
        pKage->Half_x += 0x10;
        if (pEm->Timer0 < 0x100)
        {
            *(LONG*)&pEm->Routine_0 = (pEm->Routine_1 << 8) + EM_R0_DEAD;
            pEm->Timer0 = 0x1000;    // redundant: Em3b_Dead sets Timer0 first
        }
    }
}

static VOID Em3b_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
}

static VOID Em3b_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register KAGE_WORK* pKage;
    register PARTS_W* pP_ptr;
    register ULONG i;

    pKage = (KAGE_WORK*)pEm->pKage_work;

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        pEm->Routine_2 = EM3B_DEAD_WAIT;
        pEm->Timer0 = die_time_tbl[pEm->Routine_1 - 1];

    case EM3B_DEAD_WAIT:
        if (StopFlag(STOP_PL))
        {
            break;
        }
        if (!--pEm->Timer0)
        {
            pEm->Routine_2 = EM3B_DEAD_SHRINK;
            pEm->Timer0 = 0x1000;
        }
        break;

    case EM3B_DEAD_SHRINK:
        if (StopFlag(STOP_PL))
        {
            break;
        }
        for (i = 0; i < 3; i++)
        {
            pP_ptr = pEm->pSin_parts_ptr + i;
            pP_ptr->Size_x = pP_ptr->Size_z = pEm->Timer0;
        }
        pEm->Timer0 -= 0x80;
        if (pEm->Timer0 < 0)
        {
            pEm->Timer0 = 0;
        }

        if (pKage->Half_z)
        {
            pKage->Half_z -= 4;
            if (pKage->Half_z <= 0)
            {
                pKage->Half_z = 0;
            }
        }

        if (pKage->Half_x)
        {
            pKage->Half_x -= 12;
            if (pKage->Half_x <= 0)
            {
                if (EF->No_atck)
                {
                    G.Room_enemy_flg &= ~ROOM_EF_04;
                }

                pKage->Be_flg = 0;
                Kill_enemy_work(pEm);
            }
        }
    }
}

static VOID Set_blood(ENEMY_WORK* pEm, UCHAR parts, UCHAR type)
{
    register PARTS_W* pP_ptr;
    SVECTOR Sv;                     // position of the part
    register LONG Id;               // table Id & BLOOD_ID_MASK
    register BLOOD_PAL_TBL* tbl;
    LONG Dir;                       // bearing to the player

    tbl = &blood_id_tbl[type];

    Dir = Direction_ck(pEm->Pos_x, pEm->Pos_z, G.Player.Pos_x, G.Player.Pos_z);

    pP_ptr = pEm->pSin_parts_ptr + parts;

    Id = tbl->Id & BLOOD_ID_MASK;

    Sv.vx = pP_ptr->Workm.t[0];
    Sv.vy = pP_ptr->Workm.t[1];
    Sv.vz = pP_ptr->Workm.t[2];
    EspCallT(Id, tbl->Type + tbl->Pal, tbl->Zoom, Dir, &GsIDMATRIX, &Sv);
}

static VOID Em3b_Pl_to_dmg(ULONG pl, UCHAR dir)
{
    register PLAYER_WORK* pPl;

    pPl = pl ? (PLAYER_WORK*)G.pEnemy[1] : &G.Player;

    pPl->Routine_0 = PL_R0_DAMAGE;
    pPl->Routine_1 = dir;
    pPl->Routine_2 = RNO_INIT;
    pPl->Routine_3 = RNO_INIT;

    pPl->Damage_cnt |= DAMAGE_CNT_HOLD;
}

static ENEMY_WORK* Set_child(ENEMY_WORK* pEm, ULONG Type, LONG Px, LONG Pz)
{
    register ENEMY_WORK* pWk;

    if (EF->Set_cnt < EF->Set_max)
    {
        if (!(pWk = Set_enemy_work(0x3B)))
        {
            return 0;
        }
        if (pEm->Be_flg & EM_BE_SND_RELATED)
        {
            pWk->Be_flg |= EM_BE_SND_RELATED;
        }

        pWk->Type = Type;
        pWk->Pos_x = Px;
        pWk->Pos_y = pEm->Pos_y;
        pWk->Pos_z = Pz;
        EF->Set_cnt++;
        return pWk;
    }

    return 0;
}
