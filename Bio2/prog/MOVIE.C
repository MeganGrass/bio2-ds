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

#include "DEF\TYPES.H"
#include "DEF\REGION_PAL.H"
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
#include "DEF\FILECODE.H"
#include "DEF\FLAG.H"
#include "DEF\MEM_MAP.H"
#include "DEF\PAD_DEF.H"

extern volatile INT StCdIntrFlag;  // CD streaming interrupt pending flag, defined by the LIBCD library

#if defined(LOCALE_JA_JP)
#include "DEF\ja-jp\CAPTION_TBL.H"
#elif defined(LOCALE_IT_IT)
#include "DEF\it-it\CAPTION_TBL.H"
#elif defined(LOCALE_DE_DE)
#include "DEF\de-de\CAPTION_TBL.H"
#elif defined(LOCALE_FR_FR)
#include "DEF\fr-fr\CAPTION_TBL.H"
#elif defined(LOCALE_ES_ES)
#include "DEF\es-es\CAPTION_TBL.H"
#endif
#include "DEF\MOVIE_TBL.H"

// movie work data: no initialisers, so all of it is placed in bss
DslFILTER Channel;      // XA channel/pad filter setting
VM_DISP Vm_disp;        // active movie display state
VM_FRAME* pVm_frm;      // current frame header, in the reused frame-buffer memory
VM_WORK Vm_work;        // active movie playback work area
DslLOC Loc;             // disc location used by DsIntToPos/DsRead2
UCHAR* pMovie_result;   // command result byte, points into Ret_Value
UCHAR Ret_Value[8];     // command result staging buffer
DslATV* pAtv;           // CD audio mix levels passed to DsMix
DslFILE* pFile;         // set by Init_movie_work, never read
#if defined(LOCALE_JA_JP) || defined(LOCALE_TEX_PAL)
CAPTION* pCaption;      // subtitle state, in the movie work memory after pVm_frm
#endif

VOID Init_movie_work(ULONG Id)
{
    ULONG* pBuff; // base of the memory used for the movie work buffers (chosen by Work_top)
    ULONG width; // VRAM width of one 16-pixel strip in 16-bit units: 16 for 16-bit, 24 for RGB24
    MOVIE_TBL* pMovie_tbl; // table row for movie Id
    VM_WORK* pWork = &Vm_work; // local alias for global Vm_work playback state
    VM_DISP* pDisp = &Vm_disp; // local alias for global Vm_disp display state

    pMovie_tbl = &Movie_tbl[Id];

    // Work_top picks the memory for the work buffers: 0 = MOVIE_FRAME_BUF0, 1 = MOVIE_FRAME_BUF1,
    // 2 = the free work area. Any other value leaves pBuff unset.
    switch (pMovie_tbl->Work_top)
    {
    case 0:
        pBuff = MOVIE_FRAME_BUF0;
        break;

    case 1:
        pBuff = MOVIE_FRAME_BUF1;
        break;

    case 2:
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
    pWork->Rno = 0;
    pWork->Movie_sync = 0;
    width = 16;
    if (G.Movie_Isrgb24 == 1)
    {
        width = 24;
    }
    pDisp->Width = width;
    pDisp->Rect.w = width;
    pDisp->Pos_x = pMovie_tbl->Pos;
    pDisp->Pos_y = pMovie_tbl->Pos >> 16;
    pDisp->Attribute = pMovie_tbl->Attribute;
    pDisp->Isrgb24 = pMovie_tbl->Isrgb24;

    if (pDisp->Attribute & 2)
    {
        if (pWork->Eom == 2)
        {
            // the previous movie was skipped or timed out (Eom 2): mark this one ended
            pWork->Eom = 1;
            Main.Padoff_stop_flg[1][1] = 2;
            pDisp->Attribute = (pDisp->Attribute & ~0x80) | 0x40;
        }
        else
        {
            pWork->Eom = 0;
            Main.Padoff_stop_flg[1][1] = 0;
        }
    }
    else
    {
        pWork->Eom = 0;
    }

#ifdef LOCALE_JA_JP
    pWork->Movie_volume = pMovie_tbl->Volume;
#else
    // movie volume is the table volume scaled by the BGM volume setting (percent). The USHORT and UCHAR
    // operands promote to int, so the division by 100 is signed; the product is at most 65535 * 255, so
    // it is never negative and the quotient equals the unsigned one.
    pWork->Movie_volume = pMovie_tbl->Volume * Volume_Bgm / 100;
#endif
    pWork->Frame = 0;
    pWork->Free0 = 0;
    pWork->Movie_cancel = pMovie_tbl->Cancel;
    G.System_flg = (G.System_flg | SYS_MOVIE) & ~SYS_XA_MOVIE;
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
        if (G.System_flg & SYS_XA_MOVIE)
        {
            Main.Db[G.Cbuf_id ^ 1].Disp.isrgb24 = (UCHAR)G.Movie_Isrgb24;
            Main.Db[G.Cbuf_id ^ 1].Disp.disp.w = Vm_work.Movie_w;
        }
        if (Vm_work.Frame != 0)
        {
            G.Cbuf_id ^= 1;
        }
    } while (Vm_work.Rno < 2);
}

static VOID Movie_init(VOID)
{
    VM_DISP* pDisp = &Vm_disp; // local alias for global Vm_disp display state
    VM_WORK* pWork = &Vm_work; // local alias for global Vm_work playback state
    RECT Rect = { 0x140, 0x000, 0x0A0, 0x1E0 }; // VRAM area saved under the movie (all of it, or the first piece with flag 4)
    RECT Rect2 = { 0x1C0, 0x0F0, 0x020, 0x0F0 }; // VRAM area saved under the movie (second piece, flag 4 only)

    // Attribute flag 8 draws the movie over the game screen. For an RGB24 movie the VRAM under it is
    // saved first, in two pieces with flag 4, so Movie_exit can restore it.
    if (pDisp->Attribute & 8)
    {
        Set_movie_volume2(pWork->Movie_volume);
        SsSetSerialAttr(SS_SERIAL_A, SS_MIX, SS_SON);
#if defined(LOCALE_JA_JP) || defined(LOCALE_TEX_PAL)
        Caption_set(Movie_tbl[G.Movie_id].Caption_id);
#endif
        if (pDisp->Isrgb24 == 1)
        {
            if (pDisp->Attribute & 4)
            {
                // w = 0xA0 and h = 0xF0 in one word store
                *(ULONG*)&Rect.w = 0xF000A0;
                StoreImage(&Rect, (ULONG*)(((ULONG)G.pFree_work + 15) & ~15));
                G.pFree_work += 0x12C10;
                StoreImage(&Rect2, (ULONG*)(((ULONG)G.pFree_work + 15) & ~15));
                G.pFree_work += 0x3C10;
            }
            else
            {
                StoreImage(&Rect, (ULONG*)(((ULONG)G.pFree_work + 15) & ~15));
                G.pFree_work += 0x25810;
            }
            DrawSync(0);
        }
        if (Open_movie(G.Movie_id))
        {
            Movie_end();
            pWork->Status = 1;
            pWork->Rno += 2;
        }
        else
        {
            pWork->Status = 0;
            pWork->Frame = 0;
            pWork->Rno++;
        }
    }
    else if (pWork->Eom)
    {
        Movie_end();
        pWork->Rno += 2;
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
            pWork->Status = 1;
            pWork->Rno += 2;
        }
        else
        {
            pWork->Status = 0;
            if (pDisp->Attribute & 1)
            {
                Fade_off(0);
                Bg_set_mode(BG_MODE_NONE, RGB(0, 0, 0));
            }
            pWork->Frame = 0;
            pWork->Rno++;
        }
    }
}

static VOID Movie_main(VOID)
{
    VM_WORK* pWork = &Vm_work; // local alias for global Vm_work playback state
    VM_DISP* pDisp = &Vm_disp; // local alias for global Vm_disp display state
    SHORT Eom; // Play_movie result: 0 playing, 1 end of movie, 2 stream time-out
    RECT Rect; // VRAM area cleared before the next frame is decoded into it

    DrawSync(0);
    VSync(2);
    PutDrawEnv(&Main.Db[G.Cbuf_id].Draw);
    PutDispEnv(&Main.Db[G.Cbuf_id].Disp);

    if (pWork->Frame < 2)
    {
        // clear the half of VRAM the next frame will be decoded into
        // x and y are one word store and w and h another
        if (Main.Db[0].Draw.ofs[1] == 0)
        {
            *(ULONG*)&Rect = (G.Cbuf_id != 0) ? 0x00F00000 : 0;
        }
        else
        {
            *(ULONG*)&Rect = (G.Cbuf_id == 0) ? 0x00F00000 : 0;
        }
        if (pDisp->Isrgb24 == 1)
        {
            *(ULONG*)&Rect.w = 0x00F001E0;
        }
        else
        {
            *(ULONG*)&Rect.w = 0x00F00140;
        }
        ClearImage(&Rect, 0, 0, 0);

        if (pWork->Frame == 0)
        {
            G.System_flg |= SYS_XA_MOVIE;
            if (G.Movie_id != 0x11)
            {
                Movie_xa_start();
            }
        }
    }

    pWork->Frame++;
    Eom = (SHORT)Play_movie();

    // Movie_sync is not volatile: if Status is 0 and Movie_sync is still 0 here, the
    // compiled wait is a branch to itself that never re-reads the flag
    if (pWork->Status == 0)
    {
        while (pWork->Movie_sync == 0);
    }

    switch (Eom)
    {
    case 1:
        pWork->Eom = 1;
        Main.Padoff_stop_flg[1][1] = 0;
        break;
    case 0:
#ifdef LOCALE_JA_JP
        if (!(pWork->Movie_cancel && (Pad_set(), G.Padd & PAD_START)))
#else
        if (!(((pDisp->Attribute & 2) || pWork->Frame >= 61) && pWork->Movie_cancel && (Pad_set(), G.Padd & PAD_START)))
#endif
        {
            break;
        }
        // cancelled with the START button: handled like a stream time-out
    default:
        pWork->Eom = 2;
        Main.Padoff_stop_flg[1][1] = 2;
        pDisp->Attribute = (pDisp->Attribute & ~0x80) | 0x40;
        break;
    }

    if (pWork->Eom && (pWork->Frame & 1))
    {
        pWork->Frame = 0;
        pWork->Rno++;
        Movie_end();
    }
}

static VOID Movie_end(VOID)
{
    register VM_WORK* pVm_work = &Vm_work; // local alias for global Vm_work playback state
    register VM_DISP* pVm_disp = &Vm_disp; // local alias for global Vm_disp display state
    RECT unused_rect = { 0x140, 0, 0xA0, 0x200 };  // copied in, never read back

    (VOID)unused_rect;
    Close_movie();
    if (pVm_disp->Attribute & 1)
    {
        Bg_set_mode(BG_MODE_ROOM, RGB(0, 0, 0));
    }
    if (pVm_disp->Attribute & 0x40)
    {
        Bg_set_mode(BG_MODE_CLEAR, RGB(0, 0, 0));
    }
    if (pVm_disp->Attribute & 0x80)
    {
        Bg_set_mode(BG_MODE_CLEAR, RGB(255, 255, 255));
    }
    if (pVm_disp->Attribute & 8)
    {
        if (!pVm_disp->Isrgb24)
        {
            Bg_set_mode(BG_MODE_ROOM, RGB(0, 0, 0));
            Main.Bg_chg_flg = 2;
        }
        else
        {
            G.Movie_Isrgb24 = 0;
            pVm_work->Movie_w = 0x140;
        }
    }
    else
    {
        G.System_flg |= SYS_XA_MOVIE;
        G.Movie_Isrgb24 = 0;
        pVm_work->Movie_w = 0x140;
    }
}

static VOID Movie_exit(VOID)
{
    VM_DISP* pDisp = &Vm_disp; // local alias for global Vm_disp display state
    RECT Rect = { 0x140, 0x000, 0x0A0, 0x1E0 }; // VRAM area restored under the movie (all of it, or the first piece with flag 4)
    RECT Rect2 = { 0x1C0, 0x0F0, 0x020, 0x0F0 }; // VRAM area restored under the movie (second piece, flag 4 only)
    VM_WORK* pWork = &Vm_work; // local alias for global Vm_work playback state

    // the Free0 tests are written as switches so that they compile to compare chains
    if (pDisp->Attribute & 8)
    {
        if (pDisp->Isrgb24)
        {
            switch (pWork->Free0)
            {
            case 0:
                // restore the VRAM saved by Movie_init
                if (pDisp->Attribute & 4)
                {
                    G.pFree_work -= 0x3C10;
                    LoadImage(&Rect2, (ULONG*)(((ULONG)G.pFree_work + 15) & ~15));
                    G.pFree_work -= 0x12C10;
                    // w and h are one word store
                    *(ULONG*)&Rect.w = 0x00F000A0;
                    LoadImage(&Rect, (ULONG*)(((ULONG)G.pFree_work + 15) & ~15));
                    DrawSync(0);
                    Bg_set_mode(BG_MODE_ROOM, RGB(0, 0, 0));
                    Main.Bg_chg_flg = 1;
                }
                else
                {
                    G.pFree_work -= 0x25810;
                    LoadImage(&Rect, (ULONG*)(((ULONG)G.pFree_work + 15) & ~15));
                    DrawSync(0);
                    Bg_set_mode(BG_MODE_ROOM, RGB(0, 0, 0));
                    Main.Bg_chg_flg = 2;
                }
                break;
            case 1:
                Main.Bg_chg_flg = 0;
                G.System_flg &= ~SYS_MOVIE;
                break;
            }
        }
        else
        {
            Main.Bg_chg_flg = 0;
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
            G.System_flg &= ~SYS_XA_MOVIE;
            G.System_flg &= ~SYS_MOVIE;
            break;
        }
    }
    pWork->Free0++;
}

ULONG Open_movie(ULONG Movie_id)
{
    VM_WORK* pWork = &Vm_work; // local alias for global Vm_work playback state
    VM_DISP* pDisp = &Vm_disp; // local alias for global Vm_disp display state
    StHEADER* pRead_header; // header of the stream frame just received
    ULONG* pBs_buff; // bitstream data of the stream frame just received
    ULONG Time_out; // VSync count waiting for the first frame
    ULONG Sector; // start offset in 5-sector units from the table's Free field
    fpos* pFpos; // file table entry of the movie's STR file
    ULONG Start; // absolute start sector of playback
    UCHAR Param[4]; // DsCommand set-mode parameter (only byte 0 used)
    DslLOC* pLoc; // local alias for global Loc (CD position)
    DslFILTER* pChannel; // local alias for global Channel (XA filter)

    pWork->End_frame = Movie_tbl[Movie_id].N_frame;
    pWork->Cbuf_id = 0;
    pWork->Rl_buff[0] = (ULONG*)&pAtv[1] + (MOVIE_RING_SIZE * 0x800) / 4;
    if (pDisp->Attribute & 0x100)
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
    // the sector position is kept in a register and stored to Start_sector once
    Start = CD_LBA(*pFpos);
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
    Param[0] = 0xA8;  // double speed | 2340-byte sectors | filter
    DsCommand(DslPause, NULL, NULL, -1);
    DsCommand(DslSetmode, Param, NULL, -1);
    DsCommand(DslSetfilter, (UCHAR*)pChannel, NULL, -1);
    DsRead2(pLoc, 0x1C8);  // stream | speed | RT | SF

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
    pDisp->Size = pVm_frm->Pic_h * ((G.Movie_Isrgb24 == 1) ? 12 : 8);
    pDisp->Pos_x = (pRead_header->width != 320) ? 0x30 : 0;
    pDisp->Loop = ((UINT)pRead_header->width + 8) >> 4;
    pVm_frm->No = pVm_frm->Old_no = (USHORT)pRead_header->frameCount;
    StFreeRing((ULONG*)pBs_buff);
    return 0;
}

ULONG Play_movie(VOID)
{
    register VM_WORK* pVm_work; // local alias for global Vm_work playback state
    register VM_DISP* pVm_disp; // local alias for global Vm_disp display state
    ULONG* pBs_buff; // bitstream data of the stream frame just received
    StHEADER* pRead_header; // header of the stream frame just received
    register ULONG Ret; // 1 when the frame number reaches End_frame or goes backwards, else 0
    register ULONG Time_out; // VSync count waiting for the next frame

    Time_out = 0;
    pVm_work = &Vm_work;
    pVm_disp = &Vm_disp;

    while (StGetNext((ULONG**)&pBs_buff, (ULONG**)&pRead_header))
    {
        VSync(0);
        Time_out++;

        if (Time_out >= 180)
        {
            pVm_work->Status = 1;
            return 2;
        }
    }

    pVm_frm->No = pRead_header->frameCount;
    if (pVm_frm->No >= pVm_work->End_frame || pVm_frm->No < pVm_frm->Old_no)
    {
        Ret = 1;
    }
    else
    {
        Ret = 0;
    }
    pVm_frm->Old_no = pVm_frm->No;

    RuntoImage();

    pVm_work->Cbuf_id ^= 1;
    pVm_disp->Pos_x = (pRead_header->width != 320) ? 0x30 : 0;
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
    VM_WORK* pWork = &Vm_work; // local alias for global Vm_work playback state
    VM_DISP* pDisp = &Vm_disp; // local alias for global Vm_disp display state

    pDisp->Cur_pos_x = pDisp->Pos_x;
    if (Main.Db[0].Draw.ofs[1] == 0)
    {
        pDisp->Rect.y = (G.Cbuf_id != 0) ? 0xF0 : 0;
    }
    else
    {
        pDisp->Rect.y = (G.Cbuf_id == 0) ? 0xF0 : 0;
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
    VM_DISP* pDisp; // local alias for global Vm_disp display state
    VM_WORK* pWork; // local alias for global Vm_work playback state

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
    LONG Ctr;    // current volume step

    for (Ctr = 0; Ctr <= (LONG)Vm_work.Movie_volume; Ctr++)
    {
        Set_movie_volume2(Ctr);
    }
}

static VOID Movie_xa_stop(VOID)
{
    LONG Ctr;    // current volume step

    for (Ctr = Vm_work.Movie_volume; Ctr >= 2; Ctr -= 2)
    {
        Set_movie_volume2(Ctr);
    }
    Set_movie_volume2(0);
}

static VOID Set_movie_volume2(ULONG Volume)
{
    // tests the whole byte, not SOUND_MODE_MONO: the cheat, aim and vibration-off bits also select mono
    if (G.Sound_mode == 0)
    {
        // stereo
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
    UCHAR Param; // set-mode parameter byte
    UCHAR Status; // CD status byte from the last command result
    ULONG Time_out; // retry count for shell-open / spindle waits

    Time_out = 0;
    if (Mode == 0)
    {
        Param = 0x90;  // double speed | size0
    }
    else
    {
        Param = 0xA8;  // double speed | 2340-byte sectors | filter
    }
    // the SetMode command and the status read are one block, reached on entry and from every continue
    for (DsControlB(DslSetmode, &Param, pMovie_result), Status = *pMovie_result;
         (Status & 0x15) != 0;
         DsControlB(DslSetmode, &Param, pMovie_result), Status = *pMovie_result)
    {
        while (Status & 0x10)  // shell open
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
        if (Status & 2)  // motor on: retry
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
        } while ((Status & 2) == 0);
    }

    VSync(3);
    DsIntToPos(CD_LBA(floc[0]), &Loc);
    do
    {
        while (DsSync(1, NULL) != DslComplete);
    } while (DsControlB(DslSeekL, (UCHAR*)&Loc, NULL) == 0 || DsControlB(DslPause, NULL, NULL) == 0);
    return 1;
}

#if defined(LOCALE_JA_JP) || defined(LOCALE_TEX_PAL)
static VOID Caption_set(USHORT Caption_tbl_no)
{
    CAPTION* pCap;  // local alias for global pCaption
    UCHAR* pBuff;   // caption work memory, past the movie work buffers
    CAPTION* pHead; // second alias, for the buffer setup

    if (Caption_tbl_no == CAPTION_NONE)
    {
        pCaption->End_of_jimaku = 1;
        return;
    }

    pCap = pCaption;
    pCap->End_of_jimaku = 0;
    pBuff = (UCHAR*)MOVIE_FRAME_BUF0;
    if (Movie_tbl[G.Movie_id].Work_top != 0)
    {
        pBuff = (UCHAR*)G.pFree_work;
    }
    pBuff += CAPTION_WORK_OFS;
    pBuff += Movie_tbl[G.Movie_id].Rl_size;
    if (Vm_disp.Attribute & 0x100)
    {
        pBuff += Movie_tbl[G.Movie_id].Rl_size;
    }
    pHead = pCap;
#ifdef LOCALE_TEX_PAL
    // the image has its own buffer; the computed address only receives a compressed file
    pHead->pSuper_buff = CAPTION_IMAGE_BUF;
#else
    pHead->pSuper_buff = pBuff;
#endif

    if (Caption_tbl_no & CAPTION_RAW)
    {
        // the file is the image itself
#ifdef LOCALE_TEX_PAL
        pHead->pBuff = CAPTION_IMAGE_BUF;
#else
        pHead->pBuff = pBuff;
#endif
        pHead->Decomp_size = 0;
        pHead->Decomp_end = 1;
    }
    else
    {
        do {} while (0); // empty statement; it affects the generated code, keep it
#ifdef LOCALE_TEX_PAL
        pHead->pBuff = pBuff;
#else
        pHead->pBuff = pBuff + CAPTION_IMAGE_SIZE * 3;
#endif
        pHead->Decomp_end = 0;
        pHead->Decomp_size = 0;
    }

    pCaption->pTbl_ptr = Caption_list[Caption_tbl_no & CAPTION_INDEX].pTbl_ptr;
    Cd_read(Caption_list[Caption_tbl_no & CAPTION_INDEX].Filecode, (ULONG*)pCaption->pBuff, 0, (UCHAR*)"CAPTION");
}

static VOID Caption_print(ULONG Frame_no)
{
    CAPTION_TBL* pTbl = pCaption->pTbl_ptr; // current caption
    RECT Rect;                             // VRAM area of the caption
    ULONG y;                               // top of the display buffer being drawn

    if (pCaption->End_of_jimaku)
    {
        return;
    }
#ifdef REGION_PAL
    // the PAL movies have 15 frames/s, the caption tables are in 30 frames/s frames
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
        case 0:
            Decomp_caption(pCaption->pBuff, CAPTION_STEP);
            break;

        case 1:
        case 2:
            // draw into each of the two display buffers
            // x and y are one word store and w and h another
            if (Main.Db[0].Draw.ofs[1] == 0)
            {
                y = (G.Cbuf_id != 0) ? 0xF0 : 0;
            }
            else
            {
                y = (G.Cbuf_id == 0) ? 0xF0 : 0;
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
        switch (pCaption->Decomp_end - 3)
        {
        case 0:
        case 1:
            // erase from each of the two display buffers
            if (Main.Db[0].Draw.ofs[1] == 0)
            {
                y = (G.Cbuf_id != 0) ? 0xF0 : 0;
            }
            else
            {
                y = (G.Cbuf_id == 0) ? 0xF0 : 0;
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

        case 2:
            // advance to the next caption
            pCaption->Decomp_end = 0;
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
    UCHAR Run;    // zero pixels still to write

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
        // two zero bytes are followed by the number of further zero pixels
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
        pCaption->Decomp_end = 1;
    }
    pCaption->pBuff = pAdr;
}
#endif
