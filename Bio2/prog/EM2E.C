/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\EM2E.C
 */
// declarations the matching build needs from the headers below (see the *_TU_* blocks in them)
#define EM_SUB_TU_RND_ALT_DECL
#define EM_SUB_TU_CDIR_CK_ALT_DECL
#define EM_SUB_TU_GOTO00_CK_ALT_DECL
#define EM_SUB_TU_ALT_DECL
#include "EM2E.H"
#include <LIBGS.H>
#include "EM_SUB.H"
#include "EM_SUB2.H"
#include "ESP.H"
#include "JOINT.H"
#include "MAIN.H"
#include "OBA.H"
#include "PAD.H"
#include "ROOT_CK.H"
#include "SCA.H"
#include "SND.H"
#include "SPL_AUTO.H"
#include "SUB.H"
#include "DEF\FLAG.H"
#include "DEF\ITEM.H"

// this overlay's private work area in ENEMY_WORK.Free[]
#define EF(p) ((EM2E_FREE*)((UCHAR*)(p)->Free + 4))

// the Em23, Em2a and Em2b life values below, in both sets, are not read in EM2E.C
static USHORT Em23_life = 0x12C;                 // Em23 life, normal difficulty
static USHORT Em23_life_easy = 0x12C;             // Em23 life, easy difficulty
static USHORT Em2a_life[10] =
{
    0xFA,  // 0 //
    0x1C2, // 1 //
    0x12C, // 2 //
    0x12C, // 3 //
    0xDC,  // 4 //
    0x12C, // 5 //
    0x190, // 6 //
    0x12C, // 7 //
    0x190, // 8 //
    0x15E  // 9 //
}; // Em2a life table, normal difficulty
static USHORT Em2a_life_easy[10] =
{
    0xB4,  // 0 //
    0x154, // 1 //
    0xDC,  // 2 //
    0xF0,  // 3 //
    0xAF,  // 4 //
    0xF0,  // 5 //
    0x136, // 6 //
    0xF0,  // 7 //
    0x136, // 8 //
    0x12C  // 9 //
}; // Em2a life table, easy difficulty
static USHORT Em2b_life = 0xFA;                   // Em2b life, normal difficulty
static USHORT Em2b_life_easy = 0xC8;              // Em2b life, easy difficulty
static USHORT Em2e_life[16] =
{
    0x61, // 0 //
    0x77, // 1 //
    0x61, // 2 //
    0x5A, // 3 //
    0x61, // 4 //
    0x5A, // 5 //
    0x77, // 6 //
    0x61, // 7 //
    0x5A, // 8 //
    0x5A, // 9 //
    0x59, // 10 //
    0x77, // 11 //
    0x45, // 12 //
    0x5A, // 13 //
    0x59, // 14 //
    0x77  // 15 //
}; // base life picked by Rnd() & 0xF, normal difficulty
static USHORT Em2e_life_easy[16] =
{
    0x59, // 0 //
    0x45, // 1 //
    0x59, // 2 //
    0x4F, // 3 //
    0x63, // 4 //
    0x45, // 5 //
    0x4F, // 6 //
    0x3B, // 7 //
    0x45, // 8 //
    0x3B, // 9 //
    0x3B, // 10 //
    0x45, // 11 //
    0x3B, // 12 //
    0x3B, // 13 //
    0x3B, // 14 //
    0x45  // 15 //
}; // base life, easy difficulty
static USHORT Em23_life_flg40 = 0xF0;              // Em23 life, second set, normal difficulty
static USHORT Em23_life_easy_flg40 = 0xF0;         // Em23 life, second set, easy difficulty
static USHORT Em2a_life_flg40[10] =
{
    0xFA,  // 0 //
    0x1C2, // 1 //
    0x12C, // 2 //
    0x12C, // 3 //
    0xDC,  // 4 //
    0x12C, // 5 //
    0x190, // 6 //
    0x12C, // 7 //
    0x190, // 8 //
    0x15E  // 9 //
}; // Em2a life table, second set, normal difficulty
static USHORT Em2a_life_easy_flg40[10] =
{
    0xB4,  // 0 //
    0x154, // 1 //
    0xDC,  // 2 //
    0xF0,  // 3 //
    0xAF,  // 4 //
    0xF0,  // 5 //
    0x136, // 6 //
    0xF0,  // 7 //
    0x136, // 8 //
    0x12C  // 9 //
}; // Em2a life table, second set, easy difficulty
static USHORT Em2b_life_flg40 = 0xFA;              // Em2b life, second set, normal difficulty
static USHORT Em2b_life_easy_flg40 = 0xC8;         // Em2b life, second set, easy difficulty
static USHORT Em2e_life_flg40[16] =
{
    0x6B, // 0 //
    0x64, // 1 //
    0x6B, // 2 //
    0x81, // 3 //
    0x6B, // 4 //
    0x64, // 5 //
    0x81, // 6 //
    0x64, // 7 //
    0x81, // 8 //
    0x64, // 9 //
    0x63, // 10 //
    0x81, // 11 //
    0x4F, // 12 //
    0x64, // 13 //
    0x63, // 14 //
    0x81  // 15 //
}; // base life while SYS_ALT_DATA_SET is set, normal difficulty
static USHORT Em2e_life_easy_flg40[16] =
{
    0x63, // 0 //
    0x4F, // 1 //
    0x63, // 2 //
    0x59, // 3 //
    0x6D, // 4 //
    0x4F, // 5 //
    0x59, // 6 //
    0x6D, // 7 //
    0x6D, // 8 //
    0x45, // 9 //
    0x6D, // 10 //
    0x4F, // 11 //
    0x45, // 12 //
    0x45, // 13 //
    0x45, // 14 //
    0x4F  // 15 //
}; // base life while SYS_ALT_DATA_SET is set, easy difficulty
static EM2E_HITSIZE Arm_hit_size[4] =
{
    { 0x15, 0x3E8 }, // 0 //
    { 0x17, 0x320 }, // 1 //
    { 0xF, 0x3E8 },  // 2 //
    { 0x11, 0x320 }  // 3 //
}; // arm hit box part and radius per slot
static EM2E_HAND Hand_tbl[8] =
{
    { 14, 2, 0, 0xC8, 0 },      // 0 //
    { 15, 2, 0, 0, 0 },         // 1 //
    { 20, 1, 0, 0x12C, 0 },     // 2 //
    { 21, 1, 0, 0, 0 },         // 3 //
    { 1, 2, 0, 0, 0 },          // 4 //
    { 5, 1, 0, 0, 0 },          // 5 //
    { 9, 2, 0, -0xA, -0x64 },   // 6 //
    { 10, 1, 0, -0x14, 0x96 }   // 7 //
}; // per hand slot: followed part (the hand's Type is it plus 1), Att bits and offset from the part
static UCHAR Hand_set_tbl[16] =
{
    2, // 0 //
    3, // 1 //
    5, // 2 //
    6, // 3 //
    0, // 4 //
    1, // 5 //
    4, // 6 //
    7, // 7 //
    0, // 8 //
    3, // 9 //
    6, // 10 //
    7, // 11 //
    1, // 12 //
    2, // 13 //
    6, // 14 //
    7  // 15 //
}; // four rows of four Hand_tbl slots; one random row supplies the hands spawned
static UCHAR fire_rnd_tbl[16] =
{
    0,  // 0 //
    1,  // 1 //
    9,  // 2 //
    14, // 3 //
    5,  // 4 //
    10, // 5 //
    20, // 6 //
    17, // 7 //
    2,  // 8 //
    21, // 9 //
    10, // 10 //
    0,  // 11 //
    7,  // 12 //
    15, // 13 //
    3,  // 14 //
    9   // 15 //
}; // body parts for the fire, acid and spark effects, picked from a random index
static CODE_PTR Em2e_routine_0[8] =
{
    &Em2e_Init,     // 0 //
    &Em2e_Move,     // 1 //
    &Em2e_Damage,   // 2 //
    &Em2e_Die,      // 3 //
    &Em2e_Scenario, // 4 //
    0,              // 5 //
    0,              // 6 //
    &Em2e_Dead      // 7 //
}; // per-Routine_0 state dispatch
static UCHAR Type_rno_tbl[8] =
{
    0,  // 0 //
    1,  // 1 //
    0,  // 2 //
    1,  // 3 //
    8,  // 4 //
    8,  // 5 //
    9,  // 6 //
    11  // 7 //
}; // initial Routine_1 value per Type & 0xF
static CODE_PTR em2e_move_tbl[12] =
{
    &Em2e_Mv_taiki,    // 0 //
    &Em2e_Mv_walk,     // 1 //
    &Em2e_Mv_reverse,  // 2 //
    &Em2e_Mv_turn,     // 3 //
    &Em2e_Mv_struck,   // 4 //
    &Em2e_Mv_poison,   // 5 //
    &Em2e_Mv_neck,     // 6 //
    &Em2e_Mv_open,     // 7 //
    &Em2e_Mv_fall,     // 8 //
    &Em2e_Mv_gas,      // 9 //
    &Em2e_Mv_catch,    // 10 //
    &Em2e_Mv_0b     // 11 //
}; // per-Routine_1 movement dispatch
static UCHAR no_atck_rnd[8] =
{
    15, // 0 //
    30, // 1 //
    60, // 2 //
    45, // 3 //
    15, // 4 //
    30, // 5 //
    60, // 6 //
    45  // 7 //
}; // random No_atck length; plus 30 it is also used for No_poison after an arm strike
static CODE_PTR Mv_struck00_tbl[3] =
{
    &Em2e_Mv_struck000, // 0 //
    &Em2e_Mv_struck001, // 1 //
    &Em2e_Mv_struck002  // 2 //
}; // per-Routine_2 arm-strike dispatch
static CODE_PTR mv_poison_tbl[4] =
{
    &Em2e_Mv_poison00, // 0 //
    &Em2e_Mv_poison10, // 1 //
    &Em2e_Mv_poison20, // 2 //
    &Em2e_Mv_poison30  // 3 //
}; // per-Routine_2 poison-breath dispatch
static CHAR poison_time_tbl[8] =
{
    30, // 0 //
    15, // 1 //
    0,  // 2 //
    15, // 3 //
    15, // 4 //
    0,  // 5 //
    15, // 6 //
    30  // 7 //
}; // random extra added to the 60-frame poison cooldown
static CODE_PTR mv_neck_tbl[3] =
{
    &Em2e_Mv_neck00, // 0 //
    &Em2e_Mv_neck10, // 1 //
    &Em2e_Mv_neck20  // 2 //
}; // per-Routine_2 neck-grab dispatch
static CODE_PTR mv_fall_tbl[3] =
{
    &Em2e_Mv_fall00, // 0 //
    &Em2e_Mv_fall10, // 1 //
    &Em2e_Mv_fall20  // 2 //
}; // per-Routine_2 fall dispatch
static CODE_PTR move_catch_tbl[3] =
{
    &Em2e_Mv_catch00, // 0 //
    &Em2e_Mv_catch10, // 1 //
    &Em2e_Mv_catch20  // 2 //
}; // per-Routine_2 catch dispatch
static CODE_PTR mv_0b_tbl[2] =
{
    &Em2e_Mv_0b00, // 0 //
    &Em2e_Mv_0b10  // 1 //
}; // per-Routine_2 dispatch for move routine 11
static CODE_PTR em2e_dmg_tbl[19] =
{
    &Em2e_dmg_nml,    // 0 //
    &Em2e_dmg_nml,    // 1 //
    &Em2e_dmg_nml,    // 2 //
    &Em2e_dmg_combo,  // 3 //
    &EM2E_DMG_LIGHT,  // 4 //
    &EM2E_DMG_LIGHT,  // 5 //
    &EM2E_DMG_LIGHT,  // 6 //
    &EM2E_DMG_LIGHT,  // 7 //
    &Em2e_dmg_gnml,   // 8 //
    &Em2e_dmg_fire,   // 9 //
    &Em2e_dmg_H2SO4,  // 10 //
    &Em2e_dmg_nml,    // 11 //
    &Em2e_dmg_nml,    // 12 //
    &Em2e_dmg_spark,  // 13 //
    &Em2e_dmg_combo,  // 14 //
    &Em2e_dmg_fire2,  // 15 //
    &Em2e_dmg_ftl,    // 16 //
    &Em2e_dmg_combo,  // 17 //
    &Em2e_dmg_ftl     // 18 //
}; // per-(Routine_1 - 1) damage-type dispatch
static UCHAR combo_mark_rnd[8] =
{
    11, // 0 //
    10, // 1 //
    14, // 2 //
    20, // 3 //
    0,  // 4 //
    1,  // 5 //
    5,  // 6 //
    21  // 7 //
}; // random body part for combo-hit blood marks
static CODE_PTR em2e_die_tbl[19] =
{
    &Em2e_Die_nml,    // 0 //
    &Em2e_Die_nml,    // 1 //
    &Em2e_Die_nml,    // 2 //
    &Em2e_Die_nml,    // 3 //
    &Em2e_Die_ftl,    // 4 //
    &Em2e_Die_ftl,    // 5 //
    &Em2e_Die_ftl,    // 6 //
    &Em2e_Die_ftl,    // 7 //
    &Em2e_Die_gnml,   // 8 //
    &Em2e_Die_fire,   // 9 //
    &Em2e_Die_H2SO4,  // 10 //
    &Em2e_Die_nml,    // 11 //
    &Em2e_Die_nml,    // 12 //
    &Em2e_Die_spark,  // 13 //
    &Em2e_Die_nml,    // 14 //
    &Em2e_Die_fire,   // 15 //
    &func_801042AC,   // 16 //
    &Em2e_Die_nml,    // 17 //
    &func_801042AC    // 18 //
}; // per-(Routine_1 - 1) death-type dispatch
static CODE_PTR pldmg_tbl[3] =
{
    &Em2e_Pl_dmg00, // 0 //
    &Em2e_Pl_dmg10, // 1 //
    &Em2e_Pl_dmg20  // 2 //
}; // per-Routine_1 damage-to-player dispatch
static CODE_PTR pldie_tbl[3] =
{
    &Em2e_Pl_die00, // 0 //
    &Em2e_Pl_die10, // 1 //
    &Em2e_Pl_die20  // 2 //
}; // per-Routine_1 death-of-player dispatch
static CODE_PTR move_flower_tbl[3] =
{
    &Em2e_Mv_flower00, // 0 //
    &Em2e_Mv_flower10, // 1 //
    &Em2e_Mv_flower20  // 2 //
}; // per-Flower_r0 flower-growth dispatch
static BLOOD_PAL_TBL blood_id_tbl[11] =
{
    { 0,                    ESP_TYPE(1, 0), ESP_TYPE(0, 2), 0x1800 }, // 0 //
    { 0,                    ESP_TYPE(1, 0), ESP_TYPE(0, 2), 0x1000 }, // 1 //
    { BLOOD_ID_ON_PART | 5, ESP_TYPE(4, 0), ESP_TYPE(0, 0), 0x1000 }, // 2 //
    { BLOOD_ID_ON_PART | 5, ESP_TYPE(1, 0), ESP_TYPE(0, 0), 0x1000 }, // 3 //
    { 0,                    ESP_TYPE(5, 0), ESP_TYPE(0, 3), 0x1000 }, // 4 //
    { 0,                    ESP_TYPE(5, 0), ESP_TYPE(0, 0), 0x800  }, // 5 //
    { 0,                    ESP_TYPE(5, 0), ESP_TYPE(0, 3), 0x1800 }, // 6 //
    { BLOOD_ID_ON_PART | 4, ESP_TYPE(7, 0), ESP_TYPE(0, 1), 0xC00  }, // 7 //
    { BLOOD_ID_ON_PART | 4, ESP_TYPE(7, 0), ESP_TYPE(0, 1), 0x1400 }, // 8 //
    { BLOOD_ID_ON_PART | 6, ESP_TYPE(0, 0), ESP_TYPE(0, 0), 0x1000 }, // 9 //
    { BLOOD_ID_ON_PART | 4, ESP_TYPE(4, 1), ESP_TYPE(0, 0), 0x1800 }  // 10 //
}; // per effect type: id (BLOOD_ID_ON_PART = attach to the part), type and pal (added together) and zoom

VOID EM_MAIN(ENEMY_WORK* pEm)
{
    if (!(G.Stop_flg & STOP_ENEMY_MOVE))
    {
        if (EF(pEm)->Hand_req)
        {
            EF(pEm)->Hand_req = 0;
            EF(pEm)->Req_att = 0;
        }

        if (pEm->Damage_cnt & 0x7F)
        {
            pEm->Damage_cnt--;
        }

        if (EF(pEm)->No_fire)
        {
            EF(pEm)->No_fire--;
        }

        Em2e_routine_0[pEm->Routine_0](pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr);

        if (EF(pEm)->Biri_cnt)
        {
            EF(pEm)->Biri_cnt--;
            Set_blood(pEm, fire_rnd_tbl[Rnd() & 0xF], 9);
        }

        if (EF(pEm)->Nomove_flg)
        {
            Oba_ck_em2e(pEm);
        }
        else
        {
            Oba_ck_em(pEm);
        }

        Sca_ck_em(pEm, 0x400);

        Get_workm(pEm);

        if (pEm->Pos_x == pEm->Old_x && pEm->Pos_z == pEm->Old_z)
        {
            EF(pEm)->Stay++;
        }
        else
        {
            EF(pEm)->Stay = 0;
        }
    }
}

static VOID Em2e_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr; // neck part 9, then each of the 26 parts, then part 10 for the shadow
    register EM2E_FREE* pFp; // alias for this overlay's private work area (EF(pEm))
    register EM2E_HAND* handset; // Hand_tbl row for the hand enemy being spawned
    register ENEMY_WORK* pSet; // spawned hand enemy (id 0x2F) work
    register UCHAR i;    // loop index
    register UCHAR* tbl; // cursor into the chosen row of four Hand_set_tbl slots
    register UCHAR act; // random 0-3: the hand with this index gets Act_type 1 (none does if only three spawn and it is 3)
    register SHORT dec; // life reduction for COMMON_FLG_EM_LIFE_DOWN

    *(LONG*)&pEm->Routine_0 = (Type_rno_tbl[pEm->Type & 0xF] << 8) + 1;

    pFp = EF(pEm);

    pEm->Damage_flg = 0;
    pEm->Sce_flg = 0;
    pEm->Down_cnt = 0;
    for (i = 0; i < 12; i++) // clears 48 bytes from the start of this overlay's private work area
    {
        ((ULONG*)EF(pEm))[i] = 0;
    }

    pEm->Spd_x = 0;
    pEm->Spd_y = 0;
    pEm->Spd_z = 0;

    if (G.System_flg & SYS_ALT_DATA_SET)
    {
        if (G.System_flg & SYS_EASY_MODE)
        {
            dec = 20;
            pEm->Life = Em2e_life_easy_flg40[Rnd() & 0xF];
        }
        else
        {
            dec = 50;
            pEm->Life = Em2e_life_flg40[Rnd() & 0xF];
        }
    }
    else
    {
        if (G.System_flg & SYS_EASY_MODE)
        {
            dec = 20;
            pEm->Life = Em2e_life_easy[Rnd() & 0xF];
        }
        else
        {
            dec = 50;
            pEm->Life = Em2e_life[Rnd() & 0xF];
        }
    }
    pEm->Life += Rnd() & 3;
    do
    {
    } while (0); // keeps the life store ahead of the flag check below
    if (Flg_ck(G.SaveData.Common_flg, COMMON_FLG_EM_LIFE_DOWN))
    {
        pEm->Life -= dec;
    }

    pEm->D_life_u = 13;
    pEm->D_life_c = 13;
    pEm->D_life_d = 13;
    pFp->Life_half = pEm->Life >> 1;

    pEm->Be_flg |= (EM_BE_HIT_PART0 | EM_BE_HIT_PART1);

    pEm->pEnemy_ptr = (ULONG*)&G.Player;
    pEm->Neck_flg = 0;
    pEm->Neck_no = 9;

    pP_ptr = &pEm->pSin_parts_ptr[9];
    pP_ptr->Free[0] = 0;
    pP_ptr->Free[1] = 0;
    pP_ptr->Free[2] = 12;
    pP_ptr->Free[3] = 0;
    pP_ptr->Free[4] = 0x200;
    pP_ptr->Free[5] = 0;

    pEm->nOba = 1;
    pEm->Atd[0].Ofs_x = 800;
    pEm->Atd[0].Ofs_y = -1500;
    pEm->Atd[0].Ofs_z = 0;
    pEm->Atd[0].At_w = 700;
    pEm->Atd[0].At_d = 600;
    pEm->Atd[0].At_h = 1500;
    pEm->Atd[0].W = 800;
    pEm->Atd[0].D = 800;
    pEm->Eff_at_r = 800;

    for (i = 0; i < 26; i++)
    {
        pP_ptr = &pEm->pSin_parts_ptr[i];
        pP_ptr->Be_flg |= PARTS_BE_CUT_CK;
    }

    pFp->Twins_flg = Ck_em_id(pEm, &pFp->pTg_em, 0x2E, 1);
    pFp->Stick_cnt = 90;

    tbl = &Hand_set_tbl[(Rnd() & 3) * 4];
    act = Rnd() & 3;

    for (i = 0; i < ((pEm->Type & 0x10) ? 3 : 4); i++)
    {
        handset = &Hand_tbl[*tbl++];
        if ((pSet = Set_enemy_work(0x2F)))
        {
            pSet->Type = handset->No + 1;
            ((EM2F_FREE*)((UCHAR*)pSet->Free + 4))->Att = handset->Att;
            ((EM2F_FREE*)((UCHAR*)pSet->Free + 4))->Set_fx = handset->Fx;
            ((EM2F_FREE*)((UCHAR*)pSet->Free + 4))->Set_fy = handset->Fy;
            ((EM2F_FREE*)((UCHAR*)pSet->Free + 4))->Set_fz = handset->Fz;
            pSet->pEnemy_ptr = (ULONG*)pEm;

            pSet->nFloor = pEm->nFloor; // inherits this enemy's floor
            ((EM2F_FREE*)((UCHAR*)pSet->Free + 4))->Act_type = (act == i);
            ((EM2F_FREE*)((UCHAR*)pSet->Free + 4))->Hand_no = i;
            pFp->Hand_rest |= 1 << i;
            Kage_work_set(&pSet->pKage_work, 0, 0x320190, 0, (VECTOR*)&pSet->Pos_x);
        }
    }

    pEm->Type &= 0xFF0F;
    if (pEm->Id == 0x2E)
    {
        G.pPldamage_Em[30] = PLDAMEGE_EM;
        G.pPldie_Em[30] = PLDIE_EM;
    }
    else
    {
        G.pPldamage_Em[41] = PLDAMEGE_EM;
        G.pPldie_Em[41] = PLDIE_EM;
    }

    switch (pEm->Type)
    {
    case (EM_TYPE_SCE_FLG | 0x2004):
    case (EM_TYPE_SCE_FLG | 0x2005):
        SET_MOVE(pEm, 12, 90, 0);
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x40));
        pEm->Be_flg |= (SC_AT | KAGE_MASK);
        pEm->Damage_cnt |= 0x80;

        pP_ptr = &pEm->pSin_parts_ptr[10];
        Kage_work_set(&pEm->pKage_work, 0xFE0C, 0x3840708, 0, (VECTOR*)pP_ptr->Workm.t);

        break;

    case 6:
        pEm->Be_flg &= ~(EM_BE_HIT_PART1 | EM_BE_HIT_PART2);

        Kage_work_set(&pEm->pKage_work, 0xFD440000, 0x7080384, 0, (VECTOR*)&pEm->Pos_x);

        pEm->Atd[0].Ofs_x = 100;
        pEm->Atd[0].Ofs_z = -300;
        pEm->Atd[0].At_w = 1000;
        pEm->Atd[0].At_d = 500;
        break;

    default:
        SET_MOVE(pEm, 0, 0, 0);
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x40));

        pP_ptr = &pEm->pSin_parts_ptr[10];
        Kage_work_set(&pEm->pKage_work, 0xFE70, 0x3E80898, 0, (VECTOR*)pP_ptr->Workm.t);
    }

    pEm->Be_flg |= EM_BE_EFF_CLUT_HI;
}

static VOID Em2e_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register EM2E_FREE* pFp; // alias for this overlay's private work area (EF(pEm))

    pFp = EF(pEm);

    if (pFp->No_atck)
    {
        pFp->No_atck--;
    }

    if (pFp->No_catch)
    {
        pFp->No_catch--;
    }

    if (pFp->No_poison)
    {
        pFp->No_poison--;
    }

    if (pFp->No_atck2[0])
    {
        pFp->No_atck2[0]--;
    }

    if (pFp->No_atck2[1])
    {
        pFp->No_atck2[1]--;
    }

    if (pFp->No_rev)
    {
        pFp->No_rev--;
    }

    Get_target_pl(pEm);

    em2e_move_tbl[pEm->Routine_1](pEm, Kan, Seq);
    Hand_atck_ck(pEm);
    Em2e_Move_flower(pEm);

    Rot_neck_em(pEm, pEm->Cdir_y + (EF(pEm)->Rev_flg << 11));
    Set_flower(pEm);

    EF(pEm)->Rno1_stk = pEm->Routine_1;
    EF(pEm)->Rno2_stk = pEm->Routine_2;
    EF(pEm)->Rno3_stk = pEm->Routine_3;

    if (pFp->Twins_flg)
    {
        if (pFp->pTg_em->Life < 0)
        {
            pFp->Twins_flg = 0;
        }
    }

    if ((G.Room_enemy_flg & 0x20) && G.Player.Life > 0)
    {
        G.Room_enemy_flg &= 0xFFDF;
    }
}

static VOID Em2e_Mv_taiki(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PLAYER_WORK*pTg; // current target: the sub-player or the main player

    pTg = (EF(pEm)->Target_pl) ? (PLAYER_WORK*)G.pEnemy[1] : &G.Player;

    switch (pEm->Routine_2)
    {
    case 0:

        if (pEm->Type == (EM_TYPE_SCE_FLG | 0x2002))
        {
            if (!pEm->Sce_free0)
            {
                return;
            }

            pEm->Type &= 0xFFF;
        }

        pEm->Routine_2 = 1;
        SET_MOVE(pEm, EF(pEm)->Rev_flg * 13, 0, 63);
        pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW;
        EF(pEm)->Hand_req = 1;
        EF(pEm)->Req_att = 3;
        G.Room_enemy_flg &= 0xFFBF;

        EF(pEm)->Nomove_flg = 1;

    case 1:

        if (((EF(pEm)->Target_pl) ? (pEm->L_spl & 0x3FFFFFFF) : pEm->L_pl) < 10000 && pTg->Life >= 0)
        {
            pEm->Routine_2 = 2;
            pEm->Timer0 = 30;
            pEm->Neck_flg &= ~NECK_FLG_LOCK_BODY_YAW;
            EF(pEm)->Hand_req = 3;
            EF(pEm)->Req_att = 3;
        }
        break;

    case 2:

        if (!--pEm->Timer0)
        {
            pEm->Routine_1 = 1;
            *(SHORT*)&pEm->Routine_2 = 0;
            EF(pEm)->Stay = 0;
        }
    }

    Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x40));

    Head_open_ck(pEm);

    Fire_die_ck(pEm);
}

static VOID Fire_die_ck(ENEMY_WORK* pEm)
{
    if (EF(pEm)->Die_cnt == 0x8000 && G.Player.Life >= 0)
    {
        if (!EF(pEm)->Sick_flg)
        {
            *(LONG*)&pEm->Routine_0 = (ITEM_10 << 8) | 3;
        }
        else
        {
            *(LONG*)&pEm->Routine_0 = 7;
        }
    }
}

static VOID Em2e_Mv_walk(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PLAYER_WORK*pTg; // current target: the sub-player or the main player
    register EM2E_FREE* pFp; // alias for this overlay's private work area (EF(pEm))
    register SHORT rot; // goto00 turn result

    pTg = (EF(pEm)->Target_pl) ? (PLAYER_WORK*)G.pEnemy[1] : &G.Player;

    pFp = EF(pEm);

    switch (pEm->Routine_2)
    {
    case 0:

        if (pEm->Type == (EM_TYPE_SCE_FLG | 0x2002))
        {
            if (!pEm->Sce_free0)
            {
                return;
            }

            pEm->Type &= 0xFFF;
        }

        pEm->Routine_2 = 1;
        SET_MOVE(pEm, EF(pEm)->Rev_flg * 13 + 1, 0, 63);
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x40));
        pEm->Neck_flg &= ~NECK_FLG_LOCK_BODY_YAW;

        pFp->Hand_req = 3;
        pFp->Req_att = 3;
        G.Room_enemy_flg &= 0xFFBF;
        pEm->Be_flg &= ~EM_BE_FALLING;

        pFp->Nomove_flg = 0;
        EF(pEm)->Stay = 0;
        break;

    case 1:
        Root_ck(pEm, &pTg->Pos_x, 0, 0);
        rot = Em2e_goto00_ck(pEm, pEm->Dest_x, pEm->Dest_z, 6);
        pEm->Cdir_y += rot;
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x40));
        Add_speedXZ(pEm, 0);
        if (!pFp->Stick_cnt)
        {
            pEm->Routine_2 = 2;
        }

        if (pFp->Stay > 120)
        {
            pEm->Routine_1 = 3;

            *(SHORT*)&pEm->Routine_2 = 0;
        }
        break;

    case 2:
        pEm->Routine_2 = 3;
        pEm->Timer0 = 90;

    case 3:
        Root_ck(pEm, &pTg->Pos_x, 0, 0);
        rot = Em2e_goto00_ck(pEm, pEm->Dest_x, pEm->Dest_z, 6);
        pEm->Cdir_y += rot;

        pFp->No_atck = 0;
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x40));
        if (!--pEm->Timer0)
        {
            pEm->Routine_2 = 1;
            EF(pEm)->Stay = 0;
        }
    }

    Mv_walk00(pEm);
}

static VOID Mv_walk00(ENEMY_WORK* pEm)
{
    register PLAYER_WORK*pTg; // current target: the sub-player or the main player
    register LONG dist; // distance to the current target
    register SHORT rot; // goto00's sign-extended turn result

    pTg = (EF(pEm)->Target_pl) ? (PLAYER_WORK*)G.pEnemy[1] : &G.Player;
    dist = (EF(pEm)->Target_pl) ? (pEm->L_spl & 0x3FFFFFFF) : pEm->L_pl;

    Em_seq_sound(pEm);

    pEm->Cdir_y += (EF(pEm)->Rev_flg << 11) + 0x800;
    rot = Goto00_ck(pEm, pTg->Pos_x, pTg->Pos_z, 0x200);
    pEm->Cdir_y -= (EF(pEm)->Rev_flg << 11) + 0x800;
    if (dist < 3000 && !rot && !EF(pEm)->No_rev)
    {
        pEm->Routine_1 = 2;
        *(SHORT*)&pEm->Routine_2 = 0;
    }

    if (pTg->Life < 0)
    {
        pEm->Routine_1 = 0;
        *(SHORT*)&pEm->Routine_2 = 0;
    }

    Em2e_atck_ck(pEm);

    Head_open_ck(pEm);

    Fire_die_ck(pEm);
}

static VOID Em2e_atck_ck(ENEMY_WORK* pEm)
{
    register PLAYER_WORK*pTg; // current target: the sub-player or the main player
    register PARTS_W* pP_ptr; // neck part, source of the neck yaw
    register EM2E_FREE* pFp; // alias for this overlay's private work area (EF(pEm))
    register SHORT neck; // neck part yaw (Cdir_y)
    register SHORT sa; // turn result toward the target (0 when facing it)
    register SHORT sb; // +-1 turn step from part 11 toward the player (0 within 1), tells which side the player is on
    register LONG dist; // distance to the current target
    LONG range; // distance from part 11 to the player, written by Parts_to_pl
    register EM2E_FREE* pTfp; // the twin's private work area

    pTg = (EF(pEm)->Target_pl) ? (PLAYER_WORK*)G.pEnemy[1] : &G.Player;
    pFp = EF(pEm);
    dist = (EF(pEm)->Target_pl) ? (pEm->L_spl & 0x3FFFFFFF) : pEm->L_pl;

    if (pTg->Life < 0)
    {
        return;
    }

    if (G.Room_enemy_flg & 0x80)
    {
        pFp->No_catch = 30;
        pFp->No_atck = 30;

        pFp->No_catch = 30;
        return;
    }

    pP_ptr = &pEm->pSin_parts_ptr[pEm->Neck_no];
    neck = pP_ptr->Cdir_y;

    if (!pFp->Target_pl && (G.Room_enemy_flg & 0x20) && !(EF(pEm)->Die_cnt & 0x8000) && !pFp->Rev_flg)
    {
        sa = Goto00_ck(pEm, pTg->Pos_x, pTg->Pos_z, (EF(pEm)->Rev_flg << 11) | 0x100);
        if (dist <= 2700 && !sa && !pTg->Life)
        {
            pEm->Routine_1 = 6;
            *(SHORT*)&pEm->Routine_2 = 0;
            pTg->Life = -1;
            pEm->Damage_cnt |= 0x80;
            pTg->Damage_cnt |= 0x80;
        }
        return;
    }

    if (pFp->Twins_flg)
    {
        pTfp = EF(pFp->pTg_em);
        if (!pTfp->Rev_flg && (G.Room_enemy_flg & 0x20))
        {
            return;
        }
    }

    if (!pFp->No_catch)
    {
        sb = Parts_to_pl(pEm, 11, 1, &range);
        sa = Parts_to_pl(pEm, 11, 0x200, &range);

        if (range <= 1500 && !sa)
        {
            if ((0x800 - neck) * sb >= 0)
            {
                if (!(EF(pEm)->Die_cnt & 0x8000) && !pFp->Target_pl && !(pTg->Damage_cnt & 0x80))
                {
                    pEm->Routine_1 = 10;
                    *(SHORT*)&pEm->Routine_2 = 0;
                    G.Room_enemy_flg |= 0x80;
                    pEm->Damage_cnt |= 0x80;
                    pTg->Damage_cnt |= 0x80;
                    Pad_vib_set0(3, 0);
                    Pad_vib_set1(6, 0x96, 0);
                    return;
                }
            }
        }
    }

    pEm->Cdir_y += neck;
    sa = Em2e_goto00_ck(pEm, pTg->Pos_x, pTg->Pos_z, 0x100);
    pEm->Cdir_y -= neck;
    if (dist <= 4000 && !sa && !pFp->No_atck && !(G.Room_enemy_flg & 0x40))
    {
        if (pTg->Routine_0 == 1 && pTg->Routine_1 != 2)
        {
            pEm->Routine_1 = 4;

            *(SHORT*)&pEm->Routine_2 = 0;
            return;
        }
    }

    pEm->Cdir_y += neck;
    sa = Em2e_goto00_ck(pEm, pTg->Pos_x, pTg->Pos_z, 0x100);
    pEm->Cdir_y -= neck;
    if (dist >= 4000 && dist <= 9000 && !sa && !pFp->No_poison && !(EF(pEm)->Die_cnt & 0x8000))
    {
        pEm->Routine_1 = 5;
        *(SHORT*)&pEm->Routine_2 = 0;
        pFp->Poison_type = 0;
    }
}

static VOID Em2e_Mv_reverse(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!pEm->Routine_2)
    {
        Em2e_Mv_rev00(pEm, Kan, Seq);
    }
    else
    {
        Em2e_Mv_rev10(pEm, Kan, Seq);
    }
}

static VOID Em2e_Mv_rev00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!pEm->Routine_3)
    {
        pEm->Routine_3 = 1;
        pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW;
        SET_MOVE(pEm, EF(pEm)->Rev_flg * 13 + 7, 0, 63);
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x40));

        G.Room_enemy_flg &= 0xFFBF;
        pEm->Be_flg &= ~EM_BE_FALLING;
        EF(pEm)->Nomove_flg = 1;
    }
    else
    {
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x40)))
        {
            Mv_rev00_0(pEm);
            return;
        }
        Add_speedXZ(pEm, 0);
    }

    pEm->Atd[0].Ofs_x -= pEm->Spd_x;
}

static VOID Mv_rev00_0(ENEMY_WORK* pEm)
{
    register PLAYER_WORK*pTg; // current target: the sub-player or the main player
    register EM2E_FREE* pFp; // alias for this overlay's private work area (EF(pEm))

    pTg = (EF(pEm)->Target_pl) ? (PLAYER_WORK*)G.pEnemy[1] : &G.Player;
    pFp = EF(pEm);

    EF(pEm)->Rev_flg ^= 1;
    pEm->Atd[0].Ofs_x = (!EF(pEm)->Rev_flg) ? 800 : -800;

    EF(pEm)->No_rev = 60;
    pEm->Routine_1 = 1;
    *(SHORT*)&pEm->Routine_2 = 0;
    pEm->Neck_flg &= ~NECK_FLG_LOCK_BODY_YAW;
    Head_open_ck(pEm);

    if (*(USHORT*)&pTg->Routine_0 == 0x201 && ((0xBD0 >> (Rnd() & 0xF)) & 1))
    {
        pEm->Routine_1 = 5;
        EF(pEm)->Poison_type = 1;
    }

    pFp->No_poison = 0;
    pFp->No_atck = 0;
    pFp->No_catch = 0;
}

static VOID Em2e_Mv_rev10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!pEm->Routine_3)
    {
        pEm->Routine_3 = 1;
        pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW;

        G.Room_enemy_flg &= 0xFFBF;
        SET_MOVE(pEm, EF(pEm)->Rev_flg * 13 + 5, 0, 0);
    }

    pEm->Atd[0].Ofs_x += (EF(pEm)->Rev_flg) ? 43 : -43;

    if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x40)))
    {
        EF(pEm)->No_atck = no_atck_rnd[Rnd() & 7];
        Mv_rev00_0(pEm);
    }
}

static VOID Em2e_Mv_turn(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PLAYER_WORK*pTg; // current target: the sub-player or the main player

    pTg = (EF(pEm)->Target_pl) ? (PLAYER_WORK*)G.pEnemy[1] : &G.Player;

    if (!pEm->Routine_2)
    {
        pEm->Routine_2 = 1;
        pEm->Timer0 = -Em2e_goto00_ck(pEm, pTg->Pos_x, pTg->Pos_z, 1);
        if (!pEm->Timer0)
        {
            pEm->Timer0 = (Rnd() & 1) ? 1 : -1;
        }
        pEm->Timer0 *= 6;
        pEm->Timer1 = 0x400;
    }

    pEm->Cdir_y += pEm->Timer0;
    pEm->Timer1 -= 6;
    Spd_get(pEm, Kan, Seq, JOINT_FWD);
    Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x40));

    if (pEm->Timer1 < 0)
    {
        pEm->Routine_1 = 1;
        *(SHORT*)&pEm->Routine_2 = 0;
    }

    Mv_walk00(pEm);
}

static VOID Em2e_Mv_struck(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Mv_struck00_tbl[pEm->Routine_2](pEm, Kan, Seq);

    Fire_die_ck(pEm);
}

static VOID Em2e_Mv_struck000(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    pEm->Routine_2 = 1;

    SET_MOVE(pEm, EF(pEm)->Rev_flg * 13 + 2, 0, 63);
    pEm->Neck_flg &= ~NECK_FLG_LOCK_BODY_YAW;
    EF(pEm)->Dmg_point = 15;
    Spd_get(pEm, Kan, Seq, JOINT_FWD);
    Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x40));
    pEm->Spd_x = pEm->Spd_z = 0;

    G.Room_enemy_flg |= 0x40;

    pEm->Timer2 = 0;
    EF(pEm)->Stick_cnt = 90;

    EF(pEm)->Nomove_flg = 0;
}

static VOID Em2e_Mv_struck001(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PLAYER_WORK*pTg; // current target: the sub-player or the main player
    register SHORT eos; // Joint_move end-of-sequence flag
    register LONG chr_type; // event bits of the current sequence step

    pTg = (EF(pEm)->Target_pl) ? (PLAYER_WORK*)G.pEnemy[1] : &G.Player;

    Goto00_ck(pEm, pTg->Pos_x, pTg->Pos_z, 0x40);
    Em2e_goto00_ck(pEm, pTg->Pos_x, pTg->Pos_z, 0x300);

    Spd_get(pEm, Kan, Seq, JOINT_FWD);
    eos = Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x40));
    Add_speedXZ(pEm, 0);
    pEm->Atd[0].Ofs_x -= pEm->Spd_x;
    chr_type = *pEm->pNow_seq;

    Em_seq_sound(pEm);

    if ((chr_type & 0x10000) && !*(SCHAR*)&pEm->Timer2)
    {
        pEm->Timer2 = Arm_hit_ck(pEm);
    }

    if (chr_type & 0x20000)
    {
        G.Room_enemy_flg &= 0xFFBF;
        EF(pEm)->No_atck2[0]++;
        EF(pEm)->No_atck2[1]++;
        if (Ck_schit_parts(pEm, 0x11, 0x28) || Ck_schit_parts(pEm, 0x17, 0x28))
        {
            *(SHORT*)&pEm->Routine_2 = 2;
        }
    }

    if (eos)
    {
        Mv_struck001_0(pEm);
    }
}

static VOID Mv_struck001_0(ENEMY_WORK* pEm)
{
    EF(pEm)->No_atck = no_atck_rnd[Rnd() & 7];
    EF(pEm)->No_poison = no_atck_rnd[Rnd() & 7] + 30;
    EF(pEm)->No_catch = (*(SCHAR*)&pEm->Timer2) ? 15 : 0;

    pEm->Atd[0].Ofs_x = (!EF(pEm)->Rev_flg) ? 800 : -800;
    pEm->Routine_1 = 1;
    *(SHORT*)&pEm->Routine_2 = 0;
    Head_open_ck(pEm);
}

static VOID Em2e_Mv_struck002(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!pEm->Routine_3)
    {
        pEm->Routine_3 = 1;
        SET_MOVE(pEm, EF(pEm)->Rev_flg * 13 + 6, 0, 63);
    }
    Spd_get(pEm, Kan, Seq, JOINT_FWD);
    if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x40)))
    {
        Mv_struck001_0(pEm);
    }

    Add_speedXZ(pEm, 0);
    if ((*pEm->pNow_seq & 0x10000) && !*(SCHAR*)&pEm->Timer2)
    {
        pEm->Timer2 = Arm_hit_ck(pEm);
    }
}

static VOID Em2e_Mv_poison(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    mv_poison_tbl[pEm->Routine_2](pEm, Kan, Seq);
}

static VOID Em2e_Mv_poison00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register EM2E_FREE* pFp; // alias for this overlay's private work area (EF(pEm))

    pFp = EF(pEm);

    pFp->Em_next = pFp->Poison_type + ((pEm->Id == 0x2E) ? 0 : ESP_TYPE(0, 1));

    pFp->Stick_cnt = 90;

    pEm->Be_flg &= ~EM_BE_FALLING;
    pFp->Nomove_flg = 0;

    SET_MOVE(pEm, EF(pEm)->Rev_flg * 13, 0, 63);
    *(SHORT*)&pEm->Routine_2 = 1;
    if (!pFp->Flower_flg)
    {
        *(SHORT*)&pEm->Routine_2 = 2;
        pFp->Flower_r0 = 1;
        pFp->Flower_r1 = 0;
        pFp->Flower_free = 0x20;
    }
}

static VOID Em2e_Mv_poison10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr; // neck part, then part 11 the poison cloud spawns from
    register LONG chr_type; // event bits of the current sequence step
    SVECTOR sv; // zero offset for the poison-cloud effect
    register LONG dir; // direction passed to the poison-cloud effect

    Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x40));
    chr_type = *pEm->pNow_seq;
    if (!pEm->Routine_3)
    {
        if (chr_type & 0x10000)
        {
            pEm->Routine_3 = 1;
            pP_ptr = &pEm->pSin_parts_ptr[pEm->Neck_no];
            dir = pEm->Cdir_y + pP_ptr->Cdir_y + (EF(pEm)->Rev_flg << 11);
            pP_ptr = &pEm->pSin_parts_ptr[11];
            sv.vx = sv.vy = sv.vz = 0;
            Esp_call(ESP_BIT(0x1D, EF(pEm)->Em_next, 0xC00), dir, &pP_ptr->Workm, &sv);
            Snd_se_enem(3, pEm);
        }
    }
    else
    {
        if (chr_type & 0x20000)
        {
            Em2e_Mv_poison30(pEm, Kan, Seq);
        }
    }
}

static VOID Em2e_Mv_poison20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register EM2E_FREE* pFp; // alias for this overlay's private work area (EF(pEm))
    SVECTOR sv; // zero offset for the poison-cloud effect
    register PARTS_W* pP_ptr; // the flower part the poison cloud is spawned from
    register SHORT dir; // direction passed to the poison-cloud effect

    pFp = EF(pEm);

    switch (pEm->Routine_3)
    {
    case 0:
        if (!EF(pEm)->Flower_r1)
        {
            break;
        }

    case 1:

        pEm->Routine_3 = 2;
        pFp->Flower_r0 = 2;
        pFp->Flower_r1 = 0;
        pFp->Flower_free = 0x20;
        pP_ptr = &pEm->pSin_parts_ptr[11];
        dir = pEm->Cdir_y + pEm->pSin_parts_ptr[9].Cdir_y + (EF(pEm)->Rev_flg << 11);

        sv.vx = sv.vy = sv.vz = 0;
        Esp_call(ESP_BIT(0x1D, EF(pEm)->Em_next, 0xC00), dir, &pP_ptr->Workm, &sv);
        Snd_se_enem(3, pEm);
        break;

    case 2:

        if (EF(pEm)->Flower_r1)
        {
            Em2e_Mv_poison30(pEm, Kan, Seq);
        }
        break;
    }

    Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x40));
}

static VOID Em2e_Mv_poison30(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    EF(pEm)->No_poison = poison_time_tbl[Rnd() & 7] + 60;
    pEm->Routine_1 = 1;
    *(SHORT*)&pEm->Routine_2 = 0;
    pEm->Spd_x = pEm->Spd_z = 0;
}

static VOID Em2e_Mv_neck(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    mv_neck_tbl[pEm->Routine_2](pEm, Kan, Seq);

    EF(pEm)->No_atck2[0] = 1;
    EF(pEm)->No_atck2[1] = 1;
}

static VOID Em2e_Mv_neck00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PLAYER_WORK*pPl; // local alias for the main player work (G.Player)
    register SHORT d2; // progress bits: 1 = player turned to face the enemy, 2 = player pulled within 1500; 3 = both done
    register SHORT rot; // turn result from Goto00_ck, nonzero while the player is still turning
    register SHORT dir; // direction from the player to the enemy, used to pull the player in

    pPl = &G.Player;
    d2 = 0;

    if (!pEm->Routine_3)
    {
        pEm->Routine_3 = 1;
        EF(pEm)->Hand_req = 5;
        EF(pEm)->Req_att = 3;
        pEm->Be_flg |= EM_BE_DYING;
        pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW;
        SET_MOVE(pEm, EF(pEm)->Rev_flg * 13, 0, 63);
        G.Room_enemy_flg |= 0x40;
        pEm->Be_flg &= ~EM_BE_FALLING;

        G.Player.pEnemy_ptr = (ULONG*)pEm;
        *(LONG*)&G.Player.Routine_0 = 6;
        G.Player.pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
        G.Player.pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
        G.Player.Damage_cnt |= 0x80;
        pPl->Be_flg |= (EM_BE_DYING | EM_BE_OBJ_INTERACT);

        G.Player.Spd_x = 100;
        G.Player.Spd_z = 0;

        Snd_se_enem(12, pEm);
    }

    Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x40));

    if ((rot = Goto00_ck(pPl, pEm->Pos_x, pEm->Pos_z, 0x100)))
    {
        G.Player.Cdir_y += rot;
    }
    else
    {
        d2 = 1;
    }

    if (pEm->L_pl > 1500)
    {
        dir = Direction_ck(pPl->Pos_x, pPl->Pos_z, pEm->Pos_x, pEm->Pos_z);
        Add_speedXZ(pPl, dir - pPl->Cdir_y);
    }
    else
    {
        d2 |= 2;
    }

    if (d2 == 3)
    {
        *(SHORT*)&pEm->Routine_2 = 1;
        EF(pEm)->Req_att = 0xFF;
    }
}

static VOID Em2e_Mv_neck10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_3)
    {
    case 0:
        pEm->Routine_3 = 1;

        SET_MOVE(pEm, 8, 0, 63);
        EF(pEm)->Flower_flg = 0;
        pEm->Cdir_y += EF(pEm)->Rev_flg << 11;

        Set_base_pos(&G.Player, Kan, Seq, JOINT_FWD);
        G.Player.Cdir_y = pEm->Cdir_y + 0x800;
        G.Player.Routine_1 = 1;
        G.Player.Routine_2 = 0;
        G.Player.Routine_3 = 0;

        G.System_flg |= SYS_DIE_BLOOD;
        G.System_flg |= SYS_GAME_OVER;
        Pad_vib_set0(3, 0);
        Pad_vib_set0(4, 8);
        Pad_vib_set0(3, 0x14);
        Pad_vib_set1(0x14, 0xC8, 0);
        Pad_vib_fade_set(0x1E, 0xC8, 0x32, 0x14);

    case 1:
        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x40)))
        {
            pEm->Routine_3 = 2;
            SET_MOVE(pEm, 9, 0, 63);
        }
        break;

    case 2:

        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x40)))
        {
            *(SHORT*)&pEm->Routine_2 = 2;
        }
    }
}

static VOID Em2e_Mv_neck20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PLAYER_WORK*pPl; // local alias for the main player work (G.Player)
    register PARTS_W* pP_ptr; // player part whose Be_flg bit 0 is cleared
    register ULONG chr_type; // event bits of the current sequence step
    register ULONG i;    // loop index

    pPl = &G.Player;

    switch (pEm->Routine_3)
    {
    case 0:
        pEm->Routine_3 = 1;
        SET_MOVE(pEm, 10, 0, 63);
        Pad_vib_set1(0x14, 0x78, 0);
        Pad_vib_fade_set(0x1E, 0x78, 0x28, 0x14);

    case 1:

        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x40)))
        {
            pEm->Routine_3 = 2;
            SET_MOVE(pEm, 0, 0, 63);
        }

        chr_type = *pEm->pNow_seq;
        if (chr_type & 0x10000)
        {
            Pad_vib_set0(0x1E, 0);
            Pad_vib_set1(3, 0xC8, 5);
            Pad_vib_set1(3, 0xC8, 0xF);
            Pad_vib_set1(8, 0xC8, 0x19);
            Pad_vib_fade_set(0x3C, 0xC8, 0, 0x21);
            pP_ptr = &pPl->pSin_parts_ptr[8];
            pP_ptr->Be_flg &= 0xFFFFFFFE;
            if (pPl->Id & 1)
            {
                for (i = 15; i < 19; i++)
                {
                    pP_ptr = &pPl->pSin_parts_ptr[i];
                    pP_ptr->Be_flg &= 0xFFFFFFFE;
                }
            }
            Snd_se_enem(7, pEm);
            Set_blood((ENEMY_WORK*)pPl, 8, 8);
        }

        if (chr_type & 0x20000)
        {
            Set_blood(pEm, Rnd() % 3 + 11, 4);
            if (!(Rnd() & 3))
            {
                Set_blood(pEm, Rnd() % 3 + 11, 5);
            }
        }

        if (chr_type & 0x40000)
        {
            Set_blood((ENEMY_WORK*)pPl, 8, 8);
        }

        break;

    case 2:

        EF(pEm)->Flower_flg = 1;
        EF(pEm)->Flower_rate = 0x100;
        if (!(Rnd() & 0xF))
        {
            Set_blood(pEm, Rnd() % 3 + 11, 4);
        }

        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x40));
    }
}

static VOID Em2e_Mv_open(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!pEm->Routine_2)
    {
        pEm->Routine_2 = 1;
        SET_MOVE(pEm, EF(pEm)->Rev_flg * 13, 0, 63);
        pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW;

        EF(pEm)->Flower_r0 = 1;
        EF(pEm)->Flower_r1 = 0;
        EF(pEm)->Flower_free = 8;

        G.Room_enemy_flg &= 0xFFBF;

        EF(pEm)->Nomove_flg = 0;
    }
    else
    {
        if (!(Rnd() & 7))
        {
            Set_blood(pEm, Rnd() % 3 + 11, 4);
        }

        if (EF(pEm)->Flower_r1)
        {
            *(LONG*)&pEm->Routine_0 = 0x101;
            pEm->Damage_cnt &= 0x7F;
        }
    }

    Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x40));
}

static VOID Em2e_Mv_fall(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    mv_fall_tbl[pEm->Routine_2](pEm, Kan, Seq);

    EF(pEm)->No_atck2[0] = 1;
    EF(pEm)->No_atck2[1] = 1;
}

static VOID Em2e_Mv_fall00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PLAYER_WORK*pTg; // current target: the sub-player or the main player

    pTg = (EF(pEm)->Target_pl) ? (PLAYER_WORK*)G.pEnemy[1] : &G.Player;

    pEm->Neck_flg = NECK_FLG_DISABLE;
    pEm->Neck_no = 0;

    if (pEm->Type == (EM_TYPE_SCE_FLG | 0x2005))
    {
        if (pEm->Sce_free0)
        {
            *(SHORT*)&pEm->Routine_2 = 1;
        }
    }
    else
    {
        if (((EF(pEm)->Target_pl) ? (pEm->L_spl & 0x3FFFFFFF) : pEm->L_pl) < 4000 && pTg->Life >= 0)
        {
            *(SHORT*)&pEm->Routine_2 = 1;
        }
    }

    pEm->Cdir_y = Direction_ck(pEm->Pos_x, pEm->Pos_z, pTg->Pos_x, pTg->Pos_z);

    EF(pEm)->Hand_req = 8;
    EF(pEm)->Req_att = 3;
}

static VOID Em2e_Mv_fall10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!pEm->Routine_3)
    {
        pEm->Routine_3 = 1;
        pEm->Spd_y = 0xF0;
        pEm->Be_flg &= ~KAGE_MASK;
        pEm->Be_flg |= EM_BE_FALLING;
        EF(pEm)->Nomove_flg = 0;
    }

    pEm->Spd_y += 0x50;
    if (pEm->Spd_y > 0x280)
    {
        pEm->Spd_y = 0x280;
    }

    Add_speedXYZ(pEm, 0, 0);

    if (pEm->Pos_y >= pEm->Ground)
    {
        *(SHORT*)&pEm->Routine_2 = 2;
        pEm->Be_flg &= ~SC_AT;
        pEm->Type &= 0xFFF;
        pEm->Pos_y = pEm->Ground;
        Snd_se_enem(10, pEm);
    }
}

static VOID Em2e_Mv_fall20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_3)
    {
    case 0:

        pEm->Routine_3 = 1;
        pEm->Timer0 = 15;
        pEm->Neck_no = 9;
        pEm->Neck_flg &= ~NECK_FLG_DISABLE;

    case 1:

        if (!Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x40)))
        {
            if (!Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x40)))
            {
                break;
            }
        }

        pEm->Routine_3 = 2;
        SET_MOVE(pEm, 12, 0, 0);
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_REV, 0x40));
        EF(pEm)->Hand_req = 0x44;
        EF(pEm)->Req_att = 3;
        break;

    case 2:

        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_REV, 0x40));
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_REV, 0x40));
        if (*pEm->pNow_seq & 0x20000)
        {
            pEm->Routine_1 = 1;
            *(SHORT*)&pEm->Routine_2 = 0;
            pEm->Damage_cnt &= 0x7F;
        }
    }
}

static VOID Em2e_Mv_gas(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register EM2E_FREE* pFp; // alias for this overlay's private work area (EF(pEm))

    pFp = EF(pEm);

    switch (pEm->Routine_2)
    { case 0: // must stay on this source line: the assembler mis-relocates a debug line record if moved to its own line

        pEm->Routine_2 = 1;
        pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW;
        pEm->Be_flg |= (EM_BE_FALLING | EM_BE_JOINT_EXTRA);
        SET_MOVE(pEm, EF(pEm)->Rev_flg * 13 + 12, 118, 0);
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));

        EF(pEm)->Hand_req = 9;
        EF(pEm)->Req_att = 3;

        EF(pEm)->Flower_flg = 1;
        EF(pEm)->Flower_rate = 0x60;

        EF(pEm)->Sick_flg = 1;
        pEm->Size = 0x1000;
        break;

    case 1:

        pEm->Size += 4;
        if (pEm->Size > 0x1100)
        {
            pEm->Routine_2 = 2;

            pEm->Size = 0x1100;
        }
        break;

    case 2:
        pEm->Size -= 4;
        if (pEm->Size <= 0x1000)
        {
            pEm->Routine_2 = 1;
            pEm->Size = 0x1000;
        }
    }

    pFp->No_atck2[0] = 1;
    pFp->No_atck2[1] = 1;

    Fire_die_ck(pEm);
}

static VOID Em2e_Mv_catch(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    move_catch_tbl[pEm->Routine_2](pEm, Kan, Seq);

    EF(pEm)->No_atck2[0] = 1;
    EF(pEm)->No_atck2[1] = 1;
}

static VOID Em2e_Mv_catch00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PLAYER_WORK*pPl; // local alias for the main player work (G.Player)
    register SHORT rot; // goto00's sign-extended turn result

    pPl = &G.Player;

    if (!pEm->Routine_3)
    {
        pEm->Routine_3 = 1;

        SET_MOVE(pEm, EF(pEm)->Rev_flg * 13 + 8, 0, 63);
        EF(pEm)->Em_next = EF(pEm)->Flower_flg;
        EF(pEm)->Flower_flg = 0;
        pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW;

        EF(pEm)->Nomove_flg = 1;

        pEm->Timer0 = 30;
        pEm->Timer1 = 45;
        EF(pEm)->Catch_cnt = 0x83;
        EF(pEm)->Hand_req = 5;
        EF(pEm)->Req_att = 3;
        EF(pEm)->Stick_cnt = 90;

        G.Player.pEnemy_ptr = (ULONG*)pEm;
        *(LONG*)&G.Player.Routine_0 = 5;
        G.Player.pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
        G.Player.pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
        G.Player.Damage_cnt |= 0x80;
        pPl->Be_flg |= (EM_BE_DYING | EM_BE_OBJ_INTERACT);

        Set_base_pos(pPl, Kan, Seq, JOINT_FWD);

        Snd_se_enem(13, pEm);
    }
    if ((rot = Goto00_ck(pPl, pEm->Pos_x, pEm->Pos_z, 0x100)))
    {
        G.Player.Cdir_y += rot;
    }

    if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x40)))
    {
        *(SHORT*)&pEm->Routine_2 = 1;
        G.Player.Cdir_y = pEm->Cdir_y + ((EF(pEm)->Rev_flg ^ 1) << 11);
    }
}

static VOID Em2e_Mv_catch10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PLAYER_WORK*pPl; // local alias for the main player work (G.Player)
    register ULONG d0; // Pl_life_down result: 0 = hurt, 1 = left at 0 life (sets Room_enemy_flg 0x20), 2 = killed
    SVECTOR sv; // offset of the bite effect from part 11
    register PARTS_W* pP_ptr; // part 11, which the bite effect is spawned from

    pPl = &G.Player;

    switch (pEm->Routine_3)
    {
    case 0:

        pEm->Routine_3 = 1;
        SET_MOVE(pEm, EF(pEm)->Rev_flg * 13 + 9, 0, 63);
        EF(pEm)->Hand_req = 3;
        EF(pEm)->Req_att = 3;

    case 1:

        if (!--pEm->Timer1)
        {
            pEm->Routine_3 = 2;
            EF(pEm)->Catch_cnt--;
        }
        break;

    case 2:

        if ((G.Room_enemy_flg & 0x20) && !EF(pEm)->Rev_flg)
        {
            pEm->Routine_1 = 6;
            *(SHORT*)&pEm->Routine_2 = 2;
            Set_base_pos(pPl, Kan, Seq, JOINT_FWD);
            Em2e_Mv_neck20(pEm, Kan, Seq);
            G.Player.Routine_0 = 6;
            G.Player.Routine_1 = 2;
            G.Player.Routine_2 = 0;
            G.Player.Routine_3 = 0;
            G.System_flg |= SYS_DIE_BLOOD;
            G.System_flg |= SYS_GAME_OVER;
            return;
        }
        else
        {
            pEm->Routine_3 = 3;
            pEm->Timer2 = 3;
            pEm->Timer3 = 1;
            Snd_se_enem(3, pEm);
        }

    case 3:

        if (!--pEm->Timer3)
        {
            pP_ptr = &pEm->pSin_parts_ptr[11];
            sv.vx = (EF(pEm)->Rev_flg) ? -200 : 200;
            sv.vy = -450;
            sv.vz = 0;
            Esp_call(ESP_BIT(0x1D, ESP_TYPE(3, 0), 0xC00), pEm->Cdir_y + (EF(pEm)->Rev_flg << 11), &pP_ptr->Workm, &sv);
            pEm->Timer3 = 4;

            if (!--*(SCHAR*)&pEm->Timer2)
            {
                pEm->Routine_3 = 1;
                pEm->Timer1 = 25;

                if ((d0 = Pl_life_down(20, 0)) != 2)
                {
                    pPl->Routine_2 = 2;
                    pPl->Routine_3 = 0;
                    if (d0)
                    {
                        G.Room_enemy_flg |= 0x20;
                    }
                }
                else
                {
                    pPl->Be_flg &= ~(EM_BE_DYING | EM_BE_OBJ_INTERACT);
                    Em2e_Pl_to_die(pPl);
                    pEm->Atd[0].At_w = 300;
                    pEm->Atd[0].At_d = 300;
                    pEm->Be_flg |= EM_BE_FALLING;
                    pEm->Be_flg &= ~EM_BE_DYING;
                    *(SHORT*)&pEm->Routine_2 = 2;
                }
            }
        }
    }

    if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x40)))
    {
        pEm->Hokan_flg = 0x3F;
    }

    pEm->Timer0 -= Gacha_ch();
    if ((pEm->Timer0 < 0 && pPl->Life >= 0) || !(EF(pEm)->Catch_cnt & 0x7F))
    {
        *(SHORT*)&pEm->Routine_2 = 2;
        pPl->Routine_1 = 2;
        pPl->Routine_2 = 0;
        pPl->Routine_3 = 0;
        EF(pEm)->Catch_cnt = 0;
    }
}

static VOID Em2e_Mv_catch20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register ULONG eos; // Joint_move's end-of-sequence result

    if (!pEm->Routine_3)
    {
        pEm->Routine_3 = 1;
        SET_MOVE(pEm, EF(pEm)->Rev_flg * 13 + 11, 0, 63);
        EF(pEm)->Flower_flg = EF(pEm)->Em_next;
    }

    if ((eos = Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x40))))
    {
        pEm->Routine_1 = 1;
        *(SHORT*)&pEm->Routine_2 = 0;
        EF(pEm)->No_atck = 30;
        EF(pEm)->No_poison = 30;
        EF(pEm)->No_catch = 45;
        G.Room_enemy_flg &= 0xFF7F;
        pEm->Be_flg &= ~(EM_BE_DYING | EM_BE_OBJ_INTERACT);

        EF(pEm)->Nomove_flg = 0;
        pEm->Damage_cnt &= 0x7F;
    }
}

static VOID Em2e_Mv_0b(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    mv_0b_tbl[pEm->Routine_2](pEm, Kan, Seq);
}

static VOID Em2e_Mv_0b00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!pEm->Routine_3)
    {
        pEm->Routine_3 = 1;
        SET_MOVE(pEm, 12, 0, 0);
        pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW;
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_REV, 0x40));
        EF(pEm)->Hand_req = 8;
        EF(pEm)->Req_att = 3;
    }
    if (Flg_ck(G.SaveData.Common_flg, COMMON_FLG_EM2E_WAIT_END))
    {
        *(SHORT*)&pEm->Routine_2 = 1;
    }
}

static VOID Em2e_Mv_0b10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register EM2E_FREE* pFp; // alias for this overlay's private work area (EF(pEm))

    pFp = EF(pEm);

    switch (pEm->Routine_3)
    {
    case 0:
        pEm->Routine_3 = 1;
        pEm->Timer0 = 0x33;

    case 1:
        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_REV, 0x40)))
        {
            SET_MOVE(pEm, 0, 0, 127);
            pEm->Routine_3 = 2;
        }
        if (pEm->Timer0)
        {
            pEm->Timer0--;
            pFp->Hand_req = 4;
            pFp->Req_att = 3;
        }
        break;

    case 2:
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x20));
        if (pEm->Sce_free0)
        {
            pEm->Routine_1 = 1;
            *(SHORT*)&pEm->Routine_2 = 0;
            EF(pEm)->Stay = 0;
            EF(pEm)->No_poison = 45;
            pEm->Type &= 0xFFF;
        }
    }
}

static VOID Em2e_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    em2e_dmg_tbl[pEm->Routine_1 - 1](pEm, Kan, Seq);
    Hand_atck_ck(pEm);
    Em2e_Move_flower(pEm);

    Rot_neck_em(pEm, pEm->Cdir_y + (EF(pEm)->Rev_flg << 11));
    Set_flower(pEm);
}

static VOID Em2e_dmg_nml(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!EF(pEm)->Sick_flg)
    {
        EF(pEm)->Hand_req = 6;
        EF(pEm)->Req_att = 3;
    }

    if (pEm->Routine_1 != ITEM_01)
    {
        if ((pEm->Damage_no % 3) || EF(pEm)->Sick_flg)
        {
            Set_blood(pEm, 10, 1);
        }
        else
        {
            Set_blood(pEm, ((Rnd() & 1) << 2) | 3, 1);
        }
    }

    if (pEm->Routine_1 != ITEM_16)
    {
        Snd_se_enem(2, pEm);
    }

    Spd_get(pEm, Kan, Seq, JOINT_FWD);
    if (EF(pEm)->Rno1_stk)
    {
        *(LONG*)&pEm->Routine_0 = (EF(pEm)->Rno3_stk << 24) + (1 + ((EF(pEm)->Rno2_stk << 16) + (EF(pEm)->Rno1_stk << 8)));
    }
    else
    {
        *(LONG*)&pEm->Routine_0 = 0x101;
        pEm->Neck_flg &= ~NECK_FLG_LOCK_BODY_YAW;
        EF(pEm)->Hand_req = 3;
        EF(pEm)->Req_att = 3;
    }
}

static VOID Em2e_dmg_ftl(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (EF(pEm)->Sick_flg)
    {
        Em2e_dmg_nml(pEm, Kan, Seq);
        return;
    }

    if (!pEm->Routine_2)
    {
        *(SHORT*)&pEm->Routine_2 = 1;
        G.Room_enemy_flg &= 0xFFBF;

        SET_MOVE(pEm, Cdir_ck(pEm, &G.Player) + 3 + EF(pEm)->Rev_flg * 13, 0, 0);
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x400));
        *(LONG*)&pEm->Spd_base_x = 0;
        pEm->Spd_base_z = 0;
        if (!EF(pEm)->Sick_flg)
        {
            EF(pEm)->Hand_req = 6;
            EF(pEm)->Req_att = 3;
        }
        if ((pEm->Damage_no % 3) || EF(pEm)->Sick_flg)
        {
            Set_blood(pEm, 10, 0);
        }
        else
        {
            Set_blood(pEm, ((Rnd() & 1) << 2) | 3, 0);
        }
        Snd_se_enem(11, pEm);
        pEm->Be_flg &= ~EM_BE_FALLING;
    }
    else
    {
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x400)))
        {
            if (EF(pEm)->Sick_flg)
            {
                *(LONG*)&pEm->Routine_0 = 0x901;
            }
            else
            {
                *(LONG*)&pEm->Routine_0 = 0x101;
            }

            pEm->Atd[0].Ofs_x = (!EF(pEm)->Rev_flg) ? 800 : -800;
        }
        else
        {
            Add_speedXZ(pEm, 0);
        }
    }
}

static VOID Em2e_dmg_combo(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!EF(pEm)->Sick_flg)
    {
        EF(pEm)->Hand_req = 6;
        EF(pEm)->Req_att = 3;
    }

    Set_blood(pEm, combo_mark_rnd[Rnd() & 7], 0);
    if (pEm->Routine_1 == ITEM_18)
    {
        Set_blood(pEm, combo_mark_rnd[Rnd() & 7], 1);
    }

    Snd_se_enem(2, pEm);

    *(LONG*)&pEm->Routine_0 = (EF(pEm)->Rno3_stk << 24) + (1 + ((EF(pEm)->Rno2_stk << 16) + (EF(pEm)->Rno1_stk << 8)));
}

static VOID Em2e_dmg_gnml(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!pEm->Routine_2)
    {
        if ((pEm->Damage_no % 3) || EF(pEm)->Sick_flg)
        {
            Set_blood(pEm, 11, 2);
        }
        else
        {
            Set_blood(pEm, 5, 2);
        }
    }

    EM2E_DMG_LIGHT(pEm, Kan, Seq);
}

static VOID Set_dmg_fire(ENEMY_WORK* pEm, ULONG type, LONG max)
{
    register ULONG i;    // loop index
    register ULONG d0; // random start index into fire_rnd_tbl

    d0 = Rnd() & 7;

    for (i = 0; i < max; i++)
    {
        Set_blood(pEm, fire_rnd_tbl[d0 + i], type);
    }
}

static VOID Em2e_dmg_fire(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!pEm->Routine_2)
    {
        Set_dmg_fire(pEm, 2, 6);
    }

    EM2E_DMG_LIGHT(pEm, Kan, Seq);
}

static VOID Em2e_dmg_H2SO4(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
#ifdef LOCALE_JA_JP
    Em2e_dmg_ftl(pEm, Kan, Seq);

    // only on the first frame of the reaction, unless Sick_flg is set
    if (!pEm->Routine_3 || EF(pEm)->Sick_flg)
    {
        pEm->Routine_3 = 1;

        EF(pEm)->Hand_req = 0xC5;
        EF(pEm)->Req_att = Rnd() & 3;
        Set_dmg_fire(pEm, 7, 2);
    }
#else
    Em2e_dmg_nml(pEm, Kan, Seq);

    EF(pEm)->Hand_req = 0xC5;
    EF(pEm)->Req_att = Rnd() & 3;
    Set_dmg_fire(pEm, 7, 2);
#endif
}

static VOID Em2e_dmg_spark(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Set_blood(pEm, fire_rnd_tbl[Rnd() & 0xF], 10);
    Set_blood(pEm, fire_rnd_tbl[Rnd() & 0xF], 10);

    EF(pEm)->Biri_cnt = 15;

    Em2e_dmg_nml(pEm, Kan, Seq);
}

static VOID Em2e_dmg_fire2(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!pEm->Routine_2)
    {
        if (!EF(pEm)->No_fire)
        {
            EF(pEm)->No_fire = 60;
            Set_dmg_fire(pEm, 2, 6);
        }
    }

    Em2e_dmg_nml(pEm, Kan, Seq);
}

static VOID Em2e_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    em2e_die_tbl[pEm->Routine_1 - 1](pEm, Kan, Seq);
    Rot_neck_em(pEm, pEm->Cdir_y + (EF(pEm)->Rev_flg << 11));
    Em_dead_flg_on(pEm);
}

static VOID Em2e_Die_nml(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!pEm->Routine_2)
    {
        Em2e_Die_nml00(pEm, Kan, Seq);
        if (pEm->Routine_1 != ITEM_01)
        {
            Set_blood(pEm, 10, 1);
        }
    }
    else
    {
        Em2e_Die_nml10(pEm, Kan, Seq);
    }
}

static VOID Em2e_Die_nml00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PLAYER_WORK*pPl; // local alias for the main player work (G.Player)

    pPl = &G.Player;

    if (EF(pEm)->Catch_cnt)
    {
        pPl->Routine_1 = 2;
        pPl->Routine_2 = 0;
        pPl->Routine_3 = 0;
        EF(pEm)->Catch_cnt = 0;
    }
    if (EF(pEm)->Sick_flg)
    {
        *(LONG*)&pEm->Routine_0 = 7;
    }
    else
    {
        pEm->Routine_2 = 1;
        SET_MOVE(pEm, EF(pEm)->Rev_flg * 13 + 12, 0, 63);
        G.Room_enemy_flg &= 0xFFBF;
        pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW;
        pEm->Be_flg |= EM_BE_FALLING;
    }
}

static VOID Em2e_Die_nml10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Spd_get(pEm, Kan, Seq, JOINT_FWD);
    if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x40)))
    {
        *(LONG*)&pEm->Routine_0 = 7;
    }

    Add_speedXZ(pEm, 0);
    Em_seq_sound(pEm);
    if (!EF(pEm)->Sick_flg)
    {
        EF(pEm)->Hand_req = 6;
        EF(pEm)->Req_att = 3;
    }
    if (*pEm->pNow_seq & 0x10000)
    {
        EF(pEm)->Hand_req = 0x41;
        EF(pEm)->Req_att = 3;
    }
}

static VOID Break_parts(ENEMY_WORK* pEm, ULONG st, ULONG ed)
{
    register PARTS_W* pP_ptr; // part being broken off
    register ULONG i;    // loop index

    for (i = st; i < ed; i++)
    {
        pP_ptr = &pEm->pSin_parts_ptr[i];
        pP_ptr->Be_flg |= 0x4A;
        pP_ptr->Be_flg &= ~PARTS_BE_CUT_CK;
        pP_ptr->Free[0] = pEm->Cdir_y;
        pP_ptr->Free[4] = 0;
        pP_ptr->Free[2] = 300;
        pP_ptr->Free[1] = -150;
        pP_ptr->Free[3] = 10;
        pP_ptr->Free[6] = -100;
        pP_ptr->Poly_rgb = 0x104010;
    }
}

static VOID Em2e_Die_ftl(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register ULONG d0; // first part of the range to break (the blood mark goes on d0 - 1)
    register ULONG d1; // end of the range to break (exclusive)
    register ULONG rno; // Routine_1 read on entry, before the death pose changes it

    rno = pEm->Routine_1;
    if (!pEm->Routine_2)
    {
        Em2e_Die_nml00(pEm, Kan, Seq);
        pEm->Neck_flg |= NECK_FLG_DISABLE;

        if ((pEm->Damage_no % 3) || EF(pEm)->Sick_flg)
        {
            d0 = 12;
            d1 = 14;
        }
        else
        {
            d0 = 6;
            d1 = 9;
        }
        Set_blood(pEm, d0 - 1, 0);

        if (pEm->Damage_no < 3 || rno == ITEM_06 || rno == ITEM_08)
        {
            Break_parts(pEm, d0, d1);
        }
    }
    else
    {
        Em2e_Die_nml10(pEm, Kan, Seq);
    }
}

static VOID Em2e_Die_gnml(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!pEm->Routine_2)
    {
        Em2e_Die_gnml00(pEm, Kan, Seq);
        EF(pEm)->Hand_req = 0x46;
        EF(pEm)->Req_att = (Rnd() % 3) | 0x80;
    }
    else
    {
        Em2e_Die_nml10(pEm, Kan, Seq);
    }
}

static VOID Em2e_Die_gnml00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register ULONG d0; // first part of the range to break (the blood mark goes on d0 - 1)
    register ULONG d1; // end of the range to break (exclusive)

    Em2e_Die_nml00(pEm, Kan, Seq);
    pEm->Neck_flg |= NECK_FLG_DISABLE;

    if ((pEm->Damage_no % 3) || EF(pEm)->Sick_flg)
    {
        d0 = 12;
        d1 = 14;
    }
    else
    {
        d0 = 6;
        d1 = 9;
    }

    Set_blood(pEm, d0 - 1, 0);
    Set_blood(pEm, d0 - 1, 3);

    Break_parts(pEm, d0, d1);
}

static VOID Em2e_Die_fire(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!EF(pEm)->Sick_flg)
    {
        if (!pEm->Routine_2)
        {
            Set_dmg_fire(pEm, 3, 6);
            Set_dmg_fire(pEm, 3, 6);
            pEm->Be_flg &= ~EM_BE_FALLING;
            Em2e_Die_nml00(pEm, Kan, Seq);
            G.Room_enemy_flg &= 0xFFBF;
            EF(pEm)->Hand_req = 7;
            EF(pEm)->Req_att = 3;
            EF(pEm)->Die_cnt = 1;
        }
        else
        {
            Em2e_Die_nml10(pEm, Kan, Seq);
        }
    }
    else
    {
        if (!pEm->Routine_2)
        {
            pEm->Routine_2 = 1;
            pEm->Timer0 = 120;
            Set_dmg_fire(pEm, 3, 6);
            Set_dmg_fire(pEm, 3, 6);
            EF(pEm)->Hand_req = 7;
            EF(pEm)->Req_att = 3;
            EF(pEm)->Die_cnt = 1;
        }
        else
        {
            if (!--pEm->Timer0)
            {
                *(LONG*)&pEm->Routine_0 = 7;
            }
        }
    }
    Pcolor_dec(pEm);
}

static VOID Em2e_Die_H2SO4(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr; // part being recoloured
    register ULONG i;    // loop index

    if (!pEm->Routine_2)
    {
        Em2e_Die_nml00(pEm, Kan, Seq);
        EF(pEm)->Hand_req = 0x45;
        EF(pEm)->Req_att = 3;
        Set_dmg_fire(pEm, 8, 4);
        for (i = 0; i < 26; i++)
        {
            pP_ptr = &pEm->pSin_parts_ptr[i];
            pP_ptr->Poly_rgb = 0x3F2F5F;
        }
    }
    else
    {
        Em2e_Die_nml10(pEm, Kan, Seq);
    }
}

static VOID Em2e_Die_spark(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register EM2E_FREE* pFp; // alias for this overlay's private work area (EF(pEm))
    register PARTS_W* pP_ptr; // part being recoloured
    register ULONG i;    // loop index

    pFp = EF(pEm);

    if (!pEm->Routine_2)
    {
        Em2e_Die_nml00(pEm, Kan, Seq);
        Set_blood(pEm, fire_rnd_tbl[Rnd() & 0xF], 10);
        Set_blood(pEm, fire_rnd_tbl[Rnd() & 0xF], 10);
        Set_blood(pEm, fire_rnd_tbl[Rnd() & 0xF], 10);

        pEm->Neck_no = 0;

        EF(pEm)->Biri_cnt = 45;
        EF(pEm)->Hand_req = 7;
        EF(pEm)->Req_att = 3;
        for (i = 0; i < 26; i++)
        {
            pP_ptr = &pEm->pSin_parts_ptr[i];
            pP_ptr->Poly_rgb = 0x3F3F3F;
        }
    }
    else
    {
        Em2e_Die_nml10(pEm, Kan, Seq);
    }
    pFp->Die_cnt = 1;
}

static VOID Pcolor_dec(ENEMY_WORK* pEm)
{
    register ULONG p0; // byte 0 of Poly_rgb, faded one step toward 0
    register ULONG p1; // byte 1 of Poly_rgb, faded one step toward 0
    register ULONG p2; // byte 2 of Poly_rgb, faded one step toward 0
    register ULONG i;    // loop index
    register PARTS_W* pP_ptr; // part being faded

    for (i = 0; i < 26; i++)
    {
        pP_ptr = &pEm->pSin_parts_ptr[i];
        p0 = pP_ptr->Poly_rgb & 0xFF;
        if (p0)
        {
            p0--;
        }

        p1 = pP_ptr->Poly_rgb & 0xFF00;
        if (p1)
        {
            p1 -= 0x100;
        }

        p2 = pP_ptr->Poly_rgb & 0xFF0000;
        if (p2 & 0xFF0000)
        {
            p2 -= 0x10000;
        }

        pP_ptr->Poly_rgb = p2 | p1 | p0;
    }
}

static VOID func_801042AC(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!pEm->Routine_2)
    {
        Em2e_Die_gnml00(pEm, Kan, Seq);
        EF(pEm)->Hand_req = 0x46;
        EF(pEm)->Req_att = 3;
        if (Rnd() & 1)
        {
            Break_parts(pEm, 14, 20);
            Set_blood(pEm, 14, 0);
        }
        else
        {
            Break_parts(pEm, 20, 26);
            Set_blood(pEm, 20, 0);
        }
    }
    else
    {
        Em2e_Die_nml10(pEm, Kan, Seq);
    }
}

static VOID Em2e_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
}

VOID PLDAMEGE_EM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    pldmg_tbl[pEm->Routine_1](pEm, Kan, Seq);
}

static VOID Em2e_Pl_dmg00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register ENEMY_WORK* pTg; // the enemy that grabbed this player
    register LONG Ofs; // easing distance added to 1471

    pTg = (ENEMY_WORK*)pEm->pEnemy_ptr;

    if (!pEm->Routine_2)
    {
        pEm->Routine_2 = 1;
        SET_MOVE(pEm, 0, 0, 63);
        pEm->Neck_flg |= NECK_FLG_DISABLE;
        pEm->Timer1 = SquareRoot0((pEm->Pos_x - pTg->Pos_x) * (pEm->Pos_x - pTg->Pos_x) + (pEm->Pos_z - pTg->Pos_z) * (pEm->Pos_z - pTg->Pos_z)) - 1471;
        *(SCHAR*)&pEm->Timer2 = 7;
        Snd_se_stad(SOUND_CORE_PL1, &pEm->Pos_x);
    }

    if (*(SCHAR*)&pEm->Timer2)
    {
        Ofs = *(SCHAR*)&pEm->Timer2 * (pEm->Timer1 >> 3);
        (*(SCHAR*)&pEm->Timer2)--;
    }
    else
    {
        Ofs = 0;
    }

    Catch_pos_set(pEm, pTg, Ofs + 1471);
    if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x40)))
    {
        pEm->Routine_1 = 1;
        *(SHORT*)&pEm->Routine_2 = 0;
    }
}

static VOID Em2e_Pl_dmg10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register ENEMY_WORK* pTg; // the enemy that grabbed this player
    register LONG Ofs; // easing distance added to 1187

    pTg = (ENEMY_WORK*)pEm->pEnemy_ptr;

    switch (pEm->Routine_2)
    {
    case 0:

        pEm->Routine_2 = 1;
        SET_MOVE(pEm, 1, 0, 31);
        *(SCHAR*)&pEm->Timer2 = 31;
        Pad_vib_set1(0x14, 0x78, 0);
        Pad_vib_fade_set(0x1E, 0x78, 0x28, 0x14);
        break;
    case 1:
        break;
    case 2:
        if (!pEm->Routine_3)
        {
            pEm->Routine_3 = 1;
            pEm->Timer3 = 1;
        }
        if (!--pEm->Timer3)
        {
            *(SHORT*)&pEm->Routine_2 = 1;
            Snd_se_stad(SOUND_CORE_PL2, &pEm->Pos_x);
            Set_blood(pEm, 0, 8);
            Pad_vib_set0(0xA, 0);
            Pad_vib_set1(6, 0xFA, 2);
            Pad_vib_set1(0x14, 0x78, 8);
            Pad_vib_fade_set(0x14, 0x78, 0x28, 0x1C);
        }
    }

    if (*(SCHAR*)&pEm->Timer2)
    {
        Ofs = *(SCHAR*)&pEm->Timer2 * 284 / 31;
        (*(SCHAR*)&pEm->Timer2)--;
    }
    else
    {
        Ofs = 0;
    }

    Catch_pos_set(pEm, pTg, Ofs + 1187);
    if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x80)))
    {
        pEm->Hokan_flg = 31;
    }
}

static VOID Em2e_Pl_dmg20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!pEm->Routine_2)
    {
        pEm->Routine_2 = 1;
        SET_MOVE(pEm, 4, 0, 31);
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x40));
        pEm->Timer0 = 1187;
        return;
    }

    Spd_get(pEm, Kan, Seq, JOINT_FWD);
    if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x40)))
    {
        *(LONG*)&pEm->Routine_0 = 1;
        pEm->Damage_cnt &= 0x7F;
        pEm->Be_flg &= ~(EM_BE_DYING | EM_BE_OBJ_INTERACT);
    }
    Add_speedXZ(pEm, 0x800);
    pEm->Timer0 += pEm->Spd_x;
    if (pEm->Timer0 >= 0x73A)
    {
        pEm->Be_flg &= ~(EM_BE_DYING | EM_BE_OBJ_INTERACT);
    }
}

static VOID PLDIE_EM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    pldie_tbl[pEm->Routine_1](pEm, Kan, Seq);
}

static VOID Em2e_Pl_die00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!pEm->Routine_2)
    {
        pEm->Routine_2 = 1;
        SET_MOVE(pEm, 3, 0, 63);
        pEm->Neck_flg |= NECK_FLG_DISABLE;
    }

    Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x40));
}

static VOID Em2e_Pl_die10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case 0:
        pEm->Routine_2 = 1;
        SET_MOVE(pEm, 0, 0, 63);
        pEm->Neck_flg |= NECK_FLG_DISABLE;

    case 1:

        pEm->Cdir_y += 0x800;
        Null_pos_set(pEm, Kan, Seq, JOINT_FWD);
        pEm->Cdir_y -= 0x800;
        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x40)))
        {
            pEm->Routine_2 = 2;
            SET_MOVE(pEm, 1, 0, 63);
        }
        break;

    case 2:

        pEm->Cdir_y += 0x800;
        Null_pos_set(pEm, Kan, Seq, JOINT_FWD);
        pEm->Cdir_y -= 0x800;
        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x40)))
        {
            pEm->Routine_1 = 2;
            *(SHORT*)&pEm->Routine_2 = 0;
        }
    }
}

static VOID Em2e_Pl_die20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case 0:
        pEm->Routine_2 = 1;
        pEm->Be_flg |= SC_AT;
        SET_MOVE(pEm, 2, 0, 63);

    case 1:

        pEm->Cdir_y += 0x800;
        Null_pos_set(pEm, Kan, Seq, JOINT_FWD);
        pEm->Cdir_y -= 0x800;
        pEm->Routine_1 += Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x40));
        break;

    case 2: // idle: an explicit case with no work
        break;
    }
}

static VOID Em2e_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    pEm->Be_flg |= (EM_BE_DYING | EM_BE_OBJ_INTERACT);
    EF(pEm)->Die_cnt = 0;
    Em2e_kage_move(pEm);
}

static VOID Em2e_kage_move(ENEMY_WORK* pEm)
{
    register KAGE_WORK* pKage; // alias for this enemy's shadow work

    pKage = (KAGE_WORK*)pEm->pKage_work;

    switch (EF(pEm)->Kage_routine)
    {
    case 0:

        EF(pEm)->Kage_routine = 1;
        *(ULONG*)&pKage->Prim[0].r0 &= 0xFF000000;
        *(ULONG*)&pKage->Prim[0].r0 |= 0x3F3F6F;
        *(ULONG*)&pKage->Prim[1].r0 &= 0xFF000000;
        *(ULONG*)&pKage->Prim[1].r0 |= 0x3F3F6F;
        pEm->Timer3 = 90;

    case 1:
        pKage->Half_x += 8;
        pKage->Half_z += 8;
        if (!--pEm->Timer3)
        {
            EF(pEm)->Kage_routine = 2;
        }
        break;

    case 2: // idle: an explicit case with no work
        break;
    }
}

static VOID Em2e_Move_flower(ENEMY_WORK* pEm)
{
    move_flower_tbl[EF(pEm)->Flower_r0](pEm, EF(pEm));
}

static VOID Em2e_Mv_flower00(ENEMY_WORK* pEm, EM2E_FREE* pFp)
{
}

static VOID Em2e_Mv_flower10(ENEMY_WORK* pEm, EM2E_FREE* pFp)
{
    if (!pFp->Flower_r1)
    {
        pFp->Flower_flg = 1;
        pFp->Flower_rate += pFp->Flower_free;
        if (pFp->Flower_rate >= 0x100)
        {
            pFp->Flower_r1 = 1;
            pFp->Flower_rate = 0x100;
        }
    }
}

static VOID Em2e_Mv_flower20(ENEMY_WORK* pEm, EM2E_FREE* pFp)
{
    if (!pFp->Flower_r1)
    {
        pFp->Flower_flg = 1;
        pFp->Flower_rate -= pFp->Flower_free;
        if (pFp->Flower_rate <= 0)
        {
            pFp->Flower_r1 = 1;
            pFp->Flower_rate = 0;
            pFp->Flower_flg = 0;
        }
    }
}

static PLAYER_WORK*Get_target_pl(ENEMY_WORK* pEm)
{
    register PLAYER_WORK*pTg; // chosen target, the main player by default
    register LONG dst0; // distance to the main player
    register LONG dst1; // distance to the sub-player (low 30 bits of L_spl)

    pTg = &G.Player;
    EF(pEm)->Target_pl = 0;

    dst0 = pEm->L_pl;
    dst1 = pEm->L_spl & 0x3FFFFFFF;

    if (G.Status_flg & STAT_SUB_PLAYER)
    {
        if (dst0 > 6000 || dst1 > 6000)
        {
            if ((pEm->L_spl & 0xC0000000) == 0x40000000 && dst1 < dst0)
            {
                pTg = (PLAYER_WORK*)G.pEnemy[1];
                EF(pEm)->Target_pl = 1;
            }
        }
    }

    return pTg;
}

static LONG Arm_ck_main(ENEMY_WORK* pEm, PLAYER_WORK*pTg, ULONG No, LONG R)
{
    register PARTS_W*pPt; // arm part being tested
    register LONG ck; // life-down result: 0 = hurt, 1 = also set Room_enemy_flg 0x20, 2 = killed
    register LONG flg; // nonzero once Die_cnt bit 15 is set, passed to the life-down call

    pPt = &pEm->pSin_parts_ptr[No];
    flg = (EF(pEm)->Die_cnt & 0x8000) != 0;

    if (L_pos_ckXZ(&pTg->Pos_x, pPt->Workm.t, R))
    {
        if (!(pTg->Damage_cnt & 0x80) && pEm->nFloor == pTg->nFloor)
        {
            if (pTg->Life >= 0)
            {
                if (pTg == &G.Player)
                {
                    ck = Pl_life_down(EF(pEm)->Dmg_point, flg);
                }
                else
                {
                    ck = Spl_life_down(pEm, EF(pEm)->Dmg_point, flg);
                }

                switch (ck)
                {
                case 1:
                    G.Room_enemy_flg |= 0x20;

                case 0:
                    Em2e_Pl_to_dmg(pTg, EF(pEm)->Rev_flg ^ Cdir_ck(pEm, pTg));
                    break;

                case 2:
                    Em2e_Pl_to_die(pTg);
                }
            }
            Snd_se_enem(1, pEm);
            return 1;
        }
    }

    return 0;
}

static LONG Arm_hit_ck(ENEMY_WORK* pEm)
{
    register EM2E_HITSIZE* pAt; // cursor into Arm_hit_size
    register ULONG i;    // loop index

    pAt = Arm_hit_size;

    for (i = 0; i < 4; i++)
    {
        if (Arm_ck_main(pEm, &G.Player, pAt->No, pAt->R))
        {
            return 1;
        }

        if (G.Status_flg & STAT_SUB_PLAYER)
        {
            if (Arm_ck_main(pEm, (PLAYER_WORK*)G.pEnemy[1], pAt->No, pAt->R))
            {
                return 1;
            }
        }

        pAt++;
    }

    return 0;
}

static VOID Em2e_Pl_to_dmg(PLAYER_WORK*pPl, UCHAR dir)
{
    pPl->Routine_0 = 2;
    pPl->Routine_1 = dir + 2;
    pPl->Routine_2 = 0;
    pPl->Routine_3 = 0;

    pPl->Damage_cnt |= 0x80;
    Pad_vib_set0(3, 0);
    Pad_vib_set1(8, 200, 0);
}

static VOID Em2e_Pl_to_die(PLAYER_WORK*pPl)
{
    pPl->Routine_0 = 3;
    pPl->Routine_1 = 0;
    pPl->Routine_2 = 0;
    pPl->Routine_3 = 0;
}

static VOID Set_flower(ENEMY_WORK* pEm)
{
    register SHORT rot; // Flower_rate, the petal opening angle
    register PARTS_W* pP_ptr; // petal part, starting at part 11

    if (EF(pEm)->Flower_flg)
    {
        pP_ptr = &pEm->pSin_parts_ptr[11];
        rot = EF(pEm)->Flower_rate;

        pP_ptr->Cdir_z = -rot;
        RotMatrix((SVECTOR*)&pP_ptr->Cdir_x, (MATRIX*)pP_ptr->M);

        pP_ptr++;

        pP_ptr->Cdir_y = rot;
        pP_ptr->Cdir_z = rot << 1;
        RotMatrix((SVECTOR*)&pP_ptr->Cdir_x, (MATRIX*)pP_ptr->M);

        pP_ptr++;

        pP_ptr->Cdir_y = -rot;
        pP_ptr->Cdir_z = rot << 1;
        RotMatrix((SVECTOR*)&pP_ptr->Cdir_x, (MATRIX*)pP_ptr->M);
    }
}

static ULONG Head_open_ck(ENEMY_WORK* pEm)
{
    if (pEm->Life <= EF(pEm)->Life_half && pEm->Life >= 0 && !EF(pEm)->Flower_flg
     && G.Player.Life >= 0 && !(G.Room_enemy_flg & 0x80))
    {
        pEm->Routine_1 = 7;
        *(SHORT*)&pEm->Routine_2 = 0;

        return 1;
    }

    return 0;
}

static ULONG Hand_atck_ck(ENEMY_WORK* pEm)
{
    register PLAYER_WORK*pTg; // current target: the sub-player or the main player
    register EM2E_FREE* pFp; // alias for this overlay's private work area (EF(pEm))
    register LONG range; // distance to the current target
    register SHORT att; // hand Att bit to request: 1 if rot is negative, else 2
    register SHORT rot; // goto00's sign-extended turn result

    pFp = EF(pEm);
    pTg = (EF(pEm)->Target_pl) ? (PLAYER_WORK*)G.pEnemy[1] : &G.Player;
    range = (EF(pEm)->Target_pl) ? (pEm->L_spl & 0x3FFFFFFF) : pEm->L_pl;

    rot = Goto00_ck(pEm, pTg->Pos_x, pTg->Pos_z, 0x100);
    Goto00_ck(pEm, pTg->Pos_x, pTg->Pos_z, 0x700);

    if (pTg->Life >= 0)
    {
        if (range > 1500)
        {
            pFp->Stick_cnt = 90;
            return 0;
        }

        if (pFp->Stick_cnt)
        {
            pFp->Stick_cnt--;
            return 0;
        }

        att = (rot < 0) ? 1 : 2;
        if (!pFp->No_atck2[att - 1] && !(G.Room_enemy_flg & 0x80))
        {
            pFp->Hand_req = 4;
            pFp->Req_att = att;
            pFp->No_atck2[pFp->Req_att - 1] = 15;
            return 1;
        }
    }

    return 0;
}

static VOID Set_blood(ENEMY_WORK* pEm, UCHAR parts, UCHAR type)
{
    register PARTS_W* pP_ptr; // part the mark is placed on
    register ENEMY_WORK* pTg; // alias of pEm, the enemy whose parts are marked
    register PLAYER_WORK*pPl; // target the effect is aimed at
    SVECTOR Sv; // effect position (part translation or zero offset)
    register LONG dir; // direction from the enemy to its target
    register LONG Id; // effect id with the part-attached flag (bit 7) stripped
    register BLOOD_PAL_TBL* tbl; // blood_id_tbl row for this type

    tbl = &blood_id_tbl[type];

    pTg = pEm;

    pPl = (EF(pTg)->Target_pl) ? (PLAYER_WORK*)G.pEnemy[1] : &G.Player;
    dir = Direction_ck(pEm->Pos_x, pEm->Pos_z, pPl->Pos_x, pPl->Pos_z);

    pP_ptr = &pTg->pSin_parts_ptr[parts];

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

static LONG Cut_hand(ENEMY_WORK* pEm, ULONG Id)
{
    register EM2E_FREE* pFp; // alias for this overlay's private work area (EF(pEm))

    pFp = EF(pEm);

    if ((pFp->Hand_rest >> Id) & 1)
    {
        pFp->Hand_req = 0xC2;
        pFp->Req_att = Id;
        pFp->Hand_rest &= ~(1 << Id);
        return 0;
    }

    return 1;
}

static LONG Ck_schit_parts(ENEMY_WORK* pEm, ULONG no, LONG r)
{
    register PARTS_W* pP_ptr; // part tested for hits

    pP_ptr = &pEm->pSin_parts_ptr[no];

    return Sca_ck_hit(pP_ptr->Workm.t, r, 1 << pEm->nFloor, 0x400);
}

static SHORT Em2e_goto00_ck(ENEMY_WORK* pEm, LONG dx, LONG dz, SHORT rot)
{
    register SHORT rr; // saved Cdir_y, restored after the turn test

    rr = pEm->Cdir_y;
    pEm->Cdir_y = rr + (EF(pEm)->Rev_flg << 11);
    rot = Goto00_ck(pEm, dx, dz, rot);
    pEm->Cdir_y = rr;

    return rot;
}

static VOID Get_workm(ENEMY_WORK* pEm)
{
    register PARTS_W* pP_ptr; // base of this enemy's parts array

    pP_ptr = pEm->pSin_parts_ptr;

    RotMatrix((SVECTOR*)&pEm->Cdir_x, (MATRIX*)pEm->M);
    CompM((MATRIX*)pEm->M, (MATRIX*)pP_ptr[0].M, &pP_ptr[0].Workm);

    CompM(&pP_ptr[0].Workm, (MATRIX*)pP_ptr[1].M, &pP_ptr[1].Workm);

    CompM(&pP_ptr[0].Workm, (MATRIX*)pP_ptr[5].M, &pP_ptr[5].Workm);

    CompM(&pP_ptr[0].Workm, (MATRIX*)pP_ptr[9].M, &pP_ptr[9].Workm);
    CompM(&pP_ptr[9].Workm, (MATRIX*)pP_ptr[10].M, &pP_ptr[10].Workm);

    CompM(&pP_ptr[10].Workm, (MATRIX*)pP_ptr[14].M, &pP_ptr[14].Workm);
    CompM(&pP_ptr[14].Workm, (MATRIX*)pP_ptr[15].M, &pP_ptr[15].Workm);

    CompM(&pP_ptr[10].Workm, (MATRIX*)pP_ptr[20].M, &pP_ptr[20].Workm);
    CompM(&pP_ptr[20].Workm, (MATRIX*)pP_ptr[21].M, &pP_ptr[21].Workm);
}

static VOID Catch_pos_set(ENEMY_WORK* pEm, ENEMY_WORK* pTg, LONG Ofs)
{
    register PARTS_W* pP_ptr; // neck part of the grabbing enemy
    SVECTOR v0; // neck direction, then the rotated offset
    SVECTOR v1; // forward offset vector (Ofs along x)
    MATRIX M; // rotation matrix of the neck direction

    pP_ptr = &pTg->pSin_parts_ptr[pTg->Neck_no];

    v0.vx = pTg->Cdir_x;
    v0.vy = (pTg->Cdir_y + pP_ptr->Cdir_y + pP_ptr->Free[0] + (EF(pTg)->Rev_flg << 11)) & 0xFFF;

    v0.vz = pTg->Cdir_z;
    RotMatrix(&v0, &M);

    v1.vx = Ofs;
    v1.vy = v1.vz = 0;
    ApplyMatrixSV(&M, &v1, &v0);
    pEm->Pos_x = pTg->Pos_x + v0.vx;
    pEm->Pos_z = pTg->Pos_z + v0.vz;
}

static SHORT Parts_to_pl(ENEMY_WORK* pEm, ULONG No, SHORT Rot, LONG* Dist)
{
    register PARTS_W* pP_ptr; // part the turn test is measured from
    register LONG xx; // saved Pos_x, restored on exit
    register LONG zz; // saved Pos_z, restored on exit
    register LONG rr; // saved Cdir_y, restored on exit
    register PLAYER_WORK*pPl; // local alias for the main player work (G.Player)
    register LONG dir; // turn step toward the player, returned to the caller

    xx = pEm->Pos_x;
    zz = pEm->Pos_z;
    rr = pEm->Cdir_y;

    pP_ptr = &pEm->pSin_parts_ptr[No];
    pEm->Pos_x = pP_ptr->Workm.t[0];
    pEm->Pos_z = pP_ptr->Workm.t[2];

    if (No > 8)
    {
        pP_ptr = &pEm->pSin_parts_ptr[pEm->Neck_no];
        pEm->Cdir_y += pP_ptr->Free[0];
    }
    pPl = &G.Player;
    *Dist = SquareRoot0((pEm->Pos_x - G.Player.Pos_x) * (pEm->Pos_x - G.Player.Pos_x) + (pEm->Pos_z - G.Player.Pos_z) * (pEm->Pos_z - G.Player.Pos_z));
    dir = Em2e_goto00_ck(pEm, pPl->Pos_x, pPl->Pos_z, Rot);

    pEm->Pos_x = xx;
    pEm->Pos_z = zz;
    pEm->Cdir_y = rr;

    return dir;
}

static VOID Oba_ck_em2e(ENEMY_WORK* pEm)
{
    register ENEMY_WORK* pEm2; // other enemy being tested
    register ENEMY_WORK** ppEm; // cursor over G.pEnemy[2..]

    Oba_set_ofs(pEm, &pEm->Pos_x);

    pEm->At_em_no = 0xFF;

    for (ppEm = &G.pEnemy[2]; ppEm != G.ppEnemy_end; ppEm++)
    {
        pEm2 = *ppEm;
        if (pEm != pEm2)
        {
            if (pEm2->Be_flg & EM_BE_ENABLED)
            {
                Oba_ck_hit(pEm2, pEm);
            }
        }
    }
}

