/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\EM36.C
 */

// built twice: EM3601 (Em136...) and EM3600 (Em236..., -DOVL_37); EM36.H selects the entry names

#define EM_SUB_TU_DIRECTION_CK_SHORT_ARGS    // Direction_ck takes SHORT arguments in this unit
#include "EM36.H"
#include <LIBGS.H>
#include "MATRIX.H"
#include "EM_SUB.H"
#include "ESP.H"
#include "JOINT.H"
#include "MAIN.H"
#include "OBA.H"
#include "PAD.H"
#include "SABUN.H"
#include "SCE1.H"
#include "SND.H"
#include "EM\EM_BE.H"
#include "FLAG\FLAG_STATUS.H"
#include "FLAG\FLAG_STOP.H"
#include "FLAG\FLAG_SYSTEM.H"
#include "ITEM\ITEM.H"
#include "PL\PL_BE.H"
#include "PL\PL_ID.H"

#define EF      ((EM36_FREE*)EmFree(pEm))        // work variables in the enemy's Free[] area
#define EF_T1S  (*(SCHAR*)&EF->T1)               // EF->T1 as a signed byte

static SHORT Em36_pos_y;                        // parts[0] Pos_y saved when the Em36_mv02 sequence starts
static USHORT Em23_life = 300;                  // Em23 life, normal; unused
static USHORT Em23_life_easy = 300;             // Em23 life, easy; unused
// Em2a life, normal; unused
static USHORT Em2a_life[10] =
{
    250,   // 0 //
    450,   // 1 //
    300,   // 2 //
    300,   // 3 //
    220,   // 4 //
    300,   // 5 //
    400,   // 6 //
    300,   // 7 //
    400,   // 8 //
    350    // 9 //
};
// Em2a life, easy; unused
static USHORT Em2a_life_easy[10] =
{
    180,   // 0 //
    340,   // 1 //
    220,   // 2 //
    240,   // 3 //
    175,   // 4 //
    240,   // 5 //
    310,   // 6 //
    240,   // 7 //
    310,   // 8 //
    300    // 9 //
};
static USHORT Em2b_life = 0xFA;                 // Em2b life, normal; unused
static USHORT Em2b_life_easy = 0xC8;            // Em2b life, easy; unused
static USHORT Em23_life_flg40 = 0xF0;           // Em23 life, normal, SYS_WESTERN_VER; unused
static USHORT Em23_life_easy_flg40 = 0xF0;      // Em23 life, easy, SYS_WESTERN_VER; unused
// Em2a life, normal, SYS_WESTERN_VER; unused
static USHORT Em2a_life_flg40[10] =
{
    0xFA,    // 0 //
    0x1C2,   // 1 //
    0x12C,   // 2 //
    0x12C,   // 3 //
    0xDC,    // 4 //
    0x12C,   // 5 //
    0x190,   // 6 //
    0x12C,   // 7 //
    0x190,   // 8 //
    0x15E    // 9 //
};
// Em2a life, easy, SYS_WESTERN_VER; unused
static USHORT Em2a_life_easy_flg40[10] =
{
    0xB4,    // 0 //
    0x154,   // 1 //
    0xDC,    // 2 //
    0xF0,    // 3 //
    0xAF,    // 4 //
    0xF0,    // 5 //
    0x136,   // 6 //
    0xF0,    // 7 //
    0x136,   // 8 //
    0x12C    // 9 //
};
static USHORT Em2b_life_flg40 = 0xFA;           // Em2b life, normal, SYS_WESTERN_VER; unused
static USHORT Em2b_life_easy_flg40 = 0xC8;      // Em2b life, easy, SYS_WESTERN_VER; unused
// Routine_0 handlers
static CODE_PTR Em36_routine_0[8] =
{
    &Em36_Init,       // EM_R0_INIT //
    &Em36_Move,       // EM_R0_MOVE //
    &Em36_Damage,     // EM_R0_DAMAGE //
    &Em36_Die,        // EM_R0_DIE //
    &Em36_Scenario,   // EM_R0_SCENARIO //
    0,                // 5 //
    0,                // 6 //
    &Em36_Dead        // EM_R0_DEAD //
};
// eye polygon lists (count, then polygon indices): Me3 for Texture_Move_GT3, Me4 for Texture_Move_GT4
static UCHAR Em36_Me3_0[10] =
{
    9,     // 0 //
    3,     // 1 //
    4,     // 2 //
    122,   // 3 //
    123,   // 4 //
    133,   // 5 //
    150,   // 6 //
    194,   // 7 //
    201,   // 8 //
    205    // 9 //
};
static UCHAR Em36_Me4_0[3] =
{
    2,     // 0 //
    218,   // 1 //
    219    // 2 //
};
static UCHAR Em36_Me3_1[9] =
{
    8,     // 0 //
    0,     // 1 //
    1,     // 2 //
    2,     // 3 //
    59,    // 4 //
    60,    // 5 //
    97,    // 6 //
    189,   // 7 //
    190    // 8 //
};
static UCHAR Em36_Me4_1[5] =
{
    4,    // 0 //
    39,   // 1 //
    53,   // 2 //
    91,   // 3 //
    92    // 4 //
};
// eye scroll state, both eyes on parts[2], clamped to +-15
static MEDAMA Em36_Me[2] =
{
    { 0, 0, 0, 0, 0, 0, 0, 0, Em36_Me3_0, Em36_Me4_0, 2, 15, -15, 15, -15 },   // 0 //
    { 0, 0, 0, 0, 0, 0, 0, 0, Em36_Me3_1, Em36_Me4_1, 2, 15, -15, 15, -15 }    // 1 //
};
// move handlers by Type & 0x3F
static CODE_PTR Em36_Move_type[1] = { &Em36_Move_type00 };
// branch checks by move number (Routine_1)
static CODE_PTR Em36_mv_br_type00[5] =
{
    &Em36_mv00_br,   // EM36_R1_IDLE //
    &Em36_mv01_br,   // EM36_R1_ADVANCE //
    &Em36_mv02_br,   // EM36_R1_OPENING //
    &Em36_mv03_br,   // EM36_R1_RETREAT //
    &Em36_mv04_br    // EM36_R1_BITE //
};
// moves by move number (Routine_1)
static CODE_PTR Em36_mv_type00[5] =
{
    &Em36_mv00,   // EM36_R1_IDLE //
    &Em36_mv01,   // EM36_R1_ADVANCE //
    &Em36_mv02,   // EM36_R1_OPENING //
    &Em36_mv03,   // EM36_R1_RETREAT //
    &Em36_mv04    // EM36_R1_BITE //
};
// tentacle routine words [row][random column]; row from Timer2 (Em36_mv00) or Timer3 (Em36_mv03), 0 when the player is near
static ULONG Em36_mv03_set_tbl[8][2] =
{
    { EM36_TENT_STRIKE_WORD, EM36_TENT_STRIKE_WORD },   // 0 //
    { EM36_TENT_GRAB_WORD,   EM36_TENT_GRAB_WORD   },   // 1 //
    { EM36_TENT_STRIKE_WORD, EM36_TENT_STRIKE_WORD },   // 2 //
    { EM36_TENT_GRAB_WORD,   EM36_TENT_STRIKE_WORD },   // 3 //
    { EM36_TENT_GRAB_WORD,   EM36_TENT_STRIKE_WORD },   // 4 //
    { EM36_TENT_GRAB_WORD,   EM36_TENT_GRAB_WORD   },   // 5 //
    { EM36_TENT_GRAB_WORD,   EM36_TENT_GRAB_WORD   },   // 6 //
    { EM36_TENT_STRIKE_WORD, EM36_TENT_GRAB_WORD   }    // 7 //
};
// stagger points per hit type, indexed by Routine_1 - 1
static UCHAR Em36_Dm_cnt[18] =
{
    5,    // 0 //
    5,    // 1 //
    5,    // 2 //
    5,    // 3 //
    14,   // 4 //
    20,   // 5 //
    14,   // 6 //
    20,   // 7 //
    14,   // 8 //
    14,   // 9 //
    14,   // 10 //
    5,    // 11 //
    5,    // 12 //
    20,   // 13 //
    1,    // 14 //
    1,    // 15 //
    20,   // 16 //
    1     // 17 //
};
// Em36_die00 effect path points (x, y, z, pad), joined by straight segments
static SHORT Em36_die_pos_tbl[4][4] =
{
    { 1903, -1046, -2310, 0 },   // 0 //
    { 1703, -2646, -750, 0 },    // 1 //
    { 2393, -546, 1410, 0 },     // 2 //
    { 1443, -2266, 1410, 0 }     // 3 //
};
// scenario routines (none)
static CODE_PTR Em36_sce[] = { };
// player damage reactions
static CODE_PTR Pldamage_Em36_tbl[1] = { &Em36_pldm00 };
// player death animations
static CODE_PTR Pldie_Em36_tbl[1] = { &Em36_pldie00 };
// vertex blend of group 0: vertex index, weight (ONE = full)
static JH_TBL G5a_jh0_tbl[186] =
{
    { 43, ONE },   // 0   //
    { 44, ONE },   // 1   //
    { 161, ONE },  // 2   //
    { 183, ONE },  // 3   //
    { 157, ONE },  // 4   //
    { 158, ONE },  // 5   //
    { 159, ONE },  // 6   //
    { 180, ONE },  // 7   //
    { 178, ONE },  // 8   //
    { 179, ONE },  // 9   //
    { 177, ONE },  // 10  //
    { 176, ONE },  // 11  //
    { 175, ONE },  // 12  //
    { 122, ONE },  // 13  //
    { 123, ONE },  // 14  //
    { 124, ONE },  // 15  //
    { 181, ONE },  // 16  //
    { 125, ONE },  // 17  //
    { 182, ONE },  // 18  //
    { 142, ONE },  // 19  //
    { 141, ONE },  // 20  //
    { 140, ONE },  // 21  //
    { 191, ONE },  // 22  //
    { 187, ONE },  // 23  //
    { 186, ONE },  // 24  //
    { 189, ONE },  // 25  //
    { 190, ONE },  // 26  //
    { 188, ONE },  // 27  //
    { 184, ONE },  // 28  //
    { 185, ONE },  // 29  //
    { 121, 3414 }, // 30  //
    { 156, 3414 }, // 31  //
    { 42, 3414 },  // 32  //
    { 174, 3414 }, // 33  //
    { 139, 3414 }, // 34  //
    { 120, 2730 }, // 35  //
    { 155, 2730 }, // 36  //
    { 41, 2730 },  // 37  //
    { 173, 2730 }, // 38  //
    { 138, 2730 }, // 39  //
    { 85, 2048 },  // 40  //
    { 119, 2048 }, // 41  //
    { 154, 2048 }, // 42  //
    { 40, 2048 },  // 43  //
    { 172, 2048 }, // 44  //
    { 137, 2048 }, // 45  //
    { 103, 2048 }, // 46  //
    { 84, 1366 },  // 47  //
    { 118, 1366 }, // 48  //
    { 153, 1366 }, // 49  //
    { 39, 1366 },  // 50  //
    { 171, 1366 }, // 51  //
    { 136, 1366 }, // 52  //
    { 102, 1366 }, // 53  //
    { 196, 1026 }, // 54  //
    { 195, 1026 }, // 55  //
    { 194, 1026 }, // 56  //
    { 83, 682 },   // 57  //
    { 117, 682 },  // 58  //
    { 152, 682 },  // 59  //
    { 38, 682 },   // 60  //
    { 170, 682 },  // 61  //
    { 135, 682 },  // 62  //
    { 101, 682 },  // 63  //
    { 0, 0 },      // 64  //
    { 1, 0 },      // 65  //
    { 2, 0 },      // 66  //
    { 3, 0 },      // 67  //
    { 4, 0 },      // 68  //
    { 5, 0 },      // 69  //
    { 6, 0 },      // 70  //
    { 7, 0 },      // 71  //
    { 8, 0 },      // 72  //
    { 9, 0 },      // 73  //
    { 10, 0 },     // 74  //
    { 11, 0 },     // 75  //
    { 12, 0 },     // 76  //
    { 13, 0 },     // 77  //
    { 14, 0 },     // 78  //
    { 15, 0 },     // 79  //
    { 16, 0 },     // 80  //
    { 17, 0 },     // 81  //
    { 18, 0 },     // 82  //
    { 19, 0 },     // 83  //
    { 20, 0 },     // 84  //
    { 21, 0 },     // 85  //
    { 22, 0 },     // 86  //
    { 23, 0 },     // 87  //
    { 24, 0 },     // 88  //
    { 25, 0 },     // 89  //
    { 26, 0 },     // 90  //
    { 27, 0 },     // 91  //
    { 28, 0 },     // 92  //
    { 29, 0 },     // 93  //
    { 30, 0 },     // 94  //
    { 31, 0 },     // 95  //
    { 32, 0 },     // 96  //
    { 33, 0 },     // 97  //
    { 34, 0 },     // 98  //
    { 35, 0 },     // 99  //
    { 36, 0 },     // 100 //
    { 37, 0 },     // 101 //
    { 45, 0 },     // 102 //
    { 46, 0 },     // 103 //
    { 47, 0 },     // 104 //
    { 48, 0 },     // 105 //
    { 49, 0 },     // 106 //
    { 50, 0 },     // 107 //
    { 51, 0 },     // 108 //
    { 52, 0 },     // 109 //
    { 53, 0 },     // 110 //
    { 54, 0 },     // 111 //
    { 55, 0 },     // 112 //
    { 56, 0 },     // 113 //
    { 57, 0 },     // 114 //
    { 58, 0 },     // 115 //
    { 59, 0 },     // 116 //
    { 60, 0 },     // 117 //
    { 61, 0 },     // 118 //
    { 62, 0 },     // 119 //
    { 63, 0 },     // 120 //
    { 64, 0 },     // 121 //
    { 65, 0 },     // 122 //
    { 66, 0 },     // 123 //
    { 67, 0 },     // 124 //
    { 68, 0 },     // 125 //
    { 69, 0 },     // 126 //
    { 70, 0 },     // 127 //
    { 71, 0 },     // 128 //
    { 72, 0 },     // 129 //
    { 73, 0 },     // 130 //
    { 74, 0 },     // 131 //
    { 75, 0 },     // 132 //
    { 76, 0 },     // 133 //
    { 77, 0 },     // 134 //
    { 78, 0 },     // 135 //
    { 79, 0 },     // 136 //
    { 80, 0 },     // 137 //
    { 81, 0 },     // 138 //
    { 82, 0 },     // 139 //
    { 92, 0 },     // 140 //
    { 93, 0 },     // 141 //
    { 94, 0 },     // 142 //
    { 95, 0 },     // 143 //
    { 96, 0 },     // 144 //
    { 97, 0 },     // 145 //
    { 98, 0 },     // 146 //
    { 99, 0 },     // 147 //
    { 100, 0 },    // 148 //
    { 109, 0 },    // 149 //
    { 110, 0 },    // 150 //
    { 111, 0 },    // 151 //
    { 112, 0 },    // 152 //
    { 113, 0 },    // 153 //
    { 114, 0 },    // 154 //
    { 115, 0 },    // 155 //
    { 116, 0 },    // 156 //
    { 126, 0 },    // 157 //
    { 127, 0 },    // 158 //
    { 128, 0 },    // 159 //
    { 129, 0 },    // 160 //
    { 130, 0 },    // 161 //
    { 131, 0 },    // 162 //
    { 132, 0 },    // 163 //
    { 133, 0 },    // 164 //
    { 134, 0 },    // 165 //
    { 143, 0 },    // 166 //
    { 144, 0 },    // 167 //
    { 145, 0 },    // 168 //
    { 146, 0 },    // 169 //
    { 147, 0 },    // 170 //
    { 148, 0 },    // 171 //
    { 149, 0 },    // 172 //
    { 150, 0 },    // 173 //
    { 151, 0 },    // 174 //
    { 160, 0 },    // 175 //
    { 162, 0 },    // 176 //
    { 163, 0 },    // 177 //
    { 164, 0 },    // 178 //
    { 165, 0 },    // 179 //
    { 166, 0 },    // 180 //
    { 167, 0 },    // 181 //
    { 168, 0 },    // 182 //
    { 169, 0 },    // 183 //
    { 197, 0 },    // 184 //
    { 198, 0 }     // 185 //
};
// vertex-blend group 0
static JH_HEAD G5a_jh0_head[1] =
{
    { 1, 0, 186, 0, 0, 0, 0, { -2146, -807, 0, 0 }, 0, 0, 0, 0, { 0, 0, 0, 0 }, G5a_jh0_tbl }    // 0 //
};
// vertex blend of group 1: vertex index, weight
static JH_TBL G5a_jh1_tbl[13] =
{
    { 86, 0 },    // 0 //
    { 87, 0 },    // 1 //
    { 88, 0 },    // 2 //
    { 89, 0 },    // 3 //
    { 90, 0 },    // 4 //
    { 91, 0 },    // 5 //
    { 104, 0 },   // 6 //
    { 105, 0 },   // 7 //
    { 106, 0 },   // 8 //
    { 107, 0 },   // 9 //
    { 108, 0 },   // 10 //
    { 193, 0 },   // 11 //
    { 192, 0 }    // 12 //
};
// vertex-blend group 1
static JH_HEAD G5a_jh1_head[1] =
{
    { 1, 3, 13, 0, 0, 0, 0, { -2146, -807, 0, 0 }, 0, 0, 0, 0, { -800, -500, 0, 0 }, G5a_jh1_tbl }    // 0 //
};
// unused
static CHAR Em36_iki[64] =
{
    12,    // 0 //
    23,    // 1 //
    35,    // 2 //
    43,    // 3 //
    51,    // 4 //
    60,    // 5 //
    66,    // 6 //
    71,    // 7 //
    75,    // 8 //
    79,    // 9 //
    82,    // 10 //
    86,    // 11 //
    89,    // 12 //
    92,    // 13 //
    94,    // 14 //
    96,    // 15 //
    97,    // 16 //
    98,    // 17 //
    99,    // 18 //
    100,   // 19 //
    99,    // 20 //
    98,    // 21 //
    97,    // 22 //
    96,    // 23 //
    94,    // 24 //
    92,    // 25 //
    89,    // 26 //
    87,    // 27 //
    85,    // 28 //
    83,    // 29 //
    80,    // 30 //
    78,    // 31 //
    75,    // 32 //
    72,    // 33 //
    68,    // 34 //
    65,    // 35 //
    62,    // 36 //
    58,    // 37 //
    54,    // 38 //
    49,    // 39 //
    44,    // 40 //
    39,    // 41 //
    34,    // 42 //
    29,    // 43 //
    24,    // 44 //
    19,    // 45 //
    13,    // 46 //
    7,     // 47 //
    0,     // 48 //
    -6,    // 49 //
    -15,   // 50 //
    -11,   // 51 //
    -26,   // 52 //
    -30,   // 53 //
    -32,   // 54 //
    -34,   // 55 //
    -35,   // 56 //
    -35,   // 57 //
    -34,   // 58 //
    -31,   // 59 //
    -25,   // 60 //
    -20,   // 61 //
    -10,   // 62 //
    0      // 63 //
};
// mouth routines by Kuchi_r0
static CODE_PTR Em37_K_tbl[6] =
{
    &Em37_K_mv00,   // 0 //
    &Em37_K_mv01,   // 1 //
    &Em37_K_mv02,   // 2 //
    &Em37_K_mv03,   // 3 //
    &Em37_K_mv04,   // 4 //
    &Em37_K_mv05    // 5 //
};
// Em37_K_mv03 curve: morph weight [6] is set to 8000 - value * 24
static SHORT Em37_K_mv03_tbl[110] =
{
    -15, // 0   //
    -30, // 1   //
    -50, // 2   //
    -70, // 3   //
    -60, // 4   //
    -30, // 5   //
    0,   // 6   //
    31,  // 7   //
    64,  // 8   //
    99,  // 9   //
    136, // 10  //
    175, // 11  //
    215, // 12  //
    257, // 13  //
    301, // 14  //
    341, // 15  //
    384, // 16  //
    414, // 17  //
    440, // 18  //
    460, // 19  //
    467, // 20  //
    473, // 21  //
    478, // 22  //
    482, // 23  //
    478, // 24  //
    490, // 25  //
    483, // 26  //
    497, // 27  //
    488, // 28  //
    503, // 29  //
    492, // 30  //
    506, // 31  //
    493, // 32  //
    508, // 33  //
    493, // 34  //
    509, // 35  //
    494, // 36  //
    511, // 37  //
    496, // 38  //
    512, // 39  //
    497, // 40  //
    511, // 41  //
    497, // 42  //
    511, // 43  //
    496, // 44  //
    510, // 45  //
    495, // 46  //
    510, // 47  //
    495, // 48  //
    509, // 49  //
    494, // 50  //
    508, // 51  //
    493, // 52  //
    507, // 53  //
    492, // 54  //
    506, // 55  //
    491, // 56  //
    505, // 57  //
    490, // 58  //
    504, // 59  //
    489, // 60  //
    503, // 61  //
    488, // 62  //
    502, // 63  //
    487, // 64  //
    500, // 65  //
    485, // 66  //
    473, // 67  //
    461, // 68  //
    449, // 69  //
    437, // 70  //
    425, // 71  //
    410, // 72  //
    400, // 73  //
    390, // 74  //
    380, // 75  //
    370, // 76  //
    358, // 77  //
    344, // 78  //
    330, // 79  //
    315, // 80  //
    300, // 81  //
    285, // 82  //
    270, // 83  //
    256, // 84  //
    240, // 85  //
    222, // 86  //
    202, // 87  //
    183, // 88  //
    168, // 89  //
    150, // 90  //
    135, // 91  //
    110, // 92  //
    95,  // 93  //
    80,  // 94  //
    65,  // 95  //
    50,  // 96  //
    38,  // 97  //
    20,  // 98  //
    0,   // 99  //
    0,   // 100 //
    0,   // 101 //
    0,   // 102 //
    0,   // 103 //
    0,   // 104 //
    0,   // 105 //
    0,   // 106 //
    0,   // 107 //
    0,   // 108 //
    0    // 109 //
};

VOID EM_MAIN(ENEMY_WORK* pEm)
{
    SHORT Dir;          // neck yaw to the player (4096 = full turn)
    SVECTOR Sv;         // unused; reserves a stack slot
    PARTS_W* pP_ptr;    // neck part (parts[1])

    if (!StopFlag(STOP_EM))
    {
        if (pEm->Damage_cnt & DAMAGE_CNT_MASK)
        {
            pEm->Damage_cnt--;
        }

        if (EF->Etc_flg & EM36_ETC_DM_TIMER)
        {
            if (EF->Dm_timer0-- <= 0)    // tests the value before the decrement (0 for this UCHAR)
            {
                if (EF->Dm_cnt)
                {
                    EF->Dm_cnt--;
                }
                EF->Dm_timer0 = 15;
                if (!EF->Dm_cnt)
                {
                    EF->Etc_flg &= ~EM36_ETC_DM_TIMER;
                }
            }
        }

        Em36_routine_0[pEm->Routine_0](pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr);

        if (EF->Kuchi_at_timer)
        {
            EF->Kuchi_at_timer--;
        }

        if (!(EF->Etc_flg & EM36_ETC_CORE_FIXED))
        {
            if (!(pEm->Move_cnt & 0xF))
            {
                Em36_core_set_dest(0, 15 - Rnd() % 30, 15 - Rnd() % 30);
            }

            if ((pEm->Move_cnt & 0xF) == 7)
            {
                Em36_core_set_dest(1, 15 - Rnd() % 30, 15 - Rnd() % 30);
            }
        }

        Em36_core_me_mv(pEm, 0);
        Em36_core_me_mv(pEm, 1);

        Em36_mv_quake(pEm);

        Em36_die_wait(pEm);

        Em_seq_sound(pEm);

        Em37_K(pEm, &pEm->pSin_parts_ptr[2]);

        Dir = 0;
        pEm->pEnemy_ptr = (ULONG*)&G.Player;
        Rot_neck_em_n(pEm, pEm->Cdir_y, &Dir);
        Dir &= ANGLE_MASK;
        if (Dir > ANGLE_180)
        {
            Dir -= ANGLE_MASK;    // 0xFFF, not 0x1000
        }
        pP_ptr = pEm->pSin_parts_ptr + 1;
        pP_ptr->Cdir_y += Dir;
        RotMatrix(&pP_ptr->Cdir_x, pP_ptr->M);
        pP_ptr->Cdir_y -= Dir;

        Oba_set_ofs(pEm, &pEm->Pos_x);

        pEm->At_em_no = 0xFF;

        Oba_ck_hit(G.pEnemy[0], pEm);
    }
}

static VOID Em36_after(ENEMY_WORK* pEm)
{
    G5a_Jh_move(pEm);
}

static VOID Em36_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    PARTS_W* pP_ptr;    // part being set up
    PARTS_W* pO_ptr;    // its parent part
    SVECTOR Sv;         // unused; reserves a stack slot
    MATRIX M;           // unused; reserves a stack slot
    *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM36_R1_IDLE, RNO_INIT);

    pEm->Damage_flg = 0;
    pEm->Sce_flg = SCE_FLG_CLEAR;
    pEm->Down_cnt = 0;
    pEm->Damage_cnt = DAMAGE_CNT_NONE;

    // both SYS_WESTERN_VER arms are identical; the if/else ends the CSE path so no G base register stays live below
    if (SysFlag(SYS_WESTERN_VER))
    {
        pEm->Life = 600;
        if (SysFlag(SYS_EASY_MODE))
        {
            pEm->Life = 400;
        }
    }
    else
    {
        pEm->Life = 600;
        if (SysFlag(SYS_EASY_MODE))
        {
            pEm->Life = 400;
        }
    }
    pEm->D_life_u = -126;
    pEm->D_life_c = -126;
    pEm->D_life_d = -126;

    pEm->Cdir_y = 0;

    pP_ptr = pEm->pSin_parts_ptr + 1;
    pEm->Neck_flg = NECK_FLG_DISABLE;
    pEm->Neck_no = 1;
    // neck turn work read by Rot_neck_em_n: N_rot_y yaw offset, Add_dir_y turn step, L_rot_y yaw limit
    PartsNeck(pP_ptr)->N_rot_y = 0;
    PartsNeck(pP_ptr)->N_rot_z = 0;
    PartsNeck(pP_ptr)->Add_dir_y = 8;
    PartsNeck(pP_ptr)->Add_dir_z = 8;
    PartsNeck(pP_ptr)->L_rot_y = 0xD4;
    PartsNeck(pP_ptr)->L_rot_z = 0xD4;

    EF->Kuchi_r0 = 0;
    EF->Kuchi_r1 = 0;
    EF->unused = 0;
    EF->T0 = 0;
    EF->T1 = 0;
    EF->Q0_t = 0;
    EF->Q1_t = 0;
    EF->Q_timer = 0;
    EF->Syoku_flg = 0;
    EF->Kuchi_at_timer = 0;
    pEm->L_pl = 30000;

    Em36_Me[0].Tate = 0;
    Em36_Me[0].Yoko = 0;
    Em36_Me[0].Tate_d = 0;
    Em36_Me[0].Yoko_d = 0;
    Em36_Me[0].Tate_mv = 0;
    Em36_Me[0].Yoko_mv = 0;
    Em36_Me[0].Tate_a = 0;
    Em36_Me[0].Yoko_a = 0;

    Em36_Me[1].Tate = 0;
    Em36_Me[1].Yoko = 0;
    Em36_Me[1].Tate_d = 0;
    Em36_Me[1].Yoko_d = 0;
    Em36_Me[1].Tate_mv = 0;
    Em36_Me[1].Yoko_mv = 0;
    Em36_Me[1].Tate_a = 0;
    Em36_Me[1].Yoko_a = 0;

    pEm->Be_flg |= SC_AT;

    pEm->nOba = 2;
    pEm->Atd[0].Ofs_x = -2000;
    pEm->Atd[0].Ofs_y = -1500;
    pEm->Atd[0].Ofs_z = 0;
    pEm->Atd[0].At_w = 6000;
    pEm->Atd[0].At_h = 1500;
    pEm->Atd[0].At_d = 6000;
    pEm->Atd[0].W = 6000;
    pEm->Atd[0].D = 6000;

    pEm->Atd[1].Ofs_x = 2200;
    pEm->Atd[1].Ofs_y = -1500;
    pEm->Atd[1].Ofs_z = 0;
    pEm->Atd[1].At_w = 1300;
    pEm->Atd[1].At_h = 1500;
    pEm->Atd[1].At_d = 1300;
    pEm->Atd[1].W = 1300;
    pEm->Atd[1].D = 1300;

    pEm->Be_flg |= EM_BE_DYING;

    pEm->Eff_at_r = 0x1644;

    pEm->Be_flg |= (EM_BE_HIT_PART0 | EM_BE_HIT_PART1);

    SetMove(pEm, 0, 0, 0);
    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);

    G.pPldamage_Em[pEm->Id - PLD_COUNT] = EM_PLDM;
    G.pPldie_Em[pEm->Id - PLD_COUNT] = EM_PLDIE;

    pEm->Be_flg |= EM_BE_FALLING;

    Kage_work_set(&pEm->pKage_work, 0, 0xFA00FA0, 0, &pEm->pSin_parts_ptr->Workm.t[0]);

    pEm->pSin_parts_ptr->Be_flg |= PARTS_BE_NO_DRAW;
    if (!G.pEnemy[3]->Pos_y)
    {
        G.pFree_work = (UCHAR*)G5a_Jh_init(pEm, (ULONG)G.pFree_work);
    }

    pEm->pTafter_func = Em36_after;

    pP_ptr = pEm->pSin_parts_ptr + 2;
    pO_ptr = pEm->pSin_parts_ptr;
    pP_ptr->Be_flg = PARTS_BE_PRESENT;

    pP_ptr->pSuper = (ULONG*)&pO_ptr->Workm;
    pP_ptr->pOya_parts = (ULONG*)pO_ptr;
    pP_ptr->Pos_x = 1800;
    pP_ptr->Pos_y = 4500;
    pP_ptr->Pos_z = 0;

    pP_ptr = pEm->pSin_parts_ptr + 3;
    pO_ptr = pEm->pSin_parts_ptr;
    pP_ptr->Be_flg = PARTS_BE_PRESENT;
    pP_ptr->pSuper = (ULONG*)&pO_ptr->Workm;
    pP_ptr->pOya_parts = (ULONG*)pO_ptr;
    pP_ptr->Pos_x = 800;
    pP_ptr->Pos_y = 500;
    pP_ptr->Pos_z = 0;

    pP_ptr = pEm->pSin_parts_ptr + 4;
    pO_ptr = pEm->pSin_parts_ptr + 2;
    pP_ptr->Be_flg = PARTS_BE_PRESENT;
    pP_ptr->pSuper = (ULONG*)&pO_ptr->Workm;
    pP_ptr->pOya_parts = (ULONG*)pO_ptr;
    pP_ptr->Pos_x = 1698;
    pP_ptr->Pos_y = -1398;
    pP_ptr->Pos_z = 0;

    pP_ptr = pEm->pSin_parts_ptr + 5;
    pP_ptr->Be_flg = PARTS_BE_PRESENT;
    pP_ptr->pSuper = (ULONG*)&pO_ptr->Workm;
    pP_ptr->pOya_parts = (ULONG*)pO_ptr;
    pP_ptr->Pos_x = 1432;
    pP_ptr->Pos_y = -2691;
    pP_ptr->Pos_z = 1023;

    pP_ptr = pEm->pSin_parts_ptr + 6;
    pP_ptr->Be_flg = PARTS_BE_PRESENT;
    pP_ptr->pSuper = (ULONG*)&pO_ptr->Workm;
    pP_ptr->pOya_parts = (ULONG*)pO_ptr;
    pP_ptr->Pos_x = 1430;
    pP_ptr->Pos_y = -2284;
    pP_ptr->Pos_z = -2078;

    pP_ptr = pEm->pSin_parts_ptr + 2;
    ((SHORT*)pP_ptr->pSa_dat_head)[6] = 0;
    ((SHORT*)pP_ptr->pSa_dat_head)[8] = 0;
    Sa_parts_allmv(pEm, pP_ptr);

    pEm->Routine_1 = EM36_R1_OPENING;
}

static VOID Em36_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Em36_Move_type[pEm->Type & EM_TYPE_MOVE_MASK](pEm, Kan, Seq);
}

static VOID Em36_Move_type00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if ((EF->Etc_flg & (EM36_ETC_ROUTINE_BUSY | EM36_ETC_DYING)) == EM36_ETC_DYING)
    {
        *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_DIE, RNO_INIT, RNO_INIT);
        return;
    }

    Em36_mv_br_type00[pEm->Routine_1](pEm);

    Em36_mv_type00[pEm->Routine_1](pEm, Kan, Seq);
}

static VOID Em36_mv00_br(ENEMY_WORK* pEm)
{
    ULONG LL;    // distance to the player
    SHORT Ck;    // Goto00_ck result: 0 when the player is within 0x80 of straight ahead
    LL = pEm->L_pl;

    Ck = Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x80);

    if (pEm->Pos_x > 9000 && LL < 6000 && !Ck && !G.Player.Damage_cnt && G.Player.Life <= 0 && !(EF->Etc_flg & EM36_ETC_DYING))
    {
        *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM36_R1_BITE, RNO_INIT);
        Pl_life_down(500, 0);
        G.Player.Damage_cnt |= DAMAGE_CNT_HOLD;
        EF->Kuchi_r0 = 4;
        EF->Kuchi_r1 = 0;
        G.System_flg |= SYS_DIE_BLOOD;
    }
}

static VOID Em36_mv00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    ULONG i;
    ULONG j;           // tentacle index (bit number in Syoku_flg)
    UCHAR Ok_no[4];    // indices of free tentacles
    UCHAR Ok_num;      // entries in Ok_no
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, 0, 0, 31);
        pEm->Routine_2 = EM36_IDLE_LOOP;

        pEm->Timer0 = (Rnd() & 0x1F) + 120;
        pEm->Timer3 = 0;

        if (pEm->Pos_x < 8000 || pEm->L_pl > 11000)
        {
            i = 4;
            j = 0;
            Ok_num = 0;
            do
            {
                if (!((EF->Syoku_flg >> j) & 1))
                {
                    if (!((EF->Syoku_flg >> (j + 4)) & 1))
                    {
                        Ok_no[Ok_num] = j;
                        Ok_num++;
                    }
                }

                j++;
            } while (--i);

            if (Ok_num == 4)
            {
                *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM36_R1_ADVANCE, RNO_INIT);
                break;
            }
            pEm->Timer3 = 1;
            pEm->Timer0 = 10;
        }

        pEm->Timer2 = (Rnd() >> (Rnd() & 3)) & 7;    // row of Em36_mv03_set_tbl
        if (pEm->L_pl < 7000)
        {
            pEm->Timer2 = 0;
        }

    case EM36_IDLE_LOOP:
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x80))
        {
            if (Rnd() & 3)
            {
                Snd_se_enem(9, pEm);
            }
        }

        if (!(pEm->Timer0 & 0xF) && !(pEm->Timer3 & 1))
        {
            i = 4;
            j = 0;
            Ok_num = 0;
            do
            {
                if (!((EF->Syoku_flg >> j) & 1))
                {
                    if (!((EF->Syoku_flg >> (j + 4)) & 1))
                    {
                        Ok_no[Ok_num] = j;
                        Ok_num++;
                    }
                }

                j++;
            } while (--i);

            if (Ok_num)
            {
                if (pEm->L_pl < 7000)
                {
                    pEm->Timer2 = 0;
                }
                Em36_set_em37_1set(Ok_no[Rnd() % Ok_num], Em36_mv03_set_tbl[(SCHAR)pEm->Timer2][(Rnd() >> (Rnd() & 3)) & 1]);
            }
        }

        if (pEm->Timer0)
        {
            pEm->Timer0--;

            if (pEm->Timer0)
            {
                break;
            }
        }
        pEm->Timer3 |= 1;

        i = 4;
        j = 0;
        Ok_num = 0;
        do
        {
            if (!((EF->Syoku_flg >> j) & 1))
            {
                if ((EF->Syoku_flg >> (j + 4)) & 1)
                {
                    Ok_num++;
                }
            }

            j++;
        } while (--i);

        if (!Ok_num)
        {
            *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM36_R1_RETREAT, RNO_INIT);

            if ((Rnd() & 3) && pEm->Pos_x < 10000)
            {
                *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM36_R1_ADVANCE, RNO_INIT);
            }

            if (pEm->L_pl > 10000)
            {
                *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM36_R1_ADVANCE, RNO_INIT);
            }

            if (pEm->Pos_x > 9000 && !(Rnd() & 1))
            {
                *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM36_R1_RETREAT, RNO_INIT);
            }

            if (pEm->Pos_x < 7000 && !(Rnd() & 1))
            {
                *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM36_R1_ADVANCE, RNO_INIT);
            }
        }
    }
}

static VOID Em36_mv01_br(ENEMY_WORK* pEm)
{
}

static VOID Em36_mv01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    // tentacle activation order, one permutation per row
    UCHAR Em36_mv01[4][4] =
    {
        { 0, 2, 1, 3 },   // 0 //
        { 1, 2, 3, 0 },   // 1 //
        { 3, 0, 2, 1 },   // 2 //
        { 3, 1, 2, 0 }    // 3 //
    };

    EF->Etc_flg |= EM36_ETC_ROUTINE_BUSY;

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, 5, 0, 31);
        pEm->Routine_2 = EM36_ADV_MOVE;

        Em36_set_em37_all(SetActorState(EM_R0_MOVE, EM37_R1_SWING, RNO_INIT));

        Snd_se_enem(10, pEm);

        pEm->Timer3 = (Rnd() >> (Rnd() & 3)) & 3;

    case EM36_ADV_MOVE:
        if (!pEm->Move_cnt)
        {
            Em36_set_em37_1set(Em36_mv01[pEm->Timer3][0], SetActorState(EM_R0_MOVE, EM37_R1_SWING, RNO_INIT));
        }

        if (pEm->Move_cnt == 7)
        {
            Em36_set_em37_1set(Em36_mv01[pEm->Timer3][1], SetActorState(EM_R0_MOVE, EM37_R1_SWING, RNO_INIT));
        }

        if (pEm->Move_cnt == 10)
        {
            Em36_set_em37_1set(Em36_mv01[pEm->Timer3][2], SetActorState(EM_R0_MOVE, EM37_R1_SWING, RNO_INIT));
        }

        if (pEm->Move_cnt == 15)
        {
            Em36_set_em37_1set(Em36_mv01[pEm->Timer3][3], SetActorState(EM_R0_MOVE, EM37_R1_SWING, RNO_INIT));
        }

        if (pEm->Move_cnt == 55)
        {
            Em36_set_em37_1set(Em36_mv01[pEm->Timer3][0], SetActorState(EM_R0_MOVE, EM37_R1_SWING, EM37_SWING_SHAKE));

            Em36_set_em37_1set(Em36_mv01[pEm->Timer3][2], SetActorState(EM_R0_MOVE, EM37_R1_SWING, EM37_SWING_SHAKE));

            Snd_se_enem(9, pEm);
        }

        if (pEm->Move_cnt == 61)
        {
            Em36_set_em37_1set(Em36_mv01[pEm->Timer3][1], SetActorState(EM_R0_MOVE, EM37_R1_SWING, EM37_SWING_SHAKE));

            Em36_set_em37_1set(Em36_mv01[pEm->Timer3][3], SetActorState(EM_R0_MOVE, EM37_R1_SWING, EM37_SWING_SHAKE));
        }

        if (pEm->Move_cnt == 90)
        {
            Snd_se_enem(11, pEm);
        }

        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        pEm->Spd_x += pEm->Spd_x >> 1;
        pEm->Routine_2 += JointMove(pEm, Kan, Seq, JOINT_FWD, 0x80);

        if (pEm->Pos_x < 12000)
        {
            Add_speedXZ(pEm, 0);
        }

        break;

    case EM36_ADV_END_INIT:
        SetMove(pEm, 2, 0, 31);
        pEm->Routine_2 = EM36_ADV_END;

        Snd_se_enem(10, pEm);

    case EM36_ADV_END:
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x80);
        if (pEm->Move_cnt == 85)    // ends on frame 85, not on the JointMove result
        {
            *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM36_R1_IDLE, RNO_INIT);

            EF->Etc_flg &= ~EM36_ETC_ROUTINE_BUSY;
        }

        if (pEm->Move_cnt == 25)
        {
            Em36_set_em37_1set(Em36_mv01[pEm->Timer3][0], SetActorState(EM_R0_MOVE, EM37_R1_SWING, EM37_SWING_REGROW));

            Em36_set_em37_1set(Em36_mv01[pEm->Timer3][2], SetActorState(EM_R0_MOVE, EM37_R1_SWING, EM37_SWING_REGROW));

            Snd_se_enem(9, pEm);
        }
        if (pEm->Move_cnt == 15)
        {
            Em36_set_em37_1set(Em36_mv01[pEm->Timer3][1], SetActorState(EM_R0_MOVE, EM37_R1_SWING, EM37_SWING_REGROW));

            Em36_set_em37_1set(Em36_mv01[pEm->Timer3][3], SetActorState(EM_R0_MOVE, EM37_R1_SWING, EM37_SWING_REGROW));
        }
    }
}

static VOID Em36_mv02_br(ENEMY_WORK* pEm)
{
}

static VOID Em36_mv02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    PARTS_W* pP_ptr;     // body part or tentacle part
    ENEMY_WORK* pKem;    // tentacle (EM37) being commanded
    GLOBAL* pG;          // alias of G
    LONG Ck;             // parts[0] height change, scaled into morph weight [8] of parts[2]
    pG = &G;

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, 1, 0, 31);
        pEm->Neck_flg &= ~NECK_FLG_LOCK_BODY_YAW;
        pP_ptr = pEm->pSin_parts_ptr + 2;
        ((SHORT*)pP_ptr->pSa_dat_head)[6] = 0;
        ((SHORT*)pP_ptr->pSa_dat_head)[8] = 0;
        ((SHORT*)pP_ptr->pSa_dat_head)[10] = 0;
        ((SHORT*)pP_ptr->pSa_dat_head)[12] = 0;

        if (pEm->Sce_free0 & 1)
        {
            pEm->Routine_2 = EM36_OPEN_TENT_OUT;
            pEm->Be_flg &= ~EM_BE_DYING;

            pEm->Pos_x = -9000;
            pEm->Pos_z = -23400;
            pEm->Timer0 = 0;

            pP_ptr = pEm->pSin_parts_ptr;
            Em36_pos_y = pP_ptr->Pos_y;

            EF->Kuchi_r0 = 3;
            EF->Kuchi_r1 = 0;

            Snd_se_enem(10, pEm);
        }

        break;

    case EM36_OPEN_TENT_OUT:
        pEm->Timer0++;

        if (pEm->Timer0 == 10)
        {
            pKem = pG->pEnemy[3];
            pKem->Routine_2 = EM37_BOOT_START;
            pP_ptr = pKem->pSin_parts_ptr;
            pP_ptr->Size_x = 0;
        }
        if (pEm->Timer0 == 30)
        {
            pKem = pG->pEnemy[5];
            pKem->Routine_2 = EM37_BOOT_START;
            pP_ptr = pKem->pSin_parts_ptr;
            pP_ptr->Size_x = 0;
        }
        if (pEm->Timer0 == 40)
        {
            pKem = pG->pEnemy[6];
            pKem->Routine_2 = EM37_BOOT_START;
            pP_ptr = pKem->pSin_parts_ptr;
            pP_ptr->Size_x = 0;

            Snd_se_enem(9, pEm);
        }

        if (pEm->Timer0 == 90)
        {
            pEm->Routine_2 = EM36_OPEN_SLIDE;

            pKem = pG->pEnemy[3];
            pKem->Routine_2 = EM37_BOOT_SHAKE;
            pKem = pG->pEnemy[4];
            pKem->Routine_2 = EM37_BOOT_SHAKE;
            pKem = pG->pEnemy[5];
            pKem->Routine_2 = EM37_BOOT_SHAKE;
            pKem = pG->pEnemy[6];
            pKem->Routine_2 = EM37_BOOT_SHAKE;

            Snd_se_enem(11, pEm);

            Snd_se_enem(10, pEm);
        }
        break;

    case EM36_OPEN_SLIDE:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        pEm->Routine_2 += JointMove(pEm, Kan, Seq, JOINT_FWD, 0x80);
        Add_speedXZ(pEm, 0);

        pP_ptr = pEm->pSin_parts_ptr;
        Ck = pP_ptr->Pos_y - Em36_pos_y;

        Ck = (ULONG)(Ck * 8830) >> 12;    // the cast makes this a logical shift; EM36_OPEN_ADVANCE shifts arithmetically

        ((SHORT*)pP_ptr[2].pSa_dat_head)[8] = Ck;

        break;

    case EM36_OPEN_MOT3_INIT:
        pEm->Timer0 = 0;
        pEm->Routine_2 = EM36_OPEN_MOT3;
        SetMove(pEm, 3, 0, 31);

        Snd_se_enem(9, pEm);

    case EM36_OPEN_MOT3:
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x80);

        if (pEm->Timer0 == 30)
        {
            pKem = pG->pEnemy[3];
            pKem->Routine_2 = EM37_BOOT_SHRINK;
            pKem = pG->pEnemy[4];
            pKem->Routine_2 = EM37_BOOT_SHRINK;
            pKem = pG->pEnemy[5];
            pKem->Routine_2 = EM37_BOOT_SHRINK;
            pKem = pG->pEnemy[6];
            pKem->Routine_2 = EM37_BOOT_SHRINK;

            Snd_se_enem(0, pEm);
        }

        pEm->Timer0++;

        if (pEm->Timer0 == 90)
        {
            pEm->Routine_2 = EM36_OPEN_ATTACK;
            pEm->Timer0 = 0;

            Snd_se_enem(10, pEm);
        }
        break;

    case EM36_OPEN_ATTACK:
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x80);

        if (pEm->Timer0 == 20)
        {
            pKem = pG->pEnemy[3];
            *(LONG*)&pKem->Routine_0 = SetActorState(EM_R0_MOVE, EM37_R1_WHIP, RNO_INIT);

            Snd_se_enem(0, pEm);
        }

        if (pEm->Timer0 == 40)
        {
            pKem = pG->pEnemy[4];
            *(LONG*)&pKem->Routine_0 = SetActorState(EM_R0_MOVE, EM37_R1_WHIP, RNO_INIT);

            Snd_se_enem(0, pEm);
        }

        if (pEm->Timer0 == 45)
        {
            pKem = pG->pEnemy[5];
            *(LONG*)&pKem->Routine_0 = SetActorState(EM_R0_MOVE, EM37_R1_WHIP, RNO_INIT);

            Snd_se_enem(0, pEm);
        }

        if (pEm->Timer0 == 56)
        {
            pKem = pG->pEnemy[6];
            *(LONG*)&pKem->Routine_0 = SetActorState(EM_R0_MOVE, EM37_R1_WHIP, RNO_INIT);

            Snd_se_enem(0, pEm);
        }

        pEm->Timer0++;

        if (pEm->Timer0 == 110)
        {
            pEm->Routine_2 = EM36_OPEN_ADVANCE;
            pEm->Timer0 = 0;
            SetMove(pEm, 4, 0, 31);

            pKem = pG->pEnemy[3];
            pKem->Routine_2 = EM37_WHIP_SHAKE;
            pKem = pG->pEnemy[4];
            pKem->Routine_2 = EM37_WHIP_SHAKE;
            pKem = pG->pEnemy[5];
            pKem->Routine_2 = EM37_WHIP_SHAKE;
            pKem = pG->pEnemy[6];
            pKem->Routine_2 = EM37_WHIP_SHAKE;

            Snd_se_enem(11, pEm);
        }

        break;

    case EM36_OPEN_ADVANCE:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        pEm->Routine_2 += JointMove(pEm, Kan, Seq, JOINT_FWD, 0x80);
        Add_speedXZ(pEm, 0);

        pP_ptr = pEm->pSin_parts_ptr;
        Ck = pP_ptr->Pos_y - Em36_pos_y;

        if (Ck)
        {
            Ck = (Ck * 8830) >> 12;
        }

        ((SHORT*)pP_ptr[2].pSa_dat_head)[8] = Ck;

        break;

    case EM36_OPEN_MOT2_INIT:
        pP_ptr = pEm->pSin_parts_ptr + 2;
        ((SHORT*)pP_ptr->pSa_dat_head)[8] = 0;

        SetMove(pEm, 2, 0, 31);
        pEm->Routine_2 = EM36_OPEN_MOT2;

        pKem = pG->pEnemy[3];
        pKem->Routine_2 = EM37_WHIP_RETRACT;
        pKem = pG->pEnemy[4];
        pKem->Routine_2 = EM37_WHIP_RETRACT;
        pKem = pG->pEnemy[5];
        pKem->Routine_2 = EM37_WHIP_RETRACT;
        pKem = pG->pEnemy[6];
        pKem->Routine_2 = EM37_WHIP_RETRACT;

        Snd_se_enem(10, pEm);

    case EM36_OPEN_MOT2:
        pEm->Routine_2 += JointMove(pEm, Kan, Seq, JOINT_FWD, 0x80);
        break;

    case EM36_OPEN_IDLE_INIT:
        SetMove(pEm, 0, 0, 31);
        pEm->Routine_2 = EM36_OPEN_IDLE;
        pEm->Timer0 = 0;

        Snd_se_enem(9, pEm);

    case EM36_OPEN_IDLE:
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x80);

        if (pEm->Timer0 == 20)
        {
            pKem = pG->pEnemy[3];
            *(LONG*)&pKem->Routine_0 = SetActorState(EM_R0_MOVE, EM37_R1_SWAY, RNO_INIT);

            Snd_se_enem(0, pEm);
        }

        if (pEm->Timer0 == 35)
        {
            pKem = pG->pEnemy[5];
            *(LONG*)&pKem->Routine_0 = SetActorState(EM_R0_MOVE, EM37_R1_SWAY, RNO_INIT);

            Snd_se_enem(0, pEm);
        }

        if (pEm->Timer0 == 40)
        {
            pKem = pG->pEnemy[4];
            *(LONG*)&pKem->Routine_0 = SetActorState(EM_R0_MOVE, EM37_R1_SWAY, RNO_INIT);

            Snd_se_enem(0, pEm);
        }

        if (pEm->Timer0 == 50)
        {
            pKem = pG->pEnemy[6];
            *(LONG*)&pKem->Routine_0 = SetActorState(EM_R0_MOVE, EM37_R1_SWAY, RNO_INIT);

            Snd_se_enem(0, pEm);
        }

        pEm->Timer0++;

        if (pEm->Timer0 == 110)
        {
            pEm->Routine_2 = EM36_OPEN_FLAIL_INIT;
        }
        break;

    case EM36_OPEN_FLAIL_INIT:
        SetMove(pEm, 2, 0, 31);
        pEm->Routine_2 = EM36_OPEN_FLAIL;

        pKem = pG->pEnemy[3];
        *(LONG*)&pKem->Routine_0 = SetActorState(EM_R0_MOVE, EM37_R1_SWAY, EM37_SWAY_ALT_SETUP);

        pKem = pG->pEnemy[5];
        *(LONG*)&pKem->Routine_0 = SetActorState(EM_R0_MOVE, EM37_R1_SWAY, EM37_SWAY_ALT_SETUP);

        Snd_se_enem(10, pEm);

    case EM36_OPEN_FLAIL:
        pEm->Routine_2 += JointMove(pEm, Kan, Seq, JOINT_FWD, 0x80);
        break;

    case EM36_OPEN_END_INIT:
        SetMove(pEm, 0, 0, 31);
        pEm->Routine_2 = EM36_OPEN_END;

        EF->Kuchi_r0 = 0;
        EF->Kuchi_r1 = 0;

        pEm->Timer0 = 60;

        Snd_se_enem(9, pEm);

        Em36_set_em37_all(SetActorState(EM_R0_MOVE, EM37_R1_SHRINK, RNO_INIT));

    case EM36_OPEN_END:
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x80);

        if ((USHORT)pEm->Timer0-- != 0)    // tests the value before the decrement
        {
            break;
        }

        *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM36_R1_ADVANCE, RNO_INIT);

        pEm->Neck_flg = 0;

        Snd_se_enem(10, pEm);

        Snd_se_enem(9, pEm);
    }
}

static VOID Em36_mv03_br(ENEMY_WORK* pEm)
{
}

static VOID Em36_mv03(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    ULONG i;
    ULONG j;           // tentacle index (bit number in Syoku_flg)
    UCHAR Ok_no[4];    // indices of free tentacles
    UCHAR Ok_num;      // entries in Ok_no
    EF->Etc_flg |= EM36_ETC_ROUTINE_BUSY;

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, 2, 0, 31);
        pEm->Routine_2 = EM36_RETREAT_LOOP;

        pEm->Timer0 = 0;
        pEm->Timer2 = 0;

        Snd_se_enem(11, pEm);

        pEm->Timer1 = 0;
        pEm->Timer3 = (Rnd() >> (Rnd() & 3)) & 7;

    case EM36_RETREAT_LOOP:
        if (!*(SCHAR*)&pEm->Timer2)
        {
            pEm->Timer0++;
            if (pEm->Timer0 == 50)
            {
                pEm->Timer2 |= 1;
                Snd_se_enem(11, pEm);
            }
        }
        if ((SCHAR)pEm->Timer2 == 1)
        {
            pEm->Timer0--;
            if (!pEm->Timer0)
            {
                pEm->Timer2 = 2;
                Snd_se_enem(10, pEm);
            }
        }

        pEm->Spd_x = pEm->Timer0;

        if (pEm->Pos_x > 4000)
        {
            pEm->Pos_x -= pEm->Timer0;
        }

        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x80))
        {
            *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM36_R1_IDLE, RNO_INIT);

            EF->Etc_flg &= ~EM36_ETC_ROUTINE_BUSY;
        }

        if (!(pEm->Timer1 & 0x1F))
        {
            i = 4;
            j = 0;
            Ok_num = 0;
            do
            {
                if (!((EF->Syoku_flg >> j) & 1))
                {
                    if (!((EF->Syoku_flg >> (j + 4)) & 1))
                    {
                        Ok_no[Ok_num] = j;
                        Ok_num++;
                    }
                }

                j++;
            } while (--i);

            if (Ok_num)
            {
                if (pEm->L_pl < 7000)
                {
                    pEm->Timer3 = 0;
                }
                Em36_set_em37_1set(Ok_no[Rnd() % Ok_num], Em36_mv03_set_tbl[pEm->Timer3][(Rnd() >> (Rnd() & 3)) & 1]);
            }
        }

        pEm->Timer1++;
    }
}

static VOID Em36_mv04_br(ENEMY_WORK* pEm)
{
}

static VOID Em36_mv04(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    SVECTOR Sv0;        // random effect offset
    PARTS_W* pP_ptr;    // parts[4] for the effects, then parts[2]
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, 9, 0, 7);
        pEm->Routine_2 = EM36_BITE_PLAY;

        G.Player.pEnemy_ptr = (ULONG*)pEm;
        Set_base_pos(&G.Player, Kan, Seq, JOINT_FWD);

        *(LONG*)&G.Player.Routine_0 = SetActorState(PL_R0_EM_DIE, PL_R1_EMDM_0, RNO_INIT);
        G.Player.pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
        G.Player.pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;

        G.Player.Damage_cnt |= DAMAGE_CNT_HOLD;
        pEm->Damage_cnt |= DAMAGE_CNT_HOLD;

        pEm->Be_flg |= EM_BE_GRAPPLE_OK;
        G.Player.Be_flg |= (EM_BE_DYING | EM_BE_GRAPPLE_OK);

        G.Player.Timer1 = pEm->Cdir_y + ANGLE_180;

        Snd_se_enem(6, pEm);

    case EM36_BITE_PLAY:
        if (pEm->Move_cnt == 10)
        {
            Snd_se_enem(7, pEm);
        }

        if (pEm->Move_cnt >= 16 && pEm->Move_cnt < 30)
        {
            pP_ptr = pEm->pSin_parts_ptr + 4;
            Sv0.vx = 0x100 - (Rnd() << 1);
            Sv0.vy = 0x100 - (Rnd() << 1);
            Sv0.vz = 0x100 - (Rnd() << 1);
            EspCall(0x00, Rnd() & 1, 0, (Rnd() << 3) + 0x17D0, pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
        }

        Null_pos_set(pEm, Kan, Seq, JOINT_FWD);
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200))
        {
            pEm->Routine_2 = EM36_BITE_CHEW_INIT;
        }
        break;

    case EM36_BITE_CHEW_INIT:
        SetMove(pEm, 2, 0, 7);
        pEm->Routine_2 = EM36_BITE_CHEW;

        Snd_se_enem(10, pEm);

        pEm->Timer1 = 150;

    case EM36_BITE_CHEW:
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);

        if (pEm->Timer1)
        {
            pEm->Timer1--;
        }

        pP_ptr = pEm->pSin_parts_ptr + 2;
        if (!pEm->Timer1 && ((SHORT*)pP_ptr->pSa_dat_head)[6] < 6000)
        {
            EF->Kuchi_r0 = 0;
            EF->Kuchi_r1 = 0;
        }
    }
}

static VOID Em36_mv05_br(ENEMY_WORK* pEm)
{
}

static VOID Em36_mv05(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
}

static VOID Em36_mv06_br(ENEMY_WORK* pEm)
{
}

static VOID Em36_mv06(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
}

static VOID Em36_mv07_br(ENEMY_WORK* pEm)
{
}

static VOID Em36_mv07(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
}

static VOID Em36_mv08_br(ENEMY_WORK* pEm)
{
}

static VOID Em36_mv08(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
}

static VOID Em36_mv09_br(ENEMY_WORK* pEm)
{
}

static VOID Em36_mv09(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
}

static VOID Em36_firedm(ENEMY_WORK* pEm)
{
    SVECTOR Sv0;        // effect offset: weapon hit point relative to parts[2]
    PARTS_W* pP_ptr;    // parts[2]
    pP_ptr = pEm->pSin_parts_ptr + 2;
    Sv0.vx = G.Wep_hit_pos.vx - pP_ptr->Workm.t[0];
    Sv0.vy = G.Wep_hit_pos.vy - pP_ptr->Workm.t[1];
    Sv0.vz = G.Wep_hit_pos.vz - pP_ptr->Workm.t[2];
    EspCall(0x05, 4, 0, 0x2710, pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
    EspCall(0x04, 7, 1, ONE | (Rnd() << 2), pEm->Cdir_y, &pP_ptr->Workm, &Sv0);

    Sv0.vx += 800;
    EspCall(0x05, 4, 0, 0x2710, pEm->Cdir_y, &pP_ptr->Workm, &Sv0);

    Sv0.vx -= 800;
    EspCall(0x05, 4, 0, (Rnd() << 2) + 8000, pEm->Cdir_y, &pP_ptr->Workm, &Sv0);

    Sv0.vz -= 812;
    Sv0.vy += 0x100 - (Rnd() << 1);
    EspCall(0x05, 4, 0, (Rnd() << 2) + 8000, pEm->Cdir_y, &pP_ptr->Workm, &Sv0);

    Sv0.vz -= 412;
    Sv0.vy += 0x100 - (Rnd() << 1);
    EspCall(0x05, 4, 0, (Rnd() << 2) + 4000, pEm->Cdir_y, &pP_ptr->Workm, &Sv0);

    Sv0.vz += 2036;
    Sv0.vy += 0x100 - (Rnd() << 1);
    EspCall(0x05, 4, 0, (Rnd() << 2) + 8000, pEm->Cdir_y, &pP_ptr->Workm, &Sv0);

    Sv0.vz += 412;
    Sv0.vy += 0x100 - (Rnd() << 1);
    EspCall(0x05, 4, 0, (Rnd() << 2) + 4000, pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
}

static VOID Em36_ryudm(ENEMY_WORK* pEm)
{
    SVECTOR Sv0;        // effect offset: weapon hit point relative to parts[2]
    PARTS_W* pP_ptr;    // parts[2]
    pP_ptr = pEm->pSin_parts_ptr + 2;
    Sv0.vx = G.Wep_hit_pos.vx - pP_ptr->Workm.t[0];
    Sv0.vy = G.Wep_hit_pos.vy - pP_ptr->Workm.t[1];
    Sv0.vz = G.Wep_hit_pos.vz - pP_ptr->Workm.t[2];
    EspCall(0x04, 7, 1, (Rnd() << 2) + 10096, pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
    Sv0.vx += 800;
    EspCall(0x04, 7, 1, (Rnd() << 2) + 10000, pEm->Cdir_y, &pP_ptr->Workm, &Sv0);

    Sv0.vx -= 800;
    Sv0.vz -= 612;
    EspCall(0x04, 7, 1, (Rnd() << 2) + 8000, pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
    Sv0.vz += 1224;
    Sv0.vy += 0x100 - (Rnd() << 1);
    EspCall(0x04, 7, 1, (Rnd() << 2) + 8000, pEm->Cdir_y, &pP_ptr->Workm, &Sv0);

    Sv0.vz += (Rnd() << 1) - 868;
    Sv0.vy += 0x100 - (Rnd() << 1);
    EspCall(0x04, 7, 1, (Rnd() << 2) + 6000, pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
    Sv0.vz += 0x100 - (Rnd() << 1);
    Sv0.vy += 0x100 - (Rnd() << 1);
    EspCall(0x04, 7, 1, (Rnd() << 2) + 6000, pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
}

static VOID Em36_bomdm(ENEMY_WORK* pEm)
{
    SVECTOR Sv0;        // effect offset: weapon hit point relative to parts[2]
    PARTS_W* pP_ptr;    // parts[2]
    pP_ptr = pEm->pSin_parts_ptr + 2;
    Sv0.vx = G.Wep_hit_pos.vx - pP_ptr->Workm.t[0];
    Sv0.vy = G.Wep_hit_pos.vy - pP_ptr->Workm.t[1];
    Sv0.vz = G.Wep_hit_pos.vz - pP_ptr->Workm.t[2];
    EspCall(0x05, 4, 0, 0x2710, pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
    EspCall(0x04, 7, 1, (Rnd() << 2) + ONE, pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
}

static VOID Em36_spdm(ENEMY_WORK* pEm)
{
    SVECTOR Sv;         // effect offset with random jitter
    PARTS_W* pP_ptr;    // parts[0], then parts[1]
    pP_ptr = pEm->pSin_parts_ptr;
    Sv.vx = 0x1091 - (Rnd() << 1);
    Sv.vy = 0x934 - (Rnd() << 1);
    Sv.vz = 0x100 - (Rnd() << 1);
    EspCall(0x06, 0, 0, (Rnd() << 2) + 0x2838, pEm->Cdir_y, &pP_ptr->Workm, &Sv);
    EspCall(0x04, 7, 1, (Rnd() << 2) + 6000, pEm->Cdir_y, &pP_ptr->Workm, &Sv);
    Sv.vx = 0x1091 - (Rnd() << 1);
    Sv.vy = 0xEAC - (Rnd() << 1);
    Sv.vz = 0x510 - (Rnd() << 1);
    EspCall(0x06, 0, 0, (Rnd() << 2) + 0x2838, pEm->Cdir_y, &pP_ptr->Workm, &Sv);
    Sv.vx = 0xD71 - (Rnd() << 1);
    Sv.vy = 0xB28 - (Rnd() << 1);
    Sv.vz = -0x450 - (Rnd() << 1);
    EspCall(0x06, 0, 0, (Rnd() << 2) + 0x2838, pEm->Cdir_y, &pP_ptr->Workm, &Sv);
    EspCall(0x04, 7, 1, (Rnd() << 2) + 6000, pEm->Cdir_y, &pP_ptr->Workm, &Sv);
    Sv.vx = 0x6CD - (Rnd() << 1);
    Sv.vy = 0x2F4 - (Rnd() << 1);
    Sv.vz = 0xC4 - (Rnd() << 1);
    EspCall(0x06, 0, 0, (Rnd() << 2) + 0x2838, pEm->Cdir_y, &pP_ptr->Workm, &Sv);

    pP_ptr = pEm->pSin_parts_ptr + 1;
    Sv.vx = 0x6B8 - (Rnd() << 1);
    Sv.vy = 0x2F4 - (Rnd() << 1);
    Sv.vz = 0xC4 - (Rnd() << 1);
    EspCall(0x06, 0, 0, (Rnd() << 2) + 0x1A28, pEm->Cdir_y, &pP_ptr->Workm, &Sv);
    EspCall(0x04, 7, 1, (Rnd() << 2) + 4000, pEm->Cdir_y, &pP_ptr->Workm, &Sv);
}

static VOID Em36_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    SVECTOR Sv;     // player facing vector
    SVECTOR Sv0;    // effect position on the front
    SHORT Ck;       // direction from the creature to the player (effect angle)
    MATRIX M;       // rotation of the player's facing
    ULONG Hit;      // 1 when the hit point has z in -24000..-22500

    if (!pEm->Routine_2)
    {
        Hit = 0;

        Sv.vx = 0;
        Sv.vy = G.Player.Cdir_y;
        Sv.vz = 0;
        RotMatrix(&Sv, &M);
        Sv.vx = ONE;
        Sv.vy = 0;
        ApplyMatrixSV(&M, &Sv, &Sv);

        if (Sv.vx < -64 && pEm->Routine_1 != ITEM_16 && (pEm->Routine_1 < ITEM_09 || pEm->Routine_1 > ITEM_12))
        {
            Sv0.vz = (Sv.vz * (pEm->Pos_x - -(-G.Player.Pos_x + 3183))) / Sv.vx;
            Sv0.vx = pEm->Pos_x + 3183;
            Sv0.vy = -1400;
            // these two set Sv.vy, not Sv0.vy: the effect height stays -1400
            if (!(pEm->Damage_no % 3))
            {
                Sv.vy = -700;
            }
            if (pEm->Damage_no % 3 == 2)
            {
                Sv.vy = -2000;
            }

            Sv0.vz += G.Player.Pos_z;
            if (Sv0.vz > -20500)
            {
                Sv0.vz = -20500;
            }
            if (Sv0.vz < -26000)
            {
                Sv0.vz = -26000;
            }

            if (pEm->Routine_1 == ITEM_01)
            {
                Sv0.vz = G.Player.pSin_parts_ptr[11].Workm.t[2];
            }

            EspCall(0x00, Rnd() & 1, 0, (Rnd() << 3) + 0x1FA0, 0, &GsIDMATRIX, &Sv0);
            Sv0.vx += 500;
            Sv0.vz -= Rnd() - 0x80;
            EspCall(0x00, Rnd() & 1, 0, (Rnd() << 2) + 0x1FA0, 0, &GsIDMATRIX, &Sv0);

            if (Sv0.vz > -24000 && Sv0.vz < -22500)
            {
                Hit = 1;
            }
        }

        Ck = Direction_ck((SHORT)pEm->Pos_x, (SHORT)pEm->Pos_z, (SHORT)G.Player.Pos_x, (SHORT)G.Player.Pos_z);

        if (Hit == 1)
        {
            Sv0.vx = pEm->Atd[1].X + 500;
            Sv0.vy = pEm->Atd[1].Y;
            Sv0.vz = pEm->Atd[1].Z;
            EspCall(0x00, 0, 0, (Rnd() << 3) + 0x1FA0, Ck, &GsIDMATRIX, &Sv0);
            Sv.vx += 500;    // changes Sv, so the second effect spawns at the same Sv0 point
            EspCall(0x00, 1, 0, (Rnd() << 3) + 0x1FA0, Ck, &GsIDMATRIX, &Sv0);

            if (pEm->Routine_1 != Hit)
            {
                Snd_se_enem(8, pEm);
            }
        }

        if (pEm->Routine_1 == ITEM_09 || pEm->Routine_1 == ITEM_17)
        {
            Em36_bomdm(pEm);
        }

        if (pEm->Routine_1 == ITEM_10)
        {
            Em36_firedm(pEm);
        }

        if (pEm->Routine_1 == ITEM_11)
        {
            Em36_ryudm(pEm);
        }

        if (pEm->Routine_1 == ITEM_14)
        {
            Em36_spdm(pEm);
        }

        if (Em36_Dm_cnt[pEm->Routine_1 - 1] >= 11)
        {
            EF->Q_timer = 7;
        }

        if (EF->Etc_flg & EM36_ETC_ROUTINE_BUSY)
        {
            *(LONG*)&pEm->Routine_0 = pEm->Tmp_routine;

            if (pEm->Routine_0 == EM_R0_MOVE)
            {
                Em36_Move(pEm, Kan, Seq);
                return;
            }
        }
        else
        {
            EF->Dm_cnt += Em36_Dm_cnt[pEm->Routine_1 - 1];

            if (!(EF->Etc_flg & EM36_ETC_DM_TIMER))
            {
                EF->Etc_flg |= EM36_ETC_DM_TIMER;
                EF->Dm_timer0 = 15;
            }

            if (EF->Dm_cnt < 15)
            {
                *(LONG*)&pEm->Routine_0 = pEm->Tmp_routine;
                Em36_Move(pEm, Kan, Seq);
                return;
            }
            EF->Dm_cnt = 0;
            EF->Dm_timer0 = 0;
            EF->Etc_flg &= ~EM36_ETC_DM_TIMER;
        }
    }

    Em36_dm00(pEm, Kan, Seq);
}

static VOID Em36_dm00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    EF->Etc_flg |= EM36_ETC_ROUTINE_BUSY;

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, 8, 0, 31);
        pEm->Routine_2 = EM36_STAGGER_PLAY;
        Snd_se_enem(12, pEm);

    case EM36_STAGGER_PLAY:
        if (pEm->Move_cnt == 15)
        {
            Snd_se_enem(9, pEm);
        }

        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x80))
        {
            *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM36_R1_IDLE, RNO_INIT);

            EF->Etc_flg &= ~EM36_ETC_ROUTINE_BUSY;
        }
        Add_speedXZ(pEm, 0);
    }
}

static VOID Em36_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Em36_die00(pEm, Kan, Seq);
}

static VOID Em36_die00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    PARTS_W* pP_ptr;    // effect part, later parts[0] darkened and parts[2] morphed
    SVECTOR Sv0;        // effect position
    SVECTOR Sv;         // player facing vector, later path delta
    SHORT Ck;           // direction from the creature to the player (effect angle); later the morph step
    MATRIX M;           // rotation of the player's facing
    ULONG i;
    ULONG j;            // tentacle index (bit number in Syoku_flg)
    UCHAR Ok_no[4];     // indices of free tentacles
    UCHAR Ok_num;       // entries in Ok_no
    ULONG Hit;          // 1 when the hit point has z in -24000..-22500
    LONG k;             // effect path segment (Timer3 / 16)
    PARTS_W* pQ_ptr;    // parts array base; [2] has its size reset
    PARTS_W* pR_ptr;    // parts array base; [2] has its colour darkened

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        Hit = 0;

        Sv.vx = 0;
        Sv.vy = G.Player.Cdir_y;
        Sv.vz = 0;
        RotMatrix(&Sv, &M);
        Sv.vx = ONE;
        Sv.vy = 0;
        ApplyMatrixSV(&M, &Sv, &Sv);

        if (Sv.vx < -64 && pEm->Routine_1 != ITEM_16 && (pEm->Routine_1 < ITEM_09 || pEm->Routine_1 > ITEM_12))
        {
            Sv0.vz = (Sv.vz * (pEm->Pos_x - -(-G.Player.Pos_x + 3183))) / Sv.vx;
            Sv0.vx = pEm->Pos_x + 3183;
            Sv0.vy = -1400;

            // these two set Sv.vy, not Sv0.vy: the effect height stays -1400
            if (!(pEm->Damage_no % 3))
            {
                Sv.vy = -700;
            }
            if (pEm->Damage_no % 3 == 2)
            {
                Sv.vy = -2000;
            }

            Sv0.vz += G.Player.Pos_z;
            if (Sv0.vz > -20500)
            {
                Sv0.vz = -20500;
            }
            if (Sv0.vz < -26000)
            {
                Sv0.vz = -26000;
            }

            if (pEm->Routine_1 == ITEM_01)
            {
                Sv0.vz = G.Player.pSin_parts_ptr[11].Workm.t[2];
            }

            EspCall(0x00, Rnd() & 1, 0, (Rnd() << 3) + 0x1FA0, 0, &GsIDMATRIX, &Sv0);
            Sv0.vx += 500;
            Sv0.vz -= Rnd() - 0x80;
            EspCall(0x00, Rnd() & 1, 0, (Rnd() << 2) + 0x1FA0, 0, &GsIDMATRIX, &Sv0);

            if (Sv0.vz > -24000 && Sv0.vz < -22500)
            {
                Hit = 1;
            }
        }

        Ck = Direction_ck((SHORT)pEm->Pos_x, (SHORT)pEm->Pos_z, (SHORT)G.Player.Pos_x, (SHORT)G.Player.Pos_z);

        if (Hit == 1)
        {
            Sv0.vx = pEm->Atd[1].X + 500;
            Sv0.vy = pEm->Atd[1].Y;
            Sv0.vz = pEm->Atd[1].Z;
            EspCall(0x00, 0, 0, (Rnd() << 3) + 0x1FA0, Ck, &GsIDMATRIX, &Sv0);
            Sv.vx += 500;    // changes Sv, so the second effect spawns at the same Sv0 point
            EspCall(0x00, 1, 0, (Rnd() << 3) + 0x1FA0, Ck, &GsIDMATRIX, &Sv0);

            if (pEm->Routine_1 != Hit)
            {
                Snd_se_enem(8, pEm);
            }
        }

        if (pEm->Routine_1 == ITEM_09 || pEm->Routine_1 == ITEM_17)
        {
            Em36_bomdm(pEm);
        }

        if (pEm->Routine_1 == ITEM_10)
        {
            Em36_firedm(pEm);
        }

        if (pEm->Routine_1 == ITEM_11)
        {
            Em36_ryudm(pEm);
        }

        if (pEm->Routine_1 == ITEM_14)
        {
            Em36_spdm(pEm);
        }

        EF->Q_timer = 240;

        if (EF->Etc_flg & EM36_ETC_ROUTINE_BUSY)
        {
            *(LONG*)&pEm->Routine_0 = pEm->Tmp_routine;
            EF->Etc_flg |= EM36_ETC_DYING;
            pEm->Life = 0;

            if (pEm->Routine_0 == EM_R0_MOVE)
            {
                Em36_Move(pEm, Kan, Seq);
            }
            else
            {
                Em36_dm00(pEm, Kan, Seq);
            }
            break;
        }

        pEm->Life = -1;
        pEm->Sce_free0 |= 2;

        SetMove(pEm, 6, 0, 31);
        pEm->Routine_2 = EM36_DIE_SPRAY;

        Snd_se_enem(10, pEm);

        pEm->Damage_cnt |= DAMAGE_CNT_HOLD;

        pP_ptr = pEm->pSin_parts_ptr;
        i = 7;
        do
        {
            EspCall(0x00, Rnd() & 1, 0, (Rnd() << 2) + 0x1FA0, pEm->Cdir_y, &pP_ptr->Workm, 0);
            pP_ptr++;
        } while (--i);

        EF->Kuchi_r0 = 5;
        EF->Kuchi_r1 = 0;
        pEm->Timer3 = 0;
        pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW;
        Snd_se_enem(13, pEm);
        Pad_vib_set1(250, 180, 0);
        Pad_vib_fade_set(150, 180, 0, 250);
        Pad_vib_fade_set(10, 180, 220, 20);
        Pad_vib_fade_set(10, 220, 180, 30);
        Pad_vib_fade_set(10, 180, 220, 40);
        Pad_vib_fade_set(10, 220, 180, 50);
        Pad_vib_fade_set(10, 180, 220, 65);
        Pad_vib_fade_set(10, 220, 180, 75);
        Pad_vib_fade_set(10, 180, 220, 230);
        Pad_vib_fade_set(10, 220, 180, 240);

    case EM36_DIE_SPRAY:
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x80))
        {
            pEm->Routine_2 = EM36_DIE_WAIT;
            SetMove(pEm, 7, 0, 31);
            pEm->Timer0 = 250;
        }

        k = pEm->Timer3 >> 4;
        if (k < 3)
        {
            Sv0.vx = Em36_die_pos_tbl[k][0];
            Sv0.vy = Em36_die_pos_tbl[k][1];
            Sv0.vz = Em36_die_pos_tbl[k][2];
            Sv.vx = Em36_die_pos_tbl[k + 1][0] - Em36_die_pos_tbl[k][0];
            Sv.vy = Em36_die_pos_tbl[k + 1][1] - Em36_die_pos_tbl[k][1];
            Sv.vz = Em36_die_pos_tbl[k + 1][2] - Em36_die_pos_tbl[k][2];
            Sv.vx = (Sv.vx / 16) * (pEm->Timer3 & 0xF);
            Sv.vy = (Sv.vy / 16) * (pEm->Timer3 & 0xF);
            Sv.vz = (Sv.vz / 16) * (pEm->Timer3 & 0xF);
            Sv0.vx += Sv.vx;
            Sv0.vy += Sv.vy;
            Sv0.vz += Sv.vz;

            pP_ptr = pEm->pSin_parts_ptr + 2;
            EspCall(0x00, Rnd() & 1, 0, (Rnd() << 3) + 0x1FA0, pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
            pEm->Timer3++;
        }

        if (pEm->Move_cnt == 60)
        {
            pEm->Timer3 = 0;
        }

        if (!(pEm->Move_cnt & 3))
        {
            i = 4;
            j = 0;
            Ok_num = 0;
            do
            {
                if (!((EF->Syoku_flg >> j) & 1))
                {
                    if (!((EF->Syoku_flg >> (j + 4)) & 1))
                    {
                        Ok_no[Ok_num] = j;
                        Ok_num++;
                    }
                }

                j++;
            } while (--i);

            if (Ok_num)
            {
                Em36_set_em37_1set(Ok_no[Rnd() % Ok_num], SetActorState(EM_R0_MOVE, EM37_R1_DEATH, RNO_INIT));
                Pad_vib_set0(3, 0);
                Pad_vib_set1(15, 250, 0);
            }
        }
        break;

    case EM36_DIE_WAIT:
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x80))
        {
            SetMove(pEm, 6, 0, 31);
            if (!(Rnd() & 3))
            {
                SetMove(pEm, 8, 0, 31);
            }
        }

        if ((USHORT)pEm->Timer0-- == 0)
        {
            pEm->Routine_2 = EM36_DIE_DARKEN;
            EF->Etc_flg |= EM36_ETC_CORE_FIXED;
            Em36_core_set_dest(0, 0, 0);
            Em36_core_set_dest(1, 0, 0);
            pQ_ptr = pEm->pSin_parts_ptr;
            pQ_ptr[2].Size_x = ONE;
            pQ_ptr[2].Size_y = ONE;
            pQ_ptr[2].Size_z = ONE;
            pQ_ptr[2].Be_flg |= PARTS_BE_SCALE_SIZE;
            SetMove(pEm, 10, 0, 31);
            Pad_vib_set1(5, 200, 0);
            Pad_vib_fade_set(200, 200, 0, 5);
            Pad_vib_set0(3, 0);
            Pad_vib_set0(3, 5);
            Pad_vib_set0(2, 15);
            Pad_vib_set0(3, 60);
            Pad_vib_set0(3, 65);
            Pad_vib_set0(2, 75);
            Pad_vib_set0(3, 90);
            Pad_vib_set0(3, 95);
            Pad_vib_set0(2, 105);
            Pad_vib_set0(2, 110);
            Pad_vib_set0(2, 115);
            Pad_vib_set0(1, 120);
        }

        if (!(pEm->Move_cnt & 3))
        {
            i = 4;
            j = 0;
            Ok_num = 0;
            do
            {
                if (!((EF->Syoku_flg >> j) & 1))
                {
                    if (!((EF->Syoku_flg >> (j + 4)) & 1))
                    {
                        Ok_no[Ok_num] = j;
                        Ok_num++;
                    }
                }

                j++;
            } while (--i);

            if (Ok_num)
            {
                Em36_set_em37_1set(Ok_no[Rnd() % Ok_num], SetActorState(EM_R0_MOVE, EM37_R1_DEATH, RNO_INIT));
                Pad_vib_set0(3, 0);
                Pad_vib_set1(15, 250, 0);
            }
        }
        break;

    case EM36_DIE_DARKEN:
        if (!(pEm->Timer0 & 1))
        {
            pEm->Routine_2 += JointMove(pEm, Kan, Seq, JOINT_FWD, 0x80);
        }

    case EM36_DIE_SINK:
        if (++pEm->Timer0 & 1)
        {
            pP_ptr = pEm->pSin_parts_ptr;
            if ((pP_ptr->Poly_rgb & 0xFF) != 0x30)
            {
                pP_ptr->Poly_rgb--;
            }
            if ((pP_ptr->Poly_rgb & 0xFF00) != 0x3000)
            {
                pP_ptr->Poly_rgb -= 0x100;
            }
            if ((pP_ptr->Poly_rgb & 0xFF0000) != 0x400000)
            {
                pP_ptr->Poly_rgb -= 0x10000;
            }

            pR_ptr = pEm->pSin_parts_ptr;
            if ((pR_ptr[2].Poly_rgb & 0xFF) != 0x30)
            {
                pR_ptr[2].Poly_rgb--;
            }
            if ((pR_ptr[2].Poly_rgb & 0xFF00) != 0x3000)
            {
                pR_ptr[2].Poly_rgb -= 0x100;
            }
            if ((pR_ptr[2].Poly_rgb & 0xFF0000) != 0x400000)
            {
                pR_ptr[2].Poly_rgb -= 0x10000;
            }
        }

        pP_ptr = pEm->pSin_parts_ptr + 2;
        Ck = 16;    // reused as the morph step
        if (((SHORT*)pP_ptr->pSa_dat_head)[10] > 0xC00)
        {
            Ck = 4;
        }
        else if (((SHORT*)pP_ptr->pSa_dat_head)[10] > 0x800)
        {
            Ck = 8;
        }
        else if (((SHORT*)pP_ptr->pSa_dat_head)[10] > 0x400)
        {
            Ck = 12;
        }

        ((SHORT*)pP_ptr->pSa_dat_head)[10] += Ck;
        if (((SHORT*)pP_ptr->pSa_dat_head)[10] > 0x1000)
        {
            pEm->Routine_2 = EM36_DIE_DONE;
        }

        pP_ptr->Pos_y = 4500 - (((SHORT*)pP_ptr->pSa_dat_head)[10] * 2950) / ONE;
        pEm->Pos_y = 4500 - pP_ptr->Pos_y;
        break;

    case EM36_DIE_DONE:
        break;
    }
}

static VOID Em36_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Em36_sce[pEm->Routine_1](pEm, Kan, Seq);
}

static VOID Em36_sce00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
}

static VOID Em36_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
}

VOID EM_PLDM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Pldamage_Em36_tbl[pEm->Routine_1](pEm, Kan, Seq);
}

static VOID Em36_pldm00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
}

static VOID Em36_pldm01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    PARTS_W* pP_ptr;    // unused
}

VOID EM_PLDIE(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Pldie_Em36_tbl[pEm->Routine_1](pEm, Kan, Seq);
}

static VOID Em36_pldie00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    SVECTOR Sv0;    // unused; reserves a stack slot
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, 0, 0, 7);
        pEm->Routine_2 = EM36_PLDIE_ALIGN;

        G.Status_flg |= STAT_PL_BUSY;
        pEm->Damage_cnt |= DAMAGE_CNT_HOLD;
        pEm->Neck_flg = NECK_FLG_DISABLE;

        SoundEffect(SE_BANK_CORE, SOUND_CORE_PL1, SE_3D, &pEm->Pos_x);

    case EM36_PLDIE_ALIGN:
        pEm->Pos_x += (pEm->Base_pos_x - pEm->Pos_x) >> 1;
        pEm->Pos_z += (pEm->Base_pos_z - pEm->Pos_z) >> 1;

        Goto01(pEm, pEm->Timer1, 0x100);

        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
        if (pEm->Move_cnt == 8)
        {
            pEm->Routine_2 = EM36_PLDIE_PLAY;
            pEm->Cdir_y = pEm->Timer1;
            SoundEffect(SE_BANK_CORE, SOUND_CORE_PL1, SE_3D, &pEm->Pos_x);
        }
        break;

    case EM36_PLDIE_PLAY:
        G.Player.Cdir_y += ANGLE_180;
        Null_pos_set(pEm, Kan, Seq, JOINT_FWD);
        G.Player.Cdir_y -= ANGLE_180;

        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200))
        {
            pEm->Routine_2 = EM36_PLDIE_DONE;
        }
    }
}

static ULONG G5a_Jh_init(ENEMY_WORK* pEm, ULONG Mem_top)
{
    Mem_top = Jh_set(pEm, pEm->pSin_parts_ptr, G5a_jh0_head, Mem_top);
    return Jh_set(pEm, pEm->pSin_parts_ptr, G5a_jh1_head, Mem_top);
}

static VOID G5a_Jh_move(ENEMY_WORK* pEm)
{
    PARTS_W* pP_ptr;    // parts[0]
    MATRIX Wm;          // unused; reserves a stack slot
    pP_ptr = pEm->pSin_parts_ptr;
    RotMatrix(&pEm->Cdir_x, pEm->M);
    CompM((MATRIX*)pEm->M, (MATRIX*)pP_ptr->M, &pP_ptr->Workm);
    CompM(&pP_ptr->Workm, (MATRIX*)pP_ptr[1].M, &pP_ptr[1].Workm);
    CompM(&pP_ptr->Workm, (MATRIX*)pP_ptr[2].M, &pP_ptr[2].Workm);
    CompM(&pP_ptr->Workm, (MATRIX*)pP_ptr[3].M, &pP_ptr[3].Workm);
    MulJh(pEm, pP_ptr, G5a_jh0_head);
    MulJh(pEm, pP_ptr, G5a_jh1_head);
    Jh_sort(pEm, pP_ptr);
}

static VOID Em37_K(ENEMY_WORK* pEm, PARTS_W* pP_ptr)
{
    Em37_K_tbl[EF->Kuchi_r0](pEm, pP_ptr);

    Sa_morph_trans(pEm, pP_ptr, pP_ptr->pTmd, pP_ptr->pSa_dat_head);
}

static VOID Em37_K_mv00(ENEMY_WORK* pEm, PARTS_W* pP_ptr)
{
    switch (EF->Kuchi_r1)
    {
    case 0:
        EF->Kuchi_r1 = 1;
        EF->T0 = (Rnd() & 0x1F) + 180;
        EF->T2 = 6;
        EF->T1 = 0;

    case 1:
        if (((SHORT*)pP_ptr->pSa_dat_head)[12])
        {
            ((SHORT*)pP_ptr->pSa_dat_head)[12] >>= 1;
        }

        ((SHORT*)pP_ptr->pSa_dat_head)[6] += EF->T2;

        if (EF->T2 < 162 && !EF_T1S)
        {
            EF->T2 += 6;
            if (EF->T2 >= 162)
            {
                EF->T1 = 1;
                EF->T2 = 162;
            }
        }

        if (((SHORT*)pP_ptr->pSa_dat_head)[6] > 8000)
        {
            EF->T2 -= 6;
            if (EF->T2 < 0)
            {
                EF->Kuchi_r1 = 2;

                EF->T2 = 8;
                EF->T1 = 0;
            }
        }

        break;

    case 2:
        ((SHORT*)pP_ptr->pSa_dat_head)[6] -= EF->T2;

        if (EF->T2 < 192 && !EF_T1S)
        {
            EF->T2 += 8;
            if (EF->T2 >= 192)
            {
                EF->T1 = 1;
                EF->T2 = 192;
            }
        }

        if (((SHORT*)pP_ptr->pSa_dat_head)[6] < -548)
        {
            EF->T2 -= 8;
            if (EF->T2 < 0)
            {
                EF->Kuchi_r1 = 1;

                EF->T2 = 6;
                EF->T1 = 0;
            }
        }
        break;

    default:
        return;
    }

    // bite check after the swing states
    if (pEm->L_pl < 6000 && !EF->Kuchi_at_timer && !Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x80)
     && !G.Player.Damage_cnt && !(EF->Etc_flg & EM36_ETC_DYING))
    {
        EF->Kuchi_r0 = 1;
        EF->Kuchi_r1 = 0;

        if (G.Player.Life <= 0 && pEm->Life >= 0)
        {
            *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM36_R1_BITE, RNO_INIT);
            Pl_life_down(500, 0);
            G.Player.Damage_cnt |= DAMAGE_CNT_HOLD;
            EF->Kuchi_r0 = 4;
            EF->Kuchi_r1 = 0;
            G.System_flg |= SYS_DIE_BLOOD;
        }
    }
}

static VOID Em37_K_mv01(ENEMY_WORK* pEm, PARTS_W* pP_ptr)
{
    SVECTOR Sv0;    // random effect offset

    switch (EF->Kuchi_r1)
    {
    case 0:
        EF->Kuchi_r1 = 1;
        EF->T0 = 0;

        EF->T2 = 0;

        EF->T1 = 0;

    case 1:
        if (((SHORT*)pP_ptr->pSa_dat_head)[12])
        {
            ((SHORT*)pP_ptr->pSa_dat_head)[12] >>= 1;
        }

        ((SHORT*)pP_ptr->pSa_dat_head)[6] -= EF->T0;
        if (((SHORT*)pP_ptr->pSa_dat_head)[6] < -4048)
        {
            EF->Kuchi_r1 = 2;
        }

        ((SHORT*)pP_ptr->pSa_dat_head)[12] += EF->T0 >> 1;

        EF->T0 += 32;
        break;

    case 2:
        ((SHORT*)pP_ptr->pSa_dat_head)[6] += EF->T0;
        if (((SHORT*)pP_ptr->pSa_dat_head)[6] > 0)
        {
            ((SHORT*)pP_ptr->pSa_dat_head)[6] = 0;
        }

        ((SHORT*)pP_ptr->pSa_dat_head)[12] += EF->T0;
        if (((SHORT*)pP_ptr->pSa_dat_head)[12] > 5572)
        {
            EF->Kuchi_r1 = 3;
            EF->T2 = 15;

            Snd_se_enem(6, pEm);
        }

        pEm->Pos_x += EF->T0 >> 3;
        if (pEm->Pos_x > 12000)
        {
            pEm->Pos_x -= EF->T0 >> 3;
        }

        if ((EF->T0 >> 3) > 10)
        {
            EF->Q_timer = 4;
        }

        pEm->Atd[1].Ofs_x += 500;
        if (pEm->Atd[1].Ofs_x > 3700)
        {
            pEm->Atd[1].Ofs_x = 3700;
        }

        pEm->Atd[1].X += 900;

        if (L_pos_ckXZ(&pEm->Atd[1], &G.Player.Pos_x, 1500)
         && (!G.Player.Damage_cnt
           || (!EF_T1S && G.Player.Life >= 0 && G.Player.Routine_0 == PL_R0_EM_DAMAGE && G.Player.Routine_1 < EM37_PLDM_SLIDE)))
        {
            Pl_life_down(40, 1);
            *(LONG*)&G.Player.Routine_0 = SetActorState(PL_R0_DAMAGE, PL_R1_DM_STAGGER_0, RNO_INIT);
            G.Player.Damage_cnt |= DAMAGE_CNT_HOLD;
            G.Player.pEnemy_ptr = (ULONG*)pEm;

            EF->T1 = 10;
            Snd_se_enem(14, pEm);
            Pad_vib_set0(8, 0);
            Pad_vib_set1(10, 250, 4);
        }

        pEm->Atd[1].X -= 900;

        EF->T0 += 0x100;

        break;

    case 3:
        if ((USHORT)EF->T2-- == 0)
        {
            EF->Kuchi_r1 = 4;
        }
        ((SHORT*)pP_ptr->pSa_dat_head)[12] += 0x40 - ((EF->T2 & 1) << 8);
        break;

    case 4:
        ((SHORT*)pP_ptr->pSa_dat_head)[12] -= 64;
        pEm->Atd[1].X += 900;
        if (L_pos_ckXZ(&pEm->Atd[1], &G.Player.Pos_x, 3000))
        {
            ((SHORT*)pP_ptr->pSa_dat_head)[12] -= 32;
        }
        pEm->Atd[1].X -= 900;

        if (((SHORT*)pP_ptr->pSa_dat_head)[12] < 0)
        {
            ((SHORT*)pP_ptr->pSa_dat_head)[12] = 0;
            EF->Kuchi_r0 = 0;
            EF->Kuchi_r1 = 0;

            EF->Kuchi_at_timer = 5;
        }

        pEm->Atd[1].Ofs_x -= 15;
        if (pEm->Atd[1].Ofs_x < 2200)
        {
            pEm->Atd[1].Ofs_x = 2200;
        }
    }

    if (EF_T1S)
    {
        EF_T1S--;

        pP_ptr = pEm->pSin_parts_ptr + 4;
        Sv0.vx = 1200;
        Sv0.vy = (Rnd() << 1) + 0x38;
        Sv0.vz = Rnd() + 0x80;
        EspCall(0x00, Rnd() & 1, 0, (Rnd() << 2) + 0x2770, pEm->Cdir_y, &pP_ptr->Workm, &Sv0);

        Sv0.vx = 1400;
        Sv0.vy = (Rnd() << 1) + 0x38;
        Sv0.vz = Rnd() + 0x80;
        EspCall(0x00, Rnd() & 1, 0, (Rnd() << 2) + 0x2770, pEm->Cdir_y, &pP_ptr->Workm, &Sv0);

        pP_ptr = G.Player.pSin_parts_ptr;
        Sv0.vx = 0x100 - (Rnd() << 1);
        Sv0.vy = 0;
        Sv0.vz = 0x100 - (Rnd() << 1);
        EspCall(0x00, Rnd() & 1, 0, (Rnd() << 2) + 0x17D0, 0, &pP_ptr->Workm, &Sv0);
    }
}

static VOID Em37_K_mv02(ENEMY_WORK* pEm, PARTS_W* pP_ptr)
{
    register EM36_FREE* pFp;    // set in the switch expression, never read
    switch ((pFp = EF)->Kuchi_r1)
    {
    case 0:
        EF->Kuchi_r1 = 1;
        EF->T0 = 36;

        EF->T1 = 10;
        EF->T3 = 10;

        EF->T2 = 1;

    case 1:
        ((SHORT*)pP_ptr->pSa_dat_head)[8] += EF->T0;

        EF->T0 -= EF->T2 * 4;    // multiply (not shift) keeps the sign-extending lh of T2

        {
            CHAR _t1 = EF->T1;    // temp keeps the decrement from fusing with the read (it would encode -1 as +255)

            EF->T1 = _t1 - 1;
            if ((UCHAR)_t1 != 0)
            {
                break;
            }
        }
        EF->T1 = EF->T3;
        EF->T3--;
        EF->T2 *= -1;    // *= -1 (not unary minus) keeps the lh of T2

        if (!EF_T1S)
        {
            EF->Kuchi_r0 = 0;
            EF->Kuchi_r1 = 0;
        }
    }
}

static VOID Em37_K_mv03(ENEMY_WORK* pEm, PARTS_W* pP_ptr)
{
    switch (EF->Kuchi_r1)
    {
    case 0:
        EF->Kuchi_r1 = 1;
        EF->T0 = (Rnd() & 0x1F) + 30;

        EF->T2 = 6;
        EF->T1 = 0;

    case 1:
        if (((SHORT*)pP_ptr->pSa_dat_head)[12])
        {
            ((SHORT*)pP_ptr->pSa_dat_head)[12] >>= 1;
        }

        ((SHORT*)pP_ptr->pSa_dat_head)[6] += EF->T2;

        if (EF->T2 < 162 && !EF_T1S)
        {
            EF->T2 += 6;
            if (EF->T2 >= 162)
            {
                EF->T1 = 1;
                EF->T2 = 162;
            }
        }

        if (((SHORT*)pP_ptr->pSa_dat_head)[6] > 8500)
        {
            EF->T2 -= 6;
            if (EF->T2 < 0)
            {
                EF->Kuchi_r1 = 2;

                EF->T2 = 8;
                EF->T1 = 0;
            }
        }

        break;

    case 2:
        ((SHORT*)pP_ptr->pSa_dat_head)[6] -= EF->T2;

        if (EF->T2 < 192 && !EF_T1S)
        {
            EF->T2 += 8;
            if (EF->T2 >= 192)
            {
                EF->T1 = 1;
                EF->T2 = 192;
            }
        }

        if (((SHORT*)pP_ptr->pSa_dat_head)[6] < -1048)
        {
            EF->T2 -= 8;
            if (EF->T2 < 0)
            {
                EF->Kuchi_r1 = 1;

                EF->T2 = 6;
                EF->T1 = 0;
            }
        }

        if (((SHORT*)pP_ptr->pSa_dat_head)[6] > 0 && ((SHORT*)pP_ptr->pSa_dat_head)[6] < 2048)
        {
            EF->Kuchi_r1 = 6;
        }

        if (EF->T0)
        {
            EF->T0--;
        }

        break;

    case 3:
        EF->T1 = (Rnd() & 3) + 7;
        EF->Kuchi_r1 = 4;

        EF->T2 = 0;

    case 4:
        ((SHORT*)pP_ptr->pSa_dat_head)[6] -= 2136;

        if ((USHORT)EF->T2-- != 0)    // tests the value before the decrement
        {
            break;
        }
        EF->T2 = 2;

        EF->Kuchi_r1 = 5;
        break;

    case 5:
        ((SHORT*)pP_ptr->pSa_dat_head)[6] += 712;

        if ((USHORT)EF->T2-- != 0)
        {
            break;
        }
        EF->Kuchi_r1 = 4;
        EF->T2 = 0;

        {
            CHAR _t1 = EF->T1;    // temp keeps the decrement from fusing with the read (it would encode -1 as +255)

            EF->T1 = _t1 - 1;
            if ((UCHAR)_t1 != 0)
            {
                break;
            }
        }

        EF->Kuchi_r1 = 0;
        break;

    case 6:
        EF->T3 = 0;
        EF->Kuchi_r1 = 7;

    case 7:
        ((SHORT*)pP_ptr->pSa_dat_head)[6] = 8000 - Em37_K_mv03_tbl[*(SCHAR*)&EF->T3] * 24;

        EF->T3++;
        if ((SCHAR)EF->T3 == 110)
        {
            EF->Kuchi_r1 = 6;
        }
    }
}

static VOID Em37_K_mv04(ENEMY_WORK* pEm, PARTS_W* pP_ptr)
{
    SVECTOR Sv0;    // random effect offset
    switch (EF->Kuchi_r1)
    {
    case 0:
        EF->Kuchi_r1 = 1;
        EF->T0 = 0;

        EF->T2 = 0;

        EF->T1 = 0;
        Pad_vib_set0(30, 0);
        Pad_vib_set1(35, 250, 15);

    case 1:
        if (((SHORT*)pP_ptr->pSa_dat_head)[12])
        {
            ((SHORT*)pP_ptr->pSa_dat_head)[12] >>= 1;
            EF->T0 = 0x400;
        }

        ((SHORT*)pP_ptr->pSa_dat_head)[6] -= EF->T0;
        if (((SHORT*)pP_ptr->pSa_dat_head)[6] < -4048)
        {
            EF->Kuchi_r1 = 2;
        }

        EF->T0 += 32;

        break;

    case 2:
        ((SHORT*)pP_ptr->pSa_dat_head)[6] += EF->T0;
        if (((SHORT*)pP_ptr->pSa_dat_head)[6] > 10000)
        {
            EF->Kuchi_r1 = 3;
            EF->T1 = (Rnd() & 0x3F) + 64;

            EF->T0 = 0;
            EF->T2 = Rnd() + (Rnd() << 1) + (Rnd() << 2) + (Rnd() << 3) + (Rnd() << 4);

            Snd_se_enem((Rnd() & 1) ? 6 : 14, pEm);    // random cry

            pP_ptr = pEm->pSin_parts_ptr + 4;
            Sv0.vx = 0;
            Sv0.vy = 0x100 - (Rnd() << 1);
            Sv0.vz = 0x100 - (Rnd() << 1);
            EspCall(0x00, 0, 0, (Rnd() << 2) + 0x1FA0, pEm->Cdir_y, &pP_ptr->Workm, &Sv0);

            Sv0.vx = 0;
            Sv0.vy = 0x100 - (Rnd() << 1);
            Sv0.vz = 0x100 - (Rnd() << 1);
            EspCall(0x00, 1, 0, (Rnd() << 2) + 0x1FA0, pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
            Pad_vib_set0((Rnd() & 3) + 2, Rnd() & 3);
            Pad_vib_set1((Rnd() & 3) + 3, 250, Rnd() & 3);
        }

        break;

    case 3:
        ((SHORT*)pP_ptr->pSa_dat_head)[6] -= EF->T0;
        if (((SHORT*)pP_ptr->pSa_dat_head)[6] < EF->T2)
        {
            EF->Kuchi_r1 = 2;
            EF->T0 = (Rnd() << 2) + 0x800;
        }
        EF->T0 += EF_T1S;
    }
}

static VOID Em37_K_mv05(ENEMY_WORK* pEm, PARTS_W* pP_ptr)
{
    register ULONG Ef;    // effect magnitude base
    PARTS_W* pQ_ptr;      // parts array base
    SVECTOR Sv0;          // random effect offset

    switch (EF->Kuchi_r1)
    {
    case 0:
        EF->Kuchi_r1 = 1;
        EF->T0 = 0;
        EF->T2 = 0;
        EF->T1 = 0;

    case 1:
        if (((SHORT*)pP_ptr->pSa_dat_head)[12])
        {
            ((SHORT*)pP_ptr->pSa_dat_head)[12] >>= 1;
        }

        ((SHORT*)pP_ptr->pSa_dat_head)[6] -= EF->T0;
        if (((SHORT*)pP_ptr->pSa_dat_head)[6] < -4048)
        {
            EF->Kuchi_r1 = 2;
        }
        EF->T0 += 32;
        break;

    case 2:
        ((SHORT*)pP_ptr->pSa_dat_head)[6] += 32 + (Rnd() << 2) * (1 - ((EF->T2 & 1) << 1));
        if (((SHORT*)pP_ptr->pSa_dat_head)[6] > 8000)
        {
            ((SHORT*)pP_ptr->pSa_dat_head)[6] = 8000;
        }
        if (((SHORT*)pP_ptr->pSa_dat_head)[6] < -5000)
        {
            ((SHORT*)pP_ptr->pSa_dat_head)[6] = -5000;
        }

        if (++EF->T2 > 300)
        {
            EF->Kuchi_r1 = 3;
        }

        Ef = 0x1FA0;
        if (EF->T2 > 150)
        {
            Ef = 0x17D0;
        }
        if (EF->T2 > 250)
        {
            Ef = 0xFD0;
        }

        if (EF->T2 & 1)
        {
            pQ_ptr = pEm->pSin_parts_ptr;
            Sv0.vx = 0x80 - Rnd();
            Sv0.vy = 0x80 - Rnd();
            Sv0.vz = 0x80 - Rnd();
            EspCallT(0x00, (Rnd() & 1) + (Rnd() & ESP_TYPE(0, 2)), Ef + (Rnd() << 2), pEm->Cdir_y, &pQ_ptr[4].Workm, &Sv0);
        }
        break;

    case 3:
        ((SHORT*)pP_ptr->pSa_dat_head)[6] += 64;
        if (((SHORT*)pP_ptr->pSa_dat_head)[6] > 12000)
        {
            EF->Kuchi_r1 = 4;
        }
        break;

    case 4:
        ((SHORT*)pP_ptr->pSa_dat_head)[6] -= 128;
        if (((SHORT*)pP_ptr->pSa_dat_head)[6] < 0)
        {
            EF->Kuchi_r1 = 5;
        }
        break;

    case 5:
        break;
    }
}

static VOID Em36_set_em37_all(ULONG R)
{
    ENEMY_WORK* pKem;    // tentacle (EM37) being commanded
    pKem = G.pEnemy[3];
    *(LONG*)&pKem->Routine_0 = R;
    pKem = G.pEnemy[4];
    *(LONG*)&pKem->Routine_0 = R;
    pKem = G.pEnemy[5];
    *(LONG*)&pKem->Routine_0 = R;
    pKem = G.pEnemy[6];
    *(LONG*)&pKem->Routine_0 = R;
}

static VOID Em36_set_em37_1set(ULONG No, ULONG R)
{
    ENEMY_WORK* pKem;    // tentacle (EM37) being commanded
    pKem = G.pEnemy[No + 3];
    *(LONG*)&pKem->Routine_0 = R;
}

static INT Em36_mv_quake(ENEMY_WORK* pEm)
{
    EF->Q0_t &= 0xFE;
    EF->Q1_t &= 0xFE;

    if (EF->Q_timer)
    {
        EF->Q_timer--;
        EF->Q0_t |= 1;
        Pad_vib_set1(3, 100, 0);
        Pad_vib_fade_set(20, 100, 0, 3);
    }

    if (pEm->Spd_x > 120)
    {
        EF->Q1_t |= 1;
        Pad_vib_set1(3, 150, 0);
        Pad_vib_fade_set(30, 150, 0, 3);
    }

    if (pEm->Spd_x > 20)
    {
        EF->Q0_t |= 1;
        Pad_vib_set1(3, 100, 0);
        Pad_vib_fade_set(20, 100, 0, 3);
    }

    if (!EF->Q0_t)
    {
        G.Status_flg &= ~STAT_QUAKE_SMALL;
    }
    else
    {
        G.Status_flg |= STAT_QUAKE_SMALL;
    }

    if (!EF->Q1_t)
    {
        G.Status_flg &= ~STAT_QUAKE_LARGE;
    }
    else
    {
        G.Status_flg |= STAT_QUAKE_LARGE;
    }
}

static VOID Em36_core_set_dest(UCHAR No, SHORT D_x, SHORT D_y)
{
    MEDAMA* pMe;    // eye state selected by No
    pMe = &Em36_Me[No];

    pMe->Tate_d = D_x;
    pMe->Yoko_d = D_y;
}

static VOID Em36_core_me_mv(ENEMY_WORK* pEm, UCHAR No)
{
    PARTS_W* pP_ptr;    // part carrying the scrolled texture
    SHORT Tmp_t;        // previous Tate_a, then old Tate, then scroll delta
    SHORT Tmp_y;        // previous Yoko_a, then old Yoko, then scroll delta
    MEDAMA* pMe;        // eye state selected by No
    pMe = &Em36_Me[No];

    pP_ptr = pEm->pSin_parts_ptr + pMe->Parts_no;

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

    if ((SCHAR)pMe->Tate == (SCHAR)pMe->Tate_d && __builtin_abs(pMe->Tate_mv) < 3)
    {
        pMe->Tate = pMe->Tate_d;
        pMe->Tate_a = 0;
        pMe->Tate_mv = 0;
    }
    if ((SCHAR)pMe->Yoko == (SCHAR)pMe->Yoko_d && __builtin_abs(pMe->Yoko_mv) < 3)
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

    Texture_Move_GT3(&pP_ptr->Attribute, pEm->Tpage + 3, (Tmp_t << 16) | (USHORT)Tmp_y, pEm->Clut + 0x1E2, pMe->pMe3);    // v delta high, u low; the (USHORT) cast fixes the register use
    Texture_Move_GT4(&pP_ptr->Attribute, pEm->Tpage + 3, (Tmp_t << 16) | (USHORT)Tmp_y, pEm->Clut + 0x1E2, pMe->pMe4);
}

static VOID Em36_die_wait(ENEMY_WORK* pEm)
{
    PARTS_W* pP_ptr;    // parts array base for the effect parts
    SVECTOR Sv0;        // random effect offset

    if ((EF->Etc_flg & (EM36_ETC_ROUTINE_BUSY | EM36_ETC_DYING)) == (EM36_ETC_ROUTINE_BUSY | EM36_ETC_DYING))
    {
        Sv0.vx = 0x80 - Rnd();
        Sv0.vy = 0x80 - Rnd();
        Sv0.vz = 0x80 - Rnd();

        if (!(pEm->Move_cnt & 7))
        {
            pP_ptr = pEm->pSin_parts_ptr;
            EspCall(0x00, Rnd() & 1, 0, (Rnd() << 2) + 0x1FA0, pEm->Cdir_y, &pP_ptr[0].Workm, &Sv0);
            pP_ptr = pEm->pSin_parts_ptr;
            EspCall(0x00, Rnd() & 1, 0, (Rnd() << 2) + 0x1FA0, pEm->Cdir_y, &pP_ptr[4].Workm, &Sv0);
            pP_ptr = pEm->pSin_parts_ptr;
            EspCall(0x00, Rnd() & 1, 0, (Rnd() << 2) + 0x1FA0, pEm->Cdir_y, &pP_ptr[5].Workm, &Sv0);
        }

        if ((pEm->Move_cnt & 7) == 4)
        {
            pP_ptr = pEm->pSin_parts_ptr;
            EspCall(0x00, Rnd() & 1, 0, (Rnd() << 2) + 0x1FA0, pEm->Cdir_y, &pP_ptr[6].Workm, &Sv0);
            pP_ptr = pEm->pSin_parts_ptr;
            Sv0.vx += 1200;
            Sv0.vy += 400;
            EspCall(0x00, Rnd() & 1, 0, (Rnd() << 2) + 0x1FA0, pEm->Cdir_y, &pP_ptr[1].Workm, &Sv0);
        }
    }
}
