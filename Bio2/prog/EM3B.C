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
// declarations the matching build needs from the headers below (see the *_TU_* blocks in them)
#define EM_SUB_TU_RND_ALT_DECL
#include "EM3B.H"
#include <LIBGS.H>
#include "EM_SUB.H"
#include "EM_SUB2.H"
#include "ESP.H"
#include "JOINT.H"
#include "MAIN.H"
#include "OBA.H"
#include "ROOT_CK.H"
#include "SND.H"
#include "SUB.H"
#include "DEF\FLAG.H"
#include "DEF\ITEM.H"
#include "DEF\SCENARIO.H"

#define EF    ((EM3B_FREE*)ENEMY_FREE(pEm))    // this enemy's work variables, kept in its generic Free[] area

// life tables named for enemies 23, 2A and 2B (and a second _flg40 set); no
// code in this file reads them
static USHORT Em23_life = 0x12C;
static USHORT Em23_life_easy = 0x12C;
static USHORT Em2a_life[10] =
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
static USHORT Em2a_life_easy[10] =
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
static USHORT Em2b_life = 0xFA;
static USHORT Em2b_life_easy = 0xC8;
static USHORT Em23_life_flg40 = 0xF0;
static USHORT Em23_life_easy_flg40 = 0xF0;
static USHORT Em2a_life_flg40[10] =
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
static USHORT Em2a_life_easy_flg40[10] =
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
static USHORT Em2b_life_flg40 = 0xFA;
static USHORT Em2b_life_easy_flg40 = 0xC8;

static CODE_PTR Em3b_routine_0[8] =    // indexed by Routine_0
{
    &Em3b_Init,        // 0 //
    &Em3b_Move,        // 1 //
    &Em3b_Damage,      // 2 //
    &Em3b_Die,         // 3 //
    &Em3b_Scenario,    // 4 //
    0,                 // 5 //
    0,                 // 6 //
    &Em3b_Dead         // 7 //
};

static UCHAR init_routine_tbl[12] =    // starting Routine_1, indexed by Type & 0xF
{
    0,    // 0 //
    1,    // 1 //
    2,    // 2 //
    3,    // 3 //
    3,    // 4 //
    3,    // 5 //
    3,    // 6 //
    4,    // 7 //
    5,    // 8 //
    0,    // 9 //
    0,    // 10 //
    0     // 11 //
};
// a parent's Set_max, indexed by the number of other active enemy 0x3A works
static UCHAR set_max_tbl[4] =
{
    24,    // 0 //
    20,    // 1 //
    13,    // 2 //
    0      // 3 //
};

static CODE_PTR em3b_move_tbl[6] =    // indexed by Routine_1
{
    &Em3b_Move_move,    // 0 //
    &Em3b_Move_fall,    // 1 //
    &Em3b_Move_oya,     // 2 //
    &Em3b_Move_wall,    // 3 //
    &Em3b_Move_oya2,    // 4 //
    &Em3b_Move_loop     // 5 //
};

static CODE_PTR move_oya_tbl[3] =    // indexed by Routine_2
{
    &Em3b_mv_oya00,    // 0 //
    &Em3b_mv_oya10,    // 1 //
    &Em3b_mv_oya20     // 2 //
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
    &Em3b_mv_oya200,    // 0 //
    &Em3b_mv_oya10,     // 1 //
    &Em3b_mv_oya220     // 2 //
};

// both indexed by Routine_1 - 1, Routine_1 being the value Em3b_Die starts
// with: the blood_id_tbl entry, and the frames Em3b_Dead waits before shrinking
static UCHAR dieblood_type_tbl[20] =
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
static UCHAR die_time_tbl[20] =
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
    { 0, ESP_TYPE(1, 0), ESP_TYPE(0, 0), 0x1000 }, // 1 //
    { 0, ESP_TYPE(1, 0), ESP_TYPE(0, 1), 0x2000 }, // 2 //
    { 5, ESP_TYPE(4, 0), ESP_TYPE(0, 0), 0x1000 }, // 3 //
    { 4, ESP_TYPE(7, 1), ESP_TYPE(0, 0), 0xC00  }  // 4 //
};

VOID EM_MAIN(ENEMY_WORK* pEm)
{
    if (!(G.Stop_flg & STOP_ENEMY_MOVE))
    {
        if (pEm->Damage_cnt & 0x7F)
        {
            pEm->Damage_cnt--;
        }

        Em3b_routine_0[pEm->Routine_0](pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr);

        Oba_ck_em(pEm);
        Sca_ck_em(pEm, 0x400);
    }
}

static VOID Em3b_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register EM3B_FREE* pFp;    // local alias for this enemy's EM3B_FREE block
    register ULONG i;

    *(LONG*)&pEm->Routine_0 = (init_routine_tbl[pEm->Type & 0xF] << 8) + 1;    // Routine_0 1

    pFp = (EM3B_FREE*)ENEMY_FREE(pEm);

    pEm->Damage_flg = 0;
    pEm->Sce_flg = 0;
    pEm->Down_cnt = 0;
    for (i = 0; i < 12; i++)
    { // 12 words from 4 bytes into Free[]: the last one lands in Stride_pad, past Free[]
        ENEMY_FREE(pEm)[i] = 0;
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

    SET_MOVE(pEm, 0, Rnd() & 0xF, 0);
    Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x80));

    pEm->Be_flg |= EM_BE_EFF_CLUT_LO;
    switch (pEm->Type)
    {
    case (EM_TYPE_SCE_FLG | 0x2001):    // child spawned by Em3b_mv_oya10; Spd_x/z arrive holding Keep_x/z
        pEm->Be_flg |= KAGE_MASK;
        pEm->Old_x = pEm->Spd_x;
        pEm->Old_z = pEm->Spd_z;
        pEm->Cdir_x = pEm->Cdir_z = 0;

        pEm->Cdir_y = Rnd() << 4;
        break;

    case (EM_TYPE_SCE_FLG | 0x2002):    // parent; the count is not limited to the table's 4 entries

        pEm->Be_flg |= (KAGE_MASK | DISP_OFF);
        pFp->Set_max = set_max_tbl[Ck_em_id(pEm, 0, 0x3A, 0)];
        break;

    case 0x2003:

        Em3b_Init_wall(pEm, Rnd() << 4, 0, 0x400);
        break;

    case 0x2004:

        Em3b_Init_wall(pEm, 0x400, (Rnd() << 4) + 0x400, 0);
        break;

    case 0x2005:

        Em3b_Init_wall(pEm, Rnd() << 4, 0, -0x400);
        break;

    case 0x2006:

        Em3b_Init_wall(pEm, -0x400, (Rnd() << 4) + 0x400, 0);
        break;

    case 0x2008:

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
    { // less than 3600 above the player; Em3b_Init has already set this bit
        pEm->Be_flg |= EM_BE_HIT_PART0;
    }
}

static VOID Em3b_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register EM3B_FREE* pFp;    // local alias for this enemy's EM3B_FREE block

    pFp = (EM3B_FREE*)ENEMY_FREE(pEm);

    if (pFp->No_atck)
    {
        if (!--pFp->No_atck)
        {
            G.Room_enemy_flg &= ~0x10;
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
    if (Flg_ck(G.SaveData.Room_flg, 0x1F))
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
    register SHORT dir;    // heading change toward the goal (Goto00_ck result, 0 = no turn)
    register EM3B_FREE* pFp;    // local alias for this enemy's EM3B_FREE block
    VECTOR goal;    // player XZ position steered toward (vy only set for Root_ck)

    goal.vx = G.Player.Pos_x;
    goal.vz = G.Player.Pos_z;
    pFp = (EM3B_FREE*)ENEMY_FREE(pEm);
    switch (pEm->Routine_3)
    {
    case 0:
        pEm->Routine_3 = 1;

        pEm->Spd_x = 2;
        pEm->Timer2 = (Rnd() + 1) & 7;

    case 1:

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

    case 2:    // no code in this file sets Routine_3 to 2 for this state

        goal.vy = 0;
        Root_ck(pEm, &goal, 0, 0);
        dir = Goto00_ck(pEm, pEm->Dest_x, pEm->Dest_z, 2);
        if (!--pEm->Timer0)
        {
            pEm->Routine_3 = 1;
        }
    }

    pEm->Timer2--;
    pEm->Cdir_y += !pFp->No_atck ? dir : -dir;
    Add_speedXZ(pEm, 0);

    if (!EF->No_atck && !(G.Room_enemy_flg & 0x10))
    {
        if (!Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x100))
        {
            if (pEm->L_pl < 1800 && ((0x27E4 >> (Rnd() & 0xF)) & 1))
            {
                G.Room_enemy_flg |= 0x10;
                pFp->No_atck = 90;
                *(SHORT*)&pEm->Routine_2 = 1;
            }
        }
    }

    Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x80));
}

static VOID Em3b_mv_move10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    SVECTOR Ofs;    // zero offset for Esp_call3D
    SVECTOR Rot;    // zero rotation for Esp_call3D
    register PARTS_W* pP;    // part 2, whose matrix anchors the effect

    switch (pEm->Routine_3)
    {
    case 0:
        pEm->Routine_3 = 1;
        SET_MOVE(pEm, 1, 0, 63);
        pEm->Timer0 = 30;

    case 1:
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x40));
        if (!--pEm->Timer0)
        {
            pEm->Routine_3 = 2;
        }

        break;

    case 2:
        pEm->Routine_3 = 3;
        pP = pEm->pSin_parts_ptr + 2;
        Ofs.vx = 0;
        Ofs.vy = 0;
        Ofs.vz = 0;
        Rot.vx = 0;
        Rot.vy = 0;
        Rot.vz = 0;
        Esp_call3D(ESP_BIT(0x2B, ESP_TYPE(0, 0), 0x1000), pEm->Cdir_y, &pP->Workm, &Ofs, &Rot);
        SET_MOVE(pEm, 0, 0, 63);
        Snd_se_enem(0, pEm);

    case 3:
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x40));
        if (!pEm->Hokan_flg)
        {
            *(SHORT*)&pEm->Routine_2 = 0;
        }
    }
}

static VOID Em3b_Move_fall(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (Flg_ck(G.SaveData.Room_flg, 0x1F))
    {
        return;
    }

    if (!pEm->Routine_2)
    {
        pEm->Routine_2 = 1;
        pEm->Spd_x = pEm->Spd_z = 0;
        pEm->Spd_y = 40;

        pEm->Cdir_z = 0x200;
        pEm->Damage_cnt |= 0x80;
        pEm->Type &= ~EM_TYPE_SCE_FLG;
    }

    if (pEm->Spd_y < 600)
    {
        pEm->Spd_y += 40;
    }

    Add_speedXYZ(pEm, 0, -pEm->Cdir_z);    // -Cdir_z cancels the roll, leaving only the yaw

    if (pEm->Pos_y >= pEm->Ground)
    {
        pEm->Pos_y = pEm->Ground;
        pEm->Cdir_z = 0;
        pEm->Routine_1 = 0;
        *(SHORT*)&pEm->Routine_2 = 0;
        pEm->Damage_cnt &= 0x7F;
        Snd_se_enem(1, pEm);
    }
    Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x80));
}

static VOID Em3b_Move_oya(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    move_oya_tbl[pEm->Routine_2](pEm, Kan, Seq);

    Ck_total(pEm);
}

static VOID Em3b_mv_oya00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PLAYER_WORK* pTg;    // the player, whose position seeds the spawn
    register EM3B_FREE* pFp;    // local alias for this enemy's EM3B_FREE block

    pTg = &G.Player;

    pFp = (EM3B_FREE*)ENEMY_FREE(pEm);

    if (!pEm->Routine_3)
    {
        pEm->Routine_3 = 1;
        pEm->Timer0 = 300 - (Rnd() & 0x1F);
    }

    if (pEm->Sce_free0)
    {
        if (*(USHORT*)&G.Player.Routine_0 == 0x101 || *(USHORT*)&G.Player.Routine_0 == 0x301)
        {
            pEm->Timer0 -= 10;
        }
        else if (*(USHORT*)&G.Player.Routine_0 == 0x201)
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
                *(SHORT*)&pEm->Routine_2 = 1;
            }
            pEm->Timer0 = 0;
        }
    }
}

static VOID Em3b_mv_oya10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register ENEMY_WORK* pWk;    // newly spawned child enemy
    register EM3B_FREE* pFp;    // local alias for this enemy's EM3B_FREE block
    register LONG x;    // child spawn X, Keep_x with random jitter
    LONG z;    // child spawn Z, Keep_z with random jitter

    pFp = (EM3B_FREE*)ENEMY_FREE(pEm);

    if (!pEm->Routine_3)
    {
        while (pFp->Em_keep-- > 0)
        { // the final failing test wraps the UCHAR Em_keep to 255
            x = pFp->Keep_x + (((Rnd() & 0xF) - 7) << 4);
            z = pFp->Keep_z + (((Rnd() & 0xF) - 7) << 4);
            if ((pWk = Set_child(pEm, (EM_TYPE_SCE_FLG | 0x2001), x, z)))
            {
                pWk->Spd_x = pFp->Keep_x;
                pWk->Spd_z = pFp->Keep_z;
            }
            else
            {
                pEm->Routine_2++;
                pEm->Routine_3 = 0;
                return;
            }

            pEm->Timer0 = set_int_tbl[Rnd() & 7];
            if (pEm->Timer0)
            {
                pEm->Routine_3 = 1;
                return;
            }
        }
        pEm->Routine_2++;
        pEm->Routine_3 = 0;
    }
    else
    {
        if (!--pEm->Timer0)
        {
            pEm->Routine_3 = 0;
        }
    }
}

static VOID Em3b_mv_oya20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    *(SHORT*)&pEm->Routine_2 = 0;
}

static VOID Ck_total(ENEMY_WORK* pEm)
{
    if (!EF->Ck_cnt)
    {
        EF->Set_cnt = Ck_em_id(pEm, 0, 0x3B, 0);

        EF->Ck_cnt = 15;
    }
    else
    {
        EF->Ck_cnt--;
    }
}

static VOID Em3b_Move_wall(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x80));
}

static VOID Em3b_Move_loop(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register EM3B_FREE* pFp;    // local alias for this enemy's EM3B_FREE block

    pFp = (EM3B_FREE*)ENEMY_FREE(pEm);

    if (!pEm->Routine_2)
    {
        pEm->Routine_2 = 1;
        pEm->Spd_x = 2;
        pEm->Spd_y = pEm->Spd_z = 0;
        pFp->Keep_x = (Rnd() & 1) ? 2 : -2;
        pEm->Timer0 = 0x1000;
    }

    pEm->Cdir_y += pFp->Keep_x;
    Add_speedXZ(pEm, 0);
    Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x80));

    pEm->Timer0 -= 2;
    if (pEm->Timer0 < 0)
    {
        pFp->Keep_x *= -1;
        pEm->Timer0 = 0x1000;
    }

    if (G.Player.Type == ITEM_17)    // collision box 0 depends on the player's Type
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
    register EM3B_FREE* pFp;    // local alias for this enemy's EM3B_FREE block

    pFp = (EM3B_FREE*)ENEMY_FREE(pEm);

    if (pEm->Sce_free0)
    {
        pEm->Sce_free0 = 0;
        pFp->Em_keep = 5;
        pFp->Keep_x = pEm->Pos_x;
        pFp->Keep_z = pEm->Pos_z;
        *(SHORT*)&pEm->Routine_2 = 1;
    }
}

static VOID Em3b_mv_oya220(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    *(SHORT*)&pEm->Routine_2 = 0;
}

static VOID Em3b_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
}

static VOID Em3b_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register KAGE_WORK* pKage;    // shadow work block of this enemy
    register PARTS_W* pP_ptr;    // body part being shrunk
    register ULONG i;

    pKage = (KAGE_WORK*)pEm->pKage_work;

    if (!pEm->Routine_2)
    {
        pEm->Routine_2 = 1;
        SET_MOVE(pEm, 0, 0, 0);
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x80));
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
            pP_ptr->Be_flg |= 0x480;
            pP_ptr->Size_x = 0x1000;
            pP_ptr->Size_y = 0x1000;
            pP_ptr->Size_z = 0x1000;
            *(LONG*)&pP_ptr->Free[0] = 0x4000;
            *(LONG*)&pP_ptr->Free[2] = 0x101010;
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
            *(LONG*)&pEm->Routine_0 = (pEm->Routine_1 << 8) + 7;
            pEm->Timer0 = 0x1000;    // overwritten by Em3b_Dead before any use
        }
    }
}

static VOID Em3b_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
}

static VOID Em3b_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register KAGE_WORK* pKage;    // shadow work block of this enemy
    register PARTS_W* pP_ptr;    // body part being shrunk
    register ULONG i;

    pKage = (KAGE_WORK*)pEm->pKage_work;

    switch (pEm->Routine_2)
    {
    case 0:
        pEm->Routine_2 = 1;
        pEm->Timer0 = die_time_tbl[pEm->Routine_1 - 1];

    case 1:
        if (G.Stop_flg & STOP_ALL)    // STOP_ALL pauses the sequence
        {
            break;
        }
        if (!--pEm->Timer0)
        {
            pEm->Routine_2 = 2;
            pEm->Timer0 = 0x1000;
        }
        break;

    case 2:
        if (G.Stop_flg & STOP_ALL)    // STOP_ALL pauses the sequence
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
                    G.Room_enemy_flg &= ~0x10;
                }

                pKage->Be_flg = 0;
                Kill_enemy_work(pEm);
            }
        }
    }
}

static VOID Set_blood(ENEMY_WORK* pEm, UCHAR parts, UCHAR type)
{
    register PARTS_W* pP_ptr;    // part the blood effect spawns from
    SVECTOR Sv;    // world position of that part, Esp_call offset
    register LONG Id;    // effect id (table Id & BLOOD_ID_MASK)
    register BLOOD_PAL_TBL* tbl;    // blood effect table entry for this type
    LONG Dir;    // direction from this enemy to the player, passed to Esp_call

    tbl = &blood_id_tbl[type];

    Dir = Direction_ck(pEm->Pos_x, pEm->Pos_z, G.Player.Pos_x, G.Player.Pos_z);

    pP_ptr = pEm->pSin_parts_ptr + parts;

    Id = tbl->Id & BLOOD_ID_MASK;

    Sv.vx = pP_ptr->Workm.t[0];
    Sv.vy = pP_ptr->Workm.t[1];
    Sv.vz = pP_ptr->Workm.t[2];
    Esp_call(ESP_BIT(Id, tbl->Type + tbl->Pal, tbl->Zoom), Dir, &GsIDMATRIX, &Sv);
}

static VOID Em3b_Pl_to_dmg(ULONG pl, UCHAR dir)
{
    register PLAYER_WORK* pPl;    // player (pl = 0) or sub-player (pl != 0) that was hit

    pPl = pl ? (PLAYER_WORK*)G.pEnemy[1] : &G.Player;

    pPl->Routine_0 = 2;
    pPl->Routine_1 = dir;
    pPl->Routine_2 = 0;
    pPl->Routine_3 = 0;

    pPl->Damage_cnt |= 0x80;
}

static ENEMY_WORK* Set_child(ENEMY_WORK* pEm, ULONG Type, LONG Px, LONG Pz)
{
    register ENEMY_WORK* pWk;    // new child enemy work, returned to the caller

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
