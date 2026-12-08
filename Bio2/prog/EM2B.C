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
// declarations the matching build needs from the headers below (see the *_TU_* blocks in them)
#define EM_SUB_TU_CDIR_CK_ALT_DECL
#define EM_SUB_TU_GACHA_CH_ALT_DECL
#define EM_SUB_TU_DIRECTION_CK_SHORT_ARGS
#define SUB_TU_ALT_DECL
#include "DEF\TYPES.H"
#include <LIBGS.H>
#include "EM2B.H"
#include "CD.H"
#include "EM_SUB.H"
#include "EM_SUB2.H"
#include "ESP.H"
#include "JOINT.H"
#include "MAIN.H"
#include "OBA.H"
#include "PAD.H"
#include "ROOM.H"
#include "ROOT_CK.H"
#include "SABUN.H"
#include "SCA.H"
#include "SCE1.H"
#include "SND.H"
#include "SUB.H"
#include "DEF\FLAG.H"
#include "DEF\ITEM.H"
#include "DEF\PAD_DEF.H"
#include "DEF\SCENARIO.H"

// forward declarations: the dispatch tables are defined below, Blood_tbl in EM2B_SUB.C
static CODE_PTR Em2b_routine_0[4];
static CODE_PTR Em2b_mv_br[9];
static CODE_PTR Em2b_mv[9];
static CODE_PTR Em2b_damage[3];
static CODE_PTR Em2b_die[1];
static CODE_PTR Em2b_pldm_tbl[3];
static DM_ESP Blood_tbl[36];
#include "EM2B_SUB.C"

// only the four Em2b_life scalars are read here; the rest are unreferenced data
static USHORT Em23_life = 300;  // not referenced in this overlay
static USHORT Em23_life_easy = 300; // not referenced in this overlay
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
    350 // 9 //
};  // not referenced in this overlay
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
    300 // 9 //
};  // not referenced in this overlay
static USHORT Em2b_life = 250;  // used when SYS_EASY_MODE is set
static USHORT Em2b_life_easy = 200; // used when SYS_EASY_MODE is clear
static USHORT Em23_life_flg40 = 240; // not referenced in this overlay
static USHORT Em23_life_easy_flg40 = 240; // not referenced in this overlay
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
    350 // 9 //
};  // not referenced in this overlay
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
    300 // 9 //
};  // not referenced in this overlay
static USHORT Em2b_life_flg40 = 250; // used when SYS_ALT_DATA_SET and SYS_EASY_MODE are set
static USHORT Em2b_life_easy_flg40 = 200; // used when SYS_ALT_DATA_SET is set and SYS_EASY_MODE is clear

static CODE_PTR Em2b_routine_0[4] =
{
    &Em2b_Init, // 0 //
    &Em2b_Move, // 1 //
    &Em2b_Damage,   // 2 //
    &Em2b_Die   // 3 //
};
static CODE_PTR Em2b_mv_br[9] =
{
    &Em2b_taiki_br, // 0 //
    &Em2b_walk_br,  // 1 //
    &Em2a_att_t_br, // 2 //
    &Em2a_att_w_br, // 3 //
    &Em2b_dash_br,  // 4 //
    &Em2a_att_t2_br,    // 5 //
    &Em2a_where_br, // 6 //
    &Em2a_critical_br,  // 7 //
    &Em2a_opening_br    // 8 //
};
static CODE_PTR Em2b_mv[9] =
{
    &Em2b_taiki,    // 0 //
    &Em2b_walk, // 1 //
    &Em2a_att_t,    // 2 //
    &Em2a_att_w,    // 3 //
    &Em2b_dash, // 4 //
    &Em2a_att_t2,   // 5 //
    &Em2a_where,    // 6 //
    &Em2a_critical, // 7 //
    &Em2a_opening   // 8 //
};
static CODE_PTR Em2b_damage[3] =
{
    &Em2b_dm_no,    // 0 //
    &Em2b_dm_f, // 1 //
    &Em2b_dm_b  // 2 //
};
static CODE_PTR Em2b_die[1] =
{
    &Em2b_dead  // 0 //
};
static CODE_PTR Em2b_pldm_tbl[3] =
{
    &Em2b_pl_die,   // 0 //
    &Em2b_pl_dm_f,  // 1 //
    &Em2b_pl_dm_b   // 2 //
};

static SHORT Bak_pos_x; // player's X position, saved before the death cutscene and restored after
static SHORT Bak_pos_z; // player's Z position, saved before the death cutscene and restored after
static SHORT Bak_dir_y; // player's facing, saved before the death cutscene and restored after
static SHORT Bak_cut_no;    // the cut (camera) number active before the death cutscene, restored after
static ULONG Rand;  // saves the random seed before the explosion sequence; never read back

static VOID Em2b_fire_light_set(ENEMY_WORK* pEm)
{
    register LIGHT_CUT_DATA* pLc = &G.pRoom->pLight[G.SaveData.Cut_no];    // light data of the current camera cut; light 2 is overwritten here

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
    pLc->Pos[2][1] = pEm->Pos_y - 0x1194;
    pLc->Pos[2][2] = pEm->Pos_z;
}

VOID Em12b(ENEMY_WORK* pEm)
{
    register SHORT Dir;     // bearing from the player's facing to this enemy, sign-extended to 16 bits (aim check)

    Root_ck(pEm, &G.Player.Pos_x, 0, 0);

    if (!(G.Stop_flg & STOP_ENEMY_MOVE))
    {
        if (pEm->Damage_cnt & 0x7F)
        {
            pEm->Damage_cnt--;
        }

        if (G.Player.Type == ITEM_17)
        {
            pEm->Damage_cnt |= 0x80;
        }
        else
        {
            pEm->Damage_cnt &= 0x7F;
        }

        if (EF(pEm)->Attribute & EM2B_ATTR_AIM_CK)
        {
            if ((G.Status_flg & STAT_TAMA_PENDING) && Tama_ck_i(G.Player.Type & 0xFFF))
            {
                G.Status_flg &= ~STAT_TAMA_PENDING;

                if (!(pEm->Type & EM_TYPE_SCE_FLG))
                {
                    Dir = Direction_ck(G.Player.Pos_x, G.Player.Pos_z, pEm->Pos_x, pEm->Pos_z);

                    Dir = (Dir - G.Player.Cdir_y) & 0xFFF;
                    if (Dir > 0x800)
                    {
                        Dir |= 0xF000;
                    }

                    if ((G.Key & KEY_AIM_FIRE) && abs(Dir) < 300)
                    {
                        *(ULONG*)&pEm->Routine_0 = 3;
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
        Sca_ck_em(pEm, 0x400);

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

    *(ULONG*)&pEm->Routine_0 = 0x801;

    SET_MOVE(pEm, 0, 0, 0);

    Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x1000));
    pEm->Neck_no = 5;

    pEm->Be_flg |= EM_BE_HIT_PART_MASK;
    pEm->Damage_flg = 0;
    pEm->Sce_flg = 0;
    pEm->Down_cnt = 0;
    if (G.System_flg & SYS_ALT_DATA_SET)
    {
        if (G.System_flg & SYS_EASY_MODE)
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
        if (G.System_flg & SYS_EASY_MODE)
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
        ;   // empty statement, no-op
        SET_MOVE(pEm, 5, 10, 0);
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x1000));
    }
}

static VOID Em2b_walk_br(ENEMY_WORK* pEm)
{
}

static VOID Em2b_walk(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register SHORT Dir;         // bearing to the player relative to this enemy's facing
    register SHORT Check_dis;   // distance threshold for choosing between attack and dash

    Dir = Get_dir_pl(pEm);

    if (pEm->L_pl > 2800)
    {
        pEm->Sce_free3 = 1;
    }

    if (G.Player.Life < 0)
    {
        *(ULONG*)&pEm->Routine_0 = 0x601;
        return;
    }

    if (EF(pEm)->Escape_cnt > 220 && abs(Dir) < 300 && pEm->L_pl > 3500)
    {
        *(ULONG*)&pEm->Routine_0 = 0x401;
        EF(pEm)->Escape_cnt = 0;
        goto move;
    }

    if (G.Player.Life >= 0 && !*(SCHAR*)&EF(pEm)->At_wait)
    {
        Check_dis = 0x8FC;
        if ((Rnd() & 0x3F) == 1)
        {
            Check_dis = 0xA28;
        }

        if (G.Player.Life < 81)
        {
            Check_dis = 0x76C;
        }

        if (pEm->L_pl < Check_dis)
        {
            if (G.Player.Life < 41)
            {
                *(ULONG*)&pEm->Routine_0 = 0x301;
                goto move;
            }

            if (abs(Dir) < 400)
            {
                // Old_dir holds only the low byte of the previous update's Dir
                if (*(SCHAR*)&EF(pEm)->Old_dir < Dir && (Rnd() & 3) < 3)
                {
                    *(ULONG*)&pEm->Routine_0 = 0x301;
                    goto move;
                }
                if (Dir < 140 && (Rnd() & 3) < 3)
                {
                    *(ULONG*)&pEm->Routine_0 = 0x201;
                    goto move;
                }
                else
                {
                    *(ULONG*)&pEm->Routine_0 = 0x301;
                }

                goto move;
            }
        }

        Check_dis = 0x1964;
        if ((Rnd() & 0x3F) == 0x17)
        {
            Check_dis = 0x157C;
        }

        if (Check_dis < pEm->L_pl && pEm->L_pl < 7500 && abs(Dir) < 300)
        {
            if (!*(SCHAR*)&EF(pEm)->At_wait)
            {
                *(ULONG*)&pEm->Routine_0 = 0x401;
                goto move;
            }
        }

        Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x20);
    }

    move: if (!pEm->Routine_2)
    {
        ;   // empty statement, no-op
        Mot_play_sp(pEm, 1, 15, JOINT_FWD);
        Goto00(pEm, pEm->Dest_x, pEm->Dest_z, 0x20);
    }

    EF(pEm)->Old_dir = Dir;
}

static VOID Em2a_att_t_br(ENEMY_WORK* pEm)
{
}

static VOID Em2a_att_t(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register SHORT Dir;                 // bearing to the player relative to this enemy's facing
    SVECTOR Svec = { 100, 0, 200, 0 };  // hold offset from the enemy, rotated by its facing
    VECTOR Vec;                         // world position the held player is pulled toward

    Dir = Get_dir_pl(pEm);

    switch (pEm->Routine_2)
    {
    case 0:
        pEm->Timer0 = 0;
        pEm->Move_cnt = 0;
        pEm->Routine_2++;

    case 1:
        if (Em2b_att_ck2(pEm, 10, 14, 19, 200, G.Player.Atd[0].At_w))
        {
            Pad_vib_set0(8, 0);
            Pad_vib_fade_set(0xD, 0xC8, 0x28, 2);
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
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x10);

        if (EF(pEm)->Attribute & EM2B_ATTR_HOLD)
        {
            G.Stop_flg |= STOP_PAD_LOCK;
            if (pEm->Timer0)
            {
                if (Dir > -150 && Dir < 300 && pEm->L_pl < 1800)
                {
                    Goto00((ENEMY_WORK*)&G.Player, pEm->Pos_x, pEm->Pos_z, 0x80);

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
                *(ULONG*)&pEm->Routine_0 = 0x501;
            }
        }

        if (pEm->Move_cnt == 20 && (EF(pEm)->Attribute & EM2B_ATTR_HOLD))
        {
            *(ULONG*)&pEm->Routine_0 = 0x501;
        }

        break;

    case 2:
        *(ULONG*)&pEm->Routine_0 = 0x101;
    }
}

static VOID Em2a_att_w_br(ENEMY_WORK* pEm)
{
}

static VOID Em2a_att_w(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    static ULONG R_old_x;   // right hand's previous X position
    static ULONG R_old_z;   // right hand's previous Z position
    static ULONG L_old_x;   // left hand's previous X position
    static ULONG L_old_z;   // left hand's previous Z position
    static ULONG Tmp_x;     // left hand's updated X, held while the right hand's history is swapped in
    static ULONG Tmp_z;     // left hand's updated Z, held while the right hand's history is swapped in
    register ULONG Tmp;     // hit mask: bit 0 = left hand connected, bit 1 = right hand connected

    switch (pEm->Routine_2)
    {
    case 0:
        pEm->Timer0 = 0;
        pEm->Move_cnt = 0;
        pEm->Routine_2++;
    case 1:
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
            Pad_vib_fade_set(0x12, 0xC8, 0x28, 1);
            Em2b_add_dm(EM2B_CLAW_DAMAGE);
            Snd_se_enem(5, pEm);
            EF(pEm)->Escape_cnt = 0;
            EF(pEm)->At_wait = 48;

            if (G.Player.Life < 0)
            {
                EF(pEm)->Attribute |= EM2B_ATTR_HOLD;
                G.System_flg |= SYS_GAME_OVER;
                G.System_flg |= SYS_DIE_BLOOD;
                *(ULONG*)&pEm->Routine_0 = 0x701;
                G.Stop_flg |= STOP_PAD_LOCK;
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
                *(ULONG*)&pEm->Routine_0 = 0x101;
                break;
            }
        }

        if (pEm->Move_cnt == 30 && !pEm->Timer0)
        {
            Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x20);
            *(ULONG*)&pEm->Routine_0 = 0x101;
            break;
        }

        pEm->Routine_2 += Mot_play_sp(pEm, 4, 15, JOINT_FWD);
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 8);
        break;
    case 2:
        *(ULONG*)&pEm->Routine_0 = 0x101;
    }
}

static VOID Em2b_dash_br(ENEMY_WORK* pEm)
{
}

static VOID Em2b_dash(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    SVECTOR Svec;   // zero effect offset for the dust puffs

    switch (pEm->Routine_2)
    {
    case 0:
        EF(pEm)->Attribute |= EM2B_ATTR_DASH;
        pEm->Timer0 = 0;
        pEm->Move_cnt = 0;
        pEm->Routine_2++;

    case 1:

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
            *(ULONG*)&pEm->Routine_0 = 0x101;
        }

        if (Em2b_att_ck2(pEm, 10, 27, 33, 400, G.Player.Atd[0].At_w * 2))
        {
            Pl_dm_set_push(pEm, EF(pEm)->Pold_x, EF(pEm)->Pold_z, 10);
            Snd_se_enem(5, pEm);
            EF(pEm)->Escape_cnt = 0;
            Pad_vib_set0(4, 0);
            Pad_vib_fade_set(0x12, 0xDC, 0x28, 1);
            Em2b_add_dm(EM2B_DASH_DAMAGE);
        }

        if (pEm->Move_cnt < 20)
        {
            Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x40);
        }
        else
        {
            Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x10);
        }
    }
}

static VOID Em2a_att_t2_br(ENEMY_WORK* pEm)
{
}

static VOID Em2a_att_t2(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register PLAYER_WORK* pPl = &G.Player;  // local alias for the global player state

    SVECTOR Svec = { 900, 0, -180, 0 };     // offset from the enemy, rotated by its facing
    static VECTOR Vec;                      // world position a held player is pulled toward

    switch (pEm->Routine_2)
    {
    case 0:

        pEm->Timer0 = 0;

        Rot_vector(pEm->Cdir_y, &Svec, &Svec);
        Vec.vx = pEm->Pos_x + Svec.vx;
        Vec.vz = pEm->Pos_z + Svec.vz;

        pEm->Routine_2++;
    case 1:

        if (Em2b_att_ck2(pEm, 10, 6, 10, 200, pPl->Atd[0].At_w))
        {
            Pl_dm_set(pEm);
            Pad_vib_set0(3, 0);
            Pad_vib_fade_set(0xC, 0xB4, 0x28, 0);
            Snd_se_enem(5, pEm);
            if (!(EF(pEm)->Attribute & EM2B_ATTR_HOLD))
            {
                Em2b_add_dm(10);
            }
        }

        if (pEm->Move_cnt == 15 && !(EF(pEm)->Attribute & EM2B_ATTR_HOLD))
        {
            *(ULONG*)&pEm->Routine_0 = 0x101;
            EF(pEm)->At_wait = 30;
        }

        Mot_play_sp(pEm, 9, 3, JOINT_FWD);
        Goto00(pEm, pPl->Pos_x, pPl->Pos_z, 0x20);

        if (EF(pEm)->Attribute & EM2B_ATTR_HOLD)
        {
            Approach(&pPl->Pos_x, &Vec, 200);
        }
        // the distance is computed and discarded
        SquareRoot0((pEm->Pos_x - Vec.vx) * (pEm->Pos_x - Vec.vx) + (pEm->Pos_z - Vec.vz) * (pEm->Pos_z - Vec.vz));

        if (pEm->Move_cnt == 41 && (EF(pEm)->Attribute & EM2B_ATTR_HOLD))
        {
            pEm->Move_cnt = 10;
            pEm->Routine_2++;
        } break;

    case 2:

        if (pEm->Move_cnt == 11)
        {
            Pad_vib_set0(6, 2);
            Pad_vib_fade_set(0x1E, 0xF0, 0x78, 1);
            Pad_vib_set1(0x32, 0x78, 0x1E);
            Pad_vib_fade_set(0x14, 0xFF, 0x64, 0x60);
            Pad_vib_fade_set(0x11, 0xB4, 0x32, 0x74);
            *(ULONG*)&G.Player.Routine_0 = 5;
            G.Player.pEnemy_ptr = (ULONG*)pEm;
            G.Player.Cdir_y = pEm->Cdir_y + 0x800;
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
                *(ULONG*)&pEm->Routine_0 = 0x601;
            }
            else
            {
                *(ULONG*)&pEm->Routine_0 = 0x101;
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
    register SHORT Dir;     // bearing from the player to this enemy, used as the turn target

    Dir = Direction_ck(G.Player.Pos_x, G.Player.Pos_z, pEm->Pos_x, pEm->Pos_z);

    if (!pEm->Routine_2)
    {
        ;   // empty statement, no-op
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
    SVECTOR Svec = { 2000, 0, 0, 0 };   // offset 2000 units ahead of the enemy, rotated by its facing
    VECTOR Vec;                         // world position the player is pulled toward

    Rot_vector(pEm->Cdir_y, &Svec, &Svec);
    Vec.vx = pEm->Pos_x + Svec.vx;
    Vec.vz = pEm->Pos_z + Svec.vz;

    switch (pEm->Routine_2)
    {
    case 0:
        pEm->Timer0 = 0;
        pEm->Timer1 = 0;
        pEm->Be_flg |= (EM_BE_DYING | SC_AT);
        G.Player.Be_flg |= (EM_BE_DYING | SC_AT);
        pEm->Routine_2++;

    case 1:
        if (++pEm->Timer0 == 7)
        {
            pEm->Timer0 = 0;
            pEm->Routine_2++;
        }
        if (!pEm->Timer1)
        {
            pEm->Timer1 = Approach(&G.Player.Pos_x, &Vec, 400);
        }
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 0x100);
        Goto00((ENEMY_WORK*)&G.Player, pEm->Pos_x, pEm->Pos_z, 0x100);
        pEm->Move_cnt = 0;
        Mot_play(pEm, 2, 15, JOINT_FWD);
        break;

    case 2:
        if (++pEm->Timer0 == 15)
        {
            *(ULONG*)&pEm->Routine_0 = 0x201;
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
    case 0:
        pEm->Move_cnt = 0;
        pEm->Type |= EM_TYPE_SCE_FLG;
        Mot_play_sp(pEm, 10, 0, JOINT_FWD);
        pEm->Timer0 = 0;
        pEm->Routine_2++;

    case 1:
        if (pEm->Sce_free0 == 1)
        {
            pEm->Type &= (USHORT)~EM_TYPE_SCE_FLG;
            pEm->Routine_2++;
            pEm->Move_cnt = 1;
            EF(pEm)->Fire_light_flg = 1; // flame light on
        }

        break;

    case 2:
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

    case 3:
        pEm->Move_no = 10;
        pEm->Routine_2 += Mot_play_sp(pEm, 10, 0, JOINT_FWD);
        if (pEm->Sce_free0 == 3)
        {
            *(ULONG*)&pEm->Routine_0 = 0x101;
        }
        break;

    case 4: // wait 6 updates, then case 5 plays motion 10 in reverse
        if (++pEm->Timer0 >= 6)
        {
            pEm->Routine_2++;
        }
        if (pEm->Sce_free0 == 3)
        {
            *(ULONG*)&pEm->Routine_0 = 0x101;
        }
        break;

    case 5:
        Mot_play(pEm, 10, 3, JOINT_REV);
        if (pEm->Sce_free0 == 3)
        {
            *(ULONG*)&pEm->Routine_0 = 0x101;
        }
    }
}

static VOID Em2b_damage_ck(ENEMY_WORK* pEm)
{
    static ULONG Buf0;      // S_rnd countdown for the 4-way flinch roll
    static ULONG Buf1;      // S_rnd bit mask for the 4-way flinch roll
    static ULONG Buf2;      // S_rnd countdown for the 3-way flinch roll
    static ULONG Buf3;      // S_rnd bit mask for the 3-way flinch roll
    register ULONG Rnd_adv; // flinch roll selector: 0 = 4-way, 1 = none, 2 = 3-way
    Rnd_adv = 0;

    EF(pEm)->Escape_cnt = 0;

    EF(pEm)->Dm_eff_rtn = 0;

    switch ((SCHAR)EF(pEm)->Dm_wep)
    {
    case ITEM_02:
    case ITEM_03:
    case ITEM_04:

        Dm_eff_blood(pEm, 1, 0, ESP_TYPE(6, 0), 0x2000, 3);
    // 2..4 fall through into case 12 and case 15 jumps here; the label and switch (0) shape is for code generation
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

    case ITEM_01: case ITEM_17: case ITEM_19:   // empty: this switch's case range spans 1..19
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
    if (pEm->Routine_1 != 0xFF)
    {
        EF(pEm)->Dm_wep = pEm->Routine_1;
        pEm->Routine_1 = 0xFF;
        Em2b_damage_ck(pEm);
    }

    Em2b_damage[pEm->Damage_no](pEm, Kan, Seq);
}

static VOID Em2b_dm_no(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    *(ULONG*)&pEm->Routine_0 = pEm->Tmp_routine;

    if (pEm->Routine_0 == 1)
    {
        Em2b_mv[pEm->Routine_1](pEm, Kan, Seq);
    }
    else
    {
        *(ULONG*)&pEm->Routine_0 = 0x101;
    }
}

static VOID Em2b_dm_f(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_3)
    {
    case 0:
        pEm->Routine_3 = 1;
        pEm->Timer0 = Rnd() & 1;
    case 1:
        pEm->Routine_3 += Mot_play_sp(pEm, pEm->Timer0 + 6, 3, JOINT_FWD);
        Goto00(pEm, G.Player.Pos_x, G.Player.Pos_z, 8);
        break;

    case 2:
        *(ULONG*)&pEm->Routine_0 = 0x101;
    }
}

static VOID Em2b_dm_b(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    switch (pEm->Routine_3)
    {
    case 0:
        pEm->Routine_3 += Mot_play_sp(pEm, 5, 15, JOINT_FWD);
        break;

    case 1:
        *(ULONG*)&pEm->Routine_0 = 0x101;
    }
}

static VOID Em2b_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    Em2b_die[0](pEm, Kan, Seq);
}

static VOID Em2b_dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    SVECTOR Rstart;     // effect start position / offset for the current cutscene shot

    register PARTS_W* pParts = G.Player.pSin_parts_ptr;     // player's parts array (launcher effect attach point)
    register PARTS_W* pEm_Parts = pEm->pSin_parts_ptr;      // this enemy's parts array

    switch (pEm->Routine_2)
    {
    case 0:
        pEm->Be_flg |= (EM_BE_DYING | SC_AT);
        pEm->Damage_cnt |= 0x80;
        EF(pEm)->Bak_x = pEm->Pos_x;
        EF(pEm)->Bak_z = pEm->Pos_z;
        pEm->Pos_x = -0x38D3;
        pEm->Pos_z = -0x392C;
        pEm->Cdir_y = 0x598;
        pEm->Timer1 = 0;
        pEm->Timer2 = 0;
        EF(pEm)->Attribute |= EM2B_ATTR_DEAD;
        SET_MOVE(pEm, 5, 10, 0);
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x1000));

        G.Stop_flg |= STOP_ALL;
        G.Stop_flg |= STOP_PAD_LOCK;
        G.Status_flg |= STAT_CINESCO;
        Bak_pos_x = G.Player.Pos_x;
        Bak_pos_z = G.Player.Pos_z;
        Bak_dir_y = G.Player.Cdir_y;
        Bak_cut_no = G.SaveData.Cut_no;
        G.Player.Pos_x = -0x4A51;
        G.Player.Pos_y = 200;
        G.Player.Pos_z = -0x517D;
        G.Player.Cdir_y = 0x1151;

        G.Status_flg |= STAT_CAM_LOCK;
        Cut_change(11);
        Main.Bg_chg_flg = 1;

        pEm->Sce_free1 = 1;
        pEm->Timer0 = 0;
        pEm->Routine_2++;

    case 1:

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
            Esp_kill(2, ESP_TYPE(5, 1), 0);
        }
        if ((SCHAR)pEm->Timer2 > 0)
        {
            pEm->Timer2++;
        }
        if (pEm->Sce_free1 == 2)
        {
            pEm->Timer1 = 1;
            G.Stop_flg &= ~STOP_ALL;
        }
        if (pEm->Sce_free1 != 3)
        {
            break;
        }

        G.Stop_flg |= STOP_ALL;
        Cut_change(8);
        Main.Bg_chg_flg = 1;

        G.Player.Be_flg |= (KAGE_MASK | DISP_OFF);
        Pl_launcher_set(pEm, 10000);
        pEm->Timer0 = 0;
        pEm->Routine_2++;

    case 2:
        Rstart.vx = 600;
        Rstart.vz = 400;
        Rstart.vy = 0;
        if (pEm->Timer0 == 1)
        {
            Esp_call2(ESP_BIT(0x02, ESP_TYPE(5, 1), 0x1000), 0x80, &pParts[11].Workm, &Rstart);
            Snd_se_stad(SE_STAD(SE_BANK_ARMS, 0x00, SE_3D), &G.Player.Pos_x);
        }
        if (pEm->Timer0 == 15)
        {
            G.Stop_flg |= STOP_ESP_FX;
        }
        if (++pEm->Timer0 == 40)
        {
            pEm->Routine_2++;
        }
        break;

    case 3:
        G.Stop_flg &= ~STOP_ESP_FX;
        Esp_kill(3, ESP_TYPE(2, 1), 0);
        Esp_kill2(0x80);
        Cut_change(9);
        Main.Bg_chg_flg = 1;

        Pl_launcher_set(pEm, 5000);
        pEm->Timer0 = 0;
        pEm->Routine_2++;

    case 4:
        Rstart.vx = 600;
        Rstart.vz = 400;
        Rstart.vy = 0;
        if (pEm->Timer0 == 1)
        {
            Esp_call2(ESP_BIT(0x02, ESP_TYPE(5, 1), 0x1000), 0x81, &pParts[11].Workm, &Rstart);
            Snd_se_stad(SE_STAD(SE_BANK_ARMS, 0x00, SE_3D), &G.Player.Pos_x);
        }
        if (pEm->Timer0 == 7)
        {
            G.Stop_flg |= STOP_ESP_FX;
        }
        if (++pEm->Timer0 == 32)
        {
            pEm->Routine_2++;
        }
        break;

    case 5:
        G.Stop_flg &= ~STOP_ESP_FX;
        Esp_kill(3, ESP_TYPE(2, 1), 0);
        Esp_kill2(0x81);
        Cut_change(10);
        Main.Bg_chg_flg = 1;

        Pl_launcher_set(pEm, 3000);
        pEm->Timer0 = 0;
        pEm->Routine_2++;

    case 6:
        Rstart.vx = 600;
        Rstart.vz = 400;
        Rstart.vy = 0;
        if (pEm->Timer0 == 1)
        {
            Esp_call2(ESP_BIT(0x27, ESP_TYPE(2, 1), 0x1000), 0x82, &pParts[11].Workm, &Rstart);
            Snd_se_stad(SE_STAD(SE_BANK_ARMS, 0x00, SE_3D), &G.Player.Pos_x);
        }
        if (++pEm->Timer0 == 10)
        {
            pEm->Routine_2++;
            Esp_kill2(0x82);
            Pad_vib_set0(6, 3);
            Pad_vib_fade_set(0x3C, 0xFA, 0, 0);
        }
        break;

    case 7:
        Esp_kill2(0x82);

        Main.Vloop = 5;
        G.Status_flg |= STAT_QUAKE_LARGE;
        pEm->Be_flg |= KAGE_MASK;
        Rstart.vx = pEm->Pos_x;
        Rstart.vy = -1800;
        Rstart.vz = pEm->Pos_z;
        Esp_call(ESP_BIT(0x03, ESP_TYPE(7, 3), 0x5000), 0, &GsIDMATRIX, &Rstart);

        Snd_se_stad(SE_STAD(SE_BANK_ARMS, 0x0A, SE_3D), &pEm->Pos_x);
        Snd_se_stad(SE_STAD(SE_BANK_ROOM, 0x0F, SE_3D), &pEm->Pos_x);

        Rand = G.Random;

        Esp_kill2(0x90);
        Esp_kill2(0x91);
        Esp_kill2(0x92);
        Esp_kill2(0x93);
        Esp_kill2(0x94);
        Esp_kill2(0x95);
        Esp_kill2(0x96);
        Esp_kill2(0x97);
        Esp_kill2(0x98);
        Esp_kill2(0x99);
        Esp_kill2(0x9A);
        Esp_kill2(0x9B);
        Esp_kill2(0x9C);
        Esp_kill2(0x9D);
        Esp_kill2(0x9E);
        Xa_play(0, 3);
        G.Status_flg |= STAT_XA_VOICE;   // cleared elsewhere when the XA ends; case 8 waits for it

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

    case 8:

        Em2b_parts_fly_move(pEm);

        if (pEm->Timer0++ < 14)
        {
            Rstart.vx = pEm->Pos_x + (SCHAR)Rnd() * 20;
            Rstart.vy = (SCHAR)Rnd() * 20 - 2500;
            Rstart.vz = pEm->Pos_z + (SCHAR)Rnd() * 20;
            Esp_call(ESP_BIT(0x03, ESP_TYPE(7, 3), 0x5000), 0, &GsIDMATRIX, &Rstart);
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

        if (!(G.Status_flg & STAT_XA_VOICE))
        {
            Em_dead_flg_on(pEm);

            G.Player.Pos_x = Bak_pos_x;
            G.Player.Pos_y = 0;
            G.Player.Pos_z = Bak_pos_z;
            G.Player.Cdir_y = Bak_dir_y;
            EF(pEm)->Fire_light_flg = 0; // flame light off
            pEm->Routine_2++;
        } break;

    case 9:
        if (pEm->Sce_free1 == 4)
        {
            Main.Vloop = 2;

            Em2b_parts_fly_end(pEm, EF(pEm)->Bak_x, EF(pEm)->Bak_z);

            pEm->Pos_x = EF(pEm)->Bak_x;
            pEm->Pos_z = EF(pEm)->Bak_z;

            Cut_change(Bak_cut_no);
            G.Stop_flg &= ~STOP_ALL;
            G.Stop_flg &= ~STOP_PAD_LOCK;
            Main.Bg_chg_flg = 1;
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
    SVECTOR Svec;       // effect offset from the root part; case 2 sets vx only every second update, alternating sides, and uses it unset on the others
    register PARTS_W* pParts = pEm->pSin_parts_ptr;     // root part, effect attach point

    Svec.vy = -300;
    Svec.vz = 0;

    switch (pEm->Routine_2)
    {
    case 0:
        pEm->Timer0 = 0;
        pEm->Timer1 = 0;

        Svec.vx = 250;
        Esp_call(ESP_BIT(0x00, ESP_TYPE(6, 0), 0x2300), 0, &pParts->Workm, &Svec);
        Esp_call(ESP_BIT(0x00, ESP_TYPE(6, 0), 0x2300), 0, &pParts->Workm, &Svec);
        Svec.vx = 250;    // the same offset as the first pair
        Esp_call(ESP_BIT(0x00, ESP_TYPE(6, 0), 0x2300), 0x800, &pParts->Workm, &Svec);
        Esp_call(ESP_BIT(0x00, ESP_TYPE(6, 0), 0x2300), 0x800, &pParts->Workm, &Svec);
        pEm->Routine_2++;

    case 1:
        SET_MOVE(pEm, 0, 0, 0);
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x1000));
        pEm->Cdir_y += 0x800;
        Null_pos_set(pEm, Kan, Seq, JOINT_FWD);
        pEm->Cdir_y -= 0x800;

        pEm->Routine_2++;
        break;

    case 2:
        Joint_move(pEm, Kan, Seq, JOINT_LATE(JOINT_FWD, 0x1000));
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
            Esp_call(ESP_BIT(0x00, ESP_TYPE(3, 0), 0x2000), 0, &pParts->Workm, &Svec);
            Esp_call(ESP_BIT(0x00, ESP_TYPE(6, 0), 0x2000), 0, &pParts->Workm, &Svec);
        }
        pEm->Cdir_y += 0x800;
        Null_pos_set(pEm, Kan, Seq, JOINT_FWD);
        pEm->Cdir_y -= 0x800;
    }
}

static VOID Em2b_pl_dm_f(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register ULONG Tmp;     // Joint_move completion result(s) for the current motion step
    register SHORT Dir;     // facing of the attacking enemy, the direction the player is knocked
    register ENEMY_WORK* pEnemy = (ENEMY_WORK*)pEm->pEnemy_ptr;     // the enemy that struck the player
    SVECTOR Svec;           // dust effect offset from the player's part

    Dir = pEnemy->Cdir_y;

    switch (pEm->Routine_2)
    {
    case 0:
        SET_MOVE(pEm, 3, 0, 3);
        Snd_se_stad(SOUND_CORE_PL1, &pEm->Pos_x);
        pEm->Routine_2 = 1;
        pEm->Timer0 = 5;
        pEm->Timer1 = 0;
        pEm->Timer2 = 1;
        pEm->Spd_x = 700;
        pEm->Spd_z = 0;

        pEm->Damage_cnt |= 0x80;
        pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH;
    case 1:
        Add_spdXZ(pEm, Dir);
        if (!pEm->Timer1)
        {
            pEm->Timer1 = Joint_move(pEm, pEm->pSub1_kan_t_ptr, pEm->pSub1_seq_t_ptr, JOINT_LATE(JOINT_FWD, 0x400));

            if (!pEm->Timer1)
            {
                pEm->Timer1 = Joint_move(pEm, pEm->pSub1_kan_t_ptr, pEm->pSub1_seq_t_ptr, JOINT_LATE(JOINT_FWD, 0x400));
            }
        }
        if (!--pEm->Timer0)
        {
            pEm->Routine_2++;
        }
        pEm->Spd_x -= 100;

        if (pEm->Sca_info & 1)
        {
            pEm->Routine_2 = 5;
            pEm->Timer2 = 0;
        }
        break;

    case 2:
        SET_MOVE(pEm, 4, 0, 3);
        pEm->Timer0 = 0;
        pEm->Timer2 = 0;
        Snd_se_stad(SE_STAD(SE_BANK_ROOM, 0x2A, SE_3D), &pEm->Pos_x);
        pEm->Routine_2 = 3;
    case 3:
        Add_spdXZ(pEm, Dir);
        Tmp = Joint_move(pEm, pEm->pSub1_kan_t_ptr, pEm->pSub1_seq_t_ptr, JOINT_LATE(JOINT_FWD, 0x400));

        Tmp += Joint_move(pEm, pEm->pSub1_kan_t_ptr, pEm->pSub1_seq_t_ptr, JOINT_LATE(JOINT_FWD, 0x400));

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

    case 4:
        *(ULONG*)&pEm->Routine_0 = 1;
        pEm->Damage_cnt = 0;
        pEm->Neck_flg &= ~(NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH);
        break;

    case 5:
        SET_MOVE(pEm, 1, 0, 3);
        pEm->Routine_2++;
        Snd_se_stad(SOUND_CORE_PL2, &pEm->Pos_x);
        Snd_se_stad(SE_STAD(SE_BANK_ROOM, 0x29, SE_3D), &pEm->Pos_x);

    case 6:
        Tmp = Joint_move(pEm, pEm->pSub1_kan_t_ptr, pEm->pSub1_seq_t_ptr, JOINT_LATE(JOINT_FWD, 0x400));

        Tmp += Joint_move(pEm, pEm->pSub1_kan_t_ptr, pEm->pSub1_seq_t_ptr, JOINT_LATE(JOINT_FWD, 0x400));

        if (Tmp)
        {
            pEm->Routine_2++;
        }
        break;

    case 7:
        SET_MOVE(pEm, 5, 0, 3);
        pEm->Routine_2++;

        pEm->Timer0 = 0;    // so the first pass of case 8 already goes negative and moves on

    case 8:
        Joint_move(pEm, pEm->pSub1_kan_t_ptr, pEm->pSub1_seq_t_ptr, JOINT_LATE(JOINT_REV, 0x400));

        pEm->Timer0 -= 1 + Gacha_ch() * 5;
        if (pEm->Timer0 < 0)
        {
            pEm->Routine_2 = 9;
        }
        break;

    case 9:
        SET_MOVE(pEm, 2, 0, 3);
        pEm->Routine_2++;
        pEm->Damage_cnt = 0;

    case 10:
        Tmp = Joint_move(pEm, pEm->pSub1_kan_t_ptr, pEm->pSub1_seq_t_ptr, JOINT_LATE(JOINT_FWD, 0x400));

        if (Tmp)
        {
            pEm->Routine_2 = 11;
            SET_MOVE(pEm, 6, 0, 3);
        }
        break;

    case 11:
        Tmp = Joint_move(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, JOINT_LATE(JOINT_REV, 0x400));

        if (!Tmp)
        {
            Tmp = Joint_move(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, JOINT_LATE(JOINT_REV, 0x400));
        }

        if (Tmp)
        {
            pEm->Routine_2 = 4;
        }
    }

    if (*(SCHAR*)&pEm->Timer2)
    {
        Goto00(pEm, pEnemy->Pos_x, pEnemy->Pos_z, 0x20);
    }
}

static VOID Em2b_pl_dm_b(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
    register ULONG Tmp;     // Joint_move completion result(s) for the current motion step
    register SHORT Dir;     // facing of the attacking enemy, the direction the player is knocked
    register ENEMY_WORK* pEnemy = (ENEMY_WORK*)pEm->pEnemy_ptr;     // the enemy that struck the player

    Dir = pEnemy->Cdir_y;

    switch (pEm->Routine_2)
    {
    case 0:
        Snd_se_stad(SOUND_CORE_PL2, &pEm->Pos_x);
        SET_MOVE(pEm, 6, 0, 3);
        pEm->Routine_2 = 1;
        pEm->Timer1 = 10;
        pEm->Timer2 = 1;
        pEm->Spd_x = 300;
        pEm->Spd_z = 0;

        pEm->Damage_cnt |= 0x80;
        pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH;

    case 1:

        Add_spdXZ(pEm, Dir);
        pEm->Routine_2 += Joint_move(pEm, pEm->pSub1_kan_t_ptr, pEm->pSub1_seq_t_ptr, JOINT_LATE(JOINT_FWD, 0x400));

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

    case 2:
        SET_MOVE(pEm, 2, 0, 3);
        pEm->Routine_2++;
        pEm->Timer2 = 0;
        pEm->Damage_cnt = 0;

    case 3:
        Tmp = Joint_move(pEm, pEm->pSub1_kan_t_ptr, pEm->pSub1_seq_t_ptr, JOINT_LATE(JOINT_FWD, 0x400));

        Tmp += Joint_move(pEm, pEm->pSub1_kan_t_ptr, pEm->pSub1_seq_t_ptr, JOINT_LATE(JOINT_FWD, 0x400));

        if (Tmp)
        {
            pEm->Routine_2++;
            SET_MOVE(pEm, 6, 0, 3);
        }
        break;

    case 4:
        Tmp = Joint_move(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, JOINT_LATE(JOINT_REV, 0x400));

        if (!Tmp)
        {
            Tmp = Joint_move(pEm, pEm->pKan_t_ptr, pEm->pSeq_t_ptr, JOINT_LATE(JOINT_REV, 0x400));
        }

        if (Tmp)
        {
            *(ULONG*)&pEm->Routine_0 = 1;
            pEm->Damage_cnt = 0;
            pEm->Neck_flg &= ~(NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH);
        }
    }

    if (*(SCHAR*)&pEm->Timer2)
    {
        Goto01(pEm, Dir, 0x20);
    }
}

static VOID Em2b_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq)
{
}
