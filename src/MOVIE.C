/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\MOVIE.C
 */

#define _MOVIE_C_

#include "TYPES.H"
#include "VIDEO.H"
#include <LIBCD.H>
#include <LIBDS.H>
#include <LIBETC.H>
#include <LIBGPU.H>
#include <LIBGS.H>
#include <LIBPRESS.H>
#include <LIBSND.H>
#include "MOVIE.H"
#include "CD.H"
#include "MAIN.H"
#include "PAD.H"
#include "SND.H"
#include "STATUS.H"
#include "FILE\FILECODE.H"
#include "FLAG\FLAG_BG_MODE.H"
#include "FLAG\FLAG_SYSTEM.H"
#include "MEM_MAP.H"
#include "INPUT\PAD_DEF.H"

extern volatile INT StCdIntrFlag;

#if defined(LOCALE_JA_JP)
#include "LOCALE\ja-jp\CAPTION_TBL.H"
#elif defined(LOCALE_IT_IT)
#include "LOCALE\it-it\CAPTION_TBL.H"
#elif defined(LOCALE_DE_DE)
#include "LOCALE\de-de\CAPTION_TBL.H"
#elif defined(LOCALE_FR_FR)
#include "LOCALE\fr-fr\CAPTION_TBL.H"
#elif defined(LOCALE_ES_ES)
#include "LOCALE\es-es\CAPTION_TBL.H"
#endif
#include "MOVIE\MOVIE_TBL.H"

// movie work data, no initialisers: all in bss
DslFILTER Channel;      // XA channel filter
VM_DISP Vm_disp;        // movie display state
VM_FRAME* pVm_frm;      // current frame header, at the start of the work buffer
VM_WORK Vm_work;        // movie playback state
DslLOC Loc;             // disc position for DsIntToPos/DsRead2
UCHAR* pMovie_result;   // command result byte, points into Ret_Value
UCHAR Ret_Value[8];     // command result buffer
DslATV* pAtv;           // CD audio mix levels passed to DsMix
DslFILE* pFile;         // set by Init_movie_work, not read
#if defined(LOCALE_JA_JP) || defined(LOCALE_TEX_PAL)
CAPTION* pCaption;      // subtitle state, in the work buffer after pVm_frm
#endif

VOID Init_movie_work(ULONG Id)
{
    ULONG* pBuff;          // base of the work buffers, chosen by Work_top
    ULONG width;           // VRAM width of a 16-pixel strip in 16-bit units: 16, or 24 for RGB24
    MOVIE_TBL* pMovie_tbl; // row of movie Id
    VM_WORK* pWork = &Vm_work;
    VM_DISP* pDisp = &Vm_disp;

    pMovie_tbl = &Movie_tbl[Id];

    // any Work_top other than MOVIE_WORK_* leaves pBuff unset
    switch (pMovie_tbl->Work_top)
    {
    case MOVIE_WORK_FRAME0:
        pBuff = MOVIE_FRAME_BUF0;
        break;

    case MOVIE_WORK_FRAME1:
        pBuff = MOVIE_FRAME_BUF1;
        break;

    case MOVIE_WORK_FREE:
        pBuff = (ULONG*)G.pFree_work;
        break;
    }

    pVm_frm = (VM_FRAME*)pBuff;
    G.Movie_id = Id;
    G.Movie_Isrgb24 = pMovie_tbl->Isrgb24;
#if defined(LOCALE_JA_JP) || defined(LOCALE_TEX_PAL)
    pCaption = (CAPTION*)(pVm_frm + 1);
    pFile = (DslFILE*)(pCaption + 1);
    pAtv = (DslATV*)(pFile + 1);
#else
    pFile = (DslFILE*)(pVm_frm + 1);
    pAtv = (DslATV*)(pVm_frm + 4);
#endif
    pWork->Movie_w = pMovie_tbl->Disp_w;
    pMovie_result = Ret_Value;
    pWork->Rno = VM_RNO_INIT;
    pWork->Movie_sync = 0;
    width = 16;
    if (G.Movie_Isrgb24 == MOVIE_RGB24)
    {
        width = 24;
    }
    pDisp->Width = width;
    pDisp->Rect.w = width;
    pDisp->Pos_x = pMovie_tbl->Pos;
    pDisp->Pos_y = pMovie_tbl->Pos >> 16;
    pDisp->Attribute = pMovie_tbl->Attribute;
    pDisp->Isrgb24 = pMovie_tbl->Isrgb24;

    if (pDisp->Attribute & MOVIE_ATTR_INHERIT)
    {
        if (pWork->Eom == EOM_ABORT)
        {
            // previous movie skipped or timed out: this one is marked ended
            pWork->Eom = EOM_END;
            SkipState = SKIP_MOVIE;
            pDisp->Attribute = (pDisp->Attribute & ~MOVIE_ATTR_END_WHITE) | MOVIE_ATTR_END_BLACK;
        }
        else
        {
            pWork->Eom = EOM_PLAYING;
            SkipState = SKIP_NONE;
        }
    }
    else
    {
        pWork->Eom = EOM_PLAYING;
    }

#ifdef LOCALE_JA_JP
    pWork->Movie_volume = pMovie_tbl->Volume;
#else
    // table volume scaled by the BGM volume in percent; the operands promote to int, so the division is
    // signed, but the product (at most 65535 * 255) is never negative
    pWork->Movie_volume = pMovie_tbl->Volume * Volume_Bgm / 100;
#endif
    pWork->Frame = 0;
    pWork->Free0 = 0;
    pWork->Movie_cancel = pMovie_tbl->Cancel;
    G.System_flg = (G.System_flg | SYS_MOVIE) & ~SYS_MOVIE_UPDATE;
    Pad_vib_init();
}

VOID Movie(VOID)
{
    static VOID (*pMovie_proc_tbl[5])(VOID) =
    {
        Movie_init,
        Movie_main,
        Movie_exit,
        NULL,
        NULL
    };

    do
    {
        pMovie_proc_tbl[Vm_work.Rno]();
        if (SysFlag(SYS_MOVIE_UPDATE))
        {
            Main.Db[G.Cbuf_id ^ 1].Disp.isrgb24 = (UCHAR)G.Movie_Isrgb24;
            Main.Db[G.Cbuf_id ^ 1].Disp.disp.w = Vm_work.Movie_w;
        }
        if (Vm_work.Frame != 0)
        {
            G.Cbuf_id ^= 1;
        }
    } while (Vm_work.Rno < VM_RNO_EXIT);
}

static VOID Movie_init(VOID)
{
    VM_DISP* pDisp = &Vm_disp;
    VM_WORK* pWork = &Vm_work;
    RECT Rect = { SCREEN_X, 0, MOVIE_SAVE_W, SCREEN_Y * 2 }; // VRAM saved under the movie (all of it, or the first piece with MOVIE_ATTR_SPLIT_SAVE)
    RECT Rect2 = { 448, SCREEN_Y, MOVIE_SAVE_W2, SCREEN_Y }; // VRAM saved under the movie (second piece, MOVIE_ATTR_SPLIT_SAVE only)

    // MOVIE_ATTR_OVER_GAME: the movie is drawn over the game screen; an RGB24 one saves the VRAM under it for Movie_exit
    if (pDisp->Attribute & MOVIE_ATTR_OVER_GAME)
    {
        Set_movie_volume2(pWork->Movie_volume);
        SsSetSerialAttr(SS_SERIAL_A, SS_MIX, SS_SON);
#if defined(LOCALE_JA_JP) || defined(LOCALE_TEX_PAL)
        Caption_set(Movie_tbl[G.Movie_id].Caption_id);
#endif
        if (pDisp->Isrgb24 == MOVIE_RGB24)
        {
            if (pDisp->Attribute & MOVIE_ATTR_SPLIT_SAVE)
            {
                // w and h are one word store
                *(ULONG*)&Rect.w = (SCREEN_Y << 16) | MOVIE_SAVE_W;
                StoreImage(&Rect, (ULONG*)(((ULONG)G.pFree_work + 15) & ~15));
                G.pFree_work += MovieSaveSize(MOVIE_SAVE_W, SCREEN_Y);
                StoreImage(&Rect2, (ULONG*)(((ULONG)G.pFree_work + 15) & ~15));
                G.pFree_work += MovieSaveSize(MOVIE_SAVE_W2, SCREEN_Y);
            }
            else
            {
                StoreImage(&Rect, (ULONG*)(((ULONG)G.pFree_work + 15) & ~15));
                G.pFree_work += MovieSaveSize(MOVIE_SAVE_W, SCREEN_Y * 2);
            }
            DrawSync(0);
        }
        if (Open_movie(G.Movie_id))
        {
            Movie_end();
            pWork->Status = VM_STATUS_TIMEOUT;
            pWork->Rno += VM_RNO_EXIT;  // from VM_RNO_INIT
        }
        else
        {
            pWork->Status = VM_STATUS_OK;
            pWork->Frame = 0;
            pWork->Rno++;
        }
    }
    else if (pWork->Eom != EOM_PLAYING)
    {
        Movie_end();
        pWork->Rno += VM_RNO_EXIT;      // from VM_RNO_INIT
    }
    else
    {
        Set_movie_volume2(pWork->Movie_volume);
        SsSetSerialAttr(SS_SERIAL_A, SS_MIX, SS_SON);
#if defined(LOCALE_JA_JP) || defined(LOCALE_TEX_PAL)
        Caption_set(Movie_tbl[G.Movie_id].Caption_id);
#endif
        if (Open_movie(G.Movie_id))
        {
            Movie_end();
            pWork->Status = VM_STATUS_TIMEOUT;
            pWork->Rno += VM_RNO_EXIT;  // from VM_RNO_INIT
        }
        else
        {
            pWork->Status = VM_STATUS_OK;
            if (pDisp->Attribute & MOVIE_ATTR_BG_OFF)
            {
                Fade_off(0);
                BgSetMode(BG_MODE_NONE, 0, 0, 0);
            }
            pWork->Frame = 0;
            pWork->Rno++;
        }
    }
}

static VOID Movie_main(VOID)
{
    VM_WORK* pWork = &Vm_work;
    VM_DISP* pDisp = &Vm_disp;
    SHORT Eom; // Play_movie result
    RECT Rect; // VRAM area cleared before the next frame is decoded into it

    DrawSync(0);
    VSync(2);
    PutDrawEnv(&Main.Db[G.Cbuf_id].Draw);
    PutDispEnv(&Main.Db[G.Cbuf_id].Disp);

    if (pWork->Frame < 2)
    {
        // clear the half of VRAM the next frame is decoded into; x and y are one word store, w and h another
        if (Main.Db[0].Draw.ofs[1] == 0)
        {
            *(ULONG*)&Rect = (G.Cbuf_id != 0) ? (SCREEN_Y << 16) : 0;
        }
        else
        {
            *(ULONG*)&Rect = (G.Cbuf_id == 0) ? (SCREEN_Y << 16) : 0;
        }
        if (pDisp->Isrgb24 == MOVIE_RGB24)
        {
            *(ULONG*)&Rect.w = ScreenRes24;
        }
        else
        {
            *(ULONG*)&Rect.w = ScreenRes;
        }
        ClearImage(&Rect, 0, 0, 0);

        if (pWork->Frame == 0)
        {
            G.System_flg |= SYS_MOVIE_UPDATE;
            if (G.Movie_id != MOVIE_R704_2)
            {
                Movie_xa_start();
            }
        }
    }

    pWork->Frame++;
    Eom = (SHORT)Play_movie();

    // Movie_sync is not volatile: if it is still 0 here the compiled wait is a branch to itself
    if (pWork->Status == VM_STATUS_OK)
    {
        while (pWork->Movie_sync == 0);
    }

    switch (Eom)
    {
    case EOM_END:
        pWork->Eom = EOM_END;
        SkipState = SKIP_NONE;
        break;
    case EOM_PLAYING:
#ifdef LOCALE_JA_JP
        if (!(pWork->Movie_cancel != MOVIE_CANCEL_NONE && (Pad_set(), KeyPressPad(PAD_START))))
#else
        if (!(((pDisp->Attribute & MOVIE_ATTR_INHERIT) || pWork->Frame >= 61) && pWork->Movie_cancel != MOVIE_CANCEL_NONE && (Pad_set(), KeyPressPad(PAD_START))))
#endif
        {
            break;
        }
        // cancelled with the START button: handled like a stream time-out
    default:
        pWork->Eom = EOM_ABORT;
        SkipState = SKIP_MOVIE;
        pDisp->Attribute = (pDisp->Attribute & ~MOVIE_ATTR_END_WHITE) | MOVIE_ATTR_END_BLACK;
        break;
    }

    if (pWork->Eom != EOM_PLAYING && (pWork->Frame & 1))
    {
        pWork->Frame = 0;
        pWork->Rno++;
        Movie_end();
    }
}

static VOID Movie_end(VOID)
{
    register VM_WORK* pVm_work = &Vm_work;
    register VM_DISP* pVm_disp = &Vm_disp;
    RECT unused_rect = { SCREEN_X, 0, MOVIE_SAVE_W, 512 };  // never read

    (VOID)unused_rect;
    Close_movie();
    if (pVm_disp->Attribute & MOVIE_ATTR_BG_OFF)
    {
        BgSetMode(BG_MODE_ROOM, 0, 0, 0);
    }
    if (pVm_disp->Attribute & MOVIE_ATTR_END_BLACK)
    {
        BgSetMode(BG_MODE_CLEAR, 0, 0, 0);
    }
    if (pVm_disp->Attribute & MOVIE_ATTR_END_WHITE)
    {
        BgSetMode(BG_MODE_CLEAR, 255, 255, 255);
    }
    if (pVm_disp->Attribute & MOVIE_ATTR_OVER_GAME)
    {
        if (pVm_disp->Isrgb24 == MOVIE_RGB16)
        {
            BgSetMode(BG_MODE_ROOM, 0, 0, 0);
            Main.Bg_chg_flg = BG_CHG_REDRAW;
        }
        else
        {
            G.Movie_Isrgb24 = MOVIE_RGB16;
            pVm_work->Movie_w = SCREEN_X;
        }
    }
    else
    {
        G.System_flg |= SYS_MOVIE_UPDATE;
        G.Movie_Isrgb24 = MOVIE_RGB16;
        pVm_work->Movie_w = SCREEN_X;
    }
}

static VOID Movie_exit(VOID)
{
    VM_DISP* pDisp = &Vm_disp;
    RECT Rect = { SCREEN_X, 0, MOVIE_SAVE_W, SCREEN_Y * 2 }; // VRAM restored under the movie (all of it, or the first piece with MOVIE_ATTR_SPLIT_SAVE)
    RECT Rect2 = { 448, SCREEN_Y, MOVIE_SAVE_W2, SCREEN_Y }; // VRAM restored under the movie (second piece, MOVIE_ATTR_SPLIT_SAVE only)
    VM_WORK* pWork = &Vm_work;

    // the Free0 tests are switches so that they compile to compare chains
    if (pDisp->Attribute & MOVIE_ATTR_OVER_GAME)
    {
        if (pDisp->Isrgb24 != MOVIE_RGB16)
        {
            switch (pWork->Free0)
            {
            case 0:
                // restore the VRAM saved by Movie_init
                if (pDisp->Attribute & MOVIE_ATTR_SPLIT_SAVE)
                {
                    G.pFree_work -= MovieSaveSize(MOVIE_SAVE_W2, SCREEN_Y);
                    LoadImage(&Rect2, (ULONG*)(((ULONG)G.pFree_work + 15) & ~15));
                    G.pFree_work -= MovieSaveSize(MOVIE_SAVE_W, SCREEN_Y);
                    // w and h are one word store
                    *(ULONG*)&Rect.w = (SCREEN_Y << 16) | MOVIE_SAVE_W;
                    LoadImage(&Rect, (ULONG*)(((ULONG)G.pFree_work + 15) & ~15));
                    DrawSync(0);
                    BgSetMode(BG_MODE_ROOM, 0, 0, 0);
                    Main.Bg_chg_flg = BG_CHG_NEW_CUT;
                }
                else
                {
                    G.pFree_work -= MovieSaveSize(MOVIE_SAVE_W, SCREEN_Y * 2);
                    LoadImage(&Rect, (ULONG*)(((ULONG)G.pFree_work + 15) & ~15));
                    DrawSync(0);
                    BgSetMode(BG_MODE_ROOM, 0, 0, 0);
                    Main.Bg_chg_flg = BG_CHG_REDRAW;
                }
                break;
            case 1:
                Main.Bg_chg_flg = BG_CHG_NONE;
                G.System_flg &= ~SYS_MOVIE;
                break;
            }
        }
        else
        {
            Main.Bg_chg_flg = BG_CHG_NONE;
            G.System_flg &= ~SYS_MOVIE;
        }
    }
    else
    {
        switch (pWork->Free0)
        {
        case 0:
            break;
        case 1:
            G.System_flg &= ~SYS_MOVIE_UPDATE;
            G.System_flg &= ~SYS_MOVIE;
            break;
        }
    }
    pWork->Free0++;
}

ULONG Open_movie(ULONG Movie_id)
{
    VM_WORK* pWork = &Vm_work;
    VM_DISP* pDisp = &Vm_disp;
    StHEADER* pRead_header; // header of the received stream frame
    ULONG* pBs_buff;        // bitstream data of the received stream frame
    ULONG Time_out;         // VSync count waiting for the first frame
    ULONG Sector;           // start offset from the table's Free field, in MOVIE_FREE_UNIT sectors
    fpos* pFpos;            // file table entry of the movie's STR file
    ULONG Start;            // absolute start sector of playback
    UCHAR Param[4];         // DsCommand set-mode parameter, only byte 0 used
    DslLOC* pLoc;           // alias of Loc
    DslFILTER* pChannel;    // alias of Channel

    pWork->End_frame = Movie_tbl[Movie_id].N_frame;
    pWork->Cbuf_id = 0;
    pWork->Rl_buff[0] = (ULONG*)&pAtv[1] + (MOVIE_RING_SIZE * CD_SECTOR) / 4;
    if (pDisp->Attribute & MOVIE_ATTR_RL_DOUBLE)
    {
        pWork->Rl_buff[1] = (ULONG*)((UCHAR*)pWork->Rl_buff[0] + Movie_tbl[Movie_id].Rl_size);
    }
    else
    {
        pWork->Rl_buff[1] = pWork->Rl_buff[0];
    }
    pWork->pImage_buff = (ULONG*)((UCHAR*)pWork->Rl_buff[1] + Movie_tbl[Movie_id].Rl_size);
    pVm_frm->Old_no = 0;
    pVm_frm->No = 0;

    Movie_xa_stop();
    StSetRing((ULONG*)&pAtv[1], MOVIE_RING_SIZE);
    StSetStream(1, 0, 0xFFFFFFF, NULL, NULL);

    Sector = Movie_tbl[Movie_id].Free;
    pFpos = &floc[Movie_tbl[Movie_id].Filecode];
    // Start is kept in a register and stored to Start_sector once
    Start = DiscLBA0(*pFpos);
    if (Sector)
    {
        Start += Sector * MOVIE_FREE_UNIT;
    }
    pWork->Start_sector = Start;
    pLoc = &Loc;
    DsIntToPos(Start, pLoc);

    pChannel = &Channel;
    Channel.chan = 1;
    pChannel->file = 1;
    Param[0] = DslModeSpeed | DslModeSize1 | DslModeSF;
    DsCommand(DslPause, NULL, NULL, -1);
    DsCommand(DslSetmode, Param, NULL, -1);
    DsCommand(DslSetfilter, (UCHAR*)pChannel, NULL, -1);
    DsRead2(pLoc, DslModeStream | DslModeSpeed | DslModeRT | DslModeSF);

    // wait for the first frame of the stream
    for (Time_out = 0; StGetNext((ULONG**)&pBs_buff, (ULONG**)&pRead_header) != 0;)
    {
        VSync(0);
        if (++Time_out >= 0xB5)
        {
            return 1;
        }
    }

    DecDCTReset(0);
    DecDCToutCallback(Mdec_callback);
    DecDCTvlc((ULONG*)pBs_buff, (ULONG*)pWork->Rl_buff[pWork->Cbuf_id]);

    pDisp->Rect.h = pVm_frm->Pic_h = (pRead_header->height + 8) & 0xFFF0;
    // Pic_h is read once before the RGB24 test
    pDisp->Size = pVm_frm->Pic_h * ((G.Movie_Isrgb24 == MOVIE_RGB24) ? 12 : 8);
    pDisp->Pos_x = (pRead_header->width != SCREEN_X) ? 48 : 0;
    pDisp->Loop = ((UINT)pRead_header->width + 8) >> 4;
    pVm_frm->No = pVm_frm->Old_no = (USHORT)pRead_header->frameCount;
    StFreeRing((ULONG*)pBs_buff);
    return 0;
}

ULONG Play_movie(VOID)
{
    register VM_WORK* pVm_work; // alias of Vm_work
    register VM_DISP* pVm_disp; // alias of Vm_disp
    ULONG* pBs_buff;            // bitstream data of the received stream frame
    StHEADER* pRead_header;     // header of the received stream frame
    register ULONG Ret;         // EOM_END when the frame number reaches End_frame or goes backwards
    register ULONG Time_out;    // VSync count waiting for the next frame

    Time_out = 0;
    pVm_work = &Vm_work;
    pVm_disp = &Vm_disp;

    while (StGetNext((ULONG**)&pBs_buff, (ULONG**)&pRead_header))
    {
        VSync(0);
        Time_out++;

        if (Time_out >= 180)
        {
            pVm_work->Status = VM_STATUS_TIMEOUT;
            return EOM_ABORT;
        }
    }

    pVm_frm->No = pRead_header->frameCount;
    if (pVm_frm->No >= pVm_work->End_frame || pVm_frm->No < pVm_frm->Old_no)
    {
        Ret = EOM_END;
    }
    else
    {
        Ret = EOM_PLAYING;
    }
    pVm_frm->Old_no = pVm_frm->No;

    RuntoImage();

    pVm_work->Cbuf_id ^= 1;
    pVm_disp->Pos_x = (pRead_header->width != SCREEN_X) ? 48 : 0;
    pVm_disp->Loop = (pRead_header->width + 8U) >> 4;

    DecDCTvlc((ULONG*)pBs_buff, (ULONG*)pVm_work->Rl_buff[pVm_work->Cbuf_id]);

    StFreeRing((ULONG*)pBs_buff);

    return Ret;
}

VOID Close_movie(VOID)
{
    Movie_xa_stop();
    DecDCToutCallback(NULL);
    DsDataCallback(NULL);
    DsReadyCallback(NULL);
    DsCommand(DslPause, NULL, NULL, -1);
    StUnSetRing();
    SsSetSerialAttr(SS_SERIAL_A, SS_MIX, SS_SOFF);
}

static VOID RuntoImage(VOID)
{
    VM_WORK* pWork = &Vm_work;
    VM_DISP* pDisp = &Vm_disp;

    pDisp->Cur_pos_x = pDisp->Pos_x;
    if (Main.Db[0].Draw.ofs[1] == 0)
    {
        pDisp->Rect.y = (G.Cbuf_id != 0) ? SCREEN_Y : 0;
    }
    else
    {
        pDisp->Rect.y = (G.Cbuf_id == 0) ? SCREEN_Y : 0;
    }
    pDisp->Count = 0;
    pDisp->Rect.y += pDisp->Pos_y;
    DecDCTin((ULONG*)pWork->Rl_buff[pWork->Cbuf_id], G.Movie_Isrgb24);
    DecDCTout((ULONG*)pWork->pImage_buff, pDisp->Size);
#if defined(LOCALE_JA_JP) || defined(LOCALE_TEX_PAL)
    Caption_print(pVm_frm->No);
#endif
    DecDCTinSync(0);
}

static VOID Mdec_callback(VOID)
{
    VM_DISP* pDisp; // alias of Vm_disp
    VM_WORK* pWork; // alias of Vm_work

    pDisp = &Vm_disp;
    pWork = &Vm_work;
    if (StCdIntrFlag)
    {
        StCdInterrupt();
        StCdIntrFlag = 0;
    }
    pDisp->Rect.x = Vm_disp.Cur_pos_x;
    LoadImage(&pDisp->Rect, (ULONG*)Vm_work.pImage_buff);
    if (++Vm_disp.Count < Vm_disp.Loop)
    {
        Vm_disp.Cur_pos_x += Vm_disp.Width;
        DecDCTout((ULONG*)pWork->pImage_buff, Vm_disp.Size);
    }
    else
    {
        Vm_work.Movie_sync = 1;
    }
}

static VOID Movie_xa_start(VOID)
{
    LONG Ctr; // volume step

    for (Ctr = 0; Ctr <= (LONG)Vm_work.Movie_volume; Ctr++)
    {
        Set_movie_volume2(Ctr);
    }
}

static VOID Movie_xa_stop(VOID)
{
    LONG Ctr; // volume step

    for (Ctr = Vm_work.Movie_volume; Ctr >= 2; Ctr -= 2)
    {
        Set_movie_volume2(Ctr);
    }
    Set_movie_volume2(0);
}

static VOID Set_movie_volume2(ULONG Volume)
{
    // tests the whole byte, not SOUND_MODE_MONO: other bits of G.Sound_mode also select mono
    if (G.Sound_mode == 0)
    {
        pAtv->val0 = pAtv->val2 = (UCHAR)Volume;
        pAtv->val1 = pAtv->val3 = 0;
    }
    else
    {
        // mono: mix both channels at half volume
        pAtv->val0 = pAtv->val1 = pAtv->val2 = pAtv->val3 = (UCHAR)(Volume >> 1);
    }
    DsMix(pAtv);
}

static LONG CdReset2(LONG Mode)
{
    UCHAR Param;    // set-mode parameter byte
    UCHAR Status;   // CD status byte of the last command result
    ULONG Time_out; // retries of the shell-open and spindle waits

    Time_out = 0;
    if (Mode == 0)
    {
        Param = DslModeSpeed | DslModeSize0;
    }
    else
    {
        Param = DslModeSpeed | DslModeSize1 | DslModeSF;
    }
    // the SetMode command and status read run on entry and after every continue
    for (DsControlB(DslSetmode, &Param, pMovie_result), Status = *pMovie_result;
         (Status & (DslStatShellOpen | DslStatSeekError | DslStatError)) != 0;
         DsControlB(DslSetmode, &Param, pMovie_result), Status = *pMovie_result)
    {
        while (Status & DslStatShellOpen)
        {
            VSync(5);
            DsControlB(DslNop, NULL, pMovie_result);
            Time_out++;
            Status = *pMovie_result;
            if (Time_out >= 0x25)
            {
                return 0;
            }
        }
        Time_out = 0;
        if (Status & DslStatStandby)  // motor on: retry
        {
            continue;
        }

        do
        {
            // wait for spindle
            VSync(5);
            DsControlB(DslNop, NULL, pMovie_result);
            Time_out++;
            Status = *pMovie_result;
            if (Time_out >= 0x25)
            {
                return 0;
            }
        } while ((Status & DslStatStandby) == 0);
    }

    VSync(3);
    DsIntToPos(DiscLBA0(floc[0]), &Loc);
    do
    {
        while (DsSync(1, NULL) != DslComplete);
    } while (DsControlB(DslSeekL, (UCHAR*)&Loc, NULL) == 0 || DsControlB(DslPause, NULL, NULL) == 0);
    return 1;
}

#if defined(LOCALE_JA_JP) || defined(LOCALE_TEX_PAL)
static VOID Caption_set(USHORT Caption_tbl_no)
{
    CAPTION* pCap;  // alias of pCaption
    UCHAR* pBuff;   // caption memory, past the movie work buffers
    CAPTION* pHead; // second alias of pCaption, for the buffer setup

    if (Caption_tbl_no == CAPTION_NONE)
    {
        pCaption->End_of_jimaku = 1;
        return;
    }

    pCap = pCaption;
    pCap->End_of_jimaku = 0;
    pBuff = (UCHAR*)MOVIE_FRAME_BUF0;
    if (Movie_tbl[G.Movie_id].Work_top != MOVIE_WORK_FRAME0)
    {
        pBuff = (UCHAR*)G.pFree_work;
    }
    pBuff += CAPTION_WORK_OFS;
    pBuff += Movie_tbl[G.Movie_id].Rl_size;
    if (Vm_disp.Attribute & MOVIE_ATTR_RL_DOUBLE)
    {
        pBuff += Movie_tbl[G.Movie_id].Rl_size;
    }
    pHead = pCap;
#ifdef LOCALE_TEX_PAL
    // the image has its own buffer; the computed address only takes a compressed file
    pHead->pSuper_buff = CAPTION_IMAGE_BUF;
#else
    pHead->pSuper_buff = pBuff;
#endif

    if (Caption_tbl_no & CAPTION_RAW)
    {
        // the file is the image
#ifdef LOCALE_TEX_PAL
        pHead->pBuff = CAPTION_IMAGE_BUF;
#else
        pHead->pBuff = pBuff;
#endif
        pHead->Decomp_size = 0;
        pHead->Decomp_end = CAPTION_ST_DRAW;
    }
    else
    {
        do {} while (0); // empty statement, affects code generation
#ifdef LOCALE_TEX_PAL
        pHead->pBuff = pBuff;
#else
        pHead->pBuff = pBuff + CAPTION_IMAGE_SIZE * 3;
#endif
        pHead->Decomp_end = CAPTION_ST_DECOMP;
        pHead->Decomp_size = 0;
    }

    pCaption->pTbl_ptr = Caption_list[Caption_tbl_no & CAPTION_INDEX].pTbl_ptr;
    Cd_read(Caption_list[Caption_tbl_no & CAPTION_INDEX].Filecode, (ULONG*)pCaption->pBuff, CD_READ_VSYNC, (UCHAR*)"CAPTION");
}

static VOID Caption_print(ULONG Frame_no)
{
    CAPTION_TBL* pTbl = pCaption->pTbl_ptr; // current caption
    RECT Rect;                              // VRAM area of the caption
    ULONG y;                                // top of the display buffer being drawn

    if (pCaption->End_of_jimaku)
    {
        return;
    }
#ifdef REGION_PAL
    // PAL movies run at 15 frames/s, the caption tables count 30 frames/s
    Frame_no <<= 1;
#endif
    if (Frame_no < pTbl->Start_frame)
    {
        return;
    }

    if (Frame_no < pTbl->Start_frame + pTbl->Disp_count)
    {
        switch (pCaption->Decomp_end)
        {
        case CAPTION_ST_DECOMP:
            Decomp_caption(pCaption->pBuff, CAPTION_STEP);
            break;

        case CAPTION_ST_DRAW:
        case CAPTION_ST_DRAW2:
            // draw into each of the two display buffers; x and y are one word store, w and h another
            if (Main.Db[0].Draw.ofs[1] == 0)
            {
                y = (G.Cbuf_id != 0) ? SCREEN_Y : 0;
            }
            else
            {
                y = (G.Cbuf_id == 0) ? SCREEN_Y : 0;
            }
            *(ULONG*)&Rect = ((y + pTbl->Pos_y) << 16) + pTbl->Pos_x;
            if (Movie_tbl[G.Movie_id].Caption_id & CAPTION_RAW)
            {
                *(ULONG*)&Rect.w = CAPTION_WH_RAW;
            }
            else
            {
                *(ULONG*)&Rect.w = CAPTION_WH;
            }
            LoadImage(&Rect, (ULONG*)pCaption->pSuper_buff);
            pCaption->Decomp_end++;
            break;
        }
    }
    else
    {
        switch (CaptionEraseNo(pCaption->Decomp_end))
        {
        case CaptionEraseNo(CAPTION_ST_ERASE):
        case CaptionEraseNo(CAPTION_ST_ERASE2):
            // erase from each of the two display buffers
            if (Main.Db[0].Draw.ofs[1] == 0)
            {
                y = (G.Cbuf_id != 0) ? SCREEN_Y : 0;
            }
            else
            {
                y = (G.Cbuf_id == 0) ? SCREEN_Y : 0;
            }
            *(ULONG*)&Rect = ((y + pTbl->Pos_y) << 16) + pTbl->Pos_x;
            if (Movie_tbl[G.Movie_id].Caption_id & CAPTION_RAW)
            {
                *(ULONG*)&Rect.w = CAPTION_WH_RAW;
            }
            else
            {
                *(ULONG*)&Rect.w = CAPTION_WH;
            }
            ClearImage(&Rect, 0, 0, 0);
            pCaption->Decomp_end++;
            break;

        case CaptionEraseNo(CAPTION_ST_NEXT):
            // advance to the next caption
            pCaption->Decomp_end = CAPTION_ST_DECOMP;
            pCaption->pTbl_ptr++;
            if (pCaption->pTbl_ptr->Start_frame == CAPTION_TBL_END)
            {
                pCaption->End_of_jimaku = 1;
            }
            break;
        }
    }
}

static VOID Decomp_caption(UCHAR* pAdr, ULONG Size)
{
    UCHAR* pDst;  // next output pixel, 3 bytes each
    USHORT Count; // pixels written by this call
    UCHAR Run;    // zero pixels left to write

    Count = 0;
    pDst = pCaption->pSuper_buff + pCaption->Decomp_size * 3;
    if (pCaption->Decomp_size + Size > CAPTION_IMAGE_SIZE)
    {
        Size = CAPTION_IMAGE_SIZE - pCaption->Decomp_size;
    }

    for (; Count < Size; pAdr++)
    {
        Count++;
        pDst[0] = pDst[1] = pDst[2] = *pAdr;
        pDst += 3;
        // two zero bytes are followed by the count of further zero pixels
        if (*pAdr == 0 && pAdr[1] == 0)
        {
            pDst[0] = pDst[1] = pDst[2] = 0;
            pDst += 3;
            pAdr += 2;
            Count++;
            Run = *pAdr;
            Count += Run;
            for (; Run != 0; Run--)
            {
                pDst[0] = pDst[1] = pDst[2] = 0;
                pDst += 3;
            }
        }
    }

    pCaption->Decomp_size += Count;
    if (pCaption->Decomp_size >= CAPTION_IMAGE_SIZE)
    {
        pCaption->Decomp_size = 0;
        pCaption->Decomp_end = CAPTION_ST_DRAW;
    }
    pCaption->pBuff = pAdr;
}
#endif
