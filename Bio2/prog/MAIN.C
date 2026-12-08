/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\MAIN.C
 */

#include "DEF\TYPES.H"
#include "DEF\REGION_PAL.H"
#include <LIBETC.H>
#include <LIBGPU.H>
#include <LIBGS.H>
#include <LIBGTE.H>
#include <LIBPAD.H>
#include <LIBPRESS.H>
#include "MAIN.H"
#include "CD.H"
#include "GAME.H"
#include "LINE_SCR.H"
#include "MOJIDISP.H"
#include "MONITOR.H"
#include "MOVIE.H"
#include "PAD.H"
#include "PSP.H"
#include "ROOM.H"
#include "SLD.H"
#include "SND.H"
#include "SUB.H"
#include "TRANS.H"
#include "DEF\FILECODE.H"
#include "DEF\FLAG.H"
#include "DEF\MEM_MAP.H"

#define RDT_BSS_OFS (ROOM1000_RDT - ROOM100_BSS)

#include "DEF\MATRIX.H"
#include "DEF\PAD_DEF.H"
#include "DEF\PRINT.H"

// actuator alignment table for PadSetActAlign (PAD.C Pad_set)
UCHAR Pad_act_align[6] =
{
    0x00, // 0 //
    0x01, // 1 //
    0xFF, // 2 //
    0xFF, // 3 //
    0xFF, // 4 //
    0xFF, // 5 //
};

// curtain tiles, [top/bottom strip][display buffer]
TILE Curtain[2][2] =
{
    {
        { 0x00000000, 0x00, 0x00, 0x00, 0x00, 0x0000, 0x0000, 0x0140, 0x0018 },    // 0 //
        { 0x00000000, 0x00, 0x00, 0x00, 0x00, 0x0000, 0x0000, 0x0140, 0x0018 }     // 1 //
    },    // row 0 //
    {
        { 0x00000000, 0x00, 0x00, 0x00, 0x00, 0x0000, 0x00D8, 0x0140, 0x0018 },    // 0 //
        { 0x00000000, 0x00, 0x00, 0x00, 0x00, 0x0000, 0x00D8, 0x0140, 0x0018 }     // 1 //
    }     // row 1 //
};

// main work area (struct tagMAIN, MAIN.H); zero-initialised, allocated as a common symbol in .bss
tagMAIN Main;

// pause overlay tiles, per display buffer
TILE Pause[2] =
{
    { 0x00000000, 0x00, 0x00, 0x00, 0x00, 0x0000, 0x0000, 0x0140, 0x00F0 },   // 0 //
    { 0x00000000, 0x00, 0x00, 0x00, 0x00, 0x0000, 0x0000, 0x0140, 0x00F0 }    // 1 //
};

// global work area
tagGLOBAL G;

// LIBGS world-screen matrices; defined here so PSYLINK does not pull GS_123 from LIBGS.LIB
MATRIX GsWSMATRIX;
MATRIX GsMWSMATRIX;    // GS model-world-screen matrix

// SwCARD I/O end event
ULONG Ev0;

// SwCARD time-out event
ULONG Ev1;

// SwCARD new-card event
ULONG Ev2;

// SwCARD error event
ULONG Ev3;

// HwCARD I/O end event
ULONG Ev10;

// HwCARD time-out event
ULONG Ev11;

// HwCARD error event
ULONG Ev13;

VOID main(VOID)
{
    register tagMAIN* pMain; // local alias for global Main work area
    register tagGLOBAL* pG; // local alias for global G state
    RECT rect_unused; // unused; reserves this stack slot
    ULONG Fade_busy; // result of Fade_status: nonzero once fade 0 has finished

    Init_system();
    pMain = &Main;
    pG = &G;
    for (;;)
    {
    frame_start:
        if (pMain->Pollhost_flg != 0)
        {
            trap(0x400);
        }
        pG->pOt0 = pG->Ot0[pG->Cbuf_id];
        pG->pOt1 = pG->Ot1[pG->Cbuf_id];
        pG->pOt2 = pG->Ot2[pG->Cbuf_id];
        pMain->pDb = pMain->Db + pG->Cbuf_id;
        ClearOTagR(pG->pOt0, 8);
        ClearOTagR(pG->pOt1, 0x400);
        ClearOTagR(pG->pOt2, 0x10);
        if (pG->Padd_data[0][0] == 0xFF)
        {
            pG->Padd_data[0][3] = 0xFF;
            pG->Padd_data[0][2] = 0xFF;
            pG->Padd_data[1][3] = 0xFF;
            pG->Padd_data[1][2] = 0xFF;
        }
        if ((G.System_flg & SYS_RESET) != 0)
        {
            goto frame_reset;
        }
        do
        {
            // pause: entered while in game when pad 1 reports 0xFF, and in the USA build also by the Start trigger below
            if ((G.System_flg & SYS_IN_GAME) != 0 &&
                Main.Bg_chg_flg == 0 &&
                Game.Doordemo_flg == DOORDEMO_IDLE &&
                *(USHORT*)&Cd.Cd_rtn_no == (CD_RTN_DONE | (XA_RTN_STOP << 8)) &&    // Cd_rtn_no and Xa_rtn_no in one read
                (G.Stop_flg & STOP_PAD_LOCK) == 0 &&
                (G.System_flg & (SYS_DOOR_PROCESS | SYS_ENDING | SYS_DEMO_MODE | SYS_MOVIE)) == 0 &&
                (G.Status_flg & (STAT_CINESCO | STAT_BG_JUST_DRAWN)) == 0 &&
                (Main.Padoff_stop_flg[1][0] != 0 || pG->Padd_data[0][0] == 0xFF))
            {
                if (pMain->Padoff_stop_flg[0][0] < 2)
                {
                    if (pMain->Padoff_stop_flg[0][0] == 0)
                    {
                        AddPrim(pG->pOt0 + 1, Pause + pG->Cbuf_id);
                        AddPrim(pG->pOt0 + 1, &pMain->Db[pG->Cbuf_id].Pause_Dm);
#if defined(LOCALE_JA_JP)
                        Print14(0x87, 0x6B, PRINT_GREY, MOJI_PROPORTIONAL, (UCHAR*)"Pause");
#elif defined(LOCALE_IT_IT) || defined(LOCALE_ES_ES)
                        Print14(0x87, 0x6B, PRINT_GREY, MOJI_PROPORTIONAL, (UCHAR*)"Pausa");
#elif defined(LOCALE_DE_DE) || defined(LOCALE_FR_FR)
                        Print14(0x87, 0x6B, PRINT_GREY, MOJI_PROPORTIONAL, (UCHAR*)"Pause");
#else
                        Print14(0x87, 0x6B, PRINT_GREY, MOJI_PROPORTIONAL, (UCHAR*)"Paused");
#endif
                    }
                    pMain->Padoff_stop_flg[0][0]++;
                    if (Main.Padoff_stop_flg[1][0] != 0)
                    {
#ifndef LOCALE_JA_JP
                        Snd_bgm_pause(0);
#endif
                        goto frame_update;
                    }
                }
                else
                {
#ifndef LOCALE_JA_JP
                    // rows 2 and 3 hold, as halfwords, the pad 1 buttons held and newly pressed
                    // while paused; R3 also counts as Start
                    *(USHORT*)Main.Padoff_stop_flg[3] = *(USHORT*)Main.Padoff_stop_flg[2];
                    *(USHORT*)Main.Padoff_stop_flg[2] = ~((pG->Padd_data[0][2] << 8) | pG->Padd_data[0][3]);
                    if ((*(USHORT*)Main.Padoff_stop_flg[2] & PAD_R3) != 0)
                    {
                        *(USHORT*)Main.Padoff_stop_flg[2] |= PAD_START;
                    }
                    *(USHORT*)Main.Padoff_stop_flg[3] = *(USHORT*)Main.Padoff_stop_flg[2] &
                        (*(USHORT*)Main.Padoff_stop_flg[3] ^ *(USHORT*)Main.Padoff_stop_flg[2]);
                    if ((*(USHORT*)Main.Padoff_stop_flg[3] & PAD_START) != 0)
                    {
                        Snd_bgm_pause(1);
                        Main.Padoff_stop_flg[1][0] = 0;
                    }
                    Act_mtr_lv[1] = 0;
                    Act_mtr_lv[0] = 0;
#endif
                    VSync(0);
                    goto frame_start;
                frame_reset:
                    {
                        // soft reset, reached only from the SYS_RESET test above
                        RECT rect = { 0x0000, 0x0000, 0x0140, 0x01E0 };    // VRAM area handed to ClearImage

                        pG->Padd1 = 0;
                        DrawSync(0);
                        VSync(0);
                        ResetCallback();
                        Cd.Cd_rtn_no = CD_RTN_DONE;
                        Cd.Xa_rtn_no = XA_RTN_STOP;
                        ClearImage((RECT*)&rect, 0, 0, 0);
                        Bg_set_mode(BG_MODE_CLEAR, RGB(0, 0, 0));
                        Task_kill(0);
                        Task_kill(1);
                        Task_kill(2);
                        Snd_sys_init2();
                        SsEnd();
                        SsQuit();
                        Snd_sys_init();
                        Init_global();
                        Main.Curtain_kido = 0;
                        ClearOTagR(pG->pOt0, 8);
                        ClearOTagR(pG->pOt1, 0x400);
                        ClearOTagR(pG->pOt2, 0x10);
                        Moji_mode_init();
                        Trans_pointer_set();
                        Task_lexecute(0, 0);
                        goto frame_start;
                    }
                }
            }
            else
            {
                pMain->Padoff_stop_flg[0][0] = 0;
#ifndef LOCALE_JA_JP
                if (Main.Padoff_stop_flg[1][0] != 0)
                {
                    break;
                }
#endif
            }
#ifdef LOCALE_JA_JP
            if (Main.Padoff_stop_flg[1][0] == 0)
            {
                Pad_set();
            }
            break;
#else
            Pad_set();
            if ((pG->Padd_trg & PAD_START) == 0)
            {
                break;
            }
            Main.Padoff_stop_flg[1][0] = 1;
            *(USHORT*)Main.Padoff_stop_flg[2] = (USHORT)pG->Padd;
#endif
        } while (1);
        Main.Padoff_stop_flg[1][0] = 0;
    frame_update:
        Trans_pointer_set();
        Moji_mode_init();
        Scheduler();
        pG->Status_flg &= ~(STAT_INSPECT | STAT_BG_JUST_DRAWN);
        if ((G.System_flg & SYS_FADE_OUT) != 0)
        {
            Fade_busy = Fade_status(0);
            if (Fade_busy != 0)
            {
                DrawSync(0);
                PutDispEnv((DISPENV*)&(pMain->pDb)->Disp);
                SetDrawMode((DR_MODE*)&pMain->Fade[0].Dr_mode[pG->Cbuf_id], 1, 0, FADE_BLEND_SUB << 5, NULL);
                Fade_adjust(0, 0x1F, RGB(8, 8, 8), NULL);
            }
            AddPrim(pG->pOt0, (VOID*)&pMain->Fade[0].T[pG->Cbuf_id]);
            AddPrim(pG->pOt0, (VOID*)&pMain->Fade[0].Dr_mode[pG->Cbuf_id]);
            pMain->Fade[0].Kido--;
            if ((INT)((UINT)(USHORT)pMain->Fade[0].Kido << 0x10) < 0)
            {
                G.System_flg &= ~SYS_FADE_OUT;
            }
            DrawSync(0);
            VSync(0);
            DrawOTag(pG->pOt0 + 7);
        }
        else
        {
            Moji_trans_main();
            System_trans();
            Swap_Cbuff();
            Cd_system_control();
        }
    }
}

// three format strings in MAIN's .rdata, unreferenced by code
static const CHAR Main_dbg_fmt0[] = "%2x:";
static const CHAR Main_dbg_fmt1[] = "%d/%d";    // unreferenced debug format
static const CHAR Main_dbg_fmt2[] = "B%2x:";    // unreferenced debug format

VOID Init_system(VOID)
{
    tagMAIN* pMain; // local alias for global Main work area
    tagGLOBAL* pG; // local alias for global G state
    volatile UCHAR Rsv[24]; // stack reservation, never read

    pMain = &Main;
#ifdef REGION_PAL
    SetVideoMode(MODE_PAL);
#endif
    Init_scheduler();
    pG = &G;
#ifdef LOCALE_JA_JP
    pG->System_flg |= SYS_ALT_DEATH_FX;
#else
    pG->System_flg |= SYS_ALT_DATA_SET;
#endif
    ResetCallback();
    SetGraphDebug(0);
    InitGeom();
    Cd_init();
    SetDefDrawEnv((DRAWENV*)pMain, 0, 0, 0x140, 0xF0);
    SetDefDrawEnv((DRAWENV*)&pMain->Db[1].Draw, 0, 0xF0, 0x140, 0xF0);
    SetDefDispEnv((DISPENV*)&pMain->Db[0].Disp, 0, 0xF0, 0x140, 0xF0);
    SetDefDispEnv((DISPENV*)&pMain->Db[1].Disp, 0, 0, 0x140, 0xF0);
#ifdef REGION_PAL
    pMain->Db[0].Disp.screen.y = PAL_SCREEN_Y;
    pMain->Db[1].Disp.screen.y = PAL_SCREEN_Y;
#endif
    pMain->Db[1].Draw.dfe = 1;
    pMain->Db[0].Draw.dfe = 1;
    pMain->Db[1].Draw.dtd = 0;
    pMain->Db[0].Draw.dtd = 0;
    InitCARD(0);
    StartCARD();
    _bu_init();
    pG = &G;
    PadInitDirect((CHAR*)pG->Padd_data, (CHAR*)pG->Padd_data[1]);
    PadStartCom();
    SetDrawMode((DR_MODE*)&pMain->Db[0].Curtain_Dm, 0, 0, 0xC0, NULL);
    SetDrawMode((DR_MODE*)&pMain->Db[1].Curtain_Dm, 0, 0, 0xC0, NULL);
    SetDrawMode((DR_MODE*)&pMain->Db[0].Pause_Dm, 0, 0, 0x80, NULL);
    SetDrawMode((DR_MODE*)&pMain->Db[1].Pause_Dm, 0, 0, 0x80, NULL);
    Init_global();
    G.Cbuf_id = 0;
    Volume_Se = 100;
    Volume_Bgm = 100;
    G.Sound_mode = 0;
    pMain->Key_idx = 0;
    *(ULONG*)&pMain->Rect.x = 0;
    *(ULONG*)&pMain->Rect.w = 0xF00140;
    Moji_init();
    Trans_work_init();
    Line_work_init();
    Task_execute(0, Init_main);
    Task_execute(1, InitGeom_func);
    Task_execute(2, InitGeom_func);
    ResetGraph(0);
}

VOID InitGeom_func(VOID)
{
    InitGeom();
    Task_exit();
}

VOID Init_main(VOID)
{
    register INT i;    // loop counter
    register INT j;    // loop counter
    register tagMAIN* pM = &Main; // local alias for global Main work area

    Snd_sys_init();
    InitGeom();
    Vram_clr(0, 0, 0x400, 0x200);
    SetDispMask(1);
    Bg_set_mode(BG_MODE_CLEAR, RGB(0, 0, 0));
    for (i = 0; i < 4; i++)
    {
        for (j = 0; j < 2; j++)
        {
            pM->Fade[i].T[j].x0 = 0;
            pM->Fade[i].T[j].y0 = 0;
            pM->Fade[i].T[j].w = 0x140;
            pM->Fade[i].T[j].h = 0xF0;
            SetTile(&pM->Fade[i].T[j]);
            SetSemiTrans(&pM->Fade[i].T[j], 1);
            (&pM->Fade[i].T[j])->r0 = 0, (&pM->Fade[i].T[j])->g0 = 0, (&pM->Fade[i].T[j])->b0 = 0;
        }
    }
    Task_sleep(1);
    Main.Padoff_stop_flg[0][1] = 0;
    Task_execute(1, Logo);
    while (!Main.Padoff_stop_flg[0][1])
    {
        Task_sleep(1);
    }
    Card_event_set();
    DecDCTReset(0);
    for (i = 0; i < 2; i++)
    {
        for (j = 0; j < 2; j++)
        {
            SetTile(&Curtain[i][j]);
            SetSemiTrans(&Curtain[i][j], 1);
        }
        SetTile(&Pause[i]);
        SetSemiTrans(&Pause[i], 1);
    }
#ifdef LOCALE_TEX_PAL
    // the same page with the 8-dot-wide font cells of the Italian, German, French and Spanish builds
    Cd_read(TEX_PAL_TIM, TEX_TIM_BUF, 1, (UCHAR*)"TEX_PAL");
#else
    Cd_read(TEX_TIM, TEX_TIM_BUF, 1, (UCHAR*)"TEX TIM");
#endif
    Set_Ctpage(28, 0);
    Mapping_tim(TEX_TIM_BUF);
    G.Dummy8[0] = 0;
    G.Sound_mode = 0;
    Snd_sys_stereo(0);
    PadSetMainMode(0, 1, 2);
    G.Random = 0xD2706CA4;
    G.System_flg |= SYS_INTRO_PENDING;
    Task_lchain(0);
}

VOID Swap_Cbuff(VOID)
{
    static LONG Scrl_h = 240;                    // height of the scrolled band, never changed from 240
    static LONG Scrl_ofs_y = 0;                  // first screen row of the scrolled band, never changed from 0
    static RECT Rect = { 0, 0, 320, 240 };       // rectangle sent to LoadImage
    static LONG Scrl_flg = 0;                    // unused word
    register tagMAIN* pMain = &Main; // local alias for global Main work area
    register tagGLOBAL* pG = &G; // local alias for global G state

    DrawSync(0);
    VSync(Main.Vloop);
    Snd_se_call();
    PutDrawEnv((DRAWENV*)&Main.pDb->Draw);
    PutDispEnv((DISPENV*)&Main.pDb->Disp);
    if (!(G.Status_flg & STAT_BG_HOLD) && G.SaveData.Cut_no != G.Next_cut_no)
    {
        Main.Bg_chg_flg = 1;
    }
    if (G.System_flg & SYS_MOVIE)
    {
        Movie();
    }
    if (pMain->Bg_mode == BG_MODE_ROOM)
    {
        if (pMain->Bg_chg_flg)
        {
            Bg_draw();
            G.Status_flg |= STAT_BG_JUST_DRAWN;
            if (!pMain->Db[0].Draw.ofs[1])
            {
                SetDefDrawEnv((DRAWENV*)&pMain->Db[0].Draw, 0, 240, 320, 240);
                SetDefDrawEnv((DRAWENV*)&pMain->Db[1].Draw, 0, 0, 320, 240);
                SetDefDispEnv((DISPENV*)&pMain->Db[0].Disp, 0, 0, 320, 240);
                SetDefDispEnv((DISPENV*)&pMain->Db[1].Disp, 0, 240, 320, 240);
            }
            else
            {
                SetDefDrawEnv((DRAWENV*)&pMain->Db[0].Draw, 0, 0, 320, 240);
                SetDefDrawEnv((DRAWENV*)&pMain->Db[1].Draw, 0, 240, 320, 240);
                SetDefDispEnv((DISPENV*)&pMain->Db[0].Disp, 0, 240, 320, 240);
                SetDefDispEnv((DISPENV*)&pMain->Db[1].Disp, 0, 0, 320, 240);
            }
            pMain->Db[0].Draw.dfe = pMain->Db[1].Draw.dfe = 1;
            pMain->Db[0].Draw.dtd = pMain->Db[1].Draw.dtd = 0;
#ifdef REGION_PAL
            pMain->Db[0].Disp.screen.y = PAL_SCREEN_Y;
            pMain->Db[1].Disp.screen.y = PAL_SCREEN_Y;
#endif
            if (G.System_flg & SYS_MOVIE)
            {
                goto movie_draw;
            }
            goto no_draw;
        }
        {
            register ULONG* pAdr; // buffer for the screen rows from Scrl_y down
            register ULONG* pAdr2; // buffer whose last Scrl_y rows go on top (G.Scrl_flg bit 0 swaps the two)

            if (pG->Scrl_flg & 1)
            {
                pAdr = pG->pRoom->pScrl;
                pAdr2 = SCRL_BUF;
            }
            else
            {
                pAdr = SCRL_BUF;
                pAdr2 = pG->pRoom->pScrl;
            }
            if (pMain->Scrl_type)
            {
                pAdr += 5;
            }
            if (Scrl_ofs_y)
            {
                Rect.y = pMain->pDb->Draw.ofs[1];
                Rect.h = Scrl_ofs_y;
                LoadImage(&Rect, pAdr);
            }
            Rect.y = pMain->pDb->Draw.ofs[1] + Scrl_ofs_y;
            Rect.h = pG->Scrl_y;
            LoadImage(&Rect, pAdr2 + (Scrl_ofs_y + Scrl_h - pG->Scrl_y) * 160);
            Rect.y = pMain->pDb->Draw.ofs[1] + Scrl_ofs_y + pG->Scrl_y;
            Rect.h = Scrl_h - pG->Scrl_y;
            LoadImage(&Rect, pAdr + Scrl_ofs_y * 160);
            if (Scrl_h != 240)
            {
                Rect.y = pMain->pDb->Draw.ofs[1] + Scrl_ofs_y + Scrl_h;
                Rect.h = 240 - (Scrl_ofs_y + Scrl_h);
                LoadImage(&Rect, pAdr + (Scrl_ofs_y + Scrl_h) * 160);
            }
        }
    }
    if (pMain->Bg_mode == BG_MODE_CLEAR)
    {
        SetTile((TILE*)&pMain->pDb->Bg_clr);
        AddPrim(pG->pOt2 + 15, &pMain->pDb->Bg_clr);
    }
movie_draw:
    DrawOTag(pG->pOt2 + 15);
    DrawOTag(pG->pOt1 + 1023);
    DrawOTag(pG->pOt0 + 7);
no_draw:
    pG->Cbuf_id ^= 1;
    if (!(G.System_flg & SYS_MOVIE))
    {
        pMain->Bg_chg_flg = 0;
    }
}

VOID Bg_set_mode(ULONG Mode, ULONG Rgb)
{
    tagMAIN* pMain; // local alias for global Main work area
    UINT i;    // loop counter

    pMain = &Main;
    Main.Bg_mode = (UCHAR)Mode;
    if (Mode == BG_MODE_CLEAR)
    {
        for (i = 0; i < 2; i++)
        {
            *(ULONG*)&pMain->Db[i].Bg_clr.r0 = Rgb;
            *(ULONG*)&pMain->Db[i].Bg_clr.x0 = 0;
            *(ULONG*)&pMain->Db[i].Bg_clr.w = 0xF00140;
        }
    }
}

VOID Bg_draw(VOID)
{
    static RECT Rect = { 0, 0, 16, 240 };    // background strip rectangle in VRAM
    register tagGLOBAL* pG = &G; // local alias for global G state
    register LONG i;    // loop counter
    register UCHAR* pBuf; // byte offset into the BS buffer, advanced 0x400 per chunk
    register USHORT (*pBsize)[16]; // per-room, per-cut BS file sizes in bytes
    UCHAR Act[2]; // saved Dual Shock actuator levels

    // vibration is stopped while the background loads and restored at the end
    Act[0] = Act_mtr_lv[0];
    Act[1] = Act_mtr_lv[1];
    Act_mtr_lv[1] = 0;
    Act_mtr_lv[0] = 0;
    if (Main.Bg_chg_flg == 2)
    {
        goto redraw;
    }

    pG->SaveData.Cut_no_old = pG->SaveData.Cut_no;
    pG->SaveData.Cut_no = pG->Next_cut_no;
    pG->Cccut = Ccut_search(pG->SaveData.Cut_no);

    do
    {
    } while (0);

    if (!(G.System_flg & SYS_PSP_TRANS))
    {
        Psp_set();
    }

    pBsize = (USHORT (*)[16])pG->pBs_size;

    if (G.System_flg & SYS_BS_READ_SKIP)
    {
        G.System_flg &= ~SYS_BS_READ_SKIP;
        goto tim_desld;
    }

    Cd.Check_sum_flg = CD_SUM_CHECK_BS; // Cd_read accepts a mismatch only for CD_SUM_IGNORE, so the BS read is still verified
    Cd.Fsize = pBsize[pG->SaveData.Room_no][pG->SaveData.Cut_no];
    Cd.Fno = ((SHORT*)Rdt_tbl[pG->SaveData.Stage_no])[pG->SaveData.Room_no] - RDT_BSS_OFS;
    Cd.Fsum = ((UCHAR (*)[16])pG->pBs_check_sum)[pG->SaveData.Room_no][pG->SaveData.Cut_no];
    Cd.Fsector = CD_LBA(floc[Cd.Fno]) + pG->SaveData.Cut_no * 32;
    Cd_read(Cd.Fno, (ULONG*)BG_BS_BUF, 2, (UCHAR*)"BS");
    Cd.Check_sum_flg = CD_SUM_CHECK;
tim_desld:
    if (*(ULONG*)((UCHAR*)BG_BS_BUF + pBsize[pG->SaveData.Room_no][pG->SaveData.Cut_no] - 4))
    {
        Desld_init((ULONG*)BG_TIM_BUF);
        i = *(ULONG*)((UCHAR*)BG_BS_BUF + pBsize[pG->SaveData.Room_no][pG->SaveData.Cut_no] - 8);
        pBuf = (UCHAR*)i;
        do
        {
            memcpy16((ULONG*)SCRATCHPAD, (ULONG*)(pBuf + BG_BS_BUF), 0x400);
            pBuf += 0x400;
        } while (!Desld_proc());
        {
            register USHORT Tpage_clut = CTPAGE(*pG); // saved texture page/CLUT, restored after the TIM mapping

            Set_Ctpage(21, 0);
            Mapping_tim((ULONG*)BG_TIM_BUF);
            CTPAGE(*pG) = Tpage_clut;
        }
    }
redraw:
    Rect.x = 0;
    Rect.y = Main.Rect.y = Main.pDb->Draw.ofs[1];

    DecDCTReset(0);
    DecDCToutCallback((CODE_PTR)0x0);
    DecDCTvlc((ULONG*)BG_BS_BUF, (ULONG*)BG_DCT_IN_BUF);
    DecDCTin((ULONG*)BG_DCT_IN_BUF, 0);

    for (i = 0; i < 320; i += 16)
    {
        DecDCTout((ULONG*)BG_IMG_BUF, 0x780);
        DecDCToutSync(0);
        LoadImage(&Rect, (ULONG*)BG_IMG_BUF);
        Rect.x += 16;
    }

    StoreImage((RECT*)&Main.Rect, (ULONG*)BG_IMG_BUF);
    SetGeomScreen(pG->pRoom->pRcut[pG->SaveData.Cut_no].ViewR >> 7);
    Set_view(pG->pRoom->pRcut[pG->SaveData.Cut_no].View_p, pG->pRoom->pRcut[pG->SaveData.Cut_no].View_r);
    Act_mtr_lv[0] = Act[0];
    Act_mtr_lv[1] = Act[1];
}

VOID Fade_set(USHORT Attr, SHORT Add, ULONG Mask, ULONG Pri)
{
    FADE* pF; // fade record of the slot in Attr
    USHORT Kido_bias; // 0x8000 bias for the start brightness when Add is negative

    pF = &Main.Fade[(UCHAR)Attr]; // see FADE_ATTR: slot in the low byte, blend in the high byte
    pF->Add = Add;
    pF->Hrate = (USHORT)(LONG)(Attr >> 8);
    pF->Pri = Pri;
    if ((Mask & FADE_MASK_RED) != 0)
    {
        pF->Mask_r = 0xFF;
    }
    else
    {
        pF->Mask_r = 0;
    }
    pF->Mask_g = (Mask & FADE_MASK_GREEN) == 0 ? 0 : 0xFF;
    if ((Mask & FADE_MASK_BLUE) != 0)
    {
        pF->Mask_b = 0xFF;
    }
    else
    {
        pF->Mask_b = 0;
    }
    SetDrawMode((DR_MODE*)pF->Dr_mode, 1, 0, (UINT)pF->Hrate << 5, NULL);
    SetDrawMode((DR_MODE*)&pF->Dr_mode[1], 1, 0, (UINT)pF->Hrate << 5, NULL);
    *(ULONG*)&pF->Rect.w = 0xF00140;
    *(ULONG*)&pF->Rect.x = 0;
    if (0 > (INT)((SHORT)(SHORT)Add << 0x10))
    {
        Kido_bias = -0x8000;
        pF->Kido = Add + Kido_bias;
    }
    else
    {
        pF->Kido = 0;
    }
}

VOID Fade_adjust(ULONG No, ULONG Kido, ULONG Rgb, RECT* Rect)
{
    ULONG Color; // packed RGB with the tile's alpha/code byte in bits 24-31
    UCHAR alpha; // tile code byte kept from fade tile 0
    FADE* pF; // fade record being adjusted

    pF = &Main.Fade[No];
    alpha = pF->T[0].code;
    pF->Kido = (SHORT)Kido;
    Color = Rgb | (UINT)alpha << 0x18;
    *(ULONG*)&pF->T[G.Cbuf_id].r0 = Color;
    if (Rect != NULL)
    {
        *(ULONG*)&pF->Rect.x = *(ULONG*)&Rect->x;
        *(ULONG*)&pF->Rect.w = *(ULONG*)&Rect->w;
    }
    else
    {
        *(ULONG*)&pF->Rect.x = 0;
        *(ULONG*)&pF->Rect.w = 0xF00140;
    }
}

VOID Fade_off(ULONG No)
{
    *(SHORT*)&Main.Fade[No].Kido = -1;
}

ULONG Fade_status(ULONG No)
{
    return (UINT)(INT)*(SHORT*)&Main.Fade[No].Kido >> 0x1F;
}

VOID System_trans(VOID)
{
    register LONG i;    // loop counter
    register ULONG mask; // brightness (Kido >> 7) applied to each channel mask
    register FADE* pF = Main.Fade; // walks the four fade records
    register tagGLOBAL* pG = &G; // local alias for global G state

    i = 4;
    do
    {
        if (pF->Kido >= 0)
        {
            mask = pF->Kido >> 7;

            pF->T[pG->Cbuf_id].r0 = pF->Mask_r & mask;
            pF->T[pG->Cbuf_id].g0 = pF->Mask_g & mask;
            pF->T[pG->Cbuf_id].b0 = pF->Mask_b & mask;
            pF->Kido += pF->Add;
            *(ULONG*)&pF->T[pG->Cbuf_id].x0 = *(ULONG*)&pF->Rect.x;
            *(ULONG*)&pF->T[pG->Cbuf_id].w = *(ULONG*)&pF->Rect.w;
            if (i < 2)
            {
                AddPrim(pG->pOt2 + pF->Pri, &pF->T[pG->Cbuf_id]);
                AddPrim(pG->pOt2 + pF->Pri, &pF->Dr_mode[pG->Cbuf_id]);
            }
            else
            {
                AddPrim(pG->pOt0 + pF->Pri, &pF->T[pG->Cbuf_id]);
                AddPrim(pG->pOt0 + pF->Pri, &pF->Dr_mode[pG->Cbuf_id]);
            }
        }
        pF++;
        i--;
    } while (i > 0);

    if (G.Status_flg & STAT_CINESCO)
    {
        if (Main.Curtain_kido < 0xF0)
        {
            Main.Curtain_kido += 0x10;
        }
    }
    else if (Main.Curtain_kido >= 0x10)
    {
        Main.Curtain_kido -= 0x10;
    }

    Curtain[0][pG->Cbuf_id].b0 = Curtain[0][pG->Cbuf_id].g0 = Curtain[0][pG->Cbuf_id].r0 =
        Curtain[1][pG->Cbuf_id].b0 = Curtain[1][pG->Cbuf_id].g0 = Curtain[1][pG->Cbuf_id].r0 =
        Main.Curtain_kido;

    if ((G.System_flg & SYS_DOOR_INIT) == 0)
    {
        if (Main.Curtain_kido)
        {
            AddPrim(pG->pOt0 + 4, &Curtain[0][pG->Cbuf_id]);
            AddPrim(pG->pOt0 + 4, &Curtain[1][pG->Cbuf_id]);
            AddPrim(pG->pOt0 + 4, &Main.pDb->Curtain_Dm);
        }
    }
}

VOID Init_global(VOID)
{
#ifdef DISC2
    register tagGLOBAL* pG = &G; // local alias for global G state

    Memclr(&pG->Status_flg, GLOBAL_CLR_WORDS);
#else
    Memclr(&G.Status_flg, GLOBAL_CLR_WORDS);
#endif
    // every fade level starts at Kido -1
    Main.Fade[0].Kido = -1;
    Main.Fade[1].Kido = -1;
    Main.Fade[2].Kido = -1;
    Main.Fade[3].Kido = -1;
    G.SaveData.Cut_no_old = -1;
    G.SaveData.Room_no_old = -1;
#ifdef LOCALE_JA_JP
    Moji.Mess_flg = 0;
#endif
    // the first four bytes of each pad data block become {0, 0, 0xFF, 0xFF}
    *(ULONG*)&G.Padd_data[0][0] = 0xFFFF0000;
    *(ULONG*)&G.Padd_data[1][0] = 0xFFFF0000;
#ifndef LOCALE_JA_JP
    Moji.Mess_flg = 0;
#endif
    G.System_flg &= (SYS_EX_BATTLE | SYS_TIMER | SYS_TOFU_SURVIVOR | SYS_ROOM_LOAD_WAIT | SYS_ALT_DATA_SET | SYS_FRESH_START | SYS_ALT_DEATH_FX);
#ifdef LOCALE_JA_JP
    G.System_flg &= ~SYS_ALT_DATA_SET;
#endif
    G.SaveData.Key_idx = Main.Key_idx;
#ifdef DISC2
    pG->Status_flg |= STAT_PLAYER;      // this disc's player slot is PL1
#endif
}

ULONG Cut_check(ULONG Flg)
{
    tagGLOBAL* pG; // local alias for global G state
    VCUT* cp; // candidate camera-switch region for the current cut

    pG = &G;
    for (cp = &pG->Cccut_next[1]; cp->Fcut == pG->Next_cut_no; cp++)
    {
        if (cp->Be_flg != 0 && (cp->nFloor == 0xFF || cp->nFloor == pG->Player.nFloor) &&
            Hit_ck_point4((VECTOR*)&pG->Player.Pos_x, cp) != 0)
        {
            Cut_change(cp->Tcut);
            return 1;
        }
    }
    if (Flg != 0)
    {
        Cut_change(pG->Next_cut_no);
        return 1;
    }
    return 0;
}

VOID Cut_change(ULONG Fc)
{
    G.Next_cut_no = (UCHAR)Fc;
    G.Cccut_next = Ccut_search(Fc);
}

VCUT* Ccut_search(ULONG Fc)
{
    VCUT* pCcut; // walks the room's VCUT table to the entry for Fc

    pCcut = (G.pRoom)->pVcut;
    while (pCcut->Fcut != Fc)
    {
        pCcut++;
    }
    return pCcut;
}

ULONG Hit_ck_point4(VECTOR* p, VCUT* cp)
{
    register LONG x; // point X relative to origin corner
    register LONG y; // point Z relative to origin corner
    register LONG a; // edge 0->1 X delta
    register LONG b; // edge 0->1 Z delta
    register LONG c; // edge 0->3 X delta
    register LONG d; // edge 0->3 Z delta
    register LONG e; // origin corner X (Xz[0][0])
    register LONG f; // origin corner Z (Xz[0][1])

    e = cp->Xz[0][0];
    f = cp->Xz[0][1];
    x = p->vx - e;
    y = p->vz - f;
    a = cp->Xz[1][0] - e;
    b = cp->Xz[1][1] - f;
    c = cp->Xz[3][0] - e;
    d = cp->Xz[3][1] - f;
    if (a * y > b * x || c * y < d * x)
    {
        return 0;
    }
    // same wedge test from the opposite corner: x/y become relative to corner 2, a/b the edge
    // 2->1 and c/d the edge 2->3
    x -= cp->Xz[2][0] - e;
    y -= cp->Xz[2][1] - f;
    a -= cp->Xz[2][0] - e;
    b -= cp->Xz[2][1] - f;
    c -= cp->Xz[2][0] - e;
    d -= cp->Xz[2][1] - f;
    if (a * y < b * x || c * y > d * x)
    {
        return 0;
    }
    return 1;
}

ULONG Hit_ck_box(VECTOR* p, BOX* q)
{
    if ((ULONG)(p->vx - q->X) > q->W || (ULONG)(p->vz - q->Z) > q->D)
    {
        return 0;
    }

    return 1;
}

VOID Card_event_set(VOID)
{
    EnterCriticalSection();
    Ev0 = OpenEvent(0xF4000001, 4, 0x2000, NULL);
    Ev1 = OpenEvent(0xF4000001, 0x100, 0x2000, NULL);
    Ev2 = OpenEvent(0xF4000001, 0x2000, 0x2000, NULL);
    Ev3 = OpenEvent(0xF4000001, 0x8000, 0x2000, NULL);
    Ev10 = OpenEvent(0xF0000011, 4, 0x2000, NULL);
    Ev11 = OpenEvent(0xF0000011, 0x100, 0x2000, NULL);
    Ev13 = OpenEvent(0xF0000011, 0x8000, 0x2000, NULL);
    ExitCriticalSection();
    EnableEvent(Ev0);
    EnableEvent(Ev1);
    EnableEvent(Ev2);
    EnableEvent(Ev3);
    EnableEvent(Ev10);
    EnableEvent(Ev11);
    EnableEvent(Ev13);
}

VOID Logo(VOID)
{
    Main.Scrl_type = 1;
    Bg_set_mode(BG_MODE_ROOM, RGB(0, 0, 0));
    Cd_read(GWARNING_TIM, SCRL_BUF, 0, (UCHAR*)"Warning");
    Fade_set(FADE_ATTR(0, FADE_BLEND_SUB), -0x400, FADE_MASK_RGB, 0);
    while (Fade_status(0) == 0)
    {
        Task_sleep(1);
    }
    Main.Padoff_stop_flg[0][1] = 1;
    do
    {
        Task_sleep(1);
    } while (Main.Padoff_stop_flg[0][1] != 2);
    Fade_set(FADE_ATTR(0, FADE_BLEND_SUB), 0x400, FADE_MASK_RGB, 0);
    while (Fade_status(0) == 0)
    {
        Task_sleep(1);
    }
    Main.Scrl_type = 0;
    Bg_set_mode(BG_MODE_CLEAR, RGB(0, 0, 0));
#ifdef PAL_LOGO
    Init_movie_work(PAL_LOGO_STR);
    while (G.System_flg & SYS_MOVIE)
    {
        Task_sleep(1);
    }
#endif
    Main.Padoff_stop_flg[0][1] = 0;
    Task_exit();
}
