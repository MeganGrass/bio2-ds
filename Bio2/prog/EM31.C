/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\EM31.C
 */
// declarations the matching build needs from the headers below (see the *_TU_* blocks in them)
#define EM_SUB_TU_RND_ALT_DECL
#define EM_SUB_TU_CDIR_CK_ALT_DECL
#include "EM31.H"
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
#include "DEF\FLAG.H"
#include "DEF\ITEM.H"

#define EF ((EM31_FREE*)ENEMY_FREE(pEm)) // Em31 work kept in the enemy's generic Free[] area

// none of the life tables below is read in this file
static USHORT Em23_life = 300; // enemy 0x23 life, normal
static USHORT Em23_life_easy = 300; // enemy 0x23 life, easy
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
}; // enemy 0x2A life values, normal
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
}; // enemy 0x2A life values, easy
static USHORT Em2b_life = 250; // enemy 0x2B life, normal
static USHORT Em2b_life_easy = 200; // enemy 0x2B life, easy
// second (_flg40) set of the same tables
static USHORT Em23_life_flg40 = 240;
static USHORT Em23_life_easy_flg40 = 240;
static USHORT Em2a_life_flg40[10] =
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
static USHORT Em2a_life_easy_flg40[10] =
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
static USHORT Em2b_life_flg40 = 250;
static USHORT Em2b_life_easy_flg40 = 200;
static CODE_PTR Em31_routine_0[8] =
{
    &Em31_Init,       // 0 //
    &Em31_Move,       // 1 //
    &Em31_Damage,     // 2 //
    &Em31_Die,        // 3 //
    &Em31_Scenario,   // 4 //
    0,                // 5 //
    0,                // 6 //
    &Em31_Dead        // 7 //
};
// breathing curve, indexed 0..63 by Iki_timer (by Timer2 in Em31_mv0a)
static CHAR Em31_iki[64] =
{
    12,     // 0 //
    23,     // 1 //
    35,     // 2 //
    43,     // 3 //
    51,     // 4 //
    60,     // 5 //
    66,     // 6 //
    71,     // 7 //
    75,     // 8 //
    79,     // 9 //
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
static SCHAR Em31_me_tate = 0; // eye current vertical angle
static SCHAR Em31_me_yoko = 0; // eye current horizontal angle
static SHORT Em31_me_tate_mv = 0; // eye vertical move speed
static SHORT Em31_me_yoko_mv = 0; // eye horizontal move speed
static SHORT Em31_me_tate_a = 0; // eye vertical acceleration
static SHORT Em31_me_yoko_a = 0; // eye horizontal acceleration
static SCHAR Em31_me_tate_d = 0; // eye vertical destination angle
static SCHAR Em31_me_yoko_d = 0; // eye horizontal destination angle
static CODE_PTR Em31_Move_type[4] =
{
    &Em31_Move_type00,   // 0 //
    &Em31_Move_type01,   // 1 //
    &Em31_Move_type02,   // 2 //
    &Em31_Move_type00    // 3 //
};
static CODE_PTR Em31_mv_br_type00[10] =
{
    &Em31_mv00_br,   // 0 //
    &Em31_mv01_br,   // 1 //
    &Em31_mv02_br,   // 2 //
    &Em31_mv03_br,   // 3 //
    &Em31_mv04_br,   // 4 //
    &Em31_mv05_br,   // 5 //
    &Em31_mv07_br,   // 6 //
    &Em31_mv0a_br,   // 7 //
    &Em31_mv0b_br,   // 8 //
    &Em31_mv0c_br    // 9 //
};
static CODE_PTR Em31_mv_type00[10] =
{
    &Em31_mv00,   // 0 //
    &Em31_mv01,   // 1 //
    &Em31_mv02,   // 2 //
    &Em31_mv03,   // 3 //
    &Em31_mv04,   // 4 //
    &Em31_mv05,   // 5 //
    &Em31_mv07,   // 6 //
    &Em31_mv0a,   // 7 //
    &Em31_mv0b,   // 8 //
    &Em31_mv0c    // 9 //
};
static CODE_PTR Em31_mv_br_type01[7] =
{
    &Em31_mv00_br,     // 0 //
    &Em31_mv01_br1,    // 1 //
    &Em31_mv06_br,     // 2 //
    0,                 // 3 //
    &Em31_mv06_br,     // 4 //
    &Em31_mv05_br1,    // 5 //
    &Em31_mv07_br      // 6 //
};
static CODE_PTR Em31_mv_type01[7] =
{
    &Em31_mv00,   // 0 //
    &Em31_mv01,   // 1 //
    &Em31_mv06,   // 2 //
    0,            // 3 //
    &Em31_mv06,   // 4 //
    &Em31_mv05,   // 5 //
    &Em31_mv07    // 6 //
};
static CODE_PTR Em31_mv_br_type02[2] =
{
    &Em31_mv08_br,   // 0 //
    &Em31_mv09_br    // 1 //
};
static CODE_PTR Em31_mv_type02[2] =
{
    &Em31_mv08,   // 0 //
    &Em31_mv09    // 1 //
};
// X, Z positions used by Em31_mv08_br and Em31_mv08
static SHORT Em31_mv08_pod[6][2] =
{
    { -25056, -22878 },   // 0 //
    { -20574, -23130 },   // 1 //
    { -16020, -23040 },   // 2 //
    { -25020, -25344 },   // 3 //
    { -22014, -25200 },   // 4 //
    { -15948, -25596 }    // 5 //
};
// not read in this file
static UCHAR Em31_mv08_no[2][4] =
{
    { 0, 1, 2, 3 },   // 0 //
    { 0, 2, 1, 3 }    // 1 //
};
static CODE_PTR Em31_dm[][9] = { }; // empty and unused
// flinch count added per hit, indexed by damage type (Routine_1) - 1
static UCHAR Em31_Dm_cnt[18] =
{
    1,    // 0 //
    4,    // 1 //
    4,    // 2 //
    3,    // 3 //
    10,   // 4 //
    20,   // 5 //
    6,    // 6 //
    10,   // 7 //
    8,    // 8 //
    20,   // 9 //
    8,    // 10 //
    3,    // 11 //
    2,    // 12 //
    20,   // 13 //
    1,    // 14 //
    0,    // 15 //
    20,   // 16 //
    2     // 17 //
};
static CODE_PTR Em31_die[][9] = { }; // empty and unused
static CODE_PTR Em31_sce[] = { }; // empty, although Em31_Scenario indexes it
static CODE_PTR Pldamage_Em31_tbl[2] =
{
    &Em31_pldm00,   // 0 //
    &Em31_pldm00    // 1 //
};
static CODE_PTR Pldie_Em31_tbl[1] =
{
    &Em31_pldie00   // 0 //
};
static CODE_PTR Em31_core_me_sa_tbl[3] =
{
    &Em31_core_mv00,   // 0 //
    &Em31_core_mv01,   // 1 //
    &Em31_core_mv02    // 2 //
};

VOID EM_MAIN(ENEMY_WORK* pEm)
{
    SHORT Dir; // neck yaw offset toward the player from Rot_neck_em_n (12-bit angle)
    SVECTOR Sv; // unused; kept to reserve this stack slot
    VECTOR Dv; // copy of the player position passed to Root_ck

    SHORT Max_life[2] = { 500, 0 }; // life cap for the regeneration, indexed by Type & 1
    PARTS_W* pP; // parts 1 and 2 for the breathing morph, then neck part 3
    Dv = *(VECTOR*)&G.Player.Pos_x;

    Root_ck(pEm, &Dv, 0, 0);

    if (!(G.Stop_flg & STOP_ENEMY_MOVE))
    {
        if (pEm->Damage_cnt & 0x7F)
        {
            pEm->Damage_cnt--;
        }

        if (EF->Etc_flg & EM31_ETC_DM_COUNTDOWN)
        {
            if (EF->Dm_timer0-- <= 0)
            {
                if (EF->Dm_cnt)
                {
                    EF->Dm_cnt--;
                }
                EF->Dm_timer0 = 15;
                if (!EF->Dm_cnt)
                {
                    EF->Etc_flg &= ~EM31_ETC_DM_COUNTDOWN;
                }
            }
        }

        if (pEm->Life <= 500 && EF->life_timer)
        {
            EF->life_timer--;
        }

        if (!(G.System_flg & SYS_EASY_MODE))
        {
            if (EF->plus_life-- <= 0 && EF->life_timer)
            {
                EF->plus_life = 7;
                if (pEm->Life > 0 && pEm->Life < Max_life[pEm->Type & 1])
                {
                    pEm->Life++;
                }
            }
        }

        if (EF->At_timer)
        {
            EF->At_timer--;
        }

        if (EF->Fire_c)
        {
            EF->Fire_c--;
        }

        if (EF->Etc_flg & EM31_ETC_BREATHING)
        {
            pP = &pEm->pSin_parts_ptr[1];
            ((SHORT*)pP->pSa_dat_head)[6] = 0x1000 - *(SCHAR*)&Em31_iki[*(SCHAR*)&EF->Iki_timer] * 16;

            Sa_parts_allmv(pEm, pP);

            pP = &pEm->pSin_parts_ptr[2];
            ((SHORT*)pP->pSa_dat_head)[6] -= (1 - ((EF->Iki_timer & 1) << 1)) << 7;

            ((SHORT*)pP->pSa_dat_head)[8] += (1 - ((EF->Iki_timer & 1) << 1)) << 7;

            Sa_parts_allmv(pEm, pP);

            EF->Iki_timer++;
            EF->Iki_timer &= 0x3F;

            if (EF->Iki_timer & 0x10)
            {
                Em31_me_tate_d = 15 - Rnd() % 30;
                Em31_me_yoko_d = 15 - Rnd() % 30;
            }
        }

        Em31_routine_0[pEm->Routine_0](pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr);

        Em31_mgdm(pEm);

        pEm->pEnemy_ptr = (ENEMY_WORK*)&G.Player;
        Rot_neck_em_n(pEm, pEm->Cdir_y, &Dir);
        Dir &= 0xFFF;
        if (Dir > 0x800)
        {
            Dir -= 0xFFF; // one short of a full turn (0x1000)
        }
        pP = &pEm->pSin_parts_ptr[3];
        pP->Cdir_y += Dir;
        RotMatrix((SVECTOR*)&pP->Cdir_x, (MATRIX*)pP->M);
        pP->Cdir_y -= Dir;

        Em31_core_me_mv(pEm, &pEm->pSin_parts_ptr[4]);
        Em31_core_me_sa(pEm, &pEm->pSin_parts_ptr[4]);

        Em_seq_sound(pEm);

        Oba_ck_em(pEm);
        Sca_ck_em(pEm, 0x400);
    }
}

static VOID Em31_after(ENEMY_WORK* pEm)
{
}

static VOID Em31_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr; // walking part pointer for the init loops
    SVECTOR Sv; // unused; kept to reserve this stack slot
    register ULONG i;

    // unused eye polygon index list; kept on the stack
    UCHAR Me4[15] =
    {
        14,   // 0 //
        19,   // 1 //
        22,   // 2 //
        24,   // 3 //
        25,   // 4 //
        26,   // 5 //
        27,   // 6 //
        35,   // 7 //
        36,   // 8 //
        37,   // 9 //
        38,   // 10 //
        39,   // 11 //
        40,   // 12 //
        42,   // 13 //
        50    // 14 //
    };

    *(ULONG*)&pEm->Routine_0 = 1;

    pEm->Damage_flg = 0;
    pEm->Sce_flg = 0;
    pEm->Down_cnt = 0;
    pEm->Damage_cnt = 0;

    // both arms of the SYS_ALT_DATA_SET test set the same life values
    if (G.System_flg & SYS_ALT_DATA_SET)
    {
        pEm->Life = 700;
        if (G.System_flg & SYS_EASY_MODE)
        {
            pEm->Life = 600;
        }
    }
    else
    {
        pEm->Life = 700;
        if (G.System_flg & SYS_EASY_MODE)
        {
            pEm->Life = 600;
        }
    }

    pEm->D_life_u = 0;
    pEm->D_life_c = 0;
    pEm->D_life_d = 0;

    pP_ptr = pEm->pSin_parts_ptr;
    pEm->Neck_flg = 0;
    pEm->Neck_no = 3;
    pP_ptr[3].Free[0] = 0;
    pP_ptr[3].Free[1] = 0;
    pP_ptr[3].Free[2] = 0x20;
    pP_ptr[3].Free[3] = 0x20;
    pP_ptr[3].Free[4] = 0x264;
    pP_ptr[3].Free[5] = 0x138;

    EF->Dm_timer0 = 0;
    EF->Dm_cnt = 0;
    EF->At_timer = 0;
    EF->Etc_flg = 0;
    EF->Iki_timer = 0;
    EF->Me_r_0 = 0;
    EF->Me_r_1 = 0;
    EF->plus_life = 5;
    EF->life_timer = 2000;
    EF->Yane_cnt = 0;
    EF->Yane_no = 0;
    EF->ikaku_num = 0;

    Em31_me_tate = 0;
    Em31_me_yoko = 0;
    Em31_me_tate_mv = 0;
    Em31_me_yoko_mv = 0;
    Em31_me_tate_a = 0;
    Em31_me_yoko_a = 0;
    Em31_me_tate_d = 0;
    Em31_me_yoko_d = 0;

    pEm->nOba = 1;
    pEm->Atd[0].Ofs_x = 0;
    pEm->Atd[0].Ofs_y = -1500;
    pEm->Atd[0].Ofs_z = 0;
    pEm->Atd[0].At_w = 900;
    pEm->Atd[0].At_h = 1500;
    pEm->Atd[0].At_d = 900;
    pEm->Atd[0].W = 900;
    pEm->Atd[0].D = 900;

    pEm->Eff_at_r = 800;

    pEm->Be_flg |= (EM_BE_HIT_PART0 | EM_BE_HIT_PART1);

    SET_MOVE(pEm, 0, 0, 0);

    Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));

    Kage_work_set((ULONG*)&pEm->pKage_work, 0, 0x3200384, 0, (VECTOR*)pEm->pSin_parts_ptr->Workm.t);

    G.pPldamage_Em[pEm->Id - 16] = EM_PLDAMEGE;
    G.pPldie_Em[pEm->Id - 16] = EM_PLDIE;

    pEm->Be_flg |= EM_BE_FALLING;

    i = 18;
    pP_ptr = pEm->pSin_parts_ptr;
    do
    {
        pP_ptr->Poly_rgb = 0x808080;
        pP_ptr++;
    } while (--i);

    pP_ptr = &pEm->pSin_parts_ptr[1];
    ((SHORT*)pP_ptr->pSa_dat_head)[6] = 0;
    Sa_parts_allmv(pEm, pP_ptr);

    pP_ptr = &pEm->pSin_parts_ptr[2];
    ((SHORT*)pP_ptr->pSa_dat_head)[6] = 0;
    ((SHORT*)pP_ptr->pSa_dat_head)[8] = 0;
    Sa_parts_allmv(pEm, pP_ptr);

    pEm->Routine_1 = 7;

    SET_MOVE(pEm, 19, 0, 0);
    Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));

    pP_ptr = &pEm->pSin_parts_ptr[2];
    ((SHORT*)pP_ptr->pSa_dat_head)[6] = 0x1000;
    ((SHORT*)pP_ptr->pSa_dat_head)[8] = 0;
    Sa_parts_allmv(pEm, pP_ptr);
    pP_ptr = &pEm->pSin_parts_ptr[4];
    ((SHORT*)pP_ptr->pSa_dat_head)[6] = 0x1000;
    Sa_parts_allmv(pEm, pP_ptr);

    pP_ptr = &pEm->pSin_parts_ptr[6];
    pP_ptr->Be_flg |= EM31_PARTS_BE_SHELL_CLOSED;
    pP_ptr->Size_x = 0x800;
    pP_ptr->Size_y = 0x200;
    pP_ptr->Size_z = 0x800;
    pP_ptr = &pEm->pSin_parts_ptr[7];
    pP_ptr->Be_flg |= EM31_PARTS_BE_SHELL_CLOSED;
    pP_ptr->Size_x = 0x800;
    pP_ptr->Size_y = 0x200;
    pP_ptr->Size_z = 0x800;
    pP_ptr = &pEm->pSin_parts_ptr[8];
    pP_ptr->Be_flg |= EM31_PARTS_BE_SHELL_CLOSED;
    pP_ptr->Size_x = 0x800;
    pP_ptr->Size_y = 0x200;
    pP_ptr->Size_z = 0x800;

    pP_ptr = &pEm->pSin_parts_ptr[3];
    pP_ptr->Be_flg |= EM31_PARTS_BE_SHELL_CLOSED;
    pP_ptr->Size_x = 0x1000;
    pP_ptr->Size_y = 0x200;
    pP_ptr->Size_z = 0x1000;

    if ((pEm->Type & 0xFFF) == 2)
    {
        pEm->Timer0 = 60;

        pEm->Life = 5000;
        pEm->Be_flg |= EM_BE_DYING;

        EF->Yane_no |= (Rnd() & 1) << 4;

        ((KAGE_WORK*)pEm->pKage_work)->Be_flg = 0;

        pEm->Routine_1 = 0;
        pEm->Routine_2 = 3;

        i = 18;
        pP_ptr = pEm->pSin_parts_ptr;
        do
        {
            pP_ptr->Be_flg |= EM31_PARTS_BE_STOWED;
            pP_ptr++;
        } while (--i);

        pP_ptr = &pEm->pSin_parts_ptr[6];
        pP_ptr->Be_flg &= ~EM31_PARTS_BE_SHELL_CLOSED;
        pP_ptr = &pEm->pSin_parts_ptr[7];
        pP_ptr->Be_flg &= ~EM31_PARTS_BE_SHELL_CLOSED;
        pP_ptr = &pEm->pSin_parts_ptr[8];
        pP_ptr->Be_flg &= ~EM31_PARTS_BE_SHELL_CLOSED;
    }

    if ((pEm->Type & 0xFFF) == 3)
    {
        pEm->Life = 5000;
        pEm->Be_flg |= (EM_BE_DYING | SC_AT);

        ((KAGE_WORK*)pEm->pKage_work)->Be_flg = 0;

        pEm->Routine_1 = 9;
        pEm->Routine_2 = 0;

        pP_ptr = pEm->pSin_parts_ptr;
        i = 18;
        do
        {
            pP_ptr->Be_flg |= EM31_PARTS_BE_STOWED;
            pP_ptr++;
        } while (--i);

        pP_ptr = &pEm->pSin_parts_ptr[6];
        pP_ptr->Be_flg &= ~EM31_PARTS_BE_SHELL_CLOSED;
        pP_ptr = &pEm->pSin_parts_ptr[7];
        pP_ptr->Be_flg &= ~EM31_PARTS_BE_SHELL_CLOSED;
        pP_ptr = &pEm->pSin_parts_ptr[8];
        pP_ptr->Be_flg &= ~EM31_PARTS_BE_SHELL_CLOSED;
    }
}

static VOID Em31_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Em31_Move_type[pEm->Type & 0x3F](pEm, Kan, Seq);
}

static VOID Em31_Move_type00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Em31_mv_br_type00[pEm->Routine_1](pEm);

    Em31_mv_type00[pEm->Routine_1](pEm, Kan, Seq);
}

static VOID Em31_Move_type01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Em31_mv_br_type01[pEm->Routine_1](pEm);

    Em31_mv_type01[pEm->Routine_1](pEm, Kan, Seq);
}

static VOID Em31_Move_type02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Em31_mv_br_type02[pEm->Routine_1](pEm);

    Em31_mv_type02[pEm->Routine_1](pEm, Kan, Seq);
}

static VOID Em31_mv00_br(ENEMY_WORK* pEm)
{
    Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x400);
    Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x320);

    pEm->Routine_1 = 1;
}

static VOID Em31_mv00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{

    switch (pEm->Routine_2)
    {
    case 0:
        SET_MOVE(pEm, 0, 0, 31);
        pEm->Routine_2 = 1;
        pEm->Neck_flg &= ~NECK_FLG_LOCK_BODY_YAW;
        pEm->Timer3 = 1;
        pEm->Timer2 = 1;
    case 1:
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x80));
    }
}

static VOID Em31_mv01_br(ENEMY_WORK* pEm)
{
    register SHORT Dir0; // facing check against the player, 0x4C8 test
    register SHORT Dir1; // facing check against the player, 0x270 test
    register SHORT Dir2; // facing check against the player, 0x400 test (0 = facing)
    register ULONG LL; // distance to the player (L_pl)
    register ULONG Ck; // set to 1 once an attack routine was picked
    SVECTOR Sv; // unused; kept to reserve this stack slot
    VECTOR V; // unused; kept to reserve this stack slot
    MATRIX M; // unused; kept to reserve this stack slot

    Ck = 0;

    LL = pEm->L_pl;

    Dir0 = Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x4C8);
    Dir1 = Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x270);
    Dir2 = Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x400);

    if (!EF->life_timer)
    {
        pEm->Type = 1;
        *(ULONG*)&pEm->Routine_0 = 0x601;
        return;
    }

    if (pEm->Life < 100)
    {
        pEm->Type = 1;
        *(ULONG*)&pEm->Routine_0 = 0x601;
        return;
    }

    if (!Dir2 && LL < 1500)
    {
        *(ULONG*)&pEm->Routine_0 = 0x501;
        pEm->Timer0 = 40;
        return;
    }

    if (!EF->At_timer && !G.Player.Damage_cnt)
    {
        if (!Dir2 && LL > 2500 && LL < 3400)
        {
            *(ULONG*)&pEm->Routine_0 = 0x201;
            Ck = 1;
        }
    }

    if (LL < 2500 && !Dir0 && !G.Player.Damage_cnt && EF->At_timer < 10)
    {
        *(ULONG*)&pEm->Routine_0 = 0x401;
        Ck = 1;
    }

    if (EF->At_timer && !G.Player.Damage_cnt)
    {
        if (!Dir1 && LL < 3400 && (G.Room_player_flg & 4) && !(Rnd() & 3))
        {
            *(ULONG*)&pEm->Routine_0 = 0x801;
            Ck = 1;
        }
    }

    if (G.Player.Life && G.Player.Life < 60 && Ck == 1)
    {
        EF->ikaku_num++;

        if (EF->ikaku_num < 3)
        {
            *(ULONG*)&pEm->Routine_0 = 0x301;
        }
        else
        {
            EF->ikaku_num = 0;
        }
    }
}

static VOID Em31_mv01_br1(ENEMY_WORK* pEm)
{
    register SHORT Dir1; // facing check against the player, 0x270 test
    register ULONG LL; // distance to the player (L_pl)
    SVECTOR Sv; // unused; kept to reserve this stack slot
    VECTOR V; // unused; kept to reserve this stack slot
    MATRIX M; // unused; kept to reserve this stack slot
    SHORT Dir2; // facing check against the player, 0x400 test (0 = facing)

    LL = pEm->L_pl;

    Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x5F4);
    Dir1 = Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x270);
    Dir2 = Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x400);

    if (!Dir2 && LL < 1500)
    {
        *(ULONG*)&pEm->Routine_0 = 0x501;
    }

    if (!EF->At_timer && !G.Player.Damage_cnt)
    {
        if (!Dir1 && LL < 3000)
        {
            *(ULONG*)&pEm->Routine_0 = 0x201;
        }
    }
}

static VOID Em31_mv01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case 0:
        SET_MOVE(pEm, 1, 0, 31);

        if (pEm->Type & 1)
        {
            SET_MOVE(pEm, 2, 0, 31);
        }

        pEm->Routine_2 = 1;

        pEm->Timer0 = 0;

    case 1:
        if (!(pEm->Type & 1))
        {
            Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x20);
            if (Goto00_ck(pEm, pEm->Dest_x, pEm->Dest_z, 0x338))
            {
                Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x30);
            }
        }
        else
        {
            Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 8);
            if (Goto00_ck(pEm, pEm->Dest_x, pEm->Dest_z, 0x338))
            {
                Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x10);
            }
        }
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        if (pEm->Hokan_flg >= 16)
        {
            pEm->Spd_x >>= 1;
        }

        if (!Hit_ck_point4(&pEm->Pos_x, G.Cccut))
        {
            pEm->Spd_x += 20;
        }

        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x80)))
        {
            pEm->Timer0++;

            if ((pEm->Type & 1) && (Rnd() & 1))
            {
                Snd_se_enem(9, pEm);
            }
            if (!(pEm->Type & 1) && !(pEm->Timer0 & 1))
            {
                Snd_se_enem(0xD, pEm);
            }
        }
        Add_speedXZ(pEm, 0);
    }
}

static VOID Em31_mv02_br(ENEMY_WORK* pEm)
{
}

static VOID Em31_mv02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    SVECTOR Sv0; // hand hit probe offset (-300 in Y); later reused as the Esp_call offset
    SVECTOR Sv1; // second hand hit probe offset (+400 in Y)
    PARTS_W* pP_ptr; // hand part; its Workm carries the hand matrix to Esp_call
    MATRIX M; // hand matrix from Em31_hand
    UCHAR Ck; // knock-down direction flag (which way the player falls)
    SHORT Dir; // direction from the boss to the player, minus 0x400

    switch (pEm->Routine_2)
    {
    case 0:
        SET_MOVE(pEm, 6, 0, 15);
        pEm->Routine_2 = 1;
        Spd_get(pEm, Kan, Seq, JOINT_FWD);

        pEm->Timer3 = 0;

        pEm->Timer2 = 0;

        pEm->Timer1 = 0;

        if (G.Player.Life >= 61)
        {
            pEm->Move_cnt = 15;
            Spd_get(pEm, Kan, Seq, JOINT_FWD);
        }

    case 1:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        if (pEm->Hokan_flg)
        {
            pEm->Spd_x >>= 1;
            pEm->Spd_z >>= 1;
        }
        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100)))
        {
            *(LONG*)&pEm->Routine_0 = 0x101;
            EF->At_timer = 20;
            EF->Etc_flg &= ~EM31_ETC_NO_FLINCH;
        }
        Add_speedXZ(pEm, 0);

        if (pEm->Move_cnt >= 6 && pEm->Move_cnt < 19 && !pEm->Timer3)
        {
            Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 8);
            if (pEm->L_pl >= 3801 || Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x590))
            {
                *(LONG*)&pEm->Routine_0 = 0x101;
                EF->At_timer = 10;
            }
        }

        if (pEm->Move_cnt == 40 && pEm->L_pl < 3000 && !pEm->Timer3)
        {
            SET_MOVE(pEm, 7, 0, 15);
            pEm->Timer3 = 1;

            if ((G.Player.Damage_cnt & 0x80) && G.Player.Life > 0)
            {
                G.Player.Damage_cnt = 0;
            }
        }

        if (*(ULONG*)pEm->pNow_seq & 0x30000)
        {
            EF->Etc_flg |= EM31_ETC_NO_FLINCH;

            Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x20);

            if (pEm->Timer3 && Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x400))
            {
                pEm->Cdir_y += 0x80;
            }

            Sv0.vx = 0;
            Sv0.vy = -300;
            Sv0.vz = 0;
            Sv1.vx = 0;
            Sv1.vy = 400;
            Sv1.vz = 0;
            Em31_hand(pEm, &M);
            if ((L_pos_ckXZM(&M, &G.Player.Pos_x, 1200, &Sv0) || L_pos_ckXZM(&M, &G.Player.Pos_x, 1200, &Sv1)) && !G.Player.Damage_cnt)
            {
                Dir = Direction_ck(pEm->Pos_x, pEm->Pos_z, G.Player.Pos_x, G.Player.Pos_z) - 0x400;

                Ck = ((G.Player.Cdir_y - Dir + 0x400) & 0xFFF) < 0x800;

                if (pEm->Timer3)
                {
                    Ck ^= 1;
                }

                Pl_life_down(EM31_MV02_DAMAGE, 1);

                *(LONG*)&G.Player.Routine_0 = ((Ck | 2) << 8) + 2;

                G.Player.Damage_cnt |= 0x80;
                G.Player.pEnemy_ptr = pEm;
                G.Player.pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
                G.Player.pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;

                EF->Etc_flg &= ~EM31_ETC_SKIP_DM_ACCRUAL;

                pEm->Timer2 = 6;

                Snd_se_enem(3, pEm);
                Em31_Tume_color(pEm);
                Pad_vib_set0(8, 0);
                Pad_vib_set1(8, 0xFA, 4);
            }

            Sv0.vx = 0;
            Sv0.vy = 1000;
            Sv0.vz = 0;
            ApplyMatrixSV(&M, &Sv0, &Sv0);
            M.t[0] += Sv0.vx;
            M.t[1] += Sv0.vy;
            M.t[2] += Sv0.vz;
            Sca_get_ground(M.t, 600, 0x8000, 1);
            if (Ground_in_flg)
            {
                pP_ptr = pEm->pSin_parts_ptr + 6;
                Sv0.vx = 0;
                Sv0.vy = 1000;
                Sv0.vz = 0;
                pP_ptr->Workm = M;
                Esp_call(ESP_BIT(0x01, ESP_TYPE(6, 0), 0x1FA0), pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
                Sv0.vx += 0x40 - (Rnd() & 0x7F);
                Esp_call(ESP_BIT(0x01, ESP_TYPE(6, 0), 0x1FA0), pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
                Sv0.vy += 0x80 - (Rnd() & 0xFF);
                Esp_call(ESP_BIT(0x01, ESP_TYPE(6, 0), 0x1FA0), pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
                Sv0.vz += 0x40 - (Rnd() & 0x7F);
                Esp_call(ESP_BIT(0x01, ESP_TYPE(6, 0), 0x1FA0), pEm->Cdir_y, &pP_ptr->Workm, &Sv0);

                if (!pEm->Timer1)
                {
                    Snd_se_enem(7, pEm);
                    pEm->Timer1 = 7;
                }
            }
        }

        G.Status_flg &= ~STAT_QUAKE_SMALL;
        if (pEm->Timer1)
        {
            pEm->Timer1--;
            G.Status_flg |= STAT_QUAKE_SMALL;
        }

        if (*(SCHAR*)&pEm->Timer2)
        {
            (*(SCHAR*)&pEm->Timer2)--;
            Em31_hand(pEm, &M);
            Sv0.vx = 0x100 - Rnd() * 2;
            Sv0.vy = 0x4E8 - Rnd() * 2;
            Sv0.vz = 0x100 - Rnd() * 2;
            pP_ptr = pEm->pSin_parts_ptr + 6;
            pP_ptr->Workm = M;
            Esp_call(ESP_BIT(0x00, ESP_TYPE(0, 0), Rnd() * 4 + 0x1000), pEm->Cdir_y, &pP_ptr->Workm, &Sv0);

            pP_ptr = G.Player.pSin_parts_ptr;
            Sv0.vx = 0x100 - Rnd() * 2;
            Sv0.vy = 0;
            Sv0.vz = 0x100 - Rnd() * 2;
            Esp_call(ESP_BIT(0x00, ESP_TYPE(0, 0), Rnd() * 4 + 0x1000), 0, &pP_ptr->Workm, &Sv0);
        }
    }
}

static VOID Em31_mv03_br(ENEMY_WORK* pEm)
{
    SHORT Dir2; // facing check against the player, 0x400 test (0 = facing)
    ULONG LL; // distance to the player (L_pl)

    if (!EF->life_timer)
    {
        pEm->Type = 1;
        *(LONG*)&pEm->Routine_0 = 0x601;
        return;
    }
    if (pEm->Life < 100)
    {
        pEm->Type = 1;
        *(LONG*)&pEm->Routine_0 = 0x601;
        return;
    }

    LL = pEm->L_pl;

    Dir2 = Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x400);

    if (!G.Player.Damage_cnt && pEm->Move_cnt >= 11)
    {
        if (!Dir2 && LL < 1500)
        {
            if (G.Player.Spd_x > 0 && !Cdir_ck(pEm, &G.Player))
            {
                *(LONG*)&pEm->Routine_0 = 0x401;
                EF->ikaku_num = 0;
            }
            if (G.Player.Spd_x < 0 && Cdir_ck(pEm, &G.Player))
            {
                *(LONG*)&pEm->Routine_0 = 0x401;
                EF->ikaku_num = 0;
            }
        }
    }

    if ((Dir2 || LL > 5000) && pEm->Move_cnt >= 26)
    {
        *(LONG*)&pEm->Routine_0 = 0x101;
        EF->At_timer = 10;
    }
}

static VOID Em31_mv03(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    SVECTOR Sv0; // unused; kept to reserve this stack slot
    SVECTOR Sv1; // unused; kept to reserve this stack slot

    switch (pEm->Routine_2)
    {
    case 0:
        SET_MOVE(pEm, 23, 0, 15);
        pEm->Routine_2 = 1;

        pEm->Timer0 = 60;

    case 1:
        if (pEm->Hokan_flg)
        {
            Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x20);
        }

        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100)))
        {
            if (pEm->L_pl < 3400)
            {
                if (!(Rnd() & 3))
                {
                    SET_MOVE(pEm, 6, 0, 15);
                    pEm->Routine_2 = 3;
                    return;
                }

                *(LONG*)&pEm->Routine_0 = 0x201;
                return;
            }

            *(LONG*)&pEm->Routine_0 = 0x101;
            EF->At_timer = 15;
        }

        Add_speedXZ(pEm, 0);
        break;

    case 3:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
        Add_speedXZ(pEm, 0);

        if (pEm->Move_cnt == 18)
        {
            *(LONG*)&pEm->Routine_0 = 0x101;
            EF->At_timer = 15;
        }
    }
}

static VOID Em31_mv04_br(ENEMY_WORK* pEm)
{
}

static VOID Em31_mv04(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    PARTS_W* pP_ptr; // hand part; its Workm carries the hand matrix to Esp_call
    SVECTOR Sv0; // grab and swipe probe offset; later reused as the Esp_call offset
    SVECTOR Sv1; // second swipe probe offset (+500 in Y)
    MATRIX M; // hand matrix from Em31_hand (Em31_hand_left for the grab)

    EF->Etc_flg |= EM31_ETC_NO_FLINCH;

    switch (pEm->Routine_2)
    {
    case 0:
        SET_MOVE(pEm, 5, 0, 15);
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        pEm->Routine_2 = 1;
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x20);

        pEm->Timer3 = 0;
        pEm->Timer2 = 0;

    case 1:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100)))
        {
            G.Player.Damage_cnt &= 0x7F;
            pEm->Routine_2 = 2;

            if (G.Player.Life >= 21)
            {
                pEm->Routine_2 = 5;

                pEm->Timer2 = 0;

                if (!((Rnd() >> (Rnd() & 3)) & 3))
                {
                    *(LONG*)&pEm->Routine_0 = 0x201;
                }
            }

            if (!pEm->Timer3)
            {
                *(LONG*)&pEm->Routine_0 = 0x101;
                EF->At_timer = 15;
            }
        }
        Add_speedXZ(pEm, 0);

        Em31_hand_left(pEm, &M);
        pP_ptr = pEm->pSin_parts_ptr + 9;
        pP_ptr->Workm = M;

        if ((*(ULONG*)pEm->pNow_seq & 0x30000) && !pEm->Timer3)
        {
            Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x80);
            Sv0.vx = 0;
            Sv0.vy = 0;
            Sv0.vz = 0;

            if (L_pos_ckXZM(&M, &G.Player.Pos_x, 800, &Sv0) && !G.Player.Damage_cnt)
            {
                *(LONG*)&G.Player.Routine_0 = 5;
                G.Player.Neck_flg |= NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH;
                G.Player.Damage_cnt |= 0x80;
                G.Player.pEnemy_ptr = pEm;
                G.Player.pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
                G.Player.pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;

                EF->Etc_flg &= ~EM31_ETC_SKIP_DM_ACCRUAL;

                pEm->Timer3 = 1;

                Snd_se_enem(8, pEm);
                Pad_vib_set0(2, 0);
                Pad_vib_set1(0xF, 0x78, 0);
            }
        }

        if (pEm->Timer3 && (*(ULONG*)pEm->pNow_seq & 0x30000))
        {
            G.Player.Pos_x = M.t[0];
            G.Player.Pos_z = M.t[2];

            if (!(pEm->Move_cnt & 3))
            {
                pP_ptr = G.Player.pSin_parts_ptr + 4;
                Esp_call(ESP_BIT(0x03, ESP_TYPE(3, 1), 0x17D0), pEm->Cdir_y, &pP_ptr->Workm, 0);
                pP_ptr = G.Player.pSin_parts_ptr + 7;
                Esp_call(ESP_BIT(0x03, ESP_TYPE(3, 1), 0x17D0), pEm->Cdir_y, &pP_ptr->Workm, 0);
            }
        }

        if (!(*(ULONG*)pEm->pNow_seq & 0x30000) && pEm->Timer3 && !*(SCHAR*)&pEm->Timer2)
        {
            *(LONG*)&G.Player.Routine_0 = 1;
            G.Player.Damage_cnt &= 0x7F;
            pEm->Be_flg &= ~EM_BE_GRAPPLE_OK;
            G.Player.Be_flg &= ~EM_BE_GRAPPLE_OK;
        }

        if (!(*(ULONG*)pEm->pNow_seq & 0x30000) && pEm->Timer3)
        {
            Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x40);
        }

        break;

    case 2:
        SET_MOVE(pEm, 9, 0, 7);
        pEm->Routine_2 = 3;

        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x800);

        G.Player.pEnemy_ptr = pEm;
        Set_base_pos(&G.Player, Kan, Seq, JOINT_FWD);
        *(LONG*)&G.Player.Routine_0 = 6;
        G.Player.pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
        G.Player.pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;

        G.Player.Damage_cnt |= 0x80;
        pEm->Damage_cnt |= 0x80;

        pEm->Be_flg |= EM_BE_GRAPPLE_OK;
        G.Player.Be_flg |= EM_BE_GRAPPLE_OK;
        G.Player.Cdir_y = pEm->Cdir_y + 0x800;

        G.System_flg |= SYS_DIE_BLOOD;
        Pl_life_down(500, 0);

    case 3:
        Null_pos_set(pEm, Kan, Seq, JOINT_FWD);
        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x200)))
        {
            SET_MOVE(pEm, 23, 0, 15);
            pEm->Routine_2 = 4;
        }

        if (pEm->Move_cnt == 6)
        {
            Snd_se_enem(5, pEm);
            Em31_Tume_color(pEm);
        }

        Em31_hand(pEm, &M);
        pP_ptr = pEm->pSin_parts_ptr + 6;
        pP_ptr->Workm = M;

        if (pEm->Move_cnt >= 7 && !(pEm->Move_cnt & 3))
        {
            Sv0.vx = 0x100 - Rnd() * 2;
            Sv0.vy = 0x148 - Rnd();
            Sv0.vz = 0x100 - Rnd() * 2;
            Esp_call(ESP_BIT(0x00, ESP_TYPE(0, 0), Rnd() * 4 + 0x1000), pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
        }

        break;

    case 4:
        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100)))
        {
            pEm->Hokan_flg = 15;
        }

        break;

    case 5:
        SET_MOVE(pEm, 9, 1, 7);
        pEm->Routine_2 = 6;
        pEm->Timer3 = 0;
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x20);
        pEm->Timer2 = 0;
        pEm->Timer1 = 0;

    case 6:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x200)))
        {
            *(LONG*)&pEm->Routine_0 = 0x101;
            EF->At_timer = 30;
            EF->Etc_flg &= ~EM31_ETC_NO_FLINCH;

            if (pEm->Timer3)
            {
                EF->At_timer = (Rnd() & 7) + 10;
            }
            pEm->Damage_cnt &= 0x7F;
        }
        Add_speedXZ(pEm, 0);

        Em31_hand(pEm, &M);

        if (*(ULONG*)pEm->pNow_seq & 0x30000)
        {
            Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x20);
            Sv0.vx = 0;
            Sv0.vy = 0;
            Sv0.vz = 0;
            Sv1.vx = 0;
            Sv1.vy = 500;
            Sv1.vz = 0;
            if ((L_pos_ckXZM(&M, &G.Player.Pos_x, 800, &Sv0) || L_pos_ckXZM(&M, &G.Player.Pos_x, 800, &Sv1)) && !G.Player.Damage_cnt)
            {
                Pl_life_down(15, 1);

                *(LONG*)&G.Player.Routine_0 = 0x202;
                G.Player.Neck_flg |= NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH;
                G.Player.Damage_cnt |= 0x80;
                G.Player.pEnemy_ptr = pEm;
                G.Player.pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
                G.Player.pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;

                EF->Etc_flg &= ~EM31_ETC_SKIP_DM_ACCRUAL;

                pEm->Timer2 = 5;

                Snd_se_enem(4, pEm);
                Em31_Tume_color(pEm);

                pEm->Timer3 = 1;
                Pad_vib_set0(8, 0);
                Pad_vib_set1(8, 0xFA, 4);
            }

            Sv0.vx = 0;
            Sv0.vy = 1000;
            Sv0.vz = 0;
            ApplyMatrixSV(&M, &Sv0, &Sv0);
            M.t[0] += Sv0.vx;
            M.t[1] += Sv0.vy;
            M.t[2] += Sv0.vz;
            Sca_get_ground(M.t, 600, 0x8000, 1);
            if (Ground_in_flg)
            {
                pP_ptr = pEm->pSin_parts_ptr + 6;
                Sv0.vx = 0;
                Sv0.vy = 1000;
                Sv0.vz = 0;
                pP_ptr->Workm = M;
                Esp_call(ESP_BIT(0x01, ESP_TYPE(6, 0), 0x1FA0), pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
                Sv0.vx += 0x40 - (Rnd() & 0x7F);
                Esp_call(ESP_BIT(0x01, ESP_TYPE(6, 0), 0x1FA0), pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
                Sv0.vy += 0x80 - (Rnd() & 0xFF);
                Esp_call(ESP_BIT(0x01, ESP_TYPE(6, 0), 0x1FA0), pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
                Sv0.vz += 0x40 - (Rnd() & 0x7F);
                Esp_call(ESP_BIT(0x01, ESP_TYPE(6, 0), 0x1FA0), pEm->Cdir_y, &pP_ptr->Workm, &Sv0);

                if (!pEm->Timer1)
                {
                    Snd_se_enem(7, pEm);
                    pEm->Timer1 = 7;
                }
            }
        }

        G.Status_flg &= ~STAT_QUAKE_SMALL;
        if (pEm->Timer1)
        {
            pEm->Timer1--;
            G.Status_flg |= STAT_QUAKE_SMALL;
        }

        if (*(SCHAR*)&pEm->Timer2)
        {
            (*(SCHAR*)&pEm->Timer2)--;
            Em31_hand(pEm, &M);
            Sv0.vx = 0x100 - Rnd() * 2;
            Sv0.vy = 0x4E8 - Rnd() * 2;
            Sv0.vz = 0x100 - Rnd() * 2;
            pP_ptr = pEm->pSin_parts_ptr + 6;
            pP_ptr->Workm = M;
            Esp_call(ESP_BIT(0x00, ESP_TYPE(0, 0), Rnd() * 4 + 0x1000), pEm->Cdir_y, &pP_ptr->Workm, &Sv0);

            pP_ptr = G.Player.pSin_parts_ptr;
            Sv0.vx = 0x100 - Rnd() * 2;
            Sv0.vy = 0;
            Sv0.vz = 0x100 - Rnd() * 2;
            Esp_call(ESP_BIT(0x00, ESP_TYPE(0, 0), Rnd() * 4 + 0x1000), 0, &pP_ptr->Workm, &Sv0);
        }

        if (pEm->Move_cnt == 10 && !pEm->Timer3)
        {
            SET_MOVE(pEm, 11, 0, 7);
            pEm->Timer3 = 1;
        }
    }
}

static VOID Em31_mv05_br(ENEMY_WORK* pEm)
{
    register SHORT Dir2; // facing check against the player, 0x400 test (0 = facing)
    register ULONG LL; // distance to the player (L_pl)
    SVECTOR Sv; // unused; kept to reserve this stack slot
    VECTOR V; // unused; kept to reserve this stack slot
    MATRIX M; // unused; kept to reserve this stack slot

    LL = pEm->L_pl;

    Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x5F4);
    Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x338);
    Dir2 = Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x400);

    if (!EF->life_timer)
    {
        pEm->Type = 1;
        *(LONG*)&pEm->Routine_0 = 0x601;
        return;
    }

    if (pEm->Life < 100)
    {
        pEm->Type = 1;
        *(LONG*)&pEm->Routine_0 = 0x601;
        return;
    }

    if (!Dir2 && LL > 2500)
    {
        *(LONG*)&pEm->Routine_0 = 0x101;
    }

    if (!G.Player.Damage_cnt && pEm->Timer0 < 10)
    {
        if (!Dir2 && LL < 2500 && (G.Room_player_flg & 4))
        {
            *(LONG*)&pEm->Routine_0 = 0x401;
        }
    }
}

static VOID Em31_mv05_br1(ENEMY_WORK* pEm)
{
    register ULONG LL; // distance to the player (L_pl)
    SVECTOR Sv; // unused; kept to reserve this stack slot
    VECTOR V; // unused; kept to reserve this stack slot
    MATRIX M; // unused; kept to reserve this stack slot
    SHORT Dir2; // facing check against the player, 0x400 test (0 = facing)

    LL = pEm->L_pl;

    Dir2 = Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x400);

    if (!Dir2 && LL > 2500)
    {
        *(LONG*)&pEm->Routine_0 = 0x101;
    }
}

static VOID Em31_mv05(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case 0:
        SET_MOVE(pEm, 1, 0, 31);

        if (pEm->Type & 1)
        {
            SET_MOVE(pEm, 2, 0, 31);
        }

        pEm->Routine_2 = 1;
        pEm->Timer0 = 40;

    case 1:
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x20);
        Spd_get(pEm, Kan, Seq, JOINT_REV);
        if (pEm->Hokan_flg >= 21)
        {
            pEm->Spd_x >>= 1;
        }

        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_REV, 0x80));
        Add_speedXZ(pEm, 0);

        if ((USHORT)pEm->Timer0-- <= 0) // unsigned test of the old value
        {
            *(LONG*)&pEm->Routine_0 = 0x101;
            if (!Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x400) && pEm->L_pl < 3000)
            {
                *(LONG*)&pEm->Routine_0 = 0x201;
                if ((Rnd() & 1) || G.Player.Life <= 0)
                {
                    *(LONG*)&pEm->Routine_0 = 0x401;
                }
            }
        }
    }
}

static VOID Em31_mv06_br(ENEMY_WORK* pEm)
{
}

static VOID Em31_mv06(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    PARTS_W* pP_ptr; // hand part; its Workm carries the hand matrix to Esp_call
    SVECTOR Sv0; // claw hit probe offset; later reused as the Esp_call offset
    SVECTOR Sv1; // second claw hit probe offset (+500 in Y)
    MATRIX M; // hand matrix from Em31_hand

    switch (pEm->Routine_2)
    {
    case 0:
        SET_MOVE(pEm, (Rnd() & 1) + 12, 0, 15);
        pEm->Routine_2 = 1;
        pEm->Timer2 = 0;

    case 1:
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 8);
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100)))
        {
            *(LONG*)&pEm->Routine_0 = 0x101;
            EF->At_timer = 20;

            EF->Etc_flg &= ~EM31_ETC_NO_FLINCH;
        }

        Add_speedXZ(pEm, 0);

        if (*(ULONG*)pEm->pNow_seq & 0x30000)
        {
            EF->Etc_flg |= EM31_ETC_NO_FLINCH;

            Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x10);
            Sv0.vx = 0;
            Sv0.vy = 0;
            Sv0.vz = 0;
            Sv1.vx = 0;
            Sv1.vy = 500;
            Sv1.vz = 0;
            pP_ptr = pEm->pSin_parts_ptr + 6;
            if ((L_pos_ckXZM(&pP_ptr->Workm, &G.Player.Pos_x, 800, &Sv0) || L_pos_ckXZM(&pP_ptr->Workm, &G.Player.Pos_x, 800, &Sv1)) && !G.Player.Damage_cnt)
            {
                Pl_life_down(5, 0);

                if (Pl_life_down(5, 0) == 2) // a second 5 damage; only this result is tested
                {
                    *(LONG*)&G.Player.Routine_0 = 3;
                }
                else
                {
                    *(LONG*)&G.Player.Routine_0 = 2;
                }
                G.Player.Damage_cnt |= 0x80;
                G.Player.pEnemy_ptr = pEm;
                G.Player.pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
                G.Player.pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;

                pEm->Timer2 = 2;

                Snd_se_enem(6, pEm);
                Em31_Tume_color(pEm);
                Pad_vib_set0(6, 0);
                Pad_vib_set1(8, 0x96, 4);
            }
        }

        if (*(SCHAR*)&pEm->Timer2)
        {
            (*(SCHAR*)&pEm->Timer2)--;
            Em31_hand(pEm, &M);
            Sv0.vx = 0x100 - Rnd() * 2;
            Sv0.vy = 0x274 - Rnd();
            Sv0.vz = 0x100 - Rnd() * 2;
            pP_ptr = pEm->pSin_parts_ptr + 6;
            pP_ptr->Workm = M;
            Esp_call(ESP_BIT(0x00, ESP_TYPE(0, 0), Rnd() * 4 + 0xC18), pEm->Cdir_y, &pP_ptr->Workm, &Sv0);

            pP_ptr = G.Player.pSin_parts_ptr;
            Sv0.vx = 0x100 - Rnd() * 2;
            Sv0.vy = 0;
            Sv0.vz = 0x100 - Rnd() * 2;
            Esp_call(ESP_BIT(0x00, ESP_TYPE(0, 0), Rnd() * 4 + 0x1000), 0, &pP_ptr->Workm, &Sv0);
        }
    }
}

static VOID Em31_mv07_br(ENEMY_WORK* pEm)
{
}

static VOID Em31_mv07(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    PARTS_W* pP_ptr; // part that emits the effects
    SVECTOR Sv; // Esp_call offset

    EF->Dm_cnt = 0;
    EF->Etc_flg |= EM31_ETC_NO_FLINCH;

    switch (pEm->Routine_2)
    {
    case 0:
        SET_MOVE(pEm, 14, 0, 15);
        pEm->Routine_2 = 1;

        pP_ptr = pEm->pSin_parts_ptr + 3;
        Sv.vx = 400;
        Sv.vy = 100;
        Sv.vz = 0;
        Esp_call(ESP_BIT(0x00, ESP_TYPE(0, 0), 0x13D0), pEm->Cdir_y, &pP_ptr->Workm, &Sv);

        pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW;

        pEm->Timer1 = pEm->Life;

        Snd_se_enem(12, pEm);

        G.Status_flg &= ~STAT_QUAKE_SMALL;

    case 1:
        if (pEm->Move_cnt == 30 || pEm->Move_cnt == 35 || pEm->Move_cnt == 50)
        {
            pP_ptr = pEm->pSin_parts_ptr + 3;
            Sv.vx = 300;
            Sv.vy = 0;
            Sv.vz = 0;
            Esp_call(ESP_BIT(0x00, ESP_TYPE(0, 0), 0x13D0), pEm->Cdir_y, &pP_ptr->Workm, &Sv);
        }

        if (pEm->Move_cnt >= 6 && pEm->Move_cnt < 25)
        {
            pP_ptr = pEm->pSin_parts_ptr + 2;
            Sv.vx = 400;
            Sv.vy = -44 - Rnd() * 2;
            Sv.vz = 128 - Rnd();
            Esp_call(ESP_BIT(0x00, ESP_TYPE(0, 0), 0x17B8), Rnd() << 4, &pP_ptr->Workm, &Sv);
            Sv.vy = -44 - Rnd() * 2;
            Sv.vz = 128 - Rnd();
            Esp_call(ESP_BIT(0x00, ESP_TYPE(1, 0), 0x17B8), Rnd() << 4, &pP_ptr->Workm, &Sv);

            if (pEm->Move_cnt == 15)
            {
                pP_ptr->Be_flg |= 0x80;
                *(ULONG*)&pP_ptr->Free[0] = 0x101030;
                *(ULONG*)&pP_ptr->Free[2] = 0x101020;
            }
        }

        if (pEm->Atd[0].At_w < 1100)
        {
            pEm->Atd[0].At_w += 5;
            pEm->Atd[0].At_d += 5;
            pEm->Atd[0].W += 5;
            pEm->Atd[0].D += 5;
        }

        pP_ptr = pEm->pSin_parts_ptr + 2;

        ((SHORT*)pP_ptr->pSa_dat_head)[8] -= (pEm->Move_cnt & 1) << 7;
        if (pEm->Move_cnt >= 61 && pEm->Move_cnt < 92)
        {
            ((SHORT*)pP_ptr->pSa_dat_head)[8] += 0x40;

            ((SHORT*)pP_ptr->pSa_dat_head)[6] += 0x80;
        }

        Sa_parts_allmv(pEm, pP_ptr);

        ((SHORT*)pP_ptr->pSa_dat_head)[8] += (pEm->Move_cnt & 1) << 7;

        if (pEm->Move_cnt >= 21)
        {
            pP_ptr = pEm->pSin_parts_ptr + 1;
            ((SHORT*)pP_ptr->pSa_dat_head)[6] += 0x40;
            if (((SHORT*)pP_ptr->pSa_dat_head)[6] > 0x1000)
            {
                ((SHORT*)pP_ptr->pSa_dat_head)[6] = 0x1000;
                EF->Etc_flg |= EM31_ETC_BREATHING;
            }
            Sa_parts_allmv(pEm, pP_ptr);
        }

        if (pEm->Move_cnt >= 21 && pEm->Move_cnt < 62 && !(pEm->Move_cnt & 3))
        {
            pP_ptr = pEm->pSin_parts_ptr + 2;
            Sv.vx = 364 - (Rnd() & 0x7F);
            Sv.vy = 200;
            Sv.vz = 364 - (Rnd() & 0x7F);
            Esp_call(ESP_BIT(0x00, ESP_TYPE(0, 0), 0x13D0), pEm->Cdir_y, &pP_ptr->Workm, &Sv);
            Sv.vz = -236 - (Rnd() & 0x7F);
            Esp_call(ESP_BIT(0x00, ESP_TYPE(0, 0), 0x13D0), pEm->Cdir_y, &pP_ptr->Workm, &Sv);
        }

        if (pEm->Move_cnt == 40)
        {
            pP_ptr = pEm->pSin_parts_ptr + 1;
            pP_ptr->Be_flg |= 0x80;
            *(ULONG*)&pP_ptr->Free[0] = 0x101040;
            *(ULONG*)&pP_ptr->Free[2] = 0x101020;
        }

        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100)))
        {
            *(LONG*)&pEm->Routine_0 = 0x101;
            EF->At_timer = 10;
            pEm->Neck_flg &= ~NECK_FLG_LOCK_BODY_YAW;
            EF->Etc_flg &= ~EM31_ETC_NO_FLINCH;
            EF->Etc_flg |= EM31_ETC_CORE_EXPOSED;

            pEm->Life = pEm->Timer1;
            if (pEm->Life > 100)
            {
                pEm->Life = 100;
            }

            return;
        }
        Add_speedXZ(pEm, 0);
    }

    pEm->Life = 9000;
}

static VOID Em31_mv08_br(ENEMY_WORK* pEm)
{
    SHORT No; // pod position index

    if (pEm->Sce_free0 & 0x10)
    {
        *(LONG*)&pEm->Routine_0 = 0x101;

        No = pEm->Sce_free0 & 0xF;
        pEm->Pos_x = Em31_mv08_pod[No][0];
        pEm->Pos_z = Em31_mv08_pod[No][1];
    }
}

static VOID Em31_mv08(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    SHORT No; // random pod position index, 0..2
    pEm->Damage_cnt |= 0x80;

    switch (pEm->Routine_2)
    {
    case 0:
        SET_MOVE(pEm, 16, 0, 0);
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
        pEm->Routine_2 = 1;

        EF->Etc_flg |= EM31_ETC_SKIP_DM_ACCRUAL;
        pEm->Timer1 = 5;

        pEm->Type &= ~EM_TYPE_SCE_FLG;

    case 1:
        if ((USHORT)pEm->Timer1-- <= 0) // unsigned test of the old value
        {
            No = Rnd() % 3;
            pEm->Pos_x = Em31_mv08_pod[No][0];
            pEm->Pos_z = Em31_mv08_pod[No][1];
            pEm->Timer1 = (Rnd() & 0xF) + 15;

            pEm->Cdir_y = Rnd() << 4;
        }

        break;

    case 2:
        pEm->Type |= EM_TYPE_SCE_FLG;
        pEm->Life = -1;
        break;

    case 3:
        pEm->Timer0 = 10;
    }
}

static VOID Em31_mv09_br(ENEMY_WORK* pEm)
{
}

static VOID Em31_mv09(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    SVECTOR Sv0; // hit probe offset; later reused as the Esp_call offset
    MATRIX M; // hand matrix from Em31_hand
    PARTS_W* pP_ptr; // part being changed or emitting effects

    if ((pEm->Damage_cnt & 0x7F) && pEm->Routine_2 >= 2 && pEm->Routine_2 < 4)
    {
        pEm->Routine_2 = 4;
    }

    switch (pEm->Routine_2)
    {
    case 0:
        SET_MOVE(pEm, 16, 0, 0);
        pEm->Routine_2 = 1;

        pEm->Damage_cnt &= 0x7F;

        pEm->Timer2 = 0;

        Snd_se_enem(3, pEm);

        pP_ptr = pEm->pSin_parts_ptr + 4;
        pP_ptr->Poly_rgb = 0x404040;
        pP_ptr = pEm->pSin_parts_ptr + 5;
        pP_ptr->Poly_rgb = 0x606060;

    case 1:
        pEm->Cdir_y -= 0x800;
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x80);
        pEm->Cdir_y += 0x800;

        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));

        if (pEm->Move_cnt == 4)
        {
            pP_ptr = pEm->pSin_parts_ptr + 4;
            pP_ptr->Be_flg &= ~EM31_PARTS_BE_STOWED;
            pP_ptr = pEm->pSin_parts_ptr + 5;
            pP_ptr->Be_flg &= ~EM31_PARTS_BE_STOWED;
            pP_ptr = pEm->pSin_parts_ptr + 6;
            pP_ptr->Be_flg &= ~EM31_PARTS_BE_STOWED;
            pP_ptr = pEm->pSin_parts_ptr + 7;
            pP_ptr->Be_flg &= ~EM31_PARTS_BE_STOWED;
            pP_ptr = pEm->pSin_parts_ptr + 8;
            pP_ptr->Be_flg &= ~EM31_PARTS_BE_STOWED;
        }

        if (pEm->Move_cnt >= 5 && pEm->Move_cnt < 10)
        {
            pEm->Pos_y += 300;
        }

        if (pEm->Move_cnt == 8)
        {
            Snd_se_enem(1, pEm);
        }

        Em31_hand(pEm, &M);
        if (*(ULONG*)pEm->pNow_seq & 0x30000)
        {
            Sv0.vx = 0;
            Sv0.vy = 0;
            Sv0.vz = 0;
            if (L_pos_ckXZM(&M, &G.Player.Pos_x, 800, &Sv0) && !G.Player.Damage_cnt)
            {
                Pl_life_down(5, 0);

                if (Pl_life_down(5, 0) == 2)
                {
                    *(LONG*)&G.Player.Routine_0 = 3;
                }
                else
                {
                    *(LONG*)&G.Player.Routine_0 = 0x202;
                }

                G.Player.Damage_cnt |= 0x80;
                G.Player.pEnemy_ptr = pEm;
                pEm->Timer2 = 5;

                Em31_Tume_color(pEm);
                Snd_se_enem(2, pEm);
                Pad_vib_set0(8, 0);
                Pad_vib_set1(6, 0x96, 4);
            }
        }

        if (*(SCHAR*)&pEm->Timer2)
        {
            (*(SCHAR*)&pEm->Timer2)--;
            Em31_hand(pEm, &M);
            Sv0.vx = 0x100 - Rnd() * 2;
            Sv0.vy = 0x274 - Rnd();
            Sv0.vz = 0x100 - Rnd() * 2;
            pP_ptr = pEm->pSin_parts_ptr + 6;
            pP_ptr->Workm = M;
            Esp_call(ESP_BIT(0x00, ESP_TYPE(0, 0), Rnd() * 4 + 0xC18), pEm->Cdir_y, &pP_ptr->Workm, &Sv0);

            pP_ptr = G.Player.pSin_parts_ptr + 8;
            Sv0.vx = 0x40 - (Rnd() >> 1);
            Sv0.vy = 0x40 - (Rnd() >> 1);
            Sv0.vz = 0x40 - (Rnd() >> 1);
            Esp_call(ESP_BIT(0x00, ESP_TYPE(0, 0), Rnd() * 4 + 0x1000), 0, &pP_ptr->Workm, &Sv0);
        }
        break;

    case 2:
        pEm->Timer0 = 20;
        pEm->Routine_2 = 3;
        SET_MOVE(pEm, 18, 0, 0);

        pEm->Timer2 = 0;

    case 3:
        if (pEm->Move_cnt >= 21 && pEm->Move_cnt < 34)
        {
            pEm->Cdir_y -= 0x800;
            Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 8);
            pEm->Cdir_y += 0x800;
        }

        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100))) // Sce_free0 0x20 selects the alternate routine 7
        {
            pEm->Routine_2 = 4;
            if (pEm->Sce_free0 & 0x20)
            {
                pEm->Routine_2 = 7;
            }
        }

        Em31_hand(pEm, &M);
        if (*(ULONG*)pEm->pNow_seq & 0x30000)
        {
            Sv0.vx = 0;
            Sv0.vy = 0;
            Sv0.vz = 0;
            if (L_pos_ckXZM(&M, &G.Player.Pos_x, 500, &Sv0) && !G.Player.Damage_cnt)
            {
                Pl_life_down(5, 0);

                if (Pl_life_down(2, 0) == 2)
                {
                    *(LONG*)&G.Player.Routine_0 = 3;
                }
                else
                {
                    *(LONG*)&G.Player.Routine_0 = 0x202;
                }

                G.Player.Damage_cnt |= 0x80;
                G.Player.pEnemy_ptr = pEm;
                pEm->Timer2 = 5;

                Em31_Tume_color(pEm);
                Snd_se_enem(2, pEm);
                Pad_vib_set0(8, 0);
                Pad_vib_set1(6, 0x96, 4);
            }
        }

        if (*(SCHAR*)&pEm->Timer2)
        {
            (*(SCHAR*)&pEm->Timer2)--;
            Em31_hand(pEm, &M);
            Sv0.vx = 0x100 - Rnd() * 2;
            Sv0.vy = 0x274 - Rnd();
            Sv0.vz = 0x100 - Rnd() * 2;
            pP_ptr = pEm->pSin_parts_ptr + 6;
            pP_ptr->Workm = M;
            Esp_call(ESP_BIT(0x00, ESP_TYPE(0, 0), Rnd() * 4 + 0xC18), pEm->Cdir_y, &pP_ptr->Workm, &Sv0);

            pP_ptr = G.Player.pSin_parts_ptr + 8;
            Sv0.vx = 0x40 - (Rnd() >> 1);
            Sv0.vy = 0x40 - (Rnd() >> 1);
            Sv0.vz = 0x40 - (Rnd() >> 1);
            Esp_call(ESP_BIT(0x00, ESP_TYPE(0, 0), Rnd() * 4 + 0x1000), 0, &pP_ptr->Workm, &Sv0);
        }
        break;

    case 4:
        SET_MOVE(pEm, 17, 0, 0);
        pEm->Routine_2 = 5;
        pEm->Damage_cnt |= 0x80;
        pEm->Timer3 = 5;

    case 5:
        if (pEm->Timer3)
        {
            (pEm->Timer3)--;
            if (!(pEm->Sce_free0 & 0x20)) // with Sce_free0 0x20 only the slow Pos_y -= 10 below applies
            {
                pEm->Pos_y -= 300;
            }
        }
        if (pEm->Sce_free0 & 0x20)
        {
            pEm->Pos_y -= 10;
        }

        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
        break;

    case 6:
        *(LONG*)&pEm->Routine_0 = 1;

        pEm->Sce_free0 &= ~0x10;

        if (pEm->Sce_free0 & 0x20)
        {
            *(LONG*)&pEm->Routine_0 = 0x20001;
        }

        pEm->Timer0 = 60;

        pP_ptr = pEm->pSin_parts_ptr + 4;
        pP_ptr->Be_flg |= EM31_PARTS_BE_STOWED;
        pP_ptr = pEm->pSin_parts_ptr + 5;
        pP_ptr->Be_flg |= EM31_PARTS_BE_STOWED;
        pP_ptr = pEm->pSin_parts_ptr + 6;
        pP_ptr->Be_flg |= EM31_PARTS_BE_STOWED;
        pP_ptr = pEm->pSin_parts_ptr + 7;
        pP_ptr->Be_flg |= EM31_PARTS_BE_STOWED;
        pP_ptr = pEm->pSin_parts_ptr + 8;
        pP_ptr->Be_flg |= EM31_PARTS_BE_STOWED;
        break;

    case 7:
        pEm->Routine_2 = 8;
        pEm->Timer0 = 20;

    case 8:
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
        if ((USHORT)pEm->Timer0-- <= 0)
        {
            pEm->Routine_2 = 4;
        }
    }
}

static VOID Em31_mv0a_br(ENEMY_WORK* pEm)
{
}

static VOID Em31_mv0a(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    PARTS_W* pP_ptr; // part being animated or emitting effects
    SVECTOR Sv; // Esp_call offset

    switch (pEm->Routine_2)
    {
    case 0:
        SET_MOVE(pEm, 19, 0, 0);
        pEm->Routine_2 = 1;

        pEm->Timer3 = 0;
        pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW;

        pP_ptr = pEm->pSin_parts_ptr + 2;
        pP_ptr->Be_flg |= 0xC00;
        pP_ptr->Size_x = 0x1000;
        pP_ptr->Size_y = 0x1000;
        pP_ptr->Size_z = 0x1000;
        pP_ptr = pEm->pSin_parts_ptr + 4;
        pP_ptr->Be_flg |= 0x800;
        pP_ptr = pEm->pSin_parts_ptr + 3;
        pP_ptr->Be_flg |= 0x4800;
        pP_ptr = pEm->pSin_parts_ptr + 9;
        pP_ptr->Be_flg |= 0x800;
        pP_ptr = pEm->pSin_parts_ptr + 1;
        pP_ptr->Be_flg |= 0xC00;
        pP_ptr->Size_x = 0x1000;
        pP_ptr->Size_y = 0x1000;
        pP_ptr->Size_z = 0x1000;
        pP_ptr = pEm->pSin_parts_ptr;
        pP_ptr->Be_flg |= EM31_PARTS_BE_SHELL_CLOSED;
        pP_ptr->Size_x = 0x1000;
        pP_ptr->Size_y = 0x1000;
        pP_ptr->Size_z = 0x1000;

        pEm->Timer0 = 150;
        pEm->Timer2 = 0;

    case 1:
        if (pEm->Sce_free0 & 1)
        {
            pEm->Routine_2 = 2;
        }

        break;

    case 2:
        pP_ptr = pEm->pSin_parts_ptr + 2;
        if (pEm->Move_cnt >= 6 && pEm->Move_cnt < 35)
        {
            ((SHORT*)pP_ptr->pSa_dat_head)[6] -= (pEm->Move_cnt - 10) * 8;

            ((SHORT*)pP_ptr->pSa_dat_head)[8] += (pEm->Move_cnt - 10) * 8;
        }

        if (pEm->Move_cnt >= 36 && pEm->Move_cnt < 60)
        {
            ((SHORT*)pP_ptr->pSa_dat_head)[6] += (pEm->Move_cnt - 35) * 4;

            ((SHORT*)pP_ptr->pSa_dat_head)[8] -= (pEm->Move_cnt - 35) * 4;
        }

        if (pEm->Move_cnt >= 61 && pEm->Move_cnt < 75)
        {
            ((SHORT*)pP_ptr->pSa_dat_head)[6] -= (pEm->Move_cnt - 60) * 8;

            ((SHORT*)pP_ptr->pSa_dat_head)[8] += (pEm->Move_cnt - 60) * 8;
        }

        if (pEm->Move_cnt >= 76)
        {
            ((SHORT*)pP_ptr->pSa_dat_head)[6] += (pEm->Move_cnt - 75) * 2;

            ((SHORT*)pP_ptr->pSa_dat_head)[8] -= (pEm->Move_cnt - 75) * 2;
        }

        ((SHORT*)pP_ptr->pSa_dat_head)[6] -= ((pEm->Move_cnt & 1) * 2 - 1) * 60;

        ((SHORT*)pP_ptr->pSa_dat_head)[8] += ((pEm->Move_cnt & 1) * 2 - 1) * 60;

        Sa_parts_allmv(pEm, pP_ptr);

        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100)))
        {
            SET_MOVE(pEm, 20, 0, 15);
            pEm->Routine_2 = 3;

            pEm->Timer3 = 0;

            pEm->Timer0 = 0;
        }

        Add_speedXZ(pEm, 0);
        break;

    case 3:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        if (!pEm->Move_cnt)
        {
            pEm->Move_cnt++;
            Spd_get(pEm, Kan, Seq, JOINT_FWD);
            pEm->Move_cnt--;
            pEm->Hokan_flg = 15;
        }
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
        Add_speedXZ(pEm, 0);

        pP_ptr = pEm->pSin_parts_ptr + 2;
        if (pEm->Timer0 > 30 && !(pEm->Timer3 & 1))
        {
            ((SHORT*)pP_ptr->pSa_dat_head)[6] -= (pEm->Timer0 - 30) * 4;

            ((SHORT*)pP_ptr->pSa_dat_head)[8] += (pEm->Timer0 - 30) * 4;

            if (((SHORT*)pP_ptr->pSa_dat_head)[8] > 0x1000)
            {
                ((SHORT*)pP_ptr->pSa_dat_head)[8] = 0x1000;
                ((SHORT*)pP_ptr->pSa_dat_head)[6] = 0;

                pEm->Timer3 |= 1;
            }
        }

        if ((pEm->Timer3 & 1) && !(pEm->Timer3 & 4))
        {
            ((SHORT*)pP_ptr->pSa_dat_head)[8] -= 0x80;
            if (((SHORT*)pP_ptr->pSa_dat_head)[8] < 0)
            {
                ((SHORT*)pP_ptr->pSa_dat_head)[8] = 0;
                pEm->Timer3 |= 4;
            }
        }

        ((SHORT*)pP_ptr->pSa_dat_head)[6] += ((pEm->Move_cnt & 1) * 2 - 1) * 120;

        ((SHORT*)pP_ptr->pSa_dat_head)[8] -= ((pEm->Move_cnt & 1) * 2 - 1) * 120;

        Sa_parts_allmv(pEm, pP_ptr);

        if (pEm->Timer0 == 41)
        {
            pP_ptr = pEm->pSin_parts_ptr + 3;
            Esp_call(ESP_BIT(0x00, ESP_TYPE(3, 0), 0x1FA0), pEm->Cdir_y, &pP_ptr->Workm, 0);
        }

        if (pEm->Timer0 >= 46)
        {
            pP_ptr = pEm->pSin_parts_ptr + 3;
            if (pP_ptr->Be_flg & EM31_PARTS_BE_SHELL_CLOSED)
            {
                pP_ptr->Be_flg &= ~EM31_PARTS_BE_STOWED;
                pP_ptr->Size_y += (pEm->Timer0 - 45) * 2;
                if (pP_ptr->Size_y >= 0x1000)
                {
                    pP_ptr->Be_flg &= ~EM31_PARTS_BE_SHELL_CLOSED;

                    SET_MOVE(pEm, 21, 0, 15);
                    pEm->Routine_2 = 4;

                    pEm->Timer3 = 0;
                }
            }
        }

        pEm->Timer0++;

        break;

    case 4:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        if (!pEm->Move_cnt)
        {
            pEm->Move_cnt++;
            Spd_get(pEm, Kan, Seq, JOINT_FWD);
            pEm->Move_cnt--;
        }
        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100)))
        {
            SET_MOVE(pEm, 22, 0, 15);
            pEm->Routine_2 = 5;

            pEm->Timer3 = 0;

            pEm->Timer0 = 0;
            pEm->Neck_flg &= ~NECK_FLG_LOCK_BODY_YAW;
        }

        Add_speedXZ(pEm, 0);
        break;

    case 5:
        if (pEm->Timer0++ - 45 == 0) // compares the old (pre-increment) value
        {
            pEm->Timer3 = 0;
            pEm->Routine_2 = 6;
            pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW;

            Em31_me_tate_d = 0;
            Em31_me_yoko_d = 0;
        }

        if (pEm->Timer0 == 20)
        {
            *(SCHAR*)&Em31_me_tate_d = -15;
            Em31_me_yoko_d = 0;
        }
        if (pEm->Timer0 == 30)
        {
            *(SCHAR*)&Em31_me_tate_d = -15;
            Em31_me_yoko_d = 8;
        }

        pP_ptr = pEm->pSin_parts_ptr + 4;
        if (pEm->Timer0 > 0 && !(pEm->Timer3 & 1))
        {
            ((SHORT*)pP_ptr->pSa_dat_head)[6] -= pEm->Timer0 * 16;

            if (((SHORT*)pP_ptr->pSa_dat_head)[6] < 0)
            {
                ((SHORT*)pP_ptr->pSa_dat_head)[6] = 0;
                pEm->Timer3 |= 1;
            }
        }
        Sa_parts_allmv(pEm, pP_ptr);

        break;

    case 6:
        Sv.vx = -100;
        Sv.vy = 100;
        Sv.vz = 0;

        pP_ptr = pEm->pSin_parts_ptr + 8;
        if (pEm->Move_cnt >= 16 && (pP_ptr->Be_flg & EM31_PARTS_BE_SHELL_CLOSED))
        {
            pP_ptr->Size_y += (pEm->Move_cnt - 15) << 5;
            if (pP_ptr->Size_y >= 0x1000)
            {
                pP_ptr->Be_flg &= ~EM31_PARTS_BE_SHELL_CLOSED;
            }

            pP_ptr->Size_x += (pEm->Move_cnt - 15) << 5;
            pP_ptr->Size_z += (pEm->Move_cnt - 15) << 5;
            if (pP_ptr->Size_y >= 0x1000)
            {
                pP_ptr->Size_x = 0x1000;
                pP_ptr->Size_z = 0x1000;
            }

            if (pEm->Move_cnt & 1)
            {
                Esp_call(ESP_BIT(0x00, ESP_TYPE(4, 2), Rnd() * 8 + 0x800), 0, &pP_ptr->Workm, &Sv);
            }
        }

        pP_ptr = pEm->pSin_parts_ptr + 6;
        if (pEm->Move_cnt >= 21 && (pP_ptr->Be_flg & EM31_PARTS_BE_SHELL_CLOSED))
        {
            pP_ptr->Size_y += (pEm->Move_cnt - 20) << 5;
            if (pP_ptr->Size_y >= 0x1000)
            {
                pP_ptr->Be_flg &= ~EM31_PARTS_BE_SHELL_CLOSED;
            }

            pP_ptr->Size_x += (pEm->Move_cnt - 20) << 5;
            pP_ptr->Size_z += (pEm->Move_cnt - 20) << 5;
            if (pP_ptr->Size_y >= 0x1000)
            {
                pP_ptr->Size_x = 0x1000;
                pP_ptr->Size_z = 0x1000;
            }
            if (pEm->Move_cnt & 1)
            {
                Esp_call(ESP_BIT(0x00, ESP_TYPE(4, 2), Rnd() * 8 + 0x800), 0, &pP_ptr->Workm, &Sv);
            }
        }

        pP_ptr = pEm->pSin_parts_ptr + 7;
        if (pEm->Move_cnt >= 41 && (pP_ptr->Be_flg & EM31_PARTS_BE_SHELL_CLOSED))
        {
            pP_ptr->Size_y += (pEm->Move_cnt - 40) << 5;
            if (pP_ptr->Size_y >= 0x1000)
            {
                pP_ptr->Be_flg &= ~EM31_PARTS_BE_SHELL_CLOSED;
            }

            pP_ptr->Size_x += (pEm->Move_cnt - 40) << 5;
            pP_ptr->Size_z += (pEm->Move_cnt - 40) << 5;
            if (pP_ptr->Size_y >= 0x1000)
            {
                pP_ptr->Size_x = 0x1000;
                pP_ptr->Size_z = 0x1000;
            }
            if (pEm->Move_cnt & 1)
            {
                Esp_call(ESP_BIT(0x00, ESP_TYPE(4, 2), Rnd() * 8 + 0x800), 0, &pP_ptr->Workm, &Sv);
            }
        }

        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100)))
        {
            pEm->Routine_2 = 7;
            pEm->Timer0 = 0;

            pEm->Sce_free0 |= 2;

            SET_MOVE(pEm, 0, 0, 255);
        }

        Add_speedXZ(pEm, 0);
        break;

    case 7:
        if (pEm->Timer0 > 30)
        {
            Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x10));
        }

        pEm->Timer0++;

        if (pEm->Sce_free0 & 4)
        {
            pEm->Routine_2 = 8;

            pEm->Spd_x = 200;
            pEm->Spd_y = 0;
            pEm->Spd_z = 0;

            pEm->Timer0 = 0;

            SET_MOVE(pEm, 15, 0, 0);
            Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));

            pP_ptr = pEm->pSin_parts_ptr + 2;
            pP_ptr->Be_flg &= ~0xC00;
            pP_ptr = pEm->pSin_parts_ptr + 4;
            pP_ptr->Be_flg &= ~0x800;
            pP_ptr = pEm->pSin_parts_ptr + 3;
            pP_ptr->Be_flg &= ~0x4800;
            pP_ptr = pEm->pSin_parts_ptr + 9;
            pP_ptr->Be_flg &= ~0x800;
            pP_ptr = pEm->pSin_parts_ptr + 1;
            pP_ptr->Be_flg &= ~0xC00;
            pP_ptr = pEm->pSin_parts_ptr;
            pP_ptr->Be_flg &= ~EM31_PARTS_BE_SHELL_CLOSED;

            Snd_se_enem(9, pEm);
        }

        break;

    case 8:
        pEm->Pos_y += pEm->Timer0 * 30;
        pEm->Timer0++;
        if (pEm->Pos_y >= -1999)
        {
            pEm->Routine_2 = 9;
        }

        Add_speedXZ(pEm, 0);
        break;

    case 9:
        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100)))
        {
            pEm->Routine_2 = 10;
            pEm->Neck_flg &= ~NECK_FLG_LOCK_BODY_YAW;
        }

        pEm->Pos_y += pEm->Timer0 * 30;
        pEm->Timer0++;
        if (pEm->Pos_y >= -399)
        {
            pEm->Pos_y = 0;
        }

        if (pEm->Move_cnt < 12)
        {
            Add_speedXZ(pEm, 0);
        }

        break;

    case 10:
        *(LONG*)&pEm->Routine_0 = 0x101;
        EF->At_timer = 10;
        pEm->Neck_flg &= ~NECK_FLG_LOCK_BODY_YAW;
    }

    pP_ptr = pEm->pSin_parts_ptr + 2;
    pP_ptr->Size_x = 0x1000 - (SCHAR)Em31_iki[(SCHAR)pEm->Timer2];
    pP_ptr->Size_y = 0x1000 - (SCHAR)Em31_iki[(SCHAR)pEm->Timer2];
    pP_ptr->Size_z = 0x1000 - (SCHAR)Em31_iki[(SCHAR)pEm->Timer2];
    pP_ptr = pEm->pSin_parts_ptr + 1;
    pP_ptr->Size_x = 0x1000 - (SCHAR)Em31_iki[(SCHAR)pEm->Timer2];
    pP_ptr->Size_y = 0x1000 - (SCHAR)Em31_iki[(SCHAR)pEm->Timer2];
    pP_ptr->Size_z = 0x1000 - (SCHAR)Em31_iki[*(SCHAR*)&pEm->Timer2];
    pP_ptr = pEm->pSin_parts_ptr;
    pP_ptr->Size_x = 0x1000 - (SCHAR)Em31_iki[*(SCHAR*)&pEm->Timer2];
    pP_ptr->Size_y = 0x1000 - (SCHAR)Em31_iki[*(SCHAR*)&pEm->Timer2];
    pP_ptr->Size_z = 0x1000 - (SCHAR)Em31_iki[*(SCHAR*)&pEm->Timer2];
    pEm->Timer2++;
    pEm->Timer2 &= 0x3F;
}

static VOID Em31_mv0b_br(ENEMY_WORK* pEm)
{
}

static VOID Em31_mv0b(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    PARTS_W* pP_ptr; // hand part; its Workm carries the hand matrix to Esp_call
    SVECTOR Sv0; // claw hit probe offset; later reused as the Esp_call offset
    SVECTOR Sv1; // second claw hit probe offset (+500 in Y)
    MATRIX M; // hand matrix from Em31_hand

    switch (pEm->Routine_2)
    {
    case 0:
        SET_MOVE(pEm, 9, 1, 7);
        pEm->Routine_2 = 1;
        pEm->Timer3 = 0;
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x20);
        pEm->Timer2 = 0;
        pEm->Timer1 = 0;

    case 1:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x200)))
        {
            *(LONG*)&pEm->Routine_0 = 0x101;
            EF->At_timer = 10;

            EF->Etc_flg &= ~EM31_ETC_NO_FLINCH;
        }

        Add_speedXZ(pEm, 0);

        if (!pEm->Timer3)
        {
            Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x20);
        }

        Em31_hand(pEm, &M);

        if (*(ULONG*)pEm->pNow_seq & 0x30000)
        {
            EF->Etc_flg |= EM31_ETC_NO_FLINCH;

            Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x20);
            Sv0.vx = 0;
            Sv0.vy = 0;
            Sv0.vz = 0;
            Sv1.vx = 0;
            Sv1.vy = 500;
            Sv1.vz = 0;
            if ((L_pos_ckXZM(&M, &G.Player.Pos_x, 800, &Sv0) || L_pos_ckXZM(&M, &G.Player.Pos_x, 800, &Sv1)) && !G.Player.Damage_cnt)
            {
                Pl_life_down(30, 1);

                *(LONG*)&G.Player.Routine_0 = 0x202;
                G.Player.Neck_flg |= NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH;
                G.Player.Damage_cnt |= 0x80;
                G.Player.pEnemy_ptr = pEm;
                G.Player.pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
                G.Player.pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;

                EF->Etc_flg &= ~EM31_ETC_SKIP_DM_ACCRUAL;

                pEm->Timer2 = 5;

                Snd_se_enem(4, pEm);
                Pad_vib_set0(8, 0);
                Pad_vib_set1(8, 0xFA, 4);
            }

            Sv0.vx = 0;
            Sv0.vy = 1000;
            Sv0.vz = 0;
            ApplyMatrixSV(&M, &Sv0, &Sv0);
            M.t[0] += Sv0.vx;
            M.t[1] += Sv0.vy;
            M.t[2] += Sv0.vz;
            Sca_get_ground(M.t, 600, 0x8000, 1);
            if (Ground_in_flg)
            {
                pP_ptr = pEm->pSin_parts_ptr + 6;
                Sv0.vx = 0;
                Sv0.vy = 1000;
                Sv0.vz = 0;
                pP_ptr->Workm = M;
                Esp_call(ESP_BIT(0x01, ESP_TYPE(6, 0), 0x1FA0), pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
                Sv0.vx += 0x40 - (Rnd() & 0x7F);
                Esp_call(ESP_BIT(0x01, ESP_TYPE(6, 0), 0x1FA0), pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
                Sv0.vy += 0x80 - (Rnd() & 0xFF);
                Esp_call(ESP_BIT(0x01, ESP_TYPE(6, 0), 0x1FA0), pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
                Sv0.vz += 0x40 - (Rnd() & 0x7F);
                Esp_call(ESP_BIT(0x01, ESP_TYPE(6, 0), 0x1FA0), pEm->Cdir_y, &pP_ptr->Workm, &Sv0);

                if (!pEm->Timer1)
                {
                    Snd_se_enem(7, pEm);
                    pEm->Timer1 = 7;
                }
            }
        }

        G.Status_flg &= ~STAT_QUAKE_SMALL;
        if (pEm->Timer1)
        {
            pEm->Timer1--;
            G.Status_flg |= STAT_QUAKE_SMALL;
        }

        if (*(SCHAR*)&pEm->Timer2)
        {
            (*(SCHAR*)&pEm->Timer2)--;
            Em31_hand(pEm, &M);
            Sv0.vx = 0x100 - Rnd() * 2;
            Sv0.vy = 0x4E8 - Rnd() * 2;
            Sv0.vz = 0x100 - Rnd() * 2;
            pP_ptr = pEm->pSin_parts_ptr + 6;
            pP_ptr->Workm = M;
            Esp_call(ESP_BIT(0x00, ESP_TYPE(0, 0), Rnd() * 4 + 0x1000), pEm->Cdir_y, &pP_ptr->Workm, &Sv0);

            pP_ptr = G.Player.pSin_parts_ptr;
            Sv0.vx = 0x100 - Rnd() * 2;
            Sv0.vy = 0;
            Sv0.vz = 0x100 - Rnd() * 2;
            Esp_call(ESP_BIT(0x00, ESP_TYPE(0, 0), Rnd() * 4 + 0x1000), 0, &pP_ptr->Workm, &Sv0);
        }

        if (pEm->Move_cnt == 10 && !pEm->Timer3)
        {
            SET_MOVE(pEm, 11, 0, 7);
            pEm->Timer3 = 1;
        }
    }
}

static VOID Em31_mv0c_br(ENEMY_WORK* pEm)
{
}

static VOID Em31_mv0c(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    SVECTOR Sv0; // unused; kept to reserve this stack slot
    SVECTOR Sv1; // unused; kept to reserve this stack slot
    MATRIX M; // unused; kept to reserve this stack slot
    PARTS_W* pP_ptr; // part being darkened, hidden or shown

    switch (pEm->Routine_2)
    {
    case 0:
        SET_MOVE(pEm, 0, 0, 7);

        pP_ptr = pEm->pSin_parts_ptr + 4;
        pP_ptr->Poly_rgb = 0x404040;
        pP_ptr = pEm->pSin_parts_ptr + 5;
        pP_ptr->Poly_rgb = 0x606060;

        pEm->Spd_x = 0;
        pEm->Spd_z = 0;

        pEm->Timer1 = 5;

        if (pEm->Sce_free0 & 1)
        {
            pEm->Routine_2 = 1;
        }

        break;

    case 1:
        if (pEm->Move_cnt == 17)
        {
            pP_ptr = pEm->pSin_parts_ptr + 4;
            pP_ptr->Be_flg &= ~EM31_PARTS_BE_STOWED;
        }
        if (pEm->Move_cnt == 14)
        {
            pP_ptr = pEm->pSin_parts_ptr + 5;
            pP_ptr->Be_flg &= ~EM31_PARTS_BE_STOWED;
        }
        if (pEm->Move_cnt == 11)
        {
            pP_ptr = pEm->pSin_parts_ptr + 6;
            pP_ptr->Be_flg &= ~EM31_PARTS_BE_STOWED;
            pP_ptr = pEm->pSin_parts_ptr + 7;
            pP_ptr->Be_flg &= ~EM31_PARTS_BE_STOWED;
            pP_ptr = pEm->pSin_parts_ptr + 8;
            pP_ptr->Be_flg &= ~EM31_PARTS_BE_STOWED;
        }

        if (Joint_move(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr, JOINT_LATE(JOINT_FWD, 0x200)))
        {
            pEm->Routine_2 = 2;
            SET_MOVE(pEm, 1, 0, 7);
            pEm->Timer0 = 10;
            pEm->Timer1 = 5;
        }
        Add_speedXZ(pEm, 0);

        if (pEm->Move_cnt >= 11)
        {
            pEm->Spd_x += 70;
        }

        break;

    case 2:
        if ((USHORT)pEm->Timer0-- <= 0) // unsigned test of the old value
        {
            pEm->Routine_2 = 3;
            pEm->Spd_x = 0;
        }

        pEm->Pos_x += 16 - (Rnd() & 0x1F);
        pEm->Pos_z += 16 - (Rnd() & 0x1F);

        break;

    case 3:
        if (Joint_move(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr, JOINT_LATE(JOINT_FWD, 0x200)))
        {
            pEm->Routine_2 = 4;
            SET_MOVE(pEm, 1, 0, 7);
        }
        Add_speedXZ(pEm, 0);
        pEm->Spd_x -= 4;

        if (pEm->Move_cnt == 25)
        {
            pP_ptr = pEm->pSin_parts_ptr + 4;
            pP_ptr->Be_flg |= EM31_PARTS_BE_STOWED;
        }
        if (pEm->Move_cnt == 30)
        {
            pP_ptr = pEm->pSin_parts_ptr + 5;
            pP_ptr->Be_flg |= EM31_PARTS_BE_STOWED;
        }
        break;

    case 4:
        pEm->Routine_2 = 0;
        pP_ptr = pEm->pSin_parts_ptr + 6;
        pP_ptr->Be_flg |= EM31_PARTS_BE_STOWED;
        pP_ptr = pEm->pSin_parts_ptr + 7;
        pP_ptr->Be_flg |= EM31_PARTS_BE_STOWED;
        pP_ptr = pEm->pSin_parts_ptr + 8;
        pP_ptr->Be_flg |= EM31_PARTS_BE_STOWED;
    }
}

static INT Em31_Tume_color(ENEMY_WORK* pEm)
{
    PARTS_W* pP_ptr; // claw parts 6-8 in turn

    if (!(EF->Etc_flg & EM31_ETC_TUME_ARMED))
    {
        pP_ptr = pEm->pSin_parts_ptr + 6;

        pP_ptr->Be_flg |= 0x80;
        *(LONG*)&pP_ptr->Free[0] = 0x40;
        *(LONG*)&pP_ptr->Free[2] = 0x30;
        pP_ptr++;
        pP_ptr->Be_flg |= 0x80;
        *(LONG*)&pP_ptr->Free[0] = 0x40;
        *(LONG*)&pP_ptr->Free[2] = 0x30;
        pP_ptr++;
        pP_ptr->Be_flg |= 0x80;
        *(LONG*)&pP_ptr->Free[0] = 0x40;
        *(LONG*)&pP_ptr->Free[2] = 0x30;

        EF->Etc_flg |= EM31_ETC_TUME_ARMED;
    }
}

static VOID Em31_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    SVECTOR Sv; // blood spray position, first emitter
    SVECTOR Sv0; // blood spray position, second emitter
    SHORT Ck; // direction from the enemy to the player (12-bit angle)
    MATRIX M; // rotation matrix for that direction
    PARTS_W* pP_ptr; // part the blood sprays from

    if (!pEm->Routine_2)
    {
        pP_ptr = pEm->pSin_parts_ptr + 1;
        Ck = Direction_ck(pEm->Pos_x, pEm->Pos_z, G.Player.Pos_x, G.Player.Pos_z);

        if (pEm->Type != 2)
        {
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
                Sv.vy = 700;
                Sv0.vx = (pEm->Spd_x << 1) + 150;
                Sv0.vy = 700;
            }
            ApplyMatrixSV(&M, &Sv, &Sv);
            Sv.vx += pP_ptr->Workm.t[0];
            Sv.vy += pP_ptr->Workm.t[1];
            Sv.vz += pP_ptr->Workm.t[2];
            ApplyMatrixSV(&M, &Sv0, &Sv0);
            Sv0.vx += pP_ptr->Workm.t[0];
            Sv0.vy += pP_ptr->Workm.t[1];
            Sv0.vz += pP_ptr->Workm.t[2];

            if (pEm->Routine_1 != ITEM_16 && pEm->Routine_1 != ITEM_12)
            {
                Esp_call(ESP_BIT(0x00, ESP_TYPE(1, 0), Rnd() * 8 + 0x17D0), Ck, &GsIDMATRIX, &Sv);
                Sv.vy += 0x40 - (Rnd() & 0x3F);
                Esp_call(ESP_BIT(0x00, ESP_TYPE(0, 0), Rnd() * 8 + 0x17D0), Ck, &GsIDMATRIX, &Sv);

                Esp_call(ESP_BIT(0x00, ESP_TYPE(0, 0), Rnd() * 8 + 0x17D0), Ck, &GsIDMATRIX, &Sv0);
                Sv.vy += 0x40 - (Rnd() & 0x3F); // changes Sv, not Sv0, so the next spray is not jittered
                Esp_call(ESP_BIT(0x00, ESP_TYPE(0, 0), Rnd() * 8 + 0x17D0), Ck, &GsIDMATRIX, &Sv0);

                if (pEm->Routine_1 != ITEM_01)
                {
                    Snd_se_enem(2, pEm);
                }
            }
        }
        else
        {
            pP_ptr = pEm->pSin_parts_ptr + 5;
            Sv.vx = 0x40 - (Rnd() >> 1);
            Sv.vy = 0;
            Sv.vz = 0x40 - (Rnd() >> 1);
            Esp_call(ESP_BIT(0x00, ESP_TYPE(1, 0), Rnd() * 8 + 0x17D0), Ck, &pP_ptr->Workm, &Sv);
            Sv.vy += 0x40 - (Rnd() & 0x3F);
            Esp_call(ESP_BIT(0x00, ESP_TYPE(0, 0), Rnd() * 8 + 0x17D0), Ck, &pP_ptr->Workm, &Sv);
            pP_ptr = pEm->pSin_parts_ptr + 6;
            Esp_call(ESP_BIT(0x00, ESP_TYPE(0, 0), Rnd() * 8 + 0x17D0), Ck, &pP_ptr->Workm, &Sv);

            Snd_se_enem(4, pEm);
        }

        EF->Me_r_0 = 1;
        EF->Me_r_1 = 0;

        if (pEm->Routine_1 == ITEM_05 || pEm->Routine_1 == ITEM_06)
        {
            EF->Mg_rout0 = 1;
        }

        if (pEm->Damage_no < 3)
        {
            if (pEm->Routine_1 == ITEM_09)
            {
                Em31_bomdm(pEm);
            }

            if (pEm->Routine_1 == ITEM_17)
            {
                Em31_dm_type17(pEm);
            }

            if (pEm->Routine_1 == ITEM_10)
            {
                Em31_firedm(pEm);
            }

            if (pEm->Routine_1 == ITEM_11)
            {
                Em31_ryudm(pEm);
            }
        }

        if (pEm->Routine_1 == ITEM_14)
        {
            Em31_spdm(pEm);
        }

        if (pEm->Routine_1 == ITEM_16 && !EF->Fire_c)
        {
            Em31_firedm(pEm);
            EF->Fire_c = 45;
        }

        if (!(EF->Etc_flg & EM31_ETC_LIFE_LOW_LATCH) && pEm->Life < 200)
        {
            EF->Dm_cnt = 50;
            EF->Etc_flg |= EM31_ETC_LIFE_LOW_LATCH;
        }

        if (EF->Etc_flg & EM31_ETC_FLINCHING) // flinch flag still set: restore the routine and run Em31_dm00
        {
            *(ULONG*)&pEm->Routine_0 = pEm->Tmp_routine;
            Em31_dm00(pEm, Kan, Seq);
            return;
        }

        if (!(EF->Etc_flg & EM31_ETC_SKIP_DM_ACCRUAL))
        {
            EF->Dm_cnt += Em31_Dm_cnt[pEm->Routine_1 - 1];

            if (!(EF->Etc_flg & EM31_ETC_DM_COUNTDOWN))
            {
                EF->Etc_flg |= EM31_ETC_DM_COUNTDOWN;
                EF->Dm_timer0 = 15;
            }
        }

        if (EF->Etc_flg & EM31_ETC_NO_FLINCH)
        {
            *(ULONG*)&pEm->Routine_0 = pEm->Tmp_routine;
            Em31_Move(pEm, Kan, Seq);
            return;
        }

        if (EF->Dm_cnt < 12)
        {
            *(ULONG*)&pEm->Routine_0 = pEm->Tmp_routine;
            Em31_Move(pEm, Kan, Seq);
            return;
        }
        EF->Dm_cnt = 0;
        EF->Dm_timer0 = 0;
        EF->Etc_flg &= ~EM31_ETC_DM_COUNTDOWN;
    }

    Em31_dm00(pEm, Kan, Seq);
}

static VOID Em31_firedm(ENEMY_WORK* pEm)
{
    PARTS_W* pP_ptr; // part pointer handed to Esp_call

    pP_ptr = pEm->pSin_parts_ptr;
    Esp_call(ESP_BIT(0x05, ESP_TYPE(4, 0), Rnd() * 4 + 0x3AF8), pEm->Cdir_y, &pP_ptr[2].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    Esp_call(ESP_BIT(0x05, ESP_TYPE(4, 0), Rnd() * 4 + 0x2770), pEm->Cdir_y, &pP_ptr[0].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    Esp_call(ESP_BIT(0x05, ESP_TYPE(4, 0), Rnd() * 4 + 0x1000), pEm->Cdir_y, &pP_ptr[5].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    Esp_call(ESP_BIT(0x05, ESP_TYPE(4, 0), Rnd() * 4 + 0x1FA0), pEm->Cdir_y, &pP_ptr[15].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    Esp_call(ESP_BIT(0x05, ESP_TYPE(4, 0), Rnd() * 4 + 0x17D0), pEm->Cdir_y, &pP_ptr[13].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    Esp_call(ESP_BIT(0x05, ESP_TYPE(4, 0), Rnd() * 4 + 0x1000), pEm->Cdir_y, &pP_ptr[10].Workm, 0);
    {
        PARTS_W* pP_ptr2; // carrier for a second part base pointer

        pP_ptr2 = pEm->pSin_parts_ptr;
        Esp_call(ESP_BIT(0x04, ESP_TYPE(7, 1), Rnd() * 4 + 0x17D0), pEm->Cdir_y, &pP_ptr2[3].Workm, 0);
    }
}

static VOID Em31_ryudm(ENEMY_WORK* pEm)
{
    PARTS_W* pP_ptr; // part pointer handed to Esp_call

    pP_ptr = pEm->pSin_parts_ptr;
    Esp_call(ESP_BIT(0x04, ESP_TYPE(7, 1), Rnd() * 4 + 0x17D0), pEm->Cdir_y, &pP_ptr[2].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    Esp_call(ESP_BIT(0x04, ESP_TYPE(7, 1), Rnd() * 4 + 0x1FA0), pEm->Cdir_y, &pP_ptr[0].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    Esp_call(ESP_BIT(0x04, ESP_TYPE(7, 1), Rnd() * 4 + 0x1000), pEm->Cdir_y, &pP_ptr[5].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    Esp_call(ESP_BIT(0x04, ESP_TYPE(7, 1), Rnd() * 4 + 0x1000), pEm->Cdir_y, &pP_ptr[15].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    Esp_call(ESP_BIT(0x04, ESP_TYPE(7, 1), Rnd() * 4 + 0x1000), pEm->Cdir_y, &pP_ptr[4].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    Esp_call(ESP_BIT(0x04, ESP_TYPE(7, 1), Rnd() * 4 + 0x1000), pEm->Cdir_y, &pP_ptr[10].Workm, 0);
}

static VOID Em31_bomdm(ENEMY_WORK* pEm)
{
    PARTS_W* pP_ptr; // part pointer handed to Esp_call

    pP_ptr = pEm->pSin_parts_ptr;
    Esp_call(ESP_BIT(0x05, ESP_TYPE(4, 0), Rnd() * 4 + 0x17D0), pEm->Cdir_y, &pP_ptr[2].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    Esp_call(ESP_BIT(0x05, ESP_TYPE(4, 0), Rnd() * 4 + 0x1BB8), pEm->Cdir_y, &pP_ptr[0].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    Esp_call(ESP_BIT(0x05, ESP_TYPE(4, 0), Rnd() * 4 + 0x1000), pEm->Cdir_y, &pP_ptr[15].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    Esp_call(ESP_BIT(0x05, ESP_TYPE(4, 0), Rnd() * 4 + 0x1000), pEm->Cdir_y, &pP_ptr[4].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    Esp_call(ESP_BIT(0x04, ESP_TYPE(7, 1), Rnd() * 4 + 0x1000), pEm->Cdir_y, &pP_ptr[2].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    Esp_call(ESP_BIT(0x04, ESP_TYPE(7, 1), Rnd() * 4 + 0x830), pEm->Cdir_y, &pP_ptr[0].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    Esp_call(ESP_BIT(0x04, ESP_TYPE(7, 1), Rnd() * 4 + 0x448), pEm->Cdir_y, &pP_ptr[15].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    Esp_call(ESP_BIT(0x04, ESP_TYPE(7, 1), Rnd() * 4 + 0x448), pEm->Cdir_y, &pP_ptr[4].Workm, 0);
}

static VOID Em31_dm_type17(ENEMY_WORK* pEm)
{
    PARTS_W* pP_ptr; // part pointer handed to Esp_call

    pP_ptr = pEm->pSin_parts_ptr;
    Esp_call(ESP_BIT(0x05, ESP_TYPE(4, 0), Rnd() * 4 + 0x3AF8), pEm->Cdir_y, &pP_ptr[2].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    Esp_call(ESP_BIT(0x05, ESP_TYPE(4, 0), Rnd() * 4 + 0x2770), pEm->Cdir_y, &pP_ptr[0].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    Esp_call(ESP_BIT(0x05, ESP_TYPE(4, 0), Rnd() * 4 + 0x1FA0), pEm->Cdir_y, &pP_ptr[1].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    Esp_call(ESP_BIT(0x05, ESP_TYPE(4, 0), Rnd() * 4 + 0x1FA0), pEm->Cdir_y, &pP_ptr[3].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    Esp_call(ESP_BIT(0x05, ESP_TYPE(4, 0), Rnd() * 4 + 0x1FA0), pEm->Cdir_y, &pP_ptr[5].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    Esp_call(ESP_BIT(0x05, ESP_TYPE(4, 0), Rnd() * 4 + 0x1FA0), pEm->Cdir_y, &pP_ptr[10].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    Esp_call(ESP_BIT(0x04, ESP_TYPE(7, 1), Rnd() * 4 + 0x17D0), pEm->Cdir_y, &pP_ptr[2].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    Esp_call(ESP_BIT(0x04, ESP_TYPE(7, 1), Rnd() * 4 + 0x17D0), pEm->Cdir_y, &pP_ptr[0].Workm, 0);
}

static VOID Em31_spdm(ENEMY_WORK* pEm)
{
    SVECTOR Sv; // randomised Esp_call offset
    PARTS_W* pP_ptr; // part pointer handed to Esp_call

    pP_ptr = pEm->pSin_parts_ptr;
    Sv.vx = 128 - Rnd();
    Sv.vy = -472 - Rnd();
    Sv.vz = 128 - Rnd();
    Esp_call(ESP_BIT(0x06, ESP_TYPE(0, 0), Rnd() * 8 + 0x17D0), pEm->Cdir_y, &pP_ptr[2].Workm, &Sv);
    pP_ptr = pEm->pSin_parts_ptr;
    Sv.vx = 128 - Rnd();
    Sv.vy = 128 - Rnd();
    Sv.vz = 128 - Rnd();
    Esp_call(ESP_BIT(0x06, ESP_TYPE(0, 0), Rnd() * 8 + 0x17D0), pEm->Cdir_y, &pP_ptr[2].Workm, &Sv);

    pP_ptr = pEm->pSin_parts_ptr;
    Sv.vx = 128 - Rnd();
    Sv.vy = 128 - Rnd();
    Sv.vz = 128 - Rnd();
    Esp_call(ESP_BIT(0x06, ESP_TYPE(0, 0), Rnd() * 8 + 0x1BB8), pEm->Cdir_y, &pP_ptr[0].Workm, &Sv);
    pP_ptr = pEm->pSin_parts_ptr;
    Sv.vx = 128 - Rnd();
    Sv.vy = 128 - Rnd();
    Sv.vz = 128 - Rnd();
    Esp_call(ESP_BIT(0x06, ESP_TYPE(0, 0), Rnd() * 8 + 0x1BB8), pEm->Cdir_y, &pP_ptr[1].Workm, &Sv);

    pP_ptr = pEm->pSin_parts_ptr;
    Sv.vx = 128 - Rnd();
    Sv.vy = 128 - Rnd();
    Sv.vz = 128 - Rnd();
    Esp_call(ESP_BIT(0x06, ESP_TYPE(0, 0), Rnd() * 8 + 0x13E8), pEm->Cdir_y, &pP_ptr[12].Workm, &Sv);
    pP_ptr = pEm->pSin_parts_ptr;
    Sv.vx = 128 - Rnd();
    Sv.vy = 128 - Rnd();
    Sv.vz = 128 - Rnd();
    Esp_call(ESP_BIT(0x06, ESP_TYPE(0, 0), Rnd() * 8 + 0x13E8), pEm->Cdir_y, &pP_ptr[13].Workm, &Sv);

    pP_ptr = pEm->pSin_parts_ptr;
    Sv.vx = 128 - Rnd();
    Sv.vy = 128 - Rnd();
    Sv.vz = 128 - Rnd();
    Esp_call(ESP_BIT(0x06, ESP_TYPE(0, 0), Rnd() * 8 + 0x13E8), pEm->Cdir_y, &pP_ptr[10].Workm, &Sv);

    pP_ptr = pEm->pSin_parts_ptr;
    Sv.vx = 128 - Rnd();
    Sv.vy = 128 - Rnd();
    Sv.vz = 128 - Rnd();
    Esp_call(ESP_BIT(0x06, ESP_TYPE(0, 0), Rnd() * 8 + 0x13E8), pEm->Cdir_y, &pP_ptr[4].Workm, &Sv);

    pP_ptr = pEm->pSin_parts_ptr;
    Sv.vx = 128 - Rnd();
    Sv.vy = 128 - Rnd();
    Sv.vz = 128 - Rnd();
    Esp_call(ESP_BIT(0x06, ESP_TYPE(0, 0), Rnd() * 8 + 0x13E8), pEm->Cdir_y, &pP_ptr[16].Workm, &Sv);

    pP_ptr = pEm->pSin_parts_ptr + 1;
    Esp_call(ESP_BIT(0x04, ESP_TYPE(7, 1), Rnd() * 4 + 0x1000), pEm->Cdir_y, &pP_ptr->Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr + 12;
    Esp_call(ESP_BIT(0x04, ESP_TYPE(7, 1), Rnd() * 4 + 0x1000), pEm->Cdir_y, &pP_ptr->Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr + 4;
    Esp_call(ESP_BIT(0x04, ESP_TYPE(7, 1), Rnd() * 4 + 0x1000), pEm->Cdir_y, &pP_ptr->Workm, 0);
}

static VOID Em31_mgdm(ENEMY_WORK* pEm)
{
    SVECTOR Sv0; // Esp_call spawn position, rebuilt per emitter
    SVECTOR Sv1; // spray start offset, rotated by the spray direction
    SVECTOR Sv2; // per-step spacing along the spray line
    MATRIX M; // rotation matrix for the spray direction
    SHORT Dir; // spray direction (EF->Mg_dir)
    PARTS_W* pP_ptr; // part 2, which gives the spray height

    switch (EF->Mg_rout0)
    {
    case 0:
        break;

    case 1:
        EF->Mg_rout0 = 2;
        EF->Mg_timer0 = 0;
        EF->Mg_dir = Direction_ck(pEm->Pos_x, pEm->Pos_z, G.Player.Pos_x, G.Player.Pos_z);

    case 2:
        Sv0.vx = 0;
        Dir = Sv0.vy = EF->Mg_dir;
        Sv0.vz = 0;
        RotMatrix(&Sv0, &M);

        Sv0.vx = -(*(SCHAR*)&EF->Mg_timer0 * 100);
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

        pP_ptr = pEm->pSin_parts_ptr + 2;
        Sv0.vx = Sv1.vx + pEm->Pos_x;
        Sv0.vy = Sv1.vy + pP_ptr->Workm.t[1];
        Sv0.vz = Sv1.vz + pEm->Pos_z;
        Esp_call(ESP_BIT(0x00, ESP_TYPE(1, 0), 0x65C - (SCHAR)EF->Mg_timer0 * 36 - Rnd()), Dir, &GsIDMATRIX, &Sv0);

        EF->Mg_timer0++;
        Sv0.vx = Sv1.vx + pEm->Pos_x + Sv2.vx + 0x80 - Rnd();
        Sv0.vz = Sv1.vz + pEm->Pos_z + Sv2.vz + 0x80 - Rnd();
        Esp_call(ESP_BIT(0x00, ESP_TYPE(1 - (Rnd() & 1), 0), 0x65C - (SCHAR)EF->Mg_timer0 * 36 - Rnd()), Dir, &GsIDMATRIX, &Sv0);

        if ((SCHAR)EF->Mg_timer0 == 1)
        {
            Esp_call(ESP_BIT(0x00, ESP_TYPE(2, 0), 0x17D0), Dir + 0x800, &GsIDMATRIX, &Sv0);
            Esp_call(ESP_BIT(0x00, ESP_TYPE(2, 0), 0xC18), Dir + 0x800, &GsIDMATRIX, &Sv0);
        }

        EF->Mg_timer0++;
        Sv0.vx = Sv1.vx + pEm->Pos_x + (Sv2.vx << 1);
        Sv0.vz = Sv1.vz + pEm->Pos_z + (Sv2.vz << 1);
        Esp_call(ESP_BIT(0x00, ESP_TYPE(1, 0), 0x65C - (SCHAR)EF->Mg_timer0 * 36 - Rnd()), Dir, &GsIDMATRIX, &Sv0);

        EF->Mg_timer0++;
        Sv0.vx = Sv1.vx + pEm->Pos_x + Sv2.vx * 3 + 0x80 - Rnd();
        Sv0.vz = Sv1.vz + pEm->Pos_z + Sv2.vz * 3 + 0x80 - Rnd();
        Esp_call(ESP_BIT(0x00, ESP_TYPE(1 - (Rnd() & 1), 0), 0x65C - (SCHAR)EF->Mg_timer0 * 36 - Rnd()), Dir, &GsIDMATRIX, &Sv0);

        EF->Mg_timer0++;
        Sv0.vx = Sv1.vx + pEm->Pos_x + (Sv2.vx << 2);
        Sv0.vz = Sv1.vz + pEm->Pos_z + (Sv2.vz << 2);
        Esp_call(ESP_BIT(0x00, ESP_TYPE(1, 0), 0x65C - (SCHAR)EF->Mg_timer0 * 36 - Rnd()), Dir, &GsIDMATRIX, &Sv0);

        EF->Mg_timer0++;
        Sv0.vx = Sv1.vx + pEm->Pos_x + Sv2.vx * 5 + 0x80 - Rnd();
        Sv0.vz = Sv1.vz + pEm->Pos_z + Sv2.vz * 5 + 0x80 - Rnd();
        Esp_call(ESP_BIT(0x00, ESP_TYPE(1 - (Rnd() & 1), 0), 0x65C - (SCHAR)EF->Mg_timer0 * 36 - Rnd()), Dir, &GsIDMATRIX, &Sv0);

        EF->Mg_timer0++;
        Sv0.vx = Sv1.vx + pEm->Pos_x + Sv2.vx * 6;
        Sv0.vz = Sv1.vz + pEm->Pos_z + Sv2.vz * 6;
        Esp_call(ESP_BIT(0x00, ESP_TYPE(1, 0), 0x65C - (SCHAR)EF->Mg_timer0 * 36 - Rnd()), Dir, &GsIDMATRIX, &Sv0);

        EF->Mg_timer0++;
        Sv0.vx = Sv1.vx + pEm->Pos_x + Sv2.vx * 7 + 0x80 - Rnd();
        Sv0.vz = Sv1.vz + pEm->Pos_z + Sv2.vz * 7 + 0x80 - Rnd();
        Esp_call(ESP_BIT(0x00, ESP_TYPE(1 - (Rnd() & 1), 0), 0x65C - (SCHAR)EF->Mg_timer0 * 30 - Rnd()), Dir, &GsIDMATRIX, &Sv0);

        if ((*(SCHAR*)&EF->Mg_timer0)++ >= 17)
        {
            EF->Mg_rout0 = 0;
        }
    }
}

static VOID Em31_dm00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case 0:
        SET_MOVE(pEm, 4 - Cdir_ck(pEm, &G.Player), 0, 3);
        pEm->Routine_2 = 1;
        Snd_se_enem(9, pEm);

        EF->ikaku_num++;
        EF->Etc_flg |= EM31_ETC_FLINCHING;

    case 1:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x400)))
        {
            *(LONG*)&pEm->Routine_0 = 0x101;
            pEm->Damage_cnt &= 0x7F;
        }
        Add_speedXZ(pEm, 0);

        if (pEm->Move_cnt == 15)
        {
            if (pEm->Routine_1 == ITEM_14)
            {
                Em31_spdm(pEm);
            }

            *(LONG*)&pEm->Routine_0 = 0x101;
            pEm->Damage_cnt &= 0x7F;
            EF->Etc_flg &= ~EM31_ETC_FLINCHING;
        }
    }
}

static VOID Em31_dm01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
}

static VOID Em31_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    SVECTOR Sv; // unused; kept to reserve this stack slot
    MATRIX M; // unused; kept to reserve this stack slot

    Em31_die00(pEm, Kan, Seq);
}

static VOID Em31_die00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    SVECTOR Sv0; // unused; kept to reserve this stack slot
    SVECTOR Sv1; // unused; kept to reserve this stack slot
    MATRIX M; // rotation matrix for the blood direction
    UCHAR Ck; // direction from the enemy to the player; UCHAR keeps only the low 8 bits of the 12-bit angle
    KAGE_WORK* pKage; // local alias for the shadow work of this enemy (pKage_work)
    SVECTOR Sv; // blood spawn position and Esp_call offset
    PARTS_W* pP_ptr; // part emitting effects

    pKage = (KAGE_WORK*)pEm->pKage_work;

    switch (pEm->Routine_2)
    {
    case 0:
        pP_ptr = pEm->pSin_parts_ptr + 1;
        Ck = Direction_ck(pEm->Pos_x, pEm->Pos_z, G.Player.Pos_x, G.Player.Pos_z);

        Sv.vx = 0;
        Sv.vy = Ck;
        Sv.vz = 0;
        RotMatrix(&Sv, &M);
        Sv.vx = 100;
        Sv.vy = 0;
        if (!(pEm->Damage_no % 3))
        {
            Sv.vx = 100;
            Sv.vy = 700;
        }
        ApplyMatrixSV(&M, &Sv, &Sv);
        Sv.vx += pP_ptr->Workm.t[0];
        Sv.vy += pP_ptr->Workm.t[1];
        Sv.vz += pP_ptr->Workm.t[2];

        if (pEm->Routine_1 != ITEM_16)
        {
            Esp_call(ESP_BIT(0x00, ESP_TYPE(1, 0), Rnd() * 8 + 0x17D0), Ck, &GsIDMATRIX, &Sv);
            Sv.vy += 0x40 - (Rnd() & 0x3F);
            Esp_call(ESP_BIT(0x00, ESP_TYPE(0, 0), Rnd() * 8 + 0x17D0), Ck, &GsIDMATRIX, &Sv);
        }

        if (pEm->Routine_1 == ITEM_05 || pEm->Routine_1 == ITEM_06)
        {
            EF->Mg_rout0 = 1;
        }

        if (pEm->Damage_no < 3)
        {
            if (pEm->Routine_1 == ITEM_09)
            {
                Em31_bomdm(pEm);
            }

            if (pEm->Routine_1 == ITEM_17)
            {
                Em31_dm_type17(pEm);
            }

            if (pEm->Routine_1 == ITEM_10)
            {
                Em31_firedm(pEm);
            }

            if (pEm->Routine_1 == ITEM_11)
            {
                Em31_ryudm(pEm);
            }
        }

        if (pEm->Routine_1 == ITEM_14)
        {
            Em31_spdm(pEm);
        }

        if (pEm->Routine_1 == ITEM_16)
        {
            Em31_firedm(pEm);
        }

        if (!(EF->Etc_flg & EM31_ETC_CORE_EXPOSED))
        {
            pEm->Life = 10;
            *(ULONG*)&pEm->Routine_0 = pEm->Tmp_routine;
            return;
        }

        SET_MOVE(pEm, 10, 0, 3);
        pEm->Routine_2 = 1;
        pEm->Damage_cnt |= 0x80;

        EF->Etc_flg |= EM31_ETC_SKIP_DM_ACCRUAL | EM31_ETC_DEATH_SET;

        EF->Me_r_0 = 2;
        EF->Me_r_1 = 0;

        Em_dead_flg_on(pEm);
        pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW;

    case 1:
        if (pEm->Move_cnt < 15)
        {
            pP_ptr = pEm->pSin_parts_ptr + 3;
            Sv.vx = 0x40 - (Rnd() >> 1);
            Sv.vy = 0;
            Sv.vz = 0x40 - (Rnd() >> 1);
            Esp_call(ESP_BIT(0x00, ESP_TYPE(Rnd() & 1, 0), 0xC00), Rnd() << 4, &pP_ptr->Workm, &Sv);
        }

        if (pEm->Move_cnt >= 81 && pEm->Move_cnt < 109)
        {
            if (pEm->Move_cnt == 81)
            {
                Snd_se_enem(9, pEm);
            }

            pP_ptr = pEm->pSin_parts_ptr + 3;
            Sv.vx = 0x40 - (Rnd() >> 1);
            Sv.vy = -200;
            Sv.vz = 0x40 - (Rnd() >> 1);
            Esp_call(ESP_BIT(0x00, ESP_TYPE(Rnd() & 1, 0), 0xC00), Rnd() << 4, &pP_ptr->Workm, &Sv);

            pP_ptr = pEm->pSin_parts_ptr + 2;
            Sv.vx = 0x100 - Rnd() * 2;
            Sv.vy = 0xD4 - Rnd() * 4;
            Sv.vz = 0x100 - Rnd() * 2;
            Esp_call(ESP_BIT(0x00, ESP_TYPE(Rnd() & 1, 0), 0x17B8), Rnd() << 4, &pP_ptr->Workm, &Sv);
        }

        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x400)))
        {
            pEm->Routine_2 = 2;
            EF->Etc_flg &= ~EM31_ETC_BREATHING;
            pEm->Be_flg |= EM_BE_DYING;

            EF->Me_r_0 = 0;
            EF->Me_r_1 = 0;

            pEm->Timer0 = 210;
        }

        Add_speedXZ(pEm, 0);
        break;

    case 2:
        if (pKage->Prim[0].r0 != 0x10)
        {
            pKage->Prim[0].r0--;
            pKage->Prim[1].r0--;
        }
        if (*(ULONG*)&pKage->Prim[1].r0 & 1)
        {
            *(ULONG*)&pKage->Prim[0].r0 += 0x10100;
            *(ULONG*)&pKage->Prim[1].r0 += 0x10100;
        }

        if (pEm->Timer0)
        {
            pKage->Half_x += 5;
            pKage->Half_z += 5;
            pEm->Timer0--;
        }
    }
}

static VOID Em31_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Em31_sce[pEm->Routine_1](pEm, Kan, Seq);
}

static VOID Em31_sce00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
}

static VOID Em31_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
}

VOID EM_PLDAMEGE(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Pldamage_Em31_tbl[pEm->Routine_1](pEm, Kan, Seq);
}

static VOID Em31_pldm00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case 0:
        SET_MOVE(pEm, 0, 0, 3);

        pEm->Routine_2 = 1;

        G.Status_flg |= STAT_PL_BUSY;

        pEm->Neck_flg = NECK_FLG_DISABLE;
        Snd_se_stad(SOUND_CORE_PL0, &pEm->Pos_x);

    case 1:
        pEm->Move_cnt = 0;
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x400));
        Goto00(pEm, G.pEnemy[2]->Pos_x, G.pEnemy[2]->Pos_z, 0x100);
    }
}

VOID EM_PLDIE(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Pldie_Em31_tbl[pEm->Routine_1](pEm, Kan, Seq);
}

static VOID Em31_pldie00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    PARTS_W* pP_ptr; // part pointer handed to Esp_call
    SVECTOR Sv0; // Esp_call offset

    switch (pEm->Routine_2)
    {
    case 0:
        SET_MOVE(pEm, 0, 0, 7);

        G.Status_flg |= STAT_PL_BUSY;
        pEm->Damage_cnt |= 0x80;
        pEm->Neck_flg = NECK_FLG_DISABLE;

        pEm->Routine_2 = 1;
        Pad_vib_set0(0x1E, 0);
        Pad_vib_set1(0xF, 0x78, 0xF);

    case 1:
        if (pEm->Move_cnt == 10)
        {
            Snd_se_stad(SOUND_CORE_PL3, &pEm->Pos_x);

            pP_ptr = pEm->pSin_parts_ptr + 8;
            pP_ptr->Be_flg |= 0x80;
            *(LONG*)&pP_ptr->Free[0] = 0x30;
            *(LONG*)&pP_ptr->Free[2] = 0x101030;

            pP_ptr = pEm->pSin_parts_ptr;
            pP_ptr->Be_flg |= 0x80;
            *(LONG*)&pP_ptr->Free[0] = 0x60;
            *(LONG*)&pP_ptr->Free[2] = 0x101030;
            Pad_vib_set1(0xA, 0xFA, 0);
            Pad_vib_fade_set(0x1E, 0xFA, 0x6E, 0xA);
            Pad_vib_set1(0x28, 0x6E, 0x28);
            Pad_vib_set0(8, 0xA);
            Pad_vib_set0(3, 0x14);
            Pad_vib_set0(2, 0x19);
            Pad_vib_set0(3, 0x1E);
            Pad_vib_set0(3, 0x23);
            Pad_vib_set0(5, 0x28);
            Pad_vib_set0(3, 0x37);
            Pad_vib_set0(3, 0x46);
        }

        G.Player.Cdir_y += 0x800;
        Null_pos_set(pEm, Kan, Seq, JOINT_FWD);
        G.Player.Cdir_y -= 0x800;
        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x200));

        if (pEm->Move_cnt >= 7 && !(pEm->Move_cnt & 3))
        {
            pP_ptr = pEm->pSin_parts_ptr;
            Sv0.vx = 200;
            Sv0.vy = 0x148 - Rnd();
            Sv0.vz = 0x100 - Rnd() * 2;
            Esp_call(ESP_BIT(0x00, ESP_TYPE(0, 0), Rnd() * 4 + 0x1000), pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
        }

        if (pEm->Move_cnt == 89 || pEm->Move_cnt == 98)
        {
            Snd_se_walk(2, 0, pEm);

            pP_ptr = pEm->pSin_parts_ptr;
            Sv0.vx = 0x80 - Rnd();
            Sv0.vy = 0x148 - Rnd();
            Sv0.vz = 0x80 - Rnd();
            Esp_call(ESP_BIT(0x00, ESP_TYPE(0, 0), Rnd() * 4 + 0x1000), Rnd() << 4, &pP_ptr->Workm, &Sv0);

            Sv0.vx = 0x80 - Rnd();
            Sv0.vy = 0x148 - Rnd();
            Sv0.vz = 0x80 - Rnd();
            Esp_call(ESP_BIT(0x00, ESP_TYPE(1, 0), Rnd() * 4 + 0x1000), Rnd() << 4, &pP_ptr->Workm, &Sv0);
            Pad_vib_set0(3, 0);
            Pad_vib_set1(6, 0xFA, 0);
            if (pEm->Move_cnt == 98)
            {
                Pad_vib_fade_set(0x3C, 0xFA, 0, 6);
            }
        }

        break;

    case 2:
        pEm->Timer0 = 30;
        pEm->Routine_2 = 3;

    case 3:
        if ((USHORT)pEm->Timer0-- <= 0) // unsigned test of the old value
        {
            pEm->Routine_2 = 4;
        }

    case 4:
        break;
    }
}

static VOID Em31_core_me_mv(ENEMY_WORK* pEm, PARTS_W* pP_ptr)
{
    UCHAR Me3[3] = { 2, 46, 54 }; // count, then the eye GT3 polygon indices for Texture_Move_GT3

    // count, then the eye GT4 polygon indices for Texture_Move_GT4
    UCHAR Me4[15] =
    {
        14,   // 0 //
        23,   // 1 //
        26,   // 2 //
        28,   // 3 //
        29,   // 4 //
        30,   // 5 //
        31,   // 6 //
        32,   // 7 //
        41,   // 8 //
        42,   // 9 //
        43,   // 10 //
        44,   // 11 //
        45,   // 12 //
        46,   // 13 //
        48    // 14 //
    };
    register SHORT Tmp_t; // previous vertical eye acceleration, later the previous vertical angle
    register SHORT Tmp_y; // previous horizontal acceleration, later the previous angle, then the horizontal UV offset
    SHORT Dt; // vertical eye movement this frame (vertical UV offset)

    Tmp_t = Em31_me_tate_a;
    Tmp_y = Em31_me_yoko_a;
    if ((SCHAR)Em31_me_tate_d < (SCHAR)Em31_me_tate)
    {
        Em31_me_tate_a = -1;
    }

    if ((SCHAR)Em31_me_tate < (SCHAR)Em31_me_tate_d)
    {
        Em31_me_tate_a = 1;
    }

    if ((SCHAR)Em31_me_yoko > (SCHAR)Em31_me_yoko_d)
    {
        Em31_me_yoko_a = -1;
    }

    if ((SCHAR)Em31_me_yoko < (SCHAR)Em31_me_yoko_d)
    {
        Em31_me_yoko_a = 1;
    }

    if (-Em31_me_tate_a == Tmp_t)
    {
        Em31_me_tate_mv = Em31_me_tate_mv * 2 / 3;
    }

    if (-Em31_me_yoko_a == Tmp_y)
    {
        Em31_me_yoko_mv = Em31_me_yoko_mv * 2 / 3;
    }

    if ((SCHAR)Em31_me_tate == (SCHAR)Em31_me_tate_d && __builtin_abs(Em31_me_tate_mv) < 3)
    {
        Em31_me_tate = Em31_me_tate_d;
        Em31_me_tate_a = 0;
        Em31_me_tate_mv = 0;
    }
    if ((SCHAR)Em31_me_yoko == (SCHAR)Em31_me_yoko_d && __builtin_abs(Em31_me_yoko_mv) < 3)
    {
        Em31_me_yoko = Em31_me_yoko_d;
        Em31_me_yoko_a = 0;
        Em31_me_yoko_mv = 0;
    }

    Em31_me_tate_mv += Em31_me_tate_a;
    Em31_me_yoko_mv += Em31_me_yoko_a;

    Tmp_t = (SCHAR)Em31_me_tate;
    Tmp_y = (SCHAR)Em31_me_yoko;

    Em31_me_tate += Em31_me_tate_mv;
    Em31_me_yoko += Em31_me_yoko_mv;

    if ((SCHAR)Em31_me_tate > 20)
    {
        Em31_me_tate = 20;
    }

    if ((SCHAR)Em31_me_tate < -17)
    {
        // code generation: -17 is stored through a signed char temporary, not a
        // plain assignment, to keep the intended encoding of the constant.
        SCHAR _t17 = -17;    // clamp value as a signed byte
        Em31_me_tate = _t17;
    }

    if ((SCHAR)Em31_me_yoko > 20)
    {
        Em31_me_yoko = 20;
    }

    if ((SCHAR)Em31_me_yoko < -17)
    {
        *(SCHAR*)&Em31_me_yoko = -17;
    }

    Dt = (SCHAR)Em31_me_tate - Tmp_t;
    Tmp_y = (SCHAR)Em31_me_yoko - Tmp_y;

    Texture_Move_GT3(&pP_ptr->Attribute, pEm->Tpage + 2, (Dt << 16) | (USHORT)Tmp_y, pEm->Clut + 0x1E2, Me3);

    Texture_Move_GT4(&pP_ptr->Attribute, pEm->Tpage + 2, (Dt << 16) | (USHORT)Tmp_y, pEm->Clut + 0x1E2, Me4);
}

static VOID Em31_core_me_sa(ENEMY_WORK* pEm, PARTS_W* pP_ptr)
{
    Em31_core_me_sa_tbl[EF->Me_r_0](pEm, pP_ptr);
}

static VOID Em31_core_mv00(ENEMY_WORK* pEm, PARTS_W* pP_ptr)
{
}

static VOID Em31_core_mv01(ENEMY_WORK* pEm, PARTS_W* pP_ptr)
{
    switch (EF->Me_r_1)
    {
    case 0:
        ((SHORT*)pP_ptr->pSa_dat_head)[6] += 0x400;
        if (((SHORT*)pP_ptr->pSa_dat_head)[6] > 0x1000)
        {
            ((SHORT*)pP_ptr->pSa_dat_head)[6] = 0x1000;
            EF->Me_r_1 = 1;
            EF->Me_timer0 = 0;

            Em31_me_yoko_d = 14 - Rnd() % 28;
            Em31_me_tate_d = 14 - Rnd() % 28;
        }

        break;

    case 1:
        ((SHORT*)pP_ptr->pSa_dat_head)[6] -= EF->Me_timer0;
        EF->Me_timer0 += 100;
        if (((SHORT*)pP_ptr->pSa_dat_head)[6] < 0)
        {
            ((SHORT*)pP_ptr->pSa_dat_head)[6] = 0;
            EF->Me_r_0 = 0;
            EF->Me_r_1 = 0;

            Em31_me_yoko_d = 0;
            Em31_me_tate_d = 0;
        }
    }

    Sa_parts_allmv(pEm, pP_ptr);
}

static VOID Em31_core_mv02(ENEMY_WORK* pEm, PARTS_W* pP_ptr)
{
    register ULONG Me_t; // previous Me_timer1 value (post-decrement test)

    switch (EF->Me_r_1)
    {
    case 0:
        ((SHORT*)pP_ptr->pSa_dat_head)[6] += 0x400;
        if (((SHORT*)pP_ptr->pSa_dat_head)[6] > 0xC00)
        {
            ((SHORT*)pP_ptr->pSa_dat_head)[6] = 0xC00;
            EF->Me_r_1 = 1;
            EF->Me_timer0 = 0;
            EF->Me_timer1 = 3;
        }
        break;

    case 1:
        ((SHORT*)pP_ptr->pSa_dat_head)[6] -= 500;
        EF->Me_timer0 += 100;
        Me_t = EF->Me_timer1;
        EF->Me_timer1 = Me_t - 1;
        if (!Me_t)
        {
            EF->Me_timer1 = 3;

            EF->Me_r_1 = 2;
        }
        break;

    case 2:
        ((SHORT*)pP_ptr->pSa_dat_head)[6] += 500;
        EF->Me_timer0 -= 100;
        Me_t = EF->Me_timer1;
        EF->Me_timer1 = Me_t - 1;
        if (!Me_t)
        {
            EF->Me_timer1 = 3;
            EF->Me_r_1 = 1;
        }
    }

    Em31_me_yoko_d = 14 - Rnd() % 28;
    Em31_me_tate_d = 14 - Rnd() % 28;

    Sa_parts_allmv(pEm, pP_ptr);
}

static VOID Em31_hand(ENEMY_WORK* pEm, MATRIX* pM)
{
    PARTS_W* pP_ptr; // walking part pointer for the CompM chain

    pP_ptr = pEm->pSin_parts_ptr;
    RotMatrix((SVECTOR*)&pEm->Cdir_x, (MATRIX*)pEm->M);
    CompM((MATRIX*)pEm->M, (MATRIX*)pP_ptr->M, pM);
    CompM(pM, (MATRIX*)pP_ptr[1].M, pM);
    CompM(pM, (MATRIX*)pP_ptr[2].M, pM);
    CompM(pM, (MATRIX*)pP_ptr[4].M, pM);
    CompM(pM, (MATRIX*)pP_ptr[5].M, pM);
    CompM(pM, (MATRIX*)pP_ptr[6].M, pM);
}

static VOID Em31_hand_left(ENEMY_WORK* pEm, MATRIX* pM)
{
    PARTS_W* pP_ptr; // walking part pointer for the CompM chain

    pP_ptr = pEm->pSin_parts_ptr;
    RotMatrix((SVECTOR*)&pEm->Cdir_x, (MATRIX*)pEm->M);
    CompM((MATRIX*)pEm->M, (MATRIX*)pP_ptr->M, pM);
    CompM(pM, (MATRIX*)pP_ptr[1].M, pM);
    CompM(pM, (MATRIX*)pP_ptr[2].M, pM);

    CompM(pM, (MATRIX*)pP_ptr[9].M, pM);
    CompM(pM, (MATRIX*)pP_ptr[10].M, pM);
    CompM(pM, (MATRIX*)pP_ptr[11].M, pM);
}

// Trailing read-only bytes that follow the template data in the overlay image; never referenced.
#ifdef LOCALE_JA_JP
#ifdef DISC2
#ifdef OVL_34
const UCHAR Em31_pad_34 = 0x80;
#else
const UCHAR Em31_pad_00 = 0x00;
#endif
#else
#ifdef OVL_34
const UCHAR Em31_pad_34 = 0xBF;
#else
const UCHAR Em31_pad_00 = 0x3C;
#endif
#endif
#else
#ifdef DISC2
#ifdef OVL_34
const UCHAR Em31_pad_34 = 0xFB;
#endif
#else
#ifdef OVL_34
const UCHAR Em31_pad_34 = 0x74;
#else
const UCHAR Em31_pad_00 = 0xC1;
#endif
#endif
#endif
