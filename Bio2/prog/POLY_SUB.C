/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\POLY_SUB.C
 */

#include "DEF\TYPES.H"
#include "MAIN.H"
#include <ASM.H>
#include <INLINE_C.H>
#include <LIBGPU.H>
#include <LIBGS.H>
#include <LIBGTE.H>
#include <LIBSND.H>
#include "POLY_SUB.H"
#include "EM_SUB.H"
#include "MD_SUB.H"
#include "ESP_R.H"

// base quad used by Set_poly_eff/Sort_poly_eff
SVECTOR Poly_test4[4] =
{
    { -1000, -1000, 0x0000, 0x0000 }, // 0 //
    { 0x03E8, -1000, 0x0000, 0x0000 }, // 1 //
    { -1000, 0x03E8, 0x0000, 0x0000 }, // 2 //
    { 0x03E8, 0x03E8, 0x0000, 0x0000 } // 3 //
};

CHAR ascii_tbl2[20] = "123456789abcdefg"; // 16 characters plus NUL terminator

// 16 entries of 12 bytes; Poly_eff2_init steps 32 entries, running past this array's bounds, but no
// code in the main executable or in any overlay calls it. Move_poly_eff2 only ever touches entry 0.
POLY_EFF2_WORK Poly2_work[16];
POLY_EFF Poly_eff[32];      // 32-slot array; only slot 0 is ever used (see Poly_eff_init/Set_poly_eff/Sort_poly_eff)
POLY_EFF2 Poly_eff2[32];    // 32-slot polygon effect array driven by Poly2_work

// updates a GT4 colour word's RGB bits while preserving its code byte
#define PE_SET_RGB(f, v) (*(ULONG*)&(f) = (*(ULONG*)&(f) & 0xFF000000) | (v))

VOID Poly_eff2_init(VOID)
{
    ULONG i;    // loop counter
    POLY_EFF2* pPe;    // effect slot being initialised
    POLY_EFF2_WORK* pPew;    // matching work slot, advanced in step with pPe

    i = 32;
    pPe = Poly_eff2;
    pPew = Poly2_work;
    do
    {
        pPe->Be_flg = 0;
        SetPolyGT4(&pPe->Prim0[0]);
        SetPolyGT4(&pPe->Prim0[1]);
        SetPolyGT4(&pPe->Prim1[0]);
        SetPolyGT4(&pPe->Prim1[1]);
        pPe->Rgb0 = 0x808080;
        pPe->Rgb1 = 0x808080;
        pPe->Rgb2 = 0x808080;
        pPe->Rgb3 = 0x808080;
        pPe->Rgb4 = 0x808080;
        pPe->Rgb5 = 0x808080;
        pPe++;
        pPew->Be_flg = 0;
        pPew->R0 = 0;
        pPew->R1 = 0;
        pPew->R2 = 0;
        pPew->Timer0 = 0;
        pPew->Timer1 = 0;
        pPew++;
        i--;
    } while (i != 0);
}

VOID Move_poly_eff2(VOID)
{
    UCHAR rnd;    // random byte for the per-segment turn
    LONG dir;    // turn offset (rnd & 0x7F) - 0x40, kept as a full LONG
    ULONG xx;    // segment length along the local X axis (0x226)
    ULONG i;    // loop counter
    POLY_EFF2* pPe;    // effect slot being set up
    POLY_EFF2_WORK* pPew;    // work slot 0, holds the init state
    SVECTOR Psv0;    // segment vector before rotation, (xx, 0, 0)
    SVECTOR Tsv;    // segment vector rotated by the slot's direction
    SVECTOR Psv1;    // running base point, kept in memory across loop iterations
    MATRIX M;    // rotation matrix built from the slot's direction angles
    MATRIX M1;    // unused: reserved only to keep the frame layout

    (VOID)M1;
    i = 8;
    pPe = Poly_eff2;
    pPew = &Poly2_work[0];
    pPew->Be_flg = 1;
    switch ((SCHAR)Poly2_work[0].R0)
    {
    case 0:
        do
        {
            pPe->Be_flg = 1;
            SetSemiTrans(pPe->Prim0, 1);
            SetSemiTrans(&pPe->Prim0[1], 1);
            SetSemiTrans(pPe->Prim1, 1);
            SetSemiTrans(&pPe->Prim1[1], 1);
            pPe->Prim0[0].tpage = GetTPage(2, 0, 0x40, 0xF0);
            pPe->Prim0[0].clut = GetClut(0, 0x1E2);
            pPe->Prim0[1].tpage = GetTPage(2, 0, 0x40, 0);
            pPe->Prim0[1].clut = GetClut(0, 0x1E2);
            pPe->Prim0[0].u0 = 0x20;
            pPe->Prim0[0].v0 = 0x20;
            pPe->Prim0[0].u1 = 0xA0;
            pPe->Prim0[0].v1 = 0x20;
            pPe->Prim0[0].u2 = 0x20;
            pPe->Prim0[0].v2 = 0xA0;
            pPe->Prim0[0].u3 = 0xA0;
            pPe->Prim0[0].v3 = 0xA0;
            pPe->Prim0[1].u0 = 0x20;
            pPe->Prim0[1].v0 = 0x20;
            pPe->Prim0[1].u1 = 0xA0;
            pPe->Prim0[1].v1 = 0x20;
            pPe->Prim0[1].u2 = 0x20;
            pPe->Prim0[1].v2 = 0xA0;
            pPe->Prim0[1].u3 = 0xA0;
            pPe->Prim0[1].v3 = 0xA0;
            pPe->Prim1[0].tpage = GetTPage(2, 0, 0, 0xF0);
            pPe->Prim1[0].clut = GetClut(0, 0x1E2);
            pPe->Prim1[1].tpage = GetTPage(2, 0, 0, 0);
            pPe->Prim1[1].clut = GetClut(0, 0x1E2);
            pPe->Prim1[0].u0 = 0x20;
            pPe->Prim1[0].v0 = 0x20;
            pPe->Prim1[0].u1 = 0xA0;
            pPe->Prim1[0].v1 = 0x20;
            pPe->Prim1[0].u2 = 0x20;
            pPe->Prim1[0].v2 = 0xA0;
            pPe->Prim1[0].u3 = 0xA0;
            pPe->Prim1[0].v3 = 0xA0;
            pPe->Prim1[1].u0 = 0x20;
            pPe->Prim1[1].v0 = 0x20;
            pPe->Prim1[1].u1 = 0xA0;
            pPe->Prim1[1].v1 = 0x20;
            pPe->Prim1[1].u2 = 0x20;
            pPe->Prim1[1].v2 = 0xA0;
            pPe->Prim1[1].u3 = 0xA0;
            pPe->Prim1[1].v3 = 0xA0;
            pPe->Cdir_x = 0;
            pPe->Cdir_y = 0;
            pPe->Cdir_z = 0;
            pPe++;
            i--;
        } while (i != 0);
        // pPe stays at slot 8, so the placement below fills slots 8-15 on this call
        pPew->R0 = 1;
        i = 8;
        break;
    case 1:
        break;
    default:
        return;
    }

    // base point from the player; each effect's base is the previous effect's Sv3
    xx = 0x226;
    Psv1.vx = (SHORT)G.Player.Pos_x;
    Psv1.vy = (SHORT)G.Player.Pos_y - 2000;
    Psv1.vz = (SHORT)G.Player.Pos_z;

    do
    {
        rnd = Rnd();
        dir = (rnd & 0x7F) - 0x40;
        pPe->Cdir_y = G.Player.Cdir_y + dir;
        RotMatrix((SVECTOR*)&pPe->Cdir_x, &M);
        Psv0.vx = xx;
        Psv0.vy = 0;
        Psv0.vz = 0;
        ApplyMatrixSV(&M, &Psv0, &Tsv);

        pPe->Sv0.vx = Psv1.vx;
        pPe->Sv0.vy = Psv1.vy - 200;
        pPe->Sv0.vz = Psv1.vz;
        pPe->Sv2.vx = Psv1.vx;
        pPe->Sv2.vy = Psv1.vy;
        pPe->Sv2.vz = Psv1.vz;
        // Sv4 is (x, x+200, x): all three components come from the base x
        pPe->Sv4.vx = Psv1.vx;
        pPe->Sv4.vy = Psv1.vx + 200;
        pPe->Sv4.vz = Psv1.vx;
        pPe->Sv1.vx = pPe->Sv0.vx + Tsv.vx;
        pPe->Sv1.vy = pPe->Sv0.vy;
        pPe->Sv1.vz = pPe->Sv0.vz + Tsv.vz;
        pPe->Sv3.vx = pPe->Sv2.vx + Tsv.vx;
        pPe->Sv3.vy = pPe->Sv2.vy;
        pPe->Sv3.vz = pPe->Sv2.vz + Tsv.vz;
        pPe->Sv5.vx = pPe->Sv4.vx + Tsv.vx;
        pPe->Sv5.vy = pPe->Sv4.vy + 200;
        pPe->Sv5.vz = pPe->Sv4.vz + Tsv.vz;

        Psv1.vx = pPe->Sv3.vx;
        Psv1.vy = pPe->Sv3.vy;
        Psv1.vz = pPe->Sv3.vz;
        i--;
        pPe++;
    } while (i != 0);
}

VOID Sort_poly_eff2(VOID)
{
    POLY_EFF2* pPe;    // effect slot being sorted
    POLY_GT4* pGt40;    // first quad of the slot in the current draw buffer
    POLY_GT4* pGt41;    // second quad of the slot in the current draw buffer
    ULONG otz;    // averaged depth of the last four projected corners (Sv2-Sv5), clamped to 0x1FFF
    ULONG* ot;    // ordering table slot for this depth
    ULONG* ot_base;    // ordering table of the current draw buffer
    ULONG i;    // loop counter
    MATRIX Tm;    // unused: reserved only to keep the frame layout
    MATRIX Tm1;    // unused: reserved only to keep the frame layout

    (VOID)Tm;
    (VOID)Tm1;
    i = 0x20;
    pPe = Poly_eff2;
    ot_base = G.Ot1[G.Cbuf_id];
    gte_SetRotMatrix((MATRIX*)&GsWSMATRIX);
    do
    {
        if ((pPe->Be_flg & 1) == 0)
        {
            return;
        }
        pGt40 = &pPe->Prim0[G.Cbuf_id];
        pGt41 = &pPe->Prim1[G.Cbuf_id];
        gte_ldv3((SVECTOR*)pPe, (SVECTOR*)&pPe->Sv1, (SVECTOR*)&pPe->Sv2);
        gte_rtpt();
        gte_stsxy3_gt3(&pGt40->tag);
        *(ULONG*)&pGt41->x0 = *(ULONG*)&pGt40->x2;    // x0,y0 = x2,y2: one word copy
        gte_ldv3((SVECTOR*)&pPe->Sv3, (SVECTOR*)&pPe->Sv4, (SVECTOR*)&pPe->Sv5);
        gte_rtpt();
        gte_stsxy3((LONG*)&pGt41->x1, (LONG*)&pGt41->x2, (LONG*)&pGt41->x3);
        *(ULONG*)&pGt40->x3 = *(ULONG*)&pGt41->x1;    // x3,y3 = x1,y1: one word copy
        gte_avsz4();
        gte_stotz((LONG*)&otz);
        if (otz > 0x1FFF)
        {
            otz = 0x1FFF;
        }

        // colour words: the mask keeps each word's top byte (the code byte in r0) and ORs in the RGB.
        // the second quad's r0 ORs in the first quad's whole r2 word, and its r1 is a whole copy of
        // the first quad's r3 word
        *(ULONG*)&pGt40->r0 &= 0xFF000000;
        *(ULONG*)&pGt40->r0 |= pPe->Rgb0;
        *(ULONG*)&pGt40->r1 &= 0xFF000000;
        *(ULONG*)&pGt40->r1 |= pPe->Rgb1;
        *(ULONG*)&pGt40->r2 &= 0xFF000000;
        *(ULONG*)&pGt40->r2 |= pPe->Rgb2;
        *(ULONG*)&pGt40->r3 &= 0xFF000000;
        *(ULONG*)&pGt40->r3 |= pPe->Rgb3;
        *(ULONG*)&pGt41->r0 &= 0xFF000000;
        *(ULONG*)&pGt41->r0 |= *(ULONG*)&pGt40->r2;
        *(ULONG*)&pGt41->r1 = *(ULONG*)&pGt40->r3;
        *(ULONG*)&pGt41->r2 &= 0xFF000000;
        *(ULONG*)&pGt41->r2 |= pPe->Rgb4;
        *(ULONG*)&pGt41->r3 &= 0xFF000000;
        *(ULONG*)&pGt41->r3 |= pPe->Rgb5;

        // OT slot: (otz >> 3) ULONG entries from the table base, as a byte offset added to it
        ot = (ULONG*)((otz >> 3) * 4 + (ULONG)ot_base);
        addPrim(ot, pGt40);
        addPrim(ot, pGt41);
        pPe++;
        i--;
    } while (i != 0);
}

VOID Poly_eff_init(VOID)
{
    ULONG i;    // loop counter
    POLY_EFF* pEff;    // effect slot being initialised

    i = 0x20;
    pEff = &Poly_eff[0];
    do
    {
        pEff->Be_flg = 0;
        pEff->R0 = 0;
        pEff->R1 = 0;
        pEff->R2 = 0;
        pEff->Rgb = 0x808080;
        SetPolyGT4((POLY_GT4*)pEff->Prim);
        SetPolyGT4(&pEff->Prim[1]);
        i--;
    } while (i != 0);
}

VOID Set_poly_eff(VOID)
{
    SetSemiTrans(Poly_eff[0].Prim, 1);
    SetSemiTrans(&Poly_eff[0].Prim[1], 1);
    Poly_eff[0].Prim[0].tpage = GetTPage(2, 0, 0x40, 0xF0);
    Poly_eff[0].Prim[0].clut = GetClut(0, 0x1E2);
    Poly_eff[0].Prim[1].tpage = GetTPage(2, 0, 0x40, 0);
    Poly_eff[0].Prim[1].clut = GetClut(0, 0x1E2);
    Poly_eff[0].Prim[0].u0 = 0x20;
    Poly_eff[0].Prim[0].v0 = 0x20;
    Poly_eff[0].Prim[0].u1 = 0xA0;
    Poly_eff[0].Prim[0].v1 = 0x20;
    Poly_eff[0].Prim[0].u2 = 0x20;
    Poly_eff[0].Prim[0].v2 = 0xA0;
    Poly_eff[0].Prim[0].u3 = 0xA0;
    Poly_eff[0].Prim[0].v3 = 0xA0;
    Poly_eff[0].Prim[1].u0 = 0x20;
    Poly_eff[0].Prim[1].v0 = 0x20;
    Poly_eff[0].Prim[1].u1 = 0xA0;
    Poly_eff[0].Prim[1].v1 = 0x20;
    Poly_eff[0].Prim[1].u2 = 0x20;
    Poly_eff[0].Prim[1].v2 = 0xA0;
    Poly_eff[0].Prim[1].u3 = 0xA0;
    Poly_eff[0].Prim[1].v3 = 0xA0;
    // gradient rgb: 0x000000, 0x404040, 0x808080, 0xF0F0F0
    PE_SET_RGB(Poly_eff[0].Prim[0].r0, 0x000000);
    PE_SET_RGB(Poly_eff[0].Prim[0].r1, 0x404040);
    PE_SET_RGB(Poly_eff[0].Prim[0].r2, 0x808080);
    PE_SET_RGB(Poly_eff[0].Prim[0].r3, 0xF0F0F0);
    PE_SET_RGB(Poly_eff[0].Prim[1].r0, 0x000000);
    PE_SET_RGB(Poly_eff[0].Prim[1].r1, 0x404040);
    PE_SET_RGB(Poly_eff[0].Prim[1].r2, 0x808080);
    PE_SET_RGB(Poly_eff[0].Prim[1].r3, 0xF0F0F0);
    Poly_eff[0].Cdir_x = 0;
    Poly_eff[0].Cdir_y = 0;
    Poly_eff[0].Cdir_z = 0;
    Poly_eff[0].Pos_x = 0;
    Poly_eff[0].Pos_y = 0;
    Poly_eff[0].Pos_z = 0;
    Poly_eff[0].pSv4 = Poly_test4;
}

VOID Sort_poly_eff(VOID)
{
    POLY_EFF* pPe;    // effect slot 0, the only slot in use
    POLY_GT4* pGt4;    // quad of the slot in the current draw buffer
    ULONG otz;    // averaged depth of the four projected corners, clamped to 0x1FFF
    ULONG* ot;    // ordering table of the current draw buffer
    MATRIX Tm;    // local-to-world transform: slot rotation, translated near the player
    MATRIX Tm1;    // Tm concatenated with the world-to-screen matrix

    pPe = Poly_eff;
    pGt4 = &pPe->Prim[G.Cbuf_id];
    ot = G.Ot1[G.Cbuf_id];
    RotMatrix((SVECTOR*)&pPe->Cdir_x, &Tm);
    Tm.t[0] = G.Player.Pos_x + 1000;
    Tm.t[1] = G.Player.Pos_y - 1000;
    Tm.t[2] = G.Player.Pos_z;
    CompM(&GsWSMATRIX, &Tm, &Tm1);
    SetRotMatrix(&Tm1);
    SetTransMatrix(&Tm1);
    gte_ldv3c((SVECTOR*)pPe->pSv4);
    gte_rtpt();
    gte_stsxy3_gt3(&pGt4->tag);
    gte_ldv0(&pPe->pSv4[3]);
    gte_rtps();
    gte_stsxy((LONG*)&pGt4->x3);
    gte_avsz4();
    gte_stotz((LONG*)&otz);
    if (otz > 0x1FFF)
    {
        otz = 0x1FFF;
    }
    addPrim(ot + (otz >> 3), pGt4);
}
