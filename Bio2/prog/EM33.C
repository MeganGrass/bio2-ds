/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\EM33.C
 */

/*
    enemy 33 overlay. the build compiles this source twice: -DOVL_17 makes
    EM3301 with the three exported entry points named *_Em133, -DOVL_35
    makes EM3300 with them named *_Em233; OVL_17 also adds the trailing pad
    byte.
 */
// ROOT_CK.H declares some functions for this file with an INT return type, which the matching build needs
#define ROOT_CK_TU_ALT_DECL
// declarations the matching build needs from the headers below (see the *_TU_* blocks in them)
#define EM_SUB_TU_RND_ALT_DECL
#define EM_SUB_TU_CDIR_CK_ALT_DECL
#include "EM33.H"
#include <LIBGS.H>
#include "EM_SUB.H"
#include "ESP.H"
#include "JOINT.H"
#include "MAIN.H"
#include "OBA.H"
#include "PAD.H"
#include "ROOM.H"
#include "ROOT_CK.H"
#include "SABUN.H"
#include "SCA.H"
#include "SND.H"
#include "DEF\FLAG.H"
#include "DEF\ITEM.H"

// the module's private work in ENEMY_WORK.Free[]
#define EF(p)   ((EM33_FREE*)ENEMY_FREE(p))

// none of the life tables below is read in this file
static USHORT Em23_life = 300;                 // Em23 life, normal difficulty
static USHORT Em23_life_easy = 300;             // Em23 life, easy difficulty
// Em2a life values, normal difficulty
static USHORT Em2a_life[10] =
{
    250, 450, 300, 300, 220,    // 0 //
    300, 400, 300, 400, 350     // 5 //
};
// Em2a life values, easy difficulty
static USHORT Em2a_life_easy[10] =
{
    180, 340, 220, 240, 175,    // 0 //
    240, 310, 240, 310, 300     // 5 //
};
static USHORT Em2b_life = 250;                  // Em2b life, normal difficulty
static USHORT Em2b_life_easy = 200;             // Em2b life, easy difficulty
// alternate (_flg40) set of the same tables
static USHORT Em23_life_flg40 = 240;             // Em23 alternate life, normal difficulty
static USHORT Em23_life_easy_flg40 = 240;        // Em23 alternate life, easy difficulty
// Em2a alternate life values, normal difficulty
static USHORT Em2a_life_flg40[10] =
{
    250, 450, 300, 300, 220,    // 0 //
    300, 400, 300, 400, 350     // 5 //
};
// Em2a alternate life values, easy difficulty
static USHORT Em2a_life_easy_flg40[10] =
{
    180, 340, 220, 240, 175,    // 0 //
    240, 310, 240, 310, 300     // 5 //
};
static USHORT Em2b_life_flg40 = 250;             // Em2b alternate life, normal difficulty
static USHORT Em2b_life_easy_flg40 = 200;        // Em2b alternate life, easy difficulty
static SCHAR Em33_me_tate = 0;       // eye current vertical angle
static SCHAR Em33_me_yoko = 0;       // eye current horizontal angle
static SHORT Em33_me_tate_mv = 0;    // eye vertical speed
static SHORT Em33_me_yoko_mv = 0;    // eye horizontal speed
static SHORT Em33_me_tate_a = 0;     // eye vertical accel
static SHORT Em33_me_yoko_a = 0;     // eye horizontal accel
static SCHAR Em33_me_tate_d = 0;     // eye vertical destination angle
static SCHAR Em33_me_yoko_d = 0;     // eye horizontal destination angle
// (part number, XZ radius) pairs for the attack hit tests, indexed by attack type
static SHORT touch_tbl[10] =
{
    13,      // 0 //
    1700,    // 1 //
    19,      // 2 //
    1500,    // 3 //
    6,       // 4 //
    800,     // 5 //
    9,       // 6 //
    1200,    // 7 //
    6,       // 8 //
    1200     // 9 //
};
// heading to turn to, indexed by the enemy's Guide_check area (stuck walk and death)
static SHORT esc_rot_tbl[12] =
{
    2048,    // 0 //
    2560,    // 1 //
    3072,    // 2 //
    0,       // 3 //
    1536,    // 4 //
    1024,    // 5 //
    3072,    // 6 //
    3072,    // 7 //
    1024,    // 8 //
    1024,    // 9 //
    3072,    // 10 //
    0        // 11 //
};
// blood_id_tbl row per damage type (Routine_1 - 1)
static UCHAR dieblood_type_tbl[20] =
{
    0, 0, 0, 0, 1,    // 0 //
    1, 1, 1, 1, 2,    // 5 //
    1, 1, 1, 1, 1,    // 10 //
    2, 1, 0, 0, 0     // 15 //
};
// blood part number indexed by Damage_no % 3 (the last entry is not indexed)
static UCHAR blood_pos_tbl[4] =
{
    24,    // 0 //
    1,     // 1 //
    3,     // 2 //
    0      // 3 //
};
// part numbers picked at random for blood sprays
static UCHAR blood_rnd[12] =
{
    23, 25, 26, 27, 2, 4,    // 0 //
    17, 11, 2, 3, 2, 3       // 6 //
};
// parts whose morph weight the entrance sets with Set_sabun
static UCHAR Mof_parts[8] =
{
    2, 3, 6, 9, 10,    // 0 //
    17, 18, 19         // 5 //
};
static CODE_PTR Em33_routine_0[8] =
{
    &Em33_Init,        // 0 //
    &Em33_Move,        // 1 //
    &Em33_Damage,      // 2 //
    &Em33_Die,         // 3 //
    &Em33_Scenario,    // 4 //
    0,                 // 5 //
    0,                 // 6 //
    &Em33_Dead         // 7 //
};
static CODE_PTR Em33_Move_tbl[10] =
{
    &Em33_Mv_tojo,        // 0 //
    &Em33_Mv_taiki,       // 1 //
    &Em33_Mv_walk,        // 2 //
    &Em33_Mv_turn,        // 3 //
    &Em33_Mv_atck,        // 4 //
    &Em33_Mv_combo,       // 5 //
    &Em33_Mv_critical,    // 6 //
    &Em33_Mv_jump,        // 7 //
    &Em33_Mv_yoro,        // 8 //
    &Em33_Mv_ikaku        // 9 //
};
static CODE_PTR Mv_tojo_tbl[4] =
{
    &Em33_Mv_tojo00,    // 0 //
    &Em33_Mv_tojo10,    // 1 //
    &Em33_Mv_tojo20,    // 2 //
    &Em33_Mv_tojo30     // 3 //
};
static CODE_PTR Mv_atck_tbl[3] =
{
    &Em33_Mv_atck00,    // 0 //
    &Em33_Mv_atck10,    // 1 //
    &Em33_Mv_atck20     // 2 //
};
static CODE_PTR Mv_combo_tbl[3] =
{
    &Em33_Mv_combo00,    // 0 //
    &Em33_Mv_combo10,    // 1 //
    &Em33_Mv_combo20     // 2 //
};
static CODE_PTR Mv_critical_tbl[3] =
{
    &Em33_Mv_critical00,    // 0 //
    &Em33_Mv_critical10,    // 1 //
    &Em33_Mv_critical20     // 2 //
};
static CODE_PTR Mv_jump_tbl[3] =
{
    &Em33_Mv_jump00,    // 0 //
    &Em33_Mv_jump10,    // 1 //
    &Em33_Mv_jump20     // 2 //
};
// room block Em33_Mv_jump20 jumps down to, indexed by the player's Guide_check area
static CHAR down_dest_tbl[11] =
{
    0, 2, 2, 10, 5,    // 0 //
    5, 6, 10, 8, 8,    // 5 //
    10                 // 10 //
};
// two 11x11 tables indexed [enemy area][player area]; callers of jump_ck_main
// allow a jump when the entry is 0
static CHAR jump_dest_tbl[242] =
{
    1,      // 0 //
    1,      // 1 //
    0,      // 2 //
    0,      // 3 //
    1,      // 4 //
    0,      // 5 //
    0,      // 6 //
    0,      // 7 //
    0,      // 8 //
    0,      // 9 //
    0,      // 10 //
    1,      // 11 //
    1,      // 12 //
    1,      // 13 //
    0,      // 14 //
    0,      // 15 //
    0,      // 16 //
    0,      // 17 //
    0,      // 18 //
    0,      // 19 //
    0,      // 20 //
    0,      // 21 //
    0,      // 22 //
    1,      // 23 //
    1,      // 24 //
    1,      // 25 //
    0,      // 26 //
    0,      // 27 //
    1,      // 28 //
    1,      // 29 //
    0,      // 30 //
    0,      // 31 //
    1,      // 32 //
    0,      // 33 //
    0,      // 34 //
    0,      // 35 //
    1,      // 36 //
    0,      // 37 //
    0,      // 38 //
    0,      // 39 //
    1,      // 40 //
    0,      // 41 //
    0,      // 42 //
    1,      // 43 //
    1,      // 44 //
    1,      // 45 //
    0,      // 46 //
    0,      // 47 //
    1,      // 48 //
    1,      // 49 //
    0,      // 50 //
    0,      // 51 //
    1,      // 52 //
    1,      // 53 //
    0,      // 54 //
    0,      // 55 //
    0,      // 56 //
    0,      // 57 //
    0,      // 58 //
    1,      // 59 //
    1,      // 60 //
    0,      // 61 //
    0,      // 62 //
    1,      // 63 //
    1,      // 64 //
    0,      // 65 //
    0,      // 66 //
    1,      // 67 //
    1,      // 68 //
    1,      // 69 //
    0,      // 70 //
    0,      // 71 //
    1,      // 72 //
    1,      // 73 //
    0,      // 74 //
    0,      // 75 //
    1,      // 76 //
    0,      // 77 //
    1,      // 78 //
    1,      // 79 //
    1,      // 80 //
    0,      // 81 //
    0,      // 82 //
    1,      // 83 //
    1,      // 84 //
    0,      // 85 //
    0,      // 86 //
    1,      // 87 //
    0,      // 88 //
    0,      // 89 //
    0,      // 90 //
    0,      // 91 //
    1,      // 92 //
    1,      // 93 //
    0,      // 94 //
    0,      // 95 //
    1,      // 96 //
    1,      // 97 //
    0,      // 98 //
    0,      // 99 //
    0,      // 100 //
    0,      // 101 //
    0,      // 102 //
    1,      // 103 //
    1,      // 104 //
    0,      // 105 //
    0,      // 106 //
    1,      // 107 //
    1,      // 108 //
    0,      // 109 //
    0,      // 110 //
    1,      // 111 //
    1,      // 112 //
    1,      // 113 //
    0,      // 114 //
    0,      // 115 //
    1,      // 116 //
    1,      // 117 //
    0,      // 118 //
    0,      // 119 //
    1,      // 120 //
    1,      // 121 //
    1,      // 122 //
    0,      // 123 //
    0,      // 124 //
    1,      // 125 //
    0,      // 126 //
    0,      // 127 //
    0,      // 128 //
    0,      // 129 //
    0,      // 130 //
    0,      // 131 //
    1,      // 132 //
    1,      // 133 //
    1,      // 134 //
    0,      // 135 //
    0,      // 136 //
    0,      // 137 //
    0,      // 138 //
    0,      // 139 //
    0,      // 140 //
    0,      // 141 //
    0,      // 142 //
    0,      // 143 //
    1,      // 144 //
    1,      // 145 //
    0,      // 146 //
    0,      // 147 //
    0,      // 148 //
    1,      // 149 //
    0,      // 150 //
    0,      // 151 //
    0,      // 152 //
    0,      // 153 //
    0,      // 154 //
    0,      // 155 //
    0,      // 156 //
    1,      // 157 //
    0,      // 158 //
    0,      // 159 //
    0,      // 160 //
    1,      // 161 //
    0,      // 162 //
    0,      // 163 //
    1,      // 164 //
    1,      // 165 //
    0,      // 166 //
    0,      // 167 //
    0,      // 168 //
    1,      // 169 //
    1,      // 170 //
    0,      // 171 //
    0,      // 172 //
    0,      // 173 //
    0,      // 174 //
    0,      // 175 //
    0,      // 176 //
    0,      // 177 //
    0,      // 178 //
    0,      // 179 //
    1,      // 180 //
    1,      // 181 //
    0,      // 182 //
    0,      // 183 //
    1,      // 184 //
    0,      // 185 //
    0,      // 186 //
    0,      // 187 //
    0,      // 188 //
    1,      // 189 //
    0,      // 190 //
    0,      // 191 //
    0,      // 192 //
    1,      // 193 //
    1,      // 194 //
    0,      // 195 //
    0,      // 196 //
    1,      // 197 //
    0,      // 198 //
    0,      // 199 //
    0,      // 200 //
    1,      // 201 //
    0,      // 202 //
    0,      // 203 //
    1,      // 204 //
    1,      // 205 //
    0,      // 206 //
    0,      // 207 //
    1,      // 208 //
    0,      // 209 //
    0,      // 210 //
    0,      // 211 //
    0,      // 212 //
    0,      // 213 //
    1,      // 214 //
    0,      // 215 //
    0,      // 216 //
    1,      // 217 //
    1,      // 218 //
    0,      // 219 //
    0,      // 220 //
    0,      // 221 //
    0,      // 222 //
    0,      // 223 //
    0,      // 224 //
    0,      // 225 //
    0,      // 226 //
    0,      // 227 //
    1,      // 228 //
    1,      // 229 //
    0,      // 230 //
    0,      // 231 //
    0,      // 232 //
    0,      // 233 //
    1,      // 234 //
    0,      // 235 //
    0,      // 236 //
    1,      // 237 //
    1,      // 238 //
    0,      // 239 //
    0,      // 240 //
    1       // 241 //
};
static CODE_PTR em33_dmg_init[19] =
{
    &Em33_dmg_nml,      // 0 //
    &Em33_dmg_nml,      // 1 //
    &Em33_dmg_nml,      // 2 //
    &Em33_dmg_combo,    // 3 //
    &Em33_dmg_mag,      // 4 //
    &Em33_dmg_mag,      // 5 //
    &Em33_dmg_nml,      // 6 //
    &Em33_dmg_nml,      // 7 //
    &Em33_dmg_fire,     // 8 //
    &Em33_dmg_fire,     // 9 //
    &Em33_dmg_H2SO4,    // 10 //
    &Em33_dmg_nml,      // 11 //
    &Em33_dmg_nml,      // 12 //
    &Em33_dmg_spark,    // 13 //
    &Em33_dmg_combo,    // 14 //
    &Em33_dmg_fire,     // 15 //
    &Em33_dmg_fire,     // 16 //
    &Em33_dmg_combo,    // 17 //
    &Em33_dmg_fire      // 18 //
};
// Dmg_stk reduction per damage type, used while Life is at or above 600 (500 easy)
static UCHAR yoro_tbl00[20] =
{
    10, 10, 10, 10, 20,    // 0 //
    10, 10, 10, 10, 40,    // 5 //
    10, 10, 10, 20, 4,     // 10 //
    4, 40, 4, 10, 10       // 15 //
};
// the same, used below that Life
static UCHAR yoro_tbl01[20] =
{
    10, 10, 10, 10, 20,    // 0 //
    10, 20, 40, 20, 40,    // 5 //
    40, 10, 10, 40, 10,    // 10 //
    20, 40, 4, 10, 10      // 15 //
};
static CODE_PTR Em33_sce_tbl[5] =
{
    &Em33_sce00,    // 0 //
    &Em33_sce10,    // 1 //
    &Em33_sce20,    // 2 //
    &Em33_sce30,    // 3 //
    &Em33_sce40     // 4 //
};
static CODE_PTR pldamage_tbl[4] =
{
    &Em33_pldmg_push,      // 0 //
    &Em33_pldmg_push,      // 1 //
    &Em33_pldmg_combo1,    // 2 //
    &Em33_pldmg_combo1     // 3 //
};
// holder part the player follows in Em33_pldmg_combo1, indexed by sequence bits 20-23 minus 1
static UCHAR catch_parts_tbl[4] =
{
    9,     // 0 //
    6,     // 1 //
    21,    // 2 //
    15     // 3 //
};
static CODE_PTR Mv_core_tbl[3] =
{
    &Em33_Mv_core00,    // 0 //
    &Em33_Mv_core10,    // 1 //
    &Em33_Mv_core20     // 2 //
};
// blood effect parameters indexed by the Set_blood type
static BLOOD_PAL_TBL blood_id_tbl[10] =
{
    { 0,                    ESP_TYPE(1, 0), ESP_TYPE(0, 0), 6144 }, // 0 //
    { 0,                    ESP_TYPE(1, 0), ESP_TYPE(0, 0), 8192 }, // 1 //
    { BLOOD_ID_ON_PART | 5, ESP_TYPE(4, 0), ESP_TYPE(0, 0), 6144 }, // 2 //
    { BLOOD_ID_ON_PART | 5, ESP_TYPE(1, 0), ESP_TYPE(0, 0), 4096 }, // 3 //
    { BLOOD_ID_ON_PART | 4, ESP_TYPE(7, 0), ESP_TYPE(0, 1), 4096 }, // 4 //
    { BLOOD_ID_ON_PART | 4, ESP_TYPE(7, 0), ESP_TYPE(0, 1), 6144 }, // 5 //
    { 1,                    ESP_TYPE(6, 0), ESP_TYPE(0, 0), 8192 }, // 6 //
    { BLOOD_ID_ON_PART | 6, ESP_TYPE(0, 0), ESP_TYPE(0, 0), 4096 }, // 7 //
    { BLOOD_ID_ON_PART | 4, ESP_TYPE(4, 0), ESP_TYPE(0, 1), 6144 }, // 8 //
    { 0,                    ESP_TYPE(5, 0), ESP_TYPE(0, 0), 8192 }  // 9 //
};

VOID Em133(ENEMY_WORK* pEm)
{
    register LONG xx; // X distance moved since the previous frame
    register LONG zz; // Z distance moved since the previous frame
    register EM33_FREE* pFp; // local alias for this enemy's private work (Free[])

    pFp = EF(pEm);

    if (!(G.Stop_flg & STOP_ENEMY_MOVE))
    {
        if (pEm->Damage_cnt & 0x7F)
        {
            pEm->Damage_cnt--;
        }

        if (EF(pEm)->No_atck[0])
        {
            EF(pEm)->No_atck[0]--;
        }

        if (EF(pEm)->No_atck[1])
        {
            EF(pEm)->No_atck[1]--;
        }

        if (EF(pEm)->No_jump)
        {
            EF(pEm)->No_jump--;
        }

        if (EF(pEm)->No_fire)
        {
            EF(pEm)->No_fire--;
        }

        Em33_routine_0[pEm->Routine_0](pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr);
        Rot_neck_em(pEm, pEm->Cdir_y);

        if (EF(pEm)->Biri_cnt)
        {
            EF(pEm)->Biri_cnt--;
            Set_blood(pEm, blood_rnd[(Rnd() & 7) + 2], 7);
            Set_blood(pEm, blood_rnd[(Rnd() & 7) + 2], 7);
        }

        Em33_Mv_core(pEm, pFp);
        Em33_core_me_mv(pEm, &pEm->pSin_parts_ptr[11]);
        Em33_Mv_heart(pEm, pFp);

        Em33_magdmg(pEm);

        Oba_ck_em(pEm);
        Sca_ck_em(pEm, 0x400);

        xx = abs(pEm->Pos_x - pEm->Old_x);
        zz = abs(pEm->Pos_z - pEm->Old_z);
        if (xx < 12 && zz < 12 && (pEm->Sca_info & 1))
        {
            EF(pEm)->Stay++;
        }
        else
        {
            EF(pEm)->Stay = 0;
        }
    }
}

static VOID Em33_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr; // walking pointer into this enemy's part work table
    register EM33_FREE* pFp; // local alias for this enemy's private work (Free[])
    register ULONG i;

    *(ULONG*)&pEm->Routine_0 = 1;

    pFp = EF(pEm);

    pEm->Damage_flg = 0;
    pEm->Sce_flg = 0;
    pEm->Down_cnt = 0;
    for (i = 0; i < 12; i++) // clears the first 12 Free words
    {
        ENEMY_FREE(pEm)[i] = 0;
    }

    pEm->Spd_x = 0;
    pEm->Spd_y = 0;
    pEm->Spd_z = 0;

    // both branches set the same life value regardless of System_flg & SYS_ALT_DATA_SET
    if (G.System_flg & SYS_ALT_DATA_SET)
    {
        pEm->Life = (G.System_flg & SYS_EASY_MODE) ? 750 : 900;
    }
    else
    {
        pEm->Life = (G.System_flg & SYS_EASY_MODE) ? 750 : 900;
    }

    pFp->Dmg_stk = 40;

    pEm->Be_flg |= EM_BE_HIT_PART_MASK;

    Kage_work9_set(&pEm->pKage_work, 0, 0x6400640, 0, &pEm->Pos_x);

    pEm->pEnemy_ptr = (ULONG*)&G.Player;
    pEm->Neck_flg = 0;
    pEm->Neck_no = 3;

    pP_ptr = &pEm->pSin_parts_ptr[3]; // neck part
    pP_ptr->Free[0] = 0;
    pP_ptr->Free[1] = 0;
    pP_ptr->Free[2] = 0x40;
    pP_ptr->Free[3] = 0x10;
    pP_ptr->Free[4] = 0x100;
    pP_ptr->Free[5] = 0x20;

    pP_ptr = pEm->pSin_parts_ptr;
    for (i = 0; i < 29; i++, pP_ptr++)
    {
        pP_ptr->Be_flg |= PARTS_BE_CUT_CK;
    }

    pEm->nOba = 1;
    pEm->Atd[0].Ofs_x = 0;
    pEm->Atd[0].Ofs_y = -2000;
    pEm->Atd[0].Ofs_z = 0;
    pEm->Atd[0].At_w = 1100;
    pEm->Atd[0].At_d = 1100;
    pEm->Atd[0].At_h = 2000;
    pEm->Atd[0].W = 1200;
    pEm->Atd[0].D = 1200;
    pEm->Eff_at_r = 900;

    Em33_me_tate = 0;
    Em33_me_yoko = 0;
    Em33_me_tate_mv = 0;
    Em33_me_yoko_mv = 0;
    Em33_me_tate_a = 0;
    Em33_me_yoko_a = 0;
    Em33_me_tate_d = 0;
    Em33_me_yoko_d = 0;

    SET_MOVE(pEm, 0, 0, 0);

    Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));

    G.pPldamage_Em[0x33 - 0x10] = Pldamage_Em133;
    G.pPldie_Em[0x33 - 0x10] = Pldie_Em133;

    switch (pEm->Type)
    {
    case 1:
        pEm->Routine_1 = 1;
        break;

    case (EM_TYPE_SCE_FLG | 0x2002):
        *(ULONG*)&pEm->Routine_0 = 4;
        break;
    }

    Set_sabun(pEm, 11, 0, 0);
}

static VOID Em33_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register EM33_FREE* pFp; // local alias for this enemy's private work (Free[])

    pFp = EF(pEm);

    Em33_Move_tbl[pEm->Routine_1](pEm, Kan, Seq);

    pFp->Rno1_stk = pEm->Routine_1;
    pFp->Rno2_stk = pEm->Routine_2;
    pFp->Rno3_stk = pEm->Routine_3;
    pFp->Spdx_stk = pEm->Spd_x;
    pFp->Spdy_stk = pEm->Spd_y;
    pFp->Spdz_stk = pEm->Spd_z;
    Em33_Yure_ck(pEm);
}

static VOID Em33_Mv_tojo(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Mv_tojo_tbl[pEm->Routine_2](pEm, Kan, Seq);
}

static VOID Em33_Mv_tojo00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr; // walking pointer into this enemy's part work table
    register ULONG i;

    if (pEm->Routine_3 == 0)
    {
        pEm->Routine_3 = 1;

        pEm->Sce_free1 = 0;

        SET_MOVE(pEm, 10, 0, 15);
        pEm->Neck_flg |= NECK_FLG_DISABLE;
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));

        EF(pEm)->Heart_stop = 1;

        pEm->Be_flg |= EM_BE_JOINT_EXTRA;
        pEm->Size = 0xD98;

        for (i = 0; i < 8; i++)
        {
            Set_sabun(pEm, Mof_parts[i], 0, 0xFFF);
        }

        for (i = 20; i < 23; i++)
        {
            pP_ptr = &pEm->pSin_parts_ptr[i];
            pP_ptr->Be_flg |= 0x400;
            pP_ptr->Size_x = 0x1000;
            pP_ptr->Size_y = 0;
            pP_ptr->Size_z = 0x1000;
        }

        Set_sabun(pEm, 11, 0, 0xFFF);

        pEm->Damage_cnt |= 0x80;
    }

    if (pEm->Sce_free0 == 1)
    {
        *(USHORT*)&pEm->Routine_2 = 1;
    }
}

static VOID Em33_Mv_tojo10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Spd_get(pEm, Kan, Seq, JOINT_FWD);
    Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
    Add_speedXZ(pEm, 0);

    if (pEm->Sce_free0 == 2)
    {
        *(USHORT*)&pEm->Routine_2 = 2;
    }

    Em_seq_sound(pEm);
}

static ULONG Mv_tojo20_0(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, SHORT Rate)
{
    Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
    pEm->Timer0 -= Rate;
    if (pEm->Timer0 < 0)
    {
        pEm->Timer0 = 0;
    }

    return *pEm->pNow_seq >> 16;
}

static VOID Mv_tojo20_1(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    pEm->Timer0 -= 0x200;
    if (pEm->Timer0 < 0)
    {
        pEm->Timer0 = 0;
    }

    Set_sabun(pEm, 9, 0, pEm->Timer0);
    Set_sabun(pEm, 6, 0, pEm->Timer0);
}

static VOID Em33_Mv_tojo20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr; // walking pointer into this enemy's part work table
    register ULONG i;
    register ULONG chr_type; // high half of the current sequence word

    switch (pEm->Routine_3)
    {
    case 0:

        if (pEm->Sce_free0 == 3)
        {
            pEm->Routine_3 = 1;
        }

        break;

    case 1:

        pEm->Routine_3 = 2;
        SET_MOVE(pEm, 5, 0, 15);
        EF(pEm)->Core_rno0 = 1;
        EF(pEm)->Core_rno1 = 1;
        pEm->Timer0 = 31;
        pEm->Timer2 = 0;

    case 2:

        if (++pEm->Timer2 & 1)
        {
            Set_sabun(pEm, 10, 0, 0xFFF);
            Set_sabun(pEm, 17, 0, 0xFFF);
        }
        else
        {
            Set_sabun(pEm, 10, 0, 0xF00);
            Set_sabun(pEm, 17, 0, 0xF00);
        }
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
        pEm->Move_cnt = 0;
        if (--pEm->Timer0 == 0)
        {
            pEm->Routine_3 = 3;
        }

        break;

    case 3:

        if (++pEm->Timer2 & 1)
        {
            Set_sabun(pEm, 10, 0, 0xFFF);
            Set_sabun(pEm, 17, 0, 0xFFF);
        }
        else
        {
            Set_sabun(pEm, 10, 0, 0xF00);
            Set_sabun(pEm, 17, 0, 0xF00);
        }
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x200));
        if (*pEm->pNow_seq & 0x10000)
        {
            pEm->Routine_3 = 4;
            pEm->Timer0 = 0xFFF;
        }
        break;

    case 4:

        chr_type = Mv_tojo20_0(pEm, Kan, Seq, 0x180);
        Set_sabun(pEm, 17, 0, pEm->Timer0);
        if (++pEm->Timer2 & 1)
        {
            Set_sabun(pEm, 10, 0, 0xFFF);
        }
        else
        {
            Set_sabun(pEm, 10, 0, 0xE00);
        }
        if (chr_type == 2)
        {
            pEm->Routine_3 = 5;
            pEm->Timer0 = 0xFFF;
        }
        break;

    case 5:

        chr_type = Mv_tojo20_0(pEm, Kan, Seq, 0x100);
        Set_sabun(pEm, 10, 0, pEm->Timer0);
        if (chr_type == 3)
        {
            pEm->Routine_3 = 6;
            pEm->Timer0 = 0xFFF;
            pEm->Timer1 = 0xFFF;
        }
        break;

    case 6:

        if (++pEm->Timer2 & 1)
        {
            Set_sabun(pEm, 9, 0, 0xFFF);
            Set_sabun(pEm, 6, 0, 0xFFF);
            Set_sabun(pEm, 2, 0, 0xFFF);
            Set_sabun(pEm, 3, 0, 0xFFF);
            Set_sabun(pEm, 18, 0, 0xFFF);
            Set_sabun(pEm, 19, 0, 0xFFF);
        }
        else
        {
            Set_sabun(pEm, 9, 0, 0xD00);
            Set_sabun(pEm, 6, 0, 0xD00);
            Set_sabun(pEm, 2, 0, 0xD00);
            Set_sabun(pEm, 3, 0, 0xD00);
            Set_sabun(pEm, 18, 0, 0xD00);
            Set_sabun(pEm, 19, 0, 0xD00);
        }

        pEm->Timer1 -= 0x100;
        if (pEm->Timer1 < 0)
        {
            pEm->Routine_3 = 7;
            pEm->Timer1 = 0xFFF;
            pEm->Timer0 = 0xFFF;
            pEm->Timer3 = 4;
            Set_sabun(pEm, 11, 0, 0);
            break;
        }
        Set_sabun(pEm, 11, 0, pEm->Timer1);

        break;

    case 7:

        pEm->Size += (++pEm->Timer2 & 1) ? 30 : -30;

        pEm->Timer1 -= 0x400;
        if (pEm->Timer1 < 0)
        {
            pEm->Timer1 = 0;
        }

        Set_sabun(pEm, 2, 0, pEm->Timer1);
        Set_sabun(pEm, 3, 0, pEm->Timer1);
        Set_sabun(pEm, 18, 0, pEm->Timer1);
        Set_sabun(pEm, 19, 0, pEm->Timer1);

        Mv_tojo20_1(pEm, Kan, Seq);
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
        if (--pEm->Timer3 == 0)
        {
            pEm->Routine_3 = 8;
        }

        break;

    case 8:

        pEm->Size += (++pEm->Timer2 & 1) ? 30 : -30;
        Mv_tojo20_1(pEm, Kan, Seq);
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
        if (*pEm->pNow_seq & 0x40000)
        {
            pEm->Routine_3 = 9;
        }

        break;

    case 9:

        pEm->Size += 500;
        if (pEm->Size >= 0x1180)
        {
            pEm->Size = 0x11FF;
            pEm->Routine_3 = 10;
        }
        Mv_tojo20_1(pEm, Kan, Seq);
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
        break;

    case 10:

        pEm->Size -= 5;
        if (pEm->Size < 0xFFF)
        {
            pEm->Size = 0xFFF;
        }

        Mv_tojo20_1(pEm, Kan, Seq);
        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100)))
        {
            pEm->Routine_3 = 11;
            EF(pEm)->Heart_stop = 0;
            SET_MOVE(pEm, 6, 0, 15);
            Snd_se_enem(11, pEm);
        }
        break;

    case 11:

        for (i = 20; i < 23; i++)
        {
            pP_ptr = &pEm->pSin_parts_ptr[i];
            pP_ptr->Size_y += 0x100;
            if (pP_ptr->Size_y >= 0x1000)
            {
                pP_ptr->Size_y = 0xFFF;
            }
        }

        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100)))
        {
            pEm->Routine_3 = 12;
            pEm->Timer0 = 30;
        }

        break;

    case 12:

        if (--pEm->Timer0 == 0)
        {
            pEm->Sce_free1 = 1;
            *(USHORT*)&pEm->Routine_2 = 3;
        }
    }

    Em_seq_sound(pEm);
}

static VOID Em33_Mv_tojo30(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr; // walking pointer into this enemy's part work table
    register ULONG i;

    if (pEm->Routine_3 == 0)
    {
        pEm->Routine_3 = 1;
        return;
    }

    pEm->Type &= 0xFF;

    pEm->Be_flg &= ~EM_BE_JOINT_EXTRA;
    pEm->Neck_flg &= ~NECK_FLG_DISABLE;

    for (i = 0; i < 8; i++)
    {
        Set_sabun(pEm, Mof_parts[i], 0, 0);
    }

    for (i = 20; i < 23; i++)
    {
        pP_ptr = &pEm->pSin_parts_ptr[i];
        pP_ptr->Be_flg &= ~0x400;
    }

    EF(pEm)->Core_rno0 = 0;
    EF(pEm)->Core_rno1 = 1;

    pEm->Routine_1 = 1;
    *(USHORT*)&pEm->Routine_2 = 0;

    pEm->Damage_cnt &= 0x7F;
}

static VOID Em33_Mv_taiki(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (pEm->Routine_2 == 0)
    {
        pEm->Routine_2 = 1;
        SET_MOVE(pEm, 0, 0, 15);
        pEm->Timer0 = 60;
        Snd_se_enem(10, pEm);
        pEm->Neck_flg &= ~NECK_FLG_DISABLE;
    }

    Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));

    if (--pEm->Timer0 == 0)
    {
        pEm->Routine_1 = 2;
        *(USHORT*)&pEm->Routine_2 = 0;
    }
}

static VOID Em33_Mv_walk(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PLAYER_WORK* pTg; // local alias for the player (G.Player), the enemy's target
    register SHORT rot; // maximum turn step per frame passed to Goto00_ck

    pTg = &G.Player;

    switch (pEm->Routine_2)
    {
    case 0:
        pEm->Routine_2 = 1;
        SET_MOVE(pEm, EF(pEm)->Status + 1, 0, 15);
        pEm->Spd_x = pEm->Spd_z = pEm->Spd_y = 0;
        EF(pEm)->Turn_on = 0;
        EF(pEm)->Stay = 0;
        pEm->Neck_flg &= ~NECK_FLG_DISABLE;

    case 1:

        Root_ck(pEm, &pTg->Pos_x, 0, 0);
        rot = 0x18;
        if (pEm->L_pl > 5000)
        {
            rot = 0x20;
        }
        if (pTg->Life >= 0)
        {
            register SHORT Dir = Goto00_ck(pEm, pEm->Dest_x, pEm->Dest_z, rot); // direction to turn toward the destination
            pEm->Cdir_y += Dir;
        }
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        if (EF(pEm)->Stay > 20)
        {
            pEm->Routine_2 = 2;
        }

        break;

    case 2:

        pEm->Routine_2 = 3;
        EF(pEm)->Em_keep = esc_rot_tbl[Guide_check(pEm->Pos_x, pEm->Pos_z)];
        pEm->Timer0 = 45;

    case 3:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        if (Die_move_rot(pEm, 16) || --pEm->Timer0 == 0)
        {
            pEm->Routine_2 = 1;
            EF(pEm)->Stay = 0;
        }
    }

    Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
    Add_speedXZ(pEm, 0);
    Em_seq_sound(pEm);

    if (Mv_atck_ck(pEm) == -1)
    {
        Snd_se_enem(10, pEm);
    }
    Mv_turn_ck(pEm);
    Mv_jump_ck(pEm);
}

static LONG Mv_atck_ck(ENEMY_WORK* pEm)
{
    register PLAYER_WORK* pTg; // local alias for the player (G.Player), the enemy's target
    register EM33_FREE* pFp; // local alias for this enemy's private work (Free[])
    register SHORT dir;   // turn step toward the player, 0 when within 0x300 of facing them
    register SHORT range; // attack range for the chosen arm
    register SHORT cnt;   // attack cooldown for the chosen arm

    pTg = &G.Player;
    pFp = EF(pEm);

    dir = Goto00_ck(pEm, pTg->Pos_x, pTg->Pos_z, 0x300);

    if (pTg->Life < 0)
    {
        return 0;
    }

    if (pTg->Life < 20 && Cdir_ck(pEm, pTg) == 0)
    {
        if (pFp->No_atck[0] == 0 && dir == 0 && pEm->L_pl < 3500)
        {
            pEm->Routine_1 = 6;
            *(USHORT*)&pEm->Routine_2 = 0;
            return 1;
        }
        return 0;
    }

    if (pFp->Status == 0)
    {
        if (pFp->No_atck[0] && pFp->No_atck[1])
        {
            pFp->No_atck[Rnd() & 1] = 0;
            return -1;
        }

        if (Goto00_ck(pEm, pTg->Pos_x, pTg->Pos_z, 1) >= 0)
        {
            range = 4000;
            cnt = pFp->No_atck[0];
        }
        else
        {
            range = 3000;
            cnt = pFp->No_atck[1];
        }

        if (cnt == 0 && dir == 0 && pEm->L_pl < range)
        {
            pEm->Routine_1 = 4;
            *(USHORT*)&pEm->Routine_2 = 0;
            return 1;
        }
    }
    else
    {
        if (pFp->No_atck[0])
        {
            return 0;
        }

        if (dir == 0 && pEm->L_pl < 3000)
        {
            pEm->Routine_1 = 5;
            *(USHORT*)&pEm->Routine_2 = 0;
            return 1;
        }
    }

    return 0;
}

static VOID Em33_Mv_turn(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PLAYER_WORK* pTg; // local alias for the player (G.Player), the enemy's target
    register EM33_FREE* pFp; // local alias for this enemy's private work (Free[])
    register SHORT dir; // turn direction, -1 or 1
    register SHORT d2; // turn step still needed toward the player, 0 when facing
    pTg = &G.Player;
    pFp = EF(pEm);

    if (pEm->Routine_2 == 0)
    {
        pEm->Routine_2 = 1;
        SET_MOVE(pEm, pFp->Status + 1, 0, 15);
        pFp->Em_keep = Goto00_ck(pEm, pTg->Pos_x, pTg->Pos_z, 0x40);
        dir = -1;
        if (pFp->Em_keep > 0)
        {
            dir = 1;
        }
        if ((SCHAR)pFp->Turn_keep == dir)
        {
            if (++pFp->Turn_rev >= 3)
            {
                pFp->Em_keep = -pFp->Em_keep;
                pFp->Turn_rev = 0;
            }
        }
        pFp->Turn_keep = dir;
        pEm->Timer0 = 32;
        pFp->Turn_on = 0;
        pEm->Neck_flg &= ~NECK_FLG_DISABLE;
    }

    pEm->Cdir_y += pFp->Em_keep;
    d2 = Goto00_ck(pEm, pTg->Pos_x, pTg->Pos_z, 0x40);
    if (--pEm->Timer0 == 0 || d2 == 0 || EF(pEm)->Em_keep == 0)
    {
        pEm->Routine_1 = 2;
        *(USHORT*)&pEm->Routine_2 = 0;
        Mv_atck_ck(pEm);
        Mv_jump_ck(pEm);
    }

    Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
    Em_seq_sound(pEm);
    Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
    Em_seq_sound(pEm);
}

static VOID Mv_turn_ck(ENEMY_WORK* pEm)
{
    if (pEm->L_pl < 4500 && G.Player.Life >= 0)
    {
        if (Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x400))
        {
            if (((0x1558 >> (Rnd() & 15)) & 1) || EF(pEm)->Turn_on)
            {
                pEm->Routine_1 = 3;
                *(USHORT*)&pEm->Routine_2 = 0;
            }
        }
    }
}

static VOID Em33_Mv_atck(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register ULONG d0; // the part after the attacking arm's touch_tbl part

    Mv_atck_tbl[pEm->Routine_2](pEm, Kan, Seq);

    d0 = touch_tbl[EF(pEm)->Em_keep * 2] + 1;
    if (pEm->Timer3)
    {
        Set_blood(pEm, d0, 1);
        Set_blood(pEm, d0 + 2, 1);
        pEm->Timer3--;
    }
}

static VOID Em33_Mv_atck00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register EM33_FREE* pFp; // local alias for this enemy's private work (Free[])

    pFp = EF(pEm);

    pEm->Routine_2 = 1;
    if (pEm->Routine_3 == 0)
    {
        if (Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 1) >= 0)
        {
            EF(pEm)->Em_keep = 0;
        }
        else
        {
            EF(pEm)->Em_keep = 1;
        }

        pEm->Timer1 = (1 << (Rnd() & 15)) & 0x5A0;
    }
    SET_MOVE(pEm, pFp->Em_keep + 7, 0, 15);
    Spd_get(pEm, Kan, Seq, JOINT_FWD);
    Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));

    pEm->Timer2 = 0;
    pEm->Timer3 = 0;
    pEm->Neck_flg |= NECK_FLG_DISABLE;

    pFp->Turn_rev = 0;
}

static VOID Em33_Mv_atck10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register EM33_FREE* pFp; // local alias for this enemy's private work (Free[])
    register PLAYER_WORK* pTg; // local alias for the player (G.Player), the enemy's target
    register ULONG chr_type; // current sequence word (frame event flags)
    register ULONG d0;       // the part after the attacking arm's touch_tbl part

    pTg = &G.Player;
    pFp = EF(pEm);

    Spd_get(pEm, Kan, Seq, JOINT_FWD);
    if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100)))
    {
        chr_type = *pEm->pNow_seq;
        pEm->Routine_1 = 2;
        *(USHORT*)&pEm->Routine_2 = 0;
        if (EF(pEm)->Turn_on == 0)
        {
            pFp->No_atck[EF(pEm)->Em_keep] = (SCHAR)pEm->Timer2 + 10 + (Rnd() & 7);
        }
        Mv_turn_ck(pEm);
        Mv_kill_ck(pEm);
        EF(pEm)->Turn_on = 0;
        EF(pEm)->No_jump = (pEm->Timer2 << 2) + 60;
    }
    else
    {
        chr_type = *pEm->pNow_seq;

        if (pEm->Routine_3 == 0 && pEm->Timer1 != 0 && (chr_type & 0x20000))
        {
            if (Goto00_ck(pEm, pTg->Pos_x, pTg->Pos_z, 0x440) && !((0x5A0 >> (Rnd() & 15)) & 1))
            {
                pEm->Routine_3 = 1;
                EF(pEm)->Turn_on = 1;
            }
            else
            {
                Goto00(pEm, pTg->Pos_x, pTg->Pos_z, 0x40);
                *(USHORT*)&pEm->Routine_2 = 0x100;
                pFp->Em_keep ^= 1;
            }
        }
    }

    Add_speedXZ(pEm, 0);
    Em_seq_sound(pEm);

    if ((chr_type & 0x10000) && *(SCHAR*)&pEm->Timer2 == 0)
    {
        if (Arm_atck_ck(pEm, pFp->Em_keep))
        {
            Snd_se_enem(3, pEm);
            pEm->Timer2 = 15;
            pEm->Timer3 = 3;
            Set_blood((ENEMY_WORK*)&G.Player, 8, 0);
        }
    }

    d0 = touch_tbl[pFp->Em_keep * 2] + 1;
    Arm_spark_ck(pEm, d0);
}

static LONG Arm_spark_ck(ENEMY_WORK* pEm, UCHAR no)
{
    register PARTS_W* pP_ptr; // walking pointer into this enemy's part work table
    register SHORT x; // arm part X in world space
    register SHORT z; // arm part Z in world space

    if (*pEm->pNow_seq & 0x1000000)
    {
        if (Ck_schit(pEm, no, 100))
        {
            pP_ptr = &pEm->pSin_parts_ptr[no];
            x = pP_ptr->Workm.t[0];
            z = pP_ptr->Workm.t[2];

            if (x > -3700 && x < 15400)
            {
                if (z > -22000 && z < -11000)
                {
                    Snd_se_enem(5, pEm);
                    Set_blood(pEm, no - 1, 6);
                    Set_blood(pEm, no, 6);
                    Set_blood(pEm, no + 1, 6);
                    return 1;
                }
            }
        }
    }

    return 0;
}

static VOID Em33_Mv_atck20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register EM33_FREE* pFp; // local alias for this enemy's private work (Free[])
    register ULONG d0; // arm selector, then part number from the touch table

    pFp = EF(pEm);

    if (pEm->Routine_3 == 0)
    {
        pEm->Routine_3 = 1;
        d0 = EF(pEm)->Em_keep;
        if (d0 == 0)
        {
            SET_MOVE(pEm, 7, 46, 15);
        }
        else
        {
            SET_MOVE(pEm, 8, 38, 15);
        }
        d0 = touch_tbl[d0 * 2] + 1;
        Set_blood(pEm, d0, 6);
        Set_blood(pEm, d0 + 1, 6);
        Set_blood(pEm, d0 + 2, 6);
    }

    if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100)))
    {
        pEm->Routine_1 = 2;
        *(USHORT*)&pEm->Routine_2 = 0;
        pFp->No_atck[pFp->Em_keep] = 30;
        Mv_turn_ck(pEm);
        pFp->Turn_on = 0;
    }
}

static VOID Mv_kill_ck(ENEMY_WORK* pEm)
{
    if (G.Player.Life < 0)
    {
        pEm->Routine_1 = 1;
        *(USHORT*)&pEm->Routine_2 = 0;
        pEm->Be_flg |= (EM_BE_DYING | SC_AT | EM_BE_OBJ_INTERACT);
    }
}

static VOID Em33_Mv_combo(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Mv_combo_tbl[pEm->Routine_2](pEm, Kan, Seq);
}

static VOID Em33_Mv_combo00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_3)
    {
    case 0:
        pEm->Routine_3 = 1;
        SET_MOVE(pEm, 9, 0, 15);
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
        EF(pEm)->Em_keep = Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x20);
        EF(pEm)->Turn_rev = 0;
        pEm->Neck_flg |= NECK_FLG_DISABLE;
        break;

    case 1:

        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
        Add_speedXZ(pEm, 0);
        pEm->Cdir_y += EF(pEm)->Em_keep;

        if (*pEm->pNow_seq & 0x70000)
        {
            if (Combo_atck_ck(pEm, 3))
            {
                Snd_se_enem(13, pEm);
                *(USHORT*)&pEm->Routine_2 = 1;
                break;
            }
        }

        if (*pEm->pNow_seq & 0x80000)
        {
            pEm->Routine_3 = 2;
            SET_MOVE(pEm, 12, 0, 15);
            Spd_get(pEm, Kan, Seq, JOINT_FWD);
            Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
        }
        break;

    case 2:

        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100)))
        {
            pEm->Routine_1 = 2;
            *(USHORT*)&pEm->Routine_2 = 0;
            EF(pEm)->Status = 0;
            EF(pEm)->No_atck[0] = 30;
            Snd_se_enem(10, pEm);
        }
        Add_speedXZ(pEm, 0);
    }

    Em_seq_sound(pEm);
}

static VOID Em33_Mv_combo10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register ULONG d0; // combo hit index from the current sequence word, then touch table part

    if (pEm->Routine_3 == 0)
    {
        pEm->Routine_3 = 1;
        *(SCHAR*)&pEm->Timer2 = 4;
        pEm->Timer3 = 4;
    }

    Spd_get(pEm, Kan, Seq, JOINT_FWD);
    if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100)))
    {
        *(USHORT*)&pEm->Routine_2 = 2;
    }

    Add_speedXZ(pEm, 0);
    Em_seq_sound(pEm);

    if (d0 = (*pEm->pNow_seq >> 16) & 7)
    {
        if ((SCHAR)pEm->Timer2 != d0)
        {
            if (Combo_atck_ck(pEm, d0 - 1))
            {
                Snd_se_enem(d0 < 3 ? 3 : 13, pEm);
                *(SCHAR*)&pEm->Timer2 = d0;
                pEm->Timer3 = 4;
            }
        }
    }

    if (pEm->Timer3)
    {
        d0 = touch_tbl[((SCHAR)pEm->Timer2 - 1) << 1];
        if ((SCHAR)pEm->Timer2 < 3)
        {
            Set_blood(pEm, d0 + 1, 1);
            Set_blood(pEm, d0 + 3, 1);
        }
        else
        {
            Set_blood(pEm, d0, 1);
        }
        pEm->Timer3--;
    }

    // indexes by Timer2, not Timer2 - 1 as above, so it tests the next entry's part
    Arm_spark_ck(pEm, touch_tbl[(SCHAR)pEm->Timer2 * 2] + 1);
}

static VOID Em33_Mv_combo20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_3)
    {
    case 0:
        pEm->Routine_3 = 1;
        SET_MOVE(pEm, 6, 0, 15);
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
        Snd_se_enem(11, pEm);
        break;

    case 1:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100)))
        {
            pEm->Routine_3 = 2;
            pEm->Timer0 = 31;
            SET_MOVE(pEm, 0, 0, 63);
            Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x40));
        }
        Add_speedXZ(pEm, 0);
        break;

    case 2:
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x40));
        if (--pEm->Timer0 == 0)
        {
            pEm->Routine_1 = 2;
            *(USHORT*)&pEm->Routine_2 = 0;
            EF(pEm)->Status = 0;
            EF(pEm)->No_atck[0] = 60;
            Mv_kill_ck(pEm);
        }
    }
}

static VOID Em33_Mv_critical(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Mv_critical_tbl[pEm->Routine_2](pEm, Kan, Seq);
}

static VOID Em33_Mv_critical00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PLAYER_WORK* pTg; // local alias for the player (G.Player), the enemy's target

    pTg = &G.Player;

    switch (pEm->Routine_3)
    {
    case 0:
        pEm->Routine_3 = 1;
        SET_MOVE(pEm, 6, 0, 15);
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
        Add_speedXZ(pEm, 0);
        pEm->Neck_flg |= NECK_FLG_DISABLE;
        break;

    case 1:

        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
        Add_speedXZ(pEm, 0);
        if (*pEm->pNow_seq & 0x10000)
        {
            pEm->Routine_3 = 2;
            EF(pEm)->Em_keep = 0;
            if (Goto00_ck(pEm, pTg->Pos_x, pTg->Pos_z, 0x40))
            {
                EF(pEm)->Em_keep = Goto00_ck(pEm, pTg->Pos_x, pTg->Pos_z, 0x10);
            }
        }

        break;

    case 2:

        pEm->Routine_3 = 3;
        SET_MOVE(pEm, 11, 0, 15);
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
        break;

    case 3:

        pEm->Cdir_y += EF(pEm)->Em_keep;
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
        Add_speedXZ(pEm, 0);
        if (*pEm->pNow_seq & 0x10000)
        {
            if (Arm_touch_ck(pEm, 4))
            {
                if (pTg->Life < 20 && Cdir_ck(pEm, pTg) == 0)
                {
                    *(USHORT*)&pEm->Routine_2 = 1;
                    Snd_se_enem(4, pEm);
                    break;
                }
                else
                {
                    if (Pl_life_down(EM33_CRITICAL_DAMAGE, 0) != 2)
                    {
                        Em33_Pl_to_dmg(Cdir_ck(pEm, &G.Player));
                    }
                    else
                    {
                        Em33_Pl_to_die();
                    }
                    Snd_se_enem(13, pEm);
                    Set_blood(pEm, 6, 1);
                }
            }
        }

        if (*pEm->pNow_seq & 0x20000)
        {
            pEm->Routine_3 = 4;
        }

        break;

    case 4:

        pEm->Routine_3 = 5;
        SET_MOVE(pEm, 12, 0, 15);
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
        break;

    case 5:

        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100)))
        {
            pEm->Routine_1 = 2;
            *(USHORT*)&pEm->Routine_2 = 0;
            EF(pEm)->Status = 0;
            EF(pEm)->No_atck[0] = 60;
            Snd_se_enem(10, pEm);
            Mv_kill_ck(pEm);
        }
        Add_speedXZ(pEm, 0);
    }
}

static VOID Em33_Mv_critical10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr; // walking pointer into this enemy's part work table
    register PLAYER_WORK* pTg; // local alias for the player (G.Player), the enemy's target
    register ULONG chr_type; // current sequence word (frame event flags)
    register ULONG i;

    if (pEm->Routine_3 == 0)
    {
        pEm->Routine_3 = 1;
        pTg = &G.Player;

        pEm->Be_flg |= EM_BE_DYING;
        pEm->Damage_cnt |= 0x80;

        pTg->pEnemy_ptr = (ULONG*)pEm;
        *(ULONG*)&pTg->Routine_0 = 6;
        pTg->pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
        pTg->pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
        pTg->Damage_cnt |= 0x80;
        Set_base_pos(pTg, Kan, Seq, JOINT_FWD);
        pTg->Cdir_y = pEm->Cdir_y + 0x800;
        pTg->Be_flg |= (EM_BE_DYING | SC_AT | EM_BE_OBJ_INTERACT);

        EF(pEm)->Core_rno0 = 1;
        EF(pEm)->Core_rno1 = 1;

        pP_ptr = &pEm->pSin_parts_ptr[6];
        pP_ptr->Poly_rgb = 0xF0F3F;

        G.System_flg |= SYS_DIE_BLOOD;
        G.System_flg |= SYS_GAME_OVER;
    }

    Spd_get(pEm, Kan, Seq, JOINT_FWD);
    if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100)))
    {
        *(USHORT*)&pEm->Routine_2 = 2;
    }

    Add_speedXZ(pEm, 0);
    Em_seq_sound(pEm);

    chr_type = *pEm->pNow_seq;
    if (chr_type & 0x100000)
    {
        if ((0x5FFA >> (Rnd() & 15)) & 1)
        {
            Set_blood(pEm, 6, Rnd() & 1);
        }

        if ((0x17E4 >> (Rnd() & 15)) & 1)
        {
            Set_blood(pEm, 6, 9);
        }
    }

    if (chr_type & 0x400000)
    {
        for (i = 14; i < 17; i++)
        {
            pP_ptr = &pEm->pSin_parts_ptr[i];
            pP_ptr->Poly_rgb = 0xF0F3F;
        }
        for (i = 20; i < 23; i++)
        {
            pP_ptr = &pEm->pSin_parts_ptr[i];
            pP_ptr->Poly_rgb = 0xF0F3F;
        }
    }

    if (chr_type & 0x200000)
    {
        Set_blood(pEm, 15, 1);
        Set_blood(pEm, 21, 1);
        if ((0x17E4 >> (Rnd() & 15)) & 1)
        {
            Set_blood(pEm, 14, 0);
            Set_blood(pEm, 16, 0);
            Set_blood(pEm, 20, 0);
            Set_blood(pEm, 22, 0);
        }
    }
}

static VOID Em33_Mv_critical20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_3)
    {
    case 0:
        pEm->Routine_3 = 1;
        SET_MOVE(pEm, 6, 0, 15);
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
        Snd_se_enem(10, pEm);
        break;

    case 1:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100)))
        {
            pEm->Routine_3 = 2;
            SET_MOVE(pEm, 0, 0, 255);
        }
        Add_speedXZ(pEm, 0);
        break;

    case 2:
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 15));
    }
}

static VOID Em33_Mv_jump(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Mv_jump_tbl[pEm->Routine_2](pEm, Kan, Seq);
}

static VOID Em33_Mv_jump00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_3)
    {
    case 0:
        pEm->Routine_3 = 1;
        SET_MOVE(pEm, 13, 0, 15);
        pEm->Spd_x = SquareRoot0((5000 - pEm->Pos_x) * (5000 - pEm->Pos_x) + (-16600 - pEm->Pos_z) * (-16600 - pEm->Pos_z)) / 17;

        pEm->Spd_y = -1354;
        pEm->Spd_z = 0;

        EF(pEm)->Em_keep = Direction_ck(pEm->Pos_x, pEm->Pos_z, 5000, -16600);
        EF(pEm)->Turn_rev = 0;
        pEm->Neck_flg |= NECK_FLG_DISABLE;

    case 1:

        Die_move_rot(pEm, 0x80);
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
        if (*pEm->pNow_seq & 0x10000)
        {
            pEm->Routine_3 = 2;
            pEm->Timer3 = 0;
            pEm->Be_flg |= SC_AT;
            EF(pEm)->Jump_flg = 1;
            pEm->Damage_cnt |= 0x80;
            Snd_se_enem(6, pEm);
            Pad_vib_set1(8, 0x64, 0);
        }
        break;

    case 2:

        Add_speedXYZ(pEm, 0, 0);
        if (pEm->Timer3 == 0)
        {
            if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100)))
            {
                pEm->Timer3 = 1;
                pEm->Be_flg |= KAGE_MASK;
            }
        }

        pEm->Spd_y += 80;
        if (pEm->Spd_y >= 0 && pEm->Pos_y >= -6000)
        {
            *(USHORT*)&pEm->Routine_2 = 1;
            pEm->Pos_x = 5000;
            pEm->Pos_y = -6000;
            pEm->Pos_z = -16600;
            Snd_se_enem(7, pEm);
            EF(pEm)->Yure_type = STAT_QUAKE_SMALL_NO;
            EF(pEm)->Yure_time = 7;
            Pad_vib_set1(8, 0x64, 0);
        }
    }

    pEm->nFloor = pEm->Pos_y / 1800;
}

static VOID Em33_Mv_jump10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (pEm->Routine_3 == 0)
    {
        pEm->Routine_3 = 1;
        SET_MOVE(pEm, 1, 0, 15);
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
        pEm->Timer0 = SquareRoot0((5000 - G.Player.Pos_x) * (5000 - G.Player.Pos_x) + (-16600 - G.Player.Pos_z) * (-16600 - G.Player.Pos_z)) >> 4;

        pEm->Type |= EM_TYPE_SCE_FLG | 0x400;
    }

    Spd_get(pEm, Kan, Seq, JOINT_FWD);
    Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
    pEm->Timer0 -= abs(pEm->Spd_x);
    if (pEm->Timer0 < 0)
    {
        *(USHORT*)&pEm->Routine_2 = 2;
    }
}

static VOID Em33_Mv_jump20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PLAYER_WORK* pTg; // local alias for the player (G.Player), the enemy's target
    register ULONG area;  // guide area index of the landing destination
    register SHORT* pB;   // room block entry of the destination area

    pTg = &G.Player;

    switch (pEm->Routine_3)
    {
    case 0:
        pEm->Routine_3 = 1;

        SET_MOVE(pEm, 13, 0, 15);
        area = (SCHAR)down_dest_tbl[Guide_check(pTg->Pos_x, pTg->Pos_z)];
        pB = G.pRoom->pBlock + area * 6 + 2; // block's X/Z bounds for the destination area
        pEm->Dest_x = (pB[0] + pB[2]) >> 1;
        pEm->Dest_z = (pB[1] + pB[3]) >> 1;

        pEm->Spd_x = SquareRoot0((pEm->Dest_x - pEm->Pos_x) * (pEm->Dest_x - pEm->Pos_x) + (pEm->Dest_z - pEm->Pos_z) * (pEm->Dest_z - pEm->Pos_z)) / 22;

        pEm->Spd_y = -852;
        pEm->Spd_z = 0;
        EF(pEm)->Em_keep = Direction_ck(pEm->Pos_x, pEm->Pos_z, pEm->Dest_x, pEm->Dest_z);

        pEm->Cdir_y = EF(pEm)->Em_keep;
        pEm->Be_flg |= EM_BE_FALLING;

    case 1:

        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
        if (*pEm->pNow_seq & 0x10000)
        {
            pEm->Routine_3 = 2;
            pEm->Timer3 = 0;
            Snd_se_enem(6, pEm);
        }
        break;

    case 2:

        Add_speedXYZ(pEm, EF(pEm)->Em_keep - pEm->Cdir_y, 0);
        if (pEm->Timer3 == 0)
        {
            if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100)))
            {
                pEm->Timer3 = 1;
            }
        }

        pEm->nFloor = pEm->Pos_y / 1800;

        pEm->Spd_y += 80;
        if (pEm->Spd_y >= 852 && pEm->Spd_x != 0)
        {
            pEm->Be_flg &= ~(EM_BE_FALLING | SC_AT | KAGE_MASK);
            pEm->Spd_x = 0;
            pEm->Cdir_y = Direction_ck(pEm->Pos_x, pEm->Pos_z, pTg->Pos_x, pTg->Pos_z);

            pEm->Type &= (USHORT)~(EM_TYPE_SCE_FLG | 0x400);
        }

        if (pEm->Pos_y + 200 >= pEm->Ground)
        {
            pEm->Routine_3 = 3;

            SET_MOVE(pEm, 14, 0, 3);
            pEm->Timer2 = 1;
            EF(pEm)->Jump_flg = 0;

            Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x400));
            pEm->Pos_x = pEm->Dest_x;
            pEm->Pos_y = pEm->Ground;
            pEm->Pos_z = pEm->Dest_z;
            pEm->nFloor = 0;
            pEm->Timer3 = 0;
            pEm->Damage_cnt &= 0x7F;
            pEm->Type &= (USHORT)~(EM_TYPE_SCE_FLG | 0x400);
            Pad_vib_set1(8, 0x8C, 0);
        }

        break;

    case 3:

        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x400)))
        {
            EF(pEm)->Jump_flg = 0;

            pEm->Routine_1 = 2;
            *(USHORT*)&pEm->Routine_2 = 0;

            EF(pEm)->No_jump = 60;
            if ((0x57EA >> (Rnd() & 15)) & 1)
            {
                EF(pEm)->No_jump += 60;
            }

            Mv_kill_ck(pEm);
        }
        Em_seq_sound(pEm);

        if ((*pEm->pNow_seq & 0x10000) && *(SCHAR*)&pEm->Timer2 == 0)
        {
            if (Arm_atck_ck(pEm, 0))
            {
                pEm->Timer2 = 1;
                pEm->Timer3 = 3;
                Snd_se_enem(3, pEm);
                Set_blood((ENEMY_WORK*)&G.Player, 8, 0);
            }
        }

        if (*pEm->pNow_seq & 0x8000000)
        {
            EF(pEm)->Yure_type = STAT_QUAKE_LARGE_NO;
            EF(pEm)->Yure_time = 7;
        }

        Arm_spark_ck(pEm, 14);

        if (pEm->Timer3)
        {
            Set_blood(pEm, 14, 1);
            Set_blood(pEm, 16, 1);
            pEm->Timer3--;
        }
    }
}

static LONG jump_ck_main(ENEMY_WORK* pEm, LONG Type)
{
    register ULONG Pa;    // guide area index of the player
    register ULONG Ea;    // guide area index of this enemy
    register CHAR* pTbl;  // selected 11x11 half of jump_dest_tbl

    Pa = Guide_check(G.Player.Pos_x, G.Player.Pos_z);
    Ea = Guide_check(pEm->Pos_x, pEm->Pos_z);

    if (Type == 0)
    {
        pTbl = jump_dest_tbl;
    }
    else
    {
        pTbl = &jump_dest_tbl[121];
    }

    return (SCHAR)*(pTbl + Ea * 11 + Pa); // 11x11 lookup
}

static VOID Mv_jump_ck(ENEMY_WORK* pEm)
{
    register ULONG lim; // Life threshold by difficulty; below it the second jump table is used

    if (G.Player.Life < 0)
    {
        return;
    }

    lim = (G.System_flg & SYS_EASY_MODE) ? 375 : 450;

    if (EF(pEm)->No_jump == 0)
    {
        if (jump_ck_main(pEm, (ULONG)(pEm->Life + 0) < lim) == 0)
        {
            if ((0x1A0 >> (Rnd() & 15)) & 1)
            {
                pEm->Routine_1 = 7;
                *(USHORT*)&pEm->Routine_2 = 0;
            }
        }
    }
}

static VOID Em33_Mv_yoro(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case 0:
        pEm->Routine_2 = 1;
        SET_MOVE(pEm, 4, 0, 15);
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
        Snd_se_enem(10, pEm);
        break;

    case 1:

        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
        if (*pEm->pNow_seq & 0x10000)
        {
            pEm->Damage_cnt &= 0x7F;
            if (jump_ck_main(pEm, 1) == 0)
            {
                EF(pEm)->No_yoro = 0;
                *(ULONG*)&pEm->Routine_0 = 0x701;
            }
            else
            {
                *(USHORT*)&pEm->Routine_2 = 2;
            }
        }

        Add_speedXZ(pEm, 0);
        break;

    case 2:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100)))
        {
            *(ULONG*)&pEm->Routine_0 = 0x201;
            EF(pEm)->No_yoro = 0;
        }
        Add_speedXZ(pEm, 0);
    }
}

static VOID Em33_Mv_ikaku(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (pEm->Routine_2 == 0)
    {
        pEm->Routine_2 = 1;

        EF(pEm)->Status = 2;
        SET_MOVE(pEm, 6, 0, 15);
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
        Snd_se_enem(11, pEm);
    }
    else
    {
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100)))
        {
            pEm->Damage_cnt &= 0x7F;
            *(ULONG*)&pEm->Routine_0 = 0x201;
            EF(pEm)->No_yoro = 0;
        }
        Add_speedXZ(pEm, 0);
    }
}

static VOID Em33_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (pEm->Routine_2 == 0)
    {
        Em33_dmg_nml00(pEm, Kan, Seq);
    }
    else
    {
        Em33_dmg_nml10(pEm, Kan, Seq);
    }
    Em33_Yure_ck(pEm);
}

static VOID Em33_dmg_nml00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register EM33_FREE* pFp; // local alias for this enemy's private work (Free[])
    register LONG lim; // Life threshold that selects the yoro table

    pFp = EF(pEm);

    em33_dmg_init[pEm->Routine_1 - 1](pEm, Kan, Seq);

    EF(pEm)->Core_rno0 = 2;
    EF(pEm)->Core_rno1 = 0;

    if (pEm->Routine_1 != ITEM_16)
    {
        Snd_se_enem(2, pEm);
    }

    if (pEm->Routine_1 != ITEM_01)
    {
        // two offset blood sprays
        SVECTOR Ofs;           // blood spray offset from the part
        register UCHAR parts;  // part number the blood sprays from
        register UCHAR type;   // blood spray type for this damage routine

        parts = blood_pos_tbl[pEm->Damage_no % 3];
        type = dieblood_type_tbl[pEm->Routine_1 - 1];
        Ofs.vx = 300;
        Ofs.vy = 0;
        Ofs.vz = 0;
        Set_blood_ofs(pEm, parts, type, &Ofs);
        Ofs.vx = -100;
        Set_blood_ofs(pEm, parts, type, &Ofs);
    }

    if (G.Player.Life < 20 || pFp->Jump_flg || pFp->No_yoro)
    {
        *(ULONG*)&pEm->Routine_0 = (pFp->Rno3_stk << 24) + ((pFp->Rno2_stk << 16) + (pFp->Rno1_stk << 8) + 1);
        Em33_Move(pEm, Kan, Seq);
        return;
    }

    lim = (G.System_flg & SYS_EASY_MODE) ? 500 : 600; // easy / normal threshold
    if (pEm->Life >= lim)
    {
        EF(pEm)->Dmg_stk -= yoro_tbl00[pEm->Routine_1 - 1];
        if (EF(pEm)->Dmg_stk <= 0)
        {
            EF(pEm)->Turn_on = 0;
            EF(pEm)->Dmg_stk = 40;
            EF(pEm)->No_yoro = 1;
            *(ULONG*)&pEm->Routine_0 = 0x801;
            pEm->Spd_x = EF(pEm)->Spdx_stk;
            pEm->Spd_y = EF(pEm)->Spdy_stk;
            pEm->Spd_z = EF(pEm)->Spdz_stk;
            EF(pEm)->Rno1_stk = pEm->Routine_1;
            EF(pEm)->Rno2_stk = pEm->Routine_2;
            EF(pEm)->Rno3_stk = pEm->Routine_3;
            return;
        }
    }
    else
    {
        EF(pEm)->Dmg_stk -= yoro_tbl01[pEm->Routine_1 - 1];
        if (EF(pEm)->Dmg_stk <= 0)
        {
            EF(pEm)->Turn_on = 0;
            EF(pEm)->Dmg_stk = 40;

            if (EF(pEm)->Status == 0)
            {
                EF(pEm)->No_yoro = 1;
                *(ULONG*)&pEm->Routine_0 = 0x901;
                pEm->Spd_x = EF(pEm)->Spdx_stk;
                pEm->Spd_y = EF(pEm)->Spdy_stk;
                pEm->Spd_z = EF(pEm)->Spdz_stk;
                EF(pEm)->Rno1_stk = pEm->Routine_1;
                EF(pEm)->Rno2_stk = pEm->Routine_2;
                EF(pEm)->Rno3_stk = pEm->Routine_3;
                return;
            }
        }
    }
    *(ULONG*)&pEm->Routine_0 = (EF(pEm)->Rno3_stk << 24) + ((EF(pEm)->Rno2_stk << 16) + (EF(pEm)->Rno1_stk << 8) + 1);

    Em33_Move(pEm, Kan, Seq);
}

static VOID Em33_dmg_nml10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Spd_get(pEm, Kan, Seq, JOINT_FWD);
    if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100)))
    {
        pEm->Damage_cnt &= 0x7F;
        *(ULONG*)&pEm->Routine_0 = 0x201;
        EF(pEm)->Rno1_stk = pEm->Routine_1;
        EF(pEm)->Rno2_stk = pEm->Routine_2;
        EF(pEm)->Rno3_stk = pEm->Routine_3;
    }
    Add_speedXZ(pEm, 0);
}

static VOID Em33_dmg_nml(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
}

static VOID Em33_dmg_mag(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    EF(pEm)->Mg_r0 = 1;
}

static VOID Em33_dmg_combo(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Set_blood(pEm, blood_rnd[((pEm->Damage_no % 3) << 2) + (Rnd() & 3)], dieblood_type_tbl[pEm->Routine_1 - 1]);
}

static VOID Em33_dmg_fire(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register ULONG i;
    register ULONG max; // number of blood sprays
    register ULONG add; // 0 or 4 by damage number; added before the & 7, so it does not change the range
    register ULONG rno; // damage routine number (Routine_1)

    rno = pEm->Routine_1;
    if (rno == ITEM_16)
    {
        if (EF(pEm)->No_fire)
        {
            return;
        }

        EF(pEm)->No_fire = 30;
    }

    add = (pEm->Damage_no % 3) ? 4 : 0;

    max = (rno == ITEM_10 || rno == ITEM_16) ? 6 : 3;
    for (i = 0; i < max; i++)
    {
        Set_blood(pEm, blood_rnd[(add + Rnd()) & 7], 2);
    }
}

static VOID Em33_dmg_H2SO4(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register ULONG i;
    register ULONG add; // blood_rnd base offset chosen by the damage number

    add =(pEm->Damage_no % 3) ? 4 : 0;

    if (pEm->Routine_0 == 2)
    {
        for (i = 0; i < 3; i++)
        {
            Set_blood(pEm, blood_rnd[add + (Rnd() & 7)], 4);
        }
    }
    else
    {
        for (i = 0; i < 4; i++)
        {
            Set_blood(pEm, blood_rnd[add + (Rnd() & 7)], 5);
        }
    }
}

static VOID Em33_dmg_spark(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (pEm->Routine_0 == 2)
    {
        EF(pEm)->Biri_cnt = 15;
        Set_blood(pEm, blood_rnd[(Rnd() & 3) + 8], 4);
        Set_blood(pEm, blood_rnd[(Rnd() & 3) + 8], 4);
    }
    else
    {
        EF(pEm)->Biri_cnt = 45;
        Set_blood(pEm, blood_rnd[(Rnd() & 3) + 8], 4);
        Set_blood(pEm, blood_rnd[(Rnd() & 3) + 8], 4);
        Set_blood(pEm, blood_rnd[(Rnd() & 3) + 8], 8);
    }
}

static VOID Em33_magdmg(ENEMY_WORK* pEm)
{
    SVECTOR Sv0; // effect spawn position / scratch vector
    SVECTOR Sv1; // spray origin rotated into world space
    SVECTOR Sv2; // per-step spray advance rotated into world space
    MATRIX M;    // rotation toward the player used to orient the spray
    SHORT Dir; // copy of the stored direction
    PARTS_W* pP_ptr; // part 9 work, the spray origin height

    switch (EF(pEm)->Mg_r0)
    {
    case 0:
        break;

    case 1:
        EF(pEm)->Mg_r0 = 2;
        EF(pEm)->Mg_t0 = 0;
        EF(pEm)->Mg_dir = Direction_ck(pEm->Pos_x, pEm->Pos_z, G.Player.Pos_x, G.Player.Pos_z);

    case 2:

        Sv0.vx = 0;
        Dir = Sv0.vy = EF(pEm)->Mg_dir;
        Sv0.vz = 0;
        RotMatrix(&Sv0, &M);

        Sv0.vx = -(EF(pEm)->Mg_t0 * 100);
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

        pP_ptr = pEm->pSin_parts_ptr + 9;
        Sv0.vx = Sv1.vx + pEm->Pos_x;
        Sv0.vy = Sv1.vy + pP_ptr->Workm.t[1];
        Sv0.vz = Sv1.vz + pEm->Pos_z;
        Esp_call(ESP_BIT(0x00, ESP_TYPE(1, 0), 0x65C - EF(pEm)->Mg_t0 * 36 - Rnd()), Dir, &GsIDMATRIX, &Sv0);

        EF(pEm)->Mg_t0++;
        Sv0.vx = Sv1.vx + pEm->Pos_x + Sv2.vx + 0x80 - Rnd();
        Sv0.vz = Sv1.vz + pEm->Pos_z + Sv2.vz + 0x80 - Rnd();
        Esp_call(ESP_BIT(0x00, ESP_TYPE(1 - (Rnd() & 1), 0), 0x65C - EF(pEm)->Mg_t0 * 36 - Rnd()), Dir, &GsIDMATRIX, &Sv0);

        if (EF(pEm)->Mg_t0 == 1)
        {
            Esp_call(ESP_BIT(0x00, ESP_TYPE(2, 0), 0x17D0), Dir + 0x800, &GsIDMATRIX, &Sv0);
            Esp_call(ESP_BIT(0x00, ESP_TYPE(2, 0), 0xC18), Dir + 0x800, &GsIDMATRIX, &Sv0);
        }

        EF(pEm)->Mg_t0++;
        Sv0.vx = Sv1.vx + pEm->Pos_x + (Sv2.vx << 1);
        Sv0.vz = Sv1.vz + pEm->Pos_z + (Sv2.vz << 1);
        Esp_call(ESP_BIT(0x00, ESP_TYPE(1, 0), 0x65C - EF(pEm)->Mg_t0 * 36 - Rnd()), Dir, &GsIDMATRIX, &Sv0);

        EF(pEm)->Mg_t0++;
        Sv0.vx = Sv1.vx + pEm->Pos_x + Sv2.vx * 3 + 0x80 - Rnd();
        Sv0.vz = Sv1.vz + pEm->Pos_z + Sv2.vz * 3 + 0x80 - Rnd();
        Esp_call(ESP_BIT(0x00, ESP_TYPE(1 - (Rnd() & 1), 0), 0x65C - EF(pEm)->Mg_t0 * 36 - Rnd()), Dir, &GsIDMATRIX, &Sv0);

        EF(pEm)->Mg_t0++;
        Sv0.vx = Sv1.vx + pEm->Pos_x + (Sv2.vx << 2);
        Sv0.vz = Sv1.vz + pEm->Pos_z + (Sv2.vz << 2);
        Esp_call(ESP_BIT(0x00, ESP_TYPE(1, 0), 0x65C - EF(pEm)->Mg_t0 * 36 - Rnd()), Dir, &GsIDMATRIX, &Sv0);

        EF(pEm)->Mg_t0++;
        Sv0.vx = Sv1.vx + pEm->Pos_x + Sv2.vx * 5 + 0x80 - Rnd();
        Sv0.vz = Sv1.vz + pEm->Pos_z + Sv2.vz * 5 + 0x80 - Rnd();
        Esp_call(ESP_BIT(0x00, ESP_TYPE(1 - (Rnd() & 1), 0), 0x65C - EF(pEm)->Mg_t0 * 36 - Rnd()), Dir, &GsIDMATRIX, &Sv0);

        EF(pEm)->Mg_t0++;
        Sv0.vx = Sv1.vx + pEm->Pos_x + Sv2.vx * 6;
        Sv0.vz = Sv1.vz + pEm->Pos_z + Sv2.vz * 6;
        Esp_call(ESP_BIT(0x00, ESP_TYPE(1, 0), 0x65C - EF(pEm)->Mg_t0 * 36 - Rnd()), Dir, &GsIDMATRIX, &Sv0);

        EF(pEm)->Mg_t0++;
        Sv0.vx = Sv1.vx + pEm->Pos_x + Sv2.vx * 7 + 0x80 - Rnd();
        Sv0.vz = Sv1.vz + pEm->Pos_z + Sv2.vz * 7 + 0x80 - Rnd();
        Esp_call(ESP_BIT(0x00, ESP_TYPE(1 - (Rnd() & 1), 0), 0x65C - EF(pEm)->Mg_t0 * 30 - Rnd()), Dir, &GsIDMATRIX, &Sv0);

        if (EF(pEm)->Mg_t0++ >= 17)
        {
            EF(pEm)->Mg_r0 = 0;
        }
    }
}

static LONG Die_move_rot(ENEMY_WORK* pEm, SHORT rot)
{
    register SHORT d0; // signed angle remaining to the escape direction

    d0 = EF(pEm)->Em_keep - (pEm->Cdir_y & 0xFFF);
    if (abs(d0) >= rot)
    {
        if (abs(d0) >= 0x800)
        {
            d0 = -d0;
        }

        pEm->Cdir_y += (d0 > 0) ? rot : -rot;
        return 0;
    }
    return 1;
}

static VOID Em33_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register LONG d0; // angle remaining to the escape direction, then the Y that ends the fall

    switch (pEm->Routine_2)
    {
    case 0:
        pEm->Routine_2 = 1;
        SET_MOVE(pEm, 4, 0, 15);
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
        EF(pEm)->Em_keep = esc_rot_tbl[Guide_check(pEm->Pos_x, pEm->Pos_z)];
        pEm->Timer2 = (EF(pEm)->Em_keep & 0x3FF) != 0;
        pEm->Timer0 = 45;
        pEm->Timer3 = 2;

        em33_dmg_init[pEm->Routine_1 - 1](pEm, Kan, Seq);
        EF(pEm)->Jump_flg = 0;
        Snd_se_enem(10, pEm);
        pEm->Neck_flg |= NECK_FLG_DISABLE;

        break;

    case 1:

        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100)))
        {
            pEm->Routine_2 = 2;
            SET_MOVE(pEm, 2, 0, 15);
            Spd_get(pEm, Kan, Seq, JOINT_FWD);
            Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
            pEm->Be_flg |= EM_BE_FALLING;
        }
        else
        {
            Add_speedXZ(pEm, 0);
        }

        break;

    case 2:

        Die_move_rot(pEm, 16);
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
        d0 = EF(pEm)->Em_keep - (pEm->Cdir_y & 0xFFF);
        if ((pEm->Sca_info & 1) && abs(d0) < 0x400)
        {
            pEm->Routine_2 = 3;
            SET_MOVE(pEm, 17, 0, 15);
            Spd_get(pEm, Kan, Seq, JOINT_FWD);
            Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
            Snd_se_enem(12, pEm);
            break;
        }
        Em_seq_sound(pEm);
        Add_speedXZ(pEm, 0);
        break;

    case 3:

        Die_move_rot(pEm, 24);
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
        Add_speedXZ(pEm, 0);
        if (*pEm->pNow_seq & 0x10000)
        {
            pEm->Routine_2 = 4;
            SET_MOVE(pEm, 18, 0, 15);
        }
        break;

    case 4:

        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100)))
        {
            pEm->Hokan_flg = 15;
        }

        if (*pEm->pNow_seq & 0x10000)
        {
            if (--pEm->Timer3 == 0)
            {
                pEm->Routine_2 = 5;
                pEm->Be_flg |= (EM_BE_DYING | SC_AT | EM_BE_OBJ_INTERACT);
                SET_MOVE(pEm, 19, 0, 15);
            }
        }

        break;

    case 5:

        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
        if (*pEm->pNow_seq & 0x10000)
        {
            pEm->Routine_2 = 6;
            pEm->Timer3 = 0;
            pEm->Spd_x = 220;
            pEm->Spd_y = -1000;

            EF(pEm)->Jump_flg = 1;
            pEm->Be_flg |= KAGE_MASK;
        }
        break;

    case 6:

        if (pEm->Timer3 == 0)
        {
            if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100)))
            {
                pEm->Timer3 = 1;
            }
        }

        Add_speedXYZ(pEm, 0, 0);
        pEm->Spd_y += 160;

        d0 = -1600;
        if (*(SCHAR*)&pEm->Timer2)
        {
            d0 = -1500;
        }
        if (pEm->Spd_y > 0 && d0 < pEm->Pos_y)
        {
            pEm->Routine_2 = 7;
            pEm->Pos_y = d0;
            SET_MOVE(pEm, 15, 0, 1);
            Snd_se_enem(*(SCHAR*)&pEm->Timer2 ? 9 : 8, pEm);

            break;
        }
        break;

    case 7:
        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x800)))
        {
            pEm->Routine_2 = 8;
            pEm->Spd_y = -900;
            SET_MOVE(pEm, 20, 0, 3);
            Snd_se_enem(6, pEm);
            Em_dead_flg_on(pEm);
        }
        break;

    case 8:

        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x400));
        Add_speedXYZ(pEm, 0, 0);
        pEm->Spd_y += 160;
        if (pEm->Spd_y >= 0)
        {
            pEm->Routine_2 = 9;
            Snd_se_enem(14, pEm);
        }
        break;

    case 9:

        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x400)))
        {
            pEm->Routine_2 = 10;
        }

        break;

    case 10:

        pEm->Pos_y -= 180;
        if (pEm->Pos_y < -13000)
        {
            pEm->Routine_2 = 11;
        }

        break;

    case 11:
        pEm->Routine_2 = 12;
    }

    if (pEm->Routine_2 < 12)
    {
        if (EF(pEm)->Jump_flg == 0)
        {
            if ((0x8000 >> (Rnd() & 15)) & 1)
            {
                Set_blood(pEm, blood_pos_tbl[pEm->Damage_no % 3], 0);
            }
        }
        else
        {
            if (pEm->Pos_y >= -9999)
            {
                if ((0x17E4 >> (Rnd() & 15)) & 1)
                {
                    Set_blood(pEm, 1, 9);
                    if ((0x17E4 >> (Rnd() & 15)) & 1)
                    {
                        Set_blood(pEm, 2, 9);
                    }
                }
            }
        }
    }
    Em33_Yure_ck(pEm);
}

static VOID Em33_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Em33_sce_tbl[pEm->Routine_1](pEm, Kan, Seq);
}

static VOID Em33_sce00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (pEm->Routine_2 == 0)
    {
        pEm->Routine_2 = 1;
        pEm->Sce_free1 = 0;
        SET_MOVE(pEm, 16, 19, 15);
        EF(pEm)->Core_rno0 = 1;
        EF(pEm)->Core_rno1 = 1;

        pEm->Be_flg |= KAGE_MASK;
        pEm->Neck_flg |= NECK_FLG_DISABLE;
    }

    if (pEm->Sce_free0 == 1)
    {
        pEm->Routine_1 = 1;
        *(USHORT*)&pEm->Routine_2 = 0;
    }
}

static VOID Em33_sce10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case 0:
        pEm->Routine_2 = 1;
        pEm->Spd_x = pEm->Spd_z = 0;
        pEm->Spd_y = 750;
        pEm->Timer3 = 0;
        pEm->Be_flg &= ~KAGE_MASK;

    case 1:

        Add_speedXYZ(pEm, 0, 0);
        if (pEm->Pos_y + 950 >= pEm->Ground && pEm->Timer3 == 0)
        {
            Snd_se_enem(8, pEm);
            pEm->Timer3 = 1;
            EF(pEm)->Yure_type = STAT_QUAKE_LARGE_NO;
            EF(pEm)->Yure_time = 10;
        }

        if (pEm->Pos_y + 200 >= pEm->Ground)
        {
            pEm->Routine_2 = 2;
            pEm->Pos_y = pEm->Ground;
            SET_MOVE(pEm, 14, 0, 0);
            Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
        }

        break;

    case 2:

        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100)))
        {
            pEm->Routine_2 = 3;
            SET_MOVE(pEm, 0, 0, 15);
        }
        break;

    case 3:

        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
        if (pEm->Sce_free0 == 2)
        {
            pEm->Routine_1 = 2;
            *(USHORT*)&pEm->Routine_2 = 0;
        }
    }
    Em33_Yure_ck(pEm);
}

static VOID Em33_sce20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register ULONG d0; // the part after touch_tbl entry 0's part

    if (pEm->Routine_2 == 0)
    {
        pEm->Routine_2 = 1;
        SET_MOVE(pEm, 7, 0, 15);
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
        pEm->Timer3 = 0;
        return;
    }

    Spd_get(pEm, Kan, Seq, JOINT_FWD);
    if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100)))
    {
        pEm->Routine_1 = 3;
        *(USHORT*)&pEm->Routine_2 = 0;
    }

    Add_speedXZ(pEm, 0);
    Em_seq_sound(pEm);

    if ((*pEm->pNow_seq & 0x10000) && pEm->Routine_3 == 0)
    {
        pEm->Routine_3 = 1;
        Snd_se_enem(3, pEm);
        pEm->Timer3 = 15;
    }

    d0 = touch_tbl[0] + 1;
    if (pEm->Timer3)
    {
        Set_blood(pEm, d0, 1);
        Set_blood(pEm, d0 + 2, 1);
        pEm->Timer3--;
    }
    Em33_Yure_ck(pEm);
}

static VOID Em33_sce30(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case 0:
        pEm->Routine_2 = 1;
        SET_MOVE(pEm, 0, 0, 15);
        pEm->Spd_y = -750;

    case 1:

        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
        if (pEm->Sce_free0 == 3)
        {
            pEm->Routine_2 = 2;
            SET_MOVE(pEm, 13, 0, 15);
        }
        break;

    case 2:

        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
        if (*pEm->pNow_seq & 0x10000)
        {
            pEm->Routine_2 = 3;
            pEm->Timer3 = 0;
            EF(pEm)->Jump_flg = 1;
            Snd_se_enem(6, pEm);
        }
        break;

    case 3:

        Add_speedXYZ(pEm, 0, 0);
        if (pEm->Timer3 == 0)
        {
            if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100)))
            {
                pEm->Timer3 = 1;
                pEm->Be_flg |= KAGE_MASK;
            }
        }

        if (pEm->Pos_y < -9000)
        {
            pEm->Routine_1 = 4;
            *(USHORT*)&pEm->Routine_2 = 0;
        }
    }
    Em33_Yure_ck(pEm);
}

static VOID Em33_sce40(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (pEm->Routine_2 == 0)
    {
        pEm->Routine_2 = 1;
        SET_MOVE(pEm, 0, 0, 15);
    }

    Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
    pEm->Sce_free1 = 1;
}

VOID Pldamage_Em133(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    pldamage_tbl[pEm->Routine_1](pEm, Seq, Kan);
}

static VOID Em33_pldmg_push(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register ULONG dir; // push direction index (the saved Routine_1)

    Kan =(ULONG)pEm->pKan_t_ptr;
    Seq = (ULONG)pEm->pSeq_t_ptr;

    switch (pEm->Routine_2)
    {
    case 0:
        pEm->Routine_2 = 1;
        dir = pEm->Routine_1;
        pEm->Neck_flg |= NECK_FLG_DISABLE;
        SET_MOVE(pEm, dir + 3, 0, 15);
        pEm->Spd_x = 600;
        pEm->Spd_y = pEm->Spd_z = 0;
        if (dir == 0)
        {
            pEm->Timer0 = 0x800;
        }
        else
        {
            pEm->Timer0 = 0;
        }

        Snd_se_stad(SE_NO((dir & 1) + 1) | SOUND_CORE_PL0, &pEm->Pos_x);

    case 1:

        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100)))
        {
            pEm->Neck_flg &= ~NECK_FLG_DISABLE;
            pEm->Damage_cnt &= 0x7F;
            *(ULONG*)&pEm->Routine_0 = 1;
        }

        Add_speedXZ(pEm, pEm->Timer0 - pEm->Cdir_y);

        pEm->Spd_x -= 90;
        if (pEm->Spd_x < 0)
        {
            pEm->Spd_x = 0;
        }
    }
}

static VOID Em33_pldmg_combo1(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register ENEMY_WORK* pG3; // the enemy holding the player (pEnemy_ptr)
    register PARTS_W* pP_ptr; // walking pointer into this enemy's part work table
    register ULONG d0;        // grab part selector from the holder's sequence word (0 = none)

    Kan = (ULONG)pEm->pKan_t_ptr;
    Seq = (ULONG)pEm->pSeq_t_ptr;

    if (pEm->Routine_2 == 0)
    {
        pEm->Routine_2 = 1;
        pEm->Neck_flg |= NECK_FLG_DISABLE;
        SET_MOVE(pEm, pEm->Routine_1 + 1, 0, 15);
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
        Snd_se_stad(SE_NO(pEm->Timer0 + 1) | SOUND_CORE_PL0, &pEm->Pos_x);
    }
    else
    {
        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100)))
        {
            pEm->Neck_flg &= ~NECK_FLG_DISABLE;
            pEm->Damage_cnt &= 0x7F;
            *(ULONG*)&pEm->Routine_0 = 1;
            return;
        }
    }

    pG3 = (ENEMY_WORK*)pEm->pEnemy_ptr;
    d0 = (*pG3->pNow_seq >> 20) & 0xF;
    if (d0)
    {
        pP_ptr = &pG3->pSin_parts_ptr[catch_parts_tbl[d0 - 1]];
        pEm->Pos_x = pP_ptr->Workm.t[0];
        pEm->Pos_z = pP_ptr->Workm.t[2];
    }
}

VOID Pldie_Em133(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr; // walking pointer into this enemy's part work table
    register ENEMY_WORK* pTg; // the enemy holding the player (pEnemy_ptr)
    register ULONG chr_type;  // current sequence word (frame event flags)
    register ULONG i;
    register UCHAR Ofs; // subtracted from most vibration start delays

    pTg = (ENEMY_WORK*)pEm->pEnemy_ptr;

    switch (pEm->Routine_1)
    {
    case 0:
        pEm->Routine_1 = 1;
        pEm->Neck_flg |= NECK_FLG_DISABLE;
        pEm->Life = -1;
        SET_MOVE(pEm, 6, pTg->Move_cnt - 1, 15);
        // Dual Shock vibration script for the kill
        Ofs = (G.System_flg & SYS_ALT_DEATH_FX) ? 15 : 0;
        Pad_vib_set0(8, 0);
        Pad_vib_set1(0x14, 0xFA, 4);
        Pad_vib_fade_set(0x23, 0xFA, 0x3C, 0x18);
        Pad_vib_set0(3, 0x1E);
        Pad_vib_set0(2, 0x28);
        Pad_vib_set0(3, 0x3C - Ofs);
        Pad_vib_set1(8, 0xFA, 0x3C - Ofs);
        Pad_vib_set1(0x23, 0x50, 0x44 - Ofs);
        Pad_vib_set0(2, 0x44 - Ofs);
        Pad_vib_set0(2, 0x4B - Ofs);
        Pad_vib_set0(3, 0x50 - Ofs);
        Pad_vib_set0(3, 0x64 - Ofs);
        Pad_vib_set1(6, 0xFA, 0x64 - Ofs);
        Pad_vib_set0(2, 0x6A - Ofs);
        Pad_vib_set1(8, 0xFA, 0x6E);
        Pad_vib_fade_set(0x3C, 0xFA, 0, 0x76);

    case 1:
        pEm->Cdir_y += 0x800;
        Null_pos_set(pEm, Kan, Seq, JOINT_FWD);
        pEm->Cdir_y -= 0x800;
        pEm->Routine_1 += Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
    }

    chr_type = *pEm->pNow_seq;
    if (chr_type & 0x10000)
    {
        Set_blood(pEm, 8, 0);
        pP_ptr = &pEm->pSin_parts_ptr[8];
        pP_ptr->Be_flg &= ~1;
        if (pEm->Id & 1)
        {
            for (i = 15; i < 19; i++)
            {
                pP_ptr = &pEm->pSin_parts_ptr[i];
                pP_ptr->Be_flg &= ~1;
            }
        }

        pP_ptr = pEm->pSin_parts_ptr;
        pP_ptr->Be_flg |= 0x80;
        *(ULONG*)&pP_ptr->Free[0] = 0x40;
        *(ULONG*)&pP_ptr->Free[2] = 0x101020;

        pP_ptr = &pEm->pSin_parts_ptr[9];
        pP_ptr->Be_flg |= 0x80;
        *(ULONG*)&pP_ptr->Free[0] = 0x40;
        *(ULONG*)&pP_ptr->Free[2] = 0x101020;

        pP_ptr = &pEm->pSin_parts_ptr[13];
        pP_ptr->Be_flg |= 0x80;
        *(ULONG*)&pP_ptr->Free[0] = 0x40;
        *(ULONG*)&pP_ptr->Free[2] = 0x101020;
    }
}

static VOID Em33_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
}

static VOID Em33_Mv_core(ENEMY_WORK* pEm, EM33_FREE* pFp)
{
    Mv_core_tbl[pFp->Core_rno0](pEm, pFp);
}

static VOID Em33_Mv_core00(ENEMY_WORK* pEm, EM33_FREE* pFp)
{
    switch (pFp->Core_rno1)
    {
    case 0:
        pFp->Core_rno1 = 1;
        *(SCHAR*)&Em33_me_tate_d = -15;

    case 1:
        if (Ck_core_tate(Rnd() & 3) > 0)
        {
            pFp->Core_rno1 = 2;
        }

        break;

    case 2:
        if (Ck_core_tate(-(Rnd() & 3)) < 0)
        {
            pFp->Core_rno1 = 3;
            pFp->Core_free = (Rnd() & 3) * 30 + 1;
        }
        break;

    case 3:
        if (--pFp->Core_free == 0)
        {
            pFp->Core_rno1 = 1;
        }
    }

    Ck_core_yoko(Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 1) > 0 ? 2 : -2);
}

static VOID Em33_Mv_core10(ENEMY_WORK* pEm, EM33_FREE* pFp)
{
    register SHORT x; // random movement step for the core eye
    register SHORT y; // random bits selecting which axes move

    if (pFp->Core_free == 0)
    {
        x = (Rnd() & 15) - 7;
        y = Rnd();
        if (y & 1)
        {
            Ck_core_tate(x);
        }

        if (y & 2)
        {
            Ck_core_yoko(x);
        }

        pFp->Core_free = (Rnd() & 7) * pFp->Core_rno1;
    }
    else
    {
        pFp->Core_free--;
    }
}

static VOID Em33_Mv_core20(ENEMY_WORK* pEm, EM33_FREE* pFp)
{
    register PARTS_W* pP_ptr; // walking pointer into this enemy's part work table

    switch (pFp->Core_rno1)
    {
    case 0:
        pFp->Core_rno1 = 1;
        pFp->Core_free = 0;

    case 1:

        if (++pFp->Core_free > 8)
        {
            pFp->Core_rno1 = 2;
            pFp->Core_free = 8;
        }
        break;

    case 2:

        if (--pFp->Core_free == 0)
        {
            pFp->Core_rno0 = 0;
            pFp->Core_rno1 = 0;
            pFp->Core_free = 0;
        }
    }

    pP_ptr = &pEm->pSin_parts_ptr[11];
    ((SHORT*)pP_ptr->pSa_dat_head)[6] = pFp->Core_free << 9;
    Sa_parts_allmv(pEm, pP_ptr);
}

static LONG Ck_core_tate(SHORT Add)
{
    Em33_me_tate_d += Add;

    if ((SCHAR)Em33_me_tate_d > 15)
    {
        Em33_me_tate_d = 15;
        return 1;
    }

    if ((SCHAR)Em33_me_tate_d < -15)
    {
        *(SCHAR*)&Em33_me_tate_d = -15;
        return -1;
    }

    return 0;
}

static LONG Ck_core_yoko(SHORT Add)
{
    Em33_me_yoko_d += Add;

    if ((SCHAR)Em33_me_yoko_d > 15)
    {
        Em33_me_yoko_d = 15;
        return 1;
    }

    if ((SCHAR)Em33_me_yoko_d < -15)
    {
        *(SCHAR*)&Em33_me_yoko_d = -15;
        return -1;
    }

    return 0;
}

static VOID Em33_Mv_heart(ENEMY_WORK* pEm, EM33_FREE* pFp)
{
    register PARTS_W* pP_ptr; // walking pointer into this enemy's part work table

    if (pFp->Heart_stop)
    {
        return;
    }

    switch (pFp->Heart_rno0)
    {
    case 0:
        pFp->Heart_rno0 = 1;
        pFp->Heart_size = 0;
        break;

    case 1:

        pFp->Heart_size += 0x200;
        if (pFp->Heart_size > 0x2800)
        {
            pFp->Heart_size = 0x2800;
            pFp->Heart_rno0 = 2;
        }
        break;

    case 2:

        pFp->Heart_size -= 0x800;
        if (pFp->Heart_size < 0)
        {
            pFp->Heart_size = 0;
            pFp->Heart_rno0 = 1;
        }
    }

    pP_ptr = &pEm->pSin_parts_ptr[2];
    if (pFp->Heart_size < 0x1000)
    {
        ((SHORT*)pP_ptr->pSa_dat_head)[8] = 0;
        ((SHORT*)pP_ptr->pSa_dat_head)[10] = 0x1000 - pFp->Heart_size;
    }
    else
    {
        ((SHORT*)pP_ptr->pSa_dat_head)[8] = pFp->Heart_size - 0x1000;
        ((SHORT*)pP_ptr->pSa_dat_head)[10] = 0;
    }
    Sa_parts_allmv(pEm, pP_ptr);
}

static VOID Set_blood(ENEMY_WORK* pEm, UCHAR parts, UCHAR type)
{
    register PARTS_W* pP_ptr; // walking pointer into this enemy's part work table
    SVECTOR Sv;                    // spawn position or offset of the blood effect
    register LONG dir;             // direction from the enemy toward the player
    register LONG Id;              // effect id from the blood table (Id & BLOOD_ID_MASK)
    register BLOOD_PAL_TBL* tbl;  // blood table row for this type

    tbl = &blood_id_tbl[type];

    dir = Direction_ck(pEm->Pos_x, pEm->Pos_z, G.Player.Pos_x, G.Player.Pos_z);

    pP_ptr = &pEm->pSin_parts_ptr[parts];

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
        Sv.vy = Sv.vz = 0;
        Sv.vx = 300;
        Esp_call(ESP_BIT(Id, tbl->Type + tbl->Pal, tbl->Zoom), dir, &pP_ptr->Workm, &Sv);
    }
}

static VOID Set_blood_ofs(ENEMY_WORK* pEm, UCHAR parts, UCHAR type, SVECTOR* pOfs)
{
    register PARTS_W* pP_ptr; // walking pointer into this enemy's part work table
    SVECTOR Sv;                    // spawn position or offset of the blood effect
    register LONG dir;             // direction from the enemy toward the player
    register LONG Id;              // effect id from the blood table (Id & BLOOD_ID_MASK)
    register BLOOD_PAL_TBL* tbl;  // blood table row for this type

    tbl = &blood_id_tbl[type];

    dir = Direction_ck(pEm->Pos_x, pEm->Pos_z, G.Player.Pos_x, G.Player.Pos_z);

    pP_ptr = &pEm->pSin_parts_ptr[parts];

    Id = tbl->Id & BLOOD_ID_MASK;

    if (!(tbl->Id & BLOOD_ID_ON_PART))
    {
        Sv.vx = pOfs->vx + pP_ptr->Workm.t[0];
        Sv.vy = pOfs->vy + pP_ptr->Workm.t[1];
        Sv.vz = pOfs->vz + pP_ptr->Workm.t[2];
        Esp_call(ESP_BIT(Id, tbl->Type + tbl->Pal, tbl->Zoom), dir, &GsIDMATRIX, &Sv);
    }
    else
    {
        Esp_call(ESP_BIT(Id, tbl->Type + tbl->Pal, tbl->Zoom), dir, &pP_ptr->Workm, pOfs);
    }
}

static VOID Em33_Pl_to_dmg(UCHAR dir)
{
    register PLAYER_WORK* pPl = &G.Player; // local alias for the player (G.Player)

    pPl->Routine_0 = 2;
    pPl->Routine_1 = dir + 2;
    pPl->Routine_2 = 0;
    pPl->Routine_3 = 0;
}

static VOID Em33_Pl_to_dmg2(ENEMY_WORK* pEm, UCHAR Type, UCHAR Dir)
{
    register PLAYER_WORK* pPl = &G.Player; // local alias for the player (G.Player)

    pPl->pEnemy_ptr = (ULONG*)pEm;
    *(ULONG*)&pPl->Routine_0 = 5;
    pPl->pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
    pPl->pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
    pPl->Routine_1 = Type + Dir;
}

static VOID Em33_Pl_to_die(VOID)
{
    register PLAYER_WORK* pPl = &G.Player; // local alias for the player (G.Player)

    pPl->Routine_0 = 3;
    pPl->Routine_1 = 0;
    pPl->Routine_2 = 0;
    pPl->Routine_3 = 0;
}

static LONG Arm_touch_ck(ENEMY_WORK* pEm, ULONG Type)
{
    register PARTS_W* pPt; // arm part used for the touch test
    register PLAYER_WORK* pTg; // local alias for the player (G.Player), the enemy's target

    pTg = &G.Player;

    pPt = &pEm->pSin_parts_ptr[touch_tbl[Type * 2]];

    if (!(pTg->Damage_cnt & 0x80) && pTg->Life >= 0)
    {
        if (L_pos_ckXZ(&pTg->Pos_x, pPt->Workm.t, touch_tbl[Type * 2 + 1]))
        {
            if (abs(pEm->Pos_y - pPt->Workm.t[1]) < 3300) // the enemy's own height, not the player's
            {
                return 1;
            }
        }
    }

    return 0;
}

static LONG Arm_atck_ck(ENEMY_WORK* pEm, ULONG Type)
{
    register PLAYER_WORK* pPl; // local alias for the player (G.Player)
    register PARTS_W* pP_ptr; // walking pointer into this enemy's part work table

    if (Arm_touch_ck(pEm, Type))
    {
        if (Pl_life_down(20, 0) != 2)
        {
            pPl = &G.Player;
            pP_ptr = &pEm->pSin_parts_ptr[3];
            pPl->Timer0 = Direction_ck(pP_ptr->Workm.t[0], pP_ptr->Workm.t[2], pPl->Pos_x, pPl->Pos_z);

            if (EF(pEm)->Jump_flg == 0)
            {
                Em33_Pl_to_dmg2(pEm, 0, Cdir_ck(pEm, pPl));
            }
            else
            {
                Em33_Pl_to_dmg(Cdir_ck(pEm, pPl));
            }
            Pad_vib_set0(8, 0);
            Pad_vib_set1(8, 0xFA, 4);
            return 1;
        }

        Em33_Pl_to_die();
        return -1;
    }

    return 0;
}

static LONG Combo_atck_ck(ENEMY_WORK* pEm, ULONG Type)
{
    register PLAYER_WORK* pPl; // local alias for the player (G.Player)

    if (Arm_touch_ck(pEm, Type))
    {
        if (Pl_life_down((Type & 2) ? EM33_COMBO_DAMAGE_LOW : EM33_COMBO_DAMAGE, 0) != 2)
        {
            pPl = &G.Player;
            if (Type)
            {
                Em33_Pl_to_dmg2(pEm, 2, Cdir_ck(pEm, pPl));
            }
            else
            {
                Em33_Pl_to_dmg(Cdir_ck(pEm, pPl) + 2);
            }
            Pad_vib_set0(8, 0);
            Pad_vib_set1(8, 0xFA, 4);
            pPl->Timer0 = Type & 1;
            return 1;
        }

        Em33_Pl_to_die();
        return -1;
    }

    return 0;
}

static LONG Ck_schit(ENEMY_WORK* pEm, ULONG no, LONG r)
{
    register PARTS_W* pP_ptr; // walking pointer into this enemy's part work table

    pP_ptr = &pEm->pSin_parts_ptr[no];

    return Sca_ck_hit((VECTOR*)pP_ptr->Workm.t, r, 1 << pEm->nFloor, 0x400);
}

static VOID Em33_core_me_mv(ENEMY_WORK* pEm, PARTS_W* pP_ptr)
{
    UCHAR Me3[3] = { 2, 46, 54 }; // count, then the eye GT3 polygon indices for Texture_Move_GT3

    // count, then the eye GT4 polygon indices for Texture_Move_GT4
    UCHAR Me4[15] =
    {
        14,   // 0 //
        26,   // 1 //
        29,   // 2 //
        31,   // 3 //
        32,   // 4 //
        33,   // 5 //
        34,   // 6 //
        35,   // 7 //
        44,   // 8 //
        45,   // 9 //
        46,   // 10 //
        47,   // 11 //
        48,   // 12 //
        49,   // 13 //
        52    // 14 //
    };
    register SHORT Tmp_t; // previous vertical accel, then previous vertical angle
    register SHORT Tmp_y; // previous horizontal accel, then previous angle, then its movement
    SHORT Dt;             // vertical eye movement this frame

    Tmp_t = Em33_me_tate_a;
    Tmp_y = Em33_me_yoko_a;
    if ((SCHAR)Em33_me_tate_d < (SCHAR)Em33_me_tate)
    {
        Em33_me_tate_a = -1;
    }

    if ((SCHAR)Em33_me_tate < (SCHAR)Em33_me_tate_d)
    {
        Em33_me_tate_a = 1;
    }

    if ((SCHAR)Em33_me_yoko > (SCHAR)Em33_me_yoko_d)
    {
        Em33_me_yoko_a = -1;
    }

    if ((SCHAR)Em33_me_yoko < (SCHAR)Em33_me_yoko_d)
    {
        Em33_me_yoko_a = 1;
    }

    if (-Em33_me_tate_a == Tmp_t)
    {
        Em33_me_tate_mv = Em33_me_tate_mv * 2 / 3;
    }

    if (-Em33_me_yoko_a == Tmp_y)
    {
        Em33_me_yoko_mv = Em33_me_yoko_mv * 2 / 3;
    }

    if ((SCHAR)Em33_me_tate == (SCHAR)Em33_me_tate_d && abs(Em33_me_tate_mv) < 3)
    {
        Em33_me_tate = Em33_me_tate_d;
        Em33_me_tate_a = 0;
        Em33_me_tate_mv = 0;
    }
    if ((SCHAR)Em33_me_yoko == (SCHAR)Em33_me_yoko_d && abs(Em33_me_yoko_mv) < 3)
    {
        Em33_me_yoko = Em33_me_yoko_d;
        Em33_me_yoko_a = 0;
        Em33_me_yoko_mv = 0;
    }

    Em33_me_tate_mv += Em33_me_tate_a;
    Em33_me_yoko_mv += Em33_me_yoko_a;

    Tmp_t = (SCHAR)Em33_me_tate;
    Tmp_y = (SCHAR)Em33_me_yoko;

    Em33_me_tate += Em33_me_tate_mv;
    Em33_me_yoko += Em33_me_yoko_mv;

    if ((SCHAR)Em33_me_tate > 20)
    {
        Em33_me_tate = 20;
    }

    if ((SCHAR)Em33_me_tate < -17)
    {
        SCHAR _Tate_clamp = -17;    // clamp value as a signed byte
        Em33_me_tate = _Tate_clamp;
    }

    if ((SCHAR)Em33_me_yoko > 20)
    {
        Em33_me_yoko = 20;
    }

    if ((SCHAR)Em33_me_yoko < -17)
    {
        *(SCHAR*)&Em33_me_yoko = -17;
    }

    Dt = (SCHAR)Em33_me_tate - Tmp_t;
    Tmp_y = (SCHAR)Em33_me_yoko - Tmp_y;

    Texture_Move_GT3(&pP_ptr->Attribute, pEm->Tpage + 2, (Dt << 16) | (USHORT)Tmp_y, pEm->Clut + 0x1E2, Me3);

    Texture_Move_GT4(&pP_ptr->Attribute, pEm->Tpage + 2, (Dt << 16) | (USHORT)Tmp_y, pEm->Clut + 0x1E2, Me4);
}

static VOID Set_sabun(ENEMY_WORK* pEm, ULONG Parts, ULONG Ofs, SHORT Rate)
{
    register PARTS_W* pP_ptr; // walking pointer into this enemy's part work table

    pP_ptr = &pEm->pSin_parts_ptr[Parts];
    ((SHORT*)pP_ptr->pSa_dat_head)[Ofs * 2 + 6] = Rate;
    Sa_parts_allmv(pEm, pP_ptr);
}

static VOID Em33_Yure_ck(ENEMY_WORK* pEm)
{
    if (EF(pEm)->Yure_time)
    {
        G.Status_flg |= 0x80000000 >> EF(pEm)->Yure_type;
        if (!--EF(pEm)->Yure_time)
        {
            G.Status_flg &= ~STAT_QUAKE_SMALL;
            G.Status_flg &= ~STAT_QUAKE_LARGE;
        }
    }
}

// Trailing read-only bytes that follow the template data in the overlay image; never referenced.
#ifdef LOCALE_JA_JP
#ifdef DISC2
#ifdef OVL_17
const UCHAR Em33_pad_17 = 0xD2;
#else
const UCHAR Em33_pad_00 = 0x00;
#endif
#else
#ifdef OVL_17
const UCHAR Em33_pad_17 = 0x05;
#else
const UCHAR Em33_pad_00 = 0xFF;
#endif
#endif
#else
#ifdef OVL_17
#ifdef DISC2
const UCHAR Em33_pad_17 = 0x24;
#else
const UCHAR Em33_pad_17 = 0x02;
#endif
#endif
#endif
