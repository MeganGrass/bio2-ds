/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\EM30.C
 */
// declarations the matching build needs from the headers below (see the *_TU_* blocks in them)
#define EM_SUB_TU_RND_ALT_DECL
#define EM_SUB_TU_CDIR_CK_ALT_DECL
#include "EM30.H"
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

// Em30 work variables kept in the enemy's generic Free[] area
#define EF    ((EM30_FREE*)ENEMY_FREE(pEm))
// view of a part's PARTS_W Free[] area; not used in this file
#define PF    ((EM30_PARTS_FREE*)pP_ptr->Free)

// ---- data ----
// the Em23, Em2a and Em2b life values below, in both sets, are not read in EM30.C
static USHORT Em23_life = 0x12C;         // Em23 life, normal difficulty
static USHORT Em23_life_easy = 0x12C;    // Em23 life, easy difficulty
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
};    // Em2a life table, normal difficulty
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
};    // Em2a life table, easy difficulty
static USHORT Em2b_life = 0xFA;         // Em2b life, normal difficulty
static USHORT Em2b_life_easy = 0xC8;    // Em2b life, easy difficulty
// second life set
static USHORT Em23_life_flg40 = 0xF0;
static USHORT Em23_life_easy_flg40 = 0xF0;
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
static USHORT Em2b_life_flg40 = 0xFA;
static USHORT Em2b_life_easy_flg40 = 0xC8;
static CODE_PTR Em30_routine_0[8] =
{
    &Em30_Init,        // 0 //
    &Em30_Move,        // 1 //
    &Em30_Damage,      // 2 //
    &Em30_Die,         // 3 //
    &Em30_Scenario,    // 4 //
    0,                 // 5 //
    0,                 // 6 //
    &Em30_Dead         // 7 //
};
// flee points (x, z) for rooms other than Room_no 3
static SHORT Em30_dest[2][2] =
{
    { -8800, -8000 },    // 0 //
    { -8800, 1200 }      // 1 //
};
// flee points (x, z) for Room_no 3
static SHORT Em30_dest303[5][2] =
{
    { -25000, -25400 },    // 0 //
    { -12200, -25300 },    // 1 //
    { -17800, -19700 },    // 2 //
    { -23600, -14500 },    // 3 //
    { -12300, -14500 }     // 4 //
};
// flee exit rectangles for Hani_ck (x, z, width, depth): Em30_hani for other rooms,
// Em30_hani303 for Room_no 3
static SHORT Em30_hani[2][4] =
{
    { -12000, -17000, 6200, 19400 },    // 0 //
    { -18100, -1400, 5200, 6300 }       // 1 //
};
static SHORT Em30_hani303[5][4] =
{
    { -25500, -26500, 4100, 2700 },    // 0 //
    { -14100, -26600, 3000, 2500 },    // 1 //
    { -19200, -21400, 2700, 3800 },    // 2 //
    { -25300, -15600, 3900, 2400 },    // 3 //
    { -14500, -15600, 3400, 2700 }     // 4 //
};
// eye gaze, tate = vertical, yoko = horizontal: position, speed (_mv), acceleration (_a)
// and destination (_d)
static SCHAR Em30_me_tate = 0;
static SCHAR Em30_me_yoko = 0;
static SHORT Em30_me_tate_mv = 0;
static SHORT Em30_me_yoko_mv = 0;
static SHORT Em30_me_tate_a = 0;
static SHORT Em30_me_yoko_a = 0;
static SCHAR Em30_me_tate_d = 0;
static SCHAR Em30_me_yoko_d = 0;
static CODE_PTR Em30_Move_type[6] =
{
    &Em30_Move_type00,    // 0 //
    &Em30_Move_type00,    // 1 //
    &Em30_Move_type00,    // 2 //
    &Em30_Move_type00,    // 3 //
    &Em30_Move_type00,    // 4 //
    &Em30_Move_type05     // 5 //
};
static CODE_PTR Em30_mv_br_type00[14] =
{
    &Em30_mv00_br,    // 0 //
    &Em30_mv01_br,    // 1 //
    &Em30_mv02_br,    // 2 //
    &Em30_mv03_br,    // 3 //
    &Em30_mv04_br,    // 4 //
    &Em30_mv05_br,    // 5 //
    &Em30_mv06_br,    // 6 //
    &Em30_mv02_br,    // 7 //
    &Em30_mv07_br,    // 8 //
    &Em30_mv08_br,    // 9 //
    &Em30_mv09_br,    // 10 //
    &Em30_mv0a_br,    // 11 //
    &Em30_mv0b_br,    // 12 //
    &Em30_mv0c_br     // 13 //
};
static CODE_PTR Em30_mv_type00[14] =
{
    &Em30_mv00,    // 0 //
    &Em30_mv01,    // 1 //
    &Em30_mv02,    // 2 //
    &Em30_mv03,    // 3 //
    &Em30_mv04,    // 4 //
    &Em30_mv05,    // 5 //
    &Em30_mv06,    // 6 //
    &Em30_mv02,    // 7 //
    &Em30_mv07,    // 8 //
    &Em30_mv08,    // 9 //
    &Em30_mv09,    // 10 //
    &Em30_mv0a,    // 11 //
    &Em30_mv0b,    // 12 //
    &Em30_mv0c     // 13 //
};
static CODE_PTR Em30_mv_br_type01[] = { };    // empty
static CODE_PTR Em30_mv_type01[] = { };       // empty
// heading to turn to inside each flee exit rectangle: Em30_dir for Em30_hani,
// Em30_dir303 for Em30_hani303
static SHORT Em30_dir[2] =
{
    0, 0
};
static SHORT Em30_dir303[5] =
{
    3072,   // 0 //
    3072,   // 1 //
    0,      // 2 //
    1024,   // 3 //
    1024    // 4 //
};
// breathing curve (signed values), indexed by Iki_timer
static CHAR Em30_iki[64] =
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
// mouth sequences for Em30_kuchi_mv: (shape, hold time) pairs, ended by shape 0xFF
static UCHAR Em30_kuchi_mv09[12] =
{
    0,      // 0 //
    5,      // 1 //
    1,      // 2 //
    4,      // 3 //
    2,      // 4 //
    0x28,   // 5 //
    1,      // 6 //
    4,      // 7 //
    0,      // 8 //
    2,      // 9 //
    0xFF,   // 10 //
    0       // 11 //
};
static UCHAR Em30_kuchi_mv09_01[12] =
{
    0,      // 0 //
    5,      // 1 //
    1,      // 2 //
    4,      // 3 //
    2,      // 4 //
    0x40,   // 5 //
    1,      // 6 //
    4,      // 7 //
    0,      // 8 //
    2,      // 9 //
    0xFF,   // 10 //
    0       // 11 //
};
static CODE_PTR Em30_san_tbl[3] =
{
    &Em30_san_mv00,   // 0 //
    &Em30_san_mv01,   // 1 //
    &Em30_san_mv02    // 2 //
};
static CODE_PTR Em30_dm[][9] = { };    // empty
// flinch points added to Dm_cnt, indexed by damage type (Routine_1) - 1
static UCHAR Em30_Dm_cnt[18] =
{
    1,      // 0 //
    4,      // 1 //
    4,      // 2 //
    4,      // 3 //
    0xA,    // 4 //
    0x14,   // 5 //
    6,      // 6 //
    7,      // 7 //
    0xA,    // 8 //
    0xA,    // 9 //
    0x14,   // 10 //
    6,      // 11 //
    4,      // 12 //
    0x14,   // 13 //
    1,      // 14 //
    0,      // 15 //
    0x14,   // 16 //
    2       // 17 //
};
static CODE_PTR Em30_die[][9] = { };    // empty
static CODE_PTR Em30_sce[] = { };       // empty
static CODE_PTR Pldamage_Em30_tbl[2] =
{
    &Em30_pldm00, &Em30_pldm00
};
static CODE_PTR Pldie_Em30_tbl[1] =
{
    &Em30_pldie00    // 0 //
};
static CODE_PTR Em30_core_me_sa_tbl[3] =
{
    &Em30_core_mv00,   // 0 //
    &Em30_core_mv01,   // 1 //
    &Em30_core_mv02    // 2 //
};

VOID EM_MAIN(ENEMY_WORK* pEm)
{
    SHORT Dir;    // yaw offset of the head turn toward the player (from Rot_neck_em_n)
    SVECTOR Sv;    // unused; kept to reserve this stack slot
    VECTOR Dv;    // movement target: the player, or the flee point while EM30_EF_NIGE is set
    PARTS_W* pP_ptr;    // head parts (index 3), turned toward the player

    Dv = *(VECTOR*)&G.Player.Pos_x;

    if (EF->Etc_flg & EM30_EF_NIGE)
    {
        if (G.SaveData.Room_no != 3)
        {
            Dv.vx = Em30_dest[EF->Nige & 0xF][0];
            Dv.vz = Em30_dest[EF->Nige & 0xF][1];
        }
        else
        {
            Dv.vx = Em30_dest303[EF->Nige & 0xF][0];
            Dv.vz = Em30_dest303[EF->Nige & 0xF][1];
        }
    }

    Root_ck(pEm, &Dv, 0, 0);

    if (!(G.Stop_flg & STOP_ENEMY_MOVE))
    {
        if (pEm->Damage_cnt & 0x7F)
        {
            pEm->Damage_cnt--;
        }

        if (EF->Etc_flg & EM30_EF_DM_HIT)
        {
            if (EF->Dm_timer0-- <= 0)
            {
                if (EF->Dm_cnt)
                {
                    EF->Dm_cnt--;
                }
                EF->Dm_timer0 = 15;
                if (EF->Dm_cnt == 0)
                {
                    EF->Etc_flg &= ~EM30_EF_DM_HIT;
                }
            }
        }

        if (EF->Etc_flg & EM30_EF_LOW_LIFE)
        {
            EF->Etc_flg |= EM30_EF_IKARI;
        }

        if (EF->At_timer)
        {
            EF->At_timer--;
        }

        if (EF->Fire_c)
        {
            EF->Fire_c--;
        }

        EF->Iki_timer++;
        EF->Iki_timer &= 0x3F;

        Em30_routine_0[pEm->Routine_0](pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr);

        Em30_mgdm(pEm);

        pEm->pEnemy_ptr = (ENEMY_WORK*)&G.Player;
        Rot_neck_em_n(pEm, pEm->Cdir_y, &Dir);
        Dir &= 0xFFF;
        if (Dir > 0x800)
        {
            Dir -= 0xFFF;
        }
        pP_ptr = pEm->pSin_parts_ptr + 3;
        pP_ptr->Cdir_y += Dir;
        RotMatrix(&pP_ptr->Cdir_x, pP_ptr->M);
        pP_ptr->Cdir_y -= Dir;

        Em30_core_me_mv(pEm, pEm->pSin_parts_ptr + 4);
        Em30_core_me_sa(pEm, pEm->pSin_parts_ptr + 4);

        if (!(EF->Etc_flg & EM30_EF_IKI))
        {
            Em_seq_sound(pEm);
        }

        Oba_ck_em(pEm);
        Sca_ck_em(pEm, 0x400);
    }
}

static VOID Em30_after(ENEMY_WORK* pEm)
{
}

static VOID Em30_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    PARTS_W* pP_ptr;    // part being initialised
    PARTS_W* pO_ptr;    // parent part (part 6, or another enemy's part 8) for attach and swap
    SVECTOR Sv;    // unused; kept to reserve this stack slot
    ULONG i;
    ULONG* pTmp;    // swap temp for the model and packet pointers of parts 6 and 16
    UCHAR Me4[15] =    // unused; kept to reserve this stack table
    {
        0x0E, 0x13, 0x16, 0x18, 0x19,    // 0 //
        0x1A, 0x1B, 0x23, 0x24, 0x25,    // 5 //
        0x26, 0x27, 0x28, 0x2A, 0x32     // 10 //
    };

    *(LONG*)&pEm->Routine_0 = 1;

    pEm->Damage_flg = 0;
    pEm->Sce_flg = 0;
    pEm->Down_cnt = 0;
    pEm->Damage_cnt = 0;

    // SYS_ALT_DATA_SET selects a branch, but both branches set the same values
    if (G.System_flg & SYS_ALT_DATA_SET)
    {
        pEm->Life = 500;
        if (G.System_flg & SYS_EASY_MODE)
        {
            pEm->Life = 400;
        }
    }
    else
    {
        pEm->Life = 500;
        if (G.System_flg & SYS_EASY_MODE)
        {
            pEm->Life = 400;
        }
    }

    pEm->D_life_u = -126;
    pEm->D_life_c = -126;
    pEm->D_life_d = -126;

    pP_ptr = pEm->pSin_parts_ptr + 3;
    pEm->Neck_flg = 0;
    pEm->Neck_no = 3;
    pP_ptr->Free[0] = 0;
    pP_ptr->Free[1] = 0;
    pP_ptr->Free[2] = 0x20;
    pP_ptr->Free[3] = 0x20;
    pP_ptr->Free[4] = 0x264;
    pP_ptr->Free[5] = 0x138;

    EF->Dm_timer0 = 0;
    EF->Dm_cnt = 0;
    EF->At_timer = 0;
    EF->Etc_flg = 0;
    EF->Iki_timer = 0;
    EF->Me_r_0 = 0;
    EF->Me_r_1 = 0;
    EF->Mg_rout0 = 0;
    EF->Fire_c = 0;

    Em30_me_tate = 0;
    Em30_me_yoko = 0;
    Em30_me_tate_mv = 0;
    Em30_me_yoko_mv = 0;
    Em30_me_tate_a = 0;
    Em30_me_yoko_a = 0;
    Em30_me_tate_d = 0;
    Em30_me_yoko_d = 0;

    pEm->nOba = 1;
    pEm->Atd[0].Ofs_x = 0;
    pEm->Atd[0].Ofs_y = -1500;
    pEm->Atd[0].Ofs_z = 0;
    pEm->Atd[0].At_w = 800;
    pEm->Atd[0].At_h = 1500;
    pEm->Atd[0].At_d = 800;
    pEm->Atd[0].W = 800;
    pEm->Atd[0].D = 800;

    pEm->Eff_at_r = 500;

    pEm->Be_flg |= (EM_BE_HIT_PART0 | EM_BE_HIT_PART1);

    SET_MOVE(pEm, 0, 0, 0);

    Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));

    Kage_work_set(&pEm->pKage_work, 0, 0x2BC0320, 0, &pEm->pSin_parts_ptr->Workm.t[0]);

    G.pPldamage_Em[pEm->Id - 0x10] = PLDAMEGE_EM;
    G.pPldie_Em[pEm->Id - 0x10] = PLDIE_EM;

    pEm->Be_flg |= EM_BE_FALLING;

    pP_ptr = pEm->pSin_parts_ptr + 16;
    pP_ptr->Be_flg |= EM30_PARTS_BE_STOWED;

    pP_ptr = pEm->pSin_parts_ptr + 17;
    pO_ptr = pEm->pSin_parts_ptr + 6;
    pP_ptr->Be_flg = 0;
    pP_ptr->pSuper = (ULONG*)&pO_ptr->Workm;
    pP_ptr->pOya_parts = pO_ptr;
    pP_ptr->Pos_x = 12;
    pP_ptr->Pos_y = 0x86;
    pP_ptr->Pos_z = 0x1E;
    pP_ptr->Cdir_x = -200;
    pP_ptr->Cdir_y = 0;
    pP_ptr->Cdir_z = 0;
    RotMatrix(&pP_ptr->Cdir_x, pP_ptr->M);

    pP_ptr = pEm->pSin_parts_ptr + 18;
    pP_ptr->Be_flg = 0;

    if ((pEm->Type & 0xFFF) == 1)
    {
        pEm->Routine_1 = 1;
        return;
    }

    if ((pEm->Type & 0xFFF) == 3)
    {
        pEm->Routine_1 = 12;
        pEm->Type &= 0xF000;
        return;
    }

    pEm->Routine_1 = 10;
    pEm->Type |= EM_TYPE_SCE_FLG;
    pEm->Parts0_pos_y = 0xEB8;

    pP_ptr = pEm->pSin_parts_ptr + 1;
    ((SHORT*)pP_ptr->pSa_dat_head)[6] = 0x1000;
    Sa_parts_allmv(pEm, pP_ptr);
    pP_ptr = pEm->pSin_parts_ptr + 2;
    ((SHORT*)pP_ptr->pSa_dat_head)[6] = 0x1000;
    Sa_parts_allmv(pEm, pP_ptr);
    pP_ptr = pEm->pSin_parts_ptr + 4;
    ((SHORT*)pP_ptr->pSa_dat_head)[6] = 0x1000;
    ((SHORT*)pP_ptr->pSa_dat_head)[8] = 0;
    Sa_parts_allmv(pEm, pP_ptr);
    Sa_parts_offset_allmv(pEm, pP_ptr);
    pP_ptr = pEm->pSin_parts_ptr + 5;
    ((SHORT*)pP_ptr->pSa_dat_head)[6] = 0x1000;
    Sa_parts_allmv(pEm, pP_ptr);

    i = 16;
    pP_ptr = pEm->pSin_parts_ptr;
    do
    {
        pP_ptr->Be_flg |= EM30_PARTS_BE_SHELL_CLOSED;
        pP_ptr->Size_x = 0xC28;
        pP_ptr->Size_y = 0xEB8;
        pP_ptr->Size_z = 0xC28;
        pP_ptr++;
    }
    while (--i != 0);

    pP_ptr = pEm->pSin_parts_ptr + 1;
    pP_ptr->Be_flg &= ~EM30_PARTS_BE_SHELL_CLOSED;
    pP_ptr = pEm->pSin_parts_ptr + 2;
    pP_ptr->Be_flg &= ~EM30_PARTS_BE_SHELL_CLOSED;
    pP_ptr = pEm->pSin_parts_ptr + 4;
    pP_ptr->Be_flg &= ~EM30_PARTS_BE_SHELL_CLOSED;
    pP_ptr = pEm->pSin_parts_ptr + 5;
    pP_ptr->Be_flg &= ~EM30_PARTS_BE_SHELL_CLOSED;
    pP_ptr = pEm->pSin_parts_ptr + 6;
    pP_ptr->Be_flg &= ~EM30_PARTS_BE_SHELL_CLOSED;

    pP_ptr = pEm->pSin_parts_ptr + 16;
    pP_ptr->Be_flg |= EM30_PARTS_BE_STOWED;

    pO_ptr = pEm->pSin_parts_ptr + 6;
    pTmp = pO_ptr->pTmd;
    pO_ptr->pTmd = pP_ptr->pTmd;
    pP_ptr->pTmd = pTmp;
    pTmp = pO_ptr->pTmd2;
    pO_ptr->pTmd2 = pP_ptr->pTmd2;
    pP_ptr->pTmd2 = pTmp;
    pTmp = pO_ptr->pPacket;
    pO_ptr->pPacket = pP_ptr->pPacket;
    pP_ptr->pPacket = pTmp;
    pTmp = pO_ptr->pPacket2;
    pO_ptr->pPacket2 = pP_ptr->pPacket2;
    pP_ptr->pPacket2 = pTmp;

    if (G.pEnemy[2]->Be_flg)
    {
        pP_ptr = pEm->pSin_parts_ptr + 18;
        pO_ptr = G.pEnemy[2]->pSin_parts_ptr + 8;
        pP_ptr->pSuper = (ULONG*)&pO_ptr->Workm;
        pP_ptr->pOya_parts = pO_ptr;

        pP_ptr->Pos_x = 0xEB;
        pP_ptr->Pos_y = -0xB7;
        pP_ptr->Pos_z = 0;

        if (G.pEnemy[2]->Id == 0x44)
        {
            pP_ptr->Pos_x = 0xF6;
            pP_ptr->Pos_y = -0xFB;
            pP_ptr->Pos_z = 0;
        }
    }

    if ((pEm->Type & 0xFFF) == 2)
    {
        pP_ptr = pEm->pSin_parts_ptr + 17;
        pP_ptr->Be_flg = 1;
        pEm->Routine_1 = 11;
        pP_ptr->Be_flg |= EM30_PARTS_BE_SHELL_CLOSED;
        pP_ptr->Size_x = 0x1000;
        pP_ptr->Size_y = 0x1000;
        pP_ptr->Size_z = 0;

        pP_ptr = pEm->pSin_parts_ptr + 18;

        pP_ptr->Be_flg = 0x4401;
        pP_ptr->Size_x = 0x1000;
        pP_ptr->Size_y = 0x1000;
        pP_ptr->Size_z = 0x1000;

        pEm->Timer3 = 0;
        ((SHORT*)pP_ptr->pSa_dat_head)[6] = 0;
        ((SHORT*)pP_ptr->pSa_dat_head)[8] = 0x1000;

        pEm->Type |= EM_TYPE_SCE_FLG;
        SET_MOVE(pEm, 20, 0, 0);
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
    }

    if ((pEm->Type & 0xFFF) == 5)
    {
        pP_ptr = pEm->pSin_parts_ptr + 18;
        pP_ptr->pSuper = (ULONG*)&pEm->pSin_parts_ptr->Workm;
        pP_ptr->pOya_parts = pEm->pSin_parts_ptr;
        pP_ptr->Be_flg = 1;

        ((SHORT*)pP_ptr->pSa_dat_head)[6] = 0x1000;
        ((SHORT*)pP_ptr->pSa_dat_head)[8] = 0;
        Sa_parts_allmv(pEm, pP_ptr);

        pP_ptr->Pos_x = 0;
        pP_ptr->Pos_y = 0;
        pP_ptr->Pos_z = 0;

        pEm->Routine_1 = 0;
        pEm->Be_flg |= (EM_BE_DYING | SC_AT);
        ((UCHAR*)pEm->pKage_work)[14] = 0;

        i = 16;
        pP_ptr = pEm->pSin_parts_ptr;
        do
        {
            pP_ptr->Be_flg |= EM30_PARTS_BE_STOWED;
            pP_ptr++;
        }
        while (--i != 0);
    }

    if ((pEm->Type & 0xFFF) == 4)
    {
        pEm->Routine_1 = 13;
        pEm->Type &= 0xF000;
    }
}

static VOID Em30_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Em30_Move_type[pEm->Type & 0x3F](pEm, Kan, Seq);
}

static VOID Em30_Move_type00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Em30_mv_br_type00[pEm->Routine_1](pEm);

    Em30_mv_type00[pEm->Routine_1](pEm, Kan, Seq);
}

static VOID Em30_Move_type01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Em30_mv_br_type01[pEm->Routine_1](pEm);

    Em30_mv_type01[pEm->Routine_1](pEm, Kan, Seq);
}

static VOID Em30_Move_type05(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Em30_syoku(pEm, pEm->pSin_parts_ptr + 18);
}

static VOID Em30_mv00_br(ENEMY_WORK* pEm)
{
    Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x400);
    Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x320);
}

static VOID Em30_mv00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    PARTS_W* pP_ptr;    // part being resized or morphed
    ULONG i;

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

        i = 16;
        pP_ptr = pEm->pSin_parts_ptr;
        do
        {
            pP_ptr->Size_x += pEm->Timer3 * 35;
            pP_ptr->Size_y += pEm->Timer3 * 35;
            pP_ptr->Size_z += pEm->Timer3 * 35;
            pP_ptr++;
        }
        while (--i != 0);

        pEm->Parts0_pos_y += pEm->Timer3 * 16;

        pP_ptr = pEm->pSin_parts_ptr + 1;
        ((SHORT*)pP_ptr->pSa_dat_head)[6] -= pEm->Timer3 * 200;
        Sa_parts_allmv(pEm, pP_ptr);
        pP_ptr = pEm->pSin_parts_ptr + 2;
        ((SHORT*)pP_ptr->pSa_dat_head)[6] -= pEm->Timer3 * 200;
        Sa_parts_allmv(pEm, pP_ptr);
        pP_ptr = pEm->pSin_parts_ptr + 5;
        ((SHORT*)pP_ptr->pSa_dat_head)[6] -= pEm->Timer3 * 200;
        Sa_parts_allmv(pEm, pP_ptr);

        pP_ptr = pEm->pSin_parts_ptr + 4;
        ((SHORT*)pP_ptr->pSa_dat_head)[6] -= pEm->Timer3 * 200;
        ((SHORT*)pP_ptr->pSa_dat_head)[8] += pEm->Timer3 * 200;
        if (((SHORT*)pP_ptr->pSa_dat_head)[6] < 0)
        {
            pEm->Timer3 *= -1;
        }
        if (((SHORT*)pP_ptr->pSa_dat_head)[6] > 0x1000)
        {
            pEm->Timer3 *= -1;
        }
        Sa_parts_allmv(pEm, pP_ptr);
        Sa_parts_offset_allmv(pEm, pP_ptr);

        pP_ptr = pEm->pSin_parts_ptr + 1;
        ((SHORT*)pP_ptr->pSa_dat_head)[6] -= pEm->Timer3 * 200;
        Sa_parts_allmv(pEm, pP_ptr);
    }
}

static VOID Em30_mv01_br(ENEMY_WORK* pEm)
{
    SHORT Dir1;    // turn step from Goto00_ck at the 0x270 arc (0 = within the arc)
    SHORT Dir2;    // turn step from Goto00_ck at the 0x338 arc (0 = within the arc)
    ULONG LL;    // distance to the player (L_pl)
    SVECTOR Sv;    // unused; kept to reserve this stack slot
    VECTOR V;    // unused; kept to reserve this stack slot
    MATRIX M;    // unused; kept to reserve this stack slot

    LL = pEm->L_pl;

    Dir2 = Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x5F4);
    Dir1 = Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x270);
    Dir2 = Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x338);

    if (!Dir2 && LL < 1500)
    {
        *(LONG*)&pEm->Routine_0 = 0x501;

        if (EF->At_timer < 10 && (Rnd() & 1))
        {
            *(LONG*)&pEm->Routine_0 = 0x301;
        }
    }

    if (EF->At_timer == 0 && G.Player.Damage_cnt == 0)
    {
        if (!Dir2 && LL >= 1801 && LL < 3000)
        {
            *(LONG*)&pEm->Routine_0 = 0x201;

            if ((EF->Etc_flg & EM30_EF_IKARI) && (Rnd() & 3))
            {
                *(LONG*)&pEm->Routine_0 = 0x701;
            }

            if (EF->Etc_flg & EM30_EF_ATK07_QUEUE)
            {
                *(LONG*)&pEm->Routine_0 = 0x701;
            }
        }

        if (!Dir1 && LL >= 1801 && LL < 2500 && !(Rnd() & 3))
        {
            *(LONG*)&pEm->Routine_0 = 0x701;
        }

        if (!Dir2 && LL < 1800)
        {
            *(LONG*)&pEm->Routine_0 = 0x301;
        }
    }

    if (G.Player.Damage_cnt && LL < 3000)
    {
        *(LONG*)&pEm->Routine_0 = 0x401;
    }
}

static VOID Em30_mv01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
        case 0:
        SET_MOVE(pEm, 1, 0, 31);

        if (EF->Etc_flg & EM30_EF_IKARI)
        {
            SET_MOVE(pEm, 12, 0, 31);
        }

        pEm->Routine_2 = 1;

        case 1:
        Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 16);
        if (Goto00_ck(pEm, pEm->Dest_x, pEm->Dest_z, 0x338))
        {
            Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 32);
        }

        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        if (pEm->Hokan_flg >= 0x10)
        {
            pEm->Spd_x >>= 1;
        }

        if (!Hit_ck_point4(&pEm->Pos_x, G.Cccut))
        {
            pEm->Spd_x += 40;
        }

        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x80)))
        {
            if (!(Rnd() & 3))
            {
                Snd_se_enem(7, pEm);
            }
        }
        Add_speedXZ(pEm, 0);
    }
}

static VOID Em30_mv02_br(ENEMY_WORK* pEm)
{
}

static VOID Em30_mv02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    SVECTOR Sv0;    // claw hit-test offset, near end (hand-local)
    SVECTOR Sv1;    // claw hit-test offset, far end (hand-local)
    MATRIX M;    // hand world matrix from Em30_hand
    UCHAR Ck;    // 1 when the player's facing is within a quarter turn of Dir, inverted on the follow-up swing; selects the knock-back reaction
    SHORT Dir;    // direction from the enemy to the player, less 0x400 (less a further 0x800 on the follow-up swing)
    PARTS_W* pP_ptr;    // hand part (6), origin of the impact effect
    UCHAR Em30_mv02_end[2] = { 30, 20 };    // end frame of the early homing and give-up check, indexed by attack variant (Timer2)

    USHORT Em30_mv02_ikari[4][3] =    // {Hokan_flg, start frame, Joint_move rate} per anger state; rows 2-3 are the variant, whose rate column is not read
    {
        { 15, 0, 256 },    // 0 //
        { 3, 33, 1024 },    // 1 //
        { 15, 0, 256 },    // 2 //
        { 3, 17, 1024 }     // 3 //
    };

    switch (pEm->Routine_2)
    {
        case 0:
        SET_MOVE(pEm, 4, Em30_mv02_ikari[EF->Etc_flg & EM30_EF_IKARI][1], Em30_mv02_ikari[EF->Etc_flg & EM30_EF_IKARI][0]);

        if (EF->Etc_flg & EM30_EF_IKARI)
        {
            Snd_se_enem(3, pEm);
        }

        pEm->Routine_2 = 1;
        pEm->Timer2 = 0;

        if (pEm->Routine_1 == 7)
        {
            SET_MOVE(pEm, 11, Em30_mv02_ikari[(EF->Etc_flg & EM30_EF_IKARI) + 2][1], Em30_mv02_ikari[(EF->Etc_flg & EM30_EF_IKARI) + 2][0]);

            pEm->Timer2 = 1;
            EF->Etc_flg &= ~EM30_EF_ATK07_QUEUE;
        }
        Spd_get(pEm, Kan, Seq, JOINT_FWD);

        pEm->Timer3 = 0;

        pEm->Timer1 = 0;

        case 1:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        if (pEm->Hokan_flg)
        {
            pEm->Spd_x >>= 1;
            pEm->Spd_z >>= 1;
        }
        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, Em30_mv02_ikari[EF->Etc_flg & EM30_EF_IKARI][2])))
        {
            *(LONG*)&pEm->Routine_0 = 0x101;
            EF->At_timer = pEm->Timer1 + 30;
        }
        Add_speedXZ(pEm, 0);

        if (pEm->Move_cnt >= 6 && pEm->Move_cnt < Em30_mv02_end[(SCHAR)pEm->Timer2] && !pEm->Timer3)

        {
            Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x20);
            if (pEm->L_pl > 3800 || Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x52C))
            {
                *(LONG*)&pEm->Routine_0 = 0x101;
                EF->At_timer = 10;
                if (!(Rnd() & 3))
                {
                    *(LONG*)&pEm->Routine_0 = 0x801;
                }
            }
        }

        if (!*(SCHAR*)&pEm->Timer2)
        {
            if (pEm->Move_cnt == 46 && (!pEm->Timer3 || !(Rnd() & 3)))
            {
                SET_MOVE(pEm, 8, 0, Em30_mv02_ikari[EF->Etc_flg & EM30_EF_IKARI][0]);
                pEm->Timer3 = 1;
            }
        }
        else
        {
            if (pEm->Move_cnt == 30 && !pEm->Timer3)
            {
                SET_MOVE(pEm, 8, 0, Em30_mv02_ikari[EF->Etc_flg & EM30_EF_IKARI][0]);

                pEm->Timer3 = 1;
            }
        }

        if (*pEm->pNow_seq & 0x30000)

        {
            Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 32);

            if (pEm->Timer3 && Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x400))
            {
                pEm->Cdir_y += 0x80;
            }

            Sv0.vx = 500;
            Sv0.vy = 0x183;
            Sv0.vz = 0;
            Sv1.vx = 0x44C;
            Sv1.vy = 0x183;
            Sv1.vz = 0;
            Em30_hand(pEm, &M);
            if ((L_pos_ckXZM(&M, &G.Player.Pos_x, 900, &Sv0) || L_pos_ckXZM(&M, &G.Player.Pos_x, 900, &Sv1)) && !G.Player.Damage_cnt)

            {
                Dir = Direction_ck(pEm->Pos_x, pEm->Pos_z, G.Player.Pos_x, G.Player.Pos_z) - 0x400;

                Ck = ((G.Player.Cdir_y - Dir + 0x400) & 0xFFF) < 0x800;

                if (pEm->Timer3)
                {
                    Ck ^= 1;
                    Dir -= 0x800;
                }

                Pl_life_down(30, 1);
                if (!*(SCHAR*)&pEm->Timer2)
                {
                    *(LONG*)&G.Player.Routine_0 = ((Ck + 4) << 8) + 2;

                    if (!Ck)
                    {
                        G.Player.Cdir_y = Dir + 0x800;
                    }
                }
                else
                {
                    *(LONG*)&G.Player.Routine_0 = ((Ck + 4) << 8) + 2;
                    if (!Ck && !pEm->Timer3)
                    {
                        *(LONG*)&G.Player.Routine_0 = 0x10502;
                        G.Player.Move_no = 5;
                        G.Player.Move_cnt = 5;
                        G.Player.Hokan_flg = 3;
                        G.Player.Spd_x = 150;
                        G.Player.Spd_y = 0;
                        G.Player.Spd_z = 0;
                    }
                    else
                    {
                        if (pEm->Timer3 && !Ck)
                        {
                            G.Player.Cdir_y = Dir + 0x800;
                        }
                    }
                }

                G.Player.Damage_cnt |= 0x80;
                G.Player.pEnemy_ptr = (ULONG*)pEm;
                G.Player.pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
                G.Player.pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;

                pEm->Timer3 = 1;

                EF->Etc_flg &= ~EM30_EF_IKARI;

                Snd_se_enem(6, pEm);

                pEm->Timer1 = 15;
                Pad_vib_set0(2, 0);
                Pad_vib_set1(6, 0xFA, 0);
            }

            Sv0.vx = 800;
            Sv0.vy = 0x183;
            Sv0.vz = 0;
            ApplyMatrixSV(&M, &Sv0, &Sv0);
            M.t[0] += Sv0.vx;
            M.t[1] += Sv0.vy + 150;
            M.t[2] += Sv0.vz;
            Sca_get_ground(&M.t[0], 400, 0x8000, 1);

            if (Ground_in_flg)
            {
                *(LONG*)&pEm->Routine_0 = 0x601;
                EF->At_timer = 30;

                pP_ptr = pEm->pSin_parts_ptr + 6;
                Sv0.vx = 800;
                Sv0.vy = 0x183;
                Sv0.vz = 0;
                pP_ptr->Workm = M;
                Esp_call(ESP_BIT(0x01, ESP_TYPE(6, 0), 0x1FA0), pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
                Sv0.vx += 0x40 - (Rnd() & 0x7F);
                Esp_call(ESP_BIT(0x01, ESP_TYPE(6, 0), 0x1FA0), pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
                Sv0.vy += 0x80 - (Rnd() & 0xFF);
                Esp_call(ESP_BIT(0x01, ESP_TYPE(6, 0), 0x1FA0), pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
                Sv0.vz += 0x40 - (Rnd() & 0x7F);
                Esp_call(ESP_BIT(0x01, ESP_TYPE(6, 0), 0x1FA0), pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
            }
        }
    }
}

static VOID Em30_mv03_br(ENEMY_WORK* pEm)
{
}

static VOID Em30_mv03(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    SVECTOR Sv0;    // claw hit-test offset, near end (hand-local)
    SVECTOR Sv1;    // claw hit-test offset, far end (hand-local)
    PARTS_W* pP_ptr;    // hand part (6), anchor of the Workm used by the hit test
    switch (pEm->Routine_2)
    {
        case 0:
        SET_MOVE(pEm, 2, 0, 15);
        if (EF->Etc_flg & EM30_EF_IKARI)
        {
            SET_MOVE(pEm, 2, 10, 15);
        }

        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        pEm->Routine_2 = 1;

        case 1:
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 8);
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100)))
        {
            *(LONG*)&pEm->Routine_0 = 0x101;
            EF->At_timer = 15;
        }
        Add_speedXZ(pEm, 0);

        if (*pEm->pNow_seq & 0x30000)
        {
            Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 16);
            Sv0.vx = 500;
            Sv0.vy = 0x183;
            Sv0.vz = 0;
            Sv1.vx = 1000;
            Sv1.vy = 0x183;
            Sv1.vz = 0;
            pP_ptr = pEm->pSin_parts_ptr + 6;
            if ((L_pos_ckXZM(&pP_ptr->Workm, &G.Player.Pos_x, 800, &Sv0) || L_pos_ckXZM(&pP_ptr->Workm, &G.Player.Pos_x, 800, &Sv1)) && !G.Player.Damage_cnt)

            {
                Pl_life_down(EM30_MV03_DAMAGE, 1);
                *(LONG*)&G.Player.Routine_0 = 0x10502;
                G.Player.Move_no = 5;
                G.Player.Move_cnt = 5;
                G.Player.Hokan_flg = 3;
                G.Player.Spd_x = 150;
                G.Player.Spd_y = 0;
                G.Player.Spd_z = 0;
                G.Player.Neck_flg |= NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH;

                G.Player.Damage_cnt |= 0x80;
                G.Player.pEnemy_ptr = (ULONG*)pEm;
                G.Player.pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
                G.Player.pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;

                EF->Etc_flg &= ~EM30_EF_IKARI;

                Snd_se_enem(6, pEm);
                Pad_vib_set0(2, 0);
                Pad_vib_set1(6, 0xFA, 0);
            }
        }
    }
}

static VOID Em30_mv04_br(ENEMY_WORK* pEm)
{
}

static VOID Em30_mv04(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    PARTS_W* pP_ptr;    // hand part (6), or the player's parts for the effects in step 7
    SVECTOR Sv0;    // claw hit-test offset, near end (hand-local)
    SVECTOR Sv1;    // claw hit-test offset, far end (hand-local)
    MATRIX M;    // hand world matrix from Em30_hand
    ULONG LL;    // distance to the player (L_pl)
    switch (pEm->Routine_2)
    {
        case 0:
        SET_MOVE(pEm, 1, 0, 31);
        if (EF->Etc_flg & EM30_EF_IKARI)
        {
            SET_MOVE(pEm, 12, 0, 31);
        }

        pEm->Routine_2 = 1;
        pEm->Timer0 = 60;

        pEm->Timer1 = 90;

        pEm->Timer3 = 0;

        case 1:
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 32);
        Spd_get(pEm, Kan, Seq, JOINT_REV);
        if (pEm->Hokan_flg >= 0x15)
        {
            pEm->Spd_x >>= 1;
        }

        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_REV, 0x80));

        LL = pEm->L_pl;
        if (LL > 2400)
        {
            pEm->Spd_x >>= 1;
        }

        if (pEm->Timer0)
        {
            pEm->Timer0--;
        }

        if (!pEm->Timer0 && LL > 2000 && LL < 3300 && !Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x100))
        {
            pEm->Routine_2 = 2;
        }

        if (LL > 2000 && LL < 3300 && !Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x100))
        {
            pEm->Timer3 = 1;
        }

        if ((USHORT)pEm->Timer1-- == 0)
        {
            if (!pEm->Timer3)
            {
                *(LONG*)&pEm->Routine_0 = 0x101;
                if (!(Rnd() & 1))
                {
                    *(LONG*)&pEm->Routine_0 = 0x801;
                }
            }
            else
            {
                pEm->Routine_2 = 2;
            }

            EF->At_timer = 10;
        }

        Add_speedXZ(pEm, 0);
        break;

        case 2:
        SET_MOVE(pEm, 6, 0, 15);

        if (EF->Etc_flg & EM30_EF_IKARI)
        {
            pEm->Move_cnt = 10;
        }

        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        pEm->Routine_2 = 3;

        pEm->Timer3 = 0;

        case 3:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100)))
        {
            pEm->Routine_2 = 4;
            if (!pEm->Timer3)
            {
                *(LONG*)&pEm->Routine_0 = 0x101;
                EF->At_timer = 10;
                if (!(Rnd() & 1))
                {
                    *(LONG*)&pEm->Routine_0 = 0x801;
                }
            }
        }
        Add_speedXZ(pEm, 0);

        if (*pEm->pNow_seq & 0x30000)

        {
            Em30_hand(pEm, &M);

            if (*pEm->pNow_seq & 0x10000)
            {
                Sca_get_ground(&M.t[0], 200, 0x8000, 1);
                if (Ground_in_flg)
                {
                    *(LONG*)&pEm->Routine_0 = 0x601;
                    EF->At_timer = 30;

                    pP_ptr = pEm->pSin_parts_ptr + 6;
                    Sv0.vx = 800;
                    Sv0.vy = 0x183;
                    Sv0.vz = 0;
                    pP_ptr->Workm = M;
                    Esp_call(ESP_BIT(0x01, ESP_TYPE(6, 0), 0x1FA0), pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
                    Sv0.vx += 0x40 - (Rnd() & 0x7F);
                    Esp_call(ESP_BIT(0x01, ESP_TYPE(6, 0), 0x1FA0), pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
                    Sv0.vy += 0x80 - (Rnd() & 0xFF);
                    Esp_call(ESP_BIT(0x01, ESP_TYPE(6, 0), 0x1FA0), pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
                    Sv0.vz += 0x40 - (Rnd() & 0x7F);
                    Esp_call(ESP_BIT(0x01, ESP_TYPE(6, 0), 0x1FA0), pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
                    break;
                }
            }

            Sv0.vx = 300;
            Sv0.vy = 0x183;
            Sv0.vz = 0;
            Sv1.vx = 0x44C;
            Sv1.vy = 0x183;
            Sv1.vz = 0;
            if ((L_pos_ckXZM(&M, &G.Player.Pos_x, 600, &Sv0) || L_pos_ckXZM(&M, &G.Player.Pos_x, 600, &Sv1)) && G.Player.Life >= 0)

            {
                Pl_life_down(500, 0);
                G.System_flg |= SYS_DIE_BLOOD;
                *(LONG*)&G.Player.Routine_0 = 6;
                G.Player.Damage_cnt |= 0x80;
                G.Player.pEnemy_ptr = (ULONG*)pEm;
                G.Player.pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
                G.Player.pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;

                EF->Etc_flg &= ~EM30_EF_IKARI;

                pEm->Timer3 = 1;

                Snd_se_enem(1, pEm);
            }
        }

        break;

        case 4:
        SET_MOVE(pEm, 1, 0, 31);
        pEm->Routine_2 = 5;
        pEm->Timer0 = 60;

        case 5:
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 32);
        Spd_get(pEm, Kan, Seq, JOINT_REV);
        if (pEm->Hokan_flg >= 0x15)
        {
            pEm->Spd_x >>= 1;
        }

        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_REV, 0x80));

        if ((USHORT)pEm->Timer0-- == 0)
        {
            pEm->Routine_2 = 6;
        }

        Add_speedXZ(pEm, 0);
        break;

        case 6:
        SET_MOVE(pEm, 6, 0, 15);
        pEm->Routine_2 = 7;
        pEm->Timer3 = 0;

        case 7:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100)))
        {
            pEm->Routine_2 = 8;
        }

        if ((*pEm->pNow_seq & 0x20000) && !pEm->Timer3)
        {
            Snd_se_enem(1, pEm);
            pEm->Timer3 = 1;

            pP_ptr = G.Player.pSin_parts_ptr;
            Esp_call(ESP_BIT(0x00, ESP_TYPE(2, 0), 0x1000), pEm->Cdir_y, &pP_ptr->Workm, 0);
            pP_ptr = G.Player.pSin_parts_ptr + 8;
            Esp_call(ESP_BIT(0x00, ESP_TYPE(2, 0), 0x1000), pEm->Cdir_y, &pP_ptr->Workm, 0);
        }

        Add_speedXZ(pEm, 0);
        break;

        case 8:
        pEm->Routine_2 = 9;
        SET_MOVE(pEm, 19, 0, 31);

        case 9:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        pEm->Hokan_flg = 0x1C;
        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x80));
        Add_speedXZ(pEm, 0);
        break;

        case 10:
        SET_MOVE(pEm, 1, 0, 31);
        pEm->Routine_2 = 11;

        case 11:
        Goto00(pEm, pEm->Dest_x, pEm->Dest_z, -32);
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x80));
        Add_speedXZ(pEm, 0);
    }
}

static VOID Em30_mv05_br(ENEMY_WORK* pEm)
{
    ULONG LL;    // distance to the player (L_pl)
    SVECTOR Sv;    // unused; kept to reserve this stack slot
    VECTOR V;    // unused; kept to reserve this stack slot
    MATRIX M;    // unused; kept to reserve this stack slot
    SHORT Dir2;    // turn step from Goto00_ck at the 0x400 arc (0 = within the arc)

    LL = pEm->L_pl;

    Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x5F4);
    Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x338);
    Dir2 = Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x400);

    if (!Dir2 && LL > 2500)
    {
        *(LONG*)&pEm->Routine_0 = 0x101;
    }
}

static VOID Em30_mv05(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
        case 0:
        SET_MOVE(pEm, 1, 0, 31);
        if (EF->Etc_flg & EM30_EF_IKARI)
        {
            SET_MOVE(pEm, 12, 0, 31);
        }

        pEm->Routine_2 = 1;

        pEm->Timer0 = 60;

        case 1:
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 32);
        Spd_get(pEm, Kan, Seq, JOINT_REV);
        if (pEm->Hokan_flg >= 0x15)
        {
            pEm->Spd_x >>= 1;
        }

        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_REV, 0x80));
        Add_speedXZ(pEm, 0);

        if ((USHORT)pEm->Timer0-- == 0)
        {
            *(LONG*)&pEm->Routine_0 = 0x101;
        }
    }
}

static VOID Em30_mv06_br(ENEMY_WORK* pEm)
{
}

static VOID Em30_mv06(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
        case 0:
        SET_MOVE(pEm, 7, 0, 2);
        pEm->Routine_2 = 1;

        EF->Etc_flg |= EM30_EF_ATK07_QUEUE;

        case 1:
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 16);
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x400)))
        {
            *(LONG*)&pEm->Routine_0 = 0x101;
            EF->At_timer = 40;
            if (!(Rnd() & 1))
            {
                *(LONG*)&pEm->Routine_0 = 0x801;
            }

            if (!(Rnd() & 1) && !G.Player.Damage_cnt && !Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x100))
            {
                *(LONG*)&pEm->Routine_0 = 0x20401;
            }
        }
        Add_speedXZ(pEm, 0);
    }
}

static VOID Em30_mv07_br(ENEMY_WORK* pEm)
{
}

static VOID Em30_mv07(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
        case 0:
        SET_MOVE(pEm, 17, 0, 7);
        pEm->Routine_2 = 1;
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 64);
        EF->Etc_flg |= EM30_EF_IKARI;

        case 1:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x200)))
        {
            *(LONG*)&pEm->Routine_0 = 0x101;
            EF->At_timer = 10;
            EF->Etc_flg |= EM30_EF_IKARI;
        }
        Add_speedXZ(pEm, 0);
    }
}

static VOID Em30_mv08_br(ENEMY_WORK* pEm)
{
}

static VOID Em30_mv08(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    LONG x;    // X offset from the enemy to the candidate flee point
    LONG z;    // Z offset from the enemy to the candidate flee point
    LONG i;
    ULONG L;    // shortest distance found so far to a flee point
    ULONG LL;    // distance to the candidate flee point

    switch (pEm->Routine_2)
    {
        case 0:
        SET_MOVE(pEm, 14, 0, 31);
        pEm->Routine_2 = 1;

        if (G.SaveData.Room_no != 3)
        {
            i = 2;
            L = 0x7FFFFFFF;
            while (i)
            {
                i = ~(-i);    // countdown identity for the bounded nonnegative count
                x = pEm->Pos_x - Em30_dest[i][0];
                z = pEm->Pos_z - Em30_dest[i][1];
                LL = SquareRoot0(x * x + z * z);
                if (LL < L)
                {
                    L = LL;
                    EF->Nige = i;
                }
            }
        }
        else
        {
            i = 5;
            L = 0x7FFFFFFF;
            while (i)
            {
                i = ~(-i);    // countdown identity for the bounded nonnegative count
                x = pEm->Pos_x - Em30_dest303[i][0];
                z = pEm->Pos_z - Em30_dest303[i][1];
                LL = SquareRoot0(x * x + z * z);
                if (LL < L)
                {
                    L = LL;
                    EF->Nige = i;
                }
            }
        }

        EF->Etc_flg |= EM30_EF_NIGE;

        case 1:
        if (G.SaveData.Room_no != 3)
        {
            i = 2;
            do
            {
                if (Hani_ck(&pEm->Pos_x, Em30_hani[i - 1]))
                {
                    pEm->Routine_2 = 2;

                    pEm->Timer1 = Em30_dir[i - 1];
                }
            }
            while (--i != 0);
        }
        else
        {
            i = 5;
            do
            {
                if (Hani_ck(&pEm->Pos_x, Em30_hani303[i - 1]))
                {
                    pEm->Routine_2 = 2;

                    pEm->Timer1 = Em30_dir303[i - 1];
                }
            }
            while (--i != 0);
        }

        Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 16);

        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x80));
        Add_speedXZ(pEm, 0);
        pEm->Life = 0;
        break;

        case 2:
        Goto01(pEm, pEm->Timer1, 32);

        if (G.SaveData.Room_no == 3)
        {
            if (!Goto01_ck(pEm, pEm->Timer1, 16) && (pEm->Sca_info & 1))
            {
                pEm->Routine_2 = 3;
                pEm->Be_flg |= SC_AT;
            }
        }
        else
        {
            if (!Goto01_ck(pEm, pEm->Timer1, 16) && (pEm->Sca_info & 1) && pEm->Pos_x >= -8499)
            {
                pEm->Routine_2 = 3;
                pEm->Be_flg |= SC_AT;
            }
        }

        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x80));
        Add_speedXZ(pEm, 0);

        pEm->Life = 0;
        break;

        case 3:
        SET_MOVE(pEm, 16, 0, 31);
        pEm->Routine_2 = 4;

        pEm->Life = -1;

        case 4:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x80)))
        {
            pEm->Routine_2 = 5;
        }

        Add_speedXZ(pEm, 0);

        case 5:
        break;
    }
}

static VOID Em30_mv09_br(ENEMY_WORK* pEm)
{
}

static VOID Em30_mv09(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    PARTS_W* pP_ptr;    // part being resized or swapped
    ULONG i;
    ULONG* pTmp;    // swap temp for the model and packet pointers of parts 6 and 16
    SVECTOR Sv;    // Esp_call offset for the effects spawned in step 4

    if (pEm->Routine_2 < 4)
    {
        pP_ptr = pEm->pSin_parts_ptr + 1;
        ((SHORT*)pP_ptr->pSa_dat_head)[6] = 0x1000 - (SCHAR)Em30_iki[(SCHAR)EF->Iki_timer] * 5;
        Sa_parts_allmv(pEm, pP_ptr);
        pP_ptr = pEm->pSin_parts_ptr + 2;
        ((SHORT*)pP_ptr->pSa_dat_head)[6] = 0x1000 - (SCHAR)Em30_iki[(SCHAR)EF->Iki_timer] * 5;
        Sa_parts_allmv(pEm, pP_ptr);
    }

    switch (pEm->Routine_2)
    {
        case 0:
        SET_MOVE(pEm, 14, 0, 31);

        pEm->Timer0 = 120;

        pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW;

        if (pEm->Sce_free0 & 1)
        {
            pEm->Routine_2 = 1;
        }

        break;

        case 1:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);

        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x80));
        Add_speedXZ(pEm, 0);

        if ((USHORT)pEm->Timer0-- == 0)
        {
            pEm->Routine_2 = 2;
            SET_MOVE(pEm, 18, 0, 31);

            pEm->Timer3 = 0;
            pEm->Timer0 = 80;

            pEm->Timer1 = 5;
            pEm->Timer2 = 1;
        }

        break;

        case 2:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x80)))
        {
            pEm->Routine_2 = 3;
            SET_MOVE(pEm, 15, 0, 31);

            pEm->Timer0 = 90;

            pEm->Timer1 = 5;
            pEm->Timer2 = 1;
        }
        Add_speedXZ(pEm, 0);

        if (pEm->Move_cnt == 0x76)
        {
            pP_ptr = pEm->pSin_parts_ptr + 6;    // swaps parts 6 and 16 (pP_ptr[10])

            pTmp = pP_ptr->pTmd;
            pP_ptr->pTmd = pP_ptr[10].pTmd;
            pP_ptr[10].pTmd = pTmp;
            pTmp = pP_ptr->pTmd2;
            pP_ptr->pTmd2 = pP_ptr[10].pTmd2;
            pP_ptr[10].pTmd2 = pTmp;
            pTmp = pP_ptr->pPacket;
            pP_ptr->pPacket = pP_ptr[10].pPacket;
            pP_ptr[10].pPacket = pTmp;
            pTmp = pP_ptr->pPacket2;
            pP_ptr->pPacket2 = pP_ptr[10].pPacket2;
            pP_ptr[10].pPacket2 = pTmp;
        }

        break;

        case 3:
        if ((USHORT)pEm->Timer0-- == 0)
        {
            pEm->Routine_2 = 4;

            EF->K_timer = 0;
            EF->K_seq = 0;
            EF->K_zan = 0;
        }

        if (pEm->Timer0 < 40)
        {
            pP_ptr = pEm->pSin_parts_ptr + 2;
            ((SHORT*)pP_ptr->pSa_dat_head)[6] += pEm->Timer1 * (SCHAR)pEm->Timer2;

            pEm->Timer1 += 5;
            *(SCHAR*)&pEm->Timer2 *= -1;
            Sa_parts_allmv(pEm, pP_ptr);
        }
        break;

        case 4:
        pEm->Parts0_pos_y = 0x1000;
        i = 16;

        pP_ptr = pEm->pSin_parts_ptr;
        do
        {
            pP_ptr->Size_x += 30;
            pP_ptr->Size_y += 10;
            pP_ptr->Size_z += 30;
            if (pP_ptr->Size_z > 0x1000)
            {
                pP_ptr->Be_flg &= ~EM30_PARTS_BE_SHELL_CLOSED;
            }

            pP_ptr++;
        }
        while (--i != 0);

        if (pEm->Move_cnt == 15)
        {
            pP_ptr = pEm->pSin_parts_ptr + 2;
            Sv.vx = 100;
            Sv.vy = 0;
            Sv.vz = -200;
            Esp_call(ESP_BIT(0x00, ESP_TYPE(0, 0), 0x1000), pEm->Cdir_y, &pP_ptr->Workm, &Sv);
            Sv.vy = -200;
            Esp_call(ESP_BIT(0x00, ESP_TYPE(1, 0), 0x1000), pEm->Cdir_y, &pP_ptr->Workm, &Sv);
            Sv.vy = -400;
            Esp_call(ESP_BIT(0x00, ESP_TYPE(0, 0), 0xC18), pEm->Cdir_y, &pP_ptr->Workm, &Sv);
            Sv.vy = -600;
            Esp_call(ESP_BIT(0x00, ESP_TYPE(0, 0), 0x830), pEm->Cdir_y, &pP_ptr->Workm, &Sv);
            Sv.vy = 200;
            Esp_call(ESP_BIT(0x00, ESP_TYPE(1, 0), 0x830), pEm->Cdir_y, &pP_ptr->Workm, &Sv);
        }

        if (pEm->Move_cnt >= 21)
        {
            pP_ptr = pEm->pSin_parts_ptr + 1;
            ((SHORT*)pP_ptr->pSa_dat_head)[6] -= 200;
            if (((SHORT*)pP_ptr->pSa_dat_head)[6] < 0)
            {
                ((SHORT*)pP_ptr->pSa_dat_head)[6] = 0;
            }
            Sa_parts_allmv(pEm, pP_ptr);
            pP_ptr = pEm->pSin_parts_ptr + 2;
            ((SHORT*)pP_ptr->pSa_dat_head)[6] -= 200;
            if (((SHORT*)pP_ptr->pSa_dat_head)[6] < 0)
            {
                ((SHORT*)pP_ptr->pSa_dat_head)[6] = 0;
            }
            Sa_parts_allmv(pEm, pP_ptr);
            pP_ptr = pEm->pSin_parts_ptr + 4;
            ((SHORT*)pP_ptr->pSa_dat_head)[6] -= 200;
            ((SHORT*)pP_ptr->pSa_dat_head)[8] += 200;
            if (((SHORT*)pP_ptr->pSa_dat_head)[6] < 0)
            {
                ((SHORT*)pP_ptr->pSa_dat_head)[6] = 0;
                ((SHORT*)pP_ptr->pSa_dat_head)[8] = 0x1000;
            }
            Sa_parts_allmv(pEm, pP_ptr);
        }

        pP_ptr = pEm->pSin_parts_ptr + 2;
        ((SHORT*)pP_ptr->pSa_dat_head)[6] += pEm->Timer1 * (SCHAR)pEm->Timer2;

        *(SCHAR*)&pEm->Timer2 *= -1;
        Sa_parts_allmv(pEm, pP_ptr);

        pP_ptr = pEm->pSin_parts_ptr + 5;
        ((SHORT*)pP_ptr->pSa_dat_head)[6] -= 100;
        if (((SHORT*)pP_ptr->pSa_dat_head)[6] < 0)
        {
            ((SHORT*)pP_ptr->pSa_dat_head)[6] = 0;
        }
        Sa_parts_allmv(pEm, pP_ptr);
        Sa_parts_offset_allmv(pEm, pP_ptr);

        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x80)))
        {
            pEm->Routine_2 = 5;
            SET_MOVE(pEm, 19, 0, 31);
            pEm->Timer0 = 90;
            pEm->Timer3 = 10;
            EF->Iki_timer = 0;

            pEm->Neck_flg &= ~NECK_FLG_LOCK_BODY_YAW;
        }

        Add_speedXZ(pEm, 0);

        Em30_kuchi_mv(pEm, pEm->pSin_parts_ptr + 3, Em30_kuchi_mv09_01);

        break;

        case 5:
        if ((USHORT)pEm->Timer0-- == 0)
        {
            pEm->Routine_2 = 6;

            Em30_me_tate_d = 0;
            Em30_me_yoko_d = 0;

            EF->K_timer = 0;
            EF->K_seq = 0;
            EF->K_zan = 0;

            EF->Etc_flg |= EM30_EF_IKI;
        }

        pP_ptr = pEm->pSin_parts_ptr + 1;
        ((SHORT*)pP_ptr->pSa_dat_head)[6] = -(SCHAR)Em30_iki[(SCHAR)EF->Iki_timer] * 5;
        Sa_parts_allmv(pEm, pP_ptr);
        pP_ptr = pEm->pSin_parts_ptr + 2;
        ((SHORT*)pP_ptr->pSa_dat_head)[6] = -(SCHAR)Em30_iki[(SCHAR)EF->Iki_timer] * 5;
        Sa_parts_allmv(pEm, pP_ptr);

        if (pEm->Timer1 > 0)
        {
            pP_ptr = pEm->pSin_parts_ptr + 2;
            ((SHORT*)pP_ptr->pSa_dat_head)[6] += pEm->Timer1 * (SCHAR)pEm->Timer2;

            pEm->Timer1 -= 10;
            *(SCHAR*)&pEm->Timer2 *= -1;
            Sa_parts_allmv(pEm, pP_ptr);
        }

        if (pEm->Timer0 < 70)
        {
            pP_ptr = pEm->pSin_parts_ptr + 4;
            ((SHORT*)pP_ptr->pSa_dat_head)[8] -= pEm->Timer3 * 10;

            pEm->Timer3++;
            if (((SHORT*)pP_ptr->pSa_dat_head)[8] < 0)
            {
                ((SHORT*)pP_ptr->pSa_dat_head)[8] = 0;
            }
            Sa_parts_allmv(pEm, pP_ptr);
        }

        if (pEm->Timer0 == 40)
        {
            *(SCHAR*)&Em30_me_tate_d = -10;
            Em30_me_yoko_d = 14;
        }

        if (pEm->Timer0 == 10)
        {
            *(SCHAR*)&Em30_me_tate_d = -10;
            *(SCHAR*)&Em30_me_yoko_d = -14;
        }

        break;

        case 6:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        pEm->Hokan_flg = 0x1C;
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x80));

        if (pEm->Move_cnt == 50)
        {
            pEm->Routine_2 = 7;
            SET_MOVE(pEm, 19, 0, 31);

            EF->K_timer = 0;
            EF->K_seq = 0;
        }

        Add_speedXZ(pEm, 0);
        pP_ptr = pEm->pSin_parts_ptr + 5;
        Sa_parts_offset_allmv(pEm, pP_ptr);
        Em30_kuchi_mv(pEm, pEm->pSin_parts_ptr + 3, Em30_kuchi_mv09);
        break;

        case 7:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x80)))
        {
            *(LONG*)&pEm->Routine_0 = 0x101;
            pEm->Type &= ~EM_TYPE_SCE_FLG;

            EF->Etc_flg &= ~EM30_EF_IKI;
        }

        Add_speedXZ(pEm, 0);

        pP_ptr = pEm->pSin_parts_ptr + 5;
        Sa_parts_offset_allmv(pEm, pP_ptr);

        Em30_kuchi_mv(pEm, pEm->pSin_parts_ptr + 3, Em30_kuchi_mv09);
    }
}

static VOID Em30_mv0a_br(ENEMY_WORK* pEm)
{
}

static VOID Em30_mv0a(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    PARTS_W* pP_ptr;    // part being resized or hidden
    ULONG i;
    LONG lim;    // ground limit used by case 7

    switch (pEm->Routine_2)
    {
        case 0:
        SET_MOVE(pEm, 20, 0, 0);
        pEm->Timer2 = 60;
        pEm->Routine_2 = 1;

        pP_ptr = pEm->pSin_parts_ptr + 18;
        EF->Dm_timer0 = 0;
        EF->Dm_cnt = 0;
        pP_ptr->Timer0 = 0;
        pP_ptr->Timer1 = 0;

        i = 16;
        pP_ptr = pEm->pSin_parts_ptr;
        do
        {
            pP_ptr->Be_flg |= EM30_PARTS_BE_STOWED;
            pP_ptr++;
        }
        while (--i != 0);
        pP_ptr = pEm->pSin_parts_ptr + 4;
        pP_ptr->Be_flg &= ~EM30_PARTS_BE_STOWED;
        pP_ptr = pEm->pSin_parts_ptr + 5;
        pP_ptr->Be_flg &= ~EM30_PARTS_BE_STOWED;
        pP_ptr = pEm->pSin_parts_ptr + 6;
        pP_ptr->Be_flg &= ~EM30_PARTS_BE_STOWED;
        pP_ptr = pEm->pSin_parts_ptr + 10;
        pP_ptr->Be_flg &= ~EM30_PARTS_BE_STOWED;
        pP_ptr = pEm->pSin_parts_ptr + 11;
        pP_ptr->Be_flg &= ~EM30_PARTS_BE_STOWED;
        pP_ptr = pEm->pSin_parts_ptr + 12;
        pP_ptr->Be_flg &= ~EM30_PARTS_BE_STOWED;
        pP_ptr = pEm->pSin_parts_ptr + 13;
        pP_ptr->Be_flg &= ~EM30_PARTS_BE_STOWED;
        pP_ptr = pEm->pSin_parts_ptr + 14;
        pP_ptr->Be_flg &= ~EM30_PARTS_BE_STOWED;
        pP_ptr = pEm->pSin_parts_ptr + 15;
        pP_ptr->Be_flg &= ~EM30_PARTS_BE_STOWED;

        pP_ptr = pEm->pSin_parts_ptr + 4;
        ((SHORT*)pP_ptr->pSa_dat_head)[6] = 0;
        ((SHORT*)pP_ptr->pSa_dat_head)[8] = 0x1000;
        Sa_parts_allmv(pEm, pP_ptr);

        case 1:
        pEm->Spd_x = (SCHAR)pEm->Timer2 >> 2;
        pEm->Spd_z = 0;

        if (pEm->Sce_free0 & 1)
        {
            pEm->Routine_2 = 2;
            pEm->Timer3 = 1;
        }

        break;

        case 2:
        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));

        pP_ptr = pEm->pSin_parts_ptr + 17;
        pP_ptr->Size_z += 0x199;

        ((SHORT*)pP_ptr->pSa_dat_head)[6] = 0x1000 - pEm->Timer3 * 0x1000;
        ((SHORT*)pP_ptr->pSa_dat_head)[8] = pEm->Timer3 * 0x1000;
        Sa_parts_allmv(pEm, pP_ptr);

        pEm->Timer3++;
        pEm->Timer3 &= 1;

        break;

        case 3:
        pEm->Timer0 = 45;
        pEm->Routine_2 = 4;

        pEm->Timer1 = 0x80;
        pEm->Timer2 = 6;

        pEm->Timer0 = 0;

        case 4:
        pP_ptr = pEm->pSin_parts_ptr + 17;

        ((SHORT*)pP_ptr->pSa_dat_head)[6] -= pEm->Timer1;
        Sa_parts_allmv(pEm, pP_ptr);
        {
            CHAR _t2 = pEm->Timer2; // Timer2 before the decrement, for the zero test
            pEm->Timer2 = _t2 - 1;
            if (_t2 == 0)
            {
                pEm->Timer2 = 6;
                pEm->Timer1 *= -1;
            }
        }

        if ((USHORT)pEm->Timer0-- == 0)
        {
            pEm->Routine_2 = 5;
            pEm->Timer0 = 0;
        }

        break;

        case 5:
        pP_ptr = pEm->pSin_parts_ptr + 17;

        if (pEm->Timer0 >= 16)
        {
            pP_ptr->Size_z += 20;
            ((SHORT*)pP_ptr->pSa_dat_head)[6] -= 0x200;
            Sa_parts_allmv(pEm, pP_ptr);
        }
        else
        {
            ((SHORT*)pP_ptr->pSa_dat_head)[6] += 0x100;
            Sa_parts_allmv(pEm, pP_ptr);
            pP_ptr->Size_z -= 20;
        }
        if ((USHORT)pEm->Timer0-- == 0)
        {
            pEm->Routine_2 = 6;
            pEm->Timer0 = 30;
            pEm->Timer1 = 0;

            pP_ptr = pEm->pSin_parts_ptr + 18;
            EF->Dm_timer0 = 1;
            EF->Dm_cnt = 0;
            pP_ptr->Timer0 = 0;
            pP_ptr->Timer1 = 0;
        }

        break;

        case 6:
        pP_ptr = pEm->pSin_parts_ptr + 17;
        ((SHORT*)pP_ptr->pSa_dat_head)[8] += 0x100;
        Sa_parts_allmv(pEm, pP_ptr);

        pP_ptr->Cdir_x += pEm->Timer1;
        pEm->Timer1 += 3;
        if (pEm->Timer0 < 5)
        {
            pEm->Timer1 -= 6;
        }

        RotMatrix(&pP_ptr->Cdir_x, pP_ptr->M);

        if ((USHORT)pEm->Timer0-- == 0)
        {
            pP_ptr = pEm->pSin_parts_ptr + 17;
            pP_ptr->Be_flg |= 0x8040;

            pP_ptr->Cdir_x = 600;
            pP_ptr->Cdir_y = 0;
            pP_ptr->Cdir_z = 0x400;
            RotMatrix(&pP_ptr->Cdir_x, pP_ptr->M);
            MulMatrix(&pP_ptr->Workm, (MATRIX*)pP_ptr->M);

            pP_ptr->Workm.t[0] = -0x3543;
            pP_ptr->Workm.t[2] = -0x4450;
            pEm->Timer3 = 1;

            if (G.pEnemy[2]->Id == 0x44)
            {
                pP_ptr->Workm.t[0] = -0x51BA;
                pP_ptr->Workm.t[2] = -0x61BC;
                pEm->Timer3 = 0;
            }

            pEm->Routine_2 = 7;
            pEm->Timer0 = 30;
            pEm->Timer2 = 3;

            SET_MOVE(pEm, 0, 0, 31);
            if (pEm->Timer3)
            {
                pP_ptr->Workm.t[1] -= 2000;
            }
        }

        break;

        case 7:
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x80));

        pP_ptr = pEm->pSin_parts_ptr + 17;
        pP_ptr->Cdir_x = pEm->Timer1;
        pP_ptr->Cdir_y = 0;
        pP_ptr->Cdir_z = 0;
        pEm->Timer1 -= 2;
        RotMatrix(&pP_ptr->Cdir_x, pP_ptr->M);
        MulMatrix2((MATRIX*)pP_ptr->M, &pP_ptr->Workm);

        pP_ptr->Workm.t[1] += pEm->Timer0;
        pEm->Timer0 += 9;
        lim = pEm->Timer3 ? 150 : 0;
        if (pP_ptr->Workm.t[1] > lim)
        {
            pP_ptr->Workm.t[1] = lim;
            pEm->Timer0 >>= 3;
            pEm->Timer0 *= -1;
            {
                CHAR _t2 = pEm->Timer2; // Timer2 before the decrement, for the zero test
                pEm->Timer2 = _t2 - 1;
                if (_t2 == 0)
                {
                    pEm->Routine_2 = 8;
                    pEm->Timer0 = 8;

                    SET_MOVE(pEm, 1, 0, 31);

                    pEm->Timer3 = 0;
                    pEm->Timer2 = 0;
                }
            }

            ((SHORT*)pP_ptr->pSa_dat_head)[8] -= 0x100;
        }
        ((SHORT*)pP_ptr->pSa_dat_head)[8] -= 0x100;
        Sa_parts_allmv(pEm, pP_ptr);

        pEm->Spd_x = -20;
        pEm->Spd_z = 0;
        Add_speedXZ(pEm, 0);

        break;

        case 8:
        pP_ptr = pEm->pSin_parts_ptr + 17;
        if ((USHORT)pEm->Timer0-- == 0)
        {
            pEm->Routine_2 = 9;
            pEm->Timer0 = 8;
        }
        ((SHORT*)pP_ptr->pSa_dat_head)[8] += 0x40;
        Sa_parts_allmv(pEm, pP_ptr);

        if (pEm->Sce_free0 & 2)
        {
            pP_ptr = pEm->pSin_parts_ptr + 4;
            ((SHORT*)pP_ptr->pSa_dat_head)[8] -= pEm->Timer3 * 10;
            if (pEm->Timer3 < 90)
            {
                pEm->Timer3++;
            }
            if (((SHORT*)pP_ptr->pSa_dat_head)[8] < 0)
            {
                ((SHORT*)pP_ptr->pSa_dat_head)[8] = 0;
            }

            Sa_parts_allmv(pEm, pP_ptr);
        }

        if (pEm->Sce_free0 & 4)
        {
            Spd_get(pEm, Kan, Seq, JOINT_FWD);
            Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x80));
            Add_speedXZ(pEm, 0);
        }

        break;

        case 9:
        pP_ptr = pEm->pSin_parts_ptr + 17;
        ((SHORT*)pP_ptr->pSa_dat_head)[8] -= 0x40;
        if ((USHORT)pEm->Timer0-- == 0)
        {
            pEm->Routine_2 = 8;
            pEm->Timer0 = 8;
        }
        Sa_parts_allmv(pEm, pP_ptr);

        if (pEm->Sce_free0 & 2)
        {
            pP_ptr = pEm->pSin_parts_ptr + 4;
            ((SHORT*)pP_ptr->pSa_dat_head)[8] -= pEm->Timer3 * 10;
            if (pEm->Timer3 < 90)
            {
                pEm->Timer3++;
            }
            if (((SHORT*)pP_ptr->pSa_dat_head)[8] < 0)
            {
                ((SHORT*)pP_ptr->pSa_dat_head)[8] = 0;
            }

            Sa_parts_allmv(pEm, pP_ptr);
        }

        if (pEm->Sce_free0 & 4)
        {
            Spd_get(pEm, Kan, Seq, JOINT_FWD);
            Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x80));
            Add_speedXZ(pEm, 0);
        }
    }

    if (pEm->Sce_free0 & 0x20)
    {
        *(SCHAR*)&Em30_me_tate_d = -10;
        Em30_me_yoko_d = 14;
    }
    if (pEm->Sce_free0 & 0x40)
    {
        *(SCHAR*)&Em30_me_tate_d = -10;
        *(SCHAR*)&Em30_me_yoko_d = -14;
    }
    if (pEm->Sce_free0 & 0x80)
    {
        Em30_me_tate_d = 0;
        Em30_me_yoko_d = 0;
    }

    if (pEm->Sce_free0 & 0x100)
    {
        pP_ptr = pEm->pSin_parts_ptr + 4;
        ((SHORT*)pP_ptr->pSa_dat_head)[8] += (SCHAR)pEm->Timer2 * 10;
        if ((SCHAR)pEm->Timer2 < 90)
        {
            pEm->Timer2++;
        }
        if (((SHORT*)pP_ptr->pSa_dat_head)[8] > 0x1000)
        {
            ((SHORT*)pP_ptr->pSa_dat_head)[8] = 0x1000;
        }

        Sa_parts_allmv(pEm, pP_ptr);
    }

    Em30_san(pEm, pEm->pSin_parts_ptr + 18);

    pP_ptr = pEm->pSin_parts_ptr + 1;
    ((SHORT*)pP_ptr->pSa_dat_head)[6] = 0x1000 - (SCHAR)Em30_iki[(SCHAR)EF->Iki_timer] * 5;
    Sa_parts_allmv(pEm, pP_ptr);
    pP_ptr = pEm->pSin_parts_ptr + 2;
    ((SHORT*)pP_ptr->pSa_dat_head)[6] = 0x1000 - (SCHAR)Em30_iki[(SCHAR)EF->Iki_timer] * 5;
    Sa_parts_allmv(pEm, pP_ptr);
}

static VOID Em30_san(ENEMY_WORK* pEm, PARTS_W* pP_ptr)
{
    Em30_san_tbl[EF->Dm_timer0](pEm, pP_ptr);
}

static VOID Em30_san_mv00(ENEMY_WORK* pEm, PARTS_W* pP_ptr)
{
    pP_ptr->Be_flg |= EM30_PARTS_BE_STOWED;
}

static VOID Em30_san_mv01(ENEMY_WORK* pEm, PARTS_W* pP_ptr)
{
    SVECTOR Sv;    // Esp_call offset applied to the part matrix

    switch (EF->Dm_cnt)
    {
        case 0:
        pP_ptr->Timer0 = 0x1000;
        EF->Dm_cnt = 1;
        pP_ptr->Timer2 = 1;
        pP_ptr->Timer3 = (Rnd() & 3) + 1;

        pP_ptr->Be_flg &= ~EM30_PARTS_BE_STOWED;

        pP_ptr->Timer1 = 30;

        // Timer1 is declared SCHAR; both checks below read it through a UCHAR
        // cast and decrement separately, rather than testing "Timer1-- == 0"
        // directly, to match this field's unsigned comparison here
        case 1:
        {
            UCHAR old_t1 = *(UCHAR*)&pP_ptr->Timer1; // Timer1 before the decrement, for the zero test
            pP_ptr->Timer1 = old_t1 - 1;
            if (old_t1 == 0)
            {
                EF->Dm_cnt = 2;
                pP_ptr->Timer1 = 60;
            }
        }

        break;

        case 2:
        {
            UCHAR old_t1 = *(UCHAR*)&pP_ptr->Timer1; // Timer1 before the decrement, for the zero test
            pP_ptr->Size_x -= 20;
            pP_ptr->Timer1 = old_t1 - 1;
            if (old_t1 == 0)
            {
                EF->Dm_cnt = 3;
            }
        }

        break;

        case 3:
        pP_ptr->Size_x -= 0x200;
        if (pP_ptr->Size_x < 0)
        {
            EF->Dm_cnt = 4;
            pP_ptr->Be_flg |= EM30_PARTS_BE_STOWED;
        }

        break;
        case 4:
        break;
    }

    ((SHORT*)pP_ptr->pSa_dat_head)[6] = 0x1000 - pP_ptr->Timer0;
    ((SHORT*)pP_ptr->pSa_dat_head)[8] = pP_ptr->Timer0;
    Sa_parts_allmv(pEm, pP_ptr);
    // Timer2 is plain CHAR (default unsigned); this multiply and the two below
    // read it through an SCHAR cast to get a signed value
    pP_ptr->Timer0 += *(SCHAR*)&pP_ptr->Timer2 * 0x400;

    Sv.vx = 16;
    Sv.vy = 0x70;
    Sv.vz = 0;

    if (EF->Dm_cnt < 4)
    {
        if ((USHORT)pP_ptr->Timer3-- == 0)
        {
            *(SCHAR*)&pP_ptr->Timer2 *= -1;
            pP_ptr->Timer3 = (Rnd() & 3) + 1;
            Esp_call(ESP_BIT(0x00, ESP_TYPE(4, 2), Rnd() + 0xDDC), 0, &pP_ptr->Workm, &Sv);
        }

        if (pP_ptr->Timer0 < 0)
        {
            pP_ptr->Timer2 = 1;
            pP_ptr->Timer3 = (Rnd() & 3) + 1;
            pP_ptr->Timer0 += *(SCHAR*)&pP_ptr->Timer2 * 0x400;
            // see above
            Esp_call(ESP_BIT(0x00, ESP_TYPE(4, 2), Rnd() + 0xDDC), 0, &pP_ptr->Workm, &Sv);
        }

        if (pP_ptr->Timer0 > 0x1000)
        {
            *(SCHAR*)&pP_ptr->Timer2 = -1;
            pP_ptr->Timer3 = (Rnd() & 3) + 1;
            pP_ptr->Timer0 += *(SCHAR*)&pP_ptr->Timer2 * 0x400;
            // see above
            Esp_call(ESP_BIT(0x00, ESP_TYPE(4, 2), Rnd() + 0xDDC), 0, &pP_ptr->Workm, &Sv);
        }
    }
}

static VOID Em30_san_mv02(ENEMY_WORK* pEm, PARTS_W* pP_ptr)
{
}

static VOID Em30_mv0b_br(ENEMY_WORK* pEm)
{
}

static VOID Em30_mv0b(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    PARTS_W* pP_ptr;    // part (1, then 2) driven by the breathing table

    switch (pEm->Routine_2)
    {
        case 0:
        SET_MOVE(pEm, 1, 0, 31);
        pEm->Timer0 = 60;
        pEm->Neck_flg = 0;

        if (pEm->Sce_free0 & 1)
        {
            pEm->Routine_2 = 1;
        }

        break;

        case 1:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x80));
        Add_speedXZ(pEm, 0);

        if (pEm->Sce_free0 & 2)
        {
            pEm->Routine_2 = 2;
        }

        break;

        case 2:
        SET_MOVE(pEm, 0, 0, 31);
        pEm->Routine_2 = 3;

        case 3:
        Kan = (ULONG)pEm->pRoom_kan_t_ptr;
        Seq = (ULONG)pEm->pRoom_seq_t_ptr;
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x80));
        Add_speedXZ(pEm, 0);

        if (pEm->Sce_free0 & 4)
        {
            pEm->Routine_2 = 4;
        }

        break;

        case 4:
        SET_MOVE(pEm, 1, 0, 31);
        pEm->Timer0 = 60;
        pEm->Routine_2 = 5;

        case 5:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x80));
        Add_speedXZ(pEm, 0);
    }

    pP_ptr = pEm->pSin_parts_ptr + 1;
    ((SHORT*)pP_ptr->pSa_dat_head)[6] = 0x1000 - (SCHAR)Em30_iki[(SCHAR)EF->Iki_timer] * 5;
    Sa_parts_allmv(pEm, pP_ptr);
    pP_ptr = pEm->pSin_parts_ptr + 2;
    ((SHORT*)pP_ptr->pSa_dat_head)[6] = 0x1000 - (SCHAR)Em30_iki[(SCHAR)EF->Iki_timer] * 5;
    Sa_parts_allmv(pEm, pP_ptr);
}

static VOID Em30_mv0c_br(ENEMY_WORK* pEm)
{
}

static VOID Em30_mv0c(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    PARTS_W* pP_ptr;    // part being hidden or resized
    ULONG i;

    switch (pEm->Routine_2)
    {
        case 0:
        SET_MOVE(pEm, 1, 0, 31);
        pEm->Timer0 = 60;
        pEm->Neck_flg = 0;

        pEm->Timer3 = 0;
        pEm->Timer2 = 0;

        if (pEm->Sce_free0 & 1)
        {
            pEm->Routine_2 = 1;
        }

        i = 16;
        pP_ptr = pEm->pSin_parts_ptr;
        do
        {
            pP_ptr->Be_flg |= EM30_PARTS_BE_STOWED;
            pP_ptr++;
        }
        while (--i != 0);
        pP_ptr = pEm->pSin_parts_ptr + 4;
        pP_ptr->Be_flg &= ~EM30_PARTS_BE_STOWED;
        pP_ptr = pEm->pSin_parts_ptr + 5;
        pP_ptr->Be_flg &= ~EM30_PARTS_BE_STOWED;
        pP_ptr = pEm->pSin_parts_ptr + 6;
        pP_ptr->Be_flg &= ~EM30_PARTS_BE_STOWED;
        pP_ptr = pEm->pSin_parts_ptr + 10;
        pP_ptr->Be_flg &= ~EM30_PARTS_BE_STOWED;
        pP_ptr = pEm->pSin_parts_ptr + 11;
        pP_ptr->Be_flg &= ~EM30_PARTS_BE_STOWED;
        pP_ptr = pEm->pSin_parts_ptr + 12;
        pP_ptr->Be_flg &= ~EM30_PARTS_BE_STOWED;
        pP_ptr = pEm->pSin_parts_ptr + 13;
        pP_ptr->Be_flg &= ~EM30_PARTS_BE_STOWED;
        pP_ptr = pEm->pSin_parts_ptr + 14;
        pP_ptr->Be_flg &= ~EM30_PARTS_BE_STOWED;
        pP_ptr = pEm->pSin_parts_ptr + 15;
        pP_ptr->Be_flg &= ~EM30_PARTS_BE_STOWED;

        pP_ptr = pEm->pSin_parts_ptr + 4;
        ((SHORT*)pP_ptr->pSa_dat_head)[6] = 0;
        ((SHORT*)pP_ptr->pSa_dat_head)[8] = 0x1000;
        Sa_parts_allmv(pEm, pP_ptr);

        break;

        case 1:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x80));
        Add_speedXZ(pEm, 0);

        if (pEm->Sce_free0 & 2)
        {
            pEm->Routine_2 = 2;
        }

        break;

        case 2:
        SET_MOVE(pEm, 0, 0, 31);
        pEm->Routine_2 = 3;

        case 3:
        Kan = (ULONG)pEm->pRoom_kan_t_ptr;
        Seq = (ULONG)pEm->pRoom_seq_t_ptr;
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x80));
        Add_speedXZ(pEm, 0);

        break;

        case 4:
        SET_MOVE(pEm, 1, 0, 31);
        pEm->Timer0 = 60;

        if (pEm->Sce_free0 & 4)
        {
            pEm->Routine_2 = 5;
        }

        break;

        case 5:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x80));
        Add_speedXZ(pEm, 0);

        if (pEm->Sce_free0 & 0x10)
        {
            pEm->Routine_2 = 6;
            SET_MOVE(pEm, 0, 0, 0);
            Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x80));
        }

        break;

        case 6:
        break;
    }

    if (pEm->Sce_free0 & 8)
    {
        pP_ptr = pEm->pSin_parts_ptr + 4;
        ((SHORT*)pP_ptr->pSa_dat_head)[8] -= pEm->Timer3 * 10;
        if (pEm->Timer3 < 90)
        {
            pEm->Timer3++;
        }
        if (((SHORT*)pP_ptr->pSa_dat_head)[8] < 0)
        {
            ((SHORT*)pP_ptr->pSa_dat_head)[8] = 0;
        }

        Sa_parts_allmv(pEm, pP_ptr);
    }

    if (pEm->Sce_free0 & 0x20)
    {
        *(SCHAR*)&Em30_me_tate_d = -10;
        Em30_me_yoko_d = 14;
    }
    if (pEm->Sce_free0 & 0x40)
    {
        *(SCHAR*)&Em30_me_tate_d = -10;
        *(SCHAR*)&Em30_me_yoko_d = -14;
    }
    if (pEm->Sce_free0 & 0x80)
    {
        Em30_me_tate_d = 0;
        Em30_me_yoko_d = 0;
    }

    if (pEm->Sce_free0 & 0x100)
    {
        pP_ptr = pEm->pSin_parts_ptr + 4;
        ((SHORT*)pP_ptr->pSa_dat_head)[8] += (SCHAR)pEm->Timer2 * 10;
        if ((SCHAR)pEm->Timer2 < 90)
        {
            pEm->Timer2++;
        }
        if (((SHORT*)pP_ptr->pSa_dat_head)[8] > 0x1000)
        {
            ((SHORT*)pP_ptr->pSa_dat_head)[8] = 0x1000;
        }

        Sa_parts_allmv(pEm, pP_ptr);
    }

    pP_ptr = pEm->pSin_parts_ptr + 1;
    ((SHORT*)pP_ptr->pSa_dat_head)[6] = 0x1000 - (SCHAR)Em30_iki[(SCHAR)EF->Iki_timer] * 5;
    Sa_parts_allmv(pEm, pP_ptr);
    pP_ptr = pEm->pSin_parts_ptr + 2;
    ((SHORT*)pP_ptr->pSa_dat_head)[6] = 0x1000 - (SCHAR)Em30_iki[(SCHAR)EF->Iki_timer] * 5;
    Sa_parts_allmv(pEm, pP_ptr);
}

static VOID Em30_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    SVECTOR Sv;    // hit-effect offset; direction-rotated, then moved to part 1's position
    MATRIX M;    // rotation matrix of the player-facing yaw Dir
    PARTS_W* pP_ptr;    // part 1, anchor for the hit-effect position
    SHORT Dir;    // direction from the enemy to the player

    if (pEm->Routine_2 == 0)
    {
        pP_ptr = pEm->pSin_parts_ptr + 1;
        Dir = Direction_ck(pEm->Pos_x, pEm->Pos_z, G.Player.Pos_x, G.Player.Pos_z);

        Sv.vx = 0;
        Sv.vy = Dir;
        Sv.vz = 0;
        RotMatrix(&Sv, &M);
        Sv.vx = 100;
        Sv.vy = 0x100 - Rnd() * 2;
        Sv.vz = 0x80 - Rnd();
        if (pEm->Damage_no % 3 == 0)
        {
            Sv.vx = 100;
            Sv.vy = 0x3BC - Rnd() * 2;
        }
        ApplyMatrixSV(&M, &Sv, &Sv);
        Sv.vx += pP_ptr->Workm.t[0];
        Sv.vy += pP_ptr->Workm.t[1];
        Sv.vz += pP_ptr->Workm.t[2];

        if (pEm->Routine_1 != ITEM_16)
        {
            Esp_call(ESP_BIT(0x00, ESP_TYPE(1, 0), (Rnd() * 8) + 0x17D0), Dir, &GsIDMATRIX, &Sv);
            Sv.vy += 0x40 - (Rnd() & 0x3F);
            Esp_call(ESP_BIT(0x00, ESP_TYPE(0, 0), (Rnd() * 8) + 0x17D0), Dir, &GsIDMATRIX, &Sv);
            if (pEm->Routine_1 != ITEM_01)
            {
                Snd_se_enem(8, pEm);
            }
        }

        EF->Me_r_0 = 1;
        EF->Me_r_1 = 0;

        if (pEm->Damage_no < 3)
        {
            if (pEm->Routine_1 == ITEM_09)
            {
                Em30_bomdm(pEm);
            }

            if (pEm->Routine_1 == ITEM_17)    // damage type 17
            {
                Em30_dm_type17(pEm);
            }

            if (pEm->Routine_1 == ITEM_10)
            {
                Em30_firedm(pEm);
            }

            if (pEm->Routine_1 == ITEM_11)
            {
                Em30_ryudm(pEm);
            }
        }

        if (pEm->Routine_1 == ITEM_16 && !EF->Fire_c)
        {
            Em30_firedm(pEm);
            EF->Fire_c = 45;
        }

        if (pEm->Routine_1 == ITEM_05 || pEm->Routine_1 == ITEM_06)
        {
            EF->Mg_rout0 = 1;
        }

        if (pEm->Routine_1 == ITEM_14)
        {
            Em30_spdm(pEm);
        }

        if (!(EF->Etc_flg & EM30_EF_LOW_LIFE) && pEm->Life < 200)
        {
            EF->Dm_cnt = 50;
            EF->Etc_flg |= EM30_EF_LOW_LIFE;
        }

        if (EF->Etc_flg & EM30_EF_DM00)
        {
            // restore the routine, then the dm00 tail
            *(LONG*)&pEm->Routine_0 = pEm->Tmp_routine;
            Em30_dm00(pEm, Kan, Seq);
            return;
        }

        if (!(EF->Etc_flg & EM30_EF_IKARI))
        {
            if (pEm->Routine_1 == ITEM_09)
            {
                EF->Dm_cnt += Em30_Dm_cnt[pEm->Routine_1 - 1] >> 1;
                if (pEm->Damage_no < 3)
                {
                    EF->Dm_cnt += Em30_Dm_cnt[pEm->Routine_1 - 1] >> 1;
                }
            }
            else
            {
                EF->Dm_cnt += Em30_Dm_cnt[pEm->Routine_1 - 1];
            }

            if (!(EF->Etc_flg & EM30_EF_DM_HIT))
            {
                EF->Etc_flg |= EM30_EF_DM_HIT;
                EF->Dm_timer0 = 15;
            }
        }

        if (EF->Dm_cnt < 12)
        {
            *(LONG*)&pEm->Routine_0 = pEm->Tmp_routine;
            Em30_Move(pEm, Kan, Seq);
            return;
        }
        EF->Dm_cnt = 0;
        EF->Dm_timer0 = 0;
        EF->Etc_flg &= ~EM30_EF_DM_HIT;
    }

    Em30_dm00(pEm, Kan, Seq);
}

static VOID Em30_dm00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
        case 0:
        SET_MOVE(pEm, 10 - Cdir_ck(pEm, &G.Player), 0, 3);
        pEm->Routine_2 = 1;

        EF->Etc_flg |= EM30_EF_DM00;
        if (pEm->Routine_1 == ITEM_11)
        {
            Snd_se_enem(0, pEm);
        }

        case 1:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x400)))
        {
            *(LONG*)&pEm->Routine_0 = 0x801;
            pEm->Damage_cnt &= 0x7F;
            EF->Etc_flg &= ~EM30_EF_DM00;
            Snd_se_enem(7, pEm);
        }
        Add_speedXZ(pEm, 0);
    }
}

static VOID Em30_firedm(ENEMY_WORK* pEm)
{
    PARTS_W* pP_ptr;    // part whose matrix anchors each Esp_call

    pP_ptr = pEm->pSin_parts_ptr;
    Esp_call(ESP_BIT(0x05, ESP_TYPE(4, 0), (Rnd() * 4) + 0x17D0), pEm->Cdir_y, &pP_ptr[2].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    Esp_call(ESP_BIT(0x05, ESP_TYPE(4, 0), (Rnd() * 4) + 0x1FA0), pEm->Cdir_y, &pP_ptr->Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    Esp_call(ESP_BIT(0x05, ESP_TYPE(4, 0), (Rnd() * 4) + 0x1000), pEm->Cdir_y, &pP_ptr[5].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    Esp_call(ESP_BIT(0x05, ESP_TYPE(4, 0), (Rnd() * 4) + 0x1000), pEm->Cdir_y, &pP_ptr[15].Workm, 0);
}

static VOID Em30_ryudm(ENEMY_WORK* pEm)
{
    PARTS_W* pP_ptr;    // part whose matrix anchors each Esp_call

    pP_ptr = pEm->pSin_parts_ptr;
    Esp_call(ESP_BIT(0x04, ESP_TYPE(7, 1), (Rnd() * 4) + 0x17D0), pEm->Cdir_y, &pP_ptr[2].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    Esp_call(ESP_BIT(0x04, ESP_TYPE(7, 1), (Rnd() * 4) + 0x1FA0), pEm->Cdir_y, &pP_ptr->Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    Esp_call(ESP_BIT(0x04, ESP_TYPE(7, 1), (Rnd() * 4) + 0x1000), pEm->Cdir_y, &pP_ptr[5].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    Esp_call(ESP_BIT(0x04, ESP_TYPE(7, 1), (Rnd() * 4) + 0x1000), pEm->Cdir_y, &pP_ptr[15].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    Esp_call(ESP_BIT(0x04, ESP_TYPE(7, 1), (Rnd() * 4) + 0x17D0), pEm->Cdir_y, &pP_ptr[10].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    Esp_call(ESP_BIT(0x04, ESP_TYPE(7, 1), (Rnd() * 4) + 0x1000), pEm->Cdir_y, &pP_ptr[3].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    Esp_call(ESP_BIT(0x04, ESP_TYPE(7, 1), (Rnd() * 4) + 0x1000), pEm->Cdir_y, &pP_ptr[3].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    Esp_call(ESP_BIT(0x04, ESP_TYPE(7, 1), (Rnd() * 4) + 0x1000), pEm->Cdir_y, &pP_ptr[7].Workm, 0);
}

static VOID Em30_bomdm(ENEMY_WORK* pEm)
{
    PARTS_W* pP_ptr;    // part whose matrix anchors each Esp_call

    pP_ptr = pEm->pSin_parts_ptr;
    Esp_call(ESP_BIT(0x05, ESP_TYPE(4, 0), (Rnd() * 4) + 0x1000), pEm->Cdir_y, &pP_ptr[2].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    Esp_call(ESP_BIT(0x05, ESP_TYPE(4, 0), (Rnd() * 4) + 0x13E8), pEm->Cdir_y, &pP_ptr->Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    Esp_call(ESP_BIT(0x05, ESP_TYPE(4, 0), (Rnd() * 4) + 0x830), pEm->Cdir_y, &pP_ptr[15].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    Esp_call(ESP_BIT(0x04, ESP_TYPE(7, 1), (Rnd() * 4) + 0x1000), pEm->Cdir_y, &pP_ptr[2].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    Esp_call(ESP_BIT(0x04, ESP_TYPE(7, 1), (Rnd() * 4) + 0x830), pEm->Cdir_y, &pP_ptr->Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    Esp_call(ESP_BIT(0x04, ESP_TYPE(7, 1), (Rnd() * 4) + 0x448), pEm->Cdir_y, &pP_ptr[15].Workm, 0);
}

static VOID Em30_dm_type17(ENEMY_WORK* pEm)
{
    PARTS_W* pP_ptr;    // part whose matrix anchors each Esp_call

    pP_ptr = pEm->pSin_parts_ptr;
    Esp_call(ESP_BIT(0x05, ESP_TYPE(4, 0), (Rnd() * 4) + 0x3AF8), pEm->Cdir_y, &pP_ptr[2].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    Esp_call(ESP_BIT(0x05, ESP_TYPE(4, 0), (Rnd() * 4) + 0x2770), pEm->Cdir_y, &pP_ptr->Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    Esp_call(ESP_BIT(0x05, ESP_TYPE(4, 0), (Rnd() * 4) + 0x1FA0), pEm->Cdir_y, &pP_ptr[1].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    Esp_call(ESP_BIT(0x05, ESP_TYPE(4, 0), (Rnd() * 4) + 0x1FA0), pEm->Cdir_y, &pP_ptr[3].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    Esp_call(ESP_BIT(0x05, ESP_TYPE(4, 0), (Rnd() * 4) + 0x1FA0), pEm->Cdir_y, &pP_ptr[5].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    Esp_call(ESP_BIT(0x05, ESP_TYPE(4, 0), (Rnd() * 4) + 0x1FA0), pEm->Cdir_y, &pP_ptr[8].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    Esp_call(ESP_BIT(0x04, ESP_TYPE(7, 1), (Rnd() * 4) + 0x17D0), pEm->Cdir_y, &pP_ptr[2].Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr;
    Esp_call(ESP_BIT(0x04, ESP_TYPE(7, 1), (Rnd() * 4) + 0x17D0), pEm->Cdir_y, &pP_ptr->Workm, 0);
}

static VOID Em30_spdm(ENEMY_WORK* pEm)
{
    SVECTOR Sv;    // Esp_call offset, re-randomised for each of the first seven calls
    PARTS_W* pP_ptr;    // part whose matrix anchors each Esp_call

    pP_ptr = pEm->pSin_parts_ptr;
    Sv.vx = 0x80 - Rnd();
    Sv.vy = -0x1D8 - Rnd();
    Sv.vz = 0x80 - Rnd();
    Esp_call(ESP_BIT(0x06, ESP_TYPE(0, 0), (Rnd() * 8) + 0x17D0), pEm->Cdir_y, &pP_ptr[2].Workm, &Sv);
    pP_ptr = pEm->pSin_parts_ptr;
    Sv.vx = 0x80 - Rnd();
    Sv.vy = 0x80 - Rnd();
    Sv.vz = 0x80 - Rnd();
    Esp_call(ESP_BIT(0x06, ESP_TYPE(0, 0), (Rnd() * 8) + 0x17D0), pEm->Cdir_y, &pP_ptr[2].Workm, &Sv);

    pP_ptr = pEm->pSin_parts_ptr;
    Sv.vx = 0x80 - Rnd();
    Sv.vy = 0x80 - Rnd();
    Sv.vz = 0x80 - Rnd();
    Esp_call(ESP_BIT(0x06, ESP_TYPE(0, 0), (Rnd() * 8) + 0x1BB8), pEm->Cdir_y, &pP_ptr->Workm, &Sv);
    pP_ptr = pEm->pSin_parts_ptr;
    Sv.vx = 0x80 - Rnd();
    Sv.vy = 0x80 - Rnd();
    Sv.vz = 0x80 - Rnd();
    Esp_call(ESP_BIT(0x06, ESP_TYPE(0, 0), (Rnd() * 8) + 0x1BB8), pEm->Cdir_y, &pP_ptr[1].Workm, &Sv);

    pP_ptr = pEm->pSin_parts_ptr;
    Sv.vx = 0x80 - Rnd();
    Sv.vy = 0x80 - Rnd();
    Sv.vz = 0x80 - Rnd();
    Esp_call(ESP_BIT(0x06, ESP_TYPE(0, 0), (Rnd() * 8) + 0x13E8), pEm->Cdir_y, &pP_ptr[13].Workm, &Sv);

    pP_ptr = pEm->pSin_parts_ptr;
    Sv.vx = 0x80 - Rnd();
    Sv.vy = 0x80 - Rnd();
    Sv.vz = 0x80 - Rnd();
    Esp_call(ESP_BIT(0x06, ESP_TYPE(0, 0), (Rnd() * 8) + 0x13E8), pEm->Cdir_y, &pP_ptr[7].Workm, &Sv);

    pP_ptr = pEm->pSin_parts_ptr;
    Sv.vx = 0x80 - Rnd();
    Sv.vy = 0x80 - Rnd();
    Sv.vz = 0x80 - Rnd();
    Esp_call(ESP_BIT(0x06, ESP_TYPE(0, 0), (Rnd() * 8) + 0x13E8), pEm->Cdir_y, &pP_ptr[4].Workm, &Sv);

    pP_ptr = pEm->pSin_parts_ptr + 1;
    Esp_call(ESP_BIT(0x04, ESP_TYPE(7, 1), (Rnd() * 4) + 0x1000), pEm->Cdir_y, &pP_ptr->Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr + 10;
    Esp_call(ESP_BIT(0x04, ESP_TYPE(7, 1), (Rnd() * 4) + 0x1000), pEm->Cdir_y, &pP_ptr->Workm, 0);
    pP_ptr = pEm->pSin_parts_ptr + 4;
    Esp_call(ESP_BIT(0x04, ESP_TYPE(7, 1), (Rnd() * 4) + 0x1000), pEm->Cdir_y, &pP_ptr->Workm, 0);
}

static VOID Em30_mgdm(ENEMY_WORK* pEm)
{
    SVECTOR Sv0;    // running world position of the current spray effect
    SVECTOR Sv1;    // base offset of the spray line (grows with Mg_timer0)
    SVECTOR Sv2;    // per-step advance of the spray line along the yaw
    MATRIX M;    // rotation matrix of the spray yaw (Mg_dir)
    PARTS_W* pP_ptr;    // part 2, anchor for the spray height
    SHORT Dir;    // spray yaw (copy of Mg_dir)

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

        Sv0.vx = -((SCHAR)EF->Mg_timer0 * 100);
        Sv0.vy = 200;
        ApplyMatrixSV(&M, &Sv0, &Sv1);

        Sv0.vx = -100;
        Sv0.vy = -500;
        Sv0.vz = 0;

        if (pEm->Damage_no % 3 == 0)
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

        if (*(SCHAR*)&EF->Mg_timer0 == 1)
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

        if ((SCHAR)EF->Mg_timer0++ > 16)
        {
            EF->Mg_rout0 = 0;
        }
        case 0:
        break;
    }
}

static VOID Em30_dm01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
}

static VOID Em30_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    SVECTOR Sv;    // hit-effect offset; direction-rotated, then moved to part 1's position
    MATRIX M;    // rotation matrix of the player-facing yaw Dir
    PARTS_W* pP_ptr;    // part 1, anchor for the hit-effect position
    SHORT Dir;    // direction from the enemy to the player

    if ((EF->Etc_flg & EM30_EF_DIE_FX) && pEm->Routine_2 == 0)
    {
        pP_ptr = pEm->pSin_parts_ptr + 1;
        Dir = Direction_ck(pEm->Pos_x, pEm->Pos_z, G.Player.Pos_x, G.Player.Pos_z);

        Sv.vx = 0;
        Sv.vy = Dir;
        Sv.vz = 0;
        RotMatrix(&Sv, &M);
        Sv.vx = 100;
        Sv.vy = 0x100 - Rnd() * 2;
        Sv.vz = 0x80 - Rnd();
        if (pEm->Damage_no % 3 == 0)
        {
            Sv.vx = 100;
            Sv.vy = 0x3BC - Rnd() * 2;
        }
        ApplyMatrixSV(&M, &Sv, &Sv);
        Sv.vx += pP_ptr->Workm.t[0];
        Sv.vy += pP_ptr->Workm.t[1];
        Sv.vz += pP_ptr->Workm.t[2];

        if (pEm->Routine_1 != ITEM_16)
        {
            Esp_call(ESP_BIT(0x00, ESP_TYPE(1, 0), (Rnd() * 8) + 0x17D0), Dir, &GsIDMATRIX, &Sv);
            Sv.vy += 0x40 - (Rnd() & 0x3F);
            Esp_call(ESP_BIT(0x00, ESP_TYPE(0, 0), (Rnd() * 8) + 0x17D0), Dir, &GsIDMATRIX, &Sv);
            if (pEm->Routine_1 != ITEM_01)
            {
                Snd_se_enem(8, pEm);
            }
        }

        if (pEm->Damage_no < 3)
        {
            if (pEm->Routine_1 == ITEM_09)
            {
                Em30_bomdm(pEm);
            }

            if (pEm->Routine_1 == ITEM_17)    // damage type 17
            {
                Em30_dm_type17(pEm);
            }

            if (pEm->Routine_1 == ITEM_10)
            {
                Em30_firedm(pEm);
            }

            if (pEm->Routine_1 == ITEM_11)
            {
                Em30_ryudm(pEm);
            }
        }

        if (pEm->Routine_1 == ITEM_14)
        {
            Em30_spdm(pEm);
        }

        if (pEm->Routine_1 == ITEM_05 || pEm->Routine_1 == ITEM_06)
        {
            EF->Mg_rout0 = 1;
        }

        if (pEm->Routine_1 == ITEM_16)
        {
            Em30_firedm(pEm);
        }

        *(LONG*)&pEm->Routine_0 = pEm->Tmp_routine;

        if (*(USHORT*)&pEm->Routine_0 == 0x901)
        {
            Em30_mv08(pEm, Kan, Seq);
            return;
        }
    }

    Em30_die00(pEm, Kan, Seq);
}

static VOID Em30_die00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    SVECTOR Sv0;    // claw hit-test offset, near end (hand-local)
    SVECTOR Sv1;    // claw hit-test offset, far end (hand-local)
    MATRIX M;    // hand world matrix from Em30_hand
    SHORT Dir;    // direction from the enemy to the player, less 0x400 (less a further 0x800 after the switch to motion 8)
    UCHAR Ck;    // 1 when the player's facing is within a quarter turn of Dir, inverted after the switch to motion 8; selects the knock-back reaction

    pEm->Life = 0;

    switch (pEm->Routine_2)
    {
        case 0:
        SET_MOVE(pEm, 10 - Cdir_ck(pEm, &G.Player), 0, 3);
        pEm->Routine_2 = 1;

        pEm->Damage_cnt |= 0x80;

        EF->Etc_flg |= EM30_EF_DIE_FX | EM30_EF_IKARI;

        EF->Me_r_0 = 2;
        EF->Me_r_1 = 0;

        Em_dead_flg_on(pEm);

        if (pEm->Damage_no < 3)
        {
            if (pEm->Routine_1 == ITEM_09)
            {
                Em30_bomdm(pEm);
            }

            if (pEm->Routine_1 == ITEM_17)    // damage type 17
            {
                Em30_dm_type17(pEm);
            }

            if (pEm->Routine_1 == ITEM_10)
            {
                Em30_firedm(pEm);
            }

            if (pEm->Routine_1 == ITEM_11)
            {
                Em30_ryudm(pEm);
            }
        }

        if (pEm->Routine_1 == ITEM_14)
        {
            Em30_spdm(pEm);
        }

        if (pEm->Routine_1 == ITEM_05 || pEm->Routine_1 == ITEM_06)
        {
            EF->Mg_rout0 = 1;
        }

        case 1:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x400)))
        {
            SET_MOVE(pEm, 17, 0, 7);
            pEm->Routine_2 = 2;
            pEm->Damage_cnt &= 0x7F;
        }
        Add_speedXZ(pEm, 0);
        break;

        case 2:
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 16);
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        Add_speedXZ(pEm, 0);
        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x200)))
        {
            SET_MOVE(pEm, 4, 33, 3);
            pEm->Routine_2 = 3;
            Spd_get(pEm, Kan, Seq, JOINT_FWD);

            pEm->Timer3 = 0;
            Snd_se_enem(3, pEm);
        }

        break;

        case 3:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x400)))
        {
            *(LONG*)&pEm->Routine_0 = 0x901;
        }

        Add_speedXZ(pEm, 0);

        if (pEm->Move_cnt == 0x2E && !pEm->Timer3)
        {
            SET_MOVE(pEm, 8, 0, 3);
            pEm->Timer3 = 1;
        }

        if (*pEm->pNow_seq & 0x30000)
        {
            Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 16);

            if (pEm->Timer3 && Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x400))
            {
                pEm->Cdir_y += 0x80;
            }

            Sv0.vx = 500;
            Sv0.vy = 0x183;
            Sv0.vz = 0;
            Sv1.vx = 0x44C;
            Sv1.vy = 0x183;
            Sv1.vz = 0;
            Em30_hand(pEm, &M);
            if ((L_pos_ckXZM(&M, &G.Player.Pos_x, 900, &Sv0) || L_pos_ckXZM(&M, &G.Player.Pos_x, 900, &Sv1)) && !G.Player.Damage_cnt)
            {
                Dir = Direction_ck(pEm->Pos_x, pEm->Pos_z, G.Player.Pos_x, G.Player.Pos_z) - 0x400;

                Ck = ((G.Player.Cdir_y - Dir + 0x400) & 0xFFF) < 0x800;

                if (pEm->Timer3)
                {
                    Ck ^= 1;
                    Dir -= 0x800;
                }

                Pl_life_down(30, 1);

                *(LONG*)&G.Player.Routine_0 = ((Ck + 4) << 8) + 2;

                if (!Ck)
                {
                    G.Player.Cdir_y = Dir + 0x800;
                }

                G.Player.Damage_cnt |= 0x80;
                G.Player.pEnemy_ptr = pEm;
                G.Player.pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
                G.Player.pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;

                Snd_se_enem(6, pEm);
            }
        }
    }
}

static VOID Em30_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Em30_sce[pEm->Routine_1](pEm, Kan, Seq);
}

static VOID Em30_sce00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
}

static VOID Em30_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
}

VOID PLDAMEGE_EM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Pldamage_Em30_tbl[pEm->Routine_1](pEm, Kan, Seq);
}

static VOID Em30_pldm00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
        case 0:
        SET_MOVE(pEm, pEm->Routine_1, 0, 3);
        pEm->Routine_2 = 1;

        G.Status_flg |= STAT_PL_BUSY;
        pEm->Damage_cnt |= 0x80;
        pEm->Neck_flg = NECK_FLG_DISABLE;

        if (pEm->Routine_1 == 0)
        {
            Snd_se_stad(SOUND_CORE_PL0, &pEm->Pos_x);
        }
        else
        {
            Snd_se_stad(SOUND_CORE_PL1, &pEm->Pos_x);
        }

        case 1:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x400)))
        {
            *(LONG*)&pEm->Routine_0 = 1;

            pEm->Damage_cnt &= 0x7F;
            pEm->Neck_flg = 0;

            G.Status_flg &= ~STAT_PL_BUSY;
        }
        Add_speedXZ(pEm, 0);
    }
}

static VOID Em30_pldm01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
        case 0:
        SET_MOVE(pEm, 1, 6, 3);
        pEm->Routine_2 = 1;

        pEm->Spd_x = 800;
        pEm->Spd_z = 0;

        G.Status_flg |= STAT_PL_BUSY;
        pEm->Damage_cnt |= 0x80;
        pEm->Neck_flg = NECK_FLG_DISABLE;
        Snd_se_stad(SOUND_CORE_PL1, &pEm->Pos_x);

        case 1:
        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x400));
        pEm->Spd_x -= 150;
        if (pEm->Spd_x < 300)
        {
            pEm->Spd_x = 300;
        }

        break;

        case 2:
        SET_MOVE(pEm, 2, 0, 3);
        pEm->Routine_2 = 3;

        case 3:
        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x400));
        pEm->Spd_x -= 20;
        if (pEm->Spd_x < 0)
        {
            pEm->Spd_x = 0;
        }

        break;

        case 4:
        *(LONG*)&pEm->Routine_0 = 1;

        pEm->Damage_cnt &= 0x7F;
        pEm->Neck_flg = NECK_FLG_DISABLE;

        G.Status_flg &= ~STAT_PL_BUSY;
        break;
    }
    Add_speedXZ(pEm, 0x800);
}

VOID PLDIE_EM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Pldie_Em30_tbl[pEm->Routine_1](pEm, Kan, Seq);
}

static VOID Em30_pldie00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    PARTS_W* pP_ptr;    // part anchoring the effects and flags below
    register UCHAR Ofs;    // frames taken off the vibration start delays (15 under SYS_ALT_DEATH_FX)

    switch (pEm->Routine_2)
    {
        case 0:
        SET_MOVE(pEm, 7, 0, 3);
        pEm->Routine_2 = 1;

        G.Status_flg |= STAT_PL_BUSY;
        pEm->Damage_cnt |= 0x80;
        pEm->Neck_flg = NECK_FLG_DISABLE;

        G.Player.Life = -1;

        pP_ptr = pEm->pSin_parts_ptr + 8;
        Esp_call(ESP_BIT(0x00, ESP_TYPE(2, 0), 0x1000), pEm->Cdir_y, &pP_ptr->Workm, 0);
        Snd_se_stad(SOUND_CORE_PL2, &pEm->Pos_x);
        Pad_vib_set0(2, 0);
        Pad_vib_set1(10, 0xFA, 0);
        Pad_vib_fade_set(0x1E, 0xFA, 0x50, 10);
        Ofs = (G.System_flg & SYS_ALT_DEATH_FX) ? 15 : 0;
        Pad_vib_set0(2, 0x37 - Ofs);
        Pad_vib_set0(3, 0x3C - Ofs);
        Pad_vib_set0(3, 0x42 - Ofs);
        Pad_vib_set0(8, 0x4B - Ofs);
        Pad_vib_set1(0x1E, 0x78, 0x2D - Ofs);
        Pad_vib_fade_set(0x1E, 0x78, 0, 0x4B - Ofs);
        Pad_vib_set1(5, 0xFA, 0xAA);
        Pad_vib_fade_set(0x3C, 0xFA, 0, 0xAF);

        case 1:
        if (pEm->Move_cnt == 0x17)
        {
            Snd_se_stad(SOUND_CORE_PL3, &pEm->Pos_x);
        }
        if (pEm->Move_cnt < 10)
        {
            pP_ptr = pEm->pSin_parts_ptr;
            Esp_call(ESP_BIT(0x00, ESP_TYPE(Rnd() & 1, 0), 0x1000), pEm->Cdir_y, &pP_ptr->Workm, 0);
            pP_ptr = pEm->pSin_parts_ptr;
            Esp_call(ESP_BIT(0x00, ESP_TYPE(Rnd() & 1, 0), 0x1000), pEm->Cdir_y, &pP_ptr[8].Workm, 0);
        }

        if (pEm->Move_cnt == 5)
        {
            pP_ptr = pEm->pSin_parts_ptr + 8;
            pP_ptr->Be_flg |= 0x80;
            *(LONG*)&pP_ptr->Free[0] = 0x40;
            *(LONG*)&pP_ptr->Free[2] = 0x202030;

            pP_ptr = pEm->pSin_parts_ptr;
            pP_ptr->Be_flg |= 0x80;
            *(LONG*)&pP_ptr->Free[0] = 0x80;
            *(LONG*)&pP_ptr->Free[2] = 0x101030;
        }

        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x400)))
        {
            pEm->Routine_2 = 2;
            pEm->Be_flg |= EM_BE_DYING;
        }

        break;
        case 2:
        break;
    }
}

static VOID Em30_core_me_mv(ENEMY_WORK* pEm, PARTS_W* pP_ptr)
{
    UCHAR Me3[7] =    // Texture_Move_GT3 list: a count, then the eye triangles that are scrolled
    {
        6, 48, 55, 59, 62,    // 0 //
        64, 79                // 5 //
    };

    UCHAR Me4[15] =    // Texture_Move_GT4 list: a count, then the eye quads that are scrolled
    {
        14, 19, 22, 24, 25,    // 0 //
        26, 27, 35, 36, 37,    // 5 //
        38, 39, 40, 42, 50     // 10 //
    };
    register SHORT Tmp_t;    // Em30_me_tate_a on entry; later the previous Em30_me_tate value
    register SHORT Tmp_y;    // Em30_me_yoko_a on entry; later the previous Em30_me_yoko, then the horizontal texture delta
    SHORT Dt;    // vertical texture delta since the last frame

    Tmp_t = Em30_me_tate_a;
    Tmp_y = Em30_me_yoko_a;
    if ((SCHAR)Em30_me_tate_d < (SCHAR)Em30_me_tate)
    {
        Em30_me_tate_a = -1;
    }

    if ((SCHAR)Em30_me_tate < (SCHAR)Em30_me_tate_d)
    {
        Em30_me_tate_a = 1;
    }

    if ((SCHAR)Em30_me_yoko > (SCHAR)Em30_me_yoko_d)
    {
        Em30_me_yoko_a = -1;
    }

    if ((SCHAR)Em30_me_yoko < (SCHAR)Em30_me_yoko_d)
    {
        Em30_me_yoko_a = 1;
    }

    if (-Em30_me_tate_a == Tmp_t)
    {
        Em30_me_tate_mv = Em30_me_tate_mv * 2 / 3;
    }

    if (-Em30_me_yoko_a == Tmp_y)
    {
        Em30_me_yoko_mv = Em30_me_yoko_mv * 2 / 3;
    }

    if ((SCHAR)Em30_me_tate == (SCHAR)Em30_me_tate_d && __builtin_abs(Em30_me_tate_mv) < 3)
    {
        Em30_me_tate = Em30_me_tate_d;
        Em30_me_tate_a = 0;
        Em30_me_tate_mv = 0;
    }
    if ((SCHAR)Em30_me_yoko == (SCHAR)Em30_me_yoko_d && __builtin_abs(Em30_me_yoko_mv) < 3)
    {
        Em30_me_yoko = Em30_me_yoko_d;
        Em30_me_yoko_a = 0;
        Em30_me_yoko_mv = 0;
    }

    Em30_me_tate_mv += Em30_me_tate_a;
    Em30_me_yoko_mv += Em30_me_yoko_a;

    Tmp_t = (SCHAR)Em30_me_tate;
    Tmp_y = (SCHAR)Em30_me_yoko;

    Em30_me_tate += Em30_me_tate_mv;
    Em30_me_yoko += Em30_me_yoko_mv;

    if ((SCHAR)Em30_me_tate > 20)
    {
        Em30_me_tate = 20;
    }

    if ((SCHAR)Em30_me_tate < -17)
    {
        SCHAR _mt = -17; // lower clamp for Em30_me_tate
        Em30_me_tate = _mt;
    }

    if ((SCHAR)Em30_me_yoko > 20)
    {
        Em30_me_yoko = 20;
    }

    if ((SCHAR)Em30_me_yoko < -17)
    {
        *(SCHAR*)&Em30_me_yoko = -17;
    }

    Dt = (SCHAR)Em30_me_tate - Tmp_t;
    Tmp_y = (SCHAR)Em30_me_yoko - Tmp_y;

    Texture_Move_GT3(&pP_ptr->Attribute, pEm->Tpage + 2, (Dt << 16) | (USHORT)Tmp_y, pEm->Clut + 0x1E2, Me3);

    Texture_Move_GT4(&pP_ptr->Attribute, pEm->Tpage + 2, (Dt << 16) | (USHORT)Tmp_y, pEm->Clut + 0x1E2, Me4);
}

static VOID Em30_kuchi_mv(ENEMY_WORK* pEm, PARTS_W* pP_ptr, UCHAR* pSeq)
{
    UCHAR Me3[5] =    // Texture_Move_GT3 list: a count, then the mouth triangles that are scrolled
    {
        4, 32, 85, 92, 104    // 0 //
    };

    UCHAR Me4[3] = { 2, 9, 22 };    // Texture_Move_GT4 list: a count, then the mouth quads that are scrolled

    UCHAR Za[3][2] =    // U/V position of each mouth shape (index 0-2)
    {
        { 0, 47 },     // 0 //
        { 62, 67 },    // 1 //
        { 95, 67 }     // 2 //
    };
    SHORT Tmp_t;    // next sequence timer, then vertical texture delta
    SHORT Tmp_y;    // horizontal texture delta between mouth shapes
    UCHAR Zan;    // mouth shape index (row of Za) for this sequence step

    Zan = pSeq[EF->K_seq * 2];
    if (Zan == 0xFF)
    {
        return;
    }

    Tmp_t = pSeq[EF->K_seq * 2 + 1];
    if (Tmp_t == 0xFF)
    {
        EF->K_timer = 0;
        EF->K_seq = 0;
        return;
    }

    if (EF->K_timer)
    {
        EF->K_timer--;
        return;
    }

    EF->K_timer = Tmp_t;
    EF->K_seq++;

    Tmp_t = Za[Zan][1] - Za[EF->K_zan][1];
    Tmp_y = Za[Zan][0] - Za[EF->K_zan][0];
    EF->K_zan = Zan;

    Texture_Move_GT3(&pP_ptr->Attribute, pEm->Tpage, (Tmp_t << 16) | (USHORT)Tmp_y, pEm->Clut + 0x1E0, Me3);

    Texture_Move_GT4(&pP_ptr->Attribute, pEm->Tpage, (Tmp_t << 16) | (USHORT)Tmp_y, pEm->Clut + 0x1E0, Me4);
}

static VOID Em30_core_me_sa(ENEMY_WORK* pEm, PARTS_W* pP_ptr)
{
    Em30_core_me_sa_tbl[EF->Me_r_0](pEm, pP_ptr);
}

static VOID Em30_core_mv00(ENEMY_WORK* pEm, PARTS_W* pP_ptr)
{
}

static VOID Em30_core_mv01(ENEMY_WORK* pEm, PARTS_W* pP_ptr)
{
    switch (EF->Me_r_1)
    {
        case 0:
        ((SHORT*)pP_ptr->pSa_dat_head)[8] += 0x400;
        if (((SHORT*)pP_ptr->pSa_dat_head)[8] > 0x1000)
        {
            ((SHORT*)pP_ptr->pSa_dat_head)[8] = 0x1000;
            EF->Me_r_1 = 1;
            EF->Me_timer0 = 0;

            Em30_me_yoko_d = 14 - Rnd() % 28;
            Em30_me_tate_d = 14 - Rnd() % 28;
        }

        break;

        case 1:
        ((SHORT*)pP_ptr->pSa_dat_head)[8] -= EF->Me_timer0;
        EF->Me_timer0 += 100;
        if (((SHORT*)pP_ptr->pSa_dat_head)[8] < 0)
        {
            ((SHORT*)pP_ptr->pSa_dat_head)[8] = 0;
            EF->Me_r_0 = 0;
            EF->Me_r_1 = 0;

            Em30_me_yoko_d = 0;
            Em30_me_tate_d = 0;
        }
    }

    Sa_parts_allmv(pEm, pP_ptr);
}

static VOID Em30_core_mv02(ENEMY_WORK* pEm, PARTS_W* pP_ptr)
{
    switch (EF->Me_r_1)
    {
        case 0:
        ((SHORT*)pP_ptr->pSa_dat_head)[8] += 0x400;
        if (((SHORT*)pP_ptr->pSa_dat_head)[8] > 0xC00)
        {
            ((SHORT*)pP_ptr->pSa_dat_head)[8] = 0xC00;
            EF->Me_r_1 = 1;
            EF->Me_timer0 = 0;
            EF->Me_timer1 = 3;
        }
        break;

        case 1:
        ((SHORT*)pP_ptr->pSa_dat_head)[8] -= 500;
        EF->Me_timer0 += 100;
        // reads Me_timer1 before decrementing, to test the pre-decrement value
        {
            CHAR _mt1 = EF->Me_timer1; // Me_timer1 before the decrement, for the zero test
            EF->Me_timer1 = _mt1 - 1;
            if (_mt1 == 0)
            {
                EF->Me_timer1 = 3;

                EF->Me_r_1 = 2;
            }
        }
        break;

        case 2:
        ((SHORT*)pP_ptr->pSa_dat_head)[8] += 500;
        EF->Me_timer0 -= 100;
        {
            CHAR _mt1 = EF->Me_timer1; // Me_timer1 before the decrement, for the zero test
            EF->Me_timer1 = _mt1 - 1;
            if (_mt1 == 0)
            {
                EF->Me_timer1 = 3;
                EF->Me_r_1 = 1;
            }
        }
    }

    Em30_me_yoko_d = 14 - Rnd() % 28;
    Em30_me_tate_d = 14 - Rnd() % 28;

    Sa_parts_allmv(pEm, pP_ptr);
}

static VOID Em30_syoku(ENEMY_WORK* pEm, PARTS_W* pP_ptr)
{
    switch (pEm->Routine_1)
    {
        case 0:
        pEm->Timer0 = 0x200;
        pEm->Routine_1 = 1;

        case 1:
        ((SHORT*)pP_ptr->pSa_dat_head)[6] -= pEm->Timer0;
        ((SHORT*)pP_ptr->pSa_dat_head)[8] += pEm->Timer0;
        if (((SHORT*)pP_ptr->pSa_dat_head)[8] > 0x624)
        {
            pEm->Timer0 -= 0x40;
            if (pEm->Timer0 < 0xC0)
            {
                pEm->Routine_1 = 2;
                pEm->Timer0 = 0xC0;
            }
        }
        else
        {
            pEm->Timer0 += 0x40;
            if (pEm->Timer0 > 0x180)
            {
                pEm->Timer0 = 0x180;
            }
        }

        break;

        case 2:
        ((SHORT*)pP_ptr->pSa_dat_head)[6] += pEm->Timer0;
        ((SHORT*)pP_ptr->pSa_dat_head)[8] -= pEm->Timer0;
        if (((SHORT*)pP_ptr->pSa_dat_head)[8] < 0x200)
        {
            pEm->Timer0 -= 0x30;
            if (pEm->Timer0 < 0x90)
            {
                pEm->Routine_1 = 1;
                pEm->Timer0 = 0x100;
            }
        }
        else
        {
            pEm->Timer0 += 0x30;
            if (pEm->Timer0 > 0x100)
            {
                pEm->Timer0 = 0x100;
            }
        }
    }

    Sa_parts_allmv(pEm, pP_ptr);
}

static VOID Em30_hand(ENEMY_WORK* pEm, MATRIX* pM)
{
    PARTS_W* pP_ptr;    // part walked down the matrix chain to the hand

    pP_ptr = pEm->pSin_parts_ptr;
    RotMatrix(&pEm->Cdir_x, pEm->M);
    CompM(pEm->M, pP_ptr->M, pM);
    CompM(pM, pP_ptr[1].M, pM);
    CompM(pM, pP_ptr[2].M, pM);
    CompM(pM, pP_ptr[4].M, pM);
    CompM(pM, pP_ptr[5].M, pM);
    CompM(pM, pP_ptr[6].M, pM);
}

// Trailing read-only bytes that follow the template data in the overlay image; never referenced.
#ifdef LOCALE_JA_JP
#ifdef DISC2
#ifdef OVL_33
const UCHAR Em30_pad_33_0 = 0xAD, Em30_pad_33_1 = 0xDF;
#else
const UCHAR Em30_pad_00_0 = 0xA8, Em30_pad_00_1 = 0x01;
#endif
#else
#ifdef OVL_33
const UCHAR Em30_pad_33_0 = 0x40, Em30_pad_33_1 = 0x14;
#else
const UCHAR Em30_pad_00_0 = 0x69, Em30_pad_00_1 = 0x79;
#endif
#endif
#else
#ifdef DISC2
#ifdef OVL_33
const UCHAR Em30_pad_33_0 = 0x00, Em30_pad_33_1 = 0xC0;
#else
const UCHAR Em30_pad_00_0 = 0xFF, Em30_pad_00_1 = 0x88;
#endif
#else
#ifdef OVL_33
const UCHAR Em30_pad_33_0 = 0x40, Em30_pad_33_1 = 0x10;
#else
const UCHAR Em30_pad_00_0 = 0x39, Em30_pad_00_1 = 0x37;
#endif
#endif
#endif
