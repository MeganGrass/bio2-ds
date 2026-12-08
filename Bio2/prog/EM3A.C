/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\EM3A.C
 */
// SPL_AUTO.H declares some functions for this file as INT NAME(), which the matching build needs
#define SPL_AUTO_TU_ALT_DECL
// declarations the matching build needs from the headers below (see the *_TU_* blocks in them)
#define EM_SUB_TU_RND_ALT_DECL
#define EM_SUB_TU_CDIR_CK_ALT_DECL
#include "EM3A.H"
#include <LIBGS.H>
#include "EM_SUB.H"
#include "ESP.H"
#include "JOINT.H"
#include "MAIN.H"
#include "OBA.H"
#include "PAD.H"
#include "ROOT_CK.H"
#include "SND.H"
#include "SPL_AUTO.H"
#include "DEF\FLAG.H"
#include "DEF\ITEM.H"
// Em3a work variables kept in the enemy's generic Free[] area
#define EF  ((EM3A_FREE*)ENEMY_FREE(pEm))

// none of the Em23/Em2a/Em2b life values below is read in EM3A.C; Em3a_Init sets life itself
static USHORT Em23_life = 0x12C;
static USHORT Em23_life_easy = 0x12C;
static USHORT Em2a_life[10] =
{
    0xFA,   // 0 //
    0x1C2,  // 1 //
    0x12C,  // 2 //
    0x12C,  // 3 //
    0xDC,   // 4 //
    0x12C,  // 5 //
    0x190,  // 6 //
    0x12C,  // 7 //
    0x190,  // 8 //
    0x15E   // 9 //
};
static USHORT Em2a_life_easy[10] =
{
    0xB4,   // 0 //
    0x154,  // 1 //
    0xDC,   // 2 //
    0xF0,   // 3 //
    0xAF,   // 4 //
    0xF0,   // 5 //
    0x136,  // 6 //
    0xF0,   // 7 //
    0x136,  // 8 //
    0x12C   // 9 //
};
static USHORT Em2b_life = 0xFA;
static USHORT Em2b_life_easy = 0xC8;
static USHORT Em23_life_flg40 = 0xF0;
static USHORT Em23_life_easy_flg40 = 0xF0;
static USHORT Em2a_life_flg40[10] =
{
    0xFA,   // 0 //
    0x1C2,  // 1 //
    0x12C,  // 2 //
    0x12C,  // 3 //
    0xDC,   // 4 //
    0x12C,  // 5 //
    0x190,  // 6 //
    0x12C,  // 7 //
    0x190,  // 8 //
    0x15E   // 9 //
};
static USHORT Em2a_life_easy_flg40[10] =
{
    0xB4,   // 0 //
    0x154,  // 1 //
    0xDC,   // 2 //
    0xF0,   // 3 //
    0xAF,   // 4 //
    0xF0,   // 5 //
    0x136,  // 6 //
    0xF0,   // 7 //
    0x136,  // 8 //
    0x12C   // 9 //
};
static USHORT Em2b_life_flg40 = 0xFA;
static USHORT Em2b_life_easy_flg40 = 0xC8;
static CODE_PTR Em3a_routine_0[8] =
{
    &Em3a_Init, // 0 //
    &Em3a_Move, // 1 //
    &Em3a_Damage,   // 2 //
    &Em3a_Die,  // 3 //
    &Em3a_Scenario, // 4 //
    0,  // 5 //
    0,  // 6 //
    &Em3a_Dead  // 7 //
};
static CODE_PTR Em3a_move_tbl[13] =
{
    &Em3a_Move_taiki,   // 0 //
    &Em3a_Move_select,  // 1 //
    &Em3a_Move_fly, // 2 //
    &Em3a_Move_atck,    // 3 //
    &Em3a_Move_turn,    // 4 //
    &Em3a_Move_walk,    // 5 //
    &Em3a_Move_escturn, // 6 //
    &Em3a_Move_wall,    // 7 //
    &Em3a_Move_ikaku,   // 8 //
    &Em3a_Move_walk2,   // 9 //
    &Em3a_Move_wallset, // 10 //
    &Em3a_Move_newfly,  // 11 //
    &Em3a_Move_walk3  // 12 //
};
static UCHAR atck_rnd00[8] =
{
    5,  // 0 //
    4,  // 1 //
    5,  // 2 //
    4,  // 3 //
    5,  // 4 //
    4,  // 5 //
    5,  // 6 //
    4   // 7 //
};
static UCHAR atck_rnd01[8] =
{
    8,  // 0 //
    4,  // 1 //
    4,  // 2 //
    4,  // 3 //
    4,  // 4 //
    4,  // 5 //
    4,  // 6 //
    4   // 7 //
};
static CODE_PTR move_fly_tbl[4] =
{
    &Em3a_Mv_fly00, // 0 //
    &Em3a_Mv_fly10, // 1 //
    &Em3a_Mv_fly20, // 2 //
    &Em3a_Mv_fly30  // 3 //
};
static SHORT fly_spd_tbl[16] =
{
    500,    // 0 //
    -140,   // 1 //
    10, // 2 //
    0,  // 3 //
    360,    // 4 //
    -340,   // 5 //
    30, // 6 //
    0,  // 7 //
    180,    // 8 //
    -320,   // 9 //
    40, // 10 //
    0,  // 11 //
    10, // 12 //
    -200,   // 13 //
    40, // 14 //
    0   // 15 //
};
static SHORT body_rot_tbl[8] =
{
    0,  // 0 //
    12, // 1 //
    24, // 2 //
    12, // 3 //
    0,  // 4 //
    -12,    // 5 //
    -24,    // 6 //
    -12 // 7 //
};
static CODE_PTR move_atck_tbl[3] =
{
    &Em3a_Mv_atck00,    // 0 //
    &Em3a_Mv_atck10,    // 1 //
    &Em3a_Mv_atck20 // 2 //
};
static UCHAR atck_mset_tbl[4] =
{
    0xC,    // 0 //
    9,  // 1 //
    9,  // 2 //
    0xC // 3 //
};
static CODE_PTR move_wall_tbl[3] =
{
    &Em3a_Mv_wall00,    // 0 //
    &Em3a_Mv_wall10,    // 1 //
    &Em3a_Mv_wall20 // 2 //
};
static CHAR wall_time_tbl[8] =
{
    0,  // 0 //
    15, // 1 //
    0,  // 2 //
    -15,    // 3 //
    0,  // 4 //
    15, // 5 //
    0,  // 6 //
    -15 // 7 //
};
static CODE_PTR move_wallset_tbl[3] =
{
    &Em3a_Mv_wallset00, // 0 //
    &Em3a_Mv_wallset10, // 1 //
    &Em3a_Mv_wall20 // 2 //
};
static CODE_PTR move_newfly_tbl[4] =
{
    &Em3a_Mv_fly00, // 0 //
    &Em3a_Mv_newfly10,  // 1 //
    &Em3a_Mv_fly20, // 2 //
    &Em3a_Mv_newfly30   // 3 //
};
static CODE_PTR em3a_dmg_tbl[19] =
{
    &Em3a_dmg_nml,  // 0 //
    &Em3a_dmg_nml,  // 1 //
    &Em3a_dmg_nml,  // 2 //
    &Em3a_dmg_nml,  // 3 //
    &Em3a_dmg_ftl,  // 4 //
    &Em3a_dmg_ftl,  // 5 //
    &Em3a_dmg_ftl,  // 6 //
    &Em3a_dmg_ftl,  // 7 //
    &Em3a_dmg_gnml, // 8 //
    &Em3a_dmg_fire, // 9 //
    &Em3a_dmg_H2SO4,    // 10 //
    &Em3a_dmg_ftl,  // 11 //
    &Em3a_dmg_nml,  // 12 //
    &Em3a_dmg_spark,    // 13 //
    &Em3a_dmg_combo,    // 14 //
    &Em3a_dmg_fire2,    // 15 //
    &Em3a_dmg_gnml, // 16 //
    &Em3a_dmg_combo,    // 17 //
    &Em3a_dmg_gnml  // 18 //
};
static UCHAR dieblood_type_tbl[20] =
{
    0,  // 0 //
    0,  // 1 //
    0,  // 2 //
    0,  // 3 //
    1,  // 4 //
    1,  // 5 //
    1,  // 6 //
    1,  // 7 //
    3,  // 8 //
    3,  // 9 //
    9,  // 10 //
    1,  // 11 //
    1,  // 12 //
    0xB,    // 13 //
    0,  // 14 //
    3,  // 15 //
    3,  // 16 //
    0,  // 17 //
    3,  // 18 //
    0   // 19 //
};
static UCHAR dieblood_ofs_tbl[20] =
{
    0,  // 0 //
    0xC,    // 1 //
    0xC,    // 2 //
    0xC,    // 3 //
    0xC,    // 4 //
    0xC,    // 5 //
    0xC,    // 6 //
    0xC,    // 7 //
    0xC,    // 8 //
    0,  // 9 //
    0,  // 10 //
    0,  // 11 //
    0xC,    // 12 //
    0,  // 13 //
    0xC,    // 14 //
    0,  // 15 //
    0xC,    // 16 //
    0,  // 17 //
    0,  // 18 //
    0   // 19 //
};
static CODE_PTR dmg_ftl_tbl[4] =
{
    &Em3a_dmg_ftl00,    // 0 //
    &Em3a_Mv_fly10, // 1 //
    &Em3a_Mv_fly20, // 2 //
    &Em3a_Mv_fly30  // 3 //
};
static CODE_PTR dmg_fire_tbl[4] =
{
    &Em3a_dmg_fire00,   // 0 //
    &Em3a_dmg_fire10,   // 1 //
    &Em3a_dmg_fire20,   // 2 //
    &Em3a_dmg_fire30    // 3 //
};
static ULONG wing_rgb_tbl[3] =
{
    0x1F1F1F,   // 0 //
    0x2F2F2F,   // 1 //
    0x3F3F3F    // 2 //
};
static CODE_PTR dmg_fire2_tbl[4] =
{
    &Em3a_dmg_fire200,  // 0 //
    &Em3a_dmg_fire10,   // 1 //
    &Em3a_dmg_fire20,   // 2 //
    &Em3a_dmg_fire30    // 3 //
};
static CODE_PTR em3a_die_tbl[19] =
{
    &Em3a_Die_nml,  // 0 //
    &Em3a_Die_nml,  // 1 //
    &Em3a_Die_nml,  // 2 //
    &Em3a_Die_nml,  // 3 //
    &Em3a_Die_gnml, // 4 //
    &Em3a_Die_gnml, // 5 //
    &Em3a_Die_gnml, // 6 //
    &Em3a_Die_gnml, // 7 //
    &Em3a_Die_gnml, // 8 //
    &Em3a_Die_fire, // 9 //
    &Em3a_Die_H2SO4,    // 10 //
    &Em3a_Die_nml,  // 11 //
    &Em3a_Die_nml,  // 12 //
    &Em3a_Die_spark,    // 13 //
    &Em3a_Die_nml,  // 14 //
    &Em3a_Die_fire, // 15 //
    &Em3a_Die_gnml, // 16 //
    &Em3a_Die_nml,  // 17 //
    &Em3a_Die_gnml  // 18 //
};
static CODE_PTR die_nml_tbl[3] =
{
    &Em3a_Die_nml00,    // 0 //
    &Em3a_Die_nml10,    // 1 //
    &Em3a_Die_nml20 // 2 //
};
static CODE_PTR die_fire_tbl[3] =
{
    &Em3a_Die_fire00,   // 0 //
    &Em3a_Die_nml10,    // 1 //
    &Em3a_Die_nml20 // 2 //
};
static UCHAR dmg_parts_rnd[4] =
{
    8,  // 0 //
    9,  // 1 //
    8,  // 2 //
    0xC // 3 //
};
static CODE_PTR wing_move_tbl[3] =
{
    &Em3a_Wing_dmg, // 0 //
    &Em3a_Wing_cont,    // 1 //
    &Em3a_Wing_right    // 2 //
};
static BLOOD_PAL_TBL blood_id_tbl[14] =
{
    { 0,                    ESP_TYPE(1, 0), ESP_TYPE(0, 3), 0x2000 }, // 0 //
    { 0,                    ESP_TYPE(1, 0), ESP_TYPE(0, 3), 0x2800 }, // 1 //
    { 0,                    ESP_TYPE(1, 0), ESP_TYPE(0, 0), 0x1800 }, // 2 //
    { BLOOD_ID_ON_PART | 5, ESP_TYPE(4, 0), ESP_TYPE(0, 0), 0x1000 }, // 3 //
    { BLOOD_ID_ON_PART | 5, ESP_TYPE(1, 0), ESP_TYPE(0, 0), 0x1000 }, // 4 //
    { 0x20,                 ESP_TYPE(0, 0), ESP_TYPE(0, 0), 0x2800 }, // 5 //
    { 0x21,                 ESP_TYPE(0, 0), ESP_TYPE(0, 0), 0x2000 }, // 6 //
    { BLOOD_ID_ON_PART | 5, ESP_TYPE(4, 0), ESP_TYPE(0, 0), 0x1800 }, // 7 //
    { BLOOD_ID_ON_PART | 4, ESP_TYPE(7, 0), ESP_TYPE(0, 1), 0x1000 }, // 8 //
    { BLOOD_ID_ON_PART | 4, ESP_TYPE(7, 0), ESP_TYPE(0, 1), 0x1800 }, // 9 //
    { BLOOD_ID_ON_PART | 6, ESP_TYPE(0, 0), ESP_TYPE(0, 0), 0x1000 }, // 10 //
    { BLOOD_ID_ON_PART | 4, ESP_TYPE(4, 0), ESP_TYPE(0, 1), 0x2000 }, // 11 //
    { 0,                    ESP_TYPE(1, 0), ESP_TYPE(0, 1), 0x2800 }, // 12 //
    { BLOOD_ID_ON_PART | 5, ESP_TYPE(1, 0), ESP_TYPE(0, 0), 0x1800 }  // 13 //
};
static SHORT fire_ofs_tbl[72] =
{
    3, 0, 0, 0,     // 0 //
    3, -200, 0, -1400,  // 1 //
    3, 400, 0, -800,    // 2 //
    4, 0, 0, -500,      // 3 //
    5, 0, 0, 0,     // 4 //
    5, 200, 0, 1300,    // 5 //
    5, -300, 0, 900,    // 6 //
    6, 0, 0, 400,       // 7 //
    3, -600, -200, -1300,   // 8 //
    3, 500, -100, -1400,    // 9 //
    5, 700, -300, 1500, // 10 //
    5, -400, -200, 1600,    // 11 //
    0, 0, -300, 0,      // 12 //
    0, 0, -290, 0,      // 13 //
    0, -500, -300, 600, // 14 //
    0, -750, 50, -450,  // 15 //
    0, -900, -50, 200,  // 16 //
    0, -1000, 300, -700 // 17 //
};

VOID EM_MAIN(ENEMY_WORK* pEm)
{
    register EM3A_FREE* pFp;    // local alias for this enemy's EM3A_FREE work area
    register ULONG d0; // random 0-3 roll choosing the electric-spark effect

    pFp = (EM3A_FREE*)ENEMY_FREE(pEm);

    if (!(G.Stop_flg & STOP_ENEMY_MOVE))
    {
        if (pEm->Damage_cnt & 0x7F)
        {
            pEm->Damage_cnt--;
        }
        else
        {
            pFp->Old_dmg = 0;
        }

        if (pFp->No_fire)
        {
            pFp->No_fire--;
        }

        Em3a_routine_0[pEm->Routine_0](pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr);

        Em3a_Wing(pEm);

        if (pFp->Biri_cnt)
        {
            d0 = Rnd() & 3;
            if (d0)
            {
                Set_blood(pEm, d0 - 1, 10);
            }
            else
            {
                Set_fire(pEm, 10, Rnd() & 3);
                Set_fire(pEm, 10, (Rnd() & 3) | 4);
            }
            pFp->Biri_cnt--;
        }

        pEm->Be_flg &= ~EM_BE_HIT_PART_MASK;
        if (pFp->Jump_flg || pFp->On_wall)
        {
            pEm->Be_flg |= (EM_BE_HIT_PART1 | EM_BE_HIT_PART2);
        }
        else
        {
            pEm->Be_flg |= (EM_BE_HIT_PART0 | EM_BE_HIT_PART1);
        }

        Oba_ck_em(pEm);
        Sca_ck_em(pEm, 0x400);
    }
}

static VOID Em3a_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;   // body-part work entry being edited
    register ULONG i;

    *(LONG*)&pEm->Routine_0 = 1;

    pEm->Be_flg |= (EM_BE_EFF_CLUT_LO | EM_BE_EFF_CLUT_HI);

    pEm->Damage_flg = 0;
    pEm->Sce_flg = 0;
    pEm->Down_cnt = 0;
    for (i = 0; i < 12; i++)
    {
        ENEMY_FREE(pEm)[i] = 0;
    }

    pEm->Spd_x = 0;
    pEm->Spd_y = 0;
    pEm->Spd_z = 0;

    pEm->Life = (G.System_flg & SYS_EASY_MODE) ? 100 : 150;
    pEm->D_life_u = pEm->D_life_c = pEm->D_life_d = pEm->Life / 3;

    pEm->Be_flg |= (EM_BE_HIT_PART0 | EM_BE_HIT_PART1);

    Kage_work_set(&pEm->pKage_work, 0, 0x57807D0, 0, &pEm->Pos_x);

    pEm->pEnemy_ptr = (ENEMY_WORK*)&G.Player;
    pEm->Neck_flg = NECK_FLG_DISABLE;
    pEm->Neck_no = 0;

    pP_ptr = pEm->pSin_parts_ptr;
    pP_ptr->Free[0] = 0;
    pP_ptr->Free[1] = 0;
    pP_ptr->Free[2] = 8;
    pP_ptr->Free[3] = 0;
    pP_ptr->Free[4] = 0x100;
    pP_ptr->Free[5] = 0;

    pEm->nOba = 1;
    pEm->Atd[0].Ofs_x = 0;
    pEm->Atd[0].Ofs_y = -800;
    pEm->Atd[0].Ofs_z = 0;
    pEm->Atd[0].At_w = 800;
    pEm->Atd[0].At_d = 1400;
    pEm->Atd[0].At_h = 1000;
    pEm->Atd[0].W = 800;
    pEm->Atd[0].D = 1400;
    pEm->Eff_at_r = 900;
    Set_schit(pEm, 0);

    pP_ptr = pEm->pSin_parts_ptr + 13;
    for (i = 0; i < 4; i++, pP_ptr++)
    {
        pP_ptr->Be_flg |= EM3A_PARTS_BE_HIDDEN;
    }

    EF->Wing_flg = 1;
    EF->Esc_limit = 2;
    EF->Burn_cnt = 30;

    if (pEm->Type & 0x10)
    {
        pEm->Routine_1 = 10;
        SET_MOVE(pEm, 8, 0, 0);
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));

        EF->On_wall = 1;
        EF->Jump_flg = 1;
        pEm->Sce_free0 = 0;
    }
    else
    {
        SET_MOVE(pEm, 0, 0, 0);
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
    }
    G.pPldamage_Em[0x2A] = PLDAMAGE_EM;
}

static VOID Em3a_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Get_target_pl(pEm);

    if (EF->No_catch)
    {
        EF->No_catch--;
    }

    Em3a_move_tbl[pEm->Routine_1](pEm, Kan, Seq);

    EF->Rno1_stk = pEm->Routine_1;
    EF->Rno2_stk = pEm->Routine_2;
    EF->Rno3_stk = pEm->Routine_3;
    EF->Spdx_stk = pEm->Spd_x;
    EF->Spdy_stk = pEm->Spd_y;
    EF->Spdz_stk = pEm->Spd_z;

    if (G.Room_enemy_flg & 0x20)
    {
        EF->No_catch = 60;
    }
}

static VOID Em3a_Move_taiki(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!pEm->Routine_2)
    {
        pEm->Routine_2 = 1;
        pEm->Timer0 = EF->Wait_short ? 20 : (Rnd() & 0x1F) + 30;
        EF->Wait_short = 0;
        SET_MOVE(pEm, 0, 0, 15);
    }

    Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));

    if (!--pEm->Timer0)
    {
        pEm->Routine_1 = 1;
        *(SHORT*)&pEm->Routine_2 = 0;
    }
}

static VOID Em3a_Move_select(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register EM3A_FREE* pFp;    // local alias for this enemy's EM3A_FREE work area
    register LONG dist; // distance to the current target (sub-player when Target_pl is set)

    pFp = (EM3A_FREE*)ENEMY_FREE(pEm);

    dist = pFp->Target_pl ? (pEm->L_spl & 0x3FFFFFFF) : pEm->L_pl;

    if (dist >= 10001)
    {
        pFp->Fly_type = 0;
        pEm->Routine_1 = atck_rnd00[Rnd() & 7];
        if (!(pFp->Wing_flg & 1))
        {
            pEm->Routine_1 = 9;
        }

        pFp->Atck_ok = 1;
        pFp->Catch_ok = 0;
    }
    else if (dist >= 6001 || pFp->No_catch)
    {
        pFp->Fly_type = 1;
        pEm->Routine_1 = atck_rnd00[Rnd() & 7];
        if (!(pFp->Wing_flg & 1))
        {
            pEm->Routine_1 = 9;
        }

        pFp->Atck_ok = 1;
        pFp->Catch_ok = 0;
    }
    else
    {
        EF->Fly_type = 2;
        pEm->Routine_1 = 4;
        if (pFp->Wing_flg & 1)
        {
            pEm->Routine_1 = atck_rnd01[Rnd() & 7];
        }

        pFp->Atck_ok = 0;
        pFp->Catch_ok = 1;
    }

    *(SHORT*)&pEm->Routine_2 = 0;
    pEm->Cdir_x = 0;

    Ck_esc_set(pEm);

    Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
}

static VOID Ck_esc_set(ENEMY_WORK* pEm)
{
    if (!(pEm->Type & 1))
    {
        if (EF->Dmg_set && (EF->Wing_flg & 1))
        {
            *(LONG*)&pEm->Routine_0 = 0x601;
        }
    }
}

static VOID Em3a_Move_fly(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    move_fly_tbl[pEm->Routine_2](pEm, Kan, Seq);

    Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
    Em_seq_sound(pEm);
}

static VOID Em3a_Mv_fly00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    INT Ft; // Fly_type row index into fly_spd_tbl

    Ft = EF->Fly_type * 4;

    if (!pEm->Routine_3)
    {
        pEm->Routine_3 = 1;

        pEm->Spd_x = 0;
        pEm->Spd_y = -20;
        pEm->Spd_z = 0;
        pEm->Timer0 = fly_spd_tbl[Ft + 2];

        SET_MOVE(pEm, 1, 0, 7);

        pEm->Cdir_x = 0;

        EF->Jump_flg = 1;
        pEm->Timer3 = 0;
        EF->Posx_stk = pEm->Pos_x;
        EF->Posz_stk = pEm->Pos_z;

        Set_under_smoke(pEm);
    }

    pEm->Spd_y -= 20;
    pEm->Pos_y += (pEm->Spd_y >> 4) - 54;
    if (pEm->Spd_y < fly_spd_tbl[Ft + 1])
    {
        pEm->Spd_x = fly_spd_tbl[Ft];
        *(SHORT*)&pEm->Routine_2 = 1;
        SET_MOVE(pEm, 4, 0, 7);
    }
}

static VOID Set_under_smoke(ENEMY_WORK* pEm)
{
    Set_fire(pEm, EM3A_FIRE_GROUND | 6, 1);
    Set_fire(pEm, EM3A_FIRE_GROUND | 6, 8);
    Set_fire(pEm, EM3A_FIRE_GROUND | 6, 3);
    Set_fire(pEm, EM3A_FIRE_GROUND | 6, 10);
    Set_fire(pEm, EM3A_FIRE_GROUND | 6, 6);
    Set_fire(pEm, EM3A_FIRE_GROUND | 6, 7);
}

static VOID Em3a_Mv_fly10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PLAYER_WORK* pTg;  // current target: sub-player when Target_pl is set, else the main player

    pTg = EF->Target_pl ? (PLAYER_WORK*)G.pEnemy[1] : &G.Player;

    if (!pEm->Timer3 && EF->Atck_ok)
    {
        pEm->Cdir_y += Goto00_ck(pEm, pTg->Pos_x, pTg->Pos_z, 4);
        if ((pEm->Timer3 = Bodyatck_ck(pEm)))
        {
            pEm->Cdir_y += (Rnd() & 1) ? 0x80 : -0x80;
        }
    }

    pEm->Spd_y += pEm->Timer0;
    Add_speedXYZ(pEm, 0, 0);

    if (pEm->Spd_y >= 0)
    {
        if (pEm->Pos_y + 783 >= pEm->Ground)
        {
            *(SHORT*)&pEm->Routine_2 = 2;
            return;
        }
    }

    // the grab test below always checks the main player, even when pTg is the sub-player
    if (__builtin_abs(pEm->Spd_y) < pEm->Timer0 * 2)
    {
        if (EF->Wall_ok)
        {
            if (pEm->Sca_info & 1)
            {
                pEm->Routine_1 = 7;
                *(SHORT*)&pEm->Routine_2 = 0;
            }
        }

        if (EF->Catch_ok)
        {
            if (Touch_ck_main(pEm, 0, 0x73A, 0x180))
            {
                pEm->Damage_cnt |= 0x80;
                pTg->Damage_cnt |= 0x80;
                pEm->Routine_1 = 3;
                *(SHORT*)&pEm->Routine_2 = 0;
            }
        }
    }
}

static VOID Em3a_Mv_fly20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!pEm->Routine_3)
    {
        pEm->Routine_3 = 1;
        pEm->Pos_y = pEm->Ground;

        SET_MOVE(pEm, 0, 0, 7);
        Set_under_smoke(pEm);
        pEm->Spd_y = -80;
        Snd_se_enem(7, pEm);
    }

    Add_speedXYZ(pEm, 0, 0);
    pEm->Spd_x -= 10;
    if (pEm->Spd_x < 11)
    {
        pEm->Spd_x = 5;
    }

    pEm->Spd_y += 30;
    if (pEm->Spd_y > 0 && pEm->Pos_y >= pEm->Ground)
    {
        pEm->Pos_y = pEm->Ground;
        *(SHORT*)&pEm->Routine_2 = 3;
        EF->Jump_flg = 0;
        Snd_se_enem(7, pEm);
    }
}

static VOID Em3a_Mv_fly30(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!pEm->Routine_3)
    {
        pEm->Routine_3 = 1;

        pEm->Timer0 = (Rnd() & 0xF) + 15;
    }

    if (!--pEm->Timer0)
    {
        *(LONG*)&pEm->Routine_0 = 0x101;
        if (G.Player.Life < 0)
        {
            *(LONG*)&pEm->Routine_0 = 0x901;
        }
    }

    Ck_esc_set(pEm);
}

static VOID Em3a_Move_atck(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    move_atck_tbl[pEm->Routine_2](pEm, Kan, Seq);
}

static VOID Em3a_Mv_atck00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register LONG dist;     // distance to the current target (sub-player when Target_pl is set)
    register LONG limit;    // stand-off distance kept from the player when the grab starts

    *(SHORT*)&pEm->Routine_2 = 1;

    pEm->Be_flg |= EM_BE_DYING;
    pEm->Damage_cnt |= 0x80;

    G.Player.pEnemy_ptr = pEm;
    *(LONG*)&G.Player.Routine_0 = 5;
    G.Player.pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
    G.Player.pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
    G.Player.Damage_cnt |= 0x80;

    SET_MOVE(pEm, 9, 0, 15);

    dist = EF->Target_pl ? (pEm->L_spl & 0x3FFFFFFF) : pEm->L_pl;
    limit = Cdir_ck(pEm, &G.Player) ? 500 : 1000;
    pEm->Spd_x = (dist - limit) / 26;
    pEm->Cdir_x = 0;
    EF->Stuck_cnt = 0;
}

static VOID Em3a_Mv_atck10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!pEm->Routine_3)
    {
        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100)))
        {
            pEm->Routine_3 = 1;
            pEm->Timer0 = 20;
            pEm->Timer2 = 0;
            pEm->Timer3 = 20;
            SET_MOVE(pEm, 10, 0, 0);
            Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
            G.Player.Routine_2 = 1;
        }
        Add_speedXZ(pEm, 0);
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x18);
        if (!(EF->Wing_flg & 1))
        {
            pEm->Pos_y -= 55;
        }
    }
    else
    {
        pEm->Timer0 -= Gacha_ch();
        if (pEm->Timer0 <= 0 || pEm->Timer3 <= 0)
        {
            *(SHORT*)&pEm->Routine_2 = 2;
            G.Player.Routine_1 = 3;
            return;
        }

        if (!(Rnd() & 7))
        {
            Set_blood(pEm, atck_mset_tbl[Rnd() & 3], 2);
        }

        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
        Em_seq_sound(pEm);
        pEm->Pos_y += (pEm->Timer2++ & 2) ? 32 : -32;

        if (!(pEm->Timer2 & 3))
        {
            pEm->Timer3 -= EM3A_SUCK_DAMAGE;
            if (Pl_life_down(EM3A_SUCK_DAMAGE, 0) == 2)
            {
                Em3a_Pl_to_die(0);
                *(SHORT*)&pEm->Routine_2 = 2;
            }
        }
    }
}

static VOID Em3a_Mv_atck20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_3)
    {
    case 0:
        pEm->Routine_3 = 1;

        pEm->Damage_cnt &= 0x7F;

        pEm->Spd_x = -100;
        pEm->Spd_y = 40;

        pEm->Timer0 = pEm->Cdir_y;
        *(SCHAR*)&pEm->Timer2 = (Rnd() & 0x100) - 128;  // only the low byte is stored, so Timer2 is -128 either way

        SET_MOVE(pEm, 4, 0, 15);

    case 1:
        if (pEm->Spd_y < 500)
        {
            pEm->Spd_y += 40;
        }

        pEm->Cdir_y += (SCHAR)pEm->Timer2;
        Add_speedXYZ(pEm, pEm->Timer0 - pEm->Cdir_y, 0);

        if (pEm->Spd_y >= 0)
        {
            if (pEm->Pos_y + 783 >= pEm->Ground)
            {
                pEm->Pos_y = pEm->Ground;
                pEm->Be_flg &= ~EM_BE_DYING;
                EF->Jump_flg = 0;
                Snd_se_enem(7, pEm);

                G.Room_enemy_flg &= ~0x20;

                if (EF->Wing_flg & 1)
                {
                    pEm->Routine_1 = 1;
                    *(SHORT*)&pEm->Routine_2 = 0;
                    EF->No_catch = 120;
                    SET_MOVE(pEm, 4, 0, 0);
                }
                else
                {
                    pEm->Routine_3 = 2;
                    pEm->Timer0 = 30;
                    SET_MOVE(pEm, 0, 0, 0);
                }
            }
        }

        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
        break;

    case 2:
        if (!--pEm->Timer0)
        {
            pEm->Routine_1 = 1;
            *(SHORT*)&pEm->Routine_2 = 0;
            EF->No_catch = 60;
        }
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
    }
}

static VOID Em3a_Move_turn(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PLAYER_WORK* pTg;  // current target: sub-player when Target_pl is set, else the main player
    register SHORT dir; // signed turn step toward the target (0 once facing it)

    pTg = EF->Target_pl ? (PLAYER_WORK*)G.pEnemy[1] : &G.Player;
    dir = Goto00_ck(pEm, pTg->Pos_x, pTg->Pos_z, 0x30);
    if (pTg->Life < 0)
    {
        dir = -dir;
    }

    switch (pEm->Routine_2)
    {
    case 0:
        pEm->Routine_2 = 1;
        EF->Turn_rate = dir;
        pEm->Timer1 = 60;
        pEm->Cdir_x = 0;

    case 1:
        pEm->Routine_2 = 2;
        pEm->Timer0 = (Rnd() & 0xF) + 15;
        SET_MOVE(pEm, 3, 0, 15);

    case 2:
        pEm->Cdir_y += (SCHAR)EF->Turn_rate;
        pEm->Cdir_x = body_rot_tbl[pEm->Timer0 & 7];
        if (!--pEm->Timer0)
        {
            pEm->Routine_2 = 3;
        }
        break;

    case 3:
        pEm->Routine_2 = 4;
        SET_MOVE(pEm, 0, 0, 15);
        pEm->Timer0 = (Rnd() & 0xF) + 15;
        pEm->Cdir_x = 0;

    case 4:
        if (!--pEm->Timer0)
        {
            pEm->Routine_2 = 1;
        }
    }

    if (!--pEm->Timer1 || !dir)
    {
        if ((EF->Wing_flg & 1) && G.Player.Life >= 0)
        {
            pEm->Routine_1 = 11;
        }
        else
        {
            pEm->Routine_1 = 9;
        }

        *(SHORT*)&pEm->Routine_2 = 0;
    }

    if (!(EF->Wing_flg & 1) && !EF->No_catch)
    {
        if (Touch_ck_main(pEm, 0, 0x73A, 0x180))
        {
            pEm->Damage_cnt |= 0x80;
            pTg->Damage_cnt |= 0x80;
            pEm->Routine_1 = 3;
            *(SHORT*)&pEm->Routine_2 = 0;
        }
    }

    Ck_esc_set(pEm);

    Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
    Em_seq_sound(pEm);
}

static VOID Em3a_steer_update(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register EM3A_FREE* pFp;    // local alias for this enemy's EM3A_FREE work area
    register SHORT dir; // signed turn step toward the target (0 once facing it)

    pFp = (EM3A_FREE*)ENEMY_FREE(pEm);

    Root_ck(pEm, &G.Player.Pos_x, 0, 0);
    dir = Goto00_ck(pEm, pEm->Dest_x, pEm->Dest_z, (SCHAR)pFp->Turn_rate);
    pEm->Cdir_y += G.Player.Life >= 0 ? dir : -dir;
    pEm->Cdir_x = body_rot_tbl[(pEm->Timer0 >> 1) & 7];

    pEm->Spd_x = (pFp->Wing_flg & 1) ? 50 : 75;
    if (!(*pEm->pNow_seq & 0x10000))
    {
        pEm->Spd_x >>= 1;
    }

    Add_speedXZ(pEm, 0);
}

static VOID Em3a_Move_walk(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register EM3A_FREE* pFp;    // local alias for this enemy's EM3A_FREE work area
    register LONG dist; // distance to the current target (sub-player when Target_pl is set)
    register SHORT dir; // never assigned; the !dir test below reads it uninitialized

    pFp = (EM3A_FREE*)ENEMY_FREE(pEm);
    dist = pFp->Target_pl ? (pEm->L_spl & 0x3FFFFFFF) : pEm->L_pl;

    if (!pEm->Routine_2)
    {
        pEm->Routine_2 = 1;
        SET_MOVE(pEm, 2, 0, 15);
        pEm->Spd_x = 50;
        pEm->Timer0 = (dist >> 1) / 50;
        pFp->Turn_rate = 16;
        pEm->Spd_y = pEm->Spd_z = 0;
        pEm->Cdir_x = 0;
    }

    Em3a_steer_update(pEm, Kan, Seq);

    if (!--pEm->Timer0 || !dir)
    {
        pEm->Routine_1 = 11;
        switch (pFp->Fly_type)
        {
        case 0:
            if (dist >= 10001)
            {
                pEm->Routine_1 = 1;
            }
            break;

        case 1:
            if (dist >= 6001)
            {
                pEm->Routine_1 = 1;
            }
            else
            {
                pFp->Atck_ok = 0;
                pFp->Catch_ok = 1;
            }
        }

        pFp->Fly_type++;
        *(SHORT*)&pEm->Routine_2 = 0;
    }

    Ck_esc_set(pEm);

    Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
    Em_seq_sound(pEm);
}

static VOID Em3a_Move_escturn(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PLAYER_WORK* pTg;  // current target: sub-player when Target_pl is set, else the main player

    pTg = EF->Target_pl ? (PLAYER_WORK*)G.pEnemy[1] : &G.Player;

    if (!pEm->Routine_2)
    {
        pEm->Routine_2 = 1;
        pEm->Cdir_y &= 0xFFF;
        pEm->Timer0 = Direction_ck(pEm->Pos_x, pEm->Pos_z, pTg->Pos_x, pTg->Pos_z);
        pEm->Timer0 += 0x800;
        pEm->Timer0 = (pEm->Timer0 & 0xC00) + ((pEm->Timer0 & 0x200) << 1);
        pEm->Timer1 = __builtin_abs(pEm->Cdir_y - pEm->Timer0);
        *(SCHAR*)&pEm->Timer2 = (pEm->Cdir_y < pEm->Timer0) ? 48 : -48;
        if (pEm->Timer1 & 0x800)
        {
            pEm->Timer1 = 0xFFF - pEm->Timer1;
            pEm->Timer2 = -pEm->Timer2;
        }
        pEm->Timer3 = 0;
        SET_MOVE(pEm, 3, 0, 15);
    }

    pEm->Cdir_y += (SCHAR)pEm->Timer2;
    pEm->Cdir_x = body_rot_tbl[pEm->Timer3++ & 7];
    pEm->Timer1 -= 0x30;
    if (pEm->Timer1 <= 0)
    {
        pEm->Cdir_y = pEm->Timer0;
        EF->Wall_ok = 1;
        pEm->Routine_1 = 11;
        *(SHORT*)&pEm->Routine_2 = 0;
        EF->Fly_type = 1;
    }

    Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
}

static VOID Em3a_Move_wall(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    move_wall_tbl[pEm->Routine_2](pEm, Kan, Seq);
}

static VOID Em3a_Mv_wall00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!pEm->Routine_3)
    {
        pEm->Routine_3 = 1;
        SET_MOVE(pEm, 5, 0, 15);
        Set_schit(pEm, 1);
        EF->On_wall = 1;
        pEm->Cdir_x = 0;
    }

    if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100)))
    {
        *(SHORT*)&pEm->Routine_2 = 1;

        pEm->Be_flg |= EM_BE_FALLING;
        Set_schit(pEm, 1);

        pEm->Spd_x = 783;
        Add_speedXZ(pEm, 0);
        pEm->Cdir_z -= 0x400;
        SET_MOVE(pEm, 8, 0, 0);
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
    }
}

static VOID Em3a_Mv_wall10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!pEm->Routine_3)
    {
        pEm->Routine_3 = 1;
        pEm->Timer0 = (SCHAR)wall_time_tbl[Rnd() & 7] + 150;
        EF->Dmg_set = 0;
    }

    if (!--pEm->Timer0 || EF->Dmg_set)
    {
        *(SHORT*)&pEm->Routine_2 = 2;
    }

    Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
}

static VOID Em3a_Mv_wall20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register SHORT d0; // saved Cdir_z, zeroed around Add_speedXYZ so the wall tilt does not skew the move

    if (!pEm->Routine_3)
    {
        pEm->Routine_3 = 1;
        pEm->Spd_x = -70;
        pEm->Spd_y = 0;
        pEm->Timer0 = pEm->Cdir_y;
        *(SCHAR*)&pEm->Timer2 = (Rnd() & 1) ? 64 : -64;
        SET_MOVE(pEm, 4, 0, 15);
    }

    if (pEm->Cdir_z < 0)
    {
        pEm->Cdir_z += 0x80;
    }
    else
    {
        pEm->Cdir_z = 0;
        EF->On_wall = 0;
    }
    pEm->Cdir_y += (SCHAR)pEm->Timer2;

    if (pEm->Spd_y < 500)
    {
        pEm->Spd_y += 10;
    }

    d0 = pEm->Cdir_z;
    pEm->Cdir_z = 0;
    Add_speedXYZ(pEm, pEm->Timer0 - pEm->Cdir_y, 0);
    pEm->Cdir_z = d0;

    if (pEm->Pos_y + 783 >= pEm->Ground)
    {
        pEm->Pos_y = pEm->Ground - 783;
        EF->Jump_flg = 0;
        Snd_se_enem(7, pEm);
        if (pEm->Cdir_z >= 0)
        {
            if (pEm->Routine_0 == 1)
            {
                pEm->Routine_1 = 0;
                *(SHORT*)&pEm->Routine_2 = 0;
            }
            else
            {
                *(SHORT*)&pEm->Routine_2 = 2;
            }

            pEm->Be_flg &= ~EM_BE_FALLING;
            Set_schit(pEm, 0);
            EF->Wall_ok = 0;
            EF->Dmg_set = 0;
            pEm->Pos_y = pEm->Ground;
            SET_MOVE(pEm, 0, 0, 15);
        }
    }

    Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
    Em_seq_sound(pEm);
}

static VOID Em3a_Move_ikaku(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    SVECTOR Sv;     // smoke spawn position (enemy position)
    SVECTOR Sv2;    // smoke offset from the enemy (random spread)
    MATRIX M;       // unused; reserves a stack slot

    switch (pEm->Routine_2)
    {
    case 0:
        pEm->Routine_2 = 1;

        pEm->Spd_y = 0;
        EF->Jump_flg = 1;
        pEm->Timer1 = 6;
        pEm->Timer2 = 15;
        pEm->Timer3 = -8;
        SET_MOVE(pEm, 4, 0, 15);

        pEm->Cdir_x = 0;
        Set_under_smoke(pEm);

    case 1:
        if (!pEm->Routine_3)
        {
            pEm->Pos_y -= 111;
            if (pEm->Pos_y <= pEm->Ground - 783)
            {
                pEm->Routine_3 = 1;
            }
        }
        else
        {
            pEm->Pos_y += pEm->Timer3;
            if ((SCHAR)pEm->Timer2 == 15 || (SCHAR)pEm->Timer2 == 7)
            {
                Snd_se_enem(5, pEm);
            }
            if (!--*(SCHAR*)&pEm->Timer2)
            {
                pEm->Timer2 = 15;
                pEm->Timer3 *= -1;
                if (!--pEm->Timer1)
                {
                    pEm->Routine_2 = 2;
                    SET_MOVE(pEm, 0, 0, 15);
                }
            }
        }
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));

        if (pEm->Timer1 < 6)
        {
            Sv.vx = pEm->Pos_x;
            Sv.vy = pEm->Pos_y;
            Sv.vz = pEm->Pos_z;
            Sv2.vx = 0x400 - (Rnd() << 4);
            // this offset includes Ground, and Set_smoke then adds it to Sv (the enemy position)
            Sv2.vy = pEm->Ground - 50 - (Rnd() & 0x1F) * 8;
            Sv2.vz = (Rnd() << 4) - 0x600;
            Set_smoke(pEm, 5, &Sv, &Sv2);
        }
        break;

    case 2:
        if (pEm->Pos_y < pEm->Ground)
        {
            pEm->Pos_y += 111;
        }

        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100)))
        {
            pEm->Pos_y = pEm->Ground;
            EF->Jump_flg = 0;
            pEm->Routine_1 = 1;
            *(SHORT*)&pEm->Routine_2 = 0;
        }
    }
}

static VOID Em3a_Move_walk2(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PLAYER_WORK* pTg;  // main player (this routine always chases G.Player)
    register EM3A_FREE* pFp;    // local alias for this enemy's EM3A_FREE work area
    register LONG dist;     // distance to the current target (sub-player when Target_pl is set)
    register SHORT dir;     // signed turn step toward Dest_x/Dest_z

    pFp = (EM3A_FREE*)ENEMY_FREE(pEm);
    pTg = &G.Player;
    dist = pFp->Target_pl ? (pEm->L_spl & 0x3FFFFFFF) : pEm->L_pl;

    dir = Goto00_ck(pEm, pEm->Dest_x, pEm->Dest_z, (SCHAR)pFp->Turn_rate);

    switch (pEm->Routine_2)
    {
    case 0:
        pEm->Routine_2 = 1;
        SET_MOVE(pEm, 3, 0, 15);
        pEm->Spd_x = 75;
        pEm->Timer0 = dist / 75;
        pEm->Timer1 = (Rnd() & 0xF) + 31;
        pFp->Turn_rate = 24;
        pEm->Spd_y = pEm->Spd_z = 0;
        pEm->Cdir_x = 0;

    case 1:
        Root_ck(pEm, &pTg->Pos_x, 0, 0);
        pEm->Cdir_y += dir;
        pEm->Cdir_x = body_rot_tbl[(pEm->Timer0 >> 1) & 7];

        pEm->Spd_x = 75;
        if (!(*pEm->pNow_seq & 0x10000))
        {
            pEm->Spd_x = 37;
        }

        Add_speedXZ(pEm, 0);

        if (!--pEm->Timer1)
        {
            *(SHORT*)&pEm->Routine_2 = 2;
            pEm->Timer1 = (Rnd() & 0x1F) + 15;
            pEm->Cdir_x = 0;
            SET_MOVE(pEm, 0, 0, 15);
        }

        if (!--pEm->Timer0)
        {
            pEm->Routine_1 = 4;
            *(SHORT*)&pEm->Routine_2 = 0;
        }
        break;

    case 2:
        if (!--pEm->Timer1 || dist < 3000)
        {
            *(SHORT*)&pEm->Routine_2 = 1;
            pEm->Timer1 = (Rnd() & 0x1F) + 15;
            SET_MOVE(pEm, 3, 0, 15);
        }
    }

    if (!pFp->No_catch && !(G.Room_enemy_flg & 0x20))
    {
        if (Touch_ck_main(pEm, 0, 0x73A, 0x180))
        {
            pEm->Damage_cnt |= 0x80;
            pTg->Damage_cnt |= 0x80;
            pEm->Routine_1 = 3;
            *(SHORT*)&pEm->Routine_2 = 0;
            G.Room_enemy_flg |= 0x20;
        }
    }

    Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
    Em_seq_sound(pEm);
}

static VOID Em3a_Move_wallset(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    move_wallset_tbl[pEm->Routine_2](pEm, Kan, Seq);
}

static VOID Em3a_Mv_wallset00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    *(SHORT*)&pEm->Routine_2 = 1;

    pEm->Cdir_x = 0;

    pEm->Be_flg |= EM_BE_FALLING;
    Set_schit(pEm, 1);

    pEm->Spd_x = 783;
    pEm->Spd_z = 0;
    Add_speedXZ(pEm, 0);
    pEm->Cdir_z = -0x400;
    SET_MOVE(pEm, 8, 0, 0);
    Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
}

static VOID Em3a_Mv_wallset10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!pEm->Routine_3)
    {
        pEm->Routine_3 = 1;
        EF->Dmg_set = 0;
    }

    if (pEm->Sce_free0 || EF->Dmg_set)
    {
        *(SHORT*)&pEm->Routine_2 = 2;
    }

    Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
}

static VOID Em3a_Move_newfly(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    move_newfly_tbl[pEm->Routine_2](pEm, Kan, Seq);

    Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x200));
    Em_seq_sound(pEm);
}

static VOID Em3a_Mv_newfly10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PLAYER_WORK* pTg;  // current target: sub-player when Target_pl is set, else the main player

    pTg = EF->Target_pl ? (PLAYER_WORK*)G.pEnemy[1] : &G.Player;

    if (!pEm->Timer3 && EF->Atck_ok)
    {
        pEm->Cdir_y += Goto00_ck(pEm, pTg->Pos_x, pTg->Pos_z, 4);
        if ((pEm->Timer3 = Bodyatck_ck(pEm)))
        {
            pEm->Cdir_y += (Rnd() & 1) ? 0x80 : -0x80;
        }
    }

    pEm->Spd_y += pEm->Timer0;
    Add_speedXYZ(pEm, 0, 0);

    switch (pEm->Routine_3)
    {
    case 0:
        if (pEm->Spd_y >= 0)
        {
            pEm->Routine_3 = 1;
            EF->Em_keep = (pEm->Pos_y - pEm->Ground) >> 1;
        }
        break;

    case 1:
        // Em_keep is half of (Pos_y - Ground) at the apex, compared here with the absolute Pos_y
        if (pEm->Pos_y >= EF->Em_keep)
        {
            pEm->Routine_3 = 2;
            pEm->Timer0 = -pEm->Timer0;
        }
        break;

    case 2:
        if (pEm->Pos_y + 195 >= pEm->Ground)
        {
            *(SHORT*)&pEm->Routine_2 = 2;
            return;
        }
        if (pEm->Spd_y <= pEm->Timer0)
        {
            pEm->Routine_3 = 3;
            pEm->Spd_y = __builtin_abs(pEm->Timer0);
            pEm->Timer0 = 0;
        }
        break;

    case 3:
        if (pEm->Pos_y + 195 >= pEm->Ground)
        {
            *(SHORT*)&pEm->Routine_2 = 2;
            return;
        }
    }

    if (__builtin_abs(pEm->Spd_y) < pEm->Timer0 * 2 && pEm->Routine_3 < 2)
    {
        if (EF->Wall_ok)
        {
            if (pEm->Sca_info & 1)
            {
                pEm->Routine_1 = 7;
                *(SHORT*)&pEm->Routine_2 = 0;
            }
        }

        if (EF->Catch_ok)
        {
            if (Touch_ck_main(pEm, 0, 0x73A, 0x180))
            {
                pEm->Damage_cnt |= 0x80;
                pTg->Damage_cnt |= 0x80;
                pEm->Routine_1 = 3;
                *(SHORT*)&pEm->Routine_2 = 0;
            }
        }
    }
}

static VOID Em3a_Mv_newfly30(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_3)
    {
    case 0:
        pEm->Routine_3 = 1;

        pEm->Timer0 = 15;
        SET_MOVE(pEm, 3, 0, 7);
        pEm->Spd_z = 0;
        if (__builtin_abs(pEm->Pos_x - EF->Posx_stk) < 800 && __builtin_abs(pEm->Pos_z - EF->Posz_stk) < 800)
        {
            if (++EF->Stuck_cnt >= 3)
            {
                *(LONG*)&pEm->Routine_0 = 0xC01;
                return;
            }
        }
        else
        {
            EF->Stuck_cnt = 0;
        }

    case 1:
        pEm->Spd_x = 75;
        if (!(*pEm->pNow_seq & 0x10000))
        {
            pEm->Spd_x = 37;
        }

        Add_speedXZ(pEm, 0);
        if (!--pEm->Timer0 || (pEm->Sca_info & 1))
        {
            pEm->Routine_3 = 2;
            SET_MOVE(pEm, 0, 0, 7);
            pEm->Timer0 = (Rnd() & 0xF) + 15;
        }
        Em_seq_sound(pEm);
        break;

    case 2:
        if (!--pEm->Timer0)
        {
            *(LONG*)&pEm->Routine_0 = 0x101;
            if (G.Player.Life < 0)
            {
                *(LONG*)&pEm->Routine_0 = 0x901;
            }
        }
    }

    Ck_esc_set(pEm);
}

static VOID Em3a_Move_walk3(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register EM3A_FREE* pFp;    // local alias for this enemy's EM3A_FREE work area
    register LONG dist; // distance to the current target (sub-player when Target_pl is set)

    pFp = (EM3A_FREE*)ENEMY_FREE(pEm);
    dist = pFp->Target_pl ? (pEm->L_spl & 0x3FFFFFFF) : pEm->L_pl;

    if (!pEm->Routine_2)
    {
        pEm->Routine_2 = 1;
        SET_MOVE(pEm, 2, 0, 15);
        pEm->Spd_x = 50;
        pEm->Timer0 = 450;
        pFp->Turn_rate = 16;
        pEm->Spd_y = pEm->Spd_z = 0;
        pEm->Cdir_x = 0;
        pFp->Stuck_cnt = 0;
    }

    Em3a_steer_update(pEm, Kan, Seq);

    if (!--pEm->Timer0 || dist < 1700)
    {
        pEm->Routine_1 = 1;
        *(SHORT*)&pEm->Routine_2 = 0;
    }

    Ck_esc_set(pEm);

    Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
    Em_seq_sound(pEm);
}

static VOID Em3a_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    pEm->Cdir_x = 0;

    em3a_dmg_tbl[pEm->Routine_1 - 1](pEm, Kan, Seq);
}

static VOID Em3a_dmg_nml(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register EM3A_FREE* pFp;    // local alias for this enemy's EM3A_FREE work area

    pFp = (EM3A_FREE*)ENEMY_FREE(pEm);

    if (dieblood_ofs_tbl[pEm->Routine_1 - 1] && !EF->On_wall)
    {
        Set_fire(pEm, dieblood_type_tbl[pEm->Routine_1 - 1], dieblood_ofs_tbl[pEm->Routine_1 - 1]);
    }
    else
    {
        Set_blood(pEm, 0, dieblood_type_tbl[pEm->Routine_1 - 1]);
    }

    if (!pFp->No_snd)
    {
        Snd_se_enem(3, pEm);
    }

    pFp->No_snd = 0;
    Esc_dmg_ck(pEm);
    EF->Old_dmg = pEm->Routine_1;

    *(LONG*)&pEm->Routine_0 = (pFp->Rno3_stk << 24) + ((pFp->Rno2_stk << 16) + (pFp->Rno1_stk << 8) + 1);
    pEm->Spd_x = pFp->Spdx_stk;
    pEm->Spd_y = pFp->Spdy_stk;
    pEm->Spd_z = pFp->Spdz_stk;

    Em3a_move_tbl[pEm->Routine_1](pEm, Kan, Seq);

    pFp->Rno1_stk = pEm->Routine_1;
    pFp->Rno2_stk = pEm->Routine_2;
    pFp->Rno3_stk = pEm->Routine_3;
    pFp->Spdx_stk = pEm->Spd_x;
    pFp->Spdy_stk = pEm->Spd_y;
    pFp->Spdz_stk = pEm->Spd_z;
}

static VOID Esc_dmg_ck(ENEMY_WORK* pEm)
{
    register ULONG max; // full life for the current difficulty (100 easy, 150 normal)

    if (EF->On_wall)
    {
        EF->Dmg_set = 1;
    }

    max = (G.System_flg & SYS_EASY_MODE) ? 100 : 150;

    if (EF->Esc_limit && !EF->Dmg_set && (EF->Wing_flg & 1))
    {
        if (pEm->Life < (EF->Esc_limit * max) / 3)
        {
            EF->Dmg_set = 1;
            EF->Esc_limit--;
        }
    }
}

static VOID Em3a_dmg_ftl(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    dmg_ftl_tbl[pEm->Routine_2](pEm, Kan, Seq);

    if (pEm->Routine_2)
    {
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
    }

    EF->Spdx_stk = pEm->Spd_x;
    EF->Spdy_stk = pEm->Spd_y;
    EF->Spdz_stk = pEm->Spd_z;
}

static VOID Em3a_dmg_ftl00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Snd_se_enem(3, pEm);
    EF->Stuck_cnt = 0;

    if (!EF->Jump_flg)
    {
        EF->Wroutine_0 = 0;
        EF->Wroutine_1 = 0;
        SET_MOVE(pEm, 3, 0, 0);
        EF->Wing_flg |= 0x80;
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
        *(LONG*)&pEm->Routine_0 = 1;
        EF->Wait_short = 1;
        EF->No_catch = 0;
        EF->Rno1_stk = pEm->Routine_1;
        EF->Rno2_stk = pEm->Routine_2;
        EF->Rno3_stk = pEm->Routine_3;
    }
    else if (EF->On_wall)
    {
        Em3a_dmg_nml(pEm, Kan, Seq);
    }
    else
    {
        pEm->Routine_2 = 1;
        if (!EF->No_snd)
        {
            Snd_se_enem(3, pEm);
        }

        EF->No_snd = 0;
        Set_blood(pEm, 0, dieblood_type_tbl[pEm->Routine_1 - 1]);

        Dmg_ftl00_0(pEm, Kan, Seq);
    }
}

static VOID Dmg_ftl00_0(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PLAYER_WORK* pTg;  // current target: sub-player when Target_pl is set, else the main player

    pTg = EF->Target_pl ? (PLAYER_WORK*)G.pEnemy[1] : &G.Player;

    pEm->Spd_x = 0;
    pEm->Spd_y = EF->Spdy_stk;
    pEm->Spd_z = EF->Spdz_stk;
    if (pEm->Spd_y < 0)
    {
        pEm->Spd_y = 40;
    }

    pEm->Timer0 = 40;
    Goto00(pEm, pTg->Pos_x, pTg->Pos_z, -0x100);

    EF->Atck_ok = 0;
    EF->Catch_ok = 0;
    EF->Wall_ok = 0;

    Esc_dmg_ck(pEm);
    EF->Old_dmg = pEm->Routine_1;

    if (pEm->Move_no != 4)
    {
        SET_MOVE(pEm, 4, 0, 15);
    }

    Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
    EF->No_snd = 0;
}

static VOID Em3a_dmg_combo(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Set_blood(pEm, (Rnd() + 1) & 1, 0);
    Em3a_dmg_nml(pEm, Kan, Seq);
}

static VOID Em3a_dmg_gnml(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!pEm->Routine_2)
    {
        Set_blood(pEm, 0, 7);
        Em3a_dmg_ftl00(pEm, Kan, Seq);
    }
    else
    {
        dmg_ftl_tbl[pEm->Routine_2](pEm, Kan, Seq);
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
    }
}

static VOID Em3a_dmg_fire(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    dmg_fire_tbl[pEm->Routine_2](pEm, Kan, Seq);

    if (pEm->Routine_2 != 3)
    {
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
    }

    EF->Spdx_stk = pEm->Spd_x;
    EF->Spdy_stk = pEm->Spd_y;
    EF->Spdz_stk = pEm->Spd_z;
}

static VOID Em3a_dmg_fire00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register ULONG i;
    register PARTS_W* pP_ptr;   // body-part work entry being edited

    Snd_se_enem(3, pEm);
    EF->Old_dmg = pEm->Routine_1;

    if (!(EF->Wing_flg & 1))
    {
        pEm->Routine_1 = ITEM_07;
        Set_blood(pEm, 0, 3);
    }
    else
    {
        pEm->Damage_cnt |= 0x80;

        if ((SCHAR)(EF->Burn_cnt -= 15) < 0)
        {
            EF->Burn_cnt = 0;
        }

        // reached only with Burn_cnt 0, so the colour is always wing_rgb_tbl[0]
        if (!*(SCHAR*)&EF->Burn_cnt)
        {
            for (i = 3; i < 7; i++)
            {
                pP_ptr = pEm->pSin_parts_ptr + i;
                pP_ptr->Poly_rgb = wing_rgb_tbl[(SCHAR)EF->Burn_cnt / 10];
            }
        }

        if (!EF->Jump_flg)
        {
            *(SHORT*)&pEm->Routine_2 = 2;
        }
        else if (EF->On_wall)
        {
            *(SHORT*)&pEm->Routine_2 = 3;
        }
        else
        {
            *(SHORT*)&pEm->Routine_2 = 1;

            Dmg_ftl00_0(pEm, Kan, Seq);
        }
    }
}

static VOID Em3a_dmg_fire10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Em3a_Mv_fly10(pEm, Kan, Seq);
    Set_fire(pEm, 3, Rnd() & 7);
}

static VOID Em3a_dmg_fire20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register ULONG i;
    register PARTS_W* pP_ptr;   // current body-part work entry (or the hidden source part 13-16)
    register PARTS_W* pQ_ptr;   // wing part (3-6) receiving the model data of the hidden source part
    register EM3A_FREE* pFp;    // local alias for this enemy's EM3A_FREE work area

    pFp = (EM3A_FREE*)ENEMY_FREE(pEm);

    switch (pEm->Routine_3)
    {
    case 0:
        pEm->Routine_3 = 1;
        SET_MOVE(pEm, 0, 0, 0);

        pEm->Pos_y = pEm->Ground;

        EF->Wroutine_0 = 1;
        EF->Wroutine_1 = 0;
        EF->Wing_flg |= 0x80;

        if (!*(SCHAR*)&EF->Burn_cnt)
        {
            for (i = 3; i < 7; i++)
            {
                pP_ptr = pEm->pSin_parts_ptr + i;
                pP_ptr->Be_flg |= EM3A_PARTS_BE_SIZE_SCALE;
                pP_ptr->Size_x = pP_ptr->Size_y = pP_ptr->Size_z = 0xFFF;
            }
            pFp->Fire_cnt = 32;
        }

    case 1:
        for (i = 3; i < 7; i++)
        {
            pP_ptr = pEm->pSin_parts_ptr + i;
            pP_ptr->Size_x -= 0x80;
            pP_ptr->Size_y -= 0x80;
            pP_ptr->Size_z -= 0x80;
        }

        if (pP_ptr->Size_x <= 0x400)
        {
            pEm->Routine_3 = 2;
        }

        break;

    case 2:
        if (!*(SCHAR*)&EF->Burn_cnt)
        {
            pP_ptr = pEm->pSin_parts_ptr + 13;  // source = parts 13-16
            pQ_ptr = pEm->pSin_parts_ptr + 3;
            for (i = 0; i < 4; i++, pP_ptr++, pQ_ptr++)
            {
                pQ_ptr->Be_flg &= ~EM3A_PARTS_BE_SIZE_SCALE;
                pQ_ptr->pTmd = pP_ptr->pTmd;
                pQ_ptr->pTmd2 = pP_ptr->pTmd2;
                pQ_ptr->pPacket = pP_ptr->pPacket;
                pQ_ptr->pPacket2 = pP_ptr->pPacket2;
                pQ_ptr->Poly_rgb = pP_ptr->Poly_rgb;
            }
            EF->Wing_flg = 0;
        }
        else
        {
            EF->Fire_cnt = 16;
        }

        EF->Wing_flg &= 0x7F;
        pEm->Damage_cnt &= 0x7F;
        *(LONG*)&pEm->Routine_0 = 0x101;
        pFp->Rno1_stk = pEm->Routine_1;
        pFp->Rno2_stk = pEm->Routine_2;
        pFp->Rno3_stk = pEm->Routine_3;
    }
}

static VOID Em3a_dmg_fire30(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Em3a_Mv_wall20(pEm, Kan, Seq);
    Set_fire(pEm, 3, Rnd() & 7);
}

static VOID Em3a_dmg_H2SO4(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!pEm->Routine_2)
    {
        Set_fire(pEm, 8, Rnd() & 3);
        Set_fire(pEm, 8, (Rnd() & 3) | 4);
        Em3a_dmg_ftl00(pEm, Kan, Seq);
    }
    else
    {
        dmg_ftl_tbl[pEm->Routine_2](pEm, Kan, Seq);
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
    }
}

static VOID Em3a_dmg_spark(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!pEm->Routine_2)
    {
        Em3a_dmg_ftl00(pEm, Kan, Seq);
        EF->Biri_cnt = 20;
    }
    else
    {
        dmg_ftl_tbl[pEm->Routine_2](pEm, Kan, Seq);
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
    }
}

static VOID Em3a_dmg_fire2(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    dmg_fire2_tbl[pEm->Routine_2](pEm, Kan, Seq);

    if (pEm->Routine_2 != 3)
    {
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
    }

    EF->Spdx_stk = pEm->Spd_x;
    EF->Spdy_stk = pEm->Spd_y;
    EF->Spdz_stk = pEm->Spd_z;
}

static VOID Em3a_dmg_fire200(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register ULONG i;
    register PARTS_W* pP_ptr;   // body-part work entry being edited

    if (pEm->Routine_1 == EF->Old_dmg)
    {
        EF->No_snd = 1;
    }

    if ((SCHAR)(EF->Burn_cnt -= 6) < 0)
    {
        EF->Burn_cnt = 0;
    }

    if (!(EF->Wing_flg & 1) || *(SCHAR*)&EF->Burn_cnt)
    {
        if (!EF->No_fire)
        {
            Set_fire(pEm, 3, Rnd() & 7);
            EF->No_fire = 15;
        }
        Em3a_dmg_nml(pEm, Kan, Seq);
    }
    else
    {
        pEm->Damage_cnt |= 0x80;
        EF->Old_dmg = pEm->Routine_1;

        if (!*(SCHAR*)&EF->Burn_cnt)
        {
            for (i = 3; i < 7; i++)
            {
                pP_ptr = pEm->pSin_parts_ptr + i;
                pP_ptr->Poly_rgb = wing_rgb_tbl[(SCHAR)EF->Burn_cnt / 10];
            }
        }

        if (!EF->No_snd)
        {
            Snd_se_enem(3, pEm);
        }

        EF->No_snd = 0;
        if (!EF->Jump_flg)
        {
            *(SHORT*)&pEm->Routine_2 = 2;
        }
        else if (EF->On_wall)
        {
            *(SHORT*)&pEm->Routine_2 = 3;
        }
        else
        {
            *(SHORT*)&pEm->Routine_2 = 1;

            Dmg_ftl00_0(pEm, Kan, Seq);
        }
    }
}

static VOID Em3a_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    pEm->Cdir_x = 0;

    em3a_die_tbl[pEm->Routine_1 - 1](pEm, Kan, Seq);

    Em_dead_flg_on(pEm);
}

static VOID Em3a_Die_nml(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    die_nml_tbl[pEm->Routine_2](pEm, Kan, Seq);
}

static VOID Em3a_Die_nml00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Set_blood(pEm, 0, dieblood_type_tbl[pEm->Routine_1 - 1]);
    Snd_se_enem(6, pEm);

    if (!EF->Jump_flg)
    {
        *(SHORT*)&pEm->Routine_2 = 2;
        Em3a_Die_nml20(pEm, Kan, Seq);
    }
    else
    {
        if (EF->On_wall)
        {
            pEm->Cdir_z = 0;
            Set_schit(pEm, 0);
        }

        *(SHORT*)&pEm->Routine_2 = 1;

        Dmg_ftl00_0(pEm, Kan, Seq);
    }
}

static VOID Em3a_Die_nml10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Em3a_Mv_fly10(pEm, Kan, Seq);
    Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
}

static VOID Em3a_Die_nml20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!pEm->Routine_3)
    {
        pEm->Routine_3 = 1;
        pEm->Pos_y = pEm->Ground;
        SET_MOVE(pEm, 7, 0, 15);
    }

    if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100)))
    {
        *(LONG*)&pEm->Routine_0 = 7;
    }
}

static VOID Em3a_Die_gnml(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;   // body-part work entry being edited
    register ULONG i;
    register ULONG Dmg; // damage type that killed it (Routine_1, die table index + 1)

    Dmg = pEm->Routine_1;

    if (!pEm->Routine_2)
    {
        if (Dmg == ITEM_09)
        {
            Set_blood(pEm, 0, 4);
        }

        Set_blood(pEm, 2, 1);
        if (pEm->Damage_no < 3 || Dmg != ITEM_09)
        {
            if (Dmg == ITEM_09 || Dmg == ITEM_17 || Dmg == ITEM_19)
            {
                for (i = 0; i < 13; i++)
                {
                    pP_ptr = pEm->pSin_parts_ptr + i;
                    pP_ptr->Poly_rgb = 0x502040;
                }
                Set_blood(pEm, 0, 13);
            }

            pP_ptr = pEm->pSin_parts_ptr + 2;
            pP_ptr->Be_flg |= 0x44A;
            pP_ptr->Free[0] = pEm->Cdir_y;
            pP_ptr->Free[4] = 0;
            pP_ptr->Free[2] = -30;
            pP_ptr->Free[1] = -20;
            pP_ptr->Free[3] = 2;
            pP_ptr->Free[6] = -5;
            pP_ptr->Poly_rgb = 0x101010;
            pP_ptr->Size_x = 0xC00;
            pP_ptr->Size_y = 0xC00;
            pP_ptr->Size_z = 0xC00;

            for (i = 14; i < 18; i++)
            {
                Set_fire(pEm, 1, i);
                Set_fire(pEm, 12, i);
            }
        }
        Em3a_Die_nml00(pEm, Kan, Seq);
    }
    else
    {
        die_nml_tbl[pEm->Routine_2](pEm, Kan, Seq);
    }
}

static VOID Em3a_Die_fire(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    die_fire_tbl[pEm->Routine_2](pEm, Kan, Seq);
}

static VOID Em3a_Die_fire00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;   // body-part work entry being edited
    register ULONG i;

    if (EF->Wing_flg & 1)
    {
        for (i = 0; i < 4; i++)
        {
            Set_fire(pEm, 4, Rnd() & 7);
            Set_fire(pEm, 3, Rnd() & 7);
        }
    }

    for (i = 0; i < 4; i++)
    {
        Set_fire(pEm, 4, i + 12);
    }

    for (i = 0; i < 13; i++)
    {
        pP_ptr = pEm->pSin_parts_ptr + i;
        pP_ptr->Poly_rgb = 0x3F3F3F;
    }

    Em3a_Die_nml00(pEm, Kan, Seq);
}

static VOID Em3a_Die_H2SO4(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;   // body-part work entry being edited
    register ULONG i;

    if (!pEm->Routine_2)
    {
        Set_fire(pEm, 8, Rnd() & 3);
        Set_fire(pEm, 8, (Rnd() & 3) | 4);
        Set_fire(pEm, 9, Rnd() & 3);
        Set_fire(pEm, 9, (Rnd() & 3) | 4);

        for (i = 0; i < 13; i++)
        {
            pP_ptr = pEm->pSin_parts_ptr + i;
            pP_ptr->Be_flg |= EM3A_PARTS_BE_SIZE_SCALE;
            pP_ptr->Poly_rgb = 0x301040;
            pP_ptr->Size_x = 0x1000;
            pP_ptr->Size_y = 0x1000;
            pP_ptr->Size_z = 0x1000;
        }

        pP_ptr = pEm->pSin_parts_ptr + 1;
        pP_ptr->Be_flg |= EM3A_PARTS_BE_RYU;
        pP_ptr->Free[0] = 0;
        pP_ptr->Free[1] = 0;
        pP_ptr->Free[3] = 30;
        ((UCHAR*)pP_ptr->Free)[4] = 30; // byte view of Free[2]
        ((UCHAR*)pP_ptr->Free)[5] = 30;

        Em3a_Die_nml00(pEm, Kan, Seq);
    }
    else
    {
        die_nml_tbl[pEm->Routine_2](pEm, Kan, Seq);
    }

    if (EF->Wing_flg)
    {
        for (i = 3; i < 7; i++)
        {
            pP_ptr = pEm->pSin_parts_ptr + i;
            if (pP_ptr->Size_x > 0xC00)
            {
                pP_ptr->Size_x -= 0x40;
                pP_ptr->Size_y -= 0x40;
                pP_ptr->Size_z -= 0x40;
            }
        }
    }
}

static VOID Em3a_Die_spark(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;   // body-part work entry being edited
    register ULONG i;

    if (!pEm->Routine_2)
    {
        Set_blood(pEm, 2, 11);
        EF->Biri_cnt = 45;
        for (i = 0; i < 13; i++)
        {
            pP_ptr = pEm->pSin_parts_ptr + i;
            pP_ptr->Poly_rgb = 0x3F3F4F;
        }
        Em3a_Die_nml00(pEm, Kan, Seq);
    }
    else
    {
        die_nml_tbl[pEm->Routine_2](pEm, Kan, Seq);
    }
}

static VOID Em3a_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
}

static VOID Em3a_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!pEm->Routine_1)
    {
        pEm->Routine_1 = 1;
        pEm->Be_flg |= (EM_BE_DYING | EM_BE_OBJ_INTERACT);
        G.Room_enemy_flg &= ~0x20;
    }
    Em3a_kage_move(pEm);
}

static VOID Em3a_kage_move(ENEMY_WORK* pEm)
{
    register KAGE_WORK* pKage;  // local alias for the enemy's shadow work

    pKage = (KAGE_WORK*)pEm->pKage_work;

    switch (EF->Kage_routine)
    {
    case 0:
        EF->Kage_routine = 1;
        *(LONG*)&pKage->Prim[0].r0 &= 0xFF000000;
        *(LONG*)&pKage->Prim[0].r0 |= 0xAF4FAF;
        *(LONG*)&pKage->Prim[1].r0 &= 0xFF000000;
        *(LONG*)&pKage->Prim[1].r0 |= 0xAF4FAF;
        pEm->Timer3 = 90;

    case 1:
        pKage->Half_x += 10;
        pKage->Half_z += 14;
        if (!--pEm->Timer3)
        {
            EF->Kage_routine = 2;
        }
        break;

    case 2: // empty case; the dispatch tree tests a third case value
        break;
    }
}

VOID PLDAMAGE_EM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_1)
    {
    case 0:
        pEm->Routine_1 = 1;
        SET_MOVE(pEm, 1, 0, 15);
        pEm->Neck_flg |= NECK_FLG_DISABLE;
        Pad_vib_set0(10, 0);        // Dual Shock vibration
        Pad_vib_set1(30, 150, 0);

    case 1:
        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100)))
        {
            pEm->Routine_1 = 2;
            SET_MOVE(pEm, 2, 0, 15);
        }
        break;

    case 2:
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
        if (!(Rnd() & 7))
        {
            Set_blood(pEm, dmg_parts_rnd[Rnd() & 3], 2);
            Pad_vib_set0((Rnd() & 3) + 3, Rnd() & 3);       // Dual Shock vibration
            Pad_vib_set1((Rnd() & 3) + 2, 250, Rnd() & 3);
            Pad_vib_set0((Rnd() & 3) + 3, (Rnd() & 3) + 3);
            Pad_vib_set1((Rnd() & 3) + 2, 250, (Rnd() & 3) + 3);
        }
        break;

    case 3:
        pEm->Routine_1 = 4;
        SET_MOVE(pEm, 3, 0, 15);
        Pad_vib_set1(3, 120, 0);        // Dual Shock vibration
        ((CODE_PTR)Pad_vib_set1)(10, 120, 0, 3);    // calls the unprototyped Pad_vib_set1 with a 4th argument

    case 4:
        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100)))
        {
            pEm->Neck_flg &= ~NECK_FLG_DISABLE;
            pEm->Damage_cnt &= 0x7F;
            pEm->Be_flg &= ~(EM_BE_DYING | EM_BE_OBJ_INTERACT);

            *(LONG*)&pEm->Routine_0 = 1;
        }
    }

    if (pEm->Routine_2)
    {
        pEm->Routine_2 = 0;
        Snd_se_stad(SOUND_CORE_PL2, &pEm->Pos_x);
    }
}

static VOID Wing_set(ENEMY_WORK* pEm, ULONG No, SHORT Rx, SHORT Ry)
{
    register PARTS_W* pP_ptr;   // body-part work entry being edited

    pP_ptr = pEm->pSin_parts_ptr + (No & 0x3F);
    if (!(No & 0x40))
    {
        pP_ptr->Cdir_x = -Rx;
        pP_ptr->Cdir_y = -Ry;
        RotMatrix(&pP_ptr->Cdir_x, pP_ptr->M);
    }

    pP_ptr += 2;

    if (!(No & 0x80))
    {
        pP_ptr->Cdir_x = Rx;
        pP_ptr->Cdir_y = Ry;
        RotMatrix(&pP_ptr->Cdir_x, pP_ptr->M);
    }
}

static VOID Em3a_Wing(ENEMY_WORK* pEm)
{
    register EM3A_FREE* pFp;    // local alias for this enemy's EM3A_FREE work area

    pFp = (EM3A_FREE*)ENEMY_FREE(pEm);

    if (pFp->Fire_cnt)
    {
        pFp->Fire_cnt--;
        if ((pFp->Wing_flg & 1) && (pFp->Fire_cnt & 1))
        {
            Set_fire(pEm, 3, Rnd() & 7);
        }
    }

    if (pFp->Wing_flg & 0x80)
    {
        wing_move_tbl[pFp->Wroutine_0](pEm, pFp);
    }
}

static VOID Em3a_Wing_dmg(ENEMY_WORK* pEm, EM3A_FREE* pFp)
{
    if (!pFp->Wroutine_1)
    {
        pFp->Wing_free = 12;
    }

    Wing_fast_main(pEm, pFp);

    if (!--*(SCHAR*)&pFp->Wing_free)
    {
        pFp->Wing_flg &= 0x7F;
    }

    Wing_set(pEm, 3, pFp->Fwing_ang, 0);
    Wing_set(pEm, 4, pFp->Bwing_ang, 0);
}

static VOID Em3a_Wing_cont(ENEMY_WORK* pEm, EM3A_FREE* pFp)
{
    Wing_fast_main(pEm, pFp);

    Wing_set(pEm, 3, pFp->Fwing_ang, 0);
    Wing_set(pEm, 4, pFp->Bwing_ang, 0);
}

static VOID Em3a_Wing_right(ENEMY_WORK* pEm, EM3A_FREE* pFp)
{
    if (!pFp->Wroutine_1)
    {
        pFp->Wing_free = 0;
    }

    Wing_fast_main(pEm, pFp);

    if (!*(SCHAR*)&pFp->Wing_free)
    {
        if (pFp->Wroutine_1 == 2)
        {
            pFp->Wing_free = 1;
        }
    }
    else if (pFp->Wroutine_1 == 1)
    {
        pFp->Wing_flg &= 0x7F;
    }

    Wing_set(pEm, 0x83, pFp->Fwing_ang, 0);
    Wing_set(pEm, 0x84, pFp->Bwing_ang, 0);
}

static VOID Wing_fast_main(ENEMY_WORK* pEm, EM3A_FREE* pFp)
{
    switch (pFp->Wroutine_1)
    {
    case 0:
        pFp->Wroutine_1 = 1;
        pFp->Bwing_ang = pFp->Fwing_ang = -0x100;

    case 1:
        pFp->Fwing_ang += 0x200;

        if (pFp->Fwing_ang >= 0x300)
        {
            pFp->Wroutine_1 = 2;

            pFp->Fwing_ang = 0x300;
            break;
        }
        break;
    case 2:
        pFp->Fwing_ang -= 0x200;

        if (pFp->Fwing_ang < -0xFF)
        {
            pFp->Wroutine_1 = 1;
            pFp->Fwing_ang = -0x100;
        }
    }

    pFp->Bwing_ang = pFp->Fwing_ang;
}

static ENEMY_WORK* Get_target_pl(ENEMY_WORK* pEm)
{
    register ENEMY_WORK* pTg;   // chosen target (main player, or sub-player when it is closer)

    pTg = (ENEMY_WORK*)&G.Player;
    EF->Target_pl = 0;

    if (G.Status_flg & STAT_SUB_PLAYER)
    {
        if ((pEm->L_spl & 0xC0000000) == 0x40000000 && (pEm->L_spl & 0x3FFFFFFF) < pEm->L_pl)
        {
            pTg = G.pEnemy[1];
            EF->Target_pl = 1;
        }
    }

    return pTg;
}

static ULONG Touch_ck_main(ENEMY_WORK* pEm, ULONG Pl, LONG Range, SHORT Dir)
{
    register PLAYER_WORK* pTg;  // player (Pl set: sub-player) being touch-tested
    register LONG dist;     // distance from the enemy to that player
    register LONG ck;       // Goto00_ck result: 0 when the enemy faces the player within Dir

    if (Pl)
    {
        pTg = (PLAYER_WORK*)G.pEnemy[1];
        dist = pEm->L_spl & 0x3FFFFFFF;
    }
    else
    {
        pTg = &G.Player;
        dist = pEm->L_pl;
    }

    ck = Goto00_ck(pEm, pTg->Pos_x, pTg->Pos_z, Dir);

    if (dist < Range && !ck && pTg->Life >= 0)
    {
        if (!(pTg->Damage_cnt & 0x80))
        {
            return 1;
        }
    }

    return 0;
}

static ULONG Bodyatck_ck(ENEMY_WORK* pEm)
{
    if (Touch_ck_main(pEm, 0, 0x73A, 0x180))
    {
        Snd_se_enem(4, pEm);
        if (Pl_life_down(EM3A_BODY_DAMAGE, 0) != 2)
        {
            Em3a_Pl_to_dmg(0, Cdir_ck(pEm, &G.Player));
            Pad_vib_set0(3, 0);     // Dual Shock vibration
            Pad_vib_set1(8, 250, 0);
            return 1;
        }

        Em3a_Pl_to_die(0);
        G.Player.Be_flg |= EM_BE_DYING;
        return 2;
    }

    if (G.Status_flg & STAT_SUB_PLAYER)
    {
        if (Touch_ck_main(pEm, 1, 0x73A, 0x180))
        {
            Snd_se_enem(4, pEm);
            if (Spl_life_down(EM3A_BODY_DAMAGE, 0) != 2)
            {
                Em3a_Pl_to_dmg(1, Cdir_ck(pEm, G.pEnemy[1]));
                return 1;
            }

            Em3a_Pl_to_die(1);
            return 2;
        }
    }

    return 0;
}

static VOID Em3a_Pl_to_dmg(ULONG pl, UCHAR dir)
{
    register PLAYER_WORK* pPl;  // player (pl set: sub-player) receiving the state change

    pPl = pl ? (PLAYER_WORK*)G.pEnemy[1] : &G.Player;

    pPl->Routine_0 = 2;
    pPl->Routine_1 = dir + 2;
    pPl->Routine_2 = 0;
    pPl->Routine_3 = 0;

    pPl->Damage_cnt |= 0x80;
}

static VOID Em3a_Pl_to_die(ULONG pl)
{
    register PLAYER_WORK* pPl;  // player (pl set: sub-player) receiving the state change

    pPl = pl ? (PLAYER_WORK*)G.pEnemy[1] : &G.Player;

    pPl->Routine_0 = 3;
    pPl->Routine_1 = 0;
    pPl->Routine_2 = 0;
    pPl->Routine_3 = 0;
}

static VOID Set_blood(ENEMY_WORK* pEm, UCHAR parts, UCHAR type)
{
    register PARTS_W* pP_ptr;   // body part the effect is attached to
    register ENEMY_WORK* pTg;   // alias of pEm kept in a second register
    register PLAYER_WORK* pPl;  // player the blood sprays toward (sub-player when Target_pl is set)
    SVECTOR Sv;                 // effect position (part world position, or zero for a part-attached effect)
    register LONG dir;          // direction from the enemy to the player
    register LONG Id;           // effect id (low 7 bits of the table Id)
    register BLOOD_PAL_TBL* tbl;   // blood_id_tbl row selected by type

    tbl = &blood_id_tbl[type];

    pTg = pEm;

    pPl = ((EM3A_FREE*)ENEMY_FREE(pTg))->Target_pl ? (PLAYER_WORK*)G.pEnemy[1] : &G.Player;
    dir = Direction_ck(pEm->Pos_x, pEm->Pos_z, pPl->Pos_x, pPl->Pos_z);

    pP_ptr = pTg->pSin_parts_ptr + parts;

    Id = tbl->Id & BLOOD_ID_MASK;

    if (!(tbl->Id & BLOOD_ID_ON_PART))
    {
        Sv.vx = pP_ptr->Workm.t[0];
        Sv.vy = pP_ptr->Workm.t[1];
        Sv.vz = pP_ptr->Workm.t[2];
        Esp_call(ESP_BIT(Id, tbl->Type + tbl->Pal, tbl->Zoom), dir, &GsIDMATRIX, &Sv);
    }
    else
    {
        Sv.vx = Sv.vy = Sv.vz = 0;
        Esp_call(ESP_BIT(Id, tbl->Type + tbl->Pal, tbl->Zoom), dir, &pP_ptr->Workm, &Sv);
    }
}

static VOID Set_fire(ENEMY_WORK* pEm, ULONG Type, ULONG Tbl)
{
    register SHORT* pTbl;       // cursor into the fire_ofs_tbl row (part, then x/y/z offsets)
    register BLOOD_PAL_TBL* pTbl2; // blood_id_tbl row selected by Type
    register PARTS_W* pP_ptr;   // body part the flame/smoke is attached to
    SVECTOR Sv;                 // effect position
    SVECTOR Sv2;                // smoke offset (only used for the ground-smoke variant)

    pTbl = &fire_ofs_tbl[Tbl * 4];

    pTbl2 = &blood_id_tbl[Type & EM3A_FIRE_ROW];

    pP_ptr = pEm->pSin_parts_ptr + *pTbl++;

    if (!(Type & EM3A_FIRE_GROUND))
    {
        Sv.vx = *pTbl++;
        Sv.vy = *pTbl++;
        Sv.vz = *pTbl++;
        Esp_call(ESP_BIT(pTbl2->Id & BLOOD_ID_MASK, pTbl2->Type + pTbl2->Pal, pTbl2->Zoom), pEm->Cdir_y, &pP_ptr->Workm, &Sv);
    }
    else
    {
        Sv.vx = pP_ptr->Workm.t[0];
        Sv.vy = pEm->Ground;
        Sv.vz = pP_ptr->Workm.t[2];
        Sv2.vx = pTbl[0];
        Sv2.vy = 0;
        Sv2.vz = pTbl[2];
        Set_smoke(pEm, Type & EM3A_FIRE_ROW, &Sv, &Sv2);
    }
}

static VOID Set_smoke(ENEMY_WORK* pEm, ULONG Type, SVECTOR* pBs, SVECTOR* pOf)
{
    register BLOOD_PAL_TBL* pTbl;  // blood_id_tbl row selected by Type
    SVECTOR Sv;     // rotated offset plus base position
    MATRIX M;       // enemy orientation used to rotate the offset

    pTbl = &blood_id_tbl[Type & EM3A_FIRE_ROW];

    RotMatrix(&pEm->Cdir_x, &M);
    ApplyMatrixSV(&M, pOf, &Sv);
    Sv.vx += pBs->vx;
    Sv.vy += pBs->vy;
    Sv.vz += pBs->vz;
    Esp_call(ESP_BIT(pTbl->Id & BLOOD_ID_MASK, pTbl->Type + pTbl->Pal, pTbl->Zoom), pEm->Cdir_y, &GsIDMATRIX, &Sv);
}

static VOID Set_schit(ENEMY_WORK* pEm, ULONG Type)
{
    if (!Type)
    {
        pEm->Atd[0].Ofs_y = -800;
        pEm->Atd[0].At_h = 1000;
        pEm->Atd[0].W = 800;
        pEm->Atd[0].D = 1400;
    }
    else
    {
        pEm->Atd[0].At_h = 2000;
        pEm->Atd[0].Ofs_y = 0;
        pEm->Atd[0].W = 4;
        pEm->Atd[0].D = 4;
    }
}
