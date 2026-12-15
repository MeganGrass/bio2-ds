/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\PSP.C
 */

#include "TYPES.H"
#include "VIDEO.H"
#include <LIBGPU.H>
#include <STDDEF.H>
#include "PSP.H"
#include "MAIN.H"
#include "ROOM.H"
#include "SUB.H"

TSPRT* pPsp_prim[2];    // sprite primitive buffers, one per draw buffer
PSP* pPsp_work;         // sprite work table

VOID Psp_init0(VOID)
{
    pPsp_work = (PSP*)G.pFree_work;
    G.pFree_work = G.pFree_work + (UINT)G.pRoom->nSprite_max * sizeof(PSP);
}

VOID Psp_init1(VOID)
{
    TSPRT* pPrim1;  // second primitive buffer

    pPsp_prim[0] = (TSPRT*)G.pFree_work;
    pPrim1 = (TSPRT*)(G.pFree_work + (UINT)G.pRoom->nSprite_max * sizeof(TSPRT));
    pPsp_prim[1] = pPrim1;
    G.pFree_work = (UCHAR*)(pPrim1 + G.pRoom->nSprite_max);
}

VOID Psp_set(VOID)
{
    register PSP* pSprite;      // work entry being filled, walks down from the end of the table
    register PARTSWK* pRec;     // current sprite record
    register GROUPWK* pGrp;     // current group header
    register ULONG spr_cnt;     // sprites left in the current group
    register ULONG xy;          // packed position: x low half, y high half
    register ULONG uvc;         // packed u,v (low half) and CLUT id 0x7800 (high half)
    register ULONG wh;          // packed width (low half) and height (high half)
    register ULONG idx;         // sprite index, counts down
    register ULONG grp_cnt;     // groups left, also the group id stored in each sprite
    register ULONG* pPrim;      // word pointer into the primitive being written

    pGrp = (GROUPWK*)G.pRoom->pRcut[G.SaveData.Cut_no].pSp;

    if (*(ULONG*)pGrp == 0xFFFFFFFF)
    {
        G.pRoom->nSprite = 0;
        return;
    }

    G.pRoom->nSprite = *(ULONG*)pGrp >> 16;

    idx = spr_cnt = G.pRoom->nSprite;
    pSprite = pPsp_work;
    do
    {
        pSprite->be_flg = 0;
        pSprite++;
        spr_cnt--;
    } while (spr_cnt);

    grp_cnt = *(USHORT*)pGrp;
    pGrp = (GROUPWK*)((UCHAR*)pGrp + 4);
    pRec = (PARTSWK*)(pGrp + grp_cnt);

    while (grp_cnt)
    {
        spr_cnt = pGrp->Nsprite;
        do
        {
            spr_cnt--;
            idx--;
            pSprite--;
            pSprite->be_flg = 1;
            pSprite->id = grp_cnt;
            pSprite->otz = pRec->Z;

            uvc = *(USHORT*)pRec + 0x78000000;

            xy = (pRec->Ofs_x + pGrp->Hot_x) + ((pRec->Ofs_y + pGrp->Hot_y) << 16);

            if (!pRec->Flag)
            {
                wh = pRec->H;
                wh = (wh << 16) + pRec->W;
                pRec++;
            }
            else
            {
                wh = (pRec->Flag << 16) | pRec->Flag;
                pRec = (PARTSWK*)((UCHAR*)pRec + 8);
            }

            // both buffers get the same words: code 0x65 with grey RGB (Psp_trans's SetSprt rewrites the
            // code byte), xy, uv with CLUT, wh
            pPrim = (ULONG*)&pPsp_prim[0][idx].sprt;
            pPrim[1] = 0x65808080;
            pPrim[2] = xy;
            pPrim[3] = uvc;
            pPrim[4] = wh;
            pPrim = (ULONG*)&pPsp_prim[1][idx].sprt;
            pPrim[1] = 0x65808080;
            pPrim[2] = xy;
            pPrim[3] = uvc;
            pPrim[4] = wh;
        } while (spr_cnt);
        pGrp++;
        grp_cnt--;
    }
}

VOID Psp_trans(VOID)
{
    register ULONG nsp;         // sprites left, also the primitive index; counts down
    register DR_MODE* mode;     // draw-mode primitive linked in front of the sprite
    register SPRT* sprt;        // sprite primitive in the current draw buffer
    register PSP* pSprite;      // work entry, walks down from the end of the table
    register ULONG* Flg;        // group visibility bits of the cut (Pri_be_flg)

    SetGeomOffset(ASPECT_X, ASPECT_Y);

    Flg = G.SaveData.Pri_be_flg[G.SaveData.Cut_no];
    pSprite = pPsp_work;
    nsp = G.pRoom->nSprite;
    pSprite += nsp;
    if (nsp)
    {
        do
        {
            nsp--;
            pSprite--;
            if ((pSprite->be_flg & 1) && Flg_ck(Flg, pSprite->id))
            {
                mode = &pPsp_prim[G.Cbuf_id][nsp].mode;
                sprt = &pPsp_prim[G.Cbuf_id][nsp].sprt;
                SetSprt(sprt);
                SetDrawMode(mode, 1, 0, 0x95, NULL);
                MargePrim(mode, sprt);
                AddPrim(G.pOt1 + (USHORT)pSprite->otz, mode);
            }
        } while (nsp);
    }
}

VOID Psp_ctr(UCHAR psp_id, UCHAR st)
{
    PSP* pPsp;          // work entry being tested
    UINT nsp;           // sprites visited
    ULONG nsp_total;    // sprite count of the cut
    ULONG Stk_rsv[2];   // unused, reserves 8 bytes of stack
    (VOID)Stk_rsv;

    nsp_total = G.pRoom->nSprite;
    nsp = 0;
    pPsp = pPsp_work;
    if (nsp_total != 0)
    {
        do
        {
            if (pPsp->id == psp_id)
            {
                pPsp->be_flg = st;
            }
            nsp++;
            pPsp++;
        } while (nsp < nsp_total);
    }
}
