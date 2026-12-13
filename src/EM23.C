/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\EM23.C
 */

#define EM_SUB_TU_CDIR_CK_ALT_DECL
#define EM_SUB_TU_DIRECTION_CK_SHORT_ARGS
#include "EM23.H"
#include <LIBGS.H>
#include "EM_SUB.H"
#include "EM_SUB2.H"
#include "ESP.H"
#include "JOINT.H"
#include "MAIN.H"
#include "MD_SUB.H"
#include "OBA.H"
#include "OM.H"
#include "OMA.H"
#include "PAD.H"
#include "PLAYER.H"
#include "SCE1.H"
#include "SND.H"
#include "SUB.H"
#include "MATRIX.H"
#include "EM\EM_BE.H"
#include "FLAG\FLAG_BG_MODE.H"
#include "FLAG\FLAG_ROOM.H"
#include "FLAG\FLAG_ANIM.H"
#include "FLAG\FLAG_STATUS.H"
#include "FLAG\FLAG_STOP.H"
#include "FLAG\FLAG_SYSTEM.H"
#include "FLAG\FLAG_ZAPPING.H"
#include "ITEM\ITEM.H"
#include "PL\PL_BE.H"
#include "SCE\SCE_OM.H"

#define EF(p) ((EM23_FREE*)((UCHAR*)(p)->Free + 4))    // this overlay's work starts 4 bytes into Free[]
#define S8(x) (*(SCHAR*)&(x))                           // reads a field as a signed byte

static CODE_PTR Em23_routine_0[8];
static CODE_PTR Em23_mv_br[8];
static CODE_PTR Em23_mv[8];
static CODE_PTR Em23_damage[5];
static CODE_PTR Em23_die[];
static CODE_PTR Em23_pldm_tbl[4];
static USHORT Em23_life = 300;                 // life in easy mode
static USHORT Em23_life_easy = 300;            // life outside easy mode, despite the name
// Em2a life, normal mode (unused)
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
// Em2a life, easy mode (unused)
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
static USHORT Em2b_life = 250;                 // Em2b life, normal mode (unused)
static USHORT Em2b_life_easy = 200;            // Em2b life, easy mode (unused)
static USHORT Em23_life_flg40 = 240;           // life in easy mode with SYS_WESTERN_VER set
static USHORT Em23_life_easy_flg40 = 240;      // life outside easy mode with SYS_WESTERN_VER set, despite the name
// Em2a life, normal mode, SYS_WESTERN_VER (unused)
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
// Em2a life, easy mode, SYS_WESTERN_VER (unused)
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
static USHORT Em2b_life_flg40 = 250;           // Em2b life, normal mode, SYS_WESTERN_VER (unused)
static USHORT Em2b_life_easy_flg40 = 200;      // Em2b life, easy mode, SYS_WESTERN_VER (unused)
// dispatch by Routine_0
static CODE_PTR Em23_routine_0[8] =
{
    &Em23_Init,    // EM_R0_INIT //
    &Em23_Move,    // EM_R0_MOVE //
    &Em23_Damage,  // EM_R0_DAMAGE //
    &Em23_Die,     // EM_R0_DIE //
    0,             // 4 //
    0,             // 5 //
    0,             // 6 //
    &Em23_Dead     // EM_R0_DEAD //
};
// movement branch checks by Routine_1
static CODE_PTR Em23_mv_br[8] =
{
    &Em23_ent_br,    // EM23_R1_ENTRANCE //
    &Em23_walk_br,   // EM23_R1_WALK //
    &Em23_walk_br,   // EM23_R1_RUN //
    &Em23_turn_br,   // EM23_R1_TURN //
    &Em23_Chit_br,   // EM23_R1_KILL //
    &Em23_haziki_br, // EM23_R1_HAZIKI //
    &Em23_taiki_br,  // EM23_R1_WAIT //
    &Em23_last_br    // EM23_R1_LAST //
};
// movement routines by Routine_1
static CODE_PTR Em23_mv[8] =
{
    &Em23_ent,    // EM23_R1_ENTRANCE //
    &Em23_walk,   // EM23_R1_WALK //
    &Em23_run,    // EM23_R1_RUN //
    &Em23_turn,   // EM23_R1_TURN //
    &Em23_Chit,   // EM23_R1_KILL //
    &Em23_haziki, // EM23_R1_HAZIKI //
    &Em23_taiki,  // EM23_R1_WAIT //
    &Em23_last    // EM23_R1_LAST //
};
// damage routines by Damage_no
static CODE_PTR Em23_damage[5] =
{
    &Em23_dm_no,     // 0 //
    &Em23_explosion, // 1 //
    &Em23_dm_escape, // 2 //
    &Em23_died,      // 3 //
    &Em23_dm         // 4 //
};
// death routines (empty)
static CODE_PTR Em23_die[] = {};
// player routines by Routine_1
static CODE_PTR Em23_pldm_tbl[4] =
{
    &Em23_Pl_die,     // EM23_PL_DIE //
    &Em23_Pl_stumble, // EM23_PL_STUMBLE //
    &Em2a_pl_dm_f,    // EM23_PL_BITE_F //
    &Em2a_pl_dm_b     // EM23_PL_BITE_B //
};
// blood effects: x, y, z, Dir_y, part
static DM_ESP Blood_tbl[24] =
{
    { 2300, -300,  400, -2500, 7 },    // 0 //
    { 1900, -500,  400, -2500, 7 },    // 1 //
    { 1200, -600,  800, -2500, 7 },    // 2 //
    {  500, -200, 1200, -2500, 7 },    // 3 //
    { 1600, -600,  100, -2500, 7 },    // 4 //
    { 1800, -400, -300, -2500, 7 },    // 5 //
    { 2600,    0, -300, -2500, 7 },    // 6 //
    {  800, -400, -900, -2500, 7 },    // 7 //
    { 1700,  500, -900, -2500, 6 },    // 8 //
    {  200,  100,  500, -2500, 4 },    // 9 //
    {  600,  300,    0, -2500, 10 },   // 10 //
    {  700,    0, 1300, -2500, 6 },    // 11 //
    { 1000,  700,  800, -2500, 6 },    // 12 //
    { 2000,  900, -100, -2500, 6 },    // 13 //
    { 2000,  200,    0, -2500, 6 },    // 14 //
    { 3800,  500,    0, -2500, 6 },    // 15 //
    { 3200,  300,  500, -2500, 6 },    // 16 //
    { 3300,  300,  200, -2500, 6 },    // 17 //
    { 3100,  300, -300, -2500, 6 },    // 18 //
    {  900,  500, -1000, -2500, 5 },   // 19 //
    {  600, 1200,  800, -2500, 3 },    // 20 //
    { -400,  800,  200, -2500, 8 },    // 21 //
    {  700, -400, 1200, -2500, 5 },    // 22 //
    { 1300,    0, 1300, -2500, 6 }     // 23 //
};
// spark effects: x, y, z, Dir_y, part, Next_flg
static DM_ESP2 Spark_tbl[21] =
{
    { 3100, -800,     0, 0, 0, 0 },    // 0 //
    {    0,    0,     0, 0, 0, 2 },    // 1 //
    { 2500, -100,  -200, 0, 7, 0 },    // 2 //
    {    0,    0,     0, 0, 0, 2 },    // 3 //
    { 2000, -100, -1400, 0, 0, 0 },    // 4 //
    {    0,    0,     0, 0, 0, 2 },    // 5 //
    {    0,    0,     0, 0, 0, 2 },    // 6 //
    {    0,    0,     0, 0, 0, 2 },    // 7 //
    {    0,    0,     0, 0, 0, 2 },    // 8 //
    {  900,  600,   800, 0, 5, 0 },    // 9 //
    {    0,    0,     0, 0, 0, 2 },    // 10 //
    { -300,  600,   200, 0, 8, 0 },    // 11 //
    {    0,    0,     0, 0, 0, 2 },    // 12 //
    {  400,    0,     0, 0, 3, 0 },    // 13 //
    {    0,    0,     0, 0, 0, 2 },    // 14 //
    { 1000, -1000, 1000, 0, 0, 0 },    // 15 //
    {    0,    0,     0, 0, 0, 2 },    // 16 //
    {    0,    0,     0, 0, 0, 2 },    // 17 //
    {    0,    0,     0, 0, 0, 2 },    // 18 //
    {    0,    0,     0, 0, 0, 2 },    // 19 //
    { 1700, -900,   600, 0, 0, 0 }     // 20 //
};

VOID Em123(ENEMY_WORK* pEm)
{
    register PARTS_W* pParts = pEm->pSin_parts_ptr;

    if (!StopFlag(STOP_EM))
    {
        pEm->Neck_no = 5;

        if (pEm->Damage_cnt & DAMAGE_CNT_MASK)
        {
            pEm->Damage_cnt--;
        }

        {
            register ENEMY_WORK* pEm2;  // enemy tested against this one's hit boxes
            register ENEMY_WORK** ppEm;
            VECTOR Vec;                 // parts[7] world position, origin for Oba_set_ofs
            SVECTOR Dir_bak;            // Cdir_x/y/z saved around Oba_set_ofs

            Em23_routine_0[pEm->Routine_0](pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr);

            Mot_play_init(pEm, EF(pEm)->Rno_bak);
            EF(pEm)->Rno_bak = *(ULONG*)&pEm->Routine_0;

            pEm->pEnemy_ptr = (ULONG*)&G.Player;

            Vec.vx = pParts[7].Workm.t[0];
            Vec.vy = pParts[7].Workm.t[1];
            Vec.vz = pParts[7].Workm.t[2];

            pEm->Be_flg |= EM_BE_SUPER_MATRIX;
            pEm->pSuper = (ULONG*)&pParts[7].Workm;
            Dir_bak.vx = pEm->Cdir_x;
            Dir_bak.vy = pEm->Cdir_y;
            Dir_bak.vz = pEm->Cdir_z;

            pEm->Cdir_x = 0;
            pEm->Cdir_y = 0;
            pEm->Cdir_z = 0;
            Oba_set_ofs(pEm, &Vec);

            pEm->Cdir_x = Dir_bak.vx;
            pEm->Cdir_y = Dir_bak.vy;
            pEm->Cdir_z = Dir_bak.vz;
            pEm->Be_flg &= ~EM_BE_SUPER_MATRIX;
            pEm->pSuper = (ULONG*)&GsIDMATRIX;

            pEm->At_em_no = 0xFF;

            for (ppEm = &G.pEnemy[0]; ppEm != G.ppEnemy_end; ppEm++)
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

        Gas_get(pEm);

        Em23_mouse_move(pEm);

        if (EF(pEm)->Attribute & EM23_ATTR_NECK_TRACK)
        {
            if (pEm->Neck_flg & NECK_FLG_CUSTOM_TARGET)
            {
                Rot_neck(pEm, pEm->Cdir_y);
            }
            else
            {
                Rot_neck_em(pEm, pEm->Cdir_y);
            }
        }

        pParts[6].Cdir_z += EF(pEm)->Neck_ctr;
        RotMatrix(&pParts[6].Cdir_x, &pParts[6].M);
        pParts[6].Cdir_z -= EF(pEm)->Neck_ctr;

        pParts[7].Cdir_z += EF(pEm)->Mouse_ctr;
        RotMatrix(&pParts[7].Cdir_x, &pParts[7].M);
        pParts[7].Cdir_z -= EF(pEm)->Mouse_ctr;

        if (!(EF(pEm)->Attribute & EM23_ATTR_CINE))
        {
            Player_stumble_ck(pEm);
        }

        if (MoveFlag(pEm, SEQ_EM_SE_MASK) == SEQ_EM_SE_REQ(2))
        {
            EF(pEm)->Earthquake_ctr = 1;
        }
        Earthquake_move(pEm);
        if (MoveFlag(pEm, SEQ_EM_SE_MASK) == SEQ_EM_SE_REQ(4))
        {
            EF(pEm)->Roar_cnt = 0x37;
        }
        Em_seq_sound(pEm);
        if (EF(pEm)->Roar_cnt)
        {
            EF(pEm)->Roar_cnt--;
        }

        if (EF(pEm)->Stumble_cnt)
        {
            EF(pEm)->Stumble_cnt--;
        }

        if (EF(pEm)->Dm_eff_func)
        {
            EF(pEm)->Dm_eff_func(pEm);
        }

        if (EF(pEm)->Rensha_cnt)
        {
            EF(pEm)->Rensha_cnt--;
        }

        if (EF(pEm)->Dm_timer)
        {
            EF(pEm)->Dm_timer--;
        }
        if (EF(pEm)->Bite_wait_cnt)
        {
            EF(pEm)->Bite_wait_cnt--;
        }
        pEm->Neck_no = 6;
    }
}

static VOID Em23_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register ULONG i;
    register PARTS_W* pParts = pEm->pSin_parts_ptr;
    register PARTS_NECK_FREE_WORK* pNeck;    // parts[5] free work: neck tracking state

    G.pPldamage_Em[0x23 - 0x10] = Em123_Pldm;

    *(ULONG*)&pEm->Routine_0 = EM_R0_MOVE;

    pEm->Damage_flg = 0;
    pEm->Sce_flg = SCE_FLG_CLEAR;
    pEm->Down_cnt = 0;
    if (SysFlag(SYS_WESTERN_VER))
    {
        if (SysFlag(SYS_EASY_MODE))
        {
            pEm->Life = Em23_life_flg40 + 25000;
        }
        else
        {
            pEm->Life = Em23_life_easy_flg40 + 25000;
        }
    }
    else if (SysFlag(SYS_EASY_MODE))
    {
        pEm->Life = Em23_life + 25000;
    }
    else
    {
        pEm->Life = Em23_life_easy + 25000;
    }

    pNeck = PartsNeck(&pEm->pSin_parts_ptr[5]);
    pEm->Neck_flg = 0;
    pEm->Neck_no = 5;
    pEm->pEnemy_neck = (ULONG*)&G.Player;
    pNeck->N_rot_y = 0;
    pNeck->N_rot_z = 0;
    pNeck->Add_dir_y = 20;
    pNeck->Add_dir_z = 20;
    pNeck->L_rot_y = 0x230;
    pNeck->L_rot_z = 0x138;

    for (i = 0; i < 22; i++)
    {
        pParts[i].Be_flg |= PARTS_BE_OWN_LIGHT | PARTS_BE_CUT_CK;
    }

    G.Player.pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
    G.Player.pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;

    SetMove(pEm, 1, 0, 0);
    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);

    EF(pEm)->Attribute = 0;
    EF(pEm)->Turn_cnt = 0;
    EF(pEm)->Def_x = EF(pEm)->Def_z = 0;
    EF(pEm)->Rno_bak = 0;
    EF(pEm)->Mouse_rtn = 0;
    EF(pEm)->Turn_flg = 0;
    EF(pEm)->Gget_rtn = 0;
    EF(pEm)->Earthquake_ctr = 0;
    EF(pEm)->Mouse_ctr = 0;
    EF(pEm)->Neck_ctr = 0;
    EF(pEm)->Stumble_cnt = 0;
    EF(pEm)->Head_rtn = 0;
    EF(pEm)->Dm_timer = 0;
    EF(pEm)->Dm_flg = 0;
    EF(pEm)->Dm_rtn_type = 0;
    EF(pEm)->Dm_eff_rtn = 0;
    EF(pEm)->Dm_eff_func = 0;
    EF(pEm)->Rensha_cnt = 0;
    EF(pEm)->Bite_wait_cnt = 0;

    pEm->Sce_free0 = 0;

    pEm->Be_flg |= (EM_BE_FALLING | SC_AT | EM_BE_OBJ_INTERACT);

    pEm->nOba = 3;
    pEm->Atd[1].Ofs_x = 450;
    pEm->Atd[1].Ofs_y = 0;
    pEm->Atd[1].Ofs_z = 0;
    pEm->Atd[1].At_w = pEm->Atd[1].W = 0x5AA;
    pEm->Atd[1].At_h = 0x7D0;
    pEm->Atd[1].At_d = pEm->Atd[1].D = 0x5AA;

    pEm->Atd[3].Ofs_x = -0x898;
    pEm->Atd[3].Ofs_y = 0;
    pEm->Atd[3].Ofs_z = 0;
    pEm->Atd[3].At_w = pEm->Atd[3].W = 0xAF0;
    pEm->Atd[3].At_h = 0x7D0;
    pEm->Atd[3].At_d = pEm->Atd[3].D = 0xAF0;

    pEm->Atd[2].Ofs_x = 0x76C;
    pEm->Atd[2].Ofs_y = 0;
    pEm->Atd[2].Ofs_z = 0;
    pEm->Atd[2].At_w = pEm->Atd[2].W = 0x3B6;
    pEm->Atd[2].At_h = 0x7D0;
    pEm->Atd[2].At_d = pEm->Atd[2].D = 0x3B6;

    pEm->Atd[0].Ofs_x = 0xBB8;
    pEm->Atd[0].Ofs_y = 0;
    pEm->Atd[0].Ofs_z = 0;
    pEm->Atd[0].At_w = pEm->Atd[0].W = 0x258;
    pEm->Atd[0].At_h = 0x7D0;
    pEm->Atd[0].At_d = pEm->Atd[0].D = 0x258;

    pEm->Eff_at_r = 0x44C;

    pEm->Be_flg |= EM_BE_HIT_PART_MASK;

    Kage_work_set(&pEm->pKage_work, 0, 0, 0, &pEm->Pos_x);
}

static VOID Em23_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Em23_mv_br[pEm->Routine_1](pEm);

    Mot_play_init(pEm, EF(pEm)->Rno_bak);
    EF(pEm)->Rno_bak = *(ULONG*)&pEm->Routine_0;

    Em23_mv[pEm->Routine_1](pEm, Kan, Seq);
}

static VOID Em23_ent_br(ENEMY_WORK* pEm)
{
}

static VOID Em23_ent(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        if (pEm->Sce_free0)
        {
            pEm->Routine_2++;
        }
        break;

    case EM23_ENT_ENTER:
        G.Status_flg |= STAT_CINESCO;
        G.Status_flg |= STAT_CAM_LOCK;
        EF(pEm)->Attribute |= EM23_ATTR_CINE;
        if (pEm->Move_cnt == 0x46)
        {
            Cut_change(0);
        }
        if (Mot_play_sp(pEm, 6, 0, JOINT_FWD))
        {
            Cut_change(1);
            pEm->Pos_z = -0x52DC;
            pEm->Routine_2++;
        }
        break;

    case EM23_ENT_TURN:
        if (Mot_play_sp(pEm, EM23_MOT_TURN_END, 0, JOINT_FWD))
        {
            G.Status_flg &= ~STAT_CINESCO;
            G.Status_flg &= ~STAT_CAM_LOCK;
            EF(pEm)->Attribute &= ~EM23_ATTR_CINE;
            EF(pEm)->Bite_wait_cnt = 110;
            pEm->Cdir_y += ANGLE_90;
            EF(pEm)->Attribute |= EM23_ATTR_NECK_TRACK;
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM23_R1_WALK, RNO_INIT);
        }
    }
}

static VOID Em23_walk_br(ENEMY_WORK* pEm)
{
    register OBJ_MODEL_WORK* pOm = &G.Ob_model[1];

    Em23_Bite(pEm);

    if (!EF(pEm)->Turn_cnt)
    {
        if (pEm->Pos_x < -0x45D5)
        {
            EF(pEm)->Turn_cnt = 1;
            EF(pEm)->Def_x = -0x45D5 - pEm->Pos_x;
            EF(pEm)->Def_z = 0;
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM23_R1_TURN, RNO_INIT);
            return;
        }
    }

    if (EF(pEm)->Turn_cnt == 1)
    {
        if (pEm->Pos_z > -0x1C9B)
        {
            EF(pEm)->Turn_cnt = 2;
            EF(pEm)->Def_x = 0;
            EF(pEm)->Def_z = pEm->Pos_z + 0x1C9B;
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM23_R1_TURN, RNO_INIT);
            return;
        }

        if (EF(pEm)->Stumble_cnt)
        {
            return;
        }

        if (Flg_ck(G.SaveData.Room_flg, ROOM_FLG_1) && EF(pEm)->Gget_rtn < 2)
        {
            pEm->Neck_flg |= NECK_FLG_CUSTOM_TARGET;
            pEm->Neck_point_x = pEm->Pos_x;
            pEm->Neck_point_y = pEm->Pos_y - 0x320;
            pEm->Neck_point_z = pOm->Pos_z;
        }

        if (G.Ob_model[1].Pos_z - pEm->Pos_z - 0x2328 < -0x78 && !EF(pEm)->Gget_rtn)
        {
            pEm->Neck_flg &= ~NECK_FLG_CUSTOM_TARGET;
        }

        if (Flg_ck(G.SaveData.Room_flg, ROOM_FLG_0))
        {
            if (G.Ob_model[1].Pos_z - pEm->Pos_z > 0x2198 && G.Ob_model[1].Pos_z - pEm->Pos_z < 0x2328 && !EF(pEm)->Gget_rtn)
            {
                EF(pEm)->Gget_rtn = 1;
                if (pEm->Routine_1 == EM23_R1_RUN)
                {
                    *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM23_R1_WALK, RNO_INIT);
                }
            }
            return;
        }
    }

    if (EF(pEm)->Gget_rtn == 0 || EF(pEm)->Gget_rtn == 7)
    {
        if (pEm->Routine_1 == EM23_R1_WALK)
        {
            if (EF(pEm)->Stumble_cnt)
            {
                *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM23_R1_RUN, RNO_INIT);
            }

            if (EF(pEm)->Bite_wait_cnt)
            {
                return;
            }
            // both arms test the same threshold; LOW_LIFE has no effect
            if (EF(pEm)->Attribute & EM23_ATTR_LOW_LIFE)
            {
                if (pEm->L_pl > 100)
                {
                    *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM23_R1_RUN, RNO_INIT);
                }
            }
            else if (pEm->L_pl > 100)
            {
                *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM23_R1_RUN, RNO_INIT);
            }
        }
        else if (!EF(pEm)->Stumble_cnt)
        {
            // never true: Gget_rtn is 0 or 7 here
            if (EF(pEm)->Gget_rtn != 0 && EF(pEm)->Gget_rtn != 7)
            {
                *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM23_R1_WALK, RNO_INIT);
            }

            if (pEm->L_pl < 90)
            {
                *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM23_R1_WALK, RNO_INIT);
            }

            if (EF(pEm)->Bite_wait_cnt)
            {
                *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM23_R1_WALK, RNO_INIT);
            }
        }
    }
}

static VOID Em23_walk(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!pEm->Routine_2)
    {
        Mot_play_sp(pEm, 0, 0x20, JOINT_FWD);
    }
}

static VOID Em23_run_br(ENEMY_WORK* pEm)
{
    Em23_Bite(pEm);

    if (EF(pEm)->Turn_cnt == 1 && G.Ob_model[1].Pos_z - pEm->Pos_z < 0x251C)
    {
        *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM23_R1_WALK, RNO_INIT);
    }

    if (pEm->L_pl < 90)
    {
        *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM23_R1_WALK, RNO_INIT);
    }

    if (EF(pEm)->Bite_wait_cnt)
    {
        *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM23_R1_WALK, RNO_INIT);
    }
}

static VOID Em23_run(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!pEm->Routine_2)
    {
        if (Mot_play_sp(pEm, 1, 4, JOINT_FWD))
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM23_R1_RUN, RNO_INIT);
        }
    }
}

static VOID Em23_turn_br(ENEMY_WORK* pEm)
{
}

static VOID Em23_turn(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register ULONG Tmp;    // motion-finished flag; two steps summed while stumbling

    Em23_Bite(pEm);

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        Snd_se_enem(4, pEm);
        pEm->Routine_2++;
    case EM23_TURN_ENTER:
        if (EF(pEm)->Stumble_cnt)
        {
            Tmp = Mot_play_sp(pEm, EM23_MOT_TURN_START, 0x10, JOINT_FWD) + Mot_play_sp(pEm, EM23_MOT_TURN_START, 0x10, JOINT_FWD);
        }
        else
        {
            Tmp = Mot_play_sp(pEm, EM23_MOT_TURN_START, 0x10, JOINT_FWD);
        }
        pEm->Routine_2 += (Tmp != 0);
        EF(pEm)->Turn_flg = 1;
        break;

    case EM23_TURN_EXIT:
        if (EF(pEm)->Stumble_cnt)
        {
            Tmp = Mot_play_sp(pEm, EM23_MOT_TURN_END, 0, JOINT_FWD) + Mot_play_sp(pEm, EM23_MOT_TURN_END, 0, JOINT_FWD);
        }
        else
        {
            Tmp = Mot_play_sp(pEm, EM23_MOT_TURN_END, 0, JOINT_FWD);
        }

        if (EF(pEm)->Turn_cnt == 2 && pEm->Move_no == EM23_MOT_TURN_END && pEm->Move_cnt >= 0x72)
        {
            EF(pEm)->Attribute |= EM23_ATTR_LAST_FORM;
        }

        if (Tmp)
        {
            pEm->Cdir_y += ANGLE_90;
            EF(pEm)->Turn_flg = 0;

            if (EF(pEm)->Turn_cnt == 2)
            {
                *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM23_R1_LAST, RNO_INIT);
                EF(pEm)->Dm_timer = 0xFF;
            }
            else
            {
                *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM23_R1_WALK, RNO_INIT);
            }
        }
    }

    if (EF(pEm)->Def_x > 0)
    {
        pEm->Pos_x += 6;
        EF(pEm)->Def_x -= 6;
    }
    if (EF(pEm)->Def_z > 0)
    {
        pEm->Pos_z -= 6;
        EF(pEm)->Def_z -= 6;
    }
}

static VOID Em23_Chit_br(ENEMY_WORK* pEm)
{
}

static VOID Em23_Chit(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        G.Status_flg |= STAT_CAM_LOCK;
        Cut_change((StatFlag(STAT_SCENARIO_B) && Flg_ck(G.SaveData.Zapping_flg, ZAPPING_EVENT_16)) ? 14 : 7);
        Main.Bg_chg_flg = BG_CHG_NEW_CUT;

        G.Ob_model[1].Be_flg = 0;
        EF(pEm)->Attribute |= EM23_ATTR_CINE;
        G.Player.Routine_0 = PL_R0_EM_DAMAGE;
        G.Player.Routine_1 = PL_R1_EMDM_0;
        *(USHORT*)&G.Player.Routine_2 = RNO_INIT;
        G.Player.Life = -1;

        pEm->Pos_x = -0x5A26;
        EF(pEm)->Attribute &= ~EM23_ATTR_NECK_TRACK;
        EF(pEm)->Neck_ctr = 0;
        EF(pEm)->Mouse_ctr = 0;
        EF(pEm)->Mouse_rtn = 0;
        G.Player.pEnemy_ptr = (ULONG*)pEm;
        G.Player.Pos_x = pEm->Pos_x + 10643;
        G.Player.Pos_z = -915;

        G.Player.pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
        G.Player.pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;

        pEm->Be_flg |= (EM_BE_DYING | SC_AT | EM_BE_GRAPPLE_OK);
        G.Player.Be_flg |= (SC_AT | EM_BE_GRAPPLE_OK);
        G.Player.Damage_cnt |= DAMAGE_CNT_HOLD;

        pEm->Routine_2++;
    case EM23_KILL_GRAB:
        Mot_play_sp(pEm, 4, 0, JOINT_FWD);
        if (pEm->Move_cnt == 0xD)
        {
            G.System_flg |= SYS_GAME_OVER;
            G.System_flg |= SYS_DIE_BLOOD;
            Set_base_pos(&G.Player, Kan, Seq, JOINT_FWD);
            pEm->Routine_2++;
            G.Player.Timer0 = 1;
            G.Player.Cdir_y = pEm->Cdir_y;
        }

        break;

    case EM23_KILL_SHAKE:
        Null_pos_set(pEm, Kan, Seq, JOINT_FWD);
        if (Mot_play_sp(pEm, 5, 0, JOINT_FWD))
        {
            G.Player.Be_flg |= DISP_OFF;
            pEm->Routine_2++;
        }
        break;

    case EM23_KILL_HOLD:
        Null_pos_set(pEm, Kan, Seq, JOINT_FWD);
        Mot_play(pEm, 0xB, 0, JOINT_FWD);
    }
}

static VOID Em23_haziki_br(ENEMY_WORK* pEm)
{
}

static VOID Em23_haziki(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
}

static VOID Em23_taiki_br(ENEMY_WORK* pEm)
{
}

static VOID Em23_taiki(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
}

static VOID Em23_last_br(ENEMY_WORK* pEm)
{
}

static VOID Em23_last(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        Em23_Bite(pEm);
        EF(pEm)->Dm_timer = 0xFF;
        Mot_play_sp(pEm, 0, 0x20, JOINT_FWD);
        EF(pEm)->Attribute |= EM23_ATTR_LAST_FORM;
        if (pEm->Move_cnt > 0x42)
        {
            pEm->Routine_2++;
        }
        break;

    case EM23_LAST_END:
        EF(pEm)->Attribute |= EM23_ATTR_CINE;
        EF(pEm)->Attribute &= ~EM23_ATTR_LAST_FORM;

        if (G.Player.Life < 0)
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM23_R1_WAIT, RNO_INIT);
        }
        else
        {
            EF(pEm)->Attribute |= EM23_ATTR_NECK_TRACK;
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM23_R1_KILL, RNO_INIT);
        }
    }
}

static VOID Em23_Bite(ENEMY_WORK* pEm)
{
    if (G.Player.At_em_flg && !StatFlag(STAT_CINESCO) && !G.Player.Damage_cnt &&
        !S8(EF(pEm)->Mouse_rtn) && !(pEm->Neck_flg & NECK_FLG_CUSTOM_TARGET) &&
        (EF(pEm)->Gget_rtn == 0 || EF(pEm)->Gget_rtn == 7))
    {
        EF(pEm)->Mouse_rtn = 1;
    }
}

static VOID Em23_mouse_move(ENEMY_WORK* pEm)
{
    SVECTOR Svec;    // unused; stack slot

    // steps 1-3 move the offsets out, 4-5 move them back
    switch (S8(EF(pEm)->Mouse_rtn))
    {
    case 0:
        break;

    case 1:
        pEm->Timer0 = 0;
        EF(pEm)->Mouse_rtn++;

    case 2:
        pEm->Timer0++;
        EF(pEm)->Neck_ctr += Em23_get_spd(4, pEm->Timer0, 0x14);
        EF(pEm)->Mouse_ctr += Em23_get_spd(4, pEm->Timer0, -0x64);
        if (pEm->Timer0 == 4)
        {
            pEm->Timer0 = 0;
            EF(pEm)->Mouse_rtn++;
        }
        break;

    case 3:
        pEm->Timer0++;
        EF(pEm)->Neck_ctr += Em23_get_spd_r(4, pEm->Timer0, 0x14);
        EF(pEm)->Mouse_ctr += Em23_get_spd_r(4, pEm->Timer0, -0x64);
        if (pEm->Timer0 == 4)
        {
            pEm->Timer0 = 0;
            EF(pEm)->Mouse_rtn++;
        }
        break;

    case 4:
        pEm->Timer0++;
        EF(pEm)->Neck_ctr += Em23_get_spd(3, pEm->Timer0, -0x14);
        EF(pEm)->Mouse_ctr += Em23_get_spd(3, pEm->Timer0, 0x64);
        if (pEm->Timer0 == 3)
        {
            pEm->Timer0 = 0;
            EF(pEm)->Mouse_rtn++;
        }

        Pl_bite_dm(pEm);
        break;

    case 5:
        pEm->Timer0++;
        EF(pEm)->Neck_ctr += Em23_get_spd_r(3, pEm->Timer0, -0x14);
        EF(pEm)->Mouse_ctr += Em23_get_spd_r(3, pEm->Timer0, 0x64);
        if (pEm->Timer0 == 3)
        {
            pEm->Timer0 = 0;
            EF(pEm)->Mouse_rtn = 0;
        }
        Pl_bite_dm(pEm);
        break;
    }
}

static ULONG Pl_bite_dm(ENEMY_WORK* pEm)
{
    if (G.Player.At_em_flg && !G.Player.Damage_cnt)
    {
        G.Player.pEnemy_ptr = (ULONG*)pEm;
        *(ULONG*)&G.Player.Routine_0 = SetActorState(PL_R0_EM_DAMAGE, EM23_PL_BITE_F, RNO_INIT);

        if (Cdir_ck(pEm, &G.Player))
        {
            G.Player.Routine_1++;
        }

        if (pEm->Pos_z > -0x2328)
        {
            if (Cdir_ck(pEm, &G.Player))
            {
                Goto01((ENEMY_WORK*)&G.Player, 0, (ANGLE_90 + ANGLE_45));
            }
            else
            {
                Goto01((ENEMY_WORK*)&G.Player, ANGLE_180, (ANGLE_90 + ANGLE_45));
            }
        }
        else
        {
            if (pEm->Pos_x > -0x3CF0)
            {
                if (Cdir_ck(pEm, &G.Player))
                {
                    Goto01((ENEMY_WORK*)&G.Player, ANGLE_180, (ANGLE_90 + ANGLE_45));
                }
                else
                {
                    Goto01((ENEMY_WORK*)&G.Player, 0, (ANGLE_90 + ANGLE_45));
                }
            }
            else
            {
                if (Cdir_ck(pEm, &G.Player))
                {
                    Goto01((ENEMY_WORK*)&G.Player, ANGLE_270, (ANGLE_90 + ANGLE_45));
                }
                else
                {
                    Goto01((ENEMY_WORK*)&G.Player, ANGLE_90, (ANGLE_90 + ANGLE_45));
                }
            }
        }

        Em23_add_dm((EF(pEm)->Attribute & EM23_ATTR_LOW_LIFE) ? EM23_BITE_DAMAGE_LOW : EM23_BITE_DAMAGE);
        EF(pEm)->Bite_wait_cnt = 70;
        EF(pEm)->Dm_eff_rtn = 0;
        Bite_blood(pEm);
    }
}

static ULONG Player_stumble_ck(ENEMY_WORK* pEm)
{
    register PARTS_W* pParts = pEm->pSin_parts_ptr;
    register LONG x;    // player x relative to part 0
    register LONG z;    // player z relative to part 0

    if (!G.Player.Damage_cnt)
    {
        x = G.Player.Pos_x - pParts->Workm.t[0];
        z = G.Player.Pos_z - pParts->Workm.t[2];

        if (SquareRoot0(x * x + z * z) < 0x1450)
        {
            EF(pEm)->Attribute |= EM23_ATTR_CINE;
            EF(pEm)->Stumble_cnt = 8;

            G.Player.pEnemy_ptr = (ULONG*)pEm;
            *(ULONG*)&G.Player.Routine_0 = SetActorState(PL_R0_EM_DAMAGE, EM23_PL_STUMBLE, RNO_INIT);
            pEm->Be_flg |= (EM_BE_DYING | SC_AT | EM_BE_GRAPPLE_OK);
            G.Player.Be_flg |= (SC_AT | EM_BE_GRAPPLE_OK);
            G.Player.Damage_cnt |= DAMAGE_CNT_HOLD;
            G.Player.Life = -1;
        }
    }
}

static ULONG Gas_get(ENEMY_WORK* pEm)
{
    register PARTS_W* pParts = pEm->pSin_parts_ptr;
    register OBJ_MODEL_WORK* pOm = &G.Ob_model[1];    // the object pulled into the mouth
    MATRIX Loc_m;                                     // pOm's matrix relative to parts[6]
    VECTOR Vec;                                       // unused; stack slot
    SVECTOR Svec1 = { 0, 0, 0, 0 };                   // zero rotation offset
    SVECTOR Svec2;                                    // unused; stack slot

    switch (EF(pEm)->Gget_rtn)
    {
    case 0:
        break;

    case 1:
        pEm->Timer1 = 0;
        Flg_on(G.SaveData.Room_flg, ROOM_FLG_29);
        EF(pEm)->Gget_rtn++;

    // Timer1 runs 0..R-1 from here: get_spd ends short of Dir and get_spd_r's step 0 adds all of Dir
    case 2:
        EF(pEm)->Neck_ctr += Em23_get_spd(0xD, pEm->Timer1, 0xF0);
        EF(pEm)->Mouse_ctr += Em23_get_spd(0xD, pEm->Timer1, -0x140);
        pEm->Timer1++;
        if (pOm->Pos_z - pEm->Pos_z < 0x1FA4)
        {
            pOm->Pos_z = pEm->Pos_z + 0x1FA4;
        }

        if (pEm->Timer1 == 0xD)
        {
            pEm->Timer1 = 0;
            pOm->pSuper = (ULONG*)&pParts[6].Workm;

            pEm->Neck_flg &= ~NECK_FLG_CUSTOM_TARGET;
            MulLMatrix(&pParts[6].Workm, &pOm->Workm, &Loc_m);
            pOm->Pos_x = Loc_m.t[0];
            pOm->Pos_y = Loc_m.t[1];
            pOm->Pos_z = Loc_m.t[2];
            pOm->Workm = Loc_m;
            Rot_add_matrix(&pOm->Pos_x, &pOm->Cdir_x, &pOm->Workm, &Svec1);

            EF(pEm)->Gget_rtn++;
        }
        break;

    case 3:
        EF(pEm)->Neck_ctr += Em23_get_spd(6, pEm->Timer1, -0x8C);
        EF(pEm)->Mouse_ctr += Em23_get_spd(6, pEm->Timer1, -0x3C);
        pEm->Timer1++;
        if (pOm->Pos_x != 0x6D6)
        {
            Approach_one(&pOm->Pos_x, 0x6D6, 0x46);
        }
        if (pEm->Timer1 == 6)
        {
            pEm->Timer1 = 0;
            EF(pEm)->Gget_rtn++;
        }
        break;

    case 4:
        EF(pEm)->Neck_ctr += Em23_get_spd_r(6, pEm->Timer1, -0x8C);
        EF(pEm)->Mouse_ctr += Em23_get_spd_r(6, pEm->Timer1, -0x3C);
        pEm->Timer1++;
        if (pOm->Pos_x != 0x6D6)
        {
            Approach_one(&pOm->Pos_x, 0x6D6, 0x91);
        }
        if (pOm->Pos_y != -0xD2)
        {
            Approach_one(&pOm->Pos_y, -0xD2, 0x19);
        }
        if (pEm->Timer1 == 6)
        {
            pEm->Timer1 = 0;
            EF(pEm)->Gget_rtn++;
        }
        break;

    case 5:
        EF(pEm)->Neck_ctr += Em23_get_spd(7, pEm->Timer1, 0x4B);
        EF(pEm)->Mouse_ctr += Em23_get_spd(7, pEm->Timer1, 0x64);
        pEm->Timer1++;
        if (pOm->Pos_x != 0x6D6)
        {
            Approach_one(&pOm->Pos_x, 0x6D6, 0x64);
        }
        if (pOm->Pos_y != -0xD2)
        {
            Approach_one(&pOm->Pos_y, -0xD2, 0x37);
        }
        if (pEm->Timer1 == 7)
        {
            pEm->Timer1 = 0;
            EF(pEm)->Gget_rtn++;
        }
        break;

    case 6:
        EF(pEm)->Neck_ctr += Em23_get_spd_r(7, pEm->Timer1, 0x4B);
        EF(pEm)->Mouse_ctr += Em23_get_spd_r(7, pEm->Timer1, 0x64);
        pEm->Timer1++;
        if (pEm->Timer1 == 7)
        {
            pEm->Timer1 = 0;
            EF(pEm)->Gget_rtn++;
        }
        break;

    case 7:
        if (pOm->Pos_x != 0x6D6)
        {
            Approach_one(&pOm->Pos_x, 0x6D6, 0x64);
        }
        if (pOm->Pos_y != -0xD2)
        {
            Approach_one(&pOm->Pos_y, -0xD2, 0x1E);
        }
        break;
    }
}

static LONG Em23_get_spd(LONG Rtime, LONG Ntime, LONG Dir)
{
    register LONG Ntime2;

    if (!Ntime)
    {
        return 0;
    }

    Ntime2 = Ntime - 1;
    return Dir * Ntime * Ntime / (Rtime * Rtime) - Dir * Ntime2 * Ntime2 / (Rtime * Rtime);
}

static LONG Em23_get_spd_r(LONG Rtime, LONG Ntime, LONG Dir)
{
    register LONG Ntime2;    // unused

    if (!Ntime)
    {
        return Dir;
    }

    Ntime = Rtime - Ntime + 1;

    return Dir * Ntime * Ntime / (Rtime * Rtime) - Dir * (Ntime - 1) * (Ntime - 1) / (Rtime * Rtime);
}

static VOID Earthquake_move(ENEMY_WORK* pEm)
{
    switch (EF(pEm)->Earthquake_ctr)
    {
    case 0:
        break;

    case 1:
        Pad_vib_fade_set(10, 120, 50, 0);
        pEm->Timer2 = 2;
        EF(pEm)->Earthquake_ctr++;
    case 2:
        if (--S8(pEm->Timer2) == 0)
        {
            EF(pEm)->Earthquake_ctr++;
        }
        break;

    case 3:
        pEm->Timer2 = 5;
        G.Status_flg |= STAT_QUAKE_LARGE;
        EF(pEm)->Earthquake_ctr++;

    case 4:
        if (--S8(pEm->Timer2) == 0)
        {
            pEm->Timer2 = 10;
            Pad_vib_fade_set(8, 85, 40, 0);
            G.Status_flg &= ~STAT_QUAKE_LARGE;
            G.Status_flg |= STAT_QUAKE_SMALL;
            EF(pEm)->Earthquake_ctr++;
        }
        break;

    case 5:
        if (--S8(pEm->Timer2) == 0)
        {
            G.Status_flg &= ~STAT_QUAKE_SMALL;
            EF(pEm)->Earthquake_ctr = 0;
        }
    }
}

static VOID Em23_damage_ck(ENEMY_WORK* pEm)
{
    if (pEm->Life < 25000)
    {
        EF(pEm)->Attribute |= EM23_ATTR_LOW_LIFE;
    }

    if (G.Player.Life >= 0)
    {
        if (EF(pEm)->Gget_rtn == 7)
        {
            if (EF(pEm)->Dm_rtn_type != ITEM_01)
            {
                pEm->Damage_no = 1;
                return;
            }
        }
        else
        {
            if ((EF(pEm)->Attribute & EM23_ATTR_LAST_FORM) && G.SaveData.Cut_no == 8)
            {
                if (pEm->Life < 25000)
                {
                    if (StatFlag(STAT_SCENARIO_B))
                    {
                        EF(pEm)->Mouse_ctr = 0;
                        EF(pEm)->Neck_ctr = 0;
                        EF(pEm)->Mouse_rtn = 0;
                        pEm->Damage_no = 3;
                    }
                    else
                    {
                        EF(pEm)->Mouse_rtn = 0;
                        pEm->Damage_no = 2;
                    }
                    return;
                }
            }

            if (!S8(EF(pEm)->Turn_flg) && !EF(pEm)->Dm_timer && !(Rnd() & 3))
            {
                pEm->Damage_no = 4;
                EF(pEm)->Dm_timer = (Rnd() & 0x3F) + 0x78;
                return;
            }
        }
    }
    pEm->Damage_no = 0;
}

static VOID Em23_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (pEm->Routine_1 != EM23_DM_HANDLED)
    {
        EF(pEm)->Dm_rtn_type = pEm->Routine_1;
        pEm->Routine_1 = EM23_DM_HANDLED;
        Em23_damage_ck(pEm);
        if (pEm->Move_cnt > 1)
        {
            pEm->Move_cnt -= 2;
        }
    }

    Em23_damage[pEm->Damage_no](pEm, Kan, Seq);
}

static VOID Em23_dm_no(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    // upper half of the word: Roar_cnt, Rensha_cnt
    if (!(*(ULONG*)&EF(pEm)->Dm_rtn_type & 0xFFFF0000))
    {
        Snd_se_enem(5, pEm);
    }
    Dm_eff(pEm);

    *(ULONG*)&pEm->Routine_0 = pEm->Tmp_routine;
    if (pEm->Routine_0 == EM_R0_MOVE)
    {
        Em23_mv_br[pEm->Routine_1](pEm);
        Em23_mv[pEm->Routine_1](pEm, Kan, Seq);
    }
}

static VOID Em23_explosion(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pParts = pEm->pSin_parts_ptr;
    register OBJ_MODEL_WORK* pOm = &G.Ob_model[1];    // the object blown free
    SVECTOR Svec = { 0, 0, 0, 0 };                    // zero rotation offset
    static INT Dir;                                   // heading the enemy turns toward; 0xCA0 approaches x, else z
    static SHORT Spd_add;                             // added to Spd_x each frame; starts at 0x28, drops by 2 to 0

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        Snd_se_enem(4, pEm);
        Em_dead_flg_on(pEm);
        G.Status_flg |= STAT_CAM_LOCK;

        if ((G.SaveData.Cut_no == 6 || G.SaveData.Cut_no == 13) && pEm->Pos_z < -0x33F4)
        {
            EF(pEm)->Attribute |= EM23_ATTR_CAM_SWAP;
            G.Player.Be_flg |= (KAGE_MASK | DISP_OFF);
            Cut_change(5);
            Main.Bg_chg_flg = BG_CHG_NEW_CUT;
        }
        else
        {
            EF(pEm)->Attribute &= ~EM23_ATTR_CAM_SWAP;
        }
        G.Status_flg |= STAT_QUAKE_LARGE;
        EF(pEm)->Earthquake_ctr = 1;
        EF(pEm)->Gget_rtn = 0xD;
        EF(pEm)->Attribute |= EM23_ATTR_CINE;
        EF(pEm)->Neck_ctr = 0;
        EF(pEm)->Mouse_ctr = 0;
        EF(pEm)->Mouse_rtn = 0;
        pEm->Be_flg |= (EM_BE_DYING | SC_AT | EM_BE_JOINT_EXTRA);
        pEm->Size = 0xE5E;
        pEm->Damage_cnt |= DAMAGE_CNT_HOLD;

        pOm->pSuper = (ULONG*)&GsIDMATRIX;
        pOm->Pos_x = pOm->Workm.t[0];
        pOm->Pos_y = pOm->Workm.t[1];
        pOm->Pos_z = pOm->Workm.t[2];
        Rot_add_matrix(&pOm->Pos_x, &pOm->Cdir_x, &pOm->Workm, &Svec);
        Pad_vib_set0(8, 3);
        Pad_vib_fade_set(50, 255, 0, 0);

        Om_explosion_set(pOm);
        Em_explosion_set(pEm, &pParts[7]);

        Main.Vloop = 4;
        Explosion_blood(pEm);
        Gas_explosion(pEm, 0);
        SoundEffect(SE_BANK_ROOM, 0x0F, SE_3D, &pEm->Pos_x);

        pEm->Timer3 = 9;
        EF(pEm)->Head_rtn = 1;
        Dir = pEm->Cdir_y + 0xA0;
        if (pEm->Cdir_y == ANGLE_270)
        {
            if (pEm->Pos_z > -0xBB8)
            {
                pEm->Pos_z = -0xBB8;
            }
            if (pEm->Move_no == EM23_MOT_TURN_START)
            {
                pEm->Cdir_y += (pEm->Move_cnt << 9) / 150;
            }

            if (pEm->Move_no == EM23_MOT_TURN_END)
            {
                pEm->Cdir_y += ANGLE_45 + (pEm->Move_cnt << 9) / 150;
            }
        }

        if (pEm->Pos_x > -0x5AFF)
        {
            pEm->Pos_z -= 1000;
        }
        pEm->Routine_2++;
        Spd_add = 0x28;
        pEm->Spd_x = -0x1F4;

    case EM23_BURST_FALL:
        if (Mot_play_sp(pEm, 9, 0, JOINT_FWD))
        {
            if (EF(pEm)->Attribute & EM23_ATTR_CAM_SWAP)
            {
                EF(pEm)->Attribute &= ~EM23_ATTR_CAM_SWAP;
                Cut_change((StatFlag(STAT_SCENARIO_B) && Flg_ck(G.SaveData.Zapping_flg, ZAPPING_EVENT_16)) ? 13 : 6);
                Main.Bg_chg_flg = BG_CHG_NEW_CUT;
                G.Player.Be_flg &= ~(KAGE_MASK | DISP_OFF);
            }
            pEm->Routine_2++;
        }
        if (pEm->Move_cnt == 0x1F)
        {
            G.Status_flg |= STAT_QUAKE_LARGE;
            EF(pEm)->Earthquake_ctr = 1;
        }

        if (pEm->Timer3 > 0)
        {
            pEm->Timer3--;
        }
        else
        {
            pOm->Be_flg = 0;
        }

        pEm->Spd_x += Spd_add;
        if (Spd_add)
        {
            Spd_add -= 2;
        }
        Add_speedXZ(pEm, ANGLE_180);

        if (Dir == (ANGLE_270 + 160))
        {
            if (pEm->Pos_x != -0x64C8)
            {
                Approach_one(&pEm->Pos_x, -0x64C8, 0xC8);
            }
        }
        else
        {
            if (pEm->Pos_z != 0x258)
            {
                Approach_one(&pEm->Pos_z, 0x258, 0xC8);
            }
        }
        Goto01(pEm, Dir, 0x4B);
        if (pEm->Size > 0xD96)
        {
            pEm->Size -= 0x14;
        }
        else
        {
            pEm->Size = 0xD96;
        }
        break;

    case EM23_BURST_NECK_OFF:
        EF(pEm)->Attribute &= ~EM23_ATTR_NECK_TRACK;

        pEm->Routine_2++;
        break;

    case EM23_BURST_DONE:
        pEm->Type |= EM_TYPE_SCE_FLG;
        Flg_on(G.SaveData.Room_flg, ROOM_FLG_30);
        EF(pEm)->Neck_ctr = 0;
        EF(pEm)->Mouse_ctr = 0;
        EF(pEm)->Mouse_rtn = 0;
        Main.Vloop = 2;
        G.Status_flg &= ~STAT_CAM_LOCK;
    }
}

static VOID Em23_dm_escape(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        G.Status_flg |= STAT_CINESCO;
        G.Stop_flg |= STOP_PAD;
        G.Status_flg |= STAT_CAM_LOCK;
        pEm->Damage_cnt |= DAMAGE_CNT_HOLD;
        EF(pEm)->Attribute |= EM23_ATTR_CINE;

        pEm->Routine_2++;
        break;

    case EM23_ESCAPE_WAIT_BG:
        if (StatFlag(STAT_BG_HOLD))
        {
            break;
        }

        G.Player.Be_flg |= (KAGE_MASK | DISP_OFF);
        Cut_change(9);
        Main.Bg_chg_flg = BG_CHG_NEW_CUT;

        if (S8(EF(pEm)->Turn_flg))
        {
            pEm->Pos_x = -0x4E9D;
            pEm->Pos_z = -0x388;

            pEm->Cdir_y = ANGLE_270;
        }
        else
        {
            pEm->Cdir_y -= ANGLE_90;
        }

        pEm->Routine_2++;
    case EM23_ESCAPE_RETREAT:
        if (Mot_play_sp(pEm, 7, 0, JOINT_FWD))
        {
            pEm->Routine_2++;
            pEm->Timer3 = 0;
            SoundEffect(SE_BANK_ROOM, 0x0E, SE_3D, &pEm->Pos_x);
        }
        break;

    case EM23_ESCAPE_REPEAT:
        pEm->Timer3 += Mot_play_sp(pEm, 1, 7, JOINT_FWD);

        if (pEm->Timer3 == 4)
        {
            EF(pEm)->Attribute |= EM23_ATTR_ESCAPE_SET;
        }
        if (pEm->Timer3 == 5)
        {
            pEm->Routine_2++;
            Cut_change(8);
            Main.Bg_chg_flg = BG_CHG_NEW_CUT;
            G.Status_flg &= ~STAT_CAM_LOCK;
            G.Status_flg &= ~STAT_CINESCO;
            G.Stop_flg &= ~STOP_PAD;
            pEm->Type |= EM_TYPE_SCE_FLG;
            G.Player.Be_flg &= ~(KAGE_MASK | DISP_OFF);
            Mot_play_sp(pEm, 8, 0, JOINT_FWD);
        }
        break;

    case EM23_ESCAPE_DONE:
        break;
    }
}

static VOID Em23_died(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        Em_dead_flg_on(pEm);

        G.Status_flg |= STAT_CINESCO;
        G.Stop_flg |= STOP_PAD;
        G.Status_flg |= STAT_CAM_LOCK;
        pEm->Damage_cnt |= DAMAGE_CNT_HOLD;
        EF(pEm)->Attribute |= EM23_ATTR_CINE;
        pEm->Routine_3 = RNO_INIT;
        pEm->Neck_flg |= NECK_FLG_CUSTOM_TARGET;
        pEm->Neck_point_x = -0x2420;
        pEm->Neck_point_y = -0x708;
        pEm->Neck_point_z = 0x3CA;
        pEm->Routine_2++;

    case EM23_DIED_WAIT_BG:
        if (StatFlag(STAT_BG_HOLD))
        {
            break;
        }

        if (S8(EF(pEm)->Turn_flg))
        {
            pEm->Pos_x = -0x4E9D;
            pEm->Pos_z = -0x388;
            pEm->Cdir_y = ANGLE_360;
        }

        G.Player.Be_flg |= (KAGE_MASK | DISP_OFF);
        Cut_change((StatFlag(STAT_SCENARIO_B) && Flg_ck(G.SaveData.Zapping_flg, ZAPPING_EVENT_16)) ? 14 : 7);
        Main.Bg_chg_flg = BG_CHG_NEW_CUT;
        pEm->Routine_2++;

    case EM23_DIED_DYING:
        if (!pEm->Routine_3)
        {
            pEm->Routine_3 = Approach_one(&pEm->Pos_z, 0, 0x14);
        }
        if (Mot_play_sp(pEm, 8, 0, JOINT_FWD))
        {
            pEm->Type |= EM_TYPE_SCE_FLG;
            Cut_change(8);
            Main.Bg_chg_flg = BG_CHG_NEW_CUT;
            G.Status_flg &= ~STAT_CAM_LOCK;
            G.Status_flg &= ~STAT_CINESCO;
            G.Stop_flg &= ~STOP_PAD;
            G.Player.Be_flg &= ~(KAGE_MASK | DISP_OFF);

            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM23_R1_WAIT, RNO_INIT);
            pEm->Atd[3].Ofs_x = -0x7D0;
            pEm->Atd[3].Ofs_y = 0;
            pEm->Atd[3].Ofs_z = 0x1B58;
            pEm->Atd[3].At_w = pEm->Atd[3].W = 0x1BEE;
            pEm->Atd[3].At_h = 0x7D0;
            pEm->Atd[3].At_d = pEm->Atd[3].D = 0x1BEE;

            pEm->Atd[1].Ofs_x = -0x96;
            pEm->Atd[1].Ofs_y = 0;
            pEm->Atd[1].Ofs_z = 0x12C0;
            pEm->Atd[1].At_w = pEm->Atd[1].W = 0x157C;
            pEm->Atd[1].At_h = 0x7D0;
            pEm->Atd[1].At_d = pEm->Atd[1].D = 0x157C;
        }
    }
}

static VOID Em23_dm(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        if (!EF(pEm)->Roar_cnt)
        {
            Snd_se_enem(0, pEm);
        }
        pEm->Damage_cnt |= DAMAGE_CNT_HOLD;
        Dm_eff(pEm);
        pEm->Routine_2++;

    case EM23_DM_FLINCH_PLAY:
        if (Mot_play_sp(pEm, 0xA, 3, JOINT_FWD))
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM23_R1_WALK, RNO_INIT);
            pEm->Damage_cnt &= ~DAMAGE_CNT_HOLD;
        }
    }
}

static VOID Em23_die_ck(ENEMY_WORK* pEm)
{
    pEm->Damage_no = 0;
}

static VOID Em23_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (pEm->Routine_1 != EM23_DM_HANDLED)
    {
        pEm->Routine_1 = EM23_DM_HANDLED;
        Em23_die_ck(pEm);
    }

    Em23_die[pEm->Damage_no](pEm, Kan, Seq);
}

static VOID Em23_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
}

VOID Em123_Pldm(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Em23_pldm_tbl[pEm->Routine_1](pEm, Kan, Seq);
}

static VOID Em23_Pl_die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        Pad_vib_fade_set(10, 40, 150, 11);
        Pad_vib_set0(3, 22);
        Pad_vib_set0(3, 26);
        Pad_vib_fade_set(65, 240, 120, 21);
        Pad_vib_fade_set(10, 245, 70, 86);
        Pad_vib_fade_set(5, 70, 140, 106);
        Pad_vib_set0(3, 110);
        Pad_vib_fade_set(20, 255, 120, 108);
        Pad_vib_fade_set(20, 190, 100, 128);
        Pad_vib_fade_set(145, 160, 30, 148);

        pEm->Timer0 = 0;
        G.Stop_flg |= STOP_PAD;
        pEm->Routine_2++;
    case EM23_PL_DIE_HOLD:
        pEm->Move_cnt = 0;
        SetMove(pEm, 2, 0, 3);
        JointMove(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, JOINT_FWD, 0x400);
        if (pEm->Timer0)
        {
            SetMove(pEm, 1, 0, 0);
            pEm->Routine_2++;
        }
        break;

    case EM23_PL_DIE_FALL:
        Null_pos_set(pEm, Kan, Seq, JOINT_FWD);
        if (pEm->Move_cnt == 3)
        {
            SoundEffect(SE_BANK_CORE, SOUND_CORE_PL2, SE_3D, &pEm->Pos_x);
        }
        pEm->Routine_2 += JointMove(pEm, Kan, Seq, JOINT_FWD, ONE);
        break;

    case EM23_PL_DIE_DEAD:
        G.Player.Damage_cnt = DAMAGE_CNT_HOLD;
    }
}

static VOID Em23_Pl_stumble(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register ENEMY_WORK* pWani = (ENEMY_WORK*)pEm->pEnemy_ptr;    // the enemy holding the player (pEm)
    register SHORT Dir;                                           // heading from that enemy to the player

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SoundEffect(SE_BANK_CORE, SOUND_CORE_PL3, SE_3D, &pEm->Pos_x);
        Pad_vib_fade_set(53, 240, 40, 0);

        SetMove(pEm, 0, 3, 0);
        G.System_flg |= SYS_GAME_OVER;
        pEm->Routine_3 = RNO_INIT;
        pEm->Routine_2++;
    case EM23_PL_STUMBLE_FALL:
        if (pEm->Routine_3 < EM23_PL_STUMBLE_BLOOD_STAGES)
        {
            Pl_stumble_blood(pEm->Routine_3);
            pEm->Routine_3++;
        }
        Dir = Direction_ck(pWani->Pos_x, pWani->Pos_z, pEm->Pos_x, pEm->Pos_z);

        Goto01(pEm, Dir, 0x80);
        pEm->Routine_2 += JointMove(pEm, Kan, Seq, JOINT_FWD, 0x400);
        break;

    case EM23_PL_STUMBLE_END:
        break;
    }
}

static VOID Em2a_pl_dm_f(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register ULONG Tmp;    // two JointMove results summed: the motion plays at double speed

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SoundEffect(SE_BANK_CORE, SOUND_CORE_PL1, SE_3D, &pEm->Pos_x);

        SetMove(pEm, 18, 0, 3);
        pEm->Routine_2 = EM23_PL_BITE_SLIDE;
        pEm->Spd_x = -0x320;
        pEm->Spd_y = 0;
        pEm->Spd_z = 0;

        pEm->Damage_cnt |= DAMAGE_CNT_HOLD;
        pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH;
    case EM23_PL_BITE_SLIDE:
        if (!pEm->Hokan_flg)
        {
            pEm->Routine_2 = EM23_PL_BITE_RISE_START;
        }

        Add_speedXZ(pEm, 0);
        JointMove(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr, JOINT_FWD, 0x400);

        pEm->Spd_x += 0x96;
        break;

    case EM23_PL_BITE_RISE_START:
        SetMove(pEm, 19, 0, 3);
        pEm->Routine_2 = EM23_PL_BITE_RISE;
    case EM23_PL_BITE_RISE:
        Add_speedXZ(pEm, 0);
        Tmp = JointMove(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr, JOINT_FWD, 0x400);

        Tmp += JointMove(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr, JOINT_FWD, 0x400);

        pEm->Routine_2 += Tmp;

        pEm->Spd_x += 0xF;
        if (pEm->Spd_x > 0)
        {
            pEm->Spd_x = 0;
        }
        break;

    case EM23_PL_BITE_RECOVER:
        *(ULONG*)&pEm->Routine_0 = PL_R0_MOVE;
        pEm->Damage_cnt = DAMAGE_CNT_NONE;
        pEm->Neck_flg &= ~(NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH);
    }
}

static VOID Em2a_pl_dm_b(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register ULONG Tmp;    // two JointMove results summed: the motion plays at double speed

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SoundEffect(SE_BANK_CORE, SOUND_CORE_PL2, SE_3D, &pEm->Pos_x);

        SetMove(pEm, 20, 0, 3);
        pEm->Routine_2 = EM23_PL_BITE_SLIDE;
        pEm->Spd_x = 0x320;
        pEm->Spd_y = 0;
        pEm->Spd_z = 0;

        pEm->Damage_cnt |= DAMAGE_CNT_HOLD;
        pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH;

    case EM23_PL_BITE_SLIDE:
        Add_speedXZ(pEm, 0);
        pEm->Routine_2 += JointMove(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr, JOINT_FWD, 0x400);

        if (pEm->Hokan_flg)
        {
            // both branches subtract the same value
            pEm->Spd_x -= 0x78;
        }
        else
        {
            pEm->Spd_x -= 0x78;
        }

        if (pEm->Spd_x < 0)
        {
            pEm->Spd_x = 0;
        }
        break;

    case EM23_PL_BITE_GETUP_START:
    case EM23_PL_BITE_RECOVER:
        SetMove(pEm, 17, 0, 3);
        pEm->Routine_2 = EM23_PL_BITE_GETUP;
        pEm->Damage_cnt = DAMAGE_CNT_NONE;

    case EM23_PL_BITE_GETUP:
        Tmp = JointMove(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr, JOINT_FWD, 0x400);

        Tmp += JointMove(pEm, pEm->pRoom_kan_t_ptr, pEm->pRoom_seq_t_ptr, JOINT_FWD, 0x400);

        if (Tmp)
        {
            pEm->Routine_2 = EM23_PL_BITE_STAND;
            SetMove(pEm, 6, 0, 3);
        }
        break;

    case EM23_PL_BITE_STAND:
        if (JointMove(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, JOINT_REV, 0x400))
        {
            *(ULONG*)&pEm->Routine_0 = PL_R0_MOVE;
            pEm->Damage_cnt = DAMAGE_CNT_NONE;
            pEm->Neck_flg &= ~(NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH);
        }
    }
}

static VOID Gas_explosion(ENEMY_WORK* pEm, ULONG Rtn)
{
    register OBJ_MODEL_WORK* pOm = &G.Ob_model[1];

    SVECTOR Ob_vec[6] =    // effect offsets relative to pOm
    {
        {    0, -2800,    0, 0 },    // 0 //
        {  300, -2100,    0, 0 },    // 1 //
        {    0,  -700,    0, 0 },    // 2 //
        {    0,     0,  300, 0 },    // 3 //
        {    0, -1400, -200, 0 },    // 4 //
        { -500,  -400,  200, 0 }     // 5 //
    };

    EspCall(0x03, 7, 1, 0x2000, 0, &pOm->Workm, &Ob_vec[0]);
    EspCall(0x03, 7, 1, 0x3000, 0, &pOm->Workm, &Ob_vec[1]);
    EspCall(0x03, 7, 1, 0x3000, 0, &pOm->Workm, &Ob_vec[2]);
    EspCall(0x03, 7, 1, 0x2000, 0, &pOm->Workm, &Ob_vec[3]);
    EspCall(0x03, 7, 1, 0x2000, 0, &pOm->Workm, &Ob_vec[4]);
    EspCall(0x03, 7, 1, 0x3000, 0, &pOm->Workm, &Ob_vec[5]);
}

static VOID Pl_stumble_blood(ULONG Rtn)
{
    register PARTS_W* pParts;    // player parts, offset to the stage's first part
    DM_ESP Pos_tbl[9] =          // blood offsets, three rows per Rtn stage
    {
        {    0,    0,   0, 2128, 4 },    // 0 //
        {    0,    0,   0, 1920, 7 },    // 1 //
        {    0,  200,   0, 1334, 9 },    // 2 //
        {    0,  200,   0, 1334, 3 },    // 3 //
        {    0,  300,   0, 1834, 2 },    // 4 //
        {    0,  200,   0, 4034, 5 },    // 5 //
        { -300, -500, 200, 2534, 1 },    // 6 //
        {    0,    0, 200, 3634, 9 },    // 7 //
        { -200,  600, 400, 1534, 2 }     // 8 //
    };

    pParts = G.Player.pSin_parts_ptr + Pos_tbl[Rtn * 3].Parts;
    EspCall(0x00, 1, 0, 0x1800, Pos_tbl[Rtn * 3].Dir_y, &pParts[0].Workm, &Pos_tbl[Rtn * 3]);

    EspCall(0x00, 2, 0, ONE, Pos_tbl[Rtn * 3].Dir_y, &pParts[1].Workm, &Pos_tbl[Rtn * 3 + 1]);

    EspCall(0x00, 1, 0, 0x1800, Pos_tbl[Rtn * 3].Dir_y, &pParts[2].Workm, &Pos_tbl[Rtn * 3 + 2]);

    EspCall(0x00, 2, 0, 0x2000, Pos_tbl[Rtn * 3].Dir_y + ANGLE_90, &pParts[0].Workm, &Pos_tbl[Rtn * 3]);

    EspCall(0x00, 0, 0, 0x1800, Pos_tbl[Rtn * 3].Dir_y + ANGLE_90, &pParts[1].Workm, &Pos_tbl[Rtn * 3 + 1]);

    EspCall(0x00, 0, 0, ONE, Pos_tbl[Rtn * 3].Dir_y + ANGLE_90, &pParts[2].Workm, &Pos_tbl[Rtn * 3 + 2]);
}

static VOID Em23_Head_flying(ENEMY_WORK* pEm)
{
    register PARTS_W* pParts = &pEm->pSin_parts_ptr[7];    // the head
    static SHORT Spd_z;                                    // speed along the heading to the player, negative moves away
    static SHORT Spd_y;                                    // vertical speed
    static SHORT Sp_add_y;                                 // gravity added to Spd_y each frame
    static SHORT Cspd_z;                                   // Cdir_z roll speed
    static SHORT Csp_add_z;                                // roll speed increment, zeroed once the roll stops
    SVECTOR Svec;                                          // zero rotation offset, then the horizontal displacement
    register SHORT Dir;                                    // heading from the head to the player

    switch (EF(pEm)->Head_rtn)
    {
    case 0:
        break;

    case 1:
        pParts->pSuper = (ULONG*)&GsIDMATRIX;
        pParts->Pos_x = pParts->Workm.t[0];
        pParts->Pos_y = pParts->Workm.t[1];
        pParts->Pos_z = pParts->Workm.t[2];
        Svec.vx = Svec.vy = Svec.vz = 0;
        Rot_add_matrix(&pParts->Pos_x, &pParts->Cdir_x, &pParts->Workm, &Svec);
        Spd_z = -0x2BC;
        Spd_y = -0x1F4;
        Sp_add_y = 0x46;
        Cspd_z = -0xD2;
        Csp_add_z = 0xA;
        EF(pEm)->Head_rtn++;

    case 2:
        Dir = Direction_ck(pParts->Pos_x, pParts->Pos_z, G.Player.Pos_x, G.Player.Pos_z);

        Svec.vx = Spd_z;
        Svec.vz = 0;
        Rot_vector(Dir, &Svec, &Svec);
        pParts->Pos_x += Svec.vx;
        pParts->Pos_z += Svec.vz;
        pParts->Pos_y += Spd_y;
        pParts->Cdir_z += Cspd_z;

        Spd_y += Sp_add_y;
        if (pParts->Pos_y >= 0)
        {
            pParts->Pos_y = 0;
            EF(pEm)->Head_rtn = 0;
        }
        Cspd_z += Csp_add_z;
        if (Cspd_z >= 0)
        {
            Cspd_z = 0;
            Csp_add_z = 0;
        }
    }
}

static VOID Em23_Bomb_tbl_set(VOID)
{
    register ULONG i;

    for (i = 0; i < 30; i++)
    {
        Bomb_tbl[0][i] *= 6;
    }
}

static VOID Em23_Bomb_tbl_reset(VOID)
{
    register ULONG i;

    for (i = 0; i < 30; i++)
    {
        Bomb_tbl[0][i] /= 6;
    }
}

static VOID Em23_add_dm(ULONG Att)
{
    register LONG Pl_life;    // Pl_life_down result: 1 life clamped to 0, 2 game over

    Pad_vib_set0(3, 0);
    Pad_vib_fade_set(14, 210, 40, 2);
    Pl_life = Pl_life_down(Att, 0);
    if (Pl_life & 1)
    {
        G.Player.Routine_2 = EM23_PL_BITE_RECOVER;
    }

    if (Pl_life & 2)
    {
        *(ULONG*)&G.Player.Routine_0 = PL_R0_DIE;
    }
}

static ULONG S_rnd(UCHAR N, ULONG* pBuf, ULONG* pBuf2)
{
    register LONG Ck;    // mask before the shift; its sign bit is the result

    if (*pBuf > 32 || !--*pBuf)
    {
        *pBuf = N;
        *pBuf2 = 0x80000000 >> (Rnd() % N);
    }
    Ck = *pBuf2;
    *pBuf2 <<= 1;
    return Ck < 0;
}

static ULONG Dm_eff(ENEMY_WORK* pEm)
{
    EF(pEm)->Dm_eff_rtn = 0;
    switch (EF(pEm)->Dm_rtn_type)
    {
    case ITEM_01:
    case ITEM_12:
        break;

    case ITEM_02:
    case ITEM_03:
        Dm_eff_blood(pEm, 1, 0, ESP_TYPE(6, 0), 0x2800, 0);
        break;

    case ITEM_04:
        Dm_eff_3handgun(pEm);
        break;

    case ITEM_05:
    case ITEM_06:
        Dm_eff_blood(pEm, 1, 0, ESP_TYPE(6, 0), 0x2800, 0);
        break;

    case ITEM_07:
        Dm_eff_shotgun(pEm, 4);
        break;

    case ITEM_08:
        Dm_eff_shotgun(pEm, 6);
        break;

    case ITEM_11:
        Color_chg(pEm, 0x17, 0x60, 0x60, 0x60);
        Dm_eff_Frame(pEm, 4, 9);
        break;

    case ITEM_13:
        Dm_eff_blood(pEm, 1, 0, ESP_TYPE(6, 0), 0x2800, 0);
        break;

    case ITEM_14:
        Color_chg(pEm, 0x17, 0x60, 0x60, 0x60);
        Dm_eff_spark(pEm);
        break;

    case ITEM_15:
        Dm_eff_blood(pEm, 1, 0, ESP_TYPE(6, 0), 0x2800, 0);
        break;

    case ITEM_18:
        Dm_eff_blood(pEm, 4, 0, ESP_TYPE(6, 0), 0x2800, 0);
        break;

    case ITEM_09:
    case ITEM_10:
    case ITEM_16:
    case ITEM_17:
    case ITEM_19:
        Dm_eff_Frame(pEm, 5, 4);
        Color_chg(pEm, 0x17, 0x60, 0x60, 0x60);
    }
}

static ULONG Dm_eff_blood(ENEMY_WORK* pEm, ULONG No, ULONG Id, ULONG Type, ULONG Zoom, ULONG Flg)
{
    register DM_ESP* pEsp;    // random Blood_tbl row

    while (No-- > 0)
    {
        if (Flg)
        {
            pEsp = &Blood_tbl[Rnd() % 24];
        }
        else
        {
            pEsp = &Blood_tbl[Rnd() & 7];
        }

        Set_esp_w(pEm, Id, Type, Zoom, pEsp->Dir_y + ((SCHAR)Rnd() << 4), pEsp->Parts, (SVECTOR*)pEsp);
    }
}

static VOID Dm_eff_3handgun(ENEMY_WORK* pEm)
{
    static UCHAR Cnt;           // unused; static slot
    register DM_ESP* pEsp;      // Blood_tbl row in use
    SVECTOR Svec;               // table offset plus random jitter
    static ULONG Tbl_no;        // Blood_tbl row, rerolled when Rensha_cnt is 0

    if (!EF(pEm)->Rensha_cnt)
    {
        Tbl_no = Rnd() & 7;
    }
    EF(pEm)->Rensha_cnt = 4;

    pEsp = &Blood_tbl[Tbl_no];
    Svec.vx = pEsp->X + (Rnd() * 2 - 0x7F);
    Svec.vy = pEsp->Y + (Rnd() * 2 - 0x7F);
    Svec.vz = pEsp->Z + (Rnd() * 2 - 0x7F);
    Set_esp_w(pEm, 0, ESP_TYPE(6, 0), 0x2800, pEsp->Dir_y, pEsp->Parts, &Svec);
}

static VOID Bite_blood(ENEMY_WORK* pEm)
{
    register SHORT Dir;                       // heading from the player to this enemy
    SVECTOR Svec;                             // effect position 0x320 above the player's origin, jittered
    register PLAYER_WORK* pPl = &G.Player;

    switch (EF(pEm)->Dm_eff_rtn)
    {
    case 0:
        EF(pEm)->Dm_eff_func = Bite_blood;
        EF(pEm)->Dm_eff_rtn++;
        break;

    case 1:
    case 2:
    case 3:
        Dir = Direction_ck(pPl->Pos_x, pPl->Pos_z, pEm->Pos_x, pEm->Pos_z);

        Svec.vx = (SCHAR)Rnd() + G.Player.Pos_x;
        Svec.vy = G.Player.Pos_y - 800 + (SCHAR)Rnd();
        Svec.vz = (SCHAR)Rnd() + G.Player.Pos_z;
        EspCall(0x00, 1, 0, 0x2000, Dir + ((SCHAR)Rnd() << 4), &GsIDMATRIX, &Svec);

        if (EF(pEm)->Dm_eff_rtn == 3)
        {
            EF(pEm)->Dm_eff_func = 0;
        }
        EF(pEm)->Dm_eff_rtn++;
    }
}

static VOID Explosion_blood(ENEMY_WORK* pEm)
{
    register PARTS_W* pParts = pEm->pSin_parts_ptr;
    SVECTOR Svec;    // random offset in the part's space

    switch (EF(pEm)->Dm_eff_rtn)
    {
    case 0:
        EF(pEm)->Dm_eff_func = Explosion_blood;
        EF(pEm)->Dm_eff_rtn++;
        break;

    case 1:
        Svec.vx = ((SCHAR)Rnd() << 1) + 0x12C;
        Svec.vy = (SCHAR)Rnd() << 1;
        Svec.vz = ((SCHAR)Rnd() << 2) + 0xC8;
        EspCall(0x26, 3, 0, 0x2000, 0, &pParts[6].Workm, &Svec);

    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        Svec.vx = ((SCHAR)Rnd() << 2) + 0x12C;
        Svec.vy = (SCHAR)Rnd() << 1;
        Svec.vz = ((SCHAR)Rnd() << 1) + 0xC8;
        EspCall(0x00, 6, 0, 0x4000, (SCHAR)Rnd() << 4, &pParts[7].Workm, &Svec);
        Svec.vx = ((SCHAR)Rnd() << 2) + 0x12C;
        Svec.vy = (SCHAR)Rnd() << 1;
        Svec.vz = ((SCHAR)Rnd() << 1) + 0xC8;
        EspCall(0x00, 3, 0, 0x4000, (SCHAR)Rnd() << 4, &pParts[7].Workm, &Svec);

        Svec.vx = ((SCHAR)Rnd() << 1) + 0x12C;
        Svec.vy = (SCHAR)Rnd() << 1;
        Svec.vz = ((SCHAR)Rnd() << 2) + 0xC8;
        EspCall(0x08, 2, 0, 0x4000, (SCHAR)Rnd() << 4, &pParts[6].Workm, &Svec);
        EspCall(0x08, 2, 0, 0x4000, (SCHAR)Rnd() << 4, &pParts[6].Workm, &Svec);

    default:
        if (EF(pEm)->Dm_eff_rtn == 0x40)
        {
            EF(pEm)->Dm_eff_func = 0;
        }
        EF(pEm)->Dm_eff_rtn++;
    }
}

static VOID Dm_eff_Frame(ENEMY_WORK* pEm, ULONG Id, ULONG Type)
{
    register PARTS_W* pParts = pEm->pSin_parts_ptr;
    SVECTOR Svec;    // effect offset in part 7's space

    Svec.vx = (SCHAR)Rnd() << 1;
    Svec.vy = -0x190;
    Svec.vz = 0;
    EspCallT(Id, Type, 0x2000, (SCHAR)Rnd() << 4, &pParts[7].Workm, &Svec);

    Svec.vx = ((SCHAR)Rnd() << 1) + 0x12C;
    Svec.vy = -0x12C;
    Svec.vz = 0x384;
    EspCallT(Id, Type, 0x2000, (SCHAR)Rnd() << 4, &pParts[7].Workm, &Svec);

    Svec.vx = ((SCHAR)Rnd() << 1) - 0x258;
    Svec.vy = -0xC8;
    Svec.vz = -0x3E8;
    EspCallT(Id, Type, 0x2000, (SCHAR)Rnd() << 4, &pParts[7].Workm, &Svec);

    Svec.vx = ((SCHAR)Rnd() << 1) - 0x190;
    Svec.vy = -0x190;
    Svec.vz = 0xC8;
    EspCallT(Id, Type, 0x2800, (SCHAR)Rnd() << 4, &pParts[7].Workm, &Svec);
}

static VOID Dm_eff_shotgun(ENEMY_WORK* pEm, ULONG Num)
{
    static ULONG Limit;    // Dm_eff_rtn value that ends the effect

    if (!EF(pEm)->Dm_eff_rtn)
    {
        EF(pEm)->Dm_eff_func = Dm_eff_shotgun;
        EF(pEm)->Dm_eff_rtn++;
        Limit = Num;
    }
    else
    {
        Dm_eff_blood(pEm, 1, 0, ESP_TYPE(6, 0), 0x3000, 1);
        Dm_eff_blood(pEm, 1, 0, ESP_TYPE(6, 0), 0x3000, 1);
        if (EF(pEm)->Dm_eff_rtn == Limit)
        {
            EF(pEm)->Dm_eff_func = 0;
        }
        EF(pEm)->Dm_eff_rtn++;
    }
}

static VOID Em_explosion_set(ENEMY_WORK* pEm, PARTS_W* pP_ptr)
{
    pP_ptr->Be_flg |= PARTS_BE_BIT1 | PARTS_BE_BOMB | PARTS_BE_KEEP_WORKM;
    PartsBomb(pP_ptr)->V0_x = pEm->Cdir_y + ANGLE_180;
    PartsBomb(pP_ptr)->Cnt0 = 0x8000;
    PartsBomb(pP_ptr)->V0_z = 0;
    PartsBomb(pP_ptr)->V0_y = -0xA;
    PartsBomb(pP_ptr)->G = 0;
    PartsBomb(pP_ptr)->Gxz = 0;
    pP_ptr->Poly_rgb = 0x202038;
}

static VOID Dm_eff_spark(ENEMY_WORK* pEm)
{
    register PARTS_W* pParts = pEm->pSin_parts_ptr;
    register MATRIX* pMat;    // world matrix of the part a spark attaches to
    static DM_ESP2* pEsp2;    // cursor into Spark_tbl; runs past the 21 entries
    register ULONG Next;      // continue to the next table entry

    if (!EF(pEm)->Dm_eff_rtn)
    {
        pEsp2 = Spark_tbl;
        EF(pEm)->Dm_eff_func = Dm_eff_spark;
        EF(pEm)->Dm_eff_rtn++;
    }
    else
    {
        do
        {
            if (!(pEsp2->Next_flg & 2))
            {
                pMat = &pParts[pEsp2->Parts].Workm;
                EspCall(0x06, 0, 0, 0x1800 | Rnd() << 1, 0, pMat, pEsp2);
            }
            if (pEsp2->Next_flg & 1)
            {
                Next = 1;
            }
            else
            {
                Next = 0;
            }

            pEsp2++;
        } while (Next);
        if (EF(pEm)->Dm_eff_rtn == 0x18)
        {
            EF(pEm)->Dm_eff_func = 0;
        }
        EF(pEm)->Dm_eff_rtn++;
    }
}

static VOID Color_chg(ENEMY_WORK* pEm, ULONG Num, ULONG r, ULONG g, ULONG b)
{
    register PARTS_W* pParts = pEm->pSin_parts_ptr;
    register ULONG i;

    for (i = 0; i < Num; i++)
    {
        pParts[i].Poly_rgb = (pParts[i].Poly_rgb & 0xFF000000) | (b << 16 | g << 8 | r);
    }
}

static VOID Set_esp_w(ENEMY_WORK* pEm, ULONG Id, ULONG Type, ULONG Zoom, ULONG Cdir_y, ULONG Parts_no, SVECTOR* pSvec)
{
    register PARTS_W* pParts = pEm->pSin_parts_ptr;
    SVECTOR Svec;    // pSvec in world space

    ApplyMatrixSV(&pParts[Parts_no].Workm, pSvec, &Svec);
    Svec.vx += pParts[Parts_no].Workm.t[0];
    Svec.vy += pParts[Parts_no].Workm.t[1];
    Svec.vz += pParts[Parts_no].Workm.t[2];
    EspCallT(Id, Type, Zoom, Cdir_y, &GsIDMATRIX, &Svec);
}
