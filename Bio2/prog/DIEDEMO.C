/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\DIEDEMO.C
 */

#include "DEF\TYPES.H"
#include "MONITOR.H"
#include "CD.H"
#include "ROOM.H"
#include <INLINE_C.H>
#include <LIBGPU.H>
#include <LIBGS.H>
#include <LIBGTE.H>
#include <STRINGS.H>
#include "DIEDEMO.H"
#include "DIESPR.H"
#include "EM_SUB.H"
#include "ESP.H"
#include "JOINT.H"
#include "MAIN.H"
#include "SCE1.H"
#include "SND.H"
#include "SUB.H"
#include "DEF\FLAG.H"

// wait count table, indexed by the Critical_id index found by Die_move_fade_out
// (0..14; 1 for enemy Ids below 32), or 15 for enemy Id 52 with Type bit 0 clear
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

// cut info table: 15 entries (fields: Radius, P_radius, Addpos, Prad, P_theta, Mrad,
// M_theta, P_viewp, Wait_ctr, R_obj, R_ptr, Free)
static CUTINFO Cutinfo[15] =
{
    { 3000, 8, -5, 2, 600, 2, 1500, -1000, 91, 0, 0, 0 },      // 0  //
    { 3000, 8, -5, 2, 600, 2, 1500, -1000, 91, 0, 0, 35 },     // 1  //
    { 3500, 8, -4, 7, 0, -7, 2048, -1000, 96, 0, 0, 35 },      // 2  //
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
    { 8600, 4, -10, 2, 2148, -2, 1948, 1800, 85, 1, 0, 0 },    // 13 //
    { 3500, 8, -4, 7, 0, -7, 2048, -1000, 96, 0, 0, 35 }       // 14 //
};

// enemy Id to Cutinfo index; searched from index 14 down, so the 0xFF at index 15 is never compared
static UCHAR Critical_id[16] =
{
    0x00,     // 0  //
    0x10,     // 1  //
    0x22,     // 2  //
    0x20,     // 3  //
    0x30,     // 4  //
    0x27,     // 5  //
    0x2E,     // 6  //
    0x33,     // 7  //
    0x31,     // 8  //
    0x23,     // 9  //
    0x2A,     // 10 //
    0x2B,     // 11 //
    0x34,     // 12 //
    0x36,     // 13 //
    0x24,     // 14 //
    0xFF      // 15 //
};

// state handlers; Diedemo.Rno indexes this table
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

#include "SPL_TBL.H"  // static sub-player tables: no code here reads them, but they are part of this object's data

// death demo camera / state work; Spiral_move addresses it through a single
// base pointer (one Diedemo object, one Diedemo.Rcut sub-object)
static DIEDEMO Diedemo;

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

static VCUT Dievcut;  // death vcut data

VOID Die_demo_move(VOID)
{
    (*pDie_move_tbl[Diedemo.Rno])();
}

// MAIN.H's prototype for Fade_set takes a signed short second parameter, which narrows a
// literal like 0xF444 before the call; calling through this old-style, prototype-less
// function-pointer cast reaches Fade_set without that conversion
#define Fade_set ((VOID (*)())Fade_set)

VOID Die_move_fade_out(VOID)
{
    ULONG sys_flg;          // snapshot of G.System_flg
    UCHAR Enem_id;          // killing enemy's Id; 57 is looked up as 46
    SCHAR Id_ctr;           // search cursor into Critical_id[]/Die_wait_tbl[], starts at 14
    ENEMY_WORK* pEnem;      // killing enemy (G.Player.pEnemy_ptr)

    Diedemo.Free = 0x400;
    Diedemo.Addpos = 0;
    Diedemo.Ctr = 0;
    Diedemo.Free2 = 0;
    Diedemo.Daddpos = 0;
    Diedemo.S_trans_flg = 0;
    Id_ctr = 14;

    if ((G.System_flg & SYS_DIE_BLOOD) != 0)
    {
        pEnem = (ENEMY_WORK*)G.Player.pEnemy_ptr;
        Enem_id = pEnem->Id;
        if ((Enem_id == 52) && ((pEnem->Type & 1) == 0))
        {
            Id_ctr = 15;
        }
        else if (Enem_id < 32)
        {
            Id_ctr = 1;
        }
        else
        {
            if (Enem_id == 57)
            {
                Enem_id = 46;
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

    G.Stop_flg |= 0x02000000;
    G.Status_flg |= STAT_PL_BUSY | STAT_CAM_LOCK;
    G.Next_cut_no = (UCHAR)G.SaveData.Cut_no;
    if ((G.System_flg & SYS_TIMER_EXPIRED) != 0)
    {
        Xa_play(1, 0);
        G.Status_flg |= STAT_XA_VOICE;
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
    if ((sys_flg & SYS_ALT_DEATH_FX) != 0)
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
        if (G.System_flg & SYS_DIE_BLOOD)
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
            G.Stop_flg |= 0xFF000000;
        }
        else
        {
            Diedemo.Free2 = 0;
            G.Stop_flg ^= 0xFC000000;
            Snd_bgm_ctr(0x02000000);
            Snd_bgm_ctr(0x12000000);
            Snd_bgm_ctr(0x22000000);
        }

        Diedemo.Free += Diedemo.Ctr;
        if ((USHORT)Diedemo.Free >= 0x7FFF)
        {
            Diedemo.Free = 0x7FFF;
            if (G.System_flg & SYS_TIMER_EXPIRED)
            {
                if (G.Status_flg & STAT_XA_VOICE)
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
        Fade_set(0x100, 0, 7, 3);
        Fade_adjust(0, Diedemo.Free, 0x00FFFFFF, NULL);
    }
    else
    {
        // fade finished: load the death sprites, then set the cut
        Diedemo.Free2 = 0;
        G.Dummy8_3[0] = 1;
        Die_spr_load();
        G.Dummy8_3[0] = 0;

        G.System_flg |= SYS_PSP_TRANS;
        Bg_set_mode(2, 0);
        if (G.System_flg & SYS_TIMER_EXPIRED)
        {
            Esp_kill_all();
        }
        else
        {
            Esp_die();
        }

        G.Player.Be_flg |= 0x00000008;
        Ctr = G.pRoom->nOmodel;
        Ctr2 = 0;
        while (Ctr2 < Ctr)
        {
            G.Ob_model[Ctr2].Be_flg |= 0x80000;
            Ctr2++;
        }

        // clear Be_flg 0x80000 on Ob_model[1] when the enemy Id is 35 and
        // Ob_model[1].pSuper is not GsIDMATRIX
        if (((CHAR)((ENEMY_WORK*)G.Player.pEnemy_ptr)->Id == 35) && ((MATRIX*)G.Ob_model[1].pSuper != &GsIDMATRIX))
        {
            G.Ob_model[1].Be_flg &= 0xFFF7FFFF;
        }

        if (G.System_flg & SYS_DIE_BLOOD)
        {
            Die_move_set_cut();
        }
        else
        {
            Die_move_set_cut_usual();
        }

        Task_sleep(1);
        Diedemo.Ctr = 0;

        Diedemo.Rno = (USHORT)(Diedemo.Rno + ((G.System_flg & SYS_DIE_BLOOD) ? 1 : 2));
        G.Stop_flg &= 0x03FFFFFF;
        if ((Diedemo.Free2 & 1) == 0)
        {
            G.Stop_flg |= 0x40000000;
        }
        else
        {
            G.Stop_flg |= 0x80000000;
        }
        Fade_set(0x100, 0xF444, 7, 3);
    }
}

// callers use the full word Cdir_ck returns; EM_SUB.H declares a UCHAR
// result, which would add a byte mask, so this reaches Cdir_ck through an
// old-style, prototype-less function-pointer cast instead
#define Cdir_ck ((LONG (*)())Cdir_ck)

VOID Die_move_set_cut(VOID)
{
    register MATRIX* pMx;      // camera look-at target's world matrix (player or enemy part)
    register CUTINFO* pCut;    // chosen Cutinfo[] row for this killing enemy
    register UCHAR Enem_id;    // killing enemy's Id; 52 with Type bit 0 clear is looked up as 51, 57 as 46
    register SCHAR Id_ctr;     // search cursor into Critical_id[], starts at 14

    Diedemo.Ctr = 0;
    Diedemo.Prad = 0;
    Id_ctr = 14;

    Enem_id = ((ENEMY_WORK*)G.Player.pEnemy_ptr)->Id;
    if (Enem_id == 52)
    {
        if ((((ENEMY_WORK*)G.Player.pEnemy_ptr)->Type & 1) == 0)
        {
            Enem_id = 51;
        }
    }
    if (Enem_id == 57)
    {
        Enem_id = 46;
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
    Diedemo.Theta &= 0xFFF;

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
    register MATRIX* pMx;      // camera look-at target's world matrix (player's root part)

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
    register ENEMY_WORK* pEm;      // enemy slot being tested against the player distance
    register ENEMY_WORK** ppEm;    // walks G.pEnemy up to G.ppEnemy_end

    if ((G.System_flg & SYS_TIMER_EXPIRED) != 0)
    {
        ppEm = G.pEnemy + 1;
        if (G.ppEnemy_end != G.pEnemy + 1)
        {
            do
            {
                pEm = *ppEm;
                if ((pEm->Be_flg & 1) != 0)
                {
                    pEm->Be_flg |= 0x80000;
                }
                ppEm++;
            } while (ppEm != G.ppEnemy_end);
        }
        G.Player.Be_flg |= 0x80000;
        return;
    }
    ppEm = G.pEnemy + 1;
    if (G.ppEnemy_end != G.pEnemy + 1)
    {
        do
        {
            pEm = *ppEm;
            if ((pEm->Be_flg & 1) != 0)
            {
                if ((pEm->Type & 0xC400) != 0)
                {
                    pEm->Be_flg |= 0x80000;
                }
                else if ((Diedemo.Free2 & 1) == 0)
                {
                    // both distance tests share one Be_flg |= 8 block (near_set)
                    if (SquareRoot0(((&G.Player)->Pos_x - pEm->Pos_x) * ((&G.Player)->Pos_x - pEm->Pos_x) +
                                    ((&G.Player)->Pos_z - pEm->Pos_z) * ((&G.Player)->Pos_z - pEm->Pos_z)) < 0x1C21)
                    {
                        goto near_set;
                    }
                    if (pEm->Id != 41)
                    {
                        pEm->Be_flg |= 0x80000;
                    }
                }
                else
                {
                    if (SquareRoot0((G.pEnemy[1]->Pos_x - pEm->Pos_x) * (G.pEnemy[1]->Pos_x - pEm->Pos_x) +
                                    (G.pEnemy[1]->Pos_z - pEm->Pos_z) * (G.pEnemy[1]->Pos_z - pEm->Pos_z)) >= 0x1C21)
                    {
                        if (pEm->Id != 41)
                        {
                            pEm->Be_flg |= 0x80000;
                        }
                    }
                    else
                    {
near_set:
                        pEm->Be_flg |= 8;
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
        G.Player.Be_flg |= 0x80000;
        G.pEnemy[1]->Be_flg &= 0xFFF7FFFF;
    }
}

VOID Die_light_set(VOID)
{
    PARTS_W* pPlayerParts;      // player's root part (Workm for the player-tracking light)
    SHORT Cut_idx;              // current room-cut light-table index
    LIGHT_CUT_DATA* pLc;        // this room's light table (pRoom->pLight)
    LONG Z_pos;                 // camera-light's world z, from Diedemo.Rcut.View_r[2]
    LONG Z_pos2;                // player-light's world z, from pPlayerParts->Workm
    LIGHT_CUT_DATA* pCut;       // this cut's light entry (pLc[Cut_idx])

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
    // corner i (0-3) is the x/z pair Dievcut.Xz[i][0], Dievcut.Xz[i][1]
    VCUT* pVcut = &Dievcut; // death-demo camera cut table being filled
    SHORT i;            // camera cut corner index

    if ((G.System_flg & SYS_ALT_DEATH_FX) != 0)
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
    if (Cd.Cd_rtn_no == 0 && Diedemo.S_trans_flg == 0)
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

// tentative declaration of the static pDiespr that DIESPR.C defines and Die_spr_init sets;
// def/DIE.C compiles both files as one unit, so Die_move_main reads that pointer directly
static DIESPR* pDiespr;

VOID Die_move_main(VOID)
{
    SHORT Cut_idx;      // current camera cut number, indexes the room light table
    LIGHT_CUT_DATA* pCut; // light data for the current camera cut

    Cut_idx = G.SaveData.Cut_no;
    pCut = &G.pRoom->pLight[Cut_idx];
    if ((G.System_flg & SYS_DIE_BLOOD) != 0)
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
        while (Cd.Cd_rtn_no != 0)
        {
            Task_sleep(1);
        }
        if ((G.System_flg & SYS_DIE_BLOOD) != 0 && Diedemo.S_trans_flg == 0)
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
    SHORT Cut_idx;      // current camera cut number, indexes the room light table
    USHORT L_cur;       // light 0 intensity before this frame's fade step
    USHORT L_new;       // light 0 intensity after this frame's fade step
    LIGHT_CUT_DATA* pCut; // light data for the current camera cut

    Cut_idx = G.SaveData.Cut_no;
    pCut = &G.pRoom->pLight[Cut_idx];
    Die_spr_move();
    Spiral_move();
    Diedemo.Ctr++;
    if (Diedemo.Ctr == 0x6E)
    {
        Fade_set(0x200, 0x200, 7, 3);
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
    G.System_flg &= ~SYS_PSP_TRANS;
    G.System_flg &= ~SYS_IN_GAME;
    Snd_sys_init2();
    Task_exit();
}

VOID Spiral_move(VOID)
{
    INT Trig_val;           // reused: rcos(Theta) for the x orbit, then rsin(Theta) for the z orbit
    INT View_y;             // View_r[1] + 300; View_r[1] is eased toward target y - 300
    LONG Mx_z;              // target's world z, snapshotted before Theta advances
    MATRIX* pMx;            // camera look-at target's world matrix (player or enemy part)
    DIEDEMO* pDiedemo;      // local alias for &Diedemo
    RCUT* pRcut;            // local alias for &Diedemo.Rcut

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
    pDiedemo->Theta = (pDiedemo->Theta - pDiedemo->Prad) & 0xFFF;
    pRcut->View_p[2] = Mx_z - (pDiedemo->Radius * Trig_val >> 0xC);

    pRcut->View_r[0] = pRcut->View_r[0] + (pMx->t[0] - pRcut->View_r[0]) / 0x1E;
    pRcut->View_r[2] = pRcut->View_r[2] + (pMx->t[2] - pRcut->View_r[2]) / 0x1E;
    View_y = pRcut->View_r[1] + 300;
    pRcut->View_r[1] = pRcut->View_r[1] + (pMx->t[1] - View_y) / 5;

    Set_view(pRcut->View_p, pRcut->View_r);
    SetGeomScreen(0xD0);
    gte_SetRotMatrix((MATRIX*)&GsWSMATRIX);
    gte_SetTransMatrix((MATRIX*)&GsWSMATRIX);
}
