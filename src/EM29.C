/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\EM29.C
 */

#define EM_SUB_TU_RND_ALT_DECL   // enables declarations the headers below provide only under it
#include "EM29.H"
#include <LIBGS.H>
#include "EM_SUB.H"
#include "EM_SUB2.H"
#include "ESP.H"
#include "JOINT.H"
#include "MAIN.H"
#include "OBA.H"
#include "PAD.H"
#include "SCA.H"
#include "SCE1.H"
#include "SND.H"
#include "SUB.H"
#include "EM\EM_BE.H"
#include "FLAG\FLAG_STOP.H"
#include "FLAG\FLAG_SYSTEM.H"
#include "ITEM\ITEM.H"
#include "PL\PL_BE.H"
#include "PL\PL_ID.H"

#define EF  ((EM29_FREE*)&pEm->Free[1])   // enemy work variables, in the generic Free[] area

static ULONG Hold_info;      // bitmask of in-use hold-point slots
static ULONG Hold_num;       // roaches currently holding the player
static ULONG Critical_flg;   // set when a new hold kills the player
static ULONG Hold_time;      // +1 per holding roach per frame while 3 or more hold; 0 below that
static ULONG Em29_vib_cnt;   // frames since the player's death; at 160 the grab pulses stop

static HOLD_TBL Hold_tbl[32];         // grab points by target slot
static CODE_PTR Em29_routine_0[8];    // handlers by Routine_0
static CODE_PTR Em29_mv_br[5];        // branch checks by Routine_1
static CODE_PTR Em29_mv[5];           // movement handlers by Routine_1
static CODE_PTR Em29_die[2];          // death handlers by Damage_no

// large-motor power by Hold_num; [32] is the power after the player's death,
// decremented while [31] is nonzero (neither is used in LOCALE_JA_JP)
static ULONG Em29_vib_pow[33] =
{
    0,     // 0 //
    60,    // 1 //
    90,    // 2 //
    120,   // 3 //
    150,   // 4 //
    170,   // 5 //
    190,   // 6 //
    190,   // 7 //
    190,   // 8 //
    190,   // 9 //
    190,   // 10 //
    190,   // 11 //
    190,   // 12 //
    190,   // 13 //
    190,   // 14 //
    190,   // 15 //
    190,   // 16 //
    190,   // 17 //
    190,   // 18 //
    190,   // 19 //
    190,   // 20 //
    190,   // 21 //
    190,   // 22 //
    190,   // 23 //
    190,   // 24 //
    190,   // 25 //
    190,   // 26 //
    190,   // 27 //
    190,   // 28 //
    190,   // 29 //
    190,   // 30 //
    190,   // 31 //
    190    // 32 //
};
static CODE_PTR Em29_pldm_tbl[2] = { &Em29_Pl00, &Em29_Pl0f };   // player-side handlers, index 1 when G.Player.Id is 15
static CODE_PTR Em29_routine_0[8] =
{
    &Em29_Init,       // 0 //
    &Em29_Move,       // 1 //
    &Em29_Die,        // 2 //
    &Em29_Die,        // 3 //
    &Em29_Scenario,   // 4 //
    0,                // 5 //
    0,                // 6 //
    &Em29_Dead        // 7 //
};
static CODE_PTR Em29_mv_br[5] =
{
    &Em29_taiki_br,   // 0 //
    &Em29_run_br,     // 1 //
    &Em29_fly_br,     // 2 //
    &Em29_hold_br,    // 3 //
    &Em29_fall_br     // 4 //
};
static CODE_PTR Em29_mv[5] =
{
    &Em29_taiki,   // 0 //
    &Em29_run,     // 1 //
    &Em29_fly,     // 2 //
    &Em29_hold,    // 3 //
    &Em29_fall     // 4 //
};
static CODE_PTR Em29_die[2] = { &Em29_die0, &Em29_die1 };
static HOLD_TBL Hold_tbl[32] =
{
    { 8, 245, -306, 10, 0, 2048, -1024 },       // 0 //
    { 8, 97, -316, -106, 9017, -546, -4165 },   // 1 //
    { 8, -43, -253, 50, 7998, -41, -4835 },     // 2 //
    { 1, 150, -569, -102, 460, 2000, 3426 },    // 3 //
    { 1, 207, -169, 90, 3906, 2160, 2976 },     // 4 //
    { 1, 134, -168, -194, 3546, 2160, 2846 },   // 5 //
    { 1, 182, 0, -40, 284, 2286, 3036 },        // 6 //
    { 2, 125, 353, 90, 143, 1460, 3046 },       // 7 //
    { 3, 60, 279, -30, 29, 2100, 3044 },        // 8 //
    { 5, 120, 256, 80, 269, 1580, 2882 },       // 9 //
    { 6, 47, 136, -100, 69, 2522, 3052 },       // 10 //
    { 9, -23, 230, -116, 3515, 3416, 2876 },    // 11 //
    { 10, 80, -30, -50, 285, 3356, 3486 },      // 12 //
    { 11, -30, -30, -50, 133, 3576, 3197 },     // 13 //
    { 12, -14, -20, -70, 0, 2866, 190 },        // 14 //
    { 13, 19, -4, 40, 1280, 1126, 1876 },       // 15 //
    { 13, 82, 206, 37, 1849, 36, 960 },         // 16 //
    { 0, -208, -674, 65, 2319, 1842, 1139 },    // 17 //
    { 0, -202, -314, -74, 1769, 1842, 999 },    // 18 //
    { 1, -177, -14, 162, 2689, 1842, 959 },     // 19 //
    { 2, 163, -14, -58, 3992, 3468, 3095 },     // 20 //
    { 3, -180, -194, -8, 4, 162, 2945 },        // 21 //
    { 4, -1, -354, -23, 64, 3678, 3088 },       // 22 //
    { 6, -213, -354, 47, 3851, 4058, 3049 },    // 23 //
    { 7, -23, -354, 47, 226, 4058, 3039 },      // 24 //
    { 10, 33, -354, 47, 4031, 4058, 3379 },     // 25 //
    { 13, -34, -214, 35, 55, 4058, 3119 },      // 26 //
    { 1, -153, -214, -237, 405, 3378, 3409 },   // 27 //
    { 1, 8, -214, 226, 545, 798, 2529 },        // 28 //
    { 8, 245, -306, 10, 0, 2048, -1024 },       // 29 //
    { 8, 97, -316, -106, 9017, -546, -4165 },   // 30 //
    { 8, -43, -253, 50, 7998, -41, -4835 }      // 31 //
};

VOID EM_MAIN(ENEMY_WORK* pEm)
{
    register HOLD_TBL* pH;   // grab-point entry for the current target slot (EF->Target_no)

    pH = &Hold_tbl[EF->Target_no];

    // the roach in enemy slot 2 drives the hold vibration
    if (pEm == G.pEnemy[2] && Hold_num)
    {
        if (G.Player.Life > 0 && !SysFlag(SYS_GAME_OVER))
        {
            Pad_vib_set1(1, Em29_vib_pow[Hold_num], 0);
#ifndef LOCALE_JA_JP
            Em29_vib_pow[32] = 190;
#endif
        }
        else
        {
#ifndef LOCALE_JA_JP
            Pad_vib_set1(1, Em29_vib_pow[32], 0);
            if (G.Cbuf_id && Em29_vib_pow[31])
            {
                Em29_vib_pow[32]--;
            }
#endif
            Em29_vib_cnt++;
        }
    }

    // a holding roach is pinned to its hold point
    if ((*(LONG*)&pEm->Routine_0 & 0xFFFFFF) == 0x10301)
    {
        pEm->Pos_x = pH->Pos_x;
        pEm->Pos_y = pH->Pos_y;
        pEm->Pos_z = pH->Pos_z;
    }

    if (StopFlag(STOP_EM))
    {
        return;
    }

    if (pEm->Damage_cnt & DAMAGE_CNT_MASK)
    {
        pEm->Damage_cnt--;
    }

    Em29_routine_0[pEm->Routine_0](pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr);

    Em_seq_sound(pEm);

    if (EF->Attribute & EM29_ATTR_FLYING)
    {
        if (pEm->Pos_x > -7300)
        {
            pEm->Pos_x = -7300;
        }
        if (pEm->Pos_x < -27000)
        {
            pEm->Pos_x = -27000;
        }

        if (pEm->L_pl < 550 && G.Player.Pos_y - 32 < pEm->Pos_y && !EF->Foot_die_flg && G.Player.Routine_1 && G.Player.Routine_1 < PL_R1_MV_AIM)
        {
            EF->Foot_die_flg = 1;
            pEm->Life = -1;
            EF->Attribute |= EM29_ATTR_FOOT_KILLED;
            pEm->Be_flg |= (EM_BE_DYING | SC_AT);
            if (Em29_vib_cnt < 160)
            {
                Pad_vib_set0(2, 0);
            }
            *(LONG*)&pEm->Routine_0 = 3;
        }
    }

    if (Hold_num < 3)
    {
        Hold_time = 0;
    }

    if (Critical_flg)
    {
        if (!(EF->Attribute & EM29_ATTR_GRAB_ACTIVE))
        {
            *(LONG*)&pEm->Routine_0 = 0x201;
        }
    }

    if (EF->Spark_timer)
    {
        if (EF->Spark_timer == 1)
        {
            Dm_eff_disp(pEm, 6, ESP_TYPE(0, 0), 0xC00);
        }
        EF->Spark_timer--;
    }

    Oba_set_ofs(pEm, &G.pEm->Pos_x);
}

static VOID Em29_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pParts;   // this roach's own part array (pSin_parts_ptr)

    pParts = pEm->pSin_parts_ptr;

    G.pPldamage_Em[0x29 - 0x10] = EM_PLDM;

    *(LONG*)&pEm->Routine_0 = 1;

    pEm->Damage_flg = 0;
    pEm->Sce_flg = SCE_FLG_CLEAR;
    pEm->Down_cnt = 0;
    pEm->Neck_no = 0;
    pEm->Type |= 0x2000;
    pEm->Life = 10;
    pEm->Be_flg |= EM_BE_EFF_CLUT_HI;

    Hold_info = 0;
    Hold_num = 0;
    Hold_time = 0;
    Critical_flg = 0;

    EF->R = 0;
    EF->Spd_r = 0;
    EF->Dest_dir = 0;
    EF->Attribute = 0;
    EF->Target_no = 0;
    EF->Dest_x = EF->Dest_y = EF->Dest_z = 0;

    EF->Foot_die_flg = 0;
    EF->Spark_timer = 0;

    SetMove(pEm, 1, 0, 0);
    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);

    pParts[2].Be_flg = 0;
    pParts[3].Be_flg = 0;

    pEm->Be_flg |= EM_BE_SUPER_MATRIX;
    pEm->Super_vector.vx = 0;
    pEm->Super_vector.vy = 0xC00;
    pEm->Super_vector.vz = 0;
    pEm->Super_matrix = GsIDMATRIX;

    pEm->nOba = 1;
    pEm->Atd[0].Ofs_x = 0;
    pEm->Atd[0].Ofs_y = 0;
    pEm->Atd[0].Ofs_z = 0;
    pEm->Atd[0].At_w = pEm->Atd[0].W = 1;
    pEm->Atd[0].At_h = 100;
    pEm->Atd[0].At_d = pEm->Atd[0].D = 1;
    pEm->Eff_at_r = 800;

    Em_init_super(pEm);
    pEm->Cdir_y = Rnd() << 4;
    pEm->Cdir_z = 0;
    Em29_Dir_set(pEm);

    pEm->Be_flg |= EM_BE_HIT_PART_MASK;

    pEm->Be_flg |= EM_BE_DYING;

    Kage_work_set(&pEm->pKage_work, 0, 0, 0, &pEm->Pos_x);
    Em29_vib_cnt = 0;
}

static VOID Em29_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Em29_mv_br[pEm->Routine_1](pEm);
    Em29_mv[pEm->Routine_1](pEm, Kan, Seq);
}

static VOID Em29_taiki_br(ENEMY_WORK* pEm)
{
}

static VOID Em29_taiki(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    EF->Attribute |= EM29_ATTR_FLYING;

    switch (pEm->Routine_2)
    {
    case 0:
        if (Mot_play(pEm, 1, 0, JOINT_FWD))
        {
            if (!(Rnd() & 2))
            {
                *(LONG*)&pEm->Routine_0 = 0x101;
                break;
            }
            pEm->Routine_2++;
        }
        break;

    case 1:
        if (pEm->Routine_2 -= Mot_play(pEm, 0, 0, JOINT_FWD))
        {
            if (!(Rnd() & 2))
            {
                *(LONG*)&pEm->Routine_0 = 0x101;
            }
            else
            {
                pEm->Routine_2--;
            }
        }
    }
}

static VOID Em29_run_br(ENEMY_WORK* pEm)
{
}

static VOID Em29_run(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    SVECTOR Spd;   // forward speed vector, rotated into world space by Cdir_y
    SHORT Ck;      // signed turn step from Goto01_ck toward Dest_dir; 0 once facing it

    EF->Attribute |= EM29_ATTR_FLYING;

    switch (pEm->Routine_2)
    {
    case 0:
        EF->R = Direction_ck(-0x6270, -0x708, pEm->Pos_z, pEm->Pos_y);
        pEm->Spd_x = 0;
        pEm->Routine_2++;

    case 1:
        if (!(Rnd() & 3))
        {
            if (pEm->Pos_y < -1800 && !(Rnd() & 3))
            {
                *(LONG*)&pEm->Routine_0 = 0x201;
                break;
            }

            *(LONG*)&pEm->Routine_0 = 1;
            break;
        }
        else
        {
            if ((Rnd() & 3) == 2)
            {
                Snd_se_enem(0, pEm);
            }
            EF->Dest_dir = (SHORT)(pEm->Cdir_y - 0x400) + (Rnd() << 3);
            pEm->Routine_2++;
        }

    case 2:
        if (pEm->Spd_x < 140)
        {
            pEm->Spd_x += 20;
        }
        Spd.vz = pEm->Spd_x;
        Spd.vy = Spd.vx = 0;

        Ck = Goto01_ck(pEm, EF->Dest_dir, 32);
        if (!Ck)
        {
            pEm->Routine_2 = 1;
        }
        pEm->Cdir_y += Ck;
        Rot_vector(pEm->Cdir_y, &Spd, &Spd);
        EF->Spd_r = Spd.vz * 409600 / 1130400;  // z step to orbit angle; 4096 is one full circle

        EF->R = (EF->R + EF->Spd_r) & 0xFFF;
        pEm->Pos_x += Spd.vx;

        pEm->Pos_z = rcos(EF->R) * 1800 / ONE - 25200;
        pEm->Pos_y = -(rsin(EF->R) * 1800) / ONE - 1800;

        pEm->Super_vector.vy = 0xC00;
        pEm->Super_vector.vz = 0xC00 - EF->R;
        RotMatrix(&pEm->Super_vector, pEm->pSuper);
    }
}

static VOID Em29_fly_br(ENEMY_WORK* pEm)
{
}

static VOID Em29_fly(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pParts;   // this roach's own part array (pSin_parts_ptr)
    register LONG z;            // Z offset from the orbit centre (-25200)
    register LONG y;            // Y offset from the orbit centre (-1800), reused as the clamped climb step
    register LONG r;            // distance from the orbit centre; 1800 is the orbit radius
    MATRIX Tmp_m2;              // world matrix of the player's grab point, t[] is the dive target

    pParts = pEm->pSin_parts_ptr;

    EF->Attribute |= EM29_ATTR_FLYING;

    switch (pEm->Routine_2)
    {
    case 0:
        Snd_se_enem(3, pEm);
        pParts[2].Be_flg = 1;
        pParts[3].Be_flg = 1;
        pEm->Timer0 = 0;
        pEm->Timer1 = 0;
        pEm->Timer2 = 0;
        pEm->Spd_x = 0;
        pEm->Spd_y = 0;
        pEm->Spd_z = 0;

        EF->Target_no = Em29_sel_hold();
        EF->Attribute |= EM29_ATTR_GRAB_ACTIVE;

        pEm->Routine_2++;

    case 1:
        if (Mot_play(pEm, 2, 0, JOINT_FWD))
        {
            Em_init_super(pEm);
            Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x800);

            pEm->Be_flg |= EM_BE_SND_RELATED;

            pEm->Timer0 = 0;
            pEm->Routine_2++;
        }
        break;

    case 2:
        Mot_play(pEm, 3, 0, JOINT_FWD);

        z = -25200 - pEm->Pos_z;
        y = -1800 - pEm->Pos_y;
        r = SquareRoot0(z * z + y * y);

        pEm->Timer2++;
        if ((SCHAR)pEm->Timer2 == 16)
        {
            pEm->Timer2 = 0;
            Snd_se_enem(3, pEm);
        }

        if (r > 1800)
        {
            if ((EF->Attribute & EM29_ATTR_GRAB_HIT) || pEm->Timer0 >= 90)
            {
                EF->Attribute &= ~EM29_ATTR_GRAB_HIT;
                Em29_Dir_set(pEm);
                pParts[2].Be_flg = 0;
                pParts[3].Be_flg = 0;
                EF->Attribute &= ~EM29_ATTR_GRAB_ACTIVE;
                Hold_info &= ~(1 << EF->Target_no);

                pEm->Be_flg &= ~EM_BE_SND_RELATED;

                *(LONG*)&pEm->Routine_0 = 1;
                break;
            }

            pEm->Pos_z = -25200 - z * 1800 / r;
            pEm->Pos_y = -1800 - y * 1800 / r;
            pEm->Spd_y = 0;
        }

        if (pEm->Timer0 < 90)
        {
            pEm->Timer0++;
        }

        {
            MATRIX Tmp_m;                    // grab point relative to the player part (rotation + offset)
            VECTOR Vec;                      // unused; reserves a stack slot
            register HOLD_TBL* pH;           // grab-point entry for the current target slot
            register PARTS_W* pPl_Parts;     // player's part array, parent of the grab point

            pH = &Hold_tbl[EF->Target_no];
            pPl_Parts = G.Player.pSin_parts_ptr;

            RotMatrix((SVECTOR*)&pH->Dir_x, &Tmp_m);
            Tmp_m.t[0] = pH->Pos_x;
            Tmp_m.t[1] = pH->Pos_y;
            Tmp_m.t[2] = pH->Pos_z;
            CompM(&pPl_Parts[pH->Parts_no].Workm, &Tmp_m, &Tmp_m2);
            EF->Dest_x = Tmp_m2.t[0];
            EF->Dest_y = Tmp_m2.t[1];
            EF->Dest_z = Tmp_m2.t[2];
        }

        if (SquareRoot0((pEm->Pos_x - Tmp_m2.t[0]) * (pEm->Pos_x - Tmp_m2.t[0]) + (pEm->Pos_z - Tmp_m2.t[2]) * (pEm->Pos_z - Tmp_m2.t[2])) < 200 && __builtin_abs(pEm->Pos_y - EF->Dest_y) < 200)
        {
            EF->Attribute |= EM29_ATTR_GRAB_HIT;
            EF->Attribute &= ~EM29_ATTR_FLYING;

            Hold_num++;

            if (!G.Player.Damage_cnt)
            {
                G.Player.Routine_0 = PL_R0_EM_DAMAGE;
                G.Player.Routine_1 = PL_R1_EMDM_0;
                *(SHORT*)&G.Player.Routine_2 = 0;

                G.Player.pEnemy_ptr = pEm;
                G.Player.pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
                G.Player.pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;

                if (Hold_time >= 226)
                {
                    G.System_flg |= SYS_GAME_OVER;
                    *(LONG*)&G.Player.Routine_0 = PL_R0_DIE;
                    G.Player.Life = -1;
                    G.Player.Damage_cnt = DAMAGE_CNT_HOLD;
                    Critical_flg = 1;
                }
            }

            pEm->Be_flg &= ~EM_BE_SND_RELATED;

            *(LONG*)&pEm->Routine_0 = 0x301;
            if (Em29_vib_cnt < 160)
            {
                Pad_vib_set0(4, 0);
                Pad_vib_fade_set(12, 140, 50, 1);
            }
            break;
        }

        // GRAB_HIT persists through hold and fall, so the next flight does not home
        if (!(EF->Attribute & EM29_ATTR_GRAB_HIT) && pEm->Timer0 < 90)
        {
            Goto00(pEm, EF->Dest_x, EF->Dest_z, 64);

            y = EF->Dest_y - (pEm->Pos_y + pEm->Spd_y);
            if (y > 100)
            {
                y = 100;
            }
            if (y < -100)
            {
                y = -100;
            }
            pEm->Spd_y = y;
        }
        else
        {
            pEm->Spd_y++;
        }

        pEm->Pos_y += pEm->Spd_y;
        if (pEm->Spd_x < 200)
        {
            pEm->Spd_x += pEm->Timer1++;
        }
        Add_speedXZ(pEm, 0, 0);
    }
}

static VOID Em29_hold_br(ENEMY_WORK* pEm)
{
}

static VOID Em29_hold(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pParts;   // player's part array, the roach attaches to one of its parts
    register HOLD_TBL* pH;      // grab-point entry for the current target slot

    pParts = G.Player.pSin_parts_ptr;
    pH = &Hold_tbl[EF->Target_no];

    switch (pEm->Routine_2)
    {
    case 0:
        Snd_se_enem(3, pEm);
        pEm->Be_flg |= (EM_BE_SUPER_TRANS | EM_BE_SUPER_MATRIX);
        pEm->Cdir_x = pH->Dir_x;
        pEm->Cdir_y = pH->Dir_y;
        pEm->Cdir_z = pH->Dir_z;
        pEm->pSuper = (ULONG*)&pParts[pH->Parts_no].Workm;
        pEm->Timer0 = Rnd() / 16 + 90;
        pEm->Routine_2++;

    case 1:
        pEm->Pos_x = pH->Pos_x;
        pEm->Pos_y = pH->Pos_y;
        pEm->Pos_z = pH->Pos_z;
        Mot_play(pEm, 2, 0, JOINT_FWD);

        if (G.Padd1_trg)
        {
            pEm->Timer0 -= 8;
        }
        else
        {
            pEm->Timer0--;
        }
        if (pEm->Timer0 < 0)
        {
            if (!Critical_flg)
            {
                *(LONG*)&pEm->Routine_0 = 0x401;
                Hold_num--;

                if (!Hold_num)
                {
                    G.Player.Routine_0 = PL_R0_MOVE;
                    G.Player.Routine_1 = PL_R1_MV_STAND;
                    *(SHORT*)&G.Player.Routine_2 = 0;
                }
            }
        }
    }

    if (Hold_num >= 3)
    {
        Hold_time++;
    }
}

static VOID Em29_fall_br(ENEMY_WORK* pEm)
{
}

static VOID Em29_fall(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register SHORT Gnd;                                  // smaller of Sca_get_ground's result and Ground_in_pos
    register PARTS_W* pParts = pEm->pSin_parts_ptr;      // this roach's own part array

    SVECTOR Vec = { 20, 0, 0, 0 };                       // unused; reserves a stack slot
    SHORT Dir;                                           // direction from the player to the roach, for the throw-off speed

    switch (pEm->Routine_2)
    {
    case 0:
        {
            MATRIX Tmp_m;                    // grab point relative to the player part (rotation + offset)
            MATRIX Tmp_m2;                   // grab point in world space, becomes the roach's start position
            VECTOR Vec;                      // unused; reserves a stack slot
            register HOLD_TBL* pH;           // grab-point entry for the current target slot
            register PARTS_W* pPl_Parts;     // player's part array, parent of the grab point

            pEm->Be_flg &= ~EM_BE_SUPER_TRANS;

            pH = &Hold_tbl[EF->Target_no];
            pPl_Parts = G.Player.pSin_parts_ptr;

            RotMatrix((SVECTOR*)&pH->Dir_x, &Tmp_m);
            Tmp_m.t[0] = pH->Pos_x;
            Tmp_m.t[1] = pH->Pos_y;
            Tmp_m.t[2] = pH->Pos_z;
            CompM(&pPl_Parts[pH->Parts_no].Workm, &Tmp_m, &Tmp_m2);
            pEm->Pos_x = Tmp_m2.t[0];
            pEm->Pos_y = Tmp_m2.t[1];
            pEm->Pos_z = Tmp_m2.t[2];
        }

        Dir = Direction_ck(G.Player.Pos_x, G.Player.Pos_z, pEm->Pos_x, pEm->Pos_z);

        pEm->Spd_x = 50;
        pEm->Spd_z = 0;
        Rot_vector(Dir, (SVECTOR*)&pEm->Spd_x, (SVECTOR*)&pEm->Spd_x);

        pEm->Cdir_x = 0;
        pEm->Cdir_y = 0;
        pEm->Cdir_z = 0;
        pEm->pSuper = (ULONG*)&pEm->Super_matrix;
        Em_init_super(pEm);
        pEm->Timer0 = 0;
        pEm->Spd_y = 20;
        pEm->Routine_2++;

    case 1:
        Add_speedXZ(pEm, 0, 0);
        pEm->Spd_y += pEm->Timer0 += 2;
        pEm->Pos_y += pEm->Spd_y;

        // each step moves vz away from 0xC00, so it keeps turning instead of settling there
        if (__builtin_abs(pEm->Super_vector.vz - 0xC00) > 16)
        {
            if (pEm->Super_vector.vz < 0xC00)
            {
                pEm->Super_vector.vz -= 16;
            }
            else
            {
                pEm->Super_vector.vz += 16;
            }
            RotMatrix(&pEm->Super_vector, pEm->pSuper);
        }

        Gnd = Sca_get_ground(&pEm->Pos_x, 1, SCA_EM, SCA_GROUND_OM);
        if (Ground_in_pos < Gnd)
        {
            Gnd = Ground_in_pos;
        }
        if (pEm->Pos_y >= Gnd)
        {
            Snd_se_enem(1, pEm);
            pEm->Pos_y = Gnd;
            Em29_Dir_set(pEm);
            pParts[2].Be_flg = 0;
            pParts[3].Be_flg = 0;
            EF->Attribute &= ~EM29_ATTR_GRAB_ACTIVE;
            Hold_info &= ~(1 << EF->Target_no);
            *(LONG*)&pEm->Routine_0 = 1;
        }
    }
}

static VOID Em29_die_ck(ENEMY_WORK* pEm)
{
    if (EF->Attribute & EM29_ATTR_FOOT_KILLED)
    {
        pEm->Damage_no = 1;
    }
    else
    {
        pEm->Damage_no = 0;
    }
}

static VOID Em29_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (pEm->Routine_1 != 0xFF)
    {
        Dm_eff(pEm, pEm->Routine_1);
        pEm->Routine_1 = 0xFF;
        Em29_die_ck(pEm);
    }

    Em29_die[pEm->Damage_no](pEm, Kan, Seq);
}

static VOID Em29_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
}

static VOID Em29_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
}

static VOID Em29_die0(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pParts;   // this roach's own part array (pSin_parts_ptr)
    register SHORT Gnd;         // smaller of Sca_get_ground's result and Ground_in_pos

    pParts = pEm->pSin_parts_ptr;

    switch (pEm->Routine_2)
    {
    case 0:
        pEm->Timer0 = 0;
        pEm->Spd_y = 50;
        pEm->Routine_2++;

    case 1:
        pEm->Spd_y += pEm->Timer0 += 2;
        pEm->Pos_y += pEm->Spd_y;

        // as in Em29_fall, each step moves vz away from 0xC00
        if (__builtin_abs(pEm->Super_vector.vz - 0xC00) > 16)
        {
            if (pEm->Super_vector.vz < 0xC00)
            {
                pEm->Super_vector.vz -= 16;
            }
            else
            {
                pEm->Super_vector.vz += 16;
            }
            RotMatrix(&pEm->Super_vector, pEm->pSuper);
        }

        Gnd = Sca_get_ground(&pEm->Pos_x, 1, SCA_EM, SCA_GROUND_OM);
        if (Ground_in_pos < Gnd)
        {
            Gnd = Ground_in_pos;
        }
        if (Gnd > -7200 && pEm->Pos_y >= Gnd)
        {
            pEm->Pos_y = Gnd;
            pParts[2].Be_flg = 1;
            pParts[3].Be_flg = 1;
            pEm->Spd_y = 20;
            pEm->Routine_2++;
        }

        break;

    case 2:
        pEm->Routine_2 += Mot_play(pEm, 4, 0, JOINT_FWD);

    case 3:
        pEm->Pos_y += pEm->Spd_y;
        Em29_Dir_set(pEm);
        if (pEm->Pos_z == pEm->Old_z)
        {
            pEm->Routine_2++;
        }

    case 4:
        break;
    }
}

static VOID Em29_die1(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    SVECTOR Svec;               // EspCall spawn position (roach position at death)
    register PARTS_W* pParts;   // this roach's own part array (pSin_parts_ptr)

    pParts = pEm->pSin_parts_ptr;

    switch (pEm->Routine_2)
    {
    case 0:
        Snd_se_enem(2, pEm);
        Svec.vx = pEm->Pos_x;
        Svec.vy = pEm->Pos_y;
        Svec.vz = pEm->Pos_z;
        pParts[2].Be_flg = 1;
        pParts[3].Be_flg = 1;
        EspCall(0x00, 0, 2, 0xC00, 0, &GsIDMATRIX, &Svec);
        pEm->Routine_2++;

    case 1:
        pEm->Move_cnt = 0;
        Mot_play(pEm, 4, 0, JOINT_FWD);
    }
}

VOID EM_PLDM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register ULONG D0;   // 1 when G.Player.Id == 15 (selects Em29_Pl0f), else 0

    D0 = G.Player.Id == PLD_0F;

    Em29_pldm_tbl[D0](pEm, Kan, Seq);
}

static VOID Em29_Pl00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case 0:
        SetMove(pEm, 0, 0, 0);
        SoundEffect(SE_BANK_CORE, SOUND_CORE_PL0, SE_3D, (VECTOR*)&pEm->Pos_x);
        pEm->Routine_2++;

    case 1:
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x400))
        {
            SetMove(pEm, 1, 0, 0);
            pEm->Routine_2++;
        }
        break;

    case 2:
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x400);
    }
}

static VOID Em29_Pl0f(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case 0:
        SetMove(pEm, 15, 0, 0);
        SoundEffect(SE_BANK_CORE, SOUND_CORE_PL0, SE_3D, (VECTOR*)&pEm->Pos_x);
        pEm->Routine_2++;

    case 1:
        JointMove(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr, JOINT_FWD, 0x400);
    }
}

static VOID Em29_Dir_set(ENEMY_WORK* pEm)
{
    EF->R = Direction_ck(-0x6270, -0x708, pEm->Pos_z, pEm->Pos_y);

    pEm->Pos_z = rcos(EF->R) * 1800 / ONE - 25200;
    pEm->Pos_y = -(rsin(EF->R) * 1800) / ONE - 1800;
    pEm->Super_vector.vy = 0xC00;
    pEm->Super_vector.vz = 0xC00 - EF->R;
    RotMatrix(&pEm->Super_vector, pEm->pSuper);
}

static ULONG Em29_sel_hold(VOID)
{
    register ULONG Randam;   // candidate hold slot, 0-31
    register ULONG Flg;      // bit mask of the candidate slot in Hold_info
    register ULONG i;

    for (i = 0; i < 32; i++)
    {
        Randam = Rnd() >> 3;
        Flg = 1 << Randam;
        if (Hold_info & Flg)
        {
            continue;
        }
        Hold_info |= Flg;
        return Randam;
    }

    Flg = 1;
    for (Randam = 0; Randam < 32; Randam++, Flg <<= 1)
    {
        if (Hold_info & Flg)
        {
            continue;
        }
        Hold_info |= Randam;   // ORs the index itself here, not the bit
        return Randam;
    }
}

static ULONG Dm_eff(ENEMY_WORK* pEm, ULONG Wep_no)
{
    switch (Wep_no)
    {
    case ITEM_01:
        break;

    case ITEM_02:
    case ITEM_03:
    case ITEM_04:
    case ITEM_05:
    case ITEM_06:
    case ITEM_07:
    case ITEM_08:
        Dm_eff_disp(pEm, 0, ESP_TYPE(0, 2), ONE);
        break;

    case ITEM_09:
    case ITEM_10:
        Dm_eff_disp(pEm, 5, ESP_TYPE(4, 0), 0x1300);
        break;

    case ITEM_11:
        Dm_eff_disp(pEm, 4, ESP_TYPE(1, 1), 0x800);
        break;

    case ITEM_12:
        break;

    case ITEM_13:
        Dm_eff_disp(pEm, 0, ESP_TYPE(0, 2), ONE);
        break;

    case ITEM_14:
        EF->Spark_timer = 7;
        break;

    case ITEM_15:
        Dm_eff_disp(pEm, 0, ESP_TYPE(0, 2), ONE);
        break;

    case ITEM_16:
    case ITEM_17:
        Dm_eff_disp(pEm, 5, ESP_TYPE(4, 0), 0x1300);
        break;

    case ITEM_18:
        Dm_eff_disp(pEm, 0, ESP_TYPE(0, 2), ONE);
        break;

    case ITEM_19:
        Dm_eff_disp(pEm, 5, ESP_TYPE(4, 0), 0x1300);
    }
}

static ULONG Dm_eff_disp(ENEMY_WORK* pEm, ULONG Id, ULONG Type, ULONG Z)
{
    register PARTS_W* pParts = pEm->pSin_parts_ptr;   // this roach's own part array; part 0 anchors the effect
    SVECTOR Svec = { 0, 0, 0, 0 };                    // effect offset from the part origin

    EspCallT(Id, Type, Z, (SCHAR)(CHAR)Rnd() << 4, &pParts->Workm, &Svec);
}

static ULONG Dm_eff_explosion(ENEMY_WORK* pEm, PARTS_W* pP_ptr)
{
    pP_ptr->Be_flg |= 0x4A;
    pP_ptr->Free[0] = pEm->Cdir_y + 0x800;
    pP_ptr->Free[4] = 0;
    pP_ptr->Free[2] = 0;
    pP_ptr->Free[1] = -10;
    pP_ptr->Free[3] = 0;
    pP_ptr->Free[6] = 0;
}
