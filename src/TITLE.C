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

#include "EM\EM_BE.H"
#include "PL\PL_BE.H"
#include "TYPES.H"
#include "VIDEO.H"
#include <LIBETC.H>
#include <LIBGPU.H>
#include <LIBGTE.H>
#include "TITLE.H"
#include "CD.H"
#include "EM_SET.H"
#include "EM_SUB.H"
#include "ESP.H"
#include "EX_BATTLE.H"
#include "GAME.H"
#include "MAIN.H"
#include "MEM_CARD.H"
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
#include "MATRIX.H"
#include "FILE\FILECODE.H"
#include "FLAG\FLAG_BG_MODE.H"
#include "FLAG\FLAG_DOORDEMO.H"
#include "FLAG\FLAG_MESSAGE.H"
#include "FLAG\FLAG_SND_MODE.H"
#include "FLAG\FLAG_STATUS.H"
#include "FLAG\FLAG_SYSTEM.H"
#include "ITEM\ITEM.H"
#include "MEM_MAP.H"
#include "INPUT\PAD_DEF.H"
#include "PL\PL_ID.H"
#include "SCE\SCE_FADE.H"
#include "SPL\SPL_TBL.H"

#include "SAVE\SAV_HEADER.H"

#include "MSG\MSG_TITLE.H"

#define CELL_GAME_MODE      14  // first TitlePrim cell (Moji_work_tbl index) of the game-mode menu, MOJI_GAME_MODE_NUM entries of 2 cells
#ifdef LOCALE_JA_JP
#define MOJI_GAME_MODE_NUM  3   // number of game-mode menu entries
#define CELL_SOUND          20  // sound menu, 3 entries of 2 cells
#define CELL_SAMPLE         26  // sprite drawn by Moji_Sample
#define CELL_SPY_SEL        27  // spy screen menu, 2 entries of 2 cells
#define CELL_LICENSE        31  // sprite drawn by Moji_License
#define CELL_LOGO           32  // spy screen logo, 4 cells then the one Title_logo_disp fades separately
#define CELL_BG             37  // title background strip, 3 cells
#define CELL_BG_FADE        40  // title overlay faded in by Title_bg_disp, 4 cells
#define CELL_EX_MENU        44  // Extreme Battle menu, 4 entries of 2 cells
#define CELL_EX_SLIDE       52  // Extreme Battle sliding sprites, 4 cells
#define CELL_EX_MODE        56  // Extreme Battle sub-menu, 3 options of 2 cells
#define CELL_EX_START       62  // Extreme Battle sub-menu second row, 2 cells
#define CELL_NUM            64  // number of cells
#else
#define MOJI_GAME_MODE_NUM  2   // number of game-mode menu entries
#define CELL_SOUND          18  // sound menu, 3 entries of 2 cells
#define CELL_SAMPLE         24  // sprite drawn by Moji_Sample
#define CELL_SPY_SEL        25  // spy screen menu, 2 entries of 2 cells
#define CELL_LICENSE        29  // sprite drawn by Moji_License
#define CELL_LOGO           30  // spy screen logo, 4 cells then the one Title_logo_disp fades separately
#define CELL_BG             35  // title background strip, 3 cells
#define CELL_BG_FADE        38  // title overlay faded in by Title_bg_disp, 4 cells
#define CELL_EX_MENU        42  // Extreme Battle menu, 4 entries of 2 cells
#define CELL_EX_SLIDE       50  // Extreme Battle sliding sprites, 4 cells
#define CELL_EX_MODE        54  // Extreme Battle sub-menu, 3 options of 2 cells
#define CELL_EX_START       60  // Extreme Battle sub-menu second row, 2 cells
#define CELL_NUM            62  // number of cells
#endif

#ifdef LOCALE_JA_JP
#define TITLE_CORE_BANK     16  // core sound bank of the title screen
#else
#define TITLE_CORE_BANK     17  // core sound bank of the title screen
#endif

// dispatch table of the Extreme Battle states: Title_ex_main indexes it by Ti.Sub_rtn0, Ex_rtn1 entries 2-3 by Ti.Sub_rtn1
static CODE_PTR Title_ex_tbl[4] =
{
    Ex_fade,       // TI_EX_FADE_IN //
    Ex_rtn1,       // TI_EX_RUN //
    Ex_pl_sel,     // 2 + TI_EX_RUN_MENU //
    Ex_mode_wait,  // 2 + TI_EX_RUN_DECIDE //
};

// by Player.Id: the 0-3 value Title_game_init stores in SaveData.Player_life for Extreme Battle; also selects the core sound bank
UCHAR Ex_battle_life[] =
{
    EX_CHARA_LEON,     //  0 // PL00
    EX_CHARA_CLAIRE,   //  1 // PL01
    EX_CHARA_LEON,     //  2 // PL02
    EX_CHARA_CLAIRE,   //  3 // PL03
    EX_CHARA_LEON,     //  4 // PL04
    EX_CHARA_CLAIRE,   //  5 // PL05
    EX_CHARA_LEON,     //  6 // PL06
    EX_CHARA_CLAIRE,   //  7 // PL07
    EX_CHARA_LEON,     //  8 // PL08
    EX_CHARA_CLAIRE,   //  9 // PL09
    EX_CHARA_LEON,     // 10 // PL0A
    EX_CHARA_CHRIS,    // 11 // PL0B
    EX_CHARA_LEON,     // 12 // PL0C
    EX_CHARA_LEON,     // 13 // PL0D
    EX_CHARA_ADA,      // 14 // PL0E
    EX_CHARA_LEON       // 15 // PL0F
};

// two 320x40 tiles (row 0 at y 0, row 1 at y 200), one copy per frame buffer: [row][Cbuf_id]
TILE Moji_tile_tbl[2][2] =
{
    {
        { 0x00000000, 0x00, 0x00, 0x00, 0x00, 0, 0, ORTHO_X, 40 },      // 0 //
        { 0x00000000, 0x00, 0x00, 0x00, 0x00, 0, 0, ORTHO_X, 40 }       // 1 //
    },
    {
        { 0x00000000, 0x00, 0x00, 0x00, 0x00, 0, 200, ORTHO_X, 40 },    // 0 //
        { 0x00000000, 0x00, 0x00, 0x00, 0x00, 0, 200, ORTHO_X, 40 }     // 1 //
    }
};

#include "SPRITE\SPR_TITLE.H"
#include "OVL\TASK_NO.H"

DR_MODE Frame_d[2][4];  // draw-mode packets for Frame
TITLE_WORK Ti;          // the Title overlay's per-frame work state

#define TitlePrim              (Ti.Prim)                                        // the Title overlay's prim-cell buffer
#define TitleSp(cell)          (TitlePrim[(cell)].Sp[G.Cbuf_id])                // sprite of a cell in the current draw buffer
#define TitleDm(cell)          (TitlePrim[(cell)].Dm[G.Cbuf_id])                // draw-mode packet of a cell in the current draw buffer
#define pTitleSp(cell)         (ti->Prim[(cell)].Sp[G.Cbuf_id])                 // TitleSp through the local ti (= &Ti)
#define pTitleDm(cell)         (ti->Prim[(cell)].Dm[G.Cbuf_id])                 // TitleDm through the local ti
#define pTitlePrim(cell, buf)  (ti->Prim[(cell)].Sp[(buf)])                     // sprite of a cell in draw buffer buf, through ti

VOID Title_ex_init(VOID)
{
    TITLE_WORK* ti = &Ti;

    Main.Vloop = 0;
    G.System_flg |= SYS_EX_BATTLE;
    Snd_sys_core_set(20, CORE_VB_STREAM);
    Cd_read(EXTITLE1_TIM, TITLE_TIM_BUF, CD_READ_VSYNC, (UCHAR*)"Extitle1");
    SetTexturePage(11, 28);
    Mapping_tim(TITLE_TIM_BUF);
    Main.Scrl_type = 1;
    FadeSet(3, FADE_BLEND_SUB, 0, FADE_MASK_RGB, 0);
    FadeAdjust(3, 0x7C00, 0, 0, 0, NULL);
    Cd_read(EXTITLE_TIM, SCRL_BUF, CD_READ_VSYNC, (UCHAR*)"Extitle");
    Moji_set_work();
    Ti.Kido = 0xF8;
    Ti.Disp_add = 2;
    Ti.Bg_y = 0xF0;
    Ti.Fade_val = 0;
    Ti.Fade_add = 0;
    Ti.Fade_val2 = 0;
    Ti.Cur = TI_EX_ROW_LOAD;
    Ti.Add = 0;
    Ti.Disp_cnt = 0;
    Ti.Sub_rtn0 = TI_EX_FADE_IN;
    Ti.Sub_rtn1 = TI_EX_FADE_NORMAL;
    Ti.Sub_rtn2 = TI_EX_SEL_SLIDE;
    Ti.Sub_rtn3 = TI_EX_MODE_INIT;
    Ti.Moji_kido = 0;
    Ti.Moji_kido2 = 0;
    Ti.Tile_kido = 0;
    Ti.Bg_cnt = -1;
    ti->Main_rtn++;
    G.SaveData.Ex_open_level = (USHORT)G.Ex_battle.Open_level;
    BgSetMode(BG_MODE_ROOM, 0, 0, 0);
    Fade_off(0);
    Fade_off(1);
    Fade_off(2);
    FadeSet(3, FADE_BLEND_SUB, 0, FADE_MASK_RGB, 0);
    FadeAdjust(3, 0x7C00, 0, 0, 0, NULL);
}

VOID Title_ex_main(VOID)
{
    Title_ex_tbl[Ti.Sub_rtn0]();
}

static VOID Ex_fade(VOID)
{
    TITLE_WORK* ti = &Ti;

    FadeAdjust(3, (LONG)ti->Kido << 7, 0, 0, 0, NULL);
    if (KeyTrgPad1(PAD_START | PAD_L2 | PAD_R2 | PAD_L1 | PAD_R1 | PAD_TRIANGLE | PAD_CIRCLE | PAD_X | PAD_SQUARE | PAD_SELECT))
    {
        ti->Timer = 0x20;
        ti->Sub_rtn1 = TI_EX_FADE_SKIP;
    }
    if (ti->Sub_rtn1 == TI_EX_FADE_NORMAL)
    {
        ti->Kido = ti->Kido + -4;
    }
    else
    {
        ti->Kido = ti->Kido + -0x20;
    }
    if (ti->Kido < 1)
    {
        if (ti->Sub_rtn1 == TI_EX_FADE_NORMAL)
        {
            ti->Timer = 0x20;
        }
        ti->Kido = 0;
        ti->Sub_rtn1 = TI_EX_RUN_MENU;
        ti->Sub_rtn0++;
        Fade_off(3);
    }
    Title_moji_disp(TI_EX_ROW_LOAD, (ULONG)ti->Sub_rtn1, 0, 0);
}

static VOID Ex_rtn1(VOID)
{
    (&Title_ex_tbl[2])[Ti.Sub_rtn1]();
}

static VOID Ex_pl_sel(VOID)
{
    TITLE_WORK* ti = &Ti;

    switch (ti->Sub_rtn2)
    {
    case TI_EX_SEL_SLIDE:
        if (ti->Timer == 0)
        {
            ti->Sub_rtn2++;
        }
        Title_moji_disp((ULONG)ti->Cur, 3, 0, 0);
        break;
    case TI_EX_SEL_INPUT:
        if (SysFlag(SYS_PAD_REPEAT))
        {
            if (KeyPressPad1(PAD_UP) && (ti->Cur != TI_EX_ROW_LOAD))
            {
                SoundEffect(SE_BANK_CORE, SOUND_CORE_CURSOR, SE_2D, NULL);
                ti->Cur--;
            }
            if (KeyPressPad1(PAD_DOWN) && (ti->Cur < TI_EX_ROW_EXIT))
            {
                SoundEffect(SE_BANK_CORE, SOUND_CORE_CURSOR, SE_2D, NULL);
                ti->Cur++;
            }
        }
        if (KeyPress(KEY_CONFIRM) || KeyTrgPad(PAD_START))
        {
            switch (ti->Cur)
            {
            case TI_EX_ROW_GAME:
                if (G.Ex_battle.Open_level == 0)
                {
                    ti->Ex_cur = 0;
                    ti->Sub_rtn1 = TI_EX_RUN_DECIDE;
                    ti->Sub_rtn2 = TI_EX_WAIT_INIT;
                    Pad_vib_set0(7, 0);
                    Pad_vib_set1(9, 255, 0);
                    Pad_vib_fade_set(4, 255, 60, 10);
                }
                else
                {
                    SoundEffect(SE_BANK_CORE, SOUND_CORE_CONFIRM, SE_2D, NULL);
                    ti->Sub_rtn2 = TI_EX_SEL_MODE;
                }
                break;
            case TI_EX_ROW_EXIT:
                SoundEffect(SE_BANK_CORE, SOUND_CORE_CANCEL, SE_2D, NULL);
                ti->Sub_rtn1 = TI_EX_RUN_DECIDE;
                ti->Sub_rtn2 = TI_EX_WAIT_INIT;
                break;
            case TI_EX_ROW_RESULT:
                SoundEffect(SE_BANK_CORE, SOUND_CORE_CONFIRM, SE_2D, NULL);
                ti->Sub_rtn1 = TI_EX_RUN_DECIDE;
                ti->Sub_rtn2 = TI_EX_WAIT_INIT;
                break;
            default:
                Pad_vib_set0(7, 0);
                Pad_vib_set1(9, 255, 0);
                Pad_vib_fade_set(4, 255, 60, 10);
                ti->Sub_rtn1 = TI_EX_RUN_DECIDE;
                ti->Sub_rtn2 = TI_EX_WAIT_INIT;
                break;
            }
        }
        Title_disp_flicker();
        Title_moji_disp((ULONG)ti->Cur, 3, 0, 0);
        break;
    case TI_EX_SEL_MODE:
        Ex_mode_sel();
        break;
    }
}

static VOID Ex_mode_sel(VOID)
{
    static ULONG Ex_mode_sel_flg;  // row slide direction: 0 on opening, set to 1 when the sub-menu closes
    register LONG i;               // cell within an option's two-cell pair
    register LONG j;               // draw-buffer index
    TITLE_WORK* ti = &Ti;

    switch (ti->Sub_rtn3)
    {
    case TI_EX_MODE_INIT:
        ti->Moji_kido = 0x80;
        ti->Ex_rtn = 0;
        ti->Moji_move_cnt = 0;
        ti->Moji_kido2 = 0;
        ti->Disp_cnt = 0;
        ti->Disp_add = 2;
        ti->Cur = TI_SUB_ROW_START;
        ti->Ex_cur = 0;
        Ex_mode_sel_flg = 0;
        ti->Sub_rtn3 = TI_EX_MODE_OPEN;
        if (G.Ex_battle.Open_level >= 2)
        {
            for (i = 0; i < 2; i++)
            {
                for (j = 0; j < 2; j++)
                {
                    pTitlePrim(CELL_EX_MODE + i, j).x0 = 0x60;
                    pTitlePrim(CELL_EX_MODE + 2 + i, j).x0 = 0x90;
                    pTitlePrim(CELL_EX_MODE + 4 + i, j).x0 = 0xC0;
                }
            }
        }
        else
        {
            for (i = 0; i < 2; i++)
            {
                for (j = 0; j < 2; j++)
                {
                    pTitlePrim(CELL_EX_MODE + i, j).x0 = 0x78;
                    pTitlePrim(CELL_EX_MODE + 2 + i, j).x0 = 0xA8;
                    pTitlePrim(CELL_EX_MODE + 4 + i, j).x0 = 0x140;
                }
            }
        }
        /* fall through */
    case TI_EX_MODE_OPEN:
        ti->Moji_kido -= 16;
        ti->Moji_kido2 += 16;
        if (++ti->Moji_move_cnt == 8)
        {
            ti->Moji_kido = 0;
            ti->Moji_kido2 = 0x80;
            ti->Sub_rtn3++;
        }
        break;
    case TI_EX_MODE_INPUT:
        if ((ti->Cur == TI_SUB_ROW_START) && SysFlag(SYS_PAD_REPEAT))
        {
            if (KeyPressPad1(PAD_LEFT) && (ti->Ex_cur != 0))
            {
                SoundEffect(SE_BANK_CORE, SOUND_CORE_CURSOR, SE_2D, NULL);
                ti->Ex_cur--;
            }
            if (KeyPressPad1(PAD_RIGHT) && (ti->Ex_cur < G.Ex_battle.Open_level))
            {
                SoundEffect(SE_BANK_CORE, SOUND_CORE_CURSOR, SE_2D, NULL);
                ti->Ex_cur++;
            }
        }
        if (KeyTrgPad1(PAD_UP) && (ti->Cur != TI_SUB_ROW_START))
        {
            SoundEffect(SE_BANK_CORE, SOUND_CORE_CURSOR, SE_2D, NULL);
            ti->Cur--;
        }
        if (KeyTrgPad1(PAD_DOWN) && (ti->Cur == TI_SUB_ROW_START))
        {
            SoundEffect(SE_BANK_CORE, SOUND_CORE_CURSOR, SE_2D, NULL);
            ti->Cur++;
        }
        if (KeyPress(KEY_CONFIRM) || KeyTrgPad(PAD_START))
        {
            if (ti->Cur == TI_SUB_ROW_START)
            {
                ti->Sub_rtn3 = TI_EX_MODE_FADE;
                Pad_vib_set0(7, 0);
                Pad_vib_set1(9, 255, 0);
                Pad_vib_fade_set(4, 255, 60, 10);
            }
            else
            {
                SoundEffect(SE_BANK_CORE, SOUND_CORE_CANCEL, SE_2D, NULL);
                ti->Sub_rtn3 = TI_EX_MODE_CLOSE;
            }
        }
        else
        {
            if (KeyPress(KEY_CANCEL))
            {
                SoundEffect(SE_BANK_CORE, SOUND_CORE_CANCEL, SE_2D, NULL);
                ti->Sub_rtn3 = TI_EX_MODE_CLOSE;
            }
            Title_disp_flicker();
        }
        break;
    case TI_EX_MODE_CLOSE:
        Ex_mode_sel_flg = 1;
        ti->Disp_add = 2;
        ti->Disp_cnt = 0;
        ti->Moji_kido += 16;
        ti->Moji_kido2 -= 16;
        if (--ti->Moji_move_cnt == 0)
        {
            ti->Moji_kido = 0x80;
            ti->Moji_kido2 = 0;
            ti->Cur = TI_EX_ROW_GAME;
            ti->Sub_rtn2 = TI_EX_SEL_INPUT;
            ti->Sub_rtn3 = TI_EX_MODE_INIT;
        }
        break;
    case TI_EX_MODE_FADE:
        if (Title_fade_wait(0) == 0)
        {
            break;
        }
        ti->Sub_rtn3++;
        break;
    case TI_EX_MODE_START:
        ti->Main_rtn = TI_RTN_MAIN;
        ti->Sub_rtn0 = TI_MAIN_GAME;
        G.System_flg |= SYS_NEW_GAME;
        break;
    }
    Title_mode_disp((LONG)ti->Cur, (LONG)ti->Ex_cur);
    Title_moji_disp(TI_EX_ROW_GAME, 3, 0x18, Ex_mode_sel_flg);
}

static VOID Ex_mode_wait(VOID)
{
    TITLE_WORK* ti = &Ti;
    LONG fade_done;  // nonzero once Title_fade_wait reports the fade finished
    ULONG* pSt;      // start of the status area (G.Status_flg) cleared for a fresh run

    switch (ti->Sub_rtn2)
    {
    case TI_EX_WAIT_INIT:
        Ti.Ex_rtn = 0;
        ti->Sub_rtn2++;
    case TI_EX_WAIT_FADE:
        if (ti->Cur < TI_EX_ROW_RESULT)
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
    case TI_EX_WAIT_JUMP:
        switch (ti->Cur)
        {
        case TI_EX_ROW_GAME:
            ti->Main_rtn = TI_RTN_MAIN;
            ti->Sub_rtn0 = TI_MAIN_GAME;
            G.System_flg |= SYS_NEW_GAME;
            break;
        case TI_EX_ROW_LOAD:
            ti->Main_rtn = TI_RTN_MAIN;
            ti->Sub_rtn0 = TI_MAIN_LOAD;
            break;
        case TI_EX_ROW_RESULT:
            ti->Main_rtn = TI_RTN_RESULT;
            break;
        case TI_EX_ROW_EXIT:
            pSt = &G.Status_flg;
            G.SaveData.Status_bak = 0;
            *pSt = 0;
            Memclr(pSt, GLOBAL_CLR_WORDS);
            G.System_flg &= ~SYS_EX_BATTLE;
#ifdef LOCALE_JA_JP
            G.System_flg &= ~SYS_WESTERN_VER;
#endif
#ifdef DISC2
            G.Status_flg |= STAT_PLAYER;
#endif
            Snd_sys_core_set(TITLE_CORE_BANK, CORE_VB_STREAM);
            Title_bg_reload();
            ti->Main_rtn = TI_RTN_INIT;
            break;
        }
        break;
    }
    Title_moji_disp((ULONG)ti->Cur, 3, 0, 0);
}

static VOID Title_moji_disp(ULONG Cur, ULONG Pass_mask, LONG Disp_dist, LONG Disp_dir)
{
    register ULONG i;  // menu row index; in pass bit 0, the offset from cell CELL_EX_SLIDE (or CELL_EX_SLIDE + 2)
    ULONG j;           // column index within the row
    TITLE_WORK* ti = &Ti;
    register ULONG Cnt;  // animation step 0-8 (Moji_move_cnt, or 8 minus it) fed to the quartic ease
    LONG disp_fp;        // squared slide-in timer scaled by 128; divided by 0x400 it is the x offset in pixels
    LONG quotient;       // disp_fp / 0x400, the x offset of the sliding sprites
    SHORT coord;         // quotient narrowed to a halfword for the x0 store
    register SPRT* pSp;  // sprite of the moji cell being updated

    if ((Pass_mask & 1) != 0)
    {
        if (Ti.Timer != 0)
        {
            Ti.Timer--;
            disp_fp = Ti.Timer * (Ti.Timer << 7);
            TitleSp(CELL_EX_SLIDE).x0 = -(quotient = disp_fp / 0x400);
            coord = quotient;
            TitleSp(CELL_EX_SLIDE + 1).x0 = 0xBC - (disp_fp / 0x400);
            TitleSp(CELL_EX_SLIDE + 2).x0 = coord;
            {
                ULONG address = G.Cbuf_id * 5UL;  // byte offset of the current frame buffer (Cbuf_id * 20), then the address of TitleSp(CELL_EX_SLIDE + 3)
                ULONG base;                       // address of TitlePrim[CELL_EX_SLIDE + 3]
                ULONG negative;                   // negated byte offset; base - negative is base + offset
                USHORT timer;                     // copy of Ti.Timer tested after the sprite store

                do
                {
                    base = (ULONG)&TitlePrim[CELL_EX_SLIDE + 3];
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
                        pTitleSp(CELL_EX_SLIDE + i).x0 = pTitlePrim(CELL_EX_SLIDE + i, G.Cbuf_id ^ 1).x0;
                    }
                }
            }
            for (i = 0; i < 4; i++)
            {
                pTitleSp(CELL_EX_SLIDE + i).r0 = pTitleSp(CELL_EX_SLIDE + i).g0 = pTitleSp(CELL_EX_SLIDE + i).b0 = 0x80;
            }
        }
        else
        {
            if (TitleSp(CELL_EX_SLIDE + 2).r0 != 0)
            {
                for (i = 0; i < 2; i++)
                {
                    pTitleSp(CELL_EX_SLIDE + 2 + i).r0 -= 8;
                    pTitleSp(CELL_EX_SLIDE + 2 + i).g0 = pTitleSp(CELL_EX_SLIDE + 2 + i).b0 = pTitleSp(CELL_EX_SLIDE + 2 + i).r0;
                    pTitlePrim(CELL_EX_SLIDE + 2 + i, G.Cbuf_id ^ 1).r0 -= 8;
                }
            }
        }
        AddPrim(G.pOt1 + 4, (VOID*)&pTitleSp(CELL_EX_SLIDE));
        AddPrim(G.pOt1 + 4, (VOID*)&pTitleSp(CELL_EX_SLIDE + 1));
        AddPrim(G.pOt1 + 4, (VOID*)&pTitleSp(CELL_EX_SLIDE + 2));
        AddPrim(G.pOt1 + 4, (VOID*)&pTitleSp(CELL_EX_SLIDE + 3));
        AddPrim(G.pOt1 + 4, (VOID*)&pTitleDm(CELL_EX_SLIDE));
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
                pSp = &pTitleSp(i * 2 + CELL_EX_MENU + j);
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
                            TitleSp(i * 2 + CELL_EX_MENU + j).clut = 0x7F80;
                        }
                        else
                        {
                            TitleSp(i * 2 + CELL_EX_MENU + j).clut = 0x7F80;
                        }
                    }
                    else
                    {
                        if (j == 0)
                        {
                            TitleSp(i * 2 + CELL_EX_MENU + j).clut = 0x7F80;
                        }
                        else
                        {
                            TitleSp(i * 2 + CELL_EX_MENU + j).clut = 0x7F80;
                        }
                        pSp->r0 = pSp->g0 = pSp->b0 = ti->Disp_cnt - 0x80;
                    }
                }
                else
                {
                    TitleSp(i * 2 + CELL_EX_MENU + j).clut = 0x7F8C;
                }

                AddPrim(G.pOt1 + 1, (VOID*)pSp);
                AddPrim(G.pOt1 + 1, (VOID*)&pTitleDm(i * 2 + CELL_EX_MENU + j));
            }
        }
    }
}

static VOID Title_mode_disp(LONG Mode, LONG Sel_no)
{
    register ULONG i;  // cell within the two-cell entry
    register ULONG j;  // entry index
    UCHAR kido2;       // copy of Moji_kido2 used for all three colour channels
    CHAR disp_col;     // highlight brightness, Moji_kido2 + Disp_cnt
    SPRT* pPrim;       // sprite currently being written
    TITLE_WORK* ti;

    ti = &Ti;
    for (j = 0; j < 4; j++)
    {
        for (i = 0; i < 2; i++)
        {
            kido2 = ti->Moji_kido2;
            pPrim = &pTitleSp(j * 2 + CELL_EX_MODE + i);
            pPrim->b0 = ti->Moji_kido2;
            pPrim->g0 = kido2;
            pPrim->r0 = kido2;
            TitleSp(j * 2 + i + CELL_EX_MODE).clut = 0x7F8C;
            AddPrim(G.pOt1 + 1, (VOID*)&pTitleSp(j * 2 + CELL_EX_MODE + i));
            AddPrim(G.pOt1 + 1, (VOID*)&pTitleDm(j * 2 + CELL_EX_MODE + i));
        }
    }
    if (Mode != TI_SUB_ROW_START)
    {
        TitleSp(CELL_EX_START).clut = 0x7F80;
        pPrim = &pTitleSp(CELL_EX_START);
    }
    else
    {
        TitleSp(Sel_no * 2 + CELL_EX_MODE).clut = 0x7F80;
        pPrim = &pTitleSp(Sel_no * 2 + CELL_EX_MODE);
    }
    disp_col = ti->Moji_kido2 + ti->Disp_cnt;
    pPrim->b0 = disp_col;
    pPrim->g0 = disp_col;
    pPrim->r0 = disp_col;
}

VOID Ex_battle_result(VOID)
{
    Task_lexecute(TASK_AUX, TASK_RESULT);
    Task_sleep(1);
    Ti.Main_rtn = TI_RTN_EX_INIT;
    Ti.Tile_kido = 0;
    Ti.Bg_cnt = 0;
}

static LONG Title_fade_wait(LONG Mirror)
{
    TITLE_WORK* ti = &Ti;

    if (Mirror == 0)
    {
        switch (Ti.Ex_rtn)
        {
        case 0:
            SoundEffect(SE_BANK_CORE, SOUND_CORE_TITLE_DECIDE, SE_2D, NULL);
            FadeSet(0, FADE_BLEND_ADD, -2048, FADE_MASK_RGB, 1);
            Ti.Ex_rtn++;
        case 1:
            if (Fade_status(0) != 0)
            {
                ti->Ex_rtn++;
            }
            break;
        case 2:
            FadeSet(0, FADE_BLEND_SUB, 128, FADE_MASK_RGB, 1);
            FadeAdjust(0, 0x1000, 16, 16, 16, NULL);
            Ti.Ex_rtn++;
        case 3:
            if (Fade_status(0) != 0)
            {
                FadeSet(0, FADE_BLEND_SUB, 0, FADE_MASK_RGB, 1);
                FadeAdjust(0, 0x7FFF, 255, 255, 255, NULL);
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
            FadeSet(0, FADE_BLEND_SUB, 6144, FADE_MASK_RGB, 1);
            FadeAdjust(0, 0x200, 16, 16, 16, NULL);
            Ti.Ex_rtn++;
        case 1:
            if (Fade_status(0) != 0)
            {
                FadeSet(0, FADE_BLEND_SUB, 0, FADE_MASK_RGB, 1);
                FadeAdjust(0, 0x7FFF, 255, 255, 255, NULL);
                return 1;
            }
            break;
        }
    }
    return 0;
}

VOID Title(VOID)
{
    // room-sound block passed to Snd_sys_room_set through G.pRoom
    static ROOM_WORK Ex_room_work;

    // dispatch table of the top-level title states, indexed by Ti.Main_rtn
    static CODE_PTR Title_rtn_tbl[8] =
    {
        Capcom_logo,      // TI_RTN_LOGO //
        Title_init,       // TI_RTN_INIT //
        Title_main,       // TI_RTN_MAIN //
        Title_spy_init,   // TI_RTN_SPY_INIT //
        Title_spy_main,   // TI_RTN_SPY //
        Title_ex_init,    // TI_RTN_EX_INIT //
        Title_ex_main,    // TI_RTN_EX //
        Ex_battle_result, // TI_RTN_RESULT //
    };

    ULONG read_size;  // bytes returned by Cd_read for ROOM800.SND, added to pFree_work

    KeyRepeat(PAD_UP | PAD_RIGHT | PAD_DOWN | PAD_LEFT, 10, 6);
    Ti.Main_rtn = TI_RTN_LOGO;
    TitlePrim = TITLE_PRIM_BUF;  // Prim_work_buf, addressed by constant
    Moji_set_work();
    // after an Extreme Battle run: load ROOM800.SND into the free work area, retrying while Cd_read returns 0xFFFFFFFF
    if (G.Ex_battle.Result_on != 0)
    {
        Ti.Main_rtn = TI_RTN_RESULT;
        Snd_sys_core_set(TITLE_CORE_BANK, CORE_VB_STREAM);
        G.pFree_work = TITLE_ROOM_SND_BUF;
        do
        {
            read_size = Cd_read(ROOM800_SND, (ULONG*)G.pFree_work, CD_READ_TASK, (UCHAR*)"ROOM800_SND_LD");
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
    Snd_sys_core_set(TITLE_CORE_BANK, CORE_VB_STREAM);
    LogoSync = LOGO_SYNC_RELEASE;
    Task_sleep(1);
    if (SysFlag(SYS_INTRO_PENDING))
    {
        Title_bg_load();
        while (LogoSync != LOGO_SYNC_NONE)
        {
            Task_sleep(1);
        }
        Init_movie_work(MOVIE_TITLE);
        while (SysFlag(SYS_MOVIE))
        {
            Task_sleep(1);
        }
        Title_bg_reload();
        if (SkipState == SKIP_MOVIE)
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
    Ti.Main_rtn = TI_RTN_INIT;
    if (SysFlag(SYS_4TH_SURVIVOR))
    {
        Ti.Main_rtn = TI_RTN_SPY_INIT;
    }
    if (SysFlag(SYS_EX_BATTLE))
    {
        Ti.Main_rtn = TI_RTN_EX_INIT;
    }
}

VOID Title_bg_load(VOID)
{
    Cd_read(TIT_BG_TIM, TITLE_BG_WORK_BUF, CD_READ_VSYNC, (UCHAR*)"Title BG");
    Cd_read(TMOJI_TIM, TITLE_TIM_BUF, CD_READ_VSYNC, (UCHAR*)"Tmoji BG");
    SetTexturePage(8, 30);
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
    TITLE_WORK* ti;

    ti = &Ti;
    SetGeomOffset(ASPECT_X, ASPECT_Y);
    Main.Scrl_type = 1;
    Ti.Bg_y = -0x2E;
    Ti.Bg_cnt = -1;
    Main.Vloop = 0;
    Ti.Sel_mode = TI_ACT_LOAD;
    Ti.Cur = TI_ROW_LOAD;
    Ti.Disp_cnt = 0;
    Ti.Disp_add = 1;
    Ti.Sub_rtn0 = TI_MAIN_WAIT;
    Ti.Sub_rtn1 = TI_SEL_MENU;
    Ti.Sub_rtn2 = TI_STEP_INIT;
    Ti.Sub_rtn3 = TI_EX_MODE_INIT;
    Ti.Stereo_bak = 0;
    Ti.Timer = 0;
    Ti.Rookie_cnt = 0;
    Ti.Rookie_flg = 0;
    Ti.Tile_kido = 0;
    Ti.Fade_val = 0;
    Ti.Fade_add = 0x20;
    Ti.Fade_val2 = 0;
    if (SysFlag(SYS_INTRO_PENDING))
    {
        G.System_flg &= ~SYS_INTRO_PENDING;
        BgSetMode(BG_MODE_CLEAR, 0, 0, 0);
        Title_bg_reload();
        FadeSet(0, FADE_BLEND_ADD, 0, FADE_MASK_RGB, 1);
        FadeAdjust(0, 0x7F80, 0, 0, 0, NULL);
        Ti.Bg_y = 0xF0;
        Ti.Sub_rtn0 = TI_MAIN_BG_INIT;
    }
    else
    {
        BgSetMode(BG_MODE_ROOM, 0, 0, 0);
        Title_bg_reload();
        FadeSet(0, FADE_BLEND_SUB, 0, FADE_MASK_RGB, 1);
        FadeAdjust(0, 0x7C00, 0, 0, 0, NULL);
        Ti.Add = -0x400;
        Ti.Kido = 0x7C00;
        Ti.Sub_rtn0 = TI_MAIN_SELECT;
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
        Title_main_wait,      // TI_MAIN_WAIT //
        Title_main_select,    // TI_MAIN_SELECT //
        Title_main_load,      // TI_MAIN_LOAD //
        Title_main_game,      // TI_MAIN_GAME //
        Title_game_mode_sel,  // TI_MAIN_GAME_MODE //
        Title_main_option,    // TI_MAIN_OPTION //
        Title_bg_init,        // TI_MAIN_BG_INIT //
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
    register TITLE_WORK* ti = &Ti;
    register USHORT* pTrg;  // pad 1 trigger bits (G.Padd1_trg)

    ti->Kido += ti->Add;
    FadeSet(0, FADE_BLEND_SUB, 0, FADE_MASK_RGB, 1);
    FadeAdjust(0, (LONG)ti->Kido, 0, 0, 0, NULL);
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
            SoundEffect(SE_BANK_CORE, SOUND_CORE_CONFIRM, SE_2D, NULL);
        }
    }
    ti->Add = -0x1000;
    ti->Timer = 0;
    ti->Sub_rtn0 = TI_MAIN_SELECT;
    ti->Sub_rtn1 = TI_SEL_MENU;
    ti->Sub_rtn2 = TI_STEP_INIT;
fade_busy:
    Moji_License();
}

static VOID Title_bg_init(VOID)
{
    TITLE_WORK* ti = &Ti;

    switch (Ti.Sub_rtn1)
    {
    case TI_BG_SETUP:
        BgSetMode(BG_MODE_ROOM, 0, 0, 0);
        Ti.Tile_kido = 0x36;
        Ti.Bg_cnt = 0x16;
        Ti.Bg_y = 0;
        Ti.Sub_rtn1 = TI_BG_DONE;
    case TI_BG_DONE:
        ti->Sub_rtn0 = TI_MAIN_SELECT;
        ti->Sub_rtn1 = TI_SEL_MENU;
        break;
    case TI_BG_DONE_2:
        Ti.Sub_rtn0 = TI_MAIN_SELECT;
        Ti.Sub_rtn1 = TI_SEL_MENU;
        break;
    }
    Title_moji_tile();
}

VOID Title_main_select(VOID)
{
    ULONG fade_sts;  // Fade_status result, nonzero once the fade has finished
    ULONG Kido;      // copy of Ti.Kido passed to FadeAdjust as the fade brightness

    Ti.Kido += Ti.Add;
    FadeSet(0, FADE_BLEND_SUB, 0, FADE_MASK_RGB, 1);
    Kido = (ULONG)Ti.Kido;
    FadeAdjust(0, Kido, 0, 0, 0, NULL);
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
                FadeSet(0, FADE_BLEND_SUB, 0, FADE_MASK_RGB, 1);
                FadeAdjust(0, 0x7FFF, 0, 0, 0, NULL);
                G.System_flg |= SYS_DEMO_MODE;
                Cd_read(G.Pdemo_no + PDEMO00_DAT, (ULONG*)&Demo, CD_READ_VSYNC, (UCHAR*)"PDEM_DAT");
                G.Pdemo_no++;
                if (2 < G.Pdemo_no)
                {
                    G.Pdemo_no = 0;
                }
                Ti.Sub_rtn0 = TI_MAIN_GAME;
            }
        }
        if (KeyTrgPad1(PAD_START | PAD_L2 | PAD_R2 | PAD_L1 | PAD_R1 | PAD_TRIANGLE | PAD_CIRCLE | PAD_X | PAD_SQUARE | PAD_SELECT))
        {
            SoundEffect(SE_BANK_CORE, SOUND_CORE_CANCEL, SE_2D, NULL);
            Ti.Timer = 0;
            Ti.Add = -0x1000;
            Ti.Sub_rtn2 = TI_STEP_INIT;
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
        case TI_SEL_MENU:
            Title_sel_menu();
            break;
        case TI_SEL_DIFFICULTY:
            Title_sel_mode();
            break;
        case TI_SEL_SOUND:
            Title_sel_sound();
            break;
        case TI_SEL_GAME_MODE:
            Title_game_mode_sel();
            break;
        case TI_SEL_DECIDE:
            Ti.Sub_rtn0 = Ti.Sel_mode + TI_MAIN_LOAD;
            if (Ti.Sub_rtn0 != TI_MAIN_OPTION)
            {
                SoundEffect(SE_BANK_CORE, SOUND_CORE_TITLE_DECIDE, SE_2D, NULL);
                FadeSet(0, FADE_BLEND_ADD, -2048, FADE_MASK_RGB, 1);
                while (fade_sts = Fade_status(0), fade_sts == 0)
                {
                    Moji_Sel();
                    Title_bg_disp();
                    Task_sleep(1);
                }
                FadeSet(0, FADE_BLEND_SUB, 128, FADE_MASK_RGB, 1);
                FadeAdjust(0, 0x200, 16, 16, 16, NULL);
                while (fade_sts = Fade_status(0), fade_sts == 0)
                {
                    Moji_Sel();
                    Title_bg_disp();
                    Task_sleep(1);
                }
            }
            else
            {
                SoundEffect(SE_BANK_CORE, SOUND_CORE_CONFIRM, SE_2D, NULL);
                FadeSet(0, FADE_BLEND_SUB, 6144, FADE_MASK_RGB, 1);
                FadeAdjust(0, 0x200, 16, 16, 16, NULL);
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
            FadeSet(0, FADE_BLEND_SUB, 0, FADE_MASK_RGB, 1);
            FadeAdjust(0, 0x7FFF, 255, 255, 255, NULL);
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
    if (SysFlag(SYS_ARRANGE) || (SysFlag(SYS_WESTERN_VER | SYS_JAPAN_VER) == (SYS_WESTERN_VER | SYS_JAPAN_VER)))
    {
        Moji_Game_mode((ULONG)Ti.Cur);
        Moji_SelectMode(TI_ROW_GAME_MODE, TI_ROW_GAME_MODE, 0x21, 0);
    }
    else
    {
        if (Ti.Sel_mode == TI_ACT_GAME)
        {
            Moji_mode_disp((LONG)Ti.Cur);
            Moji_SelectMode(TI_ROW_GAME, TI_ROW_GAME, 0x14, 0);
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
    TITLE_WORK* ti = &Ti;

    switch (Ti.Sub_rtn2)
    {
    case TI_STEP_INIT:
        Ti.Disp_add = 2;
        Ti.Moji_move_cnt = 0;
        Ti.Disp_cnt = 0;
        Ti.Sub_rtn2 = TI_STEP_MENU_INPUT;
    case TI_STEP_MENU_INPUT:
        break;
    default:
        return;
    }
    if (SysFlag(SYS_PAD_REPEAT))
    {
        if (KeyPressPad1(PAD_DOWN) && (ti->Cur < TI_ROW_OPTION))
        {
            ti->Cur++;
            SoundEffect(SE_BANK_CORE, SOUND_CORE_CURSOR, SE_2D, NULL);
        }
        if (KeyPressPad1(PAD_UP) && (ti->Cur != TI_ROW_LOAD))
        {
            ti->Cur--;
            SoundEffect(SE_BANK_CORE, SOUND_CORE_CURSOR, SE_2D, NULL);
        }
    }
    Title_disp_flicker();
    Moji_SelectMode((ULONG)ti->Cur, TI_ROW_LOAD, 0, 0);
    if ((!KeyPress(KEY_CONFIRM)) && (!KeyTrgPad(PAD_START)))
    {
        return;
    }
    switch (ti->Cur)
    {
    case TI_ROW_LOAD:
        ti->Sel_mode = TI_ACT_LOAD;
        ti->Sub_rtn1 = TI_SEL_DECIDE;
        ti->Sub_rtn2 = TI_STEP_INIT;
        Pad_vib_set0(7, 0);
        Pad_vib_set1(9, 255, 0);
        Pad_vib_fade_set(4, 255, 60, 10);
        break;
    case TI_ROW_GAME:
        SoundEffect(SE_BANK_CORE, SOUND_CORE_CONFIRM, SE_2D, NULL);
        ti->Cur = TI_SUB_ROW_START;
        ti->Sub_rtn1 = TI_SEL_DIFFICULTY;
        ti->Sub_rtn2 = TI_STEP_INIT;
        ti->Rookie_cnt = 0;
        break;
    case TI_ROW_GAME_MODE:
        SoundEffect(SE_BANK_CORE, SOUND_CORE_CONFIRM, SE_2D, NULL);
        ti->Sel_mode = TI_ACT_GAME_MODE;
        ti->Cur = TI_GM_ROW_FIRST;
        ti->Sub_rtn1 = TI_SEL_GAME_MODE;
        ti->Sub_rtn2 = TI_STEP_INIT;
        ti->Rookie_cnt = 0;
        break;
    case TI_ROW_OPTION:
        ti->Sel_mode = TI_ACT_OPTION;
        ti->Sub_rtn1 = TI_SEL_DECIDE;
        ti->Sub_rtn2 = TI_STEP_INIT;
        break;
    default:
        break;
    }
}

VOID Title_sel_mode(VOID)
{
    static ULONG Flg;       // row slide direction: 0 on opening, set to 1 when the sub-menu closes
    static ULONG Easy_flg;  // Rookie_flg backup while browsing the sub-menu, restored on cancel
    TITLE_WORK* ti = &Ti;

    switch (ti->Sub_rtn2)
    {
    case TI_STEP_INIT:
        ti->Moji_kido = 0x80;
        ti->Disp_add = 2;
        ti->Moji_move_cnt = 0;
        ti->Moji_kido2 = 0;
        ti->Disp_cnt = 0;
        Flg = 0;
        ti->Sub_rtn2 = TI_STEP_OPEN;
        Easy_flg = ti->Rookie_flg;
    case TI_STEP_OPEN:
        ti->Moji_kido -= 16;
        ti->Moji_kido2 += 16;
        if (++ti->Moji_move_cnt == 8)
        {
            ti->Moji_kido = 0;
            ti->Moji_kido2 = 0x80;
            ti->Sub_rtn2++;
        }
        break;
    case TI_STEP_INPUT:
        if (SysFlag(SYS_PAD_REPEAT))
        {
            if (KeyPressPad1(PAD_DOWN) && (ti->Cur == TI_SUB_ROW_START))
            {
                ti->Cur++;
                SoundEffect(SE_BANK_CORE, SOUND_CORE_CURSOR, SE_2D, NULL);
            }
            if (KeyPressPad1(PAD_UP) && (ti->Cur != TI_SUB_ROW_START))
            {
                ti->Cur--;
                SoundEffect(SE_BANK_CORE, SOUND_CORE_CURSOR, SE_2D, NULL);
            }
        }
        if (ti->Cur == TI_SUB_ROW_START)
        {
            if (KeyTrgPad1(PAD_LEFT) && (ti->Rookie_flg == 1))
            {
                ti->Rookie_flg = 0;
                SoundEffect(SE_BANK_CORE, SOUND_CORE_CURSOR, SE_2D, NULL);
            }
            if (KeyTrgPad1(PAD_RIGHT) && (ti->Rookie_flg == 0))
            {
                ti->Rookie_flg = 1;
                SoundEffect(SE_BANK_CORE, SOUND_CORE_CURSOR, SE_2D, NULL);
            }
        }
        Title_disp_flicker();
        if (KeyPress(KEY_CANCEL))
        {
            SoundEffect(SE_BANK_CORE, SOUND_CORE_CANCEL, SE_2D, NULL);
            ti->Sub_rtn2 = TI_STEP_CLOSE;
            ti->Rookie_flg = Easy_flg;
        }
        if (KeyPress(KEY_CONFIRM) || KeyTrgPad(PAD_START))
        {
            switch (ti->Cur)
            {
            case TI_SUB_ROW_START:
                G.System_flg |= SYS_NEW_GAME;
                if (ti->Rookie_flg == 1)
                {
                    G.System_flg |= SYS_EASY_MODE;
                }
                ti->Sel_mode = TI_ACT_GAME;
                ti->Sub_rtn1 = TI_SEL_DECIDE;
                Pad_vib_set0(7, 0);
                Pad_vib_set1(9, 255, 0);
                Pad_vib_fade_set(4, 255, 60, 10);
                break;
            case TI_SUB_ROW_BACK:
                SoundEffect(SE_BANK_CORE, SOUND_CORE_CANCEL, SE_2D, NULL);
                ti->Sub_rtn2 = TI_STEP_CLOSE;
                ti->Rookie_flg = 0;
                break;
            }
        }
        break;
    case TI_STEP_CLOSE:
        Flg = 1;
        ti->Disp_cnt = 0;
        ti->Moji_move_cnt--;
        ti->Moji_kido += 16;
        ti->Moji_kido2 -= 16;
        if (ti->Moji_move_cnt == 0)
        {
            ti->Moji_kido = 0x80;
            ti->Moji_kido2 = 0;
            ti->Cur = TI_ROW_GAME;
            ti->Sub_rtn1 = TI_SEL_MENU;
            ti->Sub_rtn2 = TI_STEP_INIT;
            ti->Sub_rtn3 = TI_EX_MODE_INIT;
        }
        break;
    }
    Moji_mode_disp((LONG)ti->Cur);
    Moji_SelectMode(TI_ROW_GAME, TI_ROW_GAME, 0x14, Flg);
}

static VOID Title_game_mode_sel(VOID)
{
    static ULONG Game_mode_flg;  // row slide direction: 0 on opening, set to 1 when the sub-menu closes
    TITLE_WORK* ti = &Ti;

    switch (ti->Sub_rtn2)
    {
    case TI_STEP_INIT:
        ti->Moji_kido = 0x80;
        ti->Disp_add = 2;
        ti->Moji_move_cnt = 0;
        ti->Moji_kido2 = 0;
        ti->Disp_cnt = 0;
        Game_mode_flg = 0;
        ti->Sub_rtn2 = TI_STEP_OPEN;
    case TI_STEP_OPEN:
        ti->Moji_kido -= 16;
        ti->Moji_kido2 += 16;
        if (++ti->Moji_move_cnt == 8)
        {
            ti->Moji_kido = 0;
            ti->Moji_kido2 = 0x80;
            ti->Sub_rtn2++;
        }
        break;
    case TI_STEP_INPUT:
        if (SysFlag(SYS_PAD_REPEAT))
        {
#ifdef LOCALE_JA_JP
            if (KeyPressPad1(PAD_DOWN) && (ti->Cur < TI_GM_ROW_BACK))
#else
            if (KeyPressPad1(PAD_DOWN) && (ti->Cur == TI_GM_ROW_ARRANGE))
#endif
            {
                ti->Cur++;
                SoundEffect(SE_BANK_CORE, SOUND_CORE_CURSOR, SE_2D, NULL);
            }
            if (KeyPressPad1(PAD_UP) && (ti->Cur != TI_GM_ROW_FIRST))
            {
                ti->Cur--;
                SoundEffect(SE_BANK_CORE, SOUND_CORE_CURSOR, SE_2D, NULL);
            }
        }
        Title_disp_flicker();
        if (KeyPress(KEY_CANCEL))
        {
            SoundEffect(SE_BANK_CORE, SOUND_CORE_CANCEL, SE_2D, NULL);
            ti->Sub_rtn2 = TI_STEP_CLOSE;
        }
        if (KeyPress(KEY_CONFIRM) || KeyTrgPad(PAD_START))
        {
#ifdef LOCALE_JA_JP
            switch (ti->Cur)
            {
            case TI_GM_ROW_ALT:
                G.System_flg |= SYS_WESTERN_VER;
                goto Start_game;
            case TI_GM_ROW_ARRANGE:
                G.System_flg |= SYS_ARRANGE | SYS_EASY_MODE;
            Start_game:
                ti->Sel_mode = TI_ACT_GAME;
                ti->Sub_rtn1 = TI_SEL_DECIDE;
                G.System_flg |= SYS_NEW_GAME;
                Pad_vib_set0(7, 0);
                Pad_vib_set1(9, 255, 0);
                Pad_vib_fade_set(4, 255, 60, 10);
                break;
            default:
                SoundEffect(SE_BANK_CORE, SOUND_CORE_CANCEL, SE_2D, NULL);
                ti->Sub_rtn2 = TI_STEP_CLOSE;
                break;
            }
#else
            if (ti->Cur == TI_GM_ROW_ARRANGE)
            {
                ti->Sel_mode = TI_ACT_GAME;
                ti->Sub_rtn1 = TI_SEL_DECIDE;
                G.System_flg |= SYS_ARRANGE | SYS_EASY_MODE;
                G.System_flg |= SYS_NEW_GAME;
                Pad_vib_set0(7, 0);
                Pad_vib_set1(9, 255, 0);
                Pad_vib_fade_set(4, 255, 60, 10);
            }
            else
            {
                SoundEffect(SE_BANK_CORE, SOUND_CORE_CANCEL, SE_2D, NULL);
                ti->Sub_rtn2 = TI_STEP_CLOSE;
            }
#endif
        }
        break;
    case TI_STEP_CLOSE:
        Game_mode_flg = 1;
        ti->Disp_cnt = 0;
        ti->Moji_move_cnt--;
        ti->Moji_kido += 16;
        ti->Moji_kido2 -= 16;
        if (ti->Moji_move_cnt == 0)
        {
            ti->Moji_kido = 0x80;
            ti->Moji_kido2 = 0;
            ti->Cur = TI_ROW_GAME_MODE;
            ti->Sub_rtn1 = TI_SEL_MENU;
            ti->Sub_rtn2 = TI_STEP_INIT;
            ti->Sub_rtn3 = TI_EX_MODE_INIT;
        }
        break;
    }
    Moji_Game_mode((ULONG)ti->Cur);
    Moji_SelectMode(TI_ROW_GAME_MODE, TI_ROW_GAME_MODE, 0x21, Game_mode_flg);
}

VOID Title_sel_sound(VOID)
{
    static ULONG Flg;  // row slide direction: 0 on opening, set to 1 when the sub-menu closes
    TITLE_WORK* ti = &Ti;

    switch (ti->Sub_rtn2)
    {
    case TI_STEP_INIT:
        ti->Moji_kido = 0x80;
        ti->Disp_add = 2;
        ti->Moji_move_cnt = 0;
        ti->Moji_kido2 = 0;
        ti->Disp_cnt = 0;
        Flg = 0;
        ti->Sub_rtn2 = TI_STEP_OPEN;
    case TI_STEP_OPEN:
        ti->Moji_kido -= 16;
        ti->Moji_kido2 += 16;
        if (++ti->Moji_move_cnt == 8)
        {
            ti->Moji_kido = 0;
            ti->Moji_kido2 = 0x80;
            ti->Sub_rtn2++;
        }
        break;
    case TI_STEP_INPUT:
        if (KeyTrgPad1(PAD_DOWN))
        {
            if (ti->Cur == TI_SOUND_ROW_MODE)
            {
                ti->Cur++;
                SoundEffect(SE_BANK_CORE, SOUND_CORE_CURSOR, SE_2D, NULL);
            }
        }
        if (KeyTrgPad1(PAD_UP))
        {
            if (ti->Cur != TI_SOUND_ROW_MODE)
            {
                ti->Cur--;
                SoundEffect(SE_BANK_CORE, SOUND_CORE_CURSOR, SE_2D, NULL);
            }
        }
        if (ti->Cur == TI_SOUND_ROW_MODE)
        {
            if (KeyTrgPad1(PAD_LEFT) && ((G.Sound_mode & SOUND_MODE_MONO) != 0))
            {
                G.Sound_mode &= ~SOUND_MODE_MONO;
                SoundEffect(SE_BANK_CORE, SOUND_CORE_CURSOR, SE_2D, NULL);
            }
            if (KeyTrgPad1(PAD_RIGHT) && ((G.Sound_mode & SOUND_MODE_MONO) == 0))
            {
                G.Sound_mode |= SOUND_MODE_MONO;
                SoundEffect(SE_BANK_CORE, SOUND_CORE_CURSOR, SE_2D, NULL);
            }
        }
        Title_disp_flicker();
        if (KeyPress(KEY_CANCEL))
        {
            SoundEffect(SE_BANK_CORE, SOUND_CORE_CANCEL, SE_2D, NULL);
            ti->Sub_rtn2 = TI_STEP_CLOSE;
            G.Sound_mode = ti->Stereo_bak;  // Stereo_bak is never given G.Sound_mode, so this clears every option bit
        }
        if (KeyPress(KEY_CONFIRM) || KeyTrgPad(PAD_START))
        {
            Snd_sys_stereo(G.Sound_mode);
            if (ti->Cur == TI_SOUND_ROW_MODE)
            {
                SoundEffect(SE_BANK_CORE, SOUND_CORE_CONFIRM, SE_2D, NULL);
            }
            else
            {
                SoundEffect(SE_BANK_CORE, SOUND_CORE_CANCEL, SE_2D, NULL);
            }
            ti->Sub_rtn2 = TI_STEP_CLOSE;
        }
        break;
    case TI_STEP_CLOSE:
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
            ti->Cur = TI_ROW_GAME_MODE;
            ti->Sub_rtn1 = TI_SEL_MENU;
            ti->Sub_rtn2 = TI_STEP_INIT;
        }
        break;
    }
    Moji_Sound((ULONG)ti->Cur);
    Moji_SelectMode(TI_ROW_GAME_MODE, TI_ROW_GAME_MODE, 0x2F, Flg);
}

VOID Title_main_load(VOID)
{
    ULONG sys_flg;  // snapshot of G.System_flg taken after the load task returns
    ULONG new_flg;  // sys_flg with SYS_MEM_CARD cleared

    Main.Scrl_type = 0;
    G.System_flg |= SYS_MEM_CARD;
    Task_lexecute(TASK_SUB, TASK_MEM_CARD);
    Task_sleep(1);
    sys_flg = G.System_flg;
    Main.Scrl_type = 1;
    if ((sys_flg & SYS_MEM_CARD) != 0)
    {
        new_flg = sys_flg & ~SYS_MEM_CARD;
        G.System_flg = new_flg;
        if ((sys_flg & SYS_4TH_SURVIVOR) != 0)
        {
            Ti.Main_rtn = TI_RTN_SPY_INIT;
        }
        else if ((new_flg & SYS_EX_BATTLE) != 0)
        {
            Ti.Main_rtn = TI_RTN_EX_INIT;
        }
        else
        {
            Title_bg_reload();
            Ti.Main_rtn = TI_RTN_INIT;
        }
    }
    else
    {
        G.System_flg = sys_flg & ~SYS_NEW_GAME;
        Ti.Sub_rtn0 = TI_MAIN_GAME;
    }
}

VOID Title_main_option(VOID)
{
    ULONG* pFlg = &G.System_flg;  // cached for both the set and the clear below

    *pFlg |= SYS_CONFIG;
    Task_lexecute(TASK_SUB, TASK_CONFIG);
    Task_sleep(1);
    Main.Scrl_type = 1;
    *pFlg &= ~SYS_CONFIG;
    Title_bg_reload();
    Ti.Main_rtn = TI_RTN_INIT;
}

VOID Title_main_information(VOID)
{
}

VOID Title_spy_init(VOID)
{
    TITLE_WORK* ti = &Ti;

    Main.Vloop = 0;
    if (SysFlag(SYS_TOFU_SURVIVOR))
    {
        Snd_sys_core_set(19, CORE_VB_STREAM);
        Cd_read(TOFULOGO_TIM, TITLE_TIM_BUF, CD_READ_VSYNC, (UCHAR*)"Toufu logo");
    }
    else
    {
        Snd_sys_core_set(18, CORE_VB_STREAM);
        Cd_read(SPY_LOGO_TIM, TITLE_TIM_BUF, CD_READ_VSYNC, (UCHAR*)"Spy logo");
    }
    SetTexturePage(11, 28);
    Mapping_tim(TITLE_TIM_BUF);
    Main.Scrl_type = 1;
    FadeSet(3, FADE_BLEND_SUB, 0, FADE_MASK_RGB, 0);
    FadeAdjust(3, 0x7C00, 0, 0, 0, NULL);
    if (SysFlag(SYS_TOFU_SURVIVOR))
    {
        Cd_read(TITLE_O2_TIM, SCRL_BUF, CD_READ_VSYNC, (UCHAR*)"Title_o2");
    }
    else
    {
        Cd_read(TITLE_O_TIM, SCRL_BUF, CD_READ_VSYNC, (UCHAR*)"Title_o");
    }
    Moji_set_work();
    ti->Disp_add = 2;
    ti->Bg_y = 0xF0;
    ti->Fade_val = 0;
    ti->Fade_add = 0;
    ti->Fade_val2 = 0;
    ti->Cur = TI_SUB_ROW_START;
    ti->Add = 0;
    ti->Kido = 0;
    ti->Disp_cnt = 0;
    ti->Sub_rtn0 = TI_SPY_FADE_IN;
    ti->Sub_rtn1 = TI_SPY_STEP_LOGO_CELL;
    ti->Sub_rtn2 = TI_STEP_INIT;
    ti->Sub_rtn3 = TI_EX_MODE_INIT;
    ti->Moji_kido = 0;
    ti->Moji_kido2 = 0;
    ti->Tile_kido = 0;
    ti->Bg_cnt = -1;
    ti->Main_rtn++;
    BgSetMode(BG_MODE_ROOM, 0, 0, 0);
    Fade_off(0);
}

VOID Title_spy_main(VOID)
{
    Title_spy_tbl[Ti.Sub_rtn0]();
}

static VOID Spy_sub0(VOID)
{
    TITLE_WORK* ti = &Ti;

    FadeAdjust(3, 0x7C00, 0, 0, 0, NULL);
    switch (ti->Sub_rtn1)
    {
    case TI_SPY_STEP_LOGO_CELL:
        ti->Moji_kido += 2;
        Title_logo_disp(0, ti->Moji_kido, 1);
        if (ti->Moji_kido >= 0x80)
        {
            ti->Moji_kido = 0x80;
            ti->Sub_rtn1++;
        }
        break;
    case TI_SPY_STEP_LOGO:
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
    case TI_SPY_STEP_SCREEN:
        Title_logo_disp(0x80, 0x80, 1);
        ti->Kido += ti->Add;
        FadeAdjust(3, ti->Kido, 0, 0, 0, NULL);
        if (Fade_status(3) != 0)
        {
            SoundEffect(SE_BANK_CORE, SOUND_CORE_CONFIRM, SE_2D, NULL);
            ti->Kido = -1;
            ti->Add = 0;
            ti->Sub_rtn0 = TI_SPY_SEL;
        }
        break;
    }
    if (KeyTrgPad1(PAD_START | PAD_L2 | PAD_R2 | PAD_L1 | PAD_R1 | PAD_TRIANGLE | PAD_CIRCLE | PAD_X | PAD_SQUARE | PAD_SELECT))
    {
        SoundEffect(SE_BANK_CORE, SOUND_CORE_CONFIRM, SE_2D, NULL);
        ti->Add = -0x1000;
        ti->Sub_rtn0++;  // gives 2 if TI_SPY_STEP_SCREEN above has just set TI_SPY_SEL; Title_spy_tbl has entries 0 and 1 only
        if (ti->Kido == 0)
        {
            ti->Kido = 0x5A00;
        }
    }
}

static VOID Spy_sel(VOID)
{
    TITLE_WORK* ti = &Ti;

    ti->Kido += ti->Add;
    FadeAdjust(3, ti->Kido, 0, 0, 0, NULL);
    if (Fade_status(3) != 0)
    {
        ti->Add = 0;
        ti->Kido = -1;
    }
    if (KeyPress(KEY_CONFIRM) || KeyTrgPad(PAD_START))
    {
        if (Fade_status(3) != 0)
        {
            if (ti->Cur == TI_SUB_ROW_START)
            {
                ti->Main_rtn = TI_RTN_MAIN;
                ti->Sub_rtn0 = TI_MAIN_GAME;
                G.System_flg |= SYS_NEW_GAME;
                if (SysFlag(SYS_TOFU_SURVIVOR))
                {
                    Pad_vib_set0(7, 0);
                    Pad_vib_set1(9, 255, 0);
                    Pad_vib_fade_set(4, 255, 60, 10);
                    Pad_vib_set1(20, 120, 30);
                    Pad_vib_fade_set(16, 120, 50, 50);
                }
                else
                {
                    Pad_vib_set0(7, 0);
                    Pad_vib_set1(9, 255, 0);
                    Pad_vib_fade_set(4, 255, 60, 10);
                }
                SoundEffect(SE_BANK_CORE, SOUND_CORE_TITLE_DECIDE, SE_2D, NULL);
                FadeSet(0, FADE_BLEND_ADD, -2048, FADE_MASK_RGB, 1);
                while (Fade_status(0) == 0)
                {
                    Title_logo_disp(0x80, 0x80, 0);
                    Moji_spy_disp();
                    Task_sleep(1);
                }
                FadeSet(0, FADE_BLEND_SUB, 128, FADE_MASK_RGB, 1);
            }
            else
            {
                ti->Main_rtn = TI_RTN_INIT;
                SoundEffect(SE_BANK_CORE, SOUND_CORE_CANCEL, SE_2D, NULL);
                G.System_flg &= ~SYS_4TH_SURVIVOR;
                G.System_flg &= ~SYS_TOFU_SURVIVOR;
                FadeSet(0, FADE_BLEND_SUB, 6144, FADE_MASK_RGB, 1);
            }
            FadeAdjust(0, 0x200, 16, 16, 16, NULL);
            while (Fade_status(0) == 0)
            {
                Title_logo_disp(0x80, 0x80, 0);
                Moji_spy_disp();
                Task_sleep(1);
            }
            FadeSet(0, FADE_BLEND_SUB, 0, FADE_MASK_RGB, 1);
            FadeAdjust(0, 0x7FFF, 255, 255, 255, NULL);
            Task_sleep(1);
            if (ti->Cur != TI_SUB_ROW_START)
            {
                Snd_sys_core_set(TITLE_CORE_BANK, CORE_VB_STREAM);
            }
            Title_bg_reload();
            return;
        }
        ti->Add = -0x1000;
    }
    Title_disp_flicker();
    if (KeyTrgPad1(PAD_UP) && (ti->Cur == TI_SUB_ROW_BACK))
    {
        SoundEffect(SE_BANK_CORE, SOUND_CORE_CURSOR, SE_2D, NULL);
        ti->Cur = TI_SUB_ROW_START;
    }
    if (KeyTrgPad1(PAD_DOWN) && (ti->Cur == TI_SUB_ROW_START))
    {
        SoundEffect(SE_BANK_CORE, SOUND_CORE_CURSOR, SE_2D, NULL);
        ti->Cur = TI_SUB_ROW_BACK;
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
    LONG i;          // frame buffer index during setup, tile index in the draw loop
    LONG j;          // tile index during setup
    LONG state;      // 0 fade-in wait, 1 input, 2 slide right, 3 slide left, 4 fade-out start, 5 fade-out wait, 6 movie
    LONG choice;     // 0 none or cancel, 1 play MOVIE_R200_3, 2 set SYS_4TH_SURVIVOR
    LONG move_cnt;   // slide step counter 8..0 driving the quartic ease
    LONG ofs_x;      // shift of the edge between the two information tiles, 0 to 0x94
    LONG side;       // selected side, 0 left and 1 right

    Task_suspend(TASK_MAIN);
    FadeSet(0, FADE_BLEND_SUB, 1365, FADE_MASK_RGB, 0);
    FadeAdjust(0, 0, 0, 0, 0, NULL);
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
        FadeSet(0, FADE_BLEND_SUB, -1364, FADE_MASK_RGB, 0);
        FadeAdjust(0, 0, 0, 0, 0, NULL);  // sets the level to 0, so this fade ends after one step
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
                if ((side == 0) && KeyTrgPad1(PAD_RIGHT))
                {
                    SoundEffect(SE_BANK_CORE, SOUND_CORE_CURSOR, SE_2D, NULL);
                    state = 2;
                }
                if ((side == 1) && KeyTrgPad1(PAD_LEFT))
                {
                    SoundEffect(SE_BANK_CORE, SOUND_CORE_CURSOR, SE_2D, NULL);
                    state = 3;
                }
                if (KeyPress(KEY_CONFIRM) || KeyTrgPad(PAD_START))
                {
                    if (side == 0)
                    {
                        SoundEffect(SE_BANK_CORE, SOUND_CORE_CONFIRM, SE_2D, NULL);
                        choice = 1;
                    }
                    else
                    {
                        SoundEffect(SE_BANK_CORE, SOUND_CORE_CONFIRM, SE_2D, NULL);
                        choice = 2;
                    }
                    state = 4;
                }
                if (KeyPress(KEY_CANCEL))
                {
                    SoundEffect(SE_BANK_CORE, SOUND_CORE_CANCEL, SE_2D, NULL);
                    Ti.Main_rtn = TI_RTN_INIT;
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
                FadeSet(0, FADE_BLEND_SUB, 1365, FADE_MASK_RGB, 0);
                FadeAdjust(0, 0, 0, 0, 0, NULL);
                state = 5;
                /* fall through */
            case 5:
                fade_sts = Fade_status(0);
                if (fade_sts != 0)
                {
                    BgSetMode(BG_MODE_CLEAR, 0, 0, 0);
                    switch (choice)
                    {
                    case 1:
                        state = 6;
                        Init_movie_work(MOVIE_R200_3);
                        break;
                    case 2:
                        G.System_flg |= SYS_4TH_SURVIVOR;
                        /* fall through */
                    case 0:
                        Task_signal(TASK_MAIN);
                        Task_exit();
                        break;
                    }
                }
                break;
            case 6:
                while (SysFlag(SYS_MOVIE))
                {
                    Task_sleep(1);
                }
                BgSetMode(BG_MODE_ROOM, 0, 0, 0);
                FadeAdjust(0, 0x7FFF, 255, 255, 255, NULL);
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
    register GLOBAL* pG = &G;
    UCHAR (*Init_tbl)[sizeof(SAVE_DATA)] = (UCHAR (*)[sizeof(SAVE_DATA)])TITLE_INIT_TBL_BUF;  // save-data init table buffer

    G.pFree_work = TITLE_FREE_WORK_BASE;
    Cd_read(INIT_TBL_DAT, (ULONG*)Init_tbl, CD_READ_VSYNC, (UCHAR*)"Init tbl");
    memcpy16((ULONG*)&pG->SaveData, (ULONG*)Init_tbl[G.Save_dat], sizeof(SAVE_DATA));
}

VOID Moji_set_work(VOID)
{
    register ULONG i;  // TitlePrim index
    register ULONG j;  // draw-buffer index
    USHORT tpage;      // texture page of the current Moji_work_tbl entry
    SPRT* p;           // sprite of the entry being initialised
    SPRT2* pp;         // TitlePrim entry being initialised
    DR_MODE* dr;       // draw-mode packet of that entry

    for (j = 0; j < 2; j++)
    {
        for (i = 0; i < CELL_NUM; i++)
        {
            pp = &TitlePrim[i];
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
    if (SysFlag(SYS_TOFU_SURVIVOR))
    {
        SPRT2* pt = TitlePrim;
        pt[CELL_LOGO + 4].Sp[0].x0 += 0x10;
        pt[CELL_LOGO + 4].Sp[0].y0 = pt[CELL_LOGO + 4].Sp[0].y0 + -4;
        pt[CELL_LOGO + 4].Sp[1].x0 += 0x10;
        pt[CELL_LOGO + 4].Sp[1].y0 = pt[CELL_LOGO + 4].Sp[1].y0 + -4;
    }
}

VOID Moji_SelectMode(ULONG Mode, ULONG No, ULONG Dis, ULONG Flg)
{
    ULONG row_idx;    // row index
    ULONG col_idx;    // column index
    ULONG move_pos;   // animation step 0-8 fed to the quartic ease
    UCHAR kido_save;  // copy of Moji_kido applied to the rows that are not moving
    CHAR disp_col;    // pulsing brightness, Disp_cnt + 0x80, of the selected entry
    SPRT* p;          // sprite being updated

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
            p = &TitleSp(row_idx * 2 + col_idx);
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
                        TitleSp(row_idx * 2 + col_idx).clut = 0x7F80;
                    }
                    else
                    {
                        TitleSp(row_idx * 2 + col_idx).clut = 0x7F80;
                    }
                }
                else
                {
                    if (col_idx == 0)
                    {
                        TitleSp(row_idx * 2 + col_idx).clut = 0x7F80;
                    }
                    else
                    {
                        TitleSp(row_idx * 2 + col_idx).clut = 0x7F80;
                    }
                    disp_col = Ti.Disp_cnt + 0x80;
                    p->b0 = disp_col;
                    p->g0 = disp_col;
                    p->r0 = disp_col;
                }
            }
            else
            {
                TitleSp(row_idx * 2 + col_idx).clut = 0x7F8C;
            }
            AddPrim(G.pOt1 + 1, p);
            AddPrim(G.pOt1 + 1, (VOID*)&TitleDm(row_idx * 2 + col_idx));
        }
    }
}

static VOID Moji_mode_disp(LONG Mode)
{
    register ULONG i;    // entry index
    register ULONG j;    // cell within the two-cell entry
    register LONG k;     // index of the highlighted entry within the cell group, 0 to 2
    register SPRT* pSp;  // sprite of the cell being updated
    UCHAR kido;          // copy of Moji_kido2 applied to all three colour channels
    CHAR disp_col;       // highlight brightness, Moji_kido2 + Disp_cnt
    LONG cell;           // first TitlePrim cell of the group plus the column
    LONG ofs;            // cell offset of the current row (row * 2)

    for (i = 0; i < 3; i++)
    {
        for (j = 0; j < 2; j++)
        {
            cell = j + 8;
            pSp = &TitleSp(i * 2 + cell);
            kido = Ti.Moji_kido2;
            pSp->b0 = kido;
            pSp->g0 = kido;
            pSp->r0 = kido;
        }
    }
    // start row: both arms of each column test are equal, the test is kept as written; back row: cell 12 gets CLUT 0x7F80, cell 13 0x7F8C
    for (j = 0; j < 2; j++)
    {
        switch (Mode)
        {
        case TI_SUB_ROW_START:
            if (Ti.Rookie_flg == 1)
            {
                TitleSp(j + 8).clut = 0x7F8C;
                if (j == 0)
                {
                    TitleSp(j + 10).clut = 0x7F80;
                }
                else
                {
                    TitleSp(j + 10).clut = 0x7F80;
                }
                k = 1;
            }
            else
            {
                TitleSp(j + 10).clut = 0x7F8C;
                if (j == 0)
                {
                    TitleSp(j + 8).clut = 0x7F80;
                }
                else
                {
                    TitleSp(j + 8).clut = 0x7F80;
                }
                k = 0;
            }
            TitleSp(j + 12).clut = 0x7F8C;
            break;
        case TI_SUB_ROW_BACK:
            TitleSp(j + 8).clut = 0x7F8C;
            TitleSp(j + 10).clut = 0x7F8C;
            if (j == 0)
            {
                TitleSp(j + 12).clut = 0x7F80;
            }
            else
            {
                TitleSp(j + 12).clut = 0x7F8C;
            }
            k = 2;
            break;
        }
    }
    pSp = &TitleSp(k * 2 + 8);
    disp_col = Ti.Moji_kido2 + Ti.Disp_cnt;
    pSp->b0 = disp_col;
    pSp->g0 = disp_col;
    pSp->r0 = disp_col;
    for (i = 0; i < 3; i++)
    {
        for (j = 0, ofs = i * 2; j < 2; j++)
        {
            LONG c3 = j + 8;  // TitlePrim cell of the column within the group

            AddPrim(G.pOt1 + 1, (VOID*)&TitleSp(ofs + c3));
            AddPrim(G.pOt1 + 1, (VOID*)&TitleDm(ofs + c3));
        }
    }
}

VOID Moji_Game_mode(register ULONG Mode)
{
    register ULONG i;    // row index
    register ULONG j;    // column index within the row
    register ULONG k;    // row of the highlighted entry within the cell group
    register SPRT* pSp;  // sprite of the cell being updated
    UCHAR kido;          // copy of Moji_kido2 applied to all three colour channels
    CHAR disp_col;       // highlight brightness, Moji_kido2 + Disp_cnt
    LONG cell;           // first TitlePrim cell of the group plus the column
    LONG ofs;            // cell offset of the current row (row * 2)

    for (i = 0; i < MOJI_GAME_MODE_NUM; i++)
    {
        for (j = 0; j < 2; j++)
        {
            cell = j + CELL_GAME_MODE;
            pSp = &TitleSp(i * 2 + cell);
            kido = Ti.Moji_kido2;
            pSp->b0 = kido;
            pSp->g0 = kido;
            pSp->r0 = kido;
        }
    }
#ifdef LOCALE_JA_JP
    // both arms of each column test are equal, the test is kept as written
    for (j = 0; j < 2; j++)
    {
        switch (Mode)
        {
        case TI_GM_ROW_ALT:
            if (j == 0)
            {
                TitleSp(j + CELL_GAME_MODE).clut = 0x7F80;
            }
            else
            {
                TitleSp(j + CELL_GAME_MODE).clut = 0x7F80;
            }
            k = TI_GM_ROW_ALT;
            TitleSp(j + (CELL_GAME_MODE + 2)).clut = 0x7F8C;
            TitleSp(j + (CELL_GAME_MODE + 4)).clut = 0x7F8C;
            break;
        case TI_GM_ROW_ARRANGE:
            TitleSp(j + CELL_GAME_MODE).clut = 0x7F8C;
            if (j == 0)
            {
                TitleSp(j + (CELL_GAME_MODE + 2)).clut = 0x7F80;
            }
            else
            {
                TitleSp(j + (CELL_GAME_MODE + 2)).clut = 0x7F80;
            }
            k = TI_GM_ROW_ARRANGE;
            TitleSp(j + (CELL_GAME_MODE + 4)).clut = 0x7F8C;
            break;
        case TI_GM_ROW_BACK:
            TitleSp(j + CELL_GAME_MODE).clut = 0x7F8C;
            TitleSp(j + (CELL_GAME_MODE + 2)).clut = 0x7F8C;
            if (j == 0)
            {
                TitleSp(j + (CELL_GAME_MODE + 4)).clut = 0x7F80;
            }
            else
            {
                TitleSp(j + (CELL_GAME_MODE + 4)).clut = 0x7F80;
            }
            k = TI_GM_ROW_BACK;
            break;
        }
    }
#else
    // arrange row: both arms of the column test are equal, the test is kept as written; back row: the
    // second arm indexes j + CELL_GAME_MODE, so cell CELL_GAME_MODE + 1 gets CLUT 0x7F80 and cell
    // CELL_GAME_MODE + 3 is not written
    for (j = 0; j < 2; j++)
    {
        switch (Mode)
        {
        case TI_GM_ROW_ARRANGE:
            if (j == 0)
            {
                TitleSp(j + CELL_GAME_MODE).clut = 0x7F80;
            }
            else
            {
                TitleSp(j + CELL_GAME_MODE).clut = 0x7F80;
            }
            k = TI_GM_ROW_ARRANGE;
            TitleSp(j + (CELL_GAME_MODE + 2)).clut = 0x7F8C;
            break;
        case TI_GM_ROW_BACK:
            TitleSp(j + CELL_GAME_MODE).clut = 0x7F8C;
            if (j == 0)
            {
                TitleSp(j + (CELL_GAME_MODE + 2)).clut = 0x7F80;
            }
            else
            {
                TitleSp(j + CELL_GAME_MODE).clut = 0x7F80;
            }
            k = TI_GM_ROW_BACK;
            break;
        }
    }
#endif
    pSp = &TitleSp(k * 2 + CELL_GAME_MODE);
    disp_col = Ti.Moji_kido2 + Ti.Disp_cnt;
    pSp->b0 = disp_col;
    pSp->g0 = disp_col;
    pSp->r0 = disp_col;
    for (i = 0; i < MOJI_GAME_MODE_NUM; i++)
    {
        for (j = 0, ofs = i * 2; j < 2; j++)
        {
            LONG c3 = j + CELL_GAME_MODE;  // TitlePrim cell of the column within the group

            AddPrim(G.pOt1 + 1, (VOID*)&TitleSp(ofs + c3));
            AddPrim(G.pOt1 + 1, (VOID*)&TitleDm(ofs + c3));
        }
    }
}

VOID Moji_Sound(register ULONG Mode)
{
    register ULONG i;    // entry index
    register ULONG j;    // cell within the two-cell entry
    register ULONG k;    // index of the highlighted entry within the cell group, 0 to 2
    register SPRT* pSp;  // sprite of the cell being updated
    UCHAR kido;          // copy of Moji_kido2 applied to all three colour channels
    CHAR disp_col;       // highlight brightness, Moji_kido2 + Disp_cnt
    LONG cell;           // first TitlePrim cell of the group plus the column
    LONG ofs;            // cell offset of the current row (row * 2)

    for (i = 0; i < 3; i++)
    {
        for (j = 0; j < 2; j++)
        {
            cell = j + CELL_SOUND;
            pSp = &TitleSp(i * 2 + cell);
            kido = Ti.Moji_kido2;
            pSp->b0 = kido;
            pSp->g0 = kido;
            pSp->r0 = kido;
        }
    }
    // stereo/mono row: both arms of each column test are equal, the test is kept as written; back row:
    // cell CELL_SOUND + 4 gets CLUT 0x7F80, cell CELL_SOUND + 5 0x7F8C
    for (j = 0; j < 2; j++)
    {
        if (Mode == TI_SOUND_ROW_MODE)
        {
            if ((G.Sound_mode & SOUND_MODE_MONO) != 0)
            {
                TitleSp(j + CELL_SOUND).clut = 0x7F8C;
                if (j == 0)
                {
                    TitleSp(j + (CELL_SOUND + 2)).clut = 0x7F80;
                }
                else
                {
                    TitleSp(j + (CELL_SOUND + 2)).clut = 0x7F80;
                }
                k = 1;
            }
            else
            {
                if (j == 0)
                {
                    TitleSp(j + CELL_SOUND).clut = 0x7F80;
                }
                else
                {
                    TitleSp(j + CELL_SOUND).clut = 0x7F80;
                }
                k = 0;
                TitleSp(j + (CELL_SOUND + 2)).clut = 0x7F8C;
            }
            TitleSp(j + (CELL_SOUND + 4)).clut = 0x7F8C;
        }
        else
        {
            TitleSp(j + CELL_SOUND).clut = 0x7F8C;
            TitleSp(j + (CELL_SOUND + 2)).clut = 0x7F8C;
            if (j == 0)
            {
                TitleSp(j + (CELL_SOUND + 4)).clut = 0x7F80;
            }
            else
            {
                TitleSp(j + (CELL_SOUND + 4)).clut = 0x7F8C;
            }
            k = 2;
        }
    }
    pSp = &TitleSp(k * 2 + CELL_SOUND);
    disp_col = Ti.Moji_kido2 + Ti.Disp_cnt;
    pSp->b0 = disp_col;
    pSp->g0 = disp_col;
    pSp->r0 = disp_col;
    for (i = 0; i < 3; i++)
    {
        for (j = 0, ofs = i * 2; j < 2; j++)
        {
            LONG c3 = j + CELL_SOUND;  // TitlePrim cell of the column within the group

            AddPrim(G.pOt1 + 1, (VOID*)&TitleSp(ofs + c3));
            AddPrim(G.pOt1 + 1, (VOID*)&TitleDm(ofs + c3));
        }
    }
}

static VOID Moji_spy_disp(VOID)
{
    register ULONG i;    // row index
    register ULONG j;    // column index within the row
    register SPRT* pSp;  // sprite of the cell being updated
    CHAR disp_col;       // highlight brightness, Disp_cnt + 0x80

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
            pSp = &TitleSp(i * 2 + CELL_SPY_SEL + j);
            pSp->b0 = 0x80;
            pSp->g0 = 0x80;
            pSp->r0 = 0x80;
            // the column test and cell expression are kept even though both arms are equal here
            if (i == Ti.Cur)
            {
                if (j == 0)
                {
                    TitleSp(i * 2 + CELL_SPY_SEL + j).clut = 0x7F80;
                }
                else
                {
                    TitleSp(i * 2 + CELL_SPY_SEL + j).clut = 0x7F80;
                }
                disp_col = Ti.Disp_cnt + 0x80;
                pSp->b0 = disp_col;
                pSp->g0 = disp_col;
                pSp->r0 = disp_col;
            }
            else
            {
                TitleSp(i * 2 + CELL_SPY_SEL + j).clut = 0x7F8C;
            }
            AddPrim(G.pOt1 + 1, (VOID*)&TitleSp(i * 2 + CELL_SPY_SEL + j));
            AddPrim(G.pOt1 + 1, (VOID*)&TitleDm(i * 2 + CELL_SPY_SEL + j));
        }
    }
}

static VOID Title_logo_disp(ULONG Kido_a, ULONG Kido_b, LONG Semi_trans)
{
    SPRT* pPrim;  // logo sprite being updated
    ULONG cnt;    // index of the logo sprite, TitlePrim[CELL_LOGO + cnt]

    cnt = 0;
    do
    {
        pPrim = &TitleSp(cnt + CELL_LOGO);
        pPrim->r0 = pPrim->g0 = pPrim->b0 = Kido_a;
        SetSemiTrans(pPrim, Semi_trans);
        AddPrim(G.pOt1 + 2, pPrim);
        AddPrim(G.pOt1 + 2, (VOID*)&TitleDm(cnt + CELL_LOGO));
        cnt++;
    } while (cnt < 4);
    pPrim = &TitleSp(CELL_LOGO + 4);
    pPrim->r0 = pPrim->g0 = pPrim->b0 = Kido_b;
    AddPrim(G.pOt1 + 2, pPrim);
    AddPrim(G.pOt1 + 2, (VOID*)&TitleDm(CELL_LOGO + 4));
}

VOID Moji_License(VOID)
{
    // ppOt: reloaded once per AddPrim call below
    ULONG** ppOt = &G.pOt1;

    AddPrim(*ppOt + 1, (VOID*)&TitleSp(CELL_LICENSE));
    AddPrim(*ppOt + 1, (VOID*)&TitleDm(CELL_LICENSE));
    Moji_Sample();
}

VOID Moji_Sample(VOID)
{
    // ppOt: reloaded once per AddPrim call below
    ULONG** ppOt = &G.pOt1;

    AddPrim(*ppOt + 1, (VOID*)&TitleSp(CELL_SAMPLE));
    AddPrim(*ppOt + 1, (VOID*)&TitleDm(CELL_SAMPLE));
}

static VOID Title_bg_disp(VOID)
{
    SPRT2* pPrim;  // base of the TitlePrim array
    SPRT2* pP;     // TitlePrim[CELL_BG_FADE], the first fade sprite
    LONG tmp_i;    // copy of Ti.Bg_cnt used for the ease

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
    TitleSp(CELL_BG).y0 = Ti.Bg_y + 0x4C;
    TitleSp(CELL_BG + 1).y0 = Ti.Bg_y + 0x4C;
    TitleSp(CELL_BG + 2).y0 = Ti.Bg_y + 0x4C;
    AddPrim(G.pOt0 + OT_TITLE_BG, (VOID*)&TitleSp(CELL_BG));
    AddPrim(G.pOt0 + OT_TITLE_BG, (VOID*)&TitleDm(CELL_BG));
    AddPrim(G.pOt0 + OT_TITLE_BG, (VOID*)&TitleSp(CELL_BG + 1));
    AddPrim(G.pOt0 + OT_TITLE_BG, (VOID*)&TitleDm(CELL_BG + 1));
    AddPrim(G.pOt0 + OT_TITLE_BG, (VOID*)&TitleSp(CELL_BG + 2));
    AddPrim(G.pOt0 + OT_TITLE_BG, (VOID*)&TitleDm(CELL_BG + 2));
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
    pPrim = TitlePrim;
    pP = &pPrim[CELL_BG_FADE];
    if (Ti.Fade_val > 0)
    {
        pP->Sp[G.Cbuf_id].r0 = pP->Sp[G.Cbuf_id].g0 = pP->Sp[G.Cbuf_id].b0 = (UCHAR)Ti.Fade_val;
        pPrim[CELL_BG_FADE + 1].Sp[G.Cbuf_id].r0 = pPrim[CELL_BG_FADE + 1].Sp[G.Cbuf_id].g0 = pPrim[CELL_BG_FADE + 1].Sp[G.Cbuf_id].b0 = (UCHAR)Ti.Fade_val;
        AddPrim(G.pOt0 + OT_TITLE_FADE, (VOID*)&TitleSp(CELL_BG_FADE));
        AddPrim(G.pOt0 + OT_TITLE_FADE, (VOID*)&TitleSp(CELL_BG_FADE + 1));
        AddPrim(G.pOt0 + OT_TITLE_FADE, (VOID*)&TitleDm(CELL_BG_FADE));
    }
    if (Ti.Fade_val2 > 0)
    {
        pPrim[CELL_BG_FADE + 2].Sp[G.Cbuf_id].r0 = pPrim[CELL_BG_FADE + 2].Sp[G.Cbuf_id].g0 = pPrim[CELL_BG_FADE + 2].Sp[G.Cbuf_id].b0 = (UCHAR)Ti.Fade_val2;
        pPrim[CELL_BG_FADE + 3].Sp[G.Cbuf_id].r0 = pPrim[CELL_BG_FADE + 3].Sp[G.Cbuf_id].g0 = pPrim[CELL_BG_FADE + 3].Sp[G.Cbuf_id].b0 = (UCHAR)Ti.Fade_val2;
        AddPrim(G.pOt0 + OT_TITLE_BG, (VOID*)&TitleSp(CELL_BG_FADE + 2));
        AddPrim(G.pOt0 + OT_TITLE_BG, (VOID*)&TitleSp(CELL_BG_FADE + 3));
        AddPrim(G.pOt0 + OT_TITLE_BG, (VOID*)&TitleDm(CELL_BG_FADE + 2));
    }
}

static VOID Title_moji_tile(VOID)
{
    UCHAR bright;    // Ti.Tile_kido narrowed to a byte brightness
    ULONG cbuf_idx;  // index of the current frame buffer
    TILE* pTile0;    // row 0 tile of the current frame buffer
    TILE* pTile2;    // row 1 tile of the current frame buffer
    GLOBAL* pg;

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
        AddPrim(pg->pOt0 + OT_TITLE_TILE, pTile0);
        AddPrim(pg->pOt0 + OT_TITLE_TILE, pTile2);
        SetDrawMode((DR_MODE*)(&Ti.Moji0 + pg->Cbuf_id), 0, 0, 200, NULL);
        AddPrim(pg->pOt0 + OT_TITLE_TILE, &Ti.Moji0 + pg->Cbuf_id);
    }
}

#ifdef LOCALE_TEX_PAL
#define TI_MSG_ATTR (MESS_SRC_PTR | MOJI_PRI_TEXT)   // MessageSet attribute of the opening messages; no MOJI_PROPORTIONAL here
#else
#define TI_MSG_ATTR (MOJI_PROPORTIONAL | MESS_SRC_PTR | MOJI_PRI_TEXT)   // MessageSet attribute of the opening messages
#endif

VOID Title_game_init(VOID)
{
    register GLOBAL* g;

    Game.Doordemo_flg = DOORDEMO_PLAYER_RESET;
    Ex_demo_skip = 1;
    Main.Scrl_type = 0;
    BgSetMode(BG_MODE_CLEAR, 0, 0, 0);
    Fade_off(0);
    g = &G;
    g->SaveData.Stereo = (g->SaveData.Stereo | G.Sound_mode) & SOUND_MODE_MONO;
    if (StatFlag(STAT_PLAYER))
    {
        G.Save_dat = SAV_DATA_CLAIRE_A;
    }
    else
    {
        G.Save_dat = SAV_DATA_LEON_A;
    }
    if (StatFlag(STAT_SCENARIO_B))
    {
        g->Save_dat++;
    }
    if (SysFlag(SYS_4TH_SURVIVOR))
    {
        g->Save_dat = SAV_DATA_4TH_SURVIVOR;
        G.Status_flg |= STAT_4TH_SURVIVOR;
    }
    if (SysFlag(SYS_EX_BATTLE))
    {
        g->Save_dat = SAV_DATA_EX_BATTLE;
    }
    if (SysFlag(SYS_EX_BATTLE | SYS_NEW_GAME) == (SYS_EX_BATTLE | SYS_NEW_GAME))
    {
        Task_lexecute(TASK_SUB, TASK_SELECT);
    }
    Task_sleep(1);
    if (!SysFlag(SYS_EX_BATTLE | SYS_DEMO_MODE | SYS_4TH_SURVIVOR))
    {
        Task_lexecute(TASK_SUB, TASK_OPENING);
        Task_sleep(1);
    }
    if (SysFlag(SYS_NEW_GAME))
    {
        if (SysFlag(SYS_4TH_SURVIVOR))
        {
            MessageSet(0, 180, TI_MSG_ATTR, (ULONG)OpeningMessage(4), 0);
        }
        else if (!SysFlag(SYS_EX_BATTLE))
        {
            MessageSet(0, 180, TI_MSG_ATTR, (ULONG)OpeningMessage(0), 0);
        }
    }
    else
    {
        if (SysFlag(SYS_EX_BATTLE))
        {
            MessageSet(0, 180, TI_MSG_ATTR, (ULONG)OpeningMessage(5), 0);
        }
        else if (SysFlag(SYS_DEMO_MODE))
        {
            MessageSet(0, 180, TI_MSG_ATTR, (ULONG)OpeningMessage(3), 0);
        }
        else if (g->SaveData.Save_area >= AREA_15 && g->SaveData.Save_area <= AREA_16)
        {
            if (!StatFlag(STAT_SCENARIO_B))
            {
                MessageSet(0, 180, TI_MSG_ATTR, (ULONG)OpeningMessage(0), 0);
            }
            else
            {
                MessageSet(0, 180, TI_MSG_ATTR, (ULONG)OpeningMessage(1), 0);
            }
        }
        else
        {
            MessageSet(0, 180, TI_MSG_ATTR, (ULONG)OpeningMessage(2), 0);
        }
    }
    if (SysFlag(SYS_NEW_GAME))
    {
        if (SysFlag(SYS_EASY_MODE))
        {
            G.Status_flg |= STAT_EASY_MODE;
        }
        Init_tbl_load();
        if (SysFlag(SYS_4TH_SURVIVOR))
        {
            g->SaveData.Stage_no = 2;
            g->SaveData.Room_no = 4;
            g->SaveData.Cut_no = 3;
            g->Player.Pos_x = -7423;
            g->Player.Pos_y = 0;
            g->Player.Pos_z = -24492;
            g->Player.Cdir_y = ANGLE_180;
            g->Player.nFloor = 0;
            if (SysFlag(SYS_TOFU_SURVIVOR))
            {
                g->Player.Id = PLD_0D;
                g->Player.Life = 400;
            }
            else
            {
                g->Player.Id = PLD_0C;
                g->Player.Life = 200;
            }
        }
        else if (SysFlag(SYS_EX_BATTLE))
        {
            g->SaveData.Player_life = (SHORT)*(Ex_battle_life + (ULONG)g->Player.Id);
            g->SaveData.Ex_open_level = (USHORT)g->Ex_battle.Open_level;
            g->SaveData.Sce_timer = Ti.Ex_cur + 1;
            Memcpy(g->SaveData.Ex_rec, g->Ex_battle.Rec, 0x3C);
            g->SaveData.Stage_no = 5;
            g->Font_type = 9;
            g->SaveData.Room_no = 0x12;
            g->SaveData.Cut_no = 1;
            g->Player.Pos_x = -17674;
            g->Player.Pos_z = -7923;
            g->Player.Cdir_y = -1707;
            g->Player.Pos_y = 0;
            g->Player.nFloor = 0;
            g->Player.Life = 200;
            Sce_rnd_item_set();
        }
        else
        {
            if (!StatFlag(STAT_SCENARIO_B))
            {
                g->Player.Pos_x = 18802;
                g->Player.Pos_z = -3164;
                g->SaveData.Stage_no = 0;
                g->SaveData.Room_no = 0;
                g->SaveData.Cut_no = 0;
                g->Player.Pos_y = 0;
                g->Player.Cdir_y = ANGLE_180;
                g->Player.nFloor = 0;
            }
            else
            {
                g->SaveData.Room_no = 4;
                g->Player.Pos_x = -17920;
                g->Player.Pos_z = -21722;
                g->SaveData.Stage_no = 0;
                g->SaveData.Cut_no = 0;
                g->Player.Pos_y = 0;
                g->Player.Cdir_y = 400;
                g->Player.nFloor = 0;
            }
            g->SaveData.Spl_life = 200;
            g->SaveData.Spl_poison = 0;
            g->Player.Id = PLD_00;
            if (StatFlag(STAT_PLAYER))
            {
                g->Player.Id = PLD_01;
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
        if (SysFlag(SYS_DEMO_MODE))
        {
            G.System_flg &= ~SYS_EASY_MODE;
            g->SaveData.Max_item_num = 8;
            G.Status_flg &= ~STAT_EASY_MODE;
            g->SaveData.Stage_no = (SHORT)Demo.Stage_no;
            g->SaveData.Room_no = (SHORT)Demo.Room_no;
            g->SaveData.Cut_no = (SHORT)Demo.Cut_no;
            g->SaveData.Equip_id = Demo.Equip_id;
            St.Equip_item_id = g->SaveData.Equip_id;
            g->SaveData.Equip_no = Demo.Equip_no;
            St.Equip_item_no = g->SaveData.Equip_no;
            g->Player.Id = Demo.Player_id;
            g->Player.Pos_x = (LONG)Demo.Pos_x;
            g->Player.Pos_y = (LONG)Demo.Pos_y;
            g->Player.Pos_z = (LONG)Demo.Pos_z;
            g->Player.Cdir_y = Demo.Cdir_y;
            // floor number: signed height divided by -0x708 (1800)
            g->Player.nFloor = Demo.Pos_y / -0x708;
            Memcpy(g->SaveData.Item_work, Demo.Item_wk, 0x2C);
            g->SaveData.Pl_life = 200;
            g->Player.Life = g->SaveData.Pl_life;
            SkipState = SKIP_NONE;
            Key_idx_last_2 = g->SaveData.Key_idx;
            g->SaveData.Key_idx = Demo.Key_idx;
        }
        else
        {
            g->Player.Id = g->SaveData.Pl_id;
            g->Player.Pos_x = (LONG)g->SaveData.Pl_pos_x;
            g->Player.Pos_y = (LONG)g->SaveData.Pl_pos_y;
            g->Player.Pos_z = (LONG)g->SaveData.Pl_pos_z;
            g->Player.Cdir_y = g->SaveData.Pl_cdir_y;
            g->Player.Life = g->SaveData.Pl_life;
            // floor number: signed height divided by -0x708 (1800)
            g->Player.nFloor = g->SaveData.Pl_pos_y / -0x708;
            if (SysFlag(SYS_EX_BATTLE))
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
    // no default case: a Save_dat outside SAV_DATA_*, or a life class outside 0..3, sets no core bank
    switch (g->Save_dat)
    {
    case SAV_DATA_LEON_A:
    case SAV_DATA_LEON_B:
        Snd_sys_core_set(PLD_00, CORE_VB_READ);
        break;
    case SAV_DATA_CLAIRE_A:
    case SAV_DATA_CLAIRE_B:
        Snd_sys_core_set(PLD_01, CORE_VB_READ);
        break;
    case SAV_DATA_4TH_SURVIVOR:
        if (SysFlag(SYS_TOFU_SURVIVOR))
        {
            Snd_sys_core_set(PLD_0D, CORE_VB_READ);
        }
        else
        {
            Snd_sys_core_set(PLD_0C, CORE_VB_READ);
        }
        break;
    case SAV_DATA_EX_BATTLE:
        switch (Ex_battle_life[g->Player.Id])
        {
        case EX_CHARA_LEON:
            Snd_sys_core_set(PLD_00, CORE_VB_READ);
            break;
        case EX_CHARA_CLAIRE:
            Snd_sys_core_set(PLD_01, CORE_VB_READ);
            break;
        case EX_CHARA_ADA:
            Snd_sys_core_set(PLD_0E, CORE_VB_READ);
            break;
        case EX_CHARA_CHRIS:
            Snd_sys_core_set(PLD_0B, CORE_VB_READ);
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
    while (MessageFlag(MESS_ON))
    {
        Task_sleep(1);
    }
    G.System_flg |= SYS_IN_GAME;
    g->Game_time_offset = VSync(-1);
    Main.Vloop = 2;
    BgSetMode(BG_MODE_ROOM, 0, 0, 0);
    Main.Bg_chg_flg = BG_CHG_NEW_CUT;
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
