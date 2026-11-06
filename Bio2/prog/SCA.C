/*
 * SCA.C - Room collision: hit tests, ground height, floor search
 * Resident Evil 2 (SLUS-00748) decompilation
 * Source: D:\Bio2\prog\SCA.C
 */

#include "TYPES.H"
#include "ROOM.H"
#include "DIVCHK.H"
#include <ASM.H>
#include <LIBCD.H>
#include <LIBGPU.H>
#include <LIBGS.H>
#include <LIBGTE.H>
#include <LIBSND.H>
#include "SCA.H"
#include "EM_SUB.H"
#include "OM.H"
#include "OMA.H"
#include "SUB.H"
#include "flag.h"
#include "SPL_TBL.H"

/* Height of one floor level in world units. */
#define SCA_LEVEL_H 0x708

/* Hit handlers for the shape table below (defined further down). */
ULONG Sca_hit_box(ENEMY_WORK *pEm, long R, SCA_DATA *pScd);
ULONG Sca_hit_naname_a(ENEMY_WORK *pEm, long R, SCA_DATA *pT_xz);
ULONG Sca_hit_naname_b(ENEMY_WORK *pEm, long R, SCA_DATA *pT_xz);
ULONG Sca_hit_naname_c(ENEMY_WORK *pEm, long R, SCA_DATA *pT_xz);
ULONG Sca_hit_naname_d(ENEMY_WORK *pEm, long R, SCA_DATA *pT_xz);
ULONG Sca_hit_hishi(ENEMY_WORK *pEm, long R, SCA_DATA *pT_xz);
ULONG Sca_hit_circle(ENEMY_WORK *pEm, long R, SCA_DATA *pT_xz);
ULONG Sca_hit_koban_x(ENEMY_WORK *pEm, long R, SCA_DATA *pT_xz);
ULONG Sca_hit_koban_z(ENEMY_WORK *pEm, long R, SCA_DATA *pT_xz);
ULONG Sca_hit_slope(ENEMY_WORK *pEm, long R, SCA_DATA *pT_xz);
ULONG Sca_hit_curve(ENEMY_WORK *pEm, long R, SCA_DATA *pT_xz);

/* Hit handler per shape, indexed by Id & 0xf */
typedef ULONG (*SCA_RTN_FN)(ENEMY_WORK *pEm, long R, SCA_DATA *pT_xz);
/* DS 0x800a737c (Sca_rtn_tbl) */
static SCA_RTN_FN Sca_rtn_tbl[14] = {
	Sca_hit_box, Sca_hit_naname_a, Sca_hit_naname_b, Sca_hit_naname_c, Sca_hit_naname_d,
	Sca_hit_hishi, Sca_hit_circle, Sca_hit_koban_x, Sca_hit_koban_z, Sca_hit_box,
	Sca_hit_box, Sca_hit_slope, Sca_hit_box, Sca_hit_curve,
};

/* DS 0x800a73b4 (Sca_no_ck_tbl): one byte per Id & 0xf; nonzero means Sca_ck_line skips that shape */
static UCHAR Sca_no_ck_tbl[16] = {
	0x00, 0x01, 0x01, 0x01, 0x01, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00,
};

/* Module statics: SCA's .bss block in DS (0x800c3b68-0x800c3b94, between PC_EVENT's and SCE_AT's blocks; object
 * statics come before the commons). The compiler emits uninitialised file statics in the order of their first
 * declaration, so this list is in DS address order. */
static short      Hit_flg_0;       /* DS 0x800c3b68 - hit flags accumulated by Sca_ck_hit */
static SCA_DATA **pSca_data;       /* DS 0x800c3b6c */
static LONG       Old_x;           /* DS 0x800c3b70 */
static LONG       Old_z;           /* DS 0x800c3b74 */
static short      Hit_flg;         /* DS 0x800c3b78 - hit flags accumulated by Sca_ck_hit_om */
static SHORT      Gnd_y;           /* DS 0x800c3b7c */
static ULONG      In_flg;          /* DS 0x800c3b80 */
/* DS 0x800c3b84 (Tmp_Sca): scratch circle built by the koban functions (one SCA_DATA, completed at the end of the
 * file). Declared here without a bound so the compiler does not treat the 16-byte object as small data: the stores
 * share one lui/addiu base, as DS addresses it. */
static SCA_DATA   Tmp_Sca[];

/* DS 0x800dcbc8 (Ground_in_flg) */
long Ground_in_flg;

/* DS 0x800dcc2c (Ground_in_pos) - lowest ground offset under the position, found by Sca_get_ground (Beta name).
 * Oma_pl_updown_ck and the enemy overlays EM22, EM24, EM29 and EM34 read it. */
long Ground_in_pos;

/* DS 0x800d5be4 (Ceiling) - set by Sca_get_ground; retail keeps it as zero bytes in the image, so the zero initialiser keeps it in .data. */
long Ceiling;

/* DS 0x800ea198 (Ceiling_in_pos). A single long: DS addresses it like a small object (lw/sw with the symbol, no shared address register). */
long Ceiling_in_pos;

/* DS 0x800ea19c: the 140 bytes up to VBLANK_MINUS (0x800ea228): Ceiling_wk_ofs (COMMON key 433, 4 bytes) + Ceiling_wk_ctr (key 434, 136 bytes). No code in the main executable references them; the bytes are zero in the image. */
unsigned long Ceiling_wk_ofs;

/* DS 0x800ea1a0: 136 more unreferenced bytes (COMMON key 434, before VBLANK_MINUS) */
unsigned char Ceiling_wk_ctr[136];

/* DS 0x8004c198 (Sca_get_area) */
/* STRICT */
ULONG Sca_get_area(long X, long Z, long Sx, long Sz)
{
	return (1 << ((UINT)(X - Sx) >> 0x1f)) << ((UINT)(Z - Sz) >> 0x1e & 2);
}

/* DS 0x8004c1bc (Sca_ck_hit) */
/* CODEGEN: retail's statement shape, kept with readable names. Two spots use a GCC __complex__
 * local the way retail's reconstruction does (same device as St_exit, STATUS.C): Ang_fix carries
 * the recomputed R into the two Pos_x/Pos_z uses through two different real/imag halves, and
 * Ck_cur/Ck_new share one flag-update block (label ck_update) reached by goto from every shape
 * case 1..6, instead of six separate "Hit_flg_0 |= (USHORT)Ck_flg" statements. */
ULONG Sca_ck_hit(VECTOR *pPos, long R, ULONG Floor, ULONG Flg)
{
	ENEMY_WORK *pEm;
	SCA_DATA *pT_xz;
	SCA_DATA *pEnd;
	ULONG Area;
	ULONG Id_mask;       /* Flg & 0xffff: entry must share at least one Id bit */
	__complex__ unsigned long Ck_cur; /* current hit flags, shared by the case 1..6 update block */
	__complex__ unsigned long Ck_new; /* new hit flags from the shape call, shared by the case 1..6 update block */
	__complex__ long Ang_fix; /* the recomputed R, carried into Pos_x and Pos_z separately */
	long  Pos_x;         /* pPos->vx + R, updated when R is recomputed or the body is pushed */
	long  Pos_z;         /* pPos->vz + R */

	/* Retail reads the G fields through a block-local GLOBAL pointer, and it stores the first
	 * list entry through pSca_data before it loads pEm. This order keeps that address sequence. */
	{
		GLOBAL *pG = &G;

		pSca_data = pG->pSca_hit_data;
		*pSca_data = 0;
		pEm = pG->pEm;
	}
	Id_mask = Flg & 0xffff;
	Flg >>= 16;
	pT_xz = (SCA_DATA *)G.pRoom->pSca;
	pEnd = pT_xz + ((SCA_HEAD *)pT_xz)->Num;
	Pos_x = pPos->vx;
	Pos_z = pPos->vz;
	/* The head's Cx/Cz sit at the same offsets as the first entry's X/Z (SCA_HEAD and SCA_DATA
	 * share this address); retail reads them as pT_xz->X/Z, through the SCA_DATA pointer already
	 * in hand, instead of a second SCA_HEAD cast. */
	Area = Sca_get_area(Pos_x, Pos_z, pT_xz->X, pT_xz->Z);
	Pos_x += R;
	Pos_z += R;
	Hit_flg_0 = 0;

	goto next;
loop2:
	{
		if ((pT_xz->Type & Area) == 0) goto next;

		if ((R & 1) != 0) {
			/* Odd radius: the enemy footprint is rotated toward the box centre. The angle is
			 * folded into one quadrant and R is blended between the box's half-extents. Retail
			 * keeps the angle in one reused SHORT local (Ang below) across the atan2 result, the
			 * quadrant fold and the rcos/rsin argument, instead of three separately typed locals. */
			SHORT Ang;
			long  Tmp_x, Tmp_z;

			/* The x delta is formed first, and Pos_z is reused for the z delta, then copied to
			 * Tmp_z before the atan2 call. Retail forms the angle in nested one-pass do-while
			 * blocks, which weights the Pos_z uses as loop references and keeps retail's register
			 * for Pos_z. Pos_z is assigned again below before it is read, so the reuse and the
			 * Tmp_z copy change no value. */
			do {
				do {
					Tmp_x = (pT_xz->X + (pT_xz->W >> 1)) - Pos_x;
					Pos_z = (pT_xz->Z + (pT_xz->D >> 1)) - Pos_z;
					Tmp_z = Pos_z;
					Ang = ratan2(Tmp_z, Tmp_x);
				} while (0);
			} while (0);
			Ang -= pEm->Cdir_y;
			Ang &= 0xfff;
			if ((Ang & 0xc00) == 0xc00) {
				Ang = 0x1000 - Ang;
			} else if ((Ang & 0x800) != 0) {
				Ang -= 0x800;
			} else if ((Ang & 0x400) != 0) {
				Ang = 0x800 - Ang;
			}
			Pos_z = pEm->Atd[0].D;
			R = pEm->Atd[0].W;
			do {
				if (pEm->Atd[0].D < pEm->Atd[0].W) {
					R = Pos_z + (((R - Pos_z) * rcos(Ang)) >> 12);
				} else {
					R += ((Pos_z - R) * rsin(Ang)) >> 12;
				}
				__real__ Ang_fix = R;
			} while (0);
			Pos_x = pPos->vx + __real__ Ang_fix;
			Pos_z = pPos->vz + R;
		}

		if ((UINT)(Pos_x - pT_xz->X) >= (UINT)pT_xz->W + (UINT)(R * 2)) goto next;
		if ((UINT)(Pos_z - pT_xz->Z) >= (UINT)pT_xz->D + (UINT)(R * 2)) goto next;
		if ((pT_xz->Id & Id_mask) == 0) goto next;
		if ((pT_xz->Id & Flg) != 0) goto next;
		if ((pT_xz->Floor & Floor) == 0) goto next;

		*pSca_data = pT_xz;
		pSca_data++;
		*pSca_data = (SCA_DATA *)0x0;

		if (Flg != 0) {
			/* Excluded-Id pass: the shape handler moves the enemy out of the box. */
			Old_x = pEm->Atd[0].X;
			Old_z = pEm->Atd[0].Z;
			if (Sca_rtn_tbl[pT_xz->Id & 0xf](pEm, R, pT_xz) != 0) {
				long Dif;

				Hit_flg_0 |= 1;

				Dif = pEm->Atd[0].X - Old_x;
				Pos_x += Dif;
				pEm->Pos_x += Dif;
				pEm->Base_pos_x += Dif;

				Dif = pEm->Atd[0].Z - Old_z;
				Pos_z += Dif;
				pEm->Pos_z += Dif;
				pEm->Base_pos_z += Dif;
				if (Dif != 0) {
					pEm->Be_flg |= 0x4000;
				}
			}
		} else {
			/* Plain collision: classify the shape from Id & 0xf. Shapes 1..6 run a per-shape
			 * check and join at ck_update to fold the result into Hit_flg_0; 0, 7, 8 and 9..12
			 * set fixed flag bits. */
			switch (pT_xz->Id & 0xf) {
			case 0:
			case 7:
			case 8:
				Hit_flg_0 |= 1;
				break;
			case 1:
				__real__ Ck_new = Sca_ck_naname_a((VECTOR *)pEm->Atd, R, pT_xz);
				__real__ Ck_cur = (USHORT)Hit_flg_0;
ck_update:
				if (R) {
					__real__ Ck_cur |= __real__ Ck_new;
					Hit_flg_0 = __real__ Ck_cur;
				} else {
					__real__ Ck_cur |= __real__ Ck_new;
					Hit_flg_0 = __real__ Ck_cur;
				}
				break;
			case 2:
				__real__ Ck_new = Sca_ck_naname_b((VECTOR *)pEm->Atd, R, pT_xz);
				__real__ Ck_cur = (USHORT)Hit_flg_0;
				goto ck_update;
			case 3:
				__real__ Ck_new = Sca_ck_naname_c((VECTOR *)pEm->Atd, R, pT_xz);
				__real__ Ck_cur = (USHORT)Hit_flg_0;
				goto ck_update;
			case 4:
				__real__ Ck_new = Sca_ck_naname_d((VECTOR *)pEm->Atd, R, pT_xz);
				__real__ Ck_cur = (USHORT)Hit_flg_0;
				goto ck_update;
			case 5:
				__real__ Ck_new = Sca_ck_hishi((VECTOR *)pEm->Atd, R, pT_xz);
				__real__ Ck_cur = (USHORT)Hit_flg_0;
				goto ck_update;
			case 6:
				__real__ Ck_new = Sca_ck_circle((VECTOR *)pEm->Atd, R, pT_xz);
				__real__ Ck_cur = (USHORT)Hit_flg_0;
				goto ck_update;
			case 9:
				Hit_flg_0 |= 3;
				break;
			case 10:
				Hit_flg_0 |= 4;
				break;
			case 11:
				Hit_flg_0 |= 8;
				break;
			case 12:
				Hit_flg_0 |= 0x10;
				pStairs = pT_xz;
				break;
			default:
				break;
			}
		}
	}
next:
	/* The loop test is a one-pass do-while: its references to pEnd weigh as loop references,
	 * which gives pEnd the register retail uses for it. */
	do {
		if (++pT_xz != pEnd) goto loop2;
	} while (0);
	return Hit_flg_0;
}

/* DS 0x8004c658 (Sca_ck_hit_om) */
ULONG Sca_ck_hit_om(OBJ_MODEL_WORK *pOm, ULONG Att, ULONG Flg)
{
	register SCA_DATA *pT_xz;   /* list header first, then the entry being tested */
	register SCA_DATA *pEnd;    /* holds the header entry count first, then the end of the list */
	USHORT Area;
	ULONG Id;                   /* Id of the entry for the two flag tests */
	register ULONG Floor_bit;
	register long  Pos_x;       /* model centre X: Pos_x + Atd[0].Atw_x + W, refreshed after a box push */
	register long  Pos_z;       /* model centre Z: Pos_z + Atd[0].Atw_z + D */
	register long  Rx;          /* full width of the model box: W * 2 */
	register long  Rz;          /* full depth of the model box: D * 2 */

	(void)Att;       /* not read by this routine; kept to match the mockup prototype */
	if ((pOm->Be_flg & 8) != 0) {
		return 0;
	}

	Pos_x = pOm->Pos_x + pOm->Atd[0].Atw_x;
	Pos_z = pOm->Pos_z + pOm->Atd[0].Atw_z;
	pT_xz = (SCA_DATA *)G.pRoom->pSca;
	/* The entry count is first held in pEnd so that the compiler gives pEnd the register
	 * priority DS shows (DS itself loads the count into the scratch register v0, scales it
	 * and adds it to the header address). */
	pEnd = (SCA_DATA *)((SCA_HEAD *)pT_xz)->Num;
	pEnd = pT_xz + (long)pEnd;
	Area = Sca_get_area(Pos_x, Pos_z, ((SCA_HEAD *)pT_xz)->Cx, ((SCA_HEAD *)pT_xz)->Cz);
	Rx = pOm->Atd[0].W;
	Rz = pOm->Atd[0].D;
	Floor_bit = 1UL << pOm->nFloor;
	Hit_flg = 0;
	Pos_x += Rx;
	Pos_z += Rz;
	Rx <<= 1;
	Rz <<= 1;

	/* The list starts at the entry after the header: the first pass enters at the step. */
	goto next;
loop2:
	{
		if ((pT_xz->Type & Area) == 0) goto next;
		if ((UINT)(Pos_x - pT_xz->X) >= (UINT)pT_xz->W + (UINT)Rx) goto next;
		if ((UINT)(Pos_z - pT_xz->Z) >= (UINT)pT_xz->D + (UINT)Rz) goto next;
		Id = pT_xz->Id;
		if ((Id & 0x4000) == 0) goto next;
		if ((Id & Flg) != 0) goto next;
		if ((pT_xz->Floor & Floor_bit) == 0) goto next;

		if ((pT_xz->Id & 0xf) != 10) {
			if (Flg != 0) {
				Sca_hit_box((ENEMY_WORK *)pOm, Rz >> 1, pT_xz);
				Pos_x = pOm->Pos_x + pOm->Atd[0].Atw_x + (Rx >> 1);
				Pos_z = pOm->Pos_z + pOm->Atd[0].Atw_z + (Rz >> 1);
			}
			Hit_flg |= 1;
		} else {
			Hit_flg |= 4;
		}
	}
next:
	pT_xz++;
	if (pT_xz != pEnd) goto loop2;
	return (ULONG)Hit_flg;
}

/* DS 0x8004c858 (Sca_hit_box2) */
/* STRICT */
ULONG Sca_hit_box2(ENEMY_WORK *pEm, long R, SCA_DATA *pT_xz)
{
	long Lim_x;    /* allowed X offset: nearer of the far (+X) and near (-X) edges */
	long Lim_z;    /* allowed Z offset: nearer of the far (+Z) and near (-Z) edges */
	long Far_x;
	long Near_x;
	long Far_z;
	long Near_z;

	Far_x  = (pT_xz->W + pT_xz->X + pEm->Atd[0].W) - pEm->Atd[0].X + 1;
	Near_x = (pT_xz->X - pEm->Atd[0].W) - pEm->Atd[0].X - 1;
	Lim_x = Far_x;
	if (-Near_x < Far_x) {
		Lim_x = Near_x;
	}

	Far_z  = (pT_xz->D + pT_xz->Z + R) - pEm->Atd[0].Z + 1;
	Near_z = (pT_xz->Z - R) - pEm->Atd[0].Z - 1;
	Lim_z = Far_z;
	if (-Near_z < Far_z) {
		Lim_z = Near_z;
	}

	return Sca_hosei_box(pEm, (SVECTOR *)&pEm->Sca_old_x, Lim_x, Lim_z);
}

/* DS 0x8004c900 (Sca_hit_box) */
/* CODEGEN: Same field loads, arithmetic and comparisons as DS; ours orders two independent halfword pairs and their subtractions differently with other registers, with equal length */
ULONG Sca_hit_box(ENEMY_WORK *pEm, long R, SCA_DATA *pScd)
{
	register long Gap_x;	/* (Sca_old_x + Atd.W) - pScd->X: old position against box, X */
	register long Gap_z;	/* (Sca_old_z + Atd.D) - pScd->Z: old position against box, Z */
	register unsigned long Side;	/* bit 1: push out on X, bit 0: push out on Z */
	register long Span_x;	/* Atd.W * 2 + pScd->W: separation at which the boxes touch on X */
	register long Span_z;	/* Atd.D * 2 + pScd->D: separation at which the boxes touch on Z */
	register long Pos;	/* box centre on the pushed axis (pScd->X or Z plus half the box) */
	register long Dold;	/* Atd.X (or Z) minus the saved position: sign selects the push direction */

	Gap_x = pEm->Sca_old_x + pEm->Atd[0].W - pScd->X;
	Gap_z = pEm->Sca_old_z + pEm->Atd[0].D - pScd->Z;
	Span_x = pEm->Atd[0].W * 2 + pScd->W;
	Span_z = pEm->Atd[0].D * 2 + pScd->D;

	/* Unsigned compares: a negative gap is "outside" on that axis. */
	Side = ( (unsigned long)Gap_x >= Span_x ) << 1;
	Side |= (unsigned long)Gap_z >= Span_z;

	if( Gap_x == -1 || Gap_x == Span_x + 1 )
		Side = 2;

	if( Gap_z == -1 || Gap_z == pScd->D + pEm->Atd[0].D * 2 + 1 )
		Side = 1;

	if( Side == 0 ) return Sca_hit_box2( pEm, R, pScd );

	if( Side & 2 ) {
		Dold = pEm->Atd[0].X - pEm->Sca_old_x;
		/* the separation is no longer needed, so Span_x holds the push extent on X */
		Span_x = pEm->Atd[0].W + ( pScd->W >> 1 ) + 1;
		Pos = pScd->X + ( pScd->W >> 1 );
		pEm->Atd[0].X = ( Dold >= 0 ) ? Pos - Span_x : Pos + Span_x;
	}
	if( Side & 1 ) {
		Dold = pEm->Atd[0].Z - pEm->Sca_old_z;
		/* the separation is no longer needed, so Span_z holds the push extent on Z */
		Span_z = pEm->Atd[0].D + ( pScd->D >> 1 ) + 1;
		Pos = pScd->Z + ( pScd->D >> 1 );
		pEm->Atd[0].Z = ( Dold >= 0 ) ? Pos - Span_z : Pos + Span_z;
	}
	return 1;
}

/* DS 0x8004ca68 (Sca_hosei_box) */
/* STRICT */
ULONG Sca_hosei_box(ENEMY_WORK *pEm, SVECTOR *pOld, long X, long Z)
{
	/* retail reserves 8 more bytes of locals (Sca_hosei_box frame 8); never read */
	volatile int Rsv[2];
	long  Ex;        /* Atd[0].X before the correction, reused by the single-axis slides */
	long  Ez;        /* Atd[0].Z before the correction */
	UINT  Mode;      /* bit 0: the move on X points against the saved position, bit 1: same on Z */

	/* pOld is not read; the saved position comes from pEm->Sca_old_x/z. */
	(void)pOld;
	Mode = (UINT)(X ^ (pEm->Atd[0].X - pEm->Sca_old_x)) >> 31;
	Mode |= ((UINT)(Z ^ (pEm->Atd[0].Z - pEm->Sca_old_z)) >> 30) & 2;
	Ex = pEm->Atd[0].X;
	Ez = pEm->Atd[0].Z;

	switch (Mode) {
	case 1:
		/* X only: slide on X when the X step is small. */
		if (abs(X) < 0x191) {
			pEm->Atd[0].X = Ex + X;
			return 1;
		}
		break;
	case 2:
		/* Z only: slide on Z when the Z step is small. */
		if (abs(Z) < 0x191) {
			pEm->Atd[0].Z = Ez + Z;
			return 1;
		}
		break;
	case 3:
		break;
	default:
		goto Agree;
	}

	/* Fallback: slide along the smaller step if it is under 0x321, else revert to the saved
	 * position. */
	if (abs(X) < abs(Z)) {
		if (abs(X) >= 0x321) {
			goto Revert;
		}
		pEm->Atd[0].X += X;
	} else {
		if (abs(Z) >= 0x321) {
			goto Revert;
		}
		pEm->Atd[0].Z += Z;
	}
	return 1;

Agree:
	/* Both steps agree in sign: slide along the axis with the larger step. */
	if (abs(X) < abs(Z)) {
		pEm->Atd[0].X += X;
	} else {
		pEm->Atd[0].Z += Z;
	}
	return 1;

Revert:
	pEm->Atd[0].X = pEm->Sca_old_x;
	pEm->Atd[0].Z = pEm->Sca_old_z;
	return 1;
}

/* DS 0x8004cbd0 (Sca_hit_naname_a) */
/* CODEGEN: Same field loads, arithmetic, mult and calls as DS; ours uses other registers, a 64-byte frame where DS reserves 72 with no extra byte read, and a dead spill placed differently, with equal length */
ULONG Sca_hit_naname_a(ENEMY_WORK *pEm, long R, SCA_DATA *pT_xz)
{
	LONG Diag_z, X1, X0, Y1, Y0, Tmp, Em_x, Em_z;
	LONG Px, Pz, Tx;

	Em_x = pEm->Atd[0].X;
	Em_z = pEm->Atd[0].Z;
	Diag_z = ( -( R * 2 ) - pT_xz->D ) * ( Em_x - ( pT_xz->X - R ) );
	Diag_z /= pT_xz->W + R * 2;

	if( Diag_z < Em_z - ( pT_xz->D + pT_xz->Z ) ){
		X0 = (short)( pT_xz->X / 18 );
		Y0 = ( pT_xz->D + pT_xz->Z ) / 18;
		X1 = ( pT_xz->W + pT_xz->X ) / 18;
		Y1 = (short)( pT_xz->Z / 18 );

		Tmp = ( Y1 - Y0 ) * ( pEm->Sca_old_x / 18 ) - ( X1 - X0 ) * ( pEm->Sca_old_z / 18 ) - X0 * Y1 + X1 * Y0;

		if( Tmp < 0 ){
			if( (unsigned long)( Em_x - pT_xz->X ) < pT_xz->W + R && (unsigned long)( Em_z - pT_xz->Z ) < pT_xz->D + R )
				return Sca_hit_box( pEm, R, pT_xz );

			return 1;
		}

		/* Diag_z is the wall height at Em_x until this line; here it becomes the enemy's z distance past that wall */
		Diag_z = Em_z - ( pT_xz->D + pT_xz->Z ) - Diag_z;
		Tx = ( pT_xz->W + R ) * Diag_z / ( pT_xz->D + R );

		Px = ( Tx * Diag_z * Diag_z ) / ( Tx * Tx + Diag_z * Diag_z );
		Pz = ( Tx * Tx * Diag_z ) / ( Tx * Tx + Diag_z * Diag_z );

		if( abs( Px ) > 400 ) goto old2;
		if( abs( Pz ) > 400 ) goto old2;

		pEm->Atd[0].X = Em_x - Px;
		pEm->Atd[0].Z -= Pz;

		Tmp = ( Em_x / 18 - X0 ) * ( Y1 - Y0 ) - ( Em_z / 18 - Y0 ) * ( X1 - X0 );

		if( Tmp < 0 ) goto old2;
		return 1;

old2:
		pEm->Atd[0].X = pEm->Sca_old_x;
		pEm->Atd[0].Z = pEm->Sca_old_z;
		return 1;
	}

	return 0;
}

/* DS 0x8004cfc8 (Sca_ck_naname_a) */
/* STRICT */
ULONG Sca_ck_naname_a(VECTOR *pPos, long R, SCA_DATA *pT_xz)
{
	long Dx;      /* pos.x against the left edge, inset by R */
	long Slope;   /* -(D + 2R) */
	long Span;    /* W + 2R */
	long Dz;      /* pos.z against the far (+Z) edge, inset by R */

	Dx = pPos->vx - (pT_xz->X - R);
	Slope = -pT_xz->D - R * 2;
	Span = pT_xz->W + R * 2;
	Dz = pPos->vz - (pT_xz->Z + pT_xz->D + R);
	{
		long Quot;
		DIV_S(Quot, Dx * Slope, Span);
		return (ULONG)(Quot < Dz);
	}
}

/* DS 0x8004d048 (Sca_hit_naname_b) */
ULONG Sca_hit_naname_b(ENEMY_WORK *pEm, long R, SCA_DATA *pT_xz)
{
	register long Diag_z, Cx1, Cx_near, Cz1, Cz_near, Tmp, Em_x, Em_z;
	register short X1, Z1;
	register long Qx, Qz, Qa;

	Em_x = pEm->Atd[0].X;
	Em_z = pEm->Atd[0].Z;
	X1 = pT_xz->W + pT_xz->X;
	Z1 = pT_xz->D + pT_xz->Z;

	Diag_z = ( Z1 - ( pT_xz->Z - R ) ) * ( Em_x - pT_xz->X );
	Diag_z /= X1 + R - pT_xz->X;

	if( Diag_z < Em_z - ( pT_xz->Z - R ) ){

		Cx_near = (short)( pT_xz->X / 18 );
		Cz_near = (short)( pT_xz->Z / 18 );
		Cx1 = (short)( X1 / 18 );
		Cz1 = (short)( Z1 / 18 );

		Tmp = ( Cz1 - Cz_near ) * ( pEm->Sca_old_x / 18 ) - ( Cx1 - Cx_near ) * ( pEm->Sca_old_z / 18 ) - Cx_near * Cz1 + Cx1 * Cz_near;

		if( Tmp < 0 ){

			if( (ULONG)( Em_x - ( pT_xz->X - R ) ) < pT_xz->W + R && (ULONG)( Em_z - pT_xz->Z ) < pT_xz->D + R )

				return Sca_hit_box( pEm, R, pT_xz );

			return 1;
		}

		Diag_z = Em_z - ( pT_xz->Z - R ) - Diag_z;
		Qa = ( X1 + R - pT_xz->X ) * Diag_z / ( Z1 - ( pT_xz->Z - R ) );

		Qx = ( Qa * Diag_z * Diag_z ) / ( Qa * Qa + Diag_z * Diag_z );
		Qz = ( Qa * Qa * Diag_z ) / ( Qa * Qa + Diag_z * Diag_z );

		if( abs( Qx ) > 400 ) goto old2;
		if( abs( Qz ) > 400 ) goto old2;

		pEm->Atd[0].X = Em_x + Qx;
		pEm->Atd[0].Z -= Qz;

		Tmp = ( Em_x / 18 - Cx_near ) * ( Cz1 - Cz_near ) - ( Em_z / 18 - Cz_near ) * ( Cx1 - Cx_near );

		if( Tmp < 0 ) goto old2;
		return 1;
old2:
		pEm->Atd[0].X = pEm->Sca_old_x;
		pEm->Atd[0].Z = pEm->Sca_old_z;
		return 1;
	}

	return 0;
}

/* DS 0x8004d484 (Sca_ck_naname_b) */
/* STRICT */
ULONG Sca_ck_naname_b(VECTOR *pPos, long R, SCA_DATA *pT_xz)
{
	long Dx;      /* pos.x against the far (+X) edge, inset by R */
	long Slope;   /* -(D + 2R) */
	long Span;    /* -(W + 2R) */
	long Dz;      /* pos.z against the far (+Z) edge, inset by R */

	Dx = pPos->vx - (pT_xz->X + pT_xz->W + R);
	Slope = -(pT_xz->D + R * 2);
	Span = -(pT_xz->W + R * 2);
	Dz = pPos->vz - (pT_xz->Z + pT_xz->D + R);
	{
		long Quot;
		DIV_S(Quot, Dx * Slope, Span);
		return (ULONG)(Quot < Dz);
	}
}

/* DS 0x8004d508 (Sca_hit_naname_c) */
ULONG Sca_hit_naname_c(ENEMY_WORK *pEm, long R, SCA_DATA *pT_xz)
{
	register long ZZ, Tmp, X1, X0, Y1, Y0, Pos_x, Pos_z;
	register short Wx, Dz;
	register long Px, Pz, Tx;

	Pos_x = pEm->Atd[0].X;
	Pos_z = pEm->Atd[0].Z;
	Wx = pT_xz->W + pT_xz->X;
	Dz = pT_xz->D + pT_xz->Z;

	ZZ = (Dz + R - pT_xz->Z) * (Pos_x - (pT_xz->X - R));
	ZZ /= Wx - (pT_xz->X - R);

	if (Pos_z - pT_xz->Z < ZZ) {

		X0 = (short)(pT_xz->X / 18);
		Y0 = (short)(pT_xz->Z / 18);
		X1 = (short)(Wx / 18);
		Y1 = (short)(Dz / 18);

		Tmp = (Y1 - Y0) * (pEm->Sca_old_x / 18) - (X1 - X0) * (pEm->Sca_old_z / 18) - X0 * Y1 + X1 * Y0;	/* retail: old position without the Atw offsets */

		if (Tmp > 0) {

			if ((ULONG)(Pos_x - pT_xz->X) < pT_xz->W + R && (ULONG)(Pos_z - (pT_xz->Z - R)) < pT_xz->D + R)

				return Sca_hit_box(pEm, R, pT_xz);

			return 1;
		}

		ZZ = Pos_z - pT_xz->Z - ZZ;
		Tx = (Wx - (pT_xz->X - R)) * ZZ / (Dz + R - pT_xz->Z);

		Px = (Tx * ZZ * ZZ) / (Tx * Tx + ZZ * ZZ);
		Pz = (Tx * Tx * ZZ) / (Tx * Tx + ZZ * ZZ);

		if (abs(Px) > 400) goto old2;
		if (abs(Pz) > 400) goto old2;

		pEm->Atd[0].X = Pos_x + Px;
		pEm->Atd[0].Z -= Pz;

		Tmp = (Pos_x / 18 - X0) * (Y1 - Y0) - (Pos_z / 18 - Y0) * (X1 - X0);

		if (Tmp > 0) goto old2;
		return 1;
old2:
		pEm->Atd[0].X = pEm->Sca_old_x;
		pEm->Atd[0].Z = pEm->Sca_old_z;
		return 1;
	}

	return 0;
}

/* DS 0x8004d940 (Sca_ck_naname_c) */
/* STRICT */
ULONG Sca_ck_naname_c(VECTOR *pPos, long R, SCA_DATA *pT_xz)
{
	long Dx;      /* pos.x against the left edge, inset by R */
	long Slope;   /* D + 2R */
	long Span;    /* W + 2R */
	long Dz;      /* pos.z against the near (-Z) edge, inset by R */

	Dx = pPos->vx - (pT_xz->X - R);
	Slope = pT_xz->D + R * 2;
	Span = pT_xz->W + R * 2;
	Dz = pPos->vz - (pT_xz->Z - R);
	{
		long Quot;
		DIV_S(Quot, Dx * Slope, Span);
		return (ULONG)(Dz < Quot);
	}
}

/* DS 0x8004d9b4 (Sca_hit_naname_d) */
/* CODEGEN: Same field loads, arithmetic, mult and calls as DS; ours uses other registers and places the halfword spill of s5 at a different point with the same stored value, with equal length */
ULONG Sca_hit_naname_d(ENEMY_WORK *pEm, long R, SCA_DATA *pT_xz)
{
	register long Diag_z, Cx_near, Cx1, Cz_near, Cz_far, Tmp, Em_x, Em_z;
	register short X1, Z1;
	register long Qx, Qz, Qa;

	Em_x = pEm->Atd[0].X;
	Em_z = pEm->Atd[0].Z;
	X1 = pT_xz->W + pT_xz->X;
	Z1 = pT_xz->D + pT_xz->Z;

	Diag_z = ( pT_xz->Z - ( Z1 + R ) ) * ( Em_x - pT_xz->X );
	Diag_z /= X1 + R - pT_xz->X;

	if( Em_z - ( Z1 + R ) < Diag_z ){
		Cx_near = (short)( pT_xz->X / 18 );
		Cz_far = (short)( Z1 / 18 );
		Cx1 = (short)( X1 / 18 );
		Cz_near = (short)( pT_xz->Z / 18 );

		Tmp = ( Cz_near - Cz_far ) * ( pEm->Sca_old_x / 18 ) - ( Cx1 - Cx_near ) * ( pEm->Sca_old_z / 18 ) - Cx_near * Cz_near + Cx1 * Cz_far;

		if( Tmp > 0 ){
			if( (unsigned long)( Em_x - ( pT_xz->X - R ) ) < pT_xz->W + R && (unsigned long)( Em_z - ( pT_xz->Z - R ) ) < pT_xz->D + R )
				return Sca_hit_box( pEm, R, pT_xz );
			return 1;
		}

		Diag_z = Em_z - ( Z1 + R ) - Diag_z;
		Qa = ( X1 + R - pT_xz->X ) * Diag_z / ( Z1 + R - pT_xz->Z );

		Qx = ( Qa * Diag_z * Diag_z ) / ( Qa * Qa + Diag_z * Diag_z );
		Qz = ( Qa * Qa * Diag_z ) / ( Qa * Qa + Diag_z * Diag_z );

		if( abs( Qx ) <= 400 && abs( Qz ) <= 400 ) {
			pEm->Atd[0].X = Em_x - Qx;
			pEm->Atd[0].Z -= Qz;

			Tmp = ( Em_x / 18 - Cx_near ) * ( Cz_near - Cz_far ) - ( Em_z / 18 - Cz_far ) * ( Cx1 - Cx_near );
			if( Tmp <= 0 )
				return 1;
		}
		pEm->Atd[0].X = pEm->Sca_old_x;
		pEm->Atd[0].Z = pEm->Sca_old_z;
		return 1;
	}

	return 0;
}

/* DS 0x8004dde8 (Sca_ck_naname_d) */
/* STRICT */
ULONG Sca_ck_naname_d(VECTOR *pPos, long R, SCA_DATA *pT_xz)
{
	/* Diagonal-edge test written as one expression, as DS evaluates it in one block:
	 *   pos.z against the near (-Z) edge, inset by R
	 *   < (pos.x against the far (+X) edge, inset by R) * -(D + 2R) / (W + 2R).
	 * The slope numerator is -D - 2R (DS: subu from zero, then subtracts R << 1),
	 * and the quotient is a plain signed divide (DS keeps the divide-by-zero and
	 * overflow break checks that cc1psx emits for "/"). */
	return (ULONG)(pPos->vz - (pT_xz->Z - R) < (pPos->vx - (pT_xz->X + pT_xz->W + R)) * (-pT_xz->D - R * 2) / (pT_xz->W + R * 2));
}

/* DS 0x8004de64 (Sca_hit_hishi) */
/* Retail form: __complex__ unsigned long carries the consumed Z/X quadrant bits; the shared no-hit exit is a labelled default return. */
ULONG Sca_hit_hishi(ENEMY_WORK *pEm, long R, SCA_DATA *pT_xz)
{
	register long ZZ, XX, Tmp, Tmp_x, Tmp_z, X1, X0, Y1, Y0;
	register short Wx, Dz, Cx, Cz;
	__complex__ unsigned long quadrant;

	Wx = pT_xz->W + pT_xz->X;
	Dz = pT_xz->D + pT_xz->Z;

	Cx = pT_xz->X + (pT_xz->W >> 1);
	Cz = pT_xz->Z + (pT_xz->D >> 1);

	__real__ quadrant = ((ULONG)(pEm->Atd[0].Z - Cz) >> 30) & 2;
	__imag__ quadrant = (ULONG)(pEm->Atd[0].X - Cx) >> 31;

	switch ((long)(__real__ quadrant | __imag__ quadrant)) {
	case 0:
		ZZ = (Cz - (Dz + R)) * (pEm->Atd[0].X + pEm->Atd[0].Atw_x - Cx);

		ZZ /= Wx + R - Cx;

		if (pEm->Atd[0].Z + pEm->Atd[0].Atw_z - (Dz + R) >= ZZ) return 0;

		ZZ = pEm->Atd[0].Z + pEm->Atd[0].Atw_z - (Dz + R) - ZZ;

		XX = (Wx + R - Cx) * ZZ / (Dz + R - Cz);

		Tmp_x = (XX * ZZ * ZZ) / (XX * XX + ZZ * ZZ);
		Tmp_z = (XX * XX * ZZ) / (XX * XX + ZZ * ZZ);

		if (abs(Tmp_x) > 400) goto old;
		if (abs(Tmp_z) > 400) goto old;

		pEm->Atd[0].X -= Tmp_x;
		pEm->Atd[0].Z -= Tmp_z;

		X0 = (short)(Cx / 18);
		Y0 = (short)(Dz / 18);
		X1 = (short)(Wx / 18);
		Y1 = (short)(Cz / 18);
		Tmp = ((pEm->Atd[0].X + pEm->Atd[0].Atw_x) / 18 - X0) * (Y1 - Y0) - ((pEm->Atd[0].Z + pEm->Atd[0].Atw_z) / 18 - Y0) * (X1 - X0);

		if (Tmp > 0) goto old;

		return 1;

	case 1:
		ZZ = (Dz + R - Cz) * (pEm->Atd[0].X + pEm->Atd[0].Atw_x - (pT_xz->X - R));

		ZZ /= Cx - (pT_xz->X - R);

		if (pEm->Atd[0].Z + pEm->Atd[0].Atw_z - Cz >= ZZ) return 0;
		ZZ = pEm->Atd[0].Z + pEm->Atd[0].Atw_z - Cz - ZZ;
		XX = (Cx - (pT_xz->X - R)) * ZZ / (Dz + R - Cz);

		Tmp_x = (XX * ZZ * ZZ) / (XX * XX + ZZ * ZZ);
		Tmp_z = (XX * XX * ZZ) / (XX * XX + ZZ * ZZ);

		if (abs(Tmp_x) > 400) goto old;
		if (abs(Tmp_z) > 400) goto old;

		pEm->Atd[0].X += Tmp_x;
		pEm->Atd[0].Z -= Tmp_z;

		X0 = (short)(pT_xz->X / 18);
		Y0 = (short)(Cz / 18);
		X1 = (short)(Cx / 18);
		Y1 = (short)(Dz / 18);
		Tmp = ((pEm->Atd[0].X + pEm->Atd[0].Atw_x) / 18 - X0) * (Y1 - Y0) - ((pEm->Atd[0].Z + pEm->Atd[0].Atw_z) / 18 - Y0) * (X1 - X0);

		if (Tmp > 0) goto old;
		return 1;

	case 2:
		ZZ = (Cz - (pT_xz->Z - R)) * (pEm->Atd[0].X + pEm->Atd[0].Atw_x - Cx);

		ZZ /= Wx + R - Cx;

		if (ZZ >= pEm->Atd[0].Z + pEm->Atd[0].Atw_z - (pT_xz->Z - R)) return 0;
		ZZ = pEm->Atd[0].Z + pEm->Atd[0].Atw_z - (pT_xz->Z - R) - ZZ;

		XX = (Wx + R - Cx) * ZZ / (Cz - (pT_xz->Z - R));

		Tmp_x = (XX * ZZ * ZZ) / (XX * XX + ZZ * ZZ);
		Tmp_z = (XX * XX * ZZ) / (XX * XX + ZZ * ZZ);

		if (abs(Tmp_x) > 400) goto old;
		if (abs(Tmp_z) > 400) goto old;

		pEm->Atd[0].X += Tmp_x;
		pEm->Atd[0].Z -= Tmp_z;

		X0 = (short)(Cx / 18);
		Y0 = (short)(pT_xz->Z / 18);
		X1 = (short)(Wx / 18);
		Y1 = (short)(Cz / 18);
		Tmp = ((pEm->Atd[0].X + pEm->Atd[0].Atw_x) / 18 - X0) * (Y1 - Y0) - ((pEm->Atd[0].Z + pEm->Atd[0].Atw_z) / 18 - Y0) * (X1 - X0);

		if (Tmp >= 0) return 1;
		goto old;

	case 3:
		ZZ = (pT_xz->Z - R - Cz) * (pEm->Atd[0].X + pEm->Atd[0].Atw_x - (pT_xz->X - R));

		ZZ /= Cx - (pT_xz->X - R);

		if (ZZ >= pEm->Atd[0].Z + pEm->Atd[0].Atw_z - Cz) goto hishi_no_hit;
		ZZ = pEm->Atd[0].Z + pEm->Atd[0].Atw_z - Cz - ZZ;

		XX = (Cx - (pT_xz->X - R)) * ZZ / (Cz - (pT_xz->Z - R));

		Tmp_x = (XX * ZZ * ZZ) / (XX * XX + ZZ * ZZ);
		Tmp_z = (XX * XX * ZZ) / (XX * XX + ZZ * ZZ);

		if (abs(Tmp_x) > 400) goto old;
		if (abs(Tmp_z) > 400) goto old;

		pEm->Atd[0].X -= Tmp_x;
		pEm->Atd[0].Z -= Tmp_z;

		X0 = (short)(pT_xz->X / 18);
		Y0 = (short)(Cz / 18);
		X1 = (short)(Cx / 18);
		Y1 = (short)(pT_xz->Z / 18);
		Tmp = ((pEm->Atd[0].X + pEm->Atd[0].Atw_x) / 18 - X0) * (Y1 - Y0) - ((pEm->Atd[0].Z + pEm->Atd[0].Atw_z) / 18 - Y0) * (X1 - X0);

		if (Tmp >= 0) return 1;
	}

old:
	pEm->Atd[0].X = pEm->Sca_old_x;
	pEm->Atd[0].Z = pEm->Sca_old_z;
	return 1;

hishi_no_hit:
	switch (0) default: return 0;
}

/* DS 0x8004ea14 (Sca_ck_hishi) */
/* STRICT */
ULONG Sca_ck_hishi(VECTOR *pPos, long R, SCA_DATA *pT_xz)
{
	short Sx_end;	/* X + W, right edge of the box */
	short Sz_end;	/* Z + D, far edge of the box */
	short Cx;		/* diamond centre X: X + W / 2 */
	short Cz;		/* diamond centre Z: Z + D / 2 */
	short Quad;		/* bit 0: Dx < 0, bit 1: Dz < 0 */
	long  Quot;

	Sx_end = pT_xz->W + pT_xz->X;
	Sz_end = pT_xz->D + pT_xz->Z;

	Cx = pT_xz->X + (pT_xz->W >> 1);
	Cz = pT_xz->Z + (pT_xz->D >> 1);

	Quad = ((unsigned long)(pPos->vz - Cz) >> 30) & 2;
	Quad |= (unsigned long)(pPos->vx - Cx) >> 31;

	switch (Quad) {
	case 0:					/* Dx >= 0, Dz >= 0 */
		Quot = (Cz - (Sz_end + R)) * (pPos->vx - Cx);
		Quot /= Sx_end + R - Cx;

		if (pPos->vz - (Sz_end + R) < Quot) {
			return 1;
		}
		break;
	case 1:					/* Dx < 0, Dz >= 0 */
		Quot = (Sz_end + R - Cz) * (pPos->vx - (pT_xz->X - R));
		Quot /= Cx - (pT_xz->X - R);

		if (pPos->vz - Cz < Quot) {
			return 1;
		}
		break;
	case 2:					/* Dx >= 0, Dz < 0 */
		Quot = (Cz - (pT_xz->Z - R)) * (pPos->vx - Cx);
		Quot /= Sx_end + R - Cx;

		if (Quot < pPos->vz - (pT_xz->Z - R)) {
			return 1;
		}
		break;
	case 3:					/* Dx < 0, Dz < 0 */
		Quot = (pT_xz->Z - R - Cz) * (pPos->vx - (pT_xz->X - R));
		Quot /= Cx - (pT_xz->X - R);

		if (Quot < pPos->vz - Cz) {
			return 1;
		}
		break;
	}
	return 0;
}

/* DS 0x8004ec50 (Sca_hit_circle) */
/* STRICT */
ULONG Sca_hit_circle(ENEMY_WORK *pEm, long R, SCA_DATA *pT_xz)
{
	long Half;    /* radius of the circular obstacle (W / 2) */
	long Dx;      /* enemy centre minus obstacle centre, X */
	long Dz;      /* enemy centre minus obstacle centre, Z */
	long Dist;
	long Pen;     /* Half + R before the SquareRoot0 call, then the penetration depth (Half + R) - Dist */

	Half = pT_xz->W >> 1;
	Dx = pEm->Atd[0].X - (pT_xz->X + Half);
	Dz = pEm->Atd[0].Z - (pT_xz->Z + Half);
	Pen = Half + R;
	Dist = SquareRoot0(Dx * Dx + Dz * Dz);
	Pen -= Dist;
	if (Pen < 1) {
		return 0;
	}
	{
		long Quot;
		DIV_S(Quot, (Dx + 8) * Pen, Dist);
		pEm->Atd[0].X += Quot;
	}
	{
		long Quot;
		DIV_S(Quot, (Dz + 8) * Pen, Dist);
		pEm->Atd[0].Z += Quot;
	}
	return 1;
}

/* DS 0x8004ed84 (Sca_ck_circle) */
/* STRICT */
ULONG Sca_ck_circle(VECTOR *pPos, long R, SCA_DATA *pT_xz)
{
	long Half;    /* radius of the circular obstacle (W / 2) */
	long Dx;
	long Dz;
	long Dist;
	long Lim;     /* Half + R, formed before the SquareRoot0 call */

	Half = pT_xz->W >> 1;
	Dx = pPos->vx - (pT_xz->X + Half);
	Dz = pPos->vz - (pT_xz->Z + Half);
	Lim  = Half + R;
	Dist = SquareRoot0(Dx * Dx + Dz * Dz);
	return (ULONG)(0 < Lim - Dist);
}

/* DS 0x8004edf0 (Sca_hit_koban_x) */
ULONG Sca_hit_koban_x(ENEMY_WORK *pEm, long R, SCA_DATA *pT_xz)
{
	register short Tmp0, Tmp1;
	register ULONG Id;

	/* bit 1: pEm is left of (X + W - D/2); bit 0: pEm is left of (X + D/2) */
	Tmp0 = pT_xz->W + pT_xz->X - (pT_xz->D >> 1);
	Tmp1 = pT_xz->X + (pT_xz->D >> 1);
	Id = ((ULONG)(pEm->Atd[0].X - Tmp0) >> 30) & 2;
	Id |= (ULONG)(pEm->Atd[0].X - Tmp1) >> 31;

	/* Cases laid out 0, 2, 3 as in DS; zone 1 does not occur. The two circle cases
	 * share the merged tail at the end of the switch; no explicit return after the
	 * switch (DS leaves v0 from the last callee). */
	switch (Id) {
	case 0:
		/* Near end: circle at the lower-X end of the coin. */
		Tmp_Sca[0].W = pT_xz->D;
		Tmp_Sca[0].X = (short)(pT_xz->W + pT_xz->X - pT_xz->D);
		Tmp_Sca[0].D = pT_xz->D;
		Tmp_Sca[0].Z = pT_xz->Z;
		Sca_hit_circle(pEm, R, Tmp_Sca);
		break;
	case 2:
		Sca_hit_box(pEm, R, pT_xz);
		break;
	case 3:
		/* Far end: circle at the upper-X end of the coin. */
		Tmp_Sca[0].W = pT_xz->D;
		Tmp_Sca[0].X = pT_xz->X;
		Tmp_Sca[0].D = pT_xz->D;
		Tmp_Sca[0].Z = pT_xz->Z;
		Sca_hit_circle(pEm, R, Tmp_Sca);
		break;
	}
}

/* DS 0x8004ef0c (Sca_ck_koban_x) */
/* STRICT */
ULONG Sca_ck_koban_x(VECTOR *pPos, long R, SCA_DATA *pT_xz)
{
	UINT  Zone;   /* same zone split as Sca_hit_koban_x, with D / 2 evaluated in place */

	Zone = ((UINT)(pPos->vx - (short)(pT_xz->W + pT_xz->X - (pT_xz->D >> 1))) >> 30) & 2;
	Zone |= (UINT)(pPos->vx - (short)(pT_xz->X + (pT_xz->D >> 1))) >> 31;

	switch (Zone) {
	case 0:
		Tmp_Sca[0].W = pT_xz->D;
		Tmp_Sca[0].X = (short)(pT_xz->W + pT_xz->X - pT_xz->D);
		Tmp_Sca[0].D = pT_xz->D;
		Tmp_Sca[0].Z = pT_xz->Z;
		return Sca_ck_circle(pPos, R, Tmp_Sca);
	case 2:
		return 1;
	case 3:
		Tmp_Sca[0].W = pT_xz->D;
		Tmp_Sca[0].X = pT_xz->X;
		Tmp_Sca[0].D = pT_xz->D;
		Tmp_Sca[0].Z = pT_xz->Z;
		return Sca_ck_circle(pPos, R, Tmp_Sca);
	}
}

/* DS 0x8004f044 (Sca_hit_koban_z) */
/* Retail form: the three cases only call and break; the function has no return statement (v0 is whatever the last callee left, as in DS), so the cases share one epilogue. */
ULONG Sca_hit_koban_z(ENEMY_WORK *pEm, long R, SCA_DATA *pT_xz)
{
	register short Tmp0, Tmp1;
	register ULONG Id;

	Tmp0 = pT_xz->D + pT_xz->Z - (pT_xz->W >> 1);
	Tmp1 = pT_xz->Z + (pT_xz->W >> 1);

	Id = ((ULONG)(pEm->Atd[0].Z - Tmp0) >> 30) & 2;
	Id |= (ULONG)(pEm->Atd[0].Z - Tmp1) >> 31;

	switch (Id) {
	case 0:
		/* Near end: circle at the lower-Z end of the coin. */
		Tmp_Sca[0].D = pT_xz->W;
		Tmp_Sca[0].Z = pT_xz->D + pT_xz->Z - pT_xz->W;

		Tmp_Sca[0].W = pT_xz->W;
		Tmp_Sca[0].X = pT_xz->X;
		Sca_hit_circle(pEm, R, Tmp_Sca);
		break;
	case 2:
		Sca_hit_box(pEm, R, pT_xz);
		break;
	case 3:
		/* Far end: circle at the upper-Z end of the coin. */
		Tmp_Sca[0].D = pT_xz->W;
		Tmp_Sca[0].Z = pT_xz->Z;

		Tmp_Sca[0].W = pT_xz->W;
		Tmp_Sca[0].X = pT_xz->X;
		Sca_hit_circle(pEm, R, Tmp_Sca);
		break;
	}
}

/* DS 0x8004f17c (Sca_ck_koban_z) */
/* STRICT */
ULONG Sca_ck_koban_z(VECTOR *pPos, long R, SCA_DATA *pT_xz)
{
	UINT  Zone;   /* same zone split as Sca_hit_koban_z, with W / 2 evaluated in place */

	Zone = ((UINT)(pPos->vz - (short)(pT_xz->D + pT_xz->Z - (pT_xz->W >> 1))) >> 30) & 2;
	Zone |= (UINT)(pPos->vz - (short)(pT_xz->Z + (pT_xz->W >> 1))) >> 31;

	switch (Zone) {
	case 0:
		Tmp_Sca[0].D = pT_xz->W;
		Tmp_Sca[0].Z = (short)(pT_xz->D + pT_xz->Z - pT_xz->W);
		Tmp_Sca[0].W = pT_xz->W;
		Tmp_Sca[0].X = pT_xz->X;
		return Sca_ck_circle(pPos, R, Tmp_Sca);
	case 2:
		return 1;
	case 3:
		Tmp_Sca[0].D = pT_xz->W;
		Tmp_Sca[0].Z = pT_xz->Z;
		Tmp_Sca[0].W = pT_xz->W;
		Tmp_Sca[0].X = pT_xz->X;
		return Sca_ck_circle(pPos, R, Tmp_Sca);
	}
}

/* DS 0x8004f2ac (Sca_hit_slope) */
/* Retail form: __complex__ values carry the consumed Type and cached Pos_y; the floor snap writes nFloor first, then Pos_y = -(nFloor * 1800). */
ULONG Sca_hit_slope(ENEMY_WORK *pEm, long R, SCA_DATA *pT_xz)
{
	__complex__ long cached_y;
	__complex__ short slope_type;

	Sca_get_slope_high(pEm->Atd[0].X, pEm->Atd[0].Z, R, pT_xz);
	__real__ slope_type = pT_xz->Type;

	__real__ cached_y = pEm->Pos_y;

	if (__real__ slope_type & 0x20) {

		/* Slope rises along Z: the enemy must overlap the box in X first (retail: no Atw_x offset). */
		if (pEm->Sca_old_x < pT_xz->X - R || pT_xz->X + pT_xz->W + R < pEm->Sca_old_x)

			return Sca_hit_box(pEm, R, pT_xz);

		if (pEm->Atd[0].Z < pT_xz->Z || pT_xz->Z + pT_xz->D < pEm->Atd[0].Z) {

			pEm->nFloor = (__real__ cached_y - 900) / -1800;
			pEm->Pos_y = -(pEm->nFloor * 1800);
			return 1;
		}

	} else {

		/* Slope rises along X: the enemy must overlap the box in Z first. */
		if (pEm->Sca_old_z + pEm->Atd[0].Atw_z < pT_xz->Z - R || pT_xz->Z + pT_xz->D + R < pEm->Sca_old_z + pEm->Atd[0].Atw_z)

			return Sca_hit_box(pEm, R, pT_xz);

		if (pEm->Atd[0].X < pT_xz->X || pT_xz->X + pT_xz->W < pEm->Atd[0].X) {

			pEm->nFloor = (__real__ cached_y - 900) / -1800;
			pEm->Pos_y = -(pEm->nFloor * 1800);
			return 1;
		}
	}

	pEm->Pos_y = Sca_get_slope_high(pEm->Atd[0].X, pEm->Atd[0].Z, R, pT_xz) - ((pT_xz->Type >> 6) & 0x1f) * 1800;

	pEm->nFloor = pEm->Pos_y / -1800;

	return 1;
}

/* DS 0x8004f49c (Sca_hit_stairs) */
/* STRICT */
ULONG Sca_hit_stairs(ENEMY_WORK *pEm, long R, SCA_DATA *pT_xz)
{
	register ULONG Rise;  /* minus the number of floor levels between the box low and high edge */
	register ULONG Flags; /* Type >> 4: bit 0 selects the entry end, bit 1 means the stairs run along Z */
	Flags = pT_xz->Type >> 4;

	if ((Flags & 2) != 0) {
		if ((ULONG)(pEm->Atd[0].X - 250 - pT_xz->X) > pT_xz->W - 500) return 0;
		if ((ULONG)(pEm->Atd[0].Z + 650 - pT_xz->Z) > pT_xz->D + 1300) return 0;
	} else {
		if ((ULONG)(pEm->Atd[0].Z - 250 - pT_xz->Z) > pT_xz->D - 500) return 0;
		if ((ULONG)(pEm->Atd[0].X + 650 - pT_xz->X) > pT_xz->W + 1300) return 0;
	}

	/* Stair state: rise over the box and the routine codes used by the enemy's stair logic. */
	Rise = (Sca_get_high(pT_xz) - Sca_get_low(pT_xz)) / -SCA_LEVEL_H;

	pEm->Routine_1 = 7;

	if (pEm->Routine_0 == 4)
		pEm->Routine_1 = 26;

	pEm->Routine_2 = 0;
	pEm->Timer1 = Rise - 1;
	pEm->Timer2 = 0;

	if ((Flags & 2) != 0) {
		if (pEm->Atd[0].Z - pT_xz->Z < (pT_xz->D >> 1)) {
			pEm->Timer0 = 0xc00;
			if ((Flags & 1) != 0) pEm->Timer2 = 1;
			pEm->Atd[0].Z = pT_xz->Z - R;

		} else {
			pEm->Timer0 = 0x400;
			if ((Flags & 1) == 0) pEm->Timer2 = 1;
			pEm->Atd[0].Z = pT_xz->Z + pT_xz->D + R;
		}
	} else {
		if (pEm->Atd[0].X - pT_xz->X < (pT_xz->W >> 1)) {
			pEm->Timer0 = 0;
			if ((Flags & 1) != 0) pEm->Timer2 = 1;
			pEm->Atd[0].X = pT_xz->X - R;

		} else {
			pEm->Timer0 = 0x800;
			if ((Flags & 1) == 0) pEm->Timer2 = 1;
			pEm->Atd[0].X = pT_xz->X + pT_xz->W + R;
		}
	}
	pEm->Be_flg |= 8;
	G.Status_flg |= STAT_PL_BUSY;
	return 1;
}

/* DS 0x8004f6f8 (Sca_hit_curve) */
/* STRICT */
ULONG Sca_hit_curve(ENEMY_WORK *pEm, long R, SCA_DATA *pT_xz)
{
	ULONG r;      /* radius of the curved box: D / 2, then radius minus the distance to the arc centre (unsigned: DS halves it with srl) */
	long r2;      /* correction applied to the enemy */
	long z;       /* enemy Z offset from the box centre (Atw_z included) */
	long y;       /* enemy height offset from the arc */
	long Z;       /* box centre Z minus enemy Z, made positive; later the distance to the arc centre */

	(void)R;      /* not used by this routine */
	r = pT_xz->D >> 1;

	/* Lift the enemy toward the arc when it is far from the box centre line. */
	Z = abs((pT_xz->Z + r) - pEm->Atd[0].Z);
	if ((long)(r >> 1) < Z) {
		r2 = (long)((Z * 2 - r) * 0xa0) / (long)r;
		pEm->Pos_y += r2;
	}

	z = (pEm->Atd[0].Z + pEm->Atd[0].Atw_z) - (pT_xz->Z + r);
	y = pEm->Pos_y - (Sca_get_low(pT_xz) - r);
	Z = SquareRoot0(z * z + y * y);

	/* Pull the enemy onto the arc when it is more than 10 units off it. */
	r -= Z;
	if (abs((long)r) > 10) {
		Z++;
		z = z * (long)r / Z;
		y = y * (long)r / Z;
		pEm->Atd[0].Z += z;
		pEm->Pos_y += y;
	}
	return 1;
}

/* DS divide sequences (zero and overflow checks) come from DIV_S in DIVCHK.H. */

/* DS 0x8004f8b8 (Sca_get_slope_high) */
/* STRICT */
long Sca_get_slope_high(long Pos_x, long Pos_z, long R, SCA_DATA *pT_xz)
{
	long Pos_y;

	/* R is the result variable: the parameter value is never used as an input. Each case takes
	   the signed distance of the enemy past the slope's low edge along its axis, scales it by the
	   level height and divides by that axis extent (W or D). */
	switch ((pT_xz->Type & 0x30) >> 4) {
	case 0:
		Pos_y = (Pos_x - (pT_xz->X + pT_xz->W)) * SCA_LEVEL_H;
		DIV_S(R, -Pos_y, pT_xz->W);
		break;
	case 1:
		Pos_y = (pT_xz->X - Pos_x) * SCA_LEVEL_H;
		DIV_S(R, -Pos_y, pT_xz->W);
		break;
	case 2:
		Pos_y = (Pos_z - (pT_xz->Z + pT_xz->D)) * SCA_LEVEL_H;
		DIV_S(R, -Pos_y, pT_xz->D);
		break;
	case 3:
		Pos_y = (pT_xz->Z - Pos_z) * SCA_LEVEL_H;
		DIV_S(R, -Pos_y, pT_xz->D);
		break;
	}
	if (R >= 0x709) {
		R = 0x708;
	}
	if (R < 0) {
		R = 0;
	}
	return R;
}

/* DS 0x8004fa28 (Sca_get_stairs_high) */
/* STRICT */
long Sca_get_stairs_high(VECTOR *pPos, long Low_y, long High_y, SCA_DATA *pT_xz)
{
	long Pos_y;   /* height of the stairs at the enemy position, measured from the box's entry edge */

	/* Each 0x21c units of run rise 0x1c2; the result is clamped to the box's height difference. */
	switch ((pT_xz->Type & 0x30) >> 4) {
	case 0:
		Pos_y = (((pT_xz->X + pT_xz->W) - pPos->vx) / 0x21c) * 0x1c2;
		break;
	case 1:
		Pos_y = ((pPos->vx - pT_xz->X) / 0x21c) * 0x1c2;
		break;
	case 2:
		Pos_y = (((pT_xz->Z + pT_xz->D) - pPos->vz) / 0x21c) * 0x1c2;
		break;
	case 3:
		Pos_y = ((pPos->vz - pT_xz->Z) / 0x21c) * 0x1c2;
		break;
	}
	if (Low_y - High_y < Pos_y) {
		Pos_y = Low_y - High_y;
	}
	if (Pos_y < 0) {
		Pos_y = 0;
	}
	return Pos_y;
}

/* DS 0x8004fb38 (Sca_get_curve_high) */
/* STRICT */
long Sca_get_curve_high(VECTOR *pPos, long Low_y, long High_y, SCA_DATA *pT_xz)
{
	long Half;   /* radius of the curved surface: D / 2 */
	long Dz;     /* box centre Z minus enemy Z */

	(void)High_y;   /* not used by this routine */
	Half = pT_xz->D >> 1;
	Dz = (pT_xz->Z + Half) - pPos->vz;
	return (Low_y - Half) + SquareRoot0(Half * Half - Dz * Dz);
}

/* DS 0x8004fba0 (Sca_get_ground) */
long Sca_get_ground(VECTOR *pPos, long R, ULONG Att, ULONG Flg)
{
	SCA_DATA *pT_xz;
	SCA_DATA *pEnd;
	OBJ_MODEL_WORK *pOm;
	ULONG Area;
	long  Pos_x;   /* pPos->vx read once at entry; the map-entry box test uses this copy */
	long  Pos_z;   /* pPos->vz read once at entry; the map-entry box test uses this copy */
	long  Low_y;   /* -SCA_LEVEL_H for each empty floor bit below the lowest set bit of Tmp_floor */
	long  High_y;  /* base level of the entry, then its surface height */
	long  Tmp_floor;  /* object-model floor, then the floor bit mask shifted in the Low_y loop */

	/* The X/Z position is copied before any call. Om_move_box passes &pOm->Atd[0] as pPos, and
	   Oma_set_ofs in the object-model pass below rewrites Atd[0].X/Z, so *pPos can change while
	   this routine runs. DS keeps X + R and Z + R from these entry reads (s6/s5) for the box
	   test of every map entry; the shape tests and Sca_get_slope_high read *pPos again. */
	Pos_x = pPos->vx;
	Pos_z = pPos->vz;
	pT_xz = (SCA_DATA *)G.pRoom->pSca;
	pEnd = pT_xz + ((SCA_HEAD *)pT_xz)->Num;
	Area = Sca_get_area(Pos_x, Pos_z, ((SCA_HEAD *)pT_xz)->Cx, ((SCA_HEAD *)pT_xz)->Cz);
	Pos_x += R;
	Pos_z += R;
	Ceiling = ((SCA_HEAD *)pT_xz)->Ceiling;
	Ceiling_in_pos = Ceiling;
	Ground_in_flg = 0;
	Gnd_y = 0;
	Ground_in_pos = 0;
	if (pPos->vy > 0) {
		Ground_in_flg = 1;
	}

	/* Object models (only when Flg is 0): a model whose top is under the enemy is ground. */
	if (Flg == 0) {
		for (pOm = G.Ob_model; pOm != G.pObj_work_end; pOm++) {
			if ((pOm->Be_flg & 1) == 0) continue;
			if (pPos == (VECTOR *)&pOm->Pos_x) continue;
			Oma_set_ofs(pOm);
			if (Omd_in_check(pPos, pOm, R, 0) == 0) continue;

			if (pOm->Atd[0].Y - pOm->Atd[0].At_h >= pPos->vy) {
				Tmp_floor = pOm->Atd[0].Y - pOm->Atd[0].At_h;
			} else {
				if (pOm->Atd[0].Y + pOm->Atd[0].At_h < pPos->vy) continue;
				Ground_in_flg |= 1;
				Tmp_floor = pOm->Atd[0].Y - pOm->Atd[0].At_h;
				if (Tmp_floor < Ground_in_pos) Ground_in_pos = Tmp_floor;
				Tmp_floor = pPos->vy - 1;
			}
			if (Tmp_floor < Gnd_y) Gnd_y = (short)Tmp_floor;
		}
	}

	/* Map entries: entry 0 is the header, so the walk starts at entry 1. */
	goto next;
loop2:
	{
		if ((pT_xz->Type & Area) == 0) goto next;
		if ((UINT)(Pos_x - pT_xz->X) >= (UINT)pT_xz->W + (UINT)(R * 2)) goto next;
		if ((UINT)(Pos_z - pT_xz->Z) >= (UINT)pT_xz->D + (UINT)(R * 2)) goto next;
		if ((pT_xz->Id & Att) == 0) goto next;
		if ((pT_xz->Id & 0xf) == 10) goto next;

		Low_y = 0;
		for (Tmp_floor = pT_xz->Floor; (Tmp_floor & 1) == 0; Tmp_floor >>= 1) {
			Low_y -= SCA_LEVEL_H;
		}
		High_y = ((pT_xz->Type >> 6) & 0x1f) * -SCA_LEVEL_H;

		/* Surface height by shape. Shapes 1..8 are tested first; a miss skips the entry. */
		switch (pT_xz->Id & 0xf) {
		case 1:
			if (Sca_ck_naname_a(pPos, R, pT_xz) != 0) goto normal;
			goto next;
		case 2:
			if (Sca_ck_naname_b(pPos, R, pT_xz) != 0) goto normal;
			goto next;
		case 3:
			if (Sca_ck_naname_c(pPos, R, pT_xz) != 0) goto normal;
			goto next;
		case 4:
			if (Sca_ck_naname_d(pPos, R, pT_xz) != 0) goto normal;
			goto next;
		case 5:
			if (Sca_ck_hishi(pPos, R, pT_xz) != 0) goto normal;
			goto next;
		case 6:
			if (Sca_ck_circle(pPos, R, pT_xz) != 0) goto normal;
			goto next;
		case 7:
			if (Sca_ck_koban_x(pPos, R, pT_xz) != 0) goto normal;
			goto next;
		case 8:
			if (Sca_ck_koban_z(pPos, R, pT_xz) != 0) goto normal;
			goto next;
		case 10:
			goto next;
		case 11:
			High_y += Sca_get_slope_high(pPos->vx, pPos->vz, R, pT_xz);
			goto ground;
		case 12:
			High_y += Sca_get_stairs_high(pPos, Low_y, High_y, pT_xz);
			goto ground;
		case 13:
			High_y = Sca_get_curve_high(pPos, Low_y, High_y, pT_xz);
			goto ground;
		case 0:
		default:
		normal:
			High_y -= (pT_xz->Type >> 11) * 100;
			break;
		}
	ground:

		/* Entry top is under the enemy: nothing to land on. */
		if (Low_y >= pPos->vy) {
			if (High_y < pPos->vy) {
				Ground_in_flg |= 1;
				if (High_y < Ground_in_pos) Ground_in_pos = High_y;
			} else {
				if (High_y < Gnd_y) Gnd_y = (short)High_y;
				if (High_y > pPos->vy) goto next;
			}
		}

		/* Ceiling: the enemy is below the entry's base. */
		if (pPos->vy < Low_y) {
			Ground_in_flg |= 2;
			if (Ceiling_in_pos < Low_y) {
				Ceiling_in_pos = Low_y;
			}
		} else if (Ceiling < Low_y) {
			Ceiling = Low_y;
		}
	}
next:
	do {
		if (++pT_xz != pEnd) goto loop2;
	} while (0);  /* a loop for the register allocator: retail keeps pEnd in s7 and Area in fp */
	return Gnd_y;
}

/* DS 0x80050110 (Sca_get_dir) */
/* STRICT */
USHORT Sca_get_dir(VECTOR *pPos, SCA_DATA *pT_xz)
{
	long   Slope;   /* D * (pos.x - X) / W: the box's Z edge line at the enemy's X */
	USHORT Dir;

	DIV_S(Slope, pT_xz->D * (pPos->vx - pT_xz->X), pT_xz->W);
	Dir = 0;
	if (Slope < pPos->vz - pT_xz->Z) {
		Dir = 2;
		if (-Slope < pPos->vz - (pT_xz->Z + pT_xz->D)) {
			Dir = 3;
		}
	} else if (-Slope > pPos->vz - (pT_xz->Z + pT_xz->D)) {
		Dir = 1;
	}
	return Dir;
}

/* DS 0x800501bc (Sca_get_dir_super) */
/* STRICT */
long Sca_get_dir_super(VECTOR *pPos, SCA_DATA *pSca_dat, MATRIX *pSuper, ULONG Flg)
{
	long  Bx;     /* box X */
	long  Bz;     /* box Z */
	long  Bw;     /* box W */
	long  Bd;     /* box D */
	long  Hi;     /* Sca_get_high: top of the box */
	long  Span;   /* Sca_get_low - Sca_get_high: vertical extent of the box */
	ULONG Axis;
	USHORT Dir;

	Bx = pSca_dat->X;
	Hi = Sca_get_high(pSca_dat);
	Bz = pSca_dat->Z;
	Bw = pSca_dat->W;
	Span = Sca_get_low(pSca_dat) - Hi;
	Bd = pSca_dat->D;

	/* DS has no return statement for an axis outside the cases (the Flg != 0 table range test
	 * falls out with v0 = 0, the Get_axis chain with v0 = 2). */
	if (Flg != 0) {
		/* Flg != 0: Get_axis2 selects one of six orientations. The jump table at 0x8001113c is
		 * indexed by Axis (0..5); odd axes negate the quadrant code, even axes return it as is.
		 * Axes 2/3 test the Z/Y plane, axes 4/5 the Y/X plane. */
		Axis = Get_axis2(pSuper);
		switch (Axis) {
		case 0:
			return Sca_get_dir_super_tmp(pPos->vx, pPos->vz, Bx, Bz, Bw, Bd);
		case 1:
			Dir = Sca_get_dir_super_tmp(pPos->vx, pPos->vz, Bx, Bz, Bw, Bd);
			return -(UINT)Dir & 3;
		case 2:
			return Sca_get_dir_super_tmp(pPos->vz, pPos->vy, Bz, Hi, Bd, Span);
		case 3:
			Dir = Sca_get_dir_super_tmp(pPos->vz, pPos->vy, Bz, Hi, Bd, Span);
			return -(UINT)Dir & 3;
		case 4:
			return Sca_get_dir_super_tmp(pPos->vy, pPos->vx, Hi, Bx, Span, Bw);
		case 5:
			Dir = Sca_get_dir_super_tmp(pPos->vy, pPos->vx, Hi, Bx, Span, Bw);
			return -(UINT)Dir & 3;
		}
	}
	else {
		Axis = Get_axis(pSuper);
		switch (Axis) {
		case 0:
			return Sca_get_dir_super_tmp(pPos->vx, pPos->vz, Bx, Bz, Bw, Bd);
		case 1:
			return Sca_get_dir_super_tmp(pPos->vz, pPos->vy, Bz, Hi, Bd, Span);
		case 2:
			return Sca_get_dir_super_tmp(pPos->vy, pPos->vx, Hi, Bx, Span, Bw);
		}
	}
}

/* DS 0x800503bc (Sca_get_dir_super_tmp) */
/* STRICT */
USHORT Sca_get_dir_super_tmp(long X, long Z, long Sx, long Sz, long Sw, long Sd)
{
	long   Slope;   /* Sd * (X - Sx) / Sw */
	USHORT Dir;

	DIV_S(Slope, Sd * (X - Sx), Sw);
	Dir = 0;
	if (Slope < Z - Sz) {
		Dir = 2;
		if (-Slope < Z - (Sz + Sd)) {
			Dir = 3;
		}
	} else if (-Slope > Z - (Sz + Sd)) {
		Dir = 1;
	}
	return Dir;
}

/* Get_axis and Get_axis2 start from constant SVECTORs read from the data words. Get_axis: 0x80011154 =
 * 0x80010000, 0x80011158 = 0 -> vx 0, vy -32767, vz 0. Get_axis2: 0x8001115c = 0x7FFF0000, 0x80011160 = 0 -> vx 0,
 * vy 32767, vz 0. The copy matches the binary's 8-byte load. Each is defined just before its reader, after the SCA
 * functions with jump tables, as DS orders them in .rdata. */
/* DS 0x80011154 (Get_axis_vec): constant SVECTOR read by Get_axis */
static const SVECTOR Get_axis_vec = { 0, -0x7fff, 0, 0 };

/* DS 0x80050454 (Get_axis) */
/* STRICT */
ULONG Get_axis(MATRIX *pM)
{
	SVECTOR Sv;
	long    Ax;
	long    Az;
	ULONG   Axis;

	Sv = Get_axis_vec;
	Rot_vector_super(0, pM, &Sv, &Sv);
	Ax = (Sv.vx < 0) ? -Sv.vx : Sv.vx;
	Axis = (Ax > 0x4000) ? 1 : 0;
	Az = (Sv.vz < 0) ? -Sv.vz : Sv.vz;
	if (Az > 0x4000) {
		Axis = 2;
	}
	return Axis;
}

/* DS 0x8001115c (Get_axis2_vec): constant SVECTOR read by Get_axis2 */
static const SVECTOR Get_axis2_vec = { 0, 0x7fff, 0, 0 };

/* DS 0x800504dc (Get_axis2) */
/* STRICT */
ULONG Get_axis2(MATRIX *pM)
{
	SVECTOR Sv;
	ULONG   Axis;

	Sv = Get_axis2_vec;
	Rot_vector_super(0, pM, &Sv, &Sv);
	Axis = (Sv.vy < -0x4000) ? 1 : 0;
	if (Sv.vx > 0x4000) {
		Axis = 2;
	}
	if (Sv.vx < -0x4000) {
		Axis = 3;
	}
	if (Sv.vz > 0x4000) {
		Axis = 4;
	}
	if (Sv.vz < -0x4000) {
		Axis = 5;
	}
	return Axis;
}

/* DS 0x8005057c (Sca_get_pos) */
/* STRICT */
long Sca_get_pos(long Dir, SCA_DATA *pSca_dat)
{
	/* Edge coordinate of the box for Dir 0..3. DS has no default case: any other Dir leaves the
	 * function with whatever v0 last held from the case compares (no return value is set). */
	switch (Dir) {
	case 0:
		return pSca_dat->X + pSca_dat->W;
	case 1:
		return pSca_dat->Z;
	case 2:
		return pSca_dat->X;
	case 3:
		return pSca_dat->Z + pSca_dat->D;
	}
}

/* DS 0x800505fc (Sca_get_pos_super) */
/* STRICT */
void Sca_get_pos_super(VECTOR *pPos, SCA_DATA *pSca_dat, MATRIX *pSuper, VECTOR *pVec)
{
	/* DS 0x80011164: 8-byte initialiser template in .rdata (a vector {0, -100, 0, 0}), block-copied into this local (lwl/lwr, swl/swr); DS never reads it back */
	SVECTOR Unused_vec = { 0, -100, 0, 0 };
	long  Bx;     /* box X */
	long  Bz;     /* box Z */
	long  Bw;     /* box W */
	long  Bd;     /* box D */
	long  Hi;     /* Sca_get_high */
	long  Span;   /* Sca_get_low - Sca_get_high */

	Bx = pSca_dat->X;
	Hi = Sca_get_high(pSca_dat);
	Bz = pSca_dat->Z;
	Bw = pSca_dat->W;
	Span = Sca_get_low(pSca_dat) - Hi;
	Bd = pSca_dat->D;

	switch (Get_axis(pSuper)) {
	case 0:
		Sca_get_pos_super_tmp(pPos->vx, pPos->vz, Bx, Bz, Bw, Bd, &pVec->vx, &pVec->vz);
		break;
	case 1:
		Sca_get_pos_super_tmp(pPos->vy, pPos->vz, Hi, Bz, Span, Bd, &pVec->vy, &pVec->vz);
		break;
	case 2:
		Sca_get_pos_super_tmp(pPos->vx, pPos->vy, Bx, Hi, Bw, Span, &pVec->vx, &pVec->vy);
		break;
	default:
		break;
	}
}

/* DS 0x8005075c (Sca_get_pos_super_tmp) */
/* STRICT */
USHORT Sca_get_pos_super_tmp(long X, long Z, long Sx, long Sz, long Sw, long Sd, long *pX, long *pZ)
{
	long Slope;
	long Dir;

	/* Same quadrant test as Sca_get_dir_super_tmp, inlined as in the retail function
	 * (no call); writes the box edge that the quadrant selects. The retail function
	 * has no return statement: at its jr ra (0x80050850) v0 holds whatever the
	 * selected case left there, and no caller reads it. */
	DIV_S(Slope, Sd * (X - Sx), Sw);
	Dir = 0;
	if (Slope < Z - Sz) {
		Dir = 2;
		if (-Slope < Z - (Sz + Sd)) {
			Dir = 3;
		}
	} else if (-Slope > Z - (Sz + Sd)) {
		Dir = 1;
	}
	switch (Dir) {
	case 0:
		*pX = Sx + Sw;
		break;
	case 1:
		*pZ = Sz;
		break;
	case 2:
		*pX = Sx;
		break;
	case 3:
		*pZ = Sz + Sd;
		break;
	}
}

/* DS 0x80050858 (Sca_ck_line) */
ULONG Sca_ck_line(VECTOR *pV1, VECTOR *pV2, ULONG Att, ULONG Flg)
{
	/* In_flg is the file-scope static (DS 0x800c3b80) */
	register SCA_DATA *pSca_dat;	SCA_DATA *pSca_dat_end;	register long X, Z, X2, Z2;	register long Ck_work; __complex__ long boundary; /* [INFERRED] consumed far-X/Z boundaries. */



	pSca_dat = (SCA_DATA *)G.pRoom->pSca;
	pSca_dat_end = pSca_dat + ((SCA_HEAD *)pSca_dat)->Num;

loop:
	if( ++pSca_dat == pSca_dat_end ) goto loop_end;



	do { if( !( pSca_dat->Id & Att ) ) goto loop; } while (0); /* [INFERRED] single-evaluation attribute filter. */

	if( Sca_no_ck_tbl[ pSca_dat->Id & 0xf ] ) goto loop;

	In_flg = 3;




	if( (ULONG)( pV1->vx - pSca_dat->X ) < pSca_dat->W && (ULONG)( pV1->vz - pSca_dat->Z ) < pSca_dat->D ){

		In_flg = 2;
		goto zy_ck;
	}
	if( (ULONG)( pV2->vx - pSca_dat->X ) < pSca_dat->W && ( X2 = pV2->vz - pSca_dat->Z, X2 = (ULONG)X2 < pSca_dat->D ) ){ /* [INFERRED reuse] X2 carries the endpoint Z offset and its consumed bounds result before the determinant inputs. */

		In_flg ^= 1;
		goto zy_ck;
	}


	X = pV1->vx - pSca_dat->X;
	Z = pV1->vz - pSca_dat->Z;
	X2 = pV2->vx - pSca_dat->X;
	Z2 = pV2->vz - pSca_dat->Z;

	Ck_work = ( pSca_dat->W * Z - pSca_dat->D * X ) ^ ( pSca_dat->W * Z2 - pSca_dat->D * X2 );



	X = pSca_dat->X - pV1->vx;
	Z = pSca_dat->Z - pV1->vz;
	__imag__ boundary = pSca_dat->X + pSca_dat->W; X2 = __imag__ boundary - pV1->vx;
	__real__ boundary = pSca_dat->Z + pSca_dat->D; Z2 = __real__ boundary - pV1->vz;

	Ck_work &= ( ( pV1->vx - pV2->vx ) * Z - ( pV1->vz - pV2->vz ) * X ) ^ ( ( pV1->vx - pV2->vx ) * Z2 - ( pV1->vz - pV2->vz ) * X2 );


	if( Ck_work < 0 ) goto zy_ck;


	X = pV1->vx - pSca_dat->X;
	Z = pV1->vz; Z = (ULONG)Z - (ULONG)__real__ boundary; Z = -(ULONG)Z;
	X2 = pV2->vx - pSca_dat->X;


	Ck_work = ( pSca_dat->W * Z - pSca_dat->D * X ) ^ ( pSca_dat->W * (__real__ boundary - pV2->vz) - pSca_dat->D * X2 );



	X = pSca_dat->X - pV1->vx;
	Z = pV1->vz; Z = (ULONG)Z - (ULONG)__real__ boundary; Z = -(ULONG)Z;
	X2 = __imag__ boundary - pV1->vx;
	Z2 = pSca_dat->Z - pV1->vz;

	Ck_work &= ( ( pV1->vx - pV2->vx ) * Z - ( pV1->vz - pV2->vz ) * X ) ^ ( ( pV1->vx - pV2->vx ) * Z2 - ( pV1->vz - pV2->vz ) * X2 );


	if( Ck_work >= 0 ) goto loop;

zy_ck:
	if( !Flg ) goto hit;

	{
	register long Low_y, High_y, Tmp_floor;


	for( Low_y = 0, Tmp_floor = pSca_dat->Floor; !( Tmp_floor & 1 ); Low_y -= SCA_LEVEL_H )
		Tmp_floor >>= 1;



	High_y = -( ( ( pSca_dat->Type >> 6 ) & 0x1f ) * SCA_LEVEL_H ) + ( pSca_dat->Type >> 11 ) * -100;







	if( (ULONG)( pV1->vy - High_y ) < Low_y - High_y && (ULONG)( pV1->vz - pSca_dat->Z ) < pSca_dat->D ){

		In_flg ^= 2;
		goto xy_ck;
	}
	if( (ULONG)( pV2->vy - High_y ) < Low_y - High_y && (ULONG)( pV2->vz - pSca_dat->Z ) < pSca_dat->D ){

		In_flg ^= 2;
		goto xy_ck;
	}

	X = pV1->vz - pSca_dat->Z;
	Z = pV1->vy - High_y;
	X2 = pV2->vz - pSca_dat->Z;
	Z2 = pV2->vy - High_y;

	Ck_work = ( pSca_dat->D * Z - ( Low_y - High_y ) * X ) ^ ( pSca_dat->D * Z2 - ( Low_y - High_y ) * X2 );



	X = pSca_dat->Z - pV1->vz;
	Z = High_y - pV1->vy;
	X2 = pSca_dat->Z + pSca_dat->D - pV1->vz;
	Z2 = Low_y; Z2 -= pV1->vy;

	Ck_work &= ( ( pV1->vz - pV2->vz ) * Z - ( pV1->vy - pV2->vy ) * X ) ^ ( ( pV1->vz - pV2->vz ) * Z2 - ( pV1->vy - pV2->vy ) * X2 );


	if( Ck_work < 0 ) goto xy_ck;


	X = pV1->vz - pSca_dat->Z;
	Z = Low_y; Z -= pV1->vy;
	X2 = pV2->vz - pSca_dat->Z;


	Ck_work = ( pSca_dat->D * Z - ( Low_y - High_y ) * X ) ^ ( pSca_dat->D * (Low_y - pV2->vy) - ( Low_y - High_y ) * X2 );



	X = pSca_dat->Z - pV1->vz;
	Z = Low_y; Z -= pV1->vy;
	X2 = pSca_dat->Z + pSca_dat->D - pV1->vz;
	Z2 = High_y - pV1->vy;

	Ck_work &= ( ( pV1->vz - pV2->vz ) * Z - ( pV1->vy - pV2->vy ) * X ) ^ ( ( pV1->vz - pV2->vz ) * Z2 - ( pV1->vy - pV2->vy ) * X2 );


	if( Ck_work >= 0 ) goto loop;







xy_ck:
	if( (ULONG)( pV1->vy - High_y ) < Low_y - High_y && (ULONG)( pV1->vx - pSca_dat->X ) < pSca_dat->W ){

		if( !In_flg ) goto loop;
		goto hit;
	}
	if( (ULONG)( pV2->vy - High_y ) < Low_y - High_y && (ULONG)( pV2->vx - pSca_dat->X ) < pSca_dat->W ){

		if( !In_flg ) goto loop;
		goto hit;
	}

	X = pV1->vx - pSca_dat->X;
	Z = pV1->vy - High_y;
	X2 = pV2->vx - pSca_dat->X;
	Z2 = pV2->vy - High_y;

	Ck_work = ( pSca_dat->W * Z - ( Low_y - High_y ) * X ) ^ ( pSca_dat->W * Z2 - ( Low_y - High_y ) * X2 );



	X = pSca_dat->X - pV1->vx;
	Z = High_y - pV1->vy;
	X2 = pSca_dat->X + pSca_dat->W - pV1->vx;
	Z2 = Low_y; Z2 -= pV1->vy;

	Ck_work &= ( ( pV1->vx - pV2->vx ) * Z - ( pV1->vy - pV2->vy ) * X ) ^ ( ( pV1->vx - pV2->vx ) * Z2 - ( pV1->vy - pV2->vy ) * X2 );


	if( Ck_work < 0 ) goto hit;


	X = pV1->vx - pSca_dat->X;
	Z = Low_y; Z -= pV1->vy;
	X2 = pV2->vx - pSca_dat->X;


	Ck_work = ( pSca_dat->W * Z - ( Low_y - High_y ) * X ) ^ ( pSca_dat->W * (Low_y - pV2->vy) - ( Low_y - High_y ) * X2 );



	X = pSca_dat->X - pV1->vx;
	Z = Low_y; Z -= pV1->vy;
	X2 = pSca_dat->X + pSca_dat->W - pV1->vx;
	Z2 = High_y - pV1->vy;

	Ck_work &= ( ( pV1->vx - pV2->vx ) * Z - ( pV1->vy - pV2->vy ) * X ) ^ ( ( pV1->vx - pV2->vx ) * Z2 - ( pV1->vy - pV2->vy ) * X2 );


	if( Ck_work >= 0 ) goto loop;
	}


hit:
	return 1;
loop_end:
	return 0;

}

/* DS 0x80050f80 (Sca_get_high) */
/* STRICT */
long Sca_get_high(SCA_DATA *pSca_dat)
{
	/* Type: bits 6..10 = floor level count, bits 11..15 = extra steps (x100). */
	USHORT Type;
	long   Level; /* height of the floor levels: level count * SCA_LEVEL_H */

	/* DS multiplies the level count out first (v1), then the step count (v0), and ends with
	 * v0 = -v0 - v1; holding the level height in its own local gives that order. */
	Type = pSca_dat->Type;
	Level = ((Type >> 6) & 0x1f) * SCA_LEVEL_H;
	return (Type >> 11) * -100 - Level;
}

/* DS 0x80050fc8 (Sca_get_low) */
/* STRICT */
long Sca_get_low(SCA_DATA *pSca_dat)
{
	/* Each zero bit below the lowest set bit of Floor is one level down. */
	long  Floor;
	long  Low;

	Low = 0;
	for (Floor = pSca_dat->Floor; (Floor & 1) == 0; Floor >>= 1) {
		Low -= SCA_LEVEL_H;
	}
	return Low;
}

/* DS 0x80050ff4 (Sca_search) */
void Sca_search(ULONG Area, long Att, ULONG Floor)
{
	register SCA_DATA **pOut;	/* write position in G.pSca_hit_data; the global pSca_data is not changed */
	register SCA_DATA *pT_xz, *pEnd;
	register SCA_HEAD *pHead;
	register ULONG Count;
	register GLOBAL *pG;

	Count = 0;
	pG = &G;
	pOut = pG->pSca_hit_data;
	*pOut = 0;
	pHead = (SCA_HEAD *)pG->pRoom->pSca;
	pT_xz = (SCA_DATA *)pHead;
	pEnd = pT_xz + pHead->Num;

	/* Entry 0 is the header, so the scan starts at entry 1 (the increment at loop_end runs first).
	   The list is capped at 32 hits. DS keeps the pointer increment at the bottom of a goto loop;
	   a for loop is strength-reduced by the compiler into a second pointer. */
next_entry:
	goto loop_end;
loop2:
	if ((pT_xz->Type & Area) == 0) goto next_entry;
	if ((pT_xz->Id & Att) == 0) goto next_entry;
	if ((pT_xz->Floor & Floor) == 0) goto next_entry;

	*pOut++ = pT_xz;
	*pOut = 0;
	Count++;
	if (Count == 32) return;
loop_end:
	if (++pT_xz != pEnd) goto loop2;
}

/* DS 0x800c3b84 (Tmp_Sca): completes the unsized declaration at the top of the file. */
static SCA_DATA Tmp_Sca[1];

/* DS 0x800d7694 (pStairs) */
SCA_DATA* pStairs;
