/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\MIZU_SYS.C
 */

#include "DEF\TYPES.H"
#include <INLINE_C.H>
#include <LIBGPU.H>
#include <LIBGS.H>
#include <LIBGTE.H>
#include "MIZU_SYS.H"
#include "EM_SUB.H"
#include "MAIN.H"
#include "MD_SUB.H"
#include "OMA.H"
#include "ROOM.H"
#include "SCE0.H"
#include "LIB\GTE_OPS.H"
#include "DEF\MIZU_TBL.H"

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

    // the player (pEnemy[0]) is always tested; the partner (pEnemy[1]) only while it has EM_BE_ENABLED
    Mizu_div_main(pOwork, Size_x, Size_z, G.pEnemy[0]);

    if (G.pEnemy[1]->Be_flg & EM_BE_ENABLED)
    {
        Mizu_div_main(pOwork, Size_x, Size_z, G.pEnemy[1]);
    }

    // the room's first nOmodel object models (stride sizeof(OBJ_MODEL_WORK))
    pEw = (ENEMY_WORK*)G.Ob_model;
    pEw2 = (ENEMY_WORK*)(G.Ob_model + G.pRoom->nOmodel);
    for (; pEw < pEw2; pEw = (ENEMY_WORK*)((OBJ_MODEL_WORK*)pEw + 1))
    {
        if ((pEw->Be_flg & EM_BE_ENABLED) && pEw->Id == 2)
        {
            Mizu_div_main(pOwork, Size_x, Size_z, pEw);
        }
    }

    // enemies (pEnemy[2] up to ppEnemy_end); each entry is loaded into pEw and passed by pointer
    for (ppEw = &G.pEnemy[2]; ppEw != G.ppEnemy_end; ppEw++)
    {
        pEw = *ppEw;
        if (pEw->Be_flg & EM_BE_ENABLED)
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
