/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\TITLE.C
 */

#define _TITLE_C_

#include "DEF\TYPES.H"
#include <LIBETC.H>
#include <LIBGPU.H>
#include <LIBGTE.H>
#include "TITLE.H"
#include "CD.H"
#include "EM_SET.H"
#include "EM_SUB.H"
#include "ESP.H"
#include "GAME.H"
#include "MAIN.H"
#include "MOJIDISP.H"
#include "MONITOR.H"
#include "MOVIE.H"
#include "PAD.H"
#include "PLAYER.H"
#include "ROOM.H"
#include "SCE0.H"
#include "SLD.H"
#include "SND.H"
#include "SPL.H"
#include "STATUS.H"
#include "SUB.H"
#include "DEF\FILECODE.H"
#include "DEF\FLAG.H"
#include "DEF\ITEM.H"
#include "DEF\MEM_MAP.H"
#include "DEF\PAD_DEF.H"
#include "DEF\SPL_TBL.H"

#include "DEF\CARD_HEAD.H"

#include "DEF\MSG_TITLE.H"

// first Title_prim cell (Moji_work_tbl index) of each sprite group, and the group sizes
//   MOJI_GAME_MODE_NUM  number of game mode menu entries
//   CELL_GAME_MODE      game mode menu, MOJI_GAME_MODE_NUM entries of 2 cells
//   CELL_SOUND          sound menu, 3 entries of 2 cells
//   CELL_SAMPLE         sprite drawn by Moji_Sample
//   CELL_SPY_SEL        spy mode menu, 2 entries of 2 cells
//   CELL_LICENSE        sprite drawn by Moji_License
//   CELL_LOGO           spy mode logo, 4 cells then the one Title_logo_disp fades separately
//   CELL_BG             title background strip, 3 cells
//   CELL_BG_FADE        title overlay faded in by Title_bg_disp, 4 cells
//   CELL_EX_MENU        extra battle menu, 4 entries of 2 cells
//   CELL_EX_SLIDE       extra battle sliding sprites, 4 cells
//   CELL_EX_MODE        extra battle sub-menu, 3 options of 2 cells
//   CELL_EX_START       extra battle sub-menu second row, 2 cells
//   CELL_NUM            number of cells
#define CELL_GAME_MODE      14
#ifdef LOCALE_JA_JP
#define MOJI_GAME_MODE_NUM  3
#define CELL_SOUND          20
#define CELL_SAMPLE         26
#define CELL_SPY_SEL        27
#define CELL_LICENSE        31
#define CELL_LOGO           32
#define CELL_BG             37
#define CELL_BG_FADE        40
#define CELL_EX_MENU        44
#define CELL_EX_SLIDE       52
#define CELL_EX_MODE        56
#define CELL_EX_START       62
#define CELL_NUM            64
#else
#define MOJI_GAME_MODE_NUM  2
#define CELL_SOUND          18
#define CELL_SAMPLE         24
#define CELL_SPY_SEL        25
#define CELL_LICENSE        29
#define CELL_LOGO           30
#define CELL_BG             35
#define CELL_BG_FADE        38
#define CELL_EX_MENU        42
#define CELL_EX_SLIDE       50
#define CELL_EX_MODE        54
#define CELL_EX_START       60
#define CELL_NUM            62
#endif

// core sound bank of the title screen
#ifdef LOCALE_JA_JP
#define TITLE_CORE_BANK     16
#else
#define TITLE_CORE_BANK     17
#endif

// dispatch table of the extra-mode sub-routines: Title_ex_main indexes it by Ti.Sub_rtn0, and
// Ex_rtn1 indexes entries 2-3 by Ti.Sub_rtn1
static CODE_PTR Title_ex_tbl[4] =
{
    Ex_fade,       // 0 //
    Ex_rtn1,       // 1 //
    Ex_pl_sel,     // 2 //
    Ex_mode_wait,  // 3 //
};

// by Player.Id: the 0-3 value Title_game_init stores in SaveData.Player_life for extra battle; it
// also selects the core sound bank there
UCHAR Ex_battle_life[] =
{
    0x00,   //  0 // PL00
    0x01,   //  1 // PL01
    0x00,   //  2 // PL02
    0x01,   //  3 // PL03
    0x00,   //  4 // PL04
    0x01,   //  5 // PL05
    0x00,   //  6 // PL06
    0x01,   //  7 // PL07
    0x00,   //  8 // PL08
    0x01,   //  9 // PL09
    0x00,   // 10 // PL0A
    0x03,   // 11 // PL0B
    0x00,   // 12 // PL0C
    0x00,   // 13 // PL0D
    0x02,   // 14 // PL0E
    0x00    // 15 // PL0F
};

// two 320x40 tiles (row 0 at y 0, row 1 at y 200), one copy per frame buffer: [row][Cbuf_id]
TILE Moji_tile_tbl[2][2] =
{
    {
        { 0x00000000, 0x00, 0x00, 0x00, 0x00, 0, 0, 320, 40 },      // 0 //
        { 0x00000000, 0x00, 0x00, 0x00, 0x00, 0, 0, 320, 40 }       // 1 //
    },
    {
        { 0x00000000, 0x00, 0x00, 0x00, 0x00, 0, 200, 320, 40 },    // 0 //
        { 0x00000000, 0x00, 0x00, 0x00, 0x00, 0, 200, 320, 40 }     // 1 //
    }
};

#include "DEF\SPR_TITLE.H"

DR_MODE Frame_d[2][4];  // draw-mode packets for Frame
TITLE_WORK Ti;          // the Title overlay's per-frame work state

#define Title_prim (Ti.Prim)          // pointer to the Title overlay's prim-cell buffer

VOID Title_ex_init(VOID)
{
    TITLE_WORK* ti = &Ti;  // local alias for the global title work state

    Main.Vloop = 0;
    G.System_flg |= SYS_EX_BATTLE;
    Snd_sys_core_set(20, 0);
    Cd_read(EXTITLE1_TIM, TITLE_TIM_BUF, 0, (UCHAR*)"Extitle1");
    Set_Ctpage(11, 28);
    Mapping_tim(TITLE_TIM_BUF);
    Main.Scrl_type = 1;
    Fade_set(FADE_ATTR(3, FADE_BLEND_SUB), 0, FADE_MASK_RGB, 0);
    Fade_adjust(3, 0x7C00, RGB(0, 0, 0), NULL);
    Cd_read(EXTITLE_TIM, SCRL_BUF, 0, (UCHAR*)"Extitle");
    Moji_set_work();
    Ti.Kido = 0xF8;
    Ti.Disp_add = 2;
    Ti.Bg_y = 0xF0;
    Ti.Fade_val = 0;
    Ti.Fade_add = 0;
    Ti.Fade_val2 = 0;
    Ti.Cur = 0;
    Ti.Add = 0;
    Ti.Disp_cnt = 0;
    Ti.Sub_rtn0 = 0;
    Ti.Sub_rtn1 = 0;
    Ti.Sub_rtn2 = 0;
    Ti.Sub_rtn3 = 0;
    Ti.Moji_kido = 0;
    Ti.Moji_kido2 = 0;
    Ti.Tile_kido = 0;
    Ti.Bg_cnt = -1;
    ti->Main_rtn++;
    G.SaveData.Dummy[1] = (USHORT)G.ExData[1];
    Bg_set_mode(BG_MODE_ROOM, RGB(0, 0, 0));
    Fade_off(0);
    Fade_off(1);
    Fade_off(2);
    Fade_set(FADE_ATTR(3, FADE_BLEND_SUB), 0, FADE_MASK_RGB, 0);
    Fade_adjust(3, 0x7C00, RGB(0, 0, 0), NULL);
}

VOID Title_ex_main(VOID)
{
    Title_ex_tbl[Ti.Sub_rtn0]();
}

static VOID Ex_fade(VOID)
{
    TITLE_WORK* ti = &Ti;  // local alias for the global title work state

    Fade_adjust(3, (LONG)ti->Kido << 7, RGB(0, 0, 0), NULL);
    if ((G.Padd1_trg & (PAD_START | PAD_L2 | PAD_R2 | PAD_L1 | PAD_R1 | PAD_TRIANGLE | PAD_CIRCLE | PAD_X | PAD_SQUARE | PAD_SELECT)) != 0)
    {
        ti->Timer = 0x20;
        ti->Sub_rtn1 = 1;
    }
    if (ti->Sub_rtn1 == 0)
    {
        ti->Kido = ti->Kido + -4;
    }
    else
    {
        ti->Kido = ti->Kido + -0x20;
    }
    if (ti->Kido < 1)
    {
        if (ti->Sub_rtn1 == 0)
        {
            ti->Timer = 0x20;
        }
        ti->Kido = 0;
        ti->Sub_rtn1 = 0;
        ti->Sub_rtn0++;
        Fade_off(3);
    }
    Title_moji_disp(0, (ULONG)ti->Sub_rtn1, 0, 0);
}

static VOID Ex_rtn1(VOID)
{
    (&Title_ex_tbl[2])[Ti.Sub_rtn1]();
}

static VOID Ex_pl_sel(VOID)
{
    TITLE_WORK* ti = &Ti;  // local alias for the global title work state

    switch (ti->Sub_rtn2)
    {
    case 0:
        if (ti->Timer == 0)
        {
            ti->Sub_rtn2++;
        }
        Title_moji_disp((ULONG)ti->Cur, 3, 0, 0);
        break;
    case 1:
        if ((LONG)G.System_flg < 0)
        {
            if (((G.Padd1 & PAD_UP) != 0) && (ti->Cur != 0))
            {
                Snd_se_stad(SOUND_CORE_CURSOR, NULL);
                ti->Cur--;
            }
            if (((G.Padd1 & PAD_DOWN) != 0) && (ti->Cur < 3))
            {
                Snd_se_stad(SOUND_CORE_CURSOR, NULL);
                ti->Cur++;
            }
        }
        if (((G.Key_trg & KEY_CONFIRM) != 0) || ((G.Padd_trg & PAD_START) != 0))
        {
            switch (ti->Cur)
            {
            case 1:
                if (G.ExData[1] == 0)
                {
                    ti->Ex_cur = 0;
                    ti->Sub_rtn1 = 1;
                    ti->Sub_rtn2 = 0;
                    Pad_vib_set0(7, 0);
                    Pad_vib_set1(9, 0xFF, 0);
                    Pad_vib_fade_set(4, 0xFF, 0x3C, 10);
                }
                else
                {
                    Snd_se_stad(SOUND_CORE_CONFIRM, NULL);
                    ti->Sub_rtn2 = 2;
                }
                break;
            case 3:
                Snd_se_stad(SOUND_CORE_CANCEL, NULL);
                ti->Sub_rtn1 = 1;
                ti->Sub_rtn2 = 0;
                break;
            case 2:
                Snd_se_stad(SOUND_CORE_CONFIRM, NULL);
                ti->Sub_rtn1 = 1;
                ti->Sub_rtn2 = 0;
                break;
            default:
                Pad_vib_set0(7, 0);
                Pad_vib_set1(9, 0xFF, 0);
                Pad_vib_fade_set(4, 0xFF, 0x3C, 10);
                ti->Sub_rtn1 = 1;
                ti->Sub_rtn2 = 0;
                break;
            }
        }
        Title_disp_flicker();
        Title_moji_disp((ULONG)ti->Cur, 3, 0, 0);
        break;
    case 2:
        Ex_mode_sel();
        break;
    }
}

static VOID Ex_mode_sel(VOID)
{
    static ULONG Ex_mode_sel_flg;   // row slide direction: 0 on opening, set to 1 when the sub-menu closes
    register LONG i;  // cell within an option's two-cell pair
    register LONG j;  // draw-buffer index
    TITLE_WORK* ti = &Ti;  // local alias for the global title work state

    switch (ti->Sub_rtn3)
    {
    case 0:
        ti->Moji_kido = 0x80;
        ti->Ex_rtn = 0;
        ti->Moji_move_cnt = 0;
        ti->Moji_kido2 = 0;
        ti->Disp_cnt = 0;
        ti->Disp_add = 2;
        ti->Cur = 0;
        ti->Ex_cur = 0;
        Ex_mode_sel_flg = 0;
        ti->Sub_rtn3 = 1;
        if (G.ExData[1] >= 2)
        {
            for (i = 0; i < 2; i++)
            {
                for (j = 0; j < 2; j++)
                {
                    ti->Prim[CELL_EX_MODE + i].Sp[j].x0 = 0x60;
                    ti->Prim[CELL_EX_MODE + 2 + i].Sp[j].x0 = 0x90;
                    ti->Prim[CELL_EX_MODE + 4 + i].Sp[j].x0 = 0xC0;
                }
            }
        }
        else
        {
            for (i = 0; i < 2; i++)
            {
                for (j = 0; j < 2; j++)
                {
                    ti->Prim[CELL_EX_MODE + i].Sp[j].x0 = 0x78;
                    ti->Prim[CELL_EX_MODE + 2 + i].Sp[j].x0 = 0xA8;
                    ti->Prim[CELL_EX_MODE + 4 + i].Sp[j].x0 = 0x140;
                }
            }
        }
        /* fall through */
    case 1:
        ti->Moji_kido -= 16;
        ti->Moji_kido2 += 16;
        if (++ti->Moji_move_cnt == 8)
        {
            ti->Moji_kido = 0;
            ti->Moji_kido2 = 0x80;
            ti->Sub_rtn3++;
        }
        break;
    case 2:
        if ((ti->Cur == 0) && ((LONG)G.System_flg < 0))
        {
            if (((G.Padd1 & PAD_LEFT) != 0) && (ti->Ex_cur != 0))
            {
                Snd_se_stad(SOUND_CORE_CURSOR, NULL);
                ti->Ex_cur--;
            }
            if (((G.Padd1 & PAD_RIGHT) != 0) && (ti->Ex_cur < G.ExData[1]))
            {
                Snd_se_stad(SOUND_CORE_CURSOR, NULL);
                ti->Ex_cur++;
            }
        }
        if (((G.Padd1_trg & PAD_UP) != 0) && (ti->Cur != 0))
        {
            Snd_se_stad(SOUND_CORE_CURSOR, NULL);
            ti->Cur--;
        }
        if (((G.Padd1_trg & PAD_DOWN) != 0) && (ti->Cur == 0))
        {
            Snd_se_stad(SOUND_CORE_CURSOR, NULL);
            ti->Cur++;
        }
        if (((G.Key_trg & KEY_CONFIRM) != 0) || ((G.Padd_trg & PAD_START) != 0))
        {
            if (ti->Cur == 0)
            {
                ti->Sub_rtn3 = 4;
                Pad_vib_set0(7, 0);
                Pad_vib_set1(9, 0xFF, 0);
                Pad_vib_fade_set(4, 0xFF, 0x3C, 10);
            }
            else
            {
                Snd_se_stad(SOUND_CORE_CANCEL, NULL);
                ti->Sub_rtn3 = 3;
            }
        }
        else
        {
            if ((G.Key_trg & KEY_CANCEL) != 0)
            {
                Snd_se_stad(SOUND_CORE_CANCEL, NULL);
                ti->Sub_rtn3 = 3;
            }
            Title_disp_flicker();
        }
        break;
    case 3:
        Ex_mode_sel_flg = 1;
        ti->Disp_add = 2;
        ti->Disp_cnt = 0;
        ti->Moji_kido += 16;
        ti->Moji_kido2 -= 16;
        if (--ti->Moji_move_cnt == 0)
        {
            ti->Moji_kido = 0x80;
            ti->Moji_kido2 = 0;
            ti->Cur = 1;
            ti->Sub_rtn2 = 1;
            ti->Sub_rtn3 = 0;
        }
        break;
    case 4:
        if (Title_fade_wait(0) == 0)
        {
            break;
        }
        ti->Sub_rtn3++;
        break;
    case 5:
        ti->Main_rtn = 2;
        ti->Sub_rtn0 = 3;
        G.System_flg |= SYS_NEW_GAME;
        break;
    }
    Title_mode_disp((LONG)ti->Cur, (LONG)ti->Ex_cur);
    Title_moji_disp(1, 3, 0x18, Ex_mode_sel_flg);
}

static VOID Ex_mode_wait(VOID)
{
    TITLE_WORK* ti = &Ti;  // local alias for the global title work state
    LONG fade_done;  // nonzero once Title_fade_wait reports the fade finished
    ULONG* pSt;  // start of the status area (G.Status_flg) cleared for a fresh run

    switch (ti->Sub_rtn2)
    {
    case 0:
        Ti.Ex_rtn = 0;
        ti->Sub_rtn2++;
    case 1:
        if (ti->Cur < 2)
        {
            fade_done = Title_fade_wait(0);
        }
        else
        {
            fade_done = Title_fade_wait(1);
        }
        if (fade_done != 0)
        {
            ti->Sub_rtn2++;
        }
        break;
    case 2:
        switch (ti->Cur)
        {
        case 1:
            ti->Main_rtn = 2;
            ti->Sub_rtn0 = 3;
            G.System_flg |= SYS_NEW_GAME;
            break;
        case 0:
            ti->Main_rtn = 2;
            ti->Sub_rtn0 = 2;
            break;
        case 2:
            ti->Main_rtn = 7;
            break;
        case 3:
            pSt = &G.Status_flg;
            G.SaveData.Status_bak = 0;
            *pSt = 0;
            Memclr(pSt, GLOBAL_CLR_WORDS);
            G.System_flg &= ~SYS_EX_BATTLE;
#ifdef LOCALE_JA_JP
            G.System_flg &= ~SYS_ALT_DATA_SET;
#endif
#ifdef DISC2
            G.Status_flg |= STAT_PLAYER;
#endif
            Snd_sys_core_set(TITLE_CORE_BANK, 0);
            Title_bg_reload();
            ti->Main_rtn = 1;
            break;
        }
        break;
    }
    Title_moji_disp((ULONG)ti->Cur, 3, 0, 0);
}

static VOID Title_moji_disp(ULONG Cur, ULONG Pass_mask, LONG Disp_dist, LONG Disp_dir)
{
    register ULONG i;  // menu row index; in pass bit 0, the offset from cell CELL_EX_SLIDE (or CELL_EX_SLIDE + 2)
    ULONG j;  // column index within the row
    TITLE_WORK* ti = &Ti;  // local alias for the global title work state
    register ULONG Cnt;  // animation step 0-8 (Moji_move_cnt, or 8 minus it) fed to the quartic ease
    LONG disp_fp;  // squared slide-in timer scaled by 128; divided by 0x400 it is the x offset in pixels
    LONG quotient;  // disp_fp / 0x400, the x offset of the sliding sprites
    SHORT coord;  // quotient narrowed to a halfword for the x0 store
    register SPRT* pSp;  // sprite of the moji cell being updated

    if ((Pass_mask & 1) != 0)
    {
        if (Ti.Timer != 0)
        {
            Ti.Timer--;
            disp_fp = Ti.Timer * (Ti.Timer << 7);
            Title_prim[CELL_EX_SLIDE].Sp[G.Cbuf_id].x0 = -(quotient = disp_fp / 0x400);
            coord = quotient;
            Title_prim[CELL_EX_SLIDE + 1].Sp[G.Cbuf_id].x0 = 0xBC - (disp_fp / 0x400);
            Title_prim[CELL_EX_SLIDE + 2].Sp[G.Cbuf_id].x0 = coord;
            {
                ULONG address = G.Cbuf_id * 5UL;  // byte offset of the current frame buffer (Cbuf_id * 20), then the address of Title_prim[CELL_EX_SLIDE + 3].Sp[Cbuf_id]
                ULONG base;  // address of Title_prim[CELL_EX_SLIDE + 3]
                ULONG negative;  // negated byte offset; base - negative is base + offset
                USHORT timer;  // copy of Ti.Timer tested after the sprite store

                do
                {
                    base = (ULONG)&Title_prim[CELL_EX_SLIDE + 3];
                    address <<= 2;
                    negative = -address;
                    address = base - negative;
                    ((SPRT*)address)->x0 = quotient + 0xBC;
                    timer = Ti.Timer;
                } while (0);
                if (!timer)
                {
                    for (i = 0; i < 4; i++)
                    {
                        ti->Prim[CELL_EX_SLIDE + i].Sp[G.Cbuf_id].x0 = ti->Prim[CELL_EX_SLIDE + i].Sp[G.Cbuf_id ^ 1].x0;
                    }
                }
            }
            for (i = 0; i < 4; i++)
            {
                ti->Prim[CELL_EX_SLIDE + i].Sp[G.Cbuf_id].r0 = ti->Prim[CELL_EX_SLIDE + i].Sp[G.Cbuf_id].g0 = ti->Prim[CELL_EX_SLIDE + i].Sp[G.Cbuf_id].b0 = 0x80;
            }
        }
        else
        {
            if (Title_prim[CELL_EX_SLIDE + 2].Sp[G.Cbuf_id].r0 != 0)
            {
                for (i = 0; i < 2; i++)
                {
                    ti->Prim[CELL_EX_SLIDE + 2 + i].Sp[G.Cbuf_id].r0 -= 8;
                    ti->Prim[CELL_EX_SLIDE + 2 + i].Sp[G.Cbuf_id].g0 = ti->Prim[CELL_EX_SLIDE + 2 + i].Sp[G.Cbuf_id].b0 = ti->Prim[CELL_EX_SLIDE + 2 + i].Sp[G.Cbuf_id].r0;
                    ti->Prim[CELL_EX_SLIDE + 2 + i].Sp[G.Cbuf_id ^ 1].r0 -= 8;
                }
            }
        }
        AddPrim(G.pOt1 + 4, (VOID*)&ti->Prim[CELL_EX_SLIDE].Sp[G.Cbuf_id]);
        AddPrim(G.pOt1 + 4, (VOID*)&ti->Prim[CELL_EX_SLIDE + 1].Sp[G.Cbuf_id]);
        AddPrim(G.pOt1 + 4, (VOID*)&ti->Prim[CELL_EX_SLIDE + 2].Sp[G.Cbuf_id]);
        AddPrim(G.pOt1 + 4, (VOID*)&ti->Prim[CELL_EX_SLIDE + 3].Sp[G.Cbuf_id]);
        AddPrim(G.pOt1 + 4, (VOID*)&ti->Prim[CELL_EX_SLIDE].Dm[G.Cbuf_id]);
    }

    if ((ti->Timer == 0) && ((Pass_mask & 2) != 0))
    {
        if (Disp_dir != 0)
        {
            Cnt = ti->Moji_move_cnt;
        }
        else
        {
            Cnt = 8 - ti->Moji_move_cnt;
        }
        for (i = 0; i < 4; i++)
        {
            for (j = 0; j < 2; j++)
            {
                pSp = &ti->Prim[i * 2 + CELL_EX_MENU + j].Sp[G.Cbuf_id];
                pSp->y0 = Moji_work_tbl[i * 2 + CELL_EX_MENU + j].y;

                pSp->r0 = pSp->g0 = pSp->b0 = 0x80;

                if (ti->Moji_move_cnt != 0)
                {
                    if (i == Cur)
                    {
                        if (Disp_dir != 0)
                        {
                            pSp->y0 -= Disp_dist * Cnt * Cnt * Cnt * Cnt / 4096;
                        }
                        else
                        {
                            pSp->y0 -= Disp_dist - Disp_dist * Cnt * Cnt * Cnt * Cnt / 4096;
                        }
                    }
                    else
                    {
                        pSp->r0 = pSp->g0 = pSp->b0 = ti->Moji_kido;
                    }
                }

                if (i == Cur)
                {
                    if (ti->Moji_move_cnt == 8)
                    {
                        if (j == 0)
                        {
                            Title_prim[i * 2 + CELL_EX_MENU + j].Sp[G.Cbuf_id].clut = 0x7F80;
                        }
                        else
                        {
                            Title_prim[i * 2 + CELL_EX_MENU + j].Sp[G.Cbuf_id].clut = 0x7F80;
                        }
                    }
                    else
                    {
                        if (j == 0)
                        {
                            Title_prim[i * 2 + CELL_EX_MENU + j].Sp[G.Cbuf_id].clut = 0x7F80;
                        }
                        else
                        {
                            Title_prim[i * 2 + CELL_EX_MENU + j].Sp[G.Cbuf_id].clut = 0x7F80;
                        }
                        pSp->r0 = pSp->g0 = pSp->b0 = ti->Disp_cnt - 0x80;
                    }
                }
                else
                {
                    Title_prim[i * 2 + CELL_EX_MENU + j].Sp[G.Cbuf_id].clut = 0x7F8C;
                }

                AddPrim(G.pOt1 + 1, (VOID*)pSp);
                AddPrim(G.pOt1 + 1, (VOID*)&ti->Prim[i * 2 + CELL_EX_MENU + j].Dm[G.Cbuf_id]);
            }
        }
    }
}

static VOID Title_mode_disp(LONG Mode, LONG Sel_no)
{
    register ULONG i;  // cell within the two-cell entry
    register ULONG j;  // entry index
    UCHAR kido2;  // copy of Moji_kido2 used for all three colour channels
    CHAR disp_col;  // highlight brightness, Moji_kido2 + Disp_cnt
    SPRT* pPrim;  // sprite currently being written
    TITLE_WORK* ti;  // local alias for the global title work state

    ti = &Ti;
    for (j = 0; j < 4; j++)
    {
        for (i = 0; i < 2; i++)
        {
            kido2 = ti->Moji_kido2;
            pPrim = &ti->Prim[j * 2 + CELL_EX_MODE + i].Sp[G.Cbuf_id];
            pPrim->b0 = ti->Moji_kido2;
            pPrim->g0 = kido2;
            pPrim->r0 = kido2;
            Title_prim[j * 2 + i + CELL_EX_MODE].Sp[G.Cbuf_id].clut = 0x7F8C;
            AddPrim(G.pOt1 + 1, (VOID*)&ti->Prim[j * 2 + CELL_EX_MODE + i].Sp[G.Cbuf_id]);
            AddPrim(G.pOt1 + 1, (VOID*)&ti->Prim[j * 2 + CELL_EX_MODE + i].Dm[G.Cbuf_id]);
        }
    }
    if (Mode != 0)
    {
        Title_prim[CELL_EX_START].Sp[G.Cbuf_id].clut = 0x7F80;
        pPrim = &ti->Prim[CELL_EX_START].Sp[G.Cbuf_id];
    }
    else
    {
        Title_prim[Sel_no * 2 + CELL_EX_MODE].Sp[G.Cbuf_id].clut = 0x7F80;
        pPrim = &ti->Prim[Sel_no * 2 + CELL_EX_MODE].Sp[G.Cbuf_id];
    }
    disp_col = ti->Moji_kido2 + ti->Disp_cnt;
    pPrim->b0 = disp_col;
    pPrim->g0 = disp_col;
    pPrim->r0 = disp_col;
}

VOID Ex_battle_result(VOID)
{
    Task_lexecute(2, 7);
    Task_sleep(1);
    Ti.Main_rtn = 5;
    Ti.Tile_kido = 0;
    Ti.Bg_cnt = 0;
}

static LONG Title_fade_wait(LONG Mirror)
{
    TITLE_WORK* ti = &Ti;  // local alias for the global title work state

    if (Mirror == 0)
    {
        switch (Ti.Ex_rtn)
        {
        case 0:
            Snd_se_stad(SOUND_CORE_TITLE_DECIDE, NULL);
            Fade_set(FADE_ATTR(0, FADE_BLEND_ADD), -0x800, FADE_MASK_RGB, 1);
            Ti.Ex_rtn++;
        case 1:
            if (Fade_status(0) != 0)
            {
                ti->Ex_rtn++;
            }
            break;
        case 2:
            Fade_set(FADE_ATTR(0, FADE_BLEND_SUB), 0x80, FADE_MASK_RGB, 1);
            Fade_adjust(0, 0x1000, RGB(16, 16, 16), NULL);
            Ti.Ex_rtn++;
        case 3:
            if (Fade_status(0) != 0)
            {
                Fade_set(FADE_ATTR(0, FADE_BLEND_SUB), 0, FADE_MASK_RGB, 1);
                Fade_adjust(0, 0x7FFF, RGB(255, 255, 255), NULL);
                return 1;
            }
            break;
        }
    }
    else
    {
        switch (Ti.Ex_rtn)
        {
        case 0:
            Fade_set(FADE_ATTR(0, FADE_BLEND_SUB), 0x1800, FADE_MASK_RGB, 1);
            Fade_adjust(0, 0x200, RGB(16, 16, 16), NULL);
            Ti.Ex_rtn++;
        case 1:
            if (Fade_status(0) != 0)
            {
                Fade_set(FADE_ATTR(0, FADE_BLEND_SUB), 0, FADE_MASK_RGB, 1);
                Fade_adjust(0, 0x7FFF, RGB(255, 255, 255), NULL);
                return 1;
            }
            break;
        }
    }
    return 0;
}

VOID Title(VOID)
{
    // room-sound block that Title hands to Snd_sys_room_set through G.pRoom for the extra-mode result sound
    static ROOM_WORK Ex_room_work;

    // dispatch table of the top-level title states, indexed by Ti.Main_rtn
    static CODE_PTR Title_rtn_tbl[8] =
    {
        Capcom_logo,      // 0 //
        Title_init,       // 1 //
        Title_main,       // 2 //
        Title_spy_init,   // 3 //
        Title_spy_main,   // 4 //
        Title_ex_init,    // 5 //
        Title_ex_main,    // 6 //
        Ex_battle_result, // 7 //
    };

    ULONG read_size;  // bytes returned by Cd_read for ROOM800.SND, added to pFree_work

    Pad_rep_set(PAD_UP | PAD_RIGHT | PAD_DOWN | PAD_LEFT, PAD_REP_TIME(10, 6));
    Ti.Main_rtn = 0;
    Title_prim = TITLE_PRIM_BUF;       // Prim_work_buf, addressed by constant
    Moji_set_work();
    // ENDING sets ExData[0] after an extra-battle run: start in Ex_battle_result and load the
    // ROOM800.SND sound block into the free work area before the title runs; the read is repeated
    // while Cd_read returns 0xFFFFFFFF.
    if (G.ExData[0] != 0)
    {
        Ti.Main_rtn = 7;
        Snd_sys_core_set(TITLE_CORE_BANK, 0);
        G.pFree_work = TITLE_ROOM_SND_BUF;
        do
        {
            read_size = Cd_read(ROOM800_SND, (ULONG*)G.pFree_work, 1, (UCHAR*)"ROOM800_SND_LD");
        } while (read_size == 0xFFFFFFFF);
        Ex_room_work.Reverb_lv = 0;
        Ex_room_work.pEdt0 = (ULONG*)TITLE_ROOM_SND_BUF;
        Ex_room_work.pVh0 = (ULONG*)(TITLE_ROOM_SND_BUF + 0xC0);
        Ex_room_work.pVb0 = (ULONG*)(TITLE_ROOM_SND_BUF + 0xCE0);
        G.pFree_work += read_size;
        G.pRoom = &Ex_room_work;
        Snd_sys_room_set();
        Title_bg_load();
    }
    do
    {
        Title_rtn_tbl[Ti.Main_rtn]();
        Task_sleep(1);
    } while (1);
}

VOID Capcom_logo(VOID)
{
    Snd_sys_init2();
    Snd_sys_core_set(TITLE_CORE_BANK, 0);
    Main.Padoff_stop_flg[0][1] = 2;
    Task_sleep(1);
    if ((G.System_flg & SYS_INTRO_PENDING) != 0)
    {
        Title_bg_load();
        while (Main.Padoff_stop_flg[0][1] != 0)
        {
            Task_sleep(1);
        }
        Init_movie_work(0);
        while ((G.System_flg & SYS_MOVIE) != 0)
        {
            Task_sleep(1);
        }
        Title_bg_reload();
        if (Main.Padoff_stop_flg[1][1] == 2)
        {
            G.System_flg &= ~SYS_INTRO_PENDING;
        }
    }
    else
    {
        Title_bg_load();
        Title_bg_reload();
    }
    Main.Scrl_type = 1;
    Ti.Main_rtn = 1;
    if ((G.System_flg & SYS_TIMER) != 0)
    {
        Ti.Main_rtn = 3;
    }
    if ((G.System_flg & SYS_EX_BATTLE) != 0)
    {
        Ti.Main_rtn = 5;
    }
}

VOID Title_bg_load(VOID)
{
    Cd_read(TIT_BG_TIM, TITLE_BG_WORK_BUF, 0, (UCHAR*)"Title BG");
    Cd_read(TMOJI_TIM, TITLE_TIM_BUF, 0, (UCHAR*)"Tmoji BG");
    Set_Ctpage(8, 30);
    Mapping_tim(TITLE_TIM_BUF);
}

VOID Title_bg_reload(VOID)
{
    memcpy16(SCRL_BUF, TITLE_BG_WORK_BUF, 0x25814);
}

VOID Title_init(VOID)
{
    ULONG i;  // tile row index
    ULONG j;  // frame buffer index
    TITLE_WORK* ti;  // local alias for the global title work state

    ti = &Ti;
    SetGeomOffset(0xA0, 0x78);
    Main.Scrl_type = 1;
    Ti.Bg_y = -0x2E;
    Ti.Bg_cnt = -1;
    Main.Vloop = 0;
    Ti.Sel_mode = 0;
    Ti.Cur = 0;
    Ti.Disp_cnt = 0;
    Ti.Disp_add = 1;
    Ti.Sub_rtn0 = 0;
    Ti.Sub_rtn1 = 0;
    Ti.Sub_rtn2 = 0;
    Ti.Sub_rtn3 = 0;
    Ti.Stereo_bak = 0;
    Ti.Timer = 0;
    Ti.Rookie_cnt = 0;
    Ti.Rookie_flg = 0;
    Ti.Tile_kido = 0;
    Ti.Fade_val = 0;
    Ti.Fade_add = 0x20;
    Ti.Fade_val2 = 0;
    if ((G.System_flg & SYS_INTRO_PENDING) != 0)
    {
        G.System_flg &= ~SYS_INTRO_PENDING;
        Bg_set_mode(BG_MODE_CLEAR, RGB(0, 0, 0));
        Title_bg_reload();
        Fade_set(FADE_ATTR(0, FADE_BLEND_ADD), 0, FADE_MASK_RGB, 1);
        Fade_adjust(0, 0x7F80, RGB(0, 0, 0), NULL);
        Ti.Bg_y = 0xF0;
        Ti.Sub_rtn0 = 6;
    }
    else
    {
        Bg_set_mode(BG_MODE_ROOM, RGB(0, 0, 0));
        Title_bg_reload();
        Fade_set(FADE_ATTR(0, FADE_BLEND_SUB), 0, FADE_MASK_RGB, 1);
        Fade_adjust(0, 0x7C00, RGB(0, 0, 0), NULL);
        Ti.Add = -0x400;
        Ti.Kido = 0x7C00;
        Ti.Sub_rtn0 = 1;
    }
    for (i = 0; i < 2; i++)
    {
        for (j = 0; j < 2; j++)
        {
            SetTile(&Moji_tile_tbl[i][j]);
            SetSemiTrans(&Moji_tile_tbl[i][j], 1);
        }
    }
    SetDrawMode((DR_MODE*)&ti->Moji0, 0, 0, 200, NULL);
    SetDrawMode((DR_MODE*)&ti->Moji1, 0, 0, 200, NULL);
    Moji_set_work();
    ti->Main_rtn++;
#ifdef LOCALE_JA_JP
    if ((G.Sound_mode & SOUND_MODE_MANUAL_AIM) != 0)
    {
        G.SaveData.Weapon_mugen |= MUGEN_MANUAL_AIM;
    }
    else
    {
        G.SaveData.Weapon_mugen &= ~MUGEN_MANUAL_AIM;
    }
#endif
    if ((G.Sound_mode & SOUND_MODE_CHEAT) != 0)
    {
        G.SaveData.Weapon_mugen |= MUGEN_CHEAT;
    }
    else
    {
        G.SaveData.Weapon_mugen &= MUGEN_BIT(ITEM_18) | MUGEN_MANUAL_AIM;
    }
}

VOID Title_main(VOID)
{
    // dispatch table of the main-menu sub-states, indexed by Ti.Sub_rtn0
    static CODE_PTR Title_main_tbl[7] =
    {
        Title_main_wait,      // 0 //
        Title_main_select,    // 1 //
        Title_main_load,      // 2 //
        Title_main_game,      // 3 //
        Title_game_mode_sel,  // 4 //
        Title_main_option,    // 5 //
        Title_bg_init,        // 6 //
    };

    Title_main_tbl[Ti.Sub_rtn0]();
    Title_bg_disp();
}

// dispatch table of the spy-mode sub-routines, indexed by Ti.Sub_rtn0 in Title_spy_main
static CODE_PTR Title_spy_tbl[2] = { Spy_sub0, Spy_sel };

// [Cbuf_id][0..1]: the information screen's two panel tiles
TILE Frame[2][4] =
{
    {
        { 0x00000000, 0x64, 0x64, 0x64, 0x00, 0, 24, 20, 195 },      // 0 //
        { 0x00000000, 0x64, 0x64, 0x64, 0x00, 152, 24, 168, 195 },   // 1 //
        { 0x00000000, 0x00, 0x00, 0x00, 0x00, 0, 0, 0, 0 },          // 2 //
        { 0x00000000, 0x00, 0x00, 0x00, 0x00, 0, 0, 0, 0 }           // 3 //
    },                                                               // 0 //
    {
        { 0x00000000, 0x64, 0x64, 0x64, 0x00, 0, 24, 20, 195 },      // 0 //
        { 0x00000000, 0x64, 0x64, 0x64, 0x00, 152, 24, 168, 195 },   // 1 //
        { 0x00000000, 0x00, 0x00, 0x00, 0x00, 0, 0, 0, 0 },          // 2 //
        { 0x00000000, 0x00, 0x00, 0x00, 0x00, 0, 0, 0, 0 }           // 3 //
    }                                                                // 1 //
};

#ifdef LOCALE_JA_JP
// last word of the overlay's initialised data; no code reads it
#ifdef DISC2
ULONG Title_data_tail = 0;
#else
ULONG Title_data_tail = 0xB7B7B7B7;
#endif
#endif

VOID Title_main_game(VOID)
{
    Task_chain(Game_loop);
}

VOID Title_main_wait(VOID)
{
    ULONG fade_sts;  // Fade_status result, nonzero once the fade has finished
    register TITLE_WORK* ti = &Ti;  // local alias for the global title work state
    register USHORT* pTrg;  // pad 1 trigger bits (G.Padd1_trg)

    ti->Kido += ti->Add;
    Fade_set(FADE_ATTR(0, FADE_BLEND_SUB), 0, FADE_MASK_RGB, 1);
    Fade_adjust(0, (LONG)ti->Kido, RGB(0, 0, 0), NULL);
    fade_sts = Fade_status(0);
    if (fade_sts != 0)
    {
        ti->Add = 0;
        ti->Kido = -1;
    }
    pTrg = &G.Padd1_trg;
    if ((*pTrg & (PAD_L2 | PAD_R2 | PAD_L1 | PAD_R1 | PAD_TRIANGLE | PAD_CIRCLE | PAD_X | PAD_SQUARE | PAD_SELECT | PAD_START)) == 0)
    {
        fade_sts = Fade_status(0);
        if (fade_sts == 0)
        {
            goto fade_busy;
        }
        // never true: the same bits were just tested clear and nothing here changes them
        if ((*pTrg & (PAD_L2 | PAD_R2 | PAD_L1 | PAD_R1 | PAD_TRIANGLE | PAD_CIRCLE | PAD_X | PAD_SQUARE | PAD_SELECT | PAD_START)) != 0)
        {
            goto skip_fade;
        }
    }
    else
    {
skip_fade:
        Ti.Fade_val2 = 0x80;
        Ti.Fade_val = 0x80;
        Ti.Fade_add = 0;
        if ((*pTrg & (PAD_L2 | PAD_R2 | PAD_L1 | PAD_R1 | PAD_TRIANGLE | PAD_CIRCLE | PAD_X | PAD_SQUARE | PAD_SELECT | PAD_START)) != 0)
        {
            Snd_se_stad(SOUND_CORE_CONFIRM, NULL);
        }
    }
    ti->Add = -0x1000;
    ti->Timer = 0;
    ti->Sub_rtn0 = 1;
    ti->Sub_rtn1 = 0;
    ti->Sub_rtn2 = 0;
fade_busy:
    Moji_License();
}

static VOID Title_bg_init(VOID)
{
    TITLE_WORK* ti = &Ti;  // local alias for the global title work state

    switch (Ti.Sub_rtn1)
    {
    case 0:
        Bg_set_mode(BG_MODE_ROOM, RGB(0, 0, 0));
        Ti.Tile_kido = 0x36;
        Ti.Bg_cnt = 0x16;
        Ti.Bg_y = 0;
        Ti.Sub_rtn1 = 1;
    case 1:
        ti->Sub_rtn0 = 1;
        ti->Sub_rtn1 = 0;
        break;
    case 2:
        Ti.Sub_rtn0 = 1;
        Ti.Sub_rtn1 = 0;
        break;
    }
    Title_moji_tile();
}

VOID Title_main_select(VOID)
{
    ULONG fade_sts;  // Fade_status result, nonzero once the fade has finished
    ULONG Kido;  // copy of Ti.Kido passed to Fade_adjust as the fade brightness

    Ti.Kido += Ti.Add;
    Fade_set(FADE_ATTR(0, FADE_BLEND_SUB), 0, FADE_MASK_RGB, 1);
    Kido = (ULONG)Ti.Kido;
    Fade_adjust(0, Kido, RGB(0, 0, 0), NULL);
    fade_sts = Fade_status(0);
    if (fade_sts != 0)
    {
        Ti.Add = 0;
        Ti.Kido = -1;
    }
    Ti.Timer++;
    if (Ti.Timer >= 0x708)
    {
        if (Ti.Timer == 0x708)
        {
            Ti.Add = 0x100;
            Ti.Kido = 0;
        }
        else
        {
            fade_sts = Fade_status(0);
            if (fade_sts != 0)
            {
                Fade_set(FADE_ATTR(0, FADE_BLEND_SUB), 0, FADE_MASK_RGB, 1);
                Fade_adjust(0, 0x7FFF, RGB(0, 0, 0), NULL);
                G.System_flg |= SYS_DEMO_MODE;
                Cd_read(G.Dummy8[2] + PDEMO00_DAT, (ULONG*)&demo_tbl0, 0, (UCHAR*)"PDEM_DAT");
                G.Dummy8[2]++;
                if (2 < G.Dummy8[2])
                {
                    G.Dummy8[2] = 0;
                }
                Ti.Sub_rtn0 = 3;
            }
        }
        if ((G.Padd1_trg & (PAD_START | PAD_L2 | PAD_R2 | PAD_L1 | PAD_R1 | PAD_TRIANGLE | PAD_CIRCLE | PAD_X | PAD_SQUARE | PAD_SELECT)) != 0)
        {
            Snd_se_stad(SOUND_CORE_CANCEL, NULL);
            Ti.Timer = 0;
            Ti.Add = -0x1000;
            Ti.Sub_rtn2 = 0;
        }
    }
    else
    {
        if (G.Padd1_trg != 0)
        {
            Ti.Fade_val2 = 0x80;
            Ti.Fade_val = 0x80;
            Ti.Fade_add = 0;
            Ti.Timer = 0;
        }
        switch (Ti.Sub_rtn1)
        {
        case 0:
            Title_sel_menu();
            break;
        case 1:
            Title_sel_mode();
            break;
        case 2:
            Title_sel_sound();
            break;
        case 4:
            Title_game_mode_sel();
            break;
        case 3:
            Ti.Sub_rtn0 = Ti.Sel_mode + 2;
            if (Ti.Sub_rtn0 != 5)
            {
                Snd_se_stad(SOUND_CORE_TITLE_DECIDE, NULL);
                Fade_set(FADE_ATTR(0, FADE_BLEND_ADD), -0x800, FADE_MASK_RGB, 1);
                while (fade_sts = Fade_status(0), fade_sts == 0)
                {
                    Moji_Sel();
                    Title_bg_disp();
                    Task_sleep(1);
                }
                Fade_set(FADE_ATTR(0, FADE_BLEND_SUB), 0x80, FADE_MASK_RGB, 1);
                Fade_adjust(0, 0x200, RGB(16, 16, 16), NULL);
                while (fade_sts = Fade_status(0), fade_sts == 0)
                {
                    Moji_Sel();
                    Title_bg_disp();
                    Task_sleep(1);
                }
            }
            else
            {
                Snd_se_stad(SOUND_CORE_CONFIRM, NULL);
                Fade_set(FADE_ATTR(0, FADE_BLEND_SUB), 0x1800, FADE_MASK_RGB, 1);
                Fade_adjust(0, 0x200, RGB(16, 16, 16), NULL);
                while (1)
                {
                    fade_sts = Fade_status(0);
                    if (fade_sts != 0)
                    {
                        break;
                    }
                    Title_bg_disp();
                    Moji_Sel();
                    Task_sleep(1);
                }
            }
            Fade_set(FADE_ATTR(0, FADE_BLEND_SUB), 0, FADE_MASK_RGB, 1);
            Fade_adjust(0, 0x7FFF, RGB(255, 255, 255), NULL);
            Task_sleep(1);
            break;
        }
    }
    Moji_License();
}

VOID Moji_Sel(VOID)
{
    ULONG Mode;  // selected menu entry (Ti.Cur), used as both highlighted and moving row

    Moji_License();
    if (((G.System_flg & SYS_ARRANGE) != 0) || ((G.System_flg & (SYS_ALT_DATA_SET | SYS_ALT_DEATH_FX)) == (SYS_ALT_DATA_SET | SYS_ALT_DEATH_FX)))
    {
        Moji_Game_mode((ULONG)Ti.Cur);
        Moji_SelectMode(2, 2, 0x21, 0);
    }
    else
    {
        if (Ti.Sel_mode == 1)
        {
            Moji_mode_disp((LONG)Ti.Cur);
            Moji_SelectMode(1, 1, 0x14, 0);
        }
        else
        {
            Mode = (ULONG)Ti.Cur;
            Moji_SelectMode(Mode, Mode, 0, 0);
        }
    }
}

VOID Title_sel_menu(VOID)
{
    TITLE_WORK* ti = &Ti;  // local alias for the global title work state

    switch (Ti.Sub_rtn2)
    {
    case 0:
        Ti.Disp_add = 2;
        Ti.Moji_move_cnt = 0;
        Ti.Disp_cnt = 0;
        Ti.Sub_rtn2 = 1;
    case 1:
        break;
    default:
        return;
    }
    if ((LONG)G.System_flg < 0)
    {
        if (((G.Padd1 & PAD_DOWN) != 0) && (ti->Cur < 3))
        {
            ti->Cur++;
            Snd_se_stad(SOUND_CORE_CURSOR, NULL);
        }
        if (((G.Padd1 & PAD_UP) != 0) && (ti->Cur != 0))
        {
            ti->Cur--;
            Snd_se_stad(SOUND_CORE_CURSOR, NULL);
        }
    }
    Title_disp_flicker();
    Moji_SelectMode((ULONG)ti->Cur, 0, 0, 0);
    if (((G.Key_trg & KEY_CONFIRM) == 0) && ((G.Padd_trg & PAD_START) == 0))
    {
        return;
    }
    switch (ti->Cur)
    {
    case 0:
        ti->Sel_mode = 0;
        ti->Sub_rtn1 = 3;
        ti->Sub_rtn2 = 0;
        Pad_vib_set0(7, 0);
        Pad_vib_set1(9, 0xFF, 0);
        Pad_vib_fade_set(4, 0xFF, 0x3C, 10);
        break;
    case 1:
        Snd_se_stad(SOUND_CORE_CONFIRM, NULL);
        ti->Cur = 0;
        ti->Sub_rtn1 = 1;
        ti->Sub_rtn2 = 0;
        ti->Rookie_cnt = 0;
        break;
    case 2:
        Snd_se_stad(SOUND_CORE_CONFIRM, NULL);
        ti->Sel_mode = 2;
        ti->Cur = 0;
        ti->Sub_rtn1 = 4;
        ti->Sub_rtn2 = 0;
        ti->Rookie_cnt = 0;
        break;
    case 3:
        ti->Sel_mode = 3;
        ti->Sub_rtn1 = 3;
        ti->Sub_rtn2 = 0;
        break;
    default:
        break;
    }
}

VOID Title_sel_mode(VOID)
{
    static ULONG Flg;              // row slide direction: 0 on opening, set to 1 when the sub-menu closes
    static ULONG Easy_flg;         // Rookie_flg backup while browsing the sub-menu, restored on cancel
    TITLE_WORK* ti = &Ti;  // local alias for the global title work state

    switch (ti->Sub_rtn2)
    {
    case 0:
        ti->Moji_kido = 0x80;
        ti->Disp_add = 2;
        ti->Moji_move_cnt = 0;
        ti->Moji_kido2 = 0;
        ti->Disp_cnt = 0;
        Flg = 0;
        ti->Sub_rtn2 = 1;
        Easy_flg = ti->Rookie_flg;
    case 1:
        ti->Moji_kido -= 16;
        ti->Moji_kido2 += 16;
        if (++ti->Moji_move_cnt == 8)
        {
            ti->Moji_kido = 0;
            ti->Moji_kido2 = 0x80;
            ti->Sub_rtn2++;
        }
        break;
    case 2:
        if ((LONG)G.System_flg < 0)
        {
            if (((G.Padd1 & PAD_DOWN) != 0) && (ti->Cur == 0))
            {
                ti->Cur++;
                Snd_se_stad(SOUND_CORE_CURSOR, NULL);
            }
            if (((G.Padd1 & PAD_UP) != 0) && (ti->Cur != 0))
            {
                ti->Cur--;
                Snd_se_stad(SOUND_CORE_CURSOR, NULL);
            }
        }
        if (ti->Cur == 0)
        {
            if (((G.Padd1_trg & PAD_LEFT) != 0) && (ti->Rookie_flg == 1))
            {
                ti->Rookie_flg = 0;
                Snd_se_stad(SOUND_CORE_CURSOR, NULL);
            }
            if (((G.Padd1_trg & PAD_RIGHT) != 0) && (ti->Rookie_flg == 0))
            {
                ti->Rookie_flg = 1;
                Snd_se_stad(SOUND_CORE_CURSOR, NULL);
            }
        }
        Title_disp_flicker();
        if ((G.Key_trg & KEY_CANCEL) != 0)
        {
            Snd_se_stad(SOUND_CORE_CANCEL, NULL);
            ti->Sub_rtn2 = 3;
            ti->Rookie_flg = Easy_flg;
        }
        if (((G.Key_trg & KEY_CONFIRM) != 0) || ((G.Padd_trg & PAD_START) != 0))
        {
            switch (ti->Cur)
            {
            case 0:
                G.System_flg |= SYS_NEW_GAME;
                if (ti->Rookie_flg == 1)
                {
                    G.System_flg |= SYS_EASY_MODE;
                }
                ti->Sel_mode = 1;
                ti->Sub_rtn1 = 3;
                Pad_vib_set0(7, 0);
                Pad_vib_set1(9, 0xFF, 0);
                Pad_vib_fade_set(4, 0xFF, 0x3C, 10);
                break;
            case 1:
                Snd_se_stad(SOUND_CORE_CANCEL, NULL);
                ti->Sub_rtn2 = 3;
                ti->Rookie_flg = 0;
                break;
            }
        }
        break;
    case 3:
        Flg = 1;
        ti->Disp_cnt = 0;
        ti->Moji_move_cnt--;
        ti->Moji_kido += 16;
        ti->Moji_kido2 -= 16;
        if (ti->Moji_move_cnt == 0)
        {
            ti->Moji_kido = 0x80;
            ti->Moji_kido2 = 0;
            ti->Cur = 1;
            ti->Sub_rtn1 = 0;
            ti->Sub_rtn2 = 0;
            ti->Sub_rtn3 = 0;
        }
        break;
    }
    Moji_mode_disp((LONG)ti->Cur);
    Moji_SelectMode(1, 1, 0x14, Flg);
}

static VOID Title_game_mode_sel(VOID)
{
    static ULONG Game_mode_flg;   // row slide direction: 0 on opening, set to 1 when the sub-menu closes
    TITLE_WORK* ti = &Ti;  // local alias for the global title work state

    switch (ti->Sub_rtn2)
    {
    case 0:
        ti->Moji_kido = 0x80;
        ti->Disp_add = 2;
        ti->Moji_move_cnt = 0;
        ti->Moji_kido2 = 0;
        ti->Disp_cnt = 0;
        Game_mode_flg = 0;
        ti->Sub_rtn2 = 1;
    case 1:
        ti->Moji_kido -= 16;
        ti->Moji_kido2 += 16;
        if (++ti->Moji_move_cnt == 8)
        {
            ti->Moji_kido = 0;
            ti->Moji_kido2 = 0x80;
            ti->Sub_rtn2++;
        }
        break;
    case 2:
        if ((LONG)G.System_flg < 0)
        {
#ifdef LOCALE_JA_JP
            if (((G.Padd1 & PAD_DOWN) != 0) && (ti->Cur < 2))
#else
            if (((G.Padd1 & PAD_DOWN) != 0) && (ti->Cur == 0))
#endif
            {
                ti->Cur++;
                Snd_se_stad(SOUND_CORE_CURSOR, NULL);
            }
            if (((G.Padd1 & PAD_UP) != 0) && (ti->Cur != 0))
            {
                ti->Cur--;
                Snd_se_stad(SOUND_CORE_CURSOR, NULL);
            }
        }
        Title_disp_flicker();
        if ((G.Key_trg & KEY_CANCEL) != 0)
        {
            Snd_se_stad(SOUND_CORE_CANCEL, NULL);
            ti->Sub_rtn2 = 3;
        }
        if (((G.Key_trg & KEY_CONFIRM) != 0) || ((G.Padd_trg & PAD_START) != 0))
        {
#ifdef LOCALE_JA_JP
            switch (ti->Cur)
            {
            case 0:
                G.System_flg |= SYS_ALT_DATA_SET;
                goto Start_game;
            case 1:
                G.System_flg |= SYS_ARRANGE | SYS_EASY_MODE;
            Start_game:
                ti->Sel_mode = 1;
                ti->Sub_rtn1 = 3;
                G.System_flg |= SYS_NEW_GAME;
                Pad_vib_set0(7, 0);
                Pad_vib_set1(9, 0xFF, 0);
                Pad_vib_fade_set(4, 0xFF, 0x3C, 10);
                break;
            default:
                Snd_se_stad(SOUND_CORE_CANCEL, NULL);
                ti->Sub_rtn2 = 3;
                break;
            }
#else
            if (ti->Cur == 0)
            {
                ti->Sel_mode = 1;
                ti->Sub_rtn1 = 3;
                G.System_flg |= SYS_ARRANGE | SYS_EASY_MODE;
                G.System_flg |= SYS_NEW_GAME;
                Pad_vib_set0(7, 0);
                Pad_vib_set1(9, 0xFF, 0);
                Pad_vib_fade_set(4, 0xFF, 0x3C, 10);
            }
            else
            {
                Snd_se_stad(SOUND_CORE_CANCEL, NULL);
                ti->Sub_rtn2 = 3;
            }
#endif
        }
        break;
    case 3:
        Game_mode_flg = 1;
        ti->Disp_cnt = 0;
        ti->Moji_move_cnt--;
        ti->Moji_kido += 16;
        ti->Moji_kido2 -= 16;
        if (ti->Moji_move_cnt == 0)
        {
            ti->Moji_kido = 0x80;
            ti->Moji_kido2 = 0;
            ti->Cur = 2;
            ti->Sub_rtn1 = 0;
            ti->Sub_rtn2 = 0;
            ti->Sub_rtn3 = 0;
        }
        break;
    }
    Moji_Game_mode((ULONG)ti->Cur);
    Moji_SelectMode(2, 2, 0x21, Game_mode_flg);
}

VOID Title_sel_sound(VOID)
{
    static ULONG Flg;             // row slide direction: 0 on opening, set to 1 when the sub-menu closes
    TITLE_WORK* ti = &Ti;  // local alias for the global title work state

    switch (ti->Sub_rtn2)
    {
    case 0:
        ti->Moji_kido = 0x80;
        ti->Disp_add = 2;
        ti->Moji_move_cnt = 0;
        ti->Moji_kido2 = 0;
        ti->Disp_cnt = 0;
        Flg = 0;
        ti->Sub_rtn2 = 1;
    case 1:
        ti->Moji_kido -= 16;
        ti->Moji_kido2 += 16;
        if (++ti->Moji_move_cnt == 8)
        {
            ti->Moji_kido = 0;
            ti->Moji_kido2 = 0x80;
            ti->Sub_rtn2++;
        }
        break;
    case 2:
        if ((G.Padd1_trg & PAD_DOWN) != 0)
        {
            if (ti->Cur == 0)
            {
                ti->Cur++;
                Snd_se_stad(SOUND_CORE_CURSOR, NULL);
            }
        }
        if ((G.Padd1_trg & PAD_UP) != 0)
        {
            if (ti->Cur != 0)
            {
                ti->Cur--;
                Snd_se_stad(SOUND_CORE_CURSOR, NULL);
            }
        }
        if (ti->Cur == 0)
        {
            if (((G.Padd1_trg & PAD_LEFT) != 0) && ((G.Sound_mode & SOUND_MODE_MONO) != 0))
            {
                G.Sound_mode &= ~SOUND_MODE_MONO;
                Snd_se_stad(SOUND_CORE_CURSOR, NULL);
            }
            if (((G.Padd1_trg & PAD_RIGHT) != 0) && ((G.Sound_mode & SOUND_MODE_MONO) == 0))
            {
                G.Sound_mode |= SOUND_MODE_MONO;
                Snd_se_stad(SOUND_CORE_CURSOR, NULL);
            }
        }
        Title_disp_flicker();
        if ((G.Key_trg & KEY_CANCEL) != 0)
        {
            Snd_se_stad(SOUND_CORE_CANCEL, NULL);
            ti->Sub_rtn2 = 3;
            G.Sound_mode = ti->Stereo_bak;  // Stereo_bak is never given G.Sound_mode, so this clears every option bit
        }
        if (((G.Key_trg & KEY_CONFIRM) != 0) || ((G.Padd_trg & PAD_START) != 0))
        {
            Snd_sys_stereo(G.Sound_mode);
            if (ti->Cur == 0)
            {
                Snd_se_stad(SOUND_CORE_CONFIRM, NULL);
            }
            else
            {
                Snd_se_stad(SOUND_CORE_CANCEL, NULL);
            }
            ti->Sub_rtn2 = 3;
        }
        break;
    case 3:
        Flg = 1;
        ti->Disp_cnt = 0;
        ti->Disp_add = 2;
        ti->Moji_move_cnt--;
        ti->Moji_kido += 16;
        ti->Moji_kido2 -= 16;
        if (ti->Moji_move_cnt == 0)
        {
            ti->Moji_kido = 0x80;
            ti->Moji_kido2 = 0;
            ti->Cur = 2;
            ti->Sub_rtn1 = 0;
            ti->Sub_rtn2 = 0;
        }
        break;
    }
    Moji_Sound((ULONG)ti->Cur);
    Moji_SelectMode(2, 2, 0x2F, Flg);
}

VOID Title_main_load(VOID)
{
    ULONG sys_flg;  // snapshot of G.System_flg taken after the load task returns
    ULONG new_flg;  // sys_flg with SYS_CARD_LOAD cleared

    Main.Scrl_type = 0;
    G.System_flg |= SYS_CARD_LOAD;
    Task_lexecute(1, 1);
    Task_sleep(1);
    sys_flg = G.System_flg;
    Main.Scrl_type = 1;
    if ((sys_flg & SYS_CARD_LOAD) != 0)
    {
        new_flg = sys_flg & ~SYS_CARD_LOAD;
        G.System_flg = new_flg;
        if ((sys_flg & SYS_TIMER) != 0)
        {
            Ti.Main_rtn = 3;
        }
        else if ((new_flg & SYS_EX_BATTLE) != 0)
        {
            Ti.Main_rtn = 5;
        }
        else
        {
            Title_bg_reload();
            Ti.Main_rtn = 1;
        }
    }
    else
    {
        G.System_flg = sys_flg & ~SYS_NEW_GAME;
        Ti.Sub_rtn0 = 3;
    }
}

VOID Title_main_option(VOID)
{
    ULONG* pFlg = &G.System_flg;  // cached for both the set and the clear below

    *pFlg |= SYS_CONFIG;
    Task_lexecute(1, 4);
    Task_sleep(1);
    Main.Scrl_type = 1;
    *pFlg &= ~SYS_CONFIG;
    Title_bg_reload();
    Ti.Main_rtn = 1;
}

VOID Title_main_information(VOID)
{
}

VOID Title_spy_init(VOID)
{
    TITLE_WORK* ti = &Ti;  // local alias for the global title work state

    Main.Vloop = 0;
    if ((G.System_flg & SYS_TOFU_SURVIVOR) != 0)
    {
        Snd_sys_core_set(19, 0);
        Cd_read(TOFULOGO_TIM, TITLE_TIM_BUF, 0, (UCHAR*)"Toufu logo");
    }
    else
    {
        Snd_sys_core_set(18, 0);
        Cd_read(SPY_LOGO_TIM, TITLE_TIM_BUF, 0, (UCHAR*)"Spy logo");
    }
    Set_Ctpage(11, 28);
    Mapping_tim(TITLE_TIM_BUF);
    Main.Scrl_type = 1;
    Fade_set(FADE_ATTR(3, FADE_BLEND_SUB), 0, FADE_MASK_RGB, 0);
    Fade_adjust(3, 0x7C00, RGB(0, 0, 0), NULL);
    if ((G.System_flg & SYS_TOFU_SURVIVOR) != 0)
    {
        Cd_read(TITLE_O2_TIM, SCRL_BUF, 0, (UCHAR*)"Title_o2");
    }
    else
    {
        Cd_read(TITLE_O_TIM, SCRL_BUF, 0, (UCHAR*)"Title_o");
    }
    Moji_set_work();
    ti->Disp_add = 2;
    ti->Bg_y = 0xF0;
    ti->Fade_val = 0;
    ti->Fade_add = 0;
    ti->Fade_val2 = 0;
    ti->Cur = 0;
    ti->Add = 0;
    ti->Kido = 0;
    ti->Disp_cnt = 0;
    ti->Sub_rtn0 = 0;
    ti->Sub_rtn1 = 0;
    ti->Sub_rtn2 = 0;
    ti->Sub_rtn3 = 0;
    ti->Moji_kido = 0;
    ti->Moji_kido2 = 0;
    ti->Tile_kido = 0;
    ti->Bg_cnt = -1;
    ti->Main_rtn++;
    Bg_set_mode(BG_MODE_ROOM, RGB(0, 0, 0));
    Fade_off(0);
}

VOID Title_spy_main(VOID)
{
    Title_spy_tbl[Ti.Sub_rtn0]();
}

static VOID Spy_sub0(VOID)
{
    TITLE_WORK* ti = &Ti;  // local alias for the global title work state

    Fade_adjust(3, 0x7C00, RGB(0, 0, 0), NULL);
    switch (ti->Sub_rtn1)
    {
    case 0:
        ti->Moji_kido += 2;
        Title_logo_disp(0, ti->Moji_kido, 1);
        if (ti->Moji_kido >= 0x80)
        {
            ti->Moji_kido = 0x80;
            ti->Sub_rtn1++;
        }
        break;
    case 1:
        ti->Moji_kido2++;
        Title_logo_disp(ti->Moji_kido2, 0x80, 1);
        if (ti->Moji_kido2 >= 0x80)
        {
            ti->Moji_kido2 = 0x80;
            ti->Add = -0x100;
            ti->Kido = 0x5A00;
            ti->Sub_rtn1++;
        }
        break;
    case 2:
        Title_logo_disp(0x80, 0x80, 1);
        ti->Kido += ti->Add;
        Fade_adjust(3, ti->Kido, RGB(0, 0, 0), NULL);
        if (Fade_status(3) != 0)
        {
            Snd_se_stad(SOUND_CORE_CONFIRM, NULL);
            ti->Kido = -1;
            ti->Add = 0;
            ti->Sub_rtn0 = 1;
        }
        break;
    }
    if ((G.Padd1_trg & (PAD_START | PAD_L2 | PAD_R2 | PAD_L1 | PAD_R1 | PAD_TRIANGLE | PAD_CIRCLE | PAD_X | PAD_SQUARE | PAD_SELECT)) != 0)
    {
        Snd_se_stad(SOUND_CORE_CONFIRM, NULL);
        ti->Add = -0x1000;
        ti->Sub_rtn0++;  // gives 2 if case 2 above has just set 1; Title_spy_tbl has entries 0 and 1 only
        if (ti->Kido == 0)
        {
            ti->Kido = 0x5A00;
        }
    }
}

static VOID Spy_sel(VOID)
{
    TITLE_WORK* ti = &Ti;  // local alias for the global title work state

    ti->Kido += ti->Add;
    Fade_adjust(3, ti->Kido, RGB(0, 0, 0), NULL);
    if (Fade_status(3) != 0)
    {
        ti->Add = 0;
        ti->Kido = -1;
    }
    if (((G.Key_trg & KEY_CONFIRM) != 0) || ((G.Padd_trg & PAD_START) != 0))
    {
        if (Fade_status(3) != 0)
        {
            if (ti->Cur == 0)
            {
                ti->Main_rtn = 2;
                ti->Sub_rtn0 = 3;
                G.System_flg |= SYS_NEW_GAME;
                if ((G.System_flg & SYS_TOFU_SURVIVOR) != 0)
                {
                    Pad_vib_set0(7, 0);
                    Pad_vib_set1(9, 0xFF, 0);
                    Pad_vib_fade_set(4, 0xFF, 0x3C, 10);
                    Pad_vib_set1(0x14, 0x78, 0x1E);
                    Pad_vib_fade_set(0x10, 0x78, 0x32, 0x32);
                }
                else
                {
                    Pad_vib_set0(7, 0);
                    Pad_vib_set1(9, 0xFF, 0);
                    Pad_vib_fade_set(4, 0xFF, 0x3C, 10);
                }
                Snd_se_stad(SOUND_CORE_TITLE_DECIDE, NULL);
                Fade_set(FADE_ATTR(0, FADE_BLEND_ADD), -0x800, FADE_MASK_RGB, 1);
                while (Fade_status(0) == 0)
                {
                    Title_logo_disp(0x80, 0x80, 0);
                    Moji_spy_disp();
                    Task_sleep(1);
                }
                Fade_set(FADE_ATTR(0, FADE_BLEND_SUB), 0x80, FADE_MASK_RGB, 1);
            }
            else
            {
                ti->Main_rtn = 1;
                Snd_se_stad(SOUND_CORE_CANCEL, NULL);
                G.System_flg &= ~SYS_TIMER;
                G.System_flg &= ~SYS_TOFU_SURVIVOR;
                Fade_set(FADE_ATTR(0, FADE_BLEND_SUB), 0x1800, FADE_MASK_RGB, 1);
            }
            Fade_adjust(0, 0x200, RGB(16, 16, 16), NULL);
            while (Fade_status(0) == 0)
            {
                Title_logo_disp(0x80, 0x80, 0);
                Moji_spy_disp();
                Task_sleep(1);
            }
            Fade_set(FADE_ATTR(0, FADE_BLEND_SUB), 0, FADE_MASK_RGB, 1);
            Fade_adjust(0, 0x7FFF, RGB(255, 255, 255), NULL);
            Task_sleep(1);
            if (ti->Cur != 0)
            {
                Snd_sys_core_set(TITLE_CORE_BANK, 0);
            }
            Title_bg_reload();
            return;
        }
        ti->Add = -0x1000;
    }
    Title_disp_flicker();
    if (((G.Padd1_trg & PAD_UP) != 0) && (ti->Cur == 1))
    {
        Snd_se_stad(SOUND_CORE_CURSOR, NULL);
        ti->Cur = 0;
    }
    if (((G.Padd1_trg & PAD_DOWN) != 0) && (ti->Cur == 0))
    {
        Snd_se_stad(SOUND_CORE_CURSOR, NULL);
        ti->Cur = 1;
    }
    ti->Moji_kido += 16;
    if (ti->Moji_kido >= 0x80)
    {
        ti->Moji_kido = 0x80;
    }
    ti->Moji_kido2 += 16;
    if (ti->Moji_kido2 >= 0x80)
    {
        ti->Moji_kido2 = 0x80;
    }
    Title_logo_disp(ti->Moji_kido2, ti->Moji_kido, 1);
    Moji_spy_disp();
}

static VOID Title_information(VOID)
{
    ULONG fade_sts;  // Fade_status result, nonzero once the fade has finished
    LONG i;  // frame buffer index during setup, tile index in the draw loop
    LONG j;  // tile index during setup
    LONG state;  // 0 fade-in wait, 1 input, 2 slide right, 3 slide left, 4 fade-out start, 5 fade-out wait, 6 movie
    LONG choice;  // 0 none or cancel, 1 play movie 5, 2 set SYS_TIMER
    LONG move_cnt;  // slide step counter 8..0 driving the quartic ease
    LONG ofs_x;  // shift of the edge between the two information tiles, 0 to 0x94
    LONG side;  // selected side, 0 left and 1 right

    Task_suspend(0);
    Fade_set(FADE_ATTR(0, FADE_BLEND_SUB), 0x555, FADE_MASK_RGB, 0);
    Fade_adjust(0, 0, RGB(0, 0, 0), NULL);
    while (1)
    {
        fade_sts = Fade_status(0);
        if (fade_sts != 0)
        {
            break;
        }
        Task_sleep(1);
    }
    for (i = 0; i < 2; i++)
    {
        for (j = 0; j < 2; j++)
        {
            USHORT tpage;  // texture page for the semi-transparent tile draw mode
            SetTile(&Frame[i][j]);
            SetSemiTrans(&Frame[i][j], 1);
            tpage = GetTPage(1, 2, 0x200, 0);
            SetDrawMode(&Frame_d[i][j], 0, 0, (ULONG)tpage, NULL);
        }
    }
    // re-entered by goto below instead of looping; move_cnt is first assigned in state 1
Title_info_restart:
    {
        Fade_set(FADE_ATTR(0, FADE_BLEND_SUB), -0x554, FADE_MASK_RGB, 0);
        Fade_adjust(0, 0, RGB(0, 0, 0), NULL);  // sets the level to 0, so this fade ends after one step
        side = 0;
        ofs_x = 0;
        state = 0;
        choice = 0;
        while (1)
        {
            switch (state)
            {
            case 0:
                fade_sts = Fade_status(0);
                if (fade_sts != 0)
                {
                    state = 1;
                }
                break;
            case 1:
                move_cnt = 8;
                if ((side == 0) && ((G.Padd1_trg & PAD_RIGHT) != 0))
                {
                    Snd_se_stad(SOUND_CORE_CURSOR, NULL);
                    state = 2;
                }
                if ((side == 1) && ((G.Padd1_trg & PAD_LEFT) != 0))
                {
                    Snd_se_stad(SOUND_CORE_CURSOR, NULL);
                    state = 3;
                }
                if (((G.Key_trg & KEY_CONFIRM) != 0) || ((G.Padd_trg & PAD_START) != 0))
                {
                    if (side == 0)
                    {
                        Snd_se_stad(SOUND_CORE_CONFIRM, NULL);
                        choice = 1;
                    }
                    else
                    {
                        Snd_se_stad(SOUND_CORE_CONFIRM, NULL);
                        choice = 2;
                    }
                    state = 4;
                }
                if ((G.Key_trg & KEY_CANCEL) != 0)
                {
                    Snd_se_stad(SOUND_CORE_CANCEL, NULL);
                    Ti.Main_rtn = 1;
                    state = 4;
                }
                break;
            case 2:
                side = 1;
                ofs_x = 0x94 - (0x94 * move_cnt * move_cnt * move_cnt * move_cnt) / 0x1000;
                move_cnt--;
                if (move_cnt < 0)
                {
                    state = 0;
                }
                break;
            case 3:
                side = 0;
                ofs_x = (0x94 * move_cnt * move_cnt * move_cnt * move_cnt) / 0x1000;
                move_cnt--;
                if (move_cnt < 0)
                {
                    state = 0;
                }
                break;
            case 4:
                Fade_set(FADE_ATTR(0, FADE_BLEND_SUB), 0x555, FADE_MASK_RGB, 0);
                Fade_adjust(0, 0, RGB(0, 0, 0), NULL);
                state = 5;
                /* fall through */
            case 5:
                fade_sts = Fade_status(0);
                if (fade_sts != 0)
                {
                    Bg_set_mode(BG_MODE_CLEAR, RGB(0, 0, 0));
                    switch (choice)
                    {
                    case 1:
                        state = 6;
                        Init_movie_work(5);
                        break;
                    case 2:
                        G.System_flg |= SYS_TIMER;
                        /* fall through */
                    case 0:
                        Task_signal(0);
                        Task_exit();
                        break;
                    }
                }
                break;
            case 6:
                while ((G.System_flg & SYS_MOVIE) != 0)
                {
                    Task_sleep(1);
                }
                Bg_set_mode(BG_MODE_ROOM, RGB(0, 0, 0));
                Fade_adjust(0, 0x7FFF, RGB(255, 255, 255), NULL);
                goto Title_info_restart;
            }
            Frame[G.Cbuf_id][0].w = ofs_x + 0x14;
            Frame[G.Cbuf_id][1].x0 = ofs_x + 0x98;
            Frame[G.Cbuf_id][1].w = 0xA8 - ofs_x;
            for (i = 0; i < 2; i++)
            {
                AddPrim(G.pOt1 + 1, &Frame[G.Cbuf_id][i]);
                AddPrim(G.pOt1 + 1, &Frame_d[G.Cbuf_id][i]);
            }
            Task_sleep(1);
        }
    }
}

VOID Init_tbl_load(VOID)
{
    register GLOBAL* pG = &G;  // local alias for global G state
    UCHAR (*Init_tbl)[sizeof(SAVE_DATA)] = (UCHAR (*)[sizeof(SAVE_DATA)])TITLE_INIT_TBL_BUF;  // save-data init table buffer

    G.pFree_work = TITLE_FREE_WORK_BASE;
    Cd_read(INIT_TBL_DAT, (ULONG*)Init_tbl, 0, (UCHAR*)"Init tbl");
    memcpy16((ULONG*)&pG->SaveData, (ULONG*)Init_tbl[G.Dummy8[1]], sizeof(SAVE_DATA));
}

VOID Moji_set_work(VOID)
{
    register ULONG i;  // Title_prim index
    register ULONG j;  // draw-buffer index
    USHORT tpage;  // texture page of the current Moji_work_tbl entry
    SPRT* p;  // sprite of the entry being initialised
    SPRT2* pp;       // Title_prim entry being initialised
    DR_MODE* dr;  // draw-mode packet of that entry

    for (j = 0; j < 2; j++)
    {
        for (i = 0; i < CELL_NUM; i++)
        {
            pp = &Title_prim[i];
            p = &pp->Sp[j];
            dr = &pp->Dm[j];
            *(UINT*)&p->r0 = 0x808080;  // r0, g0, b0 = 0x80, code = 0, in one store
            p->x0 = Moji_work_tbl[i].x;
            p->y0 = Moji_work_tbl[i].y;
            p->w  = Moji_work_tbl[i].w;
            p->h  = Moji_work_tbl[i].h;
            p->u0 = Moji_work_tbl[i].u;
            p->v0 = Moji_work_tbl[i].v;
            p->clut = (Moji_work_tbl[i].clut_y + 0x1E0) * 0x40;
            SetSprt(p);
            SetSemiTrans(p, (ULONG)Moji_work_tbl[i].flg);
            tpage = GetTPage(1, (ULONG)Moji_work_tbl[i].rate, (ULONG)Moji_work_tbl[i].clut_x << 6, 0);
            SetDrawMode(dr, 0, 0, (ULONG)tpage, NULL);
        }
    }
    if ((G.System_flg & SYS_TOFU_SURVIVOR) != 0)
    {
        SPRT2* pt = Title_prim;       // local alias for the Title prim buffer base
        pt[CELL_LOGO + 4].Sp[0].x0 += 0x10;
        pt[CELL_LOGO + 4].Sp[0].y0 = pt[CELL_LOGO + 4].Sp[0].y0 + -4;
        pt[CELL_LOGO + 4].Sp[1].x0 += 0x10;
        pt[CELL_LOGO + 4].Sp[1].y0 = pt[CELL_LOGO + 4].Sp[1].y0 + -4;
    }
}

VOID Moji_SelectMode(ULONG Mode, ULONG No, ULONG Dis, ULONG Flg)
{
    ULONG row_idx;  // row index
    ULONG col_idx;  // column index
    ULONG move_pos;  // animation step 0-8 fed to the quartic ease
    UCHAR kido_save;  // copy of Moji_kido applied to the rows that are not moving
    CHAR disp_col;  // pulsing brightness, Disp_cnt + 0x80, of the selected entry
    SPRT* p;  // sprite being updated

    if (Flg != 0)
    {
        move_pos = Ti.Moji_move_cnt;
    }
    else
    {
        move_pos = 8 - Ti.Moji_move_cnt;
    }
    for (row_idx = 0; row_idx < 4; row_idx++)
    {
        for (col_idx = 0; col_idx < 2; col_idx++)
        {
            p = &Title_prim[row_idx * 2 + col_idx].Sp[G.Cbuf_id];
            p->y0 = Moji_work_tbl[row_idx * 2 + col_idx].y;
            p->b0 = 0x80;
            p->g0 = 0x80;
            p->r0 = 0x80;
            if (Ti.Moji_move_cnt != 0)
            {
                if (row_idx == No)
                {
                    if (Flg != 0)
                    {
                        p->y0 -= Dis * move_pos * move_pos * move_pos * move_pos >> 0xC;
                    }
                    else
                    {
                        p->y0 -= Dis - (Dis * move_pos * move_pos * move_pos * move_pos >> 0xC);
                    }
                }
                else
                {
                    kido_save = Ti.Moji_kido;
                    p->b0 = kido_save;
                    p->g0 = kido_save;
                    p->r0 = kido_save;
                }
            }
            // the column test and cell expression are kept even though both arms are equal here
            if (row_idx == Mode)
            {
                if (Ti.Moji_move_cnt == 8)
                {
                    if (col_idx == 0)
                    {
                        Title_prim[row_idx * 2 + col_idx].Sp[G.Cbuf_id].clut = 0x7F80;
                    }
                    else
                    {
                        Title_prim[row_idx * 2 + col_idx].Sp[G.Cbuf_id].clut = 0x7F80;
                    }
                }
                else
                {
                    if (col_idx == 0)
                    {
                        Title_prim[row_idx * 2 + col_idx].Sp[G.Cbuf_id].clut = 0x7F80;
                    }
                    else
                    {
                        Title_prim[row_idx * 2 + col_idx].Sp[G.Cbuf_id].clut = 0x7F80;
                    }
                    disp_col = Ti.Disp_cnt + 0x80;
                    p->b0 = disp_col;
                    p->g0 = disp_col;
                    p->r0 = disp_col;
                }
            }
            else
            {
                Title_prim[row_idx * 2 + col_idx].Sp[G.Cbuf_id].clut = 0x7F8C;
            }
            AddPrim(G.pOt1 + 1, p);
            AddPrim(G.pOt1 + 1, (VOID*)&Title_prim[row_idx * 2 + col_idx].Dm[G.Cbuf_id]);
        }
    }
}

static VOID Moji_mode_disp(LONG Mode)
{
    register ULONG i;  // entry index
    register ULONG j;  // cell within the two-cell entry
    register LONG k;  // index of the highlighted entry within the cell group, 0 to 2
    register SPRT* pSp;  // sprite of the cell being updated
    UCHAR kido;  // copy of Moji_kido2 applied to all three colour channels
    CHAR disp_col;  // highlight brightness, Moji_kido2 + Disp_cnt
    LONG cell;  // first Title_prim cell of the group plus the column
    LONG ofs;  // cell offset of the current row (row * 2)

    for (i = 0; i < 3; i++)
    {
        for (j = 0; j < 2; j++)
        {
            cell = j + 8;
            pSp = &Title_prim[i * 2 + cell].Sp[G.Cbuf_id];
            kido = Ti.Moji_kido2;
            pSp->b0 = kido;
            pSp->g0 = kido;
            pSp->r0 = kido;
        }
    }
    // k is only set for Mode 0 and 1. In case 0 both arms of each column test are equal and the test
    // is kept as written; in case 1 they differ: cell 12 gets CLUT 0x7F80 and cell 13 gets 0x7F8C
    for (j = 0; j < 2; j++)
    {
        switch (Mode)
        {
        case 0:
            if (Ti.Rookie_flg == 1)
            {
                Title_prim[j + 8].Sp[G.Cbuf_id].clut = 0x7F8C;
                if (j == 0)
                {
                    Title_prim[j + 10].Sp[G.Cbuf_id].clut = 0x7F80;
                }
                else
                {
                    Title_prim[j + 10].Sp[G.Cbuf_id].clut = 0x7F80;
                }
                k = 1;
            }
            else
            {
                Title_prim[j + 10].Sp[G.Cbuf_id].clut = 0x7F8C;
                if (j == 0)
                {
                    Title_prim[j + 8].Sp[G.Cbuf_id].clut = 0x7F80;
                }
                else
                {
                    Title_prim[j + 8].Sp[G.Cbuf_id].clut = 0x7F80;
                }
                k = 0;
            }
            Title_prim[j + 12].Sp[G.Cbuf_id].clut = 0x7F8C;
            break;
        case 1:
            Title_prim[j + 8].Sp[G.Cbuf_id].clut = 0x7F8C;
            Title_prim[j + 10].Sp[G.Cbuf_id].clut = 0x7F8C;
            if (j == 0)
            {
                Title_prim[j + 12].Sp[G.Cbuf_id].clut = 0x7F80;
            }
            else
            {
                Title_prim[j + 12].Sp[G.Cbuf_id].clut = 0x7F8C;
            }
            k = 2;
            break;
        }
    }
    pSp = &Title_prim[k * 2 + 8].Sp[G.Cbuf_id];
    disp_col = Ti.Moji_kido2 + Ti.Disp_cnt;
    pSp->b0 = disp_col;
    pSp->g0 = disp_col;
    pSp->r0 = disp_col;
    for (i = 0; i < 3; i++)
    {
        for (j = 0, ofs = i * 2; j < 2; j++)
        {
            LONG c3 = j + 8;  // Title_prim cell of the column within the group

            AddPrim(G.pOt1 + 1, (VOID*)&Title_prim[ofs + c3].Sp[G.Cbuf_id]);
            AddPrim(G.pOt1 + 1, (VOID*)&Title_prim[ofs + c3].Dm[G.Cbuf_id]);
        }
    }
}

VOID Moji_Game_mode(register ULONG Mode)
{
    register ULONG i;  // row index
    register ULONG j;  // column index within the row
    register ULONG k;  // row of the highlighted entry within the cell group
    register SPRT* pSp;  // sprite of the cell being updated
    UCHAR kido;  // copy of Moji_kido2 applied to all three colour channels
    CHAR disp_col;  // highlight brightness, Moji_kido2 + Disp_cnt
    LONG cell;  // first Title_prim cell of the group plus the column
    LONG ofs;  // cell offset of the current row (row * 2)

    for (i = 0; i < MOJI_GAME_MODE_NUM; i++)
    {
        for (j = 0; j < 2; j++)
        {
            cell = j + CELL_GAME_MODE;
            pSp = &Title_prim[i * 2 + cell].Sp[G.Cbuf_id];
            kido = Ti.Moji_kido2;
            pSp->b0 = kido;
            pSp->g0 = kido;
            pSp->r0 = kido;
        }
    }
#ifdef LOCALE_JA_JP
    // k is only set for Mode 0 to 2; both arms of each column test are equal and the test is kept as
    // written
    for (j = 0; j < 2; j++)
    {
        switch (Mode)
        {
        case 0:
            if (j == 0)
            {
                Title_prim[j + CELL_GAME_MODE].Sp[G.Cbuf_id].clut = 0x7F80;
            }
            else
            {
                Title_prim[j + CELL_GAME_MODE].Sp[G.Cbuf_id].clut = 0x7F80;
            }
            k = 0;
            Title_prim[j + (CELL_GAME_MODE + 2)].Sp[G.Cbuf_id].clut = 0x7F8C;
            Title_prim[j + (CELL_GAME_MODE + 4)].Sp[G.Cbuf_id].clut = 0x7F8C;
            break;
        case 1:
            Title_prim[j + CELL_GAME_MODE].Sp[G.Cbuf_id].clut = 0x7F8C;
            if (j == 0)
            {
                Title_prim[j + (CELL_GAME_MODE + 2)].Sp[G.Cbuf_id].clut = 0x7F80;
            }
            else
            {
                Title_prim[j + (CELL_GAME_MODE + 2)].Sp[G.Cbuf_id].clut = 0x7F80;
            }
            k = 1;
            Title_prim[j + (CELL_GAME_MODE + 4)].Sp[G.Cbuf_id].clut = 0x7F8C;
            break;
        case 2:
            Title_prim[j + CELL_GAME_MODE].Sp[G.Cbuf_id].clut = 0x7F8C;
            Title_prim[j + (CELL_GAME_MODE + 2)].Sp[G.Cbuf_id].clut = 0x7F8C;
            if (j == 0)
            {
                Title_prim[j + (CELL_GAME_MODE + 4)].Sp[G.Cbuf_id].clut = 0x7F80;
            }
            else
            {
                Title_prim[j + (CELL_GAME_MODE + 4)].Sp[G.Cbuf_id].clut = 0x7F80;
            }
            k = 2;
            break;
        }
    }
#else
    // k is only set for Mode 0 and 1. In case 0 both arms of the column test are equal and the test
    // is kept as written; in case 1 the second arm indexes j + CELL_GAME_MODE instead of
    // j + (CELL_GAME_MODE + 2), so cell CELL_GAME_MODE + 1 gets CLUT 0x7F80 and cell
    // CELL_GAME_MODE + 3 is not written
    for (j = 0; j < 2; j++)
    {
        switch (Mode)
        {
        case 0:
            if (j == 0)
            {
                Title_prim[j + CELL_GAME_MODE].Sp[G.Cbuf_id].clut = 0x7F80;
            }
            else
            {
                Title_prim[j + CELL_GAME_MODE].Sp[G.Cbuf_id].clut = 0x7F80;
            }
            k = 0;
            Title_prim[j + (CELL_GAME_MODE + 2)].Sp[G.Cbuf_id].clut = 0x7F8C;
            break;
        case 1:
            Title_prim[j + CELL_GAME_MODE].Sp[G.Cbuf_id].clut = 0x7F8C;
            if (j == 0)
            {
                Title_prim[j + (CELL_GAME_MODE + 2)].Sp[G.Cbuf_id].clut = 0x7F80;
            }
            else
            {
                Title_prim[j + CELL_GAME_MODE].Sp[G.Cbuf_id].clut = 0x7F80;
            }
            k = 1;
            break;
        }
    }
#endif
    pSp = &Title_prim[k * 2 + CELL_GAME_MODE].Sp[G.Cbuf_id];
    disp_col = Ti.Moji_kido2 + Ti.Disp_cnt;
    pSp->b0 = disp_col;
    pSp->g0 = disp_col;
    pSp->r0 = disp_col;
    for (i = 0; i < MOJI_GAME_MODE_NUM; i++)
    {
        for (j = 0, ofs = i * 2; j < 2; j++)
        {
            LONG c3 = j + CELL_GAME_MODE;  // Title_prim cell of the column within the group

            AddPrim(G.pOt1 + 1, (VOID*)&Title_prim[ofs + c3].Sp[G.Cbuf_id]);
            AddPrim(G.pOt1 + 1, (VOID*)&Title_prim[ofs + c3].Dm[G.Cbuf_id]);
        }
    }
}

VOID Moji_Sound(register ULONG Mode)
{
    register ULONG i;  // entry index
    register ULONG j;  // cell within the two-cell entry
    register ULONG k;  // index of the highlighted entry within the cell group, 0 to 2
    register SPRT* pSp;  // sprite of the cell being updated
    UCHAR kido;  // copy of Moji_kido2 applied to all three colour channels
    CHAR disp_col;  // highlight brightness, Moji_kido2 + Disp_cnt
    LONG cell;  // first Title_prim cell of the group plus the column
    LONG ofs;  // cell offset of the current row (row * 2)

    for (i = 0; i < 3; i++)
    {
        for (j = 0; j < 2; j++)
        {
            cell = j + CELL_SOUND;
            pSp = &Title_prim[i * 2 + cell].Sp[G.Cbuf_id];
            kido = Ti.Moji_kido2;
            pSp->b0 = kido;
            pSp->g0 = kido;
            pSp->r0 = kido;
        }
    }
    // for Mode 0 both arms of each column test are equal and the test is kept as written; for other
    // modes they differ: cell CELL_SOUND + 4 gets CLUT 0x7F80 and cell CELL_SOUND + 5 gets 0x7F8C
    for (j = 0; j < 2; j++)
    {
        if (Mode == 0)
        {
            if ((G.Sound_mode & SOUND_MODE_MONO) != 0)
            {
                Title_prim[j + CELL_SOUND].Sp[G.Cbuf_id].clut = 0x7F8C;
                if (j == 0)
                {
                    Title_prim[j + (CELL_SOUND + 2)].Sp[G.Cbuf_id].clut = 0x7F80;
                }
                else
                {
                    Title_prim[j + (CELL_SOUND + 2)].Sp[G.Cbuf_id].clut = 0x7F80;
                }
                k = 1;
            }
            else
            {
                if (j == 0)
                {
                    Title_prim[j + CELL_SOUND].Sp[G.Cbuf_id].clut = 0x7F80;
                }
                else
                {
                    Title_prim[j + CELL_SOUND].Sp[G.Cbuf_id].clut = 0x7F80;
                }
                k = 0;
                Title_prim[j + (CELL_SOUND + 2)].Sp[G.Cbuf_id].clut = 0x7F8C;
            }
            Title_prim[j + (CELL_SOUND + 4)].Sp[G.Cbuf_id].clut = 0x7F8C;
        }
        else
        {
            Title_prim[j + CELL_SOUND].Sp[G.Cbuf_id].clut = 0x7F8C;
            Title_prim[j + (CELL_SOUND + 2)].Sp[G.Cbuf_id].clut = 0x7F8C;
            if (j == 0)
            {
                Title_prim[j + (CELL_SOUND + 4)].Sp[G.Cbuf_id].clut = 0x7F80;
            }
            else
            {
                Title_prim[j + (CELL_SOUND + 4)].Sp[G.Cbuf_id].clut = 0x7F8C;
            }
            k = 2;
        }
    }
    pSp = &Title_prim[k * 2 + CELL_SOUND].Sp[G.Cbuf_id];
    disp_col = Ti.Moji_kido2 + Ti.Disp_cnt;
    pSp->b0 = disp_col;
    pSp->g0 = disp_col;
    pSp->r0 = disp_col;
    for (i = 0; i < 3; i++)
    {
        for (j = 0, ofs = i * 2; j < 2; j++)
        {
            LONG c3 = j + CELL_SOUND;  // Title_prim cell of the column within the group

            AddPrim(G.pOt1 + 1, (VOID*)&Title_prim[ofs + c3].Sp[G.Cbuf_id]);
            AddPrim(G.pOt1 + 1, (VOID*)&Title_prim[ofs + c3].Dm[G.Cbuf_id]);
        }
    }
}

static VOID Moji_spy_disp(VOID)
{
    register ULONG i;  // row index
    register ULONG j;  // column index within the row
    register SPRT* pSp;  // sprite of the cell being updated
    CHAR disp_col;  // highlight brightness, Disp_cnt + 0x80

    // empty loop nest with no effect
    for (i = 0; i < 2; i++)
    {
        for (j = 0; j < 2; j++)
        {
        }
    }

    for (i = 0; i < 2; i++)
    {
        for (j = 0; j < 2; j++)
        {
            pSp = &Title_prim[i * 2 + CELL_SPY_SEL + j].Sp[G.Cbuf_id];
            pSp->b0 = 0x80;
            pSp->g0 = 0x80;
            pSp->r0 = 0x80;
            // the column test and cell expression are kept even though both arms are equal here
            if (i == Ti.Cur)
            {
                if (j == 0)
                {
                    Title_prim[i * 2 + CELL_SPY_SEL + j].Sp[G.Cbuf_id].clut = 0x7F80;
                }
                else
                {
                    Title_prim[i * 2 + CELL_SPY_SEL + j].Sp[G.Cbuf_id].clut = 0x7F80;
                }
                disp_col = Ti.Disp_cnt + 0x80;
                pSp->b0 = disp_col;
                pSp->g0 = disp_col;
                pSp->r0 = disp_col;
            }
            else
            {
                Title_prim[i * 2 + CELL_SPY_SEL + j].Sp[G.Cbuf_id].clut = 0x7F8C;
            }
            AddPrim(G.pOt1 + 1, (VOID*)&Title_prim[i * 2 + CELL_SPY_SEL + j].Sp[G.Cbuf_id]);
            AddPrim(G.pOt1 + 1, (VOID*)&Title_prim[i * 2 + CELL_SPY_SEL + j].Dm[G.Cbuf_id]);
        }
    }
}

static VOID Title_logo_disp(ULONG Kido_a, ULONG Kido_b, LONG Semi_trans)
{
    SPRT* pPrim;  // logo sprite being updated
    ULONG cnt;  // index of the logo sprite, Title_prim[CELL_LOGO + cnt]

    cnt = 0;
    do
    {
        pPrim = &Title_prim[cnt + CELL_LOGO].Sp[G.Cbuf_id];
        pPrim->r0 = pPrim->g0 = pPrim->b0 = Kido_a;
        SetSemiTrans(pPrim, Semi_trans);
        AddPrim(G.pOt1 + 2, pPrim);
        AddPrim(G.pOt1 + 2, (VOID*)&Title_prim[cnt + CELL_LOGO].Dm[G.Cbuf_id]);
        cnt++;
    } while (cnt < 4);
    pPrim = &Title_prim[CELL_LOGO + 4].Sp[G.Cbuf_id];
    pPrim->r0 = pPrim->g0 = pPrim->b0 = Kido_b;
    AddPrim(G.pOt1 + 2, pPrim);
    AddPrim(G.pOt1 + 2, (VOID*)&Title_prim[CELL_LOGO + 4].Dm[G.Cbuf_id]);
}

VOID Moji_License(VOID)
{
    // ppOt/ppPrim: reloaded once per AddPrim call below
    ULONG** ppOt = &G.pOt1;
    SPRT2** ppPrim = &Ti.Prim;

    AddPrim(*ppOt + 1, (VOID*)&(*ppPrim)[CELL_LICENSE].Sp[G.Cbuf_id]);
    AddPrim(*ppOt + 1, (VOID*)&(*ppPrim)[CELL_LICENSE].Dm[G.Cbuf_id]);
    Moji_Sample();
}

VOID Moji_Sample(VOID)
{
    // ppOt/ppPrim: reloaded once per AddPrim call below
    ULONG** ppOt = &G.pOt1;
    SPRT2** ppPrim = &Ti.Prim;

    AddPrim(*ppOt + 1, (VOID*)&(*ppPrim)[CELL_SAMPLE].Sp[G.Cbuf_id]);
    AddPrim(*ppOt + 1, (VOID*)&(*ppPrim)[CELL_SAMPLE].Dm[G.Cbuf_id]);
}

static VOID Title_bg_disp(VOID)
{
    SPRT2* pPrim;       // base of the Title_prim array
    SPRT2* pP;       // Title_prim[CELL_BG_FADE], the first fade sprite
    LONG tmp_i;  // copy of Ti.Bg_cnt used for the ease

    if (Ti.Tile_kido != 0)
    {
        Ti.Tile_kido = Ti.Tile_kido + -2;
    }
    if (-1 < Ti.Bg_cnt)
    {
        Ti.Bg_cnt--;
        tmp_i = Ti.Bg_cnt;
        Ti.Bg_y = (SHORT)((tmp_i * 0x2E * tmp_i) / 0x1E4) + -0x2E;
    }
    Title_prim[CELL_BG].Sp[G.Cbuf_id].y0 = Ti.Bg_y + 0x4C;
    Title_prim[CELL_BG + 1].Sp[G.Cbuf_id].y0 = Ti.Bg_y + 0x4C;
    Title_prim[CELL_BG + 2].Sp[G.Cbuf_id].y0 = Ti.Bg_y + 0x4C;
    AddPrim(G.pOt0 + 3, (VOID*)&Title_prim[CELL_BG].Sp[G.Cbuf_id]);
    AddPrim(G.pOt0 + 3, (VOID*)&Title_prim[CELL_BG].Dm[G.Cbuf_id]);
    AddPrim(G.pOt0 + 3, (VOID*)&Title_prim[CELL_BG + 1].Sp[G.Cbuf_id]);
    AddPrim(G.pOt0 + 3, (VOID*)&Title_prim[CELL_BG + 1].Dm[G.Cbuf_id]);
    AddPrim(G.pOt0 + 3, (VOID*)&Title_prim[CELL_BG + 2].Sp[G.Cbuf_id]);
    AddPrim(G.pOt0 + 3, (VOID*)&Title_prim[CELL_BG + 2].Dm[G.Cbuf_id]);
    if ((Ti.Bg_cnt < 0) && (Main.Fade[0].Kido < 1))
    {
        if (Ti.Fade_val < 0x100)
        {
            Ti.Fade_val += (USHORT)Ti.Fade_add;
            if (Ti.Fade_val2 < 0x80)
            {
                Ti.Fade_val2 += (USHORT)Ti.Fade_add;
            }
            if (Ti.Fade_val == 0x100)
            {
                Ti.Fade_val = 0xFF;
                Ti.Fade_add = -4;
            }
        }
        if ((Ti.Fade_add < 0) && (Ti.Fade_val == 0x7F))
        {
            Ti.Fade_add = 0;
            Ti.Fade_val = 0x80;
            Ti.Fade_val2 = 0x80;
        }
    }
    pPrim = Title_prim;
    pP = &pPrim[CELL_BG_FADE];
    if (Ti.Fade_val > 0)
    {
        pP->Sp[G.Cbuf_id].r0 = pP->Sp[G.Cbuf_id].g0 = pP->Sp[G.Cbuf_id].b0 = (UCHAR)Ti.Fade_val;
        pPrim[CELL_BG_FADE + 1].Sp[G.Cbuf_id].r0 = pPrim[CELL_BG_FADE + 1].Sp[G.Cbuf_id].g0 = pPrim[CELL_BG_FADE + 1].Sp[G.Cbuf_id].b0 = (UCHAR)Ti.Fade_val;
        AddPrim(G.pOt0 + 2, (VOID*)&Title_prim[CELL_BG_FADE].Sp[G.Cbuf_id]);
        AddPrim(G.pOt0 + 2, (VOID*)&Title_prim[CELL_BG_FADE + 1].Sp[G.Cbuf_id]);
        AddPrim(G.pOt0 + 2, (VOID*)&Title_prim[CELL_BG_FADE].Dm[G.Cbuf_id]);
    }
    if (Ti.Fade_val2 > 0)
    {
        pPrim[CELL_BG_FADE + 2].Sp[G.Cbuf_id].r0 = pPrim[CELL_BG_FADE + 2].Sp[G.Cbuf_id].g0 = pPrim[CELL_BG_FADE + 2].Sp[G.Cbuf_id].b0 = (UCHAR)Ti.Fade_val2;
        pPrim[CELL_BG_FADE + 3].Sp[G.Cbuf_id].r0 = pPrim[CELL_BG_FADE + 3].Sp[G.Cbuf_id].g0 = pPrim[CELL_BG_FADE + 3].Sp[G.Cbuf_id].b0 = (UCHAR)Ti.Fade_val2;
        AddPrim(G.pOt0 + 3, (VOID*)&Title_prim[CELL_BG_FADE + 2].Sp[G.Cbuf_id]);
        AddPrim(G.pOt0 + 3, (VOID*)&Title_prim[CELL_BG_FADE + 3].Sp[G.Cbuf_id]);
        AddPrim(G.pOt0 + 3, (VOID*)&Title_prim[CELL_BG_FADE + 2].Dm[G.Cbuf_id]);
    }
}

static VOID Title_moji_tile(VOID)
{
    UCHAR bright;  // Ti.Tile_kido narrowed to a byte brightness
    ULONG cbuf_idx;  // index of the current frame buffer
    TILE* pTile0;  // row 0 tile of the current frame buffer
    TILE* pTile2;  // row 1 tile of the current frame buffer
    tagGLOBAL* pg;  // local alias for global G state

    pg = &G;
    cbuf_idx = (ULONG)pg->Cbuf_id;
    pTile0 = &Moji_tile_tbl[0][cbuf_idx];
    pTile2 = &Moji_tile_tbl[1][cbuf_idx];
    bright = (UCHAR)Ti.Tile_kido;
    pTile2->r0 = bright;
    pTile2->g0 = bright;
    pTile2->b0 = bright;
    pTile0->r0 = bright;
    pTile0->g0 = bright;
    pTile0->b0 = bright;
    if (0 < Ti.Tile_kido)
    {
        AddPrim(pg->pOt0 + 4, pTile0);
        AddPrim(pg->pOt0 + 4, pTile2);
        SetDrawMode((DR_MODE*)(&Ti.Moji0 + pg->Cbuf_id), 0, 0, 200, NULL);
        AddPrim(pg->pOt0 + 4, &Ti.Moji0 + pg->Cbuf_id);
    }
}

// Print attribute of the opening messages. The Italian, German, French and Spanish builds print on the 8-dot cell font, which
// does not take 0x4000 (proportional spacing).
#ifdef LOCALE_TEX_PAL
#define OPEN_MSG_ATTR (MESS_SRC_PTR | MOJI_PRI(2))
#else
#define OPEN_MSG_ATTR (MOJI_PROPORTIONAL | MESS_SRC_PTR | MOJI_PRI(2))
#endif

VOID Title_game_init(VOID)
{
    register tagGLOBAL* g;  // local alias for global G state

    Game.Doordemo_flg = DOORDEMO_PLAYER_RESET;
    Ex_demo_skip = 1;
    Main.Scrl_type = 0;
    Bg_set_mode(BG_MODE_CLEAR, RGB(0, 0, 0));
    Fade_off(0);
    g = &G;
    g->SaveData.Stereo = (g->SaveData.Stereo | G.Sound_mode) & SOUND_MODE_MONO;
    if ((LONG)G.Status_flg < 0)
    {
        G.Dummy8[1] = 2;
    }
    else
    {
        G.Dummy8[1] = 0;
    }
    if ((G.Status_flg & STAT_SCENARIO_B) != 0)
    {
        g->Dummy8[1]++;
    }
    if ((G.System_flg & SYS_TIMER) != 0)
    {
        g->Dummy8[1] = 4;
        G.Status_flg |= STAT_SPECIAL_RUN;
    }
    if ((G.System_flg & SYS_EX_BATTLE) != 0)
    {
        g->Dummy8[1] = 5;
    }
    if ((G.System_flg & (SYS_EX_BATTLE | SYS_NEW_GAME)) == (SYS_EX_BATTLE | SYS_NEW_GAME))
    {
        Task_lexecute(1, 3);
    }
    Task_sleep(1);
    if ((G.System_flg & (SYS_EX_BATTLE | SYS_DEMO_MODE | SYS_TIMER)) == 0)
    {
        Task_lexecute(1, 5);
        Task_sleep(1);
    }
    if ((G.System_flg & SYS_NEW_GAME) != 0)
    {
        if ((G.System_flg & SYS_TIMER) != 0)
        {
            Mess_set(MESS_POS(0, 180), OPEN_MSG_ATTR, (ULONG)&Open_msg_00[Open_msg_ptr[4]], 0);
        }
        else if ((G.System_flg & SYS_EX_BATTLE) == 0)
        {
            Mess_set(MESS_POS(0, 180), OPEN_MSG_ATTR, (ULONG)&Open_msg_00[Open_msg_ptr[0]], 0);
        }
    }
    else
    {
        if ((G.System_flg & SYS_EX_BATTLE) != 0)
        {
            Mess_set(MESS_POS(0, 180), OPEN_MSG_ATTR, (ULONG)&Open_msg_00[Open_msg_ptr[5]], 0);
        }
        else if ((G.System_flg & SYS_DEMO_MODE) != 0)
        {
            Mess_set(MESS_POS(0, 180), OPEN_MSG_ATTR, (ULONG)&Open_msg_00[Open_msg_ptr[3]], 0);
        }
        else if (g->SaveData.Save_area >= AREA_15 && g->SaveData.Save_area <= AREA_16)
        {
            if ((G.Status_flg & STAT_SCENARIO_B) == 0)
            {
                Mess_set(MESS_POS(0, 180), OPEN_MSG_ATTR, (ULONG)&Open_msg_00[Open_msg_ptr[0]], 0);
            }
            else
            {
                Mess_set(MESS_POS(0, 180), OPEN_MSG_ATTR, (ULONG)&Open_msg_00[Open_msg_ptr[1]], 0);
            }
        }
        else
        {
            Mess_set(MESS_POS(0, 180), OPEN_MSG_ATTR, (ULONG)&Open_msg_00[Open_msg_ptr[2]], 0);
        }
    }
    if ((G.System_flg & SYS_NEW_GAME) != 0)
    {
        if ((G.System_flg & SYS_EASY_MODE) != 0)
        {
            G.Status_flg |= STAT_EASY_MODE;
        }
        Init_tbl_load();
        if ((G.System_flg & SYS_TIMER) != 0)
        {
            g->SaveData.Stage_no = 2;
            g->SaveData.Room_no = 4;
            g->SaveData.Cut_no = 3;
            g->Player.Pos_x = -0x1CFF;
            g->Player.Pos_y = 0;
            g->Player.Pos_z = -0x5FAC;
            g->Player.Cdir_y = 0x800;
            g->Player.nFloor = 0;
            if ((G.System_flg & SYS_TOFU_SURVIVOR) != 0)
            {
                g->Player.Id = 13;
                g->Player.Life = 400;
            }
            else
            {
                g->Player.Id = 12;
                g->Player.Life = 200;
            }
        }
        else if ((G.System_flg & SYS_EX_BATTLE) != 0)
        {
            g->SaveData.Player_life = (SHORT)*(Ex_battle_life + (ULONG)g->Player.Id);
            g->SaveData.Dummy[1] = (USHORT)g->ExData[1];
            g->SaveData.Sce_timer = Ti.Ex_cur + 1;
            Memcpy(g->SaveData.ExData3 + 8, g->ExData + 4, 0x3C);
            g->SaveData.Stage_no = 5;
            g->Font_type = 9;
            g->SaveData.Room_no = 0x12;
            g->SaveData.Cut_no = 1;
            g->Player.Pos_x = -0x450A;
            g->Player.Pos_z = -0x1EF3;
            g->Player.Cdir_y = -0x6AB;
            g->Player.Pos_y = 0;
            g->Player.nFloor = 0;
            g->Player.Life = 200;
            Sce_rnd_item_set();
        }
        else
        {
            if ((G.Status_flg & STAT_SCENARIO_B) == 0)
            {
                g->Player.Pos_x = 0x4972;
                g->Player.Pos_z = -0xC5C;
                g->SaveData.Stage_no = 0;
                g->SaveData.Room_no = 0;
                g->SaveData.Cut_no = 0;
                g->Player.Pos_y = 0;
                g->Player.Cdir_y = 0x800;
                g->Player.nFloor = 0;
            }
            else
            {
                g->SaveData.Room_no = 4;
                g->Player.Pos_x = -0x4600;
                g->Player.Pos_z = -0x54DA;
                g->SaveData.Stage_no = 0;
                g->SaveData.Cut_no = 0;
                g->Player.Pos_y = 0;
                g->Player.Cdir_y = 400;
                g->Player.nFloor = 0;
            }
            g->SaveData.Dummy[0] = 200;
            g->SaveData.Dummy1[1] = 0;
            g->Player.Id = 0;
            if ((LONG)G.Status_flg < 0)
            {
                g->Player.Id = 1;
            }
            g->SaveData.Pl_life = 200;
            g->Player.Life = 200;
        }
        g->Player.Poison_timer = 0;
        g->Player.Poison_down = 0;
        // both lines store to Sca_old_x: it ends up holding Pos_z, and Sca_old_z is not set here
        g->Player.Old_x = g->Player.Sca_old_x = (SHORT)g->Player.Pos_x;
        g->Player.Old_z = g->Player.Sca_old_x = (SHORT)g->Player.Pos_z;
        g->Player.Ground = (SHORT)g->Player.Pos_y;
        g->SaveData.Key_idx = Main.Key_idx;
        Status_init();
    }
    else
    {
        if ((G.System_flg & SYS_DEMO_MODE) != 0)
        {
            G.System_flg &= ~SYS_EASY_MODE;
            g->SaveData.Max_item_num = 8;
            G.Status_flg &= ~STAT_EASY_MODE;
            g->SaveData.Stage_no = (SHORT)demo_tbl0.Stage_no;
            g->SaveData.Room_no = (SHORT)demo_tbl0.Room_no;
            g->SaveData.Cut_no = (SHORT)demo_tbl0.Cut_no;
            g->SaveData.Equip_id = demo_tbl0.Equip_id;
            St.Equip_item_id = g->SaveData.Equip_id;
            g->SaveData.Equip_no = demo_tbl0.Equip_no;
            St.Equip_item_no = g->SaveData.Equip_no;
            g->Player.Id = demo_tbl0.Player_id;
            g->Player.Pos_x = (LONG)demo_tbl0.Pos_x;
            g->Player.Pos_y = (LONG)demo_tbl0.Pos_y;
            g->Player.Pos_z = (LONG)demo_tbl0.Pos_z;
            g->Player.Cdir_y = demo_tbl0.Cdir_y;
            // floor number: signed height divided by -0x708 (1800)
            g->Player.nFloor = demo_tbl0.Pos_y / -0x708;
            Memcpy(g->SaveData.Item_work, demo_tbl0.Item_wk, 0x2C);
            g->SaveData.Pl_life = 200;
            g->Player.Life = g->SaveData.Pl_life;
            Main.Padoff_stop_flg[1][1] = 0;
            Key_idx_last_2 = g->SaveData.Key_idx;
            g->SaveData.Key_idx = demo_tbl0.Key_idx;
        }
        else
        {
            g->Player.Id = g->SaveData.Pl_id;
            g->Player.Pos_x = (LONG)g->SaveData.Pl_pos_x;
            g->Player.Pos_y = (LONG)g->SaveData.Pl_pos_y;
            g->Player.Pos_z = (LONG)g->SaveData.Pl_pos_z;
            g->Player.Cdir_y = g->SaveData.Dummy0;
            g->Player.Life = g->SaveData.Pl_life;
            // floor number: signed height divided by -0x708 (1800)
            g->Player.nFloor = g->SaveData.Pl_pos_y / -0x708;
            if ((G.System_flg & SYS_EX_BATTLE) != 0)
            {
                g->Font_type = 9;
            }
        }
        g->SaveData.Room_no_old = 0xFF;
    }
    Status_init_m();
#ifdef LOCALE_JA_JP
    if ((g->Sound_mode & SOUND_MODE_MANUAL_AIM) != 0)
    {
        g->SaveData.Weapon_mugen |= MUGEN_MANUAL_AIM;
    }
    else
    {
        g->SaveData.Weapon_mugen &= ~MUGEN_MANUAL_AIM;
    }
#endif
    if ((g->Sound_mode & SOUND_MODE_CHEAT) != 0)
    {
        g->SaveData.Weapon_mugen |= MUGEN_CHEAT;
    }
    else
    {
        g->SaveData.Weapon_mugen &= MUGEN_BIT(ITEM_18) | MUGEN_MANUAL_AIM;
    }
    // a Dummy8[1] value outside 0..5, or an Ex battle life class outside 0..3, simply skips the
    // call and falls through to Snd_sys_init_sub2() below; there is no default case either place
    switch (g->Dummy8[1])
    {
    case 0:
    case 1:
        Snd_sys_core_set(0, 4);
        break;
    case 2:
    case 3:
        Snd_sys_core_set(1, 4);
        break;
    case 4:
        if ((G.System_flg & SYS_TOFU_SURVIVOR) != 0)
        {
            Snd_sys_core_set(13, 4);
        }
        else
        {
            Snd_sys_core_set(12, 4);
        }
        break;
    case 5:
        switch (Ex_battle_life[g->Player.Id])
        {
        case 0:
            Snd_sys_core_set(0, 4);
            break;
        case 1:
            Snd_sys_core_set(1, 4);
            break;
        case 2:
            Snd_sys_core_set(14, 4);
            break;
        case 3:
            Snd_sys_core_set(11, 4);
            break;
        }
        break;
    }
    Snd_sys_init_sub2();
    Esp_init_C();
    Em_move_tbl_set();
    Set_stage();
    g->pEnemy[0] = (ENEMY_WORK*)&g->Player;
    g->Player.Be_flg = EM_BE_ENABLED;
    g->pFree_work = g->pFree_work_head;
    SetSpadStack();
    Player_set((ENEMY_WORK*)&g->Player);
    ResetSpadStack();
    Spl_set();
    Kage_work_init();
    Kage_work9_init();
    Sce_test_init();
    Set_room();
    while ((Moji.Mess_flg & MESS_ON) != 0)
    {
        Task_sleep(1);
    }
    G.System_flg |= SYS_IN_GAME;
    g->Game_time_offset = VSync(-1);
    Main.Vloop = 2;
    Bg_set_mode(BG_MODE_ROOM, RGB(0, 0, 0));
    Main.Bg_chg_flg = 1;
    Cut_change((LONG)g->SaveData.Cut_no);
    Cut_check(1);
    Ex_demo_skip = 0;
}

static VOID Title_disp_flicker(VOID)
{
    Ti.Disp_cnt += Ti.Disp_add;
    if ((Ti.Disp_cnt == 0) || (0x30 < Ti.Disp_cnt))
    {
        Ti.Disp_add *= -1;
    }
}
