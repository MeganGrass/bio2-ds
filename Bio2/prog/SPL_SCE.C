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

#include "DEF\TYPES.H"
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
#include "DEF\SCENARIO.H"
#include "DEF\SPL_TBL.H"

/* dispatch table for pEm->Routine_1 (33 entries). Entries 0x0E-0x11, 0x13 and 0x14 are empty handlers, 0x16-0x1A
    run the Aida movement routines, and 0x1B-0x1F have no handler. Spl_sce0e (entry 0x12) and Spl_sce12 (entry
    0x15) store their own entry number back into Routine_1. */
static CODE_PTR Spl_sce[33] =
{
    &Spl_sce00,            // 0 // MOT_ROOM
    &Spl_sce01,            // 1 // MOT_BASE
    &Spl_sce02,            // 2 // MOT_WEAPON
    &Spl_sce03,            // 3 //
    &Spl_sce04,            // 4 // DEST_WALK
    &Spl_sce05,            // 5 // DEST_RUN
    &Spl_sce06,            // 6 // DEST_IDOL
    &Spl_sce07,            // 7 // DEST_BACK
    &Spl_sce08,            // 8 // DEST_SBACK
    &Spl_sce09,            // 9 // DEST_TURN
    &Spl_sce0a,            // 10 //
    &Spl_sce0b,            // 11 //
    &Spl_sce0c,            // 12 //
    &Spl_sce0d,            // 13 //
    &Spl_sce_none0e,       // 14 //
    &Spl_sce_none0f,       // 15 //
    &Spl_sce_none10,       // 16 //
    &Spl_sce_none11,       // 17 //
    &Spl_sce0e,            // 18 //
    &Spl_sce_none13,       // 19 //
    &Spl_sce_none14,       // 20 // DEST_STOP
    &Spl_sce12,            // 21 // DEST_DIR
    &Aida_mv08,            // 22 //
    &Aida_mv09,            // 23 //
    &Aida_mv08,            // 24 //
    &Aida_mv09,            // 25 //
    &Aida_mv07,            // 26 //
    0,                     // 27 //
    0,                     // 28 //
    0,                     // 29 //
    0,                     // 30 //
    0,                     // 31 //
    &Spl_sce20,            // 32 //
};

VOID Spl_Scenario(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    VECTOR Tv0;    // XZ position target (Sce_free2/Sce_free3) passed to Root_ck

    if (pEm->Id < 0x10)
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
    if (pEm->Id >= 0x10 && pEm->Id <= 0x1F)
    {
        Kan = (ULONG)pEm->pKan_t_ptr;
        Seq = (ULONG)pEm->pSeq_t_ptr;
    }
    // the handler runs unless Sce_flg bits SCE_FLG_SKIP_GATE and SCE_FLG_SKIP_TOGGLE are both set
    if ((pEm->Sce_flg & SCE_FLG_SKIP_GATE) != 0)
    {
        if ((pEm->Sce_flg & SCE_FLG_SKIP_TOGGLE) != 0)
        {
            goto Skip;
        }
    }
    Spl_sce[pEm->Routine_1](pEm, Kan, Seq);
Skip:
    pEm->Sce_flg ^= SCE_FLG_SKIP_TOGGLE;
    if ((pEm->Sce_flg & R_LOCK) != 0)
    {
        Foot_set_pl(pEm, 0, 0);
    }
    if ((pEm->Sce_flg & L_LOCK) != 0)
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
    SHORT Walk_mot[3] = { 0, 3, 6 };    // walk motion numbers; only element 0 is read, as the Move_no

    switch (pEm->Routine_2)
    {
    case 0:
        if (pEm->Id < 0x10)
        {
            pEm->Spd_x = (SHORT)Subpl_walk[pEm->Id + 0x10][0];
        }
        else
        {
            pEm->Spd_x = (SHORT)Subpl_walk[pEm->Id - 0x40][0];
        }
        pEm->Spd_z = 0;
        SET_MOVE(pEm, (SHORT)Walk_mot[0], 0, 7);
        pEm->Routine_2 = 1;
        // fall through
    case 1:
        if (Spl_sce_mv01(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr) != 0)
        {
            pEm->Routine_2 = 2;
        }
        break;
    case 2:
        Oma_Spl_updown_ck(pEm);
        if (!Spl_sce_mv02(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr))
        {
            return;
        }
        Flg_on(G.SaveData.Room_flg, (UINT)pEm->Set_flg_no);
        pEm->Routine_1 = DEST_IDOL;
        pEm->Routine_2 = 0;
        if ((pEm->Sce_flg & SCE_FLG_LOOP_ON) == 0)
        {
            return;
        }
        pEm->Routine_1 = DEST_WALK;
        pEm->Routine_2 = 2;
        break;
    }
}

static VOID Spl_sce05(register ENEMY_WORK* pEm)
{
    // both tables are copied in full; only element 0 of each is ever read
    SHORT Walk_mot[3] = { 0, 3, 6 };    // walk motion numbers; element 0 is the Move_no used
    UCHAR Run_mot[3] = { 1, 4, 7 };     // run motion numbers; element 0 is the Move_no used

    switch (pEm->Routine_2)
    {
    case 0:
        if (pEm->Id < 0x10)
        {
            pEm->Spd_x = (SHORT)Subpl_run[pEm->Id + 0x10][0];
        }
        else
        {
            pEm->Spd_x = (SHORT)Subpl_run[pEm->Id - 0x40][0];
        }
        pEm->Spd_z = 0;
        SET_MOVE(pEm, (SHORT)Walk_mot[0], 0, 7);
        pEm->Routine_2 = 1;
        // fall through
    case 1:
        if (Spl_sce_mv01(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr) != 0)
        {
            SET_MOVE(pEm, Run_mot[0], 0, 7);
            pEm->Routine_2 = 2;
        }
        break;
    case 2:
        Oma_Spl_updown_ck(pEm);
        if (!Spl_sce_mv02(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr))
        {
            return;
        }
        Flg_on(G.SaveData.Room_flg, (UINT)pEm->Set_flg_no);
        pEm->Routine_1 = DEST_IDOL;
        pEm->Routine_2 = 0;
        if ((pEm->Sce_flg & SCE_FLG_LOOP_ON) == 0)
        {
            return;
        }
        pEm->Routine_1 = DEST_RUN;
        pEm->Routine_2 = 2;
        break;
    }
}

static VOID Spl_sce06(register ENEMY_WORK* pEm)
{
    USHORT Pl_taiki_mot[3] = { 2, 5, 8 };    // idle motion numbers; element 0 is the Move_no used

    switch (pEm->Routine_2)
    {
    case 0:
        SET_MOVE(pEm, Pl_taiki_mot[0], 0, 7);
        pEm->Routine_2 = 1;
        // fall through
    case 1:
        Joint_move(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr, JOINT_LATE(JOINT_FWD, 0x200));
    }
}

static VOID Spl_sce07(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    register ULONG Idx;    // Subpl_back row for this enemy Id (0x10 + Id for Id < 0x10, else Id - 0x40)

    switch (pEm->Routine_2)
    {
    case 0:
        Idx = (UINT)pEm->Id;
        Idx = (Idx < 0x10) ? Idx + 0x10 : Idx - 0x40;
        // the do/while(0) keeps this store ahead of the constant load for the Move_no word
        do { pEm->Spd_x = -(SHORT)Subpl_back[Idx][0]; } while (0);
        SET_MOVE(pEm, 0, 0, 7);
        pEm->Spd_z = 0;
        pEm->Routine_2 = 1;
    case 1:
        if (Spl_sce_mv02(pEm, Kan, Seq))
        {
            Flg_on(G.SaveData.Room_flg, (UINT)pEm->Set_flg_no);
            pEm->Routine_1 = DEST_IDOL;
            pEm->Routine_2 = 0;
            if ((pEm->Sce_flg & SCE_FLG_LOOP_ON) != 0)
            {
                pEm->Routine_1 = DEST_BACK;
                pEm->Routine_2 = 2;
            }
        }
    }
}

static VOID Spl_sce08(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    register ULONG Idx;    // Subpl_ato row for this enemy Id (0x10 + Id for Id < 0x10, else Id - 0x40)

    switch (pEm->Routine_2)
    {
    case 0:
        Idx = (UINT)pEm->Id;
        Idx = (Idx < 0x10) ? Idx + 0x10 : Idx - 0x40;
        // the do/while(0) keeps this store ahead of the constant load for the Move_no word
        do { *(UINT*)&pEm->Spd_x = -(UINT)Subpl_ato[Idx][0]; } while (0);
        SET_MOVE(pEm, 1, 0, 7);
        pEm->Spd_z = 0;
        pEm->Routine_2 = 1;
    case 1:
        if (Spl_sce_mv02(pEm, Kan, Seq))
        {
            Flg_on(G.SaveData.Room_flg, (UINT)pEm->Set_flg_no);
            pEm->Routine_1 = DEST_IDOL;
            pEm->Routine_2 = 0;
            if ((pEm->Sce_flg & SCE_FLG_LOOP_ON) != 0)
            {
                pEm->Routine_1 = DEST_SBACK;
                pEm->Routine_2 = 2;
            }
        }
    }
}

static VOID Spl_sce09(register ENEMY_WORK* pEm)
{
    SHORT Pl_walk_mot[3] = { 0, 3, 6 };    // walk motion numbers; element 0 is the Move_no used

    switch (pEm->Routine_2)
    {
    case 0:
        SET_MOVE(pEm, (SHORT)Pl_walk_mot[0], 0, 7);
        pEm->Routine_2 = 1;
        // fall through
    case 1:
        if (Spl_sce_mv01(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr) != 0)
        {
            Flg_on(G.SaveData.Room_flg, (UINT)pEm->Set_flg_no);
            pEm->Routine_1 = DEST_IDOL;
            pEm->Routine_2 = 0;
            if ((pEm->Sce_flg & SCE_FLG_LOOP_ON) != 0)
            {
                pEm->Routine_1 = DEST_TURN;
                pEm->Routine_2 = 2;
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
    SHORT Walk_mot[3] = { 0, 3, 6 };    // walk motion numbers; only element 0 is read, as the Move_no

    switch (pEm->Routine_2)
    {
    case 0:
        if (pEm->Id < 0x10)
        {
            pEm->Spd_x = (SHORT)Subpl_walk[pEm->Id + 0x10][0];
        }
        else
        {
            pEm->Spd_x = (SHORT)Subpl_walk[pEm->Id - 0x40][0];
        }
        pEm->Spd_z = 0;
        SET_MOVE(pEm, (SHORT)Walk_mot[0], 0, 7);
        pEm->Routine_2 = 1;
        // fall through
    case 1:
        if (Spl_sce_mv01(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr) != 0)
        {
            pEm->Routine_2 = 2;
        }
        break;
    case 2:
        if (((*(USHORT*)((UCHAR*)&pEm->Sca_info + 2) & 0x10) != 0) && (Sca_hit_stairs(pEm, 0x1C2, (SCA_DATA*)pStairs) != 0))
        {
            return;
        }
        if (!Spl_sce_mv02(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr))
        {
            return;
        }
        Flg_on(G.SaveData.Room_flg, (UINT)pEm->Set_flg_no);
        pEm->Routine_1 = DEST_IDOL;
        pEm->Routine_2 = 0;
        if ((pEm->Sce_flg & SCE_FLG_LOOP_ON) == 0)
        {
            return;
        }
        pEm->Routine_1 = 0x12;
        pEm->Routine_2 = 2;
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
    SHORT Walk_mot[3] = { 0, 3, 6 };    // walk motion numbers; element 0 is the Move_no used

    if (pEm->Routine_2 != 0)
    {
        if (pEm->Routine_2 != 1)
        {
            return;
        }
    }
    else
    {
        SET_MOVE(pEm, (SHORT)Walk_mot[0], 0, 7);
        pEm->Routine_2 = 1;
    }
    if (Spl_sce_mv03(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr) != 0)
    {
        Flg_on(G.SaveData.Room_flg, (UINT)pEm->Set_flg_no);
        pEm->Routine_1 = DEST_IDOL;
        pEm->Routine_2 = 0;
        if ((pEm->Sce_flg & SCE_FLG_LOOP_ON) != 0)
        {
            pEm->Routine_1 = DEST_DIR;
            pEm->Routine_2 = 2;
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
    LONG Rt;                                    // Routine_2 widened so the compare is signed

    // compares the zero-extended byte as a signed value, hence the LONG copy
    Rt = pEm->Routine_2;
    if (Rt != 1)
    {
        if (Rt > 1) return;
        if (Rt != 0) return;
        SET_MOVE(pEm, 13, 0, 15);
        pEm->Routine_2 = 1;
        pEm->Timer0 = 0x800;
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
    pEm->Routine_2 += (CHAR)Joint_move(pEm, (ULONG)pEm->pSub1_kan_t_ptr, (ULONG)pEm->pSub1_seq_t_ptr, JOINT_LATE(JOINT_FWD, 0x100));
    // pSin_parts_ptr is re-read into a local for every Esp_call/flag update below
    if (pEm->Move_cnt >= 0x29 && pEm->Move_cnt <= 0x62 && ((pEm->Move_cnt & 1) == 0))
    {
        PARTS_W* pP_ptr = pEm->pSin_parts_ptr;  // local alias for the enemy's pSin_parts_ptr
        Sv.vx = 0;
        Sv.vy = 0;
        Sv.vz = 0;
        Esp_call(ESP_BIT(0x00, ESP_TYPE(0, 0), (Rnd() << 3) + 0x400), Rnd() << 4, &pP_ptr[8].Workm, &Sv);
    }
    if (pEm->Move_cnt >= 100 && pEm->Move_cnt <= 104)
    {
        {
            PARTS_W* pP_ptr = pEm->pSin_parts_ptr;  // local alias for the enemy's pSin_parts_ptr
            Sv.vx = 0;
            Sv.vy = 0;
            Sv.vz = 0;
            Rnd_a = Rnd();
            Esp_call(ESP_BIT(0x00, ESP_TYPE(0, 0), 0x1000), Rnd_a << 4, &pP_ptr[8].Workm, &Sv);
        }
        {
            PARTS_W* pP_ptr = pEm->pSin_parts_ptr;  // local alias for the enemy's pSin_parts_ptr
            Sv.vx = 0;
            Sv.vy = 0;
            Sv.vz = 0;
            Rnd_a = Rnd();
            Esp_call(ESP_BIT(0x00, ESP_TYPE(0, 0), 0x1400), Rnd_a << 4, &pP_ptr[8].Workm, &Sv);
        }
        {
            PARTS_W* pP_ptr = pEm->pSin_parts_ptr;  // local alias for the enemy's pSin_parts_ptr
            *(ULONG*)&pP_ptr[8].Free[0] = 0x40;
            *(ULONG*)&pP_ptr[8].Free[2] = 0x00202030;
            pP_ptr[8].Be_flg |= 0x80;
        }
        {
            PARTS_W* pP_ptr = pEm->pSin_parts_ptr;  // local alias for the enemy's pSin_parts_ptr
            *(ULONG*)&pP_ptr->Free[0] = 0x80;
            *(ULONG*)&pP_ptr->Free[2] = 0x00101030;
            pP_ptr->Be_flg |= 0x80;
        }
    }
}

static VOID Spl_sce_mv00(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    // bit M_R of Sce_flg selects the Joint_move direction (JOINT_FWD / JOINT_REV)
    switch (pEm->Routine_2)
    {
    case 0:
        pEm->Routine_2 = 1;
        pEm->Hokan_flg = 7;
        if ((pEm->Sce_flg & H_N) != 0)
        {
            pEm->Hokan_flg = 0;
        }
        // fall through
    case 1:
        if (Joint_move(pEm, Kan, Seq, JOINT_LATE((pEm->Sce_flg & M_R) / M_R, 0x200)) != 0)
        {
            pEm->Routine_2 = 2;
            if ((pEm->Sce_flg & SCE_FLG_LOOP_ON) != 0)
            {
                pEm->Routine_2 = 1;
            }
            pEm->Cdir_y += pEm->Sce_free1;
            break;
        }
        if ((pEm->Sce_flg & M_Q) != 0)
        {
            if (Joint_move(pEm, Kan, Seq, JOINT_LATE((pEm->Sce_flg & M_R) / M_R, 0x200)) != 0)
            {
                pEm->Routine_2 = 2;
                if ((pEm->Sce_flg & SCE_FLG_LOOP_ON) != 0)
                {
                    pEm->Routine_2 = 1;
                }
                pEm->Cdir_y += pEm->Sce_free1;
            }
        }
        pEm->Cdir_y += pEm->Sce_free0;
        break;
    case 2:
        break;
    }
}

static UCHAR Spl_sce_mv01(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    // footstep side for Snd_se_walk: 4 for one foot, 7 for the other, from bit 0x2000 of the current sequence word
    USHORT lr;  // foot-sound selector taken from the sequence word

    if (Goto00_ck(pEm, (INT)pEm->Dest_x, (INT)pEm->Dest_z, 0x15E) != 0)
    {
        Goto00(pEm, (INT)pEm->Dest_x, (INT)pEm->Dest_z, pEm->Sce_free0);
        if ((*pEm->pNow_seq & 0x4000) != 0)
        {
            lr = ((*pEm->pNow_seq & 0x2000) >> 0xD) * 3 + 4;
            Snd_se_walk(0, lr, pEm);
            G.Room_player_flg |= 2;
        }
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x200));
        return 0;
    }
    return 1;
}

static UCHAR Spl_sce_mv02(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    LONG Dx;    // X distance from the destination
    LONG Dz;    // Z distance from the destination
    // footstep side for Snd_se_walk: 4 for one foot, 7 for the other, from bit 0x2000 of the current sequence word
    USHORT lr;  // foot-sound selector taken from the sequence word

    // turn rate is Sce_free0, negated when Spd_x is negative; Goto00 takes an INT Add_dir in this file, so the
    // product is passed unnarrowed
    Goto00(pEm, (LONG)pEm->Dest_x, (LONG)pEm->Dest_z, (1 - ((USHORT)pEm->Spd_x >> 0xF) * 2) * pEm->Sce_free0);
    Add_speedXZ(pEm, 0);
    if ((*pEm->pNow_seq & 0x4000) != 0)
    {
        if (pEm->Routine_1 == DEST_RUN)
        {
            lr = ((*pEm->pNow_seq & 0x2000) >> 0xD) * 3 + 4;
            Snd_se_walk(1, lr, pEm);
            G.Room_player_flg |= 4;
        }
        else
        {
            lr = ((*pEm->pNow_seq & 0x2000) >> 0xD) * 3 + 4;
            Snd_se_walk(0, lr, pEm);
            G.Room_player_flg |= 2;
        }
    }
    Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x200));
    Dx = pEm->Pos_x - (INT)pEm->Dest_x;
    Dz = pEm->Pos_z - (INT)pEm->Dest_z;
    return (SquareRoot0(Dx * Dx + Dz * Dz) < 100) ? 1 : 0;
}

static UCHAR Spl_sce_mv03(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    ULONG Lr;    // footstep side argument for Snd_se_walk (4 or 7)

    if (Goto01_ck(pEm, pEm->Dest_x, 0x80) != 0)
    {
        Goto01(pEm, pEm->Dest_x, pEm->Dest_z);
        if ((*pEm->pNow_seq & 0x4000) != 0)
        {
            // footstep side (bit 0x2000 of the sequence word) times three plus four; kept as two statements
            // rather than one expression to preserve the exact instruction form
            Lr = (*pEm->pNow_seq & 0x2000) >> 0xD;
            Lr = Lr * 3 + 4;
            Snd_se_walk(0, Lr, pEm);
            G.Room_player_flg |= 2;
        }
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x200));
        return 0;
    }
    return 1;
}

static VOID Spl_sce_mv04(register ENEMY_WORK* pEm, register ULONG Kan, register ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case 0:
        pEm->Routine_2 = 1;
        pEm->Hokan_flg = 7;
        if ((pEm->Sce_flg & H_N) != 0)
        {
            pEm->Hokan_flg = 0;
        }
        if ((pEm->Sce_flg & SCE_FLG_SPD_INIT) != 0)
        {
            Spd_get(pEm, Kan, Seq, (pEm->Sce_flg & M_R) / M_R);
        }
        // fall through
    case 1:
        if ((*pEm->pNow_seq & 0x4000) != 0)
        {
            Snd_se_walk(0, ((*pEm->pNow_seq & 0x2000) >> 13) * 3 + 4, pEm);
            G.Room_player_flg |= 2;
        }
        Spd_get(pEm, Kan, Seq, (pEm->Sce_flg & M_R) / M_R);
        if (Joint_move(pEm, Kan, Seq, JOINT_LATE((pEm->Sce_flg & M_R) / M_R, 0x200)) != 0)
        {
            pEm->Routine_2 = 2;
            if ((pEm->Sce_flg & SCE_FLG_LOOP_ON) != 0)
            {
                pEm->Routine_2 = 1;
            }
            pEm->Cdir_y += pEm->Sce_free1;
            Add_speedXYZ(pEm, 0, 0);
        }
        else
        {
            Add_speedXYZ(pEm, 0, 0);
            if ((pEm->Sce_flg & M_Q) != 0)
            {
                if (Joint_move(pEm, Kan, Seq, JOINT_LATE((pEm->Sce_flg & M_R) / M_R, 0x200)) != 0)
                {
                    pEm->Routine_2 = 2;
                    if ((pEm->Sce_flg & SCE_FLG_LOOP_ON) != 0)
                    {
                        pEm->Routine_2 = 1;
                    }
                    pEm->Cdir_y += pEm->Sce_free1;
                }
                Add_speedXYZ(pEm, 0, 0);
            }
            pEm->Cdir_y += pEm->Sce_free0;
        }
        break;
    case 2:
        break;
    }
}
