/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\EM2A.C
 */

#define EM_SUB2_TU_ALT_DECL  // EM_SUB.H / EM_SUB2.H declaration variants the build needs
#define EM_SUB_TU_CDIR_CK_ALT_DECL
#define EM_SUB_TU_DIRECTION_CK_SHORT_ARGS
#include "MATRIX.H"
#include "EM\EM_BE.H"
#include "PL\PL_BE.H"
#include "TYPES.H"
#include <LIBETC.H>
#include <LIBGS.H>
#include "EM2A.H"
#include "EM_SUB.H"
#include "EM_SUB2.H"
#include "ESP.H"
#include "JOINT.H"
#include "MAIN.H"
#include "OBA.H"
#include "PAD.H"
#include "ROOT_CK.H"
#include "SCA.H"
#include "SCE1.H"
#include "SND.H"
#include "SUB.H"
#include "FLAG\FLAG_STATUS.H"
#include "FLAG\FLAG_STOP.H"
#include "FLAG\FLAG_SYSTEM.H"
#include "ITEM\ITEM.H"
#include "INPUT\PAD_DEF.H"
#include "ROOM\ROOM.H"
#include "STAGE\STAGE.H"

static USHORT Em23_life = 300;         // Em23 life, normal; unused
static USHORT Em23_life_easy = 300;    // Em23 life, easy; unused

// Em2a life, normal: [0..2] for TYPE_2A_LIFE0_NO_CF, LIFE1 and LIFE2, [3..9] per-room overrides; Em2a_Init adds 20000
static USHORT Em2a_life[10] =
{
    250,   // 0 //
    450,   // 1 //
    300,   // 2 //
    300,   // 3 //
    220,   // 4 //
    300,   // 5 //
    400,   // 6 //
    300,   // 7 //
    400,   // 8 //
    350    // 9 //
};
// Em2a life, easy
static USHORT Em2a_life_easy[10] =
{
    180,   // 0 //
    340,   // 1 //
    220,   // 2 //
    240,   // 3 //
    175,   // 4 //
    240,   // 5 //
    310,   // 6 //
    240,   // 7 //
    310,   // 8 //
    300    // 9 //
};

static USHORT Em2b_life = 250;                 // Em2b life, normal; unused
static USHORT Em2b_life_easy = 200;            // Em2b life, easy; unused
static USHORT Em23_life_flg40 = 240;           // Em23 life, normal, SYS_WESTERN_VER; unused
static USHORT Em23_life_easy_flg40 = 240;      // Em23 life, easy, SYS_WESTERN_VER; unused

// Em2a life, normal, SYS_WESTERN_VER
static USHORT Em2a_life_flg40[10] =
{
    250,   // 0 //
    450,   // 1 //
    300,   // 2 //
    300,   // 3 //
    220,   // 4 //
    300,   // 5 //
    400,   // 6 //
    300,   // 7 //
    400,   // 8 //
    350    // 9 //
};
// Em2a life, easy, SYS_WESTERN_VER
static USHORT Em2a_life_easy_flg40[10] =
{
    180,   // 0 //
    340,   // 1 //
    220,   // 2 //
    240,   // 3 //
    175,   // 4 //
    240,   // 5 //
    310,   // 6 //
    240,   // 7 //
    310,   // 8 //
    300    // 9 //
};
static USHORT Em2b_life_flg40 = 250;           // Em2b life, normal, SYS_WESTERN_VER; unused
static USHORT Em2b_life_easy_flg40 = 200;      // Em2b life, easy, SYS_WESTERN_VER; unused

// forward declarations, defined below and in EM2A_SUB.C
static CODE_PTR Em2a_routine_0[8];
static CODE_PTR Em2a_mv_br[EM2A_MV_NUM];
static CODE_PTR Em2a_mv[EM2A_MV_NUM];
static CODE_PTR Em2a_damage[5];
static CODE_PTR Em2a_die[];
static CODE_PTR Em2a_pldm_tbl[3];
static DM_ESP Blood_tbl[36];
static DM_ESP Flame_tbl[7];
static DM_ESP2 Spark_tbl[24];
#include "EM2A_SUB.C"

// starting Routine_1 when EM_TYPE_SCE_FLG is set, by Type & EM_TYPE_RTN_MASK
static UCHAR Em2a_sce_rtn[8] =
{
    EM2A_R1_SCE_117,    // 0 //
    EM2A_R1_SCE_30A,    // 1 //
    EM2A_R1_SCE_602,    // 2 //
    EM2A_R1_SCE_507,    // 3 //
    EM2A_R1_SCE_604L,   // 4 //
    EM2A_R1_SCE_604C,   // 5 //
    EM2A_R1_SCE_20D,    // 6 //
    EM2A_R1_SCE_612     // 7 //
};
// Routine_0 handlers
static CODE_PTR Em2a_routine_0[8] =
{
    &Em2a_Init,         // EM_R0_INIT //
    &Em2a_Move,         // EM_R0_MOVE //
    &Em2a_Damage,       // EM_R0_DAMAGE //
    &Em2a_Die,          // EM_R0_DIE //
    &Em2a_Scenario,     // EM_R0_SCENARIO //
    0,                  // 5 //
    0,                  // 6 //
    &Em2a_Dead          // EM_R0_DEAD //
};
// Routine_1 break handlers
static CODE_PTR Em2a_mv_br[EM2A_MV_NUM] =
{
    &Em2a_taiki_br,     // EM2A_R1_WAIT //
    &Em2a_walk_br,      // EM2A_R1_WALK //
    &Em2a_walkf_br,     // EM2A_R1_RUN //
    &Em2a_att_c_br,     // EM2A_R1_ATT_CLOSE //
    &Em2a_att2_r_br,    // EM2A_R1_SWIPE_R //
    &Em2a_att2_l_br,    // EM2A_R1_SWIPE_L //
    &Em2a_att_w_br,     // EM2A_R1_ATT_WIDE //
    &Em2a_att_t_br,     // EM2A_R1_ATT_THROW //
    &Em2a_att_cf_br,    // EM2A_R1_ATT_LONG //
    &Em2a_117_br,       // EM2A_R1_SCE_117 //
    &Em2a_30a_br,       // EM2A_R1_SCE_30A //
    &Em2a_602_br,       // EM2A_R1_SCE_602 //
    &Em2a_507_br,       // EM2A_R1_SCE_507 //
    &Em2a_604l_br,      // EM2A_R1_SCE_604L //
    &Em2a_604c_br,      // EM2A_R1_SCE_604C //
    &Em2a_20d_br,       // EM2A_R1_SCE_20D //
    &Em2a_cri_br,       // EM2A_R1_KILL //
    &Em2a_612_br,       // EM2A_R1_SCE_612 //
#ifndef LOCALE_JA_JP
    &Em2a_where_br      // EM2A_R1_WHERE //
#endif
};
// Routine_1 move handlers
static CODE_PTR Em2a_mv[EM2A_MV_NUM] =
{
    &Em2a_taiki,        // EM2A_R1_WAIT //
    &Em2a_walk,         // EM2A_R1_WALK //
    &Em2a_walkf,        // EM2A_R1_RUN //
    &Em2a_att_c,        // EM2A_R1_ATT_CLOSE //
    &Em2a_att2_r,       // EM2A_R1_SWIPE_R //
    &Em2a_att2_l,       // EM2A_R1_SWIPE_L //
    &Em2a_att_w,        // EM2A_R1_ATT_WIDE //
    &Em2a_att_t,        // EM2A_R1_ATT_THROW //
    &Em2a_att_cf,       // EM2A_R1_ATT_LONG //
    &Em2a_117,          // EM2A_R1_SCE_117 //
    &Em2a_30a,          // EM2A_R1_SCE_30A //
    &Em2a_602,          // EM2A_R1_SCE_602 //
    &Em2a_507,          // EM2A_R1_SCE_507 //
    &Em2a_604l,         // EM2A_R1_SCE_604L //
    &Em2a_604c,         // EM2A_R1_SCE_604C //
    &Em2a_20d,          // EM2A_R1_SCE_20D //
    &Em2a_cri,          // EM2A_R1_KILL //
    &Em2a_612,          // EM2A_R1_SCE_612 //
#ifndef LOCALE_JA_JP
    &Em2a_where         // EM2A_R1_WHERE //
#endif
};
// Damage_no reactions
static CODE_PTR Em2a_damage[5] =
{
    &Em2a_dm_f,         // 0 //
    &Em2a_dm_b,         // 1 //
    0,                  // 2 //
    &Em2a_dm_down,      // 3 //
    &Em2a_dm_no         // 4 //
};
// Damage_no death reactions; empty
static CODE_PTR Em2a_die[] = { };
// player reactions, by the player's Routine_1
static CODE_PTR Em2a_pldm_tbl[3] =
{
    &Em2a_pl_dm,        // EM2A_PLDM_KNOCKBACK //
    &Em2a_pl_dm_b,      // EM2A_PLDM_SLIDE //
    &Em2a_pl_dm_c       // EM2A_PLDM_DEATH //
};

VOID Em12a(ENEMY_WORK* pEm)
{
    Root_ck(pEm, &G.Player.Pos_x, 0, 0);

    if (StopFlag(STOP_EM))
    {
        return;
    }

    if (pEm->Damage_cnt & DAMAGE_CNT_MASK)
    {
        pEm->Damage_cnt--;
    }

    Em2a_routine_0[pEm->Routine_0](pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr);

    if (EF(pEm)->LRpunch_wait)
    {
        EF(pEm)->LRpunch_wait--;
    }
    if (EF(pEm)->Cfpunch_wait)
    {
        EF(pEm)->Cfpunch_wait--;
    }
    if (EF(pEm)->Att_w_wait)
    {
        EF(pEm)->Att_w_wait--;
    }
    if (EF(pEm)->Att_c_wait)
    {
        EF(pEm)->Att_c_wait--;
    }

    if (EF(pEm)->Dm_eff_func)
    {
        EF(pEm)->Dm_eff_func(pEm);
    }

    if (!(EF(pEm)->Attribute & EM2A_ATTR_SND_SUPPRESS))
    {
        Em_seq_sound(pEm);
    }

    Oba_ck_em(pEm);
    Sca_ck_em(pEm, SCA_EM);

    EF(pEm)->Old_dis = SquareRoot0((pEm->Pos_x - pEm->Old_x) * (pEm->Pos_x - pEm->Old_x) + (pEm->Pos_z - pEm->Old_z) * (pEm->Pos_z - pEm->Old_z));
}

static VOID Em2a_after(ENEMY_WORK* pEm)
{
    Ty_Jh_move(pEm);
}

static VOID Em2a_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pParts = pEm->pSin_parts_ptr;
    register ULONG St_room;                  // stage + 1 in the high byte, room in the low byte
    register USHORT* pLife;                  // life table for SYS_EASY_MODE and SYS_WESTERN_VER
    register ULONG* Bak;                     // swap scratch
    register PARTS_NECK_FREE_WORK* pNeck;    // part 9 free work

    if ((pEm->Type & EM_TYPE_RTN_MASK) != TYPE_2A_612)
    {
        Bak = pEm->pSub0_kan_t_ptr;
        pEm->pSub0_kan_t_ptr = pEm->pKan_t_ptr;
        pEm->pKan_t_ptr = Bak;
        Kan = (ULONG)Bak;
        Bak = pEm->pSub0_seq_t_ptr;
        pEm->pSub0_seq_t_ptr = pEm->pSeq_t_ptr;
        pEm->pSeq_t_ptr = Bak;
        Seq = (ULONG)Bak;
    }

    G.pPldamage_Em[0x2A - 0x10] = Em12a_Pldamage;

    EF(pEm)->Attribute = 0;

    *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM2A_R1_WALK, RNO_INIT);

    SetMove(pEm, 255, 0, 0);

    if (pEm->Type & EM_TYPE_SCE_FLG)
    {
        pEm->Routine_1 = Em2a_sce_rtn[pEm->Type & EM_TYPE_RTN_MASK];
    }

    if (SysFlag(SYS_WESTERN_VER))
    {
        pLife = SysFlag(SYS_EASY_MODE) ? Em2a_life_easy_flg40 : Em2a_life_flg40;
    }
    else
    {
        pLife = SysFlag(SYS_EASY_MODE) ? Em2a_life_easy : Em2a_life;
    }

    switch ((pEm->Type & TYPE_2A_LIFE_MASK) >> TYPE_2A_LIFE_SHIFT)
    {
    case TYPE_2A_LIFE_FIXED >> TYPE_2A_LIFE_SHIFT:
        pEm->Life = 20250;
        break;

    case TYPE_2A_LIFE0_NO_CF >> TYPE_2A_LIFE_SHIFT:
        EF(pEm)->Attribute |= 6;
        pEm->Life = pLife[0] + 20000;
        break;

    case TYPE_2A_LIFE1 >> TYPE_2A_LIFE_SHIFT:
        EF(pEm)->Attribute |= 0x4B;
        pEm->Life = pLife[1] + 20000;
        break;

    case TYPE_2A_LIFE2 >> TYPE_2A_LIFE_SHIFT:
        EF(pEm)->Attribute |= 0x1A;
        pEm->Life = pLife[2] + 20000;
    }

    St_room = GetRoom(G.SaveData.Stage_no, G.SaveData.Room_no);
    if (St_room == GetRoom(STAGE_1, ROOM_117))
    {
        pEm->Life = pLife[3] + 20000;
        pEm->Type = (pEm->Type & ~TYPE_2A_LIFE_MASK) | TYPE_2A_LIFE0_NO_CF;
    }
    if (St_room == GetRoom(STAGE_1, ROOM_10D))
    {
        pEm->Life = pLife[4] + 20000;
        pEm->Type = (pEm->Type & ~TYPE_2A_LIFE_MASK) | TYPE_2A_LIFE0_NO_CF;
    }
    if (St_room == GetRoom(STAGE_5, ROOM_507))
    {
        pEm->Life = pLife[5] + 20000;
        pEm->Type = (pEm->Type & ~TYPE_2A_LIFE_MASK) | TYPE_2A_LIFE0_NO_CF;
    }
    if (St_room == GetRoom(STAGE_1, ROOM_109))
    {
        pEm->Life = pLife[6] + 20000;
        pEm->Type = (pEm->Type & ~TYPE_2A_LIFE_MASK) | TYPE_2A_LIFE0_NO_CF;
    }
    if (St_room == GetRoom(STAGE_2, ROOM_20D))
    {
        pEm->Life = pLife[7] + 20000;
        pEm->Type = (pEm->Type & ~TYPE_2A_LIFE_MASK) | TYPE_2A_LIFE0_NO_CF;
    }
    if (St_room == GetRoom(STAGE_2, ROOM_20C))
    {
        pEm->Life = pLife[8] + 20000;
        pEm->Type = (pEm->Type & ~TYPE_2A_LIFE_MASK) | TYPE_2A_LIFE1;
    }
    if (St_room == GetRoom(STAGE_6, ROOM_602))
    {
        pEm->Life = pLife[9] + 20000;
        pEm->Type = (pEm->Type & ~TYPE_2A_LIFE_MASK) | TYPE_2A_LIFE1;
    }

    pEm->Be_flg = EM_BE_ENABLED;
    pEm->Damage_flg = 0;
    pEm->Sce_flg = SCE_FLG_CLEAR;
    pEm->Down_cnt = 0;
    EF(pEm)->Pold_x = EF(pEm)->Pold_z = 0;
    EF(pEm)->Dm_eff_rtn = 0;

    EF(pEm)->Dm_eff_func = 0;
    EF(pEm)->LRpunch_wait = 0;
    EF(pEm)->Cfpunch_wait = 0;
    EF(pEm)->Att_w_wait = 0;
    EF(pEm)->Att_c_wait = 0;

    G.Player.pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
    G.Player.pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;

    pNeck = PartsNeck(&pEm->pSin_parts_ptr[9]);
    pEm->Neck_flg = 0;
    pEm->Neck_no = 9;
    pEm->pEnemy_neck = (ULONG*)&G.Player;
    pNeck->N_rot_y = 0;
    pNeck->N_rot_z = 0;
    pNeck->Add_dir_y = 20;
    pNeck->Add_dir_z = 20;
    pNeck->L_rot_y = 560;
    pNeck->L_rot_z = 312;

    SetMove(pEm, 1, 0, 0);

    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);

    pParts->Be_flg |= PARTS_BE_NO_DRAW;
    pEm->pTafter_func = Em2a_after;

    G.pFree_work = (UCHAR*)Ty_Jh_init(pEm, (ULONG)G.pFree_work);

    pEm->nOba = 1;
    pEm->Atd[0].Ofs_x = 0;
    pEm->Atd[0].Ofs_y = -1700;
    pEm->Atd[0].Ofs_z = 0;
    pEm->Atd[0].At_w = pEm->Atd[0].W = 0x2BC;
    pEm->Atd[0].At_h = 0x6A4;
    pEm->Atd[0].At_d = pEm->Atd[0].D = 0x2BC;
    pEm->Eff_at_r = 800;

    pEm->Be_flg |= EM_BE_HIT_PART_MASK;

    Kage_work_set(&pEm->pKage_work, 0, 0x2EE0226, 0, &pEm->Pos_x);
}

static VOID Em2a_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Em2a_mv_br[pEm->Routine_1](pEm);
    Em2a_mv[pEm->Routine_1](pEm, Kan, Seq);

    Mot_play_init(pEm, EF(pEm)->Rno_bak);
    EF(pEm)->Rno_bak = *(ULONG*)&pEm->Routine_0;
}

static VOID Em2a_brain(ENEMY_WORK* pEm)
{
    register SHORT Dir;     // to the player, relative to the facing
    register SHORT Dir2;    // from the enemy to the player
    SVECTOR Svec;           // probe offset, rotated by Dir2
    VECTOR Vec;             // probe point beyond the player

    if (G.Player.Routine_0 == PL_R0_EM_DAMAGE)
    {
        if (G.Player.Routine_1 == EM2A_PLDM_SLIDE)
        {
            return;
        }
    }

    if (G.Player.Life < 0)
    {
        return;
    }

    Dir2 = Direction_ck(pEm->Pos_x, pEm->Pos_z, G.Player.Pos_x, G.Player.Pos_z);

    Dir = Get_dir_pl(pEm);

    if (abs(Dir) < 0x2AA && pEm->L_pl < 0x7D0)
    {
        if (G.Player.Life >= 0x47)
        {
            goto next;
        }
        Svec.vx = G.Player.Atd[0].At_w + 300;
        Svec.vz = 0;
        Rot_vector(Dir2, &Svec, &Svec);
        Vec.vx = Svec.vx + G.Player.Pos_x;
        Vec.vz = Svec.vz + G.Player.Pos_z;
        if (!G.Player.Damage_cnt && Sca_ck_hit(&Vec, 0, 1 << G.Player.nFloor, SCA_PL))
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM2A_R1_ATT_WIDE, RNO_INIT);
            return;
        }
    }

next:
    if (G.Player.Life < 0x33 && !EF(pEm)->Att_c_wait)
    {
        if (abs(Dir) < 0x2AA && pEm->L_pl < 0x898)
        {
            if (!G.Player.Damage_cnt)
            {
                *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM2A_R1_ATT_CLOSE, RNO_INIT);
            }
            return;
        }
    }

    if (EF(pEm)->LRpunch_wait && !EF(pEm)->Att_w_wait)
    {
        if (abs(Dir) < 0x2AA && pEm->L_pl < 0x898)
        {
            if (!G.Player.Damage_cnt)
            {
                *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM2A_R1_ATT_WIDE, RNO_INIT);
            }
            return;
        }
    }

    if (G.Player.Life >= 0x29)
    {
        if (!EF(pEm)->LRpunch_wait && pEm->L_pl < 0x898)
        {
            if (!G.Player.Damage_cnt && abs(Dir) < 0x320 && (abs(Dir) >= 0x24 || pEm->L_pl < 0x640))
            {
                if ((EF(pEm)->Attribute & EM2A_ATTR_LIFE1) && (Rnd() & 2))
                {
                    EF(pEm)->Attribute &= ~0x20;
                }
                else
                {
                    EF(pEm)->Attribute |= 0x20;
                }
                if (Dir > 0)
                {
                    *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM2A_R1_SWIPE_R, RNO_INIT);
                    return;
                }

                *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM2A_R1_SWIPE_L, RNO_INIT);
                return;
            }
            Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 32);
        }
    }
    else
    {
        if (!EF(pEm)->LRpunch_wait && pEm->L_pl < 0x7D0)
        {
            if (!G.Player.Damage_cnt && abs(Dir) < 0x1F4)
            {
                EF(pEm)->Attribute |= 0x20;
                if (Dir > 0)
                {
                    *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM2A_R1_SWIPE_R, RNO_INIT);
                    return;
                }

                *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM2A_R1_SWIPE_L, RNO_INIT);
                return;
            }
            Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 32);
        }
    }

    if (!EF(pEm)->Cfpunch_wait && (pEm->Type & TYPE_2A_LIFE_MASK) != TYPE_2A_LIFE0_NO_CF && pEm->Routine_1 != EM2A_R1_RUN && G.Player.Life > 0x50 && (Rnd() & 0x1F) == 8 && !G.Player.Damage_cnt)
    {
        if (pEm->L_pl > 0xC80 && pEm->L_pl < 0xE74 && abs(Dir) < 0xC8)
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM2A_R1_ATT_LONG, RNO_INIT);
        }
    }
}

static VOID Em2a_taiki_br(ENEMY_WORK* pEm)
{
}

static VOID Em2a_taiki(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
}

static VOID Em2a_walk_br(ENEMY_WORK* pEm)
{
}

static VOID Em2a_walk(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
#ifndef LOCALE_JA_JP
    if (G.Player.Life < 0)
    {
        *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM2A_R1_WHERE, RNO_INIT);
        return;
    }
#endif

    Em2a_brain(pEm);

    if ((pEm->Type & TYPE_2A_LIFE_MASK) == TYPE_2A_LIFE0_NO_CF)
    {
        if (pEm->L_pl >= 0x1965)
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM2A_R1_RUN, RNO_INIT);
            return;
        }
    }
    else
    {
        if (pEm->L_pl >= 0x157D)
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM2A_R1_RUN, RNO_INIT);
            return;
        }
    }

    Get_dir_pl(pEm);
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        pEm->Timer0 = 0;
        pEm->Timer1 = 0;
        pEm->Move_cnt = 0;
        pEm->Routine_2++;
    case EM2A_WALK_LOOP:
        Mot_play_sp(pEm, 1, 0xF, JOINT_FWD);
        if (pEm->pSca_hit_data)
        {
            if (!Goto01_ck(pEm, (SHORT)((Sca_get_dir((VECTOR*)&pEm->Pos_x, pEm->pSca_hit_data) << 10) + ANGLE_180), 80))
            {
                pEm->Timer0++;
            }
            else if (pEm->Timer0 < 0x10)
            {
                pEm->Timer0 = 0;
            }
        }

        Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 48);

        if (pEm->Timer0 > 60)
        {
            pEm->Cdir_y += Sca_escape(pEm) << 5;
            if (pEm->Timer0 > 92)
            {
                pEm->Timer0 = 0;
            }
        }
    }
}

static VOID Em2a_walkf_br(ENEMY_WORK* pEm)
{
}

static VOID Em2a_walkf(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Em2a_brain(pEm);

    if (G.Player.Life >= 0)
    {
        if (pEm->L_pl < 0xED8)
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM2A_R1_WALK, RNO_INIT);
            return;
        }
    }

    Get_dir_pl(pEm);
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        pEm->Timer0 = 0;
        pEm->Timer1 = 0;
        pEm->Routine_2++;
    case EM2A_WALK_LOOP:
        Mot_play_sp(pEm, 8, 0xF, JOINT_FWD);
        if (pEm->pSca_hit_data)
        {
            if (!Goto01_ck(pEm, (SHORT)((Sca_get_dir((VECTOR*)&pEm->Pos_x, pEm->pSca_hit_data) << 10) + ANGLE_180), 80))
            {
                pEm->Timer0++;
            }
            else if (pEm->Timer0 < 0x10)
            {
                pEm->Timer0 = 0;
            }
        }

        Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 32);

        if (pEm->Timer0 > 60)
        {
            pEm->Cdir_y += Sca_escape(pEm) << 5;
            if (pEm->Timer0 > 48)    // always true here
            {
                pEm->Timer0 = 0;
            }
        }
    }
}

static VOID Em2a_att_c_br(ENEMY_WORK* pEm)
{
}

static VOID Em2a_att_c(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pParts = pEm->pSin_parts_ptr;
    SVECTOR Svec;                                         // hit point for Pl_dm_set, the part's previous position
    register SHORT Dir;                                   // to the player, relative to the facing
    register ENEMY_WORK* pPl = (ENEMY_WORK*)&G.Player;    // player as ENEMY_WORK

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        pEm->Routine_2 = EM2A_ATT_SWING;
        pEm->Timer0 = 0;
    case EM2A_ATT_SWING:
        Dir = Get_dir_pl(pEm);
        if (pEm->Move_cnt && pEm->Move_cnt < 0x34)
        {
            if (abs(Dir) >= 0x353 || pEm->L_pl >= 0x1069)
            {
                // the Routine_0 word store below clears Routine_2 again, so EM2A_ATT_ABORT never runs
                pEm->Routine_2 = EM2A_ATT_ABORT;
                EF(pEm)->Att_c_wait = 30;
                *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM2A_R1_WALK, RNO_INIT);
                break;
            }
        }

        pEm->Routine_2 += Mot_play_sp(pEm, 2, 0xF, JOINT_FWD);
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 4);

        Svec.vx = EF(pEm)->Pold_x;
        Svec.vz = EF(pEm)->Pold_z;
        if (Em2a_Att_ck(pEm, 12, 0x38, 0x3B, 0x352))
        {
            {
                SVECTOR Bpos;    // hit effect position

                Snd_se_enem(2, pEm);
                Pad_vib_set0(3, 0);
                Pad_vib_set1(8, 255, 0);
                Pad_vib_fade_set(4, 255, 40, 8);

                Pl_dm_set(pEm, &Svec, 12);

                Bpos.vx = pParts[12].Workm.t[0];
                Bpos.vy = pParts[12].Workm.t[1];
                Bpos.vz = pParts[12].Workm.t[2];
                if (Bpos.vy < pEm->Ground - 0xBB8)
                {
                    Bpos.vy = pEm->Ground - 3000;
                }
                EspCall(0x00, 0, 0, 0x2400, 0, &GsIDMATRIX, &Bpos);
            }

            Em2a_add_dm(50);    // a lethal hit starts the kill sequence below
            if (G.Player.Life < 0)
            {
                G.Player.Life = -1;

                G.System_flg |= SYS_GAME_OVER;
                G.System_flg |= SYS_DIE_BLOOD;

                *(ULONG*)&pPl->Routine_0 = SetActorState(PL_R0_EM_DAMAGE, EM2A_PLDM_DEATH, RNO_INIT);

                *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM2A_R1_KILL, RNO_INIT);
            }
            break;
        }
        break;

    case EM2A_ATT_ABORT:
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 4);

        pEm->Move_cnt = 0;
        Mot_play(pEm, 2, 15);

        if (--pEm->Timer0)
        {
            break;
        }
    case EM2A_ATT_END:
        *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM2A_R1_WALK, RNO_INIT);
    }
}

static VOID Em2a_att2_r_br(ENEMY_WORK* pEm)
{
}

static VOID Em2a_att2_r(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pParts = pEm->pSin_parts_ptr;
    SVECTOR Svec;                                         // hit point for Pl_dm_set, the part's previous position
    register ENEMY_WORK* pPl = (ENEMY_WORK*)&G.Player;    // player as ENEMY_WORK

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        pEm->Timer0 = 0;
        pEm->Routine_2++;
    case EM2A_ATT_SWING:
        if (Mot_play_sp(pEm, 6, 3, JOINT_FWD))
        {
            EF(pEm)->LRpunch_wait = 0x23;
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM2A_R1_WALK, RNO_INIT);
        }
        Goto00(pEm, pPl->Pos_x, pPl->Pos_z, 8);

        Svec.vx = EF(pEm)->Pold_x;
        Svec.vz = EF(pEm)->Pold_z;
        if (Att_ck2(pEm, 12, 5, 14, 0x258, pPl->Atd[0].At_w * 2))
        {
            SVECTOR Bpos;    // hit effect position

            Snd_se_enem(2, pEm);
            Pad_vib_set0(3, 0);
            Pad_vib_set1(5, 220, 0);
            Pad_vib_fade_set(4, 220, 40, 5);

            Pl_dm_set(pEm, &Svec, 12);

            Bpos.vx = pParts[12].Workm.t[0];
            Bpos.vy = pParts[12].Workm.t[1];
            Bpos.vz = pParts[12].Workm.t[2];
            if (Bpos.vy < pEm->Ground - 0xBB8)
            {
                Bpos.vy = pEm->Ground - 3000;
            }
            EspCall(0x00, 0, 0, 0x2400, 0, &GsIDMATRIX, &Bpos);

            Em2a_add_dm(0x14);
        }
        pEm->Spd_z = 100;
    }
}

static VOID Em2a_att2_l_br(ENEMY_WORK* pEm)
{
}

static VOID Em2a_att2_l(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pParts = pEm->pSin_parts_ptr;
    SVECTOR Svec;                                         // hit point for Pl_dm_set, the part's previous position
    register ENEMY_WORK* pPl = (ENEMY_WORK*)&G.Player;    // player as ENEMY_WORK

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        pEm->Timer0 = 0;
        pEm->Routine_2++;
    case EM2A_ATT_SWING:
        if (Mot_play_sp(pEm, 7, 3, JOINT_FWD))
        {
            EF(pEm)->LRpunch_wait = 0x23;
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM2A_R1_WALK, RNO_INIT);
        }
        Goto00(pEm, pPl->Pos_x, pPl->Pos_z, 8);

        Svec.vx = EF(pEm)->Pold_x;
        Svec.vz = EF(pEm)->Pold_z;
        if (Att_ck2(pEm, 15, 5, 14, 0x258, pPl->Atd[0].At_w * 2))
        {
            SVECTOR Bpos;    // hit effect position

            Snd_se_enem(2, pEm);
            Pad_vib_set0(3, 0);
            Pad_vib_set1(5, 220, 0);
            Pad_vib_fade_set(4, 220, 40, 5);

            Pl_dm_set(pEm, &Svec, 15);

            Bpos.vx = pParts[15].Workm.t[0];
            Bpos.vy = pParts[15].Workm.t[1];
            Bpos.vz = pParts[15].Workm.t[2];
            if (Bpos.vy < pEm->Ground - 0xBB8)
            {
                Bpos.vy = pEm->Ground - 3000;
            }
            EspCall(0x00, 0, 0, 0x2400, 0, &GsIDMATRIX, &Bpos);

            Em2a_add_dm(0x14);
        }
    }
}

static VOID Em2a_att_w_br(ENEMY_WORK* pEm)
{
}

static VOID Em2a_att_w(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pParts = pEm->pSin_parts_ptr;

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        pEm->Timer0 = 0;
        pEm->Routine_2++;
        pEm->Be_flg |= EM_BE_FALLING;
    case EM2A_ATT_SWING:
        pEm->Routine_2 += Mot_play_sp(pEm, 12, 15, JOINT_FWD);
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 8);

        if (Em2a_Att_ck(pEm, 12, 0x2F, 0x32, 0x226))
        {
            SVECTOR Bpos;    // hit effect position

            Snd_se_enem(2, pEm);

            *(ULONG*)&G.Player.Routine_0 = SetActorState(PL_R0_DAMAGE, PL_R1_DM_FLINCH_0, RNO_INIT);
            G.Player.Routine_1 += Cdir_ck(pEm, &G.Player);

            Bpos.vx = pParts[12].Workm.t[0];
            Bpos.vy = pParts[12].Workm.t[1];
            Bpos.vz = pParts[12].Workm.t[2];
            if (Bpos.vy < pEm->Ground - 0xBB8)
            {
                Bpos.vy = pEm->Ground - 3000;
            }
            EspCall(0x00, 0, 0, 0x2400, 0, &GsIDMATRIX, &Bpos);
            Bpos.vy += 100;
            EspCall(0x00, 0, 0, 0x2B00, 0, &GsIDMATRIX, &Bpos);
            Pad_vib_set0(3, 0);
            Pad_vib_set1(8, 255, 0);
            Pad_vib_fade_set(4, 255, 40, 8);

            Em2a_add_dm(0x28);
        }
        break;

    case EM2A_ATT_END:
        EF(pEm)->Att_w_wait = 50;
        pEm->Be_flg &= ~EM_BE_FALLING;
        *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM2A_R1_WALK, RNO_INIT);
    }
}

static VOID Em2a_att_t_br(ENEMY_WORK* pEm)
{
}

static VOID Em2a_att_t(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pParts = pEm->pSin_parts_ptr;
    register ENEMY_WORK* pPl = (ENEMY_WORK*)&G.Player;    // player as ENEMY_WORK
    SVECTOR Svec;                                         // the part's previous position; set, never read

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        pEm->Timer0 = 0;
        pEm->Routine_2++;
    case EM2A_ATT_SWING:
        if (Mot_play_sp(pEm, 15, 15, JOINT_FWD))
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM2A_R1_WALK, RNO_INIT);
        }
        Goto00(pEm, pPl->Pos_x, pPl->Pos_z, 8);

        Svec.vx = EF(pEm)->Pold_x;
        Svec.vz = EF(pEm)->Pold_z;
        if (Em2a_Att_ck(pEm, 15, 14, 19, 0x3B6))
        {
            SVECTOR Bpos;    // hit effect position

            Snd_se_enem(2, pEm);

            Goto00(pPl, pEm->Pos_x, pEm->Pos_z, 256);

            *(ULONG*)&pPl->Routine_0 = SetActorState(PL_R0_DAMAGE, PL_R1_DM_FLINCH_0, RNO_INIT);

            Bpos.vx = pParts[15].Workm.t[0];
            Bpos.vy = pParts[15].Workm.t[1];
            Bpos.vz = pParts[15].Workm.t[2];
            if (Bpos.vy < pEm->Ground - 0xBB8)
            {
                Bpos.vy = pEm->Ground - 3000;
            }
            EspCall(0x00, 0, 0, 0x2400, 0, &GsIDMATRIX, &Bpos);
            Pad_vib_set0(3, 0);
            Pad_vib_set1(8, 220, 0);
            Pad_vib_fade_set(6, 220, 40, 8);

            Em2a_add_dm(10);

            EF(pEm)->Attribute |= 0x20;
        }
        break;

    case EM2A_ATT_REWIND:
        pEm->Move_no = 0xF;
        if (Mot_play_sp(pEm, 15, 0, JOINT_REV))
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM2A_R1_WALK, RNO_INIT);
        }

        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 8);

        if (pEm->Move_cnt == 0x16)
        {
            SVECTOR Bpos;    // hit effect position

            Snd_se_enem(2, pEm);

            Goto00(pPl, pEm->Pos_x, pEm->Pos_z, 256);
            Pl_dm_set_normal(pEm);

            Bpos.vx = pParts[15].Workm.t[0];
            Bpos.vy = pParts[15].Workm.t[1];
            Bpos.vz = pParts[15].Workm.t[2];
            EspCall(0x00, 0, 0, 0x2400, 0, &GsIDMATRIX, &Bpos);
            Pad_vib_set0(3, 0);
            Pad_vib_fade_set(12, 160, 40, 0);

            Em2a_add_dm(10);
        }
    }
}

static VOID Em2a_att_cf_br(ENEMY_WORK* pEm)
{
}

static VOID Em2a_att_cf(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pParts = pEm->pSin_parts_ptr;
    SVECTOR Svec;    // hit point for Pl_dm_set, the part's previous position

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        pEm->Routine_2 = EM2A_ATT_SWING;
        EF(pEm)->Cfpunch_wait = 200;
        pEm->Timer0 = 0;
    case EM2A_ATT_SWING:
        pEm->Routine_2 += Mot_play_sp(pEm, 3, 15, JOINT_FWD);
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 24);

        Svec.vx = EF(pEm)->Pold_x;
        Svec.vz = EF(pEm)->Pold_z;
        if (Em2a_Att_ck(pEm, 12, 0x15, 0x19, 0x2EE))
        {
            SVECTOR Bpos;    // hit effect position

            Snd_se_enem(2, pEm);
            Pad_vib_set0(3, 0);
            Pad_vib_set1(8, 220, 0);
            Pad_vib_fade_set(4, 220, 40, 8);

            Pl_dm_set(pEm, &Svec, 12);

            Bpos.vx = pParts[12].Workm.t[0];
            Bpos.vy = pParts[12].Workm.t[1];
            Bpos.vz = pParts[12].Workm.t[2];
            EspCall(0x00, 0, 0, 0x2400, 0, &GsIDMATRIX, &Bpos);

            Em2a_add_dm(0x1E);
        }
        break;
    case EM2A_ATT_END:
        *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM2A_R1_WALK, RNO_INIT);
    }
}

static VOID Em2a_117_br(ENEMY_WORK* pEm)
{
}

static VOID Em2a_117(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        pEm->Sce_free0 = 0;
        pEm->Routine_2++;
        pEm->Timer0 = 10;
        pEm->Be_flg |= (SC_AT | KAGE_MASK);
    case EM2A_117_WAIT:
        if (pEm->Sce_free0)
        {
            G.Status_flg |= STAT_CAM_LOCK;
            pEm->Pos_x = -23867;
            pEm->Pos_y = -11400;
            pEm->Pos_z = 504;
            pEm->Cdir_y = ANGLE_180;
            pEm->Routine_2++;
        }
        break;

    case EM2A_117_PLAY:
        if (Mot_play_sp(pEm, 14, 0, JOINT_FWD))
        {
            pEm->Be_flg &= ~(SC_AT | KAGE_MASK);
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM2A_R1_WALK, RNO_INIT);
        }
        if (pEm->Move_cnt == 0x33)
        {
            if (pEm->Timer0)
            {
                pEm->Timer0--;
                pEm->Pos_y -= 1000;
                if (!pEm->Timer0)
                {
                    pEm->Sce_free1 = 1;
                }
                pEm->Move_cnt = 0x32;
            }
            else
            {
                pEm->Pos_x = -25650;
                pEm->Pos_y = -14401;
                pEm->Pos_z = -4200;
                pEm->Cdir_y = (ANGLE_270 + 32);
                pEm->Type &= ~EM_TYPE_SCE_FLG;
            }
        }
    }
}

static VOID Em2a_30a_br(ENEMY_WORK* pEm)
{
}

static VOID Em2a_30a(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        pEm->Sce_free0 = 0;
        pEm->Neck_flg |= NECK_FLG_CUSTOM_TARGET;
        pEm->Routine_2++;
        pEm->Be_flg |= SC_AT;

    case EM2A_30A_WAIT:
        if (!(pEm->Sce_free0 & 1))
        {
            break;
        }

        pEm->Routine_2++;
    case EM2A_30A_MOT1:
        Mot_play_sp(pEm, 1, 0, JOINT_FWD);

        if (!(pEm->Sce_free0 & 2))
        {
            break;
        }

        pEm->Routine_2++;
        SetMove(pEm, 0, 0, 31);
        break;

    case EM2A_30A_ROOM:
        pEm->Move_no = 0;
        JointMove(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr, JOINT_FWD, 0x80);
        if (pEm->Sce_free0 & 4)
        {
            pEm->Routine_2++;
        }
        break;

    case EM2A_30A_MOT1_LOOP:
        Mot_play_sp(pEm, 1, 0x1F, JOINT_FWD);
    }
}

static VOID Em2a_602_br(ENEMY_WORK* pEm)
{
}

static VOID Em2a_602(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        pEm->Sce_free0 = 0;
        pEm->Sce_free1 = 0;
        pEm->Routine_2++;
    case EM2A_602_WAIT:
        if (!pEm->Sce_free0)
        {
            break;
        }

        pEm->Type &= ~EM_TYPE_SCE_FLG;
        pEm->Pos_y = -4000;
        pEm->Routine_2++;
        SetMove(pEm, 14, 51, 0);
    case EM2A_602_DROP:
        pEm->Move_no = 0xE;
        pEm->Move_cnt = 0x33;
        JointMove(pEm, Kan, Seq, JOINT_FWD, ONE);
        pEm->Pos_y += 1000;
        if (!pEm->Pos_y)
        {
            pEm->Routine_2++;
        }
        break;

    case EM2A_602_LAND:
        pEm->Move_no = 0xE;
        pEm->Routine_2 += JointMove(pEm, Kan, Seq, JOINT_FWD, ONE);
        break;

    case EM2A_602_END_WAIT:
        if (pEm->Sce_free1)
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM2A_R1_WALK, RNO_INIT);
        }
    }
}

static VOID Em2a_507_br(ENEMY_WORK* pEm)
{
}

static VOID Em2a_507(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        pEm->Sce_free0 = 0;
        pEm->Routine_2++;
    case EM2A_507_WAIT:
        if (pEm->Sce_free0 & 8)
        {
            pEm->Routine_2 = EM2A_507_END_WAIT;
            break;
        }
        if (!pEm->Sce_free0)
        {
            break;
        }

        pEm->Routine_2++;
    case EM2A_507_MOT1:
        Mot_play_sp(pEm, 1, 15, JOINT_FWD);

        if (!(pEm->Sce_free0 & 2))
        {
            break;
        }

        pEm->Routine_2++;
    case EM2A_507_HOLD:
        Mot_play(pEm, 12, 31, JOINT_FWD);
        pEm->Move_cnt = 1;

        if (!(pEm->Sce_free0 & 4))
        {
            break;
        }

        pEm->Move_cnt = 0;
        pEm->Routine_2++;
    case EM2A_507_PLAY:
        pEm->Routine_2 += Mot_play_sp(pEm, 12, 15, JOINT_FWD);
        break;

    case EM2A_507_END_WAIT:
        if (pEm->Sce_free0 & 8)
        {
            pEm->Type &= ~EM_TYPE_SCE_FLG;
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM2A_R1_WALK, RNO_INIT);
        }
    }
}

static VOID Em2a_604l_br(ENEMY_WORK* pEm)
{
}

static VOID Em2a_604l(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        pEm->Sce_free0 = 0;
        pEm->Timer0 = 0;
        pEm->Pos_y = -25000;
        pEm->Be_flg |= (EM_BE_DYING | SC_AT);
        pEm->Routine_2++;
    case EM2A_604L_WAIT:
        if (pEm->Sce_free0 != 1)
        {
            break;
        }

        pEm->Pos_y = -24000;
        pEm->Routine_2++;
        SetMove(pEm, 14, 51, 0);

    case EM2A_604L_DROP:
        pEm->Move_no = 0xE;
        pEm->Move_cnt = 0x33;
        JointMove(pEm, Kan, Seq, JOINT_FWD, ONE);
        pEm->Pos_y += 1000;
        if (pEm->Pos_y == -0x4650)
        {
            pEm->Routine_2++;
        }
        break;

    case EM2A_604L_LAND:
        pEm->Move_no = 0xE;
        pEm->Routine_2 += JointMove(pEm, Kan, Seq, JOINT_FWD, ONE);
        break;

    case EM2A_604L_WAIT2:
        if (pEm->Sce_free0 != 2)
        {
            break;
        }

        pEm->Routine_2++;

    case EM2A_604L_MOT1:
        Mot_play_sp(pEm, 1, 15, JOINT_FWD);
        if (pEm->Sce_free0 == 3)
        {
            pEm->Routine_2++;
        }

        break;

    case EM2A_604L_MOT9:
        pEm->Routine_2 += Mot_play_sp(pEm, 9, 15, JOINT_FWD);
        break;

    case EM2A_604L_WAIT4:
        if (pEm->Sce_free0 != 4)
        {
            break;
        }

        SetMove(pEm, 1, 0, 15);
        pEm->Routine_2++;

    case EM2A_604L_ROOM1:
        pEm->Move_no = 1;
        Spd_get(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr, JOINT_FWD);
        pEm->Routine_2 += JointMove(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr, JOINT_FWD, 0x100);
        Add_speedXZ(pEm, 0);

        break;

    case EM2A_604L_TURN:
        if (pEm->Sce_free0 != 5)
        {
            break;
        }

        pEm->Cdir_y += ANGLE_180;
        pEm->Routine_2++;
        SetMove(pEm, 1, 0, 0);
        JointMove(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr, JOINT_FWD, ONE);
        break;

    case EM2A_604L_MOT8:
        Mot_play_sp(pEm, 8, 3, JOINT_FWD);
        if (pEm->Sce_free0 != 6)
        {
            break;
        }

        SetMove(pEm, 2, 0, 3);
        pEm->Routine_2++;

    case EM2A_604L_ROOM2:
        pEm->Move_no = 2;

        if (pEm->Sce_free0 == 7)
        {
            pEm->Routine_2++;
            SetMove(pEm, 3, 0, 3);
        }
        Spd_get(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr, JOINT_FWD);
        if (JointMove(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr, JOINT_FWD, 0x400))
        {
            pEm->Move_cnt = 0x19;
        }
        break;

    case EM2A_604L_ROOM3:
        pEm->Move_no = 3;
        Spd_get(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr, JOINT_FWD);
        if (JointMove(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr, JOINT_FWD, 0x400))
        {
            pEm->Routine_2++;
        }

        Add_speedXZ(pEm, 0);
        break;

    case EM2A_604L_TURN2:
        if (pEm->Sce_free0 != 8)
        {
            break;
        }

        pEm->Cdir_y += ANGLE_180;
        SetMove(pEm, 4, 0, 0);
        pEm->Routine_2++;

    case EM2A_604L_ROOM4:
        JointMove(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr, JOINT_FWD, ONE);
        if (pEm->Sce_free0 != 8)
        {
            break;
        }

        pEm->Routine_2++;
        SetMove(pEm, 4, 0, 0);
        break;

    case EM2A_604L_SKIP:
        pEm->Routine_2++;
        break;

    case EM2A_604L_ROOM4_END:
        pEm->Move_no = 4;
        Spd_get(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr, JOINT_FWD);
        if (JointMove(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr, JOINT_FWD, ONE))
        {
            SetMove(pEm, 0, 0, 3);
            pEm->Routine_2++;
        }
        Add_speedXZ(pEm, 0);
        break;

    case EM2A_604L_ROOM0:
        pEm->Move_no = 0;
        Spd_get(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr, JOINT_FWD);
        pEm->Routine_2 += JointMove(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr, JOINT_FWD, 0x400);

        Add_speedXZ(pEm, 0);
    }
}

static VOID Em2a_604c_br(ENEMY_WORK* pEm)
{
}

static VOID Em2a_604c(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        pEm->Sce_free0 = 0;
        pEm->Be_flg |= (EM_BE_DYING | SC_AT);
        pEm->Routine_2++;
    case EM2A_604C_WAIT:
        if (pEm->Sce_free0 != 1)
        {
            break;
        }

        pEm->Routine_2++;

    case EM2A_604C_MOT1:
        Mot_play_sp(pEm, 1, 15, JOINT_FWD);

        if (pEm->Sce_free0 != 2)
        {
            break;
        }

        pEm->Routine_2++;

    case EM2A_604C_MOT2:
        pEm->Routine_2 += Mot_play_sp(pEm, 2, 15, JOINT_FWD);
        break;

    case EM2A_604C_WAIT6:
        if (pEm->Sce_free0 != 6)
        {
            break;
        }

        pEm->Routine_2++;

    case EM2A_604C_MOT1B:
        Mot_play_sp(pEm, 1, 15, JOINT_FWD);

        if (pEm->Sce_free0 != 3)
        {
            break;
        }

        SetMove(pEm, 1, 0, 7);
        pEm->Routine_2++;
        break;

    case EM2A_604C_ROOM1:
        pEm->Move_no = 1;
        Spd_get(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr, JOINT_FWD);
        pEm->Routine_2 += JointMove(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr, JOINT_FWD, 0x200);

        Add_speedXZ(pEm, 0);

    case EM2A_604C_TURN:
        if (pEm->Sce_free0 != 4)
        {
            break;
        }

        pEm->Cdir_y += ANGLE_180;
        pEm->Routine_2++;
        SetMove(pEm, 1, 0, 0);
        JointMove(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr, JOINT_FWD, ONE);
        break;

    case EM2A_604C_MOT1C:
        Mot_play_sp(pEm, 1, 15, JOINT_FWD);

        if (pEm->Sce_free0 != 5)
        {
            break;
        }

        pEm->Routine_2++;
        SetMove(pEm, 4, 0, 0);

    case EM2A_604C_ROOM4:
        pEm->Move_no = 4;
        Spd_get(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr, JOINT_FWD);
        if (JointMove(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr, JOINT_FWD, ONE))
        {
            SetMove(pEm, 0, 10, 0);
            Spd_get(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr, JOINT_FWD);
            pEm->Routine_2++;
            break;
        }

        Add_speedXZ(pEm, 0);
        break;

    case EM2A_604C_TURN2:
        pEm->Cdir_y += ANGLE_90;
        pEm->Routine_2++;

    case EM2A_604C_ROOM0:
        pEm->Move_no = 0;
        Spd_get(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr, JOINT_FWD);
        pEm->Routine_2 += JointMove(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr, JOINT_FWD, ONE);

        Add_speedXZ(pEm, 0);
    }
}

static VOID Em2a_20d_br(ENEMY_WORK* pEm)
{
}

static VOID Em2a_20d(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        pEm->Sce_free0 = 0;
        pEm->Be_flg |= SC_AT;
        pEm->Routine_2++;
        pEm->Move_cnt = 0;

    case EM2A_20D_WAIT:
        if (pEm->Sce_free0 != 1)
        {
            break;
        }

        pEm->Move_cnt = 0x1A;
        pEm->Move_no = 0x10;
        Spd_get(pEm, Kan, Seq, JOINT_FWD);
        pEm->Routine_2++;
    case EM2A_20D_PLAY:
        pEm->Move_no = 0x10;
        pEm->Routine_2 += Mot_play_sp(pEm, 0x10, 7, JOINT_FWD);
        break;

    case EM2A_20D_END:
        pEm->Be_flg &= ~SC_AT;
        pEm->Type &= ~EM_TYPE_SCE_FLG;
        *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM2A_R1_WALK, RNO_INIT);
    }
}

static VOID Em2a_cri_br(ENEMY_WORK* pEm)
{
}

static VOID Em2a_cri(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pParts = pEm->pSin_parts_ptr;
    SVECTOR Svec;            // offset from the enemy, rotated to world space
    SVECTOR Bpos;            // hit effect position
    VECTOR Vec;              // target point, enemy position plus Svec
    register SHORT Dir;      // from the enemy to the player
    register SHORT Front;    // nonzero when the headings are within 90 degrees

    Dir = Direction_ck(pEm->Pos_x, pEm->Pos_z, G.Player.Pos_x, G.Player.Pos_z);

    Front = Cdir_ck(&G.Player, pEm);

    if (Front)
    {
        Svec.vx = 1600;
        Svec.vz = 300;
    }
    else
    {
        Svec.vx = 2000;
        Svec.vz = 270;
        Approach_one(&pEm->Pos_y, G.Player.Pos_y + 130, 1);
    }

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        pEm->Timer0 = 0;
        pEm->Be_flg |= (EM_BE_DYING | SC_AT);
        pEm->Routine_2++;
    case EM2A_KILL_DRAW:
        pEm->Move_no = 2;
        pEm->Routine_2 += Mot_play_sp(pEm, 2, 3, JOINT_FWD);

        Rot_vector(pEm->Cdir_y, &Svec, &Svec);
        Vec.vx = pEm->Pos_x + Svec.vx;
        Vec.vz = pEm->Pos_z + Svec.vz;
        Approach(&G.Player.Pos_x, &Vec, 300);

        pEm->Pos_y += 25;
        Goto01(pEm, Dir + 96, 48);

        if (++pEm->Timer0 >= 7)
        {
            pEm->Move_cnt = 9;
            pEm->Routine_2++;
        }
        break;

    case EM2A_KILL_STRIKE:
        pEm->Move_no = 0xC;
        pEm->Routine_2 += Mot_play(pEm, 12, 3, JOINT_FWD);
        if (pEm->Move_cnt == 0x3F)
        {
            pEm->Routine_2++;
        }

        Rot_vector(pEm->Cdir_y, &Svec, &Svec);
        Vec.vx = pEm->Pos_x + Svec.vx;
        Vec.vz = pEm->Pos_z + Svec.vz;
        Approach(&G.Player.Pos_x, &Vec, 250);

        if (pEm->Move_cnt == 0x32)
        {
            Snd_se_enem(2, pEm);
            Bpos.vx = pParts[12].Workm.t[0];
            Bpos.vy = pParts[12].Workm.t[1];
            Bpos.vz = pParts[12].Workm.t[2];
            EspCall(0x00, 0, 0, 0x2800, 0, &GsIDMATRIX, &Bpos);
        }
        if (pEm->Move_cnt == 0x2F)
        {
            Snd_se_enem(2, pEm);
        }
        if (pEm->Move_cnt == 0x2D)
        {
            Pad_vib_set0(4, 0);
            Pad_vib_set1(10, 255, 0);
            Pad_vib_fade_set(8, 255, 40, 10);
            Pad_vib_set0(3, 46);
            Pad_vib_fade_set(16, 200, 90, 46);
            Pad_vib_fade_set(40, 100, 40, 62);
        }
        break;

    case EM2A_KILL_FINISH:
        Goto01(pEm, Dir + 96, 48);
        pEm->Routine_2 += Mot_play(pEm, 13, 3, JOINT_FWD);
        if (pEm->Move_cnt == 0x95)
        {
            pEm->Move_cnt = 0x74;
        }
    }
}

static VOID Em2a_612_br(ENEMY_WORK* pEm)
{
}

static VOID Em2a_612(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        pEm->Attribute |= 0x80;
        pEm->Sce_free0 = 0;
        pEm->Routine_2++;
        Mot_play_sp(pEm, 0, 0, JOINT_FWD);
        pEm->Be_flg |= SC_AT;

    case EM2A_612_WAIT:
        if (!pEm->Sce_free0)
        {
            break;
        }

        pEm->Routine_2++;
    case EM2A_612_PLAY:
        Mot_play_sp(pEm, 0, 0, JOINT_FWD);
        if (pEm->Sce_free0 == 2)
        {
            pEm->Routine_2++;
        }
    }
}

#ifndef LOCALE_JA_JP
static VOID Em2a_where_br(ENEMY_WORK* pEm)
{
}

static VOID Em2a_where(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register SHORT Dir;    // from the player to the enemy

    Dir = Direction_ck(G.Player.Pos_x, G.Player.Pos_z, pEm->Pos_x, pEm->Pos_z);

    if (!pEm->Routine_2)
    {
        if (G.Cbuf_id)
        {
            Mot_play_sp(pEm, 1, 0xF, JOINT_FWD);
        }
        Goto01(pEm, Dir, 8);
    }
}
#endif

static VOID Em2a_pl_dm_c(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register ENEMY_WORK* pEnemy = (ENEMY_WORK*)pEm->pEnemy_ptr;    // enemy that hit the player
    register SHORT Dir;                                            // nonzero when the headings are within 90 degrees

    Dir = Cdir_ck(pEm, pEnemy);

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, (pEm->Routine_1 & 1) + 3, 0, 3);
        pEm->Be_flg |= (EM_BE_DYING | SC_AT);
        pEm->Routine_2 = EM2A_DEATH_TURN;
        pEm->Timer0 = 0;

        SoundEffect(SE_BANK_CORE, SOUND_CORE_PL1 + Dir, SE_3D, &pEm->Pos_x);

        pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH;

    case EM2A_DEATH_TURN:
        if (Dir)
        {
            Goto00_r(pEm, pEnemy->Pos_x, pEnemy->Pos_z, 64);
        }
        else
        {
            Goto00(pEm, pEnemy->Pos_x, pEnemy->Pos_z, 64);
        }

        if (pEm->Move_cnt >= 6)
        {
            if (G.Cbuf_id)
            {
                JointMove(pEm, Kan, Seq, JOINT_FWD, 0x400);
            }
        }
        else
        {
            JointMove(pEm, Kan, Seq, JOINT_FWD, 0x400);
        }

        if (pEm->Move_cnt == 0x1A)
        {
            pEm->Routine_2++;
        }
        break;

    case EM2A_DEATH_MOT16_INIT:
        SoundEffect(SE_BANK_CORE, SOUND_CORE_PL1 + Dir, SE_3D, &pEm->Pos_x);
        SetMove(pEm, 0, 16, 3);
        pEm->Routine_2++;
    case EM2A_DEATH_MOT16:
        if (Dir)
        {
            Goto00_r(pEm, pEnemy->Pos_x, pEnemy->Pos_z, 16);
        }
        else
        {
            Goto00(pEm, pEnemy->Pos_x, pEnemy->Pos_z, 16);
        }
        pEm->Routine_2 += JointMove(pEm, pEm->pSub1_kan_t_ptr, pEm->pSub1_seq_t_ptr, JOINT_FWD, 0x400);

        break;

    case EM2A_DEATH_WAIT:
        if (++pEm->Timer0 >= 0x24)
        {
            pEm->Routine_2++;
        }
        break;

    case EM2A_DEATH_MOT5_INIT:
        SoundEffect(SE_BANK_CORE, SOUND_CORE_PL1 + Dir, SE_3D, &pEm->Pos_x);
        SetMove(pEm, 5, 0, 3);
        pEm->Routine_2++;

    case EM2A_DEATH_MOT5:
        pEm->Routine_2 += JointMove(pEm, pEm->pSub1_kan_t_ptr, pEm->pSub1_seq_t_ptr, JOINT_FWD, 0x400);

        if (pEm->Move_cnt == 0xC)
        {
            pEm->Routine_2++;
        }
    }
}

static VOID Em2a_damage_ck(ENEMY_WORK* pEm)
{
    if (pEm->Life >= 20000)
    {
        if (S_rnd(4, &EF(pEm)->Buf0, &EF(pEm)->Buf1))
        {
            if (!(pEm->Damage_flg & DAMAGE_FLG_HIT_FRONT))
            {
                pEm->Damage_no = 0;
                return;
            }
            pEm->Damage_no = 1;
        }
        else
        {
            pEm->Damage_no = 4;
        }
    }
    else
    {
        pEm->Damage_no = 3;
    }
}

static VOID Em2a_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (pEm->Routine_1 != EM2A_DM_LATCHED)
    {
        EF(pEm)->Dm_wep = pEm->Routine_1;
        Dm_eff(pEm);
        pEm->Routine_1 = EM2A_DM_LATCHED;
        Em2a_damage_ck(pEm);
    }

    Em2a_damage[pEm->Damage_no](pEm, Kan, Seq);
}

static VOID Em2a_dm_f(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_3)
    {
    case RNO_INIT:
        pEm->Routine_3 = EM2A_DMF_PLAY;
        pEm->Timer0 = Rnd() & 1;
    case EM2A_DMF_PLAY:
        pEm->Routine_3 += Mot_play_sp(pEm, pEm->Timer0 + 4, 15, JOINT_FWD);
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 8);
        break;

    case EM2A_DMF_END:
        *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM2A_R1_WALK, RNO_INIT);
    }
}

static VOID Em2a_dm_b(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_3)
    {
    case RNO_INIT:
        pEm->Routine_3 += Mot_play_sp(pEm, 9, 15, JOINT_FWD);
        break;

    case EM2A_DMB_END:
        *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM2A_R1_WALK, RNO_INIT);
    }
}

static VOID Em2a_dm_down(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_3)
    {
    case RNO_INIT:
        Em_dead_flg_on(pEm);
        pEm->Damage_cnt |= DAMAGE_CNT_HOLD;
        pEm->Sce_free0 = 0;
        pEm->Type |= EM_TYPE_SCE_FLG;
        pEm->Routine_3++;

    case EM2A_DOWN_FALL:
        pEm->Routine_3 += Mot_play_sp(pEm, 10, 15, JOINT_FWD);
        break;

    case EM2A_DOWN_WAIT:
        pEm->Be_flg |= EM_BE_DYING;
        if (pEm->Sce_free0)
        {
            pEm->Sce_free0 = 0;
            pEm->Routine_3 = EM2A_DOWN_POSE;
        }
        break;

    case EM2A_DOWN_POSE:
        pEm->Move_cnt = 0;
        Mot_play(pEm, 11, 0, JOINT_FWD);
        if (pEm->Sce_free0)
        {
            pEm->Routine_3++;
        }
        break;

    case EM2A_DOWN_PLAY:
        pEm->Routine_3 += Mot_play(pEm, 11, 0, JOINT_FWD);
        break;
    case EM2A_DOWN_DONE:
        break;
    }
}

static VOID Em2a_dm_no(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    *(ULONG*)&pEm->Routine_0 = pEm->Tmp_routine;
    if (pEm->Routine_0 == EM_R0_MOVE)
    {
        Em2a_mv[pEm->Routine_1](pEm, Kan, Seq);
    }
    else
    {
        *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM2A_R1_WALK, RNO_INIT);
    }
}

static VOID Em2a_die_ck(ENEMY_WORK* pEm)
{
    pEm->Damage_no = 0;
}

static VOID Em2a_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (pEm->Routine_1 != EM2A_DM_LATCHED)
    {
        pEm->Routine_1 = EM2A_DM_LATCHED;
        Em2a_die_ck(pEm);
    }

    Em2a_die[pEm->Damage_no](pEm, Kan, Seq);
}

VOID Em12a_Pldamage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Em2a_pldm_tbl[pEm->Routine_1](pEm, Kan, Seq);
}

static VOID Em2a_pl_dm(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register ULONG Tmp;    // sum of the JointMove results

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SoundEffect(SE_BANK_CORE, SOUND_CORE_PL1, SE_3D, &pEm->Pos_x);
        SetMove(pEm, 2, 0, 3);
        pEm->Routine_2 = EM2A_KNOCK_SLIDE;
        pEm->Spd_x = -600;
        pEm->Spd_y = 0;
        pEm->Spd_z = 0;

        pEm->Damage_cnt |= DAMAGE_CNT_HOLD;
        pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH;
    case EM2A_KNOCK_SLIDE:
        if (!pEm->Hokan_flg)
        {
            pEm->Routine_2 = EM2A_KNOCK_RISE_INIT;
        }

        Add_speedXZ(pEm, 0);
        JointMove(pEm, pEm->pSub1_kan_t_ptr, pEm->pSub1_seq_t_ptr, JOINT_FWD, 0x400);

        pEm->Spd_x += 112;
        break;

    case EM2A_KNOCK_RISE_INIT:
        SetMove(pEm, 3, 0, 3);
        pEm->Routine_2 = EM2A_KNOCK_RISE;
    case EM2A_KNOCK_RISE:
        Add_speedXZ(pEm, 0);
        Tmp = JointMove(pEm, pEm->pSub1_kan_t_ptr, pEm->pSub1_seq_t_ptr, JOINT_FWD, 0x400);

        Tmp += JointMove(pEm, pEm->pSub1_kan_t_ptr, pEm->pSub1_seq_t_ptr, JOINT_FWD, 0x400);

        pEm->Routine_2 += Tmp;

        pEm->Spd_x += 15;
        if (pEm->Spd_x > 0)
        {
            pEm->Spd_x = 0;
        }
        break;

    case EM2A_KNOCK_END:
        *(ULONG*)&pEm->Routine_0 = SetActorState(PL_R0_MOVE, PL_R1_MV_STAND, RNO_INIT);
        pEm->Damage_cnt = DAMAGE_CNT_NONE;
        pEm->Neck_flg &= ~(NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH);
    }
}

static VOID Em2a_pl_dm_b(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register ULONG Tmp;    // sum of the JointMove results

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SoundEffect(SE_BANK_CORE, SOUND_CORE_PL2, SE_3D, &pEm->Pos_x);
        SetMove(pEm, 4, 0, 3);
        pEm->Routine_2 = EM2A_SLIDE_MOVE;
        pEm->Spd_x = 500;
        pEm->Spd_y = 0;
        pEm->Spd_z = 0;

        pEm->Damage_cnt |= DAMAGE_CNT_HOLD;
        pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH;

    case EM2A_SLIDE_MOVE:
        Add_speedXZ(pEm, 0);
        pEm->Routine_2 += JointMove(pEm, pEm->pSub1_kan_t_ptr, pEm->pSub1_seq_t_ptr, JOINT_FWD, 0x400);

        if (pEm->Hokan_flg)
        {
            pEm->Spd_x -= 30;
        }
        else
        {
            pEm->Spd_x -= 60;
        }

        if (pEm->Spd_x < 0)
        {
            pEm->Spd_x = 0;
        }
        break;

    case EM2A_SLIDE_RISE_INIT:
    case EM2A_SLIDE_RISE_INIT2:
        SetMove(pEm, 1, 0, 3);
        pEm->Routine_2 = EM2A_SLIDE_RISE;
        pEm->Damage_cnt = DAMAGE_CNT_NONE;

    case EM2A_SLIDE_RISE:
        Tmp = JointMove(pEm, pEm->pSub1_kan_t_ptr, pEm->pSub1_seq_t_ptr, JOINT_FWD, 0x400);

        Tmp += JointMove(pEm, pEm->pSub1_kan_t_ptr, pEm->pSub1_seq_t_ptr, JOINT_FWD, 0x400);

        if (Tmp)
        {
            pEm->Routine_2 = EM2A_SLIDE_RECOVER;
            SetMove(pEm, 6, 0, 3);
        }
        break;

    case EM2A_SLIDE_RECOVER:
        if (JointMove(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, JOINT_REV, 0x400))
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(PL_R0_MOVE, PL_R1_MV_STAND, RNO_INIT);
            pEm->Damage_cnt = DAMAGE_CNT_NONE;
            pEm->Neck_flg &= ~(NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH);
        }
    }
}

static VOID Em2a_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
}

static VOID Em2a_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
}
