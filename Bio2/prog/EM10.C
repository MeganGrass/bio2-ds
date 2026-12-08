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

#define EM10_C    // EM10_S0.C is included below: one object, two source files
// MOJIDISP.H declares some functions for this file as INT NAME(), which the matching build needs
#define MOJIDISP_TU_ALT_DECL
// declarations the matching build needs from the headers below (see the *_TU_* blocks in them)
#define EM_SUB_TU_RND_ALT_DECL
#define EM_SUB_TU_DIR_POS_CK_ALT_DECL
#define EM_SUB_TU_CDIR_CK_ALT_DECL
#define ROOT_CK_TU_UCHAR_ALT_DECL
#define EM_SUB_TU_ALT_DECL
#include "DEF\TYPES.H"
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
#include "SPL_SCE.H"
#include "DEF\FLAG.H"
#include "DEF\ITEM.H"
#include "DEF\PRINT.H"

// byte at offset o in pEm's Free[] work area, unsigned
#define FREE_UB(o)    (((UCHAR*)ENEMY_FREE(pEm))[o])

// halfword at offset o in pEm's Free[] work area, unsigned
#define FREE_US(o)    (*(USHORT*)((UCHAR*)ENEMY_FREE(pEm) + (o)))

// halfword at offset o in pEm's Free[] work area, signed
#define FREE_SS(o)    (*(SHORT*)((UCHAR*)ENEMY_FREE(pEm) + (o)))

// byte at offset o in pEm's Free[] work area, signed
#define FREE_SB(o)    (((SCHAR*)ENEMY_FREE(pEm))[o])

// halfword at offset o in p's Free[] work area, unsigned (explicit pointer variant of FREE_US)
#define FREE_US_P(p,o)    (*(USHORT*)((UCHAR*)ENEMY_FREE(p) + (o)))

static UCHAR Em10_pldm00_hajiki[4];    // Em10_pldm00 fills it with 0xFF when it starts; never read
static UCHAR Em10_hajiki_no;    // Em10_pldm00 zeroes it when it starts; never read

// Em10 life, picked at random by Em10_Init/Em10_mv0f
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
// easy-difficulty values, used by Em10_Init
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
static USHORT Em23_life = 0x12C;         // Em23 life, normal difficulty (not referenced in this object)
static USHORT Em23_life_easy = 0x12C;    // Em23 life, easy difficulty (not referenced in this object)

// Em2a life tables (not referenced in this object; the definitions keep the data layout)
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
static USHORT Em2b_life = 0xFA;          // Em2b life, normal difficulty (not referenced in this object)
static USHORT Em2b_life_easy = 0xC8;     // Em2b life, easy difficulty (not referenced in this object)

// second life-table set, selected by G.System_flg & SYS_ALT_DATA_SET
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
static USHORT Em23_life_flg40 = 0xF0;              // Em23 life, flg40 variant (not referenced in this object)
static USHORT Em23_life_easy_flg40 = 0xF0;         // Em23 life, easy difficulty, flg40 variant (not referenced in this object)

// Em2a life tables, flg40 variant (not referenced in this object; the definitions keep the data layout)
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
static USHORT Em2b_life_flg40 = 0xFA;              // Em2b life, flg40 variant (not referenced in this object)
static USHORT Em2b_life_easy_flg40 = 0xC8;         // Em2b life, easy difficulty, flg40 variant (not referenced in this object)

// this object's copy of the SPL_TBL.H tables sits here, after the life tables and before the routine tables
#include "DEF\SPL_TBL.H"

// Routine_0 state dispatch table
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

// movement-type dispatch for Em10_Move, indexed by Type & 0x3F: even = upright, odd = crawling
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

// upright branch-check and step tables, both indexed by Routine_1; from index 4 on the index does
// not always equal the function's hex number (e.g. 4 is mv05, 6 is mv08, 12 is mv0e, 14 is mv10)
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

// crawling branch-check and step tables, both indexed by Routine_1: 0 crawl, 1 bite, 2 lie in wait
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

// Em10_mv01's walk segments, read one entry at a time from a random even index: the low 15 bits are
// the base of the segment timer; bit 15 makes the turn step -8 instead of 8 while the player is
// over 5000 away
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

// Em10_Damage's dispatch, indexed by [Routine_1 - 1][Damage_no]; for a weapon hit set up in
// PL_WEP.C, Routine_1 - 1 is the weapon number (weapon 0x12 is stored as 2 or 5) and Damage_no is
// attack-box class (0..2) * 3 + hit part (0..2)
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

// Em10_Damage's dispatch for crawlers (Type & 1), indexed by Routine_1 - 1; all Em10_dm06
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

// amount Em10_dm00 subtracts from the knockdown counter Free[0xB], indexed by Routine_1 - 1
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

// Em10_Die's dispatch, indexed by [Routine_1 - 1][Damage_no] as in Em10_dm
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

// Em10_Die's dispatch for crawlers (Type & 1), indexed by Routine_1 - 1; all Em10_die01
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

// Em10_Scenario's sub-state dispatch, indexed by Routine_1
static CODE_PTR Em10_sce[5] =
{
    &Em10_sce00,    // 0 //
    &Em10_sce01,    // 1 //
    &Em10_sce02,    // 2 //
    &Em10_sce03,    // 3 //
    &Em10_sce04     // 4 //
};

// PLDAMEGE_EM's dispatch, indexed by Routine_1
static CODE_PTR Pldamage_Em10_tbl[4] =
{
    &Em10_pldm00,    // 0 //
    &Em10_pldm00,    // 1 //
    &Em10_pldm02,    // 2 //
    &Em10_pldm02     // 3 //
};

// PLDIE_EM's dispatch, indexed by Routine_1
static CODE_PTR Pldie_Em10_tbl[2] =
{
    &Em10_pldie00,    // 0 //
    &Em10_pldie00     // 1 //
};

VOID EM_MAIN(ENEMY_WORK* pEm)
{
    register PARTS_W* pP_ptr;       // root part, used for the water-surface depth check
    SVECTOR Sv;                      // unused; reserves a stack slot
    register VECTOR* pTv;            // Root_ck's goal position: the player, or G.pEnemy[1]
    register ENEMY_WORK* pPl;        // the player, viewed as an enemy (&G.Player)

    pPl = (ENEMY_WORK*)&G.Player;
    pTv = (VECTOR*)&pPl->Pos_x;

    if (G.Status_flg & STAT_SUB_PLAYER)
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

    // the Mode argument is 0 or 0x400 and Root_ck tests only its low byte, so Mode acts as 0 and
    // the area in Free[0x1D] is ignored
    Root_ck(pEm, pTv, FREE_UB(0x1D), FREE_US(2) & 0x400);

    if (!(G.Stop_flg & STOP_ENEMY_MOVE))
    {
        if ((pEm->Type & 1) || (FREE_US(2) & 2))
        {
            pEm->Be_flg |= EM_BE_HIT_PART0;
        }

        if ((pEm->Be_flg & (EM_BE_HIT_PART0 | EM_BE_HIT_PART1)) == EM_BE_HIT_PART0)
        {
            pEm->Be_flg |= EM_BE_HIT_PART0;

            if ((pPl->Type & 0xFFF) != ITEM_14 && (pPl->Type & 0xFFF) != ITEM_18)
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

        if (FREE_UB(0x21))
        {
            FREE_UB(0x21)--;
        }
        if (FREE_UB(0x26))    // timer set to 60 by Em10_mv10
        {
            FREE_UB(0x26)--;
        }

        if (pEm->Damage_cnt & 0x7F)
        {
            pEm->Damage_cnt--;
        }

        if (FREE_UB(0x18))
        {
            FREE_UB(0x18)--;
            G.Room_enemy_flg |= 0x100;
        }

        Em10_routine_0[pEm->Routine_0](pEm, pEm->pSub0_kan_t_ptr, pEm->pSub0_seq_t_ptr);

        Em10_ude_down(pEm);

        FREE_US(0x1E)++;

        pEm->pEnemy_ptr = (ULONG*)pPl;
        pEm->Neck_flg &= ~NECK_FLG_LOCK_BODY_YAW;

        if ((pEm->Type & EM_TYPE_SCE_FLG) || (FREE_US(2) & 0x200))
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

        ENEMY_FREE(pEm)[4] = *(ULONG*)&pEm->Routine_0;    // routine word, read next time by Em10_dm07

        Em_seq_sound(pEm);

        Oba_ck_em(pEm);
        Sca_ck_em(pEm, 0x400);
    }
}

static VOID Em10_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;   // walking enemy-part pointer, reused per part below
    SVECTOR Sv;                 // unused; reserves a stack slot
    register ULONG Tex;         // Id 0x1F texture variant; stays unset if Model_type has bits in 0xC0 but none in 0x3F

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
    pEm->Sce_flg = 0;
    pEm->Down_cnt = 0;
    pEm->Damage_cnt = 0;

    if (G.System_flg & SYS_ALT_DATA_SET)    // second life set
    {
        pEm->Life = Em10_life_flg40[(Rnd() >> (Rnd() & 3)) & 0xF];
        if (G.System_flg & SYS_EASY_MODE)
        {
            pEm->Life = Em10_life_easy_flg40[(Rnd() >> (Rnd() & 3)) & 0xF];
        }
    }
    else
    {
        pEm->Life = Em10_life[(Rnd() >> (Rnd() & 3)) & 0xF];
        if (G.System_flg & SYS_EASY_MODE)
        {
            pEm->Life = Em10_life_easy[(Rnd() >> (Rnd() & 3)) & 0xF];
        }
    }

    if (!(G.System_flg & SYS_EASY_MODE) && G.Enemy_num < 4)    // skipped on easy difficulty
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

    FREE_UB(0) = Em10_walk_no[(Rnd() >> (Rnd() & 3)) & 7];    // two random draws
    FREE_US(2) = 0;
    FREE_UB(1) = 0;
    FREE_UB(0xA) = 0;
    FREE_UB(0xB) = (Rnd() & 0xF) + 0x10;
    FREE_UB(0x18) = 0;
    FREE_UB(0x19) = 0;
    FREE_US(0x1E) = 0;
    FREE_UB(0x21) = 0;
    FREE_UB(0x22) = 0;
    FREE_UB(0x23) = 0;
    FREE_UB(0x24) = 0;

    /* Id 0x11 zombies get life 250 and Free flag 0x8000 (an extra motion frame every third
       frame while walking); with SYS_ALT_DATA_SET about one zombie in three of any Id gets the
       flag too, with Free[0xB] 32..47 */
    if (pEm->Id == 0x11)
    {
        pEm->Life = 250;
        FREE_US(2) |= 0x8000;
    }

    if (G.System_flg & SYS_ALT_DATA_SET)
    {
        if (!((Rnd() >> (Rnd() & 3)) % 3))
        {
            FREE_US(2) |= 0x8000;
            FREE_UB(0xB) = (Rnd() & 0xF) + 32;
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

    if (pEm->Id == 0x13)
    {
        pEm->Parts0_pos_y = 0xE66;
    }
    if (pEm->Id == 0x1E)    // same value as for Id 0x13
    {
        pEm->Parts0_pos_y = 0xE66;
    }

    SET_MOVE(pEm, 1, 0, 0);
    if ((pEm->Type & 0x3F) == (TYPE_ZON_AO & 0x3F))
    {
        SET_MOVE(pEm, 22, 0, 0);
        *(LONG*)&pEm->Routine_0 = 0x701;
        FREE_US(2) |= 4;
    }

    if ((pEm->Type & 0x3F) == (TYPE_ZON_UTU & 0x3F))
    {
        SET_MOVE(pEm, 23, 0, 0);
        *(LONG*)&pEm->Routine_0 = 0x701;
    }

    if ((pEm->Type & 0x3F) == (TYPE_ZON_AODIE & 0x3F))
    {
        SET_MOVE(pEm, 22, 0, 0);
        *(LONG*)&pEm->Routine_0 = 0x701;
        FREE_US(2) |= 4;
        pEm->Type = TYPE_ZON_AO;
        pEm->Life = -1;
        pEm->pSin_parts_ptr[8].Be_flg |= 0x4000;
    }

    if ((pEm->Type & 0x3F) == (TYPE_ZON_UTUDIE & 0x3F))
    {
        SET_MOVE(pEm, 23, 0, 0);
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
        SET_MOVE(pEm, 18, 0, 0);
        *(LONG*)&pEm->Routine_0 = 0x801;
    }

    if (pEm->Type & 1)
    {
        SET_MOVE(pEm, 23, 0, 0);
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

    Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));

    if ((pEm->Type & 0x3F) == 0xA)
    {
        pEm->Damage_cnt |= 0x80;
        FREE_UB(0xA) = 0;
        pEm->Atd[0].At_w = 0;
        pEm->Atd[0].At_d = 0;
        pEm->Atd[0].W = 0;
        pEm->Atd[0].D = 0;
        pEm->Atd[0].Ofs_y = -350;
        pEm->Atd[0].At_h = 350;
        pEm->Be_flg &= ~(EM_BE_HIT_PART0 | EM_BE_HIT_PART1);
        pEm->Be_flg |= EM_BE_HIT_PART0;
        FREE_US(2) &= 0xFFFB;
        FREE_US(2) |= 2;
        *(LONG*)&pEm->Routine_0 = 0xF01;
        pEm->Be_flg |= SC_AT;
        SET_MOVE(pEm, 0, 0, 0);
        Joint_move(pEm, (ULONG)pEm->pRoom_kan_t_ptr, (ULONG)pEm->pRoom_seq_t_ptr, JOINT_LATE(JOINT_FWD, 0x100));
    }

    Kage_work_set(&pEm->pKage_work, 0, 0x2580190, 0, (VECTOR*)pEm->pSin_parts_ptr->Workm.t);

    if (pEm->Id == 0x12)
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

    if (pEm->Id == 0x1F)
    {
        if (!(pEm->Model_type & 0xC0))
        {
            Tex = (Rnd() + (Rnd() << (Rnd() & 3))) % 3 + 1;
        }

        if (pEm->Model_type & 0x3F)
        {
            Tex = pEm->Model_type & 0x3F;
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

    G.pPldamage_Em[pEm->Id - 16] = PLDAMEGE_EM;
    G.pPldie_Em[pEm->Id - 16] = PLDIE_EM;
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
    register SHORT Dir0;    // Goto00_ck result: 0 when the player is within 0x400 of pEm's facing
    register SHORT Dir1;    // as Dir0, with a half-angle of 800
    register ULONG LL;      // distance to the player (pEm->L_pl)
    register ENEMY_WORK* pPl;   // the player, viewed as an enemy (&G.Player)
    LL = pEm->L_pl;
    pPl = (ENEMY_WORK*)&G.Player;
    Dir0 = Goto00_ck(pEm, pPl->Pos_x, pPl->Pos_z, 0x400);
    Dir1 = Goto00_ck(pEm, pPl->Pos_x, pPl->Pos_z, 800);

    if (LL < 5000 && !Dir0 && (pEm->Status_flg & STATUS_FLG_ROOT_CK))
    {
        *(LONG*)&pEm->Routine_0 = 0x101;
    }

    if (LL < 3000 && Dir1 && (G.Room_player_flg & 0x15) && (pEm->Status_flg & STATUS_FLG_ROOT_CK) && !(Rnd() & 1))
    {
        *(LONG*)&pEm->Routine_0 = 0xC01;
    }

    if (LL < 2000 && Dir0 && (pEm->Status_flg & STATUS_FLG_ROOT_CK) && (G.Room_player_flg & 0x17) && (Rnd() & 1))
    {
        *(LONG*)&pEm->Routine_0 = 0xC01;
    }
}

static VOID Em10_mv00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case 0:
        SET_MOVE(pEm, 0, Rnd() & 0x1F, 15);
        pEm->Routine_2 = 1;

        pEm->Timer0 = Rnd() + 150;

        pEm->Timer1 = Rnd() + 300;

    case 1:
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));

        if ((USHORT)pEm->Timer1-- == 0)
        {
            if (!FREE_UB(0x21) && (Rnd() & 1))
            {
                Snd_se_enem(0xB, pEm);
                FREE_UB(0x21) = 150;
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
        SET_MOVE(pEm, FREE_UB(0), 0, 15);
        pEm->Routine_2 = 3;
        pEm->Timer0 = Rnd() + 150;

        FREE_UB(0x1D) = Rnd_area();    // no effect on routing: see EM_MAIN's Root_ck call
        FREE_US(2) |= 0x400;

    case 3:
        Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x10);
        Spd_get(pEm, (ULONG)pEm->pKan_t_ptr, (ULONG)pEm->pSeq_t_ptr, JOINT_FWD);
        Joint_move(pEm, (ULONG)pEm->pKan_t_ptr, (ULONG)pEm->pSeq_t_ptr, JOINT_LATE(JOINT_FWD, 0x100));

        Add_speedXZ(pEm, 0);

        pEm->Timer0--;
        if (!pEm->Timer0)
        {
            pEm->Routine_2 = 0;
            FREE_US(2) &= 0xFBFF;
        }

        if (pEm->L_pl < 3000)
        {
            *(LONG*)&pEm->Routine_0 = 0x101;
            FREE_US(2) &= 0xFBFF;
        }

        if (pEm->L_pl < 7500 && (pEm->Status_flg & STATUS_FLG_ROOT_CK))
        {
            *(LONG*)&pEm->Routine_0 = 0x101;
            FREE_US(2) &= 0xFBFF;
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
    register SHORT Dir0;    // Goto00_ck result: 0 when the player is within 0x400 of pEm's facing
    register SHORT Dir1;    // as Dir0, with a half-angle of 0x200
    register ULONG LL;      // distance to the player (pEm->L_pl)
    register ENEMY_WORK* pPl;   // the player, viewed as an enemy (&G.Player)

    LL = pEm->L_pl;

    pPl = (ENEMY_WORK*)&G.Player;
    Dir0 = Goto00_ck(pEm, pPl->Pos_x, pPl->Pos_z, 0x400);
    Dir1 = Goto00_ck(pEm, pPl->Pos_x, pPl->Pos_z, 0x200);
    Goto00_ck(pEm, pPl->Pos_x, pPl->Pos_z, 0x514);

    // skips these two Em10_mv10 triggers while Free[0x26] is counting down (set by Em10_mv10)
    if (!FREE_UB(0x26))
    {
        if ((pEm->L_spl & 0xC0000000) && (pEm->L_spl & 0x3FFFFFFF) < 2000 && !Goto01_ck(pEm, pEm->Dir_spl, 0x100))
        {
            *(LONG*)&pEm->Routine_0 = 0xE01;
            return;
        }

        if (!FREE_UB(0x26) && !Dir1 && LL < 2000 && pEm->nFloor != pPl->nFloor && !pPl->Damage_cnt)
        {
            *(LONG*)&pEm->Routine_0 = 0xE01;
        }
    }

    if ((pEm->Sce_free0 & 0xC000) && (pEm->Sca_info & 1))
    {
        *(LONG*)&pEm->Routine_0 = 0xA01;
    }

    if (LL < 3500 && Dir0 && (G.Room_player_flg & 0x15) && !(Rnd() & 3))
    {
        *(LONG*)&pEm->Routine_0 = 0xC01;
    }

    if (LL < 2500 && Dir0 && (G.Room_player_flg & 0x17) && !(Rnd() & 1))
    {
        *(LONG*)&pEm->Routine_0 = 0xC01;
    }

    if (pPl->Id != 0xF)
    {
        if (LL < 1200 && !(pPl->Damage_cnt & 0x80) && pEm->nFloor == pPl->nFloor)
        {
            if (!(FREE_US(2) & 0x20))
            {
                if (!Dir_pos_ck((VECTOR*)&pEm->Pos_x, (VECTOR*)&pPl->Pos_x, pEm->Cdir_y + 0x100, 0x100))
                {
                    *(LONG*)&pEm->Routine_0 = 0x301;
                    pPl->Damage_cnt |= 0x80;
                }
            }

            if (!(FREE_US(2) & 0x40))
            {
                if (!Dir_pos_ck((VECTOR*)&pEm->Pos_x, (VECTOR*)&pPl->Pos_x, pEm->Cdir_y - 0x100, 0x100))
                {
                    *(LONG*)&pEm->Routine_0 = 0x301;
                    pPl->Damage_cnt |= 0x80;
                }
            }
        }
    }
    else
    {
        if (!FREE_UB(0x26) && !Dir1 && LL < 2000 && !pPl->Damage_cnt)
        {
            *(LONG*)&pEm->Routine_0 = 0xE01;
        }
    }

    // a player at Life -0x8000 ahead and under 1000: Em10_mv0a from its kneel-down step
    if (pPl->Life == -0x8000 && !Dir1 && LL < 1000)
    {
        *(LONG*)&pEm->Routine_0 = 0x60801;
        pEm->Type |= EM_TYPE_SCE_FLG;
    }
}

static VOID Em10_mv01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register SHORT Dir;     // Goto00's turn step for this frame

    switch (pEm->Routine_2)
    {
    case 0:
        SET_MOVE(pEm, FREE_UB(0), 0, 15);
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
            CHAR _t2 = pEm->Timer2;    // Timer2 before the decrement (the decrement is stored ahead of the test)
            pEm->Timer2 = _t2 - 1;
            if ((SCHAR)_t2 == 0)
            {
                pEm->Timer2 = (Rnd() & 0xF) + 30;
                Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x10);

                if (!FREE_UB(0x21))
                {
                    if (!(Rnd() & 0x1F))
                    {
                        Snd_se_enem(10, pEm);
                        FREE_UB(0x21) = 150;
                    }
                    else if (!(Rnd() & 0x1F))
                    {
                        Snd_se_enem(11, pEm);
                        FREE_UB(0x21) = 150;
                    }
                }
            }
        }

        if (pEm->L_pl < 3000)
        {
            Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x10);
        }

        Spd_get(pEm, (ULONG)pEm->pKan_t_ptr, (ULONG)pEm->pSeq_t_ptr, JOINT_FWD);
        Joint_move(pEm, (ULONG)pEm->pKan_t_ptr, (ULONG)pEm->pSeq_t_ptr, JOINT_LATE(JOINT_FWD, 0x100));

        if ((pEm->Type & TYPE_ZON_FIRE_FLG) || (FREE_US(2) & 0x8000))    // also on Free flag 0x8000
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

        if ((pEm->Type & TYPE_ZON_FIRE_FLG) || (FREE_US(2) & 0x1000))
        {
            if (!(FREE_US(0x1E) & 7) && (FREE_US(2) & 0x800))
            {
                pEm->Cdir_y -= -0x40 + (((Rnd() >> (Rnd() & 3)) & 1) << 7);
                pEm->Life--;

                if (pEm->Life < 0)
                {
                    *(LONG*)&pEm->Routine_0 = (ITEM_10 << 8) | 3;
                    if (FREE_US(2) & 0x1000)
                    {
                        *(LONG*)&pEm->Routine_0 = (ITEM_11 << 8) | 3;
                    }
                    pEm->Damage_no = 4;
                    pEm->Damage_cnt |= 0x80;
                    FREE_US(2) |= 0x2000;
                    return;
                }
            }

            if (FREE_US(2) & 0x1000)
            {
                pEm->Cdir_y -= -0x40 + (Rnd() >> 1);
            }
        }

        if (pEm->L_pl < 2000 && !Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x200) && !(G.Player.Damage_cnt & 0x80))
        {
            *(LONG*)&pEm->Routine_0 = 0x201;
        }

        if ((G.Room_player_flg & 4) && pEm->L_pl < 2500 && !Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x52C))
        {
            *(LONG*)&pEm->Routine_0 = 0x201;
        }
    }
}

static VOID Em10_mv02_br(ENEMY_WORK* pEm)
{
    register SHORT Dir0;    // Goto00_ck result: 0 when the player is within 0x400 of pEm's facing
    register SHORT Dir1;    // as Dir0, with a half-angle of 0x200
    register ULONG LL;      // distance to the player (pEm->L_pl)
    register ENEMY_WORK* pPl;   // the player, viewed as an enemy (&G.Player)
    LL = pEm->L_pl;

    pPl = (ENEMY_WORK*)&G.Player;
    Dir0 = Goto00_ck(pEm, pPl->Pos_x, pPl->Pos_z, 0x400);
    Dir1 = Goto00_ck(pEm, pPl->Pos_x, pPl->Pos_z, 0x200);
    Goto00_ck(pEm, pPl->Pos_x, pPl->Pos_z, 0x514);

    // same guard as Em10_mv01_br (Free[0x26])
    if (!FREE_UB(0x26))
    {
        if ((pEm->L_spl & 0xC0000000) && (pEm->L_spl & 0x3FFFFFFF) < 2000 && !Goto01_ck(pEm, pEm->Dir_spl, 0x100))
        {
            *(LONG*)&pEm->Routine_0 = 0xE01;
            return;
        }

        if (!FREE_UB(0x26) && !Dir1 && LL < 2000 && pEm->nFloor != pPl->nFloor && !pPl->Damage_cnt)
        {
            *(LONG*)&pEm->Routine_0 = 0xE01;
        }
    }

    if ((pEm->Sce_free0 & 0xC000) && (pEm->Sca_info & 1))
    {
        *(LONG*)&pEm->Routine_0 = 0xA01;
    }

    if (LL < 3000 && Dir0 && (G.Room_player_flg & 0x17) && !(Rnd() & 1))
    {
        *(LONG*)&pEm->Routine_0 = 0xC01;
    }

    if (pPl->Id != 0xF)
    {
        if (LL < 1200 && !(pPl->Damage_cnt & 0x80) && pEm->nFloor == pPl->nFloor)
        {
            if (!(FREE_US(2) & 0x20))
            {
                if (!Dir_pos_ck((VECTOR*)&pEm->Pos_x, (VECTOR*)&pPl->Pos_x, pEm->Cdir_y + 0x100, 0x100))
                {
                    *(LONG*)&pEm->Routine_0 = 0x301;
                    pPl->Damage_cnt |= 0x80;
                }
            }

            if (!(FREE_US(2) & 0x40))
            {
                if (!Dir_pos_ck((VECTOR*)&pEm->Pos_x, (VECTOR*)&pPl->Pos_x, pEm->Cdir_y - 0x100, 0x100))
                {
                    *(LONG*)&pEm->Routine_0 = 0x301;
                    pPl->Damage_cnt |= 0x80;
                }
            }
        }
    }
    else
    {
        if (!FREE_UB(0x26) && !Dir1 && LL < 2000 && !pPl->Damage_cnt)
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
        SET_MOVE(pEm, FREE_UB(0) + 4, 0, 15);
        pEm->Routine_2 = 1;

        pEm->Timer0 = (Rnd() & 0x3F) + 180;

        if (!FREE_UB(0x21))
        {
            if (!(Rnd() & 1))
            {
                Snd_se_enem(10, pEm);
            }
            else
            {
                Snd_se_enem(11, pEm);
            }
            FREE_UB(0x21) = 150;
        }

        Spd_get(pEm, (ULONG)pEm->pKan_t_ptr, (ULONG)pEm->pSeq_t_ptr, JOINT_FWD);
        pEm->Move_cnt = Rnd() & 0x1F;
        Spd_get(pEm, (ULONG)pEm->pKan_t_ptr, (ULONG)pEm->pSeq_t_ptr, JOINT_FWD);
        pEm->Timer1 = (Rnd() & 0x1F) + 45;    // counts wall-hit frames until the next turn-away
        pEm->Timer2 = 0;

    case 1:
        if (!*(SCHAR*)&pEm->Timer2)    // turns the other way while Timer2 runs
        {
            Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x10);
        }
        else
        {
            Goto00(pEm, pEm->Dest_x, pEm->Dest_z, -0x10);
            pEm->Timer2--;
        }

        if (pEm->Sca_info & 1)
        {
            if ((USHORT)pEm->Timer1-- == 0)
            {
                pEm->Timer1 = (Rnd() & 0x1F) + 45;
                pEm->Timer2 = (Rnd() & 7) + 5;
            }
        }

        Spd_get(pEm, (ULONG)pEm->pKan_t_ptr, (ULONG)pEm->pSeq_t_ptr, JOINT_FWD);
        Joint_move(pEm, (ULONG)pEm->pKan_t_ptr, (ULONG)pEm->pSeq_t_ptr, JOINT_LATE(JOINT_FWD, 0x100));

        if ((pEm->Type & TYPE_ZON_FIRE_FLG) || (FREE_US(2) & 0x8000))    // also on Free flag 0x8000
        {
            if (pEm->Move_cnt % 3 == 2)
            {
                Em10_seq_sound(pEm);
                Joint_move_skip(pEm, (ULONG)pEm->pSeq_t_ptr);
            }
        }

        Add_speedXZ(pEm, 0);

        if ((pEm->Type & TYPE_ZON_FIRE_FLG) || (FREE_US(2) & 0x1000))
        {
            if (!(FREE_US(0x1E) & 7) && (FREE_US(2) & 0x800))
            {
                pEm->Life--;

                if (pEm->Life < 0)
                {
                    *(LONG*)&pEm->Routine_0 = (ITEM_10 << 8) | 3;
                    if (FREE_US(2) & 0x1000)
                    {
                        *(LONG*)&pEm->Routine_0 = (ITEM_11 << 8) | 3;
                    }
                    pEm->Damage_no = 4;
                    pEm->Damage_cnt |= 0x80;
                    FREE_US(2) |= 0x2000;
                    return;
                }
            }

            if (FREE_US(2) & 0x1000)
            {
                pEm->Cdir_y -= -0x40 + (Rnd() >> 1);
            }
        }

        if ((USHORT)pEm->Timer0-- == 0 || (G.Player.Damage_cnt & 0x80))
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
    // motion number base by row Flg (Id 0x11/0x17 use rows 2/3); only column 0 is read
    UCHAR Em10_mv03_type[4][2] =
    {
        { 11, 11 },    // 0 //
        { 14, 14 },    // 1 //
        { 11, 11 },    // 2 //
        { 14, 14 }     // 3 //
    };
    SVECTOR Sv;                  // Esp_call spawn offset
    register PARTS_W* pP_ptr;    // walking enemy-part pointer, reused per section below
    MATRIX M;                    // unused; reserves a stack slot

    // per row Flg: { Move_cnt on which the bite lands, damage passed to Pl_life_down }
    UCHAR Em10_mv03_atck[4][2] =
    {
        { 16, 20 },    // 0 //
        { 1, 5 },      // 1 //
        { 16, 30 },    // 2 //
        { 1, 10 }      // 3 //
    };
    register ENEMY_WORK* pT;     // another enemy in contact, G.pEnemy[At_em_no]
    register ULONG Flg;          // Flg&1: crawling bite (Type & 1); Flg&2: Id 0x11/0x17 variant
    register ULONG Life_ck;      // Pl_life_down's result (1 = life clamped to 0, 2 = died)
    register ENEMY_WORK* pPl;    // the player, viewed as an enemy (&G.Player)
    register ULONG Up;    // case 8: nonzero makes the zombie fall down

    pPl = (ENEMY_WORK*)&G.Player;
    Flg = pEm->Type & 1;
    if (pEm->Id == 0x17 || pEm->Id == 0x11)
    {
        Flg += 2;
    }

    switch (pEm->Routine_2)
    {
    case 0:
        SET_MOVE(pEm, Em10_mv03_type[Flg][0], 0, 15);
        pEm->Routine_2 = 1;
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x800);

        pPl->pEnemy_ptr = (ULONG*)pEm;
        Set_base_pos(pPl, Kan, Seq, JOINT_FWD);
        *(LONG*)&pPl->Routine_0 = (Cdir_ck(pEm, pPl) << 8) | 5;

        if (Flg & 1)
        {
            pPl->Routine_1 += 2;
        }

        pPl->pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
        pPl->pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;

        pPl->Damage_cnt |= 0x80;

        pEm->Damage_cnt = 0xF;

        pEm->Be_flg |= EM_BE_GRAPPLE_OK;
        pPl->Be_flg |= EM_BE_GRAPPLE_OK;

        if (!FREE_UB(0x21))    // voice only while the cooldown is clear
        {
            if (Rnd() & 1)
            {
                Snd_se_enem(10, pEm);
            }
            else
            {
                Snd_se_enem(11, pEm);
            }
            FREE_UB(0x21) = 150;
        }

        Pad_vib_fade_set(0x14, 0, 0xFA, 0);

    case 1:

        Null_pos_set(pEm, Kan, Seq, JOINT_FWD);

        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
        break;

    case 2:
        SET_MOVE(pEm, Em10_mv03_type[Flg][0] + 1, 0, 0);
        pEm->Routine_2 = 3;
        pEm->Timer0 = 148;

    case 3:

        Null_pos_set(pEm, Kan, Seq, JOINT_FWD);

        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));

        pEm->Timer0 = pEm->Timer0 - 2 - Gacha_ch() * 5;
        if (pEm->Timer0 < 0)
        {
            pEm->Routine_2 = 4;

            pPl->Routine_2 = 4;
        }

        if (pEm->Move_cnt == Em10_mv03_atck[Flg][0])
        {
            Pad_vib_set1(6, 0xFA, 0);
            Pad_vib_set0(0xA, 0);
            Pad_vib_set1(4, 0xFA, 0xF);
            Pad_vib_set0(4, 0xD);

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
                *(LONG*)&G.Player.Routine_0 = (Cdir_ck(pEm, pPl) << 8) | 6;

                G.System_flg |= SYS_DIE_BLOOD;
            }
        }

        break;

    case 4:
        SET_MOVE(pEm, Em10_mv03_type[Flg][0] + 2, 0, 7);
        pEm->Routine_2 = 5;

        pEm->Timer0 = 0;
        pEm->Timer2 = 0;
        Pad_vib_set1(4, 0xFA, 0xA);

    case 5:
        /* the arm-tear (Em10_ude_down) starts only in the upright bite, at random, while
           neither arm flag is set. Free[0x25] bit 1 picks the arm, but the flag recorded is
           the other arm's: bit 1 set detaches parts 12..14 and sets 0x20 (the parts 9..11
           flag), bit 1 clear detaches parts 9..11 and sets 0x40 */
        if (!(FREE_US(2) & 0x60) && pEm->Move_cnt == 3 && !(Flg & 1) && !((Rnd() >> (Rnd() & 3)) & 0xF))
        {
            FREE_UB(0x24) = 1;
            FREE_UB(0x25) = Cdir_ck(pEm, pPl);
            FREE_UB(0x25) |= Rnd() & 2;
            FREE_US(2) |= 0x40;
            if (FREE_UB(0x25) & 2)
            {
                FREE_US(2) &= 0xFFBF;
                FREE_US(2) |= 0x20;
            }
        }

        Null_pos_set(pEm, Kan, Seq, JOINT_FWD);

        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x200));

        if (Flg & 1)
        {
            if ((!(pPl->Id & 1) && pPl->Id < 11) || pPl->Id == 12 || pPl->Id == 13 || pPl->Id == 11)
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

                    Esp_call(ESP_BIT(0x08, ESP_TYPE(0, 0), 0x1000), pEm->Cdir_y, &pP_ptr->Workm, &Sv);

                    Snd_se_enem(2, pEm);
                    Pad_vib_set1(4, 0xFA, 0);
                }
            }
            else
            {
                if (pEm->Move_cnt == 0x1B)
                {
                    FREE_US(2) |= 0x80;

                    Snd_se_enem(8, pEm);
                    Pad_vib_set1(4, 0xFA, 0);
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
                    Esp_call(ESP_BIT(0x00, ESP_TYPE(0, 0), 0x1000), pEm->Cdir_y + (Rnd() << 2) - 0x200, &pP_ptr->Workm, &Sv);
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
        FREE_US(2) &= 0xFFFB;
        pEm->Be_flg &= ~(EM_BE_HIT_PART0 | EM_BE_HIT_PART1);
        pEm->Be_flg |= EM_BE_HIT_PART0;
        pEm->Damage_cnt |= 0x80;

        break;

    case 7:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        pEm->Routine_2 = 8;

    case 8:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x200));

        pEm->Spd_x -= 30;

        Add_speedXZ(pEm, 0);

        /* at frame 0x16 the zombie usually falls down (about 15 in 16); when
           G.SaveData.Sce_timer == 3 the chance is about 1 in 4 */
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
            FREE_UB(0xB) = (Rnd() & 0xF) + 0x10;

            FREE_US(2) &= 0xFFF7;

            pEm->Timer2 = 1;
            FREE_US(2) &= 0xFFFF;    // clears nothing, here and below
            FREE_US(2) |= 4;
            SET_MOVE(pEm, 2, (SCHAR)pEm->Timer2 * 10 + 10, 10);
            pEm->Routine_2 = 1;
            FREE_US(2) &= 0xFFFF;

            FREE_US(2) |= 0x202;
            pEm->Be_flg &= ~(EM_BE_HIT_PART0 | EM_BE_HIT_PART1);
            pEm->Be_flg |= EM_BE_HIT_PART0;
            pEm->Damage_cnt |= 0x80;
            FREE_UB(0xA) = 0;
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

            if ((pT->Id & 0x10) && pT->Life >= 0 && !(pT->Type & 1) && !pT->Damage_cnt && !(FREE_US_P(pT,2) & 8) && !(pT->Type & 0x2000))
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
    register ULONG LL;        // distance to the player (pEm->L_pl)
    register ENEMY_WORK* pPl; // the player, viewed as an enemy (&G.Player)
    LL = pEm->L_pl;
    pPl = (ENEMY_WORK*)&G.Player;
    Goto00_ck(pEm, pPl->Pos_x, pPl->Pos_z, 0x400);     // result unused; Goto00_ck only computes a turn step, pEm is not turned
    Goto00_ck(pEm, pPl->Pos_x, pPl->Pos_z, 0x100);     // result unused, as above
    if (LL < 1300 && !(pPl->Damage_cnt & 0x80) && pEm->nFloor == pPl->nFloor)
    {
        if (!(FREE_US(2) & 0x20))
        {
            if (!Dir_pos_ck((VECTOR*)&pEm->Pos_x, (VECTOR*)&pPl->Pos_x, pEm->Cdir_y + 0x100, 0x100))
            {
                *(LONG*)&pEm->Routine_0 = 0x101;
                pPl->Damage_cnt |= 0x80;
            }
        }
        if (!(FREE_US(2) & 0x40))
        {
            if (!Dir_pos_ck((VECTOR*)&pEm->Pos_x, (VECTOR*)&pPl->Pos_x, pEm->Cdir_y - 0x100, 0x100))
            {
                *(LONG*)&pEm->Routine_0 = 0x101;
                pPl->Damage_cnt |= 0x80;
            }
        }
    }
}

static VOID Em10_mv04(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case 0:
        SET_MOVE(pEm, 5, 0, 15);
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
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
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

    SVECTOR Sv;    // Esp_call spawn offset
    register PARTS_W* pP_ptr;    // part whose world matrix anchors the effect

    // frames to stay down, picked at random in case 2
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

        FREE_US(2) &= 0xFFFB;
        if (*(SCHAR*)&pEm->Timer2)
        {
            FREE_US(2) |= 4;
        }

        SET_MOVE(pEm, Em10_mv06_mot[0][(SCHAR)pEm->Timer2], (SCHAR)pEm->Timer2 * 5 + 10, 15);
        pEm->Routine_2 = 1;

        FREE_US(2) |= 0x200;

        FREE_US(2) |= 2;

        pEm->Be_flg &= ~(EM_BE_HIT_PART0 | EM_BE_HIT_PART1);
        pEm->Be_flg |= EM_BE_HIT_PART0;

        pEm->Damage_cnt |= 0x80;
        FREE_UB(0xA) = 0;

        pEm->Timer3 = 0;

        pEm->Type |= 0x2000;

        if (!FREE_UB(0x21))
        {
            if (Rnd() & 1)
            {
                Snd_se_enem(12, pEm);
            }
            else
            {
                Snd_se_enem(13, pEm);
            }
            FREE_UB(0x21) = 150;
        }
        pEm->Timer0 = 0;

        pEm->Spd_x = 11;

    case 1:
        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));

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
        SET_MOVE(pEm, Em10_mv06_mot[1][(SCHAR)pEm->Timer2], 0, 15);

        pEm->Timer1 = Em10_mv06_timer[(Rnd() >> (Rnd() & 3)) & 0xF] + (Rnd() & 0xF);

        pEm->Damage_cnt &= 0x7F;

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
            pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
        }

        goto wait_countdown;    // case 3 skips the block below; cases 4 and 5 are entered directly by the switch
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
        wait_countdown: switch (0) default: ;    // countdown shared by cases 3 to 5; the empty switch is part of the code shape needed to match
        if ((USHORT)pEm->Timer1-- == 0)
        {
            pEm->Routine_2 = 6;

            break;
        }
        break;
    case 6:
        SET_MOVE(pEm, Em10_mv06_mot[2][(SCHAR)pEm->Timer2], 0, 15);
        pEm->Routine_2 = 7;

        FREE_US(2) |= 0x10;

        FREE_UB(0x1C) = 1;
        if (FREE_US(2) & 4)
        {
            FREE_UB(0x1C) = 0;
        }

        if (pEm->Timer3 == 1)
        {
            pP_ptr = pEm->pSin_parts_ptr;
            Sv.vx = 0;
            Sv.vy = 0;
            Sv.vz = 0;
            Esp_call(ESP_BIT(0x00, ESP_TYPE(0, 0), 0x1F40), pEm->Cdir_y, &pP_ptr->Workm, &Sv);
        }

        if (!FREE_UB(0x21) && !(Rnd() & 3))
        {
            Snd_se_enem(11, pEm);
            FREE_UB(0x21) = 150;
        }

        FREE_US(2) &= 0xFDFF;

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
        if (pEm->Atd[0].Ofs_y > -1500)    // raises the hitbox height back by 10 per frame
        {
            pEm->Atd[0].Ofs_y -= 10;
            pEm->Atd[0].At_h += 10;
        }

        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100)))
        {
            FREE_US(2) &= 0xFFEF;
            pEm->Routine_2 = 8;
            FREE_US(2) &= 0xFFFD;
        }

        if (pEm->Move_cnt == 0x37)
        {
            pEm->Be_flg |= (EM_BE_HIT_PART0 | EM_BE_HIT_PART1);
        }

        break;

    case 8:
        pEm->Damage_cnt &= 0x7F;
        *(LONG*)&pEm->Routine_0 = 0x101;

        pEm->Be_flg |= (EM_BE_HIT_PART0 | EM_BE_HIT_PART1);

        pEm->Type &= 0xDFFF;

        FREE_US(2) &= 0xFFEF;
        FREE_US(2) &= 0xFFFD;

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
        SET_MOVE(pEm, 23, 0, 0);
        if (FREE_US(2) & 4)
        {
            SET_MOVE(pEm, 22, 0, 0);
        }

        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));

        pEm->Routine_2 = 1;

        pEm->Damage_cnt |= 0x80;

        pEm->Neck_flg |= NECK_FLG_DISABLE;

    case 1:
        if (!(pEm->Type & EM_TYPE_SCE_FLG))
        {
            pEm->Routine_2 = 2;
        }

        break;

    case 2:
        SET_MOVE(pEm, 8, Rnd() & 0xF, 15);
        if (FREE_US(2) & 4)
        {
            SET_MOVE(pEm, 9, Rnd() & 0xF, 15);
        }

        pEm->Routine_2 = 3;

        if (!FREE_UB(0x21))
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
            FREE_UB(0x21) = 150;
        }

    case 3:
        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
        break;

    case 4:
        pEm->Damage_cnt &= 0x7F;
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
        SET_MOVE(pEm, 24, 0, 15);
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

        pEm->Damage_cnt |= 0x80;

    case 1:
        Null_pos_set(pEm, Kan, Seq, JOINT_FWD);

        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
        break;

    case 2:
        *(LONG*)&pEm->Routine_0 = 0x801;
        pEm->Type |= EM_TYPE_SCE_FLG;
    }
}

static VOID Em10_mv09_br(ENEMY_WORK* pEm)
{
    register SHORT Dir0;    // Goto00_ck result for a half-angle of 0x400; not used
    register SHORT Dir1;    // Goto00_ck result: 0 when the player is within 0x200 of pEm's facing
    register ULONG LL;      // distance to the player (pEm->L_pl)
    register ENEMY_WORK* pPl;   // the player, viewed as an enemy (&G.Player)
    LL = pEm->L_pl;
    pPl = (ENEMY_WORK*)&G.Player;
    Dir0 = Goto00_ck(pEm, pPl->Pos_x, pPl->Pos_z, 0x400);
    Dir1 = Goto00_ck(pEm, pPl->Pos_x, pPl->Pos_z, 0x200);
    if (!Dir1 && LL < 1300 && !(pPl->Damage_cnt & 0x80) && (pEm->Status_flg & STATUS_FLG_ROOT_CK) && pEm->nFloor == pPl->nFloor)
    {
        *(LONG*)&pEm->Routine_0 = 0x101;
        pPl->Damage_cnt |= 0x80;
    }
}

static VOID Em10_mv09(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;   // unused

    switch (pEm->Routine_2)
    {
    case 0:
        pEm->Routine_2 = 1;
        SET_MOVE(pEm, 23, 0, 0);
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

    SVECTOR Sv;    // Esp_call spawn offset
    register PARTS_W* pP_ptr;    // part whose world matrix anchors the effect

    switch (pEm->Routine_2)
    {
    case 0:
        pEm->Routine_2 = 1;
        SET_MOVE(pEm, Em10_mv0a_mot[Rnd() & 7], 0, 7);

        pEm->Damage_cnt |= 0x80;

    case 1:
        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x200));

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
            Esp_call(ESP_BIT(0x00, ESP_TYPE(0, 0), 0x13D0), Rnd() << 4, &pP_ptr->Workm, &Sv);
        }

        if (!(pEm->Type & EM_TYPE_SCE_FLG))
        {
            pEm->Routine_2 = 3;
        }

        break;

    case 2:
        SET_MOVE(pEm, Em10_mv0a_mot[Rnd() & 7], 3, 0);
        pEm->Routine_2 = 1;
        break;

    case 3:
        pEm->Routine_2 = 4;
        SET_MOVE(pEm, 21, 0, 15);
        pEm->Damage_cnt &= 0x7F;

        FREE_US(2) |= 0x10;
        FREE_UB(0x1C) = 2;

        if (!FREE_UB(0x21))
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
            FREE_UB(0x21) = 150;
        }

    case 4:
        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100)))
        {
            FREE_US(2) &= 0xFFEF;
            pEm->Routine_2 = 5;
        }

        break;

    case 5:
        pEm->Damage_cnt &= 0x7F;
        *(LONG*)&pEm->Routine_0 = 0x101;
        FREE_US(2) &= 0xFFEF;

        break;

    case 6:
        pEm->Routine_2 = 7;
        SET_MOVE(pEm, 21, Rnd() & 7, 15);

    case 7:
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x10);
        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_REV, 0x100));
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
        SET_MOVE(pEm, Em10_mv0b_mot[pEm->Timer3][(SCHAR)pEm->Timer2], Rnd() & 3, 0);
        if (pEm->Timer3 && *(SCHAR*)&pEm->Timer2)
        {
            pEm->Move_cnt = (Rnd() & 3) + 0x14;
        }

        pEm->Routine_2 = 1;

        pEm->Spd_x = 400;
        pEm->Spd_z = 0;

        pEm->Timer0 = pEm->Timer3 * 0x800;

        FREE_US(2) &= 0xFFEF;
        FREE_US(2) |= 8;

        pEm->Timer1 = 0;

        if (!FREE_UB(0x21) && (Rnd() & 1))
        {
            Snd_se_enem(12, pEm);
            FREE_UB(0x21) = 150;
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
            FREE_UB(0xB) = (Rnd() & 0xF) + 0x10;

            FREE_US(2) &= 0xFFF7;

            *(SCHAR*)&pEm->Timer2 = pEm->Timer3;

            FREE_US(2) &= 0xFFFB;
            if (*(SCHAR*)&pEm->Timer2)
            {
                FREE_US(2) |= 4;
            }
            SET_MOVE(pEm, Em10_mv06_mot[0][(SCHAR)pEm->Timer2], (SCHAR)pEm->Timer2 * 5 + 10, 15);
            pEm->Routine_2 = 1;

            FREE_US(2) |= 0x200;

            FREE_US(2) |= 2;

            pEm->Be_flg &= ~(EM_BE_HIT_PART0 | EM_BE_HIT_PART1);
            pEm->Be_flg |= EM_BE_HIT_PART0;

            pEm->Damage_cnt |= 0x80;
            FREE_UB(0xA) = 0;

            pEm->Timer3 = 0;

            pEm->Type |= 0x2000;

            if (!FREE_UB(0x21))
            {
                if (Rnd() & 1)
                {
                    Snd_se_enem(12, pEm);
                }
                else
                {
                    Snd_se_enem(13, pEm);
                }
                FREE_UB(0x21) = 150;
            }
            pEm->Timer0 = 0;
            break;
        }

        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
        break;

    case 2:
        *(LONG*)&pEm->Routine_0 = 0x101;

        FREE_US(2) &= 0xFFF7;
    }
}

static VOID Em10_mv0c_br(ENEMY_WORK* pEm)
{
}

static VOID Em10_mv0c(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    UCHAR Em10_mv0c_mot[3] = { 0, 2, 4 };    // motion id base, indexed by Timer2
    register SHORT Dir;     // this frame's turn step toward Sce_free0's direction, 0 once facing it

    pEm->Sce_free1 |= 0x4000;

    switch (pEm->Routine_2)
    {
    case 0:
        SET_MOVE(pEm, FREE_UB(0), Rnd() & 3, 15);
        pEm->Routine_2 = 1;

        pEm->Timer2 = 0;
        if (pEm->Sce_free0 & 0x4000)
        {
            pEm->Timer2 = (Rnd() & 1) + 1;
        }

    case 1:
        Joint_move(pEm, (ULONG)pEm->pKan_t_ptr, (ULONG)pEm->pSeq_t_ptr, JOINT_LATE(JOINT_FWD, 0x100));

        Dir = Goto01_ck(pEm, pEm->Sce_free0 & 0xFFF, 0x20);
        pEm->Cdir_y += Dir;
        if (!Dir)
        {
            pEm->Routine_2 = 2;
        }

        break;

    case 2:
        SET_MOVE(pEm, Em10_mv0c_mot[(SCHAR)pEm->Timer2] + (Rnd() & 1), Rnd() & 7, 15);
        pEm->Routine_2 = 3;
        pEm->Timer0 = (Rnd() & 0x7F) + 60;

    case 3:
        if (Joint_move(pEm, (ULONG)pEm->pRoom_kan_t_ptr, (ULONG)pEm->pRoom_seq_t_ptr, JOINT_LATE(JOINT_FWD, 0x100)))
        {
            SET_MOVE(pEm, Em10_mv0c_mot[(SCHAR)pEm->Timer2] + (Rnd() & 1), Rnd() & 7, 15);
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
    register SHORT Dir;     // nonzero when the player is not within 0x100 of pEm's facing

    switch (pEm->Routine_2)
    {
    case 0:
        SET_MOVE(pEm, 10, 0, 15);
        pEm->Routine_2 = 1;
        Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x80);

        pEm->Timer0 = 0;

        FREE_US(2) &= 0xFFFB;

        FREE_US(2) |= 2;

        pEm->Be_flg &= ~(EM_BE_HIT_PART0 | EM_BE_HIT_PART1);
        pEm->Be_flg |= EM_BE_HIT_PART0;

        pEm->Damage_cnt |= 0x80;
        FREE_UB(0xA) = 0;

        pEm->Timer3 = 0;

        pEm->Type |= 0x2000;

        if (!FREE_UB(0x21))
        {
            if (Rnd() & 1)
            {
                Snd_se_enem(10, pEm);
            }
            else
            {
                Snd_se_enem(11, pEm);
            }
            FREE_UB(0x21) = 150;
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

        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
        Add_speedXZ(pEm, 0);

        if (pEm->Move_cnt >= 18)
        {
            Dir = Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x100);

            if (!Dir && pEm->L_pl < 1800 && !(G.Player.Damage_cnt & 0x80) && pEm->nFloor == G.Player.nFloor)
            {
                pEm->Type &= 0xFFC0;
                pEm->Type |= 1;
                *(LONG*)&pEm->Routine_0 = 0x101;
                G.Player.Damage_cnt |= 0x80;
            }
            break;
        }
        Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x10);

        break;

    case 2:
        *(LONG*)&pEm->Routine_0 = 0x20501;
        FREE_UB(0xB) = (Rnd() & 0xF) + 0x10;
        pEm->Timer2 = 0;
    }
}

static VOID Em10_mv0e_br(ENEMY_WORK* pEm)
{
    register ENEMY_WORK* pPl;  // the player, viewed as an enemy (&G.Player)
    register LONG Flg;         // true when the grab conditions below are met
    register ULONG LL;         // distance to the player (pEm->L_pl)

    pPl = (ENEMY_WORK*)&G.Player;
    LL = pEm->L_pl;

    Flg = pEm->Routine_2 == 3 && LL < 1300 && !(G.Player.Damage_cnt & 0x80) && pEm->Move_cnt < 11 && pEm->nFloor == G.Player.nFloor && G.Player.Id != 15;
    if (Flg)
    {
        if (!(FREE_US(2) & 0x20))
        {
            if (!Dir_pos_ck((VECTOR*)&pEm->Pos_x, (VECTOR*)&pPl->Pos_x, pEm->Cdir_y + 0x100, 0x100))
            {
                *(LONG*)&pEm->Routine_0 = 0x301;
                pPl->Damage_cnt |= 0x80;
            }
        }

        if (!(FREE_US(2) & 0x40))
        {
            if (!Dir_pos_ck((VECTOR*)&pEm->Pos_x, (VECTOR*)&pPl->Pos_x, pEm->Cdir_y - 0x100, 0x100))
            {
                *(LONG*)&pEm->Routine_0 = 0x301;
                pPl->Damage_cnt |= 0x80;
            }
        }
    }
}

static VOID Em10_mv0e(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    // cases 1 and 3 read the player through a pointer to G.Player
    register ENEMY_WORK* pPl;    // the player, viewed as an enemy

    pPl = (ENEMY_WORK*)&G.Player;

    switch (pEm->Routine_2)
    {
    case 0:
        SET_MOVE(pEm, 25, 0, 7);
        pEm->Routine_2 = 1;
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x20);

        pEm->Timer0 = Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0xBE);

        if (!FREE_UB(0x21))
        {
            Snd_se_enem(10, pEm);
            FREE_UB(0x21) = 150;
        }

        pEm->Spd_x = 11;

    case 1:
        if (!Goto00_ck(pEm, pPl->Pos_x, pPl->Pos_z, 0x140))
        {
            pEm->Timer0 = 0;
            pEm->Routine_2 = 2;
        }

        pEm->Cdir_y += pEm->Timer0;

        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x200)))
        {
            pEm->Routine_2 = 2;
        }

        break;

    case 2:
        SET_MOVE(pEm, 27, 0, 7);
        pEm->Routine_2 = 3;

    case 3:
        Goto00(pEm, pPl->Pos_x, pPl->Pos_z, 0x20);
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x200)))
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
    register PARTS_W* pP_ptr;   // walking enemy-part pointer, reused per part below
    SVECTOR Sv;                 // unused; reserves a stack slot
    register ULONG Tex;         // Id 0x1F texture variant; stays unset if Model_type has bits in 0xC0 but none in 0x3F
    register ULONG i;           // part-reset loop counter (pEm->Parts_num)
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
    pEm->Sce_flg = 0;
    pEm->Down_cnt = 0;
    pEm->Damage_cnt = 0;

    pEm->Life = Em10_life[Rnd() & 0xF];
    pEm->D_life_u = 13;
    pEm->D_life_c = 13;
    pEm->D_life_d = 13;

    FREE_UB(0) = Em10_walk_no[Rnd() & 7];
    FREE_US(2) = 0;
    FREE_UB(1) = 0;
    FREE_UB(0xA) = 0;
    FREE_UB(0xB) = (Rnd() & 0xF) + 0x10;
    FREE_UB(0x18) = 0;
    FREE_UB(0x19) = 0;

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

    if (pEm->Id == 0x13)
    {
        pEm->Parts0_pos_y = 0xE66;
    }
    if (pEm->Id == 0x1E)
    {
        pEm->Parts0_pos_y = 0xE66;
    }

    SET_MOVE(pEm, 1, 0, 0);
    Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));

    if ((pEm->Type & 0x3F) == 6)
    {
        *(LONG*)&pEm->Routine_0 = 0x101;
    }

    if (pEm->Id == 0x1F)
    {
        if (!(pEm->Model_type & 0xC0))
        {
            Tex = Rnd() % 3 + 1;
        }

        if (pEm->Model_type & 0x3F)
        {
            Tex = pEm->Model_type & 0x3F;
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
        *(LONG*)&pP_ptr->Workm.m[0][0] = 0x1000;
        *(LONG*)&pP_ptr->Workm.m[0][2] = 0;
        *(LONG*)&pP_ptr->Workm.m[1][1] = 0x1000;
        *(LONG*)&pP_ptr->Workm.m[2][0] = 0;
        *(LONG*)&pP_ptr->Workm.m[2][2] = 0x1000;
        pP_ptr->Workm.t[0] = 0;
        pP_ptr->Workm.t[1] = 0;
        pP_ptr->Workm.t[2] = 0;
        *(LONG*)&pP_ptr->M[0][0] = 0x1000;
        *(LONG*)&pP_ptr->M[0][2] = 0;
        *(LONG*)&pP_ptr->M[1][1] = 0x1000;
        *(LONG*)&pP_ptr->M[2][0] = 0;
        *(LONG*)&pP_ptr->M[2][2] = 0x1000;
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
    register PARTS_W* pP_ptr;    // part whose world matrix anchors the effect

    switch (pEm->Routine_2)
    {
    case 0:
        SET_MOVE(pEm, 17, 0, 15);
        pEm->Routine_2 = 1;

        pEm->Spd_x = 11;

    case 1:
        if (pEm->Move_cnt == 10)
        {
            pP_ptr = &pEm->pSin_parts_ptr[8];
            Esp_call(ESP_BIT(0x0A, ESP_TYPE(0, 0), 0x1000), pEm->Cdir_y, &pP_ptr->Workm, 0);
            Snd_se_enem(5, pEm);
        }

        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100)))
        {
            *(LONG*)&pEm->Routine_0 = 1;
            FREE_UB(0x26) = 60;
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
        SET_MOVE(pEm, 0, 0, 0);
        Joint_move(pEm, (ULONG)pEm->pRoom_kan_t_ptr, (ULONG)pEm->pRoom_seq_t_ptr, JOINT_LATE(JOINT_FWD, 0x100));

        if (pEm->Sce_free0 & 1)
        {
            pEm->Routine_2 = 1;

            SET_MOVE(pEm, 0, 0, 0);
        }
        break;

    case 1:
        Spd_get(pEm, (ULONG)pEm->pRoom_kan_t_ptr, (ULONG)pEm->pRoom_seq_t_ptr, JOINT_FWD);

        if (Joint_move(pEm, (ULONG)pEm->pRoom_kan_t_ptr, (ULONG)pEm->pRoom_seq_t_ptr, JOINT_LATE(JOINT_FWD, 0x100)))
        {
            pEm->Damage_cnt &= 0x7F;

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
    register PARTS_W* pP_ptr;      // effect anchor part, later the torn arm's parts
    SVECTOR Sv;                     // Esp_call spawn offset
    register PARTS_W* pS_ptr;       // pSin_parts_ptr[15], whose model can replace the torn arm's first part
    register LONG Lim;    // Free[0xB] damage threshold

    if (G.Player.Routine_0 == 5 && G.Player.pEnemy_ptr == (ULONG*)pEm)
    {
        *(LONG*)&G.Player.Routine_0 = 1;
        G.Player.Damage_cnt &= 0x7F;
        G.Player.Neck_flg &= ~(NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH);

        pEm->Be_flg &= ~(EM_BE_FALLING | EM_BE_GRAPPLE_OK);
        G.Player.Be_flg &= ~(EM_BE_FALLING | EM_BE_GRAPPLE_OK);
    }

    if (pEm->Type & 1)
    {
        Em10_haidm[pEm->Routine_1 - 1](pEm, Kan, Seq);
        return;
    }

    if (FREE_US(2) & 0x10)
    {
        Em10_dm07(pEm, Kan, Seq);
        return;
    }

    Lim = 0;    // threshold 0x17 for Type 0x40 unless Routine_1 == 1
    if (pEm->Type & 0x40)
    {
        Lim = (pEm->Routine_1 != ITEM_01) ? 0x17 : 0;
    }
    if (!pEm->Routine_2 && FREE_SB(0xB) <= Lim)
    {
        if (FREE_UB(0xA) == 1 || pEm->Routine_1 == ITEM_01)
        {
            FREE_UB(0xA) = 1;
            *(LONG*)&pEm->Routine_0 = 0x501;
            FREE_UB(0xB) = (Rnd() & 0xF) + 0x10;
            if (!(pEm->Damage_no % 3))
            {
                pP_ptr = &pEm->pSin_parts_ptr[1];
                Sv.vx = 0;
                Sv.vy = 800;
                Sv.vz = 0;
                Esp_call(ESP_BIT(0x00, ESP_TYPE(0, 0), 0x17D0), pEm->Cdir_y, &pP_ptr->Workm, &Sv);
            }
            else
            {
                pP_ptr = &pEm->pSin_parts_ptr[8];
                Sv.vx = pP_ptr->Pos_x;
                Sv.vy = pP_ptr->Pos_y + 500;
                Sv.vz = pP_ptr->Pos_z;
                pP_ptr = pEm->pSin_parts_ptr;
                Esp_call(ESP_BIT(0x00, ESP_TYPE(0, 0), 0x1000), pEm->Cdir_y, &pP_ptr->Workm, &Sv);
            }
            return;
        }

        FREE_UB(0xA) = 1;
    }

    if (FREE_US(2) & 2)
    {
        pEm->Timer3 = 1;
        *(LONG*)&pEm->Routine_0 = 0x60501;

        if (pEm->Routine_1 == ITEM_10 && !(pEm->Type & TYPE_ZON_FIRE_FLG))
        {
            Em10_Firedm(pEm);
            FREE_US(2) |= 0x800;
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
            if (!(pEm->Type & TYPE_ZON_FIRE_FLG) && FREE_UB(0x22) >= 9)
            {
                Em10_Firedm(pEm);
                FREE_US(2) |= 0x800;
            }

            FREE_UB(0x22)++;
        }

        return;
    }

    if (!(FREE_US(2) & 0x60) && pEm->D_life_c < 0 && (pEm->Damage_flg & (DAMAGE_FLG_HIT_LEFT | DAMAGE_FLG_HIT_RIGHT)))
    {
        Snd_se_enem(9, pEm);

        if (pEm->Damage_flg & DAMAGE_FLG_HIT_RIGHT)
        {
            pP_ptr = &pEm->pSin_parts_ptr[12];
            FREE_US(2) |= 0x40;
        }
        else
        {
            pP_ptr = &pEm->pSin_parts_ptr[9];
            FREE_US(2) |= 0x20;
        }

        if ((Rnd() & 1) && pEm->Id != 30)    // not for Id 30
        {
            pS_ptr = &pEm->pSin_parts_ptr[15];
            pP_ptr->pTmd = pS_ptr->pTmd;
            pP_ptr->pTmd2 = pS_ptr->pTmd2;
            pP_ptr->pPacket = pS_ptr->pPacket;
            pP_ptr->pPacket2 = pS_ptr->pPacket2;
        }

        Esp_call(ESP_BIT(0x00, ESP_TYPE(0, 0), 0x1F40), Rnd() << 4, &pP_ptr->Workm, 0);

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
        Esp_call(ESP_BIT(0x00, ESP_TYPE(0, 0), 0x1B58), Rnd() << 4, &pP_ptr->Workm, 0);
    }

    Em10_dm[pEm->Routine_1 - 1][pEm->Damage_no](pEm, Kan, Seq);
}

static VOID Em10_dm00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;    // walking enemy-part pointer, reused per section below
    SVECTOR Sv;                   // Esp_call spawn offset / tilt rotation source
    MATRIX M;                     // tilt rotation applied to successive parts
    VECTOR V;                     // unused; reserves a stack slot
    register SHORT Dir;           // 0, or 0x800 for a front hit: subtracted from the Esp_call direction
    register UCHAR Cnt;            // Move_cnt, saved around a Spd_get at frame 0 and restored
    register ULONG LL;             // distance to the player (pEm->L_pl)

    LL = pEm->L_pl;

    if (FREE_UB(0xA) == 1)
    {
        Em10_dm01(pEm, Kan, Seq);
        return;
    }

    switch (pEm->Routine_2)
    {
    case 0:
        if (FREE_UB(0) != pEm->Move_no)
        {
            SET_MOVE(pEm, FREE_UB(0), 0, 15);
        }

        if (!FREE_UB(0x21))
        {
            if (!(Rnd() & 1))
            {
                Snd_se_enem(12, pEm);
            }
            else
            {
                Snd_se_enem(11, pEm);
            }
            FREE_UB(0x21) = 150;
        }

        pEm->Timer3 = 24;

        if (pEm->Routine_1 == ITEM_16)
        {
            if (!(pEm->Type & TYPE_ZON_FIRE_FLG) && FREE_UB(0x22) >= 9)
            {
                Em10_Firedm(pEm);
                FREE_US(2) |= 0x800;
            }

            FREE_UB(0x22)++;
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

        FREE_UB(0xB) -= Em10_dm00_usonum[pEm->Routine_1 - 1];
        if (!(pEm->Type & 0x40) && FREE_SB(0xB) <= 0 && pEm->Life > 80)
        {
            FREE_UB(0xB) = (Rnd() & 0xF) + 16;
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
                Esp_call(ESP_BIT(0x00, ESP_TYPE(0, 0), 0x17D0), pEm->Cdir_y - Dir, &pP_ptr->Workm, &Sv);
            }
            else
            {
                pP_ptr = &pEm->pSin_parts_ptr[1];
                Sv.vx = 0;
                Sv.vy = 800;
                Sv.vz = 0;
                Esp_call(ESP_BIT(0x00, ESP_TYPE(0, 0), 0x17D0), pEm->Cdir_y - Dir, &pP_ptr->Workm, &Sv);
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

        Joint_move(pEm, (ULONG)pEm->pKan_t_ptr, (ULONG)pEm->pSeq_t_ptr, JOINT_LATE(JOINT_FWD, 0x100));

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

        Joint_move(pEm, (ULONG)pEm->pKan_t_ptr, (ULONG)pEm->pSeq_t_ptr, JOINT_LATE(JOINT_FWD, 0x100));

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

        if (LL < 1300 && !(G.Player.Damage_cnt & 0x80) && pEm->nFloor == G.Player.nFloor && !(G.pEnemy[1]->Be_flg & EM_BE_ENABLED))
        {
            if (!(FREE_US(2) & 0x20))
            {
                if (!Dir_pos_ck((VECTOR*)&pEm->Pos_x, (VECTOR*)&G.Player.Pos_x, pEm->Cdir_y + 0x100, 0x120))
                {
                    *(LONG*)&pEm->Routine_0 = 0x301;
                }
            }

            if (!(FREE_US(2) & 0x40))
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

        if (!Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x200) && pEm->L_pl < 4000 && !(G.Player.Damage_cnt & 0x80) && !(Rnd() & 0xF))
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

        if (FREE_UB(0) == pEm->Move_no)
        {
            *(LONG*)&pEm->Routine_0 = 0x10101;

            pEm->Timer3 = (Rnd() & 0xF) * 2;
            pEm->Timer0 = 30;
            pEm->Timer2 = (Rnd() & 0x1F) + 30;

            pEm->Timer1 = Rnd() + 300;
        }
    }

    if (FREE_UB(0) == pEm->Move_no)
    {
        Add_speedXZ(pEm, 0);
    }
}

static VOID Em10_dm01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    SHORT Spd[2] = { -450, 0 };          // launch x-speed, indexed by DAMAGE_FLG_HIT_FRONT
    register PARTS_W* pP_ptr;            // walking enemy-part pointer, reused per section below
    SVECTOR Sv;                          // Esp_call spawn offset (blood/arm-loss effects)
    register SHORT Dir;                  // reused: Move_no side offset, then Esp_call angle offset, then a random pick

    switch (pEm->Routine_2)
    {
    case 0:
        Dir = pEm->Damage_flg & DAMAGE_FLG_HIT_FRONT;
        SET_MOVE(pEm, 4 - (Dir = Dir != 0), 0, 3);
        pEm->Routine_2 = 1;
        pEm->Timer1 = 10;

        pEm->Spd_x = Spd[(pEm->Damage_flg >> 5) & 1];    // bit 5 == DAMAGE_FLG_HIT_FRONT
        pEm->Spd_z = 0;
        Add_speedXZ(pEm, 0);

        Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x10);

        if (!FREE_UB(0x21))
        {
            if (Rnd() & 1)
            {
                Snd_se_enem(12, pEm);
            }
            else
            {
                Snd_se_enem(13, pEm);
            }
            FREE_UB(0x21) = 150;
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
            Esp_call(ESP_BIT(0x00, ESP_TYPE(0, 0), 0x17D0), pEm->Cdir_y - Dir, &pP_ptr->Workm, &Sv);
        }
        else
        {
            pP_ptr = &pEm->pSin_parts_ptr[1];
            Sv.vx = 0;
            Sv.vy = 800;
            Sv.vz = 0;
            Esp_call(ESP_BIT(0x00, ESP_TYPE(0, 0), 0x17D0), pEm->Cdir_y - Dir, &pP_ptr->Workm, &Sv);
            pEm->Timer2 = 0;
        }

        if (pEm->Routine_1 == ITEM_10 && !(pEm->Type & TYPE_ZON_FIRE_FLG))
        {
            Em10_Firedm(pEm);
            FREE_US(2) |= 0x800;
        }

        if (pEm->Routine_1 == ITEM_11)
        {
            if (!(FREE_US(2) & 0x1000) && !(Rnd() & 1))
            {
                Dir = Rnd() >> (Rnd() & 3);
                FREE_US(2) |= 0x20;
                if (Dir & 1)
                {
                    FREE_US(2) &= 0xFFDF;
                    FREE_US(2) |= 0x40;
                }

                pP_ptr = &pEm->pSin_parts_ptr[(Dir & 1) * 3 + 10];
                pP_ptr->Be_flg |= 0x10;
                pP_ptr->Free[0] = 0;
                pP_ptr->Free[1] = 0;
                pP_ptr->Free[3] = 0x8032;
                ((UCHAR*)pP_ptr->Free)[4] = 5;
                ((UCHAR*)pP_ptr->Free)[5] = 5;
                pP_ptr->Poly_rgb = 0x304040;
                Esp_call(ESP_BIT(0x04, ESP_TYPE(7, 1), 0xBB8), pEm->Cdir_y, &pP_ptr->Workm, 0);
                pP_ptr++;
                pP_ptr->Be_flg |= 0x10;
                pP_ptr->Free[0] = 0;
                pP_ptr->Free[1] = 0;
                pP_ptr->Free[3] = 0x8032;
                ((UCHAR*)pP_ptr->Free)[4] = 5;
                ((UCHAR*)pP_ptr->Free)[5] = 5;
                pP_ptr->Poly_rgb = 0x304040;
                Esp_call(ESP_BIT(0x04, ESP_TYPE(7, 1), 0x7D0), pEm->Cdir_y, &pP_ptr->Workm, 0);
            }

            Em10_Ryudm(pEm);
        }

    case 1:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x400));
        Add_speedXZ(pEm, 0);

        if (pEm->Timer1 && *(SCHAR*)&pEm->Timer2)
        {
            if (!(pEm->Timer1 & 1))
            {
                pP_ptr = pEm->pSin_parts_ptr;

                if (!FREE_UB(0xA))
                {
                    Esp_call(ESP_BIT(0x00, ESP_TYPE(0, 0), 0x1F40), pEm->Cdir_y + (Rnd() << 4) - (Rnd() << 4), &pP_ptr->Workm, &pEm->Spd_x);
                }
                else
                {
                    pEm->Spd_y -= 500;
                    Esp_call(ESP_BIT(0x00, ESP_TYPE(0, 0), 0x13E8), pEm->Cdir_y + (Rnd() << 4) - (Rnd() << 4), &pP_ptr->Workm, &pEm->Spd_x);
                }
            }
            pEm->Timer1--;
        }

        break;

    case 2:

        *(LONG*)&pEm->Routine_0 = 0x101;

        if (FREE_SB(0xB) <= 0)
        {
            FREE_UB(0xB) = (Rnd() & 0x10) + 0xF;
            FREE_UB(0xA) = 0;
        }

        if (!Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x200) && pEm->L_pl < 4000 && !(G.Player.Damage_cnt & 0x80) && !(Rnd() & 3))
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
    register PARTS_W* pP_ptr;    // burning part being tinted/sparked, reused per section below

    pEm->Type |= TYPE_ZON_FIRE_FLG;

    Sv.vx = 0;
    Sv.vy = 200;
    Sv.vz = 0;
    pP_ptr = pEm->pSin_parts_ptr;
    if (Rnd() & 1)
    {
        Esp_call(ESP_BIT(0x05, ESP_TYPE(3, 0), 0x2710), pEm->Cdir_y, &pP_ptr->Workm, &Sv);
        pP_ptr = &pEm->pSin_parts_ptr[8];
        if (pP_ptr->Be_flg & 1)    // part-present guards
        {
            Esp_call(ESP_BIT(0x05, ESP_TYPE(3, 0), 0x1388), pEm->Cdir_y, &pP_ptr->Workm, 0);
        }
        pP_ptr = &pEm->pSin_parts_ptr[3];
        if (pP_ptr->Be_flg & 1)
        {
            Esp_call(ESP_BIT(0x05, ESP_TYPE(3, 0), 0x13E8), pEm->Cdir_y, &pP_ptr->Workm, &Sv);
        }
    }
    else
    {
        Esp_call(ESP_BIT(0x05, ESP_TYPE(3, 0), 0x2710), pEm->Cdir_y, &pP_ptr->Workm, 0);
        pP_ptr = &pEm->pSin_parts_ptr[3];
        if (pP_ptr->Be_flg & 1)
        {
            Esp_call(ESP_BIT(0x05, ESP_TYPE(3, 0), 0x1388), pEm->Cdir_y, &pP_ptr->Workm, &Sv);
        }
        pP_ptr = &pEm->pSin_parts_ptr[6];
        Sv.vy = -200;
        if (pP_ptr->Be_flg & 1)
        {
            Esp_call(ESP_BIT(0x05, ESP_TYPE(3, 0), 0x13E8), pEm->Cdir_y, &pP_ptr->Workm, &Sv);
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
    register PARTS_W* pP_ptr;    // enemy part being tinted/sparked, reused per section below

    FREE_US(2) |= 0x1800;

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
    Esp_call(ESP_BIT(0x04, ESP_TYPE(7, 1), 0x1770), pEm->Cdir_y, &pP_ptr->Workm, 0);
    pP_ptr = &pEm->pSin_parts_ptr[12];
    if (pP_ptr->Be_flg & 1)
    {
        Esp_call(ESP_BIT(0x04, ESP_TYPE(7, 1), 0xFA0), pEm->Cdir_y, &pP_ptr->Workm, 0);
    }
    pP_ptr = &pEm->pSin_parts_ptr[3];
    if (pP_ptr->Be_flg & 1)
    {
        Esp_call(ESP_BIT(0x04, ESP_TYPE(7, 1), 0xFA0), pEm->Cdir_y, &pP_ptr->Workm, 0);
    }
}

static VOID Em10_Tudm(ENEMY_WORK* pEm)
{
    SVECTOR Sv;                  // Esp_call spawn offset
    register PARTS_W* pP_ptr;    // enemy part being sparked, reused per section below

    Sv.vx = 0;
    Sv.vy = 200;
    Sv.vz = 0;
    pP_ptr = pEm->pSin_parts_ptr;
    Esp_call(ESP_BIT(0x05, ESP_TYPE(3, 0), 0x2710), pEm->Cdir_y, &pP_ptr->Workm, &Sv);
    pP_ptr = &pEm->pSin_parts_ptr[3];
    if (pP_ptr->Be_flg & 1)
    {
        Esp_call(ESP_BIT(0x05, ESP_TYPE(3, 0), 0x13E8), pEm->Cdir_y, &pP_ptr->Workm, &Sv);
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
    register PARTS_W* pP_ptr;    // enemy part being sparked, reused per section below

    pP_ptr = pEm->pSin_parts_ptr;
    Sv.vx = 0x80 - Rnd();
    Sv.vy = 0x80 - Rnd();
    Sv.vz = 0x80 - Rnd();
    Esp_call(ESP_BIT(0x06, ESP_TYPE(0, 0), (Rnd() << 3) + 0x13E8), pEm->Cdir_y, &pP_ptr->Workm, &Sv);
    pP_ptr = pEm->pSin_parts_ptr;
    Sv.vx = 0x80 - Rnd();
    Sv.vy = 0x80 - Rnd();
    Sv.vz = 0x80 - Rnd();
    Esp_call(ESP_BIT(0x06, ESP_TYPE(0, 0), (Rnd() << 3) + 0x1000), pEm->Cdir_y, &pP_ptr->Workm, &Sv);
    pP_ptr = pEm->pSin_parts_ptr;
    Sv.vx = 0x80 - Rnd();
    Sv.vy = 0x80 - Rnd();
    Sv.vz = 0x80 - Rnd();
    Esp_call(ESP_BIT(0x06, ESP_TYPE(0, 0), (Rnd() << 3) + 0x1000), pEm->Cdir_y, &pP_ptr->Workm, &Sv);
    pP_ptr = pEm->pSin_parts_ptr;
    Sv.vx = 0x80 - Rnd();
    Sv.vy = 0x80 - Rnd();
    Sv.vz = 0x80 - Rnd();
    Esp_call(ESP_BIT(0x06, ESP_TYPE(0, 0), (Rnd() << 3) + 0xC18), pEm->Cdir_y, &pP_ptr->Workm, &Sv);

    pP_ptr = pEm->pSin_parts_ptr;
    Esp_call(ESP_BIT(0x04, ESP_TYPE(4, 1), (Rnd() << 3) + 0x1000), pEm->Cdir_y, &pP_ptr->Workm, 0);

    pP_ptr = &pEm->pSin_parts_ptr[9];
    Esp_call(ESP_BIT(0x06, ESP_TYPE(0, 0), (Rnd() << 3) + 0xC18), pEm->Cdir_y, &pP_ptr->Workm, &Sv);

    pP_ptr = &pEm->pSin_parts_ptr[3];
    Esp_call(ESP_BIT(0x06, ESP_TYPE(0, 0), (Rnd() << 3) + 0xC18), pEm->Cdir_y, &pP_ptr->Workm, &Sv);
}

static VOID Em10_dm02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    SHORT Spd[2] = { -250, 100 };       // launch x-speed, indexed by DAMAGE_FLG_HIT_FRONT
    register PARTS_W* pP_ptr;           // walking enemy-part pointer, reused per section below
    SVECTOR Sv;                          // unused; reserves a stack slot
    MATRIX M;                            // tilt rotation built from Super_vector
    MATRIX M1;                           // transpose of M, applied to the next part down
    register ULONG i;                    // debris Esp_call burst counter
    register SHORT Dir;                  // reused: DAMAGE_FLG_HIT_FRONT flag, then the Move_no side offset
    register LONG Tmp;                   // Timer1 snapshot, negated/shifted for the bounce reversal
    if (FREE_UB(0x19) == 1)
    {
        Em10_die04(pEm, Kan, Seq);
        return;
    }

    if (FREE_UB(0x19) == 2)
    {
        Em10_die03(pEm, Kan, Seq);
        return;
    }

    switch (pEm->Routine_2)
    {
    case 0:

        if (G.Player.Be_flg & EM_BE_AIM_UP)
        {
            FREE_UB(0x19) = 2;
            Em10_die03(pEm, Kan, Seq);
            return;
        }

        if (pEm->Water || (G.Status_flg & STAT_SUB_PLAYER))    // also triggered by the STAT_SUB_PLAYER status flag
        {
            FREE_UB(0x19) = 1;
            Em10_die04(pEm, Kan, Seq);
            return;
        }

        if ((Rnd() & 3) && pEm->Routine_0 == 3)
        {
            FREE_UB(0x19) = 1;
            Em10_die04(pEm, Kan, Seq);
            return;
        }

        Dir = pEm->Damage_flg & DAMAGE_FLG_HIT_FRONT;
        SET_MOVE(pEm, 4 - (Dir = Dir != 0), 0, 3);
        pEm->Routine_2 = 1;
        pEm->Super_vector.vx = 0;
        pEm->Super_vector.vy = 0;
        pEm->Super_vector.vz = 0;

        pEm->Timer0 = 0;
        pEm->Timer3 = 0;

        pEm->Spd_x = Spd[(pEm->Damage_flg >> 5) & 1];    // bit 5 == DAMAGE_FLG_HIT_FRONT
        pEm->Spd_z = 0;
        Add_speedXZ(pEm, 0);

        pP_ptr = pEm->pSin_parts_ptr;
        pP_ptr->Be_flg |= 0x80;
        *(LONG*)&pP_ptr->Free[0] = 0x40;
        *(LONG*)&pP_ptr->Free[2] = 0x101030;
        Esp_call(ESP_BIT(0x00, ESP_TYPE(0, 0), 0x1770), Rnd() << 4, &pP_ptr->Workm, 0);

        Esp_call(ESP_BIT(0x08, ESP_TYPE(0, 0), (Rnd() + 0x7D0) << 1), Rnd() << 4, &pP_ptr->Workm, 0);

        i = (Rnd() & 3) + 2;
        do
        {
            Esp_call(ESP_BIT(0x09, ESP_TYPE(2, 0), Rnd() + 0xC00), Rnd() << 4, &pP_ptr->Workm, 0);
        } while (--i);

        if (!FREE_UB(0x21))
        {
            if (Rnd() & 1)
            {
                Snd_se_enem(12, pEm);
            }
            else
            {
                Snd_se_enem(13, pEm);
            }
            FREE_UB(0x21) = 150;
        }
        Snd_se_enem(9, pEm);

        FREE_SS(0x1A) = pEm->Ground;

        Em_dead_flg_on(pEm);

        pEm->Damage_cnt |= 0x80;

    case 1:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x400));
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

                Esp_call(ESP_BIT(0x00, ESP_TYPE(0, 0), (Rnd() << 3) + 0x1770), Rnd() << 4, &pP_ptr->Workm, &pEm->Spd_x);
            }
        }

        break;

    case 2:
        FREE_US(2) &= 0xFFFB;

        pEm->Damage_cnt &= 0x7F;

        pP_ptr = pEm->pSin_parts_ptr;
        pP_ptr->Old_y = -200;
        pP_ptr->Cdir_x = 0;
        pP_ptr->Cdir_y = 0;
        pP_ptr->Cdir_z = 0x400;
        pEm->Pos_y = FREE_SS(0x1A);

        FREE_US(2) |= 1;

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
        SET_MOVE(pEm, 5, 0, 15);
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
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

        Esp_call(ESP_BIT(0x00, ESP_TYPE(3, 0), 0x1000), Rnd() << 4, &pP_ptr->Workm, 0);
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

        pEm->Super_matrix.t[1] = pP_ptr->Pos_y + FREE_SS(0x1A);

        if (*(SCHAR*)&pEm->Timer2)
        {
            pEm->Pos_y += pEm->Timer1;
            pEm->Timer1 += 5;
            if (pEm->Move_cnt >= 35)
            {
                pEm->Timer1 += 50;
            }
        }

        if (FREE_SS(0x1A) - (200 + pP_ptr->Pos_y) < pEm->Pos_y && *(SCHAR*)&pEm->Timer2)
        {
            Tmp = pEm->Timer1;
            pEm->Timer1 = -(Tmp >> 3);
            pEm->Pos_y = FREE_SS(0x1A) - (300 + pP_ptr->Pos_y);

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
        SET_MOVE(pEm, 4 - (Dir = Dir != 0), 0, 3);
        pEm->Routine_2 = 1;
        pEm->Timer1 = 10;

    case 1:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x400));
        Add_speedXZ(pEm, 0);
        break;

    case 2:
        *(LONG*)&pEm->Routine_0 = 0x101;
    }
}

static VOID Em10_dm04(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;   // walking enemy-part pointer, reused per section below
    MATRIX M;                    // yaw matrix from Timer0 (case 1); saved root matrix for the blend (cases 3, 5)
    SVECTOR Rot;                 // reused: yaw Euler angle, then the rotated speed vector
    register SHORT Dir;          // direction toward the player, passed to the hit Esp_call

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

        SET_MOVE(pEm, FREE_UB(0), 0, 15);
        pEm->Routine_2 = 1;
        pP_ptr = pEm->pSin_parts_ptr;
        pP_ptr->Be_flg &= ~0x40;

        if (!FREE_UB(0x21))
        {
            if (Rnd() & 1)
            {
                Snd_se_enem(12, pEm);
            }
            else
            {
                Snd_se_enem(13, pEm);
            }
            FREE_UB(0x21) = 150;
        }

        pEm->Spd_x = 300;
        pEm->Spd_y = 0;
        pEm->Spd_z = 0;

        pEm->Timer1 = 0;
        pEm->Timer3 = 50;

        Dir = Direction_ck(pEm->Pos_x, pEm->Pos_z, G.Player.Pos_x, G.Player.Pos_z);

        pP_ptr = &pEm->pSin_parts_ptr[(SCHAR)pEm->Timer2];
        Esp_call(ESP_BIT(0x00, ESP_TYPE(0, 0), (Rnd() << 3) + 0x1770), Dir, &pP_ptr->Workm, 0);

    case 1:
        Rot.vx = 0;
        Rot.vy = pEm->Timer0;
        Rot.vz = 0;
        RotMatrix(&Rot, &M);

        ApplyMatrixSV(&M, (SVECTOR*)&pEm->Spd_x, &Rot);

        Joint_move(pEm, (ULONG)pEm->pKan_t_ptr, (ULONG)pEm->pSeq_t_ptr, JOINT_LATE(JOINT_FWD, 0x100));

        pEm->Pos_x += Rot.vx;
        pEm->Pos_z += Rot.vz;

        pEm->Spd_x -= pEm->Timer1;
        pEm->Timer1 += pEm->Timer3;

        if (pEm->Spd_x < 0)
        {
            pEm->Routine_2 = 6;
        }

        break;

    case 2:    // cases 2 to 5 are never set by this function (case 1 goes straight to 6)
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

        Joint_move(pEm, (ULONG)pEm->pKan_t_ptr, (ULONG)pEm->pSeq_t_ptr, JOINT_LATE(JOINT_FWD, 0x100));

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

        Joint_move(pEm, (ULONG)pEm->pKan_t_ptr, (ULONG)pEm->pSeq_t_ptr, JOINT_LATE(JOINT_FWD, 0x100));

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
    register PARTS_W* pP_ptr;        // walking enemy-part pointer, reused per section below

    switch (pEm->Routine_2)
    {
    case 0:
        SET_MOVE(pEm, 1, 0, 15);
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        pEm->Move_cnt = Rnd() & 7;
        Spd_get(pEm, Kan, Seq, JOINT_FWD);

        pEm->Routine_2 = 1;

        pEm->Damage_cnt |= 0x80;

        if (pEm->Routine_1 != ITEM_12)    // for damage id 12 Timer3 keeps its old value, which case 2 still tests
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
                Esp_kill(5, ESP_TYPE(3, 0), &pP_ptr->Workm);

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
                    Esp_call(ESP_BIT(0x00, ESP_TYPE(0, 0), 0x1770), 0, &pP_ptr->Workm, 0);
                    Esp_call(ESP_BIT(0x08, ESP_TYPE(0, 0), 0x1000), Rnd() << 4, &pP_ptr->Workm, 0);
                    Esp_kill(5, ESP_TYPE(3, 0), &pP_ptr->Workm);
                    pP_ptr = &pEm->pSin_parts_ptr[6];
                    pP_ptr->Be_flg |= 0x4A;
                    pP_ptr->Free[0] = pEm->Cdir_y + 0x800;
                    pP_ptr->Free[4] = 0;
                    pP_ptr->Free[2] = 0;
                    pP_ptr->Free[1] = -10;
                    pP_ptr->Free[3] = 0;
                    pP_ptr->Free[6] = 0;
                    pP_ptr->Poly_rgb = 0x10104F;
                    Esp_call(ESP_BIT(0x00, ESP_TYPE(0, 0), 0x1770), 0, &pP_ptr->Workm, 0);
                    Esp_kill(5, ESP_TYPE(3, 0), &pP_ptr->Workm);
                    pP_ptr = &pEm->pSin_parts_ptr[7];
                    pP_ptr->Be_flg = 0;
                }
            }

            pP_ptr = &pEm->pSin_parts_ptr[3];
            Sv.vx = 0;
            Sv.vy = 0;
            Sv.vz = 0;
            Esp_call(ESP_BIT(0x00, ESP_TYPE(0, 0), 0x1388), 0, &pP_ptr->Workm, &Sv);

            Sv.vy = 400;
            Esp_call(ESP_BIT(0x00, ESP_TYPE(0, 0), 0x1770), Rnd() << 2, &pP_ptr->Workm, &Sv);

            Sv.vy = 800;
            Esp_call(ESP_BIT(0x00, ESP_TYPE(0, 0), 0xFA0), Rnd() << 4, &pP_ptr->Workm, &Sv);

            Esp_call(ESP_BIT(0x08, ESP_TYPE(0, 0), 0x1000), Rnd() << 4, &pP_ptr->Workm, 0);
        }

        if (!FREE_UB(0x21))
        {
            Snd_se_enem(12, pEm);
            FREE_UB(0x21) = 150;
        }

        Em_dead_flg_on(pEm);

    case 1:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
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
                FREE_US(2) &= 0xFFFB;
                *(LONG*)&pEm->Routine_0 = 7;
                break;
            }
        }

        if (pEm->Water || (G.Status_flg & STAT_SUB_PLAYER))    // also triggered by the status flag
        {
            FREE_US(2) &= 0xFFFB;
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

        pEm->Damage_cnt &= 0x7F;
    }
}

static VOID Em10_dm06(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    SHORT Spd[2] = { -450, 250 };    // unused; reserves a stack slot
    register PARTS_W* pP_ptr;        // walking enemy-part pointer, reused per section below
    SVECTOR Sv;                      // Esp_call spawn offset

    switch (pEm->Routine_2)
    {
    case 0:
        SET_MOVE(pEm, 6, Rnd() & 7, 3);
        pEm->Routine_2 = 1;

        pP_ptr = pEm->pSin_parts_ptr;
        Sv.vx = 0;
        Sv.vy = 0;
        Sv.vz = 0;
        Esp_call(ESP_BIT(0x00, ESP_TYPE(0, 0), 0x1770), 0, &pP_ptr->Workm, &Sv);

        if (!FREE_UB(0x21))
        {
            Snd_se_enem(12, pEm);
            FREE_UB(0x21) = 150;
        }

        if (pEm->Routine_1 == ITEM_10 && !(pEm->Type & TYPE_ZON_FIRE_FLG))
        {
            Em10_Firedm(pEm);
            FREE_US(2) |= 0x800;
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
            if (!(pEm->Type & TYPE_ZON_FIRE_FLG) && FREE_UB(0x22) >= 9)
            {
                Em10_Firedm(pEm);
                FREE_US(2) |= 0x800;
            }

            FREE_UB(0x22)++;
        }

    case 1:
        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x400));

        break;

    case 2:
        pEm->Type = 1;
        *(LONG*)&pEm->Routine_0 = 1;
    }
}

static VOID Em10_dm07(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;   // walking enemy-part pointer, reused per section below
    SVECTOR Sv;                  // Esp_call spawn offset / tilt rotation source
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
        Esp_call(ESP_BIT(0x00, ESP_TYPE(0, 0), 0x17D0), pEm->Cdir_y, &pP_ptr->Workm, &Sv);
        pEm->Hokan_flg = 15;

        if ((ENEMY_FREE(pEm)[4] & 0xFF) == 1)
        {
            ENEMY_FREE(pEm)[5] = ENEMY_FREE(pEm)[4];

            // never true: the mask keeps only bits 16-23, so the value cannot equal 2
            if ((ENEMY_FREE(pEm)[5] & 0xFF0000) == 2)
            {
                Print8(0x20, 0x84, PRINT_GREY, MOJI_PRI(0), "BUG", 0);
            }
        }

        if (pEm->Life < 0)
        {
            pEm->Life = 0;
            pEm->Timer2 = 1;

            pP_ptr = &pEm->pSin_parts_ptr[8];
            Esp_call(ESP_BIT(0x00, ESP_TYPE(3, 0), 0x1F40), Rnd() << 4, &pP_ptr->Workm, &Sv);
            pEm->Hokan_flg = 15;
        }

        if (!FREE_UB(0x21))
        {
            Snd_se_enem(12, pEm);
            FREE_UB(0x21) = 150;
        }

        if (pEm->Routine_1 == ITEM_10 && !(pEm->Type & TYPE_ZON_FIRE_FLG) && pEm->Damage_no < 3)
        {
            Em10_Firedm(pEm);
            FREE_US(2) |= 0x800;
        }

        pEm->Timer3 = 24;

        if (pEm->Routine_1 == ITEM_16)
        {
            if (!(pEm->Type & TYPE_ZON_FIRE_FLG) && FREE_UB(0x22) >= 9)
            {
                Em10_Firedm(pEm);
                FREE_US(2) |= 0x800;
            }

            FREE_UB(0x22)++;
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
        if (!Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100)))
        {
            pP_ptr = pEm->pSin_parts_ptr;
            // on the frame that falls through from case 0, Sv.vy is still 300 and is rotated too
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
            *(LONG*)&pEm->Routine_0 = ENEMY_FREE(pEm)[5];
            pEm->Routine_2++;
            FREE_US(2) &= 0xFFEF;
            FREE_US(2) &= 0xFFFD;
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
        if (!Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100)))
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
            *(LONG*)&pEm->Routine_0 = ENEMY_FREE(pEm)[5];
            pEm->Routine_2++;
            FREE_US(2) &= 0xFFEF;
            FREE_US(2) &= 0xFFFD;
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
        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100)))
        {
            *(LONG*)&pEm->Routine_0 = ENEMY_FREE(pEm)[5];
            pEm->Routine_2++;
            FREE_US(2) &= 0xFFEF;

            FREE_US(2) &= 0xFFFD;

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
    register PARTS_W* pP_ptr;    // blood-effect part, reused per section below
    SVECTOR Sv;                   // Esp_call spawn offset, randomized per call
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
        SET_MOVE(pEm, Em10_dm08_mot[Rnd() & 7], 0, 7);
        pEm->Routine_2 = 1;

        pEm->Timer0 = Direction_ck(pEm->Pos_x, pEm->Pos_z, G.Player.Pos_x, G.Player.Pos_z);

        if (pEm->Damage_no % 3)
        {
            // one blood effect with a random 0x10000 flag
            pP_ptr = pEm->pSin_parts_ptr;
            Sv.vx = 0x100 - (Rnd() << 1);
            Sv.vy = 0x138 - (Rnd() << 2);
            Sv.vz = 0x100 - (Rnd() << 1);
            Esp_call(ESP_BIT(0x00, ESP_TYPE(Rnd() & 1, 0), (Rnd() << 3) + 0x1B58), pEm->Timer0, &pP_ptr->Workm, &Sv);
        }
        else
        {
            pP_ptr = &pEm->pSin_parts_ptr[1];
            Sv.vx = 0x7F - Rnd();
            Sv.vy = 0x39F - Rnd();
            Sv.vz = 0x7F - Rnd();
            Esp_call(ESP_BIT(0x00, ESP_TYPE(Rnd() & 1, 0), (Rnd() << 3) + 0x17D0), pEm->Timer0, &pP_ptr->Workm, &Sv);
        }

        if (!FREE_UB(0x21))
        {
            Snd_se_enem(12, pEm);
            FREE_UB(0x21) = 150;
        }

        pEm->Timer0 = Direction_ck(pEm->Pos_x, pEm->Pos_z, G.Player.Pos_x, G.Player.Pos_z);

        pEm->Spd_x = (Rnd() & 0x3F) + 20;
        pEm->Spd_z = 0x40 - (Rnd() & 0x7F);
        Add_speedXZ(pEm, pEm->Timer0 - pEm->Cdir_y + 0x800);
        pEm->Cdir_y += 0x40 - (Rnd() & 0x7F);
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x10);

    case 1:
        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x200));
        break;

    case 2:

        *(LONG*)&pEm->Routine_0 = 0x101;
        if (Rnd() & 1)
        {
            *(LONG*)&pEm->Routine_0 = 0x201;
        }

        if (!Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x200) && pEm->L_pl < 5000 && !(G.Player.Damage_cnt & 0x80) && !(Rnd() & 7))
        {
            *(LONG*)&pEm->Routine_0 = 0xB01;
        }
    }
}

#include "EM10_S0.C"
