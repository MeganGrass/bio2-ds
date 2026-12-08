/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\RESULT.C
 */

#include "DEF\TYPES.H"
#include <ASM.H>
#include <LIBGPU.H>
#include <LIBGS.H>
#include <LIBSND.H>
#include <MALLOC.H>
#include "RESULT.H"
#include "CD.H"
#include "MAIN.H"
#include "MONITOR.H"
#include "SCE1.H"
#include "SLD.H"
#include "SND.H"
#include "SUB.H"
#include "DEF\FILECODE.H"
#include "DEF\FLAG.H"
#include "DEF\MEM_MAP.H"
#include "DEF\PAD_DEF.H"
#include "DEF\SPR_RESULT.H"

// state handlers, by Result_ctl.State
CODE_PTR Result_state_tbl[4] =
{
    Result_init,        // 0 //
    Result_fade_wait,   // 1 //
    Result_main,        // 2 //
    Result_exit,        // 3 //
};

// main-state handlers, by Result_ctl.Sel
CODE_PTR Result_sel_tbl[4] =
{
    Result_sel_rtn,     // 0 //
    Result_rank_main,   // 1 //
    Result_score_main,  // 2 //
    Result_bgm_end,     // 3 //
};

#ifdef LOCALE_JA_JP
// initialised word no code reads
#ifdef DISC2
ULONG Result_unused_data = 0;
#else
ULONG Result_unused_data = 0x4B;
#endif
#endif

// Result_prim: 2 x 128 POLY_FT4, one buffer per G.Cbuf_id
static POLY_FT4 Result_prim[2][128];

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
        Result_state_tbl[Result_ctl.State]();
        Result_moji_draw();
        Task_sleep(1);
    } while (Result_ctl.State < 4);
    Task_signal(0);
    Task_exit();
}

VOID Result_init(VOID)
{
    RESULT_MOJI* pMoji; // walks the text slots from 31 down to 0

    pMoji = &Result_moji[31];
    Main.Vloop = 0;
    // clears Flg of entries 31 down to 0 (loop ends at the address of entry -1)
    do
    {
        pMoji->Flg = 0;
        pMoji--;
    } while (pMoji != &Result_moji[-1]);
    Bg_set_mode(BG_MODE_CLEAR, RGB(0, 0, 0));
    Cd_read(RESULT_TIM, SCRL_BUF, 0, (UCHAR*)"Result");
    Task_sleep(1);
    Cd_read(RES_MOJI_TIM, RESULT_MOJI_TIM_BUF, 0, (UCHAR*)"Result Moji");
    Set_Ctpage(21, 27);
    Mapping_tim(RESULT_MOJI_TIM_BUF);
    Task_sleep(1);
    Fade_set(FADE_ATTR(0, FADE_BLEND_SUB), -0x200, FADE_MASK_RGB, 1);
    Main.Scrl_type = 1;
    Bg_set_mode(BG_MODE_ROOM, RGB(0, 0, 0));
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
    Result_sel_tbl[Result_ctl.Sel]();
}

VOID Result_sel_rtn(VOID)
{
    RESULT_EX* pEx; // result data handed over in G.ExData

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
    ULONG done; // nonzero once the rank timeline has finished

    done = Result_rank_timeline();
    if (done != 0 && (G.Padd1_trg & (PAD_START | PAD_SQUARE | PAD_X | PAD_CIRCLE)) != 0)
    {
        Fade_set(FADE_ATTR(0, FADE_BLEND_SUB), 0x400, FADE_MASK_RGB, 1);
        Result_ctl.State = 3;
    }
}

VOID Result_score_main(VOID)
{
    ULONG done; // nonzero once the score timeline has finished

    done = Result_score_timeline();
    if (done != 0 && (G.Padd1_trg & (PAD_START | PAD_SQUARE | PAD_X | PAD_CIRCLE)) != 0)
    {
        Snd_bgm_fade_ON(0x5A, 0x18);
        Fade_set(FADE_ATTR(0, FADE_BLEND_SUB), 0x400, FADE_MASK_RGB, 1);
        Result_ctl.Sel = 3;
        Result_ctl.Timer = 0x5A;
    }
}

VOID Result_bgm_end(VOID)
{
    SHORT old; // timer value before the decrement
    SHORT* pTimer; // points at Result_ctl.Timer
    RESULT_MOJI* pMoji = &Result_moji[31]; // walks the text slots from 31 down to 0

    if (Fade_status(0) != 0)
    {
        do
        {
            pMoji->Flg = 0;
            pMoji--;
        } while (pMoji != &Result_moji[-1]);
        Bg_set_mode(BG_MODE_CLEAR, RGB(0, 0, 0));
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
    RESULT_EX* pEx; // result data handed over in G.ExData
    RESULT_MOJI* pMoji; // walks the text slots from 31 down to 0

    pMoji = &Result_moji[31];
    if (Fade_status(0) != 0)
    {
        pEx = (RESULT_EX*)G.ExData;
        if (pEx->Valid != 0)
        {
            Bg_set_mode(BG_MODE_CLEAR, RGB(0, 0, 0));
        }
        Fade_set(FADE_ATTR(0, FADE_BLEND_SUB), 0, FADE_MASK_RGB, 1);
        Fade_adjust(0, 0x7FFF, RGB(255, 255, 255), NULL);
        if (pEx->Valid != 0)
        {
            Result_inittbl_load();
            pEx->Valid = 0;
            G.SaveData.Save_cnt = 0xFFFF;
            G.SaveData.Dummy[1] = pEx->Variant;
            G.SaveData.Save_area = pEx->Variant + AREA_18;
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
    RESULT_MOJI* pMoji; // candidate slot in the text table
    RESULT_MOJI* pEnd; // slot 31, taken when slots 0-30 are all in use

    pMoji = Result_moji;
    pEnd = pMoji + 31;
    // search for a free slot (Flg == 0); the walk stops at pEnd without testing it, and that slot
    // is then overwritten even if it is in use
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
    RESULT_MOJI* pMoji; // current text slot
    RESULT_MOJI* pEnd; // slot 31, the loop terminator; that slot is never drawn
    UCHAR* pStr; // current character in Result_str_buf
    SHORT x; // glyph left edge on screen
    SHORT y; // glyph top edge on screen
    SHORT x2; // glyph right edge on screen
    SHORT y2; // glyph bottom edge on screen
    LONG code; // POLY_FT4 code byte in bits 24-31 plus the RGB tint
    POLY_FT4* pPrim; // next free primitive in this frame's buffer
    UCHAR Ot; // ordering table index for the slot
    UCHAR c; // current character code (0xFF ends the string)
    UCHAR* pGlyph; // Result_glyph row for c: u, v, width, height
    UCHAR u2; // glyph right texture coordinate
    UCHAR v2; // glyph bottom texture coordinate

    pPrim = Result_prim[G.Cbuf_id];
    pMoji = Result_moji;
    pEnd = &Result_moji[31];
    do
    {
        if (pMoji->Flg != 0)
        {
            // continue skips the pMoji++ below: a nonzero Flg without the USE bit would loop forever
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
    GLOBAL* pG; // local alias for global G state
    UCHAR name[3]; // name string number of each record's stored Rank
    UCHAR label[3]; // label string number of each record block
    ULONG i;    // loop counter
    USHORT y0; // Y of the first record block
    USHORT y1; // Y of the second record block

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
            Result_moji_set(RESULT_NAME_X, 0xA0 + RESULT_NAME_DY, name[2], 0x102);
        }
        Result_moji_set(0x20, 0xA0, label[2], 0x102);
        // fall through
    case 1:
        if (((RESULT_EX*)pG->ExData)->Rec[1].Recorded != 0)
        {
            Result_moji_set(RESULT_NAME_X, y1 + RESULT_NAME_DY, name[1], 0x102);
        }
        Result_moji_set(0x20, y1, label[1], 0x102);
        // fall through
    case 0:
        if (((RESULT_EX*)pG->ExData)->Rec[0].Recorded != 0)
        {
            Result_moji_set(RESULT_NAME_X, y0 + RESULT_NAME_DY, name[0], 0x102);
        }
        Result_moji_set(0x20, y0, label[0], 0x102);
        break;
    }
}

VOID Result_rank_time_set(VOID)
{
    GLOBAL* pG; // local alias for global G state
    ULONG off[4]; // row Y offsets within a record block, from Result_time_ofs
    ULONG sum[3]; // total time of each record
    ULONG i;    // loop counter
    ULONG j;    // loop counter
    ULONG y0; // Y of the first record block
    ULONG y1; // Y of the second record block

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
    GLOBAL* pG; // local alias for global G state
    RESULT_REC* pRec; // record slot for the current run
    ULONG rec_total; // total time of the stored record
    ULONG run_total; // total time of the run just finished
    ULONG i;    // loop counter
    UCHAR mode_glyph; // name string number for the current run's Mode
    LONG rec_glyph; // label string number for Cur_rec
    LONG rank_glyph; // name string number of the stored record's Rank
    UCHAR idx; // zero-based record index (Cur_rec - 1)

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

    // mode_glyph is left unset when Mode > 3; the switch has no default case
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
            Result_moji_set(RESULT_NAME_X, 0x40 + RESULT_NAME_DY, rank_glyph, 0x102);
        }
        Result_moji_set(0xAC, 0x30, (UCHAR)Result_time_moji_set(pRec->Time[0], 0), 0x102);
        Result_moji_set(0x20, 0x84, 0x19, 0x102);
        Result_moji_set(0x20, 0x94, rec_glyph, 0x102);
        Result_moji_set(RESULT_NAME_X, 0x94 + RESULT_NAME_DY, mode_glyph, 0x102);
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
            Result_moji_set(0x28, RESULT_NEW_REC_Y, 0x15, 0x109);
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
    SHORT hour; // whole hours (216000 frames each at 60 Hz)
    SHORT min; // whole minutes (3600 frames each)
    SHORT sec; // whole seconds (60 frames each)
    SHORT h10; // hours tens digit
    SHORT h1; // hours units digit
    SHORT m10; // minutes tens digit
    SHORT m1; // minutes units digit
    SHORT s10; // seconds tens digit
    SHORT s1; // seconds units digit
    ULONG rem = Time; // frames left after removing hours, then minutes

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

// The 3 bytes after the terminator differ between the builds (Japanese: 0x3F, 0xFD, 0xF7, or
// 0xC5, 0x01, 0x4D under DISC2; otherwise 0x33, 0x07, 0x80, or zeros under DISC2). No code reads them.
#ifdef LOCALE_JA_JP
#ifdef DISC2
static const UCHAR init_tbl_mess[12] =    // result table initialiser message
{
    'I',      // 0 //
    'n',      // 1 //
    'i',      // 2 //
    't',      // 3 //
    ' ',      // 4 //
    't',      // 5 //
    'b',      // 6 //
    'l',      // 7 //
    '\0',     // 8 //
    0xC5,     // 9 //
    0x01,     // 10 //
    0x4D      // 11 //
};
#else
static const UCHAR init_tbl_mess[12] =    // result table initialiser message
{
    'I',      // 0 //
    'n',      // 1 //
    'i',      // 2 //
    't',      // 3 //
    ' ',      // 4 //
    't',      // 5 //
    'b',      // 6 //
    'l',      // 7 //
    '\0',     // 8 //
    0x3F,     // 9 //
    0xFD,     // 10 //
    0xF7      // 11 //
};
#endif
#else
#ifdef DISC2
static const UCHAR init_tbl_mess[12] =    // result table initialiser message
{
    'I',      // 0 //
    'n',      // 1 //
    'i',      // 2 //
    't',      // 3 //
    ' ',      // 4 //
    't',      // 5 //
    'b',      // 6 //
    'l',      // 7 //
    '\0',     // 8 //
    0x00,     // 9 //
    0x00,     // 10 //
    0x00      // 11 //
};
#else
static const UCHAR init_tbl_mess[12] =    // result table initialiser message
{
    'I',      // 0 //
    'n',      // 1 //
    'i',      // 2 //
    't',      // 3 //
    ' ',      // 4 //
    't',      // 5 //
    'b',      // 6 //
    'l',      // 7 //
    '\0',     // 8 //
    0x33,     // 9 //
    0x07,     // 10 //
    0x80      // 11 //
};
#endif
#endif

VOID Result_inittbl_load(VOID)
{
    Cd_read(INIT_TBL_DAT, RESULT_INIT_TBL_BUF, 0, (UCHAR*)init_tbl_mess);
    memcpy16((ULONG*)&G.SaveData, RESULT_SAVE_INIT_SRC, sizeof(SAVE_DATA));
}
