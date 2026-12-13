/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\EM24.C
 */

#define EM_SUB2_TU_ALT_DECL
#define EM_SUB_TU_CDIR_CK_ALT_DECL
#define EM_SUB_TU_DIRECTION_CK_SHORT_ARGS
#define SCA_TU_ALT_DECL
#define SUB_TU_ALT_DECL
#include "EM24.H"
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

static SVECTOR Add_dir;    // rotation step for the super matrix; zeroed each frame, applied by EM_MAIN when nonzero
static ULONG Tongue_flg;   // Work_no of the enemy using the tongue, 0 = free

static USHORT Em23_life = 300;       // unused
static USHORT Em23_life_easy = 300;  // unused

// life by random index 0-15: SYS_WESTERN_VER and SYS_EASY_MODE set
static USHORT Em24_life[16] =
{
    130,    // 0 //
    90,     // 1 //
    96,     // 2 //
    116,    // 3 //
    125,    // 4 //
    102,    // 5 //
    114,    // 6 //
    125,    // 7 //
    116,    // 8 //
    114,    // 9 //
    96,     // 10 //
    125,    // 11 //
    102,    // 12 //
    125,    // 13 //
    130,    // 14 //
    90      // 15 //
};

// life: SYS_WESTERN_VER set, SYS_EASY_MODE clear
static USHORT Em24_life_alt[16] =
{
    80,     // 0 //
    80,     // 1 //
    85,     // 2 //
    85,     // 3 //
    90,     // 4 //
    84,     // 5 //
    77,     // 6 //
    105,    // 7 //
    95,     // 8 //
    90,     // 9 //
    97,     // 10 //
    112,    // 11 //
    104,    // 12 //
    116,    // 13 //
    105,    // 14 //
    115     // 15 //
};

// unused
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
static USHORT Em2b_life = 250;             // unused
static USHORT Em2b_life_easy = 200;        // unused
static USHORT Em23_life_flg40 = 240;       // unused
static USHORT Em23_life_easy_flg40 = 240;  // unused

// life: SYS_WESTERN_VER clear, SYS_EASY_MODE set
static USHORT Em24_life_easy[16] =
{
    140,    // 0 //
    100,    // 1 //
    106,    // 2 //
    126,    // 3 //
    135,    // 4 //
    112,    // 5 //
    124,    // 6 //
    126,    // 7 //
    126,    // 8 //
    124,    // 9 //
    106,    // 10 //
    126,    // 11 //
    112,    // 12 //
    135,    // 13 //
    140,    // 14 //
    100     // 15 //
};

// life: SYS_WESTERN_VER and SYS_EASY_MODE clear
static USHORT Em24_life_alt_easy[16] =
{
    90,     // 0 //
    90,     // 1 //
    95,     // 2 //
    95,     // 3 //
    100,    // 4 //
    94,     // 5 //
    87,     // 6 //
    115,    // 7 //
    105,    // 8 //
    100,    // 9 //
    107,    // 10 //
    122,    // 11 //
    114,    // 12 //
    126,    // 13 //
    115,    // 14 //
    125     // 15 //
};

// unused
static USHORT Em2a_life_flg40[10] =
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
static USHORT Em2a_life_easy_flg40[10] =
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
static USHORT Em2b_life_flg40 = 250;       // unused
static USHORT Em2b_life_easy_flg40 = 200;  // unused

// initial Routine_1 by Type & EM_TYPE_RTN_MASK (not bounds checked)
static UCHAR Normal_type_set[4] =
{
    EM24_R1_IDLE,          // 0 //
    EM24_R1_SCE_DROPWAIT,  // 1 //
    EM24_R1_DROP,          // 2 //
    EM24_R1_SCE_DROPWAIT   // 3 //
};

#define EF  ((EM22_FREE*)((CHAR*)pEm->Free + 4))  // this overlay's work data, 4 bytes into Free[]

// Add_dir step by Get_axis2 axis (0-5) and wall direction (0-3)
static SHORT Axis_add_tbl[6][4][3] =
{
    { { 0, 0, -ANGLE_90 }, { -ANGLE_90, 0, 0 }, { 0, 0, ANGLE_90 }, { ANGLE_90, 0, 0 } },  // 0 //
    { { 0, 0, ANGLE_90 }, { ANGLE_90, 0, 0 }, { 0, 0, -ANGLE_90 }, { -ANGLE_90, 0, 0 } },  // 1 //
    { { 0, -ANGLE_90, 0 }, { 0, 0, -ANGLE_90 }, { 0, ANGLE_90, 0 }, { 0, 0, ANGLE_90 } },  // 2 //
    { { 0, ANGLE_90, 0 }, { 0, 0, ANGLE_90 }, { 0, -ANGLE_90, 0 }, { 0, 0, -ANGLE_90 } },  // 3 //
    { { -ANGLE_90, 0, 0 }, { 0, -ANGLE_90, 0 }, { ANGLE_90, 0, 0 }, { 0, ANGLE_90, 0 } },  // 4 //
    { { ANGLE_90, 0, 0 }, { 0, ANGLE_90, 0 }, { -ANGLE_90, 0, 0 }, { 0, -ANGLE_90, 0 } }   // 5 //
};

// blood effect points (offset, part); Wep_blood_tbl Ofs_f/Ofs_b select the row
static BLOOD_DATA Blood_point_tbl[24] =
{
    { -300, 0, 0, 7 },          // 0 //
    { 0, -200, 0, 4 },          // 1 //
    { 0, 200, 200, 6 },         // 2 //
    { 0, -300, 0, 8 },          // 3 //
    { -300, 0, 0, 10 },         // 4 //
    { 300, 100, 0, 11 },        // 5 //
    { 0, 200, 200, 6 },         // 6 //
    { 0, -300, 0, 13 },         // 7 //
    { 300, -100, 0, 5 },        // 8 //
    { -200, -600, 0, 6 },       // 9 //
    { 300, 400, 0, 12 },        // 10 //
    { 0, 0, -100, 13 },         // 11 //
    { 0, 0, -400, 0 },          // 12 //
    { -400, 0, -300, 0 },       // 13 //
    { -300, 0, 200, 2 },        // 14 //
    { -300, 0, -200, 2 },       // 15 //
    { -500, -300, 200, 2 },     // 16 //
    { -200, -600, -400, 2 },    // 17 //
    { -200, 600, -200, 14 },    // 18 //
    { 0, 600, 200, 18 },        // 19 //
    { 0, 0, 0, 16 },            // 20 //
    { 0, 0, 0, 20 },            // 21 //
    { -400, 200, 0, 18 },       // 22 //
    { -100, 400, -200, 18 }     // 23 //
};

// spark effect points (offset, part); Next_flg bit 0 continues the group, bit 1 skips the entry
static DM_ESP2 Spark_tbl[16] =
{
    { 0, 0, 0, 0, 0, 2 },             // 0 //
    { 0, 0, 0, 0, 0, 2 },             // 1 //
    { 0, 0, 0, 0, 0, 2 },             // 2 //
    { 0, 0, 0, 0, 0, 2 },             // 3 //
    { 0, 100, 100, 0, 6, 0 },         // 4 //
    { 0, 0, 0, 0, 0, 2 },             // 5 //
    { -100, 0, -100, 0, 15, 0 },      // 6 //
    { 0, 0, 0, 0, 0, 2 },             // 7 //
    { -200, 0, 200, 0, 1, 0 },        // 8 //
    { 0, 0, 0, 0, 0, 2 },             // 9 //
    { 0, 0, 0, 0, 0, 2 },             // 10 //
    { -300, -600, -200, 0, 2, 0 },    // 11 //
    { 0, 0, 0, 0, 0, 2 },             // 12 //
    { 0, 0, 0, 0, 0, 2 },             // 13 //
    { 0, 0, 0, 0, 0, 2 },             // 14 //
    { 0, 0, 0, 0, 20, 0 }             // 15 //
};

// tongue reach, indexed by Routine_3 - EM24_TONGUE_REACH_BASE in Em24_mv08 (entries 1-8 used)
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

// Blood_move parameters by EF->Wep_no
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
    { 1, 0, 12, 12, 0, ESP_TYPE(6, 0), 8192  }  // 19 //
};

// Routine_0 handlers
static CODE_PTR Em24_routine_0[4] =
{
    Em24_Init,      // EM_R0_INIT //
    Em24_Move,      // EM_R0_MOVE //
    Em24_Damage,    // EM_R0_DAMAGE //
    Em24_Die        // EM_R0_DIE //
};

// moves by Routine_1 (0 = none)
static CODE_PTR Em24_mv[24] =
{
    Em24_mv00,    // EM24_R1_IDLE //
    0,            // 1 //
    Em24_mv02,    // EM24_R1_CREEP //
    Em24_mv03,    // EM24_R1_REAR_UP //
    Em24_mv04,    // EM24_R1_SETTLE //
    Em24_mv05,    // EM24_R1_BACKOFF //
    Em24_mv06,    // EM24_R1_WALK_BACK //
    0,            // 7 //
    Em24_mv08,    // EM24_R1_TONGUE //
    Em24_mv09,    // EM24_R1_CLAW //
    Em24_mv0a,    // EM24_R1_LEAP //
    Em24_mv0b,    // EM24_R1_DROP //
    Em24_mv0c,    // EM24_R1_STALK //
    0,            // 13 //
    Em24_mv0e,    // EM24_R1_ALERT //
    Em24_mv0f,    // EM24_R1_SELECT //
    0,            // 16 //
    0,            // 17 //
    0,            // 18 //
    Em24_mv13,    // EM24_R1_CHASE //
    Em24_mv14,    // EM24_R1_WALK //
    0,            // 21 //
    0,            // 22 //
    Em24_mv17     // EM24_R1_SCE_DROPWAIT //
};

// damage states by Damage_no
static CODE_PTR Em24_dm[7] =
{
    Em24_dm_no,      // 0 //
    Em24_dm_s,       // 1 //
    Em24_dm_fall,    // 2 //
    Em24_dm_lf,      // 3 //
    Em24_dm_lb,      // 4 //
    Em24_dm_up,      // 5 //
    Em24_dm_flame    // 6 //
};

// death states by Damage_no (0 = none)
static CODE_PTR Em24_die[6] =
{
    Em24_die_f,        // 0 //
    Em24_die_b,        // 1 //
    0,                 // 2 //
    0,                 // 3 //
    0,                 // 4 //
    Em24_die_wall_v    // 5 //
};
static CODE_PTR Em24_pldm_tbl[] = { };  // player-damage handlers; empty, so EM_PLDM indexes past its end

static ULONG Wall_turn_ck(ENEMY_WORK* pEm, SVECTOR* pSv)
{
    VECTOR Vec;          // probe position in world space
    SVECTOR Svec;        // pSv rotated by the super matrix
    register SHORT Gnd;  // ground height under the probe

    Rot_vector_super(pEm->Cdir_y, (MATRIX*)pEm->pSuper, pSv, &Svec);
    Vec.vx = pEm->Pos_x + Svec.vx;
    Vec.vy = pEm->Pos_y + Svec.vy;
    Vec.vz = pEm->Pos_z + Svec.vz;

    if (!Get_axis((MATRIX*)pEm->pSuper))
    {
        Sca_ck_hit(&Vec, 10, 1 << pEm->nFloor, SCA_EM_WALL);
        return G.pSca_hit_data[0] != 0;
    }
    else
    {
        G.pSca_hit_data[0] = 0;
        Gnd = Sca_get_ground(&Vec, 0, SCA_EM_WALL | SCA_EM, SCA_GROUND_OM);

        if (Ground_in_flg)
        {
            Gnd = Ground_in_pos;
        }
        if (Gnd < Vec.vy)
        {
            EF->Dest_y = Gnd;
            return 1;
        }

        if (Ceiling_in_pos > Ceiling)
        {
            Ceiling = Ceiling_in_pos;
        }
        if (Vec.vy < Ceiling)
        {
            EF->Dest_y = Ceiling;
            return 1;
        }
    }
    return 0;
}

static VOID Wall_turn_init(ENEMY_WORK* pEm)
{
    register SHORT Dir;  // wall direction (0-3); unset with no hit data unless Get_axis is 1 or 2

    SVECTOR Add_vec = { 0x8A2, 0, 0, 0 };  // offset from the wall point, rotated by Dir
    VECTOR Vec;                            // copy of the enemy position

    if (G.pSca_hit_data[0])
    {
        EF->pSca_dat = G.pSca_hit_data[0];

        Vec.vx = pEm->Pos_x;
        Vec.vy = pEm->Pos_y;
        Vec.vz = pEm->Pos_z;
        Sca_get_pos_super(&pEm->Pos_x, EF->pSca_dat, pEm->pSuper, &Vec);

        Dir = Sca_get_dir_super(&pEm->Pos_x, EF->pSca_dat, pEm->pSuper, SCA_DIR_AXIS);
        Rot_vector(Dir << 10, &Add_vec, &Add_vec);
        EF->Dest_x = Add_vec.vx + Vec.vx;
        EF->Dest_z = Add_vec.vz + Vec.vz;
        EF->Attribute &= ~EM24_ATTR_WALL_XZ_DONE;
        EF->Attribute |= EM24_ATTR_WALL_Y_DONE;
    }
    else
    {
        EF->Dest_x = pEm->Pos_x;
        EF->Dest_z = pEm->Pos_z;

        switch (Get_axis((MATRIX*)pEm->pSuper))
        {
        case 1:
            if (EF->Dest_y > pEm->Pos_y)
            {
                Dir = 1;

                EF->Dest_y -= 0x898;
            }
            else
            {
                Dir = 3;
                EF->Dest_y += 0x898;
            }
            break;

        case 2:
            if (EF->Dest_y > pEm->Pos_y)
            {
                Dir = 2;

                EF->Dest_y -= 0x898;
            }
            else
            {
                Dir = 0;
                EF->Dest_y += 0x898;
            }
        }

        EF->Attribute &= ~EM24_ATTR_WALL_Y_DONE;
        EF->Attribute |= EM24_ATTR_WALL_XZ_DONE;
    }
    EF->Wall_dir_new = Dir ^ 2;
    pEm->Be_flg |= SC_AT;
}

static VOID Wall_turning(ENEMY_WORK* pEm)
{
    VECTOR Vec;  // XZ destination (vy unused)

    Vec.vx = EF->Dest_x;
    Vec.vz = EF->Dest_z;

    if (!(EF->Attribute & EM24_ATTR_WALL_XZ_DONE))
    {
        if (Approach(&pEm->Pos_x, &Vec, 0x30))
        {
            EF->Attribute |= EM24_ATTR_WALL_XZ_DONE;
        }
    }
    if (!(EF->Attribute & EM24_ATTR_WALL_Y_DONE))
    {
        if (Approach_one(&pEm->Pos_y, EF->Dest_y, 0x30))
        {
            EF->Attribute |= EM24_ATTR_WALL_XZ_DONE;
        }
    }

    Goto01_super(pEm, EF->Wall_dir_new << 10, 0x20);
}

static VOID Wall_turn_end(ENEMY_WORK* pEm)
{
    SVECTOR Svec = { 0x898, 0xF963, 0, 0 };  // corner offset, rotated by Cdir_y and the super matrix
    LONG Axis;                               // super matrix axis (0-5), the Axis_add_tbl row

    Rot_vector_super(pEm->Cdir_y, (MATRIX*)pEm->pSuper, &Svec, &Svec);
    pEm->Pos_x = EF->Dest_x + Svec.vx;
    pEm->Pos_y += Svec.vy;
    pEm->Pos_z = EF->Dest_z + Svec.vz;

    Axis = Get_axis2((MATRIX*)pEm->pSuper);
    Add_dir.vx = Axis_add_tbl[Axis][EF->Wall_dir_new][0];
    Add_dir.vy = Axis_add_tbl[Axis][EF->Wall_dir_new][1];
    Add_dir.vz = Axis_add_tbl[Axis][EF->Wall_dir_new][2];
    pEm->Be_flg &= ~SC_AT;
}

static LONG Em24_wall_hosei(ENEMY_WORK* pEm, SVECTOR* pFront_pos)
{
    register SCA_DATA** ppSca_data;  // cursor over the null-terminated hit list
    SVECTOR Ck_pos;                  // pFront_pos rotated by the super matrix
    VECTOR Ck_posV;                  // world position of the probe
    register UCHAR Wall_dir;         // direction (0-3) of the wall being checked
    register ULONG Floor;            // floor bit mask for Sca_ck_hit
    register ULONG Hit_flg;          // return bits: 0x80000000, plus 0x20000000 for a hit without Id bit 0x200

    Rot_vector_super(pEm->Cdir_y, (MATRIX*)pEm->pSuper, pFront_pos, &Ck_pos);

    pEm->Timer2 = ((Direction_ck(0, 0, Ck_pos.vx, Ck_pos.vz) + 0x100) & 0xC00) >> 10;

    Ck_posV.vx = Ck_pos.vx + pEm->Pos_x;
    Ck_posV.vy = Ck_pos.vy;
    Ck_posV.vz = Ck_pos.vz + pEm->Pos_z;

    Floor = 1 << (pEm->Pos_y / -1800);

    Sca_ck_hit(&Ck_posV, 10, Floor, SCA_EM_WALL);

    ppSca_data = G.pSca_hit_data;
    Hit_flg = 0x80000000;

    if (!*ppSca_data)
    {
        return 0x40000000;
    }

    Sca_ck_hit(&Ck_posV, 10, Floor, SCA_EM_WALL | SCA_EM);

    do
    {
        if ((*ppSca_data)->Id & 0x200)
        {
            Wall_dir = Sca_get_dir(&Ck_posV, *ppSca_data);

            if (*ppSca_data != EF->pSca_dat)
            {
                EF->pSca_dat = *ppSca_data;

                if ((Wall_dir ^ (UCHAR)pEm->Timer3) & 1)
                {
                    EF->pSca_dat = *ppSca_data;
                    return Wall_dir;
                }
            }
            else
            {
                if ((UCHAR)pEm->Timer3 & 1)
                {
                    pEm->Pos_z = Sca_get_pos((UCHAR)pEm->Timer3, *ppSca_data);
                }
                else
                {
                    pEm->Pos_x = Sca_get_pos((UCHAR)pEm->Timer3, *ppSca_data);
                }
            }
        }
        else
        {
            Hit_flg |= 0x20000000;
        }

        ppSca_data++;
    }
    while (*ppSca_data);

    return Hit_flg;
}

static ULONG Em24_tongue_move(ENEMY_WORK* pEm)
{
    register PARTS_W* pP_ptr;  // tongue part (22)

    pP_ptr = &pEm->pSin_parts_ptr[22];

    switch (EF->Tongue_Rno)
    {
    // cases 1-2: 17-frame delay; 3-6: SA weight sequence
    case 0:
        break;
    case 1:
        EF->Tongue_cnt = 0;
        EF->Tongue_Rno++;
    case 2:
        if (++EF->Tongue_cnt == 0x11)
        {
            EF->Tongue_Rno++;
        }
        break;
    case 3:

        pP_ptr->Be_flg = PARTS_BE_PRESENT;
        ((SHORT*)pP_ptr->pSa_dat_head)[6] += 0x800;
        Sa_parts_allmv(pEm, pP_ptr);
        if (((SHORT*)pP_ptr->pSa_dat_head)[6] >= 0x1000)
        {
            EF->Tongue_Rno++;
        }
        break;
    case 4:
        ((SHORT*)pP_ptr->pSa_dat_head)[8] += 0x400;
        Sa_parts_allmv(pEm, pP_ptr);
        if (((SHORT*)pP_ptr->pSa_dat_head)[8] >= 0x1000)
        {
            EF->Tongue_Rno++;
            EF->Tongue_cnt = 4;
        }
        break;
    case 5:
        ((SHORT*)pP_ptr->pSa_dat_head)[EF->Tongue_cnt * 2 + 2] += 0x1000;
        Sa_parts_allmv(pEm, pP_ptr);
        if (((SHORT*)pP_ptr->pSa_dat_head)[EF->Tongue_cnt * 2 + 2] >= 0x1000)
        {
            EF->Tongue_cnt++;
            if (EF->Tongue_cnt == 11)
            {
                EF->Tongue_Rno++;
                ((SHORT*)pP_ptr->pSa_dat_head)[6] = 0;
                ((SHORT*)pP_ptr->pSa_dat_head)[8] = 0;
                ((SHORT*)pP_ptr->pSa_dat_head)[10] = 0;
                ((SHORT*)pP_ptr->pSa_dat_head)[12] = 0;
                ((SHORT*)pP_ptr->pSa_dat_head)[14] = 0;
                ((SHORT*)pP_ptr->pSa_dat_head)[16] = 0;
                ((SHORT*)pP_ptr->pSa_dat_head)[18] = 0;
                ((SHORT*)pP_ptr->pSa_dat_head)[20] = 0;
            }
        }
        break;
    case 6:
        ((SHORT*)pP_ptr->pSa_dat_head)[22] -= 0x1000;
        Sa_parts_allmv(pEm, pP_ptr);
        if (((SHORT*)pP_ptr->pSa_dat_head)[22] <= 0)
        {
            EF->Tongue_Rno = 0;
            Tongue_flg = 0;
            pP_ptr->Be_flg = 0;
        }
        break;
    }

    return 0;
}

static VOID Shadow_move(ENEMY_WORK* pEm)
{
    register LONG Kage_mag;  // shadow scale: 9000 minus the height above ground, at least 0

    register KAGE_WORK* pKage = (KAGE_WORK*)pEm->pKage_work;  // shadow work
    register PARTS_W* pParts = pEm->pSin_parts_ptr;           // model parts
    SVECTOR Svec = { 0, 0, 0, 0 };                            // zero offset for the effect
    switch (EF->Kage_Rno)
    {
    case 0:

        Kage_mag = 9000 - (pEm->Ground - pParts->Workm.t[1]);
        if (Kage_mag < 0)
        {
            Kage_mag = 0;
        }
        pKage->Half_x = EF->Kage_x * Kage_mag / 9000;
        pKage->Half_z = EF->Kage_z * Kage_mag / 9000;
        break;

    case 1:

        pKage->pPos = (VECTOR*)pParts[2].Workm.t;

        pEm->Be_flg |= (EM_BE_DYING | SC_AT);
        pEm->Timer1 = 0;
        EF->Kage_Rno++;

    case 2:
        if (pEm->Timer1 < 0x70)
        {
            pEm->Timer1++;

            if (pEm->Timer1 < 0x10)
            {
                *(ULONG*)&pKage->Prim[0].r0 += 0x40400;
                *(ULONG*)&pKage->Prim[1].r0 += 0x40400;
                *(ULONG*)&pKage->Prim[0].r0 -= 7;
                *(ULONG*)&pKage->Prim[1].r0 -= 7;
            }
            pKage->Half_x += 4;
            pKage->Half_z += 4;
        }
    }
    if (pEm->Life > 0 && !(Rnd() & 0x1F))
    {
        EspCall(0x00, 5, 2, 0x800, 0, &pParts[9].Workm, &Svec);
    }
}

static ENEMY_WORK* Em24_search_lv0(ENEMY_WORK* pEm)
{
    if (G.Player.Life < 0)
    {
        return 0;
    }

    if (pEm->Routine_0 == EM_R0_DEAD)
    {
        EF->Sence_lv = 0;
        return 0;
    }

    if (EF->Attribute & EM24_ATTR_DISPATCH_LOCK)
    {
        return (ENEMY_WORK*)&G.Player;
    }

    if (pEm->At_em_no < 2)
    {
        EF->Sence_lv = 1;
        return G.pEnemy[pEm->At_em_no];
    }

    switch (Branch(pEm->L_pl, 3000, 9000, 9100))
    {
    case BRANCH_BAND_0:

        if (*(ULONG*)&G.Room_enemy_flg & ((ROOM_PF_STATE_A | ROOM_PF_STATE_B | ROOM_PF_LOUD_STEP | ROOM_PF_WEAPON_B) << 16))
        {
            EF->Sence_lv = 1;
            return (ENEMY_WORK*)&G.Player;
        }
        break;

    case BRANCH_BAND_1:

        if (G.Room_player_flg & (ROOM_PF_STATE_A | ROOM_PF_LOUD_STEP))
        {
            EF->Sence_lv = 1;
            return (ENEMY_WORK*)&G.Player;
        }
        break;

    case BRANCH_BAND_2:
    case BRANCH_BAND_3:

        if (G.Room_player_flg & (ROOM_PF_STATE_A | ROOM_PF_LOUD_STEP))
        {
            EF->Sence_lv = 1;
            return (ENEMY_WORK*)&G.Player;
        }
        break;
    }

    return 0;
}

static ENEMY_WORK* Em24_search_lv1(ENEMY_WORK* pEm)
{
    if (G.Player.Life < 0)
    {
        return 0;
    }

    if (pEm->Routine_0 == EM_R0_DEAD)
    {
        EF->Sence_lv = 0;
        return 0;
    }

    if (EF->Attribute & EM24_ATTR_DISPATCH_LOCK)
    {
        EF->Sence_lv = 1;
        return (ENEMY_WORK*)&G.Player;
    }

    if (pEm->At_em_no < 2)
    {
        EF->Sence_lv = 2;
        return G.pEnemy[pEm->At_em_no];
    }

    switch (Branch(pEm->L_pl, 3000, 5000, 7000))
    {
    case BRANCH_BAND_0:
        if (G.Player.Routine_1)
        {
            EF->Sence_lv = 2;
            return (ENEMY_WORK*)&G.Player;
        }
        break;

    case BRANCH_BAND_1:

        if (*(ULONG*)&G.Room_enemy_flg & ((ROOM_PF_STATE_A | ROOM_PF_STATE_B | ROOM_PF_LOUD_STEP | ROOM_PF_WEAPON_B) << 16))
        {
            EF->Sence_lv = 2;
            return (ENEMY_WORK*)&G.Player;
        }
        break;

    case BRANCH_BAND_2:
    case BRANCH_BAND_3:

        if (G.Room_player_flg & (ROOM_PF_STATE_A | ROOM_PF_LOUD_STEP))
        {
            EF->Sence_lv = 2;
            return (ENEMY_WORK*)&G.Player;
        }
        break;
    }

    return 0;
}

static VOID Em24_Atd_set_1(ENEMY_WORK* pEm)
{
    pEm->nOba = 2;

    pEm->Atd[0].Ofs_x = 0x2A0;
    pEm->Eff_at_r = 0x2BC;
    pEm->Atd[0].Ofs_y = 0;
    pEm->Atd[0].Ofs_z = 0;
    pEm->Atd[0].At_w = 0x250;

    pEm->Atd[0].At_h = 0x258;
    pEm->Atd[0].At_d = 0x250;
    pEm->Atd[0].D = 1000;
    pEm->Atd[0].W = 1000;

    pEm->Atd[1].Ofs_x = -0x60;
    pEm->Atd[1].Ofs_y = -0x180;
    pEm->Atd[1].Ofs_z = 0;
    pEm->Atd[1].W = 0x180;
    pEm->Atd[1].At_w = 0x180;
    pEm->Atd[1].At_h = 0x180;
    pEm->Atd[1].D = 0x180;
    pEm->Atd[1].At_d = 0x180;
}

static VOID Em24_Atd_set_2(ENEMY_WORK* pEm)
{
    pEm->nOba = 3;

    pEm->Atd[0].Ofs_x = 0x2A0;
    pEm->Atd[0].Ofs_y = -200;
    pEm->Eff_at_r = 0x1E4;
    pEm->Atd[0].Ofs_z = 0;
    pEm->Atd[0].W = 0x180;
    pEm->Atd[0].At_w = 0x180;

    pEm->Atd[0].At_h = 0x258;
    pEm->Atd[0].D = 0x180;
    pEm->Atd[0].At_d = 0x180;

    pEm->Atd[1].Ofs_x = -0x60;
    pEm->Atd[1].Ofs_y = -0x180;
    pEm->Atd[1].Ofs_z = 0;
    pEm->Atd[1].W = 0x180;
    pEm->Atd[1].At_w = 0x180;
    pEm->Atd[1].At_h = 0x180;
    pEm->Atd[1].D = 0x180;
    pEm->Atd[1].At_d = 0x180;

    pEm->Atd[2].Ofs_x = 0x400;
    pEm->Atd[2].Ofs_y = 0x70;
    pEm->Atd[2].Ofs_z = 0;
    pEm->Atd[2].W = 0x380;
    pEm->Atd[2].At_w = 0x380;
    pEm->Atd[2].At_h = 0x180;
    pEm->Atd[2].D = 0x380;
    pEm->Atd[2].At_d = 0x380;
}

static VOID Em24_Foot_set(ENEMY_WORK* pEm, ULONG Foot_no)
{
    register PARTS_W* pP_ptr;  // root part, then the foot's last joint
    MATRIX M;                  // accumulated root-to-foot matrix

    pP_ptr = pEm->pSin_parts_ptr;

    RotMatrix((SVECTOR*)&pEm->Cdir_x, (MATRIX*)pEm->M);
    CompM((MATRIX*)pEm->M, (MATRIX*)pP_ptr->M, &M);

    pP_ptr += Foot_no * 4 + 16;
    CompM(&M, (MATRIX*)pP_ptr[-2].M, &M);
    CompM(&M, (MATRIX*)pP_ptr[-1].M, &M);
    CompM(&M, (MATRIX*)pP_ptr->M, &M);

    pEm->Pos_x -= M.t[0] - pP_ptr->Workm.t[0];
    pEm->Pos_z -= M.t[2] - pP_ptr->Workm.t[2];
}

static INT Blood_move(ENEMY_WORK* pEm, WEP_BLOOD* pWb, ULONG Front_flg)
{
    register UCHAR Bp_no;                                      // random row within the group
    register PARTS_W* pParts = (PARTS_W*)pEm->pSin_parts_ptr;  // model parts
    register BLOOD_DATA* pBd;                                  // chosen Blood_point_tbl row
    register ULONG No;                                         // effects left to spawn
    register ULONG Range;                                      // size of the row group, used as the mask Range - 1
    register ULONG Ofs;                                        // first Blood_point_tbl row of the group

    No = pWb->Num;
    Range = pWb->Range;
    if (Front_flg)
    {
        Ofs = pWb->Ofs_b;
    }
    else
    {
        Ofs = pWb->Ofs_f;
    }

    while (No)
    {
        No--;
        Bp_no = Rnd() & (Range - 1);
        pBd = &Blood_point_tbl[Ofs + Bp_no];

        EspCallT(pWb->Id, pWb->Type, pWb->Zoom, 0, &pParts[pBd->Parts_no].Workm, pBd);
    }

    EF->Dm_eff_rtn = 0;
    switch (EF->Wep_no)
    {
    case ITEM_01:
    case ITEM_02:
    case ITEM_03:
    case ITEM_04:
    case ITEM_05:
    case ITEM_06:
    case ITEM_07:
    case ITEM_08:
    case ITEM_09:
    case ITEM_12:
    case ITEM_13:
    case ITEM_15:
    case ITEM_18:
        break;
    case ITEM_11:
        if ((UCHAR)pParts->Poly_rgb != 0x48)
        {
            Color_chg(pEm, 0x16, 0x58, 0x58, 0x58);
        }
        break;

    case ITEM_14:
        Dm_eff_spark(pEm);

    case ITEM_10: case ITEM_16: case ITEM_17: case ITEM_19:
        Color_chg(pEm, 0x16, 0x48, 0x48, 0x48);
        break;
    }
}

static VOID Dm_eff_spark(ENEMY_WORK* pEm)
{
    register PARTS_W* pParts = (PARTS_W*)pEm->pSin_parts_ptr;  // model parts
    register MATRIX* pMat;                                     // world matrix of the spark's part
    static DM_ESP2* pEsp2;                                     // cursor into Spark_tbl, kept between calls
    ULONG has_next;                                            // Next_flg bit 0 of the current point

    if (EF->Dm_eff_rtn == 0)
    {
        pEsp2 = Spark_tbl;
        EF->Dm_eff_func = Dm_eff_spark;
        EF->Dm_eff_rtn++;
        return;
    }

    do
    {
        if (!(pEsp2->Next_flg & 2))
        {
            pMat = &pParts[pEsp2->Parts].Workm;
            EspCall(0x06, 0, 0, Rnd() * 2 + ONE, 0, pMat, pEsp2);
        }
        has_next = pEsp2->Next_flg & 1;

        pEsp2++;
    }
    while (has_next);
    if (EF->Dm_eff_rtn == 16)
    {
        EF->Dm_eff_func = 0;
    }
    EF->Dm_eff_rtn++;
}

static VOID Gunarea_chg(ENEMY_WORK* pEm, ULONG Id)
{
    switch (Id)
    {
    case 0:
        pEm->Be_flg = (pEm->Be_flg & ~EM_BE_HIT_PART_MASK) | EM_BE_HIT_PART2;
        break;
    case 1:
        pEm->Be_flg = (pEm->Be_flg & ~EM_BE_HIT_PART_MASK) | (EM_BE_HIT_PART1 | EM_BE_HIT_PART2);
        break;
    case 2:
        pEm->Be_flg = (pEm->Be_flg & ~EM_BE_HIT_PART_MASK) | EM_BE_HIT_PART1;
        break;
    case 3:
        pEm->Be_flg = (pEm->Be_flg & ~EM_BE_HIT_PART_MASK) | (EM_BE_HIT_PART0 | EM_BE_HIT_PART1);
        break;
    case 4:
        if (G.Player.Type == ITEM_07 || G.Player.Type == ITEM_08)
        {
            pEm->Be_flg = (pEm->Be_flg & ~EM_BE_HIT_PART_MASK) | (EM_BE_HIT_PART0 | EM_BE_HIT_PART1);
        }
        else
        {
            pEm->Be_flg = (pEm->Be_flg & ~EM_BE_HIT_PART_MASK) | EM_BE_HIT_PART0;
        }
        break;
    case 5:
        pEm->Be_flg &= ~EM_BE_HIT_PART_MASK;
        break;
    }
}

static VOID Color_chg(ENEMY_WORK* pEm, ULONG Num, ULONG r, ULONG g, ULONG b)
{
    register PARTS_W* pParts = (PARTS_W*)pEm->pSin_parts_ptr;  // model parts
    register ULONG i;

    for (i = 0; i < Num; i++)
    {
        pParts[i].Poly_rgb = (pParts[i].Poly_rgb & 0xFF000000) | (b << 16 | g << 8 | r);
    }
}

static ULONG Em24_Wall_escape(ENEMY_WORK* pEm, SHORT Spd, ULONG Flg)
{
    SVECTOR Ck_pos = { 1800, 0, 0, 0 };  // probe offset 1800 ahead, rotated by the super matrix
    VECTOR Vec;                          // world XZ position of the probe

    Rot_vector_super(pEm->Cdir_y, (MATRIX*)pEm->pSuper, &Ck_pos, &Ck_pos);

    Vec.vx = pEm->Pos_x + Ck_pos.vx;
    Vec.vz = pEm->Pos_z + Ck_pos.vz;
    Sca_ck_hit(&Vec, 400, 1 << pEm->nFloor, SCA_EM);

    if (G.pSca_hit_data[0])
    {
        register LONG Dir;   // wall direction from Sca_get_dir as an angle, plus 0x800
        register LONG Cdir;  // heading minus Dir; only zero or nonzero is used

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

static VOID Em24_set_cut_ck(ENEMY_WORK* pEm)
{
    register ULONG i = 0;
    register PARTS_W* pParts = pEm->pSin_parts_ptr;  // cursor over the 22 body parts (not the tongue)

    for (; i < 22; i++, pParts++)
    {
        pParts->Be_flg |= PARTS_BE_CUT_CK;
    }
}

static VOID Em24_no_br(ENEMY_WORK* pEm)
{}

static VOID Em24_mv00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    EF->Gun_area = 4;

    if (EF->pTarget = Em24_search_lv0(pEm))
    {
        switch (EF->Sence_lv)
        {
        case 1:
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM24_R1_ALERT, RNO_INIT);
            break;

        case 2:

            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM24_R1_SELECT, RNO_INIT);
            return;
        }
    }
    else
    {
        switch (pEm->Routine_2)
        {
        case RNO_INIT:
        case EM24_IDLE_LOOK_AGAIN:
            EF->Wall_at = 0;
            SetMove(pEm, 3, 0, 47);
            EF->Attribute |= EM24_ATTR_ATTACK_MOVE;
            pEm->Routine_3++;
            if (pEm->Routine_3 >= EM24_IDLE_LOOPS)
            {
                *(USHORT*)&pEm->Routine_2 = SetActorSubState(EM24_IDLE_WALK, RNO_INIT);
                goto walk;
            }
            pEm->Routine_2 = EM24_IDLE_LOOK;
        case EM24_IDLE_LOOK:
            Spd_get(pEm, Kan, Seq, JOINT_FWD);
            if (JointMove2(pEm, Kan, Seq, JOINT_FWD, 0x55))
            {
                pEm->Routine_2 = EM24_IDLE_LOOK_AGAIN;
            }
            Add_speedXZ(pEm, 0);
            break;

        case EM24_IDLE_LOOK_REV:
            pEm->Routine_2 += JointMove2(pEm, Kan, Seq, JOINT_REV, 0x400);
            break;
        walk:
            SetMove(pEm, 1, 0, 31);

        case EM24_IDLE_WALK:
            Em24_Wall_escape(pEm, 0xC, 0);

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

static VOID Em24_mv02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, 2, 0, 15);
        EF->Attribute &= ~EM24_ATTR_ATTACK_MOVE;
        EF->Gun_area = 3;
        pEm->Routine_2 = EM24_CREEP_MOVE;
    case EM24_CREEP_MOVE:
        Goto00(pEm, EF->pTarget->Pos_x, EF->pTarget->Pos_z, 0x60);
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        pEm->Spd_x /= 4;
        pEm->Spd_z /= 4;
        pEm->Routine_2 += JointMove2(pEm, Kan, Seq, JOINT_FWD, 0x100);
        Add_speedXYZsuper(pEm, 0, 0);
        break;

    case EM24_CREEP_STOP:
        SetMove(pEm, 4, 0, 15);
        *(USHORT*)&pEm->Routine_2 = SetActorSubState(EM24_CREEP_HOLD, RNO_INIT);
    case EM24_CREEP_HOLD:
        pEm->Routine_3++;
        JointMove2(pEm, Kan, Seq, JOINT_FWD, 0x100);
        if (pEm->Routine_3 >= EM24_CREEP_HOLD_END)
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM24_R1_SELECT, RNO_INIT);
        }
    }
}

static VOID Em24_mv03(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, 6, 0, 15);
        EF->Attribute |= EM24_ATTR_ATTACK_MOVE;
        EF->Gun_area = 4;
        pEm->Routine_2++;
    case EM24_REAR_PLAY:
        if (EF->pTarget)
        {
            Goto00(pEm, EF->pTarget->Pos_x, EF->pTarget->Pos_z, 0x20);
        }
        if (JointMove2(pEm, Kan, Seq, JOINT_REV, 0x100))
        {
            EF->Attribute &= ~EM24_ATTR_ATTACK_MOVE;
            EF->Gun_area = 3;
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM24_R1_BACKOFF, RNO_INIT);
        }
    }
}

static VOID Em24_mv04(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, 5, 0, 15);
        EF->Attribute |= EM24_ATTR_ATTACK_MOVE;
        EF->Gun_area = 4;
        pEm->Routine_2++;
    case EM24_SETTLE_PLAY:
        if (JointMove2(pEm, Kan, Seq, JOINT_FWD, 0x100))
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM24_R1_IDLE, RNO_INIT);
        }
    }
}

static VOID Em24_mv05(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register SHORT Add_dir_y;  // Goto00_ck heading step added to Cdir_y; unset on the mv13 path

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        if (!EF->pTarget)
        {
            SetMove(pEm, 4, 0, 15);
            EF->Attribute &= ~EM24_ATTR_ATTACK_MOVE;
            EF->Gun_area = 3;
            pEm->Routine_2 = EM24_BACKOFF_WAIT;
        }
        else
        {
            SetMove(pEm, 2, 0, 15);
            EF->Attribute &= ~EM24_ATTR_ATTACK_MOVE;
            EF->Gun_area = 3;
            pEm->Routine_2 = EM24_BACKOFF_STEP;
            goto rot;
        }

    case EM24_BACKOFF_WAIT:
        EF->pTarget = Em24_search_lv0(pEm);
        pEm->Routine_3++;

        JointMove2(pEm, Kan, Seq, JOINT_FWD, 0x100);

        if (EF->pTarget)
        {
            SetMove(pEm, 2, 0, 15);
            pEm->Routine_2 = EM24_BACKOFF_STEP;
        }
        else
        {
            if (pEm->Routine_3 >= EM24_BACKOFF_WAIT_END)
            {
                *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM24_R1_SETTLE, RNO_INIT);
                SetMove(pEm, 2, 0, 15);
            }

            break;
        }
    case EM24_BACKOFF_STEP:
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
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM24_R1_CHASE, RNO_INIT);
        }

        JointMove2(pEm, Kan, Seq, JOINT_FWD, 0x100);

        if (!Add_dir_y)
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM24_R1_CREEP, RNO_INIT);
        }

        if (pEm->Routine_3 > EM24_BACKOFF_STEP_MAX)
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM24_R1_BACKOFF, RNO_INIT);
        }
    }
}

static VOID Em24_mv06(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, 1, 0, 15);
        EF->Attribute |= EM24_ATTR_ATTACK_MOVE;
        EF->Gun_area = 4;
        pEm->Routine_2++;
    case EM24_WALKBACK_STEP:

        if (!EF->At_cnt && pEm->L_pl < 2000)
        {
            if (Goto00_ck(pEm, EF->pTarget->Pos_x, EF->pTarget->Pos_z, 0x300))
            {
                *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM24_R1_CREEP, RNO_INIT);
            }
            else
            {
                *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM24_R1_CLAW, RNO_INIT);
            }
            break;
        }

        Spd_get(pEm, Kan, Seq, JOINT_REV);

        Add_speedXZ(pEm, 0);

        JointMove2(pEm, Kan, Seq, JOINT_REV, 0x100);
        if (pEm->Move_cnt == 0x2E)
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM24_R1_SELECT, RNO_INIT);
        }
    }
}

static VOID Em24_mv08(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    SHORT Hit;  // Goto00_ck facing check, then the Pl_life_down result

    SVECTOR Tmp_Svec = { 200, 0, 0, 0 };                 // offset of the tongue effect from the mouth part
    register PARTS_W* pParts = &pEm->pSin_parts_ptr[9];  // mouth part

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        pEm->Routine_3 = RNO_INIT;
        if (!(EF->Attribute & EM24_ATTR_ATTACK_MOVE))
        {
            pEm->Routine_2++;
        }
        else
        {
            Goto00(pEm, EF->pTarget->Pos_x, EF->pTarget->Pos_z, 0x10);
            pEm->Routine_2 += Mot_play2(pEm, 6, 0xF, JOINT_REV);
            break;
        }
    case EM24_TONGUE_READY:
        if (Tongue_flg)
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM24_R1_SELECT, RNO_INIT);
            break;
        }
        Tongue_flg = pEm->Work_no;
        EF->Tongue_Rno = 1;
        SetMove(pEm, 7, 0, 3);
        EF->Attribute &= ~EM24_ATTR_ATTACK_MOVE;
        EF->Gun_area = 3;
        pEm->Timer0 = 0;  // set once the tongue has hit
        *(USHORT*)&pEm->Routine_2 = SetActorSubState(EM24_TONGUE_LASH, RNO_INIT);

    case EM24_TONGUE_LASH:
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
    case EM24_TONGUE_RETRACT:
        if (!EF->Tongue_Rno)
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM24_R1_SELECT, RNO_INIT);
        }
    }

    pEm->Routine_3++;
    if (pEm->Routine_3 >= EM24_TONGUE_HIT_FIRST && pEm->Routine_3 < EM24_TONGUE_HIT_END && !pEm->Timer0)
    {
        if (!EF->pTarget->Damage_cnt)
        {
            Hit = Goto00_ck(pEm, EF->pTarget->Pos_x, EF->pTarget->Pos_z, 0x100);

            if (!Hit && pEm->L_pl < Tongue_hit_l[pEm->Routine_3 - EM24_TONGUE_REACH_BASE])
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

static VOID Em24_mv09(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    SHORT Hit;  // Goto00_ck facing check, then the Pl_life_down result

    register PARTS_W* pParts = &pEm->pSin_parts_ptr[13];  // part 13, origin of the blood effect

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        pEm->Routine_3 = RNO_INIT;
        if (EF->Attribute & EM24_ATTR_ATTACK_MOVE)
        {
            pEm->Routine_2++;
        }
        else
        {
            pEm->Routine_2 += Mot_play2(pEm, 6, 0xF, JOINT_FWD);
            break;
        }
    case EM24_CLAW_START:
        SetMove(pEm, 15, 0, 3);
        EF->Attribute |= EM24_ATTR_ATTACK_MOVE;
        EF->Gun_area = 4;
        pEm->Routine_2++;
        pEm->Timer0 = 0;
    case EM24_CLAW_STRIKE:
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        Goto00(pEm, EF->pTarget->Pos_x, EF->pTarget->Pos_z, 8);
        if (JointMove2(pEm, Kan, Seq, JOINT_FWD, 0x400))
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM24_R1_SELECT, RNO_INIT);
        }

        Add_speedXZ(pEm, 0);
        pEm->Routine_3++;

        if (!EF->pTarget->Damage_cnt && !pEm->Timer0)
        {
            if (pEm->Routine_3 >= EM24_CLAW_HIT_FIRST && pEm->Routine_3 < EM24_CLAW_HIT_END)
            {
                Hit = Goto00_ck(pEm, EF->pTarget->Pos_x, EF->pTarget->Pos_z, 0x154);
                if (!Hit && pEm->L_pl < 2800 && EF->pTarget->Life >= 0)
                {
                    SVECTOR Bpos;  // blood effect position: part 13 origin, 200 units lower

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

static VOID Em24_mv0c(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, 6, 5, 3);
        EF->Attribute |= EM24_ATTR_ATTACK_MOVE;
        EF->Gun_area = 4;
        *(USHORT*)&pEm->Routine_2 = SetActorSubState(EM24_STALK_RISE, RNO_INIT);
    case EM24_STALK_RISE:
        if (JointMove2(pEm, Kan, Seq, JOINT_FWD, 0x400))
        {
            SetMove(pEm, 0, 0, 0);
            *(USHORT*)&pEm->Routine_2 = SetActorSubState(EM24_STALK_WALK, RNO_INIT);
        }
        Goto00(pEm, EF->pTarget->Pos_x, EF->pTarget->Pos_z, 0x40);
        break;
    case EM24_STALK_WALK:
        if (pEm->L_pl < 2500)
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM24_R1_SELECT, RNO_INIT);
        }

        Goto00(pEm, EF->pTarget->Pos_x, EF->pTarget->Pos_z, 0x40);

        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        if (JointMove2(pEm, Kan, Seq, JOINT_FWD, ONE))
        {
            if (pEm->L_pl > 8000)
            {
                EF->Sence_lv = 1;
                *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM24_R1_IDLE, RNO_INIT);
                break;
            }

            if (pEm->L_pl < 2000)
            {
                *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM24_R1_SELECT, RNO_INIT);
            }
            else
            {
                if (!(Rnd() & 3))
                {
                    SetMove(pEm, 0, 0, 0);
                }
                *(USHORT*)&pEm->Routine_2 = SetActorSubState(EM24_STALK_WALK, RNO_INIT);
            }
        }
        Add_speedXYZsuper(pEm, 0, 0);
        break;
    case EM24_STALK_PAUSE:
        pEm->Routine_3++;
        if (pEm->Routine_3 >= EM24_STALK_PAUSE_END)
        {
            SetMove(pEm, 0, 0, 0);
            *(USHORT*)&pEm->Routine_2 = SetActorSubState(EM24_STALK_WALK, RNO_INIT);
        }
    }
}

static VOID Em24_mv0e(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, 4, 0, 15);
        EF->Attribute &= ~EM24_ATTR_ATTACK_MOVE;
        EF->Gun_area = 3;
        *(USHORT*)&pEm->Routine_2 = SetActorSubState(EM24_ALERT_FIRST, RNO_INIT);
        pEm->Timer0 = 0;
    case EM24_ALERT_FIRST:
        if (JointMove2(pEm, Kan, Seq, JOINT_FWD, 0x100))
        {
            SetMove(pEm, 4, 0, 3);
            pEm->Routine_2++;
        }
        break;
    case EM24_ALERT_SECOND:
        if (JointMove2(pEm, Kan, Seq, JOINT_FWD, 0x400))
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM24_R1_SETTLE, RNO_INIT);
        }
    }

    pEm->Routine_3++;
    if (pEm->Routine_3 >= EM24_ALERT_SEARCH_FRAME)
    {
        if (EF->pTarget = Em24_search_lv1(pEm))
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM24_R1_SELECT, RNO_INIT);
        }
    }
}

static VOID Em24_mv13(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        EF->Attribute |= EM24_ATTR_ATTACK_MOVE;
        EF->Gun_area = 4;
        SetMove(pEm, 1, 0, 15);
        pEm->Routine_2++;
    case EM24_CHASE_STEP:
        Goto00(pEm, EF->pTarget->Pos_x, EF->pTarget->Pos_z, 0x10);
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        Add_speedXZ(pEm, 0);
        if (JointMove2(pEm, Kan, Seq, JOINT_FWD, 0x100))
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM24_R1_SELECT, RNO_INIT);
        }

        if (pEm->L_pl > 4000)
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM24_R1_WALK, RNO_INIT);
        }
        else

        if (!EF->At_cnt && pEm->L_pl < 2000)
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM24_R1_CLAW, RNO_INIT);
        }
    }
}

static VOID Em24_mv14(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        EF->Attribute |= EM24_ATTR_ATTACK_MOVE;
        EF->Gun_area = 4;
        SetMove(pEm, 22, 0, 15);
        pEm->Timer0 = 0;
        pEm->Timer1 = 0;
        EF->Wall_at = 0;
        pEm->Routine_2++;
    case EM24_WALK_STEP:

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
                Em24_Wall_escape(pEm, 50, 0);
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
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM24_R1_IDLE, RNO_INIT);
        }

        else
        if (pEm->L_pl < 2200)
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM24_R1_SELECT, RNO_INIT);
        }
    }
}

static VOID Em24_mv17(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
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
        EF->Attribute |= EM24_ATTR_ATTACK_MOVE;
        pEm->Type |= EM_TYPE_SCE_FLG;
        pEm->Routine_2++;
    case EM24_DROP_WAIT:
        if (pEm->Sce_free0)
        {
            EF->Gun_area = 5;
            SetMove(pEm, 12, 0, 0);
            pEm->Timer0 = -1;
            pEm->Type &= ~EM_TYPE_SCE_FLG;
            pEm->Routine_2++;
        }
        break;
    case EM24_DROP_FALL:
        pEm->Spd_y += 0x48;
        pEm->Pos_y += pEm->Spd_y;
        if (JointMove2(pEm, Kan, Seq, JOINT_FWD, ONE))
        {
            SetMove(pEm, 13, 0, 0);
            pEm->Routine_2++;
        }
        break;
    case EM24_DROP_DETACH:
        {
            SVECTOR Ck_pos = { 2200, 0, 0, 0 };  // probe offset 2200 ahead, rotated by the super matrix

            pEm->Pos_y += 0xA8C;
            Rot_vector_super(pEm->Cdir_y, (MATRIX*)pEm->pSuper, &Ck_pos, &Ck_pos);
            G.pEm->Cdir_y = (Direction_ck(0, 0, Ck_pos.vx, Ck_pos.vz) + 0x100) & 0xC00;
            Em_init_super(pEm);
            pEm->Routine_2++;
        }
    case EM24_DROP_TO_FLOOR:
        pEm->Spd_y += 0x48;
        pEm->Pos_y += pEm->Spd_y;
        SetMove(pEm, 13, 0, 0);
        JointMove2(pEm, Kan, Seq, JOINT_FWD, ONE);
        if (pEm->Pos_y + pEm->Spd_y + 0x48 >= 0)
        {
            SetMove(pEm, 13, 0, 0);
            pEm->Routine_2++;
        }
        break;
    case EM24_DROP_LAND:
        EF->Gun_area = 4;
        pEm->Pos_y = 0;
        if (JointMove2(pEm, Kan, Seq, JOINT_FWD, ONE))
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM24_R1_IDLE, RNO_INIT);
        }
    }
    pEm->Timer0++;
}

VOID EM_MAIN(ENEMY_WORK* pEm)
{
    register PARTS_W* pParts = (PARTS_W*)pEm->pSin_parts_ptr;  // model parts
    VECTOR Vec;                                                // world position of part 0, the hit box anchor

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

    Em24_routine_0[pEm->Routine_0](pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr);

    Gunarea_chg(pEm, EF->Gun_area);

    if (Add_dir.vx || Add_dir.vy || Add_dir.vz)
    {
        Rot_add_matrix(&pEm->Pos_x, &pEm->Super_vector, &pEm->Super_matrix, &Add_dir);

        pEm->Super_vector.vx = (pEm->Super_vector.vx + 0x40) & ~0x7F;
        pEm->Super_vector.vy = (pEm->Super_vector.vy + 0x40) & ~0x7F;
        pEm->Super_vector.vz = (pEm->Super_vector.vz + 0x40) & ~0x7F;
        RotMatrix(&pEm->Super_vector, (MATRIX*)pEm->pSuper);
    }

    Em24_tongue_move(pEm);

    if (!(EF->Attribute & EM24_ATTR_MUTE_SEQ_SOUND))
    {
        Em_seq_sound(pEm);
    }

    if (EF->Dm_eff_func)
    {
        EF->Dm_eff_func(pEm);
    }

    {
        register ENEMY_WORK* pEm2;   // other enemy
        register ENEMY_WORK** ppEm;  // cursor over G.pEnemy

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
        VECTOR Pos;  // part 1 position shifted by Sca_ofs along the heading

        SVECTOR Svec = { EF->Sca_ofs, 0, 0 };  // Sca_ofs rotated by Cdir_y

        Rot_vector(pEm->Cdir_y, &Svec, &Svec);
        Pos.vx = pParts[1].Workm.t[0] + Svec.vx;
        Pos.vy = pParts[1].Workm.t[1] + Svec.vy;
        Pos.vz = pParts[1].Workm.t[2] + Svec.vz;

        Oba_set_ofs(pEm, &Pos);

        if (EF->Attribute & EM24_ATTR_SCA_RESYNC)
        {
            EF->Attribute &= ~EM24_ATTR_SCA_RESYNC;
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

static VOID Em24_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    PARTS_W* pP;  // part being set up: neck (8), tongue (22), then parts 0 and 1

    SetMove(pEm, 1, 0, 0);
    JointMove(pEm, Kan, Seq, JOINT_FWD, ONE);
    G.pPldamage_Em[20] = EM_PLDM;
    pEm->Be_flg |= EM_BE_HIT_PART_MASK;

    pEm->Damage_flg = 0;
    pEm->Damage_cnt = DAMAGE_CNT_NONE;
    pEm->Sce_flg = SCE_FLG_CLEAR;
    pEm->Down_cnt = 0;

    if (SysFlag(SYS_WESTERN_VER))
    {
        if (SysFlag(SYS_EASY_MODE))
        {
            pEm->Life = Em24_life[Rnd() & 0xF];
            if (Flg_ck(G.SaveData.Common_flg, COMMON_FLG_164))
            {
                pEm->Life -= 40;
            }
        }
        else
        {
            pEm->Life = Em24_life_alt[Rnd() & 0xF];
            if (Flg_ck(G.SaveData.Common_flg, COMMON_FLG_164))
            {
                pEm->Life -= 30;
            }
        }
    }
    else
    {
        if (SysFlag(SYS_EASY_MODE))
        {
            pEm->Life = Em24_life_easy[Rnd() & 0xF];
            if (Flg_ck(G.SaveData.Common_flg, COMMON_FLG_164))
            {
                pEm->Life -= 40;
            }
        }
        else
        {
            pEm->Life = Em24_life_alt_easy[Rnd() & 0xF];
            if (Flg_ck(G.SaveData.Common_flg, COMMON_FLG_164))
            {
                pEm->Life -= 30;
            }
        }
    }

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

    pEm->Super_vector.vx = pEm->Super_vector.vy = pEm->Super_vector.vz = 0;
    pEm->Super_matrix = GsIDMATRIX;

    EF->pTarget = (ENEMY_WORK*)&G.Player;

    pEm->Sce_free3 = pEm->Sce_free2 = pEm->Sce_free1 = pEm->Sce_free0 = 0;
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

    *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM24_R1_IDLE, RNO_INIT);
    pEm->Routine_1 = Normal_type_set[pEm->Type & EM_TYPE_RTN_MASK];

    Add_dir.vx = Add_dir.vy = Add_dir.vz = 0;
    switch ((pEm->Type >> EM_TYPE_PLACE_SHIFT) & EM_TYPE_PLACE_MASK)
    {
    case EM_TYPE_PLACE_FLOOR:

        Em24_Atd_set_1(pEm);
        break;
    case EM_TYPE_PLACE_WALL0:
        Add_dir.vz = ANGLE_90;
        pEm->Timer3 = 0;
        pEm->Be_flg |= SC_AT;
        Em24_Atd_set_2(pEm);
        break;
    case EM_TYPE_PLACE_WALL2:
        Add_dir.vz = -ANGLE_90;
        pEm->Timer3 = 2;
        Em24_Atd_set_2(pEm);
        pEm->Be_flg |= SC_AT;
        break;
    case EM_TYPE_PLACE_WALL3:
        Add_dir.vx = -ANGLE_90;
        pEm->Timer3 = 3;
        Em24_Atd_set_2(pEm);
        pEm->Be_flg |= SC_AT;
        break;
    case EM_TYPE_PLACE_WALL1:
        Add_dir.vx = ANGLE_90;
        pEm->Timer3 = 1;
        Em24_Atd_set_2(pEm);
        pEm->Be_flg |= SC_AT;
        break;
    case EM_TYPE_PLACE_CEILING:
        Add_dir.vx = ANGLE_180;
        Add_dir.vy = ANGLE_180;
        Em24_Atd_set_1(pEm);
        break;
    }

    pEm->Be_flg &= ~EM_BE_HIT_PART_MASK;
    pEm->Be_flg |= (EM_BE_HIT_PART0 | EM_BE_HIT_PART1);

    Kage_work_set((ULONG*)&pEm->pKage_work, 0, EF->Kage_x | (EF->Kage_z << 16), 0, (VECTOR*)pEm->pSin_parts_ptr[2].Workm.t);

    ((KAGE_WORK*)pEm->pKage_work)->Off_x = 250;

    pP = &pEm->pSin_parts_ptr[0];  // parts 0 and 1 start at Pos
    pP->Workm.t[0] = pEm->Pos_x;
    pP->Workm.t[1] = pEm->Pos_y;
    pP->Workm.t[2] = pEm->Pos_z;
    pP = &pEm->pSin_parts_ptr[1];
    pP->Workm.t[0] = pEm->Pos_x;
    pP->Workm.t[1] = pEm->Pos_y;
    pP->Workm.t[2] = pEm->Pos_z;

    pEm->pTbefore_func = Shadow_move;
}

static VOID Em24_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Em24_mv[pEm->Routine_1](pEm, Kan, Seq);
}

static VOID Em24_mv0a(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register LONG Dir;                  // Get_dir_pl angle; the bite lands for -199..711
    SVECTOR Unused = { 0, 400, 0, 0 };  // never read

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
        if (!(EF->Attribute & EM24_ATTR_ATTACK_MOVE))
        {
            pEm->Routine_2 = EM24_LEAP_TAKEOFF;
            goto jump;
        }
        SetMove(pEm, 6, 0, 3);
        pEm->Routine_2++;
    case EM24_LEAP_CROUCH:
        pEm->Routine_2 += JointMove2(pEm, Kan, Seq, JOINT_REV, 0x400);
        break;
    case EM24_LEAP_TAKEOFF:
    jump:
        EF->Gun_area = 3;
        EF->Spd_x_add = -10;
        EF->Spd_y_add = 0;
        EF->Attribute &= ~EM24_ATTR_ATTACK_MOVE;
        Snd_se_enem(8, pEm);
        pEm->Routine_2++;
    case EM24_LEAP_AIM:
        pEm->Routine_2 += Mot_play2(pEm, 0x17, 0, JOINT_FWD);
        Goto00(pEm, EF->pTarget->Pos_x, EF->pTarget->Pos_z, 6);
        break;
    case EM24_LEAP_LAUNCH:
        pEm->Spd_x = 550;
        pEm->Spd_y = -245;
        EF->Spd_x_add = -8;
        EF->Spd_y_add = 35;
        pEm->Pos_y -= 0x72F;
        EF->Attribute |= EM24_ATTR_LEAP_FALLING;
        pEm->Routine_2++;
    case EM24_LEAP_FLIGHT:
        pEm->Routine_2 += Mot_play2(pEm, 0x18, 0, JOINT_FWD);
        Goto00(pEm, EF->pTarget->Pos_x, EF->pTarget->Pos_z, 0x20);

        if (!EF->pTarget->Damage_cnt)
        {
            if (pEm->Move_cnt >= 11 && pEm->Move_cnt < 15)
            {
                Dir = Get_dir_pl(pEm);
                if (Dir >= -199 && Dir < 712 && pEm->L_pl < 2200 && !pEm->Timer0)
                {
                    EF->Dm_eff_func = Dm_eff_bite_blood;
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
    case EM24_LEAP_DESCEND:
        SetMove(pEm, 24, 28, 0);
        if (pEm->Pos_y <= EF->Ground_y - 0x60F)
        {
            break;
        }
        EF->Spd_x_add = -60;
        pEm->Spd_y = 0;
        EF->Spd_y_add = 0;
        pEm->Pos_y = EF->Ground_y;
        EF->Attribute &= ~EM24_ATTR_LEAP_FALLING;
        pEm->Routine_2++;
    case EM24_LEAP_LAND:
        if (Mot_play2(pEm, 0x19, 0, JOINT_FWD))
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM24_R1_SELECT, RNO_INIT);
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

static VOID Dm_eff_bite_blood(ENEMY_WORK* pEm)
{
    SVECTOR Pos[4] =    // blood effect offsets on the player, rotated in place by G.Player.Timer0 << 11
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

static VOID Em24_mv0b(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        EF->pSca_dat = 0;
        SetMove(pEm, 3, 0, 0);
        EF->Attribute |= EM24_ATTR_ATTACK_MOVE;
        EF->Gun_area = 0;
        pEm->Spd_y = 0;
        pEm->Routine_2++;
    case EM24_DROP_WAIT:
        JointMove2(pEm, Kan, Seq, JOINT_FWD, ONE);

        if ((pEm->Type & EM_TYPE_RTN_MASK) == TYPE_24_SCE_DROP)
        {  // scripted drop: wait for Sce_free0
            if (pEm->Sce_free0)
            {
                EF->Gun_area = 5;
                SetMove(pEm, 12, 0, 0);
                pEm->Timer0 = -1;
                pEm->Routine_2++;
            }
        }
        else if (EF->Sence_lv == 2 || (EF->pTarget = Em24_search_lv0(pEm)))
        {
            EF->Gun_area = 5;
            SetMove(pEm, 12, 0, 0);
            pEm->Timer0 = -1;
            pEm->Routine_2++;
        }
        break;
    case EM24_DROP_FALL:
        pEm->Spd_y += 0x48;
        pEm->Pos_y += pEm->Spd_y;
        if (JointMove2(pEm, Kan, Seq, JOINT_FWD, ONE))
        {
            pEm->Routine_2++;
            SetMove(pEm, 13, 0, 0);
        }
        break;
    case EM24_DROP_DETACH:
        {
            SVECTOR Ck_pos = { 2200, 0, 0, 0 };  // probe offset 2200 ahead, rotated by the super matrix

            pEm->Pos_y += 0xA8C;
            Rot_vector_super(pEm->Cdir_y, (MATRIX*)pEm->pSuper, &Ck_pos, &Ck_pos);
            G.pEm->Cdir_y = (Direction_ck(0, 0, Ck_pos.vx, Ck_pos.vz) + 0x100) & 0xC00;
            Em_init_super(pEm);
            pEm->Routine_2++;
        }
    case EM24_DROP_TO_FLOOR:
        pEm->Spd_y += 0x48;
        pEm->Pos_y += pEm->Spd_y;
        SetMove(pEm, 13, 0, 0);
        JointMove2(pEm, Kan, Seq, JOINT_FWD, ONE);

        if (pEm->Pos_y + pEm->Spd_y + 0x48 >= 0)
        {
            SetMove(pEm, 13, 0, 0);
            pEm->Routine_2++;
        }
        break;

    case EM24_DROP_LAND:
        EF->Gun_area = 4;
        pEm->Pos_y = 0;
        if (JointMove2(pEm, Kan, Seq, JOINT_FWD, ONE))
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM24_R1_IDLE, RNO_INIT);
        }
    }
    pEm->Timer0++;
}

static VOID Em24_mv0f(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register SHORT Dir;  // angle to the target off the heading, folded to 0..0x800, then its Branch band (0 ahead, 3 behind)

    if (EF->pTarget->Life < 0 || pEm->Routine_0 == EM_R0_DEAD)
    {
        *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM24_R1_ALERT, RNO_INIT);
        goto exit;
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
                if (!(Rnd() & 1))
                {
                    *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM24_R1_CLAW, RNO_INIT);
                    goto exit;
                }
            }
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM24_R1_WALK_BACK, RNO_INIT);
            goto exit;
        case BRANCH_BAND_1:
            if (!EF->At_cnt)
            {
                if (!(Rnd() & 3))
                {
                    *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM24_R1_CLAW, RNO_INIT);
                    goto exit;
                }
            }
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM24_R1_WALK_BACK, RNO_INIT);
            goto exit;
        case BRANCH_BAND_2:
        case BRANCH_BAND_3:
            if (!EF->At_cnt)
            {
                if (!(Rnd() & 3))
                {
                    *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM24_R1_CLAW, RNO_INIT);
                    goto exit;
                }
                *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM24_R1_CREEP, RNO_INIT);
                goto exit;
            }
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM24_R1_WALK_BACK, RNO_INIT);
            goto exit;
        }
        break;
    case BRANCH_BAND_1:
        switch (Dir)
        {
        case BRANCH_BAND_0:
            if (!EF->At_cnt)
            {
                *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM24_R1_TONGUE, RNO_INIT);
                goto exit;
            }
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM24_R1_CHASE, RNO_INIT);
            goto exit;
        case BRANCH_BAND_1:
            if (EF->At_cnt)
            {
                if (!(Rnd() & 1))
                {
                    *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM24_R1_CHASE, RNO_INIT);
                    goto exit;
                }
                *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM24_R1_WALK_BACK, RNO_INIT);
                goto exit;
            }
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM24_R1_TONGUE, RNO_INIT);
            goto exit;
        case BRANCH_BAND_2:
        case BRANCH_BAND_3:
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM24_R1_CREEP, RNO_INIT);
            goto exit;
        }
        break;
    case BRANCH_BAND_2:
        switch (Dir)
        {
        case BRANCH_BAND_0:
            if (!(EF->Attribute & EM24_ATTR_DISPATCH_LOCK))
            {
                if (Rnd() & 2)
                {
                    if ((Rnd() & 7) < 6)
                    {
                        *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM24_R1_LEAP, RNO_INIT);
                        goto exit;
                    }
                    *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM24_R1_TONGUE, RNO_INIT);
                    goto exit;
                }
            }
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM24_R1_CHASE, RNO_INIT);
            goto exit;
        case BRANCH_BAND_1:
            if (!(Rnd() & 3))
            {
                *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM24_R1_CREEP, RNO_INIT);
                goto exit;
            }
            if (Rnd() & 1)
            {
                if (EF->pTarget->Life <= 100)
                {
                    *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM24_R1_LEAP, RNO_INIT);
                    goto exit;
                }
            }
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM24_R1_CHASE, RNO_INIT);
            goto exit;
        case BRANCH_BAND_2:
        case BRANCH_BAND_3:
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM24_R1_WALK_BACK, RNO_INIT);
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
                if ((Rnd() & 7) < 5)
                {
                    *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM24_R1_LEAP, RNO_INIT);
                    goto exit;
                }
                *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM24_R1_WALK, RNO_INIT);
                goto exit;
            case BRANCH_BAND_3:
                *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM24_R1_STALK, RNO_INIT);
                goto exit;
            }
            break;
        }
        *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM24_R1_STALK, RNO_INIT);
    }

exit:
    if (pEm->Routine_1 != EM24_R1_SELECT)
    {
        Em24_mv[pEm->Routine_1](pEm, Kan, Seq);
    }

    EF->Attribute &= ~EM24_ATTR_DISPATCH_LOCK;
}

static VOID Em24_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (pEm->Routine_1 != EM24_R1_HIT_DONE)
    {
        EF->pTarget = (ENEMY_WORK*)&G.Player;
        EF->Wep_no = pEm->Routine_1;

        if (Tongue_flg == pEm->Work_no)
        {
            Tongue_flg = 0;
        }
        pEm->Routine_1 = EM24_R1_HIT_DONE;
        EF->Sence_lv = 2;
        Em24_damage_ck(pEm);
        if (pEm->Damage_no)
        {
            pEm->Be_flg &= ~(EM_BE_DYING | EM_BE_FALLING | SC_AT);
            EF->Attribute &= ~(EM24_ATTR_WALL_XZ_DONE | EM24_ATTR_WALL_Y_DONE | EM24_ATTR_DAMAGE_IMMUNE | 0x80 | EM24_ATTR_LEAP_FALLING);  // 0x80 is not used elsewhere
        }
    }

    Em24_dm[pEm->Damage_no](pEm, Kan, Seq);
}

static VOID Em24_damage_ck(ENEMY_WORK* pEm)
{
    register ULONG Dir;  // Cdir_ck: nonzero when the target's heading is within 0x400 of this enemy's

    if (!(EF->Attribute & EM24_ATTR_DAMAGE_IMMUNE))
    {
        if (EF->pSca_dat || pEm->Pos_y < pEm->Ground)
        {
            pEm->Damage_no = 5;
        }
        else
        {
            Dir = Cdir_ck(pEm, EF->pTarget);

            switch (EF->Wep_no)
            {
            case ITEM_05: case ITEM_06: case ITEM_07: case ITEM_08: case ITEM_09:  // state 4 or 3 by heading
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

static VOID Em24_damage_after_ck(ENEMY_WORK* pEm)
{
    if (pEm->L_pl < 2500)
    {
        if (!Goto00_ck(EF->pTarget, pEm->Pos_x, pEm->Pos_z, 0x140))
        {
            EF->Attribute |= EM24_ATTR_DISPATCH_LOCK;
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM24_R1_CHASE, RNO_INIT);
            return;
        }
        else
        {
            if (Rnd() & 1)
            {
                *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM24_R1_STALK, RNO_INIT);
            }
            else
            {
                *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM24_R1_SELECT, RNO_INIT);
            }
        }
    }
    else
    {
        if (!Goto00_ck(EF->pTarget, pEm->Pos_x, pEm->Pos_z, 0x1E0))
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM24_R1_WALK, RNO_INIT);
        }
        else
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM24_R1_STALK, RNO_INIT);
        }
    }
}

static VOID Em24_dm_no(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (pEm->Life >= 0)
    {
        *(ULONG*)&pEm->Routine_0 = pEm->Tmp_routine;
        Snd_se_enem(7, pEm);
        Blood_move(pEm, &Wep_blood_tbl[EF->Wep_no], 0);
        if (pEm->Routine_1 != EM24_R1_HIT_DONE)
        {
            EF->Attribute |= EM24_ATTR_DISPATCH_LOCK;
            Em24_mv[pEm->Routine_1](pEm, Kan, Seq);
            EF->Attribute &= ~EM24_ATTR_DISPATCH_LOCK;
        }
    }
    else
    {
        *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_DIE, RNO_INIT, RNO_INIT);
    }
}

static VOID Em24_dm_s(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    SVECTOR L_spd;  // knockback speed rotated by the target's heading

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
            EF->Attribute &= ~EM24_ATTR_ATTACK_MOVE;
            pEm->Routine_3 = EM24_HIT_SLIDE;

        case EM24_HIT_SLIDE:
            if (pEm->Spd_x > 0)
            {
                pEm->Spd_x -= 6;
            }
            Rot_vector(EF->pTarget->Cdir_y, (SVECTOR*)&pEm->Spd_x, &L_spd);
            pEm->Pos_x += L_spd.vx;
            pEm->Pos_z += L_spd.vz;
            pEm->Routine_3 += JointMove2(pEm, Kan, Seq, JOINT_FWD, 0x400);
            break;
        case EM24_HIT_END:
            if (pEm->Life >= 0)
            {
                Em24_damage_after_ck(pEm);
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
            EF->Attribute &= ~EM24_ATTR_ATTACK_MOVE;
            pEm->Routine_3 = EM24_HIT_SLIDE;

        case EM24_HIT_SLIDE:
            if (pEm->Spd_x > 0)
            {
                pEm->Spd_x -= 6;
            }
            Rot_vector(EF->pTarget->Cdir_y, (SVECTOR*)&pEm->Spd_x, &L_spd);
            pEm->Pos_x += L_spd.vx;
            pEm->Pos_z += L_spd.vz;
            pEm->Routine_3 += JointMove2(pEm, Kan, Seq, JOINT_FWD, 0x400);
            break;
        case EM24_HIT_END:
            if (pEm->Life >= 0)
            {
                Em24_damage_after_ck(pEm);
            }
            else
            {
                *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_DIE, RNO_INIT, RNO_INIT);
            }
        }
    }
}

static VOID Em24_dm_fall(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    SVECTOR L_spd;         // unused; reserves a stack slot
    register LONG Up_dir;  // Timer2's low byte, or 4 when unset; picks the fall motion
    UCHAR next_routine;    // Routine_3 + 1 of case 3, held across the Be_flg update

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
            SetMove(pEm, 17, 0, 0);
        }
        else
        {
            SetMove(pEm, 18, 0, 0);
        }

        EF->Attribute |= EM24_ATTR_ATTACK_MOVE;
        pEm->Routine_3 = EM24_FALL_DETACH_PLAY;
        pEm->Timer0 = 4;
        do
        {
        }
        while (0);    // scheduling barrier

        pEm->Routine_3 += JointMove2(pEm, Kan, Seq, JOINT_FWD, ONE);
        break;

    case EM24_FALL_DETACH:
        pEm->Pos_y += 0x4F5;
        pEm->Cdir_y = ((UCHAR)pEm->Timer2 << 10) - ANGLE_180;
        Em_init_super(pEm);
        pEm->Routine_3++;

    case EM24_FALL_DROP:
        SetMove(pEm, 19, 0, 0);
        JointMove2(pEm, Kan, Seq, JOINT_FWD, 0x400);

        if (pEm->Pos_y >= EF->Ground_y)
        {
            EF->pSca_dat = 0;
            Em24_Atd_set_1(pEm);

            // the do-while(0) wrappers are scheduling barriers
            next_routine = pEm->Routine_3 + 1;
            pEm->Be_flg &= ~SC_AT;
            SetMove(pEm, 19, 0, 0);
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
            while (0);    // scheduling barrier

            pEm->Routine_3 += JointMove2(pEm, Kan, Seq, JOINT_FWD, ONE);
        }
        break;
    case EM24_FALL_GETUP:
        if (pEm->Life < 0)
        {
            pEm->Damage_cnt &= ~DAMAGE_CNT_HOLD;
            EF->Gun_area = 3;
            pEm->Be_flg &= ~(EM_BE_FALLING | SC_AT);
            pEm->Routine_2++;
            break;
        }
        SetMove(pEm, 16, 0, 0);
        pEm->Routine_3++;
    case EM24_FALL_DETACH_PLAY: case EM24_FALL_LAND_PLAY: case EM24_FALL_GETUP_PLAY:
        pEm->Routine_3 += JointMove2(pEm, Kan, Seq, JOINT_FWD, ONE);
        break;
    case EM24_FALL_END:
        pEm->Damage_cnt &= ~DAMAGE_CNT_HOLD;
        EF->Gun_area = 3;
        pEm->Be_flg &= ~(EM_BE_FALLING | SC_AT);
        Em24_damage_after_ck(pEm);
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
        pEm->Pos_y = pEm->Ground;
    }
}

static VOID Em24_dm_lf(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    VECTOR TmpV1;  // unused; reserves a stack slot
    VECTOR TmpV2;  // unused; reserves a stack slot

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
        pEm->Timer0 = Rnd() & 0x11;  // random hold: the mask allows only 0, 1, 16 or 17

        pEm->Atd[2].Ofs_x = -0x2A0;
        pEm->Atd[2].Ofs_z = 0;

        SetMove(pEm, 9, 0, 0);
        EF->Attribute |= EM24_ATTR_ATTACK_MOVE;
        pEm->Routine_3 = EM24_KNOCK_FALL;
    case EM24_KNOCK_FALL:
        pEm->Routine_3 += JointMove2(pEm, Kan, Seq, JOINT_FWD, ONE);
        if (EF->Sca_ofs > -800)
        {
            EF->Sca_ofs -= 40;
        }

        EF->Gun_area = 3;
        pEm->Pos_x += pEm->Spd_x;
        pEm->Pos_z += pEm->Spd_z;
        break;

    case EM24_KNOCK_LIE:
        if (pEm->Life < 0)
        {
            pEm->Routine_2++;
            pEm->Routine_3 = RNO_INIT;
            break;
        }
        if (--pEm->Timer0 > 0)
        {
            break;  // holds for Timer0 frames
        }
        SetMove(pEm, 16, 0, 3);

        pEm->Timer0 = 0;
        pEm->Routine_3 = EM24_KNOCK_GETUP;
        break;
    case EM24_KNOCK_GETUP:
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
            Em24_damage_after_ck(pEm);
        }
        Add_speedXZ(pEm, 0);
    }
}

static VOID Em24_dm_lb(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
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
        EF->Attribute |= EM24_ATTR_ATTACK_MOVE;
        pEm->Routine_3 = EM24_KNOCK_FALL;
    case EM24_KNOCK_FALL:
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

    case EM24_KNOCK_LIE:
        if (pEm->Life < 0)
        {
            pEm->Routine_2++;
            pEm->Routine_3 = RNO_INIT;
            break;
        }
        SetMove(pEm, 5, 0, 15);
        EF->Attribute |= EM24_ATTR_ATTACK_MOVE;
        pEm->Routine_3 = EM24_KNOCK_GETUP;
    case EM24_KNOCK_GETUP:
        if (JointMove2(pEm, Kan, Seq, JOINT_REV, 0x100))
        {
            pEm->Damage_cnt &= ~DAMAGE_CNT_HOLD;
            EF->Gun_area = 3;
            Em24_damage_after_ck(pEm);
        }
    }
}

static VOID Em24_dm_flame(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    SVECTOR L_spd;  // knockback speed rotated by the target's heading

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
            EF->Attribute &= ~EM24_ATTR_ATTACK_MOVE;
            pEm->Routine_3 = EM24_HIT_SLIDE;

        case EM24_HIT_SLIDE:
            if (pEm->Spd_x > 0)
            {
                pEm->Spd_x -= 6;
            }
            Rot_vector(EF->pTarget->Cdir_y, (SVECTOR*)&pEm->Spd_x, &L_spd);
            pEm->Pos_x += L_spd.vx;
            pEm->Pos_z += L_spd.vz;
            pEm->Routine_3 += JointMove2(pEm, Kan, Seq, JOINT_FWD, 0x400);
            break;
        case EM24_HIT_END:
            if (pEm->Life >= 0)
            {
                Em24_damage_after_ck(pEm);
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
            EF->Attribute &= ~EM24_ATTR_ATTACK_MOVE;
            pEm->Routine_3 = EM24_HIT_SLIDE;

        case EM24_HIT_SLIDE:
            if (pEm->Spd_x > 0)
            {
                pEm->Spd_x -= 6;
            }
            Rot_vector(EF->pTarget->Cdir_y, (SVECTOR*)&pEm->Spd_x, &L_spd);
            pEm->Pos_x += L_spd.vx;
            pEm->Pos_z += L_spd.vz;
            pEm->Routine_3 += JointMove2(pEm, Kan, Seq, JOINT_FWD, 0x400);
            break;
        case EM24_HIT_END:
            if (pEm->Life >= 0)
            {
                Em24_damage_after_ck(pEm);
            }
            else
            {
                *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_DIE, RNO_INIT, RNO_INIT);
            }
        }
    }
}

static VOID Em24_dm_up(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    SVECTOR L_spd;  // unused; reserves a stack slot

    switch (pEm->Routine_3)
    {
    case RNO_INIT:
        pEm->Damage_cnt |= DAMAGE_CNT_HOLD;
        Snd_se_enem(7, pEm);
        Blood_move(pEm, &Wep_blood_tbl[EF->Wep_no], 0);
        SetMove(pEm, 19, 0, 0);
        pEm->Spd_y = pEm->Spd_x = pEm->Spd_z = 0;
        EF->Attribute |= EM24_ATTR_ATTACK_MOVE;
        pEm->Pos_y += 0x546;
        pEm->Routine_3++;
    case EM24_DROPHIT_FALL:
        JointMove2(pEm, Kan, Seq, JOINT_FWD, ONE);
        pEm->Move_cnt = 0;
        if (pEm->Pos_y < EF->Ground_y)
        {
            break;
        }
        EF->pSca_dat = 0;
        Em24_Atd_set_1(pEm);
        SetMove(pEm, 19, 0, 0);
        pEm->Be_flg &= ~SC_AT;
        pEm->Routine_3++;
    case EM24_DROPHIT_LAND:
        pEm->Routine_3 += JointMove2(pEm, Kan, Seq, JOINT_FWD, 0x400);
        break;
    case EM24_DROPHIT_GETUP:
        if (pEm->Life < 0)
        {
            pEm->Damage_cnt &= ~DAMAGE_CNT_HOLD;
            EF->Gun_area = 3;
            pEm->Be_flg &= ~(EM_BE_FALLING | SC_AT);
            pEm->Routine_2++;
            break;
        }
        SetMove(pEm, 16, 0, 0);
        pEm->Routine_3++;
    case EM24_DROPHIT_GETUP_PLAY:
        pEm->Routine_3 += JointMove2(pEm, Kan, Seq, JOINT_FWD, ONE);
        break;
    case EM24_DROPHIT_END:
        pEm->Damage_cnt &= ~DAMAGE_CNT_HOLD;
        EF->Gun_area = 3;
        pEm->Be_flg &= ~(EM_BE_FALLING | SC_AT);
        Em24_damage_after_ck(pEm);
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

static VOID Em24_die_ck(ENEMY_WORK* pEm)
{
    if (EF->pSca_dat || pEm->Pos_y < pEm->Ground)
    {
        pEm->Damage_no = 5;
    }
    else if (Cdir_ck(pEm, (ENEMY_WORK*)&G.Player))
    {
        pEm->Damage_no = 1;
    }
    else
    {
        pEm->Damage_no = 0;
    }
}

static VOID Em24_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (pEm->Routine_1 != EM24_R1_HIT_DONE)
    {
        EF->Wep_no = pEm->Routine_1;
        pEm->Routine_1 = EM24_R1_HIT_DONE;
        EF->pTarget = (ENEMY_WORK*)&G.Player;
        Em_dead_flg_on(pEm);
        Em24_set_cut_ck(pEm);
        Em24_die_ck(pEm);
    }

    Em24_die[pEm->Damage_no](pEm, Kan, Seq);
}

static VOID Em24_die_f(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        Tongue_flg = 0;
        Snd_se_enem(8, pEm);
        Blood_move(pEm, &Wep_blood_tbl[EF->Wep_no], 0);
        pEm->Be_flg |= EM_BE_DYING;
        pEm->Routine_2++;
    case EM24_DIEF_FALL:
        pEm->Routine_2 += Mot_play2_sp(pEm, 0x14, 0, JOINT_FWD);
        if (EF->Sca_ofs > -1000)
        {
            EF->Sca_ofs -= 50;
        }
        break;
    case EM24_DIEF_FALL_END:
        pEm->Routine_2++;
    case EM24_DIEF_SETTLE:
        if (Mot_play2(pEm, 0xB, 0xF, JOINT_FWD))
        {
            EF->Kage_Rno = 1;
            pEm->Routine_2++;
        }
        break;
    case EM24_DIEF_DONE:
    case EM24_DIEF_HOLD:
        break;
    }
}

static VOID Em24_die_b(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        Snd_se_enem(8, pEm);
        Blood_move(pEm, &Wep_blood_tbl[EF->Wep_no], 1);
        pEm->Be_flg |= EM_BE_DYING;
        pEm->Routine_2++;
    case EM24_DIEB_FALL:
        pEm->Routine_2 += Mot_play2_sp(pEm, 0x15, 0xF, JOINT_FWD);
        if (EF->Sca_ofs < -100)
        {
            EF->Sca_ofs += 25;
        }
        break;
    case EM24_DIEB_DONE:
        EF->Kage_Rno = 1;
        pEm->Routine_2++;
    }
}

static VOID Em24_die_wall_v(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        Em24_dm_up(pEm, Kan, Seq);
        break;
    case EM24_DIEW_SOUND:
        Snd_se_enem(8, pEm);
        pEm->Routine_2++;
        break;
    case EM24_DIEW_COLLAPSE:
        if (Mot_play2(pEm, 0xB, 0xF, JOINT_FWD))
        {
            EF->Kage_Rno = 1;
            pEm->Routine_2++;
        }
    }
}

VOID EM_PLDM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Em24_pldm_tbl[pEm->Routine_1](pEm, Kan, Seq);
}

static VOID Set_esp_w(ENEMY_WORK* pEm, ULONG Id, ULONG Type, ULONG Zoom, ULONG Cdir_y, ULONG Parts_no, SVECTOR* pSvec)
{
    register PARTS_W* pParts = pEm->pSin_parts_ptr;  // model parts
    SVECTOR Svec;                                    // pSvec in world space

    ApplyMatrixSV(&pParts[Parts_no].Workm, pSvec, &Svec);
    Svec.vx += pParts[Parts_no].Workm.t[0];
    Svec.vy += pParts[Parts_no].Workm.t[1];
    Svec.vz += pParts[Parts_no].Workm.t[2];
    EspCallT(Id, Type, Zoom, Cdir_y, &GsIDMATRIX, &Svec);
}

static VOID Set_esp_s(ENEMY_WORK* pEm, ULONG Id, ULONG Type, ULONG Zoom, ULONG Cdir_y, ULONG Parts_no, SVECTOR* pSvec)
{
    register PARTS_W* pParts = pEm->pSin_parts_ptr;  // model parts

    EspCallT(Id, Type, Zoom, Cdir_y, &pParts[Parts_no].Workm, pSvec);
}

static LONG Get_dir_pl(ENEMY_WORK* pEm)
{
    register SHORT Dir;  // angle from the enemy's heading to the player (-0x7FF..0x800)

    Dir = Direction_ck(pEm->Pos_x, pEm->Pos_z, G.Player.Pos_x, G.Player.Pos_z);
    Dir = (Dir - pEm->Cdir_y) & ANGLE_MASK;
    if (Dir > ANGLE_180)
    {
        Dir |= 0xF000;
    }

    return Dir;
}
