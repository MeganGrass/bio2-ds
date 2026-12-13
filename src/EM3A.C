/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\EM3A.C
 */

#define SPL_AUTO_TU_ALT_DECL          // SPL_AUTO.H: some functions declared INT NAME()
#define EM_SUB_TU_RND_ALT_DECL        // Rnd declared as INT
#define EM_SUB_TU_CDIR_CK_ALT_DECL    // Cdir_ck declared as INT NAME(VOID*, VOID*)

#include "EM3A.H"
#include <LIBGS.H>
#include "MATRIX.H"
#include "EM_SUB.H"
#include "ESP.H"
#include "JOINT.H"
#include "MD_SUB.H"
#include "MAIN.H"
#include "OBA.H"
#include "PAD.H"
#include "PLAYER.H"
#include "ROOT_CK.H"
#include "SCA.H"
#include "SND.H"
#include "SPL_AUTO.H"
#include "EM\EM_BE.H"
#include "FLAG\FLAG_ROOM_EM.H"
#include "FLAG\FLAG_ANIM.H"
#include "FLAG\FLAG_STATUS.H"
#include "FLAG\FLAG_STOP.H"
#include "FLAG\FLAG_SYSTEM.H"
#include "ITEM\ITEM.H"
#include "PL\PL_BE.H"

#define EF  ((EM3A_FREE*)EmFree(pEm))        // pEm's Free[] area as EM3A_FREE

// life tables of enemies 23, 2A and 2B and their flg40 variants; not read in this object
static USHORT Em23_life = 0x12C;         // Em23
static USHORT Em23_life_easy = 0x12C;    // Em23, easy
static USHORT Em2a_life[10] =    // Em2a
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
static USHORT Em2a_life_easy[10] =    // Em2a, easy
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
static USHORT Em2b_life = 0xFA;               // Em2b
static USHORT Em2b_life_easy = 0xC8;          // Em2b, easy
static USHORT Em23_life_flg40 = 0xF0;         // Em23, flg40
static USHORT Em23_life_easy_flg40 = 0xF0;    // Em23, easy, flg40
static USHORT Em2a_life_flg40[10] =    // Em2a, flg40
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
static USHORT Em2a_life_easy_flg40[10] =    // Em2a, easy, flg40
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
static USHORT Em2b_life_flg40 = 0xFA;         // Em2b, flg40
static USHORT Em2b_life_easy_flg40 = 0xC8;    // Em2b, easy, flg40

static CODE_PTR Em3a_routine_0[8] =    // indexed by Routine_0
{
    &Em3a_Init,        // EM_R0_INIT //
    &Em3a_Move,        // EM_R0_MOVE //
    &Em3a_Damage,      // EM_R0_DAMAGE //
    &Em3a_Die,         // EM_R0_DIE //
    &Em3a_Scenario,    // EM_R0_SCENARIO //
    0,                 // 5 //
    0,                 // 6 //
    &Em3a_Dead         // EM_R0_DEAD //
};
static CODE_PTR Em3a_move_tbl[13] =    // indexed by Routine_1
{
    &Em3a_Move_taiki,      // EM3A_R1_WAIT //
    &Em3a_Move_select,     // EM3A_R1_SELECT //
    &Em3a_Move_fly,        // EM3A_R1_FLY //
    &Em3a_Move_atck,       // EM3A_R1_GRAB //
    &Em3a_Move_turn,       // EM3A_R1_TURN //
    &Em3a_Move_walk,       // EM3A_R1_WALK //
    &Em3a_Move_escturn,    // EM3A_R1_ESCTURN //
    &Em3a_Move_wall,       // EM3A_R1_WALL //
    &Em3a_Move_ikaku,      // EM3A_R1_THREAT //
    &Em3a_Move_walk2,      // EM3A_R1_WALK2 //
    &Em3a_Move_wallset,    // EM3A_R1_WALLSET //
    &Em3a_Move_newfly,     // EM3A_R1_NEWFLY //
    &Em3a_Move_walk3       // EM3A_R1_WALK3 //
};
static UCHAR atck_rnd00[8] =    // Routine_1 choices with the target far, indexed by Rnd() & 7
{
    EM3A_R1_WALK,  // 0 //
    EM3A_R1_TURN,  // 1 //
    EM3A_R1_WALK,  // 2 //
    EM3A_R1_TURN,  // 3 //
    EM3A_R1_WALK,  // 4 //
    EM3A_R1_TURN,  // 5 //
    EM3A_R1_WALK,  // 6 //
    EM3A_R1_TURN   // 7 //
};
static UCHAR atck_rnd01[8] =    // Routine_1 choices with the target near, indexed by Rnd() & 7
{
    EM3A_R1_THREAT,  // 0 //
    EM3A_R1_TURN,    // 1 //
    EM3A_R1_TURN,    // 2 //
    EM3A_R1_TURN,    // 3 //
    EM3A_R1_TURN,    // 4 //
    EM3A_R1_TURN,    // 5 //
    EM3A_R1_TURN,    // 6 //
    EM3A_R1_TURN     // 7 //
};
static CODE_PTR move_fly_tbl[4] =    // indexed by Routine_2
{
    &Em3a_Mv_fly00,    // RNO_INIT //
    &Em3a_Mv_fly10,    // EM3A_FLY_ARC //
    &Em3a_Mv_fly20,    // EM3A_FLY_TOUCHDOWN //
    &Em3a_Mv_fly30     // EM3A_FLY_REST //
};
static SHORT fly_spd_tbl[16] =    // per Fly_type, 4 entries: forward speed, take-off Spd_y limit, gravity, unused
{
    500,     // 0 //
    -140,    // 1 //
    10,      // 2 //
    0,       // 3 //
    360,     // 4 //
    -340,    // 5 //
    30,      // 6 //
    0,       // 7 //
    180,     // 8 //
    -320,    // 9 //
    40,      // 10 //
    0,       // 11 //
    10,      // 12 //
    -200,    // 13 //
    40,      // 14 //
    0        // 15 //
};
static SHORT body_rot_tbl[8] =    // Cdir_x sway, indexed by a frame counter & 7
{
    0,      // 0 //
    12,     // 1 //
    24,     // 2 //
    12,     // 3 //
    0,      // 4 //
    -12,    // 5 //
    -24,    // 6 //
    -12     // 7 //
};
static CODE_PTR move_atck_tbl[3] =    // indexed by Routine_2
{
    &Em3a_Mv_atck00,    // RNO_INIT //
    &Em3a_Mv_atck10,    // EM3A_GRAB_HOLD //
    &Em3a_Mv_atck20     // EM3A_GRAB_LETGO //
};
static UCHAR atck_mset_tbl[4] =    // parts bleeding during the grab, indexed by Rnd() & 3
{
    0xC,    // 0 //
    9,      // 1 //
    9,      // 2 //
    0xC     // 3 //
};
static CODE_PTR move_wall_tbl[3] =    // indexed by Routine_2
{
    &Em3a_Mv_wall00,    // RNO_INIT //
    &Em3a_Mv_wall10,    // EM3A_WALL_CLING //
    &Em3a_Mv_wall20     // EM3A_WALL_DROP //
};
static CHAR wall_time_tbl[8] =    // frames added to the 150-frame wall cling, indexed by Rnd() & 7
{
    0,      // 0 //
    15,     // 1 //
    0,      // 2 //
    -15,    // 3 //
    0,      // 4 //
    15,     // 5 //
    0,      // 6 //
    -15     // 7 //
};
static CODE_PTR move_wallset_tbl[3] =    // indexed by Routine_2
{
    &Em3a_Mv_wallset00,    // RNO_INIT //
    &Em3a_Mv_wallset10,    // EM3A_WALL_CLING //
    &Em3a_Mv_wall20        // EM3A_WALL_DROP //
};
static CODE_PTR move_newfly_tbl[4] =    // indexed by Routine_2
{
    &Em3a_Mv_fly00,       // RNO_INIT //
    &Em3a_Mv_newfly10,    // EM3A_FLY_ARC //
    &Em3a_Mv_fly20,       // EM3A_FLY_TOUCHDOWN //
    &Em3a_Mv_newfly30     // EM3A_FLY_REST //
};
static CODE_PTR em3a_dmg_tbl[19] =    // indexed by the damage type in Routine_1, minus 1
{
    &Em3a_dmg_nml,      // 0 //
    &Em3a_dmg_nml,      // 1 //
    &Em3a_dmg_nml,      // 2 //
    &Em3a_dmg_nml,      // 3 //
    &Em3a_dmg_ftl,      // 4 //
    &Em3a_dmg_ftl,      // 5 //
    &Em3a_dmg_ftl,      // 6 //
    &Em3a_dmg_ftl,      // 7 //
    &Em3a_dmg_gnml,     // 8 //
    &Em3a_dmg_fire,     // 9 //
    &Em3a_dmg_H2SO4,    // 10 //
    &Em3a_dmg_ftl,      // 11 //
    &Em3a_dmg_nml,      // 12 //
    &Em3a_dmg_spark,    // 13 //
    &Em3a_dmg_combo,    // 14 //
    &Em3a_dmg_fire2,    // 15 //
    &Em3a_dmg_gnml,     // 16 //
    &Em3a_dmg_combo,    // 17 //
    &Em3a_dmg_gnml      // 18 //
};
static UCHAR dieblood_type_tbl[20] =    // blood_id_tbl row of a damage type, indexed by Routine_1 - 1
{
    0,      // 0 //
    0,      // 1 //
    0,      // 2 //
    0,      // 3 //
    1,      // 4 //
    1,      // 5 //
    1,      // 6 //
    1,      // 7 //
    3,      // 8 //
    3,      // 9 //
    9,      // 10 //
    1,      // 11 //
    1,      // 12 //
    0xB,    // 13 //
    0,      // 14 //
    3,      // 15 //
    3,      // 16 //
    0,      // 17 //
    3,      // 18 //
    0       // 19 //
};
static UCHAR dieblood_ofs_tbl[20] =    // fire_ofs_tbl row of a damage type (0 = blood on part 0), indexed by Routine_1 - 1
{
    0,      // 0 //
    0xC,    // 1 //
    0xC,    // 2 //
    0xC,    // 3 //
    0xC,    // 4 //
    0xC,    // 5 //
    0xC,    // 6 //
    0xC,    // 7 //
    0xC,    // 8 //
    0,      // 9 //
    0,      // 10 //
    0,      // 11 //
    0xC,    // 12 //
    0,      // 13 //
    0xC,    // 14 //
    0,      // 15 //
    0xC,    // 16 //
    0,      // 17 //
    0,      // 18 //
    0       // 19 //
};
static CODE_PTR dmg_ftl_tbl[4] =    // indexed by Routine_2
{
    &Em3a_dmg_ftl00,    // RNO_INIT //
    &Em3a_Mv_fly10,     // EM3A_FLY_ARC //
    &Em3a_Mv_fly20,     // EM3A_FLY_TOUCHDOWN //
    &Em3a_Mv_fly30      // EM3A_FLY_REST //
};
static CODE_PTR dmg_fire_tbl[4] =    // indexed by Routine_2
{
    &Em3a_dmg_fire00,    // RNO_INIT //
    &Em3a_dmg_fire10,    // EM3A_BURN_FALL //
    &Em3a_dmg_fire20,    // EM3A_BURN_GROUND //
    &Em3a_dmg_fire30     // EM3A_BURN_WALL //
};
static ULONG wing_rgb_tbl[3] =    // wing colours, indexed by Burn_cnt / 10
{
    0x1F1F1F,    // 0 //
    0x2F2F2F,    // 1 //
    0x3F3F3F     // 2 //
};
static CODE_PTR dmg_fire2_tbl[4] =    // indexed by Routine_2
{
    &Em3a_dmg_fire200,    // RNO_INIT //
    &Em3a_dmg_fire10,     // EM3A_BURN_FALL //
    &Em3a_dmg_fire20,     // EM3A_BURN_GROUND //
    &Em3a_dmg_fire30      // EM3A_BURN_WALL //
};
static CODE_PTR em3a_die_tbl[19] =    // indexed by the damage type in Routine_1, minus 1
{
    &Em3a_Die_nml,      // 0 //
    &Em3a_Die_nml,      // 1 //
    &Em3a_Die_nml,      // 2 //
    &Em3a_Die_nml,      // 3 //
    &Em3a_Die_gnml,     // 4 //
    &Em3a_Die_gnml,     // 5 //
    &Em3a_Die_gnml,     // 6 //
    &Em3a_Die_gnml,     // 7 //
    &Em3a_Die_gnml,     // 8 //
    &Em3a_Die_fire,     // 9 //
    &Em3a_Die_H2SO4,    // 10 //
    &Em3a_Die_nml,      // 11 //
    &Em3a_Die_nml,      // 12 //
    &Em3a_Die_spark,    // 13 //
    &Em3a_Die_nml,      // 14 //
    &Em3a_Die_fire,     // 15 //
    &Em3a_Die_gnml,     // 16 //
    &Em3a_Die_nml,      // 17 //
    &Em3a_Die_gnml      // 18 //
};
static CODE_PTR die_nml_tbl[3] =    // indexed by Routine_2
{
    &Em3a_Die_nml00,    // RNO_INIT //
    &Em3a_Die_nml10,    // EM3A_DIE_FALL //
    &Em3a_Die_nml20     // EM3A_DIE_SETTLE //
};
static CODE_PTR die_fire_tbl[3] =    // indexed by Routine_2
{
    &Em3a_Die_fire00,    // RNO_INIT //
    &Em3a_Die_nml10,     // EM3A_DIE_FALL //
    &Em3a_Die_nml20      // EM3A_DIE_SETTLE //
};
static UCHAR dmg_parts_rnd[4] =    // parts bleeding while the player is held, indexed by Rnd() & 3
{
    8,     // 0 //
    9,     // 1 //
    8,     // 2 //
    0xC    // 3 //
};
static CODE_PTR wing_move_tbl[3] =    // indexed by Wroutine_0
{
    &Em3a_Wing_dmg,     // 0 //
    &Em3a_Wing_cont,    // 1 //
    &Em3a_Wing_right    // 2 //
};
static BLOOD_PAL_TBL blood_id_tbl[14] =    // { Id, Type, Pal, Zoom } for Set_blood and Set_fire
{
    { 0,                    ESP_TYPE(1, 0), ESP_TYPE(0, 3), 0x2000 },    // 0 //
    { 0,                    ESP_TYPE(1, 0), ESP_TYPE(0, 3), 0x2800 },    // 1 //
    { 0,                    ESP_TYPE(1, 0), ESP_TYPE(0, 0), 0x1800 },    // 2 //
    { BLOOD_ID_ON_PART | 5, ESP_TYPE(4, 0), ESP_TYPE(0, 0), ONE    },    // 3 //
    { BLOOD_ID_ON_PART | 5, ESP_TYPE(1, 0), ESP_TYPE(0, 0), ONE    },    // 4 //
    { 0x20,                 ESP_TYPE(0, 0), ESP_TYPE(0, 0), 0x2800 },    // 5 //
    { 0x21,                 ESP_TYPE(0, 0), ESP_TYPE(0, 0), 0x2000 },    // 6 //
    { BLOOD_ID_ON_PART | 5, ESP_TYPE(4, 0), ESP_TYPE(0, 0), 0x1800 },    // 7 //
    { BLOOD_ID_ON_PART | 4, ESP_TYPE(7, 0), ESP_TYPE(0, 1), ONE    },    // 8 //
    { BLOOD_ID_ON_PART | 4, ESP_TYPE(7, 0), ESP_TYPE(0, 1), 0x1800 },    // 9 //
    { BLOOD_ID_ON_PART | 6, ESP_TYPE(0, 0), ESP_TYPE(0, 0), ONE    },    // 10 //
    { BLOOD_ID_ON_PART | 4, ESP_TYPE(4, 0), ESP_TYPE(0, 1), 0x2000 },    // 11 //
    { 0,                    ESP_TYPE(1, 0), ESP_TYPE(0, 1), 0x2800 },    // 12 //
    { BLOOD_ID_ON_PART | 5, ESP_TYPE(1, 0), ESP_TYPE(0, 0), 0x1800 }     // 13 //
};
static SHORT fire_ofs_tbl[72] =    // rows of part, x, y, z offset for Set_fire
{
    3, 0, 0, 0,              // 0 //
    3, -200, 0, -1400,       // 1 //
    3, 400, 0, -800,         // 2 //
    4, 0, 0, -500,           // 3 //
    5, 0, 0, 0,              // 4 //
    5, 200, 0, 1300,         // 5 //
    5, -300, 0, 900,         // 6 //
    6, 0, 0, 400,            // 7 //
    3, -600, -200, -1300,    // 8 //
    3, 500, -100, -1400,     // 9 //
    5, 700, -300, 1500,      // 10 //
    5, -400, -200, 1600,     // 11 //
    0, 0, -300, 0,           // 12 //
    0, 0, -290, 0,           // 13 //
    0, -500, -300, 600,      // 14 //
    0, -750, 50, -450,       // 15 //
    0, -900, -50, 200,       // 16 //
    0, -1000, 300, -700      // 17 //
};

VOID EM_MAIN(ENEMY_WORK* pEm)
{
    register EM3A_FREE* pFp;
    register ULONG d0;    // spark effect roll, 0-3

    pFp = (EM3A_FREE*)EmFree(pEm);

    if (!StopFlag(STOP_EM))
    {
        if (pEm->Damage_cnt & DAMAGE_CNT_MASK)
        {
            pEm->Damage_cnt--;
        }
        else
        {
            pFp->Old_dmg = 0;
        }

        if (pFp->No_fire)
        {
            pFp->No_fire--;
        }

        Em3a_routine_0[pEm->Routine_0](pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr);

        Em3a_Wing(pEm);

        if (pFp->Biri_cnt)
        {
            d0 = Rnd() & 3;
            if (d0)
            {
                Set_blood(pEm, d0 - 1, 10);
            }
            else
            {
                Set_fire(pEm, 10, Rnd() & 3);
                Set_fire(pEm, 10, (Rnd() & 3) | 4);
            }
            pFp->Biri_cnt--;
        }

        pEm->Be_flg &= ~EM_BE_HIT_PART_MASK;
        if (pFp->Jump_flg || pFp->On_wall)
        {
            pEm->Be_flg |= (EM_BE_HIT_PART1 | EM_BE_HIT_PART2);
        }
        else
        {
            pEm->Be_flg |= (EM_BE_HIT_PART0 | EM_BE_HIT_PART1);
        }

        Oba_ck_em(pEm);
        Sca_ck_em(pEm, SCA_EM);
    }
}

static VOID Em3a_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;
    register ULONG i;

    *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM3A_R1_WAIT, RNO_INIT);

    pEm->Be_flg |= (EM_BE_EFF_CLUT_LO | EM_BE_EFF_CLUT_HI);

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

    pEm->Life = SysFlag(SYS_EASY_MODE) ? 100 : 150;
    pEm->D_life_u = pEm->D_life_c = pEm->D_life_d = pEm->Life / 3;

    pEm->Be_flg |= (EM_BE_HIT_PART0 | EM_BE_HIT_PART1);

    Kage_work_set(&pEm->pKage_work, 0, 0x57807D0, 0, &pEm->Pos_x);

    pEm->pEnemy_ptr = (ENEMY_WORK*)&G.Player;
    pEm->Neck_flg = NECK_FLG_DISABLE;
    pEm->Neck_no = 0;

    pP_ptr = pEm->pSin_parts_ptr;
    PartsNeck(pP_ptr)->N_rot_y = 0;
    PartsNeck(pP_ptr)->N_rot_z = 0;
    PartsNeck(pP_ptr)->Add_dir_y = 8;
    PartsNeck(pP_ptr)->Add_dir_z = 0;
    PartsNeck(pP_ptr)->L_rot_y = 0x100;
    PartsNeck(pP_ptr)->L_rot_z = 0;

    pEm->nOba = 1;
    pEm->Atd[0].Ofs_x = 0;
    pEm->Atd[0].Ofs_y = -800;
    pEm->Atd[0].Ofs_z = 0;
    pEm->Atd[0].At_w = 800;
    pEm->Atd[0].At_d = 1400;
    pEm->Atd[0].At_h = 1000;
    pEm->Atd[0].W = 800;
    pEm->Atd[0].D = 1400;
    pEm->Eff_at_r = 900;
    Set_schit(pEm, 0);

    pP_ptr = pEm->pSin_parts_ptr + 13;
    for (i = 0; i < 4; i++, pP_ptr++)
    {
        pP_ptr->Be_flg |= EM3A_PARTS_BE_HIDDEN;
    }

    EF->Wing_flg = 1;
    EF->Esc_limit = 2;
    EF->Burn_cnt = 30;

    if (pEm->Type & TYPE_3A_WALL)
    {
        pEm->Routine_1 = EM3A_R1_WALLSET;
        SetMove(pEm, 8, 0, 0);
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);

        EF->On_wall = 1;
        EF->Jump_flg = 1;
        pEm->Sce_free0 = 0;
    }
    else
    {
        SetMove(pEm, 0, 0, 0);
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
    }
    G.pPldamage_Em[0x2A] = PLDAMAGE_EM;
}

static VOID Em3a_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Get_target_pl(pEm);

    if (EF->No_catch)
    {
        EF->No_catch--;
    }

    Em3a_move_tbl[pEm->Routine_1](pEm, Kan, Seq);

    EF->Rno1_stk = pEm->Routine_1;
    EF->Rno2_stk = pEm->Routine_2;
    EF->Rno3_stk = pEm->Routine_3;
    EF->Spdx_stk = pEm->Spd_x;
    EF->Spdy_stk = pEm->Spd_y;
    EF->Spdz_stk = pEm->Spd_z;

    if (G.Room_enemy_flg & ROOM_EF_05)
    {
        EF->No_catch = 60;
    }
}

static VOID Em3a_Move_taiki(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!pEm->Routine_2)
    {
        pEm->Routine_2 = EM3A_WAIT_COUNT;
        pEm->Timer0 = EF->Wait_short ? 20 : (Rnd() & 0x1F) + 30;
        EF->Wait_short = 0;
        SetMove(pEm, 0, 0, 15);
    }

    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);

    if (!--pEm->Timer0)
    {
        pEm->Routine_1 = EM3A_R1_SELECT;
        *(SHORT*)&pEm->Routine_2 = RNO_INIT;
    }
}

static VOID Em3a_Move_select(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register EM3A_FREE* pFp;
    register LONG dist;

    pFp = (EM3A_FREE*)EmFree(pEm);

    dist = pFp->Target_pl ? SplDist(pEm) : pEm->L_pl;

    if (dist >= 10001)
    {
        pFp->Fly_type = 0;
        pEm->Routine_1 = atck_rnd00[Rnd() & 7];
        if (!(pFp->Wing_flg & 1))
        {
            pEm->Routine_1 = EM3A_R1_WALK2;
        }

        pFp->Atck_ok = 1;
        pFp->Catch_ok = 0;
    }
    else if (dist >= 6001 || pFp->No_catch)
    {
        pFp->Fly_type = 1;
        pEm->Routine_1 = atck_rnd00[Rnd() & 7];
        if (!(pFp->Wing_flg & 1))
        {
            pEm->Routine_1 = EM3A_R1_WALK2;
        }

        pFp->Atck_ok = 1;
        pFp->Catch_ok = 0;
    }
    else
    {
        EF->Fly_type = 2;
        pEm->Routine_1 = EM3A_R1_TURN;
        if (pFp->Wing_flg & 1)
        {
            pEm->Routine_1 = atck_rnd01[Rnd() & 7];
        }

        pFp->Atck_ok = 0;
        pFp->Catch_ok = 1;
    }

    *(SHORT*)&pEm->Routine_2 = RNO_INIT;
    pEm->Cdir_x = 0;

    Ck_esc_set(pEm);

    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
}

static VOID Ck_esc_set(ENEMY_WORK* pEm)
{
    if (!(pEm->Type & TYPE_3A_NO_ESC))
    {
        if (EF->Dmg_set && (EF->Wing_flg & 1))
        {
            *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM3A_R1_ESCTURN, RNO_INIT);
        }
    }
}

static VOID Em3a_Move_fly(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    move_fly_tbl[pEm->Routine_2](pEm, Kan, Seq);

    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
    Em_seq_sound(pEm);
}

static VOID Em3a_Mv_fly00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    INT Ft;    // fly_spd_tbl row offset

    Ft = EF->Fly_type * 4;

    if (!pEm->Routine_3)
    {
        pEm->Routine_3 = EM3A_TAKEOFF_RISE;

        pEm->Spd_x = 0;
        pEm->Spd_y = -20;
        pEm->Spd_z = 0;
        pEm->Timer0 = fly_spd_tbl[Ft + 2];

        SetMove(pEm, 1, 0, 7);

        pEm->Cdir_x = 0;

        EF->Jump_flg = 1;
        pEm->Timer3 = 0;
        EF->Posx_stk = pEm->Pos_x;
        EF->Posz_stk = pEm->Pos_z;

        Set_under_smoke(pEm);
    }

    pEm->Spd_y -= 20;
    pEm->Pos_y += (pEm->Spd_y >> 4) - 54;
    if (pEm->Spd_y < fly_spd_tbl[Ft + 1])
    {
        pEm->Spd_x = fly_spd_tbl[Ft];
        *(SHORT*)&pEm->Routine_2 = SetActorSubState(EM3A_FLY_ARC, RNO_INIT);
        SetMove(pEm, EM3A_MOT_AIR, 0, 7);
    }
}

static VOID Set_under_smoke(ENEMY_WORK* pEm)
{
    Set_fire(pEm, EM3A_FIRE_GROUND | 6, 1);
    Set_fire(pEm, EM3A_FIRE_GROUND | 6, 8);
    Set_fire(pEm, EM3A_FIRE_GROUND | 6, 3);
    Set_fire(pEm, EM3A_FIRE_GROUND | 6, 10);
    Set_fire(pEm, EM3A_FIRE_GROUND | 6, 6);
    Set_fire(pEm, EM3A_FIRE_GROUND | 6, 7);
}

static VOID Em3a_Mv_fly10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PLAYER_WORK* pTg;

    pTg = EF->Target_pl ? (PLAYER_WORK*)G.pEnemy[1] : &G.Player;

    if (!pEm->Timer3 && EF->Atck_ok)
    {
        pEm->Cdir_y += Goto00_ck(pEm, pTg->Pos_x, pTg->Pos_z, 4);
        if ((pEm->Timer3 = Bodyatck_ck(pEm)))
        {
            pEm->Cdir_y += (Rnd() & 1) ? 0x80 : -0x80;
        }
    }

    pEm->Spd_y += pEm->Timer0;
    Add_speedXYZ(pEm, 0, 0);

    if (pEm->Spd_y >= 0)
    {
        if (pEm->Pos_y + 783 >= pEm->Ground)
        {
            *(SHORT*)&pEm->Routine_2 = SetActorSubState(EM3A_FLY_TOUCHDOWN, RNO_INIT);
            return;
        }
    }

    // the grab test checks the main player even when pTg is the sub-player
    if (__builtin_abs(pEm->Spd_y) < pEm->Timer0 * 2)
    {
        if (EF->Wall_ok)
        {
            if (pEm->Sca_info & SCA_HIT_SOLID)
            {
                pEm->Routine_1 = EM3A_R1_WALL;
                *(SHORT*)&pEm->Routine_2 = RNO_INIT;
            }
        }

        if (EF->Catch_ok)
        {
            if (Touch_ck_main(pEm, 0, 0x73A, 0x180))
            {
                pEm->Damage_cnt |= DAMAGE_CNT_HOLD;
                pTg->Damage_cnt |= DAMAGE_CNT_HOLD;
                pEm->Routine_1 = EM3A_R1_GRAB;
                *(SHORT*)&pEm->Routine_2 = RNO_INIT;
            }
        }
    }
}

static VOID Em3a_Mv_fly20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!pEm->Routine_3)
    {
        pEm->Routine_3 = EM3A_TOUCHDOWN_HOP;
        pEm->Pos_y = pEm->Ground;

        SetMove(pEm, 0, 0, 7);
        Set_under_smoke(pEm);
        pEm->Spd_y = -80;
        Snd_se_enem(7, pEm);
    }

    Add_speedXYZ(pEm, 0, 0);
    pEm->Spd_x -= 10;
    if (pEm->Spd_x < 11)
    {
        pEm->Spd_x = 5;
    }

    pEm->Spd_y += 30;
    if (pEm->Spd_y > 0 && pEm->Pos_y >= pEm->Ground)
    {
        pEm->Pos_y = pEm->Ground;
        *(SHORT*)&pEm->Routine_2 = SetActorSubState(EM3A_FLY_REST, RNO_INIT);
        EF->Jump_flg = 0;
        Snd_se_enem(7, pEm);
    }
}

static VOID Em3a_Mv_fly30(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!pEm->Routine_3)
    {
        pEm->Routine_3 = EM3A_REST_COUNT;

        pEm->Timer0 = (Rnd() & 0xF) + 15;
    }

    if (!--pEm->Timer0)
    {
        *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM3A_R1_SELECT, RNO_INIT);
        if (G.Player.Life < 0)
        {
            *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM3A_R1_WALK2, RNO_INIT);
        }
    }

    Ck_esc_set(pEm);
}

static VOID Em3a_Move_atck(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    move_atck_tbl[pEm->Routine_2](pEm, Kan, Seq);
}

static VOID Em3a_Mv_atck00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register LONG dist;
    register LONG limit;    // stand-off distance from the player

    *(SHORT*)&pEm->Routine_2 = SetActorSubState(EM3A_GRAB_HOLD, RNO_INIT);

    pEm->Be_flg |= EM_BE_DYING;
    pEm->Damage_cnt |= DAMAGE_CNT_HOLD;

    G.Player.pEnemy_ptr = pEm;
    *(LONG*)&G.Player.Routine_0 = PL_R0_EM_DAMAGE;
    G.Player.pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
    G.Player.pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
    G.Player.Damage_cnt |= DAMAGE_CNT_HOLD;

    SetMove(pEm, 9, 0, 15);

    dist = EF->Target_pl ? SplDist(pEm) : pEm->L_pl;
    limit = Cdir_ck(pEm, &G.Player) ? 500 : 1000;
    pEm->Spd_x = (dist - limit) / 26;
    pEm->Cdir_x = 0;
    EF->Stuck_cnt = 0;
}

static VOID Em3a_Mv_atck10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!pEm->Routine_3)
    {
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100))
        {
            pEm->Routine_3 = EM3A_HOLD_CLING;
            pEm->Timer0 = 20;
            pEm->Timer2 = 0;
            pEm->Timer3 = 20;
            SetMove(pEm, 10, 0, 0);
            JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
            G.Player.Routine_2 = EM3A_PLDM_SE_REQ;
        }
        Add_speedXZ(pEm, 0);
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x18);
        if (!(EF->Wing_flg & 1))
        {
            pEm->Pos_y -= 55;
        }
    }
    else
    {
        pEm->Timer0 -= Gacha_ch();
        if (pEm->Timer0 <= 0 || pEm->Timer3 <= 0)
        {
            *(SHORT*)&pEm->Routine_2 = SetActorSubState(EM3A_GRAB_LETGO, RNO_INIT);
            G.Player.Routine_1 = EM3A_PLDM_RELEASE;
            return;
        }

        if (!(Rnd() & 7))
        {
            Set_blood(pEm, atck_mset_tbl[Rnd() & 3], 2);
        }

        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
        Em_seq_sound(pEm);
        pEm->Pos_y += (pEm->Timer2++ & 2) ? 32 : -32;

        if (!(pEm->Timer2 & 3))
        {
            pEm->Timer3 -= EM3A_SUCK_DAMAGE;
            if (Pl_life_down(EM3A_SUCK_DAMAGE, 0) == 2)
            {
                Em3a_Pl_to_die(0);
                *(SHORT*)&pEm->Routine_2 = SetActorSubState(EM3A_GRAB_LETGO, RNO_INIT);
            }
        }
    }
}

static VOID Em3a_Mv_atck20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_3)
    {
    case RNO_INIT:
        pEm->Routine_3 = EM3A_LETGO_FALL;

        pEm->Damage_cnt &= ~DAMAGE_CNT_HOLD;

        pEm->Spd_x = -100;
        pEm->Spd_y = 40;

        pEm->Timer0 = pEm->Cdir_y;
        *(SCHAR*)&pEm->Timer2 = (Rnd() & 0x100) - 128;    // the low byte is -128 either way

        SetMove(pEm, EM3A_MOT_AIR, 0, 15);

    case EM3A_LETGO_FALL:
        if (pEm->Spd_y < 500)
        {
            pEm->Spd_y += 40;
        }

        pEm->Cdir_y += (SCHAR)pEm->Timer2;
        Add_speedXYZ(pEm, pEm->Timer0 - pEm->Cdir_y, 0);

        if (pEm->Spd_y >= 0)
        {
            if (pEm->Pos_y + 783 >= pEm->Ground)
            {
                pEm->Pos_y = pEm->Ground;
                pEm->Be_flg &= ~EM_BE_DYING;
                EF->Jump_flg = 0;
                Snd_se_enem(7, pEm);

                G.Room_enemy_flg &= ~ROOM_EF_05;

                if (EF->Wing_flg & 1)
                {
                    pEm->Routine_1 = EM3A_R1_SELECT;
                    *(SHORT*)&pEm->Routine_2 = RNO_INIT;
                    EF->No_catch = 120;
                    SetMove(pEm, EM3A_MOT_AIR, 0, 0);
                }
                else
                {
                    pEm->Routine_3 = EM3A_LETGO_REST;
                    pEm->Timer0 = 30;
                    SetMove(pEm, 0, 0, 0);
                }
            }
        }

        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
        break;

    case EM3A_LETGO_REST:
        if (!--pEm->Timer0)
        {
            pEm->Routine_1 = EM3A_R1_SELECT;
            *(SHORT*)&pEm->Routine_2 = RNO_INIT;
            EF->No_catch = 60;
        }
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
    }
}

static VOID Em3a_Move_turn(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PLAYER_WORK* pTg;
    register SHORT dir;    // turn step, 0 once facing the target

    pTg = EF->Target_pl ? (PLAYER_WORK*)G.pEnemy[1] : &G.Player;
    dir = Goto00_ck(pEm, pTg->Pos_x, pTg->Pos_z, 0x30);
    if (pTg->Life < 0)
    {
        dir = -dir;
    }

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        pEm->Routine_2 = EM3A_TURN_BURST_SET;
        EF->Turn_rate = dir;
        pEm->Timer1 = 60;
        pEm->Cdir_x = 0;

    case EM3A_TURN_BURST_SET:
        pEm->Routine_2 = EM3A_TURN_BURST;
        pEm->Timer0 = (Rnd() & 0xF) + 15;
        SetMove(pEm, 3, 0, 15);

    case EM3A_TURN_BURST:
        pEm->Cdir_y += (SCHAR)EF->Turn_rate;
        pEm->Cdir_x = body_rot_tbl[pEm->Timer0 & 7];
        if (!--pEm->Timer0)
        {
            pEm->Routine_2 = EM3A_TURN_PAUSE_SET;
        }
        break;

    case EM3A_TURN_PAUSE_SET:
        pEm->Routine_2 = EM3A_TURN_PAUSE;
        SetMove(pEm, 0, 0, 15);
        pEm->Timer0 = (Rnd() & 0xF) + 15;
        pEm->Cdir_x = 0;

    case EM3A_TURN_PAUSE:
        if (!--pEm->Timer0)
        {
            pEm->Routine_2 = EM3A_TURN_BURST_SET;
        }
    }

    if (!--pEm->Timer1 || !dir)
    {
        if ((EF->Wing_flg & 1) && G.Player.Life >= 0)
        {
            pEm->Routine_1 = EM3A_R1_NEWFLY;
        }
        else
        {
            pEm->Routine_1 = EM3A_R1_WALK2;
        }

        *(SHORT*)&pEm->Routine_2 = RNO_INIT;
    }

    if (!(EF->Wing_flg & 1) && !EF->No_catch)
    {
        if (Touch_ck_main(pEm, 0, 0x73A, 0x180))
        {
            pEm->Damage_cnt |= DAMAGE_CNT_HOLD;
            pTg->Damage_cnt |= DAMAGE_CNT_HOLD;
            pEm->Routine_1 = EM3A_R1_GRAB;
            *(SHORT*)&pEm->Routine_2 = RNO_INIT;
        }
    }

    Ck_esc_set(pEm);

    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
    Em_seq_sound(pEm);
}

static VOID Em3a_steer_update(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register EM3A_FREE* pFp;
    register SHORT dir;    // turn step, 0 once facing the target

    pFp = (EM3A_FREE*)EmFree(pEm);

    Root_ck(pEm, &G.Player.Pos_x, 0, 0);
    dir = Goto00_ck(pEm, pEm->Dest_x, pEm->Dest_z, (SCHAR)pFp->Turn_rate);
    pEm->Cdir_y += G.Player.Life >= 0 ? dir : -dir;
    pEm->Cdir_x = body_rot_tbl[(pEm->Timer0 >> 1) & 7];

    pEm->Spd_x = (pFp->Wing_flg & 1) ? 50 : 75;
    if (!MoveFlag(pEm, EM3A_SEQ_FULL_SPD))
    {
        pEm->Spd_x >>= 1;
    }

    Add_speedXZ(pEm, 0);
}

static VOID Em3a_Move_walk(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register EM3A_FREE* pFp;
    register LONG dist;
    register SHORT dir;    // never assigned; the !dir test reads it uninitialised

    pFp = (EM3A_FREE*)EmFree(pEm);
    dist = pFp->Target_pl ? SplDist(pEm) : pEm->L_pl;

    if (!pEm->Routine_2)
    {
        pEm->Routine_2 = EM3A_WALK_STEP;
        SetMove(pEm, 2, 0, 15);
        pEm->Spd_x = 50;
        pEm->Timer0 = (dist >> 1) / 50;
        pFp->Turn_rate = 16;
        pEm->Spd_y = pEm->Spd_z = 0;
        pEm->Cdir_x = 0;
    }

    Em3a_steer_update(pEm, Kan, Seq);

    if (!--pEm->Timer0 || !dir)
    {
        pEm->Routine_1 = EM3A_R1_NEWFLY;
        switch (pFp->Fly_type)
        {
        case 0:
            if (dist >= 10001)
            {
                pEm->Routine_1 = EM3A_R1_SELECT;
            }
            break;

        case 1:
            if (dist >= 6001)
            {
                pEm->Routine_1 = EM3A_R1_SELECT;
            }
            else
            {
                pFp->Atck_ok = 0;
                pFp->Catch_ok = 1;
            }
        }

        pFp->Fly_type++;
        *(SHORT*)&pEm->Routine_2 = RNO_INIT;
    }

    Ck_esc_set(pEm);

    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
    Em_seq_sound(pEm);
}

static VOID Em3a_Move_escturn(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PLAYER_WORK* pTg;

    pTg = EF->Target_pl ? (PLAYER_WORK*)G.pEnemy[1] : &G.Player;

    if (!pEm->Routine_2)
    {
        pEm->Routine_2 = EM3A_ESCTURN_TURN;
        pEm->Cdir_y &= ANGLE_MASK;
        pEm->Timer0 = Direction_ck(pEm->Pos_x, pEm->Pos_z, pTg->Pos_x, pTg->Pos_z);
        pEm->Timer0 += ANGLE_180;
        pEm->Timer0 = (pEm->Timer0 & 0xC00) + ((pEm->Timer0 & 0x200) << 1);
        pEm->Timer1 = __builtin_abs(pEm->Cdir_y - pEm->Timer0);
        *(SCHAR*)&pEm->Timer2 = (pEm->Cdir_y < pEm->Timer0) ? 48 : -48;
        if (pEm->Timer1 & ANGLE_180)
        {
            pEm->Timer1 = ANGLE_MASK - pEm->Timer1;
            pEm->Timer2 = -pEm->Timer2;
        }
        pEm->Timer3 = 0;
        SetMove(pEm, 3, 0, 15);
    }

    pEm->Cdir_y += (SCHAR)pEm->Timer2;
    pEm->Cdir_x = body_rot_tbl[pEm->Timer3++ & 7];
    pEm->Timer1 -= 0x30;
    if (pEm->Timer1 <= 0)
    {
        pEm->Cdir_y = pEm->Timer0;
        EF->Wall_ok = 1;
        pEm->Routine_1 = EM3A_R1_NEWFLY;
        *(SHORT*)&pEm->Routine_2 = RNO_INIT;
        EF->Fly_type = 1;
    }

    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
}

static VOID Em3a_Move_wall(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    move_wall_tbl[pEm->Routine_2](pEm, Kan, Seq);
}

static VOID Em3a_Mv_wall00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!pEm->Routine_3)
    {
        pEm->Routine_3 = EM3A_WALL_LANDING;
        SetMove(pEm, 5, 0, 15);
        Set_schit(pEm, 1);
        EF->On_wall = 1;
        pEm->Cdir_x = 0;
    }

    if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100))
    {
        *(SHORT*)&pEm->Routine_2 = SetActorSubState(EM3A_WALL_CLING, RNO_INIT);

        pEm->Be_flg |= EM_BE_FALLING;
        Set_schit(pEm, 1);

        pEm->Spd_x = 783;
        Add_speedXZ(pEm, 0);
        pEm->Cdir_z -= ANGLE_90;
        SetMove(pEm, 8, 0, 0);
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
    }
}

static VOID Em3a_Mv_wall10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!pEm->Routine_3)
    {
        pEm->Routine_3 = EM3A_CLING_WAIT;
        pEm->Timer0 = (SCHAR)wall_time_tbl[Rnd() & 7] + 150;
        EF->Dmg_set = 0;
    }

    if (!--pEm->Timer0 || EF->Dmg_set)
    {
        *(SHORT*)&pEm->Routine_2 = SetActorSubState(EM3A_WALL_DROP, RNO_INIT);
    }

    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
}

static VOID Em3a_Mv_wall20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register SHORT d0;    // Cdir_z, zeroed around Add_speedXYZ

    if (!pEm->Routine_3)
    {
        pEm->Routine_3 = EM3A_DROP_FALL;
        pEm->Spd_x = -70;
        pEm->Spd_y = 0;
        pEm->Timer0 = pEm->Cdir_y;
        *(SCHAR*)&pEm->Timer2 = (Rnd() & 1) ? 64 : -64;
        SetMove(pEm, EM3A_MOT_AIR, 0, 15);
    }

    if (pEm->Cdir_z < 0)
    {
        pEm->Cdir_z += 0x80;
    }
    else
    {
        pEm->Cdir_z = 0;
        EF->On_wall = 0;
    }
    pEm->Cdir_y += (SCHAR)pEm->Timer2;

    if (pEm->Spd_y < 500)
    {
        pEm->Spd_y += 10;
    }

    d0 = pEm->Cdir_z;
    pEm->Cdir_z = 0;
    Add_speedXYZ(pEm, pEm->Timer0 - pEm->Cdir_y, 0);
    pEm->Cdir_z = d0;

    if (pEm->Pos_y + 783 >= pEm->Ground)
    {
        pEm->Pos_y = pEm->Ground - 783;
        EF->Jump_flg = 0;
        Snd_se_enem(7, pEm);
        if (pEm->Cdir_z >= 0)
        {
            if (pEm->Routine_0 == EM_R0_MOVE)
            {
                pEm->Routine_1 = EM3A_R1_WAIT;
                *(SHORT*)&pEm->Routine_2 = RNO_INIT;
            }
            else
            {
                *(SHORT*)&pEm->Routine_2 = SetActorSubState(EM3A_BURN_GROUND, RNO_INIT);
            }

            pEm->Be_flg &= ~EM_BE_FALLING;
            Set_schit(pEm, 0);
            EF->Wall_ok = 0;
            EF->Dmg_set = 0;
            pEm->Pos_y = pEm->Ground;
            SetMove(pEm, 0, 0, 15);
        }
    }

    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
    Em_seq_sound(pEm);
}

static VOID Em3a_Move_ikaku(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    SVECTOR Sv;     // enemy position
    SVECTOR Sv2;    // random smoke offset
    MATRIX M;       // unused, reserves a stack slot

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        pEm->Routine_2 = EM3A_THREAT_HOVER;

        pEm->Spd_y = 0;
        EF->Jump_flg = 1;
        pEm->Timer1 = 6;
        pEm->Timer2 = 15;
        pEm->Timer3 = -8;
        SetMove(pEm, EM3A_MOT_AIR, 0, 15);

        pEm->Cdir_x = 0;
        Set_under_smoke(pEm);

    case EM3A_THREAT_HOVER:
        if (!pEm->Routine_3)
        {
            pEm->Pos_y -= 111;
            if (pEm->Pos_y <= pEm->Ground - 783)
            {
                pEm->Routine_3 = EM3A_THREAT_BOB;
            }
        }
        else
        {
            pEm->Pos_y += pEm->Timer3;
            if ((SCHAR)pEm->Timer2 == 15 || (SCHAR)pEm->Timer2 == 7)
            {
                Snd_se_enem(5, pEm);
            }
            if (!--*(SCHAR*)&pEm->Timer2)
            {
                pEm->Timer2 = 15;
                pEm->Timer3 *= -1;
                if (!--pEm->Timer1)
                {
                    pEm->Routine_2 = EM3A_THREAT_DESCEND;
                    SetMove(pEm, 0, 0, 15);
                }
            }
        }
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);

        if (pEm->Timer1 < 6)
        {
            Sv.vx = pEm->Pos_x;
            Sv.vy = pEm->Pos_y;
            Sv.vz = pEm->Pos_z;
            Sv2.vx = 0x400 - (Rnd() << 4);
            // includes Ground; Set_smoke adds it to Sv
            Sv2.vy = pEm->Ground - 50 - (Rnd() & 0x1F) * 8;
            Sv2.vz = (Rnd() << 4) - 0x600;
            Set_smoke(pEm, 5, &Sv, &Sv2);
        }
        break;

    case EM3A_THREAT_DESCEND:
        if (pEm->Pos_y < pEm->Ground)
        {
            pEm->Pos_y += 111;
        }

        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100))
        {
            pEm->Pos_y = pEm->Ground;
            EF->Jump_flg = 0;
            pEm->Routine_1 = EM3A_R1_SELECT;
            *(SHORT*)&pEm->Routine_2 = RNO_INIT;
        }
    }
}

static VOID Em3a_Move_walk2(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PLAYER_WORK* pTg;    // always the main player
    register EM3A_FREE* pFp;
    register LONG dist;
    register SHORT dir;           // turn step toward Dest

    pFp = (EM3A_FREE*)EmFree(pEm);
    pTg = &G.Player;
    dist = pFp->Target_pl ? SplDist(pEm) : pEm->L_pl;

    dir = Goto00_ck(pEm, pEm->Dest_x, pEm->Dest_z, (SCHAR)pFp->Turn_rate);

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        pEm->Routine_2 = EM3A_WALK2_STEP;
        SetMove(pEm, 3, 0, 15);
        pEm->Spd_x = 75;
        pEm->Timer0 = dist / 75;
        pEm->Timer1 = (Rnd() & 0xF) + 31;
        pFp->Turn_rate = 24;
        pEm->Spd_y = pEm->Spd_z = 0;
        pEm->Cdir_x = 0;

    case EM3A_WALK2_STEP:
        Root_ck(pEm, &pTg->Pos_x, 0, 0);
        pEm->Cdir_y += dir;
        pEm->Cdir_x = body_rot_tbl[(pEm->Timer0 >> 1) & 7];

        pEm->Spd_x = 75;
        if (!MoveFlag(pEm, EM3A_SEQ_FULL_SPD))
        {
            pEm->Spd_x = 37;
        }

        Add_speedXZ(pEm, 0);

        if (!--pEm->Timer1)
        {
            *(SHORT*)&pEm->Routine_2 = SetActorSubState(EM3A_WALK2_STOP, RNO_INIT);
            pEm->Timer1 = (Rnd() & 0x1F) + 15;
            pEm->Cdir_x = 0;
            SetMove(pEm, 0, 0, 15);
        }

        if (!--pEm->Timer0)
        {
            pEm->Routine_1 = EM3A_R1_TURN;
            *(SHORT*)&pEm->Routine_2 = RNO_INIT;
        }
        break;

    case EM3A_WALK2_STOP:
        if (!--pEm->Timer1 || dist < 3000)
        {
            *(SHORT*)&pEm->Routine_2 = SetActorSubState(EM3A_WALK2_STEP, RNO_INIT);
            pEm->Timer1 = (Rnd() & 0x1F) + 15;
            SetMove(pEm, 3, 0, 15);
        }
    }

    if (!pFp->No_catch && !(G.Room_enemy_flg & ROOM_EF_05))
    {
        if (Touch_ck_main(pEm, 0, 0x73A, 0x180))
        {
            pEm->Damage_cnt |= DAMAGE_CNT_HOLD;
            pTg->Damage_cnt |= DAMAGE_CNT_HOLD;
            pEm->Routine_1 = EM3A_R1_GRAB;
            *(SHORT*)&pEm->Routine_2 = RNO_INIT;
            G.Room_enemy_flg |= ROOM_EF_05;
        }
    }

    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
    Em_seq_sound(pEm);
}

static VOID Em3a_Move_wallset(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    move_wallset_tbl[pEm->Routine_2](pEm, Kan, Seq);
}

static VOID Em3a_Mv_wallset00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    *(SHORT*)&pEm->Routine_2 = SetActorSubState(EM3A_WALL_CLING, RNO_INIT);

    pEm->Cdir_x = 0;

    pEm->Be_flg |= EM_BE_FALLING;
    Set_schit(pEm, 1);

    pEm->Spd_x = 783;
    pEm->Spd_z = 0;
    Add_speedXZ(pEm, 0);
    pEm->Cdir_z = -ANGLE_90;
    SetMove(pEm, 8, 0, 0);
    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
}

static VOID Em3a_Mv_wallset10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!pEm->Routine_3)
    {
        pEm->Routine_3 = EM3A_CLING_WAIT;
        EF->Dmg_set = 0;
    }

    if (pEm->Sce_free0 || EF->Dmg_set)
    {
        *(SHORT*)&pEm->Routine_2 = SetActorSubState(EM3A_WALL_DROP, RNO_INIT);
    }

    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
}

static VOID Em3a_Move_newfly(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    move_newfly_tbl[pEm->Routine_2](pEm, Kan, Seq);

    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
    Em_seq_sound(pEm);
}

static VOID Em3a_Mv_newfly10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PLAYER_WORK* pTg;

    pTg = EF->Target_pl ? (PLAYER_WORK*)G.pEnemy[1] : &G.Player;

    if (!pEm->Timer3 && EF->Atck_ok)
    {
        pEm->Cdir_y += Goto00_ck(pEm, pTg->Pos_x, pTg->Pos_z, 4);
        if ((pEm->Timer3 = Bodyatck_ck(pEm)))
        {
            pEm->Cdir_y += (Rnd() & 1) ? 0x80 : -0x80;
        }
    }

    pEm->Spd_y += pEm->Timer0;
    Add_speedXYZ(pEm, 0, 0);

    switch (pEm->Routine_3)
    {
    case RNO_INIT:
        if (pEm->Spd_y >= 0)
        {
            pEm->Routine_3 = EM3A_SWOOP_FALL;
            EF->Em_keep = (pEm->Pos_y - pEm->Ground) >> 1;
        }
        break;

    case EM3A_SWOOP_FALL:
        // compares half of Pos_y - Ground at the apex with the absolute Pos_y
        if (pEm->Pos_y >= EF->Em_keep)
        {
            pEm->Routine_3 = EM3A_SWOOP_PULLUP;
            pEm->Timer0 = -pEm->Timer0;
        }
        break;

    case EM3A_SWOOP_PULLUP:
        if (pEm->Pos_y + 195 >= pEm->Ground)
        {
            *(SHORT*)&pEm->Routine_2 = SetActorSubState(EM3A_FLY_TOUCHDOWN, RNO_INIT);
            return;
        }
        if (pEm->Spd_y <= pEm->Timer0)
        {
            pEm->Routine_3 = EM3A_SWOOP_SINK;
            pEm->Spd_y = __builtin_abs(pEm->Timer0);
            pEm->Timer0 = 0;
        }
        break;

    case EM3A_SWOOP_SINK:
        if (pEm->Pos_y + 195 >= pEm->Ground)
        {
            *(SHORT*)&pEm->Routine_2 = SetActorSubState(EM3A_FLY_TOUCHDOWN, RNO_INIT);
            return;
        }
    }

    if (__builtin_abs(pEm->Spd_y) < pEm->Timer0 * 2 && pEm->Routine_3 < EM3A_SWOOP_PULLUP)
    {
        if (EF->Wall_ok)
        {
            if (pEm->Sca_info & SCA_HIT_SOLID)
            {
                pEm->Routine_1 = EM3A_R1_WALL;
                *(SHORT*)&pEm->Routine_2 = RNO_INIT;
            }
        }

        if (EF->Catch_ok)
        {
            if (Touch_ck_main(pEm, 0, 0x73A, 0x180))
            {
                pEm->Damage_cnt |= DAMAGE_CNT_HOLD;
                pTg->Damage_cnt |= DAMAGE_CNT_HOLD;
                pEm->Routine_1 = EM3A_R1_GRAB;
                *(SHORT*)&pEm->Routine_2 = RNO_INIT;
            }
        }
    }
}

static VOID Em3a_Mv_newfly30(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_3)
    {
    case RNO_INIT:
        pEm->Routine_3 = EM3A_LAND_RUN;

        pEm->Timer0 = 15;
        SetMove(pEm, 3, 0, 7);
        pEm->Spd_z = 0;
        if (__builtin_abs(pEm->Pos_x - EF->Posx_stk) < 800 && __builtin_abs(pEm->Pos_z - EF->Posz_stk) < 800)
        {
            if (++EF->Stuck_cnt >= 3)
            {
                *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM3A_R1_WALK3, RNO_INIT);
                return;
            }
        }
        else
        {
            EF->Stuck_cnt = 0;
        }

    case EM3A_LAND_RUN:
        pEm->Spd_x = 75;
        if (!MoveFlag(pEm, EM3A_SEQ_FULL_SPD))
        {
            pEm->Spd_x = 37;
        }

        Add_speedXZ(pEm, 0);
        if (!--pEm->Timer0 || (pEm->Sca_info & SCA_HIT_SOLID))
        {
            pEm->Routine_3 = EM3A_LAND_PAUSE;
            SetMove(pEm, 0, 0, 7);
            pEm->Timer0 = (Rnd() & 0xF) + 15;
        }
        Em_seq_sound(pEm);
        break;

    case EM3A_LAND_PAUSE:
        if (!--pEm->Timer0)
        {
            *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM3A_R1_SELECT, RNO_INIT);
            if (G.Player.Life < 0)
            {
                *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM3A_R1_WALK2, RNO_INIT);
            }
        }
    }

    Ck_esc_set(pEm);
}

static VOID Em3a_Move_walk3(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register EM3A_FREE* pFp;
    register LONG dist;

    pFp = (EM3A_FREE*)EmFree(pEm);
    dist = pFp->Target_pl ? SplDist(pEm) : pEm->L_pl;

    if (!pEm->Routine_2)
    {
        pEm->Routine_2 = EM3A_WALK_STEP;
        SetMove(pEm, 2, 0, 15);
        pEm->Spd_x = 50;
        pEm->Timer0 = 450;
        pFp->Turn_rate = 16;
        pEm->Spd_y = pEm->Spd_z = 0;
        pEm->Cdir_x = 0;
        pFp->Stuck_cnt = 0;
    }

    Em3a_steer_update(pEm, Kan, Seq);

    if (!--pEm->Timer0 || dist < 1700)
    {
        pEm->Routine_1 = EM3A_R1_SELECT;
        *(SHORT*)&pEm->Routine_2 = RNO_INIT;
    }

    Ck_esc_set(pEm);

    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
    Em_seq_sound(pEm);
}

static VOID Em3a_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    pEm->Cdir_x = 0;

    em3a_dmg_tbl[pEm->Routine_1 - 1](pEm, Kan, Seq);
}

static VOID Em3a_dmg_nml(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register EM3A_FREE* pFp;

    pFp = (EM3A_FREE*)EmFree(pEm);

    if (dieblood_ofs_tbl[pEm->Routine_1 - 1] && !EF->On_wall)
    {
        Set_fire(pEm, dieblood_type_tbl[pEm->Routine_1 - 1], dieblood_ofs_tbl[pEm->Routine_1 - 1]);
    }
    else
    {
        Set_blood(pEm, 0, dieblood_type_tbl[pEm->Routine_1 - 1]);
    }

    if (!pFp->No_snd)
    {
        Snd_se_enem(3, pEm);
    }

    pFp->No_snd = 0;
    Esc_dmg_ck(pEm);
    EF->Old_dmg = pEm->Routine_1;

    *(LONG*)&pEm->Routine_0 = (pFp->Rno3_stk << 24) + ((pFp->Rno2_stk << 16) + (pFp->Rno1_stk << 8) + EM_R0_MOVE);
    pEm->Spd_x = pFp->Spdx_stk;
    pEm->Spd_y = pFp->Spdy_stk;
    pEm->Spd_z = pFp->Spdz_stk;

    Em3a_move_tbl[pEm->Routine_1](pEm, Kan, Seq);

    pFp->Rno1_stk = pEm->Routine_1;
    pFp->Rno2_stk = pEm->Routine_2;
    pFp->Rno3_stk = pEm->Routine_3;
    pFp->Spdx_stk = pEm->Spd_x;
    pFp->Spdy_stk = pEm->Spd_y;
    pFp->Spdz_stk = pEm->Spd_z;
}

static VOID Esc_dmg_ck(ENEMY_WORK* pEm)
{
    register ULONG max;    // full life: 100 easy, 150 normal

    if (EF->On_wall)
    {
        EF->Dmg_set = 1;
    }

    max = SysFlag(SYS_EASY_MODE) ? 100 : 150;

    if (EF->Esc_limit && !EF->Dmg_set && (EF->Wing_flg & 1))
    {
        if (pEm->Life < (EF->Esc_limit * max) / 3)
        {
            EF->Dmg_set = 1;
            EF->Esc_limit--;
        }
    }
}

static VOID Em3a_dmg_ftl(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    dmg_ftl_tbl[pEm->Routine_2](pEm, Kan, Seq);

    if (pEm->Routine_2)
    {
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
    }

    EF->Spdx_stk = pEm->Spd_x;
    EF->Spdy_stk = pEm->Spd_y;
    EF->Spdz_stk = pEm->Spd_z;
}

static VOID Em3a_dmg_ftl00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Snd_se_enem(3, pEm);
    EF->Stuck_cnt = 0;

    if (!EF->Jump_flg)
    {
        EF->Wroutine_0 = 0;
        EF->Wroutine_1 = 0;
        SetMove(pEm, 3, 0, 0);
        EF->Wing_flg |= 0x80;
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
        *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM3A_R1_WAIT, RNO_INIT);
        EF->Wait_short = 1;
        EF->No_catch = 0;
        EF->Rno1_stk = pEm->Routine_1;
        EF->Rno2_stk = pEm->Routine_2;
        EF->Rno3_stk = pEm->Routine_3;
    }
    else if (EF->On_wall)
    {
        Em3a_dmg_nml(pEm, Kan, Seq);
    }
    else
    {
        pEm->Routine_2 = EM3A_FLY_ARC;
        if (!EF->No_snd)
        {
            Snd_se_enem(3, pEm);
        }

        EF->No_snd = 0;
        Set_blood(pEm, 0, dieblood_type_tbl[pEm->Routine_1 - 1]);

        Dmg_ftl00_0(pEm, Kan, Seq);
    }
}

static VOID Dmg_ftl00_0(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PLAYER_WORK* pTg;

    pTg = EF->Target_pl ? (PLAYER_WORK*)G.pEnemy[1] : &G.Player;

    pEm->Spd_x = 0;
    pEm->Spd_y = EF->Spdy_stk;
    pEm->Spd_z = EF->Spdz_stk;
    if (pEm->Spd_y < 0)
    {
        pEm->Spd_y = 40;
    }

    pEm->Timer0 = 40;
    Goto00(pEm, pTg->Pos_x, pTg->Pos_z, -0x100);

    EF->Atck_ok = 0;
    EF->Catch_ok = 0;
    EF->Wall_ok = 0;

    Esc_dmg_ck(pEm);
    EF->Old_dmg = pEm->Routine_1;

    if (pEm->Move_no != EM3A_MOT_AIR)
    {
        SetMove(pEm, EM3A_MOT_AIR, 0, 15);
    }

    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
    EF->No_snd = 0;
}

static VOID Em3a_dmg_combo(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Set_blood(pEm, (Rnd() + 1) & 1, 0);
    Em3a_dmg_nml(pEm, Kan, Seq);
}

static VOID Em3a_dmg_gnml(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!pEm->Routine_2)
    {
        Set_blood(pEm, 0, 7);
        Em3a_dmg_ftl00(pEm, Kan, Seq);
    }
    else
    {
        dmg_ftl_tbl[pEm->Routine_2](pEm, Kan, Seq);
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
    }
}

static VOID Em3a_dmg_fire(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    dmg_fire_tbl[pEm->Routine_2](pEm, Kan, Seq);

    if (pEm->Routine_2 != EM3A_BURN_WALL)
    {
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
    }

    EF->Spdx_stk = pEm->Spd_x;
    EF->Spdy_stk = pEm->Spd_y;
    EF->Spdz_stk = pEm->Spd_z;
}

static VOID Em3a_dmg_fire00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register ULONG i;
    register PARTS_W* pP_ptr;

    Snd_se_enem(3, pEm);
    EF->Old_dmg = pEm->Routine_1;

    if (!(EF->Wing_flg & 1))
    {
        pEm->Routine_1 = ITEM_07;
        Set_blood(pEm, 0, 3);
    }
    else
    {
        pEm->Damage_cnt |= DAMAGE_CNT_HOLD;

        if ((SCHAR)(EF->Burn_cnt -= 15) < 0)
        {
            EF->Burn_cnt = 0;
        }

        // reached only with Burn_cnt 0, so the colour is wing_rgb_tbl[0]
        if (!*(SCHAR*)&EF->Burn_cnt)
        {
            for (i = 3; i < 7; i++)
            {
                pP_ptr = pEm->pSin_parts_ptr + i;
                pP_ptr->Poly_rgb = wing_rgb_tbl[(SCHAR)EF->Burn_cnt / 10];
            }
        }

        if (!EF->Jump_flg)
        {
            *(SHORT*)&pEm->Routine_2 = SetActorSubState(EM3A_BURN_GROUND, RNO_INIT);
        }
        else if (EF->On_wall)
        {
            *(SHORT*)&pEm->Routine_2 = SetActorSubState(EM3A_BURN_WALL, RNO_INIT);
        }
        else
        {
            *(SHORT*)&pEm->Routine_2 = SetActorSubState(EM3A_BURN_FALL, RNO_INIT);

            Dmg_ftl00_0(pEm, Kan, Seq);
        }
    }
}

static VOID Em3a_dmg_fire10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Em3a_Mv_fly10(pEm, Kan, Seq);
    Set_fire(pEm, 3, Rnd() & 7);
}

static VOID Em3a_dmg_fire20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register ULONG i;
    register PARTS_W* pP_ptr;    // wing parts 3-6, then source parts 13-16
    register PARTS_W* pQ_ptr;    // wing parts 3-6 receiving the model data
    register EM3A_FREE* pFp;

    pFp = (EM3A_FREE*)EmFree(pEm);

    switch (pEm->Routine_3)
    {
    case RNO_INIT:
        pEm->Routine_3 = EM3A_BURN_SHRINK;
        SetMove(pEm, 0, 0, 0);

        pEm->Pos_y = pEm->Ground;

        EF->Wroutine_0 = 1;
        EF->Wroutine_1 = 0;
        EF->Wing_flg |= 0x80;

        if (!*(SCHAR*)&EF->Burn_cnt)
        {
            for (i = 3; i < 7; i++)
            {
                pP_ptr = pEm->pSin_parts_ptr + i;
                pP_ptr->Be_flg |= EM3A_PARTS_BE_SIZE_SCALE;
                pP_ptr->Size_x = pP_ptr->Size_y = pP_ptr->Size_z = 0xFFF;
            }
            pFp->Fire_cnt = 32;
        }

    case EM3A_BURN_SHRINK:
        for (i = 3; i < 7; i++)
        {
            pP_ptr = pEm->pSin_parts_ptr + i;
            pP_ptr->Size_x -= 0x80;
            pP_ptr->Size_y -= 0x80;
            pP_ptr->Size_z -= 0x80;
        }

        if (pP_ptr->Size_x <= 0x400)
        {
            pEm->Routine_3 = EM3A_BURN_END;
        }

        break;

    case EM3A_BURN_END:
        if (!*(SCHAR*)&EF->Burn_cnt)
        {
            pP_ptr = pEm->pSin_parts_ptr + 13;
            pQ_ptr = pEm->pSin_parts_ptr + 3;
            for (i = 0; i < 4; i++, pP_ptr++, pQ_ptr++)
            {
                pQ_ptr->Be_flg &= ~EM3A_PARTS_BE_SIZE_SCALE;
                pQ_ptr->pTmd = pP_ptr->pTmd;
                pQ_ptr->pTmd2 = pP_ptr->pTmd2;
                pQ_ptr->pPacket = pP_ptr->pPacket;
                pQ_ptr->pPacket2 = pP_ptr->pPacket2;
                pQ_ptr->Poly_rgb = pP_ptr->Poly_rgb;
            }
            EF->Wing_flg = 0;
        }
        else
        {
            EF->Fire_cnt = 16;
        }

        EF->Wing_flg &= 0x7F;
        pEm->Damage_cnt &= ~DAMAGE_CNT_HOLD;
        *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM3A_R1_SELECT, RNO_INIT);
        pFp->Rno1_stk = pEm->Routine_1;
        pFp->Rno2_stk = pEm->Routine_2;
        pFp->Rno3_stk = pEm->Routine_3;
    }
}

static VOID Em3a_dmg_fire30(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Em3a_Mv_wall20(pEm, Kan, Seq);
    Set_fire(pEm, 3, Rnd() & 7);
}

static VOID Em3a_dmg_H2SO4(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!pEm->Routine_2)
    {
        Set_fire(pEm, 8, Rnd() & 3);
        Set_fire(pEm, 8, (Rnd() & 3) | 4);
        Em3a_dmg_ftl00(pEm, Kan, Seq);
    }
    else
    {
        dmg_ftl_tbl[pEm->Routine_2](pEm, Kan, Seq);
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
    }
}

static VOID Em3a_dmg_spark(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!pEm->Routine_2)
    {
        Em3a_dmg_ftl00(pEm, Kan, Seq);
        EF->Biri_cnt = 20;
    }
    else
    {
        dmg_ftl_tbl[pEm->Routine_2](pEm, Kan, Seq);
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
    }
}

static VOID Em3a_dmg_fire2(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    dmg_fire2_tbl[pEm->Routine_2](pEm, Kan, Seq);

    if (pEm->Routine_2 != EM3A_BURN_WALL)
    {
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
    }

    EF->Spdx_stk = pEm->Spd_x;
    EF->Spdy_stk = pEm->Spd_y;
    EF->Spdz_stk = pEm->Spd_z;
}

static VOID Em3a_dmg_fire200(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register ULONG i;
    register PARTS_W* pP_ptr;

    if (pEm->Routine_1 == EF->Old_dmg)
    {
        EF->No_snd = 1;
    }

    if ((SCHAR)(EF->Burn_cnt -= 6) < 0)
    {
        EF->Burn_cnt = 0;
    }

    if (!(EF->Wing_flg & 1) || *(SCHAR*)&EF->Burn_cnt)
    {
        if (!EF->No_fire)
        {
            Set_fire(pEm, 3, Rnd() & 7);
            EF->No_fire = 15;
        }
        Em3a_dmg_nml(pEm, Kan, Seq);
    }
    else
    {
        pEm->Damage_cnt |= DAMAGE_CNT_HOLD;
        EF->Old_dmg = pEm->Routine_1;

        if (!*(SCHAR*)&EF->Burn_cnt)
        {
            for (i = 3; i < 7; i++)
            {
                pP_ptr = pEm->pSin_parts_ptr + i;
                pP_ptr->Poly_rgb = wing_rgb_tbl[(SCHAR)EF->Burn_cnt / 10];
            }
        }

        if (!EF->No_snd)
        {
            Snd_se_enem(3, pEm);
        }

        EF->No_snd = 0;
        if (!EF->Jump_flg)
        {
            *(SHORT*)&pEm->Routine_2 = SetActorSubState(EM3A_BURN_GROUND, RNO_INIT);
        }
        else if (EF->On_wall)
        {
            *(SHORT*)&pEm->Routine_2 = SetActorSubState(EM3A_BURN_WALL, RNO_INIT);
        }
        else
        {
            *(SHORT*)&pEm->Routine_2 = SetActorSubState(EM3A_BURN_FALL, RNO_INIT);

            Dmg_ftl00_0(pEm, Kan, Seq);
        }
    }
}

static VOID Em3a_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    pEm->Cdir_x = 0;

    em3a_die_tbl[pEm->Routine_1 - 1](pEm, Kan, Seq);

    Em_dead_flg_on(pEm);
}

static VOID Em3a_Die_nml(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    die_nml_tbl[pEm->Routine_2](pEm, Kan, Seq);
}

static VOID Em3a_Die_nml00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Set_blood(pEm, 0, dieblood_type_tbl[pEm->Routine_1 - 1]);
    Snd_se_enem(6, pEm);

    if (!EF->Jump_flg)
    {
        *(SHORT*)&pEm->Routine_2 = SetActorSubState(EM3A_DIE_SETTLE, RNO_INIT);
        Em3a_Die_nml20(pEm, Kan, Seq);
    }
    else
    {
        if (EF->On_wall)
        {
            pEm->Cdir_z = 0;
            Set_schit(pEm, 0);
        }

        *(SHORT*)&pEm->Routine_2 = SetActorSubState(EM3A_DIE_FALL, RNO_INIT);

        Dmg_ftl00_0(pEm, Kan, Seq);
    }
}

static VOID Em3a_Die_nml10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Em3a_Mv_fly10(pEm, Kan, Seq);
    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
}

static VOID Em3a_Die_nml20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!pEm->Routine_3)
    {
        pEm->Routine_3 = EM3A_SETTLE_MOTION;
        pEm->Pos_y = pEm->Ground;
        SetMove(pEm, 7, 0, 15);
    }

    if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100))
    {
        *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_DEAD, RNO_INIT, RNO_INIT);
    }
}

static VOID Em3a_Die_gnml(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;
    register ULONG i;
    register ULONG Dmg;    // damage type, Routine_1

    Dmg = pEm->Routine_1;

    if (!pEm->Routine_2)
    {
        if (Dmg == ITEM_09)
        {
            Set_blood(pEm, 0, 4);
        }

        Set_blood(pEm, 2, 1);
        if (pEm->Damage_no < 3 || Dmg != ITEM_09)
        {
            if (Dmg == ITEM_09 || Dmg == ITEM_17 || Dmg == ITEM_19)
            {
                for (i = 0; i < 13; i++)
                {
                    pP_ptr = pEm->pSin_parts_ptr + i;
                    pP_ptr->Poly_rgb = 0x502040;
                }
                Set_blood(pEm, 0, 13);
            }

            pP_ptr = pEm->pSin_parts_ptr + 2;
            pP_ptr->Be_flg |= PARTS_BE_BIT1 | PARTS_BE_BOMB | PARTS_BE_KEEP_WORKM | EM3A_PARTS_BE_SIZE_SCALE;
            PartsBomb(pP_ptr)->V0_x = pEm->Cdir_y;
            PartsBomb(pP_ptr)->Cnt0 = 0;
            PartsBomb(pP_ptr)->V0_z = -30;
            PartsBomb(pP_ptr)->V0_y = -20;
            PartsBomb(pP_ptr)->G = 2;
            PartsBomb(pP_ptr)->Gxz = -5;
            pP_ptr->Poly_rgb = 0x101010;
            pP_ptr->Size_x = 0xC00;
            pP_ptr->Size_y = 0xC00;
            pP_ptr->Size_z = 0xC00;

            for (i = 14; i < 18; i++)
            {
                Set_fire(pEm, 1, i);
                Set_fire(pEm, 12, i);
            }
        }
        Em3a_Die_nml00(pEm, Kan, Seq);
    }
    else
    {
        die_nml_tbl[pEm->Routine_2](pEm, Kan, Seq);
    }
}

static VOID Em3a_Die_fire(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    die_fire_tbl[pEm->Routine_2](pEm, Kan, Seq);
}

static VOID Em3a_Die_fire00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;
    register ULONG i;

    if (EF->Wing_flg & 1)
    {
        for (i = 0; i < 4; i++)
        {
            Set_fire(pEm, 4, Rnd() & 7);
            Set_fire(pEm, 3, Rnd() & 7);
        }
    }

    for (i = 0; i < 4; i++)
    {
        Set_fire(pEm, 4, i + 12);
    }

    for (i = 0; i < 13; i++)
    {
        pP_ptr = pEm->pSin_parts_ptr + i;
        pP_ptr->Poly_rgb = 0x3F3F3F;
    }

    Em3a_Die_nml00(pEm, Kan, Seq);
}

static VOID Em3a_Die_H2SO4(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;
    register ULONG i;

    if (!pEm->Routine_2)
    {
        Set_fire(pEm, 8, Rnd() & 3);
        Set_fire(pEm, 8, (Rnd() & 3) | 4);
        Set_fire(pEm, 9, Rnd() & 3);
        Set_fire(pEm, 9, (Rnd() & 3) | 4);

        for (i = 0; i < 13; i++)
        {
            pP_ptr = pEm->pSin_parts_ptr + i;
            pP_ptr->Be_flg |= EM3A_PARTS_BE_SIZE_SCALE;
            pP_ptr->Poly_rgb = 0x301040;
            pP_ptr->Size_x = ONE;
            pP_ptr->Size_y = ONE;
            pP_ptr->Size_z = ONE;
        }

        pP_ptr = pEm->pSin_parts_ptr + 1;
        pP_ptr->Be_flg |= EM3A_PARTS_BE_RYU;
        PartsRyu(pP_ptr)->Gt3_y = 0;
        PartsRyu(pP_ptr)->Gt4_y = 0;
        PartsRyu(pP_ptr)->R_timer = 30;
        PartsRyu(pP_ptr)->Gt3_gy = 30;
        PartsRyu(pP_ptr)->Gt4_gy = 30;

        Em3a_Die_nml00(pEm, Kan, Seq);
    }
    else
    {
        die_nml_tbl[pEm->Routine_2](pEm, Kan, Seq);
    }

    if (EF->Wing_flg)
    {
        for (i = 3; i < 7; i++)
        {
            pP_ptr = pEm->pSin_parts_ptr + i;
            if (pP_ptr->Size_x > 0xC00)
            {
                pP_ptr->Size_x -= 0x40;
                pP_ptr->Size_y -= 0x40;
                pP_ptr->Size_z -= 0x40;
            }
        }
    }
}

static VOID Em3a_Die_spark(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;
    register ULONG i;

    if (!pEm->Routine_2)
    {
        Set_blood(pEm, 2, 11);
        EF->Biri_cnt = 45;
        for (i = 0; i < 13; i++)
        {
            pP_ptr = pEm->pSin_parts_ptr + i;
            pP_ptr->Poly_rgb = 0x3F3F4F;
        }
        Em3a_Die_nml00(pEm, Kan, Seq);
    }
    else
    {
        die_nml_tbl[pEm->Routine_2](pEm, Kan, Seq);
    }
}

static VOID Em3a_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
}

static VOID Em3a_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!pEm->Routine_1)
    {
        pEm->Routine_1 = EM3A_DEAD_DONE;
        pEm->Be_flg |= (EM_BE_DYING | EM_BE_OBJ_INTERACT);
        G.Room_enemy_flg &= ~ROOM_EF_05;
    }
    Em3a_kage_move(pEm);
}

static VOID Em3a_kage_move(ENEMY_WORK* pEm)
{
    register KAGE_WORK* pKage;

    pKage = (KAGE_WORK*)pEm->pKage_work;

    switch (EF->Kage_routine)
    {
    case 0:
        EF->Kage_routine = 1;
        *(LONG*)&pKage->Prim[0].r0 &= 0xFF000000;
        *(LONG*)&pKage->Prim[0].r0 |= 0xAF4FAF;
        *(LONG*)&pKage->Prim[1].r0 &= 0xFF000000;
        *(LONG*)&pKage->Prim[1].r0 |= 0xAF4FAF;
        pEm->Timer3 = 90;

    case 1:
        pKage->Half_x += 10;
        pKage->Half_z += 14;
        if (!--pEm->Timer3)
        {
            EF->Kage_routine = 2;
        }
        break;

    case 2:    // empty, kept for the switch layout
        break;
    }
}

VOID PLDAMAGE_EM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_1)
    {
    case EM3A_PLDM_START:
        pEm->Routine_1 = EM3A_PLDM_HOLD_IN;
        SetMove(pEm, 1, 0, 15);
        pEm->Neck_flg |= NECK_FLG_DISABLE;
        Pad_vib_set0(10, 0);
        Pad_vib_set1(30, 150, 0);

    case EM3A_PLDM_HOLD_IN:
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100))
        {
            pEm->Routine_1 = EM3A_PLDM_HELD;
            SetMove(pEm, 2, 0, 15);
        }
        break;

    case EM3A_PLDM_HELD:
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
        if (!(Rnd() & 7))
        {
            Set_blood(pEm, dmg_parts_rnd[Rnd() & 3], 2);
            Pad_vib_set0((Rnd() & 3) + 3, Rnd() & 3);
            Pad_vib_set1((Rnd() & 3) + 2, 250, Rnd() & 3);
            Pad_vib_set0((Rnd() & 3) + 3, (Rnd() & 3) + 3);
            Pad_vib_set1((Rnd() & 3) + 2, 250, (Rnd() & 3) + 3);
        }
        break;

    case EM3A_PLDM_RELEASE:
        pEm->Routine_1 = EM3A_PLDM_RELEASING;
        SetMove(pEm, 3, 0, 15);
        Pad_vib_set1(3, 120, 0);
        ((CODE_PTR)Pad_vib_set1)(10, 120, 0, 3);    // called with a 4th argument

    case EM3A_PLDM_RELEASING:
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100))
        {
            pEm->Neck_flg &= ~NECK_FLG_DISABLE;
            pEm->Damage_cnt &= ~DAMAGE_CNT_HOLD;
            pEm->Be_flg &= ~(EM_BE_DYING | EM_BE_OBJ_INTERACT);

            *(LONG*)&pEm->Routine_0 = SetActorState(PL_R0_MOVE, PL_R1_MV_STAND, RNO_INIT);
        }
    }

    if (pEm->Routine_2)
    {
        pEm->Routine_2 = RNO_INIT;
        SoundEffect(SE_BANK_CORE, SOUND_CORE_PL2, SE_3D, &pEm->Pos_x);
    }
}

static VOID Wing_set(ENEMY_WORK* pEm, ULONG No, SHORT Rx, SHORT Ry)
{
    register PARTS_W* pP_ptr;

    pP_ptr = pEm->pSin_parts_ptr + (No & 0x3F);
    if (!(No & 0x40))
    {
        pP_ptr->Cdir_x = -Rx;
        pP_ptr->Cdir_y = -Ry;
        RotMatrix(&pP_ptr->Cdir_x, pP_ptr->M);
    }

    pP_ptr += 2;

    if (!(No & 0x80))
    {
        pP_ptr->Cdir_x = Rx;
        pP_ptr->Cdir_y = Ry;
        RotMatrix(&pP_ptr->Cdir_x, pP_ptr->M);
    }
}

static VOID Em3a_Wing(ENEMY_WORK* pEm)
{
    register EM3A_FREE* pFp;

    pFp = (EM3A_FREE*)EmFree(pEm);

    if (pFp->Fire_cnt)
    {
        pFp->Fire_cnt--;
        if ((pFp->Wing_flg & 1) && (pFp->Fire_cnt & 1))
        {
            Set_fire(pEm, 3, Rnd() & 7);
        }
    }

    if (pFp->Wing_flg & 0x80)
    {
        wing_move_tbl[pFp->Wroutine_0](pEm, pFp);
    }
}

static VOID Em3a_Wing_dmg(ENEMY_WORK* pEm, EM3A_FREE* pFp)
{
    if (!pFp->Wroutine_1)
    {
        pFp->Wing_free = 12;
    }

    Wing_fast_main(pEm, pFp);

    if (!--*(SCHAR*)&pFp->Wing_free)
    {
        pFp->Wing_flg &= 0x7F;
    }

    Wing_set(pEm, 3, pFp->Fwing_ang, 0);
    Wing_set(pEm, 4, pFp->Bwing_ang, 0);
}

static VOID Em3a_Wing_cont(ENEMY_WORK* pEm, EM3A_FREE* pFp)
{
    Wing_fast_main(pEm, pFp);

    Wing_set(pEm, 3, pFp->Fwing_ang, 0);
    Wing_set(pEm, 4, pFp->Bwing_ang, 0);
}

static VOID Em3a_Wing_right(ENEMY_WORK* pEm, EM3A_FREE* pFp)
{
    if (!pFp->Wroutine_1)
    {
        pFp->Wing_free = 0;
    }

    Wing_fast_main(pEm, pFp);

    if (!*(SCHAR*)&pFp->Wing_free)
    {
        if (pFp->Wroutine_1 == 2)
        {
            pFp->Wing_free = 1;
        }
    }
    else if (pFp->Wroutine_1 == 1)
    {
        pFp->Wing_flg &= 0x7F;
    }

    Wing_set(pEm, 0x83, pFp->Fwing_ang, 0);
    Wing_set(pEm, 0x84, pFp->Bwing_ang, 0);
}

static VOID Wing_fast_main(ENEMY_WORK* pEm, EM3A_FREE* pFp)
{
    switch (pFp->Wroutine_1)
    {
    case 0:
        pFp->Wroutine_1 = 1;
        pFp->Bwing_ang = pFp->Fwing_ang = -0x100;

    case 1:
        pFp->Fwing_ang += ANGLE_45;

        if (pFp->Fwing_ang >= (ANGLE_90 - 256))
        {
            pFp->Wroutine_1 = 2;

            pFp->Fwing_ang = (ANGLE_90 - 256);
            break;
        }
        break;
    case 2:
        pFp->Fwing_ang -= ANGLE_45;

        if (pFp->Fwing_ang < -0xFF)
        {
            pFp->Wroutine_1 = 1;
            pFp->Fwing_ang = -0x100;
        }
    }

    pFp->Bwing_ang = pFp->Fwing_ang;
}

static ENEMY_WORK* Get_target_pl(ENEMY_WORK* pEm)
{
    register ENEMY_WORK* pTg;

    pTg = (ENEMY_WORK*)&G.Player;
    EF->Target_pl = 0;

    if (StatFlag(STAT_SUB_PLAYER))
    {
        if (SplRank(pEm) == L_SPL_RANK1 && SplDist(pEm) < pEm->L_pl)
        {
            pTg = G.pEnemy[1];
            EF->Target_pl = 1;
        }
    }

    return pTg;
}

static ULONG Touch_ck_main(ENEMY_WORK* pEm, ULONG Pl, LONG Range, SHORT Dir)
{
    register PLAYER_WORK* pTg;
    register LONG dist;
    register LONG ck;    // Goto00_ck result, 0 when facing the player within Dir

    if (Pl)
    {
        pTg = (PLAYER_WORK*)G.pEnemy[1];
        dist = SplDist(pEm);
    }
    else
    {
        pTg = &G.Player;
        dist = pEm->L_pl;
    }

    ck = Goto00_ck(pEm, pTg->Pos_x, pTg->Pos_z, Dir);

    if (dist < Range && !ck && pTg->Life >= 0)
    {
        if (!(pTg->Damage_cnt & DAMAGE_CNT_HOLD))
        {
            return 1;
        }
    }

    return 0;
}

static ULONG Bodyatck_ck(ENEMY_WORK* pEm)
{
    if (Touch_ck_main(pEm, 0, 0x73A, 0x180))
    {
        Snd_se_enem(4, pEm);
        if (Pl_life_down(EM3A_BODY_DAMAGE, 0) != 2)
        {
            Em3a_Pl_to_dmg(0, Cdir_ck(pEm, &G.Player));
            Pad_vib_set0(3, 0);
            Pad_vib_set1(8, 250, 0);
            return 1;
        }

        Em3a_Pl_to_die(0);
        G.Player.Be_flg |= EM_BE_DYING;
        return 2;
    }

    if (StatFlag(STAT_SUB_PLAYER))
    {
        if (Touch_ck_main(pEm, 1, 0x73A, 0x180))
        {
            Snd_se_enem(4, pEm);
            if (Spl_life_down(EM3A_BODY_DAMAGE, 0) != 2)
            {
                Em3a_Pl_to_dmg(1, Cdir_ck(pEm, G.pEnemy[1]));
                return 1;
            }

            Em3a_Pl_to_die(1);
            return 2;
        }
    }

    return 0;
}

static VOID Em3a_Pl_to_dmg(ULONG pl, UCHAR dir)
{
    register PLAYER_WORK* pPl;

    pPl = pl ? (PLAYER_WORK*)G.pEnemy[1] : &G.Player;

    pPl->Routine_0 = PL_R0_DAMAGE;
    pPl->Routine_1 = dir + PL_R1_DM_STAGGER_0;
    pPl->Routine_2 = RNO_INIT;
    pPl->Routine_3 = RNO_INIT;

    pPl->Damage_cnt |= DAMAGE_CNT_HOLD;
}

static VOID Em3a_Pl_to_die(ULONG pl)
{
    register PLAYER_WORK* pPl;

    pPl = pl ? (PLAYER_WORK*)G.pEnemy[1] : &G.Player;

    pPl->Routine_0 = PL_R0_DIE;
    pPl->Routine_1 = PL_R1_DIE;
    pPl->Routine_2 = RNO_INIT;
    pPl->Routine_3 = RNO_INIT;
}

static VOID Set_blood(ENEMY_WORK* pEm, UCHAR parts, UCHAR type)
{
    register PARTS_W* pP_ptr;
    register ENEMY_WORK* pTg;     // copy of pEm in a second register
    register PLAYER_WORK* pPl;    // player the blood is turned toward
    SVECTOR Sv;                   // effect position, zero when attached to the part
    register LONG dir;            // bearing to the player
    register LONG Id;             // table Id & BLOOD_ID_MASK
    register BLOOD_PAL_TBL* tbl;

    tbl = &blood_id_tbl[type];

    pTg = pEm;

    pPl = ((EM3A_FREE*)EmFree(pTg))->Target_pl ? (PLAYER_WORK*)G.pEnemy[1] : &G.Player;
    dir = Direction_ck(pEm->Pos_x, pEm->Pos_z, pPl->Pos_x, pPl->Pos_z);

    pP_ptr = pTg->pSin_parts_ptr + parts;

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
        Sv.vx = Sv.vy = Sv.vz = 0;
        EspCallT(Id, tbl->Type + tbl->Pal, tbl->Zoom, dir, &pP_ptr->Workm, &Sv);
    }
}

static VOID Set_fire(ENEMY_WORK* pEm, ULONG Type, ULONG Tbl)
{
    register SHORT* pTbl;             // walks the fire_ofs_tbl row: part, then x/y/z
    register BLOOD_PAL_TBL* pTbl2;    // blood_id_tbl row
    register PARTS_W* pP_ptr;
    SVECTOR Sv;                       // effect position
    SVECTOR Sv2;                      // smoke offset, ground variant only

    pTbl = &fire_ofs_tbl[Tbl * 4];

    pTbl2 = &blood_id_tbl[Type & EM3A_FIRE_ROW];

    pP_ptr = pEm->pSin_parts_ptr + *pTbl++;

    if (!(Type & EM3A_FIRE_GROUND))
    {
        Sv.vx = *pTbl++;
        Sv.vy = *pTbl++;
        Sv.vz = *pTbl++;
        EspCallT(pTbl2->Id & BLOOD_ID_MASK, pTbl2->Type + pTbl2->Pal, pTbl2->Zoom, pEm->Cdir_y, &pP_ptr->Workm, &Sv);
    }
    else
    {
        Sv.vx = pP_ptr->Workm.t[0];
        Sv.vy = pEm->Ground;
        Sv.vz = pP_ptr->Workm.t[2];
        Sv2.vx = pTbl[0];
        Sv2.vy = 0;
        Sv2.vz = pTbl[2];
        Set_smoke(pEm, Type & EM3A_FIRE_ROW, &Sv, &Sv2);
    }
}

static VOID Set_smoke(ENEMY_WORK* pEm, ULONG Type, SVECTOR* pBs, SVECTOR* pOf)
{
    register BLOOD_PAL_TBL* pTbl;    // blood_id_tbl row
    SVECTOR Sv;                      // rotated offset plus base position
    MATRIX M;                        // enemy rotation

    pTbl = &blood_id_tbl[Type & EM3A_FIRE_ROW];

    RotMatrix(&pEm->Cdir_x, &M);
    ApplyMatrixSV(&M, pOf, &Sv);
    Sv.vx += pBs->vx;
    Sv.vy += pBs->vy;
    Sv.vz += pBs->vz;
    EspCallT(pTbl->Id & BLOOD_ID_MASK, pTbl->Type + pTbl->Pal, pTbl->Zoom, pEm->Cdir_y, &GsIDMATRIX, &Sv);
}

static VOID Set_schit(ENEMY_WORK* pEm, ULONG Type)
{
    if (!Type)
    {
        pEm->Atd[0].Ofs_y = -800;
        pEm->Atd[0].At_h = 1000;
        pEm->Atd[0].W = 800;
        pEm->Atd[0].D = 1400;
    }
    else
    {
        pEm->Atd[0].At_h = 2000;
        pEm->Atd[0].Ofs_y = 0;
        pEm->Atd[0].W = 4;
        pEm->Atd[0].D = 4;
    }
}
