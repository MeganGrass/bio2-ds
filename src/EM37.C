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

#define EM_SUB_TU_DIRECTION_CK_SHORT_ARGS  // Direction_ck takes SHORT arguments (EM_SUB.H)
#include "EM37.H"
#include "MATRIX.H"
#include "EM_SUB.H"
#include "ESP.H"
#include "JOINT.H"
#include "MAIN.H"
#include "OBA.H"
#include "PAD.H"
#include "SCA.H"
#include "SCE1.H"
#include "SND.H"
#include "EM\EM_BE.H"
#include "FLAG\FLAG_STATUS.H"
#include "FLAG\FLAG_STOP.H"
#include "MEM_MAP.H"
#include "PL\PL_BE.H"
#include "PL\PL_ID.H"

#define EF      ((EM37_FREE*)EmFree(pEm))      // EM37_FREE of pEm
#define S8(x)   (*(SCHAR*)&(x))                // x (Timer2, Timer3) as a signed byte

static USHORT Em23_life = 0x12C;             // unused
static USHORT Em23_life_easy = 0x12C;        // unused
// unused life table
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
// unused life table, easy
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
static USHORT Em2b_life = 0xFA;              // unused
static USHORT Em2b_life_easy = 0xC8;         // unused
static USHORT Em23_life_flg40 = 0xF0;        // unused
static USHORT Em23_life_easy_flg40 = 0xF0;   // unused
// unused life table, flg40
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
// unused life table, flg40 easy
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
static USHORT Em2b_life_flg40 = 0xFA;        // unused
static USHORT Em2b_life_easy_flg40 = 0xC8;   // unused
// per-slot root offset from the body's parts[2]: x, y, z, SVECTOR pad
static SHORT Em37_pos_xyz[4][4] =
{
    { 965, -2243, -1933, 0 },    // 0 //
    { 1615, -706, -2440, 0 },    // 1 //
    { 1409, -683, 2495, 2048 },  // 2 //
    { 957, -2426, 1958, 2048 }   // 3 //
};
// Routine_0 handlers
static CODE_PTR Em37_routine_0[8] =
{
    &Em37_Init,      // EM_R0_INIT //
    &Em37_Move,      // EM_R0_MOVE //
    &Em37_Damage,    // EM_R0_DAMAGE //
    &Em37_Die,       // EM_R0_DIE //
    &Em37_Scenario,  // EM_R0_SCENARIO //
    0,               // 5 //
    0,               // 6 //
    &Em37_Dead       // EM_R0_DEAD //
};
// move dispatch by Type & 0x3F; both entries are the same
static CODE_PTR Em37_Move_type[2] =
{
    &Em37_Move_type00,  // 0 //
    &Em37_Move_type00   // 1 //
};
// type00 branch checks by Routine_1
static CODE_PTR Em37_mv_br_type00[16] =
{
    &Em37_mv00_br,  // EM37_R1_HIDDEN //
    &Em37_mv01_br,  // EM37_R1_REACH //
    &Em37_mv02_br,  // EM37_R1_CURL //
    &Em37_mv03_br,  // EM37_R1_STRIKE //
    &Em37_mv04_br,  // EM37_R1_WRITHE //
    &Em37_mv05_br,  // EM37_R1_STRETCH //
    &Em37_mv06_br,  // EM37_R1_SHRINK //
    &Em37_mv07_br,  // EM37_R1_TURN //
    &Em37_mv08_br,  // EM37_R1_BOOT //
    &Em37_mv09_br,  // EM37_R1_WHIP //
    &Em37_mv0a_br,  // EM37_R1_SWAY //
    &Em37_mv0b_br,  // EM37_R1_SWING //
    &Em37_mv0c_br,  // EM37_R1_SWEEP //
    &Em37_mv0d_br,  // EM37_R1_GRAB //
    &Em37_mv0e_br,  // EM37_R1_DEATH //
    &Em37_mv0f_br   // EM37_R1_WAIT //
};
// type00 move handlers by Routine_1
static CODE_PTR Em37_mv_type00[16] =
{
    &Em37_mv00,  // EM37_R1_HIDDEN //
    &Em37_mv01,  // EM37_R1_REACH //
    &Em37_mv02,  // EM37_R1_CURL //
    &Em37_mv03,  // EM37_R1_STRIKE //
    &Em37_mv04,  // EM37_R1_WRITHE //
    &Em37_mv05,  // EM37_R1_STRETCH //
    &Em37_mv06,  // EM37_R1_SHRINK //
    &Em37_mv07,  // EM37_R1_TURN //
    &Em37_mv08,  // EM37_R1_BOOT //
    &Em37_mv09,  // EM37_R1_WHIP //
    &Em37_mv0a,  // EM37_R1_SWAY //
    &Em37_mv0b,  // EM37_R1_SWING //
    &Em37_mv0c,  // EM37_R1_SWEEP //
    &Em37_mv0d,  // EM37_R1_GRAB //
    &Em37_mv0e,  // EM37_R1_DEATH //
    &Em37_mv0f   // EM37_R1_WAIT //
};
// type01 tables, empty
static CODE_PTR Em37_mv_br_type01[] = { };
static CODE_PTR Em37_mv_type01[] = { };
// Em37_mv03 Move_cnt windows per strike motion: [0]-[1] Cdir_z + 8, [2]-[3] Cdir_z + 4 and hit test
static UCHAR Em37_mv03_tbl[2][4] =
{
    { 30, 55, 60, 70 },  // 0 //
    { 38, 50, 52, 60 }   // 1 //
};
// per-slot Cdir_x for Em37_mv03 and (less 0x400) Em37_mv0c
static SHORT Em37_mv03_dir_tbl[4] =
{
    (ANGLE_90 - 128),   // 0 //
    (ANGLE_90 + 64),    // 1 //
    (ANGLE_270 - 96),   // 2 //
    (ANGLE_270 + 128)   // 3 //
};
// per-slot Cdir_x/y/z: columns 0-2 for Em37_mv0a, 3-5 for Em37_mv09
static SHORT Em37_mv08_tbl[4][6] =
{
    { (ANGLE_90 - 256), 0, 32, (ANGLE_180 + 256), 0, 128 },         // 0 //
    { (ANGLE_90 + ANGLE_45), 0, 32, (ANGLE_270 - 256), 0, 128 },    // 1 //
    { (ANGLE_180 + ANGLE_45), 0, 32, 64, 0, -64 },                  // 2 //
    { (ANGLE_270 + ANGLE_45), 0, 32, (ANGLE_180 - 128), 0, 128 }    // 3 //
};
// Em37_mv0b start Cdir_x/y/z (4th unused); row = slot + random group of 4
static SHORT Em37_mv0b_tbl[16][4] =
{
    { (ANGLE_180 - 128), 0, 128, 0 },       // 0 //
    { 64, 0, -64, 0 },                      // 1 //
    { 64, 0, -64, 0 },                      // 2 //
    { (ANGLE_90 + ANGLE_45), 0, 128, 0 },   // 3 //
    { ANGLE_180, 0, 128, 0 },               // 4 //
    { (ANGLE_180 + ANGLE_45), 0, 128, 0 },  // 5 //
    { (ANGLE_90 - 128), 0, 128, 0 },        // 6 //
    { ANGLE_180, 0, 128, 0 },               // 7 //
    { (ANGLE_270 - 128), 0, 128, 0 },       // 8 //
    { ANGLE_270, 0, 128, 0 },               // 9 //
    { (ANGLE_90 - 128), 0, 128, 0 },        // 10 //
    { (ANGLE_90 + 256), 0, 128, 0 },        // 11 //
    { (ANGLE_180 + 256), 0, 128, 0 },       // 12 //
    { (ANGLE_270 - 256), 0, 128, 0 },       // 13 //
    { 64, 0, -64, 0 },                      // 14 //
    { (ANGLE_180 - 128), 0, 128, 0 }        // 15 //
};
// Em37_mv0d per slot: motion number, start Cdir_z, third value unused
static SHORT Em37_mv0d_tbl[4][3] =
{
    { 0x17, -0x80, 0x22 },   // 0 //
    { 0x15, -0x100, 0x20 },  // 1 //
    { 0x15, -0x100, 0x20 },  // 2 //
    { 0x17, -0x80, 0x22 }    // 3 //
};
// damage handlers by [Routine_1 - 1][Damage_no], empty
static CODE_PTR Em37_dm[][9] = { };
// unused
static UCHAR Em37_Dm_cnt[18][2] =
{
    { 1, 2 },   // 0 //
    { 2, 1 },   // 1 //
    { 2, 1 },   // 2 //
    { 6, 1 },   // 3 //
    { 8, 2 },   // 4 //
    { 10, 2 },  // 5 //
    { 2, 1 },   // 6 //
    { 3, 1 },   // 7 //
    { 2, 2 },   // 8 //
    { 20, 3 },  // 9 //
    { 20, 3 },  // 10 //
    { 9, 0 },   // 11 //
    { 2, 1 },   // 12 //
    { 10, 0 },  // 13 //
    { 1, 0 },   // 14 //
    { 2, 0 },   // 15 //
    { 20, 0 },  // 16 //
    { 1, 0 }    // 17 //
};
// death handlers by [Routine_1 - 1][Damage_no], empty
static CODE_PTR Em37_die[][9] = { };
// scenario handlers by Routine_1, empty
static CODE_PTR Em37_sce[] = { };
// player damage handlers by Routine_1
static CODE_PTR Pldamage_Em37_tbl[5] =
{
    &Em37_pldm00,    // EM37_PLDM_HIT_0 //
    &Em37_pldm00,    // EM37_PLDM_HIT_1 //
    &Em37_pldm01,    // EM37_PLDM_SLIDE //
    &func_801046AC,  // EM37_PLDM_KNOCK //
    &Em37_pldm03     // EM37_PLDM_KNOCK_STEP //
};
// player death handlers by Routine_1, empty
static CODE_PTR Pldie_Em37_tbl[] = { };
// vertex-blend group 0, parts 0 and 1: {vertex, weight of part 0}
static JH_TBL G5s_jh0_tbl[30] =
{
    { 1, ONE },    // 0 //
    { 13, ONE },   // 1 //
    { 25, ONE },   // 2 //
    { 37, ONE },   // 3 //
    { 49, ONE },   // 4 //
    { 2, 3296 },   // 5 //
    { 14, 3296 },  // 6 //
    { 26, 3296 },  // 7 //
    { 38, 3296 },  // 8 //
    { 50, 3296 },  // 9 //
    { 3, 2496 },   // 10 //
    { 15, 2496 },  // 11 //
    { 27, 2496 },  // 12 //
    { 39, 2496 },  // 13 //
    { 51, 2496 },  // 14 //
    { 4, 1600 },   // 15 //
    { 16, 1600 },  // 16 //
    { 28, 1600 },  // 17 //
    { 40, 1600 },  // 18 //
    { 52, 1600 },  // 19 //
    { 5, 800 },    // 20 //
    { 17, 800 },   // 21 //
    { 29, 800 },   // 22 //
    { 41, 800 },   // 23 //
    { 53, 800 },   // 24 //
    { 6, 0 },      // 25 //
    { 18, 0 },     // 26 //
    { 30, 0 },     // 27 //
    { 42, 0 },     // 28 //
    { 54, 0 }      // 29 //
};
// header of blend group 0: 30 vertices
static JH_HEAD G5s_jh0_head[1] =
{
    { 0, 1, 30, 0, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0, { -3750, 0, 0, 0 }, G5s_jh0_tbl }  // 0 //
};
// vertex-blend group 1, parts 1 and 2: {vertex, weight of part 1}
static JH_TBL G5s_jh1_tbl[20] =
{
    { 7, 3072 },   // 0 //
    { 19, 3072 },  // 1 //
    { 31, 3072 },  // 2 //
    { 43, 3072 },  // 3 //
    { 55, 3072 },  // 4 //
    { 8, 2048 },   // 5 //
    { 20, 2048 },  // 6 //
    { 32, 2048 },  // 7 //
    { 44, 2048 },  // 8 //
    { 56, 2048 },  // 9 //
    { 9, 1024 },   // 10 //
    { 21, 1024 },  // 11 //
    { 33, 1024 },  // 12 //
    { 45, 1024 },  // 13 //
    { 57, 1024 },  // 14 //
    { 10, 0 },     // 15 //
    { 22, 0 },     // 16 //
    { 34, 0 },     // 17 //
    { 46, 0 },     // 18 //
    { 58, 0 }      // 19 //
};
// header of blend group 1: 20 vertices
static JH_HEAD G5s_jh1_head[1] =
{
    { 1, 2, 20, 0, 0, 0, 0, { -3750, 0, 0, 0 }, 0, 0, 0, 0, { -6753, 0, 0, 0 }, G5s_jh1_tbl }  // 0 //
};
// vertex-blend group 2, parts 2 and 3: {vertex, weight of part 2}
static JH_TBL G5s_jh2_tbl[16] =
{
    { 11, 3072 },  // 0 //
    { 23, 3072 },  // 1 //
    { 35, 3072 },  // 2 //
    { 47, 3072 },  // 3 //
    { 59, 3072 },  // 4 //
    { 12, 2048 },  // 5 //
    { 24, 2048 },  // 6 //
    { 36, 2048 },  // 7 //
    { 48, 2048 },  // 8 //
    { 60, 2048 },  // 9 //
    { 61, 1024 },  // 10 //
    { 62, 1024 },  // 11 //
    { 63, 1024 },  // 12 //
    { 64, 1024 },  // 13 //
    { 65, 1024 },  // 14 //
    { 0, 0 }       // 15 //
};
// header of blend group 2: 16 vertices
static JH_HEAD G5s_jh2_head[1] =
{
    { 2, 3, 16, 0, 0, 0, 0, { -6753, 0, 0, 0 }, 0, 0, 0, 0, { -8261, 0, 0, 0 }, G5s_jh2_tbl }  // 0 //
};

VOID EM_MAIN(ENEMY_WORK* pEm)
{
    register PARTS_W* pP_ptr;  // body parts[2] while following it, then this enemy's parts
    SVECTOR Sv;                // slot offset rotated by the body part's matrix

    if (!StopFlag(STOP_EM))
    {
        if (pEm->Type == TYPE_37_PROXY)
        {
            Em37_ob_at1(pEm);
            pEm->Be_flg &= ~EM_BE_ENABLED;
            return;
        }

        if (pEm->Damage_cnt & DAMAGE_CNT_MASK)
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
    if (pEm->pSin_parts_ptr->Be_flg & PARTS_BE_PRESENT)
    {
        G5s_Jh_move(pEm);
    }
}

static VOID Em37_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;   // this enemy's parts
    SVECTOR Sv;                 // slot offset rotated by the body matrix
    register ULONG i;           // G.pEnemy[] index of this enemy; slot is i - 3
    MATRIX M;                   // body (G.pEnemy[2]) rotation matrix
    register GLOBAL* pG = &G;
    register ENEMY_WORK* pKem;  // Type 8 collision proxy

    *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM37_R1_HIDDEN, RNO_INIT);

    pEm->Damage_flg = 0;
    pEm->Sce_flg = SCE_FLG_CLEAR;
    pEm->Down_cnt = 0;
    pEm->Damage_cnt = DAMAGE_CNT_NONE;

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

    if (pEm->Type == TYPE_37_PROXY)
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

    SetMove(pEm, 0, 0, 0);

    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);

    G.pPldamage_Em[pEm->Id - PLD_COUNT] = PLDAMEGE_EM;
    G.pPldie_Em[pEm->Id - PLD_COUNT] = PLDIE_EM;

    pEm->Be_flg |= (EM_BE_FALLING | SC_AT);

    pP_ptr = pEm->pSin_parts_ptr;
    pP_ptr->Be_flg |= EM37_PARTS_BE_HIDDEN | EM37_PARTS_BE_SIZE_SCALE;

    pP_ptr->Size_x = 0;
    pP_ptr->Size_y = ONE;
    pP_ptr->Size_z = ONE;

    pP_ptr[1].Be_flg |= EM37_PARTS_BE_HIDDEN | EM37_PARTS_BE_POS_SCALE_PARENT;

    pP_ptr[1].Size_x = 0;
    pP_ptr[1].Size_y = ONE;
    pP_ptr[1].Size_z = ONE;

    pP_ptr[2].Be_flg |= EM37_PARTS_BE_HIDDEN | EM37_PARTS_BE_POS_SCALE_PARENT;

    pP_ptr[2].Size_x = 0;
    pP_ptr[2].Size_y = ONE;
    pP_ptr[2].Size_z = ONE;

    pP_ptr[3].Be_flg |= EM37_PARTS_BE_HIDDEN | EM37_PARTS_BE_POS_SCALE_PARENT;

    pP_ptr[3].Size_x = 0;
    pP_ptr[3].Size_y = ONE;
    pP_ptr[3].Size_z = ONE;

    if (!pEm->Pos_y)
    {
        G.pFree_work = (UCHAR*)G5s_Jh_init(pEm, (ULONG)G.pFree_work);
    }

    pEm->pTafter_func = Em37_after;

    if (!(pEm->Type & EM_TYPE_SUB_MASK))
    {
        Sv = *(SVECTOR*)Em37_pos_xyz[i - 3];

        RotMatrix((SVECTOR*)&pG->pEnemy[2]->Cdir_x, &M);
        ApplyMatrixSV(&M, &Sv, &Sv);
        pEm->Pos_x = pG->pEnemy[2]->Pos_x + Sv.vx;
        pEm->Pos_y = pG->pEnemy[2]->Pos_y + Sv.vy;
        pEm->Pos_z = pG->pEnemy[2]->Pos_z + Sv.vz;
    }

    pEm->Routine_1 = EM37_R1_BOOT;

    pKem = EM37_Set_enemy_work(0x34, pEm);
    pKem->Be_flg = 0;
    pKem->Type = TYPE_37_PROXY;

    Em37_Init(pKem, Kan, Seq);

    if ((pEm->Type & EM_TYPE_SUB_MASK) == TYPE_37_HOLD)
    {
        pEm->Routine_1 = EM37_R1_WAIT;
        EF->Nemoto_no = 1;
    }
}

static VOID Em37_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Em37_Move_type[pEm->Type & EM_TYPE_MOVE_MASK](pEm, Kan, Seq);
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
    register PARTS_W* pP_ptr;

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, 0, 0, 63);
        pEm->Routine_2 = EM37_HIDDEN_IDLE;
        pEm->Neck_flg &= ~NECK_FLG_LOCK_BODY_YAW;

        pEm->Timer0 = (Rnd() & 0x3F) + 60;

        pP_ptr = pEm->pSin_parts_ptr;
        pP_ptr->Be_flg &= ~PARTS_BE_PRESENT;
    }
}

static VOID Em37_mv01_br(ENEMY_WORK* pEm)
{
}

static VOID Em37_mv01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;  // this enemy's parts
    register PARTS_W* pTa;     // player's parts
    register LONG X;           // player y offset, then its distance in the y/z plane
    register LONG Z;           // player z offset
    register LONG L;           // player x offset, divisor for Cdir_z (not checked for 0)

    pP_ptr = pEm->pSin_parts_ptr;

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, 9, 0, 0);
        pEm->Routine_2 = EM37_REACH_HALF;
        pEm->Neck_flg &= ~NECK_FLG_LOCK_BODY_YAW;

        pP_ptr = pEm->pSin_parts_ptr;
        pP_ptr->Be_flg |= PARTS_BE_PRESENT;

        pTa = G.Player.pSin_parts_ptr;
        X = pTa->Workm.t[1] - pEm->Pos_y;
        Z = pTa->Workm.t[2] - pEm->Pos_z;
        X = SquareRoot0(X * X + Z * Z);
        L = pTa->Workm.t[0] - pEm->Pos_x;

        pEm->Cdir_z = catan((X << 12) / L);

        pTa = G.Player.pSin_parts_ptr;
        pEm->Cdir_x = Direction_ck(pEm->Pos_y, -pEm->Pos_z, pTa->Workm.t[1], -pTa->Workm.t[2]);

    case EM37_REACH_HALF:
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x40);

        pP_ptr->Size_x += 0x100;
        if (pP_ptr->Size_x > 0x800)
        {
            pEm->Routine_2 = EM37_REACH_FULL;
            SetMove(pEm, 0, 0, 15);
        }

        break;

    case EM37_REACH_FULL:
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);

        pP_ptr->Size_x += 0x100;
        if (pP_ptr->Size_x > ONE)
        {
            pP_ptr->Size_x = ONE;
            pEm->Routine_2 = EM37_REACH_HOLD;
            pEm->Timer0 = (Rnd() & 0xF) + 10;
        }
        break;

    case EM37_REACH_HOLD:
        if ((USHORT)pEm->Timer0-- == 0)
        {
            pEm->Routine_2 = EM37_REACH_RETRACT;
            SetMove(pEm, 0, 0, 15);
        }
        break;

    case EM37_REACH_RETRACT:
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x7D);
        pP_ptr->Size_x -= 0x200;
        if (pP_ptr->Size_x < 0)
        {
            pP_ptr->Size_x = 0;
            *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM37_R1_HIDDEN, RNO_INIT);
        }
    }
}

static VOID Em37_mv02_br(ENEMY_WORK* pEm)
{
}

static VOID Em37_mv02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;  // this enemy's parts
    register PARTS_W* pTa;     // player's parts
    register LONG X;           // summed z rotation, wrapped to 0..0xFFF; past 0x800 ends the curl
    SVECTOR Sv0;               // tip probe: 1500 along parts[3]; only vy and vz get its world position added

    pP_ptr = pEm->pSin_parts_ptr;

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, 0, 0, 0);
        pEm->Routine_2 = EM37_CURL_EXTEND;
        pEm->Neck_flg &= ~NECK_FLG_LOCK_BODY_YAW;

        pP_ptr = pEm->pSin_parts_ptr;
        pP_ptr->Be_flg |= PARTS_BE_PRESENT;

        pTa = G.Player.pSin_parts_ptr;
        Goto00(pEm, pTa->Workm.t[0], pTa->Workm.t[2], ANGLE_180);

        pEm->Cdir_z = -0x40;
        pEm->Timer1 = 0x28;
        pEm->Timer2 = 0;
        pEm->Timer0 = 0;
        pEm->Cdir_x = 0;

        pEm->Timer3 = 0;

    case EM37_CURL_EXTEND:
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x40);

        pP_ptr->Size_x += pEm->Timer0;
        pEm->Timer0 += 2;
        if (pP_ptr->Size_x > 0xDDC)
        {
            pEm->Routine_2 = EM37_CURL_SWING_OUT;
            SetMove(pEm, 1, 0, 63);
        }

        if (pP_ptr->Size_x > 0x800 && !S8(pEm->Timer3))
        {
            SetMove(pEm, 9, 0, 63);
            pEm->Timer3 = 1;
        }

        if (!S8(pEm->Timer2))
        {
            pEm->Cdir_z -= pEm->Timer1;
            pEm->Timer1 -= 1;
        }
        break;

    case EM37_CURL_SWING_OUT:
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x40);

        pP_ptr->Size_x += pEm->Timer0;

        if (pP_ptr->Size_x > ONE)
        {
            pP_ptr->Size_x = ONE;
            pEm->Routine_2 = EM37_CURL_SWING;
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
            pEm->Routine_2 = EM37_CURL_COIL;
            pEm->Timer0 = (Rnd() & 0xF) + 30;
            pEm->Timer2 = 1;
            pEm->Timer1 = 0x40;
        }

        if ((EF->etc_flg & EM37_ATK_HIT) && !G.Player.Damage_cnt)
        {
            *(LONG*)&G.Player.Routine_0 = SetActorState(PL_R0_DAMAGE, PL_R1_DM_STAGGER_0, RNO_INIT);
            G.Player.Damage_cnt |= DAMAGE_CNT_HOLD;
            G.Player.pEnemy_ptr = (ULONG*)pEm;
            Pad_vib_set0(3, 0);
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

    case EM37_CURL_SWING:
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
            pEm->Routine_2 = EM37_CURL_COIL;
        }

        if ((EF->etc_flg & EM37_ATK_HIT) && !G.Player.Damage_cnt)
        {
            *(LONG*)&G.Player.Routine_0 = SetActorState(PL_R0_DAMAGE, PL_R1_DM_STAGGER_0, RNO_INIT);
            G.Player.Damage_cnt |= DAMAGE_CNT_HOLD;
            G.Player.pEnemy_ptr = (ULONG*)pEm;
            Pad_vib_set0(3, 0);
            Pad_vib_set1(10, 250, 0);
        }

        break;

    case EM37_CURL_COIL:
        if ((USHORT)pEm->Timer0-- == 0)
        {
            pEm->Routine_2 = EM37_CURL_RETRACT;
            SetMove(pEm, 0, 0, 63);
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

        X &= ANGLE_MASK;
        if (X > ANGLE_180 && X < ANGLE_360)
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

    case EM37_CURL_RETRACT:
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x40);
        pP_ptr->Size_x -= pEm->Timer0;
        pEm->Timer0 += 8;
        pEm->Cdir_z += 4;
        if (pP_ptr->Size_x < 0)
        {
            pP_ptr->Size_x = 0;
            *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM37_R1_HIDDEN, RNO_INIT);
        }
    }
}

static VOID Em37_mv03_br(ENEMY_WORK* pEm)
{
}

static VOID Em37_mv03(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;

    pP_ptr = pEm->pSin_parts_ptr;

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, 0, 0, 0);
        pEm->Routine_2 = EM37_STRIKE_REACH;
        pEm->Neck_flg &= ~NECK_FLG_LOCK_BODY_YAW;

        pP_ptr = pEm->pSin_parts_ptr;
        pP_ptr->Be_flg |= PARTS_BE_PRESENT;

        pEm->Cdir_z = -(ANGLE_45 + 64);
        pEm->Cdir_y = 0;

        pEm->Cdir_x = Em37_mv03_dir_tbl[EF->No];

        ((EM36_FREE*)EmFree(G.pEnemy[2]))->Syoku_flg |= 1 << (EF->No + 4);
        Snd_se_enem(0, pEm);

    case EM37_STRIKE_REACH:
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x40);

        pP_ptr->Size_x += 0x40;
        if (pP_ptr->Size_x > 0xC00)
        {
            pEm->Routine_2 = EM37_STRIKE_EXTEND;
            pEm->Timer3 = Rnd() & 1;

            SetMove(pEm, pEm->Timer3 + 7, 0, 31);
        }

        if (pP_ptr->Size_x > 2024)
        {
            pEm->Cdir_z += 32;
            if (pEm->Cdir_z > 32)
            {
                pEm->Cdir_z = 32;
            }
        }

        break;

    case EM37_STRIKE_EXTEND:
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x80);

        pP_ptr->Size_x += 0x40;
        if (pP_ptr->Size_x > ONE)
        {
            pP_ptr->Size_x = ONE;
            pEm->Routine_2 = EM37_STRIKE_HIT;
            pEm->Timer0 = (Rnd() & 0xF) + 10;
        }

        if (Em37_mv03_tbl[pEm->Timer3][0] < pEm->Move_cnt && pEm->Move_cnt < Em37_mv03_tbl[pEm->Timer3][1])
        {
            pEm->Cdir_z += 8;
        }

        break;

    case EM37_STRIKE_HIT:
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x80))
        {
            pEm->Routine_2 = EM37_STRIKE_RETRACT;
            SetMove(pEm, 0, 0, 31);
        }

        if (Em37_mv03_tbl[pEm->Timer3][0] < pEm->Move_cnt && pEm->Move_cnt < Em37_mv03_tbl[pEm->Timer3][1])
        {
            pEm->Cdir_z += 8;
        }

        if (Em37_mv03_tbl[pEm->Timer3][2] < pEm->Move_cnt && pEm->Move_cnt < Em37_mv03_tbl[pEm->Timer3][3])
        {
            pEm->Cdir_z += 4;

            if ((EF->etc_flg & EM37_ATK_HIT1) && !G.Player.Damage_cnt && G.pEnemy[2]->Life >= 0)
            {
                if (Pl_life_down(15, 0) == 2)
                {
                    *(LONG*)&G.Player.Routine_0 = PL_R0_DIE;
                }
                else
                {
                    // Kan is reused for the Cdir_ck result
                    Kan = Cdir_ck(pEm, &G.Player);
                    *(LONG*)&G.Player.Routine_0 = ((~Kan & 1) << 8) + PL_R0_EM_DAMAGE;

                    if (pEm->L_pl > 6000)
                    {
                        *(LONG*)&G.Player.Routine_0 = SetActorState(PL_R0_EM_DAMAGE, EM37_PLDM_SLIDE, RNO_INIT);
                        G.Player.Cdir_y = (ANGLE_270 + 384);
                        if (EF->No < 2)
                        {
                            G.Player.Cdir_y = (ANGLE_45 + 128);
                        }
                    }
                }

                G.Player.Damage_cnt |= DAMAGE_CNT_HOLD;
                G.Player.pEnemy_ptr = (ULONG*)pEm;
                G.Player.pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
                G.Player.pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
                Snd_se_enem(3, pEm);
                Pad_vib_set0(3, 0);
                Pad_vib_set1(10, 250, 0);
            }
        }

        break;

    case EM37_STRIKE_RETRACT:
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x80);
        pP_ptr->Size_x -= 0x40;
        if (pP_ptr->Size_x < 0)
        {
            pP_ptr->Size_x = 0;
            *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM37_R1_HIDDEN, RNO_INIT);

            ((EM36_FREE*)EmFree(G.pEnemy[2]))->Syoku_flg &= ~(1 << (EF->No + 4));
        }
    }
}

static VOID Em37_mv04_br(ENEMY_WORK* pEm)
{
}

static VOID Em37_mv04(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pTa;  // player's parts

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, (Rnd() & 3) + 9, Rnd() % 90, 63);
        pEm->Routine_2 = EM37_WRITHE_LOOP;

        pEm->Timer1 = (Rnd() & 0xF) + 60;
        pEm->Timer2 = 3;

    case EM37_WRITHE_LOOP:
        pTa = G.Player.pSin_parts_ptr;
        Goto00_x(pEm, pTa->Workm.t[1], pTa->Workm.t[2], 8);

        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x40);

        if ((USHORT)pEm->Timer1-- == 0)
        {
            SetMove(pEm, (Rnd() % 3) + 9, Rnd() % 90, 63);
            pEm->Timer0 = (Rnd() & 0xF) + 60;  // Timer1 is not reloaded
        }
    }
}

static VOID Em37_mv05_br(ENEMY_WORK* pEm)
{
}

static VOID Em37_mv05(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;  // this enemy's parts
    register PARTS_W* pTa;     // player's parts

    pP_ptr = pEm->pSin_parts_ptr;

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, 0, 0, 0);
        pEm->Routine_2 = EM37_STRETCH_HALF;

        pP_ptr->Be_flg |= PARTS_BE_PRESENT;

        pEm->Cdir_z = -0x20;
        pEm->Cdir_y = 0;
        pTa = G.Player.pSin_parts_ptr;
        pEm->Cdir_x = Direction_ck(pEm->Pos_y, -pEm->Pos_z, pTa->Workm.t[1], -pTa->Workm.t[2]);

    case EM37_STRETCH_HALF:
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x40);

        pP_ptr->Size_x += 0x40;
        if (pP_ptr->Size_x > 0x800)
        {
            pEm->Routine_2 = EM37_STRETCH_FULL;
            SetMove(pEm, 9, 0, 31);
        }

        break;

    case EM37_STRETCH_FULL:
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x80);

        pP_ptr->Size_x += 0x40;
        if (pP_ptr->Size_x > ONE)
        {
            pP_ptr->Size_x = ONE;
            *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM37_R1_WRITHE, RNO_INIT);
        }
    }
}

static VOID Em37_mv06_br(ENEMY_WORK* pEm)
{
}

static VOID Em37_mv06(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;

    pP_ptr = pEm->pSin_parts_ptr;

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, 0, 0, 31);
        pEm->Routine_2 = EM37_SHRINK_LOOP;

    case EM37_SHRINK_LOOP:
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x80);
        pP_ptr->Size_x -= 0x40;
        if (pP_ptr->Size_x < 0)
        {
            pP_ptr->Size_x = 0;
            *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM37_R1_HIDDEN, RNO_INIT);
        }
    }
}

static VOID Em37_mv07_br(ENEMY_WORK* pEm)
{
}

static VOID Em37_mv07(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pTa;  // player's parts

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        pEm->Routine_2 = EM37_TURN_LOOP;
        SetMove(pEm, 7, 0, 31);

    case EM37_TURN_LOOP:
        pTa = G.Player.pSin_parts_ptr;
        Goto00_x(pEm, pTa->Workm.t[1] - 500, pTa->Workm.t[2], 0x40);

        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x80))
        {
            *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM37_R1_WRITHE, RNO_INIT);
        }
    }
}

static VOID Em37_mv08_br(ENEMY_WORK* pEm)
{
}

static VOID Em37_mv08(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;  // this enemy's parts
    SVECTOR Sv0;               // unused, reserves stack space

    // motion per slot (EF->No)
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
    case RNO_INIT:
        SetMove(pEm, Mot_tbl[EF->No], 0, 0);
        pP_ptr->Be_flg |= PARTS_BE_PRESENT;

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

    case EM37_BOOT_START:
        pEm->Routine_2 = EM37_BOOT_STRETCH;
        EF->Nemoto_no = 1;

        Snd_se_enem(0, pEm);

    case EM37_BOOT_STRETCH:
        pEm->Routine_2 += JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);

        pP_ptr->Size_x += 0x100;
        if (pP_ptr->Size_x > ONE)
        {
            pP_ptr->Size_x = ONE;
        }

        break;

    case EM37_BOOT_JOLT_SETUP:
        SetMove(pEm, 0, 0, 7);
        pEm->Timer0 = 0;
        pEm->Routine_2 = EM37_BOOT_JOLT;

        Snd_se_enem(2, pEm);

        EF->Q_timer = 7;

    case EM37_BOOT_JOLT:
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
            pEm->Routine_2 = EM37_BOOT_HOLD;
        }

        pEm->Timer0++;

        break;

    case EM37_BOOT_HOLD:
        pEm->Timer0 = 0;
        break;

    case EM37_BOOT_SHAKE:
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
            pEm->Routine_2 = EM37_BOOT_SHAKE_END;
        }

        pEm->Timer0++;

    case EM37_BOOT_SHAKE_END:
        break;

    case EM37_BOOT_SHRINK:
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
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
            pEm->Routine_2 = EM37_BOOT_END;

            Snd_se_enem(0, pEm);
        }

    case EM37_BOOT_END:
        break;
    }
}

static VOID Em37_mv09_br(ENEMY_WORK* pEm)
{
}

static VOID Em37_mv09(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;  // this enemy's parts
    register LONG X;           // summed z rotation, wrapped to 0..0xFFF; past 0x800 ends the curl
    SVECTOR Sv0;               // tip probe: 1500 along parts[3]; only vy and vz get its world position added

    pP_ptr = pEm->pSin_parts_ptr;

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, 0, 0, 0);
        pEm->Cdir_x = Em37_mv08_tbl[EF->No][3];
        pEm->Cdir_y = Em37_mv08_tbl[EF->No][4];
        pEm->Cdir_z = Em37_mv08_tbl[EF->No][5];
        pEm->Timer1 = 0x40;
        pEm->Timer2 = 0;
        pEm->Timer0 = 0;
        EF->Nemoto_no = 2;
        pEm->Routine_2 = EM37_WHIP_HALF;
        pP_ptr->Be_flg |= PARTS_BE_PRESENT;
        pP_ptr->Size_x = 0;

        pEm->nOba = 4;

        Snd_se_enem(0, pEm);

    case EM37_WHIP_HALF:
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x40);

        pP_ptr->Size_x += pEm->Timer0;
        pEm->Timer0 += 8;
        if (pP_ptr->Size_x > 0xC00)
        {
            pEm->Routine_2 = EM37_WHIP_FULL;
            SetMove(pEm, 2, 0, 31);
        }

        pEm->Cdir_z -= pEm->Timer1;
        pEm->Timer1 -= 4;
        break;

    case EM37_WHIP_FULL:
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x80);

        pP_ptr->Size_x += pEm->Timer0;
        pEm->Timer0 += 0x10;
        if (pP_ptr->Size_x > ONE)
        {
            pP_ptr->Size_x = ONE;
            pEm->Routine_2 = EM37_WHIP_SWING;
            Snd_se_enem(15, pEm);
        }

    case EM37_WHIP_SWING:
        pEm->Cdir_z -= pEm->Timer1;

        if (pEm->Routine_2 == EM37_WHIP_SWING)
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
            pEm->Routine_2 = EM37_WHIP_COIL_SETUP;
        }

        if (Sv0.vy < -5000 && !S8(pEm->Timer2))
        {
            pEm->Routine_2 = EM37_WHIP_COIL_SETUP;
        }

        if (Sv0.vz < -27000 && !S8(pEm->Timer2))
        {
            pEm->Routine_2 = EM37_WHIP_COIL_SETUP;
        }

        if (Sv0.vz > -19800 && !S8(pEm->Timer2))
        {
            pEm->Routine_2 = EM37_WHIP_COIL_SETUP;
        }

        break;

    case EM37_WHIP_COIL_SETUP:
        pEm->Timer1 = 0x40;
        pEm->Timer0 = 60;
        pEm->Routine_2 = EM37_WHIP_COIL;
        pEm->Timer2 = 1;
        EF->Nemoto_no = 1;

        Snd_se_enem(2, pEm);

        EF->Q_timer = 7;

    case EM37_WHIP_COIL:
        if ((USHORT)pEm->Timer0-- == 0)
        {
            pEm->Routine_2 = EM37_WHIP_HOLD;
            SetMove(pEm, 0, 0, 63);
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

        X &= ANGLE_MASK;
        if (X > ANGLE_180 && X < ANGLE_360)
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

    case EM37_WHIP_HOLD:
        pEm->Timer0 = 0;
        break;

    case EM37_WHIP_SHAKE:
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
            pEm->Routine_2 = EM37_WHIP_SHAKE_END;
        }

        pEm->Timer0++;

    case EM37_WHIP_SHAKE_END:
        break;

    case EM37_WHIP_RETRACT:
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x40);
        pP_ptr->Size_x -= pEm->Timer0;
        pEm->Timer0 += 4;
        pEm->Cdir_z += 8;
        if (pP_ptr->Size_x < 0)
        {
            pP_ptr->Size_x = 0;
            pEm->Routine_2 = EM37_WHIP_END;

            Snd_se_enem(0, pEm);
        }
    }
}

static VOID Em37_mv0a_br(ENEMY_WORK* pEm)
{
}

static VOID Em37_mv0a(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;

    pP_ptr = pEm->pSin_parts_ptr;

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, 0, 0, 0);
        pEm->Routine_2 = EM37_SWAY_HALF;

        pP_ptr = pEm->pSin_parts_ptr;
        pP_ptr->Be_flg |= PARTS_BE_PRESENT;

        pEm->Cdir_x = Em37_mv08_tbl[EF->No][0];
        pEm->Cdir_y = Em37_mv08_tbl[EF->No][1];
        pEm->Cdir_z = Em37_mv08_tbl[EF->No][2];

        EF->Nemoto_no = 0;

        Snd_se_enem(0, pEm);

    case EM37_SWAY_HALF:
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x40);

        pP_ptr->Size_x += 0x40;
        if (pP_ptr->Size_x > 0x800)
        {
            pEm->Routine_2 = EM37_SWAY_FULL;
            SetMove(pEm, (EF->No % 3) + 9, 0, 31);
        }

        break;

    case EM37_SWAY_FULL:
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x80);

        pP_ptr->Size_x += 0x40;
        if (pP_ptr->Size_x > ONE)
        {
            pP_ptr->Size_x = ONE;
            pEm->Routine_2 = EM37_SWAY_LOOP;
            pEm->Timer0 = (Rnd() & 0xF) + 30;
        }
        break;

    case EM37_SWAY_LOOP:
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x40);

        if ((USHORT)pEm->Timer0-- == 0)
        {
            SetMove(pEm, (Rnd() % 3) + 9, Rnd() % 90, 63);
            pEm->Timer0 = (Rnd() & 0xF) + 60;
        }
        break;

    case EM37_SWAY_ALT_SETUP:
        pEm->Routine_2 = EM37_SWAY_ALT;
        SetMove(pEm, (Rnd() & 1) + 7, 0, 31);

    case EM37_SWAY_ALT:
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x80))
        {
            pEm->Routine_2 = EM37_SWAY_LOOP;
            SetMove(pEm, (Rnd() % 3) + 9, 0, 63);
            pEm->Timer0 = (Rnd() & 0xF) + 30;
        }
    }
}

static VOID Em37_mv0b_br(ENEMY_WORK* pEm)
{
}

static VOID Em37_mv0b(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;  // this enemy's parts
    register LONG X;           // summed z rotation (wrapped to 0..0xFFF); in EM37_SWING_HOLD to EM37_SWING_SHAKE_END the x distance left to EF->Pos_x
    register LONG Ck;          // random start-pose row group (0, 4, 8 or 12) added to the slot number in Em37_mv0b_tbl
    SVECTOR Sv0;               // tip probe: 1500 along parts[3]; only vy and vz get its world position added

    pP_ptr = pEm->pSin_parts_ptr;

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, 0, 0, 0);
        Ck = (Rnd() & 3) << 2;

        pEm->Cdir_x = Em37_mv0b_tbl[EF->No + Ck][0];
        pEm->Cdir_y = Em37_mv0b_tbl[EF->No + Ck][1];
        pEm->Cdir_z = Em37_mv0b_tbl[EF->No + Ck][2];

        pEm->Timer1 = 0x40;
        pEm->Timer2 = 0;
        pEm->Timer0 = 0;

        EF->Nemoto_no = 0;
        pEm->Routine_2 = EM37_SWING_HALF;
        pP_ptr->Be_flg |= PARTS_BE_PRESENT;
        pP_ptr->Size_x = 0;

        Snd_se_enem(0, pEm);

        ((EM36_FREE*)EmFree(G.pEnemy[2]))->Syoku_flg &= ~(1 << (EF->No + 4));

    case EM37_SWING_HALF:
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x40);

        pP_ptr->Size_x += pEm->Timer0;
        pEm->Timer0 += 8;
        if (pP_ptr->Size_x > 0xC00)
        {
            pEm->Routine_2 = EM37_SWING_FULL;
            SetMove(pEm, 2, 0, 31);
        }

        pEm->Cdir_z -= pEm->Timer1;
        pEm->Timer1 -= 4;
        break;

    case EM37_SWING_FULL:
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x80);

        pP_ptr->Size_x += pEm->Timer0;
        pEm->Timer0 += 0x10;
        if (pP_ptr->Size_x > ONE)
        {
            pP_ptr->Size_x = ONE;
            pEm->Routine_2 = EM37_SWING_LASH;

            Snd_se_enem(15, pEm);
        }

    case EM37_SWING_LASH:
        pEm->Cdir_z -= pEm->Timer1;

        if (pEm->Routine_2 == EM37_SWING_LASH)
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
            pEm->Routine_2 = EM37_SWING_COIL_SETUP;
        }

        if (Sv0.vy < -5000 && !S8(pEm->Timer2))
        {
            pEm->Routine_2 = EM37_SWING_COIL_SETUP;
        }

        if (Sv0.vz < -27000 && !S8(pEm->Timer2))
        {
            pEm->Routine_2 = EM37_SWING_COIL_SETUP;
        }

        if (Sv0.vz > -19800 && !S8(pEm->Timer2))
        {
            pEm->Routine_2 = EM37_SWING_COIL_SETUP;
        }

        if ((EF->etc_flg & EM37_ATK_HIT) && !G.Player.Damage_cnt)
        {
            // Kan is reused for the Cdir_ck result
            Pl_life_down(15, 1);
            Kan = Cdir_ck(pEm, &G.Player);
            *(LONG*)&G.Player.Routine_0 = ((~Kan & 1) << 8) + PL_R0_EM_DAMAGE;

            G.Player.Damage_cnt |= DAMAGE_CNT_HOLD;
            G.Player.pEnemy_ptr = (ULONG*)pEm;
            G.Player.pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
            G.Player.pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
            Pad_vib_set0(3, 0);
            Pad_vib_set1(5, 250, 0);
        }

        break;

    case EM37_SWING_COIL_SETUP:
        pEm->Timer1 = 0x40;
        pEm->Timer0 = 60;
        pEm->Routine_2 = EM37_SWING_COIL;
        pEm->Timer2 = 1;

        Snd_se_enem(2, pEm);

        EF->Q_timer = 7;
        EF->Part4_state = 1;  // only read by Em37_part4_reveal_toggle, which nothing calls

    case EM37_SWING_COIL:
        if ((USHORT)pEm->Timer0-- == 0)
        {
            pEm->Routine_2 = EM37_SWING_HOLD;
            SetMove(pEm, 0, 0, 63);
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

        X &= ANGLE_MASK;
        if (X > ANGLE_180 && X < ANGLE_360)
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

    case EM37_SWING_HOLD:
        EF->etc_flg |= EM37_SIZE_HOLD;

        pP_ptr->Be_flg &= ~EM37_PARTS_BE_SIZE_SCALE;
        pP_ptr->Be_flg |= EM37_PARTS_BE_SIZE_SCALE_FIXED;
        pP_ptr[1].Be_flg &= ~EM37_PARTS_BE_POS_SCALE_PARENT;

        X = EF->Pos_x - pEm->Pos_x;
        pP_ptr->Size_x = ((X << 8) / 0x2000 * EF->Size_x) >> 8;

        pEm->Timer0 = 0;
        break;

    case EM37_SWING_SHAKE:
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
            pEm->Routine_2 = EM37_SWING_SHAKE_END;
        }

        X = EF->Pos_x - pEm->Pos_x;
        pP_ptr->Size_x = ((X << 8) / 0x2000 * EF->Size_x) >> 8;

        pEm->Timer0++;

    case EM37_SWING_SHAKE_END:
        pEm->Timer2 = 0;
        SetMove(pEm, 0, 0, 63);

        X = EF->Pos_x - pEm->Pos_x;
        pP_ptr->Size_x = ((X << 8) / 0x2000 * EF->Size_x) >> 8;

        break;

    case EM37_SWING_REGROW:
        pEm->Cdir_z--;
        pP_ptr->Size_x += 0x80;
        if (pP_ptr->Size_x > EF->Size_x)
        {
            pP_ptr->Size_x = EF->Size_x;

            pP_ptr->Be_flg |= EM37_PARTS_BE_SIZE_SCALE;
            pP_ptr->Be_flg &= ~EM37_PARTS_BE_SIZE_SCALE_FIXED;
            pP_ptr[1].Be_flg |= EM37_PARTS_BE_POS_SCALE_PARENT;
            EF->etc_flg &= ~EM37_SIZE_HOLD;

            pEm->Routine_2 = EM37_SWING_RETRACT;

            Snd_se_enem(0, pEm);
        }

        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x40);
        break;

    case EM37_SWING_RETRACT:
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x40);
        pP_ptr->Size_x -= pEm->Timer0;
        pEm->Timer0++;
        pEm->Cdir_z--;
        if (pP_ptr->Size_x < 0)
        {
            pP_ptr->Size_x = 0;
            *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM37_R1_HIDDEN, RNO_INIT);
        }
    }
}

static VOID Em37_mv0c_br(ENEMY_WORK* pEm)
{
}

static VOID Em37_mv0c(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;

    pP_ptr = pEm->pSin_parts_ptr;

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, 0, 0, 0);
        pEm->Routine_2 = EM37_SWEEP_STRETCH;

        pP_ptr = pEm->pSin_parts_ptr;
        pP_ptr->Be_flg |= PARTS_BE_PRESENT;

        pEm->Cdir_z = 0x40;
        pEm->Cdir_y = 0;

        pEm->Cdir_x = Em37_mv03_dir_tbl[EF->No];
        pEm->Cdir_x -= ANGLE_90;

        ((EM36_FREE*)EmFree(G.pEnemy[2]))->Syoku_flg |= 1 << (EF->No + 4);

    case EM37_SWEEP_STRETCH:
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x40);

        pP_ptr->Size_x += 0x40;
        if (pP_ptr->Size_x > ONE)
        {
            pEm->Routine_2 = EM37_SWEEP_PLAY;
            SetMove(pEm, 22, 0, 31);
            pP_ptr->Size_x = ONE;
        }

        break;

    case EM37_SWEEP_PLAY:
        pEm->Routine_2 += JointMove(pEm, Kan, Seq, JOINT_FWD, 0x80);
        pEm->Cdir_z += 8;
        break;

    case EM37_SWEEP_RETRACT_SETUP:
        pEm->Routine_2 = EM37_SWEEP_RETRACT;
        SetMove(pEm, 0, 0, 63);

    case EM37_SWEEP_RETRACT:
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x40);
        pP_ptr->Size_x -= 0x80;
        if (pP_ptr->Size_x < 0)
        {
            pP_ptr->Size_x = 0;
            *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM37_R1_HIDDEN, RNO_INIT);

            ((EM36_FREE*)EmFree(G.pEnemy[2]))->Syoku_flg &= ~(1 << (EF->No + 4));
        }

        pEm->Cdir_z -= 4;
    }
}

static VOID Em37_mv0d_br(ENEMY_WORK* pEm)
{
}

static VOID Em37_mv0d(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;

    pP_ptr = pEm->pSin_parts_ptr;

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        pP_ptr = pEm->pSin_parts_ptr;
        SetMove(pEm, 0, 0, 0);
        pEm->Routine_2 = EM37_GRAB_HALF;
        pP_ptr->Be_flg |= PARTS_BE_PRESENT;

        pEm->Cdir_z = Em37_mv0d_tbl[EF->No][1];
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x10);
        pEm->Cdir_x = 0;

        ((EM36_FREE*)EmFree(G.pEnemy[2]))->Syoku_flg |= 1 << (EF->No + 4);
        Snd_se_enem(0, pEm);
        pEm->Be_flg |= EM_BE_EM37_STATE;

    case EM37_GRAB_HALF:
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x10);
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x40);

        pP_ptr->Size_x += 0x40;
        if (pP_ptr->Size_x > 0xDF4)
        {
            pEm->Routine_2 = EM37_GRAB_FULL;
            SetMove(pEm, Em37_mv0d_tbl[EF->No][0], 0, 31);
            pEm->Timer1 = 0;
        }

        pEm->Cdir_z -= 8;
        break;

    case EM37_GRAB_FULL:
        pP_ptr->Size_x += 0x40;
        if (pP_ptr->Size_x > ONE)
        {
            pEm->Routine_2 = EM37_GRAB_ATCK;
            pP_ptr->Size_x = ONE;
        }
        pEm->Timer3 = 0;

    case EM37_GRAB_ATCK:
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
                    G.Player.Damage_cnt |= DAMAGE_CNT_HOLD;
                    G.Player.pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
                    *(LONG*)&G.Player.Routine_0 = SetActorState(PL_R0_EM_DAMAGE, EM37_PLDM_KNOCK, RNO_INIT);
                    G.Player.pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
                    Snd_se_enem(3, pEm);
                    pEm->Timer3 = 1;
                    Pad_vib_set0(3, 0);
                    Pad_vib_set1(10, 250, 0);
                }

                if ((EF->etc_flg & EM37_ATK_HIT1) && G.Player.Damage_cnt && !S8(pEm->Timer3) && G.Player.Life >= 0)
                {
                    Pl_life_down(10, 1);
                    G.Player.pEnemy_ptr = (ULONG*)pEm;
                    G.Player.Damage_cnt |= DAMAGE_CNT_HOLD;
                    G.Player.pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
                    *(LONG*)&G.Player.Routine_0 = SetActorState(PL_R0_EM_DAMAGE, EM37_PLDM_KNOCK_STEP, RNO_INIT);
                    G.Player.pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
                    Snd_se_enem(3, pEm);
                    pEm->Timer3 = 1;
                    Pad_vib_set0(3, 0);
                    Pad_vib_set1(10, 250, 0);
                }
            }
        }

        pEm->Routine_2 += JointMove(pEm, Kan, Seq, JOINT_FWD, 0x80);
        break;

    case EM37_GRAB_RETRACT_SETUP:
        pEm->Routine_2 = EM37_GRAB_RETRACT;
        SetMove(pEm, 0, 0, 63);

    case EM37_GRAB_RETRACT:
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x40);
        pP_ptr->Size_x -= 0x80;
        if (pP_ptr->Size_x < 0)
        {
            pP_ptr->Size_x = 0;
            *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM37_R1_HIDDEN, RNO_INIT);

            ((EM36_FREE*)EmFree(G.pEnemy[2]))->Syoku_flg &= ~(1 << (EF->No + 4));
            pEm->Be_flg &= ~EM_BE_EM37_STATE;
        }
    }
}

static VOID Em37_mv0e_br(ENEMY_WORK* pEm)
{
}

static VOID Em37_mv0e(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;  // this enemy's parts
    SVECTOR Sv0;               // random offset of the spray effects

    pP_ptr = pEm->pSin_parts_ptr;

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        pP_ptr = pEm->pSin_parts_ptr;
        SetMove(pEm, 0, 0, 0);
        pEm->Routine_2 = EM37_DEATH_STRETCH;
        pP_ptr->Be_flg |= PARTS_BE_PRESENT;

        pEm->Cdir_x = pEm->Cdir_y = pEm->Cdir_z = 0;

        ((EM36_FREE*)EmFree(G.pEnemy[2]))->Syoku_flg |= 1 << (EF->No + 4);

        pEm->Be_flg |= EM_BE_DYING;
        G.pEnemy[EF->No + 7]->Be_flg |= EM_BE_DYING;

    case EM37_DEATH_STRETCH:
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x40);

        pP_ptr->Size_x += 0x100;
        if (pP_ptr->Size_x > 0x800)
        {
            pEm->Routine_2 = EM37_DEATH_FULL;
            SetMove(pEm, (Rnd() & 3) + 17, 0, 31);
        }

        if (!(pEm->Move_cnt & 1))
        {
            Sv0.vx = 0x80 - Rnd();
            Sv0.vy = 0x80 - Rnd();
            Sv0.vz = 0x80 - Rnd();
            EspCall(0x00, Rnd() & 1, 2, (Rnd() << 3) + 0x2770, pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
        }
        break;

    case EM37_DEATH_FULL:
        pEm->Routine_2 += JointMove(pEm, Kan, Seq, JOINT_FWD, 0x80);
        pP_ptr->Size_x += 0x100;

        if (pP_ptr->Size_x > ONE)
        {
            pEm->Routine_2 = EM37_DEATH_WRITHE;
            SetMove(pEm, (Rnd() & 1) + 17, 0, 31);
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
            EspCall(0x00, Rnd() & 1, 2, (Rnd() << 3) + 0x1FA0, pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
        }
        break;

    case EM37_DEATH_WRITHE:
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x80))
        {
            SetMove(pEm, (Rnd() & 1) + 17, 0, 31);
        }

        if ((USHORT)pEm->Timer0-- == 0)
        {
            pEm->Routine_2 = EM37_DEATH_FALL;
            SetMove(pEm, (Rnd() & 1) + 19, 0, 63);
            pEm->Timer2 = 3;
        }

        if (!(pEm->Move_cnt & 7))
        {
            Sv0.vx = 0x80 - Rnd();
            Sv0.vy = 0x80 - Rnd();
            Sv0.vz = 0x80 - Rnd();
            EspCall(0x00, Rnd() & 1, 0, (Rnd() << 3) + 0x1FA0, pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
        }
        break;

    case EM37_DEATH_FALL:
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x40);
        pEm->Pos_y += pEm->Timer0;
        if ((pEm->Timer0 += 2) > 60)
        {
            pEm->Timer0 += 30;
        }
        else
        {
            if (!(pEm->Move_cnt & 1))
            {
                EspCall(0x00, Rnd() & 1, 0, (Rnd() << 3) + 0x1FA0, pEm->Cdir_y, &pP_ptr->Workm, 0);
            }

            if (!(pEm->Move_cnt & 7))
            {
                Sv0.vx = 0x80 - Rnd();
                Sv0.vy = 0x80 - Rnd();
                Sv0.vz = 0x80 - Rnd();
                EspCall(0x00, Rnd() & 1, 2, (Rnd() << 3) + 0x1FA0, pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
            }
        }

        if (pEm->Pos_y > -50)
        {
            pEm->Pos_y -= pEm->Timer0;
            pEm->Timer0 = (SHORT)(pEm->Timer0 * -1) >> 4;

            {
                CHAR _t2 = pEm->Timer2;
                pEm->Timer2 = _t2 - 1;
                if (!_t2)
                {
                    pEm->Routine_2 = EM37_DEATH_DARKEN;
                    pEm->Timer0 = 150;
                }
            }
            EspCall(0x00, Rnd() & 1, 0, (Rnd() << 3) + 0x1FA0, pEm->Cdir_y, &pP_ptr->Workm, 0);
            EspCall(0x00, Rnd() & 1, 0, (Rnd() << 3) + 0x1FA0, pEm->Cdir_y, &pP_ptr[1].Workm, 0);
            EspCall(0x00, Rnd() & 1, 0, (Rnd() << 3) + 0x1FA0, pEm->Cdir_y, &pP_ptr[2].Workm, 0);
            Snd_se_enem(1, pEm);
            Pad_vib_set0(3, 0);
            Pad_vib_set1(10, 250, 0);
        }
        break;

    case EM37_DEATH_DARKEN:
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x40))
        {
            SetMove(pEm, (Rnd() & 1) + 19, 0, 63);
        }

        if ((USHORT)pEm->Timer0-- == 0)
        {
            SetMove(pEm, ((Rnd() + Rnd()) % 3) + 9, 0, 127);
            pEm->Routine_2 = EM37_DEATH_FLATTEN;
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
            EspCall(0x00, Rnd() & 1, 0, (Rnd() << 3) + 0x1FA0, pEm->Cdir_y, &pP_ptr->Workm, &Sv0);
        }
        break;

    case EM37_DEATH_FLATTEN:
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x20);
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
            pEm->Routine_2 = EM37_DEATH_END;
        }
        break;

    case EM37_DEATH_END:
        break;
    }
}

static VOID Em37_mv0f_br(ENEMY_WORK* pEm)
{
}

static VOID Em37_mv0f(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;

    pP_ptr = pEm->pSin_parts_ptr;

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, 13, 0, 0);
        pEm->Be_flg |= EM_BE_DYING;
        pEm->Cdir_x = pEm->Cdir_y = pEm->Cdir_z = 0;
        G.pEnemy[EF->No + 7]->Be_flg |= EM_BE_DYING;
        pP_ptr->Size_x = ONE;
        if (pEm->Sce_free0 & 1)
        {
            pEm->Routine_2 = EM37_WAIT_PLAY;
        }
        break;

    case EM37_WAIT_PLAY:
        pEm->Routine_2 += JointMove(pEm, Kan, Seq, JOINT_FWD, 0x40);
        break;

    case EM37_WAIT_END:
        *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM37_R1_BOOT, RNO_INIT);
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
    MATRIX M;     // rotation by the heading to the body
    SVECTOR Sv0;  // heading to the body (vy), then the speed vector (vx = 800)

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, (pEm->Routine_1 & 1) + 3, 0, 3);
        pEm->Routine_2 = EM37_PLDM_HIT_PUSH;
        pEm->Damage_cnt |= DAMAGE_CNT_HOLD;

        SoundEffect(SE_BANK_CORE, SOUND_CORE_PL1 + (pEm->Routine_1 & 1), SE_3D, (VECTOR*)&pEm->Pos_x);

        pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH;

        Sv0.vy = Direction_ck(pEm->Pos_x, pEm->Pos_z, G.pEnemy[2]->Pos_x, G.pEnemy[2]->Pos_z);

        Sv0.vx = 0;
        Sv0.vz = 0;
        RotMatrix(&Sv0, &M);
        Sv0.vx = 800;
        Sv0.vy = 0;
        ApplyMatrixSV(&M, &Sv0, (SVECTOR*)&pEm->Spd_x);

    case EM37_PLDM_HIT_PUSH:
        pEm->Routine_2 += JointMove(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, JOINT_FWD, 0x200);

        pEm->Pos_x += pEm->Spd_x;
        pEm->Pos_z += pEm->Spd_z;

        pEm->Spd_x >>= 1;
        pEm->Spd_z >>= 1;

        break;

    case EM37_PLDM_HIT_END:
        *(LONG*)&pEm->Routine_0 = SetActorState(PL_R0_MOVE, PL_R1_MV_STAND, RNO_INIT);
        pEm->Damage_cnt = DAMAGE_CNT_NONE;

        pEm->Neck_flg &= ~(NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH);
    }
}

static VOID Em37_pldm01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, 2, 6, 3);
        pEm->Routine_2 = EM37_PLDM_SLIDE_START;

        pEm->Spd_x = 800;
        pEm->Spd_z = 0;

        G.Status_flg |= STAT_PL_BUSY;
        pEm->Damage_cnt |= DAMAGE_CNT_HOLD;
        pEm->Neck_flg = NECK_FLG_DISABLE;

        pEm->Be_flg |= EM_BE_DYING;

        SoundEffect(SE_BANK_CORE, SOUND_CORE_PL1, SE_3D, (VECTOR*)&pEm->Pos_x);
        pEm->Timer2 = 5;

    case EM37_PLDM_SLIDE_START:
        pEm->Routine_2 += JointMove(pEm, Kan, Seq, JOINT_FWD, 0x400);

    case EM37_PLDM_SLIDE_MOVE:
        pEm->Pos_x -= 100;
        if (S8(pEm->Timer2))  // delay before the wall test
        {
            S8(pEm->Timer2)--;
        }

        if ((pEm->Sca_info & SCA_HIT_SOLID) && !S8(pEm->Timer2))
        {
            pEm->Routine_2 = EM37_PLDM_SLIDE_CRASH;
            SetMove(pEm, 0, 0, 3);
            pEm->Spd_x = 0;
            SoundEffect(SE_BANK_CORE, SOUND_CORE_PL2, SE_3D, (VECTOR*)&pEm->Pos_x);
            SoundEffect(SE_BANK_ROOM, 0x29, SE_3D, (VECTOR*)&pEm->Pos_x);
            Pad_vib_set0(3, 0);
            Pad_vib_set1(6, 250, 0);
        }
        break;

    case EM37_PLDM_SLIDE_CRASH:
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x400))
        {
            SetMove(pEm, 1, 0, 3);
            pEm->Routine_2 = EM37_PLDM_SLIDE_DOWN;
        }
        break;

    case EM37_PLDM_SLIDE_DOWN:
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x400))
        {
            SetMove(pEm, 6, 0, 7);
            pEm->Routine_2 = EM37_PLDM_SLIDE_GETUP;

            pEm->Be_flg &= ~EM_BE_DYING;

            pEm->Damage_cnt &= ~DAMAGE_CNT_HOLD;
            pEm->Neck_flg = 0;

            G.Status_flg &= ~STAT_PL_BUSY;
        }
        break;

    case EM37_PLDM_SLIDE_GETUP:
        if (JointMove(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, JOINT_REV, 0x200))
        {
            *(LONG*)&pEm->Routine_0 = SetActorState(PL_R0_MOVE, PL_R1_MV_STAND, RNO_INIT);
        }
    }

    Add_speedXZ(pEm, ANGLE_180);
}

static VOID func_801046AC(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    MATRIX M;    // rotation by the heading to the body
    SVECTOR Sv;  // heading to the body (vy), then the speed vector (vx = 600)

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, 4, 7, 7);
        pEm->Routine_2 = EM37_PLDM_KNOCK_PUSH;
        pEm->Damage_cnt |= DAMAGE_CNT_HOLD;
        SoundEffect(SE_BANK_CORE, SOUND_CORE_PL2, SE_3D, (VECTOR*)&pEm->Pos_x);
        pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH;

        Sv.vy = Direction_ck((SHORT)pEm->Pos_x, (SHORT)pEm->Pos_z, (SHORT)G.pEnemy[2]->Pos_x, (SHORT)G.pEnemy[2]->Pos_z);
        Sv.vx = 0;
        Sv.vz = 0;
        RotMatrix(&Sv, &M);
        Sv.vx = 600;
        Sv.vy = 0;
        ApplyMatrixSV(&M, &Sv, (SVECTOR*)&pEm->Spd_x);

    case EM37_PLDM_KNOCK_PUSH:
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100))
        {
            SetMove(pEm, 3, 0, 3);
            pEm->Routine_2 = EM37_PLDM_KNOCK_LIE;
            pEm->Timer0 = 15;
        }
        pEm->Pos_x += pEm->Spd_x;
        pEm->Pos_z += pEm->Spd_z;
        pEm->Spd_x >>= 1;
        pEm->Spd_z >>= 1;
        break;

    case EM37_PLDM_KNOCK_LIE:
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x400);
        if ((USHORT)pEm->Timer0-- == 0)
        {
            SetMove(pEm, 1, 0, 3);
            pEm->Routine_2 = EM37_PLDM_KNOCK_RISE;
        }
        break;

    case EM37_PLDM_KNOCK_RISE:
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x400))
        {
            SetMove(pEm, 6, 0, 7);
            pEm->Routine_2 = EM37_PLDM_KNOCK_GETUP;

            pEm->Be_flg &= ~EM_BE_DYING;

            pEm->Damage_cnt &= ~DAMAGE_CNT_HOLD;
            pEm->Neck_flg = 0;

            G.Status_flg &= ~STAT_PL_BUSY;
        }
        break;

    case EM37_PLDM_KNOCK_GETUP:
        if (JointMove(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, JOINT_REV, 0x200))
        {
            *(LONG*)&pEm->Routine_0 = SetActorState(PL_R0_MOVE, PL_R1_MV_STAND, RNO_INIT);
        }
    }
}

static VOID Em37_pldm03(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    MATRIX M;    // rotation by the heading to the body
    SVECTOR Sv;  // heading to the body (vy), then the speed vector (vx = 600)

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, 5, 0, 7);
        pEm->Routine_2 = EM37_PLDM_KNOCK_PUSH;
        pEm->Damage_cnt |= DAMAGE_CNT_HOLD;
        SoundEffect(SE_BANK_CORE, SOUND_CORE_PL2, SE_3D, (VECTOR*)&pEm->Pos_x);
        pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH;

        Sv.vy = Direction_ck((SHORT)pEm->Pos_x, (SHORT)pEm->Pos_z, (SHORT)G.pEnemy[2]->Pos_x, (SHORT)G.pEnemy[2]->Pos_z);
        Sv.vx = 0;
        Sv.vz = 0;
        RotMatrix(&Sv, &M);
        Sv.vx = 600;
        Sv.vy = 0;
        ApplyMatrixSV(&M, &Sv, (SVECTOR*)&pEm->Spd_x);

    case EM37_PLDM_KNOCK_PUSH:
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100))
        {
            SetMove(pEm, 3, 0, 3);
            pEm->Routine_2 = EM37_PLDM_KNOCK_LIE;
            pEm->Timer0 = 15;
        }
        pEm->Pos_x += pEm->Spd_x;
        pEm->Pos_z += pEm->Spd_z;
        pEm->Spd_x >>= 1;
        pEm->Spd_z >>= 1;
        if (pEm->Move_cnt == 3 || pEm->Move_cnt == 11)
        {
            Snd_se_walk(STEP_FALL, 0, pEm);
        }
        break;

    case EM37_PLDM_KNOCK_LIE:
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x400);
        if ((USHORT)pEm->Timer0-- == 0)
        {
            SetMove(pEm, 1, 0, 3);
            pEm->Routine_2 = EM37_PLDM_KNOCK_RISE;
        }
        break;

    case EM37_PLDM_KNOCK_RISE:
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x400))
        {
            SetMove(pEm, 6, 0, 7);
            pEm->Routine_2 = EM37_PLDM_KNOCK_GETUP;

            pEm->Be_flg &= ~EM_BE_DYING;

            pEm->Damage_cnt &= ~DAMAGE_CNT_HOLD;
            pEm->Neck_flg = 0;

            G.Status_flg &= ~STAT_PL_BUSY;
        }
        break;

    case EM37_PLDM_KNOCK_GETUP:
        if (JointMove(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, JOINT_REV, 0x200))
        {
            *(LONG*)&pEm->Routine_0 = SetActorState(PL_R0_MOVE, PL_R1_MV_STAND, RNO_INIT);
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
    register PARTS_W* pP_ptr;

    pP_ptr = pEm->pSin_parts_ptr;
    MulJh(pEm, pP_ptr, G5s_jh0_head);
    MulJh(pEm, pP_ptr, G5s_jh1_head);
    MulJh(pEm, pP_ptr, G5s_jh2_head);
    Jh_sort(pEm, pP_ptr);
}

static VOID Goto00_x(ENEMY_WORK* pEm, LONG Vec_y, LONG Vec_z, SHORT Add_dir)
{
    register SHORT Dir;  // y/z angle to the target
    USHORT Sa;           // angle error plus one step; below two steps snaps

    Dir = Direction_ck(pEm->Pos_y, -pEm->Pos_z, Vec_y, -Vec_z);

    Sa = Add_dir + (Dir - pEm->Cdir_x);
    if ((Sa & ANGLE_MASK) < Add_dir * 2)
    {
        pEm->Cdir_x = Dir;
    }
    else
    {
        pEm->Cdir_x -= Add_dir;
        if ((Sa & ANGLE_MASK) < (ANGLE_180 + 1))
        {
            pEm->Cdir_x += Add_dir << 1;
        }
    }
}

static VOID Em37_ob_at(ENEMY_WORK* pEm)
{
    SVECTOR Sv;            // point 0 to point 1; points 2 and 3 are 1/4 and 1/2 along it
    register PARTS_W* pP;  // parts 1 then 0; CSE folds base + 1 away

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

    EF->etc_flg |= Oba_ck_hit((ENEMY_WORK*)&G.Player, pEm) << 1;  // 0/1 result into EM37_ATK_HIT
}

static VOID Em37_ob_at1(ENEMY_WORK* pEm)
{
    SVECTOR Sv;               // point 2 to point 1, halved for point 3
    register ENEMY_WORK* pO;  // owning tentacle, G.pEnemy[EF->No - 1]
    register PARTS_W* pP;     // owner's parts 3, 2, 1; CSE folds base + 3 away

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

    ((EM37_FREE*)EmFree(pO))->etc_flg &= ~(EM37_ATK_HIT | EM37_ATK_HIT1);

    ((EM37_FREE*)EmFree(pO))->etc_flg |= Oba_ck_hit(pEm, (ENEMY_WORK*)&G.Player) * (EM37_ATK_HIT | EM37_ATK_HIT1);
}

static ENEMY_WORK* EM37_Set_enemy_work(UCHAR Id, ENEMY_WORK* pMoto)
{
    register LONG i;             // scan count left, 32 down; stored in Work_no
    register LONG Flg = 0;       // 1 if the enemy table end was extended; rolled back on failure
    register ENEMY_WORK* pEm;    // new enemy work
    register ENEMY_WORK** ppEm;  // table slot scanned, then claimed
    register ENEMY_WORK** pTmp;  // previous ppEnemy_end
    register GLOBAL* pG = &G;
    register ULONG Mem_top;      // bump pointer into the free work memory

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
    *(LONG*)&pEm->M[0][0] = ONE;
    *(LONG*)&pEm->M[0][2] = 0;
    *(LONG*)&pEm->M[1][1] = ONE;
    *(LONG*)&pEm->M[2][0] = 0;
    *(LONG*)&pEm->M[2][2] = ONE;
    pEm->Be_flg = EM_BE_ENABLED;
    pEm->Work_no = i;
    *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_INIT, RNO_INIT, RNO_INIT);
    pEm->Damage_flg = 0;
    pEm->Damage_cnt = DAMAGE_CNT_NONE;
    pEm->Status_flg = 0;
    pEm->In_screen = 0;
    pEm->Sce_flg = SCE_FLG_CLEAR;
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
    ((EM36_FREE*)EmFree(G.pEnemy[2]))->Q0_t &= ~(2 << EF->No);

    if (EF->Q_timer)
    {
        EF->Q_timer--;
        ((EM36_FREE*)EmFree(G.pEnemy[2]))->Q0_t |= 2 << EF->No;
        Pad_vib_set1(3, 130, 0);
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
