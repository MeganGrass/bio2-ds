/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\EM27.C
 */

#define EM_SUB_TU_RND_ALT_DECL      // EM_SUB.H: declarations the matching build needs
#define EM_SUB_TU_GOTO00_ALT_DECL   // EM_SUB.H: declarations the matching build needs
#include "EM27.H"
#include "EM_SUB.H"
#include "ESP.H"
#include "JOINT.H"
#include "MAIN.H"
#include "OBA.H"
#include "PAD.H"
#include "ROOT_CK.H"
#include "SCA.H"
#include "SCE1.H"
#include "SND.H"
#include "MATRIX.H"
#include "EM\EM_BE.H"
#include "FLAG\FLAG_ROOM_EM.H"
#include "FLAG\FLAG_ROOM_PL.H"
#include "FLAG\FLAG_STOP.H"
#include "FLAG\FLAG_SYSTEM.H"
#include "ITEM\ITEM.H"
#include "INPUT\PAD_DEF.H"
#include "PL\PL_BE.H"
#include "PL\PL_ID.H"

#define EF  ((EM27_FREE*)EmFree(pEm))        // this enemy's EM27_FREE
#define S8(x)   (*(SCHAR*)&(x))              // x as a signed byte

static USHORT Em23_life = 0x12C;         // Em23 life; not read here
static USHORT Em23_life_easy = 0x12C;    // Em23 life, easy-mode name; not read here

// Em2a life by Type & 0xF; not read here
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

// Em2a life, easy-mode name; not read here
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
static USHORT Em2b_life = 0xFA;          // Em2b life; not read here
static USHORT Em2b_life_easy = 0xC8;     // Em2b life, easy-mode name; not read here

static USHORT Em23_life_flg40 = 0xF0;         // Em23 life with SYS_WESTERN_VER; not read here
static USHORT Em23_life_easy_flg40 = 0xF0;    // Em23 life, easy-mode name, SYS_WESTERN_VER; not read here

// Em2a life with SYS_WESTERN_VER; not read here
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

// Em2a life, easy-mode name, SYS_WESTERN_VER; not read here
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
static USHORT Em2b_life_flg40 = 0xFA;         // Em2b life with SYS_WESTERN_VER; not read here
static USHORT Em2b_life_easy_flg40 = 0xC8;    // Em2b life, easy-mode name, SYS_WESTERN_VER; not read here

// top-level routines, indexed by Routine_0; entries 5 and 6 are null
static CODE_PTR Em27_routine_0[8] =
{
    &Em27_Init,     // EM_R0_INIT //
    &Em27_Move,     // EM_R0_MOVE //
    &Em27_Damage,   // EM_R0_DAMAGE //
    &Em27_Die,      // EM_R0_DIE //
    &Em27_Scenario, // EM_R0_SCENARIO //
    0,              // 5 //
    0,              // 6 //
    &Em27_Dead      // EM_R0_DEAD //
};

// per-Type movement; empty
static CODE_PTR Em27_Move_type[] = { };

// branch checks, indexed by Routine_1
static CODE_PTR Em27_mv_br_type00[8] =
{
    &Em27_mv00_br,  // EM27_R1_IDLE //
    &Em27_mv01_br,  // EM27_R1_CRAWL //
    &Em27_mv02_br,  // EM27_R1_LEAP //
    &Em27_mv03_br,  // EM27_R1_RIDE //
    &Em27_mv04_br,  // EM27_R1_GRAB //
    &Em27_mv05_br,  // EM27_R1_APPROACH //
    &Em27_mv06_br,  // EM27_R1_EMERGE //
    &Em27_mv07_br   // EM27_R1_WAIT //
};

// movement routines, indexed by Routine_1
static CODE_PTR Em27_mv_type00[8] =
{
    &Em27_mv00, // EM27_R1_IDLE //
    &Em27_mv01, // EM27_R1_CRAWL //
    &Em27_mv02, // EM27_R1_LEAP //
    &Em27_mv03, // EM27_R1_RIDE //
    &Em27_mv04, // EM27_R1_GRAB //
    &Em27_mv05, // EM27_R1_APPROACH //
    &Em27_mv06, // EM27_R1_EMERGE //
    &Em27_mv07  // EM27_R1_WAIT //
};

// death routines, indexed by Routine_1 - 1; all the same routine
static CODE_PTR Em27_die[18] =
{
    &Em27_die00,     // 0 //
    &Em27_die00,     // 1 //
    &Em27_die00,     // 2 //
    &Em27_die00,     // 3 //
    &Em27_die00,     // 4 //
    &Em27_die00,     // 5 //
    &Em27_die00,     // 6 //
    &Em27_die00,     // 7 //
    &Em27_die00,     // 8 //
    &Em27_die00,     // 9 //
    &Em27_die00,     // 10 //
    &Em27_die00,     // 11 //
    &Em27_die00,     // 12 //
    &Em27_die00,     // 13 //
    &Em27_die00,     // 14 //
    &Em27_die00,     // 15 //
    &Em27_die00,     // 16 //
    &Em27_die00      // 17 //
};

// player-side handlers while grabbed, indexed by Routine_1
static CODE_PTR Pldamage_Em27_tbl[1] =
{
    &Em27_pldm00    // PL_R1_EMDM_0 //
};

// player-side death handlers, indexed by Routine_1; empty
static CODE_PTR Pldie_Em27_tbl[] = { };

VOID EM_MAIN(ENEMY_WORK* pEm)
{
    SVECTOR Sv;    // unused; reserves a stack slot

    Root_ck(pEm, &G.Player.Pos_x, 0, 0);

    if (!StopFlag(STOP_EM))
    {
        if (pEm->Damage_cnt & DAMAGE_CNT_MASK)
        {
            pEm->Damage_cnt--;
        }

        Em27_routine_0[pEm->Routine_0](pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr);

        // facing history shift; Drf_4 is copied out and straight back, Drf_5 is skipped
        EF->Drf_0 = EF->Drf_1;
        EF->Drf_1 = EF->Drf_2;
        EF->Drf_2 = EF->Drf_3;
        EF->Drf_3 = EF->Drf_4;
        EF->Drf_4 = EF->Drf_3;
        EF->Drf_3 = EF->Drf_6;
        EF->Drf_6 = EF->Drf_7;
        EF->Drf_7 = pEm->Cdir_y;

        Em_seq_sound(pEm);

        Oba_set_ofs(pEm, &pEm->Pos_x);
        Sca_ck_em(pEm, SCA_EM);
    }
}

static VOID Em27_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;    // part being set up
    SVECTOR Sv;                  // offset from part 4 of G.pEnemy[2]
    SVECTOR Sv1;                 // unused; reserves a stack slot
    register ULONG i;
    MATRIX M;                    // unused; reserves a stack slot

    *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM27_R1_IDLE, RNO_INIT);

    pEm->Damage_flg = 0;
    pEm->Sce_flg = SCE_FLG_CLEAR;
    pEm->Down_cnt = 0;
    pEm->Damage_cnt = DAMAGE_CNT_NONE;

    pEm->Spd_x = 0x96;

    pEm->Life = (Rnd() & 1) + 1;

    pEm->Neck_flg = 0;
    pEm->Neck_no = 0;
    pEm->Spd_x = 0x50;

    pEm->Be_flg |= EM_BE_EFF_CLUT_LO;

    EF->Etc_flg = 0;

    pEm->Type |= EM_TYPE_LOW_PRIO_FLG;

    pEm->nOba = 1;
    pEm->Atd[0].Ofs_x = 0;
    pEm->Atd[0].Ofs_y = -200;
    pEm->Atd[0].Ofs_z = 0;
    pEm->Atd[0].At_w = 200;
    pEm->Atd[0].At_h = 200;
    pEm->Atd[0].At_d = 200;
    pEm->Atd[0].W = 200;
    pEm->Atd[0].D = 200;
    pEm->nOba = 1;
    pEm->Be_flg |= EM_BE_DYING;

    pEm->Eff_at_r = 300;

    pEm->Be_flg |= EM_BE_HIT_PART0;

    SetMove(pEm, 0, 0, 0);

    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);

    Kage_work_set(&pEm->pKage_work, 0, 0x12C0190, 0, &pEm->pSin_parts_ptr->Workm.t[0]);

    if (!(pEm->Type & EM_TYPE_SUB_MASK))
    {
        pEm->Be_flg &= ~EM_BE_HIT_PART0;
        pEm->Type |= EM_TYPE_SCE_FLG;
        pEm->nOba = 0;
        ((KAGE_WORK*)pEm->pKage_work)->Be_flg |= 8;

        i = 10;
        pP_ptr = pEm->pSin_parts_ptr;
        do
        {
            pP_ptr->Be_flg |= EM27_PARTS_BE_HIDDEN;
            pP_ptr++;
        }
        while (--i);
    }

    if ((pEm->Type & EM_TYPE_SUB_MASK) == TYPE_27_RIDE)
    {
        pEm->Routine_1 = EM27_R1_RIDE;
        pEm->Routine_2 = RNO_INIT;
        G.pEnemy[2]->pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
        G.pEnemy[2]->pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
        pEm->Be_flg &= ~EM_BE_HIT_PART0;
        pEm->Type |= EM_TYPE_SCE_FLG;
        pEm->nOba = 0;
        ((KAGE_WORK*)pEm->pKage_work)->Be_flg |= 8;
        pP_ptr = pEm->pSin_parts_ptr;
        i = 10;
        do
        {
            Texture_Move(&pP_ptr->Attribute, pEm->Tpage, 0x800000, pEm->Clut + 0x1E0);

            pP_ptr->Be_flg |= EM27_PARTS_BE_HIDDEN;
            pP_ptr++;
        }
        while (--i);
    }

    if ((pEm->Type & EM_TYPE_SUB_MASK) == TYPE_27_EMERGE)
    {
        pEm->Routine_1 = EM27_R1_EMERGE;
        pEm->Be_flg &= ~EM_BE_HIT_PART0;
        pP_ptr = pEm->pSin_parts_ptr + 4;
        pP_ptr->Be_flg |= EM27_PARTS_BE_HIDDEN;
        pP_ptr = pEm->pSin_parts_ptr + 5;
        pP_ptr->Be_flg |= EM27_PARTS_BE_HIDDEN;
        pP_ptr = pEm->pSin_parts_ptr + 6;
        pP_ptr->Be_flg |= EM27_PARTS_BE_HIDDEN;
        pP_ptr = pEm->pSin_parts_ptr + 7;
        pP_ptr->Be_flg |= EM27_PARTS_BE_HIDDEN;
        pP_ptr = pEm->pSin_parts_ptr + 8;
        pP_ptr->Be_flg |= EM27_PARTS_BE_HIDDEN;
        pP_ptr = pEm->pSin_parts_ptr + 9;
        pP_ptr->Be_flg |= EM27_PARTS_BE_HIDDEN;
        pP_ptr = pEm->pSin_parts_ptr + 1;
        pP_ptr->Be_flg |= EM27_PARTS_BE_HIDDEN;
        pP_ptr = G.pEnemy[2]->pSin_parts_ptr;
        Sv.vx = 0;
        Sv.vy = 50;
        Sv.vz = 0;
        ApplyMatrixSV(&pP_ptr[4].Workm, &Sv, &Sv);
        pEm->Pos_x = Sv.vx + pP_ptr[4].Workm.t[0];
        pEm->Pos_y = Sv.vy + pP_ptr[4].Workm.t[1];
        pEm->Pos_z = Sv.vz + pP_ptr[4].Workm.t[2];
        pEm->Be_flg |= EM_BE_JOINT_EXTRA;
        pEm->Size = 0x800;
        pEm->Damage_cnt = DAMAGE_CNT_HOLD;
    }

    if ((pEm->Type & EM_TYPE_SUB_MASK) == TYPE_27_CRAWL)
    {
        pEm->Routine_1 = EM27_R1_CRAWL;
        pEm->Life = (Rnd() & 1) + 2;
    }

    G.pPldamage_Em[pEm->Id - PLD_COUNT] = PLDAMEGE_EM;
    G.pPldie_Em[pEm->Id - PLD_COUNT] = PLDIE_EM;
}

static VOID Em27_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Em27_Move_type00(pEm, Kan, Seq);
}

static VOID Em27_Move_type00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Em27_mv_br_type00[pEm->Routine_1](pEm);

    Em27_mv_type00[pEm->Routine_1](pEm, Kan, Seq);
}

static VOID Em27_mv00_br(ENEMY_WORK* pEm)
{
}

static VOID Em27_mv00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
}

static VOID Em27_mv01_br(ENEMY_WORK* pEm)
{
    register ULONG LL;    // distance to the player (L_pl)
    SHORT Ck;             // Goto00_ck result: 0 when the player is within 0x80 of the facing

    LL = pEm->L_pl;

    Ck = Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x80);

    if (LL < 3000 && !Ck)
    {
        *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM27_R1_LEAP, RNO_INIT);
    }
}

static VOID Em27_mv01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register SHORT Add;    // Goto00_ck result toward Dest_x/Dest_z; the sign is the turn side
    SVECTOR Sv;            // forward speed vector
    SVECTOR Sv1;           // Sv rotated by the Drf_0 heading, added to the position
    MATRIX M;              // rotation by the Drf_0 heading

    if (pEm->L_pl < 400 && (G.Room_player_flg & (ROOM_PF_STATE_B | ROOM_PF_LOUD_STEP)))
    {
        *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_DIE, ITEM_01, EM27_DIE_SLIDE);
        pEm->Damage_no = 0;
        pEm->Spd_x = 0;
        EspCall(0x00, 0, 1, 0x1FA0, Rnd() << 4, (MATRIX*)pEm->M, 0);
        EspCall(0x00, 0, 1, 0x17D0, Rnd() << 4, (MATRIX*)pEm->M, 0);
        EspCall(0x00, 0, 1, 0x17D0, Rnd() << 4, (MATRIX*)pEm->M, 0);
        SetMove(pEm, 9, Rnd() & 7, 0);
        pEm->Timer0 = 0;
        Pad_vib_set0(1, 0);
        Pad_vib_set1(5, 80, 0);
        return;
    }

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, 0, 0, 15);
        pEm->Routine_2 = EM27_CRAWL_LOOP;

        pEm->Spd_y = 0;
        pEm->Spd_z = 0;

        pEm->Timer1 = 0;
        pEm->Timer2 = 0;
        pEm->Timer0 = (Rnd() & 0x1F) + 20;

    case EM27_CRAWL_LOOP:
        pEm->Spd_x -= 10;
        if (pEm->Spd_x < 30)
        {
            pEm->Spd_x = 30;
        }
        if (pEm->Spd_x > 120)
        {
            pEm->Spd_x -= 30;
        }

        {
            CHAR _t2 = pEm->Timer2;    // the decrement is stored before the test

            pEm->Timer2 = _t2 - 1;
            if (!_t2)
            {
                pEm->Timer2 = (Rnd() & 0xF) + 10;
                pEm->Timer3 = (SCHAR)pEm->Timer2 >> 1;
            }
        }

        if ((SCHAR)pEm->Timer2 > pEm->Timer3)
        {
            pEm->Spd_x += (SCHAR)pEm->Timer2 * 3;
        }
        else
        {
            pEm->Spd_x -= 20;
        }

        Add = Goto00_ck(pEm, pEm->Dest_x, pEm->Dest_z, 0x10);

        if (!(Rnd() & 3))
        {
            Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, -((Rnd() & 1) << 5));
        }

        if (Add > 0)
        {
            pEm->Timer1 += 4;
            if (pEm->Timer1 < -0x40)
            {
                pEm->Timer1 += 8;
            }

            if (pEm->Timer1 < -0x80)
            {
                pEm->Timer1 += 16;
            }

            if (pEm->Timer1 < -0x100)
            {
                pEm->Timer1 += 16;
            }
        }
        if (Add < 0)
        {
            // not a mirror of the branch above: the first test is > -0x40, so the extra -8 applies near zero too
            pEm->Timer1 -= 4;
            if (pEm->Timer1 > -0x40)
            {
                pEm->Timer1 -= 8;
            }

            if (pEm->Timer1 > 0x80)
            {
                pEm->Timer1 -= 16;
            }

            if (pEm->Timer1 > 0x100)
            {
                pEm->Timer1 -= 16;
            }
        }

        pEm->Cdir_y += pEm->Timer1;

        Sv.vx = 0;
        Sv.vy = EF->Drf_0;
        Sv.vz = 0;
        RotMatrix(&Sv, &M);
        Sv.vx = pEm->Spd_x;
        Sv.vy = 0;
        Sv.vz = 0;
        ApplyMatrixSV(&M, &Sv, &Sv1);
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
        pEm->Pos_x += Sv1.vx;
        pEm->Pos_z += Sv1.vz;

        if (pEm->Timer0)
        {
            pEm->Timer0--;
        }

        if (!pEm->Timer0)
        {
            if (Rnd() & 1)
            {
                *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM27_R1_APPROACH, RNO_INIT);
                if (Rnd() & 1)
                {
                    *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM27_R1_WAIT, RNO_INIT);
                }
            }

            pEm->Timer0 = (Rnd() & 0x1F) + 20;
        }
    }
}

static VOID Em27_mv02_br(ENEMY_WORK* pEm)
{
}

static VOID Em27_mv02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, 2, 0, 3);
        pEm->Routine_2 = EM27_LEAP_AIR;
        pEm->Spd_y = -180;
        pEm->Spd_x += 200;
        if (pEm->Spd_x > 300)
        {
            pEm->Spd_x = 300;
        }
        pEm->Timer0 = 0;
        pEm->Timer1 = 0;

    case EM27_LEAP_AIR:
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x28);
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
        Add_speedXYZ(pEm, 0, 0);

        pEm->Spd_y += pEm->Timer0 * 15;
        if (pEm->Spd_y > 0 && !pEm->Timer1)
        {
            pEm->Timer1 = 1;
            SetMove(pEm, 3, 0, 7);
        }
        pEm->Timer0++;
        if (pEm->Pos_y > pEm->Ground)
        {
            pEm->Pos_y = pEm->Ground;
            pEm->Spd_x -= 150;
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM27_R1_CRAWL, RNO_INIT);
            if (Rnd() & 1)
            {
                *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM27_R1_WAIT, RNO_INIT);
            }
        }

        if (pEm->L_pl < 700 && !G.Player.Damage_cnt)
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM27_R1_GRAB, RNO_INIT);
        }
    }
}

static VOID Em27_mv03_br(ENEMY_WORK* pEm)
{
}

static VOID Em27_mv03(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    SVECTOR Sv0;    // offset from part 0 of G.pEnemy[2], rotated by its Workm
    SVECTOR Sv;     // forward speed vector
    SVECTOR Sv1;    // Sv rotated by the Drf_0 heading, added to the position
    UCHAR Em27_mv03_tbl[8] =    // Move_no choices, picked with Rnd() & 7
    {
        4,  // 0 //
        4,  // 1 //
        5,  // 2 //
        4,  // 3 //
        5,  // 4 //
        5,  // 5 //
        4,  // 6 //
        5   // 7 //
    };
    register PARTS_W* pP_ptr;    // part being changed
    register ULONG i;
    MATRIX M;                    // rotation by the Drf_0 heading

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, 4, 0, 7);
        pEm->Routine_2 = EM27_RIDE_START;
        pEm->Timer0 = 5;

    case EM27_RIDE_START:
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);

        if (pEm->Sce_free0 & 1)
        {
            G.pEnemy[2]->Routine_0 = EM27_HOST_R0_SCENARIO;
            G.pEnemy[2]->Routine_1 = RNO_INIT;
            G.pEnemy[2]->Routine_2 = RNO_INIT;
            pEm->Routine_2 = EM27_RIDE_CLING;

            pP_ptr = pEm->pSin_parts_ptr + 5;
            pP_ptr->Be_flg &= ~EM27_PARTS_BE_HIDDEN;
            pP_ptr = pEm->pSin_parts_ptr + 6;
            pP_ptr->Be_flg &= ~EM27_PARTS_BE_HIDDEN;
            pP_ptr = pEm->pSin_parts_ptr + 7;
            pP_ptr->Be_flg &= ~EM27_PARTS_BE_HIDDEN;
            pP_ptr = pEm->pSin_parts_ptr + 8;
            pP_ptr->Be_flg &= ~EM27_PARTS_BE_HIDDEN;
            pP_ptr = pEm->pSin_parts_ptr + 9;
            pP_ptr->Be_flg &= ~EM27_PARTS_BE_HIDDEN;
        }

        break;

    case EM27_RIDE_CLING:
        if ((USHORT)pEm->Timer0-- == 0)
        {
            pEm->Move_no = Em27_mv03_tbl[Rnd() & 7];
            pEm->Hokan_flg = 7;
            pEm->Timer0 = (Rnd() & 7) + 8;

            pP_ptr = pEm->pSin_parts_ptr + 4;
            EspCall(0x00, 1, 0, 0x7D0, pEm->Cdir_y, &pP_ptr->Workm, 0);
        }
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);

        Sv0.vx = 0;
        Sv0.vy = -400;
        Sv0.vz = -200;
        ApplyMatrixSV(&G.pEnemy[2]->pSin_parts_ptr->Workm, &Sv0, &Sv0);

        pEm->Pos_x = Sv0.vx + G.pEnemy[2]->pSin_parts_ptr->Workm.t[0];
        pEm->Pos_y = Sv0.vy + G.pEnemy[2]->pSin_parts_ptr->Workm.t[1];
        pEm->Pos_z = Sv0.vz + G.pEnemy[2]->pSin_parts_ptr->Workm.t[2];

        pEm->Cdir_y = G.pEnemy[2]->Cdir_y;

        break;

    case EM27_RIDE_HIDE:
        pP_ptr = pEm->pSin_parts_ptr + 5;
        pP_ptr->Be_flg |= EM27_PARTS_BE_HIDDEN;
        pP_ptr = pEm->pSin_parts_ptr + 6;
        pP_ptr->Be_flg |= EM27_PARTS_BE_HIDDEN;
        pP_ptr = pEm->pSin_parts_ptr + 7;
        pP_ptr->Be_flg |= EM27_PARTS_BE_HIDDEN;
        pP_ptr = pEm->pSin_parts_ptr + 8;
        pP_ptr->Be_flg |= EM27_PARTS_BE_HIDDEN;
        pP_ptr = pEm->pSin_parts_ptr + 9;
        pP_ptr->Be_flg |= EM27_PARTS_BE_HIDDEN;
        pEm->Routine_2 = EM27_RIDE_HIDDEN;
        SetMove(pEm, 0, 0, 0);
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);

        break;

    case EM27_RIDE_SHOW:
        pEm->Routine_2 = EM27_RIDE_CLIMB;
        SetMove(pEm, 6, 0, 7);
        pEm->Timer0 = 0;
        pEm->Timer1 = 0;
        pP_ptr = pEm->pSin_parts_ptr;
        i = 10;
        do
        {
            pP_ptr->Be_flg &= ~EM27_PARTS_BE_HIDDEN;
            pP_ptr++;
        }
        while (--i);
        pP_ptr = pEm->pSin_parts_ptr;
        EspCall(0x00, 2, 0, 0xFA0, pEm->Cdir_y, &pP_ptr->Workm, 0);

    case EM27_RIDE_CLIMB:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200))
        {
            SetMove(pEm, 14, 0, 7);

            pEm->Routine_2 = EM27_RIDE_LEAP_INIT;
        }

        pEm->Timer0 += pEm->Spd_x;
        pEm->Timer1 += pEm->Spd_y;
        Sv0.vx = pEm->Timer0 + 100;
        Sv0.vy = pEm->Timer1;
        Sv0.vz = -100;
        ApplyMatrixSV(&G.pEnemy[2]->pSin_parts_ptr->Workm, &Sv0, &Sv0);

        pEm->Pos_x = Sv0.vx + G.pEnemy[2]->pSin_parts_ptr->Workm.t[0];
        pEm->Pos_y = Sv0.vy + G.pEnemy[2]->pSin_parts_ptr->Workm.t[1];
        pEm->Pos_z = Sv0.vz + G.pEnemy[2]->pSin_parts_ptr->Workm.t[2];

        pEm->Cdir_y = G.pEnemy[2]->Cdir_y;

        break;

    case EM27_RIDE_HOLD:
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
        Sv0.vx = pEm->Timer0 + 100;
        Sv0.vy = pEm->Timer1;
        Sv0.vz = -100;
        ApplyMatrixSV(&G.pEnemy[2]->pSin_parts_ptr->Workm, &Sv0, &Sv0);

        pEm->Pos_x = Sv0.vx + G.pEnemy[2]->pSin_parts_ptr->Workm.t[0];
        pEm->Pos_y = Sv0.vy + G.pEnemy[2]->pSin_parts_ptr->Workm.t[1];
        pEm->Pos_z = Sv0.vz + G.pEnemy[2]->pSin_parts_ptr->Workm.t[2];

        pEm->Cdir_y = G.pEnemy[2]->Cdir_y;
        break;

    case EM27_RIDE_LEAP_INIT:
        pEm->Spd_y = 100;
        pEm->Spd_x = 300;
        pEm->Spd_z = 0;
        pEm->Timer0 = 0;
        pEm->Routine_2 = EM27_RIDE_LEAP_AIR;
        SetMove(pEm, 3, 0, 7);

        pP_ptr = pEm->pSin_parts_ptr;
        EspCall(0x00, 1, 0, 0xFA0, pEm->Cdir_y, &pP_ptr->Workm, 0);
        EspCall(0x00, 0, 0, 0x1388, pEm->Cdir_y, &pP_ptr->Workm, 0);

    case EM27_RIDE_LEAP_AIR:
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
        Add_speedXYZ(pEm, 0, 0);

        pEm->Spd_y += pEm->Timer0 * 15;
        pEm->Timer0++;
        if (pEm->Pos_y > pEm->Ground)
        {
            pEm->Pos_y = pEm->Ground;
            pEm->Routine_2 = EM27_RIDE_CRAWL_INIT;
        }
        break;

    case EM27_RIDE_CRAWL_INIT:
        SetMove(pEm, 0, 0, 15);
        pEm->Routine_2 = EM27_RIDE_CRAWL;

        pEm->Spd_x = 80;
        pEm->Spd_y = 0;
        pEm->Spd_z = 0;

        pEm->Timer1 = 0;
        pEm->Timer2 = 0;
        pEm->Timer0 = (Rnd() & 0x1F) + 20;

    case EM27_RIDE_CRAWL:
        Goto00(pEm, pEm->Sce_free0, pEm->Sce_free1, 0x10);

        if (pEm->Spd_x < 60)
        {
            pEm->Spd_x = 60;
        }
        if (pEm->Spd_x > 150)
        {
            pEm->Spd_x -= 30;
        }

        {
            CHAR _t2 = pEm->Timer2;    // the decrement is stored before the test

            pEm->Timer2 = _t2 - 1;
            if (!_t2)
            {
                pEm->Timer2 = 10;
                pEm->Timer3 = 5;
            }
        }
        if ((SCHAR)pEm->Timer2 > pEm->Timer3)
        {
            pEm->Spd_x += (SCHAR)pEm->Timer2 << 2;
        }
        else
        {
            pEm->Spd_x -= 40;
        }

        Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x10);    // result not used

        Sv.vx = 0;
        Sv.vy = EF->Drf_0;
        Sv.vz = 0;
        RotMatrix(&Sv, &M);
        Sv.vx = pEm->Spd_x;
        Sv.vy = 0;
        Sv.vz = 0;
        ApplyMatrixSV(&M, &Sv, &Sv1);
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
        pEm->Pos_x += Sv1.vx;
        pEm->Pos_z += Sv1.vz;
    }
}

static VOID Em27_mv04_br(ENEMY_WORK* pEm)
{
}

static VOID Em27_mv04(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    SVECTOR Sv0;                 // effect spawn offset
    MATRIX M;                    // unused; reserves a stack slot
    register USHORT Rot;         // height difference to a player part (abs); an angle in EM27_GRAB_CLIMB
    register LONG x;             // player X, saved around Em27_pl_on
    register LONG z;             // player Z, saved around Em27_pl_on
    register LONG i;
    register PARTS_W* pP_ptr;    // part being changed

    UCHAR Em27_kam[4] =    // enemy sound numbers during the attack, picked with Rnd() % 4
    {
        0,  // 0 //
        8,  // 1 //
        10, // 2 //
        11  // 3 //
    };

    if (pEm->Routine_2 < EM27_GRAB_JUMP_INIT && (G.Room_enemy_flg & ROOM_EF_00))
    {
        pEm->Routine_2 = EM27_GRAB_JUMP_INIT;
    }

    if (pEm->Routine_2 < EM27_GRAB_JUMP_INIT && (G.Player.Damage_cnt & DAMAGE_CNT_HOLD))
    {
        pEm->Routine_2 = EM27_GRAB_JUMP_INIT;
    }

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, 7, 0, 3);
        pEm->Routine_2 = EM27_GRAB_CIRCLE;

        EF->Dir_h = Direction_ck(G.Player.Pos_x, G.Player.Pos_z, pEm->Pos_x, pEm->Pos_z);

        EF->Dir_h = (EF->Dir_h - G.Player.Cdir_y) & ANGLE_MASK;

        pEm->Timer0 = 0x40 - ((Rnd() & 1) << 7);

        EF->Hajiki = (Rnd() & 0x3F) + 0x186;
        EF->Etc_flg &= ~EM27_EF_FATAL;
        pEm->Damage_cnt |= DAMAGE_CNT_HOLD;
        Pad_vib_set1(8, 80, 0);

    case EM27_GRAB_CIRCLE:
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
        Em27_pl_on(pEm, 300, EF->Dir_h + G.Player.Cdir_y);

        EF->Dir_h += pEm->Timer0;
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, ANGLE_90);
        pEm->Pos_y -= 150;

        Rot = abs(G.Player.pSin_parts_ptr->Workm.t[1] + 300 - pEm->Pos_y);
        if (Rot < 300)
        {
            pEm->Routine_2 = EM27_GRAB_HOLD_INIT;
        }

        break;

    case EM27_GRAB_HOLD_INIT:
        pEm->Routine_2 = EM27_GRAB_HOLD;

        pEm->Timer0 = (Rnd() & 0x1F) + 60;
        pEm->Timer1 = 4;
        pEm->Timer2 = 7;
        pEm->Timer3 = 8;

    case EM27_GRAB_HOLD:
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
        Em27_pl_on(pEm, 300, EF->Dir_h + G.Player.Cdir_y);
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, ANGLE_90);

        if ((USHORT)pEm->Timer0-- == 0)
        {
            pEm->Routine_2 = EM27_GRAB_LATCH_INIT;
        }

        pEm->Pos_y -= 3;
        EF->Dir_h += pEm->Timer1;
        pEm->Timer1 += pEm->Timer3;

        {
            CHAR _t2 = pEm->Timer2;    // the decrement is stored before the test

            pEm->Timer2 = _t2 - 1;
            if (!_t2)
            {
                pEm->Timer2 = 15;
                S8(pEm->Timer3) *= -1;
            }
        }

        EF->Hajiki -= Em27_gacha_ch() * 16;
        if (EF->Hajiki < 0)
        {
            pEm->Routine_2 = EM27_GRAB_JUMP_INIT;
            pEm->Cdir_y += ANGLE_180;
        }
        break;

    case EM27_GRAB_LATCH_INIT:
        pEm->Timer0 = (Rnd() & 0xF) + 15;
        pEm->Routine_2 = EM27_GRAB_LATCH;

        if (Rnd() & 1)
        {
            Snd_se_enem(1, pEm);
        }
        pEm->Timer3 = 0;
        Pad_vib_set1(8, 100, 0);

    case EM27_GRAB_LATCH:
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
        if ((USHORT)pEm->Timer0-- == 0)
        {
            if (G.Player.Routine_0 != PL_R0_EM_DAMAGE)
            {
                G.Player.Routine_0 = PL_R0_EM_DAMAGE;
                G.Player.Routine_1 = PL_R1_EMDM_0;
                G.Player.Routine_2 = RNO_INIT;
            }
            G.Player.pEnemy_ptr = (ULONG*)pEm;
            G.Player.pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
            G.Player.pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
            pEm->Timer3 = 0x84;
        }
        if (pEm->Timer3 & 0x80)
        {
            if (!(--pEm->Timer3 & 0x7F))
            {
                pEm->Routine_2 = EM27_GRAB_CLIMB;
            }
        }

        Em27_pl_on(pEm, 300, EF->Dir_h + G.Player.Cdir_y);
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, ANGLE_90);
        EF->Hajiki -= Em27_gacha_ch() * 16;
        if (EF->Hajiki < 0)
        {
            pEm->Routine_2 = EM27_GRAB_JUMP_INIT;
            pEm->Cdir_y += ANGLE_180;
        }

        break;

    case EM27_GRAB_CLIMB:
        Rot = (ANGLE_45 + 320) - EF->Dir_h;
        pEm->Timer1 = 0x140;
        if ((Rot & ANGLE_MASK) < (ANGLE_45 + 128))
        {
            pEm->Timer1 = 0;
            EF->Dir_h = ANGLE_45;
        }
        EF->Dir_h -= pEm->Timer1;
        if ((Rot & ANGLE_MASK) <= ANGLE_180)
        {
            EF->Dir_h += pEm->Timer1 << 1;
        }

        pEm->Pos_y -= 200;
        Rot = abs(G.Player.pSin_parts_ptr[8].Workm.t[1] - pEm->Pos_y);

        if (Rot < 200)
        {
            pEm->Routine_2 = EM27_GRAB_BITE_INIT;
        }

        Em27_pl_on(pEm, 300, EF->Dir_h + G.Player.Cdir_y);
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, ANGLE_90);

        EF->Hajiki -= Em27_gacha_ch() * 16;
        if (EF->Hajiki < 0)
        {
            pEm->Routine_2 = EM27_GRAB_JUMP_INIT;
            pEm->Cdir_y += ANGLE_180;
        }
        break;

    case EM27_GRAB_BITE_INIT:
        SetMove(pEm, 8, 0, 7);
        pEm->Routine_2 = EM27_GRAB_BITE;
        pEm->Timer0 = (Rnd() & 0xF) + 45;

        if (--pEm->Life < 0)
        {
            EF->Etc_flg |= EM27_EF_FATAL;
        }

        if (Pl_life_down(10, 0) == 2)
        {
            pEm->Routine_2 = EM27_GRAB_KILL_INIT;
            G.System_flg |= SYS_DIE_BLOOD;
            G.Player.Damage_cnt |= DAMAGE_CNT_HOLD;
            break;
        }

    case EM27_GRAB_BITE:
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);

        x = G.Player.Pos_x;
        z = G.Player.Pos_z;
        G.Player.Pos_x = G.Player.pSin_parts_ptr[8].Workm.t[0];
        G.Player.Pos_z = G.Player.pSin_parts_ptr[8].Workm.t[2];
        Em27_pl_on(pEm, 350, EF->Dir_h + G.Player.Cdir_y);
        G.Player.Pos_x = x;
        G.Player.Pos_z = z;
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, ANGLE_90);

        if ((USHORT)pEm->Timer0-- == 0)
        {
            pEm->Routine_2 = EM27_GRAB_JUMP_INIT;
            pEm->Cdir_y += ANGLE_180;
        }

        if (!(pEm->Timer0 & 3) && pEm->Timer0 > 10)
        {
            pP_ptr = pEm->pSin_parts_ptr + 3;
            Sv0.vx = 100;
            Sv0.vy = 200;
            Sv0.vz = 0;
            EspCall(0x00, 1, 0, (Rnd() << 1) + 0x5F4, pEm->Cdir_y + (ANGLE_180 + ANGLE_45) - (Rnd() << 2), &pP_ptr->Workm, &Sv0);
        }

        if (!(pEm->Timer0 & 7))
        {
            Snd_se_enem(Em27_kam[Rnd() % 4], pEm);
            Pad_vib_set0((Rnd() & 1) + 1, Rnd() & 3);
            Pad_vib_set1((Rnd() & 3) + 2, 150, Rnd() & 3);
        }

        break;

    case EM27_GRAB_JUMP_INIT:
        pEm->Spd_y = 100;
        pEm->Spd_x = 120;
        pEm->Spd_z = 0;
        pEm->Timer0 = 0;
        pEm->Routine_2 = EM27_GRAB_JUMP;
        SetMove(pEm, 3, 0, 0);

        pEm->Cdir_y = pEm->Cdir_y - ((Rnd() << 1) - (ANGLE_180 + 256));

        if (EF->Etc_flg & EM27_EF_FATAL)
        {
            pEm->Cdir_y = G.Player.Cdir_y - 256 - (Rnd() << 1);

            pEm->Spd_y = 300;
            pEm->Spd_x = 200;
        }

        if (!(G.Player.Damage_cnt & DAMAGE_CNT_HOLD) && G.Player.Routine_0 == PL_R0_EM_DAMAGE)
        {
            G.Player.Routine_2 = EM27_PLDM_RELEASE_INIT;
        }

        if (!(G.Player.Damage_cnt & DAMAGE_CNT_HOLD) && G.Player.Routine_0 != PL_R0_EM_DAMAGE)
        {
            G.Player.Routine_0 = PL_R0_EM_DAMAGE;
            G.Player.Routine_1 = PL_R1_EMDM_0;
            G.Player.Routine_2 = EM27_PLDM_RELEASE_INIT;
            G.Player.pEnemy_ptr = (ULONG*)pEm;
            G.Player.pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
            G.Player.pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
        }

        G.Room_enemy_flg |= ROOM_EF_00;
        pEm->Damage_cnt &= ~DAMAGE_CNT_HOLD;

    case EM27_GRAB_JUMP:
        if (pEm->Move_cnt == 1)
        {
            G.Room_enemy_flg &= ~ROOM_EF_00;
        }

        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
        Add_speedXYZ(pEm, 0, 0);

        pEm->Spd_y += pEm->Timer0 * 15;
        pEm->Timer0++;
        if (pEm->Pos_y > pEm->Ground)
        {
            pEm->Pos_y = pEm->Ground;
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM27_R1_CRAWL, RNO_INIT);

            if (EF->Etc_flg & EM27_EF_FATAL)
            {
                *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_DIE, ITEM_01, RNO_INIT);
                pEm->Damage_no = 0;
            }
        }

        break;

    case EM27_GRAB_KILL_INIT:
        SetMove(pEm, 15, 0, 15);
        pEm->Routine_2 = EM27_GRAB_KILL;
        pEm->Timer0 = 120;
        pEm->Timer1 = 250;

        G.Player.Damage_cnt |= DAMAGE_CNT_HOLD;
        G.Player.Life = -1;
        G.Player.Routine_2 = EM27_PLDM_KILL_INIT;

        pEm->Pos_y -= 100;

        pP_ptr = pEm->pSin_parts_ptr + 2;
        pP_ptr->Be_flg |= EM27_PARTS_BE_HIDDEN;
        pP_ptr = pEm->pSin_parts_ptr + 3;
        pP_ptr->Be_flg |= EM27_PARTS_BE_HIDDEN;

        pEm->Be_flg |= EM_BE_JOINT_EXTRA;
        pEm->Size = ONE;

        Pad_vib_set0(2, 0);
        Pad_vib_set1(3, 150, 0);
        Pad_vib_set0(1, 3);
        Pad_vib_set1(2, 150, 5);
        Pad_vib_set0(2, 7);
        Pad_vib_set1(4, 150, 9);
        Pad_vib_set0(3, 12);
        Pad_vib_set1(2, 150, 16);
        Pad_vib_set0(2, 18);
        Pad_vib_set1(4, 150, 20);
        Pad_vib_set0(1, 22);
        Pad_vib_set1(3, 150, 26);
        Pad_vib_set0(3, 22);
        Pad_vib_set1(3, 150, 31);
        Pad_vib_set0(3, 29);
        Pad_vib_fade_set(20, 200, 100, 37);
        Pad_vib_set0(2, 37);
        Pad_vib_set0(3, 41);
        Pad_vib_set0(3, 48);
        Pad_vib_set0(2, 55);
        Pad_vib_set1(80, 140, 55);
        Pad_vib_set0(5, 70);
        Pad_vib_set1(15, 250, 75);
        Pad_vib_set0(3, 90);
        Pad_vib_set1(10, 250, 95);
        Pad_vib_fade_set(90, 200, 0, 135);

    case EM27_GRAB_KILL:
        pEm->Size -= 15;

        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);

        x = G.Player.Pos_x;
        z = G.Player.Pos_z;
        G.Player.Pos_x = G.Player.pSin_parts_ptr[8].Workm.t[0];
        G.Player.Pos_z = G.Player.pSin_parts_ptr[8].Workm.t[2];
        Em27_pl_on(pEm, pEm->Timer1, EF->Dir_h + G.Player.Cdir_y);
        G.Player.Pos_x = x;
        G.Player.Pos_z = z;
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, ANGLE_90);

        if ((USHORT)pEm->Timer0-- == 0)
        {
            pEm->Routine_2 = EM27_GRAB_KILL_END;
        }

        if (!(pEm->Timer0 & 3))
        {
            pP_ptr = pEm->pSin_parts_ptr + 3;
            Sv0.vx = 100;
            Sv0.vy = 200;
            Sv0.vz = 0;
            EspCall(0x00, 1, 0, (Rnd() << 1) + 0xDC4, pEm->Cdir_y + (ANGLE_180 + ANGLE_45) - (Rnd() << 2), &pP_ptr->Workm, &Sv0);

            EspCall(0x00, 1, 0, (Rnd() << 1) + 0x5F4, pEm->Cdir_y + (ANGLE_180 + ANGLE_45) - (Rnd() << 2), &pP_ptr->Workm, &Sv0);

            EspCall(0x00, 1, 0, (Rnd() << 1) + 0x5F4, pEm->Cdir_y + (ANGLE_180 + ANGLE_45) - (Rnd() << 2), &pP_ptr->Workm, &Sv0);

            if (pEm->Timer0 < 30)
            {
                EspCall(0x00, 3, 0, (Rnd() << 1) + 0x9DC, pEm->Cdir_y + (ANGLE_180 + ANGLE_45) - (Rnd() << 2), &pP_ptr->Workm, &Sv0);
            }
        }

        if (!(pEm->Timer0 & 7))
        {
            Snd_se_enem(Em27_kam[Rnd() % 4], pEm);
        }

        if (pEm->Timer0 == 60)
        {
            G.Player.Routine_2 = EM27_PLDM_KILL2_INIT;

            pP_ptr = pEm->pSin_parts_ptr + 1;
            pP_ptr->Be_flg |= EM27_PARTS_BE_HIDDEN;

            Snd_se_enem(4, pEm);
        }

        if (pEm->Timer0 < 60)
        {
            pEm->Timer1 -= 2;
            pEm->Pos_y += 5;
        }

        if (pEm->Timer0 == 5)
        {
            pP_ptr = pEm->pSin_parts_ptr + 3;
            Sv0.vx = 100;
            Sv0.vy = 200;
            Sv0.vz = 0;
            EspCall(0x00, 1, 0, 0x1F40, pEm->Cdir_y + ANGLE_180, &pP_ptr->Workm, &Sv0);

            i = 10;
            pP_ptr = pEm->pSin_parts_ptr;
            do
            {
                pP_ptr->Be_flg |= EM27_PARTS_BE_HIDDEN;
                pP_ptr++;
            }
            while (--i);

            Snd_se_enem(4, pEm);
        }

        break;

    case EM27_GRAB_KILL_END:
        pEm->Routine_2 = EM27_GRAB_KILL_DONE;
        *(ULONG*)&G.Player.Routine_0 = SetActorState(PL_R0_EM_DAMAGE, PL_R1_EMDM_0, EM27_PLDM_KILL3_INIT);

    case EM27_GRAB_KILL_DONE:
        break;
    }
}

static ULONG Em27_gacha_ch(VOID)
{
    register ULONG R;    // result: 1 on a struggle key trigger, +3 while ROOM_PF_STATE_B is set

    if (KeyPress(KEY_AIM | KEY_RUN | KEY_AIM_FIRE | KEY_UP | KEY_RIGHT | KEY_DOWN | KEY_LEFT))
    {
        R = 1;
    }
    else
    {
        R = 0;
    }

    if (G.Room_player_flg & ROOM_PF_STATE_B)
    {
        R += 3;
    }

    return R;
}

static VOID Em27_mv05_br(ENEMY_WORK* pEm)
{
}

static VOID Em27_mv05(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    LONG Ck;    // Goto00_ck result: 0 when the player is within the tested angle of the facing

    if (pEm->L_pl < 400 && (G.Room_player_flg & (ROOM_PF_STATE_B | ROOM_PF_LOUD_STEP)))
    {
        *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_DIE, ITEM_01, EM27_DIE_SLIDE);
        pEm->Damage_no = 0;
        pEm->Spd_x = 0;
        EspCall(0x00, 0, 1, 0x1FA0, Rnd() << 4, (MATRIX*)pEm->M, 0);
        EspCall(0x00, 0, 1, 0x17D0, Rnd() << 4, (MATRIX*)pEm->M, 0);
        EspCall(0x00, 0, 1, 0x17D0, Rnd() << 4, (MATRIX*)pEm->M, 0);
        SetMove(pEm, 9, Rnd() & 7, 0);
        pEm->Timer0 = 0;
        Pad_vib_set0(1, 0);
        Pad_vib_set1(5, 80, 0);
        return;
    }

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, 1, 0, 15);
        pEm->Routine_2 = EM27_APPR_SLIDE;
        pEm->Timer0 = 0;

    case EM27_APPR_SLIDE:
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x100);
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
        Add_speedXZ(pEm, 0);
        pEm->Spd_x -= pEm->Timer0 * 2;
        pEm->Timer0++;

        if (pEm->Spd_x < 0)
        {
            pEm->Routine_2 = EM27_APPR_WAIT;
            pEm->Timer0 = (Rnd() & 0x1F) + 30;
            pEm->Timer2 = 0;
        }

        break;

    case EM27_APPR_WAIT:
        // Timer2 is cleared every frame, so it turns only while more than 0x200 off; the 0x20 test never matters
        pEm->Timer2 = 0;
        Ck = Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, ANGLE_45);
        if (Ck)
        {
            pEm->Timer2 = 1;
        }

        Ck = Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x20);
        if (!Ck)
        {
            pEm->Timer2 = 0;
        }

        if (S8(pEm->Timer2))
        {
            Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x80);
        }

        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);

        if ((USHORT)pEm->Timer0-- == 0)
        {
            pEm->Routine_2 = EM27_APPR_BACK_INIT;

            if (Rnd() & 1)
            {
                pEm->Routine_1 = EM27_R1_CRAWL;
                pEm->Routine_2 = RNO_INIT;
            }
        }

        break;

    case EM27_APPR_BACK_INIT:
        SetMove(pEm, 0, 0, 15);
        pEm->Routine_2 = EM27_APPR_BACK;
        pEm->Timer1 = Rnd() + 30;

    case EM27_APPR_BACK:
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
        Add_speedXZ(pEm, 0);
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, -8);

        pEm->Spd_x += 10;
        if (pEm->Spd_x > 100)
        {
            pEm->Spd_x = 100;
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM27_R1_CRAWL, RNO_INIT);
        }
    }
}

static VOID Em27_mv06_br(ENEMY_WORK* pEm)
{
}

static VOID Em27_mv06(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;    // part being changed
    SVECTOR Sv;                  // offset from part 4 of G.pEnemy[2], rotated by its Workm
    register ULONG i;
    PARTS_W* pP;                 // part 4 of G.pEnemy[2], the attach point

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, 12, 0, 0);
        pEm->Routine_2 = EM27_EMERGE_SLIDE;

        pEm->Timer0 = 30;
        pEm->Timer2 = 90;

        i = 10;
        pP_ptr = pEm->pSin_parts_ptr;
        do
        {
            pP_ptr->Poly_rgb = 0xC0C0C0;
            pP_ptr++;
        }
        while (--i);

        Snd_se_enem(7, pEm);

    case EM27_EMERGE_SLIDE:
        if ((SCHAR)pEm->Timer2 == 60)
        {
            pP_ptr = pEm->pSin_parts_ptr + 1;
            pP_ptr->Be_flg &= ~EM27_PARTS_BE_HIDDEN;
        }

        pP = G.pEnemy[2]->pSin_parts_ptr + 4;
        Sv.vx = pEm->Timer0;
        Sv.vy = pEm->Timer0 / 5 + 60;
        Sv.vz = 0x40 - (Rnd() & 0x7F);
        ApplyMatrixSV(&pP->Workm, &Sv, &Sv);
        pEm->Pos_x = Sv.vx + pP->Workm.t[0];
        pEm->Pos_y = Sv.vy + pP->Workm.t[1];
        pEm->Pos_z = Sv.vz + pP->Workm.t[2];
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
        pEm->Timer0 += 5;

        {
            CHAR _t2 = pEm->Timer2;    // the decrement is stored before the test

            pEm->Timer2 = _t2 - 1;
            if (!_t2)
            {
                pEm->Routine_2 = EM27_EMERGE_SHOW;
            }
        }

        break;

    case EM27_EMERGE_SHOW:
        pEm->Timer0 = 0;
        pEm->Routine_2 = EM27_EMERGE_DROP;
        pP_ptr = pEm->pSin_parts_ptr + 4;
        pP_ptr->Be_flg &= ~EM27_PARTS_BE_HIDDEN;
        pP_ptr = pEm->pSin_parts_ptr + 5;
        pP_ptr->Be_flg &= ~EM27_PARTS_BE_HIDDEN;
        pP_ptr = pEm->pSin_parts_ptr + 6;
        pP_ptr->Be_flg &= ~EM27_PARTS_BE_HIDDEN;
        pP_ptr = pEm->pSin_parts_ptr + 7;
        pP_ptr->Be_flg &= ~EM27_PARTS_BE_HIDDEN;
        pP_ptr = pEm->pSin_parts_ptr + 8;
        pP_ptr->Be_flg &= ~EM27_PARTS_BE_HIDDEN;
        pP_ptr = pEm->pSin_parts_ptr + 9;
        pP_ptr->Be_flg &= ~EM27_PARTS_BE_HIDDEN;

        Snd_se_enem(7, pEm);

    case EM27_EMERGE_DROP:
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
        pEm->Pos_y += pEm->Timer0;
        pEm->Timer0 += 30;

        if (pEm->Pos_y > pEm->Ground)
        {
            pEm->Routine_2 = EM27_EMERGE_LAND;
            pEm->Pos_y = pEm->Ground;

            pEm->nFloor = 3;
            pEm->Damage_cnt &= ~DAMAGE_CNT_HOLD;
        }

        break;

    case EM27_EMERGE_LAND:
        SetMove(pEm, 11, 0, 3);
        pEm->Timer0 = (Rnd() & 0x1F) + 120;
        pEm->Routine_2 = EM27_EMERGE_GROW;
        pEm->Be_flg |= EM_BE_HIT_PART0;

        pEm->Timer1 = 1;

        Snd_se_enem(5, pEm);

    case EM27_EMERGE_GROW:
        pEm->Size += 0x12 + pEm->Timer1 * 30;
        pEm->Timer1 *= -1;
        if (pEm->Size > ONE)
        {
            pEm->Size = ONE;
        }

        if (pEm->Timer0 == 60)
        {
            SetMove(pEm, 9, 0, 3);
        }

        if ((pEm->Timer0 & 0x3F) && !(Rnd() & 0x1F))
        {
            Snd_se_enem(5, pEm);
        }

        pEm->Spd_x = 0x10 - (Rnd() & 0x1F);
        pEm->Spd_z = 0x10 - (Rnd() & 0x1F);
        pEm->Pos_x += pEm->Spd_x;
        pEm->Pos_z += pEm->Spd_z;
        pEm->Cdir_y = pEm->Cdir_y - (Rnd() - 0x80);

        if (pEm->Timer0 < 90)
        {
            i = 10;
            pP_ptr = pEm->pSin_parts_ptr;
            do
            {
                pP_ptr->Poly_rgb -= 0x10101;
                pP_ptr++;
            }
            while (--i);
        }

        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x400);
        if ((USHORT)pEm->Timer0-- == 0)
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM27_R1_CRAWL, RNO_INIT);
            pEm->Spd_x = 80;

            pEm->Be_flg &= ~EM_BE_JOINT_EXTRA;
        }

        if (pEm->L_pl < 400 && (G.Room_player_flg & (ROOM_PF_STATE_B | ROOM_PF_LOUD_STEP)))
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_DIE, ITEM_01, EM27_DIE_SLIDE);
            pEm->Damage_no = 0;
            pEm->Spd_x = 0;
            EspCall(0x00, 0, 1, 0x1FA0, Rnd() << 4, (MATRIX*)pEm->M, 0);
            EspCall(0x00, 0, 1, 0x17D0, Rnd() << 4, (MATRIX*)pEm->M, 0);
            EspCall(0x00, 0, 1, 0x17D0, Rnd() << 4, (MATRIX*)pEm->M, 0);
            SetMove(pEm, 9, Rnd() & 7, 0);
            pEm->Timer0 = 0;
            Pad_vib_set0(1, 0);
            Pad_vib_set1(5, 80, 0);
        }
    }
}

static VOID Em27_mv07_br(ENEMY_WORK* pEm)
{
}

static VOID Em27_mv07(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (pEm->L_pl < 400 && (G.Room_player_flg & (ROOM_PF_STATE_B | ROOM_PF_LOUD_STEP)))
    {
        *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_DIE, ITEM_01, EM27_DIE_SLIDE);
        pEm->Damage_no = 0;
        pEm->Spd_x = 0;
        EspCall(0x00, 0, 1, 0x1FA0, Rnd() << 4, (MATRIX*)pEm->M, 0);
        EspCall(0x00, 0, 1, 0x17D0, Rnd() << 4, (MATRIX*)pEm->M, 0);
        EspCall(0x00, 0, 1, 0x17D0, Rnd() << 4, (MATRIX*)pEm->M, 0);
        SetMove(pEm, 9, Rnd() & 7, 0);
        pEm->Timer0 = 0;
        Pad_vib_set0(1, 0);
        Pad_vib_set1(5, 80, 0);
        return;
    }

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, 0, 0, 15);
        pEm->Routine_2 = EM27_WAIT_SLIDE;
        pEm->Timer0 = 0;

    case EM27_WAIT_SLIDE:
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x40);
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
        Add_speedXZ(pEm, 0);

        pEm->Spd_x -= pEm->Timer0 * 5;
        pEm->Timer0++;
        if (pEm->Spd_x < 0)
        {
            pEm->Routine_2 = EM27_WAIT_STAY;
            pEm->Timer0 = (Rnd() & 0x1F) + 60;
            pEm->Timer2 = 0;
        }

        break;

    case EM27_WAIT_STAY:
        if (pEm->L_pl < 2500)
        {
            pEm->Routine_2 = EM27_WAIT_LUNGE;
            SetMove(pEm, 13, 0, 7);

            Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x100);

            break;
        }
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);

        if ((USHORT)pEm->Timer0-- == 0)
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM27_R1_CRAWL, RNO_INIT);
            pEm->Spd_x = 80;
        }
        break;

    case EM27_WAIT_LUNGE:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);

        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200))
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM27_R1_CRAWL, RNO_INIT);
            pEm->Spd_x = 100;
            pEm->Spd_z = 0;
            break;
        }
        Add_speedXZ(pEm, 0);
    }
}

static VOID Em27_pl_on(ENEMY_WORK* pEm, ULONG L, SHORT Dir)
{
    SVECTOR Sv0;    // forward vector of length L, rotated by Dir
    MATRIX M;       // rotation by Dir

    Sv0.vx = 0;
    Sv0.vy = Dir;
    Sv0.vz = 0;
    RotMatrix(&Sv0, &M);
    Sv0.vx = L;
    Sv0.vy = 0;
    Sv0.vz = 0;
    ApplyMatrixSV(&M, &Sv0, &Sv0);
    pEm->Pos_x = Sv0.vx + G.Player.Pos_x;
    pEm->Pos_z = Sv0.vz + G.Player.Pos_z;
}

static VOID Em27_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
}

static VOID Em27_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Em27_die[pEm->Routine_1 - 1](pEm, Kan, Seq);
}

static VOID Em27_die00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;     // part being changed
    register ULONG i;
    register KAGE_WORK* pKage;    // shadow work
    SVECTOR Sv;                   // effect spawn offset

    pKage = (KAGE_WORK*)pEm->pKage_work;

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, 9, Rnd() & 7, 15);
        pEm->Routine_2 = EM27_DIE_SLIDE;
        pEm->Timer0 = 0;

        pP_ptr = pEm->pSin_parts_ptr;
        EspCall(0x00, 0, 1, 0x17D0, 0, &pP_ptr->Workm, 0);

        pEm->Life = -1;

        pEm->Timer3 = 0;

        if (pEm->Routine_1 == ITEM_09 || pEm->Routine_1 == ITEM_10 || pEm->Routine_1 == ITEM_16 || pEm->Routine_1 == ITEM_17)
        {
            EspCall(0x05, 4, 0, (Rnd() << 2) + 0xC18, pEm->Cdir_y, (MATRIX*)pEm->M, 0);

            pEm->Timer3 = 1;
        }
        if (pEm->Routine_1 == ITEM_11 || pEm->Routine_1 == ITEM_14)
        {
            EspCall(0x04, 7, 1, (Rnd() << 2) + 0xC18, pEm->Cdir_y, (MATRIX*)pEm->M, 0);

            pEm->Timer3 = 1;
        }
        if (pEm->Routine_1 == ITEM_12)
        {
            pEm->Spd_x = 0;
            pEm->Spd_z = 0;
        }

        Snd_se_enem(3, pEm);

    case EM27_DIE_SLIDE:
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
        Add_speedXZ(pEm, 0);
        pEm->Spd_x -= pEm->Timer0 * 20;
        pEm->Timer0++;
        if (pEm->Spd_x < 0)
        {
            pEm->Routine_2 = EM27_DIE_FLATTEN;
            pEm->Timer0 = Rnd() & 7;

            i = 10;
            pP_ptr = pEm->pSin_parts_ptr;
            do
            {
                pP_ptr->Be_flg |= EM27_PARTS_BE_SHRINK_SCALE;
                pP_ptr->Size_x = ONE;
                pP_ptr->Size_y = ONE;
                pP_ptr->Size_z = ONE;
                pP_ptr++;
            }
            while (--i);
        }

        break;

    case EM27_DIE_FLATTEN:
        if (pEm->Timer0 == 30 || pEm->Timer0 == 60)
        {
            pEm->Move_no++;
            pEm->Hokan_flg = 7;
        }

        pEm->Timer0++;
        if (!(pEm->Timer0 & 0x1F) && !S8(pEm->Timer3))
        {
            pP_ptr = pEm->pSin_parts_ptr;
            Sv.vx = (Rnd() >> 1) + 0x40;
            Sv.vy = 200;
            Sv.vz = 0x40 - (Rnd() >> 1);
            EspCall(0x00, 0, 1, 0x5F4, Rnd() << 4, &pP_ptr->Workm, &Sv);
        }

        i = 10;
        pP_ptr = pEm->pSin_parts_ptr;
        do
        {
            pP_ptr->Size_x += 10;
            pP_ptr->Size_y -= 40;
            pP_ptr->Size_z += 10;

            pP_ptr++;
        }
        while (--i);

        pP_ptr = pEm->pSin_parts_ptr;
        i = 10;
        if ((pP_ptr->Poly_rgb & 0xFF) != 0x20)
        {
            do
            {
                pP_ptr->Poly_rgb -= 0x10001;
                pP_ptr++;
            }
            while (--i);
            pP_ptr--;
        }

        if ((*(ULONG*)&pKage->Prim[0].r0 & 0xFF00) != 0x2000)
        {
            *(ULONG*)&pKage->Prim[0].r0 -= 0x400;
            *(ULONG*)&pKage->Prim[1].r0 -= 0x400;
            *(ULONG*)&pKage->Prim[0].r0 += 0x30003;
            *(ULONG*)&pKage->Prim[1].r0 += 0x30003;

            pKage->Half_x += 10;
            pKage->Half_z += 10;
        }

        if (pP_ptr->Size_y < 0)
        {
            pEm->Routine_2 = EM27_DIE_END;
        }

        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
        break;

    case EM27_DIE_END:
        *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_DEAD, RNO_INIT, RNO_INIT);
    }

    if (pEm->Pos_y < pEm->Ground)
    {
        pEm->Pos_y += 100;
        if (pEm->Pos_y >= pEm->Ground)
        {
            pEm->Pos_y = pEm->Ground;
        }
    }
}

static VOID Em27_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
}

static VOID Em27_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;     // part being changed
    register ULONG i;
    register KAGE_WORK* pKage;    // shadow work
    SVECTOR Sv;                   // unused; reserves a stack slot

    pKage = (KAGE_WORK*)pEm->pKage_work;

    switch (pEm->Routine_1)
    {
    case RNO_INIT:
        pEm->Life = -1;
        SetMove(pEm, 9, 0, 0);
        pEm->Routine_1 = EM27_DEAD_FADE;
        pEm->Timer0 = 0;
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);

    case EM27_DEAD_FADE:
        pEm->Timer0++;

        if (pEm->Timer0 == 31)
        {
            i = 10;
            pP_ptr = pEm->pSin_parts_ptr;
            do
            {
                Late_set(&pP_ptr->Attribute, 1);
                pP_ptr->Attribute |= PARTS_ATTR_SEMI_ON;
                pP_ptr->Poly_rgb -= 0x103010;
                pP_ptr++;
            }
            while (--i);
        }

        if (pEm->Timer0 >= 31)
        {
            pP_ptr = pEm->pSin_parts_ptr;
            i = 10;
            if (pP_ptr->Poly_rgb & 0xFF)
            {
                do
                {
                    pP_ptr->Poly_rgb -= 0x10001;
                    pP_ptr++;
                }
                while (--i);
            }

            pP_ptr = pEm->pSin_parts_ptr;

            i = 10;
            if (pP_ptr->Poly_rgb & 0xFF00)
            {
                do
                {
                    pP_ptr->Poly_rgb -= 0x100;
                    pP_ptr++;
                }
                while (--i);
            }
        }

        pP_ptr = pEm->pSin_parts_ptr;
        if (!(pP_ptr->Poly_rgb & 0xFFFFFF))
        {
            pEm->Routine_1 = EM27_DEAD_FREE;
        }

        if (*(ULONG*)&pKage->Prim[0].r0 & 0xFF00)
        {
            *(ULONG*)&pKage->Prim[0].r0 -= 0x100;
            *(ULONG*)&pKage->Prim[1].r0 -= 0x100;
        }

        if (*(ULONG*)&pKage->Prim[0].r0 & 0xFF)
        {
            *(ULONG*)&pKage->Prim[0].r0 -= 0x20002;
            *(ULONG*)&pKage->Prim[1].r0 -= 0x20002;
        }
        break;

    case EM27_DEAD_FREE:
        Kill_enemy_work(pEm);
        pKage->Be_flg = 0;
    }
}

VOID PLDAMEGE_EM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Pldamage_Em27_tbl[pEm->Routine_1](pEm, Kan, Seq);
}

static VOID Em27_pldm00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;    // part being changed
    SVECTOR Sv;                  // unused; reserves a stack slot

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, 0, 0, 7);
        pEm->Routine_2 = EM27_PLDM_STRUGGLE;

        SoundEffect(SE_BANK_CORE, SOUND_CORE_PL0, SE_3D, &pEm->Pos_x);

    case EM27_PLDM_STRUGGLE:
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
        break;

    case EM27_PLDM_RELEASE_INIT:
        SetMove(pEm, 4, 0, 7);
        pEm->Routine_2 = EM27_PLDM_RELEASE;
        pEm->Damage_cnt &= ~DAMAGE_CNT_HOLD;

    case EM27_PLDM_RELEASE:
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100))
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(PL_R0_MOVE, PL_R1_MV_STAND, RNO_INIT);
        }
        break;

    case EM27_PLDM_KILL_INIT:
        SetMove(pEm, 1, 0, 15);
        pEm->Routine_2 = EM27_PLDM_KILL;

        pEm->Neck_flg = 1;

        pP_ptr = pEm->pSin_parts_ptr;
        pP_ptr->Be_flg |= EM27_PARTS_BE_COLOR_TINT;
        PartsColor(pP_ptr)->Color1 = RGB(64, 0, 0);
        PartsColor(pP_ptr)->Color2 = RGB(16, 16, 16);

    case EM27_PLDM_KILL:
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
        break;

    case EM27_PLDM_KILL2_INIT:
        SetMove(pEm, 2, 0, 15);
        pEm->Routine_2 = EM27_PLDM_KILL2;
        pP_ptr = pEm->pSin_parts_ptr + 8;
        pP_ptr->Be_flg |= EM27_PARTS_BE_COLOR_TINT;
        PartsColor(pP_ptr)->Color1 = RGB(64, 0, 0);
        PartsColor(pP_ptr)->Color2 = RGB(16, 16, 16);

    case EM27_PLDM_KILL2:
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);

        break;

    case EM27_PLDM_KILL3_INIT:
        SetMove(pEm, 3, 0, 15);
        pEm->Routine_2 = EM27_PLDM_KILL3;

        pP_ptr = pEm->pSin_parts_ptr + 8;
        EspCall(0x00, 2, 0, 0x13E8, pEm->Cdir_y, &pP_ptr->Workm, 0);
        EspCall(0x00, 2, 0, ONE, pEm->Cdir_y + ANGLE_180, &pP_ptr->Workm, 0);

    case EM27_PLDM_KILL3:
        pP_ptr = pEm->pSin_parts_ptr + 8;
        if (pEm->Move_cnt < 15 && !(pEm->Move_cnt & 1))
        {
            EspCall(0x00, 0, 0, (Rnd() << 3) + 0x400, pEm->Cdir_y, &pP_ptr->Workm, 0);
        }
        if (pEm->Move_cnt == 45 || pEm->Move_cnt == 48 || pEm->Move_cnt == 5)
        {
            EspCall(0x00, 2, 0, ONE, pEm->Cdir_y, &pP_ptr->Workm, 0);
        }

        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        pEm->Routine_2 += JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);

        Add_speedXZ(pEm, 0);
        break;

    case EM27_PLDM_KILL_END:
        *(ULONG*)&pEm->Routine_0 = SetActorState(PL_R0_DEAD, PL_R1_DEAD_START, RNO_INIT);
    }
}

VOID PLDIE_EM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Pldie_Em27_tbl[pEm->Routine_1](pEm, Kan, Seq);
}
