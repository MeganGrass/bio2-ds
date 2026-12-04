/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\LINE_SCR.C
 */

#include "DEF\TYPES.H"
#include "CONFIG.H"
#include <ASM.H>
#include <LIBGPU.H>
#include "LINE_SCR.H"
#include "MAIN.H"
#include "SCE1.H"
#include "DEF\FLAG.H"

LINE_SCR Line;         // screen line effect work area

#include "DEF\QUAKE.H"

// Scr_rasta state
static LONG sinpuku = 64;  // divisor for sin_tbl
static LONG hacho = 2;     // phase step per line
static LONG speed = 2;     // phase advance per call
static LONG mode = 0;      // unused

VOID Scr_effect(VOID)
{
    ULONG Amp; // quake amplitude selector: 1 small, 2 large

    if (G.Status_flg & STAT_QUAKE_SMALL)
    {
        Amp = 1;
    }
    else if (G.Status_flg & STAT_QUAKE_LARGE)
    {
        Amp = 2;
    }
    else
    {
        return;
    }
    Scr_quake(Amp);
}

VOID Scr_quake(ULONG Amp)
{
    ULONG Idx; // index of the current (X, Y) pair in the quake table
    LONG i;    // scanline index, 0..0xEF
    LONG D1; // X offset from the quake table
    LONG D2; // Y offset from the quake table
    LONG Ofs; // Y draw offset of the current double buffer

    Line.Quake_ctr0 = (Line.Quake_ctr0 + 1) & 0xF;
    Idx = Line.Quake_ctr0;
    Idx *= 2;

    if (Amp == 1)
    {
        D1 = quake_tbl1[Idx];
        D2 = quake_tbl1[Idx + 1];
    }
    else
    {
        D1 = quake_tbl2[Idx];
        D2 = quake_tbl2[Idx + 1];
    }

    if (G.Status_flg & STAT_QUAKE_RASTA)
    {
        Scr_rasta(D1, D2);
        return;
    }

    Ofs = Main.pDb->Draw.ofs[1];

    line_mode_set(0, 7);

    i = 0;
    do
    {
        line_trans(i, -D1, D2, Ofs);

        i++;
    } while (i != 0xF0);

    line_scr_end();
}

VOID Scr_rasta(ULONG Amp_x, ULONG Amp_y)
{
    LONG i;    // scanline index, 0..0xEF
    ULONG D0; // running index into sin_tbl
    LONG Ofs; // Y draw offset of the current double buffer

    Line.Line_ctr0 += speed;
    D0 = Line.Line_ctr0;
    Ofs = ((Main.pDb)->Draw).ofs[1];
    line_mode_set(0, 7);
    i = 0;
    do
    {
        D0 = (D0 + hacho) & 0xFF;
        line_trans(i, -Amp_x, (LONG)sin_tbl[D0] / sinpuku + Amp_y, (LONG)Ofs);
        i++;
    } while (i != 0xF0);
    line_scr_end();
}

VOID line_trans(LONG Line_no, LONG Slide_ofs, LONG Copy_ofs, LONG Draw_ofs)
{
    register DR_MOVE* pMove; // move primitive for this scanline
    RECT Rect; // source rectangle of the one-line copy
    register ULONG D0; // destination Y of the line in VRAM
    register ULONG Id; // current double-buffer index
    register LONG D1; // source line number after the copy offset
    register LINE_SCR* pLine; // local alias for global Line state

    if ((Slide_ofs | Copy_ofs) != 0 && Slide_ofs <= 0)
    {
        pLine = &Line;
        D0 = Line_no + Draw_ofs;
        Id = G.Cbuf_id;

        pMove = &Line.Line_move[Id][Line_no];

        Rect.x = -Slide_ofs;
        Rect.w = Slide_ofs + 0x140;
        Rect.h = 1;

        D1 = Line_no + Copy_ofs;
        if (D1 >= 0xF0)
        {
            Rect.y = Draw_ofs + 0xEF;
        }
        else if (D1 < 0)
        {
            Rect.y = Draw_ofs;
        }
        else
        {
            Rect.y = D0 + Copy_ofs;
        }

        SetDrawMove(pMove, &Rect, 0, D0);

        if (Copy_ofs < 0)
        {
            addPrim(pLine->pOt, pMove);
            return;
        }
        catPrim(pLine->pPrim_keep0, pMove);

        pLine->pPrim_keep0 = (ULONG*)pMove;
    }
}

VOID line_scr_end(VOID)
{
    *Line.pPrim_keep0 = (*Line.pPrim_keep0 & 0xFF000000) | (Line.Keep_tag0 & 0xFFFFFF);
}

VOID line_mode_set(ULONG Ot_no, ULONG Prio)
{
    LINE_SCR* pLine; // local alias for global Line state
    tagGLOBAL* pG; // local alias for global G state
    ULONG* pOt; // ordering-table slot the line primitives chain from
    ULONG* pNull; // empty primitive that anchors the chain
    ULONG Id; // current double-buffer index

    pG = &G;
    pLine = &Line;
    Id = G.Cbuf_id;
    // there is no default case, so pOt is uninitialised if Ot_no is above 2
    switch (Ot_no)
    {
    case 0:
        pOt = &pG->Ot0[Id][Prio];
        break;
    case 1:
        pOt = &pG->Ot1[Id][Prio];
        break;
    case 2:
        pOt = &pG->Ot2[Id][Prio];
        break;
    }
    pNull = &pLine->Null_prim[Id];
    addPrim(pOt, pNull);
    pLine->Keep_tag0 = *pNull;
    pLine->pPrim_keep0 = pNull;
    pLine->pOt = pOt;
}

VOID Line_work_init(VOID)
{
    Line.Null_prim[0] = 0;
    Line.Null_prim[1] = 0;
}
