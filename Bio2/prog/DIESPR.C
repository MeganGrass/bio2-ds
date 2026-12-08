/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\DIESPR.C
 */

#include "DEF\TYPES.H"
#include <INLINE_C.H>
#include <LIBGPU.H>
#include <LIBGS.H>
#include <LIBGTE.H>
#include <MEMORY.H>
#include "DIESPR.H"
#include "CD.H"
#include "DIEDEMO.H"
#include "MAIN.H"
#include "SND.H"
#include "SUB.H"
#include "DEF\FILECODE.H"
#include "DEF\FLAG.H"
#include "DEF\MEM_MAP.H"

RCUT Camera = { 0, 0x683C, { 240, 1008, 88 }, { 240, -792, 88 }, 0 }; // Die_spr_move passes View_p/View_r to Set_view

// sprite state dispatch table, indexed by pDiespr->Rno
static VOID (*pDie_spr_tbl[4])(VOID) =
{
    Die_spr_move_main,   // state 0 //
    Die_spr_move_hold,   // state 1 //
    Die_spr_move_erase,  // state 2 //
    Die_spr_move_end,    // state 3 //
};

#ifdef LOCALE_JA_JP
// initialised bytes no code reads
#ifdef DISC2
UCHAR Diespr_unused_data[4] = { 0x00, 0x00, 0x00, 0x00 };
#else
UCHAR Diespr_unused_data[4] = { 0xC8, 0x0B, 0x10, 0x38 };
#endif
#endif

DIESPR* pDiespr; // sprite work, set to DIE_SPR_WORK by Die_spr_init

#define DIE_SPR_GRID_VERTS 17
#define DIE_SPR_GRID_QUADS 16
#define DIE_SPR_MAIN_END_FRAMES 48

#define DIE_ERASE_WAVE_BIAS 0x29F // added to the wave quotient
#define DIE_ERASE_LAST_FRAME 200  // Ctr above this advances Rno

VOID Die_spr_init(VOID)
{
    Set_Ctpage(21, 31);
    Mapping_tim(DIE_FILE_BUF);
    pDiespr = (DIESPR*)DIE_SPR_WORK;
    pDiespr->Rno = 0;
    pDiespr->Ctr2 = 0;
    Die_spr_move_init();
    if ((G.System_flg & SYS_ALT_DEATH_FX) == 0)
    {
        Die_blood_move_init();
    }
}

VOID Die_spr_move(VOID)
{
    Set_view(Camera.View_p, Camera.View_r);
    SetGeomScreen(0xD0);
    gte_SetRotMatrix((MATRIX*)&GsWSMATRIX);
    gte_SetTransMatrix((MATRIX*)&GsWSMATRIX);
    (*pDie_spr_tbl[pDiespr->Rno])();
    if ((G.System_flg & SYS_DIE_BLOOD) != 0)
    {
        Die_blood_move_main();
    }
}

VOID Die_spr_move_init(VOID)
{
    SHORT Ctr1;         // grid column (x)
    SHORT Ctr2;         // grid row (z)
    SHORT Ctr3;         // outer pass, builds the quads of Pgt4[Ctr3]; pass 1 also sets Pos[]/Dist[]
    SHORT Wx;           // accumulated texture u origin for this quad
    SHORT Wy;           // accumulated texture v origin for this row
    UCHAR Tx;           // this quad's texture width (narrower on the last column)
    UCHAR Ty;           // this quad's texture height (narrower on the last row)
    POLY_GT4* pPgt4;    // next quad slot in pDiespr->Pgt4[Ctr3]
    SHORT Dx;           // grid vertex's x distance from 0xF0
    SHORT Dz;           // vertex vz, then its z distance from 0x58
    SHORT Dist;         // distance from point (0xF0, 0x58), stored for the colour changes

    for (Ctr3 = 0; Ctr3 < 2; Ctr3++)
    {
        pPgt4 = &pDiespr->Pgt4[Ctr3][0];
        Wy = 0;
        for (Ctr2 = 0; Ctr2 < 17; Ctr2++)
        {
            Wx = 0;
            for (Ctr1 = 0; Ctr1 < 17; Ctr1++)
            {
                if (Ctr3 != 0)
                {
                    pDiespr->Pos[Ctr1][Ctr2].vx = Ctr1 * 0x1E;
                    pDiespr->Pos[Ctr1][Ctr2].vz = Ctr2 * 11;
                    // Ctr1 << 12 is a whole number of turns, so every column adds the same 8
                    Dz = (pDiespr->Pos[Ctr1][Ctr2].vz += rcos(Ctr1 << 12) >> 9);
                    pDiespr->Pos[Ctr1][Ctr2].vy = 0x212;
                    Dx = 0xF0 - Ctr1 * 0x1E;
                    Dz = 0x58 - Dz;
                    Dist = SquareRoot0(Dx * Dx + Dz * Dz);
                    pDiespr->Dist[Ctr1][Ctr2] = Dist;
                }
                if ((Ctr2 != 0x10) && (Ctr1 != 0x10))
                {
                    SetPolyGT4(pPgt4);
                    pPgt4->tpage = 0xB5;
                    pPgt4->clut = 0x7FC0;
                    *(ULONG*)&pPgt4->r0 = 0x3E202020;
                    *(ULONG*)&pPgt4->r1 = 0x3E202020;
                    *(ULONG*)&pPgt4->r2 = 0x3E202020;
                    *(ULONG*)&pPgt4->r3 = 0x3E202020;
                    Tx = (Ctr1 == 0xF) ? 0x0F : 0x10;
                    Ty = (Ctr2 == 0xF) ? 0x03 : 0x04;
                    pPgt4->u0 = Wx;
                    pPgt4->v0 = Wy;
                    pPgt4->u1 = Tx + Wx;
                    pPgt4->v1 = Wy;
                    pPgt4->u2 = Wx;
                    pPgt4->v2 = Wy + Ty;
                    pPgt4->u3 = Tx + Wx;
                    pPgt4->v3 = Wy + Ty;
                    pPgt4++;
                    Wx += 0x10;
                }
            }
            Wy += 4;
        }
    }

    pDiespr->Ctr = 0;
    pDiespr->Free = 0;
    pDiespr->Addpos = 0x0F;
    pDiespr->Addctr = 1;
    pDiespr->Move_start = (G.System_flg & SYS_DIE_BLOOD) ? 0x34 : 0x16;
}

VOID Die_blood_move_init(VOID)
{
    SHORT Ctr1;         // grid column
    SHORT Ctr2;         // grid row
    SHORT Ctr3;         // display-buffer id (0/1), selects pDiespr->Blood[Ctr4][Ctr3]
    SHORT Ctr4;         // blood group (0-2)
    UCHAR Tx;           // this quad's texture width (narrower on the last column)
    UCHAR Ty;           // this quad's texture height (narrower on the last row)
    SHORT Wx;           // accumulated texture u origin for this quad
    SHORT Wy;           // accumulated texture v origin for this row
    POLY_FT4* pBlood;   // next quad slot in pDiespr->Blood[Ctr4][Ctr3]

    for (Ctr4 = 0; Ctr4 < 3; Ctr4++)
    {
        for (Ctr3 = 0; Ctr3 < 2; Ctr3++)
        {
            Wy = 0x40;
            pBlood = &pDiespr->Blood[Ctr4][Ctr3][0][0];
            for (Ctr2 = 0; Ctr2 < 16; Ctr2++)
            {
                Wx = 0;
                for (Ctr1 = 0; Ctr1 < 8; Ctr1++)
                {
                    SetPolyFT4(pBlood);
                    pBlood->tpage = 0x95;
                    pBlood->clut = 0x7FC0;
                    *(ULONG*)&pBlood->r0 = 0x2C000000;
                    // literal ternaries, not an assign-then-conditionally-override pair of ifs
                    Tx = (Ctr1 == 7) ? 0x1F : 0x20;
                    Ty = (Ctr2 == 15) ? 7 : 8;
                    // strict u0,v0,u1,v1,u2,v2,u3,v3 order
                    pBlood->u0 = Wx;
                    pBlood->v0 = Wy;
                    pBlood->u1 = Tx + Wx;
                    pBlood->v1 = Wy;
                    pBlood->u2 = Wx;
                    pBlood->v2 = Wy + Ty;
                    pBlood->u3 = Tx + Wx;
                    pBlood->v3 = Wy + Ty;
                    pBlood++;
                    Wx += 0x20;
                }
                Wy += 8;
            }
        }
    }
}

VOID Die_spr_move_main(VOID)
{
    SVECTOR V[4];       // current quad's four corner vectors
    SHORT Row;          // grid row
    SHORT Col;          // grid column
    SHORT r0;           // frames since Move_start; used only by the unread vz offsets below
    LONG v;             // blended red-channel value, before clamping into b
    UCHAR b;            // clamped red-channel value written to both buffers' quads
    POLY_GT4* pPgt4;    // this frame's quad slot, in the buffer being drawn
    POLY_GT4* pPgt4_u;  // the other display buffer's matching quad slot, updated in step

    pDiespr->Ctr++;
    if ((SHORT)pDiespr->Ctr < (SHORT)pDiespr->Move_start)
    {
        return;
    }

    for (Row = 0; Row < DIE_SPR_GRID_VERTS; Row++)
    {
        for (Col = 0; Col < DIE_SPR_GRID_VERTS; Col++)
        {
            if (pDiespr->Addpos != 0)
            {
                pDiespr->Pos[Col][Row].vy += pDiespr->Addpos;
            }
        }
    }

    if (--pDiespr->Addctr == 0)
    {
        switch (pDiespr->Addpos)
        {
        case 4:
            pDiespr->Addctr = 3;
            break;
        case 3:
            pDiespr->Addctr = 5;
            break;
        case 2:
            pDiespr->Addctr = 8;
            break;
        default:
            pDiespr->Addctr = 1;
            break;
        }
        // Addpos steps down to 0
        pDiespr->Addpos = (pDiespr->Addpos != 0) ? (pDiespr->Addpos - 1) : 0;
    }

    pPgt4 = &pDiespr->Pgt4[G.Cbuf_id][0];
    pPgt4_u = &pDiespr->Pgt4[G.Cbuf_id ^ 1][0];
    for (Row = 0; Row < DIE_SPR_GRID_QUADS; Row++)
    {
        for (Col = 0; Col < DIE_SPR_GRID_QUADS; Col++)
        {
            // quad corners: V[0]=Pos[Col][Row], V[1]=Pos[Col+1][Row],
            // V[2]=Pos[Col][Row+1], V[3]=Pos[Col+1][Row+1]
            V[0] = (&pDiespr->Pos[Col][0])[Row];
            V[1] = (&pDiespr->Pos[Col + 1][0])[Row];
            V[2] = (&pDiespr->Pos[Col][0])[Row + 1];
            V[3] = (&pDiespr->Pos[Col + 1][0])[Row + 1];

            gte_ldv3(&V[0], &V[1], &V[2]);
            gte_rtpt();
            // r0 = frames since Move_start. The vz offsets it scales change only the local V[]
            // copies after all four corners are loaded into the GTE, so they have no effect
            r0 = (SHORT)(pDiespr->Ctr - pDiespr->Move_start);
            gte_stsxy3((LONG*)&pPgt4->x0, (LONG*)&pPgt4->x1, (LONG*)&pPgt4->x2);
            gte_ldv0(&V[3]);
            gte_rtps();
            gte_stsxy((LONG*)&pPgt4->x3);

            V[0].vz += (r0 * Row) >> 1;
            V[1].vz += (r0 * Row) >> 1;
            V[2].vz += (r0 * (Row + 1)) >> 1;
            V[3].vz += (r0 * (Row + 1)) >> 1;

            // each vertex red value is written to the current and the other buffer
            v = (255 - pDiespr->Dist[Col][Row]) / 28 + pPgt4->r0;
            b = (UCHAR)v;
            if ((SHORT)v > 250)
            {
                b = 250;
            }
            pPgt4->r0 = b;
            pPgt4_u->r0 = b;
            v = (255 - pDiespr->Dist[Col + 1][Row]) / 28 + pPgt4->r1;
            b = (UCHAR)v;
            if ((SHORT)v > 250)
            {
                b = 250;
            }
            pPgt4->r1 = b;
            pPgt4_u->r1 = b;
            v = (255 - pDiespr->Dist[Col][Row + 1]) / 28 + pPgt4->r2;
            b = (UCHAR)v;
            if ((SHORT)v > 250)
            {
                b = 250;
            }
            pPgt4->r2 = b;
            pPgt4_u->r2 = b;
            v = (255 - pDiespr->Dist[Col + 1][Row + 1]) / 28 + pPgt4->r3;
            b = (UCHAR)v;
            if ((SHORT)v > 250)
            {
                b = 250;
            }
            pPgt4->r3 = b;
            pPgt4_u->r3 = b;

            AddPrim(G.pOt0 + 5, pPgt4);
            pPgt4++;
            pPgt4_u++;
        }
    }

    if ((SHORT)pDiespr->Ctr > (SHORT)pDiespr->Move_start + DIE_SPR_MAIN_END_FRAMES)
    {
        pDiespr->Ctr = 0;
        pDiespr->Rno++;
    }
}

VOID Die_spr_move_hold(VOID)
{
    SHORT Ctr1;         // grid column
    SHORT Ctr2;         // grid row
    SHORT Ctr3;         // inner row extension index, used only for the row-12 ripple
    INT Rv;             // random bit added to a vertex vz in the row-12 ripple
    SVECTOR p0;     // current quad's corner 0
    SVECTOR p1;     // current quad's corner 1
    SVECTOR p2;     // current quad's corner 2
    SVECTOR p3;     // current quad's corner 3
    POLY_GT4* pPgt4;    // next quad slot in pDiespr->Pgt4[Cbuf_id]

    pPgt4 = pDiespr->Pgt4[G.Cbuf_id];

    // row 15 (odd Col) gets vz += Rnd()&1 at Pos[Col][15]. Row 12 (even Col)
    // gets vz += Rnd()&1 at Pos[Col][12..16] when Ctr is odd
    for (Ctr2 = 0; Ctr2 < 17; Ctr2++)
    {
        for (Ctr1 = 0; Ctr1 < 17; Ctr1++)
        {
            if ((Ctr2 == 15) && ((Ctr1 & 1) != 0))
            {
                pDiespr->Pos[Ctr1][Ctr2].vz += (Rnd() & 1);
            }
            if ((Ctr2 == 12) && ((Ctr1 & 1) == 0) && ((pDiespr->Ctr & 1) != 0))
            {
                for (Ctr3 = Ctr2; Ctr3 < 17; Ctr3++)
                {
                    Rv = Rnd() & 1;
                    pDiespr->Pos[Ctr1][Ctr3].vz += Rv;
                }
            }
        }
    }

    // projects each quad of Pgt4[Cbuf_id] (256 quads), then adds it to G.pOt0+5
    for (Ctr2 = 0; Ctr2 < 16; Ctr2++)
    {
        for (Ctr1 = 0; Ctr1 < 16; Ctr1++)
        {
            p0 = (&pDiespr->Pos[Ctr1][0])[Ctr2];
            p1 = (&pDiespr->Pos[Ctr1 + 1][0])[Ctr2];
            p2 = (&pDiespr->Pos[Ctr1][0])[Ctr2 + 1];
            p3 = (&pDiespr->Pos[Ctr1 + 1][0])[Ctr2 + 1];

            gte_ldv3(&p0, &p1, &p2);
            gte_rtpt();
            gte_stsxy3((LONG*)&pPgt4->x0, (LONG*)&pPgt4->x1, (LONG*)&pPgt4->x2);
            gte_ldv0(&p3);
            gte_rtps();
            gte_stsxy((LONG*)&pPgt4->x3);
            AddPrim(G.pOt0 + 5, pPgt4);
            pPgt4++;
        }
    }

    // Ctr counts frames; at 61 it resets and Rno advances to the next state
    pDiespr->Ctr++;
    if ((SHORT)pDiespr->Ctr >= 61)
    {
        pDiespr->Ctr = 0;
        pDiespr->Rno++;
    }
}

VOID Die_spr_move_erase(VOID)
{
    SHORT Ctr1;         // grid column
    SHORT Ctr2;         // grid row
    LONG Dist;          // grid distance value of the current vertex
    LONG Tvy;           // wave height added to the vertex vy
    LONG Rgb;           // vertex red value after darkening, before clamping
    LONG Sub;           // amount subtracted from the vertex red value
    UCHAR b;            // clamped vertex red value
    SVECTOR p0;         // grid vertex (column, row) of the current quad
    SVECTOR p1;         // grid vertex (column + 1, row)
    SVECTOR p2;         // grid vertex (column, row + 1)
    SVECTOR p3;         // grid vertex (column + 1, row + 1)
    POLY_GT4* pPgt4;    // next quad primitive of the current buffer

    // wave height: vy = (rsin(Dist*0x40 + Ctr*-0x80) >> 6) * Ctr /
    // (Dist*0x14/0xFF + 0x50) + 0x29F
    for (Ctr2 = 0; Ctr2 < 17; Ctr2++)
    {
        for (Ctr1 = 0; Ctr1 < 17; Ctr1++)
        {
            pDiespr->Pos[Ctr1][Ctr2].vy = 0;
            Dist = pDiespr->Dist[Ctr1][Ctr2];
            Tvy = rsin((Dist * 0x40) + ((SHORT)pDiespr->Ctr * -0x80)) >> 6;
            Tvy *= (SHORT)pDiespr->Ctr;
            Tvy /= (Dist * 20 / 255) + 80;
            Tvy += DIE_ERASE_WAVE_BIAS;
            pDiespr->Pos[Ctr1][Ctr2].vy += Tvy;
        }
    }

    pPgt4 = &pDiespr->Pgt4[G.Cbuf_id][0];
    for (Ctr2 = 0; Ctr2 < 16; Ctr2++)
    {
        for (Ctr1 = 0; Ctr1 < 16; Ctr1++)
        {
            p0 = (&pDiespr->Pos[Ctr1][0])[Ctr2];
            p1 = (&pDiespr->Pos[Ctr1 + 1][0])[Ctr2];
            p2 = (&pDiespr->Pos[Ctr1][0])[Ctr2 + 1];
            p3 = (&pDiespr->Pos[Ctr1 + 1][0])[Ctr2 + 1];

            gte_ldv3(&p0, &p1, &p2);
            gte_rtpt();
            gte_stsxy3((LONG*)&pPgt4->x0, (LONG*)&pPgt4->x1, (LONG*)&pPgt4->x2);
            gte_ldv0(&p3);
            gte_rtps();
            gte_stsxy((LONG*)&pPgt4->x3);

            // darken each vertex red value by (255 - Dist) >> 5, clamped at 0. Dist above 255
            // (the two far corners of row 16) gives -1, which raises red, with no upper clamp
            Sub = (255 - pDiespr->Dist[Ctr1][Ctr2]) >> 5;
            Rgb = pPgt4->r0 - Sub;
            b = (UCHAR)Rgb;
            if (Rgb < 0)
            {
                b = 0;
            }
            pPgt4->r0 = b;
            Sub = (255 - pDiespr->Dist[Ctr1 + 1][Ctr2]) >> 5;
            Rgb = pPgt4->r1 - Sub;
            b = (UCHAR)Rgb;
            if (Rgb < 0)
            {
                b = 0;
            }
            pPgt4->r1 = b;
            Sub = (255 - pDiespr->Dist[Ctr1][Ctr2 + 1]) >> 5;
            Rgb = pPgt4->r2 - Sub;
            b = (UCHAR)Rgb;
            if (Rgb < 0)
            {
                b = 0;
            }
            pPgt4->r2 = b;
            Sub = (255 - pDiespr->Dist[Ctr1 + 1][Ctr2 + 1]) >> 5;
            Rgb = pPgt4->r3 - Sub;
            b = (UCHAR)Rgb;
            if (Rgb < 0)
            {
                b = 0;
            }
            pPgt4->r3 = b;

            AddPrim(G.pOt0 + 5, pPgt4);
            pPgt4++;
        }
    }

    pDiespr->Ctr++;
    if ((SHORT)pDiespr->Ctr > DIE_ERASE_LAST_FRAME)
    {
        pDiespr->Ctr = 0;
        pDiespr->Rno++;
    }
}

VOID Die_spr_move_end(VOID)
{
    pDiespr->Ctr++;
    if ((SHORT)pDiespr->Ctr >= 181)
    {
        pDiespr->Ctr = 0;
        pDiespr->Rno = 0;
    }
}

VOID Die_blood_move_main(VOID)
{
    SHORT Ctr;    // progress percent: 100 - pDiespr->Ctr2
    SHORT Ctr1;   // column of the 16x16 grid, step 2
    SHORT Ctr2;   // row
    SHORT Ctr3;   // blood group, 0 to 2
    LONG Tvy;     // vy of the four vertices
    SVECTOR p0;         // grid vertex (column, row) of the current blood quad
    SVECTOR p1;         // grid vertex (column + 2, row)
    SVECTOR p2;         // grid vertex (column, row + 1)
    SVECTOR p3;         // grid vertex (column + 2, row + 1)
    POLY_FT4* pBlood;   // next blood quad primitive of the current group and buffer
    LONG Amp;     // wave amplitude from two rcos terms

    Ctr = (SHORT)(100 - pDiespr->Ctr2);
    if ((SsVabTransCompleted(0) != 0) && (Ctr == 100))
    {
        Snd_se_stad(SOUND_CORE_DIE, NULL);
    }

    if ((G.System_flg & SYS_ALT_DEATH_FX) == 0)
    {
        if (Ctr < 0)
        {
            return;
        }
        for (Ctr3 = 0; Ctr3 < 3; Ctr3++)
        {
            pBlood = &pDiespr->Blood[Ctr3][G.Cbuf_id][0][0];
            for (Ctr2 = 0; Ctr2 < 16; Ctr2++)
            {
                for (Ctr1 = 0; Ctr1 < 16; Ctr1 += 2)
                {
                    p0 = (&pDiespr->Pos[Ctr1][0])[Ctr2];
                    p1 = (&pDiespr->Pos[Ctr1 + 2][0])[Ctr2];
                    p2 = (&pDiespr->Pos[Ctr1][0])[Ctr2 + 1];
                    p3 = (&pDiespr->Pos[Ctr1 + 2][0])[Ctr2 + 1];

                    switch (Ctr3)
                    {
                    case 0:
                        if ((SHORT)pDiespr->Ctr2 < 5)
                        {
                            pBlood->r0 = (UCHAR)((SHORT)pDiespr->Ctr2 * 40);
                            Tvy = (SHORT)pDiespr->Ctr2 * (SHORT)pDiespr->Ctr2 * 14 + 360;
                        }
                        else
                        {
                            pBlood->r0 = 200;
                            Tvy = 600;
                        }
                        p0.vx += 90;
                        p1.vx += 90;
                        p2.vx += 90;
                        p3.vx += 90;
                        break;
                    case 1:
                    {
                        // each case keeps its own block-local progress value
                        LONG t1 = (SHORT)(pDiespr->Ctr2 - 4);  // frames since the second blood group started
                        if (t1 >= 0)
                        {
                            if (t1 < 5)
                            {
                                pBlood->r0 = (UCHAR)(t1 * 40);
                                Tvy = t1 * t1 * 14 + 200;
                            }
                            else
                            {
                                pBlood->r0 = 200;
                                Tvy = 440;
                            }
                            p0.vx += 260;
                            p1.vx += 260;
                            p2.vx += 260;
                            p3.vx += 260;
                            p0.vz += -112;
                            p1.vz += -112;
                            p2.vz += -112;
                            p3.vz += -112;
                        }
                        break;
                    }
                    case 2:
                    {
                        LONG t2 = (SHORT)(pDiespr->Ctr2 - 9);  // frames since the third blood group started
                        if (t2 >= 0)
                        {
                            if (t2 < 3)
                            {
                                pBlood->r0 = (UCHAR)(t2 * 40);
                                Tvy = t2 * t2 * 10 + 160;
                            }
                            else
                            {
                                pBlood->r0 = 200;
                                Tvy = 320;
                            }
                            p0.vx += -270;
                            p1.vx += -270;
                            p2.vx += -270;
                            p3.vx += -270;
                            p0.vz += -84;
                            p1.vz += -84;
                            p2.vz += -84;
                            p3.vz += -84;
                        }
                        break;
                    }
                    }

                    if (pBlood->r0 != 0)
                    {
                        p0.vy = (SHORT)Tvy;
                        p1.vy = (SHORT)Tvy;
                        p2.vy = (SHORT)Tvy;
                        p3.vy = (SHORT)Tvy;
                        p0.vz *= 2;
                        p1.vz *= 2;
                        p2.vz *= 2;
                        p3.vz *= 2;

                        if ((SHORT)pDiespr->Ctr2 > 20)
                        {
                            // 0x1000 is added to the first rcos result before the second
                            // is added: keep the (a + 0x1000) + b grouping, not a + (b + 0x1000)
                            Amp = (rcos(Ctr3 * 0x10000 + Ctr1 * 0x40) + 0x1000)
                                + rcos((Ctr3 * 7 + Ctr1) * 0x100);
                            Amp = Amp / 320;
                            Amp *= (SHORT)pDiespr->Ctr2 - 20;
                            switch ((Ctr1 >> 1) & 3)
                            {
                            case 0:
                            case 3:
                                p0.vz += ((Amp * (Ctr2 + 1)) / 40) >> 4;
                                p1.vz += ((Amp * (Ctr2 + 1)) / 40) >> 4;
                                p2.vz += ((Amp * (Ctr2 + 2)) / 40) >> 4;
                                p3.vz += ((Amp * (Ctr2 + 2)) / 40) >> 4;
                                break;
                            case 1:
                                p0.vz += ((Amp * (Ctr2 + 1)) / 40) >> 4;
                                p1.vz += ((Amp * (Ctr2 + 1)) / 40) >> 3;
                                p2.vz += ((Amp * (Ctr2 + 2)) / 40) >> 4;
                                p3.vz += ((Amp * (Ctr2 + 2)) / 40) >> 3;
                                break;
                            case 2:
                                p0.vz += ((Amp * (Ctr2 + 1)) / 40) >> 3;
                                p1.vz += ((Amp * (Ctr2 + 1)) / 40) >> 4;
                                p2.vz += ((Amp * (Ctr2 + 2)) / 40) >> 3;
                                p3.vz += ((Amp * (Ctr2 + 2)) / 40) >> 4;
                                break;
                            }
                            if (Ctr2 == 15)
                            {
                                p2.vz += Amp >> 4;
                                p3.vz += Amp >> 4;
                            }
                        }

                        gte_ldv3(&p0, &p1, &p2);
                        gte_rtpt();
                        gte_stsxy3((LONG*)&pBlood->x0, (LONG*)&pBlood->x1, (LONG*)&pBlood->x2);
                        gte_ldv0(&p3);
                        gte_rtps();

                        if (Ctr < 41)
                        {
                            SetSemiTrans(pBlood, 1);
                            pBlood->r0 = (UCHAR)(Ctr * 6);
                            if (Ctr < 20)
                            {
                                pDiespr->Free = 1;
                                pBlood->tpage = 0xB5;
                                pBlood->r0 = (UCHAR)(Ctr * 3);
                            }
                        }
                        gte_stsxy((LONG*)&pBlood->x3);
                        AddPrim(G.pOt0 + 6, pBlood);
                    }
                    pBlood++;
                }
            }
        }
    }
    pDiespr->Ctr2++;
}

VOID Die_spr_load(VOID)
{
    UCHAR die_type;     // death-demo sprite set id: the player Id, or 0x0E/0x0F for the sub-player

    die_type = G.Player.Id;
    if (((G.System_flg & SYS_DIE_BLOOD) == 0) && ((G.Status_flg & STAT_SUB_PLAYER) != 0) && (G.pEnemy[1]->Routine_0 == 3))
    {
        Diedemo.Free2 = 1;
        die_type = 0x0E;
        if ((G.pEnemy[1]->Id & 4) != 0)
        {
            die_type = 0x0F;
        }
    }

    // case 0x00 and default are separate, duplicated arms (not merged) so
    // the compiler's cross-jump pass still produces the right DIED0x.DIE
    // string literal table order
    switch (die_type)
    {
    case 0x00:
        Cd_read(DIED00_DIE, DIE_FILE_BUF, 1, (UCHAR*)"DIED00.DIE");
        break;
    case 0x01:
    case 0x03:
    case 0x05:
    case 0x07:
    case 0x09:
        Cd_read(DIED01_DIE, DIE_FILE_BUF, 1, (UCHAR*)"DIED01.DIE");
        break;
    case 0x0E:
        Cd_read(DIED0E_DIE, DIE_FILE_BUF, 1, (UCHAR*)"DIED0E.DIE");
        break;
    case 0x0F:
        Cd_read(DIED0F_DIE, DIE_FILE_BUF, 1, (UCHAR*)"DIED0F.DIE");
        break;
    case 0x0C:
        Cd_read(DIED0C_DIE, DIE_FILE_BUF, 1, (UCHAR*)"DIED0C.DIE");
        break;
    case 0x0D:
        Cd_read(DIED0D_DIE, DIE_FILE_BUF, 1, (UCHAR*)"DIED0D.DIE");
        break;
    case 0x0B:
        Cd_read(DIED0B_DIE, DIE_FILE_BUF, 1, (UCHAR*)"DIED0B.DIE");
        break;
    default:
        Cd_read(DIED00_DIE, DIE_FILE_BUF, 1, (UCHAR*)"DIED00.DIE");
        break;
    }
}

VOID Die_snd_trans(ULONG Size)
{
    CHAR* pVab_id4;     // Vab_id slot 4, tested for a loaded VAB

    memcpy(ARMS_EDT_BUF, DIE_VH_SRC, Size);
    pVab_id4 = &Vab_id[SE_BANK_CORE];
    pVh_tbl[SE_BANK_CORE] = (ULONG*)(ARMS_EDT_BUF + EDT_VAB_OFS(ARMS_EDT_BUF, Size));
    if (-1 < (SCHAR)*pVab_id4)
    {
        SsVabClose((SHORT)(SCHAR)*pVab_id4);
        *(SCHAR*)pVab_id4 = -1;
    }
    // pEdt_adr[SE_BANK_CORE] is stored here, after the Vab_id test/SsVabClose block, not before it
    pEdt_adr[SE_BANK_CORE] = (EDT_TABLE_WORK*)ARMS_EDT_BUF;
    do
    {
        Vab_id[SE_BANK_CORE] = SsVabOpenHeadSticky((UCHAR*)pVh_tbl[SE_BANK_CORE], SE_BANK_CORE, 0x1020);
    } while ((SCHAR)Vab_id[SE_BANK_CORE] == -1);
    SsVabTransBody(DIE_VB_BUF, (SHORT)(SCHAR)Vab_id[SE_BANK_CORE]);
}
