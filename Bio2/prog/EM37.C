/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\EM37.C
 */

/*
    the same source builds two overlays, EM3701 and EM3700; only the
    enemy-number-specific entry names differ (Em137/Em237, Pldamege_Em137/237,
    Pldie_Em137/237), selected by OVL_38 (defined for EM3700).  parts pointers
    written as `pSin_parts_ptr + N` (EM_MAIN, Em37_Init, Em37_mv02, Em37_mv09,
    Em37_mv0b, Em37_ob_at/_ob_at1) are folded into the loaded base by
    common-subexpression elimination, which puts the base in its own register
    across the following call
*/
// declarations the matching build needs from the headers below (see the *_TU_* blocks in them)
#define EM_SUB_TU_DIRECTION_CK_SHORT_ARGS
#include "EM37.H"
#include "EM_SUB.H"
#include "ESP.H"
#include "JOINT.H"
#include "MAIN.H"
#include "OBA.H"
#include "PAD.H"
#include "SCE1.H"
#include "SND.H"
#include "DEF\FLAG.H"
#include "DEF\MEM_MAP.H"

#define EF      ((EM37_FREE*)ENEMY_FREE(pEm))  // this enemy's work variables, in the generic Free[] area
#define S8(x)   (*(SCHAR*)&(x))                // reads Timer2/Timer3 as a signed byte

// two sets of life values; no code in this unit references any of them
static USHORT Em23_life = 0x12C;
static USHORT Em23_life_easy = 0x12C;
static USHORT Em2a_life[10] =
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
static USHORT Em2a_life_easy[10] =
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
static USHORT Em2b_life = 0xFA;
static USHORT Em2b_life_easy = 0xC8;
static USHORT Em23_life_flg40 = 0xF0;
static USHORT Em23_life_easy_flg40 = 0xF0;
static USHORT Em2a_life_flg40[10] =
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
static USHORT Em2a_life_easy_flg40[10] =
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
static USHORT Em2b_life_flg40 = 0xFA;
static USHORT Em2b_life_easy_flg40 = 0xC8;
// per-slot root offset from the body (x, y, z, pad)
static SHORT Em37_pos_xyz[4][4] =
{
    { 965, -2243, -1933, 0 },     // 0 //
    { 1615, -706, -2440, 0 },     // 1 //
    { 1409, -683, 2495, 2048 },   // 2 //
    { 957, -2426, 1958, 2048 }    // 3 //
};
static CODE_PTR Em37_routine_0[8] =
{
    &Em37_Init,      // 0 //
    &Em37_Move,      // 1 //
    &Em37_Damage,    // 2 //
    &Em37_Die,       // 3 //
    &Em37_Scenario,  // 4 //
    0,               // 5 //
    0,               // 6 //
    &Em37_Dead       // 7 //
};
// both entries the same
static CODE_PTR Em37_Move_type[2] =
{
    &Em37_Move_type00,  // 0 //
    &Em37_Move_type00   // 1 //
};
static CODE_PTR Em37_mv_br_type00[16] =
{
    &Em37_mv00_br,    // 0 //
    &Em37_mv01_br,    // 1 //
    &Em37_mv02_br,    // 2 //
    &Em37_mv03_br,    // 3 //
    &Em37_mv04_br,    // 4 //
    &Em37_mv05_br,    // 5 //
    &Em37_mv06_br,    // 6 //
    &Em37_mv07_br,    // 7 //
    &Em37_mv08_br,    // 8 //
    &Em37_mv09_br,    // 9 //
    &Em37_mv0a_br,    // 10 //
    &Em37_mv0b_br,    // 11 //
    &Em37_mv0c_br,    // 12 //
    &Em37_mv0d_br,    // 13 //
    &Em37_mv0e_br,    // 14 //
    &Em37_mv0f_br    // 15 //
};
static CODE_PTR Em37_mv_type00[16] =
{
    &Em37_mv00,  // 0 //
    &Em37_mv01,  // 1 //
    &Em37_mv02,  // 2 //
    &Em37_mv03,  // 3 //
    &Em37_mv04,  // 4 //
    &Em37_mv05,  // 5 //
    &Em37_mv06,  // 6 //
    &Em37_mv07,  // 7 //
    &Em37_mv08,  // 8 //
    &Em37_mv09,  // 9 //
    &Em37_mv0a,     // 10 //
    &Em37_mv0b,     // 11 //
    &Em37_mv0c,     // 12 //
    &Em37_mv0d,     // 13 //
    &Em37_mv0e,     // 14 //
    &Em37_mv0f  // 15 //
};
static CODE_PTR Em37_mv_br_type01[] = { };
static CODE_PTR Em37_mv_type01[] = { };
// Em37_mv03 Move_cnt windows (exclusive bounds) per strike motion: [0]-[1] turn Cdir_z
// by 8, [2]-[3] turn it by 4 and test for a hit
static UCHAR Em37_mv03_tbl[2][4] =
{
    { 30, 55, 60, 70 },   // 0 //
    { 38, 50, 52, 60 }    // 1 //
};
// per-slot Cdir_x for Em37_mv03 and (less 0x400) Em37_mv0c
static SHORT Em37_mv03_dir_tbl[4] =
{
    896,   // 0 //
    1088,  // 1 //
    2976,  // 2 //
    3200   // 3 //
};
// per-slot Cdir_x/y/z: columns 0-2 for Em37_mv0a, 3-5 for Em37_mv09
static SHORT Em37_mv08_tbl[4][6] =
{
    { 768, 0, 32, 2304, 0, 128 },    // 0 //
    { 1536, 0, 32, 2816, 0, 128 },   // 1 //
    { 2560, 0, 32, 64, 0, -64 },     // 2 //
    { 3584, 0, 32, 1920, 0, 128 }    // 3 //
};
// Em37_mv0b start Cdir_x/y/z (4th unused); row = slot + random group of 4
static SHORT Em37_mv0b_tbl[16][4] =
{
    { 1920, 0, 128, 0 },   // 0 //
    { 64, 0, -64, 0 },     // 1 //
    { 64, 0, -64, 0 },     // 2 //
    { 1536, 0, 128, 0 },   // 3 //
    { 2048, 0, 128, 0 },   // 4 //
    { 2560, 0, 128, 0 },   // 5 //
    { 896, 0, 128, 0 },    // 6 //
    { 2048, 0, 128, 0 },   // 7 //
    { 2944, 0, 128, 0 },   // 8 //
    { 3072, 0, 128, 0 },   // 9 //
    { 896, 0, 128, 0 },    // 10 //
    { 1280, 0, 128, 0 },   // 11 //
    { 2304, 0, 128, 0 },   // 12 //
    { 2816, 0, 128, 0 },   // 13 //
    { 64, 0, -64, 0 },     // 14 //
    { 1920, 0, 128, 0 }    // 15 //
};
// Em37_mv0d per slot: motion number, start Cdir_z, third value unused
static SHORT Em37_mv0d_tbl[4][3] =
{
    { 0x17, -0x80, 0x22 },    // 0 //
    { 0x15, -0x100, 0x20 },   // 1 //
    { 0x15, -0x100, 0x20 },   // 2 //
    { 0x17, -0x80, 0x22 }     // 3 //
};
static CODE_PTR Em37_dm[][9] = { };
// not referenced by any code in this unit
static UCHAR Em37_Dm_cnt[18][2] =
{
    { 1, 2 },    // 0 //
    { 2, 1 },    // 1 //
    { 2, 1 },    // 2 //
    { 6, 1 },    // 3 //
    { 8, 2 },    // 4 //
    { 10, 2 },   // 5 //
    { 2, 1 },    // 6 //
    { 3, 1 },    // 7 //
    { 2, 2 },    // 8 //
    { 20, 3 },   // 9 //
    { 20, 3 },   // 10 //
    { 9, 0 },    // 11 //
    { 2, 1 },    // 12 //
    { 10, 0 },   // 13 //
    { 1, 0 },    // 14 //
    { 2, 0 },    // 15 //
    { 20, 0 },   // 16 //
    { 1, 0 }     // 17 //
};
static CODE_PTR Em37_die[][9] = { };
static CODE_PTR Em37_sce[] = { };
static CODE_PTR Pldamage_Em37_tbl[5] =
{
    &Em37_pldm00,    // 0 //
    &Em37_pldm00,    // 1 //
    &Em37_pldm01,    // 2 //
    &func_801046AC,  // 3 //
    &Em37_pldm03   // 4 //
};
static CODE_PTR Pldie_Em37_tbl[] = { };
static JH_TBL G5s_jh0_tbl[30] =
{
    { 1, 4096 },    // 0 //
    { 13, 4096 },   // 1 //
    { 25, 4096 },   // 2 //
    { 37, 4096 },   // 3 //
    { 49, 4096 },   // 4 //
    { 2, 3296 },    // 5 //
    { 14, 3296 },   // 6 //
    { 26, 3296 },   // 7 //
    { 38, 3296 },   // 8 //
    { 50, 3296 },   // 9 //
    { 3, 2496 },    // 10 //
    { 15, 2496 },   // 11 //
    { 27, 2496 },   // 12 //
    { 39, 2496 },   // 13 //
    { 51, 2496 },   // 14 //
    { 4, 1600 },    // 15 //
    { 16, 1600 },   // 16 //
    { 28, 1600 },   // 17 //
    { 40, 1600 },   // 18 //
    { 52, 1600 },   // 19 //
    { 5, 800 },     // 20 //
    { 17, 800 },    // 21 //
    { 29, 800 },    // 22 //
    { 41, 800 },    // 23 //
    { 53, 800 },    // 24 //
    { 6, 0 },       // 25 //
    { 18, 0 },      // 26 //
    { 30, 0 },      // 27 //
    { 42, 0 },      // 28 //
    { 54, 0 }       // 29 //
};
static JH_HEAD G5s_jh0_head[1] =
{
    { 0, 1, 30, 0, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0, { -3750, 0, 0, 0 }, G5s_jh0_tbl }    // 0 //
};
static JH_TBL G5s_jh1_tbl[20] =
{
    { 7, 3072 },    // 0 //
    { 19, 3072 },   // 1 //
    { 31, 3072 },   // 2 //
    { 43, 3072 },   // 3 //
    { 55, 3072 },   // 4 //
    { 8, 2048 },    // 5 //
    { 20, 2048 },   // 6 //
    { 32, 2048 },   // 7 //
    { 44, 2048 },   // 8 //
    { 56, 2048 },   // 9 //
    { 9, 1024 },    // 10 //
    { 21, 1024 },   // 11 //
    { 33, 1024 },   // 12 //
    { 45, 1024 },   // 13 //
    { 57, 1024 },   // 14 //
    { 10, 0 },      // 15 //
    { 22, 0 },      // 16 //
    { 34, 0 },      // 17 //
    { 46, 0 },      // 18 //
    { 58, 0 }       // 19 //
};
static JH_HEAD G5s_jh1_head[1] =
{
    { 1, 2, 20, 0, 0, 0, 0, { -3750, 0, 0, 0 }, 0, 0, 0, 0, { -6753, 0, 0, 0 }, G5s_jh1_tbl }    // 0 //
};
static JH_TBL G5s_jh2_tbl[16] =
{
    { 11, 3072 },   // 0 //
    { 23, 3072 },   // 1 //
    { 35, 3072 },   // 2 //
    { 47, 3072 },   // 3 //
    { 59, 3072 },   // 4 //
    { 12, 2048 },   // 5 //
    { 24, 2048 },   // 6 //
    { 36, 2048 },   // 7 //
    { 48, 2048 },   // 8 //
    { 60, 2048 },   // 9 //
    { 61, 1024 },   // 10 //
    { 62, 1024 },   // 11 //
    { 63, 1024 },   // 12 //
    { 64, 1024 },   // 13 //
    { 65, 1024 },   // 14 //
    { 0, 0 }        // 15 //
};
static JH_HEAD G5s_jh2_head[1] =
{
    { 2, 3, 16, 0, 0, 0, 0, { -6753, 0, 0, 0 }, 0, 0, 0, 0, { -8261, 0, 0, 0 }, G5s_jh2_tbl }    // 0 //
};

VOID EM_MAIN(ENEMY_WORK* pEm)
{
    register PARTS_W* pP_ptr;  // body (G.pEnemy[2]) parts[2] while following it, then this enemy's own parts for the size sync
    SVECTOR Sv;                // this tentacle's slot offset from the parent joint, rotated into world space

    if (!(G.Stop_flg & STOP_ENEMY_MOVE))
    {
        if (pEm->Type == 8)
        {
            Em37_ob_at1(pEm);
            pEm->Be_flg &= ~EM_BE_ENABLED;
            return;
        }

        if (pEm->Damage_cnt & 0x7F)
        {
            pEm->Damage_cnt--;
        }

        if (pEm->Routine_0)
        {
            switch (EF->Nemoto_no)
            {
            case 0:
                pP_ptr = G.pEnemy[2]->pSin_parts_ptr + 2;
                Sv = *(SVECTOR*)Em37_pos_xyz[EF->No];
                ApplyMatrixSV(&pP_ptr->Workm, &Sv, &Sv);
                pEm->Pos_x = pP_ptr->Workm.t[0] + Sv.vx;
                pEm->Pos_y = pP_ptr->Workm.t[1] + Sv.vy;
                pEm->Pos_z = pP_ptr->Workm.t[2] + Sv.vz;
                break;

            case 1:
                break;

            case 2:
                pP_ptr = G.pEnemy[2]->pSin_parts_ptr + 2;
                Sv = *(SVECTOR*)Em37_pos_xyz[EF->No];
                Sv.vz /= 2;
                Sv.vy /= 2;
                Sv.vy -= 1300;
                if (EF->No == 1 || EF->No == 2)
                {
                    Sv.vy -= 200;
                }

                ApplyMatrixSV(&pP_ptr->Workm, &Sv, &Sv);
                pEm->Pos_x = pP_ptr->Workm.t[0] + Sv.vx;
                pEm->Pos_y = pP_ptr->Workm.t[1] + Sv.vy;
                pEm->Pos_z = pP_ptr->Workm.t[2] + Sv.vz;
                break;
            }
        }

        Em37_routine_0[pEm->Routine_0](pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr);

        Em37_hari_quake(pEm);

        if (!(EF->etc_flg & EM37_SIZE_HOLD))
        {
            pP_ptr = pEm->pSin_parts_ptr;
            pP_ptr[1].Size_x = pP_ptr->Size_x;
            pP_ptr[2].Size_x = pP_ptr->Size_x;
            pP_ptr[3].Size_x = pP_ptr->Size_x;
        }

        Em_seq_sound(pEm);

        Em37_ob_at(pEm);
        G.pEnemy[EF->No + 7]->Be_flg |= EM_BE_ENABLED;
        G.pEnemy[EF->No + 7]->Be_flg &= ~EM_BE_EM37_STATE;
        if (pEm->Be_flg & EM_BE_EM37_STATE)
        {
            G.pEnemy[EF->No + 7]->Be_flg |= EM_BE_EM37_STATE;
        }
    }
}

static VOID Em37_after(ENEMY_WORK* pEm)
{
    if (pEm->pSin_parts_ptr->Be_flg & 1)
    {
        G5s_Jh_move(pEm);
    }
}

static VOID Em37_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;  // this enemy's parts array (tentacle segments)
    SVECTOR Sv;                // this slot's offset from the parent, rotated into world space
    register ULONG i;          // this enemy's index in G.pEnemy[]; slot number is i - 3
    MATRIX M;                  // parent (enemy 2) rotation matrix
    register GLOBAL* pG = &G;  // local alias for global G
    register ENEMY_WORK* pKem; // spawned child enemy work (Type 8) used for the attack collision

    *(LONG*)&pEm->Routine_0 = 1;

    pEm->Damage_flg = 0;
    pEm->Sce_flg = 0;
    pEm->Down_cnt = 0;
    pEm->Damage_cnt = 0;

    pEm->Life = -1;
    pEm->D_life_u = -126;
    pEm->D_life_c = -126;
    pEm->D_life_d = -126;

    pEm->Neck_flg = 0;
    pEm->Neck_no = 3;

    EF->Nemoto_no = 0;
    EF->etc_flg = 0;
    EF->Q_timer = 0;
    EF->Part4_timer = 0;
    EF->Part4_state = 0;

    pEm->Be_flg |= SC_AT;

    pEm->nOba = 0;
    pEm->Atd[0].Ofs_x = 0;
    pEm->Atd[0].Ofs_y = -500;
    pEm->Atd[0].Ofs_z = 0;
    pEm->Atd[0].At_w = 500;
    pEm->Atd[0].At_h = 500;
    pEm->Atd[0].At_d = 500;
    pEm->Atd[0].W = 500;
    pEm->Atd[0].D = 500;

    pEm->Atd[1].Ofs_x = 0;
    pEm->Atd[1].Ofs_y = -500;
    pEm->Atd[1].Ofs_z = 0;
    pEm->Atd[1].At_w = 1200;
    pEm->Atd[1].At_h = 500;
    pEm->Atd[1].At_d = 1200;
    pEm->Atd[1].W = 1200;
    pEm->Atd[1].D = 1200;

    pEm->Atd[2].Ofs_x = 0;
    pEm->Atd[2].Ofs_y = -500;
    pEm->Atd[2].Ofs_z = 0;
    pEm->Atd[2].At_w = 600;
    pEm->Atd[2].At_h = 500;
    pEm->Atd[2].At_d = 600;
    pEm->Atd[2].W = 600;
    pEm->Atd[2].D = 600;

    pEm->Atd[3].Ofs_x = 0;
    pEm->Atd[3].Ofs_y = -500;
    pEm->Atd[3].Ofs_z = 0;
    pEm->Atd[3].At_w = 700;
    pEm->Atd[3].At_h = 500;
    pEm->Atd[3].At_d = 700;
    pEm->Atd[3].W = 700;
    pEm->Atd[3].D = 700;

    Kage_work_set(&pEm->pKage_work, 0, 0, 0, pEm->pSin_parts_ptr->Workm.t);

    i = 3;
    while (pEm != pG->pEnemy[i])
    {
        i++;
    }
    EF->No = i - 3;

    if (pEm->Type == 8)
    {
        pEm->nOba = 4;
        pEm->Atd[0].At_w = 800;
        pEm->Atd[0].At_d = 800;
        pEm->Atd[0].W = 800;
        pEm->Atd[0].D = 800;

        pEm->Atd[1].At_w = 600;
        pEm->Atd[1].At_d = 600;
        pEm->Atd[1].W = 600;
        pEm->Atd[1].D = 600;

        pEm->Atd[2].At_w = 600;
        pEm->Atd[2].At_d = 600;
        pEm->Atd[2].W = 600;
        pEm->Atd[2].D = 600;

        pEm->Atd[3].At_w = 600;
        pEm->Atd[3].At_d = 600;
        pEm->Atd[3].W = 600;
        pEm->Atd[3].D = 600;

        return;
    }

    pEm->Eff_at_r = 800;

    SET_MOVE(pEm, 0, 0, 0);

    Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));

    G.pPldamage_Em[pEm->Id - 0x10] = PLDAMEGE_EM;
    G.pPldie_Em[pEm->Id - 0x10] = PLDIE_EM;

    pEm->Be_flg |= (EM_BE_FALLING | SC_AT);

    pP_ptr = pEm->pSin_parts_ptr;
    pP_ptr->Be_flg |= EM37_PARTS_BE_HIDDEN | EM37_PARTS_BE_SIZE_SCALE;

    pP_ptr->Size_x = 0;
    pP_ptr->Size_y = 0x1000;
    pP_ptr->Size_z = 0x1000;

    pP_ptr[1].Be_flg |= EM37_PARTS_BE_HIDDEN | EM37_PARTS_BE_POS_SCALE_PARENT;

    pP_ptr[1].Size_x = 0;
    pP_ptr[1].Size_y = 0x1000;
    pP_ptr[1].Size_z = 0x1000;

    pP_ptr[2].Be_flg |= EM37_PARTS_BE_HIDDEN | EM37_PARTS_BE_POS_SCALE_PARENT;

    pP_ptr[2].Size_x = 0;
    pP_ptr[2].Size_y = 0x1000;
    pP_ptr[2].Size_z = 0x1000;

    pP_ptr[3].Be_flg |= EM37_PARTS_BE_HIDDEN | EM37_PARTS_BE_POS_SCALE_PARENT;

    pP_ptr[3].Size_x = 0;
    pP_ptr[3].Size_y = 0x1000;
    pP_ptr[3].Size_z = 0x1000;

    if (!pEm->Pos_y)
    {
        G.pFree_work = (UCHAR*)G5s_Jh_init(pEm, (ULONG)G.pFree_work);
    }

    pEm->pTafter_func = Em37_after;

    if (!(pEm->Type & 0xFFF))  // only when the low 12 Type bits are 0
    {
        Sv = *(SVECTOR*)Em37_pos_xyz[i - 3];

        RotMatrix((SVECTOR*)&pG->pEnemy[2]->Cdir_x, &M);
        ApplyMatrixSV(&M, &Sv, &Sv);
        pEm->Pos_x = pG->pEnemy[2]->Pos_x + Sv.vx;
        pEm->Pos_y = pG->pEnemy[2]->Pos_y + Sv.vy;
        pEm->Pos_z = pG->pEnemy[2]->Pos_z + Sv.vz;
    }

    pEm->Routine_1 = 8;

    pKem = EM37_Set_enemy_work(0x34, pEm);
    pKem->Be_flg = 0;
    pKem->Type = 8;

    Em37_Init(pKem, Kan, Seq);

    if ((pEm->Type & 0xFFF) == 1)
    {
        pEm->Routine_1 = 15;
        EF->Nemoto_no = 1;
    }
}

static VOID Em37_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Em37_Move_type[pEm->Type & 0x3F](pEm, Kan, Seq);
}

static VOID Em37_Move_type00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Em37_mv_br_type00[pEm->Routine_1](pEm);

    Em37_mv_type00[pEm->Routine_1](pEm, Kan, Seq);
}

static VOID Em37_Move_type01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Em37_mv_br_type01[pEm->Routine_1](pEm);

    Em37_mv_type01[pEm->Routine_1](pEm, Kan, Seq);
}

static VOID Em37_mv00_br(ENEMY_WORK* pEm)
{
}

static VOID Em37_mv00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;  // this enemy's parts array

    switch (pEm->Routine_2)
    {
    case 0:
        SET_MOVE(pEm, 0, 0, 63);
        pEm->Routine_2 = 1;
        pEm->Neck_flg &= ~NECK_FLG_LOCK_BODY_YAW;

        pEm->Timer0 = (Rnd() & 0x3F) + 60;

        pP_ptr = pEm->pSin_parts_ptr;
        pP_ptr->Be_flg &= ~1;
    }
}

static VOID Em37_mv01_br(ENEMY_WORK* pEm)
{
}

static VOID Em37_mv01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;  // this enemy's parts array
    register PARTS_W* pTa;     // player's parts (aim target)
    register LONG X;           // player y offset, then its distance in the y/z plane
    register LONG Z;           // player z offset
    register LONG L;           // player x offset, divisor for Cdir_z (not checked for 0)

    pP_ptr = pEm->pSin_parts_ptr;

    switch (pEm->Routine_2)
    {
    case 0:
        SET_MOVE(pEm, 9, 0, 0);
        pEm->Routine_2 = 1;
        pEm->Neck_flg &= ~NECK_FLG_LOCK_BODY_YAW;

        pP_ptr = pEm->pSin_parts_ptr;
        pP_ptr->Be_flg |= 1;

        pTa = G.Player.pSin_parts_ptr;
        X = pTa->Workm.t[1] - pEm->Pos_y;
        Z = pTa->Workm.t[2] - pEm->Pos_z;
        X = SquareRoot0(X * X + Z * Z);
        L = pTa->Workm.t[0] - pEm->Pos_x;

        pEm->Cdir_z = catan((X << 12) / L);

        pTa = G.Player.pSin_parts_ptr;
        pEm->Cdir_x = Direction_ck(pEm->Pos_y, -pEm->Pos_z, pTa->Workm.t[1], -pTa->Workm.t[2]);

    case 1:
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x40));

        pP_ptr->Size_x += 0x100;
        if (pP_ptr->Size_x > 0x800)
        {
            pEm->Routine_2 = 2;
            SET_MOVE(pEm, 0, 0, 15);
        }

        break;

    case 2:
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));

        pP_ptr->Size_x += 0x100;
        if (pP_ptr->Size_x > 0x1000)
        {
            pP_ptr->Size_x = 0x1000;
            pEm->Routine_2 = 3;
            pEm->Timer0 = (Rnd() & 0xF) + 10;
        }
        break;

    case 3:
        if ((USHORT)pEm->Timer0-- == 0)
        {
            pEm->Routine_2 = 4;
            SET_MOVE(pEm, 0, 0, 15);
        }
        break;

    case 4:
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x7D));
        pP_ptr->Size_x -= 0x200;
        if (pP_ptr->Size_x < 0)
        {
            pP_ptr->Size_x = 0;
            *(LONG*)&pEm->Routine_0 = 1;
        }
    }
}

static VOID Em37_mv02_br(ENEMY_WORK* pEm)
{
}

static VOID Em37_mv02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;  // this enemy's parts array
    register PARTS_W* pTa;     // player's parts (aim target)
    register LONG X;           // summed z rotation, wrapped to 0..0xFFF; past 0x800 ends the curl
    SVECTOR Sv0;               // tip probe: 1500 along parts[3]; only vy and vz get its world position added

    pP_ptr = pEm->pSin_parts_ptr;

    switch (pEm->Routine_2)
    {
    case 0:
        SET_MOVE(pEm, 0, 0, 0);
        pEm->Routine_2 = 1;
        pEm->Neck_flg &= ~NECK_FLG_LOCK_BODY_YAW;

        pP_ptr = pEm->pSin_parts_ptr;
        pP_ptr->Be_flg |= 1;

        pTa = G.Player.pSin_parts_ptr;
        Goto00(pEm, pTa->Workm.t[0], pTa->Workm.t[2], 0x800);

        pEm->Cdir_z = -0x40;
        pEm->Timer1 = 0x28;
        pEm->Timer2 = 0;
        pEm->Timer0 = 0;
        pEm->Cdir_x = 0;

        pEm->Timer3 = 0;

    case 1:
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x40));

        pP_ptr->Size_x += pEm->Timer0;
        pEm->Timer0 += 2;
        if (pP_ptr->Size_x > 0xDDC)
        {
            pEm->Routine_2 = 2;
            SET_MOVE(pEm, 1, 0, 63);
        }

        if (pP_ptr->Size_x > 0x800 && !S8(pEm->Timer3))
        {
            SET_MOVE(pEm, 9, 0, 63);
            pEm->Timer3 = 1;
        }

        if (!S8(pEm->Timer2))
        {
            pEm->Cdir_z -= pEm->Timer1;
            pEm->Timer1 -= 1;
        }
        break;

    case 2:
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x40));

        pP_ptr->Size_x += pEm->Timer0;

        if (pP_ptr->Size_x > 0x1000)
        {
            pP_ptr->Size_x = 0x1000;
            pEm->Routine_2 = 3;
            pEm->Timer0 = (Rnd() & 0xF) + 10;
        }

        if (!S8(pEm->Timer2))
        {
            pEm->Cdir_z -= pEm->Timer1;
            pEm->Timer1 -= 8;
        }

        Em37_trans(pEm, pEm->pSin_parts_ptr);
        pP_ptr = pEm->pSin_parts_ptr + 3;
        Sv0.vx = 1500;
        Sv0.vy = 0;
        Sv0.vz = 0;
        ApplyMatrixSV(&pP_ptr->Workm, &Sv0, &Sv0);
        Sv0.vy += pP_ptr->Workm.t[1];
        Sv0.vz += pP_ptr->Workm.t[2];

        if (Sv0.vy > -400 && !S8(pEm->Timer2))
        {
            pEm->Routine_2 = 4;
            pEm->Timer0 = (Rnd() & 0xF) + 30;
            pEm->Timer2 = 1;
            pEm->Timer1 = 0x40;
        }

        if ((EF->etc_flg & EM37_ATK_HIT) && !G.Player.Damage_cnt)
        {
            *(LONG*)&G.Player.Routine_0 = 0x202;
            G.Player.Damage_cnt |= 0x80;
            G.Player.pEnemy_ptr = (ULONG*)pEm;
            Pad_vib_set0(3, 0);  // Dual Shock vibration
            Pad_vib_set1(10, 250, 0);
        }

        if (Sv0.vz < -27000)
        {
            pEm->Cdir_y -= 0x20;
        }

        if (Sv0.vz > -19800)
        {
            pEm->Cdir_y += 0x20;
        }

        break;

    case 3:
        if (!S8(pEm->Timer2))
        {
            pEm->Cdir_z -= pEm->Timer1;
            pEm->Timer1 -= 8;
        }

        Em37_trans(pEm, pEm->pSin_parts_ptr);
        pP_ptr = pEm->pSin_parts_ptr + 3;
        Sv0.vx = 1500;
        Sv0.vy = 0;
        Sv0.vz = 0;
        ApplyMatrixSV(&pP_ptr->Workm, &Sv0, &Sv0);
        Sv0.vy += pP_ptr->Workm.t[1];
        Sv0.vz += pP_ptr->Workm.t[2];

        if (Sv0.vz < -27000)
        {
            pEm->Cdir_y -= 0x20;
        }

        if (Sv0.vz > -19800)
        {
            pEm->Cdir_y += 0x20;
        }

        if (Sv0.vy > -400 && !S8(pEm->Timer2))
        {
            pEm->Timer2 = 1;
            pEm->Timer1 = 0x40;
            pEm->Timer0 = (Rnd() & 0xF) + 20;
            pEm->Routine_2 = 4;
        }

        if ((EF->etc_flg & EM37_ATK_HIT) && !G.Player.Damage_cnt)
        {
            *(LONG*)&G.Player.Routine_0 = 0x202;
            G.Player.Damage_cnt |= 0x80;
            G.Player.pEnemy_ptr = (ULONG*)pEm;
            Pad_vib_set0(3, 0);  // Dual Shock vibration
            Pad_vib_set1(10, 250, 0);
        }

        break;

    case 4:
        if ((USHORT)pEm->Timer0-- == 0)
        {
            pEm->Routine_2 = 5;
            SET_MOVE(pEm, 0, 0, 63);
            pEm->Timer0 = 8;
        }

        pP_ptr = pEm->pSin_parts_ptr;
        pP_ptr->Cdir_z += pEm->Timer1;
        pP_ptr[1].Cdir_z -= pEm->Timer1;
        pP_ptr[2].Cdir_z -= pEm->Timer1;
        pP_ptr[3].Cdir_z -= pEm->Timer1 >> 1;
        pEm->Timer1 -= (SCHAR)pEm->Timer2 * 2;

        Em37_move(pEm, pEm->pSin_parts_ptr);

        pP_ptr = pEm->pSin_parts_ptr;

        X = pEm->Cdir_z + pP_ptr->Cdir_z + pP_ptr[1].Cdir_z + pP_ptr[2].Cdir_z + pP_ptr[3].Cdir_z;

        X &= 0xFFF;
        if (X > 0x800 && X < 0x1000)
        {
            pP_ptr->Cdir_z -= pEm->Timer1;
            pP_ptr[1].Cdir_z += pEm->Timer1;
            pP_ptr[2].Cdir_z += pEm->Timer1;
            pP_ptr[3].Cdir_z += pEm->Timer1 >> 1;

            Em37_move(pEm, pEm->pSin_parts_ptr);

            pEm->Timer1 = 0;
            pEm->Timer2 = 0;

            pEm->Timer0 = 5;
        }

        break;

    case 5:
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x40));
        pP_ptr->Size_x -= pEm->Timer0;
        pEm->Timer0 += 8;
        pEm->Cdir_z += 4;
        if (pP_ptr->Size_x < 0)
        {
            pP_ptr->Size_x = 0;
            *(LONG*)&pEm->Routine_0 = 1;
        }
    }
}

static VOID Em37_mv03_br(ENEMY_WORK* pEm)
{
}

static VOID Em37_mv03(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;  // this enemy's parts array

    pP_ptr = pEm->pSin_parts_ptr;

    switch (pEm->Routine_2)
    {
    case 0:
        SET_MOVE(pEm, 0, 0, 0);
        pEm->Routine_2 = 1;
        pEm->Neck_flg &= ~NECK_FLG_LOCK_BODY_YAW;

        pP_ptr = pEm->pSin_parts_ptr;
        pP_ptr->Be_flg |= 1;

        pEm->Cdir_z = -0x240;
        pEm->Cdir_y = 0;

        pEm->Cdir_x = Em37_mv03_dir_tbl[EF->No];

        ((EM36_FREE*)ENEMY_FREE(G.pEnemy[2]))->Syoku_flg |= 1 << (EF->No + 4);
        Snd_se_enem(0, pEm);

    case 1:
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x40));

        pP_ptr->Size_x += 0x40;
        if (pP_ptr->Size_x > 0xC00)
        {
            pEm->Routine_2 = 2;
            pEm->Timer3 = Rnd() & 1;

            SET_MOVE(pEm, pEm->Timer3 + 7, 0, 31);
        }

        if (pP_ptr->Size_x > 2024)  // turn Cdir_z toward its cap of 32
        {
            pEm->Cdir_z += 32;
            if (pEm->Cdir_z > 32)
            {
                pEm->Cdir_z = 32;
            }
        }

        break;

    case 2:
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x80));

        pP_ptr->Size_x += 0x40;
        if (pP_ptr->Size_x > 0x1000)
        {
            pP_ptr->Size_x = 0x1000;
            pEm->Routine_2 = 3;
            pEm->Timer0 = (Rnd() & 0xF) + 10;
        }

        if (Em37_mv03_tbl[pEm->Timer3][0] < pEm->Move_cnt && pEm->Move_cnt < Em37_mv03_tbl[pEm->Timer3][1])
        {
            pEm->Cdir_z += 8;
        }

        break;

    case 3:
        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x80)))
        {
            pEm->Routine_2 = 4;
            SET_MOVE(pEm, 0, 0, 31);
        }

        if (Em37_mv03_tbl[pEm->Timer3][0] < pEm->Move_cnt && pEm->Move_cnt < Em37_mv03_tbl[pEm->Timer3][1])
        {
            pEm->Cdir_z += 8;
        }

        if (Em37_mv03_tbl[pEm->Timer3][2] < pEm->Move_cnt && pEm->Move_cnt < Em37_mv03_tbl[pEm->Timer3][3])
        {
            pEm->Cdir_z += 4;

            if ((EF->etc_flg & EM37_ATK_HIT1) && !G.Player.Damage_cnt && G.pEnemy[2]->Life >= 0)  // body still alive
            {
                if (Pl_life_down(15, 0) == 2)
                {
                    *(LONG*)&G.Player.Routine_0 = 3;
                }
                else
                {
                    // the dead Kan parameter carries the Cdir_ck() result
                    Kan = Cdir_ck(pEm, &G.Player);
                    *(LONG*)&G.Player.Routine_0 = ((~Kan & 1) << 8) + 5;

                    if (pEm->L_pl > 6000)
                    {
                        *(LONG*)&G.Player.Routine_0 = 0x205;
                        G.Player.Cdir_y = 0xD80;
                        if (EF->No < 2)
                        {
                            G.Player.Cdir_y = 0x280;
                        }
                    }
                }

                G.Player.Damage_cnt |= 0x80;
                G.Player.pEnemy_ptr = (ULONG*)pEm;
                G.Player.pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
                G.Player.pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
                Snd_se_enem(3, pEm);
                Pad_vib_set0(3, 0);  // Dual Shock vibration
                Pad_vib_set1(10, 250, 0);
            }
        }

        break;

    case 4:
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x80));
        pP_ptr->Size_x -= 0x40;
        if (pP_ptr->Size_x < 0)
        {
            pP_ptr->Size_x = 0;
            *(LONG*)&pEm->Routine_0 = 1;

            ((EM36_FREE*)ENEMY_FREE(G.pEnemy[2]))->Syoku_flg &= ~(1 << (EF->No + 4));
        }
    }
}

static VOID Em37_mv04_br(ENEMY_WORK* pEm)
{
}

static VOID Em37_mv04(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pTa;  // player's parts (aim target)

    switch (pEm->Routine_2)
    {
    case 0:
        SET_MOVE(pEm, (Rnd() & 3) + 9, Rnd() % 90, 63);
        pEm->Routine_2 = 1;

        pEm->Timer1 = (Rnd() & 0xF) + 60;
        pEm->Timer2 = 3;

    case 1:
        pTa = G.Player.pSin_parts_ptr;
        Goto00_x(pEm, pTa->Workm.t[1], pTa->Workm.t[2], 8);

        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x40));

        if ((USHORT)pEm->Timer1-- == 0)
        {
            SET_MOVE(pEm, (Rnd() % 3) + 9, Rnd() % 90, 63);
            pEm->Timer0 = (Rnd() & 0xF) + 60;    // Timer1 is not reloaded and wraps
        }
    }
}

static VOID Em37_mv05_br(ENEMY_WORK* pEm)
{
}

static VOID Em37_mv05(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;  // this enemy's parts array
    register PARTS_W* pTa;     // player's parts (aim target)

    pP_ptr = pEm->pSin_parts_ptr;

    switch (pEm->Routine_2)
    {
    case 0:
        SET_MOVE(pEm, 0, 0, 0);
        pEm->Routine_2 = 1;

        pP_ptr->Be_flg |= 1;

        pEm->Cdir_z = -0x20;
        pEm->Cdir_y = 0;
        pTa = G.Player.pSin_parts_ptr;
        pEm->Cdir_x = Direction_ck(pEm->Pos_y, -pEm->Pos_z, pTa->Workm.t[1], -pTa->Workm.t[2]);

    case 1:
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x40));

        pP_ptr->Size_x += 0x40;
        if (pP_ptr->Size_x > 0x800)
        {
            pEm->Routine_2 = 2;
            SET_MOVE(pEm, 9, 0, 31);
        }

        break;

    case 2:
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x80));

        pP_ptr->Size_x += 0x40;
        if (pP_ptr->Size_x > 0x1000)
        {
            pP_ptr->Size_x = 0x1000;
            *(LONG*)&pEm->Routine_0 = 0x401;
        }
    }
}

static VOID Em37_mv06_br(ENEMY_WORK* pEm)
{
}

static VOID Em37_mv06(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;  // this enemy's parts array

    pP_ptr = pEm->pSin_parts_ptr;

    switch (pEm->Routine_2)
    {
    case 0:
        SET_MOVE(pEm, 0, 0, 31);
        pEm->Routine_2 = 1;

    case 1:
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x80));
        pP_ptr->Size_x -= 0x40;
        if (pP_ptr->Size_x < 0)
        {
            pP_ptr->Size_x = 0;
            *(LONG*)&pEm->Routine_0 = 1;
        }
    }
}

static VOID Em37_mv07_br(ENEMY_WORK* pEm)
{
}

static VOID Em37_mv07(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pTa;  // player's parts (aim target)

    switch (pEm->Routine_2)
    {
    case 0:
        pEm->Routine_2 = 1;
        SET_MOVE(pEm, 7, 0, 31);

    case 1:
        pTa = G.Player.pSin_parts_ptr;
        Goto00_x(pEm, pTa->Workm.t[1] - 500, pTa->Workm.t[2], 0x40);

        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x80)))
        {
            *(LONG*)&pEm->Routine_0 = 0x401;
        }
    }
}

static VOID Em37_mv08_br(ENEMY_WORK* pEm)
{
}

static VOID Em37_mv08(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;  // this enemy's parts array
    SVECTOR Sv0;               // unused; reserves a stack slot

    // motion number per tentacle slot (EF->No)
    UCHAR Mot_tbl[4] =
    {
        14,   // 0 //
        14,   // 1 //
        16,   // 2 //
        15    // 3 //
    };

    pP_ptr = pEm->pSin_parts_ptr;

    switch (pEm->Routine_2)
    {
    case 0:
        SET_MOVE(pEm, Mot_tbl[EF->No], 0, 0);
        pP_ptr->Be_flg |= 1;

        if (EF->No == 1)
        {
            pP_ptr->Be_flg |= EM37_PARTS_BE_HIDDEN;
            EF->Nemoto_no = 2;
        }

        pEm->Cdir_x = 0;
        pEm->Cdir_y = 0;
        pEm->Cdir_z = 0;
        pP_ptr->Size_x = 0;
        break;

    case 1:
        pEm->Routine_2 = 2;
        EF->Nemoto_no = 1;

        Snd_se_enem(0, pEm);

    case 2:
        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));

        pP_ptr->Size_x += 0x100;
        if (pP_ptr->Size_x > 0x1000)
        {
            pP_ptr->Size_x = 0x1000;
        }

        break;

    case 3:
        SET_MOVE(pEm, 0, 0, 7);
        pEm->Timer0 = 0;
        pEm->Routine_2 = 4;

        Snd_se_enem(2, pEm);

        EF->Q_timer = 7;

    case 4:
        if (pEm->Timer0 < 5)
        {
            pEm->Pos_x -= pEm->Timer0 * 10;
        }

        if (pEm->Timer0 >= 6 && pEm->Timer0 < 35)
        {
            pEm->Pos_x += 10;
        }

        if (pEm->Timer0 == 36)
        {
            pEm->Routine_2 = 5;
        }

        pEm->Timer0++;

        break;

    case 5:
        pEm->Timer0 = 0;
        break;

    case 6:
        if (pEm->Timer0 < 20)
        {
            pEm->Pos_x -= pEm->Timer0;
        }

        if (pEm->Timer0 >= 16 && pEm->Timer0 < 180)
        {
            pEm->Pos_x += (Rnd() & 0xF) * (1 - (pEm->Timer0 & 1) * 2);
            pEm->Pos_y += (Rnd() & 0xF) * (1 - (pEm->Timer0 & 1) * 2);
            pEm->Pos_z += (Rnd() & 0xF) * (1 - (pEm->Timer0 & 1) * 2);
        }
        if (pEm->Timer0 > 160)
        {
            pEm->Pos_x += 5;
        }

        if (pEm->Timer0 == 180)
        {
            pEm->Routine_2 = 7;
        }

        pEm->Timer0++;

    case 7:
        break;

    case 8:
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x200));
        pP_ptr->Size_x -= 0x40;

        if (EF->No >= 2)
        {
            pEm->Cdir_y += 0x10;
        }
        else
        {
            pEm->Cdir_y -= 0x10;
        }
        if (pP_ptr->Size_x < 0x800)
        {
            pP_ptr->Size_x = 0;
            pEm->Routine_2 = 9;

            Snd_se_enem(0, pEm);
        }

    case 9:
        break;
    }
}

static VOID Em37_mv09_br(ENEMY_WORK* pEm)
{
}

static VOID Em37_mv09(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;  // this enemy's parts array
    register LONG X;           // summed z rotation, wrapped to 0..0xFFF; past 0x800 ends the curl
    SVECTOR Sv0;               // tip probe: 1500 along parts[3]; only vy and vz get its world position added

    pP_ptr = pEm->pSin_parts_ptr;

    switch (pEm->Routine_2)
    {
    case 0:
        SET_MOVE(pEm, 0, 0, 0);
        pEm->Cdir_x = Em37_mv08_tbl[EF->No][3];
        pEm->Cdir_y = Em37_mv08_tbl[EF->No][4];
        pEm->Cdir_z = Em37_mv08_tbl[EF->No][5];
        pEm->Timer1 = 0x40;
        pEm->Timer2 = 0;
        pEm->Timer0 = 0;
        EF->Nemoto_no = 2;
        pEm->Routine_2 = 1;
        pP_ptr->Be_flg |= 1;
        pP_ptr->Size_x = 0;

        pEm->nOba = 4;

        Snd_se_enem(0, pEm);

    case 1:
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x40));

        pP_ptr->Size_x += pEm->Timer0;
        pEm->Timer0 += 8;
        if (pP_ptr->Size_x > 0xC00)
        {
            pEm->Routine_2 = 2;
            SET_MOVE(pEm, 2, 0, 31);
        }

        pEm->Cdir_z -= pEm->Timer1;
        pEm->Timer1 -= 4;
        break;

    case 2:
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x80));

        pP_ptr->Size_x += pEm->Timer0;
        pEm->Timer0 += 0x10;
        if (pP_ptr->Size_x > 0x1000)
        {
            pP_ptr->Size_x = 0x1000;
            pEm->Routine_2 = 3;
            Snd_se_enem(15, pEm);
        }

    case 3:
        pEm->Cdir_z -= pEm->Timer1;

        if (pEm->Routine_2 == 3)
        {
            pEm->Timer1 -= 4;
        }

        Em37_trans(pEm, pEm->pSin_parts_ptr);
        pP_ptr = pEm->pSin_parts_ptr + 3;
        Sv0.vx = 1500;
        Sv0.vy = 0;
        Sv0.vz = 0;
        ApplyMatrixSV(&pP_ptr->Workm, &Sv0, &Sv0);
        Sv0.vy += pP_ptr->Workm.t[1];
        Sv0.vz += pP_ptr->Workm.t[2];

        if (Sv0.vy > 0 && !S8(pEm->Timer2))
        {
            pEm->Routine_2 = 4;
        }

        if (Sv0.vy < -5000 && !S8(pEm->Timer2))
        {
            pEm->Routine_2 = 4;
        }

        if (Sv0.vz < -27000 && !S8(pEm->Timer2))
        {
            pEm->Routine_2 = 4;
        }

        if (Sv0.vz > -19800 && !S8(pEm->Timer2))
        {
            pEm->Routine_2 = 4;
        }

        break;

    case 4:
        pEm->Timer1 = 0x40;
        pEm->Timer0 = 60;
        pEm->Routine_2 = 5;
        pEm->Timer2 = 1;
        EF->Nemoto_no = 1;

        Snd_se_enem(2, pEm);

        EF->Q_timer = 7;

    case 5:
        if ((USHORT)pEm->Timer0-- == 0)
        {
            pEm->Routine_2 = 6;
            SET_MOVE(pEm, 0, 0, 63);
            pEm->Timer0 = 8;

            EF->Pos_x = pP_ptr[3].Workm.t[0] - pP_ptr->Workm.t[0];
            EF->Size_x = pP_ptr->Size_x;
            EF->Px = pP_ptr->Workm.t[0];
        }

        pP_ptr->Cdir_z += pEm->Timer1;
        pP_ptr[1].Cdir_z -= pEm->Timer1;
        pP_ptr[2].Cdir_z -= pEm->Timer1;
        pP_ptr[3].Cdir_z -= pEm->Timer1 >> 1;
        pEm->Timer1 -= (SCHAR)pEm->Timer2 * 2;

        if (!pEm->Timer1)
        {
            pEm->Timer0 = 0;
        }

        Em37_move(pEm, pEm->pSin_parts_ptr);
        pP_ptr = pEm->pSin_parts_ptr;

        X = pEm->Cdir_z + pP_ptr->Cdir_z + pP_ptr[1].Cdir_z + pP_ptr[2].Cdir_z + pP_ptr[3].Cdir_z;

        X &= 0xFFF;
        if (X > 0x800 && X < 0x1000)
        {
            pP_ptr->Cdir_z -= pEm->Timer1;
            pP_ptr[1].Cdir_z += pEm->Timer1;
            pP_ptr[2].Cdir_z += pEm->Timer1;
            pP_ptr[3].Cdir_z += pEm->Timer1 >> 1;

            Em37_move(pEm, pEm->pSin_parts_ptr);
            pEm->Timer1 = 0;
            pEm->Timer2 = 0;
        }

        break;

    case 6:
        pEm->Timer0 = 0;
        break;

    case 7:
        if (pEm->Timer0 < 10)
        {
            pP_ptr->Cdir_z -= pEm->Timer0 * 2;
            pP_ptr[1].Cdir_z += pEm->Timer0 * 2;
            pP_ptr[2].Cdir_z += pEm->Timer0 * 2;
            pP_ptr[3].Cdir_z += pEm->Timer0;
            Em37_move(pEm, pEm->pSin_parts_ptr);
        }

        if (pEm->Timer0 >= 8 && pEm->Timer0 < 175)
        {
            pEm->Pos_x += (Rnd() & 0xF) * (1 - (pEm->Timer0 & 1) * 2);
            pEm->Pos_y += (Rnd() & 0xF) * (1 - (pEm->Timer0 & 1) * 2);
            pEm->Pos_z += (Rnd() & 0xF) * (1 - (pEm->Timer0 & 1) * 2);
        }

        if (pEm->Timer0 > 165)
        {
            pP_ptr->Cdir_z += 4;
            pP_ptr[1].Cdir_z -= 4;
            pP_ptr[2].Cdir_z -= 4;
            pP_ptr[3].Cdir_z -= 2;
            Em37_move(pEm, pEm->pSin_parts_ptr);
        }
        if (pEm->Timer0 == 180)
        {
            pEm->Routine_2 = 8;
        }

        pEm->Timer0++;

    case 8:
        break;

    case 9:
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x40));
        pP_ptr->Size_x -= pEm->Timer0;
        pEm->Timer0 += 4;
        pEm->Cdir_z += 8;
        if (pP_ptr->Size_x < 0)
        {
            pP_ptr->Size_x = 0;
            pEm->Routine_2 = 10;

            Snd_se_enem(0, pEm);
        }
    }
}

static VOID Em37_mv0a_br(ENEMY_WORK* pEm)
{
}

static VOID Em37_mv0a(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;  // this enemy's parts array

    pP_ptr = pEm->pSin_parts_ptr;

    switch (pEm->Routine_2)
    {
    case 0:
        SET_MOVE(pEm, 0, 0, 0);
        pEm->Routine_2 = 1;

        pP_ptr = pEm->pSin_parts_ptr;
        pP_ptr->Be_flg |= 1;

        pEm->Cdir_x = Em37_mv08_tbl[EF->No][0];
        pEm->Cdir_y = Em37_mv08_tbl[EF->No][1];
        pEm->Cdir_z = Em37_mv08_tbl[EF->No][2];

        EF->Nemoto_no = 0;

        Snd_se_enem(0, pEm);

    case 1:
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x40));

        pP_ptr->Size_x += 0x40;
        if (pP_ptr->Size_x > 0x800)
        {
            pEm->Routine_2 = 2;
            SET_MOVE(pEm, (EF->No % 3) + 9, 0, 31);
        }

        break;

    case 2:
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x80));

        pP_ptr->Size_x += 0x40;
        if (pP_ptr->Size_x > 0x1000)
        {
            pP_ptr->Size_x = 0x1000;
            pEm->Routine_2 = 3;
            pEm->Timer0 = (Rnd() & 0xF) + 30;
        }
        break;

    case 3:
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x40));

        if ((USHORT)pEm->Timer0-- == 0)
        {
            SET_MOVE(pEm, (Rnd() % 3) + 9, Rnd() % 90, 63);
            pEm->Timer0 = (Rnd() & 0xF) + 60;
        }
        break;

    case 4:
        pEm->Routine_2 = 5;
        SET_MOVE(pEm, (Rnd() & 1) + 7, 0, 31);

    case 5:
        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x80)))
        {
            pEm->Routine_2 = 3;
            SET_MOVE(pEm, (Rnd() % 3) + 9, 0, 63);
            pEm->Timer0 = (Rnd() & 0xF) + 30;
        }
    }
}

static VOID Em37_mv0b_br(ENEMY_WORK* pEm)
{
}

static VOID Em37_mv0b(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;  // this enemy's parts array
    register LONG X;           // summed z rotation (wrapped to 0..0xFFF); in states 6-8 the x distance left to EF->Pos_x
    register LONG Ck;          // random start-pose row group (0, 4, 8 or 12) added to the slot number in Em37_mv0b_tbl
    SVECTOR Sv0;               // tip probe: 1500 along parts[3]; only vy and vz get its world position added

    pP_ptr = pEm->pSin_parts_ptr;

    switch (pEm->Routine_2)
    {
    case 0:
        SET_MOVE(pEm, 0, 0, 0);
        Ck = (Rnd() & 3) << 2;

        pEm->Cdir_x = Em37_mv0b_tbl[EF->No + Ck][0];
        pEm->Cdir_y = Em37_mv0b_tbl[EF->No + Ck][1];
        pEm->Cdir_z = Em37_mv0b_tbl[EF->No + Ck][2];

        pEm->Timer1 = 0x40;
        pEm->Timer2 = 0;
        pEm->Timer0 = 0;

        EF->Nemoto_no = 0;
        pEm->Routine_2 = 1;
        pP_ptr->Be_flg |= 1;
        pP_ptr->Size_x = 0;

        Snd_se_enem(0, pEm);

        ((EM36_FREE*)ENEMY_FREE(G.pEnemy[2]))->Syoku_flg &= ~(1 << (EF->No + 4));

    case 1:
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x40));

        pP_ptr->Size_x += pEm->Timer0;
        pEm->Timer0 += 8;
        if (pP_ptr->Size_x > 0xC00)
        {
            pEm->Routine_2 = 2;
            SET_MOVE(pEm, 2, 0, 31);
        }

        pEm->Cdir_z -= pEm->Timer1;
        pEm->Timer1 -= 4;
        break;

    case 2:
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x80));

        pP_ptr->Size_x += pEm->Timer0;
        pEm->Timer0 += 0x10;
        if (pP_ptr->Size_x > 0x1000)
        {
            pP_ptr->Size_x = 0x1000;
            pEm->Routine_2 = 3;

            Snd_se_enem(15, pEm);
        }

    case 3:
        pEm->Cdir_z -= pEm->Timer1;

        if (pEm->Routine_2 == 3)
        {
            pEm->Timer1 -= 4;
        }

        Em37_trans(pEm, pEm->pSin_parts_ptr);
        pP_ptr = pEm->pSin_parts_ptr + 3;
        Sv0.vx = 1500;
        Sv0.vy = 0;
        Sv0.vz = 0;
        ApplyMatrixSV(&pP_ptr->Workm, &Sv0, &Sv0);
        Sv0.vy += pP_ptr->Workm.t[1];
        Sv0.vz += pP_ptr->Workm.t[2];

        if (Sv0.vy > 0 && !S8(pEm->Timer2))
        {
            pEm->Routine_2 = 4;
        }

        if (Sv0.vy < -5000 && !S8(pEm->Timer2))
        {
            pEm->Routine_2 = 4;
        }

        if (Sv0.vz < -27000 && !S8(pEm->Timer2))
        {
            pEm->Routine_2 = 4;
        }

        if (Sv0.vz > -19800 && !S8(pEm->Timer2))
        {
            pEm->Routine_2 = 4;
        }

        if ((EF->etc_flg & EM37_ATK_HIT) && !G.Player.Damage_cnt)
        {
            // the dead Kan parameter carries the Cdir_ck() result
            Pl_life_down(15, 1);
            Kan = Cdir_ck(pEm, &G.Player);
            *(LONG*)&G.Player.Routine_0 = ((~Kan & 1) << 8) + 5;

            G.Player.Damage_cnt |= 0x80;
            G.Player.pEnemy_ptr = (ULONG*)pEm;
            G.Player.pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
            G.Player.pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
            Pad_vib_set0(3, 0);  // Dual Shock vibration
            Pad_vib_set1(5, 250, 0);
        }

        break;

    case 4:
        pEm->Timer1 = 0x40;
        pEm->Timer0 = 60;
        pEm->Routine_2 = 5;
        pEm->Timer2 = 1;

        Snd_se_enem(2, pEm);

        EF->Q_timer = 7;
        EF->Part4_state = 1;  // read only by Em37_part4_reveal_toggle, which nothing calls

    case 5:
        if ((USHORT)pEm->Timer0-- == 0)
        {
            pEm->Routine_2 = 6;
            SET_MOVE(pEm, 0, 0, 63);
            pEm->Timer0 = 8;

            EF->Pos_x = pEm->Pos_x + 0x2000;
            EF->Size_x = pP_ptr->Size_x;
        }

        pP_ptr->Cdir_z += pEm->Timer1;
        pP_ptr[1].Cdir_z -= pEm->Timer1;
        pP_ptr[2].Cdir_z -= pEm->Timer1;
        pP_ptr[3].Cdir_z -= pEm->Timer1 >> 1;
        pEm->Timer1 -= (SCHAR)pEm->Timer2 * 2;

        if (!pEm->Timer1)
        {
            pEm->Timer0 = 0;
        }

        Em37_move(pEm, pEm->pSin_parts_ptr);
        pP_ptr = pEm->pSin_parts_ptr;

        X = pEm->Cdir_z + pP_ptr->Cdir_z + pP_ptr[1].Cdir_z + pP_ptr[2].Cdir_z + pP_ptr[3].Cdir_z;

        X &= 0xFFF;
        if (X > 0x800 && X < 0x1000)
        {
            pP_ptr->Cdir_z -= pEm->Timer1;
            pP_ptr[1].Cdir_z += pEm->Timer1;
            pP_ptr[2].Cdir_z += pEm->Timer1;
            pP_ptr[3].Cdir_z += pEm->Timer1 >> 1;

            Em37_move(pEm, pEm->pSin_parts_ptr);
            pEm->Timer1 = 0;
            pEm->Timer2 = 0;
        }

        break;

    case 6:
        EF->etc_flg |= EM37_SIZE_HOLD;

        pP_ptr->Be_flg &= ~EM37_PARTS_BE_SIZE_SCALE;
        pP_ptr->Be_flg |= EM37_PARTS_BE_SIZE_SCALE_FIXED;
        pP_ptr[1].Be_flg &= ~EM37_PARTS_BE_POS_SCALE_PARENT;

        X = EF->Pos_x - pEm->Pos_x;
        pP_ptr->Size_x = ((X << 8) / 0x2000 * EF->Size_x) >> 8;

        pEm->Timer0 = 0;
        break;

    case 7:
        if (pEm->Timer0 < 10)
        {
            pP_ptr->Cdir_z -= pEm->Timer0 * 2;
            pP_ptr[1].Cdir_z += pEm->Timer0 * 2;
            pP_ptr[2].Cdir_z += pEm->Timer0 * 2;
            pP_ptr[3].Cdir_z += pEm->Timer0;
            Em37_move(pEm, pEm->pSin_parts_ptr);
        }

        if (pEm->Timer0 >= 6 && pEm->Timer0 < 80)
        {
            pEm->Pos_x += (Rnd() & 0xF) * (1 - (pEm->Timer0 & 1) * 2);
            pEm->Pos_y += (Rnd() & 0xF) * (1 - (pEm->Timer0 & 1) * 2);
            pEm->Pos_z += (Rnd() & 0xF) * (1 - (pEm->Timer0 & 1) * 2);
        }

        if (pEm->Timer0 > 80)
        {
            pP_ptr->Cdir_z += 4;
            pP_ptr[1].Cdir_z -= 4;
            pP_ptr[2].Cdir_z -= 4;
            pP_ptr[3].Cdir_z -= 2;
            Em37_move(pEm, pEm->pSin_parts_ptr);
        }
        if (pEm->Timer0 == 90)
        {
            pEm->Routine_2 = 8;
        }

        X = EF->Pos_x - pEm->Pos_x;
        pP_ptr->Size_x = ((X << 8) / 0x2000 * EF->Size_x) >> 8;

        pEm->Timer0++;

    case 8:
        pEm->Timer2 = 0;
        SET_MOVE(pEm, 0, 0, 63);

        X = EF->Pos_x - pEm->Pos_x;
        pP_ptr->Size_x = ((X << 8) / 0x2000 * EF->Size_x) >> 8;

        break;

    case 9:
        pEm->Cdir_z--;
        pP_ptr->Size_x += 0x80;
        if (pP_ptr->Size_x > EF->Size_x)
        {
            pP_ptr->Size_x = EF->Size_x;

            pP_ptr->Be_flg |= EM37_PARTS_BE_SIZE_SCALE;
            pP_ptr->Be_flg &= ~EM37_PARTS_BE_SIZE_SCALE_FIXED;
            pP_ptr[1].Be_flg |= EM37_PARTS_BE_POS_SCALE_PARENT;
            EF->etc_flg &= ~EM37_SIZE_HOLD;

            pEm->Routine_2 = 10;

            Snd_se_enem(0, pEm);
        }

        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x40));
        break;

    case 10:
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x40));
        pP_ptr->Size_x -= pEm->Timer0;
        pEm->Timer0++;
        pEm->Cdir_z--;
        if (pP_ptr->Size_x < 0)
        {
            pP_ptr->Size_x = 0;
            *(LONG*)&pEm->Routine_0 = 1;
        }
    }
}

static VOID Em37_mv0c_br(ENEMY_WORK* pEm)
{
}

static VOID Em37_mv0c(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;  // this enemy's parts array

    pP_ptr = pEm->pSin_parts_ptr;

    switch (pEm->Routine_2)
    {
    case 0:
        SET_MOVE(pEm, 0, 0, 0);
        pEm->Routine_2 = 1;

        pP_ptr = pEm->pSin_parts_ptr;
        pP_ptr->Be_flg |= 1;

        pEm->Cdir_z = 0x40;
        pEm->Cdir_y = 0;

        pEm->Cdir_x = Em37_mv03_dir_tbl[EF->No];
        pEm->Cdir_x -= 0x400;

        ((EM36_FREE*)ENEMY_FREE(G.pEnemy[2]))->Syoku_flg |= 1 << (EF->No + 4);

    case 1:
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x40));

        pP_ptr->Size_x += 0x40;
        if (pP_ptr->Size_x > 0x1000)
        {
            pEm->Routine_2 = 2;
            SET_MOVE(pEm, 22, 0, 31);
            pP_ptr->Size_x = 0x1000;
        }

        break;

    case 2:
        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x80));
        pEm->Cdir_z += 8;
        break;

    case 3:
        pEm->Routine_2 = 4;
        SET_MOVE(pEm, 0, 0, 63);

    case 4:
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x40));
        pP_ptr->Size_x -= 0x80;
        if (pP_ptr->Size_x < 0)
        {
            pP_ptr->Size_x = 0;
            *(LONG*)&pEm->Routine_0 = 1;

            ((EM36_FREE*)ENEMY_FREE(G.pEnemy[2]))->Syoku_flg &= ~(1 << (EF->No + 4));
        }

        pEm->Cdir_z -= 4;
    }
}

static VOID Em37_mv0d_br(ENEMY_WORK* pEm)
{
}

static VOID Em37_mv0d(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;  // this enemy's parts array

    pP_ptr = pEm->pSin_parts_ptr;

    switch (pEm->Routine_2)
    {
    case 0:
        pP_ptr = pEm->pSin_parts_ptr;
        SET_MOVE(pEm, 0, 0, 0);
        pEm->Routine_2 = 1;
        pP_ptr->Be_flg |= 1;

        pEm->Cdir_z = Em37_mv0d_tbl[EF->No][1];
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x10);
        pEm->Cdir_x = 0;

        ((EM36_FREE*)ENEMY_FREE(G.pEnemy[2]))->Syoku_flg |= 1 << (EF->No + 4);
        Snd_se_enem(0, pEm);
        pEm->Be_flg |= EM_BE_EM37_STATE;

    case 1:
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x10);
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x40));

        pP_ptr->Size_x += 0x40;
        if (pP_ptr->Size_x > 0xDF4)
        {
            pEm->Routine_2 = 2;
            SET_MOVE(pEm, Em37_mv0d_tbl[EF->No][0], 0, 31);
            pEm->Timer1 = 0;
        }

        pEm->Cdir_z -= 8;
        break;

    case 2:
        pP_ptr->Size_x += 0x40;
        if (pP_ptr->Size_x > 0x1000)
        {
            pEm->Routine_2 = 3;
            pP_ptr->Size_x = 0x1000;
        }
        pEm->Timer3 = 0;

    case 3:
        if (pEm->Move_cnt > 20)
        {
            pEm->Cdir_z += pEm->Timer1;
            pEm->Timer1 += 8;
            if (pEm->Cdir_z > 0)
            {
                pEm->Cdir_z = 0;
            }
        }

        if (pEm->Move_cnt > 25 && pEm->Move_cnt < 33)
        {
            if (EF->etc_flg & EM37_ATK_HIT1)
            {
                if (!G.Player.Damage_cnt)
                {
                    Pl_life_down(15, 1);
                    G.Player.pEnemy_ptr = (ULONG*)pEm;
                    G.Player.Damage_cnt |= 0x80;
                    G.Player.pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
                    *(LONG*)&G.Player.Routine_0 = 0x305;
                    G.Player.pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
                    Snd_se_enem(3, pEm);
                    pEm->Timer3 = 1;
                    Pad_vib_set0(3, 0);  // Dual Shock vibration
                    Pad_vib_set1(10, 250, 0);
                }

                if ((EF->etc_flg & EM37_ATK_HIT1) && G.Player.Damage_cnt && !S8(pEm->Timer3) && G.Player.Life >= 0)
                {
                    Pl_life_down(10, 1);
                    G.Player.pEnemy_ptr = (ULONG*)pEm;
                    G.Player.Damage_cnt |= 0x80;
                    G.Player.pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
                    *(LONG*)&G.Player.Routine_0 = 0x405;
                    G.Player.pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
                    Snd_se_enem(3, pEm);
                    pEm->Timer3 = 1;
                    Pad_vib_set0(3, 0);  // Dual Shock vibration
                    Pad_vib_set1(10, 250, 0);
                }
            }
        }

        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x80));
        break;

    case 4:
        pEm->Routine_2 = 5;
        SET_MOVE(pEm, 0, 0, 63);

    case 5:
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x40));
        pP_ptr->Size_x -= 0x80;
        if (pP_ptr->Size_x < 0)
        {
            pP_ptr->Size_x = 0;
            *(LONG*)&pEm->Routine_0 = 1;

            ((EM36_FREE*)ENEMY_FREE(G.pEnemy[2]))->Syoku_flg &= ~(1 << (EF->No + 4));
            pEm->Be_flg &= ~EM_BE_EM37_STATE;
        }
    }
}

static VOID Em37_mv0e_br(ENEMY_WORK* pEm)
{
}

static VOID Em37_mv0e(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;  // this enemy's parts array
    SVECTOR Sv0;               // random spawn offset for the Esp_call spray effects

    pP_ptr = pEm->pSin_parts_ptr;

    switch (pEm->Routine_2)
    {
    case 0:
        pP_ptr = pEm->pSin_parts_ptr;
        SET_MOVE(pEm, 0, 0, 0);
        pEm->Routine_2 = 1;
        pP_ptr->Be_flg |= 1;

        pEm->Cdir_x = pEm->Cdir_y = pEm->Cdir_z = 0;

        ((EM36_FREE*)ENEMY_FREE(G.pEnemy[2]))->Syoku_flg |= 1 << (EF->No + 4);

        pEm->Be_flg |= EM_BE_DYING;
        G.pEnemy[EF->No + 7]->Be_flg |= EM_BE_DYING;

    case 1:
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x40));

        pP_ptr->Size_x += 0x100;
        if (pP_ptr->Size_x > 0x800)
        {
            pEm->Routine_2 = 2;
            SET_MOVE(pEm, (Rnd() & 3) + 17, 0, 31);
        }

        if (!(pEm->Move_cnt & 1))
        {
            Sv0.vx = 0x80 - Rnd();
            Sv0.vy = 0x80 - Rnd();
            Sv0.vz = 0x80 - Rnd();
            Esp_call(ESP_BIT(0x00, ESP_TYPE(Rnd() & 1, 2), (Rnd() << 3) + 0x2770), pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
        }
        break;

    case 2:
        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x80));
        pP_ptr->Size_x += 0x100;

        if (pP_ptr->Size_x > 0x1000)
        {
            pEm->Routine_2 = 3;
            SET_MOVE(pEm, (Rnd() & 1) + 17, 0, 31);
            EF->Nemoto_no = 1;
            pEm->Timer0 = (Rnd() & 0x1F) + 100;
            pEm->Timer1 = 0;
            pEm->Timer2 = 3;
        }

        if (!(pEm->Move_cnt & 3))
        {
            Sv0.vx = 0x80 - Rnd();
            Sv0.vy = 0x80 - Rnd();
            Sv0.vz = 0x80 - Rnd();
            Esp_call(ESP_BIT(0x00, ESP_TYPE(Rnd() & 1, 2), (Rnd() << 3) + 0x1FA0), pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
        }
        break;

    case 3:
        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x80)))
        {
            SET_MOVE(pEm, (Rnd() & 1) + 17, 0, 31);
        }

        if ((USHORT)pEm->Timer0-- == 0)
        {
            pEm->Routine_2 = 4;
            SET_MOVE(pEm, (Rnd() & 1) + 19, 0, 63);
            pEm->Timer2 = 3;
        }

        if (!(pEm->Move_cnt & 7))
        {
            Sv0.vx = 0x80 - Rnd();
            Sv0.vy = 0x80 - Rnd();
            Sv0.vz = 0x80 - Rnd();
            Esp_call(ESP_BIT(0x00, ESP_TYPE(Rnd() & 1, 0), (Rnd() << 3) + 0x1FA0), pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
        }
        break;

    case 4:
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x40));
        pEm->Pos_y += pEm->Timer0;
        if ((pEm->Timer0 += 2) > 60)
        {
            pEm->Timer0 += 30;
        }
        else
        {
            if (!(pEm->Move_cnt & 1))
            {
                Esp_call(ESP_BIT(0x00, ESP_TYPE(Rnd() & 1, 0), (Rnd() << 3) + 0x1FA0), pEm->Cdir_y, &pP_ptr->Workm, 0);
            }

            if (!(pEm->Move_cnt & 7))
            {
                Sv0.vx = 0x80 - Rnd();
                Sv0.vy = 0x80 - Rnd();
                Sv0.vz = 0x80 - Rnd();
                Esp_call(ESP_BIT(0x00, ESP_TYPE(Rnd() & 1, 2), (Rnd() << 3) + 0x1FA0), pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
            }
        }

        if (pEm->Pos_y > -50)
        {
            pEm->Pos_y -= pEm->Timer0;
            pEm->Timer0 = (SHORT)(pEm->Timer0 * -1) >> 4;

            {
                CHAR _t2 = pEm->Timer2;    // Timer2 before the decrement
                pEm->Timer2 = _t2 - 1;
                if (!_t2)
                {
                    pEm->Routine_2 = 5;
                    pEm->Timer0 = 150;
                }
            }
            Esp_call(ESP_BIT(0x00, ESP_TYPE(Rnd() & 1, 0), (Rnd() << 3) + 0x1FA0), pEm->Cdir_y, &pP_ptr->Workm, 0);
            Esp_call(ESP_BIT(0x00, ESP_TYPE(Rnd() & 1, 0), (Rnd() << 3) + 0x1FA0), pEm->Cdir_y, &pP_ptr[1].Workm, 0);
            Esp_call(ESP_BIT(0x00, ESP_TYPE(Rnd() & 1, 0), (Rnd() << 3) + 0x1FA0), pEm->Cdir_y, &pP_ptr[2].Workm, 0);
            Snd_se_enem(1, pEm);
            Pad_vib_set0(3, 0);  // Dual Shock vibration
            Pad_vib_set1(10, 250, 0);
        }
        break;

    case 5:
        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x40)))
        {
            SET_MOVE(pEm, (Rnd() & 1) + 19, 0, 63);
        }

        if ((USHORT)pEm->Timer0-- == 0)
        {
            SET_MOVE(pEm, ((Rnd() + Rnd()) % 3) + 9, 0, 127);
            pEm->Routine_2 = 6;
        }

        if (!(pEm->Timer0 & 3))
        {
            pP_ptr->Poly_rgb -= 0x10101;
        }

        if (!(pEm->Move_cnt & 1))
        {
            Sv0.vx = 0x80 - Rnd();
            Sv0.vy = 0x80 - Rnd();
            Sv0.vz = 0x80 - Rnd();
            Esp_call(ESP_BIT(0x00, ESP_TYPE(Rnd() & 1, 0), (Rnd() << 3) + 0x1FA0), pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
        }
        break;

    case 6:
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x20));
        pP_ptr->Size_x -= 6;
        pP_ptr->Size_y -= 0x20;
        pP_ptr->Size_z += 0x10;
        if ((pP_ptr->Poly_rgb & 0xFF) != 0x20)
        {
            pP_ptr->Poly_rgb--;
        }
        if (pP_ptr->Poly_rgb & 0xFF00)
        {
            pP_ptr->Poly_rgb -= 0x100;
        }
        if ((pP_ptr->Poly_rgb & 0xFF0000) != 0x300000)
        {
            pP_ptr->Poly_rgb -= 0x10000;
        }
        if (pEm->Hokan_flg == 0x40)
        {
            pEm->Routine_2 = 7;
        }
        break;

    case 7:
        break;
    }
}

static VOID Em37_mv0f_br(ENEMY_WORK* pEm)
{
}

static VOID Em37_mv0f(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;  // this enemy's parts array

    pP_ptr = pEm->pSin_parts_ptr;

    switch (pEm->Routine_2)
    {
    case 0:
        SET_MOVE(pEm, 13, 0, 0);
        pEm->Be_flg |= EM_BE_DYING;
        pEm->Cdir_x = pEm->Cdir_y = pEm->Cdir_z = 0;
        G.pEnemy[EF->No + 7]->Be_flg |= EM_BE_DYING;
        pP_ptr->Size_x = 0x1000;
        if (pEm->Sce_free0 & 1)
        {
            pEm->Routine_2 = 1;
        }
        break;

    case 1:
        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x40));
        break;

    case 2:
        *(LONG*)&pEm->Routine_0 = 0x801;
        EF->Nemoto_no = 0;
        pP_ptr->Size_x = 0;
        pEm->Be_flg &= ~EM_BE_DYING;
        G.pEnemy[EF->No + 7]->Be_flg &= ~EM_BE_DYING;
    }
}

static VOID Em37_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Em37_dm[pEm->Routine_1 - 1][pEm->Damage_no](pEm, Kan, Seq);
}

static VOID Em37_dm00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
}

static VOID Em37_dm01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
}

static VOID Em37_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Em37_die[pEm->Routine_1 - 1][pEm->Damage_no](pEm, Kan, Seq);
}

static VOID Em37_die00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
}

static VOID Em37_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Em37_sce[pEm->Routine_1](pEm, Kan, Seq);
}

static VOID Em37_sce00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
}

static VOID Em37_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
}

VOID PLDAMEGE_EM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Pldamage_Em37_tbl[pEm->Routine_1](pEm, Kan, Seq);
}

static VOID Em37_pldm00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    MATRIX M;       // rotation toward the body, used to build the push velocity
    SVECTOR Sv0;    // heading to the body (vy), then the speed vector (vx = 800)

    switch (pEm->Routine_2)
    {
    case 0:
        SET_MOVE(pEm, (pEm->Routine_1 & 1) + 3, 0, 3);
        pEm->Routine_2 = 1;
        pEm->Damage_cnt |= 0x80;

        Snd_se_stad(SE_NO((pEm->Routine_1 & 1) + 1) | SOUND_CORE_PL0, (VECTOR*)&pEm->Pos_x);

        pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH;

        Sv0.vy = Direction_ck(pEm->Pos_x, pEm->Pos_z, G.pEnemy[2]->Pos_x, G.pEnemy[2]->Pos_z);

        Sv0.vx = 0;
        Sv0.vz = 0;
        RotMatrix(&Sv0, &M);
        Sv0.vx = 800;
        Sv0.vy = 0;
        ApplyMatrixSV(&M, &Sv0, (SVECTOR*)&pEm->Spd_x);

    case 1:
        pEm->Routine_2 += Joint_move(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, JOINT_LATE(JOINT_FWD, 0x200));

        pEm->Pos_x += pEm->Spd_x;
        pEm->Pos_z += pEm->Spd_z;

        pEm->Spd_x >>= 1;
        pEm->Spd_z >>= 1;

        break;

    case 2:
        *(LONG*)&pEm->Routine_0 = 1;
        pEm->Damage_cnt = 0;

        pEm->Neck_flg &= ~(NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH);
    }
}

static VOID Em37_pldm01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case 0:
        SET_MOVE(pEm, 2, 6, 3);
        pEm->Routine_2 = 1;

        pEm->Spd_x = 800;
        pEm->Spd_z = 0;

        G.Status_flg |= STAT_PL_BUSY;
        pEm->Damage_cnt |= 0x80;
        pEm->Neck_flg = NECK_FLG_DISABLE;

        pEm->Be_flg |= EM_BE_DYING;

        Snd_se_stad(SOUND_CORE_PL1, (VECTOR*)&pEm->Pos_x);
        pEm->Timer2 = 5;

    case 1:
        pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x400));

    case 2:
        pEm->Pos_x -= 100;
        if (S8(pEm->Timer2))  // delay before the wall hit
        {
            S8(pEm->Timer2)--;
        }

        if ((pEm->Sca_info & 1) && !S8(pEm->Timer2))
        {
            pEm->Routine_2 = 3;
            SET_MOVE(pEm, 0, 0, 3);
            pEm->Spd_x = 0;
            Snd_se_stad(SOUND_CORE_PL2, (VECTOR*)&pEm->Pos_x);
            Snd_se_stad(SE_STAD(SE_BANK_ROOM, 0x29, SE_3D), (VECTOR*)&pEm->Pos_x);
            Pad_vib_set0(3, 0);  // Dual Shock vibration
            Pad_vib_set1(6, 250, 0);
        }
        break;

    case 3:
        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x400)))
        {
            SET_MOVE(pEm, 1, 0, 3);
            pEm->Routine_2 = 4;
        }
        break;

    case 4:
        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x400)))
        {
            SET_MOVE(pEm, 6, 0, 7);
            pEm->Routine_2 = 5;

            pEm->Be_flg &= ~EM_BE_DYING;

            pEm->Damage_cnt &= 0x7F;
            pEm->Neck_flg = 0;

            G.Status_flg &= ~STAT_PL_BUSY;
        }
        break;

    case 5:
        if (Joint_move(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, JOINT_LATE(JOINT_REV, 0x200)))
        {
            *(LONG*)&pEm->Routine_0 = 1;
        }
    }

    Add_speedXZ(pEm, 0x800);
}

static VOID func_801046AC(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    MATRIX M;   // rotation toward the body, used to build the push velocity
    SVECTOR Sv; // heading to the body (vy), then the speed vector (vx = 600)

    switch (pEm->Routine_2)
    {
    case 0:
        SET_MOVE(pEm, 4, 7, 7);
        pEm->Routine_2 = 1;
        pEm->Damage_cnt |= 0x80;
        Snd_se_stad(SOUND_CORE_PL2, (VECTOR*)&pEm->Pos_x);
        pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH;

        Sv.vy = Direction_ck((SHORT)pEm->Pos_x, (SHORT)pEm->Pos_z, (SHORT)G.pEnemy[2]->Pos_x, (SHORT)G.pEnemy[2]->Pos_z);
        Sv.vx = 0;
        Sv.vz = 0;
        RotMatrix(&Sv, &M);
        Sv.vx = 600;
        Sv.vy = 0;
        ApplyMatrixSV(&M, &Sv, (SVECTOR*)&pEm->Spd_x);

    case 1:
        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100)))
        {
            SET_MOVE(pEm, 3, 0, 3);
            pEm->Routine_2 = 2;
            pEm->Timer0 = 15;
        }
        pEm->Pos_x += pEm->Spd_x;
        pEm->Pos_z += pEm->Spd_z;
        pEm->Spd_x >>= 1;
        pEm->Spd_z >>= 1;
        break;

    case 2:
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x400));
        if ((USHORT)pEm->Timer0-- == 0)
        {
            SET_MOVE(pEm, 1, 0, 3);
            pEm->Routine_2 = 3;
        }
        break;

    case 3:
        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x400)))
        {
            SET_MOVE(pEm, 6, 0, 7);
            pEm->Routine_2 = 4;

            pEm->Be_flg &= ~EM_BE_DYING;

            pEm->Damage_cnt &= 0x7F;
            pEm->Neck_flg = 0;

            G.Status_flg &= ~STAT_PL_BUSY;
        }
        break;

    case 4:
        if (Joint_move(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, JOINT_LATE(JOINT_REV, 0x200)))
        {
            *(LONG*)&pEm->Routine_0 = 1;
        }
    }
}

static VOID Em37_pldm03(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    MATRIX M;   // rotation toward the body, used to build the push velocity
    SVECTOR Sv; // heading to the body (vy), then the speed vector (vx = 600)

    switch (pEm->Routine_2)
    {
    case 0:
        SET_MOVE(pEm, 5, 0, 7);
        pEm->Routine_2 = 1;
        pEm->Damage_cnt |= 0x80;
        Snd_se_stad(SOUND_CORE_PL2, (VECTOR*)&pEm->Pos_x);
        pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH;

        Sv.vy = Direction_ck((SHORT)pEm->Pos_x, (SHORT)pEm->Pos_z, (SHORT)G.pEnemy[2]->Pos_x, (SHORT)G.pEnemy[2]->Pos_z);
        Sv.vx = 0;
        Sv.vz = 0;
        RotMatrix(&Sv, &M);
        Sv.vx = 600;
        Sv.vy = 0;
        ApplyMatrixSV(&M, &Sv, (SVECTOR*)&pEm->Spd_x);

    case 1:
        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100)))
        {
            SET_MOVE(pEm, 3, 0, 3);
            pEm->Routine_2 = 2;
            pEm->Timer0 = 15;
        }
        pEm->Pos_x += pEm->Spd_x;
        pEm->Pos_z += pEm->Spd_z;
        pEm->Spd_x >>= 1;
        pEm->Spd_z >>= 1;
        if (pEm->Move_cnt == 3 || pEm->Move_cnt == 11)
        {
            Snd_se_walk(2, 0, pEm);
        }
        break;

    case 2:
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x400));
        if ((USHORT)pEm->Timer0-- == 0)
        {
            SET_MOVE(pEm, 1, 0, 3);
            pEm->Routine_2 = 3;
        }
        break;

    case 3:
        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x400)))
        {
            SET_MOVE(pEm, 6, 0, 7);
            pEm->Routine_2 = 4;

            pEm->Be_flg &= ~EM_BE_DYING;

            pEm->Damage_cnt &= 0x7F;
            pEm->Neck_flg = 0;

            G.Status_flg &= ~STAT_PL_BUSY;
        }
        break;

    case 4:
        if (Joint_move(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, JOINT_LATE(JOINT_REV, 0x200)))
        {
            *(LONG*)&pEm->Routine_0 = 1;
        }
    }
}

VOID PLDIE_EM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Pldie_Em37_tbl[pEm->Routine_1](pEm, Kan, Seq);
}

static VOID Em37_trans(ENEMY_WORK* pEm, PARTS_W* pP_ptr)
{
    RotMatrix((SVECTOR*)&pEm->Cdir_x, (MATRIX*)pEm->M);
    CompM(pEm->M, pP_ptr->M, &pP_ptr->Workm);
    CompM(&pP_ptr->Workm, pP_ptr[1].M, &pP_ptr[1].Workm);
    CompM(&pP_ptr[1].Workm, pP_ptr[2].M, &pP_ptr[2].Workm);
    CompM(&pP_ptr[2].Workm, pP_ptr[3].M, &pP_ptr[3].Workm);
}

static VOID Em37_move(ENEMY_WORK* pEm, PARTS_W* pP_ptr)
{
    RotMatrix((SVECTOR*)&pP_ptr->Cdir_x, (MATRIX*)pP_ptr->M);
    RotMatrix((SVECTOR*)&pP_ptr[1].Cdir_x, (MATRIX*)pP_ptr[1].M);
    RotMatrix((SVECTOR*)&pP_ptr[2].Cdir_x, (MATRIX*)pP_ptr[2].M);
    RotMatrix((SVECTOR*)&pP_ptr[3].Cdir_x, (MATRIX*)pP_ptr[3].M);
}

static ULONG G5s_Jh_init(ENEMY_WORK* pEm, ULONG Mem_top)
{
    Mem_top = Jh_set(pEm, pEm->pSin_parts_ptr, G5s_jh0_head, Mem_top);
    Mem_top = Jh_set(pEm, pEm->pSin_parts_ptr, G5s_jh1_head, Mem_top);
    return Jh_set(pEm, pEm->pSin_parts_ptr, G5s_jh2_head, Mem_top);
}

static VOID G5s_Jh_move(ENEMY_WORK* pEm)
{
    register PARTS_W* pP_ptr;  // this enemy's parts array

    pP_ptr = pEm->pSin_parts_ptr;
    MulJh(pEm, pP_ptr, G5s_jh0_head);
    MulJh(pEm, pP_ptr, G5s_jh1_head);
    MulJh(pEm, pP_ptr, G5s_jh2_head);
    Jh_sort(pEm, pP_ptr);
}

static VOID Goto00_x(ENEMY_WORK* pEm, LONG Vec_y, LONG Vec_z, SHORT Add_dir)
{
    register SHORT Dir;  // y/z-plane angle from this enemy to the target (Direction_ck)
    USHORT Sa;           // angle error plus one step, tested against two steps to decide snap vs. turn

    Dir = Direction_ck(pEm->Pos_y, -pEm->Pos_z, Vec_y, -Vec_z);

    Sa = Add_dir + (Dir - pEm->Cdir_x);
    if ((Sa & 0xFFF) < Add_dir * 2)
    {
        pEm->Cdir_x = Dir;
    }
    else
    {
        pEm->Cdir_x -= Add_dir;
        if ((Sa & 0xFFF) < 0x801)
        {
            pEm->Cdir_x += Add_dir << 1;
        }
    }
}

static VOID Em37_ob_at(ENEMY_WORK* pEm)
{
    SVECTOR Sv;            // vector from attack point 0 to attack point 1; points 2 and 3 are 1/4 and 1/2 along it
    register PARTS_W* pP;  // walks parts 1 then 0 for the attack points; CSE folds base + 1 away

    pP = pEm->pSin_parts_ptr + 1;
    pEm->Atd[0].X = pP->Workm.t[0];
    pEm->Atd[0].Y = pP->Workm.t[1];
    pEm->Atd[0].Z = pP->Workm.t[2];
    pP--;
    pEm->Atd[1].X = pP->Workm.t[0];
    pEm->Atd[1].Y = pP->Workm.t[1];
    pEm->Atd[1].Z = pP->Workm.t[2];

    Sv.vx = pEm->Atd[1].X - pEm->Atd[0].X;
    Sv.vy = pEm->Atd[1].Y - pEm->Atd[0].Y;
    Sv.vz = pEm->Atd[1].Z - pEm->Atd[0].Z;

    pEm->Atd[2].X = pEm->Atd[0].X + (Sv.vx >> 2);
    pEm->Atd[2].Y = pEm->Atd[0].Y + (Sv.vy >> 2);
    pEm->Atd[2].Z = pEm->Atd[0].Z + (Sv.vz >> 2);

    pEm->Atd[3].X = pEm->Atd[0].X + (Sv.vx >> 1);
    pEm->Atd[3].Y = pEm->Atd[0].Y + (Sv.vy >> 1);
    pEm->Atd[3].Z = pEm->Atd[0].Z + (Sv.vz >> 1);

    pEm->At_em_no = 0xFF;

    EF->etc_flg &= ~(EM37_ATK_HIT | EM37_ATK_HIT1);

    EF->etc_flg |= Oba_ck_hit((ENEMY_WORK*)&G.Player, pEm) << 1;  // moves the 0/1 result into the EM37_ATK_HIT bit
}

static VOID Em37_ob_at1(ENEMY_WORK* pEm)
{
    SVECTOR Sv;            // vector from attack point 2 to attack point 1, halved for point 3
    register ENEMY_WORK* pO;  // owning tentacle, G.pEnemy[EF->No - 1], whose parts carry the attack points
    register PARTS_W* pP;  // walks that enemy's parts 3, 2, 1; CSE folds base + 3 away

    pO = G.pEnemy[EF->No - 1];

    pP = pO->pSin_parts_ptr + 3;
    pEm->Atd[0].X = pP->Workm.t[0];
    pEm->Atd[0].Y = pP->Workm.t[1];
    pEm->Atd[0].Z = pP->Workm.t[2];

    pP--;
    pEm->Atd[1].X = pP->Workm.t[0];
    pEm->Atd[1].Y = pP->Workm.t[1];
    pEm->Atd[1].Z = pP->Workm.t[2];
    pP--;
    pEm->Atd[2].X = pP->Workm.t[0];
    pEm->Atd[2].Y = pP->Workm.t[1];
    pEm->Atd[2].Z = pP->Workm.t[2];

    Sv.vx = pEm->Atd[1].X - pEm->Atd[2].X;
    Sv.vy = pEm->Atd[1].Y - pEm->Atd[2].Y;
    Sv.vz = pEm->Atd[1].Z - pEm->Atd[2].Z;

    pEm->Atd[3].X = pEm->Atd[2].X + (Sv.vx >> 1);
    pEm->Atd[3].Y = pEm->Atd[2].Y + (Sv.vy >> 1);
    pEm->Atd[3].Z = pEm->Atd[2].Z + (Sv.vz >> 1);

    pEm->At_em_no = 0xFF;

    ((EM37_FREE*)ENEMY_FREE(pO))->etc_flg &= ~(EM37_ATK_HIT | EM37_ATK_HIT1);

    ((EM37_FREE*)ENEMY_FREE(pO))->etc_flg |= Oba_ck_hit(pEm, (ENEMY_WORK*)&G.Player) * (EM37_ATK_HIT | EM37_ATK_HIT1);
}

static ENEMY_WORK* EM37_Set_enemy_work(UCHAR Id, ENEMY_WORK* pMoto)
{
    register LONG i;                // remaining scan count (32 down), not the table index; stored in Work_no
    register LONG Flg = 0;          // 1 if the enemy table end was extended and must be rolled back on failure
    register ENEMY_WORK* pEm;       // the new enemy work area
    register ENEMY_WORK** ppEm;     // table slot being scanned / claimed
    register ENEMY_WORK** pTmp;     // saved previous ppEnemy_end for rollback
    register GLOBAL* pG = &G;       // local alias for global G
    register ULONG Mem_top;         // bump pointer into the free work memory

    i = 0x20;

    ppEm = &pG->pEnemy[2];
    do
    {
        if (!((*ppEm)->Be_flg & EM_BE_ENABLED))
        {
            break;
        }

        ppEm++;
    }
    while (--i);

    if (ppEm >= pG->ppEnemy_end)
    {
        pTmp = pG->ppEnemy_end;
        pG->ppEnemy_end = ppEm + 1;
        Flg = 1;
    }

    Mem_top = (ULONG)pG->pFree_work;

    *ppEm = (ENEMY_WORK*)Mem_top;
    pEm = (ENEMY_WORK*)Mem_top;
    Mem_top += sizeof(ENEMY_WORK);

    if (Mem_top > EM_WORK_LIMIT - 1)
    {
        pEm->Be_flg = 0;
        if (Flg)
        {
            pG->ppEnemy_end = pTmp;
        }

        return 0;
    }

    pG->Enemy_num++;

    pEm->pSa_dat = pMoto->pSa_dat;
    pEm->pSeq_t_ptr = pMoto->pSeq_t_ptr;
    pEm->pKan_t_ptr = pMoto->pKan_t_ptr;
    pEm->pSub0_seq_t_ptr = pMoto->pSub0_seq_t_ptr;
    pEm->pSub0_kan_t_ptr = pMoto->pSub0_kan_t_ptr;
    pEm->pSub1_seq_t_ptr = pMoto->pSub1_seq_t_ptr;
    pEm->pSub1_kan_t_ptr = pMoto->pSub1_kan_t_ptr;
    pEm->pRoom_seq_t_ptr = pMoto->pRoom_seq_t_ptr;
    pEm->pRoom_kan_t_ptr = pMoto->pRoom_kan_t_ptr;
    pEm->pTmd = pMoto->pTmd;
    pEm->Poly_rgb = 0x808080;
    pEm->Model_type = pMoto->Model_type;
    pEm->Clut = pMoto->Clut;
    pEm->Tpage = pMoto->Tpage;
    pEm->pTmd2 = pEm->pTmd + 7;
    pEm->Id = pMoto->Id;
    pEm->Type = pMoto->Type;
    pEm->nFloor = pMoto->nFloor;
    pEm->Ground = pMoto->Ground;
    pEm->pTbefore_func = pMoto->pTbefore_func;
    pEm->pTafter_func = pMoto->pTafter_func;
    pEm->Sc_id = pMoto->Sc_id;
    pEm->Atd[0] = pMoto->Atd[0];
    pEm->Atd[1] = pMoto->Atd[1];
    pEm->Atd[2] = pMoto->Atd[2];
    pEm->Super_matrix = pMoto->Super_matrix;
    pEm->Super_vector = pMoto->Super_vector;
    pEm->pSuper = pMoto->pSuper;
    pEm->Old_x = pMoto->Old_x;
    pEm->Old_y = pMoto->Old_y;
    pEm->Old_z = pMoto->Old_z;
    pEm->Size = pMoto->Size;
    pEm->Em_set_flg = pMoto->Em_set_flg;
    pEm->nOba = pMoto->nOba;

    pEm->Pos_x = pMoto->Pos_x;
    pEm->Pos_y = pMoto->Pos_y;
    pEm->Pos_z = pMoto->Pos_z;
    pEm->Cdir_x = 0;
    pEm->Cdir_y = 0;
    pEm->Cdir_z = 0;
    *(LONG*)&pEm->M[0][0] = 0x1000;
    *(LONG*)&pEm->M[0][2] = 0;
    *(LONG*)&pEm->M[1][1] = 0x1000;
    *(LONG*)&pEm->M[2][0] = 0;
    *(LONG*)&pEm->M[2][2] = 0x1000;
    pEm->Be_flg = EM_BE_ENABLED;
    pEm->Work_no = i;
    *(LONG*)&pEm->Routine_0 = 0;
    pEm->Damage_flg = 0;
    pEm->Damage_cnt = 0;
    pEm->Status_flg = 0;
    pEm->In_screen = 0;
    pEm->Sce_flg = 0;
    pEm->Spl_flg = 0;
    pEm->Parts0_pos_y = 0x1000;
    pEm->Sce_free0 = 0;
    pEm->Sce_free1 = 0;
    pEm->Sce_free2 = 0;
    pEm->Sce_free3 = 0;
    pEm->Timer0 = 0;
    pEm->Timer1 = 0;
    pEm->Root_ck_cnt = pG->Enemy_num & 7;

    pEm->pTbefore_func = 0;
    pEm->pTafter_func = 0;
    pEm->pOn_om = 0;

    Mem_top = PartsWork_set(pEm, Mem_top);

    pG->pFree_work = (UCHAR*)Mem_top;

    return pEm;
}

static VOID Em37_hari_quake(ENEMY_WORK* pEm)
{
    ((EM36_FREE*)ENEMY_FREE(G.pEnemy[2]))->Q0_t &= ~(2 << EF->No);

    if (EF->Q_timer)
    {
        EF->Q_timer--;
        ((EM36_FREE*)ENEMY_FREE(G.pEnemy[2]))->Q0_t |= 2 << EF->No;
        Pad_vib_set1(3, 130, 0);  // Dual Shock vibration
        Pad_vib_fade_set(25, 130, 0, 3);
    }
}

static VOID Em37_part4_reveal_toggle(ENEMY_WORK* pEm)
{
    switch (EF->Part4_state)
    {
    case 1:
        pEm->pSin_parts_ptr[4].Be_flg = (pEm->pSin_parts_ptr[4].Be_flg & ~EM37_PARTS_BE_HIDDEN) | EM37_PARTS_BE_FREEZE_XFORM;
        EF->Part4_state = 2;
        EF->Part4_timer = 150;

    case 2:
        if ((SHORT)EF->Part4_timer-- == 0)
        {
            EF->Part4_state = 3;
        }
        break;

    case 3:
        pEm->pSin_parts_ptr[4].Be_flg = (pEm->pSin_parts_ptr[4].Be_flg | EM37_PARTS_BE_HIDDEN) & ~EM37_PARTS_BE_FREEZE_XFORM;
        EF->Part4_state = 0;
        break;
    case 0:
        break;
    }
}
