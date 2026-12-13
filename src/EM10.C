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
#include "MATRIX.H"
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
#include "PL_WEP2.H"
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
#include "FLAG\FLAG_ANIM.H"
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
    &Em10_Init,       // EM_R0_INIT //
    &Em10_Move,       // EM_R0_MOVE //
    &Em10_Damage,     // EM_R0_DAMAGE //
    &Em10_Die,        // EM_R0_DIE //
    Spl_Scenario,     // EM_R0_SCENARIO //
    0,                // 5 //
    0,                // 6 //
    &Em10_Dead,       // EM_R0_DEAD //
    &Em10_Scenario    // 8 // EM10_R0_SCENARIO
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
    &Em10_mv00_br,    // EM10_R1_STAND //
    &Em10_mv01_br,    // EM10_R1_WALK //
    &Em10_mv02_br,    // EM10_R1_WALK2 //
    &Em10_mv03_br,    // EM10_R1_BITE //
    &Em10_mv05_br,    // 4 //
    &Em10_mv06_br,    // EM10_R1_DOWN //
    &Em10_mv08_br,    // EM10_R1_BITE_KILL //
    &Em10_mv07_br,    // EM10_R1_DORMANT //
    &Em10_mv0a_br,    // EM10_R1_FEED //
    &Em10_mv0b_br,    // EM10_R1_SHOVED //
    &Em10_mv0c_br,    // EM10_R1_BANG //
    &Em10_mv0d_br,    // EM10_R1_LUNGE_FALL //
    &Em10_mv0e_br,    // EM10_R1_APPROACH //
    &Em10_mv0f_br,    // EM10_R1_REINIT //
    &Em10_mv10_br,    // EM10_R1_HEAD_SPRAY //
    &Em10_mv11_br     // EM10_R1_SCE_WAIT //
};
static CODE_PTR Em10_mv_type00[16] =
{
    &Em10_mv00,    // EM10_R1_STAND //
    &Em10_mv01,    // EM10_R1_WALK //
    &Em10_mv02,    // EM10_R1_WALK2 //
    &Em10_mv03,    // EM10_R1_BITE //
    &Em10_mv05,    // 4 //
    &Em10_mv06,    // EM10_R1_DOWN //
    &Em10_mv08,    // EM10_R1_BITE_KILL //
    &Em10_mv07,    // EM10_R1_DORMANT //
    &Em10_mv0a,    // EM10_R1_FEED //
    &Em10_mv0b,    // EM10_R1_SHOVED //
    &Em10_mv0c,    // EM10_R1_BANG //
    &Em10_mv0d,    // EM10_R1_LUNGE_FALL //
    &Em10_mv0e,    // EM10_R1_APPROACH //
    &Em10_mv0f,    // EM10_R1_REINIT //
    &Em10_mv10,    // EM10_R1_HEAD_SPRAY //
    &Em10_mv11     // EM10_R1_SCE_WAIT //
};

// Em10_Move_type01: branch checks and steps of the crawler, by Routine_1
static CODE_PTR Em10_mv_br_type01[3] =
{
    &Em10_mv04_br,    // EM10_R1_CRAWL_MOVE //
    &Em10_mv03_br,    // EM10_R1_CRAWL_BITE //
    &Em10_mv09_br     // EM10_R1_CRAWL_LIE //
};
static CODE_PTR Em10_mv_type01[3] =
{
    &Em10_mv04,    // EM10_R1_CRAWL_MOVE //
    &Em10_mv03,    // EM10_R1_CRAWL_BITE //
    &Em10_mv09     // EM10_R1_CRAWL_LIE //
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

// Em10_Damage: by [Routine_1 - ITEM_01][Damage_no]
static CODE_PTR Em10_dm[18][9] =
{
    { &Em10_dm00, &Em10_dm00, 0, &Em10_dm00, &Em10_dm00, 0, &Em10_dm00, &Em10_dm00, 0 },    // ITEM_01 //
    { &Em10_dm00, &Em10_dm00, 0, &Em10_dm00, &Em10_dm00, 0, &Em10_dm00, &Em10_dm00, 0 },    // ITEM_02 //
    { &Em10_dm00, &Em10_dm00, 0, &Em10_dm00, &Em10_dm00, 0, &Em10_dm00, &Em10_dm00, 0 },    // ITEM_03 //
    { &Em10_dm00, &Em10_dm00, 0, &Em10_dm00, &Em10_dm00, 0, &Em10_dm00, &Em10_dm00, 0 },    // ITEM_04 //
    { 0, 0, 0, 0, 0, 0, 0, 0, 0 },                                                          // ITEM_05 //
    { 0, 0, 0, 0, 0, 0, 0, 0, 0 },                                                          // ITEM_06 //
    { &Em10_dm05, &Em10_dm02, 0, &Em10_dm05, &Em10_dm01, 0, &Em10_dm05, &Em10_dm00, 0 },    // ITEM_07 //
    { &Em10_dm05, &Em10_dm02, 0, &Em10_dm05, &Em10_dm01, 0, &Em10_dm05, &Em10_dm01, 0 },    // ITEM_08 //
    { &Em10_dm05, &Em10_dm01, &Em10_dm01, &Em10_dm00, &Em10_dm00, &Em10_dm00, &Em10_dm00, &Em10_dm00, &Em10_dm00 },    // ITEM_09 //
    { &Em10_dm01, &Em10_dm01, &Em10_dm01, &Em10_dm00, &Em10_dm00, &Em10_dm00, &Em10_dm00, &Em10_dm00, &Em10_dm00 },    // ITEM_10 //
    { &Em10_dm01, &Em10_dm01, &Em10_dm01, &Em10_dm00, &Em10_dm00, &Em10_dm00, &Em10_dm00, &Em10_dm00, &Em10_dm00 },    // ITEM_11 //
    { &Em10_dm05, &Em10_dm04, 0, &Em10_dm05, &Em10_dm04, 0, &Em10_dm05, &Em10_dm04, 0 },    // ITEM_12 //
    { &Em10_dm00, &Em10_dm00, 0, &Em10_dm00, &Em10_dm00, 0, &Em10_dm00, &Em10_dm00, 0 },    // ITEM_13 //
    { &Em10_dm00, &Em10_dm00, 0, &Em10_dm00, &Em10_dm00, 0, &Em10_dm00, &Em10_dm00, 0 },    // ITEM_14 //
    { &Em10_dm08, &Em10_dm08, 0, &Em10_dm08, &Em10_dm08, 0, &Em10_dm08, &Em10_dm08, 0 },    // ITEM_15 //
    { &Em10_dm00, &Em10_dm00, 0, &Em10_dm00, &Em10_dm00, 0, &Em10_dm00, &Em10_dm00, 0 },    // ITEM_16 //
    { 0, 0, 0, 0, 0, 0, 0, 0, 0 },                                                          // ITEM_17 //
    { &Em10_dm08, &Em10_dm08, 0, &Em10_dm08, &Em10_dm08, 0, &Em10_dm08, &Em10_dm08, 0 }     // ITEM_18 //
};

// Em10_Damage, crawlers: by Routine_1 - ITEM_01
static CODE_PTR Em10_haidm[18] =
{
    &Em10_dm06,    // ITEM_01 //
    &Em10_dm06,    // ITEM_02 //
    &Em10_dm06,    // ITEM_03 //
    &Em10_dm06,    // ITEM_04 //
    &Em10_dm06,    // ITEM_05 //
    &Em10_dm06,    // ITEM_06 //
    &Em10_dm06,    // ITEM_07 //
    &Em10_dm06,    // ITEM_08 //
    &Em10_dm06,    // ITEM_09 //
    &Em10_dm06,    // ITEM_10 //
    &Em10_dm06,    // ITEM_11 //
    &Em10_dm06,    // ITEM_12 //
    &Em10_dm06,    // ITEM_13 //
    &Em10_dm06,    // ITEM_14 //
    &Em10_dm06,    // ITEM_15 //
    &Em10_dm06,    // ITEM_16 //
    &Em10_dm06,    // ITEM_17 //
    &Em10_dm06     // ITEM_18 //
};

// Dm_cnt decrement of Em10_dm00, by Routine_1 - ITEM_01
static UCHAR Em10_dm00_usonum[17] =
{
    9,     // ITEM_01 //
    15,    // ITEM_02 //
    15,    // ITEM_03 //
    35,    // ITEM_04 //
    0,     // ITEM_05 //
    0,     // ITEM_06 //
    0,     // ITEM_07 //
    0,     // ITEM_08 //
    0,     // ITEM_09 //
    0,     // ITEM_10 //
    0,     // ITEM_11 //
    0,     // ITEM_12 //
    20,    // ITEM_13 //
    0,     // ITEM_14 //
    0,     // ITEM_15 //
    0,     // ITEM_16 //
    0      // ITEM_17 //
};

// Em10_Die: by [Routine_1 - ITEM_01][Damage_no]
static CODE_PTR Em10_die[18][9] =
{
    { &Em10_die00, &Em10_die00, 0, &Em10_die00, &Em10_die00, 0, &Em10_die00, &Em10_die00, 0 },    // ITEM_01 //
    { &Em10_die00, &Em10_die00, 0, &Em10_die00, &Em10_die00, 0, &Em10_die00, &Em10_die00, 0 },    // ITEM_02 //
    { &Em10_die00, &Em10_die00, 0, &Em10_die00, &Em10_die00, 0, &Em10_die00, &Em10_die00, 0 },    // ITEM_03 //
    { &Em10_die00, &Em10_die00, 0, &Em10_die00, &Em10_die00, 0, &Em10_die00, &Em10_die00, 0 },    // ITEM_04 //
    { &Em10_dm05, &Em10_die03, 0, &Em10_dm05, &Em10_die03, 0, &Em10_dm05, &Em10_die03, 0 },        // ITEM_05 //
    { &Em10_dm05, &Em10_die03, 0, &Em10_dm05, &Em10_die03, 0, &Em10_dm05, &Em10_die03, 0 },        // ITEM_06 //
    { &Em10_dm05, &Em10_dm02, 0, &Em10_dm05, &Em10_die00, 0, &Em10_dm05, &Em10_die00, 0 },         // ITEM_07 //
    { &Em10_dm05, &Em10_die02, 0, &Em10_dm05, &Em10_die04, 0, &Em10_dm05, &Em10_die00, 0 },        // ITEM_08 //
    { &Em10_dm05, &Em10_die02, &Em10_die02, &Em10_die00, &Em10_die00, &Em10_die00, &Em10_die00, &Em10_die00, &Em10_die00 },    // ITEM_09 //
    { &Em10_die00, &Em10_die00, &Em10_die00, &Em10_die00, &Em10_die00, &Em10_die00, &Em10_die00, &Em10_die00, &Em10_die00 },    // ITEM_10 //
    { &Em10_die00, &Em10_die00, &Em10_die00, &Em10_die00, &Em10_die00, &Em10_die00, &Em10_die00, &Em10_die00, &Em10_die00 },    // ITEM_11 //
    { &Em10_die00, &Em10_die04, 0, &Em10_die00, &Em10_die04, 0, &Em10_die00, &Em10_die04, 0 },     // ITEM_12 //
    { &Em10_die00, &Em10_die00, 0, &Em10_die00, &Em10_die00, 0, &Em10_die00, &Em10_die00, 0 },     // ITEM_13 //
    { &Em10_die00, &Em10_die00, 0, &Em10_die00, &Em10_die00, 0, &Em10_die00, &Em10_die00, 0 },     // ITEM_14 //
    { &Em10_die00, &Em10_die00, 0, &Em10_die00, &Em10_die00, 0, &Em10_die00, &Em10_die00, 0 },     // ITEM_15 //
    { &Em10_die00, &Em10_die00, 0, &Em10_die00, &Em10_die00, 0, &Em10_die00, &Em10_die00, 0 },     // ITEM_16 //
    { &Em10_dm05, &Em10_die02, 0, &Em10_dm05, &Em10_die04, 0, &Em10_dm05, &Em10_die00, 0 },        // ITEM_17 //
    { &Em10_die00, &Em10_die00, 0, &Em10_die00, &Em10_die00, 0, &Em10_die00, &Em10_die00, 0 }      // ITEM_18 //
};

// Em10_Die, crawlers: by Routine_1 - ITEM_01
static CODE_PTR Em10_haidie[18] =
{
    &Em10_die01,    // ITEM_01 //
    &Em10_die01,    // ITEM_02 //
    &Em10_die01,    // ITEM_03 //
    &Em10_die01,    // ITEM_04 //
    &Em10_die01,    // ITEM_05 //
    &Em10_die01,    // ITEM_06 //
    &Em10_die01,    // ITEM_07 //
    &Em10_die01,    // ITEM_08 //
    &Em10_die01,    // ITEM_09 //
    &Em10_die01,    // ITEM_10 //
    &Em10_die01,    // ITEM_11 //
    &Em10_die01,    // ITEM_12 //
    &Em10_die01,    // ITEM_13 //
    &Em10_die01,    // ITEM_14 //
    &Em10_die01,    // ITEM_15 //
    &Em10_die01,    // ITEM_16 //
    &Em10_die01,    // ITEM_17 //
    &Em10_die01     // ITEM_18 //
};

// Em10_Scenario: by Routine_1
static CODE_PTR Em10_sce[5] =
{
    &Em10_sce00,    // EM10_SCE_HOLD //
    &Em10_sce01,    // EM10_SCE_WALK_DEST //
    &Em10_sce02,    // EM10_SCE_LUNGE //
    &Em10_sce03,    // EM10_SCE_FEED //
    &Em10_sce04     // EM10_SCE_HEAD_BURST //
};

// PLDAMEGE_EM: by Routine_1
static CODE_PTR Pldamage_Em10_tbl[4] =
{
    &Em10_pldm00,    // EM10_PLDM_STAND //
    &Em10_pldm00,    // EM10_PLDM_STAND + 1 //
    &Em10_pldm02,    // EM10_PLDM_CRAWL //
    &Em10_pldm02     // EM10_PLDM_CRAWL + 1 //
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
        if (SplRank(pEm) == L_SPL_RANK1)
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
        if ((pEm->Type & TYPE_ZON_CRAWL) || (EF(pEm)->Etc_flg & EM10_EF_DOWN))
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

            if (MoveFlag(pEm, SEQ_EM_SE_MASK) == SEQ_EM_SE_REQ(0))
            {
                Em10_water(pEm);
            }

            if (MoveFlag(pEm, SEQ_EM_SE_MASK) == SEQ_EM_SE_REQ(4))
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
        EM10_MOT_WALK_A,    // 0 //
        EM10_MOT_WALK_B,    // 1 //
        EM10_MOT_WALK_A,    // 2 //
        EM10_MOT_WALK_B,    // 3 //
        EM10_MOT_WALK_A,    // 4 //
        EM10_MOT_WALK_B,    // 5 //
        EM10_MOT_WALK_B,    // 6 //
        EM10_MOT_WALK_A     // 7 //
    };

    *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_STAND, RNO_INIT);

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
    PartsNeck(pP_ptr)->N_rot_y = 0;
    PartsNeck(pP_ptr)->N_rot_z = 0;
    PartsNeck(pP_ptr)->Add_dir_y = 0x60;
    PartsNeck(pP_ptr)->Add_dir_z = 0x60;
    PartsNeck(pP_ptr)->L_rot_y = ANGLE_45;
    PartsNeck(pP_ptr)->L_rot_z = 0x138;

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
    if ((pEm->Type & EM_TYPE_MOVE_MASK) == (TYPE_ZON_AO & EM_TYPE_MOVE_MASK))
    {
        SetMove(pEm, 22, 0, 0);
        *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_DORMANT, RNO_INIT);
        EF(pEm)->Etc_flg |= EM10_EF_POSE_B;
    }

    if ((pEm->Type & EM_TYPE_MOVE_MASK) == (TYPE_ZON_UTU & EM_TYPE_MOVE_MASK))
    {
        SetMove(pEm, 23, 0, 0);
        *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_DORMANT, RNO_INIT);
    }

    if ((pEm->Type & EM_TYPE_MOVE_MASK) == (TYPE_ZON_AODIE & EM_TYPE_MOVE_MASK))
    {
        SetMove(pEm, 22, 0, 0);
        *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_DORMANT, RNO_INIT);
        EF(pEm)->Etc_flg |= EM10_EF_POSE_B;
        pEm->Type = TYPE_ZON_AO;
        pEm->Life = -1;
        pEm->pSin_parts_ptr[8].Be_flg |= PARTS_BE_NO_DRAW;
    }

    if ((pEm->Type & EM_TYPE_MOVE_MASK) == (TYPE_ZON_UTUDIE & EM_TYPE_MOVE_MASK))
    {
        SetMove(pEm, 23, 0, 0);
        *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_DORMANT, RNO_INIT);
        pEm->Type = TYPE_ZON_UTU;
        pEm->Life = -1;
        pEm->pSin_parts_ptr[8].Be_flg |= PARTS_BE_NO_DRAW;
    }

    if ((pEm->Type & EM_TYPE_MOVE_MASK) == TYPE_ZON_WALK)
    {
        *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_WALK, RNO_INIT);
    }

    if ((pEm->Type & EM_TYPE_MOVE_MASK) == TYPE_ZON_EAT)
    {
        SetMove(pEm, 18, 0, 0);
        *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_FEED, RNO_INIT);
    }

    if (pEm->Type & TYPE_ZON_CRAWL)
    {
        SetMove(pEm, 23, 0, 0);
        pEm->Type |= EM_TYPE_LOW_PRIO_FLG;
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

    if ((pEm->Type & EM_TYPE_MOVE_MASK) == TYPE_ZON_CRAWL_LIE)
    {
        *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_CRAWL_LIE, RNO_INIT);
    }

    if ((pEm->Type & EM_TYPE_MOVE_MASK) == TYPE_ZON_CRAWL_MOVE)
    {
        *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_CRAWL_MOVE, RNO_INIT);
    }

    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);

    if ((pEm->Type & EM_TYPE_MOVE_MASK) == TYPE_ZON_SCE_WAIT)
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
        *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_SCE_WAIT, RNO_INIT);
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
    Em10_Move_type[pEm->Type & EM_TYPE_MOVE_MASK](pEm, Kan, Seq);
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
    Dir0 = Goto00_ck(pEm, pPl->Pos_x, pPl->Pos_z, ANGLE_90);
    Dir1 = Goto00_ck(pEm, pPl->Pos_x, pPl->Pos_z, 800);

    if (LL < 5000 && !Dir0 && (pEm->Status_flg & STATUS_FLG_ROOT_CK))
    {
        *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_WALK, RNO_INIT);
    }

    if (LL < 3000 && Dir1 && (G.Room_player_flg & (ROOM_PF_STATE_A | ROOM_PF_LOUD_STEP | ROOM_PF_WEAPON_B)) && (pEm->Status_flg & STATUS_FLG_ROOT_CK) && !(Rnd() & 1))
    {
        *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_APPROACH, RNO_INIT);
    }

    if (LL < 2000 && Dir0 && (pEm->Status_flg & STATUS_FLG_ROOT_CK) && (G.Room_player_flg & (ROOM_PF_STATE_A | ROOM_PF_STATE_B | ROOM_PF_LOUD_STEP | ROOM_PF_WEAPON_B)) && (Rnd() & 1))
    {
        *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_APPROACH, RNO_INIT);
    }
}

static VOID Em10_mv00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, 0, Rnd() & 0x1F, 15);
        pEm->Routine_2 = EM10_STAND_IDLE;

        pEm->Timer0 = Rnd() + 150;

        pEm->Timer1 = Rnd() + 300;

    case EM10_STAND_IDLE:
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
            pEm->Routine_2 = EM10_STAND_WALK_START;
        }

        if (!pEm->Timer0 && pEm->L_pl < 7500 && (pEm->Status_flg & STATUS_FLG_ROOT_CK))
        {
            *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_WALK, RNO_INIT);
        }

        if (pEm->Timer0)
        {
            pEm->Timer0--;
        }

        break;

    case EM10_STAND_WALK_START:
        SetMove(pEm, EF(pEm)->Walk_no, 0, 15);
        pEm->Routine_2 = EM10_STAND_WALK;
        pEm->Timer0 = Rnd() + 150;

        EF(pEm)->Rnd_area = Rnd_area();    // unused by Root_ck, see EM_MAIN
        EF(pEm)->Etc_flg |= EM10_EF_ROAM;

    case EM10_STAND_WALK:
        Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x10);
        Spd_get(pEm, (ULONG)pEm->pKan_t_ptr, (ULONG)pEm->pSeq_t_ptr, JOINT_FWD);
        JointMove(pEm, (ULONG)pEm->pKan_t_ptr, (ULONG)pEm->pSeq_t_ptr, JOINT_FWD, 0x100);

        Add_speedXZ(pEm, 0);

        pEm->Timer0--;
        if (!pEm->Timer0)
        {
            pEm->Routine_2 = RNO_INIT;
            EF(pEm)->Etc_flg &= ~EM10_EF_ROAM;
        }

        if (pEm->L_pl < 3000)
        {
            *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_WALK, RNO_INIT);
            EF(pEm)->Etc_flg &= ~EM10_EF_ROAM;
        }

        if (pEm->L_pl < 7500 && (pEm->Status_flg & STATUS_FLG_ROOT_CK))
        {
            *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_WALK, RNO_INIT);
            EF(pEm)->Etc_flg &= ~EM10_EF_ROAM;
        }
    }
}

static VOID Em10_seq_sound(ENEMY_WORK* pEm)
{
    if (MoveFlag(pEm, SEQ_EM_SE) && MoveEmSeNo(pEm) < 2)
    {
        Snd_se_enem(MoveEmSeNo(pEm), pEm);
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
    Dir0 = Goto00_ck(pEm, pPl->Pos_x, pPl->Pos_z, ANGLE_90);
    Dir1 = Goto00_ck(pEm, pPl->Pos_x, pPl->Pos_z, ANGLE_45);
    Goto00_ck(pEm, pPl->Pos_x, pPl->Pos_z, 0x514);

    // the two Em10_mv10 triggers are held off by Ude_lock
    if (!EF(pEm)->Ude_lock)
    {
        if (SplRank(pEm) && SplDist(pEm) < 2000 && !Goto01_ck(pEm, pEm->Dir_spl, 0x100))
        {
            *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_HEAD_SPRAY, RNO_INIT);
            return;
        }

        if (!EF(pEm)->Ude_lock && !Dir1 && LL < 2000 && pEm->nFloor != pPl->nFloor && !pPl->Damage_cnt)
        {
            *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_HEAD_SPRAY, RNO_INIT);
        }
    }

    if ((pEm->Sce_free0 & EM10_SCE0_BANG_MASK) && (pEm->Sca_info & SCA_HIT_SOLID))
    {
        *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_BANG, RNO_INIT);
    }

    if (LL < 3500 && Dir0 && (G.Room_player_flg & (ROOM_PF_STATE_A | ROOM_PF_LOUD_STEP | ROOM_PF_WEAPON_B)) && !(Rnd() & 3))
    {
        *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_APPROACH, RNO_INIT);
    }

    if (LL < 2500 && Dir0 && (G.Room_player_flg & (ROOM_PF_STATE_A | ROOM_PF_STATE_B | ROOM_PF_LOUD_STEP | ROOM_PF_WEAPON_B)) && !(Rnd() & 1))
    {
        *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_APPROACH, RNO_INIT);
    }

    if (pPl->Id != PLD_0F)
    {
        if (LL < 1200 && !(pPl->Damage_cnt & DAMAGE_CNT_HOLD) && pEm->nFloor == pPl->nFloor)
        {
            if (!(EF(pEm)->Etc_flg & EM10_EF_ARM_L))
            {
                if (!Dir_pos_ck((VECTOR*)&pEm->Pos_x, (VECTOR*)&pPl->Pos_x, pEm->Cdir_y + 0x100, 0x100))
                {
                    *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_BITE, RNO_INIT);
                    pPl->Damage_cnt |= DAMAGE_CNT_HOLD;
                }
            }

            if (!(EF(pEm)->Etc_flg & EM10_EF_ARM_R))
            {
                if (!Dir_pos_ck((VECTOR*)&pEm->Pos_x, (VECTOR*)&pPl->Pos_x, pEm->Cdir_y - 0x100, 0x100))
                {
                    *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_BITE, RNO_INIT);
                    pPl->Damage_cnt |= DAMAGE_CNT_HOLD;
                }
            }
        }
    }
    else
    {
        if (!EF(pEm)->Ude_lock && !Dir1 && LL < 2000 && !pPl->Damage_cnt)
        {
            *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_HEAD_SPRAY, RNO_INIT);
        }
    }

    // player down at Life -0x8000 ahead: feeds, starting at EM10_FEED_SIT_START
    if (pPl->Life == -0x8000 && !Dir1 && LL < 1000)
    {
        *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_FEED, EM10_FEED_SIT_START);
        pEm->Type |= EM_TYPE_SCE_FLG;
    }
}

static VOID Em10_mv01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register SHORT Dir;    // Goto00 turn step

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, EF(pEm)->Walk_no, 0, 15);
        pEm->Routine_2 = EM10_WALK_LOOP;

        pEm->Timer3 = (Rnd() & 0xF) << 1;
        pEm->Timer0 = (Em10_walk_rnd[pEm->Timer3] & 0x7FFF) + Rnd();

        pEm->Timer2 = (Rnd() & 0x1F) + 30;

        Spd_get(pEm, (ULONG)pEm->pKan_t_ptr, (ULONG)pEm->pSeq_t_ptr, JOINT_FWD);
        pEm->Move_cnt = Rnd() & 0x1F;
        Spd_get(pEm, (ULONG)pEm->pKan_t_ptr, (ULONG)pEm->pSeq_t_ptr, JOINT_FWD);

        pEm->Timer1 = (Rnd() >> 3) + 100;

    case EM10_WALK_LOOP:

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
                *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_WALK2, RNO_INIT);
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
                    *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_DIE, ITEM_10, RNO_INIT);
                    if (EF(pEm)->Etc_flg & EM10_EF_RYUDM)
                    {
                        *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_DIE, ITEM_11, RNO_INIT);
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

        if (pEm->L_pl < 2000 && !Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, ANGLE_45) && !(G.Player.Damage_cnt & DAMAGE_CNT_HOLD))
        {
            *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_WALK2, RNO_INIT);
        }

        if ((G.Room_player_flg & ROOM_PF_LOUD_STEP) && pEm->L_pl < 2500 && !Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x52C))
        {
            *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_WALK2, RNO_INIT);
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
    Dir0 = Goto00_ck(pEm, pPl->Pos_x, pPl->Pos_z, ANGLE_90);
    Dir1 = Goto00_ck(pEm, pPl->Pos_x, pPl->Pos_z, ANGLE_45);
    Goto00_ck(pEm, pPl->Pos_x, pPl->Pos_z, 0x514);

    if (!EF(pEm)->Ude_lock)
    {
        if (SplRank(pEm) && SplDist(pEm) < 2000 && !Goto01_ck(pEm, pEm->Dir_spl, 0x100))
        {
            *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_HEAD_SPRAY, RNO_INIT);
            return;
        }

        if (!EF(pEm)->Ude_lock && !Dir1 && LL < 2000 && pEm->nFloor != pPl->nFloor && !pPl->Damage_cnt)
        {
            *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_HEAD_SPRAY, RNO_INIT);
        }
    }

    if ((pEm->Sce_free0 & EM10_SCE0_BANG_MASK) && (pEm->Sca_info & SCA_HIT_SOLID))
    {
        *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_BANG, RNO_INIT);
    }

    if (LL < 3000 && Dir0 && (G.Room_player_flg & (ROOM_PF_STATE_A | ROOM_PF_STATE_B | ROOM_PF_LOUD_STEP | ROOM_PF_WEAPON_B)) && !(Rnd() & 1))
    {
        *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_APPROACH, RNO_INIT);
    }

    if (pPl->Id != PLD_0F)
    {
        if (LL < 1200 && !(pPl->Damage_cnt & DAMAGE_CNT_HOLD) && pEm->nFloor == pPl->nFloor)
        {
            if (!(EF(pEm)->Etc_flg & EM10_EF_ARM_L))
            {
                if (!Dir_pos_ck((VECTOR*)&pEm->Pos_x, (VECTOR*)&pPl->Pos_x, pEm->Cdir_y + 0x100, 0x100))
                {
                    *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_BITE, RNO_INIT);
                    pPl->Damage_cnt |= DAMAGE_CNT_HOLD;
                }
            }

            if (!(EF(pEm)->Etc_flg & EM10_EF_ARM_R))
            {
                if (!Dir_pos_ck((VECTOR*)&pEm->Pos_x, (VECTOR*)&pPl->Pos_x, pEm->Cdir_y - 0x100, 0x100))
                {
                    *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_BITE, RNO_INIT);
                    pPl->Damage_cnt |= DAMAGE_CNT_HOLD;
                }
            }
        }
    }
    else
    {
        if (!EF(pEm)->Ude_lock && !Dir1 && LL < 2000 && !pPl->Damage_cnt)
        {
            *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_HEAD_SPRAY, RNO_INIT);
        }
    }

    if (pPl->Life == -0x8000 && !Dir1 && LL < 1000)
    {
        *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_FEED, EM10_FEED_SIT_START);
        pEm->Type |= EM_TYPE_SCE_FLG;
    }
}

static VOID Em10_mv02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, EF(pEm)->Walk_no + 4, 0, 15);
        pEm->Routine_2 = EM10_WALK_LOOP;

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

    case EM10_WALK_LOOP:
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
                    *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_DIE, ITEM_10, RNO_INIT);
                    if (EF(pEm)->Etc_flg & EM10_EF_RYUDM)
                    {
                        *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_DIE, ITEM_11, RNO_INIT);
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
            *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_WALK, RNO_INIT);
        }

        if ((pEm->L_pl > 5000 || Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, ANGLE_90)) && pEm->Timer0 < 120)
        {
            *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_WALK, RNO_INIT);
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
    Flg = pEm->Type & TYPE_ZON_CRAWL;
    if (pEm->Id == EMD_17 || pEm->Id == EMD_11)
    {
        Flg += 2;
    }

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, Em10_mv03_type[Flg][0], 0, 15);
        pEm->Routine_2 = EM10_BITE_GRAB;
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, ANGLE_180);

        pPl->pEnemy_ptr = (ULONG*)pEm;
        Set_base_pos(pPl, Kan, Seq, JOINT_FWD);
        *(LONG*)&pPl->Routine_0 = (Cdir_ck(pEm, pPl) << 8) | PL_R0_EM_DAMAGE;

        if (Flg & TYPE_ZON_CRAWL)
        {
            pPl->Routine_1 += EM10_PLDM_CRAWL;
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

    case EM10_BITE_GRAB:

        Null_pos_set(pEm, Kan, Seq, JOINT_FWD);

        pEm->Routine_2 += JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
        break;

    case EM10_BITE_HOLD_START:
        SetMove(pEm, Em10_mv03_type[Flg][0] + 1, 0, 0);
        pEm->Routine_2 = EM10_BITE_HOLD;
        pEm->Timer0 = 148;

    case EM10_BITE_HOLD:

        Null_pos_set(pEm, Kan, Seq, JOINT_FWD);

        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);

        pEm->Timer0 = pEm->Timer0 - 2 - Gacha_ch() * 5;
        if (pEm->Timer0 < 0)
        {
            pEm->Routine_2 = EM10_BITE_BREAK_START;

            pPl->Routine_2 = EM10_PLDM_BREAK_START;
        }

        if (pEm->Move_cnt == Em10_mv03_atck[Flg][0])
        {
            Pad_vib_set1(6, 250, 0);
            Pad_vib_set0(10, 0);
            Pad_vib_set1(4, 250, 15);
            Pad_vib_set0(4, 13);

            Snd_se_enem(3, pEm);

            Life_ck = Pl_life_down(Em10_mv03_atck[Flg][1], Flg & TYPE_ZON_CRAWL);

            if (Life_ck & 1)
            {
                pEm->Routine_2 = EM10_BITE_BREAK_START;

                pPl->Routine_2 = EM10_PLDM_BREAK_START;

                pPl->Timer2 = 1;
            }

            if (Life_ck & 2)
            {
                *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_BITE_KILL, RNO_INIT);
                *(LONG*)&G.Player.Routine_0 = (Cdir_ck(pEm, pPl) << 8) | PL_R0_EM_DIE;

                G.System_flg |= SYS_DIE_BLOOD;
            }
        }

        break;

    case EM10_BITE_BREAK_START:
        SetMove(pEm, Em10_mv03_type[Flg][0] + 2, 0, 7);
        pEm->Routine_2 = EM10_BITE_BREAK;

        pEm->Timer0 = 0;
        pEm->Timer2 = 0;
        Pad_vib_set1(4, 250, 10);

    case EM10_BITE_BREAK:
        // upright bite only, at random while neither arm flag is set: starts Em10_ude_down. Ude_flg
        // EM10_UDE_FLG_ARM set: parts 12..14 come off and EM10_EF_ARM_L is set; clear: parts 9..11 and EM10_EF_ARM_R
        if (!(EF(pEm)->Etc_flg & (EM10_EF_ARM_L | EM10_EF_ARM_R)) && pEm->Move_cnt == 3 && !(Flg & TYPE_ZON_CRAWL) && !((Rnd() >> (Rnd() & 3)) & 0xF))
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

        if (Flg & TYPE_ZON_CRAWL)
        {
            if ((!(pPl->Id & PLD_CLAIRE) && pPl->Id < PLD_0B) || pPl->Id == PLD_0C || pPl->Id == PLD_0D || pPl->Id == PLD_0B)
            {
                if (pEm->Move_cnt == 0x16)
                {
                    pP_ptr = &pEm->pSin_parts_ptr[8];
                    pP_ptr->Be_flg |= PARTS_BE_BIT1 | PARTS_BE_BOMB | PARTS_BE_KEEP_WORKM;
                    PartsBomb(pP_ptr)->V0_x = pEm->Cdir_y;
                    PartsBomb(pP_ptr)->Cnt0 = 0;
                    PartsBomb(pP_ptr)->V0_z = 0;
                    PartsBomb(pP_ptr)->V0_y = 0;
                    PartsBomb(pP_ptr)->G = 0;
                    PartsBomb(pP_ptr)->Gxz = 0;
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
                    EspCall(0x00, 0, 0, ONE, pEm->Cdir_y + (Rnd() << 2) - ANGLE_45, &pP_ptr->Workm, &Sv);
                }
            }
        }

        if (!(Flg & TYPE_ZON_CRAWL))
        {
            if (pEm->Move_cnt == 7)
            {
                pEm->Routine_2 = EM10_BITE_STAGGER_START;
            }
        }
        break;

    case EM10_BITE_CRAWL_DIE:
        *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_DEAD, RNO_INIT, RNO_INIT);
        pEm->Life = -1;
        EF(pEm)->Etc_flg &= ~EM10_EF_POSE_B;
        pEm->Be_flg &= ~(EM_BE_HIT_PART0 | EM_BE_HIT_PART1);
        pEm->Be_flg |= EM_BE_HIT_PART0;
        pEm->Damage_cnt |= DAMAGE_CNT_HOLD;

        break;

    case EM10_BITE_STAGGER_START:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        pEm->Routine_2 = EM10_BITE_STAGGER;

    case EM10_BITE_STAGGER:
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
            *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_DOWN, RNO_INIT);
            EF(pEm)->Dm_cnt = (Rnd() & 0xF) + 0x10;

            EF(pEm)->Etc_flg &= ~EM10_EF_SHOVE;

            pEm->Timer2 = 1;
            EF(pEm)->Etc_flg &= 0xFFFF;    // no effect; also below
            EF(pEm)->Etc_flg |= EM10_EF_POSE_B;
            SetMove(pEm, 2, (SCHAR)pEm->Timer2 * 10 + 10, 10);
            pEm->Routine_2 = EM10_BITE_GRAB;
            EF(pEm)->Etc_flg &= 0xFFFF;

            EF(pEm)->Etc_flg |= (EM10_EF_NECK_LOCK | EM10_EF_DOWN);
            pEm->Be_flg &= ~(EM_BE_HIT_PART0 | EM_BE_HIT_PART1);
            pEm->Be_flg |= EM_BE_HIT_PART0;
            pEm->Damage_cnt |= DAMAGE_CNT_HOLD;
            EF(pEm)->Dm_r0 = 0;
            pEm->Timer3 = 0;
            pEm->Type |= EM_TYPE_LOW_PRIO_FLG;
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

            if ((pT->Id & 0x10) && pT->Life >= 0 && !(pT->Type & TYPE_ZON_CRAWL) && !pT->Damage_cnt && !(EF(pT)->Etc_flg & EM10_EF_SHOVE) && !(pT->Type & EM_TYPE_LOW_PRIO_FLG))
            {
                *(LONG*)&pT->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_SHOVED, RNO_INIT);

                pT->Timer3 = Cdir_ck(pEm, pT);

                Snd_se_enem(4, pEm);
            }
        }

        break;

    case EM10_BITE_END:
        *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_STAND, RNO_INIT);
    }
}

static VOID Em10_mv04_br(ENEMY_WORK* pEm)
{
    register ULONG LL;           // distance to the player
    register ENEMY_WORK* pPl;    // the player
    LL = pEm->L_pl;
    pPl = (ENEMY_WORK*)&G.Player;
    Goto00_ck(pEm, pPl->Pos_x, pPl->Pos_z, ANGLE_90);  // result unused
    Goto00_ck(pEm, pPl->Pos_x, pPl->Pos_z, 0x100);
    if (LL < 1300 && !(pPl->Damage_cnt & DAMAGE_CNT_HOLD) && pEm->nFloor == pPl->nFloor)
    {
        if (!(EF(pEm)->Etc_flg & EM10_EF_ARM_L))
        {
            if (!Dir_pos_ck((VECTOR*)&pEm->Pos_x, (VECTOR*)&pPl->Pos_x, pEm->Cdir_y + 0x100, 0x100))
            {
                *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_CRAWL_BITE, RNO_INIT);
                pPl->Damage_cnt |= DAMAGE_CNT_HOLD;
            }
        }
        if (!(EF(pEm)->Etc_flg & EM10_EF_ARM_R))
        {
            if (!Dir_pos_ck((VECTOR*)&pEm->Pos_x, (VECTOR*)&pPl->Pos_x, pEm->Cdir_y - 0x100, 0x100))
            {
                *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_CRAWL_BITE, RNO_INIT);
                pPl->Damage_cnt |= DAMAGE_CNT_HOLD;
            }
        }
    }
}

static VOID Em10_mv04(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, 5, 0, 15);
        pEm->Routine_2 = EM10_CRAWL_LOOP;
        pEm->Timer0 = (Rnd() & 7) + 7;

        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        pEm->Move_cnt = Rnd() & 0xF;
        Spd_get(pEm, Kan, Seq, JOINT_FWD);

    case EM10_CRAWL_LOOP:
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
    case RNO_INIT:
        *(SCHAR*)&pEm->Timer2 = Rnd() & 1;

        EF(pEm)->Etc_flg &= ~EM10_EF_POSE_B;
        if (*(SCHAR*)&pEm->Timer2)
        {
            EF(pEm)->Etc_flg |= EM10_EF_POSE_B;
        }

        SetMove(pEm, Em10_mv06_mot[0][(SCHAR)pEm->Timer2], (SCHAR)pEm->Timer2 * 5 + 10, 15);
        pEm->Routine_2 = EM10_DOWN_FALL;

        EF(pEm)->Etc_flg |= EM10_EF_NECK_LOCK;

        EF(pEm)->Etc_flg |= EM10_EF_DOWN;

        pEm->Be_flg &= ~(EM_BE_HIT_PART0 | EM_BE_HIT_PART1);
        pEm->Be_flg |= EM_BE_HIT_PART0;

        pEm->Damage_cnt |= DAMAGE_CNT_HOLD;
        EF(pEm)->Dm_r0 = 0;

        pEm->Timer3 = 0;

        pEm->Type |= EM_TYPE_LOW_PRIO_FLG;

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

    case EM10_DOWN_FALL:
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

    case EM10_DOWN_LIE_START:
        pEm->Routine_2 = EM10_DOWN_LIE;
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

    case EM10_DOWN_LIE:
        if (!pEm->Spd_x)
        {
            pEm->Routine_2 += JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
        }

        goto wait_countdown;    // cases 4 and 5 are entered only by the switch
        {
    case EM10_DOWN_TWITCH_START:
        pEm->Timer0 = (Rnd() & 0xF) + 3;
        pEm->Routine_2 = EM10_DOWN_TWITCH;

    case EM10_DOWN_TWITCH:
        if ((USHORT)pEm->Timer0-- == 0)
        {
            pEm->Routine_2 = EM10_DOWN_LIE;
        }
        }
        wait_countdown: switch (0) default: ;    // countdown of cases 3 to 5; the empty switch is needed for matching
        if ((USHORT)pEm->Timer1-- == 0)
        {
            pEm->Routine_2 = EM10_DOWN_GETUP_START;

            break;
        }
        break;
    case EM10_DOWN_GETUP_START:
        SetMove(pEm, Em10_mv06_mot[2][(SCHAR)pEm->Timer2], 0, 15);
        pEm->Routine_2 = EM10_DOWN_GETUP;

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

    case EM10_DOWN_GETUP:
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
            pEm->Routine_2 = EM10_DOWN_END;
            EF(pEm)->Etc_flg &= ~EM10_EF_DOWN;
        }

        if (pEm->Move_cnt == 0x37)
        {
            pEm->Be_flg |= (EM_BE_HIT_PART0 | EM_BE_HIT_PART1);
        }

        break;

    case EM10_DOWN_END:
        pEm->Damage_cnt &= ~DAMAGE_CNT_HOLD;
        *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_WALK, RNO_INIT);

        pEm->Be_flg |= (EM_BE_HIT_PART0 | EM_BE_HIT_PART1);

        pEm->Type &= (USHORT)~EM_TYPE_LOW_PRIO_FLG;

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
    case RNO_INIT:
        SetMove(pEm, 23, 0, 0);
        if (EF(pEm)->Etc_flg & EM10_EF_POSE_B)
        {
            SetMove(pEm, 22, 0, 0);
        }

        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);

        pEm->Routine_2 = EM10_DORMANT_LIE;

        pEm->Damage_cnt |= DAMAGE_CNT_HOLD;

        pEm->Neck_flg |= NECK_FLG_DISABLE;

    case EM10_DORMANT_LIE:
        if (!(pEm->Type & EM_TYPE_SCE_FLG))
        {
            pEm->Routine_2 = EM10_DORMANT_GETUP_START;
        }

        break;

    case EM10_DORMANT_GETUP_START:
        SetMove(pEm, 8, Rnd() & 0xF, 15);
        if (EF(pEm)->Etc_flg & EM10_EF_POSE_B)
        {
            SetMove(pEm, 9, Rnd() & 0xF, 15);
        }

        pEm->Routine_2 = EM10_DORMANT_GETUP;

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

    case EM10_DORMANT_GETUP:
        pEm->Routine_2 += JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
        break;

    case EM10_DORMANT_END:
        pEm->Damage_cnt &= ~DAMAGE_CNT_HOLD;
        *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_WALK, RNO_INIT);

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
    case RNO_INIT:
        SetMove(pEm, 24, 0, 15);
        pEm->Routine_2 = EM10_KILL_PLAY;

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

    case EM10_KILL_PLAY:
        Null_pos_set(pEm, Kan, Seq, JOINT_FWD);

        pEm->Routine_2 += JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
        break;

    case EM10_KILL_END:
        *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_FEED, RNO_INIT);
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
    Dir0 = Goto00_ck(pEm, pPl->Pos_x, pPl->Pos_z, ANGLE_90);
    Dir1 = Goto00_ck(pEm, pPl->Pos_x, pPl->Pos_z, ANGLE_45);
    if (!Dir1 && LL < 1300 && !(pPl->Damage_cnt & DAMAGE_CNT_HOLD) && (pEm->Status_flg & STATUS_FLG_ROOT_CK) && pEm->nFloor == pPl->nFloor)
    {
        *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_CRAWL_BITE, RNO_INIT);
        pPl->Damage_cnt |= DAMAGE_CNT_HOLD;
    }
}

static VOID Em10_mv09(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;    // unused

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        pEm->Routine_2 = EM10_LIE_HOLD;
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
    case RNO_INIT:
        pEm->Routine_2 = EM10_FEED_LOOP;
        SetMove(pEm, Em10_mv0a_mot[Rnd() & 7], 0, 7);

        pEm->Damage_cnt |= DAMAGE_CNT_HOLD;

    case EM10_FEED_LOOP:
        pEm->Routine_2 += JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);

        if (!pEm->Hokan_flg)
        {
            Foot_set_pl(pEm, 0, 1);
        }

        if (MoveFlag(pEm, EM10_SEQ_HEAD_ESP))
        {
            pP_ptr = &pEm->pSin_parts_ptr[8];
            Sv.vx = 200;
            Sv.vy = 0;
            Sv.vz = 0;
            EspCall(0x00, 0, 0, 0x13D0, Rnd() << 4, &pP_ptr->Workm, &Sv);
        }

        if (!(pEm->Type & EM_TYPE_SCE_FLG))
        {
            pEm->Routine_2 = EM10_FEED_GETUP_START;
        }

        break;

    case EM10_FEED_NEXT:
        SetMove(pEm, Em10_mv0a_mot[Rnd() & 7], 3, 0);
        pEm->Routine_2 = EM10_FEED_LOOP;
        break;

    case EM10_FEED_GETUP_START:
        pEm->Routine_2 = EM10_FEED_GETUP;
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

    case EM10_FEED_GETUP:
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100))
        {
            EF(pEm)->Etc_flg &= ~EM10_EF_GETUP;
            pEm->Routine_2 = EM10_FEED_GETUP_END;
        }

        break;

    case EM10_FEED_GETUP_END:
        pEm->Damage_cnt &= ~DAMAGE_CNT_HOLD;
        *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_WALK, RNO_INIT);
        EF(pEm)->Etc_flg &= ~EM10_EF_GETUP;

        break;

    case EM10_FEED_SIT_START:
        pEm->Routine_2 = EM10_FEED_SIT;
        SetMove(pEm, 21, Rnd() & 7, 15);

    case EM10_FEED_SIT:
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x10);
        pEm->Routine_2 += JointMove(pEm, Kan, Seq, JOINT_REV, 0x100);
        break;

    case EM10_FEED_SIT_END:
        pEm->Routine_2 = RNO_INIT;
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
    case RNO_INIT:
        *(SCHAR*)&pEm->Timer2 = Rnd() & 1;
        SetMove(pEm, Em10_mv0b_mot[pEm->Timer3][(SCHAR)pEm->Timer2], Rnd() & 3, 0);
        if (pEm->Timer3 && *(SCHAR*)&pEm->Timer2)
        {
            pEm->Move_cnt = (Rnd() & 3) + 0x14;
        }

        pEm->Routine_2 = EM10_SHOVE_SLIDE;

        pEm->Spd_x = 400;
        pEm->Spd_z = 0;

        pEm->Timer0 = pEm->Timer3 * ANGLE_180;

        EF(pEm)->Etc_flg &= ~EM10_EF_GETUP;
        EF(pEm)->Etc_flg |= EM10_EF_SHOVE;

        pEm->Timer1 = 0;

        if (!EF(pEm)->Dam_s && (Rnd() & 1))
        {
            Snd_se_enem(12, pEm);
            EF(pEm)->Dam_s = 150;
        }

    case EM10_SHOVE_SLIDE:
        Add_speedXZ(pEm, pEm->Timer0);

        pEm->Spd_x -= 30;
        if (pEm->Spd_x < 0)
        {
            pEm->Spd_x = 0;
            pEm->Timer1++;
        }

        if (pEm->Timer1 == 1 && ((Rnd() >> (Rnd() & 3)) & 7))
        {
            *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_DOWN, RNO_INIT);
            EF(pEm)->Dm_cnt = (Rnd() & 0xF) + 0x10;

            EF(pEm)->Etc_flg &= ~EM10_EF_SHOVE;

            *(SCHAR*)&pEm->Timer2 = pEm->Timer3;

            EF(pEm)->Etc_flg &= ~EM10_EF_POSE_B;
            if (*(SCHAR*)&pEm->Timer2)
            {
                EF(pEm)->Etc_flg |= EM10_EF_POSE_B;
            }
            SetMove(pEm, Em10_mv06_mot[0][(SCHAR)pEm->Timer2], (SCHAR)pEm->Timer2 * 5 + 10, 15);
            pEm->Routine_2 = EM10_SHOVE_SLIDE;

            EF(pEm)->Etc_flg |= EM10_EF_NECK_LOCK;

            EF(pEm)->Etc_flg |= EM10_EF_DOWN;

            pEm->Be_flg &= ~(EM_BE_HIT_PART0 | EM_BE_HIT_PART1);
            pEm->Be_flg |= EM_BE_HIT_PART0;

            pEm->Damage_cnt |= DAMAGE_CNT_HOLD;
            EF(pEm)->Dm_r0 = 0;

            pEm->Timer3 = 0;

            pEm->Type |= EM_TYPE_LOW_PRIO_FLG;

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

    case EM10_SHOVE_END:
        *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_WALK, RNO_INIT);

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

    pEm->Sce_free1 |= EM10_SCE1_BANGING;

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, EF(pEm)->Walk_no, Rnd() & 3, 15);
        pEm->Routine_2 = EM10_BANG_TURN;

        pEm->Timer2 = 0;
        if (pEm->Sce_free0 & EM10_SCE0_BANG_ALT)
        {
            pEm->Timer2 = (Rnd() & 1) + 1;
        }

    case EM10_BANG_TURN:
        JointMove(pEm, (ULONG)pEm->pKan_t_ptr, (ULONG)pEm->pSeq_t_ptr, JOINT_FWD, 0x100);

        Dir = Goto01_ck(pEm, pEm->Sce_free0 & EM10_SCE0_BANG_DIR_MASK, 0x20);
        pEm->Cdir_y += Dir;
        if (!Dir)
        {
            pEm->Routine_2 = EM10_BANG_MOTION_START;
        }

        break;

    case EM10_BANG_MOTION_START:
        SetMove(pEm, Em10_mv0c_mot[(SCHAR)pEm->Timer2] + (Rnd() & 1), Rnd() & 7, 15);
        pEm->Routine_2 = EM10_BANG_MOTION;
        pEm->Timer0 = (Rnd() & 0x7F) + 60;

    case EM10_BANG_MOTION:
        if (JointMove(pEm, (ULONG)pEm->pRoom_kan_t_ptr, (ULONG)pEm->pRoom_seq_t_ptr, JOINT_FWD, 0x100))
        {
            SetMove(pEm, Em10_mv0c_mot[(SCHAR)pEm->Timer2] + (Rnd() & 1), Rnd() & 7, 15);
        }

        pEm->Sce_free1 &= ~EM10_SCE1_IMPACT;
        if (MoveFlag(pEm, EM10_SEQ_HEAD_ESP))
        {
            pEm->Sce_free1 |= EM10_SCE1_IMPACT;
        }

        if ((USHORT)pEm->Timer0-- == 0)
        {
            pEm->Routine_2 = EM10_BANG_END;
        }

        break;

    case EM10_BANG_END:
        *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_WALK, RNO_INIT);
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
    case RNO_INIT:
        SetMove(pEm, 10, 0, 15);
        pEm->Routine_2 = EM10_LUNGE_FALL;
        Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x80);

        pEm->Timer0 = 0;

        EF(pEm)->Etc_flg &= ~EM10_EF_POSE_B;

        EF(pEm)->Etc_flg |= EM10_EF_DOWN;

        pEm->Be_flg &= ~(EM_BE_HIT_PART0 | EM_BE_HIT_PART1);
        pEm->Be_flg |= EM_BE_HIT_PART0;

        pEm->Damage_cnt |= DAMAGE_CNT_HOLD;
        EF(pEm)->Dm_r0 = 0;

        pEm->Timer3 = 0;

        pEm->Type |= EM_TYPE_LOW_PRIO_FLG;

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

    case EM10_LUNGE_FALL:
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
                pEm->Type &= (USHORT)~EM_TYPE_MOVE_MASK;
                pEm->Type |= TYPE_ZON_CRAWL;
                *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_CRAWL_BITE, RNO_INIT);
                G.Player.Damage_cnt |= DAMAGE_CNT_HOLD;
            }
            break;
        }
        Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x10);

        break;

    case EM10_LUNGE_END:
        *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_DOWN, EM10_DOWN_LIE_START);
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

    Flg = pEm->Routine_2 == EM10_APPROACH_STEP && LL < 1300 && !(G.Player.Damage_cnt & DAMAGE_CNT_HOLD) && pEm->Move_cnt < 11 && pEm->nFloor == G.Player.nFloor && G.Player.Id != PLD_0F;
    if (Flg)
    {
        if (!(EF(pEm)->Etc_flg & EM10_EF_ARM_L))
        {
            if (!Dir_pos_ck((VECTOR*)&pEm->Pos_x, (VECTOR*)&pPl->Pos_x, pEm->Cdir_y + 0x100, 0x100))
            {
                *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_BITE, RNO_INIT);
                pPl->Damage_cnt |= DAMAGE_CNT_HOLD;
            }
        }

        if (!(EF(pEm)->Etc_flg & EM10_EF_ARM_R))
        {
            if (!Dir_pos_ck((VECTOR*)&pEm->Pos_x, (VECTOR*)&pPl->Pos_x, pEm->Cdir_y - 0x100, 0x100))
            {
                *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_BITE, RNO_INIT);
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
    case RNO_INIT:
        SetMove(pEm, 25, 0, 7);
        pEm->Routine_2 = EM10_APPROACH_TURN;
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x20);

        pEm->Timer0 = Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0xBE);

        if (!EF(pEm)->Dam_s)
        {
            Snd_se_enem(10, pEm);
            EF(pEm)->Dam_s = 150;
        }

        pEm->Spd_x = 11;

    case EM10_APPROACH_TURN:
        if (!Goto00_ck(pEm, pPl->Pos_x, pPl->Pos_z, 0x140))
        {
            pEm->Timer0 = 0;
            pEm->Routine_2 = EM10_APPROACH_STEP_START;
        }

        pEm->Cdir_y += pEm->Timer0;

        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200))
        {
            pEm->Routine_2 = EM10_APPROACH_STEP_START;
        }

        break;

    case EM10_APPROACH_STEP_START:
        SetMove(pEm, 27, 0, 7);
        pEm->Routine_2 = EM10_APPROACH_STEP;

    case EM10_APPROACH_STEP:
        Goto00(pEm, pPl->Pos_x, pPl->Pos_z, 0x20);
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200))
        {
            *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_WALK, RNO_INIT);
        }

        Add_speedXZ(pEm, 0);
        if (pEm->Move_cnt == 0x19)
        {
            *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_WALK, RNO_INIT);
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
        EM10_MOT_WALK_A,    // 0 //
        EM10_MOT_WALK_B,    // 1 //
        EM10_MOT_WALK_A,    // 2 //
        EM10_MOT_WALK_B,    // 3 //
        EM10_MOT_WALK_A,    // 4 //
        EM10_MOT_WALK_B,    // 5 //
        EM10_MOT_WALK_A,    // 6 //
        EM10_MOT_WALK_B     // 7 //
    };

    *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_STAND, RNO_INIT);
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

    if ((pEm->Type & EM_TYPE_MOVE_MASK) == TYPE_ZON_WALK)
    {
        *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_WALK, RNO_INIT);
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
        pP_ptr->Be_flg = PARTS_BE_PRESENT;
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
    case RNO_INIT:
        SetMove(pEm, 17, 0, 15);
        pEm->Routine_2 = EM10_SPRAY_PLAY;

        pEm->Spd_x = 11;

    case EM10_SPRAY_PLAY:
        if (pEm->Move_cnt == 10)
        {
            pP_ptr = &pEm->pSin_parts_ptr[8];
            EspCall(0x0A, 0, 0, ONE, pEm->Cdir_y, &pP_ptr->Workm, 0);
            Snd_se_enem(5, pEm);
        }

        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100))
        {
            *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_STAND, RNO_INIT);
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
    case RNO_INIT:
        SetMove(pEm, 0, 0, 0);
        JointMove(pEm, (ULONG)pEm->pRoom_kan_t_ptr, (ULONG)pEm->pRoom_seq_t_ptr, JOINT_FWD, 0x100);

        if (pEm->Sce_free0 & EM10_SCE0_RELEASE)
        {
            pEm->Routine_2 = EM10_SCE_WAIT_HOLD;

            SetMove(pEm, 0, 0, 0);
        }
        break;

    case EM10_SCE_WAIT_HOLD:
        Spd_get(pEm, (ULONG)pEm->pRoom_kan_t_ptr, (ULONG)pEm->pRoom_seq_t_ptr, JOINT_FWD);

        if (JointMove(pEm, (ULONG)pEm->pRoom_kan_t_ptr, (ULONG)pEm->pRoom_seq_t_ptr, JOINT_FWD, 0x100))
        {
            pEm->Damage_cnt &= ~DAMAGE_CNT_HOLD;

            pEm->Timer3 = 0;
            pEm->Timer2 = 0;
            *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_DOWN, EM10_DOWN_GETUP_START);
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

    if (pEm->Type & TYPE_ZON_CRAWL)
    {
        Em10_haidm[pEm->Routine_1 - ITEM_01](pEm, Kan, Seq);
        return;
    }

    if (EF(pEm)->Etc_flg & EM10_EF_GETUP)
    {
        Em10_dm07(pEm, Kan, Seq);
        return;
    }

    Lim = 0;
    if (pEm->Type & TYPE_ZON_EASY_DOWN)
    {
        Lim = (pEm->Routine_1 != ITEM_01) ? 0x17 : 0;
    }
    if (!pEm->Routine_2 && (SCHAR)EF(pEm)->Dm_cnt <= Lim)
    {
        if (EF(pEm)->Dm_r0 == 1 || pEm->Routine_1 == ITEM_01)
        {
            EF(pEm)->Dm_r0 = 1;
            *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_DOWN, RNO_INIT);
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
        *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_DOWN, EM10_DOWN_GETUP_START);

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
        pP_ptr->Be_flg |= PARTS_BE_BIT1 | PARTS_BE_DOWN | PARTS_BE_KEEP_WORKM | PARTS_BE_OWN_LIGHT;
        pP_ptr->Old_x = pEm->Cdir_y + ANGLE_180;
        pP_ptr->Timer3 = 0;
        pP_ptr->Old_z = 10;
        pP_ptr->Old_y = -200;
        pP_ptr->Timer1 = 50;
        pP_ptr->Old_x2 = 0;
        pP_ptr->Old_y2 = pEm->Cdir_y;
        pP_ptr->Old_z2 = ANGLE_90;
        EspCall(0x00, 0, 0, 0x1B58, Rnd() << 4, &pP_ptr->Workm, 0);
    }

    Em10_dm[pEm->Routine_1 - ITEM_01][pEm->Damage_no](pEm, Kan, Seq);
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
    case RNO_INIT:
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

        pEm->Routine_2 = EM10_FLINCH_BEND;
        pEm->Timer0 = 0;
        pEm->Timer1 = 1;
        Dir = 0;

        EF(pEm)->Dm_cnt -= Em10_dm00_usonum[pEm->Routine_1 - ITEM_01];
        if (!(pEm->Type & TYPE_ZON_EASY_DOWN) && (SCHAR)EF(pEm)->Dm_cnt <= 0 && pEm->Life > 80)
        {
            EF(pEm)->Dm_cnt = (Rnd() & 0xF) + 16;
        }

        if (pEm->Damage_flg & DAMAGE_FLG_HIT_FRONT)
        {
            pEm->Timer1 = -1;
            Dir = ANGLE_180;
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

    case EM10_FLINCH_BEND:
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
            pEm->Routine_2 = EM10_FLINCH_RECOVER;
            pEm->Timer0 = 16;

            if (pEm->Routine_1 == ITEM_14)
            {
                Em10_Spdm(pEm);
            }
        }

        break;

    case EM10_FLINCH_RECOVER:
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
            pEm->Routine_2 = EM10_FLINCH_END;
        }

        if (LL < 1300 && !(G.Player.Damage_cnt & DAMAGE_CNT_HOLD) && pEm->nFloor == G.Player.nFloor && !(G.pEnemy[1]->Be_flg & EM_BE_ENABLED))
        {
            if (!(EF(pEm)->Etc_flg & EM10_EF_ARM_L))
            {
                if (!Dir_pos_ck((VECTOR*)&pEm->Pos_x, (VECTOR*)&G.Player.Pos_x, pEm->Cdir_y + 0x100, 0x120))
                {
                    *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_BITE, RNO_INIT);
                }
            }

            if (!(EF(pEm)->Etc_flg & EM10_EF_ARM_R))
            {
                if (!Dir_pos_ck((VECTOR*)&pEm->Pos_x, (VECTOR*)&G.Player.Pos_x, pEm->Cdir_y - 0x100, 0x120))
                {
                    *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_BITE, RNO_INIT);
                }
            }
        }

        break;

    case EM10_FLINCH_END:
        if (pEm->Routine_1 == ITEM_14)
        {
            Em10_Spdm(pEm);
        }

        if (!Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, ANGLE_45) && pEm->L_pl < 4000 && !(G.Player.Damage_cnt & DAMAGE_CNT_HOLD) && !(Rnd() & 0xF))
        {
            *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_LUNGE_FALL, RNO_INIT);
            return;
        }

        if (Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, ANGLE_90) && (Rnd() & 1))
        {
            *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_APPROACH, RNO_INIT);
            return;
        }

        if (Rnd() & 1)
        {
            *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_WALK2, RNO_INIT);
            return;
        }

        *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_WALK, RNO_INIT);

        if (EF(pEm)->Walk_no == pEm->Move_no)
        {
            *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_WALK, EM10_WALK_LOOP);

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
    case RNO_INIT:
        Dir = pEm->Damage_flg & DAMAGE_FLG_HIT_FRONT;
        SetMove(pEm, 4 - (Dir = Dir != 0), 0, 3);
        pEm->Routine_2 = EM10_KNOCKBACK_PLAY;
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
            Dir = ANGLE_180;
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
                pP_ptr->Be_flg |= PARTS_BE_RYU;
                PartsRyu(pP_ptr)->Gt3_y = 0;
                PartsRyu(pP_ptr)->Gt4_y = 0;
                PartsRyu(pP_ptr)->R_timer = 0x8032;
                PartsRyu(pP_ptr)->Gt3_gy = 5;
                PartsRyu(pP_ptr)->Gt4_gy = 5;
                pP_ptr->Poly_rgb = 0x304040;
                EspCall(0x04, 7, 1, 0xBB8, pEm->Cdir_y, &pP_ptr->Workm, 0);
                pP_ptr++;
                pP_ptr->Be_flg |= PARTS_BE_RYU;
                PartsRyu(pP_ptr)->Gt3_y = 0;
                PartsRyu(pP_ptr)->Gt4_y = 0;
                PartsRyu(pP_ptr)->R_timer = 0x8032;
                PartsRyu(pP_ptr)->Gt3_gy = 5;
                PartsRyu(pP_ptr)->Gt4_gy = 5;
                pP_ptr->Poly_rgb = 0x304040;
                EspCall(0x04, 7, 1, 0x7D0, pEm->Cdir_y, &pP_ptr->Workm, 0);
            }

            Em10_Ryudm(pEm);
        }

    case EM10_KNOCKBACK_PLAY:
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

    case EM10_KNOCKBACK_END:

        *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_WALK, RNO_INIT);

        if ((SCHAR)EF(pEm)->Dm_cnt <= 0)
        {
            EF(pEm)->Dm_cnt = (Rnd() & 0x10) + 0xF;
            EF(pEm)->Dm_r0 = 0;
        }

        if (!Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, ANGLE_45) && pEm->L_pl < 4000 && !(G.Player.Damage_cnt & DAMAGE_CNT_HOLD) && !(Rnd() & 3))
        {
            *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_LUNGE_FALL, RNO_INIT);
        }
        else if (pEm->L_pl < 3000 && Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 900) && (Rnd() & 1))
        {
            *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_APPROACH, RNO_INIT);
        }
        else if (Rnd() & 1)
        {
            *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_WALK2, RNO_INIT);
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
        if (pP_ptr->Be_flg & PARTS_BE_PRESENT)
        {
            EspCall(0x05, 3, 0, 0x1388, pEm->Cdir_y, &pP_ptr->Workm, 0);
        }
        pP_ptr = &pEm->pSin_parts_ptr[3];
        if (pP_ptr->Be_flg & PARTS_BE_PRESENT)
        {
            EspCall(0x05, 3, 0, 0x13E8, pEm->Cdir_y, &pP_ptr->Workm, &Sv);
        }
    }
    else
    {
        EspCall(0x05, 3, 0, 0x2710, pEm->Cdir_y, &pP_ptr->Workm, 0);
        pP_ptr = &pEm->pSin_parts_ptr[3];
        if (pP_ptr->Be_flg & PARTS_BE_PRESENT)
        {
            EspCall(0x05, 3, 0, 0x1388, pEm->Cdir_y, &pP_ptr->Workm, &Sv);
        }
        pP_ptr = &pEm->pSin_parts_ptr[6];
        Sv.vy = -200;
        if (pP_ptr->Be_flg & PARTS_BE_PRESENT)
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
    if (pP_ptr->Be_flg & PARTS_BE_PRESENT)
    {
        EspCall(0x04, 7, 1, 0xFA0, pEm->Cdir_y, &pP_ptr->Workm, 0);
    }
    pP_ptr = &pEm->pSin_parts_ptr[3];
    if (pP_ptr->Be_flg & PARTS_BE_PRESENT)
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
    if (pP_ptr->Be_flg & PARTS_BE_PRESENT)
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
    case RNO_INIT:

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

        if ((Rnd() & 3) && pEm->Routine_0 == EM_R0_DIE)
        {
            EF(pEm)->Die_r0 = 1;
            Em10_die04(pEm, Kan, Seq);
            return;
        }

        Dir = pEm->Damage_flg & DAMAGE_FLG_HIT_FRONT;
        SetMove(pEm, 4 - (Dir = Dir != 0), 0, 3);
        pEm->Routine_2 = EM10_CUT_STAGGER;
        pEm->Super_vector.vx = 0;
        pEm->Super_vector.vy = 0;
        pEm->Super_vector.vz = 0;

        pEm->Timer0 = 0;
        pEm->Timer3 = 0;

        pEm->Spd_x = Spd[(pEm->Damage_flg >> 5) & 1];    // bit 5 is DAMAGE_FLG_HIT_FRONT
        pEm->Spd_z = 0;
        Add_speedXZ(pEm, 0);

        pP_ptr = pEm->pSin_parts_ptr;
        pP_ptr->Be_flg |= PARTS_BE_COLOR_PLUS;
        PartsColor(pP_ptr)->Color1 = RGB(64, 0, 0);
        PartsColor(pP_ptr)->Color2 = RGB(48, 16, 16);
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

    case EM10_CUT_STAGGER:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        pEm->Routine_2 += JointMove(pEm, Kan, Seq, JOINT_FWD, 0x400);
        Add_speedXZ(pEm, 0);

        if (pEm->Routine_2 == EM10_CUT_SPLIT)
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

    case EM10_CUT_SPLIT:
        EF(pEm)->Etc_flg &= ~EM10_EF_POSE_B;

        pEm->Damage_cnt &= ~DAMAGE_CNT_HOLD;

        pP_ptr = pEm->pSin_parts_ptr;
        pP_ptr->Old_y = -200;
        pP_ptr->Cdir_x = 0;
        pP_ptr->Cdir_y = 0;
        pP_ptr->Cdir_z = ANGLE_90;
        pEm->Pos_y = EF(pEm)->Ground;

        EF(pEm)->Etc_flg |= EM10_EF_LOWER;

        if (pEm->Routine_0 == EM_R0_DIE)
        {
            pEm->Life = 10;
        }

        pEm->Type = EM_TYPE_LOW_PRIO_FLG | TYPE_ZON_CRAWL;
        pEm->Be_flg &= ~(EM_BE_HIT_PART0 | EM_BE_HIT_PART1);
        pEm->Be_flg |= EM_BE_HIT_PART0;

        pEm->Atd[0].At_w = 200;
        pEm->Atd[0].At_d = 200;
        pEm->Atd[0].W = 200;
        pEm->Atd[0].D = 200;
        pEm->Atd[0].Ofs_y = -350;
        pEm->Atd[0].At_h = 350;

        *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_CRAWL_MOVE, RNO_INIT);
        SetMove(pEm, 5, 0, 15);
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
        return;
    }

    if (pEm->Routine_2 < EM10_CUT_SPLIT)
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

    if (pEm->Move_cnt == 20 && pEm->Routine_2 == EM10_CUT_STAGGER)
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

    if (pEm->Move_cnt >= 20 && pEm->Routine_2 == EM10_CUT_STAGGER)
    {
        pP_ptr = pEm->pSin_parts_ptr;
        pP_ptr[1].Be_flg |= PARTS_BE_CUT_CK | PARTS_BE_OWN_LIGHT;
        pP_ptr[2].Be_flg |= PARTS_BE_CUT_CK | PARTS_BE_OWN_LIGHT;
        pP_ptr[3].Be_flg |= PARTS_BE_CUT_CK | PARTS_BE_OWN_LIGHT;
        pP_ptr[4].Be_flg |= PARTS_BE_CUT_CK | PARTS_BE_OWN_LIGHT;
        pP_ptr[5].Be_flg |= PARTS_BE_CUT_CK | PARTS_BE_OWN_LIGHT;
        pP_ptr[6].Be_flg |= PARTS_BE_CUT_CK | PARTS_BE_OWN_LIGHT;
        pP_ptr[7].Be_flg |= PARTS_BE_CUT_CK | PARTS_BE_OWN_LIGHT;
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
    case RNO_INIT:
        Dir = pEm->Damage_flg & DAMAGE_FLG_HIT_FRONT;
        SetMove(pEm, 4 - (Dir = Dir != 0), 0, 3);
        pEm->Routine_2 = EM10_DM03_PLAY;
        pEm->Timer1 = 10;

    case EM10_DM03_PLAY:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        pEm->Routine_2 += JointMove(pEm, Kan, Seq, JOINT_FWD, 0x400);
        Add_speedXZ(pEm, 0);
        break;

    case EM10_DM03_END:
        *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_WALK, RNO_INIT);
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
    case RNO_INIT:

        pP_ptr = (PARTS_W*)pEm->pDamage_work;
        pEm->Timer2 = PartsBow(pP_ptr)->Hit_no;
        if (PartsBow(pP_ptr)->Hit_no == 3 || PartsBow(pP_ptr)->Hit_no == 6)
        {
            pEm->Damage_no = 3;
            break;
        }

        pEm->Timer0 = PartsBow(pP_ptr)->Dir_y;

        SetMove(pEm, EF(pEm)->Walk_no, 0, 15);
        pEm->Routine_2 = EM10_SLIDE_MOVE;
        pP_ptr = pEm->pSin_parts_ptr;
        pP_ptr->Be_flg &= ~PARTS_BE_KEEP_WORKM;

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

    case EM10_SLIDE_MOVE:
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
            pEm->Routine_2 = EM10_SLIDE_END;
        }

        break;

    case EM10_SLIDE_SQUASH_START:    // cases 2 to 5 are never entered (case 1 goes to 6)
        pP_ptr = pEm->pSin_parts_ptr;
        pEm->Routine_2 = EM10_SLIDE_SQUASH;
        pEm->Timer3 = (Rnd() & 0x3F) + 30;
        pEm->Timer1 = pP_ptr->Pos_y;
        pEm->Timer0 = 0x1000;

    case EM10_SLIDE_SQUASH:
        if ((UCHAR)pEm->Timer3-- == 0)
        {
            pEm->Routine_2 = EM10_SLIDE_UNSQUASH_START;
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

    case EM10_SLIDE_UNSQUASH_START:
        pEm->Routine_2 = EM10_SLIDE_UNSQUASH;
        pEm->Timer3 = 20;

    case EM10_SLIDE_UNSQUASH:
        if ((UCHAR)pEm->Timer3-- == 0)
        {
            pEm->Routine_2 = EM10_SLIDE_END;
        }

        JointMove(pEm, (ULONG)pEm->pKan_t_ptr, (ULONG)pEm->pSeq_t_ptr, JOINT_FWD, 0x100);

        pP_ptr = pEm->pSin_parts_ptr;
        M = *(MATRIX*)pP_ptr->M;
        HMatrix(&GsIDMATRIX, &M, (MATRIX*)pP_ptr->M, pEm->Timer0);
        pP_ptr->Pos_y = pEm->Timer1;

        pEm->Timer0 += 0x99;

        break;

    case EM10_SLIDE_END:
        pP_ptr = pEm->pSin_parts_ptr;
        pP_ptr->Be_flg &= ~PARTS_BE_KEEP_WORKM;

        *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_WALK, RNO_INIT);

        if (Rnd() & 1)
        {
            *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_WALK2, RNO_INIT);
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
    case RNO_INIT:
        SetMove(pEm, 1, 0, 15);
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        pEm->Move_cnt = Rnd() & 7;
        Spd_get(pEm, Kan, Seq, JOINT_FWD);

        pEm->Routine_2 = EM10_FALL_PLAY;

        pEm->Damage_cnt |= DAMAGE_CNT_HOLD;

        if (pEm->Routine_1 != ITEM_12)    // id 12 keeps Timer3, which case 2 tests
        {
            pEm->Timer3 = Rnd() & 1;
            if (pEm->Timer3)
            {
                pP_ptr = &pEm->pSin_parts_ptr[3];
                pP_ptr->Be_flg |= PARTS_BE_BIT1 | PARTS_BE_BOMB | PARTS_BE_KEEP_WORKM;
                PartsBomb(pP_ptr)->V0_x = pEm->Cdir_y + ANGLE_180;
                PartsBomb(pP_ptr)->Cnt0 = 0;
                PartsBomb(pP_ptr)->V0_z = 0;
                PartsBomb(pP_ptr)->V0_y = -10;
                PartsBomb(pP_ptr)->G = 0;
                PartsBomb(pP_ptr)->Gxz = 0;
                pP_ptr->Poly_rgb = 0x10104F;
                Esp_kill(ESP_ID_FIRE, ESP_TYPE(3, 0), &pP_ptr->Workm);

                pP_ptr = &pEm->pSin_parts_ptr[4];
                pP_ptr->Be_flg = 0;

                Snd_se_enem(2, pEm);

                if (Rnd() & 1)
                {
                    pP_ptr = &pEm->pSin_parts_ptr[5];
                    pP_ptr->Be_flg |= PARTS_BE_BIT1 | PARTS_BE_BOMB | PARTS_BE_KEEP_WORKM;
                    PartsBomb(pP_ptr)->V0_x = pEm->Cdir_y + ANGLE_180;
                    PartsBomb(pP_ptr)->Cnt0 = 0;
                    PartsBomb(pP_ptr)->V0_z = 0;
                    PartsBomb(pP_ptr)->V0_y = -10;
                    PartsBomb(pP_ptr)->G = 0;
                    PartsBomb(pP_ptr)->Gxz = 0;
                    pP_ptr->Poly_rgb = 0x10104F;
                    EspCall(0x00, 0, 0, 0x1770, 0, &pP_ptr->Workm, 0);
                    EspCall(0x08, 0, 0, ONE, Rnd() << 4, &pP_ptr->Workm, 0);
                    Esp_kill(ESP_ID_FIRE, ESP_TYPE(3, 0), &pP_ptr->Workm);
                    pP_ptr = &pEm->pSin_parts_ptr[6];
                    pP_ptr->Be_flg |= PARTS_BE_BIT1 | PARTS_BE_BOMB | PARTS_BE_KEEP_WORKM;
                    PartsBomb(pP_ptr)->V0_x = pEm->Cdir_y + ANGLE_180;
                    PartsBomb(pP_ptr)->Cnt0 = 0;
                    PartsBomb(pP_ptr)->V0_z = 0;
                    PartsBomb(pP_ptr)->V0_y = -10;
                    PartsBomb(pP_ptr)->G = 0;
                    PartsBomb(pP_ptr)->Gxz = 0;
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

    case EM10_FALL_PLAY:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        pEm->Routine_2 += JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
        Add_speedXZ(pEm, 0);

        break;

    case EM10_FALL_END:

        if (pEm->Routine_0 == EM_R0_DIE)
        {
            if ((Rnd() & 3) || !pEm->Timer3)
            {
                pEm->Life = 10;
            }
            else
            {
                EF(pEm)->Etc_flg &= ~EM10_EF_POSE_B;
                *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_DEAD, RNO_INIT, RNO_INIT);
                break;
            }
        }

        if (pEm->Water || StatFlag(STAT_SUB_PLAYER))
        {
            EF(pEm)->Etc_flg &= ~EM10_EF_POSE_B;
            *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_DEAD, RNO_INIT, RNO_INIT);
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
        pEm->Type = EM_TYPE_LOW_PRIO_FLG | TYPE_ZON_CRAWL;

        if (Rnd() & 1)
        {
            *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_CRAWL_MOVE, RNO_INIT);
        }
        else
        {
            *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_CRAWL_LIE, RNO_INIT);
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
    case RNO_INIT:
        SetMove(pEm, 6, Rnd() & 7, 3);
        pEm->Routine_2 = EM10_CRAWL_DM_PLAY;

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

    case EM10_CRAWL_DM_PLAY:
        pEm->Routine_2 += JointMove(pEm, Kan, Seq, JOINT_FWD, 0x400);

        break;

    case EM10_CRAWL_DM_END:
        pEm->Type = TYPE_ZON_CRAWL;
        *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_CRAWL_MOVE, RNO_INIT);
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
    case RNO_INIT:
        pEm->Routine_2 = EM10_TILT_BEND;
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

        if ((EF(pEm)->Old_r & 0xFF) == EM_R0_MOVE)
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

    case EM10_TILT_BEND:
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
                pEm->Routine_2 = EM10_TILT_RECOVER;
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
            pEm->Type &= (USHORT)~EM_TYPE_LOW_PRIO_FLG;
            pEm->Atd[0].At_w = 500;
            pEm->Atd[0].At_d = 500;
            pEm->Atd[0].W = 500;
            pEm->Atd[0].D = 500;
            pEm->Atd[0].Ofs_y = -1500;
            pEm->Atd[0].At_h = 1500;
        }
        break;
    case EM10_TILT_RECOVER:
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
                pEm->Routine_2 = EM10_TILT_END;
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
            pEm->Type &= (USHORT)~EM_TYPE_LOW_PRIO_FLG;
            pEm->Atd[0].At_w = 500;
            pEm->Atd[0].At_d = 500;
            pEm->Atd[0].W = 500;
            pEm->Atd[0].D = 500;
            pEm->Atd[0].Ofs_y = -1500;
            pEm->Atd[0].At_h = 1500;
        }
        break;
    case EM10_TILT_END:
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100))
        {
            *(LONG*)&pEm->Routine_0 = EF(pEm)->Next_r;
            pEm->Routine_2++;
            EF(pEm)->Etc_flg &= ~EM10_EF_GETUP;

            EF(pEm)->Etc_flg &= ~EM10_EF_DOWN;

            pEm->Be_flg |= (EM_BE_HIT_PART0 | EM_BE_HIT_PART1);
            pEm->Type &= (USHORT)~EM_TYPE_LOW_PRIO_FLG;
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
    case RNO_INIT:
        SetMove(pEm, Em10_dm08_mot[Rnd() & 7], 0, 7);
        pEm->Routine_2 = EM10_STAGGER_PLAY;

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
        Add_speedXZ(pEm, pEm->Timer0 - pEm->Cdir_y + ANGLE_180);
        pEm->Cdir_y += 0x40 - (Rnd() & 0x7F);
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x10);

    case EM10_STAGGER_PLAY:
        pEm->Routine_2 += JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
        break;

    case EM10_STAGGER_END:

        *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_WALK, RNO_INIT);
        if (Rnd() & 1)
        {
            *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_WALK2, RNO_INIT);
        }

        if (!Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, ANGLE_45) && pEm->L_pl < 5000 && !(G.Player.Damage_cnt & DAMAGE_CNT_HOLD) && !(Rnd() & 7))
        {
            *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM10_R1_LUNGE_FALL, RNO_INIT);
        }
    }
}

#include "EM10_S0.C"
