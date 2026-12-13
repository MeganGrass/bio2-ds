/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\EM2D.C
 */
#include "EM2D.H"
#include "EM_SUB.H"
#include "ESP.H"
#include "JOINT.H"
#include "MAIN.H"
#include "OBA.H"
#include "PAD.H"
#include "ROOT_CK.H"
#include "SCE1.H"
#include "SND.H"
#include "MATRIX.H"
#include "EM\EM_BE.H"
#include "FLAG\FLAG_STOP.H"
#include "PL\PL_BE.H"

#define EF ((EM2d_FREE*)EM_FREE_AREA(pEm))    // this overlay's work area (EM2d_FREE)

static UCHAR Se_call;    // sound 4 cooldown in frames, counted down by hands with TYPE_2D_TICK

static USHORT Em23_life = 0x12C;         // Em23 life, normal; unused
static USHORT Em23_life_easy = 0x12C;    // Em23 life, easy; unused

// Em2a life, normal; unused
static USHORT Em2a_life[10] =
{
    0xFA,  // 0 //
    0x1C2, // 1 //
    0x12C, // 2 //
    0x12C, // 3 //
    0xDC,  // 4 //
    0x12C, // 5 //
    0x190, // 6 //
    0x12C, // 7 //
    0x190, // 8 //
    0x15E  // 9 //
};

// Em2a life, easy; unused
static USHORT Em2a_life_easy[10] =
{
    0xB4,  // 0 //
    0x154, // 1 //
    0xDC,  // 2 //
    0xF0,  // 3 //
    0xAF,  // 4 //
    0xF0,  // 5 //
    0x136, // 6 //
    0xF0,  // 7 //
    0x136, // 8 //
    0x12C  // 9 //
};

static USHORT Em2b_life = 0xFA;         // Em2b life, normal; unused
static USHORT Em2b_life_easy = 0xC8;    // Em2b life, easy; unused

static USHORT Em23_life_flg40 = 0xF0;         // Em23 life, normal, SYS_WESTERN_VER; unused
static USHORT Em23_life_easy_flg40 = 0xF0;    // Em23 life, easy, SYS_WESTERN_VER; unused

// Em2a life, normal, SYS_WESTERN_VER; unused
static USHORT Em2a_life_flg40[10] =
{
    0xFA,  // 0 //
    0x1C2, // 1 //
    0x12C, // 2 //
    0x12C, // 3 //
    0xDC,  // 4 //
    0x12C, // 5 //
    0x190, // 6 //
    0x12C, // 7 //
    0x190, // 8 //
    0x15E  // 9 //
};

// Em2a life, easy, SYS_WESTERN_VER; unused
static USHORT Em2a_life_easy_flg40[10] =
{
    0xB4,  // 0 //
    0x154, // 1 //
    0xDC,  // 2 //
    0xF0,  // 3 //
    0xAF,  // 4 //
    0xF0,  // 5 //
    0x136, // 6 //
    0xF0,  // 7 //
    0x136, // 8 //
    0x12C  // 9 //
};

static USHORT Em2b_life_flg40 = 0xFA;         // Em2b life, normal, SYS_WESTERN_VER; unused
static USHORT Em2b_life_easy_flg40 = 0xC8;    // Em2b life, easy, SYS_WESTERN_VER; unused

// part numbers of the two hands, indexed by TYPE_2D_HAND
static UCHAR P_hand[2][7] =
{
    { 1, 2, 3, 4, 5, 6, 7 },     // 0 //
    { 8, 9, 10, 11, 12, 13, 14 } // 1 //
};

// Routine_0 handlers
static CODE_PTR Em2d_routine_0[8] =
{
    &Em2d_Init,     // EM_R0_INIT //
    &Em2d_Move,     // EM_R0_MOVE //
    &Em2d_Damage,   // EM_R0_DAMAGE //
    &Em2d_Die,      // EM_R0_DIE //
    &Em2d_Scenario, // EM_R0_SCENARIO //
    0,              // 5 //
    0,              // 6 //
    &Em2d_Dead      // EM_R0_DEAD //
};

// Move handlers by TYPE_2D_HAND
static CODE_PTR Em2d_Move_type[2] =
{
    &Em2d_Move_type00, // 0 //
    &Em2d_Move_type01  // 1 //
};

// TYPE_2D_HAND clear: Routine_1 branch checks
static CODE_PTR Em2d_mv_br_type00[8] =
{
    &Em2d_mv00_br, // EM2D_R1_HIDDEN //
    &Em2d_mv01_br, // EM2D_R1_REACH //
    &Em2d_mv02_br, // EM2D_R1_NONE //
    &Em2d_mv03_br, // EM2D_R1_GRAB //
    &Em2d_mv04_br, // EM2D_R1_HOLD //
    &Em2d_mv05_br, // EM2D_R1_WITHDRAW //
    &Em2d_mv06_br, // EM2D_R1_REFUSED //
    &Em2d_mv07_br  // EM2D_R1_GONE //
};

// TYPE_2D_HAND clear: Routine_1 move handlers
static CODE_PTR Em2d_mv_type00[8] =
{
    &Em2d_mv00, // EM2D_R1_HIDDEN //
    &Em2d_mv01, // EM2D_R1_REACH //
    &Em2d_mv02, // EM2D_R1_NONE //
    &Em2d_mv03, // EM2D_R1_GRAB //
    &Em2d_mv04, // EM2D_R1_HOLD //
    &Em2d_mv05, // EM2D_R1_WITHDRAW //
    &Em2d_mv06, // EM2D_R1_REFUSED //
    &Em2d_mv07  // EM2D_R1_GONE //
};

// TYPE_2D_HAND set: Routine_1 branch checks
static CODE_PTR Em2d_mv_br_type01[8] =
{
    &Em2d_mv00_br, // EM2D_R1_HIDDEN //
    &Em2d_mv01_br, // EM2D_R1_REACH //
    &Em2d_mv02_br, // EM2D_R1_NONE //
    &Em2d_mv03_br, // EM2D_R1_GRAB //
    &Em2d_mv04_br, // EM2D_R1_HOLD //
    &Em2d_mv05_br, // EM2D_R1_WITHDRAW //
    &Em2d_mv06_br, // EM2D_R1_REFUSED //
    &Em2d_mv07_br  // EM2D_R1_GONE //
};

// TYPE_2D_HAND set: Routine_1 move handlers
static CODE_PTR Em2d_mv_type01[8] =
{
    &Em2d_mv00, // EM2D_R1_HIDDEN //
    &Em2d_mv01, // EM2D_R1_REACH //
    &Em2d_mv02, // EM2D_R1_NONE //
    &Em2d_mv03, // EM2D_R1_GRAB //
    &Em2d_mv04, // EM2D_R1_HOLD //
    &Em2d_mv05, // EM2D_R1_WITHDRAW //
    &Em2d_mv06, // EM2D_R1_REFUSED //
    &Em2d_mv07  // EM2D_R1_GONE //
};

// damage handlers by Damage_no
static CODE_PTR Em2d_dm[9] =
{
    &Em2d_dm00, // 0 //
    &Em2d_dm00, // 1 //
    0,          // 2 //
    &Em2d_dm00, // 3 //
    &Em2d_dm00, // 4 //
    0,          // 5 //
    &Em2d_dm00, // 6 //
    &Em2d_dm00, // 7 //
    0           // 8 //
};

// death handlers by Damage_no
static CODE_PTR Em2d_die[9] =
{
    &Em2d_die00, // 0 //
    &Em2d_die00, // 1 //
    0,           // 2 //
    &Em2d_die00, // 3 //
    &Em2d_die00, // 4 //
    0,           // 5 //
    &Em2d_die00, // 6 //
    &Em2d_die00, // 7 //
    0            // 8 //
};

// scenario handlers by Routine_1; empty
static CODE_PTR Em2d_sce[] = { };

// player death handlers by Routine_1; empty
static CODE_PTR Pldie_Em2d_tbl[] = { };

// player damage handlers by Routine_1
static CODE_PTR Pldamage_Em2d_tbl[4] =
{
    &Em2d_pldm00,  // PL_R1_EMDM_0 //
    &Em2d_pldm00,  // 1 //
    &Em2d_pldm00,  // 2 //
    &Em2d_pldm00   // 3 //
};

VOID EM_MAIN(ENEMY_WORK* pEm)
{
    SVECTOR Sv;     // not used; reserves a stack slot

    Root_ck(pEm, &G.Player.Pos_x, 0, 0);

    if (!StopFlag(STOP_EM))
    {
        if (G.Room_enemy_flg && (pEm->Type & TYPE_2D_TICK))
        {
            G.Room_enemy_flg--;
        }

        if (Se_call && (pEm->Type & TYPE_2D_TICK))
        {
            Se_call--;
        }

        Em2d_routine_0[pEm->Routine_0](pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr);

        Oba_ck_em(pEm);
    }
}

static VOID Em2d_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;
    SVECTOR Sv;                 // not used; reserves a stack slot
    register UCHAR i;

    *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM2D_R1_HIDDEN, RNO_INIT);

    pEm->Damage_flg = 0;
    pEm->Sce_flg = SCE_FLG_CLEAR;
    pEm->Down_cnt = 0;
    pEm->Damage_cnt = DAMAGE_CNT_NONE;
    pEm->Spd_x = 0;
    pEm->Spd_z = 0;
    pEm->Spd_y = 0;

    G.pPldamage_Em[0x1D] = PLDAMEGE_EM;

    pEm->Timer0 = Rnd() & 0xF;

    EF->Dir_y = pEm->Cdir_y;

    EF->Pos_x = pEm->Pos_x;
    EF->Pos_z = pEm->Pos_z;

    EF->Se_first = 0;

    pEm->Life = 250;
    pEm->D_life_u = -126;
    pEm->D_life_c = -126;
    pEm->D_life_d = -126;

    if (pEm->Type & TYPE_2D_HAND)
    {
        pP_ptr = pEm->pSin_parts_ptr + P_hand[1][0];
        pEm->Neck_flg = 0;
        pEm->Neck_no = P_hand[1][0];
        PartsNeck(pP_ptr)->N_rot_y = 0;
        PartsNeck(pP_ptr)->N_rot_z = 0;
        PartsNeck(pP_ptr)->Add_dir_y = 0x60;
        PartsNeck(pP_ptr)->Add_dir_z = 0x60;
        PartsNeck(pP_ptr)->L_rot_y = ANGLE_45;
        PartsNeck(pP_ptr)->L_rot_z = 0x138;
        i = 7;
        do
        {
            pP_ptr = pEm->pSin_parts_ptr + P_hand[0][i - 1];
            pP_ptr->Be_flg = 0;
        }
        while (--i);
        Hand_display(pEm, 1, 0);
    }
    else
    {
        pP_ptr = pEm->pSin_parts_ptr + P_hand[0][0];
        pEm->Neck_flg = 0;
        pEm->Neck_no = P_hand[0][0];
        PartsNeck(pP_ptr)->N_rot_y = 0;
        PartsNeck(pP_ptr)->N_rot_z = 0;
        PartsNeck(pP_ptr)->Add_dir_y = 0x60;
        PartsNeck(pP_ptr)->Add_dir_z = 0x60;
        PartsNeck(pP_ptr)->L_rot_y = ANGLE_45;
        PartsNeck(pP_ptr)->L_rot_z = 0x138;
        i = 7;
        do
        {
            pP_ptr = pEm->pSin_parts_ptr + P_hand[1][i - 1];
            pP_ptr->Be_flg = 0;
        }
        while (--i);
        Hand_display(pEm, 0, 0);
    }

    G.Room_enemy_flg = 0;

    Se_call = 0;

    pEm->nOba = 1;
    pEm->Atd[0].Ofs_x = 0;
    pEm->Atd[0].Ofs_y = 0;
    pEm->Atd[0].Ofs_z = 0;
    pEm->Atd[0].At_w = 800;
    pEm->Atd[0].At_h = 500;
    pEm->Atd[0].At_d = 800;
    pEm->Atd[0].W = 800;
    pEm->Atd[0].D = 800;

    pEm->Eff_at_r = 800;

    pEm->Be_flg |= (EM_BE_HIT_PART0 | EM_BE_HIT_PART1);

    SetMove(pEm, 0, 0, 0);

    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);

    pEm->Be_flg |= (EM_BE_FALLING | KAGE_MASK | EM_BE_GRAPPLE_OK);

    Kage_work_set(&pEm->pKage_work, 0, 0x2BC0258, 0, &pEm->pSin_parts_ptr->Workm.t[0]);
}

static VOID Em2d_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Em2d_Move_type[pEm->Type & TYPE_2D_HAND](pEm, Kan, Seq);
}

static VOID Em2d_Move_type00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Em2d_mv_br_type00[pEm->Routine_1](pEm);

    Em2d_mv_type00[pEm->Routine_1](pEm, Kan, Seq);
}

static VOID Em2d_Move_type01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Em2d_mv_br_type01[pEm->Routine_1](pEm);

    Em2d_mv_type01[pEm->Routine_1](pEm, Kan, Seq);
}

static VOID Em2d_mv00_br(ENEMY_WORK* pEm)
{
    register SHORT Dir1;    // Goto00_ck at 0x2F8: 0 when the player is within 0x2F8 of the facing
    register ULONG LL;      // distance to the player
    SHORT Ck;               // Goto00_ck at 0x400: 0 when the player is within 0x400 of the facing
    LL = pEm->L_pl;

    Ck = Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, ANGLE_90);
    Dir1 = Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x2F8);

    if (LL < 2500 && !Ck && pEm->Routine_2 >= EM2D_HIDE_IDLE)
    {
        *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM2D_R1_REACH, RNO_INIT);
        Hand_display(pEm, pEm->Type & TYPE_2D_HAND, 1);

        pEm->Damage_cnt = DAMAGE_CNT_NONE;
        pEm->Pos_x = EF->Pos_x;
        pEm->Pos_z = EF->Pos_z;

        if (EF->Se_first == 1)
        {
            if (!Se_call)
            {
                Snd_se_enem(4, pEm);
                Se_call = 60;
            }
        }
        else
        {
            EF->Se_first = 1;
        }
    }
    else if (LL < 3000 && !Dir1 && pEm->Routine_2 == EM2D_HIDE_IDLE)
    {
        pEm->Routine_2 = EM2D_HIDE_EMERGE;
        Hand_display(pEm, pEm->Type & TYPE_2D_HAND, 1);

        pEm->Damage_cnt = DAMAGE_CNT_NONE;

        if (EF->Se_first == 1)
        {
            if (!Se_call)
            {
                Snd_se_enem(4, pEm);
                Se_call = 60;
            }
        }
        else
        {
            EF->Se_first = 1;
        }
    }
}

static VOID Em2d_mv00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, 0, 0, 15);
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
        pEm->Routine_2 = EM2D_HIDE_DELAY;

        pEm->Cdir_y = EF->Dir_y;

        pEm->Pos_x = EF->Pos_x;
        pEm->Pos_z = EF->Pos_z;

        pEm->Damage_cnt |= DAMAGE_CNT_HOLD;
        pEm->Spd_x = 400;
        pEm->Spd_z = 0;
        pEm->Spd_y = 0;
        Add_speedXZ(pEm, ANGLE_180);

    case EM2D_HIDE_DELAY:
        if ((USHORT)pEm->Timer0-- <= 0)
        {
            pEm->Routine_2 = EM2D_HIDE_IDLE;
        }
        break;

    case EM2D_HIDE_IDLE:
        break;
    case EM2D_HIDE_EMERGE:
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100))
        {
            *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM2D_R1_REACH, RNO_INIT);
            pEm->Pos_x = EF->Pos_x;
            pEm->Pos_z = EF->Pos_z;
            break;
        }
        if (pEm->Move_cnt < 11)
        {
            pEm->Spd_x = 50;
            pEm->Spd_z = 0;
            pEm->Spd_y = 0;
            Add_speedXZ(pEm, 0);
        }
    }
}

static VOID Em2d_mv01_br(ENEMY_WORK* pEm)
{
    register PARTS_W* pPt;  // third part of the used hand
    SVECTOR Sv;             // not used; reserves a stack slot
    SHORT Ck;               // 1 when the player is within range

    pPt = pEm->pSin_parts_ptr + P_hand[pEm->Type & TYPE_2D_HAND][2];
    Ck = L_pos_ckXZ(&G.Player.Pos_x, &pPt->Workm.t[0], 900);

    if (Ck)
    {
        *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM2D_R1_GRAB, RNO_INIT);
    }
}

static VOID Em2d_mv01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, (Rnd() & 1) + 1, 0, 15);
        pEm->Routine_2 = EM2D_REACH_LOOP;
        pEm->Timer0 = (Rnd() & 0x1F) + 60;

        if (Rnd() & 1)
        {
            if (Rnd() & 1)
            {
                Snd_se_enem(0, pEm);
            }
            else
            {
                Snd_se_enem(1, pEm);
            }
        }

    case EM2D_REACH_LOOP:
        pEm->Cdir_y += Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x20);

        if (pEm->Cdir_y > EF->Dir_y + 0x180)
        {
            pEm->Cdir_y = EF->Dir_y + 0x180;
        }

        if (pEm->Cdir_y < EF->Dir_y - 0x180)
        {
            pEm->Cdir_y = EF->Dir_y - 0x180;
        }

        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);

        if ((USHORT)pEm->Timer0-- <= 0)
        {
            *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM2D_R1_WITHDRAW, RNO_INIT);
        }
    }
}

static VOID Em2d_mv02_br(ENEMY_WORK* pEm)
{
}

static VOID Em2d_mv02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
}

static VOID Em2d_mv03_br(ENEMY_WORK* pEm)
{
    register PARTS_W* pPt;  // third part of the used hand
    SVECTOR Sv;             // not used; reserves a stack slot
    SHORT Ck;               // 1 when the player is within range

    pPt = pEm->pSin_parts_ptr + P_hand[pEm->Type & TYPE_2D_HAND][2];
    Ck = L_pos_ckXZ(&G.Player.Pos_x, &pPt->Workm.t[0], 600);

    if (Ck && pEm->Move_cnt >= 5 && !G.Room_enemy_flg)
    {
        if (!(G.Player.Damage_cnt & DAMAGE_CNT_HOLD))
        {
            *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM2D_R1_HOLD, RNO_INIT);

            G.Player.Damage_cnt |= DAMAGE_CNT_HOLD;
        }
        else
        {
            *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM2D_R1_REFUSED, RNO_INIT);
        }
    }
}

static VOID Em2d_mv03(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, 3, 0, 15);
        pEm->Routine_2 = EM2D_GRAB_PLAY;

    case EM2D_GRAB_PLAY:
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x30);

        pEm->Routine_2 += JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);

        break;

    case EM2D_GRAB_END:
        *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM2D_R1_WITHDRAW, RNO_INIT);
    }
}

static VOID Em2d_mv04_br(ENEMY_WORK* pEm)
{
}

static VOID Em2d_mv04(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pPt;  // third part of the used hand, where the player is held

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, 5, 0, 15);
        pEm->Routine_2 = EM2D_HOLD_SHAKE;

        pPt = pEm->pSin_parts_ptr + P_hand[pEm->Type & TYPE_2D_HAND][2];
        G.Player.Pos_x = pPt->Workm.t[0];
        G.Player.Pos_z = pPt->Workm.t[2];

        G.Player.pEnemy_ptr = pEm;
        *(LONG*)&G.Player.Routine_0 = SetActorState(PL_R0_EM_DAMAGE, PL_R1_EMDM_0, RNO_INIT);

        G.Player.pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
        G.Player.pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
        Pad_vib_set0(4, 0);
        Pad_vib_set1(4, 250, 0);
        Pad_vib_fade_set(100, 50, 150, 0);

        pEm->Timer1 = 150;

        if (G.Player.Life > 100)    // same value as above, so no effect
        {
            pEm->Timer1 = 150;
        }
        break;
    case EM2D_HOLD_SHAKE:
        if (!pEm->Move_cnt)
        {
            Pad_vib_set0(2, 0);
            Pad_vib_set1(1, 180, 0);
            Pad_vib_set1(2, 250, 1);
            if (Rnd() & 1)
            {
                Snd_se_enem(5, pEm);
            }
            else
            {
                Snd_se_enem(7, pEm);
            }
        }

        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);

        pEm->Timer1 -= (INT)Gacha_ch() * 2 + 1;
        if (pEm->Timer1 < 0)
        {
            pEm->Routine_2 = EM2D_HOLD_RELEASE;

            G.Player.Routine_2 = EM2D_PLDM_RELEASE_INIT;
        }
        break;

    case EM2D_HOLD_RELEASE:
        G.Room_enemy_flg = 120;

        *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM2D_R1_WITHDRAW, RNO_INIT);
    }
}

static VOID Em2d_mv05_br(ENEMY_WORK* pEm)
{
}

static VOID Em2d_mv05(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, 4, 0, 15);
        pEm->Routine_2 = EM2D_WITHDRAW_PLAY;

        pEm->Damage_cnt |= DAMAGE_CNT_HOLD;

        Snd_se_enem(6, pEm);

    case EM2D_WITHDRAW_PLAY:
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100))
        {
            pEm->Timer0 = (Rnd() & 0x1F) + 30;
            Hand_display(pEm, pEm->Type & TYPE_2D_HAND, 0);

            *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM2D_R1_GONE, RNO_INIT);

            pEm->Life = -1;

            pEm->Damage_cnt |= DAMAGE_CNT_HOLD;
        }
        pEm->Spd_x = 30;
        pEm->Spd_z = 0;
        pEm->Spd_y = 0;
        Add_speedXZ(pEm, ANGLE_180);
    }
}

static VOID Em2d_mv06_br(ENEMY_WORK* pEm)
{
}

static VOID Em2d_mv06(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, 5, 0, 15);
        pEm->Routine_2 = EM2D_REFUSED_WAIT;

        break;
    case EM2D_REFUSED_WAIT:
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);

        if (!(G.Player.Damage_cnt & DAMAGE_CNT_HOLD))
        {
            pEm->Routine_2 = EM2D_REFUSED_END;
        }
        break;

    case EM2D_REFUSED_END:
        *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM2D_R1_REACH, RNO_INIT);
    }
}

static VOID Em2d_mv07_br(ENEMY_WORK* pEm)
{
}

static VOID Em2d_mv07(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
}

static VOID Em2d_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    SVECTOR Sv;     // not used; reserves a stack slot

    Em2d_dm[pEm->Damage_no](pEm, Kan, Seq);
}

static VOID Em2d_dm00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    SVECTOR Sv;     // not used; reserves a stack slot
    MATRIX M;       // not used; reserves a stack slot
    VECTOR V;       // not used; reserves a stack slot

    pEm->Damage_cnt |= DAMAGE_CNT_HOLD;

    *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM2D_R1_WITHDRAW, RNO_INIT);

    if (Rnd() & 1)
    {
        Snd_se_enem(2, pEm);
    }
    else
    {
        Snd_se_enem(3, pEm);
    }
}

static VOID Em2d_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Em2d_die[pEm->Damage_no](pEm, Kan, Seq);
}

static VOID Em2d_die00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pPt;  // first part of the used hand
    SVECTOR Sv;             // effect offset from the part

    pPt = pEm->pSin_parts_ptr + P_hand[pEm->Type & TYPE_2D_HAND][0];

    Sv.vx = 0;
    Sv.vy = 0;
    Sv.vz = 0;
    EspCall(0x00, 2, 0, ONE, pEm->Cdir_y, &pPt->Workm, &Sv);

    pEm->Life = 250;

    pEm->Damage_cnt |= DAMAGE_CNT_HOLD;

    *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM2D_R1_WITHDRAW, RNO_INIT);

    if (Rnd() & 1)
    {
        Snd_se_enem(2, pEm);
    }
    else
    {
        Snd_se_enem(3, pEm);
    }
}

static VOID Em2d_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Em2d_sce[pEm->Routine_1](pEm, Kan, Seq);
}

static VOID Em2d_sce00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
}

static VOID Em2d_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
}

VOID PLDIE_EM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Pldie_Em2d_tbl[pEm->Routine_1](pEm, Kan, Seq);
}

static VOID Hand_display(ENEMY_WORK* pEm, UCHAR L_r, UCHAR On_off)
{
    register PARTS_W* pP_ptr;
    register UCHAR i;

    i = 7;
    do
    {
        pP_ptr = pEm->pSin_parts_ptr + P_hand[L_r][i - 1];

        if (On_off)
        {
            pP_ptr->Be_flg |= PARTS_BE_PRESENT;
        }
        else
        {
            pP_ptr->Be_flg &= ~PARTS_BE_PRESENT;
        }
    }
    while (--i);

    if (On_off)
    {
        pEm->Be_flg &= ~EM_BE_DYING;
    }
    else
    {
        pEm->Be_flg |= EM_BE_DYING;
    }
}

VOID PLDAMEGE_EM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Pldamage_Em2d_tbl[pEm->Routine_1](pEm, Kan, Seq);
}

static VOID Em2d_pldm00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register ENEMY_WORK* pAi;       // enemy holding the player
    register UCHAR Cdir_ck_flg;     // nonzero when the two face within a quarter turn of each other

    pAi = pEm->pEnemy_ptr;

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, 0, 0, 15);
        pEm->Routine_2 = EM2D_PLDM_HELD;

        SoundEffect(SE_BANK_CORE, SOUND_CORE_PL1 + (Rnd() & 1), SE_3D, &pEm->Pos_x);

        Cdir_ck_flg = Cdir_ck(pEm, pAi);

        Goto00(pEm, pAi->Pos_x, pAi->Pos_z, ANGLE_180);
        if (Cdir_ck_flg)
        {
            pEm->Cdir_y += ANGLE_180;
        }

    case EM2D_PLDM_HELD:
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);

        break;

    case EM2D_PLDM_RELEASE_INIT:
        SetMove(pEm, 1, 0, 7);
        pEm->Routine_2 = EM2D_PLDM_RELEASE;
    case EM2D_PLDM_RELEASE:
        pEm->Routine_2 += JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);

        break;

    case EM2D_PLDM_END:
        *(LONG*)&pEm->Routine_0 = SetActorState(PL_R0_MOVE, PL_R1_MV_STAND, RNO_INIT);

        G.Player.Damage_cnt &= ~DAMAGE_CNT_HOLD;
    }
}
