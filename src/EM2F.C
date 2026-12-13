/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\EM2F.C
 */
#define EM_SUB_TU_DIRECTION_CK_SHORT_ARGS   // EM_SUB.H declares Direction_ck with SHORT arguments
#include "EM2F.H"
#include "EM_SUB.H"
#include "ESP.H"
#include "JOINT.H"
#include "MD_SUB.H"
#include "MAIN.H"
#include "OBA.H"
#include "PAD.H"
#include "PLAYER.H"
#include "SCA.H"
#include "SND.H"
#include "SPL_AUTO.H"
#include "SUB.H"
#include "MATRIX.H"
#include "EM\EM_BE.H"
#include "FLAG\FLAG_ROOM.H"
#include "FLAG\FLAG_ROOM_EM.H"
#include "FLAG\FLAG_ANIM.H"
#include "FLAG\FLAG_STATUS.H"
#include "FLAG\FLAG_STOP.H"
#include "ITEM\ITEM.H"
#include "PL\PL_BE.H"
#include "SCE\SCE_OM.H"

#define PARENT_FREE(p) ((EM2E_FREE*)EmFree((ENEMY_WORK*)(p)->pEnemy_ptr))       // free block of the plant body (pEnemy_ptr) owning this part

// life values, not read by this overlay
static USHORT Em23_life = 0x12C;         // normal mode
static USHORT Em23_life_easy = 0x12C;    // easy mode
// life table, normal mode
static USHORT Em2a_life[10] =
{
    0xFA,    // 0 //
    0x1C2,   // 1 //
    0x12C,   // 2 //
    0x12C,   // 3 //
    0xDC,    // 4 //
    0x12C,   // 5 //
    0x190,   // 6 //
    0x12C,   // 7 //
    0x190,   // 8 //
    0x15E    // 9 //
};

// life table, easy mode
static USHORT Em2a_life_easy[10] =
{
    0xB4,    // 0 //
    0x154,   // 1 //
    0xDC,    // 2 //
    0xF0,    // 3 //
    0xAF,    // 4 //
    0xF0,    // 5 //
    0x136,   // 6 //
    0xF0,    // 7 //
    0x136,   // 8 //
    0x12C    // 9 //
};
static USHORT Em2b_life = 0xFA;          // normal mode
static USHORT Em2b_life_easy = 0xC8;     // easy mode

// life values for SYS_WESTERN_VER, not read by this overlay
static USHORT Em23_life_flg40 = 0xF0;         // normal mode
static USHORT Em23_life_easy_flg40 = 0xF0;    // easy mode
// life table, normal mode
static USHORT Em2a_life_flg40[10] =
{
    0xFA,    // 0 //
    0x1C2,   // 1 //
    0x12C,   // 2 //
    0x12C,   // 3 //
    0xDC,    // 4 //
    0x12C,   // 5 //
    0x190,   // 6 //
    0x12C,   // 7 //
    0x190,   // 8 //
    0x15E    // 9 //
};

// life table, easy mode
static USHORT Em2a_life_easy_flg40[10] =
{
    0xB4,    // 0 //
    0x154,   // 1 //
    0xDC,    // 2 //
    0xF0,    // 3 //
    0xAF,    // 4 //
    0xF0,    // 5 //
    0x136,   // 6 //
    0xF0,    // 7 //
    0x136,   // 8 //
    0x12C    // 9 //
};
static USHORT Em2b_life_flg40 = 0xFA;         // normal mode
static USHORT Em2b_life_easy_flg40 = 0xC8;    // easy mode
static ULONG Em2f_die_nml_cnt = 0;            // Em2f_Die_nml calls, counted up to 4; later calls set ROOM_FLG_20

// Routine_0 handlers
static CODE_PTR Em2f_routine_0[8] =
{
    &Em2f_Init,       // EM_R0_INIT //
    &Em2f_Move,       // EM_R0_MOVE //
    &Em2f_Damage,     // EM_R0_DAMAGE //
    &Em2f_Die,        // EM_R0_DIE //
    &Em2f_Scenario,   // EM_R0_SCENARIO //
    0,                // 5 //
    0,                // 6 //
    &Em2f_Dead        // EM_R0_DEAD //
};

// move handlers, indexed by Routine_1
static CODE_PTR Mv_move_tbl[10] =
{
    &Em2f_move_taiki,     // EM2F_R1_IDLE0 //
    &Em2f_move_taiki,     // EM2F_R1_IDLE1 //
    &Em2f_move_taiki,     // EM2F_R1_IDLE2 //
    &Em2f_move_atck,      // EM2F_R1_ATTACK //
    &Em2f_move_neck,      // EM2F_R1_NECK //
    &Em2f_move_dmg,       // EM2F_R1_FLINCH //
    &Em2f_move_color,     // EM2F_R1_COLOR //
    &Em2f_move_ivyfall,   // EM2F_R1_IVYFALL //
    &Em2f_move_gas,       // EM2F_R1_GAS //
    &Em2f_move_hole       // EM2F_R1_HOLE //
};

// attack steps, indexed by Routine_2
static CODE_PTR move_atck_tbl[3] =
{
    &move_atck00,   // RNO_INIT //
    &move_atck10,   // EM2F_ATCK_DELAY //
    &move_atck20    // EM2F_ATCK_SWING //
};

// unused
static UCHAR atck_wait_tbl[8] =
{
    8,    // 0 //
    15,   // 1 //
    8,    // 2 //
    4,    // 3 //
    8,    // 4 //
    15,   // 5 //
    8,    // 6 //
    4     // 7 //
};

// damage reactions, indexed by Routine_1
static CODE_PTR Em2f_dmg_tbl[6] =
{
    &Em2f_dmg_down,     // EM2F_DMG_DOWN //
    &Em2f_dmg_fall,     // EM2F_DMG_FALL //
    &Em2f_dmg_omake,    // EM2F_DMG_OMAKE //
    &Em2f_dmg_oki,      // EM2F_DMG_OKI //
    &Em2f_dmg_H2SO4,    // EM2F_DMG_H2SO4 //
    &Em2f_dmg_cut       // EM2F_DMG_CUT //
};

// reaction 2 steps, indexed by Routine_2
static CODE_PTR dmg_omake_tbl[2] =
{
    &Em2f_dmg_omake00,   // EM2F_OMAKE_WAIT //
    &Em2f_dmg_omake10    // EM2F_OMAKE_ATTACK //
};

// death handlers, indexed by Routine_1 - 1; the ITEM_10 and ITEM_16 entries are the fire death
static CODE_PTR em2f_die_tbl[19] =
{
    &Em2f_Die_nml,    // 0 //
    &Em2f_Die_nml,    // 1 //
    &Em2f_Die_nml,    // 2 //
    &Em2f_Die_nml,    // 3 //
    &Em2f_Die_nml,    // 4 //
    &Em2f_Die_nml,    // 5 //
    &Em2f_Die_nml,    // 6 //
    &Em2f_Die_nml,    // 7 //
    &Em2f_Die_nml,    // 8 //
    &Em2f_Die_fire,   // 9 //
    &Em2f_Die_nml,    // 10 //
    &Em2f_Die_nml,    // 11 //
    &Em2f_Die_nml,    // 12 //
    &Em2f_Die_nml,    // 13 //
    &Em2f_Die_nml,    // 14 //
    &Em2f_Die_fire,   // 15 //
    &Em2f_Die_nml,    // 16 //
    &Em2f_Die_nml,    // 17 //
    &Em2f_Die_nml     // 18 //
};

// blood effects by type
static BLOOD_DIR_TBL blood_id_tbl[6] =
{
    { 0, ESP_TYPE(1, 2), 0, ONE    }, // 0 //
    { 0, ESP_TYPE(1, 2), 0, 0x800  }, // 1 //
    { 4, ESP_TYPE(7, 1), 8, 0xC00  }, // 2 //
    { 6, ESP_TYPE(0, 0), 0, ONE    }, // 3 //
    { 5, ESP_TYPE(6, 0), 0, ONE    }, // 4 //
    { 5, ESP_TYPE(6, 0), 0, 0x800  }  // 5 //
};

// joint-blend table of Iv_jh0_head
static JH_TBL Iv_jh0_tbl[10] =
{
    { 0, ONE },         // 0 //
    { 1, ONE },         // 1 //
    { 3, ONE },         // 2 //
    { 5, ONE },         // 3 //
    { 2, 0x834 },       // 4 //
    { 4, 0x834 },       // 5 //
    { 6, 0x834 },       // 6 //
    { 0x12, 0x2BC },    // 7 //
    { 0xE, 0x2BC },     // 8 //
    { 0xA, 0x2BC }      // 9 //
};

// joint-blend array 0, shared by every ivy part
static JH_HEAD Iv_jh0_head[1] =
{
    { 0, 1, 0xA, 0, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0, { 0, -0x373, 0, 0 }, Iv_jh0_tbl }   // 0 //
};

// joint-blend table of Iv_jh1_head
static JH_TBL Iv_jh1_tbl[13] =
{
    { 0x11, 0xE00 },    // 0 //
    { 0xD, 0xE00 },     // 1 //
    { 9, 0xE00 },       // 2 //
    { 0x13, 0xA00 },    // 3 //
    { 0xF, 0xA00 },     // 4 //
    { 0xB, 0xA00 },     // 5 //
    { 0x10, 0x800 },    // 6 //
    { 0xC, 0x800 },     // 7 //
    { 8, 0x800 },       // 8 //
    { 0x15, 0x200 },    // 9 //
    { 0x14, 0x200 },    // 10 //
    { 0x16, 0x200 },    // 11 //
    { 7, 0 }            // 12 //
};

// joint-blend array 1, shared by every ivy part
static JH_HEAD Iv_jh1_head[1] =
{
    { 1, 2, 0xD, 0, 0, 0, 0, { 0, -0x373, 0, 0 }, 0, 0, 0, 0, { 0, -0x6E6, 0, 0 }, Iv_jh1_tbl }   // 0 //
};

VOID EM_MAIN(ENEMY_WORK* pEm)
{
    USHORT pPm;    // unused; the store of pEnemy_ptr is kept for code generation

    if (!StopFlag(STOP_EM))
    {
        if (pEm->Damage_cnt & DAMAGE_CNT_MASK)
        {
            pEm->Damage_cnt--;
        }

        if (((EM2F_FREE*)EmFree(pEm))->No_atck)
        {
            ((EM2F_FREE*)EmFree(pEm))->No_atck--;
        }

        Em2f_routine_0[pEm->Routine_0](pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr);

        if (!((EM2F_FREE*)EmFree(pEm))->Set60A)
        {
            pPm = (ULONG)pEm->pEnemy_ptr;
            if (((EM2F_FREE*)EmFree(pEm))->Col_flg)
            {
                if (PARENT_FREE(pEm)->Die_cnt)
                {
                    Pcolor_dec(pEm);
                }
            }
        }

        Oba_ck_em(pEm);
        Sca_ck_em(pEm, SCA_EM);
    }
}

static VOID Em2f_after(ENEMY_WORK* pEm)
{
    Iv_Jh_move(pEm);
}

static VOID Em2f_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;
    register ULONG i;

    *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM2F_R1_IDLE0, RNO_INIT);

    pEm->Be_flg |= (EM_BE_DYING | SC_AT | EM_BE_OBJ_INTERACT | KAGE_MASK);

    pEm->Life = -1;
    pEm->Neck_flg = 1;
    pEm->Neck_no = 0;

    pEm->Damage_flg = 0;
    pEm->Sce_flg = SCE_FLG_CLEAR;
    pEm->Down_cnt = 0;

    ((EM2F_FREE*)EmFree(pEm))->No_atck = 0;
    ((EM2F_FREE*)EmFree(pEm))->Set_dirz = 0;
    ((EM2F_FREE*)EmFree(pEm))->On_flg = 0;
    ((EM2F_FREE*)EmFree(pEm))->Hit_flg = 0;
    ((EM2F_FREE*)EmFree(pEm))->Col_flg = 0;
    ((EM2F_FREE*)EmFree(pEm))->Sick_flg = 0;

    for (i = 1; i < 3; i++)
    {
        pP_ptr = &pEm->pSin_parts_ptr[i];
        pP_ptr->Be_flg |= PARTS_BE_CUT_CK;
    }

    pEm->nOba = 1;
    pEm->Atd[0].Ofs_x = 0;
    pEm->Atd[0].Ofs_y = -500;
    pEm->Atd[0].Ofs_z = 0;
    pEm->Atd[0].At_w = 500;
    pEm->Atd[0].At_d = 500;
    pEm->Atd[0].At_h = 500;
    pEm->Atd[0].W = 500;
    pEm->Atd[0].D = 500;
    pEm->Eff_at_r = 1200;

    SetMove(pEm, 0, Rnd() & 0xF, 7);

    pEm->Type |= EM_TYPE_LOW_PRIO_FLG;

    if (!(pEm->Type & EM_TYPE_BYTE_MASK))
    {
        Kage_work_set(&pEm->pKage_work, 0, 0x320190, 0, pP_ptr->Workm.t);

        G.pFree_work = Iv_Jh_init(pEm, G.pFree_work);
        Em2f_die_nml_cnt = 0;
        pEm->Be_flg |= (KAGE_MASK | DISP_OFF);
        pEm->Type |= EM_TYPE_SCE_FLG;
        return;
    }
    else
    {
        pP_ptr = pEm->pSin_parts_ptr;
        pP_ptr->Be_flg |= PARTS_BE_NO_DRAW;
        pEm->pTafter_func = Em2f_after;

        ((EM2F_FREE*)EmFree(pEm))->Set60A = 0;
        ((EM2F_FREE_R*)EmFree(pEm))->Cut_flg = 0;

        if ((UCHAR)pEm->Type < TYPE_2F_HOLE)
        {
            pEm->Type |= EM_TYPE_SCE_FLG;
            // random rest heading, 0..510
            ((EM2F_FREE*)EmFree(pEm))->Base_dir = pEm->Cdir_y = (Rnd() & 0xFF) << 1;
            On_Ivyparts(pEm, 0);
        }
        else
        {
            pEm->Cdir_x = ANGLE_90;
            pEm->Routine_1 = EM2F_R1_HOLE;
            ((EM2F_FREE*)EmFree(pEm))->Set60A = 1;
            pEm->Be_flg |= (EM_BE_NO_STUCK_EFFECT | EM_BE_HIT_PART1 | EM_BE_HIT_PART2);
            Kage_work_set(&pEm->pKage_work, 0, 0x320190, 0, pP_ptr->Workm.t);
            if (pEm->Type == (EM_TYPE_LOW_PRIO_FLG | TYPE_2F_HOLE_DEAD))
            {
                pEm->Life = -1;
            }
            else
            {
                pEm->Life = 1;
                pEm->Cdir_y = ANGLE_180;
            }
        }
    }
}

static VOID Em2f_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!(UCHAR)pEm->Type)
    {
        Em2f_Mv_dummy(pEm, Kan, Seq);
    }
    else
    {
        Em2f_Mv_move(pEm, Kan, Seq);
    }
}

static VOID Em2f_Mv_dummy(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
}

static VOID Em2f_Mv_move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register UCHAR req;    // Set_req code from the plant body: Hand_req low 7 bits, minus 1
    USHORT pPm;            // unused; the store of pEnemy_ptr is kept for code generation

    Mv_move_tbl[pEm->Routine_1](pEm, Kan, Seq);

    if (!((EM2F_FREE*)EmFree(pEm))->Set60A)
    {
        pPm = (ULONG)pEm->pEnemy_ptr;
        if (PARENT_FREE(pEm)->Hand_req)
        {
            req = (PARENT_FREE(pEm)->Hand_req & 0x7F) - 1;
            if (pEm->Routine_1 != req)
            {
                if (PARENT_FREE(pEm)->Hand_req & 0x80)
                {
                    if (PARENT_FREE(pEm)->Req_att == ((EM2F_FREE*)EmFree(pEm))->Hand_no)
                    {
                        Set_req(pEm, req);
                    }
                }
                else
                {
                    if (((EM2F_FREE*)EmFree(pEm))->Att & PARENT_FREE(pEm)->Req_att)
                    {
                        Set_req(pEm, req);
                    }
                }
            }
        }
    }
}

static VOID Em2f_move_taiki(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!pEm->Routine_2)
    {
        pEm->Routine_2 = EM2F_IDLE_PLAY;
        ((EM2F_FREE*)EmFree(pEm))->Set_dir = ((EM2F_FREE*)EmFree(pEm))->Base_dir;
        ((EM2F_FREE*)EmFree(pEm))->Set_dirz = 0;
        SetMove(pEm, pEm->Routine_1, ((EM2F_FREE*)EmFree(pEm))->Hand_no << (pEm->Routine_1 + 2), 7);
    }

    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
    On_Ivyparts(pEm, 0);
}

static VOID Em2f_move_atck(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register ENEMY_WORK* pIv;     // the plant body (parent enemy)
    register PLAYER_WORK* pTg;    // player or sub-player the plant targets

    move_atck_tbl[pEm->Routine_2](pEm, Kan, Seq);

    pIv = (ENEMY_WORK*)pEm->pEnemy_ptr;

    pTg = (((EM2E_FREE*)EmFree(pIv))->Target_pl) ? (PLAYER_WORK*)G.pEnemy[1] : &G.Player;

    if (pTg->Damage_cnt & DAMAGE_CNT_HOLD)
    {
        ((EM2F_FREE*)EmFree(pEm))->Hit_flg = 1;
    }

    On_Ivyparts(pEm, 0);
}

static VOID move_atck00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    pEm->Routine_2++;

    pEm->Timer0 = ((EM2F_FREE*)EmFree(pEm))->Hand_no * 2 + ((Rnd() & 3) + 1);

    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
}

static VOID move_atck10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register ENEMY_WORK* pIv;     // the plant body (parent enemy)
    register PLAYER_WORK* pTg;    // player or sub-player to lash toward

    if (!--pEm->Timer0)
    {
        pEm->Routine_2++;

        pIv = (ENEMY_WORK*)pEm->pEnemy_ptr;

        ((EM2F_FREE*)EmFree(pEm))->Hit_flg = 0;
        SetMove(pEm, 4, 0, 7);

        pTg = &G.Player;
        if (((EM2E_FREE*)EmFree(pIv))->Target_pl)
        {
            pTg = (PLAYER_WORK*)G.pEnemy[1];
        }

        pEm->Timer1 = pIv->Cdir_y;
        if (((EM2F_FREE*)EmFree(pEm))->Att == 3)
        {
            pEm->Timer1 += ANGLE_90 + ((Rnd() & 1) << 11);
        }
        else
        {
            pEm->Timer1 += (((EM2F_FREE*)EmFree(pEm))->Att & 2) ? ANGLE_90 : -ANGLE_90;
        }

        pEm->Timer1 += Goto00_ck(pEm, pTg->Pos_x, pTg->Pos_z, 0x100);
    }

    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
}

static VOID move_atck20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register ENEMY_WORK* pIv;    // the plant body (parent enemy)
    register ULONG chr_type;     // current frame word: EM2F_SEQ_HIT window, EM2F_SEQ_EV0 reverses the sweep
    register ULONG eos;          // JointMove result, nonzero when the motion ends

    pIv = (ENEMY_WORK*)pEm->pEnemy_ptr;

    ((EM2F_FREE*)EmFree(pEm))->Set_dir = pEm->Timer1 - pIv->Cdir_y;
    eos = JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
    Em_seq_sound(pEm);
    chr_type = MoveWord(pEm);

    if (chr_type & EM2F_SEQ_HIT)
    {
        if (!((EM2F_FREE*)EmFree(pEm))->Hit_flg)
        {
            ((EM2F_FREE*)EmFree(pEm))->Hit_flg = Atck_hit_ck(pEm, 5);
        }
    }

    if (!(chr_type & EM2F_SEQ_EV0))
    {
        ((EM2F_FREE*)EmFree(pEm))->Set_dirz += (((EM2F_FREE*)EmFree(pEm))->Att & 1) ? -20 : 20;
    }
    else
    {
        ((EM2F_FREE*)EmFree(pEm))->Set_dirz += (((EM2F_FREE*)EmFree(pEm))->Att & 1) ? 20 : -20;
    }
    if (eos)
    {
        move_atck20_0(pEm);
    }
}

static VOID move_atck20_0(ENEMY_WORK* pEm)
{
    if (pEm->Routine_0 == EM_R0_MOVE)
    {
        pEm->Routine_1 = EM2F_R1_IDLE2;
        *(USHORT*)&pEm->Routine_2 = RNO_INIT;
        ((EM2F_FREE*)EmFree(pEm))->Act_type &= 0x7F;
    }
}

static VOID move_atck30(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
}

static VOID Em2f_move_neck(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register ENEMY_WORK* pIv;     // the plant body (parent enemy)
    register EM2E_FREE* pIvf;     // the plant body's free block
    register PLAYER_WORK* pTg;    // player or sub-player the neck turns toward

    pIv = (ENEMY_WORK*)pEm->pEnemy_ptr;
    pIvf = (EM2E_FREE*)EmFree(pIv);

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        pEm->Routine_2 = EM2F_NECK_LOWER;

        SetMove(pEm, (Rnd() & 1) + 5, Rnd() & 7, 7);

        pTg = (pIvf->Target_pl) ? (PLAYER_WORK*)G.pEnemy[1] : &G.Player;
        pEm->Timer0 = Direction_ck(pEm->Pos_x, pEm->Pos_z, pTg->Pos_x, pTg->Pos_z);

    case EM2F_NECK_LOWER:
        ((EM2F_FREE*)EmFree(pEm))->Set_dir = pEm->Timer0 - pIv->Cdir_y;
        ((EM2F_FREE*)EmFree(pEm))->Set_dirz -= (Rnd() & 0x1F) | 0x100;
        if (((EM2F_FREE*)EmFree(pEm))->Set_dirz < -(ANGLE_90 - 1))
        {
            pEm->Routine_2 = EM2F_NECK_HOLD;
        }

        break;

    case EM2F_NECK_HOLD:
        if (pIvf->Req_att)
        {
            pEm->Routine_2 = EM2F_NECK_RAISE;
            SetMove(pEm, 1, ((EM2F_FREE*)EmFree(pEm))->Hand_no << 3, 7);
        }
        break;

    case EM2F_NECK_RAISE:
        ((EM2F_FREE*)EmFree(pEm))->Set_dir = pEm->Timer0 - pIv->Cdir_y;
        ((EM2F_FREE*)EmFree(pEm))->Set_dirz += (Rnd() & 0x1F) | 0x100;
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
        if (((EM2F_FREE*)EmFree(pEm))->Set_dirz >= 0)
        {
            pEm->Routine_2 = EM2F_NECK_DONE;
        }

    case EM2F_NECK_DONE:
        break;
    }

    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
    On_Ivyparts(pEm, 0);
}

static VOID Em2f_move_dmg(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!pEm->Routine_2)
    {
        pEm->Routine_2 = EM2F_FLINCH_PLAY;
        SetMove(pEm, 5, Rnd() & 7, 7);
        ((EM2F_FREE*)EmFree(pEm))->Set_dir = ((EM2F_FREE*)EmFree(pEm))->Base_dir;
        ((EM2F_FREE*)EmFree(pEm))->Set_dirz = 0;
    }

    if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200))
    {
        pEm->Routine_1 = EM2F_R1_IDLE2;
        *(USHORT*)&pEm->Routine_2 = RNO_INIT;
    }
    On_Ivyparts(pEm, 0);
}

static VOID Em2f_move_color(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    ((EM2F_FREE*)EmFree(pEm))->Col_flg = 1;

    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);

    ((EM2F_FREE*)EmFree(pEm))->Act_type &= 0x7F;

    if (!((EM2F_FREE*)EmFree(pEm))->Sick_flg)
    {
        pEm->Routine_1 = EM2F_R1_IDLE2;
    }
    else
    {
        pEm->Routine_1 = EM2F_R1_GAS;
    }

    *(USHORT*)&pEm->Routine_2 = RNO_INIT;
}

static VOID Em2f_move_ivyfall(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);

    ((EM2F_FREE*)EmFree(pEm))->Set_dirz = ANGLE_90;
    On_Ivyparts(pEm, 0);
}

static VOID Em2f_move_gas(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!pEm->Routine_2)
    {
        pEm->Routine_2 = EM2F_GAS_HOLD;

        ((EM2F_FREE*)EmFree(pEm))->Sick_flg = 1;
        ((EM2F_FREE*)EmFree(pEm))->Set_dirz = ANGLE_90;
        SetMove(pEm, 0, Rnd() & 7, 0);

        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);

        if (((EM2F_FREE*)EmFree(pEm))->Act_type == 1 && !((EM2F_FREE*)EmFree(pEm))->Col_flg)
        {
            *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_DAMAGE, EM2F_DMG_OMAKE, RNO_INIT);
            ((EM2F_FREE*)EmFree(pEm))->No_atck = 0;
            pEm->Timer2 = 1;
        }
    }

    On_Ivyparts(pEm, 0);
}

static VOID Em2f_move_hole(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!pEm->Routine_2)
    {
        Em2f_move_hole00(pEm, Kan, Seq);
    }
    else
    {
        Em2f_move_hole10(pEm, Kan, Seq);
    }

    ((EM2F_FREE*)EmFree(pEm))->Rno2_stk = pEm->Routine_2;
    ((EM2F_FREE*)EmFree(pEm))->Rno3_stk = pEm->Routine_3;

    if (pEm->Sce_free0 == 1 || G.Room_enemy_flg & ROOM_EF_04)
    {
        pEm->Life = -1;
        *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_DIE, ITEM_10, RNO_INIT);
    }
}

static VOID Em2f_move_hole00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!pEm->Routine_3)
    {
        pEm->Routine_3 = EM2F_HOLE_PLAY;
        SetMove(pEm, (Rnd() & 1) + 1, Rnd() & 0xF, 7);
    }

    if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200))
    {
        SetMove(pEm, (Rnd() & 1) + 1, 0, 7);
    }

    if (pEm->Type != (EM_TYPE_LOW_PRIO_FLG | TYPE_2F_HOLE_DEAD) && !((EM2F_FREE*)EmFree(pEm))->No_atck && pEm->L_pl < 2000)
    {
        *(USHORT*)&pEm->Routine_2 = SetActorSubState(EM2F_HOLE_ATTACK, RNO_INIT);
    }
}

static VOID Em2f_move_hole10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!pEm->Routine_3)
    {
        pEm->Routine_3 = EM2F_HOLE_PLAY;
        SetMove(pEm, 4, 0, 7);
        pEm->Cdir_y = ANGLE_90;
        ((EM2F_FREE*)EmFree(pEm))->Hit_flg = 0;
    }

    if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200))
    {
        *(USHORT*)&pEm->Routine_2 = RNO_INIT;
        ((EM2F_FREE*)EmFree(pEm))->No_atck = (Rnd() & 0xF) + 30;
        pEm->Cdir_y = ANGLE_180;
    }
    Em_seq_sound(pEm);

    if (MoveFlag(pEm, EM2F_SEQ_HIT))
    {
        if (!((EM2F_FREE*)EmFree(pEm))->Hit_flg)
        {
            ((EM2F_FREE*)EmFree(pEm))->Hit_flg = Atck_hit_ck(pEm, 1);
        }
    }
}

static VOID Em2f_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Em2f_dmg_tbl[pEm->Routine_1](pEm, Kan, Seq);
}

static VOID Em2f_dmg_down(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register ENEMY_WORK* pIv;    // the plant body (parent enemy)
    USHORT pPp;                  // unused; the store in case 2 is kept for code generation

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        pEm->Routine_2 = EM2F_DOWN_SWING;
        pEm->Timer0 = (Rnd() & 1) ? 24 : -24;
        ((EM2F_FREE*)EmFree(pEm))->Set_dir = ((EM2F_FREE*)EmFree(pEm))->Base_dir;
        SetMove(pEm, 1, ((EM2F_FREE*)EmFree(pEm))->Hand_no << 3, 15);

    case EM2F_DOWN_SWING:
        ((EM2F_FREE*)EmFree(pEm))->Set_dir += 24;
        ((EM2F_FREE*)EmFree(pEm))->Set_dirz += pEm->Timer0;
        if (abs(((EM2F_FREE*)EmFree(pEm))->Set_dirz) >= ANGLE_90)
        {
            pEm->Routine_2 = EM2F_DOWN_DROP;
            pEm->Timer0 = (pEm->Timer0 > 0) ? 8 : -8;
        }

        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
        break;

    case EM2F_DOWN_DROP:
        ((EM2F_FREE*)EmFree(pEm))->Set_dir -= 8;
        ((EM2F_FREE*)EmFree(pEm))->Set_dirz -= pEm->Timer0;
        pPp = (ULONG)pEm->pSin_parts_ptr;
        pIv = (ENEMY_WORK*)pEm->pEnemy_ptr;
        if (pEm->pSin_parts_ptr[2].Workm.t[1] >= pIv->Ground)
        {
            pEm->Routine_2 = EM2F_DOWN_LAND;
            pEm->Timer0 = (Rnd() & 7) + 15;
        }
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
        break;

    case EM2F_DOWN_LAND:
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100))
        {
            pEm->Routine_2 = EM2F_DOWN_SETTLE;
            SetMove(pEm, 3, ((EM2F_FREE*)EmFree(pEm))->Hand_no, 15);
        }
        break;

    case EM2F_DOWN_SETTLE:
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100))
        {
            if (((EM2F_FREE*)EmFree(pEm))->Act_type == 1 && !((EM2F_FREE*)EmFree(pEm))->Col_flg)
            {
                pEm->Routine_1 = EM2F_DMG_OMAKE;
                *(USHORT*)&pEm->Routine_2 = RNO_INIT;
                ((EM2F_FREE*)EmFree(pEm))->No_atck = 0;
                ((EM2F_FREE*)EmFree(pEm))->Em_keep = 2;
                break;
            }
            pEm->Routine_2 = EM2F_DOWN_DONE;
        }
        break;

    case EM2F_DOWN_DONE:
        break;
    }

    On_Ivyparts(pEm, 0);
}

static VOID Em2f_dmg_fall(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        pEm->Routine_2 = EM2F_FALL_DROP;
        ((EM2F_FREE*)EmFree(pEm))->Set_dir = ((EM2F_FREE*)EmFree(pEm))->Base_dir + ANGLE_90;
        ((EM2F_FREE*)EmFree(pEm))->Set_dirz = (Rnd() & 1) ? ANGLE_90 : -ANGLE_90;
        pEm->Spd_y = 40;
        SetMove(pEm, 5, Rnd() & 7, 7);
        Set_blood(pEm, 0, 1);

    case EM2F_FALL_DROP:
        pEm->Pos_y += pEm->Spd_y;
        pEm->Spd_y += 40;
        if (pEm->Pos_y >= pEm->Ground)
        {
            pEm->Routine_2 = EM2F_FALL_LANDED;
            pEm->Pos_y = pEm->Ground;
            SetMove(pEm, 2, Rnd() & 0x1F, 7);
        }
        break;
    }

    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
}

static VOID Em2f_dmg_omake(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register EM2E_FREE* pIvf;    // the plant body's free block

    pIvf = PARENT_FREE(pEm);

    if (pEm->Routine_2 < EM2F_OMAKE_STOP)
    {
        dmg_omake_tbl[pEm->Routine_2](pEm, Kan, Seq);
    }

    if (((EM2F_FREE*)EmFree(pEm))->Sick_flg)
    {
        if (pIvf->Hand_req == 7)
        {
            Em2f_move_color(pEm, Kan, Seq);
            pEm->Routine_0 = EM_R0_MOVE;

            return;
        }

        if (pIvf->Hand_req == 0x45)
        {
            Em2f_move_color(pEm, Kan, Seq);
            pEm->Routine_1 = EM2F_DMG_H2SO4;
            *(USHORT*)&pEm->Routine_2 = RNO_INIT;
        }
    }

    On_Ivyparts(pEm, 0);
}

static VOID Em2f_dmg_omake00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register EM2E_FREE* pIvf;    // the plant body's free block

    pIvf = PARENT_FREE(pEm);

    switch (pEm->Routine_3)
    {
    case RNO_INIT:
        pEm->Routine_3 = EM2F_WAIT_PAUSE;
        pEm->Timer0 = (Rnd() & 0x1F) + 30;

    case EM2F_WAIT_PAUSE:
        if (!--pEm->Timer0)
        {
            pEm->Routine_3 = EM2F_WAIT_PLAY;
            SetMove(pEm, 3, 60, 7);
        }
        break;

    case EM2F_WAIT_PLAY:
        if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200))
        {
            pEm->Routine_3 = RNO_INIT;
        }
        break;
    }

    if ((pIvf->Target_pl ? SplDist(pEm) < 1000 : pEm->L_pl < 1000) && !((EM2F_FREE*)EmFree(pEm))->No_atck)
    {
        *(USHORT*)&pEm->Routine_2 = SetActorSubState(EM2F_OMAKE_ATTACK, RNO_INIT);
    }
}

static VOID Em2f_dmg_omake10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register ULONG chr_type;    // current frame word: EM2F_SEQ_HIT window, EM2F_SEQ_EV0 swing end
    SHORT Dir;                  // signed difference from Set_dirz to the 0x800 swing target

    switch (pEm->Routine_3)
    {
    case RNO_INIT:
        pEm->Routine_3 = EM2F_SWING_OUT;
        SetMove(pEm, 4, 0, 7);
        pEm->Timer0 = ((EM2F_FREE*)EmFree(pEm))->Set_dir;
        pEm->Timer1 = ((EM2F_FREE*)EmFree(pEm))->Set_dirz;
        pEm->Timer2 = 0;
        pEm->Timer3 = 0;
        ((EM2F_FREE*)EmFree(pEm))->Set_dirz &= ANGLE_MASK;
        ((EM2F_FREE*)EmFree(pEm))->Hit_flg = 0;

    case EM2F_SWING_OUT:
        Dir = ANGLE_180 - ((EM2F_FREE*)EmFree(pEm))->Set_dirz;
        if (abs(Dir) > 0x100)
        {
            ((EM2F_FREE*)EmFree(pEm))->Set_dirz += (Dir > 0) ? 0x100 : -0x100;
            pEm->Timer2++;
        }
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
        Em_seq_sound(pEm);

        chr_type = MoveWord(pEm);
        if (chr_type & EM2F_SEQ_HIT)
        {
            if (!((EM2F_FREE*)EmFree(pEm))->Hit_flg)
            {
                ((EM2F_FREE*)EmFree(pEm))->Hit_flg = Atck_hit_ck(pEm, 5);
            }
        }

        if (chr_type & EM2F_SEQ_EV0)
        {
            pEm->Routine_3 = EM2F_SWING_BACK;
        }

        break;

    case EM2F_SWING_BACK:
        if (!pEm->Timer3)
        {
            if (JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200))
            {
                pEm->Timer3 = 1;
            }
        }

        if (*(SCHAR*)&pEm->Timer2)
        {
            ((EM2F_FREE*)EmFree(pEm))->Set_dirz += (pEm->Timer1 > 0) ? -0x100 : 0x100;
            pEm->Timer2--;
            break;
        }
        pEm->Routine_3 = EM2F_SWING_END;
        ((EM2F_FREE*)EmFree(pEm))->Set_dirz = pEm->Timer1;
        SetMove(pEm, 3, 60, 7);

        break;

    case EM2F_SWING_END:
        JointMove(pEm, Kan, Seq, JOINT_FWD, 0x200);
        if (!pEm->Hokan_flg)
        {
            ((EM2F_FREE*)EmFree(pEm))->Em_keep = ((EM2F_FREE*)EmFree(pEm))->Hit_flg ? 0 : ((EM2F_FREE*)EmFree(pEm))->Em_keep - 1;
            if (((EM2F_FREE*)EmFree(pEm))->Em_keep)
            {
                *(USHORT*)&pEm->Routine_2 = RNO_INIT;
                ((EM2F_FREE*)EmFree(pEm))->No_atck = 60;
            }
            else
            {
                *(USHORT*)&pEm->Routine_2 = SetActorSubState(EM2F_OMAKE_STOP, RNO_INIT);
            }
        }
        break;
    }
}

static VOID Em2f_dmg_oki(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register EM2F_FREE* pFp;

    pFp = (EM2F_FREE*)EmFree(pEm);

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        pEm->Routine_2 = EM2F_OKI_LOWER;
        pFp->Set_dirz = ANGLE_90;
        SetMove(pEm, 0, pFp->Hand_no << 3, 15);

    case EM2F_OKI_LOWER:
        pFp->Set_dirz -= 32;
        if (pFp->Set_dirz < 0)
        {
            pFp->Set_dirz = 0;
            *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_MOVE, EM2F_R1_IDLE0, RNO_INIT);
        }
        break;
    }

    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
    On_Ivyparts(pEm, 0);
}

static VOID Em2f_dmg_H2SO4(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;
    register ULONG i;

    switch (pEm->Routine_2)
    {
    case RNO_INIT:
        pEm->Routine_2 = EM2F_ACID_SHRINK;
        pEm->Be_flg |= EM_BE_JOINT_EXTRA;
        pEm->Size = ONE;
        for (i = 0; i < 3; i++)
        {
            pP_ptr = &pEm->pSin_parts_ptr[i];
            pP_ptr->Poly_rgb = 0x3F2F5F;
        }
        Set_blood(pEm, 0, 2);
        if (!((EM2F_FREE*)EmFree(pEm))->Sick_flg)
        {
            SetMove(pEm, 5, Rnd() & 7, 7);
        }

    case EM2F_ACID_SHRINK:
        pEm->Size -= 32;
        if (pEm->Size < 0xA00)
        {
            pEm->Routine_2 = EM2F_ACID_DONE;
            pEm->Size = 0xA00;

            for (i = 0; i < 3; i++)
            {
                pP_ptr = &pEm->pSin_parts_ptr[i];
                pP_ptr->Be_flg |= PARTS_BE_RYU;
                PartsRyu(pP_ptr)->Gt3_y = 0;
                PartsRyu(pP_ptr)->Gt4_y = 0;
                PartsRyu(pP_ptr)->R_timer = 30;
                PartsRyu(pP_ptr)->Gt3_gy = 20;
                PartsRyu(pP_ptr)->Gt4_gy = 20;
            }
        }
        if (!((EM2F_FREE*)EmFree(pEm))->Sick_flg)
        {
            JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);
        }
        break;

    case EM2F_ACID_DONE:
        break;
    }

    On_Ivyparts(pEm, 0);
}

static VOID Em2f_dmg_cut(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;
    register ULONG i;

    if (!pEm->Routine_2)
    {
        pEm->Routine_2 = EM2F_CUT_DONE;
        ((EM2F_FREE_R*)EmFree(pEm))->Cut_flg = 1;
        for (i = 0; i < 3; i++)
        {
            pP_ptr = &pEm->pSin_parts_ptr[i];
            pP_ptr->Be_flg |= PARTS_BE_BIT1 | PARTS_BE_BOMB | PARTS_BE_KEEP_WORKM;
            pP_ptr->Be_flg &= ~PARTS_BE_CUT_CK;
            PartsBomb(pP_ptr)->V0_x = pEm->Cdir_y;
            PartsBomb(pP_ptr)->V0_z = 100;
            PartsBomb(pP_ptr)->V0_y = -200;
            PartsBomb(pP_ptr)->G = 5;
            PartsBomb(pP_ptr)->Cnt0 = 0;
            PartsBomb(pP_ptr)->Gxz = -30;
            pP_ptr->Poly_rgb = 0x104010;
            Set_blood(pEm, i, 0);
        }
    }
}

static VOID Em2f_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (((EM2F_FREE*)EmFree(pEm))->Set60A)
    {
        em2f_die_tbl[pEm->Routine_1 - 1](pEm, Kan, Seq);
    }
}

static VOID Em2f_Die_nml(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (Em2f_die_nml_cnt < 4)
    {
        Em2f_die_nml_cnt++;
    }
    else
    {
        Flg_on(G.SaveData.Room_flg, ROOM_FLG_20);
    }
    pEm->Life = 1;
    *(LONG*)&pEm->Routine_0 = (((EM2F_FREE*)EmFree(pEm))->Rno3_stk << 24) + ((((EM2F_FREE*)EmFree(pEm))->Rno2_stk << 16) + SetActorSubState(EM_R0_MOVE, EM2F_R1_HOLE));
    Em2f_move_hole(pEm, Kan, Seq);
}

static VOID Em2f_Die_fire(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register ULONG i;

    if (!pEm->Routine_2)
    {
        pEm->Routine_2 = EM2F_FIRE_BURN;
        pEm->Be_flg |= EM_BE_JOINT_EXTRA;
        pEm->Size = ONE;
        SetMove(pEm, (Rnd() & 1) + 5, Rnd() & 7, 7);
        pEm->Timer0 = 1;
        pEm->Cdir_y = ANGLE_180;
        Em_dead_flg_on(pEm);
        if (!(G.Room_enemy_flg & ROOM_EF_04)) // sound only once
        {
            Snd_se_enem(8, pEm);
        }
        G.Room_enemy_flg |= ROOM_EF_04;
    }

    JointMove(pEm, Kan, Seq, JOINT_FWD, 0x100);

    if (!--pEm->Timer0)
    {
        pEm->Be_flg &= ~EM_BE_JOINT_EXTRA;
        for (i = 0; i < 3; i++)
        {
            Set_blood(pEm, i, (pEm->Size > 0x800) ? 4 : 5);
        }

        pEm->Timer0 = 12;
        pEm->Be_flg |= EM_BE_JOINT_EXTRA;
    }

    Pcolor_dec(pEm);

    pEm->Size -= 32;
    if (pEm->Size < 0)
    {
        pEm->Size = 0;
        *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_DEAD, RNO_INIT, RNO_INIT);
        pEm->Type |= EM_TYPE_SCE_FLG;
    }
}

static VOID Em2f_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
}

static VOID Em2f_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    pEm->Type |= EM_TYPE_SCE_FLG | TYPE_2F_BIT10;
}

static PARTS_W* Get_parts_pos(ENEMY_WORK* pTg, SVECTOR* pSv, ULONG no)
{
    register PARTS_W* pP_ptr;

    pP_ptr = &pTg->pSin_parts_ptr[no];

    pSv->vx = pP_ptr->Workm.t[0];
    pSv->vy = pP_ptr->Workm.t[1];
    pSv->vz = pP_ptr->Workm.t[2];

    return pP_ptr;
}

static VOID On_Ivyparts(ENEMY_WORK* pEm, ULONG mode)
{
    register PARTS_W* pP_ptr;    // plant body part this hand follows
    register ENEMY_WORK* pTg;    // the plant body (parent enemy)
    SVECTOR sv;                  // body part position, then its rotation, then the unused rotated offset
    SVECTOR sv2;                 // Set_fx/fy/fz offset before rotation
    MATRIX M;                    // body part rotation matrix

    pTg = (ENEMY_WORK*)pEm->pEnemy_ptr;

    pP_ptr = Get_parts_pos(pTg, &sv, (UCHAR)pEm->Type - TYPE_2F_PART_OFS);
    pEm->Pos_x = sv.vx;
    pEm->Pos_y = sv.vy;
    pEm->Pos_z = sv.vz;

    sv.vx = pTg->Cdir_x + pP_ptr->Cdir_x;
    sv.vy = pTg->Cdir_y + pP_ptr->Cdir_y;
    sv.vz = pTg->Cdir_z + pP_ptr->Cdir_z;
    RotMatrix(&sv, &M);

    sv2.vx = ((EM2F_FREE*)EmFree(pEm))->Set_fx;
    sv2.vy = ((EM2F_FREE*)EmFree(pEm))->Set_fy;
    sv2.vz = ((EM2F_FREE*)EmFree(pEm))->Set_fz;
    ApplyMatrixSV(&M, &sv2, &sv);

    pEm->Cdir_x = pTg->Cdir_x;
    pEm->Cdir_y = pTg->Cdir_y + ((EM2F_FREE*)EmFree(pEm))->Set_dir;
    pEm->Cdir_z = pTg->Cdir_z + ((EM2F_FREE*)EmFree(pEm))->Set_dirz;
    if (mode)
    {
        pEm->Cdir_x += pP_ptr->Cdir_x;
        pEm->Cdir_y += pP_ptr->Cdir_y;
        pEm->Cdir_z += pP_ptr->Cdir_z;
    }
}

static LONG hit_ck_main(ENEMY_WORK* pEm, LONG pl, SHORT dmg)
{
    register PARTS_W* pPt;
    register PLAYER_WORK* pTg;    // player (pl = 0) or sub-player being tested
    register LONG ck;             // life-down result selecting the damage or death response
    register LONG i;

    pTg = pl ? (PLAYER_WORK*)G.pEnemy[1] : &G.Player;

    for (i = 1; i < 3; i++)
    {
        pPt = &pEm->pSin_parts_ptr[i];
        if (pTg->Life >= 0)
        {
            if (L_pos_ckXZ(&pTg->Pos_x, pPt->Workm.t, 700))
            {
                if (pEm->nFloor == pTg->nFloor)
                {
                    if (pTg->Damage_cnt & DAMAGE_CNT_HOLD)
                    {
                        return -1;
                    }

                    if (!pl)
                    {
                        ck = Pl_life_down(dmg, 1);
                    }
                    else
                    {
                        ck = Spl_life_down(pEm, dmg, 1);
                    }

                    switch (ck)
                    {
                    case 1:
                        G.Room_enemy_flg |= ROOM_EF_05;

                    case 0:
                        Em2f_Pl_to_dmg(pTg, Cdir_ck(pEm, pTg));
                        break;

                    case 2:
                        Em2f_Pl_to_die(pTg);
                        break;
                    }
                    Snd_se_enem(0, pEm);
                    return 1;
                }
            }
        }
    }

    return 0;
}

static LONG Atck_hit_ck(ENEMY_WORK* pEm, SHORT dmg)
{
    register LONG rep;    // first nonzero hit result

    if (rep = hit_ck_main(pEm, 0, dmg))
    {
        return rep;
    }

    if (StatFlag(STAT_SUB_PLAYER))
    {
        if (rep = hit_ck_main(pEm, 1, dmg))
        {
            return rep;
        }
    }

    return 0;
}

static VOID Em2f_Pl_to_dmg(PLAYER_WORK* pPl, UCHAR dir)
{
    pPl->Routine_0 = PL_R0_DAMAGE;
    pPl->Routine_1 = dir;
    pPl->Routine_2 = RNO_INIT;
    pPl->Routine_3 = RNO_INIT;

    pPl->Damage_cnt |= DAMAGE_CNT_HOLD;
    Pad_vib_set0(3, 0);
    Pad_vib_set1(4, 200, 3);
}

static VOID Em2f_Pl_to_die(PLAYER_WORK* pPl)
{
    pPl->Routine_0 = PL_R0_DIE;
    pPl->Routine_1 = PL_R1_DIE;
    pPl->Routine_2 = RNO_INIT;
    pPl->Routine_3 = RNO_INIT;
}

static VOID Set_req(ENEMY_WORK* pEm, UCHAR req)
{
    if (!(req & 0x40))
    {
        pEm->Routine_1 = req;
        *(USHORT*)&pEm->Routine_2 = RNO_INIT;
    }
    else
    {
        *(LONG*)&pEm->Routine_0 = SetActorState(EM_R0_DAMAGE, req & 0xF, RNO_INIT);
    }
}

static VOID Pcolor_dec(ENEMY_WORK* pEm)
{
    register ULONG p0;    // Poly_rgb bits 0-7, stepped toward 0
    register ULONG p1;    // bits 8-15, likewise
    register ULONG p2;    // bits 16-23, likewise
    register ULONG i;
    register PARTS_W* pP_ptr;

    for (i = 0; i < 3; i++)
    {
        pP_ptr = &pEm->pSin_parts_ptr[i];
        p0 = pP_ptr->Poly_rgb & 0xFF;
        if (p0 & 0xFF)
        {
            p0--;
        }
        p1 = pP_ptr->Poly_rgb & 0xFF00;

        if (p1 & 0xFF00)
        {
            p1 -= 0x100;
        }
        p2 = pP_ptr->Poly_rgb & 0xFF0000;

        if (p2 & 0xFF0000)
        {
            p2 -= 0x10000;
        }

        pP_ptr->Poly_rgb = p2 | p1 | p0;
    }
}

static VOID Set_blood(ENEMY_WORK* pEm, UCHAR parts, UCHAR type)
{
    register PARTS_W* pP_ptr;
    SVECTOR Sv;                     // zero offset
    register LONG dir;              // this part's Cdir_y
    register BLOOD_DIR_TBL* tbl;

    tbl = &blood_id_tbl[type];

    dir = pEm->Cdir_y;

    pP_ptr = &pEm->pSin_parts_ptr[parts];

    Sv.vx = 0;
    Sv.vy = 0;
    Sv.vz = 0;
    EspCallT(tbl->Id, tbl->Type, tbl->Zoom, dir, &pP_ptr->Workm, &Sv);
}

static ULONG Iv_Jh_init(ENEMY_WORK* pEm, ULONG Mem_top)
{
    Mem_top = Jh_set(pEm, pEm->pSin_parts_ptr, Iv_jh0_head, Mem_top);
    return Jh_set(pEm, pEm->pSin_parts_ptr, Iv_jh1_head, Mem_top);
}

static VOID Iv_Jh_move(ENEMY_WORK* pEm)
{
    register PARTS_W* pP_ptr;

    if (((EM2F_FREE_R*)EmFree(pEm))->Cut_flg)
    {
        return;
    }
    pP_ptr = pEm->pSin_parts_ptr;

    MulJh(pEm, pP_ptr, Iv_jh0_head);
    MulJh(pEm, pP_ptr, Iv_jh1_head);

    Aida_Jh_sort(pEm);
}

