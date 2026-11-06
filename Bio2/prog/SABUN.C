/*
 * SABUN.C - Enemy sabun (frame-difference) animation blending
 * Resident Evil 2 (SLUS-00748) decompilation
 * Source: D:\Bio2\prog\SABUN.C
 */

#include "TYPES.H"
#include <INLINE_C.H>
#include <LIBGS.H>
#include <LIBGTE.H>
#include "GTE_OPS.H"
#include "SABUN.H"
#include "EM_SUB.H"
#include "JOINT.H"
#include "TITLE.H"

/* GTE commands issued as the real cop2 words with no nop padding (the INLINE_C.H _b macros leave a placeholder word) */
#define Gte_gpf12_cop2() __asm__ volatile ("cop2 0x198003D")
#define Gte_gpl12_cop2() __asm__ volatile ("cop2 0x1A8003E")

/* One 6-byte frame vector record (SHORT vx, vy, vz; SVECTOR field names) at idx * 6 from the
 * SA frame base. Retail Sa_parts_allmv (DS 0x8004baf0): idx * 6 is built with sll/addu, then
 * "lh a0,0x0(v1)" (DS 0x8004bc14), "lh v0,0x2(v1)" (DS 0x8004bc20), "lh v0,0x4(v1)" (DS 0x8004bc2c). */
typedef struct {
	SHORT vx;
	SHORT vy;
	SHORT vz;
} SA_VEC;

/* DS 0x8004b3b8 (Sa_dat_set) */
/* STRICT */
void Sa_dat_set(ENEMY_WORK *pEm, ULONG *pSa)
{
	ULONG  *pBits;
	ULONG   Bit_no;
	ULONG **ppHead;
	UINT    Parts_cnt;

	pEm->pSa_dat = pSa;
	pBits        = pSa;
	if (*pBits != 0) {
		Bit_no    = 0;
		pSa       = pSa + 3;
		ppHead    = &pEm->pSin_parts_ptr->pSa_dat_head;
		Parts_cnt = pEm->pTmd[-1] >> 1;
		do {
			*ppHead = (ULONG *)0;
			if ((*pBits & 1 << Bit_no) != 0) {
				*ppHead = pSa;
				pSa += pSa[2] + 3;
			}
			ppHead = ppHead + sizeof(PARTS_W) / sizeof(ULONG *);		/* one PARTS_W */
			Parts_cnt--;
			Bit_no++;
		} while (Parts_cnt != 0);
	}
}

/*
 * Blends frame A (pSa_dat_head[0]) and frame B (pSa_dat[1] further on) with weight
 * pSa_dat_head[3] into the TMD vertices, then into every part listed in the KAN table
 * entry for Parts_no. SA_sv0 / SA_sv1 are real locals (the original aliased two
 * consecutive stack slots through pointer arithmetic).
 */
/* DS 0x8004b434 (Sa_parts_mod) */
/* Retail form: __complex__ unsigned long locals carry consumed intermediates (header/model pointers, table root, offset word, count guard); unsigned wrap-around identities are kept exactly as retail writes them. */
void Sa_parts_mod(ENEMY_WORK *pEm, PARTS_W *pP_ptr)
{
	register ULONG   i;
	register LONG    P0;
	register LONG    P1;
	register LONG    Data_byte;
	register PARTS_W *pO;
	SVECTOR  SA_sv0;
	SVECTOR  SA_sv1;
	SVECTOR  Tmp_sv;
	register SVECTOR *pOrg_sv;
	register ULONG   *pT_head;
	register short   *S_dat0;
	register short   *S_dat1;
	register ULONG   *ko_link_ptr;
	register ULONG   *link_ptr;
	register UCHAR   *kodata;
	__complex__ unsigned long part_header, table_root, offset_word, count_guard;
	__complex__ long  first_stride;

	__imag__ part_header = (ULONG)pP_ptr->pTmd;
	i       = ((ULONG *)__imag__ part_header)[1];
	pOrg_sv = (SVECTOR *)((ULONG *)__imag__ part_header)[0];

	__real__ part_header = (ULONG)pP_ptr->pSa_dat_head;
	ko_link_ptr = (ULONG *)((ULONG *)__real__ part_header)[0];
	S_dat0 = (short *)((ULONG)ko_link_ptr + (ULONG)pEm->pSa_dat);

	P1 = *(USHORT *)((UCHAR *)__real__ part_header + 0xC);
	P0 = 0xFFF - P1;

	__real__ first_stride = ((LONG *)__real__ part_header)[1];
	S_dat1 = S_dat0 + ((__real__ first_stride / 2) * 2);

	SA_sv0.vx = *S_dat0++;
	SA_sv0.vy = *S_dat0++;
	SA_sv0.vz = *S_dat0++;

	do {
		gte_ldIR0(P0);
		gte_ldsv(&SA_sv0);
		gte_gpf12();

		SA_sv1.vx = *S_dat1++;
		SA_sv1.vy = *S_dat1++;
		SA_sv1.vz = *S_dat1++;

		gte_ldIR0(P1);
		gte_ldsv(&SA_sv1);
		gte_gpl12();

		SA_sv0.vx = *S_dat0++;
		SA_sv0.vy = *S_dat0++;
		SA_sv0.vz = *S_dat0++;

		gte_stsv(pOrg_sv);

		i--;
		pOrg_sv++;
	} while (i != 0);

	pT_head = pEm->pSa_dat;
	do {
		__real__ table_root = (ULONG)pEm->pKan_t_ptr;

		__real__ offset_word = (ULONG)((LONG *)pT_head)[1];
		S_dat0 = (short *)(__real__ offset_word + (ULONG)pT_head);
		S_dat0 = (short *)-(-((ULONG)S_dat0 + __real__ offset_word) + __real__ offset_word);

		ko_link_ptr = (ULONG *)(__real__ table_root + (*(USHORT *)__real__ table_root & 0xFFFC));
	} while (0);

	__imag__ table_root = pP_ptr->Parts_no;

	do {
		__imag__ offset_word = (ULONG)((LONG *)pT_head)[2];
	} while (0);
	link_ptr = ko_link_ptr + __imag__ table_root;
	__imag__ part_header = *link_ptr;

	S_dat1 = (short *)((ULONG)S_dat0 + __imag__ offset_word);
	kodata = (UCHAR *)ko_link_ptr + (__imag__ part_header >> 16);

	i = __imag__ part_header & 0xFFFF;
	pO = pEm->pSin_parts_ptr;

	Data_byte = i--;
	__real__ count_guard = (ULONG)Data_byte;
	__real__ count_guard = -(-(__real__ count_guard + i) + i);
	if (__real__ count_guard != 0) {
		do {
			SA_sv0.vx = S_dat0[*kodata * 3 + 0];
			SA_sv0.vy = S_dat0[*kodata * 3 + 1];
			SA_sv0.vz = S_dat0[*kodata * 3 + 2];

			gte_ldIR0(P0);
			gte_ldsv(&SA_sv0);
			gte_gpf12();

			SA_sv1.vx = S_dat1[*kodata * 3 + 0];
			SA_sv1.vy = S_dat1[*kodata * 3 + 1];
			SA_sv1.vz = S_dat1[*kodata * 3 + 2];

			gte_ldIR0(P1);
			gte_ldsv(&SA_sv1);
			gte_gpl12();

			gte_stlvl((VECTOR *)&pO[*kodata].Pos_x);

			kodata++;
		} while ((Data_byte = i--), (__real__ count_guard = (ULONG)Data_byte), (__real__ count_guard = -(-(__real__ count_guard + i) + i)), __real__ count_guard != 0);
	}
}

/* DS 0x8004b734 (Sa_parts_allmv2) */
/* STRICT */
void Sa_parts_allmv2(ENEMY_WORK *pEm, PARTS_W *pP_ptr)
{
	register ULONG Cnt, Vtx_cnt, Blk_left;
	register long Inv_w, W, Frm_len, Stride;
	register PARTS_W *pParts, *pPw;
	SVECTOR SA_sv;
	register SVECTOR *pVtx_cur, *pVtx;
	register ULONG *pT_head;
	register short *pFrm_cur, *pFrm_blk, *pFrm;
	register ULONG *ko_link_ptr, *pEnt_p;
	register UCHAR *pIdx;
	register ULONG Blk_cnt, Blk_no, h_no;

	Blk_no = 0;								/* DS sets the block counter before the first loop, so the (Blk_no + 1) * Frm_step start offset is a multiply in the block loop */

	/* frame A -> vertex array */
	pT_head = pP_ptr->pTmd;
	Cnt = Vtx_cnt = pT_head[1];
	pVtx_cur = pVtx = (SVECTOR *)pT_head[0];

	pFrm_cur = pFrm = (short *)(pP_ptr->pSa_dat_head[0] + (ULONG)pEm->pSa_dat);

	do {
		pVtx_cur->vx = *pFrm_cur++;
		pVtx_cur->vy = *pFrm_cur++;
		pVtx_cur->vz = *pFrm_cur++;
		pVtx_cur++;
	} while (--Cnt);

	/* blend each block (weight pSa_dat_head[blk+3]) over the vertices */
	Blk_cnt = Blk_left = pP_ptr->pSa_dat_head[2] & 0xFFFF;

	Frm_len = pP_ptr->pSa_dat_head[1];

	do {
		W = pP_ptr->pSa_dat_head[Blk_no + 3] & 0xFFFF;
		Inv_w = 0xFFF - W;

		pFrm_cur = pFrm + (Blk_no + 1) * (Frm_len >> 1);

		pVtx_cur = pVtx;

		Cnt = Vtx_cnt;

		do {
			gte_lddp(Inv_w);
			gte_ldsv(pVtx_cur);
			gte_gpf12();

			SA_sv.vx = *pFrm_cur++;
			SA_sv.vy = *pFrm_cur++;
			SA_sv.vz = *pFrm_cur++;

			gte_lddp(W);
			gte_ldsv(&SA_sv);
			gte_gpl12();

			gte_stsv(pVtx_cur);

			Cnt--;
			pVtx_cur++;
		} while (Cnt);

		Blk_no++;
	} while (--Blk_cnt);

	/* part positions from the KAN entry for Parts_no */
	pParts = pEm->pSin_parts_ptr;

	ko_link_ptr = (ULONG *)((UCHAR *)pEm->pKan_t_ptr + (*(USHORT *)pEm->pKan_t_ptr & 0xFFFC));

	pEnt_p = ko_link_ptr + pP_ptr->Parts_no;
	pIdx = (UCHAR *)ko_link_ptr + (*pEnt_p >> 16);

	pFrm_cur = (short *)(pEm->pSa_dat[1] + (ULONG)pEm->pSa_dat);

	Cnt = *pEnt_p & 0xFFFF;
	while (Cnt-- > 0) {
		pPw = pParts + *pIdx;
		pPw->Pos_x = pFrm_cur[*pIdx * 3 + 0];
		pPw->Pos_y = pFrm_cur[*pIdx * 3 + 1];
		pPw->Pos_z = pFrm_cur[*pIdx * 3 + 2];
		pIdx++;
	}

	/* per block: blend the entry's parts with the block's frame (stride pSa_dat[2]) */
	Stride = pEm->pSa_dat[2];

	Blk_no = 0;
	do {
		pIdx = (UCHAR *)ko_link_ptr + ((*pEnt_p & 0xFFFF0000) >> 16);

		h_no = (pP_ptr->pSa_dat_head[Blk_no + 3] & 0xFFFF0000) >> 16;
		pFrm_blk = (short *)((UCHAR *)pFrm_cur + Stride * h_no);

		Cnt = *pEnt_p & 0xFFFF;
		while (Cnt-- > 0) {
			pPw = pParts + *pIdx;
			gte_lddp(Inv_w);
			gte_ldlvl(&pPw->Pos_x);
			gte_gpf12();

			SA_sv.vx = pFrm_blk[*pIdx * 3 + 0];
			SA_sv.vy = pFrm_blk[*pIdx * 3 + 1];
			SA_sv.vz = pFrm_blk[*pIdx * 3 + 2];

			gte_lddp(W);
			gte_ldsv(&SA_sv);
			gte_gpl12();

			gte_stlvl(&pPw->Pos_x);

			pIdx++;
		}

		Blk_no++;
	} while (--Blk_left);
}

/*
 * Frame-A copy into the vertices, per-block blend, then (only when Parts_no is in
 * range of the KAN count) the entry's parts are placed from the frame data.
 */
/* DS 0x8004baf0 (Sa_parts_allmv) */
/* Retail form: __complex__ unsigned long locals carry the record address / decoded weight (unsigned identities kept as retail). gte_gpf12_b / gte_gpl12_b spots use the project's cop2-only macros (Gte_gpf12_cop2 / Gte_gpl12_cop2) as the rest of this file does. */
void Sa_parts_allmv(ENEMY_WORK *pEm, PARTS_W *pP_ptr)
{
	register LONG   i, Oi, k, j;
	register LONG   P0, P1, Data_byte, Data_byte1;
	register PARTS_W *pO, *pP;
	SVECTOR  SA_sv0;
	register SVECTOR *pOrg_sv, *pOrg;
	register ULONG  *pT_head;
	register short  *S_dat0, *S_dat_or, *S_dat2, *S_dat3;
	register ULONG  *ko_link_ptr, *link_ptr;
	register ULONG   Max_parts;
	register UCHAR  *kodata, *pKo;
	register UCHAR   P_no;
	register ULONG   Sabun_num, Sabun_no, h_no;
	register ULONG  *pSa_dat_head, *pSa_dat;
	__complex__ unsigned long record_address, record_word;

	Sabun_no = 1;

	pT_head = pP_ptr->pTmd;
	i = Oi = pT_head[1];
	pOrg_sv = pOrg = (SVECTOR *)pT_head[0];

	pSa_dat_head = pP_ptr->pSa_dat_head;

	pSa_dat = pEm->pSa_dat;

	S_dat0 = S_dat_or = (short *)(pSa_dat_head[0] + (ULONG)pSa_dat);

	do {
		pOrg_sv->vx = *S_dat0++;
		pOrg_sv->vy = *S_dat0++;
		pOrg_sv->vz = *S_dat0++;
		pOrg_sv++;
		i--;
	} while (i);

	Sabun_num = *(USHORT *)(pSa_dat_head + 2);

	Data_byte = pSa_dat_head[1] / 2;

	pO = (PARTS_W *)-(-((ULONG)pEm->pSin_parts_ptr + (ULONG)Data_byte + (ULONG)Data_byte) + ((ULONG)Data_byte << 1));

	__real__ record_address = (ULONG)pEm->pKan_t_ptr;
	ko_link_ptr = (ULONG *)((UCHAR *)pEm->pKan_t_ptr + (*(USHORT *)pEm->pKan_t_ptr & 0xFFFC));

	P_no = pP_ptr->Parts_no;
	P_no = (UCHAR)-(-((ULONG)P_no + (ULONG)Data_byte) + (ULONG)Data_byte);
	link_ptr = ko_link_ptr + P_no;
	kodata = pKo = (UCHAR *)ko_link_ptr + (*link_ptr >> 16);

	S_dat2 = (short *)(pSa_dat[1] + (ULONG)pSa_dat);

	Max_parts = *(USHORT *)(__real__ record_address + sizeof(ULONG));

	if (P_no < Max_parts) {
		j = i = *link_ptr & 0xFFFF;
		while ((ULONG)i-- > 0) {
			k = *kodata;
			pP = pO + k;

			pP->Pos_x = S_dat2[k * 3 + 0];
			pP->Pos_y = S_dat2[k * 3 + 1];
			pP->Pos_z = S_dat2[k * 3 + 2];
			kodata++;
		}
	}

	Data_byte1 = pSa_dat[2];

	do {
		__imag__ record_address = Data_byte * Sabun_no;
		__real__ record_address = (ULONG)(pSa_dat_head + Sabun_no);

		__real__ record_word = (USHORT)-(-(((ULONG *)__real__ record_address)[2] + __real__ record_address + __real__ record_address) + (__real__ record_address << 1));
		P1 = -(-(__real__ record_word + __imag__ record_address) + __imag__ record_address);
		P0 = 0xFFF - P1;

		if (P1) {
			S_dat0 = S_dat_or + __imag__ record_address;

			pOrg_sv = pOrg;

			i = Oi;
			do {
				gte_ldIR0(P0);
				gte_ldsv(pOrg_sv);

				SA_sv0.vx = *S_dat0++;

				Gte_gpf12_cop2();
				SA_sv0.vy = *S_dat0++;
				SA_sv0.vz = *S_dat0;

				gte_ldIR0(P1);
				gte_ldsv(&SA_sv0);

				i--;
				S_dat0++;
				Gte_gpl12_cop2();

				gte_stsv(pOrg_sv);

				pOrg_sv++;
			} while (i);

			if (P_no + 1 <= Max_parts) {

				kodata = pKo;

				__real__ record_word = -(-((((ULONG *)__real__ record_address)[2] >> 16) + __real__ record_address + __real__ record_address + __real__ record_address) + __real__ record_address * 3);
				h_no = -(-(__real__ record_word + __imag__ record_address + __imag__ record_address + __imag__ record_address) + __imag__ record_address * 3);
				S_dat3 = (short *)((UCHAR *)S_dat2 + Data_byte1 * h_no);

				i = j;
				k = *kodata;
				while ((ULONG)i-- > 0) {

					pP = pO + k;
					gte_ldIR0(P0);
					gte_ldlvl(&pP->Pos_x);

					gte_gpf12();

					SA_sv0.vx = S_dat3[k * 3 + 0];
					SA_sv0.vy = S_dat3[k * 3 + 1];
					SA_sv0.vz = S_dat3[k * 3 + 2];

					gte_ldIR0(P1);
					gte_ldsv(&SA_sv0);

					kodata++;
					k = *kodata;
					Gte_gpl12_cop2();

					gte_stlvl(&pP->Pos_x);

				}
			}
		}
		Sabun_no++;

	} while (--Sabun_num);

}

/* DS 0x8004be28 (Sa_parts_offset_allmv) */
void Sa_parts_offset_allmv(ENEMY_WORK *pEm, PARTS_W *pP_ptr)
{	register long Cnt, Inv_w, W, Stride; register PARTS_W *pParts; SVECTOR SA_sv; register short *pFrm, *pSrc; __complex__ unsigned long header_index, next_data, Inv_base;
	register ULONG Kan_cnt, Blk_cnt, Hdr_addr, h_no; register ULONG *pHead, *pSa_dat;

	pHead = pP_ptr->pSa_dat_head;

	pSa_dat = pEm->pSa_dat;

	pParts = pEm->pSin_parts_ptr;

	pFrm = (short *)(pSa_dat[1] + (ULONG)pSa_dat);

	Kan_cnt = *(USHORT *)&pEm->pKan_t_ptr[1];

	__real__ header_index = 1; if( pP_ptr->Parts_no + 1 < Kan_cnt ){

		Cnt = (long)((Kan_cnt - 1) << 15) >> 15;

		if ((ULONG)Cnt-- > 0) { pP_ptr = (PARTS_W *)(ULONG)(pFrm + 3); pEm = (ENEMY_WORK *)&pParts[1].Pos_z; do {
			*(long *)((ULONG)pEm - 8) = ((short *)pP_ptr)[0];
			*(long *)((ULONG)pEm - 4) = ((short *)pP_ptr)[1];
			*(long *)pEm = ((short *)pP_ptr)[2];

			__real__ next_data = (ULONG)pP_ptr; __real__ next_data += 6; pP_ptr = (PARTS_W *)__real__ next_data;
			__real__ next_data = (ULONG)pEm; __real__ next_data += sizeof(PARTS_W); pEm = (ENEMY_WORK *)__real__ next_data;	/* one PARTS_W */ } while ((ULONG)Cnt-- > 0); }
	}



	Blk_cnt = *(USHORT *)(pHead + 2);


	Stride = pSa_dat[2];


	__real__ Inv_base = 0xFFF; Hdr_addr = __real__ header_index * sizeof(ULONG) + (ULONG)pHead; do{

		W = ((ULONG *)Hdr_addr)[2] & 0xFFFF;
		/* 0 - W + Inv_base == Inv_base - W (mod 2^32); this form keeps 0xfff out of a callee-saved register (retail frame, see Sa_morph_trans) */
		Inv_w = 0 - W + __real__ Inv_base;


		h_no = ((ULONG *)Hdr_addr)[2] >> 16;
		pSrc = (short *)( (UCHAR *)pFrm + Stride * h_no );


		Cnt = Kan_cnt - 1; if ((ULONG)Cnt-- > 0) { pSrc += 3; pP_ptr = (PARTS_W *)&pParts[1].Pos_x; do {
			gte_lddp( Inv_w );
			gte_ldlvl( (long *)pP_ptr );
			gte_gpf12();
			SA_sv.vx = pSrc[0];
			SA_sv.vy = pSrc[1];
			SA_sv.vz = pSrc[2];
			gte_lddp( W );
			gte_ldsv( &SA_sv );
			gte_gpl12();
			gte_stlvl( (long *)pP_ptr );

			pP_ptr = (PARTS_W *)((ULONG)pP_ptr + sizeof(PARTS_W));	/* one PARTS_W */
			__real__ next_data = (ULONG)pSrc; __real__ next_data += 6; pSrc = (short *)__real__ next_data;

		} while ((ULONG)Cnt-- > 0); }


		Hdr_addr += sizeof(ULONG);

	}while( --Blk_cnt );

}

/*
 * GTE morph helper: frame 1 is copied into the TMD vertex array (5 vertices per
 * pass, so the vertex count must be a multiple of 5), then each morph target k
 * (weight pSa_head[3+k], 0..0xfff) is blended into every vertex (gpf12/gpl12):
 * v = v*(0xfff-w)/0x1000 + target*w/0x1000.
 * pP_ptr is the second argument the caller in EM36.C passes; this function does not read it.
 */
/* DS 0x8004bf90 (Sa_morph_trans) */
/* STRICT */
void Sa_morph_trans(ENEMY_WORK *pEm, PARTS_W *pP_ptr, ULONG *pTmd, ULONG *pSa_head)
{
	SVECTOR  Tmp_sv;
	SVECTOR *pVtx;
	SVECTOR *pVtx_w;
	short   *pFrm;
	short   *pSrc;
	ULONG    Vtx_num;
	ULONG    Vtx_left;
	ULONG    Blk_left;
	ULONG    Frm_step;
	ULONG    Max_w;
	ULONG    k;
	ULONG    Weight;
	ULONG    W0;

	k = 1;
	Vtx_left = Vtx_num = pTmd[1];
	pVtx_w = pVtx = (SVECTOR *)pTmd[0];
	pSrc = (short *)pEm->pSa_dat;
	pSrc = pFrm = (short *)( pSa_head[0] + (unsigned long)pSrc );

	/* frame 1 -> vertex array, five vertices per pass */
	do {
		pVtx_w->vx = *pSrc++;
		pVtx_w->vy = *pSrc++;
		pVtx_w->vz = *pSrc++;
		pVtx_w++;
		pVtx_w->vx = *pSrc++;
		pVtx_w->vy = *pSrc++;
		pVtx_w->vz = *pSrc++;
		pVtx_w++;
		pVtx_w->vx = *pSrc++;
		pVtx_w->vy = *pSrc++;
		pVtx_w->vz = *pSrc++;
		pVtx_w++;
		pVtx_w->vx = *pSrc++;
		pVtx_w->vy = *pSrc++;
		pVtx_w->vz = *pSrc++;
		pVtx_w++;
		pVtx_w->vx = *pSrc++;
		pVtx_w->vy = *pSrc++;
		pVtx_w->vz = *pSrc++;
		pVtx_w++;
		Vtx_left -= 5;
	} while (Vtx_left);

	Max_w = 0xfff;
	Frm_step = (UINT)pSa_head[1] >> 1;
	Blk_left = (USHORT)pSa_head[2];
	do {
		Weight = (USHORT)pSa_head[k + 2];
		W0 = Max_w - Weight;
		if (Weight) {
			/* DS keeps the frame offset k * Frm_step in a register that is advanced by Frm_step per block (mult before the loop, addu at the loop tail) */
			pSrc = pFrm + k * Frm_step;
			pVtx_w = pVtx;
			Vtx_left = Vtx_num;
			do {
				gte_lddp(W0);
				gte_ldsv(pVtx_w);
				Tmp_sv.vx = *pSrc++;
				gte_gpf12_b();
				Tmp_sv.vy = *pSrc++;
				Tmp_sv.vz = *pSrc;
				gte_lddp(Weight);
				gte_ldsv(&Tmp_sv);
				pSrc++;
				Vtx_left--;
				gte_gpl12_b();
				gte_stsv(pVtx_w);
				pVtx_w++;
			} while (Vtx_left);
			k++;
		} else
			k++;
	} while (--Blk_left);
}
