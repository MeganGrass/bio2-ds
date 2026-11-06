/*
 * JOINT.C - Enemy joint, parts transform and joint motion module
 * Resident Evil 2 (SLUS-00748) decompilation
 * Source: D:\Bio2\prog\JOINT.C
 */
#include "TYPES.H"
#include "GTE_OPS.H"
#include <ASM.H>
#include <INLINE_C.H>
#include <LIBGPU.H>
#include <LIBGS.H>
#include <GTEMAC.H>
#include <LIBGTE.H>
#include <LIBSPU.H>
#include <MALLOC.H>
#include <STDIO.H>
#include <TYPES.H>
#include "JOINT.h"
#include "DOOR.H"
#include "EM_SUB.H"
#include "ESP.H"
#include "ESP_R.H"
#include "MAIN.H"
#include "MD_SUB.H"
#include "SCA.H"
#include "ST_SUB00.H"
#include "SUB.H"

/* Frame record head at a frame address (retail Joint_move_p 0x80029e10: lh 0x2 at the frame, scaled by Parts0_pos_y) */
typedef struct tagKAN_FRAME {
	SHORT Pos_x;		/* +0x00 low half of the first frame word (J_seq, J_seq2: Pos_x) */
	SHORT Pos_y;		/* +0x02 high half of the first frame word */
	SHORT Pos_z;		/* +0x04 low half of the second frame word (J_seq, J_seq2: Pos_z) */
	SHORT Unk_06;		/* +0x06 high half of the second frame word (not read) */
	UINT  Unk_08;		/* +0x08 third frame word; pRot_a = Fr+8 in Joint_move_p (retail 0x80029ef8: addiu s2,s0,-0x4) */
	UINT  Unk_0c;		/* +0x0c first packed rotation word, pRot_w (retail 0x80029ee8: addiu s0,s0,0xc) */
} KAN_FRAME;

/* Byte lanes of one packed rotation word. The group is 9 words holding 8 parts of 12-bit x, y, z fields.
   The field meanings are not in the retail names, so the bytes are Unk_xx (byte offset in the word). */
typedef struct tagKAN_ROT_LANES {
	UCHAR Unk_00;		/* +0 bits 0-7 of the word */
	UCHAR Unk_01;		/* +1 bits 8-15 */
	UCHAR Unk_02;		/* +2 bits 16-23 */
	UCHAR Unk_03;		/* +3 bits 24-31, low 8 bits of a 12-bit Z field (J_seq). Retail 0x80029f6c: lbu v1,0x3(s0), s0 = pRot_w */
} KAN_ROT_LANES;

/* Joint_trans2 - 0x80027160
   Transforms enemy object parts using rotation/scale matrices.
   Handles super-matrix composition, light setup, and dispatches
   per-part rendering (ko_joint_trans2 / ko_joint_trans3).
   Be_flg and pPos are the 3rd/4th arguments (Ghidra a2/a3).
*/
/* DS 0x80027160 (Joint_trans2) */
/* STRICT */
void Joint_trans2(ENEMY_WORK *pEm, PARTS_W *pP_ptr, ULONG Be_flg, VECTOR *pPos)
{
	VECTOR v;
	MATRIX M;
	UCHAR i;

	if ((Be_flg & 0x2000000) != 0) {
		RotMatrix((SVECTOR *)&pEm->Cdir_x, &M);
		if ((Be_flg & 0x1000000) != 0) {
			M.t[0] = pEm->Pos_x;
			M.t[1] = pEm->Pos_y;
			M.t[2] = pEm->Pos_z;
			CompM((MATRIX *)pEm->pSuper, &M, (MATRIX *)pEm->M);
		}
		else {
			gte_SetRotMatrix((MATRIX *)pEm->pSuper);
			gte_ldclmv(&M);
			gte_rtir();
			gte_stclmv((MATRIX *)pEm->M);
			/* columns 2 and 3 */
			gte_ldclmv((MATRIX *)&M.m[0][1]);
			gte_rtir();
			gte_stclmv((MATRIX *)&pEm->M[0][1]);
			gte_ldclmv((MATRIX *)&M.m[0][2]);
			gte_rtir();
			gte_stclmv((MATRIX *)&pEm->M[0][2]);
		}
	}
	else {
		RotMatrix((SVECTOR *)&pEm->Cdir_x, (MATRIX *)pEm->M);
	}

	if ((Be_flg & 0x800) != 0) {
		v.vx = (LONG)pEm->Size;
		v.vy = (LONG)pEm->Size;
		v.vz = (LONG)pEm->Size;
		ScaleMatrix((MATRIX *)pEm->M, &v);
	}

	Set_light((VECTOR *)pP_ptr->Workm.t);
	SetColorMatrix((MATRIX *)&COLORMATRIX);

	i = pEm->Parts_num;
	if (Hit_ck_point4(pPos, G.Cccut) != 0 && (Be_flg & 0x80000) == 0) {
		do {
			if ((pP_ptr->Be_flg & 1) != 0) {
				ko_joint_trans2(pEm, pP_ptr, pP_ptr->Be_flg, &pP_ptr->Workm);
			}
			pP_ptr++;
		} while (--i != 0);
		return;
	}

	do {
		ULONG be = pP_ptr->Be_flg;
		if ((be & 0x9000) != 0) {
			if ((be & 1) != 0) {
				ko_joint_trans2(pEm, pP_ptr, be, &pP_ptr->Workm);
			}
		}
		else if ((be & 1) != 0) {
			ko_joint_trans3(pEm, pP_ptr, be, &pP_ptr->Workm);
		}
		pP_ptr++;
	} while (--i != 0);
}

/* A MATRIX rotation part (3x3 shorts plus pad) viewed as five words, as DS copies it. */
typedef struct { ULONG w[5]; } MAT_ROT_W;

/* ko_joint_trans2 - 0x80027434
   Per-part transform with lighting, optional scaling, attribute-driven
   sort-dispatch (SortGT3_neo / SortGT4_neo / Bomb / Ryu variants).
*/
/* DS 0x80027434 (ko_joint_trans2) */
/* STRICT: retail's variable-reuse shape for the GTE ldclmv/stclmv sequences, gte_MulMatrix0() for the
 * lighting block, pointer-arithmetic packet indexing, and five separate word stores (not one struct copy)
 * for the be_flg&0x800 parent-scale MAT_ROT_W fill — every one of these changes codegen only. */
void ko_joint_trans2(ENEMY_WORK *pEm, PARTS_W *pP_ptr, ULONG be_flg, MATRIX *wm)
{
	MATRIX lm, *pSuper, *pM;
	VECTOR sv, *v1;
	ULONG  Att;
	ULONG  Poly_rgb;
	UCHAR  *c0, *c1, *c2;
	POLY_GT3 *pPacket;
	POLY_GT4 *pPacket2;
	TMD_MEM *tmd;
	TMD_MEM *tmd2;

	pSuper = (MATRIX *)pP_ptr->pSuper;
	pM     = (MATRIX *)pP_ptr->M;

	if ((*pP_ptr->pOya_parts & 0x21) == 0x20) {
		pP_ptr->Be_flg = 0x20;
		return;
	}

	if ((be_flg & 0x40) == 0) {
		gte_SetRotMatrix(pSuper);
		gte_SetTransMatrix(pSuper);
		gte_ldclmv(pM);
		gte_rtir();
		c0 = (UCHAR *)pM + 2;
		c1 = (UCHAR *)wm + 2;
		gte_stclmv(wm);
		gte_ldclmv(c0);
		gte_rtir();
		c0 = (UCHAR *)pM + 4;
		c2 = (UCHAR *)wm + 4;
		gte_stclmv(c1);
		gte_ldclmv(c0);
		gte_rtir();
		v1 = (VECTOR *)&pP_ptr->Pos_x;
		gte_stclmv(c2);
		gte_ldlv0(v1);
		gte_rt();
		v1 = (VECTOR *)wm->t;
		gte_stlvnl(v1);
	}

	if ((be_flg & 0x800) != 0) {
		/* parent scale: Size_x, Size_y, Size_z of the parent part (retail offsets 0x8c, 0x8e, 0x90); DS reloads pOya_parts for each product */
		/* DS copies the part rotation (3x3 shorts plus pad) as five separate word-pair assignments,
		   interleaved by the scheduler with the Pos*Size products below rather than as one block copy */
		*(LONG *)&lm.m[0][0] = *(LONG *)&pP_ptr->M[0][0];
		*(LONG *)&lm.m[0][2] = *(LONG *)&pP_ptr->M[0][2];
		*(LONG *)&lm.m[1][1] = *(LONG *)&pP_ptr->M[1][1];
		*(LONG *)&lm.m[2][0] = *(LONG *)&pP_ptr->M[2][0];
		*(LONG *)&lm.m[2][2] = *(LONG *)&pP_ptr->M[2][2];
		lm.t[0] = (pP_ptr->Pos_x * ((PARTS_W *)pP_ptr->pOya_parts)->Size_x) >> 12;
		lm.t[1] = (pP_ptr->Pos_y * ((PARTS_W *)pP_ptr->pOya_parts)->Size_y) >> 12;
		lm.t[2] = (pP_ptr->Pos_z * ((PARTS_W *)pP_ptr->pOya_parts)->Size_z) >> 12;
		CompM(pSuper, &lm, wm);
	}

	if ((be_flg & 0x20) != 0)
		Parts_down(pP_ptr, wm);

	/* lighting */
	gte_MulMatrix0(&LIGHTMATRIX, wm, &lm);
	gte_SetLightMatrix(&lm);

	if ((be_flg & 0x1000) != 0) {
		Set_light((VECTOR *)wm->t);
		MulMatrix0(&LIGHTMATRIX, wm, &lm);
		SetLightMatrix(&lm);
		Set_light((VECTOR *)pEm->pSin_parts_ptr->Workm.t);
	}

	gte_SetRotMatrix(&GsWSMATRIX);
	gte_SetTransMatrix(&GsWSMATRIX);
	gte_ldclmv(wm);
	gte_rtir();
	c0 = (UCHAR *)wm + 2;
	c1 = (UCHAR *)&lm + 2;
	tmd = (TMD_MEM *)pP_ptr->pTmd;
	gte_stclmv(&lm);
	gte_ldclmv(c0);
	gte_rtir();
	c0 = (UCHAR *)wm + 4;
	c2 = (UCHAR *)&lm + 4;
	tmd2 = (TMD_MEM *)pP_ptr->pTmd2;
	gte_stclmv(c1);
	gte_ldclmv(c0);
	gte_rtir();
	v1 = (VECTOR *)wm->t;
	Poly_rgb = pP_ptr->Poly_rgb;
	Att = pP_ptr->Attribute;
	gte_stclmv(c2);
	gte_ldlv0(v1);
	gte_rt();
	v1 = (VECTOR *)lm.t;
	pPacket  = (POLY_GT3 *)pP_ptr->pPacket  + G.Cbuf_id;
	pPacket2 = (POLY_GT4 *)pP_ptr->pPacket2 + G.Cbuf_id;
	gte_stlvnl(v1);

	if ((be_flg & 0x400) != 0) {
		sv.vx = pP_ptr->Size_x;
		sv.vy = pP_ptr->Size_y;
		sv.vz = pP_ptr->Size_z;
		ScaleMatrix(&lm, &sv);
	}

	if ((be_flg & 0x2000) != 0) {
		sv.vx = pP_ptr->Size_x;
		sv.vy = pP_ptr->Size_y;
		sv.vz = pP_ptr->Size_z;
		/* identity, stored as five words (m00|m01, m02|m10, m11|m12, m20|m21, m22|pad) */
		((MAT_ROT_W *)lm.m)->w[0] = 0x1000;
		((MAT_ROT_W *)lm.m)->w[1] = 0;
		((MAT_ROT_W *)lm.m)->w[2] = 0x1000;
		((MAT_ROT_W *)lm.m)->w[3] = 0;
		((MAT_ROT_W *)lm.m)->w[4] = 0x1000;
		ScaleMatrix(&lm, &sv);
		MulMatrix0(&lm, wm, &lm);
		/* DS copies the translation as a 16-byte VECTOR (the fourth word lands on the dead sv) */
		*(VECTOR *)lm.t = *(VECTOR *)wm->t;
		CompM(&GsWSMATRIX, &lm, &lm);
	}

	if ((be_flg & 0x8000) != 0) {
		if (Hit_ck_point4((VECTOR *)pP_ptr->Workm.t, G.Cccut) == 0)
			be_flg |= 0x4000;
	}

	gte_SetRotMatrix(&lm);
	gte_SetTransMatrix(&lm);

	if ((be_flg & 0x4000) == 0) {
		if ((be_flg & 0x18) == 0) {
			SortGT3_neo(tmd,  pPacket,  Poly_rgb, (Att & 2) >> 1);
			SortGT4_neo(tmd2, pPacket2, Poly_rgb, (Att & 2) >> 1);
			if ((be_flg & 0x80) != 0)
				Model_color_plus((MODEL_WORK *)&pP_ptr->Attribute, *(ULONG *)pP_ptr->Free, *(ULONG *)&pP_ptr->Free[2]);
			return;
		}
		if ((be_flg & 8) != 0) {
			Bomb_Parts_SortGT3(tmd,  pPacket,  pP_ptr);
			Bomb_Parts_SortGT4(tmd2, pPacket2, pP_ptr);
		}
		if ((be_flg & 0x10) != 0) {
			Ryu_Parts_SortGT3(tmd,  pPacket,  pP_ptr, (Att & 2) >> 1);
			Ryu_Parts_SortGT4(tmd2, pPacket2, pP_ptr, (Att & 2) >> 1);
		}
	}

	if ((be_flg & 8) != 0)
		Parts_bomb(pP_ptr);
	else if ((be_flg & 0x10) != 0)
		Parts_ryu(pP_ptr);
}

/* SortGT3_neo - 0x80027bec
   Sorts textured gouraud-shaded triangle primitives into the OT.
   Control flow mirrors the DS loop: s1/s2 are re-read from the next
   primitive after every rejected/accepted triangle.
*/
/* DS 0x80027bec (SortGT3_neo) */
/* STRICT */
void SortGT3_neo(TMD_MEM *pT_head, POLY_GT3 *bp, ULONG Cv, ULONG D0)
{
	SVECTOR *ver_p;
	SHORT *prim_p;
	ULONG *nor_p;
	ULONG n_poly;
	ULONG sp;
	ULONG *ot;
	SVECTOR *s0, *s1, *s2, *s3;

	ver_p = (SVECTOR *)pT_head->ver_top;
	prim_p = (SHORT *)pT_head->prim_top;
	ot = G.Ot1[G.Cbuf_id];
	/* The top byte of the colour word is written into the stack slot of Cv; gte_ldrgb reads the word from there. */
	((UCHAR *)&Cv)[3] = 0x34 | (D0 << 1);
	n_poly = pT_head->n_poly;

	gte_ldrgb((CVECTOR *)&Cv);

	s3 = ver_p + prim_p[1];
	s1 = ver_p + prim_p[3];
	s2 = ver_p + prim_p[5];

Loop0:
	if (n_poly == 0) {
		return;
	}
Loop1:
	gte_ldv3(s3, s1, s2);
	prim_p += 6;
	n_poly--;
	gte_rtpt_b();
	nor_p = pT_head->nor_top;
	s0 = (SVECTOR *)nor_p + prim_p[-6];
	s1 = (SVECTOR *)nor_p + prim_p[-4];
	s2 = (SVECTOR *)nor_p + prim_p[-2];
	gte_nclip_b();
	s3 = ver_p + prim_p[1];
	gte_stopz((long *)&sp);
	if ((int)sp < 1) {
		bp += 2;
		s1 = ver_p + prim_p[3];
		s2 = ver_p + prim_p[5];
		goto Loop0;
	}
	gte_avsz3_b();
	gte_stsxy3_gt3(&bp->tag);
	gte_stotz((long *)&sp);
	gte_ldv3(s0, s1, s2);
	gte_ncct();
	s1 = ver_p + prim_p[3];
	s2 = ver_p + prim_p[5];
	if ((int)sp < 8) {
		bp += 2;
		goto Loop0;
	}
	if ((int)sp >= 0x2000) sp = 0x1fff;
	{
		ULONG *pOT = ot + ((sp >> 3) & 0x3ff);
		sp = *pOT;
		*pOT = (ULONG)bp & 0xffffff;
		bp->tag = (sp & 0xffffff) | 0x9000000;
		bp += 2;
		gte_strgb3_gt3(bp - 2);
	}
	if (n_poly != 0) {
		goto Loop1;
	}
}

/* SortGT4_neo - 0x80027dbc
   Sorts textured gouraud-shaded quad primitives into the OT.
*/
/* DS 0x80027dbc (SortGT4_neo) */
/* STRICT */
void SortGT4_neo(TMD_MEM *pT_head, POLY_GT4 *bp, ULONG Cv, ULONG D0)
{
	ULONG n_poly;
	SVECTOR *ver_p;
	short *prim_p;
	ULONG *ot, *pOT;
	long sp;
	SVECTOR *s0, *s1, *s2, *s3;

	ver_p = (SVECTOR *)pT_head->ver_top;
	prim_p = (short *)pT_head->prim_top;

	ot = G.Ot1[G.Cbuf_id];
	/* The top byte of the colour word is written into the stack slot of Cv; gte_ldrgb reads the word from there. */
	((UCHAR *)&Cv)[3] = (UCHAR)((D0 << 1) | 0x3c);
	n_poly = pT_head->n_poly;

	s3 = ver_p + prim_p[1];
	s1 = ver_p + prim_p[3];
	s2 = ver_p + prim_p[5];

	gte_ldrgb(&Cv);

Loop0:
	if (n_poly == 0) return;

Loop1:
	gte_ldv3(s3, s1, s2);

	prim_p += 8;
	n_poly--;

	gte_rtpt_b();

	s3 = ver_p + prim_p[1];

	gte_nclip_b();

	s0 = ver_p + prim_p[-1];

	gte_stopz(&sp);

	if (sp < 0) {
		bp += 2;

		s1 = ver_p + prim_p[3];
		s2 = ver_p + prim_p[5];

		goto Loop0;
	}

	gte_stsxy3_gt4(bp);

	gte_ldv0(s0);
	gte_rtps();

	s0 = (SVECTOR *)pT_head->nor_top + prim_p[-2];

	gte_ldv0(s0);
	gte_nccs();

	s0 = (SVECTOR *)pT_head->nor_top + prim_p[-8];
	s1 = (SVECTOR *)pT_head->nor_top + prim_p[-6];
	s2 = (SVECTOR *)pT_head->nor_top + prim_p[-4];

	gte_avsz4_b();

	gte_stsxy(&bp->x3);
	gte_strgb(&bp->r3);
	gte_stotz(&sp);

	gte_ldv3(s0, s1, s2);
	gte_ncct();

	s1 = ver_p + prim_p[3];
	s2 = ver_p + prim_p[5];

	if (sp < 8) {
		bp += 2;
		goto Loop0;
	}

	if (sp >= 0x2000)
		sp = 0x1fff;

	pOT = ot + (((ULONG)sp >> 3) & 0x3ff);
	sp = *pOT;
	*pOT = (ULONG)bp & 0xffffff;
	bp->tag = (sp & 0xffffff) | 0xc000000;
	bp += 2;

	gte_strgb3_gt4(bp - 2);

	if (n_poly) goto Loop1;
}

/* ko_joint_trans3 - 0x80027ff0
   Simplified per-part transform (no lighting/scaling path).
   Handles parts_bomb / parts_ryu dispatch only.
*/
/* DS 0x80027ff0 (ko_joint_trans3) */
/* STRICT */
void ko_joint_trans3(ENEMY_WORK *pEm, PARTS_W *pP_ptr, ULONG be_flg, MATRIX *wm)
{
	MATRIX lm, *pSuper, *pM;  VECTOR v, *v1;
	MATRIX *pSrc, *pDst1, *pDst2;  PARTS_W *pO;

	pSuper = (MATRIX *)pP_ptr->pSuper;
	pM = (MATRIX *)pP_ptr->M;
	pO = (PARTS_W *)pP_ptr->pOya_parts;

	if ((pO->Be_flg & 0x21) == 0x20) {
		pP_ptr->Be_flg = 0x20;
		return;
	}

	if (!(be_flg & 0x40)) {
		gte_SetRotMatrix(pSuper);
		gte_SetTransMatrix(pSuper);
		gte_ldclmv(pM);
		gte_rtir();
		pSrc = (MATRIX *)&pM->m[0][1];
		pDst1 = (MATRIX *)&wm->m[0][1];
		gte_stclmv(wm);
		gte_ldclmv(pSrc);
		gte_rtir();
		pSrc = (MATRIX *)&pM->m[0][2];
		pDst2 = (MATRIX *)&wm->m[0][2];
		gte_stclmv(pDst1);
		gte_ldclmv(pSrc);
		gte_rtir();
		v1 = (VECTOR *)&pP_ptr->Pos_x;
		gte_stclmv(pDst2);
		gte_ldlv0(v1);
		gte_rt();
		v1 = (VECTOR *)wm->t;
		gte_stlvnl(v1);
	}

	if (be_flg & 0x20)
		Parts_down(pP_ptr, wm);

	gte_SetRotMatrix(&GsWSMATRIX);
	gte_SetTransMatrix(&GsWSMATRIX);
	gte_ldclmv(wm);
	gte_rtir();
	pSrc = (MATRIX *)&wm->m[0][1];
	pDst1 = (MATRIX *)&lm.m[0][1];
	gte_stclmv(&lm);
	gte_ldclmv(pSrc);
	gte_rtir();
	pSrc = (MATRIX *)&wm->m[0][2];
	pDst2 = (MATRIX *)&lm.m[0][2];
	gte_stclmv(pDst1);
	gte_ldclmv(pSrc);
	gte_rtir();
	v1 = (VECTOR *)wm->t;
	gte_stclmv(pDst2);
	gte_ldlv0(v1);
	gte_rt();
	v1 = (VECTOR *)lm.t;
	gte_stlvnl(v1);

	if (be_flg & 8)
		Parts_bomb(pP_ptr);
	else if (be_flg & 0x10)
		Parts_ryu(pP_ptr);
}

/* PartsWork_set - 0x80028324
   Records the part count and the parts-work pointer, and returns the end of
   the parts work area (one 0xac-byte PARTS_W per part).
*/
/* DS 0x80028324 (PartsWork_set) */
/* STRICT */
ULONG PartsWork_set(ENEMY_WORK *pEm, ULONG work_top)
{
	pEm->Parts_num = (UCHAR)(pEm->pTmd[-1] >> 1);
	pEm->pSin_parts_ptr = (PARTS_W *)work_top;
	return work_top + (UINT)pEm->Parts_num * 0xac;
}

/* PartsWork_link - 0x80028368
   Initialises every part of pEm from the kan data (position triples and
   parent/child link table), presets the GT3/GT4 packets and returns the
   next free packet address.
   Layout note: pKan_t_ptr[0] low half = link-table offset (& ~3),
   [1] low half = link entry count, position triples start at kan+8.
*/
/* DS 0x80028368 (PartsWork_link) */
/* STRICT */
ULONG PartsWork_link(ENEMY_WORK *pEm, ULONG Packet_top, ULONG *pKan_t_ptr, ULONG Flg)
{
	/* retail reserves 120 more bytes of locals (PartsWork_link frame 216); never read */
	volatile int Rsv[30];
	UINT     link_cnt;
	UINT     part_no;
	PARTS_W *pTop;
	PARTS_W *pCur;
	UCHAR   *pLinkBase;
	UCHAR   *pChild;
	ULONG   *pTmd_cur;
	ULONG   *pG_packet;
	ULONG    n;
	ULONG    cnt;
	UINT    *pLink;
	SHORT   *pPos;

	part_no   = 0;
	pPos      = &((SHORT *)pKan_t_ptr)[4];
	n         = pEm->Parts_num;
	pCur      = pEm->pSin_parts_ptr;
	pTmd_cur  = pEm->pTmd;
	link_cnt  = ((KAN_HEAD *)pKan_t_ptr)->Parts_cnt;
	pLinkBase = (UCHAR *)pKan_t_ptr + (((USHORT *)pKan_t_ptr)[0] & 0xfffc);
	pLink     = (UINT *)pLinkBase;

	/* part 0 hangs off pEm (M, Be_flg); the ENEMY_WORK super-matrix/vector are reset */
	pCur->pSuper     = (ULONG *)pEm->M;
	pCur->pOya_parts = &pEm->Be_flg;
	*(UINT *)&pEm->Super_vector.vx = 0;
	pEm->Super_vector.vz = 0;
	pEm->Super_matrix = GsIDMATRIX;
	pEm->pSuper = (ULONG *)&pEm->Super_matrix;

	pTop = pCur;
	while (n-- != 0) {
		pCur->Poly_rgb = 0x808080;
		/* identity working matrix (Workm) and identity rotation (M); DS writes the 16-bit entries as paired word stores */
		*(UINT *)&pCur->Workm.m[0][0] = 0x1000;
		*(UINT *)&pCur->Workm.m[0][2] = 0;
		*(UINT *)&pCur->Workm.m[1][1] = 0x1000;
		*(UINT *)&pCur->Workm.m[2][0] = 0;
		*(UINT *)&pCur->Workm.m[2][2] = 0x1000;
		pCur->Workm.t[0] = 0;
		pCur->Workm.t[1] = 0;
		pCur->Workm.t[2] = 0;
		*(UINT *)&pCur->M[0][0] = 0x1000;
		*(UINT *)&pCur->M[0][2] = 0;
		*(UINT *)&pCur->M[1][1] = 0x1000;
		*(UINT *)&pCur->M[2][0] = 0;
		*(UINT *)&pCur->M[2][2] = 0x1000;
		pCur->Attribute = 0;
		*(UINT *)&pCur->Cdir_x = 0;
		pCur->Cdir_z = 0;
		pCur->Free[0] = 0;
		pCur->Free[1] = 0;
		pCur->Free[2] = 0;
		pCur->Free[3] = 0;
		pCur->Free[4] = 0;
		pCur->Free[5] = 0;
		pCur->Be_flg = 1;
		/* DS clears the low half of Workm.t[0] a second time here */
		*(SHORT *)&pCur->Workm.t[0] = 0;
		pCur->Parts_no = part_no;
		pCur->pTmd  = pTmd_cur;
		pCur->pTmd2 = (ULONG *)((TMD_MEM *)pTmd_cur + 1);

		pG_packet = (ULONG *)PresetObjectGT3_neo((MODEL_WORK *)&pCur->Attribute, (ULONG *)Packet_top, Flg);
		Packet_top = (ULONG)PresetObjectGT4_neo((MODEL_WORK *)&pCur->Attribute, pG_packet, Flg);

		/* position triple (x,y,z) from kan data */
		pCur->Pos_x = (LONG)pPos[0];
		pCur->Old_x = (SHORT)pCur->Pos_x;
		pCur->Pos_y = (LONG)pPos[1];
		pCur->Old_y = (SHORT)pCur->Pos_y;
		pCur->Pos_z = (LONG)pPos[2];
		pCur->Old_z = (SHORT)pCur->Pos_z;
		pPos += 3;

		if (link_cnt != 0) {
			/* parent link: list of child indices for this part.
			   The child offset is relative to the start of the link table. */
			pChild = pLinkBase + (*pLink >> 16);
			cnt = *pLink & 0xffff;
			while (cnt-- != 0) {
				pTop[*pChild].pSuper     = (ULONG *)&pCur->Workm;
				pTop[*pChild].pOya_parts = &pCur->Be_flg;
				pChild++;
			}
			pLink++;
			link_cnt--;
		} else {
			pCur->pSuper     = (ULONG *)&GsIDMATRIX;
			pCur->pOya_parts = NULL;
		}
		pCur++;
		pTmd_cur = (ULONG *)((TMD_MEM *)pTmd_cur + 2);
		part_no++;
	}
	return Packet_top;
}

/* Init_Parts_work - 0x80028648
   Same initialisation as PartsWork_link without the packet preset and link
   table: sets identity matrices, zero rotation and the kan position triples.
*/
/* DS 0x80028648 (Init_Parts_work) */
/* STRICT */
void Init_Parts_work(ENEMY_WORK *pEm)
{
	/* retail reserves 120 more bytes of locals (Init_Parts_work frame 120); never read */
	volatile int Rsv[30];
	USHORT *pPos;
	PARTS_W *pCur;
	ULONG n;

	n      = pEm->Parts_num;
	pPos   = &((USHORT *)pEm->pKan_t_ptr)[4];
	pCur   = pEm->pSin_parts_ptr;

	pCur->pSuper     = (ULONG *)pEm->M;
	pCur->pOya_parts = &pEm->Be_flg;
	*(UINT *)&pEm->Super_vector.vx = 0;
	pEm->Super_vector.vz = 0;
	pEm->Super_matrix = GsIDMATRIX;
	pEm->pSuper = (ULONG *)&pEm->Super_matrix;

	while (n-- != 0) {
		/* identity rotation in Workm and M; DS writes the 16-bit entries as paired word stores */
		*(UINT *)&pCur->Workm.m[0][0] = 0x1000;
		*(UINT *)&pCur->Workm.m[0][2] = 0;
		*(UINT *)&pCur->Workm.m[1][1] = 0x1000;
		*(UINT *)&pCur->Workm.m[2][0] = 0;
		*(UINT *)&pCur->Workm.m[2][2] = 0x1000;
		pCur->Workm.t[0] = 0;
		pCur->Workm.t[1] = 0;
		pCur->Workm.t[2] = 0;
		*(UINT *)&pCur->M[0][0] = 0x1000;
		*(UINT *)&pCur->M[0][2] = 0;
		*(UINT *)&pCur->M[1][1] = 0x1000;
		*(UINT *)&pCur->M[2][0] = 0;
		*(UINT *)&pCur->M[2][2] = 0x1000;
		pCur->Attribute  = 0;
		pCur->Poly_rgb   = 0x808080;
		*(UINT *)&pCur->Cdir_x = 0;
		pCur->Cdir_z = 0;
		pCur->Be_flg = 1;
		/* DS clears the low half of Workm.t[0] a second time here */
		*(SHORT *)&pCur->Workm.t[0] = 0;
		pCur->Free[0] = 0;
		pCur->Free[1] = 0;
		pCur->Free[2] = 0;
		pCur->Free[3] = 0;
		pCur->Free[4] = 0;
		pCur->Free[5] = 0;

		pCur->Pos_x = (LONG)(SHORT)pPos[0];
		pCur->Old_x = (SHORT)pCur->Pos_x;
		pCur->Pos_y = (LONG)(SHORT)pPos[1];
		pCur->Old_y = (SHORT)pCur->Pos_y;
		pCur->Pos_z = (LONG)(SHORT)pPos[2];
		pCur->Old_z = (SHORT)pCur->Pos_z;
		pPos += 3;
		pCur++;
	}
}

/* Parts_work_kan_init - 0x80028794
   PARTS_W setup from kan data: per-part defaults, position triples, and the
   parent/child pointer links. The DS pointer-slot writes at part-array words
   0x1d/0x25 are PARTS_W.pSuper (byte 0x74) and PARTS_W.pOya_parts (byte 0x94).
*/
/* DS 0x80028794 (Parts_work_kan_init) */
/* STRICT */
void Parts_work_kan_init(ENEMY_WORK *pEm, USHORT *pKan)
{
	/* retail reserves 120 more bytes of locals (Parts_work_kan_init frame 128); never read */
	volatile int Rsv[30];
	UINT     link_cnt;
	UINT     part_no;
	PARTS_W *pTop;
	PARTS_W *pCur;
	UCHAR   *pLinkBase;
	UCHAR   *pChild;
	ULONG    n;
	ULONG    cnt;
	UINT    *pLink;
	USHORT  *pPos;

	part_no   = 0;
	pPos      = &pKan[4];
	n         = pEm->Parts_num;
	pCur      = pEm->pSin_parts_ptr;
	pTop      = pCur;
	link_cnt  = ((KAN_HEAD *)pKan)->Parts_cnt;
	pLinkBase = (UCHAR *)pKan + (pKan[0] & 0xfffc);
	pLink     = (UINT *)pLinkBase;

	/* part 0 hangs off pEm (M, Be_flg); the ENEMY_WORK super-matrix/vector are reset */
	pCur->pSuper     = (ULONG *)pEm->M;
	pCur->pOya_parts = &pEm->Be_flg;
	*(UINT *)&pEm->Super_vector.vx = 0;
	pEm->Super_vector.vz = 0;
	pEm->Super_matrix = GsIDMATRIX;
	pEm->pSuper = (ULONG *)&pEm->Super_matrix;

	while (n-- != 0) {
		pCur->Poly_rgb = 0x808080;
		/* identity working matrix (Workm) and identity rotation (M); DS writes the 16-bit entries as paired word stores */
		*(UINT *)&pCur->Workm.m[0][0] = 0x1000;
		*(UINT *)&pCur->Workm.m[0][2] = 0;
		*(UINT *)&pCur->Workm.m[1][1] = 0x1000;
		*(UINT *)&pCur->Workm.m[2][0] = 0;
		*(UINT *)&pCur->Workm.m[2][2] = 0x1000;
		pCur->Workm.t[0] = 0;
		pCur->Workm.t[1] = 0;
		pCur->Workm.t[2] = 0;
		*(UINT *)&pCur->M[0][0] = 0x1000;
		*(UINT *)&pCur->M[0][2] = 0;
		*(UINT *)&pCur->M[1][1] = 0x1000;
		*(UINT *)&pCur->M[2][0] = 0;
		*(UINT *)&pCur->M[2][2] = 0x1000;
		pCur->Attribute = 0;
		*(UINT *)&pCur->Cdir_x = 0;
		pCur->Cdir_z = 0;
		pCur->Free[0] = 0;
		pCur->Free[1] = 0;
		pCur->Free[2] = 0;
		pCur->Free[3] = 0;
		pCur->Free[4] = 0;
		pCur->Free[5] = 0;
		pCur->Be_flg = 1;
		/* DS clears the low half of Workm.t[0] a second time here */
		*(SHORT *)&pCur->Workm.t[0] = 0;
		pCur->Parts_no = part_no;
		pCur->Pos_x = (LONG)(SHORT)pPos[0];
		pCur->Old_x = (SHORT)pCur->Pos_x;
		pCur->Pos_y = (LONG)(SHORT)pPos[1];
		pCur->Old_y = (SHORT)pCur->Pos_y;
		pCur->Pos_z = (LONG)(SHORT)pPos[2];
		pCur->Old_z = (SHORT)pCur->Pos_z;
		pPos += 3;

		if (link_cnt != 0) {
			/* children point their pSuper at this part's Workm and pOya_parts at this part */
			pChild = pLinkBase + (*pLink >> 16);
			cnt = *pLink & 0xffff;
			while (cnt-- != 0) {
				pTop[*pChild].pSuper     = (ULONG *)&pCur->Workm;
				pTop[*pChild].pOya_parts = &pCur->Be_flg;
				pChild++;
			}
			pLink++;
			link_cnt--;
		} else {
			pCur->pSuper     = (ULONG *)&GsIDMATRIX;
			pCur->pOya_parts = NULL;
		}
		pCur++;
		part_no++;
	}
}

/* Mem_ck_Parts_work - 0x800289b4
   Returns the memory needed for the parts' TMD-derived packet buffers.
*/
/* DS 0x800289b4 (Mem_ck_Parts_work) */
/* STRICT */
ULONG Mem_ck_Parts_work(ENEMY_WORK *pEm)
{
	ULONG sum = 0;
	ULONG n = pEm->Parts_num;
	PARTS_W *pP = pEm->pSin_parts_ptr;

	while (n-- != 0) {
		sum += 0xc;
		sum += ((TMD_MEM *)pP->pTmd)->n_poly * 0x14;
		sum += ((TMD_MEM *)pP->pTmd2)->n_poly * 0x1a;
		pP++;
	}
	return sum;
}

/* Joint_pos_trans - 0x80028a24
   Rebuilds the root rotation of pEm and runs ko_joint_trans3 on every part.
*/
/* DS 0x80028a24 (Joint_pos_trans) */
/* STRICT */
void Joint_pos_trans(ENEMY_WORK *pEm)
{
	PARTS_W *pP_ptr;
	VECTOR v;
	UCHAR i;

	pP_ptr = pEm->pSin_parts_ptr;
	RotMatrix((SVECTOR *)&pEm->Cdir_x, (MATRIX *)pEm->M);
	if ((pEm->Be_flg & 0x800) != 0) {
		v.vx = (LONG)pEm->Size;
		v.vy = (LONG)pEm->Size;
		v.vz = (LONG)pEm->Size;
		ScaleMatrix((MATRIX *)pEm->M, &v);
	}
	i = pEm->Parts_num;
	do {
		ko_joint_trans3(pEm, pP_ptr, pP_ptr->Be_flg, &pP_ptr->Workm);
		pP_ptr++;
	} while (--i != 0);
}

/* Parts_down - 0x80028ad8
   Physics: bounces a detached part off the floor, applies friction.
*/
/* DS 0x80028ad8 (Parts_down) */
/* STRICT */
void Parts_down(PARTS_W *pP_ptr, MATRIX *wm)
{
	ENEMY_WORK *pEm = G.pEm;
	MATRIX M;
	SVECTOR Sv;
	MATRIX M0[3];
	LONG floor_y;
	ULONG wall_hit;
	LONG rnd;
	LONG neg_y;
	LONG Neg_x;
	LONG Neg_z;


	if (pP_ptr->Timer3 == 0) {
		Sv.vy = pP_ptr->Old_x;
		Sv.vz = 0;
		Sv.vx = 0;
		RotMatrix(&Sv, &M);
		Sv.vx = pP_ptr->Old_z;
		Sv.vy = pP_ptr->Old_y;
		ApplyMatrixSV(&M, &Sv, (SVECTOR *)&pP_ptr->Old_x);
		pP_ptr->Timer3 = 3;
		pP_ptr->Timer2 = 0x0f;
	}

	if (pP_ptr->Timer3 > 1) {
		floor_y = Sca_get_ground((VECTOR *)pP_ptr->Workm.t, 100, 0x2000, 1);
		wm->t[0] += (LONG)pP_ptr->Old_x;
		pP_ptr->Old_y = pP_ptr->Old_y + (SHORT)pP_ptr->Timer1;
		wm->t[1] += (LONG)pP_ptr->Old_y;
		wm->t[2] += (LONG)pP_ptr->Old_z;

		if (floor_y < wm->t[1]) {
			pP_ptr->Timer3--;
			wm->t[1] = floor_y;
			neg_y = pP_ptr->Old_y;
			pP_ptr->Old_y = (SHORT)(-neg_y) >> 2;
			pP_ptr->Old_x >>= 2;
			pP_ptr->Old_z >>= 2;
			rnd = ((LONG (*)(VOID))Rnd)();
			Esp_call((pEm->Be_flg >> 0x13 & 0x18) << 0x10 | 2000, rnd << 4, &pP_ptr->Workm, NULL);
			if ((pP_ptr->Be_flg & 0x10) != 0) {
				pP_ptr->Be_flg |= 0x2000;
				pP_ptr->Size_x = 7000;
				pP_ptr->Size_z = 7000;
				pP_ptr->Size_y = 0;
				pP_ptr->Timer3 = 1;
			}
			if (pP_ptr->Timer3 == 1) {
				wm->t[1] = floor_y;
				pP_ptr->Be_flg &= 0xfffffffe;
			}
		}

		wall_hit = Sca_ck_hit((VECTOR *)pP_ptr->Workm.t, 100, 1 << (pP_ptr->Workm.t[1] / -0x708), 0x2000);
		if (wall_hit != 0) {
			pP_ptr->Old_x >>= 2;
			pP_ptr->Old_z >>= 2;
			Neg_x = pP_ptr->Old_x;
			pP_ptr->Old_x = -Neg_x;
			Neg_z = pP_ptr->Old_z;
			pP_ptr->Old_z = -Neg_z;
		}
	}

	if ((signed char)pP_ptr->Timer2 >= 0) {
		Sv.vx = pP_ptr->Old_x2;
		Sv.vy = pP_ptr->Old_y2;
		Sv.vz = pP_ptr->Old_z2;
		RotMatrix(&Sv, M0);
		HMatrix(&pP_ptr->Workm, M0, &pP_ptr->Workm, 0x1000 - (signed char)pP_ptr->Timer2 * 0x100);
		pP_ptr->Timer2--;
	}
}

/* Parts_bomb - 0x80028dac
   Advances bomb-flying part physics each frame.
*/
/* DS 0x80028dac (Parts_bomb) */
/* STRICT */
void Parts_bomb(PARTS_W *pP_ptr)
{
	MATRIX M;
	SVECTOR Sv, Sv1;
	SHORT new_cnt;
	USHORT r;

	if (((UINT)pP_ptr->Free[4] & 0x7fff) >= 0x1d)
		pP_ptr->Be_flg = 0;
	else
		pP_ptr->Free[4]++;

	new_cnt = pP_ptr->Free[1] + pP_ptr->Free[3];
	pP_ptr->Free[1] = new_cnt;
	pP_ptr->Workm.t[1] += (LONG)new_cnt;
	Sv.vy = pP_ptr->Free[0];
	Sv.vz = 0;
	Sv.vx = 0;
	RotMatrix(&Sv, &M);
	r = pP_ptr->Free[2] + pP_ptr->Free[6];
	pP_ptr->Free[2] = r;
	if ((int)((UINT)r << 0x10) < 0)
		pP_ptr->Free[2] = 0;
	Sv.vx = pP_ptr->Free[2];
	Sv.vy = 0;
	ApplyMatrixSV(&M, &Sv, &Sv1);
	pP_ptr->Workm.t[0] += (LONG)Sv1.vx;
	pP_ptr->Workm.t[2] += (LONG)Sv1.vz;
}

/* Parts_ryu - 0x80028ea4
   Counts down a flowing part timer and triggers its fall sequence.
*/
/* DS 0x80028ea4 (Parts_ryu) */
/* STRICT */
void Parts_ryu(PARTS_W *pP_ptr)
{
	SHORT dx, dy;

	if ((pP_ptr->Free[3] & 0x7fff) != 0) {
		pP_ptr->Free[3]--;
		dx = *(signed char *)((int)pP_ptr->Free + 4);
		dy = *(signed char *)((int)pP_ptr->Free + 5);
		pP_ptr->Free[0] += dx;
		pP_ptr->Free[1] += dy;
		if ((USHORT)pP_ptr->Free[3] == 0x8000) {
			pP_ptr->Old_x  = 0;
			pP_ptr->Timer3 = 0;
			pP_ptr->Old_z  = 0;
			pP_ptr->Old_y  = 0;
			pP_ptr->Timer1 = 0x1e;
			pP_ptr->Old_x2 = 0;
			pP_ptr->Be_flg |= 0x1062;
			pP_ptr->Old_y2 = (G.pEm)->Cdir_y;
			pP_ptr->Old_z2 = 0x400;
		}
	}
}

/* HMatrix - 0x80028f48
   Interpolates between two rotation matrices pM0 and pM1 into pM2
   using GTE fixed-point lerp (Late = 0..0x1000).
   The DS build does the 3x3 weighted average in one LoadAverageShort12 step
   (verified by disassembly: weights 0x1000-Late / Late, then MatrixNormal_0);
   that step is written here as a plain loop over the nine shorts.
*/
/* DS 0x80028f48 (HMatrix) */
/* STRICT */
void HMatrix(MATRIX *pM0, MATRIX *pM1, MATRIX *pM2, ULONG Late)
{
	SVECTOR Sv0;
	/* DS: LoadAverageShort12 on m[0][0..2] (GPF12/GPL12 weighted average, writes only those three shorts) */
	gte_LoadAverageShort12((SVECTOR *)pM0->m, (SVECTOR *)pM1->m, 0x1000 - Late, Late, (SVECTOR *)pM2->m);

	gte_ldIR0((0x1000 - Late));
	gte_ldsv((SVECTOR *)&pM0->m[1][1]);
	gte_gpf12();
	gte_ldIR0(Late);
	gte_ldsv((SVECTOR *)&pM1->m[1][1]);
	gte_gpl12();
	gte_stsv((SVECTOR *)&pM2->m[1][1]);

	Sv0.vx = pM0->m[1][0];
	Sv0.vy = pM0->m[2][1];
	Sv0.vz = pM0->m[2][2];
	gte_ldIR0((0x1000 - Late));
	gte_ldsv(&Sv0);
	gte_gpf12();
	Sv0.vx = pM1->m[1][0];
	Sv0.vy = pM1->m[2][1];
	Sv0.vz = pM1->m[2][2];
	gte_ldIR0(Late);
	gte_ldsv(&Sv0);
	gte_gpl12();
	gte_stsv(&Sv0);
	pM2->m[1][0] = Sv0.vx;
	pM2->m[2][1] = Sv0.vy;
	pM2->m[2][2] = Sv0.vz;
	MatrixNormal_0(pM2, pM2);
}

/* HMatrix1 - 0x80029120
   Variant of HMatrix that also lerps the translation vector.
   Used by J_seq2 for smooth matrix interpolation.
   Translation is t[0..2] (offset 0x14), each lerped as a signed short.
*/
/* DS 0x80029120 (HMatrix1) */
/* STRICT */
void HMatrix1(MATRIX *pM0, MATRIX *pM1, MATRIX *pM2, ULONG Late)
{
	SVECTOR Sv0;
	ULONG inv;
	SVECTOR *pSv;
	inv = 0x1000 - Late;

	/* DS: LoadAverageShort12 on m[0][0..2] (GPF12/GPL12 weighted average, writes only those three shorts) */
	gte_LoadAverageShort12((SVECTOR *)pM0->m, (SVECTOR *)pM1->m, inv, Late, (SVECTOR *)pM2->m);

	gte_ldIR0((inv));
	gte_ldsv((SVECTOR *)&pM0->m[1][1]);
	gte_gpf12();
	gte_ldIR0(Late);
	gte_ldsv((SVECTOR *)&pM1->m[1][1]);
	gte_gpl12();
	gte_stsv((SVECTOR *)&pM2->m[1][1]);

	Sv0.vx = pM0->m[1][0];
	Sv0.vy = pM0->m[2][1];
	Sv0.vz = pM0->m[2][2];
	gte_ldIR0((inv));
	/* DS: &Sv0 is formed after the first IR0 load (addiu s3,sp,0x10 follows mtc2), not before it */
	pSv = &Sv0;
	gte_ldsv(pSv);
	gte_gpf12();
	Sv0.vx = pM1->m[1][0];
	Sv0.vy = pM1->m[2][1];
	Sv0.vz = pM1->m[2][2];
	gte_ldIR0(Late);
	gte_ldsv(pSv);
	gte_gpl12();
	gte_stsv(pSv);
	pM2->m[1][0] = Sv0.vx;
	pM2->m[2][1] = Sv0.vy;
	pM2->m[2][2] = Sv0.vz;
	MatrixNormal_2(pM2, pM2);

	/* lerp translation (low 16 bits of each t[] word) */
	Sv0.vx = (SHORT)pM0->t[0];
	Sv0.vy = (SHORT)pM0->t[1];
	Sv0.vz = (SHORT)pM0->t[2];
	gte_ldIR0((inv));
	gte_ldsv(pSv);
	gte_gpf12();
	Sv0.vx = (SHORT)pM1->t[0];
	Sv0.vy = (SHORT)pM1->t[1];
	Sv0.vz = (SHORT)pM1->t[2];
	gte_ldIR0(Late);
	gte_ldsv(pSv);
	gte_gpl12();
	gte_stsv(pSv);
	pM2->t[0] = (LONG)Sv0.vx;
	pM2->t[1] = (LONG)Sv0.vy;
	pM2->t[2] = (LONG)Sv0.vz;
}

/* Model_color_plus - 0x8002940c
   Adds tinted highlight colour to GT3/GT4 primitive packets in-place.
   pMw = model work block, Pluscolor_1 = base colour, Pluscolor_2 = blend colour.
*/
/* DS 0x8002940c (Model_color_plus) */
void Model_color_plus(MODEL_WORK *pMw, ULONG Pluscolor_1, ULONG Pluscolor_2)
{ register POLY_GT3 *pGt3;  register POLY_GT4 *pGt4;  register unsigned long i; __complex__ unsigned long red1, green1, blue1, red2, green2, blue2, gt3_red, gt3_green, count3, count4, gt4_blue, gt4_copy_green, gt4_copy_blue, gt4_mask_green, gt4_mask_blue, gt4_green_work, gt4_green_sum, gt4_red_work, gt4_destination; /* [INFERRED] consumed input/result, coefficient-work, destination and continuation values. */ Pluscolor_2 = -(-((unsigned long)Pluscolor_2 + 0x100UL) + 0x100UL); /* [INFERRED] consumed unsigned recovery of the input color word. */




	i = ( (TMD_MEM *)pMw->pTmd )->n_poly;
	pGt3 = (POLY_GT3 *)pMw->pPacket + G.Cbuf_id;

	if( i-- > 0 ){ do {









		do { __real__ count3 = i--;
/* Backward SLD 1244->1239: retained early continuation capture precedes channel reads; moving only the capture to the tail changes native allocation. */
		__real__ gt3_red = pGt3->r2;
		__real__ gt3_green = pGt3->g2;
		__real__ blue2 = pGt3->b2; } while (0);
/* Backward SLD 1241->1235: retained GT3 input phase precedes the first-color copy phase; blank layout cannot express this descent. */
		pGt3->r1 = Pluscolor_1;
		pGt3->g1 = Pluscolor_1 >> 8;
		pGt3->b1 = Pluscolor_1 >> 16;

		do { __imag__ gt3_red = (__real__ gt3_red + (Pluscolor_2 & 0xff)) >> 1;
		do { __imag__ gt3_green = (__real__ gt3_green + ((Pluscolor_2 >> 8) & 0xff)) >> 1;
		do { __imag__ blue2 = (__real__ blue2 + ((Pluscolor_2 >> 16) & 0xff)) >> 1; pMw = (MODEL_WORK *)(-(-((unsigned long)pMw + sizeof(MODEL_WORK)) + sizeof(MODEL_WORK))); } while (0); } while (0); } while (0);
/* Backward SLD 1241->1239: retained nested average phase finishes before the three channel stores, which share their earlier channel lines. */
		pGt3->r2 = __imag__ gt3_red;
		pGt3->g2 = __imag__ gt3_green;
		pGt3->b2 = __imag__ blue2;


		pGt3 += 2; } while( __real__ count3 > 0 ); }

	i = ( (TMD_MEM *)pMw->pTmd2 )->n_poly;
	pGt4 = (POLY_GT4 *)pMw->pPacket2 + G.Cbuf_id;

	if( i-- > 0 ){ __real__ gt4_copy_green = Pluscolor_1 >> 8; __real__ gt4_copy_blue = Pluscolor_1 >> 16; __real__ gt4_mask_green = (Pluscolor_2 >> 8) & 0xff; __real__ gt4_mask_blue = (Pluscolor_2 >> 16) & 0xff; do {













		do { __real__ count4 = i--; } while (0);
/* Backward SLD 1263->1250: retained early GT4 continuation capture precedes the five-input phase, whose channel lines start at1250. */
		do { __real__ red1 = pGt4->r1;
		__real__ green1 = pGt4->g1;
		__real__ blue1 = pGt4->b1;

		__real__ red2 = pGt4->r2;
		__real__ green2 = pGt4->g2; } while (0); __real__ gt4_green_work = -(-(__real__ gt4_mask_green + i) + i);
/* Backward SLD 1255->1250: red mask stays after the five-read region; moving its same-depth region earlier changed native scheduling. */
		do { __real__ gt4_red_work = Pluscolor_1 & 0xff; } while (0);







		pGt4->r3 = Pluscolor_1;
		pGt4->g3 = __real__ gt4_copy_green;
		pGt4->b3 = __real__ gt4_copy_blue;
/* Backward SLD 1260->1250: retained RGB3 copy phase precedes the nested averages; their channel lines restart at1250. */
		do { Pluscolor_2 = -(-((unsigned long)Pluscolor_2 + 0x100UL) + 0x100UL); __imag__ red1 = (unsigned long)(-(-(__real__ red1 + __real__ gt4_red_work) + 0x100UL) + 0x100UL) >> 1;
		do { __imag__ green1 = (unsigned long)(-(-(__real__ green1 + ((-(-(__real__ gt4_copy_green + i) + i)) & 0xffUL)) + 0x100UL) + 0x100UL) >> 1;
		do { __imag__ blue1 = (unsigned long)(-(-(__real__ blue1 + ((-(-(__real__ gt4_copy_blue + i) + i)) & 0xffUL)) + 0x100UL) + 0x100UL) >> 1;

		do { __imag__ red2 = (unsigned long)(-(-(__real__ red2 + ((-(-(Pluscolor_2 + i) + i)) & 0xffUL)) + 0x100UL) + 0x100UL) >> 1;
		do { __real__ gt4_green_sum = (unsigned long)(-(-(__real__ green2 + __real__ gt4_green_work) + 0x100UL) + 0x100UL);
		do { __real__ gt4_blue = pGt4->b2; } while (0);
/* Backward SLD 1256->1255: retained late-blue read sits between the green sum and shift; the shift belongs to green's source line. */
		__imag__ green2 = __real__ gt4_green_sum >> 1; Pluscolor_1 = -(-((unsigned long)Pluscolor_1 + 0x100UL) + 0x100UL); } while (0); } while (0); } while (0); } while (0); } while (0);
/* Backward SLD 1255->1250: retained arithmetic regions close before the five channel stores; these reuse the earlier channel source lines. */
		do { pGt4->r1 = __imag__ red1;
		pGt4->g1 = __imag__ green1;
		pGt4->b1 = __imag__ blue1;

		pGt4->r2 = __imag__ red2;
		pGt4->g2 = __imag__ green2; } while (0);
		do { do { __imag__ gt4_blue = (unsigned long)(-(-(__real__ gt4_blue + __real__ gt4_mask_blue) + 0x100UL) + 0x100UL) >> 1; } while (0); } while (0); __real__ gt4_destination = (unsigned long)&pGt4->b3; *(unsigned char *)(-(-(__real__ gt4_destination + i) + (i + (unsigned long)&((POLY_GT4 *)0)->b3 - (unsigned long)&((POLY_GT4 *)0)->b2))) = __imag__ gt4_blue;






		pGt4 += 2; } while( __real__ count4 > 0 ); }

}


/* DS 0x8002959c (Joint_move) */
ULONG Joint_move(ENEMY_WORK *pEm, ULONG Kan_t_ptr, ULONG Seq_t_ptr, ULONG Late_flg)
{
	ULONG *seq_ptr;
	ULONG f_num;

	seq_ptr = (ULONG *)Seq_t_ptr + pEm->Move_no;
	f_num = *seq_ptr & 0xffff;
	if ((Late_flg & 0xffff0000) != 0) {
		pEm->pNow_seq = seq_ptr = (ULONG *)(Seq_t_ptr + (*seq_ptr >> 16)) + (long)(f_num - pEm->Move_cnt - 1);
	} else {
		pEm->pNow_seq = seq_ptr = (ULONG *)(Seq_t_ptr + (*seq_ptr >> 16)) + pEm->Move_cnt;
	}
	return J_seq(Kan_t_ptr, Seq_t_ptr, seq_ptr, Late_flg);
}

/* Rot_x and Rot_y are written together as one 32-bit word (DS: single sw at +0x7c). */
#define ROT_XY(p) (*(UINT *)&(p)->Rot_x)
#define CDIR_XY(p) (*(UINT *)&(p)->Cdir_x)

/* J_seq - 0x80029614
   Core joint animation sequencer. Unpacks 12-bit packed rotation data
   into PARTS_W rotation fields, optionally lerps with previous frame
   (Hokan interpolation), builds rotation matrices, advances Move_cnt.
   Returns 1 when the animation cycle completes.
*/
/* DS 0x80029614 (J_seq) */
unsigned long J_seq(unsigned long Kan_t_ptr, unsigned long Seq_t_ptr, unsigned long *pSeq_ptr, unsigned long Late_flg)
{
	unsigned long *data_ptr;  PARTS_W *pP_ptr1;  unsigned long i, j, hokan;  VECTOR TV0;  long Pos_y;
	unsigned long ck, ck1, ck2, f_num;  ENEMY_WORK *pEm;  MATRIX M0, M1;











	pEm = G.pEm;
	f_num = *(unsigned short *)( Seq_t_ptr + pEm->Move_no * 4 );


	pP_ptr1 = pEm->pSin_parts_ptr;


	data_ptr = (unsigned long *)( Kan_t_ptr + ( (unsigned short *)Kan_t_ptr )[1] );



	data_ptr += ( ( (unsigned long *)Kan_t_ptr )[1] >> 18 ) * ( *pSeq_ptr & 0xfff );



	Pos_y = (long)*data_ptr >> 16;
	Pos_y *= pEm->Parts0_pos_y;
	pP_ptr1->Pos_x = (short)*data_ptr;
	pP_ptr1->Pos_y = Pos_y >> 12;
	pP_ptr1->Pos_z = ( (short *)data_ptr )[2];
	j = ( (unsigned short *)Kan_t_ptr )[2];

	hokan = pEm->Hokan_flg;
	Seq_t_ptr = (unsigned long)pP_ptr1;	/* retail: walk copies for the interpolation pass */
	i = j;

	if( hokan ){
		TV0.vx = pP_ptr1->Old_x;
		TV0.vy = pP_ptr1->Old_y;
		TV0.vz = pP_ptr1->Old_z;
		Pos_y = ( Late_flg & 0xffff ) * hokan;
		gte_lddp( 0x1000 - Pos_y );
		gte_ldlvl( &pP_ptr1->Pos_x );	gte_gpf12();	gte_lddp( Pos_y );	gte_ldlvl( &TV0 );	gte_gpl12();	gte_stlvl( &pP_ptr1->Pos_x );
	}

	pP_ptr1->Old_x = pP_ptr1->Pos_x;
	pP_ptr1->Old_y = pP_ptr1->Pos_y;
	pP_ptr1->Old_z = pP_ptr1->Pos_z;

	data_ptr += 3;

	/* retail: a goto loop (no loop notes: gcc keeps the masks in the body and does not copy the first step) [INFERRED] labels */
Rot_loop:

		*(long *)&pP_ptr1->Rot_x = ( *data_ptr & 0xfff ) | ( ( *data_ptr & 0xfff000 ) << 4 );

		pP_ptr1->Rot_z = ( *data_ptr >> 24 ) | ( ( *++data_ptr & 0xf ) << 8 );
		pP_ptr1++;
		if( --j == 0 ) goto Rot_end;


		*(long *)&pP_ptr1->Rot_x = ( ( *data_ptr & 0xfff0 ) >> 4 ) | ( *data_ptr & 0xfff0000 );

		pP_ptr1->Rot_z = ( *data_ptr >> 28 ) | ( ( *++data_ptr & 0xff ) << 4 );
		pP_ptr1++;
		if( --j == 0 ) goto Rot_end;


		*(long *)&pP_ptr1->Rot_x = ( ( *data_ptr & 0xfff00 ) >> 8 ) | ( ( *data_ptr & 0xfff00000 ) >> 4 );

		pP_ptr1->Rot_z = *++data_ptr & 0xfff;
		pP_ptr1++;
		if( --j == 0 ) goto Rot_end;


		*(long *)&pP_ptr1->Rot_x = ( ( *data_ptr & 0xfff000 ) >> 12 ) | ( ( ( *data_ptr & 0xff000000 ) >> 8 ) | ( ( *++data_ptr & 0xf ) << 24 ) );


		pP_ptr1->Rot_z = ( *data_ptr & 0xfff0 ) >> 4;
		pP_ptr1++;
		if( --j == 0 ) goto Rot_end;


		*(long *)&pP_ptr1->Rot_x = ( (long)( *data_ptr & 0xfff0000 ) >> 16 ) | ( ( ( *data_ptr & 0xf0000000 ) >> 12 ) | ( ( *++data_ptr & 0xff ) << 20 ) );

		pP_ptr1->Rot_z = ( *data_ptr & 0xfff00 ) >> 8;
		pP_ptr1++;
		if( --j == 0 ) goto Rot_end;


		*(long *)&pP_ptr1->Rot_x = ( *data_ptr >> 20 ) | ( ( *++data_ptr & 0xfff ) << 16 );

		pP_ptr1->Rot_z = ( *data_ptr & 0xfff000 ) >> 12;
		pP_ptr1++;
		if( --j == 0 ) goto Rot_end;


		*(long *)&pP_ptr1->Rot_x = ( *data_ptr >> 24 ) | ( ( *++data_ptr & 0xf ) << 8 ) | ( ( *data_ptr & 0xfff0 ) << 12 );
		pP_ptr1->Rot_z = ( *data_ptr & 0xfff0000 ) >> 16;
		pP_ptr1++;
		if( --j == 0 ) goto Rot_end;


		*(long *)&pP_ptr1->Rot_x = ( *data_ptr >> 28 ) | ( ( *++data_ptr & 0xff ) << 4 ) | ( ( *data_ptr & 0xfff00 ) << 8 );
		pP_ptr1->Rot_z = *data_ptr >> 20;
		data_ptr++;
		pP_ptr1++;

		if( --j ) goto Rot_loop;
Rot_end:


	j = i;	/* retail: the matrices are built in a separate pass below */
	pP_ptr1 = (PARTS_W *)Seq_t_ptr;
	if( !hokan ){
	Copy_loop:
			*(long *)&( (PARTS_W *)Seq_t_ptr )->Cdir_x = *(long *)&( (PARTS_W *)Seq_t_ptr )->Rot_x;
			( (PARTS_W *)Seq_t_ptr )->Cdir_z = ( (PARTS_W *)Seq_t_ptr )->Rot_z;
			Seq_t_ptr += sizeof( PARTS_W );
		if( --i ) goto Copy_loop;
	}else{
		pEm->Hokan_flg--;

	Hokan_loop:
		/* Empty compiler barrier: keeps the loop-top LUI out of the backedge slot, as in DS. Emits no instruction. */
	asm("");





			*(long *)&( (PARTS_W *)Seq_t_ptr )->Cdir_x &= 0x0fff0fff;
			( (PARTS_W *)Seq_t_ptr )->Cdir_z &= 0xfff;

			gte_lddp( Pos_y );
			gte_ldsv( &( (PARTS_W *)Seq_t_ptr )->Cdir_x );

			ck = ( (PARTS_W *)Seq_t_ptr )->Rot_x - ( (PARTS_W *)Seq_t_ptr )->Cdir_x + 0x800;
			ck1 = ( (PARTS_W *)Seq_t_ptr )->Rot_y - ( (PARTS_W *)Seq_t_ptr )->Cdir_y + 0x800;
			ck2 = ( (PARTS_W *)Seq_t_ptr )->Rot_z - ( (PARTS_W *)Seq_t_ptr )->Cdir_z + 0x800;

			gte_gpf12_b();	/* retail: issued before the wrap fix-ups */

			if( ck > 0x1000 )
				( (PARTS_W *)Seq_t_ptr )->Rot_x += ( ck & 0x8000 ) ? 0x1000 : -0x1000;

			if( ck1 > 0x1000 )
				( (PARTS_W *)Seq_t_ptr )->Rot_y += ( ck1 & 0x8000 ) ? 0x1000 : -0x1000;

			if( ck2 > 0x1000 )
				( (PARTS_W *)Seq_t_ptr )->Rot_z += ( ck2 & 0x8000 ) ? 0x1000 : -0x1000;

			gte_lddp( 0x1000 - Pos_y );
			gte_ldsv( &( (PARTS_W *)Seq_t_ptr )->Rot_x );
			ck = (unsigned long)&( (PARTS_W *)Seq_t_ptr )->Cdir_x;	/* retail: the store address is taken before the step (ck is dead here) */
			i--;
			gte_gpl12_b();
			Seq_t_ptr += sizeof( PARTS_W );
			gte_stsv( ck );
		if( i ) goto Hokan_loop;
	}

	do{
		if( !( pP_ptr1->Be_flg & 0x200 ) )
			RotMatrix( (SVECTOR *)&pP_ptr1->Cdir_x, (MATRIX *)pP_ptr1->M );
		pP_ptr1++;
	}while( --j );


	if( ++pEm->Move_cnt >= f_num ){
		pEm->Move_cnt = 0;
		return 1;
	}

	return 0;

}

/* hokan_svec - 0x80029b70
   GTE-assisted short-vector interpolation: lerps sv0 toward sv1,
   writes result into sv2, with clamped max step of 0x1000.
*/
/* DS 0x80029b70 (hokan_svec) */
/* STRICT */
void hokan_svec(SVECTOR *sv0, SVECTOR *sv1, SVECTOR *sv2, ULONG late)
{
	ULONG ck, ck1, ck2;

	*(LONG *)&sv0->vx &= 0x0fff0fff;
	sv0->vz &= 0xfff;

	gte_ldIR0(0x1000 - late);
	gte_ldsv(sv0);

	ck  = sv1->vx - sv0->vx + 0x800;
	ck1 = sv1->vy - sv0->vy + 0x800;
	ck2 = sv1->vz - sv0->vz + 0x800;

	if (ck > 0x1000)
		sv1->vx += (ck & 0x8000) ? 0x1000 : -0x1000;

	if (ck1 > 0x1000)
		sv1->vy += (ck1 & 0x8000) ? 0x1000 : -0x1000;

	if (ck2 > 0x1000)
		sv1->vz += (ck2 & 0x8000) ? 0x1000 : -0x1000;

	gte_gpf12_b();

	gte_ldIR0(late);
	gte_ldsv(sv1);
	gte_gpl12();
	gte_stsv(sv2);
}

/* Pl_set_packet - 0x80029c94
   Re-presets the player's part packets. Part 11 is borrowed to point at the
   gpPl_* buffers while every part is re-presetted, then restored.
   Player Id 0/2 also gets a Texture_Move when Common_flg bits 0x3e are set.
   Globals used (gpPl_tmd_ptr, gpPl_tmd2_ptr, gpPl_pac_ptr, gpPl_pac2_ptr) are
   owned by the player module and are not declared here.
*/
/* DS 0x80029c94 (Pl_set_packet) */
/* STRICT */
void Pl_set_packet(void)
{
	PARTS_W *pP_ptr;
	PARTS_W *pP_save;
	PARTS_W *pP_restore;
	ULONG *Save_tmd, *Save_tmd2, *Save_pac, *Save_pac2;
	PLAYER_WORK *pPl;
	ULONG Parts_num;

	/* DS keeps the player work address in a register and reads Parts_num before the pTmd test */
	pPl = &G.Player;
	Parts_num = G.Player.Parts_num;
	if (G.Player.pTmd != NULL) {
		pP_save = G.Player.pSin_parts_ptr;
		Save_tmd  = pP_save[0xb].pTmd;
		Save_tmd2  = pP_save[0xb].pTmd2;
		Save_pac = pP_save[0xb].pPacket;
		Save_pac2 = pP_save[0xb].pPacket2;
		pP_save[0xb].pTmd     = (ULONG *)gpPl_tmd_ptr;
		pP_save[0xb].pTmd2    = (ULONG *)gpPl_tmd2_ptr;
		pP_save[0xb].pPacket  = (ULONG *)gpPl_pac_ptr;
		pP_save[0xb].pPacket2 = (ULONG *)gpPl_pac2_ptr;
		pP_ptr = G.Player.pSin_parts_ptr;
		while (Parts_num-- != 0) {
			PresetObjectGT3_neo((MODEL_WORK *)&pP_ptr->Attribute, pP_ptr->pPacket, 1);
			PresetObjectGT4_neo((MODEL_WORK *)&pP_ptr->Attribute, pP_ptr->pPacket2, 1);
			pP_ptr++;
		}
		pP_restore = G.Player.pSin_parts_ptr;
		pP_restore[0xb].pTmd     = Save_tmd;
		pP_restore[0xb].pTmd2    = Save_tmd2;
		pP_restore[0xb].pPacket  = Save_pac;
		pP_restore[0xb].pPacket2 = Save_pac2;
		if ((pPl->Id == 0 || pPl->Id == 2) && Flg_ck(G.SaveData.Common_flg, 0x3e) != 0) {
			pP_ptr = pPl->pSin_parts_ptr;
			Texture_Move((MODEL_WORK *)&pP_ptr->Attribute, pPl->Tpage + 2, 0, pPl->Clut + 0x1e2);
		}
	}
}

/* Joint_move_p - 0x80029e10
   Player-side motion sequencer (JOINT_P variant). Decodes the frame's
   rotation data for the parts selected by On_parts_flg, plus the root
   position into P0_m / P0_sv, interpolating against the previous frame
   when Hokan_flg is set. Returns 1 when the cycle completes.
   JOINT_P field offsets are inferred from the DS code (see JOINT.H).
*/
/* DS 0x80029e10 (Joint_move_p) */
ULONG Joint_move_p(JOINT_P *pJp, ULONG Kan_t_ptr, ULONG Seq_t_ptr, ULONG Late_flg)
{
	unsigned long *data_ptr;  PARTS_W *pP_ptr1;  unsigned long i, j, hokan;  VECTOR TV0;  long Pos_y;
	unsigned long ck, ck1, ck2, f_num;  ENEMY_WORK *pEm;  unsigned long *pSeq_ptr;  unsigned long k, Jp_flg;

	pSeq_ptr = (unsigned long *)Seq_t_ptr + pJp->Move_no;
	f_num = *pSeq_ptr & 0xffff;

	if (Late_flg & 0xffff0000) {
		pSeq_ptr = (unsigned long *)(Seq_t_ptr + (*pSeq_ptr >> 16)) + (long)(f_num - pJp->Move_cnt - 1);
	} else {
		pSeq_ptr = (unsigned long *)(Seq_t_ptr + (*pSeq_ptr >> 16)) + pJp->Move_cnt;
	}

	pEm = G.pEm;
	f_num = *(unsigned short *)(Seq_t_ptr + pJp->Move_no * 4);

	pP_ptr1 = pEm->pSin_parts_ptr;

	data_ptr = (unsigned long *)(Kan_t_ptr + ((unsigned short *)Kan_t_ptr)[1]);

	data_ptr += (((unsigned long *)Kan_t_ptr)[1] >> 18) * (*pSeq_ptr & 0xfff);

	Pos_y = ((short *)data_ptr)[1];
	Pos_y *= pEm->Parts0_pos_y;

	pJp->P0_m.t[1] = Pos_y >> 12;

	j = i = ((unsigned short *)Kan_t_ptr)[2];

	hokan = pJp->Hokan_flg;

	data_ptr += 3;

	k = pJp->P0_parts_no;
	Jp_flg = pJp->On_parts_flg;

	Pos_y = Late_flg & 0xffff;

	for (Seq_t_ptr = (unsigned long)pP_ptr1; ; ) {

		if (Jp_flg & 1) {
			*(long *)&((PARTS_W *)Seq_t_ptr)->Rot_x = (*data_ptr & 0xfff) | ((*data_ptr & 0xfff000) << 4);
			((PARTS_W *)Seq_t_ptr)->Rot_z = (*data_ptr >> 24) | ((data_ptr[1] & 0xf) << 8);
		}
		if (k == 0) {
			k = -1;
			*(long *)&pJp->P0_sv.vx = (*data_ptr & 0xfff) | ((*data_ptr & 0xfff000) << 4);
			pJp->P0_sv.vz = (*data_ptr >> 24) | ((data_ptr[1] & 0xf) << 8);
			RotMatrix(&pJp->P0_sv, &pJp->P0_m);
		}

		Jp_flg >>= 1;
		Seq_t_ptr += sizeof(PARTS_W);
		data_ptr++;
		if (--i == 0) break;


		if (Jp_flg & 1) {
			*(long *)&((PARTS_W *)Seq_t_ptr)->Rot_x = ((*data_ptr & 0xfff0) >> 4) | (*data_ptr & 0xfff0000);
			((PARTS_W *)Seq_t_ptr)->Rot_z = (*data_ptr >> 28) | ((data_ptr[1] & 0xff) << 4);
		}
		Jp_flg >>= 1;
		data_ptr++;
		Seq_t_ptr += sizeof(PARTS_W);
		if (--i == 0) break;

		if (Jp_flg & 1) {
			*(long *)&((PARTS_W *)Seq_t_ptr)->Rot_x = ((*data_ptr << 12) >> 20) | ((*data_ptr & 0xfff00000) >> 4);
			((PARTS_W *)Seq_t_ptr)->Rot_z = data_ptr[1] & 0xfff;
		}
		Jp_flg >>= 1;
		data_ptr++;
		Seq_t_ptr += sizeof(PARTS_W);
		if (--i == 0) break;

		if (Jp_flg & 1) {
			*(long *)&((PARTS_W *)Seq_t_ptr)->Rot_x = ((*data_ptr & 0xfff000) >> 12) | (((*data_ptr & 0xff000000) >> 8) | ((data_ptr[1] & 0xf) << 24));
			((PARTS_W *)Seq_t_ptr)->Rot_z = (data_ptr[1] & 0xfff0) >> 4;
		}
		Jp_flg >>= 1;
		data_ptr++;
		Seq_t_ptr += sizeof(PARTS_W);
		if (--i == 0) break;

		if (Jp_flg & 1) {
			*(long *)&((PARTS_W *)Seq_t_ptr)->Rot_x = ((long)(*data_ptr & 0xfff0000) >> 16) | (((*data_ptr & 0xf0000000) >> 12) | ((data_ptr[1] & 0xff) << 20));
			((PARTS_W *)Seq_t_ptr)->Rot_z = (data_ptr[1] << 12) >> 20;
		}
		Jp_flg >>= 1;
		data_ptr++;
		Seq_t_ptr += sizeof(PARTS_W);
		if (--i == 0) break;

		if (Jp_flg & 1) {
			*(long *)&((PARTS_W *)Seq_t_ptr)->Rot_x = (*data_ptr >> 20) | ((data_ptr[1] & 0xfff) << 16);
			((PARTS_W *)Seq_t_ptr)->Rot_z = (data_ptr[1] & 0xfff000) >> 12;
		}
		Jp_flg >>= 1;
		data_ptr++;
		Seq_t_ptr += sizeof(PARTS_W);
		if (--i == 0) break;

		data_ptr++;
		if (Jp_flg & 1) {
			*(long *)&((PARTS_W *)Seq_t_ptr)->Rot_x = (data_ptr[-1] >> 24) | ((*data_ptr & 0xf) << 8) | ((*data_ptr & 0xfff0) << 12);
			((PARTS_W *)Seq_t_ptr)->Rot_z = (*data_ptr & 0xfff0000) >> 16;
		}
		Jp_flg >>= 1;
		Seq_t_ptr += sizeof(PARTS_W);
		if (--i == 0) break;

		data_ptr++;
		if (Jp_flg & 1) {
			*(long *)&((PARTS_W *)Seq_t_ptr)->Rot_x = (data_ptr[-1] >> 28) | ((*data_ptr & 0xff) << 4) | ((*data_ptr & 0xfff00) << 8);
			((PARTS_W *)Seq_t_ptr)->Rot_z = *data_ptr >> 20;
		}
		Jp_flg >>= 1;
		data_ptr++;

		Seq_t_ptr += sizeof(PARTS_W);
		if (--i == 0) break;
	}


	Jp_flg = pJp->On_parts_flg;
	if (!hokan) {
		do {
			if (Jp_flg & 1) {
				*(long *)&pP_ptr1->Cdir_x = *(long *)&pP_ptr1->Rot_x;
				pP_ptr1->Cdir_z = pP_ptr1->Rot_z;
				RotMatrix((SVECTOR *)&pP_ptr1->Rot_x, (MATRIX *)pP_ptr1->M);
			}
			Jp_flg >>= 1;
			pP_ptr1++;
		} while (--j);
	} else {
		do {

			if (Jp_flg & 1) {
				*(long *)&pP_ptr1->Cdir_x &= 0x0fff0fff;
				pP_ptr1->Cdir_z &= 0xfff;
				gte_lddp(Pos_y);
				gte_ldsv(&pP_ptr1->Cdir_x);
				ck  = pP_ptr1->Rot_x - pP_ptr1->Cdir_x + 0x800;
				ck1 = pP_ptr1->Rot_y - pP_ptr1->Cdir_y + 0x800;
				ck2 = pP_ptr1->Rot_z - pP_ptr1->Cdir_z + 0x800;
				if (ck > 0x1000)
					pP_ptr1->Rot_x += (ck & 0x8000) ? 0x1000 : -0x1000;

				if (ck1 > 0x1000)
					pP_ptr1->Rot_y += (ck1 & 0x8000) ? 0x1000 : -0x1000;

				if (ck2 > 0x1000)
					pP_ptr1->Rot_z += (ck2 & 0x8000) ? 0x1000 : -0x1000;

				gte_gpf12_b();
				gte_lddp(0x1000 - Pos_y);
				gte_ldsv(&pP_ptr1->Rot_x);
				gte_gpl12();
				gte_stsv(&pP_ptr1->Cdir_x);
				RotMatrix((SVECTOR *)&pP_ptr1->Cdir_x, (MATRIX *)pP_ptr1->M);
			}
			Jp_flg >>= 1;
			pP_ptr1++;

			pJp->Hokan_flg--;

		} while (--j);
	}


	if (++pJp->Move_cnt >= f_num) {
		pJp->Move_cnt = 0;
		return 1;
	}

	return 0;
}

/* Joint_move2 - 0x8002a490
   Same as Joint_move but calls J_seq2 (uses MatrixNormal_2 branch).
*/
/* DS 0x8002a490 (Joint_move2) */
ULONG Joint_move2(ENEMY_WORK *pEm, ULONG Kan_t_ptr, ULONG Seq_t_ptr, ULONG Late_flg)
{
	ULONG *seq_ptr;
	ULONG f_num;

	seq_ptr = (ULONG *)Seq_t_ptr + pEm->Move_no;
	f_num = *seq_ptr & 0xffff;
	if ((Late_flg & 0xffff0000) != 0) {
		pEm->pNow_seq = seq_ptr = (ULONG *)(Seq_t_ptr + (*seq_ptr >> 16)) + (long)(f_num - pEm->Move_cnt - 1);
	} else {
		pEm->pNow_seq = seq_ptr = (ULONG *)(Seq_t_ptr + (*seq_ptr >> 16)) + pEm->Move_cnt;
	}
	return J_seq2(Kan_t_ptr, Seq_t_ptr, seq_ptr, Late_flg);
}

/* J_seq2 - 0x8002a508
   Variant of J_seq for player-type models. Unpacks 12-bit rotations
   directly into PARTS_W->Rot fields and calls MatrixNormal_2. When
   hokan is active, uses HMatrix for matrix-space interpolation.
   Returns 1 on animation cycle completion.
   Parts are 0xac bytes apart, so M advances with pP_ptr.
*/
/* DS 0x8002a508 (J_seq2) */
ULONG J_seq2(ULONG Kan_t_ptr, ULONG Seq_t_ptr, ULONG *pSeq_ptr, ULONG Late_flg)
{
	ULONG TV0_old[3];   /* Old_x/y/z save */
	ULONG Pk_w, Hk_flg, Parts_cnt, Mv_frames;
	/* 12-bit field masks of the packed rotation words; DS keeps them in registers across the unpack loop */
	UINT Mask_fff000, Mask_fff00, Mask_fff0000;
	register UINT *pRot_w;
	ENEMY_WORK *pEm;
	/* part whose matrix is blended; advances with pP_ptr */
	PARTS_W *pP_ptr;
	register int Parts_left, Ipol_w, Fr_w;
	UINT Cur_w;
	UINT Unk3_w;
	UINT Rot_xy8;
	UINT Pk_w_ld;
	UINT Rot_xy;
	MATRIX M0;
	short *pRot_s;
	MATRIX M1;
	SHORT Rz_blk3;
	/* retail reserves 128 more bytes of locals above M1 (J_seq2 frame 256); never read */
	volatile int Rsv[32];

	pEm = G.pEm;
	pRot_w = (UINT *)(Kan_t_ptr + ((KAN_HEAD *)Kan_t_ptr)->Bone_ofs);
	pRot_w += (*(UINT *)&((KAN_HEAD *)Kan_t_ptr)->Parts_cnt >> 0x12) * (0xfff & *pSeq_ptr);
	Fr_w = *(int *)pRot_w;
	Ipol_w = Fr_w >> 0x10;
	Ipol_w *= (int)pEm->Parts0_pos_y;
	pP_ptr = pEm->pSin_parts_ptr;
	Mv_frames = (UINT)*(USHORT *)((UINT)pEm->Move_no * 4 + Seq_t_ptr);
	pP_ptr->Pos_x = (SHORT)Fr_w;
	pP_ptr->Pos_y = Ipol_w >> 0xc;
	pP_ptr->Pos_z = (int)((KAN_FRAME *)pRot_w)->Pos_z;
	Hk_flg = (UINT)pEm->Hokan_flg;
	Parts_cnt = (UINT)((KAN_HEAD *)Kan_t_ptr)->Parts_cnt;

	if (Hk_flg != 0) {
		Ipol_w = (Late_flg & 0xffff) * Hk_flg;
		TV0_old[0] = (int)pP_ptr->Old_x;
		TV0_old[1] = (int)pP_ptr->Old_y;
		TV0_old[2] = (int)pP_ptr->Old_z;
		gte_ldIR0(0x1000 - Ipol_w);
		gte_ldlvl((VECTOR *)&pP_ptr->Pos_x);
		gte_gpf12();
		gte_ldIR0(Ipol_w);
		gte_ldlvl((VECTOR *)TV0_old);
		gte_gpl12();
		gte_stlvl((VECTOR *)&pP_ptr->Pos_x);
	}

	pP_ptr->Old_x = (SHORT)pP_ptr->Pos_x;
	pP_ptr->Old_y = (SHORT)pP_ptr->Pos_y;
	pP_ptr->Old_z = (SHORT)pP_ptr->Pos_z;

	/* first part rotation from the KAN_FRAME Unk_0c word */
	pRot_w += 3;
	Mask_fff000 = 0xfff000;
	Mask_fff00 = 0xfff00;
	Mask_fff0000 = 0xfff0000;
	pRot_s = &pP_ptr[1].Rot_z;
	Rot_xy = (*pRot_w & 0xfff) | (*pRot_w & Mask_fff000) << 4;
	*(UINT *)&pP_ptr->Rot_x = Rot_xy;
	Pk_w_ld = (UINT)((KAN_ROT_LANES *)pRot_w)->Unk_03;
	pRot_w = pRot_w + 1;
	Pk_w = Pk_w_ld;
	pP_ptr->Rot_z = (USHORT)(Pk_w | (*pRot_w & 0xf) << 8);

	/* DS unpacks 8 parts (9 words) per pass: pRot_w advances word by word and pRot_s by 0x56 shorts per part;
	   Parts_left is counted down after every part. */
	Parts_left = Parts_cnt - 1;
	if (Parts_left != 0) {
		do {
		UINT Nxt_w;
		/* the packed word of each part is a short-lived temporary of its own block (DS reuses scratch registers, not one variable) */
		UINT Wd1, Wd2, Wd3, Wd4, Wd5, Wd6, Wd7, Wd8;
		*(UINT *)(pRot_s - 2) = (*pRot_w & 0xfff0) >> 4 | (*pRot_w & Mask_fff0000);
		Wd1 = *pRot_w++;
		*pRot_s = (USHORT)(Wd1 >> 0x1c) | (USHORT)(UCHAR)*pRot_w << 4;
		pRot_s += 0x56;
		if (--Parts_left == 0) break;
		Wd2 = *pRot_w++;
		*(UINT *)(pRot_s - 2) = (Wd2 & Mask_fff00) >> 8 | (Wd2 & 0xfff00000) >> 4;
		*pRot_s = (USHORT)*pRot_w & 0xfff;
		pRot_s += 0x56;
		if (--Parts_left == 0) break;
		Wd3 = *pRot_w++;
		*(UINT *)(pRot_s - 2) = (Wd3 & Mask_fff000) >> 0xc | ((0xff000000 & Wd3) >> 8 | (*pRot_w & 0xf) << 0x18);
		Rz_blk3 = (SHORT)((*pRot_w & 0xfff0) >> 4);
		*pRot_s = Rz_blk3;
		pRot_s += 0x56;
		if (--Parts_left == 0) break;
		Wd4 = *pRot_w++;
		Cur_w = *pRot_w;
		*(UINT *)(pRot_s - 2) = (int)(Wd4 & Mask_fff0000) >> 0x10 | ((Wd4 & 0xf0000000) >> 0xc |
								(UINT)(UCHAR)Cur_w << 0x14);
		*pRot_s = (USHORT)((*pRot_w & Mask_fff00) >> 8);
		pRot_s += 0x56;
		if (--Parts_left == 0) break;
		Wd5 = *pRot_w++;
		*(UINT *)(pRot_s - 2) = Wd5 >> 0x14 | (0xfff & *pRot_w) << 0x10;
		*pRot_s = (SHORT)((*pRot_w & Mask_fff000) >> 0xc);
		pRot_s += 0x56;
		if (--Parts_left == 0) break;
		Wd6 = (UINT)((KAN_ROT_LANES *)pRot_w)->Unk_03;
		++pRot_w;
		*(UINT *)(pRot_s - 2) = Wd6 | (*pRot_w & 0xf) << 8 | (*pRot_w & 0xfff0) << 0xc;
		*pRot_s = (USHORT)((*pRot_w & Mask_fff0000) >> 0x10);
		pRot_s += 0x56;
		if (--Parts_left == 0) break;
		Wd7 = *pRot_w++;
		*(UINT *)(pRot_s - 2) = Wd7 >> 0x1c | (*pRot_w & 0xff) << 4 | (*pRot_w & Mask_fff00) << 8;
		*pRot_s = (USHORT)(*pRot_w++ >> 0x14);
		pRot_s += 0x56;
		if (--Parts_left == 0) break;
		Rot_xy8 = (*pRot_w & 0xfff) | (*pRot_w & Mask_fff000) << 4;
		*(UINT *)(pRot_s - 2) = Rot_xy8;
		Unk3_w = (UINT)((KAN_ROT_LANES *)pRot_w)->Unk_03;
		pRot_w++;
		Wd8 = Unk3_w;
		Nxt_w = *pRot_w;
		*pRot_s = (USHORT)(Wd8 | (0xf & Nxt_w) << 8);
		Parts_left -= 1;
		pRot_s = pRot_s + 0x56;
	} while (Parts_left != 0);
	}

	if (Hk_flg == 0) {
		do {
			RotMatrix((SVECTOR *)&pP_ptr->Rot_x, (MATRIX *)pP_ptr->M);
			MatrixNormal_2((MATRIX *)pP_ptr->M, (MATRIX *)pP_ptr->M);
			Parts_cnt--;
			pP_ptr++;
		} while (Parts_cnt != 0);
	}
	else {
		LONG Cp;
		pEm->Hokan_flg -= 1;
		do {
			/* M0 = previous rotation: DS copies the 3x3 shorts plus pad as five words (lw/sw through one temporary), not a MATRIX copy;
			   (DS addresses the part matrix through its own register, pP_ptr + 24, stepped by 0xac each part) */
			Cp = ((LONG *)pP_ptr->M)[0];
			((LONG *)&M0)[0] = Cp;
			Cp = ((LONG *)pP_ptr->M)[1];
			((LONG *)&M0)[1] = Cp;
			Cp = ((LONG *)pP_ptr->M)[2];
			((LONG *)&M0)[2] = Cp;
			Cp = ((LONG *)pP_ptr->M)[3];
			((LONG *)&M0)[3] = Cp;
			Cp = ((LONG *)pP_ptr->M)[4];
			((LONG *)&M0)[4] = Cp;
			/* M1 = new rotation for the same part */
			RotMatrix((SVECTOR *)&pP_ptr->Rot_x, &M1);
			HMatrix(&M0, &M1, (MATRIX *)pP_ptr->M, 0xfff - Ipol_w);
			pP_ptr++;
		} while (--Parts_cnt != 0);
	}

	{
		UCHAR cnt = pEm->Move_cnt + 1;
		pEm->Move_cnt = cnt;
		if (Mv_frames <= cnt) {
			pEm->Move_cnt = 0;
			return 1;
		}
		return 0;
	}
}

/* Joint_move_skip - 0x8002a9c8
   Advances the motion by one frame without posing the parts: the same frame lookup as
   Joint_move (forward playback only), then the Move_cnt step that ends J_seq and J_seq2.
   Retail-only; Em10_mv01 and Em10_mv02 call it on every third frame (Move_cnt % 3 == 2) to skip a frame.
   Returns 1 when the motion cycle completes.
*/
/* DS 0x8002a9c8 (Joint_move_skip); retail body shape (sub_8002A9C8, joint.c), our names */
ULONG Joint_move_skip(ENEMY_WORK *pEm, ULONG Seq_t_ptr)
{	ULONG *seq_ptr, f_num;

	seq_ptr = (ULONG *)Seq_t_ptr + pEm->Move_no;
	f_num = *seq_ptr & 0xffff;
	pEm->pNow_seq = seq_ptr = (ULONG *)( Seq_t_ptr + ( *seq_ptr >> 16 ) ) + pEm->Move_cnt;

	if( ++pEm->Move_cnt >= f_num ){
		pEm->Move_cnt = 0;
		return 1;
	}

	return 0;
}
