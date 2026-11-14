/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\RESULT.C
 */

#include "DEF\TYPES.H"
#include "MAIN.H"
#include "CONFIG.H"
#include "SLD.H"
#include <ASM.H>
#include <LIBGPU.H>
#include <LIBGS.H>
#include <LIBGTE.H>
#include <LIBSND.H>
#include <MALLOC.H>
#include "RESULT.H"
#include "CD.H"
#include "DIESPR.H"
#include "MAIN.H"
#include "MONITOR.H"
#include "SND.H"
#include "ST_SUB00.H"
#include "SUB.H"
#include "DIEDEMO.H"
#include "DOOR.H"
#include "DEF\FILECODE.H"
#include "DEF\FLAG.H"
#include "DEF\CONTROLLER.H"

// Result overlay work table (declared extern in RESULT.H)

// Result_str_buf
UCHAR Result_str_buf[164] =
{
    0x1A, 0x1A, 0x27, 0x1A, 0x1A, 0x27, 0x1A, 0x1A, 0xFF, 0x1A, 0x1A, 0x27, 0x1A, 0x1A, 0x27, 0x1A,
    0x1A, 0xFF, 0x1A, 0x1A, 0x27, 0x1A, 0x1A, 0x27, 0x1A, 0x1A, 0xFF, 0x1A, 0x1A, 0x27, 0x1A, 0x1A,
    0x27, 0x1A, 0x1A, 0xFF, 0x1A, 0x1A, 0x27, 0x1A, 0x1A, 0x27, 0x1A, 0x1A, 0xFF, 0x1A, 0x1A, 0x27,
    0x1A, 0x1A, 0x27, 0x1A, 0x1A, 0xFF, 0x1A, 0x1A, 0x27, 0x1A, 0x1A, 0x27, 0x1A, 0x1A, 0xFF, 0x1A,
    0x1A, 0x27, 0x1A, 0x1A, 0x27, 0x1A, 0x1A, 0xFF, 0x1A, 0x1A, 0x27, 0x1A, 0x1A, 0x27, 0x1A, 0x1A,
    0xFF, 0x1A, 0x1A, 0x27, 0x1A, 0x1A, 0x27, 0x1A, 0x1A, 0xFF, 0x1A, 0x1A, 0x27, 0x1A, 0x1A, 0x27,
    0x1A, 0x1A, 0xFF, 0x1A, 0x1A, 0x27, 0x1A, 0x1A, 0x27, 0x1A, 0x1A, 0xFF, 0x0B, 0x04, 0x0E, 0x0D,
    0xFF, 0x02, 0x0B, 0x00, 0x08, 0x11, 0x04, 0xFF, 0x00, 0x03, 0x00, 0xFF, 0x02, 0x07, 0x11, 0x08,
    0x12, 0xFF, 0x0D, 0x0E, 0x29, 0x03, 0x00, 0x13, 0x00, 0xFF, 0x0B, 0x15, 0x1B, 0xFF, 0x0B, 0x15,
    0x1C, 0xFF, 0x0B, 0x15, 0x1D, 0xFF, 0x2E, 0xFF, 0x2F, 0xFF, 0x30, 0xFF, 0x31, 0xFF, 0x3D, 0xFF,
    0x3E, 0xFF, 0x41, 0xFF,
};

// Result_str_ofs
USHORT Result_str_ofs[28] =
{
    0x0000, 0x0009, 0x0012, 0x001B, 0x0024, 0x002D, 0x0036, 0x003F,
    0x0048, 0x0051, 0x005A, 0x0063, 0x006C, 0x0071, 0x0078, 0x007C,
    0x0082, 0x008A, 0x008E, 0x0092, 0x0096, 0x0098, 0x009A, 0x009C,
    0x009E, 0x00A0, 0x00A2, 0x0000,
};

// Result_row_y
USHORT Result_row_y[3] = { 0x0060, 0x003C, 0x0030 };

// Result_row_y2
USHORT Result_row_y2[3] = { 0x0000, 0x0092, 0x006A };

// Result_time_ofs
USHORT Result_time_ofs[12] =
{
    0x0012, 0x0024, 0x0030, 0x003A,
    0x000F, 0x001E, 0x0028, 0x0030,
    0x000C, 0x0018, 0x0020, 0x0026,
};

// Result_glyph
UCHAR Result_glyph[66][4] =
{
    { 0x00, 0x00, 0x0D, 0x0E }, // 0 //
    { 0x0F, 0x00, 0x0D, 0x0E }, // 1 //
    { 0x1D, 0x00, 0x0D, 0x0E }, // 2 //
    { 0x2B, 0x00, 0x0D, 0x0E }, // 3 //
    { 0x3A, 0x00, 0x0B, 0x0E }, // 4 //
    { 0x47, 0x00, 0x0B, 0x0E }, // 5 //
    { 0x54, 0x00, 0x0E, 0x0E }, // 6 //
    { 0x71, 0x20, 0x0C, 0x0E }, // 7 //
    { 0x66, 0x00, 0x06, 0x0E }, // 8 //
    { 0x80, 0x20, 0x0A, 0x0E }, // 9 //
    { 0x70, 0x00, 0x0D, 0x0E }, // 10 //
    { 0x7F, 0x00, 0x0B, 0x0E }, // 11 //
    { 0x8C, 0x00, 0x0E, 0x0E }, // 12 //
    { 0x9A, 0x00, 0x0D, 0x0E }, // 13 //
    { 0xA8, 0x00, 0x0E, 0x0E }, // 14 //
    { 0xB7, 0x00, 0x0B, 0x0E }, // 15 //
    { 0x8C, 0x20, 0x0E, 0x0E }, // 16 //
    { 0xC5, 0x00, 0x0D, 0x0E }, // 17 //
    { 0xD4, 0x00, 0x0A, 0x0E }, // 18 //
    { 0xE1, 0x00, 0x0C, 0x0E }, // 19 //
    { 0xEE, 0x00, 0x0D, 0x0E }, // 20 //
    { 0x00, 0x0E, 0x0E, 0x0E }, // 21 //
    { 0x0E, 0x0E, 0x0E, 0x0E }, // 22 //
    { 0x1C, 0x0E, 0x0E, 0x0E }, // 23 //
    { 0x2A, 0x0E, 0x0E, 0x0E }, // 24 //
    { 0x9C, 0x20, 0x0A, 0x0E }, // 25 //
    { 0x38, 0x0E, 0x0E, 0x0E }, // 26 //
    { 0x46, 0x0E, 0x0E, 0x0E }, // 27 //
    { 0x54, 0x0E, 0x0E, 0x0E }, // 28 //
    { 0x62, 0x0E, 0x0E, 0x0E }, // 29 //
    { 0x70, 0x0E, 0x0E, 0x0E }, // 30 //
    { 0x7E, 0x0E, 0x0E, 0x0E }, // 31 //
    { 0x8C, 0x0E, 0x0E, 0x0E }, // 32 //
    { 0x9A, 0x0E, 0x0E, 0x0E }, // 33 //
    { 0xA8, 0x0E, 0x0E, 0x0E }, // 34 //
    { 0xB6, 0x0E, 0x0E, 0x0E }, // 35 //
    { 0xC4, 0x0E, 0x0A, 0x0E }, // 36 //
    { 0xD5, 0x0E, 0x08, 0x0E }, // 37 //
    { 0xE0, 0x0E, 0x0E, 0x0E }, // 38 //
    { 0xF0, 0x0E, 0x0A, 0x0E }, // 39 //
    { 0x98, 0x20, 0x0A, 0x0E }, // 40 //
    { 0xF1, 0x20, 0x08, 0x0E }, // 41 //
    { 0x00, 0x20, 0x2A, 0x0E }, // 42 //
    { 0x38, 0x20, 0x2A, 0x0E }, // 43 //
    { 0x00, 0x2E, 0x2A, 0x0E }, // 44 //
    { 0x2A, 0x30, 0x2A, 0x0E }, // 45 //
    { 0x00, 0x4C, 0x68, 0x24 }, // 46 //
    { 0x88, 0x50, 0x68, 0x14 }, // 47 //
    { 0x54, 0x30, 0x8C, 0x08 }, // 48 //
    { 0x00, 0x70, 0xC8, 0x18 }, // 49 //
    { 0x01, 0x3E, 0x0B, 0x0B }, // 50 //
    { 0x0E, 0x3E, 0x0B, 0x0B }, // 51 //
    { 0x1D, 0x3E, 0x0B, 0x0B }, // 52 //
    { 0x2C, 0x3E, 0x0B, 0x0B }, // 53 //
    { 0x38, 0x3E, 0x0B, 0x0B }, // 54 //
    { 0x47, 0x3E, 0x0B, 0x0B }, // 55 //
    { 0x54, 0x3E, 0x0B, 0x0B }, // 56 //
    { 0x62, 0x3E, 0x0B, 0x0B }, // 57 //
    { 0x70, 0x3E, 0x0B, 0x0B }, // 58 //
    { 0x7F, 0x3E, 0x0B, 0x0B }, // 59 //
    { 0xF0, 0x10, 0x0A, 0x0C }, // 60 //
    { 0x00, 0x88, 0x50, 0x0C }, // 61 //
    { 0x50, 0x88, 0x48, 0x0C }, // 62 //
    { 0xA6, 0x20, 0x0D, 0x0E }, // 63 //
    { 0x8C, 0x3E, 0x0B, 0x0B }, // 64 //
    { 0x00, 0x98, 0x99, 0x14 }, // 65 //
};

// Result_state_tbl
VOID* Result_state_tbl[4] =
{
    (VOID*)Result_init,        // 0 //
    (VOID*)Result_fade_wait,   // 1 //
    (VOID*)Result_main,        // 2 //
    (VOID*)Result_exit,        // 3 //
};

// Result_sel_tbl
VOID* Result_sel_tbl[4] =
{
    (VOID*)Result_sel_rtn,     // 0 //
    (VOID*)Result_rank_main,   // 1 //
    (VOID*)Result_score_main,  // 2 //
    (VOID*)Result_bgm_end,     // 3 //
};

// Result_prim: 2 x 128 POLY_FT4, one buffer per G.Cbuf_id
static POLY_FT4 Result_prim[2][128];

// Timer/state/selector index of the result screen, packed into one struct so
// the fields stay contiguous. Pad is unused filler kept only for its size.
typedef struct
{
    SHORT Timer;    // current frame timer
    UCHAR State;    // index into Result_state_tbl
    UCHAR Sel;      // index into Result_sel_tbl
    UCHAR Pad[4];   // unused
} RESULT_CTL;

// Timer/state/selector index of the result screen
static RESULT_CTL Result_ctl;

// 32-entry overlay text work table
static RESULT_MOJI Result_moji[32];

VOID Result_task(VOID)
{
    Result_ctl.Timer = 0;
    Result_ctl.State = 0;
    Result_ctl.Sel = 0;
    Task_suspend(0);
    do
    {
        ((VOID (*)(VOID))Result_state_tbl[Result_ctl.State])();
        Result_moji_draw();
        Task_sleep(1);
    } while (Result_ctl.State < 4);
    Task_signal(0);
    Task_exit();
}

VOID Result_init(VOID)
{
    RESULT_MOJI* pMoji;

    pMoji = &Result_moji[31];
    Main.Vloop = 0;
    // clears Flg of entries 31 down to 0 (loop ends at the address of entry -1)
    do
    {
        pMoji->Flg = 0;
        pMoji--;
    } while (pMoji != &Result_moji[-1]);
    Bg_set_mode(2, 0);
    Cd_read(RESULT_TIM, (ULONG*)0x80198000 /* Bg_img_buf */, 0, (UCHAR*)"Result");
    Task_sleep(1);
    Cd_read(RES_MOJI_TIM, (ULONG*)0x8011A000 /* Tex_tim_buf */, 0, (UCHAR*)"Result Moji");
    *(USHORT*)&G.Ctpage = 0x1B15;
    Mapping_tim((ULONG*)0x8011A000 /* Tex_tim_buf */);
    Task_sleep(1);
    Fade_set(0x200, -0x200, 7, 1);
    Main.Scrl_type = 1;
    Bg_set_mode(0, 0);
    Result_ctl.State = 1;
}

VOID Result_fade_wait(VOID)
{
    if (Fade_status(0) != 0)
    {
        Result_ctl.State = 2;
    }
}

VOID Result_main(VOID)
{
    ((VOID (*)(VOID))Result_sel_tbl[Result_ctl.Sel])();
}

VOID Result_sel_rtn(VOID)
{
    RESULT_EX* pEx;

    pEx = (RESULT_EX*)G.ExData;
    if (pEx->Valid != 0)
    {
        Result_ctl.Sel = 2;
    }
    else
    {
        Result_ctl.Sel = 1;
    }
}

VOID Result_rank_main(VOID)
{
    ULONG done;

    done = Result_rank_timeline();
    if (done != 0 && (G.Padd1_trg & (PAD_START | PAD_SQUARE | PAD_X | PAD_CIRCLE)) != 0)
    {
        Fade_set(0x200, 0x400, 7, 1);
        Result_ctl.State = 3;
    }
}

VOID Result_score_main(VOID)
{
    ULONG done;

    done = Result_score_timeline();
    if (done != 0 && (G.Padd1_trg & (PAD_START | PAD_SQUARE | PAD_X | PAD_CIRCLE)) != 0)
    {
        Snd_bgm_fade_ON(0x5A, 0x18);
        Fade_set(0x200, 0x400, 7, 1);
        Result_ctl.Sel = 3;
        Result_ctl.Timer = 0x5A;
    }
}

VOID Result_bgm_end(VOID)
{
    SHORT old;
    SHORT* pTimer;
    RESULT_MOJI* pMoji = &Result_moji[31];

    if (Fade_status(0) != 0)
    {
        do
        {
            pMoji->Flg = 0;
            pMoji--;
        } while (pMoji != &Result_moji[-1]);
        Bg_set_mode(2, 0);
    }
    pTimer = &Result_ctl.Timer;
    old = *pTimer;
    *pTimer = old - 1;
    if (old <= 0)
    {
        G.pFree_work = RESULT_FREE_WORK_BASE;
        pBgm->Main = 0xFF;
        pBgm->Sub = 0xFF;
        Seq_ctr[0].Ctrl = 0;
        Seq_ctr[0].Vol.left = 100;
        Seq_ctr[0].Vol.right = 100;
        Snd_bgm_main();
        Result_ctl.State = 3;
    }
}

VOID Result_exit(VOID)
{
    RESULT_EX* pEx;
    RESULT_MOJI* pMoji;

    pMoji = &Result_moji[31];
    if (Fade_status(0) != 0)
    {
        pEx = (RESULT_EX*)G.ExData;
        if (pEx->Valid != 0)
        {
            Bg_set_mode(2, 0);
        }
        Fade_set(0x200, 0, 7, 1);
        Fade_adjust(0, 0x7FFF, 0xFFFFFF, NULL);
        if (pEx->Valid != 0)
        {
            Result_inittbl_load();
            pEx->Valid = 0;
            G.SaveData.Save_cnt = 0xFFFF;
            G.SaveData.Dummy[1] = pEx->Variant;
            G.SaveData.Save_area = pEx->Variant + 0x12;
            G.SaveData.Sce_timer = (pEx->Cur_rec == 1) ? 2 : 3;
            G.Player.Id = 0x10;
            Main.Scrl_type = 0;
            G.System_flg |= SYS_ENDING;
            Task_lexecute(1, 1);
            Task_sleep(1);
            Main.Scrl_type = 1;
            G.System_flg &= ~SYS_ENDING;
        }
        else
        {
            // clears Flg of entries 31 down to 0 (loop ends at the address of entry -1)
            do
            {
                pMoji->Flg = 0;
                pMoji--;
            } while (pMoji != &Result_moji[-1]);
        }
        Result_ctl.State = 4;
    }
}

VOID Result_moji_set(LONG X, LONG Y, UCHAR Str_no, ULONG Mode)
{
    RESULT_MOJI* pMoji;
    RESULT_MOJI* pEnd;

    pMoji = Result_moji;
    pEnd = pMoji + 31;
    // Bottom-tested search for a free slot (Flg == 0); when all 31 are in use the walk ends at pEnd.
Loop:
    if (pMoji->Flg != 0)
    {
        pMoji++;
        if (pMoji != pEnd)
        {
            goto Loop;
        }
    }

    pMoji->Flg |= RESULT_MOJI_USE;
    pMoji->Ot_no = (UCHAR)(Mode >> 8);
    pMoji->Dummy = (UCHAR)(Mode >> 16);
    pMoji->X = X;
    pMoji->Y = Y;
    pMoji->Str_no = Str_no;
    pMoji->Rgb = 0x00808080;

    if ((Mode & 0x80) == 0)
    {
        if ((Mode & 1) != 0)
        {
            pMoji->Flg |= RESULT_MOJI_F1;
        }
        if ((Mode & 2) != 0)
        {
            pMoji->Rgb = 0;
            pMoji->Flg |= RESULT_MOJI_FADE_IN;
        }
        else if ((Mode & 4) != 0)
        {
            pMoji->Flg |= RESULT_MOJI_FADE_OUT;
        }
        else if ((Mode & 8) != 0)
        {
            pMoji->Rgb = 0;
            pMoji->Flg |= RESULT_MOJI_FADE_IN | RESULT_MOJI_FAST;
        }
    }
}

VOID Result_moji_draw(VOID)
{
    RESULT_MOJI* pMoji;
    RESULT_MOJI* pEnd;
    UCHAR* pStr;
    SHORT x, y, x2, y2;
    LONG code;
    POLY_FT4* pPrim;
    UCHAR Ot;
    UCHAR c;
    UCHAR* pGlyph;
    UCHAR u2, v2;

    pPrim = Result_prim[G.Cbuf_id];
    pMoji = Result_moji;
    pEnd = &Result_moji[31];
    do
    {
        if (pMoji->Flg != 0)
        {
            if ((pMoji->Flg & RESULT_MOJI_USE) == 0)
            {
                continue;
            }

            code = 0x2C000000;
            pStr = &Result_str_buf[Result_str_ofs[pMoji->Str_no]];
            Ot = pMoji->Ot_no;
            if ((pMoji->Flg & RESULT_MOJI_FADE_OUT) != 0)
            {
                pMoji->Rgb -= 0x80808;
                code = 0x2E000000;
                if ((pMoji->Flg & RESULT_MOJI_FAST) == 0)
                {
                    pMoji->Rgb -= 0x80808;
                    if (pMoji->Rgb < 0x80808)
                    {
                        pMoji->Rgb = 0;
                        pMoji->Flg = 0;
                        goto Next;
                    }
                }
                else
                {
                    pMoji->Rgb -= 0x40404;
                    if (pMoji->Rgb < 0x404040)
                    {
                        pMoji->Flg = (pMoji->Flg & 0xF7) | RESULT_MOJI_FADE_IN;
                    }
                }
            }

            if ((pMoji->Flg & RESULT_MOJI_FADE_IN) != 0)
            {
                code = 0x2E000000;
                if ((pMoji->Flg & RESULT_MOJI_FAST) != 0)
                {
                    pMoji->Rgb += 0x40404;
                }
                else
                {
                    pMoji->Rgb += 0x80808;
                }
                if (pMoji->Rgb > 0x80807F)
                {
                    pMoji->Flg = (pMoji->Flg | RESULT_MOJI_HOLD) & 0xFB;
                    if ((pMoji->Flg & RESULT_MOJI_FAST) != 0)
                    {
                        pMoji->Flg |= RESULT_MOJI_FADE_OUT;
                    }
                    else
                    {
                        pMoji->Rgb = 0x00808080;
                    }
                    code = 0x2C000000;
                }
            }

            code += pMoji->Rgb;
            x = pMoji->X;
            y = pMoji->Y;
            for (c = *pStr; c != 0xFF; c = *pStr)
            {
                pGlyph = Result_glyph[c];
                x2 = pGlyph[2] + x;
                y2 = pGlyph[3] + y;
                u2 = pGlyph[0] + pGlyph[2];
                v2 = pGlyph[1] + pGlyph[3];

                SetPolyFT4(pPrim);
                *(LONG*)&pPrim->r0 = code;
                pPrim->x0 = x;
                pPrim->y0 = y;
                pPrim->u0 = pGlyph[0];
                pPrim->v0 = pGlyph[1];
                pPrim->clut = GetClut(0, 0x1FB);
                pPrim->x1 = x2;
                pPrim->y1 = y;
                pPrim->u1 = u2;
                pPrim->v1 = pGlyph[1];
                pPrim->tpage = GetTPage(1, 0, 0x140, 0x100);
                pPrim->x2 = x;
                pPrim->y2 = y2;
                pPrim->u2 = pGlyph[0];
                pPrim->v2 = v2;
                pPrim->x3 = x2;
                pPrim->y3 = y2;
                pPrim->u3 = u2;
                pPrim->v3 = v2;
                if ((pMoji->Flg & RESULT_MOJI_FADE_IN) != 0)
                {
                    SetSemiTrans(pPrim, 1);
                }
                else
                {
                    SetSemiTrans(pPrim, (pMoji->Flg >> 1) & 1);
                }
                AddPrim(G.pOt1 + Ot, pPrim);
                pPrim++;
                pStr++;
                x += pGlyph[2];
            }
        }
Next:
        pMoji++;
    } while (pEnd != pMoji);
}

ULONG Result_rank_timeline(VOID)
{
    switch (Result_ctl.Timer)
    {
    case 0:
        Result_moji_set(0x6C, 8, 0x14, 0x100);
        break;
    case 0x1E:
        Result_rank_name_set();
        break;
    case 0x3C:
        Result_rank_time_set();
        break;
    }

    if (Result_ctl.Timer > 0x5A)
    {
        return 1;
    }
    Result_ctl.Timer++;
    return 0;
}

VOID Result_rank_name_set(VOID)
{
    GLOBAL* pG;
    UCHAR name[3];
    UCHAR label[3];
    ULONG i;
    USHORT y0;
    USHORT y1;

    pG = &G;
    for (i = 0; i < 3; i++)
    {
        name[i] = ((RESULT_REC*)(pG->ExData + 4 + i * sizeof(RESULT_REC)))->Rank + 0xC;
        label[i] = (UCHAR)(i + 0x11);
    }

    y0 = Result_row_y[((RESULT_EX*)pG->ExData)->Variant];
    y1 = Result_row_y2[((RESULT_EX*)pG->ExData)->Variant];

    switch (((RESULT_EX*)pG->ExData)->Variant)
    {
    case 2:
        if (((RESULT_EX*)pG->ExData)->Rec[2].Recorded != 0)
        {
            Result_moji_set(0x20, 0xB0, name[2], 0x102);
        }
        Result_moji_set(0x20, 0xA0, label[2], 0x102);
        // fall through
    case 1:
        if (((RESULT_EX*)pG->ExData)->Rec[1].Recorded != 0)
        {
            Result_moji_set(0x20, y1 + 0x10, name[1], 0x102);
        }
        Result_moji_set(0x20, y1, label[1], 0x102);
        // fall through
    case 0:
        if (((RESULT_EX*)pG->ExData)->Rec[0].Recorded != 0)
        {
            Result_moji_set(0x20, y0 + 0x10, name[0], 0x102);
        }
        Result_moji_set(0x20, y0, label[0], 0x102);
        break;
    }
}

VOID Result_rank_time_set(VOID)
{
    GLOBAL* pG;
    ULONG off[4];
    ULONG sum[3];
    ULONG i;
    ULONG j;
    ULONG y0;
    ULONG y1;

    pG = &G;
    for (i = 0; i < 3; i++)
    {
        sum[i] = 0;
        for (j = 0; j < 3; j++)
        {
            sum[i] += *(ULONG*)(pG->ExData + 4 + i * sizeof(RESULT_REC) + 4 + j * sizeof(ULONG));
        }
    }

    y0 = Result_row_y[((RESULT_EX*)pG->ExData)->Variant];
    y1 = Result_row_y2[((RESULT_EX*)pG->ExData)->Variant];
    for (i = 0; i < 4; i++)
    {
        off[i] = Result_time_ofs[((RESULT_EX*)pG->ExData)->Variant * 4 + i];
    }

    switch (((RESULT_EX*)pG->ExData)->Variant)
    {
    case 2:
        Result_moji_set(0xAC, 0xA2, (UCHAR)Result_time_moji_set(((RESULT_EX*)pG->ExData)->Rec[2].Time[0], 8), 0x102);
        Result_moji_set(0xAC, 0xAE, (UCHAR)Result_time_moji_set(((RESULT_EX*)pG->ExData)->Rec[2].Time[1], 9), 0x102);
        Result_moji_set(0xAC, 0xBA, (UCHAR)Result_time_moji_set(((RESULT_EX*)pG->ExData)->Rec[2].Time[2], 10), 0x102);
        Result_moji_set(0x92, 0xC2, 0x16, 0x102);
        Result_moji_set(0xA0, 200, (UCHAR)Result_time_moji_set(sum[2], 11), 0x102);
        // fall through
    case 1:
        Result_moji_set(0xAC, y1, (UCHAR)Result_time_moji_set(((RESULT_EX*)pG->ExData)->Rec[1].Time[0], 4), 0x102);
        Result_moji_set(0xAC, y1 + off[0], (UCHAR)Result_time_moji_set(((RESULT_EX*)pG->ExData)->Rec[1].Time[1], 5), 0x102);
        Result_moji_set(0xAC, y1 + off[1], (UCHAR)Result_time_moji_set(((RESULT_EX*)pG->ExData)->Rec[1].Time[2], 6), 0x102);
        Result_moji_set(0x92, y1 + off[2], 0x16, 0x102);
        Result_moji_set(0xA0, y1 + off[3], (UCHAR)Result_time_moji_set(sum[1], 7), 0x102);
        // fall through
    case 0:
        Result_moji_set(0xAC, y0, (UCHAR)Result_time_moji_set(((RESULT_EX*)pG->ExData)->Rec[0].Time[0], 0), 0x102);
        Result_moji_set(0xAC, y0 + off[0], (UCHAR)Result_time_moji_set(((RESULT_EX*)pG->ExData)->Rec[0].Time[1], 1), 0x102);
        Result_moji_set(0xAC, y0 + off[1], (UCHAR)Result_time_moji_set(((RESULT_EX*)pG->ExData)->Rec[0].Time[2], 2), 0x102);
        Result_moji_set(0x92, y0 + off[2], 0x16, 0x102);
        Result_moji_set(0xA0, y0 + off[3], (UCHAR)Result_time_moji_set(sum[0], 3), 0x102);
        break;
    }
}

ULONG Result_score_timeline(VOID)
{
    GLOBAL* pG;
    RESULT_REC* pRec;
    ULONG rec_total;
    ULONG run_total;
    ULONG i;
    UCHAR mode_glyph;
    LONG rec_glyph;
    LONG rank_glyph;
    UCHAR idx;

    pG = &G;
    run_total = 0;
    rec_total = 0;
    idx = ((RESULT_EX*)pG->ExData)->Cur_rec - 1;
    rec_glyph = ((RESULT_EX*)pG->ExData)->Cur_rec + 0x10;
    pRec = &((RESULT_EX*)pG->ExData)->Rec[idx];
    rank_glyph = pRec->Rank + 0xC;
    for (i = 0; i < 3; i++)
    {
        rec_total += pRec->Time[i];
        run_total += ((RESULT_EX*)pG->ExData)->Run[i];
    }

    // mode_glyph is intentionally left unset when Mode > 3; the switch has no
    // default case.
    switch (((RESULT_EX*)G.ExData)->Mode)
    {
    case 0:
        mode_glyph = 0x0C;
        break;
    case 1:
        mode_glyph = 0x0D;
        break;
    case 2:
        mode_glyph = 0x0E;
        break;
    case 3:
        mode_glyph = 0x0F;
        break;
    }

    switch (Result_ctl.Timer)
    {
    case 0:
        Result_moji_set(0x6C, 8, 0x14, 0x100);
        break;
    case 0x1E:
        Result_moji_set(0x20, 0x30, 0x18, 0x102);
        Result_moji_set(0x20, 0x40, rec_glyph, 0x102);
        if (pRec->Recorded != 0)
        {
            Result_moji_set(0x20, 0x50, rank_glyph, 0x102);
        }
        Result_moji_set(0xAC, 0x30, (UCHAR)Result_time_moji_set(pRec->Time[0], 0), 0x102);
        Result_moji_set(0x20, 0x84, 0x19, 0x102);
        Result_moji_set(0x20, 0x94, rec_glyph, 0x102);
        Result_moji_set(0x20, 0xA4, mode_glyph, 0x102);
        Result_moji_set(0xAC, 0x84, (UCHAR)Result_time_moji_set(((RESULT_EX*)pG->ExData)->Run[0], 4), 0x102);
        break;
    case 0x3C:
        Result_moji_set(0xAC, 0x40, (UCHAR)Result_time_moji_set(pRec->Time[1], 1), 0x102);
        Result_moji_set(0xAC, 0x94, (UCHAR)Result_time_moji_set(((RESULT_EX*)pG->ExData)->Run[1], 5), 0x102);
        break;
    case 0x5A:
        Result_moji_set(0xAC, 0x50, (UCHAR)Result_time_moji_set(pRec->Time[2], 2), 0x102);
        Result_moji_set(0xAC, 0xA4, (UCHAR)Result_time_moji_set(((RESULT_EX*)pG->ExData)->Run[2], 6), 0x102);
        break;
    case 0x78:
        Result_moji_set(0x90, 0x5A, 0x16, 0x102);
        Result_moji_set(0x90, 0xAE, 0x16, 0x102);
        break;
    case 0x96:
        Result_moji_set(0xA0, 0x62, (UCHAR)Result_time_moji_set(rec_total, 3), 0x102);
        Result_moji_set(0xA0, 0xB6, (UCHAR)Result_time_moji_set(run_total, 7), 0x10A);
        break;
    case 0xB4:
        if (((RESULT_EX*)pG->ExData)->Cur_rec == 3)
        {
            Result_moji_set(0x60, 0xCC, 0x1A, 0x109);
        }
        else if (((RESULT_EX*)pG->ExData)->Variant < ((RESULT_EX*)pG->ExData)->Cur_rec)
        {
            Result_moji_set(0x40, 0xCC, 0x17, 0x109);
            ((RESULT_EX*)pG->ExData)->Variant++;
        }
        if (run_total < rec_total || pRec->Recorded == 0)
        {
            Result_moji_set(0x28, 0xB4, 0x15, 0x109);
            *(USHORT*)&pRec->Rank = ((RESULT_EX*)pG->ExData)->Mode;
            pRec->Recorded = 1;
            pRec->Time[0] = ((RESULT_EX*)pG->ExData)->Run[0];
            pRec->Time[1] = ((RESULT_EX*)pG->ExData)->Run[1];
            pRec->Time[2] = ((RESULT_EX*)pG->ExData)->Run[2];
        }
        break;
    }

    if (Result_ctl.Timer > 0xC8)
    {
        return 1;
    }
    Result_ctl.Timer++;
    return 0;
}

ULONG Result_time_moji_set(ULONG Time, ULONG Slot)
{
    SHORT hour;
    SHORT min;
    SHORT sec;
    SHORT h10;
    SHORT h1;
    SHORT m10;
    SHORT m1;
    SHORT s10;
    SHORT s1;
    ULONG rem = Time;

    if (Time)
    {
        hour = Time / 216000;
        if (hour >= 100)
        {
            if (Slot == 3 || Slot == 7 || Slot == 11)
            {
                Result_str_buf[Result_str_ofs[Slot] + 0] = 0x23;
                Result_str_buf[Result_str_ofs[Slot] + 1] = 0x23;
                Result_str_buf[Result_str_ofs[Slot] + 3] = 0x1F;
                Result_str_buf[Result_str_ofs[Slot] + 4] = 0x23;
                Result_str_buf[Result_str_ofs[Slot] + 6] = 0x1F;
                Result_str_buf[Result_str_ofs[Slot] + 7] = 0x23;
            }
            else
            {
                Result_str_buf[Result_str_ofs[Slot] + 0] = 0x3B;
                Result_str_buf[Result_str_ofs[Slot] + 1] = 0x3B;
                Result_str_buf[Result_str_ofs[Slot] + 3] = 0x37;
                Result_str_buf[Result_str_ofs[Slot] + 4] = 0x3B;
                Result_str_buf[Result_str_ofs[Slot] + 6] = 0x37;
                Result_str_buf[Result_str_ofs[Slot] + 7] = 0x3B;
            }
            return Slot;
        }
        else
        {
            rem -= hour * 216000;
            min = rem / 3600;
            h10 = hour / 10;
            rem -= min * 3600;
            sec = rem / 60;
            h1 = hour % 10;
            m10 = min / 10;
            m1 = min % 10;
            s10 = sec / 10;
            s1 = sec % 10;
            if (Slot == 3 || Slot == 7 || Slot == 11)
            {
                Result_str_buf[Result_str_ofs[Slot] + 0] = h10 + 0x1A;
                Result_str_buf[Result_str_ofs[Slot] + 1] = h1 + 0x1A;
                Result_str_buf[Result_str_ofs[Slot] + 3] = m10 + 0x1A;
                Result_str_buf[Result_str_ofs[Slot] + 4] = m1 + 0x1A;
                Result_str_buf[Result_str_ofs[Slot] + 6] = s10 + 0x1A;
                Result_str_buf[Result_str_ofs[Slot] + 7] = s1 + 0x1A;
            }
            else
            {
                Result_str_buf[Result_str_ofs[Slot] + 0] = h10 + 0x32;
                Result_str_buf[Result_str_ofs[Slot] + 1] = h1 + 0x32;
                Result_str_buf[Result_str_ofs[Slot] + 2] = 0x3C;
                Result_str_buf[Result_str_ofs[Slot] + 3] = m10 + 0x32;
                Result_str_buf[Result_str_ofs[Slot] + 4] = m1 + 0x32;
                Result_str_buf[Result_str_ofs[Slot] + 5] = 0x3C;
                Result_str_buf[Result_str_ofs[Slot] + 6] = s10 + 0x32;
                Result_str_buf[Result_str_ofs[Slot] + 7] = s1 + 0x32;
            }
        }
    }
    else
    {
        if (Slot == 3 || Slot == 7 || Slot == 11)
        {
            Result_str_buf[Result_str_ofs[Slot] + 0] = 0x3F;
            Result_str_buf[Result_str_ofs[Slot] + 1] = 0x3F;
            Result_str_buf[Result_str_ofs[Slot] + 3] = 0x3F;
            Result_str_buf[Result_str_ofs[Slot] + 4] = 0x3F;
            Result_str_buf[Result_str_ofs[Slot] + 6] = 0x3F;
            Result_str_buf[Result_str_ofs[Slot] + 7] = 0x3F;
        }
        else
        {
            Result_str_buf[Result_str_ofs[Slot] + 0] = 0x40;
            Result_str_buf[Result_str_ofs[Slot] + 1] = 0x40;
            Result_str_buf[Result_str_ofs[Slot] + 2] = 0x3C;
            Result_str_buf[Result_str_ofs[Slot] + 3] = 0x40;
            Result_str_buf[Result_str_ofs[Slot] + 4] = 0x40;
            Result_str_buf[Result_str_ofs[Slot] + 5] = 0x3C;
            Result_str_buf[Result_str_ofs[Slot] + 6] = 0x40;
            Result_str_buf[Result_str_ofs[Slot] + 7] = 0x40;
        }
    }
    return Slot;
}

// The trailing 3 bytes (0x33, 0x07, 0x80) are genuine retained data, not
// filler -- keep this array exactly as given, do not shorten or zero it.
static const UCHAR init_tbl_mess[12] = { 'I', 'n', 'i', 't', ' ', 't', 'b', 'l', '\0', 0x33, 0x07, 0x80 };

VOID Result_inittbl_load(VOID)
{
    Cd_read(INIT_TBL_DAT, (ULONG*)0x8011A000 /* Tex_tim_buf */, 0, (UCHAR*)init_tbl_mess);
    memcpy16((ULONG*)&G.SaveData, RESULT_SAVE_INIT_SRC, 0x798);
}
