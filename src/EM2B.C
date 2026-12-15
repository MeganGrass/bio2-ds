/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\EM2B.C
 */

#define EM_SUB_TU_CDIR_CK_ALT_DECL
#define EM_SUB_TU_GACHA_CH_ALT_DECL
#define EM_SUB_TU_DIRECTION_CK_SHORT_ARGS
#define SUB_TU_ALT_DECL
#include "MATRIX.H"
#include "EM\EM_BE.H"
#include "PL\PL_BE.H"
#include "TYPES.H"
#include <LIBGS.H>
#include "EM2B.H"
#include "CD.H"
#include "EM_SUB.H"
#include "EM_SUB2.H"
#include "ESP.H"
#include "JOINT.H"
#include "MD_SUB.H"
#include "MAIN.H"
#include "OBA.H"
#include "PAD.H"
#include "PLAYER.H"
#include "ROOM.H"
#include "ROOT_CK.H"
#include "SABUN.H"
#include "SCA.H"
#include "SCE1.H"
#include "SND.H"
#include "SUB.H"
#include "FLAG\FLAG_BG_MODE.H"
#include "FLAG\FLAG_STATUS.H"
#include "FLAG\FLAG_STOP.H"
#include "FLAG\FLAG_SYSTEM.H"
#include "ITEM\ITEM.H"
#include "INPUT\PAD_DEF.H"
#include "SCE\SCE_OM.H"
#include "SCE\SCE_SND.H"

// forward declarations for EM2B_SUB.C: the tables below, and Blood_tbl which it defines
static CODE_PTR Em2b_routine_0[4];
static CODE_PTR Em2b_mv_br[9];
static CODE_PTR Em2b_mv[9];
static CODE_PTR Em2b_damage[3];
static CODE_PTR Em2b_die[1];
static CODE_PTR Em2b_pldm_tbl[3];
static DM_ESP Blood_tbl[36];
#include "EM2B_SUB.C"

static USHORT Em23_life = 300;         // Em23 life, normal; unused
static USHORT Em23_life_easy = 300;    // Em23 life, easy; unused

// Em2a life, normal; unused
static USHORT Em2a_life[10] =
{
    250, // EM2B_PLDM_KILL //
    450, // EM2B_PLDM_KNOCK //
    300, // EM2B_PLDM_SLIDE //
    300, // 3 //
    220, // 4 //
    300, // 5 //
    400, // 6 //
    300, // 7 //
    400, // 8 //
    350  // 9 //
};

// Em2a life, easy; unused
static USHORT Em2a_life_easy[10] =
{
    180, // 0 //
    340, // 1 //
    220, // 2 //
    240, // 3 //
    175, // 4 //
    240, // 5 //
    310, // 6 //
    240, // 7 //
    310, // 8 //
    300  // 9 //
};

static USHORT Em2b_life = 250;         // life when SYS_EASY_MODE is set
static USHORT Em2b_life_easy = 200;    // life when SYS_EASY_MODE is clear

static USHORT Em23_life_flg40 = 240;         // Em23 life, normal, SYS_WESTERN_VER; unused
static USHORT Em23_life_easy_flg40 = 240;    // Em23 life, easy, SYS_WESTERN_VER; unused

// Em2a life, normal, SYS_WESTERN_VER; unused
static USHORT Em2a_life_flg40[10] =
{
    250, // 0 //
    450, // 1 //
    300, // 2 //
    300, // 3 //
    220, // 4 //
    300, // 5 //
    400, // 6 //
    300, // 7 //
    400, // 8 //
    350  // 9 //
};

// Em2a life, easy, SYS_WESTERN_VER; unused
static USHORT Em2a_life_easy_flg40[10] =
{
    180, // 0 //
    340, // 1 //
    220, // 2 //
    240, // 3 //
    175, // 4 //
    240, // 5 //
    310, // 6 //
    240, // 7 //
    310, // 8 //
    300  // 9 //
};

static USHORT Em2b_life_flg40 = 250;         // life when SYS_WESTERN_VER and SYS_EASY_MODE are set
static USHORT Em2b_life_easy_flg40 = 200;    // life when SYS_WESTERN_VER is set and SYS_EASY_MODE is clear

// Routine_0 handlers
static CODE_PTR Em2b_routine_0[4] =
{
    &Em2b_Init,   // EM_R0_INIT //
    &Em2b_Move,   // EM_R0_MOVE //
    &Em2b_Damage, // EM_R0_DAMAGE //
    &Em2b_Die     // EM_R0_DIE //
};

// Routine_1 branch checks
static CODE_PTR Em2b_mv_br[9] =
{
    &Em2b_taiki_br,    // EM2B_R1_WAIT //
    &Em2b_walk_br,     // EM2B_R1_WALK //
    &Em2a_att_t_br,    // EM2B_R1_SWIPE //
    &Em2a_att_w_br,    // EM2B_R1_DOUBLE //
    &Em2b_dash_br,     // EM2B_R1_DASH //
    &Em2a_att_t2_br,   // EM2B_R1_GRAB //
    &Em2a_where_br,    // EM2B_R1_WHERE //
    &Em2a_critical_br, // EM2B_R1_CRITICAL //
    &Em2a_opening_br   // EM2B_R1_OPENING //
};

// Routine_1 move handlers
static CODE_PTR Em2b_mv[9] =
{
    &Em2b_taiki,    // EM2B_R1_WAIT //
    &Em2b_walk,     // EM2B_R1_WALK //
    &Em2a_att_t,    // EM2B_R1_SWIPE //
    &Em2a_att_w,    // EM2B_R1_DOUBLE //
    &Em2b_dash,     // EM2B_R1_DASH //
    &Em2a_att_t2,   // EM2B_R1_GRAB //
    &Em2a_where,    // EM2B_R1_WHERE //
    &Em2a_critical, // EM2B_R1_CRITICAL //
    &Em2a_opening   // EM2B_R1_OPENING //
};

// damage handlers by Damage_no
static CODE_PTR Em2b_damage[3] =
{
    &Em2b_dm_no, // 0 //
    &Em2b_dm_f,  // 1 //
    &Em2b_dm_b   // 2 //
};

// death handlers
static CODE_PTR Em2b_die[1] =
{
    &Em2b_dead // 0 //
};

// player damage handlers by the player's Routine_1
static CODE_PTR Em2b_pldm_tbl[3] =
{
    &Em2b_pl_die,  // EM2B_PLDM_KILL //
    &Em2b_pl_dm_f, // EM2B_PLDM_KNOCK //
    &Em2b_pl_dm_b  // EM2B_PLDM_SLIDE //
};

static SHORT Bak_pos_x;     // player x before the death scene, restored after it
static SHORT Bak_pos_z;     // player z before the death scene, restored after it
static SHORT Bak_dir_y;     // player facing before the death scene, restored after it
static SHORT Bak_cut_no;    // cut number before the death scene, restored after it
static ULONG Rand;          // G.Random saved before the explosion; never read back

static VOID Em2b_fire_light_set(ENEMY_WORK* pEm)
{
    register LIGHT_CUT_DATA* pLc = &G.pRoom->pLight[G.SaveData.Cut_no];    // light data of the current cut

    if (G.Cbuf_id)
    {
        pLc->Col[2][0] = 200;
        pLc->Col[2][1] = 95;
        pLc->Col[2][2] = 0;
        pLc->L[2] = 10000;
    }
    else
    {
        pLc->Col[2][0] = 170;
        pLc->Col[2][1] = 70;
        pLc->Col[2][2] = 0;
        pLc->L[2] = 7000;
    }
    pLc->Mode[2] = 0;
    pLc->Pos[2][0] = pEm->Pos_x;
    pLc->Pos[2][1] = pEm->Pos_y - 4500;
    pLc->Pos[2][2] = pEm->Pos_z;
}

VOID Em12b(ENEMY_WORK* pEm)
{
    register SHORT Dir;     // bearing from the player's facing to the enemy

    Root_ck(pEm, &G.Player.Pos_x, 0, 0);

    if (!StopFlag(STOP_EM))
    {
        if (pEm->Damage_cnt & DAMAGE_CNT_MASK)
        {
            pEm->Damage_cnt--;
        }

        if (G.Player.Type == ITEM_17)
        {
            pEm->Damage_cnt |= DAMAGE_CNT_HOLD;
        }
        else
        {
            pEm->Damage_cnt &= ~DAMAGE_CNT_HOLD;
        }

        if (EF(pEm)->Attribute & EM2B_ATTR_AIM_CK)
        {
            if (StatFlag(STAT_TAMA_CK) && Tama_ck_i(PlWeapon(&G.Player)))
            {
                G.Status_flg &= ~STAT_TAMA_CK;

                if (!(pEm->Type & EM_TYPE_SCE_FLG))
                {
                    Dir = Direction_ck(G.Player.Pos_x, G.Player.Pos_z, pEm->Pos_x, pEm->Pos_z);

                    Dir = (Dir - G.Player.Cdir_y) & ANGLE_MASK;
                    if (Dir > ANGLE_180)
                    {
                        Dir |= 0xF000;
                    }

                    if ((G.Key & KEY_AIM_FIRE) && abs(Dir) < 300)
                    {
                        *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_DIE, RNO_INIT, RNO_INIT);
                        G.Key &= ~KEY_AIM_FIRE;
                    }
                }
            }
        }

        pEm->Sce_free3 = 0;

        Em2b_routine_0[pEm->Routine_0](pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr);

        if (!(EF(pEm)->Attribute & EM2B_ATTR_DEAD))
        {
            Breast_move(pEm);
        }
        if (EF(pEm)->Fire_light_flg)
        {
            Em2b_fire_light_set(pEm);
        }

        Em_seq_sound(pEm);

        if (EF(pEm)->Dm_eff_func)
        {
            EF(pEm)->Dm_eff_func(pEm);
        }
        if (EF(pEm)->At_eff_func)
        {
            EF(pEm)->At_eff_func(pEm);
        }

        Oba_ck_em(pEm);
        Sca_ck_em(pEm, SCA_EM);

        if (pEm->Life < 20000)
        {
            pEm->Sce_free2 = 1;
        }
        if (pEm->Life < 10000)
        {
            pEm->Life = 10000;
        }

        if ((SCHAR)EF(pEm)->At_wait > 0)
        {
            EF(pEm)->At_wait--;
        }

        EF(pEm)->Escape_cnt++;
    }
}

static VOID Em2b_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    G.pPldamage_Em[0x2B - 0x10] = Em12b_Pldm;

    *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM2B_R1_OPENING, RNO_INIT);

    SetMove(pEm, 0, 0, 0);

    JointMove(pEm, Kan, Seq, JOINT_FWD, ONE);
    pEm->Neck_no = 5;

    pEm->Be_flg |= EM_BE_HIT_PART_MASK;
    pEm->Damage_flg = 0;
    pEm->Sce_flg = SCE_FLG_CLEAR;
    pEm->Down_cnt = 0;
    if (SysFlag(SYS_WESTERN_VER))
    {
        if (SysFlag(SYS_EASY_MODE))
        {
            pEm->Life = Em2b_life_flg40 + 20000;
        }
        else
        {
            pEm->Life = Em2b_life_easy_flg40 + 20000;
        }
    }
    else
    {
        if (SysFlag(SYS_EASY_MODE))
        {
            pEm->Life = Em2b_life + 20000;
        }
        else
        {
            pEm->Life = Em2b_life_easy + 20000;
        }
    }

    EF(pEm)->Attribute = EM2B_ATTR_AIM_CK;
    EF(pEm)->Breast_Rno = 0;
    EF(pEm)->Dm_eff_rtn = 0;
    EF(pEm)->At_eff_rtn = 0;
    EF(pEm)->Dm_eff_func = 0;
    EF(pEm)->At_eff_func = 0;
    EF(pEm)->At_wait = 0;
    EF(pEm)->Escape_cnt = 0;
    EF(pEm)->Fire_light_flg = 0;

    pEm->Sce_free0 = 0;
    pEm->Sce_free1 = 0;
    pEm->Sce_free2 = 0;
    pEm->Sce_free3 = 0;

    pEm->nOba = 1;
    pEm->Atd[0].Ofs_x = 0;
    pEm->Atd[0].Ofs_y = -1800;
    pEm->Atd[0].Ofs_z = 0;
    pEm->Atd[0].At_w = pEm->Atd[0].W = 1000;
    pEm->Atd[0].At_h = 1800;
    pEm->Atd[0].At_d = pEm->Atd[0].D = 1000;
    pEm->Eff_at_r = 800;

    Set_flame(pEm);

    Kage_work_set(&pEm->pKage_work, 0, 0x2EE0226, 0, &pEm->Pos_x);
}

static VOID Em2b_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Em2b_mv_br[pEm->Routine_1](pEm);
    Em2b_mv[pEm->Routine_1](pEm, Kan, Seq);

    Mot_play_init(pEm, EF(pEm)->Rno_bak);
    EF(pEm)->Rno_bak = *(ULONG*)&pEm->Routine_0;
}

static VOID Em2b_taiki_br(ENEMY_WORK* pEm)
{
}

static VOID Em2b_taiki(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!pEm->Routine_2)
    {
        ;
        SetMove(pEm, 5, 10, 0);
        JointMove(pEm, Kan, Seq, JOINT_FWD, ONE);
    }
}

static VOID Em2b_walk_br(ENEMY_WORK* pEm)
{
}

static VOID Em2b_walk(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register SHORT Dir;         // bearing to the player relative to the facing
    register SHORT Check_dis;   // distance threshold for the attack choice

    Dir = Get_dir_pl(pEm);

    if (pEm->L_pl > 2800)
    {
        pEm->Sce_free3 = 1;
    }

    if (G.Player.Life < 0)
    {
        *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM2B_R1_WHERE, RNO_INIT);
        return;
    }

    if (EF(pEm)->Escape_cnt > 220 && abs(Dir) < 300 && pEm->L_pl > 3500)
    {
        *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM2B_R1_DASH, RNO_INIT);
        EF(pEm)->Escape_cnt = 0;
        goto move;
    }

    if (G.Player.Life >= 0 && !*(SCHAR*)&EF(pEm)->At_wait)
    {
        Check_dis = 2300;
        if ((Rnd() & 0x3F) == 1)
        {
            Check_dis = 2600;
        }

        if (G.Player.Life < 81)
        {
            Check_dis = 1900;
        }

        if (pEm->L_pl < Check_dis)
        {
            if (G.Player.Life < 41)
            {
                *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM2B_R1_DOUBLE, RNO_INIT);
                goto move;
            }

            if (abs(Dir) < 400)
            {
                // Old_dir keeps only the low byte of the previous Dir
                if (*(SCHAR*)&EF(pEm)->Old_dir < Dir && (Rnd() & 3) < 3)
                {
                    *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM2B_R1_DOUBLE, RNO_INIT);
                    goto move;
                }
                if (Dir < 140 && (Rnd() & 3) < 3)
                {
                    *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM2B_R1_SWIPE, RNO_INIT);
                    goto move;
                }
                else
                {
                    *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM2B_R1_DOUBLE, RNO_INIT);
                }

                goto move;
            }
        }

        Check_dis = 6500;
        if ((Rnd() & 0x3F) == 0x17)
        {
            Check_dis = 5500;
        }

        if (Check_dis < pEm->L_pl && pEm->L_pl < 7500 && abs(Dir) < 300)
        {
            if (!*(SCHAR*)&EF(pEm)->At_wait)
            {
                *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM2B_R1_DASH, RNO_INIT);
                goto move;
            }
        }

        Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 32);
    }

    move: if (!pEm->Routine_2)
    {
        ;
        Mot_play_sp(pEm, 1, 15, JOINT_FWD);
        Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 32);
    }

    EF(pEm)->Old_dir = Dir;
}

static VOID Em2a_att_t_br(ENEMY_WORK* pEm)
{
}

static VOID Em2a_att_t(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register SHORT Dir;                 // bearing to the player relative to the facing
    SVECTOR Svec = { 100, 0, 200, 0 };  // hold offset, rotated by the facing
    VECTOR Vec;                         // world position the held player is pulled to

    Dir = Get_dir_pl(pEm);

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        pEm->Timer0 = 0;
        pEm->Move_cnt = 0;
        pEm->Routine_2++;

    case EM2B_SWIPE_PLAY:
        if (Em2b_att_ck2(pEm, 10, 14, 19, 200, G.Player.Atd[0].At_w))
        {
            Pad_vib_set0(8, 0);
            Pad_vib_fade_set(13, 200, 40, 2);
            Pl_dm_set(pEm);
            Snd_se_enem(5, pEm);
            EF(pEm)->At_wait = 30;
            if (!(EF(pEm)->Attribute & EM2B_ATTR_HOLD))
            {
                EF(pEm)->Escape_cnt = 0;
                Em2b_add_dm(15);
            }
        }

        pEm->Routine_2 += Mot_play_sp(pEm, 2, 15, JOINT_FWD);
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 16);

        if (EF(pEm)->Attribute & EM2B_ATTR_HOLD)
        {
            G.Stop_flg |= STOP_PAD;
            if (pEm->Timer0)
            {
                if (Dir > -150 && Dir < 300 && pEm->L_pl < 1800)
                {
                    Goto00((ENEMY_WORK*)&G.Player, pEm->Pos_x, pEm->Pos_z, 128);

                    Rot_vector(pEm->Cdir_y, &Svec, &Svec);
                    Vec.vx = pEm->Pos_x + Svec.vx;
                    Vec.vz = pEm->Pos_z + Svec.vz;
                    Approach(&G.Player.Pos_x, &Vec, 150);
                }
            }
        }

        if (pEm->Move_cnt == 20 && pEm->Timer0 && G.Player.Life >= 0)
        {
            if (Dir > -150 && Dir < 300 && pEm->L_pl < 1800)
            {
                *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM2B_R1_GRAB, RNO_INIT);
            }
        }

        if (pEm->Move_cnt == 20 && (EF(pEm)->Attribute & EM2B_ATTR_HOLD))
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM2B_R1_GRAB, RNO_INIT);
        }

        break;

    case EM2B_SWIPE_END:
        *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM2B_R1_WALK, RNO_INIT);
    }
}

static VOID Em2a_att_w_br(ENEMY_WORK* pEm)
{
}

static VOID Em2a_att_w(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    static ULONG R_old_x;   // right hand previous x
    static ULONG R_old_z;   // right hand previous z
    static ULONG L_old_x;   // left hand previous x
    static ULONG L_old_z;   // left hand previous z
    static ULONG Tmp_x;     // left hand new x while the right hand history is swapped in
    static ULONG Tmp_z;     // left hand new z while the right hand history is swapped in
    register ULONG Tmp;     // hit mask: bit 0 left hand, bit 1 right hand

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        pEm->Timer0 = 0;
        pEm->Move_cnt = 0;
        pEm->Routine_2++;
    case EM2B_DOUBLE_PLAY:
        EF(pEm)->Pold_x = L_old_x;
        EF(pEm)->Pold_z = L_old_z;

        Tmp = Em2b_att_ck2(pEm, 10, 15, 19, 170, G.Player.Atd[0].At_w * 3);

        Tmp_x = EF(pEm)->Pold_x;
        Tmp_z = EF(pEm)->Pold_z;

        EF(pEm)->Pold_x = R_old_x;
        EF(pEm)->Pold_z = R_old_z;

        // a left-hand hit sets Timer0, so this check can then only save the part position
        Tmp |= Em2b_att_ck2(pEm, 16, 15, 19, 170, G.Player.Atd[0].At_w * 3) << 1;
        if (Tmp)
        {
            Pad_vib_set0(5, 0);
            Pad_vib_fade_set(18, 200, 40, 1);
            Em2b_add_dm(EM2B_CLAW_DAMAGE);
            Snd_se_enem(5, pEm);
            EF(pEm)->Escape_cnt = 0;
            EF(pEm)->At_wait = 48;

            if (G.Player.Life < 0)
            {
                EF(pEm)->Attribute |= EM2B_ATTR_HOLD;
                G.System_flg |= SYS_GAME_OVER;
                G.System_flg |= SYS_DIE_BLOOD;
                *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM2B_R1_CRITICAL, RNO_INIT);
                G.Stop_flg |= STOP_PAD;
                Pl_dm_set(pEm);
            }
            else
            {
                if (Tmp & 1)
                {
                    Pl_dm_set_push(pEm, L_old_x, L_old_z, 10);
                }
                else
                {
                    Pl_dm_set_push(pEm, R_old_x, R_old_z, 16);
                }
            }
        }
        L_old_x = Tmp_x;
        L_old_z = Tmp_z;
        R_old_x = EF(pEm)->Pold_x;
        R_old_z = EF(pEm)->Pold_z;

        if (G.Player.Life > 80)
        {
            if (pEm->Move_cnt >= 10 && pEm->Move_cnt < 13 && pEm->L_pl > 2900)
            {
                *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM2B_R1_WALK, RNO_INIT);
                break;
            }
        }

        if (pEm->Move_cnt == 30 && !pEm->Timer0)
        {
            Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 32);
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM2B_R1_WALK, RNO_INIT);
            break;
        }

        pEm->Routine_2 += Mot_play_sp(pEm, 4, 15, JOINT_FWD);
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 8);
        break;
    case EM2B_DOUBLE_END:
        *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM2B_R1_WALK, RNO_INIT);
    }
}

static VOID Em2b_dash_br(ENEMY_WORK* pEm)
{
}

static VOID Em2b_dash(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    SVECTOR Svec;   // zero offset for the dust effects

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        EF(pEm)->Attribute |= EM2B_ATTR_DASH;
        pEm->Timer0 = 0;
        pEm->Move_cnt = 0;
        pEm->Routine_2++;

    case EM2B_DASH_RUN:

        if (pEm->Move_cnt < 27 && Goto00_ck(pEm, G.Player.Pos_x, G.Player.Pos_z, 700))
        {
            EF(pEm)->Attribute &= ~EM2B_ATTR_DASH;

            pEm->Move_cnt = 27;
            pEm->Hokan_flg = 0;
            Spd_get(pEm, Kan, Seq, JOINT_FWD);
        }

        if (pEm->Move_cnt >= 22 && pEm->Move_cnt < 26)
        {
            Svec.vx = 0;
            Svec.vy = 0;
            Svec.vz = 0;

            Set_esp_w(pEm, 1, ESP_TYPE(6, 0), 0x800, pEm->Cdir_y, 9, &Svec);
            Set_esp_w(pEm, 1, ESP_TYPE(6, 0), 0x800, pEm->Cdir_y, 10, &Svec);
            Set_esp_w(pEm, 1, ESP_TYPE(6, 0), 0x800, pEm->Cdir_y, 11, &Svec);
        }

        if (Mot_play_sp(pEm, 8, 15, JOINT_FWD))
        {
            EF(pEm)->Attribute &= ~EM2B_ATTR_DASH;
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM2B_R1_WALK, RNO_INIT);
        }

        if (Em2b_att_ck2(pEm, 10, 27, 33, 400, G.Player.Atd[0].At_w * 2))
        {
            Pl_dm_set_push(pEm, EF(pEm)->Pold_x, EF(pEm)->Pold_z, 10);
            Snd_se_enem(5, pEm);
            EF(pEm)->Escape_cnt = 0;
            Pad_vib_set0(4, 0);
            Pad_vib_fade_set(18, 220, 40, 1);
            Em2b_add_dm(EM2B_DASH_DAMAGE);
        }

        if (pEm->Move_cnt < 20)
        {
            Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 64);
        }
        else
        {
            Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 16);
        }
    }
}

static VOID Em2a_att_t2_br(ENEMY_WORK* pEm)
{
}

static VOID Em2a_att_t2(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PLAYER_WORK* pPl = &G.Player;

    SVECTOR Svec = { 900, 0, -180, 0 };     // hold offset, rotated by the facing
    static VECTOR Vec;                      // world position the held player is pulled to

    switch (pEm->Routine_2)
    {
    case RNO_INIT:

        pEm->Timer0 = 0;

        Rot_vector(pEm->Cdir_y, &Svec, &Svec);
        Vec.vx = pEm->Pos_x + Svec.vx;
        Vec.vz = pEm->Pos_z + Svec.vz;

        pEm->Routine_2++;
    case EM2B_GRAB_REACH:

        if (Em2b_att_ck2(pEm, 10, 6, 10, 200, pPl->Atd[0].At_w))
        {
            Pl_dm_set(pEm);
            Pad_vib_set0(3, 0);
            Pad_vib_fade_set(12, 180, 40, 0);
            Snd_se_enem(5, pEm);
            if (!(EF(pEm)->Attribute & EM2B_ATTR_HOLD))
            {
                Em2b_add_dm(10);
            }
        }

        if (pEm->Move_cnt == 15 && !(EF(pEm)->Attribute & EM2B_ATTR_HOLD))
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM2B_R1_WALK, RNO_INIT);
            EF(pEm)->At_wait = 30;
        }

        Mot_play_sp(pEm, 9, 3, JOINT_FWD);
        Goto00(pEm, pPl->Pos_x, pPl->Pos_z, 32);

        if (EF(pEm)->Attribute & EM2B_ATTR_HOLD)
        {
            Approach(&pPl->Pos_x, &Vec, 200);
        }
        // result discarded
        SquareRoot0((pEm->Pos_x - Vec.vx) * (pEm->Pos_x - Vec.vx) + (pEm->Pos_z - Vec.vz) * (pEm->Pos_z - Vec.vz));

        if (pEm->Move_cnt == 41 && (EF(pEm)->Attribute & EM2B_ATTR_HOLD))
        {
            pEm->Move_cnt = 10;
            pEm->Routine_2++;
        } break;

    case EM2B_GRAB_THROW:

        if (pEm->Move_cnt == 11)
        {
            Pad_vib_set0(6, 2);
            Pad_vib_fade_set(30, 240, 120, 1);
            Pad_vib_set1(50, 120, 30);
            Pad_vib_fade_set(20, 255, 100, 96);
            Pad_vib_fade_set(17, 180, 50, 116);
            *(ULONG*)&G.Player.Routine_0 = SetActorState(PL_R0_EM_DAMAGE, EM2B_PLDM_KILL, RNO_INIT);
            G.Player.pEnemy_ptr = (ULONG*)pEm;
            G.Player.Cdir_y = pEm->Cdir_y + ANGLE_180;
            G.Player.pSub1_kan_t_ptr = pEm->pSub1_kan_t_ptr;
            G.Player.pSub1_seq_t_ptr = pEm->pSub1_seq_t_ptr;
            Set_base_pos(pPl, Kan, Seq, JOINT_FWD);

            Color_chg(pEm, 8, 0xD0, 0x50, 0x50);
            Color_chg(pEm, 9, 0xD0, 0x50, 0x50);
            Color_chg(pEm, 10, 0xD0, 0x50, 0x50);
            Color_chg(pEm, 11, 0xD0, 0x50, 0x50);
        }

        pEm->Move_no = 3;
        if (Mot_play(pEm, 3, 3, JOINT_FWD))
        {
            if (EF(pEm)->Attribute & EM2B_ATTR_HOLD)
            {
                *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM2B_R1_WHERE, RNO_INIT);
            }
            else
            {
                *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM2B_R1_WALK, RNO_INIT);
            }
        }
        if (pEm->Move_cnt >= 12)
        {
            Null_pos_set(pEm, Kan, Seq, JOINT_FWD);
        }
        else
        {
            Foot_set(pEm, 0);
        }
    }
}

static VOID Em2a_where_br(ENEMY_WORK* pEm)
{
}

static VOID Em2a_where(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register SHORT Dir;     // bearing from the player to the enemy, the turn target

    Dir = Direction_ck(G.Player.Pos_x, G.Player.Pos_z, pEm->Pos_x, pEm->Pos_z);

    if (!pEm->Routine_2)
    {
        ;
        if (G.Cbuf_id)
        {
            Mot_play_sp(pEm, 1, 3, JOINT_FWD);
        }
        Goto01(pEm, Dir, 8);
    }
}

static VOID Em2a_critical_br(ENEMY_WORK* pEm)
{
}

static VOID Em2a_critical(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    SVECTOR Svec = { 2000, 0, 0, 0 };   // 2000 ahead of the enemy, rotated by the facing
    VECTOR Vec;                         // world position the player is pulled to

    Rot_vector(pEm->Cdir_y, &Svec, &Svec);
    Vec.vx = pEm->Pos_x + Svec.vx;
    Vec.vz = pEm->Pos_z + Svec.vz;

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        pEm->Timer0 = 0;
        pEm->Timer1 = 0;
        pEm->Be_flg |= (EM_BE_DYING | SC_AT);
        G.Player.Be_flg |= (EM_BE_DYING | SC_AT);
        pEm->Routine_2++;

    case EM2B_CRIT_DRAW:
        if (++pEm->Timer0 == 7)
        {
            pEm->Timer0 = 0;
            pEm->Routine_2++;
        }
        if (!pEm->Timer1)
        {
            pEm->Timer1 = Approach(&G.Player.Pos_x, &Vec, 400);
        }
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 256);
        Goto00((ENEMY_WORK*)&G.Player, pEm->Pos_x, pEm->Pos_z, 256);
        pEm->Move_cnt = 0;
        Mot_play(pEm, 2, 15, JOINT_FWD);
        break;

    case EM2B_CRIT_WAIT:
        if (++pEm->Timer0 == 15)
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM2B_R1_SWIPE, RNO_INIT);
        }

        pEm->Move_cnt = 0;
        Mot_play(pEm, 2, 15, JOINT_FWD);
    }
}

static VOID Em2a_opening_br(ENEMY_WORK* pEm)
{
}

static VOID Em2a_opening(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        pEm->Move_cnt = 0;
        pEm->Type |= EM_TYPE_SCE_FLG;
        Mot_play_sp(pEm, 10, 0, JOINT_FWD);
        pEm->Timer0 = 0;
        pEm->Routine_2++;

    case EM2B_OPEN_WAIT:
        if (pEm->Sce_free0 == 1)
        {
            pEm->Type &= (USHORT)~EM_TYPE_SCE_FLG;
            pEm->Routine_2++;
            pEm->Move_cnt = 1;
            EF(pEm)->Fire_light_flg = 1;
        }

        break;

    case EM2B_OPEN_PLAY:
        pEm->Move_no = 10;
        if (pEm->Move_cnt < 16)
        {
            Mot_play_sp(pEm, 10, 0, JOINT_FWD);
            break;
        }
        if (pEm->Sce_free0 == 2)
        {
            pEm->Routine_2++;
        }

        break;

    case EM2B_OPEN_REST:
        pEm->Move_no = 10;
        pEm->Routine_2 += Mot_play_sp(pEm, 10, 0, JOINT_FWD);
        if (pEm->Sce_free0 == 3)
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM2B_R1_WALK, RNO_INIT);
        }
        break;

    case EM2B_OPEN_DELAY:
        if (++pEm->Timer0 >= 6)
        {
            pEm->Routine_2++;
        }
        if (pEm->Sce_free0 == 3)
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM2B_R1_WALK, RNO_INIT);
        }
        break;

    case EM2B_OPEN_REVERSE:
        Mot_play(pEm, 10, 3, JOINT_REV);
        if (pEm->Sce_free0 == 3)
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM2B_R1_WALK, RNO_INIT);
        }
    }
}

static VOID Em2b_damage_ck(ENEMY_WORK* pEm)
{
    static ULONG Buf0;      // S_rnd state of the 1-in-4 flinch roll
    static ULONG Buf1;      // S_rnd state of the 1-in-4 flinch roll
    static ULONG Buf2;      // S_rnd state of the 1-in-3 flinch roll
    static ULONG Buf3;      // S_rnd state of the 1-in-3 flinch roll
    register ULONG Rnd_adv; // flinch roll: 0 one in 4, 1 none, 2 one in 3
    Rnd_adv = 0;

    EF(pEm)->Escape_cnt = 0;

    EF(pEm)->Dm_eff_rtn = 0;

    switch ((SCHAR)EF(pEm)->Dm_wep)
    {
    case ITEM_02:
    case ITEM_03:
    case ITEM_04:

        Dm_eff_blood(pEm, 1, 0, ESP_TYPE(6, 0), 0x2000, 3);
    // cases 2..4 fall through to case 12 and case 15 jumps to the label; the label and switch (0) shape is for code generation
    case ITEM_12: rnd_adv_one: switch (0) default: Rnd_adv = 1;
        break;

    case ITEM_05: // same body as case 13 below, written twice for code generation
    case ITEM_06:
        Dm_eff_blood(pEm, 1, 0, ESP_TYPE(6, 0), 0x2000, 3);
        break;

    case ITEM_07:
        Dm_eff_blood(pEm, 4, 0, ESP_TYPE(6, 0), 0x2400, 3);
        Dm_eff_blood(pEm, 2, 0, ESP_TYPE(6, 0), 0x2300, 2);
        Rnd_adv = 2;
        break;
    case ITEM_08:
        Dm_eff_blood(pEm, 4, 0, ESP_TYPE(6, 0), 0x2600, 3);
        Dm_eff_blood(pEm, 4, 0, ESP_TYPE(6, 0), 0x2500, 2);
        Rnd_adv = 2;
        break;
    case ITEM_09:
        Dm_eff_blood(pEm, 3, 4, ESP_TYPE(6, 0), 0x1100, 7);
        Rnd_adv = 2;
        break;
    case ITEM_10:
        Dm_eff_blood(pEm, 5, 4, ESP_TYPE(6, 0), 0x1100, 7);

        Rnd_adv = 1;
    case ITEM_16:
        pEm->Damage_no = 0;
        break;    // 10 falls into 16; Damage_no is always set again below
    case ITEM_11:
        Dm_eff_blood(pEm, 3, 4, ESP_TYPE(1, 1), 0x1100, 7);
        Rnd_adv = 2;
        break;

    case ITEM_13:
        Dm_eff_blood(pEm, 1, 0, ESP_TYPE(6, 0), 0x2000, 3);
        break;
    case ITEM_14:
        Dm_eff_spark(pEm);
        Rnd_adv = 2;
        break;
    case ITEM_15:
        Dm_eff_0f(pEm);

        goto rnd_adv_one;

    case ITEM_01: case ITEM_17: case ITEM_19:   // empty: the switch's case range is 1..19
        break;
    case ITEM_18:
        Dm_eff_0f(pEm);
    }

    if (!(EF(pEm)->Attribute & EM2B_ATTR_DASH))
    {
        switch (Rnd_adv)
        {
        case 0:
            if (S_rnd(4, &Buf0, &Buf1))
            {
                if (pEm->Damage_flg & DAMAGE_FLG_HIT_FRONT)
                {
                    pEm->Damage_no = 2;
                }
                else
                {
                    pEm->Damage_no = 1;
                }

                return;
            }
        case 1:
            break;
        case 2:
            if (S_rnd(3, &Buf2, &Buf3))
            {
                if (pEm->Damage_flg & DAMAGE_FLG_HIT_FRONT)
                {
                    pEm->Damage_no = 2;
                    return;
                }
                pEm->Damage_no = 1;

                return;
            }
        }
    }

    pEm->Damage_no = 0;
}

static VOID Em2b_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (pEm->Routine_1 != EM2B_DM_LATCHED)
    {
        EF(pEm)->Dm_wep = pEm->Routine_1;
        pEm->Routine_1 = EM2B_DM_LATCHED;
        Em2b_damage_ck(pEm);
    }

    Em2b_damage[pEm->Damage_no](pEm, Kan, Seq);
}

static VOID Em2b_dm_no(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    *(ULONG*)&pEm->Routine_0 = pEm->Tmp_routine;

    if (pEm->Routine_0 == EM_R0_MOVE)
    {
        Em2b_mv[pEm->Routine_1](pEm, Kan, Seq);
    }
    else
    {
        *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM2B_R1_WALK, RNO_INIT);
    }
}

static VOID Em2b_dm_f(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_3)
    {
    case RNO_INIT:
        pEm->Routine_3 = EM2B_DMF_PLAY;
        pEm->Timer0 = Rnd() & 1;
    case EM2B_DMF_PLAY:
        pEm->Routine_3 += Mot_play_sp(pEm, pEm->Timer0 + 6, 3, JOINT_FWD);
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 8);
        break;

    case EM2B_DMF_END:
        *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM2B_R1_WALK, RNO_INIT);
    }
}

static VOID Em2b_dm_b(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_3)
    {
    case RNO_INIT:
        pEm->Routine_3 += Mot_play_sp(pEm, 5, 15, JOINT_FWD);
        break;

    case EM2B_DMB_END:
        *(ULONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM2B_R1_WALK, RNO_INIT);
    }
}

static VOID Em2b_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Em2b_die[0](pEm, Kan, Seq);
}

static VOID Em2b_dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    SVECTOR Rstart;     // effect offset for the current shot

    register PARTS_W* pParts = G.Player.pSin_parts_ptr;     // player's parts, launcher effect attach point
    register PARTS_W* pEm_Parts = pEm->pSin_parts_ptr;      // enemy's parts

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        pEm->Be_flg |= (EM_BE_DYING | SC_AT);
        pEm->Damage_cnt |= DAMAGE_CNT_HOLD;
        EF(pEm)->Bak_x = pEm->Pos_x;
        EF(pEm)->Bak_z = pEm->Pos_z;
        pEm->Pos_x = -14547;
        pEm->Pos_z = -14636;
        pEm->Cdir_y = 1432;
        pEm->Timer1 = 0;
        pEm->Timer2 = 0;
        EF(pEm)->Attribute |= EM2B_ATTR_DEAD;
        SetMove(pEm, 5, 10, 0);
        JointMove(pEm, Kan, Seq, JOINT_FWD, ONE);

        G.Stop_flg |= STOP_PL;
        G.Stop_flg |= STOP_PAD;
        G.Status_flg |= STAT_CINESCO;
        Bak_pos_x = G.Player.Pos_x;
        Bak_pos_z = G.Player.Pos_z;
        Bak_dir_y = G.Player.Cdir_y;
        Bak_cut_no = G.SaveData.Cut_no;
        G.Player.Pos_x = -19025;
        G.Player.Pos_y = 200;
        G.Player.Pos_z = -20861;
        G.Player.Cdir_y = 4433;

        G.Status_flg |= STAT_CAM_LOCK;
        Cut_change(11);
        Main.Bg_chg_flg = BG_CHG_NEW_CUT;

        pEm->Sce_free1 = 1;
        pEm->Timer0 = 0;
        pEm->Routine_2++;

    case EM2B_DEAD_WAIT:

        if (pEm->Timer1)
        {
            G.Key |= KEY_AIM;
        }
        else
        {
            G.Key |= (KEY_AIM | KEY_AIM_FIRE);
            pEm->Timer2 = 1;    // frame counter for the Esp_kill below
        }
        if (*(SCHAR*)&pEm->Timer2 == 8)
        {
            Esp_kill(ESP_ID_02, ESP_TYPE(5, 1), 0);
        }
        if ((SCHAR)pEm->Timer2 > 0)
        {
            pEm->Timer2++;
        }
        if (pEm->Sce_free1 == 2)
        {
            pEm->Timer1 = 1;
            G.Stop_flg &= ~STOP_PL;
        }
        if (pEm->Sce_free1 != 3)
        {
            break;
        }

        G.Stop_flg |= STOP_PL;
        Cut_change(8);
        Main.Bg_chg_flg = BG_CHG_NEW_CUT;

        G.Player.Be_flg |= (KAGE_MASK | DISP_OFF);
        Pl_launcher_set(pEm, 10000);
        pEm->Timer0 = 0;
        pEm->Routine_2++;

    case EM2B_DEAD_CUT1:
        Rstart.vx = 600;
        Rstart.vz = 400;
        Rstart.vy = 0;
        if (pEm->Timer0 == 1)
        {
            EspCall2(0x02, 5, 1, ONE, ESP_DIR_ID2(0, ESP_ID2_EM2B_SHOT1), &pParts[11].Workm, &Rstart);
            SoundEffect(SE_BANK_ARMS, 0x00, SE_3D, &G.Player.Pos_x);
        }
        if (pEm->Timer0 == 15)
        {
            G.Stop_flg |= STOP_ESP;
        }
        if (++pEm->Timer0 == 40)
        {
            pEm->Routine_2++;
        }
        break;

    case EM2B_DEAD_CUT2_INIT:
        G.Stop_flg &= ~STOP_ESP;
        Esp_kill(ESP_ID_03, ESP_TYPE(2, 1), 0);
        Esp_kill2(ESP_ID2_EM2B_SHOT1);
        Cut_change(9);
        Main.Bg_chg_flg = BG_CHG_NEW_CUT;

        Pl_launcher_set(pEm, 5000);
        pEm->Timer0 = 0;
        pEm->Routine_2++;

    case EM2B_DEAD_CUT2:
        Rstart.vx = 600;
        Rstart.vz = 400;
        Rstart.vy = 0;
        if (pEm->Timer0 == 1)
        {
            EspCall2(0x02, 5, 1, ONE, ESP_DIR_ID2(0, ESP_ID2_EM2B_SHOT2), &pParts[11].Workm, &Rstart);
            SoundEffect(SE_BANK_ARMS, 0x00, SE_3D, &G.Player.Pos_x);
        }
        if (pEm->Timer0 == 7)
        {
            G.Stop_flg |= STOP_ESP;
        }
        if (++pEm->Timer0 == 32)
        {
            pEm->Routine_2++;
        }
        break;

    case EM2B_DEAD_CUT3_INIT:
        G.Stop_flg &= ~STOP_ESP;
        Esp_kill(ESP_ID_03, ESP_TYPE(2, 1), 0);
        Esp_kill2(ESP_ID2_EM2B_SHOT2);
        Cut_change(10);
        Main.Bg_chg_flg = BG_CHG_NEW_CUT;

        Pl_launcher_set(pEm, 3000);
        pEm->Timer0 = 0;
        pEm->Routine_2++;

    case EM2B_DEAD_CUT3:
        Rstart.vx = 600;
        Rstart.vz = 400;
        Rstart.vy = 0;
        if (pEm->Timer0 == 1)
        {
            EspCall2(0x27, 2, 1, ONE, ESP_DIR_ID2(0, ESP_ID2_EM2B_SHOT3), &pParts[11].Workm, &Rstart);
            SoundEffect(SE_BANK_ARMS, 0x00, SE_3D, &G.Player.Pos_x);
        }
        if (++pEm->Timer0 == 10)
        {
            pEm->Routine_2++;
            Esp_kill2(ESP_ID2_EM2B_SHOT3);
            Pad_vib_set0(6, 3);
            Pad_vib_fade_set(60, 250, 0, 0);
        }
        break;

    case EM2B_DEAD_EXPLODE:
        Esp_kill2(ESP_ID2_EM2B_SHOT3);

        Main.Vloop = 5;
        G.Status_flg |= STAT_QUAKE_LARGE;
        pEm->Be_flg |= KAGE_MASK;
        Rstart.vx = pEm->Pos_x;
        Rstart.vy = -1800;
        Rstart.vz = pEm->Pos_z;
        EspCall(0x03, 7, 3, 0x5000, 0, &GsIDMATRIX, &Rstart);

        SoundEffect(SE_BANK_ARMS, 0x0A, SE_3D, &pEm->Pos_x);
        SoundEffect(SE_BANK_ROOM, 0x0F, SE_3D, &pEm->Pos_x);

        Rand = G.Random;

        Esp_kill2(ESP_ID2_EM2B_FLAME + 0);
        Esp_kill2(ESP_ID2_EM2B_FLAME + 1);
        Esp_kill2(ESP_ID2_EM2B_FLAME + 2);
        Esp_kill2(ESP_ID2_EM2B_FLAME + 3);
        Esp_kill2(ESP_ID2_EM2B_FLAME + 4);
        Esp_kill2(ESP_ID2_EM2B_FLAME + 5);
        Esp_kill2(ESP_ID2_EM2B_FLAME + 6);
        Esp_kill2(ESP_ID2_EM2B_FLAME + 7);
        Esp_kill2(ESP_ID2_EM2B_FLAME + 8);
        Esp_kill2(ESP_ID2_EM2B_FLAME + 9);
        Esp_kill2(ESP_ID2_EM2B_FLAME + 10);
        Esp_kill2(ESP_ID2_EM2B_FLAME + 11);
        Esp_kill2(ESP_ID2_EM2B_FLAME + 12);
        Esp_kill2(ESP_ID2_EM2B_FLAME + 13);
        Esp_kill2(ESP_ID2_EM2B_FLAME + 14);
        Xa_play(XA_MODE_STAGE, 3);
        G.Status_flg |= STAT_VOICE_OVER; // cleared when the XA ends; EM2B_DEAD_SCATTER waits for it

        Em2b_parts_fly_init(pEm);
        Em_explosion_set(pEm, 0);
        Em_explosion_set(pEm, 3);
        Em_explosion_set(pEm, 5);
        Em_explosion_set(pEm, 7);
        Em_explosion_set(pEm, 13);
        Em_explosion_set(pEm, 20);

        pEm->Timer0 = 0;
        pEm->Type |= EM_TYPE_SCE_FLG;
        pEm->Routine_2++;

    case EM2B_DEAD_SCATTER:

        Em2b_parts_fly_move(pEm);

        if (pEm->Timer0++ < 14)
        {
            Rstart.vx = pEm->Pos_x + (SCHAR)Rnd() * 20;
            Rstart.vy = (SCHAR)Rnd() * 20 - 2500;
            Rstart.vz = pEm->Pos_z + (SCHAR)Rnd() * 20;
            EspCall(0x03, 7, 3, 0x5000, 0, &GsIDMATRIX, &Rstart);
        }

        if (pEm->Timer0 == 16)
        {
            G.Status_flg &= ~STAT_QUAKE_LARGE;
            pEm_Parts[0].Be_flg = 0;
            pEm_Parts[3].Be_flg = 0;
            pEm_Parts[5].Be_flg = 0;
            pEm_Parts[7].Be_flg = 0;
            pEm_Parts[13].Be_flg = 0;
            pEm_Parts[20].Be_flg = 0;
            Em2b_parts_smoke(pEm);
        }

        if (!StatFlag(STAT_VOICE_OVER))
        {
            Em_dead_flg_on(pEm);

            G.Player.Pos_x = Bak_pos_x;
            G.Player.Pos_y = 0;
            G.Player.Pos_z = Bak_pos_z;
            G.Player.Cdir_y = Bak_dir_y;
            EF(pEm)->Fire_light_flg = 0;
            pEm->Routine_2++;
        } break;

    case EM2B_DEAD_RESTORE:
        if (pEm->Sce_free1 == 4)
        {
            Main.Vloop = 2;

            Em2b_parts_fly_end(pEm, EF(pEm)->Bak_x, EF(pEm)->Bak_z);

            pEm->Pos_x = EF(pEm)->Bak_x;
            pEm->Pos_z = EF(pEm)->Bak_z;

            Cut_change(Bak_cut_no);
            G.Stop_flg &= ~STOP_PL;
            G.Stop_flg &= ~STOP_PAD;
            Main.Bg_chg_flg = BG_CHG_NEW_CUT;
            G.Player.Be_flg &= ~(KAGE_MASK | DISP_OFF);

            pEm->Routine_2++;
        }
    }
}

VOID Em12b_Pldm(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Em2b_pldm_tbl[pEm->Routine_1](pEm, Kan, Seq);
}

static VOID Em2b_pl_die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    SVECTOR Svec;       // effect offset; EM2B_KILL_PLAY sets vx only every second update, alternating sides, and leaves it unset otherwise
    register PARTS_W* pParts = pEm->pSin_parts_ptr;     // root part, effect attach point

    Svec.vy = -300;
    Svec.vz = 0;

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        pEm->Timer0 = 0;
        pEm->Timer1 = 0;

        Svec.vx = 250;
        EspCall(0x00, 6, 0, 0x2300, 0, &pParts->Workm, &Svec);
        EspCall(0x00, 6, 0, 0x2300, 0, &pParts->Workm, &Svec);
        Svec.vx = 250;
        EspCall(0x00, 6, 0, 0x2300, ANGLE_180, &pParts->Workm, &Svec);
        EspCall(0x00, 6, 0, 0x2300, ANGLE_180, &pParts->Workm, &Svec);
        pEm->Routine_2++;

    case EM2B_KILL_START:
        SetMove(pEm, 0, 0, 0);
        JointMove(pEm, Kan, Seq, JOINT_FWD, ONE);
        pEm->Cdir_y += ANGLE_180;
        Null_pos_set(pEm, Kan, Seq, JOINT_FWD);
        pEm->Cdir_y -= ANGLE_180;

        pEm->Routine_2++;
        break;

    case EM2B_KILL_PLAY:
        JointMove(pEm, Kan, Seq, JOINT_FWD, ONE);
        if (pEm->Move_cnt == 108)
        {
            pEm->Routine_2++;
        }

        pEm->Timer1++;

        if (pEm->Timer1 == 2)
        {
            if (pEm->Timer0)
            {
                Svec.vx = 250;
            }
            else
            {
                Svec.vx = -250;
            }

            pEm->Timer0 ^= 1;
            pEm->Timer1 = 0;
        }

        if (pEm->Move_cnt < 80)
        {
            EspCall(0x00, 3, 0, 0x2000, 0, &pParts->Workm, &Svec);
            EspCall(0x00, 6, 0, 0x2000, 0, &pParts->Workm, &Svec);
        }
        pEm->Cdir_y += ANGLE_180;
        Null_pos_set(pEm, Kan, Seq, JOINT_FWD);
        pEm->Cdir_y -= ANGLE_180;
    }
}

static VOID Em2b_pl_dm_f(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register ULONG Tmp;     // JointMove completion flag(s)
    register SHORT Dir;     // facing of the attacker, the knock direction
    register ENEMY_WORK* pEnemy = (ENEMY_WORK*)pEm->pEnemy_ptr;     // the attacking enemy
    SVECTOR Svec;           // dust effect offset

    Dir = pEnemy->Cdir_y;

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SetMove(pEm, 3, 0, 3);
        SoundEffect(SE_BANK_CORE, SOUND_CORE_PL1, SE_3D, &pEm->Pos_x);
        pEm->Routine_2 = EM2B_KNOCK_SLIDE;
        pEm->Timer0 = 5;
        pEm->Timer1 = 0;
        pEm->Timer2 = 1;
        pEm->Spd_x = 700;
        pEm->Spd_z = 0;

        pEm->Damage_cnt |= DAMAGE_CNT_HOLD;
        pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH;
    case EM2B_KNOCK_SLIDE:
        Add_spdXZ(pEm, Dir);
        if (!pEm->Timer1)
        {
            pEm->Timer1 = JointMove(pEm, pEm->pSub1_kan_t_ptr, pEm->pSub1_seq_t_ptr, JOINT_FWD, 0x400);

            if (!pEm->Timer1)
            {
                pEm->Timer1 = JointMove(pEm, pEm->pSub1_kan_t_ptr, pEm->pSub1_seq_t_ptr, JOINT_FWD, 0x400);
            }
        }
        if (!--pEm->Timer0)
        {
            pEm->Routine_2++;
        }
        pEm->Spd_x -= 100;

        if (pEm->Sca_info & SCA_HIT_SOLID)
        {
            pEm->Routine_2 = EM2B_KNOCK_WALL_INIT;
            pEm->Timer2 = 0;
        }
        break;

    case EM2B_KNOCK_DOWN_INIT:
        SetMove(pEm, 4, 0, 3);
        pEm->Timer0 = 0;
        pEm->Timer2 = 0;
        SoundEffect(SE_BANK_ROOM, 0x2A, SE_3D, &pEm->Pos_x);
        pEm->Routine_2 = EM2B_KNOCK_DOWN;
    case EM2B_KNOCK_DOWN:
        Add_spdXZ(pEm, Dir);
        Tmp = JointMove(pEm, pEm->pSub1_kan_t_ptr, pEm->pSub1_seq_t_ptr, JOINT_FWD, 0x400);

        Tmp += JointMove(pEm, pEm->pSub1_kan_t_ptr, pEm->pSub1_seq_t_ptr, JOINT_FWD, 0x400);

        pEm->Routine_2 += Tmp;

        Svec.vx = Svec.vz = 0;
        Svec.vy = 100;
        pEm->Timer0++;
        if (pEm->Timer0 >= 6 && pEm->Timer0 < 14)
        {
            Set_esp_w(pEm, 4, ESP_TYPE(5, 10), 0x448, 0, 4, &Svec);
            Set_esp_w(pEm, 4, ESP_TYPE(5, 10), 0x448, 0, 7, &Svec);
        }

        pEm->Spd_x -= 10;
        if (pEm->Spd_x < 0)
        {
            pEm->Spd_x = 0;
        }
        break;

    case EM2B_KNOCK_END:
        *(ULONG*)&pEm->Routine_0 = SetActorState(PL_R0_MOVE, PL_R1_MV_STAND, RNO_INIT);
        pEm->Damage_cnt = DAMAGE_CNT_NONE;
        pEm->Neck_flg &= ~(NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH);
        break;

    case EM2B_KNOCK_WALL_INIT:
        SetMove(pEm, 1, 0, 3);
        pEm->Routine_2++;
        SoundEffect(SE_BANK_CORE, SOUND_CORE_PL2, SE_3D, &pEm->Pos_x);
        SoundEffect(SE_BANK_ROOM, 0x29, SE_3D, &pEm->Pos_x);

    case EM2B_KNOCK_WALL:
        Tmp = JointMove(pEm, pEm->pSub1_kan_t_ptr, pEm->pSub1_seq_t_ptr, JOINT_FWD, 0x400);

        Tmp += JointMove(pEm, pEm->pSub1_kan_t_ptr, pEm->pSub1_seq_t_ptr, JOINT_FWD, 0x400);

        if (Tmp)
        {
            pEm->Routine_2++;
        }
        break;

    case EM2B_KNOCK_WALL_DOWN_INIT:
        SetMove(pEm, 5, 0, 3);
        pEm->Routine_2++;

        pEm->Timer0 = 0;    // so the first pass of EM2B_KNOCK_WALL_DOWN already goes negative and moves on

    case EM2B_KNOCK_WALL_DOWN:
        JointMove(pEm, pEm->pSub1_kan_t_ptr, pEm->pSub1_seq_t_ptr, JOINT_REV, 0x400);

        pEm->Timer0 -= 1 + Gacha_ch() * 5;
        if (pEm->Timer0 < 0)
        {
            pEm->Routine_2 = EM2B_KNOCK_GETUP_INIT;
        }
        break;

    case EM2B_KNOCK_GETUP_INIT:
        SetMove(pEm, 2, 0, 3);
        pEm->Routine_2++;
        pEm->Damage_cnt = DAMAGE_CNT_NONE;

    case EM2B_KNOCK_GETUP:
        Tmp = JointMove(pEm, pEm->pSub1_kan_t_ptr, pEm->pSub1_seq_t_ptr, JOINT_FWD, 0x400);

        if (Tmp)
        {
            pEm->Routine_2 = EM2B_KNOCK_RECOVER;
            SetMove(pEm, 6, 0, 3);
        }
        break;

    case EM2B_KNOCK_RECOVER:
        Tmp = JointMove(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, JOINT_REV, 0x400);

        if (!Tmp)
        {
            Tmp = JointMove(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, JOINT_REV, 0x400);
        }

        if (Tmp)
        {
            pEm->Routine_2 = EM2B_KNOCK_END;
        }
    }

    if (*(SCHAR*)&pEm->Timer2)
    {
        Goto00(pEm, pEnemy->Pos_x, pEnemy->Pos_z, 32);
    }
}

static VOID Em2b_pl_dm_b(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register ULONG Tmp;     // JointMove completion flag(s)
    register SHORT Dir;     // facing of the attacker, the knock direction
    register ENEMY_WORK* pEnemy = (ENEMY_WORK*)pEm->pEnemy_ptr;     // the attacking enemy

    Dir = pEnemy->Cdir_y;

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        SoundEffect(SE_BANK_CORE, SOUND_CORE_PL2, SE_3D, &pEm->Pos_x);
        SetMove(pEm, 6, 0, 3);
        pEm->Routine_2 = EM2B_SLIDE_MOVE;
        pEm->Timer1 = 10;
        pEm->Timer2 = 1;
        pEm->Spd_x = 300;
        pEm->Spd_z = 0;

        pEm->Damage_cnt |= DAMAGE_CNT_HOLD;
        pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH;

    case EM2B_SLIDE_MOVE:

        Add_spdXZ(pEm, Dir);
        pEm->Routine_2 += JointMove(pEm, pEm->pSub1_kan_t_ptr, pEm->pSub1_seq_t_ptr, JOINT_FWD, 0x400);

        if (--pEm->Timer1 > 0)
        {
            pEm->Spd_x -= 15;
        }
        else
        {
            pEm->Spd_x -= 25;
        }
        if (pEm->Spd_x < 0)
        {
            pEm->Spd_x = 0;
        }
        break;

    case EM2B_SLIDE_RISE_INIT:
        SetMove(pEm, 2, 0, 3);
        pEm->Routine_2++;
        pEm->Timer2 = 0;
        pEm->Damage_cnt = DAMAGE_CNT_NONE;

    case EM2B_SLIDE_RISE:
        Tmp = JointMove(pEm, pEm->pSub1_kan_t_ptr, pEm->pSub1_seq_t_ptr, JOINT_FWD, 0x400);

        Tmp += JointMove(pEm, pEm->pSub1_kan_t_ptr, pEm->pSub1_seq_t_ptr, JOINT_FWD, 0x400);

        if (Tmp)
        {
            pEm->Routine_2++;
            SetMove(pEm, 6, 0, 3);
        }
        break;

    case EM2B_SLIDE_RECOVER:
        Tmp = JointMove(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, JOINT_REV, 0x400);

        if (!Tmp)
        {
            Tmp = JointMove(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, JOINT_REV, 0x400);
        }

        if (Tmp)
        {
            *(ULONG*)&pEm->Routine_0 = SetActorState(PL_R0_MOVE, PL_R1_MV_STAND, RNO_INIT);
            pEm->Damage_cnt = DAMAGE_CNT_NONE;
            pEm->Neck_flg &= ~(NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH);
        }
    }

    if (*(SCHAR*)&pEm->Timer2)
    {
        Goto01(pEm, Dir, 32);
    }
}

static VOID Em2b_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
}
