/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\LINE_SCR.C
 */

#include "TYPES.H"
#include "VIDEO.H"
#include <LIBGPU.H>
#include "LINE_SCR.H"
#include "MAIN.H"
#include "FLAG\FLAG_STATUS.H"

LINE_SCR Line; // screen line effect work area

// sine, 256 steps per cycle, peak 127 (SCHAR: plain char is unsigned)
SCHAR sin_tbl[256] =
{
    3, 6, 9, 12, 15, 18, 21, 24, 28, 31, 34, 37, 40, 43, 46, 48,   // 0-15 //
    51, 54, 57, 60, 63, 65, 68, 71, 73, 76, 78, 81, 83, 85, 88, 90,   // 16-31 //
    92, 94, 96, 98, 100, 102, 104, 106, 108, 109, 111, 112, 114, 115, 117, 118,   // 32-47 //
    119, 120, 121, 122, 123, 124, 124, 125, 126, 126, 127, 127, 127, 127, 127, 127,   // 48-63 //
    127, 127, 127, 127, 127, 126, 126, 125, 124, 124, 123, 122, 121, 120, 119, 118,   // 64-79 //
    117, 115, 114, 112, 111, 109, 108, 106, 104, 102, 100, 98, 96, 94, 92, 90,   // 80-95 //
    88, 85, 83, 81, 78, 76, 73, 71, 68, 65, 63, 60, 57, 54, 51, 48,   // 96-111 //
    46, 43, 40, 37, 34, 31, 28, 24, 21, 18, 15, 12, 9, 6, 3, 0,   // 112-127 //
    -3, -6, -9, -12, -15, -18, -21, -24, -28, -31, -34, -37, -40, -43, -46, -48,   // 128-143 //
    -51, -54, -57, -60, -63, -65, -68, -71, -73, -76, -78, -81, -83, -85, -88, -90,   // 144-159 //
    -92, -94, -96, -98, -100, -102, -104, -106, -108, -109, -111, -112, -114, -115, -117, -118,   // 160-175 //
    -119, -120, -121, -122, -123, -124, -124, -125, -126, -126, -127, -127, -127, -127, -127, -127,   // 176-191 //
    -127, -127, -127, -127, -127, -126, -126, -125, -124, -124, -123, -122, -121, -120, -119, -118,   // 192-207 //
    -117, -115, -114, -112, -111, -109, -108, -106, -104, -102, -100, -98, -96, -94, -92, -90,   // 208-223 //
    -88, -85, -83, -81, -78, -76, -73, -71, -68, -65, -63, -60, -57, -54, -51, -48,   // 224-239 //
    -46, -43, -40, -37, -34, -31, -28, -24, -21, -18, -15, -12, -9, -6, -3, 0   // 240-255 //
};

// amplitude-1 quake (X, Y) offset pairs, one per quake step
UCHAR quake_tbl1[32] =
{
    0, 1, 0, 0, 0, 0, 0, 1, 1, 1, 0, 0, 0, 1, 0, 0,   // 0-15 //
    0, 0, 0, 0, 0, 1, 0, 1, 0, 0, 0, 0, 1, 1, 0, 0   // 16-31 //
};

// amplitude-2 quake (X, Y) offset pairs, one per quake step
UCHAR quake_tbl2[32] =
{
    0, 2, 0, 0, 0, 2, 0, 3, 1, 0, 0, 1, 0, 2, 0, 0,   // 0-15 //
    0, 2, 0, 0, 2, 1, 0, 2, 0, 2, 0, 0, 1, 1, 0, 2   // 16-31 //
};

static LONG sinpuku = 64;  // Scr_rasta: divisor for sin_tbl
static LONG hacho = 2;     // Scr_rasta: phase step per line
static LONG speed = 2;     // Scr_rasta: phase advance per call
static LONG mode = 0;      // not used

VOID Scr_effect(VOID)
{
    ULONG Amp; // 1 small, 2 large

    if (StatFlag(STAT_QUAKE_SMALL))
    {
        Amp = 1;
    }
    else if (StatFlag(STAT_QUAKE_LARGE))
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
    LONG i;    // scanline, 0-239
    LONG D1;   // X offset from the quake table
    LONG D2;   // Y offset from the quake table
    LONG Ofs;  // Y draw offset of the current buffer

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

    if (StatFlag(STAT_QUAKE_RASTA))
    {
        Scr_rasta(D1, D2);
        return;
    }

    Ofs = Main.pDb->Draw.ofs[1];

    line_mode_set(0, OT0_BACK);

    i = 0;
    do
    {
        line_trans(i, -D1, D2, Ofs);

        i++;
    } while (i != SCREEN_Y);

    line_scr_end();
}

VOID Scr_rasta(ULONG Amp_x, ULONG Amp_y)
{
    LONG i;   // scanline, 0-239
    ULONG D0; // running index into sin_tbl
    LONG Ofs; // Y draw offset of the current buffer

    Line.Line_ctr0 += speed;
    D0 = Line.Line_ctr0;
    Ofs = ((Main.pDb)->Draw).ofs[1];
    line_mode_set(0, OT0_BACK);
    i = 0;
    do
    {
        D0 = (D0 + hacho) & 0xFF;
        line_trans(i, -Amp_x, (LONG)sin_tbl[D0] / sinpuku + Amp_y, (LONG)Ofs);
        i++;
    } while (i != SCREEN_Y);
    line_scr_end();
}

VOID line_trans(LONG Line_no, LONG Slide_ofs, LONG Copy_ofs, LONG Draw_ofs)
{
    register DR_MOVE* pMove;  // move primitive of this scanline
    RECT Rect;                // source rectangle of the one-line copy
    register ULONG D0;        // destination Y in VRAM
    register ULONG Id;        // current draw buffer
    register LONG D1;         // source line after the copy offset
    register LINE_SCR* pLine; // alias of Line

    if ((Slide_ofs | Copy_ofs) != 0 && Slide_ofs <= 0)
    {
        pLine = &Line;
        D0 = Line_no + Draw_ofs;
        Id = G.Cbuf_id;

        pMove = &Line.Line_move[Id][Line_no];

        Rect.x = -Slide_ofs;
        Rect.w = Slide_ofs + SCREEN_X;
        Rect.h = 1;

        D1 = Line_no + Copy_ofs;
        if (D1 >= SCREEN_Y)
        {
            Rect.y = Draw_ofs + (SCREEN_Y - 1);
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
    LINE_SCR* pLine; // alias of Line
    GLOBAL* pG;      // alias of G
    ULONG* pOt;      // ordering table slot the chain hangs from
    ULONG* pNull;    // empty primitive that heads the chain
    ULONG Id;        // current draw buffer

    pG = &G;
    pLine = &Line;
    Id = G.Cbuf_id;
    // no default case: pOt is left unset for Ot_no above 2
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
