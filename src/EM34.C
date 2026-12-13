/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\EM34.C
 */
#define ROOT_CK_TU_ALT_DECL                    // ROOT_CK.H: INT return types
#define EM_SUB_TU_DIRECTION_CK_SHORT_ARGS      // EM_SUB.H: Direction_ck with SHORT arguments
#include "EM34.H"
#include <LIBGS.H>
#include "MATRIX.H"
#include "EM_SUB.H"
#include "ESP.H"
#include "JOINT.H"
#include "MAIN.H"
#include "OBA.H"
#include "PAD.H"
#include "PL_WEP.H"
#include "ROOT_CK.H"
#include "SABUN.H"
#include "SCA.H"
#include "SND.H"
#include "EM\EM_BE.H"
#include "FLAG\FLAG_ANIM.H"
#include "FLAG\FLAG_STATUS.H"
#include "FLAG\FLAG_STOP.H"
#include "FLAG\FLAG_SYSTEM.H"
#include "ITEM\ITEM.H"
#include "PL\PL_BE.H"
#include "PL\PL_ID.H"

static USHORT Em23_life = 0x12C;         // unused: Em23 life
static USHORT Em23_life_easy = 0x12C;    // unused: Em23 life, easy
static USHORT Em2a_life[10] =    // unused: Em2a life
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
static USHORT Em2a_life_easy[10] =    // unused: Em2a life, easy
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
static USHORT Em2b_life = 0xFA;                 // unused: Em2b life
static USHORT Em2b_life_easy = 0xC8;            // unused: Em2b life, easy
static USHORT Em23_life_flg40 = 0xF0;           // unused: Em23 life, second set
static USHORT Em23_life_easy_flg40 = 0xF0;      // unused: Em23 life, easy, second set
static USHORT Em2a_life_flg40[10] =    // unused: Em2a life, second set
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
static USHORT Em2a_life_easy_flg40[10] =    // unused: Em2a life, easy, second set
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
static USHORT Em2b_life_flg40 = 0xFA;           // unused: Em2b life, second set
static USHORT Em2b_life_easy_flg40 = 0xC8;      // unused: Em2b life, easy, second set
static SVECTOR Em34_T_PL_POS = { 0, 0, 0, 0 };    // leap target point, written by Em34_pl_pos
static SHORT Em34_pl_dir = 0;                     // unused
// x/z offsets from the player tried by Em34_pl_pos; row 4 repeats row 3, so (-700, -700) is never used
static SHORT Em34_hosei_pos[9][2] =
{
    { 0, 0 },           // 0 //
    { 700, 700 },       // 1 //
    { 700, -700 },      // 2 //
    { -700, 700 },      // 3 //
    { -700, 700 },      // 4 //
    { 1400, 1400 },     // 5 //
    { 1400, -1400 },    // 6 //
    { -1400, 1400 },    // 7 //
    { -1400, -1400 }    // 8 //
};
// x/z targets of the Em34_mv10 jump: rows 0..3 are area 0, rows 4..7 area 1
static SHORT Em34_mv10_pos[8][2] =
{
    { -18000, -11000 },     // 0 //
    { -18000, -14500 },     // 1 //
    { -18000, -18000 },     // 2 //
    { -18000, -21300 },     // 3 //
    { -9000, -11000 },      // 4 //
    { -9000, -14500 },      // 5 //
    { -9000, -18000 },      // 6 //
    { -9000, -21300 }       // 7 //
};
static UCHAR Em34_uppos = 0x0;                              // number of entries in Em34_uppos_no
static UCHAR Em34_uppos_no[4] = { 0x0, 0x0, 0x0, 0x0 };     // Em34_mv10_pos rows listed by Em34_pos_set
// x/z ground points: rows 0..7 are area 0, rows 8..15 area 1
static SHORT Em34_mv10_downpos[16][2] =
{
    { -21800, -7400 },      // 0  //
    { -21800, -16200 },     // 1  //
    { -21800, -25100 },     // 2  //
    { -18000, -25200 },     // 3  //
    { -13200, -25200 },     // 4  //
    { -13200, -16100 },     // 5  //
    { -13200, -7300 },      // 6  //
    { -17900, -7300 },      // 7  //
    { -13800, -7300 },      // 8  //
    { -13900, -16200 },     // 9  //
    { -13900, -25400 },     // 10 //
    { -9200, -25400 },      // 11 //
    { -5100, -25400 },      // 12 //
    { -5100, -16700 },      // 13 //
    { -5100, -7200 },       // 14 //
    { -9100, -7200 }        // 15 //
};
static UCHAR Em34_pl_downpos_no = 0x0;    // Em34_mv10_downpos row nearest the player
static SHORT Em34_back_pos_x = 0;         // x of the point to steer away from while Em34_sake_cnt is nonzero
static SHORT Em34_back_pos_z = 0;         // z of that point
static SHORT Em34_sake_cnt = 0;           // frames of steering away left
static CODE_PTR Em34_routine_0[8] =       // indexed by Routine_0
{
    Em34_Init,      // EM_R0_INIT //
    Em34_Move,      // EM_R0_MOVE //
    Em34_Damage,    // EM_R0_DAMAGE //
    Em34_Die,       // EM_R0_DIE //
    Em34_Scenario,  // EM_R0_SCENARIO //
    0,              // 5 //
    0,              // 6 //
    Em34_Dead       // EM_R0_DEAD //
};
// eye polygon lists (count, then indices): Me3_n for the GT3 and Me4_n for the GT4 packets of eye n
static UCHAR Em34_Me3_0[4] =
{
    0x3,    // 0 //
    0x2E,   // 1 //
    0x36,   // 2 //
    0x3A    // 3 //
};
static UCHAR Em34_Me4_0[15] =
{
    0xE,    // 0  //
    0x1A,   // 1  //
    0x1D,   // 2  //
    0x1F,   // 3  //
    0x20,   // 4  //
    0x21,   // 5  //
    0x22,   // 6  //
    0x23,   // 7  //
    0x2C,   // 8  //
    0x2D,   // 9  //
    0x2E,   // 10 //
    0x2F,   // 11 //
    0x30,   // 12 //
    0x31,   // 13 //
    0x34    // 14 //
};
static UCHAR Em34_Me3_1[9] =
{
    0x8,    // 0 //
    0x0,    // 1 //
    0x18,   // 2 //
    0x1C,   // 3 //
    0x21,   // 4 //
    0x28,   // 5 //
    0x29,   // 6 //
    0x2A,   // 7 //
    0x2B    // 8 //
};
static UCHAR Em34_Me4_1[1] = { 0x0 };
static UCHAR Em34_Me3_2[13] =
{
    0xC,    // 0  //
    0x2F,   // 1  //
    0x30,   // 2  //
    0x31,   // 3  //
    0x32,   // 4  //
    0x33,   // 5  //
    0x34,   // 6  //
    0x35,   // 7  //
    0x36,   // 8  //
    0x39,   // 9  //
    0xBA,   // 10 //
    0xBD,   // 11 //
    0xBE    // 12 //
};
static UCHAR Em34_Me4_2[6] =
{
    0x5,    // 0 //
    0x17,   // 1 //
    0x18,   // 2 //
    0x19,   // 3 //
    0x1A,   // 4 //
    0x44    // 5 //
};
static MEDAMA Em34_Me[3] =    // state of the three eyes, on parts 16, 5 and 10
{
    { 0, 0, 0, 0, 0, 0, 0, 0, Em34_Me3_0, Em34_Me4_0, 0x10, 18, -17, 15, -12 },    // 0 //
    { 0, 0, 0, 0, 0, 0, 0, 0, Em34_Me3_1, Em34_Me4_1, 0x5, 5, -5, 5, -5 },         // 1 //
    { 0, 0, 0, 0, 0, 0, 0, 0, Em34_Me3_2, Em34_Me4_2, 0xA, 18, -17, 15, -12 }      // 2 //
};
// indexed by Type & 0x3F; Move_type00 and Move_type01 have identical code
static CODE_PTR Em34_Move_type[4] =
{
    Em34_Move_type00,  // 0 //
    Em34_Move_type01,  // 1 //
    Em34_Move_type01,  // 2 //
    Em34_Move_type01   // 3 //
};
// branch and move functions, both indexed by Routine_1
static CODE_PTR Em34_mv_br_type00[18] =
{
    Em34_mv00_br,   // EM34_R1_CHANGE //
    Em34_mv01_br,   // EM34_R1_WALK //
    Em34_mv02_br,   // EM34_R1_SWIPE //
    Em34_mv03_br,   // EM34_R1_CHASE //
    Em34_mv04_br,   // EM34_R1_CHARGE //
    Em34_mv05_br,   // EM34_R1_LEAP //
    Em34_mv06_br,   // EM34_R1_LAND //
    Em34_mv07_br,   // EM34_R1_WALL_JUMP //
    Em34_mv08_br,   // EM34_R1_BACK_OFF //
    Em34_mv09_br,   // EM34_R1_MOT10 //
    Em34_mv0a_br,   // EM34_R1_MOT18 //
    Em34_mv0b_br,   // EM34_R1_JUMP //
    Em34_mv0c_br,   // EM34_R1_WINDUP //
    Em34_mv0d_br,   // EM34_R1_APPEAR //
    Em34_mv0e_br,   // EM34_R1_ATCK //
    Em34_mv0f_br,   // EM34_R1_GRAB //
    Em34_mv10_br,   // EM34_R1_POINT_JUMP //
    Em34_mv10_br    // EM34_R1_LEDGE_JUMP //
};
static CODE_PTR Em34_mv_type00[18] =
{
    Em34_mv00,  // EM34_R1_CHANGE //
    Em34_mv01,  // EM34_R1_WALK //
    Em34_mv02,  // EM34_R1_SWIPE //
    Em34_mv03,  // EM34_R1_CHASE //
    Em34_mv04,  // EM34_R1_CHARGE //
    Em34_mv05,  // EM34_R1_LEAP //
    Em34_mv06,  // EM34_R1_LAND //
    Em34_mv07,  // EM34_R1_WALL_JUMP //
    Em34_mv08,  // EM34_R1_BACK_OFF //
    Em34_mv09,  // EM34_R1_MOT10 //
    Em34_mv0a,  // EM34_R1_MOT18 //
    Em34_mv0b,  // EM34_R1_JUMP //
    Em34_mv0c,  // EM34_R1_WINDUP //
    Em34_mv0d,  // EM34_R1_APPEAR //
    Em34_mv0e,  // EM34_R1_ATCK //
    Em34_mv0f,  // EM34_R1_GRAB //
    Em34_mv10,  // EM34_R1_POINT_JUMP //
    Em34_mv10   // EM34_R1_LEDGE_JUMP //
};
static CODE_PTR Em34_mv_br_type01[0] = {};    // empty, not used
static CODE_PTR Em34_mv_type01[0] = {};       // empty, not used
// one 64-step wave for the morph weight animations, indexed by EM34_FREE.Iki
static CHAR Em34_iki[64] =
{
    12,     // 0  //
    23,     // 1  //
    35,     // 2  //
    43,     // 3  //
    51,     // 4  //
    60,     // 5  //
    66,     // 6  //
    71,     // 7  //
    75,     // 8  //
    79,     // 9  //
    82,     // 10 //
    86,     // 11 //
    89,     // 12 //
    92,     // 13 //
    94,     // 14 //
    96,     // 15 //
    97,     // 16 //
    98,     // 17 //
    99,     // 18 //
    100,    // 19 //
    99,     // 20 //
    98,     // 21 //
    97,     // 22 //
    96,     // 23 //
    94,     // 24 //
    92,     // 25 //
    89,     // 26 //
    87,     // 27 //
    85,     // 28 //
    83,     // 29 //
    80,     // 30 //
    78,     // 31 //
    75,     // 32 //
    72,     // 33 //
    68,     // 34 //
    65,     // 35 //
    62,     // 36 //
    58,     // 37 //
    54,     // 38 //
    49,     // 39 //
    44,     // 40 //
    39,     // 41 //
    34,     // 42 //
    29,     // 43 //
    24,     // 44 //
    19,     // 45 //
    13,     // 46 //
    7,      // 47 //
    0,      // 48 //
    -6,     // 49 //
    -15,    // 50 //
    -11,    // 51 //
    -26,    // 52 //
    -30,    // 53 //
    -32,    // 54 //
    -34,    // 55 //
    -35,    // 56 //
    -35,    // 57 //
    -34,    // 58 //
    -31,    // 59 //
    -25,    // 60 //
    -20,    // 61 //
    -10,    // 62 //
    0       // 63 //
};
// per arm: [0] the Move_cnt at which its swipe may chain into the other arm,
// [1] the Move_cnt the other arm's motion then starts at
static UCHAR Em34_mv02_tbl[2][2] =
{
    { 0x1E, 0x7 },  // 0 //
    { 0x13, 0x14 }  // 1 //
};
// angle per Sca_get_dir result (Kabe_no); Em34_mv07 compares Kabe_dir with it
// to pick its motion and turn side
static SHORT Em34_mv05_dir[4] =
{
    ANGLE_270,  // 0 //
    0,          // 1 //
    ANGLE_90,   // 2 //
    ANGLE_180   // 3 //
};
// amount each hit adds to Dm_cnt, indexed by weapon id - 1
static UCHAR Em34_Dm_cnt[18] =
{
    1,      // 0  //
    3,      // 1  //
    3,      // 2  //
    3,      // 3  //
    10,     // 4  //
    15,     // 5  //
    5,      // 6  //
    8,      // 7  //
    10,     // 8  //
    8,      // 9  //
    8,      // 10 //
    3,      // 11 //
    2,      // 12 //
    20,     // 13 //
    2,      // 14 //
    2,      // 15 //
    20,     // 16 //
    4       // 17 //
};
static CODE_PTR Em34_Damage_type[2] =    // indexed by Type & 1
{
    Em34_Damage_33,     // 0 //
    Em34_Damage_34      // 1 //
};
static ULONG Em34_die_shadow_color = 0;    // Em34_die00 shadow fade colour for Kage_work9_color_set
static CODE_PTR Em34_sce[0] = {};    // empty, not used
static CODE_PTR Pldamage_Em34_tbl[2] =    // indexed by the player's Routine_1
{
    Em34_pldm00,
    Em34_pldm00
};
static CODE_PTR Pldie_Em34_tbl[3] =    // indexed by the player's Routine_1
{
    Em34_pldie00,   // EM34_PLDIE_SWIPE_R //
    Em34_pldie00,   // EM34_PLDIE_SWIPE_L //
    Em34_pldie01    // EM34_PLDIE_GRAB //
};
static CODE_PTR Em34_kuchi_move_tbl[7] =    // indexed by EM34_FREE.Kuchi_r0
{
    Em34_kuchi_mv0,     // 0 //
    Em34_kuchi_mv1,     // 1 //
    Em34_kuchi_mv2,     // 2 //
    Em34_kuchi_mv3,     // 3 //
    Em34_kuchi_mv4,     // 4 //
    Em34_kuchi_mv5,     // 5 //
    Em34_kuchi_mv6      // 6 //
};
static SHORT Em34_kuchi_mv1_tbl[3] = { 256, -128, -128 };    // unused
// random weight targets (plus 0x800) for mouth motions 2 and 4
static SHORT Em34_kuchi_mv2_tbl[32] =
{
    812,    // 0  //
    1900,   // 1  //
    63,     // 2  //
    900,    // 3  //
    1500,   // 4  //
    963,    // 5  //
    100,    // 6  //
    697,    // 7  //
    1320,   // 8  //
    1597,   // 9  //
    32,     // 10 //
    530,    // 11 //
    1435,   // 12 //
    349,    // 13 //
    130,    // 14 //
    59,     // 15 //
    456,    // 16 //
    1912,   // 17 //
    756,    // 18 //
    692,    // 19 //
    1287,   // 20 //
    1592,   // 21 //
    896,    // 22 //
    1400,   // 23 //
    30,     // 24 //
    478,    // 25 //
    597,    // 26 //
    960,    // 27 //
    687,    // 28 //
    1364,   // 29 //
    974,    // 30 //
    43      // 31 //
};
// Em34_kubi neck tilt per unit (4.12) of four morph weights of part 10
static LONG Em34_m03_sabun[4] =
{
    -128,   // 0 //
    -358,   // 1 //
    -412,   // 2 //
    -512    // 3 //
};
// vertex-blend group between parts 10 and 26: vertex index and weight table,
// then its head
static JH_TBL Em34_jh0_tbl[61] =
{
    { 0x37, 0x1000 },   // 0  //
    { 0x33, 0x1000 },   // 1  //
    { 0x32, 0x1000 },   // 2  //
    { 0x29, 0x1000 },   // 3  //
    { 0x27, 0x1000 },   // 4  //
    { 0x26, 0x1000 },   // 5  //
    { 0x19, 0x1000 },   // 6  //
    { 0x2, 0x1000 },    // 7  //
    { 0x1, 0x1000 },    // 8  //
    { 0x14, 0x1000 },   // 9  //
    { 0x13, 0x1000 },   // 10 //
    { 0x22, 0x1000 },   // 11 //
    { 0x23, 0x1000 },   // 12 //
    { 0x36, 0x1000 },   // 13 //
    { 0x0, 0x60C },     // 14 //
    { 0x28, 0x60C },    // 15 //
    { 0x31, 0x60C },    // 16 //
    { 0x2F, 0x60C },    // 17 //
    { 0x39, 0x60C },    // 18 //
    { 0x3B, 0x60C },    // 19 //
    { 0x35, 0x60C },    // 20 //
    { 0x24, 0x60C },    // 21 //
    { 0x34, 0x60C },    // 22 //
    { 0x30, 0x200 },    // 23 //
    { 0x3C, 0x200 },    // 24 //
    { 0x38, 0x200 },    // 25 //
    { 0x1E, 0x200 },    // 26 //
    { 0x1F, 0x200 },    // 27 //
    { 0xE, 0x200 },     // 28 //
    { 0xF, 0x200 },     // 29 //
    { 0x21, 0x200 },    // 30 //
    { 0x20, 0x200 },    // 31 //
    { 0x25, 0x200 },    // 32 //
    { 0x3, 0x0 },       // 33 //
    { 0x4, 0x0 },       // 34 //
    { 0x5, 0x0 },       // 35 //
    { 0x6, 0x0 },       // 36 //
    { 0x7, 0x0 },       // 37 //
    { 0x8, 0x0 },       // 38 //
    { 0x9, 0x0 },       // 39 //
    { 0xA, 0x0 },       // 40 //
    { 0xB, 0x0 },       // 41 //
    { 0xC, 0x0 },       // 42 //
    { 0xD, 0x0 },       // 43 //
    { 0x10, 0x0 },      // 44 //
    { 0x11, 0x0 },      // 45 //
    { 0x12, 0x0 },      // 46 //
    { 0x15, 0x0 },      // 47 //
    { 0x16, 0x0 },      // 48 //
    { 0x17, 0x0 },      // 49 //
    { 0x18, 0x0 },      // 50 //
    { 0x1A, 0x0 },      // 51 //
    { 0x1B, 0x0 },      // 52 //
    { 0x1C, 0x0 },      // 53 //
    { 0x1D, 0x0 },      // 54 //
    { 0x2A, 0x0 },      // 55 //
    { 0x2B, 0x0 },      // 56 //
    { 0x2C, 0x0 },      // 57 //
    { 0x2D, 0x0 },      // 58 //
    { 0x2E, 0x0 },      // 59 //
    { 0x3A, 0x0 }       // 60 //
};
static JH_HEAD Em34_jh0_head[1] =
{
    { 0xA, 0x1A, 0x3D, 0, 0, 0, 0, { 1160, 127, 0, 0 }, 0, 0, 0, 0, { 0, 0, 0, 0 }, Em34_jh0_tbl }    // 0 //
};
static USHORT Chg_t;    // set to 100 by Em34_Init, never read; uninitialised so it stays in .bss

VOID EM_MAIN(ENEMY_WORK* pEm)
{
    SVECTOR Sv;                 // unused; reserves a stack slot
    register KAGE_WORK9* pK9;   // shadow work block, sized from Pos_y
    register PARTS_W* pP;       // part 26 (neck)

    Root_ck(pEm, &G.Player.Pos_x, 0, 0);

    if (Guide_check(pEm->Pos_x, pEm->Pos_z) == 0xFF)
    {
        pEm->Dest_x = G.Player.Pos_x;
        pEm->Dest_z = G.Player.Pos_z;
    }

    if (StopFlag(STOP_EM))
    {
        return;
    }
    {
        if (pEm->Damage_cnt & DAMAGE_CNT_MASK)
        {
            pEm->Damage_cnt--;
        }

        if (((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_flg & EM34_EF_DM_REACT)
        {
            if (((EM34_FREE*)EM_FREE_AREA(pEm))->Dm_timer0-- <= 0)    // unsigned: <= 0 means == 0; keeps the old-value test
            {
                if (((EM34_FREE*)EM_FREE_AREA(pEm))->Dm_cnt)
                {
                    ((EM34_FREE*)EM_FREE_AREA(pEm))->Dm_cnt--;
                }
                ((EM34_FREE*)EM_FREE_AREA(pEm))->Dm_timer0 = 15;
                if (!((EM34_FREE*)EM_FREE_AREA(pEm))->Dm_cnt)
                {
                    ((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_flg &= ~EM34_EF_DM_REACT;
                }
            }
        }

        if (((EM34_FREE*)EM_FREE_AREA(pEm))->At_timer)
        {
            ((EM34_FREE*)EM_FREE_AREA(pEm))->At_timer--;
        }

        if (((EM34_FREE*)EM_FREE_AREA(pEm))->J_timer0)
        {
            ((EM34_FREE*)EM_FREE_AREA(pEm))->J_timer0--;
        }

        if (((EM34_FREE*)EM_FREE_AREA(pEm))->J_timer1)
        {
            ((EM34_FREE*)EM_FREE_AREA(pEm))->J_timer1--;
        }

        if (EM34_GRAB_TIMER(pEm))
        {
            EM34_GRAB_TIMER(pEm)--;
        }

        if (pEm->Type & TYPE_34_CHANGED)
        {
            pK9 = (KAGE_WORK9*)pEm->pKage_work;
            pK9->Half_x = (pEm->Pos_y * 23) / 100 + 2300;
            pK9->Half_z = (pEm->Pos_y * 13) / 100 + 1300;
        }

        Em34_pos_set(pEm);

        Em34_routine_0[pEm->Routine_0](pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr);

        Em34_mgdm(pEm);

        Em34_kuchi_move(pEm, &pEm->pSin_parts_ptr[10]);

        Em34_kubi(pEm);

        if (!(pEm->Move_cnt & 0x1F) && !(((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_flg & EM34_EF_EYE_FIXED))
        {
            Em34_core_set_dest(0, 15 - Rnd() % 30, 15 - Rnd() % 30);
            Em34_core_set_dest(1, 10 - Rnd() % 20, 10 - Rnd() % 20);
            Em34_core_set_dest(2, 15 - Rnd() % 30, 15 - Rnd() % 30);
        }
        Em34_core_me_mv(pEm, 0);
        Em34_core_me_mv(pEm, 1);
        Em34_core_me_mv(pEm, 2);

        Em_seq_sound(pEm);

        Oba_set_ofs(pEm, &pEm->Pos_x);
        pP = &pEm->pSin_parts_ptr[26];
        pEm->Atd[1].X = pP->Workm.t[0];
        pEm->Atd[1].Z = pP->Workm.t[2];
        pEm->At_em_no = 0xFF;

        Oba_ck_hit(*G.pEnemy, pEm);    // pointer form, not [0]: the Atd store may sink past the load

        if (((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_flg & EM34_EF_WIDE_CK)
        {
            Sca_ck_em(pEm, SCA_EM_WALL | SCA_EM);
        }
        else
        {
            Sca_ck_em(pEm, SCA_EM);
        }

        ((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_flg &= ~EM34_EF_WIDE_CK;

        if (!(((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_flg & EM34_EF_ATK_FULL) && pEm->Atd[0].At_w < 1400)
        {
            pEm->Atd[0].At_w += 10;
            pEm->Atd[0].At_d += 10;
            pEm->Atd[0].W += 10;
            pEm->Atd[0].D += 10;
        }

        pEm->Be_flg &= ~KAGE_MASK;
        if (pEm->Ground)
        {
            pEm->Be_flg |= KAGE_MASK;
        }
    }
}

static VOID Em34_after(ENEMY_WORK* pEm)
{
    if (pEm->Type & TYPE_34_CHANGED)
    {
        Em34_Jh_move(pEm);
    }
}

static VOID Em34_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;
    SVECTOR Sv;                     // unused; reserves a stack slot
    register ULONG i;
    register PARTS_W* pP;           // part 26 (neck)
    register KAGE_WORK9* pK9;       // shadow work block

    *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM34_R1_CHANGE, RNO_INIT);

    pEm->Damage_flg = 0;
    pEm->Sce_flg = SCE_FLG_CLEAR;
    pEm->Down_cnt = 0;
    pEm->Damage_cnt = DAMAGE_CNT_NONE;

    if (SysFlag(SYS_WESTERN_VER))
    {
        pEm->Life = 1000;
        if (SysFlag(SYS_EASY_MODE))
        {
            pEm->Life = 900;
        }
    }
    else
    {
        pEm->Life = 1100;
        if (SysFlag(SYS_EASY_MODE))
        {
            pEm->Life = 1000;
        }
    }

    pEm->D_life_u = -126;
    pEm->D_life_c = -126;
    pEm->D_life_d = -126;

    pP = &pEm->pSin_parts_ptr[26];
    pEm->Neck_flg = 0;
    pEm->Neck_no = 26;
    PartsNeck(pP)->N_rot_y = 0;
    PartsNeck(pP)->N_rot_z = 0;
    PartsNeck(pP)->Add_dir_y = 0x10;
    PartsNeck(pP)->Add_dir_z = 0x20;
    PartsNeck(pP)->L_rot_y = 0xE4;
    PartsNeck(pP)->L_rot_z = 0xD4;

    ((EM34_FREE*)EM_FREE_AREA(pEm))->Dm_timer0 = 0;
    ((EM34_FREE*)EM_FREE_AREA(pEm))->Dm_cnt = 0;
    ((EM34_FREE*)EM_FREE_AREA(pEm))->At_timer = 0;
    ((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_flg = 0;
    ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_r0 = 0;
    ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_r1 = 0;
    ((EM34_FREE*)EM_FREE_AREA(pEm))->Kubi_dir_z = 0;
    ((EM34_FREE*)EM_FREE_AREA(pEm))->Tj_r = 0;
    ((EM34_FREE*)EM_FREE_AREA(pEm))->Iki = 0;
    ((EM34_FREE*)EM_FREE_AREA(pEm))->J_timer0 = 0;
    ((EM34_FREE*)EM_FREE_AREA(pEm))->J_timer1 = 0;
    ((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_timer = 0;
    ((EM34_FREE*)EM_FREE_AREA(pEm))->Cu_cnt = 0;
    ((EM34_FREE*)EM_FREE_AREA(pEm))->Kin_cnt = 0;
    EM34_GRAB_TIMER(pEm) = 0;

    pEm->nOba = 2;
    pEm->Atd[0].Ofs_x = 400;
    pEm->Atd[0].Ofs_y = -2000;
    pEm->Atd[0].Ofs_z = 0;
    pEm->Atd[0].At_w = 1100;
    pEm->Atd[0].At_h = 2000;
    pEm->Atd[0].At_d = 1100;
    pEm->Atd[0].W = 1100;
    pEm->Atd[0].D = 1100;

    pEm->Atd[1].Ofs_x = 0;
    pEm->Atd[1].Ofs_y = -2000;
    pEm->Atd[1].Ofs_z = 0;
    pEm->Atd[1].At_w = 1000;
    pEm->Atd[1].At_h = 2000;
    pEm->Atd[1].At_d = 1000;
    pEm->Atd[1].W = 1000;
    pEm->Atd[1].D = 1000;

    Em34_Me[0].Tate = 0;
    Em34_Me[0].Yoko = 0;
    Em34_Me[0].Tate_d = 0;
    Em34_Me[0].Yoko_d = 0;
    Em34_Me[0].Tate_mv = 0;
    Em34_Me[0].Yoko_mv = 0;
    Em34_Me[0].Tate_a = 0;
    Em34_Me[0].Yoko_a = 0;

    Em34_Me[1].Tate = 0;
    Em34_Me[1].Yoko = 0;
    Em34_Me[1].Tate_d = 0;
    Em34_Me[1].Yoko_d = 0;
    Em34_Me[1].Tate_mv = 0;
    Em34_Me[1].Yoko_mv = 0;
    Em34_Me[1].Tate_a = 0;
    Em34_Me[1].Yoko_a = 0;

    Em34_Me[2].Tate = 0;
    Em34_Me[2].Yoko = 0;
    Em34_Me[2].Tate_d = 0;
    Em34_Me[2].Yoko_d = 0;
    Em34_Me[2].Tate_mv = 0;
    Em34_Me[2].Yoko_mv = 0;
    Em34_Me[2].Tate_a = 0;
    Em34_Me[2].Yoko_a = 0;

    pEm->Eff_at_r = 800;

    pEm->Be_flg |= EM_BE_HIT_PART_MASK;

    SetMove(pEm, 0, 0, 0);

    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);

    Kage_work9_set(&pEm->pKage_work, 0, 0x70805DC, 0, pEm->pSin_parts_ptr->Workm.t);

    G.pPldamage_Em[pEm->Id - PLD_COUNT] = PLDAMEGE_EM;
    G.pPldie_Em[pEm->Id - PLD_COUNT] = PLDIE_EM;

    pEm->Be_flg |= EM_BE_FALLING;

    pEm->Be_flg &= ~EM_BE_SND_RELATED;

    G.pFree_work = (UCHAR*)Em34_Jh_init(pEm, G.pFree_work);
    pEm->pTafter_func = Em34_after;

    G.Player.pEnemy_ptr = (ULONG*)pEm;
    G.Player.pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
    G.Player.pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;

    if (!pEm->Type)
    {
        pP_ptr = pEm->pSin_parts_ptr;
        i = 27;
        while (i)
        {
            ((SHORT*)pP_ptr->pSa_dat_head)[6] = 0x1000;
            Sa_parts_allmv(pEm, pP_ptr);
            pP_ptr++;
            i--;
        }

        Sa_parts_offset_allmv(pEm, pEm->pSin_parts_ptr);

        pEm->Routine_1 = EM34_R1_WALK;
        pEm->pSin_parts_ptr[26].Be_flg &= ~EM34_PARTS_BE_HEAD_GONE;
        Chg_t = 100;
        pEm->Type = TYPE_34_1ST_FORM;
        pP_ptr = &pEm->pSin_parts_ptr[10];
        *(SHORT*)&pP_ptr->pSa_dat_head[4] = 0;    // cast address, not a PLUS: the Chg_t store schedules before it
        *(SHORT*)&pP_ptr->pSa_dat_head[5] = 0;
        *(SHORT*)&pP_ptr->pSa_dat_head[6] = 0;
        *(SHORT*)&pP_ptr->pSa_dat_head[7] = 0;
        Sa_parts_allmv(pEm, pP_ptr);
        pEm->Routine_1 = EM34_R1_APPEAR;
        ((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_flg |= EM34_EF_ATK_FULL;

        pEnemy_damage_tbl[pEm->Id - PLD_COUNT] = Em34_damage_tbl0;
        ((KAGE_WORK9*)pEm->pKage_work)->Be_flg = 0;
        pEm->Type |= EM_TYPE_SCE_FLG;
    }
    else
    { // Life + 100 is overwritten below
        pEm->Type = TYPE_34_2ND_FORM;
        pEm->Life += 100;
        pEm->pSin_parts_ptr[26].Be_flg |= EM34_PARTS_BE_HEAD_GONE;
        pP_ptr = pEm->pSin_parts_ptr;
        i = 27;
        while (i)
        {
            ((SHORT*)pP_ptr->pSa_dat_head)[6] = 0;
            Sa_parts_allmv(pEm, pP_ptr);
            pP_ptr++;
            i--;
        }

        Sa_parts_offset_allmv(pEm, pEm->pSin_parts_ptr);
        pEm->Life = 700;
        if (SysFlag(SYS_EASY_MODE))
        {
            pEm->Life = 500;
        }
        pEm->Atd[0].Ofs_y = -1500;
        pEm->Atd[0].At_h = 1500;
        pEm->Atd[1].Ofs_y = -1500;
        pEm->Atd[1].At_h = 1500;
        pEm->Sce_free0 |= EM34_SCE_2ND_FORM;
        pK9 = (KAGE_WORK9*)pEm->pKage_work;
        pK9->Half_x = 2300;
        pK9->Half_z = 1300;
        pEm->Be_flg |= EM_BE_SND_RELATED;
        pEnemy_damage_tbl[pEm->Id - PLD_COUNT] = Em34_damage_tbl1;
        *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM34_R1_CHARGE, RNO_INIT);
        ((EM34_FREE*)EM_FREE_AREA(pEm))->At_timer = 90;
        EM34_GRAB_TIMER(pEm) = 90;
        ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_r0 = 0;
        ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_r1 = 0;
        ((EM34_FREE*)EM_FREE_AREA(pEm))->J_timer0 = 0;
        pEm->Spd_x = 0;
        pEm->Spd_y = 0;
        pEm->Spd_z = 0;
        pEm->Be_flg &= ~EM_BE_HIT_PART2;
        pEm->Damage_cnt &= ~DAMAGE_CNT_HOLD;
        ((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_flg &= ~EM34_EF_ATK_FULL;
        pEm->Atd[0].At_w -= 50;
        pEm->Atd[0].At_d -= 50;
        pEm->Atd[0].W -= 50;
        pEm->Atd[0].D -= 50;
    }
}

static VOID Em34_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Em34_Move_type[pEm->Type & EM_TYPE_MOVE_MASK](pEm, Kan, Seq);

    if ((((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_flg & (EM34_EF_JUMP_PEND | EM34_EF_JUMP_SWAPPED)) == EM34_EF_JUMP_SWAPPED)
    {
        *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_DIE, RNO_INIT, RNO_INIT);
    }
}

static VOID Em34_Move_type00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Em34_mv_br_type00[pEm->Routine_1](pEm);

    Em34_mv_type00[pEm->Routine_1](pEm, Kan, Seq);
}

static VOID Em34_Move_type01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Em34_mv_br_type00[pEm->Routine_1](pEm);

    Em34_mv_type00[pEm->Routine_1](pEm, Kan, Seq);
}

static VOID Em34_mv00_br(ENEMY_WORK* pEm)
{
    Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, ANGLE_90);
    Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 800);
}

static VOID Em34_mv00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;
    register ULONG i;               // random jitter for the part 10 and 26 weights
    register KAGE_WORK9* pK9;       // shadow work block
    SVECTOR Sv0;                    // unused; reserves a stack slot
    register PARTS_W* pP;

    switch (pEm->Routine_2)
    {
        case RNO_INIT:
        SetMove(pEm, 11, 0, 15);
        pEm->Routine_2 = EM34_CHANGE_FALL;
        pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW;
        pEm->Damage_cnt |= DAMAGE_CNT_HOLD;
        pEm->Life = 700;
        if (SysFlag(SYS_EASY_MODE))
        {
            pEm->Life = 500;
        }

        pEm->Sce_free0 |= EM34_SCE_2ND_FORM;

        break;

        case EM34_CHANGE_FALL:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        pEm->Routine_2 += JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
        Add_speedXZ(pEm, 0);
        break;

        case EM34_CHANGE_SWELL_SETUP:
        pEm->Timer0 = 150;
        pEm->Routine_2 = EM34_CHANGE_SWELL;
        pEm->Timer1 = 0x1000;

        case EM34_CHANGE_SWELL:
        pP = &pEm->pSin_parts_ptr[10];
        ((SHORT*)pP->pSa_dat_head)[6] = pEm->Timer1 + (SCHAR)Em34_iki[((EM34_FREE*)EM_FREE_AREA(pEm))->Iki] * 3;

        if (pEm->Timer0 < 80)
        {
            ((SHORT*)pP->pSa_dat_head)[6] += (Rnd() & 0x3F) * (1 - ((pEm->Timer0 & 1) << 1));
            if (!(pEm->Timer0 & 1))
            { // leaves pP on part 15 for the jitter below
                pP_ptr = pEm->pSin_parts_ptr;
                EspCall(0x00, Rnd() & 1, 0, (Rnd() << 2) + 0x830, Rnd() << 4, &pP_ptr[11].Workm, 0);
                pP_ptr = pEm->pSin_parts_ptr;
                pP = &pP_ptr[15];
                EspCall(0x00, Rnd() & 1, 0, (Rnd() << 2) + 0x830, Rnd() << 4, &pP_ptr[15].Workm, 0);
            }
        }

        if (pEm->Timer0 < 30 && !(pEm->Timer0 & 1))
        {
            pP_ptr = pEm->pSin_parts_ptr;
            EspCall(0x00, Rnd() & 1, 0, (Rnd() << 2) + ONE, Rnd() << 4, &pP_ptr[11].Workm, 0);
            pP_ptr = pEm->pSin_parts_ptr;
            pP = &pP_ptr[15];
            EspCall(0x00, Rnd() & 1, 0, (Rnd() << 2) + ONE, Rnd() << 4, &pP_ptr[15].Workm, 0);
        }

        if (pEm->Timer0 < 30)
        {
            ((SHORT*)pP->pSa_dat_head)[6] += (Rnd() & 0x3F) * (1 - ((pEm->Timer0 & 1) << 1));

            ((EM34_FREE*)EM_FREE_AREA(pEm))->Iki++;
            ((EM34_FREE*)EM_FREE_AREA(pEm))->Iki &= 0x3F;

            pP = &pEm->pSin_parts_ptr[26];
            ((SHORT*)pP->pSa_dat_head)[6] = pEm->Timer1 + (SCHAR)Em34_iki[((EM34_FREE*)EM_FREE_AREA(pEm))->Iki] * 3;

            Sa_parts_allmv(pEm, pP);
            pEm->Timer1 -= 0x30;
        }

        if ((USHORT)pEm->Timer0-- == 0)    // cast keeps the old-value test
        {
            pEm->Routine_2 = EM34_CHANGE_MORPH_SETUP;
        }

        ((EM34_FREE*)EM_FREE_AREA(pEm))->Iki++;
        ((EM34_FREE*)EM_FREE_AREA(pEm))->Iki &= 0x3F;

        pP = &pEm->pSin_parts_ptr[10];
        Sa_parts_allmv(pEm, pP);
        break;

        case EM34_CHANGE_MORPH_SETUP:
        SetMove(pEm, 12, 0, 15);
        pEm->Routine_2 = EM34_CHANGE_MORPH;

        pEm->Atd[0].Ofs_y = -1500;
        pEm->Atd[0].At_h = 1500;
        pEm->Atd[1].Ofs_y = -1500;
        pEm->Atd[1].At_h = 1500;

        pEm->Timer1 = 0;

        case EM34_CHANGE_MORPH:

        pK9 = (KAGE_WORK9*)pEm->pKage_work;
        pK9->Half_x += 100;
        if (pK9->Half_x > 2300)
        {
            pK9->Half_x = 2300;
        }

        pK9->Half_z -= 10;
        if (pK9->Half_z < 1300)
        {
            pK9->Half_z = 1300;
        }

        pEm->Routine_2 += JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);

        pP = pEm->pSin_parts_ptr;
        Kan = 0;    // Kan (dead after JointMove) is reused as the loop counter
        while (Kan < 27)
        {
            if (Kan == 10 || Kan == 26)
            {
                Kan++;
                pP++;
                continue;
            }

            ((SHORT*)pP->pSa_dat_head)[6] -= 0x40;
            if (((SHORT*)pP->pSa_dat_head)[6] < 0)
            {
                ((SHORT*)pP->pSa_dat_head)[6] = 0;
            }

            Sa_parts_allmv(pEm, pP);

            Kan++;
            pP++;
        }

        if (pEm->Move_cnt && !(pEm->Type & TYPE_34_CHANGED))
        {
            pP = &pEm->pSin_parts_ptr[10];
            ((SHORT*)pP->pSa_dat_head)[6] -= pEm->Timer1;
            ((SHORT*)pP->pSa_dat_head)[6] += Rnd() * (1 - ((pEm->Timer0 & 1) << 1));

            if (((SHORT*)pP->pSa_dat_head)[6] < 0)
            {
                ((SHORT*)pP->pSa_dat_head)[6] = 0;
                pEm->Type |= TYPE_34_CHANGED;
                pEm->pSin_parts_ptr[26].Be_flg |= EM34_PARTS_BE_HEAD_GONE;
                ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_r0 = 4;
                ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_r1 = 0;
            }

            pP = &pEm->pSin_parts_ptr[26];
            ((SHORT*)pP->pSa_dat_head)[6] -= pEm->Timer1;
            if (((SHORT*)pP->pSa_dat_head)[6] < 0)
            {
                ((SHORT*)pP->pSa_dat_head)[6] = 0;
            }

            Sa_parts_allmv(pEm, pP);
        }
        pEm->Timer1 += 2;

        pP = &pEm->pSin_parts_ptr[10];
        i = Rnd() & 0x3F;
        i *= 1 - ((pEm->Timer0 & 1) << 1);    // two statements: the compiler computes the masked Rnd() in i's register
        ((SHORT*)pP->pSa_dat_head)[6] += i;
        Sa_parts_allmv(pEm, pP);
        pP = &pEm->pSin_parts_ptr[26];
        ((SHORT*)pP->pSa_dat_head)[6] += i;
        Sa_parts_allmv(pEm, pP);

        pEm->Timer0++;

        if (pEm->Move_cnt == 120)
        {
            ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_r0 = 3;
            ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_r1 = 0;
        }
        if (pEm->Move_cnt == 140)
        {
            ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_r0 = 4;
            ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_r1 = 0;

            pEm->Be_flg |= EM_BE_SND_RELATED;
        }

        if ((pEm->Move_cnt & 1) && pEm->Move_cnt < 45)
        {
            pP = &pEm->pSin_parts_ptr[11];
            EspCall(0x00, Rnd() & 1, 0, (Rnd() << 2) + ONE, Rnd() << 4, &pP->Workm, 0);
            pP = &pEm->pSin_parts_ptr[15];
            EspCall(0x00, Rnd() & 1, 0, (Rnd() << 2) + 0xC18, Rnd() << 4, &pP->Workm, 0);
            pP = &pEm->pSin_parts_ptr[16];
            EspCall(0x00, Rnd() & 1, 0, (Rnd() << 2) + ONE, Rnd() << 4, &pP->Workm, 0);
        }
        break;
        case EM34_CHANGE_ROAR_SETUP:
        SetMove(pEm, 10, 0, 7);
        pEm->Routine_2 = EM34_CHANGE_ROAR;
        pEm->Type = TYPE_34_CHANGED;

        pEnemy_damage_tbl[pEm->Id - PLD_COUNT] = Em34_damage_tbl1;
        pEm->Be_flg &= ~EM_BE_HIT_PART2;

        pEm->pSin_parts_ptr[26].Be_flg |= EM34_PARTS_BE_HEAD_GONE;
        pP = &pEm->pSin_parts_ptr[26];
        ((SHORT*)pP->pSa_dat_head)[6] = 0;
        pP = &pEm->pSin_parts_ptr[10];
        ((SHORT*)pP->pSa_dat_head)[6] = 0;

        case EM34_CHANGE_ROAR:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200))
        {
            pEm->Routine_2 = EM34_CHANGE_IDLE_SETUP;
            pEm->Sce_free0 |= EM34_SCE_CHANGED;
        }

        Add_speedXZ(pEm, 0);
        break;

        case EM34_CHANGE_IDLE_SETUP:
        SetMove(pEm, 5, 0, 15);
        pEm->Routine_2 = EM34_CHANGE_IDLE;
        pEm->Timer0 = 0;
        pEm->Timer2 = (Rnd() & 0xF) + 1;
        Em34_sake_cnt = 0;
        Snd_se_enem(0, pEm);

        case EM34_CHANGE_IDLE:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100))
        {
            Snd_se_enem(11, pEm);
        }

        if (pEm->Sce_free0 & EM34_SCE_RESUME)
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM34_R1_CHASE, RNO_INIT);
            ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_r0 = 5;
            ((EM34_FREE*)EM_FREE_AREA(pEm))->At_timer = 90;
            EM34_GRAB_TIMER(pEm) = 90;
            ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_r1 = 0;
            ((EM34_FREE*)EM_FREE_AREA(pEm))->J_timer0 = 0;
            pEm->Spd_x = 0;
            pEm->Spd_y = 0;
            pEm->Spd_z = 0;
            pEm->Neck_flg &= ~NECK_FLG_LOCK_BODY_YAW;
            pEm->Damage_cnt &= ~DAMAGE_CNT_HOLD;
            ((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_flg &= ~EM34_EF_ATK_FULL;
            pEm->Atd[0].At_w -= 50;
            pEm->Atd[0].At_d -= 50;
            pEm->Atd[0].W -= 50;
            pEm->Atd[0].D -= 50;
        }

        Add_speedXZ(pEm, 0);
    }
}

static VOID Em34_mv01_br(ENEMY_WORK* pEm)
{
    register SHORT Dir1;    // nonzero: outside the 0x200 facing window
    register SHORT Dir2;    // nonzero: outside the 0x400 facing window
    register ULONG LL;      // distance to the player (pEm->L_pl)
    SVECTOR Sv;             // unused; reserves a stack slot
    VECTOR V;               // unused; reserves a stack slot
    MATRIX M;               // unused; reserves a stack slot

    LL = pEm->L_pl;

    Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, (ANGLE_90 + 500));
    Dir1 = Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, ANGLE_45);
    Dir2 = Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, ANGLE_90);

    if (!Dir1 && LL < 4000 && !((EM34_FREE*)EM_FREE_AREA(pEm))->At_timer)
    {
        *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM34_R1_SWIPE, RNO_INIT);
    }

    if (!Dir2 && LL < 2000)
    {
        *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM34_R1_BACK_OFF, RNO_INIT);
    }

    if (pEm->Life < 700)
    {
        *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM34_R1_CHANGE, RNO_INIT);
        pEm->Damage_cnt |= DAMAGE_CNT_HOLD;
    }
}

static VOID Em34_mv01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    VECTOR Tv;  // box 0 position for Sca_ck_hit

    switch (pEm->Routine_2)
    {
        case RNO_INIT:
        SetMove(pEm, 2, 0, 31);
        pEm->Routine_2 = EM34_WALK_LOOP;
        pEm->Timer0 = 0;

        Em34_sake_cnt = 0;

        Snd_se_enem(0, pEm);

        case EM34_WALK_LOOP:
        if (Em34_sake_cnt)
        {
            Em34_sake_cnt--;
            Goto00(pEm, Em34_back_pos_x, Em34_back_pos_z, -16);
        }
        else
        {
            Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 16);
            if (Goto00_ck(pEm, pEm->Dest_x, pEm->Dest_z, (ANGLE_90 - 200)))
            {
                Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x20);
            }
        }

        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        pEm->Spd_x += 10;

        if (pEm->Sca_info & SCA_HIT_SOLID)
        {
            pEm->Timer0++;
            if (pEm->Timer0 > 90)
            {
                Tv.vx = pEm->Atd[0].X;
                Tv.vy = pEm->Atd[0].Y;
                Tv.vz = pEm->Atd[0].Z;
                Sca_ck_hit(&Tv, 0x6A4, 1, SCA_EM | SCA_NO_PUSH);
                if (*G.pSca_hit_data)
                {    // pointer form: non-struct load, kept in one register
                    Em34_back_pos_x = (*G.pSca_hit_data)->X + ((*G.pSca_hit_data)->W >> 1);
                    Em34_back_pos_z = (*G.pSca_hit_data)->Z + ((*G.pSca_hit_data)->D >> 1);
                    Em34_sake_cnt = 8;
                }
            }
        }
        else
        {
            pEm->Timer0 = 0;
        }

        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x80);
        Add_speedXZ(pEm, 0);
    }
}

static VOID Em34_mv02_br(ENEMY_WORK* pEm)
{
}

static VOID Em34_mv02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    SVECTOR Sv0;                // hit-test offset (zero), later effect offsets
    SVECTOR Sv1;                // hit-test offset (vy 600)
    register PARTS_W* pP_ptr;
    MATRIX M;                   // hand matrix for the hit test
    register SHORT Ck;          // 1 if the player's Cdir_y is within a quarter turn of Dir, inverted for the left arm
    register SHORT Dir;         // bearing from the enemy to the player, offset by -0x400
    register PARTS_W* pP;       // part 8 of the player, origin of a blood effect
    switch (pEm->Routine_2)
    {
        case RNO_INIT:
        pEm->Timer2 = (Rnd() >> (Rnd() & 7)) & 1;

        if (pEm->L_pl < 2500)
        {
            pEm->Timer2 = 1;
        }

        pEm->Timer3 = 0;

        SetMove(pEm, (SCHAR)pEm->Timer2 + 3, 0, 15);
        pEm->Routine_2 = EM34_SWIPE_ATCK;
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x20);

        pEm->Timer1 = 0;
        pEm->Timer0 = 0;
        ((EM34_FREE*)EM_FREE_AREA(pEm))->J_timer0 = 0;

        ((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_flg &= ~EM34_EF_ATK_HIT;

        Snd_se_enem(0, pEm);

        case EM34_SWIPE_ATCK:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100))
        {
            if (((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_flg & EM34_EF_ATK_HIT)
            {
                goto rout2;
            }

            if (G.Player.Life < 0)
            {
                rout2:
                pEm->Routine_2 = EM34_SWIPE_FOLLOW_SETUP;    // also the target of the EM34_EF_ATK_HIT goto
                break;
            }

            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM34_R1_WALK, RNO_INIT);
            ((EM34_FREE*)EM_FREE_AREA(pEm))->At_timer = 10;
        }
        if (!pEm->Timer1 && pEm->L_pl < 4000 && !Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, ANGLE_45) && pEm->Move_cnt == Em34_mv02_tbl[(SCHAR)pEm->Timer2][0] && G.Player.Life >= 0)
        {
            pEm->Timer1 = 1;
            pEm->Timer2 = ~pEm->Timer2 & 1;
            SetMove(pEm, pEm->Timer2 + 3, Em34_mv02_tbl[pEm->Timer2 ^ 1][1], 15);

            Spd_get(pEm, Kan, Seq, JOINT_FWD);
            Spd_get(pEm, Kan, Seq, JOINT_FWD);
            Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x20);

            if (G.Player.Life >= 0)
            {
                G.Player.Damage_cnt &= ~DAMAGE_CNT_HOLD;
            }
        }

        if (MoveFlag(pEm, EM34_SEQ_EVENT))
        {
            Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x80);
            Sv0.vx = 0;
            Sv0.vy = 0;
            Sv0.vz = 0;
            Sv1.vx = 0;
            Sv1.vy = 600;
            Sv1.vz = 0;

            if (!*(SCHAR*)&pEm->Timer2)
            {
                Em34_hand_right(pEm, &M);
            }
            else
            {
                Em34_hand_left(pEm, &M);
            }

            if ((L_pos_ckXZM(&M, &G.Player.Pos_x, 1700, &Sv0) || L_pos_ckXZM(&M, &G.Player.Pos_x, 1500, &Sv1)) && !G.Player.Damage_cnt)
            {
                Dir = Direction_ck(pEm->Pos_x, pEm->Pos_z, G.Player.Pos_x, G.Player.Pos_z) - ANGLE_90;

                Ck = ((G.Player.Cdir_y - Dir + ANGLE_90) & ANGLE_MASK) < ANGLE_180;

                if (*(SCHAR*)&pEm->Timer2)
                {
                    Ck ^= 1;
                }

                if (Pl_life_down(15, 0) != 2)
                {
                    *(ULONG*)&G.Player.Routine_0 = ((Ck | PL_R1_DM_STAGGER_0) << 8) + PL_R0_DAMAGE;
                }
                else
                {
                    *(ULONG*)&G.Player.Routine_0 = ((SCHAR)pEm->Timer2 << 8) + PL_R0_EM_DIE;
                    pEm->Damage_cnt |= DAMAGE_CNT_HOLD;
                    G.System_flg |= SYS_DIE_BLOOD;
                }

                G.Player.Damage_cnt |= DAMAGE_CNT_HOLD;
                G.Player.pEnemy_ptr = (ULONG*)pEm;

                pEm->Timer3 = 6;
                pEm->Timer0 = (SCHAR)pEm->Timer2;

                Snd_se_enem(3, pEm);
                Em34_Tume_color(pEm, (SCHAR)pEm->Timer2);
                ((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_flg |= EM34_EF_ATK_HIT;
                Pad_vib_set0(8, 0);
                Pad_vib_set1(8, 250, 4);
            }

            Sv0.vx = 0;
            Sv0.vy = -500;
            Sv0.vz = 0;
            ApplyMatrixSV(&M, &Sv0, &Sv0);
            M.t[0] += Sv0.vx;
            M.t[1] += Sv0.vy;
            M.t[2] += Sv0.vz;
            Sca_get_ground(&M.t[0], 600, SCA_PL, SCA_GROUND_MAP);
            if (Ground_in_flg)
            {
                pP_ptr = &pEm->pSin_parts_ptr[19 - (SCHAR)pEm->Timer2 * 5];
                Sv0.vx = 0;
                Sv0.vy = -500;
                Sv0.vz = 0;
                EspCall(0x01, 6, 0, 0x1FA0, pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
                Sv0.vx -= (Rnd() & 0x7F) - 0x40;
                EspCall(0x01, 6, 0, 0x1FA0, pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
                Sv0.vy -= Rnd() - 0x80;
                EspCall(0x01, 6, 0, 0x1FA0, pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
                Sv0.vz -= (Rnd() & 0x7F) - 0x40;
                EspCall(0x01, 6, 0, 0x1FA0, pEm->Cdir_y, &pP_ptr->Workm, &Sv0);

                if (!((EM34_FREE*)EM_FREE_AREA(pEm))->J_timer0)
                {
                    Snd_se_enem(4, pEm);
                    ((EM34_FREE*)EM_FREE_AREA(pEm))->J_timer0 = 7;
                }
            }
        }

        if (((EM34_FREE*)EM_FREE_AREA(pEm))->J_timer0)
        { // EM_MAIN also decrements it: 2 per frame
            ((EM34_FREE*)EM_FREE_AREA(pEm))->J_timer0--;
        }

        if (pEm->Timer3)
        {
            (pEm->Timer3)--;
            if (!pEm->Timer0)
            {
                Em34_hand_right(pEm, &M);
            }
            else
            {
                Em34_hand_left(pEm, &M);
            }
            Sv0.vx = 256 - Rnd() * 2;
            Sv0.vy = 1256 - Rnd() * 2;
            Sv0.vz = 256 - Rnd() * 2;
            pP_ptr = &pEm->pSin_parts_ptr[19 - pEm->Timer0 * 5];
            pP_ptr->Workm = M;
            EspCall(0x00, 0, 0, (Rnd() << 2) | ONE, pEm->Cdir_y, &pP_ptr->Workm, &Sv0);

            pP_ptr = G.Player.pSin_parts_ptr;
            Sv0.vx = 256 - Rnd() * 2;
            Sv0.vy = -200;
            Sv0.vz = 256 - Rnd() * 2;
            EspCall(0x00, 0, 0, (Rnd() << 2) | ONE, 0, &pP_ptr->Workm, &Sv0);

            pP = &G.Player.pSin_parts_ptr[8];
            Sv0.vx = 256 - Rnd() * 2;
            Sv0.vy = 0;
            Sv0.vz = 256 - Rnd() * 2;
            EspCall(0x00, 0, 0, (Rnd() << 2) | ONE, 0, &pP->Workm, &Sv0);
        }

        Add_speedXZ(pEm, 0);
        break;

        case EM34_SWIPE_FOLLOW_SETUP:
        SetMove(pEm, 9, 0, 15);
        pEm->Routine_2 = EM34_SWIPE_FOLLOW;

        case EM34_SWIPE_FOLLOW:
        if (pEm->Hokan_flg)
        {
            Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x20);
        }

        if (pEm->Move_cnt >= 26)
        {
            if (Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, (ANGLE_90 - 200)) || pEm->L_pl > 5000)
            {
                if (G.Player.Life < 0)
                {
                    pEm->Routine_2 = EM34_SWIPE_STAY;
                    break;
                }
                *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM34_R1_WALK, RNO_INIT);
                ((EM34_FREE*)EM_FREE_AREA(pEm))->At_timer = 5;
            }
        }

        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100))
        {
            if (G.Player.Life < 0)
            {
                pEm->Routine_2 = EM34_SWIPE_STAY;
                break;
            }
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM34_R1_WALK, RNO_INIT);
            ((EM34_FREE*)EM_FREE_AREA(pEm))->At_timer = 10;
        }
        Add_speedXZ(pEm, 0);
        break;
        case EM34_SWIPE_STAY:
        break;
    }
}

static VOID Em34_mv03_br(ENEMY_WORK* pEm)
{
    register SHORT Dir0;    // nonzero: outside the 1524 turn window
    register SHORT Dir1;    // nonzero: outside the 712 turn window
    register SHORT Dir2;    // nonzero: outside the 0x338 turn window
    register SHORT Dir3;    // nonzero: outside the 0x100 turn window
    register ULONG LL;      // distance to the player (pEm->L_pl)
    SVECTOR Sv;             // unused; reserves a stack slot
    VECTOR V;               // unused; reserves a stack slot
    MATRIX M;               // unused; reserves a stack slot

    LL = pEm->L_pl;

    Dir0 = Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, (ANGLE_90 + 500));
    Dir1 = Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, (ANGLE_45 + 200));
    Dir2 = Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, (ANGLE_90 - 200));
    Dir3 = Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x100);

    if (!(((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_flg & EM34_EF_ON_LEDGE))
    {
        if (!G.Player.Damage_cnt)
        {
            if (!Dir2 && LL < 3300 && !((EM34_FREE*)EM_FREE_AREA(pEm))->At_timer)
            {
                *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM34_R1_ATCK, RNO_INIT);
                if (((EM34_FREE*)EM_FREE_AREA(pEm))->Cu_cnt)
                {
                    ((EM34_FREE*)EM_FREE_AREA(pEm))->Cu_cnt--;
                }
            }

            if (!EM34_GRAB_TIMER(pEm) && !Dir3 && LL < 3800 && (!((EM34_FREE*)EM_FREE_AREA(pEm))->Cu_cnt || G.Player.Life < 30))
            {
                *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM34_R1_GRAB, RNO_INIT);
                ((EM34_FREE*)EM_FREE_AREA(pEm))->Cu_cnt = (Rnd() & 3) + 3;
                if ((pEm->Type & EM_TYPE_SUB_MASK) == TYPE_34_2ND_FORM)
                {
                    ((EM34_FREE*)EM_FREE_AREA(pEm))->Cu_cnt = (Rnd() & 1) + 2;
                }
                return;
            }
        }

        if (Dir2)
        {
            ((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_timer++;
        }

        if ((pEm->Type & EM_TYPE_SUB_MASK) != TYPE_34_2ND_FORM && Em34_uppos >= 3 && Dir2 && !((EM34_FREE*)EM_FREE_AREA(pEm))->J_timer0)
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM34_R1_POINT_JUMP, RNO_INIT);
            ((EM34_FREE*)EM_FREE_AREA(pEm))->Jump_num = (Rnd() & 1) + 1;
        }

        if ((pEm->Type & EM_TYPE_SUB_MASK) != TYPE_34_2ND_FORM && Em34_uppos && Dir0 && ((EM34_FREE*)EM_FREE_AREA(pEm))->J_timer0 < 45 && ((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_timer > 100)
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM34_R1_POINT_JUMP, RNO_INIT);
            ((EM34_FREE*)EM_FREE_AREA(pEm))->Jump_num = (Rnd() & 1) + 1;
        }

        if (!Dir1 && LL > 3000 && !((EM34_FREE*)EM_FREE_AREA(pEm))->J_timer0 && (pEm->Status_flg & STATUS_FLG_ROOT_CK))
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM34_R1_LEAP, RNO_INIT);
            ((EM34_FREE*)EM_FREE_AREA(pEm))->Up_cnt++;

            if (G.Player.Routine_1 == PL_R1_MV_AIM)
            {
                *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM34_R1_WINDUP, RNO_INIT);
            }
        }

        if ((pEm->Type & EM_TYPE_SUB_MASK) != TYPE_34_2ND_FORM && ((EM34_FREE*)EM_FREE_AREA(pEm))->Up_cnt >= 5 && Em34_uppos)
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM34_R1_POINT_JUMP, RNO_INIT);
            ((EM34_FREE*)EM_FREE_AREA(pEm))->Jump_num = (Rnd() & 3) + 1;
        }

        if (((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_timer > 200)
        {
            if (pEm->Status_flg & STATUS_FLG_ROOT_CK)
            {
                *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM34_R1_LEAP, RNO_INIT);
            }
            else
            {
                *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM34_R1_CHARGE, RNO_INIT);
            }

            if ((pEm->Type & EM_TYPE_SUB_MASK) != TYPE_34_2ND_FORM && (Rnd() & 3) && Em34_uppos)
            {
                *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM34_R1_POINT_JUMP, RNO_INIT);
                ((EM34_FREE*)EM_FREE_AREA(pEm))->Jump_num = (Rnd() & 1) + 1;
            }
        }

        if (LL > 8000 && !((EM34_FREE*)EM_FREE_AREA(pEm))->J_timer0 && !(pEm->Status_flg & STATUS_FLG_ROOT_CK))
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM34_R1_CHARGE, RNO_INIT);
        }

        if (!Dir2 && LL < 2500 && G.Player.Life < 0)
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM34_R1_MOT18, RNO_INIT);
        }
    }
    else
    {
        ((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_timer++;

        if (Em34_uppos >= 3)
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM34_R1_LEDGE_JUMP, RNO_INIT);
            ((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_timer = 0;

            if (((EM34_FREE*)EM_FREE_AREA(pEm))->Jump_num)
            {
                ((EM34_FREE*)EM_FREE_AREA(pEm))->Jump_num--;
            }
        }

        if (!((EM34_FREE*)EM_FREE_AREA(pEm))->Jump_num && !Dir1)
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM34_R1_LEAP, RNO_INIT);
            ((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_timer = 0;

            if (LL > 8000 || !(Rnd() & 3))
            {
                *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM34_R1_JUMP, RNO_INIT);
                ((EM34_FREE*)EM_FREE_AREA(pEm))->Tj_r = 5;
            }
        }

        if (((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_timer > 150)
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM34_R1_LEAP, RNO_INIT);
            if (LL > 8000)
            {
                *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM34_R1_JUMP, RNO_INIT);
                ((EM34_FREE*)EM_FREE_AREA(pEm))->Tj_r = 5;
            }
            if (Em34_uppos)
            {
                *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM34_R1_LEDGE_JUMP, RNO_INIT);
                ((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_timer = 0;
                if (((EM34_FREE*)EM_FREE_AREA(pEm))->Jump_num)
                {
                    ((EM34_FREE*)EM_FREE_AREA(pEm))->Jump_num--;
                }
            }
        }
    }
}

static VOID Em34_mv03(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    VECTOR Tv;  // unused; reserves a stack slot

    ((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_flg |= EM34_EF_WIDE_CK;

    switch (pEm->Routine_2)
    {
        case RNO_INIT:
        SetMove(pEm, 5, 0, 15);
        pEm->Routine_2 = EM34_CHASE_LOOP;

        pEm->Timer0 = 0;

        pEm->Timer2 = (Rnd() & 0xF) + 1;

        Em34_sake_cnt = 0;

        Snd_se_enem(0, pEm);

        case EM34_CHASE_LOOP:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        if (pEm->Spd_x > 20)
        {
            Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 4);
        }

        if (pEm->Spd_x > 30)
        {
            Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 8);
        }

        if (((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_flg & EM34_EF_ON_LEDGE)
        {
            Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 8);
            if (*(SCHAR*)&pEm->Timer2)
            {
                Goto00(pEm, pEm->Dest_x, pEm->Dest_z, *(SCHAR*)&pEm->Timer2);
            }
        }

        if (pEm->L_pl < 3500 && !(((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_flg & EM34_EF_ON_LEDGE))
        {
            ((EM34_FREE*)EM_FREE_AREA(pEm))->Kin_cnt++;
            if (((EM34_FREE*)EM_FREE_AREA(pEm))->Kin_cnt > 150 && ((EM34_FREE*)EM_FREE_AREA(pEm))->Cu_cnt >= 2)
            {
                *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM34_R1_JUMP, RNO_INIT);
                ((EM34_FREE*)EM_FREE_AREA(pEm))->Tj_r = 4;
                ((EM34_FREE*)EM_FREE_AREA(pEm))->Kin_cnt = 0;
            }
        }

        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100))
        {
            Snd_se_enem(11, pEm);
        }

        Add_speedXZ(pEm, 0);
    }
}

static VOID Em34_mv04_br(ENEMY_WORK* pEm)
{
}

static VOID Em34_mv04(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    // random values for Timer3, which nothing reads
    CHAR Em34_mv04_z[8] =
    {
        50,    // 0 //
        -50,   // 1 //
        40,    // 2 //
        -40,   // 3 //
        0,     // 4 //
        0,     // 5 //
        80,    // 6 //
        -80    // 7 //
    };

    register SHORT Do_x;        // a third of Spd_x, the braking step
    register SHORT Do_z;        // a third of Spd_z, the braking step
    register PARTS_W* pP_ptr;
    SVECTOR Sv0;                // hit-test offset in part 10's frame (vx 1400), later effect offsets
    VECTOR Tv;                  // box 0 position for Sca_ck_hit
    register PARTS_W* pP;       // part 10 of pEm, origin of the hit test
    register SHORT Dir;         // bearing from the enemy to the player
    register SHORT Ck;          // 1 if the player faces away from the enemy (picks the damage variant)

    ((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_flg |= EM34_EF_WIDE_CK;

    switch (pEm->Routine_2)
    {
        case RNO_INIT:
        SetMove(pEm, 0, 0, 7);
        pEm->Routine_2 = EM34_CHARGE_LOOP;

        pEm->Timer2 = 0;
        pEm->Timer0 = 0;
        pEm->Timer1 = 0;

        Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x40);

        pEm->Timer3 = Em34_mv04_z[(Rnd() >> (Rnd() & 3)) & 7];

        ((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_flg &= ~EM34_EF_ATK_HIT;

        Em34_sake_cnt = 0;

        if (Rnd() & 1)
        {
            Snd_se_enem(10, pEm);
        }

        case EM34_CHARGE_LOOP:

        if (!(((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_flg & EM34_EF_ATK_HIT))
        {
            if (Em34_sake_cnt)
            {
                Em34_sake_cnt--;
                Goto00(pEm, Em34_back_pos_x, Em34_back_pos_z, -32);
            }
            else
            {
                Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x40);
            }
        }

        Spd_get(pEm, Kan, Seq, JOINT_FWD);

        if (Goto00_ck(pEm, pEm->Dest_x, pEm->Dest_z, ANGLE_45) || (pEm->Timer2 & 0x40))
        {
            Do_x = ((pEm->Spd_x << 4) / 3) >> 4;
            Do_z = ((pEm->Spd_z << 4) / 3) >> 4;
            pEm->Spd_x -= Do_x;
            pEm->Spd_z -= Do_z;
        }
        if (Goto00_ck(pEm, pEm->Dest_x, pEm->Dest_z, ANGLE_90) || (pEm->Timer2 & 0x40))
        {
            pEm->Spd_x -= Do_x;
            pEm->Spd_z -= Do_z;
        }

        if (((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_flg & EM34_EF_DM_FRAME)
        {
            *(SCHAR*)&pEm->Timer2 = -64;
            Snd_se_enem(11, pEm);
        }

        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100))
        {
            pEm->Timer3 = Em34_mv04_z[(Rnd() >> (Rnd() & 3)) & 7];

            if ((SCHAR)pEm->Timer2 & 0x80)
            {
                if (!(pEm->Timer2 & 0xF))
                {
                    *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM34_R1_CHASE, RNO_INIT);

                    if (Rnd() & 1)
                    {
                        *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM34_R1_JUMP, RNO_INIT);
                        ((EM34_FREE*)EM_FREE_AREA(pEm))->Tj_r = 4;
                    }
                    ((EM34_FREE*)EM_FREE_AREA(pEm))->J_timer0 = 90;
                    if (pEm->Timer2 & 0x40)
                    {
                        ((EM34_FREE*)EM_FREE_AREA(pEm))->At_timer = 30;
                        if (G.Player.Life < 30)
                        {
                            ((EM34_FREE*)EM_FREE_AREA(pEm))->At_timer = 0;
                        }
                    }
                }

                pEm->Timer2--;
            }
        }

        pEm->Spd_x += 10;
        if (pEm->Sca_info & SCA_HIT_SOLID)
        {
            pEm->Timer0++;
            if (pEm->Timer0 > 90)
            {
                Tv.vx = pEm->Atd[0].X;
                Tv.vy = pEm->Atd[0].Y;
                Tv.vz = pEm->Atd[0].Z;
                Sca_ck_hit(&Tv, 0x6A4, 1, SCA_EM | SCA_NO_PUSH);
                if (*G.pSca_hit_data)
                {    // pointer form: non-struct load, kept in one register
                    Em34_back_pos_x = (*G.pSca_hit_data)->X + ((*G.pSca_hit_data)->W >> 1);
                    Em34_back_pos_z = (*G.pSca_hit_data)->Z + ((*G.pSca_hit_data)->D >> 1);
                    Em34_sake_cnt = 4;
                }
            }
        }
        else
        {
            pEm->Timer0 = 0;
        }

        if (pEm->Spd_x > 200 && !(pEm->Timer2 & 0x40))
        {
            pP = &pEm->pSin_parts_ptr[10];
            Sv0.vx = 1400;
            Sv0.vy = 0;
            Sv0.vz = 0;
            if (L_pos_ckXZM(&pP->Workm, &G.Player.Pos_x, 1500, &Sv0) && !G.Player.Damage_cnt)
            {
                Dir = Direction_ck(pEm->Pos_x, pEm->Pos_z, G.Player.Pos_x, G.Player.Pos_z);

                Ck = ((G.Player.Cdir_y - Dir + ANGLE_90) & ANGLE_MASK) < ANGLE_180;

                Pl_life_down(20, 1);
                *(ULONG*)&G.Player.Routine_0 = ((Ck | PL_R1_DM_STAGGER_0) << 8) + PL_R0_DAMAGE;
                G.Player.Damage_cnt |= DAMAGE_CNT_HOLD;
                G.Player.pEnemy_ptr = (ULONG*)pEm;

                pEm->Timer1 = 6;
                ((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_flg |= EM34_EF_ATK_HIT;
                Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, -128);
                Snd_se_enem(7, pEm);
                Pad_vib_set0(3, 0);
                Pad_vib_set1(15, 250, 0);
            }
        }

        if (pEm->L_pl < 4500 && !((SCHAR)pEm->Timer2 & 0x80))
        {
            *(SCHAR*)&pEm->Timer2 = -127;
        }

        Add_speedXZ(pEm, 0);
    }

    if (pEm->Timer1)
    {
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, -16);
        pEm->Timer1--;

        Sv0.vx = 1900;
        Sv0.vy = 256 - Rnd() * 2;
        Sv0.vz = 256 - Rnd() * 2;
        pP_ptr = &pEm->pSin_parts_ptr[10];
        EspCall(0x00, 0, 0, (Rnd() << 2) + 0xC18, pEm->Cdir_y, &pP_ptr->Workm, &Sv0);

        Sv0.vx = 2000;
        EspCall(0x00, 1, 0, (Rnd() << 2) + 0xC18, pEm->Cdir_y, &pP_ptr->Workm, &Sv0);

        pP_ptr = G.Player.pSin_parts_ptr;
        Sv0.vx = 256 - Rnd() * 2;
        Sv0.vy = -200;
        Sv0.vz = 256 - Rnd() * 2;
        EspCall(0x00, 0, 0, (Rnd() << 2) + 0xC18, 0, &pP_ptr->Workm, &Sv0);
    }
}

static VOID Em34_mv05_br(ENEMY_WORK* pEm)
{
}

static VOID Em34_mv05(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register SHORT Ck;          // leap bearing toward the target point (Em34_T_PL_POS), later the Sca_get_ground result
    VECTOR Tv;                  // box 0 position for the wall and ground checks
    SVECTOR Sv;                 // leap velocity (forward distance in vx) passed to Em34_dir_spd
    SVECTOR Sv0;                // hit-test offset in part 10's frame, later effect offsets
    register PARTS_W* pP_ptr;
    register ULONG L;           // distance from the enemy to the leap target point (Em34_pl_pos)
    register PARTS_W* pP;       // part 10 of pEm, origin of the hit test
    register SHORT Dir;         // bearing from the enemy to the player
    register SHORT Ck1;         // 1 if the player faces away from the enemy (picks the damage variant)
    pEm->Timer0++;

    switch (pEm->Routine_2)
    {
        case RNO_INIT:
        SetMove(pEm, 6, 0, 7);
        pEm->Routine_2 = EM34_LEAP_LAUNCH;
        ((EM34_FREE*)EM_FREE_AREA(pEm))->Jyu = 0;

        pEm->Timer3 = 0;
        pEm->Timer2 = 0;

        ((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_flg &= ~EM34_EF_ATK_HIT;

        ((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_timer = 0;

        if (Rnd() & 1)
        {
            ((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_flg |= EM34_EF_JUMPING;
        }
        Pad_vib_set1(8, 100, 15);

        case EM34_LEAP_LAUNCH:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x10);
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);

        if (pEm->Move_cnt == 19)
        {
            pEm->Routine_2 = EM34_LEAP_RISE;

            L = Em34_pl_pos(pEm, &Em34_T_PL_POS, 1500, ((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_flg & EM34_EF_ON_LEDGE);

            Sv.vx = L >> 4;
            if (Sv.vx < 400 && (Rnd() & 1))
            {
                Sv.vx = 400;
            }

            if (Sv.vx > 600)
            {
                Sv.vx = 600;
            }

            if (pEm->Pos_x < -20900 || pEm->Pos_x > -6200 || pEm->Pos_z < -24500 || pEm->Pos_z > -7700)
            {
                if (!(Rnd() & 3))
                {
                    Sv.vx += 300;
                    Goto00(pEm, Em34_T_PL_POS.vx, Em34_T_PL_POS.vz, -64);
                }
            }

            if (((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_flg & EM34_EF_ON_LEDGE)
            {
                Sv.vx = L / 21;
            }

            Sv.vz = 0;
            Sv.vy = -900;

            Ck = Direction_ck(pEm->Pos_x, pEm->Pos_z, Em34_T_PL_POS.vx, Em34_T_PL_POS.vz);

            Em34_dir_spd(pEm, Ck, &Sv);

            ((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_flg |= EM34_EF_JUMP_PEND;

            ((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_flg |= EM34_EF_JUMPING;

            Goto00(pEm, Em34_T_PL_POS.vx, Em34_T_PL_POS.vz, 0x20);

            pEm->Timer0 = 0;
            Snd_se_enem(2, pEm);
        }

        if (pEm->Move_cnt >= 16 && pEm->Pos_y > -1500)
        {
            pP = &pEm->pSin_parts_ptr[10];
            Sv0.vx = 1400;
            Sv0.vy = 0;
            Sv0.vz = 0;
            if (L_pos_ckXZM(&pP->Workm, &G.Player.Pos_x, 1500, &Sv0) && !G.Player.Damage_cnt)
            {
                Dir = Direction_ck(pEm->Pos_x, pEm->Pos_z, G.Player.Pos_x, G.Player.Pos_z);

                Ck1 = ((G.Player.Cdir_y - Dir + ANGLE_90) & ANGLE_MASK) < ANGLE_180;

                Pl_life_down(15, 1);
                *(ULONG*)&G.Player.Routine_0 = (Ck1 << 8) + PL_R0_DAMAGE;
                G.Player.Damage_cnt |= DAMAGE_CNT_HOLD;
                G.Player.pEnemy_ptr = (ULONG*)pEm;

                pEm->Timer2 = 6;
                Snd_se_enem(7, pEm);
                Pad_vib_set0(10, 0);
                Pad_vib_set1(5, 200, 4);
            }
        }

        break;

        case EM34_LEAP_RISE:
        pEm->Routine_2 += JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);

        pEm->Pos_y += pEm->Spd_y;
        pEm->Spd_y += 120 - ((EM34_FREE*)EM_FREE_AREA(pEm))->Jyu;
        ((EM34_FREE*)EM_FREE_AREA(pEm))->Jyu += 2;
        break;

        case EM34_LEAP_FALL_SETUP:
        SetMove(pEm, 13, 0, 15);
        pEm->Routine_2 = EM34_LEAP_FALL;

        case EM34_LEAP_FALL:
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x20);
        if (((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_flg & EM34_EF_FALLING)
        {
            Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x80);
        }

        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);

        pEm->Pos_y += pEm->Spd_y;
        pEm->Spd_y += 120 - ((EM34_FREE*)EM_FREE_AREA(pEm))->Jyu;
        ((EM34_FREE*)EM_FREE_AREA(pEm))->Jyu += 2;

        if (pEm->Spd_y > 0 && !(((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_flg & EM34_EF_FALLING))
        {
            ((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_flg |= EM34_EF_FALLING;
            SetMove(pEm, 14, 0, 15);
        }

        pEm->Pos_x += pEm->Spd_x;    // Sca_ck_em runs with Spd_x/z added to Pos
        pEm->Pos_z += pEm->Spd_z;
        Sca_ck_em(pEm, SCA_EM);
        pEm->Pos_x -= pEm->Spd_x;
        pEm->Pos_z -= pEm->Spd_z;

        if (pEm->Pos_y > pEm->Ground)
        {
            pEm->Pos_y = pEm->Ground;
            pEm->Spd_y = 0;
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM34_R1_LAND, RNO_INIT);
        }

        Tv.vx = pEm->Atd[0].X;
        Tv.vy = pEm->Atd[0].Y;
        Tv.vz = pEm->Atd[0].Z;
        Sca_ck_hit(&Tv, 1700, 1 << pEm->nFloor, SCA_SPL | SCA_NO_PUSH);

        if (G.pSca_hit_data[0] && !(((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_flg & EM34_EF_WALL_REDIR) && pEm->Pos_y < -3200 && Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x40))
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM34_R1_WALL_JUMP, RNO_INIT);

            ((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_flg |= EM34_EF_WALL_REDIR;

            ((EM34_FREE*)EM_FREE_AREA(pEm))->Kabe_no = Sca_get_dir(&pEm->Pos_x, G.pSca_hit_data[0]);

            ((EM34_FREE*)EM_FREE_AREA(pEm))->Kabe_dir = Em34_kabe_dir(pEm, ((EM34_FREE*)EM_FREE_AREA(pEm))->Kabe_no & 1);
        }

        if ((((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_flg & EM34_EF_FALLING) && pEm->Pos_y > -2000)
        {
            pP = &pEm->pSin_parts_ptr[10];
            Sv0.vx = 1000;
            Sv0.vy = 0;
            Sv0.vz = 0;
            if (L_pos_ckXZM(&pP->Workm, &G.Player.Pos_x, 2000, &Sv0) && !G.Player.Damage_cnt)
            {
                Dir = Direction_ck(pEm->Pos_x, pEm->Pos_z, G.Player.Pos_x, G.Player.Pos_z);

                Ck1 = ((G.Player.Cdir_y - Dir + ANGLE_90) & ANGLE_MASK) < ANGLE_180;

                if (Pl_life_down(30, 0) != 2)
                {
                    *(ULONG*)&G.Player.Routine_0 = ((Ck1 | PL_R1_DM_STAGGER_0) << 8) + PL_R0_DAMAGE;
                }
                else
                {
                    *(ULONG*)&G.Player.Routine_0 = PL_R0_DIE;
                    pEm->Damage_cnt |= DAMAGE_CNT_HOLD;
                }

                G.Player.Damage_cnt |= DAMAGE_CNT_HOLD;
                G.Player.pEnemy_ptr = (ULONG*)pEm;

                ((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_flg |= EM34_EF_ATK_HIT;

                pEm->Timer2 = 6;
                Snd_se_enem(7, pEm);
                Pad_vib_set0(8, 0);
                Pad_vib_set1(13, 250, 2);
            }
        }

        Ck = Sca_get_ground(&Tv, 1400, SCA_EM, SCA_GROUND_OM);
        if (Ground_in_flg)
        {
            Ck = Ground_in_pos;
        }

        if (!Ck)
        {
            pEm->nFloor = 0;
        }

        if (pEm->Pos_y > -3600)
        {
            pEm->nFloor = 0;
        }
    }

    if (*(SCHAR*)&pEm->Timer2)
    {
        (*(SCHAR*)&pEm->Timer2)--;

        Sv0.vx = 1900;
        Sv0.vy = 256 - Rnd() * 2;
        Sv0.vz = 256 - Rnd() * 2;
        pP_ptr = &pEm->pSin_parts_ptr[10];
        EspCall(0x00, 0, 0, (Rnd() << 2) | ONE, pEm->Cdir_y, &pP_ptr->Workm, &Sv0);

        Sv0.vx = 2000;
        EspCall(0x00, 1, 0, (Rnd() << 2) | ONE, pEm->Cdir_y, &pP_ptr->Workm, &Sv0);

        pP_ptr = G.Player.pSin_parts_ptr;
        Sv0.vx = 256 - Rnd() * 2;
        Sv0.vy = -200;
        Sv0.vz = 256 - Rnd() * 2;
        EspCall(0x00, 0, 0, (Rnd() << 2) | ONE, 0, &pP_ptr->Workm, &Sv0);
    }

    pEm->Pos_x += pEm->Spd_x;
    pEm->Pos_z += pEm->Spd_z;
}

static VOID Em34_mv06_br(ENEMY_WORK* pEm)
{
}

static VOID Em34_mv06(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
        case RNO_INIT:
        SetMove(pEm, 15, 2, 3);
        pEm->Routine_2 = EM34_LAND_PLAY;

        ((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_flg &= ~EM34_EF_JUMPING;
        ((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_flg &= ~EM34_EF_WALL_REDIR;
        ((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_flg &= ~EM34_EF_FALLING;
        ((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_flg &= ~EM34_EF_ON_LEDGE;
        ((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_flg &= ~EM34_EF_JUMP_PEND;
        if (pEm->Ground == -3600)
        {
            ((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_flg |= EM34_EF_ON_LEDGE;

            pEm->Atd[0].At_w = 500;
            pEm->Atd[0].At_d = 500;
            pEm->Atd[0].W = 500;
            pEm->Atd[0].D = 500;

            Snd_se_enem(4, pEm);
        }
        else
        {
            Snd_se_enem(3, pEm);
        }
        Pad_vib_set1(8, 100, 0);
        case EM34_LAND_PLAY:
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x400))
        {
            pEm->Routine_2 = EM34_LAND_END;
        }
        break;

        case EM34_LAND_END:
        *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM34_R1_CHASE, RNO_INIT);
        ((EM34_FREE*)EM_FREE_AREA(pEm))->J_timer0 = 90;

        if ((((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_flg & EM34_EF_ATK_HIT) && !(Rnd() & 3))
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM34_R1_MOT18, RNO_INIT);
        }
    }
}

static VOID Em34_mv07_br(ENEMY_WORK* pEm)
{
}

static VOID Em34_mv07(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register SHORT Ck;          // nonzero: still outside the 0x80 facing window
    register PARTS_W* pP_ptr;
    SVECTOR Sv0;                // hit-test offset in part 10's frame (vx 1000), later effect offsets
    register PARTS_W* pP;       // part 10 of pEm, origin of the hit test
    register SHORT Dir;         // bearing from the enemy to the player
    register SHORT Ck1;         // 1 if the player faces away from the enemy (picks the damage variant)
    switch (pEm->Routine_2)
    {
        case RNO_INIT:
        SetMove(pEm, 7, 0, 15);
        pEm->Timer3 = 0;
        pEm->Routine_2 = EM34_WALL_TURN;
        if (((EM34_FREE*)EM_FREE_AREA(pEm))->Kabe_dir == Em34_mv05_dir[((EM34_FREE*)EM_FREE_AREA(pEm))->Kabe_no])
        {
            SetMove(pEm, 16, 0, 15);
            pEm->Timer3 = 1;
        }
        pEm->Spd_x = 400;
        pEm->Spd_z = 0;
        pEm->nFloor = 0;

        pEm->Timer2 = 0;

        case EM34_WALL_TURN:
        if (pEm->Move_cnt < 15)
        {
            Goto01(pEm, ((EM34_FREE*)EM_FREE_AREA(pEm))->Kabe_dir, 0x80);
            Add_speedXZ(pEm, 0);
            pEm->Spd_x -= 40;
            if (pEm->Spd_x < 0)
            {
                pEm->Spd_x = 0;
            }
        }

        if (pEm->Move_cnt >= 14 && pEm->Move_cnt < 22)
        {
            pEm->Pos_y += 20 + (Rnd() & 0x7F);
        }

        if (pEm->Move_cnt >= 22)
        {
            Ck = Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x80);
            if (pEm->Timer3 && Ck > 0)
            {
                pEm->Cdir_y += Ck;
            }

            if (!pEm->Timer3 && Ck < 0)
            {
                pEm->Cdir_y += Ck;
            }

            pEm->Spd_x += 100;
        }

        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100))
        {
            pEm->Routine_2 = EM34_WALL_FALL;
            pEm->Spd_y = 100;
            ((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_flg &= ~EM34_EF_FALLING;
            SetMove(pEm, 14, 0, 3);
        }
        break;

        case EM34_WALL_FALL:
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x20);
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x400);

        pEm->Pos_y += pEm->Spd_y;
        pEm->Spd_y += 120 - ((EM34_FREE*)EM_FREE_AREA(pEm))->Jyu;
        ((EM34_FREE*)EM_FREE_AREA(pEm))->Jyu += 2;

        pEm->Pos_x += pEm->Spd_x;    // Sca_ck_em runs with Spd_x/z added to Pos
        pEm->Pos_z += pEm->Spd_z;
        Sca_ck_em(pEm, SCA_EM);
        pEm->Pos_x -= pEm->Spd_x;
        pEm->Pos_z -= pEm->Spd_z;

        if (pEm->Pos_y > pEm->Ground)
        {
            pEm->Pos_y = pEm->Ground;
            pEm->Spd_y = 0;
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM34_R1_LAND, RNO_INIT);
        }

        if (pEm->Pos_y > -1500)
        {
            pP = &pEm->pSin_parts_ptr[10];
            Sv0.vx = 1000;
            Sv0.vy = 0;
            Sv0.vz = 0;
            if (L_pos_ckXZM(&pP->Workm, &G.Player.Pos_x, 2000, &Sv0) && !G.Player.Damage_cnt)
            {
                Dir = Direction_ck(pEm->Pos_x, pEm->Pos_z, G.Player.Pos_x, G.Player.Pos_z);

                Ck1 = ((G.Player.Cdir_y - Dir + ANGLE_90) & ANGLE_MASK) < ANGLE_180;

                if (Pl_life_down(30, 0) != 2)
                {
                    *(ULONG*)&G.Player.Routine_0 = ((Ck1 | PL_R1_DM_STAGGER_0) << 8) + PL_R0_DAMAGE;
                }
                else
                {
                    *(ULONG*)&G.Player.Routine_0 = PL_R0_DIE;
                    pEm->Damage_cnt |= DAMAGE_CNT_HOLD;
                }

                G.Player.Damage_cnt |= DAMAGE_CNT_HOLD;
                G.Player.pEnemy_ptr = (ULONG*)pEm;

                pEm->Timer2 = 6;
                Snd_se_enem(6, pEm);

                ((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_flg |= EM34_EF_ATK_HIT;
                Pad_vib_set0(8, 0);
                Pad_vib_set1(13, 250, 2);
            }
        }
    }

    if (*(SCHAR*)&pEm->Timer2)
    {
        (*(SCHAR*)&pEm->Timer2)--;

        Sv0.vx = 1900;
        Sv0.vy = 256 - Rnd() * 2;
        Sv0.vz = 256 - Rnd() * 2;
        pP_ptr = &pEm->pSin_parts_ptr[10];
        EspCall(0x00, 0, 0, (Rnd() << 2) | ONE, pEm->Cdir_y, &pP_ptr->Workm, &Sv0);

        Sv0.vx = 2000;
        EspCall(0x00, 1, 0, (Rnd() << 2) | ONE, pEm->Cdir_y, &pP_ptr->Workm, &Sv0);

        pP_ptr = G.Player.pSin_parts_ptr;
        Sv0.vx = 256 - Rnd() * 2;
        Sv0.vy = -200;
        Sv0.vz = 256 - Rnd() * 2;
        EspCall(0x00, 0, 0, (Rnd() << 2) | ONE, 0, &pP_ptr->Workm, &Sv0);
    }
}

static VOID Em34_mv08_br(ENEMY_WORK* pEm)
{
    register SHORT Dir1;    // nonzero: outside the 0x200 facing window
    register ULONG LL;      // distance to the player (pEm->L_pl)
    SVECTOR Sv;             // unused; reserves a stack slot
    VECTOR V;               // unused; reserves a stack slot
    MATRIX M;               // unused; reserves a stack slot

    LL = pEm->L_pl;

    Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, (ANGLE_90 + 500));
    Dir1 = Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, ANGLE_45);
    Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, ANGLE_90);

    if (!Dir1 && LL > 2500 && LL < 4000 && !((EM34_FREE*)EM_FREE_AREA(pEm))->At_timer)
    {
        *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM34_R1_SWIPE, RNO_INIT);
    }

    if (pEm->Life < 700)
    {
        *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM34_R1_CHANGE, RNO_INIT);
        pEm->Damage_cnt |= DAMAGE_CNT_HOLD;
    }
}

static VOID Em34_mv08(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
        case RNO_INIT:
        SetMove(pEm, 2, 0, 31);
        pEm->Routine_2 = EM34_BACK_LOOP;
        pEm->Timer0 = 40;
        case EM34_BACK_LOOP:
        Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x20);
        if (Goto00_ck(pEm, pEm->Dest_x, pEm->Dest_z, (ANGLE_90 - 200)))
        {
            Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x20);
        }

        Spd_get(pEm, Kan, Seq, JOINT_REV);
        if (pEm->Hokan_flg > 20)
        {
            pEm->Spd_x >>= 1;
        }

        JointMove(pEm, Kan, Seq, JOINT_REV, 0x80);
        Add_speedXZ(pEm, 0);

        if ((USHORT)pEm->Timer0-- == 0)    // cast keeps the old-value test
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM34_R1_WALK, RNO_INIT);
        }
    }
}

static VOID Em34_mv09_br(ENEMY_WORK* pEm)
{
}

static VOID Em34_mv09(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
        case RNO_INIT:
        SetMove(pEm, 10, 0, 15);
        pEm->Routine_2 = EM34_MOT10_PLAY;
        case EM34_MOT10_PLAY:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100))
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM34_R1_CHASE, RNO_INIT);
        }

        Add_speedXZ(pEm, 0);
    }
}

static VOID Em34_mv0a_br(ENEMY_WORK* pEm)
{
}

static VOID Em34_mv0a(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
        case RNO_INIT:
        SetMove(pEm, 18, 0, 15);
        pEm->Routine_2 = EM34_MOT18_PLAY;
        case EM34_MOT18_PLAY:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100))
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM34_R1_CHASE, RNO_INIT);
            if (G.Player.Life < 0)
            {
                *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM34_R1_MOT18, RNO_INIT);
            }
        }
        Add_speedXZ(pEm, 0);
    }
}

static VOID Em34_mv0b_br(ENEMY_WORK* pEm)
{
}

static VOID Em34_mv0b(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register SHORT Dir;         // jump bearing: toward the player, or toward the chosen landing spot
    register SHORT Ck;          // Sca_get_ground result at box 0 (Ground_in_pos when Ground_in_flg is set)
    SVECTOR Sv;                 // jump velocity (forward distance in vx, rise in vy) passed to Em34_dir_spd
    register ULONG X;           // X distance to the landing spot, then the horizontal distance
    register ULONG Z;           // Z distance to the landing spot
    VECTOR Tv;                  // box 0 position for Sca_get_ground
    switch (pEm->Routine_2)
    {
        case RNO_INIT:
        SetMove(pEm, 19, 0, 15);
        pEm->Routine_2 = EM34_JUMP_LAUNCH;
        ((EM34_FREE*)EM_FREE_AREA(pEm))->Jyu = 0;

        ((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_flg |= EM34_EF_JUMPING;

        pEm->Timer3 = 0;
        Pad_vib_set1(8, 80, 15);
        case EM34_JUMP_LAUNCH:
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);

        if (pEm->Move_cnt == 18)
        {
            Snd_se_enem(2, pEm);

            pEm->Routine_2 = EM34_JUMP_RISE;

            Sv.vx = 550;
            Sv.vy = -400;
            Sv.vz = 0;

            Dir = Direction_ck(pEm->Pos_x, pEm->Pos_z, G.Player.Pos_x, G.Player.Pos_z);

            switch (((EM34_FREE*)EM_FREE_AREA(pEm))->Tj_r)
            {    // the (SHORT) casts keep the (Dir + K) - n association
                case 0:
                break;

                case 1:
                Dir = (SHORT)(Dir + ANGLE_45) - (((Rnd() >> (Rnd() & 3)) & 1) << 10);
                break;

                case 2:
                Dir = (SHORT)(Dir + ANGLE_90) - (((Rnd() >> (Rnd() & 3)) & 1) << 11);
                break;

                case 3:
                Dir = (SHORT)(Dir + (ANGLE_180 + ANGLE_45)) - (((Rnd() >> (Rnd() & 3)) & 1) << 10);
                break;

                case 4:
                Dir += ANGLE_180;
                break;

                case 5:
                pEm->Timer3 = (Em34_pl_downpos_no + (Rnd() % 3 + 3)) & 7;

                if (Em34_pl_downpos_no >= 8)
                {
                    pEm->Timer3 += 8;
                }

                X = pEm->Pos_x - Em34_mv10_downpos[pEm->Timer3][0];
                Z = pEm->Pos_z - Em34_mv10_downpos[pEm->Timer3][1];
                X = SquareRoot0(X * X + Z * Z);
                Sv.vx = X / 5;
                Sv.vy = -600;
                Dir = Direction_ck(pEm->Pos_x, pEm->Pos_z, Em34_mv10_downpos[pEm->Timer3][0], Em34_mv10_downpos[pEm->Timer3][1]);
                break;
            }

            Em34_dir_spd(pEm, Dir, &Sv);

            pEm->Timer0 = (SHORT)(pEm->Spd_x / 5) * -1;    // "* -1" on the SHORT quotient: it is sign-extended before negating
            pEm->Timer1 = (SHORT)(pEm->Spd_z / 5) * -1;

            Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x80);

            ((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_flg |= EM34_EF_JUMP_PEND;
        }

        break;

        case EM34_JUMP_RISE:
        pEm->Routine_2 += JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);

        case EM34_JUMP_AIR:
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x100);

        pEm->Pos_y += pEm->Spd_y;
        pEm->Spd_y += 140 - ((EM34_FREE*)EM_FREE_AREA(pEm))->Jyu;
        ((EM34_FREE*)EM_FREE_AREA(pEm))->Jyu += 2;

        pEm->Pos_x += pEm->Spd_x;    // Sca_ck_em runs with Spd_x/z added to Pos
        pEm->Pos_z += pEm->Spd_z;
        Sca_ck_em(pEm, SCA_EM);
        pEm->Pos_x -= pEm->Spd_x;
        pEm->Pos_z -= pEm->Spd_z;

        if (pEm->Pos_y > pEm->Ground)
        {
            pEm->Pos_y = pEm->Ground;
            pEm->Spd_y = 0;
            pEm->Routine_2 = EM34_JUMP_BRAKE;

            SetMove(pEm, 20, 6, 8);

            ((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_flg &= ~EM34_EF_JUMP_PEND;

            ((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_flg &= ~EM34_EF_JUMPING;

            if (!pEm->Pos_y)
            {
                Snd_se_enem(3, pEm);
            }
            else
            {
                Snd_se_enem(4, pEm);
            }
            Pad_vib_set1(8, 100, 0);
        }

        Tv.vx = pEm->Atd[0].X;
        Tv.vy = pEm->Atd[0].Y;
        Tv.vz = pEm->Atd[0].Z;
        Ck = Sca_get_ground(&Tv, 1400, SCA_EM, SCA_GROUND_OM);
        if (Ground_in_flg)
        {
            Ck = Ground_in_pos;
        }

        if (!Ck)
        {
            pEm->nFloor = 0;
            ((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_flg &= ~EM34_EF_ON_LEDGE;
        }

        if (pEm->Pos_y > -3600)
        {
            pEm->nFloor = 0;
            ((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_flg &= ~EM34_EF_ON_LEDGE;
        }

        pEm->Pos_x += pEm->Spd_x;
        pEm->Pos_z += pEm->Spd_z;
        break;

        case EM34_JUMP_BRAKE:
        pEm->Spd_x += pEm->Timer0;
        if ((pEm->Spd_x & 0x8000) == (pEm->Timer0 & 0x8000))
        {
            pEm->Spd_x = 0;
        }

        pEm->Spd_z += pEm->Timer1;
        if ((pEm->Spd_z & 0x8000) == (pEm->Timer1 & 0x8000))
        {
            pEm->Spd_z = 0;
        }

        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200))
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM34_R1_CHASE, RNO_INIT);

            ((EM34_FREE*)EM_FREE_AREA(pEm))->J_timer1 = 60;
            ((EM34_FREE*)EM_FREE_AREA(pEm))->At_timer = 0;
            if (((EM34_FREE*)EM_FREE_AREA(pEm))->Tj_r == 5)
            {
                *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM34_R1_CHARGE, RNO_INIT);
            }
        }

        pEm->Pos_x += pEm->Spd_x;
        pEm->Pos_z += pEm->Spd_z;
    }
}

static VOID Em34_mv0c_br(ENEMY_WORK* pEm)
{
}

static VOID Em34_mv0c(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
        case RNO_INIT:
        SetMove(pEm, 21, 0, 15);
        pEm->Routine_2 = EM34_WINDUP_FIRST;

        ((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_flg &= ~EM34_EF_ATK_HIT;

        case EM34_WINDUP_FIRST:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100))
        {
            pEm->Routine_2 = EM34_WINDUP_SECOND;
            SetMove(pEm, 22, 0, 15);
            pEm->Timer0 = 30;
        }
        Add_speedXZ(pEm, 0);
        break;

        case EM34_WINDUP_SECOND:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
        Add_speedXZ(pEm, 0);

        if ((USHORT)pEm->Timer0-- == 0)
        {    // cast keeps the old-value test
            pEm->Routine_2 = EM34_WINDUP_LEAP;
            if (Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, ANGLE_90))
            {
                *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM34_R1_JUMP, RNO_INIT);
                ((EM34_FREE*)EM_FREE_AREA(pEm))->Tj_r = 4;
            }
        }
        break;

        case EM34_WINDUP_LEAP:
        SetMove(pEm, 6, 8, 7);
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        ((EM34_FREE*)EM_FREE_AREA(pEm))->Jyu = 0;
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x10);
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
        *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM34_R1_LEAP, EM34_LEAP_LAUNCH);
        pEm->Timer2 = 0;

        ((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_flg |= EM34_EF_JUMP_PEND;

        Snd_se_enem(2, pEm);
        Pad_vib_set1(8, 80, 0);
    }
}

static VOID Em34_mv0d_br(ENEMY_WORK* pEm)
{
}

static VOID Em34_mv0d(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
        case RNO_INIT:
        SetMove(pEm, 23, 0, 0);
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);

        if (pEm->Sce_free0 & EM34_SCE_APPEAR)
        {
            pEm->Routine_2 = EM34_APPEAR_SHOW;
            ((KAGE_WORK9*)pEm->pKage_work)->Be_flg = 7;
            pEm->Type &= ~EM_TYPE_SCE_FLG;
        }

        pEm->Spd_x = 0;
        pEm->Spd_y = 0;
        pEm->Spd_z = 0;
        pEm->Timer0 = 0;
        pEm->nFloor = 0;
        break;

        case EM34_APPEAR_SHOW:
        pEm->Routine_2 += JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);

        case EM34_APPEAR_DROP:
        pEm->Spd_y += 30 - pEm->Timer0;
        pEm->Pos_y += pEm->Spd_y;
        pEm->Timer0--;
        if (pEm->Pos_y > pEm->Ground)
        {
            pEm->Pos_y = pEm->Ground;
            pEm->Routine_2 = EM34_APPEAR_LAND;
            SetMove(pEm, 25, 5, 3);
            Spd_get(pEm, Kan, Seq, JOINT_FWD);
        }
        break;

        case EM34_APPEAR_LAND:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        pEm->Routine_2 += JointMove(pEm, Kan, Seq, JOINT_FWD, 0x400);
        Add_speedXZ(pEm, 0);

        break;

        case EM34_APPEAR_STAND_SETUP:
        SetMove(pEm, 9, 0, 7);
        pEm->Routine_2 = EM34_APPEAR_STAND;

        case EM34_APPEAR_STAND:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        pEm->Routine_2 += JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);

        Add_speedXZ(pEm, 0);
        break;

        case EM34_APPEAR_END:
        *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM34_R1_WALK, RNO_INIT);
        ((EM34_FREE*)EM_FREE_AREA(pEm))->At_timer = 30;
    }
}

static VOID Em34_mv0e_br(ENEMY_WORK* pEm)
{
}

static VOID Em34_mv0e(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;
    SVECTOR Sv0;                // hit-test offset in part 10's frame (vx 1400), later effect offsets
    register SHORT Ck;          // 1 if the player's Cdir_y is within a quarter turn of Dir
    register PARTS_W* pP;       // part 10 of pEm, origin of the hit test
    register SHORT Dir;         // bearing from the enemy to the player, offset by -0x400
    switch (pEm->Routine_2)
    {
        case RNO_INIT:
        SetMove(pEm, 26, 0, 15);
        pEm->Routine_2 = EM34_ATCK_PLAY;

        pEm->Timer3 = 0;
        pEm->Timer2 = 0;
        pEm->Timer0 = 0;    // EM34_EF_ATK_HIT is not cleared here, so an earlier attack's hit can count below

        case EM34_ATCK_PLAY:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100))
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM34_R1_CHASE, RNO_INIT);

            ((EM34_FREE*)EM_FREE_AREA(pEm))->At_timer = 15;
            if (((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_flg & EM34_EF_ATK_HIT)
            {
                ((EM34_FREE*)EM_FREE_AREA(pEm))->At_timer = (Rnd() & 0xF) + 15;
                ((EM34_FREE*)EM_FREE_AREA(pEm))->J_timer0 = 90;

                if ((Rnd() & 1) && pEm->L_pl < 3600 && ((EM34_FREE*)EM_FREE_AREA(pEm))->Cu_cnt >= 2)
                {
                    *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM34_R1_JUMP, RNO_INIT);
                    ((EM34_FREE*)EM_FREE_AREA(pEm))->Tj_r = (Rnd() & 1) + 3;
                }
            }
        }

        if (MoveFlag(pEm, EM34_SEQ_EVENT))
        {
            Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x10);

            pP = &pEm->pSin_parts_ptr[10];
            Sv0.vx = 1400;
            Sv0.vy = 0;
            Sv0.vz = 0;
            if (L_pos_ckXZM(&pP->Workm, &G.Player.Pos_x, 1500, &Sv0) && !G.Player.Damage_cnt)
            {
                Dir = Direction_ck(pEm->Pos_x, pEm->Pos_z, G.Player.Pos_x, G.Player.Pos_z) - ANGLE_90;

                Ck = ((G.Player.Cdir_y - Dir + ANGLE_90) & ANGLE_MASK) < ANGLE_180;

                if (*(SCHAR*)&pEm->Timer2)
                {
                    Ck ^= 1;
                }

                if (Pl_life_down(20, 0) != 2)
                {
                    *(ULONG*)&G.Player.Routine_0 = ((Ck | PL_R1_DM_STAGGER_0) << 8) + PL_R0_DAMAGE;
                }
                else
                {
                    *(ULONG*)&G.Player.Routine_0 = PL_R0_DIE;
                    pEm->Damage_cnt |= DAMAGE_CNT_HOLD;
                }

                G.Player.Damage_cnt |= DAMAGE_CNT_HOLD;
                G.Player.pEnemy_ptr = (ULONG*)pEm;

                pEm->Timer3 = 6;
                pEm->Timer0 = (SCHAR)pEm->Timer2;

                Snd_se_enem(6, pEm);
                Pad_vib_set0(8, 0);
                Pad_vib_set1(5, 150, 4);
            }
        }

        if (pEm->Timer3)
        {
            (pEm->Timer3)--;

            Sv0.vx = 1900;
            Sv0.vy = 256 - Rnd() * 2;
            Sv0.vz = 256 - Rnd() * 2;
            pP_ptr = &pEm->pSin_parts_ptr[10];
            EspCall(0x00, 0, 0, (Rnd() << 2) | ONE, pEm->Cdir_y, &pP_ptr->Workm, &Sv0);

            Sv0.vx = 2000;
            EspCall(0x00, 1, 0, (Rnd() << 2) | ONE, pEm->Cdir_y, &pP_ptr->Workm, &Sv0);

            pP_ptr = G.Player.pSin_parts_ptr;
            Sv0.vx = 256 - Rnd() * 2;
            Sv0.vy = -200;
            Sv0.vz = 256 - Rnd() * 2;
            EspCall(0x00, 0, 0, (Rnd() << 2) | ONE, 0, &pP_ptr->Workm, &Sv0);
        }

        Add_speedXZ(pEm, 0);
    }
}

static VOID Em34_mv0f_br(ENEMY_WORK* pEm)
{
}

static VOID Em34_mv0f(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    SVECTOR Sv0;                // Esp_call offset in part 10's frame
    register PARTS_W* pP;       // part 10 of pEm, the effect origin
    register LONG Dm;           // grab damage; a local, since a conditional argument changes the code

    switch (pEm->Routine_2)
    {
        case RNO_INIT:
        SetMove(pEm, 27, 0, 7);
        pEm->Routine_2 = EM34_GRAB_HOLD;

        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, ANGLE_180);

        G.Player.pEnemy_ptr = (ULONG*)pEm;
        Set_base_pos(&G.Player, Kan, Seq, JOINT_FWD);

        *(ULONG*)&G.Player.Routine_0 = PL_R0_EM_DAMAGE;
        pEm->Timer3 = 0;    // set to 1 when this grab kills
        Dm = 70;
        if (G.Player.Life > 170)
        {
            Dm = G.Player.Life - 100;
        }
        if (Pl_life_down(Dm, 0) == 2)
        {
            *(ULONG*)&G.Player.Routine_0 = SetActorState(PL_R0_EM_DIE, EM34_PLDIE_GRAB, RNO_INIT);
            pEm->Damage_cnt |= DAMAGE_CNT_HOLD;
            G.System_flg |= SYS_DIE_BLOOD;
            pEm->Timer3 = 1;
        }

        G.Player.pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
        G.Player.pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;

        G.Player.Damage_cnt |= DAMAGE_CNT_HOLD;
        pEm->Damage_cnt |= DAMAGE_CNT_HOLD;

        pEm->Be_flg |= EM_BE_GRAPPLE_OK;
        G.Player.Be_flg |= EM_BE_GRAPPLE_OK;

        G.Player.Timer1 = pEm->Cdir_y + ANGLE_180;
        Pad_vib_set1(20, 120, 0);
        case EM34_GRAB_HOLD:
        G.Player.Base_pos_x = pEm->Base_pos_x;
        G.Player.Base_pos_z = pEm->Base_pos_z;

        Null_pos_set(pEm, Kan, Seq, JOINT_FWD);
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200))
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM34_R1_CHASE, RNO_INIT);
            ((EM34_FREE*)EM_FREE_AREA(pEm))->At_timer = 150;
            ((EM34_FREE*)EM_FREE_AREA(pEm))->J_timer0 = 150;
            EM34_GRAB_TIMER(pEm) = 150;
            if (pEm->Timer3 & 1)
            {
                ((EM34_FREE*)EM_FREE_AREA(pEm))->At_timer = 250;
                ((EM34_FREE*)EM_FREE_AREA(pEm))->J_timer0 = 250;
            }
            pEm->Damage_cnt &= ~DAMAGE_CNT_HOLD;
            pEm->Be_flg &= ~EM_BE_GRAPPLE_OK;
        }

        if (pEm->Move_cnt == 8)
        {
            Sv0.vx = 1900;
            Sv0.vy = 256;
            Sv0.vz = 0;
            pP = &pEm->pSin_parts_ptr[10];
            EspCall(0x00, 0, 0, 0x1BB8, pEm->Cdir_y, &pP->Workm, &Sv0);
            Sv0.vx = 2000;
            Sv0.vy = 0;
            EspCall(0x00, 1, 0, 0x1FA0, pEm->Cdir_y, &pP->Workm, &Sv0);
            Pad_vib_set0(6, 0);
            Pad_vib_set1(8, 250, 3);
            Pad_vib_set0(3, 15);
            Pad_vib_set0(2, 20);
            Pad_vib_set1(70, 100, 11);
            Pad_vib_set0(3, 25);
            Pad_vib_set1(13, 250, 25);
            Pad_vib_set0(3, 40);
            Pad_vib_set0(3, 45);
            Pad_vib_set0(3, 50);
            Pad_vib_set1(13, 250, 50);
            Pad_vib_set0(3, 65);
            Pad_vib_set0(10, 70);
            Pad_vib_set1(8, 250, 70);
        }

        if ((pEm->Timer3 & 1) && pEm->Move_cnt == 30)
        {
            pP = &pEm->pSin_parts_ptr[10];
            pP->Be_flg |= PARTS_BE_COLOR_PLUS;
            PartsColor(pP)->Color1 = RGB(48, 0, 0);
            PartsColor(pP)->Color2 = RGB(32, 32, 32);
            Sv0.vx = 2156 - Rnd() * 2;
            Sv0.vy = 256 - Rnd() * 2;
            Sv0.vz = 256 - Rnd() * 2;
            pP = &pEm->pSin_parts_ptr[10];
            EspCall(0x00, 0, 0, Rnd() * 2 + 0x1FA0, pEm->Cdir_y, &pP->Workm, &Sv0);
        }

        if (pEm->Move_cnt >= 9)
        {
            Sv0.vx = 2156 - Rnd() * 2;
            Sv0.vy = 256 - Rnd() * 2;
            Sv0.vz = 256 - Rnd() * 2;
            pP = &pEm->pSin_parts_ptr[10];
            EspCall(0x00, 0, 0, Rnd() * 2 + 0x830, pEm->Cdir_y, &pP->Workm, &Sv0);

            Sv0.vx = 2256 - Rnd() * 2;
            EspCall(0x00, 1, 0, Rnd() * 2 + 0x830, pEm->Cdir_y, &pP->Workm, &Sv0);
        }
    }
}

static VOID Em34_mv10_br(ENEMY_WORK* pEm)
{
}

static VOID Em34_mv10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    VECTOR Tv;              // unused; reserves a stack slot
    SVECTOR Sv;             // jump velocity (horizontal speed in vx) passed to Em34_dir_spd
    SVECTOR Sv0;            // unused; reserves a stack slot
    register ULONG X;       // X distance to the jump target, then the horizontal distance
    register ULONG Z;       // Z distance to the jump target
    register SHORT D_x;     // jump target X (Em34_mv10_pos row selected by Timer2)
    register SHORT D_z;     // jump target Z (Em34_mv10_pos row selected by Timer2)
    register SHORT Dir;     // bearing from the enemy to the jump target
    if (!pEm->Routine_2)
    { // Em34_uppos is not tested for 0 before the modulo
        pEm->Timer2 = Em34_uppos_no[Rnd() % Em34_uppos];
    }

    D_x = Em34_mv10_pos[*(SCHAR*)&pEm->Timer2][0];
    D_z = Em34_mv10_pos[*(SCHAR*)&pEm->Timer2][1];

    pEm->Timer0++;

    switch (pEm->Routine_2)
    {
        case RNO_INIT:
        SetMove(pEm, 6, 0, 7);
        pEm->Routine_2 = EM34_LEAP_LAUNCH;
        ((EM34_FREE*)EM_FREE_AREA(pEm))->Jyu = 0;

        pEm->Timer3 = 0;
        ((EM34_FREE*)EM_FREE_AREA(pEm))->Up_cnt = 0;

        ((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_flg &= ~EM34_EF_ATK_HIT;

        ((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_timer = 0;
        Pad_vib_set1(8, 80, 15);
        case EM34_LEAP_LAUNCH:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        Goto00(pEm, D_x, D_z, 0x10);
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);

        if (pEm->Move_cnt == 19)
        {
            pEm->Routine_2 = EM34_LEAP_RISE;

            pEm->Spd_y = -1100;
            pEm->Timer3 = 18;

            if (pEm->Routine_1 == EM34_R1_LEDGE_JUMP)
            {
                pEm->Spd_y = -800;
                pEm->Timer3 = 16;
            }
            pEm->Spd_z = 0;

            ((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_flg |= EM34_EF_JUMPING;
            pEm->Timer0 = 0;
            Goto00(pEm, D_x, D_z, 0x20);

            ((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_flg |= EM34_EF_JUMP_PEND;

            Snd_se_enem(2, pEm);
        }
        break;

        case EM34_LEAP_RISE:
        Goto00(pEm, D_x, D_z, 0x40);
        pEm->Routine_2 += JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);

        pEm->Pos_y += pEm->Spd_y;
        pEm->Spd_y += 120 - ((EM34_FREE*)EM_FREE_AREA(pEm))->Jyu;
        ((EM34_FREE*)EM_FREE_AREA(pEm))->Jyu += 2;

        break;

        case EM34_LEAP_FALL_SETUP:
        SetMove(pEm, 13, 0, 15);
        pEm->Routine_2 = EM34_LEAP_FALL;

        case EM34_LEAP_FALL:
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x20);
        if (((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_flg & EM34_EF_FALLING)
        {
            Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x20);
        }

        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);

        pEm->Pos_y += pEm->Spd_y;
        pEm->Spd_y += 120 - ((EM34_FREE*)EM_FREE_AREA(pEm))->Jyu;
        ((EM34_FREE*)EM_FREE_AREA(pEm))->Jyu += 2;

        if (pEm->Spd_y > 0 && !(((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_flg & EM34_EF_FALLING))
        {
            ((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_flg |= EM34_EF_FALLING;
            SetMove(pEm, 14, 0, 15);
        }

        pEm->Pos_x += pEm->Spd_x;    // Sca_ck_em runs with Spd_x/z added to Pos
        pEm->Pos_z += pEm->Spd_z;
        Sca_ck_em(pEm, SCA_EM);
        pEm->Pos_x -= pEm->Spd_x;
        pEm->Pos_z -= pEm->Spd_z;

        if (pEm->Pos_y > pEm->Ground)
        {
            pEm->Pos_y = pEm->Ground;
            pEm->Spd_y = 0;
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM34_R1_LAND, RNO_INIT);

            if (pEm->Ground == -3600)
            {
                ((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_flg |= EM34_EF_ON_LEDGE;
            }
            Pad_vib_set1(8, 100, 0);
        }

        if (pEm->Pos_y < -3800)
        {
            pEm->nFloor = 2;
        }

        if (pEm->Pos_y > -3600)
        {
            pEm->nFloor = 0;
        }
    }

    if (pEm->Timer3)
    {
        X = D_x - pEm->Pos_x;
        Z = D_z - pEm->Pos_z;
        X = SquareRoot0(X * X + Z * Z);

        Sv.vx = X / pEm->Timer3;
        Sv.vy = pEm->Spd_y;
        Sv.vz = 0;

        Dir = Direction_ck(pEm->Pos_x, pEm->Pos_z, D_x, D_z);

        Em34_dir_spd(pEm, Dir, &Sv);
        pEm->Pos_x += pEm->Spd_x;
        pEm->Pos_z += pEm->Spd_z;
        (pEm->Timer3)--;
    }
}

static INT Em34_Tume_color(ENEMY_WORK* pEm, ULONG Flg)
{
    register PARTS_W* pP_ptr;   // end part of the arm chain selected by Flg (19 - Flg * 5)

    pP_ptr = &pEm->pSin_parts_ptr[19 - Flg * 5];
    pP_ptr->Be_flg |= PARTS_BE_COLOR_PLUS;
    PartsColor(pP_ptr)->Color1 = RGB(64, 0, 0);
    PartsColor(pP_ptr)->Color2 = RGB(48, 0, 0);
}

static VOID Em34_firedm(ENEMY_WORK* pEm)
{
    register PARTS_W* pP_ptr;   // parts base, re-read before each effect

    pP_ptr = pEm->pSin_parts_ptr;
    EspCall(0x05, 4, 0, (Rnd() << 2) + 0x17D0, pEm->Cdir_y, &pP_ptr[10].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    EspCall(0x05, 4, 0, (Rnd() << 2) + 0x1FA0, pEm->Cdir_y, &pP_ptr[0].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    EspCall(0x05, 4, 0, (Rnd() << 2) + ONE, pEm->Cdir_y, &pP_ptr[5].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    EspCall(0x05, 4, 0, (Rnd() << 2) + ONE, pEm->Cdir_y, &pP_ptr[1].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    EspCall(0x05, 4, 0, (Rnd() << 2) + ONE, pEm->Cdir_y, &pP_ptr[15].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    EspCall(0x05, 4, 0, (Rnd() << 2) + ONE, pEm->Cdir_y, &pP_ptr[12].Workm, 0);
}

static VOID Em34_ryudm(ENEMY_WORK* pEm)
{
    register PARTS_W* pP_ptr;   // parts base, re-read before each effect

    pP_ptr = pEm->pSin_parts_ptr;
    EspCall(0x04, 7, 1, (Rnd() << 2) + 0x17D0, pEm->Cdir_y, &pP_ptr[10].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    EspCall(0x04, 7, 1, (Rnd() << 2) + 0x1FA0, pEm->Cdir_y, &pP_ptr[0].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    EspCall(0x04, 7, 1, (Rnd() << 2) + ONE, pEm->Cdir_y, &pP_ptr[5].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    EspCall(0x04, 7, 1, (Rnd() << 2) + ONE, pEm->Cdir_y, &pP_ptr[26].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    EspCall(0x04, 7, 1, (Rnd() << 2) + ONE, pEm->Cdir_y, &pP_ptr[16].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    EspCall(0x04, 7, 1, (Rnd() << 2) + ONE, pEm->Cdir_y, &pP_ptr[1].Workm, 0);
}

static VOID Em34_bomdm(ENEMY_WORK* pEm)
{
    register PARTS_W* pP_ptr;   // parts base, re-read before each effect

    pP_ptr = pEm->pSin_parts_ptr;
    EspCall(0x05, 4, 0, (Rnd() << 2) + 0x17D0, pEm->Cdir_y, &pP_ptr[10].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    EspCall(0x05, 4, 0, (Rnd() << 2) + 0x1BB8, pEm->Cdir_y, &pP_ptr[0].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    EspCall(0x05, 4, 0, (Rnd() << 2) + ONE, pEm->Cdir_y, &pP_ptr[15].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    EspCall(0x05, 4, 0, (Rnd() << 2) + ONE, pEm->Cdir_y, &pP_ptr[5].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    EspCall(0x04, 7, 1, (Rnd() << 2) + ONE, pEm->Cdir_y, &pP_ptr[2].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    EspCall(0x04, 7, 1, (Rnd() << 2) + 0x830, pEm->Cdir_y, &pP_ptr[0].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    EspCall(0x04, 7, 1, (Rnd() << 2) + 0x448, pEm->Cdir_y, &pP_ptr[15].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    EspCall(0x04, 7, 1, (Rnd() << 2) + 0x448, pEm->Cdir_y, &pP_ptr[4].Workm, 0);
}

static VOID Em34_dm_type17(ENEMY_WORK* pEm)
{
    register PARTS_W* pP_ptr;   // parts base, re-read before each effect

    pP_ptr = pEm->pSin_parts_ptr;
    EspCall(0x05, 4, 0, (Rnd() << 2) + 0x46B0, pEm->Cdir_y, &pP_ptr[10].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    EspCall(0x05, 4, 0, (Rnd() << 2) + 0x3AF8, pEm->Cdir_y, &pP_ptr[0].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    EspCall(0x05, 4, 0, (Rnd() << 2) + 0x2388, pEm->Cdir_y, &pP_ptr[15].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    EspCall(0x05, 4, 0, (Rnd() << 2) + 0x2770, pEm->Cdir_y, &pP_ptr[5].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    EspCall(0x05, 4, 0, (Rnd() << 2) + 0x2770, pEm->Cdir_y, &pP_ptr[1].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    EspCall(0x05, 4, 0, (Rnd() << 2) + 0x2770, pEm->Cdir_y, &pP_ptr[11].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    EspCall(0x05, 4, 0, (Rnd() << 2) + 0x3AF8, pEm->Cdir_y, &pP_ptr[26].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    EspCall(0x05, 4, 0, (Rnd() << 2) + 0x2770, pEm->Cdir_y, &pP_ptr[23].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    EspCall(0x05, 4, 0, (Rnd() << 2) + 0x2770, pEm->Cdir_y, &pP_ptr[20].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    EspCall(0x04, 7, 1, (Rnd() << 2) + 0x1FA0, pEm->Cdir_y, &pP_ptr[2].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    EspCall(0x04, 7, 1, (Rnd() << 2) + 0x1FA0, pEm->Cdir_y, &pP_ptr[0].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    EspCall(0x04, 7, 1, (Rnd() << 2) + 0x1FA0, pEm->Cdir_y, &pP_ptr[15].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    EspCall(0x04, 7, 1, (Rnd() << 2) + 0x1FA0, pEm->Cdir_y, &pP_ptr[4].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    EspCall(0x04, 7, 1, (Rnd() << 2) + 0x1FA0, pEm->Cdir_y, &pP_ptr[26].Workm, 0);
}

static VOID Em34_spdm(ENEMY_WORK* pEm)
{
    SVECTOR Sv;                 // randomized Esp_call offset for the first nine effects
    register PARTS_W* pP_ptr;   // parts base, re-read before each effect
    register PARTS_W* pP;       // part 1, 12 or 4, the effect origin

    pP_ptr = pEm->pSin_parts_ptr;
    Sv.vx = 128 - Rnd();
    Sv.vy = -472 - Rnd();
    Sv.vz = 128 - Rnd();
    EspCall(0x06, 0, 0, (Rnd() << 3) + 0x17D0, pEm->Cdir_y, &pP_ptr[26].Workm, &Sv);
    pP_ptr = pEm->pSin_parts_ptr;
    Sv.vx = 128 - Rnd();
    Sv.vy = 128 - Rnd();
    Sv.vz = 128 - Rnd();
    EspCall(0x06, 0, 0, (Rnd() << 3) + 0x17D0, pEm->Cdir_y, &pP_ptr[26].Workm, &Sv);

    pP_ptr = pEm->pSin_parts_ptr;
    Sv.vx = 128 - Rnd();
    Sv.vy = 128 - Rnd();
    Sv.vz = 128 - Rnd();
    EspCall(0x06, 0, 0, (Rnd() << 3) + 0x1BB8, pEm->Cdir_y, &pP_ptr[0].Workm, &Sv);
    pP_ptr = pEm->pSin_parts_ptr;
    Sv.vx = 128 - Rnd();
    Sv.vy = 128 - Rnd();
    Sv.vz = 128 - Rnd();
    EspCall(0x06, 0, 0, (Rnd() << 3) + 0x1BB8, pEm->Cdir_y, &pP_ptr[1].Workm, &Sv);

    pP_ptr = pEm->pSin_parts_ptr;
    Sv.vx = 128 - Rnd();
    Sv.vy = 128 - Rnd();
    Sv.vz = 128 - Rnd();
    EspCall(0x06, 0, 0, (Rnd() << 3) + 0x13E8, pEm->Cdir_y, &pP_ptr[12].Workm, &Sv);
    pP_ptr = pEm->pSin_parts_ptr;
    Sv.vx = 128 - Rnd();
    Sv.vy = 128 - Rnd();
    Sv.vz = 128 - Rnd();
    EspCall(0x06, 0, 0, (Rnd() << 3) + 0x13E8, pEm->Cdir_y, &pP_ptr[13].Workm, &Sv);

    pP_ptr = pEm->pSin_parts_ptr;
    Sv.vx = 128 - Rnd();
    Sv.vy = 128 - Rnd();
    Sv.vz = 128 - Rnd();
    EspCall(0x06, 0, 0, (Rnd() << 3) + 0x13E8, pEm->Cdir_y, &pP_ptr[10].Workm, &Sv);

    pP_ptr = pEm->pSin_parts_ptr;
    Sv.vx = 128 - Rnd();
    Sv.vy = 128 - Rnd();
    Sv.vz = 128 - Rnd();
    EspCall(0x06, 0, 0, (Rnd() << 3) + 0x13E8, pEm->Cdir_y, &pP_ptr[4].Workm, &Sv);

    pP_ptr = pEm->pSin_parts_ptr;
    Sv.vx = 128 - Rnd();
    Sv.vy = 128 - Rnd();
    Sv.vz = 128 - Rnd();
    EspCall(0x06, 0, 0, (Rnd() << 3) + 0x13E8, pEm->Cdir_y, &pP_ptr[16].Workm, &Sv);

    pP = &pEm->pSin_parts_ptr[1];
    EspCall(0x04, 7, 1, (Rnd() << 2) + ONE, pEm->Cdir_y, &pP->Workm, 0);
    pP = &pEm->pSin_parts_ptr[12];
    EspCall(0x04, 7, 1, (Rnd() << 2) + ONE, pEm->Cdir_y, &pP->Workm, 0);
    pP = &pEm->pSin_parts_ptr[4];
    EspCall(0x04, 7, 1, (Rnd() << 2) + ONE, pEm->Cdir_y, &pP->Workm, 0);
}

static VOID Em34_mgdm(ENEMY_WORK* pEm)
{
    SVECTOR Sv0;            // scratch vector: rotation angles, then offsets to rotate, then effect position
    SVECTOR Sv1;            // trail start offset rotated by Mg_dir
    SVECTOR Sv2;            // per-effect step rotated by Mg_dir
    MATRIX M;               // rotation about Y by Mg_dir
    register SHORT Dir;     // bearing from the enemy to the player (Mg_dir), also the Esp_call angle
    register PARTS_W* pP;   // part 9 of pEm, the effect height reference
    switch (((EM34_FREE*)EM_FREE_AREA(pEm))->Mg_rout0)
    {
        case 0:     // the empty case keeps the compare tree testing < 2
        break;
        case 1:

        ((EM34_FREE*)EM_FREE_AREA(pEm))->Mg_rout0 = 2;
        ((EM34_FREE*)EM_FREE_AREA(pEm))->Mg_timer0 = 0;
        ((EM34_FREE*)EM_FREE_AREA(pEm))->Mg_dir = Direction_ck(pEm->Pos_x, pEm->Pos_z, G.Player.Pos_x, G.Player.Pos_z);

        case 2:

        Sv0.vx = 0;
        Dir = Sv0.vy = ((EM34_FREE*)EM_FREE_AREA(pEm))->Mg_dir;
        Sv0.vz = 0;
        RotMatrix(&Sv0, &M);

        Sv0.vx = -((SCHAR)((EM34_FREE*)EM_FREE_AREA(pEm))->Mg_timer0 * 100);
        Sv0.vy = 200;
        ApplyMatrixSV(&M, &Sv0, &Sv1);

        Sv0.vx = -100;
        Sv0.vy = -500;
        Sv0.vz = 0;

        if (!(pEm->Damage_no % 3))
        {
            Sv0.vy = 500;
        }

        ApplyMatrixSV(&M, &Sv0, &Sv2);

        pP = &pEm->pSin_parts_ptr[9];
        Sv0.vx = Sv1.vx + pEm->Pos_x;
        Sv0.vy = Sv1.vy + pP->Workm.t[1];
        Sv0.vz = Sv1.vz + pEm->Pos_z;
        EspCall(0x00, 1, 0, (SHORT)(0x65C - Rnd()) - (SCHAR)((EM34_FREE*)EM_FREE_AREA(pEm))->Mg_timer0 * 36, Dir, &GsIDMATRIX, &Sv0);

        ((EM34_FREE*)EM_FREE_AREA(pEm))->Mg_timer0++;
        Sv0.vx = Sv1.vx + pEm->Pos_x + Sv2.vx - (Rnd() - 0x80);
        Sv0.vz = Sv1.vz + pEm->Pos_z + Sv2.vz - (Rnd() - 0x80);
        EspCall(0x00, 1 - (Rnd() & 1), 0, (SHORT)(0x65C - Rnd()) - (SCHAR)((EM34_FREE*)EM_FREE_AREA(pEm))->Mg_timer0 * 36, Dir, &GsIDMATRIX, &Sv0);

        if (*(SCHAR*)&((EM34_FREE*)EM_FREE_AREA(pEm))->Mg_timer0 == 1)
        {
            EspCall(0x00, 2, 0, 0x17D0, Dir + ANGLE_180, &GsIDMATRIX, &Sv0);
            EspCall(0x00, 2, 0, 0xC18, Dir + ANGLE_180, &GsIDMATRIX, &Sv0);
        }

        ((EM34_FREE*)EM_FREE_AREA(pEm))->Mg_timer0++;
        Sv0.vx = Sv1.vx + pEm->Pos_x + (Sv2.vx << 1);
        Sv0.vz = Sv1.vz + pEm->Pos_z + (Sv2.vz << 1);
        EspCall(0x00, 1, 0, (SHORT)(0x65C - Rnd()) - (SCHAR)((EM34_FREE*)EM_FREE_AREA(pEm))->Mg_timer0 * 36, Dir, &GsIDMATRIX, &Sv0);

        ((EM34_FREE*)EM_FREE_AREA(pEm))->Mg_timer0++;
        Sv0.vx = Sv1.vx + pEm->Pos_x + Sv2.vx * 3 - (Rnd() - 0x80);
        Sv0.vz = Sv1.vz + pEm->Pos_z + Sv2.vz * 3 - (Rnd() - 0x80);
        EspCall(0x00, 1 - (Rnd() & 1), 0, (SHORT)(0x65C - Rnd()) - (SCHAR)((EM34_FREE*)EM_FREE_AREA(pEm))->Mg_timer0 * 36, Dir, &GsIDMATRIX, &Sv0);

        ((EM34_FREE*)EM_FREE_AREA(pEm))->Mg_timer0++;
        Sv0.vx = Sv1.vx + pEm->Pos_x + (Sv2.vx << 2);
        Sv0.vz = Sv1.vz + pEm->Pos_z + (Sv2.vz << 2);
        EspCall(0x00, 1, 0, (SHORT)(0x65C - Rnd()) - (SCHAR)((EM34_FREE*)EM_FREE_AREA(pEm))->Mg_timer0 * 36, Dir, &GsIDMATRIX, &Sv0);

        ((EM34_FREE*)EM_FREE_AREA(pEm))->Mg_timer0++;
        Sv0.vx = Sv1.vx + pEm->Pos_x + Sv2.vx * 5 - (Rnd() - 0x80);
        Sv0.vz = Sv1.vz + pEm->Pos_z + Sv2.vz * 5 - (Rnd() - 0x80);
        EspCall(0x00, 1 - (Rnd() & 1), 0, (SHORT)(0x65C - Rnd()) - (SCHAR)((EM34_FREE*)EM_FREE_AREA(pEm))->Mg_timer0 * 36, Dir, &GsIDMATRIX, &Sv0);

        ((EM34_FREE*)EM_FREE_AREA(pEm))->Mg_timer0++;
        Sv0.vx = Sv1.vx + pEm->Pos_x + Sv2.vx * 6;
        Sv0.vz = Sv1.vz + pEm->Pos_z + Sv2.vz * 6;
        EspCall(0x00, 1, 0, (SHORT)(0x65C - Rnd()) - (SCHAR)((EM34_FREE*)EM_FREE_AREA(pEm))->Mg_timer0 * 36, Dir, &GsIDMATRIX, &Sv0);

        ((EM34_FREE*)EM_FREE_AREA(pEm))->Mg_timer0++;
        Sv0.vx = Sv1.vx + pEm->Pos_x + Sv2.vx * 7 - (Rnd() - 0x80);
        Sv0.vz = Sv1.vz + pEm->Pos_z + Sv2.vz * 7 - (Rnd() - 0x80);
        EspCall(0x00, 1 - (Rnd() & 1), 0, (SHORT)(0x65C - Rnd()) - (SCHAR)((EM34_FREE*)EM_FREE_AREA(pEm))->Mg_timer0 * 30, Dir, &GsIDMATRIX, &Sv0);

        if ((SCHAR)((EM34_FREE*)EM_FREE_AREA(pEm))->Mg_timer0++ > 16)
        {
            ((EM34_FREE*)EM_FREE_AREA(pEm))->Mg_rout0 = 0;
        }
    }
}

static VOID Em34_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Em34_Damage_type[pEm->Type & TYPE_34_CHANGED](pEm, Kan, Seq);
}

static VOID Em34_Damage_33(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    SVECTOR Sv;             // rotation angles (Y = Ck), then the first effect offset and position
    SVECTOR Sv0;            // second effect position: an offset whose x grows with Spd_x, rotated by M
    register SHORT Ck;      // bearing from the enemy to the player
    MATRIX M;               // rotation about Y by Ck
    register PARTS_W* pP;   // part 9 of pEm, the effect origin

    if (!pEm->Routine_2)
    {
        pP = &pEm->pSin_parts_ptr[9];
        Ck = Direction_ck(pEm->Pos_x, pEm->Pos_z, G.Player.Pos_x, G.Player.Pos_z);

        Sv.vx = 0;
        Sv.vy = Ck;
        Sv.vz = 0;
        RotMatrix(&Sv, &M);
        Sv.vx = 200;
        Sv.vy = -200;
        Sv0.vx = (pEm->Spd_x << 2) + 300;
        Sv0.vy = 0;
        Sv0.vz = 0;
        if (!(pEm->Damage_no % 3))
        {
            Sv.vx = 150;
            Sv.vy = 800;
            Sv0.vx = (pEm->Spd_x << 1) + 150;
            Sv0.vy = 700;
        }
        if ((pEm->Damage_no % 3) == 2)
        {
            Sv.vx = 200;
            Sv.vy = -700;
            Sv0.vx = (pEm->Spd_x << 1) + 200;
            Sv0.vy = -700;
        }
        ApplyMatrixSV(&M, &Sv, &Sv);
        Sv.vx += pP->Workm.t[0];
        Sv.vy += pP->Workm.t[1];
        Sv.vz += pP->Workm.t[2];
        ApplyMatrixSV(&M, &Sv0, &Sv0);
        Sv0.vx += pP->Workm.t[0];
        Sv0.vy += pP->Workm.t[1];
        Sv0.vz += pP->Workm.t[2];

        if (pEm->Routine_1 != ITEM_16 && pEm->Routine_1 != ITEM_12)
        {
            EspCall(0x00, 1, 0, (Rnd() << 3) + 0x17D0, Ck, &GsIDMATRIX, &Sv);
            Sv.vy -= (UCHAR)(Rnd() & 0x3F) - 0x40;
            EspCall(0x00, 0, 0, (Rnd() << 3) + 0x17D0, Ck, &GsIDMATRIX, &Sv);

            EspCall(0x00, 0, 0, (Rnd() << 3) + 0x17D0, Ck, &GsIDMATRIX, &Sv0);
            Sv.vy -= (UCHAR)(Rnd() & 0x3F) - 0x40;    // changes Sv, not Sv0: both Sv0 effects use one point
            EspCall(0x00, 0, 0, (Rnd() << 3) + 0x17D0, Ck, &GsIDMATRIX, &Sv0);

            if (pEm->Routine_1 != ITEM_01)
            {
                Snd_se_enem(2, pEm);
            }
        }

        if (pEm->Routine_1 == ITEM_05 || pEm->Routine_1 == ITEM_06)
        {
            ((EM34_FREE*)EM_FREE_AREA(pEm))->Mg_rout0 = 1;
        }

        if (pEm->Damage_no < 3)
        {
            if (pEm->Routine_1 == ITEM_09)
            {
                Em34_bomdm(pEm);
            }

            if (pEm->Routine_1 == ITEM_17)
            {
                Em34_dm_type17(pEm);
            }

            if (pEm->Routine_1 == ITEM_10)
            {
                Em34_firedm(pEm);
            }

            if (pEm->Routine_1 == ITEM_11)
            {
                Em34_ryudm(pEm);
            }
        }

        if (pEm->Routine_1 == ITEM_14)
        {
            Em34_spdm(pEm);
        }

        if (((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_flg & EM34_EF_DM_POSE)
        {
            *(ULONG*)&pEm->Routine_0 = pEm->Tmp_routine;
            Em34_dm00(pEm, Kan, Seq);
            return;
        }
        else
        {
            ((EM34_FREE*)EM_FREE_AREA(pEm))->Dm_cnt += Em34_Dm_cnt[pEm->Routine_1 - 1];

            if (!(((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_flg & EM34_EF_DM_REACT))
            {
                ((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_flg |= EM34_EF_DM_REACT;
                ((EM34_FREE*)EM_FREE_AREA(pEm))->Dm_timer0 = 15;
            }

            if (((EM34_FREE*)EM_FREE_AREA(pEm))->Dm_cnt < 12)
            {
                *(ULONG*)&pEm->Routine_0 = pEm->Tmp_routine;
                Em34_Move(pEm, Kan, Seq);
                return;
            }
            ((EM34_FREE*)EM_FREE_AREA(pEm))->Dm_cnt = 0;
            ((EM34_FREE*)EM_FREE_AREA(pEm))->Dm_timer0 = 0;
            ((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_flg &= ~EM34_EF_DM_REACT;
        }
    }

    Em34_dm00(pEm, Kan, Seq);
}

static VOID Em34_dm00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
        case RNO_INIT:
        SetMove(pEm, 8, 5, 7);
        pEm->Routine_2 = EM34_DM_STAGGER;
        ((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_flg |= EM34_EF_DM_POSE;

        case EM34_DM_STAGGER:
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200))
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM34_R1_WALK, RNO_INIT);
            pEm->Damage_cnt &= ~DAMAGE_CNT_HOLD;
            ((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_flg &= ~EM34_EF_DM_POSE;
        }
    }
}

static VOID Em34_Damage_34(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    SVECTOR Sv;             // rotation angles (Y = Ck), then the first effect offset and position
    SVECTOR Sv0;            // second effect position: an offset whose x grows with Spd_x, rotated by M
    register SHORT Ck;      // bearing from the enemy to the player
    MATRIX M;               // rotation about Y by Ck
    register PARTS_W* pP;   // part 10 of pEm, the effect origin

    if (!pEm->Routine_2)
    {
        pP = &pEm->pSin_parts_ptr[10];
        Ck = Direction_ck(pEm->Pos_x, pEm->Pos_z, G.Player.Pos_x, G.Player.Pos_z);

        Sv.vx = 0;
        Sv.vy = Ck;
        Sv.vz = 0;
        RotMatrix(&Sv, &M);
        Sv.vx = 200;
        Sv.vy = -200;
        Sv0.vx = (pEm->Spd_x << 2) + 300;
        Sv0.vy = 0;
        Sv0.vz = 0;
        if (!(pEm->Damage_no % 3))
        {
            Sv.vx = 150;
            Sv.vy = 800;
            Sv0.vx = (pEm->Spd_x << 1) + 150;
            Sv0.vy = 700;
        }
        ApplyMatrixSV(&M, &Sv, &Sv);
        Sv.vx += pP->Workm.t[0];
        Sv.vy += pP->Workm.t[1];
        Sv.vz += pP->Workm.t[2];
        ApplyMatrixSV(&M, &Sv0, &Sv0);
        Sv0.vx += pP->Workm.t[0];
        Sv0.vy += pP->Workm.t[1];
        Sv0.vz += pP->Workm.t[2];

        if (pEm->Routine_1 != ITEM_16 && pEm->Routine_1 != ITEM_12)
        {
            EspCall(0x00, 1, 0, (Rnd() << 3) + 0x17D0, Ck, &GsIDMATRIX, &Sv);
            Sv.vy -= (UCHAR)(Rnd() & 0x3F) - 0x40;
            EspCall(0x00, 0, 0, (Rnd() << 3) + 0x17D0, Ck, &GsIDMATRIX, &Sv);

            EspCall(0x00, 0, 0, (Rnd() << 3) + 0x17D0, Ck, &GsIDMATRIX, &Sv0);
            Sv.vy -= (UCHAR)(Rnd() & 0x3F) - 0x40;    // changes Sv, not Sv0: both Sv0 effects use one point
            EspCall(0x00, 0, 0, (Rnd() << 3) + 0x17D0, Ck, &GsIDMATRIX, &Sv0);

            if (pEm->Routine_1 != ITEM_01)
            {
                Snd_se_enem(13, pEm);
            }
        }

        if (pEm->Routine_1 == ITEM_05 || pEm->Routine_1 == ITEM_06)
        {
            ((EM34_FREE*)EM_FREE_AREA(pEm))->Mg_rout0 = 1;
        }

        if (pEm->Damage_no < 3)
        {
            if (pEm->Routine_1 == ITEM_09)
            {
                Em34_bomdm(pEm);
            }

            if (pEm->Routine_1 == ITEM_17)
            {
                Em34_dm_type17(pEm);
            }

            if (pEm->Routine_1 == ITEM_10)
            {
                Em34_firedm(pEm);
            }

            if (pEm->Routine_1 == ITEM_11)
            {
                Em34_ryudm(pEm);
            }
        }

        if (pEm->Routine_1 == ITEM_14)
        {
            Em34_spdm(pEm);
        }

        ((EM34_FREE*)EM_FREE_AREA(pEm))->Dm_cnt += Em34_Dm_cnt[pEm->Routine_1 - 1];

        if (!(((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_flg & EM34_EF_DM_REACT))
        {
            ((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_flg |= EM34_EF_DM_REACT;
            ((EM34_FREE*)EM_FREE_AREA(pEm))->Dm_timer0 = 15;
        }

        ((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_timer += 20;

        *(ULONG*)&pEm->Routine_0 = pEm->Tmp_routine;

        if (!((EM34_FREE*)EM_FREE_AREA(pEm))->J_timer1 && !pEm->Pos_y && !(Rnd() & 3) && !(((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_flg & EM34_EF_JUMPING))
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM34_R1_JUMP, RNO_INIT);
            ((EM34_FREE*)EM_FREE_AREA(pEm))->Tj_r = 1;
            if (!(Rnd() & 3))
            {
                ((EM34_FREE*)EM_FREE_AREA(pEm))->Tj_r = 4;
            }

            if (!(Rnd() & 3))
            {
                *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM34_R1_LEAP, RNO_INIT);
            }
        }

        ((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_flg |= EM34_EF_DM_FRAME;

        Em34_Move(pEm, Kan, Seq);

        ((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_flg &= ~EM34_EF_DM_FRAME;
    }
}

static VOID Em34_dm01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
}

static VOID Em34_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Em34_die00(pEm, Kan, Seq);
}

static VOID Em34_die00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;

    // per-frame changes (doubled) of part 10's morph weight in the death twitch, indexed by Timer2
    SHORT Em34_die00_hen[8] =
    {
        31,    // 0 //
        40,    // 1 //
        22,    // 2 //
        -20,   // 3 //
        -30,   // 4 //
        10,    // 5 //
        22,    // 6 //
        0      // 7 //
    };
    SVECTOR Sv;                 // hit-effect rotation angles and offset; the stack order table/Sv/Sv0/M is kept
    SVECTOR Sv0;                // second hit-effect position (rotated by M); later reused as the Esp_call offset
    register SHORT Ck;          // bearing from the enemy to the player
    MATRIX M;                   // rotation about Y by Ck
    register PARTS_W* pP;       // part 10 of pEm, the effect origin

    ((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_flg |= EM34_EF_WIDE_CK;

    switch (pEm->Routine_2)
    {
        case RNO_INIT:
        Em_dead_flg_on(pEm);

        pP = &pEm->pSin_parts_ptr[10];
        Ck = Direction_ck(pEm->Pos_x, pEm->Pos_z, G.Player.Pos_x, G.Player.Pos_z);

        Sv.vx = 0;
        Sv.vy = Ck;
        Sv.vz = 0;
        RotMatrix(&Sv, &M);
        Sv.vx = 200;
        Sv.vy = -200;
        Sv0.vx = (pEm->Spd_x << 2) + 300;
        Sv0.vy = 0;
        Sv0.vz = 0;
        if (!(pEm->Damage_no % 3))
        {
            Sv.vx = 150;
            Sv.vy = 800;
            Sv0.vx = (pEm->Spd_x << 1) + 150;
            Sv0.vy = 700;
        }
        ApplyMatrixSV(&M, &Sv, &Sv);
        Sv.vx += pP->Workm.t[0];
        Sv.vy += pP->Workm.t[1];
        Sv.vz += pP->Workm.t[2];
        ApplyMatrixSV(&M, &Sv0, &Sv0);
        Sv0.vx += pP->Workm.t[0];
        Sv0.vy += pP->Workm.t[1];
        Sv0.vz += pP->Workm.t[2];

        if (pEm->Routine_1 != ITEM_16 && pEm->Routine_1 != ITEM_12)
        {
            EspCall(0x00, 1, 0, (Rnd() << 3) + 0x17D0, Ck, &GsIDMATRIX, &Sv);
            Sv.vy -= (UCHAR)(Rnd() & 0x3F) - 0x40;
            EspCall(0x00, 0, 0, (Rnd() << 3) + 0x17D0, Ck, &GsIDMATRIX, &Sv);

            EspCall(0x00, 0, 0, (Rnd() << 3) + 0x17D0, Ck, &GsIDMATRIX, &Sv0);
            Sv.vy -= (UCHAR)(Rnd() & 0x3F) - 0x40;    // changes Sv, not Sv0: both Sv0 effects use one point
            EspCall(0x00, 0, 0, (Rnd() << 3) + 0x17D0, Ck, &GsIDMATRIX, &Sv0);

            if (pEm->Routine_1 != ITEM_01)
            {
                Snd_se_enem(13, pEm);
            }
        }

        if (pEm->Routine_1 == ITEM_05 || pEm->Routine_1 == ITEM_06)
        {
            ((EM34_FREE*)EM_FREE_AREA(pEm))->Mg_rout0 = 1;
        }

        if (pEm->Damage_no < 3)
        {
            if (pEm->Routine_1 == ITEM_09)
            {
                Em34_bomdm(pEm);
            }

            if (pEm->Routine_1 == ITEM_17)
            {
                Em34_dm_type17(pEm);
            }

            if (pEm->Routine_1 == ITEM_10)
            {
                Em34_firedm(pEm);
            }

            if (pEm->Routine_1 == ITEM_11)
            {
                Em34_ryudm(pEm);
            }
        }

        if (pEm->Routine_1 == ITEM_14)
        {
            Em34_spdm(pEm);
        }

        if (((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_flg & EM34_EF_JUMP_PEND)
        {
            *(ULONG*)&pEm->Routine_0 = pEm->Tmp_routine;
            Em34_Move(pEm, Kan, Seq);
            ((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_flg |= EM34_EF_JUMP_SWAPPED;
            break;
        }

        pEm->Sce_free0 |= EM34_SCE_DYING;

        SetMove(pEm, 17, 0, 7);
        pEm->Routine_2 = EM34_DIE_TWITCH;
        pEm->Damage_cnt |= DAMAGE_CNT_HOLD;
        ((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_flg |= EM34_EF_ATK_FULL;
        Em34_die_shadow_color = 0x808080;
        pEm->Be_flg |= EM_BE_DYING;
        pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW;

        pP_ptr = &pEm->pSin_parts_ptr[0];
        pP_ptr->Size_x = ONE;
        pP_ptr->Size_y = ONE;
        pP_ptr->Size_z = ONE;
        pP_ptr->Be_flg |= PARTS_BE_SCALE_SIZE;
        pP_ptr = &pEm->pSin_parts_ptr[9];
        pP_ptr->Size_x = ONE;
        pP_ptr->Size_y = ONE;
        pP_ptr->Size_z = ONE;
        pP_ptr->Be_flg |= PARTS_BE_SCALE_SIZE;
        pP_ptr = &pEm->pSin_parts_ptr[5];
        pP_ptr->Size_x = ONE;
        pP_ptr->Size_y = ONE;
        pP_ptr->Size_z = ONE;
        pP_ptr->Be_flg |= PARTS_BE_SCALE_SIZE;
        pP_ptr = &pEm->pSin_parts_ptr[6];
        pP_ptr->Be_flg |= PARTS_BE_SCALE_SIZE;
        pP_ptr->Size_x = ONE;
        pP_ptr->Size_y = ONE;
        pP_ptr->Size_z = ONE;
        pP_ptr = &pEm->pSin_parts_ptr[7];
        pP_ptr->Size_x = ONE;
        pP_ptr->Size_y = ONE;
        pP_ptr->Size_z = ONE;
        pP_ptr->Be_flg |= PARTS_BE_SCALE_SIZE;
        pP_ptr = &pEm->pSin_parts_ptr[1];
        pP_ptr->Size_x = ONE;
        pP_ptr->Size_y = ONE;
        pP_ptr->Size_z = ONE;
        pP_ptr->Be_flg |= PARTS_BE_SCALE_SIZE;
        pP_ptr = &pEm->pSin_parts_ptr[2];
        pP_ptr->Size_x = ONE;
        pP_ptr->Size_y = ONE;
        pP_ptr->Size_z = ONE;
        pP_ptr->Be_flg |= PARTS_BE_SCALE_SIZE;
        pP_ptr = &pEm->pSin_parts_ptr[3];
        pP_ptr->Size_x = ONE;
        pP_ptr->Size_y = ONE;
        pP_ptr->Size_z = ONE;
        pP_ptr->Be_flg |= PARTS_BE_SCALE_SIZE;

        case EM34_DIE_TWITCH:
        if (pEm->Move_cnt >= 11 && pEm->Move_cnt < 90)
        {
            pP_ptr = &pEm->pSin_parts_ptr[10];
            Sv0.vx = 925 - Rnd() * 2;
            Sv0.vy = 125 - Rnd() * 2;
            Sv0.vz = 125 - Rnd() * 2;
            EspCall(0x00, Rnd() & 1, 0, (Rnd() << 2) + 0x13E8, Rnd() << 4, &pP_ptr->Workm, &Sv0);
            if (!G.SaveData.Sce_timer)
            {
                Sv0.vx = 925 - Rnd() * 2;
                Sv0.vy = 125 - Rnd() * 2;
                Sv0.vz = 125 - Rnd() * 2;
                EspCall(0x00, Rnd() & 1, 0, (Rnd() << 2) + 0xC18, Rnd() << 4, &pP_ptr->Workm, &Sv0);
            }
        }

        if (pEm->Move_cnt >= 91 && !(pEm->Move_cnt & 3))
        {
            pP_ptr = &pEm->pSin_parts_ptr[10];
            Sv0.vx = 925 - Rnd() * 2;
            Sv0.vy = 125 - Rnd() * 2;
            Sv0.vz = 125 - Rnd() * 2;
            EspCall(0x00, Rnd() & 1, 0, (Rnd() << 3) + ONE, Rnd() << 4, &pP_ptr->Workm, &Sv0);
            if (!G.SaveData.Sce_timer)
            {
                Sv0.vx = 925 - Rnd() * 2;
                Sv0.vy = 125 - Rnd() * 2;
                Sv0.vz = 125 - Rnd() * 2;
                EspCall(0x00, Rnd() & 1, 0, (Rnd() << 3) + 0x830, Rnd() << 4, &pP_ptr->Workm, &Sv0);
            }
        }

        if ((pEm->Move_cnt >= 6 && pEm->Move_cnt < 35) || (pEm->Move_cnt >= 61 && pEm->Move_cnt < 90))
        {
            pP_ptr = &pEm->pSin_parts_ptr[26];
            Sv0.vx = 300;
            Sv0.vy = 414 - Rnd();
            Sv0.vz = 64 - Rnd();
            EspCall(0x00, Rnd() & 1, 2, (Rnd() << 2) + 0x17D0, Rnd() << 4, &pP_ptr->Workm, &Sv0);
        }

        if (pEm->Move_cnt >= 6 && !(pEm->Move_cnt & 3) && !G.SaveData.Sce_timer)
        {
            pP_ptr = &pEm->pSin_parts_ptr[26];
            Sv0.vx = 200;
            Sv0.vy = 414 - Rnd();
            Sv0.vz = 64 - Rnd();
            EspCall(0x00, Rnd() & 1, 2, (Rnd() << 2) + ONE, Rnd() << 4, &pP_ptr->Workm, &Sv0);
        }

        if (pEm->Move_cnt == 50)
        {
            pP_ptr = &pEm->pSin_parts_ptr[10];
            pP_ptr->Be_flg |= PARTS_BE_COLOR_PLUS;
            PartsColor(pP_ptr)->Color1 = RGB(48, 0, 0);
            PartsColor(pP_ptr)->Color2 = RGB(32, 32, 32);
        }

        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200))
        {
            pEm->Routine_2 = EM34_DIE_MELT;
            pEm->Parts0_pos_y = 0x1000;

            pEm->Timer2 = 0;
            pEm->Timer3 = (Rnd() & 0x1F) + 10;

            SetMove(pEm, 28, 0, 7);
            pEm->Timer1 = 0;
        }

        if (pEm->Move_cnt >= 61)
        {
            pP_ptr = &pEm->pSin_parts_ptr[10];
            ((SHORT*)pP_ptr->pSa_dat_head)[14] += 4;
            pEm->Parts0_pos_y -= 4;
            if (pEm->Parts0_pos_y < 0x800)
            {
                pEm->Parts0_pos_y = 0x800;
            }

            if (((SHORT*)pP_ptr->pSa_dat_head)[14] > 0x800)
            {
                ((SHORT*)pP_ptr->pSa_dat_head)[14] = 0x800;
            }

            Sa_parts_allmv(pEm, pP_ptr);
            Sa_parts_offset_allmv(pEm, pP_ptr);
        }
        break;

        case EM34_DIE_MELT:
        Em34_die_shadow_color += 0x100FF;    // shadow fade: red down to 0x10, green and blue up to 0xBF
        if ((Em34_die_shadow_color & 0xFF00) > 0xBF00)
        {
            Em34_die_shadow_color = (Em34_die_shadow_color & 0xFF0000FF) | 0xBFBF00;
        }
        if ((UCHAR)Em34_die_shadow_color < 0x10)
        {
            Em34_die_shadow_color = (Em34_die_shadow_color & 0xFFFFFF00) | 0x10;
        }
        Kage_work9_color_set(pEm->pKage_work, Em34_die_shadow_color);

        pP_ptr = &pEm->pSin_parts_ptr[0];
        if (pP_ptr->Size_x > 128)
        {
            pP_ptr->Size_x -= 8;
            pP_ptr->Size_y -= 8;
            pP_ptr->Size_z -= 8;
            pP_ptr = &pEm->pSin_parts_ptr[9];
            pP_ptr->Size_x -= 8;
            pP_ptr->Size_y -= 8;
            pP_ptr->Size_z -= 8;
            pP_ptr = &pEm->pSin_parts_ptr[5];
            pP_ptr->Size_x -= 8;
            pP_ptr->Size_y -= 8;
            pP_ptr->Size_z -= 8;
            pP_ptr = &pEm->pSin_parts_ptr[6];
            pP_ptr->Size_x -= 8;
            pP_ptr->Size_y -= 8;
            pP_ptr->Size_z -= 8;
            pP_ptr = &pEm->pSin_parts_ptr[7];
            pP_ptr->Size_x -= 8;
            pP_ptr->Size_y -= 8;
            pP_ptr->Size_z -= 8;
            pP_ptr = &pEm->pSin_parts_ptr[1];
            pP_ptr->Size_x -= 8;
            pP_ptr->Size_y -= 8;
            pP_ptr->Size_z -= 8;
            pP_ptr = &pEm->pSin_parts_ptr[2];
            pP_ptr->Size_x -= 8;
            pP_ptr->Size_y -= 8;
            pP_ptr->Size_z -= 8;
            pP_ptr = &pEm->pSin_parts_ptr[3];
            pP_ptr->Size_x -= 8;
            pP_ptr->Size_y -= 8;
            pP_ptr->Size_z -= 8;
        }

        if (!(pEm->Timer1 & 7))
        {
            pP_ptr = &pEm->pSin_parts_ptr[10];
            Sv0.vx = 925 - Rnd() * 2;
            Sv0.vy = 125 - Rnd() * 2;
            Sv0.vz = 125 - Rnd() * 2;
            EspCall(0x00, Rnd() & 1, 0, (Rnd() << 3) + ONE, Rnd() << 4, &pP_ptr->Workm, &Sv0);
            Sv0.vx = 325 - Rnd() * 2;
            Sv0.vy = 125 - Rnd() * 2;
            Sv0.vz = 125 - Rnd() * 2;
            EspCall(0x00, Rnd() & 1, 0, (Rnd() << 3) + ONE, Rnd() << 4, &pP_ptr->Workm, &Sv0);
        }

        if (pEm->Timer1 < 30 && !(pEm->Timer1 & 3))
        {
            pP_ptr = &pEm->pSin_parts_ptr[26];
            Sv0.vx = 200;
            Sv0.vy = 364 - Rnd();
            Sv0.vz = 64 - Rnd();
            EspCall(0x00, Rnd() & 1, 2, (Rnd() << 2) + ONE, Rnd() << 4, &pP_ptr->Workm, &Sv0);
        }
        pEm->Timer1++;

        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);

        pP_ptr = &pEm->pSin_parts_ptr[10];
        ((SHORT*)pP_ptr->pSa_dat_head)[14] += 2;

        if (pEm->Parts0_pos_y < 0x1000)
        {
            pEm->Parts0_pos_y += 0x10;
        }

        if (pEm->Timer3)
        {
            (pEm->Timer3)--;
        }
        else
        {
            ((SHORT*)pP_ptr->pSa_dat_head)[14] += Em34_die00_hen[(SCHAR)pEm->Timer2] * 2;

            pEm->Timer2++;
            if ((SCHAR)pEm->Timer2 >= 8)
            {
                pEm->Timer2 = 0;
                pEm->Timer3 = (Rnd() & 0x1F) + 10;
            }
        }

        if (((SHORT*)pP_ptr->pSa_dat_head)[14] > 5096)
        {
            pEm->Routine_2 = EM34_DIE_END;
            ((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_flg |= EM34_EF_EYE_FIXED;
            Em34_core_set_dest(0, 5, 0);
            Em34_core_set_dest(1, 0, 5);
            Em34_core_set_dest(2, 7, -8);
        }

        Sa_parts_allmv(pEm, pP_ptr);
        Sa_parts_offset_allmv(pEm, pP_ptr);
        break;

        case EM34_DIE_END:
        pEm->Move_cnt = 1;
        break;
    }
}

static VOID Em34_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Pldamage_Em34_tbl[pEm->Routine_1](pEm, Kan, Seq);
}

static VOID Em34_sce00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
}

static VOID Em34_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
}

VOID PLDAMEGE_EM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Pldamage_Em34_tbl[pEm->Routine_1](pEm, Kan, Seq);
}

static VOID Em34_pldm00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;
    SVECTOR Sv0;                // randomized Esp_call offset for the blood-spray effect

    switch (pEm->Routine_2)
    {
        case RNO_INIT:
        SetMove(pEm, 1, 0, 7);
        pEm->Routine_2 = EM34_PLDM_HOLD;

        G.Status_flg |= STAT_PL_BUSY;
        pEm->Damage_cnt |= DAMAGE_CNT_HOLD;
        pEm->Neck_flg = NECK_FLG_DISABLE;

        case EM34_PLDM_HOLD:

        pEm->Pos_x += (pEm->Base_pos_x - pEm->Pos_x) >> 1;
        pEm->Pos_z += (pEm->Base_pos_z - pEm->Pos_z) >> 1;

        Goto01(pEm, pEm->Timer1, 0x100);

        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
        if (pEm->Move_cnt == 8)
        {
            pEm->Routine_2 = EM34_PLDM_THRASH;
            pEm->Cdir_y = pEm->Timer1;

            SoundEffect(SE_BANK_CORE, SOUND_CORE_PL1, SE_3D, &pEm->Pos_x);
        }

        break;

        case EM34_PLDM_THRASH:

        G.Player.Cdir_y += ANGLE_180;
        Null_pos_set(pEm, Kan, Seq, JOINT_FWD);
        G.Player.Cdir_y -= ANGLE_180;

        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200))
        {
            pEm->Routine_2 = EM34_PLDM_DROP_SETUP;
        }

        break;

        case EM34_PLDM_DROP_SETUP:
        SetMove(pEm, 2, 0, 0);
        pEm->Routine_2 = EM34_PLDM_DROP;

        pEm->Cdir_y += 300;

        pEm->Be_flg &= ~SC_AT;

        case EM34_PLDM_DROP:
        if (pEm->Move_cnt < 10)
        {
            Sv0.vx = 256 - Rnd() * 2;
            Sv0.vy = 256 - Rnd() * 2;
            Sv0.vz = 256 - Rnd() * 2;
            pP_ptr = pEm->pSin_parts_ptr;
            EspCall(0x00, Rnd() & 1, 0, Rnd() * 2 + 0x830, pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
        }

        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        pEm->Spd_x += pEm->Spd_x >> 1;
        pEm->Routine_2 += JointMove(pEm, Kan, Seq, JOINT_FWD, 0x400);
        Add_speedXZ(pEm, ANGLE_180);

        if (pEm->Move_cnt == 3)
        {
            SoundEffect(SE_BANK_CORE, SOUND_CORE_PL2, SE_3D, &pEm->Pos_x);
        }

        if (MoveFlag(pEm, EM34_SEQ_EVENT))
        {
            Snd_se_walk(STEP_FALL, 0, pEm);
            Pad_vib_set0(3, 0);
            Pad_vib_set1(6, 250, 0);
        }

        break;

        case EM34_PLDM_UP_SETUP:
        pEm->Routine_2 = EM34_PLDM_UP;
        SetMove(pEm, 6, 0, 7);

        case EM34_PLDM_UP:
        if (JointMove(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, JOINT_REV, 0x200))
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(PL_R0_MOVE, PL_R1_MV_STAND, RNO_INIT);

            pEm->Damage_cnt &= ~DAMAGE_CNT_HOLD;
            pEm->Neck_flg = 0;

            G.Status_flg &= ~STAT_PL_BUSY;
        }
    }
}

static VOID Em34_pldm01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
}

VOID PLDIE_EM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Pldie_Em34_tbl[pEm->Routine_1](pEm, Kan, Seq);
}

static VOID Em34_pldie00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;
    register PARTS_W* pO;       // part of G.pEnemy[2] that pEm's part 8 is re-parented to
    SVECTOR Sv0;                // Esp_call offset: pEm's part 8 position or (0, -300, 0), later (0, -600, 0)
    register PARTS_W* pP;       // part 8, 9 or 12 of pEm (the player)
    switch (pEm->Routine_2)
    {
        case RNO_INIT:
        SetMove(pEm, 0, 0, 7);
        pEm->Routine_2 = EM34_PLDIE_SWIPE_FALL;

        G.Status_flg |= STAT_PL_BUSY;
        pEm->Damage_cnt |= DAMAGE_CNT_HOLD;
        pEm->Neck_flg = NECK_FLG_DISABLE;

        if (!pEm->Routine_1)
        {
            pP = &pEm->pSin_parts_ptr[8];
            Sv0.vx = pP->Pos_x;
            Sv0.vy = pP->Pos_y;
            Sv0.vz = pP->Pos_z;
            pP_ptr = pEm->pSin_parts_ptr;
            EspCall(0x00, 0, 0, 0x1F40, pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
            EspCall(0x00, 2, 0, 0x1F40, pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
            EspCall(0x00, 2, 0, 0x1F40, pEm->Cdir_y + ANGLE_180, &pP_ptr->Workm, &Sv0);
            pP_ptr->Be_flg |= PARTS_BE_COLOR_PLUS;
            PartsColor(pP_ptr)->Color1 = RGB(64, 0, 0);
            PartsColor(pP_ptr)->Color2 = RGB(48, 0, 0);

            // Routine_1 is 0 in this branch: this is always part 18, and the Pos_z set below is 300
            pO = &G.pEnemy[2]->pSin_parts_ptr[18 - pEm->Routine_1 * 5];
            pP = &pEm->pSin_parts_ptr[8];
            pP->Be_flg |= PARTS_BE_NO_DRAW;
            pP->pSuper = (ULONG*)&pO->Workm;
            pP->pOya_parts = (ULONG*)pO;
            pP->Pos_x = 0;
            pP->Pos_y = 600;
            pP->Pos_z = 300 - pEm->Routine_1 * 600;
        }
        else
        {
            pP_ptr = &pEm->pSin_parts_ptr[1];
            Sv0.vx = 0;
            Sv0.vy = -300;
            Sv0.vz = 0;
            EspCall(0x00, 0, 0, 0x1F40, pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
            EspCall(0x00, 2, 0, 0x1F40, pEm->Cdir_y, &pP_ptr->Workm, 0);
            EspCall(0x00, 2, 0, 0x1F40, pEm->Cdir_y + ANGLE_180, &pP_ptr->Workm, 0);
            pP_ptr->Be_flg |= PARTS_BE_COLOR_PLUS;
            PartsColor(pP_ptr)->Color1 = RGB(64, 0, 0);
            PartsColor(pP_ptr)->Color2 = RGB(48, 0, 0);
            pP = &pEm->pSin_parts_ptr[8];
            EspCall(0x00, 0, 0, 0x1F40, pEm->Cdir_y, &pP->Workm, 0);
            pP = &pEm->pSin_parts_ptr[9];
            EspCall(0x00, 0, 0, 0x1F40, pEm->Cdir_y, &pP->Workm, 0);
            pP = &pEm->pSin_parts_ptr[12];
            EspCall(0x00, 0, 0, 0x1F40, pEm->Cdir_y, &pP->Workm, 0);
        }

        Pad_vib_set0(2, 0);
        Pad_vib_set0(6, 10);
        Pad_vib_set0(10, 23);
        Pad_vib_set0(6, 40);
        Pad_vib_set1(30, 250, 0);
        Pad_vib_fade_set(120, 250, 0, 30);
        Pad_vib_set0(3, 72);
        Pad_vib_set1(8, 250, 72);

        case EM34_PLDIE_SWIPE_FALL:
        if (!pEm->Routine_1)
        {
            if (pEm->Move_cnt < 60 && (pEm->Move_cnt & 1))
            {
                pP_ptr = pEm->pSin_parts_ptr;
                EspCall(0x00, Rnd() & 1, 0, (Rnd() << 2) + 0x7D0, 0, &pP_ptr[8].Workm, 0);

                Sv0.vx = 0;
                Sv0.vy = -600;
                Sv0.vz = 0;
                pP_ptr = pEm->pSin_parts_ptr;
                EspCall(0x00, Rnd() & 1, 0, (Rnd() << 3) + 0x7D0, pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
            }
        }
        else
        {
            if (pEm->Move_cnt < 60 && (pEm->Move_cnt & 1))
            {
                pP_ptr = pEm->pSin_parts_ptr;
                EspCall(0x00, Rnd() & 1, 0, (Rnd() << 3) + 0xFA0, pEm->Cdir_y, &pP_ptr[1].Workm, 0);
            }
        }

        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200))
        {
            pEm->Routine_2 = EM34_PLDIE_SWIPE_DONE;
        }

        Add_speedXZ(pEm, 0);

        break;
        case EM34_PLDIE_SWIPE_DONE:    // empty; keeps the switch compare tree
        break;
    }
}

static VOID Em34_pldie01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;
    SVECTOR Sv0;                // randomized Esp_call offset for the blood-spray effect

    switch (pEm->Routine_2)
    {
        case RNO_INIT:
        SetMove(pEm, 1, 0, 7);
        pEm->Routine_2 = EM34_PLDIE_GRAB_HOLD;

        G.Status_flg |= STAT_PL_BUSY;
        pEm->Damage_cnt |= DAMAGE_CNT_HOLD;
        pEm->Neck_flg = NECK_FLG_DISABLE;

        SoundEffect(SE_BANK_CORE, SOUND_CORE_PL1, SE_3D, &pEm->Pos_x);
        pEm->Be_flg |= EM_BE_DYING;
        Pad_vib_set1(30, 120, 5);
        case EM34_PLDIE_GRAB_HOLD:

        pEm->Pos_x += (pEm->Base_pos_x - pEm->Pos_x) >> 1;
        pEm->Pos_z += (pEm->Base_pos_z - pEm->Pos_z) >> 1;

        Goto01(pEm, pEm->Timer1, 0x100);

        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
        if (pEm->Move_cnt == 8)
        {
            pEm->Routine_2 = EM34_PLDIE_GRAB_THRASH;
            pEm->Cdir_y = pEm->Timer1;

            SoundEffect(SE_BANK_CORE, SOUND_CORE_PL1, SE_3D, &pEm->Pos_x);
        }

        break;

        case EM34_PLDIE_GRAB_THRASH:

        G.Player.Cdir_y += ANGLE_180;
        Null_pos_set(pEm, Kan, Seq, JOINT_FWD);
        G.Player.Cdir_y -= ANGLE_180;

        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200))
        {
            pEm->Routine_2 = EM34_PLDIE_GRAB_DROP_SETUP;
        }
        if (pEm->Move_cnt == 30)
        {
            SoundEffect(SE_BANK_CORE, SOUND_CORE_PL0, SE_3D, &pEm->Pos_x);
            pP_ptr = &pEm->pSin_parts_ptr[0];
            pP_ptr->Be_flg |= PARTS_BE_COLOR_PLUS;
            PartsColor(pP_ptr)->Color1 = RGB(48, 0, 0);
            PartsColor(pP_ptr)->Color2 = RGB(32, 32, 32);
            pP_ptr = &pEm->pSin_parts_ptr[1];
            pP_ptr->Be_flg |= PARTS_BE_COLOR_PLUS;
            PartsColor(pP_ptr)->Color1 = RGB(48, 0, 0);
            PartsColor(pP_ptr)->Color2 = RGB(32, 32, 32);
            pP_ptr = &pEm->pSin_parts_ptr[2];
            pP_ptr->Be_flg |= PARTS_BE_COLOR_PLUS;
            PartsColor(pP_ptr)->Color1 = RGB(48, 0, 0);
            PartsColor(pP_ptr)->Color2 = RGB(32, 32, 32);
            pP_ptr = &pEm->pSin_parts_ptr[5];
            pP_ptr->Be_flg |= PARTS_BE_COLOR_PLUS;
            PartsColor(pP_ptr)->Color1 = RGB(48, 0, 0);
            PartsColor(pP_ptr)->Color2 = RGB(32, 32, 32);
            pP_ptr = &pEm->pSin_parts_ptr[8];
            pP_ptr->Be_flg |= PARTS_BE_COLOR_PLUS;
            PartsColor(pP_ptr)->Color1 = RGB(48, 0, 0);
            PartsColor(pP_ptr)->Color2 = RGB(32, 32, 32);
            pP_ptr = &pEm->pSin_parts_ptr[9];
            pP_ptr->Be_flg |= PARTS_BE_COLOR_PLUS;
            PartsColor(pP_ptr)->Color1 = RGB(48, 0, 0);
            PartsColor(pP_ptr)->Color2 = RGB(32, 32, 32);
            pP_ptr = &pEm->pSin_parts_ptr[12];
            pP_ptr->Be_flg |= PARTS_BE_COLOR_PLUS;
            PartsColor(pP_ptr)->Color1 = RGB(48, 0, 0);
            PartsColor(pP_ptr)->Color2 = RGB(32, 32, 32);
        }
        break;

        case EM34_PLDIE_GRAB_DROP_SETUP:
        SetMove(pEm, 2, 0, 0);
        pEm->Routine_2 = EM34_PLDIE_GRAB_DROP;

        pEm->Cdir_y += 100;

        pEm->Be_flg &= ~SC_AT;

        case EM34_PLDIE_GRAB_DROP:
        if (pEm->Move_cnt < 10)
        {
            Sv0.vx = 256 - Rnd() * 2;
            Sv0.vy = 256 - Rnd() * 2;
            Sv0.vz = 256 - Rnd() * 2;
            pP_ptr = pEm->pSin_parts_ptr;
            EspCall(0x00, Rnd() & 1, 0, Rnd() * 2 + 0x830, pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
        }

        if (pEm->Move_cnt == 3)
        {
            SoundEffect(SE_BANK_CORE, SOUND_CORE_PL2, SE_3D, &pEm->Pos_x);
        }

        if (MoveFlag(pEm, EM34_SEQ_EVENT))
        {
            Snd_se_walk(STEP_FALL, 0, pEm);
            Pad_vib_set0(3, 0);
            Pad_vib_set1(6, 250, 0);
        }

        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x400);
        Add_speedXZ(pEm, ANGLE_180);

        if (pEm->Move_cnt == 35)
        {
            pEm->Routine_2 = EM34_PLDIE_GRAB_SLUMP;
            SetMove(pEm, 2, 85, 15);

            Pad_vib_set0(5, 0);
            Pad_vib_set1(5, 120, 0);
            Pad_vib_fade_set(60, 250, 0, 5);
        }

        break;

        case EM34_PLDIE_GRAB_SLUMP:
        pEm->Routine_2 += JointMove(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, JOINT_FWD, 0x100);
        break;

        case EM34_PLDIE_GRAB_END:
        break;
    }
}

static ULONG Em34_kabe_dir(ENEMY_WORK* pEm, SHORT Ck)
{
    register USHORT Cc;     // base angle along the wall: 0x400 when Ck bit 0 is clear, else 0

    Cc = (~Ck & 1) * ANGLE_90;    // the "* ANGLE_90" form (not "<< 10") keeps the sign-extension of Ck

    Ck = Cc - pEm->Cdir_y + ANGLE_90;
    if ((Ck & ANGLE_MASK) >= (UINT)ANGLE_180)
    {
        return Cc + ANGLE_180;    // equals Cc | 0x800; the '+' form keeps the code
    }

    return Cc;
}

static VOID Em34_hand_right(ENEMY_WORK* pEm, MATRIX* pM)
{
    register PARTS_W* pP_ptr;

    RotMatrix((SVECTOR*)&pEm->Cdir_x, (MATRIX*)pEm->M);

    pP_ptr = pEm->pSin_parts_ptr;
    CompM(pEm->M, pP_ptr->M, pM);

    CompM(pM, pP_ptr[9].M, pM);
    CompM(pM, pP_ptr[10].M, pM);
    CompM(pM, pP_ptr[15].M, pM);
    CompM(pM, pP_ptr[16].M, pM);
    CompM(pM, pP_ptr[17].M, pM);
    CompM(pM, pP_ptr[18].M, pM);
}

static VOID Em34_hand_left(ENEMY_WORK* pEm, MATRIX* pM)
{
    register PARTS_W* pP_ptr;

    RotMatrix((SVECTOR*)&pEm->Cdir_x, (MATRIX*)pEm->M);

    pP_ptr = pEm->pSin_parts_ptr;
    CompM(pEm->M, pP_ptr->M, pM);

    CompM(pM, pP_ptr[9].M, pM);
    CompM(pM, pP_ptr[10].M, pM);

    CompM(pM, pP_ptr[11].M, pM);
    CompM(pM, pP_ptr[12].M, pM);
    CompM(pM, pP_ptr[13].M, pM);
}

static VOID Foot_set_Em34(ENEMY_WORK* pEm, ULONG Mode, ULONG Foot_no)
{
    register PARTS_W* pP_ptr;   // ends on the last part of the selected chain (19 or 14)
    MATRIX M;                   // composed matrix of that part (CompM chain from part 0)
    register LONG x;            // X difference between M and the part's Workm
    register LONG z;            // Z difference between M and the part's Workm

    pP_ptr = pEm->pSin_parts_ptr;

    RotMatrix((SVECTOR*)&pEm->Cdir_x, (MATRIX*)pEm->M);
    CompM(pEm->M, pP_ptr->M, &M);
    CompM(&M, pP_ptr[9].M, &M);
    CompM(&M, pP_ptr[10].M, &M);

    if (!Foot_no)
    {
        pP_ptr += 19;    // both chains are addressed relative to their last part
        CompM(&M, pP_ptr[-4].M, &M);
    }
    else
    {
        pP_ptr += 14;
    }
    CompM(&M, pP_ptr[-3].M, &M);
    CompM(&M, pP_ptr[-2].M, &M);
    CompM(&M, pP_ptr[-1].M, &M);
    CompM(&M, pP_ptr->M, &M);

    if (!Mode)
    {
        pEm->Pos_x -= M.t[0] - pP_ptr->Workm.t[0];
        pEm->Pos_z -= M.t[2] - pP_ptr->Workm.t[2];
    }
    else
    {
        x = M.t[0] - pP_ptr->Workm.t[0];
        z = M.t[2] - pP_ptr->Workm.t[2];
        pEm->Spd_x = SquareRoot0(x * x + z * z);
    }
}

static VOID Em34_kuchi_move(ENEMY_WORK* pEm, PARTS_W* pP_ptr)
{
    if (!(pEm->Type & TYPE_34_CHANGED))
    {
        return;
    }

    Em34_kuchi_move_tbl[((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_r0](pEm, pP_ptr);

    Sa_parts_allmv(pEm, pP_ptr);
}

static VOID Em34_kuchi_mv0(ENEMY_WORK* pEm, PARTS_W* pP_ptr)
{
    switch (((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_r1)
    {
        case 0:
        ((EM34_FREE*)EM_FREE_AREA(pEm))->Iki = 0;
        ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_r1 = 1;

        ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t0 = 120;    // not read by motion 0

        case 1:
        if (((EM34_FREE*)EM_FREE_AREA(pEm))->Iki == 63)
        {
            ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_r1 = 2;
        }

        ((SHORT*)pP_ptr->pSa_dat_head)[8] >>= 1;
        ((SHORT*)pP_ptr->pSa_dat_head)[10] >>= 1;
        ((SHORT*)pP_ptr->pSa_dat_head)[12] = (SCHAR)Em34_iki[((EM34_FREE*)EM_FREE_AREA(pEm))->Iki] * 16;
        break;

        case 2:
        if (((EM34_FREE*)EM_FREE_AREA(pEm))->Iki == 63)
        {
            ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_r1 = 3;
        }

        ((SHORT*)pP_ptr->pSa_dat_head)[8] = (SCHAR)Em34_iki[((EM34_FREE*)EM_FREE_AREA(pEm))->Iki] * 16;
        break;

        case 3:
        if (((EM34_FREE*)EM_FREE_AREA(pEm))->Iki == 63)
        {
            ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_r1 = 1;
        }

        ((SHORT*)pP_ptr->pSa_dat_head)[10] = (SCHAR)Em34_iki[((EM34_FREE*)EM_FREE_AREA(pEm))->Iki] * 16;
        break;
    }

    ((EM34_FREE*)EM_FREE_AREA(pEm))->Iki++;
    ((EM34_FREE*)EM_FREE_AREA(pEm))->Iki &= 0x3F;
}

static VOID Em34_kuchi_mv1(ENEMY_WORK* pEm, PARTS_W* pP_ptr)
{
    SVECTOR Sv; // unused; reserves a stack slot

    switch (((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_r1)
    {
        case 0:
        ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_r1 = 1;
        ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t0 = 0;

        case 1:
        ((SHORT*)pP_ptr->pSa_dat_head)[8] += ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t0;
        ((SHORT*)pP_ptr->pSa_dat_head)[10] += ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t0 / 4;
        ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t0 += 4;

        ((SHORT*)pP_ptr->pSa_dat_head)[12] >>= 1;

        if (((SHORT*)pP_ptr->pSa_dat_head)[10] > 0x400)
        {
            ((SHORT*)pP_ptr->pSa_dat_head)[10] = 0x400;
        }

        if (((SHORT*)pP_ptr->pSa_dat_head)[8] > 0xC00)
        {
            ((SHORT*)pP_ptr->pSa_dat_head)[8] = 0xC00;
            ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_r1 = 2;
        }
        break;

        case 2:
        ((SHORT*)pP_ptr->pSa_dat_head)[8] -= ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t0;
        ((SHORT*)pP_ptr->pSa_dat_head)[10] += ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t0;
        ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t0 += 8;
        if (((SHORT*)pP_ptr->pSa_dat_head)[10] > 0x1000)
        {
            ((SHORT*)pP_ptr->pSa_dat_head)[10] = 0x1000;
            ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_r1 = 3;
            ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t0 = 0;
            ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t2 = 10;

            ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t1 = Rnd() * 2 + 0x400 + Rnd() + Rnd();
        }

        break;

        case 3:
        ((SHORT*)pP_ptr->pSa_dat_head)[8] >>= 1;
        ((SHORT*)pP_ptr->pSa_dat_head)[10] -= ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t0;
        ((SHORT*)pP_ptr->pSa_dat_head)[12] += ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t0;

        ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t0 += 32;
        if (((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t0 > 256)
        {
            ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t0 = 256;
        }

        if (((SHORT*)pP_ptr->pSa_dat_head)[12] > ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t1)
        {
            ((SHORT*)pP_ptr->pSa_dat_head)[12] = ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t1;
            ((SHORT*)pP_ptr->pSa_dat_head)[10] = 0x1000 - ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t1;
            ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_r1 = 4;
            ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t0 = 0;

            ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t1 -= Rnd() + 0x264;

            {
                // a combined test and decrement of this CHAR field would add the constant 255 instead of -1;
                // reading it into a temp first keeps plain signed int arithmetic
                CHAR _t2 = ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t2;   // old value, tested after the store
                ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t2 = _t2 - 1;
                if ((SHORT)_t2 == 0)    // cast keeps the old-value test
                {
                    ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_r1 = 5;
                }
            }
        }

        break;

        case 4:
        ((SHORT*)pP_ptr->pSa_dat_head)[10] += ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t0;
        ((SHORT*)pP_ptr->pSa_dat_head)[12] -= ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t0;

        ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t0 += 8;
        if (((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t0 > 64)
        {
            ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t0 = 64;
        }

        if (((SHORT*)pP_ptr->pSa_dat_head)[12] < ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t1)
        {
            ((SHORT*)pP_ptr->pSa_dat_head)[10] = 0x1000 - ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t1;
            ((SHORT*)pP_ptr->pSa_dat_head)[12] = ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t1;
            ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_r1 = 3;
            ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t0 = 0;
            ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t1 += Rnd() + 0x2C8;
        }
        break;

        case 5:
        ((SHORT*)pP_ptr->pSa_dat_head)[10] -= 32;
        ((SHORT*)pP_ptr->pSa_dat_head)[12] -= 32;
        if (((SHORT*)pP_ptr->pSa_dat_head)[12] < 0)
        {
            ((SHORT*)pP_ptr->pSa_dat_head)[12] = 0;
        }

        if (((SHORT*)pP_ptr->pSa_dat_head)[10] < 0)
        {
            ((SHORT*)pP_ptr->pSa_dat_head)[10] = 0;
        }

        if (!((SHORT*)pP_ptr->pSa_dat_head)[10] && !((SHORT*)pP_ptr->pSa_dat_head)[12])
        {
            ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_r0 = 0;
            ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_r1 = 0;
        }
    }
}

static VOID Em34_kuchi_mv2(ENEMY_WORK* pEm, PARTS_W* pP_ptr)
{
    SVECTOR Sv; // unused; reserves a stack slot

    switch (((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_r1)
    {
        case 0:
        ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_r1 = 1;

        ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t0 = 0;

        ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_no = ((Rnd() >> (Rnd() & 3)) & 1) + 5;
        ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_no1 = 11 - ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_no;

        ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t1 = Em34_kuchi_mv2_tbl[Rnd() & 0x1F] + 0x800;

        case 1:
        ((SHORT*)pP_ptr->pSa_dat_head)[((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_no * 2] += ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t0;
        ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t0++;

        ((SHORT*)pP_ptr->pSa_dat_head)[((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_no1 * 2] += ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t0 / 3;
        if (((SHORT*)pP_ptr->pSa_dat_head)[((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_no1 * 2] > 0x1000 - ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t1)
        {
            ((SHORT*)pP_ptr->pSa_dat_head)[((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_no1 * 2] = 0x1000 - ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t1;
        }

        ((SHORT*)pP_ptr->pSa_dat_head)[8] >>= 1;
        if (((SHORT*)pP_ptr->pSa_dat_head)[((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_no * 2] > ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t1)
        {
            ((SHORT*)pP_ptr->pSa_dat_head)[((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_no * 2] = ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t1;

            ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_r0 = 6;
            ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_r1 = 0;
        }
    }
}

static VOID Em34_kuchi_mv3(ENEMY_WORK* pEm, PARTS_W* pP_ptr)
{
    SVECTOR Sv; // unused; reserves a stack slot

    switch (((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_r1)
    {
        case 0:
        ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_r1 = 1;
        ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t0 = 8;

        case 1:
        ((SHORT*)pP_ptr->pSa_dat_head)[((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_no * 2] -= ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t0;
        ((SHORT*)pP_ptr->pSa_dat_head)[((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_no1 * 2] -= ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t0;
        if (((SHORT*)pP_ptr->pSa_dat_head)[((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_no1 * 2] < 0)
        {
            ((SHORT*)pP_ptr->pSa_dat_head)[((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_no1 * 2] = 0;
        }

        ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t0 *= 2;
        ((SHORT*)pP_ptr->pSa_dat_head)[8] >>= 1;

        if (((SHORT*)pP_ptr->pSa_dat_head)[((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_no * 2] < -824)
        {
            ((SHORT*)pP_ptr->pSa_dat_head)[((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_no * 2] = -824;
        }

        if (((SHORT*)pP_ptr->pSa_dat_head)[((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_no * 2] == -824 && !((SHORT*)pP_ptr->pSa_dat_head)[((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_no1 * 2])
        {
            ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_r1 = 2;
            ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t0 = 0;
        }

        break;

        case 2:
        ((SHORT*)pP_ptr->pSa_dat_head)[((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_no * 2] += ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t0;
        ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t0++;

        if (((SHORT*)pP_ptr->pSa_dat_head)[((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_no * 2] > 0)
        {
            ((SHORT*)pP_ptr->pSa_dat_head)[((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_no * 2] = 0;
            ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_r1 = 3;
        }
        break;

        case 3:
        ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_r0 = 0;
        ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_r1 = 0;
    }
}

static VOID Em34_kuchi_mv4(ENEMY_WORK* pEm, PARTS_W* pP_ptr)
{
    SVECTOR Sv; // unused; reserves a stack slot

    switch (((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_r1)
    {
        case 0:
        ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_r1 = 1;

        ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t0 = 0;

        ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_no = ((Rnd() >> (Rnd() & 3)) & 1) + 5;
        ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_no1 = 11 - ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_no;

        ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t1 = Em34_kuchi_mv2_tbl[Rnd() & 0x1F] + 0x800;

        case 1:
        ((SHORT*)pP_ptr->pSa_dat_head)[((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_no * 2] += ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t0;
        ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t0 += 8;

        ((SHORT*)pP_ptr->pSa_dat_head)[((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_no1 * 2] += ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t0 / 3;
        if (((SHORT*)pP_ptr->pSa_dat_head)[((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_no1 * 2] > 0x1000 - ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t1)
        {
            ((SHORT*)pP_ptr->pSa_dat_head)[((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_no1 * 2] = 0x1000 - ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t1;
        }

        ((SHORT*)pP_ptr->pSa_dat_head)[8] >>= 1;
        if (((SHORT*)pP_ptr->pSa_dat_head)[((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_no * 2] > ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t1)
        {
            ((SHORT*)pP_ptr->pSa_dat_head)[((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_no * 2] = ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t1;

            ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_r0 = 6;
            ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_r1 = 0;
        }
    }
}

static VOID Em34_kuchi_mv5(ENEMY_WORK* pEm, PARTS_W* pP_ptr)
{
    SVECTOR Sv; // unused; reserves a stack slot

    switch (((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_r1)
    {
        case 0:
        ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_r1 = 1;
        ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t0 = 0;

        case 1:
        ((SHORT*)pP_ptr->pSa_dat_head)[((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_no * 2] -= ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t0;
        ((SHORT*)pP_ptr->pSa_dat_head)[((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_no1 * 2] -= ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t0;
        if (((SHORT*)pP_ptr->pSa_dat_head)[((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_no1 * 2] < 0)
        {
            ((SHORT*)pP_ptr->pSa_dat_head)[((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_no1 * 2] = 0;
        }

        if (((SHORT*)pP_ptr->pSa_dat_head)[((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_no * 2] < 0)
        {
            ((SHORT*)pP_ptr->pSa_dat_head)[((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_no * 2] = 0;
        }

        ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t0 += 2;

        ((SHORT*)pP_ptr->pSa_dat_head)[8] >>= 1;
        if (!((SHORT*)pP_ptr->pSa_dat_head)[((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_no * 2] && !((SHORT*)pP_ptr->pSa_dat_head)[((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_no1 * 2])
        {
            ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_r0 = 0;
            ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_r1 = 0;
        }
    }
}

static VOID Em34_kuchi_mv6(ENEMY_WORK* pEm, PARTS_W* pP_ptr)
{
    switch (((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_r1)
    {
        case 0:
        ((EM34_FREE*)EM_FREE_AREA(pEm))->Iki = 0;
        ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_r1 = 1;

        ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t0 = 0;
        ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t2 = 120;

        ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t1 = (Rnd() >> 1) + 128;

        ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t3 = 0;

        case 1:
        ((SHORT*)pP_ptr->pSa_dat_head)[8] >>= 1;
        ((SHORT*)pP_ptr->pSa_dat_head)[((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_no * 2] -= ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t0;
        ((SHORT*)pP_ptr->pSa_dat_head)[((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_no1 * 2] += ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t0;

        if (!*(SCHAR*)&((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t3)
        {
            ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t0 += 4;
            if (((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t0 > 256)
            {
                ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t0 = 256;
            }
        }
        else
        {
            ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t0 -= 8;
            if (((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t0 < 0)
            {
                ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_r1 = 2;
                ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t0 = 0;
                ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t1 = ((SHORT*)pP_ptr->pSa_dat_head)[((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_no1 * 2] - ((Rnd() >> 1) + 312);

                ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t3 = 0;
                break;
            }
        }

        if (((SHORT*)pP_ptr->pSa_dat_head)[((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_no1 * 2] > ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t1 && !*(SCHAR*)&((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t3)
        {
            ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t3 = 1;
        }

        break;

        case 2:
        ((SHORT*)pP_ptr->pSa_dat_head)[((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_no * 2] += ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t0;
        ((SHORT*)pP_ptr->pSa_dat_head)[((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_no1 * 2] -= ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t0;

        if (!*(SCHAR*)&((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t3)
        {
            ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t0 += 2;
            if (((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t0 > 256)
            {
                ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t0 = 256;
            }
        }
        else
        {
            ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t0 -= 4;
            if (((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t0 < 0)
            {
                ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_r1 = 1;
                ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t0 = 0;
                ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t1 = ((SHORT*)pP_ptr->pSa_dat_head)[((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_no1 * 2] + ((Rnd() >> 1) + 376);

                ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t3 = 0;
                break;
            }
        }

        if (((SHORT*)pP_ptr->pSa_dat_head)[((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_no1 * 2] < ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t1 && !*(SCHAR*)&((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t3)
        {
            ((EM34_FREE*)EM_FREE_AREA(pEm))->Kuchi_t3 = 1;
        }
    }

    ((EM34_FREE*)EM_FREE_AREA(pEm))->Iki++;
    ((EM34_FREE*)EM_FREE_AREA(pEm))->Iki &= 0x3F;
}

static VOID Em34_kubi(ENEMY_WORK* pEm)
{
    SVECTOR Sv;             // neck-joint rotation angles written to part 26
    register LONG i;
    register LONG Ck;       // masked neck yaw, then each morph weight (SHORT 6 + i * 2 of pSa_dat_head)
    register LONG Tmp;      // weighted sum of the morph weights, clamped to -712..0 (Z tilt added to the neck)
    SHORT Dir;              // neck yaw offset toward the player (Rot_neck_em_n), made signed
    register PARTS_W* pP;   // part 10 when summing its weights, then part 26 (neck part)
    pEm->pEnemy_ptr = (ULONG*)&G.Player;
    Rot_neck_em_n(pEm, pEm->Cdir_y, &Dir);    // leaves Dir unset while NECK_FLG_DISABLE is set
    Dir = Ck = Dir & ANGLE_MASK;
    if (Ck > ANGLE_180)
    { // subtracts 0xFFF rather than 0x1000, so negative angles are off by one
        Dir = Ck - ANGLE_MASK;
    }

    i = 0;
    Tmp = 0;

    if (pEm->Type & TYPE_34_CHANGED)
    {
        pP = &pEm->pSin_parts_ptr[10];
        while (i < 4)
        {
            Ck = ((SHORT*)pP->pSa_dat_head)[6 + i * 2];
            Tmp += ((Em34_m03_sabun[i] << 4) * Ck) >> 16;
            i++;
        }
        if (Tmp < -(ANGLE_45 + 200))
        {
            Tmp = -(ANGLE_45 + 200);
        }

        if (Tmp > 0)
        {
            Tmp = 0;
        }
    }

    pP = &pEm->pSin_parts_ptr[26];
    Sv.vx = pP->Cdir_x;
    Sv.vy = pP->Cdir_y + Dir;
    Sv.vz = pP->Cdir_z + Tmp;

    RotMatrix(&Sv, (MATRIX*)pP->M);
}

static VOID Em34_dir_spd(ENEMY_WORK* pEm, SHORT Dir, SVECTOR* pSpd)
{
    SVECTOR S_dir;  // yaw rotation angles
    MATRIX M;       // yaw matrix

    S_dir.vx = 0;
    S_dir.vy = Dir;
    S_dir.vz = 0;

    RotMatrix(&S_dir, &M);
    ApplyMatrixSV(&M, pSpd, (SVECTOR*)&pEm->Spd_x);
}

static ULONG Em34_Jh_init(ENEMY_WORK* pEm, ULONG Mem_top)
{
    return Jh_set(pEm, &pEm->pSin_parts_ptr[26], Em34_jh0_head, Mem_top);
}

static VOID Em34_Jh_move(ENEMY_WORK* pEm)
{
    register PARTS_W* pP_ptr;

    pP_ptr = &pEm->pSin_parts_ptr[26];
    MulJh(pEm, pP_ptr, Em34_jh0_head);
    Jh_sort(pEm, pP_ptr);
}

static VOID Em34_core_set_dest(UCHAR No, SHORT D_x, SHORT D_y)
{
    MEDAMA* pMe;

    pMe = &Em34_Me[No];

    pMe->Tate_d = D_x;
    pMe->Yoko_d = D_y;
}

static VOID Em34_core_me_mv(ENEMY_WORK* pEm, UCHAR No)
{
    register PARTS_W* pP_ptr;
    register SHORT Tmp_t;       // previous Tate_a, then the old Tate, then this frame's Tate change
    register SHORT Tmp_y;       // the same for Yoko
    register MEDAMA* pMe;

    pMe = &Em34_Me[No];

    pP_ptr = &pEm->pSin_parts_ptr[pMe->Parts_no];

    Tmp_t = pMe->Tate_a;
    Tmp_y = pMe->Yoko_a;

    if ((SCHAR)pMe->Tate > (SCHAR)pMe->Tate_d)
    {
        pMe->Tate_a = -1;
    }

    if ((SCHAR)pMe->Tate < (SCHAR)pMe->Tate_d)
    {
        pMe->Tate_a = 1;
    }

    if ((SCHAR)pMe->Yoko > (SCHAR)pMe->Yoko_d)
    {
        pMe->Yoko_a = -1;
    }

    if ((SCHAR)pMe->Yoko < (SCHAR)pMe->Yoko_d)
    {
        pMe->Yoko_a = 1;
    }

    if (-pMe->Tate_a == Tmp_t)
    {
        pMe->Tate_mv = pMe->Tate_mv * 2 / 3;
    }

    if (-pMe->Yoko_a == Tmp_y)
    {
        pMe->Yoko_mv = pMe->Yoko_mv * 2 / 3;
    }

    if ((SCHAR)pMe->Tate == (SCHAR)pMe->Tate_d && abs(pMe->Tate_mv) < 3)
    {
        pMe->Tate = pMe->Tate_d;
        pMe->Tate_a = 0;
        pMe->Tate_mv = 0;
    }
    if ((SCHAR)pMe->Yoko == (SCHAR)pMe->Yoko_d && abs(pMe->Yoko_mv) < 3)
    {
        pMe->Yoko = pMe->Yoko_d;
        pMe->Yoko_a = 0;
        pMe->Yoko_mv = 0;
    }

    pMe->Tate_mv += pMe->Tate_a;
    pMe->Yoko_mv += pMe->Yoko_a;

    Tmp_t = (SCHAR)pMe->Tate;
    Tmp_y = (SCHAR)pMe->Yoko;

    pMe->Tate += pMe->Tate_mv;
    pMe->Yoko += pMe->Yoko_mv;

    if ((SCHAR)pMe->T_max < (SCHAR)pMe->Tate)
    {
        pMe->Tate = pMe->T_max;
    }

    if ((SCHAR)pMe->Tate < (SCHAR)pMe->T_min)
    {
        pMe->Tate = pMe->T_min;
    }

    if ((SCHAR)pMe->Y_max < (SCHAR)pMe->Yoko)
    {
        pMe->Yoko = pMe->Y_max;
    }

    if ((SCHAR)pMe->Yoko < (SCHAR)pMe->Y_min)
    {
        pMe->Yoko = pMe->Y_min;
    }

    Tmp_t = (SCHAR)pMe->Tate - Tmp_t;
    Tmp_y = (SCHAR)pMe->Yoko - Tmp_y;

    Texture_Move_GT3(&pP_ptr->Attribute, pEm->Tpage + 2, (Tmp_t << 16) | (USHORT)Tmp_y, pEm->Clut + 0x1E2, pMe->pMe3);

    Texture_Move_GT4(&pP_ptr->Attribute, pEm->Tpage + 2, (Tmp_t << 16) | (USHORT)Tmp_y, pEm->Clut + 0x1E2, pMe->pMe4);
}

static ULONG Em34_pl_pos(ENEMY_WORK* pEm, SVECTOR* pSv, ULONG L, USHORT Flg)
{
    register SHORT i;       // Em34_hosei_pos row
    SVECTOR Sv0;            // rotation angles (yaw from player to enemy), then the forward offset L
    MATRIX M;               // rotation about Y by the player-to-enemy bearing
    register ULONG X;       // X distance from the enemy to the chosen point
    register ULONG Z;       // Z distance from the enemy to the chosen point
    VECTOR Tv;              // candidate target point near the player

    Sv0.vy = Direction_ck(G.Player.Pos_x, G.Player.Pos_z, pEm->Pos_x, pEm->Pos_z);

    Sv0.vx = 0;
    Sv0.vz = 0;

    RotMatrix(&Sv0, &M);
    Sv0.vx = L;
    Sv0.vy = 0;
    ApplyMatrix(&M, &Sv0, &Tv);

    Tv.vx += G.Player.Pos_x;
    Tv.vz += G.Player.Pos_z;

    if (Flg)
    {
        if (Sca_ck_hit(&Tv, 1400, 1, SCA_EM | SCA_NO_PUSH))
        {
            i = 0;
            while (i < 9)
            {
                Tv.vx = G.Player.Pos_x + Em34_hosei_pos[i][0];
                Tv.vz = G.Player.Pos_z + Em34_hosei_pos[i][1];

                if (!Sca_ck_hit(&Tv, 1400, 1, SCA_EM | SCA_NO_PUSH))
                {
                    break;
                }

                i++;
            }
        }
    }

    X = Tv.vx - pEm->Pos_x;
    Z = Tv.vz - pEm->Pos_z;
    pSv->vx = Tv.vx;
    pSv->vz = Tv.vz;

    return SquareRoot0(X * X + Z * Z);
}

static VOID Em34_pos_set(ENEMY_WORK* pEm)
{
    register UCHAR Area_no;             // area 0 or 1 (random pick; forced to 0 below Pos_x -15000, to 1 above -11800)
    register UCHAR i;                   // candidate within the area
    register UCHAR j;                   // base row of the area in Em34_mv10_pos / Em34_mv10_downpos
    register UCHAR k;                   // number of jump targets listed so far
    register ULONG LL = 0x7FFFFFFF;     // shortest player-to-down-position distance found so far
    register ULONG L;                   // player-to-down-position distance of the current candidate
    register ULONG X;                   // X distance from the player to the candidate
    register ULONG Z;                   // Z distance from the player to the candidate

    Area_no = (Rnd() >> (Rnd() & 3)) & 1;
    if (pEm->Pos_x < -15000)
    {
        Area_no = 0;
    }

    if (pEm->Pos_x > -11800)
    {
        Area_no = 1;
    }

    i = 0;

    j = Area_no * 4;    // a multiply (not a shift) keeps the zero-extended Area_no

    Em34_uppos = 0;
    k = 0;
    if (((EM34_FREE*)EM_FREE_AREA(pEm))->Etc_flg & EM34_EF_ON_LEDGE)
    {
        j = (Area_no != 1) * 4;    // the other area; this form keeps the code
    }

    do
    {
        if (!Goto00_ck(pEm, Em34_mv10_pos[j + i][0], Em34_mv10_pos[j + i][1], (ANGLE_90 - 400)))
        {
            Em34_uppos++;
            Em34_uppos_no[k] = j + i;
            k++;
        }
    }
    while (++i < 4);

    i = 0;
    j = Area_no << 3;
    Em34_pl_downpos_no = 0;
    do
    {
        X = G.Player.Pos_x - Em34_mv10_downpos[j + i][0];
        Z = G.Player.Pos_z - Em34_mv10_downpos[j + i][1];
        L = SquareRoot0(X * X + Z * Z);
        if (L < LL)
        {
            Em34_pl_downpos_no = j + i;
            LL = L;
        }
    }
    while (++i < 8);
}
