/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\EM21.C
 */

#define EM_SUB_TU_RND_ALT_DECL    // declaration variants the matching build needs (see the *_TU_* blocks in the headers)
#define EM_SUB_TU_CDIR_CK_ALT_DECL
#define EM_SUB_TU_GACHA_CH_ALT_DECL
#define SCA_TU_ALT_DECL
#include "EM21.H"
#include <LIBGS.H>
#include "EM_SUB.H"
#include "ESP.H"
#include "JOINT.H"
#include "MD_SUB.H"
#include "MAIN.H"
#include "OBA.H"
#include "PAD.H"
#include "ROOT_CK.H"
#include "SCA.H"
#include "SND.H"
#include "MATRIX.H"
#include "EM\EM_BE.H"
#include "EM\EM_ID.H"
#include "FLAG\FLAG_ROOM_EM.H"
#include "FLAG\FLAG_ROOM_PL.H"
#include "FLAG\FLAG_STOP.H"
#include "PL\PL_BE.H"
#include "SCE\SCE_OM.H"

#define EF ((EM21F*)EmFree(pEm))        // Free[] work area of the crow

// life values of Em23, Em2a and Em2b; none is read in this file
static USHORT Em23_life = 0x12C;         // Em23 life
static USHORT Em23_life_easy = 0x12C;    // Em23 life, easy

static USHORT Em2a_life[10] =    // Em2a life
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

static USHORT Em2a_life_easy[10] =    // Em2a life, easy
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

static USHORT Em2b_life = 0xFA;         // Em2b life
static USHORT Em2b_life_easy = 0xC8;    // Em2b life, easy

// second set of the same life values
static USHORT Em23_life_flg40 = 0xF0;         // Em23 life
static USHORT Em23_life_easy_flg40 = 0xF0;    // Em23 life, easy

static USHORT Em2a_life_flg40[10] =    // Em2a life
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

static USHORT Em2a_life_easy_flg40[10] =    // Em2a life, easy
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

static USHORT Em2b_life_flg40 = 0xFA;         // Em2b life
static USHORT Em2b_life_easy_flg40 = 0xC8;    // Em2b life, easy

// Routine_0 handlers
static CODE_PTR Em21_routine_0[8] =
{
    &Em21_Init,        // EM_R0_INIT //
    &Em21_Move,        // EM_R0_MOVE //
    &Em21_Damage,      // EM_R0_DAMAGE //
    &Em21_Damage,      // EM_R0_DIE //
    &Em21_Scenario,    // EM_R0_SCENARIO //
    0,                 // 5 //
    0,                 // 6 //
    &Em21_Dead         // EM_R0_DEAD //
};

// indoor branch checks, by Routine_1
static CODE_PTR Em21_indoor_br[15] =
{
    &Em21_br_wait_i,         // EM21_R1_WAIT //
    &Em21_br_go_wait_i,      // EM21_R1_GO_WAIT //
    &Em21_br_take_off_i,     // EM21_R1_TAKE_OFF //
    &Em21_br_glide_i,        // EM21_R1_GLIDE //
    &Em21_br_flight_i,       // EM21_R1_FLIGHT //
    &Em21_br_up_i,           // EM21_R1_UP //
    &Em21_br_down_i,         // EM21_R1_DOWN //
    &Em21_br_landing_i,      // EM21_R1_LANDING //
    &Em21_br_quick_turn_i,   // EM21_R1_QUICK_TURN //
    &Em21_br_jump_i,         // EM21_R1_JUMP //
    &Em21_br_fall_i,         // EM21_R1_FALL //
    &Em21_br_crash_f_i,      // EM21_R1_CRASH_DIVE //
    &Em21_br_crash_i,        // EM21_R1_CRASH //
    &Em21_br_peck_f_i,       // EM21_R1_PECK_DIVE //
    &Em21_br_peck_i          // EM21_R1_PECK //
};

// indoor moves, by Routine_1
static CODE_PTR Em21_indoor_mv[15] =
{
    &Em21_mv_wait_i,         // EM21_R1_WAIT //
    &Em21_mv_go_wait_i,      // EM21_R1_GO_WAIT //
    &Em21_mv_take_off_i,     // EM21_R1_TAKE_OFF //
    &Em21_mv_glide_i,        // EM21_R1_GLIDE //
    &Em21_mv_flight_i,       // EM21_R1_FLIGHT //
    &Em21_mv_up_i,           // EM21_R1_UP //
    &Em21_mv_down_i,         // EM21_R1_DOWN //
    &Em21_mv_landing_i,      // EM21_R1_LANDING //
    &Em21_mv_quick_turn_i,   // EM21_R1_QUICK_TURN //
    &Em21_mv_jump_i,         // EM21_R1_JUMP //
    &Em21_mv_fall_i,         // EM21_R1_FALL //
    &Em21_mv_crash_f_i,      // EM21_R1_CRASH_DIVE //
    &Em21_mv_crash_i,        // EM21_R1_CRASH //
    &Em21_mv_peck_f_i,       // EM21_R1_PECK_DIVE //
    &Em21_mv_peck_i          // EM21_R1_PECK //
};

// outdoor branch checks, by Routine_1 (same as indoor)
static CODE_PTR Em21_outdoor_br[15] =
{
    &Em21_br_wait_i,         // EM21_R1_WAIT //
    &Em21_br_go_wait_i,      // EM21_R1_GO_WAIT //
    &Em21_br_take_off_i,     // EM21_R1_TAKE_OFF //
    &Em21_br_glide_i,        // EM21_R1_GLIDE //
    &Em21_br_flight_i,       // EM21_R1_FLIGHT //
    &Em21_br_up_i,           // EM21_R1_UP //
    &Em21_br_down_i,         // EM21_R1_DOWN //
    &Em21_br_landing_i,      // EM21_R1_LANDING //
    &Em21_br_quick_turn_i,   // EM21_R1_QUICK_TURN //
    &Em21_br_jump_i,         // EM21_R1_JUMP //
    &Em21_br_fall_i,         // EM21_R1_FALL //
    &Em21_br_crash_f_i,      // EM21_R1_CRASH_DIVE //
    &Em21_br_crash_i,        // EM21_R1_CRASH //
    &Em21_br_peck_f_i,       // EM21_R1_PECK_DIVE //
    &Em21_br_peck_i          // EM21_R1_PECK //
};

// outdoor moves, by Routine_1 (same as indoor)
static CODE_PTR Em21_outdoor_mv[15] =
{
    &Em21_mv_wait_i,         // EM21_R1_WAIT //
    &Em21_mv_go_wait_i,      // EM21_R1_GO_WAIT //
    &Em21_mv_take_off_i,     // EM21_R1_TAKE_OFF //
    &Em21_mv_glide_i,        // EM21_R1_GLIDE //
    &Em21_mv_flight_i,       // EM21_R1_FLIGHT //
    &Em21_mv_up_i,           // EM21_R1_UP //
    &Em21_mv_down_i,         // EM21_R1_DOWN //
    &Em21_mv_landing_i,      // EM21_R1_LANDING //
    &Em21_mv_quick_turn_i,   // EM21_R1_QUICK_TURN //
    &Em21_mv_jump_i,         // EM21_R1_JUMP //
    &Em21_mv_fall_i,         // EM21_R1_FALL //
    &Em21_mv_crash_f_i,      // EM21_R1_CRASH_DIVE //
    &Em21_mv_crash_i,        // EM21_R1_CRASH //
    &Em21_mv_peck_f_i,       // EM21_R1_PECK_DIVE //
    &Em21_mv_peck_i          // EM21_R1_PECK //
};

// damage handlers, by Routine_1
static CODE_PTR Em21_dm[19] =
{
    &Em21_dm00,    // 0 //
    &Em21_dm00,    // 1 //
    &Em21_dm00,    // 2 //
    &Em21_dm00,    // 3 //
    &Em21_dm00,    // 4 //
    &Em21_dm01,    // 5 //
    &Em21_dm01,    // 6 //
    &Em21_dm03,    // 7 //
    &Em21_dm03,    // 8 //
    &Em21_dm01,    // 9 //
    &Em21_dm01,    // 10 //
    &Em21_dm01,    // 11 //
    &Em21_dm02,    // 12 //
    &Em21_dm00,    // 13 //
    &Em21_dm00,    // 14 //
    &Em21_dm00,    // 15 //
    &Em21_dm00,    // 16 //
    &Em21_dm01,    // 17 //
    &Em21_dm00     // 18 //
};

// scenario handlers, by Routine_1
static CODE_PTR Em21_sce_mv[3] =
{
    &Em21_sce_wait,     // EM21_SCE_WAIT //
    &Em21_sce_rush,     // EM21_SCE_RUSH //
    &Em21_sce_crash     // EM21_SCE_CRASH //
};

// dead-state handlers, by Routine_1
static CODE_PTR Em21_dead_mv[4] =
{
    &Em21_dead_normal,     // EM21_DEAD_NORMAL //
    &Em21_dead_bomb,       // EM21_DEAD_BOMB //
    &Em21_dead_bow,        // EM21_DEAD_BOW //
    &Em21_dead_instant     // EM21_DEAD_INSTANT //
};

// player-damage reactions, by the player's Routine_1
static CODE_PTR Pldamage_Em21_tbl[1] =
{
    &Em21_pldm00    // PL_R1_EMDM_0 //
};

VOID EM_MAIN(ENEMY_WORK* pEm)
{
    static LONG D0;    // unused; reserves static storage
    VECTOR Vec0;       // pEm position
    VECTOR Vec1;       // player position

    if (!StopFlag(STOP_EM))
    {
        if (pEm->Damage_cnt & DAMAGE_CNT_MASK)
        {
            pEm->Damage_cnt--;
        }

        Vec0.vx = pEm->Pos_x;
        Vec0.vy = pEm->Pos_y;
        Vec0.vz = pEm->Pos_z;
        Vec1.vx = G.Player.Pos_x;
        Vec1.vy = G.Player.Pos_y;
        Vec1.vz = G.Player.Pos_z;
        if (Sca_ck_line(&Vec0, &Vec1, SCA_PL | SCA_EM, SCA_LINE_XZ))
        {
            EF->Flg &= ~EM21_FLG_SIGHT_CLEAR;
        }
        else
        {
            EF->Flg |= EM21_FLG_SIGHT_CLEAR;
        }

        if (pEm->L_pl < 900)
        {
            pEm->Atd[0].Ofs_y = -350;
        }
        else
        {
            pEm->Atd[0].Ofs_y = 0;
        }

        Em21_routine_0[pEm->Routine_0](pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr);

        Em21_kage_set(pEm);

        Em21_lock_off_ck(pEm);

        Oba_ck_em(pEm);
        Sca_ck_em(pEm, SCA_EM);
    }
}

static VOID Em21_kage_set(ENEMY_WORK* pEm)
{
    register LONG D0;   // height above the ground, less 250

    if (pEm->Routine_0 != EM_R0_DEAD)
    {
        D0 = pEm->Ground - pEm->Pos_y - 250;

        if (D0 > 0)
        {
            D0 = 0x57E40 / ((D0 + 0x708) >> 1);
            pEm->pKage_work[1] = D0 | (D0 << 16);
        }
        else
        {
            pEm->pKage_work[1] = 0x1900190;
        }
    }
}

static VOID Em21_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;   // part 2, whose neck angles are preset

    *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM21_R1_WAIT, RNO_INIT);

    pEm->Damage_flg = 0;
    pEm->Sce_flg = SCE_FLG_CLEAR;
    pEm->Down_cnt = 0;
    pEm->Spd_x = 0;
    pEm->Spd_y = 0;
    pEm->Spd_z = 0;
    pEm->Life = 10;

    EmFree(pEm)[0] = 0;
    EmFree(pEm)[1] = 0;
    EmFree(pEm)[2] = 0;
    EmFree(pEm)[3] = 0;
    EmFree(pEm)[4] = 0;
    EmFree(pEm)[5] = 0;
    EmFree(pEm)[6] = 0;
    EmFree(pEm)[7] = 0;
    pEm->Sce_free0 = 0;
    pEm->Sce_free1 = 0;
    pEm->Sce_free2 = 0;
    pEm->Sce_free3 = 0;
    SetMove(pEm, 0, 0, 0);

    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);

    pP_ptr = pEm->pSin_parts_ptr + 2;
    pEm->Neck_flg = 0;
    pEm->Neck_no = 8;
    PartsNeck(pP_ptr)->N_rot_y = 0;
    PartsNeck(pP_ptr)->N_rot_z = 0;
    PartsNeck(pP_ptr)->Add_dir_y = 0x60;
    PartsNeck(pP_ptr)->Add_dir_z = 0x60;
    PartsNeck(pP_ptr)->L_rot_y = ANGLE_45;
    PartsNeck(pP_ptr)->L_rot_z = 0x138;

    pEm->nOba = 1;
    pEm->Atd[0].Ofs_x = 0;
    pEm->Atd[0].Ofs_y = -350;
    pEm->Atd[0].Ofs_z = 0;
    pEm->Atd[0].At_h = 0x212;
    Em21_atd_set(pEm, 350);

    pEm->Eff_at_r = 300;

    pEm->Ground = Sca_get_ground(&pEm->Pos_x, 250, SCA_EM, SCA_GROUND_OM);

    Kage_work_set(&pEm->pKage_work, 0, 0xC800C8, 0, &pEm->Pos_x);

    pEm->Be_flg |= EM_BE_HIT_PART1;

    if (pEm->Type & EM_TYPE_SCE_FLG)
    {
        pEm->Routine_0 = EM_R0_SCENARIO;
        pEm->Type &= ~EM_TYPE_SCE_FLG;
        EF->Flg |= EM21_FLG_TIMED_WAKE;
        pEm->Routine_1 = pEm->Type & EM_TYPE_RTN_MASK;
        Em21_routine_0[pEm->Routine_0](pEm, Kan, Seq);
    }

    if (pEm->Type & TYPE_CROW_GLIDE)
    {
        pEm->Be_flg |= SC_AT;
        pEm->Damage_cnt = DAMAGE_CNT_HOLD;
    }

    G.pPldamage_Em[0x21 - 0x10] = PLDAMEGE_EM;
}

static VOID Em21_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register ULONG Flg;   // 1 when wandering toward Idly_flg this frame

    Flg = 0;
    if (EF->Idly_cnt == 0)
    {
        if (!(Rnd() & 0x1F))
        {
            EF->Idly_cnt = Rnd() & 0x7F;
            EF->Idly_flg = Rnd_area();
        }
    }
    if (G.Player.Life < 0)
    {
        if (*(SCHAR*)&EF->Pl_dead_cnt)
        {
            if (EF->Idly_cnt)
            {
                Flg = 1;
            }
            EF->Pl_dead_cnt--;
        }
    }
    else
    {
        if (!(EF->Flg & EM21_FLG_GROUP_HOLD))
        {
            if (EF->Idly_cnt)
            {
                Flg = 1;
            }
        }
    }

    if (Flg)
    {
        Root_ck(pEm, &G.Player.Pos_x, EF->Idly_flg, 1);
        if (EF->Idly_cnt-- <= 0)    // never true: Flg implies Idly_cnt != 0
        {
            EF->Idly_flg = 0;
        }
    }
    else
    {
        Root_ck(pEm, &G.Player.Pos_x, 0, 0);
    }

    if (pEm->Type & TYPE_CROW_OUTDOOR)
    {
        Em21_outdoor_br[pEm->Routine_1](pEm);
        Em21_outdoor_mv[pEm->Routine_1](pEm, Kan, Seq);
    }
    else
    {
        Em21_indoor_br[pEm->Routine_1](pEm);
        Em21_indoor_mv[pEm->Routine_1](pEm, Kan, Seq);
    }
}

static VOID Em21_br_wait_i(ENEMY_WORK* pEm)
{
    register LONG D0;
    D0 = 0;

    if (G.Player.Life < 0 && (SCHAR)EF->Pl_dead_cnt <= 0 && pEm->L_pl < 1800)
    {
        return;
    }

    if (pEm->L_pl <= 1800)
    {
        D0 = 1;
    }

    if ((G.Room_player_flg & ROOM_PF_LOUD_STEP) && pEm->L_pl <= 5400)
    {
        D0 = 1;
    }

    if (G.Room_player_flg & ROOM_PF_STATE_A)
    {
        D0 = 1;
    }

    if (EF->Flg & EM21_FLG_TIMED_WAKE)
    {
        if ((USHORT)pEm->Timer0-- <= 0)
        {
            D0 = 1;
        }
    }

    if (D0)
    {
        Em21_r1_set(pEm, EM21_R1_GO_WAIT);
    }
}

static VOID Em21_mv_wait_i(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        EF->Cnt = Rnd() % 100;
        pEm->Routine_2 = EM21_WAIT_PAUSE;
        break;
    case EM21_WAIT_MOT0:
        SetMove(pEm, 0, Rnd() % 5, 7);
        EF->Cnt = 5;
        pEm->Routine_2 = EM21_WAIT_PLAY_CAW;
        break;
    case EM21_WAIT_MOT1:
        SetMove(pEm, 1, 0, 7);
        pEm->Routine_2 = EM21_WAIT_PLAY;
        break;
    case EM21_WAIT_MOT1_REV:
        SetMove(pEm, 1, 0, 7);
        pEm->Routine_2 = EM21_WAIT_PLAY_REV;
        break;
    case EM21_WAIT_MOT1_HOLD:
        SetMove(pEm, 1, 0, 7);
        pEm->Routine_2 = EM21_WAIT_PLAY_HOLD;
        break;
    case EM21_WAIT_MOT2:
        SetMove(pEm, 2, Rnd() % 7, 7);
        pEm->Routine_2 = EM21_WAIT_PLAY;
        break;
    case EM21_WAIT_HOP:
        SetMove(pEm, 10, 0, 7);
        EF->Cnt = Rnd() % 5 + 15;
        EF->Tmp_0 = pEm->Pos_x;
        EF->Tmp_1 = pEm->Pos_z;
        pEm->Routine_2 = EM21_WAIT_HOP_REV;
        break;

    case EM21_WAIT_PAUSE:
        if (EF->Cnt == 0)
        {
            EF->Tmp = Rnd() % 7;
            if (EF->Tmp == EM21_WAIT_HOP)
            {
                if (Rnd() & 0xF)
                {
                    pEm->Routine_2 = RNO_INIT;
                }
                else
                {
                    pEm->Routine_2 = EM21_WAIT_HOP;
                }
            }
            else
            {
                pEm->Routine_2 = EF->Tmp;
            }
        }
        EF->Cnt--;
        break;

    case EM21_WAIT_PLAY_REV:
        if (JointMove(pEm, Kan, Seq, JOINT_REV, 0x200))
        {
            pEm->Routine_2 = RNO_INIT;
        }
        break;

    case EM21_WAIT_PLAY_CAW:
        if (EF->Cnt-- <= 0)
        {
            if (!(EF->Flg & EM21_FLG_SCE_MUTE) && (Rnd() & 1))
            {
                Snd_se_enem(6, pEm);
            }
        }
    case EM21_WAIT_PLAY:
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200))
        {
            pEm->Routine_2 = RNO_INIT;
        }
        break;

    case EM21_WAIT_PLAY_HOLD:
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200))
        {
            pEm->Routine_2 = EM21_WAIT_HOLD_REV;
            EF->Cnt = Rnd() % 100;
        }
        break;
    case EM21_WAIT_HOLD_REV:
        if (EF->Cnt == 0)
        {
            pEm->Routine_2 = EM21_WAIT_MOT1_REV;
        }
        EF->Cnt--;
        break;
    case EM21_WAIT_HOP_REV:
        JointMove(pEm, Kan, Seq, JOINT_REV, 0x200);
        Em21_foot_set(pEm);
        if (pEm->Move_cnt == EF->Cnt)
        {
            SetMove(pEm, 10, 0x27 - pEm->Move_cnt, 7);
            pEm->Routine_2 = EM21_WAIT_HOP_FWD;
        }
        break;
    case EM21_WAIT_HOP_FWD:
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200))
        {
            pEm->Routine_2 = RNO_INIT;
            pEm->Pos_x = EF->Tmp_0;
            pEm->Pos_z = EF->Tmp_1;
        }
        else
        {
            Em21_foot_set(pEm);
        }
    }
}

static VOID Em21_br_go_wait_i(ENEMY_WORK* pEm)
{
}

static VOID Em21_mv_go_wait_i(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        EF->Cnt = Rnd() & 7;
    case EM21_GO_WAIT_LOOP:
        if (EF->Cnt-- <= 0)
        {
            if (pEm->Type & TYPE_CROW_GLIDE)
            {
                Em21_r1_set(pEm, EM21_R1_GLIDE);
            }
            else
            {
                Em21_r1_set(pEm, EM21_R1_TAKE_OFF);
            }
        }
    }
}

static VOID Em21_br_take_off_i(ENEMY_WORK* pEm)
{
}

static VOID Em21_mv_take_off_i(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    SVECTOR Svec;   // unused; reserves stack space
    register LONG D0;
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        D0 = Rnd() & 7;
        if (Rnd() & 1)
        {
            Snd_se_enem(1, pEm);
        }
        if (!(Rnd() & 7))
        {
            Em_21_feather_call(pEm, 1);
        }

        SetMove(pEm, 7, D0, 7);
        EF->Sca_cnt = 0;
        pEm->Spd_x = (Rnd() & 0x1F) + 100;
        pEm->Spd_y = -10;
        EF->Flg |= EM21_FLG_TIMED_WAKE;
        EF->Cnt = 9 - D0;
        EF->Tmp = EM21_TAKE_OFF_RISE1;
        pEm->Routine_2 = EM21_TAKE_OFF_MOVE;
        goto move;
    case EM21_TAKE_OFF_RISE1:
        pEm->Spd_y = -80;
        EF->Cnt = 6;
        EF->Tmp = EM21_TAKE_OFF_RISE2;
        pEm->Routine_2 = EM21_TAKE_OFF_MOVE;
        goto move;
    case EM21_TAKE_OFF_RISE2:
        if (Rnd() & 1)
        {
            Snd_se_enem(1, pEm);
        }
        pEm->Spd_y = -60;
        EF->Cnt = 4;
        EF->Tmp = EM21_TAKE_OFF_RISE3;
        pEm->Routine_2 = EM21_TAKE_OFF_MOVE;
        goto move;
    case EM21_TAKE_OFF_RISE3:
        pEm->Spd_y = -100;
        EF->Cnt = 9;
        EF->Tmp = EM21_TAKE_OFF_RISE4;
        pEm->Routine_2 = EM21_TAKE_OFF_MOVE;
        goto move;
    case EM21_TAKE_OFF_RISE4:
        if (!(Rnd() & 7))
        {
            Em_21_feather_call(pEm, 1);
        }

        pEm->Spd_y = -80;
        EF->Cnt = 0xFF;
        pEm->Routine_2 = EM21_TAKE_OFF_MOVE;

    case EM21_TAKE_OFF_MOVE:
move:
        EF->Cnt--;
        if (EF->Cnt == 0)
        {
            pEm->Routine_2 = EF->Tmp;
        }
        if (Rnd() & 1)
        {
            Goto00(pEm, -pEm->Pos_x + G.Player.Pos_x, -pEm->Pos_z + G.Player.Pos_z, 0x20);
        }
        else
        {
            Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x20);
        }
        Add_speedXYZ(pEm, 0, 0);
        if (pEm->Spd_x < 300)
        {
            pEm->Spd_x++;
        }
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200))
        {
            Em21_r1_set(pEm, EM21_R1_FLIGHT);
        }
    }
}

static VOID Em21_br_glide_i(ENEMY_WORK* pEm)
{
}

static VOID Em21_mv_glide_i(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register LONG D0;

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        pEm->Type &= ~TYPE_CROW_GLIDE;
        if (Rnd() & 1)
        {
            Snd_se_enem(1, pEm);
        }

        D0 = Rnd() & 7;
        SetMove(pEm, 6, D0, 7);
        EF->Sca_cnt = 0;
        pEm->Spd_x = (Rnd() & 7) + 60;
        pEm->Spd_y = 0;
        EF->Flg |= EM21_FLG_TIMED_WAKE;
        EF->Cnt = 12;
        EF->Cnt2 = 0;
        EF->Tmp = EM21_GLIDE_DIVE_SETUP;
        pEm->Routine_2 = EM21_GLIDE_MOVE;
        goto move;
    case EM21_GLIDE_DIVE_SETUP:
        pEm->Be_flg &= ~SC_AT;
        pEm->Damage_cnt &= ~DAMAGE_CNT_HOLD;
        pEm->Spd_x = (Rnd() & 7) + 80;
        pEm->Spd_y = 80;
        EF->Cnt = 0xFF;
        EF->Cnt2 = 0x20;
        pEm->Routine_2 = EM21_GLIDE_MOVE;

    case EM21_GLIDE_MOVE:
move:
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, EF->Cnt2);
        Add_speedXYZ(pEm, 0, 0);
        if (pEm->Spd_x < 300)
        {
            pEm->Spd_x++;
        }
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200))
        {
            pEm->Routine_2 = EM21_GLIDE_END;
        }
        if (EF->Cnt-- <= 0)
        {
            pEm->Routine_2 = EF->Tmp;
        }
        break;
    case EM21_GLIDE_END:
        Em21_r1_set(pEm, EM21_R1_FLIGHT);
    }
}

static VOID Em21_br_flight_i(ENEMY_WORK* pEm)
{
    if (pEm->L_pl > 7200)
    {
        if (Rnd() & 1)
        {
            Em21_r1_set(pEm, EM21_R1_LANDING);
        }
        else
        {
            Em21_r1_set(pEm, EM21_R1_QUICK_TURN);
        }
    }

    if (!(Rnd() & 0xF))
    {
        pEm->Timer0 = Rnd() & 0x3F;
        if (G.Player.Ground - 3600 < pEm->Pos_y)
        {
            Em21_r1_set(pEm, EM21_R1_UP);
        }
        else
        {
            Em21_r1_set(pEm, EM21_R1_DOWN);
        }
    }

    Em21_sca_avoid_ck(pEm);
    if (G.Player.Life < 0 && (SCHAR)EF->Pl_dead_cnt <= 0)
    {
        Em21_pl_dead_ck(pEm);
    }
    else
    {
        Em21_attack_ck(pEm);
        Em21_run_away_ck(pEm);
    }
}

static VOID Em21_mv_flight_i(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    SVECTOR Svec;   // unused; reserves stack space

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        if (Rnd() & 1)
        {
            SetMove(pEm, 3, 0, 7);
            EF->Tmp = 2;
        }
        else
        {
            SetMove(pEm, 4, 0, 7);
            if (!(Rnd() & 7))
            {
                Em_21_feather_call(pEm, 1);
            }

            EF->Tmp = 3;
        }
        EF->Cnt = Rnd() & 0x1F;
        pEm->Spd_y = 0;
        pEm->Routine_2 = EM21_FLIGHT_FLAP;
    case EM21_FLIGHT_FLAP:
        Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x20);
        Add_speedXYZ(pEm, 0, 0);
        if (pEm->Spd_x < 300)
        {
            pEm->Spd_x += EF->Tmp;
        }
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
        if (EF->Cnt-- <= 0)
        {
            pEm->Routine_2 = RNO_INIT;
        }
    }
}

static VOID Em21_br_up_i(ENEMY_WORK* pEm)
{
    if (pEm->Pos_y < G.Player.Ground - 4800)
    {
        Em21_r1_set(pEm, EM21_R1_FLIGHT);
    }

    if ((USHORT)pEm->Timer0-- <= 0)
    {
        Em21_r1_set(pEm, EM21_R1_FLIGHT);
    }

    Em21_sca_avoid_ck(pEm);
    if (G.Player.Life < 0 && (SCHAR)EF->Pl_dead_cnt <= 0)
    {
        Em21_pl_dead_ck(pEm);
    }
    else
    {
        Em21_attack_ck(pEm);
        Em21_run_away_ck(pEm);
    }
}

static VOID Em21_mv_up_i(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        EF->Cnt = 0;
        SetMove(pEm, 4, 0, 7);
        pEm->Spd_y = -40;
        pEm->Routine_2 = EM21_UP_CLIMB;
    case EM21_UP_CLIMB:
        if (EF->Cnt-- <= 0)
        {
            EF->Cnt = 9;
        }

        Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x20);
        Add_speedXYZ(pEm, 0, 0);
        if (pEm->Spd_x < 300)
        {
            pEm->Spd_x += 2;
        }
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
    }
}

static VOID Em21_br_down_i(ENEMY_WORK* pEm)
{
    if (G.Player.Ground - 1800 < pEm->Pos_y)
    {
        Em21_r1_set(pEm, EM21_R1_FLIGHT);
    }

    if ((USHORT)pEm->Timer0-- <= 0)
    {
        Em21_r1_set(pEm, EM21_R1_FLIGHT);
    }

    Em21_sca_avoid_ck(pEm);
    if (G.Player.Life < 0 && (SCHAR)EF->Pl_dead_cnt <= 0)
    {
        Em21_pl_dead_ck(pEm);
    }
    else
    {
        Em21_attack_ck(pEm);
        Em21_run_away_ck(pEm);
    }
}

static VOID Em21_mv_down_i(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        EF->Cnt = 0;
        SetMove(pEm, 3, 0, 7);
        pEm->Spd_y = 40;
        pEm->Routine_2 = EM21_DOWN_DESCEND;
    case EM21_DOWN_DESCEND:
        if (EF->Cnt-- <= 0)
        {
            EF->Cnt = 15;
        }

        Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x20);
        Add_speedXYZ(pEm, 0, 0);
        if (pEm->Spd_x < 300)
        {
            pEm->Spd_x++;
        }
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
    }
}

static VOID Em21_br_landing_i(ENEMY_WORK* pEm)
{
}

static VOID Em21_mv_landing_i(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register LONG D0;
    SVECTOR Svec;   // pEm position, never read

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, 3, 0, 7);
        EF->Sca_cnt = 0;
        EF->Cnt = 0;
        pEm->Spd_x = 50;
        pEm->Spd_y = 120;
        pEm->Routine_2 = EM21_LANDING_APPROACH;
    case EM21_LANDING_APPROACH:
        if (EF->Cnt-- <= 0)
        {
            if (Rnd() & 1)
            {
                Snd_se_enem(1, pEm);
            }
            EF->Cnt = 15;
        }
        Svec.vx = pEm->Pos_x;
        Svec.vy = pEm->Pos_y;
        Svec.vz = pEm->Pos_z;
        Add_speedXYZ(pEm, 0, 0);
        D0 = pEm->Ground - 250;
        if (pEm->Pos_y - D0 > -300)
        {
            pEm->Routine_2 = EM21_LANDING_TOUCH;
        }

        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
        break;
    case EM21_LANDING_TOUCH:
        SetMove(pEm, 10, 0, 7);
        if (Rnd() & 1)
        {
            Snd_se_enem(1, pEm);
        }
        pEm->Spd_x = 50;
        pEm->Spd_y = 15;
        EF->Cnt = 15;
        EF->Tmp = EM21_LANDING_STEP2;
        pEm->Routine_2 = EM21_LANDING_MOVE;
        goto move;
    case EM21_LANDING_STEP2:
        if (Rnd() & 1)
        {
            Snd_se_enem(1, pEm);
        }
        EF->Cnt = 5;
        EF->Tmp = EM21_LANDING_STEP3;
        pEm->Routine_2 = EM21_LANDING_MOVE;
        goto move;
    case EM21_LANDING_STEP3:
        pEm->Spd_x = 10;
        pEm->Spd_y = 0;
        pEm->Pos_y = pEm->Ground - 250;
        EF->Cnt = 0xFF;
        pEm->Routine_2 = EM21_LANDING_MOVE;

    case EM21_LANDING_MOVE:
move:
        EF->Cnt--;
        if (EF->Cnt == 0)
        {
            pEm->Routine_2 = EF->Tmp;
        }
        Svec.vx = pEm->Pos_x;
        Svec.vy = pEm->Pos_y;
        Svec.vz = pEm->Pos_z;
        Add_speedXYZ(pEm, 0, 0);
        D0 = pEm->Ground - 250;
        if (D0 < pEm->Pos_y)
        {
            pEm->Pos_y = D0;
        }
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200))
        {
            pEm->Spd_x = 10;
            pEm->Routine_2 = EM21_LANDING_TURN;
            SetMove(pEm, 8, 0, 7);
        }
        break;
    case EM21_LANDING_TURN:
        Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x60);
        Add_speedXYZ(pEm, 0, 0);
        pEm->Pos_y = pEm->Ground - 250;
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200))
        {
            if (G.Player.Life < 0 && (SCHAR)EF->Pl_dead_cnt <= 0)
            {
                Em21_r1_set(pEm, EM21_R1_WAIT);
            }
            else
            {
                pEm->Timer0 = Rnd() << 1;
                Em21_r1_set(pEm, EM21_R1_TAKE_OFF);
            }
        }
    }
}

static VOID Em21_br_quick_turn_i(ENEMY_WORK* pEm)
{
    Em21_run_away_ck(pEm);
}

static VOID Em21_mv_quick_turn_i(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    SVECTOR Svec;   // unused; reserves stack space

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        if (!(Rnd() & 7))
        {
            Em_21_feather_call(pEm, 1);
        }

        SetMove(pEm, 4, 0, 7);
        EF->Cnt = Rnd() & 0x3F;
        EF->Cnt2 = 0;
        EF->Sca_cnt = 0;
        pEm->Spd_y = 0;
        pEm->Routine_2 = EM21_QUICK_TURN_LOOP;
    case EM21_QUICK_TURN_LOOP:
        if (EF->Cnt2-- <= 0)
        {
            EF->Cnt2 = 14;
        }

        Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x60);
        pEm->Cdir_y += (SCHAR)EF->Tmp;
        Add_speedXYZ(pEm, 0, 0);

        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
        if (!Goto00_ck(pEm, pEm->Dest_x, pEm->Dest_z, 0x60) || EF->Cnt-- <= 0)
        {
            Em21_r1_set(pEm, EM21_R1_FLIGHT);
        }
    }
}

static VOID Em21_br_jump_i(ENEMY_WORK* pEm)
{
}

static VOID Em21_mv_jump_i(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, 8, 0, 7);
        pEm->Routine_2 = EM21_JUMP_PLAY;
    case EM21_JUMP_PLAY:
        Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x60);
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200))
        {
            pEm->Timer0 = Rnd() & 0xF;
            Em21_r1_set(pEm, EM21_R1_WAIT);
        }
    }
}

static VOID Em21_br_fall_i(ENEMY_WORK* pEm)
{
}

static VOID Em21_mv_fall_i(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    SVECTOR Svec;   // pEm position, never read
    register LONG D0;
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        Snd_se_enem(3, pEm);
        SetMove(pEm, 9, 0, 7);
        pEm->Spd_y = 0;
        pEm->Spd_x = 0;
        EF->Tmp_0 = 0;
        EF->Sca_cnt = 0;
        pEm->Routine_2 = EM21_FALL_ANIM;
    case EM21_FALL_ANIM:
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200))
        {
            pEm->Routine_2 = EM21_FALL_DROP;
        }
    case EM21_FALL_DROP:
        EF->Tmp_0 += 20;
        pEm->Pos_y += EF->Tmp_0;

        Svec.vx = pEm->Pos_x;
        Svec.vy = pEm->Pos_y;
        Svec.vz = pEm->Pos_z;
        D0 = pEm->Ground - 250;
        if (D0 < pEm->Pos_y)
        {
            Snd_se_enem(5, pEm);
            pEm->Pos_y = D0;
            SetMove(pEm, 11, 0, 7);
            EF->Cnt = Rnd() & 0xF;
            pEm->Cdir_z = 0;
            pEm->Routine_2 = EM21_FALL_LIE;
        }
        break;
    case EM21_FALL_LIE:
        if (EF->Cnt-- <= 0)
        {
            pEm->Routine_2 = EM21_FALL_GET_UP;
        }
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
        pEm->Move_cnt--;
        break;
    case EM21_FALL_GET_UP:
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200))
        {
            Em21_r0_set(pEm, EM_R0_MOVE, EM21_R1_JUMP);
        }
    }
}

static VOID Em21_br_crash_f_i(ENEMY_WORK* pEm)
{
    if (Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x60) || !(EF->Flg & EM21_FLG_SIGHT_CLEAR))
    {
        Em21_r1_set(pEm, EM21_R1_FLIGHT);
    }

    Em21_run_away_ck(pEm);
}

static VOID Em21_mv_crash_f_i(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register LONG D0;

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, 4, 0, 7);
        EF->Tmp_0 = G.Player.Ground - 2700;
        D0 = EF->Tmp_0 - pEm->Pos_y;
        if (D0 < 0)
        {
            EF->Tmp = 0;
        }
        else
        {
            EF->Tmp = 1;
        }

        pEm->Spd_y = 0;
        EF->Cnt = 0;
        pEm->Routine_2 = EM21_CRASH_DIVE_FLY;
    case EM21_CRASH_DIVE_FLY:
        if (EF->Cnt-- <= 0)
        {
            Snd_se_enem(1, pEm);
            EF->Cnt2 = 14;
        }
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x60);
        if (pEm->Spd_x < 300)
        {
            pEm->Spd_x += 5;
        }
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);

        if (EF->Tmp == 0)
        {
            if (EF->Tmp_0 < pEm->Pos_y)
            {
                pEm->Pos_y -= 40;
            }
        }
        else if (pEm->Pos_y < EF->Tmp_0)
        {
            pEm->Pos_y += 40;
        }

        if (pEm->At_em_no == 0)
        {
            D0 = EF->Tmp_0 - pEm->Pos_y;
            if (D0 > -360 && D0 < 360)
            {
                if (pEm->Spd_x > 230)
                {
                    Em21_r1_set(pEm, EM21_R1_CRASH);
                }
                else
                {
                    EF->Idly_cnt = Rnd() & 0x7F;
                    EF->Idly_flg = Rnd_area();
                    Em21_r1_set(pEm, EM21_R1_QUICK_TURN);
                }
            }
        }
        else
        {
            Add_speedXYZ(pEm, 0, 0);
        }
    }
}

static VOID Em21_br_crash_i(ENEMY_WORK* pEm)
{
    Em21_run_away_ck(pEm);
}

static VOID Em21_mv_crash_i(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    SVECTOR Svec;   // pEm position, never read
    register LONG D0;
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        if (Cdir_ck(pEm, (ENEMY_WORK*)&G.Player))
        {
            Em21_r0_set((ENEMY_WORK*)&G.Player, PL_R0_DAMAGE, PL_R1_DM_FLINCH_1);
        }
        else
        {
            Em21_r0_set((ENEMY_WORK*)&G.Player, PL_R0_DAMAGE, PL_R1_DM_FLINCH_0);
        }
        Pad_vib_set0(4, 0);
        Pad_vib_set1(10, 150, 0);
        Snd_se_enem(4, pEm);
        SetMove(pEm, 9, 0, 7);
        pEm->Spd_y = 0;
        pEm->Spd_x = 0;
        EF->Obj_cnt = 0;
        EF->Tmp_0 = 0;
        pEm->Routine_2 = EM21_CRASH_ANIM;
    case EM21_CRASH_ANIM:
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200))
        {
            pEm->Routine_2 = EM21_CRASH_DROP;
        }

    case EM21_CRASH_DROP:
        EF->Tmp_0 += 20;
        pEm->Pos_y += EF->Tmp_0;

        Svec.vx = pEm->Pos_x;
        Svec.vy = pEm->Pos_y;
        Svec.vz = pEm->Pos_z;
        D0 = pEm->Ground - 250;
        if (D0 < pEm->Pos_y)
        {
            Snd_se_enem(5, pEm);
            pEm->Pos_y = D0;
            SetMove(pEm, 11, 0, 7);
            EF->Cnt = Rnd() & 0xF;
            pEm->Routine_2 = EM21_CRASH_LIE;
        }
        break;
    case EM21_CRASH_LIE:
        if (EF->Cnt-- <= 0)
        {
            pEm->Routine_2 = EM21_CRASH_GET_UP;
        }
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
        pEm->Move_cnt--;
        break;
    case EM21_CRASH_GET_UP:
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200))
        {
            if (!Goto00_ck(pEm, pEm->Dest_x, pEm->Dest_z, ANGLE_90))
            {
                Em21_r1_set(pEm, EM21_R1_JUMP);
            }
            else
            {
                pEm->Timer0 = Rnd() & 0xF;
                Em21_r1_set(pEm, EM21_R1_WAIT);
            }
        }
    }
}

static VOID Em21_br_peck_f_i(ENEMY_WORK* pEm)
{
    if (Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0xC0) || !(EF->Flg & EM21_FLG_SIGHT_CLEAR))
    {
        Em21_atd_set(pEm, 350);
        Em21_r1_set(pEm, EM21_R1_FLIGHT);
    }
    Em21_run_away_ck(pEm);
}

static VOID Em21_mv_peck_f_i(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register LONG D0;   // height error to the peck altitude Tmp_0
    register LONG D1;   // same, before the 60-unit step

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, 4, 0, 7);
#ifdef DISC2
        EF->Tmp_0 = G.Player.Ground - 2700;
#else
        EF->Tmp_0 = G.Player.Ground - 2880;
#endif
        D0 = EF->Tmp_0 - pEm->Pos_y;
        if (D0 < 0)
        {
            EF->Tmp = 0;
        }
        else
        {
            EF->Tmp = 1;
        }

        pEm->Spd_x = 0;
        pEm->Spd_y = 0;
        pEm->Spd_z = 0;
        pEm->Cdir_x = 0;
        pEm->Cdir_z = 0;
        EF->Cnt = 0;
        pEm->Routine_2 = EM21_PECK_DIVE_FLY;
    case EM21_PECK_DIVE_FLY:
        if (EF->Cnt-- <= 0)
        {
            Snd_se_enem(1, pEm);
            EF->Cnt2 = 14;
        }
        if (EF->Flg & EM21_FLG_GRABBED_PLAYER)
        {
            Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x60);
            if (pEm->Spd_x < 300)
            {
                pEm->Spd_x += 4;
            }
        }
        else
        {
            Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x180);
            if (pEm->Spd_x < 300)
            {
                pEm->Spd_x += 12;
            }
        }
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);

        D1 = EF->Tmp_0 - pEm->Pos_y;
        if (D1 < -60 || D1 > 60)
        {
            if (D1 < -60)
            {
                pEm->Pos_y -= 60;
            }
            else if (D1 > 60)
            {
                pEm->Pos_y += 60;
            }
        }

        if (pEm->L_pl < 900)
        {
            Em21_atd_set(pEm, 100);
        }

        if (pEm->L_pl < 650)
        {
            D0 = EF->Tmp_0 - pEm->Pos_y;
            if (D0 > -100 && D0 < 100)
            {
                Em21_r1_set(pEm, EM21_R1_PECK);
            }
        }
        else
        {
            Add_speedXYZ(pEm, 0, 0);
        }
    }
}

static VOID Em21_br_peck_i(ENEMY_WORK* pEm)
{
    Em21_run_away_ck(pEm);
}

static VOID Em21_mv_peck_i(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register LONG D0;
    SVECTOR Svec;   // effect position

    if (G.Player.Life <= 0)
    {
        EF->Tmp = 0;
    }
    else
    {
        EF->Tmp = 1;
    }

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        if (G.Player.Life < 0)
        {
            goto end;
        }
        pEm->Spd_x = 0;
        pEm->Spd_y = 0;
        pEm->Spd_z = 0;
        pEm->Cdir_x = 0;
        pEm->Cdir_z = 0;
        if (EF->Flg & EM21_FLG_GRABBED_PLAYER)
        {
            Em21_set_flg_all(EM21_FLG_NOTIFIED);
            Em21_set_flg_all(EM21_FLG_GROUP_HOLD);

            Em21_r0_set((ENEMY_WORK*)&G.Player, PL_R0_EM_DAMAGE, PL_R1_EMDM_0);
            G.Player.pEnemy_ptr = (ULONG*)pEm;
            G.Player.pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
            G.Player.pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
        }

        pEm->Pos_y = EF->Tmp_0;
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, ANGLE_180);
        SetMove(pEm, 5, 0, 7);
        EF->Cnt = 100;
        EF->Cnt2 = 0;
        pEm->Spd_x = 300;
        pEm->Routine_2 = EM21_PECK_BITE;

    case EM21_PECK_BITE:
        if (EF->Flg & EM21_FLG_GRABBED_PLAYER)
        {
            Pad_vib_set0(6, 0);
            Pad_vib_set1(4, 150, 1);
            Svec.vx = pEm->Pos_x;
            Svec.vy = pEm->Pos_y + 500;
            Svec.vz = pEm->Pos_z;
            EspCall(0x00, 1, 0, ONE, pEm->Cdir_y, &GsIDMATRIX, &Svec);
            if (!(Rnd() & 3))
            {
                Em_21_feather_call(pEm, 1);
            }

            Snd_se_enem(2, pEm);
            D0 = Pl_life_down(5, EF->Tmp);
            if (D0 == 1)
            {
                goto end;
            }
            if (D0 == 2)
            {
                Em21_set_flg_all(EM21_FLG_PLAYER_KILLED);
                goto end;
            }
        }
        else
        {
            if (!(Rnd() & 7))
            {
                Em_21_feather_call(pEm, 1);
            }
        }
        EF->Cnt3 = 4;
        pEm->Routine_2 = EM21_PECK_HOLD;
    case EM21_PECK_HOLD:
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
        EF->Cnt -= Gacha_ch() * 3 + 1;
        if ((SCHAR)EF->Cnt < 0)
        {
            goto end;
        }
        if (EF->Cnt3-- <= 0)
        {
            EF->Tmp_0 = 150;
            EF->Cnt3 = EF->Cnt2 = (Rnd() & 7) + 2;
            pEm->Routine_2 = EM21_PECK_LIFT;
        }
        break;
    case EM21_PECK_LIFT:
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
        EF->Cnt -= Gacha_ch() * 3 + 1;
        if ((SCHAR)EF->Cnt < 0)
        {
            goto end;
        }
        pEm->Pos_y -= EF->Tmp_0;
        EF->Tmp_0 -= 15;
        if (EF->Cnt2-- <= 0)
        {
            pEm->Routine_2 = EM21_PECK_DROP;
        }
        break;
    case EM21_PECK_DROP:
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
        EF->Cnt -= Gacha_ch() * 3 + 1;
        if ((SCHAR)EF->Cnt < 0)
        {
            goto end;
        }
        EF->Tmp_0 += 15;
        pEm->Pos_y += EF->Tmp_0;
        if (EF->Cnt3-- <= 0)
        {
            SetMove(pEm, 5, 0, 7);
            pEm->Routine_2 = EM21_PECK_BITE;
            EF->Cnt2 = 7;
        }
        break;
    case EM21_PECK_END:
end:
        EF->Idly_cnt = Rnd() & 0x7F;
        EF->Idly_flg = Rnd_area();
        Em21_r1_set(pEm, EM21_R1_FLIGHT);
        if (EF->Flg & EM21_FLG_GRABBED_PLAYER)
        {
            Em21_atd_set(pEm, 350);
            Em21_set_flg_all(EM21_FLG_FLEE);
            G.Player.Routine_2 = EM21_PLDM_RELEASE;
        }
    }
}

static VOID Em21_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Root_ck(pEm, &G.Player.Pos_x, 0, 0);

    Em21_dm[pEm->Routine_1](pEm, Kan, Seq);
}

static VOID Em21_dm00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    SVECTOR Svec;   // pEm position, never read
    register LONG D0;
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        Snd_se_enem(3, pEm);
        SetMove(pEm, 9, 0, 7);
        pEm->Spd_y = 0;
        pEm->Spd_x = 0;
        EF->Sca_cnt = 0;

        EF->Tmp_0 = 0;

        D0 = Direction_ck(G.Player.Pos_x, G.Player.Pos_z, pEm->Pos_x, pEm->Pos_z);

        EF->Tmp_1 = D0 - pEm->Cdir_y;
        G.pEm->Spd_x = 100;

        if (Rnd() & 1)
        {
            EF->Tmp_2 = 200;
        }
        else
        {
            EF->Tmp_2 = -200;
        }

        Em_21_blood_call(pEm);
        Em_21_feather_call(pEm, (Rnd() & 1) | 2);

        EF->Cnt = 3;
        EF->Cnt2 = 3;

        pEm->Routine_2 = EM21_KNOCK_ANIM;
    case EM21_KNOCK_ANIM:
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200))
        {
            pEm->Routine_2 = EM21_KNOCK_FALL;
        }

    case EM21_KNOCK_FALL:
        if (EF->Cnt-- <= 0)
        {
            Em_21_feather_call(pEm, 1);
        }
        if (EF->Cnt2-- <= 0)
        {
            Em_21_feather_call(pEm, 1);
        }

        EF->Tmp_0 += 20;
        pEm->Pos_y += EF->Tmp_0;

        Add_speedXZ(G.pEm, EF->Tmp_1);

        if (EF->Tmp_2 < 0)
        {
            if (pEm->Cdir_z > -ANGLE_180)
            {
                pEm->Cdir_z += EF->Tmp_2;
            }
        }
        else
        {
            if (pEm->Cdir_z < ANGLE_180)
            {
                pEm->Cdir_z += EF->Tmp_2;
            }
        }

        Svec.vx = pEm->Pos_x;
        Svec.vy = pEm->Pos_y;
        Svec.vz = pEm->Pos_z;
        D0 = pEm->Ground - 250;
        if (D0 < pEm->Pos_y)
        {
            Snd_se_enem(5, pEm);
            pEm->Pos_y = D0;
            SetMove(pEm, 11, 0, 7);
            EF->Cnt = Rnd() & 0xF;
            pEm->Cdir_z = 0;
            if (pEm->Life < 0)
            {
                EF->Cnt = 11;
                Em_dead_flg_on(pEm);
                pEm->Routine_2 = EM21_KNOCK_DIE_WAIT;
            }
            else
            {
                pEm->Routine_2 = EM21_KNOCK_LIE;
            }
        }
        break;
    case EM21_KNOCK_LIE:
        if (EF->Cnt-- <= 0)
        {
            pEm->Routine_2 = EM21_KNOCK_GET_UP;
        }
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
        pEm->Move_cnt--;
        break;
    case EM21_KNOCK_GET_UP:
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200))
        {
            if (Goto00_ck(pEm, pEm->Dest_x, pEm->Dest_z, ANGLE_90))
            {
                Em21_r0_set(pEm, EM_R0_MOVE, EM21_R1_JUMP);
            }
            else
            {
                pEm->Timer0 = Rnd() & 0xF;
                Em21_r0_set(pEm, EM_R0_MOVE, EM21_R1_WAIT);
            }
        }
        break;
    case EM21_KNOCK_DIE_WAIT:
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
        if (EF->Cnt-- <= 0)
        {
            Em21_r0_set(pEm, EM_R0_DEAD, EM21_DEAD_NORMAL);
        }
    }
}

static VOID Em21_dm01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    SVECTOR Svec;   // unused; reserves stack space
    register LONG D0;
    register ULONG Rnd0;   // bits pick bob or fall per part group

    pEm->Spd_y = 0;

    D0 = Direction_ck(G.Player.Pos_x, G.Player.Pos_z, pEm->Pos_x, pEm->Pos_z);

    Rnd0 = Rnd();

    Em21_parts_bobm_set(pEm->pSin_parts_ptr, D0);

    if (Rnd0 & 1)
    {
        Em21_parts_bobm_set(pEm->pSin_parts_ptr + 1, D0);
        Em21_parts_bobm_set(pEm->pSin_parts_ptr + 2, D0);
    }
    else
    {
        Em21_parts_fall_set(pEm->pSin_parts_ptr + 1, D0);
        Em21_parts_fall_set(pEm->pSin_parts_ptr + 2, D0);
    }

    if (Rnd0 & 2)
    {
        Em21_parts_bobm_set(pEm->pSin_parts_ptr + 3, D0);
        Em21_parts_bobm_set(pEm->pSin_parts_ptr + 4, D0);
        Em21_parts_bobm_set(pEm->pSin_parts_ptr + 5, D0);
    }
    else
    {
        Em21_parts_fall_set(pEm->pSin_parts_ptr + 3, D0);
        Em21_parts_fall_set(pEm->pSin_parts_ptr + 4, D0);
        Em21_parts_fall_set(pEm->pSin_parts_ptr + 5, D0);
    }

    if (Rnd0 & 4)
    {
        Em21_parts_bobm_set(pEm->pSin_parts_ptr + 6, D0);
        Em21_parts_bobm_set(pEm->pSin_parts_ptr + 7, D0);
        Em21_parts_bobm_set(pEm->pSin_parts_ptr + 8, D0);
    }
    else
    {
        Em21_parts_fall_set(pEm->pSin_parts_ptr + 6, D0);
        Em21_parts_fall_set(pEm->pSin_parts_ptr + 7, D0);
        Em21_parts_fall_set(pEm->pSin_parts_ptr + 8, D0);
    }

    Em21_parts_bobm_set(pEm->pSin_parts_ptr + 9, D0);
    Em21_parts_bobm_set(pEm->pSin_parts_ptr + 10, D0);

    if (Rnd0 & 8)
    {
        Em21_parts_bobm_set(pEm->pSin_parts_ptr + 11, D0);
    }
    else
    {
        Em21_parts_fall_set(pEm->pSin_parts_ptr + 11, D0);
    }

    if (Rnd0 & 0x10)
    {
        Em21_parts_bobm_set(pEm->pSin_parts_ptr + 12, D0);
    }
    else
    {
        Em21_parts_fall_set(pEm->pSin_parts_ptr + 12, D0);
    }

    Em_21_blood_call(pEm);
    Em_21_blood_call(pEm);
    Em_21_blood_call(pEm);
    Em_21_feather_call(pEm, (Rnd() & 3) | 8);

    Em_dead_flg_on(pEm);
    Em21_r0_set(pEm, EM_R0_DEAD, EM21_DEAD_BOMB);
}

static VOID Em21_parts_bobm_set(PARTS_W* pP_ptr, LONG B_y)
{
    pP_ptr->Be_flg |= PARTS_BE_BIT1 | PARTS_BE_BOMB | PARTS_BE_KEEP_WORKM;
    PartsBomb(pP_ptr)->V0_x = B_y;
    PartsBomb(pP_ptr)->Cnt0 = 0;
    PartsBomb(pP_ptr)->V0_z = 800;
    PartsBomb(pP_ptr)->V0_y = 0;
    PartsBomb(pP_ptr)->G = 10;
    PartsBomb(pP_ptr)->Gxz = -100;
    pP_ptr->Poly_rgb = 0x101040;
}

static VOID Em21_parts_fall_set(PARTS_W* pP_ptr, LONG D_y)
{
    pP_ptr->Be_flg |= PARTS_BE_BIT1 | PARTS_BE_DOWN | PARTS_BE_KEEP_WORKM | PARTS_BE_OWN_LIGHT;
    pP_ptr->Old_x = D_y + (Rnd() << 2);
    pP_ptr->Timer3 = 0;
    pP_ptr->Old_z = (Rnd() & 0x7F) + 100;
    pP_ptr->Old_y = 0;
    pP_ptr->Timer1 = 20;
    pP_ptr->Old_x2 = 0;
    pP_ptr->Old_y2 = Rnd() << 4;
    pP_ptr->Old_z2 = 0;
}

static VOID Em21_dm02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    SVECTOR Svec;   // unused; reserves stack space
    register LONG D0;
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        Em_dead_flg_on(pEm);
        Snd_se_enem(3, pEm);
        Em21_atd_set(pEm, 100);
        pEm->Life = -1;

        Em_21_blood_call(pEm);
        Em_21_feather_call(pEm, (Rnd() & 3) + 3);

        pEm->Spd_x >>= 1;
        pEm->Spd_z >>= 1;
        SetMove(pEm, 9, 0, 7);
        pEm->Routine_2 = EM21_KILL_ANIM;
    case EM21_KILL_ANIM:
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200))
        {
            pEm->Routine_2 = EM21_KILL_FALL;
        }
    case EM21_KILL_FALL:
        pEm->Pos_x += pEm->Spd_x;
        pEm->Pos_y += pEm->Spd_y;
        pEm->Pos_z += pEm->Spd_z;
        pEm->Spd_y += 20;

        D0 = pEm->Ground - 250;
        if (D0 < pEm->Pos_y)
        {
            pEm->Pos_y = D0;
            pEm->Cdir_z = 0;
            EF->Cnt = 8;
            pEm->Routine_2 = EM21_KILL_SLIDE;
        }

        if (pEm->Sca_info & SCA_HIT_SOLID)
        {
            if (pEm->Be_flg & EM_BE_TERRAIN)
            {
                pEm->Cdir_x = ((Rnd() & 1) << 11) + ANGLE_90;
                pEm->Cdir_y = Rnd() << 4;
                pEm->Cdir_z = 0;
            }
            else
            {
                pEm->Cdir_z = ((Rnd() & 1) << 11) + ANGLE_90;
                pEm->Cdir_x = Rnd() << 4;
                pEm->Cdir_y = 0;
            }
            SetMove(pEm, 4, 0, 0);
            pEm->Move_cnt = 3;
            JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
            Em21_r0_set(pEm, EM_R0_DEAD, EM21_DEAD_BOW);
        }
        break;
    case EM21_KILL_SLIDE:
        pEm->Pos_x += pEm->Spd_x;
        pEm->Pos_z += pEm->Spd_z;
        pEm->Spd_x >>= 1;
        pEm->Spd_z >>= 1;
        if (EF->Cnt-- <= 0)
        {
            SetMove(pEm, 11, 0, 7);
            EF->Cnt = 11;
            pEm->Routine_2 = EM21_KILL_SETTLE;
        }
        break;
    case EM21_KILL_SETTLE:
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
        if (EF->Cnt-- <= 0)
        {
            Em21_r0_set(pEm, EM_R0_DEAD, EM21_DEAD_NORMAL);
        }

    case EM21_KILL_END:
    }
}

static VOID Em21_dm03(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    SVECTOR Svec;   // unused; reserves stack space
    register LONG D0;
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        Em_dead_flg_on(pEm);
        Snd_se_enem(3, pEm);
        Em21_atd_set(pEm, 10);
        pEm->Life = -1;

        Em_21_blood_call(pEm);
        Em_21_feather_call(pEm, (Rnd() & 3) + 5);

        pEm->Cdir_y = G.Player.Cdir_y;
        pEm->Spd_x = 600;
        SetMove(pEm, 9, 0, 7);
        pEm->Routine_2 = EM21_FLING_ANIM;
    case EM21_FLING_ANIM:
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200))
        {
            pEm->Routine_2 = EM21_FLING_FLY;
        }
    case EM21_FLING_FLY:
        Add_speedXZ(pEm, 0, 0);
        pEm->Pos_y += pEm->Spd_y;
        pEm->Spd_y += 20;

        D0 = pEm->Ground - 250;
        if (D0 < pEm->Pos_y)
        {
            Snd_se_enem(5, pEm);
            pEm->Pos_y = D0;
            pEm->Spd_y = 0;
            EF->Cnt = 16;
            pEm->Routine_2 = EM21_FLING_SLIDE;
        }

        if (pEm->Sca_info & SCA_HIT_SOLID)
        {
            Snd_se_enem(3, pEm);
            Em_21_blood_call(pEm);
            pEm->Spd_y = 0;
            pEm->Spd_x = 20;
            pEm->Cdir_y += ANGLE_180;
            pEm->Routine_2 = EM21_FLING_BOUNCE;
        }
        break;
    case EM21_FLING_SLIDE:
        Add_speedXZ(pEm, 0, 0);
        pEm->Spd_x >>= 1;
        if (EF->Cnt-- <= 0)
        {
            Em21_r0_set(pEm, EM_R0_DEAD, EM21_DEAD_INSTANT);
        }

        break;
    case EM21_FLING_BOUNCE:
        pEm->Pos_y += pEm->Spd_y;
        pEm->Spd_y += 20;
        Add_speedXZ(pEm, 0, 0);

        D0 = pEm->Ground - 250;
        if (D0 < pEm->Pos_y)
        {
            Em21_atd_set(pEm, 350);
            Snd_se_enem(5, pEm);
            pEm->Pos_y = D0;
            pEm->Spd_y = 0;
            Em21_r0_set(pEm, EM_R0_DEAD, EM21_DEAD_INSTANT);
        }
    }
}

static VOID Em21_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
}

static VOID Em21_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Root_ck(pEm, &G.Player.Pos_x, 0, 0);
    Em21_sce_mv[pEm->Routine_1](pEm, Kan, Seq);
}

static VOID Em21_sce_wait(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Em21_mv_wait_i(pEm, Kan, Seq);

    switch (pEm->Routine_3)
    {
    case RNO_INIT:
        EF->Flg |= EM21_FLG_SCE_MUTE;
        pEm->Routine_3++;
    case EM21_SCE_WAIT_MUTED:
        if (pEm->Sce_free0 & 1)
        {
            pEm->Sce_free0 = 0;
            Em21_r0_set(pEm, EM_R0_MOVE, EM21_R1_GO_WAIT);
        }
        break;
    case EM21_SCE_WAIT_UNMUTE:
        EF->Flg &= ~EM21_FLG_SCE_MUTE;
        pEm->Routine_3++;
    case EM21_SCE_WAIT_LISTEN:
        if (pEm->Sce_free0 & 1 || G.Room_player_flg & ROOM_PF_STATE_A)
        {
            pEm->Sce_free0 = 0;
            Em21_r0_set(pEm, EM_R0_MOVE, EM21_R1_GO_WAIT);
        }
    }
}

static VOID Em21_sce_rush(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        if (pEm->Sce_free0 & 2)
        {
            pEm->Sce_free0 = 0;

            Em21_atd_set(pEm, 50);

            SetMove(pEm, 4, 0, 7);
            pEm->Spd_x = 300;
            pEm->Spd_y = -20;
            EF->Cnt = 3;
            pEm->Routine_2 = EM21_SCE_RUSH_FIRST;
            Snd_se_enem(1, pEm);
        }
        break;
    case EM21_SCE_RUSH_FIRST:
        Goto00(pEm, -0x30D4, -0x3234, 0x60);
        Add_speedXYZ(pEm, 0, 0);
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
        if (EF->Cnt-- <= 0)
        {
            Snd_se_enem(1, pEm);
            EF->Cnt = 60;
            EF->Cnt2 = 5;
            pEm->Routine_2 = EM21_SCE_RUSH_SECOND;
        }
        break;
    case EM21_SCE_RUSH_SECOND:
        Goto00(pEm, -0xF4F, -0x3000, 0x60);
        Add_speedXYZ(pEm, 0, 0);
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
        if (EF->Cnt-- <= 0)
        {
            EF->Idly_cnt = 0xFF;
            EF->Idly_flg = 0;
            Em21_atd_set(pEm, 350);

            Em21_r0_set(pEm, EM_R0_MOVE, EM21_R1_FLIGHT);
        }
    }
}

static VOID Em21_sce_crash(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        pEm->Be_flg |= (SC_AT | DISP_OFF);
        pEm->Type |= EM_TYPE_SCE_FLG;
        pEm->Routine_2 = EM21_SCE_CRASH_WAIT;
    case EM21_SCE_CRASH_WAIT:
        if (pEm->Sce_free0 & 4)
        {
            pEm->Sce_free0 = 0;

            SetMove(pEm, 4, 0, 7);
            pEm->Spd_x = 300;
            pEm->Spd_y = 0;
            pEm->Be_flg &= ~DISP_OFF;
            pEm->Type &= ~EM_TYPE_SCE_FLG;
            EF->Cnt = 6;
            pEm->Routine_2 = EM21_SCE_CRASH_FLY;
        }
        break;
    case EM21_SCE_CRASH_FLY:
        Add_speedXYZ(pEm, 0, 0);
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
        pEm->Spd_x -= 10;
        if (EF->Cnt-- <= 0)
        {
            pEm->Be_flg &= ~SC_AT;
            Em21_r0_set(pEm, EM_R0_MOVE, EM21_R1_FLIGHT);
        }
    }
}

static VOID Em21_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Em21_dead_mv[pEm->Routine_1](pEm, Kan, Seq);
}

static VOID Em21_dead_normal(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register ULONG D0;

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        pEm->Be_flg |= EM_BE_DYING;
        pEm->Damage_cnt = DAMAGE_CNT_HOLD;

        SetMove(pEm, 11, 0, 7);
        EF->Cnt = (Rnd() & 0x1F) + 0x19;
        pEm->Timer0 = EF->Cnt;

        Kage_work_color_set(pEm->pKage_work, 0xBFBF10);
        ((KAGE_WORK*)pEm->pKage_work)->Half_x = 400;
        ((KAGE_WORK*)pEm->pKage_work)->Half_z = 400;
        pEm->Timer1 = 60;

        pEm->Routine_2 = EM21_CORPSE_PAUSE;

    case EM21_CORPSE_PAUSE:
        if (EF->Cnt-- <= 0)
        {
            if (pEm->Timer0 > 0x5A)
            {
                pEm->Move_cnt = 11;
                EF->Cnt = 6;
            }
            else
            {
                if (Rnd() & 1)
                {
                    pEm->Move_cnt = 0;
                    EF->Cnt = 12;
                }
                else
                {
                    pEm->Move_cnt = 11;
                    EF->Cnt = 7;
                }
            }
            pEm->Routine_2 = EM21_CORPSE_TWITCH;
        }

        if (pEm->Timer1)
        {
            pEm->Timer1--;
            ((KAGE_WORK*)pEm->pKage_work)->Half_x += 10;
            ((KAGE_WORK*)pEm->pKage_work)->Half_z += 10;
        }
        break;

    case EM21_CORPSE_TWITCH:
        D0 = 1;
        if (pEm->Timer0 > 0x5A)
        {
            EF->Cnt2++;
            if (EF->Cnt2 & 1)
            {
                D0 = 0;
            }
        }

        if (D0)
        {
            if (!pEm->Move_cnt && (Rnd() & 1) && pEm->Timer0 < 0x5A)
            {
                Snd_se_enem(3, pEm);
            }
            JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
            EF->Cnt--;
        }
        if (!EF->Cnt)
        {
            pEm->Timer0 += (Rnd() & 0xF) + 10;
            if (pEm->Timer0 > 0x96)
            {
                pEm->Routine_2 = EM21_CORPSE_STILL;
            }
            else
            {
                EF->Cnt = pEm->Timer0;
                pEm->Routine_2 = EM21_CORPSE_PAUSE;
            }
        }
    }
}

static VOID Em21_dead_bomb(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!pEm->Routine_2)
    {
        pEm->Be_flg |= EM_BE_DYING;
        pEm->Damage_cnt = DAMAGE_CNT_HOLD;
        ((KAGE_WORK*)pEm->pKage_work)->Be_flg = 0;
        pEm->Routine_2 = EM21_BOMB_DONE;
    }
}

static VOID Em21_dead_bow(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register LONG D0;

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        pEm->Be_flg |= EM_BE_DYING;
        pEm->Damage_cnt = DAMAGE_CNT_HOLD;
        pEm->Routine_2 = EM21_CORPSE_PAUSE;
        EF->Cnt = (Rnd() & 0x1F) + 0x19;
        pEm->Timer0 = EF->Cnt;

        ((KAGE_WORK*)pEm->pKage_work)->Be_flg = 0;

        pEm->Timer1 = 60;
        pEm->Routine_2 = EM21_CORPSE_PAUSE;
    case EM21_CORPSE_PAUSE:
        if (EF->Cnt-- <= 0)
        {
            SetMove(pEm, 4, 0, 7);
            if (pEm->Timer0 > 0x78)
            {
                EF->Cnt = (Rnd() & 1) * 5 + 10;
            }
            else
            {
                EF->Cnt = (Rnd() & 7) * 5 + 5;
            }

            pEm->Routine_2 = EM21_CORPSE_TWITCH;
        }
        break;

    case EM21_CORPSE_TWITCH:
        D0 = 1;
        if (pEm->Timer0 > 0x64)
        {
            EF->Cnt2++;
            if (EF->Cnt2 & 1)
            {
                D0 = 0;
            }
        }

        if (D0)
        {
            JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
            if (pEm->Timer0 < 0x64)
            {
                pEm->Move_cnt++;
            }
            EF->Cnt--;
        }
        if (!EF->Cnt)
        {
            pEm->Timer0 += (Rnd() & 0xF) + 10;
            if (pEm->Timer0 > 0x96)
            {
                pEm->Spd_y = 0;
                pEm->Routine_2 = EM21_BOW_DROP;
                break;
            }
            else
            {
                EF->Cnt = pEm->Timer0;
                pEm->Routine_2 = EM21_CORPSE_PAUSE;
                break;
            }
        }
        break;

    case EM21_BOW_DROP:
        pEm->Pos_y += pEm->Spd_y;
        pEm->Spd_y += 20;

        D0 = pEm->Ground - 250;
        if (D0 < pEm->Pos_y)
        {
            Em21_atd_set(pEm, 350);
            Snd_se_enem(5, pEm);
            SetMove(pEm, 11, 0, 7);
            pEm->Cdir_z = 0;
            pEm->Cdir_x = 0;
            pEm->Pos_y = D0;
            EF->Cnt = 11;
            pEm->Routine_2 = EM21_BOW_LAND;
        }
        break;
    case EM21_BOW_LAND:
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
        if (EF->Cnt-- <= 0)
        {
            pEm->Routine_2 = EM21_BOW_STILL;
        }
        break;
    case EM21_BOW_STILL:
    }
}

static VOID Em21_dead_instant(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        pEm->Be_flg |= EM_BE_DYING;
        pEm->Damage_cnt = DAMAGE_CNT_HOLD;

        SetMove(pEm, 11, 0, 7);

        Kage_work_color_set(pEm->pKage_work, 0xBFBF10);
        ((KAGE_WORK*)pEm->pKage_work)->Half_x = 400;
        ((KAGE_WORK*)pEm->pKage_work)->Half_z = 400;
        pEm->Timer1 = 60;
        EF->Cnt = 11;

        pEm->Routine_2 = EM21_INSTANT_SHADOW;
    case EM21_INSTANT_SHADOW:
        if (EF->Cnt)
        {
            EF->Cnt--;
            JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
        }
        if (pEm->Timer1)
        {
            pEm->Timer1--;
            ((KAGE_WORK*)pEm->pKage_work)->Half_x += 10;
            ((KAGE_WORK*)pEm->pKage_work)->Half_z += 10;
        }
        else
        {
            pEm->Routine_2 = EM21_INSTANT_STILL;
        }
        break;
    case EM21_INSTANT_STILL:
    }
}

static VOID Em21_foot_set(ENEMY_WORK* pEm)
{
    register PARTS_W* pP_ptr;   // pEm's parts
    MATRIX M;                   // pEm matrix composed with parts 0 and 11

    pP_ptr = pEm->pSin_parts_ptr;

    RotMatrix((SVECTOR*)&pEm->Cdir_x, &pEm->M);
    CompM(&pEm->M, &pP_ptr->M, &M);
    CompM(&M, &pP_ptr[11].M, &M);

    pEm->Pos_x -= M.t[0] - pP_ptr[11].Workm.t[0];
    pEm->Pos_z -= M.t[2] - pP_ptr[11].Workm.t[2];
}

static VOID Em21_r0_set(ENEMY_WORK* pEm, ULONG Rno0, ULONG Rno1)
{
    pEm->Routine_0 = Rno0;
    pEm->Routine_1 = Rno1;
    *(USHORT*)&pEm->Routine_2 = RNO_INIT;
}

static VOID Em21_r1_set(ENEMY_WORK* pEm, ULONG Rno1)
{
    pEm->Routine_1 = Rno1;
    *(USHORT*)&pEm->Routine_2 = RNO_INIT;
}

static VOID Em21_sca_avoid_ck(ENEMY_WORK* pEm)
{
    register ULONG D0;       // Sca_get_dir side, 0..3
    SVECTOR Svec;            // pEm position
    register ULONG Cdir_y;   // heading, 0..0xFFF

    Cdir_y = pEm->Cdir_y & ANGLE_MASK;

    if (pEm->Sca_info & SCA_HIT_SOLID)
    {
        if (!EF->Sca_cnt)
        {
            if (pEm->Spd_x > 0xE6)
            {
                Svec.vx = pEm->Pos_x;
                Svec.vy = pEm->Pos_y;
                Svec.vz = pEm->Pos_z;
                D0 = Sca_get_dir(&Svec, pEm->pSca_hit_data);
                if (D0 == 2)
                {
                    if (Cdir_y < 0x80 || Cdir_y > (ANGLE_360 - 128))
                    {
                        Em21_r1_set(pEm, EM21_R1_FALL);
                    }
                }
                else
                {
                    D0 <<= 10;
                    if (((D0 + (ANGLE_180 - 128)) & ANGLE_MASK) < Cdir_y &&
                        Cdir_y < ((D0 + (ANGLE_180 + 128)) & ANGLE_MASK))
                        Em21_r1_set(pEm, EM21_R1_FALL);
                }
            }
        }
        if (EF->Sca_cnt > 10)
        {
            if (!(Rnd() & 0x7F))
            {
                Em21_r1_set(pEm, EM21_R1_LANDING);
            }
            else
            {
                Em21_r1_set(pEm, EM21_R1_QUICK_TURN);
            }
        }
        if (pEm->Spd_x > 100)
        {
            pEm->Spd_x -= 4;
        }
        EF->Sca_cnt++;
    }
    else
    {
        EF->Sca_cnt = 0;
    }
}

static VOID Em21_attack_ck(ENEMY_WORK* pEm)
{
    if (G.Player.Life < 0)
    {
        return;
    }

    if ((EmFree(pEm)[4] & 0xA0000) == 0xA0000)
    {
        Em21_r1_set(pEm, EM21_R1_PECK_DIVE);
        EF->Flg &= ~EM21_FLG_GROUP_HOLD;
        EF->Flg &= ~EM21_FLG_NOTIFIED;
        EF->Na_cnt = 0;
        return;
    }

    if (EF->Na_cnt)
    {
        EF->Na_cnt--;
        return;
    }

    if (pEm->L_pl > 900 && pEm->L_pl < 7200 &&
        !(G.Room_enemy_flg & ROOM_EF_00) &&
        (EF->Flg & EM21_FLG_SIGHT_CLEAR) &&
        !Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x100))
    {
        G.Room_enemy_flg |= ROOM_EF_00;
        EF->Flg |= EM21_FLG_GRABBED_PLAYER;
        if (!(Rnd() & 0xF))
        {
            Em21_r1_set(pEm, EM21_R1_CRASH_DIVE);
        }
        else
        {
            Em21_r1_set(pEm, EM21_R1_PECK_DIVE);
        }
        return;
    }

    if (!pEm->At_em_no)
    {
        if (!EF->Obj_cnt && pEm->Spd_x > 0xE6 && !(G.Room_enemy_flg & ROOM_EF_00))
        {
            if (!Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x100))
            {
                Em21_r1_set(pEm, EM21_R1_CRASH);
            }
        }

        if (EF->Obj_cnt > 10)
        {
            Em21_r1_set(pEm, EM21_R1_QUICK_TURN);
            EF->Idly_cnt = Rnd() & 0x7F;
            EF->Idly_flg = Rnd_area();
        }
        if (pEm->Spd_x > 100)
        {
            pEm->Spd_x -= 4;
        }
        EF->Obj_cnt++;
    }
    else
    {
        EF->Obj_cnt = 0;
    }
}

static VOID Em21_run_away_ck(ENEMY_WORK* pEm)
{
    if (EF->Flg & EM21_FLG_FLEE)
    {
        Em21_atd_set(pEm, 350);

        EF->Idly_cnt = Rnd() & 0x9D;
        EF->Idly_flg = Rnd_area();
        EF->Na_cnt = 30;
        Em21_r1_set(pEm, EM21_R1_FLIGHT);
        EF->Flg &= ~(EM21_FLG_FLEE | EM21_FLG_GROUP_HOLD | EM21_FLG_NOTIFIED);
    }
}

static VOID Em21_pl_dead_ck(ENEMY_WORK* pEm)
{
    if (pEm->L_pl < 1800)
    {
        Em21_r1_set(pEm, EM21_R1_LANDING);
    }
}

static VOID Em21_lock_off_ck(ENEMY_WORK* pEm)
{
    register ULONG D0;
    if (EF->Flg & EM21_FLG_GRABBED_PLAYER)
    {
        D0 = pEm->Routine_1;
        if (D0 < EM21_R1_CRASH_DIVE || D0 > EM21_R1_PECK)
        {
            G.Room_enemy_flg &= ~ROOM_EF_00;
            EF->Flg &= ~EM21_FLG_GRABBED_PLAYER;
        }
    }

    if (EF->Flg & EM21_FLG_PLAYER_KILLED)
    {
        EF->Flg &= ~EM21_FLG_PLAYER_KILLED;
        EF->Pl_dead_cnt = 120;
    }
}

static VOID Em21_set_flg_all(ULONG Mask)
{
    register ENEMY_WORK* pEm;    // enemy being tested (named so EF refers to it)
    register ENEMY_WORK** ppEm;  // cursor over G.pEnemy from slot 2

    for (ppEm = &G.pEnemy[2]; ppEm != G.ppEnemy_end; ppEm++)
    {
        pEm = *ppEm;
        if (pEm->Id == EMD_21 && !(EF->Flg & EM21_FLG_GRABBED_PLAYER))
        {
            EF->Flg |= Mask;
            EF->Idly_cnt = 0;
            EF->Idly_flg = 0;
        }
    }
}

static VOID Em_21_blood_call(ENEMY_WORK* pEm)
{
    SVECTOR Svec;   // effect position
    Svec.vx = (SCHAR)Rnd() + pEm->Pos_x;
    Svec.vy = (SCHAR)Rnd() + pEm->Pos_y;
    Svec.vz = (SCHAR)Rnd() + pEm->Pos_z;
    EspCall(0x00, 1, 0, 0x2800, Rnd() << 4, &GsIDMATRIX, &Svec);
}

static VOID Em_21_blood_call2(ENEMY_WORK* pEm)
{
    SVECTOR Svec;   // effect position
    Svec.vx = pEm->Pos_x;
    Svec.vy = pEm->Pos_y;
    Svec.vz = pEm->Pos_z;
    EspCall(0x00, 5, 0, 0xC00, pEm->Cdir_y, &GsIDMATRIX, &Svec);
}

static VOID Em_21_feather_call(ENEMY_WORK* pEm, LONG Num)
{
    SVECTOR Svec;   // effect position
    while (Num-- > 0U)    // unsigned compare, for the matching loop codegen
    {
        Svec.vx = pEm->Pos_x + ((SCHAR)Rnd() << 2);
        Svec.vy = pEm->Pos_y + ((SCHAR)Rnd() << 2);
        Svec.vz = pEm->Pos_z + ((SCHAR)Rnd() << 2);
        EspCall(0x0C, 0, 0, 0x800, Rnd() << 4, &GsIDMATRIX, &Svec);
    }
}

static VOID Em21_atd_set(ENEMY_WORK* pEm, LONG Size)
{
    pEm->Atd[0].At_w = Size;
    pEm->Atd[0].At_d = Size;
    pEm->Atd[0].W = Size;
    pEm->Atd[0].D = Size;
}

VOID PLDAMEGE_EM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Pldamage_Em21_tbl[pEm->Routine_1](pEm, Kan, Seq);
}

static VOID Em21_pldm00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, 0, 0, 7);
        pEm->Routine_2 = EM21_PLDM_START;
    case EM21_PLDM_START:
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200))
        {
            SetMove(pEm, 1, 0, 7);
            pEm->Routine_2 = EM21_PLDM_STRUGGLE;
        }
        break;
    case EM21_PLDM_STRUGGLE:
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
        break;
    case EM21_PLDM_RELEASE:
        if (G.Player.Life < 0)
        {
            G.Player.Routine_0 = PL_R0_DIE;
            G.Player.Routine_1 = PL_R1_DIE;
            G.Player.Routine_2 = RNO_INIT;
            G.Player.Routine_3 = RNO_INIT;
            break;
        }
        SetMove(pEm, 2, 0, 7);
        pEm->Routine_2 = EM21_PLDM_RECOVER;

    case EM21_PLDM_RECOVER:
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200))
        {
            SetMove(pEm, 1, 0, 7);
            Em21_r0_set((ENEMY_WORK*)&G.Player, PL_R0_MOVE, PL_R1_MV_STAND);
        }
        break;
    case EM21_PLDM_END:
    }
}

static VOID Em21_dummy_br(ENEMY_WORK* pEm)
{
}

static VOID Em21_dummy(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
}
