/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\EM25.C
 */

/*
    enemy 0x25: floor, ceiling and wall movement, poison spit, eight two-part legs that can
    break off, and enemy 0x26 spawned as children. Built twice from the same source, with
    entry name Em125 without OVL_28 and Em225 with it. EM25.C and EM25_S0.C form one object:
    EM25_S0.C is #included at the end of this file, after the last EM25.C function.
*/
#define EM25_C  // EM25_S0.C is #included below: one object from two source files
// declarations the matching build needs from the headers below (see the *_TU_* blocks in them)
#define EM_SUB_TU_RND_ALT_DECL
#define SCA_TU_ALT_DECL
#include "EM25.H"
#include <LIBGS.H>
#include "EM_SUB.H"
#include "EM_SUB2.H"
#include "ESP.H"
#include "JOINT.H"
#include "MAIN.H"
#include "OBA.H"
#include "PAD.H"
#include "SCA.H"
#include "SCE_AT.H"
#include "SND.H"
#include "SPL_AUTO.H"
#include "DEF\BYTECODE.H"
#include "DEF\FLAG.H"
#include "DEF\ITEM.H"

// data of EM25.C

/*
    two sets of life tables; the _flg40 set is the one used while G.System_flg & 0x40 is set.
    only the four Em25 tables are read, by Em25_Init
*/
static USHORT Em23_life = 0x12C;
static USHORT Em23_life_easy = 0x12C;
static USHORT Em25_life[16] =
{
    0x63,   // 0 //
    0x63,   // 1 //
    0x63,   // 2 //
    0x63,   // 3 //
    0x77,   // 4 //
    0x63,   // 5 //
    0x63,   // 6 //
    0x77,   // 7 //
    0x63,   // 8 //
    0x63,   // 9 //
    0x63,   // 10 //
    0x77,   // 11 //
    0x63,   // 12 //
    0x59,   // 13 //
    0x63,   // 14 //
    0x63    // 15 //
};
static USHORT Em25_life_easy[16] =
{
    0x4F,   // 0 //
    0x59,   // 1 //
    0x63,   // 2 //
    0x4F,   // 3 //
    0x31,   // 4 //
    0x59,   // 5 //
    0x4F,   // 6 //
    0x45,   // 7 //
    0x59,   // 8 //
    0x45,   // 9 //
    0x59,   // 10 //
    0x59,   // 11 //
    0x63,   // 12 //
    0x45,   // 13 //
    0x31,   // 14 //
    0x4F    // 15 //
};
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
static USHORT Em2b_life = 0xFA;    // unused here
static USHORT Em2b_life_easy = 0xC8;    // unused here
static USHORT Em23_life_flg40 = 0xF0;    // unused here
static USHORT Em23_life_easy_flg40 = 0xF0;    // unused here
static USHORT Em25_life_flg40[16] =
{
    0x6D,   // 0 //
    0x6D,   // 1 //
    0x6D,   // 2 //
    0x6D,   // 3 //
    0x81,   // 4 //
    0x6D,   // 5 //
    0x6D,   // 6 //
    0x81,   // 7 //
    0x6D,   // 8 //
    0x6D,   // 9 //
    0x6D,   // 10 //
    0x81,   // 11 //
    0x6D,   // 12 //
    0x63,   // 13 //
    0x6D,   // 14 //
    0x6D    // 15 //
};
static USHORT Em25_life_easy_flg40[16] =
{
    0x4F,   // 0 //
    0x59,   // 1 //
    0x63,   // 2 //
    0x4F,   // 3 //
    0x31,   // 4 //
    0x59,   // 5 //
    0x4F,   // 6 //
    0x45,   // 7 //
    0x59,   // 8 //
    0x45,   // 9 //
    0x59,   // 10 //
    0x59,   // 11 //
    0x63,   // 12 //
    0x45,   // 13 //
    0x31,   // 14 //
    0x4F    // 15 //
};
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
static USHORT Em2b_life_flg40 = 0xFA;    // unused here
static USHORT Em2b_life_easy_flg40 = 0xC8;    // unused here
// Atd[0] presets: 0 floor/ceiling, 1 wall/ceiling transition moves, 2 on a wall, 3 spawned child
static AT_DATA Em25_hit_tbl[4] =
{
    { 0, 0, 0, 800, 800, 0, 0, -1400, 1000, 1000, 1400, 0, 0 },    // 0 //
    { 0, 0, 0, 30, 30, 0, 0, -100, 1000, 1000, 1400, 0, 0 },       // 1 //
    { 0, 0, 0, 30, 30, 0, 0, 0, 1000, 1000, 1400, 0, 0 },          // 2 //
    { 0, 0, 0, 5, 5, 0, 0, -1, 5, 5, 1, 0, 0 }                     // 3 //
};
static CODE_PTR Em25_routine_0[8] =
{
    &Em25_Init,     // 0 //
    &Em25_Move,     // 1 //
    &Em25_Damage,   // 2 //
    &Em25_Die,      // 3 //
    &Em25_Scenario, // 4 //
    0,              // 5 //
    0,              // 6 //
    &Em25_Dead      // 7 //
};
static CODE_PTR Em25_move_tbl[4] =
{
    &Em25_Move_floor,       // 0 //
    &Em25_Move_ceiling,     // 1 //
    &Em25_Move_walldown,    // 2 //
    &Em25_Move_wallset      // 3 //
};
static CODE_PTR Em25_floor_tbl[10] =
{
    &Em25_mv000,    // 0 //
    &Em25_mv01,     // 1 //
    &Em25_mv01,     // 2 //
    &Em25_mv01,     // 3 //
    &Em25_mv04,     // 4 //
    &Em25_mv05,     // 5 //
    &Em25_mv05,     // 6 //
    &Em25_mv07,     // 7 //
    &Em25_mv08,     // 8 //
    &Em25_mv09      // 9 //
};
// walk parameters by Routine_1 - 1: { motion number, turn step, bonus added to the foot-derived Spd_x }
static ULONG Em25_mv01_tbl[3][3] =
{
    { 2, 0x30, 0x64 },    // 0 //
    { 3, 0x10, 0x3C },    // 1 //
    { 3, 0x10, 0x14 }     // 2 //
};
static CODE_PTR Em25_ceiling_tbl[12] =
{
    &Em25_mv001,    // 0 //
    &Em25_mv011,    // 1 //
    &Em25_mv011,    // 2 //
    &Em25_mv011,    // 3 //
    &Em25_mv04,     // 4 //
    &Em25_mv05,     // 5 //
    &Em25_mv05,     // 6 //
    &Em25_mv071,    // 7 //
    &Em25_mv08,     // 8 //
    &Em25_mv09,     // 9 //
    &Em25_mv0a,     // 10 //
    &Em25_mv0b      // 11 //
};
static CODE_PTR move_wall_tbl[8] =
{
    &Em25_Mv_wall000,   // 0 //
    &Em25_Mv_wall10,    // 1 //
    &Em25_Mv_wall200,   // 2 //
    &Em25_Mv_wall30,    // 3 //
    &Em25_Mv_wall40,    // 4 //
    &Em25_Mv_wall50,    // 5 //
    &Em25_Mv_wall60,    // 6 //
    &Em25_Mv_wall70     // 7 //
};
// random wall turn steps used by Em25_Mv_wall40
static SHORT ceil_turn_tbl[8] =
{
    64,     // 0 //
    -64,    // 1 //
    64,     // 2 //
    -64,    // 3 //
    32,     // 4 //
    -64,    // 5 //
    64,     // 6 //
    -32     // 7 //
};
static CODE_PTR move_wallset_tbl[8] =
{
    &Em25_Mv_wall001,   // 0 //
    &Em25_Mv_wall10,    // 1 //
    &Em25_Mv_wall201,   // 2 //
    &Em25_Mv_wall30,    // 3 //
    &Em25_Mv_wall40,    // 4 //
    &Em25_Mv_wall50,    // 5 //
    &Em25_Mv_wall60,    // 6 //
    &Em25_Mv_wall70     // 7 //
};

VOID EM_MAIN(ENEMY_WORK* pEm)
{
    LONG ground;    // Water_ck() + 70, used only on the stopped/water branch

    if (!(G.Stop_flg & STOP_ENEMY_MOVE))
    {
        if (pEm->Damage_cnt & 0x7F)
        {
            pEm->Damage_cnt--;
        }

        if (EF->No_fire)
        {
            EF->No_fire--;
        }

        Em25_routine_0[pEm->Routine_0](pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr);

        pEm->nFloor = -pEm->Pos_y / 1800;

        Oba_ck_em(pEm);
        Sca_ck_em(pEm, 0x600);

        Em25_kage_move(pEm);
        Em25_spark_move(pEm);
    }
    else if (EF->Water_flt)
    {
        // while stopped with Water_flt set, set Pos_y to min( Water_ck() + 70, Ground )
        ground = Water_ck(pEm->Pos_x, pEm->Pos_z) + 70;
        if (ground < pEm->Ground)
        {
            pEm->Pos_y = ground;
        }
        else
        {
            pEm->Pos_y = pEm->Ground;
        }
    }
}

static VOID Em25_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register EM25_FREE* pFp;    // local alias for this enemy's overlay free block (EF)
    register ULONG i;    // loop index
    register PARTS_W* pP_ptr;  // neck part pointer
    pEm->Be_flg |= (EM_BE_EFF_CLUT_LO | EM_BE_EFF_CLUT_HI);

    *(ULONG*)&pEm->Routine_0 = 1;

    if (G.System_flg & SYS_ALT_DATA_SET)
    {
        pEm->Life = ((G.System_flg & SYS_EASY_MODE) ? Em25_life_easy_flg40[Rnd() & 0xF] : Em25_life_flg40[Rnd() & 0xF]) + (Rnd() & 3);
    }
    else
    {
        pEm->Life = ((G.System_flg & SYS_EASY_MODE) ? Em25_life_easy[Rnd() & 0xF] : Em25_life[Rnd() & 0xF]) + (Rnd() & 3);
    }

    pEm->D_life_u = 6;
    pEm->D_life_c = 6;
    pEm->D_life_d = 6;

    pEm->Damage_flg = 0;
    pEm->Sce_flg = 0;
    pEm->Down_cnt = 0;
    for (i = 0; i < 12; i++)
    {
        pEm->Free[i + 1] = 0;
    }

    SET_MOVE(pEm, 1, 0, 0);
    Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));

    pP_ptr = &pEm->pSin_parts_ptr[8];
    pEm->Neck_flg = 0;
    pEm->Neck_no = 8;
    pP_ptr->Free[0] = 0;
    pP_ptr->Free[1] = 0;
    pP_ptr->Free[2] = 0x60;
    pP_ptr->Free[3] = 0x60;
    pP_ptr->Free[4] = 0x200;
    pP_ptr->Free[5] = 0x138;

    Kage_work_set((ULONG*)&pEm->pKage_work, 0, 0x3200320, 0, (VECTOR*)&pEm->Pos_x);

    EF->Foot_cnt = 8;

    pEm->nOba = 1;
    pEm->Atd[0] = Em25_hit_tbl[0];
    pEm->Eff_at_r = 800;

    pFp = EF;
    if (!Ck_em_id(pEm, &pFp->pPartner, 0x25, 1))
    {
        pFp->pPartner = 0;
    }
    switch (pEm->Type & 0xF)
    {
        case TYPE_25_FLOOR:
            pFp->Place = 0;
            pFp->Flip = 0;
            pEm->Be_flg |= (EM_BE_HIT_PART0 | EM_BE_HIT_PART1);
            break;

        case TYPE_25_TENJO00: case 3:
            pFp->Place = 1;
            pFp->Flip = 0x800;
            pEm->Cdir_z = 0x800;
            pEm->Atd[0].Ofs_y = 0;
            pEm->Be_flg |= EM_BE_HIT_PART2;
            pFp->Down_point = pEm->Pos_y + 1250;
            break;

        case TYPE_25_WALL00: case 5: case TYPE_25_WALL10: case 7: case 8: case 9: case 10: case 11:
            pFp->Place = 3;
            pFp->Flip = 0x800;
            pFp->Wall_pos = ((UCHAR)pEm->Type - TYPE_25_WALL00) >> 1;
            pEm->Cdir_y = pFp->Wall_pos << 10;
            pEm->Atd[0] = Em25_hit_tbl[2];
            Sca_ck_hit((VECTOR*)&pEm->Pos_x, 800, 1 << pEm->nFloor, 0x400);
            Ck_lock_wall(pEm);
            if (!(pEm->Type & 0xF0))
            {
                pFp->Down_point = -3960;
            }
            else
            {
                pFp->Down_point = ((pEm->Type & 0xF0) >> 4) * -1800 + 1250;
            }

            pFp->Kage_routine = 1;
            break;
    }
}

static VOID Em25_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Get_target_pl(pEm);

    Em25_move_tbl[EF->Place](pEm, Kan, Seq);

    Set_gunrange(pEm);

    if (EF->at_cnt)
    {
        EF->at_cnt--;
    }

    if (EF->Nowall_cnt)
    {
        EF->Nowall_cnt--;
    }

    if (EF->sch_flg)
    {
        EF->sc_timer++;
    }
    else
    {
        EF->sc_timer = 0;

        EF->Rno1_bak = pEm->Routine_1;
        EF->Rno2_bak = pEm->Routine_2;
        EF->Rno3_bak = pEm->Routine_3;
    }
}

static VOID Em25_Move_floor(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Em25_floor_tbl[pEm->Routine_1](pEm, Kan, Seq);
}

static VOID Em25_mv_taiki(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
        case 0:
            SET_MOVE(pEm, 0, 0, 3);
            pEm->Routine_2 = 1;

            pEm->Timer0 = (Rnd() + 10) & 0x1F;

        case 1:
            Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x400));

            if ((USHORT)pEm->Timer0-- == 0)
            {
                *(ULONG*)&pEm->Routine_0 = 0x101;
                if (Rnd() & 1)
                {
                    *(ULONG*)&pEm->Routine_0 = 0x401;
                }
            }
            break;
    }
}

static VOID Em25_mv000(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register SHORT Dir0;    // turn step toward the target at 0x80 (0 = within 0x80)
    register USHORT LL;     // low 16 bits of the distance to the current target
    register SHORT Dir1;    // turn step toward the target at 0x400 (0 = within 0x400)
    Em25_mv_taiki(pEm, Kan, Seq);

    LL = EF->Target_pl ? pEm->L_spl : pEm->L_pl;

    Dir0 = Em25_goto00(pEm, 0x80);
    Em25_goto00(pEm, 0x100);
    Dir1 = Em25_goto00(pEm, 0x400);

    if (Dir1 && LL < 8000)
    {
        *(ULONG*)&pEm->Routine_0 = 0x501;
    }

    if (G.Room_player_flg & 1)
    {
        *(ULONG*)&pEm->Routine_0 = 0x901;
        if (Rnd() & 1)
        {
            *(ULONG*)&pEm->Routine_0 = 0x501;
        }
    }

    if (EF->at_cnt == 0)
    {
        if (LL < 7500 && !Dir0 && LL > 3000)
        {
            *(ULONG*)&pEm->Routine_0 = 0x701;
        }

        if (LL < 6000 && !Dir0 && LL > 1000)
        {
            if ((0x340 >> (Rnd() & 0xF)) & 1)
            {
                *(ULONG*)&pEm->Routine_0 = 0x801;
            }
            else
            {
                *(ULONG*)&pEm->Routine_0 = 0x701;
            }
        }
    }
}

static VOID Em25_mv01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
        case 0:
            SET_MOVE(pEm, Em25_mv01_tbl[pEm->Routine_1 - 1][0], 0, 3);
            pEm->Routine_2 = 1;

            pEm->Spd_z = 0;

            pEm->Timer0 = Rnd() & 0x2E;

        case 1:
            pEm->Cdir_y += Em25_goto00(pEm, Em25_mv01_tbl[pEm->Routine_1 - 1][1]);

            Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x400));
            Set_foot_se(pEm);

            Em25_foot_set(pEm, 1);
            pEm->Timer1 = pEm->Spd_x;

            pEm->Spd_x += Em25_mv01_tbl[pEm->Routine_1 - 1][2];

            // end when the timer expires, or on the floor within 1500 of the target
            if ((USHORT)pEm->Timer0-- == 0
             || (!EF->Place
               && (EF->Target_pl ? (pEm->L_spl & 0x3FFFFFFF) : pEm->L_pl) < 1500))
            {
                *(ULONG*)&pEm->Routine_0 = 1;
            }
            break;
    }

    Add_speedXZ(pEm, EF->Flip);
}

static VOID Em25_mv04(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
        case 0:
            SET_MOVE(pEm, 3, 0, 3);
            pEm->Routine_2 = 1;

            pEm->Timer0 = (Rnd() + 10) & 0x3F;
            pEm->Timer1 = 0x18;
            if (Rnd() & 1)
            {
                pEm->Timer1 = -0x18;
            }

            if (EF->Place)
            {
                pEm->Timer1 = -pEm->Timer1;
            }

        case 1:
            pEm->Cdir_y += pEm->Timer1;

            Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x400));
            Set_foot_se(pEm);

            if ((USHORT)pEm->Timer0-- == 0)
            {
                *(ULONG*)&pEm->Routine_0 = 1;
            }
            break;
    }
}

static VOID Em25_mv05(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register SHORT Add_dir;    // turn step returned by Em25_goto00 this frame (0 = within one step)

    // per Routine_1 (5, 6): { motion number, turn step }
    ULONG Em25_mv03_tbl[2][2] =
    {
        { 2, 0x80 },    // 0 //
        { 3, 0x20 }     // 1 //
    };

    switch (pEm->Routine_2)
    {
        case 0:
            SET_MOVE(pEm, Em25_mv03_tbl[pEm->Routine_1 - 5][0], 0, 3);
            pEm->Routine_2 = 1;

            pEm->Timer1 = (Rnd() & 0x1F) + 0x3C;

        case 1:
            Add_dir = Em25_goto00(pEm, Em25_mv03_tbl[pEm->Routine_1 - 5][1]);

            pEm->Cdir_y += Add_dir;

            if ((USHORT)pEm->Timer1-- == 0 || !Add_dir)
            {
                pEm->Routine_2 = 2;
            }

            Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x400));
            Set_foot_se(pEm);

            break;

        case 2:
            *(ULONG*)&pEm->Routine_0 = 1;
    }
}

static VOID Em25_mv07(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PLAYER_WORK* pTg;  // current target (player or sub-player)
    register SHORT Dir;    // turn step toward the target (0 = within 0x40)
    pTg = (EF->Target_pl) ? (PLAYER_WORK*)G.pEnemy[1] : &G.Player;

    switch (pEm->Routine_2)
    {
        case 0:
            SET_MOVE(pEm, 4, 0, 3);
            pEm->Routine_2 = 1;

            pEm->Spd_z = 0;

        case 1:
            pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x400));

            pEm->Spd_x = 100;
            Add_speedXZ(pEm, 0);
            break;

        case 2:
            SET_MOVE(pEm, 5, 0, 3);
            pEm->Timer0 = (Rnd() & 0x1F) + 0x14;
            pEm->Routine_2 = 3;

        case 3:
            Dir = Goto00_ck(pEm, pTg->Pos_x, pTg->Pos_z, 0x40);
            pEm->Cdir_y += Dir;

            Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x400));

            if (!Dir)
            {
                pEm->Routine_2 = 4;
            }

            if ((USHORT)pEm->Timer0-- == 0)
            {
                pEm->Routine_2 = 6;
            }
            break;

        case 4:
            SET_MOVE(pEm, 5, 0, 3);
            pEm->Routine_2 = 5;

            pEm->Timer0 = (Rnd() & 0x1F) + 10;
            pEm->Spd_x = 300;

        case 5:
            Goto00(pEm, pTg->Pos_x, pTg->Pos_z, 0x10);

            Add_speedXZ(pEm, EF->Flip);

            Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x400));

            if ((USHORT)pEm->Timer0-- == 0 || pEm->At_em_no != 0xFF || (pEm->Sca_info & 1) || Goto00_ck(pEm, pTg->Pos_x, pTg->Pos_z, 0x200))
            {
                pEm->Routine_2 = 6;
            }

            if (Em25_atck_ck(pEm, 1500, 4300))
            {
                pEm->Routine_2 = 6;
            }
            break;

        case 6:
            SET_MOVE(pEm, 7, 0, 3);
            pEm->Spd_x = 100;
            pEm->Routine_2 = 7;

        case 7:
            Add_speedXZ(pEm, EF->Flip);
            pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x400));
            break;

        case 8:
            *(ULONG*)&pEm->Routine_0 = 1;

            EF->at_cnt = 15;
    }
    Set_foot_se(pEm);
}

static VOID Em25_mv08(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    SVECTOR Off_sv;    // unused; reserves a stack slot

    switch (pEm->Routine_2)
    {
        case 0:
            SET_MOVE(pEm, 11, 0, 3);
            pEm->Routine_2 = 1;

            Set_poison(pEm, EF->Place + ESP_TYPE(0, 1), pEm->Cdir_y + EF->Flip);

        case 1:
            pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x400));
            break;

        case 2:
            *(ULONG*)&pEm->Routine_0 = 1;
            EF->at_cnt = 15;
            break;

        case 3:
            if (Em25_mv08sp(pEm, Kan, Seq))
            {
                *(ULONG*)&pEm->Routine_0 = 1;
                EF->at_cnt = 15;
            }
    }
    Set_foot_se(pEm);
    Em_seq_sound(pEm);
}

static LONG Em25_mv08sp(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register ULONG type;    // Set_poison Type on the walls (EM25_POISON_WORLD, move 1 when the target is within 3000, else move 0)

    switch (pEm->Routine_3)
    {
        case 0:
            pEm->Routine_3 = 1;
            SET_MOVE(pEm, 10, 0, 3);

        case 1:
            Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x400));
            if (*pEm->pNow_seq & 0x10000)
            {
                pEm->Routine_3 = 2;
                Snd_se_enem(3, pEm);

                if (EF->Place < 2)
                {
                    Set_poison(pEm, EF->Place + ESP_TYPE(0, 1), pEm->Cdir_y + EF->Flip);
                    return 0;
                }
                type = ((EF->Target_pl ? (pEm->L_spl & 0x3FFFFFFF) : pEm->L_pl) < 3000) ? (EM25_POISON_WORLD | ESP_TYPE(1, 1)) : (EM25_POISON_WORLD | ESP_TYPE(0, 1));
            }
            else
            {
                break;
            }
            Set_poison(pEm, type, Get_wallshot(pEm));

            return 0;

        case 2:
            if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x400)))
            {
                pEm->Routine_3 = 3;
            }
            break;

        case 3:
            return 1;
    }

    return 0;
}

static VOID Em25_mv09(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    MATRIX Tm;                  // rotation matrix of the leap heading
    SVECTOR Tsv;                // leap angles, then the speed vector before rotation by Tm
    register PLAYER_WORK* pTg;  // current target (player or sub-player)

    pTg = (EF->Target_pl) ? (PLAYER_WORK*)G.pEnemy[1] : &G.Player;

    switch (pEm->Routine_2)
    {
        case 0:
            SET_MOVE(pEm, 8, 0, 3);
            pEm->Routine_2 = 1;

            Tsv.vy = Direction_ck(pEm->Pos_x, pEm->Pos_z, pTg->Pos_x, pTg->Pos_z);

            Tsv.vx = 0;
            Tsv.vy += Rnd() + 0x380 + (Rnd() & 1) * 0x800;
            Tsv.vz = 0;
            pEm->Timer0 = Tsv.vy;
            RotMatrix(&Tsv, &Tm);

            Tsv.vx = (Rnd() & 0x3F) + 400;
            Tsv.vy = 0;
            Tsv.vz = 0;
            ApplyMatrixSV(&Tm, &Tsv, (SVECTOR*)&pEm->Spd_x);

        case 1:
            pEm->Cdir_y += Em25_goto00(pEm, 0x60);
            Add_speedXZ(pEm, EF->Flip + pEm->Timer0);
            pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x400));
            break;

        case 2:
            *(ULONG*)&pEm->Routine_0 = 1;

            EF->sc_timer = 0;
    }
}

static VOID Em25_Move_ceiling(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Em25_ceiling_tbl[pEm->Routine_1](pEm, Kan, Seq);
}

static VOID Em25_mv001(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register SHORT Dir0;    // turn step toward the target at 0x80 (0 = within 0x80)
    register USHORT LL;     // low 16 bits of the distance to the current target

    Em25_mv_taiki(pEm, Kan, Seq);

    LL = EF->Target_pl ? pEm->L_spl : pEm->L_pl;

    Dir0 = Em25_goto00(pEm, 0x80);
    Em25_goto00(pEm, 0x100);
    Em25_goto00(pEm, 0x400);

    if (G.Room_player_flg & 1)
    {
        *(ULONG*)&pEm->Routine_0 = 0x901;
        if (Rnd() & 1)
        {
            *(ULONG*)&pEm->Routine_0 = 0x501;
        }
    }

    if (EF->at_cnt == 0)
    {
        if (LL > 3000 && LL < 7500)
        {
            if (!Dir0 && ((0x340 >> (Rnd() & 0xF)) & 1))
            {
                *(ULONG*)&pEm->Routine_0 = 0x701;
            }
            else
            {
                *(ULONG*)&pEm->Routine_0 = 0x101;
            }
        }

        if (LL < 3000 && !Dir0)
        {
            if ((0x340 >> (Rnd() & 0xF)) & 1)
            {
                *(ULONG*)&pEm->Routine_0 = 0x801;
            }
            else
            {
                *(ULONG*)&pEm->Routine_0 = 0x701;
            }
        }
    }
}

static VOID Em25_mv011(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register ENEMY_WORK* pOther; // enemy stored in EF->pPartner
    register LONG dist;          // XZ distance to pOther

    Em25_mv01(pEm, Kan, Seq);

    pOther = EF->pPartner;
    dist = 9999;
    if (pOther && pOther->Routine_0 != 7)
    {
        dist = SquareRoot0((pEm->Pos_x - pOther->Pos_x) * (pEm->Pos_x - pOther->Pos_x)
                          + (pEm->Pos_z - pOther->Pos_z) * (pEm->Pos_z - pOther->Pos_z));
        if (EF_OF(pOther)->Place < 2)
        {
            dist = 9999;
        }
    }

    if (Sca_ck_hit((VECTOR*)&pEm->Pos_x, 800, 1 << pEm->nFloor, 0x200))
    {
        return;
    }
    if (Sca_ck_hit((VECTOR*)&pEm->Pos_x, 800, 1 << pEm->nFloor, 0x400))
    {
        if (dist < 2500)
        {
            if (pOther)
            {
                pEm->Routine_1 = 11;
            }
            else
            {
                pEm->Routine_1 = 4;
            }
            *(USHORT*)&pEm->Routine_2 = 0;
        }
        else if (!EF->Nowall_cnt && !(G.Room_enemy_flg & 0x20))
        {
            if ((EF->Wall_pos = Ck_lock_wall(pEm)))
            {
                EF->Wall_pos--;
                if (!Ck_wall_edge(pEm, 0x400) && !Ck_wall_edge(pEm, -0x400))
                {
                    if (Ck_near_wall(pEm, EF->pWall, EF->Wall_pos))
                    {
                        pEm->Routine_1 = 10;
                        *(USHORT*)&pEm->Routine_2 = 0;
                        EF->Cont_flg = 1;
                        G.Room_enemy_flg |= 0x20;
                    }
                }
            }
        }
        else
        {
            pEm->Routine_1 = 4;
            *(USHORT*)&pEm->Routine_2 = 0;
        }
    }
}

static VOID Em25_mv071(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register SHORT Add_dir;    // turn step returned by Em25_goto00 this frame (0 = within one step)

    switch (pEm->Routine_2)
    {
        case 0:
            SET_MOVE(pEm, 4, 0, 3);
            pEm->Routine_2 = 1;

            pEm->Spd_z = 0;

        case 1:
            pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x400));

            pEm->Spd_x = 100;
            Add_speedXZ(pEm, EF->Flip);

            break;

        case 2:
            SET_MOVE(pEm, 5, 0, 3);
            pEm->Timer0 = (Rnd() & 0x1F) + 0x2D;
            pEm->Routine_2 = 3;

        case 3:
            Add_dir = Em25_goto00(pEm, 0x40);
            pEm->Cdir_y += Add_dir;

            Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x400));

            if (!Add_dir)
            {
                pEm->Routine_2 = 4;
            }

            if ((USHORT)pEm->Timer0-- == 0)
            {
                pEm->Routine_2 = 6;
            }
            break;

        case 4:
            SET_MOVE(pEm, 5, 0, 3);
            pEm->Routine_2 = 5;

            pEm->Timer0 = (Rnd() & 0x1F) + 10;
            pEm->Timer2 = 1;
            pEm->Spd_x = 300;

        case 5:
            pEm->Cdir_y += Em25_goto00(pEm, 0x10);

            Add_speedXZ(pEm, EF->Flip);

            Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x400));

            if (!--*(SCHAR*)&pEm->Timer2)
            {
                Snd_se_enem(3, pEm);
                Set_poison(pEm, EM25_POISON_WORLD | ESP_TYPE(2, 1), pEm->Cdir_y);
                pEm->Timer2 = 12;
            }

            if ((USHORT)pEm->Timer0-- == 0 || Em25_goto00(pEm, 0x200) || (pEm->Sca_info & 1) || pEm->At_em_no != 0xFF)
            {
                pEm->Routine_2 = 6;
            }

            break;

        case 6:
            SET_MOVE(pEm, 7, 0, 3);
            pEm->Spd_x = 100;
            pEm->Routine_2 = 7;

        case 7:
            Add_speedXZ(pEm, EF->Flip);
            pEm->Routine_2 += Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x400));
            break;

        case 8:
            *(ULONG*)&pEm->Routine_0 = 1;

            EF->at_cnt = 60;
    }
    Set_foot_se(pEm);
}

static VOID Em25_mv0a(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
        case 0:
            pEm->Routine_2 = 1;
            pEm->Cdir_y &= 0xFFF;
            pEm->Timer0 = (EF->Sc_dir - pEm->Cdir_y) & 0xFFF;
            pEm->Timer1 = 0x18;
            if (pEm->Timer0 & 0x800)
            {
                pEm->Timer0 = (pEm->Cdir_y - EF->Sc_dir) & 0xFFF;
                pEm->Timer1 = -pEm->Timer1;
            }
            SET_MOVE(pEm, 3, 0, 3);

        case 1:
            if (pEm->Timer0 > 0)
            {
                pEm->Cdir_y += pEm->Timer1;
                pEm->Timer0 -= 0x18;
            }
            else
            {
                pEm->Routine_2 = 2;
                pEm->Cdir_y = EF->Sc_dir;
            }
            Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x400));
            break;

        case 2:
            pEm->Routine_2 = 3;
            pEm->Spd_x = 25;
            pEm->Spd_z = 0;

            pEm->Atd[0] = Em25_hit_tbl[1];

            SET_MOVE(pEm, 14, 0, 3);

        case 3:
            Add_speedXZ(pEm, EF->Flip);
            if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x400)))
            {
                *(ULONG*)&pEm->Routine_0 = 1;
                EF->Place = 2;

                pEm->Spd_x = 450;

                Add_speedXZ(pEm, EF->Flip);
                pEm->Pos_y += 1250;
                EF->Down_point = pEm->Pos_y;
                EF->Cont_flg = 0;
                G.Room_enemy_flg &= 0xFFDF;
                Em25_Mv_wall000(pEm, Kan, Seq);
            }
    }

    Set_foot_se(pEm);
}

static VOID Em25_mv0b(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register ENEMY_WORK* pOther;   // enemy stored in EF->pPartner

    pOther = EF->pPartner;
    if (!pEm->Routine_2)
    {
        pEm->Routine_2 = 1;
        SET_MOVE(pEm, 2, 0, 3);
        pEm->Timer0 = 60;
        pEm->Timer1 = Goto00_ck(pEm, pOther->Pos_x, pOther->Pos_z, 0x40);
    }
    pEm->Cdir_y += pEm->Timer1;
    Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x400));
    Set_foot_se(pEm);
    Em25_foot_set(pEm, 1);
    pEm->Spd_x += Em25_mv01_tbl[0][2];
    if (!--pEm->Timer0)
    {
        *(ULONG*)&pEm->Routine_0 = 1;
    }
    if (!(pEm->Sca_info & 1))
    {
        Add_speedXZ(pEm, EF->Flip);
    }
}

static VOID Em25_Move_walldown(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    move_wall_tbl[pEm->Routine_1](pEm, Kan, Seq);
}

static VOID Em25_wall_init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (EF->Wall_pos & 1)
    {
        pEm->Cdir_x = pEm->Cdir_y;
        pEm->Cdir_z = 0;
    }
    else
    {
        pEm->Cdir_x = 0;
        pEm->Cdir_z = 0x400;
    }

    pEm->Atd[0] = Em25_hit_tbl[2];

    EF->Sc_dir = 0;

    EF->Kage_routine = 1;

    SET_MOVE(pEm, 0, 0, 3);
    Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x400));
}

static VOID Em25_Mv_wall000(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register LONG dist;             // target Pos_y minus own Pos_y (positive = target is lower)
    register LONG water;            // water surface height under the enemy
    register PLAYER_WORK* pTg;      // current target (player or sub-player)

    Em25_wall_init(pEm, Kan, Seq);

    pTg = (EF->Target_pl) ? (PLAYER_WORK*)G.pEnemy[1] : &G.Player;
    dist = pTg->Pos_y - pEm->Pos_y;
    if (dist > 3500)
    {
        water = Water_ck(pEm->Pos_x, pEm->Pos_z);
        if (water >= pEm->Ground)
        {
            pEm->Timer0 = (dist - 3500) / 100;
        }
        else
        {
            if ((pEm->Timer0 = (-(pEm->Pos_y + 2200) + water) / 100) < 0)
            {
                pEm->Timer0 = 0;
            }
        }

        if (pEm->Timer0)
        {
            pEm->Timer0 += Rnd() & 3;
            pEm->Routine_1 = 1;
            *(USHORT*)&pEm->Routine_2 = 0;
            EF->Em_next = 2;
            return;
        }
    }

    pEm->Routine_1 = 2;
    *(USHORT*)&pEm->Routine_2 = 1;
    pEm->Timer0 = (Rnd() & 0xF) + 0x1E;
}

static VOID Em25_Mv_wall10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!pEm->Routine_2)
    {
        pEm->Routine_2 = 1;
        pEm->Spd_x = 100;
        pEm->Spd_y = 0;
        pEm->Spd_z = 0;
        SET_MOVE(pEm, 2, 0, 3);
    }

    if (pEm->Timer0)
    {
        Em25_add_speed(pEm, 0, 0, 0);
        pEm->Timer0--;
    }
    Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x400));
    Set_foot_se(pEm);

    if (!pEm->Timer0)
    {
        pEm->Routine_1 = EF->Em_next;
        *(USHORT*)&pEm->Routine_2 = 0;
        pEm->Timer0 = (Rnd() & 0xF) + 0xF;
    }
}

static VOID Em25_Mv_wall200(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!pEm->Routine_2)
    {
        pEm->Routine_2 = 1;
        SET_MOVE(pEm, 0, 0, 3);
    }

    Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x400));

    if (!--pEm->Timer0)
    {
        if (((EF->Target_pl ? (pEm->L_spl & 0x3FFFFFFF) : pEm->L_pl) < 3000) && ((0x340 >> (Rnd() & 0xF)) & 1))
        {
            pEm->Routine_1 = 7;
        }
        else
        {
            pEm->Routine_1 = 3;
        }

        *(USHORT*)&pEm->Routine_2 = 0;
    }
}

static VOID Em25_Mv_wall30(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
        case 0:
            pEm->Routine_2 = 1;
            pEm->Timer1 = Ck_wall_to_pl(pEm, 0x20);

            if (!pEm->Timer1)
            {
                pEm->Routine_1 = 7;
                *(USHORT*)&pEm->Routine_2 = 0;
                break;
            }
            pEm->Timer0 = (pEm->Timer1 > 0) ? 0x400 : -0x400;
            if (!EF->Wall_pos)
            {
                pEm->Timer0 = -pEm->Timer0;
            }

        case 1:
            pEm->Routine_2 = 2;
            pEm->Timer2 = (Rnd() & 0xF) + 0xF;
            SET_MOVE(pEm, 2, 0, 3);

        case 2:
            Em25_wall_rot(pEm, pEm->Timer1);
            if ((EF->Sc_dir & 0xFFF) == (pEm->Timer0 & 0xFFF))
            {
                pEm->Routine_1 = 6;

                *(USHORT*)&pEm->Routine_2 = 0;
                break;
            }
            if (!--*(SCHAR*)&pEm->Timer2)
            {
                pEm->Routine_2 = 3;
                pEm->Timer2 = (Rnd() & 0xF) + 1;
                SET_MOVE(pEm, 0, 0, 3);
            }
            break;

        case 3:
            if (!--*(SCHAR*)&pEm->Timer2)
            {
                pEm->Routine_2 = 1;
            }
    }

    Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x400));
    Set_foot_se(pEm);
}

static VOID Em25_Mv_wall40(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register USHORT dd;    // absolute turn step of this frame

    switch (pEm->Routine_2)
    {
        case 0:
            pEm->Routine_2 = 1;
            pEm->Timer1 = (!EF->Em_next) ? ceil_turn_tbl[Rnd() & 7] : 0x40;
            EF->Cont_flg = 1;

        case 1:
            pEm->Routine_2 = 2;
            if (!EF->Em_next)
            {
                pEm->Timer2 = (Rnd() & 0xF) + 0xF;
            }
            else
            {
                *(SCHAR*)&pEm->Timer2 = -1;
            }

            if (abs(pEm->Timer1) == 0x20)
            {
                SET_MOVE(pEm, 2, 0, 3);
            }
            else
            {
                SET_MOVE(pEm, 1, 0, 3);
            }

        case 2:
            Em25_wall_rot(pEm, pEm->Timer1);

            dd = abs(pEm->Timer1);
            if ((((EF->Sc_dir & 0xFFF) - 0x800 + dd) & 0xFFF) <= dd * 2)
            {
                if (G.Room_enemy_flg & 0x20)
                {
                    pEm->Routine_2 = 4;
                    SET_MOVE(pEm, 0, 0, 3);
                }
                else
                {
                    pEm->Routine_2 = 5;
                }
            }

            if (!--*(SCHAR*)&pEm->Timer2)
            {
                pEm->Routine_2 = 3;
                pEm->Timer2 = (Rnd() & 0xF) + 0xF;
                SET_MOVE(pEm, 0, 0, 3);
            }
            break;

        case 3:
            if (!--*(SCHAR*)&pEm->Timer2)
            {
                pEm->Routine_2 = 1;
            }

            break;

        case 4:
            if (G.Room_enemy_flg & 0x20)
            {
                break;
            }

        case 5:
            // start climbing: point Sc_dir at 0x800 and move until Pos_y reaches Down_point
            pEm->Routine_2 = 6;
            EF->Sc_dir = 0x800;
            EF->Cont_flg = 1;
            G.Room_enemy_flg |= 0x20;
            pEm->Spd_x = 100;
            pEm->Spd_y = 0;
            pEm->Spd_z = 0;
            SET_MOVE(pEm, 2, 0, 3);
            break;

        case 6:
            Em25_add_speed(pEm, 0, 0, 0);
            if (pEm->Pos_y <= EF->Down_point)
            {
                pEm->Pos_y = EF->Down_point;
                pEm->Routine_1 = 5;
                *(USHORT*)&pEm->Routine_2 = 0;
            }
    }

    Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x400));
    Set_foot_se(pEm);
}

static VOID Em25_Mv_wall50(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register ENEMY_WORK* pOther;   // enemy stored in EF->pPartner
    register LONG dist;             // XZ distance to pOther

    dist = 9999;
    switch (pEm->Routine_2)
    {
        case 0:
            pEm->Routine_2 = 1;
            if (EF->Wall_pos & 1)
            {
                pEm->Spd_x = 0;
                pEm->Spd_y = 25;
            }
            else
            {
                pEm->Spd_x = 25;
                pEm->Spd_y = 0;
            }
            pEm->Spd_z = 0;

            pEm->Atd[0] = Em25_hit_tbl[1];

            SET_MOVE(pEm, 0, 0, 3);

        case 1:
            // wait while the pPartner enemy is near
            pOther = EF->pPartner;
            if (pOther && pOther->Routine_0 != 7)
            {
                dist = SquareRoot0((pEm->Pos_x - pOther->Pos_x) * (pEm->Pos_x - pOther->Pos_x)
                                  + (pEm->Pos_z - pOther->Pos_z) * (pEm->Pos_z - pOther->Pos_z));
                if (EF_OF(pOther)->Place != 1)
                {
                    dist = 9999;
                }
            }
            if (dist > 2500)
            {
                pEm->Routine_2 = 2;
                SET_MOVE(pEm, 14, 0, 3);
            }
            Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x400));
            break;

        case 2:
            Add_speedXYZ(pEm, 0, EF->Sc_dir);
            if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x400)))
            {
                EF->Place = 1;
                EF->Flip = 0x800;
                if (EF->Wall_pos & 1)
                {
                    pEm->Cdir_y = pEm->Cdir_x + 0x800;
                }
                else
                {
                    pEm->Cdir_y += 0x800;
                }

                pEm->Cdir_x = 0;
                pEm->Cdir_z = 0x800;

                EF->Nowall_cnt = 150;

                pEm->Pos_y -= 475;
                pEm->Spd_x = 1225;
                Add_speedXZ(pEm, EF->Flip);

                pEm->Atd[0] = Em25_hit_tbl[0];
                pEm->Atd[0].Ofs_y = 0;

                *(ULONG*)&pEm->Routine_0 = 1;
                EF->Cont_flg = 0;
                G.Room_enemy_flg &= 0xFFDF;

                EF->Kage_routine = 0;
            }
    }

    Set_foot_se(pEm);
}

static VOID Em25_Mv_wall60(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
        case 0:
            pEm->Routine_2 = 1;
            pEm->Timer0 = (Rnd() & 0xF) + 0x1E;
            pEm->Spd_x = 300;
            pEm->Spd_y = 0;
            pEm->Spd_z = 0;
            SET_MOVE(pEm, 4, 0, 3);

        case 1:
            if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x400)))
            {
                pEm->Routine_2 = 2;
                SET_MOVE(pEm, 5, 0, 3);
            }
            break;

        case 2:
            Em25_add_speed(pEm, 0, 0, 0);
            Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x400));

            if (Ck_wall_edge(pEm, EF->Sc_dir) || pEm->At_em_no != 0xFF || (pEm->Sca_info & 1))
            {
                pEm->Routine_2 = 3;
                SET_MOVE(pEm, 7, 0, 3);
            }

            if (Em25_atck_ck(pEm, 2000, 4300))
            {
                pEm->Routine_2 = 3;
                SET_MOVE(pEm, 7, 0, 3);
            }
            break;

        case 3:
            if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x400)))
            {
                pEm->Routine_1 = 4;
                *(USHORT*)&pEm->Routine_2 = 0;
                EF->Em_next = 0;
            }
    }
    Set_foot_se(pEm);
}

static VOID Em25_Mv_wall70(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register SHORT type;    // Set_poison Type (EM25_POISON_WORLD, move 1 when the target is within 3000, else move 0)
    register SHORT Dir;     // wall turn step toward the target (0 = within 0x40)
    switch (pEm->Routine_2)
    {
        case 0:
            pEm->Routine_2 = 1;
            pEm->Timer0 = 0x10;
            SET_MOVE(pEm, 1, 0, 3);

        case 1:
            Dir = Ck_wall_to_pl(pEm, 0x40);
            Em25_wall_rot(pEm, Dir);
            if (!Dir || !--pEm->Timer0)
            {
                pEm->Routine_2 = 2;
                SET_MOVE(pEm, 11, 0, 3);
                type = ((EF->Target_pl ? (pEm->L_spl & 0x3FFFFFFF) : pEm->L_pl) < 3000) ? (EM25_POISON_WORLD | ESP_TYPE(1, 1)) : (EM25_POISON_WORLD | ESP_TYPE(0, 1));

                Set_poison(pEm, type, Get_wallshot(pEm));
            }

            Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x400));
            break;

        case 2:
            if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x400)))
            {
                pEm->Routine_1 = 4;
                *(USHORT*)&pEm->Routine_2 = 0;
                EF->Em_next = 0;
            }
            break;

        case 3:
            if (Em25_mv08sp(pEm, Kan, Seq))
            {
                pEm->Routine_1 = 4;
                *(USHORT*)&pEm->Routine_2 = 0;
                EF->Em_next = 0;
            }
    }
    Em_seq_sound(pEm);
}

static SHORT Get_wallshot(ENEMY_WORK* pEm)
{
    register SHORT dir;    // Sc_dir, negated when Wall_pos is 0

    dir = EF->Sc_dir;
    if (!EF->Wall_pos)
    {
        dir = -dir;
    }

    return ((EF->Wall_pos << 10) + (dir - (dir >> 2))) & 0xFFF;
}

static VOID Em25_Move_wallset(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    move_wallset_tbl[pEm->Routine_1](pEm, Kan, Seq);
}

static VOID Em25_Mv_wall001(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Em25_wall_init(pEm, Kan, Seq);

    pEm->Routine_1 = 2;
    *(USHORT*)&pEm->Routine_2 = 0;
}

static VOID Em25_Mv_wall201(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x400));

    if (((EF->Target_pl ? (pEm->L_spl & 0x3FFFFFFF) : pEm->L_pl) < 7200) || Ck_near_wall(pEm, EF->pWall, EF->Wall_pos))
    {
        if ((EF->Target_pl ? (pEm->L_spl & 0x3FFFFFFF) : pEm->L_pl) < 3000)
        {
            pEm->Routine_1 = 7;
        }
        else
        {
            pEm->Routine_1 = 3;
        }

        *(USHORT*)&pEm->Routine_2 = 0;
    }
}

#include "EM25_S0.C"
