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

#include "PL\PL_BE.H"
#include "TYPES.H"
#include "VIDEO.H"
#include <INLINE_C.H>
#include <LIBGPU.H>
#include <LIBGS.H>
#include <LIBGTE.H>
#include <MEMORY.H>
#include "DIESPR.H"
#include "CD.H"
#include "DIEDEMO.H"
#include "MAIN.H"
#include "ROOM.H"
#include "SND.H"
#include "SUB.H"
#include "FILE\FILECODE.H"
#include "FLAG\FLAG_STATUS.H"
#include "FLAG\FLAG_SYSTEM.H"
#include "MEM_MAP.H"
#include "PL\PL_ID.H"

RCUT Camera = { 0, FOCAL_LEN(208.469), { 240, 1008, 88 }, { 240, -792, 88 }, 0 }; // death-demo camera, View_p / View_r go to Set_view

// state handlers, indexed by pDiespr->Rno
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

#define DIE_SPR_GRID_VERTS      17      // grid vertices per side
#define DIE_SPR_GRID_QUADS      16      // grid quads per side
#define DIE_SPR_MAIN_END_FRAMES 48      // frames after Move_start that end the drop state

#define DIE_ERASE_WAVE_BIAS     0x29F   // Die_spr_move_erase: added to the wave quotient
#define DIE_ERASE_LAST_FRAME    200     // Die_spr_move_erase: Ctr above this advances Rno

VOID Die_spr_init(VOID)
{
    SetTexturePage(21, 31);
    Mapping_tim(DIE_FILE_BUF);
    pDiespr = (DIESPR*)DIE_SPR_WORK;
    pDiespr->Rno = 0;
    pDiespr->Ctr2 = 0;
    Die_spr_move_init();
    if (!SysFlag(SYS_JAPAN_VER))
    {
        Die_blood_move_init();
    }
}

VOID Die_spr_move(VOID)
{
    Set_view(Camera.View_p, Camera.View_r);
    SetGeomScreen(PROJ_DEF);
    gte_SetRotMatrix((MATRIX*)&GsWSMATRIX);
    gte_SetTransMatrix((MATRIX*)&GsWSMATRIX);
    (*pDie_spr_tbl[pDiespr->Rno])();
    if (SysFlag(SYS_DIE_BLOOD))
    {
        Die_blood_move_main();
    }
}

VOID Die_spr_move_init(VOID)
{
    SHORT Ctr1;         // grid column (x)
    SHORT Ctr2;         // grid row (z)
    SHORT Ctr3;         // buffer pass: builds Pgt4[Ctr3]; pass 1 also sets Pos[] and Dist[]
    SHORT Wx;           // texture u origin of the quad
    SHORT Wy;           // texture v origin of the row
    UCHAR Tx;           // quad texture width (narrower on the last column)
    UCHAR Ty;           // quad texture height (narrower on the last row)
    POLY_GT4* pPgt4;    // next quad slot of Pgt4[Ctr3]
    SHORT Dx;           // vertex x distance from 0xF0
    SHORT Dz;           // vertex vz, then its z distance from 0x58
    SHORT Dist;         // distance from (0xF0, 0x58)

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
                    // Ctr1 << 12 is whole turns, so every column adds 8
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
    pDiespr->Move_start = SysFlag(SYS_DIE_BLOOD) ? 0x34 : 0x16;
}

VOID Die_blood_move_init(VOID)
{
    SHORT Ctr1;         // grid column
    SHORT Ctr2;         // grid row
    SHORT Ctr3;         // display buffer (0/1)
    SHORT Ctr4;         // blood group (0-2)
    UCHAR Tx;           // quad texture width (narrower on the last column)
    UCHAR Ty;           // quad texture height (narrower on the last row)
    SHORT Wx;           // texture u origin of the quad
    SHORT Wy;           // texture v origin of the row
    POLY_FT4* pBlood;   // next quad slot of Blood[Ctr4][Ctr3]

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
                    *(ULONG*)&pBlood->r0 = FT4_CODE;
                    // ternaries, not an assign followed by an override
                    Tx = (Ctr1 == 7) ? 0x1F : 0x20;
                    Ty = (Ctr2 == 15) ? 7 : 8;
                    // stores in u0, v0, u1, v1, u2, v2, u3, v3 order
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
    SVECTOR V[4];       // corners of the current quad
    SHORT Row;          // grid row
    SHORT Col;          // grid column
    SHORT r0;           // frames since Move_start; only feeds the vz offsets that have no effect
    LONG v;             // red value before clamping
    UCHAR b;            // clamped red value, written to both buffers
    POLY_GT4* pPgt4;    // quad slot in the buffer being drawn
    POLY_GT4* pPgt4_u;  // matching quad slot in the other buffer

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
        // Addpos steps down by 1, stopping at 0
        pDiespr->Addpos = (pDiespr->Addpos != 0) ? (pDiespr->Addpos - 1) : 0;
    }

    pPgt4 = &pDiespr->Pgt4[G.Cbuf_id][0];
    pPgt4_u = &pDiespr->Pgt4[G.Cbuf_id ^ 1][0];
    for (Row = 0; Row < DIE_SPR_GRID_QUADS; Row++)
    {
        for (Col = 0; Col < DIE_SPR_GRID_QUADS; Col++)
        {
            // corners: Pos[Col][Row], [Col + 1][Row], [Col][Row + 1], [Col + 1][Row + 1]
            V[0] = (&pDiespr->Pos[Col][0])[Row];
            V[1] = (&pDiespr->Pos[Col + 1][0])[Row];
            V[2] = (&pDiespr->Pos[Col][0])[Row + 1];
            V[3] = (&pDiespr->Pos[Col + 1][0])[Row + 1];

            gte_ldv3(&V[0], &V[1], &V[2]);
            gte_rtpt();
            // the vz offsets below change V[] after the GTE loads, so they have no effect
            r0 = (SHORT)(pDiespr->Ctr - pDiespr->Move_start);
            gte_stsxy3((LONG*)&pPgt4->x0, (LONG*)&pPgt4->x1, (LONG*)&pPgt4->x2);
            gte_ldv0(&V[3]);
            gte_rtps();
            gte_stsxy((LONG*)&pPgt4->x3);

            V[0].vz += (r0 * Row) >> 1;
            V[1].vz += (r0 * Row) >> 1;
            V[2].vz += (r0 * (Row + 1)) >> 1;
            V[3].vz += (r0 * (Row + 1)) >> 1;

            // each vertex red rises by (255 - Dist) / 28, capped at 250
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

            AddPrim(G.pOt0 + OT_DIE_SPR, pPgt4);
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
    SHORT Ctr3;         // row index of the row-12 ripple
    INT Rv;             // random bit added to vz in the row-12 ripple
    SVECTOR p0;         // quad corner (Ctr1, Ctr2)
    SVECTOR p1;         // quad corner (Ctr1 + 1, Ctr2)
    SVECTOR p2;         // quad corner (Ctr1, Ctr2 + 1)
    SVECTOR p3;         // quad corner (Ctr1 + 1, Ctr2 + 1)
    POLY_GT4* pPgt4;    // next quad slot of Pgt4[Cbuf_id]

    pPgt4 = pDiespr->Pgt4[G.Cbuf_id];

    // row 15 (odd columns): Pos[Col][15].vz += Rnd() & 1. Row 12 (even columns, odd Ctr):
    // Pos[Col][12..16].vz += Rnd() & 1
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

    // project the 256 quads of Pgt4[Cbuf_id] and add them to G.pOt0 + OT_DIE_SPR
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
            AddPrim(G.pOt0 + OT_DIE_SPR, pPgt4);
            pPgt4++;
        }
    }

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
    LONG Dist;          // distance of the current vertex
    LONG Tvy;           // wave height added to the vertex vy
    LONG Rgb;           // red value after darkening, before clamping
    LONG Sub;           // amount subtracted from the red value
    UCHAR b;            // red value clamped at 0
    SVECTOR p0;         // quad corner (Ctr1, Ctr2)
    SVECTOR p1;         // quad corner (Ctr1 + 1, Ctr2)
    SVECTOR p2;         // quad corner (Ctr1, Ctr2 + 1)
    SVECTOR p3;         // quad corner (Ctr1 + 1, Ctr2 + 1)
    POLY_GT4* pPgt4;    // next quad slot of the current buffer

    // vy = (rsin(Dist * 0x40 - Ctr * 0x80) >> 6) * Ctr / (Dist * 20 / 255 + 80) + 0x29F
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

            // red drops by (255 - Dist) >> 5, clamped at 0; Dist above 255 (corners of row 16)
            // gives -1, which raises red without an upper clamp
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

            AddPrim(G.pOt0 + OT_DIE_SPR, pPgt4);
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
    SHORT Ctr;          // progress percent: 100 - Ctr2
    SHORT Ctr1;         // grid column, step 2
    SHORT Ctr2;         // grid row
    SHORT Ctr3;         // blood group (0-2)
    LONG Tvy;           // vy of the four vertices
    SVECTOR p0;         // quad corner (Ctr1, Ctr2)
    SVECTOR p1;         // quad corner (Ctr1 + 2, Ctr2)
    SVECTOR p2;         // quad corner (Ctr1, Ctr2 + 1)
    SVECTOR p3;         // quad corner (Ctr1 + 2, Ctr2 + 1)
    POLY_FT4* pBlood;   // next blood quad of the current group and buffer
    LONG Amp;           // ripple amplitude from two rcos terms

    Ctr = (SHORT)(100 - pDiespr->Ctr2);
    if ((SsVabTransCompleted(0) != 0) && (Ctr == 100))
    {
        SoundEffect(SE_BANK_CORE, SOUND_CORE_DIE, SE_2D, NULL);
    }

    if (!SysFlag(SYS_JAPAN_VER))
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
                            // keep the (a + ONE) + b grouping
                            Amp = (rcos(Ctr3 * 0x10000 + Ctr1 * 0x40) + ONE)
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
                        AddPrim(G.pOt0 + OT_BLOOD, pBlood);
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
    UCHAR die_type;     // sprite set: the player Id, or 0x0E / 0x0F for the sub-player

    die_type = G.Player.Id;
    if (!SysFlag(SYS_DIE_BLOOD) && StatFlag(STAT_SUB_PLAYER) && (G.pEnemy[1]->Routine_0 == PL_R0_DIE))
    {
        Diedemo.Free2 = 1;
        die_type = PLD_0E;
        if ((G.pEnemy[1]->Id & 4) != 0)
        {
            die_type = PLD_0F;
        }
    }

    // case 0x00 and default stay separate arms: merging them changes the order of the
    // DIED0x.DIE string literals
    switch (die_type)
    {
    case PLD_00:
        Cd_read(DIED00_DIE, DIE_FILE_BUF, CD_READ_TASK, (UCHAR*)"DIED00.DIE");
        break;
    case PLD_01:
    case PLD_03:
    case PLD_05:
    case PLD_07:
    case PLD_09:
        Cd_read(DIED01_DIE, DIE_FILE_BUF, CD_READ_TASK, (UCHAR*)"DIED01.DIE");
        break;
    case PLD_0E:
        Cd_read(DIED0E_DIE, DIE_FILE_BUF, CD_READ_TASK, (UCHAR*)"DIED0E.DIE");
        break;
    case PLD_0F:
        Cd_read(DIED0F_DIE, DIE_FILE_BUF, CD_READ_TASK, (UCHAR*)"DIED0F.DIE");
        break;
    case PLD_0C:
        Cd_read(DIED0C_DIE, DIE_FILE_BUF, CD_READ_TASK, (UCHAR*)"DIED0C.DIE");
        break;
    case PLD_0D:
        Cd_read(DIED0D_DIE, DIE_FILE_BUF, CD_READ_TASK, (UCHAR*)"DIED0D.DIE");
        break;
    case PLD_0B:
        Cd_read(DIED0B_DIE, DIE_FILE_BUF, CD_READ_TASK, (UCHAR*)"DIED0B.DIE");
        break;
    default:
        Cd_read(DIED00_DIE, DIE_FILE_BUF, CD_READ_TASK, (UCHAR*)"DIED00.DIE");
        break;
    }
}

VOID Die_snd_trans(ULONG Size)
{
    CHAR* pVab_id4;     // Vab_id slot of SE_BANK_CORE

    memcpy(ARMS_EDT_BUF, DIE_VH_SRC, Size);
    pVab_id4 = &Vab_id[SE_BANK_CORE];
    pVh_tbl[SE_BANK_CORE] = (ULONG*)(ARMS_EDT_BUF + EDT_VAB_OFS(ARMS_EDT_BUF, Size));
    if (-1 < (SCHAR)*pVab_id4)
    {
        SsVabClose((SHORT)(SCHAR)*pVab_id4);
        *(SCHAR*)pVab_id4 = -1;
    }
    // stored after the SsVabClose block, not before it
    pEdt_adr[SE_BANK_CORE] = (EDT_TABLE_WORK*)ARMS_EDT_BUF;
    do
    {
        Vab_id[SE_BANK_CORE] = SsVabOpenHeadSticky((UCHAR*)pVh_tbl[SE_BANK_CORE], SE_BANK_CORE, 0x1020);
    } while ((SCHAR)Vab_id[SE_BANK_CORE] == -1);
    SsVabTransBody(DIE_VB_BUF, (SHORT)(SCHAR)Vab_id[SE_BANK_CORE]);
}
