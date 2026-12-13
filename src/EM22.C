/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\EM22.C
 */

#define EM22_C
#define EM_SUB2_TU_ALT_DECL
#define EM_SUB_TU_RND_ALT_DECL
#define EM_SUB_TU_CDIR_CK_ALT_DECL
#define EM_SUB_TU_GOTO01_ALT_DECL
#define SCA_TU_ALT_DECL
#define SUB_TU_ALT_DECL
#include "EM22.H"
#include <LIBGS.H>
#include "EM_SUB.H"
#include "EM_SUB2.H"
#include "ESP.H"
#include "JOINT.H"
#include "MAIN.H"
#include "OBA.H"
#include "PAD.H"
#include "ROOT_CK.H"
#include "SABUN.H"
#include "SCA.H"
#include "SND.H"
#include "SUB.H"
#include "MATRIX.H"
#include "EM\EM_BE.H"
#include "FLAG\FLAG_COMMON.H"
#include "FLAG\FLAG_ROOM_PL.H"
#include "FLAG\FLAG_STOP.H"
#include "FLAG\FLAG_SYSTEM.H"
#include "ITEM\ITEM.H"
#include "PL\PL_BE.H"

static SVECTOR Add_dir;    // rotation step EM_MAIN applies to the super matrix
static ULONG Tongue_flg;   // Work_no of the licker using its tongue, 0 when free
static CODE_PTR Em22_routine_0[8];
static CODE_PTR Em22_mv[24];
static CODE_PTR Em22_dm[8];
static CODE_PTR Em22_die[6];
static CODE_PTR Em22_pldm_tbl[];

// licker life by random index, normal mode
static USHORT Em22_life[16] =
{
    87,     // 0 //
    101,    // 1 //
    81,     // 2 //
    75,     // 3 //
    110,    // 4 //
    115,    // 5 //
    99,     // 6 //
    101,    // 7 //
    101,    // 8 //
    99,     // 9 //
    81,     // 10 //
    101,    // 11 //
    115,    // 12 //
    110,    // 13 //
    87,     // 14 //
    101     // 15 //
};
// licker life by random index, easy mode
static USHORT Em22_life_easy[16] =
{
    65,    // 0 //
    65,    // 1 //
    70,    // 2 //
    70,    // 3 //
    75,    // 4 //
    69,    // 5 //
    62,    // 6 //
    90,    // 7 //
    80,    // 8 //
    75,    // 9 //
    82,    // 10 //
    97,    // 11 //
    89,    // 12 //
    101,   // 13 //
    90,    // 14 //
    100    // 15 //
};
static USHORT Em23_life = 300;         // Em23 life, normal mode; not read here
static USHORT Em23_life_easy = 300;    // Em23 life, easy mode; not read here
// Em2a life by random index, normal mode; not read here
static USHORT Em2a_life[10] =
{
    250,    // 0 //
    450,    // 1 //
    300,    // 2 //
    300,    // 3 //
    220,    // 4 //
    300,    // 5 //
    400,    // 6 //
    300,    // 7 //
    400,    // 8 //
    350     // 9 //
};
// Em2a life by random index, easy mode; not read here
static USHORT Em2a_life_easy[10] =
{
    180,    // 0 //
    340,    // 1 //
    220,    // 2 //
    240,    // 3 //
    175,    // 4 //
    240,    // 5 //
    310,    // 6 //
    240,    // 7 //
    310,    // 8 //
    300     // 9 //
};
static USHORT Em2b_life = 250;         // Em2b life, normal mode; not read here
static USHORT Em2b_life_easy = 200;    // Em2b life, easy mode; not read here
// licker life for SYS_WESTERN_VER, normal mode: each entry 10 above Em22_life
static USHORT Em22_life_alt[16] =
{
    97,     // 0 //
    111,    // 1 //
    91,     // 2 //
    85,     // 3 //
    120,    // 4 //
    125,    // 5 //
    109,    // 6 //
    111,    // 7 //
    111,    // 8 //
    109,    // 9 //
    91,     // 10 //
    111,    // 11 //
    125,    // 12 //
    120,    // 13 //
    97,     // 14 //
    111     // 15 //
};
// licker life for SYS_WESTERN_VER, easy mode: each entry 10 above Em22_life_easy
static USHORT Em22_life_alt_easy[16] =
{
    75,     // 0 //
    75,     // 1 //
    80,     // 2 //
    80,     // 3 //
    85,     // 4 //
    79,     // 5 //
    72,     // 6 //
    100,    // 7 //
    90,     // 8 //
    85,     // 9 //
    92,     // 10 //
    107,    // 11 //
    99,     // 12 //
    111,    // 13 //
    100,    // 14 //
    110     // 15 //
};
static USHORT Em23_life_alt = 240;         // Em23 life, alternate set, normal mode; not read here
static USHORT Em23_life_alt_easy = 240;    // Em23 life, alternate set, easy mode; not read here
// Em2a life, alternate set, normal mode; not read here
static USHORT Em2a_life_alt[10] =
{
    250,    // 0 //
    450,    // 1 //
    300,    // 2 //
    300,    // 3 //
    220,    // 4 //
    300,    // 5 //
    400,    // 6 //
    300,    // 7 //
    400,    // 8 //
    350     // 9 //
};
// Em2a life, alternate set, easy mode; not read here
static USHORT Em2a_life_alt_easy[10] =
{
    180,    // 0 //
    340,    // 1 //
    220,    // 2 //
    240,    // 3 //
    175,    // 4 //
    240,    // 5 //
    310,    // 6 //
    240,    // 7 //
    310,    // 8 //
    300     // 9 //
};
static USHORT Em2b_life_alt = 250;         // Em2b life, alternate set, normal mode; not read here
static USHORT Em2b_life_alt_easy = 200;    // Em2b life, alternate set, easy mode; not read here

// EM22_SUB.C is part of this translation unit; its tables sit between the life tables and Tongue_hit_l
#include "EM22_SUB.C"

// Em22_mv08 tongue reach by Routine_3 - EM22_TONGUE_REACH_BASE; entry 0 is not used
static USHORT Tongue_hit_l[9] =
{
    2500,    // 0 //
    3500,    // 1 //
    4600,    // 2 //
    4500,    // 3 //
    4200,    // 4 //
    3500,    // 5 //
    3000,    // 6 //
    2500,    // 7 //
    2000     // 8 //
};
// initial Routine_1 by Type & EM_TYPE_RTN_MASK
static UCHAR Normal_type_set[4] =
{
    EM22_R1_IDLE,         // 0 //
    EM22_R1_WALL_CRAWL,   // 1 //
    EM22_R1_DROP,         // 2 //
    EM22_R1_SCE_DROPWAIT  // 3 //
};
// initial Routine_1 by Type & EM_TYPE_RTN_MASK with EM_TYPE_SCE_FLG
static UCHAR Scenario_type_set[4] =
{
    EM22_R1_SCE_DROP,   // 0 //
    EM22_R1_SCE_FALL,   // 1 //
    EM22_R1_SCE_WAIT,   // 2 //
    EM22_R1_SCE_EMERGE  // 3 //
};
static WEP_BLOOD Wep_blood_tbl[20];

static ULONG Em22_Wall_escape(ENEMY_WORK* pEm, SHORT Spd, ULONG Flg)
{
    SVECTOR Ck_pos = { 1800, 0, 0, 0 };    // probe offset ahead, rotated into the wall frame
    VECTOR Vec;                            // probe point, X/Z only

    Rot_vector_super(pEm->Cdir_y, (MATRIX*)pEm->pSuper, &Ck_pos, &Ck_pos);

    Vec.vx = pEm->Pos_x + Ck_pos.vx;
    Vec.vz = pEm->Pos_z + Ck_pos.vz;
    Sca_ck_hit(&Vec, 400, 1 << pEm->nFloor, SCA_EM);

    if (G.pSca_hit_data[0])
    {
        register LONG Dir;     // facing away from the wall: wall direction << 10, plus 0x800
        register LONG Cdir;    // heading minus Dir; only whether it is 0 picks the sign

        if (EF->Wall_at == 0)
        {
            Dir = Sca_get_dir((VECTOR*)&pEm->Pos_x, G.pSca_hit_data[0]);
            Dir = ((Dir << 10) + ANGLE_180) & ANGLE_MASK;
            Cdir = (pEm->Cdir_y & ANGLE_MASK) - Dir;
            if (abs(Cdir) > ANGLE_180)
            {
                Cdir -= ANGLE_360;
            }
            if (Cdir)
            {
                EF->Wall_at = Spd;
            }
            else
            {
                EF->Wall_at = -Spd;
            }

            if (Flg)
            {
                EF->Wall_at = -EF->Wall_at;
            }
        }
        pEm->Cdir_y += (SCHAR)EF->Wall_at;
        return 1;
    }
    EF->Wall_at = 0;
    return 0;
}

static VOID Em22_set_cut_ck(ENEMY_WORK* pEm)
{
    register ULONG i = 0;
    register PARTS_W* pParts = pEm->pSin_parts_ptr;

    for (; i < 22; i++, pParts++)
    {
        pParts->Be_flg |= PARTS_BE_CUT_CK;
    }
}

static VOID Em22_no_br(ENEMY_WORK* pEm)
{
}

static VOID Em22_mv00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    EF->Gun_area = 4;

    if (EF->pTarget = Em22_search_lv0(pEm))
    {
        switch (EF->Sence_lv)
        {
        case 1:
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM22_R1_ALERT, RNO_INIT);
            break;

        case 2:

            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM22_R1_SELECT, RNO_INIT);
            return;
        }
    }
    else
    {
        switch (pEm->Routine_2)
        {
        case RNO_INIT:
        case EM22_IDLE_LOOK_AGAIN:
            EF->Wall_at = 0;
            SetMove(pEm, 3, 0, 47);
            EF->Attribute |= EM22_ATTR_MOVING;
            pEm->Routine_3++;
            if (pEm->Routine_3 >= EM22_IDLE_LOOPS)
            {
                *(USHORT*)&pEm->Routine_2 = SetActorSubState(EM22_IDLE_WALK, RNO_INIT);
                goto walk;
            }
            pEm->Routine_2 = EM22_IDLE_LOOK;
        case EM22_IDLE_LOOK:
            Spd_get(pEm, Kan, Seq, JOINT_FWD);
            if (JointMove2(pEm, Kan, Seq, JOINT_FWD, 0x55))
            {
                pEm->Routine_2 = EM22_IDLE_LOOK_AGAIN;
            }
            Add_speedXZ(pEm, 0);
            break;

        case EM22_IDLE_LOOK_REV:
            pEm->Routine_2 += JointMove2(pEm, Kan, Seq, JOINT_REV, 0x400);
            break;
        walk:
            SetMove(pEm, 1, 0, 31);

        case EM22_IDLE_WALK:
            Em22_Wall_escape(pEm, 0xC, 0);

            Spd_get(pEm, Kan, Seq, JOINT_FWD);
            if (JointMove2(pEm, Kan, Seq, JOINT_FWD, 0x80))
            {
                if (!(Rnd() & 3))
                {
                    *(USHORT*)&pEm->Routine_2 = RNO_INIT;
                }
            }
            Add_speedXYZsuper(pEm, 0, 0);
        }
    }
}

static VOID Em22_mv02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, 2, 0, 15);
        EF->Attribute &= ~EM22_ATTR_MOVING;
        EF->Gun_area = 3;
        pEm->Routine_2 = EM22_CREEP_MOVE;
    case EM22_CREEP_MOVE:
        Goto00(pEm, EF->pTarget->Pos_x, EF->pTarget->Pos_z, 0x60);
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        pEm->Spd_x /= 4;
        pEm->Spd_z /= 4;
        pEm->Routine_2 += JointMove2(pEm, Kan, Seq, JOINT_FWD, 0x100);
        Add_speedXYZsuper(pEm, 0, 0);
        break;

    case EM22_CREEP_STOP:
        SetMove(pEm, 4, 0, 15);
        *(USHORT*)&pEm->Routine_2 = SetActorSubState(EM22_CREEP_HOLD, RNO_INIT);
    case EM22_CREEP_HOLD:
        pEm->Routine_3++;
        JointMove2(pEm, Kan, Seq, JOINT_FWD, 0x100);
        if (pEm->Routine_3 >= EM22_CREEP_HOLD_END)
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM22_R1_SELECT, RNO_INIT);
        }
    }
}

static VOID Em22_mv03(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, 6, 0, 15);
        EF->Attribute |= EM22_ATTR_MOVING;
        EF->Gun_area = 4;
        pEm->Routine_2++;
    case EM22_REAR_PLAY:
        if (EF->pTarget)
        {
            Goto00(pEm, EF->pTarget->Pos_x, EF->pTarget->Pos_z, 0x20);
        }
        if (JointMove2(pEm, Kan, Seq, JOINT_REV, 0x100))
        {
            EF->Attribute &= ~EM22_ATTR_MOVING;
            EF->Gun_area = 3;
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM22_R1_BACKOFF, RNO_INIT);
        }
    }
}

static VOID Em22_mv04(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, 5, 0, 15);
        EF->Attribute |= EM22_ATTR_MOVING;
        EF->Gun_area = 4;
        pEm->Routine_2++;
    case EM22_SETTLE_PLAY:
        if (JointMove2(pEm, Kan, Seq, JOINT_FWD, 0x100))
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM22_R1_IDLE, RNO_INIT);
        }
    }
}

static VOID Em22_mv05(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register SHORT Add_dir_y;    // heading step this frame, 0 once aligned; unset on the Em22_mv13 path

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        if (!EF->pTarget)
        {
            SetMove(pEm, 4, 0, 15);
            EF->Attribute &= ~EM22_ATTR_MOVING;
            EF->Gun_area = 3;
            pEm->Routine_2 = EM22_BACKOFF_WAIT;
        }
        else
        {
            SetMove(pEm, 2, 0, 15);
            EF->Attribute &= ~EM22_ATTR_MOVING;
            EF->Gun_area = 3;
            pEm->Routine_2 = EM22_BACKOFF_STEP;
            goto rot;
        }

    case EM22_BACKOFF_WAIT:
        EF->pTarget = Em22_search_lv0(pEm);
        pEm->Routine_3++;

        JointMove2(pEm, Kan, Seq, JOINT_FWD, 0x100);

        if (EF->pTarget)
        {
            SetMove(pEm, 2, 0, 15);
            pEm->Routine_2 = EM22_BACKOFF_STEP;
        }
        else
        {
            if (pEm->Routine_3 >= EM22_BACKOFF_WAIT_END)
            {
                *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM22_R1_SETTLE, RNO_INIT);
                SetMove(pEm, 2, 0, 15);
            }

            break;
        }
    case EM22_BACKOFF_STEP:
    rot:
        if (!Goto00_ck(pEm, EF->pTarget->Pos_x, EF->pTarget->Pos_z, ANGLE_45))
        {
            if (SquareRoot0((EF->pTarget->Pos_x - pEm->Pos_x) * (EF->pTarget->Pos_x - pEm->Pos_x) + (EF->pTarget->Pos_z - pEm->Pos_z) * (EF->pTarget->Pos_z - pEm->Pos_z)) < 4000)
            {
                Add_dir_y = Goto00_ck(pEm, EF->pTarget->Pos_x, EF->pTarget->Pos_z, 0x40);
            }
            else
            {
                Add_dir_y = Goto00_ck(pEm, EF->pTarget->Pos_x, EF->pTarget->Pos_z, 0x10);

                pEm->Routine_3++;
            }
            pEm->Cdir_y += Add_dir_y;
            pEm->Spd_x = -40;
            pEm->Spd_z = 0;
            Add_speedXZ(pEm, 0);
        }
        else
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM22_R1_CHASE, RNO_INIT);
        }

        JointMove2(pEm, Kan, Seq, JOINT_FWD, 0x100);

        if (!Add_dir_y)
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM22_R1_CREEP, RNO_INIT);
        }

        if (pEm->Routine_3 > EM22_BACKOFF_STEP_MAX)
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM22_R1_BACKOFF, RNO_INIT);
        }
    }
}

static VOID Em22_mv06(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, 1, 0, 15);
        EF->Attribute |= EM22_ATTR_MOVING;
        EF->Gun_area = 4;
        pEm->Routine_2++;
    case EM22_WALKBACK_STEP:

        if (!EF->At_cnt && pEm->L_pl < 2000)
        {
            if (Goto00_ck(pEm, EF->pTarget->Pos_x, EF->pTarget->Pos_z, 0x300))
            {
                *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM22_R1_CREEP, RNO_INIT);
            }
            else
            {
                *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM22_R1_CLAW, RNO_INIT);
            }
            break;
        }

        if (pEm->L_pl > 4000)
        {
            if (EF->pTarget->Life >= 100)
            {
                if ((Rnd() & 7) < 3)
                {
                    *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM22_R1_LEAP, RNO_INIT);
                }
                else if (Rnd() & 2)
                {
                    *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM22_R1_WALK, RNO_INIT);
                }
                else
                {
                    *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM22_R1_TONGUE, RNO_INIT);
                }
            }
            if (EF->pTarget->Life < 100)
            {
                if ((Rnd() & 7) < 2)
                {
                    *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM22_R1_LEAP, RNO_INIT);
                }
                else
                {
                    *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM22_R1_WALK, RNO_INIT);
                }
            }
        }

        Spd_get(pEm, Kan, Seq, JOINT_REV);

        Add_speedXZ(pEm, 0);

        JointMove2(pEm, Kan, Seq, JOINT_REV, 0x100);
        if (pEm->Move_cnt == 0x2E)
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM22_R1_SELECT, RNO_INIT);
        }
    }
}

static VOID Em22_mv08(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    SHORT Hit;    // Goto00_ck result, then the Pl_life_down result

    SVECTOR Tmp_Svec = { 200, 0, 0, 0 };                   // tongue-launch effect offset
    register PARTS_W* pParts = &pEm->pSin_parts_ptr[9];    // part 9, the tongue-launch effect anchor

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        pEm->Routine_3 = RNO_INIT;
        if (!(EF->Attribute & EM22_ATTR_MOVING))
        {
            pEm->Routine_2++;
        }
        else
        {
            Goto00(pEm, EF->pTarget->Pos_x, EF->pTarget->Pos_z, 0x10);
            pEm->Routine_2 += Mot_play2(pEm, 6, 0xF, JOINT_REV);
            break;
        }
    case EM22_TONGUE_READY:
        if (Tongue_flg)
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM22_R1_SELECT, RNO_INIT);
            break;
        }
        Tongue_flg = pEm->Work_no;
        EF->Tongue_Rno = 1;    // starts the tongue; Timer0 is the hit flag
        SetMove(pEm, 7, 0, 3);
        EF->Attribute &= ~EM22_ATTR_MOVING;
        EF->Gun_area = 3;
        pEm->Timer0 = 0;
        *(USHORT*)&pEm->Routine_2 = SetActorSubState(EM22_TONGUE_LASH, RNO_INIT);

    case EM22_TONGUE_LASH:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        Goto00(pEm, EF->pTarget->Pos_x, EF->pTarget->Pos_z, 8);
        if (JointMove2(pEm, Kan, Seq, JOINT_FWD, 0x400))
        {
            pEm->Routine_2++;
        }

        Add_speedXZ(pEm, 0);
        if (pEm->Move_cnt == 0x11)
        {
            EspCall(0x00, 4, 2, 0x1800, 0, &pParts->Workm, &Tmp_Svec);
            Snd_se_enem(5, pEm);
        }
        break;
    case EM22_TONGUE_RETRACT:
        if (!EF->Tongue_Rno)
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM22_R1_SELECT, RNO_INIT);
        }
    }

    pEm->Routine_3++;
    if (pEm->Routine_3 >= EM22_TONGUE_HIT_FIRST && pEm->Routine_3 < EM22_TONGUE_HIT_END && !pEm->Timer0)
    {
        if (!EF->pTarget->Damage_cnt)
        {
            Hit = Goto00_ck(pEm, EF->pTarget->Pos_x, EF->pTarget->Pos_z, 0x100);

            if (!Hit && pEm->L_pl < Tongue_hit_l[pEm->Routine_3 - EM22_TONGUE_REACH_BASE])
            {
                EF->pTarget->pEnemy_ptr = pEm;
                *(ULONG*)&EF->pTarget->Routine_0 = PL_R0_DAMAGE;
                EF->pTarget->Routine_1 += Cdir_ck(pEm, (ENEMY_WORK*)&G.Player);

                Pad_vib_set0(3, 0);
                Pad_vib_fade_set(4, 255, 50, 2);
                Pad_vib_fade_set(10, 140, 50, 2);
                Hit = Pl_life_down(25, 0);

                if (Hit & 2)
                {
                    *(ULONG*)&G.Player.Routine_0 = PL_R0_DIE;
                }

                EF->At_cnt = 40;
                pEm->Timer0 = 1;
            }
        }
    }
}

static VOID Em22_mv09(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    SHORT Hit;    // Goto00_ck result, then the Pl_life_down result

    register PARTS_W* pParts = &pEm->pSin_parts_ptr[13];    // part 13, the hit effect anchor

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        pEm->Routine_3 = RNO_INIT;
        if (EF->Attribute & EM22_ATTR_MOVING)
        {
            pEm->Routine_2++;
        }
        else
        {
            pEm->Routine_2 += Mot_play2(pEm, 6, 0xF, JOINT_FWD);
            break;
        }
    case EM22_CLAW_START:
        SetMove(pEm, 21, 0, 3);
        EF->Attribute |= EM22_ATTR_MOVING;
        EF->Gun_area = 4;
        pEm->Routine_2++;
        pEm->Timer0 = 0;
    case EM22_CLAW_STRIKE:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        Goto00(pEm, EF->pTarget->Pos_x, EF->pTarget->Pos_z, 8);
        if (JointMove2(pEm, Kan, Seq, JOINT_FWD, 0x400))
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM22_R1_SELECT, RNO_INIT);
        }

        Add_speedXZ(pEm, 0);
        pEm->Routine_3++;

        if (!EF->pTarget->Damage_cnt && !pEm->Timer0)
        {
            if (pEm->Routine_3 >= EM22_CLAW_HIT_FIRST && pEm->Routine_3 < EM22_CLAW_HIT_END)
            {
                Hit = Goto00_ck(pEm, EF->pTarget->Pos_x, EF->pTarget->Pos_z, 0x154);
                if (!Hit && pEm->L_pl < 2800 && EF->pTarget->Life >= 0)
                {
                    SVECTOR Bpos;    // blood effect position: part 13 plus 200 in Y

                    EF->pTarget->pEnemy_ptr = pEm;
                    *(ULONG*)&EF->pTarget->Routine_0 = PL_R0_DAMAGE;
                    EF->pTarget->Routine_1 += Cdir_ck(pEm, (ENEMY_WORK*)&G.Player);

                    Bpos.vx = pParts->Workm.t[0];
                    Bpos.vy = pParts->Workm.t[1] + 200;
                    Bpos.vz = pParts->Workm.t[2];
                    EspCall(0x00, 0, 0, 0x2400, 0, &GsIDMATRIX, &Bpos);
                    Pad_vib_set0(5, 0);
                    Pad_vib_fade_set(11, 200, 40, 3);

                    Hit = Pl_life_down(15, 0);

                    if (Hit & 2)
                    {
                        *(ULONG*)&G.Player.Routine_0 = PL_R0_DIE;
                    }

                    EF->At_cnt = 40;

                    pEm->Timer0 = 1;
                }
            }
        }
    }
}

static VOID Em22_mv0c(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, 6, 5, 3);
        EF->Attribute |= EM22_ATTR_MOVING;
        EF->Gun_area = 4;
        *(USHORT*)&pEm->Routine_2 = SetActorSubState(EM22_STALK_RISE, RNO_INIT);
    case EM22_STALK_RISE:
        if (JointMove2(pEm, Kan, Seq, JOINT_FWD, 0x400))
        {
            SetMove(pEm, 0, 0, 0);
            *(USHORT*)&pEm->Routine_2 = SetActorSubState(EM22_STALK_WALK, RNO_INIT);
        }
        Goto00(pEm, EF->pTarget->Pos_x, EF->pTarget->Pos_z, 0x40);
        break;
    case EM22_STALK_WALK:
        if (pEm->L_pl < 2500)
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM22_R1_SELECT, RNO_INIT);
        }

        Goto00(pEm, EF->pTarget->Pos_x, EF->pTarget->Pos_z, 0x40);

        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        if (JointMove2(pEm, Kan, Seq, JOINT_FWD, ONE))
        {
            if (pEm->L_pl > 8000)
            {
                EF->Sence_lv = 1;
                *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM22_R1_IDLE, RNO_INIT);
                break;
            }

            if (pEm->L_pl < 2000)
            {
                *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM22_R1_SELECT, RNO_INIT);
            }
            else
            {
                if (!(Rnd() & 3))
                {
                    SetMove(pEm, 0, 0, 0);
                }
                *(USHORT*)&pEm->Routine_2 = SetActorSubState(EM22_STALK_WALK, RNO_INIT);
            }
        }
        Add_speedXYZsuper(pEm, 0, 0);
        break;
    case EM22_STALK_PAUSE:
        pEm->Routine_3++;
        if (pEm->Routine_3 >= EM22_STALK_PAUSE_END)
        {
            SetMove(pEm, 0, 0, 0);
            *(USHORT*)&pEm->Routine_2 = SetActorSubState(EM22_STALK_WALK, RNO_INIT);
        }
    }
}

static VOID Em22_mv0e(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, 4, 0, 15);
        EF->Attribute &= ~EM22_ATTR_MOVING;
        EF->Gun_area = 3;
        *(USHORT*)&pEm->Routine_2 = SetActorSubState(EM22_ALERT_FIRST, RNO_INIT);
        pEm->Timer0 = 0;
    case EM22_ALERT_FIRST:
        if (JointMove2(pEm, Kan, Seq, JOINT_FWD, 0x100))
        {
            SetMove(pEm, 4, 0, 3);
            pEm->Routine_2++;
        }
        break;
    case EM22_ALERT_SECOND:
        if (JointMove2(pEm, Kan, Seq, JOINT_FWD, 0x400))
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM22_R1_SETTLE, RNO_INIT);
        }
    }

    pEm->Routine_3++;
    if (pEm->Routine_3 >= EM22_ALERT_SEARCH_FRAME)
    {
        if (EF->pTarget = Em22_search_lv1(pEm))
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM22_R1_SELECT, RNO_INIT);
        }
    }
}

static VOID Em22_mv13(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        EF->Attribute |= EM22_ATTR_MOVING;
        EF->Gun_area = 4;
        SetMove(pEm, 1, 0, 15);
        pEm->Routine_2++;
    case EM22_CHASE_STEP:
        Goto00(pEm, EF->pTarget->Pos_x, EF->pTarget->Pos_z, 0x10);
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        Add_speedXZ(pEm, 0);
        if (JointMove2(pEm, Kan, Seq, JOINT_FWD, 0x100))
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM22_R1_SELECT, RNO_INIT);
        }

        if (pEm->L_pl > 4000)
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM22_R1_WALK, RNO_INIT);
        }
        else if (!EF->At_cnt && pEm->L_pl < 2000)
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM22_R1_CLAW, RNO_INIT);
        }
    }
}

static VOID Em22_mv14(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        EF->Attribute |= EM22_ATTR_MOVING;
        EF->Gun_area = 4;
        SetMove(pEm, 30, 0, 15);
        pEm->Timer0 = 0;
        pEm->Timer1 = 0;
        EF->Wall_at = 0;
        pEm->Routine_2++;
    case EM22_WALK_STEP:

        if (pEm->Sca_info & SCA_HIT_SOLID)
        {
            pEm->Timer1++;
        }
        else
        {
            pEm->Timer1 = 0;
        }

        if (pEm->Timer1 >= 6)
        {
            pEm->Timer0++;

            if (pEm->Timer1 > 20)
            {
                if (pEm->Timer1 == 21)
                {
                    EF->Wall_at = 0;
                }
                Em22_Wall_escape(pEm, 50, 0);
            }
            else
            {
                Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x32);
            }
        }
        else
        {
            if (Rnd() & 2)
            {
                Goto00(pEm, EF->pTarget->Pos_x, EF->pTarget->Pos_z, 0x32);
            }
            else
            {
                Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x32);
            }
        }

        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        JointMove2(pEm, Kan, Seq, JOINT_FWD, 0x100);
        Add_speedXZ(pEm, 0);

        if (++pEm->Timer0 >= 180)
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM22_R1_IDLE, RNO_INIT);
        }

        else if (pEm->L_pl < 2200)
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM22_R1_SELECT, RNO_INIT);
        }
    }
}

static VOID Em22_mv17(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        EF->pSca_dat = 0;
        pEm->Sce_free0 = 0;
        SetMove(pEm, 3, 0, 0);
        JointMove2(pEm, Kan, Seq, JOINT_FWD, ONE);
        EF->Gun_area = 0;
        pEm->Spd_y = 0;
        EF->Attribute |= EM22_ATTR_MOVING;
        pEm->Type |= EM_TYPE_SCE_FLG;
        pEm->Routine_2++;
    case EM22_DROP_WAIT:
        if (pEm->Sce_free0)
        {
            EF->Gun_area = 5;
            SetMove(pEm, 18, 0, 0);
            pEm->Timer0 = -1;
            pEm->Type &= ~EM_TYPE_SCE_FLG;
            pEm->Routine_2++;
        }
        break;
    case EM22_DROP_FALL:
        pEm->Spd_y += 0x48;
        pEm->Pos_y += pEm->Spd_y;
        if (JointMove2(pEm, Kan, Seq, JOINT_FWD, ONE))
        {
            SetMove(pEm, 19, 0, 0);
            pEm->Routine_2++;
        }
        break;
    case EM22_DROP_DETACH:
        {
            SVECTOR Ck_pos = { 2200, 0, 0, 0 };    // forward vector; its heading snapped to a quarter turn becomes Cdir_y

            pEm->Pos_y += 0xA8C;
            Rot_vector_super(pEm->Cdir_y, (MATRIX*)pEm->pSuper, &Ck_pos, &Ck_pos);
            G.pEm->Cdir_y = (Direction_ck(0, 0, Ck_pos.vx, Ck_pos.vz) + 0x100) & 0xC00;
            Em_init_super(pEm);
            pEm->Routine_2++;
        }
    case EM22_DROP_TO_FLOOR:
        pEm->Spd_y += 0x48;
        pEm->Pos_y += pEm->Spd_y;
        SetMove(pEm, 19, 0, 0);
        JointMove2(pEm, Kan, Seq, JOINT_FWD, ONE);
        if (pEm->Pos_y + pEm->Spd_y + 0x48 >= 0)
        {
            SetMove(pEm, 19, 0, 0);
            pEm->Routine_2++;
        }
        break;
    case EM22_DROP_LAND:
        EF->Gun_area = 4;
        pEm->Pos_y = 0;
        if (JointMove2(pEm, Kan, Seq, JOINT_FWD, ONE))
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM22_R1_IDLE, RNO_INIT);
        }
    }
    pEm->Timer0++;
}

VOID EM_MAIN(ENEMY_WORK* pEm)
{
    register PARTS_W* pParts = (PARTS_W*)pEm->pSin_parts_ptr;
    VECTOR Vec;    // part 0 world position, anchor for the contact checks

    Root_ck(pEm, (VECTOR*)&G.Player.Pos_x, 0, 0);

    if (StopFlag(STOP_EM))
    {
        return;
    }

    *(ULONG*)&Add_dir = 0;
    Add_dir.vz = 0;

    if (pEm->Damage_cnt & DAMAGE_CNT_MASK)
    {
        pEm->Damage_cnt--;
    }

    if (EF->At_cnt)
    {
        EF->At_cnt--;
    }

    Em22_routine_0[pEm->Routine_0](pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr);

    Gunarea_chg(pEm, EF->Gun_area);

    if (Add_dir.vx || Add_dir.vy || Add_dir.vz)
    {
        Rot_add_matrix(&pEm->Pos_x, &pEm->Super_vector, &pEm->Super_matrix, &Add_dir);

        pEm->Super_vector.vx = (pEm->Super_vector.vx + 0x40) & ~0x7F;
        pEm->Super_vector.vy = (pEm->Super_vector.vy + 0x40) & ~0x7F;
        pEm->Super_vector.vz = (pEm->Super_vector.vz + 0x40) & ~0x7F;
        RotMatrix(&pEm->Super_vector, (MATRIX*)pEm->pSuper);
    }

    Em22_tongue_move(pEm);

    if (!(EF->Attribute & EM22_ATTR_MUTE_SEQ_SOUND))
    {
        Em_seq_sound(pEm);
    }

    if (EF->Dm_eff_func)
    {
        EF->Dm_eff_func(pEm);
    }

    {
        register ENEMY_WORK* pEm2;     // enemy tested for contact
        register ENEMY_WORK** ppEm;    // cursor over G.pEnemy

        Vec.vx = pParts->Workm.t[0];
        Vec.vy = pParts->Workm.t[1];
        Vec.vz = pParts->Workm.t[2];

        Oba_set_ofs(pEm, &Vec);

        pEm->At_em_no = 0xFF;

        for (ppEm = G.pEnemy; ppEm != G.ppEnemy_end; ppEm++)
        {
            pEm2 = *ppEm;
            if (pEm == pEm2)
            {
                continue;
            }

            if (pEm2->Be_flg & EM_BE_ENABLED)
            {
                Oba_ck_hit(pEm2, pEm);
            }
        }
    }
    {
        VECTOR Pos;    // SCA anchor: part 1 plus the Sca_ofs offset

        SVECTOR Svec = { EF->Sca_ofs, 0, 0 };    // Sca_ofs along X, rotated by Cdir_y

        Rot_vector(pEm->Cdir_y, &Svec, &Svec);
        Pos.vx = pParts[1].Workm.t[0] + Svec.vx;
        Pos.vy = pParts[1].Workm.t[1] + Svec.vy;
        Pos.vz = pParts[1].Workm.t[2] + Svec.vz;

        Oba_set_ofs(pEm, &Pos);

        if (EF->Attribute & EM22_ATTR_SKIP_SCA_CK)
        {
            EF->Attribute &= ~EM22_ATTR_SKIP_SCA_CK;
            pEm->Sca_old_x = pEm->Atd[0].X;
            pEm->Sca_old_z = pEm->Atd[0].Z;
        }
        else
        {
            Sca_ck_em(pEm, SCA_EM);
        }
    }

    Oba_set_ofs(pEm, &Vec);
}

static VOID Em22_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    PARTS_W* pP;    // part being set up

    pEm->Damage_flg = 0;
    pEm->Damage_cnt = DAMAGE_CNT_NONE;
    pEm->Sce_flg = SCE_FLG_CLEAR;
    pEm->Down_cnt = 0;

    G.pPldamage_Em[18] = EM_PLDM;

    SetMove(pEm, 1, 0, 0);
    JointMove2(pEm, Kan, Seq, JOINT_FWD, 0x100);

    pEm->Be_flg |= EM_BE_SUPER_MATRIX;

    pP = &pEm->pSin_parts_ptr[8];
    pEm->Neck_flg = 0;
    pEm->Neck_no = 8;
    PartsNeck(pP)->N_rot_y = 0;
    PartsNeck(pP)->N_rot_z = 0;
    PartsNeck(pP)->Add_dir_y = 0x60;
    PartsNeck(pP)->Add_dir_z = 0x60;
    PartsNeck(pP)->L_rot_y = ANGLE_45;
    PartsNeck(pP)->L_rot_z = 0x138;

    pP = &pEm->pSin_parts_ptr[22];
    pP->Be_flg = 0;
    pP->pSuper = (ULONG*)&pEm->pSin_parts_ptr[8].Workm;
    pP->pOya_parts = (ULONG*)&pEm->pSin_parts_ptr[8];
    pP->Pos_x = 0;
    pP->Pos_y = 0;
    pP->Pos_z = 0;
    pP->Cdir_x = ANGLE_90;
    pP->Cdir_y = 0;
    pP->Cdir_z = ANGLE_90;
    RotMatrix((SVECTOR*)&pP->Cdir_x, (MATRIX*)pP->M);

    Tongue_flg = 0;

    if (SysFlag(SYS_WESTERN_VER))
    {
        if (SysFlag(SYS_EASY_MODE))
        {
            pEm->Life = Em22_life_alt_easy[Rnd() & 0xF];
            if (Flg_ck(G.SaveData.Common_flg, COMMON_FLG_164))
            {
                pEm->Life -= 20;
            }
        }
        else
        {
            pEm->Life = Em22_life_alt[Rnd() & 0xF];
            if (Flg_ck(G.SaveData.Common_flg, COMMON_FLG_164))
            {
                pEm->Life -= 10;
            }
        }
    }
    else
    {
        if (SysFlag(SYS_EASY_MODE))
        {
            pEm->Life = Em22_life_easy[Rnd() & 0xF];
            if (Flg_ck(G.SaveData.Common_flg, COMMON_FLG_164))
            {
                pEm->Life -= 20;
            }
        }
        else
        {
            pEm->Life = Em22_life[Rnd() & 0xF];
            if (Flg_ck(G.SaveData.Common_flg, COMMON_FLG_164))
            {
                pEm->Life -= 10;
            }
        }
    }

    pEm->Super_vector.vx = pEm->Super_vector.vy = pEm->Super_vector.vz = 0;
    pEm->Super_matrix = GsIDMATRIX;

    EF->pTarget = (ENEMY_WORK*)&G.Player;

    pEm->Timer0 = pEm->Timer1 = 0;
    EF->pSca_dat = 0;
    EF->Sence_lv = 0;
    EF->Attribute = 0;
    EF->At_cnt = 0;
    EF->Tongue_Rno = 0;
    EF->Kage_Rno = 0;
    EF->Kage_x = 0x44C;
    EF->Kage_z = 0x352;
    EF->Sca_ofs = -500;
    EF->Dm_eff_rtn = 0;
    EF->Dm_eff_func = 0;

    pEm->Be_flg &= ~(EM_BE_DYING | SC_AT);

    *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM22_R1_IDLE, RNO_INIT);
    if (pEm->Type & EM_TYPE_SCE_FLG)
    {
        pEm->Routine_1 = Scenario_type_set[pEm->Type & EM_TYPE_RTN_MASK];
    }
    else
    {
        pEm->Routine_1 = Normal_type_set[pEm->Type & EM_TYPE_RTN_MASK];
    }

    Add_dir.vx = Add_dir.vy = Add_dir.vz = 0;
    switch ((pEm->Type >> EM_TYPE_PLACE_SHIFT) & EM_TYPE_PLACE_MASK)
    {
    case EM_TYPE_PLACE_FLOOR:

        Em22_Atd_set_1(pEm);
        break;
    case EM_TYPE_PLACE_WALL0:
        Add_dir.vz = ANGLE_90;
        pEm->Timer3 = 0;
        pEm->Be_flg |= SC_AT;
        Em22_Atd_set_2(pEm);
        break;
    case EM_TYPE_PLACE_WALL2:
        Add_dir.vz = -ANGLE_90;
        pEm->Timer3 = 2;
        Em22_Atd_set_2(pEm);
        pEm->Be_flg |= SC_AT;
        break;
    case EM_TYPE_PLACE_WALL3:
        Add_dir.vx = -ANGLE_90;
        pEm->Timer3 = 3;
        Em22_Atd_set_2(pEm);
        pEm->Be_flg |= SC_AT;
        break;
    case EM_TYPE_PLACE_WALL1:
        Add_dir.vx = ANGLE_90;
        pEm->Timer3 = 1;
        Em22_Atd_set_2(pEm);
        pEm->Be_flg |= SC_AT;
        break;
    case EM_TYPE_PLACE_CEILING:
        Add_dir.vx = ANGLE_180;
        Add_dir.vy = ANGLE_180;
        Em22_Atd_set_1(pEm);
        break;
    }

    pEm->Be_flg &= ~EM_BE_HIT_PART_MASK;
    pEm->Be_flg |= (EM_BE_HIT_PART0 | EM_BE_HIT_PART1);

    Kage_work_set((ULONG*)&pEm->pKage_work, 0, EF->Kage_x | (EF->Kage_z << 16), 0, (VECTOR*)pEm->pSin_parts_ptr[2].Workm.t);

    ((KAGE_WORK*)pEm->pKage_work)->Off_x = 250;

    pP = &pEm->pSin_parts_ptr[0];    // parts 0 and 1 start at the enemy position
    pP->Workm.t[0] = pEm->Pos_x;
    pP->Workm.t[1] = pEm->Pos_y;
    pP->Workm.t[2] = pEm->Pos_z;
    pP = &pEm->pSin_parts_ptr[1];
    pP->Workm.t[0] = pEm->Pos_x;
    pP->Workm.t[1] = pEm->Pos_y;
    pP->Workm.t[2] = pEm->Pos_z;

    pEm->pTbefore_func = Shadow_move;
}

static VOID Em22_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Em22_mv[pEm->Routine_1](pEm, Kan, Seq);
}

static VOID Em22_mv01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    SVECTOR Ck_pos = { 2200, 0, 0, 0 };     // probe offset for Wall_turn_ck
    VECTOR Vec;                             // wall centre destination for Goto00_super
    register SCA_DATA** ppSca_data;         // cursor over the null-terminated wall list
    register LONG Dir;                      // Sca_get_dir: nearest edge of the wall box, 0..3
    register LONG Dis;                      // distance from the enemy to that edge
    register LONG Best_dis = 0x7FFFFFFF;    // nearest distance so far
    register GLOBAL* pG = &G;

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        pEm->Move_no = 1;
        pEm->Routine_2++;
    case EM22_RETREAT_CROUCH:
        if (EF->Attribute & EM22_ATTR_MOVING)
        {
            pEm->Routine_2++;
        }
        else
        {
            pEm->Routine_2 += Mot_play2(pEm, 6, 0xF, JOINT_FWD);
            break;
        }
    case EM22_RETREAT_FIND:
        EF->Attribute |= EM22_ATTR_MOVING;
        EF->Gun_area = 4;

        Sca_search(SCA_AREA_ALL, SCA_EM_WALL, -1);

        ppSca_data = pG->pSca_hit_data;
        do
        {
            Dir = Sca_get_dir((VECTOR*)&pEm->Pos_x, *ppSca_data);
            switch (Dir)
            {
            case 0:
                Dis = abs(pEm->Pos_x - ((*ppSca_data)->X + (*ppSca_data)->W));
                break;
            case 1:
                Dis = abs((*ppSca_data)->Z - pEm->Pos_z);
                break;
            case 2:
                Dis = abs((*ppSca_data)->X - pEm->Pos_x);
                break;
            case 3:
                Dis = abs(pEm->Pos_z - ((*ppSca_data)->Z + (*ppSca_data)->D));
            }

            if (Dis < Best_dis)
            {
                Best_dis = Dis;
                EF->pDest_wall = *ppSca_data;
            }
        }
        while (*++ppSca_data);

        EF->Dest_x = EF->pDest_wall->X + (EF->pDest_wall->W >> 1);
        EF->Dest_z = EF->pDest_wall->Z + (EF->pDest_wall->D >> 1);

        pEm->Move_cnt = 1;
        pEm->Timer0 = 0;
        pEm->Routine_2++;

    case EM22_RETREAT_WALK:

        Vec.vx = EF->Dest_x;
        Vec.vy = pEm->Pos_y;
        Vec.vz = EF->Dest_z;
        Goto00_super(pEm, &Vec, 0x40);

        if (pEm->Sca_info & SCA_HIT_SOLID)
        {
            pEm->Timer1++;
        }

        if (pEm->Timer0 >= 0xB4)
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM22_R1_IDLE, RNO_INIT);
        }

        if (Wall_turn_ck(pEm, &Ck_pos))
        {
            Wall_turn_init(pEm);
            EF->Attribute |= (EM22_ATTR_WALL_CLIMB_UP | EM22_ATTR_WALL_CLIMB_DOWN);
            pEm->Be_flg |= EM_BE_FALLING;
            pEm->Routine_2++;
        }

        Mot_play2_sp(pEm, 0, 0xF, JOINT_FWD);
        break;

    case EM22_RETREAT_TURN1:
        if (Mot_play2(pEm, 0x11, 0xF, JOINT_FWD))
        {
            Wall_turn_end(pEm);
            EF->Attribute &= ~EM22_ATTR_WALL_CLIMB_UP;
            pEm->Routine_2++;
            break;
        }
        Wall_turning(pEm);
        break;

    case EM22_RETREAT_CLIMB:
        if (Wall_turn_ck(pEm, &Ck_pos))
        {
            pEm->Be_flg &= ~EM_BE_FALLING;
            EF->Attribute &= ~EM22_ATTR_MOVING;
            EF->Gun_area = 1;
            Wall_turn_init(pEm);
            pEm->Routine_2++;
        }

        Mot_play2_sp(pEm, 0, 0xF, JOINT_FWD);
        break;
    case EM22_RETREAT_TURN2:
        if (Mot_play2(pEm, 0x11, 0xF, JOINT_FWD))
        {
            Wall_turn_end(pEm);
            EF->Attribute &= ~EM22_ATTR_WALL_CLIMB_DOWN;
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM22_R1_WALL_CHASE, RNO_INIT);
            break;
        }
        Wall_turning(pEm);
    }
}

static VOID Em22_mv07(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    static SVECTOR Ck_pos = { 2200, 0, 0, 0 };    // probe offset for Em22_wall_hosei
    register LONG Wall_dir;                       // Em22_wall_hosei result: wall direction or status bits
    SVECTOR Svec;                                 // corner step offset, rotated to the new heading

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, 1, 0, 15);
        EF->Attribute |= EM22_ATTR_MOVING;
        EF->Gun_area = 4;
        pEm->Routine_2 = EM22_WCRAWL_MOVE;
    case EM22_WCRAWL_MOVE:

        Wall_dir = Em22_wall_hosei(pEm, &Ck_pos);

        if (Em22_search_lv0(pEm))
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM22_R1_WALL_LEAVE, RNO_INIT);
            break;
        }

        if (Wall_dir & 0x20000000)
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM22_R1_WALL_LEAVE, RNO_INIT);
            break;
        }

        if (Wall_dir < 0)
        {
            goto next;
        }

        pEm->Be_flg |= EM_BE_FALLING;
        if (Wall_dir & 0x40000000)
        {
            pEm->Routine_2 = EM22_WCRAWL_OUTER;
            goto deko;
        }
        pEm->Routine_2 = EM22_WCRAWL_INNER;
        EF->Wall_dir_new = Wall_dir;
        goto boko;

    next:

        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        JointMove2(pEm, Kan, Seq, JOINT_FWD, 0x100);
        Add_speedXYZsuper(pEm, 0, 0);

        break;

    case EM22_WCRAWL_INNER:
    boko:

        SetMove(pEm, 17, 0, 15);
        pEm->Routine_2 = EM22_WCRAWL_INNER_PLAY;
    case EM22_WCRAWL_INNER_PLAY:
        if (JointMove2(pEm, Kan, Seq, JOINT_FWD, 0x100))
        {
            Add_dir.vy = ((UCHAR)pEm->Timer2 - (UCHAR)pEm->Timer3) << 10;
            Add_dir.vy += ((UCHAR)pEm->Timer2 - EF->Wall_dir_new) << 10;

            Svec.vx = 0x69D;
            Svec.vz = 0;
            Rot_vector(((UCHAR)pEm->Timer2 << 10) + Add_dir.vy, &Svec, &Svec);

            if (EF->Wall_dir_new & 1)
            {
                pEm->Pos_x += Svec.vx;
                pEm->Pos_z = Sca_get_pos(EF->Wall_dir_new, EF->pSca_dat);
            }
            else
            {
                pEm->Pos_z += Svec.vz;
                pEm->Pos_x = Sca_get_pos(EF->Wall_dir_new, EF->pSca_dat);
            }

            pEm->Timer3 = EF->Wall_dir_new;
            EF->Attribute |= EM22_ATTR_SKIP_SCA_CK;

            pEm->Be_flg &= ~EM_BE_FALLING;
            pEm->Routine_2 = RNO_INIT;
        }
        break;

    case EM22_WCRAWL_OUTER:
    deko:
        SetMove(pEm, 16, 0, 15);
        pEm->Routine_2 = EM22_WCRAWL_OUTER_PLAY;
    case EM22_WCRAWL_OUTER_PLAY:
        if (JointMove2(pEm, Kan, Seq, JOINT_FWD, 0x100))
        {
            Add_dir.vy = ((UCHAR)pEm->Timer2 << 10) - ((UCHAR)pEm->Timer3 << 10);

            Svec.vx = 0x670;
            Svec.vz = 0;
            Rot_vector(((UCHAR)pEm->Timer2 << 10) + Add_dir.vy, &Svec, &Svec);

            pEm->Timer3 = ((UCHAR)pEm->Timer3 + (Add_dir.vy >> 10)) & 3;

            if (pEm->Timer3 & 1)
            {
                pEm->Pos_x += Svec.vx;
                pEm->Pos_z = Sca_get_pos((UCHAR)pEm->Timer3, EF->pSca_dat);
            }
            else
            {
                pEm->Pos_z += Svec.vz;
                pEm->Pos_x = Sca_get_pos((UCHAR)pEm->Timer3, EF->pSca_dat);
            }

            pEm->Be_flg &= ~EM_BE_FALLING;
            pEm->Routine_2 = RNO_INIT;
        }
    }
}

static VOID Em22_mv0a(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register LONG Dir;                    // Get_dir_pl result
    SVECTOR Unused = { 0, 400, 0, 0 };    // never read

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        pEm->Spd_x = 0;
        pEm->Spd_z = 0;
        pEm->Spd_y = 0;
        EF->Spd_x_add = 0;
        EF->Spd_y_add = 0;
        pEm->Timer0 = 0;
        EF->Ground_y = pEm->Pos_y;
        if (!(EF->Attribute & EM22_ATTR_MOVING))
        {
            pEm->Routine_2 = EM22_LEAP_TAKEOFF;
            goto jump;
        }
        SetMove(pEm, 6, 0, 3);
        pEm->Routine_2++;
    case EM22_LEAP_CROUCH:
        pEm->Routine_2 += JointMove2(pEm, Kan, Seq, JOINT_REV, 0x400);
        break;
    case EM22_LEAP_TAKEOFF:
    jump:
        EF->Gun_area = 3;
        EF->Spd_x_add = -10;
        EF->Spd_y_add = 0;
        EF->Attribute &= ~EM22_ATTR_MOVING;
        Snd_se_enem(8, pEm);
        pEm->Routine_2++;
    case EM22_LEAP_AIM:
        pEm->Routine_2 += Mot_play2(pEm, 0x1F, 0, JOINT_FWD);
        Goto00(pEm, EF->pTarget->Pos_x, EF->pTarget->Pos_z, 6);
        break;
    case EM22_LEAP_LAUNCH:
        pEm->Spd_x = 550;
        pEm->Spd_y = -245;
        EF->Spd_x_add = -8;
        EF->Spd_y_add = 35;
        pEm->Pos_y -= 0x72F;
        EF->Attribute |= EM22_ATTR_JUMP_FALL;
        pEm->Routine_2++;
    case EM22_LEAP_FLIGHT:
        pEm->Routine_2 += Mot_play2(pEm, 0x20, 0, JOINT_FWD);
        Goto00(pEm, EF->pTarget->Pos_x, EF->pTarget->Pos_z, 0x20);

        if (!EF->pTarget->Damage_cnt)
        {
            if (pEm->Move_cnt >= 11 && pEm->Move_cnt < 15)
            {
                Dir = Get_dir_pl(pEm);
                if (Dir >= -199 && Dir < 712 && pEm->L_pl < 2200 && !pEm->Timer0)
                {
                    EF->Dm_eff_func = func_80104204;
                    EF->Dm_eff_rtn = 0;
                    pEm->Timer0 = 1;
                    EF->pTarget->pEnemy_ptr = pEm;
                    Pad_vib_set0(10, 0);
                    Pad_vib_fade_set(22, 255, 50, 3);
                    Pad_vib_fade_set(12, 55, 40, 22);
                    Pl_life_down(EF->pTarget->Life >= 111 ? 100 : 80, 0);
                    Snd_se_enem(10, pEm);
                    if (EF->pTarget->Life < 0)
                    {
                        *(ULONG*)&G.Player.Routine_0 = PL_R0_DIE;
                        EF->pTarget->Life = -1;
                        G.System_flg |= SYS_GAME_OVER | SYS_DIE_BLOOD;
                        G.Player.Timer0 = Cdir_ck(pEm, (ENEMY_WORK*)&G.Player);
                    }
                    else
                    {
                        if (EF->pTarget->Life < 40)
                        {
                            EF->pTarget->Life = 40;
                        }
                        *(ULONG*)&EF->pTarget->Routine_0 = SetActorState(PL_R0_DAMAGE, PL_R1_DM_STAGGER_0, RNO_INIT);
                        EF->pTarget->Routine_1 += Cdir_ck(pEm, (ENEMY_WORK*)&G.Player);
                    }
                }
            }
        }
        break;
    case EM22_LEAP_DESCEND:
        SetMove(pEm, 32, 28, 0);
        if (pEm->Pos_y <= EF->Ground_y - 0x60F)
        {
            break;
        }
        EF->Spd_x_add = -60;
        pEm->Spd_y = 0;
        EF->Spd_y_add = 0;
        pEm->Pos_y = EF->Ground_y;
        EF->Attribute &= ~EM22_ATTR_JUMP_FALL;
        pEm->Routine_2++;
    case EM22_LEAP_LAND:
        if (Mot_play2(pEm, 0x21, 0, JOINT_FWD))
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM22_R1_SELECT, RNO_INIT);
        }
    }

    pEm->Pos_y += pEm->Spd_y;
    Add_speedXZ(pEm, 0);
    pEm->Spd_x += EF->Spd_x_add;
    pEm->Spd_y += EF->Spd_y_add;
    if (pEm->Spd_x < 0)
    {
        EF->Spd_x_add = 0;
        pEm->Spd_x = 0;
    }
}

static VOID func_80104204(ENEMY_WORK* pEm)
{
    SVECTOR Pos[4] =    // effect offsets on the player, one per two steps, rotated by G.Player.Timer0 << 11
    {
        { 350, -400,  400, 0 },    // 0 //
        { 350, -300,  250, 0 },    // 1 //
        { 350, -200,  100, 0 },    // 2 //
        { 350, -100,  -50, 0 }     // 3 //
    };

    if (!(EF->Dm_eff_rtn & 1))
    {
        Rot_vector(G.Player.Timer0 << 11, &Pos[EF->Dm_eff_rtn >> 1], &Pos[EF->Dm_eff_rtn >> 1]);
        Set_esp_s((ENEMY_WORK*)&G.Player, 0, ESP_TYPE(2, 0), 0x2400, 0, 0, &Pos[EF->Dm_eff_rtn >> 1]);
    }
    if (++EF->Dm_eff_rtn == 7)
    {
        EF->Dm_eff_func = 0;
    }
}

static VOID Em22_mv0b(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        EF->pSca_dat = 0;
        SetMove(pEm, 3, 0, 0);
        EF->Attribute |= EM22_ATTR_MOVING;
        EF->Gun_area = 0;
        pEm->Spd_y = 0;
        pEm->Routine_2++;
    case EM22_DROP_WAIT:
        JointMove2(pEm, Kan, Seq, JOINT_FWD, ONE);

        if (EF->Sence_lv == 2 || (EF->pTarget = Em22_search_lv0(pEm)))
        {
            EF->Gun_area = 5;
            SetMove(pEm, 18, 0, 0);
            pEm->Timer0 = -1;
            pEm->Routine_2++;
        }
        break;
    case EM22_DROP_FALL:
        pEm->Spd_y += 0x48;
        pEm->Pos_y += pEm->Spd_y;
        if (JointMove2(pEm, Kan, Seq, JOINT_FWD, ONE))
        {
            pEm->Routine_2++;
            SetMove(pEm, 19, 0, 0);
        }
        break;
    case EM22_DROP_DETACH:
        {
            SVECTOR Ck_pos = { 2200, 0, 0, 0 };    // forward vector; its heading snapped to a quarter turn becomes Cdir_y

            pEm->Pos_y += 0xA8C;
            Rot_vector_super(pEm->Cdir_y, (MATRIX*)pEm->pSuper, &Ck_pos, &Ck_pos);
            G.pEm->Cdir_y = (Direction_ck(0, 0, Ck_pos.vx, Ck_pos.vz) + 0x100) & 0xC00;
            Em_init_super(pEm);
            pEm->Routine_2++;
        }
    case EM22_DROP_TO_FLOOR:
        pEm->Spd_y += 0x48;
        pEm->Pos_y += pEm->Spd_y;
        SetMove(pEm, 19, 0, 0);
        JointMove2(pEm, Kan, Seq, JOINT_FWD, ONE);

        if (pEm->Pos_y + pEm->Spd_y + 0x48 >= 0)
        {
            SetMove(pEm, 19, 0, 0);
            pEm->Routine_2++;
        }
        break;

    case EM22_DROP_LAND:
        EF->Gun_area = 4;
        pEm->Pos_y = 0;
        if (JointMove2(pEm, Kan, Seq, JOINT_FWD, ONE))
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM22_R1_IDLE, RNO_INIT);
        }
    }
    pEm->Timer0++;
}

static VOID Em22_mv0d(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register LONG Tmp;    // Timer3 - Timer2, divided by -3 when its magnitude is over 1; its sign picks the motion

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        pEm->Timer0 = 0;
        pEm->Timer1 = 0;    // height offset in case 1, joint direction in case 3
        pEm->Be_flg |= (EM_BE_FALLING | SC_AT);
        pEm->Damage_cnt |= DAMAGE_CNT_HOLD;

        Tmp = (UCHAR)pEm->Timer3 - (UCHAR)pEm->Timer2;
        if (abs(Tmp) > 1)
        {
            Tmp /= -3;
        }

        if (pEm->Pos_y >= pEm->Ground - 0x903)
        {
            if (pEm->Pos_y > pEm->Ground - 0x631 || pEm->Pos_y < pEm->Ground - 0x66D)
            {
                pEm->Timer1 = -(pEm->Pos_y + 0x64F) + pEm->Ground;
                pEm->Spd_y = pEm->Timer1 / 22;
            }
            else
            {
                pEm->Spd_y = 0;
                pEm->Pos_y = pEm->Ground - 0x64F;
            }
            if (Tmp < 0)
            {
                SetMove(pEm, 26, 0, 15);
            }
            else
            {
                SetMove(pEm, 12, 0, 15);
            }
            pEm->Routine_2++;
        }
        else
        {
            SetMove(pEm, 27, 0, 15);
            if (Tmp < 0)
            {
                pEm->Timer1 = JOINT_REV;
            }
            pEm->Routine_2 = EM22_WLEAVE_DESCEND;
            Em22_Atd_set_1(pEm);
            goto side;
        }
    case EM22_WLEAVE_HOP:
        if (pEm->Timer1 < -20 || pEm->Timer1 > 20)
        {
            pEm->Timer1 -= pEm->Spd_y;
            pEm->Pos_y += pEm->Spd_y;
        }

        if (JointMove2(pEm, Kan, Seq, JOINT_FWD, 0x100))
        {
            SVECTOR Vec = { 0x64F, 0, 0, 0 };    // step off the wall, rotated by the wall direction

            Rot_vector((UCHAR)pEm->Timer3 << 10, &Vec, &Vec);
            pEm->Pos_x += Vec.vx;
            pEm->Pos_z += Vec.vz;
            pEm->Pos_y = 0;
            Em_init_super(pEm);
            pEm->Cdir_y = (UCHAR)pEm->Timer2 << 10;
            EF->pSca_dat = 0;
            pEm->Routine_2++;
        }
        break;

    case EM22_WLEAVE_STAND:
        pEm->Move_cnt = 0;
        Mot_play2_spxz(pEm, 3, 3, JOINT_FWD);
        EF->Attribute |= EM22_ATTR_MOVING;
        EF->Gun_area = 4;
        pEm->Timer0++;
        pEm->Be_flg &= ~(EM_BE_FALLING | SC_AT);
        pEm->Damage_cnt &= ~DAMAGE_CNT_HOLD;
        if (pEm->Timer0 >= 4)
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM22_R1_ALERT, RNO_INIT);
        }
        break;

    case EM22_WLEAVE_DESCEND:
    side:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        if (JointMove2(pEm, Kan, Seq, pEm->Timer1, 0x100))
        {
            pEm->Routine_2 = RNO_INIT;
        }

        if (pEm->Timer1 != JOINT_FWD)
        {
            Add_speedXYZsuper(pEm, ANGLE_180, 0);
        }
        else
        {
            Add_speedXYZsuper(pEm, 0, 0);
        }
    }
}

static VOID Em22_mv0f(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register SHORT Dir;    // target bearing from the heading, folded to 0..0x800, then its Branch band (0 ahead .. 3 behind)

    if (EF->pTarget->Life < 0 || pEm->Routine_0 == EM_R0_DEAD)
    {
        *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM22_R1_ALERT, RNO_INIT);
        goto exit;
    }

    if ((pEm->Type & TYPE_22_WALL_RETREAT) && pEm->Life < 50)
    {
        if (!(Rnd() & 3))
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM22_R1_WALL_RETREAT, RNO_INIT);
            goto exit;
        }
    }

    Dir = Direction_ck(pEm->Pos_x, pEm->Pos_z, EF->pTarget->Pos_x, EF->pTarget->Pos_z);

    Dir = (Dir - pEm->Cdir_y) & ANGLE_MASK;
    if (Dir > ANGLE_180)
    {
        Dir = ANGLE_360 - Dir;
    }
    Dir = Branch(Dir, 0x100, ANGLE_45, (ANGLE_90 + ANGLE_45));

    switch (Branch(pEm->L_pl, 2500, 4500, 6500))
    {
    case BRANCH_BAND_0:

        switch (Dir)
        {
        case BRANCH_BAND_0:
            if (!EF->At_cnt)
            {
                if (!(Rnd() & 3))
                {
                    *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM22_R1_CLAW, RNO_INIT);
                    goto exit;
                }
            }
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM22_R1_WALK_BACK, RNO_INIT);
            goto exit;

        case BRANCH_BAND_1:
            if (!EF->At_cnt)
            {
                if (!(Rnd() & 3))
                {
                    *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM22_R1_CLAW, RNO_INIT);
                    goto exit;
                }
            }
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM22_R1_WALK_BACK, RNO_INIT);
            goto exit;

        case BRANCH_BAND_2:
        case BRANCH_BAND_3:
            if (!EF->At_cnt)
            {
                if (!(Rnd() & 3))
                {
                    *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM22_R1_CLAW, RNO_INIT);
                    goto exit;
                }
                *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM22_R1_CREEP, RNO_INIT);
                goto exit;
            }
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM22_R1_WALK_BACK, RNO_INIT);
            goto exit;
        }
        break;

    case BRANCH_BAND_1:

        switch (Dir)
        {
        case BRANCH_BAND_0:
            if (!EF->At_cnt)
            {
                if (EF->pTarget->Life >= 100)
                {
                    if ((Rnd() & 7) < 3)
                    {
                        *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM22_R1_LEAP, RNO_INIT);
                    }
                    else if (Rnd() & 2)
                    {
                        *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM22_R1_CHASE, RNO_INIT);
                    }
                    else
                    {
                        *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM22_R1_TONGUE, RNO_INIT);
                    }
                }
                if (EF->pTarget->Life < 100)
                {
                    if ((Rnd() & 7) < 2)
                    {
                        *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM22_R1_LEAP, RNO_INIT);
                    }
                    else
                    {
                        *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM22_R1_TONGUE, RNO_INIT);
                    }
                }
                goto exit;
            }
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM22_R1_CHASE, RNO_INIT);
            goto exit;
        case BRANCH_BAND_1:
            if (EF->At_cnt)
            {
                if (!(Rnd() & 1))
                {
                    *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM22_R1_CHASE, RNO_INIT);
                    goto exit;
                }
                *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM22_R1_WALK_BACK, RNO_INIT);
                goto exit;
            }
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM22_R1_TONGUE, RNO_INIT);
            goto exit;

        case BRANCH_BAND_2:
        case BRANCH_BAND_3:
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM22_R1_CREEP, RNO_INIT);
            goto exit;
        }
        break;

    case BRANCH_BAND_2:

        switch (Dir)
        {
        case BRANCH_BAND_0:
            if (!(EF->Attribute & EM22_ATTR_DM_RECOVER))
            {
                if (EF->pTarget->Life >= 100)
                {
                    if ((Rnd() & 7) < 5)
                    {
                        *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM22_R1_LEAP, RNO_INIT);
                    }
                    else
                    {
                        *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM22_R1_CHASE, RNO_INIT);
                    }
                }
                if (EF->pTarget->Life < 100)
                {
                    if ((Rnd() & 7) < 2)
                    {
                        *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM22_R1_LEAP, RNO_INIT);
                    }
                    else
                    {
                        *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM22_R1_CHASE, RNO_INIT);
                    }
                }
                goto exit;
            }
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM22_R1_CHASE, RNO_INIT);
            goto exit;

        case BRANCH_BAND_1:
            if (!(Rnd() & 3))
            {
                *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM22_R1_CREEP, RNO_INIT);
                goto exit;
            }
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM22_R1_CHASE, RNO_INIT);
            goto exit;

        case BRANCH_BAND_2:
        case BRANCH_BAND_3:
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM22_R1_WALK, RNO_INIT);
            goto exit;
        }

        break;

    case BRANCH_BAND_3:

        if (pEm->L_pl < 10000 || EF->Sence_lv != 2)
        {
            EF->Sence_lv = 2;
            switch (Dir)
            {
            case BRANCH_BAND_0:
            case BRANCH_BAND_1:
            case BRANCH_BAND_2:
                if (EF->pTarget->Life >= 100)
                {
                    if ((Rnd() & 7) < 5)
                    {
                        *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM22_R1_LEAP, RNO_INIT);
                    }
                    else
                    {
                        *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM22_R1_WALK, RNO_INIT);
                    }
                }
                if (EF->pTarget->Life < 100)
                {
                    if ((Rnd() & 7) < 2)
                    {
                        *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM22_R1_LEAP, RNO_INIT);
                    }
                    else
                    {
                        *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM22_R1_WALK, RNO_INIT);
                    }
                }
                goto exit;

            case BRANCH_BAND_3:
                *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM22_R1_STALK, RNO_INIT);
                goto exit;
            }
            break;
        }
        *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM22_R1_STALK, RNO_INIT);
    }

exit:
    if (pEm->Routine_1 != EM22_R1_SELECT)
    {
        Em22_mv[pEm->Routine_1](pEm, Kan, Seq);
    }

    EF->Attribute &= ~EM22_ATTR_DM_RECOVER;
}

static VOID Em22_mv10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        pEm->Move_cnt = 0;
        Mot_play2_spxz(pEm, 3, 0, JOINT_FWD);
        if (pEm->Sce_free0)
        {
            pEm->Sce_free0 = 0;
            pEm->Type &= ~EM_TYPE_SCE_FLG;
            pEm->Routine_2++;
            pEm->Spd_y = 0;
        }
        break;

    case EM22_SCEDROP_FALL:
        pEm->Spd_y += 0x48;
        pEm->Pos_y += pEm->Spd_y;
        pEm->Routine_2 += Mot_play2(pEm, 0x12, 0, JOINT_FWD);
        break;

    case EM22_SCEDROP_DETACH:
        {
            SVECTOR Ck_pos = { 2200, 0, 0, 0 };    // forward vector; its heading snapped to a quarter turn becomes Cdir_y

            pEm->Pos_y += 0xA8C;
            Rot_vector_super(pEm->Cdir_y, (MATRIX*)pEm->pSuper, &Ck_pos, &Ck_pos);
            G.pEm->Cdir_y = (Direction_ck(0, 0, Ck_pos.vx, Ck_pos.vz) + 0x100) & 0xC00;
            Em_init_super(pEm);
            SetMove(pEm, 19, 0, 0);
            pEm->Routine_2++;
        }
    case EM22_SCEDROP_TO_FLOOR:
        pEm->Spd_y += 0x48;
        pEm->Pos_y += pEm->Spd_y;
        pEm->Move_cnt = 0;
        JointMove2(pEm, Kan, Seq, JOINT_FWD, 0x100);

        if (pEm->Pos_y + pEm->Spd_y + 0x48 >= 0)
        {
            EF->Gun_area = 3;
            Em22_Atd_set_1(pEm);
            pEm->Be_flg &= ~SC_AT;    // Em22_Atd_set_1 does not clear it
            pEm->Move_no = 0;
            pEm->Routine_2++;
        }
        break;

    case EM22_SCEDROP_LAND:
        pEm->Pos_y = 0;
        pEm->Routine_2 += Mot_play2(pEm, 0x13, 0, JOINT_FWD);
        break;

    case EM22_SCEDROP_WAIT:
        Mot_play2_spxz(pEm, 3, 3, JOINT_FWD);
        EF->Attribute |= EM22_ATTR_MOVING;
        EF->Gun_area = 4;
        if (pEm->Sce_free0)
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM22_R1_ALERT, RNO_INIT);
        }
    }
}

static VOID Em22_mv11(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        pEm->Move_cnt = 0;
        Mot_play2_spxz(pEm, 3, 0, JOINT_FWD);
        if (pEm->Sce_free0)
        {
            pEm->Sce_free0 = 0;
            pEm->Type &= ~EM_TYPE_SCE_FLG;
            pEm->Routine_2++;
            pEm->Spd_y = 0;
            SetMove(pEm, 19, 0, 15);
        }
        break;

    case EM22_SCEFALL_FALL:
        pEm->Spd_y += 0x48;
        pEm->Pos_y += pEm->Spd_y;
        pEm->Move_cnt = 0;
        JointMove2(pEm, Kan, Seq, JOINT_FWD, 0x100);

        if (pEm->Pos_y + pEm->Spd_y + 0x48 >= 0)
        {
            EF->Gun_area = 3;
            Snd_se_enem(2, pEm);
            Em22_Atd_set_1(pEm);
            pEm->Be_flg &= ~SC_AT;    // Em22_Atd_set_1 does not clear it
            pEm->Move_no = 0;
            pEm->Routine_2++;
        }
        break;

    case EM22_SCEFALL_LAND:
        pEm->Pos_y = 0;
        pEm->Routine_2 += Mot_play2(pEm, 0x13, 0, JOINT_FWD);
        break;

    case EM22_SCEFALL_WAIT:
        Mot_play2_spxz(pEm, 3, 3, JOINT_FWD);
        EF->Attribute |= EM22_ATTR_MOVING;
        EF->Gun_area = 4;
        if (pEm->Sce_free0)
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM22_R1_ALERT, RNO_INIT);
        }
    }
}

static VOID Em22_mv12(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        EF->Attribute |= EM22_ATTR_MUTE_SEQ_SOUND;
        pEm->Move_cnt = 0;
        Mot_play2(pEm, 0, 0, JOINT_FWD);
        if (pEm->Sce_free0)
        {
            pEm->Sce_free0 = 0;
            pEm->Move_no = 0xFF;
            pEm->Routine_2++;
        }
        break;

    case EM22_SCEWAIT_HOLD:
        Mot_play2_sp(pEm, 0, 0, JOINT_FWD);
        if (pEm->Sce_free0)
        {
            pEm->Routine_2++;
        }
        break;
    case EM22_SCEWAIT_DONE:
        break;
    }
}

static VOID Em22_mv15(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        pEm->Move_no = 1;
        pEm->Routine_2++;
        pEm->Timer0 = 0;
        EF->Wall_at = 0;
    case EM22_WCHASE_STEP:
        pEm->Timer0++;

        Goto00_super(pEm, (VECTOR*)&EF->pTarget->Pos_x, 0x40);
        Mot_play2_sp(pEm, 0, 0xF, JOINT_FWD);

        if (pEm->L_pl < 2500 || pEm->Timer0 >= 0x100)
        {
            EF->Sence_lv = 2;
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM22_R1_DROP, RNO_INIT);
        }
    }
}

static VOID Em22_mv16(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case RNO_INIT:

        pEm->Be_flg |= SC_AT;
        Mot_play2(pEm, 0xE, 0, JOINT_FWD);
        pEm->Move_no = 0;
        pEm->Move_cnt = 0;
        if (pEm->Sce_free0)
        {
            pEm->Routine_2++;
        }

        break;

    case EM22_EMERGE_PLAY:
        if (pEm->Move_cnt >= 5)
        {
            Approach_one(&pEm->Pos_y, 0, 100);
        }
        if (Mot_play2_sp(pEm, 0xE, 0, JOINT_FWD))
        {
            pEm->Be_flg &= ~SC_AT;
            pEm->Type &= EM_TYPE_SUB_MASK;
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM22_R1_BACKOFF, RNO_INIT);
        }
        break;
    case EM22_EMERGE_DONE:
        break;
    }
}

static VOID Em22_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (pEm->Routine_1 != EM22_R1_HIT_DONE)
    {
        EF->pTarget = (ENEMY_WORK*)&G.Player;
        EF->Wep_no = pEm->Routine_1;

        if (Tongue_flg == pEm->Work_no)
        {
            Tongue_flg = 0;
        }
        EF->Sence_lv = 2;
        pEm->Routine_1 = EM22_R1_HIT_DONE;
        Em22_damage_ck(pEm);
        if (pEm->Damage_no)
        {
            pEm->Be_flg &= ~(EM_BE_DYING | EM_BE_FALLING | SC_AT);
            EF->Attribute &= ~(EM22_ATTR_WALL_CLIMB_UP | EM22_ATTR_WALL_CLIMB_DOWN | EM22_ATTR_JUMP_FALL | 0x0030);    // 0x0030: WALL_XZ_DONE | WALL_Y_DONE
        }
    }

    Em22_dm[pEm->Damage_no](pEm, Kan, Seq);
}

static VOID Em22_damage_ck(ENEMY_WORK* pEm)
{
    register ULONG Dir;    // Cdir_ck against the target; nonzero picks Damage_no 4 over 3 and sets DAMAGE_FLG_HIT_FRONT

    if (!(EF->Attribute & EM22_ATTR_WALL_CLIMB_UP))
    {
        if (EF->Attribute & EM22_ATTR_JUMP_FALL)
        {
            pEm->Damage_no = 7;
        }
        else if (EF->pSca_dat || pEm->Pos_y < pEm->Ground)
        {
            if (EF->Attribute & EM22_ATTR_WALL_CLIMB_DOWN)
            {
                pEm->Damage_no = 5;
            }
            else
            {
                pEm->Damage_no = 2;
            }
        }
        else
        {
            Dir = Cdir_ck(pEm, EF->pTarget);

            switch (EF->Wep_no)
            {
            case ITEM_05: case ITEM_06: case ITEM_07: case ITEM_08: case ITEM_09:    // 5 in 16 chance of Damage_no 1, else 3 or 4
                if ((Rnd() & 0xF) < 5)
                {
                    pEm->Damage_no = 1;
                    break;
                }
                if (Dir)
                {
                    pEm->Damage_no = 4;
                }
                else
                {
                    pEm->Damage_no = 3;
                }
                break;

            case ITEM_10:
                if (Dir)
                {
                    pEm->Damage_flg |= DAMAGE_FLG_HIT_FRONT;
                }
                else
                {
                    pEm->Damage_flg &= ~DAMAGE_FLG_HIT_FRONT;
                }
                pEm->Damage_no = 6;
                break;
            case ITEM_11:
                if ((Rnd() & 0xF) < 5)
                {
                    pEm->Damage_no = 1;
                    break;
                }
                if (Dir)
                {
                    pEm->Damage_no = 4;
                }
                else
                {
                    pEm->Damage_no = 3;
                }
                break;

            case ITEM_04: case ITEM_12: case ITEM_14: case ITEM_15:

                pEm->Damage_no = 1;
                break;
            case ITEM_17:
                if (Dir)
                {
                    pEm->Damage_flg |= DAMAGE_FLG_HIT_FRONT;
                }
                else
                {
                    pEm->Damage_flg &= ~DAMAGE_FLG_HIT_FRONT;
                }
                pEm->Damage_no = 6;
                break;
            case ITEM_01: case ITEM_02: case ITEM_03: case ITEM_13: case ITEM_16: case ITEM_18: case ITEM_19:
                pEm->Damage_no = 0;
            }
        }
    }
    else
    {
        pEm->Damage_no = 0;
    }
}

static VOID Em22_damage_after_ck(ENEMY_WORK* pEm)
{
    if (pEm->L_pl < 2500)
    {
        if (!Goto00_ck(EF->pTarget, pEm->Pos_x, pEm->Pos_z, 0x140))
        {
            EF->Attribute |= EM22_ATTR_DM_RECOVER;
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM22_R1_CHASE, RNO_INIT);
            return;
        }
        else
        {
            if (Rnd() & 1)
            {
                *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM22_R1_STALK, RNO_INIT);
            }
            else
            {
                *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM22_R1_SELECT, RNO_INIT);
            }
        }
    }
    else
    {
        if (!Goto00_ck(EF->pTarget, pEm->Pos_x, pEm->Pos_z, 0x1E0))
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM22_R1_WALK, RNO_INIT);
        }
        else
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM22_R1_STALK, RNO_INIT);
        }
    }
}

static VOID Em22_dm_no(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (pEm->Life >= 0)
    {
        *(ULONG*)&pEm->Routine_0 = pEm->Tmp_routine;
        Snd_se_enem(7, pEm);
        Blood_move(pEm, &Wep_blood_tbl[EF->Wep_no], 0);
        if (pEm->Routine_1 != EM22_R1_HIT_DONE)
        {
            EF->Attribute |= EM22_ATTR_DM_RECOVER;
            Em22_mv[pEm->Routine_1](pEm, Kan, Seq);
            EF->Attribute &= ~EM22_ATTR_DM_RECOVER;
        }
    }
    else
    {
        *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_DIE, RNO_INIT, RNO_INIT);
    }
}

static VOID Em22_dm_s(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    SVECTOR L_spd;    // knockback speed rotated by the target's heading, added to Pos_x/z

    if (pEm->Damage_flg & DAMAGE_FLG_HIT_FRONT)
    {
        switch (pEm->Routine_3)
        {
        case RNO_INIT:
            Snd_se_enem(7, pEm);
            Blood_move(pEm, &Wep_blood_tbl[EF->Wep_no], 1);
            pEm->Spd_x = 100;
            pEm->Spd_y = pEm->Spd_z = 0;
            Goto01(pEm, EF->pTarget->Cdir_y, 0x80);

            SetMove(pEm, 8, 0, 3);
            EF->Attribute &= ~EM22_ATTR_MOVING;
            pEm->Routine_3 = EM22_HIT_SLIDE;

        case EM22_HIT_SLIDE:
            if (pEm->Spd_x > 0)
            {
                pEm->Spd_x -= 6;
            }
            Rot_vector(EF->pTarget->Cdir_y, (SVECTOR*)&pEm->Spd_x, &L_spd);
            pEm->Pos_x += L_spd.vx;
            pEm->Pos_z += L_spd.vz;
            pEm->Routine_3 += JointMove2(pEm, Kan, Seq, JOINT_FWD, 0x400);
            break;
        case EM22_HIT_END:
            if (pEm->Life >= 0)
            {
                Em22_damage_after_ck(pEm);
            }
            else
            {
                *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_DIE, RNO_INIT, RNO_INIT);
            }
        }
    }
    else
    {
        switch (pEm->Routine_3)
        {
        case RNO_INIT:
            Snd_se_enem(7, pEm);
            Blood_move(pEm, &Wep_blood_tbl[EF->Wep_no], 0);
            pEm->Spd_x = 100;
            pEm->Spd_y = pEm->Spd_z = 0;
            Goto01(pEm, EF->pTarget->Cdir_y + ANGLE_180, 0x80);

            SetMove(pEm, 8, 0, 3);
            EF->Attribute &= ~EM22_ATTR_MOVING;
            pEm->Routine_3 = EM22_HIT_SLIDE;

        case EM22_HIT_SLIDE:
            if (pEm->Spd_x > 0)
            {
                pEm->Spd_x -= 6;
            }
            Rot_vector(EF->pTarget->Cdir_y, (SVECTOR*)&pEm->Spd_x, &L_spd);
            pEm->Pos_x += L_spd.vx;
            pEm->Pos_z += L_spd.vz;
            pEm->Routine_3 += JointMove2(pEm, Kan, Seq, JOINT_FWD, 0x400);
            break;
        case EM22_HIT_END:
            if (pEm->Life >= 0)
            {
                Em22_damage_after_ck(pEm);
            }
            else
            {
                *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_DIE, RNO_INIT, RNO_INIT);
            }
        }
    }
}

static VOID Em22_dm_fall(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    SVECTOR L_spd;           // unused; reserves a frame slot
    register LONG Up_dir;    // Timer2, or 4 when 0; Timer3 below it plays motion 0x17, else 0x18
    UCHAR next_routine;      // carries the case 3 Routine_3 step across the stores below

    switch (pEm->Routine_3)
    {
    case RNO_INIT:
        pEm->Damage_cnt |= DAMAGE_CNT_HOLD;
        Snd_se_enem(7, pEm);
        Blood_move(pEm, &Wep_blood_tbl[EF->Wep_no], 0);
        pEm->Spd_y = pEm->Spd_x = pEm->Spd_z = 0;
        switch ((UCHAR)pEm->Timer3)
        {
        case 0:
            pEm->Spd_x = 150;
            break;
        case 1:
            pEm->Spd_z = -150;
            break;
        case 2:
            pEm->Spd_x = -150;
            break;
        case 3:
            pEm->Spd_z = 150;
        }
        Up_dir = 4;
        if (*(UCHAR*)&pEm->Timer2)
        {
            Up_dir = *(UCHAR*)&pEm->Timer2;
        }

        if ((UCHAR)pEm->Timer3 - Up_dir < 0)
        {
            SetMove(pEm, 23, 0, 0);
        }
        else
        {
            SetMove(pEm, 24, 0, 0);
        }

        EF->Attribute |= EM22_ATTR_MOVING;
        pEm->Routine_3 = EM22_FALL_DETACH_PLAY;
        pEm->Timer0 = 4;
        do
        {
        }
        while (0);    // scheduling barrier

        pEm->Routine_3 += JointMove2(pEm, Kan, Seq, JOINT_FWD, ONE);
        break;

    case EM22_FALL_DETACH:
        pEm->Pos_y += 0x4F5;
        pEm->Cdir_y = ((UCHAR)pEm->Timer2 << 10) - ANGLE_180;
        Em_init_super(pEm);
        pEm->Routine_3++;

    case EM22_FALL_DROP:
        SetMove(pEm, 25, 0, 0);
        JointMove2(pEm, Kan, Seq, JOINT_FWD, 0x400);

        if (pEm->Pos_y >= 0)
        {
            EF->pSca_dat = 0;
            Em22_Atd_set_1(pEm);
            // codegen: the next step is read ahead of the stores below
            next_routine = pEm->Routine_3 + 1;
            pEm->Be_flg &= ~SC_AT;
            SetMove(pEm, 25, 0, 0);
            // codegen: the four nested do-while(0) wrappers fix the store order
            do
            {
                do
                {
                    do
                    {
                        do
                        {
                            pEm->Routine_3 = next_routine;
                        }
                        while (0);
                    }
                    while (0);
                }
                while (0);
            }
            while (0);

            do
            {
            }
            while (0);    // scheduling barrier: keeps the JointMove2 setup below Routine_3++ so the tail cross-jumps into case 5

            pEm->Routine_3 += JointMove2(pEm, Kan, Seq, JOINT_FWD, ONE);
        }
        break;
    case EM22_FALL_GETUP:
        if (pEm->Life < 0)
        {
            pEm->Damage_cnt &= ~DAMAGE_CNT_HOLD;
            EF->Gun_area = 3;
            pEm->Be_flg &= ~(EM_BE_FALLING | SC_AT);
            pEm->Routine_2++;
            break;
        }
        SetMove(pEm, 22, 0, 0);
        pEm->Routine_3++;
    case EM22_FALL_DETACH_PLAY: case EM22_FALL_LAND_PLAY: case EM22_FALL_GETUP_PLAY:
        pEm->Routine_3 += JointMove2(pEm, Kan, Seq, JOINT_FWD, ONE);
        break;
    case EM22_FALL_END:
        pEm->Damage_cnt &= ~DAMAGE_CNT_HOLD;
        EF->Gun_area = 3;
        pEm->Be_flg &= ~(EM_BE_FALLING | SC_AT);
        Em22_damage_after_ck(pEm);
    }

    if (pEm->Pos_y + pEm->Spd_y + 0x48 < 0)
    {
        pEm->Spd_y += 0x30;
        pEm->Pos_y += pEm->Spd_y;
        pEm->Pos_x += pEm->Spd_x;
        pEm->Pos_z += pEm->Spd_z;
    }
    else
    {
        pEm->Pos_y = 0;
    }
}

static VOID Em22_dm_lf(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    VECTOR TmpV1;    // unused; reserves a frame slot
    VECTOR TmpV2;    // unused; reserves a frame slot

    switch (pEm->Routine_3)
    {
    case RNO_INIT:

        pEm->Damage_cnt |= DAMAGE_CNT_HOLD;
        Snd_se_enem(7, pEm);
        Blood_move(pEm, &Wep_blood_tbl[EF->Wep_no], 0);
        pEm->Spd_x = 50;
        pEm->Spd_y = pEm->Spd_z = 0;
        Rot_vector(EF->pTarget->Cdir_y, (SVECTOR*)&pEm->Spd_x, (SVECTOR*)&pEm->Spd_x);
        Goto01(pEm, EF->pTarget->Cdir_y + ANGLE_180, 0x80);
        pEm->Timer0 = Rnd() & 0x11;    // random hold time

        pEm->Atd[2].Ofs_x = -0x2A0;
        pEm->Atd[2].Ofs_z = 0;

        SetMove(pEm, 9, 0, 0);
        EF->Attribute |= EM22_ATTR_MOVING;
        pEm->Routine_3 = EM22_KNOCK_FALL;
    case EM22_KNOCK_FALL:
        pEm->Routine_3 += JointMove2(pEm, Kan, Seq, JOINT_FWD, ONE);
        if (EF->Sca_ofs > -800)
        {
            EF->Sca_ofs -= 40;
        }

        EF->Gun_area = 3;
        pEm->Pos_x += pEm->Spd_x;
        pEm->Pos_z += pEm->Spd_z;
        break;

    case EM22_KNOCK_LIE:
        if (pEm->Life < 0)
        {
            pEm->Routine_2++;
            pEm->Routine_3 = RNO_INIT;
            break;
        }
        if (--pEm->Timer0 > 0)
        {
            break;
        }
        SetMove(pEm, 22, 0, 3);

        pEm->Timer0 = 0;
        pEm->Routine_3 = EM22_KNOCK_GETUP;    // case 3 starts next frame
        break;
    case EM22_KNOCK_GETUP:
        pEm->Timer0++;
        if (EF->Sca_ofs < -500)
        {
            EF->Sca_ofs += 80;
        }

        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        if (JointMove2(pEm, Kan, Seq, JOINT_FWD, 0x400))
        {
            pEm->Damage_cnt &= ~DAMAGE_CNT_HOLD;
            EF->Sca_ofs = -500;
            EF->Gun_area = 3;
            Em22_damage_after_ck(pEm);
        }
        Add_speedXZ(pEm, 0);
    }
}

static VOID Em22_dm_lb(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_3)
    {
    case RNO_INIT:
        pEm->Damage_cnt |= DAMAGE_CNT_HOLD;
        Snd_se_enem(7, pEm);
        Blood_move(pEm, &Wep_blood_tbl[EF->Wep_no], 1);
        pEm->Spd_x = 100;
        pEm->Spd_y = pEm->Spd_z = 0;
        Rot_vector(EF->pTarget->Cdir_y, (SVECTOR*)&pEm->Spd_x, (SVECTOR*)&pEm->Spd_x);
        Goto01(pEm, EF->pTarget->Cdir_y, 0x80);
        pEm->Timer0 = 0;

        SetMove(pEm, 10, 0, 3);
        EF->Attribute |= EM22_ATTR_MOVING;
        pEm->Routine_3 = EM22_KNOCK_FALL;
    case EM22_KNOCK_FALL:
        pEm->Routine_3 += JointMove2(pEm, Kan, Seq, JOINT_FWD, 0x400);
        pEm->Timer0++;

        if (pEm->Timer0 == 4)
        {
            pEm->Spd_x = 50;
            pEm->Spd_y = pEm->Spd_z = 0;
            Rot_vector(EF->pTarget->Cdir_y, (SVECTOR*)&pEm->Spd_x, (SVECTOR*)&pEm->Spd_x);
        }

        pEm->Pos_x += pEm->Spd_x;
        pEm->Pos_z += pEm->Spd_z;
        break;

    case EM22_KNOCK_LIE:
        if (pEm->Life < 0)
        {
            pEm->Routine_2++;
            pEm->Routine_3 = RNO_INIT;
            break;
        }
        SetMove(pEm, 5, 0, 15);
        EF->Attribute |= EM22_ATTR_MOVING;
        pEm->Routine_3 = EM22_KNOCK_GETUP;
    case EM22_KNOCK_GETUP:
        if (JointMove2(pEm, Kan, Seq, JOINT_REV, 0x100))
        {
            pEm->Damage_cnt &= ~DAMAGE_CNT_HOLD;
            EF->Gun_area = 3;
            Em22_damage_after_ck(pEm);
        }
    }
}

static VOID Em22_dm_fall_v(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    SVECTOR L_spd;         // unused; reserves a frame slot
    UCHAR next_routine;    // carries the case 3 Routine_3 step across the stores below

    switch (pEm->Routine_3)
    {
    case RNO_INIT:
        pEm->Damage_cnt |= DAMAGE_CNT_HOLD;
        Snd_se_enem(7, pEm);
        Blood_move(pEm, &Wep_blood_tbl[EF->Wep_no], 0);
        pEm->Spd_y = pEm->Spd_x = pEm->Spd_z = 0;
        SetMove(pEm, 34, 0, 0);
        EF->Attribute |= EM22_ATTR_MOVING;
        pEm->Routine_3 = EM22_FALL_DETACH_PLAY;
        pEm->Timer0 = 4;
    case EM22_FALL_DETACH_PLAY:
        pEm->Routine_3 += JointMove2(pEm, Kan, Seq, JOINT_FWD, ONE);
        if (pEm->Move_cnt < 6)
        {
            pEm->Spd_y = 0;
        }
        break;

    case EM22_FALL_DETACH:
        {
            register ULONG Axis;    // Get_axis2 of the super matrix; picks the X/Z push (none for 0 and 1)
            pEm->Pos_y += 0x4F5;

            Axis = Get_axis2((MATRIX*)pEm->pSuper);

            switch (Axis)
            {
            case 0:
            case 1:
                break;
            case 2:
                pEm->Pos_x -= 600;
                break;
            case 3:
                pEm->Pos_x += 600;
                break;
            case 4:
                pEm->Pos_z -= 600;
                break;
            case 5:
                pEm->Pos_z += 600;
            }
        }
        Em_init_super(pEm);
        pEm->Routine_3++;

    case EM22_FALL_DROP:
        SetMove(pEm, 25, 0, 0);
        JointMove2(pEm, Kan, Seq, JOINT_FWD, 0x400);

        if (pEm->Pos_y >= 0)
        {
            EF->pSca_dat = 0;
            Em22_Atd_set_1(pEm);
            // codegen: the next step is read ahead of the stores below
            next_routine = pEm->Routine_3 + 1;
            pEm->Be_flg &= ~SC_AT;
            SetMove(pEm, 25, 0, 0);
            // codegen: the four nested do-while(0) wrappers fix the store order
            do
            {
                do
                {
                    do
                    {
                        do
                        {
                            pEm->Routine_3 = next_routine;
                        }
                        while (0);
                    }
                    while (0);
                }
                while (0);
            }
            while (0);

            do
            {
            }
            while (0);    // scheduling barrier: keeps the JointMove2 setup below Routine_3++ so the tail cross-jumps into case 5

            pEm->Routine_3 += JointMove2(pEm, Kan, Seq, JOINT_FWD, ONE);
        }
        break;
    case EM22_FALL_GETUP:
        if (pEm->Life < 0)
        {
            pEm->Damage_cnt &= ~DAMAGE_CNT_HOLD;
            EF->Gun_area = 3;
            pEm->Be_flg &= ~(EM_BE_FALLING | SC_AT);
            pEm->Routine_2++;
            break;
        }
        SetMove(pEm, 22, 0, 0);
        pEm->Routine_3++;
    case EM22_FALL_LAND_PLAY: case EM22_FALL_GETUP_PLAY:
        pEm->Routine_3 += JointMove2(pEm, Kan, Seq, JOINT_FWD, ONE);
        break;
    case EM22_FALL_END:
        pEm->Damage_cnt &= ~DAMAGE_CNT_HOLD;
        EF->Gun_area = 3;
        pEm->Be_flg &= ~(EM_BE_FALLING | SC_AT);
        Em22_damage_after_ck(pEm);
    }

    if (pEm->Pos_y + pEm->Spd_y + 0x48 < 0)
    {
        pEm->Pos_y += pEm->Spd_y;
        pEm->Pos_x += pEm->Spd_x;
        pEm->Pos_z += pEm->Spd_z;
        pEm->Spd_y += 0x30;
    }
    else
    {
        pEm->Pos_y = pEm->Ground;
    }
}

static VOID Em22_dm_flame(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    SVECTOR L_spd;    // knockback speed rotated by the target's heading, added to Pos_x/z

    if (pEm->Damage_flg & DAMAGE_FLG_HIT_FRONT)
    {
        switch (pEm->Routine_3)
        {
        case RNO_INIT:
            Snd_se_enem(7, pEm);
            Blood_move(pEm, &Wep_blood_tbl[EF->Wep_no], 1);
            pEm->Spd_x = 100;
            pEm->Spd_y = pEm->Spd_z = 0;
            Goto01(pEm, EF->pTarget->Cdir_y, 0x80);

            SetMove(pEm, 8, 0, 3);
            EF->Attribute &= ~EM22_ATTR_MOVING;
            pEm->Routine_3 = EM22_HIT_SLIDE;

        case EM22_HIT_SLIDE:
            if (pEm->Spd_x > 0)
            {
                pEm->Spd_x -= 6;
            }
            Rot_vector(EF->pTarget->Cdir_y, (SVECTOR*)&pEm->Spd_x, &L_spd);
            pEm->Pos_x += L_spd.vx;
            pEm->Pos_z += L_spd.vz;
            pEm->Routine_3 += JointMove2(pEm, Kan, Seq, JOINT_FWD, 0x400);
            break;
        case EM22_HIT_END:
            if (pEm->Life >= 0)
            {
                Em22_damage_after_ck(pEm);
            }
            else
            {
                *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_DIE, RNO_INIT, RNO_INIT);
            }
        }
    }
    else
    {
        switch (pEm->Routine_3)
        {
        case RNO_INIT:
            Snd_se_enem(7, pEm);
            Blood_move(pEm, &Wep_blood_tbl[EF->Wep_no], 0);
            pEm->Spd_x = 100;
            pEm->Spd_y = pEm->Spd_z = 0;
            Goto01(pEm, EF->pTarget->Cdir_y + ANGLE_180, 0x80);

            SetMove(pEm, 8, 0, 3);
            EF->Attribute &= ~EM22_ATTR_MOVING;
            pEm->Routine_3 = EM22_HIT_SLIDE;

        case EM22_HIT_SLIDE:
            if (pEm->Spd_x > 0)
            {
                pEm->Spd_x -= 6;
            }
            Rot_vector(EF->pTarget->Cdir_y, (SVECTOR*)&pEm->Spd_x, &L_spd);
            pEm->Pos_x += L_spd.vx;
            pEm->Pos_z += L_spd.vz;
            pEm->Routine_3 += JointMove2(pEm, Kan, Seq, JOINT_FWD, 0x400);
            break;
        case EM22_HIT_END:
            if (pEm->Life >= 0)
            {
                Em22_damage_after_ck(pEm);
            }
            else
            {
                *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_DIE, RNO_INIT, RNO_INIT);
            }
        }
    }
}

static VOID Em22_dm_leap(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    SVECTOR L_spd;    // unused; reserves a frame slot

    switch (pEm->Routine_3)
    {
    case RNO_INIT:
        pEm->Damage_cnt |= DAMAGE_CNT_HOLD;
        Snd_se_enem(7, pEm);
        Blood_move(pEm, &Wep_blood_tbl[EF->Wep_no], 0);
        SetMove(pEm, 25, 0, 0);
        pEm->Spd_y = pEm->Spd_x = pEm->Spd_z = 0;
        EF->Attribute |= EM22_ATTR_MOVING;
        pEm->Pos_y += 0x546;
        pEm->Routine_3++;
    case EM22_LEAPHIT_FALL:
        JointMove2(pEm, Kan, Seq, JOINT_FWD, ONE);
        pEm->Move_cnt = 0;
        if (pEm->Pos_y < EF->Ground_y)
        {
            break;
        }
        EF->pSca_dat = 0;
        Em22_Atd_set_1(pEm);
        SetMove(pEm, 25, 0, 0);
        pEm->Be_flg &= ~SC_AT;
        pEm->Routine_3++;
    case EM22_LEAPHIT_LAND:
        pEm->Routine_3 += JointMove2(pEm, Kan, Seq, JOINT_FWD, 0x400);
        break;
    case EM22_LEAPHIT_GETUP:
        if (pEm->Life < 0)
        {
            pEm->Damage_cnt &= ~DAMAGE_CNT_HOLD;
            EF->Gun_area = 3;
            pEm->Be_flg &= ~(EM_BE_FALLING | SC_AT);
            pEm->Routine_2++;
            break;
        }
        SetMove(pEm, 22, 0, 0);
        pEm->Routine_3++;
    case EM22_LEAPHIT_GETUP_PLAY:
        pEm->Routine_3 += JointMove2(pEm, Kan, Seq, JOINT_FWD, ONE);
        break;
    case EM22_LEAPHIT_END:
        pEm->Damage_cnt &= ~DAMAGE_CNT_HOLD;
        EF->Gun_area = 3;
        pEm->Be_flg &= ~(EM_BE_FALLING | SC_AT);
        Em22_damage_after_ck(pEm);
    }

    if (pEm->Pos_y + pEm->Spd_y + 0x48 < EF->Ground_y)
    {
        pEm->Spd_y += 0x30;
        pEm->Pos_y += pEm->Spd_y;
        pEm->Pos_x += pEm->Spd_x;
        pEm->Pos_z += pEm->Spd_z;
    }
    else
    {
        pEm->Pos_y = EF->Ground_y;
    }
}

static VOID Em22_die_ck(ENEMY_WORK* pEm)
{
    if (EF->Attribute & EM22_ATTR_WALL_CLIMB_UP)
    {
        pEm->Damage_no = 3;
    }
    else if (EF->Attribute & EM22_ATTR_JUMP_FALL)
    {
        pEm->Damage_no = 5;
    }
    else if (EF->pSca_dat || pEm->Pos_y < pEm->Ground)
    {
        if (EF->Attribute & EM22_ATTR_WALL_CLIMB_DOWN)
        {
            pEm->Damage_no = 4;
        }
        else
        {
            pEm->Damage_no = 2;
        }
    }
    else
    {
        if (Cdir_ck(pEm, (ENEMY_WORK*)&G.Player))
        {
            pEm->Damage_no = 1;
        }
        else
        {
            pEm->Damage_no = 0;
        }
    }
}

static VOID Em22_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (pEm->Routine_1 != EM22_R1_HIT_DONE)
    {
        EF->Wep_no = pEm->Routine_1;
        pEm->Routine_1 = EM22_R1_HIT_DONE;
        EF->pTarget = (ENEMY_WORK*)&G.Player;
        Em_dead_flg_on(pEm);
        Em22_set_cut_ck(pEm);
        Em22_die_ck(pEm);
    }

    Em22_die[pEm->Damage_no](pEm, Kan, Seq);
}

static VOID Em22_die_f(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        Snd_se_enem(8, pEm);
        Blood_move(pEm, &Wep_blood_tbl[EF->Wep_no], 0);
        pEm->Be_flg |= EM_BE_DYING;
        pEm->Routine_2++;
    case EM22_DIEF_FALL:
        pEm->Routine_2 += Mot_play2_sp(pEm, 0x1C, 0, JOINT_FWD);
        if (EF->Sca_ofs > -1000)
        {
            EF->Sca_ofs -= 50;
        }
        break;
    case EM22_DIEF_FALL_END:
        pEm->Routine_2++;
    case EM22_DIEF_SETTLE:
        if (Mot_play2(pEm, 0xB, 0xF, JOINT_FWD))
        {
            EF->Kage_Rno = 1;
            pEm->Routine_2++;
        }
        break;
    case EM22_DIEF_DONE:
    case EM22_DIEF_HOLD:
        break;
    }
}

static VOID Em22_die_b(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        Snd_se_enem(8, pEm);
        Blood_move(pEm, &Wep_blood_tbl[EF->Wep_no], 1);
        pEm->Be_flg |= EM_BE_DYING;
        pEm->Routine_2++;
    case EM22_DIEB_FALL:
        pEm->Routine_2 += Mot_play2_sp(pEm, 0x1D, 0xF, JOINT_FWD);
        if (EF->Sca_ofs < -100)
        {
            EF->Sca_ofs += 25;
        }
        break;
    case EM22_DIEB_DONE:
        EF->Kage_Rno = 1;
        pEm->Routine_2++;
    }
}

static VOID Em22_die_wall(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        Em22_dm_fall(pEm, Kan, Seq);
        break;
    case EM22_DIEW_SOUND:
        Snd_se_enem(8, pEm);
        pEm->Routine_2++;
        break;
    case EM22_DIEW_COLLAPSE:
        if (Mot_play2(pEm, 0xB, 0xF, JOINT_FWD))
        {
            EF->Kage_Rno = 1;
            pEm->Routine_2++;
        }
    }
}

static VOID Em22_die_climb(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        Em_init_super(pEm);
        Snd_se_enem(8, pEm);
        Blood_move(pEm, &Wep_blood_tbl[EF->Wep_no], 0);
        pEm->Move_no = 0;
        pEm->Routine_2++;
    case EM22_DIEC_FALL:
        pEm->Routine_2 += Mot_play2(pEm, 9, 0, JOINT_FWD);
        break;

    case EM22_DIEC_PAUSE:
        pEm->Routine_2++;
        break;
    case EM22_DIEC_COLLAPSE:
        if (Mot_play2(pEm, 0xB, 0xF, JOINT_FWD))
        {
            EF->Kage_Rno = 1;
            pEm->Routine_2++;
        }
    }
}

static VOID Em22_die_wall_v(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        Em22_dm_fall_v(pEm, Kan, Seq);
        break;
    case EM22_DIEW_SOUND:
        Snd_se_enem(8, pEm);
        pEm->Routine_2++;
        break;
    case EM22_DIEW_COLLAPSE:
        if (Mot_play2(pEm, 0xB, 0xF, JOINT_FWD))
        {
            EF->Kage_Rno = 1;
            pEm->Routine_2++;
        }
    }
}

static VOID Em22_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
}

static VOID Em22_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
}

VOID EM_PLDM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Em22_pldm_tbl[pEm->Routine_1](pEm, Kan, Seq);
}

static VOID Em22_die_leap(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        Em22_dm_leap(pEm, Kan, Seq);
        break;
    case EM22_DIEW_SOUND:
        Snd_se_enem(8, pEm);
        pEm->Routine_2++;
        break;
    case EM22_DIEW_COLLAPSE:
        if (Mot_play2(pEm, 0xB, 0xF, JOINT_FWD))
        {
            EF->Kage_Rno = 1;
            pEm->Routine_2++;
        }
    }
}

// blood effect settings by Wep_no; this and the tables below follow Em22_mv07's local static in the data
static WEP_BLOOD Wep_blood_tbl[20] =
{
    { 0, 0, 0,  0,  0, ESP_TYPE(6, 0), 8192  }, // 0 //
    { 0, 0, 12, 12, 0, ESP_TYPE(6, 0), 8192  }, // 1 //
    { 1, 0, 12, 12, 0, ESP_TYPE(6, 0), 8192  }, // 2 //
    { 1, 0, 12, 12, 0, ESP_TYPE(6, 0), 8192  }, // 3 //
    { 1, 0, 12, 12, 0, ESP_TYPE(6, 0), 8192  }, // 4 //
    { 1, 0, 12, 12, 0, ESP_TYPE(6, 0), 8192  }, // 5 //
    { 1, 0, 12, 12, 0, ESP_TYPE(6, 0), 8192  }, // 6 //
    { 5, 0, 0,  24, 0, ESP_TYPE(6, 0), 8192  }, // 7 //
    { 8, 0, 0,  24, 0, ESP_TYPE(6, 0), 8192  }, // 8 //
    { 4, 0, 12, 12, 5, ESP_TYPE(4, 0), 5120  }, // 9 //
    { 6, 0, 0,  24, 5, ESP_TYPE(4, 0), 6144  }, // 10 //
    { 4, 0, 0,  24, 4, ESP_TYPE(1, 1), 10240 }, // 11 //
    { 0, 0, 12, 12, 0, ESP_TYPE(6, 0), 8192  }, // 12 //
    { 1, 0, 12, 12, 0, ESP_TYPE(6, 0), 8192  }, // 13 //
    { 0, 0, 12, 12, 6, ESP_TYPE(0, 0), ONE   }, // 14 //
    { 1, 0, 0,  24, 0, ESP_TYPE(6, 0), 8192  }, // 15 //
    { 6, 0, 0,  24, 5, ESP_TYPE(4, 0), 6144  }, // 16 //
    { 1, 0, 8,  12, 5, ESP_TYPE(6, 0), 8192  }, // 17 //
    { 1, 0, 8,  12, 0, ESP_TYPE(6, 0), 8192  }, // 18 //
    { 1, 0, 8,  12, 0, ESP_TYPE(6, 0), 8192  }  // 19 //
};
// Routine_0 handlers
static CODE_PTR Em22_routine_0[8] =
{
    Em22_Init,      // EM_R0_INIT //
    Em22_Move,      // EM_R0_MOVE //
    Em22_Damage,    // EM_R0_DAMAGE //
    Em22_Die,       // EM_R0_DIE //
    Em22_Move,      // EM_R0_SCENARIO //
    0,              // 5 //
    0,              // 6 //
    Em22_Dead       // EM_R0_DEAD //
};
// Routine_1 move routines
static CODE_PTR Em22_mv[24] =
{
    Em22_mv00,       // EM22_R1_IDLE //
    Em22_mv01,       // EM22_R1_WALL_RETREAT //
    Em22_mv02,       // EM22_R1_CREEP //
    Em22_mv03,       // EM22_R1_REAR_UP //
    Em22_mv04,       // EM22_R1_SETTLE //
    Em22_mv05,       // EM22_R1_BACKOFF //
    Em22_mv06,       // EM22_R1_WALK_BACK //
    Em22_mv07,       // EM22_R1_WALL_CRAWL //
    Em22_mv08,       // EM22_R1_TONGUE //
    Em22_mv09,       // EM22_R1_CLAW //
    Em22_mv0a,       // EM22_R1_LEAP //
    Em22_mv0b,       // EM22_R1_DROP //
    Em22_mv0c,       // EM22_R1_STALK //
    Em22_mv0d,       // EM22_R1_WALL_LEAVE //
    Em22_mv0e,       // EM22_R1_ALERT //
    Em22_mv0f,       // EM22_R1_SELECT //
    Em22_mv10,       // EM22_R1_SCE_DROP //
    Em22_mv11,       // EM22_R1_SCE_FALL //
    Em22_mv12,       // EM22_R1_SCE_WAIT //
    Em22_mv13,       // EM22_R1_CHASE //
    Em22_mv14,       // EM22_R1_WALK //
    Em22_mv15,       // EM22_R1_WALL_CHASE //
    Em22_mv16,       // EM22_R1_SCE_EMERGE //
    Em22_mv17        // EM22_R1_SCE_DROPWAIT //
};
// Damage_no reactions
static CODE_PTR Em22_dm[8] =
{
    Em22_dm_no,        // 0 //
    Em22_dm_s,         // 1 //
    Em22_dm_fall,      // 2 //
    Em22_dm_lf,        // 3 //
    Em22_dm_lb,        // 4 //
    Em22_dm_fall_v,    // 5 //
    Em22_dm_flame,     // 6 //
    Em22_dm_leap       // 7 //
};
// Damage_no death routines
static CODE_PTR Em22_die[6] =
{
    Em22_die_f,        // 0 //
    Em22_die_b,        // 1 //
    Em22_die_wall,     // 2 //
    Em22_die_climb,    // 3 //
    Em22_die_wall_v,   // 4 //
    Em22_die_leap      // 5 //
};
static CODE_PTR Em22_pldm_tbl[] = { };    // player-damage handlers by Routine_1; none

static VOID Set_esp_w(ENEMY_WORK* pEm, ULONG Id, ULONG Type, ULONG Zoom, ULONG Cdir_y, ULONG Parts_no, SVECTOR* pSvec)
{
    register PARTS_W* pParts = pEm->pSin_parts_ptr;
    SVECTOR Svec;    // effect position in world space

    ApplyMatrixSV(&pParts[Parts_no].Workm, pSvec, &Svec);
    Svec.vx += pParts[Parts_no].Workm.t[0];
    Svec.vy += pParts[Parts_no].Workm.t[1];
    Svec.vz += pParts[Parts_no].Workm.t[2];
    EspCallT(Id, Type, Zoom, Cdir_y, &GsIDMATRIX, &Svec);
}

static VOID Set_esp_s(ENEMY_WORK* pEm, ULONG Id, ULONG Type, ULONG Zoom, ULONG Cdir_y, ULONG Parts_no, SVECTOR* pSvec)
{
    register PARTS_W* pParts = pEm->pSin_parts_ptr;

    EspCallT(Id, Type, Zoom, Cdir_y, &pParts[Parts_no].Workm, pSvec);
}

static LONG Get_dir_pl(ENEMY_WORK* pEm)
{
    SHORT Dir;    // bearing, 0..0xFFF; negative above 0x800

    Dir = (Direction_ck(pEm->Pos_x, pEm->Pos_z, G.Player.Pos_x, G.Player.Pos_z) - pEm->Cdir_y) & ANGLE_MASK;
    if (Dir > ANGLE_180)
    {
        Dir |= 0xF000;
    }
    return Dir;
}
