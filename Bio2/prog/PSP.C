/*
 * PSP.C - Room camera-sprite (PSP) setup and draw module
 * Resident Evil 2 (SLUS-00748) decompilation
 * Source: D:\Bio2\prog\PSP.C
 */

#include "TYPES.H"
#include "ROOM.H"
#include <LIBGPU.H>
#include <LIBGTE.H>
#include <STRINGS.H>
#include "PSP.H"
#include "ESP_R.H"
#include "SUB.H"
/* DS 0x800ea240 (pPsp_prim) */
TSPRT *pPsp_prim[2];

/* DS 0x800eaad0 (pPsp_work) */
PSP   *pPsp_work;

/* DS 0x80049a9c (Psp_init0) */
/* STRICT */
void Psp_init0(void)
{
	pPsp_work = (PSP *)G.pFree_work;
	G.pFree_work = G.pFree_work + (UINT)G.pRoom->nSprite_max * 4;
}

/* DS 0x80049ad0 (Psp_init1) */
/* STRICT */
void Psp_init1(void)
{
	TSPRT *pPrim1;		/* start of the second primitive buffer; reused as the base of the new free work pointer */

	pPsp_prim[0] = (TSPRT *)G.pFree_work;
	pPrim1 = (TSPRT *)(G.pFree_work + (UINT)G.pRoom->nSprite_max * 0x20);
	pPsp_prim[1] = pPrim1;
	G.pFree_work = (UCHAR *)(pPrim1 + G.pRoom->nSprite_max);
}

/*
 * Cut sprite table layout (USHORT stream):
 *   [0]              group count
 *   [1]              (high half of first word) total sprite count
 *   group header x4: [0] sprite count, [1] unused, [2] x offset, [3] y offset
 *   sprite records:  uv, xy (x low byte, y high byte), otz, wh
 *                    wh == 0 -> 6-word record: uv, xy, otz, 0, w, h
 *                    otherwise w = h = wh
 */
/* DS 0x80049b1c (Psp_set) */
void Psp_set(void)
{
	register PSP *pSprite;
	register UCHAR *pRec, *pGrp;	/* pRec: current sprite record; pGrp: current group header in the cut table */
	register ULONG spr_cnt, xy, uvc, wh, idx, grp_cnt;	/* spr_cnt: sprites left in the group; idx: sprite work index, counts down; grp_cnt: groups left, also the group id */
	register ULONG *pPrim;		/* word pointer into the primitive being written */

	pGrp = (UCHAR *)G.pRoom->pRcut[G.SaveData.Cut_no].pSp;

	if (*(ULONG *)pGrp == 0xFFFFFFFF) {
		G.pRoom->nSprite = 0;
		return;
	}

	G.pRoom->nSprite = *(ULONG *)pGrp >> 16;

	idx = spr_cnt = G.pRoom->nSprite;
	pSprite = pPsp_work;
	do {
		pSprite->be_flg = 0;
		pSprite++;
		spr_cnt--;
	} while (spr_cnt);

	grp_cnt = *(USHORT *)pGrp;
	pGrp += 4;
	pRec = pGrp + grp_cnt * 8;

	while (grp_cnt) {
		spr_cnt = *(USHORT *)pGrp;
		do {
			spr_cnt--;
			idx--;
			pSprite--;
			pSprite->be_flg = 1;
			pSprite->id = grp_cnt;
			pSprite->otz = *(USHORT *)(pRec + 4);

			/* uv word, with the 0x78000000 attribute bits added */
			uvc = *(USHORT *)pRec + 0x78000000;

			/* x = record byte 2 + group x offset (low half); y = record byte 3 + group y offset (high half) */
			xy = (pRec[2] + *(SHORT *)(pGrp + 4)) + ((pRec[3] + *(SHORT *)(pGrp + 6)) << 16);

			if (!*(USHORT *)(pRec + 6)) {
				/* explicit width and height in the two following halfwords */
				wh = *(USHORT *)(pRec + 10);
				wh = (wh << 16) + *(USHORT *)(pRec + 8);
				pRec += 12;
			} else {
				/* width and height both taken from the halfword at +6 */
				wh = (*(USHORT *)(pRec + 6) << 16) | *(USHORT *)(pRec + 6);
				pRec += 8;
			}

			/* both primitive buffers get the same sprite: word 1 is the 0x65 textured sprite command with neutral RGB, word 2 xy, word 3 uv, word 4 wh */
			pPrim = (ULONG *)&pPsp_prim[0][idx].sprt;
			pPrim[1] = 0x65808080;
			pPrim[2] = xy;
			pPrim[3] = uvc;
			pPrim[4] = wh;
			pPrim = (ULONG *)&pPsp_prim[1][idx].sprt;
			pPrim[1] = 0x65808080;
			pPrim[2] = xy;
			pPrim[3] = uvc;
			pPrim[4] = wh;
		} while (spr_cnt);
		pGrp += 8;
		grp_cnt--;
	}
}

/* DS 0x80049ca8 (Psp_trans) */
void Psp_trans(void)
{
	register ULONG nsp;
	register DR_MODE *mode;
	register SPRT *sprt;
	register PSP *pSprite;
	register ULONG *Flg;

	SetGeomOffset(0xa0, 0x78);

	Flg = G.SaveData.Pri_be_flg[G.SaveData.Cut_no];
	pSprite = pPsp_work;
	nsp = G.pRoom->nSprite;
	pSprite += nsp;
	if (nsp) do {
		nsp--;
		pSprite--;
		if ((pSprite->be_flg & 1) && Flg_ck(Flg, pSprite->id)) {
			mode = &pPsp_prim[G.Cbuf_id][nsp].mode;
			sprt = &pPsp_prim[G.Cbuf_id][nsp].sprt;
			SetSprt(sprt);
			SetDrawMode(mode, 1, 0, 0x95, 0);
			MargePrim(mode, sprt);
			AddPrim(G.pOt1 + (USHORT)pSprite->otz, mode);
		}
	} while (nsp);
}

/* DS 0x80049df0 (Psp_ctr) */
/* STRICT */
void Psp_ctr(UCHAR psp_id, UCHAR st)
{
	PSP  *pPsp;
	UINT  nsp;
	ULONG nsp_total;
	ULONG Stk_rsv[2];		/* 8-byte stack block (addiu sp,-8), never accessed */
	(void)Stk_rsv;

	nsp_total = G.pRoom->nSprite;
	nsp   = 0;
	pPsp  = pPsp_work;
	if (nsp_total != 0) {
		do {
			if (pPsp->id == psp_id) {
				pPsp->be_flg = st;
			}
			nsp++;
			pPsp++;
		} while (nsp < nsp_total);
	}
}
