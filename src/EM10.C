/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\EM10.C
 */

#define EM10_C    // EM10_S0.C is included at the end of this file
#define MOJIDISP_TU_ALT_DECL
#define EM_SUB_TU_RND_ALT_DECL
#define EM_SUB_TU_DIR_POS_CK_ALT_DECL
#define EM_SUB_TU_CDIR_CK_ALT_DECL
#define ROOT_CK_TU_UCHAR_ALT_DECL
#define EM_SUB_TU_ALT_DECL
#include "EM\EM_BE.H"
#include "EM\EM_ID.H"
#include "PL\PL_BE.H"
#include "TYPES.H"
#include <LIBGS.H>
#include <LIBGTE.H>
#include "EM10.H"
#include "EM_SUB.H"
#include "ESP.H"
#include "JOINT.H"
#include "MAIN.H"
#include "MD_SUB.H"
#include "MEM_CARD.H"
#include "MOJIDISP.H"
#include "OBA.H"
#include "PAD.H"
#include "PLAYER.H"
#include "SCA.H"
#include "SND.H"
#include "SPL_AUTO.H"
#include "SPL_SCE.H"
#include "FLAG\FLAG_ROOM_EM.H"
#include "FLAG\FLAG_ROOM_PL.H"
#include "FLAG\FLAG_STATUS.H"
#include "FLAG\FLAG_STOP.H"
#include "FLAG\FLAG_SYSTEM.H"
#include "ITEM\ITEM.H"
#include "MSG\MSG_PRINT.H"

static UCHAR Em10_pldm00_hajiki[4];    // set to 0xFF by Em10_pldm00, never read
static UCHAR Em10_hajiki_no;           // cleared by Em10_pldm00, never read

// life by random index; normal difficulty
static USHORT Em10_life[16] =
{
    0x46,    // 0 //
    0x54,    // 1 //
    0x76,    // 2 //
    0x41,    // 3 //
    0x32,    // 4 //
    0x55,    // 5 //
    0x30,    // 6 //
    0x41,    // 7 //
    0x28,    // 8 //
    0x49,    // 9 //
    0x45,    // 10 //
    0x38,    // 11 //
    0x46,    // 12 //
    0x37,    // 13 //
    0x48,    // 14 //
    0x37     // 15 //
};
// life by random index; easy difficulty
static USHORT Em10_life_easy[16] =
{
    0x27,    // 0 //
    0x0D,    // 1 //
    0x1B,    // 2 //
    0x27,    // 3 //
    0x36,    // 4 //
    0x1B,    // 5 //
    0x27,    // 6 //
    0x55,    // 7 //
    0x1B,    // 8 //
    0x27,    // 9 //
    0x1B,    // 10 //
    0x1B,    // 11 //
    0x27,    // 12 //
    0x1B,    // 13 //
    0x27,    // 14 //
    0x1B     // 15 //
};
static USHORT Em23_life = 0x12C;         // Em23 life, normal; unused
static USHORT Em23_life_easy = 0x12C;    // Em23 life, easy; unused

// Em2a life, normal; unused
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
// Em2a life, easy; unused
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
static USHORT Em2b_life = 0xFA;          // Em2b life, normal; unused
static USHORT Em2b_life_easy = 0xC8;     // Em2b life, easy; unused

// life by random index; normal difficulty, SYS_WESTERN_VER
static USHORT Em10_life_flg40[16] =
{
    0x50,    // 0 //
    0x5E,    // 1 //
    0x80,    // 2 //
    0x4B,    // 3 //
    0x3C,    // 4 //
    0x5F,    // 5 //
    0x3A,    // 6 //
    0x4B,    // 7 //
    0x32,    // 8 //
    0x53,    // 9 //
    0x4F,    // 10 //
    0x42,    // 11 //
    0x50,    // 12 //
    0x41,    // 13 //
    0x52,    // 14 //
    0x41     // 15 //
};
// life by random index; easy difficulty, SYS_WESTERN_VER
static USHORT Em10_life_easy_flg40[16] =
{
    0x36,    // 0 //
    0x1C,    // 1 //
    0x36,    // 2 //
    0x36,    // 3 //
    0x46,    // 4 //
    0x28,    // 5 //
    0x36,    // 6 //
    0x64,    // 7 //
    0x28,    // 8 //
    0x36,    // 9 //
    0x46,    // 10 //
    0x36,    // 11 //
    0x36,    // 12 //
    0x46,    // 13 //
    0x36,    // 14 //
    0x28     // 15 //
};
static USHORT Em23_life_flg40 = 0xF0;         // Em23 life, normal, SYS_WESTERN_VER; unused
static USHORT Em23_life_easy_flg40 = 0xF0;    // Em23 life, easy, SYS_WESTERN_VER; unused

// Em2a life, normal, SYS_WESTERN_VER; unused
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
// Em2a life, easy, SYS_WESTERN_VER; unused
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
static USHORT Em2b_life_flg40 = 0xFA;         // Em2b life, normal, SYS_WESTERN_VER; unused
static USHORT Em2b_life_easy_flg40 = 0xC8;    // Em2b life, easy, SYS_WESTERN_VER; unused

// position of this include fixes the data order within the object
#include "PL\PL_ID.H"
#include "SPL\SPL_TBL.H"

// EM_MAIN: by Routine_0
static CODE_PTR Em10_routine_0[9] =
{
    &Em10_Init,       // 0 //
    &Em10_Move,       // 1 //
    &Em10_Damage,     // 2 //
    &Em10_Die,        // 3 //
    Spl_Scenario,     // 4 //
    0,                // 5 //
    0,                // 6 //
    &Em10_Dead,       // 7 //
    &Em10_Scenario    // 8 //
};

// Em10_Move: by Type & 0x3F; even upright, odd crawling
static CODE_PTR Em10_Move_type[14] =
{
    &Em10_Move_type00,    // 0 //
    &Em10_Move_type01,    // 1 //
    &Em10_Move_type00,    // 2 // TYPE_ZON_AO (low code)
    &Em10_Move_type01,    // 3 //
    &Em10_Move_type00,    // 4 // TYPE_ZON_UTU (low code)
    &Em10_Move_type01,    // 5 // TYPE_ZON_AODIE (low code)
    &Em10_Move_type00,    // 6 //
    &Em10_Move_type01,    // 7 // TYPE_ZON_UTUDIE (low code)
    &Em10_Move_type00,    // 8 //
    &Em10_Move_type01,    // 9 //
    &Em10_Move_type00,    // 10 //
    &Em10_Move_type01,    // 11 //
    &Em10_Move_type00,    // 12 //
    &Em10_Move_type01     // 13 //
};

// Em10_Move_type00: branch checks and steps of the upright zombie, by Routine_1
static CODE_PTR Em10_mv_br_type00[16] =
{
    &Em10_mv00_br,    // 0 //
    &Em10_mv01_br,    // 1 //
    &Em10_mv02_br,    // 2 //
    &Em10_mv03_br,    // 3 //
    &Em10_mv05_br,    // 4 //
    &Em10_mv06_br,    // 5 //
    &Em10_mv08_br,    // 6 //
    &Em10_mv07_br,    // 7 //
    &Em10_mv0a_br,    // 8 //
    &Em10_mv0b_br,    // 9 //
    &Em10_mv0c_br,    // 10 //
    &Em10_mv0d_br,    // 11 //
    &Em10_mv0e_br,    // 12 //
    &Em10_mv0f_br,    // 13 //
    &Em10_mv10_br,    // 14 //
    &Em10_mv11_br     // 15 //
};
static CODE_PTR Em10_mv_type00[16] =
{
    &Em10_mv00,    // 0 //
    &Em10_mv01,    // 1 //
    &Em10_mv02,    // 2 //
    &Em10_mv03,    // 3 //
    &Em10_mv05,    // 4 //
    &Em10_mv06,    // 5 //
    &Em10_mv08,    // 6 //
    &Em10_mv07,    // 7 //
    &Em10_mv0a,    // 8 //
    &Em10_mv0b,    // 9 //
    &Em10_mv0c,    // 10 //
    &Em10_mv0d,    // 11 //
    &Em10_mv0e,    // 12 //
    &Em10_mv0f,    // 13 //
    &Em10_mv10,    // 14 //
    &Em10_mv11     // 15 //
};

// Em10_Move_type01: branch checks and steps of the crawler, by Routine_1
static CODE_PTR Em10_mv_br_type01[3] =
{
    &Em10_mv04_br,    // 0 //
    &Em10_mv03_br,    // 1 //
    &Em10_mv09_br     // 2 //
};
static CODE_PTR Em10_mv_type01[3] =
{
    &Em10_mv04,    // 0 //
    &Em10_mv03,    // 1 //
    &Em10_mv09     // 2 //
};

// Em10_mv01 walk segments, by Timer3: low 15 bits timer base; bit 15 reverses the turn step while the player is over 5000 away
static USHORT Em10_walk_rnd[32] =
{
    0xBE, 0x8032,    // 0 //
    0x96, 0x8040,    // 1 //
    0x6E, 0x8040,    // 2 //
    0xB4, 0x8034,    // 3 //
    0x8C, 0x8034,    // 4 //
    0x78, 0x803A,    // 5 //
    0x96, 0x804E,    // 6 //
    0x8C, 0x8032,    // 7 //
    0x96, 0x803E,    // 8 //
    0x96, 0x8048,    // 9 //
    0x6E, 0x8046,    // 10 //
    0x78, 0x804A,    // 11 //
    0xB4, 0x8022,    // 12 //
    0x6E, 0x8034,    // 13 //
    0xC8, 0x8042,    // 14 //
    0xB4, 0x8042     // 15 //
};

// Em10_Damage: by [Routine_1 - 1][Damage_no]
static CODE_PTR Em10_dm[18][9] =
{
    { &Em10_dm00, &Em10_dm00, 0, &Em10_dm00, &Em10_dm00, 0, &Em10_dm00, &Em10_dm00, 0 },    // 0 //
    { &Em10_dm00, &Em10_dm00, 0, &Em10_dm00, &Em10_dm00, 0, &Em10_dm00, &Em10_dm00, 0 },    // 1 //
    { &Em10_dm00, &Em10_dm00, 0, &Em10_dm00, &Em10_dm00, 0, &Em10_dm00, &Em10_dm00, 0 },    // 2 //
    { &Em10_dm00, &Em10_dm00, 0, &Em10_dm00, &Em10_dm00, 0, &Em10_dm00, &Em10_dm00, 0 },    // 3 //
    { 0, 0, 0, 0, 0, 0, 0, 0, 0 },                                                          // 4 //
    { 0, 0, 0, 0, 0, 0, 0, 0, 0 },                                                          // 5 //
    { &Em10_dm05, &Em10_dm02, 0, &Em10_dm05, &Em10_dm01, 0, &Em10_dm05, &Em10_dm00, 0 },    // 6 //
    { &Em10_dm05, &Em10_dm02, 0, &Em10_dm05, &Em10_dm01, 0, &Em10_dm05, &Em10_dm01, 0 },    // 7 //
    { &Em10_dm05, &Em10_dm01, &Em10_dm01, &Em10_dm00, &Em10_dm00, &Em10_dm00, &Em10_dm00, &Em10_dm00, &Em10_dm00 },    // 8 //
    { &Em10_dm01, &Em10_dm01, &Em10_dm01, &Em10_dm00, &Em10_dm00, &Em10_dm00, &Em10_dm00, &Em10_dm00, &Em10_dm00 },    // 9 //
    { &Em10_dm01, &Em10_dm01, &Em10_dm01, &Em10_dm00, &Em10_dm00, &Em10_dm00, &Em10_dm00, &Em10_dm00, &Em10_dm00 },    // 10 //
    { &Em10_dm05, &Em10_dm04, 0, &Em10_dm05, &Em10_dm04, 0, &Em10_dm05, &Em10_dm04, 0 },    // 11 //
    { &Em10_dm00, &Em10_dm00, 0, &Em10_dm00, &Em10_dm00, 0, &Em10_dm00, &Em10_dm00, 0 },    // 12 //
    { &Em10_dm00, &Em10_dm00, 0, &Em10_dm00, &Em10_dm00, 0, &Em10_dm00, &Em10_dm00, 0 },    // 13 //
    { &Em10_dm08, &Em10_dm08, 0, &Em10_dm08, &Em10_dm08, 0, &Em10_dm08, &Em10_dm08, 0 },    // 14 //
    { &Em10_dm00, &Em10_dm00, 0, &Em10_dm00, &Em10_dm00, 0, &Em10_dm00, &Em10_dm00, 0 },    // 15 //
    { 0, 0, 0, 0, 0, 0, 0, 0, 0 },                                                          // 16 //
    { &Em10_dm08, &Em10_dm08, 0, &Em10_dm08, &Em10_dm08, 0, &Em10_dm08, &Em10_dm08, 0 }     // 17 //
};

// Em10_Damage, crawlers: by Routine_1 - 1
static CODE_PTR Em10_haidm[18] =
{
    &Em10_dm06,    // 0 //
    &Em10_dm06,    // 1 //
    &Em10_dm06,    // 2 //
    &Em10_dm06,    // 3 //
    &Em10_dm06,    // 4 //
    &Em10_dm06,    // 5 //
    &Em10_dm06,    // 6 //
    &Em10_dm06,    // 7 //
    &Em10_dm06,    // 8 //
    &Em10_dm06,    // 9 //
    &Em10_dm06,    // 10 //
    &Em10_dm06,    // 11 //
    &Em10_dm06,    // 12 //
    &Em10_dm06,    // 13 //
    &Em10_dm06,    // 14 //
    &Em10_dm06,    // 15 //
    &Em10_dm06,    // 16 //
    &Em10_dm06     // 17 //
};

// Dm_cnt decrement of Em10_dm00, by Routine_1 - 1
static UCHAR Em10_dm00_usonum[17] =
{
    9,     // 0 //
    15,    // 1 //
    15,    // 2 //
    35,    // 3 //
    0,     // 4 //
    0,     // 5 //
    0,     // 6 //
    0,     // 7 //
    0,     // 8 //
    0,     // 9 //
    0,     // 10 //
    0,     // 11 //
    20,    // 12 //
    0,     // 13 //
    0,     // 14 //
    0,     // 15 //
    0      // 16 //
};

// Em10_Die: by [Routine_1 - 1][Damage_no]
static CODE_PTR Em10_die[18][9] =
{
    { &Em10_die00, &Em10_die00, 0, &Em10_die00, &Em10_die00, 0, &Em10_die00, &Em10_die00, 0 },    // 0 //
    { &Em10_die00, &Em10_die00, 0, &Em10_die00, &Em10_die00, 0, &Em10_die00, &Em10_die00, 0 },    // 1 //
    { &Em10_die00, &Em10_die00, 0, &Em10_die00, &Em10_die00, 0, &Em10_die00, &Em10_die00, 0 },    // 2 //
    { &Em10_die00, &Em10_die00, 0, &Em10_die00, &Em10_die00, 0, &Em10_die00, &Em10_die00, 0 },    // 3 //
    { &Em10_dm05, &Em10_die03, 0, &Em10_dm05, &Em10_die03, 0, &Em10_dm05, &Em10_die03, 0 },        // 4 //
    { &Em10_dm05, &Em10_die03, 0, &Em10_dm05, &Em10_die03, 0, &Em10_dm05, &Em10_die03, 0 },        // 5 //
    { &Em10_dm05, &Em10_dm02, 0, &Em10_dm05, &Em10_die00, 0, &Em10_dm05, &Em10_die00, 0 },         // 6 //
    { &Em10_dm05, &Em10_die02, 0, &Em10_dm05, &Em10_die04, 0, &Em10_dm05, &Em10_die00, 0 },        // 7 //
    { &Em10_dm05, &Em10_die02, &Em10_die02, &Em10_die00, &Em10_die00, &Em10_die00, &Em10_die00, &Em10_die00, &Em10_die00 },    // 8 //
    { &Em10_die00, &Em10_die00, &Em10_die00, &Em10_die00, &Em10_die00, &Em10_die00, &Em10_die00, &Em10_die00, &Em10_die00 },    // 9 //
    { &Em10_die00, &Em10_die00, &Em10_die00, &Em10_die00, &Em10_die00, &Em10_die00, &Em10_die00, &Em10_die00, &Em10_die00 },    // 10 //
    { &Em10_die00, &Em10_die04, 0, &Em10_die00, &Em10_die04, 0, &Em10_die00, &Em10_die04, 0 },     // 11 //
    { &Em10_die00, &Em10_die00, 0, &Em10_die00, &Em10_die00, 0, &Em10_die00, &Em10_die00, 0 },     // 12 //
    { &Em10_die00, &Em10_die00, 0, &Em10_die00, &Em10_die00, 0, &Em10_die00, &Em10_die00, 0 },     // 13 //
    { &Em10_die00, &Em10_die00, 0, &Em10_die00, &Em10_die00, 0, &Em10_die00, &Em10_die00, 0 },     // 14 //
    { &Em10_die00, &Em10_die00, 0, &Em10_die00, &Em10_die00, 0, &Em10_die00, &Em10_die00, 0 },     // 15 //
    { &Em10_dm05, &Em10_die02, 0, &Em10_dm05, &Em10_die04, 0, &Em10_dm05, &Em10_die00, 0 },        // 16 //
    { &Em10_die00, &Em10_die00, 0, &Em10_die00, &Em10_die00, 0, &Em10_die00, &Em10_die00, 0 }      // 17 //
};

// Em10_Die, crawlers: by Routine_1 - 1
static CODE_PTR Em10_haidie[18] =
{
    &Em10_die01,    // 0 //
    &Em10_die01,    // 1 //
    &Em10_die01,    // 2 //
    &Em10_die01,    // 3 //
    &Em10_die01,    // 4 //
    &Em10_die01,    // 5 //
    &Em10_die01,    // 6 //
    &Em10_die01,    // 7 //
    &Em10_die01,    // 8 //
    &Em10_die01,    // 9 //
    &Em10_die01,    // 10 //
    &Em10_die01,    // 11 //
    &Em10_die01,    // 12 //
    &Em10_die01,    // 13 //
    &Em10_die01,    // 14 //
    &Em10_die01,    // 15 //
    &Em10_die01,    // 16 //
    &Em10_die01     // 17 //
};

// Em10_Scenario: by Routine_1
static CODE_PTR Em10_sce[5] =
{
    &Em10_sce00,    // 0 //
    &Em10_sce01,    // 1 //
    &Em10_sce02,    // 2 //
    &Em10_sce03,    // 3 //
    &Em10_sce04     // 4 //
};

// PLDAMEGE_EM: by Routine_1
static CODE_PTR Pldamage_Em10_tbl[4] =
{
    &Em10_pldm00,    // 0 //
    &Em10_pldm00,    // 1 //
    &Em10_pldm02,    // 2 //
    &Em10_pldm02     // 3 //
};

// PLDIE_EM: by Routine_1
static CODE_PTR Pldie_Em10_tbl[2] =
{
    &Em10_pldie00,    // 0 //
    &Em10_pldie00     // 1 //
};

VOID EM_MAIN(ENEMY_WORK* pEm)
{
    register PARTS_W* pP_ptr;    // root part, for the water depth check
    SVECTOR Sv;                  // unused; reserves a stack slot
    register VECTOR* pTv;        // Root_ck goal: the player or G.pEnemy[1]
    register ENEMY_WORK* pPl;    // the player

    pPl = (ENEMY_WORK*)&G.Player;
    pTv = (VECTOR*)&pPl->Pos_x;

    if (StatFlag(STAT_SUB_PLAYER))
    {
        if ((pEm->L_spl & 0xC0000000) == 0x40000000)
        {
            pTv = (VECTOR*)&G.pEnemy[1]->Pos_x;
        }

        // falls back to the player when the goal lies in no room area
        if (Guide_check(pTv->vx, pTv->vz) == 0xFF)
        {
            pTv = (VECTOR*)&pPl->Pos_x;
        }
    }

    // Root_ck reads the 0x400 flag as a UCHAR, so it acts as 0 and Rnd_area is unused
    Root_ck(pEm, pTv, EF(pEm)->Rnd_area, EF(pEm)->Etc_flg & EM10_EF_ROAM);

    if (!StopFlag(STOP_EM))
    {
        if ((pEm->Type & 1) || (EF(pEm)->Etc_flg & EM10_EF_DOWN))
        {
            pEm->Be_flg |= EM_BE_HIT_PART0;
        }

        if ((pEm->Be_flg & (EM_BE_HIT_PART0 | EM_BE_HIT_PART1)) == EM_BE_HIT_PART0)
        {
            pEm->Be_flg |= EM_BE_HIT_PART0;

            if (PlWeapon(pPl) != ITEM_14 && PlWeapon(pPl) != ITEM_18)
            {
                if ((pPl->Status_flg & STATUS_FLG_AIM_UP) && pPl->Pos_y - 1500 < pEm->Pos_y)
                {
                    pEm->Be_flg &= ~EM_BE_HIT_PART0;
                }

                if ((pPl->Status_flg & STATUS_FLG_AIM_LEVEL) && pPl->Pos_y - 1000 < pEm->Pos_y)
                {
                    pEm->Be_flg &= ~EM_BE_HIT_PART0;
                }
            }
        }

        if (EF(pEm)->Dam_s)
        {
            EF(pEm)->Dam_s--;
        }
        if (EF(pEm)->Ude_lock)
        {
            EF(pEm)->Ude_lock--;
        }

        if (pEm->Damage_cnt & DAMAGE_CNT_MASK)
        {
            pEm->Damage_cnt--;
        }

        if (EF(pEm)->Hanare_cnt)
        {
            EF(pEm)->Hanare_cnt--;
            G.Room_enemy_flg |= ROOM_EF_08;
        }

        Em10_routine_0[pEm->Routine_0](pEm, pEm->pSub0_kan_t_ptr, pEm->pSub0_seq_t_ptr);

        Em10_ude_down(pEm);

        EF(pEm)->A_timer++;

        pEm->pEnemy_ptr = (ULONG*)pPl;
        pEm->Neck_flg &= ~NECK_FLG_LOCK_BODY_YAW;

        if ((pEm->Type & EM_TYPE_SCE_FLG) || (EF(pEm)->Etc_flg & EM10_EF_NECK_LOCK))
        {
            pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW;
        }

        Rot_neck_em(pEm, pEm->Cdir_y);

        Em10_Kahannsin_walk(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr);

        if (pEm->Water && G.Player.Life >= 0)
        {
            pP_ptr = pEm->pSin_parts_ptr;
            if (pP_ptr->Workm.t[1] - 500 < pEm->Water && (pEm->Move_cnt & 0xF) == 1 && pEm->Spd_x >= 11)
            {
                Em10_water(pEm);
            }

            if ((*pEm->pNow_seq & 0xF8000000) == 0x8000000)
            {
                Em10_water(pEm);
            }

            if ((*pEm->pNow_seq & 0xF8000000) == 0x48000000)
            {
                Em10_water(pEm);
            }
        }

        Em10_Kubigoro(pEm);

        EF(pEm)->Old_r = *(ULONG*)&pEm->Routine_0;    // read by Em10_dm07 next frame

        Em_seq_sound(pEm);

        Oba_ck_em(pEm);
        Sca_ck_em(pEm, SCA_EM);
    }
}

static VOID Em10_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;    // part pointer
    SVECTOR Sv;                  // unused; reserves a stack slot
    register ULONG Tex;          // Id 0x1F texture variant; unset when Model_type has SHARE bits and no TEX bits

    UCHAR Em10_walk_no[8] =
    {
        0,    // 0 //
        2,    // 1 //
        0,    // 2 //
        2,    // 3 //
        0,    // 4 //
        2,    // 5 //
        2,    // 6 //
        0     // 7 //
    };

    *(LONG*)&pEm->Routine_0 = 1;

    pEm->Damage_flg = 0;
    pEm->Sce_flg = SCE_FLG_CLEAR;
    pEm->Down_cnt = 0;
    pEm->Damage_cnt = DAMAGE_CNT_NONE;

    if (SysFlag(SYS_WESTERN_VER))
    {
        pEm->Life = Em10_life_flg40[(Rnd() >> (Rnd() & 3)) & 0xF];
        if (SysFlag(SYS_EASY_MODE))
        {
            pEm->Life = Em10_life_easy_flg40[(Rnd() >> (Rnd() & 3)) & 0xF];
        }
    }
    else
    {
        pEm->Life = Em10_life[(Rnd() >> (Rnd() & 3)) & 0xF];
        if (SysFlag(SYS_EASY_MODE))
        {
            pEm->Life = Em10_life_easy[(Rnd() >> (Rnd() & 3)) & 0xF];
        }
    }

    if (!SysFlag(SYS_EASY_MODE) && G.Enemy_num < 4)
    {
        pEm->Life += 15;
    }

    pEm->D_life_u = 13;
    pEm->D_life_c = 13;
    pEm->D_life_d = 13;

    pP_ptr = &pEm->pSin_parts_ptr[8];
    pEm->Neck_flg = 0;
    pEm->Neck_no = 8;
    pP_ptr->Free[0] = 0;
    pP_ptr->Free[1] = 0;
    pP_ptr->Free[2] = 0x60;
    pP_ptr->Free[3] = 0x60;
    pP_ptr->Free[4] = 0x200;
    pP_ptr->Free[5] = 0x138;

    EF(pEm)->Walk_no = Em10_walk_no[(Rnd() >> (Rnd() & 3)) & 7];
    EF(pEm)->Etc_flg = 0;
    EF(pEm)->Kahan_r0 = 0;
    EF(pEm)->Dm_r0 = 0;
    EF(pEm)->Dm_cnt = (Rnd() & 0xF) + 0x10;
    EF(pEm)->Hanare_cnt = 0;
    EF(pEm)->Die_r0 = 0;
    EF(pEm)->A_timer = 0;
    EF(pEm)->Dam_s = 0;
    EF(pEm)->Fire_c = 0;
    EF(pEm)->Ude_down = 0;
    EF(pEm)->Ude_down_r0 = 0;

    // Id 0x11: life 250 and EM10_EF_FAST. SYS_WESTERN_VER: about one zombie in three also gets
    // EM10_EF_FAST, with Dm_cnt 32..47
    if (pEm->Id == EMD_11)
    {
        pEm->Life = 250;
        EF(pEm)->Etc_flg |= EM10_EF_FAST;
    }

    if (SysFlag(SYS_WESTERN_VER))
    {
        if (!((Rnd() >> (Rnd() & 3)) % 3))
        {
            EF(pEm)->Etc_flg |= EM10_EF_FAST;
            EF(pEm)->Dm_cnt = (Rnd() & 0xF) + 32;
        }
    }

    pEm->nOba = 1;
    pEm->Atd[0].Ofs_x = 0;
    pEm->Atd[0].Ofs_y = -1500;
    pEm->Atd[0].Ofs_z = 0;
    pEm->Atd[0].At_w = 500;
    pEm->Atd[0].At_h = 1500;
    pEm->Atd[0].At_d = 500;
    pEm->Atd[0].W = 500;
    pEm->Atd[0].D = 500;

    pEm->Eff_at_r = 500;

    pEm->Be_flg |= (EM_BE_HIT_PART0 | EM_BE_HIT_PART1);

    if (pEm->Id == EMD_13)
    {
        pEm->Parts0_pos_y = 0xE66;
    }
    if (pEm->Id == EMD_1E)
    {
        pEm->Parts0_pos_y = 0xE66;
    }

    SetMove(pEm, 1, 0, 0);
    if ((pEm->Type & 0x3F) == (TYPE_ZON_AO & 0x3F))
    {
        SetMove(pEm, 22, 0, 0);
        *(LONG*)&pEm->Routine_0 = 0x701;
        EF(pEm)->Etc_flg |= EM10_EF_POSE_B;
    }

    if ((pEm->Type & 0x3F) == (TYPE_ZON_UTU & 0x3F))
    {
        SetMove(pEm, 23, 0, 0);
        *(LONG*)&pEm->Routine_0 = 0x701;
    }

    if ((pEm->Type & 0x3F) == (TYPE_ZON_AODIE & 0x3F))
    {
        SetMove(pEm, 22, 0, 0);
        *(LONG*)&pEm->Routine_0 = 0x701;
        EF(pEm)->Etc_flg |= EM10_EF_POSE_B;
        pEm->Type = TYPE_ZON_AO;
        pEm->Life = -1;
        pEm->pSin_parts_ptr[8].Be_flg |= 0x4000;
    }

    if ((pEm->Type & 0x3F) == (TYPE_ZON_UTUDIE & 0x3F))
    {
        SetMove(pEm, 23, 0, 0);
        *(LONG*)&pEm->Routine_0 = 0x701;
        pEm->Type = TYPE_ZON_UTU;
        pEm->Life = -1;
        pEm->pSin_parts_ptr[8].Be_flg |= 0x4000;
    }

    if ((pEm->Type & 0x3F) == 6)
    {
        *(LONG*)&pEm->Routine_0 = 0x101;
    }

    if ((pEm->Type & 0x3F) == 8)
    {
        SetMove(pEm, 18, 0, 0);
        *(LONG*)&pEm->Routine_0 = 0x801;
    }

    if (pEm->Type & 1)
    {
        SetMove(pEm, 23, 0, 0);
        pEm->Type |= 0x2000;
        pEm->Be_flg &= ~(EM_BE_HIT_PART0 | EM_BE_HIT_PART1);
        pEm->Be_flg |= EM_BE_HIT_PART0;

        pEm->Atd[0].At_w = 200;
        pEm->Atd[0].At_d = 200;
        pEm->Atd[0].W = 200;
        pEm->Atd[0].D = 200;

        pEm->Atd[0].Ofs_y = -350;
        pEm->Atd[0].At_h = 350;

        pEm->Life /= 2;
    }

    if ((pEm->Type & 0x3F) == 1)
    {
        *(LONG*)&pEm->Routine_0 = 0x201;
    }

    if ((pEm->Type & 0x3F) == 3)
    {
        *(LONG*)&pEm->Routine_0 = 1;
    }

    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);

    if ((pEm->Type & 0x3F) == 0xA)
    {
        pEm->Damage_cnt |= DAMAGE_CNT_HOLD;
        EF(pEm)->Dm_r0 = 0;
        pEm->Atd[0].At_w = 0;
        pEm->Atd[0].At_d = 0;
        pEm->Atd[0].W = 0;
        pEm->Atd[0].D = 0;
        pEm->Atd[0].Ofs_y = -350;
        pEm->Atd[0].At_h = 350;
        pEm->Be_flg &= ~(EM_BE_HIT_PART0 | EM_BE_HIT_PART1);
        pEm->Be_flg |= EM_BE_HIT_PART0;
        EF(pEm)->Etc_flg &= ~EM10_EF_POSE_B;
        EF(pEm)->Etc_flg |= EM10_EF_DOWN;
        *(LONG*)&pEm->Routine_0 = 0xF01;
        pEm->Be_flg |= SC_AT;
        SetMove(pEm, 0, 0, 0);
        JointMove(pEm, (ULONG)pEm->pRoom_kan_t_ptr, (ULONG)pEm->pRoom_seq_t_ptr, JOINT_FWD, 0x100);
    }

    Kage_work_set(&pEm->pKage_work, 0, 0x2580190, 0, (VECTOR*)pEm->pSin_parts_ptr->Workm.t);

    if (pEm->Id == EMD_12)
    {
        if (Rnd() & 1)
        {
            pP_ptr = &pEm->pSin_parts_ptr[8];
            Texture_Move((MODEL_WORK*)&pP_ptr->Attribute, pEm->Tpage + 2, 0, pEm->Clut + 0x1E2);
        }

        if (!(Rnd() & 1))
        {
            pP_ptr = &pEm->pSin_parts_ptr[0];
            Texture_Move((MODEL_WORK*)&pP_ptr->Attribute, pEm->Tpage + 3, 0, pEm->Clut + 0x1E3);

            pP_ptr = &pEm->pSin_parts_ptr[16];
            Texture_Move((MODEL_WORK*)&pP_ptr->Attribute, pEm->Tpage + 3, 0, pEm->Clut + 0x1E3);

            pP_ptr = &pEm->pSin_parts_ptr[1];
            Texture_Move((MODEL_WORK*)&pP_ptr->Attribute, pEm->Tpage + 3, 0, pEm->Clut + 0x1E3);

            pP_ptr = &pEm->pSin_parts_ptr[2];
            Texture_Move((MODEL_WORK*)&pP_ptr->Attribute, pEm->Tpage + 3, 0, pEm->Clut + 0x1E3);

            pP_ptr = &pEm->pSin_parts_ptr[3];
            Texture_Move((MODEL_WORK*)&pP_ptr->Attribute, pEm->Tpage + 3, 0, pEm->Clut + 0x1E3);

            pP_ptr = &pEm->pSin_parts_ptr[4];
            Texture_Move((MODEL_WORK*)&pP_ptr->Attribute, pEm->Tpage + 3, 0, pEm->Clut + 0x1E3);

            pP_ptr = &pEm->pSin_parts_ptr[5];
            Texture_Move((MODEL_WORK*)&pP_ptr->Attribute, pEm->Tpage + 3, 0, pEm->Clut + 0x1E3);

            pP_ptr = &pEm->pSin_parts_ptr[6];
            Texture_Move((MODEL_WORK*)&pP_ptr->Attribute, pEm->Tpage + 3, 0, pEm->Clut + 0x1E3);

            pP_ptr = &pEm->pSin_parts_ptr[7];
            Texture_Move((MODEL_WORK*)&pP_ptr->Attribute, pEm->Tpage + 3, 0, pEm->Clut + 0x1E3);

            pP_ptr = &pEm->pSin_parts_ptr[9];
            Texture_Move((MODEL_WORK*)&pP_ptr->Attribute, pEm->Tpage + 3, 0, pEm->Clut + 0x1E3);

            pP_ptr = &pEm->pSin_parts_ptr[10];
            Texture_Move((MODEL_WORK*)&pP_ptr->Attribute, pEm->Tpage + 3, 0, pEm->Clut + 0x1E3);

            pP_ptr = &pEm->pSin_parts_ptr[11];
            Texture_Move((MODEL_WORK*)&pP_ptr->Attribute, pEm->Tpage + 2, 0, pEm->Clut + 0x1E2);

            pP_ptr = &pEm->pSin_parts_ptr[12];
            Texture_Move((MODEL_WORK*)&pP_ptr->Attribute, pEm->Tpage + 3, 0, pEm->Clut + 0x1E3);

            pP_ptr = &pEm->pSin_parts_ptr[13];
            Texture_Move((MODEL_WORK*)&pP_ptr->Attribute, pEm->Tpage + 3, 0, pEm->Clut + 0x1E3);

            pP_ptr = &pEm->pSin_parts_ptr[14];
            Texture_Move((MODEL_WORK*)&pP_ptr->Attribute, pEm->Tpage + 2, 0, pEm->Clut + 0x1E2);
        }
    }

    if (pEm->Id == EMD_1F)
    {
        if (!(pEm->Model_type & MODEL_TYPE_SHARE_MASK))
        {
            Tex = (Rnd() + (Rnd() << (Rnd() & 3))) % 3 + 1;
        }

        if (pEm->Model_type & MODEL_TYPE_TEX_MASK)
        {
            Tex = pEm->Model_type & MODEL_TYPE_TEX_MASK;
        }

        pP_ptr = &pEm->pSin_parts_ptr[0];
        Texture_Move((MODEL_WORK*)&pP_ptr->Attribute, pEm->Tpage + Tex, 0, pEm->Clut + 0x1E0 + Tex);

        pP_ptr = &pEm->pSin_parts_ptr[1];
        Texture_Move((MODEL_WORK*)&pP_ptr->Attribute, pEm->Tpage + Tex, 0, pEm->Clut + 0x1E0 + Tex);

        pP_ptr = &pEm->pSin_parts_ptr[2];
        Texture_Move((MODEL_WORK*)&pP_ptr->Attribute, pEm->Tpage + Tex, 0, pEm->Clut + 0x1E0 + Tex);

        pP_ptr = &pEm->pSin_parts_ptr[3];
        Texture_Move((MODEL_WORK*)&pP_ptr->Attribute, pEm->Tpage + Tex, 0, pEm->Clut + 0x1E0 + Tex);

        pP_ptr = &pEm->pSin_parts_ptr[4];
        Texture_Move((MODEL_WORK*)&pP_ptr->Attribute, pEm->Tpage + Tex, 0, pEm->Clut + 0x1E0 + Tex);

        pP_ptr = &pEm->pSin_parts_ptr[5];
        Texture_Move((MODEL_WORK*)&pP_ptr->Attribute, pEm->Tpage + Tex, 0, pEm->Clut + 0x1E0 + Tex);

        pP_ptr = &pEm->pSin_parts_ptr[6];
        Texture_Move((MODEL_WORK*)&pP_ptr->Attribute, pEm->Tpage + Tex, 0, pEm->Clut + 0x1E0 + Tex);

        pP_ptr = &pEm->pSin_parts_ptr[7];
        Texture_Move((MODEL_WORK*)&pP_ptr->Attribute, pEm->Tpage + Tex, 0, pEm->Clut + 0x1E0 + Tex);

        pP_ptr = &pEm->pSin_parts_ptr[9];
        Texture_Move((MODEL_WORK*)&pP_ptr->Attribute, pEm->Tpage + Tex, 0, pEm->Clut + 0x1E0 + Tex);

        pP_ptr = &pEm->pSin_parts_ptr[10];
        Texture_Move((MODEL_WORK*)&pP_ptr->Attribute, pEm->Tpage + Tex, 0, pEm->Clut + 0x1E0 + Tex);

        pP_ptr = &pEm->pSin_parts_ptr[12];
        Texture_Move((MODEL_WORK*)&pP_ptr->Attribute, pEm->Tpage + Tex, 0, pEm->Clut + 0x1E0 + Tex);

        pP_ptr = &pEm->pSin_parts_ptr[13];
        Texture_Move((MODEL_WORK*)&pP_ptr->Attribute, pEm->Tpage + Tex, 0, pEm->Clut + 0x1E0 + Tex);

        pP_ptr = &pEm->pSin_parts_ptr[16];
        Texture_Move((MODEL_WORK*)&pP_ptr->Attribute, pEm->Tpage + Tex, 0, pEm->Clut + 0x1E0 + Tex);
    }

    if (pEm->Type & TYPE_ZON_FIRE_FLG)
    {
        Em10_Firedm(pEm);
    }

    pP_ptr = &pEm->pSin_parts_ptr[15];
    pP_ptr->Be_flg = 0;

    pP_ptr = &pEm->pSin_parts_ptr[16];
    pP_ptr->Be_flg = 0;

    G.pPldamage_Em[pEm->Id - PLD_COUNT] = PLDAMEGE_EM;
    G.pPldie_Em[pEm->Id - PLD_COUNT] = PLDIE_EM;
}

static VOID Em10_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Em10_Move_type[pEm->Type & 0x3F](pEm, Kan, Seq);
}

static VOID Em10_Move_type00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Em10_mv_br_type00[pEm->Routine_1](pEm);

    Em10_mv_type00[pEm->Routine_1](pEm, Kan, Seq);
}

static VOID Em10_Move_type01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Em10_mv_br_type01[pEm->Routine_1](pEm);

    Em10_mv_type01[pEm->Routine_1](pEm, Kan, Seq);
}

static VOID Em10_mv00_br(ENEMY_WORK* pEm)
{
    register SHORT Dir0;         // 0 when the player is within 0x400 of the facing
    register SHORT Dir1;         // 0 when the player is within 800 of the facing
    register ULONG LL;           // distance to the player
    register ENEMY_WORK* pPl;    // the player
    LL = pEm->L_pl;
    pPl = (ENEMY_WORK*)&G.Player;
    Dir0 = Goto00_ck(pEm, pPl->Pos_x, pPl->Pos_z, 0x400);
    Dir1 = Goto00_ck(pEm, pPl->Pos_x, pPl->Pos_z, 800);

    if (LL < 5000 && !Dir0 && (pEm->Status_flg & STATUS_FLG_ROOT_CK))
    {
        *(LONG*)&pEm->Routine_0 = 0x101;
    }

    if (LL < 3000 && Dir1 && (G.Room_player_flg & (ROOM_PF_STATE_A | ROOM_PF_LOUD_STEP | ROOM_PF_WEAPON_B)) && (pEm->Status_flg & STATUS_FLG_ROOT_CK) && !(Rnd() & 1))
    {
        *(LONG*)&pEm->Routine_0 = 0xC01;
    }

    if (LL < 2000 && Dir0 && (pEm->Status_flg & STATUS_FLG_ROOT_CK) && (G.Room_player_flg & (ROOM_PF_STATE_A | ROOM_PF_STATE_B | ROOM_PF_LOUD_STEP | ROOM_PF_WEAPON_B)) && (Rnd() & 1))
    {
        *(LONG*)&pEm->Routine_0 = 0xC01;
    }
}

static VOID Em10_mv00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case 0:
        SetMove(pEm, 0, Rnd() & 0x1F, 15);
        pEm->Routine_2 = 1;

        pEm->Timer0 = Rnd() + 150;

        pEm->Timer1 = Rnd() + 300;

    case 1:
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);

        if ((USHORT)pEm->Timer1-- == 0)
        {
            if (!EF(pEm)->Dam_s && (Rnd() & 1))
            {
                Snd_se_enem(0xB, pEm);
                EF(pEm)->Dam_s = 150;
            }
            pEm->Timer1 = Rnd() + 300;
        }

        if (!pEm->Hokan_flg)
        {
            Foot_set_pl(pEm, 0, 1);
        }

        if (!pEm->Timer1 && !(Rnd() & 1))
        {
            pEm->Routine_2 = 2;
        }

        if (!pEm->Timer0 && pEm->L_pl < 7500 && (pEm->Status_flg & STATUS_FLG_ROOT_CK))
        {
            *(LONG*)&pEm->Routine_0 = 0x101;
        }

        if (pEm->Timer0)
        {
            pEm->Timer0--;
        }

        break;

    case 2:
        SetMove(pEm, EF(pEm)->Walk_no, 0, 15);
        pEm->Routine_2 = 3;
        pEm->Timer0 = Rnd() + 150;

        EF(pEm)->Rnd_area = Rnd_area();    // unused by Root_ck, see EM_MAIN
        EF(pEm)->Etc_flg |= EM10_EF_ROAM;

    case 3:
        Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x10);
        Spd_get(pEm, (ULONG)pEm->pKan_t_ptr, (ULONG)pEm->pSeq_t_ptr, JOINT_FWD);
        JointMove(pEm, (ULONG)pEm->pKan_t_ptr, (ULONG)pEm->pSeq_t_ptr, JOINT_FWD, 0x100);

        Add_speedXZ(pEm, 0);

        pEm->Timer0--;
        if (!pEm->Timer0)
        {
            pEm->Routine_2 = 0;
            EF(pEm)->Etc_flg &= ~EM10_EF_ROAM;
        }

        if (pEm->L_pl < 3000)
        {
            *(LONG*)&pEm->Routine_0 = 0x101;
            EF(pEm)->Etc_flg &= ~EM10_EF_ROAM;
        }

        if (pEm->L_pl < 7500 && (pEm->Status_flg & STATUS_FLG_ROOT_CK))
        {
            *(LONG*)&pEm->Routine_0 = 0x101;
            EF(pEm)->Etc_flg &= ~EM10_EF_ROAM;
        }
    }
}

static VOID Em10_seq_sound(ENEMY_WORK* pEm)
{
    if ((*pEm->pNow_seq & 0x8000000) && (*pEm->pNow_seq >> 28) < 2)
    {
        Snd_se_enem(*pEm->pNow_seq >> 28, pEm);
    }
}

static VOID Em10_mv01_br(ENEMY_WORK* pEm)
{
    register SHORT Dir0;         // 0 when the player is within 0x400 of the facing
    register SHORT Dir1;         // 0 when the player is within 0x200 of the facing
    register ULONG LL;           // distance to the player
    register ENEMY_WORK* pPl;    // the player

    LL = pEm->L_pl;

    pPl = (ENEMY_WORK*)&G.Player;
    Dir0 = Goto00_ck(pEm, pPl->Pos_x, pPl->Pos_z, 0x400);
    Dir1 = Goto00_ck(pEm, pPl->Pos_x, pPl->Pos_z, 0x200);
    Goto00_ck(pEm, pPl->Pos_x, pPl->Pos_z, 0x514);

    // the two Em10_mv10 triggers are held off by Ude_lock
    if (!EF(pEm)->Ude_lock)
    {
        if ((pEm->L_spl & 0xC0000000) && (pEm->L_spl & 0x3FFFFFFF) < 2000 && !Goto01_ck(pEm, pEm->Dir_spl, 0x100))
        {
            *(LONG*)&pEm->Routine_0 = 0xE01;
            return;
        }

        if (!EF(pEm)->Ude_lock && !Dir1 && LL < 2000 && pEm->nFloor != pPl->nFloor && !pPl->Damage_cnt)
        {
            *(LONG*)&pEm->Routine_0 = 0xE01;
        }
    }

    if ((pEm->Sce_free0 & 0xC000) && (pEm->Sca_info & SCA_HIT_SOLID))
    {
        *(LONG*)&pEm->Routine_0 = 0xA01;
    }

    if (LL < 3500 && Dir0 && (G.Room_player_flg & (ROOM_PF_STATE_A | ROOM_PF_LOUD_STEP | ROOM_PF_WEAPON_B)) && !(Rnd() & 3))
    {
        *(LONG*)&pEm->Routine_0 = 0xC01;
    }

    if (LL < 2500 && Dir0 && (G.Room_player_flg & (ROOM_PF_STATE_A | ROOM_PF_STATE_B | ROOM_PF_LOUD_STEP | ROOM_PF_WEAPON_B)) && !(Rnd() & 1))
    {
        *(LONG*)&pEm->Routine_0 = 0xC01;
    }

    if (pPl->Id != PLD_0F)
    {
        if (LL < 1200 && !(pPl->Damage_cnt & DAMAGE_CNT_HOLD) && pEm->nFloor == pPl->nFloor)
        {
            if (!(EF(pEm)->Etc_flg & EM10_EF_ARM_L))
            {
                if (!Dir_pos_ck((VECTOR*)&pEm->Pos_x, (VECTOR*)&pPl->Pos_x, pEm->Cdir_y + 0x100, 0x100))
                {
                    *(LONG*)&pEm->Routine_0 = 0x301;
                    pPl->Damage_cnt |= DAMAGE_CNT_HOLD;
                }
            }

            if (!(EF(pEm)->Etc_flg & EM10_EF_ARM_R))
            {
                if (!Dir_pos_ck((VECTOR*)&pEm->Pos_x, (VECTOR*)&pPl->Pos_x, pEm->Cdir_y - 0x100, 0x100))
                {
                    *(LONG*)&pEm->Routine_0 = 0x301;
                    pPl->Damage_cnt |= DAMAGE_CNT_HOLD;
                }
            }
        }
    }
    else
    {
        if (!EF(pEm)->Ude_lock && !Dir1 && LL < 2000 && !pPl->Damage_cnt)
        {
            *(LONG*)&pEm->Routine_0 = 0xE01;
        }
    }

    // player down at Life -0x8000 ahead: feeds, starting at Routine_2 6
    if (pPl->Life == -0x8000 && !Dir1 && LL < 1000)
    {
        *(LONG*)&pEm->Routine_0 = 0x60801;
        pEm->Type |= EM_TYPE_SCE_FLG;
    }
}

static VOID Em10_mv01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register SHORT Dir;    // Goto00 turn step

    switch (pEm->Routine_2)
    {
    case 0:
        SetMove(pEm, EF(pEm)->Walk_no, 0, 15);
        pEm->Routine_2 = 1;

        pEm->Timer3 = (Rnd() & 0xF) << 1;
        pEm->Timer0 = (Em10_walk_rnd[pEm->Timer3] & 0x7FFF) + Rnd();

        pEm->Timer2 = (Rnd() & 0x1F) + 30;

        Spd_get(pEm, (ULONG)pEm->pKan_t_ptr, (ULONG)pEm->pSeq_t_ptr, JOINT_FWD);
        pEm->Move_cnt = Rnd() & 0x1F;
        Spd_get(pEm, (ULONG)pEm->pKan_t_ptr, (ULONG)pEm->pSeq_t_ptr, JOINT_FWD);

        pEm->Timer1 = (Rnd() >> 3) + 100;

    case 1:

        if ((USHORT)pEm->Timer0-- == 0)
        {
            pEm->Timer3++;
            if (pEm->Timer3 >= 32)
            {
                pEm->Timer3 = 0;
            }
            pEm->Timer0 = (Em10_walk_rnd[pEm->Timer3] & 0x7FFF) + (Rnd() & 0x1F);

            pEm->Cdir_y -= 0x10 - ((Rnd() & 1) << 5);
        }

        if (pEm->L_pl > 5000)
        {
            Dir = 8 - ((Em10_walk_rnd[pEm->Timer3] >> 15) << 4);
        }
        else
        {
            Dir = 8;
        }

        Goto00(pEm, pEm->Dest_x, pEm->Dest_z, Dir);

        {
            CHAR _t2 = pEm->Timer2;    // Timer2 before the decrement, which is stored before the test
            pEm->Timer2 = _t2 - 1;
            if ((SCHAR)_t2 == 0)
            {
                pEm->Timer2 = (Rnd() & 0xF) + 30;
                Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x10);

                if (!EF(pEm)->Dam_s)
                {
                    if (!(Rnd() & 0x1F))
                    {
                        Snd_se_enem(10, pEm);
                        EF(pEm)->Dam_s = 150;
                    }
                    else if (!(Rnd() & 0x1F))
                    {
                        Snd_se_enem(11, pEm);
                        EF(pEm)->Dam_s = 150;
                    }
                }
            }
        }

        if (pEm->L_pl < 3000)
        {
            Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x10);
        }

        Spd_get(pEm, (ULONG)pEm->pKan_t_ptr, (ULONG)pEm->pSeq_t_ptr, JOINT_FWD);
        JointMove(pEm, (ULONG)pEm->pKan_t_ptr, (ULONG)pEm->pSeq_t_ptr, JOINT_FWD, 0x100);

        if ((pEm->Type & TYPE_ZON_FIRE_FLG) || (EF(pEm)->Etc_flg & EM10_EF_FAST))
        {
            if (pEm->Move_cnt % 3 == 2)
            {
                Em10_seq_sound(pEm);
                Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 8);
                Joint_move_skip(pEm, (ULONG)pEm->pSeq_t_ptr);
            }
        }

        Add_speedXZ(pEm, 0);

        pEm->Timer1--;
        if (!pEm->Timer1)
        {
            pEm->Timer1 = (Rnd() >> 3) + 100;
            if (!(Rnd() & 3) && pEm->L_pl < 5000)
            {
                *(LONG*)&pEm->Routine_0 = 0x201;
            }
        }

        if ((pEm->Type & TYPE_ZON_FIRE_FLG) || (EF(pEm)->Etc_flg & EM10_EF_RYUDM))
        {
            if (!(EF(pEm)->A_timer & 7) && (EF(pEm)->Etc_flg & EM10_EF_BURN))
            {
                pEm->Cdir_y -= -0x40 + (((Rnd() >> (Rnd() & 3)) & 1) << 7);
                pEm->Life--;

                if (pEm->Life < 0)
                {
                    *(LONG*)&pEm->Routine_0 = (ITEM_10 << 8) | 3;
                    if (EF(pEm)->Etc_flg & EM10_EF_RYUDM)
                    {
                        *(LONG*)&pEm->Routine_0 = (ITEM_11 << 8) | 3;
                    }
                    pEm->Damage_no = 4;
                    pEm->Damage_cnt |= DAMAGE_CNT_HOLD;
                    EF(pEm)->Etc_flg |= EM10_EF_DRAIN_DEAD;
                    return;
                }
            }

            if (EF(pEm)->Etc_flg & EM10_EF_RYUDM)
            {
                pEm->Cdir_y -= -0x40 + (Rnd() >> 1);
            }
        }

        if (pEm->L_pl < 2000 && !Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x200) && !(G.Player.Damage_cnt & DAMAGE_CNT_HOLD))
        {
            *(LONG*)&pEm->Routine_0 = 0x201;
        }

        if ((G.Room_player_flg & ROOM_PF_LOUD_STEP) && pEm->L_pl < 2500 && !Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x52C))
        {
            *(LONG*)&pEm->Routine_0 = 0x201;
        }
    }
}

static VOID Em10_mv02_br(ENEMY_WORK* pEm)
{
    register SHORT Dir0;         // 0 when the player is within 0x400 of the facing
    register SHORT Dir1;         // 0 when the player is within 0x200 of the facing
    register ULONG LL;           // distance to the player
    register ENEMY_WORK* pPl;    // the player
    LL = pEm->L_pl;

    pPl = (ENEMY_WORK*)&G.Player;
    Dir0 = Goto00_ck(pEm, pPl->Pos_x, pPl->Pos_z, 0x400);
    Dir1 = Goto00_ck(pEm, pPl->Pos_x, pPl->Pos_z, 0x200);
    Goto00_ck(pEm, pPl->Pos_x, pPl->Pos_z, 0x514);

    if (!EF(pEm)->Ude_lock)
    {
        if ((pEm->L_spl & 0xC0000000) && (pEm->L_spl & 0x3FFFFFFF) < 2000 && !Goto01_ck(pEm, pEm->Dir_spl, 0x100))
        {
            *(LONG*)&pEm->Routine_0 = 0xE01;
            return;
        }

        if (!EF(pEm)->Ude_lock && !Dir1 && LL < 2000 && pEm->nFloor != pPl->nFloor && !pPl->Damage_cnt)
        {
            *(LONG*)&pEm->Routine_0 = 0xE01;
        }
    }

    if ((pEm->Sce_free0 & 0xC000) && (pEm->Sca_info & SCA_HIT_SOLID))
    {
        *(LONG*)&pEm->Routine_0 = 0xA01;
    }

    if (LL < 3000 && Dir0 && (G.Room_player_flg & (ROOM_PF_STATE_A | ROOM_PF_STATE_B | ROOM_PF_LOUD_STEP | ROOM_PF_WEAPON_B)) && !(Rnd() & 1))
    {
        *(LONG*)&pEm->Routine_0 = 0xC01;
    }

    if (pPl->Id != PLD_0F)
    {
        if (LL < 1200 && !(pPl->Damage_cnt & DAMAGE_CNT_HOLD) && pEm->nFloor == pPl->nFloor)
        {
            if (!(EF(pEm)->Etc_flg & EM10_EF_ARM_L))
            {
                if (!Dir_pos_ck((VECTOR*)&pEm->Pos_x, (VECTOR*)&pPl->Pos_x, pEm->Cdir_y + 0x100, 0x100))
                {
                    *(LONG*)&pEm->Routine_0 = 0x301;
                    pPl->Damage_cnt |= DAMAGE_CNT_HOLD;
                }
            }

            if (!(EF(pEm)->Etc_flg & EM10_EF_ARM_R))
            {
                if (!Dir_pos_ck((VECTOR*)&pEm->Pos_x, (VECTOR*)&pPl->Pos_x, pEm->Cdir_y - 0x100, 0x100))
                {
                    *(LONG*)&pEm->Routine_0 = 0x301;
                    pPl->Damage_cnt |= DAMAGE_CNT_HOLD;
                }
            }
        }
    }
    else
    {
        if (!EF(pEm)->Ude_lock && !Dir1 && LL < 2000 && !pPl->Damage_cnt)
        {
            *(LONG*)&pEm->Routine_0 = 0xE01;
        }
    }

    if (pPl->Life == -0x8000 && !Dir1 && LL < 1000)
    {
        *(LONG*)&pEm->Routine_0 = 0x60801;
        pEm->Type |= EM_TYPE_SCE_FLG;
    }
}

static VOID Em10_mv02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case 0:
        SetMove(pEm, EF(pEm)->Walk_no + 4, 0, 15);
        pEm->Routine_2 = 1;

        pEm->Timer0 = (Rnd() & 0x3F) + 180;

        if (!EF(pEm)->Dam_s)
        {
            if (!(Rnd() & 1))
            {
                Snd_se_enem(10, pEm);
            }
            else
            {
                Snd_se_enem(11, pEm);
            }
            EF(pEm)->Dam_s = 150;
        }

        Spd_get(pEm, (ULONG)pEm->pKan_t_ptr, (ULONG)pEm->pSeq_t_ptr, JOINT_FWD);
        pEm->Move_cnt = Rnd() & 0x1F;
        Spd_get(pEm, (ULONG)pEm->pKan_t_ptr, (ULONG)pEm->pSeq_t_ptr, JOINT_FWD);
        pEm->Timer1 = (Rnd() & 0x1F) + 45;    // wall-hit frames until the next turn-away
        pEm->Timer2 = 0;

    case 1:
        if (!*(SCHAR*)&pEm->Timer2)    // Timer2: frames left turning away
        {
            Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x10);
        }
        else
        {
            Goto00(pEm, pEm->Dest_x, pEm->Dest_z, -0x10);
            pEm->Timer2--;
        }

        if (pEm->Sca_info & SCA_HIT_SOLID)
        {
            if ((USHORT)pEm->Timer1-- == 0)
            {
                pEm->Timer1 = (Rnd() & 0x1F) + 45;
                pEm->Timer2 = (Rnd() & 7) + 5;
            }
        }

        Spd_get(pEm, (ULONG)pEm->pKan_t_ptr, (ULONG)pEm->pSeq_t_ptr, JOINT_FWD);
        JointMove(pEm, (ULONG)pEm->pKan_t_ptr, (ULONG)pEm->pSeq_t_ptr, JOINT_FWD, 0x100);

        if ((pEm->Type & TYPE_ZON_FIRE_FLG) || (EF(pEm)->Etc_flg & EM10_EF_FAST))
        {
            if (pEm->Move_cnt % 3 == 2)
            {
                Em10_seq_sound(pEm);
                Joint_move_skip(pEm, (ULONG)pEm->pSeq_t_ptr);
            }
        }

        Add_speedXZ(pEm, 0);

        if ((pEm->Type & TYPE_ZON_FIRE_FLG) || (EF(pEm)->Etc_flg & EM10_EF_RYUDM))
        {
            if (!(EF(pEm)->A_timer & 7) && (EF(pEm)->Etc_flg & EM10_EF_BURN))
            {
                pEm->Life--;

                if (pEm->Life < 0)
                {
                    *(LONG*)&pEm->Routine_0 = (ITEM_10 << 8) | 3;
                    if (EF(pEm)->Etc_flg & EM10_EF_RYUDM)
                    {
                        *(LONG*)&pEm->Routine_0 = (ITEM_11 << 8) | 3;
                    }
                    pEm->Damage_no = 4;
                    pEm->Damage_cnt |= DAMAGE_CNT_HOLD;
                    EF(pEm)->Etc_flg |= EM10_EF_DRAIN_DEAD;
                    return;
                }
            }

            if (EF(pEm)->Etc_flg & EM10_EF_RYUDM)
            {
                pEm->Cdir_y -= -0x40 + (Rnd() >> 1);
            }
        }

        if ((USHORT)pEm->Timer0-- == 0 || (G.Player.Damage_cnt & DAMAGE_CNT_HOLD))
        {
            *(LONG*)&pEm->Routine_0 = 0x101;
        }

        if ((pEm->L_pl > 5000 || Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x400)) && pEm->Timer0 < 120)
        {
            *(LONG*)&pEm->Routine_0 = 0x101;
        }
    }
}

static VOID Em10_mv03_br(ENEMY_WORK* pEm)
{
}

static VOID Em10_mv03(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    // motion by Flg; only column 0 is read
    UCHAR Em10_mv03_type[4][2] =
    {
        { 11, 11 },    // 0 //
        { 14, 14 },    // 1 //
        { 11, 11 },    // 2 //
        { 14, 14 }     // 3 //
    };
    SVECTOR Sv;                  // Esp_call spawn offset
    register PARTS_W* pP_ptr;    // part pointer
    MATRIX M;                    // unused; reserves a stack slot

    // by Flg: { Move_cnt of the bite, damage for Pl_life_down }
    UCHAR Em10_mv03_atck[4][2] =
    {
        { 16, 20 },    // 0 //
        { 1, 5 },      // 1 //
        { 16, 30 },    // 2 //
        { 1, 10 }      // 3 //
    };
    register ENEMY_WORK* pT;     // enemy in contact, G.pEnemy[At_em_no]
    register ULONG Flg;          // Flg&1: crawling bite (Type & 1); Flg&2: Id 0x11/0x17 variant
    register ULONG Life_ck;      // Pl_life_down result: 1 life clamped to 0, 2 died
    register ENEMY_WORK* pPl;    // the player
    register ULONG Up;           // case 8: nonzero makes the zombie fall down

    pPl = (ENEMY_WORK*)&G.Player;
    Flg = pEm->Type & 1;
    if (pEm->Id == EMD_17 || pEm->Id == EMD_11)
    {
        Flg += 2;
    }

    switch (pEm->Routine_2)
    {
    case 0:
        SetMove(pEm, Em10_mv03_type[Flg][0], 0, 15);
        pEm->Routine_2 = 1;
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x800);

        pPl->pEnemy_ptr = (ULONG*)pEm;
        Set_base_pos(pPl, Kan, Seq, JOINT_FWD);
        *(LONG*)&pPl->Routine_0 = (Cdir_ck(pEm, pPl) << 8) | PL_R0_EM_DAMAGE;

        if (Flg & 1)
        {
            pPl->Routine_1 += 2;
        }

        pPl->pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
        pPl->pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;

        pPl->Damage_cnt |= DAMAGE_CNT_HOLD;

        pEm->Damage_cnt = 0xF;

        pEm->Be_flg |= EM_BE_GRAPPLE_OK;
        pPl->Be_flg |= EM_BE_GRAPPLE_OK;

        if (!EF(pEm)->Dam_s)
        {
            if (Rnd() & 1)
            {
                Snd_se_enem(10, pEm);
            }
            else
            {
                Snd_se_enem(11, pEm);
            }
            EF(pEm)->Dam_s = 150;
        }

        Pad_vib_fade_set(20, 0, 250, 0);

    case 1:

        Null_pos_set(pEm, Kan, Seq, JOINT_FWD);

        pEm->Routine_2 += JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
        break;

    case 2:
        SetMove(pEm, Em10_mv03_type[Flg][0] + 1, 0, 0);
        pEm->Routine_2 = 3;
        pEm->Timer0 = 148;

    case 3:

        Null_pos_set(pEm, Kan, Seq, JOINT_FWD);

        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);

        pEm->Timer0 = pEm->Timer0 - 2 - Gacha_ch() * 5;
        if (pEm->Timer0 < 0)
        {
            pEm->Routine_2 = 4;

            pPl->Routine_2 = 4;
        }

        if (pEm->Move_cnt == Em10_mv03_atck[Flg][0])
        {
            Pad_vib_set1(6, 250, 0);
            Pad_vib_set0(10, 0);
            Pad_vib_set1(4, 250, 15);
            Pad_vib_set0(4, 13);

            Snd_se_enem(3, pEm);

            Life_ck = Pl_life_down(Em10_mv03_atck[Flg][1], Flg & 1);

            if (Life_ck & 1)
            {
                pEm->Routine_2 = 4;

                pPl->Routine_2 = 4;

                pPl->Timer2 = 1;
            }

            if (Life_ck & 2)
            {
                *(LONG*)&pEm->Routine_0 = 0x601;
                *(LONG*)&G.Player.Routine_0 = (Cdir_ck(pEm, pPl) << 8) | PL_R0_EM_DIE;

                G.System_flg |= SYS_DIE_BLOOD;
            }
        }

        break;

    case 4:
        SetMove(pEm, Em10_mv03_type[Flg][0] + 2, 0, 7);
        pEm->Routine_2 = 5;

        pEm->Timer0 = 0;
        pEm->Timer2 = 0;
        Pad_vib_set1(4, 250, 10);

    case 5:
        // upright bite only, at random while neither arm flag is set: starts Em10_ude_down. Ude_flg
        // EM10_UDE_FLG_ARM set: parts 12..14 come off and EM10_EF_ARM_L is set; clear: parts 9..11 and EM10_EF_ARM_R
        if (!(EF(pEm)->Etc_flg & (EM10_EF_ARM_L | EM10_EF_ARM_R)) && pEm->Move_cnt == 3 && !(Flg & 1) && !((Rnd() >> (Rnd() & 3)) & 0xF))
        {
            EF(pEm)->Ude_down_r0 = 1;
            EF(pEm)->Ude_flg = Cdir_ck(pEm, pPl);
            EF(pEm)->Ude_flg |= Rnd() & EM10_UDE_FLG_ARM;
            EF(pEm)->Etc_flg |= EM10_EF_ARM_R;
            if (EF(pEm)->Ude_flg & EM10_UDE_FLG_ARM)
            {
                EF(pEm)->Etc_flg &= ~EM10_EF_ARM_R;
                EF(pEm)->Etc_flg |= EM10_EF_ARM_L;
            }
        }

        Null_pos_set(pEm, Kan, Seq, JOINT_FWD);

        pEm->Routine_2 += JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);

        if (Flg & 1)
        {
            if ((!(pPl->Id & PLD_CLAIRE) && pPl->Id < PLD_0B) || pPl->Id == PLD_0C || pPl->Id == PLD_0D || pPl->Id == PLD_0B)
            {
                if (pEm->Move_cnt == 0x16)
                {
                    pP_ptr = &pEm->pSin_parts_ptr[8];
                    pP_ptr->Be_flg |= 0x4A;
                    pP_ptr->Free[0] = pEm->Cdir_y;
                    pP_ptr->Free[4] = 0;
                    pP_ptr->Free[2] = 0;
                    pP_ptr->Free[1] = 0;
                    pP_ptr->Free[3] = 0;
                    pP_ptr->Free[6] = 0;
                    pP_ptr->Poly_rgb = 0x101040;

                    pP_ptr = pEm->pSin_parts_ptr;
                    Sv.vx = 0;
                    Sv.vy = -600;
                    Sv.vz = 0;

                    EspCall(0x08, 0, 0, ONE, pEm->Cdir_y, &pP_ptr->Workm, &Sv);

                    Snd_se_enem(2, pEm);
                    Pad_vib_set1(4, 250, 0);
                }
            }
            else
            {
                if (pEm->Move_cnt == 0x1B)
                {
                    EF(pEm)->Etc_flg |= EM10_EF_HEAD_ST;

                    Snd_se_enem(8, pEm);
                    Pad_vib_set1(4, 250, 0);
                }
            }

            if (pEm->Move_cnt >= 23 && pEm->Move_cnt <= 41)
            {
                if (pEm->Move_cnt & 1)
                {
                    pP_ptr = &pEm->pSin_parts_ptr[8];
                    Sv.vx = 0;
                    Sv.vy = 100;

                    Sv.vz = 0;
                    EspCall(0x00, 0, 0, ONE, pEm->Cdir_y + (Rnd() << 2) - 0x200, &pP_ptr->Workm, &Sv);
                }
            }
        }

        if (!(Flg & 1))
        {
            if (pEm->Move_cnt == 7)
            {
                pEm->Routine_2 = 7;
            }
        }
        break;

    case 6:
        *(LONG*)&pEm->Routine_0 = 7;
        pEm->Life = -1;
        EF(pEm)->Etc_flg &= ~EM10_EF_POSE_B;
        pEm->Be_flg &= ~(EM_BE_HIT_PART0 | EM_BE_HIT_PART1);
        pEm->Be_flg |= EM_BE_HIT_PART0;
        pEm->Damage_cnt |= DAMAGE_CNT_HOLD;

        break;

    case 7:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        pEm->Routine_2 = 8;

    case 8:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        pEm->Routine_2 += JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);

        pEm->Spd_x -= 30;

        Add_speedXZ(pEm, 0);

        // at frame 0x16 falls down with chance 15/16; 1/4 when G.SaveData.Sce_timer is 3
        Up = 0;
        if (pEm->Move_cnt == 0x16)
        {
            if (G.SaveData.Sce_timer != 3)
            {
                Up = (((Rnd() >> (Rnd() & 3)) & 0xF) ^ 2) != 0;
            }
            if (G.SaveData.Sce_timer == 3 && !(Rnd() & 3))
            {
                Up = 1;
            }
        }
        if (Up)
        {
            *(LONG*)&pEm->Routine_0 = 0x501;
            EF(pEm)->Dm_cnt = (Rnd() & 0xF) + 0x10;

            EF(pEm)->Etc_flg &= ~EM10_EF_SHOVE;

            pEm->Timer2 = 1;
            EF(pEm)->Etc_flg &= 0xFFFF;    // no effect; also below
            EF(pEm)->Etc_flg |= EM10_EF_POSE_B;
            SetMove(pEm, 2, (SCHAR)pEm->Timer2 * 10 + 10, 10);
            pEm->Routine_2 = 1;
            EF(pEm)->Etc_flg &= 0xFFFF;

            EF(pEm)->Etc_flg |= (EM10_EF_NECK_LOCK | EM10_EF_DOWN);
            pEm->Be_flg &= ~(EM_BE_HIT_PART0 | EM_BE_HIT_PART1);
            pEm->Be_flg |= EM_BE_HIT_PART0;
            pEm->Damage_cnt |= DAMAGE_CNT_HOLD;
            EF(pEm)->Dm_r0 = 0;
            pEm->Timer3 = 0;
            pEm->Type |= 0x2000;
            if (Rnd() & 1)
            {
                Snd_se_enem(12, pEm);
            }
            else
            {
                Snd_se_enem(13, pEm);
            }
            pEm->Timer0 = 1;
            break;
        }

        if (pEm->Move_cnt >= 7 && pEm->Move_cnt <= 24 && pEm->At_em_no != 0xFF)
        {
            pT = G.pEnemy[pEm->At_em_no];

            if ((pT->Id & 0x10) && pT->Life >= 0 && !(pT->Type & 1) && !pT->Damage_cnt && !(EF(pT)->Etc_flg & EM10_EF_SHOVE) && !(pT->Type & 0x2000))
            {
                *(LONG*)&pT->Routine_0 = 0x901;

                pT->Timer3 = Cdir_ck(pEm, pT);

                Snd_se_enem(4, pEm);
            }
        }

        break;

    case 9:
        *(LONG*)&pEm->Routine_0 = 1;
    }
}

static VOID Em10_mv04_br(ENEMY_WORK* pEm)
{
    register ULONG LL;           // distance to the player
    register ENEMY_WORK* pPl;    // the player
    LL = pEm->L_pl;
    pPl = (ENEMY_WORK*)&G.Player;
    Goto00_ck(pEm, pPl->Pos_x, pPl->Pos_z, 0x400);     // result unused
    Goto00_ck(pEm, pPl->Pos_x, pPl->Pos_z, 0x100);
    if (LL < 1300 && !(pPl->Damage_cnt & DAMAGE_CNT_HOLD) && pEm->nFloor == pPl->nFloor)
    {
        if (!(EF(pEm)->Etc_flg & EM10_EF_ARM_L))
        {
            if (!Dir_pos_ck((VECTOR*)&pEm->Pos_x, (VECTOR*)&pPl->Pos_x, pEm->Cdir_y + 0x100, 0x100))
            {
                *(LONG*)&pEm->Routine_0 = 0x101;
                pPl->Damage_cnt |= DAMAGE_CNT_HOLD;
            }
        }
        if (!(EF(pEm)->Etc_flg & EM10_EF_ARM_R))
        {
            if (!Dir_pos_ck((VECTOR*)&pEm->Pos_x, (VECTOR*)&pPl->Pos_x, pEm->Cdir_y - 0x100, 0x100))
            {
                *(LONG*)&pEm->Routine_0 = 0x101;
                pPl->Damage_cnt |= DAMAGE_CNT_HOLD;
            }
        }
    }
}

static VOID Em10_mv04(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case 0:
        SetMove(pEm, 5, 0, 15);
        pEm->Routine_2 = 1;
        pEm->Timer0 = (Rnd() & 7) + 7;

        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        pEm->Move_cnt = Rnd() & 0xF;
        Spd_get(pEm, Kan, Seq, JOINT_FWD);

    case 1:
        if (pEm->Spd_x > 20)
        {
            Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x18);
            if ((USHORT)pEm->Timer0-- == 0)
            {
                Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x18);
                pEm->Timer0 = (Rnd() & 7) + 7;
            }
        }

        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
        Add_speedXZ(pEm, 0);
    }
}

static VOID Em10_mv05_br(ENEMY_WORK* pEm)
{
}

static VOID Em10_mv05(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
}

static VOID Em10_mv06_br(ENEMY_WORK* pEm)
{
}

static VOID Em10_mv06(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    // motion numbers by [phase: fall, lie, stand up][pose variant]
    UCHAR Em10_mv06_mot[3][2] =
    {
        { 1, 2 },     // 0 //
        { 23, 22 },   // 1 //
        { 8, 9 }      // 2 //
    };

    SVECTOR Sv;                  // Esp_call spawn offset
    register PARTS_W* pP_ptr;    // part anchoring the effect

    // frames lying down, random in case 2
    USHORT Em10_mv06_timer[16] =
    {
        90,     // 0 //
        30,     // 1 //
        170,    // 2 //
        160,    // 3 //
        10,     // 4 //
        40,     // 5 //
        100,    // 6 //
        50,     // 7 //
        110,    // 8 //
        20,     // 9 //
        35,     // 10 //
        70,     // 11 //
        30,     // 12 //
        180,    // 13 //
        30,     // 14 //
        60      // 15 //
    };

    switch (pEm->Routine_2)
    {
    case 0:
        *(SCHAR*)&pEm->Timer2 = Rnd() & 1;

        EF(pEm)->Etc_flg &= ~EM10_EF_POSE_B;
        if (*(SCHAR*)&pEm->Timer2)
        {
            EF(pEm)->Etc_flg |= EM10_EF_POSE_B;
        }

        SetMove(pEm, Em10_mv06_mot[0][(SCHAR)pEm->Timer2], (SCHAR)pEm->Timer2 * 5 + 10, 15);
        pEm->Routine_2 = 1;

        EF(pEm)->Etc_flg |= EM10_EF_NECK_LOCK;

        EF(pEm)->Etc_flg |= EM10_EF_DOWN;

        pEm->Be_flg &= ~(EM_BE_HIT_PART0 | EM_BE_HIT_PART1);
        pEm->Be_flg |= EM_BE_HIT_PART0;

        pEm->Damage_cnt |= DAMAGE_CNT_HOLD;
        EF(pEm)->Dm_r0 = 0;

        pEm->Timer3 = 0;

        pEm->Type |= 0x2000;

        if (!EF(pEm)->Dam_s)
        {
            if (Rnd() & 1)
            {
                Snd_se_enem(12, pEm);
            }
            else
            {
                Snd_se_enem(13, pEm);
            }
            EF(pEm)->Dam_s = 150;
        }
        pEm->Timer0 = 0;

        pEm->Spd_x = 11;

    case 1:
        pEm->Routine_2 += JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);

        if (pEm->Atd[0].At_w > 20)
        {
            pEm->Atd[0].At_w -= 10;
            pEm->Atd[0].At_d -= 10;
            if (pEm->Atd[0].W > 200)
            {
                pEm->Atd[0].W -= 10;
                pEm->Atd[0].D -= 10;
            }
        }

        if (!pEm->Hokan_flg || pEm->Timer0)
        {
            Foot_set_pl(pEm, 0, 1);
        }

        break;

    case 2:
        pEm->Routine_2 = 3;
        SetMove(pEm, Em10_mv06_mot[1][(SCHAR)pEm->Timer2], 0, 15);

        pEm->Timer1 = Em10_mv06_timer[(Rnd() >> (Rnd() & 3)) & 0xF] + (Rnd() & 0xF);

        pEm->Damage_cnt &= ~DAMAGE_CNT_HOLD;

        pEm->Atd[0].At_w = 0;
        pEm->Atd[0].At_d = 0;
        pEm->Atd[0].W = 200;
        pEm->Atd[0].D = 200;

        pEm->Atd[0].Ofs_y = -350;
        pEm->Atd[0].At_h = 350;

        pEm->Spd_x = Rnd() & 3;

        if (pEm->Type & TYPE_ZON_FIRE_FLG)
        {
            pEm->Spd_x = 0;
            pEm->Timer1 = Em10_mv06_timer[(Rnd() >> (Rnd() & 3)) & 0xF] >> 1;
        }

    case 3:
        if (!pEm->Spd_x)
        {
            pEm->Routine_2 += JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
        }

        goto wait_countdown;    // cases 4 and 5 are entered only by the switch
        {
    case 4:
        pEm->Timer0 = (Rnd() & 0xF) + 3;
        pEm->Routine_2 = 5;

    case 5:
        if ((USHORT)pEm->Timer0-- == 0)
        {
            pEm->Routine_2 = 3;
        }
        }
        wait_countdown: switch (0) default: ;    // countdown of cases 3 to 5; the empty switch is needed for matching
        if ((USHORT)pEm->Timer1-- == 0)
        {
            pEm->Routine_2 = 6;

            break;
        }
        break;
    case 6:
        SetMove(pEm, Em10_mv06_mot[2][(SCHAR)pEm->Timer2], 0, 15);
        pEm->Routine_2 = 7;

        EF(pEm)->Etc_flg |= EM10_EF_GETUP;

        EF(pEm)->Mot_dm = 1;
        if (EF(pEm)->Etc_flg & EM10_EF_POSE_B)
        {
            EF(pEm)->Mot_dm = 0;
        }

        if (pEm->Timer3 == 1)
        {
            pP_ptr = pEm->pSin_parts_ptr;
            Sv.vx = 0;
            Sv.vy = 0;
            Sv.vz = 0;
            EspCall(0x00, 0, 0, 0x1F40, pEm->Cdir_y, &pP_ptr->Workm, &Sv);
        }

        if (!EF(pEm)->Dam_s && !(Rnd() & 3))
        {
            Snd_se_enem(11, pEm);
            EF(pEm)->Dam_s = 150;
        }

        EF(pEm)->Etc_flg &= ~EM10_EF_NECK_LOCK;

        pEm->Spd_x = 11;

    case 7:
        if (pEm->Atd[0].At_w < 500)
        {
            pEm->Atd[0].At_w += 10;
            pEm->Atd[0].At_d += 10;
            if (pEm->Atd[0].W < 500)
            {
                pEm->Atd[0].W += 10;
                pEm->Atd[0].D += 10;
            }
        }
        if (pEm->Atd[0].Ofs_y > -1500)
        {
            pEm->Atd[0].Ofs_y -= 10;
            pEm->Atd[0].At_h += 10;
        }

        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100))
        {
            EF(pEm)->Etc_flg &= ~EM10_EF_GETUP;
            pEm->Routine_2 = 8;
            EF(pEm)->Etc_flg &= ~EM10_EF_DOWN;
        }

        if (pEm->Move_cnt == 0x37)
        {
            pEm->Be_flg |= (EM_BE_HIT_PART0 | EM_BE_HIT_PART1);
        }

        break;

    case 8:
        pEm->Damage_cnt &= ~DAMAGE_CNT_HOLD;
        *(LONG*)&pEm->Routine_0 = 0x101;

        pEm->Be_flg |= (EM_BE_HIT_PART0 | EM_BE_HIT_PART1);

        pEm->Type &= 0xDFFF;

        EF(pEm)->Etc_flg &= ~EM10_EF_GETUP;
        EF(pEm)->Etc_flg &= ~EM10_EF_DOWN;

        pEm->Atd[0].At_w = 500;
        pEm->Atd[0].At_d = 500;
        pEm->Atd[0].W = 500;
        pEm->Atd[0].D = 500;

        pEm->Atd[0].Ofs_y = -1500;
        pEm->Atd[0].At_h = 1500;
    }
}

static VOID Em10_mv07_br(ENEMY_WORK* pEm)
{
}

static VOID Em10_mv07(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case 0:
        SetMove(pEm, 23, 0, 0);
        if (EF(pEm)->Etc_flg & EM10_EF_POSE_B)
        {
            SetMove(pEm, 22, 0, 0);
        }

        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);

        pEm->Routine_2 = 1;

        pEm->Damage_cnt |= DAMAGE_CNT_HOLD;

        pEm->Neck_flg |= NECK_FLG_DISABLE;

    case 1:
        if (!(pEm->Type & EM_TYPE_SCE_FLG))
        {
            pEm->Routine_2 = 2;
        }

        break;

    case 2:
        SetMove(pEm, 8, Rnd() & 0xF, 15);
        if (EF(pEm)->Etc_flg & EM10_EF_POSE_B)
        {
            SetMove(pEm, 9, Rnd() & 0xF, 15);
        }

        pEm->Routine_2 = 3;

        if (!EF(pEm)->Dam_s)
        {
            if (Rnd() & 1)
            {
                Snd_se_enem(12, pEm);
            }
            else if (Rnd() & 1)
            {
                Snd_se_enem(11, pEm);
            }
            else
            {
                Snd_se_enem(10, pEm);
            }
            EF(pEm)->Dam_s = 150;
        }

    case 3:
        pEm->Routine_2 += JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
        break;

    case 4:
        pEm->Damage_cnt &= ~DAMAGE_CNT_HOLD;
        *(LONG*)&pEm->Routine_0 = 0x101;

        pEm->Be_flg |= (EM_BE_HIT_PART0 | EM_BE_HIT_PART1);

        pEm->Neck_flg &= ~NECK_FLG_DISABLE;
    }
}

static VOID Em10_mv08_br(ENEMY_WORK* pEm)
{
}

static VOID Em10_mv08(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case 0:
        SetMove(pEm, 24, 0, 15);
        pEm->Routine_2 = 1;

        Set_base_pos((ENEMY_WORK*)&G.Player, Kan, Seq, JOINT_FWD);

        if (Rnd() & 1)
        {
            Snd_se_enem(10, pEm);
        }
        else
        {
            Snd_se_enem(11, pEm);
        }

        pEm->Damage_cnt |= DAMAGE_CNT_HOLD;

    case 1:
        Null_pos_set(pEm, Kan, Seq, JOINT_FWD);

        pEm->Routine_2 += JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
        break;

    case 2:
        *(LONG*)&pEm->Routine_0 = 0x801;
        pEm->Type |= EM_TYPE_SCE_FLG;
    }
}

static VOID Em10_mv09_br(ENEMY_WORK* pEm)
{
    register SHORT Dir0;         // unused
    register SHORT Dir1;         // 0 when the player is within 0x200 of the facing
    register ULONG LL;           // distance to the player
    register ENEMY_WORK* pPl;    // the player
    LL = pEm->L_pl;
    pPl = (ENEMY_WORK*)&G.Player;
    Dir0 = Goto00_ck(pEm, pPl->Pos_x, pPl->Pos_z, 0x400);
    Dir1 = Goto00_ck(pEm, pPl->Pos_x, pPl->Pos_z, 0x200);
    if (!Dir1 && LL < 1300 && !(pPl->Damage_cnt & DAMAGE_CNT_HOLD) && (pEm->Status_flg & STATUS_FLG_ROOT_CK) && pEm->nFloor == pPl->nFloor)
    {
        *(LONG*)&pEm->Routine_0 = 0x101;
        pPl->Damage_cnt |= DAMAGE_CNT_HOLD;
    }
}

static VOID Em10_mv09(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;    // unused

    switch (pEm->Routine_2)
    {
    case 0:
        pEm->Routine_2 = 1;
        SetMove(pEm, 23, 0, 0);
    }
}

static VOID Em10_mv0a_br(ENEMY_WORK* pEm)
{
}

static VOID Em10_mv0a(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    UCHAR Em10_mv0a_mot[8] =
    {
        18,    // 0 //
        19,    // 1 //
        20,    // 2 //
        18,    // 3 //
        19,    // 4 //
        20,    // 5 //
        18,    // 6 //
        19     // 7 //
    };

    SVECTOR Sv;                  // Esp_call spawn offset
    register PARTS_W* pP_ptr;    // part anchoring the effect

    switch (pEm->Routine_2)
    {
    case 0:
        pEm->Routine_2 = 1;
        SetMove(pEm, Em10_mv0a_mot[Rnd() & 7], 0, 7);

        pEm->Damage_cnt |= DAMAGE_CNT_HOLD;

    case 1:
        pEm->Routine_2 += JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);

        if (!pEm->Hokan_flg)
        {
            Foot_set_pl(pEm, 0, 1);
        }

        if (*pEm->pNow_seq & 0x10000)
        {
            pP_ptr = &pEm->pSin_parts_ptr[8];
            Sv.vx = 200;
            Sv.vy = 0;
            Sv.vz = 0;
            EspCall(0x00, 0, 0, 0x13D0, Rnd() << 4, &pP_ptr->Workm, &Sv);
        }

        if (!(pEm->Type & EM_TYPE_SCE_FLG))
        {
            pEm->Routine_2 = 3;
        }

        break;

    case 2:
        SetMove(pEm, Em10_mv0a_mot[Rnd() & 7], 3, 0);
        pEm->Routine_2 = 1;
        break;

    case 3:
        pEm->Routine_2 = 4;
        SetMove(pEm, 21, 0, 15);
        pEm->Damage_cnt &= ~DAMAGE_CNT_HOLD;

        EF(pEm)->Etc_flg |= EM10_EF_GETUP;
        EF(pEm)->Mot_dm = 2;

        if (!EF(pEm)->Dam_s)
        {
            if (!(Rnd() & 1))
            {
                if (Rnd() & 1)
                {
                    Snd_se_enem(11, pEm);
                }
                else if (Rnd() & 1)
                {
                    Snd_se_enem(10, pEm);
                }
            }
            EF(pEm)->Dam_s = 150;
        }

    case 4:
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100))
        {
            EF(pEm)->Etc_flg &= ~EM10_EF_GETUP;
            pEm->Routine_2 = 5;
        }

        break;

    case 5:
        pEm->Damage_cnt &= ~DAMAGE_CNT_HOLD;
        *(LONG*)&pEm->Routine_0 = 0x101;
        EF(pEm)->Etc_flg &= ~EM10_EF_GETUP;

        break;

    case 6:
        pEm->Routine_2 = 7;
        SetMove(pEm, 21, Rnd() & 7, 15);

    case 7:
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x10);
        pEm->Routine_2 += JointMove(pEm, Kan, Seq, JOINT_REV, 0x100);
        break;

    case 8:
        pEm->Routine_2 = 0;
    }
}

static VOID Em10_mv0b_br(ENEMY_WORK* pEm)
{
}

static VOID Em10_mv0b(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    UCHAR Em10_mv0b_mot[2][2] =
    {
        { 3, 3 },    // 0 //
        { 4, 13 }    // 1 //
    };

    UCHAR Em10_mv06_mot[3][2] =
    {
        { 1, 2 },     // 0 //
        { 23, 22 },   // 1 //
        { 8, 9 }      // 2 //
    };

    switch (pEm->Routine_2)
    {
    case 0:
        *(SCHAR*)&pEm->Timer2 = Rnd() & 1;
        SetMove(pEm, Em10_mv0b_mot[pEm->Timer3][(SCHAR)pEm->Timer2], Rnd() & 3, 0);
        if (pEm->Timer3 && *(SCHAR*)&pEm->Timer2)
        {
            pEm->Move_cnt = (Rnd() & 3) + 0x14;
        }

        pEm->Routine_2 = 1;

        pEm->Spd_x = 400;
        pEm->Spd_z = 0;

        pEm->Timer0 = pEm->Timer3 * 0x800;

        EF(pEm)->Etc_flg &= ~EM10_EF_GETUP;
        EF(pEm)->Etc_flg |= EM10_EF_SHOVE;

        pEm->Timer1 = 0;

        if (!EF(pEm)->Dam_s && (Rnd() & 1))
        {
            Snd_se_enem(12, pEm);
            EF(pEm)->Dam_s = 150;
        }

    case 1:
        Add_speedXZ(pEm, pEm->Timer0);

        pEm->Spd_x -= 30;
        if (pEm->Spd_x < 0)
        {
            pEm->Spd_x = 0;
            pEm->Timer1++;
        }

        if (pEm->Timer1 == 1 && ((Rnd() >> (Rnd() & 3)) & 7))
        {
            *(LONG*)&pEm->Routine_0 = 0x501;
            EF(pEm)->Dm_cnt = (Rnd() & 0xF) + 0x10;

            EF(pEm)->Etc_flg &= ~EM10_EF_SHOVE;

            *(SCHAR*)&pEm->Timer2 = pEm->Timer3;

            EF(pEm)->Etc_flg &= ~EM10_EF_POSE_B;
            if (*(SCHAR*)&pEm->Timer2)
            {
                EF(pEm)->Etc_flg |= EM10_EF_POSE_B;
            }
            SetMove(pEm, Em10_mv06_mot[0][(SCHAR)pEm->Timer2], (SCHAR)pEm->Timer2 * 5 + 10, 15);
            pEm->Routine_2 = 1;

            EF(pEm)->Etc_flg |= EM10_EF_NECK_LOCK;

            EF(pEm)->Etc_flg |= EM10_EF_DOWN;

            pEm->Be_flg &= ~(EM_BE_HIT_PART0 | EM_BE_HIT_PART1);
            pEm->Be_flg |= EM_BE_HIT_PART0;

            pEm->Damage_cnt |= DAMAGE_CNT_HOLD;
            EF(pEm)->Dm_r0 = 0;

            pEm->Timer3 = 0;

            pEm->Type |= 0x2000;

            if (!EF(pEm)->Dam_s)
            {
                if (Rnd() & 1)
                {
                    Snd_se_enem(12, pEm);
                }
                else
                {
                    Snd_se_enem(13, pEm);
                }
                EF(pEm)->Dam_s = 150;
            }
            pEm->Timer0 = 0;
            break;
        }

        pEm->Routine_2 += JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
        break;

    case 2:
        *(LONG*)&pEm->Routine_0 = 0x101;

        EF(pEm)->Etc_flg &= ~EM10_EF_SHOVE;
    }
}

static VOID Em10_mv0c_br(ENEMY_WORK* pEm)
{
}

static VOID Em10_mv0c(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    UCHAR Em10_mv0c_mot[3] = { 0, 2, 4 };    // motion base by Timer2
    register SHORT Dir;                      // turn step toward the heading in Sce_free0; 0 once facing it

    pEm->Sce_free1 |= 0x4000;

    switch (pEm->Routine_2)
    {
    case 0:
        SetMove(pEm, EF(pEm)->Walk_no, Rnd() & 3, 15);
        pEm->Routine_2 = 1;

        pEm->Timer2 = 0;
        if (pEm->Sce_free0 & 0x4000)
        {
            pEm->Timer2 = (Rnd() & 1) + 1;
        }

    case 1:
        JointMove(pEm, (ULONG)pEm->pKan_t_ptr, (ULONG)pEm->pSeq_t_ptr, JOINT_FWD, 0x100);

        Dir = Goto01_ck(pEm, pEm->Sce_free0 & 0xFFF, 0x20);
        pEm->Cdir_y += Dir;
        if (!Dir)
        {
            pEm->Routine_2 = 2;
        }

        break;

    case 2:
        SetMove(pEm, Em10_mv0c_mot[(SCHAR)pEm->Timer2] + (Rnd() & 1), Rnd() & 7, 15);
        pEm->Routine_2 = 3;
        pEm->Timer0 = (Rnd() & 0x7F) + 60;

    case 3:
        if (JointMove(pEm, (ULONG)pEm->pRoom_kan_t_ptr, (ULONG)pEm->pRoom_seq_t_ptr, JOINT_FWD, 0x100))
        {
            SetMove(pEm, Em10_mv0c_mot[(SCHAR)pEm->Timer2] + (Rnd() & 1), Rnd() & 7, 15);
        }

        pEm->Sce_free1 &= 0x7FFF;
        if (*pEm->pNow_seq & 0x10000)
        {
            pEm->Sce_free1 |= 0x8000;
        }

        if ((USHORT)pEm->Timer0-- == 0)
        {
            pEm->Routine_2 = 4;
        }

        break;

    case 4:
        *(LONG*)&pEm->Routine_0 = 0x101;
    }
}

static VOID Em10_mv0d_br(ENEMY_WORK* pEm)
{
}

static VOID Em10_mv0d(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register SHORT Dir;    // nonzero when the player is not within 0x100 of pEm's facing

    switch (pEm->Routine_2)
    {
    case 0:
        SetMove(pEm, 10, 0, 15);
        pEm->Routine_2 = 1;
        Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x80);

        pEm->Timer0 = 0;

        EF(pEm)->Etc_flg &= ~EM10_EF_POSE_B;

        EF(pEm)->Etc_flg |= EM10_EF_DOWN;

        pEm->Be_flg &= ~(EM_BE_HIT_PART0 | EM_BE_HIT_PART1);
        pEm->Be_flg |= EM_BE_HIT_PART0;

        pEm->Damage_cnt |= DAMAGE_CNT_HOLD;
        EF(pEm)->Dm_r0 = 0;

        pEm->Timer3 = 0;

        pEm->Type |= 0x2000;

        if (!EF(pEm)->Dam_s)
        {
            if (Rnd() & 1)
            {
                Snd_se_enem(10, pEm);
            }
            else
            {
                Snd_se_enem(11, pEm);
            }
            EF(pEm)->Dam_s = 150;
        }

    case 1:
        if (++pEm->Timer0 & 1)
        {
            Spd_get(pEm, Kan, Seq, JOINT_FWD);
        }
        else
        {
            pEm->Spd_x >>= 2;
        }

        pEm->Routine_2 += JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
        Add_speedXZ(pEm, 0);

        if (pEm->Move_cnt >= 18)
        {
            Dir = Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x100);

            if (!Dir && pEm->L_pl < 1800 && !(G.Player.Damage_cnt & DAMAGE_CNT_HOLD) && pEm->nFloor == G.Player.nFloor)
            {
                pEm->Type &= 0xFFC0;
                pEm->Type |= 1;
                *(LONG*)&pEm->Routine_0 = 0x101;
                G.Player.Damage_cnt |= DAMAGE_CNT_HOLD;
            }
            break;
        }
        Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x10);

        break;

    case 2:
        *(LONG*)&pEm->Routine_0 = 0x20501;
        EF(pEm)->Dm_cnt = (Rnd() & 0xF) + 0x10;
        pEm->Timer2 = 0;
    }
}

static VOID Em10_mv0e_br(ENEMY_WORK* pEm)
{
    register ENEMY_WORK* pPl;    // the player
    register LONG Flg;           // grab conditions met
    register ULONG LL;           // distance to the player

    pPl = (ENEMY_WORK*)&G.Player;
    LL = pEm->L_pl;

    Flg = pEm->Routine_2 == 3 && LL < 1300 && !(G.Player.Damage_cnt & DAMAGE_CNT_HOLD) && pEm->Move_cnt < 11 && pEm->nFloor == G.Player.nFloor && G.Player.Id != PLD_0F;
    if (Flg)
    {
        if (!(EF(pEm)->Etc_flg & EM10_EF_ARM_L))
        {
            if (!Dir_pos_ck((VECTOR*)&pEm->Pos_x, (VECTOR*)&pPl->Pos_x, pEm->Cdir_y + 0x100, 0x100))
            {
                *(LONG*)&pEm->Routine_0 = 0x301;
                pPl->Damage_cnt |= DAMAGE_CNT_HOLD;
            }
        }

        if (!(EF(pEm)->Etc_flg & EM10_EF_ARM_R))
        {
            if (!Dir_pos_ck((VECTOR*)&pEm->Pos_x, (VECTOR*)&pPl->Pos_x, pEm->Cdir_y - 0x100, 0x100))
            {
                *(LONG*)&pEm->Routine_0 = 0x301;
                pPl->Damage_cnt |= DAMAGE_CNT_HOLD;
            }
        }
    }
}

static VOID Em10_mv0e(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register ENEMY_WORK* pPl;    // the player; cases 1 and 3 read it through this pointer

    pPl = (ENEMY_WORK*)&G.Player;

    switch (pEm->Routine_2)
    {
    case 0:
        SetMove(pEm, 25, 0, 7);
        pEm->Routine_2 = 1;
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x20);

        pEm->Timer0 = Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0xBE);

        if (!EF(pEm)->Dam_s)
        {
            Snd_se_enem(10, pEm);
            EF(pEm)->Dam_s = 150;
        }

        pEm->Spd_x = 11;

    case 1:
        if (!Goto00_ck(pEm, pPl->Pos_x, pPl->Pos_z, 0x140))
        {
            pEm->Timer0 = 0;
            pEm->Routine_2 = 2;
        }

        pEm->Cdir_y += pEm->Timer0;

        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200))
        {
            pEm->Routine_2 = 2;
        }

        break;

    case 2:
        SetMove(pEm, 27, 0, 7);
        pEm->Routine_2 = 3;

    case 3:
        Goto00(pEm, pPl->Pos_x, pPl->Pos_z, 0x20);
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200))
        {
            *(LONG*)&pEm->Routine_0 = 0x101;
        }

        Add_speedXZ(pEm, 0);
        if (pEm->Move_cnt == 0x19)
        {
            *(LONG*)&pEm->Routine_0 = 0x101;
        }
    }
}

static VOID Em10_mv0f_br(ENEMY_WORK* pEm)
{
}

static VOID Em10_mv0f(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;    // part pointer
    SVECTOR Sv;                  // unused; reserves a stack slot
    register ULONG Tex;          // Id 0x1F texture variant; unset when Model_type has SHARE bits and no TEX bits
    register ULONG i;            // part loop counter
    UCHAR Em10_walk_no[8] =
    {
        0,    // 0 //
        2,    // 1 //
        0,    // 2 //
        2,    // 3 //
        0,    // 4 //
        2,    // 5 //
        0,    // 6 //
        2     // 7 //
    };

    *(LONG*)&pEm->Routine_0 = 1;
    Parts_work_kan_init(pEm, pEm->pKan_t_ptr);

    pEm->Damage_flg = 0;
    pEm->Sce_flg = SCE_FLG_CLEAR;
    pEm->Down_cnt = 0;
    pEm->Damage_cnt = DAMAGE_CNT_NONE;

    pEm->Life = Em10_life[Rnd() & 0xF];
    pEm->D_life_u = 13;
    pEm->D_life_c = 13;
    pEm->D_life_d = 13;

    EF(pEm)->Walk_no = Em10_walk_no[Rnd() & 7];
    EF(pEm)->Etc_flg = 0;
    EF(pEm)->Kahan_r0 = 0;
    EF(pEm)->Dm_r0 = 0;
    EF(pEm)->Dm_cnt = (Rnd() & 0xF) + 0x10;
    EF(pEm)->Hanare_cnt = 0;
    EF(pEm)->Die_r0 = 0;

    pEm->nOba = 1;
    pEm->Atd[0].Ofs_x = 0;
    pEm->Atd[0].Ofs_y = -1500;
    pEm->Atd[0].Ofs_z = 0;
    pEm->Atd[0].At_w = 500;
    pEm->Atd[0].At_h = 1500;
    pEm->Atd[0].At_d = 500;
    pEm->Atd[0].W = 500;
    pEm->Atd[0].D = 500;

    pEm->Be_flg = (EM_BE_ENABLED | EM_BE_HIT_PART0 | EM_BE_HIT_PART1);

    if (pEm->Id == EMD_13)
    {
        pEm->Parts0_pos_y = 0xE66;
    }
    if (pEm->Id == EMD_1E)
    {
        pEm->Parts0_pos_y = 0xE66;
    }

    SetMove(pEm, 1, 0, 0);
    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);

    if ((pEm->Type & 0x3F) == 6)
    {
        *(LONG*)&pEm->Routine_0 = 0x101;
    }

    if (pEm->Id == EMD_1F)
    {
        if (!(pEm->Model_type & MODEL_TYPE_SHARE_MASK))
        {
            Tex = Rnd() % 3 + 1;
        }

        if (pEm->Model_type & MODEL_TYPE_TEX_MASK)
        {
            Tex = pEm->Model_type & MODEL_TYPE_TEX_MASK;
        }

        pP_ptr = &pEm->pSin_parts_ptr[0];
        Texture_Move((MODEL_WORK*)&pP_ptr->Attribute, pEm->Tpage + Tex, 0, pEm->Clut + 0x1E0 + Tex);

        pP_ptr = &pEm->pSin_parts_ptr[1];
        Texture_Move((MODEL_WORK*)&pP_ptr->Attribute, pEm->Tpage + Tex, 0, pEm->Clut + 0x1E0 + Tex);

        pP_ptr = &pEm->pSin_parts_ptr[2];
        Texture_Move((MODEL_WORK*)&pP_ptr->Attribute, pEm->Tpage + Tex, 0, pEm->Clut + 0x1E0 + Tex);

        pP_ptr = &pEm->pSin_parts_ptr[3];
        Texture_Move((MODEL_WORK*)&pP_ptr->Attribute, pEm->Tpage + Tex, 0, pEm->Clut + 0x1E0 + Tex);

        pP_ptr = &pEm->pSin_parts_ptr[4];
        Texture_Move((MODEL_WORK*)&pP_ptr->Attribute, pEm->Tpage + Tex, 0, pEm->Clut + 0x1E0 + Tex);

        pP_ptr = &pEm->pSin_parts_ptr[5];
        Texture_Move((MODEL_WORK*)&pP_ptr->Attribute, pEm->Tpage + Tex, 0, pEm->Clut + 0x1E0 + Tex);

        pP_ptr = &pEm->pSin_parts_ptr[6];
        Texture_Move((MODEL_WORK*)&pP_ptr->Attribute, pEm->Tpage + Tex, 0, pEm->Clut + 0x1E0 + Tex);

        pP_ptr = &pEm->pSin_parts_ptr[7];
        Texture_Move((MODEL_WORK*)&pP_ptr->Attribute, pEm->Tpage + Tex, 0, pEm->Clut + 0x1E0 + Tex);

        pP_ptr = &pEm->pSin_parts_ptr[9];
        Texture_Move((MODEL_WORK*)&pP_ptr->Attribute, pEm->Tpage + Tex, 0, pEm->Clut + 0x1E0 + Tex);

        pP_ptr = &pEm->pSin_parts_ptr[10];
        Texture_Move((MODEL_WORK*)&pP_ptr->Attribute, pEm->Tpage + Tex, 0, pEm->Clut + 0x1E0 + Tex);

        pP_ptr = &pEm->pSin_parts_ptr[12];
        Texture_Move((MODEL_WORK*)&pP_ptr->Attribute, pEm->Tpage + Tex, 0, pEm->Clut + 0x1E0 + Tex);

        pP_ptr = &pEm->pSin_parts_ptr[13];
        Texture_Move((MODEL_WORK*)&pP_ptr->Attribute, pEm->Tpage + Tex, 0, pEm->Clut + 0x1E0 + Tex);

        pP_ptr = &pEm->pSin_parts_ptr[16];
        Texture_Move((MODEL_WORK*)&pP_ptr->Attribute, pEm->Tpage + Tex, 0, pEm->Clut + 0x1E0 + Tex);
    }

    i = pEm->Parts_num;
    pP_ptr = pEm->pSin_parts_ptr;
    do
    {
        *(LONG*)&pP_ptr->Workm.m[0][0] = ONE;
        *(LONG*)&pP_ptr->Workm.m[0][2] = 0;
        *(LONG*)&pP_ptr->Workm.m[1][1] = ONE;
        *(LONG*)&pP_ptr->Workm.m[2][0] = 0;
        *(LONG*)&pP_ptr->Workm.m[2][2] = ONE;
        pP_ptr->Workm.t[0] = 0;
        pP_ptr->Workm.t[1] = 0;
        pP_ptr->Workm.t[2] = 0;
        *(LONG*)&pP_ptr->M[0][0] = ONE;
        *(LONG*)&pP_ptr->M[0][2] = 0;
        *(LONG*)&pP_ptr->M[1][1] = ONE;
        *(LONG*)&pP_ptr->M[2][0] = 0;
        *(LONG*)&pP_ptr->M[2][2] = ONE;
        pP_ptr->Attribute = 0;
        *(LONG*)&pP_ptr->Cdir_x = 0;
        pP_ptr->Cdir_z = 0;
        pP_ptr->Be_flg = 1;
        pP_ptr->Poly_rgb = 0x808080;

        pP_ptr->Free[0] = 0;
        pP_ptr->Free[1] = 0;
        pP_ptr->Free[2] = 0;
        pP_ptr->Free[3] = 0;
        pP_ptr->Free[4] = 0;
        pP_ptr->Free[5] = 0;

        pP_ptr++;
    } while (--i);

    pP_ptr = &pEm->pSin_parts_ptr[15];
    pP_ptr->Be_flg = 0;

    pP_ptr = &pEm->pSin_parts_ptr[16];
    pP_ptr->Be_flg = 0;
}

static VOID Em10_mv10_br(ENEMY_WORK* pEm)
{
}

static VOID Em10_mv10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;    // part anchoring the effect

    switch (pEm->Routine_2)
    {
    case 0:
        SetMove(pEm, 17, 0, 15);
        pEm->Routine_2 = 1;

        pEm->Spd_x = 11;

    case 1:
        if (pEm->Move_cnt == 10)
        {
            pP_ptr = &pEm->pSin_parts_ptr[8];
            EspCall(0x0A, 0, 0, ONE, pEm->Cdir_y, &pP_ptr->Workm, 0);
            Snd_se_enem(5, pEm);
        }

        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100))
        {
            *(LONG*)&pEm->Routine_0 = 1;
            EF(pEm)->Ude_lock = 60;
        }
    }
}

static VOID Em10_mv11_br(ENEMY_WORK* pEm)
{
}

static VOID Em10_mv11(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case 0:
        SetMove(pEm, 0, 0, 0);
        JointMove(pEm, (ULONG)pEm->pRoom_kan_t_ptr, (ULONG)pEm->pRoom_seq_t_ptr, JOINT_FWD, 0x100);

        if (pEm->Sce_free0 & 1)
        {
            pEm->Routine_2 = 1;

            SetMove(pEm, 0, 0, 0);
        }
        break;

    case 1:
        Spd_get(pEm, (ULONG)pEm->pRoom_kan_t_ptr, (ULONG)pEm->pRoom_seq_t_ptr, JOINT_FWD);

        if (JointMove(pEm, (ULONG)pEm->pRoom_kan_t_ptr, (ULONG)pEm->pRoom_seq_t_ptr, JOINT_FWD, 0x100))
        {
            pEm->Damage_cnt &= ~DAMAGE_CNT_HOLD;

            pEm->Timer3 = 0;
            pEm->Timer2 = 0;
            *(LONG*)&pEm->Routine_0 = 0x60501;
            pEm->Type &= (USHORT)~EM_TYPE_SCE_FLG;
            pEm->Be_flg &= ~SC_AT;
        }

        Add_speedXZ(pEm, 0);
    }
}

static VOID Em10_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;    // effect anchor part, later the torn arm's parts
    SVECTOR Sv;                  // Esp_call spawn offset
    register PARTS_W* pS_ptr;    // pSin_parts_ptr[15], whose model can replace the torn arm's first part
    register LONG Lim;           // Dm_cnt damage threshold

    if (G.Player.Routine_0 == PL_R0_EM_DAMAGE && G.Player.pEnemy_ptr == (ULONG*)pEm)
    {
        *(LONG*)&G.Player.Routine_0 = PL_R0_MOVE;
        G.Player.Damage_cnt &= ~DAMAGE_CNT_HOLD;
        G.Player.Neck_flg &= ~(NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH);

        pEm->Be_flg &= ~(EM_BE_FALLING | EM_BE_GRAPPLE_OK);
        G.Player.Be_flg &= ~(EM_BE_FALLING | EM_BE_GRAPPLE_OK);
    }

    if (pEm->Type & 1)
    {
        Em10_haidm[pEm->Routine_1 - 1](pEm, Kan, Seq);
        return;
    }

    if (EF(pEm)->Etc_flg & EM10_EF_GETUP)
    {
        Em10_dm07(pEm, Kan, Seq);
        return;
    }

    Lim = 0;
    if (pEm->Type & 0x40)
    {
        Lim = (pEm->Routine_1 != ITEM_01) ? 0x17 : 0;
    }
    if (!pEm->Routine_2 && (SCHAR)EF(pEm)->Dm_cnt <= Lim)
    {
        if (EF(pEm)->Dm_r0 == 1 || pEm->Routine_1 == ITEM_01)
        {
            EF(pEm)->Dm_r0 = 1;
            *(LONG*)&pEm->Routine_0 = 0x501;
            EF(pEm)->Dm_cnt = (Rnd() & 0xF) + 0x10;
            if (!(pEm->Damage_no % 3))
            {
                pP_ptr = &pEm->pSin_parts_ptr[1];
                Sv.vx = 0;
                Sv.vy = 800;
                Sv.vz = 0;
                EspCall(0x00, 0, 0, 0x17D0, pEm->Cdir_y, &pP_ptr->Workm, &Sv);
            }
            else
            {
                pP_ptr = &pEm->pSin_parts_ptr[8];
                Sv.vx = pP_ptr->Pos_x;
                Sv.vy = pP_ptr->Pos_y + 500;
                Sv.vz = pP_ptr->Pos_z;
                pP_ptr = pEm->pSin_parts_ptr;
                EspCall(0x00, 0, 0, ONE, pEm->Cdir_y, &pP_ptr->Workm, &Sv);
            }
            return;
        }

        EF(pEm)->Dm_r0 = 1;
    }

    if (EF(pEm)->Etc_flg & EM10_EF_DOWN)
    {
        pEm->Timer3 = 1;
        *(LONG*)&pEm->Routine_0 = 0x60501;

        if (pEm->Routine_1 == ITEM_10 && !(pEm->Type & TYPE_ZON_FIRE_FLG))
        {
            Em10_Firedm(pEm);
            EF(pEm)->Etc_flg |= EM10_EF_BURN;
        }

        if (pEm->Routine_1 == ITEM_11)
        {
            Em10_Ryudm(pEm);
        }

        if (pEm->Routine_1 == ITEM_09 && !(pEm->Type & TYPE_ZON_FIRE_FLG))
        {
            Em10_Tudm(pEm);
        }

        if (pEm->Routine_1 == ITEM_14)
        {
            Em10_Spdm(pEm);
        }

        if (pEm->Routine_1 == ITEM_16)
        {
            if (!(pEm->Type & TYPE_ZON_FIRE_FLG) && EF(pEm)->Fire_c >= 9)
            {
                Em10_Firedm(pEm);
                EF(pEm)->Etc_flg |= EM10_EF_BURN;
            }

            EF(pEm)->Fire_c++;
        }

        return;
    }

    if (!(EF(pEm)->Etc_flg & (EM10_EF_ARM_L | EM10_EF_ARM_R)) && pEm->D_life_c < 0 && (pEm->Damage_flg & (DAMAGE_FLG_HIT_LEFT | DAMAGE_FLG_HIT_RIGHT)))
    {
        Snd_se_enem(9, pEm);

        if (pEm->Damage_flg & DAMAGE_FLG_HIT_RIGHT)
        {
            pP_ptr = &pEm->pSin_parts_ptr[12];
            EF(pEm)->Etc_flg |= EM10_EF_ARM_R;
        }
        else
        {
            pP_ptr = &pEm->pSin_parts_ptr[9];
            EF(pEm)->Etc_flg |= EM10_EF_ARM_L;
        }

        if ((Rnd() & 1) && pEm->Id != EMD_1E)
        {
            pS_ptr = &pEm->pSin_parts_ptr[15];
            pP_ptr->pTmd = pS_ptr->pTmd;
            pP_ptr->pTmd2 = pS_ptr->pTmd2;
            pP_ptr->pPacket = pS_ptr->pPacket;
            pP_ptr->pPacket2 = pS_ptr->pPacket2;
        }

        EspCall(0x00, 0, 0, 0x1F40, Rnd() << 4, &pP_ptr->Workm, 0);

        pP_ptr++;
        pP_ptr->Be_flg |= 0x1062;
        pP_ptr->Old_x = pEm->Cdir_y + 0x800;
        pP_ptr->Timer3 = 0;
        pP_ptr->Old_z = 10;
        pP_ptr->Old_y = -200;
        pP_ptr->Timer1 = 50;
        pP_ptr->Old_x2 = 0;
        pP_ptr->Old_y2 = pEm->Cdir_y;
        pP_ptr->Old_z2 = 0x400;
        EspCall(0x00, 0, 0, 0x1B58, Rnd() << 4, &pP_ptr->Workm, 0);
    }

    Em10_dm[pEm->Routine_1 - 1][pEm->Damage_no](pEm, Kan, Seq);
}

static VOID Em10_dm00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;    // part pointer
    SVECTOR Sv;                  // Esp_call spawn offset, tilt angles
    MATRIX M;                    // tilt rotation of the two parts
    VECTOR V;                    // unused; reserves a stack slot
    register SHORT Dir;          // 0, or 0x800 for a front hit: subtracted from the Esp_call direction
    register UCHAR Cnt;          // Move_cnt, saved around a Spd_get at frame 0 and restored
    register ULONG LL;           // distance to the player

    LL = pEm->L_pl;

    if (EF(pEm)->Dm_r0 == 1)
    {
        Em10_dm01(pEm, Kan, Seq);
        return;
    }

    switch (pEm->Routine_2)
    {
    case 0:
        if (EF(pEm)->Walk_no != pEm->Move_no)
        {
            SetMove(pEm, EF(pEm)->Walk_no, 0, 15);
        }

        if (!EF(pEm)->Dam_s)
        {
            if (!(Rnd() & 1))
            {
                Snd_se_enem(12, pEm);
            }
            else
            {
                Snd_se_enem(11, pEm);
            }
            EF(pEm)->Dam_s = 150;
        }

        pEm->Timer3 = 24;

        if (pEm->Routine_1 == ITEM_16)
        {
            if (!(pEm->Type & TYPE_ZON_FIRE_FLG) && EF(pEm)->Fire_c >= 9)
            {
                Em10_Firedm(pEm);
                EF(pEm)->Etc_flg |= EM10_EF_BURN;
            }

            EF(pEm)->Fire_c++;
            pEm->Timer3 = 2;
        }

        Cnt = pEm->Move_cnt;
        pEm->Move_cnt = 0;
        Spd_get(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, JOINT_FWD);
        pEm->Move_cnt = Cnt;
        Spd_get(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, JOINT_FWD);

        pEm->Routine_2 = 1;
        pEm->Timer0 = 0;
        pEm->Timer1 = 1;
        Dir = 0;

        EF(pEm)->Dm_cnt -= Em10_dm00_usonum[pEm->Routine_1 - 1];
        if (!(pEm->Type & 0x40) && (SCHAR)EF(pEm)->Dm_cnt <= 0 && pEm->Life > 80)
        {
            EF(pEm)->Dm_cnt = (Rnd() & 0xF) + 16;
        }

        if (pEm->Damage_flg & DAMAGE_FLG_HIT_FRONT)
        {
            pEm->Timer1 = -1;
            Dir = 0x800;
        }

        if (pEm->Routine_1 != ITEM_16)
        {
            if (pEm->Damage_no % 3)
            {
                pP_ptr = &pEm->pSin_parts_ptr[8];
                Sv.vx = pP_ptr->Pos_x - pEm->Timer1 * 100;
                Sv.vy = pP_ptr->Pos_y + 300;
                Sv.vz = pP_ptr->Pos_z;
                pP_ptr = pEm->pSin_parts_ptr;
                EspCall(0x00, 0, 0, 0x17D0, pEm->Cdir_y - Dir, &pP_ptr->Workm, &Sv);
            }
            else
            {
                pP_ptr = &pEm->pSin_parts_ptr[1];
                Sv.vx = 0;
                Sv.vy = 800;
                Sv.vz = 0;
                EspCall(0x00, 0, 0, 0x17D0, pEm->Cdir_y - Dir, &pP_ptr->Workm, &Sv);
            }
        }
        Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x10);

        if (pEm->Routine_1 == ITEM_14)
        {
            Em10_Spdm(pEm);
        }

    case 1:
        Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x10);

        Spd_get(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, JOINT_FWD);

        pEm->Spd_x >>= 1;
        pEm->Spd_z >>= 1;

        JointMove(pEm, (ULONG)pEm->pKan_t_ptr, (ULONG)pEm->pSeq_t_ptr, JOINT_FWD, 0x100);

        pP_ptr = pEm->pSin_parts_ptr;
        Sv.vx = 0;
        Sv.vy = 0;
        Sv.vz = -(pEm->Timer0 * pEm->Timer3 * 8) * pEm->Timer1;
        RotMatrix(&Sv, &M);
        MulMatrix(pP_ptr->M, &M);

        pP_ptr++;
        Sv.vx = 0;
        Sv.vy = 0;
        Sv.vz = pEm->Timer0 * pEm->Timer3 * (pEm->Timer1 << 3);
        RotMatrix(&Sv, &M);
        MulMatrix2(&M, pP_ptr->M);

        if (pEm->Timer0++ >= 3)
        {
            pEm->Routine_2 = 2;
            pEm->Timer0 = 16;

            if (pEm->Routine_1 == ITEM_14)
            {
                Em10_Spdm(pEm);
            }
        }

        break;

    case 2:
        Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x10);

        Spd_get(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, JOINT_FWD);

        JointMove(pEm, (ULONG)pEm->pKan_t_ptr, (ULONG)pEm->pSeq_t_ptr, JOINT_FWD, 0x100);

        pP_ptr = pEm->pSin_parts_ptr;
        Sv.vx = 0;
        Sv.vy = 0;
        Sv.vz = -(pEm->Timer0 * pEm->Timer3) * pEm->Timer1;
        RotMatrix(&Sv, &M);
        MulMatrix(pP_ptr->M, &M);

        pP_ptr++;
        Sv.vx = 0;
        Sv.vy = 0;
        Sv.vz = pEm->Timer0 * pEm->Timer3 * pEm->Timer1;
        RotMatrix(&Sv, &M);
        MulMatrix2(&M, pP_ptr->M);

        if ((USHORT)pEm->Timer0-- == 0)
        {
            pEm->Routine_2 = 3;
        }

        if (LL < 1300 && !(G.Player.Damage_cnt & DAMAGE_CNT_HOLD) && pEm->nFloor == G.Player.nFloor && !(G.pEnemy[1]->Be_flg & EM_BE_ENABLED))
        {
            if (!(EF(pEm)->Etc_flg & EM10_EF_ARM_L))
            {
                if (!Dir_pos_ck((VECTOR*)&pEm->Pos_x, (VECTOR*)&G.Player.Pos_x, pEm->Cdir_y + 0x100, 0x120))
                {
                    *(LONG*)&pEm->Routine_0 = 0x301;
                }
            }

            if (!(EF(pEm)->Etc_flg & EM10_EF_ARM_R))
            {
                if (!Dir_pos_ck((VECTOR*)&pEm->Pos_x, (VECTOR*)&G.Player.Pos_x, pEm->Cdir_y - 0x100, 0x120))
                {
                    *(LONG*)&pEm->Routine_0 = 0x301;
                }
            }
        }

        break;

    case 3:
        if (pEm->Routine_1 == ITEM_14)
        {
            Em10_Spdm(pEm);
        }

        if (!Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x200) && pEm->L_pl < 4000 && !(G.Player.Damage_cnt & DAMAGE_CNT_HOLD) && !(Rnd() & 0xF))
        {
            *(LONG*)&pEm->Routine_0 = 0xB01;
            return;
        }

        if (Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x400) && (Rnd() & 1))
        {
            *(LONG*)&pEm->Routine_0 = 0xC01;
            return;
        }

        if (Rnd() & 1)
        {
            *(LONG*)&pEm->Routine_0 = 0x201;
            return;
        }

        *(LONG*)&pEm->Routine_0 = 0x101;

        if (EF(pEm)->Walk_no == pEm->Move_no)
        {
            *(LONG*)&pEm->Routine_0 = 0x10101;

            pEm->Timer3 = (Rnd() & 0xF) * 2;
            pEm->Timer0 = 30;
            pEm->Timer2 = (Rnd() & 0x1F) + 30;

            pEm->Timer1 = Rnd() + 300;
        }
    }

    if (EF(pEm)->Walk_no == pEm->Move_no)
    {
        Add_speedXZ(pEm, 0);
    }
}

static VOID Em10_dm01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    SHORT Spd[2] = { -450, 0 };    // launch x-speed, indexed by DAMAGE_FLG_HIT_FRONT
    register PARTS_W* pP_ptr;      // part pointer
    SVECTOR Sv;                    // Esp_call spawn offset
    register SHORT Dir;            // reused: Move_no side offset, then Esp_call angle offset, then a random pick

    switch (pEm->Routine_2)
    {
    case 0:
        Dir = pEm->Damage_flg & DAMAGE_FLG_HIT_FRONT;
        SetMove(pEm, 4 - (Dir = Dir != 0), 0, 3);
        pEm->Routine_2 = 1;
        pEm->Timer1 = 10;

        pEm->Spd_x = Spd[(pEm->Damage_flg >> 5) & 1];    // bit 5 is DAMAGE_FLG_HIT_FRONT
        pEm->Spd_z = 0;
        Add_speedXZ(pEm, 0);

        Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x10);

        if (!EF(pEm)->Dam_s)
        {
            if (Rnd() & 1)
            {
                Snd_se_enem(12, pEm);
            }
            else
            {
                Snd_se_enem(13, pEm);
            }
            EF(pEm)->Dam_s = 150;
        }

        Dir = 0;
        pEm->Timer2 = 1;

        if (pEm->Damage_flg & DAMAGE_FLG_HIT_FRONT)
        {
            Dir = 0x800;
            *(SCHAR*)&pEm->Timer2 = -1;
        }

        if (pEm->Damage_no % 3)
        {
            pP_ptr = &pEm->pSin_parts_ptr[8];
            Sv.vx = pP_ptr->Pos_x - (SCHAR)pEm->Timer2 * 100;
            Sv.vy = pP_ptr->Pos_y + 300;
            Sv.vz = pP_ptr->Pos_z;
            pP_ptr = pEm->pSin_parts_ptr;
            EspCall(0x00, 0, 0, 0x17D0, pEm->Cdir_y - Dir, &pP_ptr->Workm, &Sv);
        }
        else
        {
            pP_ptr = &pEm->pSin_parts_ptr[1];
            Sv.vx = 0;
            Sv.vy = 800;
            Sv.vz = 0;
            EspCall(0x00, 0, 0, 0x17D0, pEm->Cdir_y - Dir, &pP_ptr->Workm, &Sv);
            pEm->Timer2 = 0;
        }

        if (pEm->Routine_1 == ITEM_10 && !(pEm->Type & TYPE_ZON_FIRE_FLG))
        {
            Em10_Firedm(pEm);
            EF(pEm)->Etc_flg |= EM10_EF_BURN;
        }

        if (pEm->Routine_1 == ITEM_11)
        {
            if (!(EF(pEm)->Etc_flg & EM10_EF_RYUDM) && !(Rnd() & 1))
            {
                Dir = Rnd() >> (Rnd() & 3);
                EF(pEm)->Etc_flg |= EM10_EF_ARM_L;
                if (Dir & 1)
                {
                    EF(pEm)->Etc_flg &= ~EM10_EF_ARM_L;
                    EF(pEm)->Etc_flg |= EM10_EF_ARM_R;
                }

                pP_ptr = &pEm->pSin_parts_ptr[(Dir & 1) * 3 + 10];
                pP_ptr->Be_flg |= 0x10;
                pP_ptr->Free[0] = 0;
                pP_ptr->Free[1] = 0;
                pP_ptr->Free[3] = 0x8032;
                ((UCHAR*)pP_ptr->Free)[4] = 5;
                ((UCHAR*)pP_ptr->Free)[5] = 5;
                pP_ptr->Poly_rgb = 0x304040;
                EspCall(0x04, 7, 1, 0xBB8, pEm->Cdir_y, &pP_ptr->Workm, 0);
                pP_ptr++;
                pP_ptr->Be_flg |= 0x10;
                pP_ptr->Free[0] = 0;
                pP_ptr->Free[1] = 0;
                pP_ptr->Free[3] = 0x8032;
                ((UCHAR*)pP_ptr->Free)[4] = 5;
                ((UCHAR*)pP_ptr->Free)[5] = 5;
                pP_ptr->Poly_rgb = 0x304040;
                EspCall(0x04, 7, 1, 0x7D0, pEm->Cdir_y, &pP_ptr->Workm, 0);
            }

            Em10_Ryudm(pEm);
        }

    case 1:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        pEm->Routine_2 += JointMove(pEm, Kan, Seq, JOINT_FWD, 0x400);
        Add_speedXZ(pEm, 0);

        if (pEm->Timer1 && *(SCHAR*)&pEm->Timer2)
        {
            if (!(pEm->Timer1 & 1))
            {
                pP_ptr = pEm->pSin_parts_ptr;

                if (!EF(pEm)->Dm_r0)
                {
                    EspCall(0x00, 0, 0, 0x1F40, pEm->Cdir_y + (Rnd() << 4) - (Rnd() << 4), &pP_ptr->Workm, &pEm->Spd_x);
                }
                else
                {
                    pEm->Spd_y -= 500;
                    EspCall(0x00, 0, 0, 0x13E8, pEm->Cdir_y + (Rnd() << 4) - (Rnd() << 4), &pP_ptr->Workm, &pEm->Spd_x);
                }
            }
            pEm->Timer1--;
        }

        break;

    case 2:

        *(LONG*)&pEm->Routine_0 = 0x101;

        if ((SCHAR)EF(pEm)->Dm_cnt <= 0)
        {
            EF(pEm)->Dm_cnt = (Rnd() & 0x10) + 0xF;
            EF(pEm)->Dm_r0 = 0;
        }

        if (!Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x200) && pEm->L_pl < 4000 && !(G.Player.Damage_cnt & DAMAGE_CNT_HOLD) && !(Rnd() & 3))
        {
            *(LONG*)&pEm->Routine_0 = 0xB01;
        }
        else if (pEm->L_pl < 3000 && Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 900) && (Rnd() & 1))
        {
            *(LONG*)&pEm->Routine_0 = 0xC01;
        }
        else if (Rnd() & 1)
        {
            *(LONG*)&pEm->Routine_0 = 0x201;
        }
    }
}

static VOID Em10_Firedm(ENEMY_WORK* pEm)
{
    SVECTOR Sv;                  // Esp_call spawn offset
    register PARTS_W* pP_ptr;    // part pointer

    pEm->Type |= TYPE_ZON_FIRE_FLG;

    Sv.vx = 0;
    Sv.vy = 200;
    Sv.vz = 0;
    pP_ptr = pEm->pSin_parts_ptr;
    if (Rnd() & 1)
    {
        EspCall(0x05, 3, 0, 0x2710, pEm->Cdir_y, &pP_ptr->Workm, &Sv);
        pP_ptr = &pEm->pSin_parts_ptr[8];
        if (pP_ptr->Be_flg & 1)
        {
            EspCall(0x05, 3, 0, 0x1388, pEm->Cdir_y, &pP_ptr->Workm, 0);
        }
        pP_ptr = &pEm->pSin_parts_ptr[3];
        if (pP_ptr->Be_flg & 1)
        {
            EspCall(0x05, 3, 0, 0x13E8, pEm->Cdir_y, &pP_ptr->Workm, &Sv);
        }
    }
    else
    {
        EspCall(0x05, 3, 0, 0x2710, pEm->Cdir_y, &pP_ptr->Workm, 0);
        pP_ptr = &pEm->pSin_parts_ptr[3];
        if (pP_ptr->Be_flg & 1)
        {
            EspCall(0x05, 3, 0, 0x1388, pEm->Cdir_y, &pP_ptr->Workm, &Sv);
        }
        pP_ptr = &pEm->pSin_parts_ptr[6];
        Sv.vy = -200;
        if (pP_ptr->Be_flg & 1)
        {
            EspCall(0x05, 3, 0, 0x13E8, pEm->Cdir_y, &pP_ptr->Workm, &Sv);
        }
    }

    if (pEm->Routine_1 != ITEM_16)
    {
        pP_ptr = pEm->pSin_parts_ptr;
        pP_ptr->Poly_rgb = 0x404040;
        pP_ptr = &pEm->pSin_parts_ptr[1];
        pP_ptr->Poly_rgb = 0x484848;
        pP_ptr = &pEm->pSin_parts_ptr[2];
        pP_ptr->Poly_rgb = 0x707070;
        pP_ptr = &pEm->pSin_parts_ptr[5];
        pP_ptr->Poly_rgb = 0x707070;
        pP_ptr = &pEm->pSin_parts_ptr[8];
        pP_ptr->Poly_rgb = 0x505050;
        pP_ptr = &pEm->pSin_parts_ptr[9];
        pP_ptr->Poly_rgb = 0x505050;
        pP_ptr = &pEm->pSin_parts_ptr[10];
        pP_ptr->Poly_rgb = 0x484848;
        pP_ptr = &pEm->pSin_parts_ptr[11];
        pP_ptr->Poly_rgb = 0x404040;
        pP_ptr = &pEm->pSin_parts_ptr[12];
        pP_ptr->Poly_rgb = 0x505050;
        pP_ptr = &pEm->pSin_parts_ptr[13];
        pP_ptr->Poly_rgb = 0x404040;
        pP_ptr = &pEm->pSin_parts_ptr[14];
        pP_ptr->Poly_rgb = 0x404040;
    }
}

static VOID Em10_Ryudm(ENEMY_WORK* pEm)
{
    SVECTOR Sv;                  // unused; reserves a stack slot
    register PARTS_W* pP_ptr;    // part pointer

    EF(pEm)->Etc_flg |= (EM10_EF_BURN | EM10_EF_RYUDM);

    pP_ptr = pEm->pSin_parts_ptr;
    pP_ptr->Poly_rgb = 0x304040;
    pP_ptr = &pEm->pSin_parts_ptr[1];
    pP_ptr->Poly_rgb = 0x304040;
    pP_ptr = &pEm->pSin_parts_ptr[2];
    pP_ptr->Poly_rgb = 0x405050;
    pP_ptr = &pEm->pSin_parts_ptr[5];
    pP_ptr->Poly_rgb = 0x405050;
    pP_ptr = &pEm->pSin_parts_ptr[8];
    pP_ptr->Poly_rgb = 0x304040;
    pP_ptr = &pEm->pSin_parts_ptr[9];
    pP_ptr->Poly_rgb = 0x506060;
    pP_ptr = &pEm->pSin_parts_ptr[12];
    pP_ptr->Poly_rgb = 0x506060;

    pP_ptr = pEm->pSin_parts_ptr;
    EspCall(0x04, 7, 1, 0x1770, pEm->Cdir_y, &pP_ptr->Workm, 0);
    pP_ptr = &pEm->pSin_parts_ptr[12];
    if (pP_ptr->Be_flg & 1)
    {
        EspCall(0x04, 7, 1, 0xFA0, pEm->Cdir_y, &pP_ptr->Workm, 0);
    }
    pP_ptr = &pEm->pSin_parts_ptr[3];
    if (pP_ptr->Be_flg & 1)
    {
        EspCall(0x04, 7, 1, 0xFA0, pEm->Cdir_y, &pP_ptr->Workm, 0);
    }
}

static VOID Em10_Tudm(ENEMY_WORK* pEm)
{
    SVECTOR Sv;                  // Esp_call spawn offset
    register PARTS_W* pP_ptr;    // part pointer

    Sv.vx = 0;
    Sv.vy = 200;
    Sv.vz = 0;
    pP_ptr = pEm->pSin_parts_ptr;
    EspCall(0x05, 3, 0, 0x2710, pEm->Cdir_y, &pP_ptr->Workm, &Sv);
    pP_ptr = &pEm->pSin_parts_ptr[3];
    if (pP_ptr->Be_flg & 1)
    {
        EspCall(0x05, 3, 0, 0x13E8, pEm->Cdir_y, &pP_ptr->Workm, &Sv);
    }
    pP_ptr = pEm->pSin_parts_ptr;
    pP_ptr->Poly_rgb = 0x404040;
    pP_ptr = &pEm->pSin_parts_ptr[1];
    pP_ptr->Poly_rgb = 0x484848;
    pP_ptr = &pEm->pSin_parts_ptr[2];
    pP_ptr->Poly_rgb = 0x707070;
    pP_ptr = &pEm->pSin_parts_ptr[5];
    pP_ptr->Poly_rgb = 0x707070;
    pP_ptr = &pEm->pSin_parts_ptr[9];
    pP_ptr->Poly_rgb = 0x505050;
    pP_ptr = &pEm->pSin_parts_ptr[10];
    pP_ptr->Poly_rgb = 0x484848;
    pP_ptr = &pEm->pSin_parts_ptr[11];
    pP_ptr->Poly_rgb = 0x404040;
    pP_ptr = &pEm->pSin_parts_ptr[12];
    pP_ptr->Poly_rgb = 0x505050;
    pP_ptr = &pEm->pSin_parts_ptr[13];
    pP_ptr->Poly_rgb = 0x404040;
    pP_ptr = &pEm->pSin_parts_ptr[14];
    pP_ptr->Poly_rgb = 0x404040;
}

static VOID Em10_Spdm(ENEMY_WORK* pEm)
{
    SVECTOR Sv;                  // Esp_call spawn offset, randomized per call
    register PARTS_W* pP_ptr;    // part pointer

    pP_ptr = pEm->pSin_parts_ptr;
    Sv.vx = 0x80 - Rnd();
    Sv.vy = 0x80 - Rnd();
    Sv.vz = 0x80 - Rnd();
    EspCall(0x06, 0, 0, (Rnd() << 3) + 0x13E8, pEm->Cdir_y, &pP_ptr->Workm, &Sv);
    pP_ptr = pEm->pSin_parts_ptr;
    Sv.vx = 0x80 - Rnd();
    Sv.vy = 0x80 - Rnd();
    Sv.vz = 0x80 - Rnd();
    EspCall(0x06, 0, 0, (Rnd() << 3) + ONE, pEm->Cdir_y, &pP_ptr->Workm, &Sv);
    pP_ptr = pEm->pSin_parts_ptr;
    Sv.vx = 0x80 - Rnd();
    Sv.vy = 0x80 - Rnd();
    Sv.vz = 0x80 - Rnd();
    EspCall(0x06, 0, 0, (Rnd() << 3) + ONE, pEm->Cdir_y, &pP_ptr->Workm, &Sv);
    pP_ptr = pEm->pSin_parts_ptr;
    Sv.vx = 0x80 - Rnd();
    Sv.vy = 0x80 - Rnd();
    Sv.vz = 0x80 - Rnd();
    EspCall(0x06, 0, 0, (Rnd() << 3) + 0xC18, pEm->Cdir_y, &pP_ptr->Workm, &Sv);

    pP_ptr = pEm->pSin_parts_ptr;
    EspCall(0x04, 4, 1, (Rnd() << 3) + ONE, pEm->Cdir_y, &pP_ptr->Workm, 0);

    pP_ptr = &pEm->pSin_parts_ptr[9];
    EspCall(0x06, 0, 0, (Rnd() << 3) + 0xC18, pEm->Cdir_y, &pP_ptr->Workm, &Sv);

    pP_ptr = &pEm->pSin_parts_ptr[3];
    EspCall(0x06, 0, 0, (Rnd() << 3) + 0xC18, pEm->Cdir_y, &pP_ptr->Workm, &Sv);
}

static VOID Em10_dm02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    SHORT Spd[2] = { -250, 100 };    // launch x-speed, indexed by DAMAGE_FLG_HIT_FRONT
    register PARTS_W* pP_ptr;        // part pointer
    SVECTOR Sv;                      // unused; reserves a stack slot
    MATRIX M;                        // tilt rotation built from Super_vector
    MATRIX M1;                       // transpose of M, applied to the next part down
    register ULONG i;                // debris Esp_call burst counter
    register SHORT Dir;              // reused: DAMAGE_FLG_HIT_FRONT flag, then the Move_no side offset
    register LONG Tmp;               // Timer1 before the bounce reversal

    if (EF(pEm)->Die_r0 == 1)
    {
        Em10_die04(pEm, Kan, Seq);
        return;
    }

    if (EF(pEm)->Die_r0 == 2)
    {
        Em10_die03(pEm, Kan, Seq);
        return;
    }

    switch (pEm->Routine_2)
    {
    case 0:

        if (G.Player.Be_flg & EM_BE_AIM_UP)
        {
            EF(pEm)->Die_r0 = 2;
            Em10_die03(pEm, Kan, Seq);
            return;
        }

        if (pEm->Water || StatFlag(STAT_SUB_PLAYER))
        {
            EF(pEm)->Die_r0 = 1;
            Em10_die04(pEm, Kan, Seq);
            return;
        }

        if ((Rnd() & 3) && pEm->Routine_0 == 3)
        {
            EF(pEm)->Die_r0 = 1;
            Em10_die04(pEm, Kan, Seq);
            return;
        }

        Dir = pEm->Damage_flg & DAMAGE_FLG_HIT_FRONT;
        SetMove(pEm, 4 - (Dir = Dir != 0), 0, 3);
        pEm->Routine_2 = 1;
        pEm->Super_vector.vx = 0;
        pEm->Super_vector.vy = 0;
        pEm->Super_vector.vz = 0;

        pEm->Timer0 = 0;
        pEm->Timer3 = 0;

        pEm->Spd_x = Spd[(pEm->Damage_flg >> 5) & 1];    // bit 5 is DAMAGE_FLG_HIT_FRONT
        pEm->Spd_z = 0;
        Add_speedXZ(pEm, 0);

        pP_ptr = pEm->pSin_parts_ptr;
        pP_ptr->Be_flg |= 0x80;
        PartsColor(pP_ptr)->Color1 = 0x40;
        PartsColor(pP_ptr)->Color2 = 0x101030;
        EspCall(0x00, 0, 0, 0x1770, Rnd() << 4, &pP_ptr->Workm, 0);

        EspCall(0x08, 0, 0, (Rnd() + 0x7D0) << 1, Rnd() << 4, &pP_ptr->Workm, 0);

        i = (Rnd() & 3) + 2;
        do
        {
            EspCall(0x09, 2, 0, Rnd() + 0xC00, Rnd() << 4, &pP_ptr->Workm, 0);
        } while (--i);

        if (!EF(pEm)->Dam_s)
        {
            if (Rnd() & 1)
            {
                Snd_se_enem(12, pEm);
            }
            else
            {
                Snd_se_enem(13, pEm);
            }
            EF(pEm)->Dam_s = 150;
        }
        Snd_se_enem(9, pEm);

        EF(pEm)->Ground = pEm->Ground;

        Em_dead_flg_on(pEm);

        pEm->Damage_cnt |= DAMAGE_CNT_HOLD;

    case 1:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        pEm->Routine_2 += JointMove(pEm, Kan, Seq, JOINT_FWD, 0x400);
        Add_speedXZ(pEm, 0);

        if (pEm->Routine_2 == 2)
        {
            pP_ptr = pEm->pSin_parts_ptr;
            RotMatrix(&pEm->Super_vector, &M);
            MulMatrix(pP_ptr->M, &M);
            pP_ptr++;
            TransposeMatrix(&M, &M1);
            MulMatrix2(&M1, pP_ptr->M);
        }

        if (pEm->Move_cnt)
        {
            if (!(pEm->Move_cnt & 3))
            {
                pP_ptr = pEm->pSin_parts_ptr;

                EspCall(0x00, 0, 0, (Rnd() << 3) + 0x1770, Rnd() << 4, &pP_ptr->Workm, &pEm->Spd_x);
            }
        }

        break;

    case 2:
        EF(pEm)->Etc_flg &= ~EM10_EF_POSE_B;

        pEm->Damage_cnt &= ~DAMAGE_CNT_HOLD;

        pP_ptr = pEm->pSin_parts_ptr;
        pP_ptr->Old_y = -200;
        pP_ptr->Cdir_x = 0;
        pP_ptr->Cdir_y = 0;
        pP_ptr->Cdir_z = 0x400;
        pEm->Pos_y = EF(pEm)->Ground;

        EF(pEm)->Etc_flg |= EM10_EF_LOWER;

        if (pEm->Routine_0 == 3)
        {
            pEm->Life = 10;
        }

        pEm->Type = 0x2001;
        pEm->Be_flg &= ~(EM_BE_HIT_PART0 | EM_BE_HIT_PART1);
        pEm->Be_flg |= EM_BE_HIT_PART0;

        pEm->Atd[0].At_w = 200;
        pEm->Atd[0].At_d = 200;
        pEm->Atd[0].W = 200;
        pEm->Atd[0].D = 200;
        pEm->Atd[0].Ofs_y = -350;
        pEm->Atd[0].At_h = 350;

        *(LONG*)&pEm->Routine_0 = 1;
        SetMove(pEm, 5, 0, 15);
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
        return;
    }

    if (pEm->Routine_2 < 2)
    {
        pP_ptr = pEm->pSin_parts_ptr;
        if (pEm->Move_cnt < 10)
        {
            pEm->Super_vector.vx -= pEm->Timer3 * 16;
            pEm->Super_vector.vy = 0;
            pEm->Super_vector.vz += pEm->Timer3 * 24;
            pEm->Timer3++;
        }

        if (pEm->Move_cnt >= 11 && pEm->Move_cnt <= 29)
        {
            pEm->Super_vector.vx += pEm->Timer3 * 8;
            pEm->Super_vector.vy -= pEm->Timer0 * 2;
            pEm->Super_vector.vz -= pEm->Timer3 * 2;

            pEm->Timer3--;
            pEm->Timer0++;
        }

        if (pEm->Move_cnt >= 31 && pEm->Move_cnt <= 49)
        {
            pEm->Super_vector.vx -= pEm->Timer3 * 4;
            pEm->Super_vector.vy += pEm->Timer0 * 2;
            pEm->Super_vector.vz -= pEm->Timer3 * 2;

            pEm->Timer3++;
            pEm->Timer0--;
        }

        RotMatrix(&pEm->Super_vector, &M);
        MulMatrix(pP_ptr->M, &M);
        pP_ptr++;
        TransposeMatrix(&M, &M1);
        MulMatrix2(&M1, pP_ptr->M);
    }

    if (pEm->Move_cnt == 20 && pEm->Routine_2 == 1)
    {
        pP_ptr = &pEm->pSin_parts_ptr[1];
        pP_ptr->pSuper = (ULONG*)&pEm->Super_matrix;
        pEm->Super_matrix = pP_ptr[-1].Workm;

        pEm->Super_matrix.t[0] = pEm->Pos_x;
        pEm->Super_matrix.t[2] = pEm->Pos_z;

        pEm->Timer1 = 10;
        pEm->Timer2 = 2;

        pP_ptr = &pEm->pSin_parts_ptr[1];

        EspCall(0x00, 3, 0, ONE, Rnd() << 4, &pP_ptr->Workm, 0);
        Snd_se_enem(9, pEm);
    }

    if (pEm->Move_cnt >= 20 && pEm->Routine_2 == 1)
    {
        pP_ptr = pEm->pSin_parts_ptr;
        pP_ptr[1].Be_flg |= PARTS_BE_CUT_CK | 0x1000;
        pP_ptr[2].Be_flg |= PARTS_BE_CUT_CK | 0x1000;
        pP_ptr[3].Be_flg |= PARTS_BE_CUT_CK | 0x1000;
        pP_ptr[4].Be_flg |= PARTS_BE_CUT_CK | 0x1000;
        pP_ptr[5].Be_flg |= PARTS_BE_CUT_CK | 0x1000;
        pP_ptr[6].Be_flg |= PARTS_BE_CUT_CK | 0x1000;
        pP_ptr[7].Be_flg |= PARTS_BE_CUT_CK | 0x1000;
        RotMatrix((SVECTOR*)&pEm->Cdir_x, (MATRIX*)pEm->M);
        CompM((MATRIX*)pEm->M, (MATRIX*)pP_ptr->M, &M);
        *(LONG*)&pEm->Super_matrix.m[0][0] = *(LONG*)&M.m[0][0];
        *(LONG*)&pEm->Super_matrix.m[0][2] = *(LONG*)&M.m[0][2];
        *(LONG*)&pEm->Super_matrix.m[1][1] = *(LONG*)&M.m[1][1];
        *(LONG*)&pEm->Super_matrix.m[2][0] = *(LONG*)&M.m[2][0];
        *(LONG*)&pEm->Super_matrix.m[2][2] = *(LONG*)&M.m[2][2];

        pEm->Super_matrix.t[1] = pP_ptr->Pos_y + EF(pEm)->Ground;

        if (*(SCHAR*)&pEm->Timer2)
        {
            pEm->Pos_y += pEm->Timer1;
            pEm->Timer1 += 5;
            if (pEm->Move_cnt >= 35)
            {
                pEm->Timer1 += 50;
            }
        }

        if (EF(pEm)->Ground - (200 + pP_ptr->Pos_y) < pEm->Pos_y && *(SCHAR*)&pEm->Timer2)
        {
            Tmp = pEm->Timer1;
            pEm->Timer1 = -(Tmp >> 3);
            pEm->Pos_y = EF(pEm)->Ground - (300 + pP_ptr->Pos_y);

            pEm->Timer2--;

            Snd_se_enem(4, pEm);
        }
    }
}

static VOID Em10_dm03(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    SHORT Spd[2] = { -450, 250 };    // unused; reserves a stack slot
    SVECTOR Sv;                      // unused; reserves a stack slot
    register SHORT Dir;              // DAMAGE_FLG_HIT_FRONT flag, used as the Move_no side offset

    switch (pEm->Routine_2)
    {
    case 0:
        Dir = pEm->Damage_flg & DAMAGE_FLG_HIT_FRONT;
        SetMove(pEm, 4 - (Dir = Dir != 0), 0, 3);
        pEm->Routine_2 = 1;
        pEm->Timer1 = 10;

    case 1:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        pEm->Routine_2 += JointMove(pEm, Kan, Seq, JOINT_FWD, 0x400);
        Add_speedXZ(pEm, 0);
        break;

    case 2:
        *(LONG*)&pEm->Routine_0 = 0x101;
    }
}

static VOID Em10_dm04(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;    // part pointer
    MATRIX M;                    // yaw matrix (case 1); saved root matrix for the blend (cases 3, 5)
    SVECTOR Rot;                 // yaw angle, then the rotated speed
    register SHORT Dir;          // direction toward the player

    switch (pEm->Routine_2)
    {
    case 0:

        pP_ptr = (PARTS_W*)pEm->pDamage_work;
        pEm->Timer2 = ((UCHAR*)pP_ptr->Free)[1];
        if (((UCHAR*)pP_ptr->Free)[1] == 3 || ((UCHAR*)pP_ptr->Free)[1] == 6)
        {
            pEm->Damage_no = 3;
            break;
        }

        pEm->Timer0 = pP_ptr->Free[1];

        SetMove(pEm, EF(pEm)->Walk_no, 0, 15);
        pEm->Routine_2 = 1;
        pP_ptr = pEm->pSin_parts_ptr;
        pP_ptr->Be_flg &= ~0x40;

        if (!EF(pEm)->Dam_s)
        {
            if (Rnd() & 1)
            {
                Snd_se_enem(12, pEm);
            }
            else
            {
                Snd_se_enem(13, pEm);
            }
            EF(pEm)->Dam_s = 150;
        }

        pEm->Spd_x = 300;
        pEm->Spd_y = 0;
        pEm->Spd_z = 0;

        pEm->Timer1 = 0;
        pEm->Timer3 = 50;

        Dir = Direction_ck(pEm->Pos_x, pEm->Pos_z, G.Player.Pos_x, G.Player.Pos_z);

        pP_ptr = &pEm->pSin_parts_ptr[(SCHAR)pEm->Timer2];
        EspCall(0x00, 0, 0, (Rnd() << 3) + 0x1770, Dir, &pP_ptr->Workm, 0);

    case 1:
        Rot.vx = 0;
        Rot.vy = pEm->Timer0;
        Rot.vz = 0;
        RotMatrix(&Rot, &M);

        ApplyMatrixSV(&M, (SVECTOR*)&pEm->Spd_x, &Rot);

        JointMove(pEm, (ULONG)pEm->pKan_t_ptr, (ULONG)pEm->pSeq_t_ptr, JOINT_FWD, 0x100);

        pEm->Pos_x += Rot.vx;
        pEm->Pos_z += Rot.vz;

        pEm->Spd_x -= pEm->Timer1;
        pEm->Timer1 += pEm->Timer3;

        if (pEm->Spd_x < 0)
        {
            pEm->Routine_2 = 6;
        }

        break;

    case 2:    // cases 2 to 5 are never entered (case 1 goes to 6)
        pP_ptr = pEm->pSin_parts_ptr;
        pEm->Routine_2 = 3;
        pEm->Timer3 = (Rnd() & 0x3F) + 30;
        pEm->Timer1 = pP_ptr->Pos_y;
        pEm->Timer0 = 0x1000;

    case 3:
        if ((UCHAR)pEm->Timer3-- == 0)
        {
            pEm->Routine_2 = 4;
        }

        JointMove(pEm, (ULONG)pEm->pKan_t_ptr, (ULONG)pEm->pSeq_t_ptr, JOINT_FWD, 0x100);

        pP_ptr = pEm->pSin_parts_ptr;
        M = *(MATRIX*)pP_ptr->M;
        HMatrix(&GsIDMATRIX, &M, (MATRIX*)pP_ptr->M, pEm->Timer0);
        pP_ptr->Pos_y = pEm->Timer1;

        if (pEm->Timer0 > 0x400)
        {
            pEm->Timer0 -= 0x200;
        }

        break;

    case 4:
        pEm->Routine_2 = 5;
        pEm->Timer3 = 20;

    case 5:
        if ((UCHAR)pEm->Timer3-- == 0)
        {
            pEm->Routine_2 = 6;
        }

        JointMove(pEm, (ULONG)pEm->pKan_t_ptr, (ULONG)pEm->pSeq_t_ptr, JOINT_FWD, 0x100);

        pP_ptr = pEm->pSin_parts_ptr;
        M = *(MATRIX*)pP_ptr->M;
        HMatrix(&GsIDMATRIX, &M, (MATRIX*)pP_ptr->M, pEm->Timer0);
        pP_ptr->Pos_y = pEm->Timer1;

        pEm->Timer0 += 0x99;

        break;

    case 6:
        pP_ptr = pEm->pSin_parts_ptr;
        pP_ptr->Be_flg &= ~0x40;

        *(LONG*)&pEm->Routine_0 = 0x101;

        if (Rnd() & 1)
        {
            *(LONG*)&pEm->Routine_0 = 0x201;
        }
    }
}

static VOID Em10_dm05(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    SHORT Spd[2] = { -450, 250 };    // unused; reserves a stack slot
    SVECTOR Sv;                      // Esp_call spawn offset
    register PARTS_W* pP_ptr;        // part pointer

    switch (pEm->Routine_2)
    {
    case 0:
        SetMove(pEm, 1, 0, 15);
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        pEm->Move_cnt = Rnd() & 7;
        Spd_get(pEm, Kan, Seq, JOINT_FWD);

        pEm->Routine_2 = 1;

        pEm->Damage_cnt |= DAMAGE_CNT_HOLD;

        if (pEm->Routine_1 != ITEM_12)    // id 12 keeps Timer3, which case 2 tests
        {
            pEm->Timer3 = Rnd() & 1;
            if (pEm->Timer3)
            {
                pP_ptr = &pEm->pSin_parts_ptr[3];
                pP_ptr->Be_flg |= 0x4A;
                pP_ptr->Free[0] = pEm->Cdir_y + 0x800;
                pP_ptr->Free[4] = 0;
                pP_ptr->Free[2] = 0;
                pP_ptr->Free[1] = -10;
                pP_ptr->Free[3] = 0;
                pP_ptr->Free[6] = 0;
                pP_ptr->Poly_rgb = 0x10104F;
                Esp_kill(ESP_ID_FIRE, ESP_TYPE(3, 0), &pP_ptr->Workm);

                pP_ptr = &pEm->pSin_parts_ptr[4];
                pP_ptr->Be_flg = 0;

                Snd_se_enem(2, pEm);

                if (Rnd() & 1)
                {
                    pP_ptr = &pEm->pSin_parts_ptr[5];
                    pP_ptr->Be_flg |= 0x4A;
                    pP_ptr->Free[0] = pEm->Cdir_y + 0x800;
                    pP_ptr->Free[4] = 0;
                    pP_ptr->Free[2] = 0;
                    pP_ptr->Free[1] = -10;
                    pP_ptr->Free[3] = 0;
                    pP_ptr->Free[6] = 0;
                    pP_ptr->Poly_rgb = 0x10104F;
                    EspCall(0x00, 0, 0, 0x1770, 0, &pP_ptr->Workm, 0);
                    EspCall(0x08, 0, 0, ONE, Rnd() << 4, &pP_ptr->Workm, 0);
                    Esp_kill(ESP_ID_FIRE, ESP_TYPE(3, 0), &pP_ptr->Workm);
                    pP_ptr = &pEm->pSin_parts_ptr[6];
                    pP_ptr->Be_flg |= 0x4A;
                    pP_ptr->Free[0] = pEm->Cdir_y + 0x800;
                    pP_ptr->Free[4] = 0;
                    pP_ptr->Free[2] = 0;
                    pP_ptr->Free[1] = -10;
                    pP_ptr->Free[3] = 0;
                    pP_ptr->Free[6] = 0;
                    pP_ptr->Poly_rgb = 0x10104F;
                    EspCall(0x00, 0, 0, 0x1770, 0, &pP_ptr->Workm, 0);
                    Esp_kill(ESP_ID_FIRE, ESP_TYPE(3, 0), &pP_ptr->Workm);
                    pP_ptr = &pEm->pSin_parts_ptr[7];
                    pP_ptr->Be_flg = 0;
                }
            }

            pP_ptr = &pEm->pSin_parts_ptr[3];
            Sv.vx = 0;
            Sv.vy = 0;
            Sv.vz = 0;
            EspCall(0x00, 0, 0, 0x1388, 0, &pP_ptr->Workm, &Sv);

            Sv.vy = 400;
            EspCall(0x00, 0, 0, 0x1770, Rnd() << 2, &pP_ptr->Workm, &Sv);

            Sv.vy = 800;
            EspCall(0x00, 0, 0, 0xFA0, Rnd() << 4, &pP_ptr->Workm, &Sv);

            EspCall(0x08, 0, 0, ONE, Rnd() << 4, &pP_ptr->Workm, 0);
        }

        if (!EF(pEm)->Dam_s)
        {
            Snd_se_enem(12, pEm);
            EF(pEm)->Dam_s = 150;
        }

        Em_dead_flg_on(pEm);

    case 1:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        pEm->Routine_2 += JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
        Add_speedXZ(pEm, 0);

        break;

    case 2:

        if (pEm->Routine_0 == 3)
        {
            if ((Rnd() & 3) || !pEm->Timer3)
            {
                pEm->Life = 10;
            }
            else
            {
                EF(pEm)->Etc_flg &= ~EM10_EF_POSE_B;
                *(LONG*)&pEm->Routine_0 = 7;
                break;
            }
        }

        if (pEm->Water || StatFlag(STAT_SUB_PLAYER))
        {
            EF(pEm)->Etc_flg &= ~EM10_EF_POSE_B;
            *(LONG*)&pEm->Routine_0 = 7;
            break;
        }

        pEm->Be_flg &= ~(EM_BE_HIT_PART0 | EM_BE_HIT_PART1);
        pEm->Be_flg |= EM_BE_HIT_PART0;

        pEm->Atd[0].At_w = 200;
        pEm->Atd[0].At_d = 200;
        pEm->Atd[0].W = 200;
        pEm->Atd[0].D = 200;
        pEm->Atd[0].Ofs_y = -350;
        pEm->Atd[0].At_h = 350;
        pEm->Type = 0x2001;

        if (Rnd() & 1)
        {
            *(LONG*)&pEm->Routine_0 = 1;
        }
        else
        {
            *(LONG*)&pEm->Routine_0 = 0x201;
        }

        pEm->Damage_cnt &= ~DAMAGE_CNT_HOLD;
    }
}

static VOID Em10_dm06(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    SHORT Spd[2] = { -450, 250 };    // unused; reserves a stack slot
    register PARTS_W* pP_ptr;        // part pointer
    SVECTOR Sv;                      // Esp_call spawn offset

    switch (pEm->Routine_2)
    {
    case 0:
        SetMove(pEm, 6, Rnd() & 7, 3);
        pEm->Routine_2 = 1;

        pP_ptr = pEm->pSin_parts_ptr;
        Sv.vx = 0;
        Sv.vy = 0;
        Sv.vz = 0;
        EspCall(0x00, 0, 0, 0x1770, 0, &pP_ptr->Workm, &Sv);

        if (!EF(pEm)->Dam_s)
        {
            Snd_se_enem(12, pEm);
            EF(pEm)->Dam_s = 150;
        }

        if (pEm->Routine_1 == ITEM_10 && !(pEm->Type & TYPE_ZON_FIRE_FLG))
        {
            Em10_Firedm(pEm);
            EF(pEm)->Etc_flg |= EM10_EF_BURN;
        }

        if (pEm->Routine_1 == ITEM_11)
        {
            Em10_Ryudm(pEm);
        }

        if (pEm->Routine_1 == ITEM_14)
        {
            Em10_Spdm(pEm);
        }

        if (pEm->Routine_1 == ITEM_16)
        {
            if (!(pEm->Type & TYPE_ZON_FIRE_FLG) && EF(pEm)->Fire_c >= 9)
            {
                Em10_Firedm(pEm);
                EF(pEm)->Etc_flg |= EM10_EF_BURN;
            }

            EF(pEm)->Fire_c++;
        }

    case 1:
        pEm->Routine_2 += JointMove(pEm, Kan, Seq, JOINT_FWD, 0x400);

        break;

    case 2:
        pEm->Type = 1;
        *(LONG*)&pEm->Routine_0 = 1;
    }
}

static VOID Em10_dm07(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;    // part pointer
    SVECTOR Sv;                  // Esp_call spawn offset, tilt angles
    MATRIX M;                    // tilt rotation built from Sv
    MATRIX M1;                   // transpose of M, applied to the next part down
    VECTOR V;                    // unused; reserves a stack slot

    Sv.vx = 0;
    Sv.vy = 0;
    Sv.vz = 0;

    switch (pEm->Routine_2)
    {
    case 0:
        pEm->Routine_2 = 1;
        pEm->Timer0 = 0;
        pEm->Timer1 = 1;
        pEm->Timer2 = 0;

        if (pEm->Damage_flg & DAMAGE_FLG_HIT_FRONT)
        {
            pEm->Timer1 = -1;
        }

        pP_ptr = &pEm->pSin_parts_ptr[8];
        Sv.vy = 300;
        EspCall(0x00, 0, 0, 0x17D0, pEm->Cdir_y, &pP_ptr->Workm, &Sv);
        pEm->Hokan_flg = 15;

        if ((EF(pEm)->Old_r & 0xFF) == 1)
        {
            EF(pEm)->Next_r = EF(pEm)->Old_r;

            // never true: the masked value has only bits 16-23
            if ((EF(pEm)->Next_r & 0xFF0000) == 2)
            {
                Print8(32, 132, PRINT_GREY, MOJI_PRI_FRONT, "BUG", 0);
            }
        }

        if (pEm->Life < 0)
        {
            pEm->Life = 0;
            pEm->Timer2 = 1;

            pP_ptr = &pEm->pSin_parts_ptr[8];
            EspCall(0x00, 3, 0, 0x1F40, Rnd() << 4, &pP_ptr->Workm, &Sv);
            pEm->Hokan_flg = 15;
        }

        if (!EF(pEm)->Dam_s)
        {
            Snd_se_enem(12, pEm);
            EF(pEm)->Dam_s = 150;
        }

        if (pEm->Routine_1 == ITEM_10 && !(pEm->Type & TYPE_ZON_FIRE_FLG) && pEm->Damage_no < 3)
        {
            Em10_Firedm(pEm);
            EF(pEm)->Etc_flg |= EM10_EF_BURN;
        }

        pEm->Timer3 = 24;

        if (pEm->Routine_1 == ITEM_16)
        {
            if (!(pEm->Type & TYPE_ZON_FIRE_FLG) && EF(pEm)->Fire_c >= 9)
            {
                Em10_Firedm(pEm);
                EF(pEm)->Etc_flg |= EM10_EF_BURN;
            }

            EF(pEm)->Fire_c++;
            pEm->Timer3 = 2;
        }

        if (pEm->Routine_1 == ITEM_15 || pEm->Routine_1 == ITEM_18)
        {
            pEm->Timer3 = 2;
        }

        if (pEm->Routine_1 == ITEM_11 && pEm->Damage_no < 3)
        {
            Em10_Ryudm(pEm);
        }

        if (pEm->Routine_1 == ITEM_14)
        {
            Em10_Spdm(pEm);
        }

    case 1:
        if (!JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100))
        {
            pP_ptr = pEm->pSin_parts_ptr;
            // when falling through from case 0, Sv.vy is still 300
            Sv.vz = -(pEm->Timer0 * pEm->Timer3 * 8) * pEm->Timer1;
            RotMatrix(&Sv, &M);
            MulMatrix(pP_ptr->M, &M);

            pP_ptr++;

            TransposeMatrix(&M, &M1);
            MulMatrix2(&M1, pP_ptr->M);

            if (pEm->Timer0++ >= 3)
            {
                pEm->Routine_2 = 2;
                pEm->Timer0 = 16;
            }

            break;
        }
        else
        {
            *(LONG*)&pEm->Routine_0 = EF(pEm)->Next_r;
            pEm->Routine_2++;
            EF(pEm)->Etc_flg &= ~EM10_EF_GETUP;
            EF(pEm)->Etc_flg &= ~EM10_EF_DOWN;
            pEm->Be_flg |= (EM_BE_HIT_PART0 | EM_BE_HIT_PART1);
            pEm->Type &= 0xDFFF;
            pEm->Atd[0].At_w = 500;
            pEm->Atd[0].At_d = 500;
            pEm->Atd[0].W = 500;
            pEm->Atd[0].D = 500;
            pEm->Atd[0].Ofs_y = -1500;
            pEm->Atd[0].At_h = 1500;
        }
        break;
    case 2:
        if (!JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100))
        {
            pP_ptr = pEm->pSin_parts_ptr;
            Sv.vz = -(pEm->Timer0 * pEm->Timer3) * pEm->Timer1;
            RotMatrix(&Sv, &M);
            MulMatrix(pP_ptr->M, &M);

            pP_ptr++;

            TransposeMatrix(&M, &M1);
            MulMatrix2(&M1, pP_ptr->M);

            if ((USHORT)pEm->Timer0-- == 0)
            {
                pEm->Routine_2 = 3;
            }

            break;
        }
        else
        {
            *(LONG*)&pEm->Routine_0 = EF(pEm)->Next_r;
            pEm->Routine_2++;
            EF(pEm)->Etc_flg &= ~EM10_EF_GETUP;
            EF(pEm)->Etc_flg &= ~EM10_EF_DOWN;
            pEm->Be_flg |= (EM_BE_HIT_PART0 | EM_BE_HIT_PART1);
            pEm->Type &= 0xDFFF;
            pEm->Atd[0].At_w = 500;
            pEm->Atd[0].At_d = 500;
            pEm->Atd[0].W = 500;
            pEm->Atd[0].D = 500;
            pEm->Atd[0].Ofs_y = -1500;
            pEm->Atd[0].At_h = 1500;
        }
        break;
    case 3:
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100))
        {
            *(LONG*)&pEm->Routine_0 = EF(pEm)->Next_r;
            pEm->Routine_2++;
            EF(pEm)->Etc_flg &= ~EM10_EF_GETUP;

            EF(pEm)->Etc_flg &= ~EM10_EF_DOWN;

            pEm->Be_flg |= (EM_BE_HIT_PART0 | EM_BE_HIT_PART1);
            pEm->Type &= 0xDFFF;
            pEm->Atd[0].At_w = 500;
            pEm->Atd[0].At_d = 500;
            pEm->Atd[0].W = 500;
            pEm->Atd[0].D = 500;
            pEm->Atd[0].Ofs_y = -1500;
            pEm->Atd[0].At_h = 1500;
        }
    }
}

static VOID Em10_dm08(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;    // part pointer
    SVECTOR Sv;                  // Esp_call spawn offset, randomized per call
    UCHAR Em10_dm08_mot[8] =
    {
        29,    // 0 //
        28,    // 1 //
        30,    // 2 //
        28,    // 3 //
        28,    // 4 //
        29,    // 5 //
        28,    // 6 //
        30     // 7 //
    };

    switch (pEm->Routine_2)
    {
    case 0:
        SetMove(pEm, Em10_dm08_mot[Rnd() & 7], 0, 7);
        pEm->Routine_2 = 1;

        pEm->Timer0 = Direction_ck(pEm->Pos_x, pEm->Pos_z, G.Player.Pos_x, G.Player.Pos_z);

        if (pEm->Damage_no % 3)
        {
            // the second EspCall argument is random 0 or 1
            pP_ptr = pEm->pSin_parts_ptr;
            Sv.vx = 0x100 - (Rnd() << 1);
            Sv.vy = 0x138 - (Rnd() << 2);
            Sv.vz = 0x100 - (Rnd() << 1);
            EspCall(0x00, Rnd() & 1, 0, (Rnd() << 3) + 0x1B58, pEm->Timer0, &pP_ptr->Workm, &Sv);
        }
        else
        {
            pP_ptr = &pEm->pSin_parts_ptr[1];
            Sv.vx = 0x7F - Rnd();
            Sv.vy = 0x39F - Rnd();
            Sv.vz = 0x7F - Rnd();
            EspCall(0x00, Rnd() & 1, 0, (Rnd() << 3) + 0x17D0, pEm->Timer0, &pP_ptr->Workm, &Sv);
        }

        if (!EF(pEm)->Dam_s)
        {
            Snd_se_enem(12, pEm);
            EF(pEm)->Dam_s = 150;
        }

        pEm->Timer0 = Direction_ck(pEm->Pos_x, pEm->Pos_z, G.Player.Pos_x, G.Player.Pos_z);

        pEm->Spd_x = (Rnd() & 0x3F) + 20;
        pEm->Spd_z = 0x40 - (Rnd() & 0x7F);
        Add_speedXZ(pEm, pEm->Timer0 - pEm->Cdir_y + 0x800);
        pEm->Cdir_y += 0x40 - (Rnd() & 0x7F);
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x10);

    case 1:
        pEm->Routine_2 += JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
        break;

    case 2:

        *(LONG*)&pEm->Routine_0 = 0x101;
        if (Rnd() & 1)
        {
            *(LONG*)&pEm->Routine_0 = 0x201;
        }

        if (!Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x200) && pEm->L_pl < 5000 && !(G.Player.Damage_cnt & DAMAGE_CNT_HOLD) && !(Rnd() & 7))
        {
            *(LONG*)&pEm->Routine_0 = 0xB01;
        }
    }
}

#include "EM10_S0.C"
