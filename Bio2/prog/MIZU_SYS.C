/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\MIZU_SYS.C
 */

#include "DEF\TYPES.H"
#include <INLINE_C.H>
#include <LIBGPU.H>
#include <LIBGS.H>
#include <LIBGTE.H>
#include <STRINGS.H>
#include "ROOM.H"
#include "MIZU_SYS.H"
#include "EM_SUB.H"
#include "MAIN.H"
#include "MD_SUB.H"
#include "OMA.H"
#include "SCE0.H"
#include "SCE_AT.H"

UCHAR Mizu_size_tbl[15][2] =
{
    { 0x08, 0x07 },    // 0 //
    { 0x02, 0x04 },    // 1 //
    { 0x02, 0x0B },    // 2 //
    { 0x02, 0x05 },    // 3 //
    { 0x0B, 0x0A },    // 4 //
    { 0x02, 0x0C },    // 5 //
    { 0x03, 0x0B },    // 6 //
    { 0x02, 0x0C },    // 7 //
    { 0x03, 0x0D },    // 8 //
    { 0x03, 0x05 },    // 9 //
    { 0x01, 0x02 },    // 10 //
    { 0x01, 0x01 },    // 11 //
    { 0x03, 0x0E },    // 12 //
    { 0x04, 0x0A },    // 13 //
    { 0x04, 0x08 }     // 14 //
};

UCHAR Mizu_tbl[15] =
{
    0x00,    // 0 //
    0x07,    // 1 //
    0x0B,    // 2 //
    0x16,    // 3 //
    0x1B,    // 4 //
    0x25,    // 5 //
    0x31,    // 6 //
    0x3C,    // 7 //
    0x48,    // 8 //
    0x55,    // 9 //
    0x5A,    // 10 //
    0x5C,    // 11 //
    0x5D,    // 12 //
    0x6B,    // 13 //
    0x75     // 14 //
};

USHORT Mizu_struct_tbl[125] =
{
    0x3F00,    // 0 //
    0x3E00,    // 1 //
    0x3C00,    // 2 //
    0x7C00,    // 3 //
    0x7C00,    // 4 //
    0x7C00,    // 5 //
    0xFC00,    // 6 //
    0xC000,    // 7 //
    0xC000,    // 8 //
    0xC000,    // 9 //
    0xC000,    // 10 //
    0xC000,    // 11 //
    0xC000,    // 12 //
    0xC000,    // 13 //
    0xC000,    // 14 //
    0xC000,    // 15 //
    0xC000,    // 16 //
    0xC000,    // 17 //
    0xC000,    // 18 //
    0xC000,    // 19 //
    0xC000,    // 20 //
    0xC000,    // 21 //
    0xC000,    // 22 //
    0xC000,    // 23 //
    0xC000,    // 24 //
    0xC000,    // 25 //
    0xC000,    // 26 //
    0x0600,    // 27 //
    0x3FE0,    // 28 //
    0x3FE0,    // 29 //
    0x1F80,    // 30 //
    0x1F80,    // 31 //
    0x1F80,    // 32 //
    0xFF80,    // 33 //
    0xFF80,    // 34 //
    0xF000,    // 35 //
    0xF000,    // 36 //
    0xC000,    // 37 //
    0xC000,    // 38 //
    0xC000,    // 39 //
    0xC000,    // 40 //
    0xC000,    // 41 //
    0xC000,    // 42 //
    0xC000,    // 43 //
    0xC000,    // 44 //
    0xC000,    // 45 //
    0xC000,    // 46 //
    0xC000,    // 47 //
    0xC000,    // 48 //
    0xE000,    // 49 //
    0xE000,    // 50 //
    0xE000,    // 51 //
    0xE000,    // 52 //
    0xE000,    // 53 //
    0xE000,    // 54 //
    0xE000,    // 55 //
    0xE000,    // 56 //
    0xE000,    // 57 //
    0xE000,    // 58 //
    0xE000,    // 59 //
    0xC000,    // 60 //
    0xC000,    // 61 //
    0xC000,    // 62 //
    0xC000,    // 63 //
    0xC000,    // 64 //
    0xC000,    // 65 //
    0xC000,    // 66 //
    0xC000,    // 67 //
    0xC000,    // 68 //
    0xC000,    // 69 //
    0xC000,    // 70 //
    0xC000,    // 71 //
    0xE000,    // 72 //
    0xE000,    // 73 //
    0xE000,    // 74 //
    0xE000,    // 75 //
    0xE000,    // 76 //
    0xE000,    // 77 //
    0xE000,    // 78 //
    0xE000,    // 79 //
    0xE000,    // 80 //
    0xE000,    // 81 //
    0xE000,    // 82 //
    0xE000,    // 83 //
    0xE000,    // 84 //
    0xE000,    // 85 //
    0xE000,    // 86 //
    0xE000,    // 87 //
    0xE000,    // 88 //
    0xE000,    // 89 //
    0x8000,    // 90 //
    0x8000,    // 91 //
    0x8000,    // 92 //
    0xE000,    // 93 //
    0xE000,    // 94 //
    0xE000,    // 95 //
    0xE000,    // 96 //
    0xE000,    // 97 //
    0xE000,    // 98 //
    0xE000,    // 99 //
    0xE000,    // 100 //
    0xE000,    // 101 //
    0xE000,    // 102 //
    0xE000,    // 103 //
    0xE000,    // 104 //
    0xE000,    // 105 //
    0xE000,    // 106 //
    0xF000,    // 107 //
    0xF000,    // 108 //
    0xF000,    // 109 //
    0xF000,    // 110 //
    0xF000,    // 111 //
    0xF000,    // 112 //
    0xF000,    // 113 //
    0xF000,    // 114 //
    0xF000,    // 115 //
    0xF000,    // 116 //
    0xF000,    // 117 //
    0xF000,    // 118 //
    0xF000,    // 119 //
    0xF000,    // 120 //
    0xF000,    // 121 //
    0xF000,    // 122 //
    0xF000,    // 123 //
    0xF000     // 124 //
};

UCHAR Div_prim_coord[13][8] =
{
    { 0x12, 0x12, 0x0C, 0x0F, 0x00, 0x12, 0x06, 0x0F },    // 0 //
    { 0x03, 0x0C, 0x03, 0x06, 0x00, 0x12, 0x00, 0x00 },    // 1 //
    { 0x0C, 0x03, 0x12, 0x00, 0x06, 0x03, 0x00, 0x00 },    // 2 //
    { 0x12, 0x12, 0x12, 0x00, 0x0F, 0x0C, 0x0F, 0x06 },    // 3 //
    { 0x06, 0x0F, 0x06, 0x0C, 0x00, 0x12, 0x03, 0x0C },    // 4 //
    { 0x06, 0x06, 0x06, 0x03, 0x03, 0x06, 0x00, 0x00 },    // 5 //
    { 0x0F, 0x06, 0x12, 0x00, 0x0C, 0x06, 0x0C, 0x03 },    // 6 //
    { 0x12, 0x12, 0x0F, 0x0C, 0x0C, 0x0F, 0x0C, 0x0C },    // 7 //
    { 0x0C, 0x0F, 0x0C, 0x0C, 0x06, 0x0F, 0x06, 0x0C },    // 8 //
    { 0x06, 0x0C, 0x06, 0x06, 0x03, 0x0C, 0x03, 0x06 },    // 9 //
    { 0x0C, 0x06, 0x0C, 0x03, 0x06, 0x06, 0x06, 0x03 },    // 10 //
    { 0x0F, 0x0C, 0x0F, 0x06, 0x0C, 0x0C, 0x0C, 0x06 },    // 11 //
    { 0x0C, 0x0C, 0x0C, 0x06, 0x06, 0x0C, 0x06, 0x06 }     // 12 //
};

VOID Mizu_trans(OBJ_MODEL_WORK* pOwork, ULONG toumei)
{
    ULONG i;    // loop counter
    ULONG j;    // loop counter
    ULONG D0;       // Y rotation, then its quadrant (0-3)
    ULONG Dx;       // grid width in cells
    ULONG Dz;       // grid depth in cells
    LONG XX;        // per-cell step along X (+-0x708)
    LONG ZZ;        // per-cell step along Z (+-0x708)
    POLY_GT4* pP;   // current water polygon in the active packet buffer
    VECTOR Vec;     // world position of the cell being tested
    USHORT* A0;     // cell-occupancy bitmask row (bit 15 = first cell)

    D0 = pOwork->Cdir_y;
    SortGT4_lno((TMD_MEM*)pOwork->pTmd2, (POLY_GT4*)pOwork->pPacket2 + G.Cbuf_id, pOwork->Poly_rgb, toumei);

    // the quadrant of the Y rotation selects the walk direction of the cell grid
    D0 = (D0 & 0xFFF) >> 10;
    switch (D0)
    {
    case 0:
        XX = 0x708;
        Vec.vx = pOwork->Pos_x + 900;
        ZZ = 0x708;
        Vec.vz = pOwork->Pos_z + 900;
        break;
    case 1:
        XX = 0x708;
        Vec.vx = pOwork->Pos_x + 900;
        ZZ = -0x708;
        Vec.vz = pOwork->Pos_z - 900;
        break;
    case 2:
        XX = -0x708;
        Vec.vx = pOwork->Pos_x - 900;
        ZZ = -0x708;
        Vec.vz = pOwork->Pos_z - 900;
        break;
    case 3:
        XX = -0x708;
        Vec.vx = pOwork->Pos_x - 900;
        ZZ = 0x708;
        Vec.vz = pOwork->Pos_z + 900;
        break;
    }

    pP = (POLY_GT4*)pOwork->pPacket2;
    pP += G.Cbuf_id;
    Dx = Mizu_size_tbl[pOwork->Type][0];
    Dz = Mizu_size_tbl[pOwork->Type][1];
    A0 = &Mizu_struct_tbl[Mizu_tbl[pOwork->Type]];

    switch (D0)
    {
    case 0:
    case 2:
        // rows run along Z, cells along X
        for (i = 0; i < Dz; i++)
        {
            for (j = 0; j < Dx; j++)
            {
                if (*A0 & (0x8000 >> j))
                {
                    if (Hit_ck_point4(&Vec, G.Cccut))
                    {
                        pP->tag |= 0x0C000000;
                    }
                    else
                    {
                        pP->tag &= 0x00FFFFFF;
                    }
                    pP += 2;
                }
                Vec.vx += XX;
            }
            A0++;
            Vec.vz += ZZ;
            Vec.vx -= Dx * XX;
        }
        break;
    case 1:
    case 3:
        // rows run along X, cells along Z
        for (i = 0; i < Dz; i++)
        {
            for (j = 0; j < Dx; j++)
            {
                if (*A0 & (0x8000 >> j))
                {
                    if (Hit_ck_point4(&Vec, G.Cccut))
                    {
                        pP->tag |= 0x0C000000;
                    }
                    else
                    {
                        pP->tag &= 0x00FFFFFF;
                    }
                    pP += 2;
                }
                Vec.vz += ZZ;
            }
            A0++;
            Vec.vx += XX;
            Vec.vz -= Dx * ZZ;
        }
        break;
    }
    Mizu_div_ck(pOwork, Dx, Dz);
}

VOID Mizu_div_ck(OBJ_MODEL_WORK* pOwork, ULONG Size_x, ULONG Size_z)
{
    ENEMY_WORK* pEw;      // current actor being tested against the water
    ENEMY_WORK* pEw2;     // end of the room's object models
    ENEMY_WORK** ppEw;    // cursor into the enemy pointer list

    // the player (pEnemy[0]) is always tested; the partner (pEnemy[1]) only while its Be_flg bit 0 is set
    Mizu_div_main(pOwork, Size_x, Size_z, G.pEnemy[0]);

    if (G.pEnemy[1]->Be_flg & 1)
    {
        Mizu_div_main(pOwork, Size_x, Size_z, G.pEnemy[1]);
    }

    // the room's first nOmodel object models (stride sizeof(OBJ_MODEL_WORK))
    pEw = (ENEMY_WORK*)G.Ob_model;
    pEw2 = (ENEMY_WORK*)(G.Ob_model + G.pRoom->nOmodel);
    for (; pEw < pEw2; pEw = (ENEMY_WORK*)((OBJ_MODEL_WORK*)pEw + 1))
    {
        if ((pEw->Be_flg & 1) && pEw->Id == 2)
        {
            Mizu_div_main(pOwork, Size_x, Size_z, pEw);
        }
    }

    // enemies (pEnemy[2] up to ppEnemy_end); each entry is loaded into pEw and passed by pointer
    for (ppEw = &G.pEnemy[2]; ppEw != G.ppEnemy_end; ppEw++)
    {
        pEw = *ppEw;
        if (pEw->Be_flg & 1)
        {
            Mizu_div_main(pOwork, Size_x, Size_z, pEw);
        }
    }
}

VOID Mizu_div_main(OBJ_MODEL_WORK* pOwork, ULONG Size_x, ULONG Size_z, ENEMY_WORK* pEwork)
{
    LONG D0;               // target cell index, later the cell's CLUT
    LONG D1;               // running cell index, later the cell's texture page
    LONG D2;               // count of occupied cells passed, i.e. the packet index
    LONG Dx;               // target cell column, then its X origin in local space
    LONG Dz;               // target cell row, then its Z origin in local space
    ULONG i;    // loop counter
    ULONG j;    // loop counter
    BOX Box;               // local-space bounds of the whole water grid
    VECTOR Vec1;           // target position in the water model's local space
    SVECTOR Svec[4];       // corners of the sub-polygon being projected
    MATRIX m;              // rotation, then the combined world-to-screen matrix
    MATRIX workm;          // water model's local-to-world matrix
    LONG otz[2];           // OTZ words of the two stszotz calls; only otz[0] (first corner) picks the OT slot
    POLY_GT4* pP0;         // original cell polygon, then the subdivision polygons
    USHORT* A0;            // cell-occupancy bitmask row (bit 15 = first cell)
    UCHAR* A1;             // current row of Div_prim_coord
    ULONG* A2;             // ordering table base for the active buffer
    ULONG* A3;             // ordering table slot receiving the polygon
    ULONG Mask;            // tag mask clearing the high byte (hides the cell)

    Box.W = (SHORT)(Size_x * 0x708 - 1);
    Box.X = 0;
    Box.Z = 0;
    Box.D = (SHORT)(Size_z * 0x708 - 1);

    // position of pEwork in the water model's local space
    Svec[0].vx = (SHORT)(pEwork->Pos_x - pOwork->Workm.t[0]);
    Svec[0].vy = 0;
    Svec[0].vz = (SHORT)(pEwork->Pos_z - pOwork->Workm.t[2]);
    m = GsIDMATRIX;
    RotMatrixY(-pOwork->Cdir_y, &m);
    ApplyMatrix(&m, &Svec[0], &Vec1);

    if (Hit_ck_box(&Vec1, &Box) == 0)
    {
        return;
    }

    // find the packet index of the cell under the target
    Dz = Vec1.vz / 0x708;
    Dx = Vec1.vx / 0x708;
    D0 = Dx + Dz * Size_x;
    D1 = 0;
    D2 = 0;
    A0 = &Mizu_struct_tbl[Mizu_tbl[pOwork->Type]];
    for (i = 0; i < Size_z; i++, A0++)
    {
        for (j = 0; j < Size_x; j++, D1++)
        {
            if (*A0 & (0x8000 >> j))
            {
                D2++;
            }
            if (D1 == D0)
            {
                goto loop_out;
            }
        }
    }
loop_out:
    D2--;
    if ((*A0 & (0x8000 >> j)) == 0)
    {
        return;
    }

    pP0 = (POLY_GT4*)pOwork->pPacket2;
    pP0 += G.Cbuf_id;
    pP0 += D2 * 2;
    if ((pP0->tag & 0x0C000000) == 0)
    {
        return;
    }
    if (Sce.Mizu_div_ctr >= Sce.Mizu_div_max)
    {
        return;
    }
    Mask = 0x00FFFFFF;

    Dx *= 0x708;
    Dz *= 0x708;
    D0 = pP0->clut;
    D1 = pP0->tpage;
    pP0->tag &= Mask; // hide the original cell

    m = GsIDMATRIX;
    pP0 = Sce.pMizu_div;
    pP0 += G.Cbuf_id;
    pP0 += Sce.Mizu_div_ctr * 26;
    Sce.Mizu_div_ctr++;

    RotMatrix((SVECTOR*)&pOwork->Cdir_x, &workm);
    workm.t[0] = pOwork->Workm.t[0];
    workm.t[1] = pOwork->Workm.t[1];
    workm.t[2] = pOwork->Workm.t[2];
    CompM(&GsWSMATRIX, &workm, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);

    A1 = Div_prim_coord[0];
    A2 = G.Ot1[G.Cbuf_id];
    for (i = 0; i < 13;)
    {
        // 32-bit stores: low half is vx/vz, high half lands in vy/pad
        *(LONG*)&Svec[0].vx = Dx + A1[0] * 100;
        *(LONG*)&Svec[0].vz = Dz + A1[1] * 100;
        *(LONG*)&Svec[1].vx = Dx + A1[2] * 100;
        gte_ldv0(&Svec[0]);
        *(LONG*)&Svec[1].vz = Dz + A1[3] * 100;
        Gte_rtps_cop2();
        *(LONG*)&Svec[2].vx = Dx + A1[4] * 100;
        *(LONG*)&Svec[2].vz = Dz + A1[5] * 100;
        *(LONG*)&Svec[3].vx = Dx + A1[6] * 100;
        *(LONG*)&Svec[3].vz = Dz + A1[7] * 100;
        gte_stsxy((LONG*)&pP0->x0);
        gte_stszotz(&otz[0]);
        gte_ldv3(&Svec[1], &Svec[2], &Svec[3]);
        pP0->clut = (USHORT)D0;
        pP0->tpage = (USHORT)D1;
        Gte_rtpt_cop2();
        A1 += 8;
        i++;
        gte_stsxy3((LONG*)&pP0->x1, (LONG*)&pP0->x2, (LONG*)&pP0->x3);
        gte_stszotz(&otz[1]);
        A3 = (ULONG*)(((otz[0] >> 3) << 2) + (LONG)A2); // OT base A2 + (otz >> 3) entries, with no clamp or mask
        addPrim(A3, pP0);
        pP0 += 2;
    }
}
