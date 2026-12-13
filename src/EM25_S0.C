/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\EM25_S0.C
 */

/*
    enemy 0x25: damage, death, scenario and helper routines. EM25.C #includes this file and
    both form one object; the routine table in EM25.C points at static functions here and
    these call static functions of EM25.C. Without the EM25_C gate the block below supplies
    the headers EM25.C would provide.
*/
#ifndef EM25_C  // standalone build
#include "EM25.H"
#include "EM_SUB.H"
#include "JOINT.H"
#include "MD_SUB.H"
#include "PLAYER.H"
#include "SCA.H"
#include <LIBGPU.H>
#include <LIBGS.H>
#include "EM\EM_BE.H"
#include "FLAG\FLAG_ANIM.H"
#include "FLAG\FLAG_STATUS.H"
#include "FLAG\FLAG_SYSTEM.H"
#include "PL\PL_BE.H"
#endif
#include "PL\PL_ID.H"

// damage handlers, indexed by Routine_1 - 1
static CODE_PTR Em25_dm[19] =
{
    &Em25_dm_nml,   // 0 //
    &Em25_dm_nml,   // 1 //
    &Em25_dm_nml,   // 2 //
    &Em25_dm_combo, // 3 //
    &Em25_dm_ftl,   // 4 //
    &Em25_dm_ftl,   // 5 //
    &Em25_dm_ftl,   // 6 //
    &Em25_dm_ftl,   // 7 //
    &Em25_dm_gnml,  // 8 //
    &Em25_dm_fire,  // 9 //
    &Em25_dm_H2SO4, // 10 //
    &Em25_dm_nml,   // 11 //
    &Em25_dm_nml,   // 12 //
    &Em25_dm_spark, // 13 //
    &Em25_dm_combo, // 14 //
    &Em25_dm_fire2, // 15 //
    &Em25_dm_ftl,   // 16 //
    &Em25_dm_combo, // 17 //
    &Em25_dm_nml    // 18 //
};
// light damage by Place
static CODE_PTR dmg_nml_tbl[4] =
{
    &Em25_dm_nml00, // 0 //
    &Em25_dm_nml10, // 1 //
    &Em25_dm_nml20, // 2 //
    &Em25_dm_nml20  // 3 //
};
// Routine_1 chosen at random after a light stagger
static UCHAR next_rtn_tbl[8] =
{
    EM25_R1_WALK_FAST,    // 0 //
    EM25_R1_LEAP,         // 1 //
    EM25_R1_WALK_FAST,    // 2 //
    EM25_R1_LEAP,         // 3 //
    EM25_R1_WALK_FAST,    // 4 //
    EM25_R1_TURN_FAST,    // 5 //
    EM25_R1_WALK_FAST,    // 6 //
    EM25_R1_TURN_FAST     // 7 //
};
// heavy damage by Place
static CODE_PTR dmg_ftl_tbl[4] =
{
    &Em25_dm_ftl00, // 0 //
    &Em25_dm_ftl10, // 1 //
    &Em25_dm_ftl20, // 2 //
    &Em25_dm_ftl20  // 3 //
};
// ceiling fall by Routine_2
static CODE_PTR dm_ftl11_tbl[3] = { &Em25_dm_ftl110, &Em25_dm_ftl111, &Em25_dm_ftl112 };
// wall fall by Routine_2
static CODE_PTR dm_ftl21_tbl[3] = { &Em25_dm_ftl210, &Em25_dm_ftl211, &Em25_dm_ftl112 };
// random part numbers for Em25_dm_combo's blood
static UCHAR hitmark_tbl00[4] =
{
    0x0,    // 0 //
    0x1,    // 1 //
    0x2,    // 2 //
    0x13    // 3 //
};
// death handlers, indexed by Routine_1 - 1
static CODE_PTR em25_die_tbl[19] =
{
    &Em25_Die_nml,      // 0 //
    &Em25_Die_nml,      // 1 //
    &Em25_Die_nml,      // 2 //
    &Em25_Die_nml,      // 3 //
    &Em25_Die_ftl,      // 4 //
    &Em25_Die_ftl,      // 5 //
    &Em25_Die_ftl,      // 6 //
    &Em25_Die_ftl,      // 7 //
    &Em25_Die_gnml,     // 8 //
    &Em25_Die_fire,     // 9 //
    &Em25_Die_H2SO4,    // 10 //
    &Em25_Die_nml,      // 11 //
    &Em25_Die_nml,      // 12 //
    &Em25_Die_spark,    // 13 //
    &Em25_Die_nml,      // 14 //
    &Em25_Die_fire,     // 15 //
    &Em25_Die_ftl,      // 16 //
    &Em25_Die_nml,      // 17 //
    &Em25_Die_nml       // 18 //
};
// death by Place
static CODE_PTR die_nml_tbl[4] =
{
    &Em25_Die_nml00,    // 0 //
    &Em25_Die_nml10,    // 1 //
    &Em25_Die_nml20,    // 2 //
    &Em25_Die_nml20     // 3 //
};
// ceiling death by Routine_2
static CODE_PTR die_nml10_tbl[3] = { &Em25_Die_nml100, &Em25_Die_nml101, &Em25_Die_nml102 };
// X/Z offsets of the landing splashes
static SVECTOR shibuki_tbl[8] =
{
    { 0, 0, 0, 0 },         // 0 //
    { 250, 0, 500, 0 },     // 1 //
    { 250, 0, -500, 0 },    // 2 //
    { 500, 0, 1000, 0 },    // 3 //
    { 500, 0, -1000, 0 },   // 4 //
    { 750, 0, 500, 0 },     // 5 //
    { 750, 0, -500, 0 },    // 6 //
    { 1000, 0, 0, 0 }       // 7 //
};
// wall death by Routine_2
static CODE_PTR die_nml20_tbl[3] = { &Em25_Die_nml200, &Em25_Die_nml201, &Em25_Die_nml102 };
// heavy death by Place
static CODE_PTR die_ftl_tbl[4] =
{
    &Em25_Die_ftl00,    // 0 //
    &Em25_Die_ftl10,    // 1 //
    &Em25_Die_ftl20,    // 2 //
    &Em25_Die_ftl20     // 3 //
};
// heavy wall death by Routine_2
static CODE_PTR die_ftl20_tbl[3] = { &Em25_Die_ftl200, &Em25_Die_nml201, &Em25_Die_nml102 };
// bobbing offsets of a floating body
static UCHAR float_fy[8] =
{
    0x0,    // 0 //
    0x8,    // 1 //
    0x10,   // 2 //
    0x20,   // 3 //
    0x20,   // 4 //
    0x10,   // 5 //
    0x8,    // 6 //
    0x0     // 7 //
};
// Set_blood effects: { Id, Type, Dir, Zoom }
static BLOOD_DIR_TBL blood_id_tbl[11] =
{
    { 0,                    ESP_TYPE(1, 3), 0,        8192  }, // 0 //
    { 0,                    ESP_TYPE(1, 3), 0,        10240 }, // 1 //
    { 9,                    ESP_TYPE(2, 1), ANGLE_45, 2048  }, // 2 //
    { 0,                    ESP_TYPE(1, 1), 0,        ONE   }, // 3 //
    { BLOOD_ID_ON_PART | 5, ESP_TYPE(3, 0), 0,        5120  }, // 4 //
    { BLOOD_ID_ON_PART | 5, ESP_TYPE(4, 0), 0,        ONE   }, // 5 //
    { BLOOD_ID_ON_PART | 4, ESP_TYPE(7, 1), 0,        3072  }, // 6 //
    { BLOOD_ID_ON_PART | 4, ESP_TYPE(7, 1), 0,        5120  }, // 7 //
    { 26,                   ESP_TYPE(0, 0), 0,        6144  }, // 8 //
    { BLOOD_ID_ON_PART | 6, ESP_TYPE(0, 0), 0,        ONE   }, // 9 //
    { BLOOD_ID_ON_PART | 4, ESP_TYPE(4, 1), 0,        ONE   }  // 10 //
};
// footstep sound numbers, indexed by Foot_se (cycles 0-2)
static UCHAR foot_se_tbl[4] =
{
    0x0,    // 0 //
    0x8,    // 1 //
    0x9,    // 2 //
    0x8     // 3 //
};
// part numbers for the spark effect
static UCHAR biripos_tbl[8] =
{
    0x0,    // 0 //
    0x3,    // 1 //
    0x6,    // 2 //
    0x9,    // 3 //
    0xB,    // 4 //
    0x0,    // 5 //
    0x10,   // 6 //
    0x13    // 7 //
};

static VOID Em25_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!pEm->Routine_2)
    {
        EF->Dmg_type = pEm->Routine_1;
    }

    if (!pEm->Water)
    {
        pEm->Water = Water_ck(pEm->Pos_x, pEm->Pos_z);
    }

    Em25_dm[pEm->Routine_1 - 1](pEm, Kan, Seq);
}

static VOID Em25_dm_nml(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    dmg_nml_tbl[EF->Place](pEm, Kan, Seq);
}

static VOID Em25_dm_nml00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    ULONG next;  // new Routine_0..3 word

    switch (pEm->Routine_2)
    {
        case RNO_INIT:
            pEm->Routine_2 = EM25_DM_PLAY;
            SetMove(pEm, 1, 0, 3);
            if (EF->Dmg_type != ITEM_01)
            {
                Set_blood(pEm, 0, 0);
            }

        case EM25_DM_PLAY:
            pEm->Routine_2 += JointMove(pEm, Kan, Seq, JOINT_FWD, 0x400);
            break;

        case EM25_DM_END:
            if (pEm->Routine_1 == ITEM_01 || !(UCHAR)(pEm->Damage_no / 3))
            {
                next = SetActorState(EM_R0_MOVE, EM25_R1_LEAP, RNO_INIT);
            }
            else
            {
                next = (next_rtn_tbl[Rnd() & 7] << 8) + EM_R0_MOVE;
            }
            *(ULONG*)&pEm->Routine_0 = next;
    }
}

static VOID Em25_dm_nml10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register EM25_FREE* pFp;

    pFp = EF;
    if (pFp->Cont_flg)
    {
        *(ULONG*)&pEm->Routine_0 = (pFp->Rno3_bak << 24) + ((pFp->Rno2_bak << 16) + (pFp->Rno1_bak << 8) + EM_R0_MOVE);
        if (pFp->Dmg_type != ITEM_01)
        {
            Set_blood(pEm, 0, 0);
        }

        Em25_Move(pEm, Kan, Seq);
    }
    else
    {
        Em25_dm_nml00(pEm, Kan, Seq);
    }
}

static VOID Em25_dm_nml20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register EM25_FREE* pFp;

    pFp = EF;
    if (pFp->Dmg_type != ITEM_01)
    {
        Set_blood(pEm, 1, 0);
    }

    if (pFp->Cont_flg)
    {
        *(ULONG*)&pEm->Routine_0 = (pFp->Rno3_bak << 24) + ((pFp->Rno2_bak << 16) + (pFp->Rno1_bak << 8) + EM_R0_MOVE);
        Em25_Move(pEm, Kan, Seq);
    }
    else
    {
        pFp->Em_next = 1;
        *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM25_WALL_CLIMB, RNO_INIT);
    }
}

static VOID Em25_dm_ftl(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    dmg_ftl_tbl[EF->Place](pEm, Kan, Seq);
}

static VOID Em25_dm_ftl00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
        case RNO_INIT:
            pEm->Routine_2 = EM25_DM_PLAY;
            SetMove(pEm, 1, 0, 3);

            Foot_break_set(pEm);

        case EM25_DM_PLAY:
            pEm->Routine_2 += JointMove(pEm, Kan, Seq, JOINT_FWD, 0x400);
            break;

        case EM25_DM_END:
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM25_R1_LEAP, RNO_INIT);
    }
}

static VOID Em25_dm_ftl10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (EF->Cont_flg)
    {
        Foot_break_set(pEm);
        *(ULONG*)&pEm->Routine_0 = (EF->Rno3_bak << 24) + ((EF->Rno2_bak << 16) + (EF->Rno1_bak << 8) + EM_R0_MOVE);
        Em25_Move(pEm, Kan, Seq);
    }
    else if (!(pEm->Type & TYPE_25_NO_FALL))
    {
        dm_ftl11_tbl[pEm->Routine_2](pEm, Kan, Seq);
    }
    else
    {
        Em25_dm_ftl12(pEm, Kan, Seq);
    }
}

static VOID Em25_dm_ftl110(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    pEm->Routine_2 = EM25_FALL_AIR;

    pEm->Spd_x = 0;
    pEm->Spd_y = 40;
    pEm->Spd_z = 0;

    pEm->Timer0 = ANGLE_180;
    SetMove(pEm, 1, 0, 3);
    EF->Jump_flg = 1;
    EF->Flip = 0;

    pEm->Be_flg &= ~EM_BE_HIT_PART_MASK;
    pEm->Damage_cnt |= DAMAGE_CNT_HOLD;

    Foot_break_set(pEm);

    Em25_Set_child(pEm, EM_TYPE_LOW_PRIO_FLG | TYPE_26_FALL, (Rnd() & 1) + 1);
}

static VOID Em25_dm_ftl111(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Add_speedXYZ(pEm, 0, pEm->Timer0);
    pEm->Spd_y += 40;

    if (pEm->Timer0)
    {
        pEm->Cdir_z += ANGLE_45;
        pEm->Timer0 -= ANGLE_45;
    }
    if (pEm->Pos_y >= pEm->Ground)
    {
        pEm->Pos_y = pEm->Ground;
        pEm->Be_flg &= ~EM_BE_HIT_PART2;
        pEm->Be_flg |= (EM_BE_HIT_PART0 | EM_BE_HIT_PART1);
        if (!pEm->Timer0)
        {
            pEm->Routine_2 = EM25_FALL_LAND;
            SetMove(pEm, 9, 0, 3);
        }
        Snd_se_enem(((SCHAR)EF->Hitline < 0) ? 6 : 5, pEm);
    }

    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x400);
}

static VOID Em25_dm_ftl112(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x400))
    {
        EF->Jump_flg = 0;
        EF->Place = 0;
        pEm->Be_flg |= (EM_BE_HIT_PART0 | EM_BE_HIT_PART1);
        pEm->Damage_cnt &= ~DAMAGE_CNT_HOLD;
        *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM25_R1_IDLE, RNO_INIT);
    }
}

static VOID Em25_dm_ftl12(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!pEm->Routine_2)
    {
        Em25_Set_child(pEm, EM_TYPE_LOW_PRIO_FLG | TYPE_26_FALL, (Rnd() & 1) + 1);
    }
    Em25_dm_ftl00(pEm, Kan, Seq);
}

static VOID Em25_dm_ftl20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (EF->Cont_flg)
    {
        Foot_break_set(pEm);
        *(ULONG*)&pEm->Routine_0 = (EF->Rno3_bak << 24) + ((EF->Rno2_bak << 16) + (EF->Rno1_bak << 8) + EM_R0_MOVE);
        Em25_Move(pEm, Kan, Seq);
    }
    else if (!(pEm->Type & TYPE_25_NO_FALL))
    {
        dm_ftl21_tbl[pEm->Routine_2](pEm, Kan, Seq);
    }
    else
    {
        Foot_break_set(pEm);

        Em25_Set_child(pEm, EM_TYPE_LOW_PRIO_FLG | TYPE_26_FALL, (Rnd() & 1) + 1);

        EF->Em_next = 1;
        *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM25_WALL_CLIMB, RNO_INIT);
    }
}

static VOID Em25_dm_ftl210(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Em25_dm_ftl110(pEm, Kan, Seq);

    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x400);

    pEm->Spd_x = 480;
    pEm->Spd_y = 0;
    pEm->Spd_z = 0;

    if (EF->Wall_pos & 1)
    {
        pEm->Timer0 = 0;
        pEm->Timer1 = (EF->Wall_pos << 10) - pEm->Cdir_y;
    }
    else
    {
        pEm->Timer0 = -pEm->Cdir_x;
        pEm->Timer1 = 0;
    }

    pEm->Be_flg &= ~EM_BE_HIT_PART_MASK;
}

static VOID Em25_dm_ftl211(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Em25_add_speed(pEm, pEm->Timer0, pEm->Timer1, 0);
    pEm->Spd_x += 40;

    if (pEm->Pos_y + 400 >= pEm->Ground)
    {
        pEm->Cdir_x = 0;
        pEm->Cdir_z = 0;
        pEm->Cdir_y = -(EF->Sc_dir + (EF->Wall_pos << 10) * (EF->Wall_pos & 1));

        pEm->Pos_y = pEm->Ground;
        pEm->Be_flg &= ~EM_BE_HIT_PART2;
        pEm->Be_flg |= (EM_BE_HIT_PART0 | EM_BE_HIT_PART1);
        pEm->Routine_2 = EM25_FALL_LAND;
        SetMove(pEm, 9, 0, 3);
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x400);

        pEm->Atd[0] = Em25_hit_tbl[0];
        EF->Kage_routine = 0;
        Snd_se_enem(((SCHAR)EF->Hitline < 0) ? 6 : 5, pEm);
    }
}

static VOID Em25_dm_combo(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register ULONG no;  // random leg number 0..7

    if (!pEm->Routine_2)
    {
        Set_blood(pEm, hitmark_tbl00[Rnd() & 3], 3);
        no = Rnd() & 7;
        if (!((EF->Foot_flg >> no) & 1))
        {
            Set_blood(pEm, no * 2 + 3, 3);
        }

        if (pEm->D_life_u < 0 || pEm->D_life_c < 0 || pEm->D_life_d < 0)
        {
            Foot_break_set(pEm);
            pEm->D_life_u = 6;
            pEm->D_life_c = 6;
            pEm->D_life_d = 6;
        }
    }

    Em25_dm_nml(pEm, Kan, Seq);
}

static VOID Em25_dm_gnml(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;  // part picked for the blood
    register ULONG i;
    register ULONG d0;         // random part index 3..18

    pEm->Routine_1 = ITEM_07;
    Em25_dm_ftl(pEm, Kan, Seq);

    for (i = 0; i < 2 - pEm->Damage_no / 3; i++)
    {
        d0 = (Rnd() & 0xF) + 3;
        pP_ptr = &pEm->pSin_parts_ptr[d0];
        if ((pP_ptr->Be_flg & (PARTS_BE_PRESENT | PARTS_BE_BIT1 | PARTS_BE_BOMB | PARTS_BE_KEEP_WORKM)) == PARTS_BE_PRESENT)
        {
            Set_blood(pEm, d0, 5);
        }
    }
}

static VOID Em25_dm_fire(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;  // part picked for the blood
    register ULONG i;
    register ULONG d0;         // random part index 3..18

    for (i = 0; i < 5; i++)
    {
        d0 = (Rnd() & 0xF) + 3;
        pP_ptr = &pEm->pSin_parts_ptr[d0];
        if ((pP_ptr->Be_flg & (PARTS_BE_PRESENT | PARTS_BE_BIT1 | PARTS_BE_BOMB | PARTS_BE_KEEP_WORKM)) == PARTS_BE_PRESENT)
        {
            Set_blood(pEm, d0, 5);
        }
    }

    pEm->Routine_1 = ITEM_02;
    Em25_dm_nml(pEm, Kan, Seq);
}

static VOID Em25_dm_H2SO4(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;  // outer part of the leg
    register ULONG base;       // first part of the leg (no * 2 + 3)
    register ULONG no;         // random leg number 0..7

    no = Rnd() & 7;
    base = no * 2 + 3;
    if (EF->Foot_cnt >= 3 && !((EF->Foot_flg >> no) & 1))
    {
        EF->Foot_flg |= 1 << no;
        EF->Foot_cnt--;

        pP_ptr = &pEm->pSin_parts_ptr[base] + 1;
        pP_ptr->Be_flg |= PARTS_BE_BIT1 | PARTS_BE_DOWN | PARTS_BE_KEEP_WORKM | PARTS_BE_OWN_LIGHT;
        pP_ptr->Poly_rgb = 0x101F3F;
        pP_ptr->Old_x = pEm->Cdir_y + ANGLE_180;
        pP_ptr->Timer3 = 0;
        pP_ptr->Old_z = 100;
        pP_ptr->Old_y = 0;
        pP_ptr->Timer1 = 30;
        pP_ptr->Old_x2 = 0;
        pP_ptr->Old_y2 = pEm->Cdir_y;
        pP_ptr->Old_z2 = ANGLE_90;
    }
    Set_blood(pEm, base, 7);
    pP_ptr = &pEm->pSin_parts_ptr[base];
    pP_ptr->Poly_rgb = 0x102F4F;

    pEm->Routine_1 = ITEM_02;
    Em25_dm_nml(pEm, Kan, Seq);
}

static VOID Em25_dm_spark(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    EF->Spark_cnt = 20;
    Set_blood(pEm, 0, 10);
    pEm->Routine_1 = ITEM_07;
    Em25_dm_ftl(pEm, Kan, Seq);
}

static VOID Em25_dm_fire2(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;  // part picked for the blood
    register EM25_FREE* pFp;
    register ULONG i;
    register ULONG d0;         // random part index 3..18

    pFp = EF;
    if (!pFp->No_fire)
    {
        for (i = 0; i < 5; i++)
        {
            d0 = (Rnd() & 0xF) + 3;
            pP_ptr = &pEm->pSin_parts_ptr[d0];
            if ((pP_ptr->Be_flg & (PARTS_BE_PRESENT | PARTS_BE_BIT1 | PARTS_BE_BOMB | PARTS_BE_KEEP_WORKM)) == PARTS_BE_PRESENT)
            {
                Set_blood(pEm, d0, 5);
            }
        }
        pFp->No_fire = 30;
    }

    *(ULONG*)&pEm->Routine_0 = (pFp->Rno3_bak << 24) + ((pFp->Rno2_bak << 16) + (pFp->Rno1_bak << 8) + EM_R0_MOVE);
    Em25_Move(pEm, Kan, Seq);
}

static VOID Em25_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!pEm->Routine_2)
    {
        EF->Dmg_type = pEm->Routine_1;
    }

    if (!pEm->Water)
    {
        pEm->Water = Water_ck(pEm->Pos_x, pEm->Pos_z);
    }

    em25_die_tbl[pEm->Routine_1 - 1](pEm, Kan, Seq);

    Em25_float_move(pEm);

    Em_dead_flg_on(pEm);
}

static VOID Em25_Die_nml(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!EF->Die_weak)
    {
        die_nml_tbl[EF->Place](pEm, Kan, Seq);
    }
    else
    {
        Em25_Die_nml30(pEm, Kan, Seq);
    }
}

static VOID Em25_Die_nml00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register EM25_FREE* pFp;

    pFp = EF;

    if (!pEm->Routine_2)
    {
        pEm->Routine_2 = EM25_DIE_PLAY;

        SetMove(pEm, 12, 0, 7);
        if (pFp->Dmg_type != ITEM_01)
        {
            Set_blood(pEm, 0, 0);
        }

        pEm->Be_flg |= (EM_BE_DYING | EM_BE_OBJ_INTERACT);
    }

    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
    if (MoveFlag(pEm, EM25_SEQ_DIE_END))
    {
        pEm->Be_flg &= ~EM_BE_HIT_PART_MASK;
        if (pEm->Water)
        {
            switch (EF->Dmg_type)
            {
                case ITEM_09:
                case ITEM_10:
                case ITEM_16:
                    Set_blood(pEm, 0, 7);
            }
            *(SCHAR*)&EF->Hitline = -1;
            if (!EF->Water_rno)
            {
                EF->Water_rno = 3;
                EF->Water_flt = 1;
            }
        }
        *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_DEAD, EM25_DEAD_TWITCH, RNO_INIT);
        if (!pFp->No_redie)
        {
            pEm->Life = 1;
            pFp->Die_weak = 1;
        }
    }
}

static VOID Em25_Die_nml10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    die_nml10_tbl[pEm->Routine_2](pEm, Kan, Seq);
}

static VOID Em25_Die_nml100(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    pEm->Routine_2 = EM25_FALL_AIR;
    pEm->Spd_x = 0;
    pEm->Spd_y = 40;
    pEm->Spd_z = 0;
    pEm->Cdir_z = 0;

    pEm->Pos_y += 800;
    SetMove(pEm, 12, 9, 0);

    if (EF->Dmg_type != ITEM_01)
    {
        Set_blood(pEm, 0, 0);
    }
}

static VOID Em25_Die_nml101(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
    Add_speedXYZ(pEm, 0, 0);
    pEm->Spd_y += 40;

    if (Ck_land(pEm, 0, 0, 0))
    {
        pEm->Routine_2 = EM25_FALL_LAND;
        pEm->Be_flg &= ~(EM_BE_HIT_PART1 | EM_BE_HIT_PART2);
        pEm->Be_flg |= EM_BE_HIT_PART0;
        EF->Place = 0;
        pEm->Be_flg |= (EM_BE_DYING | EM_BE_OBJ_INTERACT);
        Snd_se_enem(((SCHAR)EF->Hitline < 0) ? 6 : 5, pEm);
        Em25_Die_nml1010(pEm);

        if ((SCHAR)EF->Hitline < 0)
        {
            switch (EF->Dmg_type)
            {
                case ITEM_09: case ITEM_10: case ITEM_16:
                    Set_blood(pEm, 0, 7);
                    break;
            }
        }
    }
}

static VOID Em25_Die_nml1010(ENEMY_WORK* pEm)
{
    register PARTS_W* pP_ptr;  // part 0, centre of all splashes
    SVECTOR Sv;                // splash position at the water
    register ULONG i;          // splash index

    if (EF->Cont_flg)
    {
        G.Room_enemy_flg &= ~ROOM_EF_05;
    }

    if ((SCHAR)EF->Hitline <= 0)
    {
        pP_ptr = pEm->pSin_parts_ptr;
        for (i = 0; i < 8; i++)
        {
            Sv.vx = shibuki_tbl[i].vx + pP_ptr->Workm.t[0];
            Sv.vy = pEm->Water;
            Sv.vz = shibuki_tbl[i].vz + pP_ptr->Workm.t[2];
            EspCall(0x1A, 0, 0, 0x2000, pEm->Cdir_y, &GsIDMATRIX, &Sv);
        }

        EF->Water_rno = 1;
        EF->Water_flt = 1;
    }
}

static VOID Em25_Die_nml102(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x400);
    if (MoveFlag(pEm, EM25_SEQ_DIE_END))
    {
        *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_DEAD, EM25_DEAD_TWITCH, RNO_INIT);
        pEm->Be_flg &= ~EM_BE_HIT_PART_MASK;
        if (!EF->No_redie)
        {
            pEm->Life = 1;
            EF->Die_weak = 1;
        }
    }
}

static VOID Em25_Die_nml20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    die_nml20_tbl[pEm->Routine_2](pEm, Kan, Seq);
}

static VOID Em25_Die_nml200(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    pEm->Routine_2 = EM25_FALL_AIR;

    pEm->Timer0 = ANGLE_180;
    SetMove(pEm, 1, 9, 0);
    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x400);

    EF->Jump_flg = 1;
    EF->Flip = 0;

    pEm->Spd_x = 480;
    pEm->Spd_y = 0;
    pEm->Spd_z = 0;

    if (EF->Wall_pos & 1)
    {
        pEm->Timer0 = 0;
        pEm->Timer1 = (EF->Wall_pos << 10) - pEm->Cdir_y;
    }
    else
    {
        pEm->Timer0 = -pEm->Cdir_x;
        pEm->Timer1 = 0;
    }

    if (EF->Dmg_type != ITEM_01)
    {
        Set_blood(pEm, 0, 0);
    }
}

static VOID Em25_Die_nml201(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Em25_add_speed(pEm, pEm->Timer0, pEm->Timer1, 0);
    pEm->Spd_x += 40;

    if (Ck_land(pEm, 400, 0, 0))
    {
        pEm->Cdir_x = 0;
        pEm->Cdir_z = 0;
        pEm->Cdir_y = -(EF->Sc_dir + (EF->Wall_pos << 10) * (EF->Wall_pos & 1));

        pEm->Routine_2 = EM25_FALL_LAND;

        EF->Place = 0;
        pEm->Be_flg |= (EM_BE_DYING | EM_BE_OBJ_INTERACT);
        SetMove(pEm, 12, 9, 0);
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);

        pEm->Atd[0] = Em25_hit_tbl[0];
        EF->Kage_routine = 0;
        Snd_se_enem(((SCHAR)EF->Hitline < 0) ? 6 : 5, pEm);
        Em25_Die_nml1010(pEm);
        if ((SCHAR)EF->Hitline < 0)
        {
            switch (EF->Dmg_type)
            {
                case ITEM_09: case ITEM_10: case ITEM_16:
                    Set_blood(pEm, 0, 7);
                    break;
            }
        }
    }
}

static VOID Em25_Die_nml30(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    SetMove(pEm, 13, 0, 7);
    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);

    Em25_Set_child(pEm, EM_TYPE_LOW_PRIO_FLG | TYPE_26_WALK, (Rnd() & 3) + 1);

    Set_blood(pEm, 0, 0);

    *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_DEAD, EM25_DEAD_TWITCH, RNO_INIT);
    pEm->Be_flg |= (EM_BE_DYING | EM_BE_OBJ_INTERACT);

    if ((SCHAR)EF->Hitline < 0)
    {
        pEm->Pos_y = pEm->Water + 70;
    }
}

static VOID Em25_Die_ftl(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!EF->Die_weak)
    {
        die_ftl_tbl[EF->Place](pEm, Kan, Seq);
    }
    else
    {
        Em25_Die_ftl30(pEm, Kan, Seq);
    }
}

static VOID Em25_Die_ftl00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!pEm->Routine_2)
    {
        pEm->Routine_2 = EM25_DIE_PLAY;
        EF->Hitline = 1;
        pEm->Be_flg |= EM_BE_DYING;
        SetMove(pEm, 12, 0, 7);
        Set_blood(pEm, 19, 1);
        Die_break_set(pEm);

        Em25_Set_child(pEm, EM_TYPE_LOW_PRIO_FLG | TYPE_26_WALK, (Rnd() & 3) + 6);
    }

    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
    if (MoveFlag(pEm, EM25_SEQ_FTL_END))
    {
        if (pEm->Water)
        {
            switch (EF->Dmg_type)
            {
                case ITEM_09:
                case ITEM_10:
                case ITEM_16:
                    Set_blood(pEm, 0, 7);
            }
            *(SCHAR*)&EF->Hitline = -1;
            if (!EF->Water_rno)
            {
                EF->Water_rno = 3;
                EF->Water_flt = 1;
            }
        }
        *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_DEAD, EM25_DEAD_TWITCH, RNO_INIT);
    }
}

static VOID Em25_Die_ftl10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!pEm->Routine_2)
    {
        Set_blood(pEm, 19, 1);
        Die_break_set(pEm);

        Em25_Set_child(pEm, EM_TYPE_LOW_PRIO_FLG | TYPE_26_FALL, (Rnd() & 3) + 6);
    }

    Em25_Die_nml10(pEm, Kan, Seq);
}

static VOID Em25_Die_ftl20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    die_ftl20_tbl[pEm->Routine_2](pEm, Kan, Seq);
}

static VOID Em25_Die_ftl200(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    pEm->Routine_2 = EM25_FALL_AIR;

    pEm->Timer0 = ANGLE_180;
    SetMove(pEm, 1, 9, 0);
    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x400);

    EF->Jump_flg = 1;
    EF->Flip = 0;

    pEm->Spd_x = 480;
    pEm->Spd_y = 0;
    pEm->Spd_z = 0;

    if (EF->Wall_pos & 1)
    {
        pEm->Timer0 = 0;
        pEm->Timer1 = (EF->Wall_pos << 10) - pEm->Cdir_y;
    }
    else
    {
        pEm->Timer0 = -pEm->Cdir_x;
        pEm->Timer1 = 0;
    }

    Die_break_set(pEm);
    Set_blood(pEm, 19, 1);

    Em25_Set_child(pEm, EM_TYPE_LOW_PRIO_FLG | TYPE_26_FALL, (Rnd() & 3) + 6);
}

static VOID Em25_Die_ftl30(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    SetMove(pEm, 13, 0, 7);
    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);

    Em25_Set_child(pEm, EM_TYPE_LOW_PRIO_FLG | TYPE_26_WALK, (Rnd() & 3) + 6);

    Set_blood(pEm, 19, 1);
    Die_break_set(pEm);

    pEm->Be_flg |= (EM_BE_DYING | EM_BE_OBJ_INTERACT);
    *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_DEAD, EM25_DEAD_TWITCH, RNO_INIT);

    if ((SCHAR)EF->Hitline < 0)
    {
        pEm->Pos_y = pEm->Water + 70;
    }
}

static VOID Die_break_set(ENEMY_WORK* pEm)
{
    register ULONG i;
    register PARTS_W* pP_ptr;  // part 19

    pEm->Neck_flg |= NECK_FLG_DISABLE;

    pP_ptr = &pEm->pSin_parts_ptr[19];
    pP_ptr->Be_flg |= PARTS_BE_BIT1 | PARTS_BE_BOMB | PARTS_BE_KEEP_WORKM;
    PartsBomb(pP_ptr)->V0_x = pEm->Cdir_y + ANGLE_180;
    PartsBomb(pP_ptr)->Cnt0 = 0;
    PartsBomb(pP_ptr)->V0_z = 0;
    PartsBomb(pP_ptr)->V0_y = -240;
    PartsBomb(pP_ptr)->G = 15;
    PartsBomb(pP_ptr)->Gxz = 0;
    pP_ptr->Poly_rgb = 0x2F2F2F;

    Set_blood(pEm, 19, 1);
    for (i = 0; i < 4; i++)
    {
        Set_blood(pEm, 19, 2);
    }
}

static VOID Em25_Die_gnml(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;  // part picked for the blood
    register ULONG i;
    register ULONG d0;         // random part index 3..18
    register ULONG d1;         // blood effect type (5 in water, else 4)

    if (!pEm->Routine_2 && !EF->Die_weak)
    {
        d1 = pEm->Water ? 5 : 4;
        Set_blood(pEm, 0, d1);
        for (i = 0; i < 3; i++)
        {
            d0 = (Rnd() & 0xF) + 3;
            pP_ptr = &pEm->pSin_parts_ptr[d0];
            if ((pP_ptr->Be_flg & (PARTS_BE_PRESENT | PARTS_BE_BIT1 | PARTS_BE_BOMB | PARTS_BE_KEEP_WORKM)) == PARTS_BE_PRESENT)
            {
                Set_blood(pEm, d0, d1);
                Set_blood(pEm, d0, 5);
            }
        }
    }

    Em25_Die_ftl(pEm, Kan, Seq);
}

static VOID Em25_Die_fire(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;  // part picked for the blood
    register ULONG i;
    register ULONG d0;         // random part index 3..18
    register ULONG d1;         // blood effect type (5 in water, else 4)

    if (!pEm->Routine_2 && !EF->Die_weak)
    {
        d1 = pEm->Water ? 5 : 4;
        Set_blood(pEm, 0, d1);
        for (i = 0; i < 4; i++)
        {
            d0 = (Rnd() & 0xF) + 3;
            pP_ptr = &pEm->pSin_parts_ptr[d0];
            if ((pP_ptr->Be_flg & (PARTS_BE_PRESENT | PARTS_BE_BIT1 | PARTS_BE_BOMB | PARTS_BE_KEEP_WORKM)) == PARTS_BE_PRESENT)
            {
                Set_blood(pEm, d0, d1);
                Set_blood(pEm, d0, 5);
            }
        }

        Chg_modelcol(pEm, 0x202F2F);
    }

    Em25_Die_nml(pEm, Kan, Seq);
}

static VOID Em25_Die_H2SO4(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;  // part 19

    if (!pEm->Routine_2 && !EF->Die_weak)
    {
        pP_ptr = &pEm->pSin_parts_ptr[19];
        pP_ptr->Be_flg |= PARTS_BE_RYU;
        PartsRyu(pP_ptr)->Gt3_y = 0;
        PartsRyu(pP_ptr)->Gt4_y = 0;
        PartsRyu(pP_ptr)->R_timer = 90;
        PartsRyu(pP_ptr)->Gt3_gy = 100;
        PartsRyu(pP_ptr)->Gt4_gy = 100;

        Chg_modelcol(pEm, 0x101F3F);

        Set_blood(pEm, 19, 7);
        Set_blood(pEm, 0, 6);
        Set_blood(pEm, 1, 6);

        EF->No_redie = 1;
    }

    Em25_Die_nml(pEm, Kan, Seq);
}

static VOID Em25_Die_spark(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!EF->Die_weak)
    {
        Chg_modelcol(pEm, 0x3F3F3F);
        EF->Spark_cnt = 30;
        Set_blood(pEm, 19, 10);
        Set_blood(pEm, 0, 10);
    }

    pEm->Routine_1 = ITEM_02;
    Em25_Die_nml(pEm, Kan, Seq);
}

static VOID Em25_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
}

static VOID Em25_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!pEm->Routine_1)
    {
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200))
        {
            pEm->Routine_1 = EM25_DEAD_PAUSE;
            pEm->Timer2 = (Rnd() & 0x1F) + 30;
        }
    }
    else
    {
        if (!--*(SCHAR*)&pEm->Timer2)
        {
            SetMove(pEm, 13, 0, 7);
            pEm->Routine_1 = EM25_DEAD_TWITCH;
        }
    }

    if (!pEm->Routine_2)
    {
        pEm->Routine_2 = EM25_DEAD_STARTED;
        EF->Kage_routine = 2;
        pEm->Timer1 = 0;
    }

    if ((SCHAR)EF->Hitline < 0)
    {
        Em25_float_move(pEm);
    }

    pEm->Be_flg |= EM_BE_HIT_PART0;
    if (pEm->Pos_y < G.Player.Pos_y)
    {
        pEm->Be_flg |= EM_BE_HIT_PART1;
    }
}

static VOID Em25_kage_move(ENEMY_WORK* pEm)
{
    register KAGE_WORK* pKage;  // shadow work

    pKage = (KAGE_WORK*)pEm->pKage_work;

    switch (EF->Kage_routine)
    {
        case 0:
            if (!Water_ck(pEm->Pos_x, pEm->Pos_z))
            {
                pEm->Be_flg &= ~KAGE_MASK;
                break;
            }

        case 1:
            pEm->Be_flg |= KAGE_MASK;
            break;

        case 2:
            if (Water_ck(pEm->Pos_x, pEm->Pos_z))
            {
                break;
            }

            EF->Kage_routine = 3;
            *(ULONG*)&pKage->Prim[0].r0 &= 0xFF000000;
            *(ULONG*)&pKage->Prim[0].r0 |= 0xBF10BF;
            *(ULONG*)&pKage->Prim[1].r0 &= 0xFF000000;
            *(ULONG*)&pKage->Prim[1].r0 |= 0xBF10BF;
            pEm->Be_flg &= ~KAGE_MASK;
            pEm->Timer3 = 90;

        case 3:
            pKage->Half_x += 8;
            pKage->Half_z += 8;
            if (!--pEm->Timer3)
            {
                EF->Kage_routine = 4;
            }

        case 4:
            break;
    }
}

static VOID Em25_float_move(ENEMY_WORK* pEm)
{
    register EM25_FREE* pFp;

    pFp = EF;

    if (!pFp->Water_rno)
    {
        return;
    }

    if (!pEm->Water)
    {
        // no water: put the body on the ground
        pFp->Hitline = 1;
        pFp->Water_flt = 0;
        pEm->Pos_y = pEm->Ground;
        return;
    }

    switch (pFp->Water_rno)
    {
        case 1:
            pFp->Water_rno = 2;
            pEm->Spd_y = 140;
            pFp->Float_ofs = 0;

        case 2:
            // sink below the water line, then rise back to the surface
            pFp->Float_ofs += pEm->Spd_y;
            pEm->Pos_y = pEm->Water + 70 + pFp->Float_ofs;
            pEm->Spd_y -= 15;
            if (pEm->Spd_y <= 0)
            {
                if (pEm->Spd_y < -70)
                {
                    pEm->Spd_y = -70;
                }
                if (pEm->Pos_y <= pEm->Water)
                {
                    pEm->Pos_y = pEm->Water;
                    pFp->Water_rno = 3;
                }
            }
            else if (pEm->Pos_y >= pEm->Ground)
            {
                pEm->Pos_y = pEm->Ground;
                pEm->Spd_y = 0;
            }
            break;

        case 3:
            pEm->Pos_y = pEm->Water + 70 + float_fy[(pEm->Timer1++ & 0x3F) >> 3];
    }
}

static VOID Em25_foot_set(ENEMY_WORK* pEm, UCHAR Flg)
{
    register PARTS_W* pP_ptr;  // part 0, then the foot part
    register UCHAR no;         // Foot_flg bit of the foot (Flg * 4)
    MATRIX Tm;                 // foot matrix in world space
    register SHORT dx;         // X movement of the foot since the last frame
    register SHORT dz;         // Z movement of the foot since the last frame

    pP_ptr = pEm->pSin_parts_ptr;

    RotMatrix((SVECTOR*)&pEm->Cdir_x, (MATRIX*)pEm->M);

    CompM((MATRIX*)pEm->M, (MATRIX*)pP_ptr->M, &Tm);

    pP_ptr += (Flg << 3) + 4;
    no = Flg << 2;

    if ((EF->Foot_flg >> no) & 1)
    {
        pEm->Spd_x = 0;
    }
    else
    {
        CompM(&Tm, (MATRIX*)pP_ptr[-1].M, &Tm);
        CompM(&Tm, (MATRIX*)pP_ptr->M, &Tm);

        dx = Tm.t[0] - pP_ptr->Workm.t[0];
        dz = Tm.t[2] - pP_ptr->Workm.t[2];

        pEm->Spd_x = SquareRoot0(dx * dx + dz * dz);
    }
}

static SHORT Em25_goto00(ENEMY_WORK* pEm, SHORT rr)
{
    register PLAYER_WORK* pTg;  // current target
    register LONG x;            // X offset to the target
    register LONG z;            // Z offset to the target

    pTg = (EF->Target_pl) ? (PLAYER_WORK*)G.pEnemy[1] : &G.Player;

    if (!EF->Place)
    {
        return Goto00_ck(pEm, pTg->Pos_x, pTg->Pos_z, rr);
    }
    else
    {
        x = pTg->Pos_x - pEm->Pos_x;
        z = pTg->Pos_z - pEm->Pos_z;
        return Goto00_ck(pEm, pEm->Pos_x - x, pEm->Pos_z - z, rr);
    }
}

static ULONG Ck_lock_wall(ENEMY_WORK* pEm)
{
    register SCA_DATA** ppScd;  // collision hit cursor
    register EM25_FREE* pFp;
    register USHORT pos;        // wall side 0..3 from Sca_get_dir
    register USHORT dir;        // facing snapped to the nearest 0x400 side

    ppScd = G.pSca_hit_data;
    pFp = EF;

    while (*ppScd)
    {
        pos = Sca_get_dir((VECTOR*)&pEm->Pos_x, *ppScd);
        pFp->pWall = *ppScd++;
        pFp->Sc_dir = pos << 10;
        dir = (pEm->Cdir_y + ANGLE_45) & 0xC00;
        if (pFp->Sc_dir == dir && pFp->pWall->Floor >= -pEm->Pos_y / 1800)
        {
            return pos + 1;
        }
    }

    return 0;
}

static VOID Em25_wall_rot(ENEMY_WORK* pEm, SHORT rot)
{
    register EM25_FREE* pFp;

    pFp = EF;

    if (pFp->Wall_pos & 1)
    {
        pEm->Cdir_y += rot;
    }
    else
    {
        if (!(pFp->Wall_pos & 2))
        {
            rot = -rot;
        }

        pEm->Cdir_x += rot;
    }

    pFp->Sc_dir += rot;
}

static VOID Em25_add_speed(ENEMY_WORK* pEm, LONG rx, LONG ry, LONG rz)
{
    SVECTOR Sv;  // rotation angles, then the rotated speed vector
    MATRIX M;    // rotation of Cdir plus the offsets

    Sv.vx = pEm->Cdir_x + rx;
    Sv.vy = pEm->Cdir_y + ry;
    Sv.vz = pEm->Cdir_z + rz;
    RotMatrix(&Sv, &M);
    ApplyMatrixSV(&M, (SVECTOR*)&pEm->Spd_x, &Sv);
    pEm->Pos_x += Sv.vx;
    pEm->Pos_y += Sv.vy;
    pEm->Pos_z += Sv.vz;
}

static LONG Ck_wall_edge(ENEMY_WORK* pEm, SHORT Scdir)
{
    register SCA_DATA* pSc;  // pWall
    register SHORT pos;      // Wall_pos
    register LONG d;         // wall end coordinate

    pSc = EF->pWall;

    pos = EF->Wall_pos;

    if (pos & 1)
    {
        Scdir += (pos << 10) - ANGLE_90;
        if (Scdir == ANGLE_90)
        {
            d = Sca_get_pos(2, pSc);
            return pEm->Pos_x < d + 2500;
        }
        else
        {
            d = Sca_get_pos(0, pSc);
            return d - 2500 < pEm->Pos_x;
        }
    }
    else
    {
        if (Scdir == ANGLE_90)
        {
            d = Sca_get_pos(3, pSc);
            return d - 2500 < pEm->Pos_z;
        }
        else
        {
            d = Sca_get_pos(1, pSc);
            return pEm->Pos_z < d + 2500;
        }
    }
}

static LONG Ck_near_wall(ENEMY_WORK* pEm, SCA_DATA* pSc, SHORT dir)
{
    register LONG edge;         // wall edge coordinate on side dir
    register PLAYER_WORK* pTg;  // current target

    pTg = (EF->Target_pl) ? (PLAYER_WORK*)G.pEnemy[1] : &G.Player;

    edge = Sca_get_pos(dir, pSc);
    if (dir & 1)
    {
        if (abs(pTg->Pos_z - edge) < 3000)
        {
            return 1;
        }
    }
    else
    {
        if (abs(pTg->Pos_x - edge) < 3000)
        {
            return 1;
        }
    }

    return 0;
}

static LONG Ck_wall_other(ENEMY_WORK* pEm, SHORT r)
{
    register SCA_DATA** ppScd;  // collision hit cursor

    if (!Sca_ck_hit((VECTOR*)&pEm->Pos_x, r, 1 << pEm->nFloor, SCA_EM))
    {
        return 0;
    }
    ppScd = G.pSca_hit_data;

    while (*ppScd)
    {
        if (*ppScd != EF->pWall)
        {
            if ((*ppScd++)->Floor >= -pEm->Pos_y / 1800)
            {
                return 1;
            }
        }
        else
        {
            ppScd++;
        }
    }

    return 0;
}

static SHORT Ck_wall_to_pl(ENEMY_WORK* pEm, SHORT rot)
{
    register SHORT xx;          // saved Cdir_x, restored after the test
    register SHORT yy;          // saved Cdir_y
    register SHORT zz;          // saved Cdir_z
    register PLAYER_WORK* pTg;  // current target
    register LONG d;

    pTg = (EF->Target_pl) ? (PLAYER_WORK*)G.pEnemy[1] : &G.Player;

    xx = pEm->Cdir_x;
    yy = pEm->Cdir_y;
    zz = pEm->Cdir_z;
    pEm->Cdir_x = 0;
    pEm->Cdir_y = (EF->Wall_pos << 10) & ANGLE_MASK;
    pEm->Cdir_z = 0;

    d = Goto00_ck(pEm, pTg->Pos_x, pTg->Pos_z, rot);

    pEm->Cdir_x = xx;
    pEm->Cdir_y = yy;
    pEm->Cdir_z = zz;

    return d;
}

static VOID Set_blood(ENEMY_WORK* pEm, UCHAR parts, UCHAR type)
{
    register PARTS_W* pP_ptr;     // part the effect starts from
    SVECTOR Sv;                   // effect origin / rotated offset
    SVECTOR Sv2;                  // unrotated offset from the part
    register BLOOD_DIR_TBL* tbl;  // blood_id_tbl row
    register LONG dir;            // effect direction, constant: Direction_ck of the enemy to itself
    register LONG Id;             // effect id
    MATRIX M;                     // rotation by dir

    tbl = &blood_id_tbl[type & EM25_BLOOD_ROW];

    dir = Direction_ck(pEm->Pos_x, pEm->Pos_z, pEm->Pos_x, pEm->Pos_z);

    pP_ptr = pEm->pSin_parts_ptr;
    pP_ptr += parts;
    Id = tbl->Id & BLOOD_ID_MASK;

    if (tbl->Id & BLOOD_ID_ON_PART)
    {
        Sv.vx = 0;
        Sv.vy = -100;
        Sv.vz = 0;
        EspCallT(Id, tbl->Type, tbl->Zoom, dir, &pP_ptr->Workm, &Sv);
    }
    else
    {
        Sv.vx = 0;
        Sv.vy = dir;
        Sv.vz = 0;
        RotMatrix(&Sv, &M);
        Sv2.vx = Sv2.vy = Sv2.vz = 0;
        switch (EF->Place)
        {
            case 1:
                Sv2.vy = 800;
                break;

            case 2:
            case 3:
                Sv2.vx = 400;
                break;
        }

        ApplyMatrixSV(&M, &Sv2, &Sv);
        Sv.vx += pP_ptr->Workm.t[0];
        Sv.vy += pP_ptr->Workm.t[1];
        Sv.vz += pP_ptr->Workm.t[2];
        if (type & EM25_BLOOD_AT_WATER)
        {
            Sv.vy = pEm->Water;
        }

        EspCallT(Id, tbl->Type, tbl->Zoom, dir, &GsIDMATRIX, &Sv);
    }
}

static VOID Set_poison(ENEMY_WORK* pEm, ULONG Type, SHORT Dir)
{
    register PARTS_W* pP_ptr;  // part 0
    SVECTOR sv;                // effect origin / rotated offset
    SVECTOR sv2;               // unrotated muzzle offset
    MATRIX M;                  // rotation by the enemy's Cdir

    pP_ptr = pEm->pSin_parts_ptr;
    Sca_get_ground(&pEm->Pos_x, 100, SCA_EM, SCA_GROUND_OM); // result unused

    if (!(Type & EM25_POISON_WORLD))
    {
        sv.vx = 1000;
        sv.vy = 0;
        sv.vz = -100;
        EspCallT(0x1D, Type, ONE, Dir, &pP_ptr->Workm, &sv);
    }
    else
    {
        sv.vx = pEm->Cdir_x;
        sv.vy = pEm->Cdir_y;
        sv.vz = pEm->Cdir_z;
        RotMatrix(&sv, &M);
        sv2.vx = 1000;
        sv2.vy = 0;
        sv2.vz = -100;
        ApplyMatrixSV(&M, &sv2, &sv);
        sv.vx += pP_ptr->Workm.t[0];
        sv.vy += pP_ptr->Workm.t[1];
        sv.vz += pP_ptr->Workm.t[2];

        EspCallT(0x1D, Type & EM25_POISON_TYPE, ONE, Dir, &GsIDMATRIX, &sv);
    }
}

static ULONG atck_ck_main(ENEMY_WORK* pEm, ULONG pl, LONG R)
{
    register PLAYER_WORK* pTg;  // attack target
    register LONG dist;
    register LONG ck;           // life-down result (2 = target dies)

    if (pl)
    {
        pTg = (PLAYER_WORK*)G.pEnemy[1];
        dist = SplDist(pEm);
    }
    else
    {
        pTg = &G.Player;
        dist = pEm->L_pl;
    }

    if (dist < R)
    {
        if (!(pTg->Damage_cnt & DAMAGE_CNT_HOLD))
        {
            ck = pl ? Spl_life_down(pEm, 20, 0) : Pl_life_down(20, 0);

            if (ck != 2)
            {
                Em25_Pl_to_dmg(pl, Cdir_ck(pEm, pTg));
            }
            else
            {
                Em25_Pl_to_die(pl);
            }
            return 1;
        }
    }

    return 0;
}

static ULONG Em25_atck_ck(ENEMY_WORK* pEm, LONG R, LONG H)
{
    if (abs(pEm->Pos_y - G.Player.Pos_y) < H)
    {
        if (atck_ck_main(pEm, 0, R))
        {
            Snd_se_enem(1, pEm);
            Pad_vib_set0(2, 0);
            Pad_vib_set1(8, 200, 0);
            return 1;
        }
    }

    if (StatFlag(STAT_SUB_PLAYER))
    {
        if (abs(pEm->Pos_y - G.pEnemy[1]->Pos_y) < H)
        {
            if (atck_ck_main(pEm, 1, R))
            {
                Snd_se_enem(1, pEm);
                return 1;
            }
        }
    }

    return 0;
}

static LONG Foot_break_set(ENEMY_WORK* pEm)
{
    register PARTS_W* pP_ptr;  // leg part
    register ULONG i;
    register ULONG base;       // first part of the leg (no * 2 + 3)
    register ULONG no;         // random leg number 0..7

    if (EF->Dmg_type == ITEM_14)
    {
        return 1;
    }

    no = Rnd() & 7;
    if (EF->Foot_cnt >= 3 && !((EF->Foot_flg >> no) & 1))
    {
        EF->Foot_flg |= 1 << no;
        EF->Foot_cnt--;

        base = no * 2 + 3;

        for (i = base; i <= base + 1; i++)
        {
            pP_ptr = &pEm->pSin_parts_ptr[i];
            pP_ptr->Be_flg |= PARTS_BE_BIT1 | PARTS_BE_BOMB | PARTS_BE_KEEP_WORKM;
            PartsBomb(pP_ptr)->V0_x = pEm->Cdir_y + ANGLE_180;
            PartsBomb(pP_ptr)->Cnt0 = 0;
            PartsBomb(pP_ptr)->V0_z = 600;
            PartsBomb(pP_ptr)->V0_y = -120;
            PartsBomb(pP_ptr)->G = 10;
            PartsBomb(pP_ptr)->Gxz = -100;
            pP_ptr->Poly_rgb = 0x2F2F2F;
        }

        Set_blood(pEm, base, 1);
        return 0;
    }

    Set_blood(pEm, 19, 1);
    return 1;
}

static VOID Em25_Set_child(ENEMY_WORK* pEm, USHORT type, UCHAR cnt)
{
    register ENEMY_WORK* pWk;  // spawned child
    register ULONG total;      // id 0x26 enemies already present

    if (SysFlag(SYS_EX_BATTLE) && (Rnd() & 3))
    {
        return;
    }

    if (EF->Dmg_type == ITEM_14)
    {
        return;
    }

    total = Ck_em_id(pEm, 0, 0x26, 0);
    if (total + cnt >= 18)
    {
        if (!(cnt = 17 - total))
        {
            return;
        }
    }

    while (cnt-- > 0)
    {
        if (!(pWk = (ENEMY_WORK*)Set_enemy_work(0x26)))
        {
            return;
        }
        pWk->Type = type | (pEm->Water ? TYPE_26_WATER : 0);
        pWk->Pos_x = pEm->Pos_x;
        pWk->Pos_y = pEm->Pos_y;
        pWk->Pos_z = pEm->Pos_z;
        if (EF->Place < 2)
        {
            pWk->Cdir_y = Rnd() << 4;
        }
        else
        {
            pWk->Cdir_y = (EF->Wall_pos << 10) - (ANGLE_45 - (Rnd() << 2));
        }
        pWk->nOba = 1;
        pWk->Atd[0] = Em25_hit_tbl[3];
        G.Em_move_tbl[pWk->Id - PLD_COUNT](pWk);  // run the new child once
    }
}

static VOID Em25_Pl_to_dmg(ULONG pl, UCHAR dir)
{
    register PLAYER_WORK* pPl;  // damaged player

    pPl = pl ? (PLAYER_WORK*)G.pEnemy[1] : &G.Player;

    pPl->Routine_0 = PL_R0_DAMAGE;
    pPl->Routine_1 = dir + PL_R1_DM_STAGGER_0;
    pPl->Routine_2 = RNO_INIT;
    pPl->Routine_3 = RNO_INIT;

    pPl->Damage_cnt |= DAMAGE_CNT_HOLD;
}

static VOID Em25_Pl_to_die(ULONG pl)
{
    register PLAYER_WORK* pPl;  // killed player

    pPl = pl ? (PLAYER_WORK*)G.pEnemy[1] : &G.Player;

    pPl->Routine_0 = PL_R0_DIE;
    pPl->Routine_1 = PL_R1_DIE;
    pPl->Routine_2 = RNO_INIT;

    pPl->Routine_3 = RNO_INIT;
}

static ENEMY_WORK* Get_target_pl(ENEMY_WORK* pEm)
{
    register ENEMY_WORK* pTg;  // chosen target

    pTg = (ENEMY_WORK*)&G.Player;
    EF->Target_pl = 0;

    if (StatFlag(STAT_SUB_PLAYER))
    {
        if (SplRank(pEm) == L_SPL_RANK1 && SplDist(pEm) < pEm->L_pl)
        {
            pTg = G.pEnemy[1];
            EF->Target_pl = 1;
        }
    }

    return pTg;
}

static VOID Set_foot_se(ENEMY_WORK* pEm)
{
    if (MoveFlag(pEm, EM25_SEQ_FOOT_SE))
    {
        if (!pEm->Water)
        {
            Snd_se_enem(foot_se_tbl[EF->Foot_se], pEm);
        }
        else
        {
            Snd_se_enem(10, pEm);
        }
        EF->Foot_se = (EF->Foot_se + 1) % 3;
    }
}

static VOID Chg_modelcol(ENEMY_WORK* pEm, ULONG Rgb)
{
    register PARTS_W* pP_ptr;  // part being recolored
    register ULONG i;

    for (i = 0; i < 20; i++)
    {
        pP_ptr = &pEm->pSin_parts_ptr[i];
        pP_ptr->Poly_rgb = Rgb;
    }
}

static LONG Ck_land(ENEMY_WORK* pEm, LONG Fe, LONG Fg, LONG Fw)
{
    register EM25_FREE* pFp;

    if (pEm->Water < pEm->Ground)
    {
        if (pEm->Pos_y + Fe < pEm->Water)
        {
            return 0;
        }
        pEm->Pos_y = pEm->Water + Fw;
        pFp = EF;
        *(SCHAR*)&pFp->Hitline = -1;
        return -1;
    }
    else
    {
        if (pEm->Pos_y + Fe >= pEm->Ground)
        {
            pEm->Pos_y = pEm->Ground + Fg;
            pFp = EF;
            pFp->Hitline = 1;
            return 1;
        }
    }

    return 0;
}

static VOID Em25_spark_move(ENEMY_WORK* pEm)
{
    register PARTS_W* pP_ptr;  // part picked for the spark
    register ULONG i;
    register ULONG d0;         // random part from biripos_tbl

    if (!EF->Spark_cnt)
    {
        return;
    }

    if (--EF->Spark_cnt & 1)
    {
        for (i = 0; i < 3; i++)
        {
            d0 = biripos_tbl[Rnd() & 7];
            pP_ptr = &pEm->pSin_parts_ptr[d0];
            if ((pP_ptr->Be_flg & (PARTS_BE_PRESENT | PARTS_BE_BIT1 | PARTS_BE_BOMB | PARTS_BE_KEEP_WORKM)) == PARTS_BE_PRESENT)
            {
                Set_blood(pEm, d0, 9);
            }
        }
    }
}

static VOID Set_gunrange(ENEMY_WORK* pEm)
{
    register PLAYER_WORK* pTg;  // the player
    register LONG dh;           // player Pos_y minus own, positive = player lower

    pTg = &G.Player;

    pEm->Be_flg &= ~EM_BE_HIT_PART_MASK;

    switch (EF->Place)
    {
        case 0:
            pEm->Be_flg |= (EM_BE_HIT_PART0 | EM_BE_HIT_PART1);
            break;

        case 1:
            pEm->Be_flg |= EM_BE_HIT_PART2;
            break;

        case 2:
        case 3:
            dh = pTg->Pos_y - pEm->Pos_y;
            if (dh > 4200)
            {
                pEm->Be_flg |= EM_BE_HIT_PART2;
            }
            else
            {
                pEm->Be_flg |= (EM_BE_HIT_PART1 | EM_BE_HIT_PART2);
                if (dh < 2100)
                {
                    pEm->Be_flg |= EM_BE_HIT_PART0;
                }
            }
    }
}
