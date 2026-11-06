/*
 * MD_SUB.C - Model sub-routines: packet preset, GTE sort, mirror, parts management
 * Resident Evil 2 (SLUS-00748) decompilation
 * Source: D:\Bio2\prog\MD_SUB.C
 *
 * DS retail range: 0x8002cbc4 - 0x8002ef4c
 */

#include "TYPES.H"
#include "ROOM.H"
#include "SLD.H"
#include <ASM.H>
#include <INLINE_C.H>
#include <LIBCD.H>
#include <LIBGPU.H>
#include <LIBGS.H>
#include <LIBGTE.H>
#include <MALLOC.H>
#include "MD_SUB.H"
#include "EM_SUB.H"
#include "JOINT.H"
#include "SCE1.H"
#include "SUB.H"
#include "DIVCHK.H"

/* GTE commands issued as the real cop2 words with no nop padding (INLINE_C.H adds two nops before the command word) */
#define Gte_rtv0tr_cop2() __asm__ volatile ("cop2 0x0480012")
#define Gte_rtpt_cop2() __asm__ volatile ("cop2 0x0280030")
#define Gte_avsz3_cop2() __asm__ volatile ("cop2 0x158002D")
#define Gte_avsz4_cop2() __asm__ volatile ("cop2 0x168002E")

/* DS 0x8009dc28 (Bomb_tbl) */
short Bomb_tbl[2][30] = {
	{
		0x001E, 0x003B, 0x0057, 0x0072, 0x008C, 0x00A5, 0x00BD, 0x00D4, 0x00EA, 0x00FF,
		0x0113, 0x0126, 0x0138, 0x0149, 0x0159, 0x0168, 0x0176, 0x0183, 0x018F, 0x019A,
		0x01A4, 0x01AD, 0x01B5, 0x01BC, 0x01C2, 0x01C7, 0x01CB, 0x01CE, 0x01D0, 0x01D1,
	},
	{
		0x00B4, 0x0162, 0x020A, 0x02AC, 0x0348, 0x03DE, 0x046E, 0x04F8, 0x057C, 0x05FA,
		0x0672, 0x06E4, 0x0750, 0x07B6, 0x0816, 0x0870, 0x08C4, 0x0912, 0x095A, 0x099C,
		0x09D8, 0x0A0E, 0x0A3E, 0x0A68, 0x0A8C, 0x0AAA, 0x0AC2, 0x0AD4, 0x0AE0, 0x0AE6,
	},
};
ULONG *m_pl_weapon_tmd;			/* DS 0x800cc1e0 - mirrored weapon TMD work area        */
ULONG *m_pl_w00_tmd;			/* DS 0x800d5220 - player parts[11] pTmd backup         */
ULONG *m_pl_w00_tmd2;			/* DS 0x800d5be0 - player parts[11] pTmd2 backup        */


/* ------------------------------------------------------------------ */
/* Globals owned by this module                                         */
/* ------------------------------------------------------------------ */

ULONG *m_pl_weapon_parts;		/* DS 0x800d8ce8 - mirrored player weapon PARTS_W block */
ULONG *m_pl_weapon_packet;		/* DS 0x800df334 - mirrored weapon packet area          */

/* DS 0x800e2a90 (GsMWSMATRIX) */
MATRIX GsMWSMATRIX;

ULONG *m_pl_w00_packet;			/* DS 0x800ea248 - player parts[11] pPacket backup      */
ULONG *m_pl_w00_packet2;		/* DS 0x800eae38 - player parts[11] pPacket2 backup     */

/* OT used by all sorters below: G.Ot1[G.Cbuf_id] (DS 0x800cc22c + Cbuf_id * 0x1000) */

/*
 * PresetObjectGT3_neo - DS 0x8002cbc4
 * Build the double-buffered POLY_GT3 packets (2 x 0x28 bytes per polygon)
 * for pMw->pTmd. Flg == 0 caches the first build: pTmd[6] is replaced by
 * 0xff000000 | packet address so later calls only memcpy16 the image.
 */
/* DS 0x8002cbc4 (PresetObjectGT3_neo) */
ULONG PresetObjectGT3_neo(register MODEL_WORK *pMw, register ULONG *G_packet, register ULONG Flg)
{
	register ULONG    *p;
	register ULONG     Poly_num;
	register ULONG    *pPrim_ptr;
	register ULONG     Late;
	POLY_GT3 *gt3;

	p            = pMw->pTmd;
	pMw->pPacket = G_packet;
	gt3          = (POLY_GT3 *)G_packet;
	Poly_num     = ((TMD_MEM *)p)->n_poly;
	pPrim_ptr    = (ULONG *)p[6];
	G_packet    += Poly_num * 20;
	if (Flg == 0)
	{
		if (((ULONG)pPrim_ptr & 0xff000000) == 0xff000000)
		{
			memcpy16((ULONG *)gt3, (ULONG *)(((ULONG)pPrim_ptr & 0x00ffffff) | 0x80000000), Poly_num * 0x50);
			return (ULONG)G_packet;
		}
		p[6] = ((ULONG)gt3 & 0x00ffffff) | 0xff000000;
	}
	Late = (pMw->Attribute & 0xc) << 19;
	while (Poly_num-- != 0)
	{
		setPolyGT3(gt3);
		*(ULONG *)&gt3->r0 = 0x34808080;
		*(ULONG *)&gt3->u0 = pPrim_ptr[0];
		*(ULONG *)&gt3->r1 = 0x00808080;
		*(ULONG *)&gt3->u1 = pPrim_ptr[1] | Late;
		*(ULONG *)&gt3->r2 = 0x00808080;
		*(ULONG *)&gt3->u2 = pPrim_ptr[2];
		gt3[1] = gt3[0];
		gt3       += 2;
		do { pPrim_ptr += 3; } while (0); 
	}
	return (ULONG)G_packet;
}

/*
 * PresetObjectGT4_neo - DS 0x8002cd24
 * Same as PresetObjectGT3_neo for the POLY_GT4 list (pTmd2, 2 x 0x34 bytes).
 * Note: the retail code writes code byte 0x3c and then overwrites it with
 * the 0x34808080 word; the sorters rewrite r0/code anyway.
 */
/* DS 0x8002cd24 (PresetObjectGT4_neo) */
ULONG PresetObjectGT4_neo(register MODEL_WORK *pMw, register ULONG *G_packet, register ULONG Flg)
{
	register ULONG    *p;
	register ULONG     Poly_num;
	register ULONG    *pPrim_ptr;
	register ULONG     Late;
	POLY_GT4 *gt4;

	p             = pMw->pTmd2;
	pMw->pPacket2 = G_packet;
	gt4           = (POLY_GT4 *)G_packet;
	Poly_num      = ((TMD_MEM *)p)->n_poly;
	pPrim_ptr     = (ULONG *)p[6];
	G_packet     += Poly_num * 26;
	if (Flg == 0)
	{
		if (((ULONG)pPrim_ptr & 0xff000000) == 0xff000000)
		{
			memcpy16((ULONG *)gt4, (ULONG *)(((ULONG)pPrim_ptr & 0x00ffffff) | 0x80000000), Poly_num * 0x68);
			return (ULONG)G_packet;
		}
		p[6] = ((ULONG)gt4 & 0x00ffffff) | 0xff000000;
	}
	Late = (pMw->Attribute & 0xc) << 19;
	while (Poly_num-- != 0)
	{
		setPolyGT4(gt4);
		/* Stores in retail's order (packet words 1 to 8: r0, u0, r1, u1, r2, u2, r3, u3); the store order sets the compiled instruction order */
		*(ULONG *)&gt4->r0 = 0x34808080;
		*(ULONG *)&gt4->u0 = pPrim_ptr[0];
		*(ULONG *)&gt4->r1 = 0x00808080;
		*(ULONG *)&gt4->u1 = pPrim_ptr[1] | Late;
		*(ULONG *)&gt4->r2 = 0x00808080;
		*(ULONG *)&gt4->u2 = pPrim_ptr[2];
		*(ULONG *)&gt4->r3 = 0x00808080;
		*(ULONG *)&gt4->u3 = pPrim_ptr[3];
		gt4[1] = gt4[0];
		gt4       += 2;
		do { pPrim_ptr += 4; } while (0); 
	}
	return (ULONG)G_packet;
}

/*
 * CompM - DS 0x8002ce94
 * m2 = m0 * m1 (rotation and translation), done column by column on the GTE.
 */
/* DS 0x8002ce94 (CompM) */
/* STRICT */
void CompM(MATRIX *m0, MATRIX *m1, MATRIX *m2)
{
	/* load m0 as the GTE rotation and translation, then rotate each column of m1 (ldclmv + rtir)
	 * and store it into m2. The last column is the translation: ldlv0 + rt + stlvnl. */
	short *src, *dst1, *dst2;
	long *v;

	gte_SetRotMatrix(m0);
	gte_SetTransMatrix(m0);

	gte_ldclmv(&m1->m[0][0]);
	gte_rtir();

	src = &m1->m[0][1];
	dst1 = &m2->m[0][1];

	gte_stclmv(&m2->m[0][0]);
	gte_ldclmv(src);
	gte_rtir();

	src = &m1->m[0][2];
	dst2 = &m2->m[0][2];

	gte_stclmv(dst1);
	gte_ldclmv(src);
	gte_rtir();

	v = m1->t;

	gte_stclmv(dst2);

	gte_ldlv0(v);

	gte_rt();

	v = m2->t;

	gte_stlvnl(v);
}

/*
 * mapModelingData - DS 0x8002cfd8
 * Relocate the offsets of every TMD_MEM object header (7 words each) that
 * follows the 2-word file header: ver_top, nor_top, prim_top, word 6.
 */
/* DS 0x8002cfd8 (mapModelingData) */
void mapModelingData(ULONG *pHead)
{
	ULONG  nPoly;
	ULONG *pT_head;
	ULONG  ad_head;

	nPoly   = pHead[1];
	pT_head = pHead + 2;
	ad_head = (ULONG)pT_head;
	/* Words 0, 2, 4 and 6 of each 7-word header are ver_top, nor_top, prim_top and word 6. */
	do
	{
		pT_head[0] += ad_head;
		pT_head[2] += ad_head;
		pT_head[4] += ad_head;
		pT_head[6] += ad_head;
		pT_head    += 7;
	} while (--nPoly);
}

/*
 * MulLMatrix - DS 0x8002d030
 * nlm = transpose(lwm) * klwm, nlm.t = transpose(lwm) * (klwm.t - lwm.t).
 */
/* DS 0x8002d030 (MulLMatrix) */
/* STRICT */
void MulLMatrix(MATRIX *lwm, MATRIX *klwm, MATRIX *nlm)
{
	MATRIX tmp;
	VECTOR vec;

	TransposeMatrix(lwm, &tmp);
	MulMatrix0(&tmp, klwm, nlm);
	vec.vx = klwm->t[0] - lwm->t[0];
	vec.vy = klwm->t[1] - lwm->t[1];
	vec.vz = klwm->t[2] - lwm->t[2];
	ApplyMatrixLV(&tmp, &vec, &vec);
	nlm->t[0] = vec.vx;
	nlm->t[1] = vec.vy;
	nlm->t[2] = vec.vz;
}

/*
 * SortGT3_lno - DS 0x8002d0e8
 * Light-less GT3 sort: back-face culled, colour/code word = Cv with
 * code (D0 << 1 | 0x34) (D0 = semi-transparency on/off).
 */
/* DS 0x8002d0e8 (SortGT3_lno) */
void SortGT3_lno(TMD_MEM *pT_head, POLY_GT3 *bp, ULONG Cv, ULONG D0)
{
	SVECTOR *sp;  short *p_prim;  ULONG *ot, *tmp;
	SVECTOR *s1, *s2, *s3;  long D2;

	sp = (SVECTOR *)pT_head->ver_top;
	p_prim = (short *)pT_head->prim_top;

	ot = G.Ot1[G.Cbuf_id];
	((UCHAR *)&Cv)[3] = 0x34 | (D0 << 1);
	D0 = pT_head->n_poly;

	s3 = sp + p_prim[1];
	s1 = sp + p_prim[3];
	s2 = sp + p_prim[5];

Loop0:	if (D0 == 0) return;

Loop1:	gte_ldv3(s3, s1, s2);

	p_prim += 6;
	D0--;

	gte_rtpt_b();

	s1 = sp + p_prim[3];
	s2 = sp + p_prim[5];

	gte_nclip_b();

	s3 = sp + p_prim[1];

	gte_stopz(&D2);

	if (D2 < 0) {
		bp += 2;	goto Loop0;
	}

	gte_avsz3_b();

	*(ULONG *)&bp->r0 = Cv;

	gte_stsxy3_gt3(bp);
	gte_stotz(&D2);

	if (D2 >= 0x2000)
		D2 = 0x1fff;

	tmp = ot + (((ULONG)D2 >> 3) & 0x3ff);
	D2 = *tmp;
	*tmp = (ULONG)bp & 0xffffff;
	*(ULONG *)bp = (D2 & 0xffffff) | 0x9000000;

	bp += 2;	if (D0) goto Loop1;

}

/*
 * SortGT4_lno - DS 0x8002d244
 * Light-less GT4 sort (see SortGT3_lno), code = D0 << 1 | 0x3c.
 */
/* DS 0x8002d244 (SortGT4_lno) */
void SortGT4_lno(TMD_MEM *pT_head, POLY_GT4 *bp, ULONG Cv, ULONG D0)
{
	SVECTOR *sp;  short *p_prim;  ULONG *ot, *tmp;  long D2;
	SVECTOR *s0, *s1, *s2, *s3;

	sp = (SVECTOR *)pT_head->ver_top;
	p_prim = (short *)pT_head->prim_top;

	ot = G.Ot1[G.Cbuf_id];
	((UCHAR *)&Cv)[3] = 0x3c | (D0 << 1);
	D0 = pT_head->n_poly;

	s3 = sp + p_prim[1];
	s1 = sp + p_prim[3];
	s2 = sp + p_prim[5];

Loop0:	if (D0 == 0) return;

Loop1:	gte_ldv3(s3, s1, s2);

	p_prim += 8;
	D0--;

	gte_rtpt_b();

	s3 = sp + p_prim[1];
	s1 = sp + p_prim[3];
	s2 = sp + p_prim[5];

	gte_nclip_b();

	s0 = sp + p_prim[-1];

	gte_stopz(&D2);

	if (D2 < 0) {

		bp += 2;	goto Loop0;
	}

	gte_stsxy3_gt4(bp);

	gte_ldv0(s0);
	gte_rtps();

	*(ULONG *)&bp->r0 = Cv;

	gte_avsz4_b();

	gte_stsxy(&bp->x3);
	gte_stotz(&D2);

	if (D2 >= 0x2000)
		D2 = 0x1fff;

	tmp = ot + (((ULONG)D2 >> 3) & 0x3ff);
	D2 = *tmp;
	*tmp = (ULONG)bp & 0xffffff;
	*(ULONG *)bp = (D2 & 0xffffff) | 0xc000000;

	bp += 2;	if (D0) goto Loop1;

}

/*
 * Bomb_Parts_SortGT3 - DS 0x8002d3c8
 * Exploding-part GT3 sort: every polygon is pushed out along its normal
 * by Bomb_tbl[Tb_no >> 15][Tb_no & 0x7fff] (Tb_no = pP_ptr->Free[4]).
 * The offset for the next polygon is computed while the current one is
 * being processed (bbm0 = original rot/trans, bbm1.t = shifted trans).
 */
/* DS 0x8002d3c8 (Bomb_Parts_SortGT3) */
/* STRICT */
void Bomb_Parts_SortGT3(TMD_MEM *pT_head, POLY_GT3 *pPacket, PARTS_W *pP_ptr)
{
	POLY_GT3 *bp;
	SVECTOR *sp;
	SVECTOR *np;
	ULONG *p_prim;
	ULONG *ot;
	ULONG *tmp;
	SVECTOR *s0;
	SVECTOR *s1;
	SVECTOR *s2;
	SVECTOR *s3;
	VECTOR *v;
	ULONG cnt0;
	long D2;
	long bomb;
	MATRIX bbm1;
	MATRIX bbm0;
	ULONG Tb_cnt;
	ULONG rgb;
	ULONG Tb_no;

	bp = pPacket;
	sp = (SVECTOR *)pT_head->ver_top;
	np = (SVECTOR *)pT_head->nor_top;
	p_prim = pT_head->prim_top;
	cnt0 = pT_head->n_poly;
	ot = G.Ot1[ G.Cbuf_id ];

	Tb_cnt = ( (PARTS_BOMB_FREE_WORK *)pP_ptr->Free )->Cnt0 & 0x7fff;
	Tb_no = ( (PARTS_BOMB_FREE_WORK *)pP_ptr->Free )->Cnt0 >> 15;

	s0 = &np[*p_prim & 0xffff];

	gte_ReadRotMatrix( &bbm0 );

	v = (VECTOR *)bbm1.t;

	D2 = Bomb_tbl[ Tb_no ][ Tb_cnt ];
	v->vx = ( s0->vx >> 10 ) * D2;
	v->vy = ( s0->vy >> 10 ) * D2;
	v->vz = ( s0->vz >> 10 ) * D2;

	gte_ldlv0( v );

	rgb = pP_ptr->Poly_rgb;
	rgb &= 0xffffff;
	rgb |= 0x34000000;

	gte_rt_b();

	s3 = &sp[p_prim[0] >> 16];
	s1 = &sp[p_prim[1] >> 16];
	s2 = &sp[p_prim[2] >> 16];

	while (cnt0 != 0) {

		gte_stlvnl( v );

		gte_SetTransMatrix( &bbm1 );

		gte_ldv3( s3, s1, s2 );

		p_prim += 3;
		cnt0--;

		gte_rtpt_b();

		s3 = &sp[p_prim[0] >> 16];
		s1 = &sp[p_prim[1] >> 16];
		s2 = &sp[p_prim[2] >> 16];

		s0 = &np[*p_prim & 0xffff];

		gte_avsz3_b();

		*(ULONG *)&bp->r0 = rgb;
		*(ULONG *)&bp->r1 = rgb;
		*(ULONG *)&bp->r2 = rgb;

		gte_stsxy3_gt3( bp );
		gte_stotz( &D2 );

		gte_SetTransMatrix( &bbm0 );

		bomb = Bomb_tbl[ Tb_no ][ Tb_cnt ];	/* DS reads the table value once per polygon */
		v->vx = ( s0->vx >> 10 ) * bomb;
		v->vy = ( s0->vy >> 10 ) * bomb;
		v->vz = ( s0->vz >> 10 ) * bomb;

		gte_ldlv0( v );
		gte_rt();

		if (D2 > 0x1fff) {
			D2 = 0x1fff;
		}

		tmp = ot + (((ULONG)D2 >> 3) & 0x3ff);
		D2 = *tmp;
		*tmp = (ULONG)bp & 0x00ffffff;
		bp->tag = (D2 & 0x00ffffff) | 0x09000000;
		bp += 2;
	}
}

/*
 * Bomb_Parts_SortGT4 - DS 0x8002d718
 * GT4 version of Bomb_Parts_SortGT3 (bbm0 = original, bbm1.t = shifted).
 */
/* DS 0x8002d718 (Bomb_Parts_SortGT4) */
/* STRICT */
void Bomb_Parts_SortGT4(TMD_MEM *pT_head, POLY_GT4 *pPacket, PARTS_W *pP_ptr)
{
	POLY_GT4 *bp;
	SVECTOR  *sp;
	SVECTOR  *np;
	ULONG    *p_prim;
	ULONG    *ot;
	ULONG    *tmp;
	ULONG     cnt0;
	long      D2;
	long      bomb;
	SVECTOR  *s0;
	SVECTOR  *s1;
	SVECTOR  *s2;
	SVECTOR  *s3;
	VECTOR   *v;
	MATRIX    bbm0;
	MATRIX    bbm1;
	long      Tb_cnt;
	ULONG     rgb;
	ULONG     Tb_no;

	bp     = pPacket;
	sp     = (SVECTOR *)pT_head->ver_top;
	np     = (SVECTOR *)pT_head->nor_top;
	p_prim = pT_head->prim_top;
	cnt0   = pT_head->n_poly;
	ot     = G.Ot1[G.Cbuf_id];
	Tb_cnt = ((PARTS_BOMB_FREE_WORK *)pP_ptr->Free)->Cnt0 & 0x7fff;
	Tb_no  = ((PARTS_BOMB_FREE_WORK *)pP_ptr->Free)->Cnt0 >> 15;

	gte_ReadRotMatrix(&bbm0);
	v = (VECTOR *)bbm1.t;

	s0 = np + (*p_prim & 0xffff);

	/* DS reads the table value once before the first polygon, too */
	bomb = Bomb_tbl[Tb_no][Tb_cnt];
	v->vx = (s0->vx >> 10) * bomb;
	v->vy = (s0->vy >> 10) * bomb;
	v->vz = (s0->vz >> 10) * bomb;

	gte_ldlv0(v);

	rgb = pP_ptr->Poly_rgb;
	rgb &= 0x00ffffff;
	rgb |= 0x3c000000;

	gte_rt_b();

	s3 = sp + (p_prim[0] >> 16);
	s1 = sp + (p_prim[1] >> 16);
	s2 = sp + (p_prim[2] >> 16);

	while (cnt0 != 0)
	{
		gte_stlvnl(v);
		gte_SetTransMatrix(&bbm1);
		gte_ldv3(s3, s1, s2);
		cnt0--;
		p_prim += 4;
		gte_rtpt_b();
		s3 = sp + (p_prim[0] >> 16);
		s1 = sp + (p_prim[1] >> 16);
		s2 = sp + (p_prim[2] >> 16);
		s0 = sp + (p_prim[-1] >> 16);
		gte_stsxy3_gt4(bp);
		gte_ldv0(s0);
		gte_rtps();
		*(ULONG *)&bp->r0 = rgb;
		*(ULONG *)&bp->r1 = rgb;
		*(ULONG *)&bp->r2 = rgb;
		*(ULONG *)&bp->r3 = rgb;
		gte_avsz4_b();
		gte_stsxy(&bp->x3);
		gte_stotz(&D2);
		s0 = np + (*p_prim & 0xffff);
		gte_SetTransMatrix(&bbm0);
		/* DS reads the table value once per polygon */
		bomb = Bomb_tbl[Tb_no][Tb_cnt];
		v->vx = (s0->vx >> 10) * bomb;
		v->vy = (s0->vy >> 10) * bomb;
		v->vz = (s0->vz >> 10) * bomb;
		gte_ldlv0(v);
		gte_rt();
		if (D2 > 0x1fff)
		{
			D2 = 0x1fff;
		}
		tmp = ot + (((ULONG)D2 >> 3) & 0x3ff);
		D2 = *tmp;
		*tmp = (ULONG)bp & 0x00ffffff;
		bp->tag = (D2 & 0x00ffffff) | 0x0c000000;
		bp += 2;
	}
}

/*
 * Ryu_Parts_SortGT3 - DS 0x8002da80
 * Lit (NCCT) GT3 sort for dripping/flowing parts: vertex 0 of every front
 * facing polygon is re-projected T (= pP_ptr->Free[0]) units lower, clamped
 * to the enemy's ground height g.
 */
/* DS 0x8002da80 (Ryu_Parts_SortGT3) */
void Ryu_Parts_SortGT3(TMD_MEM *pT_head, POLY_GT3 *bp, PARTS_W *pP_ptr, ULONG D0)
{
	SVECTOR *sp;  short *p_prim;  ULONG *ot, *tmp;  SVECTOR *s0, *s1, *s2, *s3;  long D2, D3;  ULONG rgb;
	VECTOR vv, *v;  MATRIX bbm0, bbm1;  long Y, T, g;

	g = G.pEm->Ground;

	vv.vx = 0;
	T = ((PARTS_RYU_FREE_WORK *)pP_ptr->Free)->Gt3_y;
	vv.vy = T;
	vv.vz = 0;
	gte_ReadRotMatrix(&bbm0);
	v = (VECTOR *)bbm1.t;

	Y = pP_ptr->Workm.t[1];

	sp = (SVECTOR *)pT_head->ver_top;
	p_prim = (short *)pT_head->prim_top;

	ot = G.Ot1[G.Cbuf_id];

	D0 = pT_head->n_poly;

	rgb = pP_ptr->Poly_rgb;
	rgb &= 0xffffff;
	rgb |= 0x34000000;

	gte_ldrgb(&rgb);

	s3 = sp + p_prim[1];
	s1 = sp + p_prim[3];
	s2 = sp + p_prim[5];

Loop0:	if (D0 == 0) return;

Loop1:	gte_ldv3(s3, s1, s2);

	p_prim += 6;
	D0--;

	gte_rtpt_b();

	s0 = (SVECTOR *)pT_head->nor_top + p_prim[-6];
	s1 = (SVECTOR *)pT_head->nor_top + p_prim[-4];
	s2 = (SVECTOR *)pT_head->nor_top + p_prim[-2];

	gte_nclip_b();

	gte_stopz(&D3);

	gte_avsz3();
	gte_stsxy3_gt3(bp);
	gte_stotz(&D2);

	gte_ldv3(s0, s1, s2);
	gte_ncct();

	s1 = sp + p_prim[3];
	s2 = sp + p_prim[5];

	if (D2 >= 0x2000)
		D2 = 0x1fff;

	tmp = ot + (((ULONG)D2 >> 3) & 0x3ff);
	D2 = *tmp;
	*tmp = (ULONG)bp & 0xffffff;
	*(ULONG *)bp = (D2 & 0xffffff) | 0x9000000;
	bp += 2;

	gte_strgb3_gt3(bp - 2);

	if (D3 < 0) {
		s3 = sp + p_prim[1];
		goto Loop0;
	}

	vv.vy = T;
	if (g < Y + s3->vy + T)
		vv.vy = -Y - s3->vy + g;

	gte_SetRotMatrix(&GsWSMATRIX);
	gte_ldlv0(&vv);
	gte_rt();
	gte_stlvnl(v);
	gte_SetTransMatrix(&bbm1);
	gte_ldv0(s3);
	gte_rtps();
	s3 = sp + p_prim[1];
	gte_stsxy(&(bp - 2)->x0);
	gte_SetRotMatrix(&bbm0);
	gte_SetTransMatrix(&bbm0);

	if (D0) goto Loop1;

}

/*
 * Ryu_Parts_SortGT4 - DS 0x8002ddf0
 * GT4 version of Ryu_Parts_SortGT3 (T = pP_ptr->Free[1]).
 */
/* DS 0x8002ddf0 (Ryu_Parts_SortGT4) */
void Ryu_Parts_SortGT4(TMD_MEM *pT_head, POLY_GT4 *bp, PARTS_W *pP_ptr, ULONG D0)
{
	SVECTOR *sp;  short *p_prim;  ULONG *ot, *tmp;  long D2, D3;  SVECTOR *s0, *s1, *s2, *s3;  ULONG rgb;
	VECTOR vv, *v;  MATRIX bbm0, bbm1;  long Y, T, g;

	g = G.pEm->Ground;

	vv.vx = 0;
	T = ((PARTS_RYU_FREE_WORK *)pP_ptr->Free)->Gt4_y;
	vv.vy = T;
	vv.vz = 0;
	gte_ReadRotMatrix(&bbm0);
	v = (VECTOR *)bbm1.t;
	Y = pP_ptr->Workm.t[1];

	sp = (SVECTOR *)pT_head->ver_top;
	p_prim = (short *)pT_head->prim_top;

	ot = G.Ot1[G.Cbuf_id];
	D0 = pT_head->n_poly;

	s3 = sp + p_prim[1];
	s1 = sp + p_prim[3];
	s2 = sp + p_prim[5];

	rgb = pP_ptr->Poly_rgb;
	rgb &= 0xffffff;
	rgb |= 0x3c000000;

	gte_ldrgb(&rgb);

Loop0:	if (D0 == 0) return;

Loop1:	gte_ldv3(s3, s1, s2);

	p_prim += 8;
	D0--;

	gte_rtpt_b();

	s0 = sp + p_prim[-1];

	gte_nclip_b();

	gte_stopz(&D3);

	gte_stsxy3_gt4(bp);

	gte_ldv0(s0);
	gte_rtps();

	s0 = (SVECTOR *)pT_head->nor_top + p_prim[-2];

	gte_ldv0(s0);
	gte_nccs();

	s0 = (SVECTOR *)pT_head->nor_top + p_prim[-8];
	s1 = (SVECTOR *)pT_head->nor_top + p_prim[-6];
	s2 = (SVECTOR *)pT_head->nor_top + p_prim[-4];

	gte_avsz4_b();

	gte_stsxy(&bp->x3);
	gte_strgb(&bp->r3);
	gte_stotz(&D2);

	gte_ldv3(s0, s1, s2);
	gte_ncct();

	s1 = sp + p_prim[3];
	s2 = sp + p_prim[5];

	if (D2 >= 0x2000)
		D2 = 0x1fff;

	tmp = ot + (((ULONG)D2 >> 3) & 0x3ff);
	D2 = *tmp;
	*tmp = (ULONG)bp & 0xffffff;
	*(ULONG *)bp = (D2 & 0xffffff) | 0xc000000;
	bp += 2;

	gte_strgb3_gt4(bp - 2);

	if (D3 < 0) {
		s3 = sp + p_prim[1];
		goto Loop0;
	}

	vv.vy = T;
	if (g < Y + s3->vy + T)
		vv.vy = -Y - s3->vy + g;

	gte_SetRotMatrix(&GsWSMATRIX);
	gte_ldlv0(&vv);
	gte_rt();
	gte_stlvnl(v);
	gte_SetTransMatrix(&bbm1);
	gte_ldv0(s3);
	gte_rtps();
	s3 = sp + p_prim[1];
	gte_stsxy(&(bp - 2)->x0);
	gte_SetRotMatrix(&bbm0);
	gte_SetTransMatrix(&bbm0);

	if (D0) goto Loop1;

}

/*
 * mirror_TMD_GT3 - DS 0x8002e1b4
 * Reverse winding of every GT3 primitive record (swap words 1 and 2).
 */
/* DS 0x8002e1b4 (mirror_TMD_GT3) */
/* STRICT */
void mirror_TMD_GT3(ULONG *tmd_top)
{
	ULONG  n;
	ULONG  tmp;
	ULONG *p_v;

	p_v = ((TMD_MEM *)tmd_top)->prim_top;
	p_v += 1;
	n   = ((TMD_MEM *)tmd_top)->n_poly;
	while (n-- != 0)
	{
		tmp    = p_v[0];
		p_v[0] = p_v[1];
		p_v[1] = tmp;
		p_v   += 3;
	}
}

/*
 * mirror_PACKET_GT3 - DS 0x8002e1fc
 * Swap uv1/uv2 of every GT3 packet (both buffers).
 */
/* DS 0x8002e1fc (mirror_PACKET_GT3) */
/* STRICT */
void mirror_PACKET_GT3(ULONG *tmd_top, POLY_GT3 *p_top)
{
	ULONG     n;
	ULONG     tmp;
	POLY_GT3 *gt3;

	n   = ((TMD_MEM *)tmd_top)->n_poly * 2;
	gt3 = p_top;
	while (n-- != 0)
	{
		tmp                    = *(USHORT *)&gt3->u1;
		*(USHORT *)&gt3->u1   = *(USHORT *)&gt3->u2;
		*(USHORT *)&gt3->u2   = (USHORT)tmp;
		gt3++;
	}
}

/*
 * mirror_TMD_GT4 - DS 0x8002e240
 * Reverse winding of every GT4 primitive record (swap words 1 and 2).
 */
/* DS 0x8002e240 (mirror_TMD_GT4) */
/* STRICT */
void mirror_TMD_GT4(ULONG *tmd_top)
{
	ULONG  n;
	ULONG  tmp;
	ULONG *p_v;

	p_v = ((TMD_MEM *)tmd_top)->prim_top;
	p_v += 1;
	n   = ((TMD_MEM *)tmd_top)->n_poly;
	while (n-- != 0)
	{
		tmp    = p_v[0];
		p_v[0] = p_v[1];
		p_v[1] = tmp;
		p_v   += 4;
	}
}

/*
 * mirror_PACKET_GT4 - DS 0x8002e288
 * Swap uv1/uv2 of every GT4 packet (both buffers, 16-bit counter).
 */
/* DS 0x8002e288 (mirror_PACKET_GT4) */
/* STRICT */
void mirror_PACKET_GT4(ULONG *tmd_top, POLY_GT4 *p_top)
{
	ULONG     n;
	ULONG     cnt;
	ULONG     old;
	USHORT    tmp;
	POLY_GT4 *gt4;

	n   = ((TMD_MEM *)tmd_top)->n_poly * 2;
	cnt = n - 1;
	/* n is twice the packet count, so bit 0 is clear and 0xfffe tests the 16-bit count */
	if ((n & 0xfffe) != 0)
	{
		gt4 = p_top;
		do
		{
			old  = cnt;
			cnt += 0xffff;
			tmp                 = *(USHORT *)&gt4->u1;
			*(USHORT *)&gt4->u1 = *(USHORT *)&gt4->u2;
			*(USHORT *)&gt4->u2 = tmp;
			gt4++;
		} while ((USHORT)old != 0);
	}
}

/*
 * Mirror_model_cp - DS 0x8002e2d8
 * Build the mirror-image copy of pEm's model at Mem: PARTS_W array, TMD
 * header + primitive data (winding reversed), packets (uv swapped).
 * For players (Id < 0x10) 0xd70 bytes are reserved for the weapon parts.
 * Returns the next free address (from PartsWork_link).
 */
/* DS 0x8002e2d8 (Mirror_model_cp) */
/* STRICT */
ULONG Mirror_model_cp(ENEMY_WORK *pEm, ULONG Mem)
{
	PARTS_W  *pP_ptr, *pM_ptr, *pTmp;
	long      parts_num, i, byte, off0;
	ULONG     prim_end;

	pEm->pM_char_ptr = (ULONG *)Mem;
	pM_ptr = (PARTS_W *)Mem;
	pP_ptr = pEm->pSin_parts_ptr;

	parts_num = i = pEm->Parts_num;

	Mem += parts_num * sizeof(PARTS_W);

	if (pEm->Id < 0x10)
	{
		m_pl_weapon_parts = (ULONG *)Mem;
		Mem += 0xd70;
	}

	Memcpy(pM_ptr, pP_ptr, parts_num * sizeof(PARTS_W));

	/* TMD header block, then the primitive data block */
	byte = (long)((TMD_MEM *)pP_ptr->pTmd)->ver_top - (long)pP_ptr->pTmd;

	pM_ptr->pTmd = (ULONG *)Mem;
	Memcpy((void *)Mem, pP_ptr->pTmd, byte);
	Mem += byte;

	/* DS adds 0xc to prim_top first and then subtracts the base of the model data */
	prim_end = 0xc + (ULONG)((TMD_MEM *)pP_ptr->pTmd)->prim_top;
	byte = pEm->pTmd[-3] - (prim_end - (ULONG)pEm->pTmd);

	Memcpy((void *)Mem, ((TMD_MEM *)pP_ptr->pTmd)->prim_top, byte);
	Mem += byte;

	/* relocate every part's TMD pointers into the copy */
	byte = (long)pM_ptr->pTmd - (long)pP_ptr->pTmd;

	off0 = byte - ((long)((TMD_MEM *)pP_ptr->pTmd)->prim_top - (long)((TMD_MEM *)pP_ptr->pTmd)->ver_top);

	do
	{
		pM_ptr->pTmd = pP_ptr->pTmd + (byte >> 2);
		pM_ptr->pTmd2 = pP_ptr->pTmd2 + (byte >> 2);

		*(long *)&((TMD_MEM *)pM_ptr->pTmd)->prim_top += off0;
		*(long *)&((TMD_MEM *)pM_ptr->pTmd2)->prim_top += off0;

		mirror_TMD_GT3(pM_ptr->pTmd);
		mirror_TMD_GT4(pM_ptr->pTmd2);

		pP_ptr++;
		pM_ptr++;

	} while (--parts_num);

	/* build packets for the copy, then restore the original model */
	pM_ptr = (PARTS_W *)pEm->pM_char_ptr;
	pP_ptr = pEm->pSin_parts_ptr;

	pEm->pTmd = pM_ptr->pTmd;
	pTmp = pEm->pSin_parts_ptr;
	pEm->pSin_parts_ptr = (PARTS_W *)pEm->pM_char_ptr;

	Mem = PartsWork_link(pEm, Mem, pEm->pKan_t_ptr, 0);

	pEm->pSin_parts_ptr = pTmp;
	pEm->pTmd = pP_ptr->pTmd;

	do
	{
		mirror_PACKET_GT3(pM_ptr->pTmd, (POLY_GT3 *)pM_ptr->pPacket);
		mirror_PACKET_GT4(pM_ptr->pTmd2, (POLY_GT4 *)pM_ptr->pPacket2);

		pM_ptr->Poly_rgb = 0x807878;

		pM_ptr++;

	} while (--i);

	return Mem;
}

/*
 * Init_mirror_weapon - DS 0x8002e4f8
 * Reserve the weapon mirror work areas at Mem and back up the player's
 * parts[11] (weapon) pointers of the mirror model.
 */
/* DS 0x8002e4f8 (Init_mirror_weapon) */
/* STRICT */
ULONG Init_mirror_weapon(ENEMY_WORK *pEm, ULONG Mem)
{
	PARTS_W *pM_ptr;

	pM_ptr             = (PARTS_W *)pEm->pM_char_ptr;
	m_pl_weapon_tmd    = (ULONG *)Mem;
	Mem += 0x3000;
	m_pl_weapon_packet = (ULONG *)Mem;
	m_pl_w00_tmd       = pM_ptr[11].pTmd;
	m_pl_w00_packet    = pM_ptr[11].pPacket;
	m_pl_w00_tmd2      = pM_ptr[11].pTmd2;
	m_pl_w00_packet2   = pM_ptr[11].pPacket2;
	return Mem + 0x2200;
}

/*
 * Mirror_weapon_cp - DS 0x8002e548
 * Rebuild the mirrored weapon parts (TMD + packets) after a weapon change
 * and hook them into the mirror model's parts[11].
 */
/* DS 0x8002e548 (Mirror_weapon_cp) */
void Mirror_weapon_cp(ENEMY_WORK *pEm)
{
	long     parts_num, i, Weapon_num;
	ULONG    byte, off0, Mem;
	PARTS_W *pP_ptr, *pM_ptr;

	pM_ptr = (PARTS_W *)m_pl_weapon_parts;
	pP_ptr = pEm->pSin_parts_ptr + 11;

	Mem = (ULONG)m_pl_weapon_tmd;

	byte = (long)((TMD_MEM *)pP_ptr->pTmd)->ver_top - (long)pP_ptr->pTmd;

	pM_ptr->pTmd = (ULONG *)Mem;
	Memcpy((void *)Mem, pP_ptr->pTmd, byte);
	Mem += byte;

	byte = pP_ptr->pTmd[-3] - ((long)((TMD_MEM *)pP_ptr->pTmd)->prim_top - (long)&pP_ptr->pTmd[-3]);
	Memcpy((void *)Mem, ((TMD_MEM *)pP_ptr->pTmd)->prim_top, byte);

	byte = (long)pM_ptr->pTmd - (long)pP_ptr->pTmd;
	off0 = byte - ((long)((TMD_MEM *)pP_ptr->pTmd)->prim_top - (long)((TMD_MEM *)pP_ptr->pTmd)->ver_top);

	parts_num = i = pP_ptr->pTmd[-1] >> 1;

	Weapon_num = pEm->Parts_num - i;

	pM_ptr = (PARTS_W *)m_pl_weapon_parts;
	pP_ptr = pEm->pSin_parts_ptr + Weapon_num;

	do
	{
		pM_ptr->pTmd  = pP_ptr->pTmd + (byte >> 2);
		pM_ptr->pTmd2 = pP_ptr->pTmd2 + (byte >> 2);

		*(long *)&((TMD_MEM *)pM_ptr->pTmd)->prim_top += off0;
		*(long *)&((TMD_MEM *)pM_ptr->pTmd2)->prim_top += off0;

		pM_ptr->pSuper     = pP_ptr->pSuper;
		pM_ptr->pOya_parts = pP_ptr->pOya_parts;

		mirror_TMD_GT3(pM_ptr->pTmd);
		mirror_TMD_GT4(pM_ptr->pTmd2);

		pP_ptr++;
		pM_ptr++;

	} while (--parts_num);

	pM_ptr = (PARTS_W *)m_pl_weapon_parts;

	Mem = (ULONG)m_pl_weapon_packet;

	do
	{
		Mem = PresetObjectGT3_neo((MODEL_WORK *)&pM_ptr->Attribute, (ULONG *)Mem, 0);

		Mem = PresetObjectGT4_neo((MODEL_WORK *)&pM_ptr->Attribute, (ULONG *)Mem, 0);

		mirror_PACKET_GT3(pM_ptr->pTmd, (POLY_GT3 *)pM_ptr->pPacket);
		mirror_PACKET_GT4(pM_ptr->pTmd2, (POLY_GT4 *)pM_ptr->pPacket2);

		pM_ptr->Poly_rgb = 0xf0a0a0;

		pM_ptr++;

	} while (--i);

	pM_ptr = (PARTS_W *)pEm->pM_char_ptr + 11;
	pP_ptr = (PARTS_W *)m_pl_weapon_parts;

	pM_ptr->pTmd     = pP_ptr->pTmd;
	pM_ptr->pTmd2    = pP_ptr->pTmd2;
	pM_ptr->pPacket  = pP_ptr->pPacket;
	pM_ptr->pPacket2 = pP_ptr->pPacket2;
}

/*
 * Parts_work_cp - DS 0x8002e788
 * Copy the per-frame animation state of every part into the mirror model.
 */
/* DS 0x8002e788 (Parts_work_cp) */
/* STRICT */
void Parts_work_cp(ENEMY_WORK *pEm)
{
	ULONG    p_num;
	PARTS_W *pP_ptr;
	PARTS_W *pM_ptr;

	pP_ptr = pEm->pSin_parts_ptr;
	pM_ptr = (PARTS_W *)pEm->pM_char_ptr;
	p_num  = pEm->Parts_num;
	do
	{
		pM_ptr->Be_flg     = pP_ptr->Be_flg;
		*(MATRIX *)&pM_ptr->M[0][0] = *(MATRIX *)&pP_ptr->M[0][0];	/* 0x18..0x37: M[3][3], 2 pad bytes, Pos_x/y/z (one 32-byte MATRIX) */
		pM_ptr->Workm      = pP_ptr->Workm;
		pM_ptr->pSuper     = pP_ptr->pSuper;
		pM_ptr->pOya_parts = pP_ptr->pOya_parts;
		pM_ptr->Timer0     = pP_ptr->Timer0;
		pM_ptr->Timer1     = pP_ptr->Timer1;
		pM_ptr->Timer2     = pP_ptr->Timer2;
		pM_ptr->Timer3     = pP_ptr->Timer3;
		*(SVECTOR *)&pM_ptr->Size_x = *(SVECTOR *)&pP_ptr->Size_x;	/* 0x8c..0x93: Size_x/y/z, dummy03 (one SVECTOR) */
		*(SVECTOR *)&pM_ptr->Rot_x = *(SVECTOR *)&pP_ptr->Rot_x;	/* 0x7c..0x83: Rot_x/y/z, Sabun_cnt0 (one SVECTOR) */
		*(SVECTOR *)&pM_ptr->Cdir_x = *(SVECTOR *)&pP_ptr->Cdir_x;	/* 0x68..0x6f: Cdir_x/y/z, dummy01 (one SVECTOR) */
		*(SVECTOR *)&pM_ptr->Old_x = *(SVECTOR *)&pP_ptr->Old_x;	/* 0x38..0x3f: Old_x/y/z, Old_x2 (one SVECTOR) */
		((ULONG *)pM_ptr->Free)[0] = ((ULONG *)pP_ptr->Free)[0];	/* 0x98..0xab: Free[0..9] as five words */
		((ULONG *)pM_ptr->Free)[1] = ((ULONG *)pP_ptr->Free)[1];
		((ULONG *)pM_ptr->Free)[2] = ((ULONG *)pP_ptr->Free)[2];
		((ULONG *)pM_ptr->Free)[3] = ((ULONG *)pP_ptr->Free)[3];
		((ULONG *)pM_ptr->Free)[4] = ((ULONG *)pP_ptr->Free)[4];
		pP_ptr++;
		p_num--;
		pM_ptr++;
	} while (p_num != 0);
}

/*
 * Mirror_view - DS 0x8002e93c
 * pV1 = camera pV0 reflected on the mirror plane (flg 1: X = mxz,
 * flg 0: Z = mxz, otherwise Y = mxz).
 */
/* DS 0x8002e93c (Mirror_view) */
/* STRICT */
void Mirror_view(RCUT *pV0, RCUT *pV1, UCHAR flg, short mxz)
{
	*pV1 = *pV0;
	if (flg == 1)
	{
		pV1->View_p[0] = pV0->View_p[0] + (mxz - pV0->View_p[0]) * 2;
		pV1->View_r[0] = pV0->View_r[0] + (mxz - pV0->View_r[0]) * 2;
	}
	else if (flg == 0)
	{
		pV1->View_p[2] = pV0->View_p[2] + (mxz - pV0->View_p[2]) * 2;
		pV1->View_r[2] = pV0->View_r[2] + (mxz - pV0->View_r[2]) * 2;
	}
	else
	{
		pV1->View_p[1] = pV0->View_p[1] + (mxz - pV0->View_p[1]) * 2;
		pV1->View_r[1] = pV0->View_r[1] + (mxz - pV0->View_r[1]) * 2;
	}
}

/*
 * Mirror_in_view - DS 0x8002ea40
 * Is pos visible in the mirror from camera pV0? ck = flg & 0x7f selects the
 * mirror axis (0: plane Z = Mirror_pos, 1: plane X = Mirror_pos). The ray
 * camera->pos must cross the plane between Mirror_min and Mirror_max.
 */
/* Returns 0 or 1. The result is a full word, so the EM_SUB and TRANS callers
 *    use it without truncation, as DS does. The two callers in this file cast it to UCHAR, which DS does too
 *    (andi v0,v0,0xff after the jal). */
/* DS 0x8002ea40 (Mirror_in_view) */
/* STRICT */
ULONG Mirror_in_view(RCUT *pV0, UCHAR flg, VECTOR *pos)
{
	ULONG ck;
	ULONG ret;
	long  D5;
	long  Dp;
	long  Dv;

	ck = (flg << 3) & 0x3f8;
	Dp = *(long *)((UCHAR *)pos - ck + 8) - G.Mirror_pos;
	Dv = *(long *)((UCHAR *)pV0 - ck + 12) - G.Mirror_pos;
	if ((Dp ^ Dv) < 0)
	{
		ret = 0;
	}
	else
	{
		/* DS divides with the 3-operand div macro (zero/overflow checks) */
		DIV_S(D5, ((&pos->vx)[ck >> 2] - *(long *)((UCHAR *)pV0->View_p + ck)) * Dv, Dp + Dv);
		D5 += *(long *)((UCHAR *)pV0->View_p + ck);
		ret = (ULONG)(D5 - G.Mirror_min) < (ULONG)(G.Mirror_max - G.Mirror_min);
	}
	return ret;
}

/*
 * Mirror_trans - DS 0x8002eaf8
 * Transform the mirror model of pEm with the mirrored world/screen matrix.
 */
/* DS 0x8002eaf8 (Mirror_trans) */
/* STRICT */
void Mirror_trans(ENEMY_WORK *pEm)
{
	/* m and M_cut are declared but not referenced in DS (the beta stub lists them); with T_Wsmatrix they give the 0x80 frame */
	MATRIX   m;
	MATRIX   T_Wsmatrix;
	PARTS_W *pTmp;
	RCUT     M_cut;
	register ULONG *pMch;
	register MATRIX *pWs;

	if (G.Mirror_flg != 2 && (UCHAR)Mirror_in_view(&G.pRoom->pRcut[G.SaveData.Cut_no], G.Mirror_flg, (VECTOR *)&pEm->Pos_x) == 0)
	{
		return;
	}
	Parts_work_cp(pEm);
	pTmp                = pEm->pSin_parts_ptr;
	pMch                = pEm->pM_char_ptr;
	pEm->pSin_parts_ptr = (PARTS_W *)pMch;
	pWs                 = &GsWSMATRIX;
	T_Wsmatrix          = *pWs;
	*pWs                = GsMWSMATRIX;
	Mirror_parts_view_ck(pEm);
	/* retail Joint_trans2 takes (pEm, pP_ptr, Be_flg, pPos) */
	Joint_trans2(pEm, pEm->pSin_parts_ptr, pEm->Be_flg, (VECTOR *)&pEm->Pos_x);
	*pWs                = T_Wsmatrix;
	pEm->pSin_parts_ptr = pTmp;
}

/*
 * Mirror_parts_view_ck - DS 0x8002ec70 (retail only)
 * For every mirror part with bit 0x8000 set: clear the 0x4000 (hidden) bit
 * and set it again when the part's position is not visible in the mirror.
 */
/* DS 0x8002ec70 (Mirror_parts_view_ck) */
/* STRICT */
void Mirror_parts_view_ck(ENEMY_WORK *pEm)
{
	PARTS_W *pM_ptr;
	ULONG    p_num;
	UCHAR    flg;
	RCUT    *pRcut;

	pM_ptr = (PARTS_W *)pEm->pM_char_ptr;
	p_num  = pEm->Parts_num;
	flg    = G.Mirror_flg;
	pRcut  = &G.pRoom->pRcut[G.SaveData.Cut_no];
	do
	{
		if (pM_ptr->Be_flg & 0x8000)
		{
			pM_ptr->Be_flg &= ~0x4000;
			if ((UCHAR)Mirror_in_view(pRcut, flg, (VECTOR *)pM_ptr->Workm.t) == 0)
			{
				pM_ptr->Be_flg |= 0x4000;
			}
		}
		p_num--;
		pM_ptr++;
	} while (p_num != 0);
}

/*
 * Mirror_matrix_set - DS 0x8002ed30
 * GsMWSMATRIX = (axis flip) * world/screen matrix of the reflected camera.
 * GsWSMATRIX is preserved.
 * The axis flip multiplies the GsIDMATRIX element by -1; DS loads that
 * element sign-extended (lh) before the negate.
 */
/* DS 0x8002ed30 (Mirror_matrix_set) */
/* STRICT */
void Mirror_matrix_set(void)
{
	MATRIX m;
	MATRIX T_Wsmatrix;
	RCUT   M_cut;

	Mirror_view(&G.pRoom->pRcut[G.SaveData.Cut_no], &M_cut, G.Mirror_flg, G.Mirror_pos);
	T_Wsmatrix = GsWSMATRIX;
	Set_view(M_cut.View_p, M_cut.View_r);
	m = GsIDMATRIX;
	if (G.Mirror_flg != 2)
	{
		m.m[0][0] *= -1;
	}
	else
	{
		m.m[1][1] *= -1;
	}
	CompM(&m, &GsWSMATRIX, &GsMWSMATRIX);
	GsWSMATRIX = T_Wsmatrix;
}

/*
 * Late_set - DS 0x8002eeb4
 * Set the semi-transparency rate (tpage bits 5-6) of all packets of pMw.
 */
/* DS 0x8002eeb4 (Late_set) */
/* STRICT */
void Late_set(MODEL_WORK *pMw, USHORT Late)
{
	POLY_GT3 *gt3;
	POLY_GT4 *gt4;
	ULONG     i;

	gt3 = (POLY_GT3 *)pMw->pPacket;
	gt4 = (POLY_GT4 *)pMw->pPacket2;
	i = ((TMD_MEM *)pMw->pTmd)->n_poly * 2;
	while (i-- != 0)
	{
		gt3->tpage = (gt3->tpage & 0xff9f) | Late << 5;
		gt3++;
	}
	i = ((TMD_MEM *)pMw->pTmd2)->n_poly * 2;
	while (i-- != 0)
	{
		gt4->tpage = (gt4->tpage & 0xff9f) | Late << 5;
		gt4++;
	}
}
