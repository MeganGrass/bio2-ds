/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\EM28.C
 */

// enemy 0x28; built as overlay EM2801, and with OVL_2B as EM2800

#define EM_SUB_TU_RND_ALT_DECL   // enables declarations the headers below provide only under it
#include "EM28.H"
#include <LIBGS.H>
#include "EM_SUB.H"
#include "ESP.H"
#include "JOINT.H"
#include "MAIN.H"
#include "OBA.H"
#include "PAD.H"
#include "ROOT_CK.H"
#include "SABUN.H"
#include "SCA.H"
#include "SCE1.H"
#include "SND.H"
#include "MATRIX.H"
#include "EM\EM_BE.H"
#include "FLAG\FLAG_ANIM.H"
#include "FLAG\FLAG_STATUS.H"
#include "FLAG\FLAG_STOP.H"
#include "FLAG\FLAG_SYSTEM.H"
#include "ITEM\ITEM.H"
#include "PL\PL_BE.H"
#include "PL\PL_ID.H"

#define EF ((EM28_FREE*)EmFree(pEm))         // enemy work variables, in the generic Free[] area
#define PF ((EM28_P_FREE*)pP_ptr->Free)      // part work variables, in the part's Free[] area (Em28_ude)
#define S8(x) (*(SCHAR*)&(x))                // first byte of x as a signed byte

static USHORT Em23_life = 0x12C;         // Em23 life, normal; unused
static USHORT Em23_life_easy = 0x12C;    // Em23 life, easy; unused

// Em2a life, normal; unused
static USHORT Em2a_life[10] =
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
// Em2a life, easy; unused
static USHORT Em2a_life_easy[10] =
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
static USHORT Em2b_life = 0xFA;          // Em2b life, normal; unused
static USHORT Em2b_life_easy = 0xC8;     // Em2b life, easy; unused
static USHORT Em23_life_flg40 = 0xF0;         // Em23 life, normal, SYS_WESTERN_VER; unused
static USHORT Em23_life_easy_flg40 = 0xF0;    // Em23 life, easy, SYS_WESTERN_VER; unused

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
static USHORT Em2b_life_flg40 = 0xFA;         // Em2b life, normal, SYS_WESTERN_VER; unused
static USHORT Em2b_life_easy_flg40 = 0xC8;    // Em2b life, easy, SYS_WESTERN_VER; unused

// Routine_0 handlers
static CODE_PTR Em28_routine_0[8] =
{
    &Em28_Init,       // EM_R0_INIT //
    &Em28_Move,       // EM_R0_MOVE //
    &Em28_Damage,     // EM_R0_DAMAGE //
    &Em28_Die,        // EM_R0_DIE //
    &Em28_Scenario,   // EM_R0_SCENARIO //
    0,                // 5 //
    0,                // 6 //
    &Em28_Dead        // EM_R0_DEAD //
};

// breathing cycle indexed by Iki_timer; EM_MAIN subtracts 5 times the entry from the part 1 morph
static CHAR Em28_iki[64] =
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

static SCHAR Em28_me_tate = 0;      // current eye texture offset, v (vertical)
static SCHAR Em28_me_yoko = 0;      // current eye texture offset, u (horizontal)
static SHORT Em28_me_tate_mv = 0;   // v velocity
static SHORT Em28_me_yoko_mv = 0;   // u velocity
static SHORT Em28_me_tate_a = 0;    // v acceleration, -1, 0 or 1
static SHORT Em28_me_yoko_a = 0;    // u acceleration, -1, 0 or 1
static SCHAR Em28_me_tate_d = 0;    // target v offset
static SCHAR Em28_me_yoko_d = 0;    // target u offset

// Move handlers by Type & EM_TYPE_MOVE_MASK
static CODE_PTR Em28_Move_type[2] =
{
    &Em28_Move_type00,   // 0 //
    &Em28_Move_type01    // 1 //
};

// type 0 branch checks by Routine_1
static CODE_PTR Em28_mv_br_type00[10] =
{
    &Em28_mv00_br,   // EM28_R1_IDLE //
    &Em28_mv01_br,   // EM28_R1_WALK //
    &Em28_mv02_br,   // EM28_R1_TURN //
    &Em28_mv03_br,   // EM28_R1_SWIPE //
    &Em28_mv04_br,   // EM28_R1_MOTION2 //
    &Em28_mv05_br,   // EM28_R1_MOTION3 //
    &Em28_mv06_br,   // EM28_R1_SPAWN //
    &Em28_mv07_br,   // EM28_R1_MOTION10 //
    &Em28_mv08_br,   // EM28_R1_GROW_IN //
    &Em28_mv09_br    // EM28_R1_BACK_WALK //
};

// type 0 movement handlers by Routine_1
static CODE_PTR Em28_mv_type00[10] =
{
    &Em28_mv00,   // EM28_R1_IDLE //
    &Em28_mv01,   // EM28_R1_WALK //
    &Em28_mv02,   // EM28_R1_TURN //
    &Em28_mv03,   // EM28_R1_SWIPE //
    &Em28_mv04,   // EM28_R1_MOTION2 //
    &Em28_mv05,   // EM28_R1_MOTION3 //
    &Em28_mv06,   // EM28_R1_SPAWN //
    &Em28_mv07,   // EM28_R1_MOTION10 //
    &Em28_mv08,   // EM28_R1_GROW_IN //
    &Em28_mv09    // EM28_R1_BACK_WALK //
};
static CODE_PTR Em28_mv_br_type01[] = { };   // type 1 branch checks, empty
static CODE_PTR Em28_mv_type01[] = { };      // type 1 movement handlers, empty

// damage handlers by weapon number - 1 and Damage_no
static CODE_PTR Em28_dm[18][9] =
{
    { &Em28_dm01, &Em28_dm01, 0, &Em28_dm01, &Em28_dm01, 0, &Em28_dm01, &Em28_dm01, 0 },   // 0 //
    { &Em28_dm01, &Em28_dm01, 0, &Em28_dm01, &Em28_dm01, 0, &Em28_dm01, &Em28_dm01, 0 },   // 1 //
    { &Em28_dm01, &Em28_dm01, 0, &Em28_dm01, &Em28_dm01, 0, &Em28_dm01, &Em28_dm01, 0 },   // 2 //
    { &Em28_dm01, &Em28_dm01, 0, &Em28_dm01, &Em28_dm01, 0, &Em28_dm01, &Em28_dm01, 0 },   // 3 //
    { &Em28_dm01, &Em28_dm01, 0, &Em28_dm01, &Em28_dm01, 0, &Em28_dm01, &Em28_dm01, 0 },   // 4 //
    { &Em28_dm01, &Em28_dm01, 0, &Em28_dm01, &Em28_dm01, 0, &Em28_dm01, &Em28_dm01, 0 },   // 5 //
    { &Em28_dm01, &Em28_dm01, 0, &Em28_dm01, &Em28_dm01, 0, &Em28_dm01, &Em28_dm01, 0 },   // 6 //
    { &Em28_dm01, &Em28_dm01, 0, &Em28_dm01, &Em28_dm01, 0, &Em28_dm01, &Em28_dm01, 0 },   // 7 //
    { &Em28_dm01, &Em28_dm01, 0, &Em28_dm01, &Em28_dm01, 0, &Em28_dm01, &Em28_dm01, 0 },   // 8 //
    { &Em28_dm01, &Em28_dm01, 0, &Em28_dm01, &Em28_dm01, 0, &Em28_dm01, &Em28_dm01, 0 },   // 9 //
    { &Em28_dm02, &Em28_dm02, 0, &Em28_dm02, &Em28_dm02, 0, &Em28_dm02, &Em28_dm02, 0 },   // 10 //
    { &Em28_dm01, &Em28_dm01, 0, &Em28_dm01, &Em28_dm01, 0, &Em28_dm01, &Em28_dm01, 0 },   // 11 //
    { &Em28_dm01, &Em28_dm01, 0, &Em28_dm01, &Em28_dm01, 0, &Em28_dm01, &Em28_dm01, 0 },   // 12 //
    { &Em28_dm02, &Em28_dm02, 0, &Em28_dm02, &Em28_dm02, 0, &Em28_dm02, &Em28_dm02, 0 },   // 13 //
    { &Em28_dm01, &Em28_dm01, 0, &Em28_dm01, &Em28_dm01, 0, &Em28_dm01, &Em28_dm01, 0 },   // 14 //
    { &Em28_dm01, &Em28_dm01, 0, &Em28_dm01, &Em28_dm01, 0, &Em28_dm01, &Em28_dm01, 0 },   // 15 //
    { &Em28_dm02, &Em28_dm02, 0, &Em28_dm02, &Em28_dm02, 0, &Em28_dm02, &Em28_dm02, 0 },   // 16 //
    { &Em28_dm01, &Em28_dm01, 0, &Em28_dm01, &Em28_dm01, 0, &Em28_dm01, &Em28_dm01, 0 }    // 17 //
};

// by weapon number - 1: [0] above 3 adds a second hit effect, [1] is subtracted from the arm points
static UCHAR Em28_Dm_cnt[18][2] =
{
    { 2, 3 },     // 0 //
    { 2, 1 },     // 1 //
    { 2, 1 },     // 2 //
    { 2, 1 },     // 3 //
    { 10, 3 },    // 4 //
    { 15, 3 },    // 5 //
    { 4, 2 },     // 6 //
    { 6, 2 },     // 7 //
    { 16, 0 },    // 8 //
    { 16, 0 },    // 9 //
    { 20, 0 },    // 10 //
    { 6, 0 },     // 11 //
    { 2, 1 },     // 12 //
    { 16, 0 },    // 13 //
    { 1, 0 },     // 14 //
    { 4, 0 },     // 15 //
    { 20, 0 },    // 16 //
    { 2, 0 }      // 17 //
};
static CODE_PTR Em28_die[][9] = { };   // death handlers, empty; unused
static CODE_PTR Em28_sce[] = { };      // scenario handlers by Routine_1, empty

// player-side handlers by Routine_1
static CODE_PTR Pldamage_Em28_tbl[2] =
{
    &Em28_pldm00,   // PL_R1_EMDM_0 //
    &Em28_pldm00    // 1 //
};
static CODE_PTR Pldie_Em28_tbl[] = { };   // player death handlers by Routine_1, empty

VOID EM_MAIN(ENEMY_WORK* pEm)
{
    SHORT Dir;                          // neck-turn angle toward the player
    register SHORT Tmp;                 // saved part 1 morph value, restored after the breathing morph is applied
    register PARTS_W* pP_ptr;           // part being updated
    SVECTOR Sv;                         // unused; reserves a stack slot
    register ENEMY_WORK* pEm2;          // other enemy that this one is pushed out of
    register ENEMY_WORK** ppEm;         // cursor over G.pEnemy[]

    Root_ck(pEm, &G.Player.Pos_x, 0, 0);

    if (!StopFlag(STOP_EM))
    {
        if (pEm->Damage_cnt & DAMAGE_CNT_MASK)
        {
            pEm->Damage_cnt--;
        }

        if (EF->Dm_cnt & 0x7F)
        {
            EF->Dm_cnt--;
        }

        Em28_routine_0[pEm->Routine_0](pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr);

        if (EF->Ko_timer)
        {
            EF->Ko_timer--;
        }

        if (EF->At_timer)
        {
            EF->At_timer--;
        }

        if (EF->Fire_c)
        {
            EF->Fire_c--;
        }

        if (MoveFlag(pEm, SEQ_EM_SE))
        {
            Em28_me_tate_d = 3 - Rnd() % 6;
            Em28_me_yoko_d = 15 - Rnd() % 30;
        }
        Em28_core_me_mv(pEm, pEm->pSin_parts_ptr + 1);

        if (EF->Etc_flg & EM28_EF_BREATH)
        {
            pP_ptr = pEm->pSin_parts_ptr + 1;
            Tmp = ((SHORT*)pP_ptr->pSa_dat_head)[6];
            ((SHORT*)pP_ptr->pSa_dat_head)[6] = Tmp - (SCHAR)Em28_iki[EF->Iki_timer] * 5;

            EF->Iki_timer++;
            EF->Iki_timer &= 0x3F;
            Sa_parts_allmv(pEm, pP_ptr);
            Sa_parts_offset_allmv(pEm, pP_ptr);

            ((SHORT*)pP_ptr->pSa_dat_head)[6] = Tmp;
        }

        Em28_mgdm(pEm);

        Em28_ude(pEm, pEm->pSin_parts_ptr + 9);

        pEm->pEnemy_ptr = (ENEMY_WORK*)&G.Player;
        if (!(EF->Etc_flg & EM28_EF_NECK_LOCK))
        {
            Rot_neck_em_n(pEm, pEm->Cdir_y, &Dir);
            Dir &= ANGLE_MASK;
            if (Dir > ANGLE_180)
            {
                // wraps by 0xFFF, one short of a full turn
                Dir -= ANGLE_MASK;
            }
            Dir /= 3;
            pP_ptr = pEm->pSin_parts_ptr + 2;
            pP_ptr[0].Cdir_y += Dir;
            RotMatrix(&pP_ptr[0].Cdir_x, pP_ptr[0].M);
            pP_ptr[0].Cdir_y -= Dir;

            pP_ptr[1].Cdir_y += Dir;
            RotMatrix(&pP_ptr[1].Cdir_x, pP_ptr[1].M);
            pP_ptr[1].Cdir_y -= Dir;

            pP_ptr[2].Cdir_y += Dir;
            RotMatrix(&pP_ptr[2].Cdir_x, pP_ptr[2].M);
            pP_ptr[2].Cdir_y -= Dir;
        }

        Em_seq_sound(pEm);

        Oba_set_ofs(pEm, &pEm->Pos_x);

        pP_ptr = pEm->pSin_parts_ptr + 3;
        pEm->Atd[1].X = pP_ptr->Workm.t[0];
        pEm->Atd[1].Z = pP_ptr->Workm.t[2];
        pP_ptr = pEm->pSin_parts_ptr + 18;
        pEm->Atd[2].X = pP_ptr->Workm.t[0];
        pEm->Atd[2].Z = pP_ptr->Workm.t[2];

        pEm->At_em_no = 0xFF;

        for (ppEm = &G.pEnemy[0]; ppEm != G.ppEnemy_end; ppEm++)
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
        Sca_ck_em(pEm, SCA_EM);
    }
}

static VOID Em28_after(ENEMY_WORK* pEm)
{
    Kg_Jh_move(pEm);
}

static VOID Em28_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;   // part being initialised
    SVECTOR Sv;                 // unused; reserves a stack slot

    *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM28_R1_IDLE, RNO_INIT);

    pEm->Damage_flg = 0;
    pEm->Sce_flg = SCE_FLG_CLEAR;
    pEm->Down_cnt = 0;
    pEm->Damage_cnt = DAMAGE_CNT_NONE;

    if (SysFlag(SYS_WESTERN_VER))
    {
        pEm->Life = 600;
        if (SysFlag(SYS_EASY_MODE))
        {
            pEm->Life = 450;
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

    pEm->Be_flg |= EM_BE_EFF_CLUT_LO;

    pP_ptr = pEm->pSin_parts_ptr + 4;
    pEm->Neck_flg = 0;
    pEm->Neck_no = 4;
    PartsNeck(pP_ptr)->N_rot_y = 0;
    PartsNeck(pP_ptr)->N_rot_z = 0;
    PartsNeck(pP_ptr)->Add_dir_y = 0x20;
    PartsNeck(pP_ptr)->Add_dir_z = 0x20;
    PartsNeck(pP_ptr)->L_rot_y = 0x32C;
    PartsNeck(pP_ptr)->L_rot_z = 0x138;

    EF->Ko_timer = 10;
    EF->Re_timer = 0;
    EF->Kudure_t = (Rnd() >> 1) + 0x78;
    EF->At_timer = 0;
    EF->Etc_flg = 0;
    EF->Ude_life = 6;
    EF->Iki_timer = 0;
    EF->Dm_cnt = 0;
    EF->Mg_rout0 = 0;
    EF->Fire_c = 0;

    Em28_me_tate = 0;
    Em28_me_yoko = 0;
    Em28_me_tate_mv = 0;
    Em28_me_yoko_mv = 0;
    Em28_me_tate_a = 0;
    Em28_me_yoko_a = 0;
    Em28_me_tate_d = 0;
    Em28_me_yoko_d = 0;

    pEm->nOba = 3;
    pEm->Atd[0].Ofs_x = 0;
    pEm->Atd[0].Ofs_y = -1500;
    pEm->Atd[0].Ofs_z = 0;
    pEm->Atd[0].At_w = 1300;
    pEm->Atd[0].At_h = 1500;
    pEm->Atd[0].At_d = 1300;
    pEm->Atd[0].W = 1300;
    pEm->Atd[0].D = 1300;

    pEm->Atd[1].At_w = 800;
    pEm->Atd[1].At_h = 1500;
    pEm->Atd[1].At_d = 800;
    pEm->Atd[1].W = 800;
    pEm->Atd[1].D = 800;
    pEm->Atd[1].Ofs_x = 0;
    pEm->Atd[1].Ofs_y = -1500;
    pEm->Atd[1].Ofs_z = 0;

    pEm->Atd[2].At_w = 800;
    pEm->Atd[2].At_h = 1500;
    pEm->Atd[2].At_d = 800;
    pEm->Atd[2].W = 800;
    pEm->Atd[2].D = 800;
    pEm->Atd[2].Ofs_x = 0;
    pEm->Atd[2].Ofs_y = -1500;
    pEm->Atd[2].Ofs_z = 0;

    pEm->Eff_at_r = 800;

    pEm->Be_flg |= (EM_BE_HIT_PART0 | EM_BE_HIT_PART1);

    SetMove(pEm, 1, 0, 0);

    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);

    Kage_work_set(&pEm->pKage_work, 0, 0x5140514, 0, &pEm->Pos_x);

    G.pPldamage_Em[pEm->Id - PLD_COUNT] = PLDAMEGE_EM;
    G.pPldie_Em[pEm->Id - PLD_COUNT] = PLDIE_EM;

    pEm->Be_flg |= EM_BE_FALLING;

    pP_ptr = pEm->pSin_parts_ptr + 9;
    pP_ptr[0].Be_flg &= ~EM28_PARTS_BE_MANUAL_XFORM;
    pP_ptr[0].Be_flg &= ~EM28_PARTS_BE_AXIS_SCALE;
    pP_ptr[0].Poly_rgb = 0x808080;
    pP_ptr[0].Size_x = ONE;
    pP_ptr[0].Size_y = ONE;
    pP_ptr[0].Size_z = ONE;

    pP_ptr[1].Be_flg &= ~EM28_PARTS_BE_FIXED_ROT;
    pP_ptr[1].Be_flg &= ~EM28_PARTS_BE_AXIS_SCALE;
    pP_ptr[1].Poly_rgb = 0x808080;
    pP_ptr[1].Size_x = ONE;
    pP_ptr[1].Size_y = ONE;
    pP_ptr[1].Size_z = ONE;

    pP_ptr[2].Be_flg &= ~EM28_PARTS_BE_FIXED_ROT;
    pP_ptr[2].Be_flg &= ~EM28_PARTS_BE_AXIS_SCALE;
    pP_ptr[2].Poly_rgb = 0x808080;
    pP_ptr[2].Size_x = ONE;
    pP_ptr[2].Size_y = ONE;
    pP_ptr[2].Size_z = ONE;

    pP_ptr[3].Be_flg &= ~EM28_PARTS_BE_FIXED_ROT;
    pP_ptr[3].Be_flg &= ~EM28_PARTS_BE_AXIS_SCALE;
    pP_ptr[3].Poly_rgb = 0x808080;
    pP_ptr[3].Size_x = ONE;
    pP_ptr[3].Size_y = ONE;
    pP_ptr[3].Size_z = ONE;

    pEm->pSin_parts_ptr[2].Be_flg |= EM28_PARTS_BE_SPIT_GROW;
    G.pFree_work = Kg_Jh_init(pEm, G.pFree_work);
    pEm->pTafter_func = Em28_after;

    if ((pEm->Type & EM_TYPE_SUB_MASK) == TYPE_28_WALK)
    {
        pEm->Routine_1 = EM28_R1_WALK;
        pEm->Type = TYPE_28_NORMAL;
        EF->Etc_flg |= EM28_EF_BREATH;
        return;
    }

    pEm->Type |= EM_TYPE_SCE_FLG;
    pP_ptr = pEm->pSin_parts_ptr + 1;
    ((SHORT*)pP_ptr->pSa_dat_head)[6] = 0x1000;
    ((SHORT*)pP_ptr->pSa_dat_head)[8] = 0;
    Sa_parts_allmv(pEm, pP_ptr);
    Sa_parts_offset_allmv(pEm, pP_ptr);
    SetMove(pEm, 12, 0, 0);

    JointMove(pEm, Kan, Seq, JOINT_REV, 0x100);
    pEm->Routine_1 = EM28_R1_GROW_IN;

    pP_ptr = pEm->pSin_parts_ptr + 2;
    pP_ptr->Be_flg |= EM28_PARTS_BE_SELF_SCALE;
    pP_ptr->Size_x = 0;
    pP_ptr->Size_y = ONE;
    pP_ptr->Size_z = ONE;
    pP_ptr = pEm->pSin_parts_ptr + 3;
    pP_ptr->Be_flg |= EM28_PARTS_BE_SELF_SCALE | EM28_PARTS_BE_PARENT_SCALE;
    pP_ptr->Size_x = 0;
    pP_ptr->Size_y = ONE;
    pP_ptr->Size_z = ONE;
    pP_ptr = pEm->pSin_parts_ptr + 4;
    pP_ptr->Be_flg |= EM28_PARTS_BE_SELF_SCALE | EM28_PARTS_BE_PARENT_SCALE;
    pP_ptr->Size_x = 0;
    pP_ptr->Size_y = ONE;
    pP_ptr->Size_z = ONE;

    pP_ptr = pEm->pSin_parts_ptr + 9;
    pP_ptr->Be_flg |= EM28_PARTS_BE_SELF_SCALE;
    pP_ptr->Size_x = ONE;
    pP_ptr->Size_y = 0;
    pP_ptr->Size_z = ONE;
    pP_ptr = pEm->pSin_parts_ptr + 10;
    pP_ptr->Be_flg |= EM28_PARTS_BE_SELF_SCALE | EM28_PARTS_BE_PARENT_SCALE;
    pP_ptr->Size_x = ONE;
    pP_ptr->Size_y = 0;
    pP_ptr->Size_z = ONE;
    pP_ptr = pEm->pSin_parts_ptr + 11;
    pP_ptr->Be_flg |= EM28_PARTS_BE_SELF_SCALE | EM28_PARTS_BE_PARENT_SCALE;
    pP_ptr->Size_x = ONE;
    pP_ptr->Size_y = 0;
    pP_ptr->Size_z = ONE;
    pP_ptr = pEm->pSin_parts_ptr + 12;
    pP_ptr->Be_flg |= EM28_PARTS_BE_SELF_SCALE | EM28_PARTS_BE_PARENT_SCALE;
    pP_ptr->Size_x = ONE;
    pP_ptr->Size_y = 0;
    pP_ptr->Size_z = ONE;

    pP_ptr = pEm->pSin_parts_ptr + 13;
    pP_ptr->Be_flg |= EM28_PARTS_BE_SELF_SCALE;
    pP_ptr->Size_x = ONE;
    pP_ptr->Size_y = 0;
    pP_ptr->Size_z = ONE;
    pP_ptr = pEm->pSin_parts_ptr + 14;
    pP_ptr->Be_flg |= EM28_PARTS_BE_SELF_SCALE | EM28_PARTS_BE_PARENT_SCALE;
    pP_ptr->Size_x = ONE;
    pP_ptr->Size_y = 0;
    pP_ptr->Size_z = ONE;
    pP_ptr = pEm->pSin_parts_ptr + 15;
    pP_ptr->Be_flg |= EM28_PARTS_BE_SELF_SCALE | EM28_PARTS_BE_PARENT_SCALE;
    pP_ptr->Size_x = ONE;
    pP_ptr->Size_y = 0;
    pP_ptr->Size_z = ONE;

    pP_ptr = pEm->pSin_parts_ptr + 16;
    pP_ptr->Be_flg |= EM28_PARTS_BE_SELF_SCALE;
    pP_ptr->Size_x = 0x400;
    pP_ptr->Size_y = 0xC00;
    pP_ptr->Size_z = 0x400;
    pP_ptr = pEm->pSin_parts_ptr + 17;
    pP_ptr->Be_flg |= EM28_PARTS_BE_SELF_SCALE | EM28_PARTS_BE_PARENT_SCALE;
    pP_ptr->Size_x = 0x400;
    pP_ptr->Size_y = 0xC00;
    pP_ptr->Size_z = 0x400;

    pP_ptr = pEm->pSin_parts_ptr + 18;
    pP_ptr->Be_flg |= EM28_PARTS_BE_SELF_SCALE | EM28_PARTS_BE_PARENT_SCALE;
    pP_ptr->Size_x = 0x800;
    pP_ptr->Size_y = 0xC00;
    pP_ptr->Size_z = 0x800;
    pP_ptr = pEm->pSin_parts_ptr + 19;
    pP_ptr->Be_flg |= EM28_PARTS_BE_SELF_SCALE | EM28_PARTS_BE_PARENT_SCALE;
    pP_ptr->Size_x = 0x800;
    pP_ptr->Size_y = 0xC00;
    pP_ptr->Size_z = 0x800;
    pP_ptr = pEm->pSin_parts_ptr + 20;
    pP_ptr->Be_flg |= EM28_PARTS_BE_SELF_SCALE | EM28_PARTS_BE_PARENT_SCALE;
    pP_ptr->Size_x = 0x800;
    pP_ptr->Size_y = 0xC00;
    pP_ptr->Size_z = 0x800;
    pP_ptr = pEm->pSin_parts_ptr + 21;
    pP_ptr->Be_flg |= EM28_PARTS_BE_SELF_SCALE | EM28_PARTS_BE_PARENT_SCALE;
    pP_ptr->Size_x = 0x800;
    pP_ptr->Size_y = 0xC00;
    pP_ptr->Size_z = 0x800;
    pP_ptr = pEm->pSin_parts_ptr + 22;
    pP_ptr->Be_flg |= EM28_PARTS_BE_SELF_SCALE | EM28_PARTS_BE_PARENT_SCALE;
    pP_ptr->Size_x = 0x800;
    pP_ptr->Size_y = 0xC00;
    pP_ptr->Size_z = 0x800;

    pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW;
}

static VOID Em28_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Em28_Move_type[pEm->Type & EM_TYPE_MOVE_MASK](pEm, Kan, Seq);
}

static VOID Em28_Move_type00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Em28_mv_br_type00[pEm->Routine_1](pEm);

    Em28_mv_type00[pEm->Routine_1](pEm, Kan, Seq);
}

static VOID Em28_Move_type01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Em28_mv_br_type01[pEm->Routine_1](pEm);

    Em28_mv_type01[pEm->Routine_1](pEm, Kan, Seq);
}

static VOID Em28_mv00_br(ENEMY_WORK* pEm)
{
    Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, ANGLE_90);
    Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x320);

    *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM28_R1_WALK, RNO_INIT);
}

static VOID Em28_mv00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, 0, Rnd() & 0x1F, 63);
        pEm->Routine_2 = EM28_MOVE_LOOP;

        pEm->Neck_flg &= ~NECK_FLG_LOCK_BODY_YAW;

    case EM28_MOVE_LOOP:
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x40);
    }
}

static VOID Em28_mv01_br(ENEMY_WORK* pEm)
{
    register SHORT Dir1;    // Goto00_ck result: 0 when the player is within 0x338 of the facing
    register ULONG LL;      // distance to the player
    SVECTOR Sv;             // local-space probe offset (2000, 0, 0)
    VECTOR V;               // world-space probe point ahead of the enemy
    MATRIX M;               // enemy rotation matrix
    SHORT Ck0;              // Goto00_ck result: nonzero when the player is more than 0x4C8 off the facing
    SHORT Ck1;              // Goto00_ck result: nonzero when more than 0x400 off (counts Re_timer)

    LL = pEm->L_pl;

    Ck0 = Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, (ANGLE_90 + 200));
    Dir1 = Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, (ANGLE_90 - 200));
    Ck1 = Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, ANGLE_90);

    if (Ck1)
    {
        EF->Re_timer++;
    }

    if (EF->Kudure_t)
    {
        EF->Kudure_t--;
    }

    if (Ck0 && LL < 6000 && EF->Re_timer > 60)
    {
        *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM28_R1_TURN, RNO_INIT);
    }

    RotMatrix((SVECTOR*)&pEm->Cdir_x, &M);
    Sv.vx = 2000;
    Sv.vy = 0;
    Sv.vz = 0;
    ApplyMatrix(&M, &Sv, &V);
    V.vx += pEm->Pos_x;
    V.vz += pEm->Pos_z;
    if (G.Enemy_num < 5 && !EF->Ko_timer && !Sca_ck_hit(&V, 400, 1 << (pEm->Ground / -1800), SCA_EM))
    {
        *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM28_R1_SPAWN, RNO_INIT);
    }

    if (!Dir1 && LL < 3500 && !G.Player.Damage_cnt && !EF->At_timer)
    {
        *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM28_R1_SWIPE, RNO_INIT);
    }

    if (!Dir1 && LL < 2000)
    {
        *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM28_R1_BACK_WALK, RNO_INIT);
    }
}

static VOID Em28_mv01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, 1, 0, 63);
        pEm->Routine_2 = EM28_MOVE_LOOP;

        pEm->Neck_flg &= ~NECK_FLG_LOCK_BODY_YAW;

    case EM28_MOVE_LOOP:
        if (pEm->Spd_x >= 16)
        {
            Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 8);
        }
        if (pEm->Spd_x >= 11)
        {
            Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 8);
        }

        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x40);

        if (!Hit_ck_point4(&pEm->Pos_x, G.Cccut))
        {
            pEm->Spd_x += 50;
        }

        Add_speedXZ(pEm, 0);
    }
}

static VOID Em28_mv02_br(ENEMY_WORK* pEm)
{
}

static VOID Em28_mv02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if ((SCHAR)EF->Dm_cnt < 3)
    {
        EF->Dm_cnt |= 0x82;
    }

    if ((SCHAR)EF->Ude_life < 2)
    {
        EF->Ude_life = 1;
    }

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, 8, 0, 31);
        pEm->Routine_2 = EM28_MOVE_LOOP;
        EF->Re_timer = 0;

        pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW;
        EF->Etc_flg |= EM28_EF_DIE_RESTORE;   // Em28_Die resumes the saved routine instead of dying

    case EM28_MOVE_LOOP:
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, -32);
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x80))
        {
            *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM28_R1_WALK, RNO_INIT);
            pEm->Cdir_y += ANGLE_180;
            EF->Kudure_t = (Rnd() >> 1) + 0x78;

            EF->Dm_cnt &= 0x7F;
            EF->Etc_flg &= ~EM28_EF_DIE_RESTORE;

            break;
        }
        Add_speedXZ(pEm, 0);
    }
}

static VOID Em28_mv03_br(ENEMY_WORK* pEm)
{
}

static VOID Em28_mv03(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register USHORT Ck;     // frames into the swing (Move_cnt - 54), later reused as player angle
    register PARTS_W* pP;   // arm part used for the hit test

    if ((SCHAR)EF->Dm_cnt < 3)
    {
        EF->Dm_cnt |= 0x82;
    }

    if ((SCHAR)EF->Ude_life < 2)
    {
        EF->Ude_life = 1;
    }

    EF->At_timer = 15;

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, 4, 0, 63);
        pEm->Routine_2 = EM28_SWIPE_PLAY;

        pEm->Timer0 = 0;
        pEm->Timer1 = 0;

        pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW;

    case EM28_SWIPE_PLAY:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x40))
        {
            pEm->Cdir_y += ANGLE_90;
            *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM28_R1_WALK, RNO_INIT);

            EF->Dm_cnt &= 0x7F;

            Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 16);

            EF->Kudure_t = (Rnd() >> 1) + 0x78;
        }
        Add_speedXZ(pEm, 0);

        if (pEm->Move_cnt > 5 && pEm->Move_cnt < 30)
        {
            Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 8);
            if (pEm->L_pl > 4500 || Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, (ANGLE_90 + 200)))
            {
                *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM28_R1_WALK, RNO_INIT);

                EF->Dm_cnt &= 0x7F;

                EF->At_timer = 15;
            }
        }

        pEm->Cdir_y += ANGLE_45;
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 4);
        pEm->Cdir_y -= ANGLE_45;

        Ck = pEm->Move_cnt - 54;
        if (Ck < 22)
        {
            pEm->Cdir_y += ANGLE_45;
            Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 32);
            pEm->Cdir_y -= ANGLE_45;

            if (!pEm->Timer0)
            {
                pP = pEm->pSin_parts_ptr + 10;

                if ((L_pos_ckXZ(&pP[2].Workm.t[0], &G.Player.Pos_x, 800) || L_pos_ckXZ(&pP->Workm.t[0], &G.Player.Pos_x, 1000)) && !G.Player.Damage_cnt)
                {
                    if (Pl_life_down(30, 0) == 2)
                    {
                        *(LONG*)&G.Player.Routine_0 = SetActorState(PL_R0_DIE, PL_R1_DIE, RNO_INIT);
                    }
                    else
                    {
                        *(LONG*)&G.Player.Routine_0 = SetActorState(PL_R0_EM_DAMAGE, PL_R1_EMDM_0, RNO_INIT);
                        Ck = Direction_ck(G.Player.Pos_x, G.Player.Pos_z, pEm->Pos_x, pEm->Pos_z) - ANGLE_90;

                        if ((((SHORT)Ck - G.Player.Cdir_y + ANGLE_90) & ANGLE_MASK) < ANGLE_180)
                        {
                            G.Player.Routine_1++;
                        }
                    }
                    G.Player.Damage_cnt |= DAMAGE_CNT_HOLD;
                    G.Player.pEnemy_ptr = pEm;
                    G.Player.pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
                    G.Player.pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
                    pEm->Timer0 = 1;
                    pEm->Timer1 = 4;
                    Pad_vib_set0(3, 0);
                    Pad_vib_set1(10, 200, 0);

                    Snd_se_enem(6, pEm);
                }
            }
        }

        if (pEm->Timer0)
        {
            if (pEm->Timer1)
            {
                pEm->Timer1--;

                pP = pEm->pSin_parts_ptr + 12;
                EspCall(0x00, 1, 0, pEm->Timer1 * 200 + 0x818, 0, &pP->Workm, 0);
            }
        }

        break;

    case EM28_SWIPE_UNUSED:
        EF->At_timer = 30;  // Routine_2 is never EM28_SWIPE_UNUSED
    }
}

static VOID Em28_mv04_br(ENEMY_WORK* pEm)
{
}

static VOID Em28_mv04(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, 2, 0, 63);
        pEm->Routine_2 = EM28_MOTION_PLAY;

        pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW;

    case EM28_MOTION_PLAY:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x40))
        {
            *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM28_R1_MOTION3, RNO_INIT);
        }

        Add_speedXZ(pEm, 0);
    }
}

static VOID Em28_mv05_br(ENEMY_WORK* pEm)
{
}

static VOID Em28_mv05(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, 3, 0, 63);
        pEm->Routine_2 = EM28_MOTION_PLAY;

        pEm->Neck_flg &= ~NECK_FLG_LOCK_BODY_YAW;

    case EM28_MOTION_PLAY:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x40))
        {
            *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM28_R1_WALK, RNO_INIT);
        }

        Add_speedXZ(pEm, 0);
    }
}

static VOID Em28_mv06_br(ENEMY_WORK* pEm)
{
}

static VOID Em28_mv06(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register ENEMY_WORK* pKo;   // spawned enemy 0x27 work
    SVECTOR Sv;                 // random spread offset for EspCall
    register PARTS_W* pP;       // part the child spawns from

    if ((SCHAR)EF->Dm_cnt < 3)
    {
        EF->Dm_cnt |= 0x82;
    }

    if ((SCHAR)EF->Ude_life < 2)
    {
        EF->Ude_life = 1;
    }

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, 5, 0, 63);
        pEm->Routine_2 = EM28_SPAWN_PLAY;

        if (!(EF->Etc_flg & EM28_EF_SPAWNED))
        {
            G.pEnemy[3]->Be_flg = 0;
            EF->Etc_flg |= EM28_EF_SPAWNED;
            G.Enemy_num--;
        }

        pKo = Set_enemy_work(0x27);
        pP = pEm->pSin_parts_ptr + 4;
        pKo->Pos_x = pP->Workm.t[0];
        pKo->Pos_y = pEm->Pos_y;
        pKo->Pos_z = pP->Workm.t[2];
        pKo->Cdir_y = pEm->Cdir_y - (SHORT)(Rnd() - 0x80);
        pKo->Type = TYPE_27_EMERGE;

        pEm->Timer0 = 120;

        pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW;

    case EM28_SPAWN_PLAY:
        if (pEm->Timer0 == 100 && G.Enemy_num < 5)
        {
            pKo = Set_enemy_work(0x27);
            pP = pEm->pSin_parts_ptr + 4;
            pKo->Pos_x = pP->Workm.t[0];
            pKo->Pos_y = pEm->Pos_y;
            pKo->Pos_z = pP->Workm.t[2];
            pKo->Cdir_y = pEm->Cdir_y - Rnd() + (ANGLE_180 + 128);
            pKo->Type = TYPE_27_EMERGE;
        }

        if (pEm->Timer0 == 90 && G.Enemy_num < 5 && (Rnd() & 1))
        {
            pKo = Set_enemy_work(0x27);
            pP = pEm->pSin_parts_ptr + 4;
            pKo->Pos_x = pP->Workm.t[0];
            pKo->Pos_y = pEm->Pos_y;
            pKo->Pos_z = pP->Workm.t[2];
            pKo->Cdir_y = pEm->Cdir_y - Rnd() + (ANGLE_90 + 128);
            pKo->Type = TYPE_27_EMERGE;
        }

        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x40))
        {
            pEm->Hokan_flg = 0x3F;

            Em28_me_tate_d = 3 - Rnd() % 6;
            Em28_me_yoko_d = 15 - Rnd() % 30;
        }

        if (pEm->Timer0 < 60 && !(pEm->Timer0 & 0xF))
        {
            pP = pEm->pSin_parts_ptr + 4;
            Sv.vx = 0x80 - Rnd();
            Sv.vy = 0;
            Sv.vz = 0x80 - Rnd();
            EspCall(0x00, 5, 2, ONE, pEm->Cdir_y, &pP->Workm, &Sv);
        }

        if ((USHORT)pEm->Timer0-- <= 0)
        {
            *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM28_R1_WALK, RNO_INIT);

            EF->Dm_cnt &= 0x7F;

            EF->Ko_timer = Rnd() + 300;
            if (G.Enemy_num < 4)
            {
                EF->Ko_timer >>= 1;
            }

            if (pEm->L_pl < 4000 && !G.Player.Damage_cnt)
            {
                *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM28_R1_SWIPE, RNO_INIT);
            }
        }

    case EM28_SPAWN_END:
    }
}

static VOID Em28_mv07_br(ENEMY_WORK* pEm)
{
}

static VOID Em28_mv07(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, 10, 0, 63);
        pEm->Routine_2 = EM28_MOTION_PLAY;

        EF->Kudure_t = (Rnd() >> 1) + 0x78;

        pEm->Neck_flg &= ~NECK_FLG_LOCK_BODY_YAW;

    case EM28_MOTION_PLAY:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x40))
        {
            *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM28_R1_WALK, RNO_INIT);
        }

        Add_speedXZ(pEm, 0);
    }
}

static VOID Em28_mv08_br(ENEMY_WORK* pEm)
{
}

static VOID Em28_mv08(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;   // part being changed or emitting an effect
    SVECTOR Sv;                 // random offset for EspCall

    SHORT Em28_mv08_hen[32] =   // scale step by Timer2, applied x3
    {
        5,     // 0 //
        14,    // 1 //
        26,    // 2 //
        37,    // 3 //
        44,    // 4 //
        48,    // 5 //
        50,    // 6 //
        48,    // 7 //
        45,    // 8 //
        40,    // 9 //
        33,    // 10 //
        26,    // 11 //
        19,    // 12 //
        14,    // 13 //
        7,     // 14 //
        0,     // 15 //
        -5,    // 16 //
        -10,   // 17 //
        -15,   // 18 //
        -19,   // 19 //
        -23,   // 20 //
        -26,   // 21 //
        -28,   // 22 //
        -30,   // 23 //
        -29,   // 24 //
        -27,   // 25 //
        -23,   // 26 //
        -19,   // 27 //
        -16,   // 28 //
        -11,   // 29 //
        -6,    // 30 //
        -1     // 31 //
    };

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, 12, 0, 7);

        pEm->Timer0 = 0;
        pEm->Timer1 = 1;
        pP_ptr = pEm->pSin_parts_ptr + 4;
        pP_ptr->Size_x = 0x200;
        pEm->Timer3 = (Rnd() & 7) + 7;
        pEm->Timer2 = 5;

        pP_ptr = pEm->pSin_parts_ptr + 13;
        pP_ptr->Be_flg |= EM28_PARTS_BE_SPIT_GROW;
        pP_ptr[1].Be_flg |= EM28_PARTS_BE_SPIT_GROW;
        pP_ptr[2].Be_flg |= EM28_PARTS_BE_SPIT_GROW;

        pP_ptr = pEm->pSin_parts_ptr + 4;
        pP_ptr->Be_flg |= EM28_PARTS_BE_SPIT_GROW;

        if (pEm->Sce_free0 & 1)
        {
            pEm->Routine_2 = EM28_GROW_TWITCH_WAIT;
        }

        pP_ptr = pEm->pSin_parts_ptr + 2;

        pP_ptr->Poly_rgb = 0x608060;
        pP_ptr = pEm->pSin_parts_ptr + 4;
        pP_ptr->Poly_rgb = 0x608060;

        pP_ptr = pEm->pSin_parts_ptr + 9;
        pP_ptr->Poly_rgb = 0x608060;
        pP_ptr[1].Poly_rgb = 0x608060;
        pP_ptr[2].Poly_rgb = 0x608060;
        pP_ptr[3].Poly_rgb = 0x608060;

        pP_ptr = pEm->pSin_parts_ptr + 13;
        pP_ptr->Poly_rgb = 0x608060;
        pP_ptr[1].Poly_rgb = 0x608060;
        pP_ptr[2].Poly_rgb = 0x608060;

        pP_ptr = pEm->pSin_parts_ptr + 16;
        pP_ptr->Poly_rgb = 0x608060;
        pP_ptr[1].Poly_rgb = 0x608060;

        break;

    case EM28_GROW_TWITCH_WAIT:
        if ((UCHAR)pEm->Timer3-- <= 0)
        {
            pEm->Routine_2 = EM28_GROW_TWITCH;

            Snd_se_enem(8, pEm);

            Em28_me_tate_d = 3 - Rnd() % 6;
            Em28_me_yoko_d = 15 - Rnd() % 30;
        }

        break;

    case EM28_GROW_TWITCH:
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200))
        {
            pEm->Routine_2 = EM28_GROW_TWITCH_WAIT;
            pEm->Timer3 = (Rnd() & 7) + 7;
            {
                CHAR _t2 = pEm->Timer2;     // Timer2 before the decrement
                pEm->Timer2 = _t2 - 1;
                if ((UCHAR)_t2 <= 0)
                {
                    pEm->Routine_2 = EM28_GROW_HOLD;
                    pEm->Timer3 = 120;

                    pEm->Timer2 = 0;

                    Em28_me_tate_d = 0;
                    Em28_me_yoko_d = 0;

                    Snd_se_enem(9, pEm);
                }
            }
        }

        break;

    case EM28_GROW_HOLD:
        pEm->Timer0++;

        pEm->Hokan_flg = 0x30;
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x40);
        if ((UCHAR)pEm->Timer3-- <= 0)
        {
            pEm->Routine_2 = EM28_GROW_BODY;
            SetMove(pEm, 13, 0, 63);
        }
        break;

    case EM28_GROW_BODY:
        pEm->Timer0++;

        pEm->Routine_2 += JointMove(pEm, Kan, Seq, JOINT_FWD, 0x40);

        if (pEm->Timer0 & 0x10)
        {
            Em28_me_tate_d = 3 - Rnd() % 6;
            Em28_me_yoko_d = 15 - Rnd() % 30;
        }

        break;

    case EM28_GROW_END:
        pP_ptr = pEm->pSin_parts_ptr + 1;
        ((SHORT*)pP_ptr->pSa_dat_head)[6] = 0;

        *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM28_R1_WALK, RNO_INIT);

        pEm->Type &= ~EM_TYPE_SCE_FLG;

        pP_ptr = pEm->pSin_parts_ptr + 16;
        pP_ptr->Be_flg &= ~(EM28_PARTS_BE_SELF_SCALE | EM28_PARTS_BE_PARENT_SCALE);
        pP_ptr[1].Be_flg &= ~(EM28_PARTS_BE_SELF_SCALE | EM28_PARTS_BE_PARENT_SCALE);
        pP_ptr[2].Be_flg &= ~(EM28_PARTS_BE_SELF_SCALE | EM28_PARTS_BE_PARENT_SCALE);
        pP_ptr[3].Be_flg &= ~(EM28_PARTS_BE_SELF_SCALE | EM28_PARTS_BE_PARENT_SCALE);
        pP_ptr[4].Be_flg &= ~(EM28_PARTS_BE_SELF_SCALE | EM28_PARTS_BE_PARENT_SCALE);
        pP_ptr[5].Be_flg &= ~(EM28_PARTS_BE_SELF_SCALE | EM28_PARTS_BE_PARENT_SCALE);
        pP_ptr[6].Be_flg &= ~(EM28_PARTS_BE_SELF_SCALE | EM28_PARTS_BE_PARENT_SCALE);

        Em28_me_tate_d = 0;
        Em28_me_yoko_d = 0;
    }

    pEm->Timer1 *= -1;

    if (pEm->Timer0 >= 2 && pEm->Timer0 < 15)
    {
        pP_ptr = pEm->pSin_parts_ptr + 1;
        Sv.vx = 0x3F4 - (Rnd() << 2);
        Sv.vy = -200;
        Sv.vz = 0x200 - (Rnd() << 2);
        EspCall(0x00, 0, 1, (Rnd() << 3) + 0x17D0, Rnd() << 4, &pP_ptr->Workm, &Sv);
        Sv.vx = 0x3F4 - (Rnd() << 2);
        Sv.vy = -200;
        Sv.vz = 0x200 - (Rnd() << 2);
        EspCall(0x00, 0, 2, (Rnd() << 3) + 0x17D0, Rnd() << 4, &pP_ptr->Workm, &Sv);
    }

    if (pEm->Timer0 >= 2 && !(EF->Etc_flg & EM28_EF_SHRINK_DONE))
    {
        pP_ptr = pEm->pSin_parts_ptr + 1;
        ((SHORT*)pP_ptr->pSa_dat_head)[6] -= Em28_mv08_hen[(SCHAR)pEm->Timer2] * 3;
        pEm->Timer2++;
        pEm->Timer2 &= 0x1F;
        if (((SHORT*)pP_ptr->pSa_dat_head)[6] < 0)
        {
            ((SHORT*)pP_ptr->pSa_dat_head)[6] = 0;
            EF->Etc_flg |= EM28_EF_SHRINK_DONE | EM28_EF_BREATH;
        }
        Sa_parts_allmv(pEm, pP_ptr);
        Sa_parts_offset_allmv(pEm, pP_ptr);

        if (!((SCHAR)pEm->Timer2 & 1))
        {
            Sv.vx = 0x3F4 - (Rnd() << 2);
            Sv.vy = -200;
            Sv.vz = 0x200 - (Rnd() << 2);
            EspCallT(0x00, ESP_TYPE(0, 1) + ((Rnd() & 1) << ESP_TYPE_CLUT_SHIFT), (Rnd() << 3) + 0xC18, Rnd() << 4, &pP_ptr->Workm, &Sv);
        }
    }

    if (pEm->Timer0 >= 0xE7)
    {
        pP_ptr = pEm->pSin_parts_ptr + 4;
        if (pP_ptr->Size_x < ONE)
        {
            pP_ptr->Size_x += (pEm->Timer0 & 1) * 100 - 10;
            if ((SCHAR)pEm->Timer2 < 5)
            {
                Sv.vx = 0x40 - (Rnd() & 0x7F);
                Sv.vy = 0x40 - (Rnd() & 0x7F);
                Sv.vz = 0x40 - (Rnd() & 0x7F);
            }

            pP_ptr = pEm->pSin_parts_ptr + 2;
            if ((pP_ptr->Poly_rgb & 0xFF) != 0x80)
            {
                pP_ptr->Poly_rgb += 0x10001;
                pP_ptr = pEm->pSin_parts_ptr + 4;
                pP_ptr->Poly_rgb += 0x10001;
            }
        }
        else
        {
            pP_ptr->Be_flg &= ~(EM28_PARTS_BE_SELF_SCALE | EM28_PARTS_BE_PARENT_SCALE);
        }
    }

    if (pEm->Timer0 >= 0xA1)
    {
        pP_ptr = pEm->pSin_parts_ptr + 2;

        pP_ptr[2].Be_flg &= ~EM28_PARTS_BE_SPIT_GROW;
        if (pP_ptr->Size_x < ONE)
        {
            pP_ptr->Size_x += (pEm->Timer0 & 1) * 70 + 10;
            pP_ptr[1].Size_x += (pEm->Timer0 & 1) * 70 + 10;

            Sv.vx = 0x40 - (Rnd() & 0x7F);
            Sv.vy = 0x40;
            Sv.vz = 0x40 - (Rnd() & 0x7F);
            EspCall(0x00, 0, 1, (Rnd() << 2) + ONE, Rnd() << 4, &pP_ptr->Workm, &Sv);

            Sv.vy = -0x40;
            EspCallT(0x00, ESP_TYPE(0, 1) + ((Rnd() & 1) << ESP_TYPE_CLUT_SHIFT), (Rnd() << 2) + 0xC18, Rnd() << 4, &pP_ptr->Workm, &Sv);
        }
        else
        {
            pP_ptr->Be_flg &= ~(EM28_PARTS_BE_SELF_SCALE | EM28_PARTS_BE_PARENT_SCALE);
            pP_ptr[1].Be_flg &= ~(EM28_PARTS_BE_SELF_SCALE | EM28_PARTS_BE_PARENT_SCALE);
            if (!(pEm->Timer0 & 7))
            {
                Sv.vx = 0x40 - (Rnd() & 0x7F);
                Sv.vy = 0x40 - (Rnd() & 0x7F);
                Sv.vz = 0x40 - (Rnd() & 0x7F);
                EspCallT(0x00, ESP_TYPE(0, 1) + ((Rnd() & 1) << ESP_TYPE_CLUT_SHIFT), (Rnd() << 2) + 0xC18, Rnd() << 4, &pP_ptr->Workm, &Sv);
            }
        }
    }

    if (pEm->Timer0 >= 0x65)
    {
        pP_ptr = pEm->pSin_parts_ptr + 9;
        if (pP_ptr->Size_y < ONE)
        {
            pP_ptr->Size_y += Em28_mv08_hen[(SCHAR)pEm->Timer2] * 3;
            pP_ptr[1].Size_y += Em28_mv08_hen[(SCHAR)pEm->Timer2] * 3;
            pP_ptr[2].Size_y += Em28_mv08_hen[(SCHAR)pEm->Timer2] * 3;
            pP_ptr[3].Size_y += Em28_mv08_hen[(SCHAR)pEm->Timer2] * 3;
        }
        else
        {
            pP_ptr->Be_flg &= ~(EM28_PARTS_BE_SELF_SCALE | EM28_PARTS_BE_PARENT_SCALE);
            pP_ptr[1].Be_flg &= ~(EM28_PARTS_BE_SELF_SCALE | EM28_PARTS_BE_PARENT_SCALE);
            pP_ptr[2].Be_flg &= ~(EM28_PARTS_BE_SELF_SCALE | EM28_PARTS_BE_PARENT_SCALE);
            pP_ptr[3].Be_flg &= ~(EM28_PARTS_BE_SELF_SCALE | EM28_PARTS_BE_PARENT_SCALE);

            if ((pP_ptr->Poly_rgb & 0xFF) != 0x80)
            {
                pP_ptr->Poly_rgb += 0x10001;
                pP_ptr[1].Poly_rgb += 0x10001;
                pP_ptr[2].Poly_rgb += 0x10001;
                pP_ptr[3].Poly_rgb += 0x10001;
            }
        }

        if ((SCHAR)pEm->Timer2 < 15 || !(pEm->Timer0 & 7))
        {
            Sv.vx = 0x40 - (Rnd() & 0x7F);
            Sv.vy = 0x40 - (Rnd() & 0x7F);
            Sv.vz = 0x40 - (Rnd() & 0x7F);
            EspCall(0x00, 0, 1, (Rnd() << 3) + 0x830, Rnd() << 4, &pP_ptr->Workm, &Sv);
        }
    }

    if (pEm->Timer0 >= 0x3D)
    {
        pP_ptr = pEm->pSin_parts_ptr + 13;
        pP_ptr->Be_flg &= ~EM28_PARTS_BE_SPIT_GROW;
        pP_ptr[1].Be_flg &= ~EM28_PARTS_BE_SPIT_GROW;
        pP_ptr[2].Be_flg &= ~EM28_PARTS_BE_SPIT_GROW;
        if (pP_ptr->Size_y < ONE)
        {
            pP_ptr->Size_y += (pEm->Timer0 & 1) * 80 + 20;
            pP_ptr[1].Size_y += (pEm->Timer0 & 1) * 80 + 20;
            pP_ptr[2].Size_y += (pEm->Timer0 & 1) * 80 + 20;
            if (pEm->Timer0 & 1)
            {
                Sv.vx = 0x40 - (Rnd() & 0x7F);
                Sv.vy = 0x40 - (Rnd() & 0x7F);
                Sv.vz = 0x40 - (Rnd() & 0x7F);
            }
        }
        else
        {
            pP_ptr->Be_flg &= ~(EM28_PARTS_BE_SELF_SCALE | EM28_PARTS_BE_PARENT_SCALE);
            pP_ptr[1].Be_flg &= ~(EM28_PARTS_BE_SELF_SCALE | EM28_PARTS_BE_PARENT_SCALE);
            pP_ptr[2].Be_flg &= ~(EM28_PARTS_BE_SELF_SCALE | EM28_PARTS_BE_PARENT_SCALE);

            if ((pP_ptr->Poly_rgb & 0xFF) != 0x80)
            {
                pP_ptr->Poly_rgb += 0x10001;
                pP_ptr[1].Poly_rgb += 0x10001;
                pP_ptr[2].Poly_rgb += 0x10001;
            }
        }

        if ((SCHAR)pEm->Timer2 < 15)
        {
            Sv.vx = 0x40 - (Rnd() & 0x7F);
            Sv.vy = 0x40 - (Rnd() & 0x7F);
            Sv.vz = 0x40 - (Rnd() & 0x7F);
        }
    }

    if (pEm->Timer0 >= 2)
    {
        pP_ptr = pEm->pSin_parts_ptr + 16;
        if (pP_ptr->Size_y < ONE && !(EF->Etc_flg & EM28_EF_GROW_16Y))
        {
            pP_ptr->Size_y += Em28_mv08_hen[(SCHAR)pEm->Timer2] * 3;
            pP_ptr[1].Size_y += Em28_mv08_hen[(SCHAR)pEm->Timer2] * 3;

            Sv.vx = 0x40 - (Rnd() & 0x7F);
            Sv.vy = 0x40 - (Rnd() & 0x7F);
            Sv.vz = 0x40 - (Rnd() & 0x7F);
            EspCallT(0x00, ESP_TYPE(0, 1) + ((Rnd() & 1) << ESP_TYPE_CLUT_SHIFT), (Rnd() << 3) + 0xC18, Rnd() << 4, &pP_ptr->Workm, &Sv);
        }
        else
        {
            pP_ptr->Size_y = ONE;
            pP_ptr[1].Size_y = ONE;
            EF->Etc_flg |= EM28_EF_GROW_16Y;

            if (pEm->Timer0 >= 0xC9 && (pP_ptr->Poly_rgb & 0xFF) != 0x80)
            {
                pP_ptr->Poly_rgb += 0x10001;
                pP_ptr[1].Poly_rgb += 0x10001;
            }
        }

        if ((SCHAR)pEm->Timer2 < 15 || !(pEm->Timer0 & 7))
        {
            Sv.vx = 0x40 - (Rnd() & 0x7F);
            Sv.vy = 0x40 - (Rnd() & 0x7F);
            Sv.vz = 0x40 - (Rnd() & 0x7F);
        }

        if (pP_ptr->Size_x < ONE && !(EF->Etc_flg & EM28_EF_GROW_16XZ))
        {
            pP_ptr->Size_x += Em28_mv08_hen[(SCHAR)pEm->Timer2] * 3;
            pP_ptr[1].Size_x += Em28_mv08_hen[(SCHAR)pEm->Timer2] * 3;
            pP_ptr->Size_z += Em28_mv08_hen[(SCHAR)pEm->Timer2] * 3;
            pP_ptr[1].Size_z += Em28_mv08_hen[(SCHAR)pEm->Timer2] * 3;
        }
        else
        {
            pP_ptr->Size_x = ONE;
            pP_ptr[1].Size_x = ONE;
            pP_ptr->Size_z = ONE;
            pP_ptr[1].Size_z = ONE;
            EF->Etc_flg |= EM28_EF_GROW_16XZ;

            pP_ptr->Be_flg &= ~(EM28_PARTS_BE_SELF_SCALE | EM28_PARTS_BE_PARENT_SCALE);
            pP_ptr[1].Be_flg &= ~(EM28_PARTS_BE_SELF_SCALE | EM28_PARTS_BE_PARENT_SCALE);
        }
    }

    if (pEm->Timer0 >= 2)
    {
        pP_ptr = pEm->pSin_parts_ptr + 18;
        if (pP_ptr->Size_y < ONE && !(EF->Etc_flg & EM28_EF_GROW_18Y))
        {
            pP_ptr->Size_y += Em28_mv08_hen[(SCHAR)pEm->Timer2] * 3;
            pP_ptr[1].Size_y += Em28_mv08_hen[(SCHAR)pEm->Timer2] * 3;
            pP_ptr[2].Size_y += Em28_mv08_hen[(SCHAR)pEm->Timer2] * 3;
            pP_ptr[3].Size_y += Em28_mv08_hen[(SCHAR)pEm->Timer2] * 3;
            pP_ptr[4].Size_y += Em28_mv08_hen[(SCHAR)pEm->Timer2] * 3;

            Sv.vx = 0x40 - (Rnd() & 0x7F);
            Sv.vy = 0x40 - (Rnd() & 0x7F);
            Sv.vz = 0x40 - (Rnd() & 0x7F);
        }
        else
        {
            pP_ptr->Size_y = ONE;
            pP_ptr[1].Size_y = ONE;
            pP_ptr[2].Size_y = ONE;
            pP_ptr[3].Size_y = ONE;
            pP_ptr[4].Size_y = ONE;

            pP_ptr->Be_flg &= ~(EM28_PARTS_BE_SELF_SCALE | EM28_PARTS_BE_PARENT_SCALE);
            pP_ptr[1].Be_flg &= ~(EM28_PARTS_BE_SELF_SCALE | EM28_PARTS_BE_PARENT_SCALE);
            pP_ptr[2].Be_flg &= ~(EM28_PARTS_BE_SELF_SCALE | EM28_PARTS_BE_PARENT_SCALE);
            pP_ptr[3].Be_flg &= ~(EM28_PARTS_BE_SELF_SCALE | EM28_PARTS_BE_PARENT_SCALE);
            pP_ptr[4].Be_flg &= ~(EM28_PARTS_BE_SELF_SCALE | EM28_PARTS_BE_PARENT_SCALE);

            EF->Etc_flg |= EM28_EF_GROW_18Y;
        }

        if ((SCHAR)pEm->Timer2 < 15 || !(pEm->Timer0 & 7))
        {
            Sv.vx = 0x40 - (Rnd() & 0x7F);
            Sv.vy = 0x40 - (Rnd() & 0x7F);
            Sv.vz = 0x40 - (Rnd() & 0x7F);
        }

        if (pP_ptr->Size_x < ONE && !(EF->Etc_flg & EM28_EF_GROW_18XZ))
        {
            pP_ptr->Size_x += (pEm->Timer0 & 1) * 20 + 10;
            pP_ptr[1].Size_x += (pEm->Timer0 & 1) * 10 + 10;
            pP_ptr[2].Size_x += (pEm->Timer0 & 1) * 10 + 10;
            pP_ptr[3].Size_x += (pEm->Timer0 & 1) * 10 + 10;
            pP_ptr[4].Size_x += (pEm->Timer0 & 1) * 10 + 10;
            pP_ptr->Size_z += (pEm->Timer0 & 1) * 20 + 10;
            pP_ptr[1].Size_z += (pEm->Timer0 & 1) * 10 + 10;
            pP_ptr[2].Size_z += (pEm->Timer0 & 1) * 10 + 10;
            pP_ptr[3].Size_z += (pEm->Timer0 & 1) * 10 + 10;
            pP_ptr[4].Size_z += (pEm->Timer0 & 1) * 10 + 10;
        }
        else
        {
            pP_ptr->Size_x = ONE;
            pP_ptr[1].Size_x = ONE;
            pP_ptr[2].Size_x = ONE;
            pP_ptr[3].Size_x = ONE;
            pP_ptr[4].Size_x = ONE;
            pP_ptr->Size_z = ONE;
            pP_ptr[1].Size_z = ONE;
            pP_ptr[2].Size_z = ONE;
            pP_ptr[3].Size_z = ONE;
            pP_ptr[4].Size_z = ONE;
            EF->Etc_flg |= EM28_EF_GROW_18XZ;

            pP_ptr->Be_flg &= ~(EM28_PARTS_BE_SELF_SCALE | EM28_PARTS_BE_PARENT_SCALE);
            pP_ptr[1].Be_flg &= ~(EM28_PARTS_BE_SELF_SCALE | EM28_PARTS_BE_PARENT_SCALE);
            pP_ptr[2].Be_flg &= ~(EM28_PARTS_BE_SELF_SCALE | EM28_PARTS_BE_PARENT_SCALE);
            pP_ptr[3].Be_flg &= ~(EM28_PARTS_BE_SELF_SCALE | EM28_PARTS_BE_PARENT_SCALE);
            pP_ptr[4].Be_flg &= ~(EM28_PARTS_BE_SELF_SCALE | EM28_PARTS_BE_PARENT_SCALE);
        }
    }
}

static VOID Em28_mv09_br(ENEMY_WORK* pEm)
{
    register SHORT Dir1;    // Goto00_ck result: 0 when the player is within 0x338 of the facing
    register ULONG LL;      // distance to the player
    SVECTOR Sv;             // unused
    VECTOR V;               // unused
    MATRIX M;               // unused
    SHORT Ck0;              // Goto00_ck result: nonzero when the player is more than 0x5F4 off the facing
    SHORT Ck1;              // Goto00_ck result: nonzero when more than 0x400 off (counts Re_timer)

    LL = pEm->L_pl;

    Ck0 = Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, (ANGLE_90 + 500));
    Dir1 = Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, (ANGLE_90 - 200));
    Ck1 = Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, ANGLE_90);

    if (Ck1)
    {
        EF->Re_timer += 2;
    }

    if (Ck0 && LL < 5000 && EF->Re_timer > 90)
    {
        *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM28_R1_TURN, RNO_INIT);
    }

    if (!Dir1 && LL < 3500 && !G.Player.Damage_cnt && !EF->At_timer && pEm->Timer0 < 30)
    {
        *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM28_R1_SWIPE, RNO_INIT);
    }

    if (LL > 3500)
    {
        *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM28_R1_WALK, RNO_INIT);
    }
}

static VOID Em28_mv09(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, 1, 0, 63);
        pEm->Routine_2 = EM28_MOVE_LOOP;

        pEm->Neck_flg &= ~NECK_FLG_LOCK_BODY_YAW;

        pEm->Timer0 = (Rnd() & 0x1F) + 130;

        pEm->Spd_x = 10;
        pEm->Spd_z = 0;

    case EM28_MOVE_LOOP:
        if (pEm->Spd_x >= 16)
        {
            Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 4);
        }
        if (pEm->Spd_x >= 11)
        {
            Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 4);
        }

        JointMove(pEm, Kan, Seq, JOINT_REV, 0x40);
        Add_speedXZ(pEm, ANGLE_180);

        if ((USHORT)pEm->Timer0-- <= 0)
        {
            *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM28_R1_WALK, RNO_INIT);
        }
    }
}

static VOID Em28_firedm(ENEMY_WORK* pEm)
{
    register PARTS_W* pP_ptr;   // part being updated

    pP_ptr = pEm->pSin_parts_ptr;
    EspCall(0x05, 4, 0, (Rnd() << 2) + 0x1FA0, pEm->Cdir_y, &pP_ptr[2].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    EspCall(0x05, 4, 0, (Rnd() << 2) + 0x1FA0, pEm->Cdir_y, &pP_ptr[0].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    EspCall(0x05, 4, 0, (Rnd() << 2) + 0x17D0, pEm->Cdir_y, &pP_ptr[5].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    EspCall(0x05, 4, 0, (Rnd() << 2) + 0x17D0, pEm->Cdir_y, &pP_ptr[16].Workm, 0);
}

static VOID Em28_ryudm(ENEMY_WORK* pEm)
{
    register PARTS_W* pP_ptr;   // part being updated

    pP_ptr = pEm->pSin_parts_ptr;
    EspCall(0x04, 7, 1, (Rnd() << 2) + 0x17D0, pEm->Cdir_y, &pP_ptr[2].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    EspCall(0x04, 7, 1, (Rnd() << 2) + 0x1FA0, pEm->Cdir_y, &pP_ptr[0].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    EspCall(0x04, 7, 1, (Rnd() << 2) + ONE, pEm->Cdir_y, &pP_ptr[5].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    EspCall(0x04, 7, 1, (Rnd() << 2) + ONE, pEm->Cdir_y, &pP_ptr[16].Workm, 0);
}

static VOID Em28_bomdm(ENEMY_WORK* pEm)
{
    register PARTS_W* pP_ptr;   // part being updated

    pP_ptr = pEm->pSin_parts_ptr;
    EspCall(0x05, 4, 0, (Rnd() << 2) + 0x1FA0, pEm->Cdir_y, &pP_ptr[2].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    EspCall(0x05, 4, 0, (Rnd() << 2) + 0x13E8, pEm->Cdir_y, &pP_ptr[0].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    EspCall(0x05, 4, 0, (Rnd() << 2) + ONE, pEm->Cdir_y, &pP_ptr[16].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    EspCall(0x04, 7, 1, (Rnd() << 2) + ONE, pEm->Cdir_y, &pP_ptr[2].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    EspCall(0x04, 7, 1, (Rnd() << 2) + ONE, pEm->Cdir_y, &pP_ptr[0].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    EspCall(0x04, 7, 1, (Rnd() << 2) + 0xC18, pEm->Cdir_y, &pP_ptr[13].Workm, 0);
}

static VOID Em28_bom2dm(ENEMY_WORK* pEm)
{
    register PARTS_W* pP_ptr;   // part being updated

    pP_ptr = pEm->pSin_parts_ptr;
    EspCall(0x05, 4, 0, (Rnd() << 2) + 0x3328, pEm->Cdir_y, &pP_ptr[2].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    EspCall(0x05, 4, 0, (Rnd() << 2) + 0x3E58, pEm->Cdir_y, &pP_ptr[0].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    EspCall(0x05, 4, 0, (Rnd() << 2) + 0x3328, pEm->Cdir_y, &pP_ptr[16].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    EspCall(0x05, 4, 0, (Rnd() << 2) + 0x2770, pEm->Cdir_y, &pP_ptr[10].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    EspCall(0x05, 4, 0, (Rnd() << 2) + 0x17D0, pEm->Cdir_y, &pP_ptr[3].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    EspCall(0x05, 4, 0, (Rnd() << 2) + 0x2770, pEm->Cdir_y, &pP_ptr[9].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    EspCall(0x05, 4, 0, (Rnd() << 2) + 0x2770, pEm->Cdir_y, &pP_ptr[5].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    EspCall(0x04, 7, 1, (Rnd() << 2) + 0x17D0, pEm->Cdir_y, &pP_ptr[2].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    EspCall(0x04, 7, 1, (Rnd() << 2) + 0x17D0, pEm->Cdir_y, &pP_ptr[0].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    EspCall(0x04, 7, 1, (Rnd() << 2) + 0x17D0, pEm->Cdir_y, &pP_ptr[13].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    EspCall(0x04, 7, 1, (Rnd() << 2) + 0x17D0, pEm->Cdir_y, &pP_ptr[9].Workm, 0);
}

static VOID Em28_spdm(ENEMY_WORK* pEm, UCHAR Flg)
{
    SVECTOR Sv;                 // random offset for EspCall
    register PARTS_W* pP_ptr;   // part emitting the effect

    pP_ptr = pEm->pSin_parts_ptr;
    Sv.vx = 0x80 - Rnd();
    Sv.vy = -0x368 - Rnd();
    Sv.vz = 0x80 - Rnd();
    EspCall(0x06, 0, 0, (Rnd() << 3) + 0x17D0, pEm->Cdir_y, &pP_ptr->Workm, &Sv);
    pP_ptr = pEm->pSin_parts_ptr;
    Sv.vx = 0x80 - Rnd();
    Sv.vy = 0x80 - Rnd();
    Sv.vz = 0x80 - Rnd();
    EspCall(0x06, 0, 0, (Rnd() << 3) + 0x17D0, pEm->Cdir_y, &pP_ptr->Workm, &Sv);

    pP_ptr = pEm->pSin_parts_ptr + 1;
    Sv.vx = 0x80 - Rnd();
    Sv.vy = -0x368 - Rnd();
    Sv.vz = 0x80 - Rnd();
    EspCall(0x06, 0, 0, (Rnd() << 3) + 0x1BB8, pEm->Cdir_y, &pP_ptr->Workm, &Sv);
    pP_ptr = pEm->pSin_parts_ptr + 1;
    Sv.vx = 0x80 - Rnd();
    Sv.vy = 0x80 - Rnd();
    Sv.vz = 0x80 - Rnd();
    EspCall(0x06, 0, 0, (Rnd() << 3) + 0x1BB8, pEm->Cdir_y, &pP_ptr->Workm, &Sv);

    pP_ptr = pEm->pSin_parts_ptr + 9;
    Sv.vx = 0x80 - Rnd();
    Sv.vy = 0x80 - Rnd();
    Sv.vz = 0x80 - Rnd();
    EspCall(0x06, 0, 0, (Rnd() << 3) + 0x13E8, pEm->Cdir_y, &pP_ptr->Workm, &Sv);

    pP_ptr = pEm->pSin_parts_ptr + 5;
    Sv.vx = 0x80 - Rnd();
    Sv.vy = 0x80 - Rnd();
    Sv.vz = 0x80 - Rnd();
    EspCall(0x06, 0, 0, (Rnd() << 3) + 0x13E8, pEm->Cdir_y, &pP_ptr->Workm, &Sv);

    pP_ptr = pEm->pSin_parts_ptr + 3;
    Sv.vx = 0x80 - Rnd();
    Sv.vy = 0x80 - Rnd();
    Sv.vz = 0x80 - Rnd();
    EspCall(0x06, 0, 0, (Rnd() << 3) + 0x13E8, pEm->Cdir_y, &pP_ptr->Workm, &Sv);

    if (Flg)
    {
        pP_ptr = pEm->pSin_parts_ptr + 2;
        EspCall(0x04, 7, 1, (Rnd() << 2) + 0x17D0, pEm->Cdir_y, &pP_ptr->Workm, 0);
        pP_ptr = pEm->pSin_parts_ptr;
        EspCall(0x04, 7, 1, (Rnd() << 2) + 0x1FA0, pEm->Cdir_y, &pP_ptr->Workm, 0);
    }
}

static VOID Em28_mgdm(ENEMY_WORK* pEm)
{
    register PARTS_W* pP_ptr;   // part 0, supplies the effect height
    SVECTOR Sv0;                // EspCall position / rotation scratch
    SVECTOR Sv1;                // rotated start offset
    SVECTOR Sv2;                // rotated per-step spacing
    MATRIX M;                   // rotation about Mg_dir
    SHORT Dir;                  // Mg_dir copy used as the effect angle

    switch (EF->Mg_rout0)
    {
    case 1:
        EF->Mg_rout0 = 2;
        EF->Mg_timer0 = 0;
        EF->Mg_dir = Direction_ck(pEm->Pos_x, pEm->Pos_z, G.Player.Pos_x, G.Player.Pos_z);

    case 2:
        Sv0.vx = 0;
        Dir = Sv0.vy = EF->Mg_dir;
        Sv0.vz = 0;
        RotMatrix(&Sv0, &M);

        Sv0.vx = -((SCHAR)EF->Mg_timer0 * 200) - 200;
        Sv0.vy = 200;
        ApplyMatrixSV(&M, &Sv0, &Sv1);

        Sv0.vx = -200;
        Sv0.vy = 0;
        Sv0.vz = 0;
        ApplyMatrixSV(&M, &Sv0, &Sv2);

        pP_ptr = pEm->pSin_parts_ptr;
        Sv0.vx = Sv1.vx + pEm->Pos_x;
        Sv0.vy = pP_ptr->Workm.t[1];
        Sv0.vz = Sv1.vz + pEm->Pos_z;
        EspCall(0x00, 1, 1, 0x1080 - (SCHAR)EF->Mg_timer0 * 160 - Rnd(), Dir, &GsIDMATRIX, &Sv0);

        EF->Mg_timer0++;
        Sv0.vx = Sv1.vx + pEm->Pos_x + Sv2.vx - (SHORT)(Rnd() - 0x80);
        Sv0.vz = Sv1.vz + pEm->Pos_z + Sv2.vz - (SHORT)(Rnd() - 0x80);
        EspCall(0x00, 1 - (Rnd() & 1), 1, 0x1080 - (SCHAR)EF->Mg_timer0 * 160 - Rnd(), Dir, &GsIDMATRIX, &Sv0);

        if ((SCHAR)EF->Mg_timer0 == 1)
        {
            EspCall(0x00, 2, 1, ONE, Dir + ANGLE_180, &GsIDMATRIX, &Sv0);
        }

        EF->Mg_timer0++;
        Sv0.vx = Sv1.vx + pEm->Pos_x + (Sv2.vx << 1);
        Sv0.vz = Sv1.vz + pEm->Pos_z + (Sv2.vz << 1);
        EspCall(0x00, 1, 1, 0x1080 - (SCHAR)EF->Mg_timer0 * 160 - Rnd(), Dir, &GsIDMATRIX, &Sv0);

        EF->Mg_timer0++;
        Sv0.vx = Sv1.vx + pEm->Pos_x + Sv2.vx * 3 - (SHORT)(Rnd() - 0x80);
        Sv0.vz = Sv1.vz + pEm->Pos_z + Sv2.vz * 3 - (SHORT)(Rnd() - 0x80);
        EspCall(0x00, 1 - (Rnd() & 1), 1, 0x1080 - (SCHAR)EF->Mg_timer0 * 160 - Rnd(), Dir, &GsIDMATRIX, &Sv0);

        if ((SCHAR)EF->Mg_timer0++ > 12)
        {
            EF->Mg_rout0 = 0;
        }
        break;
    case 0:
    }
}

static VOID Em28_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    SVECTOR Sv;                 // effect position / offset for EspCall
    MATRIX M;                   // rotation toward the player
    register PARTS_W* pP;       // part the effect is spawned from
    SHORT Dir;                  // angle from enemy to player
    SHORT Ck;                   // Goto00_ck result: 0 within 450 (angle) of the facing turned by -0x23E
    LONG Ofs;                   // angular spread (0x200)

    if (!pEm->Routine_2)
    {
        Em28_me_tate_d = 3 - Rnd() % 6;
        Em28_me_yoko_d = 15 - Rnd() % 30;

        if (pEm->Routine_1 != ITEM_16)
        {
            pP = pEm->pSin_parts_ptr + 1;

            Dir = Direction_ck(pEm->Pos_x, pEm->Pos_z, G.Player.Pos_x, G.Player.Pos_z);

            Sv.vx = 0;
            Sv.vy = Dir;
            Sv.vz = 0x80 - Rnd();
            RotMatrix(&Sv, &M);
            Sv.vx = 800;
            Sv.vy = 0;
            if (!pEm->Damage_no)
            {
                Sv.vx = 500;
                Sv.vy = 200;
            }
            ApplyMatrixSV(&M, &Sv, &Sv);
            Sv.vx += pP->Workm.t[0];
            Sv.vy += pP->Workm.t[1];
            Sv.vz += pP->Workm.t[2];
            EspCall(0x00, 1, 1, (Rnd() << 3) + 0x1FA0, Dir, &GsIDMATRIX, &Sv);
            if (Em28_Dm_cnt[pEm->Routine_1 - 1][0] > 3)
            {
                Sv.vy += 0x40 - (Rnd() & 0x3F);
                EspCall(0x00, 0, 1, (Rnd() << 3) + 0x1FA0, Dir, &GsIDMATRIX, &Sv);
            }

            if (!(Rnd() & 3))
            {
                EspCall(0x00, 0, 2, 0x17D0, Dir, &GsIDMATRIX, &Sv);
                Ofs = ANGLE_45;
                EspCall(0x1F, 0, 1, 0x17D0, Dir - ((Rnd() << 2) - Ofs), &GsIDMATRIX, &Sv);
            }
        }

        if (S8(EF->Ude_life))
        {
            EF->Ude_life -= Em28_Dm_cnt[pEm->Routine_1 - 1][1];
            if (S8(EF->Ude_life) <= 0)
            {
                EF->Ude_life = 1;
            }
            pEm->Cdir_y -= 0x23E;
            Ck = Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 450);
            pEm->Cdir_y += 0x23E;
            if (!Ck && S8(EF->Ude_life) == 1)
            {
                EF->Ude_life = 0;
            }
        }

        if (pEm->Routine_1 == ITEM_09)
        {
            Em28_bomdm(pEm);
        }

        if (pEm->Routine_1 == ITEM_17)
        {
            Em28_bom2dm(pEm);
        }

        if (pEm->Routine_1 == ITEM_10)
        {
            Em28_firedm(pEm);
        }

        if (pEm->Routine_1 == ITEM_11)
        {
            Em28_ryudm(pEm);
        }

        if (pEm->Routine_1 == ITEM_14)
        {
            Em28_spdm(pEm, 1);
        }

        if (pEm->Routine_1 == ITEM_16 && !EF->Fire_c)
        {
            Em28_firedm(pEm);
            EF->Fire_c = 45;
        }

        if ((pEm->Routine_1 == ITEM_05 || pEm->Routine_1 == ITEM_06) && !EF->Mg_rout0)
        {
            EF->Mg_rout0 = 1;
        }
        EF->Etc_flg &= ~EM28_EF_DIE_RESTORE;

        if (S8(EF->Dm_cnt))
        {
            *(LONG*)&pEm->Routine_0 = pEm->Tmp_routine;
            if (pEm->Routine_0 != EM_R0_DAMAGE)
            {
                Em28_Move(pEm, Kan, Seq);
                return;
            }

            if ((EF->Etc_flg & EM28_EF_KNOCKBACK2) && !S8(EF->Ude_life))
            {
                EF->Ude_life = 1;
            }
        }
    }

    if (!S8(EF->Ude_life))
    {
        Em28_dm00(pEm, Kan, Seq);
        return;
    }

    Em28_dm[pEm->Routine_1 - 1][pEm->Damage_no](pEm, Kan, Seq);
}

static VOID Em28_dm00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    SVECTOR Sv;                 // random offset for EspCall
    register PARTS_W* pP;       // part being updated

    EF->Dm_cnt |= 0x52;

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, 2, 0, 31);
        pEm->Routine_2 = EM28_ARMLOSS_DETACH;

        EF->Etc_flg |= EM28_EF_ARM_LOST;
        pP = pEm->pSin_parts_ptr + 9;
        pP->Be_flg |= EM28_PARTS_BE_MANUAL_XFORM;

        pEm->Neck_flg &= ~NECK_FLG_LOCK_BODY_YAW;

        EF->Etc_flg |= EM28_EF_KNOCKBACK;

    case EM28_ARMLOSS_DETACH:
        if (pEm->Move_cnt == 35)
        {
            Pad_vib_set1(8, 150, 0);
        }
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x80))
        {
            pEm->Routine_2 = EM28_ARMLOSS_STAGGER;

            pP = pEm->pSin_parts_ptr + 10;
            pP[0].Be_flg |= EM28_PARTS_BE_FIXED_ROT;

            pP[1].Be_flg |= EM28_PARTS_BE_FIXED_ROT;

            pP[2].Be_flg |= EM28_PARTS_BE_FIXED_ROT;

            SetMove(pEm, 9, 0, 31);

            pEm->Timer0 = 180;

            pEm->Timer3 = 0;
        }

        Add_speedXZ(pEm, 0);

        pP = pEm->pSin_parts_ptr + 1;

        MulMatrix0(&pP->Workm, pP[8].M, &pP[8].Workm);
        break;

    case EM28_ARMLOSS_STAGGER:
        if ((UCHAR)pEm->Timer3-- <= 0)
        {
            pEm->Timer3 = (Rnd() & 1) + 1;
            pEm->Timer1 = 32 - (Rnd() & 0x3F);

            pEm->Spd_x = 16 - (Rnd() & 0x1F);
            pEm->Spd_z = 16 - (Rnd() & 0x1F);
        }
        pEm->Cdir_y += pEm->Timer1;
        pEm->Pos_x += pEm->Spd_x;
        pEm->Pos_z += pEm->Spd_z;

        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x80);

        if ((USHORT)pEm->Timer0-- <= 0)
        {
            pEm->Routine_2 = EM28_ARMLOSS_REGROW_INIT;

            pEm->pSin_parts_ptr[9].Timer0 = 0xFF;
        }

        if (!(pEm->Timer0 & 3))
        {
            pP = pEm->pSin_parts_ptr + 1;

            Sv.vx = pP[8].Pos_x - (SHORT)((Rnd() & 0x7F) - 0x40);
            Sv.vy = pP[8].Pos_y - (SHORT)((Rnd() & 0x7F) - 0x40);
            Sv.vz = pP[8].Pos_z - (SHORT)((Rnd() & 0x7F) - 0x40);
            EspCall(0x00, 1, 1, (Rnd() << 3) + ONE, pEm->Cdir_y - ANGLE_90, &pP->Workm, &Sv);
        }

        break;

    case EM28_ARMLOSS_REGROW_INIT:
        SetMove(pEm, 11, 0, 31);
        pEm->Routine_2 = EM28_ARMLOSS_REGROW;

    case EM28_ARMLOSS_REGROW:
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x80))
        {
            pEm->Routine_2 = EM28_ARMLOSS_RECOVER;
            SetMove(pEm, 3, 0, 31);
        }
        break;

    case EM28_ARMLOSS_RECOVER:
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x80))
        {
            *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM28_R1_WALK, RNO_INIT);
            EF->Ude_life = 6;

            EF->Dm_cnt &= 0x7F;

            EF->Etc_flg &= ~EM28_EF_KNOCKBACK;
        }
    }

    if (!(pEm->Move_cnt & 0xF))
    {
        Em28_me_tate_d = 3 - Rnd() % 6;
        Em28_me_yoko_d = 15 - Rnd() % 30;
    }
}

static VOID Em28_ude(ENEMY_WORK* pEm, PARTS_W* pP_ptr)
{
    register VECTOR* pPos;      // world position of the arm part
    register PARTS_W* pO;       // arm segment being scaled / faded
    SVECTOR Sv;                 // random offset for EspCall
    register ULONG i;

    if (EF->Etc_flg & EM28_EF_ARM_LOST)
    {
        pP_ptr->Be_flg |= EM28_PARTS_BE_MANUAL_XFORM;
        EF->Etc_flg |= EM28_EF_ARM_REGROW;
        EF->Etc_flg &= ~EM28_EF_ARM_LOST;

        PF->Ude_rout0 = 0;
    }

    if (EF->Etc_flg & EM28_EF_ARM_REGROW)
    {
        pO = pEm->pSin_parts_ptr + 1;
        pPos = (VECTOR*)pP_ptr->Workm.t;
        switch (PF->Ude_rout0)
        {
        case 0:
            PF->Ude_rout0 = 1;

            pP_ptr->Timer0 = 100;
            pP_ptr->Timer2 = 4;
            pP_ptr->Timer1 = 0;

            Sv.vx = pP_ptr->Pos_x - (SHORT)((Rnd() & 0x7F) - 0x40);
            Sv.vy = pP_ptr->Pos_y - (SHORT)((Rnd() & 0x7F) - 0x40);
            Sv.vz = pP_ptr->Pos_z - (SHORT)((Rnd() & 0x7F) - 0x40);
            EspCall(0x00, 1, 1, 0x1F40, pEm->Cdir_y - ANGLE_90, &pO->Workm, &Sv);

        case 1:
            pP_ptr->Timer1++;

            if (pP_ptr->Timer1 < 90)
            {
                if (!(pP_ptr->Timer1 & 3))
                {
                    Sv.vx = pP_ptr->Pos_x - (SHORT)((Rnd() & 0x7F) - 0x40);
                    Sv.vy = pP_ptr->Pos_y - (SHORT)((Rnd() & 0x7F) - 0x40);
                    Sv.vz = pP_ptr->Pos_z - (SHORT)((Rnd() & 0x7F) - 0x40);
                    EspCall(0x00, 0, 1, (Rnd() << 3) + ONE, pEm->Cdir_y - ANGLE_90, &pO->Workm, &Sv);

                    Sv.vx = 0x40 - (Rnd() & 0x7F);
                    Sv.vy = 0x40 - (Rnd() & 0x7F);
                    Sv.vz = 0x40 - (Rnd() & 0x7F);
                    EspCall(0x00, 0, 1, (Rnd() << 3) + ONE, 0, &pP_ptr->Workm, &Sv);
                }
            }

            pP_ptr->Timer0 += 30;
            pPos->vy += pP_ptr->Timer0;

            if (pEm->Ground - 200 < pPos->vy)
            {
                pPos->vy = pEm->Ground - 200;
                pP_ptr->Timer2--;
                pP_ptr->Timer0 *= -1;
                pP_ptr->Timer0 >>= 1;

                Sv.vx = 0x40 - (Rnd() & 0x7F);
                Sv.vy = 0x40 - (Rnd() & 0x7F);
                Sv.vz = 0x40 - (Rnd() & 0x7F);
                EspCall(0x00, 0, 1, (Rnd() << 3) + ONE, 0, &pP_ptr->Workm, &Sv);

                if (!S8(pP_ptr->Timer2))
                {
                    PF->Ude_rout0 = 2;
                }
            }

            break;

        case 2:
            PF->Ude_rout0 = 3;
            i = 4;
            do
            {
                pO = &pP_ptr[i] - 1;
                pO->Be_flg |= EM28_PARTS_BE_AXIS_SCALE;
                pO->Size_x = ONE;
                pO->Size_y = ONE;
                pO->Size_z = ONE;
            }
            while (--i);

            pP_ptr->Timer0 = 0;

        case 3:
            pP_ptr->Timer0++;

            pPos->vy += 2;
            i = 4;
            do
            {
                pO = &pP_ptr[i] - 1;
                pO->Be_flg |= EM28_PARTS_BE_AXIS_SCALE;
                pO->Size_x += 20;
                pO->Size_y -= 40;
                pO->Size_z += 20;
                pO->Poly_rgb -= 0x10001;
            }
            while (--i);

            if (!(pP_ptr->Timer0 & 1))
            {
                Sv.vx = 0x80 - Rnd();
                Sv.vy = 0x80 - Rnd();
                Sv.vz = 0x80 - Rnd();
                EspCall(0x00, 0, 1, (Rnd() << 2) + 0x448, 0, &pP_ptr[(Rnd() & 1) + 1].Workm, &Sv);
            }

            if (pP_ptr->Size_y < 40)
            {
                PF->Ude_rout0 = 4;
            }

            break;

        case 4:
            i = 4;
            do
            {
                pO = &pP_ptr[i] - 1;
                Late_set(&pO->Attribute, 1);
                pO->Attribute |= PARTS_ATTR_SEMI_ON;
                pO->Poly_rgb -= 0x2000;
            }
            while (--i);

            PF->Ude_rout0 = 5;

        case 5:
            if (pP_ptr->Poly_rgb & 0xFF)
            {
                i = 4;
                do
                {
                    pO = &pP_ptr[i] - 1;
                    pO->Poly_rgb -= 0x10001;
                }
                while (--i);
            }
            if (pP_ptr->Poly_rgb & 0xFF00)
            {
                i = 4;
                do
                {
                    pO = &pP_ptr[i] - 1;
                    pO->Poly_rgb -= 0x100;
                }
                while (--i);
                break;
            }

            PF->Ude_rout0 = 6;
            break;

        case 6:
            i = 4;
            do
            {
                pO = &pP_ptr[i] - 1;
                pO->Attribute &= ~PARTS_ATTR_SEMI_ON;
                pO->Be_flg &= ~EM28_PARTS_BE_AXIS_SCALE;
                pO->Be_flg |= EM28_PARTS_BE_SELF_SCALE;
                pO->Be_flg &= ~EM28_PARTS_BE_MANUAL_XFORM;
                pO->Be_flg &= ~EM28_PARTS_BE_FIXED_ROT;
                if (i != 1)
                {
                    pO->Be_flg |= EM28_PARTS_BE_PARENT_SCALE;
                }

                pO->Poly_rgb = 0x508050;
                pO->Size_x = ONE;
                pO->Size_y = 0;
                pO->Size_z = ONE;
            }
            while (--i);
            PF->Ude_rout0 = 7;

            pP_ptr->Timer0 = 0;

        case 7:
            if (pP_ptr->Timer0 == 255)
            {
                PF->Ude_rout0 = 8;
                pP_ptr->Timer2 = 4;

                pP_ptr->Timer0 = 0;

                pP_ptr->Timer1 = 1;

                pP_ptr->Timer3 = 0;
            }

            break;

        case 8:
            pP_ptr->Timer0++;
            if (!(pP_ptr->Timer0 & 3))
            {
                Sv.vx = 0x80 - Rnd();
                Sv.vy = 0x80 - Rnd();
                Sv.vz = 0x80 - Rnd();
                EspCall(0x00, 0, 1, (Rnd() << 3) + 0xC18, pEm->Cdir_y - ANGLE_90, &pP_ptr->Workm, &Sv);

                Sv.vx = 0x80 - Rnd();
                Sv.vy = 0x80 - Rnd();
                Sv.vz = 0x80 - Rnd();
                EspCall(0x00, 1, 2, (Rnd() << 3) + 0x830, pEm->Cdir_y - ANGLE_90, &pP_ptr->Workm, &Sv);
            }

            if (pP_ptr->Timer0 > 60 && (pP_ptr->Poly_rgb & 0xFF) != 0x80)
            {
                pO = pP_ptr;
                i = 4;
                do
                {
                    pO->Poly_rgb += 0x80008;
                    pO++;
                }
                while (--i);
            }

            pO = &pP_ptr[(SCHAR)pP_ptr->Timer2] - 1;
            pO->Size_y += 0xF0 + pP_ptr->Timer1 * 120;

            pP_ptr->Timer1 *= -1;
            if (pO->Size_y > ONE)
            {
                pO->Size_y = ONE;
                pO->Be_flg &= ~EM28_PARTS_BE_SELF_SCALE;
                pO[1].Be_flg &= ~EM28_PARTS_BE_PARENT_SCALE;
                pP_ptr->Timer2--;
                pEm->Timer3 = 0;
                if (!S8(pP_ptr->Timer2))
                {
                    PF->Ude_rout0 = 9;
                }
            }

        case 9:
        }
    }
}

static VOID Em28_dm01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;   // part being updated
    SVECTOR Sv;                 // unused; reserves a stack slot
    MATRIX M;                   // unused; reserves a stack slot

    EF->Dm_cnt |= 0x82;

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, 6, 0, 7);
        pEm->Routine_2 = EM28_FLINCH_PLAY;
        pEm->Neck_flg &= ~NECK_FLG_LOCK_BODY_YAW;

        pEm->Timer0 = 0;

        pP_ptr = pEm->pSin_parts_ptr;
        pEm->Cdir_y += pP_ptr->Cdir_y;
        pP_ptr->Cdir_y = 0;

        EF->Etc_flg |= EM28_EF_KNOCKBACK2;

    case EM28_FLINCH_PLAY:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200))
        {
            *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM28_R1_WALK, RNO_INIT);

            EF->Dm_cnt &= 0x7F;

            pP_ptr = pEm->pSin_parts_ptr + 2;
            pP_ptr[0].Be_flg &= ~(EM28_PARTS_BE_SELF_SCALE | EM28_PARTS_BE_PARENT_SCALE);
            pP_ptr[1].Be_flg &= ~(EM28_PARTS_BE_SELF_SCALE | EM28_PARTS_BE_PARENT_SCALE);

            EF->Etc_flg &= ~EM28_EF_KNOCKBACK2;
        }

        Add_speedXZ(pEm, 0);
    }

    if (!(pEm->Move_cnt & 0xF))
    {
        Em28_me_tate_d = 3 - Rnd() % 6;
        Em28_me_yoko_d = 15 - Rnd() % 30;
    }
}

static VOID Em28_dm02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;   // part being updated
    SVECTOR Sv;                 // unused; reserves a stack slot
    register PARTS_W* pP;       // part receiving the effect

    EF->Dm_cnt |= 0x82;

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, 6, 0, 7);
        pEm->Routine_2 = EM28_FLINCH_PLAY;
        pEm->Neck_flg &= ~NECK_FLG_LOCK_BODY_YAW;

        pP_ptr = pEm->pSin_parts_ptr;
        pEm->Cdir_y += pP_ptr->Cdir_y;
        pP_ptr->Cdir_y = 0;
        if (pEm->Routine_1 == ITEM_17)
        {
            Em28_ryudm(pEm);
        }
        EF->Etc_flg |= EM28_EF_KNOCKBACK2;

    case EM28_FLINCH_PLAY:
        if (pEm->Routine_1 == ITEM_14 && !(pEm->Move_cnt & 3))
        {
            Em28_spdm(pEm, 0);
        }

        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200))
        {
            SetMove(pEm, 10, 0, 63);
            pEm->Routine_2 = EM28_FLINCH_PLAY2;
            pEm->Neck_flg &= ~NECK_FLG_LOCK_BODY_YAW;

            pP = pEm->pSin_parts_ptr + 9;
            EspCall(0x04, 7, 1, (Rnd() << 2) + 0x17D0, pEm->Cdir_y, &pP->Workm, 0);

            pP = pEm->pSin_parts_ptr + 13;
            EspCall(0x04, 7, 1, (Rnd() << 2) + 0x1FA0, pEm->Cdir_y, &pP->Workm, 0);

            pP = pEm->pSin_parts_ptr + 3;
            EspCall(0x04, 7, 1, (Rnd() << 2) + ONE, pEm->Cdir_y, &pP->Workm, 0);

            pP = pEm->pSin_parts_ptr + 1;
            EspCall(0x04, 7, 1, (Rnd() << 2) + ONE, pEm->Cdir_y, &pP->Workm, 0);

            if (pEm->Routine_1 == ITEM_14)
            {
                Em28_spdm(pEm, 1);
            }
        }
        Add_speedXZ(pEm, 0);
        break;

    case EM28_FLINCH_PLAY2:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x40))
        {
            *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM28_R1_WALK, RNO_INIT);

            EF->Dm_cnt &= 0x7F;
        }
        Add_speedXZ(pEm, 0);
    }

    if (!(pEm->Move_cnt & 3))
    {
        Em28_me_tate_d = 3 - Rnd() % 6;
        Em28_me_yoko_d = 15 - Rnd() % 30;
    }
}

static VOID Em28_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (EF->Etc_flg & EM28_EF_DIE_RESTORE)
    {
        pEm->Life = 0;
        *(LONG*)&pEm->Routine_0 = pEm->Tmp_routine;
        Em28_Move(pEm, Kan, Seq);
        return;
    }
    Em28_die00(pEm, Kan, Seq);
}

static VOID Em28_die00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;   // part being updated
    register ULONG i;
    register ULONG j;           // part index inside the loop that sets the axis scales
    SVECTOR Sv;                 // random offset for EspCall
    register KAGE_WORK* pKage;  // shadow work of this enemy
    SHORT n;                    // number of enemy 0x27 works still to spawn
    ENEMY_WORK* pWk;            // spawned enemy 0x27 work

    SHORT Em28_die00_hen[8] =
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

    pKage = (KAGE_WORK*)pEm->pKage_work;

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        Em_dead_flg_on(pEm);

        SetMove(pEm, 7, 0, 63);

        if (EF->Etc_flg & EM28_EF_KNOCKBACK)
        {
            pEm->Move_cnt = 50;
            Spd_get(pEm, Kan, Seq, JOINT_FWD);
        }

        pEm->Routine_2 = EM28_DIE_FALL;
        pEm->Damage_cnt |= DAMAGE_CNT_HOLD;

        pEm->Timer3 = 0;
        if (EF->Etc_flg & EM28_EF_ARM_REGROW)
        {
            EF->Etc_flg &= ~EM28_EF_ARM_REGROW;
            pEm->Timer3 = 1;
        }

        if (pEm->Routine_1 == ITEM_09)
        {
            Em28_bomdm(pEm);
        }

        if (pEm->Routine_1 == ITEM_17)
        {
            Em28_bom2dm(pEm);
        }

        if (pEm->Routine_1 == ITEM_10)
        {
            Em28_firedm(pEm);
        }

        if (pEm->Routine_1 == ITEM_11)
        {
            Em28_ryudm(pEm);
        }

        if (pEm->Routine_1 == ITEM_14)
        {
            Em28_spdm(pEm, 1);
        }

        if ((pEm->Routine_1 == ITEM_05 || pEm->Routine_1 == ITEM_06) && !EF->Mg_rout0)
        {
            EF->Mg_rout0 = 1;
        }

        if (pEm->Routine_1 == ITEM_16)
        {
            Em28_firedm(pEm);
        }
        EF->Etc_flg |= EM28_EF_NECK_LOCK;

    case EM28_DIE_FALL:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        if (JointMove2(pEm, Kan, Seq, JOINT_FWD, 0x40))
        {
            pEm->Routine_2 = EM28_DIE_COLLAPSE;
            SetMove(pEm, 14, 0, 63);

            pEm->Timer0 = 0;

            pEm->Timer2 = (Rnd() & 0x1F) + 8;

            pP_ptr = pEm->pSin_parts_ptr;
            i = 23;
            j = 0;
            do
            {
                if (!pEm->Timer3 || j < 9 || j > 12)
                {
                    pP_ptr->Be_flg |= EM28_PARTS_BE_AXIS_SCALE;
                    pP_ptr->Size_x = ONE;
                    pP_ptr->Size_y = ONE;
                    pP_ptr->Size_z = ONE;
                }
                j++;
                pP_ptr++;
            }
            while (--i);

            pP_ptr = pEm->pSin_parts_ptr + 1;
            pP_ptr->Be_flg &= ~EM28_PARTS_BE_AXIS_SCALE;

            pEm->Timer3 = -1;

            Snd_se_enem(12, pEm);
        }
        Add_speedXZ(pEm, 0);

        if (!(pEm->Move_cnt & 0xF))
        {
            Em28_me_tate_d = 3 - Rnd() % 6;
            Em28_me_yoko_d = 15 - Rnd() % 30;
        }
        if (pEm->Move_cnt == 49)
        {
            Pad_vib_set1(8, 150, 5);
        }

        break;

    case EM28_DIE_COLLAPSE:
        JointMove2(pEm, Kan, Seq, JOINT_FWD, 0x40);

        if (pEm->Atd[0].At_w > 300)
        {
            pEm->Atd[0].At_w -= 6;
            pEm->Atd[0].At_d -= 6;
            pEm->Atd[0].W -= 6;
            pEm->Atd[0].D -= 6;
            pEm->Atd[1].At_w -= 3;
            pEm->Atd[1].At_d -= 3;
            pEm->Atd[1].W -= 3;
            pEm->Atd[1].D -= 3;
            pEm->Atd[2].At_w -= 3;
            pEm->Atd[2].At_d -= 3;
            pEm->Atd[2].W -= 3;
            pEm->Atd[2].D -= 3;
        }

        if (pEm->Timer0 == 60)
        {
            SetMove(pEm, 15, 0, 63);
        }

        if (pEm->Timer0 == 120)
        {
            SetMove(pEm, 16, 0, 63);
        }

        pP_ptr = pEm->pSin_parts_ptr;
        if (pP_ptr->Size_y > 20)
        {
            i = 23;
            do
            {
                if (pP_ptr->Size_y > 20)
                {
                    pP_ptr->Size_y -= 7;
                    pP_ptr->Size_x -= 4;
                    pP_ptr->Size_z -= 4;
                }
                pP_ptr++;
            }
            while (--i);
        }

        pP_ptr = pEm->pSin_parts_ptr + 1;
        ((SHORT*)pP_ptr->pSa_dat_head)[8] += 10;

        if (!*(SCHAR*)&pEm->Timer2)
        {
            pEm->Timer3 = 0;
            pEm->Timer2 = (Rnd() & 0x1F) + 12;
        }
        else
        {
            pEm->Timer2--;
        }
        if ((UCHAR)pEm->Timer3 != 0xFF)
        {
            ((SHORT*)pP_ptr->pSa_dat_head)[8] -= Em28_die00_hen[pEm->Timer3] * 2;

            if ((SCHAR)++pEm->Timer3 >= 8)
            {
                pEm->Timer3 = -1;
            }
        }

        if ((*(LONG*)&pKage->Prim[0].r0 & 0xFF00) != 0x1000)
        {
            *(LONG*)&pKage->Prim[0].r0 -= 0x100;
            *(LONG*)&pKage->Prim[1].r0 -= 0x100;
            *(LONG*)&pKage->Prim[0].r0 += 0x10001;
            *(LONG*)&pKage->Prim[1].r0 += 0x10001;

            pKage->Half_x += 5;
            pKage->Half_z += 5;
        }

        if (((SHORT*)pP_ptr->pSa_dat_head)[8] > 0x1000)
        {
            ((SHORT*)pP_ptr->pSa_dat_head)[8] = 0x1000;
            pEm->Routine_2 = EM28_DIE_SPAWN;
        }

        if (!(pEm->Timer0 % 3))
        {
            if ((pP_ptr[0].Poly_rgb & 0xFF) != 0x40)
            {
                pP_ptr[0].Poly_rgb -= 0x10001;
            }

            if ((pP_ptr[0].Poly_rgb & 0xFF00) != 0x6000)
            {
                pP_ptr[0].Poly_rgb -= 0x100;
            }

            if ((pP_ptr[1].Poly_rgb & 0xFF) != 0x40)
            {
                pP_ptr[1].Poly_rgb -= 0x10001;
            }

            if ((pP_ptr[1].Poly_rgb & 0xFF00) != 0x6000)
            {
                pP_ptr[1].Poly_rgb -= 0x100;
            }

            if ((pP_ptr[3].Poly_rgb & 0xFF) != 0x40)
            {
                pP_ptr[3].Poly_rgb -= 0x10001;
            }

            if ((pP_ptr[3].Poly_rgb & 0xFF00) != 0x6000)
            {
                pP_ptr[3].Poly_rgb -= 0x100;
            }

            Sv.vx = 0x400 - (Rnd() << 3);
            Sv.vy = -200;
            Sv.vz = 0x400 - (Rnd() << 3);
            EspCall(0x00, 1, 1, (Rnd() << 3) + 0x830, Rnd() << 4, &pP_ptr->Workm, &Sv);
        }
        pEm->Timer0++;
        if (pEm->Move_cnt & 0x100)  // never true, Move_cnt is a byte
        {
            Rnd();
        }

        if (!(pEm->Move_cnt & 7))
        {
            Em28_me_tate_d = 3 - Rnd() % 6;
            Em28_me_yoko_d = 15 - Rnd() % 30;
        }

        break;

    case EM28_DIE_SPAWN:
        pEm->Be_flg |= EM_BE_DYING;

        pP_ptr = pEm->pSin_parts_ptr;
        i = 23;
        do
        {
            pP_ptr->Be_flg = 0;
            pP_ptr++;
        }
        while (--i);
        pP_ptr = pEm->pSin_parts_ptr + 1;
        pP_ptr->Be_flg = PARTS_BE_PRESENT;

        // enemy 0x27 works (TYPE_27_CRAWL), up to 4 enemies in all
        n = 4 - G.Enemy_num;
        if (n < 0)
        {
            n = 0;
        }
        while ((USHORT)n-- > 0)
        {
            pWk = Set_enemy_work(0x27);
            pWk->Pos_x = pEm->Pos_x;
            pWk->Pos_y = pEm->Pos_y;
            pWk->Pos_z = pEm->Pos_z;
            pWk->Cdir_y = Rnd() << 4;
            pWk->Type = TYPE_27_CRAWL;
        }

        pEm->Routine_2 = EM28_DIE_TWITCH;

        pEm->Timer0 = 500;

        pP_ptr = pEm->pSin_parts_ptr + 1;
        pEm->Timer1 = *(SHORT*)(pP_ptr->pSa_dat_head + 4);

        Em28_me_tate_d = 0;
        Em28_me_yoko_d = 10;

    case EM28_DIE_TWITCH:
        pP_ptr = pEm->pSin_parts_ptr + 1;
        if (!*(SCHAR*)&pEm->Timer2)
        {
            pEm->Timer3 = 0;
            pEm->Timer2 = (Rnd() & 0x3F) + 16;
        }
        else
        {
            pEm->Timer2--;
        }
        if ((UCHAR)pEm->Timer3 != 0xFF)
        {
            ((SHORT*)pP_ptr->pSa_dat_head)[8] = pEm->Timer1 + Em28_die00_hen[pEm->Timer3] * 3;

            if ((SCHAR)++pEm->Timer3 >= 8)
            {
                pEm->Timer3 = -1;
            }
        }

        if ((USHORT)pEm->Timer0-- <= 0)
        {
            pEm->Routine_2 = EM28_DIE_DONE;

            EF->Etc_flg &= ~EM28_EF_BREATH;
        }

    case EM28_DIE_DONE:
    }
}

static VOID Em28_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Em28_sce[pEm->Routine_1](pEm, Kan, Seq);
}

static VOID Em28_sce00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
}

static VOID Em28_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
}

VOID PLDAMEGE_EM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Pldamage_Em28_tbl[pEm->Routine_1](pEm, Kan, Seq);
}

static VOID Em28_pldm00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, pEm->Routine_1, 0, 3);
        pEm->Routine_2 = EM28_PLDM_PLAY;

        G.Status_flg |= STAT_PL_BUSY;
        pEm->Damage_cnt |= DAMAGE_CNT_HOLD;
        pEm->Neck_flg = NECK_FLG_DISABLE;

        if (!pEm->Routine_1)
        {
            SoundEffect(SE_BANK_CORE, SOUND_CORE_PL0, SE_3D, &pEm->Pos_x);
        }
        else
        {
            SoundEffect(SE_BANK_CORE, SOUND_CORE_PL1, SE_3D, &pEm->Pos_x);
        }

    case EM28_PLDM_PLAY:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x400))
        {
            *(LONG*)&pEm->Routine_0 = SetActorState(PL_R0_MOVE, PL_R1_MV_STAND, RNO_INIT);

            pEm->Damage_cnt &= ~DAMAGE_CNT_HOLD;
            pEm->Neck_flg = 0;

            G.Status_flg &= ~STAT_PL_BUSY;
        }
        Add_speedXZ(pEm, 0);
    }
}

static VOID Em28_pldm01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, 1, 6, 3);
        pEm->Routine_2 = EM28_PLDM_SLIDE;

        pEm->Spd_x = 800;
        pEm->Spd_z = 0;

        G.Status_flg |= STAT_PL_BUSY;
        pEm->Damage_cnt |= DAMAGE_CNT_HOLD;
        pEm->Neck_flg = NECK_FLG_DISABLE;

    case EM28_PLDM_SLIDE:
        pEm->Routine_2 += JointMove(pEm, Kan, Seq, JOINT_FWD, 0x400);
        pEm->Spd_x -= 150;
        if (pEm->Spd_x < 300)
        {
            pEm->Spd_x = 300;
        }

        break;

    case EM28_PLDM_RISE_INIT:
        SetMove(pEm, 2, 0, 3);
        pEm->Routine_2 = EM28_PLDM_RISE;

    case EM28_PLDM_RISE:
        pEm->Routine_2 += JointMove(pEm, Kan, Seq, JOINT_FWD, 0x400);
        pEm->Spd_x -= 20;
        if (pEm->Spd_x < 0)
        {
            pEm->Spd_x = 0;
        }

        break;

    case EM28_PLDM_END:
        *(LONG*)&pEm->Routine_0 = SetActorState(PL_R0_MOVE, PL_R1_MV_STAND, RNO_INIT);

        pEm->Damage_cnt &= ~DAMAGE_CNT_HOLD;
        pEm->Neck_flg = NECK_FLG_DISABLE;

        G.Status_flg &= ~STAT_PL_BUSY;
    }

    Add_speedXZ(pEm, ANGLE_180);
}

VOID PLDIE_EM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Pldie_Em28_tbl[pEm->Routine_1](pEm, Kan, Seq);
}

static VOID Em28_core_me_mv(ENEMY_WORK* pEm, PARTS_W* pP_ptr)
{
    UCHAR Me3[17] =   // Texture_Move_GT3 list: a count (16), then GT3 polygon numbers
    {
        16,    // 0 //
        12,    // 1 //
        48,    // 2 //
        52,    // 3 //
        53,    // 4 //
        54,    // 5 //
        55,    // 6 //
        56,    // 7 //
        57,    // 8 //
        58,    // 9 //
        59,    // 10 //
        60,    // 11 //
        63,    // 12 //
        146,   // 13 //
        147,   // 14 //
        154,   // 15 //
        158    // 16 //
    };
    UCHAR Me4[13] =   // Texture_Move_GT4 list: a count (12), then GT4 polygon numbers
    {
        12,   // 0 //
        1,    // 1 //
        9,    // 2 //
        17,   // 3 //
        18,   // 4 //
        19,   // 5 //
        20,   // 6 //
        21,   // 7 //
        22,   // 8 //
        23,   // 9 //
        24,   // 10 //
        25,   // 11 //
        26    // 12 //
    };
    register SHORT Tmp_t;       // previous v acceleration, then previous v offset
    register SHORT Tmp_y;       // previous u acceleration, then previous u offset, then this frame's u change
    SHORT Dt;                   // this frame's v change

    Tmp_t = Em28_me_tate_a;
    Tmp_y = Em28_me_yoko_a;
    if ((SCHAR)Em28_me_tate_d < (SCHAR)Em28_me_tate)
    {
        Em28_me_tate_a = -1;
    }

    if ((SCHAR)Em28_me_tate < (SCHAR)Em28_me_tate_d)
    {
        Em28_me_tate_a = 1;
    }

    if ((SCHAR)Em28_me_yoko > (SCHAR)Em28_me_yoko_d)
    {
        Em28_me_yoko_a = -1;
    }

    if ((SCHAR)Em28_me_yoko < (SCHAR)Em28_me_yoko_d)
    {
        Em28_me_yoko_a = 1;
    }

    if (-Em28_me_tate_a == Tmp_t)
    {
        Em28_me_tate_mv = Em28_me_tate_mv * 2 / 3;
    }

    if (-Em28_me_yoko_a == Tmp_y)
    {
        Em28_me_yoko_mv = Em28_me_yoko_mv * 2 / 3;
    }

    if ((SCHAR)Em28_me_tate == (SCHAR)Em28_me_tate_d && __builtin_abs(Em28_me_tate_mv) < 3)
    {
        Em28_me_tate = (SCHAR)Em28_me_tate_d;
        Em28_me_tate_a = 0;
        Em28_me_tate_mv = 0;
    }
    if ((SCHAR)Em28_me_yoko == (SCHAR)Em28_me_yoko_d && __builtin_abs(Em28_me_yoko_mv) < 3)
    {
        Em28_me_yoko = (SCHAR)Em28_me_yoko_d;
        Em28_me_yoko_a = 0;
        Em28_me_yoko_mv = 0;
    }

    Em28_me_tate_mv += Em28_me_tate_a;
    Em28_me_yoko_mv += Em28_me_yoko_a;

    Tmp_t = (SCHAR)Em28_me_tate;
    Tmp_y = (SCHAR)Em28_me_yoko;

    Em28_me_tate += Em28_me_tate_mv;
    Em28_me_yoko += Em28_me_yoko_mv;

    if ((SCHAR)Em28_me_tate > 3)
    {
        Em28_me_tate = 3;
    }

    if ((SCHAR)Em28_me_tate < -3)
    {
        // a signed temporary keeps this clamp from loading as an unsigned constant
        SCHAR _t3 = -3;
        Em28_me_tate = _t3;
    }

    if ((SCHAR)Em28_me_yoko > 15)
    {
        Em28_me_yoko = 15;
    }

    if ((SCHAR)Em28_me_yoko < -15)
    {
        *(SCHAR*)&Em28_me_yoko = -15;
    }

    Dt = (SCHAR)Em28_me_tate - Tmp_t;
    Tmp_y = (SCHAR)Em28_me_yoko - Tmp_y;

    Texture_Move_GT3(&pP_ptr->Attribute, pEm->Tpage + 2, (Dt << 16) | (USHORT)Tmp_y, pEm->Clut + 0x1E2, Me3);

    Texture_Move_GT4(&pP_ptr->Attribute, pEm->Tpage + 2, (Dt << 16) | (USHORT)Tmp_y, pEm->Clut + 0x1E2, Me4);
}

// trailing bytes of the overlay image; never referenced
#ifdef LOCALE_JA_JP
#ifdef DISC2
#ifdef OVL_2B
const UCHAR Em28_pad_2B_0 = 0x00, Em28_pad_2B_1 = 0x8E, Em28_pad_2B_2 = 0xFE;
#else
const UCHAR Em28_pad_00_0 = 0xBA, Em28_pad_00_1 = 0xBA, Em28_pad_00_2 = 0xBA;
#endif
#else
#ifdef OVL_2B
const UCHAR Em28_pad_2B_0 = 0x00, Em28_pad_2B_1 = 0x41, Em28_pad_2B_2 = 0xF8;
#else
const UCHAR Em28_pad_00_0 = 0x07, Em28_pad_00_1 = 0x07, Em28_pad_00_2 = 0x08;
#endif
#endif
#else
#ifdef DISC2
#ifdef OVL_2B
const UCHAR Em28_pad_2B_0 = 0x04, Em28_pad_2B_1 = 0x00, Em28_pad_2B_2 = 0x00;
#else
const UCHAR Em28_pad_00_0 = 0x00, Em28_pad_00_1 = 0x41, Em28_pad_00_2 = 0x00;
#endif
#else
#ifdef OVL_2B
const UCHAR Em28_pad_2B_0 = 0x72, Em28_pad_2B_1 = 0x65, Em28_pad_2B_2 = 0x5F;
#else
const UCHAR Em28_pad_00_0 = 0x00, Em28_pad_00_1 = 0x94, Em28_pad_00_2 = 0x08;
#endif
#endif
#endif
