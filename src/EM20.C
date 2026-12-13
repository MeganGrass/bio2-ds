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

#define ROOT_CK_TU_ALT_DECL          // ROOT_CK.H: INT return types
#define EM_SUB_TU_RND_ALT_DECL       // EM_SUB.H: Rnd returns INT
#define EM_SUB_TU_CDIR_CK_ALT_DECL   // EM_SUB.H: Cdir_ck takes VOID* and returns INT
#include "EM20.H"
#include <LIBGS.H>
#include "EM_SUB.H"
#include "EM_SUB2.H"
#include "ESP.H"
#include "JOINT.H"
#include "MD_SUB.H"
#include "MAIN.H"
#include "OBA.H"
#include "PAD.H"
#include "PLAYER.H"
#include "ROOM.H"
#include "ROOT_CK.H"
#include "SCA.H"
#include "SND.H"
#include "SPL_AUTO.H"
#include "MATRIX.H"
#include "EM\EM_BE.H"
#include "FLAG\FLAG_ROOM_EM.H"
#include "FLAG\FLAG_ROOM_PL.H"
#include "FLAG\FLAG_ANIM.H"
#include "FLAG\FLAG_STATUS.H"
#include "FLAG\FLAG_STOP.H"
#include "FLAG\FLAG_SYSTEM.H"
#include "ITEM\ITEM.H"
#include "PL\PL_BE.H"
#include "PL\PL_ID.H"

// life by Rnd() & 0xF, normal difficulty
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

// life by Rnd() & 0xF, easy difficulty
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

static USHORT Em23_life = 0x12C;         // unused
static USHORT Em23_life_easy = 0x12C;    // unused

// unused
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

// unused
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

static USHORT Em2b_life = 0xFA;          // unused
static USHORT Em2b_life_easy = 0xC8;     // unused

// life used instead of Em20_life when SYS_WESTERN_VER is set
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

// life used instead of Em20_life_easy when SYS_WESTERN_VER is set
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

static USHORT Em23_life_flg40 = 0xF0;         // unused
static USHORT Em23_life_easy_flg40 = 0xF0;    // unused

// unused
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

// unused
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

static USHORT Em2b_life_flg40 = 0xFA;         // unused
static USHORT Em2b_life_easy_flg40 = 0xC8;    // unused

// Blood and Fix_cnt counts, by Rnd() & 7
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

// Timer0 frames, by Rnd() & 7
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

// Timer0 and No_atck frames, by Rnd() & 7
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

// Routine_0 dispatch
static CODE_PTR Em20_routine_0[8] =
{
    &Em20_Init,        // EM_R0_INIT //
    &Em20_Move,        // EM_R0_MOVE //
    &Em20_Damage,      // EM_R0_DAMAGE //
    &Em20_Die,         // EM_R0_DIE //
    &Em20_Scenario,    // EM_R0_SCENARIO //
    0,                 // 5 //
    0,                 // 6 //
    &Em20_Dead         // EM_R0_DEAD //
};

// Routine_1 start value by Type & TYPE_DOG_RTN_MASK
static UCHAR em20_routine_tbl[12] =
{
    EM20_R1_WALK,      // 0 // TYPE_DOG_WALK
    EM20_R1_APPROACH,  // 1 // TYPE_DOG_YORI
    EM20_R1_RUN,       // 2 // TYPE_DOG_RUN
    EM20_R1_SLEEP,     // 3 // TYPE_DOG_SLEEP (low code)
    EM20_R1_WALK2,     // 4 // TYPE_DOG_WALK2
    EM20_R1_EAT,       // 5 // TYPE_DOG_EAT
    EM20_R1_RUSH,      // 6 // TYPE_DOG_RUSH
    EM20_R1_HOUSE,     // 7 // TYPE_DOG_HOUSE
    EM20_R1_BODYSLAM,  // 8 // TYPE_DOG_HOUSE_LEAP
    EM20_R1_WALK,      // 9 // TYPE_DOG_OUTSIDE
    EM20_R1_WALK,      // 10 //
    EM20_R1_WALK       // 11 //
};

// Routine_1 dispatch in Em20_Move
static CODE_PTR em20_move_tbl[17] =
{
    &Em20_Move_walk,         // EM20_R1_WALK //
    &Em20_Move_yori,         // EM20_R1_APPROACH //
    &Em20_Move_run,          // EM20_R1_RUN //
    &Em20_Move_atck,         // EM20_R1_ATTACK //
    &Em20_Move_sleep,        // EM20_R1_SLEEP //
    &Em20_Move_ikaku,        // EM20_R1_THREAT //
    &Em20_Move_back,         // EM20_R1_BACK //
    &Em20_Move_critical,     // EM20_R1_CRITICAL //
    &Em20_Move_escape,       // EM20_R1_ESCAPE //
    &Em20_Move_floorout,     // EM20_R1_FLOOROUT //
    &Em20_Move_walk2,        // EM20_R1_WALK2 //
    &Em20_Move_died,         // EM20_R1_DIED //
    &Em20_Move_eat,          // EM20_R1_EAT //
    &Em20_Move_house,        // EM20_R1_HOUSE //
    &Em20_Move_rush,         // EM20_R1_RUSH //
    &Em20_Move_bodyatck,     // EM20_R1_BODYSLAM //
    &Em20_Move_jumpin        // EM20_R1_JUMPIN //
};

// Yori_fx and Yori_fz offsets, by Rnd() & 7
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
    &Em20_Mv_run00,    // RNO_INIT //
    &Em20_Mv_run10,    // EM20_RUN_CHASE //
    &Em20_Mv_run20,    // EM20_RUN_SKID //
    &Em20_Mv_run30     // EM20_RUN_AREA //
};

// Dash_turn by Rnd() & 7 when another enemy with id 0x20 is active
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
    &Em20_Mv_atck00,    // RNO_INIT //
    &Em20_Mv_atck10,    // EM20_ATCK_FLIGHT //
    &Em20_Mv_atck20,    // EM20_ATCK_LAND //
    &Em20_Mv_atck30     // EM20_ATCK_REBOUND //
};

// Routine_2 dispatch for Em20_Move_sleep
static CODE_PTR move_sleep_tbl[4] =
{
    &Em20_Mv_sleep00,    // RNO_INIT //
    &Em20_Mv_sleep10,    // EM20_SLEEP_WAIT //
    &Em20_Mv_sleep20,    // EM20_SLEEP_RISE //
    &Em20_Mv_sleep30     // EM20_SLEEP_IDLE //
};

// player parts marked with PARTS_BE_COLOR_PLUS in the critical bite
static UCHAR pl_chi_parts[4] =
{
    8,     // 0 //
    0,     // 1 //
    9,     // 2 //
    12     // 3 //
};

// motion numbers of Em20_mv_house00, by Rnd() & 7
static UCHAR house_mot_rnd[8] =
{
    EM20_MOT_HOUSE_WALK,    // 0 //
    26,                     // 1 //
    EM20_MOT_HOUSE_WALK,    // 2 //
    26,                     // 3 //
    26,                     // 4 //
    26,                     // 5 //
    EM20_MOT_HOUSE_WALK,    // 6 //
    26                      // 7 //
};

// Routine_2 dispatch for Em20_Move_rush
static CODE_PTR move_rush_tbl[3] =
{
    &Em20_Mv_rush00,    // RNO_INIT //
    &Em20_Mv_rush10,    // EM20_RUSH_FLIGHT //
    &Em20_Mv_rush20     // EM20_RUSH_LAND //
};

// Routine_2 dispatch for Em20_Move_bodyatck; entry 0 is the rush wind-up
static CODE_PTR move_bodyatck_tbl[4] =
{
    &Em20_Mv_rush00,        // RNO_INIT //
    &Em20_Mv_bodyatck10,    // EM20_RUSH_FLIGHT //
    &Em20_Mv_bodyatck20,    // EM20_RUSH_LAND //
    &Em20_Mv_bodyatck30     // EM20_RUSH_REBOUND //
};

// Routine_2 dispatch for Em20_Move_jumpin; entry 1 is the rush flight
static CODE_PTR move_jumpin_tbl[3] =
{
    &Em20_Mv_jumpin00,    // RNO_INIT //
    &Em20_Mv_rush10,      // EM20_RUSH_FLIGHT //
    &Em20_Mv_jumpin20     // EM20_RUSH_LAND //
};

// Em20_Damage dispatch by Routine_1 - 1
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
    &Em20_Dmg_nml00,    // RNO_INIT //
    &Em20_Dmg_nml10,    // EM20_DMG_AIR //
    &Em20_Dmg_nml20,    // EM20_DMG_SLIDE //
    &Em20_Dmg_nml30,    // EM20_DMG_QUICK_UP //
    &Em20_Dmg_nml40     // EM20_DMG_REVIVE //
};

// random offset of the knockback direction in Timer0, by Rnd() & 7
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
    &Em20_Dmg_combo00,    // RNO_INIT //
    &Em20_Dmg_combo10,    // EM20_CMB_AIR //
    &Em20_Dmg_combo20,    // EM20_CMB_SLIDE //
    &Em20_Dmg_combo30     // EM20_CMB_DOWN //
};

// Routine_2 dispatch for Em20_Dmg_nml2
static CODE_PTR dmg_nml2_tbl[5] =
{
    &Em20_Dmg_nml2_00,    // RNO_INIT //
    &Em20_Dmg_nml10,      // EM20_DMG_AIR //
    &Em20_Dmg_nml20,      // EM20_DMG_SLIDE //
    &Em20_Dmg_nml30,      // EM20_DMG_QUICK_UP //
    &Em20_Dmg_nml40       // EM20_DMG_REVIVE //
};

// Em20_Die dispatch by Routine_1 - 1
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

// Em20_Die_nml dispatch by Routine_1 - 1 while Routine_2 is RNO_INIT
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

// Em20_Die_nml dispatch by Routine_2 once it is nonzero
static CODE_PTR die_nml_tbl[4] =
{
    &Em20_Die_nml00,    // RNO_INIT //
    &Em20_Dmg_nml10,    // EM20_DIE_AIR //
    &Em20_Die_nml20,    // EM20_DIE_SLIDE //
    &Em20_Dmg_nml40     // EM20_DIE_REVIVE //
};

// Routine_2 dispatch for Em20_Die_bang
static CODE_PTR die_bang_tbl[2] =
{
    &Em20_Die_bang00,    // RNO_INIT //
    &Em20_Die_bang10     // EM20_BANG_FALL //
};

// parts broken off by Set_head_bomb (first 7 entries)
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
    &Em20_Die_gnml00,    // RNO_INIT //
    &Em20_Dmg_nml10,     // EM20_DIE_AIR //
    &Em20_Die_nml20,     // EM20_DIE_SLIDE //
    &Em20_Dmg_nml40      // EM20_DIE_REVIVE //
};

// Routine_2 dispatch for Em20_Die_spark
static CODE_PTR die_spark_tbl[4] =
{
    &Em20_Die_spark00,    // RNO_INIT //
    &Em20_Dmg_nml10,      // EM20_DIE_AIR //
    &Em20_Die_nml20,      // EM20_DIE_SLIDE //
    &Em20_Dmg_nml40       // EM20_DIE_REVIVE //
};

// Set_run_motion motion numbers: [0] negative turn, [1] no turn, [2] positive turn; [3] unused
static UCHAR mot_tbl[4] =
{
    EM20_MOT_RUN_TURN_N,    // 0 //
    EM20_MOT_RUN,           // 1 //
    EM20_MOT_RUN_TURN_P,    // 2 //
    0                       // 3 //
};

// { Id, Type, Dir, Zoom } of the Set_blood effects, by its type argument
static BLOOD_DIR_TBL blood_id_tbl[13] =
{
    { 0,                    ESP_TYPE(1, 0), 0,        ONE    }, // 0 //
    { 9,                    ESP_TYPE(0, 0), ANGLE_45, 0x800  }, // 1 //
    { 9,                    ESP_TYPE(1, 0), ANGLE_45, 0x800  }, // 2 //
    { 9,                    ESP_TYPE(2, 0), ANGLE_45, 0x800  }, // 3 //
    { 0,                    ESP_TYPE(1, 0), ANGLE_90, ONE    }, // 4 //
    { 0,                    ESP_TYPE(1, 0), ANGLE_45, ONE    }, // 5 //
    { 0,                    ESP_TYPE(5, 2), 0,        0x400  }, // 6 //
    { BLOOD_ID_ON_PART | 5, ESP_TYPE(3, 0), 0,        ONE    }, // 7 //
    { BLOOD_ID_ON_PART | 5, ESP_TYPE(4, 0), 0,        ONE    }, // 8 //
    { BLOOD_ID_ON_PART | 4, ESP_TYPE(7, 1), 0,        0x1400 }, // 9 //
    { BLOOD_ID_ON_PART | 4, ESP_TYPE(7, 1), 0,        0xC00  }, // 10 //
    { BLOOD_ID_ON_PART | 6, ESP_TYPE(0, 0), 0,        ONE    }, // 11 //
    { BLOOD_ID_ON_PART | 4, ESP_TYPE(4, 1), 0,        ONE    }  // 12 //
};

VOID EM_MAIN(ENEMY_WORK* pEm)
{
    if (!StopFlag(STOP_EM))
    {
        if (pEm->Damage_cnt & DAMAGE_CNT_MASK)
        {
            pEm->Damage_cnt--;
        }

        if (((EM20_FREE*)EmFree(pEm))->No_fire)
        {
            ((EM20_FREE*)EmFree(pEm))->No_fire--;
        }

        Em20_routine_0[pEm->Routine_0](pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr);

        Oba_ck_em(pEm);
        Sca_ck_em(pEm, SCA_EM);

        if ((pEm->Pos_x == pEm->Old_x && pEm->Pos_z == pEm->Old_z) || pEm->At_em_no != 0xFF)
        {
            ((EM20_FREE*)EmFree(pEm))->Stay++;
        }
        else
        {
            ((EM20_FREE*)EmFree(pEm))->Stay = 0;
        }
    }
}

static VOID Em20_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;
    register EM20_FREE* pFp;
    register ULONG i;

    *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM20_R1_WALK, RNO_INIT);

    pFp = (EM20_FREE*)EmFree(pEm);

    pEm->Damage_flg = 0;
    pEm->Sce_flg = SCE_FLG_CLEAR;
    pEm->Down_cnt = 0;
    for (i = 0; i < 12; i++) // 12 words from Free[1]; the last is past Free[]
    {
        EmFree(pEm)[i] = 0;
    }

    if (SysFlag(SYS_WESTERN_VER))
    {
        pEm->Life = (SysFlag(SYS_EASY_MODE) ? Em20_life_easy_flg40[Rnd() & 0xF] : Em20_life_flg40[Rnd() & 0xF]) + (Rnd() & 3);
    }
    else
    {
        pEm->Life = (SysFlag(SYS_EASY_MODE) ? Em20_life_easy[Rnd() & 0xF] : Em20_life[Rnd() & 0xF]) + (Rnd() & 3);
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
        PartsNeck(pP_ptr)->N_rot_y = 0;
        PartsNeck(pP_ptr)->N_rot_z = 0;
        PartsNeck(pP_ptr)->Add_dir_y = 0x20;
        PartsNeck(pP_ptr)->Add_dir_z = 0;
        PartsNeck(pP_ptr)->L_rot_y = 0x180;
        PartsNeck(pP_ptr)->L_rot_z = 0x80;
    }

    pEm->Spd_x = 0;
    pEm->Spd_y = 0;
    pEm->Spd_z = 0;

    pEm->Routine_1 = em20_routine_tbl[pEm->Type & TYPE_DOG_RTN_MASK];
    switch (pEm->Type)
    {
    case TYPE_DOG_WALK: case TYPE_DOG_YORI: case TYPE_DOG_WALK2:

        SetMove(pEm, 1, Rnd() & 0x3F, 15);

        pEm->Be_flg |= (EM_BE_HIT_PART0 | EM_BE_HIT_PART1);
        break;

    case TYPE_DOG_RUN: case TYPE_DOG_RUSH:

        SetMove(pEm, EM20_MOT_RUN, Rnd() & 0xF, 15);

        pEm->Be_flg |= (EM_BE_HIT_PART0 | EM_BE_HIT_PART1);
        break;

    case TYPE_DOG_SLEEP:
        SetMove(pEm, 6, 0, 15);
        pEm->Be_flg |= EM_BE_HIT_PART0;
        break;

    case TYPE_DOG_HOUSE:
        SetMove(pEm, EM20_MOT_HOUSE_WALK, Rnd() & 0x1F, 15);
        pEm->Timer2 = (Rnd() & 3) + 1;
        pEm->Neck_flg &= ~NECK_FLG_LOCK_BODY_YAW;
        pFp->House_flg = 1;
        pEm->Routine_3 = EM20_HOUSE_PLAY;

    case TYPE_DOG_HOUSE_LEAP:
        SetMove(pEm, 0, 0, 15);
        pFp->House_flg = 1;
        pEm->Be_flg |= EM_BE_HIT_PART1;
        break;

    case TYPE_DOG_OUTSIDE:
        SetMove(pEm, 1, Rnd() & 0x3F, 15);
        pFp->Outside = 1;

    default:
        pEm->Be_flg |= (EM_BE_HIT_PART0 | EM_BE_HIT_PART1);
    }

    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);

    G.pPldie_Em[16] = PLDIE_EM;
}

static VOID Em20_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    em20_move_tbl[pEm->Routine_1](pEm, Kan, Seq);

    if (MoveFlag(pEm, EM20_SEQ_SE8))
    {
        Snd_se_enem(8, pEm);
    }
}

static ULONG Em20_rndwalk(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register EM20_FREE* pFp;
    register ULONG ck = 0;   // Root_ck result, returned

    pFp = (EM20_FREE*)EmFree(pEm);

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        pEm->Routine_2 = EM20_WANDER_STEP;
        pEm->Spd_x = 30;
        pEm->Spd_z = 0;
        pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW;
        pEm->Be_flg &= ~EM_BE_HIT_PART2;
        pEm->Be_flg |= EM_BE_HIT_PART0;
        pFp->Jump_flg = 0;
        pFp->House_flg = 0;
        pEm->Damage_cnt &= ~DAMAGE_CNT_HOLD;
        break;

    case EM20_WANDER_STEP:
        Add_speedXZ(pEm, 0);
        if (pEm->Sca_info & SCA_HIT_SOLID)
        {
            pEm->Routine_2 = !(Rnd() & 0x1F) ? EM20_WANDER_WAIT : EM20_WANDER_AREA;

            pFp->Area_keep = Rnd_area();
            if (pEm->Routine_2 == EM20_WANDER_WAIT)
            {
                pEm->Timer1 = 90;
                SetMove(pEm, 0, 0, 15);
            }
        }
        break;

    case EM20_WANDER_WAIT:
        if (--pEm->Timer1 == 0)
        {
            pEm->Routine_2 = EM20_WANDER_AREA;
            SetMove(pEm, 1, 0, 15);
        }
        break;

    case EM20_WANDER_AREA:
        ck = Root_ck(pEm, 0, pFp->Area_keep, 1);
        Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x10);
        Add_speedXZ(pEm, 0);
        if (!(pEm->Sca_info & SCA_HIT_SOLID))
        {
            pEm->Routine_2 = EM20_WANDER_STEP;
        }
    }

    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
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
    register ULONG ck;   // Em20_rndwalk result

    ck = Em20_rndwalk(pEm, Kan, Seq);

    if (G.Player.nFloor == pEm->nFloor)
    {
        if (pEm->L_pl < 4000 || ck == 1 || (G.Room_enemy_flg & ROOM_EF_05))
        {
            pEm->Routine_1 = EM20_R1_APPROACH;
            *(USHORT*)&pEm->Routine_2 = RNO_INIT;
        }
        else if (G.Room_player_flg & ROOM_PF_STATE_A)
        {
            pEm->Routine_1 = EM20_R1_RUN;
            *(USHORT*)&pEm->Routine_2 = RNO_INIT;
        }
    }

    Ck_Died(pEm);
}

static VOID Em20_Move_yori(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register ENEMY_WORK* pTg;   // target player
    VECTOR targ;                // Root_ck goal: target position plus the Yori_fx/Yori_fz offset
    SHORT d;                    // turn step toward Dest_x/z

    if (pEm->Routine_2 == RNO_INIT)
    {
        pEm->Routine_2 = EM20_APPROACH_STEP;
        pEm->Spd_x = 30;
        pEm->Spd_z = 0;
        pEm->Neck_flg &= ~NECK_FLG_LOCK_BODY_YAW;
        pEm->Timer2 = 0;
        ((EM20_FREE*)EmFree(pEm))->Jump_flg = 0;
        ((EM20_FREE*)EmFree(pEm))->House_flg = 0;
        pEm->Damage_cnt &= ~DAMAGE_CNT_HOLD;

        pEm->Be_flg &= ~EM_BE_HIT_PART2;
        pEm->Be_flg |= EM_BE_HIT_PART0;

        ((EM20_FREE*)EmFree(pEm))->Yori_fx = yori_ofs[Rnd() & 7];
        ((EM20_FREE*)EmFree(pEm))->Yori_fz = yori_ofs[Rnd() & 7];
    }

    pTg = Get_target_pl(pEm);
    targ.vx = pTg->Pos_x + ((EM20_FREE*)EmFree(pEm))->Yori_fx;
    targ.vy = pTg->Pos_y;
    targ.vz = pTg->Pos_z + ((EM20_FREE*)EmFree(pEm))->Yori_fz;
    Root_ck(pEm, &targ, 0, 0);
    d = Goto00_ck(pEm, pEm->Dest_x, pEm->Dest_z, 0x10);
    pEm->Cdir_y += d;
    Add_speedXZ(pEm, 0);

    if (pEm->L_pl < 3000)
    {
        pEm->Timer2++;

        if (G.Room_player_flg & ROOM_PF_LOUD_STEP)
        {
            pEm->Timer2 += 20;
        }

        if (!Dir_pos_ck(&pEm->Pos_x, &pTg->Pos_x, pEm->Cdir_y, 0x80) && pEm->L_pl > 600)
        {
            pEm->Routine_1 = EM20_R1_ATTACK;
            *(USHORT*)&pEm->Routine_2 = RNO_INIT;
        }
    }
    else
    {
        if (*(SCHAR*)&pEm->Timer2)
        {
            pEm->Timer2--;
        }

        if (!Dir_pos_ck(&pEm->Pos_x, &pTg->Pos_x, pEm->Cdir_y, 0x80) && (G.Room_player_flg & ROOM_PF_LOUD_STEP))
        {
            pEm->Timer2 += 20;
        }
    }

    if ((SCHAR)pEm->Timer2 > 64 || (G.Room_player_flg & ROOM_PF_STATE_A) || (G.Room_enemy_flg & ROOM_EF_05))
    {
        pEm->Routine_1 = EM20_R1_RUN;
        *(USHORT*)&pEm->Routine_2 = RNO_INIT;
        pEm->Timer2 = 0;
    }

    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
    Dog_rot_neck(pEm);

    if (!((EM20_FREE*)EmFree(pEm))->Blood && !(Rnd() & 0x3F))
    {
        ((EM20_FREE*)EmFree(pEm))->Blood = em20_time_tbl00[Rnd() & 7];
    }

    Set_blood(pEm, 4, 6);

    Ck_Floor(pEm);
    Ck_Died(pEm);
}

static VOID Em20_Move_run(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    move_run_tbl[pEm->Routine_2](pEm, Kan, Seq);

    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);

    Dog_rot_neck(pEm);

    Ck_Floor(pEm);
    Ck_Died(pEm);
}

static VOID Em20_Mv_run00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    pEm->Routine_2 = EM20_RUN_CHASE;

    SetMove(pEm, EM20_MOT_RUN, 0, 15);

    ((EM20_FREE*)EmFree(pEm))->No_hit = 0;
    ((EM20_FREE*)EmFree(pEm))->Jump_flg = 0;
    ((EM20_FREE*)EmFree(pEm))->House_flg = 0;
    pEm->Damage_cnt &= ~DAMAGE_CNT_HOLD;

    pEm->Neck_flg &= ~NECK_FLG_LOCK_BODY_YAW;

    pEm->Be_flg &= ~EM_BE_HIT_PART2;
    pEm->Be_flg |= (EM_BE_HIT_PART0 | EM_BE_HIT_PART1);

    ((EM20_FREE*)EmFree(pEm))->Dash_turn = 0x60;
    if (Ck_em_id(pEm, 0, 0x20, 0))
    {
        ((EM20_FREE*)EmFree(pEm))->Dash_turn = dash_turn_rnd[Rnd() & 7];
    }

    if (((EM20_FREE*)EmFree(pEm))->Outside)
    {
        *(USHORT*)&pEm->Routine_2 = SetActorSubState(EM20_RUN_AREA, RNO_INIT);
        ((EM20_FREE*)EmFree(pEm))->Area_keep = Rnd_area();
        ((EM20_FREE*)EmFree(pEm))->No_hit = 1;
        ((EM20_FREE*)EmFree(pEm))->Stay = 0;
        pEm->Timer1 = 0;
    }
}

static VOID Em20_Mv_run10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register EM20_FREE* pFp;
    register ENEMY_WORK* pTg;   // target player
    register LONG ck;           // Atck_range_ck result
    register LONG d_tmp = 0;    // turn step toward the target

    Rate_speed_up(pEm, 40, 240);
    pFp = (EM20_FREE*)EmFree(pEm);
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
        if (!--pFp->Fix_cnt || (pEm->Sca_info & SCA_HIT_SOLID))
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
                pEm->Routine_1 = EM20_R1_ESCAPE;
                *(USHORT*)&pEm->Routine_2 = RNO_INIT;
                return;
            }
            if (ck == -4)
            {
                pFp->Spin_flg = 1;
            }
        }
        else
        {
            pEm->Routine_1 = EM20_R1_ATTACK;

            *(USHORT*)&pEm->Routine_2 = RNO_INIT;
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
        *(USHORT*)&pEm->Routine_2 = SetActorSubState(EM20_RUN_SKID, RNO_INIT);
    }
}

static VOID Em20_Mv_run20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register USHORT dir;   // turn step toward Dest_x/z
    ENEMY_WORK* pTg;       // target player

    if (!pEm->Routine_3)
    {
        pEm->Routine_3 = EM20_SKID_SLOW;
        pEm->Timer0 = 0;
    }

    pTg = Get_target_pl(pEm);
    Root_ck(pEm, &pTg->Pos_x, 0, 0);
    dir = Goto00_ck(pEm, pEm->Dest_x, pEm->Dest_z, 0x60);

    Add_speedXZ(pEm, -pEm->Timer0);
    Set_run_motion(pEm, dir);

    if (pEm->Routine_3 == EM20_SKID_SLOW)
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
    if ((pEm->Timer0 >= 0 ? pEm->Timer0 : -pEm->Timer0) >= ANGLE_180 || !dir)
    {
        pEm->Routine_2 = EM20_RUN_CHASE;
    }
}

static VOID Em20_Mv_run30(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register EM20_FREE* pFp;
    register PLAYER_WORK* pTg;   // target player (main or sub)
    register LONG ck;            // Root_ck result, then Area_keep's old value
    register LONG d0;            // turn step toward Dest_x/z
    register LONG d1;            // turn step toward the target (its Pos_y used as z); 0 allows an attack

    pFp = (EM20_FREE*)EmFree(pEm);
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
    else if (((EM20_FREE*)EmFree(pEm))->Stay >= 16)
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
        pEm->Routine_3 = EM20_AREA_SET;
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
        pEm->Routine_1 = EM20_R1_ATTACK;
        *(USHORT*)&pEm->Routine_2 = RNO_INIT;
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
        pEm->Routine_3 = EM20_WINDUP_RUN;

        Jump_set(pEm, 0x41, -0x118);

        pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW;

        if (pEm->Move_no == EM20_MOT_RUN_TURN_P)
        {
            pEm->Cdir_y -= 0x20;
        }
        else
        {
            if (pEm->Move_no == EM20_MOT_RUN_TURN_N)
            {
                pEm->Cdir_y += 0x20;
            }
        }
    }

    Add_speedXZ(pEm, 0);

    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);

    if (!--pEm->Timer0)
    {
        *(USHORT*)&pEm->Routine_2 = SetActorSubState(EM20_ATCK_FLIGHT, RNO_INIT);

        pEm->Spd_x = 0x118;
        ((EM20_FREE*)EmFree(pEm))->Jump_flg = 1;
        ((EM20_FREE*)EmFree(pEm))->Bang_ok = 1;

        pEm->Be_flg |= EM_BE_HIT_PART2;
        pEm->Be_flg &= ~EM_BE_HIT_PART0;

        Snd_se_enem(3, pEm);
        G.Room_enemy_flg |= ROOM_EF_05;
    }
}

static VOID Jump_set(ENEMY_WORK* pEm, LONG spd_x, LONG spd_y)
{
    pEm->Spd_x = spd_x;
    pEm->Spd_y = spd_y;
    pEm->Timer0 = 8;

    SetMove(pEm, 20, 0, 7);

    pEm->Be_flg &= ~EM_BE_HIT_PART2;
    pEm->Be_flg |= EM_BE_HIT_PART0;

    ((EM20_FREE*)EmFree(pEm))->Hit_type = 0;
    ((EM20_FREE*)EmFree(pEm))->Blood = 0;
}

static VOID Em20_Mv_atck10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register LONG ck;    // Em20_Mv_jump10 result: >0 hit, <0 stopped rising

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
            if (((EM20_FREE*)EmFree(pEm))->Hit_type == 2)
            {
                pEm->Routine_1 = EM20_R1_CRITICAL;
                *(USHORT*)&pEm->Routine_2 = RNO_INIT;
                return;
            }
            *(USHORT*)&pEm->Routine_2 = SetActorSubState(EM20_ATCK_LAND, RNO_INIT);
            SetMove(pEm, 21, 0, 15);
            JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
            ((EM20_FREE*)EmFree(pEm))->Stress += 20;
            ((EM20_FREE*)EmFree(pEm))->Bang_ok = 0;
        }
    }
}

static LONG Em20_Mv_jump10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register LONG d0;    // 1 hit, -1 stopped rising without a hit, else 0

    Add_speedXYZ(pEm, 0, 0);
    pEm->Spd_y += 40;

    d0 = Atck_hit_ck(pEm) == 1;

    if (pEm->Spd_y >= 0 && !d0)
    {
        d0 = -1;
    }
    else if (pEm->Move_cnt)
    {
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
    }

    return d0;
}

static VOID Em20_Mv_atck20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (Em20_Mv_jump20(pEm, Kan, Seq))
    {
        pEm->Routine_1 = EM20_R1_RUN;
        *(USHORT*)&pEm->Routine_2 = RNO_INIT;
        ((EM20_FREE*)EmFree(pEm))->Fix_cnt = 0;
        ((EM20_FREE*)EmFree(pEm))->Hit_type = 0;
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
            pEm->Routine_3 = EM20_LAND_GROUND;

            pEm->Pos_y = pEm->Ground;
            ((EM20_FREE*)EmFree(pEm))->Jump_flg = 0;

            pEm->Be_flg &= ~EM_BE_HIT_PART2;
            pEm->Be_flg |= EM_BE_HIT_PART0;

            Snd_se_enem(10, pEm);
        }

        if (pEm->Move_cnt != 8)
        {
            JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
        }
    }
    else
    {
        Add_speedXZ(pEm, 0);
        Rate_speed_down(pEm, 0x40, 240);

        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100))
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
    case RNO_INIT:
        pEm->Routine_3 = EM20_REBOUND_AIR;

        SetMove(pEm, 22, 0, 15);
        pEm->Spd_x >>= 2;
        pEm->Timer0 = 0;
        ((EM20_FREE*)EmFree(pEm))->Hit_type = 0;
        ((EM20_FREE*)EmFree(pEm))->Blood = 4;

    case EM20_REBOUND_AIR:
        Add_speedXYZ(pEm, ANGLE_180, 0);
        pEm->Spd_y += 40;
        if (pEm->Pos_y >= pEm->Ground)
        {
            pEm->Routine_3 = EM20_REBOUND_GROUND;
            pEm->Pos_y = pEm->Ground;
            ((EM20_FREE*)EmFree(pEm))->Jump_flg = 0;

            pEm->Be_flg &= ~EM_BE_HIT_PART2;
            pEm->Be_flg |= EM_BE_HIT_PART0;

            Snd_se_enem(10, pEm);
        }

        if (pEm->Move_cnt <= 16)
        {
            JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
            break;
        }

        pEm->Spd_x = 0;
        break;

    case EM20_REBOUND_GROUND:
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100))
        {
            pEm->Routine_1 = EM20_R1_RUN;
            *(USHORT*)&pEm->Routine_2 = RNO_INIT;
            ((EM20_FREE*)EmFree(pEm))->Fix_cnt = em20_time_tbl00[Rnd() & 7];
        }
    }

    if (pEm->Timer0 < ANGLE_180)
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
    register ULONG range;        // wake distance

    pPl = (((EM20_FREE*)EmFree(pEm))->Target_pl) ? (PLAYER_WORK*)G.pEnemy[1] : &G.Player;

    range = (*(USHORT*)&pPl->Routine_0 == SetActorSubState(PL_R0_MOVE, PL_R1_MV_RUN)) ? 5000 : 3500;

    if (pEm->L_pl <= range)
    {
        pEm->Routine_2 = EM20_SLEEP_RISE;
        SetMove(pEm, 8, 0, 15);
    }
    else if ((G.Room_player_flg & ROOM_PF_STATE_A) || (G.Room_enemy_flg & ROOM_EF_05))
    {
        if (!(G.Room_enemy_flg & ROOM_EF_07))
        {
            pEm->Routine_2 = EM20_SLEEP_RISE;
            SetMove(pEm, 8, 0, 15);
            G.Room_enemy_flg |= ROOM_EF_07;
        }
        else
        {
            pEm->Timer0 = em20_time_tbl02[Rnd() & 7];
            pEm->Routine_2 = EM20_SLEEP_WAIT;
        }
    }

    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
}

static VOID Em20_Mv_sleep10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!--pEm->Timer0)
    {
        pEm->Routine_2 = EM20_SLEEP_RISE;
        SetMove(pEm, 8, 0, 15);
    }
    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
}

static VOID Em20_Mv_sleep20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100))
    {
        pEm->Be_flg |= EM_BE_HIT_PART1;
        pEm->Type &= (USHORT)~EM_TYPE_LOW_PRIO_FLG;
        *(USHORT*)&pEm->Routine_2 = SetActorSubState(EM20_SLEEP_IDLE, RNO_INIT);
    }
}

static VOID Em20_Mv_sleep30(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!pEm->Routine_3)
    {
        pEm->Routine_3 = EM20_IDLE_COUNT;
        pEm->Timer0 = em20_time_tbl01[Rnd() & 7];
        SetMove(pEm, 0, 0, 31);
    }

    if (!--pEm->Timer0)
    {
        SetMove(pEm, 1, 0, 15);
        pEm->Routine_1 = EM20_R1_APPROACH;
        *(USHORT*)&pEm->Routine_2 = RNO_INIT;
    }

    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x80);
    Dog_rot_neck(pEm);
}

static VOID Em20_Move_ikaku(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!pEm->Routine_2)
    {
        pEm->Routine_2 = EM20_THREAT_PLAY;
        SetMove(pEm, EM20_MOT_THREAT_A, 0, 3);
        pEm->Neck_flg &= ~NECK_FLG_LOCK_BODY_YAW;
        ((EM20_FREE*)EmFree(pEm))->Blood = 0x20;
    }

    if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x400))
    {
        if (pEm->Move_no != EM20_MOT_THREAT_B)
        {
            SetMove(pEm, pEm->Move_no + 1, 0, 3);
            if (pEm->Move_no == EM20_MOT_THREAT_B)
            {
                Snd_se_enem(4, pEm);
            }
        }
        else
        {
            *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM20_R1_RUN, RNO_INIT);
        }
    }

    Dog_rot_neck(pEm);

    Set_blood(pEm, 4, 6);
}

static VOID Em20_Move_back(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PLAYER_WORK* pTg;   // target player (main or sub)

    pTg = (((EM20_FREE*)EmFree(pEm))->Target_pl) ? (PLAYER_WORK*)G.pEnemy[1] : &G.Player;

    if (!pEm->Routine_2)
    {
        pEm->Routine_2 = EM20_BACK_STEP;
        pEm->Spd_x = 50;
        SetMove(pEm, 9, 0, 3);
        pEm->Neck_flg &= ~NECK_FLG_LOCK_BODY_YAW;
    }

    if (pEm->Move_cnt < 15)
    {
        if (pEm->Move_cnt >= 8)
        {
            Rate_speed_down(pEm, 32, 30);
        }

        Add_speedXZ(pEm, ANGLE_180);
        Goto00(pEm, pTg->Pos_x, pTg->Pos_z, 0x40);
    }

    if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x400))
    {
        *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM20_R1_RUN, RNO_INIT);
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
    register PLAYER_WORK* pPl;   // main player
    register EM20_FREE* pFp;
    register PARTS_W* pP_ptr;
    register ULONG i;
    register UCHAR Ofs;          // frames cut from the vibration start delays: 15 with SYS_JAPAN_VER, else 0

    pPl = &G.Player;

    pFp = (EM20_FREE*)EmFree(pEm);
    if (!pEm->Routine_3)
    {
        pEm->Routine_3 = EM20_CRIT_HOLD;
        ((EM20_FREE*)EmFree(pEm))->Em_next = 0;
        pEm->Spd_x = 0;
        pEm->Timer2 = 12;
        SetMove(pEm, 23, 0, 31);
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x80);
        ((EM20_FREE*)EmFree(pEm))->Blood = 0;

        pPl->pEnemy_ptr = (ULONG*)pEm;
        Set_base_pos(pPl, Kan, Seq, JOINT_FWD);
        *(LONG*)&pPl->Routine_0 = PL_R0_EM_DIE;
        pPl->pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
        pPl->pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
        pPl->Damage_cnt |= DAMAGE_CNT_HOLD;
        pPl->Cdir_y = pEm->Cdir_y + ANGLE_180;

        Ofs = SysFlag(SYS_JAPAN_VER) ? 15 : 0;
        Pad_vib_fade_set(30, 50, 150, 0);
        Pad_vib_set1(8, 250, 30 - Ofs);
        Pad_vib_set0(5, 50 - Ofs);
        Pad_vib_set1(60, 120, 50 - Ofs);
        Pad_vib_set0(5, 70 - Ofs);
        Pad_vib_set0(5, 85 - Ofs);
        Pad_vib_set0(20, 100 - Ofs);
        Pad_vib_fade_set(8, 100, 250, 113 - Ofs);
        Pad_vib_fade_set(60, 250, 0, 121 - Ofs);
    }
    else
    {
        Set_base_pos(pPl, Kan, Seq, JOINT_FWD);

        Null_pos_set(pEm, Kan, Seq, JOINT_FWD);

        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x80))
        {
            *(USHORT*)&pEm->Routine_2 = SetActorSubState(EM20_CRIT_FINISH, RNO_INIT);
            SetMove(pEm, 24, 0, 31);
            Spd_get(pEm, Kan, Seq, JOINT_FWD);
            JointMove(pEm, Kan, Seq, JOINT_FWD, 0x80);

            ((EM20_FREE*)EmFree(pEm))->Blood = 0;
            return;
        }

        if (pEm->Move_cnt == 0x62)
        {
            ((EM20_FREE*)EmFree(pEm))->Blood = 0x12;

            pP_ptr = &pEm->pSin_parts_ptr[4];
            pP_ptr->Be_flg |= PARTS_BE_COLOR_PLUS;
            PartsColor(pP_ptr)->Color1 = RGB(96, 0, 0);
            PartsColor(pP_ptr)->Color2 = RGB(16, 16, 16);
        }

        if (pEm->Move_cnt == 0x66)
        {
            for (i = 0; i < 4; i++)
            {
                pP_ptr = &G.Player.pSin_parts_ptr[pl_chi_parts[i]];
                pP_ptr->Be_flg |= PARTS_BE_COLOR_PLUS;
                PartsColor(pP_ptr)->Color1 = RGB(96, 0, 0);
                PartsColor(pP_ptr)->Color2 = RGB(16, 16, 16);
            }
        }
    }

    if (!*(SCHAR*)&pEm->Timer2 || (pPl->Id & PLD_CLAIRE))
    {
        if (!pFp->Em_next)
        {
            pFp->Em_next = 1;
            G.System_flg |= SYS_DIE_BLOOD;
            G.System_flg |= SYS_GAME_OVER;
            G.Room_enemy_flg |= ROOM_EF_06;
        }
        Add_speedXYZ(pEm, 0, 0);
        pEm->Spd_y += 40;

        if (pEm->Pos_y >= pEm->Ground)
        {
            pEm->Pos_y = pEm->Ground;
            pEm->Spd_y = 0;
            ((EM20_FREE*)EmFree(pEm))->Jump_flg = 0;
        }

        if (pPl->Id & PLD_CLAIRE)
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
    register ULONG eos;   // JointMove result: motion ended

    if (!pEm->Routine_3)
    {
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        eos = JointMove(pEm, Kan, Seq, JOINT_FWD, 0x80);
        Add_speedXZ(pEm, 0);
        if (eos)
        {
            pEm->Routine_3 = EM20_CRIT_LAST;
            pEm->Timer0 = 2;
            SetMove(pEm, 25, 0, 31);
            Spd_get(pEm, Kan, Seq, JOINT_FWD);
            JointMove(pEm, Kan, Seq, JOINT_FWD, 0x80);
        }
    }
    else
    {
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        eos = JointMove(pEm, Kan, Seq, JOINT_FWD, 0x80);

        if (eos)
        {
            if (!--pEm->Timer0)
            {
                pEm->Routine_1 = EM20_R1_EAT;
                *(USHORT*)&pEm->Routine_2 = RNO_INIT;
            }
        }
    }

    Em_seq_sound(pEm);
}

static VOID Em20_Move_escape(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register LONG d_tmp;   // turn step toward Dest_x/z

    if (!pEm->Routine_2)
    {
        pEm->Routine_2 = EM20_ESCAPE_RUN;
        ((EM20_FREE*)EmFree(pEm))->Area_keep = Rnd_area();
        pEm->Timer0 = em20_time_tbl01[Rnd() & 7] + 30;
        ((EM20_FREE*)EmFree(pEm))->Stress += 300;
    }

    Get_target_pl(pEm);
    Root_ck(pEm, 0, ((EM20_FREE*)EmFree(pEm))->Area_keep, 1);
    d_tmp = Goto00_ck(pEm, pEm->Dest_x, pEm->Dest_z, ((EM20_FREE*)EmFree(pEm))->Dash_turn);
    pEm->Cdir_y += d_tmp;
    Add_speedXZ(pEm, 0);

    if (!--pEm->Timer0)
    {
        pEm->Routine_1 = EM20_R1_RUN;
        *(USHORT*)&pEm->Routine_2 = RNO_INIT;
        ((EM20_FREE*)EmFree(pEm))->Fix_cnt = 0;
    }

    Set_run_motion(pEm, d_tmp);
    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);

    Dog_rot_neck(pEm);

    Ck_Floor(pEm);
}

static VOID Em20_Move_floorout(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!pEm->Routine_2)
    {
        pEm->Routine_2 = EM20_FLOOROUT_WAIT;
        pEm->Timer0 = 60;
        SetMove(pEm, 0, 0, 15);
    }

    if (!--pEm->Timer0)
    {
        pEm->Routine_1 = EM20_R1_WALK;
        *(USHORT*)&pEm->Routine_2 = RNO_INIT;
        SetMove(pEm, 1, 0, 15);
    }

    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);

    Dog_rot_neck(pEm);
}

static VOID Em20_Move_walk2(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Em20_rndwalk(pEm, Kan, Seq);

    if (G.Player.nFloor == pEm->nFloor)
    {
        if (pEm->L_pl < 4000 || (G.Room_enemy_flg & ROOM_EF_05) || (G.Room_player_flg & ROOM_PF_STATE_A))
        {
            pEm->Routine_1 = EM20_R1_RUN;
            *(USHORT*)&pEm->Routine_2 = RNO_INIT;
        }
    }
}

static VOID Em20_Move_died(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register ENEMY_WORK* pTg;   // player to walk to

    pTg = G.pEnemy[1];
    if (!StatFlag(STAT_SUB_PLAYER) || pTg->Life)
    {
        pTg = (ENEMY_WORK*)&G.Player;
    }

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        pEm->Routine_2 = EM20_DIED_WALK;
        pEm->Spd_x = 30;
        pEm->Spd_z = 0;
        pEm->Neck_flg &= ~NECK_FLG_LOCK_BODY_YAW;
        ((EM20_FREE*)EmFree(pEm))->Jump_flg = 0;
        ((EM20_FREE*)EmFree(pEm))->House_flg = 0;
        SetMove(pEm, 1, Rnd() & 0x3F, 15);

    case EM20_DIED_WALK:
        Root_ck(pEm, &pTg->Pos_x, 0, 0);
        Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x10);
        Add_speedXZ(pEm, 0);
        if ((!Dir_pos_ck(&pEm->Pos_x, &pTg->Pos_x, pEm->Cdir_y, 0x100) && pEm->L_pl < 2500) || pEm->At_em_no != 0xFF)
        {
            pEm->Routine_2 = EM20_DIED_STAND;
            SetMove(pEm, 0, 0, 15);
        }

    case EM20_DIED_STAND:
        break;
    }

    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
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
    register ULONG chr_type;   // current frame word; EM20_SEQ_BLOOD and EM20_SEQ_BLOOD_EXTRA spawn blood
    register ULONG range;      // wake distance

    switch (pEm->Routine_3)
    {
    case RNO_INIT:
        pEm->Routine_3 = EM20_EAT_CHEW;
        ((EM20_FREE*)EmFree(pEm))->Jump_flg = 0;
        ((EM20_FREE*)EmFree(pEm))->House_flg = 0;
        SetMove(pEm, 14, Rnd() & 0x3F, 31);
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x80);
        break;

    case EM20_EAT_CHEW:
        if (G.Player.Life >= 0)
        {
            range = (*(USHORT*)&G.Player.Routine_0 == SetActorSubState(PL_R0_MOVE, PL_R1_MV_RUN)) ? 5000 : 3500;

            if (pEm->L_pl <= range)
            {
                *(USHORT*)&pEm->Routine_2 = SetActorSubState(EM20_EAT_IDLE, RNO_INIT);
            }
            else if (G.Room_player_flg & ROOM_PF_STATE_A)
            {
                if (!(G.Room_enemy_flg & ROOM_EF_07))
                {
                    *(USHORT*)&pEm->Routine_2 = SetActorSubState(EM20_EAT_IDLE, RNO_INIT);
                    G.Room_enemy_flg |= ROOM_EF_07;
                }
                else
                {
                    pEm->Routine_3 = EM20_EAT_ALERT;
                    pEm->Timer0 = em20_time_tbl02[Rnd() & 7];
                }
            }
        }
        break;

    case EM20_EAT_ALERT:
        if (!--pEm->Timer0)
        {
            *(USHORT*)&pEm->Routine_2 = SetActorSubState(EM20_EAT_IDLE, RNO_INIT);
        }
    }

    chr_type = MoveWord(pEm);
    if (chr_type & (EM20_SEQ_BLOOD | EM20_SEQ_BLOOD_EXTRA))
    {
        ((EM20_FREE*)EmFree(pEm))->Blood = 1;
        Set_blood(pEm, 4, 0);
        if ((chr_type & EM20_SEQ_BLOOD_EXTRA) && !(Rnd() & 3))
        {
            ((EM20_FREE*)EmFree(pEm))->Blood = 1;
            Set_blood(pEm, 4, (Rnd() & 1) + 1);
        }
    }
    Em_seq_sound(pEm);

    Spd_get(pEm, Kan, Seq, JOINT_FWD);
    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x80);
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
    case RNO_INIT:
        pEm->Routine_3 = EM20_HOUSE_PLAY;
        pEm->Neck_flg &= ~NECK_FLG_LOCK_BODY_YAW;
        SetMove(pEm, house_mot_rnd[Rnd() & 7], 0, 15);
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
        pEm->Timer2 = (Rnd() & 3) + 1;

    case EM20_HOUSE_PLAY:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100))
        {
            if (!--*(SCHAR*)&pEm->Timer2)
            {
                *(USHORT*)&pEm->Routine_2 = SetActorSubState(EM20_HOUSE_RUN, RNO_INIT);
            }
            else
            {
                SetMove(pEm, house_mot_rnd[Rnd() & 7], 0, 15);
            }
        }

        if (pEm->Move_no == EM20_MOT_HOUSE_WALK)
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
    case RNO_INIT:
        pEm->Routine_3 = EM20_HRUN_CIRCLE;

        pEm->Spd_x = 240;
        pEm->Timer0 = em20_time_tbl01[Rnd() & 7];
        pEm->Timer1 = (Rnd() & 1) ? 0x7F : -0x7F;
        if (Rnd() & 1)
        {
            pEm->Timer1 = -pEm->Timer1;
        }

        SetMove(pEm, EM20_MOT_RUN, 0, 15);

    case EM20_HRUN_CIRCLE:
        pEm->Cdir_y += pEm->Timer1;
        if (!--pEm->Timer0)
        {
            pEm->Routine_3 = EM20_HRUN_ALIGN;
        }

        break;

    case EM20_HRUN_ALIGN:
        pEm->Cdir_y += pEm->Timer1;
        pEm->Cdir_y &= ANGLE_MASK;
        if (pEm->Cdir_y >= (ANGLE_180 - 128) && pEm->Cdir_y <= (ANGLE_180 + 128))
        {
            if ((0x1B68 >> (Rnd() & 0xF)) & 1)
            {
                pEm->Routine_1 = EM20_R1_BODYSLAM;
                *(USHORT*)&pEm->Routine_2 = SetActorSubState(RNO_INIT, EM20_RUSH_SET);
            }
            else
            {
                pEm->Routine_3 = EM20_HRUN_STRAIGHT;

                pEm->Timer1 = 0;
            }
        }
        break;

    case EM20_HRUN_STRAIGHT:
        if (pEm->Sca_info & SCA_HIT_SOLID)
        {
            *(USHORT*)&pEm->Routine_2 = RNO_INIT;
        }
    }

    Add_speedXZ(pEm, 0);
    Set_run_motion(pEm, pEm->Timer1);
    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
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
    case RNO_INIT:
        pEm->Damage_cnt |= DAMAGE_CNT_HOLD;
        pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW;
        ((EM20_FREE*)EmFree(pEm))->Jump_flg = 0;
        ((EM20_FREE*)EmFree(pEm))->House_flg = 0;
        break;

    case EM20_RUSH_SET:
        pEm->Routine_3 = EM20_RUSH_WINDUP;
        Jump_set(pEm, 0x41, -0x140);
        pEm->Neck_flg &= ~NECK_FLG_LOCK_BODY_YAW;

    case EM20_RUSH_WINDUP:
        Add_speedXZ(pEm, 0);

        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);

        if (!--pEm->Timer0)
        {
            *(USHORT*)&pEm->Routine_2 = SetActorSubState(EM20_RUSH_FLIGHT, RNO_INIT);

            pEm->Spd_x = 0x118;
            ((EM20_FREE*)EmFree(pEm))->Jump_flg = 1;
            Snd_se_enem(3, pEm);
        }
    }
}

static VOID Em20_Mv_rush10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    ((EM20_FREE*)EmFree(pEm))->No_hit = 1;
    if (Em20_Mv_jump10(pEm, Kan, Seq) < 0)
    {
        *(USHORT*)&pEm->Routine_2 = SetActorSubState(EM20_RUSH_LAND, RNO_INIT);
        SetMove(pEm, 21, 0, 15);
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
    }
}

static VOID Em20_Mv_rush20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (Em20_Mv_jump20(pEm, Kan, Seq))
    {
        pEm->Routine_1 = EM20_R1_RUN;
        *(USHORT*)&pEm->Routine_2 = RNO_INIT;
        pEm->Damage_cnt &= ~DAMAGE_CNT_HOLD;
        ((EM20_FREE*)EmFree(pEm))->Fix_cnt = 0;
        ((EM20_FREE*)EmFree(pEm))->No_hit = 0;
    }
}

static VOID Em20_Move_bodyatck(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    move_bodyatck_tbl[pEm->Routine_2](pEm, Kan, Seq);
    Dog_rot_neck(pEm);
}

static VOID Em20_Mv_bodyatck10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    ((EM20_FREE*)EmFree(pEm))->No_hit = 1;
    if (Em20_Mv_jump10(pEm, Kan, Seq) < 0)
    {
        *(USHORT*)&pEm->Routine_2 = SetActorSubState(EM20_RUSH_LAND, RNO_INIT);
        SetMove(pEm, 21, 0, 15);
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
    }

    if (pEm->Sca_info & SCA_HIT_SOLID)
    {
        *(USHORT*)&pEm->Routine_2 = SetActorSubState(EM20_RUSH_REBOUND, RNO_INIT);
        SetMove(pEm, 22, 0, 15);
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
        pEm->Spd_x = -(pEm->Spd_x >> 1);
        pEm->Timer0 = 0;
        pEm->Sce_free0 = 1;
    }
}

static VOID Em20_Mv_bodyatck20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (Em20_Mv_jump20(pEm, Kan, Seq))
    {
        pEm->Routine_1 = EM20_R1_HOUSE;
        *(USHORT*)&pEm->Routine_2 = SetActorSubState(EM20_HOUSE_RUN, RNO_INIT);
        pEm->Damage_cnt &= ~DAMAGE_CNT_HOLD;
    }
}

static VOID Em20_Mv_bodyatck30(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!pEm->Routine_3)
    {
        Add_speedXYZ(pEm, ANGLE_180, 0);
        pEm->Spd_y += 40;
        if (pEm->Pos_y >= pEm->Ground)
        {
            pEm->Routine_3 = EM20_LAND_GROUND;
            pEm->Pos_y = pEm->Ground;
            ((EM20_FREE*)EmFree(pEm))->Jump_flg = 0;

            pEm->Be_flg &= ~EM_BE_HIT_PART2;
            pEm->Be_flg |= EM_BE_HIT_PART0;
            Snd_se_enem(10, pEm);
        }

        if (pEm->Move_cnt <= 16)
        {
            JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
        }
        else
        {
            pEm->Spd_x = 0;
        }
    }
    else
    {
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100))
        {
            pEm->Routine_1 = EM20_R1_HOUSE;
            *(USHORT*)&pEm->Routine_2 = SetActorSubState(EM20_HOUSE_RUN, RNO_INIT);
            pEm->Damage_cnt &= ~DAMAGE_CNT_HOLD;
        }
    }

    if (pEm->Timer0 < ANGLE_90)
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
        pEm->Routine_3 = EM20_JUMPIN_WINDUP;

        Jump_set(pEm, 0x41, -0x140);
        pEm->Damage_cnt |= DAMAGE_CNT_HOLD;
        pEm->Neck_flg &= ~NECK_FLG_LOCK_BODY_YAW;
        pEm->Be_flg |= SC_AT;
        ((EM20_FREE*)EmFree(pEm))->Outside = 0;
    }

    Add_speedXZ(pEm, 0);
    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);

    if (!--pEm->Timer0)
    {
        *(USHORT*)&pEm->Routine_2 = SetActorSubState(EM20_RUSH_FLIGHT, RNO_INIT);
        pEm->Spd_x = 0x118;
        ((EM20_FREE*)EmFree(pEm))->Jump_flg = 1;
        Snd_se_enem(3, pEm);
    }
}

static VOID Em20_Mv_jumpin20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register EM20_FREE* pFp;

    if (pEm->Pos_y >= pEm->Pos_y + pEm->Atd[0].Ofs_y)
    {
        pEm->Be_flg &= ~SC_AT;
    }

    if (Em20_Mv_jump20(pEm, Kan, Seq))
    {
        pEm->Routine_1 = EM20_R1_RUN;
        *(USHORT*)&pEm->Routine_2 = RNO_INIT;
        pEm->Damage_cnt &= ~DAMAGE_CNT_HOLD;
        ((EM20_FREE*)EmFree(pEm))->Fix_cnt = 0;
        ((EM20_FREE*)EmFree(pEm))->No_hit = 0;
        pEm->nFloor = G.Player.nFloor;
    }
}

static VOID Em20_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!(((EM20_FREE*)EmFree(pEm))->Combo_flg & 0x80))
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
    register EM20_FREE* pFp;

    pEm->Timer0 = (G.Player.Cdir_y & ANGLE_MASK) - (pEm->Cdir_y & ANGLE_MASK);
    pEm->Timer0 += dir_hosei[Rnd() & 7];

    pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW;
    pEm->Type &= (USHORT)~EM_TYPE_LOW_PRIO_FLG;

    pFp = (EM20_FREE*)EmFree(pEm);
    if (pEm->Routine_0 == EM_R0_DAMAGE)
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
        *(USHORT*)&pEm->Routine_2 = SetActorSubState(EM20_DMG_AIR, RNO_INIT);
        pEm->Spd_x >>= 1;
    }
    else
    {
        *(USHORT*)&pEm->Routine_2 = SetActorSubState(EM20_DMG_SLIDE, RNO_INIT);
        pEm->Spd_x = 240;
        Set_dmghit(pEm, 0);
    }
    pFp->Em_next = 0;
    ((EM20_FREE*)EmFree(pEm))->Combo_flg = 1;
    SetMove(pEm, 17, 0, 7);
    pEm->Timer1 = 0x200;

    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);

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
        ((EM20_FREE*)EmFree(pEm))->Jump_flg = 0;
        ((EM20_FREE*)EmFree(pEm))->Em_next = 1;
        Set_dmghit(pEm, 0);
        if (((0x404 >> (Rnd() & 0xF)) & 1) && !(((EM20_FREE*)EmFree(pEm))->Combo_flg & 0x80) && pEm->Life >= 0 && !((EM20_FREE*)EmFree(pEm))->House_flg)
        {
            Snd_se_enem(10, pEm);

            *(USHORT*)&pEm->Routine_2 = SetActorSubState(EM20_DMG_QUICK_UP, RNO_INIT);
        }
        else
        {
            Snd_se_enem(11, pEm);
            *(USHORT*)&pEm->Routine_2 = SetActorSubState(EM20_DMG_SLIDE, RNO_INIT);
        }
    }

    if (pEm->Move_cnt != 3)
    {
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
    }
}

static VOID Em20_Dmg_nml20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PLAYER_WORK* pPl;   // target player (main or sub)

    pPl = (((EM20_FREE*)EmFree(pEm))->Target_pl) ? (PLAYER_WORK*)G.pEnemy[1] : &G.Player;

    if (!((EM20_FREE*)EmFree(pEm))->Em_next)
    {
        Add_speedXZ(pEm, pEm->Timer0);
        Rate_speed_down(pEm, 10, 0);
    }

    if (JointMove(pEm, Kan, Seq, JOINT_FWD, pEm->Timer1))
    {
        switch (pEm->Routine_3)
        {
        case RNO_INIT:
            pEm->Routine_3 = EM20_DOWN_LIE;
            ((EM20_FREE*)EmFree(pEm))->Combo_flg &= 0xC0;
            ((EM20_FREE*)EmFree(pEm))->Combo_flg |= 2;
            SetMove(pEm, 18, 0, pEm->Hokan_flg);
            break;

        case EM20_DOWN_LIE:
            pEm->Routine_3 = EM20_DOWN_RISE;
            SetMove(pEm, 7, 0, 15);
            pEm->Timer1 = 0x100;
            break;

        case EM20_DOWN_RISE:
            Set_dmghit(pEm, 1);
            ((EM20_FREE*)EmFree(pEm))->Combo_flg = 0;
            pEm->Type &= (USHORT)~EM_TYPE_LOW_PRIO_FLG;
            pEm->Damage_cnt &= ~DAMAGE_CNT_HOLD;
            if (((EM20_FREE*)EmFree(pEm))->House_flg)
            {
                *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM20_R1_HOUSE, EM20_HOUSE_RUN);
            }
            else if (!Goto00_ck(pEm, pPl->Pos_x, pPl->Pos_z, ANGLE_45))
            {
                *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM20_R1_THREAT, RNO_INIT);
            }
            else
            {
                *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM20_R1_BACK, RNO_INIT);
            }
        }
    }
}

static VOID Em20_Dmg_nml30(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!pEm->Routine_3)
    {
        pEm->Routine_3 = EM20_QUICK_UP_PLAY;
        SetMove(pEm, 22, 15, 3);
        pEm->Damage_cnt &= ~DAMAGE_CNT_HOLD;
    }

    if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x400))
    {
        Set_dmghit(pEm, 1);
        ((EM20_FREE*)EmFree(pEm))->Combo_flg = 0;
        *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM20_R1_RUN, RNO_INIT);
    }
}

static VOID Em20_Dmg_nml40(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!pEm->Routine_3)
    {
        pEm->Routine_3 = EM20_REVIVE_DONE;
        pEm->Life = (SysFlag(SYS_EASY_MODE) ? Em20_life_easy[Rnd() & 0xF] : Em20_life[Rnd() & 0xF]) + (Rnd() & 3);

        pEm->D_life_u = pEm->D_life_c = pEm->D_life_d = 13;
        pEm->Be_flg &= ~EM_BE_HIT_PART_MASK;
        pEm->Damage_cnt |= DAMAGE_CNT_HOLD;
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
    register EM20_FREE* pFp;

    pFp = (EM20_FREE*)EmFree(pEm);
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
            *(USHORT*)&pEm->Routine_2 = SetActorSubState(EM20_CMB_AIR, RNO_INIT);
        }
        else
        {
            *(USHORT*)&pEm->Routine_2 = SetActorSubState(EM20_CMB_SLIDE, RNO_INIT);
        }
    }
    else
    {
        *(USHORT*)&pEm->Routine_2 = SetActorSubState(EM20_CMB_DOWN, EM20_DOWN_LIE);
        if (!(pFp->Combo_flg & 0x40))
        {
            SetMove(pEm, 18, 0, pEm->Hokan_flg);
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
        pEm->Routine_3 = EM20_CMB_MOVED;
        Add_speedXZ(pEm, pEm->Timer0 + (Rnd() << 1) - 0x100, 0);
        pEm->Cdir_y += (Rnd() & 0xFF) - 0x80;
    }

    Em20_Dmg_nml10(pEm, Kan, Seq);
}

static VOID Em20_Dmg_combo20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register EM20_FREE* pFp;

    pFp = (EM20_FREE*)EmFree(pEm);
    if (!pFp->Em_next)
    {
        Add_speedXZ(pEm, pEm->Timer0);
        Rate_speed_down(pEm, 10, 0);
        if (!pEm->Routine_3)
        {
            pEm->Routine_3 = EM20_CMB_TURNED;
            pEm->Cdir_y += (Rnd() & 0xFF) - 0x80;
        }
    }

    if (JointMove(pEm, Kan, Seq, JOINT_FWD, pEm->Timer1))
    {
        *(USHORT*)&pEm->Routine_2 = SetActorSubState(EM20_CMB_DOWN, RNO_INIT);
        pFp->Combo_flg &= 0xC0;
        pFp->Combo_flg |= 2;
        pEm->Timer2 = 0;
        SetMove(pEm, 18, 0, pEm->Hokan_flg);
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

    if (pEm->Routine_3 >= EM20_DOWN_RISE)
    {
        ((EM20_FREE*)EmFree(pEm))->Combo_flg &= 0xBF;
    }
}

static VOID Em20_Dmg_gnml(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register ULONG i;

    ((EM20_FREE*)EmFree(pEm))->Blood = 2 - pEm->Damage_no / 3;
    for (i = 0; i < ((EM20_FREE*)EmFree(pEm))->Blood; i++)
    {
        Set_blood(pEm, Rnd() & 0xF, 8);
    }

    pEm->Routine_1 = ITEM_01;
    Em20_Dmg_nml(pEm, Kan, Seq);
}

static VOID Em20_Dmg_fire(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register ULONG i;

    ((EM20_FREE*)EmFree(pEm))->Blood = 4 - pEm->Damage_no / 3;
    for (i = 0; i < ((EM20_FREE*)EmFree(pEm))->Blood; i++)
    {
        Set_blood(pEm, Rnd() & 0xF, 8);
    }

    pEm->Damage_cnt |= DAMAGE_CNT_HOLD;

    pEm->Routine_1 = ITEM_01;
    Em20_Dmg_nml(pEm, Kan, Seq);
}

static VOID Em20_Dmg_H2SO4(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register ULONG d0;   // random part hit by the acid

    d0 = Rnd() & 0xF;

    pEm->pSin_parts_ptr[d0].Poly_rgb = 0x3F2F;

    ((EM20_FREE*)EmFree(pEm))->Blood = 1;
    Set_blood(pEm, d0, 9);

    pEm->Routine_1 = ITEM_01;
    Em20_Dmg_nml(pEm, Kan, Seq);
}

static VOID Em20_Dmg_spark(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!pEm->Routine_2)
    {
        Em20_Dmg_nml00(pEm, Kan, Seq);

        ((EM20_FREE*)EmFree(pEm))->Blood = 8;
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
    if ((pEm->Be_flg & (EM_BE_HIT_PART1 | EM_BE_HIT_PART2)) && !((EM20_FREE*)EmFree(pEm))->Jump_flg)
    {
        ((EM20_FREE*)EmFree(pEm))->Jump_flg = 1;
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
    register ULONG tmp;   // Combo_flg & 0x3F before it is cleared

    Em_dead_flg_on(pEm);

    tmp = ((EM20_FREE*)EmFree(pEm))->Combo_flg & 0x3F;
    ((EM20_FREE*)EmFree(pEm))->Combo_flg = 0;
    Em20_Dmg_nml00(pEm, Kan, Seq);

    if (!((EM20_FREE*)EmFree(pEm))->No_voice)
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
    if (!((EM20_FREE*)EmFree(pEm))->Em_next)
    {
        Add_speedXZ(pEm, pEm->Timer0);
        Rate_speed_down(pEm, 10, 0);
    }

    if (JointMove(pEm, Kan, Seq, JOINT_FWD, pEm->Timer1))
    {
        if (!pEm->Routine_3)
        {
            pEm->Routine_3 = EM20_DIE_LIE;
            SetMove(pEm, 18, 0, pEm->Hokan_flg);
        }
        else
        {
            *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_DEAD, RNO_INIT, RNO_INIT);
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
    if (!((EM20_FREE*)EmFree(pEm))->Jump_flg || !((EM20_FREE*)EmFree(pEm))->Bang_ok || !(Rnd() & 5) || pEm->Damage_no >= 3)
    {
        pEm->Routine_1 = ITEM_01;
        Em20_Die_nml00(pEm, Kan, Seq);
    }
    else
    {
        Em_dead_flg_on(pEm);
        *(USHORT*)&pEm->Routine_2 = SetActorSubState(EM20_BANG_FALL, RNO_INIT);

        Set_head_bomb(pEm);

        if (!((EM20_FREE*)EmFree(pEm))->Target_pl)
        {
            Em20_Pl_to_dmg(0, Cdir_ck(pEm, (ENEMY_WORK*)&G.Player));
        }

        ((EM20_FREE*)EmFree(pEm))->Blood = 0x12;
        SetMove(pEm, 17, 0, 7);
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
    }
}

static VOID Set_head_bomb(ENEMY_WORK* pEm)
{
    register PARTS_W* pP_ptr;
    register ULONG i;

    pEm->Neck_flg |= NECK_FLG_DISABLE;

    for (i = 0; i < 7; i++)
    {
        pP_ptr = &pEm->pSin_parts_ptr[bang_parts_no[i]];
        pP_ptr->Be_flg |= PARTS_BE_BIT1 | PARTS_BE_BOMB | PARTS_BE_KEEP_WORKM;
        PartsBomb(pP_ptr)->V0_x = pEm->Cdir_y;
        PartsBomb(pP_ptr)->Cnt0 = 0;
        PartsBomb(pP_ptr)->V0_z = 800;
        PartsBomb(pP_ptr)->V0_y = -150;
        PartsBomb(pP_ptr)->G = 10;
        PartsBomb(pP_ptr)->Gxz = -100;
        pP_ptr->Poly_rgb = 0x101040;
    }
}

static VOID Em20_Die_bang10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register EM20_FREE* pFp;

    pFp = (EM20_FREE*)EmFree(pEm);

    Add_speedXYZ(pEm, 0, 0);

    if (pFp->Jump_flg)
    {
        if (!pEm->Routine_3)
        {
            if (pEm->L_pl < 1400)
            {
                pEm->Spd_x = 0;
                pEm->Routine_3 = EM20_BANG_CHECKED;
            }
        }

        pEm->Spd_y += 40;
        if (pEm->Pos_y >= pEm->Ground)
        {
            pEm->Pos_y = pEm->Ground;
            pEm->Spd_y = 0;
            pFp->Jump_flg = 0;
            pEm->Routine_3 = RNO_INIT;
        }

        if (pEm->Move_cnt != 3)
        {
            JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
        }
    }
    else if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200))
    {
        if (!pEm->Routine_3)
        {
            pEm->Routine_3 = EM20_BANG_LIE;
            SetMove(pEm, 18, 0, pEm->Hokan_flg);
        }
        else
        {
            *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_DEAD, RNO_INIT, RNO_INIT);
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
    register PARTS_W* pP_ptr;
    register ULONG d0;          // random part

    if (pEm->Routine_1 == ITEM_09 && pEm->Damage_no >= 3)
    {
        Em20_Die_nml00(pEm, Kan, Seq);
    }
    else
    {
        ((EM20_FREE*)EmFree(pEm))->No_voice = 1;
        Em20_Die_nml00(pEm, Kan, Seq);

        Set_head_bomb(pEm);

        if (pEm->Routine_1 == ITEM_09)
        {
            ((EM20_FREE*)EmFree(pEm))->Blood = 1;
            d0 = Rnd() & 0xF;
            pP_ptr = &pEm->pSin_parts_ptr[d0];
            if (!(pP_ptr->Be_flg & (PARTS_BE_BIT1 | PARTS_BE_BOMB | PARTS_BE_KEEP_WORKM)))
            {
                Set_blood(pEm, d0, 7);
            }
        }

        ((EM20_FREE*)EmFree(pEm))->Blood = 0x12;
    }
}

static VOID Em20_Die_fire(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;
    register ULONG i;

    Em20_Die_nml00(pEm, Kan, Seq);

    if (pEm->Damage_no < 3 || pEm->Routine_1 == ITEM_16)
    {
        ((EM20_FREE*)EmFree(pEm))->Blood = 6;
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
    register PARTS_W* pP_ptr;
    register ULONG i;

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

    ((EM20_FREE*)EmFree(pEm))->Blood = 2;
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
    register PARTS_W* pP_ptr;
    register ULONG i;

    Em20_Die_nml00(pEm, Kan, Seq);

    for (i = 0; i < 17; i++)
    {
        pP_ptr = &pEm->pSin_parts_ptr[i];
        pP_ptr->Poly_rgb = 0x3F203F;
    }

    ((EM20_FREE*)EmFree(pEm))->Blood = 0x14;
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
        pEm->Routine_1 = EM20_DEAD_DONE;
        pEm->Be_flg |= EM_BE_DYING;
    }

    Em20_Blood_move(pEm);
}

static VOID Em20_Blood_move(ENEMY_WORK* pEm)
{
    register KAGE_WORK* pKage;   // shadow

    pKage = (KAGE_WORK*)pEm->pKage_work;

    switch (((EM20_FREE*)EmFree(pEm))->Kage_routine)
    {
    case 0:
        ((EM20_FREE*)EmFree(pEm))->Kage_routine = 1;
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
            ((EM20_FREE*)EmFree(pEm))->Kage_routine = 2;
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
    case EM20_PLDIE_START:
        pEm->Routine_1 = EM20_PLDIE_PLAY;
        SetMove(pEm, 0, 0, 31);
        pEm->Neck_flg |= NECK_FLG_DISABLE;
        break;

    case EM20_PLDIE_PLAY:
        pEm->Cdir_y += ANGLE_180;
        Null_pos_set(pEm, Kan, Seq, JOINT_FWD);
        pEm->Cdir_y -= ANGLE_180;
        pEm->Pos_y = pEm->Ground;

        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x80))
        {
            pEm->Routine_1 = EM20_PLDIE_END;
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
    register UCHAR t_tmp;   // run motion number from mot_tbl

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
    register EM20_FREE* pFp;
    register ENEMY_WORK* pTg;   // target player (main or sub)
    register LONG dist;         // distance to the target

    pFp = (EM20_FREE*)EmFree(pEm);
    pTg = (((EM20_FREE*)EmFree(pEm))->Target_pl) ? G.pEnemy[1] : (ENEMY_WORK*)&G.Player;

    if (pTg->Life < 0)
    {
        return -2;
    }

    dist = (pFp->Target_pl) ? SplDist(pEm) : pEm->L_pl;
    if (dist < 4000 && pTg->nFloor == pEm->nFloor)
    {
        if (!Dir_pos_ck(&pEm->Pos_x, &pTg->Pos_x, pEm->Cdir_y, 0x100))
        {
            if (pTg->Damage_cnt & DAMAGE_CNT_HOLD)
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
    register EM20_FREE* pFp;
    register PARTS_W* pPt;       // bite part, pSin_parts_ptr[4]
    register PLAYER_WORK* pPl;   // target player (main or sub, by pl)
    register LONG range;         // bite radius, 1000 or 700
    register LONG life;          // target Life
    register LONG ck;            // life-down result, 2 = killed

    pFp = (EM20_FREE*)EmFree(pEm);

    pPt = pEm->pSin_parts_ptr;
    pPt += 4;

    pPl = (pl) ? (PLAYER_WORK*)G.pEnemy[1] : &G.Player;
    life = pPl->Life;
    range = (life >= EM20_BITE_DAMAGE + 1) ? 1000 : 700;
    if (!pFp->Hit_type && !(pPl->Damage_cnt & DAMAGE_CNT_HOLD))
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

            if (ck == 2 && !Cdir_ck(pEm, (ENEMY_WORK*)pPl) && !pFp->Target_pl && pPl->Id != PLD_0F)
            {
                pFp->Hit_type = 2;
                pEm->Spd_x = 0;

                pPl->Be_flg |= (EM_BE_DYING | SC_AT);
                pPl->Damage_cnt = DAMAGE_CNT_HOLD | DAMAGE_CNT_MASK;
                pPl->Cdir_y = pEm->Cdir_y + ANGLE_180;
                G.System_flg &= ~SYS_GAME_OVER;
                pEm->Damage_cnt |= DAMAGE_CNT_HOLD;
            }
            else
            {
                *(USHORT*)&pEm->Routine_2 = SetActorSubState(EM20_ATCK_REBOUND, RNO_INIT);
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
    if (((EM20_FREE*)EmFree(pEm))->No_hit)
    {
        return 0;
    }

    if (hit_ck_main(pEm, 0))
    {
        return ((EM20_FREE*)EmFree(pEm))->Hit_type;
    }

    if (StatFlag(STAT_SUB_PLAYER))
    {
        if (hit_ck_main(pEm, 1))
        {
            return ((EM20_FREE*)EmFree(pEm))->Hit_type;
        }
    }

    return 0;
}

static VOID Set_blood(ENEMY_WORK* pEm, UCHAR parts, UCHAR type)
{
    register PARTS_W* pP_ptr;       // part carrying the effect
    register EM20_FREE* pFp;
    register ENEMY_WORK* pTg;       // effect owner: the player for type 4, else this dog
    SVECTOR Sv;                     // effect position, or zero offset when on the part
    register LONG dir;              // effect direction
    register LONG Id;               // effect id
    register BLOOD_DIR_TBL* tbl;    // blood_id_tbl[type]

    pFp = (EM20_FREE*)EmFree(pEm);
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
            EspCallT(Id, tbl->Type, tbl->Zoom, dir, &pP_ptr->Workm, &Sv);
        }
        else
        {
            Sv.vx = pP_ptr->Workm.t[0];
            Sv.vy = pP_ptr->Workm.t[1];
            Sv.vz = pP_ptr->Workm.t[2];
            EspCallT(Id, tbl->Type, tbl->Zoom, dir, &GsIDMATRIX, &Sv);
        }
        pFp->Blood--;
    }
}

static VOID Em20_Pl_to_dmg(ULONG pl, UCHAR dir)
{
    register PLAYER_WORK* pPl;   // target player (main or sub)

    pPl = (pl) ? (PLAYER_WORK*)G.pEnemy[1] : &G.Player;

    pPl->Routine_0 = PL_R0_DAMAGE;
    pPl->Routine_1 = dir + PL_R1_DM_STAGGER_0;
    pPl->Routine_2 = RNO_INIT;
    pPl->Routine_3 = RNO_INIT;

    pPl->Damage_cnt |= DAMAGE_CNT_HOLD;
}

static VOID Em20_Pl_to_die(ULONG pl)
{
    register PLAYER_WORK* pPl;   // target player (main or sub)

    pPl = &G.Player;
    if (pl)
    {
        pPl = (PLAYER_WORK*)G.pEnemy[1];
    }

    pPl->Routine_0 = PL_R0_DIE;
    pPl->Routine_1 = PL_R1_DIE;
    pPl->Routine_2 = RNO_INIT;
    pPl->Routine_3 = RNO_INIT;
}

static VOID Ck_Floor(ENEMY_WORK* pEm)
{
    if (G.Player.nFloor != pEm->nFloor)
    {
        pEm->Routine_1 = EM20_R1_FLOOROUT;
        *(USHORT*)&pEm->Routine_2 = RNO_INIT;
        G.Room_enemy_flg &= ~ROOM_EF_05;
    }
}

static VOID Ck_Died(ENEMY_WORK* pEm)
{
    if (G.Room_enemy_flg & ROOM_EF_06)
    {
        pEm->Routine_1 = EM20_R1_DIED;
        *(USHORT*)&pEm->Routine_2 = RNO_INIT;
    }
}

static ENEMY_WORK* Get_target_pl(ENEMY_WORK* pEm)
{
    register ENEMY_WORK* pTg;   // target player

    pTg = (ENEMY_WORK*)&G.Player;
    ((EM20_FREE*)EmFree(pEm))->Target_pl = 0;

    if (StatFlag(STAT_SUB_PLAYER))
    {
        if (SplRank(pEm) == L_SPL_RANK1)
        {
            pTg = G.pEnemy[1];
            ((EM20_FREE*)EmFree(pEm))->Target_pl = 1;
        }
        if (SplRank(pEm) == L_SPL_RANK2 && SplDist(pEm) < pEm->L_pl)
        {
            if (G.pEnemy[1]->Life >= 21)
            {
                pTg = G.pEnemy[1];
                ((EM20_FREE*)EmFree(pEm))->Target_pl = 1;
            }
        }
    }

    return pTg;
}
