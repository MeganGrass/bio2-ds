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

/*
    enemy 22 overlay: licker. Built into two overlays from this one source,
    EM2201 and EM2200 (OVL_26), differing only in the overlay entry names
    (Em122/Em122_Pldm vs Em222/Em222_Pldm). Includes EM22_SUB.C ahead of
    its own functions, so the two files build as one translation unit and
    one data block. The definition order fixes the data layout:
    EM22_SUB.C's tables sit between this file's life tables and its
    hit-length and type-set tables, and Em22_mv07's local static Ck_pos
    sits between those and the blood and dispatch tables at the end of the
    file. Em22_Wall_escape through Em22_mv17 precede the overlay entry
    points.
 */
#define EM22_C
// EM_SUB2.H declares some functions for this file with an INT return type, which the matching build needs
#define EM_SUB2_TU_ALT_DECL
// declarations the matching build needs from the headers below (see the *_TU_* blocks in them)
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
#include "DEF\FLAG.H"
#include "DEF\ITEM.H"

// objects of this file
static SVECTOR Add_dir;
static ULONG Tongue_flg;
static CODE_PTR Em22_routine_0[8];
static CODE_PTR Em22_mv[24];
static CODE_PTR Em22_dm[8];
static CODE_PTR Em22_die[6];
static CODE_PTR Em22_pldm_tbl[];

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
static USHORT Em23_life = 300;    // the Em23, Em2a and Em2b life values here are not read in this overlay
static USHORT Em23_life_easy = 300;    // Em23 life, easy mode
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
static USHORT Em2b_life = 250;    // Em2b life, normal mode
static USHORT Em2b_life_easy = 200;    // Em2b life, easy mode
// second life-table pair, used by Em22_Init when G.System_flg & SYS_ALT_DATA_SET; each entry is 10 higher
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
// alternate-data-set counterparts of the unread Em23/Em2a/Em2b values above; also unread
static USHORT Em23_life_alt = 240;
static USHORT Em23_life_alt_easy = 240;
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
static USHORT Em2b_life_alt = 250;      // Em2b life, normal mode, alternate data set
static USHORT Em2b_life_alt_easy = 200; // Em2b life, easy mode, alternate data set

#include "EM22_SUB.C"

// tongue reach limit for Em22_mv08, indexed by Routine_3 - 17 (entry 0 is not used)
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
static UCHAR Normal_type_set[4] =
{
    0,     // 0 //
    7,     // 1 //
    11,    // 2 //
    23     // 3 //
};
static UCHAR Scenario_type_set[4] =
{
    16,    // 0 //
    17,    // 1 //
    18,    // 2 //
    22     // 3 //
};
static WEP_BLOOD Wep_blood_tbl[20];    // per-weapon blood-effect settings, indexed by EF->Wep_no

static ULONG Em22_Wall_escape(ENEMY_WORK* pEm, SHORT Spd, ULONG Flg)
{
    SVECTOR Ck_pos = { 1800, 0, 0, 0 };    // wall probe 1800 units ahead of the enemy, rotated in place into the wall frame
    VECTOR Vec;    // probe point in world space (only vx/vz set)

    Rot_vector_super(pEm->Cdir_y, (MATRIX*)pEm->pSuper, &Ck_pos, &Ck_pos);

    Vec.vx = pEm->Pos_x + Ck_pos.vx;
    Vec.vz = pEm->Pos_z + Ck_pos.vz;
    Sca_ck_hit(&Vec, 400, 1 << pEm->nFloor, 0x400);

    if (G.pSca_hit_data[0])
    {
        register LONG Dir;    // facing angle that turns away from the hit wall (wall direction << 10, flipped 0x800)
        register LONG Cdir;    // heading minus that facing (below -0x800 is not wrapped back); only whether it is 0 picks the turn direction

        if (EF->Wall_at == 0)
        {
            Dir = Sca_get_dir((VECTOR*)&pEm->Pos_x, G.pSca_hit_data[0]);
            Dir = ((Dir << 10) + 0x800) & 0xFFF;
            Cdir = (pEm->Cdir_y & 0xFFF) - Dir;
            if (abs(Cdir) > 0x800)
            {
                Cdir -= 0x1000;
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
    register ULONG i = 0;    // loop index
    register PARTS_W* pParts = pEm->pSin_parts_ptr;    // walks the first 22 parts, flagging each for cut checks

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
            *(ULONG*)&pEm->Routine_0 = 0xE01;
            break;

        case 2:

            *(ULONG*)&pEm->Routine_0 = 0xF01;
            return;
        }
    }
    else
    {
        switch (pEm->Routine_2)
        {
        case 0:
        case 3:
            EF->Wall_at = 0;
            SET_MOVE(pEm, 3, 0, 47);
            EF->Attribute |= EM22_ATTR_MOVING;
            pEm->Routine_3++;
            if (pEm->Routine_3 >= 2)
            {
                *(USHORT*)&pEm->Routine_2 = 4;
                goto walk;
            }
            pEm->Routine_2 = 1;
        case 1:
            Spd_get(pEm, Kan, Seq, JOINT_FWD);
            if (Joint_move2(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x55)))
            {
                pEm->Routine_2 = 3;
            }
            Add_speedXZ(pEm, 0);
            break;

        case 2:
            pEm->Routine_2 += Joint_move2(pEm, Kan, Seq, JOINT_LATE(JOINT_REV, 0x400));
            break;
        walk:
            SET_MOVE(pEm, 1, 0, 31);

        case 4:
            Em22_Wall_escape(pEm, 0xC, 0);

            Spd_get(pEm, Kan, Seq, JOINT_FWD);
            if (Joint_move2(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x80)))
            {
                if (!(Rnd() & 3))
                {
                    *(USHORT*)&pEm->Routine_2 = 0;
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
    case 0:
        SET_MOVE(pEm, 2, 0, 15);
        EF->Attribute &= ~EM22_ATTR_MOVING;
        EF->Gun_area = 3;
        pEm->Routine_2 = 1;
    case 1:
        Goto00(pEm, EF->pTarget->Pos_x, EF->pTarget->Pos_z, 0x60);
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        pEm->Spd_x /= 4;
        pEm->Spd_z /= 4;
        pEm->Routine_2 += Joint_move2(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
        Add_speedXYZsuper(pEm, 0, 0);
        break;

    case 2:
        SET_MOVE(pEm, 4, 0, 15);
        *(USHORT*)&pEm->Routine_2 = 3;
    case 3:
        pEm->Routine_3++;
        Joint_move2(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
        if (pEm->Routine_3 >= 5)
        {
            *(ULONG*)&pEm->Routine_0 = 0xF01;
        }
    }
}

static VOID Em22_mv03(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case 0:
        SET_MOVE(pEm, 6, 0, 15);
        EF->Attribute |= EM22_ATTR_MOVING;
        EF->Gun_area = 4;
        pEm->Routine_2++;
    case 1:
        if (EF->pTarget)
        {
            Goto00(pEm, EF->pTarget->Pos_x, EF->pTarget->Pos_z, 0x20);
        }
        if (Joint_move2(pEm, Kan, Seq, JOINT_LATE(JOINT_REV, 0x100)))
        {
            EF->Attribute &= ~EM22_ATTR_MOVING;
            EF->Gun_area = 3;
            *(ULONG*)&pEm->Routine_0 = 0x501;
        }
    }
}

static VOID Em22_mv04(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case 0:
        SET_MOVE(pEm, 5, 0, 15);
        EF->Attribute |= EM22_ATTR_MOVING;
        EF->Gun_area = 4;
        pEm->Routine_2++;
    case 1:
        if (Joint_move2(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100)))
        {
            *(ULONG*)&pEm->Routine_0 = 1;
        }
    }
}

static VOID Em22_mv05(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register SHORT Add_dir_y;    // heading change toward the target this frame (0 once aligned); not set on the path to Em22_mv13

    switch (pEm->Routine_2)
    {
    case 0:
        if (!EF->pTarget)
        {
            SET_MOVE(pEm, 4, 0, 15);
            EF->Attribute &= ~EM22_ATTR_MOVING;
            EF->Gun_area = 3;
            pEm->Routine_2 = 1;
        }
        else
        {
            SET_MOVE(pEm, 2, 0, 15);
            EF->Attribute &= ~EM22_ATTR_MOVING;
            EF->Gun_area = 3;
            pEm->Routine_2 = 2;
            goto rot;
        }

    case 1:
        EF->pTarget = Em22_search_lv0(pEm);
        pEm->Routine_3++;

        Joint_move2(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));

        if (EF->pTarget)
        {
            SET_MOVE(pEm, 2, 0, 15);
            pEm->Routine_2 = 2;
        }
        else
        {
            if (pEm->Routine_3 >= 0x79)
            {
                *(ULONG*)&pEm->Routine_0 = 0x401;
                SET_MOVE(pEm, 2, 0, 15);
            }

            break;
        }
    case 2:
    rot:
        if (!Goto00_ck(pEm, EF->pTarget->Pos_x, EF->pTarget->Pos_z, 0x200))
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
            *(ULONG*)&pEm->Routine_0 = 0x1301;
        }

        Joint_move2(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));

        if (!Add_dir_y)
        {
            *(ULONG*)&pEm->Routine_0 = 0x201;
        }

        if (pEm->Routine_3 > 0x20)
        {
            *(ULONG*)&pEm->Routine_0 = 0x501;
        }
    }
}

static VOID Em22_mv06(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case 0:
        SET_MOVE(pEm, 1, 0, 15);
        EF->Attribute |= EM22_ATTR_MOVING;
        EF->Gun_area = 4;
        pEm->Routine_2++;
    case 1:

        if (!EF->At_cnt && pEm->L_pl < 2000)
        {
            if (Goto00_ck(pEm, EF->pTarget->Pos_x, EF->pTarget->Pos_z, 0x300))
            {
                *(ULONG*)&pEm->Routine_0 = 0x201;
            }
            else
            {
                *(ULONG*)&pEm->Routine_0 = 0x901;
            }
            break;
        }

        if (pEm->L_pl > 4000)
        {    // random choice by the target's life
            if (EF->pTarget->Life >= 100)
            {
                if ((Rnd() & 7) < 3)
                {
                    *(ULONG*)&pEm->Routine_0 = 0xA01;
                }
                else if (Rnd() & 2)
                {
                    *(ULONG*)&pEm->Routine_0 = 0x1401;
                }
                else
                {
                    *(ULONG*)&pEm->Routine_0 = 0x801;
                }
            }
            if (EF->pTarget->Life < 100)
            {
                if ((Rnd() & 7) < 2)
                {
                    *(ULONG*)&pEm->Routine_0 = 0xA01;
                }
                else
                {
                    *(ULONG*)&pEm->Routine_0 = 0x1401;
                }
            }
        }

        Spd_get(pEm, Kan, Seq, JOINT_REV);

        Add_speedXZ(pEm, 0);

        Joint_move2(pEm, Kan, Seq, JOINT_LATE(JOINT_REV, 0x100));
        if (pEm->Move_cnt == 0x2E)
        {
            *(ULONG*)&pEm->Routine_0 = 0xF01;
        }
    }
}

static VOID Em22_mv08(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    SHORT Hit;    // heading check result, then the Pl_life_down result for the tongue hit

    SVECTOR Tmp_Svec = { 200, 0, 0, 0 };    // offset for the tongue-launch Esp_call
    register PARTS_W* pParts = &pEm->pSin_parts_ptr[9];    // part 9, anchor of the tongue-launch effect

    switch (pEm->Routine_2)
    {
    case 0:
        pEm->Routine_3 = 0;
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
    case 1:
        if (Tongue_flg)
        {
            *(ULONG*)&pEm->Routine_0 = 0xF01;
            break;
        }
        Tongue_flg = pEm->Work_no;
        EF->Tongue_Rno = 1;    // tongue started here; the hit flag is Timer0
        SET_MOVE(pEm, 7, 0, 3);
        EF->Attribute &= ~EM22_ATTR_MOVING;
        EF->Gun_area = 3;
        pEm->Timer0 = 0;
        *(USHORT*)&pEm->Routine_2 = 2;

    case 2:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        Goto00(pEm, EF->pTarget->Pos_x, EF->pTarget->Pos_z, 8);
        if (Joint_move2(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x400)))
        {
            pEm->Routine_2++;
        }

        Add_speedXZ(pEm, 0);
        if (pEm->Move_cnt == 0x11)
        {
            Esp_call(ESP_BIT(0x00, ESP_TYPE(4, 2), 0x1800), 0, &pParts->Workm, &Tmp_Svec);
            Snd_se_enem(5, pEm);
        }
        break;
    case 3:
        if (!EF->Tongue_Rno)
        {
            *(ULONG*)&pEm->Routine_0 = 0xF01;
        }
    }

    pEm->Routine_3++;
    if (pEm->Routine_3 >= 18 && pEm->Routine_3 < 26 && !pEm->Timer0)
    {
        if (!EF->pTarget->Damage_cnt)
        {
            Hit = Goto00_ck(pEm, EF->pTarget->Pos_x, EF->pTarget->Pos_z, 0x100);

            if (!Hit && pEm->L_pl < Tongue_hit_l[pEm->Routine_3 - 17])
            {
                EF->pTarget->pEnemy_ptr = pEm;
                *(ULONG*)&EF->pTarget->Routine_0 = 2;
                EF->pTarget->Routine_1 += Cdir_ck(pEm, (ENEMY_WORK*)&G.Player);

                Pad_vib_set0(3, 0);    // pad vibration
                Pad_vib_fade_set(4, 0xFF, 0x32, 2);
                Pad_vib_fade_set(0xA, 0x8C, 0x32, 2);
                Hit = Pl_life_down(25, 0);

                if (Hit & 2)
                {
                    *(ULONG*)&G.Player.Routine_0 = 3;
                }

                EF->At_cnt = 40;
                pEm->Timer0 = 1;
            }
        }
    }
}

static VOID Em22_mv09(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    SHORT Hit;    // heading check result, then the Pl_life_down result for the hit

    register PARTS_W* pParts = &pEm->pSin_parts_ptr[13];    // part 13, anchor of the hit effect

    switch (pEm->Routine_2)
    {
    case 0:
        pEm->Routine_3 = 0;
        if (EF->Attribute & EM22_ATTR_MOVING)
        {
            pEm->Routine_2++;
        }
        else
        {
            pEm->Routine_2 += Mot_play2(pEm, 6, 0xF, JOINT_FWD);
            break;
        }
    case 1:
        SET_MOVE(pEm, 21, 0, 3);
        EF->Attribute |= EM22_ATTR_MOVING;
        EF->Gun_area = 4;
        pEm->Routine_2++;
        pEm->Timer0 = 0;
    case 2:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        Goto00(pEm, EF->pTarget->Pos_x, EF->pTarget->Pos_z, 8);
        if (Joint_move2(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x400)))
        {
            *(ULONG*)&pEm->Routine_0 = 0xF01;
        }

        Add_speedXZ(pEm, 0);
        pEm->Routine_3++;

        if (!EF->pTarget->Damage_cnt && !pEm->Timer0)
        {
            if (pEm->Routine_3 >= 2 && pEm->Routine_3 < 7)
            {
                Hit = Goto00_ck(pEm, EF->pTarget->Pos_x, EF->pTarget->Pos_z, 0x154);
                if (!Hit && pEm->L_pl < 2800 && EF->pTarget->Life >= 0)
                {    // target must be alive

                    SVECTOR Bpos;    // blood-effect position: part 13, 200 units lower (+y)

                    EF->pTarget->pEnemy_ptr = pEm;
                    *(ULONG*)&EF->pTarget->Routine_0 = 2;
                    EF->pTarget->Routine_1 += Cdir_ck(pEm, (ENEMY_WORK*)&G.Player);

                    Bpos.vx = pParts->Workm.t[0];
                    Bpos.vy = pParts->Workm.t[1] + 200;
                    Bpos.vz = pParts->Workm.t[2];
                    Esp_call(ESP_BIT(0x00, ESP_TYPE(0, 0), 0x2400), 0, &GsIDMATRIX, &Bpos);
                    Pad_vib_set0(5, 0);    // pad vibration
                    Pad_vib_fade_set(0xB, 200, 0x28, 3);

                    Hit = Pl_life_down(15, 0);

                    if (Hit & 2)
                    {
                        *(ULONG*)&G.Player.Routine_0 = 3;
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
    case 0:
        SET_MOVE(pEm, 6, 5, 3);
        EF->Attribute |= EM22_ATTR_MOVING;
        EF->Gun_area = 4;
        *(USHORT*)&pEm->Routine_2 = 1;
    case 1:
        if (Joint_move2(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x400)))
        {
            SET_MOVE(pEm, 0, 0, 0);
            *(USHORT*)&pEm->Routine_2 = 2;
        }
        Goto00(pEm, EF->pTarget->Pos_x, EF->pTarget->Pos_z, 0x40);
        break;
    case 2:
        if (pEm->L_pl < 2500)
        {
            *(ULONG*)&pEm->Routine_0 = 0xF01;
        }

        Goto00(pEm, EF->pTarget->Pos_x, EF->pTarget->Pos_z, 0x40);

        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        if (Joint_move2(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x1000)))
        {
            if (pEm->L_pl > 8000)
            {
                EF->Sence_lv = 1;
                *(ULONG*)&pEm->Routine_0 = 1;
                break;
            }

            if (pEm->L_pl < 2000)
            {
                *(ULONG*)&pEm->Routine_0 = 0xF01;
            }
            else
            {
                if (!(Rnd() & 3))
                {
                    SET_MOVE(pEm, 0, 0, 0);
                }
                *(USHORT*)&pEm->Routine_2 = 2;
            }
        }
        Add_speedXYZsuper(pEm, 0, 0);
        break;
    case 3:
        pEm->Routine_3++;
        if (pEm->Routine_3 >= 6)
        {
            SET_MOVE(pEm, 0, 0, 0);
            *(USHORT*)&pEm->Routine_2 = 2;
        }
    }
}

static VOID Em22_mv0e(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case 0:
        SET_MOVE(pEm, 4, 0, 15);
        EF->Attribute &= ~EM22_ATTR_MOVING;
        EF->Gun_area = 3;
        *(USHORT*)&pEm->Routine_2 = 1;
        pEm->Timer0 = 0;
    case 1:
        if (Joint_move2(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100)))
        {
            SET_MOVE(pEm, 4, 0, 3);
            pEm->Routine_2++;
        }
        break;
    case 2:
        if (Joint_move2(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x400)))
        {
            *(ULONG*)&pEm->Routine_0 = 0x401;
        }
    }

    pEm->Routine_3++;
    if (pEm->Routine_3 >= 11)
    {
        if (EF->pTarget = Em22_search_lv1(pEm))
        {
            *(ULONG*)&pEm->Routine_0 = 0xF01;
        }
    }
}

static VOID Em22_mv13(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case 0:
        EF->Attribute |= EM22_ATTR_MOVING;
        EF->Gun_area = 4;
        SET_MOVE(pEm, 1, 0, 15);
        pEm->Routine_2++;
    case 1:
        Goto00(pEm, EF->pTarget->Pos_x, EF->pTarget->Pos_z, 0x10);
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        Add_speedXZ(pEm, 0);
        if (Joint_move2(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100)))
        {
            *(ULONG*)&pEm->Routine_0 = 0xF01;
        }

        if (pEm->L_pl > 4000)
        {
            *(ULONG*)&pEm->Routine_0 = 0x1401;
        }
        else if (!EF->At_cnt && pEm->L_pl < 2000)
        {
            *(ULONG*)&pEm->Routine_0 = 0x901;
        }
    }
}

static VOID Em22_mv14(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case 0:
        EF->Attribute |= EM22_ATTR_MOVING;
        EF->Gun_area = 4;
        SET_MOVE(pEm, 30, 0, 15);
        pEm->Timer0 = 0;
        pEm->Timer1 = 0;
        EF->Wall_at = 0;
        pEm->Routine_2++;
    case 1:

        if (pEm->Sca_info & 1)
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
        Joint_move2(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
        Add_speedXZ(pEm, 0);

        if (++pEm->Timer0 >= 180)
        {
            *(ULONG*)&pEm->Routine_0 = 1;
        }

        else if (pEm->L_pl < 2200)
        {
            *(ULONG*)&pEm->Routine_0 = 0xF01;
        }
    }
}

static VOID Em22_mv17(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case 0:
        EF->pSca_dat = 0;
        pEm->Sce_free0 = 0;
        SET_MOVE(pEm, 3, 0, 0);
        Joint_move2(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x1000));
        EF->Gun_area = 0;
        pEm->Spd_y = 0;
        EF->Attribute |= EM22_ATTR_MOVING;
        pEm->Type |= EM_TYPE_SCE_FLG;
        pEm->Routine_2++;
    case 1:
        if (pEm->Sce_free0)
        {
            EF->Gun_area = 5;
            SET_MOVE(pEm, 18, 0, 0);
            pEm->Timer0 = -1;
            pEm->Type &= ~EM_TYPE_SCE_FLG;
            pEm->Routine_2++;
        }
        break;
    case 2:
        pEm->Spd_y += 0x48;
        pEm->Pos_y += pEm->Spd_y;
        if (Joint_move2(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x1000)))
        {
            SET_MOVE(pEm, 19, 0, 0);
            pEm->Routine_2++;
        }
        break;
    case 3:
        {
            SVECTOR Ck_pos = { 2200, 0, 0, 0 };    // forward vector, rotated through the super matrix; its XZ heading, snapped to a quarter turn, becomes Cdir_y

            pEm->Pos_y += 0xA8C;
            Rot_vector_super(pEm->Cdir_y, (MATRIX*)pEm->pSuper, &Ck_pos, &Ck_pos);
            G.pEm->Cdir_y = (Direction_ck(0, 0, Ck_pos.vx, Ck_pos.vz) + 0x100) & 0xC00;
            Em_init_super(pEm);
            pEm->Routine_2++;
        }
    case 4:
        pEm->Spd_y += 0x48;
        pEm->Pos_y += pEm->Spd_y;
        SET_MOVE(pEm, 19, 0, 0);
        Joint_move2(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x1000));
        if (pEm->Pos_y + pEm->Spd_y + 0x48 >= 0)
        {
            SET_MOVE(pEm, 19, 0, 0);
            pEm->Routine_2++;
        }
        break;
    case 5:
        EF->Gun_area = 4;
        pEm->Pos_y = 0;
        if (Joint_move2(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x1000)))
        {
            *(ULONG*)&pEm->Routine_0 = 1;
        }
    }
    pEm->Timer0++;
}

VOID EM_MAIN(ENEMY_WORK* pEm)
{
    register PARTS_W* pParts = (PARTS_W*)pEm->pSin_parts_ptr;    // base of the parts array
    VECTOR Vec;    // world position of part 0, the Oba_set_ofs anchor for the contact checks

    Root_ck(pEm, (VECTOR*)&G.Player.Pos_x, 0, 0);

    if (G.Stop_flg & STOP_ENEMY_MOVE)
    {
        return;
    }

    *(ULONG*)&Add_dir = 0;
    Add_dir.vz = 0;

    if (pEm->Damage_cnt & 0x7F)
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
        register ENEMY_WORK* pEm2;    // other enemy being tested for contact with this one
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
        VECTOR Pos;    // collision anchor: part 1 position plus the Sca_ofs offset

        SVECTOR Svec = { EF->Sca_ofs, 0, 0 };    // Sca_ofs along X, rotated in place by Cdir_y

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
            Sca_ck_em(pEm, 0x400);
        }
    }

    Oba_set_ofs(pEm, &Vec);
}

static VOID Em22_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    PARTS_W* pP;    // part being initialised (neck, tongue, then the two seeded root parts)

    pEm->Damage_flg = 0;
    pEm->Damage_cnt = 0;
    pEm->Sce_flg = 0;
    pEm->Down_cnt = 0;

    G.pPldamage_Em[18] = EM_PLDM;

    SET_MOVE(pEm, 1, 0, 0);
    Joint_move2(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));

    pEm->Be_flg |= EM_BE_SUPER_MATRIX;

    pP = &pEm->pSin_parts_ptr[8];
    pEm->Neck_flg = 0;
    pEm->Neck_no = 8;
    pP->Free[0] = 0;
    pP->Free[1] = 0;
    pP->Free[2] = 0x60;
    pP->Free[3] = 0x60;
    pP->Free[4] = 0x200;
    pP->Free[5] = 0x138;

    pP = &pEm->pSin_parts_ptr[22];
    pP->Be_flg = 0;
    pP->pSuper = (ULONG*)&pEm->pSin_parts_ptr[8].Workm;
    pP->pOya_parts = (ULONG*)&pEm->pSin_parts_ptr[8];
    pP->Pos_x = 0;
    pP->Pos_y = 0;
    pP->Pos_z = 0;
    pP->Cdir_x = 0x400;
    pP->Cdir_y = 0;
    pP->Cdir_z = 0x400;
    RotMatrix((SVECTOR*)&pP->Cdir_x, (MATRIX*)pP->M);

    Tongue_flg = 0;

    if (G.System_flg & SYS_ALT_DATA_SET)
    {    // alternate (+10) life tables; with either pair, COMMON_FLG_EM_LIFE_DOWN takes off 20 (easy) or 10
        if (G.System_flg & SYS_EASY_MODE)
        {
            pEm->Life = Em22_life_alt_easy[Rnd() & 0xF];
            if (Flg_ck(G.SaveData.Common_flg, COMMON_FLG_EM_LIFE_DOWN))
            {
                pEm->Life -= 20;
            }
        }
        else
        {
            pEm->Life = Em22_life_alt[Rnd() & 0xF];
            if (Flg_ck(G.SaveData.Common_flg, COMMON_FLG_EM_LIFE_DOWN))
            {
                pEm->Life -= 10;
            }
        }
    }
    else
    {
        if (G.System_flg & SYS_EASY_MODE)
        {
            pEm->Life = Em22_life_easy[Rnd() & 0xF];
            if (Flg_ck(G.SaveData.Common_flg, COMMON_FLG_EM_LIFE_DOWN))
            {
                pEm->Life -= 20;
            }
        }
        else
        {
            pEm->Life = Em22_life[Rnd() & 0xF];
            if (Flg_ck(G.SaveData.Common_flg, COMMON_FLG_EM_LIFE_DOWN))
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

    *(ULONG*)&pEm->Routine_0 = 1;
    if (pEm->Type & EM_TYPE_SCE_FLG)
    {
        pEm->Routine_1 = Scenario_type_set[pEm->Type & 0xF];
    }
    else
    {
        pEm->Routine_1 = Normal_type_set[pEm->Type & 0xF];
    }

    Add_dir.vx = Add_dir.vy = Add_dir.vz = 0;
    switch ((pEm->Type >> 8) & 0xF)
    {
    case 0:

        Em22_Atd_set_1(pEm);
        break;
    case 1:
        Add_dir.vz = 0x400;
        pEm->Timer3 = 0;
        pEm->Be_flg |= SC_AT;
        Em22_Atd_set_2(pEm);
        break;
    case 2:
        Add_dir.vz = -0x400;
        pEm->Timer3 = 2;
        Em22_Atd_set_2(pEm);
        pEm->Be_flg |= SC_AT;
        break;
    case 3:
        Add_dir.vx = -0x400;
        pEm->Timer3 = 3;
        Em22_Atd_set_2(pEm);
        pEm->Be_flg |= SC_AT;
        break;
    case 4:
        Add_dir.vx = 0x400;
        pEm->Timer3 = 1;
        Em22_Atd_set_2(pEm);
        pEm->Be_flg |= SC_AT;
        break;
    case 5:
        Add_dir.vx = 0x800;
        Add_dir.vy = 0x800;
        Em22_Atd_set_1(pEm);
        break;
    }

    pEm->Be_flg &= ~EM_BE_HIT_PART_MASK;
    pEm->Be_flg |= (EM_BE_HIT_PART0 | EM_BE_HIT_PART1);

    Kage_work_set((ULONG*)&pEm->pKage_work, 0, EF->Kage_x | (EF->Kage_z << 16), 0, (VECTOR*)pEm->pSin_parts_ptr[2].Workm.t);

    ((KAGE_WORK*)pEm->pKage_work)->Off_x = 250;

    pP = &pEm->pSin_parts_ptr[0];    // seed the first two parts' positions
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
    SVECTOR Ck_pos = { 2200, 0, 0, 0 };    // wall probe offset passed to Wall_turn_ck
    VECTOR Vec;    // wall-center destination handed to Goto00_super
    register SCA_DATA** ppSca_data;    // cursor over the null-terminated wall hit list
    register LONG Dir;    // Sca_get_dir: which edge of the wall box the enemy is nearest (0..3)
    register LONG Dis;    // distance along X or Z from the enemy to that edge
    register LONG Best_dis = 0x7FFFFFFF;    // nearest wall distance found so far
    register GLOBAL* pG = &G;    // local alias for global G state

    switch (pEm->Routine_2)
    {
    case 0:
        pEm->Move_no = 1;
        pEm->Routine_2++;
    case 1:
        if (EF->Attribute & EM22_ATTR_MOVING)
        {
            pEm->Routine_2++;
        }
        else
        {
            pEm->Routine_2 += Mot_play2(pEm, 6, 0xF, JOINT_FWD);
            break;
        }
    case 2:
        EF->Attribute |= EM22_ATTR_MOVING;
        EF->Gun_area = 4;

        Sca_search(0xF, 0x200, -1);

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

    case 3:

        Vec.vx = EF->Dest_x;
        Vec.vy = pEm->Pos_y;
        Vec.vz = EF->Dest_z;
        Goto00_super(pEm, &Vec, 0x40);

        if (pEm->Sca_info & 1)
        {
            pEm->Timer1++;
        }

        if (pEm->Timer0 >= 0xB4)
        {
            *(ULONG*)&pEm->Routine_0 = 1;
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

    case 4:
        if (Mot_play2(pEm, 0x11, 0xF, JOINT_FWD))
        {
            Wall_turn_end(pEm);
            EF->Attribute &= ~EM22_ATTR_WALL_CLIMB_UP;
            pEm->Routine_2++;
            break;
        }
        Wall_turning(pEm);
        break;

    case 5:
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
    case 6:
        if (Mot_play2(pEm, 0x11, 0xF, JOINT_FWD))
        {
            Wall_turn_end(pEm);
            EF->Attribute &= ~EM22_ATTR_WALL_CLIMB_DOWN;
            *(ULONG*)&pEm->Routine_0 = 0x1501;
            break;
        }
        Wall_turning(pEm);
    }
}

static VOID Em22_mv07(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    static SVECTOR Ck_pos = { 2200, 0, 0, 0 };    // wall probe offset passed to Em22_wall_hosei
    register LONG Wall_dir;    // Em22_wall_hosei result: new wall direction, or 0x20000000/0x40000000/0x80000000 status bits
    SVECTOR Svec;    // corner step offset, rotated to the new heading before it is applied to Pos_x/Pos_z

    switch (pEm->Routine_2)
    {
    case 0:
        SET_MOVE(pEm, 1, 0, 15);
        EF->Attribute |= EM22_ATTR_MOVING;
        EF->Gun_area = 4;
        pEm->Routine_2 = 1;
    case 1:

        Wall_dir = Em22_wall_hosei(pEm, &Ck_pos);

        if (Em22_search_lv0(pEm))
        {
            *(ULONG*)&pEm->Routine_0 = 0xD01;
            break;
        }

        if (Wall_dir & 0x20000000)
        {
            *(ULONG*)&pEm->Routine_0 = 0xD01;
            break;
        }

        if (Wall_dir < 0)
        {
            goto next;
        }

        pEm->Be_flg |= EM_BE_FALLING;
        if (Wall_dir & 0x40000000)
        {
            pEm->Routine_2 = 5;
            goto deko;
        }
        pEm->Routine_2 = 3;
        EF->Wall_dir_new = Wall_dir;
        goto boko;

    next:

        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        Joint_move2(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
        Add_speedXYZsuper(pEm, 0, 0);

        break;

    case 3:
    boko:

        SET_MOVE(pEm, 17, 0, 15);
        pEm->Routine_2 = 4;
    case 4:
        if (Joint_move2(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100)))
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
            pEm->Routine_2 = 0;
        }
        break;

    case 5:
    deko:
        SET_MOVE(pEm, 16, 0, 15);
        pEm->Routine_2 = 6;
    case 6:
        if (Joint_move2(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100)))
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
            pEm->Routine_2 = 0;
        }
    }
}

static VOID Em22_mv0a(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register LONG Dir;    // player's bearing from the enemy's heading (Get_dir_pl)
    SVECTOR Unused = { 0, 400, 0, 0 };    // copied to the frame but never read

    switch (pEm->Routine_2)
    {
    case 0:
        pEm->Spd_x = 0;
        pEm->Spd_z = 0;
        pEm->Spd_y = 0;
        EF->Spd_x_add = 0;
        EF->Spd_y_add = 0;
        pEm->Timer0 = 0;
        EF->Ground_y = pEm->Pos_y;
        if (!(EF->Attribute & EM22_ATTR_MOVING))
        {
            pEm->Routine_2 = 2;
            goto jump;
        }
        SET_MOVE(pEm, 6, 0, 3);
        pEm->Routine_2++;
    case 1:
        pEm->Routine_2 += Joint_move2(pEm, Kan, Seq, JOINT_LATE(JOINT_REV, 0x400));
        break;
    case 2:
    jump:
        EF->Gun_area = 3;
        EF->Spd_x_add = -10;
        EF->Spd_y_add = 0;
        EF->Attribute &= ~EM22_ATTR_MOVING;
        Snd_se_enem(8, pEm);
        pEm->Routine_2++;
    case 3:
        pEm->Routine_2 += Mot_play2(pEm, 0x1F, 0, JOINT_FWD);
        Goto00(pEm, EF->pTarget->Pos_x, EF->pTarget->Pos_z, 6);
        break;
    case 4:
        pEm->Spd_x = 550;
        pEm->Spd_y = -245;
        EF->Spd_x_add = -8;
        EF->Spd_y_add = 35;
        pEm->Pos_y -= 0x72F;
        EF->Attribute |= EM22_ATTR_JUMP_FALL;
        pEm->Routine_2++;
    case 5:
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
                    Pad_vib_fade_set(0x16, 0xFF, 0x32, 3);
                    Pad_vib_fade_set(0xC, 0x37, 0x28, 0x16);
                    Pl_life_down(EF->pTarget->Life >= 111 ? 100 : 80, 0);
                    Snd_se_enem(10, pEm);
                    if (EF->pTarget->Life < 0)
                    {
                        *(ULONG*)&G.Player.Routine_0 = 3;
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
                        *(ULONG*)&EF->pTarget->Routine_0 = 0x202;
                        EF->pTarget->Routine_1 += Cdir_ck(pEm, (ENEMY_WORK*)&G.Player);
                    }
                }
            }
        }
        break;
    case 6:
        SET_MOVE(pEm, 32, 28, 0);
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
    case 7:
        if (Mot_play2(pEm, 0x21, 0, JOINT_FWD))
        {
            *(ULONG*)&pEm->Routine_0 = 0xF01;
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
    SVECTOR Pos[4] =    // effect offsets on the player, one per two steps; rotated in place by G.Player.Timer0 << 11 (a killing leap hit leaves Timer0 0 or 1)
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
    case 0:
        EF->pSca_dat = 0;
        SET_MOVE(pEm, 3, 0, 0);
        EF->Attribute |= EM22_ATTR_MOVING;
        EF->Gun_area = 0;
        pEm->Spd_y = 0;
        pEm->Routine_2++;
    case 1:
        Joint_move2(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x1000));

        if (EF->Sence_lv == 2 || (EF->pTarget = Em22_search_lv0(pEm)))
        {
            EF->Gun_area = 5;
            SET_MOVE(pEm, 18, 0, 0);
            pEm->Timer0 = -1;
            pEm->Routine_2++;
        }
        break;
    case 2:
        pEm->Spd_y += 0x48;
        pEm->Pos_y += pEm->Spd_y;
        if (Joint_move2(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x1000)))
        {
            pEm->Routine_2++;
            SET_MOVE(pEm, 19, 0, 0);
        }
        break;
    case 3:
        {
            SVECTOR Ck_pos = { 2200, 0, 0, 0 };    // forward vector, rotated through the super matrix; its XZ heading, snapped to a quarter turn, becomes Cdir_y

            pEm->Pos_y += 0xA8C;
            Rot_vector_super(pEm->Cdir_y, (MATRIX*)pEm->pSuper, &Ck_pos, &Ck_pos);
            G.pEm->Cdir_y = (Direction_ck(0, 0, Ck_pos.vx, Ck_pos.vz) + 0x100) & 0xC00;
            Em_init_super(pEm);
            pEm->Routine_2++;
        }
    case 4:
        pEm->Spd_y += 0x48;
        pEm->Pos_y += pEm->Spd_y;
        SET_MOVE(pEm, 19, 0, 0);
        Joint_move2(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x1000));

        if (pEm->Pos_y + pEm->Spd_y + 0x48 >= 0)
        {
            SET_MOVE(pEm, 19, 0, 0);
            pEm->Routine_2++;
        }
        break;

    case 5:
        EF->Gun_area = 4;
        pEm->Pos_y = 0;
        if (Joint_move2(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x1000)))
        {
            *(ULONG*)&pEm->Routine_0 = 1;
        }
    }
    pEm->Timer0++;
}

static VOID Em22_mv0d(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register LONG Tmp;    // wall-direction difference (Timer3 - Timer2); if its magnitude is over 1 it is divided by -3.  its sign picks the motion variant

    switch (pEm->Routine_2)
    {
    case 0:
        pEm->Timer0 = 0;
        pEm->Timer1 = 0;    // height offset for case 1; JOINT_FWD for case 3
        pEm->Be_flg |= (EM_BE_FALLING | SC_AT);
        pEm->Damage_cnt |= 0x80;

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
                SET_MOVE(pEm, 26, 0, 15);
            }
            else
            {
                SET_MOVE(pEm, 12, 0, 15);
            }
            pEm->Routine_2++;
        }
        else
        {
            SET_MOVE(pEm, 27, 0, 15);
            if (Tmp < 0)
            {
                pEm->Timer1 = JOINT_REV;
            }
            pEm->Routine_2 = 3;
            Em22_Atd_set_1(pEm);
            goto side;
        }
    case 1:
        if (pEm->Timer1 < -20 || pEm->Timer1 > 20)
        {
            pEm->Timer1 -= pEm->Spd_y;
            pEm->Pos_y += pEm->Spd_y;
        }

        if (Joint_move2(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100)))
        {
            SVECTOR Vec = { 0x64F, 0, 0, 0 };    // step off the wall onto the floor, rotated by the wall direction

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

    case 2:
        pEm->Move_cnt = 0;
        Mot_play2_spxz(pEm, 3, 3, JOINT_FWD);
        EF->Attribute |= EM22_ATTR_MOVING;
        EF->Gun_area = 4;
        pEm->Timer0++;
        pEm->Be_flg &= ~(EM_BE_FALLING | SC_AT);
        pEm->Damage_cnt &= 0x7F;
        if (pEm->Timer0 >= 4)
        {
            *(ULONG*)&pEm->Routine_0 = 0xE01;
        }
        break;

    case 3:
    side:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        if (Joint_move2(pEm, Kan, Seq, JOINT_LATE(pEm->Timer1, 0x100)))
        {
            pEm->Routine_2 = 0;
        }

        if (pEm->Timer1 != JOINT_FWD)
        {
            Add_speedXYZsuper(pEm, 0x800, 0);
        }
        else
        {
            Add_speedXYZsuper(pEm, 0, 0);
        }
    }
}

static VOID Em22_mv0f(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register SHORT Dir;    // target's bearing relative to the enemy's heading, folded to 0..0x800, then bucketed by Branch (0 = ahead .. 3 = behind)

    if (EF->pTarget->Life < 0 || pEm->Routine_0 == 7)
    {
        *(ULONG*)&pEm->Routine_0 = 0xE01;
        goto exit;
    }

    if ((pEm->Type & 0x10) && pEm->Life < 50)
    {
        if (!(Rnd() & 3))
        {
            *(ULONG*)&pEm->Routine_0 = 0x101;
            goto exit;
        }
    }

    Dir = Direction_ck(pEm->Pos_x, pEm->Pos_z, EF->pTarget->Pos_x, EF->pTarget->Pos_z);

    Dir = (Dir - pEm->Cdir_y) & 0xFFF;
    if (Dir > 0x800)
    {
        Dir = 0x1000 - Dir;
    }
    Dir = Branch(Dir, 0x100, 0x200, 0x600);

    switch (Branch(pEm->L_pl, 2500, 4500, 6500))
    {
    case 0:

        switch (Dir)
        {
        case 0:
            if (!EF->At_cnt)
            {
                if (!(Rnd() & 3))
                {
                    *(ULONG*)&pEm->Routine_0 = 0x901;
                    goto exit;
                }
            }
            *(ULONG*)&pEm->Routine_0 = 0x601;
            goto exit;

        case 1:
            if (!EF->At_cnt)
            {
                if (!(Rnd() & 3))
                {
                    *(ULONG*)&pEm->Routine_0 = 0x901;
                    goto exit;
                }
            }
            *(ULONG*)&pEm->Routine_0 = 0x601;
            goto exit;

        case 2:
        case 3:
            if (!EF->At_cnt)
            {
                if (!(Rnd() & 3))
                {
                    *(ULONG*)&pEm->Routine_0 = 0x901;
                    goto exit;
                }
                *(ULONG*)&pEm->Routine_0 = 0x201;
                goto exit;
            }
            *(ULONG*)&pEm->Routine_0 = 0x601;
            goto exit;
        }
        break;

    case 1:

        switch (Dir)
        {
        case 0:
            if (!EF->At_cnt)
            {    // random choice by the target's life
                if (EF->pTarget->Life >= 100)
                {
                    if ((Rnd() & 7) < 3)
                    {
                        *(ULONG*)&pEm->Routine_0 = 0xA01;
                    }
                    else if (Rnd() & 2)
                    {
                        *(ULONG*)&pEm->Routine_0 = 0x1301;
                    }
                    else
                    {
                        *(ULONG*)&pEm->Routine_0 = 0x801;
                    }
                }
                if (EF->pTarget->Life < 100)
                {
                    if ((Rnd() & 7) < 2)
                    {
                        *(ULONG*)&pEm->Routine_0 = 0xA01;
                    }
                    else
                    {
                        *(ULONG*)&pEm->Routine_0 = 0x801;
                    }
                }
                goto exit;
            }
            *(ULONG*)&pEm->Routine_0 = 0x1301;
            goto exit;
        case 1:
            if (EF->At_cnt)
            {
                if (!(Rnd() & 1))
                {
                    *(ULONG*)&pEm->Routine_0 = 0x1301;
                    goto exit;
                }
                *(ULONG*)&pEm->Routine_0 = 0x601;
                goto exit;
            }
            *(ULONG*)&pEm->Routine_0 = 0x801;
            goto exit;

        case 2:
        case 3:
            *(ULONG*)&pEm->Routine_0 = 0x201;
            goto exit;
        }
        break;

    case 2:

        switch (Dir)
        {
        case 0:
            if (!(EF->Attribute & EM22_ATTR_DM_RECOVER))
            {    // random choice by the target's life
                if (EF->pTarget->Life >= 100)
                {
                    if ((Rnd() & 7) < 5)
                    {
                        *(ULONG*)&pEm->Routine_0 = 0xA01;
                    }
                    else
                    {
                        *(ULONG*)&pEm->Routine_0 = 0x1301;
                    }
                }
                if (EF->pTarget->Life < 100)
                {
                    if ((Rnd() & 7) < 2)
                    {
                        *(ULONG*)&pEm->Routine_0 = 0xA01;
                    }
                    else
                    {
                        *(ULONG*)&pEm->Routine_0 = 0x1301;
                    }
                }
                goto exit;
            }
            *(ULONG*)&pEm->Routine_0 = 0x1301;
            goto exit;

        case 1:
            if (!(Rnd() & 3))
            {
                *(ULONG*)&pEm->Routine_0 = 0x201;
                goto exit;
            }
            *(ULONG*)&pEm->Routine_0 = 0x1301;
            goto exit;

        case 2:
        case 3:
            *(ULONG*)&pEm->Routine_0 = 0x1401;
            goto exit;
        }

        break;

    case 3:

        if (pEm->L_pl < 10000 || EF->Sence_lv != 2)
        {
            EF->Sence_lv = 2;
            switch (Dir)
            {
            case 0:
            case 1:
            case 2:    // random choice by the target's life
                if (EF->pTarget->Life >= 100)
                {
                    if ((Rnd() & 7) < 5)
                    {
                        *(ULONG*)&pEm->Routine_0 = 0xA01;
                    }
                    else
                    {
                        *(ULONG*)&pEm->Routine_0 = 0x1401;
                    }
                }
                if (EF->pTarget->Life < 100)
                {
                    if ((Rnd() & 7) < 2)
                    {
                        *(ULONG*)&pEm->Routine_0 = 0xA01;
                    }
                    else
                    {
                        *(ULONG*)&pEm->Routine_0 = 0x1401;
                    }
                }
                goto exit;

            case 3:
                *(ULONG*)&pEm->Routine_0 = 0xC01;
                goto exit;
            }
            break;
        }
        *(ULONG*)&pEm->Routine_0 = 0xC01;
    }

exit:
    if (pEm->Routine_1 != 0xF)
    {
        Em22_mv[pEm->Routine_1](pEm, Kan, Seq);
    }

    EF->Attribute &= ~EM22_ATTR_DM_RECOVER;
}

static VOID Em22_mv10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case 0:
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

    case 1:
        pEm->Spd_y += 0x48;
        pEm->Pos_y += pEm->Spd_y;
        pEm->Routine_2 += Mot_play2(pEm, 0x12, 0, JOINT_FWD);
        break;

    case 2:
        {
            SVECTOR Ck_pos = { 2200, 0, 0, 0 };    // forward vector, rotated through the super matrix; its XZ heading, snapped to a quarter turn, becomes Cdir_y

            pEm->Pos_y += 0xA8C;
            Rot_vector_super(pEm->Cdir_y, (MATRIX*)pEm->pSuper, &Ck_pos, &Ck_pos);
            G.pEm->Cdir_y = (Direction_ck(0, 0, Ck_pos.vx, Ck_pos.vz) + 0x100) & 0xC00;
            Em_init_super(pEm);
            SET_MOVE(pEm, 19, 0, 0);
            pEm->Routine_2++;
        }
    case 3:
        pEm->Spd_y += 0x48;
        pEm->Pos_y += pEm->Spd_y;
        pEm->Move_cnt = 0;
        Joint_move2(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));

        if (pEm->Pos_y + pEm->Spd_y + 0x48 >= 0)
        {
            EF->Gun_area = 3;
            Em22_Atd_set_1(pEm);
            pEm->Be_flg &= ~SC_AT;    // Em22_Atd_set_1 does not clear it
            pEm->Move_no = 0;
            pEm->Routine_2++;
        }
        break;

    case 4:
        pEm->Pos_y = 0;
        pEm->Routine_2 += Mot_play2(pEm, 0x13, 0, JOINT_FWD);
        break;

    case 5:
        Mot_play2_spxz(pEm, 3, 3, JOINT_FWD);
        EF->Attribute |= EM22_ATTR_MOVING;
        EF->Gun_area = 4;
        if (pEm->Sce_free0)
        {
            *(ULONG*)&pEm->Routine_0 = 0xE01;
        }
    }
}

static VOID Em22_mv11(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case 0:
        pEm->Move_cnt = 0;
        Mot_play2_spxz(pEm, 3, 0, JOINT_FWD);
        if (pEm->Sce_free0)
        {
            pEm->Sce_free0 = 0;
            pEm->Type &= ~EM_TYPE_SCE_FLG;
            pEm->Routine_2++;
            pEm->Spd_y = 0;
            SET_MOVE(pEm, 19, 0, 15);
        }
        break;

    case 1:
        pEm->Spd_y += 0x48;
        pEm->Pos_y += pEm->Spd_y;
        pEm->Move_cnt = 0;
        Joint_move2(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));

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

    case 2:
        pEm->Pos_y = 0;
        pEm->Routine_2 += Mot_play2(pEm, 0x13, 0, JOINT_FWD);
        break;

    case 3:
        Mot_play2_spxz(pEm, 3, 3, JOINT_FWD);
        EF->Attribute |= EM22_ATTR_MOVING;
        EF->Gun_area = 4;
        if (pEm->Sce_free0)
        {
            *(ULONG*)&pEm->Routine_0 = 0xE01;
        }
    }
}

static VOID Em22_mv12(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case 0:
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

    case 1:
        Mot_play2_sp(pEm, 0, 0, JOINT_FWD);
        if (pEm->Sce_free0)
        {
            pEm->Routine_2++;
        }
        break;
    case 2:
        break;
    }
}

static VOID Em22_mv15(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case 0:
        pEm->Move_no = 1;
        pEm->Routine_2++;
        pEm->Timer0 = 0;
        EF->Wall_at = 0;
    case 1:
        pEm->Timer0++;

        Goto00_super(pEm, (VECTOR*)&EF->pTarget->Pos_x, 0x40);
        Mot_play2_sp(pEm, 0, 0xF, JOINT_FWD);

        if (pEm->L_pl < 2500 || pEm->Timer0 >= 0x100)
        {
            EF->Sence_lv = 2;
            *(ULONG*)&pEm->Routine_0 = 0xB01;
        }
    }
}

static VOID Em22_mv16(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case 0:

        pEm->Be_flg |= SC_AT;
        Mot_play2(pEm, 0xE, 0, JOINT_FWD);
        pEm->Move_no = 0;
        pEm->Move_cnt = 0;
        if (pEm->Sce_free0)
        {
            pEm->Routine_2++;
        }

        break;

    case 1:
        if (pEm->Move_cnt >= 5)
        {
            Approach_one(&pEm->Pos_y, 0, 100);
        }
        if (Mot_play2_sp(pEm, 0xE, 0, JOINT_FWD))
        {
            pEm->Be_flg &= ~SC_AT;
            pEm->Type &= 0xFFF;
            *(ULONG*)&pEm->Routine_0 = 0x501;
        }
        break;
    case 2:
        break;
    }
}

static VOID Em22_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (pEm->Routine_1 != 0xFF)
    {
        EF->pTarget = (ENEMY_WORK*)&G.Player;
        EF->Wep_no = pEm->Routine_1;

        if (Tongue_flg == pEm->Work_no)
        {
            Tongue_flg = 0;
        }
        EF->Sence_lv = 2;
        pEm->Routine_1 = 0xFF;
        Em22_damage_ck(pEm);
        if (pEm->Damage_no)
        {
            pEm->Be_flg &= ~(EM_BE_DYING | EM_BE_FALLING | SC_AT);
            EF->Attribute &= ~(EM22_ATTR_WALL_CLIMB_UP | EM22_ATTR_WALL_CLIMB_DOWN | EM22_ATTR_JUMP_FALL | 0x0030);    // 0x0030 is EM22_ATTR_WALL_XZ_DONE | EM22_ATTR_WALL_Y_DONE
        }
    }

    Em22_dm[pEm->Damage_no](pEm, Kan, Seq);
}

static VOID Em22_damage_ck(ENEMY_WORK* pEm)
{
    register ULONG Dir;    // Cdir_ck against the target, nonzero when the headings are within a quarter turn; picks 4 over 3, or sets DAMAGE_FLG_HIT_FRONT

    if (!(EF->Attribute & EM22_ATTR_WALL_CLIMB_UP))
    {
        if (EF->Attribute & EM22_ATTR_JUMP_FALL)    // damage type 7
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
            *(ULONG*)&pEm->Routine_0 = 0x1301;
            return;
        }
        else
        {
            if (Rnd() & 1)
            {
                *(ULONG*)&pEm->Routine_0 = 0xC01;
            }
            else
            {
                *(ULONG*)&pEm->Routine_0 = 0xF01;
            }
        }
    }
    else
    {
        if (!Goto00_ck(EF->pTarget, pEm->Pos_x, pEm->Pos_z, 0x1E0))
        {
            *(ULONG*)&pEm->Routine_0 = 0x1401;
        }
        else
        {
            *(ULONG*)&pEm->Routine_0 = 0xC01;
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
        if (pEm->Routine_1 != 0xFF)
        {
            EF->Attribute |= EM22_ATTR_DM_RECOVER;
            Em22_mv[pEm->Routine_1](pEm, Kan, Seq);
            EF->Attribute &= ~EM22_ATTR_DM_RECOVER;
        }
    }
    else
    {
        *(ULONG*)&pEm->Routine_0 = 3;
    }
}

static VOID Em22_dm_s(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    SVECTOR L_spd;    // knockback speed rotated into the attacker's frame, added to Pos_x/Pos_z

    if (pEm->Damage_flg & DAMAGE_FLG_HIT_FRONT)
    {
        switch (pEm->Routine_3)
        {
        case 0:
            Snd_se_enem(7, pEm);
            Blood_move(pEm, &Wep_blood_tbl[EF->Wep_no], 1);
            pEm->Spd_x = 100;
            pEm->Spd_y = pEm->Spd_z = 0;
            Goto01(pEm, EF->pTarget->Cdir_y, 0x80);

            SET_MOVE(pEm, 8, 0, 3);
            EF->Attribute &= ~EM22_ATTR_MOVING;
            pEm->Routine_3 = 1;

        case 1:
            if (pEm->Spd_x > 0)
            {
                pEm->Spd_x -= 6;
            }
            Rot_vector(EF->pTarget->Cdir_y, (SVECTOR*)&pEm->Spd_x, &L_spd);
            pEm->Pos_x += L_spd.vx;
            pEm->Pos_z += L_spd.vz;
            pEm->Routine_3 += Joint_move2(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x400));
            break;
        case 2:
            if (pEm->Life >= 0)
            {
                Em22_damage_after_ck(pEm);
            }
            else
            {
                *(ULONG*)&pEm->Routine_0 = 3;
            }
        }
    }
    else
    {
        switch (pEm->Routine_3)
        {
        case 0:
            Snd_se_enem(7, pEm);
            Blood_move(pEm, &Wep_blood_tbl[EF->Wep_no], 0);
            pEm->Spd_x = 100;
            pEm->Spd_y = pEm->Spd_z = 0;
            Goto01(pEm, EF->pTarget->Cdir_y + 0x800, 0x80);

            SET_MOVE(pEm, 8, 0, 3);
            EF->Attribute &= ~EM22_ATTR_MOVING;
            pEm->Routine_3 = 1;

        case 1:
            if (pEm->Spd_x > 0)
            {
                pEm->Spd_x -= 6;
            }
            Rot_vector(EF->pTarget->Cdir_y, (SVECTOR*)&pEm->Spd_x, &L_spd);
            pEm->Pos_x += L_spd.vx;
            pEm->Pos_z += L_spd.vz;
            pEm->Routine_3 += Joint_move2(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x400));
            break;
        case 2:
            if (pEm->Life >= 0)
            {
                Em22_damage_after_ck(pEm);
            }
            else
            {
                *(ULONG*)&pEm->Routine_0 = 3;
            }
        }
    }
}

static VOID Em22_dm_fall(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    SVECTOR L_spd;    // unused: reserves a frame slot but is never read
    register LONG Up_dir;    // Timer2, or 4 when Timer2 is 0; motion 0x17 when Timer3 is below it, else 0x18
    UCHAR next_routine;    // holds the case-3 Routine_3 increment across the disjoint stores below

    switch (pEm->Routine_3)
    {
    case 0:
        pEm->Damage_cnt |= 0x80;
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
            SET_MOVE(pEm, 23, 0, 0);
        }
        else
        {
            SET_MOVE(pEm, 24, 0, 0);
        }

        EF->Attribute |= EM22_ATTR_MOVING;
        pEm->Routine_3 = 1;
        pEm->Timer0 = 4;
        do
        {
        }
        while (0);    // scheduling barrier

        pEm->Routine_3 += Joint_move2(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x1000));
        break;

    case 2:
        pEm->Pos_y += 0x4F5;
        pEm->Cdir_y = ((UCHAR)pEm->Timer2 << 10) - 0x800;
        Em_init_super(pEm);
        pEm->Routine_3++;

    case 3:
        SET_MOVE(pEm, 25, 0, 0);
        Joint_move2(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x400));

        if (pEm->Pos_y >= 0)
        {
            EF->pSca_dat = 0;
            Em22_Atd_set_1(pEm);
            // codegen: the next step is read into a local ahead of the stores below
            next_routine = pEm->Routine_3 + 1;
            pEm->Be_flg &= ~SC_AT;
            SET_MOVE(pEm, 25, 0, 0);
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
            while (0);    // scheduling barrier (keeps the Joint_move2 setup below Routine_3++, so the tail cross-jumps into case 5)

            pEm->Routine_3 += Joint_move2(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x1000));
        }
        break;
    case 5:
        if (pEm->Life < 0)
        {
            pEm->Damage_cnt &= 0x7F;
            EF->Gun_area = 3;
            pEm->Be_flg &= ~(EM_BE_FALLING | SC_AT);
            pEm->Routine_2++;
            break;
        }
        SET_MOVE(pEm, 22, 0, 0);
        pEm->Routine_3++;
    case 1: case 4: case 6:
        pEm->Routine_3 += Joint_move2(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x1000));
        break;
    case 7:
        pEm->Damage_cnt &= 0x7F;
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
    VECTOR TmpV1;    // unused: reserves a frame slot but is never read
    VECTOR TmpV2;    // unused: reserves a frame slot but is never read

    switch (pEm->Routine_3)
    {
    case 0:

        pEm->Damage_cnt |= 0x80;
        Snd_se_enem(7, pEm);
        Blood_move(pEm, &Wep_blood_tbl[EF->Wep_no], 0);
        pEm->Spd_x = 50;
        pEm->Spd_y = pEm->Spd_z = 0;
        Rot_vector(EF->pTarget->Cdir_y, (SVECTOR*)&pEm->Spd_x, (SVECTOR*)&pEm->Spd_x);
        Goto01(pEm, EF->pTarget->Cdir_y + 0x800, 0x80);
        pEm->Timer0 = Rnd() & 0x11;    // random hold time

        pEm->Atd[2].Ofs_x = -0x2A0;
        pEm->Atd[2].Ofs_z = 0;

        SET_MOVE(pEm, 9, 0, 0);
        EF->Attribute |= EM22_ATTR_MOVING;
        pEm->Routine_3 = 1;
    case 1:
        pEm->Routine_3 += Joint_move2(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x1000));
        if (EF->Sca_ofs > -800)
        {
            EF->Sca_ofs -= 40;
        }

        EF->Gun_area = 3;
        pEm->Pos_x += pEm->Spd_x;
        pEm->Pos_z += pEm->Spd_z;
        break;

    case 2:
        if (pEm->Life < 0)
        {
            pEm->Routine_2++;
            pEm->Routine_3 = 0;
            break;
        }
        if (--pEm->Timer0 > 0)
        {
            break;    // holds for Timer0 frames
        }
        SET_MOVE(pEm, 22, 0, 3);

        pEm->Timer0 = 0;
        pEm->Routine_3 = 3;    // breaks, so case 3 starts on the next frame
        break;
    case 3:
        pEm->Timer0++;
        if (EF->Sca_ofs < -500)
        {
            EF->Sca_ofs += 80;
        }

        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        if (Joint_move2(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x400)))
        {
            pEm->Damage_cnt &= 0x7F;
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
    case 0:
        pEm->Damage_cnt |= 0x80;
        Snd_se_enem(7, pEm);
        Blood_move(pEm, &Wep_blood_tbl[EF->Wep_no], 1);
        pEm->Spd_x = 100;
        pEm->Spd_y = pEm->Spd_z = 0;
        Rot_vector(EF->pTarget->Cdir_y, (SVECTOR*)&pEm->Spd_x, (SVECTOR*)&pEm->Spd_x);
        Goto01(pEm, EF->pTarget->Cdir_y, 0x80);
        pEm->Timer0 = 0;

        SET_MOVE(pEm, 10, 0, 3);
        EF->Attribute |= EM22_ATTR_MOVING;
        pEm->Routine_3 = 1;
    case 1:
        pEm->Routine_3 += Joint_move2(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x400));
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

    case 2:
        if (pEm->Life < 0)
        {
            pEm->Routine_2++;
            pEm->Routine_3 = 0;
            break;
        }
        SET_MOVE(pEm, 5, 0, 15);
        EF->Attribute |= EM22_ATTR_MOVING;
        pEm->Routine_3 = 3;
    case 3:
        if (Joint_move2(pEm, Kan, Seq, JOINT_LATE(JOINT_REV, 0x100)))
        {
            pEm->Damage_cnt &= 0x7F;
            EF->Gun_area = 3;
            Em22_damage_after_ck(pEm);
        }
    }
}

static VOID Em22_dm_fall_v(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    SVECTOR L_spd;    // unused: reserves a frame slot but is never read
    UCHAR next_routine;    // holds the case-3 Routine_3 increment across the disjoint stores below

    switch (pEm->Routine_3)
    {
    case 0:
        pEm->Damage_cnt |= 0x80;
        Snd_se_enem(7, pEm);
        Blood_move(pEm, &Wep_blood_tbl[EF->Wep_no], 0);
        pEm->Spd_y = pEm->Spd_x = pEm->Spd_z = 0;
        SET_MOVE(pEm, 34, 0, 0);
        EF->Attribute |= EM22_ATTR_MOVING;
        pEm->Routine_3 = 1;
        pEm->Timer0 = 4;
    case 1:
        pEm->Routine_3 += Joint_move2(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x1000));
        if (pEm->Move_cnt < 6)
        {
            pEm->Spd_y = 0;
        }
        break;

    case 2:
        {
            register ULONG Axis;    // Get_axis2 of the super matrix; picks the X/Z push-off direction (none for 0 and 1)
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

    case 3:
        SET_MOVE(pEm, 25, 0, 0);
        Joint_move2(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x400));

        if (pEm->Pos_y >= 0)
        {
            EF->pSca_dat = 0;
            Em22_Atd_set_1(pEm);
            // codegen: the next step is read into a local ahead of the stores below
            next_routine = pEm->Routine_3 + 1;
            pEm->Be_flg &= ~SC_AT;
            SET_MOVE(pEm, 25, 0, 0);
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
            while (0);    // scheduling barrier (keeps the Joint_move2 setup below Routine_3++, so the tail cross-jumps into case 5)

            pEm->Routine_3 += Joint_move2(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x1000));
        }
        break;
    case 5:
        if (pEm->Life < 0)
        {
            pEm->Damage_cnt &= 0x7F;
            EF->Gun_area = 3;
            pEm->Be_flg &= ~(EM_BE_FALLING | SC_AT);
            pEm->Routine_2++;
            break;
        }
        SET_MOVE(pEm, 22, 0, 0);
        pEm->Routine_3++;
    case 4: case 6:
        pEm->Routine_3 += Joint_move2(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x1000));
        break;
    case 7:
        pEm->Damage_cnt &= 0x7F;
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
    SVECTOR L_spd;    // knockback speed rotated into the attacker's frame, added to Pos_x/Pos_z

    if (pEm->Damage_flg & DAMAGE_FLG_HIT_FRONT)
    {
        switch (pEm->Routine_3)
        {
        case 0:
            Snd_se_enem(7, pEm);
            Blood_move(pEm, &Wep_blood_tbl[EF->Wep_no], 1);
            pEm->Spd_x = 100;
            pEm->Spd_y = pEm->Spd_z = 0;
            Goto01(pEm, EF->pTarget->Cdir_y, 0x80);

            SET_MOVE(pEm, 8, 0, 3);
            EF->Attribute &= ~EM22_ATTR_MOVING;
            pEm->Routine_3 = 1;

        case 1:
            if (pEm->Spd_x > 0)
            {
                pEm->Spd_x -= 6;
            }
            Rot_vector(EF->pTarget->Cdir_y, (SVECTOR*)&pEm->Spd_x, &L_spd);
            pEm->Pos_x += L_spd.vx;
            pEm->Pos_z += L_spd.vz;
            pEm->Routine_3 += Joint_move2(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x400));
            break;
        case 2:
            if (pEm->Life >= 0)
            {
                Em22_damage_after_ck(pEm);
            }
            else
            {
                *(ULONG*)&pEm->Routine_0 = 3;
            }
        }
    }
    else
    {
        switch (pEm->Routine_3)
        {
        case 0:
            Snd_se_enem(7, pEm);
            Blood_move(pEm, &Wep_blood_tbl[EF->Wep_no], 0);
            pEm->Spd_x = 100;
            pEm->Spd_y = pEm->Spd_z = 0;
            Goto01(pEm, EF->pTarget->Cdir_y + 0x800, 0x80);

            SET_MOVE(pEm, 8, 0, 3);
            EF->Attribute &= ~EM22_ATTR_MOVING;
            pEm->Routine_3 = 1;

        case 1:
            if (pEm->Spd_x > 0)
            {
                pEm->Spd_x -= 6;
            }
            Rot_vector(EF->pTarget->Cdir_y, (SVECTOR*)&pEm->Spd_x, &L_spd);
            pEm->Pos_x += L_spd.vx;
            pEm->Pos_z += L_spd.vz;
            pEm->Routine_3 += Joint_move2(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x400));
            break;
        case 2:
            if (pEm->Life >= 0)
            {
                Em22_damage_after_ck(pEm);
            }
            else
            {
                *(ULONG*)&pEm->Routine_0 = 3;
            }
        }
    }
}

static VOID Em22_dm_leap(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    SVECTOR L_spd;    // unused: reserves a frame slot but is never read

    switch (pEm->Routine_3)
    {
    case 0:
        pEm->Damage_cnt |= 0x80;
        Snd_se_enem(7, pEm);
        Blood_move(pEm, &Wep_blood_tbl[EF->Wep_no], 0);
        SET_MOVE(pEm, 25, 0, 0);
        pEm->Spd_y = pEm->Spd_x = pEm->Spd_z = 0;
        EF->Attribute |= EM22_ATTR_MOVING;
        pEm->Pos_y += 0x546;
        pEm->Routine_3++;
    case 1:
        Joint_move2(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x1000));
        pEm->Move_cnt = 0;
        if (pEm->Pos_y < EF->Ground_y)
        {
            break;
        }
        EF->pSca_dat = 0;
        Em22_Atd_set_1(pEm);
        SET_MOVE(pEm, 25, 0, 0);
        pEm->Be_flg &= ~SC_AT;
        pEm->Routine_3++;
    case 2:
        pEm->Routine_3 += Joint_move2(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x400));
        break;
    case 3:
        if (pEm->Life < 0)
        {
            pEm->Damage_cnt &= 0x7F;
            EF->Gun_area = 3;
            pEm->Be_flg &= ~(EM_BE_FALLING | SC_AT);
            pEm->Routine_2++;
            break;
        }
        SET_MOVE(pEm, 22, 0, 0);
        pEm->Routine_3++;
    case 4:
        pEm->Routine_3 += Joint_move2(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x1000));
        break;
    case 5:
        pEm->Damage_cnt &= 0x7F;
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
    else if (EF->Attribute & EM22_ATTR_JUMP_FALL)    // die type 5 (Em22_die_leap)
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
    if (pEm->Routine_1 != 0xFF)
    {
        EF->Wep_no = pEm->Routine_1;
        pEm->Routine_1 = 0xFF;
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
    case 0:
        Snd_se_enem(8, pEm);
        Blood_move(pEm, &Wep_blood_tbl[EF->Wep_no], 0);
        pEm->Be_flg |= EM_BE_DYING;
        pEm->Routine_2++;
    case 1:
        pEm->Routine_2 += Mot_play2_sp(pEm, 0x1C, 0, JOINT_FWD);
        if (EF->Sca_ofs > -1000)
        {
            EF->Sca_ofs -= 50;
        }
        break;
    case 2:
        pEm->Routine_2++;
    case 3:
        if (Mot_play2(pEm, 0xB, 0xF, JOINT_FWD))
        {
            EF->Kage_Rno = 1;
            pEm->Routine_2++;
        }
        break;
    case 4:
    case 5:
        break;
    }
}

static VOID Em22_die_b(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case 0:
        Snd_se_enem(8, pEm);
        Blood_move(pEm, &Wep_blood_tbl[EF->Wep_no], 1);
        pEm->Be_flg |= EM_BE_DYING;
        pEm->Routine_2++;
    case 1:
        pEm->Routine_2 += Mot_play2_sp(pEm, 0x1D, 0xF, JOINT_FWD);
        if (EF->Sca_ofs < -100)
        {
            EF->Sca_ofs += 25;
        }
        break;
    case 2:
        EF->Kage_Rno = 1;
        pEm->Routine_2++;
    }
}

static VOID Em22_die_wall(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case 0:
        Em22_dm_fall(pEm, Kan, Seq);
        break;
    case 1:
        Snd_se_enem(8, pEm);
        pEm->Routine_2++;
        break;
    case 2:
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
    case 0:
        Em_init_super(pEm);
        Snd_se_enem(8, pEm);
        Blood_move(pEm, &Wep_blood_tbl[EF->Wep_no], 0);
        pEm->Move_no = 0;
        pEm->Routine_2++;
    case 1:
        pEm->Routine_2 += Mot_play2(pEm, 9, 0, JOINT_FWD);
        break;

    case 2:
        pEm->Routine_2++;
        break;
    case 3:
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
    case 0:
        Em22_dm_fall_v(pEm, Kan, Seq);
        break;
    case 1:
        Snd_se_enem(8, pEm);
        pEm->Routine_2++;
        break;
    case 2:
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
    case 0:
        Em22_dm_leap(pEm, Kan, Seq);
        break;
    case 1:
        Snd_se_enem(8, pEm);
        pEm->Routine_2++;
        break;
    case 2:
        if (Mot_play2(pEm, 0xB, 0xF, JOINT_FWD))
        {
            EF->Kage_Rno = 1;
            pEm->Routine_2++;
        }
    }
}

// defined down here to fix the data order: these tables follow Em22_mv07's local static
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
    { 0, 0, 12, 12, 6, ESP_TYPE(0, 0), 4096  }, // 14 //
    { 1, 0, 0,  24, 0, ESP_TYPE(6, 0), 8192  }, // 15 //
    { 6, 0, 0,  24, 5, ESP_TYPE(4, 0), 6144  }, // 16 //
    { 1, 0, 8,  12, 5, ESP_TYPE(6, 0), 8192  }, // 17 //
    { 1, 0, 8,  12, 0, ESP_TYPE(6, 0), 8192  }, // 18 //
    { 1, 0, 8,  12, 0, ESP_TYPE(6, 0), 8192  }  // 19 //
};
static CODE_PTR Em22_routine_0[8] =
{
    Em22_Init,      // 0 //
    Em22_Move,      // 1 //
    Em22_Damage,    // 2 //
    Em22_Die,       // 3 //
    Em22_Move,      // 4 //
    0,              // 5 //
    0,              // 6 //
    Em22_Dead       // 7 //
};
static CODE_PTR Em22_mv[24] =
{
    Em22_mv00,       // 0 //
    Em22_mv01,       // 1 //
    Em22_mv02,       // 2 //
    Em22_mv03,       // 3 //
    Em22_mv04,       // 4 //
    Em22_mv05,       // 5 //
    Em22_mv06,       // 6 //
    Em22_mv07,       // 7 //
    Em22_mv08,       // 8 //
    Em22_mv09,       // 9 //
    Em22_mv0a,       // 10 //
    Em22_mv0b,       // 11 //
    Em22_mv0c,       // 12 //
    Em22_mv0d,       // 13 //
    Em22_mv0e,       // 14 //
    Em22_mv0f,       // 15 //
    Em22_mv10,       // 16 //
    Em22_mv11,       // 17 //
    Em22_mv12,       // 18 //
    Em22_mv13,       // 19 //
    Em22_mv14,       // 20 //
    Em22_mv15,       // 21 //
    Em22_mv16,       // 22 //
    Em22_mv17    // 23 //
};
static CODE_PTR Em22_dm[8] =
{
    Em22_dm_no,        // 0 //
    Em22_dm_s,         // 1 //
    Em22_dm_fall,      // 2 //
    Em22_dm_lf,        // 3 //
    Em22_dm_lb,        // 4 //
    Em22_dm_fall_v,    // 5 //
    Em22_dm_flame,     // 6 //
    Em22_dm_leap      // 7 //
};
static CODE_PTR Em22_die[6] =
{
    Em22_die_f,        // 0 //
    Em22_die_b,        // 1 //
    Em22_die_wall,     // 2 //
    Em22_die_climb,    // 3 //
    Em22_die_wall_v,   // 4 //
    Em22_die_leap      // 5 //
};
static CODE_PTR Em22_pldm_tbl[] = { };    // no entries
static VOID Set_esp_w(ENEMY_WORK* pEm, ULONG Id, ULONG Type, ULONG Zoom, ULONG Cdir_y, ULONG Parts_no, SVECTOR* pSvec)
{
    register PARTS_W* pParts = pEm->pSin_parts_ptr;    // base of the parts array
    SVECTOR Svec;    // effect position: pSvec transformed by the part's matrix, then offset to world space

    ApplyMatrixSV(&pParts[Parts_no].Workm, pSvec, &Svec);
    Svec.vx += pParts[Parts_no].Workm.t[0];
    Svec.vy += pParts[Parts_no].Workm.t[1];
    Svec.vz += pParts[Parts_no].Workm.t[2];
    Esp_call(ESP_BIT(Id, Type, Zoom), Cdir_y, &GsIDMATRIX, &Svec);
}

static VOID Set_esp_s(ENEMY_WORK* pEm, ULONG Id, ULONG Type, ULONG Zoom, ULONG Cdir_y, ULONG Parts_no, SVECTOR* pSvec)
{
    register PARTS_W* pParts = pEm->pSin_parts_ptr;    // base of the parts array

    Esp_call(ESP_BIT(Id, Type, Zoom), Cdir_y, &pParts[Parts_no].Workm, pSvec);
}

static LONG Get_dir_pl(ENEMY_WORK* pEm)
{
    SHORT Dir;    // player's bearing from the enemy's heading, 0..0xFFF, made negative above 0x800

    Dir = (Direction_ck(pEm->Pos_x, pEm->Pos_z, G.Player.Pos_x, G.Player.Pos_z) - pEm->Cdir_y) & 0xFFF;
    if (Dir > 0x800)
    {
        Dir |= 0xF000;
    }
    return Dir;
}
