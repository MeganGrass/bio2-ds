/*
 * TRANS.C - Effect sprite and primitive transform routines
 * Resident Evil 2 (SLUS-00748) decompilation
 * Source: D:\Bio2\prog\TRANS.C
 */
#include "TYPES.H"
#include "CONFIG.H"
#include "ROOM.H"
#include <ASM.H>
#include <INLINE_C.H>
#include <LIBGPU.H>
#include <LIBGS.H>
#include <LIBGTE.H>
#include <TYPES.H>
#include "TRANS.h"
#include "DIEDEMO.H"
#include "ESP.H"
#include "MAIN.H"
#include "MD_SUB.H"
#include "ST_SUB00.H"
#include "flag.h"
#include "DIVCHK.H"

/* GTE commands issued as the real cop2 words with no nop padding (the INLINE_C.H _b macros leave a placeholder word) */
#define Gte_rtps_cop2() __asm__ volatile ("cop2 0x0180001")
#define Gte_rtpt_cop2() __asm__ volatile ("cop2 0x0280030")

/* DS 0x800c4418 (Trans): transform work buffer, 2 x 384 POLY_FT4 plus the keep pointer; the file bytes are all zero */
TRANS Trans;

/* DS 0x800ab218 (Poly_ft4_count): written by Prim_trans; the file bytes are all zero */
ULONG Poly_ft4_count = 0;

/* Per-frame transform step: runs the effect sprite pass, then records the high-water mark of polygons used
 * this frame in the current buffer (Poly_ft4_count), so the buffer size can be checked. */
/* DS 0x80077874 (Prim_trans) */
VOID Prim_trans(VOID)
{
	auto SVECTOR Svec;				// FFFFFFF0		// 8 bytes
	register ULONG D0;
	register ULONG D1;
	register ULONG D2;
	(void)Svec;		/* unused; retail Prim_trans frame 0x20 needs this slot */

	Eff_sprt_trans();
	D0 = (ULONG)Trans.pPoly_ft4_keep;
	D1 = (ULONG)Trans.Prim_poly_ft4[G.Cbuf_id];
	D2 = 40;
	D0 = (D0 - D1) / D2;
	if (Poly_ft4_count < D0) {
		Poly_ft4_count = D0;
	}
}

/* Start the current frame's polygon list: the keep pointer is set to the head of this buffer's
 * POLY_FT4 array (double-buffered by Cbuf_id). */
/* DS 0x800778f8 (Trans_pointer_set) */
/* STRICT */
VOID Trans_pointer_set(VOID)
{
	Trans.pPoly_ft4_keep = Trans.Prim_poly_ft4[G.Cbuf_id];
}

/* Load the world-screen matrix (rotation, then translation) into the GTE. */
/* DS: no standalone function holds this pair. Eff_sprt_trans (DS 0x80077924) calls SetRotMatrix (DS 0x8008dd34)
 * with &GsWSMATRIX (DS 0x800dcba8) and then SetTransMatrix (DS 0x8008ddc4), so the sequence is inlined there. */
static inline void Trans_ws_set(void)
{
	SetRotMatrix(&GsWSMATRIX);
	SetTransMatrix(&GsWSMATRIX);
}

/* Effect sprite pass: each active ESP work item is turned into POLY_FT4 quads. Each item goes through
 * Esp_trans_main or Esp_trans_3d (the branch depends on the item's animation sequence), both with the
 * projection for this frame. */
/* DS 0x80077924 (Eff_sprt_trans) */
/* Effect sprite pass: statement order, locals and the address-encoding temporaries follow the byte-matching retail source. */
VOID Eff_sprt_trans(VOID)
{
	register POLY_FT4 * pP;				// 40 bytes
	auto POLY_FT4 * pP_limit;			// FFFFFFA8		// 40 bytes
	register ESP_WORK * pEff;			// 124 bytes
	register SSEQUENCE * pAseq;			// 8 bytes
	auto VCUT * pCcut;					// FFFFFFB0		// 20 bytes
	register ULONG nSpr;
	auto ULONG * pOt;					// FFFFFFB8
	auto LONG Proj;						// FFFFFFC0
	register ULONG D0;
	register ULONG D1;
	register ULONG D2;
	register ULONG Be_flg;
	auto ULONG Flg;						// FFFFFFC8
	auto MATRIX m;						// FFFFFF38		// 32 bytes
	auto MATRIX workm;					// FFFFFF58		// 32 bytes
	auto MATRIX workm2;					// FFFFFF78		// 32 bytes
	auto VECTOR Vec;					// FFFFFF98		// 16 bytes
	__complex__ unsigned long matrix_address;	/* retail: consumed selector/matrix address encodings and packet-row/table displacements */
	__complex__ unsigned long global_address;	/* retail: immutable G address consumed by table setup and final cursor decoding */

	pP = Trans.pPoly_ft4_keep;

	__real__ matrix_address = ((ULONG)&G.Cbuf_id + 0x20000UL) ^ (ULONG)&Esp[96];
	D0 = *(UCHAR *)((__real__ matrix_address ^ (ULONG)&Esp[96]) - 0x20000UL);
	__imag__ matrix_address = D0 << 4;
	__imag__ matrix_address -= D0;
	__imag__ matrix_address <<= 10;
	pP_limit = (POLY_FT4 *)((ULONG)&Trans.Prim_poly_ft4[0][384] + __imag__ matrix_address);

	__real__ matrix_address = (G.pRoom)->Cut[G.SaveData.Cut_no].ViewR;
	Proj = __real__ matrix_address >> 7;

	pCcut = G.Cccut;
	__real__ matrix_address = D0 * sizeof(G.Ot1[0]);
	__real__ matrix_address += (ULONG)&((tagGLOBAL *)0)->Ot1;
	__real__ global_address = (ULONG)&G;
	pOt = (ULONG *)(__real__ global_address + __real__ matrix_address);

	pEff = &Esp[96];

	SetRotMatrix(&GsWSMATRIX);
	__real__ matrix_address = ((ULONG)&GsWSMATRIX + 0x10000UL) ^ (ULONG)pEff;
	SetTransMatrix((MATRIX *)((__real__ matrix_address ^ (ULONG)pEff) - 0x10000UL));

loop_start:									// 800779E8
	pEff--;
	D0 = pEff->Pos_x;
	D1 = pEff->Pos_y;
	D2 = pEff->Pos_z;
	workm.t[0] = D0;
	workm.t[1] = D1;
	do {
		workm.t[2] = D2;
		Be_flg = pEff->Be_flg;
		pAseq = pEff->pAnmseq + pEff->Anm_cnt;
		nSpr = (ULONG)pAseq->nSpr;
		if ((Be_flg & 0xa000) != 0xa000) goto loop_check;
	} while (0);
	if (Hit_ck_point4((VECTOR *)workm.t, pCcut) == 0 || nSpr == 0) goto loop_check;

	if ((Be_flg & 0x1000) != 0) {
		D0 = 0x2e;
	} else {
		D0 = 0x2c;
	}
	D1 = (ULONG)pAseq->Twh;
	D2 = (ULONG)pAseq->pGp;
	if ((Be_flg & 0x200) != 0) {
		{
			workm.t[0] = (LONG)pEff->Hot_x + (LONG)pEff->Mov_x;
			workm.t[1] = (LONG)pEff->Hot_y + (LONG)pEff->Mov_y;
			workm.t[2] = (LONG)pEff->Hot_z + (LONG)pEff->Mov_z;
			RotMatrix((SVECTOR *)&pEff->Cdir_x, &workm);
			CompM((MATRIX *)pEff->m, &workm, &workm2);
			CompM(&GsWSMATRIX, &workm2, &m);
			gte_SetRotMatrix(&m);
			gte_SetTransMatrix(&m);
			if ((G.Status_flg & STAT_MIRROR_MATRIX) != 0) {
				if (pP + nSpr + nSpr >= pP_limit) { pEff->Be_flg = 0; goto loop_check; }
				Esp_trans_3d(pP, pEff, D1, nSpr, Proj, pOt, D0, D2);
				pP += nSpr;
				Vec.vx = (LONG)pEff->Pos_x;
				Vec.vy = (LONG)pEff->Pos_y;
				Vec.vz = (LONG)pEff->Pos_z;
				if (Mirror_in_view((G.pRoom)->pRcut + G.SaveData.Cut_no, G.Mirror_flg, (VECTOR *)&Vec) != 0) {
					CompM(&GsMWSMATRIX, &workm2, &m);
					gte_SetRotMatrix(&m);
					gte_SetTransMatrix(&m);
					Esp_trans_3d(pP, pEff, D1, nSpr, Proj, pOt, D0, D2);
					pP += nSpr;
				}
			} else {
				if (pP + nSpr >= pP_limit) { pEff->Be_flg = 0; goto loop_check; }
				Esp_trans_3d(pP, pEff, D1, nSpr, Proj, pOt, D0, D2);
				pP += nSpr;
			}
			Flg = 1;
		}
	} else {
		if (Flg != 0) {
			gte_SetRotMatrix((MATRIX *)&GsWSMATRIX);
			gte_SetTransMatrix((MATRIX *)&GsWSMATRIX);
			Flg = 0;
		}
		if ((G.Status_flg & STAT_MIRROR_MATRIX) != 0) {
			if (pP + nSpr + nSpr >= pP_limit) { pEff->Be_flg = 0; goto loop_check; }
			Esp_trans_main(pP, pEff, D1, nSpr, Proj, pOt, D0, D2);
			pP += nSpr;
			Vec.vx = (LONG)pEff->Pos_x;
			Vec.vy = (LONG)pEff->Pos_y;
			Vec.vz = (LONG)pEff->Pos_z;
			if (Mirror_in_view((G.pRoom)->pRcut + G.SaveData.Cut_no, G.Mirror_flg, (VECTOR *)&Vec) != 0) {
				gte_SetRotMatrix((MATRIX *)&GsMWSMATRIX);
				gte_SetTransMatrix((MATRIX *)&GsMWSMATRIX);
				Esp_trans_main(pP, pEff, D1, nSpr, Proj, pOt, D0, D2);
				pP += nSpr;
				Flg = 1;
			}
		} else {
			if (pP + nSpr >= pP_limit) { pEff->Be_flg = 0; goto loop_check; }
			Esp_trans_main(pP, pEff, D1, nSpr, Proj, pOt, D0, D2);
			pP += nSpr;
		}
	}

loop_check:
	/* DS 0x80077E84 */
	if (pEff != Esp) goto loop_start;
	pP_limit = (POLY_FT4 *)((ULONG)pP + 0x100UL);
	pP_limit = (POLY_FT4 *)((ULONG)pP_limit ^ __real__ global_address);
	Trans.pPoly_ft4_keep = (POLY_FT4 *)(((ULONG)pP_limit ^ __real__ global_address) - 0x100UL);
}

/* DS 0x80077ed0 (Esp_trans_main) */
/* STRICT: uses the SDK's one-argument gte_stsz (retail's own reconstruction names the wrong 3-arg
 * gte_stsz3 macro), the raw-address D3/pOld_prim reuse for the OT-link loop, and Xsize/Ysize corner
 * pairing x0|y_near, x1|y_near, x0|y_far, x1|y_far — the prior body had real logic bugs here (a
 * variable mixup and an extra unneeded local set), not just a different register schedule. */
VOID Esp_trans_main(register POLY_FT4 * pP, register ESP_WORK * pEff, register ULONG Def_size, register ULONG nSpr, LONG Projection, register ULONG * pOt, register ULONG H_clarity, register ULONG pG_offset)
{
	register SPRITEGp * pSpGp;			// 4 bytes
	register LONG Xsize;
	register LONG Ysize;
	register LONG Def_size_s;
	auto LONG D0;						// FFFFFFEC
	auto LONG D1;						// FFFFFFE8
	register LONG D2;
	register LONG D3;
	register ULONG Clut;
	register ULONG Tpage;
	register LONG Hot_x;
	register LONG Hot_y;
	register ULONG Mag_x;
	register ULONG Mag_y;
	register ULONG * pOld_prim;

	gte_ldv0((SVECTOR *)&pEff->Pos_x);
	Def_size_s = (LONG)Def_size << 8;
	D3 = pEff->Mag;
	gte_rtps_b();
	D2 = (LONG)Def_size * D3 * Projection;
	D0 = nSpr;
	pSpGp = pEff->pSprg + pG_offset;
	Clut = (ULONG)pEff->Clut << 16;
	Tpage = (ULONG)pEff->Tpage << 16;
	gte_stsz((long *)&D1);
	D3 = (LONG)pP;
	if ((D1 >> 9) == 0) return;
	if ((ULONG)D1 > 0x7fff) D1 = 0x7fff;
	pOld_prim = pOt + (D1 >> 5);

loop_addprim:								// 80077F8C
	*(ULONG *)D3 = (*pOld_prim & 0xffffff) | 0x9000000;
	*pOld_prim = (ULONG)D3 & 0xffffff;
	D3 += 0x28;
	if (--D0) goto loop_addprim;

	gte_stsxy((long *)&D0);
	Hot_x = D0 << 16;
	Hot_y = D0 & 0xffff0000;
	DIV_S(D0, D2, D1 << 4);		/* DS: signed div with break checks */
	Xsize = D0 * pEff->Transx;
	Ysize = D0 * pEff->Transy;
	DIV_U(Mag_x, (ULONG)Xsize, Def_size);	/* DS: divu */
	DIV_U(Mag_y, (ULONG)Ysize, Def_size);
	if (Mag_x > 0x1ffff) Def_size--;
	if (Mag_y > 0x1ffff) Def_size_s -= 0x100;

loop_start:									// 8007808C
	pP->code = H_clarity;
	D2 = pSpGp->Ofsx;
	D3 = pSpGp->Ofsy;
	D0 = Hot_x + D2 * Mag_x;
	D1 = Hot_y + D3 * Mag_y;
	D2 = D0 + Xsize;
	D3 = D1 + Ysize;
	D0 = (ULONG)D0 >> 16;
	D1 &= 0xffff0000;
	D2 = (ULONG)D2 >> 16;
	D3 &= 0xffff0000;
	*(LONG *)&pP->x0 = D0 | D1;
	*(LONG *)&pP->x1 = D2 | D1;
	*(LONG *)&pP->x2 = D0 | D3;
	*(LONG *)&pP->x3 = D2 | D3;
	D0 = pSpGp->U;
	D1 = (LONG)pSpGp->V << 8;
	D2 = D0 + Def_size;
	D3 = D1 + Def_size_s;
	*(LONG *)&pP->u0 = D0 | D1 | Clut;
	*(LONG *)&pP->u1 = D2 | D1 | Tpage;
	*(LONG *)&pP->u2 = D0 | D3;
	*(LONG *)&pP->u3 = D2 | D3;
	pP++;
	pSpGp++;
	if (--nSpr) goto loop_start;
}

/* DS 0x80078174 (Esp_trans_3d) */
/* STRICT */
VOID Esp_trans_3d(register POLY_FT4 * pP, register ESP_WORK * pEff, register ULONG Def_size, register ULONG nSpr, LONG Projection, ULONG * pOt, ULONG H_clarity, ULONG pG_offset)
{
	register SPRITEGp * pSpGp;
	register LONG D0;
	register LONG D1;
	register LONG D2;
	register LONG D3;
	register ULONG Clut;
	register ULONG Tpage;
	auto ULONG Otz;						// FFFFFFE0
	auto SVECTOR Svec[4];				// FFFFFFC0		// 32 bytes
	register ULONG * A0;				// pOt entry of the polygon
	register LONG Mag_x;
	register LONG Mag_y;
	register LONG Size_x;
	register LONG Size_y;

	pSpGp = pEff->pSprg + pG_offset;

	/* The CLUT and texture page ids sit in the high halfword of the words that hold the uv pairs. */
	Clut = pEff->Clut << 16;
	Tpage = pEff->Tpage << 16;
	Projection >>= 4;

	/* Magnification in x and y from the effect's scale factors. */
	D1 = pEff->Mag * Projection;
	Mag_x = (D1 * pEff->Transx) >> 12;
	Mag_y = (D1 * pEff->Transy) >> 12;
	/* The width and height of the sprite on screen: the size scaled by the magnification. */
	Size_x = (Def_size * Mag_x) >> 12;
	Size_y = (Def_size * Mag_y) >> 12;
	/* The texture offset to the far edge is the size minus one. */
	Def_size--;

	Svec[0].vz = 0;
	Svec[1].vz = 0;
	Svec[2].vz = 0;
	Svec[3].vz = 0;

loop_start:
	/* Ofsx and Ofsy are signed sprite offsets, so their bytes are read as signed values. */
	D0 = (pSpGp->Ofsx * Mag_x) >> 12;
	D1 = (pSpGp->Ofsy * Mag_y) >> 12;

	Svec[0].vx = D0;
	Svec[0].vy = D1;

	gte_ldv0(&Svec[0]);

	D2 = D0 + Size_x;
	D3 = D1 + Size_y;

	/* RTPS transforms vertex 0 (Svec[0]); the _b form has no nop padding. */
	gte_rtps_b();

	Svec[1].vx = D2;
	Svec[1].vy = D1;
	Svec[2].vx = D0;
	Svec[2].vy = D3;
	Svec[3].vx = D2;
	Svec[3].vy = D3;

	/* D0 and D1 hold the texture coordinate of corner 0 (U low, V high); D2 and D3 are the far corner. */
	D0 = pSpGp->U;
	D1 = pSpGp->V << 8;
	D2 = D0 + Def_size;
	D3 = D1 + (Def_size << 8);

	gte_stsxy((long *)&pP->x0);
	gte_stszotz((long *)&Otz);
	gte_ldv3(&Svec[1], &Svec[2], &Svec[3]);

	/* The depth is clamped to the largest ordering-table slot. */
	if (Otz >= 0x2000) Otz = 0x1fff;

	/* RTPT transforms vertices 1 to 3. */
	gte_rtpt_b();

	/* Depths below 128 are inside the near clip plane: the sprite is not drawn. */
	if ((Otz >> 7) == 0) return;
	*(long *)&pP->u0 = D0 | D1 | Clut;
	*(long *)&pP->u1 = D2 | D1 | Tpage;
	*(long *)&pP->u2 = D0 | D3;
	*(long *)&pP->u3 = D2 | D3;
	pP->code = H_clarity;

	/* The ordering-table slot for this depth. */
	A0 = pOt + (Otz >> 3);
	/* Tag word: the slot's old link in the low 24 bits and the POLY_FT4 length of 9 words in the high byte. */
	pP->tag = (*A0 & 0xFFFFFF) | 0x09000000;
	/* The slot now links to this polygon. */
	*A0 = (unsigned long)pP & 0xFFFFFF;

	pSpGp++;

	gte_stsxy3((long *)&pP->x1, (long *)&pP->x2, (long *)&pP->x3);
	pP++;
	if (--nSpr) goto loop_start;
}

/* Initialise both polygon buffers: 0x300 POLY_FT4 entries are cleared to their default tag, colour
 * (0x80 grey) and code, then the keep pointer is reset. */
/* DS 0x800783b4 (Trans_work_init) */
/* STRICT */
VOID Trans_work_init(VOID)
{
	register POLY_FT4 * pP2;
	register ULONG D2;

	pP2 = (POLY_FT4 *)Trans.Prim_poly_ft4;
	D2 = 0x300;
	do {
		pP2->tag  = 0x9000000;
		*(ULONG *)&pP2->r0 = 0x2c808080;	/* r0 g0 b0 = 0x80, code = 0x2c (',') as one word, as DS */
		pP2++;
		D2--;
	} while (D2 != 0);
	Trans_pointer_set();
}
