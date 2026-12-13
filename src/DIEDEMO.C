/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\DIEDEMO.C
 */

#define EM_SUB_TU_CDIR_CK_ALT_DECL
#define MAIN_TU_ALT_DECL

#include "EM\EM_ID.H"
#include "EM\EM_BE.H"
#include "TYPES.H"
#include "VIDEO.H"
#include <INLINE_C.H>
#include <LIBGS.H>
#include <LIBGTE.H>
#include <STRINGS.H>
#include "DIEDEMO.H"
#include "CD.H"
#include "DIESPR.H"
#include "EM_SUB.H"
#include "ESP.H"
#include "JOINT.H"
#include "MAIN.H"
#include "MONITOR.H"
#include "PAD.H"
#include "ROOM.H"
#include "SND.H"
#include "SUB.H"
#include "MATRIX.H"
#include "FLAG\FLAG_BG_MODE.H"
#include "FLAG\FLAG_STATUS.H"
#include "FLAG\FLAG_STOP.H"
#include "FLAG\FLAG_SYSTEM.H"
#include "SCE\SCE_FADE.H"
#include "SCE\SCE_OM.H"
#include "SCE\SCE_SND.H"

// Die_move_delay wait counts, indexed like Critical_id[]; Die_move_fade_out uses 1 for Ids below EMD_20, 15 for EMD_34 with Type bit 0 clear
static USHORT Die_wait_tbl[16] =
{
    180,      // 0  //
    95,       // 1  //
    10,       // 2  //
    90,       // 3  //
    145,      // 4  //
    145,      // 5  //
    0,        // 6  //
    84,       // 7  //
    81,       // 8  //
    0,        // 9  //
    0,        // 10 //
    90,       // 11 //
    95,       // 12 //
    100,      // 13 //
    10,       // 14 //
    0         // 15 //
};

// camera cut of each killing enemy, indexed like Critical_id[] (fields in CUTINFO order)
static CUTINFO Cutinfo[15] =
{
    { 3000, 8, -5, 2, 600, 2, 1500, -1000, 91, 0, 0, 0 },      // 0  //
    { 3000, 8, -5, 2, 600, 2, 1500, -1000, 91, 0, 0, 35 },     // 1  //
    { 3500, 8, -4, 7, 0, -7, ANGLE_180, -1000, 96, 0, 0, 35 },      // 2  //
    { 3500, 10, 20, 4, 600, -4, 1500, -600, 86, 0, 2, 35 },    // 3  //
    { 3000, 8, 2, 4, 600, -4, 1500, -600, 150, 0, 1, 35 },     // 4  //
    { 3000, 8, 2, 4, 600, -4, 1500, -600, 120, 0, 8, 35 },     // 5  //
    { 3000, 8, 2, 4, 600, -4, 1500, -600, 120, 0, 8, 25 },     // 6  //
    { 3600, 8, 2, 4, 600, -4, 1500, -600, 86, 0, 0, 0 },       // 7  //
    { 3000, -6, 8, 8, 600, -8, 1500, -600, 82, 0, 0, 0 },      // 8  //
    { 4000, 8, -10, 12, 600, 12, 1500, -2000, 75, 0, 0, 0 },   // 9  //
    { 3000, 8, -10, 2, 600, 2, 1500, -600, 83, 0, 0, 35 },     // 10 //
    { 3000, 8, -10, 2, 600, 2, 1500, -600, 81, 0, 0, 35 },     // 11 //
    { 3500, 8, -10, 2, 600, 2, 1500, -600, 81, 0, 0, 0 },      // 12 //
    { 8600, 4, -10, 2, (ANGLE_180 + 100), -2, (ANGLE_180 - 100), 1800, 85, 1, 0, 0 },    // 13 //
    { 3500, 8, -4, 7, 0, -7, ANGLE_180, -1000, 96, 0, 0, 35 }       // 14 //
};

// enemy Id to Cutinfo index; searched from index 14 down, so the 0xFF at index 15 is never compared
static UCHAR Critical_id[16] =
{
    0x00,       // 0  //
    EMD_10,     // 1  //
    EMD_22,     // 2  //
    EMD_20,     // 3  //
    EMD_30,     // 4  //
    EMD_27,     // 5  //
    EMD_2E,     // 6  //
    EMD_33,     // 7  //
    EMD_31,     // 8  //
    EMD_23,     // 9  //
    EMD_2A,     // 10 //
    EMD_2B,     // 11 //
    EMD_34,     // 12 //
    EMD_36,     // 13 //
    EMD_24,     // 14 //
    0xFF        // 15 //
};

// state handlers, indexed by Diedemo.Rno
static VOID (*pDie_move_tbl[7])(VOID) =
{
    Die_move_fade_out,  // state 0 //
    Die_move_delay,     // state 1 //
    Die_move_wait,      // state 2 //
    Die_move_pause,     // state 3 //
    Die_move_main,      // state 4 //
    Die_move_out,       // state 5 //
    Die_move_end,       // state 6 //
};

#include "SPL\SPL_TBL.H"    // position of this include fixes the data order within the object

DIEDEMO Diedemo;    // death demo state
VCUT Dievcut;       // death demo camera cut

VOID Die_demo(VOID)
{
    Diedemo.Rno = 0;
    Diedemo.Ctr = 0;
    for (;;)
    {
        Die_demo_move();
        Task_sleep(1);
    }
}

VOID Die_demo_move(VOID)
{
    (*pDie_move_tbl[Diedemo.Rno])();
}

VOID Die_move_fade_out(VOID)
{
    ULONG sys_flg;          // copy of G.System_flg
    UCHAR Enem_id;          // killing enemy's Id; EMD_39 is looked up as EMD_2E
    SCHAR Id_ctr;           // search index into Critical_id[] and Die_wait_tbl[], starts at 14
    ENEMY_WORK* pEnem;      // killing enemy (G.Player.pEnemy_ptr)

    Diedemo.Free = 0x400;
    Diedemo.Addpos = 0;
    Diedemo.Ctr = 0;
    Diedemo.Free2 = 0;
    Diedemo.Daddpos = 0;
    Diedemo.S_trans_flg = 0;
    Id_ctr = 14;

    if (SysFlag(SYS_DIE_BLOOD))
    {
        pEnem = (ENEMY_WORK*)G.Player.pEnemy_ptr;
        Enem_id = pEnem->Id;
        if ((Enem_id == EMD_34) && ((pEnem->Type & TYPE_34_CHANGED) == 0))
        {
            Id_ctr = 15;
        }
        else if (Enem_id < EMD_20)
        {
            Id_ctr = 1;
        }
        else
        {
            if (Enem_id == EMD_39)
            {
                Enem_id = EMD_2E;
            }
            // search Critical_id from index 14 downwards, falling back to 0
            while (Critical_id[Id_ctr] != Enem_id)
            {
                if (Id_ctr <= 0)
                {
                    break;
                }
                Id_ctr--;
            }
        }
        Diedemo.Wait_ctr = Die_wait_tbl[Id_ctr];
    }

    G.Stop_flg |= STOP_SCE;
    G.Status_flg |= STAT_PL_BUSY | STAT_CAM_LOCK;
    G.Next_cut_no = (UCHAR)G.SaveData.Cut_no;
    if (SysFlag(SYS_TIMER_EXPIRED))
    {
        Xa_play(1, 0);
        G.Status_flg |= STAT_VOICE_OVER;
        Pad_vib_set0(5, 5);
        Pad_vib_set0(5, 15);
        Pad_vib_set0(10, 25);
        Pad_vib_fade_set(40, 200, 250, 5);
    }
    else
    {
        G.Status_flg &= ~STAT_TIMER;
    }

    sys_flg = G.System_flg;
    if ((sys_flg & SYS_JAPAN_VER) != 0)
    {
        if ((sys_flg & SYS_DIE_BLOOD) != 0)
        {
            Diedemo.Rno++;
        }
        else
        {
            Diedemo.Rno += 2;
        }
    }
    else
    {
        Diedemo.Rno += 2;
    }
}

VOID Die_move_delay(VOID)
{
    Diedemo.Wait_ctr--;
    if (Diedemo.Wait_ctr < 0)
    {
        Diedemo.Rno++;
    }
}

VOID Die_move_wait(VOID)
{
    register ULONG Ctr;     // G.pRoom->nOmodel, the loop bound
    register ULONG Ctr2;    // walking index into G.Ob_model

    if ((USHORT)Diedemo.Free < 0x7FFF)
    {
        // ramp: Ctr (speed) += Addpos, Addpos += 24 (SYS_DIE_BLOOD) or 2, Free (fade level) += Ctr
        Diedemo.Ctr += Diedemo.Addpos;
        if (SysFlag(SYS_DIE_BLOOD))
        {
            Diedemo.Addpos += 24;
        }
        else
        {
            Diedemo.Addpos += 2;
        }

        Diedemo.Free2++;   // three-frame phase counter
        if (Diedemo.Free2 < 3)
        {
            G.Stop_flg |= STOP_MASK;
        }
        else
        {
            Diedemo.Free2 = 0;
            G.Stop_flg ^= (STOP_MASK & ~(STOP_PAD | STOP_SCE));
            SndBgmCtr(BGM_MAIN, BGM_STOP);
            SndBgmCtr(BGM_SUB0, BGM_STOP);
            SndBgmCtr(BGM_SUB1, BGM_STOP);
        }

        Diedemo.Free += Diedemo.Ctr;
        if ((USHORT)Diedemo.Free >= 0x7FFF)
        {
            Diedemo.Free = 0x7FFF;
            if (SysFlag(SYS_TIMER_EXPIRED))
            {
                if (StatFlag(STAT_VOICE_OVER))
                {
                    Pad_vib_set1(1, 250, 0);
                    Diedemo.Ctr = 1;
                    Diedemo.Addpos = 0;
                    Diedemo.Free = 0x7FFE;
                }
                else
                {
                    Pad_vib_fade_set(60, 250, 120, 0);
                }
            }
        }
        FadeSet(0, FADE_BLEND_ADD, 0, FADE_MASK_RGB, 3);
        FadeAdjust(0, Diedemo.Free, 255, 255, 255, NULL);
    }
    else
    {
        // fade finished: load the death sprites, then set the cut
        Diedemo.Free2 = 0;
#ifndef LOCALE_JA_JP
        G.Vib_stop_flg = 1;
#endif
        Die_spr_load();
#ifndef LOCALE_JA_JP
        G.Vib_stop_flg = 0;
#endif

        G.System_flg |= SYS_PSP_OFF;
        BgSetMode(BG_MODE_CLEAR, 0, 0, 0);
        if (SysFlag(SYS_TIMER_EXPIRED))
        {
            Esp_kill_all();
        }
        else
        {
            Esp_die();
        }

        G.Player.Be_flg |= SC_AT;
        Ctr = G.pRoom->nOmodel;
        Ctr2 = 0;
        while (Ctr2 < Ctr)
        {
            G.Ob_model[Ctr2].Be_flg |= DISP_OFF;
            Ctr2++;
        }

        // enemy Id EMD_23 and Ob_model[1].pSuper not GsIDMATRIX: show Ob_model[1] again
        if (((CHAR)((ENEMY_WORK*)G.Player.pEnemy_ptr)->Id == EMD_23) && ((MATRIX*)G.Ob_model[1].pSuper != &GsIDMATRIX))
        {
            G.Ob_model[1].Be_flg &= ~DISP_OFF;
        }

        if (SysFlag(SYS_DIE_BLOOD))
        {
            Die_move_set_cut();
        }
        else
        {
            Die_move_set_cut_usual();
        }

        Task_sleep(1);
        Diedemo.Ctr = 0;

        Diedemo.Rno = (USHORT)(Diedemo.Rno + (SysFlag(SYS_DIE_BLOOD) ? 1 : 2));
        G.Stop_flg &= ~(STOP_MASK & ~(STOP_PAD | STOP_SCE));
        if ((Diedemo.Free2 & 1) == 0)
        {
            G.Stop_flg |= STOP_SPL;
        }
        else
        {
            G.Stop_flg |= STOP_PL;
        }
        // 62532 is -3004 as SHORT; this file passes Add as INT (MAIN_TU_ALT_DECL)
        FadeSet(0, FADE_BLEND_ADD, 62532, FADE_MASK_RGB, 3);
    }
}

VOID Die_move_set_cut(VOID)
{
    register MATRIX* pMx;      // world matrix of the look-at part (player or enemy)
    register CUTINFO* pCut;    // Cutinfo[] row of the killing enemy
    register UCHAR Enem_id;    // killing enemy's Id; EMD_34 with Type bit 0 clear is looked up as EMD_33, EMD_39 as EMD_2E
    register SCHAR Id_ctr;     // search index into Critical_id[], starts at 14

    Diedemo.Ctr = 0;
    Diedemo.Prad = 0;
    Id_ctr = 14;

    Enem_id = ((ENEMY_WORK*)G.Player.pEnemy_ptr)->Id;
    if (Enem_id == EMD_34)
    {
        if ((((ENEMY_WORK*)G.Player.pEnemy_ptr)->Type & TYPE_34_CHANGED) == 0)
        {
            Enem_id = EMD_33;
        }
    }
    if (Enem_id == EMD_39)
    {
        Enem_id = EMD_2E;
    }

    // search Critical_id from index 14 downwards, falling back to 0
    while (Critical_id[Id_ctr] != Enem_id && Id_ctr > 0)
    {
        Id_ctr--;
    }

    pCut = &Cutinfo[Id_ctr];
    Diedemo.pCutinfo = pCut;
    Diedemo.Radius = pCut->Radius;
    Diedemo.P_radius = pCut->P_radius;
    Diedemo.Theta = G.Player.Cdir_y;
    Diedemo.Theta &= ANGLE_MASK;

    if (Cdir_ck((ENEMY_WORK*)&G.Player, (ENEMY_WORK*)G.Player.pEnemy_ptr))
    {
        Diedemo.Theta += pCut->P_theta;
        Diedemo.Prad = pCut->Prad;
    }
    else
    {
        Diedemo.Theta += pCut->M_theta;
        Diedemo.Prad = pCut->Mrad;
    }

    // R_obj other than 0 or 1 leaves the look-at matrix unset
    switch (pCut->R_obj)
    {
    case 0:
        if ((Diedemo.Free2 & 1) == 0)
        {
            pMx = &G.Player.pSin_parts_ptr[pCut->R_ptr].Workm;
        }
        else
        {
            pMx = &G.pEnemy[1]->pSin_parts_ptr[pCut->R_ptr].Workm;
        }
        break;
    case 1:
        pMx = &((ENEMY_WORK*)G.Player.pEnemy_ptr)->pSin_parts_ptr[pCut->R_ptr].Workm;
        break;
    }

    Diedemo.Rcut.View_p[1] = pMx->t[1] + pCut->P_viewp;
    Diedemo.Addpos = pCut->Addpos;
    Diedemo.Daddpos = 0;
    Diedemo.Rcut.View_r[0] = pMx->t[0];
    Diedemo.Rcut.View_r[2] = pMx->t[2];
    Diedemo.Rcut.View_r[1] = pMx->t[1] - 300;

    Die_vcut_set();
    Die_enemy_set();
    Die_light_set();
    Spiral_move();
}

VOID Die_move_set_cut_usual(VOID)
{
    register MATRIX* pMx;      // world matrix of the player's first part (look-at)

    Diedemo.Ctr = 0;

    Diedemo.Radius = 3000;
    Diedemo.P_radius = 0;
    Diedemo.Addpos = 8;
    Diedemo.Daddpos = 1;
    Diedemo.Prad = 0x10;

    Diedemo.Theta = G.Player.Cdir_y;
    Diedemo.pCutinfo = Cutinfo;

    pMx = &G.Player.pSin_parts_ptr->Workm;

    Diedemo.Rcut.View_p[1] = pMx->t[1] - 1000;

    Diedemo.Rcut.View_r[0] = pMx->t[0];
    Diedemo.Rcut.View_r[2] = pMx->t[2];
    Diedemo.Rcut.View_r[1] = pMx->t[1] - 300;

    Die_vcut_set();
    Die_enemy_set();
    Die_light_set();
    Spiral_move();
}

VOID Die_enemy_set(VOID)
{
    register ENEMY_WORK* pEm;      // enemy being tested
    register ENEMY_WORK** ppEm;    // walks G.pEnemy up to G.ppEnemy_end

    if (SysFlag(SYS_TIMER_EXPIRED))
    {
        ppEm = G.pEnemy + 1;
        if (G.ppEnemy_end != G.pEnemy + 1)
        {
            do
            {
                pEm = *ppEm;
                if ((pEm->Be_flg & EM_BE_ENABLED) != 0)
                {
                    pEm->Be_flg |= DISP_OFF;
                }
                ppEm++;
            } while (ppEm != G.ppEnemy_end);
        }
        G.Player.Be_flg |= DISP_OFF;
        return;
    }
    ppEm = G.pEnemy + 1;
    if (G.ppEnemy_end != G.pEnemy + 1)
    {
        do
        {
            pEm = *ppEm;
            if ((pEm->Be_flg & EM_BE_ENABLED) != 0)
            {
                if ((pEm->Type & (EM_TYPE_STOP_FLG | EM_TYPE_SCE_FLG | EM_TYPE_AUTO_FLG)) != 0)
                {
                    pEm->Be_flg |= DISP_OFF;
                }
                else if ((Diedemo.Free2 & 1) == 0)
                {
                    // both distance tests share one SC_AT block (near_set)
                    if (SquareRoot0(((&G.Player)->Pos_x - pEm->Pos_x) * ((&G.Player)->Pos_x - pEm->Pos_x) +
                                    ((&G.Player)->Pos_z - pEm->Pos_z) * ((&G.Player)->Pos_z - pEm->Pos_z)) < 0x1C21)
                    {
                        goto near_set;
                    }
                    if (pEm->Id != EMD_29)
                    {
                        pEm->Be_flg |= DISP_OFF;
                    }
                }
                else
                {
                    if (SquareRoot0((G.pEnemy[1]->Pos_x - pEm->Pos_x) * (G.pEnemy[1]->Pos_x - pEm->Pos_x) +
                                    (G.pEnemy[1]->Pos_z - pEm->Pos_z) * (G.pEnemy[1]->Pos_z - pEm->Pos_z)) >= 0x1C21)
                    {
                        if (pEm->Id != EMD_29)
                        {
                            pEm->Be_flg |= DISP_OFF;
                        }
                    }
                    else
                    {
near_set:
                        pEm->Be_flg |= SC_AT;
                    }
                }
            }
            ppEm++;
        } while (ppEm != G.ppEnemy_end);
    }
    if ((Diedemo.Free2 & 1) == 0)
    {
        *G.Player.pEnemy_ptr = *G.Player.pEnemy_ptr & 0xFFF7FFFF;
        *G.Player.pEnemy_ptr = *G.Player.pEnemy_ptr | 8;
    }
    else
    {
        *G.pEnemy[1]->pEnemy_ptr = *G.pEnemy[1]->pEnemy_ptr & 0xFFF7FFFF;
        *G.pEnemy[1]->pEnemy_ptr = *G.pEnemy[1]->pEnemy_ptr | 8;
        G.Player.Be_flg |= DISP_OFF;
        G.pEnemy[1]->Be_flg &= ~DISP_OFF;
    }
}

VOID Die_light_set(VOID)
{
    PARTS_W* pPlayerParts;      // player's first part
    SHORT Cut_idx;              // current camera cut number
    LIGHT_CUT_DATA* pLc;        // the room's light table (pRoom->pLight)
    LONG Z_pos;                 // z of light 2, from Diedemo.Rcut.View_r[2]
    LONG Z_pos2;                // z of light 0, from pPlayerParts->Workm
    LIGHT_CUT_DATA* pCut;       // light entry of this cut (pLc[Cut_idx])

    Cut_idx = G.SaveData.Cut_no;
    pPlayerParts = G.Player.pSin_parts_ptr;
    pLc = (G.pRoom)->pLight;
    pCut = &pLc[Cut_idx];

    pCut->Pos[2][0] = (SHORT)Diedemo.Rcut.View_r[0] + 500;
    pCut->Pos[2][1] = (SHORT)Diedemo.Rcut.View_r[1] + 3000;
    Z_pos = Diedemo.Rcut.View_r[2];
    pCut->Col[2][0] = 0x84;
    pCut->Col[2][1] = 0x84;
    pCut->Col[2][2] = 0x84;
    pCut->L[2] = 8000;
    pCut->Pos[2][2] = (SHORT)Z_pos + 500;

    pCut->Pos[0][0] = (SHORT)(pPlayerParts->Workm).t[0];
    pCut->Pos[0][1] = (SHORT)(pPlayerParts->Workm).t[1] - 300;
    Z_pos2 = (pPlayerParts->Workm).t[2];
    pCut->Col[0][0] = 120;
    pCut->Col[0][1] = 120;
    pCut->Col[0][2] = 120;
    pCut->L[0] = 4000;
    pCut->Mode[0] = 0;
    pCut->Col[1][0] = 0;
    pCut->Col[1][1] = 0;
    pCut->Col[1][2] = 0;
    pCut->Pos[0][2] = (SHORT)Z_pos2;
}

VOID Die_vcut_set(VOID)
{
    VCUT* pVcut = &Dievcut;
    SHORT i;            // corner index (0-3)

    if (SysFlag(SYS_JAPAN_VER))
    {
        pVcut->Xz[0][0] = -1;
        pVcut->Xz[0][1] = 1;
        pVcut->Xz[1][0] = -1;
        pVcut->Xz[1][1] = -1;
        pVcut->Xz[2][0] = 1;
        pVcut->Xz[2][1] = 1;
        pVcut->Xz[3][0] = 1;
        pVcut->Xz[3][1] = -1;
    }
    else
    {
        for (i = 0; i < 4; i++)
        {
            pVcut->Xz[i][0] = 0;
            pVcut->Xz[i][1] = 0;
        }
    }
    G.Cccut = pVcut;
}

VOID Die_move_pause(VOID)
{
    if (Cd.Cd_rtn_no == CD_RTN_DONE && Diedemo.S_trans_flg == 0)
    {
        Die_snd_trans(0xC68);
        Diedemo.S_trans_flg = 1;
    }
    Spiral_move();
    Diedemo.Ctr++;
    if ((INT)(USHORT)Diedemo.pCutinfo->Wait_ctr < (INT)Diedemo.Ctr)
    {
        Diedemo.P_radius = 0;
        Diedemo.Prad = 0;
        Diedemo.Addpos = 0;
        Diedemo.Ctr = 0;
        Diedemo.Rno++;
    }
}

VOID Die_move_main(VOID)
{
    SHORT Cut_idx;          // current camera cut number
    LIGHT_CUT_DATA* pCut;   // light entry of this cut

    Cut_idx = G.SaveData.Cut_no;
    pCut = &G.pRoom->pLight[Cut_idx];
    if (SysFlag(SYS_DIE_BLOOD))
    {
        if (Diedemo.Ctr >= 6 && Diedemo.Ctr < 10)
        {
            pCut->Col[2][0] = 0xFF;
            pCut->Col[2][1] = 0;
            pCut->Col[2][2] = 0;
            pCut->L[2] = 20000;
        }
        else if (Diedemo.Ctr >= 10 && Diedemo.Ctr < 21)
        {
            pCut->Col[2][0] -= 12;
            pCut->Col[2][1] += 0x0D;
            pCut->Col[2][2] += 0x0D;
            pCut->L[2] -= 0x4B0;
        }
    }
    if (Diedemo.Ctr == 0)
    {
        while (Cd.Cd_rtn_no != CD_RTN_DONE)
        {
            Task_sleep(1);
        }
        if (SysFlag(SYS_DIE_BLOOD) && Diedemo.S_trans_flg == 0)
        {
            Die_snd_trans(0xC68);
            Diedemo.S_trans_flg = 1;
        }
        Die_spr_init();
    }
    Die_spr_move();
    Spiral_move();
    Diedemo.Ctr++;
    if (Diedemo.Ctr == 0xAA)
    {
        Diedemo.Addpos = 10;
        Diedemo.Daddpos = 2;
        Diedemo.Prad = 0x10;
        Diedemo.Ctr = 0;
        Diedemo.Rno++;
    }
    pDiespr->Free = 1;
    pCut->Col[0][0] = 60;
    pCut->Col[0][1] = 60;
    pCut->Col[0][2] = 60;
}

VOID Die_move_out(VOID)
{
    SHORT Cut_idx;          // current camera cut number
    USHORT L_cur;           // light 0 intensity before this frame's step
    USHORT L_new;           // light 0 intensity after this frame's step
    LIGHT_CUT_DATA* pCut;   // light entry of this cut

    Cut_idx = G.SaveData.Cut_no;
    pCut = &G.pRoom->pLight[Cut_idx];
    Die_spr_move();
    Spiral_move();
    Diedemo.Ctr++;
    if (Diedemo.Ctr == 0x6E)
    {
        FadeSet(0, FADE_BLEND_SUB, 512, FADE_MASK_RGB, 3);
    }
    if (Diedemo.Ctr > 0xA2)
    {
        Diedemo.Rno++;
    }
    pCut->Col[0][0] = (pCut->Col[0][0] != 0) ? (pCut->Col[0][0] - 1) : 0;
    pCut->Col[0][1] = (pCut->Col[0][1] != 0) ? (pCut->Col[0][1] - 1) : 0;
    pCut->Col[0][2] = (pCut->Col[0][2] != 0) ? (pCut->Col[0][2] - 1) : 0;
    L_cur = pCut->L[0];
    L_new = (L_cur > 100) ? (L_cur - 100) : L_cur;
    pCut->L[0] = L_new;
}

VOID Die_move_end(VOID)
{
    Diedemo.Rno = 0;
    G.System_flg &= ~SYS_DIE_BLOOD;
    G.System_flg &= ~SYS_PSP_OFF;
    G.System_flg &= ~SYS_IN_GAME;
    Snd_sys_init2();
    Task_exit();
}

VOID Spiral_move(VOID)
{
    INT Trig_val;           // rcos(Theta) for the x orbit, then rsin(Theta) for the z orbit
    INT View_y;             // View_r[1] + 300; View_r[1] is eased toward target y - 300
    LONG Mx_z;              // target's world z, read before Theta advances
    MATRIX* pMx;            // world matrix of the look-at part (player or enemy)
    DIEDEMO* pDiedemo;
    RCUT* pRcut;

    pDiedemo = &Diedemo;
    pRcut = &pDiedemo->Rcut;
    pDiedemo->Radius -= pDiedemo->P_radius;
    switch (Diedemo.pCutinfo->R_obj)
    {
    case 0:
        if ((Diedemo.Free2 & 1) == 0)
        {
            pMx = &G.Player.pSin_parts_ptr[Diedemo.pCutinfo->R_ptr].Workm;
        }
        else
        {
            pMx = &G.pEnemy[1]->pSin_parts_ptr[Diedemo.pCutinfo->R_ptr].Workm;
        }
        break;
    case 1:
        pMx = &((ENEMY_WORK*)G.Player.pEnemy_ptr)->pSin_parts_ptr[Diedemo.pCutinfo->R_ptr].Workm;
        break;
    }

    pRcut->View_p[1] -= pDiedemo->Addpos;
    pDiedemo->Addpos += pDiedemo->Daddpos;

    Trig_val = rcos((INT)(SHORT)pDiedemo->Theta);
    pRcut->View_p[0] = pMx->t[0] + (pDiedemo->Radius * Trig_val >> 0xC);

    Trig_val = rsin((INT)(SHORT)pDiedemo->Theta);
    Mx_z = pMx->t[2];
    pDiedemo->Theta = (pDiedemo->Theta - pDiedemo->Prad) & ANGLE_MASK;
    pRcut->View_p[2] = Mx_z - (pDiedemo->Radius * Trig_val >> 0xC);

    pRcut->View_r[0] = pRcut->View_r[0] + (pMx->t[0] - pRcut->View_r[0]) / 0x1E;
    pRcut->View_r[2] = pRcut->View_r[2] + (pMx->t[2] - pRcut->View_r[2]) / 0x1E;
    View_y = pRcut->View_r[1] + 300;
    pRcut->View_r[1] = pRcut->View_r[1] + (pMx->t[1] - View_y) / 5;

    Set_view(pRcut->View_p, pRcut->View_r);
    SetGeomScreen(PROJ_DEF);
    gte_SetRotMatrix((MATRIX*)&GsWSMATRIX);
    gte_SetTransMatrix((MATRIX*)&GsWSMATRIX);
}
