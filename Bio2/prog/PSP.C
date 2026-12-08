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

#include "DEF\TYPES.H"
#include <LIBGPU.H>
#include "PSP.H"
#include "MAIN.H"
#include "ROOM.H"
#include "SUB.H"

TSPRT* pPsp_prim[2];    // sprite primitive buffers, one per draw buffer
PSP* pPsp_work;         // sprite work table for the current room cut

VOID Psp_init0(VOID)
{
    pPsp_work = (PSP*)G.pFree_work;
    G.pFree_work = G.pFree_work + (UINT)G.pRoom->nSprite_max * 4;
}

VOID Psp_init1(VOID)
{
    TSPRT* pPrim1;  // start of the second primitive buffer; reused as the base of the new free work pointer

    pPsp_prim[0] = (TSPRT*)G.pFree_work;
    pPrim1 = (TSPRT*)(G.pFree_work + (UINT)G.pRoom->nSprite_max * 0x20);
    pPsp_prim[1] = pPrim1;
    G.pFree_work = (UCHAR*)(pPrim1 + G.pRoom->nSprite_max);
}

VOID Psp_set(VOID)
{
    register PSP* pSprite;    // sprite work entry being filled, walks down from the end of the table
    register UCHAR* pRec;    // current sprite record in the cut table
    register UCHAR* pGrp;    // current group header in the cut table
    register ULONG spr_cnt;    // sprites left in the current group
    register ULONG xy;    // packed screen position: x in the low half, y in the high half
    register ULONG uvc;    // packed uv word: u,v in the low half, CLUT id 0x7800 in the high half
    register ULONG wh;    // packed width (low half) and height (high half)
    register ULONG idx;    // sprite work index, counts down
    register ULONG grp_cnt;    // groups left, also the group id stored in each sprite
    register ULONG* pPrim;    // word pointer into the primitive being written

    // Cut sprite table layout (USHORT stream):
    //   [0]              group count
    //   [1]              (high half of first word) total sprite count
    //   group headers, 4 halfwords each: [0] sprite count, [1] unused, [2] x offset, [3] y offset
    //   sprite records:  uv, xy (x low byte, y high byte), otz, wh
    //                    wh == 0 -> 6-halfword record: uv, xy, otz, 0, w, h
    //                    otherwise w = h = wh
    pGrp = (UCHAR*)G.pRoom->pRcut[G.SaveData.Cut_no].pSp;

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
    pGrp += 4;
    pRec = pGrp + grp_cnt * 8;

    while (grp_cnt)
    {
        spr_cnt = *(USHORT*)pGrp;
        do
        {
            spr_cnt--;
            idx--;
            pSprite--;
            pSprite->be_flg = 1;
            pSprite->id = grp_cnt;
            pSprite->otz = *(USHORT*)(pRec + 4);

            // uv word, with CLUT id 0x7800 added in the high half
            uvc = *(USHORT*)pRec + 0x78000000;

            // x = record byte 2 + group x offset (low half); y = record byte 3 + group y offset (high half)
            xy = (pRec[2] + *(SHORT*)(pGrp + 4)) + ((pRec[3] + *(SHORT*)(pGrp + 6)) << 16);

            if (!*(USHORT*)(pRec + 6))
            {
                // explicit width and height in the two following halfwords
                wh = *(USHORT*)(pRec + 10);
                wh = (wh << 16) + *(USHORT*)(pRec + 8);
                pRec += 12;
            }
            else
            {
                // width and height both taken from the halfword at +6
                wh = (*(USHORT*)(pRec + 6) << 16) | *(USHORT*)(pRec + 6);
                pRec += 8;
            }

            // both primitive buffers get the same sprite: word 1 is code 0x65 with neutral RGB (Psp_trans's
            // SetSprt later rewrites the code byte), word 2 xy, word 3 uv and CLUT, word 4 wh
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
        pGrp += 8;
        grp_cnt--;
    }
}

VOID Psp_trans(VOID)
{
    register ULONG nsp;    // sprites left to visit, also the primitive index; counts down
    register DR_MODE* mode;    // draw-mode primitive linked in front of the sprite
    register SPRT* sprt;    // sprite primitive in the current draw buffer
    register PSP* pSprite;    // sprite work entry, walks down from the end of the table
    register ULONG* Flg;    // per-cut sprite group visibility bits (Pri_be_flg)

    SetGeomOffset(0xA0, 0x78);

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
                SetDrawMode(mode, 1, 0, 0x95, 0);
                MargePrim(mode, sprt);
                AddPrim(G.pOt1 + (USHORT)pSprite->otz, mode);
            }
        } while (nsp);
    }
}

VOID Psp_ctr(UCHAR psp_id, UCHAR st)
{
    PSP* pPsp;    // sprite work entry being tested
    UINT nsp;    // sprite counter
    ULONG nsp_total;    // sprite count of the current cut
    ULONG Stk_rsv[2];    // 8-byte stack block, never accessed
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
