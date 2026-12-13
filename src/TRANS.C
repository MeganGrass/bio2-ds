/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\TRANS.C
 */

#define _TRANS_C_

#include "TYPES.H"
#include "VIDEO.H"
#include <INLINE_C.H>
#include <LIBGPU.H>
#include <LIBGS.H>
#include <LIBGTE.H>
#include "TRANS.H"
#include "ESP.H"
#include "MAIN.H"
#include "MD_SUB.H"
#include "ROOM.H"
#include "LIB\DIV_CK.H"
#include "FLAG\FLAG_STATUS.H"

TRANS Trans;                // POLY_FT4 work buffers and keep pointer
ULONG Poly_ft4_count = 0;   // most POLY_FT4 entries used in one frame

VOID Prim_trans(VOID)
{
    SVECTOR Svec;      // unused; reserves the stack slot
    register ULONG D0; // POLY_FT4 entries used this frame
    register ULONG D1; // start of this frame's buffer
    register ULONG D2; // size of one POLY_FT4 in bytes
    (VOID)Svec;

    Eff_sprt_trans();
    D0 = (ULONG)Trans.pPoly_ft4_keep;
    D1 = (ULONG)Trans.Prim_poly_ft4[G.Cbuf_id];
    D2 = 40;
    D0 = (D0 - D1) / D2;
    if (Poly_ft4_count < D0)
    {
        Poly_ft4_count = D0;
    }
}

VOID Trans_pointer_set(VOID)
{
    Trans.pPoly_ft4_keep = Trans.Prim_poly_ft4[G.Cbuf_id];
}

static inline VOID Trans_ws_set(VOID)
{
    SetRotMatrix(&GsWSMATRIX);
    SetTransMatrix(&GsWSMATRIX);
}

VOID Eff_sprt_trans(VOID)
{
    register POLY_FT4* pP;       // next free quad in this frame's buffer
    register POLY_FT4* pP_limit; // end of this frame's buffer; reused to rebuild the keep pointer
    register ESP_WORK* pEff;     // effect being drawn, walked down from Esp[96]
    register SSEQUENCE* pAseq;   // current animation frame of the effect
    VCUT* pCcut;                 // current camera cut, for the visibility test
    register ULONG nSpr;         // sprite count of the frame
    ULONG* pOt;                  // ordering table of the current draw buffer
    LONG Proj;                   // projection distance from the cut's ViewR
    register ULONG D0;           // scratch: buffer index, effect X, then packet code (0x2E semi-trans, 0x2C opaque)
    register ULONG D1;           // scratch: effect Y, then default sprite size (Twh)
    register ULONG D2;           // scratch: effect Z, then sprite geometry offset (pGp)
    register ULONG Be_flg;       // copy of the effect's Be_flg
    ULONG Flg;                   // nonzero while the GTE holds an effect or mirror matrix instead of GsWSMATRIX; read before first set
    MATRIX m;                    // effect matrix composed with the world matrix
    MATRIX workm;                // effect position, then its rotation matrix
    MATRIX workm2;               // effect local matrix
    VECTOR Vec;                  // effect position for the mirror visibility test
    ULONG cbuf_id_code;          // XOR-encoded address of G.Cbuf_id
    ULONG prim_offset;           // byte offset of this frame's buffer in Trans.Prim_poly_ft4
    ULONG view_r;                // ViewR of the current cut
    ULONG ot_offset;             // byte offset of this frame's ordering table in G
    ULONG g_addr;                // address of G
    ULONG ws_matrix_code;        // XOR-encoded address of GsWSMATRIX

    pP = Trans.pPoly_ft4_keep;

    cbuf_id_code = ((ULONG)&G.Cbuf_id + 0x20000UL) ^ (ULONG)&Esp[96];
    D0 = *(UCHAR*)((cbuf_id_code ^ (ULONG)&Esp[96]) - 0x20000UL);
    prim_offset = D0 << 4;
    prim_offset -= D0;
    prim_offset <<= 10;
    pP_limit = (POLY_FT4*)((ULONG)&Trans.Prim_poly_ft4[0][384] + prim_offset);

    view_r = (G.pRoom)->Cut[G.SaveData.Cut_no].ViewR;
    Proj = FOCAL_PIXELS(view_r);

    pCcut = G.Cccut;
    ot_offset = D0 * sizeof(G.Ot1[0]);
    ot_offset += (ULONG)&((GLOBAL*)0)->Ot1;
    g_addr = (ULONG)&G;
    pOt = (ULONG*)(g_addr + ot_offset);

    pEff = &Esp[96];

    SetRotMatrix(&GsWSMATRIX);
    ws_matrix_code = ((ULONG)&GsWSMATRIX + 0x10000UL) ^ (ULONG)pEff;
    SetTransMatrix((MATRIX*)((ws_matrix_code ^ (ULONG)pEff) - 0x10000UL));

loop_start:
    pEff--;
    D0 = pEff->Pos_x;
    D1 = pEff->Pos_y;
    D2 = pEff->Pos_z;
    workm.t[0] = D0;
    workm.t[1] = D1;
    do
    {
        workm.t[2] = D2;
        Be_flg = pEff->Be_flg;
        pAseq = pEff->pAnmseq + pEff->Anm_cnt;
        nSpr = (ULONG)pAseq->nSpr;
        if ((Be_flg & ESP_BE_DRAW) != ESP_BE_DRAW)
        {
            goto loop_check;
        }
    } while (0);
    if (Hit_ck_point4((VECTOR*)workm.t, pCcut) == 0 || nSpr == 0)
    {
        goto loop_check;
    }

    if ((Be_flg & ESP_BE_SEMI) != 0)
    {
        D0 = 0x2E;
    }
    else
    {
        D0 = 0x2C;
    }
    D1 = (ULONG)pAseq->Twh;
    D2 = (ULONG)pAseq->pGp;
    if ((Be_flg & ESP_BE_ROT3D) != 0)
    {
        {
            workm.t[0] = (LONG)pEff->Hot_x + (LONG)pEff->Mov_x;
            workm.t[1] = (LONG)pEff->Hot_y + (LONG)pEff->Mov_y;
            workm.t[2] = (LONG)pEff->Hot_z + (LONG)pEff->Mov_z;
            RotMatrix((SVECTOR*)&pEff->Cdir_x, &workm);
            CompM((MATRIX*)pEff->m, &workm, &workm2);
            CompM(&GsWSMATRIX, &workm2, &m);
            gte_SetRotMatrix(&m);
            gte_SetTransMatrix(&m);
            if (StatFlag(STAT_MIRROR_MATRIX))
            {
                if (pP + nSpr + nSpr >= pP_limit)
                {
                    pEff->Be_flg = ESP_BE_FREE;
                    goto loop_check;
                }
                Esp_trans_3d(pP, pEff, D1, nSpr, Proj, pOt, D0, D2);
                pP += nSpr;
                Vec.vx = (LONG)pEff->Pos_x;
                Vec.vy = (LONG)pEff->Pos_y;
                Vec.vz = (LONG)pEff->Pos_z;
                if (Mirror_in_view((G.pRoom)->pRcut + G.SaveData.Cut_no, G.Mirror_flg, (VECTOR*)&Vec) != 0)
                {
                    CompM(&GsMWSMATRIX, &workm2, &m);
                    gte_SetRotMatrix(&m);
                    gte_SetTransMatrix(&m);
                    Esp_trans_3d(pP, pEff, D1, nSpr, Proj, pOt, D0, D2);
                    pP += nSpr;
                }
            }
            else
            {
                if (pP + nSpr >= pP_limit)
                {
                    pEff->Be_flg = ESP_BE_FREE;
                    goto loop_check;
                }
                Esp_trans_3d(pP, pEff, D1, nSpr, Proj, pOt, D0, D2);
                pP += nSpr;
            }
            Flg = 1;
        }
    }
    else
    {
        if (Flg != 0)
        {
            gte_SetRotMatrix((MATRIX*)&GsWSMATRIX);
            gte_SetTransMatrix((MATRIX*)&GsWSMATRIX);
            Flg = 0;
        }
        if (StatFlag(STAT_MIRROR_MATRIX))
        {
            if (pP + nSpr + nSpr >= pP_limit)
            {
                pEff->Be_flg = ESP_BE_FREE;
                goto loop_check;
            }
            Esp_trans_main(pP, pEff, D1, nSpr, Proj, pOt, D0, D2);
            pP += nSpr;
            Vec.vx = (LONG)pEff->Pos_x;
            Vec.vy = (LONG)pEff->Pos_y;
            Vec.vz = (LONG)pEff->Pos_z;
            if (Mirror_in_view((G.pRoom)->pRcut + G.SaveData.Cut_no, G.Mirror_flg, (VECTOR*)&Vec) != 0)
            {
                gte_SetRotMatrix((MATRIX*)&GsMWSMATRIX);
                gte_SetTransMatrix((MATRIX*)&GsMWSMATRIX);
                Esp_trans_main(pP, pEff, D1, nSpr, Proj, pOt, D0, D2);
                pP += nSpr;
                Flg = 1;
            }
        }
        else
        {
            if (pP + nSpr >= pP_limit)
            {
                pEff->Be_flg = ESP_BE_FREE;
                goto loop_check;
            }
            Esp_trans_main(pP, pEff, D1, nSpr, Proj, pOt, D0, D2);
            pP += nSpr;
        }
    }

loop_check:
    if (pEff != Esp)
    {
        goto loop_start;
    }
    pP_limit = (POLY_FT4*)((ULONG)pP + 0x100UL);
    pP_limit = (POLY_FT4*)((ULONG)pP_limit ^ g_addr);
    Trans.pPoly_ft4_keep = (POLY_FT4*)(((ULONG)pP_limit ^ g_addr) - 0x100UL);
}

VOID Esp_trans_main(register POLY_FT4* pP, register ESP_WORK* pEff, register ULONG Def_size, register ULONG nSpr, LONG Projection, register ULONG* pOt, register ULONG H_clarity, register ULONG pG_offset)
{
    register SPRITEGp* pSpGp;  // current sprite geometry entry
    register LONG Xsize;       // sprite width, packed screen units
    register LONG Ysize;       // sprite height, packed screen units
    register LONG Def_size_s;  // default sprite size shifted into the V byte
    LONG D0;                   // scratch: sprite count, screen XY, screen scale, then sprite X
    LONG D1;                   // scratch: screen depth (SZ), then sprite Y
    register LONG D2;          // scratch: projection numerator, then sprite coordinates
    register LONG D3;          // scratch: effect Mag, packet address, then sprite coordinates
    register ULONG Clut;       // CLUT id in the high halfword
    register ULONG Tpage;      // texture page id in the high halfword
    register LONG Hot_x;       // effect origin screen X in the high halfword
    register LONG Hot_y;       // effect origin screen Y in the high halfword
    register ULONG Mag_x;      // horizontal magnification
    register ULONG Mag_y;      // vertical magnification
    register ULONG* pOld_prim; // ordering table slot the quads are linked into

    gte_ldv0((SVECTOR*)&pEff->Pos_x);
    Def_size_s = (LONG)Def_size << 8;
    D3 = pEff->Mag;
    gte_rtps_b();
    D2 = (LONG)Def_size * D3 * Projection;
    D0 = nSpr;
    pSpGp = pEff->pSprg + pG_offset;
    Clut = (ULONG)pEff->Clut << 16;
    Tpage = (ULONG)pEff->Tpage << 16;
    gte_stsz((LONG*)&D1);
    D3 = (LONG)pP;
    if ((D1 >> 9) == 0)
    {
        return;
    }
    if ((ULONG)D1 > 0x7FFF)
    {
        D1 = 0x7FFF;
    }
    pOld_prim = pOt + (D1 >> 5);

loop_addprim:
    *(ULONG*)D3 = (*pOld_prim & 0xFFFFFF) | 0x9000000;
    *pOld_prim = (ULONG)D3 & 0xFFFFFF;
    D3 += 0x28;
    if (--D0)
    {
        goto loop_addprim;
    }

    gte_stsxy((LONG*)&D0);
    Hot_x = D0 << 16;
    Hot_y = D0 & 0xFFFF0000;
    DIV_S(D0, D2, D1 << 4);
    Xsize = D0 * pEff->Transx;
    Ysize = D0 * pEff->Transy;
    DIV_U(Mag_x, (ULONG)Xsize, Def_size);
    DIV_U(Mag_y, (ULONG)Ysize, Def_size);
    if (Mag_x > 0x1FFFF)
    {
        Def_size--;
    }
    if (Mag_y > 0x1FFFF)
    {
        Def_size_s -= 0x100;
    }

loop_start:
    pP->code = H_clarity;
    D2 = pSpGp->Ofsx;
    D3 = pSpGp->Ofsy;
    D0 = Hot_x + D2 * Mag_x;
    D1 = Hot_y + D3 * Mag_y;
    D2 = D0 + Xsize;
    D3 = D1 + Ysize;
    D0 = (ULONG)D0 >> 16;
    D1 &= 0xFFFF0000;
    D2 = (ULONG)D2 >> 16;
    D3 &= 0xFFFF0000;
    *(LONG*)&pP->x0 = D0 | D1;
    *(LONG*)&pP->x1 = D2 | D1;
    *(LONG*)&pP->x2 = D0 | D3;
    *(LONG*)&pP->x3 = D2 | D3;
    D0 = pSpGp->U;
    D1 = (LONG)pSpGp->V << 8;
    D2 = D0 + Def_size;
    D3 = D1 + Def_size_s;
    *(LONG*)&pP->u0 = D0 | D1 | Clut;
    *(LONG*)&pP->u1 = D2 | D1 | Tpage;
    *(LONG*)&pP->u2 = D0 | D3;
    *(LONG*)&pP->u3 = D2 | D3;
    pP++;
    pSpGp++;
    if (--nSpr)
    {
        goto loop_start;
    }
}

VOID Esp_trans_3d(register POLY_FT4* pP, register ESP_WORK* pEff, register ULONG Def_size, register ULONG nSpr, LONG Projection, ULONG* pOt, ULONG H_clarity, ULONG pG_offset)
{
    register SPRITEGp* pSpGp; // current sprite geometry entry
    register LONG D0;         // scratch: sprite offset X, then texture U
    register LONG D1;         // scratch: magnification, sprite offset Y, then texture V
    register LONG D2;         // scratch: far corner X, then far U
    register LONG D3;         // scratch: far corner Y, then far V
    register ULONG Clut;      // CLUT id in the high halfword
    register ULONG Tpage;     // texture page id in the high halfword
    ULONG Otz;                // first corner's depth / 4, selects the ordering table slot
    SVECTOR Svec[4];          // quad corners in effect space
    register ULONG* A0;       // ordering table slot of the quad
    register LONG Mag_x;      // horizontal magnification, 12-bit fixed point
    register LONG Mag_y;      // vertical magnification, 12-bit fixed point
    register LONG Size_x;     // sprite width after magnification
    register LONG Size_y;     // sprite height after magnification

    pSpGp = pEff->pSprg + pG_offset;

    Clut = pEff->Clut << 16;
    Tpage = pEff->Tpage << 16;
    Projection >>= 4;

    D1 = pEff->Mag * Projection;
    Mag_x = (D1 * pEff->Transx) >> 12;
    Mag_y = (D1 * pEff->Transy) >> 12;
    Size_x = (Def_size * Mag_x) >> 12;
    Size_y = (Def_size * Mag_y) >> 12;
    // texture offset to the far edge
    Def_size--;

    Svec[0].vz = 0;
    Svec[1].vz = 0;
    Svec[2].vz = 0;
    Svec[3].vz = 0;

loop_start:
    D0 = (pSpGp->Ofsx * Mag_x) >> 12;
    D1 = (pSpGp->Ofsy * Mag_y) >> 12;

    Svec[0].vx = D0;
    Svec[0].vy = D1;

    gte_ldv0(&Svec[0]);

    D2 = D0 + Size_x;
    D3 = D1 + Size_y;

    gte_rtps_b();

    Svec[1].vx = D2;
    Svec[1].vy = D1;
    Svec[2].vx = D0;
    Svec[2].vy = D3;
    Svec[3].vx = D2;
    Svec[3].vy = D3;

    D0 = pSpGp->U;
    D1 = pSpGp->V << 8;
    D2 = D0 + Def_size;
    D3 = D1 + (Def_size << 8);

    gte_stsxy((LONG*)&pP->x0);
    gte_stszotz((LONG*)&Otz);
    gte_ldv3(&Svec[1], &Svec[2], &Svec[3]);

    // clamp to the last ordering table slot
    if (Otz >= 0x2000)
    {
        Otz = 0x1FFF;
    }

    gte_rtpt_b();

    // too close: drop this quad and the rest
    if ((Otz >> 7) == 0)
    {
        return;
    }
    *(LONG*)&pP->u0 = D0 | D1 | Clut;
    *(LONG*)&pP->u1 = D2 | D1 | Tpage;
    *(LONG*)&pP->u2 = D0 | D3;
    *(LONG*)&pP->u3 = D2 | D3;
    pP->code = H_clarity;

    A0 = pOt + (Otz >> 3);
    // tag: old slot link, length 9 words
    pP->tag = (*A0 & 0xFFFFFF) | 0x09000000;
    *A0 = (ULONG)pP & 0xFFFFFF;

    pSpGp++;

    gte_stsxy3((LONG*)&pP->x1, (LONG*)&pP->x2, (LONG*)&pP->x3);
    pP++;
    if (--nSpr)
    {
        goto loop_start;
    }
}

VOID Trans_work_init(VOID)
{
    register POLY_FT4* pP2; // quad being initialised, over both buffers
    register ULONG D2;      // quads remaining (2 x 384)

    pP2 = (POLY_FT4*)Trans.Prim_poly_ft4;
    D2 = 0x300;
    do
    {
        pP2->tag = 0x9000000;
        *(ULONG*)&pP2->r0 = 0x2C808080; // r0 = g0 = b0 = 0x80, code = 0x2C
        pP2++;
        D2--;
    } while (D2 != 0);
    Trans_pointer_set();
}
