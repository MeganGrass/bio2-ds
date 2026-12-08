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
// declarations the matching build needs from the headers below (see the *_TU_* blocks in them)
#define EM_SUB_TU_DIRECTION_CK_SHORT_ARGS
#include "EM2F.H"
#include "EM_SUB.H"
#include "ESP.H"
#include "JOINT.H"
#include "MAIN.H"
#include "OBA.H"
#include "PAD.H"
#include "SND.H"
#include "SPL_AUTO.H"
#include "SUB.H"
#include "DEF\FLAG.H"
#include "DEF\ITEM.H"
#include "DEF\SCENARIO.H"

// pEm->pEnemy_ptr points at the EM2E plant body that owns this ivy part;
// its Free[] area holds an EM2E_FREE.
#define PARENT_FREE(p) ((EM2E_FREE*)ENEMY_FREE((ENEMY_WORK*)(p)->pEnemy_ptr))

// none of the life values below, up to Em2b_life_easy_flg40, is read by this overlay's code
static USHORT Em23_life = 0x12C;
static USHORT Em23_life_easy = 0x12C;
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
static USHORT Em2b_life = 0xFA;
static USHORT Em2b_life_easy = 0xC8;
static USHORT Em23_life_flg40 = 0xF0;
static USHORT Em23_life_easy_flg40 = 0xF0;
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
static USHORT Em2b_life_flg40 = 0xFA;
static USHORT Em2b_life_easy_flg40 = 0xC8;
// Em2f_Die_nml call count: cleared by the Type 0 part's Em2f_Init and counted up to 4;
// every later call sets Room_flg bit 0x14
static ULONG Em2f_die_nml_cnt = 0;
static CODE_PTR Em2f_routine_0[8] =
{
    &Em2f_Init,       // 0 //
    &Em2f_Move,       // 1 //
    &Em2f_Damage,     // 2 //
    &Em2f_Die,        // 3 //
    &Em2f_Scenario,   // 4 //
    0,                // 5 //
    0,                // 6 //
    &Em2f_Dead        // 7 //
};
static CODE_PTR Mv_move_tbl[10] =
{
    &Em2f_move_taiki,     // 0 //
    &Em2f_move_taiki,     // 1 //
    &Em2f_move_taiki,     // 2 //
    &Em2f_move_atck,      // 3 //
    &Em2f_move_neck,      // 4 //
    &Em2f_move_dmg,       // 5 //
    &Em2f_move_color,     // 6 //
    &Em2f_move_ivyfall,   // 7 //
    &Em2f_move_gas,       // 8 //
    &Em2f_move_hole       // 9 //
};
static CODE_PTR move_atck_tbl[3] =
{
    &move_atck00,   // 0 //
    &move_atck10,   // 1 //
    &move_atck20    // 2 //
};
// not referenced in this overlay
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
static CODE_PTR Em2f_dmg_tbl[6] =
{
    &Em2f_dmg_down,     // 0 //
    &Em2f_dmg_fall,     // 1 //
    &Em2f_dmg_omake,    // 2 //
    &Em2f_dmg_oki,      // 3 //
    &Em2f_dmg_H2SO4,    // 4 //
    &Em2f_dmg_cut      // 5 //
};
static CODE_PTR dmg_omake_tbl[2] =
{
    &Em2f_dmg_omake00,   // 0 //
    &Em2f_dmg_omake10    // 1 //
};
// indexed by Routine_1 - 1; entries 9 and 15 (Routine_1 10 and 16) are the fire death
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
static BLOOD_DIR_TBL blood_id_tbl[6] =
{
    { 0, ESP_TYPE(1, 2), 0, 0x1000 }, // 0 //
    { 0, ESP_TYPE(1, 2), 0, 0x800  }, // 1 //
    { 4, ESP_TYPE(7, 1), 8, 0xC00  }, // 2 //
    { 6, ESP_TYPE(0, 0), 0, 0x1000 }, // 3 //
    { 5, ESP_TYPE(6, 0), 0, 0x1000 }, // 4 //
    { 5, ESP_TYPE(6, 0), 0, 0x800  }  // 5 //
};
static JH_TBL Iv_jh0_tbl[10] =
{
    { 0, 0x1000 },      // 0 //
    { 1, 0x1000 },      // 1 //
    { 3, 0x1000 },      // 2 //
    { 5, 0x1000 },      // 3 //
    { 2, 0x834 },       // 4 //
    { 4, 0x834 },       // 5 //
    { 6, 0x834 },       // 6 //
    { 0x12, 0x2BC },    // 7 //
    { 0xE, 0x2BC },     // 8 //
    { 0xA, 0x2BC }      // 9 //
};
static JH_HEAD Iv_jh0_head[1] =
{
    { 0, 1, 0xA, 0, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0, { 0, -0x373, 0, 0 }, Iv_jh0_tbl }   // 0 //
};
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
static JH_HEAD Iv_jh1_head[1] =
{
    { 1, 2, 0xD, 0, 0, 0, 0, { 0, -0x373, 0, 0 }, 0, 0, 0, 0, { 0, -0x6E6, 0, 0 }, Iv_jh1_tbl }   // 0 //
};

VOID EM_MAIN(ENEMY_WORK* pEm)
{
    USHORT pPm;    // never read; the store of pEnemy_ptr is kept for code generation

    if (!(G.Stop_flg & STOP_ENEMY_MOVE))
    {
        if (pEm->Damage_cnt & 0x7F)
        {
            pEm->Damage_cnt--;
        }

        if (((EM2F_FREE*)ENEMY_FREE(pEm))->No_atck)
        {
            ((EM2F_FREE*)ENEMY_FREE(pEm))->No_atck--;
        }

        Em2f_routine_0[pEm->Routine_0](pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr);

        if (!((EM2F_FREE*)ENEMY_FREE(pEm))->Set60A)
        {
            pPm = (ULONG)pEm->pEnemy_ptr;
            if (((EM2F_FREE*)ENEMY_FREE(pEm))->Col_flg)
            {
                if (PARENT_FREE(pEm)->Die_cnt)
                {
                    Pcolor_dec(pEm);
                }
            }
        }

        Oba_ck_em(pEm);
        Sca_ck_em(pEm, 0x400);
    }
}

static VOID Em2f_after(ENEMY_WORK* pEm)
{
    Iv_Jh_move(pEm);
}

static VOID Em2f_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;    // ivy part being initialised
    register ULONG i;    // loop index

    *(LONG*)&pEm->Routine_0 = 1;

    pEm->Be_flg |= (EM_BE_DYING | SC_AT | EM_BE_OBJ_INTERACT | KAGE_MASK);

    pEm->Life = -1;
    pEm->Neck_flg = 1;
    pEm->Neck_no = 0;

    pEm->Damage_flg = 0;
    pEm->Sce_flg = 0;
    pEm->Down_cnt = 0;

    ((EM2F_FREE*)ENEMY_FREE(pEm))->No_atck = 0;
    ((EM2F_FREE*)ENEMY_FREE(pEm))->Set_dirz = 0;
    ((EM2F_FREE*)ENEMY_FREE(pEm))->On_flg = 0;
    ((EM2F_FREE*)ENEMY_FREE(pEm))->Hit_flg = 0;
    ((EM2F_FREE*)ENEMY_FREE(pEm))->Col_flg = 0;
    ((EM2F_FREE*)ENEMY_FREE(pEm))->Sick_flg = 0;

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

    SET_MOVE(pEm, 0, Rnd() & 0xF, 7);

    pEm->Type |= 0x2000;

    if (!(pEm->Type & 0xFF))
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
        pP_ptr->Be_flg |= 0x4000;
        pEm->pTafter_func = Em2f_after;

        ((EM2F_FREE*)ENEMY_FREE(pEm))->Set60A = 0;
        ((EM2F_FREE_R*)ENEMY_FREE(pEm))->Cut_flg = 0;

        if ((UCHAR)pEm->Type < 0x20)
        {
            pEm->Type |= EM_TYPE_SCE_FLG;
            // random rest heading, 0..510
            ((EM2F_FREE*)ENEMY_FREE(pEm))->Base_dir = pEm->Cdir_y = (Rnd() & 0xFF) << 1;
            On_Ivyparts(pEm, 0);
        }
        else
        {
            pEm->Cdir_x = 0x400;
            pEm->Routine_1 = 9;
            ((EM2F_FREE*)ENEMY_FREE(pEm))->Set60A = 1;
            pEm->Be_flg |= (EM_BE_NO_STUCK_EFFECT | EM_BE_HIT_PART1 | EM_BE_HIT_PART2);
            Kage_work_set(&pEm->pKage_work, 0, 0x320190, 0, pP_ptr->Workm.t);
            if (pEm->Type == 0x2021)
            {
                pEm->Life = -1;
            }
            else
            {
                pEm->Life = 1;
                pEm->Cdir_y = 0x800;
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
    USHORT pPm;    // never read; the store of pEnemy_ptr is kept for code generation

    Mv_move_tbl[pEm->Routine_1](pEm, Kan, Seq);

    if (!((EM2F_FREE*)ENEMY_FREE(pEm))->Set60A)
    {
        pPm = (ULONG)pEm->pEnemy_ptr;
        if (PARENT_FREE(pEm)->Hand_req)
        {
            req = (PARENT_FREE(pEm)->Hand_req & 0x7F) - 1;
            if (pEm->Routine_1 != req)
            {
                if (PARENT_FREE(pEm)->Hand_req & 0x80)
                {
                    if (PARENT_FREE(pEm)->Req_att == ((EM2F_FREE*)ENEMY_FREE(pEm))->Hand_no)
                    {
                        Set_req(pEm, req);
                    }
                }
                else
                {
                    if (((EM2F_FREE*)ENEMY_FREE(pEm))->Att & PARENT_FREE(pEm)->Req_att)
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
        pEm->Routine_2 = 1;
        ((EM2F_FREE*)ENEMY_FREE(pEm))->Set_dir = ((EM2F_FREE*)ENEMY_FREE(pEm))->Base_dir;
        ((EM2F_FREE*)ENEMY_FREE(pEm))->Set_dirz = 0;
        SET_MOVE(pEm, pEm->Routine_1, ((EM2F_FREE*)ENEMY_FREE(pEm))->Hand_no << (pEm->Routine_1 + 2), 7);
    }

    Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x200));
    On_Ivyparts(pEm, 0);
}

static VOID Em2f_move_atck(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register ENEMY_WORK* pIv;    // the plant body (parent enemy)
    register PLAYER_WORK* pTg;    // player or sub-player the plant body is targeting

    move_atck_tbl[pEm->Routine_2](pEm, Kan, Seq);

    pIv = (ENEMY_WORK*)pEm->pEnemy_ptr;

    pTg = (((EM2E_FREE*)ENEMY_FREE(pIv))->Target_pl) ? (PLAYER_WORK*)G.pEnemy[1] : &G.Player;

    if (pTg->Damage_cnt & 0x80)
    {
        ((EM2F_FREE*)ENEMY_FREE(pEm))->Hit_flg = 1;
    }

    On_Ivyparts(pEm, 0);
}

static VOID move_atck00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    pEm->Routine_2++;

    pEm->Timer0 = ((EM2F_FREE*)ENEMY_FREE(pEm))->Hand_no * 2 + ((Rnd() & 3) + 1);

    Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x200));
}

static VOID move_atck10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register ENEMY_WORK* pIv;    // the plant body (parent enemy)
    register PLAYER_WORK* pTg;    // player or sub-player to lash toward

    if (!--pEm->Timer0)
    {
        pEm->Routine_2++;

        pIv = (ENEMY_WORK*)pEm->pEnemy_ptr;

        ((EM2F_FREE*)ENEMY_FREE(pEm))->Hit_flg = 0;
        SET_MOVE(pEm, 4, 0, 7);

        pTg = &G.Player;
        if (((EM2E_FREE*)ENEMY_FREE(pIv))->Target_pl)
        {
            pTg = (PLAYER_WORK*)G.pEnemy[1];
        }

        pEm->Timer1 = pIv->Cdir_y;
        if (((EM2F_FREE*)ENEMY_FREE(pEm))->Att == 3)
        {
            pEm->Timer1 += 0x400 + ((Rnd() & 1) << 11);
        }
        else
        {
            pEm->Timer1 += (((EM2F_FREE*)ENEMY_FREE(pEm))->Att & 2) ? 0x400 : -0x400;
        }

        pEm->Timer1 += Goto00_ck(pEm, pTg->Pos_x, pTg->Pos_z, 0x100);
    }

    Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x200));
}

static VOID move_atck20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register ENEMY_WORK* pIv;    // the plant body (parent enemy)
    register ULONG chr_type;    // current sequence word (0x20000 = hit window, 0x10000 = swing direction)
    register ULONG eos;    // Joint_move end-of-sequence result

    pIv = (ENEMY_WORK*)pEm->pEnemy_ptr;

    ((EM2F_FREE*)ENEMY_FREE(pEm))->Set_dir = pEm->Timer1 - pIv->Cdir_y;
    eos = Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x200));
    Em_seq_sound(pEm);
    chr_type = *pEm->pNow_seq;

    if (chr_type & 0x20000)
    {
        if (!((EM2F_FREE*)ENEMY_FREE(pEm))->Hit_flg)
        {
            ((EM2F_FREE*)ENEMY_FREE(pEm))->Hit_flg = Atck_hit_ck(pEm, 5);
        }
    }

    if (!(chr_type & 0x10000))
    {
        ((EM2F_FREE*)ENEMY_FREE(pEm))->Set_dirz += (((EM2F_FREE*)ENEMY_FREE(pEm))->Att & 1) ? -20 : 20;
    }
    else
    {
        ((EM2F_FREE*)ENEMY_FREE(pEm))->Set_dirz += (((EM2F_FREE*)ENEMY_FREE(pEm))->Att & 1) ? 20 : -20;
    }
    if (eos)
    {
        move_atck20_0(pEm);
    }
}

static VOID move_atck20_0(ENEMY_WORK* pEm)
{
    if (pEm->Routine_0 == 1)
    {
        pEm->Routine_1 = 2;
        *(USHORT*)&pEm->Routine_2 = 0;
        ((EM2F_FREE*)ENEMY_FREE(pEm))->Act_type &= 0x7F;
    }
}

static VOID move_atck30(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
}

static VOID Em2f_move_neck(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register ENEMY_WORK* pIv;    // the plant body (parent enemy)
    register EM2E_FREE* pIvf;    // the plant body's free block
    register PLAYER_WORK* pTg;    // player or sub-player the neck turns toward

    pIv = (ENEMY_WORK*)pEm->pEnemy_ptr;
    pIvf = (EM2E_FREE*)ENEMY_FREE(pIv);

    switch (pEm->Routine_2)
    {
    case 0:
        pEm->Routine_2 = 1;

        SET_MOVE(pEm, (Rnd() & 1) + 5, Rnd() & 7, 7);

        pTg = (pIvf->Target_pl) ? (PLAYER_WORK*)G.pEnemy[1] : &G.Player;
        pEm->Timer0 = Direction_ck(pEm->Pos_x, pEm->Pos_z, pTg->Pos_x, pTg->Pos_z);

    case 1:
        ((EM2F_FREE*)ENEMY_FREE(pEm))->Set_dir = pEm->Timer0 - pIv->Cdir_y;
        ((EM2F_FREE*)ENEMY_FREE(pEm))->Set_dirz -= (Rnd() & 0x1F) | 0x100;
        if (((EM2F_FREE*)ENEMY_FREE(pEm))->Set_dirz < -0x3FF)
        {
            pEm->Routine_2 = 2;
        }

        break;

    case 2:
        if (pIvf->Req_att)
        {
            pEm->Routine_2 = 3;
            SET_MOVE(pEm, 1, ((EM2F_FREE*)ENEMY_FREE(pEm))->Hand_no << 3, 7);
        }
        break;

    case 3:
        ((EM2F_FREE*)ENEMY_FREE(pEm))->Set_dir = pEm->Timer0 - pIv->Cdir_y;
        ((EM2F_FREE*)ENEMY_FREE(pEm))->Set_dirz += (Rnd() & 0x1F) | 0x100;
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x200));
        if (((EM2F_FREE*)ENEMY_FREE(pEm))->Set_dirz >= 0)
        {
            pEm->Routine_2 = 4;
        }

    case 4:
        break;
    }

    Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x200));
    On_Ivyparts(pEm, 0);
}

static VOID Em2f_move_dmg(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!pEm->Routine_2)
    {
        pEm->Routine_2 = 1;
        SET_MOVE(pEm, 5, Rnd() & 7, 7);
        ((EM2F_FREE*)ENEMY_FREE(pEm))->Set_dir = ((EM2F_FREE*)ENEMY_FREE(pEm))->Base_dir;
        ((EM2F_FREE*)ENEMY_FREE(pEm))->Set_dirz = 0;
    }

    if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x200)))
    {
        pEm->Routine_1 = 2;
        *(USHORT*)&pEm->Routine_2 = 0;
    }
    On_Ivyparts(pEm, 0);
}

static VOID Em2f_move_color(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    ((EM2F_FREE*)ENEMY_FREE(pEm))->Col_flg = 1;

    Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x200));

    ((EM2F_FREE*)ENEMY_FREE(pEm))->Act_type &= 0x7F;

    if (!((EM2F_FREE*)ENEMY_FREE(pEm))->Sick_flg)
    {
        pEm->Routine_1 = 2;
    }
    else
    {
        pEm->Routine_1 = 8;
    }

    *(USHORT*)&pEm->Routine_2 = 0;
}

static VOID Em2f_move_ivyfall(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x200));

    ((EM2F_FREE*)ENEMY_FREE(pEm))->Set_dirz = 0x400;
    On_Ivyparts(pEm, 0);
}

static VOID Em2f_move_gas(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!pEm->Routine_2)
    {
        pEm->Routine_2 = 1;

        ((EM2F_FREE*)ENEMY_FREE(pEm))->Sick_flg = 1;
        ((EM2F_FREE*)ENEMY_FREE(pEm))->Set_dirz = 0x400;
        SET_MOVE(pEm, 0, Rnd() & 7, 0);

        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x200));

        if (((EM2F_FREE*)ENEMY_FREE(pEm))->Act_type == 1 && !((EM2F_FREE*)ENEMY_FREE(pEm))->Col_flg)
        {
            *(LONG*)&pEm->Routine_0 = 0x202;
            ((EM2F_FREE*)ENEMY_FREE(pEm))->No_atck = 0;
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

    ((EM2F_FREE*)ENEMY_FREE(pEm))->Rno2_stk = pEm->Routine_2;
    ((EM2F_FREE*)ENEMY_FREE(pEm))->Rno3_stk = pEm->Routine_3;

    if (pEm->Sce_free0 == 1 || G.Room_enemy_flg & 0x10)
    {
        pEm->Life = -1;
        *(LONG*)&pEm->Routine_0 = (ITEM_10 << 8) | 3;
    }
}

static VOID Em2f_move_hole00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!pEm->Routine_3)
    {
        pEm->Routine_3 = 1;
        SET_MOVE(pEm, (Rnd() & 1) + 1, Rnd() & 0xF, 7);
    }

    if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x200)))
    {
        SET_MOVE(pEm, (Rnd() & 1) + 1, 0, 7);
    }

    if (pEm->Type != 0x2021 && !((EM2F_FREE*)ENEMY_FREE(pEm))->No_atck && pEm->L_pl < 2000)
    {
        *(USHORT*)&pEm->Routine_2 = 1;
    }
}

static VOID Em2f_move_hole10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (!pEm->Routine_3)
    {
        pEm->Routine_3 = 1;
        SET_MOVE(pEm, 4, 0, 7);
        pEm->Cdir_y = 0x400;
        ((EM2F_FREE*)ENEMY_FREE(pEm))->Hit_flg = 0;
    }

    if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x200)))
    {
        *(USHORT*)&pEm->Routine_2 = 0;
        ((EM2F_FREE*)ENEMY_FREE(pEm))->No_atck = (Rnd() & 0xF) + 30;
        pEm->Cdir_y = 0x800;
    }
    Em_seq_sound(pEm);

    if (*pEm->pNow_seq & 0x20000)
    {
        if (!((EM2F_FREE*)ENEMY_FREE(pEm))->Hit_flg)
        {
            ((EM2F_FREE*)ENEMY_FREE(pEm))->Hit_flg = Atck_hit_ck(pEm, 1);
        }
    }
}

static VOID Em2f_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Em2f_dmg_tbl[pEm->Routine_1](pEm, Kan, Seq);
}

static VOID Em2f_dmg_down(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register ENEMY_WORK* pIv;    // the plant body (parent enemy), source of the ground height
    USHORT pPp; // never read; the store in case 2 is kept for code generation

    switch (pEm->Routine_2)
    {
    case 0:
        pEm->Routine_2 = 1;
        pEm->Timer0 = (Rnd() & 1) ? 24 : -24;
        ((EM2F_FREE*)ENEMY_FREE(pEm))->Set_dir = ((EM2F_FREE*)ENEMY_FREE(pEm))->Base_dir;
        SET_MOVE(pEm, 1, ((EM2F_FREE*)ENEMY_FREE(pEm))->Hand_no << 3, 15);

    case 1:
        ((EM2F_FREE*)ENEMY_FREE(pEm))->Set_dir += 24;
        ((EM2F_FREE*)ENEMY_FREE(pEm))->Set_dirz += pEm->Timer0;
        if (abs(((EM2F_FREE*)ENEMY_FREE(pEm))->Set_dirz) >= 0x400)
        {
            pEm->Routine_2 = 2;
            pEm->Timer0 = (pEm->Timer0 > 0) ? 8 : -8;
        }

        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
        break;

    case 2:
        ((EM2F_FREE*)ENEMY_FREE(pEm))->Set_dir -= 8;
        ((EM2F_FREE*)ENEMY_FREE(pEm))->Set_dirz -= pEm->Timer0;
        pPp = (ULONG)pEm->pSin_parts_ptr;
        pIv = (ENEMY_WORK*)pEm->pEnemy_ptr;
        if (pEm->pSin_parts_ptr[2].Workm.t[1] >= pIv->Ground)
        {
            pEm->Routine_2 = 3;
            pEm->Timer0 = (Rnd() & 7) + 15;
        }
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
        break;

    case 3:
        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100)))
        {
            pEm->Routine_2 = 4;
            SET_MOVE(pEm, 3, ((EM2F_FREE*)ENEMY_FREE(pEm))->Hand_no, 15);
        }
        break;

    case 4:
        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100)))
        {
            if (((EM2F_FREE*)ENEMY_FREE(pEm))->Act_type == 1 && !((EM2F_FREE*)ENEMY_FREE(pEm))->Col_flg)
            {
                pEm->Routine_1 = 2;
                *(USHORT*)&pEm->Routine_2 = 0;
                ((EM2F_FREE*)ENEMY_FREE(pEm))->No_atck = 0;
                ((EM2F_FREE*)ENEMY_FREE(pEm))->Em_keep = 2;
                break;
            }
            pEm->Routine_2 = 5;
        }
        break;

    case 5:
        break;
    }

    On_Ivyparts(pEm, 0);
}

static VOID Em2f_dmg_fall(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_2)
    {
    case 0:
        pEm->Routine_2 = 1;
        ((EM2F_FREE*)ENEMY_FREE(pEm))->Set_dir = ((EM2F_FREE*)ENEMY_FREE(pEm))->Base_dir + 0x400;
        ((EM2F_FREE*)ENEMY_FREE(pEm))->Set_dirz = (Rnd() & 1) ? 0x400 : -0x400;
        pEm->Spd_y = 40;
        SET_MOVE(pEm, 5, Rnd() & 7, 7);
        Set_blood(pEm, 0, 1);

    case 1:
        pEm->Pos_y += pEm->Spd_y;
        pEm->Spd_y += 40;
        if (pEm->Pos_y >= pEm->Ground)
        {
            pEm->Routine_2 = 2;
            pEm->Pos_y = pEm->Ground;
            SET_MOVE(pEm, 2, Rnd() & 0x1F, 7);
        }
        break;
    }

    Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x200));
}

static VOID Em2f_dmg_omake(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register EM2E_FREE* pIvf; // the plant body's free block

    pIvf = PARENT_FREE(pEm);

    if (pEm->Routine_2 < 2)
    {
        dmg_omake_tbl[pEm->Routine_2](pEm, Kan, Seq);
    }

    if (((EM2F_FREE*)ENEMY_FREE(pEm))->Sick_flg)
    {
        if (pIvf->Hand_req == 7)
        {
            Em2f_move_color(pEm, Kan, Seq);
            pEm->Routine_0 = 1;

            return;
        }

        if (pIvf->Hand_req == 0x45)
        {
            Em2f_move_color(pEm, Kan, Seq);
            pEm->Routine_1 = 4;
            *(USHORT*)&pEm->Routine_2 = 0;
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
    case 0:
        pEm->Routine_3 = 1;
        pEm->Timer0 = (Rnd() & 0x1F) + 30;

    case 1:
        if (!--pEm->Timer0)
        {
            pEm->Routine_3 = 2;
            SET_MOVE(pEm, 3, 60, 7);
        }
        break;

    case 2:
        if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x200)))
        {
            pEm->Routine_3 = 0;
        }
        break;
    }

    if ((pIvf->Target_pl ? (pEm->L_spl & 0x3FFFFFFF) < 1000 : pEm->L_pl < 1000) && !((EM2F_FREE*)ENEMY_FREE(pEm))->No_atck)
    {
        *(USHORT*)&pEm->Routine_2 = 1;
    }
}

static VOID Em2f_dmg_omake10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register ULONG chr_type;    // current sequence word (0x20000 = hit window, 0x10000 = swing end)
    SHORT Dir;    // signed difference from Set_dirz to the 0x800 swing target

    switch (pEm->Routine_3)
    {
    case 0:
        pEm->Routine_3 = 1;
        SET_MOVE(pEm, 4, 0, 7);
        pEm->Timer0 = ((EM2F_FREE*)ENEMY_FREE(pEm))->Set_dir;
        pEm->Timer1 = ((EM2F_FREE*)ENEMY_FREE(pEm))->Set_dirz;
        pEm->Timer2 = 0;
        pEm->Timer3 = 0;
        ((EM2F_FREE*)ENEMY_FREE(pEm))->Set_dirz &= 0xFFF;
        ((EM2F_FREE*)ENEMY_FREE(pEm))->Hit_flg = 0;

    case 1:
        Dir = 0x800 - ((EM2F_FREE*)ENEMY_FREE(pEm))->Set_dirz;
        if (abs(Dir) > 0x100)
        {
            ((EM2F_FREE*)ENEMY_FREE(pEm))->Set_dirz += (Dir > 0) ? 0x100 : -0x100;
            pEm->Timer2++;
        }
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x200));
        Em_seq_sound(pEm);

        chr_type = *pEm->pNow_seq;
        if (chr_type & 0x20000)
        {
            if (!((EM2F_FREE*)ENEMY_FREE(pEm))->Hit_flg)
            {
                ((EM2F_FREE*)ENEMY_FREE(pEm))->Hit_flg = Atck_hit_ck(pEm, 5);
            }
        }

        if (chr_type & 0x10000)
        {
            pEm->Routine_3 = 2;
        }

        break;

    case 2:
        if (!pEm->Timer3)
        {
            if (Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x200)))
            {
                pEm->Timer3 = 1;
            }
        }

        if (*(SCHAR*)&pEm->Timer2)
        {
            ((EM2F_FREE*)ENEMY_FREE(pEm))->Set_dirz += (pEm->Timer1 > 0) ? -0x100 : 0x100;
            pEm->Timer2--;
            break;
        }
        pEm->Routine_3 = 3;
        ((EM2F_FREE*)ENEMY_FREE(pEm))->Set_dirz = pEm->Timer1;
        SET_MOVE(pEm, 3, 60, 7);

        break;

    case 3:
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x200));
        if (!pEm->Hokan_flg)
        {
            ((EM2F_FREE*)ENEMY_FREE(pEm))->Em_keep = ((EM2F_FREE*)ENEMY_FREE(pEm))->Hit_flg ? 0 : ((EM2F_FREE*)ENEMY_FREE(pEm))->Em_keep - 1;
            if (((EM2F_FREE*)ENEMY_FREE(pEm))->Em_keep)
            {
                *(USHORT*)&pEm->Routine_2 = 0;
                ((EM2F_FREE*)ENEMY_FREE(pEm))->No_atck = 60;
            }
            else
            {
                *(USHORT*)&pEm->Routine_2 = 2;
            }
        }
        break;
    }
}

static VOID Em2f_dmg_oki(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register EM2F_FREE* pFp;    // local alias for this part's EM2F_FREE block

    pFp = (EM2F_FREE*)ENEMY_FREE(pEm);

    switch (pEm->Routine_2)
    {
    case 0:
        pEm->Routine_2 = 1;
        pFp->Set_dirz = 0x400;
        SET_MOVE(pEm, 0, pFp->Hand_no << 3, 15);

    case 1:
        pFp->Set_dirz -= 32;
        if (pFp->Set_dirz < 0)
        {
            pFp->Set_dirz = 0;
            *(LONG*)&pEm->Routine_0 = 1;
        }
        break;
    }

    Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
    On_Ivyparts(pEm, 0);
}

static VOID Em2f_dmg_H2SO4(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;    // ivy part being tinted, later set up to drip
    register ULONG i;    // loop index

    switch (pEm->Routine_2)
    {
    case 0:
        pEm->Routine_2 = 1;
        pEm->Be_flg |= EM_BE_JOINT_EXTRA;
        pEm->Size = 0x1000;
        for (i = 0; i < 3; i++)
        {
            pP_ptr = &pEm->pSin_parts_ptr[i];
            pP_ptr->Poly_rgb = 0x3F2F5F;
        }
        Set_blood(pEm, 0, 2);
        if (!((EM2F_FREE*)ENEMY_FREE(pEm))->Sick_flg)
        {
            SET_MOVE(pEm, 5, Rnd() & 7, 7);
        }

    case 1:
        pEm->Size -= 32;
        if (pEm->Size < 0xA00)
        {
            pEm->Routine_2 = 2;
            pEm->Size = 0xA00;

            for (i = 0; i < 3; i++)
            {
                pP_ptr = &pEm->pSin_parts_ptr[i];
                pP_ptr->Be_flg |= 0x10;
                pP_ptr->Free[0] = 0;
                pP_ptr->Free[1] = 0;
                pP_ptr->Free[3] = 30;
                ((UCHAR*)pP_ptr->Free)[4] = 20;
                ((UCHAR*)pP_ptr->Free)[5] = 20;
            }
        }
        if (!((EM2F_FREE*)ENEMY_FREE(pEm))->Sick_flg)
        {
            Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));
        }
        break;

    case 2:
        break;
    }

    On_Ivyparts(pEm, 0);
}

static VOID Em2f_dmg_cut(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PARTS_W* pP_ptr;    // ivy part being detached
    register ULONG i;    // loop index

    if (!pEm->Routine_2)
    {
        pEm->Routine_2 = 1;
        ((EM2F_FREE_R*)ENEMY_FREE(pEm))->Cut_flg = 1;
        for (i = 0; i < 3; i++)
        {
            pP_ptr = &pEm->pSin_parts_ptr[i];
            pP_ptr->Be_flg |= 0x4A;
            pP_ptr->Be_flg &= ~PARTS_BE_CUT_CK;
            pP_ptr->Free[0] = pEm->Cdir_y;
            pP_ptr->Free[2] = 100;
            pP_ptr->Free[1] = -200;
            pP_ptr->Free[3] = 5;
            pP_ptr->Free[4] = 0;
            pP_ptr->Free[6] = -30;
            pP_ptr->Poly_rgb = 0x104010;
            Set_blood(pEm, i, 0);
        }
    }
}

static VOID Em2f_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    if (((EM2F_FREE*)ENEMY_FREE(pEm))->Set60A)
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
        Flg_on(G.SaveData.Room_flg, 0x14);
    }
    pEm->Life = 1;
    *(LONG*)&pEm->Routine_0 = (((EM2F_FREE*)ENEMY_FREE(pEm))->Rno3_stk << 24) + ((((EM2F_FREE*)ENEMY_FREE(pEm))->Rno2_stk << 16) + 0x901);
    Em2f_move_hole(pEm, Kan, Seq);
}

static VOID Em2f_Die_fire(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register ULONG i;    // loop index

    if (!pEm->Routine_2)
    {
        pEm->Routine_2 = 1;
        pEm->Be_flg |= EM_BE_JOINT_EXTRA;
        pEm->Size = 0x1000;
        SET_MOVE(pEm, (Rnd() & 1) + 5, Rnd() & 7, 7);
        pEm->Timer0 = 1;
        pEm->Cdir_y = 0x800;
        Em_dead_flg_on(pEm);
        if (!(G.Room_enemy_flg & 0x10)) // one-shot sound, gated by Room_enemy_flg bit 0x10
        {
            Snd_se_enem(8, pEm);
        }
        G.Room_enemy_flg |= 0x10;
    }

    Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x100));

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
        *(LONG*)&pEm->Routine_0 = 7;
        pEm->Type |= EM_TYPE_SCE_FLG;
    }
}

static VOID Em2f_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
}

static VOID Em2f_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    pEm->Type |= EM_TYPE_SCE_FLG | 0x400;
}

static PARTS_W* Get_parts_pos(ENEMY_WORK* pTg, SVECTOR* pSv, ULONG no)
{
    register PARTS_W* pP_ptr;    // part at index no, returned to the caller

    pP_ptr = &pTg->pSin_parts_ptr[no];

    pSv->vx = pP_ptr->Workm.t[0];
    pSv->vy = pP_ptr->Workm.t[1];
    pSv->vz = pP_ptr->Workm.t[2];

    return pP_ptr;
}

static VOID On_Ivyparts(ENEMY_WORK* pEm, ULONG mode)
{
    register PARTS_W* pP_ptr;    // plant body part this ivy part follows
    register ENEMY_WORK* pTg;    // the plant body (parent enemy)
    SVECTOR sv;    // body part position, then its rotation, then the rotated offset, which is never read
    SVECTOR sv2;    // Set_fx/fy/fz offset before rotation
    MATRIX M;    // body part rotation matrix

    pTg = (ENEMY_WORK*)pEm->pEnemy_ptr;

    pP_ptr = Get_parts_pos(pTg, &sv, (UCHAR)pEm->Type - 1);
    pEm->Pos_x = sv.vx;
    pEm->Pos_y = sv.vy;
    pEm->Pos_z = sv.vz;

    sv.vx = pTg->Cdir_x + pP_ptr->Cdir_x;
    sv.vy = pTg->Cdir_y + pP_ptr->Cdir_y;
    sv.vz = pTg->Cdir_z + pP_ptr->Cdir_z;
    RotMatrix(&sv, &M);

    sv2.vx = ((EM2F_FREE*)ENEMY_FREE(pEm))->Set_fx;
    sv2.vy = ((EM2F_FREE*)ENEMY_FREE(pEm))->Set_fy;
    sv2.vz = ((EM2F_FREE*)ENEMY_FREE(pEm))->Set_fz;
    ApplyMatrixSV(&M, &sv2, &sv);

    pEm->Cdir_x = pTg->Cdir_x;
    pEm->Cdir_y = pTg->Cdir_y + ((EM2F_FREE*)ENEMY_FREE(pEm))->Set_dir;
    pEm->Cdir_z = pTg->Cdir_z + ((EM2F_FREE*)ENEMY_FREE(pEm))->Set_dirz;
    if (mode)
    {
        pEm->Cdir_x += pP_ptr->Cdir_x;
        pEm->Cdir_y += pP_ptr->Cdir_y;
        pEm->Cdir_z += pP_ptr->Cdir_z;
    }
}

static LONG hit_ck_main(ENEMY_WORK* pEm, LONG pl, SHORT dmg)
{
    register PARTS_W* pPt;    // ivy part being tested against the player
    register PLAYER_WORK* pTg;    // player (pl = 0) or sub-player (pl != 0) being tested
    register LONG ck;    // life-down result selecting the damage or death response
    register LONG i;    // loop index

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
                    if (pTg->Damage_cnt & 0x80)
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
                        G.Room_enemy_flg |= 0x20;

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
    register LONG rep;    // first non-zero hit result, returned to the caller

    if (rep = hit_ck_main(pEm, 0, dmg))
    {
        return rep;
    }

    if (G.Status_flg & STAT_SUB_PLAYER)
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
    pPl->Routine_0 = 2;
    pPl->Routine_1 = dir;
    pPl->Routine_2 = 0;
    pPl->Routine_3 = 0;

    pPl->Damage_cnt |= 0x80;
    Pad_vib_set0(3, 0); // Dual Shock vibration
    Pad_vib_set1(4, 200, 3);
}

static VOID Em2f_Pl_to_die(PLAYER_WORK* pPl)
{
    pPl->Routine_0 = 3;
    pPl->Routine_1 = 0;
    pPl->Routine_2 = 0;
    pPl->Routine_3 = 0;
}

static VOID Set_req(ENEMY_WORK* pEm, UCHAR req)
{
    if (!(req & 0x40))
    {
        pEm->Routine_1 = req;
        *(USHORT*)&pEm->Routine_2 = 0;
    }
    else
    {
        *(LONG*)&pEm->Routine_0 = ((req & 0xF) << 8) + 2;
    }
}

static VOID Pcolor_dec(ENEMY_WORK* pEm)
{
    register ULONG p0;    // Poly_rgb bits 0-7, stepped toward 0
    register ULONG p1;    // Poly_rgb bits 8-15, stepped toward 0
    register ULONG p2;    // Poly_rgb bits 16-23, stepped toward 0
    register ULONG i;    // loop index
    register PARTS_W* pP_ptr;    // ivy part being faded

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
    register PARTS_W* pP_ptr;    // part the blood effect attaches to
    SVECTOR Sv;    // zero offset passed to Esp_call
    register LONG dir;    // this ivy part's Cdir_y, passed to Esp_call
    register BLOOD_DIR_TBL* tbl;    // blood effect table entry for this type

    tbl = &blood_id_tbl[type];

    dir = pEm->Cdir_y;

    pP_ptr = &pEm->pSin_parts_ptr[parts];

    Sv.vx = 0;
    Sv.vy = 0;
    Sv.vz = 0;
    Esp_call(ESP_BIT(tbl->Id, tbl->Type, tbl->Zoom), dir, &pP_ptr->Workm, &Sv);
}

static ULONG Iv_Jh_init(ENEMY_WORK* pEm, ULONG Mem_top)
{
    Mem_top = Jh_set(pEm, pEm->pSin_parts_ptr, Iv_jh0_head, Mem_top);
    return Jh_set(pEm, pEm->pSin_parts_ptr, Iv_jh1_head, Mem_top);
}

static VOID Iv_Jh_move(ENEMY_WORK* pEm)
{
    register PARTS_W* pP_ptr;    // base of this ivy part's part array

    if (((EM2F_FREE_R*)ENEMY_FREE(pEm))->Cut_flg)
    {
        return;
    }
    pP_ptr = pEm->pSin_parts_ptr;

    MulJh(pEm, pP_ptr, Iv_jh0_head);
    MulJh(pEm, pP_ptr, Iv_jh1_head);

    Aida_Jh_sort(pEm);
}

