/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\SPL_SCE.C
 */

#define _SPL_SCE_C_

#define EM_SUB_TU_RND_ALT_DECL
#define EM_SUB_TU_GOTO00_ALT_DECL

#include "EM\EM_BE.H"
#include "PL\PL_BE.H"
#include "TYPES.H"
#include <LIBGTE.H>
#include "SPL_SCE.H"
#include "EM_SUB.H"
#include "ESP.H"
#include "JOINT.H"
#include "MAIN.H"
#include "OMA.H"
#include "ROOT_CK.H"
#include "SCA.H"
#include "SND.H"
#include "SPL.H"
#include "SPL_AUTO.H"
#include "SUB.H"
#include "MATRIX.H"
#include "EM\EM_ID.H"
#include "FLAG\FLAG_ROOM_PL.H"
#include "FLAG\FLAG_ANIM.H"
#include "PL\PL_ID.H"
#include "SCE\SCE_PLC.H"
#include "SPL\SPL_TBL.H"

// handlers by pEm->Routine_1; entries 0x1B-0x1F are null
static CODE_PTR Spl_sce[33] =
{
    &Spl_sce00,            // MOT_ROOM //
    &Spl_sce01,            // MOT_BASE //
    &Spl_sce02,            // MOT_WEAPON //
    &Spl_sce03,            // PLC_MOTION_SUB1 //
    &Spl_sce04,            // DEST_WALK //
    &Spl_sce05,            // DEST_RUN //
    &Spl_sce06,            // DEST_IDLE //
    &Spl_sce07,            // DEST_BACK //
    &Spl_sce08,            // DEST_SBACK //
    &Spl_sce09,            // DEST_TURN //
    &Spl_sce0a,            // PLC_MOVE_ROOM //
    &Spl_sce0b,            // PLC_MOVE //
    &Spl_sce0c,            // PLC_MOVE_SUB0 //
    &Spl_sce0d,            // PLC_MOVE_SUB1 //
    &Spl_sce_none0e,       // 14 //
    &Spl_sce_none0f,       // 15 //
    &Spl_sce_none10,       // 16 //
    &Spl_sce_none11,       // 17 //
    &Spl_sce0e,            // PLC_FORWARD_ALT //
    &Spl_sce_none13,       // 19 //
    &Spl_sce_none14,       // DEST_STOP //
    &Spl_sce12,            // DEST_DIR //
    &Aida_mv08,            // PL_R1_SCE_CLIMB_WALK //
    &Aida_mv09,            // PL_R1_SCE_DROP_WALK //
    &Aida_mv08,            // PL_R1_SCE_CLIMB_RUN //
    &Aida_mv09,            // PL_R1_SCE_DROP_RUN //
    &Aida_mv07,            // PL_R1_SCE_STAIRS //
    0,                     // 27 //
    0,                     // 28 //
    0,                     // 29 //
    0,                     // 30 //
    0,                     // 31 //
    &Spl_sce20,            // PL_R1_SCE_ZOMBIE_BITE //
};

VOID Spl_Scenario(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    VECTOR Tv0;    // Root_ck target (Sce_free2, Sce_free3)

    if (pEm->Id < PLD_COUNT)
    {
        if ((pEm->Type & EM_TYPE_SCE_FLG) == 0)
        {
            pEm->Type |= EM_TYPE_SCE_FLG | EM_TYPE_ROOTCK_OFF;
        }
        if ((pEm->Type & EM_TYPE_ROOTCK_OFF) == 0)
        {
            Tv0.vx = (LONG)pEm->Sce_free2;
            Tv0.vz = (LONG)pEm->Sce_free3;
            Tv0.vy = 0;
            Root_ck(pEm, &Tv0, 0, 0);
        }
    }
    if (pEm->Id >= EMD_10 && pEm->Id <= EMD_1F)
    {
        Kan = (ULONG)pEm->pKan_t_ptr;
        Seq = (ULONG)pEm->pSeq_t_ptr;
    }
    if ((pEm->Sce_flg & SCE_FLG_HALF_SPEED) != 0)
    {
        if ((pEm->Sce_flg & SCE_FLG_HALF_SPEED_PHASE) != 0)
        {
            goto Skip;
        }
    }
    Spl_sce[pEm->Routine_1](pEm, Kan, Seq);
Skip:
    pEm->Sce_flg ^= SCE_FLG_HALF_SPEED_PHASE;
    if ((pEm->Sce_flg & SCE_FLG_FOOT_LOCK_R) != 0)
    {
        Foot_set_pl(pEm, 0, 0);
    }
    if ((pEm->Sce_flg & SCE_FLG_FOOT_LOCK_L) != 0)
    {
        Foot_set_pl(pEm, 0, 1);
    }
}

static VOID Spl_sce00(register ENEMY_WORK* pEm)
{
    Spl_sce_mv00(pEm, (ULONG)pEm->pRoom_kan_t_ptr, (ULONG)pEm->pRoom_seq_t_ptr);
}

static VOID Spl_sce01(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    Spl_sce_mv00(pEm, Kan, Seq);
}

static VOID Spl_sce02(register ENEMY_WORK* pEm)
{
    Spl_sce_mv00(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr);
}

static VOID Spl_sce03(register ENEMY_WORK* pEm)
{
    Spl_sce_mv00(pEm, (ULONG)pEm->pSub1_kan_t_ptr, (ULONG)pEm->pSub1_seq_t_ptr);
}

static VOID Spl_sce04(register ENEMY_WORK* pEm)
{
    SHORT Walk_mot[3] = { PL_WMOT_WALK, PL_WMOT_WALK_CAUTION, PL_WMOT_WALK_DANGER };    // walk motion numbers; only element 0 is read

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        if (pEm->Id < PLD_COUNT)
        {
            pEm->Spd_x = (SHORT)Subpl_walk[pEm->Id + PLD_COUNT][0];
        }
        else
        {
            pEm->Spd_x = (SHORT)Subpl_walk[pEm->Id - EMD_40][0];
        }
        pEm->Spd_z = 0;
        SetMove(pEm, (SHORT)Walk_mot[0], 0, PL_HOKAN_NORMAL);
        pEm->Routine_2 = SPL_SCE_TURN;
        // fall through
    case SPL_SCE_TURN:
        if (Spl_sce_mv01(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr) != 0)
        {
            pEm->Routine_2 = SPL_SCE_MOVE;
        }
        break;
    case SPL_SCE_MOVE:
        Oma_Spl_updown_ck(pEm);
        if (!Spl_sce_mv02(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr))
        {
            return;
        }
        Flg_on(G.SaveData.Room_flg, (UINT)pEm->Set_flg_no);
        pEm->Routine_1 = DEST_IDLE;
        pEm->Routine_2 = RNO_INIT;
        if ((pEm->Sce_flg & SCE_FLG_LOOP_ON) == 0)
        {
            return;
        }
        pEm->Routine_1 = DEST_WALK;
        pEm->Routine_2 = SPL_SCE_MOVE;
        break;
    }
}

static VOID Spl_sce05(register ENEMY_WORK* pEm)
{
    SHORT Walk_mot[3] = { PL_WMOT_WALK, PL_WMOT_WALK_CAUTION, PL_WMOT_WALK_DANGER };    // walk motion numbers; only element 0 is read
    UCHAR Run_mot[3] = { PL_WMOT_RUN, PL_WMOT_RUN_CAUTION, PL_WMOT_RUN_DANGER };     // run motion numbers; only element 0 is read

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        if (pEm->Id < PLD_COUNT)
        {
            pEm->Spd_x = (SHORT)Subpl_run[pEm->Id + PLD_COUNT][0];
        }
        else
        {
            pEm->Spd_x = (SHORT)Subpl_run[pEm->Id - EMD_40][0];
        }
        pEm->Spd_z = 0;
        SetMove(pEm, (SHORT)Walk_mot[0], 0, PL_HOKAN_NORMAL);
        pEm->Routine_2 = SPL_SCE_TURN;
        // fall through
    case SPL_SCE_TURN:
        if (Spl_sce_mv01(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr) != 0)
        {
            SetMove(pEm, Run_mot[0], 0, PL_HOKAN_NORMAL);
            pEm->Routine_2 = SPL_SCE_MOVE;
        }
        break;
    case SPL_SCE_MOVE:
        Oma_Spl_updown_ck(pEm);
        if (!Spl_sce_mv02(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr))
        {
            return;
        }
        Flg_on(G.SaveData.Room_flg, (UINT)pEm->Set_flg_no);
        pEm->Routine_1 = DEST_IDLE;
        pEm->Routine_2 = RNO_INIT;
        if ((pEm->Sce_flg & SCE_FLG_LOOP_ON) == 0)
        {
            return;
        }
        pEm->Routine_1 = DEST_RUN;
        pEm->Routine_2 = SPL_SCE_MOVE;
        break;
    }
}

static VOID Spl_sce06(register ENEMY_WORK* pEm)
{
    USHORT Pl_taiki_mot[3] = { PL_WMOT_IDLE, PL_WMOT_IDLE_CAUTION, PL_WMOT_IDLE_DANGER };    // idle motion numbers; only element 0 is read

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, Pl_taiki_mot[0], 0, PL_HOKAN_NORMAL);
        pEm->Routine_2 = SPL_SCE_PLAY;
        // fall through
    case SPL_SCE_PLAY:
        JointMove(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr, JOINT_FWD, 0x200);
    }
}

static VOID Spl_sce07(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    register ULONG Idx;    // Subpl_back row: Id + 0x10 for Id < 0x10, else Id - 0x40

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        Idx = (UINT)pEm->Id;
        Idx = (Idx < 0x10) ? Idx + 0x10 : Idx - 0x40;
        // the do/while(0) keeps this store ahead of the constant load for the Move_no word
        do { pEm->Spd_x = -(SHORT)Subpl_back[Idx][0]; } while (0);
        SetMove(pEm, PL_MOT_BACK, 0, PL_HOKAN_NORMAL);
        pEm->Spd_z = 0;
        pEm->Routine_2 = SPL_SCE_PLAY;
    case SPL_SCE_PLAY:
        if (Spl_sce_mv02(pEm, Kan, Seq))
        {
            Flg_on(G.SaveData.Room_flg, (UINT)pEm->Set_flg_no);
            pEm->Routine_1 = DEST_IDLE;
            pEm->Routine_2 = RNO_INIT;
            if ((pEm->Sce_flg & SCE_FLG_LOOP_ON) != 0)
            {
                pEm->Routine_1 = DEST_BACK;
                pEm->Routine_2 = SPL_SCE_END;
            }
        }
    }
}

static VOID Spl_sce08(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    register ULONG Idx;    // Subpl_ato row: Id + 0x10 for Id < 0x10, else Id - 0x40

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        Idx = (UINT)pEm->Id;
        Idx = (Idx < 0x10) ? Idx + 0x10 : Idx - 0x40;
        // the do/while(0) keeps this store ahead of the constant load for the Move_no word
        do { *(UINT*)&pEm->Spd_x = -(UINT)Subpl_ato[Idx][0]; } while (0);
        SetMove(pEm, PL_MOT_BACK_ENEMY, 0, PL_HOKAN_NORMAL);
        pEm->Spd_z = 0;
        pEm->Routine_2 = SPL_SCE_PLAY;
    case SPL_SCE_PLAY:
        if (Spl_sce_mv02(pEm, Kan, Seq))
        {
            Flg_on(G.SaveData.Room_flg, (UINT)pEm->Set_flg_no);
            pEm->Routine_1 = DEST_IDLE;
            pEm->Routine_2 = RNO_INIT;
            if ((pEm->Sce_flg & SCE_FLG_LOOP_ON) != 0)
            {
                pEm->Routine_1 = DEST_SBACK;
                pEm->Routine_2 = SPL_SCE_END;
            }
        }
    }
}

static VOID Spl_sce09(register ENEMY_WORK* pEm)
{
    SHORT Pl_walk_mot[3] = { PL_WMOT_WALK, PL_WMOT_WALK_CAUTION, PL_WMOT_WALK_DANGER };    // walk motion numbers; only element 0 is read

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, (SHORT)Pl_walk_mot[0], 0, PL_HOKAN_NORMAL);
        pEm->Routine_2 = SPL_SCE_TURN;
        // fall through
    case SPL_SCE_TURN:
        if (Spl_sce_mv01(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr) != 0)
        {
            Flg_on(G.SaveData.Room_flg, (UINT)pEm->Set_flg_no);
            pEm->Routine_1 = DEST_IDLE;
            pEm->Routine_2 = RNO_INIT;
            if ((pEm->Sce_flg & SCE_FLG_LOOP_ON) != 0)
            {
                pEm->Routine_1 = DEST_TURN;
                pEm->Routine_2 = SPL_SCE_END;
            }
        }
        break;
    }
}

static VOID Spl_sce0a(register ENEMY_WORK* pEm)
{
    Spl_sce_mv04(pEm, (ULONG)pEm->pRoom_kan_t_ptr, (ULONG)pEm->pRoom_seq_t_ptr);
}

static VOID Spl_sce0b(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    Spl_sce_mv04(pEm, Kan, Seq);
}

static VOID Spl_sce0c(register ENEMY_WORK* pEm)
{
    Spl_sce_mv04(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr);
}

static VOID Spl_sce0d(register ENEMY_WORK* pEm)
{
    Spl_sce_mv04(pEm, (ULONG)pEm->pSub1_kan_t_ptr, (ULONG)pEm->pSub1_seq_t_ptr);
}

static VOID Spl_sce_none0e(VOID)
{
}

static VOID Spl_sce_none0f(VOID)
{
}

static VOID Spl_sce_none10(VOID)
{
}

static VOID Spl_sce_none11(VOID)
{
}

static VOID Spl_sce0e(register ENEMY_WORK* pEm)
{
    SHORT Walk_mot[3] = { PL_WMOT_WALK, PL_WMOT_WALK_CAUTION, PL_WMOT_WALK_DANGER };    // walk motion numbers; only element 0 is read

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        if (pEm->Id < PLD_COUNT)
        {
            pEm->Spd_x = (SHORT)Subpl_walk[pEm->Id + PLD_COUNT][0];
        }
        else
        {
            pEm->Spd_x = (SHORT)Subpl_walk[pEm->Id - EMD_40][0];
        }
        pEm->Spd_z = 0;
        SetMove(pEm, (SHORT)Walk_mot[0], 0, PL_HOKAN_NORMAL);
        pEm->Routine_2 = SPL_SCE_TURN;
        // fall through
    case SPL_SCE_TURN:
        if (Spl_sce_mv01(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr) != 0)
        {
            pEm->Routine_2 = SPL_SCE_MOVE;
        }
        break;
    case SPL_SCE_MOVE:
        if (((*(USHORT*)((UCHAR*)&pEm->Sca_info + 2) & SCA_HIT_STAIRS) != 0) && (Sca_hit_stairs(pEm, 0x1C2, (SCA_DATA*)pStairs) != 0))
        {
            return;
        }
        if (!Spl_sce_mv02(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr))
        {
            return;
        }
        Flg_on(G.SaveData.Room_flg, (UINT)pEm->Set_flg_no);
        pEm->Routine_1 = DEST_IDLE;
        pEm->Routine_2 = RNO_INIT;
        if ((pEm->Sce_flg & SCE_FLG_LOOP_ON) == 0)
        {
            return;
        }
        pEm->Routine_1 = PLC_FORWARD_ALT;
        pEm->Routine_2 = SPL_SCE_MOVE;
        break;
    }
}

static VOID Spl_sce_none13(VOID)
{
}

static VOID Spl_sce_none14(VOID)
{
}

static VOID Spl_sce12(register ENEMY_WORK* pEm)
{
    SHORT Walk_mot[3] = { PL_WMOT_WALK, PL_WMOT_WALK_CAUTION, PL_WMOT_WALK_DANGER };    // walk motion numbers; only element 0 is read

    if (pEm->Routine_2 != RNO_INIT)
    {
        if (pEm->Routine_2 != SPL_SCE_PLAY)
        {
            return;
        }
    }
    else
    {
        SetMove(pEm, (SHORT)Walk_mot[0], 0, PL_HOKAN_NORMAL);
        pEm->Routine_2 = SPL_SCE_PLAY;
    }
    if (Spl_sce_mv03(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr) != 0)
    {
        Flg_on(G.SaveData.Room_flg, (UINT)pEm->Set_flg_no);
        pEm->Routine_1 = DEST_IDLE;
        pEm->Routine_2 = RNO_INIT;
        if ((pEm->Sce_flg & SCE_FLG_LOOP_ON) != 0)
        {
            pEm->Routine_1 = DEST_DIR;
            pEm->Routine_2 = SPL_SCE_END;
        }
    }
}

static VOID Spl_sce16(VOID)
{
}

static VOID Spl_sce17(VOID)
{
}

static VOID Spl_sce18(VOID)
{
}

static VOID Spl_sce20(register ENEMY_WORK* pEm)
{
    SVECTOR Sv;                                 // zero offset passed to Esp_call
    UCHAR Em10_pldie00_mot[2] = { 0xF, 0x11 };  // declared but never read
    LONG Rnd_a;                                 // Rnd() result, shifted into the Esp_call angle argument
    LONG Rt;                                    // LONG copy of Routine_2, so the compare is on a signed value

    Rt = pEm->Routine_2;
    if (Rt != SPL_SCE_PLAY)
    {
        if (Rt > SPL_SCE_PLAY) return;
        if (Rt != RNO_INIT) return;
        SetMove(pEm, 13, 0, PL_HOKAN_LONG);
        pEm->Routine_2 = SPL_SCE_PLAY;
        pEm->Timer0 = ANGLE_180;
        pEm->Timer2 = 6;
        pEm->Timer3 = 6;
        pEm->Neck_flg |= NECK_FLG_DISABLE;
    }
    if ((SCHAR)pEm->Timer2 != 0)
    {
        pEm->Timer2--;
        pEm->Pos_y += 0x32;
        if ((SCHAR)pEm->Timer2 != 0) goto after_timer3;
    }
    if (pEm->Timer3 != 0)
    {
        pEm->Timer3--;
        pEm->Pos_y -= 0x32;
    }
after_timer3:
    pEm->Cdir_y += pEm->Timer0;
    Null_pos_set(pEm, (ULONG)pEm->pSub1_kan_t_ptr, (ULONG)pEm->pSub1_seq_t_ptr, JOINT_FWD);
    pEm->Cdir_y = pEm->Cdir_y - pEm->Timer0;
    pEm->Routine_2 += (CHAR)JointMove(pEm, (ULONG)pEm->pSub1_kan_t_ptr, (ULONG)pEm->pSub1_seq_t_ptr, JOINT_FWD, 0x100);
    // pSin_parts_ptr is re-read into a local for each use below
    if (pEm->Move_cnt >= 0x29 && pEm->Move_cnt <= 0x62 && ((pEm->Move_cnt & 1) == 0))
    {
        PARTS_W* pP_ptr = pEm->pSin_parts_ptr;
        Sv.vx = 0;
        Sv.vy = 0;
        Sv.vz = 0;
        EspCall(0x00, 0, 0, (Rnd() << 3) + 0x400, Rnd() << 4, &pP_ptr[8].Workm, &Sv);
    }
    if (pEm->Move_cnt >= 100 && pEm->Move_cnt <= 104)
    {
        {
            PARTS_W* pP_ptr = pEm->pSin_parts_ptr;
            Sv.vx = 0;
            Sv.vy = 0;
            Sv.vz = 0;
            Rnd_a = Rnd();
            EspCall(0x00, 0, 0, ONE, Rnd_a << 4, &pP_ptr[8].Workm, &Sv);
        }
        {
            PARTS_W* pP_ptr = pEm->pSin_parts_ptr;
            Sv.vx = 0;
            Sv.vy = 0;
            Sv.vz = 0;
            Rnd_a = Rnd();
            EspCall(0x00, 0, 0, 0x1400, Rnd_a << 4, &pP_ptr[8].Workm, &Sv);
        }
        {
            PARTS_W* pP_ptr = pEm->pSin_parts_ptr;
            PartsColor(&pP_ptr[8])->Color1 = RGB(64, 0, 0);
            PartsColor(&pP_ptr[8])->Color2 = RGB(48, 32, 32);
            pP_ptr[8].Be_flg |= PARTS_BE_COLOR_PLUS;
        }
        {
            PARTS_W* pP_ptr = pEm->pSin_parts_ptr;
            PartsColor(pP_ptr)->Color1 = RGB(128, 0, 0);
            PartsColor(pP_ptr)->Color2 = RGB(48, 16, 16);
            pP_ptr->Be_flg |= PARTS_BE_COLOR_PLUS;
        }
    }
}

static VOID Spl_sce_mv00(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        pEm->Routine_2 = SPL_SCE_PLAY;
        pEm->Hokan_flg = PL_HOKAN_NORMAL;
        if ((pEm->Sce_flg & SCE_FLG_NO_HOKAN) != 0)
        {
            pEm->Hokan_flg = PL_HOKAN_NONE;
        }
        // fall through
    case SPL_SCE_PLAY:
        if (JointMove(pEm, Kan, Seq, (pEm->Sce_flg & SCE_FLG_REVERSE) / SCE_FLG_REVERSE, 0x200) != 0)
        {
            pEm->Routine_2 = SPL_SCE_END;
            if ((pEm->Sce_flg & SCE_FLG_LOOP_ON) != 0)
            {
                pEm->Routine_2 = SPL_SCE_PLAY;
            }
            pEm->Cdir_y += pEm->Sce_free1;
            break;
        }
        if ((pEm->Sce_flg & SCE_FLG_DOUBLE_SPEED) != 0)
        {
            if (JointMove(pEm, Kan, Seq, (pEm->Sce_flg & SCE_FLG_REVERSE) / SCE_FLG_REVERSE, 0x200) != 0)
            {
                pEm->Routine_2 = SPL_SCE_END;
                if ((pEm->Sce_flg & SCE_FLG_LOOP_ON) != 0)
                {
                    pEm->Routine_2 = SPL_SCE_PLAY;
                }
                pEm->Cdir_y += pEm->Sce_free1;
            }
        }
        pEm->Cdir_y += pEm->Sce_free0;
        break;
    case SPL_SCE_END:
        break;
    }
}

static UCHAR Spl_sce_mv01(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    USHORT lr;  // Snd_se_walk side: PARTS_FOOT_R or _L from SEQ_STEP_FOOT

    if (Goto00_ck(pEm, (INT)pEm->Dest_x, (INT)pEm->Dest_z, 0x15E) != 0)
    {
        Goto00(pEm, (INT)pEm->Dest_x, (INT)pEm->Dest_z, pEm->Sce_free0);
        if (MoveFlag(pEm, SEQ_STEP))
        {
            lr = PartsFootMv(pEm);
            Snd_se_walk(STEP_WALK, lr, pEm);
            G.Room_player_flg |= ROOM_PF_STATE_B;
        }
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
        return 0;
    }
    return 1;
}

static UCHAR Spl_sce_mv02(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    LONG Dx;    // X offset from Dest
    LONG Dz;    // Z offset from Dest
    USHORT lr;  // Snd_se_walk side: PARTS_FOOT_R or _L from SEQ_STEP_FOOT

    // turn rate is Sce_free0, negated when Spd_x is negative; the product is passed as an INT
    Goto00(pEm, (LONG)pEm->Dest_x, (LONG)pEm->Dest_z, (1 - ((USHORT)pEm->Spd_x >> 0xF) * 2) * pEm->Sce_free0);
    Add_speedXZ(pEm, 0);
    if (MoveFlag(pEm, SEQ_STEP))
    {
        if (pEm->Routine_1 == DEST_RUN)
        {
            lr = PartsFootMv(pEm);
            Snd_se_walk(STEP_RUN, lr, pEm);
            G.Room_player_flg |= ROOM_PF_LOUD_STEP;
        }
        else
        {
            lr = PartsFootMv(pEm);
            Snd_se_walk(STEP_WALK, lr, pEm);
            G.Room_player_flg |= ROOM_PF_STATE_B;
        }
    }
    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
    Dx = pEm->Pos_x - (INT)pEm->Dest_x;
    Dz = pEm->Pos_z - (INT)pEm->Dest_z;
    return (SquareRoot0(Dx * Dx + Dz * Dz) < 100) ? 1 : 0;
}

static UCHAR Spl_sce_mv03(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    ULONG Lr;    // Snd_se_walk side: PARTS_FOOT_R or _L

    if (Goto01_ck(pEm, pEm->Dest_x, 0x80) != 0)
    {
        Goto01(pEm, pEm->Dest_x, pEm->Dest_z);
        if (MoveFlag(pEm, SEQ_STEP))
        {
            // two statements keep the instruction form
            Lr = MoveStepFoot(pEm);
            Lr = PartsFoot(Lr);
            Snd_se_walk(STEP_WALK, Lr, pEm);
            G.Room_player_flg |= ROOM_PF_STATE_B;
        }
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
        return 0;
    }
    return 1;
}

static VOID Spl_sce_mv04(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        pEm->Routine_2 = SPL_SCE_PLAY;
        pEm->Hokan_flg = PL_HOKAN_NORMAL;
        if ((pEm->Sce_flg & SCE_FLG_NO_HOKAN) != 0)
        {
            pEm->Hokan_flg = PL_HOKAN_NONE;
        }
        if ((pEm->Sce_flg & SCE_FLG_SPD_INIT) != 0)
        {
            Spd_get(pEm, Kan, Seq, (pEm->Sce_flg & SCE_FLG_REVERSE) / SCE_FLG_REVERSE);
        }
        // fall through
    case SPL_SCE_PLAY:
        if (MoveFlag(pEm, SEQ_STEP))
        {
            Snd_se_walk(STEP_WALK, PartsFootMv(pEm), pEm);
            G.Room_player_flg |= ROOM_PF_STATE_B;
        }
        Spd_get(pEm, Kan, Seq, (pEm->Sce_flg & SCE_FLG_REVERSE) / SCE_FLG_REVERSE);
        if (JointMove(pEm, Kan, Seq, (pEm->Sce_flg & SCE_FLG_REVERSE) / SCE_FLG_REVERSE, 0x200) != 0)
        {
            pEm->Routine_2 = SPL_SCE_END;
            if ((pEm->Sce_flg & SCE_FLG_LOOP_ON) != 0)
            {
                pEm->Routine_2 = SPL_SCE_PLAY;
            }
            pEm->Cdir_y += pEm->Sce_free1;
            Add_speedXYZ(pEm, 0, 0);
        }
        else
        {
            Add_speedXYZ(pEm, 0, 0);
            if ((pEm->Sce_flg & SCE_FLG_DOUBLE_SPEED) != 0)
            {
                if (JointMove(pEm, Kan, Seq, (pEm->Sce_flg & SCE_FLG_REVERSE) / SCE_FLG_REVERSE, 0x200) != 0)
                {
                    pEm->Routine_2 = SPL_SCE_END;
                    if ((pEm->Sce_flg & SCE_FLG_LOOP_ON) != 0)
                    {
                        pEm->Routine_2 = SPL_SCE_PLAY;
                    }
                    pEm->Cdir_y += pEm->Sce_free1;
                }
                Add_speedXYZ(pEm, 0, 0);
            }
            pEm->Cdir_y += pEm->Sce_free0;
        }
        break;
    case SPL_SCE_END:
        break;
    }
}
