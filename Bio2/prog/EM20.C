/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\EM20.C
 */

// ROOT_CK.H declares some functions for this file with an INT return type, which the matching build needs
#define ROOT_CK_TU_ALT_DECL
// declarations the matching build needs from the headers below (see the *_TU_* blocks in them)
#define EM_SUB_TU_RND_ALT_DECL
#define EM_SUB_TU_CDIR_CK_ALT_DECL
#include "EM20.H"
#include <LIBGS.H>
#include "EM_SUB.H"
#include "EM_SUB2.H"
#include "ESP.H"
#include "JOINT.H"
#include "MAIN.H"
#include "OBA.H"
#include "PAD.H"
#include "ROOM.H"
#include "ROOT_CK.H"
#include "SND.H"
#include "SPL_AUTO.H"
#include "DEF\FLAG.H"
#include "DEF\ITEM.H"

// Em20 life, normal difficulty
static USHORT Em20_life[16] =
{
    0x77,    // 0 //
    0x55,    // 1 //
    0x55,    // 2 //
    0x55,    // 3 //
    0x77,    // 4 //
    0x46,    // 5 //
    0x55,    // 6 //
    0x55,    // 7 //
    0x46,    // 8 //
    0x55,    // 9 //
    0x3B,    // 10 //
    0x46,    // 11 //
    0x3B,    // 12 //
    0x55,    // 13 //
    0x3B,    // 14 //
    0x46     // 15 //
};

// Em20 life, easy difficulty
static USHORT Em20_life_easy[16] =
{
    0x39,    // 0 //
    0x39,    // 1 //
    0x52,    // 2 //
    0x41,    // 3 //
    0x52,    // 4 //
    0x41,    // 5 //
    0x39,    // 6 //
    0x3B,    // 7 //
    0x41,    // 8 //
    0x39,    // 9 //
    0x1E,    // 10 //
    0x39,    // 11 //
    0x1E,    // 12 //
    0x39,    // 13 //
    0x1E,    // 14 //
    0x45     // 15 //
};

// no code in this file reads the Em23, Em2a or Em2b life values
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

// Em20_Init uses these instead of Em20_life/Em20_life_easy when G.System_flg & SYS_ALT_DATA_SET is set
static USHORT Em20_life_flg40[16] =
{
    0x81,    // 0 //
    0x5F,    // 1 //
    0x5F,    // 2 //
    0x5F,    // 3 //
    0x81,    // 4 //
    0x50,    // 5 //
    0x5F,    // 6 //
    0x5F,    // 7 //
    0x50,    // 8 //
    0x5F,    // 9 //
    0x45,    // 10 //
    0x50,    // 11 //
    0x45,    // 12 //
    0x5F,    // 13 //
    0x45,    // 14 //
    0x50     // 15 //
};

static USHORT Em20_life_easy_flg40[16] =
{
    0x43,    // 0 //
    0x43,    // 1 //
    0x5C,    // 2 //
    0x4B,    // 3 //
    0x5C,    // 4 //
    0x4B,    // 5 //
    0x43,    // 6 //
    0x45,    // 7 //
    0x4B,    // 8 //
    0x43,    // 9 //
    0x28,    // 10 //
    0x43,    // 11 //
    0x28,    // 12 //
    0x43,    // 13 //
    0x28,    // 14 //
    0x4F     // 15 //
};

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

// random counts and durations, indexed by Rnd() & 7:
// tbl00 for Blood and Fix_cnt, tbl01 for Timer0, tbl02 for Timer0 and No_atck
static UCHAR em20_time_tbl00[8] =
{
    7,     // 0 //
    31,    // 1 //
    15,    // 2 //
    15,    // 3 //
    15,    // 4 //
    15,    // 5 //
    7,     // 6 //
    31     // 7 //
};
static UCHAR em20_time_tbl01[8] =
{
    10,    // 0 //
    20,    // 1 //
    30,    // 2 //
    20,    // 3 //
    30,    // 4 //
    20,    // 5 //
    10,    // 6 //
    20     // 7 //
};
static UCHAR em20_time_tbl02[8] =
{
    15,    // 0 //
    30,    // 1 //
    45,    // 2 //
    60,    // 3 //
    60,    // 4 //
    45,    // 5 //
    30,    // 6 //
    15     // 7 //
};

// Routine_0 state dispatch table
static CODE_PTR Em20_routine_0[8] =
{
    &Em20_Init,        // 0 //
    &Em20_Move,        // 1 //
    &Em20_Damage,      // 2 //
    &Em20_Die,         // 3 //
    &Em20_Scenario,    // 4 //
    0,                 // 5 //
    0,                 // 6 //
    &Em20_Dead         // 7 //
};

// Routine_1 value by Type & 0x7F, used by Em20_Init
static UCHAR em20_routine_tbl[12] =
{
    0,     // 0 // TYPE_DOG_WALK
    1,     // 1 // TYPE_DOG_YORI
    2,     // 2 // TYPE_DOG_RUN
    4,     // 3 // TYPE_DOG_SLEEP (low code)
    10,    // 4 //
    12,    // 5 // TYPE_DOG_EAT
    14,    // 6 //
    13,    // 7 // TYPE_DOG_HOUSE
    15,    // 8 //
    0,     // 9 //
    0,     // 10 //
    0      // 11 //
};

// Routine_1 movement dispatch table
static CODE_PTR em20_move_tbl[17] =
{
    &Em20_Move_walk,         // 0 //
    &Em20_Move_yori,         // 1 //
    &Em20_Move_run,          // 2 //
    &Em20_Move_atck,         // 3 //
    &Em20_Move_sleep,        // 4 //
    &Em20_Move_ikaku,        // 5 //
    &Em20_Move_back,         // 6 //
    &Em20_Move_critical,     // 7 //
    &Em20_Move_escape,       // 8 //
    &Em20_Move_floorout,     // 9 //
    &Em20_Move_walk2,        // 10 //
    &Em20_Move_died,         // 11 //
    &Em20_Move_eat,          // 12 //
    &Em20_Move_house,        // 13 //
    &Em20_Move_rush,         // 14 //
    &Em20_Move_bodyatck,     // 15 //
    &Em20_Move_jumpin        // 16 //
};

// Yori_fx/Yori_fz offset, indexed by Rnd() & 7
static LONG yori_ofs[8] =
{
    0x400,     // 0 //
    0,         // 1 //
    -0x200,    // 2 //
    0,         // 3 //
    -0x400,    // 4 //
    0,         // 5 //
    0x200,     // 6 //
    0          // 7 //
};

// Routine_2 dispatch for Em20_Move_run
static CODE_PTR move_run_tbl[4] =
{
    &Em20_Mv_run00,    // 0 //
    &Em20_Mv_run10,    // 1 //
    &Em20_Mv_run20,    // 2 //
    &Em20_Mv_run30     // 3 //
};

// Dash_turn angle, indexed by Rnd() & 7, used when another active enemy with id 0x20 exists
static USHORT dash_turn_rnd[8] =
{
    0x20,    // 0 //
    0x40,    // 1 //
    0x30,    // 2 //
    0x40,    // 3 //
    0x20,    // 4 //
    0x40,    // 5 //
    0x30,    // 6 //
    0x40     // 7 //
};

// Routine_2 dispatch for Em20_Move_atck
static CODE_PTR move_atck_tbl[4] =
{
    &Em20_Mv_atck00,    // 0 //
    &Em20_Mv_atck10,    // 1 //
    &Em20_Mv_atck20,    // 2 //
    &Em20_Mv_atck30     // 3 //
};

// Routine_2 dispatch for Em20_Move_sleep
static CODE_PTR move_sleep_tbl[4] =
{
    &Em20_Mv_sleep00,    // 0 //
    &Em20_Mv_sleep10,    // 1 //
    &Em20_Mv_sleep20,    // 2 //
    &Em20_Mv_sleep30     // 3 //
};

// player part indices marked (Be_flg bit 7) during the critical bite
static UCHAR pl_chi_parts[4] =
{
    8,     // 0 //
    0,     // 1 //
    9,     // 2 //
    12     // 3 //
};

// Em20_mv_house00 motion number, indexed by Rnd() & 7
static UCHAR house_mot_rnd[8] =
{
    11,    // 0 //
    26,    // 1 //
    11,    // 2 //
    26,    // 3 //
    26,    // 4 //
    26,    // 5 //
    11,    // 6 //
    26     // 7 //
};

// Routine_2 dispatch for Em20_Move_rush
static CODE_PTR move_rush_tbl[3] =
{
    &Em20_Mv_rush00,    // 0 //
    &Em20_Mv_rush10,    // 1 //
    &Em20_Mv_rush20     // 2 //
};

// Routine_2 dispatch for Em20_Move_bodyatck; entry 0 shares the rush takeoff step
static CODE_PTR move_bodyatck_tbl[4] =
{
    &Em20_Mv_rush00,        // 0 //
    &Em20_Mv_bodyatck10,    // 1 //
    &Em20_Mv_bodyatck20,    // 2 //
    &Em20_Mv_bodyatck30     // 3 //
};

// Routine_2 dispatch for Em20_Move_jumpin; entry 1 shares the rush in-flight step
static CODE_PTR move_jumpin_tbl[3] =
{
    &Em20_Mv_jumpin00,    // 0 //
    &Em20_Mv_rush10,      // 1 //
    &Em20_Mv_jumpin20     // 2 //
};

// per-damage-type dispatch table for Em20_Damage, indexed by Routine_1 - 1
static CODE_PTR em20_dmg_tbl[19] =
{
    &Em20_Dmg_nml,      // 0 //
    &Em20_Dmg_nml,      // 1 //
    &Em20_Dmg_nml,      // 2 //
    &Em20_Dmg_nml2,     // 3 //
    &Em20_Dmg_nml,      // 4 //
    &Em20_Dmg_nml,      // 5 //
    &Em20_Dmg_nml,      // 6 //
    &Em20_Dmg_nml,      // 7 //
    &Em20_Dmg_gnml,     // 8 //
    &Em20_Dmg_fire,     // 9 //
    &Em20_Dmg_H2SO4,    // 10 //
    &Em20_Dmg_nml,      // 11 //
    &Em20_Dmg_nml,      // 12 //
    &Em20_Dmg_spark,    // 13 //
    &Em20_Dmg_nml2,     // 14 //
    &Em20_Dmg_fire,     // 15 //
    &Em20_Dmg_gnml,     // 16 //
    &Em20_Dmg_nml2,     // 17 //
    &Em20_Dmg_gnml      // 18 //
};

// Routine_2 dispatch for Em20_Dmg_nml
static CODE_PTR dmg_nml_tbl[5] =
{
    &Em20_Dmg_nml00,    // 0 //
    &Em20_Dmg_nml10,    // 1 //
    &Em20_Dmg_nml20,    // 2 //
    &Em20_Dmg_nml30,    // 3 //
    &Em20_Dmg_nml40     // 4 //
};

// random offset added to the knockback direction in Timer0, indexed by Rnd() & 7
static SHORT dir_hosei[8] =
{
    0x80,      // 0 //
    -0xC0,     // 1 //
    -0x80,     // 2 //
    0xC0,      // 3 //
    -0x100,    // 4 //
    0x100,     // 5 //
    0x100,     // 6 //
    -0x100     // 7 //
};

// Routine_2 dispatch for Em20_Dmg_combo
static CODE_PTR dmg_combo_tbl[4] =
{
    &Em20_Dmg_combo00,    // 0 //
    &Em20_Dmg_combo10,    // 1 //
    &Em20_Dmg_combo20,    // 2 //
    &Em20_Dmg_combo30     // 3 //
};

// Routine_2 dispatch for Em20_Dmg_nml2
static CODE_PTR dmg_nml2_tbl[5] =
{
    &Em20_Dmg_nml2_00,    // 0 //
    &Em20_Dmg_nml10,      // 1 //
    &Em20_Dmg_nml20,      // 2 //
    &Em20_Dmg_nml30,      // 3 //
    &Em20_Dmg_nml40       // 4 //
};

// per-damage-type dispatch table for Em20_Die, indexed by Routine_1 - 1
static CODE_PTR em20_die_tbl[19] =
{
    &Em20_Die_nml,      // 0 //
    &Em20_Die_nml,      // 1 //
    &Em20_Die_nml,      // 2 //
    &Em20_Die_nml,      // 3 //
    &Em20_Die_gnml,     // 4 //
    &Em20_Die_gnml,     // 5 //
    &Em20_Die_bang,     // 6 //
    &Em20_Die_bang,     // 7 //
    &Em20_Die_gnml,     // 8 //
    &Em20_Die_nml,      // 9 //
    &Em20_Die_nml,      // 10 //
    &Em20_Die_nml,      // 11 //
    &Em20_Die_nml,      // 12 //
    &Em20_Die_spark,    // 13 //
    &Em20_Die_nml,      // 14 //
    &Em20_Die_nml,      // 15 //
    &Em20_Die_gnml,     // 16 //
    &Em20_Die_nml,      // 17 //
    &Em20_Die_gnml      // 18 //
};

// Routine_1 - 1 dispatch used on the first frame of Em20_Die_nml (Routine_2 == 0)
static CODE_PTR die_nml_init[19] =
{
    &Em20_Die_nml00,    // 0 //
    &Em20_Die_nml00,    // 1 //
    &Em20_Die_nml00,    // 2 //
    &Em20_Die_nml00,    // 3 //
    &Em20_Die_gnml,     // 4 //
    &Em20_Die_gnml,     // 5 //
    &Em20_Die_bang,     // 6 //
    &Em20_Die_bang,     // 7 //
    &Em20_Die_gnml,     // 8 //
    &Em20_Die_fire,     // 9 //
    &Em20_Die_H2SO4,    // 10 //
    &Em20_Die_nml00,    // 11 //
    &Em20_Die_nml00,    // 12 //
    &Em20_Die_nml00,    // 13 //
    &Em20_Die_nml00,    // 14 //
    &Em20_Die_fire,     // 15 //
    &Em20_Die_gnml,     // 16 //
    &Em20_Die_nml00,    // 17 //
    &Em20_Die_gnml      // 18 //
};

// Routine_2 dispatch used by Em20_Die_nml once Routine_2 != 0
static CODE_PTR die_nml_tbl[4] =
{
    &Em20_Die_nml00,    // 0 //
    &Em20_Dmg_nml10,    // 1 //
    &Em20_Die_nml20,    // 2 //
    &Em20_Dmg_nml40     // 3 //
};

// Routine_2 dispatch for Em20_Die_bang
static CODE_PTR die_bang_tbl[2] =
{
    &Em20_Die_bang00,    // 0 //
    &Em20_Die_bang10     // 1 //
};

// body parts broken off by Set_head_bomb, which uses the first 7 entries
static UCHAR bang_parts_no[8] =
{
    2,     // 0 //
    3,     // 1 //
    4,     // 2 //
    7,     // 3 //
    8,     // 4 //
    9,     // 5 //
    10,    // 6 //
    0      // 7 //
};

// Routine_2 dispatch for Em20_Die_gnml
static CODE_PTR die_gnml_tbl[4] =
{
    &Em20_Die_gnml00,    // 0 //
    &Em20_Dmg_nml10,     // 1 //
    &Em20_Die_nml20,     // 2 //
    &Em20_Dmg_nml40      // 3 //
};

// Routine_2 dispatch for Em20_Die_spark
static CODE_PTR die_spark_tbl[4] =
{
    &Em20_Die_spark00,    // 0 //
    &Em20_Dmg_nml10,      // 1 //
    &Em20_Die_nml20,      // 2 //
    &Em20_Dmg_nml40       // 3 //
};

// run motion numbers for Set_run_motion: [0] negative turn, [1] no turn, [2] positive turn;
// [3] is never indexed
static UCHAR mot_tbl[4] =
{
    13,    // 0 //
    2,     // 1 //
    12,    // 2 //
    0      // 3 //
};

// { Id, Type, Dir, Zoom } particle effect settings, indexed by Set_blood's type argument
static BLOOD_DIR_TBL blood_id_tbl[13] =
{
    { 0,                    ESP_TYPE(1, 0), 0,     0x1000 }, // 0 //
    { 9,                    ESP_TYPE(0, 0), 0x200, 0x800  }, // 1 //
    { 9,                    ESP_TYPE(1, 0), 0x200, 0x800  }, // 2 //
    { 9,                    ESP_TYPE(2, 0), 0x200, 0x800  }, // 3 //
    { 0,                    ESP_TYPE(1, 0), 0x400, 0x1000 }, // 4 //
    { 0,                    ESP_TYPE(1, 0), 0x200, 0x1000 }, // 5 //
    { 0,                    ESP_TYPE(5, 2), 0,     0x400  }, // 6 //
    { BLOOD_ID_ON_PART | 5, ESP_TYPE(3, 0), 0,     0x1000 }, // 7 //
    { BLOOD_ID_ON_PART | 5, ESP_TYPE(4, 0), 0,     0x1000 }, // 8 //
    { BLOOD_ID_ON_PART | 4, ESP_TYPE(7, 1), 0,     0x1400 }, // 9 //
    { BLOOD_ID_ON_PART | 4, ESP_TYPE(7, 1), 0,     0xC00  }, // 10 //
    { BLOOD_ID_ON_PART | 6, ESP_TYPE(0, 0), 0,     0x1000 }, // 11 //
    { BLOOD_ID_ON_PART | 4, ESP_TYPE(4, 1), 0,     0x1000 }  // 12 //
};

VOID EM_MAIN(ENEMY_WORK* pEm)
{
    if (!(G.Stop_flg & STOP_ENEMY_MOVE))
    {
        if (pEm->Damage_cnt & 0x7F)
        {
            pEm->Damage_cnt--;
        }

        if (((EM20_FREE*)ENEMY_FREE(pEm))->No_fire)
        {
            ((EM20_FREE*)ENEMY_FREE(pEm))->No_fire--;
        }

        Em20_routine_0[pEm->Routine_0](pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr);

        Oba_ck_em(pEm);
        Sca_ck_em(pEm, 0x400);

        if ((pEm->Pos_x == pEm->Old_x && pEm->Pos_z == pEm->Old_z) || pEm->At_em_no != 0xFF)
        {
            ((EM20_FREE*)ENEMY_FREE(pEm))->Stay++;
        }
        else
        {
            ((EM20_FREE*)ENEMY_FREE(pEm))->Stay = 0;
        }
    }
}

static VOID Em20_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;   // walking enemy-part pointer, reused per section below
    register EM20_FREE* pFp;    // this enemy's EM20_FREE scratch block (ENEMY_FREE(pEm))
    register ULONG i;    // loop index

    *(LONG*)&pEm->Routine_0 = 1;

    pFp = (EM20_FREE*)ENEMY_FREE(pEm);

    pEm->Damage_flg = 0;
    pEm->Sce_flg = 0;
    pEm->Down_cnt = 0;
    for (i = 0; i < 12; i++) // the last of the 12 words is past Free[]
    {
        ENEMY_FREE(pEm)[i] = 0;
    }

    if (G.System_flg & SYS_ALT_DATA_SET)
    {
        pEm->Life = ((G.System_flg & SYS_EASY_MODE) ? Em20_life_easy_flg40[Rnd() & 0xF] : Em20_life_flg40[Rnd() & 0xF]) + (Rnd() & 3);
    }
    else
    {
        pEm->Life = ((G.System_flg & SYS_EASY_MODE) ? Em20_life_easy[Rnd() & 0xF] : Em20_life[Rnd() & 0xF]) + (Rnd() & 3);
    }

    pEm->D_life_u = pEm->D_life_c = pEm->D_life_d = 13;

    Kage_work_set(&pEm->pKage_work, 0, 0x25804B0, 0, &pEm->Pos_x);

    pEm->nOba = 1;
    pEm->Atd[0].Ofs_x = 500;
    pEm->Atd[0].Ofs_y = -1000;
    pEm->Atd[0].Ofs_z = 0;
    pEm->Atd[1].At_w = 600;
    pEm->Atd[0].At_d = 600;
    pEm->Atd[0].At_h = 1000;
    pEm->Atd[0].W = 600;
    pEm->Atd[0].D = 600;
    pEm->Eff_at_r = 600;

    pEm->pEnemy_ptr = (ULONG*)&G.Player;
    pEm->Neck_flg = 0;
    pEm->Neck_no = 2;

    for (i = 2; i < 4; i++)
    {
        pP_ptr = &pEm->pSin_parts_ptr[i];
        pP_ptr->Free[0] = 0;
        pP_ptr->Free[1] = 0;
        pP_ptr->Free[2] = 0x20;
        pP_ptr->Free[3] = 0;
        pP_ptr->Free[4] = 0x180;
        pP_ptr->Free[5] = 0x80;
    }

    pEm->Spd_x = 0;
    pEm->Spd_y = 0;
    pEm->Spd_z = 0;

    pEm->Routine_1 = em20_routine_tbl[pEm->Type & 0x7F];
    switch (pEm->Type)
    {
    case TYPE_DOG_WALK: case TYPE_DOG_YORI: case 4:

        SET_MOVE(pEm, 1, Rnd() & 0x3F, 15);

        pEm->Be_flg |= (EM_BE_HIT_PART0 | EM_BE_HIT_PART1);
        break;

    case TYPE_DOG_RUN: case 6:

        SET_MOVE(pEm, 2, Rnd() & 0xF, 15);

        pEm->Be_flg |= (EM_BE_HIT_PART0 | EM_BE_HIT_PART1);
        break;

    case TYPE_DOG_SLEEP:
        SET_MOVE(pEm, 6, 0, 15);
        pEm->Be_flg |= EM_BE_HIT_PART0;
        break;

    case TYPE_DOG_HOUSE:
        SET_MOVE(pEm, 11, Rnd() & 0x1F, 15);
        pEm->Timer2 = (Rnd() & 3) + 1;
        pEm->Neck_flg &= ~NECK_FLG_LOCK_BODY_YAW;
        pFp->House_flg = 1;
        pEm->Routine_3 = 1;

    case 8:
        SET_MOVE(pEm, 0, 0, 15);
        pFp->House_flg = 1;
        pEm->Be_flg |= EM_BE_HIT_PART1;
        break;

    case 9:
        SET_MOVE(pEm, 1, Rnd() & 0x3F, 15);
        pFp->Outside = 1;

    default:
        pEm->Be_flg |= (EM_BE_HIT_PART0 | EM_BE_HIT_PART1);
    }

    Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));

    G.pPldie_Em[16] = PLDIE_EM;
}

static VOID Em20_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    em20_move_tbl[pEm->Routine_1](pEm, Kan, Seq);

    if (*pEm->pNow_seq & 0x40000)
    {
        Snd_se_enem(8, pEm);
    }
}

static ULONG Em20_rndwalk(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register EM20_FREE* pFp;    // this enemy's EM20_FREE scratch block (ENEMY_FREE(pEm))
    register ULONG ck = 0;   // Root_ck's result, also this function's return value

    pFp = (EM20_FREE*)ENEMY_FREE(pEm);

    switch (pEm->Routine_2)
    {
    case 0:
        pEm->Routine_2 = 1;
        pEm->Spd_x = 30;
        pEm->Spd_z = 0;
        pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW;
        pEm->Be_flg &= ~EM_BE_HIT_PART2;
        pEm->Be_flg |= EM_BE_HIT_PART0;
        pFp->Jump_flg = 0;
        pFp->House_flg = 0;
        pEm->Damage_cnt &= 0x7F;
        break;

    case 1:
        Add_speedXZ(pEm, 0);
        if (pEm->Sca_info & 1)
        {
            pEm->Routine_2 = !(Rnd() & 0x1F) ? 2 : 3;

            pFp->Area_keep = Rnd_area();
            if (pEm->Routine_2 == 2)
            {
                pEm->Timer1 = 90;
                SET_MOVE(pEm, 0, 0, 15);
            }
        }
        break;

    case 2:
        if (--pEm->Timer1 == 0)
        {
            pEm->Routine_2 = 3;
            SET_MOVE(pEm, 1, 0, 15);
        }
        break;

    case 3:
        ck = Root_ck(pEm, 0, pFp->Area_keep, 1);
        Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x10);
        Add_speedXZ(pEm, 0);
        if (!(pEm->Sca_info & 1))
        {
            pEm->Routine_2 = 1;
        }
    }

    Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
    Dog_rot_neck(pEm);

    if (!pFp->Blood && !(Rnd() & 0x3F))
    {
        pFp->Blood = em20_time_tbl00[Rnd() & 7];
    }

    Set_blood(pEm, 4, 6);

    return ck;
}

static VOID Em20_Move_walk(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register ULONG ck;   // Em20_rndwalk's result: Root_ck's return if it called it, else 0

    ck = Em20_rndwalk(pEm, Kan, Seq);

    if (G.Player.nFloor == pEm->nFloor)
    {
        if (pEm->L_pl < 4000 || ck == 1 || (G.Room_enemy_flg & 0x20))
        {
            pEm->Routine_1 = 1;
            *(USHORT*)&pEm->Routine_2 = 0;
        }
        else if (G.Room_player_flg & 1)
        {
            pEm->Routine_1 = 2;
            *(USHORT*)&pEm->Routine_2 = 0;
        }
    }

    Ck_Died(pEm);
}

static VOID Em20_Move_yori(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register ENEMY_WORK* pTg;   // target player, viewed as an enemy
    VECTOR targ;                 // Root_ck goal: the target's position plus the Yori_fx/Yori_fz offset
    SHORT d;                     // this frame's turn step toward Dest_x/z, applied to Cdir_y

    if (pEm->Routine_2 == 0)
    {
        pEm->Routine_2 = 1;
        pEm->Spd_x = 30;
        pEm->Spd_z = 0;
        pEm->Neck_flg &= ~NECK_FLG_LOCK_BODY_YAW;
        pEm->Timer2 = 0;
        ((EM20_FREE*)ENEMY_FREE(pEm))->Jump_flg = 0;
        ((EM20_FREE*)ENEMY_FREE(pEm))->House_flg = 0;
        pEm->Damage_cnt &= 0x7F;

        pEm->Be_flg &= ~EM_BE_HIT_PART2;
        pEm->Be_flg |= EM_BE_HIT_PART0;

        ((EM20_FREE*)ENEMY_FREE(pEm))->Yori_fx = yori_ofs[Rnd() & 7];
        ((EM20_FREE*)ENEMY_FREE(pEm))->Yori_fz = yori_ofs[Rnd() & 7];
    }

    pTg = Get_target_pl(pEm);
    targ.vx = pTg->Pos_x + ((EM20_FREE*)ENEMY_FREE(pEm))->Yori_fx;
    targ.vy = pTg->Pos_y;
    targ.vz = pTg->Pos_z + ((EM20_FREE*)ENEMY_FREE(pEm))->Yori_fz;
    Root_ck(pEm, &targ, 0, 0);
    d = Goto00_ck(pEm, pEm->Dest_x, pEm->Dest_z, 0x10);
    pEm->Cdir_y += d;
    Add_speedXZ(pEm, 0);

    if (pEm->L_pl < 3000)
    {
        pEm->Timer2++;

        if (G.Room_player_flg & 4)
        {
            pEm->Timer2 += 20;
        }

        if (!Dir_pos_ck(&pEm->Pos_x, &pTg->Pos_x, pEm->Cdir_y, 0x80) && pEm->L_pl > 600)
        {
            pEm->Routine_1 = 3;
            *(USHORT*)&pEm->Routine_2 = 0;
        }
    }
    else
    {
        if (*(SCHAR*)&pEm->Timer2)
        {
            pEm->Timer2--;
        }

        if (!Dir_pos_ck(&pEm->Pos_x, &pTg->Pos_x, pEm->Cdir_y, 0x80) && (G.Room_player_flg & 4))
        {
            pEm->Timer2 += 20;
        }
    }

    if ((SCHAR)pEm->Timer2 > 64 || (G.Room_player_flg & 1) || (G.Room_enemy_flg & 0x20))
    {
        pEm->Routine_1 = 2;
        *(USHORT*)&pEm->Routine_2 = 0;
        pEm->Timer2 = 0;
    }

    Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
    Dog_rot_neck(pEm);

    if (!((EM20_FREE*)ENEMY_FREE(pEm))->Blood && !(Rnd() & 0x3F))
    {
        ((EM20_FREE*)ENEMY_FREE(pEm))->Blood = em20_time_tbl00[Rnd() & 7];
    }

    Set_blood(pEm, 4, 6);

    Ck_Floor(pEm);
    Ck_Died(pEm);
}

static VOID Em20_Move_run(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    move_run_tbl[pEm->Routine_2](pEm, Kan, Seq);

    Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));

    Dog_rot_neck(pEm);

    Ck_Floor(pEm);
    Ck_Died(pEm);
}

static VOID Em20_Mv_run00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    pEm->Routine_2 = 1;

    SET_MOVE(pEm, 2, 0, 15);

    ((EM20_FREE*)ENEMY_FREE(pEm))->No_hit = 0;
    ((EM20_FREE*)ENEMY_FREE(pEm))->Jump_flg = 0;
    ((EM20_FREE*)ENEMY_FREE(pEm))->House_flg = 0;
    pEm->Damage_cnt &= 0x7F;

    pEm->Neck_flg &= ~NECK_FLG_LOCK_BODY_YAW;

    pEm->Be_flg &= ~EM_BE_HIT_PART2;
    pEm->Be_flg |= (EM_BE_HIT_PART0 | EM_BE_HIT_PART1);

    ((EM20_FREE*)ENEMY_FREE(pEm))->Dash_turn = 0x60;
    if (Ck_em_id(pEm, 0, 0x20, 0))
    {
        ((EM20_FREE*)ENEMY_FREE(pEm))->Dash_turn = dash_turn_rnd[Rnd() & 7];
    }

    if (((EM20_FREE*)ENEMY_FREE(pEm))->Outside)
    {
        *(USHORT*)&pEm->Routine_2 = 3;
        ((EM20_FREE*)ENEMY_FREE(pEm))->Area_keep = Rnd_area();
        ((EM20_FREE*)ENEMY_FREE(pEm))->No_hit = 1;
        ((EM20_FREE*)ENEMY_FREE(pEm))->Stay = 0;
        pEm->Timer1 = 0;
    }
}

static VOID Em20_Mv_run10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register EM20_FREE* pFp;    // this enemy's EM20_FREE scratch block (ENEMY_FREE(pEm))
    register ENEMY_WORK* pTg;   // target player (Get_target_pl), viewed as an enemy
    register LONG ck;               // Atck_range_ck result
    register LONG d_tmp = 0;        // this frame's turn step toward the target, passed to Set_run_motion

    Rate_speed_up(pEm, 40, 240);
    pFp = (EM20_FREE*)ENEMY_FREE(pEm);
    if (!pFp->Fix_cnt)
    {
        pTg = Get_target_pl(pEm);
        Root_ck(pEm, &pTg->Pos_x, 0, 0);
        d_tmp = Goto00_ck(pEm, pEm->Dest_x, pEm->Dest_z, pFp->Dash_turn);
        if (pFp->Stay >= 16 && !d_tmp)
        {
            d_tmp = pFp->Dash_turn;
        }

        pEm->Cdir_y += d_tmp;
    }
    else
    {
        if (!--pFp->Fix_cnt || (pEm->Sca_info & 1))
        {
            pFp->Fix_cnt = 0;
            pFp->Em_next = 0;
        }
    }
    Add_speedXZ(pEm, 0);
    Set_run_motion(pEm, d_tmp);

    if (ck = Atck_range_ck(pEm))
    {
        if (ck < 0)
        {
            pFp->Stress += 10;
            if (ck == -2)
            {
                pEm->Routine_1 = 8;
                *(USHORT*)&pEm->Routine_2 = 0;
                return;
            }
            if (ck == -4)
            {
                pFp->Spin_flg = 1;
            }
        }
        else
        {
            pEm->Routine_1 = 3;

            *(USHORT*)&pEm->Routine_2 = 0;
            return;
        }
    }

    if (pFp->Stress > 450)
    {
        if (pTg->Life > EM20_BITE_DAMAGE)
        {
            pFp->Stress = 0;
        }

        pFp->Spin_flg = 1;
    }

    if (pFp->Spin_flg)
    {
        pFp->Spin_flg = 0;
        *(USHORT*)&pEm->Routine_2 = 2;
    }
}

static VOID Em20_Mv_run20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register USHORT dir;        // this frame's turn step toward Dest_x/z, applied to Cdir_y/Timer0
    ENEMY_WORK* pTg;             // target player, viewed as an enemy

    if (!pEm->Routine_3)
    {
        pEm->Routine_3 = 1;
        pEm->Timer0 = 0;
    }

    pTg = Get_target_pl(pEm);
    Root_ck(pEm, &pTg->Pos_x, 0, 0);
    dir = Goto00_ck(pEm, pEm->Dest_x, pEm->Dest_z, 0x60);

    Add_speedXZ(pEm, -pEm->Timer0);
    Set_run_motion(pEm, dir);

    if (pEm->Routine_3 == 1)
    {
        Rate_speed_down(pEm, 6, 10);
        if (pEm->Spd_x < 11)
        {
            pEm->Routine_3++;
        }
    }
    else
    {
        Rate_speed_up(pEm, 6, 240);
    }

    pEm->Cdir_y += dir;
    pEm->Timer0 += dir;
    if ((pEm->Timer0 >= 0 ? pEm->Timer0 : -pEm->Timer0) >= 0x800 || !dir)
    {
        pEm->Routine_2 = 1;
    }
}

static VOID Em20_Mv_run30(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register EM20_FREE* pFp;    // this enemy's EM20_FREE scratch block (ENEMY_FREE(pEm))
    register PLAYER_WORK* pTg;      // target player (main or sub, by Target_pl)
    register LONG ck;               // reused: Root_ck's result, then Area_keep's previous value
    register LONG d0;               // turn step toward Dest_x/z, applied to Cdir_y
    register LONG d1;               // turn step toward (pTg Pos_x, Pos_y taken as z); 0 allows an attack

    pFp = (EM20_FREE*)ENEMY_FREE(pEm);
    pTg = (pFp->Target_pl) ? (PLAYER_WORK*)G.pEnemy[1] : &G.Player;

    if (pFp->No_atck)
    {
        pFp->No_atck--;
    }

    Rate_speed_up(pEm, 40, 240);

    ck = Root_ck(pEm, 0, pFp->Area_keep, 1);

    d0 = Goto00_ck(pEm, pEm->Dest_x, pEm->Dest_z, 0x40);
    d1 = Goto00_ck(pEm, pTg->Pos_x, pTg->Pos_y, 0x80);

    if (pEm->Timer1)
    {
        d0 = (SCHAR)pEm->Timer2;
        pEm->Timer1--;
    }
    else if (((EM20_FREE*)ENEMY_FREE(pEm))->Stay >= 16)
    {
        pEm->Timer1 = 30;
        if (d0)
        {
            pEm->Timer2 = -d0;
        }
        else
        {
            pEm->Timer2 = -(d1 >> 1);
        }
    }

    pEm->Cdir_y += d0;

    Add_speedXZ(pEm, 0);
    Set_run_motion(pEm, d0);

    if (!pEm->Routine_3 || (ck == 1 && SquareRoot0((pEm->Pos_x - pEm->Dest_x) * (pEm->Pos_x - pEm->Dest_x) + (pEm->Pos_z - pEm->Dest_z) * (pEm->Pos_z - pEm->Dest_z)) < 1000))
    {
        pEm->Routine_3 = 1;
        ck = pFp->Area_keep;
        pFp->Area_keep = Rnd_area();
        if (ck == pFp->Area_keep)
        {
            pFp->Area_keep++;
        }

        pFp->Area_keep %= *G.pRoom->pBlock;
    }

    if (!pFp->No_atck && (Atck_range_ck(pEm) || !d1))
    {
        pEm->Routine_1 = 3;
        *(USHORT*)&pEm->Routine_2 = 0;
        pFp->No_atck = em20_time_tbl02[Rnd() & 7] + 30;
    }
}

static VOID Em20_Move_atck(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    move_atck_tbl[pEm->Routine_2](pEm, Kan, Seq);

    Dog_rot_neck(pEm);

    Set_blood(pEm, 4, 0);
}

static VOID Em20_Mv_atck00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!pEm->Routine_3)
    {
        pEm->Routine_3 = 1;

        Jump_set(pEm, 0x41, -0x118);

        pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW;

        if (pEm->Move_no == 12)
        {
            pEm->Cdir_y -= 0x20;
        }
        else
        {
            if (pEm->Move_no == 13)
            {
                pEm->Cdir_y += 0x20;
            }
        }
    }

    Add_speedXZ(pEm, 0);

    Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x200));

    if (!--pEm->Timer0)
    {
        *(USHORT*)&pEm->Routine_2 = 1;

        pEm->Spd_x = 0x118;
        ((EM20_FREE*)ENEMY_FREE(pEm))->Jump_flg = 1;
        ((EM20_FREE*)ENEMY_FREE(pEm))->Bang_ok = 1;

        pEm->Be_flg |= EM_BE_HIT_PART2;
        pEm->Be_flg &= ~EM_BE_HIT_PART0;

        Snd_se_enem(3, pEm);
        G.Room_enemy_flg |= 0x20;
    }
}

static VOID Jump_set(ENEMY_WORK* pEm, LONG spd_x, LONG spd_y)
{
    pEm->Spd_x = spd_x;
    pEm->Spd_y = spd_y;
    pEm->Timer0 = 8;

    SET_MOVE(pEm, 20, 0, 7);

    pEm->Be_flg &= ~EM_BE_HIT_PART2;
    pEm->Be_flg |= EM_BE_HIT_PART0;

    ((EM20_FREE*)ENEMY_FREE(pEm))->Hit_type = 0;
    ((EM20_FREE*)ENEMY_FREE(pEm))->Blood = 0;
}

static VOID Em20_Mv_atck10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register LONG ck;    // Em20_Mv_jump10's result (>0 hit, <0 stopped rising without a hit)

    ck = Em20_Mv_jump10(pEm, Kan, Seq);

    if (ck > 0)
    {
        Pad_vib_set0(5, 0);
        Pad_vib_set1(5, 200, 0);
    }
    else
    {
        if (ck < 0)
        {
            if (((EM20_FREE*)ENEMY_FREE(pEm))->Hit_type == 2)
            {
                pEm->Routine_1 = 7;
                *(USHORT*)&pEm->Routine_2 = 0;
                return;
            }
            *(USHORT*)&pEm->Routine_2 = 2;
            SET_MOVE(pEm, 21, 0, 15);
            Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
            ((EM20_FREE*)ENEMY_FREE(pEm))->Stress += 20;
            ((EM20_FREE*)ENEMY_FREE(pEm))->Bang_ok = 0;
        }
    }
}

static LONG Em20_Mv_jump10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register LONG d0;    // 1 if Atck_hit_ck returns 1, -1 once Spd_y >= 0 without it, else 0

    Add_speedXYZ(pEm, 0, 0);
    pEm->Spd_y += 40;

    d0 = Atck_hit_ck(pEm) == 1;

    if (pEm->Spd_y >= 0 && !d0)
    {
        d0 = -1;
    }
    else if (pEm->Move_cnt)
    {
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x200));
    }

    return d0;
}

static VOID Em20_Mv_atck20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (Em20_Mv_jump20(pEm, Kan, Seq))
    {
        pEm->Routine_1 = 2;
        *(USHORT*)&pEm->Routine_2 = 0;
        ((EM20_FREE*)ENEMY_FREE(pEm))->Fix_cnt = 0;
        ((EM20_FREE*)ENEMY_FREE(pEm))->Hit_type = 0;
    }
}

static LONG Em20_Mv_jump20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!pEm->Routine_3)
    {
        Add_speedXYZ(pEm, 0, 0);
        pEm->Spd_y += 40;

        if (pEm->Pos_y >= pEm->Ground)
        {
            pEm->Routine_3 = 1;

            pEm->Pos_y = pEm->Ground;
            ((EM20_FREE*)ENEMY_FREE(pEm))->Jump_flg = 0;

            pEm->Be_flg &= ~EM_BE_HIT_PART2;
            pEm->Be_flg |= EM_BE_HIT_PART0;

            Snd_se_enem(10, pEm);
        }

        if (pEm->Move_cnt != 8)
        {
            Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
        }
    }
    else
    {
        Add_speedXZ(pEm, 0);
        Rate_speed_down(pEm, 0x40, 240);

        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100)))
        {
            return 1;
        }
    }

    return 0;
}

static VOID Em20_Mv_atck30(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_3)
    {
    case 0:
        pEm->Routine_3 = 1;

        SET_MOVE(pEm, 22, 0, 15);
        pEm->Spd_x >>= 2;
        pEm->Timer0 = 0;
        ((EM20_FREE*)ENEMY_FREE(pEm))->Hit_type = 0;
        ((EM20_FREE*)ENEMY_FREE(pEm))->Blood = 4;

    case 1:
        Add_speedXYZ(pEm, 0x800, 0);
        pEm->Spd_y += 40;
        if (pEm->Pos_y >= pEm->Ground)
        {
            pEm->Routine_3 = 2;
            pEm->Pos_y = pEm->Ground;
            ((EM20_FREE*)ENEMY_FREE(pEm))->Jump_flg = 0;

            pEm->Be_flg &= ~EM_BE_HIT_PART2;
            pEm->Be_flg |= EM_BE_HIT_PART0;

            Snd_se_enem(10, pEm);
        }

        if (pEm->Move_cnt <= 16)
        {
            Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
            break;
        }

        pEm->Spd_x = 0;
        break;

    case 2:
        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100)))
        {
            pEm->Routine_1 = 2;
            *(USHORT*)&pEm->Routine_2 = 0;
            ((EM20_FREE*)ENEMY_FREE(pEm))->Fix_cnt = em20_time_tbl00[Rnd() & 7];
        }
    }

    if (pEm->Timer0 < 0x800)
    {
        pEm->Cdir_y += 0x80;
        pEm->Timer0 += 0x80;
    }
}

static VOID Em20_Move_sleep(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    move_sleep_tbl[pEm->Routine_2](pEm, Kan, Seq);
}

static VOID Em20_Mv_sleep00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PLAYER_WORK* pPl;   // target player (main or sub)
    register ULONG range;        // wake-up distance, wider while the player's Routine_0/1 word is 0x201

    pPl = (((EM20_FREE*)ENEMY_FREE(pEm))->Target_pl) ? (PLAYER_WORK*)G.pEnemy[1] : &G.Player;

    range = (*(USHORT*)&pPl->Routine_0 == 0x201) ? 5000 : 3500;

    if (pEm->L_pl <= range)
    {
        pEm->Routine_2 = 2;
        SET_MOVE(pEm, 8, 0, 15);
    }
    else if ((G.Room_player_flg & 1) || (G.Room_enemy_flg & 0x20))
    {
        if (!(G.Room_enemy_flg & 0x80))
        {
            pEm->Routine_2 = 2;
            SET_MOVE(pEm, 8, 0, 15);
            G.Room_enemy_flg |= 0x80;
        }
        else
        {
            pEm->Timer0 = em20_time_tbl02[Rnd() & 7];
            pEm->Routine_2 = 1;
        }
    }

    Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
}

static VOID Em20_Mv_sleep10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!--pEm->Timer0)
    {
        pEm->Routine_2 = 2;
        SET_MOVE(pEm, 8, 0, 15);
    }
    Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
}

static VOID Em20_Mv_sleep20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100)))
    {
        pEm->Be_flg |= EM_BE_HIT_PART1;
        pEm->Type &= 0xDFFF;
        *(USHORT*)&pEm->Routine_2 = 3;
    }
}

static VOID Em20_Mv_sleep30(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!pEm->Routine_3)
    {
        pEm->Routine_3 = 1;
        pEm->Timer0 = em20_time_tbl01[Rnd() & 7];
        SET_MOVE(pEm, 0, 0, 31);
    }

    if (!--pEm->Timer0)
    {
        SET_MOVE(pEm, 1, 0, 15);
        pEm->Routine_1 = 1;
        *(USHORT*)&pEm->Routine_2 = 0;
    }

    Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x80));
    Dog_rot_neck(pEm);
}

static VOID Em20_Move_ikaku(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!pEm->Routine_2)
    {
        pEm->Routine_2 = 1;
        SET_MOVE(pEm, 3, 0, 3);
        pEm->Neck_flg &= ~NECK_FLG_LOCK_BODY_YAW;
        ((EM20_FREE*)ENEMY_FREE(pEm))->Blood = 0x20;
    }

    if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x400)))
    {
        if (pEm->Move_no != 4)
        {
            SET_MOVE(pEm, pEm->Move_no + 1, 0, 3);
            if (pEm->Move_no == 4)
            {
                Snd_se_enem(4, pEm);
            }
        }
        else
        {
            *(LONG*)&pEm->Routine_0 = 0x201;
        }
    }

    Dog_rot_neck(pEm);

    Set_blood(pEm, 4, 6);
}

static VOID Em20_Move_back(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PLAYER_WORK* pTg;   // target player (main or sub)

    pTg = (((EM20_FREE*)ENEMY_FREE(pEm))->Target_pl) ? (PLAYER_WORK*)G.pEnemy[1] : &G.Player;

    if (!pEm->Routine_2)
    {
        pEm->Routine_2 = 1;
        pEm->Spd_x = 50;
        SET_MOVE(pEm, 9, 0, 3);
        pEm->Neck_flg &= ~NECK_FLG_LOCK_BODY_YAW;
    }

    if (pEm->Move_cnt < 15)
    {
        if (pEm->Move_cnt >= 8)
        {
            Rate_speed_down(pEm, 32, 30);
        }

        Add_speedXZ(pEm, 0x800);
        Goto00(pEm, pTg->Pos_x, pTg->Pos_z, 0x40);
    }

    if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x400)))
    {
        *(LONG*)&pEm->Routine_0 = 0x201;
    }

    Dog_rot_neck(pEm);
}

static VOID Em20_Move_critical(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!pEm->Routine_2)
    {
        Em20_Mv_critical00(pEm, Kan, Seq);
    }
    else
    {
        Em20_Mv_critical10(pEm, Kan, Seq);
    }
}

static VOID Em20_Mv_critical00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PLAYER_WORK* pPl;   // target player (main or sub)
    register EM20_FREE* pFp;    // this enemy's EM20_FREE scratch block (ENEMY_FREE(pEm))
    register PARTS_W* pP_ptr;   // walking enemy-part pointer, reused per section below
    register ULONG i;    // loop index
    register UCHAR Ofs;    // subtracted from the last argument of the Pad_vib_set0/set1 and later fade calls

    pPl = &G.Player;

    pFp = (EM20_FREE*)ENEMY_FREE(pEm);
    if (!pEm->Routine_3)
    {
        pEm->Routine_3 = 1;
        ((EM20_FREE*)ENEMY_FREE(pEm))->Em_next = 0;
        pEm->Spd_x = 0;
        pEm->Timer2 = 12;
        SET_MOVE(pEm, 23, 0, 31);
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x80));
        ((EM20_FREE*)ENEMY_FREE(pEm))->Blood = 0;

        pPl->pEnemy_ptr = (ULONG*)pEm;
        Set_base_pos(pPl, Kan, Seq, JOINT_FWD);
        *(LONG*)&pPl->Routine_0 = 6;
        pPl->pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
        pPl->pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
        pPl->Damage_cnt |= 0x80;
        pPl->Cdir_y = pEm->Cdir_y + 0x800;

        Ofs = (G.System_flg & SYS_ALT_DEATH_FX) ? 15 : 0;
        Pad_vib_fade_set(0x1E, 0x32, 0x96, 0);
        Pad_vib_set1(8, 0xFA, 0x1E - Ofs);
        Pad_vib_set0(5, 0x32 - Ofs);
        Pad_vib_set1(0x3C, 0x78, 0x32 - Ofs);
        Pad_vib_set0(5, 0x46 - Ofs);
        Pad_vib_set0(5, 0x55 - Ofs);
        Pad_vib_set0(0x14, 0x64 - Ofs);
        Pad_vib_fade_set(8, 0x64, 0xFA, 0x71 - Ofs);
        Pad_vib_fade_set(0x3C, 0xFA, 0, 0x79 - Ofs);
    }
    else
    {
        Set_base_pos(pPl, Kan, Seq, JOINT_FWD);

        Null_pos_set(pEm, Kan, Seq, JOINT_FWD);

        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x80)))
        {
            *(USHORT*)&pEm->Routine_2 = 1;
            SET_MOVE(pEm, 24, 0, 31);
            Spd_get(pEm, Kan, Seq, JOINT_FWD);
            Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x80));

            ((EM20_FREE*)ENEMY_FREE(pEm))->Blood = 0;
            return;
        }

        if (pEm->Move_cnt == 0x62)
        {
            ((EM20_FREE*)ENEMY_FREE(pEm))->Blood = 0x12;

            pP_ptr = &pEm->pSin_parts_ptr[4];
            pP_ptr->Be_flg |= 0x80;
            *(LONG*)&pP_ptr->Free[0] = 0x60;
            *(LONG*)&pP_ptr->Free[2] = 0x101010;
        }

        if (pEm->Move_cnt == 0x66)
        {
            for (i = 0; i < 4; i++)
            {
                pP_ptr = &G.Player.pSin_parts_ptr[pl_chi_parts[i]];
                pP_ptr->Be_flg |= 0x80;
                *(LONG*)&pP_ptr->Free[0] = 0x60;
                *(LONG*)&pP_ptr->Free[2] = 0x101010;
            }
        }
    }

    if (!*(SCHAR*)&pEm->Timer2 || (pPl->Id & 1))
    {
        if (!pFp->Em_next)
        {
            pFp->Em_next = 1;
            G.System_flg |= SYS_DIE_BLOOD;
            G.System_flg |= SYS_GAME_OVER;
            G.Room_enemy_flg |= 0x40;
        }
        Add_speedXYZ(pEm, 0, 0);
        pEm->Spd_y += 40;

        if (pEm->Pos_y >= pEm->Ground)
        {
            pEm->Pos_y = pEm->Ground;
            pEm->Spd_y = 0;
            ((EM20_FREE*)ENEMY_FREE(pEm))->Jump_flg = 0;
        }

        if (pPl->Id & 1)
        {
            pEm->Timer2--;
        }
    }
    else
    {
        pEm->Timer2--;
    }

    Set_blood(pEm, 4, 0);
    Set_blood(pEm, 8, 4);
    Set_blood(pEm, 8, 4);

    Em_seq_sound(pEm);
}

static VOID Em20_Mv_critical10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register ULONG eos;   // Joint_move's end-of-sequence flag

    if (!pEm->Routine_3)
    {
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        eos = Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x80));
        Add_speedXZ(pEm, 0);
        if (eos)
        {
            pEm->Routine_3 = 1;
            pEm->Timer0 = 2;
            SET_MOVE(pEm, 25, 0, 31);
            Spd_get(pEm, Kan, Seq, JOINT_FWD);
            Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x80));
        }
    }
    else
    {
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        eos = Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x80));

        if (eos)
        {
            if (!--pEm->Timer0)
            {
                pEm->Routine_1 = 12;
                *(USHORT*)&pEm->Routine_2 = 0;
            }
        }
    }

    Em_seq_sound(pEm);
}

static VOID Em20_Move_escape(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register LONG d_tmp;   // this frame's turn step toward Dest_x/z, passed to Set_run_motion

    if (!pEm->Routine_2)
    {
        pEm->Routine_2 = 1;
        ((EM20_FREE*)ENEMY_FREE(pEm))->Area_keep = Rnd_area();
        pEm->Timer0 = em20_time_tbl01[Rnd() & 7] + 30;
        ((EM20_FREE*)ENEMY_FREE(pEm))->Stress += 300;
    }

    Get_target_pl(pEm);
    Root_ck(pEm, 0, ((EM20_FREE*)ENEMY_FREE(pEm))->Area_keep, 1);
    d_tmp = Goto00_ck(pEm, pEm->Dest_x, pEm->Dest_z, ((EM20_FREE*)ENEMY_FREE(pEm))->Dash_turn);
    pEm->Cdir_y += d_tmp;
    Add_speedXZ(pEm, 0);

    if (!--pEm->Timer0)
    {
        pEm->Routine_1 = 2;
        *(USHORT*)&pEm->Routine_2 = 0;
        ((EM20_FREE*)ENEMY_FREE(pEm))->Fix_cnt = 0;
    }

    Set_run_motion(pEm, d_tmp);
    Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));

    Dog_rot_neck(pEm);

    Ck_Floor(pEm);
}

static VOID Em20_Move_floorout(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!pEm->Routine_2)
    {
        pEm->Routine_2 = 1;
        pEm->Timer0 = 60;
        SET_MOVE(pEm, 0, 0, 15);
    }

    if (!--pEm->Timer0)
    {
        pEm->Routine_1 = 0;
        *(USHORT*)&pEm->Routine_2 = 0;
        SET_MOVE(pEm, 1, 0, 15);
    }

    Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));

    Dog_rot_neck(pEm);
}

static VOID Em20_Move_walk2(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Em20_rndwalk(pEm, Kan, Seq);

    if (G.Player.nFloor == pEm->nFloor)
    {
        if (pEm->L_pl < 4000 || (G.Room_enemy_flg & 0x20) || (G.Room_player_flg & 1))
        {
            pEm->Routine_1 = 2;
            *(USHORT*)&pEm->Routine_2 = 0;
        }
    }
}

static VOID Em20_Move_died(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register ENEMY_WORK* pTg;   // target player, viewed as an enemy

    pTg = G.pEnemy[1];
    if (!(G.Status_flg & STAT_SUB_PLAYER) || pTg->Life)
    {
        pTg = (ENEMY_WORK*)&G.Player;
    }

    switch (pEm->Routine_2)
    {
    case 0:
        pEm->Routine_2 = 1;
        pEm->Spd_x = 30;
        pEm->Spd_z = 0;
        pEm->Neck_flg &= ~NECK_FLG_LOCK_BODY_YAW;
        ((EM20_FREE*)ENEMY_FREE(pEm))->Jump_flg = 0;
        ((EM20_FREE*)ENEMY_FREE(pEm))->House_flg = 0;
        SET_MOVE(pEm, 1, Rnd() & 0x3F, 15);

    case 1:
        Root_ck(pEm, &pTg->Pos_x, 0, 0);
        Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x10);
        Add_speedXZ(pEm, 0);
        if ((!Dir_pos_ck(&pEm->Pos_x, &pTg->Pos_x, pEm->Cdir_y, 0x100) && pEm->L_pl < 2500) || pEm->At_em_no != 0xFF)
        {
            pEm->Routine_2 = 2;
            SET_MOVE(pEm, 0, 0, 15);
        }

    case 2:
        break;
    }

    Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
    Dog_rot_neck(pEm);
}

static VOID Em20_Move_eat(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!pEm->Routine_2)
    {
        Em20_mv_eat00(pEm, Kan, Seq);
    }
    else
    {
        Em20_Mv_sleep30(pEm, Kan, Seq);
    }
}

static VOID Em20_mv_eat00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register ULONG chr_type;   // *pEm->pNow_seq, tested for the blood-effect bits 0x10000/0x20000
    register ULONG range;      // wake-up distance, wider while the player's Routine_0/1 word is 0x201

    switch (pEm->Routine_3)
    {
    case 0:
        pEm->Routine_3 = 1;
        ((EM20_FREE*)ENEMY_FREE(pEm))->Jump_flg = 0;
        ((EM20_FREE*)ENEMY_FREE(pEm))->House_flg = 0;
        SET_MOVE(pEm, 14, Rnd() & 0x3F, 31);
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x80));
        break;

    case 1:
        if (G.Player.Life >= 0)
        {
            range = (*(USHORT*)&G.Player.Routine_0 == 0x201) ? 5000 : 3500;

            if (pEm->L_pl <= range)
            {
                *(USHORT*)&pEm->Routine_2 = 1;
            }
            else if (G.Room_player_flg & 1)
            {
                if (!(G.Room_enemy_flg & 0x80))
                {
                    *(USHORT*)&pEm->Routine_2 = 1;
                    G.Room_enemy_flg |= 0x80;
                }
                else
                {
                    pEm->Routine_3 = 2;
                    pEm->Timer0 = em20_time_tbl02[Rnd() & 7];
                }
            }
        }
        break;

    case 2:
        if (!--pEm->Timer0)
        {
            *(USHORT*)&pEm->Routine_2 = 1;
        }
    }

    chr_type = *pEm->pNow_seq;
    if (chr_type & 0x30000)
    {
        ((EM20_FREE*)ENEMY_FREE(pEm))->Blood = 1;
        Set_blood(pEm, 4, 0);
        if ((chr_type & 0x20000) && !(Rnd() & 3))
        {
            ((EM20_FREE*)ENEMY_FREE(pEm))->Blood = 1;
            Set_blood(pEm, 4, (Rnd() & 1) + 1);
        }
    }
    Em_seq_sound(pEm);

    Spd_get(pEm, Kan, Seq, JOINT_FWD);
    Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x80));
    Add_speedXZ(pEm, 0);
}

static VOID Em20_Move_house(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!pEm->Routine_2)
    {
        Em20_mv_house00(pEm, Kan, Seq);
    }
    else
    {
        Em20_mv_house10(pEm, Kan, Seq);
    }

    Dog_rot_neck(pEm);
}

static VOID Em20_mv_house00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_3)
    {
    case 0:
        pEm->Routine_3 = 1;
        pEm->Neck_flg &= ~NECK_FLG_LOCK_BODY_YAW;
        SET_MOVE(pEm, house_mot_rnd[Rnd() & 7], 0, 15);
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
        pEm->Timer2 = (Rnd() & 3) + 1;

    case 1:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100)))
        {
            if (!--*(SCHAR*)&pEm->Timer2)
            {
                *(USHORT*)&pEm->Routine_2 = 1;
            }
            else
            {
                SET_MOVE(pEm, house_mot_rnd[Rnd() & 7], 0, 15);
            }
        }

        if (pEm->Move_no == 11)
        {
            Add_speedXZ(pEm, 0);
        }
    }

    Em_seq_sound(pEm);
}

static VOID Em20_mv_house10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_3)
    {
    case 0:
        pEm->Routine_3 = 1;

        pEm->Spd_x = 240;
        pEm->Timer0 = em20_time_tbl01[Rnd() & 7];
        pEm->Timer1 = (Rnd() & 1) ? 0x7F : -0x7F;
        if (Rnd() & 1)
        {
            pEm->Timer1 = -pEm->Timer1;
        }

        SET_MOVE(pEm, 2, 0, 15);

    case 1:
        pEm->Cdir_y += pEm->Timer1;
        if (!--pEm->Timer0)
        {
            pEm->Routine_3 = 2;
        }

        break;

    case 2:
        pEm->Cdir_y += pEm->Timer1;
        pEm->Cdir_y &= 0xFFF;
        if (pEm->Cdir_y >= 0x780 && pEm->Cdir_y <= 0x880)
        {
            if ((0x1B68 >> (Rnd() & 0xF)) & 1)
            {
                pEm->Routine_1 = 15;
                *(USHORT*)&pEm->Routine_2 = 0x100;
            }
            else
            {
                pEm->Routine_3 = 3;

                pEm->Timer1 = 0;
            }
        }
        break;

    case 3:
        if (pEm->Sca_info & 1)
        {
            *(USHORT*)&pEm->Routine_2 = 0;
        }
    }

    Add_speedXZ(pEm, 0);
    Set_run_motion(pEm, pEm->Timer1);
    Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
}

static VOID Em20_Move_rush(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    move_rush_tbl[pEm->Routine_2](pEm, Kan, Seq);

    Dog_rot_neck(pEm);
}

static VOID Em20_Mv_rush00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_3)
    {
    case 0:
        pEm->Damage_cnt |= 0x80;
        pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW;
        ((EM20_FREE*)ENEMY_FREE(pEm))->Jump_flg = 0;
        ((EM20_FREE*)ENEMY_FREE(pEm))->House_flg = 0;
        break;

    case 1:
        pEm->Routine_3 = 2;
        Jump_set(pEm, 0x41, -0x140);
        pEm->Neck_flg &= ~NECK_FLG_LOCK_BODY_YAW;

    case 2:
        Add_speedXZ(pEm, 0);

        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x200));

        if (!--pEm->Timer0)
        {
            *(USHORT*)&pEm->Routine_2 = 1;

            pEm->Spd_x = 0x118;
            ((EM20_FREE*)ENEMY_FREE(pEm))->Jump_flg = 1;
            Snd_se_enem(3, pEm);
        }
    }
}

static VOID Em20_Mv_rush10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    ((EM20_FREE*)ENEMY_FREE(pEm))->No_hit = 1;
    if (Em20_Mv_jump10(pEm, Kan, Seq) < 0)
    {
        *(USHORT*)&pEm->Routine_2 = 2;
        SET_MOVE(pEm, 21, 0, 15);
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
    }
}

static VOID Em20_Mv_rush20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (Em20_Mv_jump20(pEm, Kan, Seq))
    {
        pEm->Routine_1 = 2;
        *(USHORT*)&pEm->Routine_2 = 0;
        pEm->Damage_cnt &= 0x7F;
        ((EM20_FREE*)ENEMY_FREE(pEm))->Fix_cnt = 0;
        ((EM20_FREE*)ENEMY_FREE(pEm))->No_hit = 0;
    }
}

static VOID Em20_Move_bodyatck(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    move_bodyatck_tbl[pEm->Routine_2](pEm, Kan, Seq);
    Dog_rot_neck(pEm);
}

static VOID Em20_Mv_bodyatck10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    ((EM20_FREE*)ENEMY_FREE(pEm))->No_hit = 1;
    if (Em20_Mv_jump10(pEm, Kan, Seq) < 0)
    {
        *(USHORT*)&pEm->Routine_2 = 2;
        SET_MOVE(pEm, 21, 0, 15);
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
    }

    if (pEm->Sca_info & 1)
    {
        *(USHORT*)&pEm->Routine_2 = 3;
        SET_MOVE(pEm, 22, 0, 15);
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
        pEm->Spd_x = -(pEm->Spd_x >> 1);
        pEm->Timer0 = 0;
        pEm->Sce_free0 = 1;
    }
}

static VOID Em20_Mv_bodyatck20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (Em20_Mv_jump20(pEm, Kan, Seq))
    {
        pEm->Routine_1 = 13;
        *(USHORT*)&pEm->Routine_2 = 1;
        pEm->Damage_cnt &= 0x7F;
    }
}

static VOID Em20_Mv_bodyatck30(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!pEm->Routine_3)
    {
        Add_speedXYZ(pEm, 0x800, 0);
        pEm->Spd_y += 40;
        if (pEm->Pos_y >= pEm->Ground)
        {
            pEm->Routine_3 = 1;
            pEm->Pos_y = pEm->Ground;
            ((EM20_FREE*)ENEMY_FREE(pEm))->Jump_flg = 0;

            pEm->Be_flg &= ~EM_BE_HIT_PART2;
            pEm->Be_flg |= EM_BE_HIT_PART0;
            Snd_se_enem(10, pEm);
        }

        if (pEm->Move_cnt <= 16)
        {
            Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
        }
        else
        {
            pEm->Spd_x = 0;
        }
    }
    else
    {
        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100)))
        {
            pEm->Routine_1 = 13;
            *(USHORT*)&pEm->Routine_2 = 1;
            pEm->Damage_cnt &= 0x7F;
        }
    }

    if (pEm->Timer0 < 0x400)
    {
        pEm->Cdir_y += 0x100;
        pEm->Timer0 += 0x100;
    }
}

static VOID Em20_Move_jumpin(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    move_jumpin_tbl[pEm->Routine_2](pEm, Kan, Seq);
}

static VOID Em20_Mv_jumpin00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!(pEm->Routine_3 & 0xF))
    {
        pEm->Routine_3 = 1;

        Jump_set(pEm, 0x41, -0x140);
        pEm->Damage_cnt |= 0x80;
        pEm->Neck_flg &= ~NECK_FLG_LOCK_BODY_YAW;
        pEm->Be_flg |= SC_AT;
        ((EM20_FREE*)ENEMY_FREE(pEm))->Outside = 0;
    }

    Add_speedXZ(pEm, 0);
    Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x200));

    if (!--pEm->Timer0)
    {
        *(USHORT*)&pEm->Routine_2 = 1;
        pEm->Spd_x = 0x118;
        ((EM20_FREE*)ENEMY_FREE(pEm))->Jump_flg = 1;
        Snd_se_enem(3, pEm);
    }
}

static VOID Em20_Mv_jumpin20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register EM20_FREE* pFp;    // this enemy's EM20_FREE scratch block (ENEMY_FREE(pEm))

    if (pEm->Pos_y >= pEm->Pos_y + pEm->Atd[0].Ofs_y)
    {
        pEm->Be_flg &= ~SC_AT;
    }

    if (Em20_Mv_jump20(pEm, Kan, Seq))
    {
        pEm->Routine_1 = 2;
        *(USHORT*)&pEm->Routine_2 = 0;
        pEm->Damage_cnt &= 0x7F;
        ((EM20_FREE*)ENEMY_FREE(pEm))->Fix_cnt = 0;
        ((EM20_FREE*)ENEMY_FREE(pEm))->No_hit = 0;
        pEm->nFloor = G.Player.nFloor;
    }
}

static VOID Em20_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!(((EM20_FREE*)ENEMY_FREE(pEm))->Combo_flg & 0x80))
    {
        em20_dmg_tbl[pEm->Routine_1 - 1](pEm, Kan, Seq);
    }
    else
    {
        Em20_Dmg_combo(pEm, Kan, Seq);
    }
}

static VOID Em20_Dmg_nml(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    dmg_nml_tbl[pEm->Routine_2](pEm, Kan, Seq);
}

static VOID Em20_Dmg_nml00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register EM20_FREE* pFp;    // this enemy's EM20_FREE scratch block (ENEMY_FREE(pEm))

    pEm->Timer0 = (G.Player.Cdir_y & 0xFFF) - (pEm->Cdir_y & 0xFFF);
    pEm->Timer0 += dir_hosei[Rnd() & 7];

    pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW;
    pEm->Type &= 0xDFFF;

    pFp = (EM20_FREE*)ENEMY_FREE(pEm);
    if (pEm->Routine_0 == 2)
    {
        Snd_se_enem(1, pEm);
    }

    if (pFp->Combo_flg && !pFp->House_flg)
    {
        pFp->Combo_flg |= 0x80;
        Em20_Dmg_combo00(pEm, Kan, Seq);
        return;
    }

    if (pFp->Jump_flg)
    {
        *(USHORT*)&pEm->Routine_2 = 1;
        pEm->Spd_x >>= 1;
    }
    else
    {
        *(USHORT*)&pEm->Routine_2 = 2;
        pEm->Spd_x = 240;
        Set_dmghit(pEm, 0);
    }
    pFp->Em_next = 0;
    ((EM20_FREE*)ENEMY_FREE(pEm))->Combo_flg = 1;
    SET_MOVE(pEm, 17, 0, 7);
    pEm->Timer1 = 0x200;

    Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x200));

    pFp->Blood = 1;
    Set_blood(pEm, 0, 0);
}

static VOID Em20_Dmg_nml10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Add_speedXYZ(pEm, pEm->Timer0, 0);
    pEm->Spd_y += 40;

    if (pEm->Pos_y >= pEm->Ground)
    {
        pEm->Pos_y = pEm->Ground;
        pEm->Timer1 = 0x200;
        ((EM20_FREE*)ENEMY_FREE(pEm))->Jump_flg = 0;
        ((EM20_FREE*)ENEMY_FREE(pEm))->Em_next = 1;
        Set_dmghit(pEm, 0);
        if (((0x404 >> (Rnd() & 0xF)) & 1) && !(((EM20_FREE*)ENEMY_FREE(pEm))->Combo_flg & 0x80) && pEm->Life >= 0 && !((EM20_FREE*)ENEMY_FREE(pEm))->House_flg)
        {
            Snd_se_enem(10, pEm);

            *(USHORT*)&pEm->Routine_2 = 3;
        }
        else
        {
            Snd_se_enem(11, pEm);
            *(USHORT*)&pEm->Routine_2 = 2;
        }
    }

    if (pEm->Move_cnt != 3)
    {
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x200));
    }
}

static VOID Em20_Dmg_nml20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PLAYER_WORK* pPl;   // target player (main or sub)

    pPl = (((EM20_FREE*)ENEMY_FREE(pEm))->Target_pl) ? (PLAYER_WORK*)G.pEnemy[1] : &G.Player;

    if (!((EM20_FREE*)ENEMY_FREE(pEm))->Em_next)
    {
        Add_speedXZ(pEm, pEm->Timer0);
        Rate_speed_down(pEm, 10, 0);
    }

    if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, pEm->Timer1)))
    {
        switch (pEm->Routine_3)
        {
        case 0:
            pEm->Routine_3 = 1;
            ((EM20_FREE*)ENEMY_FREE(pEm))->Combo_flg &= 0xC0;
            ((EM20_FREE*)ENEMY_FREE(pEm))->Combo_flg |= 2;
            SET_MOVE(pEm, 18, 0, pEm->Hokan_flg);
            break;

        case 1:
            pEm->Routine_3 = 2;
            SET_MOVE(pEm, 7, 0, 15);
            pEm->Timer1 = 0x100;
            break;

        case 2:
            Set_dmghit(pEm, 1);
            ((EM20_FREE*)ENEMY_FREE(pEm))->Combo_flg = 0;
            pEm->Type &= 0xDFFF;
            pEm->Damage_cnt &= 0x7F;
            if (((EM20_FREE*)ENEMY_FREE(pEm))->House_flg)
            {
                *(LONG*)&pEm->Routine_0 = 0x10D01;
            }
            else if (!Goto00_ck(pEm, pPl->Pos_x, pPl->Pos_z, 0x200))
            {
                *(LONG*)&pEm->Routine_0 = 0x501;
            }
            else
            {
                *(LONG*)&pEm->Routine_0 = 0x601;
            }
        }
    }
}

static VOID Em20_Dmg_nml30(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!pEm->Routine_3)
    {
        pEm->Routine_3 = 1;
        SET_MOVE(pEm, 22, 15, 3);
        pEm->Damage_cnt &= 0x7F;
    }

    if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x400)))
    {
        Set_dmghit(pEm, 1);
        ((EM20_FREE*)ENEMY_FREE(pEm))->Combo_flg = 0;
        *(LONG*)&pEm->Routine_0 = 0x201;
    }
}

static VOID Em20_Dmg_nml40(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!pEm->Routine_3)
    {
        pEm->Routine_3 = 1;
        pEm->Life = ((G.System_flg & SYS_EASY_MODE) ? Em20_life_easy[Rnd() & 0xF] : Em20_life[Rnd() & 0xF]) + (Rnd() & 3);

        pEm->D_life_u = pEm->D_life_c = pEm->D_life_d = 13;
        pEm->Be_flg &= ~EM_BE_HIT_PART_MASK;
        pEm->Damage_cnt |= 0x80;
    }
}

static VOID Em20_Dmg_combo(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    dmg_combo_tbl[pEm->Routine_2](pEm, Kan, Seq);

    Set_blood(pEm, Rnd() & 0xF, 0);
    Set_blood(pEm, Rnd() & 0xF, 0);
    Set_blood(pEm, Rnd() & 0xF, 5);
}

static VOID Em20_Dmg_combo00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register EM20_FREE* pFp;    // this enemy's EM20_FREE scratch block (ENEMY_FREE(pEm))

    pFp = (EM20_FREE*)ENEMY_FREE(pEm);
    if (pEm->Routine_1 == ITEM_15 || pEm->Routine_1 == ITEM_18)
    {
        pFp->Blood += 3;
        if (!(Rnd() & 3))
        {
            pFp->Blood++;
            Set_blood(pEm, Rnd() & 0xF, (Rnd() & 1) | 2);
        }
    }
    else
    {
        pFp->Blood = 1;
        Set_blood(pEm, 0, 0);
        Snd_se_enem(1, pEm);
    }

    if ((pFp->Combo_flg & 0x7F) == 1)
    {
        if (pFp->Jump_flg)
        {
            *(USHORT*)&pEm->Routine_2 = 1;
        }
        else
        {
            *(USHORT*)&pEm->Routine_2 = 2;
        }
    }
    else
    {
        *(USHORT*)&pEm->Routine_2 = 0x103;
        if (!(pFp->Combo_flg & 0x40))
        {
            SET_MOVE(pEm, 18, 0, pEm->Hokan_flg);
            Snd_se_enem(1, pEm);
            pFp->Combo_flg |= 0x40;
        }

        pEm->Timer2 = 0;
        pFp->Em_next = 1;
    }
    pEm->Timer1 = 0;
}

static VOID Em20_Dmg_combo10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!pEm->Routine_3)
    {
        pEm->Routine_3 = 1;
        Add_speedXZ(pEm, pEm->Timer0 + (Rnd() << 1) - 0x100, 0);
        pEm->Cdir_y += (Rnd() & 0xFF) - 0x80;
    }

    Em20_Dmg_nml10(pEm, Kan, Seq);
}

static VOID Em20_Dmg_combo20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register EM20_FREE* pFp;    // this enemy's EM20_FREE scratch block (ENEMY_FREE(pEm))

    pFp = (EM20_FREE*)ENEMY_FREE(pEm);
    if (!pFp->Em_next)
    {
        Add_speedXZ(pEm, pEm->Timer0);
        Rate_speed_down(pEm, 10, 0);
        if (!pEm->Routine_3)
        {
            pEm->Routine_3 = 1;
            pEm->Cdir_y += (Rnd() & 0xFF) - 0x80;
        }
    }

    if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, pEm->Timer1)))
    {
        *(USHORT*)&pEm->Routine_2 = 3;
        pFp->Combo_flg &= 0xC0;
        pFp->Combo_flg |= 2;
        pEm->Timer2 = 0;
        SET_MOVE(pEm, 18, 0, pEm->Hokan_flg);
    }
}

static VOID Em20_Dmg_combo30(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!*(SCHAR*)&pEm->Timer2)
    {
        pEm->Timer2 = 1;
        if (pEm->Routine_1 != ITEM_12)
        {
            pEm->Spd_x = 40;
            Add_speedXZ(pEm, pEm->Timer0);
            pEm->Cdir_y += (Rnd() & 0xFF) - 0x80;
        }
    }

    Em20_Dmg_nml20(pEm, Kan, Seq);

    if (pEm->Routine_3 >= 2)
    {
        ((EM20_FREE*)ENEMY_FREE(pEm))->Combo_flg &= 0xBF;
    }
}

static VOID Em20_Dmg_gnml(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register ULONG i;    // loop index

    ((EM20_FREE*)ENEMY_FREE(pEm))->Blood = 2 - pEm->Damage_no / 3;
    for (i = 0; i < ((EM20_FREE*)ENEMY_FREE(pEm))->Blood; i++)
    {
        Set_blood(pEm, Rnd() & 0xF, 8);
    }

    pEm->Routine_1 = ITEM_01;
    Em20_Dmg_nml(pEm, Kan, Seq);
}

static VOID Em20_Dmg_fire(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register ULONG i;    // loop index

    ((EM20_FREE*)ENEMY_FREE(pEm))->Blood = 4 - pEm->Damage_no / 3;
    for (i = 0; i < ((EM20_FREE*)ENEMY_FREE(pEm))->Blood; i++)
    {
        Set_blood(pEm, Rnd() & 0xF, 8);
    }

    pEm->Damage_cnt |= 0x80;

    pEm->Routine_1 = ITEM_01;
    Em20_Dmg_nml(pEm, Kan, Seq);
}

static VOID Em20_Dmg_H2SO4(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register ULONG d0;   // random part index (0-15) tinted/splashed by the acid

    d0 = Rnd() & 0xF;

    pEm->pSin_parts_ptr[d0].Poly_rgb = 0x3F2F;

    ((EM20_FREE*)ENEMY_FREE(pEm))->Blood = 1;
    Set_blood(pEm, d0, 9);

    pEm->Routine_1 = ITEM_01;
    Em20_Dmg_nml(pEm, Kan, Seq);
}

static VOID Em20_Dmg_spark(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!pEm->Routine_2)
    {
        Em20_Dmg_nml00(pEm, Kan, Seq);

        ((EM20_FREE*)ENEMY_FREE(pEm))->Blood = 8;
        Set_blood(pEm, Rnd() & 0xF, 11);
        pEm->Timer3 = 0;
    }

    Em20_Dmg_nml(pEm, Kan, Seq);
    if (!(++pEm->Timer3 % 3))
    {
        Set_blood(pEm, Rnd() & 0xF, 11);
        Set_blood(pEm, Rnd() & 0xF, 11);
    }
}

static VOID Em20_Dmg_nml2(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    dmg_nml2_tbl[pEm->Routine_2](pEm, Kan, Seq);
}

static VOID Em20_Dmg_nml2_00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if ((pEm->Be_flg & (EM_BE_HIT_PART1 | EM_BE_HIT_PART2)) && !((EM20_FREE*)ENEMY_FREE(pEm))->Jump_flg)
    {
        ((EM20_FREE*)ENEMY_FREE(pEm))->Jump_flg = 1;
        pEm->Spd_y = -0x8C;
        pEm->Spd_x = 0xF0;
    }
    Em20_Dmg_nml00(pEm, Kan, Seq);
}

static VOID Set_dmghit(ENEMY_WORK* pEm, ULONG Type)
{
    if (!Type)
    {
        pEm->Be_flg &= ~(EM_BE_HIT_PART1 | EM_BE_HIT_PART2);
        pEm->Be_flg |= EM_BE_HIT_PART0;

        pEm->Atd[0].Ofs_y = -500;
        pEm->Atd[0].At_h = 500;
    }
    else
    {
        pEm->Be_flg |= (EM_BE_HIT_PART0 | EM_BE_HIT_PART1);
        pEm->Atd[0].Ofs_y = -1000;
        pEm->Atd[0].At_h = 1000;
    }
}

static VOID Em20_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    em20_die_tbl[pEm->Routine_1 - 1](pEm, Kan, Seq);
}

static VOID Em20_Die_nml(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!pEm->Routine_2)
    {
        die_nml_init[pEm->Routine_1 - 1](pEm, Kan, Seq);
    }
    else
    {
        die_nml_tbl[pEm->Routine_2](pEm, Kan, Seq);
    }
}

static VOID Em20_Die_nml00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register ULONG tmp;   // Combo_flg snapshot (before it's cleared), checked for the mid-combo kill case

    Em_dead_flg_on(pEm);

    tmp = ((EM20_FREE*)ENEMY_FREE(pEm))->Combo_flg & 0x3F;
    ((EM20_FREE*)ENEMY_FREE(pEm))->Combo_flg = 0;
    Em20_Dmg_nml00(pEm, Kan, Seq);

    if (!((EM20_FREE*)ENEMY_FREE(pEm))->No_voice)
    {
        Snd_se_enem(7, pEm);
    }

    if (tmp == 2)
    {
        pEm->Spd_x = 0;
    }
}

static VOID Em20_Die_nml20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!((EM20_FREE*)ENEMY_FREE(pEm))->Em_next)
    {
        Add_speedXZ(pEm, pEm->Timer0);
        Rate_speed_down(pEm, 10, 0);
    }

    if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, pEm->Timer1)))
    {
        if (!pEm->Routine_3)
        {
            pEm->Routine_3 = 1;
            SET_MOVE(pEm, 18, 0, pEm->Hokan_flg);
        }
        else
        {
            *(LONG*)&pEm->Routine_0 = 7;
        }
    }
}

static VOID Em20_Die_bang(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    die_bang_tbl[pEm->Routine_2](pEm, Kan, Seq);

    Set_blood(pEm, 3, 0);
    Set_blood(pEm, 2, 0);
    Set_blood(pEm, 2, (Rnd() & 1) + 1);
}

static VOID Em20_Die_bang00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!((EM20_FREE*)ENEMY_FREE(pEm))->Jump_flg || !((EM20_FREE*)ENEMY_FREE(pEm))->Bang_ok || !(Rnd() & 5) || pEm->Damage_no >= 3)
    {
        pEm->Routine_1 = ITEM_01;
        Em20_Die_nml00(pEm, Kan, Seq);
    }
    else
    {
        Em_dead_flg_on(pEm);
        *(USHORT*)&pEm->Routine_2 = 1;

        Set_head_bomb(pEm);

        if (!((EM20_FREE*)ENEMY_FREE(pEm))->Target_pl)
        {
            Em20_Pl_to_dmg(0, Cdir_ck(pEm, (ENEMY_WORK*)&G.Player));
        }

        ((EM20_FREE*)ENEMY_FREE(pEm))->Blood = 0x12;
        SET_MOVE(pEm, 17, 0, 7);
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x200));
    }
}

static VOID Set_head_bomb(ENEMY_WORK* pEm)
{
    register PARTS_W* pP_ptr;   // walking enemy-part pointer, reused per section below
    register ULONG i;    // loop index

    pEm->Neck_flg |= NECK_FLG_DISABLE;

    for (i = 0; i < 7; i++)
    {
        pP_ptr = &pEm->pSin_parts_ptr[bang_parts_no[i]];
        pP_ptr->Be_flg |= 0x4A;
        pP_ptr->Free[0] = pEm->Cdir_y;
        pP_ptr->Free[4] = 0;
        pP_ptr->Free[2] = 800;
        pP_ptr->Free[1] = -150;
        pP_ptr->Free[3] = 10;
        pP_ptr->Free[6] = -100;
        pP_ptr->Poly_rgb = 0x101040;
    }
}

static VOID Em20_Die_bang10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register EM20_FREE* pFp;    // this enemy's EM20_FREE scratch block (ENEMY_FREE(pEm))

    pFp = (EM20_FREE*)ENEMY_FREE(pEm);

    Add_speedXYZ(pEm, 0, 0);

    if (pFp->Jump_flg)
    {
        if (!pEm->Routine_3)
        {
            if (pEm->L_pl < 1400)
            {
                pEm->Spd_x = 0;
                pEm->Routine_3 = 1;
            }
        }

        pEm->Spd_y += 40;
        if (pEm->Pos_y >= pEm->Ground)
        {
            pEm->Pos_y = pEm->Ground;
            pEm->Spd_y = 0;
            pFp->Jump_flg = 0;
            pEm->Routine_3 = 0;
        }

        if (pEm->Move_cnt != 3)
        {
            Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x200));
        }
    }
    else if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x200)))
    {
        if (!pEm->Routine_3)
        {
            pEm->Routine_3 = 1;
            SET_MOVE(pEm, 18, 0, pEm->Hokan_flg);
        }
        else
        {
            *(LONG*)&pEm->Routine_0 = 7;
        }
    }
}

static VOID Em20_Die_gnml(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    die_gnml_tbl[pEm->Routine_2](pEm, Kan, Seq);

    Set_blood(pEm, 3, 0);
    Set_blood(pEm, 2, 0);
    Set_blood(pEm, 2, (Rnd() & 1) + 1);
}

static VOID Em20_Die_gnml00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;   // walking enemy-part pointer, reused per section below
    register ULONG d0;          // random part index (0-15) for the damage type 9 effect

    if (pEm->Routine_1 == ITEM_09 && pEm->Damage_no >= 3)
    {
        Em20_Die_nml00(pEm, Kan, Seq);
    }
    else
    {
        ((EM20_FREE*)ENEMY_FREE(pEm))->No_voice = 1;
        Em20_Die_nml00(pEm, Kan, Seq);

        Set_head_bomb(pEm);

        if (pEm->Routine_1 == ITEM_09)
        {
            ((EM20_FREE*)ENEMY_FREE(pEm))->Blood = 1;
            d0 = Rnd() & 0xF;
            pP_ptr = &pEm->pSin_parts_ptr[d0];
            if (!(pP_ptr->Be_flg & 0x4A))
            {
                Set_blood(pEm, d0, 7);
            }
        }

        ((EM20_FREE*)ENEMY_FREE(pEm))->Blood = 0x12;
    }
}

static VOID Em20_Die_fire(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;   // walking enemy-part pointer, reused per section below
    register ULONG i;    // loop index

    Em20_Die_nml00(pEm, Kan, Seq);

    if (pEm->Damage_no < 3 || pEm->Routine_1 == ITEM_16)
    {
        ((EM20_FREE*)ENEMY_FREE(pEm))->Blood = 6;
        for (i = 0; i < 6; i++)
        {
            Set_blood(pEm, Rnd() & 0xF, 7);
        }

        for (i = 0; i < 17; i++)
        {
            pP_ptr = &pEm->pSin_parts_ptr[i];
            pP_ptr->Poly_rgb = 0x202020;
        }
    }
}

static VOID Em20_Die_H2SO4(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;   // walking enemy-part pointer, reused per section below
    register ULONG i;    // loop index

    Em20_Die_nml00(pEm, Kan, Seq);

    if (pEm->Damage_no >= 3)
    {
        return;
    }

    for (i = 0; i < 17; i++)
    {
        pP_ptr = &pEm->pSin_parts_ptr[i];
        pP_ptr->Poly_rgb = 0x3F2F;
    }

    ((EM20_FREE*)ENEMY_FREE(pEm))->Blood = 2;
    Set_blood(pEm, Rnd() & 7, 9);
    Set_blood(pEm, (Rnd() & 7) | 8, 10);
}

static VOID Em20_Die_spark(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    die_spark_tbl[pEm->Routine_2](pEm, Kan, Seq);

    if (++pEm->Timer3 & 1)
    {
        Set_blood(pEm, Rnd() & 0xF, 11);
        Set_blood(pEm, Rnd() & 0xF, 11);
    }
}

static VOID Em20_Die_spark00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;   // walking enemy-part pointer, reused per section below
    register ULONG i;    // loop index

    Em20_Die_nml00(pEm, Kan, Seq);

    for (i = 0; i < 17; i++)
    {
        pP_ptr = &pEm->pSin_parts_ptr[i];
        pP_ptr->Poly_rgb = 0x3F203F;
    }

    ((EM20_FREE*)ENEMY_FREE(pEm))->Blood = 0x14;
    pEm->Timer3 = 0;
    Set_blood(pEm, Rnd() & 0xF, 11);
    Set_blood(pEm, Rnd() & 0xF, 12);
    Set_blood(pEm, 1, 12);
}

static VOID Em20_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
}

static VOID Em20_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!pEm->Routine_1)
    {
        pEm->Routine_1 = 1;
        pEm->Be_flg |= EM_BE_DYING;
    }

    Em20_Blood_move(pEm);
}

static VOID Em20_Blood_move(ENEMY_WORK* pEm)
{
    register KAGE_WORK* pKage;   // this enemy's shadow work

    pKage = (KAGE_WORK*)pEm->pKage_work;

    switch (((EM20_FREE*)ENEMY_FREE(pEm))->Kage_routine)
    {
    case 0:
        ((EM20_FREE*)ENEMY_FREE(pEm))->Kage_routine = 1;
        *(ULONG*)&pKage->Prim[0].r0 &= 0xFF000000;
        *(ULONG*)&pKage->Prim[0].r0 |= 0xBFBF10;
        *(ULONG*)&pKage->Prim[1].r0 &= 0xFF000000;
        *(ULONG*)&pKage->Prim[1].r0 |= 0xBFBF10;
        pEm->Timer3 = 90;

    case 1:
        pKage->Half_x += 8;
        pKage->Half_z += 8;
        if (!--pEm->Timer3)
        {
            ((EM20_FREE*)ENEMY_FREE(pEm))->Kage_routine = 2;
        }
        break;

    case 2:
        break;
    }
}

VOID PLDIE_EM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_1)
    {
    case 0:
        pEm->Routine_1 = 1;
        SET_MOVE(pEm, 0, 0, 31);
        pEm->Neck_flg |= NECK_FLG_DISABLE;
        break;

    case 1:
        pEm->Cdir_y += 0x800;
        Null_pos_set(pEm, Kan, Seq, JOINT_FWD);
        pEm->Cdir_y -= 0x800;
        pEm->Pos_y = pEm->Ground;

        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x80)))
        {
            pEm->Routine_1 = 2;
        }
    }
}

static VOID Dog_rot_neck(ENEMY_WORK* pEm)
{
    pEm->Neck_no = 2;
    Rot_neck_em(pEm, pEm->Cdir_y);

    pEm->Neck_no = 3;
    Rot_neck_em(pEm, pEm->Cdir_y);

    pEm->Neck_no = 2;
}

static VOID Rate_speed_up(ENEMY_WORK* pEm, LONG g, LONG limit)
{
    if (pEm->Spd_x < limit)
    {
        pEm->Spd_x += g;
        if (pEm->Spd_x > limit)
        {
            pEm->Spd_x = limit;
        }
    }
}

static VOID Rate_speed_down(ENEMY_WORK* pEm, LONG g, LONG limit)
{
    if (pEm->Spd_x > limit)
    {
        pEm->Spd_x -= g;
        if (pEm->Spd_x < limit)
        {
            pEm->Spd_x = limit;
        }
    }
}

static VOID Set_run_motion(ENEMY_WORK* pEm, SHORT d_tmp)
{
    register UCHAR t_tmp;   // run motion number from mot_tbl, chosen by the sign of d_tmp

    t_tmp = mot_tbl[d_tmp ? ((d_tmp > 0) ? 2 : 0) : 1];

    if (pEm->Move_no != t_tmp)
    {
        pEm->Move_no = t_tmp;
        if (pEm->Hokan_flg < 7)
        {
            pEm->Hokan_flg = 15;
        }
    }
}

static LONG Atck_range_ck(ENEMY_WORK* pEm)
{
    register EM20_FREE* pFp;    // this enemy's EM20_FREE scratch block (ENEMY_FREE(pEm))
    register ENEMY_WORK* pTg;   // target player, viewed as an enemy
    register LONG dist;    // distance to the target player (sub-player's low 30 bits, or L_pl)

    pFp = (EM20_FREE*)ENEMY_FREE(pEm);
    pTg = (((EM20_FREE*)ENEMY_FREE(pEm))->Target_pl) ? G.pEnemy[1] : (ENEMY_WORK*)&G.Player;

    if (pTg->Life < 0)
    {
        return -2;
    }

    dist = (pFp->Target_pl) ? (pEm->L_spl & 0x3FFFFFFF) : pEm->L_pl;
    if (dist < 4000 && pTg->nFloor == pEm->nFloor)
    {
        if (!Dir_pos_ck(&pEm->Pos_x, &pTg->Pos_x, pEm->Cdir_y, 0x100))
        {
            if (pTg->Damage_cnt & 0x80)
            {
                return -4;
            }

            if (pTg->Life < EM20_BITE_DAMAGE + 1 && Cdir_ck(pEm, pTg) && pFp->Stress < 600)
            {
                return -2;
            }

            return 1;
        }

        return -1;
    }
    return 0;
}

static ULONG hit_ck_main(ENEMY_WORK* pEm, LONG pl)
{
    register EM20_FREE* pFp;    // this enemy's EM20_FREE scratch block (ENEMY_FREE(pEm))
    register PARTS_W* pPt;          // bite part (pSin_parts_ptr[4])
    register PLAYER_WORK* pPl;   // target player (main or sub, by pl)
    register LONG range;            // hit radius: 1000 when the target's Life is above EM20_BITE_DAMAGE, else 700
    register LONG life;              // target player's Life snapshot
    register LONG ck;                // Pl_life_down/Spl_life_down result (2 = killed)

    pFp = (EM20_FREE*)ENEMY_FREE(pEm);

    pPt = pEm->pSin_parts_ptr;
    pPt += 4;

    pPl = (pl) ? (PLAYER_WORK*)G.pEnemy[1] : &G.Player;
    life = pPl->Life;
    range = (life >= EM20_BITE_DAMAGE + 1) ? 1000 : 700;
    if (!pFp->Hit_type && !(pPl->Damage_cnt & 0x80))
    {
        if (L_pos_ckXZ((VECTOR*)&pPl->Pos_x, (VECTOR*)pPt->Workm.t, range) && pEm->Ground - 1800 < pEm->Pos_y && pPl->nFloor == pEm->nFloor)
        {
            pFp->Stress = 0;

            if (!pl)
            {
                ck = Pl_life_down(EM20_BITE_DAMAGE, 0);
            }
            else
            {
                ck = Spl_life_down(pEm, EM20_BITE_DAMAGE, 0);
            }

            if (ck == 2 && !Cdir_ck(pEm, (ENEMY_WORK*)pPl) && !pFp->Target_pl && pPl->Id != 15)
            {
                pFp->Hit_type = 2;
                pEm->Spd_x = 0;

                pPl->Be_flg |= (EM_BE_DYING | SC_AT);
                pPl->Damage_cnt = 0xFF;
                pPl->Cdir_y = pEm->Cdir_y + 0x800;
                G.System_flg &= ~SYS_GAME_OVER;
                pEm->Damage_cnt |= 0x80;
            }
            else
            {
                *(USHORT*)&pEm->Routine_2 = 3;
                pFp->Hit_type = 1;

                if (pPl->Life >= 0)
                {
                    Em20_Pl_to_dmg(pl, Cdir_ck(pEm, (ENEMY_WORK*)pPl));
                }
                else
                {
                    Em20_Pl_to_die(pl);
                    pEm->Be_flg |= EM_BE_DYING;
                }
            }
        }
    }

    return pFp->Hit_type;
}

static ULONG Atck_hit_ck(ENEMY_WORK* pEm)
{
    if (((EM20_FREE*)ENEMY_FREE(pEm))->No_hit)
    {
        return 0;
    }

    if (hit_ck_main(pEm, 0))
    {
        return ((EM20_FREE*)ENEMY_FREE(pEm))->Hit_type;
    }

    if (G.Status_flg & STAT_SUB_PLAYER)
    {
        if (hit_ck_main(pEm, 1))
        {
            return ((EM20_FREE*)ENEMY_FREE(pEm))->Hit_type;
        }
    }

    return 0;
}

static VOID Set_blood(ENEMY_WORK* pEm, UCHAR parts, UCHAR type)
{
    register PARTS_W* pP_ptr;   // blood-effect part (pTg->pSin_parts_ptr[parts])
    register EM20_FREE* pFp;    // this enemy's EM20_FREE scratch block (ENEMY_FREE(pEm))
    register ENEMY_WORK* pTg;   // effect origin: the player (type 4) or this enemy, viewed as an enemy
    SVECTOR Sv;                      // Esp_call position, or a zero offset with the part matrix
    register LONG dir;              // blood-effect direction: pTg's facing plus a random spread from tbl->Dir
    register LONG Id;                 // blood_id_tbl entry's effect id (tbl->Id & BLOOD_ID_MASK)
    register BLOOD_DIR_TBL* tbl;    // blood_id_tbl[type] row for this blood kind

    pFp = (EM20_FREE*)ENEMY_FREE(pEm);
    if (pFp->Blood)
    {
        tbl = &blood_id_tbl[type];
        pTg = (ENEMY_WORK*)&G.Player;
        if (type != 4)
        {
            pTg = pEm;
        }
        dir = pTg->Cdir_y + (Rnd() & (tbl->Dir * 2 - 1)) - tbl->Dir;

        pP_ptr = pTg->pSin_parts_ptr;
        pP_ptr += parts & 0x7F;

        Id = tbl->Id & BLOOD_ID_MASK;

        if (tbl->Id & BLOOD_ID_ON_PART)
        {
            Sv.vx = 0;
            Sv.vy = 0;
            Sv.vz = 0;
            Esp_call(ESP_BIT(Id, tbl->Type, tbl->Zoom), dir, &pP_ptr->Workm, &Sv);
        }
        else
        {
            Sv.vx = pP_ptr->Workm.t[0];
            Sv.vy = pP_ptr->Workm.t[1];
            Sv.vz = pP_ptr->Workm.t[2];
            Esp_call(ESP_BIT(Id, tbl->Type, tbl->Zoom), dir, &GsIDMATRIX, &Sv);
        }
        pFp->Blood--;
    }
}

static VOID Em20_Pl_to_dmg(ULONG pl, UCHAR dir)
{
    register PLAYER_WORK* pPl;   // target player (main or sub)

    pPl = (pl) ? (PLAYER_WORK*)G.pEnemy[1] : &G.Player;

    pPl->Routine_0 = 2;
    pPl->Routine_1 = dir + 2;
    pPl->Routine_2 = 0;
    pPl->Routine_3 = 0;

    pPl->Damage_cnt |= 0x80;
}

static VOID Em20_Pl_to_die(ULONG pl)
{
    register PLAYER_WORK* pPl;   // target player (main or sub)

    pPl = &G.Player;
    if (pl)
    {
        pPl = (PLAYER_WORK*)G.pEnemy[1];
    }

    pPl->Routine_0 = 3;
    pPl->Routine_1 = 0;
    pPl->Routine_2 = 0;
    pPl->Routine_3 = 0;
}

static VOID Ck_Floor(ENEMY_WORK* pEm)
{
    if (G.Player.nFloor != pEm->nFloor)
    {
        pEm->Routine_1 = 9;
        *(USHORT*)&pEm->Routine_2 = 0;
        G.Room_enemy_flg &= 0xFFDF;
    }
}

static VOID Ck_Died(ENEMY_WORK* pEm)
{
    if (G.Room_enemy_flg & 0x40)
    {
        pEm->Routine_1 = 11;
        *(USHORT*)&pEm->Routine_2 = 0;
    }
}

static ENEMY_WORK* Get_target_pl(ENEMY_WORK* pEm)
{
    register ENEMY_WORK* pTg;   // target player, viewed as an enemy

    pTg = (ENEMY_WORK*)&G.Player;
    ((EM20_FREE*)ENEMY_FREE(pEm))->Target_pl = 0;

    if (G.Status_flg & STAT_SUB_PLAYER)
    {
        if ((pEm->L_spl & 0xC0000000) == 0x40000000)
        {
            pTg = G.pEnemy[1];
            ((EM20_FREE*)ENEMY_FREE(pEm))->Target_pl = 1;
        }
        if ((pEm->L_spl & 0xC0000000) == 0x80000000 && (pEm->L_spl & 0x3FFFFFFF) < pEm->L_pl)
        {
            if (G.pEnemy[1]->Life >= 21)
            {
                pTg = G.pEnemy[1];
                ((EM20_FREE*)ENEMY_FREE(pEm))->Target_pl = 1;
            }
        }
    }

    return pTg;
}
