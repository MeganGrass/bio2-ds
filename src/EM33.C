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

// built twice: -DOVL_17 gives EM3301 (entry points *_Em133), -DOVL_35 gives EM3300 (*_Em233)

#define ROOT_CK_TU_ALT_DECL              // declaration variants the matching build needs
#define EM_SUB_TU_RND_ALT_DECL
#define EM_SUB_TU_CDIR_CK_ALT_DECL
#include "EM33.H"
#include <LIBGS.H>
#include "MATRIX.H"
#include "EM_SUB.H"
#include "ESP.H"
#include "JOINT.H"
#include "MAIN.H"
#include "OBA.H"
#include "PAD.H"
#include "PLAYER.H"
#include "ROOM.H"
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

#define EF(p)   ((EM33_FREE*)EmFree(p))        // private work of enemy p (ENEMY_WORK.Free[])

// life tables, not read in this file
static USHORT Em23_life = 300;                // Em23, normal difficulty
static USHORT Em23_life_easy = 300;           // Em23, easy difficulty
// Em2a, normal difficulty
static USHORT Em2a_life[10] =
{
    250, 450, 300, 300, 220,    // 0 //
    300, 400, 300, 400, 350     // 5 //
};
// Em2a, easy difficulty
static USHORT Em2a_life_easy[10] =
{
    180, 340, 220, 240, 175,    // 0 //
    240, 310, 240, 310, 300     // 5 //
};
static USHORT Em2b_life = 250;                // Em2b, normal difficulty
static USHORT Em2b_life_easy = 200;           // Em2b, easy difficulty
static USHORT Em23_life_flg40 = 240;          // Em23 _flg40 set, normal difficulty
static USHORT Em23_life_easy_flg40 = 240;     // Em23 _flg40 set, easy difficulty
// Em2a _flg40 set, normal difficulty
static USHORT Em2a_life_flg40[10] =
{
    250, 450, 300, 300, 220,    // 0 //
    300, 400, 300, 400, 350     // 5 //
};
// Em2a _flg40 set, easy difficulty
static USHORT Em2a_life_easy_flg40[10] =
{
    180, 340, 220, 240, 175,    // 0 //
    240, 310, 240, 310, 300     // 5 //
};
static USHORT Em2b_life_flg40 = 250;          // Em2b _flg40 set, normal difficulty
static USHORT Em2b_life_easy_flg40 = 200;     // Em2b _flg40 set, easy difficulty
static SCHAR Em33_me_tate = 0;       // eye current vertical angle
static SCHAR Em33_me_yoko = 0;       // eye current horizontal angle
static SHORT Em33_me_tate_mv = 0;    // eye vertical speed
static SHORT Em33_me_yoko_mv = 0;    // eye horizontal speed
static SHORT Em33_me_tate_a = 0;     // eye vertical accel
static SHORT Em33_me_yoko_a = 0;     // eye horizontal accel
static SCHAR Em33_me_tate_d = 0;     // eye vertical destination angle
static SCHAR Em33_me_yoko_d = 0;     // eye horizontal destination angle
// attack hit tests by attack type: part number, XZ radius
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
// escape heading by Guide_check area (stuck walk, death)
static SHORT esc_rot_tbl[12] =
{
    ANGLE_180,              // 0 //
    (ANGLE_180 + ANGLE_45), // 1 //
    ANGLE_270,              // 2 //
    0,                      // 3 //
    (ANGLE_90 + ANGLE_45),  // 4 //
    ANGLE_90,               // 5 //
    ANGLE_270,              // 6 //
    ANGLE_270,              // 7 //
    ANGLE_90,               // 8 //
    ANGLE_90,               // 9 //
    ANGLE_270,              // 10 //
    0                       // 11 //
};
// blood_id_tbl row per damage type (Routine_1 - 1)
static UCHAR dieblood_type_tbl[20] =
{
    0, 0, 0, 0, 1,    // 0 //
    1, 1, 1, 1, 2,    // 5 //
    1, 1, 1, 1, 1,    // 10 //
    2, 1, 0, 0, 0     // 15 //
};
// blood part by Damage_no % 3 (entry 3 is not indexed)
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
// parts whose morph weight the entrance sets
static UCHAR Mof_parts[8] =
{
    2, 3, 6, 9, 10,    // 0 //
    17, 18, 19         // 5 //
};
// Routine_0 handlers
static CODE_PTR Em33_routine_0[8] =
{
    &Em33_Init,        // EM_R0_INIT //
    &Em33_Move,        // EM_R0_MOVE //
    &Em33_Damage,      // EM_R0_DAMAGE //
    &Em33_Die,         // EM_R0_DIE //
    &Em33_Scenario,    // EM_R0_SCENARIO //
    0,                 // 5 //
    0,                 // 6 //
    &Em33_Dead         // EM_R0_DEAD //
};
// Routine_1 handlers of Em33_Move
static CODE_PTR Em33_Move_tbl[10] =
{
    &Em33_Mv_tojo,        // EM33_R1_ENTRANCE //
    &Em33_Mv_taiki,       // EM33_R1_WAIT //
    &Em33_Mv_walk,        // EM33_R1_WALK //
    &Em33_Mv_turn,        // EM33_R1_TURN //
    &Em33_Mv_atck,        // EM33_R1_ATCK //
    &Em33_Mv_combo,       // EM33_R1_COMBO //
    &Em33_Mv_critical,    // EM33_R1_CRITICAL //
    &Em33_Mv_jump,        // EM33_R1_JUMP //
    &Em33_Mv_yoro,        // EM33_R1_YORO //
    &Em33_Mv_ikaku        // EM33_R1_IKAKU //
};
// entrance steps (Routine_2)
static CODE_PTR Mv_tojo_tbl[4] =
{
    &Em33_Mv_tojo00,    // RNO_INIT //
    &Em33_Mv_tojo10,    // EM33_TOJO_WALK //
    &Em33_Mv_tojo20,    // EM33_TOJO_MUTATE //
    &Em33_Mv_tojo30     // EM33_TOJO_END //
};
// arm attack steps (Routine_2)
static CODE_PTR Mv_atck_tbl[3] =
{
    &Em33_Mv_atck00,    // RNO_INIT //
    &Em33_Mv_atck10,    // EM33_ATCK_SWING //
    &Em33_Mv_atck20     // EM33_ATCK_CATCH //
};
// combo steps (Routine_2)
static CODE_PTR Mv_combo_tbl[3] =
{
    &Em33_Mv_combo00,    // RNO_INIT //
    &Em33_Mv_combo10,    // EM33_COMBO_HITS //
    &Em33_Mv_combo20     // EM33_COMBO_FINISH //
};
// grab steps (Routine_2)
static CODE_PTR Mv_critical_tbl[3] =
{
    &Em33_Mv_critical00,    // RNO_INIT //
    &Em33_Mv_critical10,    // EM33_CRITICAL_KILL //
    &Em33_Mv_critical20     // EM33_CRITICAL_ROAR //
};
// jump steps (Routine_2)
static CODE_PTR Mv_jump_tbl[3] =
{
    &Em33_Mv_jump00,    // RNO_INIT //
    &Em33_Mv_jump10,    // EM33_JUMP_ABOVE //
    &Em33_Mv_jump20     // EM33_JUMP_DOWN //
};
// room block Em33_Mv_jump20 lands in, by the player's Guide_check area
static CHAR down_dest_tbl[11] =
{
    0, 2, 2, 10, 5,    // 0 //
    5, 6, 10, 8, 8,    // 5 //
    10                 // 10 //
};
// two 11x11 tables [enemy area][player area]; a jump is allowed when the entry is 0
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
// damage-type effects by Routine_1 - 1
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
// scenario stages (Routine_1)
static CODE_PTR Em33_sce_tbl[5] =
{
    &Em33_sce00,    // EM33_SCE_CEILING //
    &Em33_sce10,    // EM33_SCE_DROP //
    &Em33_sce20,    // EM33_SCE_SWIPE //
    &Em33_sce30,    // EM33_SCE_LEAP_OUT //
    &Em33_sce40     // EM33_SCE_ABOVE //
};
// player damage handlers (Routine_1)
static CODE_PTR pldamage_tbl[4] =
{
    &Em33_pldmg_push,      // EM33_PLDM_PUSH //
    &Em33_pldmg_push,      // 1 //
    &Em33_pldmg_combo1,    // EM33_PLDM_COMBO //
    &Em33_pldmg_combo1     // 3 //
};
// holder part the player follows in Em33_pldmg_combo1, by the holder's frame word bits 20-23 (EM33_SEQ_CATCH_SFT) minus 1
static UCHAR catch_parts_tbl[4] =
{
    9,     // 0 //
    6,     // 1 //
    21,    // 2 //
    15     // 3 //
};
// eye steps (Core_rno0)
static CODE_PTR Mv_core_tbl[3] =
{
    &Em33_Mv_core00,    // 0 //
    &Em33_Mv_core10,    // 1 //
    &Em33_Mv_core20     // 2 //
};
// blood effect parameters by Set_blood type
static BLOOD_PAL_TBL blood_id_tbl[10] =
{
    { 0,                    ESP_TYPE(1, 0), ESP_TYPE(0, 0), 6144 }, // 0 //
    { 0,                    ESP_TYPE(1, 0), ESP_TYPE(0, 0), 8192 }, // 1 //
    { BLOOD_ID_ON_PART | 5, ESP_TYPE(4, 0), ESP_TYPE(0, 0), 6144 }, // 2 //
    { BLOOD_ID_ON_PART | 5, ESP_TYPE(1, 0), ESP_TYPE(0, 0), ONE  }, // 3 //
    { BLOOD_ID_ON_PART | 4, ESP_TYPE(7, 0), ESP_TYPE(0, 1), ONE  }, // 4 //
    { BLOOD_ID_ON_PART | 4, ESP_TYPE(7, 0), ESP_TYPE(0, 1), 6144 }, // 5 //
    { 1,                    ESP_TYPE(6, 0), ESP_TYPE(0, 0), 8192 }, // 6 //
    { BLOOD_ID_ON_PART | 6, ESP_TYPE(0, 0), ESP_TYPE(0, 0), ONE  }, // 7 //
    { BLOOD_ID_ON_PART | 4, ESP_TYPE(4, 0), ESP_TYPE(0, 1), 6144 }, // 8 //
    { 0,                    ESP_TYPE(5, 0), ESP_TYPE(0, 0), 8192 }  // 9 //
};

VOID Em133(ENEMY_WORK* pEm)
{
    register LONG xx; // X moved since the previous frame
    register LONG zz; // Z moved since the previous frame
    register EM33_FREE* pFp;

    pFp = EF(pEm);

    if (!StopFlag(STOP_EM))
    {
        if (pEm->Damage_cnt & DAMAGE_CNT_MASK)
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
        Sca_ck_em(pEm, SCA_EM);

        xx = abs(pEm->Pos_x - pEm->Old_x);
        zz = abs(pEm->Pos_z - pEm->Old_z);
        if (xx < 12 && zz < 12 && (pEm->Sca_info & SCA_HIT_SOLID))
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
    register PARTS_W* pP_ptr;
    register EM33_FREE* pFp;
    register ULONG i;

    *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM33_R1_ENTRANCE, RNO_INIT);

    pFp = EF(pEm);

    pEm->Damage_flg = 0;
    pEm->Sce_flg = SCE_FLG_CLEAR;
    pEm->Down_cnt = 0;
    for (i = 0; i < 12; i++)
    {
        EmFree(pEm)[i] = 0;
    }

    pEm->Spd_x = 0;
    pEm->Spd_y = 0;
    pEm->Spd_z = 0;

    // same life in both branches
    if (SysFlag(SYS_WESTERN_VER))
    {
        pEm->Life = SysFlag(SYS_EASY_MODE) ? 750 : 900;
    }
    else
    {
        pEm->Life = SysFlag(SYS_EASY_MODE) ? 750 : 900;
    }

    pFp->Dmg_stk = 40;

    pEm->Be_flg |= EM_BE_HIT_PART_MASK;

    Kage_work9_set(&pEm->pKage_work, 0, 0x6400640, 0, &pEm->Pos_x);

    pEm->pEnemy_ptr = (ULONG*)&G.Player;
    pEm->Neck_flg = 0;
    pEm->Neck_no = 3;

    pP_ptr = &pEm->pSin_parts_ptr[3]; // neck
    PartsNeck(pP_ptr)->N_rot_y = 0;
    PartsNeck(pP_ptr)->N_rot_z = 0;
    PartsNeck(pP_ptr)->Add_dir_y = 0x40;
    PartsNeck(pP_ptr)->Add_dir_z = 0x10;
    PartsNeck(pP_ptr)->L_rot_y = 0x100;
    PartsNeck(pP_ptr)->L_rot_z = 0x20;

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

    SetMove(pEm, 0, 0, 0);

    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);

    G.pPldamage_Em[0x33 - 0x10] = Pldamage_Em133;
    G.pPldie_Em[0x33 - 0x10] = Pldie_Em133;

    switch (pEm->Type)
    {
    case TYPE_33_WAIT:
        pEm->Routine_1 = EM33_R1_WAIT;
        break;

    case (EM_TYPE_SCE_FLG | EM_TYPE_LOW_PRIO_FLG | TYPE_33_SCE):
        *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_SCENARIO, EM33_SCE_CEILING, RNO_INIT);
        break;
    }

    Set_sabun(pEm, 11, 0, 0);
}

static VOID Em33_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register EM33_FREE* pFp;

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
    register PARTS_W* pP_ptr;
    register ULONG i;

    if (pEm->Routine_3 == RNO_INIT)
    {
        pEm->Routine_3 = EM33_TOJO_POSED;

        pEm->Sce_free1 = 0;

        SetMove(pEm, 10, 0, 15);
        pEm->Neck_flg |= NECK_FLG_DISABLE;
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);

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
            pP_ptr->Be_flg |= PARTS_BE_SCALE_SIZE;
            pP_ptr->Size_x = ONE;
            pP_ptr->Size_y = 0;
            pP_ptr->Size_z = ONE;
        }

        Set_sabun(pEm, 11, 0, 0xFFF);

        pEm->Damage_cnt |= DAMAGE_CNT_HOLD;
    }

    if (pEm->Sce_free0 == 1)
    {
        *(USHORT*)&pEm->Routine_2 = SetActorSubState(EM33_TOJO_WALK, RNO_INIT);
    }
}

static VOID Em33_Mv_tojo10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Spd_get(pEm, Kan, Seq, JOINT_FWD);
    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
    Add_speedXZ(pEm, 0);

    if (pEm->Sce_free0 == 2)
    {
        *(USHORT*)&pEm->Routine_2 = SetActorSubState(EM33_TOJO_MUTATE, RNO_INIT);
    }

    Em_seq_sound(pEm);
}

static ULONG Mv_tojo20_0(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, SHORT Rate)
{
    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
    pEm->Timer0 -= Rate;
    if (pEm->Timer0 < 0)
    {
        pEm->Timer0 = 0;
    }

    return MoveWord(pEm) >> EM33_SEQ_TOJO_SFT;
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
    register PARTS_W* pP_ptr;
    register ULONG i;
    register ULONG chr_type; // high half of the sequence word

    switch (pEm->Routine_3)
    {
    case RNO_INIT:

        if (pEm->Sce_free0 == 3)
        {
            pEm->Routine_3 = EM33_MUT_SETUP;
        }

        break;

    case EM33_MUT_SETUP:

        pEm->Routine_3 = EM33_MUT_FLICKER;
        SetMove(pEm, 5, 0, 15);
        EF(pEm)->Core_rno0 = 1;
        EF(pEm)->Core_rno1 = 1;
        pEm->Timer0 = 31;
        pEm->Timer2 = 0;

    case EM33_MUT_FLICKER:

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
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
        pEm->Move_cnt = 0;
        if (--pEm->Timer0 == 0)
        {
            pEm->Routine_3 = EM33_MUT_SWING;
        }

        break;

    case EM33_MUT_SWING:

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
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
        if (MoveFlag(pEm, EM33_SEQ_EVENT))
        {
            pEm->Routine_3 = EM33_MUT_PART17;
            pEm->Timer0 = 0xFFF;
        }
        break;

    case EM33_MUT_PART17:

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
            pEm->Routine_3 = EM33_MUT_PART10;
            pEm->Timer0 = 0xFFF;
        }
        break;

    case EM33_MUT_PART10:

        chr_type = Mv_tojo20_0(pEm, Kan, Seq, 0x100);
        Set_sabun(pEm, 10, 0, pEm->Timer0);
        if (chr_type == 3)
        {
            pEm->Routine_3 = EM33_MUT_PART11;
            pEm->Timer0 = 0xFFF;
            pEm->Timer1 = 0xFFF;
        }
        break;

    case EM33_MUT_PART11:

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
            pEm->Routine_3 = EM33_MUT_BODY;
            pEm->Timer1 = 0xFFF;
            pEm->Timer0 = 0xFFF;
            pEm->Timer3 = 4;
            Set_sabun(pEm, 11, 0, 0);
            break;
        }
        Set_sabun(pEm, 11, 0, pEm->Timer1);

        break;

    case EM33_MUT_BODY:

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
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
        if (--pEm->Timer3 == 0)
        {
            pEm->Routine_3 = EM33_MUT_BODY_END;
        }

        break;

    case EM33_MUT_BODY_END:

        pEm->Size += (++pEm->Timer2 & 1) ? 30 : -30;
        Mv_tojo20_1(pEm, Kan, Seq);
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
        if (MoveFlag(pEm, EM33_SEQ_TOJO_GROW))
        {
            pEm->Routine_3 = EM33_MUT_GROW;
        }

        break;

    case EM33_MUT_GROW:

        pEm->Size += 500;
        if (pEm->Size >= 0x1180)
        {
            pEm->Size = 0x11FF;
            pEm->Routine_3 = EM33_MUT_SHRINK;
        }
        Mv_tojo20_1(pEm, Kan, Seq);
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
        break;

    case EM33_MUT_SHRINK:

        pEm->Size -= 5;
        if (pEm->Size < 0xFFF)
        {
            pEm->Size = 0xFFF;
        }

        Mv_tojo20_1(pEm, Kan, Seq);
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100))
        {
            pEm->Routine_3 = EM33_MUT_SPIKES;
            EF(pEm)->Heart_stop = 0;
            SetMove(pEm, 6, 0, 15);
            Snd_se_enem(11, pEm);
        }
        break;

    case EM33_MUT_SPIKES:

        for (i = 20; i < 23; i++)
        {
            pP_ptr = &pEm->pSin_parts_ptr[i];
            pP_ptr->Size_y += 0x100;
            if (pP_ptr->Size_y >= ONE)
            {
                pP_ptr->Size_y = 0xFFF;
            }
        }

        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100))
        {
            pEm->Routine_3 = EM33_MUT_HOLD;
            pEm->Timer0 = 30;
        }

        break;

    case EM33_MUT_HOLD:

        if (--pEm->Timer0 == 0)
        {
            pEm->Sce_free1 = 1;
            *(USHORT*)&pEm->Routine_2 = SetActorSubState(EM33_TOJO_END, RNO_INIT);
        }
    }

    Em_seq_sound(pEm);
}

static VOID Em33_Mv_tojo30(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;
    register ULONG i;

    if (pEm->Routine_3 == RNO_INIT)
    {
        pEm->Routine_3 = EM33_TOJO_END_WAITED;
        return;
    }

    pEm->Type &= EM_TYPE_BYTE_MASK;

    pEm->Be_flg &= ~EM_BE_JOINT_EXTRA;
    pEm->Neck_flg &= ~NECK_FLG_DISABLE;

    for (i = 0; i < 8; i++)
    {
        Set_sabun(pEm, Mof_parts[i], 0, 0);
    }

    for (i = 20; i < 23; i++)
    {
        pP_ptr = &pEm->pSin_parts_ptr[i];
        pP_ptr->Be_flg &= ~PARTS_BE_SCALE_SIZE;
    }

    EF(pEm)->Core_rno0 = 0;
    EF(pEm)->Core_rno1 = 1;

    pEm->Routine_1 = EM33_R1_WAIT;
    *(USHORT*)&pEm->Routine_2 = RNO_INIT;

    pEm->Damage_cnt &= ~DAMAGE_CNT_HOLD;
}

static VOID Em33_Mv_taiki(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (pEm->Routine_2 == RNO_INIT)
    {
        pEm->Routine_2 = EM33_WAIT_LOOP;
        SetMove(pEm, 0, 0, 15);
        pEm->Timer0 = 60;
        Snd_se_enem(10, pEm);
        pEm->Neck_flg &= ~NECK_FLG_DISABLE;
    }

    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);

    if (--pEm->Timer0 == 0)
    {
        pEm->Routine_1 = EM33_R1_WALK;
        *(USHORT*)&pEm->Routine_2 = RNO_INIT;
    }
}

static VOID Em33_Mv_walk(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PLAYER_WORK* pTg;
    register SHORT rot; // turn step limit for Goto00_ck

    pTg = &G.Player;

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        pEm->Routine_2 = EM33_WALK_CHASE;
        SetMove(pEm, EF(pEm)->Status + 1, 0, 15);
        pEm->Spd_x = pEm->Spd_z = pEm->Spd_y = 0;
        EF(pEm)->Turn_on = 0;
        EF(pEm)->Stay = 0;
        pEm->Neck_flg &= ~NECK_FLG_DISABLE;

    case EM33_WALK_CHASE:

        Root_ck(pEm, &pTg->Pos_x, 0, 0);
        rot = 0x18;
        if (pEm->L_pl > 5000)
        {
            rot = 0x20;
        }
        if (pTg->Life >= 0)
        {
            register SHORT Dir = Goto00_ck(pEm, pEm->Dest_x, pEm->Dest_z, rot);
            pEm->Cdir_y += Dir;
        }
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        if (EF(pEm)->Stay > 20)
        {
            pEm->Routine_2 = EM33_WALK_UNSTICK_SETUP;
        }

        break;

    case EM33_WALK_UNSTICK_SETUP:

        pEm->Routine_2 = EM33_WALK_UNSTICK;
        EF(pEm)->Em_keep = esc_rot_tbl[Guide_check(pEm->Pos_x, pEm->Pos_z)];
        pEm->Timer0 = 45;

    case EM33_WALK_UNSTICK:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        if (Die_move_rot(pEm, 16) || --pEm->Timer0 == 0)
        {
            pEm->Routine_2 = EM33_WALK_CHASE;
            EF(pEm)->Stay = 0;
        }
    }

    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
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
    register PLAYER_WORK* pTg;
    register EM33_FREE* pFp;
    register SHORT dir;   // turn step toward the player; 0 when facing within 0x300
    register SHORT range; // attack range of the chosen arm
    register SHORT cnt;   // cooldown of the chosen arm

    pTg = &G.Player;
    pFp = EF(pEm);

    dir = Goto00_ck(pEm, pTg->Pos_x, pTg->Pos_z, (ANGLE_90 - 256));

    if (pTg->Life < 0)
    {
        return 0;
    }

    if (pTg->Life < 20 && Cdir_ck(pEm, pTg) == 0)
    {
        if (pFp->No_atck[0] == 0 && dir == 0 && pEm->L_pl < 3500)
        {
            pEm->Routine_1 = EM33_R1_CRITICAL;
            *(USHORT*)&pEm->Routine_2 = RNO_INIT;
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
            pEm->Routine_1 = EM33_R1_ATCK;
            *(USHORT*)&pEm->Routine_2 = RNO_INIT;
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
            pEm->Routine_1 = EM33_R1_COMBO;
            *(USHORT*)&pEm->Routine_2 = RNO_INIT;
            return 1;
        }
    }

    return 0;
}

static VOID Em33_Mv_turn(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PLAYER_WORK* pTg;
    register EM33_FREE* pFp;
    register SHORT dir; // turn direction, -1 or 1
    register SHORT d2;  // turn step still needed toward the player; 0 when facing

    pTg = &G.Player;
    pFp = EF(pEm);

    if (pEm->Routine_2 == RNO_INIT)
    {
        pEm->Routine_2 = EM33_TURN_LOOP;
        SetMove(pEm, pFp->Status + 1, 0, 15);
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
        pEm->Routine_1 = EM33_R1_WALK;
        *(USHORT*)&pEm->Routine_2 = RNO_INIT;
        Mv_atck_ck(pEm);
        Mv_jump_ck(pEm);
    }

    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
    Em_seq_sound(pEm);
    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
    Em_seq_sound(pEm);
}

static VOID Mv_turn_ck(ENEMY_WORK* pEm)
{
    if (pEm->L_pl < 4500 && G.Player.Life >= 0)
    {
        if (Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, ANGLE_90))
        {
            if (((0x1558 >> (Rnd() & 15)) & 1) || EF(pEm)->Turn_on)
            {
                pEm->Routine_1 = EM33_R1_TURN;
                *(USHORT*)&pEm->Routine_2 = RNO_INIT;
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
    register EM33_FREE* pFp;

    pFp = EF(pEm);

    pEm->Routine_2 = EM33_ATCK_SWING;
    if (pEm->Routine_3 == RNO_INIT)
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
    SetMove(pEm, pFp->Em_keep + 7, 0, 15);
    Spd_get(pEm, Kan, Seq, JOINT_FWD);
    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);

    pEm->Timer2 = 0;
    pEm->Timer3 = 0;
    pEm->Neck_flg |= NECK_FLG_DISABLE;

    pFp->Turn_rev = 0;
}

static VOID Em33_Mv_atck10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register EM33_FREE* pFp;
    register PLAYER_WORK* pTg;
    register ULONG chr_type; // current sequence word
    register ULONG d0;       // the part after the attacking arm's touch_tbl part

    pTg = &G.Player;
    pFp = EF(pEm);

    Spd_get(pEm, Kan, Seq, JOINT_FWD);
    if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100))
    {
        chr_type = MoveWord(pEm);
        pEm->Routine_1 = EM33_R1_WALK;
        *(USHORT*)&pEm->Routine_2 = RNO_INIT;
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
        chr_type = MoveWord(pEm);

        if (pEm->Routine_3 == RNO_INIT && pEm->Timer1 != 0 && (chr_type & EM33_SEQ_EVENT2))
        {
            if (Goto00_ck(pEm, pTg->Pos_x, pTg->Pos_z, (ANGLE_90 + 64)) && !((0x5A0 >> (Rnd() & 15)) & 1))
            {
                pEm->Routine_3 = EM33_ATCK_SECOND;
                EF(pEm)->Turn_on = 1;
            }
            else
            {
                Goto00(pEm, pTg->Pos_x, pTg->Pos_z, 0x40);
                *(USHORT*)&pEm->Routine_2 = SetActorSubState(RNO_INIT, EM33_ATCK_SECOND);
                pFp->Em_keep ^= 1;
            }
        }
    }

    Add_speedXZ(pEm, 0);
    Em_seq_sound(pEm);

    if ((chr_type & EM33_SEQ_EVENT) && *(SCHAR*)&pEm->Timer2 == 0)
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
    register PARTS_W* pP_ptr;
    register SHORT x; // arm part X, world space
    register SHORT z; // arm part Z, world space

    if (MoveFlag(pEm, EM33_SEQ_ARM_SPARK))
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
    register EM33_FREE* pFp;
    register ULONG d0; // arm selector, then part number from the touch table

    pFp = EF(pEm);

    if (pEm->Routine_3 == RNO_INIT)
    {
        pEm->Routine_3 = EM33_ATCK_STARTED;
        d0 = EF(pEm)->Em_keep;
        if (d0 == 0)
        {
            SetMove(pEm, 7, 46, 15);
        }
        else
        {
            SetMove(pEm, 8, 38, 15);
        }
        d0 = touch_tbl[d0 * 2] + 1;
        Set_blood(pEm, d0, 6);
        Set_blood(pEm, d0 + 1, 6);
        Set_blood(pEm, d0 + 2, 6);
    }

    if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100))
    {
        pEm->Routine_1 = EM33_R1_WALK;
        *(USHORT*)&pEm->Routine_2 = RNO_INIT;
        pFp->No_atck[pFp->Em_keep] = 30;
        Mv_turn_ck(pEm);
        pFp->Turn_on = 0;
    }
}

static VOID Mv_kill_ck(ENEMY_WORK* pEm)
{
    if (G.Player.Life < 0)
    {
        pEm->Routine_1 = EM33_R1_WAIT;
        *(USHORT*)&pEm->Routine_2 = RNO_INIT;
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
    case RNO_INIT:
        pEm->Routine_3 = EM33_COMBO_ATTACK;
        SetMove(pEm, 9, 0, 15);
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
        EF(pEm)->Em_keep = Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x20);
        EF(pEm)->Turn_rev = 0;
        pEm->Neck_flg |= NECK_FLG_DISABLE;
        break;

    case EM33_COMBO_ATTACK:

        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
        Add_speedXZ(pEm, 0);
        pEm->Cdir_y += EF(pEm)->Em_keep;

        if (MoveFlag(pEm, EM33_SEQ_HIT_MASK))
        {
            if (Combo_atck_ck(pEm, 3))
            {
                Snd_se_enem(13, pEm);
                *(USHORT*)&pEm->Routine_2 = SetActorSubState(EM33_COMBO_HITS, RNO_INIT);
                break;
            }
        }

        if (MoveFlag(pEm, EM33_SEQ_COMBO_NEXT))
        {
            pEm->Routine_3 = EM33_COMBO_RECOVER;
            SetMove(pEm, 12, 0, 15);
            Spd_get(pEm, Kan, Seq, JOINT_FWD);
            JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
        }
        break;

    case EM33_COMBO_RECOVER:

        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100))
        {
            pEm->Routine_1 = EM33_R1_WALK;
            *(USHORT*)&pEm->Routine_2 = RNO_INIT;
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
    register ULONG d0; // combo hit number from the sequence word, then a touch_tbl part

    if (pEm->Routine_3 == RNO_INIT)
    {
        pEm->Routine_3 = EM33_COMBO_HIT_SETUP;
        *(SCHAR*)&pEm->Timer2 = 4;
        pEm->Timer3 = 4;
    }

    Spd_get(pEm, Kan, Seq, JOINT_FWD);
    if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100))
    {
        *(USHORT*)&pEm->Routine_2 = SetActorSubState(EM33_COMBO_FINISH, RNO_INIT);
    }

    Add_speedXZ(pEm, 0);
    Em_seq_sound(pEm);

    if (d0 = (MoveWord(pEm) >> EM33_SEQ_HIT_SFT) & 7)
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

    // Timer2, not Timer2 - 1 as above: tests the next entry's part
    Arm_spark_ck(pEm, touch_tbl[(SCHAR)pEm->Timer2 * 2] + 1);
}

static VOID Em33_Mv_combo20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_3)
    {
    case RNO_INIT:
        pEm->Routine_3 = EM33_FINISH_ROAR;
        SetMove(pEm, 6, 0, 15);
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
        Snd_se_enem(11, pEm);
        break;

    case EM33_FINISH_ROAR:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100))
        {
            pEm->Routine_3 = EM33_FINISH_WAIT;
            pEm->Timer0 = 31;
            SetMove(pEm, 0, 0, 63);
            JointMove(pEm, Kan, Seq, JOINT_FWD, 0x40);
        }
        Add_speedXZ(pEm, 0);
        break;

    case EM33_FINISH_WAIT:
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x40);
        if (--pEm->Timer0 == 0)
        {
            pEm->Routine_1 = EM33_R1_WALK;
            *(USHORT*)&pEm->Routine_2 = RNO_INIT;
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
    register PLAYER_WORK* pTg;

    pTg = &G.Player;

    switch (pEm->Routine_3)
    {
    case RNO_INIT:
        pEm->Routine_3 = EM33_CRIT_ROAR;
        SetMove(pEm, 6, 0, 15);
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
        Add_speedXZ(pEm, 0);
        pEm->Neck_flg |= NECK_FLG_DISABLE;
        break;

    case EM33_CRIT_ROAR:

        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
        Add_speedXZ(pEm, 0);
        if (MoveFlag(pEm, EM33_SEQ_EVENT))
        {
            pEm->Routine_3 = EM33_CRIT_STRIKE_SETUP;
            EF(pEm)->Em_keep = 0;
            if (Goto00_ck(pEm, pTg->Pos_x, pTg->Pos_z, 0x40))
            {
                EF(pEm)->Em_keep = Goto00_ck(pEm, pTg->Pos_x, pTg->Pos_z, 0x10);
            }
        }

        break;

    case EM33_CRIT_STRIKE_SETUP:

        pEm->Routine_3 = EM33_CRIT_STRIKE;
        SetMove(pEm, 11, 0, 15);
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
        break;

    case EM33_CRIT_STRIKE:

        pEm->Cdir_y += EF(pEm)->Em_keep;
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
        Add_speedXZ(pEm, 0);
        if (MoveFlag(pEm, EM33_SEQ_EVENT))
        {
            if (Arm_touch_ck(pEm, 4))
            {
                if (pTg->Life < 20 && Cdir_ck(pEm, pTg) == 0)
                {
                    *(USHORT*)&pEm->Routine_2 = SetActorSubState(EM33_CRITICAL_KILL, RNO_INIT);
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

        if (MoveFlag(pEm, EM33_SEQ_EVENT2))
        {
            pEm->Routine_3 = EM33_CRIT_RECOVER_SETUP;
        }

        break;

    case EM33_CRIT_RECOVER_SETUP:

        pEm->Routine_3 = EM33_CRIT_RECOVER;
        SetMove(pEm, 12, 0, 15);
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
        break;

    case EM33_CRIT_RECOVER:

        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100))
        {
            pEm->Routine_1 = EM33_R1_WALK;
            *(USHORT*)&pEm->Routine_2 = RNO_INIT;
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
    register PARTS_W* pP_ptr;
    register PLAYER_WORK* pTg;
    register ULONG chr_type; // current sequence word
    register ULONG i;

    if (pEm->Routine_3 == RNO_INIT)
    {
        pEm->Routine_3 = EM33_KILL_STARTED;
        pTg = &G.Player;

        pEm->Be_flg |= EM_BE_DYING;
        pEm->Damage_cnt |= DAMAGE_CNT_HOLD;

        pTg->pEnemy_ptr = (ULONG*)pEm;
        *(ULONG*)&pTg->Routine_0 = PL_R0_EM_DIE;
        pTg->pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
        pTg->pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
        pTg->Damage_cnt |= DAMAGE_CNT_HOLD;
        Set_base_pos(pTg, Kan, Seq, JOINT_FWD);
        pTg->Cdir_y = pEm->Cdir_y + ANGLE_180;
        pTg->Be_flg |= (EM_BE_DYING | SC_AT | EM_BE_OBJ_INTERACT);

        EF(pEm)->Core_rno0 = 1;
        EF(pEm)->Core_rno1 = 1;

        pP_ptr = &pEm->pSin_parts_ptr[6];
        pP_ptr->Poly_rgb = 0xF0F3F;

        G.System_flg |= SYS_DIE_BLOOD;
        G.System_flg |= SYS_GAME_OVER;
    }

    Spd_get(pEm, Kan, Seq, JOINT_FWD);
    if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100))
    {
        *(USHORT*)&pEm->Routine_2 = SetActorSubState(EM33_CRITICAL_ROAR, RNO_INIT);
    }

    Add_speedXZ(pEm, 0);
    Em_seq_sound(pEm);

    chr_type = MoveWord(pEm);
    if (chr_type & EM33_SEQ_KILL_BLOOD6)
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

    if (chr_type & EM33_SEQ_KILL_TINT)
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

    if (chr_type & EM33_SEQ_KILL_BLOOD15)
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
    case RNO_INIT:
        pEm->Routine_3 = EM33_ROAR_PLAY;
        SetMove(pEm, 6, 0, 15);
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
        Snd_se_enem(10, pEm);
        break;

    case EM33_ROAR_PLAY:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100))
        {
            pEm->Routine_3 = EM33_ROAR_HOLD;
            SetMove(pEm, 0, 0, 255);
        }
        Add_speedXZ(pEm, 0);
        break;

    case EM33_ROAR_HOLD:
        JointMove(pEm, Kan, Seq, JOINT_FWD, 15);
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
    case RNO_INIT:
        pEm->Routine_3 = EM33_ASCEND_CROUCH;
        SetMove(pEm, 13, 0, 15);
        pEm->Spd_x = SquareRoot0((5000 - pEm->Pos_x) * (5000 - pEm->Pos_x) + (-16600 - pEm->Pos_z) * (-16600 - pEm->Pos_z)) / 17;

        pEm->Spd_y = -1354;
        pEm->Spd_z = 0;

        EF(pEm)->Em_keep = Direction_ck(pEm->Pos_x, pEm->Pos_z, 5000, -16600);
        EF(pEm)->Turn_rev = 0;
        pEm->Neck_flg |= NECK_FLG_DISABLE;

    case EM33_ASCEND_CROUCH:

        Die_move_rot(pEm, 0x80);
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
        if (MoveFlag(pEm, EM33_SEQ_EVENT))
        {
            pEm->Routine_3 = EM33_ASCEND_AIR;
            pEm->Timer3 = 0;
            pEm->Be_flg |= SC_AT;
            EF(pEm)->Jump_flg = 1;
            pEm->Damage_cnt |= DAMAGE_CNT_HOLD;
            Snd_se_enem(6, pEm);
            Pad_vib_set1(8, 100, 0);
        }
        break;

    case EM33_ASCEND_AIR:

        Add_speedXYZ(pEm, 0, 0);
        if (pEm->Timer3 == 0)
        {
            if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100))
            {
                pEm->Timer3 = 1;
                pEm->Be_flg |= KAGE_MASK;
            }
        }

        pEm->Spd_y += 80;
        if (pEm->Spd_y >= 0 && pEm->Pos_y >= -6000)
        {
            *(USHORT*)&pEm->Routine_2 = SetActorSubState(EM33_JUMP_ABOVE, RNO_INIT);
            pEm->Pos_x = 5000;
            pEm->Pos_y = -6000;
            pEm->Pos_z = -16600;
            Snd_se_enem(7, pEm);
            EF(pEm)->Yure_type = STAT_QUAKE_SMALL_NO;
            EF(pEm)->Yure_time = 7;
            Pad_vib_set1(8, 100, 0);
        }
    }

    pEm->nFloor = pEm->Pos_y / 1800;
}

static VOID Em33_Mv_jump10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (pEm->Routine_3 == RNO_INIT)
    {
        pEm->Routine_3 = EM33_ABOVE_STARTED;
        SetMove(pEm, 1, 0, 15);
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
        pEm->Timer0 = SquareRoot0((5000 - G.Player.Pos_x) * (5000 - G.Player.Pos_x) + (-16600 - G.Player.Pos_z) * (-16600 - G.Player.Pos_z)) >> 4;

        pEm->Type |= EM_TYPE_SCE_FLG | TYPE_33_BIT10;
    }

    Spd_get(pEm, Kan, Seq, JOINT_FWD);
    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
    pEm->Timer0 -= abs(pEm->Spd_x);
    if (pEm->Timer0 < 0)
    {
        *(USHORT*)&pEm->Routine_2 = SetActorSubState(EM33_JUMP_DOWN, RNO_INIT);
    }
}

static VOID Em33_Mv_jump20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PLAYER_WORK* pTg;
    register ULONG area;  // Guide_check area of the landing
    register SHORT* pB;   // room block entry of that area

    pTg = &G.Player;

    switch (pEm->Routine_3)
    {
    case RNO_INIT:
        pEm->Routine_3 = EM33_DROP_CROUCH;

        SetMove(pEm, 13, 0, 15);
        area = (SCHAR)down_dest_tbl[Guide_check(pTg->Pos_x, pTg->Pos_z)];
        pB = G.pRoom->pBlock + area * 6 + 2; // X/Z bounds of the block
        pEm->Dest_x = (pB[0] + pB[2]) >> 1;
        pEm->Dest_z = (pB[1] + pB[3]) >> 1;

        pEm->Spd_x = SquareRoot0((pEm->Dest_x - pEm->Pos_x) * (pEm->Dest_x - pEm->Pos_x) + (pEm->Dest_z - pEm->Pos_z) * (pEm->Dest_z - pEm->Pos_z)) / 22;

        pEm->Spd_y = -852;
        pEm->Spd_z = 0;
        EF(pEm)->Em_keep = Direction_ck(pEm->Pos_x, pEm->Pos_z, pEm->Dest_x, pEm->Dest_z);

        pEm->Cdir_y = EF(pEm)->Em_keep;
        pEm->Be_flg |= EM_BE_FALLING;

    case EM33_DROP_CROUCH:

        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
        if (MoveFlag(pEm, EM33_SEQ_EVENT))
        {
            pEm->Routine_3 = EM33_DROP_AIR;
            pEm->Timer3 = 0;
            Snd_se_enem(6, pEm);
        }
        break;

    case EM33_DROP_AIR:

        Add_speedXYZ(pEm, EF(pEm)->Em_keep - pEm->Cdir_y, 0);
        if (pEm->Timer3 == 0)
        {
            if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100))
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

            pEm->Type &= (USHORT)~(EM_TYPE_SCE_FLG | TYPE_33_BIT10);
        }

        if (pEm->Pos_y + 200 >= pEm->Ground)
        {
            pEm->Routine_3 = EM33_DROP_LAND;

            SetMove(pEm, 14, 0, 3);
            pEm->Timer2 = 1;
            EF(pEm)->Jump_flg = 0;

            JointMove(pEm, Kan, Seq, JOINT_FWD, 0x400);
            pEm->Pos_x = pEm->Dest_x;
            pEm->Pos_y = pEm->Ground;
            pEm->Pos_z = pEm->Dest_z;
            pEm->nFloor = 0;
            pEm->Timer3 = 0;
            pEm->Damage_cnt &= ~DAMAGE_CNT_HOLD;
            pEm->Type &= (USHORT)~(EM_TYPE_SCE_FLG | TYPE_33_BIT10);
            Pad_vib_set1(8, 140, 0);
        }

        break;

    case EM33_DROP_LAND:

        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x400))
        {
            EF(pEm)->Jump_flg = 0;

            pEm->Routine_1 = EM33_R1_WALK;
            *(USHORT*)&pEm->Routine_2 = RNO_INIT;

            EF(pEm)->No_jump = 60;
            if ((0x57EA >> (Rnd() & 15)) & 1)
            {
                EF(pEm)->No_jump += 60;
            }

            Mv_kill_ck(pEm);
        }
        Em_seq_sound(pEm);

        if (MoveFlag(pEm, EM33_SEQ_EVENT) && *(SCHAR*)&pEm->Timer2 == 0)
        {
            if (Arm_atck_ck(pEm, 0))
            {
                pEm->Timer2 = 1;
                pEm->Timer3 = 3;
                Snd_se_enem(3, pEm);
                Set_blood((ENEMY_WORK*)&G.Player, 8, 0);
            }
        }

        if (MoveFlag(pEm, SEQ_EM_SE))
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
    register ULONG Pa;    // Guide_check area of the player
    register ULONG Ea;    // Guide_check area of this enemy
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

    return (SCHAR)*(pTbl + Ea * 11 + Pa);
}

static VOID Mv_jump_ck(ENEMY_WORK* pEm)
{
    register ULONG lim; // Life below which the second jump table is used

    if (G.Player.Life < 0)
    {
        return;
    }

    lim = SysFlag(SYS_EASY_MODE) ? 375 : 450;

    if (EF(pEm)->No_jump == 0)
    {
        if (jump_ck_main(pEm, (ULONG)(pEm->Life + 0) < lim) == 0)
        {
            if ((0x1A0 >> (Rnd() & 15)) & 1)
            {
                pEm->Routine_1 = EM33_R1_JUMP;
                *(USHORT*)&pEm->Routine_2 = RNO_INIT;
            }
        }
    }
}

static VOID Em33_Mv_yoro(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        pEm->Routine_2 = EM33_YORO_STAGGER;
        SetMove(pEm, 4, 0, 15);
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
        Snd_se_enem(10, pEm);
        break;

    case EM33_YORO_STAGGER:

        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
        if (MoveFlag(pEm, EM33_SEQ_EVENT))
        {
            pEm->Damage_cnt &= ~DAMAGE_CNT_HOLD;
            if (jump_ck_main(pEm, 1) == 0)
            {
                EF(pEm)->No_yoro = 0;
                *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM33_R1_JUMP, RNO_INIT);
            }
            else
            {
                *(USHORT*)&pEm->Routine_2 = SetActorSubState(EM33_YORO_RECOVER, RNO_INIT);
            }
        }

        Add_speedXZ(pEm, 0);
        break;

    case EM33_YORO_RECOVER:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100))
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM33_R1_WALK, RNO_INIT);
            EF(pEm)->No_yoro = 0;
        }
        Add_speedXZ(pEm, 0);
    }
}

static VOID Em33_Mv_ikaku(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (pEm->Routine_2 == RNO_INIT)
    {
        pEm->Routine_2 = EM33_IKAKU_LOOP;

        EF(pEm)->Status = 2;
        SetMove(pEm, 6, 0, 15);
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
        Snd_se_enem(11, pEm);
    }
    else
    {
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100))
        {
            pEm->Damage_cnt &= ~DAMAGE_CNT_HOLD;
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM33_R1_WALK, RNO_INIT);
            EF(pEm)->No_yoro = 0;
        }
        Add_speedXZ(pEm, 0);
    }
}

static VOID Em33_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (pEm->Routine_2 == RNO_INIT)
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
    register EM33_FREE* pFp;
    register LONG lim; // Life threshold that selects yoro_tbl00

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
        SVECTOR Ofs;           // blood spray offset from the part
        register UCHAR parts;  // part the blood sprays from
        register UCHAR type;   // blood spray type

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
        *(ULONG*)&pEm->Routine_0 = (pFp->Rno3_stk << 24) + ((pFp->Rno2_stk << 16) + (pFp->Rno1_stk << 8) + EM_R0_MOVE);
        Em33_Move(pEm, Kan, Seq);
        return;
    }

    lim = SysFlag(SYS_EASY_MODE) ? 500 : 600;
    if (pEm->Life >= lim)
    {
        EF(pEm)->Dmg_stk -= yoro_tbl00[pEm->Routine_1 - 1];
        if (EF(pEm)->Dmg_stk <= 0)
        {
            EF(pEm)->Turn_on = 0;
            EF(pEm)->Dmg_stk = 40;
            EF(pEm)->No_yoro = 1;
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM33_R1_YORO, RNO_INIT);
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
                *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM33_R1_IKAKU, RNO_INIT);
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
    *(ULONG*)&pEm->Routine_0 = (EF(pEm)->Rno3_stk << 24) + ((EF(pEm)->Rno2_stk << 16) + (EF(pEm)->Rno1_stk << 8) + EM_R0_MOVE);

    Em33_Move(pEm, Kan, Seq);
}

static VOID Em33_dmg_nml10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Spd_get(pEm, Kan, Seq, JOINT_FWD);
    if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100))
    {
        pEm->Damage_cnt &= ~DAMAGE_CNT_HOLD;
        *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM33_R1_WALK, RNO_INIT);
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
    register ULONG add; // 0 or 4 by Damage_no; no effect on the range as & 7 follows
    register ULONG rno; // Routine_1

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
    register ULONG add; // blood_rnd base, 0 or 4 by Damage_no

    add =(pEm->Damage_no % 3) ? 4 : 0;

    if (pEm->Routine_0 == EM_R0_DAMAGE)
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
    if (pEm->Routine_0 == EM_R0_DAMAGE)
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
    SVECTOR Sv0;     // effect position, also scratch
    SVECTOR Sv1;     // spray origin in world space
    SVECTOR Sv2;     // spray advance per step in world space
    MATRIX M;        // rotation toward the player
    SHORT Dir;       // Mg_dir
    PARTS_W* pP_ptr; // part 9, gives the spray origin height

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
        EspCall(0x00, 1, 0, 0x65C - EF(pEm)->Mg_t0 * 36 - Rnd(), Dir, &GsIDMATRIX, &Sv0);

        EF(pEm)->Mg_t0++;
        Sv0.vx = Sv1.vx + pEm->Pos_x + Sv2.vx + 0x80 - Rnd();
        Sv0.vz = Sv1.vz + pEm->Pos_z + Sv2.vz + 0x80 - Rnd();
        EspCall(0x00, 1 - (Rnd() & 1), 0, 0x65C - EF(pEm)->Mg_t0 * 36 - Rnd(), Dir, &GsIDMATRIX, &Sv0);

        if (EF(pEm)->Mg_t0 == 1)
        {
            EspCall(0x00, 2, 0, 0x17D0, Dir + ANGLE_180, &GsIDMATRIX, &Sv0);
            EspCall(0x00, 2, 0, 0xC18, Dir + ANGLE_180, &GsIDMATRIX, &Sv0);
        }

        EF(pEm)->Mg_t0++;
        Sv0.vx = Sv1.vx + pEm->Pos_x + (Sv2.vx << 1);
        Sv0.vz = Sv1.vz + pEm->Pos_z + (Sv2.vz << 1);
        EspCall(0x00, 1, 0, 0x65C - EF(pEm)->Mg_t0 * 36 - Rnd(), Dir, &GsIDMATRIX, &Sv0);

        EF(pEm)->Mg_t0++;
        Sv0.vx = Sv1.vx + pEm->Pos_x + Sv2.vx * 3 + 0x80 - Rnd();
        Sv0.vz = Sv1.vz + pEm->Pos_z + Sv2.vz * 3 + 0x80 - Rnd();
        EspCall(0x00, 1 - (Rnd() & 1), 0, 0x65C - EF(pEm)->Mg_t0 * 36 - Rnd(), Dir, &GsIDMATRIX, &Sv0);

        EF(pEm)->Mg_t0++;
        Sv0.vx = Sv1.vx + pEm->Pos_x + (Sv2.vx << 2);
        Sv0.vz = Sv1.vz + pEm->Pos_z + (Sv2.vz << 2);
        EspCall(0x00, 1, 0, 0x65C - EF(pEm)->Mg_t0 * 36 - Rnd(), Dir, &GsIDMATRIX, &Sv0);

        EF(pEm)->Mg_t0++;
        Sv0.vx = Sv1.vx + pEm->Pos_x + Sv2.vx * 5 + 0x80 - Rnd();
        Sv0.vz = Sv1.vz + pEm->Pos_z + Sv2.vz * 5 + 0x80 - Rnd();
        EspCall(0x00, 1 - (Rnd() & 1), 0, 0x65C - EF(pEm)->Mg_t0 * 36 - Rnd(), Dir, &GsIDMATRIX, &Sv0);

        EF(pEm)->Mg_t0++;
        Sv0.vx = Sv1.vx + pEm->Pos_x + Sv2.vx * 6;
        Sv0.vz = Sv1.vz + pEm->Pos_z + Sv2.vz * 6;
        EspCall(0x00, 1, 0, 0x65C - EF(pEm)->Mg_t0 * 36 - Rnd(), Dir, &GsIDMATRIX, &Sv0);

        EF(pEm)->Mg_t0++;
        Sv0.vx = Sv1.vx + pEm->Pos_x + Sv2.vx * 7 + 0x80 - Rnd();
        Sv0.vz = Sv1.vz + pEm->Pos_z + Sv2.vz * 7 + 0x80 - Rnd();
        EspCall(0x00, 1 - (Rnd() & 1), 0, 0x65C - EF(pEm)->Mg_t0 * 30 - Rnd(), Dir, &GsIDMATRIX, &Sv0);

        if (EF(pEm)->Mg_t0++ >= 17)
        {
            EF(pEm)->Mg_r0 = 0;
        }
    }
}

static LONG Die_move_rot(ENEMY_WORK* pEm, SHORT rot)
{
    register SHORT d0; // signed angle left to the Em_keep heading

    d0 = EF(pEm)->Em_keep - (pEm->Cdir_y & ANGLE_MASK);
    if (abs(d0) >= rot)
    {
        if (abs(d0) >= ANGLE_180)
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
    register LONG d0; // angle left to the escape heading, then the Y that ends the fall

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        pEm->Routine_2 = EM33_DIE_STAGGER;
        SetMove(pEm, 4, 0, 15);
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
        EF(pEm)->Em_keep = esc_rot_tbl[Guide_check(pEm->Pos_x, pEm->Pos_z)];
        pEm->Timer2 = (EF(pEm)->Em_keep & (ANGLE_90 - 1)) != 0;
        pEm->Timer0 = 45;
        pEm->Timer3 = 2;

        em33_dmg_init[pEm->Routine_1 - 1](pEm, Kan, Seq);
        EF(pEm)->Jump_flg = 0;
        Snd_se_enem(10, pEm);
        pEm->Neck_flg |= NECK_FLG_DISABLE;

        break;

    case EM33_DIE_STAGGER:

        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100))
        {
            pEm->Routine_2 = EM33_DIE_RUN;
            SetMove(pEm, 2, 0, 15);
            Spd_get(pEm, Kan, Seq, JOINT_FWD);
            JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
            pEm->Be_flg |= EM_BE_FALLING;
        }
        else
        {
            Add_speedXZ(pEm, 0);
        }

        break;

    case EM33_DIE_RUN:

        Die_move_rot(pEm, 16);
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
        d0 = EF(pEm)->Em_keep - (pEm->Cdir_y & ANGLE_MASK);
        if ((pEm->Sca_info & SCA_HIT_SOLID) && abs(d0) < ANGLE_90)
        {
            pEm->Routine_2 = EM33_DIE_WALL;
            SetMove(pEm, 17, 0, 15);
            Spd_get(pEm, Kan, Seq, JOINT_FWD);
            JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
            Snd_se_enem(12, pEm);
            break;
        }
        Em_seq_sound(pEm);
        Add_speedXZ(pEm, 0);
        break;

    case EM33_DIE_WALL:

        Die_move_rot(pEm, 24);
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
        Add_speedXZ(pEm, 0);
        if (MoveFlag(pEm, EM33_SEQ_EVENT))
        {
            pEm->Routine_2 = EM33_DIE_THRASH;
            SetMove(pEm, 18, 0, 15);
        }
        break;

    case EM33_DIE_THRASH:

        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100))
        {
            pEm->Hokan_flg = 15;
        }

        if (MoveFlag(pEm, EM33_SEQ_EVENT))
        {
            if (--pEm->Timer3 == 0)
            {
                pEm->Routine_2 = EM33_DIE_PRE_JUMP;
                pEm->Be_flg |= (EM_BE_DYING | SC_AT | EM_BE_OBJ_INTERACT);
                SetMove(pEm, 19, 0, 15);
            }
        }

        break;

    case EM33_DIE_PRE_JUMP:

        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
        if (MoveFlag(pEm, EM33_SEQ_EVENT))
        {
            pEm->Routine_2 = EM33_DIE_JUMP;
            pEm->Timer3 = 0;
            pEm->Spd_x = 220;
            pEm->Spd_y = -1000;

            EF(pEm)->Jump_flg = 1;
            pEm->Be_flg |= KAGE_MASK;
        }
        break;

    case EM33_DIE_JUMP:

        if (pEm->Timer3 == 0)
        {
            if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100))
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
            pEm->Routine_2 = EM33_DIE_HANG;
            pEm->Pos_y = d0;
            SetMove(pEm, 15, 0, 1);
            Snd_se_enem(*(SCHAR*)&pEm->Timer2 ? 9 : 8, pEm);

            break;
        }
        break;

    case EM33_DIE_HANG:
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x800))
        {
            pEm->Routine_2 = EM33_DIE_RISE_START;
            pEm->Spd_y = -900;
            SetMove(pEm, 20, 0, 3);
            Snd_se_enem(6, pEm);
            Em_dead_flg_on(pEm);
        }
        break;

    case EM33_DIE_RISE_START:

        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x400);
        Add_speedXYZ(pEm, 0, 0);
        pEm->Spd_y += 160;
        if (pEm->Spd_y >= 0)
        {
            pEm->Routine_2 = EM33_DIE_RISE_END;
            Snd_se_enem(14, pEm);
        }
        break;

    case EM33_DIE_RISE_END:

        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x400))
        {
            pEm->Routine_2 = EM33_DIE_DRAG_UP;
        }

        break;

    case EM33_DIE_DRAG_UP:

        pEm->Pos_y -= 180;
        if (pEm->Pos_y < -13000)
        {
            pEm->Routine_2 = EM33_DIE_GONE;
        }

        break;

    case EM33_DIE_GONE:
        pEm->Routine_2 = EM33_DIE_DONE;
    }

    if (pEm->Routine_2 < EM33_DIE_DONE)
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
    if (pEm->Routine_2 == RNO_INIT)
    {
        pEm->Routine_2 = EM33_CEILING_WAIT;
        pEm->Sce_free1 = 0;
        SetMove(pEm, 16, 19, 15);
        EF(pEm)->Core_rno0 = 1;
        EF(pEm)->Core_rno1 = 1;

        pEm->Be_flg |= KAGE_MASK;
        pEm->Neck_flg |= NECK_FLG_DISABLE;
    }

    if (pEm->Sce_free0 == 1)
    {
        pEm->Routine_1 = EM33_R1_WAIT;
        *(USHORT*)&pEm->Routine_2 = RNO_INIT;
    }
}

static VOID Em33_sce10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        pEm->Routine_2 = EM33_SCE_DROP_FALL;
        pEm->Spd_x = pEm->Spd_z = 0;
        pEm->Spd_y = 750;
        pEm->Timer3 = 0;
        pEm->Be_flg &= ~KAGE_MASK;

    case EM33_SCE_DROP_FALL:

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
            pEm->Routine_2 = EM33_SCE_DROP_LANDED;
            pEm->Pos_y = pEm->Ground;
            SetMove(pEm, 14, 0, 0);
            JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
        }

        break;

    case EM33_SCE_DROP_LANDED:

        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100))
        {
            pEm->Routine_2 = EM33_SCE_DROP_WAIT;
            SetMove(pEm, 0, 0, 15);
        }
        break;

    case EM33_SCE_DROP_WAIT:

        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
        if (pEm->Sce_free0 == 2)
        {
            pEm->Routine_1 = EM33_R1_WALK;
            *(USHORT*)&pEm->Routine_2 = RNO_INIT;
        }
    }
    Em33_Yure_ck(pEm);
}

static VOID Em33_sce20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register ULONG d0; // the part after touch_tbl entry 0's part

    if (pEm->Routine_2 == RNO_INIT)
    {
        pEm->Routine_2 = EM33_SCE_SWIPE_LOOP;
        SetMove(pEm, 7, 0, 15);
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
        pEm->Timer3 = 0;
        return;
    }

    Spd_get(pEm, Kan, Seq, JOINT_FWD);
    if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100))
    {
        pEm->Routine_1 = EM33_R1_TURN;
        *(USHORT*)&pEm->Routine_2 = RNO_INIT;
    }

    Add_speedXZ(pEm, 0);
    Em_seq_sound(pEm);

    if (MoveFlag(pEm, EM33_SEQ_EVENT) && pEm->Routine_3 == RNO_INIT)
    {
        pEm->Routine_3 = EM33_SCE_SWIPE_SE;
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
    case RNO_INIT:
        pEm->Routine_2 = EM33_SCE_LEAP_WAIT;
        SetMove(pEm, 0, 0, 15);
        pEm->Spd_y = -750;

    case EM33_SCE_LEAP_WAIT:

        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
        if (pEm->Sce_free0 == 3)
        {
            pEm->Routine_2 = EM33_SCE_LEAP_CROUCH;
            SetMove(pEm, 13, 0, 15);
        }
        break;

    case EM33_SCE_LEAP_CROUCH:

        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
        if (MoveFlag(pEm, EM33_SEQ_EVENT))
        {
            pEm->Routine_2 = EM33_SCE_LEAP_AIR;
            pEm->Timer3 = 0;
            EF(pEm)->Jump_flg = 1;
            Snd_se_enem(6, pEm);
        }
        break;

    case EM33_SCE_LEAP_AIR:

        Add_speedXYZ(pEm, 0, 0);
        if (pEm->Timer3 == 0)
        {
            if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100))
            {
                pEm->Timer3 = 1;
                pEm->Be_flg |= KAGE_MASK;
            }
        }

        if (pEm->Pos_y < -9000)
        {
            pEm->Routine_1 = EM33_R1_ATCK;
            *(USHORT*)&pEm->Routine_2 = RNO_INIT;
        }
    }
    Em33_Yure_ck(pEm);
}

static VOID Em33_sce40(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (pEm->Routine_2 == RNO_INIT)
    {
        pEm->Routine_2 = EM33_ABOVE_WAIT;
        SetMove(pEm, 0, 0, 15);
    }

    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
    pEm->Sce_free1 = 1;
}

VOID Pldamage_Em133(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    pldamage_tbl[pEm->Routine_1](pEm, Seq, Kan);
}

static VOID Em33_pldmg_push(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register ULONG dir; // push direction, the player's Routine_1

    Kan =(ULONG)pEm->pKan_t_ptr;
    Seq = (ULONG)pEm->pSeq_t_ptr;

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        pEm->Routine_2 = EM33_PLDM_LOOP;
        dir = pEm->Routine_1;
        pEm->Neck_flg |= NECK_FLG_DISABLE;
        SetMove(pEm, dir + 3, 0, 15);
        pEm->Spd_x = 600;
        pEm->Spd_y = pEm->Spd_z = 0;
        if (dir == EM33_PLDM_PUSH)
        {
            pEm->Timer0 = ANGLE_180;
        }
        else
        {
            pEm->Timer0 = 0;
        }

        SoundEffect(SE_BANK_CORE, SOUND_CORE_PL1 + (dir & 1), SE_3D, &pEm->Pos_x);

    case EM33_PLDM_LOOP:

        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100))
        {
            pEm->Neck_flg &= ~NECK_FLG_DISABLE;
            pEm->Damage_cnt &= ~DAMAGE_CNT_HOLD;
            *(ULONG*)&pEm->Routine_0 = SetActorState(PL_R0_MOVE, PL_R1_MV_STAND, RNO_INIT);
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
    register ENEMY_WORK* pG3; // the enemy holding the player
    register PARTS_W* pP_ptr;
    register ULONG d0;        // catch part number + 1 from the holder's sequence word; 0 = none

    Kan = (ULONG)pEm->pKan_t_ptr;
    Seq = (ULONG)pEm->pSeq_t_ptr;

    if (pEm->Routine_2 == RNO_INIT)
    {
        pEm->Routine_2 = EM33_PLDM_LOOP;
        pEm->Neck_flg |= NECK_FLG_DISABLE;
        SetMove(pEm, pEm->Routine_1 + 1, 0, 15);
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
        SoundEffect(SE_BANK_CORE, SOUND_CORE_PL1 + pEm->Timer0, SE_3D, &pEm->Pos_x);
    }
    else
    {
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100))
        {
            pEm->Neck_flg &= ~NECK_FLG_DISABLE;
            pEm->Damage_cnt &= ~DAMAGE_CNT_HOLD;
            *(ULONG*)&pEm->Routine_0 = SetActorState(PL_R0_MOVE, PL_R1_MV_STAND, RNO_INIT);
            return;
        }
    }

    pG3 = (ENEMY_WORK*)pEm->pEnemy_ptr;
    d0 = (MoveWord(pG3) >> EM33_SEQ_CATCH_SFT) & 0xF;
    if (d0)
    {
        pP_ptr = &pG3->pSin_parts_ptr[catch_parts_tbl[d0 - 1]];
        pEm->Pos_x = pP_ptr->Workm.t[0];
        pEm->Pos_z = pP_ptr->Workm.t[2];
    }
}

VOID Pldie_Em133(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;
    register ENEMY_WORK* pTg; // the enemy holding the player
    register ULONG chr_type;  // current sequence word
    register ULONG i;
    register UCHAR Ofs;       // subtracted from most vibration start delays

    pTg = (ENEMY_WORK*)pEm->pEnemy_ptr;

    switch (pEm->Routine_1)
    {
    case EM33_PLDIE_START:
        pEm->Routine_1 = EM33_PLDIE_PLAY;
        pEm->Neck_flg |= NECK_FLG_DISABLE;
        pEm->Life = -1;
        SetMove(pEm, 6, pTg->Move_cnt - 1, 15);
        // vibration script
        Ofs = SysFlag(SYS_JAPAN_VER) ? 15 : 0;
        Pad_vib_set0(8, 0);
        Pad_vib_set1(20, 250, 4);
        Pad_vib_fade_set(35, 250, 60, 24);
        Pad_vib_set0(3, 30);
        Pad_vib_set0(2, 40);
        Pad_vib_set0(3, 60 - Ofs);
        Pad_vib_set1(8, 250, 60 - Ofs);
        Pad_vib_set1(35, 80, 68 - Ofs);
        Pad_vib_set0(2, 68 - Ofs);
        Pad_vib_set0(2, 75 - Ofs);
        Pad_vib_set0(3, 80 - Ofs);
        Pad_vib_set0(3, 100 - Ofs);
        Pad_vib_set1(6, 250, 100 - Ofs);
        Pad_vib_set0(2, 106 - Ofs);
        Pad_vib_set1(8, 250, 110);
        Pad_vib_fade_set(60, 250, 0, 118);

    case EM33_PLDIE_PLAY:
        pEm->Cdir_y += ANGLE_180;
        Null_pos_set(pEm, Kan, Seq, JOINT_FWD);
        pEm->Cdir_y -= ANGLE_180;
        pEm->Routine_1 += JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
    }

    chr_type = MoveWord(pEm);
    if (chr_type & EM33_SEQ_EVENT)
    {
        Set_blood(pEm, 8, 0);
        pP_ptr = &pEm->pSin_parts_ptr[8];
        pP_ptr->Be_flg &= ~PARTS_BE_PRESENT;
        if (pEm->Id & 1)
        {
            for (i = 15; i < 19; i++)
            {
                pP_ptr = &pEm->pSin_parts_ptr[i];
                pP_ptr->Be_flg &= ~PARTS_BE_PRESENT;
            }
        }

        pP_ptr = pEm->pSin_parts_ptr;
        pP_ptr->Be_flg |= PARTS_BE_COLOR_PLUS;
        PartsColor(pP_ptr)->Color1 = RGB(64, 0, 0);
        PartsColor(pP_ptr)->Color2 = RGB(32, 16, 16);

        pP_ptr = &pEm->pSin_parts_ptr[9];
        pP_ptr->Be_flg |= PARTS_BE_COLOR_PLUS;
        PartsColor(pP_ptr)->Color1 = RGB(64, 0, 0);
        PartsColor(pP_ptr)->Color2 = RGB(32, 16, 16);

        pP_ptr = &pEm->pSin_parts_ptr[13];
        pP_ptr->Be_flg |= PARTS_BE_COLOR_PLUS;
        PartsColor(pP_ptr)->Color1 = RGB(64, 0, 0);
        PartsColor(pP_ptr)->Color2 = RGB(32, 16, 16);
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
    register SHORT x; // random eye step
    register SHORT y; // random bits selecting the axes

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
    register PARTS_W* pP_ptr;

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
    register PARTS_W* pP_ptr;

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
    register PARTS_W* pP_ptr;
    SVECTOR Sv;                // effect position or offset
    register LONG dir;         // direction from the enemy toward the player
    register LONG Id;          // effect id, Id & BLOOD_ID_MASK
    register BLOOD_PAL_TBL* tbl;

    tbl = &blood_id_tbl[type];

    dir = Direction_ck(pEm->Pos_x, pEm->Pos_z, G.Player.Pos_x, G.Player.Pos_z);

    pP_ptr = &pEm->pSin_parts_ptr[parts];

    Id = tbl->Id & BLOOD_ID_MASK;

    if (!(tbl->Id & BLOOD_ID_ON_PART))
    {
        Sv.vx = pP_ptr->Workm.t[0];
        Sv.vy = pP_ptr->Workm.t[1];
        Sv.vz = pP_ptr->Workm.t[2];
        EspCallT(Id, tbl->Type + tbl->Pal, tbl->Zoom, dir, &GsIDMATRIX, &Sv);
    }
    else
    {
        Sv.vy = Sv.vz = 0;
        Sv.vx = 300;
        EspCallT(Id, tbl->Type + tbl->Pal, tbl->Zoom, dir, &pP_ptr->Workm, &Sv);
    }
}

static VOID Set_blood_ofs(ENEMY_WORK* pEm, UCHAR parts, UCHAR type, SVECTOR* pOfs)
{
    register PARTS_W* pP_ptr;
    SVECTOR Sv;                // effect position
    register LONG dir;         // direction from the enemy toward the player
    register LONG Id;          // effect id, Id & BLOOD_ID_MASK
    register BLOOD_PAL_TBL* tbl;

    tbl = &blood_id_tbl[type];

    dir = Direction_ck(pEm->Pos_x, pEm->Pos_z, G.Player.Pos_x, G.Player.Pos_z);

    pP_ptr = &pEm->pSin_parts_ptr[parts];

    Id = tbl->Id & BLOOD_ID_MASK;

    if (!(tbl->Id & BLOOD_ID_ON_PART))
    {
        Sv.vx = pOfs->vx + pP_ptr->Workm.t[0];
        Sv.vy = pOfs->vy + pP_ptr->Workm.t[1];
        Sv.vz = pOfs->vz + pP_ptr->Workm.t[2];
        EspCallT(Id, tbl->Type + tbl->Pal, tbl->Zoom, dir, &GsIDMATRIX, &Sv);
    }
    else
    {
        EspCallT(Id, tbl->Type + tbl->Pal, tbl->Zoom, dir, &pP_ptr->Workm, pOfs);
    }
}

static VOID Em33_Pl_to_dmg(UCHAR dir)
{
    register PLAYER_WORK* pPl = &G.Player;

    pPl->Routine_0 = PL_R0_DAMAGE;
    pPl->Routine_1 = dir + PL_R1_DM_STAGGER_0;
    pPl->Routine_2 = RNO_INIT;
    pPl->Routine_3 = RNO_INIT;
}

static VOID Em33_Pl_to_dmg2(ENEMY_WORK* pEm, UCHAR Type, UCHAR Dir)
{
    register PLAYER_WORK* pPl = &G.Player;

    pPl->pEnemy_ptr = (ULONG*)pEm;
    *(ULONG*)&pPl->Routine_0 = PL_R0_EM_DAMAGE;
    pPl->pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
    pPl->pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
    pPl->Routine_1 = Type + Dir;
}

static VOID Em33_Pl_to_die(VOID)
{
    register PLAYER_WORK* pPl = &G.Player;

    pPl->Routine_0 = PL_R0_DIE;
    pPl->Routine_1 = PL_R1_DIE;
    pPl->Routine_2 = RNO_INIT;
    pPl->Routine_3 = RNO_INIT;
}

static LONG Arm_touch_ck(ENEMY_WORK* pEm, ULONG Type)
{
    register PARTS_W* pPt; // arm part
    register PLAYER_WORK* pTg;

    pTg = &G.Player;

    pPt = &pEm->pSin_parts_ptr[touch_tbl[Type * 2]];

    if (!(pTg->Damage_cnt & DAMAGE_CNT_HOLD) && pTg->Life >= 0)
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
    register PLAYER_WORK* pPl;
    register PARTS_W* pP_ptr;

    if (Arm_touch_ck(pEm, Type))
    {
        if (Pl_life_down(20, 0) != 2)
        {
            pPl = &G.Player;
            pP_ptr = &pEm->pSin_parts_ptr[3];
            pPl->Timer0 = Direction_ck(pP_ptr->Workm.t[0], pP_ptr->Workm.t[2], pPl->Pos_x, pPl->Pos_z);

            if (EF(pEm)->Jump_flg == 0)
            {
                Em33_Pl_to_dmg2(pEm, EM33_PLDM_PUSH, Cdir_ck(pEm, pPl));
            }
            else
            {
                Em33_Pl_to_dmg(Cdir_ck(pEm, pPl));
            }
            Pad_vib_set0(8, 0);
            Pad_vib_set1(8, 250, 4);
            return 1;
        }

        Em33_Pl_to_die();
        return -1;
    }

    return 0;
}

static LONG Combo_atck_ck(ENEMY_WORK* pEm, ULONG Type)
{
    register PLAYER_WORK* pPl;

    if (Arm_touch_ck(pEm, Type))
    {
        if (Pl_life_down((Type & 2) ? EM33_COMBO_DAMAGE_LOW : EM33_COMBO_DAMAGE, 0) != 2)
        {
            pPl = &G.Player;
            if (Type)
            {
                Em33_Pl_to_dmg2(pEm, EM33_PLDM_COMBO, Cdir_ck(pEm, pPl));
            }
            else
            {
                Em33_Pl_to_dmg(Cdir_ck(pEm, pPl) + (PL_R1_DM_KNOCKBACK - PL_R1_DM_STAGGER_0));
            }
            Pad_vib_set0(8, 0);
            Pad_vib_set1(8, 250, 4);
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
    register PARTS_W* pP_ptr;

    pP_ptr = &pEm->pSin_parts_ptr[no];

    return Sca_ck_hit((VECTOR*)pP_ptr->Workm.t, r, 1 << pEm->nFloor, SCA_EM);
}

static VOID Em33_core_me_mv(ENEMY_WORK* pEm, PARTS_W* pP_ptr)
{
    UCHAR Me3[3] = { 2, 46, 54 }; // count, then eye GT3 polygon indices

    // count, then eye GT4 polygon indices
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
    register SHORT Tmp_y; // previous horizontal accel, then angle, then its movement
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
        SCHAR _Tate_clamp = -17;    // signed byte for the clamp store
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
    register PARTS_W* pP_ptr;

    pP_ptr = &pEm->pSin_parts_ptr[Parts];
    ((SHORT*)pP_ptr->pSa_dat_head)[Ofs * 2 + 6] = Rate;
    Sa_parts_allmv(pEm, pP_ptr);
}

static VOID Em33_Yure_ck(ENEMY_WORK* pEm)
{
    if (EF(pEm)->Yure_time)
    {
        G.Status_flg |= STAT_NO_MASK(EF(pEm)->Yure_type);
        if (!--EF(pEm)->Yure_time)
        {
            G.Status_flg &= ~STAT_QUAKE_SMALL;
            G.Status_flg &= ~STAT_QUAKE_LARGE;
        }
    }
}

// pad byte after the template data in the overlay image; never referenced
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
