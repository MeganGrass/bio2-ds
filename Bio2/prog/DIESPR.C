/*
 * DIESPR.C - Death demo sprite / blood effect work (overlay DIEDEMO)
 * Resident Evil 2 (SLUS-00748) decompilation
 * Source: D:\Bio2\prog\DIESPR.C
 *
 * Overlay DIEDEMO:: 0x80190000 - 0x801938c7 (DS retail)
 *
 * Die_spr_move_main / _hold / _erase / _end are ported from the DIEDEMO.BIN
 * bytes (DS 0x80191bac, 0x801921d8, 0x8019255c, 0x801929c0). They are not in
 * the Ghidra function index, so each body was decoded by hand and compared
 * against the bytes.
 */

#include "TYPES.H"
#include <INLINE_C.H>
#include <LIBCD.H>
#include <LIBGPU.H>
#include <LIBGS.H>
#include <LIBGTE.H>
#include <LIBSND.H>
#include <MEMORY.H>
#include <TYPES.H>
#include "DIESPR.H"
#include "DIEDEMO.H"
#include "CD.H"
#include "SCE1.H"
#include "SND.H"
#include "ST_SUB00.H"
#include "SUB.H"
#include "MAIN.H"
#include "FILECODE.H"
#include "flag.h"
#include "DIVCHK.H"

/* ------------------------------------------------------------------ */
/* Static data                                                         */
/* ------------------------------------------------------------------ */

/* DS 0x80193840 (Camera): Die_spr_move passes Camera.View_p (DS 0x80193844) and Camera.View_r (DS 0x80193850) to Set_view */
RCUT Camera = { 0, 0x683c, { 240, 1008, 88 }, { 240, -792, 88 }, 0 };

/* Sprite state dispatch table, DS 0x80193860, indexed by pDiespr->Rno */
static void (*Die_spr_tbl[4])(void) = {
	Die_spr_move_main,      /* 0x80191bac */
	Die_spr_move_hold,      /* 0x801921d8 */
	Die_spr_move_erase,     /* 0x8019255c */
	Die_spr_move_end,       /* 0x801929c0 */
};

/* Sprite work pointer, DS 0x801938c4 (points at DS 0x801ad000). NOTE: retail
   (src-retail/prog/diespr.c:237, diedemo.c:19) declares this a PLAIN global,
   not static. TRIED TWICE, BOTH CONFIRMED CATASTROPHIC, closed, do not
   retry without new evidence: (1) non-static alone -- words_diff
   1321->3324/3634, size +4->+16; (2) non-static together with Diedemo's
   pCutinfo also reverted to a struct member (see DIEDEMO.H) -- still
   3340/3634, +8. PSYLINK's common-symbol hash-ordering
   (project-g-shift-root-cause-2026-11-04) is exactly as fragile for this
   overlay as for the main EXE, and the Ghidra-decompiled retail
   diedemo.h:2042 struct shape (pCutinfo folded into DIEDEMO) is apparently
   a decompiler artifact, not retail's real memory layout: a decompiler
   cannot tell "a struct's trailing field" from "the next separate global
   with zero padding" when both are accessed through the same base
   register, and the empirical (DS-wins) result says it's the latter here.
   Stays `static`; Diedemo.pCutinfo stays a separate pCam_cutinfo static in
   DIEDEMO.C, matching this tree's pre-existing (correct) form. */
static DIESPR *pDiespr;


/* ------------------------------------------------------------------ */
/* Initialise sprite work area: map TIM, set up GT4/FT4 primitives    */
/* ------------------------------------------------------------------ */
/* DS 0x801915b8 (Die_spr_init) */
void Die_spr_init(void)
{
	G.Ctpage = 0x15;
	G.Cclut  = 0x1f;
	Mapping_tim((ULONG *)0x80198000 /* DS 0x80198000 (Bg_img_buf) */);
	pDiespr = (DIESPR *)Die_spr_work;
	pDiespr->Rno = 0;
	pDiespr->Ctr = 0;
	Die_spr_move_init();
	if ((G.System_flg & 0x800) == 0) {
		Die_blood_move_init();
	}
}

/* ------------------------------------------------------------------ */
/* Per-frame sprite dispatcher: set view matrix then call state handler */
/* ------------------------------------------------------------------ */
/* DS 0x8019162c (Die_spr_move) */
void Die_spr_move(void)
{
	MATRIX *pWs;

	Set_view(Camera.View_p, Camera.View_r);
	SetGeomScreen(0xd0);
	pWs = &GsWSMATRIX;
	gte_SetRotMatrix((MATRIX *)&GsWSMATRIX);
	gte_SetTransMatrix((MATRIX *)pWs);
	(*Die_spr_tbl[pDiespr->Rno])();
	if ((G.System_flg & SYS_DIE_BLOOD) != 0) {
		Die_blood_move_main();
	}
}

/* ------------------------------------------------------------------ */
/* Set up the 2 x 16x16 POLY_GT4 grid, grid vertices and distances     */
/* ------------------------------------------------------------------ */
/* DS 0x801916f4 (Die_spr_move_init) */
/* CODEGEN: Same grid setup as DS (GT4 quads, vertex and colour words, distance table, Free and Move_start); pDiespr is read from our own bss slot where DS reads 0x801938c4, and constant loads are scheduled differently. */
void Die_spr_move_init(void)
{
	short     Ctr3;
	short     Ctr2;
	short     Ctr1;
	UCHAR    Wx;
	UCHAR    Wy;
	char      Tx;
	char      Ty;
	int       Rot;
	int       Dx;
	int       Dz;
	int       Vz;
	POLY_GT4 *p;

	for (Ctr3 = 0; Ctr3 < 2; Ctr3++) {
		Wy = 0;
		p  = &pDiespr->Pgt4[Ctr3][0];
		for (Ctr2 = 0; Ctr2 < 17; Ctr2++) {
			Wx = 0;
			for (Ctr1 = 0; Ctr1 < 17; Ctr1++) {
				if (Ctr3 != 0) {
					pDiespr->Pos[Ctr1][Ctr2].vx = Ctr1 * 0x1e;
					pDiespr->Pos[Ctr1][Ctr2].vz = Ctr2 * 11;
					Rot = rcos(Ctr1 << 12);
					Dx  = (short)(0xf0 - Ctr1 * 0x1e);
					Vz  = (int)(USHORT)pDiespr->Pos[Ctr1][Ctr2].vz + (Rot >> 9);
					pDiespr->Pos[Ctr1][Ctr2].vz = (short)Vz;
					pDiespr->Pos[Ctr1][Ctr2].vy = 0x212;
					Dz  = (short)(0x58 - Vz);
					pDiespr->Dist[Ctr1][Ctr2] = (short)SquareRoot0((long)(Dx * Dx + Dz * Dz));
				}
				if ((Ctr2 != 0x10) && (Ctr1 != 0x10)) {
					SetPolyGT4(p);
					Tx = 0x10;
					p->tpage = 0xb5;
					p->clut = 0x7fc0;
					*(ULONG *)&p->r0 = 0x3e202020;
					*(ULONG *)&p->r1 = 0x3e202020;
					*(ULONG *)&p->r2 = 0x3e202020;
					do {
						*(ULONG *)&p->r3 = 0x3e202020;
					} while (0);
					if (Ctr1 == 0xf) {
						Tx = 0x0f;
					}
					Ty = 0x04;
					if (Ctr2 == 0xf) {
						Ty = 0x03;
					}
					p->u2 = Wx;
					p->u0 = Wx;
					p->v0 = Wy;
					p->u1 = Tx + Wx;
					p->v1 = Wy;
					p->v2 = Wy + Ty;
					p->u3 = Tx + Wx;
					p->v3 = Wy + Ty;
					p++;
					Wx += 0x10;
				}
			}
			Wy += 4;
		}
	}

	pDiespr->Free4      = 0x0f;
	do {
		pDiespr->Free2      = 0;
	} while (0);
	pDiespr->Blood_flg  = 0;
	pDiespr->Free5      = 1;
	pDiespr->Move_start = (G.System_flg & SYS_DIE_BLOOD) ? 0x34 : 0x16;
}

/* ------------------------------------------------------------------ */
/* Set up 3 x 2 x 16x8 POLY_FT4 blood particle primitives              */
/* ------------------------------------------------------------------ */
/* DS 0x801919f4 (Die_blood_move_init) */
/* CODEGEN: Same blood quad writes as DS (SetPolyFT4 per quad, tpage, clut, colour word, texture coordinates); DS also spills a1 across the call and copies Wx before the add, it compiles to 107 words where DS has 110 */
void Die_blood_move_init(void)
{
	SHORT     Ctr1;
	SHORT     Ctr2;
	SHORT     Ctr3;
	SHORT     Ctr4;
	char      Tx;
	char      Ty;
	UCHAR     Wx;
	UCHAR     Wy;
	POLY_FT4 *pBlood;

	for (Ctr4 = 0; Ctr4 < 3; Ctr4++) {
		for (Ctr3 = 0; Ctr3 < 2; Ctr3++) {
			Wy     = 0x40;
			pBlood = &pDiespr->Blood[Ctr4][Ctr3][0][0];
			for (Ctr2 = 0; Ctr2 < 16; Ctr2++) {
				Wx = 0;
				for (Ctr1 = 0; Ctr1 < 8; Ctr1++) {
					SetPolyFT4(pBlood);
					pBlood->tpage = 0x95;
					pBlood->clut = 0x7fc0;
					*(ULONG *)&pBlood->r0 = 0x2c000000;
					Tx = 0x20;
					if (Ctr1 == 7) {
						Tx = 0x1f;
					}
					Ty = 8;
					if (Ctr2 == 0xf) {
						Ty = 7;
					}
					pBlood->u2 = Wx;
					pBlood->u0 = Wx;
					pBlood->v0 = Wy;
					pBlood->u1 = Tx + Wx;
					pBlood->v1 = Wy;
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

/* ------------------------------------------------------------------ */
/* Die_spr_move_main helper: colour step for one grid vertex            */
/* Die_spr_move_main grid sizes (17x17 vertices, 16x16 quads) and the frame
 * count after Move_start at which the state advances to Die_spr_move_hold. */
#define DIE_SPR_GRID_VERTS      17
#define DIE_SPR_GRID_QUADS      16
#define DIE_SPR_MAIN_END_FRAMES 48

/* ------------------------------------------------------------------ */
/* Per-frame grid update: vertices fall by Free4, Free4 steps down on   */
/* the Free5 cycle, each 16x16 quad is projected with the GTE and its   */
/* vertex colours brighten by distance, then it is added to the OT.     */
/* Free2 counts frames from the Die_spr_move_init start; after           */
/* Move_start + 48 frames it resets Free2 and advances Rno to hold.      */
/* ------------------------------------------------------------------ */
/* DS 0x80191bac (Die_spr_move_main) */
/* STRICT */
void Die_spr_move_main(void)
{
	SVECTOR   V[4];
	short     Row;
	short     Col;
	short     r0;
	LONG      v;
	UCHAR     b;
	POLY_GT4 *pPgt4;
	POLY_GT4 *pPgt4_u;

	pDiespr->Free2++;
	if ((SHORT)pDiespr->Free2 < (SHORT)pDiespr->Move_start) {
		return;
	}

	for (Row = 0; Row < DIE_SPR_GRID_VERTS; Row++) {
		for (Col = 0; Col < DIE_SPR_GRID_VERTS; Col++) {
			if (pDiespr->Free4 != 0) {
				pDiespr->Pos[Col][Row].vy += pDiespr->Free4;
			}
		}
	}

	if (--pDiespr->Free5 == 0) {
		switch (pDiespr->Free4) {
		case 4:
			pDiespr->Free5 = 3;
			break;
		case 3:
			pDiespr->Free5 = 5;
			break;
		case 2:
			pDiespr->Free5 = 8;
			break;
		default:
			pDiespr->Free5 = 1;
			break;
		}
		/* Free4 steps down to 0 */
		pDiespr->Free4 = (pDiespr->Free4 != 0) ? (pDiespr->Free4 - 1) : 0;
	}

	pPgt4   = &pDiespr->Pgt4[G.Cbuf_id][0];
	pPgt4_u = &pDiespr->Pgt4[G.Cbuf_id ^ 1][0];
	for (Row = 0; Row < DIE_SPR_GRID_QUADS; Row++) {
		for (Col = 0; Col < DIE_SPR_GRID_QUADS; Col++) {
			/* Quad corners: V[0]=Pos[Col][Row], V[1]=Pos[Col+1][Row],
			 * V[2]=Pos[Col][Row+1], V[3]=Pos[Col+1][Row+1]. */
			V[0] = (&pDiespr->Pos[Col][0])[Row];
			V[1] = (&pDiespr->Pos[Col + 1][0])[Row];
			V[2] = (&pDiespr->Pos[Col][0])[Row + 1];
			V[3] = (&pDiespr->Pos[Col + 1][0])[Row + 1];

			gte_ldv3(&V[0], &V[1], &V[2]);
			gte_rtpt();
			/* r0 = frames since Move_start; it scales the vz offsets of the staged vertices below */
			r0 = (SHORT)(pDiespr->Free2 - pDiespr->Move_start);
			gte_stsxy3((long *)&pPgt4->x0, (long *)&pPgt4->x1, (long *)&pPgt4->x2);
			gte_ldv0(&V[3]);
			gte_rtps();
			gte_stsxy((long *)&pPgt4->x3);

			V[0].vz += (r0 * Row) >> 1;
			V[1].vz += (r0 * Row) >> 1;
			V[2].vz += (r0 * (Row + 1)) >> 1;
			V[3].vz += (r0 * (Row + 1)) >> 1;

			/* Each vertex colour is written to the current and the other buffer */
			v = (255 - pDiespr->Dist[Col][Row]) / 28 + pPgt4->r0;
			b = (UCHAR)v;
			if ((SHORT)v > 250) {
				b = 250;
			}
			pPgt4->r0 = b;
			pPgt4_u->r0 = b;
			v = (255 - pDiespr->Dist[Col + 1][Row]) / 28 + pPgt4->r1;
			b = (UCHAR)v;
			if ((SHORT)v > 250) {
				b = 250;
			}
			pPgt4->r1 = b;
			pPgt4_u->r1 = b;
			v = (255 - pDiespr->Dist[Col][Row + 1]) / 28 + pPgt4->r2;
			b = (UCHAR)v;
			if ((SHORT)v > 250) {
				b = 250;
			}
			pPgt4->r2 = b;
			pPgt4_u->r2 = b;
			v = (255 - pDiespr->Dist[Col + 1][Row + 1]) / 28 + pPgt4->r3;
			b = (UCHAR)v;
			if ((SHORT)v > 250) {
				b = 250;
			}
			pPgt4->r3 = b;
			pPgt4_u->r3 = b;

			AddPrim(G.pOt0 + 5, pPgt4);
			pPgt4++;
			pPgt4_u++;
		}
	}

	if ((SHORT)pDiespr->Free2 > (SHORT)pDiespr->Move_start + DIE_SPR_MAIN_END_FRAMES) {
		pDiespr->Free2 = 0;
		pDiespr->Rno++;
	}
}

/* ------------------------------------------------------------------ */
/* Hold state (225 instructions, DS 0x801921d8-0x8019255b): wobble the  */
/* grid vz values, project the 16x16 GT4 quads of buffer Cbuf_id into  */
/* the OT, then count Free2 frames and advance Rno after 61 (0x3d).    */
/* ------------------------------------------------------------------ */
/* DS 0x801921d8 (Die_spr_move_hold) */
void Die_spr_move_hold(void)
{
	SHORT     Ctr1;
	SHORT     Ctr2;
	SHORT     Ctr3;
	SVECTOR   p0;
	SVECTOR   p1;
	SVECTOR   p2;
	SVECTOR   p3;
	POLY_GT4 *pPgt4;

	pPgt4 = &pDiespr->Pgt4[G.Cbuf_id][0];

	/* Phase 1: Row 15 (odd Col) gets vz += Rnd()&1 at Pos[Col][15]. Row 12
	 * (even Col) gets vz += Rnd()&1 at Pos[Col][12..16] when Free2 is odd. */
	for (Ctr2 = 0; Ctr2 < 17; Ctr2++) {
		for (Ctr1 = 0; Ctr1 < 17; Ctr1++) {
			if ((Ctr2 == 15) && ((Ctr1 & 1) != 0)) {
				/* Ctr2 is 15 here */
				pDiespr->Pos[Ctr1][Ctr2].vz += (Rnd() & 1);
			}
			if ((Ctr2 == 12) && ((Ctr1 & 1) == 0) && ((pDiespr->Free2 & 1) != 0)) {
				for (Ctr3 = Ctr2; Ctr3 < 17; Ctr3++) {
					pDiespr->Pos[Ctr1][Ctr3].vz += (Rnd() & 1);
				}
			}
		}
	}

	/* Phase 2: project each quad of Pgt4[Cbuf_id] (pPgt4 advances one POLY_GT4 per
	 * quad, 256 quads), then AddPrim into G.pOt0+5. */
	for (Ctr2 = 0; Ctr2 < 16; Ctr2++) {
		for (Ctr1 = 0; Ctr1 < 16; Ctr1++) {
			p0 = (&pDiespr->Pos[Ctr1][0])[Ctr2];
			p1 = (&pDiespr->Pos[Ctr1 + 1][0])[Ctr2];
			p2 = (&pDiespr->Pos[Ctr1][0])[Ctr2 + 1];
			p3 = (&pDiespr->Pos[Ctr1 + 1][0])[Ctr2 + 1];

			gte_ldv3(&p0, &p1, &p2);
			gte_rtpt();
			gte_stsxy3((long *)&pPgt4->x0, (long *)&pPgt4->x1, (long *)&pPgt4->x2);
			gte_ldv0(&p3);
			gte_rtps();
			gte_stsxy((long *)&pPgt4->x3);
			AddPrim(G.pOt0 + 5, pPgt4);
			pPgt4++;
		}
	}

	/* Phase 3: Free2 counts frames; at 61 it resets and Rno advances to the
	 * next state. */
	pDiespr->Free2++;
	if ((SHORT)pDiespr->Free2 >= 61) {
		pDiespr->Free2 = 0;
		pDiespr->Rno++;
	}
}

/* ------------------------------------------------------------------ */
/* Erase state (281 instructions, DS 0x8019255c-0x801929bc): rebuild    */
/* the 17x17 grid heights with rsin(), then darken and project the      */
/* 16x16 POLY_GT4 quads of group G.Cbuf_id; Free2 > 200 moves Rno on. */
/* ------------------------------------------------------------------ */
#define DIE_ERASE_WAVE_BIAS	0x29f	/* added to the wave quotient (DS 0x8019255c) */
#define DIE_ERASE_LAST_FRAME	200	/* Free2 above this advances Rno (DS 0x8019255c) */
/* DS 0x8019255c (Die_spr_move_erase) */
void Die_spr_move_erase(void)
{
	SHORT     Ctr1;
	SHORT     Ctr2;
	LONG      Dist;
	LONG      Rot;
	LONG      Vy;
	LONG      Rgb;
	LONG      Sub;
	UCHAR     b;
	SVECTOR   p0;
	SVECTOR   p1;
	SVECTOR   p2;
	SVECTOR   p3;
	POLY_GT4 *pPgt4;

	/* Wave height: vy += (short)((rsin(Dist*0x40 + Free2*-0x80) >> 6) * Free2 / (Dist*0x14/0xff + 0x50)) + 0x29f.
	 * The divisor is variable and signed, so DIV_S keeps the DS zero and overflow traps. Free2 is
	 * read again after the rsin call; vy is cleared first and accumulated. */
	for (Ctr2 = 0; Ctr2 < 17; Ctr2++) {
		for (Ctr1 = 0; Ctr1 < 17; Ctr1++) {
			pDiespr->Pos[Ctr1][Ctr2].vy = 0;
			Dist = pDiespr->Dist[Ctr1][Ctr2];
			Rot  = rsin((Dist * 0x40) + ((SHORT)pDiespr->Free2 * -0x80)) >> 6;
			Rot *= (SHORT)pDiespr->Free2;
			DIV_S(Vy, Rot, (Dist * 20 / 255) + 80);
			pDiespr->Pos[Ctr1][Ctr2].vy += (SHORT)Vy + DIE_ERASE_WAVE_BIAS;
		}
	}

	pPgt4 = &pDiespr->Pgt4[G.Cbuf_id][0];
	for (Ctr2 = 0; Ctr2 < 16; Ctr2++) {
		for (Ctr1 = 0; Ctr1 < 16; Ctr1++) {
			p0 = (&pDiespr->Pos[Ctr1][0])[Ctr2];
			p1 = (&pDiespr->Pos[Ctr1 + 1][0])[Ctr2];
			p2 = (&pDiespr->Pos[Ctr1][0])[Ctr2 + 1];
			p3 = (&pDiespr->Pos[Ctr1 + 1][0])[Ctr2 + 1];

			gte_ldv3(&p0, &p1, &p2);
			gte_rtpt();
			gte_stsxy3((long *)&pPgt4->x0, (long *)&pPgt4->x1, (long *)&pPgt4->x2);
			gte_ldv0(&p3);
			gte_rtps();
			gte_stsxy((long *)&pPgt4->x3);

			/* darken each vertex colour by its grid distance, clamped at 0 */
			Sub = (255 - pDiespr->Dist[Ctr1][Ctr2]) >> 5;
			Rgb = pPgt4->r0 - Sub;
			b = (UCHAR)Rgb;
			if (Rgb < 0) {
				b = 0;
			}
			pPgt4->r0 = b;
			Sub = (255 - pDiespr->Dist[Ctr1 + 1][Ctr2]) >> 5;
			Rgb = pPgt4->r1 - Sub;
			b = (UCHAR)Rgb;
			if (Rgb < 0) {
				b = 0;
			}
			pPgt4->r1 = b;
			Sub = (255 - pDiespr->Dist[Ctr1][Ctr2 + 1]) >> 5;
			Rgb = pPgt4->r2 - Sub;
			b = (UCHAR)Rgb;
			if (Rgb < 0) {
				b = 0;
			}
			pPgt4->r2 = b;
			Sub = (255 - pDiespr->Dist[Ctr1 + 1][Ctr2 + 1]) >> 5;
			Rgb = pPgt4->r3 - Sub;
			b = (UCHAR)Rgb;
			if (Rgb < 0) {
				b = 0;
			}
			pPgt4->r3 = b;

			AddPrim(G.pOt0 + 5, pPgt4);
			pPgt4++;
		}
	}

	pDiespr->Free2++;
	if ((SHORT)pDiespr->Free2 > DIE_ERASE_LAST_FRAME) {
		pDiespr->Free2 = 0;
		pDiespr->Rno++;
	}
}

/* ------------------------------------------------------------------ */
/* Per-frame end state (16 instructions, DS 0x801929c0-0x801929fc):     */
/* Free2 counts frames; after 181 (0xb5) it resets Free2 and Rno to 0.  */
/* ------------------------------------------------------------------ */
/* DS 0x801929c0 (Die_spr_move_end) */
/* STRICT */
void Die_spr_move_end(void)
{
	pDiespr->Free2++;
	if ((SHORT)pDiespr->Free2 >= 181) {
		pDiespr->Free2 = 0;
		pDiespr->Rno   = 0;
	}
}

/* ------------------------------------------------------------------ */
/* Per-frame: project blood quads via GTE, fade by Ctr, add to OT      */
/* Progress percent Pct = 100 - Ctr (the retail "local_50" value).     */
/* ------------------------------------------------------------------ */
/* DS 0x80192a00 (Die_blood_move_main) */
/* STRICT */
void Die_blood_move_main(void)
{
	SHORT     Ctr;    /* progress percent: 100 - pDiespr->Ctr */
	SHORT     Ctr1;   /* column of the 16x16 grid, step 2 */
	SHORT     Ctr2;   /* row */
	SHORT     Ctr3;   /* blood group, 0 to 2 */
	LONG      Tvy;    /* vy of the four vertices */
	SVECTOR   p0;
	SVECTOR   p1;
	SVECTOR   p2;
	SVECTOR   p3;
	POLY_FT4 *pBlood;
	LONG      Amp;    /* wave amplitude from two rcos terms */

	Ctr = (SHORT)(100 - pDiespr->Ctr);
	if ((SsVabTransCompleted(0) != 0) && (Ctr == 100)) {
		Snd_se_stad(0x4000000, (VECTOR *)0x0);
	}

	if ((G.System_flg & 0x800) == 0) {
		if (Ctr < 0) {
			return;
		}
		for (Ctr3 = 0; Ctr3 < 3; Ctr3++) {
			pBlood = &pDiespr->Blood[Ctr3][G.Cbuf_id][0][0];
			for (Ctr2 = 0; Ctr2 < 16; Ctr2++) {
				for (Ctr1 = 0; Ctr1 < 16; Ctr1 += 2) {
					p0 = (&pDiespr->Pos[Ctr1][0])[Ctr2];
					p1 = (&pDiespr->Pos[Ctr1 + 2][0])[Ctr2];
					p2 = (&pDiespr->Pos[Ctr1][0])[Ctr2 + 1];
					p3 = (&pDiespr->Pos[Ctr1 + 2][0])[Ctr2 + 1];

					switch (Ctr3) {
					case 0:
						if ((SHORT)pDiespr->Ctr < 5) {
							pBlood->r0 = (UCHAR)((SHORT)pDiespr->Ctr * 40);
							Tvy = (SHORT)pDiespr->Ctr * (SHORT)pDiespr->Ctr * 14 + 360;
						} else {
							pBlood->r0 = 200;
							Tvy = 600;
						}
						p0.vx += 90;
						p1.vx += 90;
						p2.vx += 90;
						p3.vx += 90;
						break;
					case 1: {
						/* each case keeps its own block-local progress value */
						LONG t1 = (SHORT)(pDiespr->Ctr - 4);
						if (t1 >= 0) {
							if (t1 < 5) {
								pBlood->r0 = (UCHAR)(t1 * 40);
								Tvy = t1 * t1 * 14 + 200;
							} else {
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
					case 2: {
						LONG t2 = (SHORT)(pDiespr->Ctr - 9);
						if (t2 >= 0) {
							if (t2 < 3) {
								pBlood->r0 = (UCHAR)(t2 * 40);
								Tvy = t2 * t2 * 10 + 160;
							} else {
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

					if (pBlood->r0 != 0) {
						p0.vy = (short)Tvy;
						p1.vy = (short)Tvy;
						p2.vy = (short)Tvy;
						p3.vy = (short)Tvy;
						p0.vz *= 2;
						p1.vz *= 2;
						p2.vz *= 2;
						p3.vz *= 2;

						if ((SHORT)pDiespr->Ctr > 20) {
							/* DS adds 0x1000 to the second rcos result: written as (a + 0x1000) + b the compiler does the same */
							Amp = (rcos(Ctr3 * 0x10000 + Ctr1 * 0x40) + 0x1000)
								+ rcos((Ctr3 * 7 + Ctr1) * 0x100);
							Amp = Amp / 320;
							Amp *= (SHORT)pDiespr->Ctr - 20;
							switch ((Ctr1 >> 1) & 3) {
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
							if (Ctr2 == 15) {
								p2.vz += Amp >> 4;
								p3.vz += Amp >> 4;
							}
						}

						gte_ldv3(&p0, &p1, &p2);
						gte_rtpt();
						gte_stsxy3((long *)&pBlood->x0, (long *)&pBlood->x1, (long *)&pBlood->x2);
						gte_ldv0(&p3);
						gte_rtps();

						if (Ctr < 41) {
							SetSemiTrans(pBlood, 1);
							pBlood->r0 = (UCHAR)(Ctr * 6);
							if (Ctr < 20) {
								pDiespr->Blood_flg = 1;
								pBlood->tpage = 0xb5;
								pBlood->r0 = (UCHAR)(Ctr * 3);
							}
						}
						gte_stsxy((long *)&pBlood->x3);
						AddPrim(G.pOt0 + 6, pBlood);
					}
					pBlood++;
				}
			}
		}
	}
	pDiespr->Ctr++;
}

/* ------------------------------------------------------------------ */
/* Load death sprite file from CD by player/enemy type                 */
/* ------------------------------------------------------------------ */
/* DS 0x801932b0 (Die_spr_load) */
/* STRICT */
void Die_spr_load(void)
{
	UCHAR die_type;

	die_type = G.Player.Id;
	if (((G.System_flg & SYS_DIE_BLOOD) == 0) && ((G.Status_flg & STAT_SUB_PLAYER) != 0) && (G.pEnemy[1]->Routine_0 == 3)) {
		Diedemo.Phase = 1;
		die_type = 0x0e;
		if ((G.pEnemy[1]->Id & 4) != 0) {
			die_type = 0x0f;
		}
	}

	/* DS passes the load address 0x80198000 (Bg_img_buf) as a constant */
	/* retail (src-retail/prog/diespr.c:866-895): case 0 and default are two
	   SEPARATE arms with the identical Cd_read call duplicated literally (no
	   fallthrough) -- same project idiom as SPL_SCE.C's Spl_sce04/05/0e case-0
	   duplication (wave 17): the compiler's cross-jump pass re-merges the two
	   identical bodies at no size cost, but the duplicated source reference is
	   what makes "DIED00.DIE" the FIRST string literal the compiler sees, so
	   it lands first in .rdata (retail's actual layout). Collapsing this to a
	   single "case 0x00: default:" arm, like this file used to, makes
	   "DIED00.DIE" the LAST literal instead, rotating the whole 7-entry
	   DIED0x.DIE string table by one slot relative to retail. Case order
	   below also now matches retail's source order (case 0 first). */
	switch (die_type) {
	case 0x00:
		Cd_read(DIED00_DIE, (ULONG *)0x80198000, 1, (UCHAR *)"DIED00.DIE");
		break;
	case 0x01:
	case 0x03:
	case 0x05:
	case 0x07:
	case 0x09:
		Cd_read(DIED01_DIE, (ULONG *)0x80198000, 1, (UCHAR *)"DIED01.DIE");
		break;
	case 0x0e:
		Cd_read(DIED0E_DIE, (ULONG *)0x80198000, 1, (UCHAR *)"DIED0E.DIE");
		break;
	case 0x0f:
		Cd_read(DIED0F_DIE, (ULONG *)0x80198000, 1, (UCHAR *)"DIED0F.DIE");
		break;
	case 0x0c:
		Cd_read(DIED0C_DIE, (ULONG *)0x80198000, 1, (UCHAR *)"DIED0C.DIE");
		break;
	case 0x0d:
		Cd_read(DIED0D_DIE, (ULONG *)0x80198000, 1, (UCHAR *)"DIED0D.DIE");
		break;
	case 0x0b:
		Cd_read(DIED0B_DIE, (ULONG *)0x80198000, 1, (UCHAR *)"DIED0B.DIE");
		break;
	default:
		Cd_read(DIED00_DIE, (ULONG *)0x80198000, 1, (UCHAR *)"DIED00.DIE");
		break;
	}
}

/* ------------------------------------------------------------------ */
/* Copy VAB header and open sound bank for death sounds                */
/* ------------------------------------------------------------------ */
/* DS 0x80193424 (Die_snd_trans) */
/* CODEGEN: Same memcpy, VAB header, SsVabClose and VAB open sequence as DS; the pEdt_adr[4] store (0x800dbb88, read only by Snd_se_walk) comes before the Vab_id test that DS does first, and the two addresses differ. */
void Die_snd_trans(ULONG Size)
{
	CHAR *pVab_id4;

	/* DS 0x801a4220 (Die_vh_src) and DS 0x801a4e88 (Die_vb_buf) are addressed with lui/ori constants */
	memcpy(Arms_edt_buf, (UCHAR *)0x801a4220, Size);
	/* DS keeps &Vab_id[4] in a register for the test and the store before the open loop only */
	pVab_id4 = &Vab_id[4];
	__asm__("" : "=r"(pVab_id4) : "0"(pVab_id4));
	pVh_tbl[4] = (ULONG *)(Arms_edt_buf + EDT_VAB_OFS(Arms_edt_buf, Size));
	/* pEdt_adr[4] is read only by Snd_se_walk, so the store may precede the SsVabClose block */
	pEdt_adr[4] = (EDT_TABLE_WORK *)Arms_edt_buf;
	if (-1 < (signed char)*pVab_id4) {
		SsVabClose((short)(signed char)*pVab_id4);
		*(signed char *)pVab_id4 = -1;
	}
	do {
		Vab_id[4] = SsVabOpenHeadSticky((UCHAR *)pVh_tbl[4], 4, 0x1020);
	} while ((signed char)Vab_id[4] == -1);
	SsVabTransBody((UCHAR *)0x801a4e88, (short)(signed char)Vab_id[4]);
}
