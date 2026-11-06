/*
 * OMA.C - Enemy vs object-model collision and push/pull checks
 * Resident Evil 2 (SLUS-00748) decompilation
 * Source: D:\Bio2\prog\OMA.C
 */
#include "TYPES.H"
#include <ASM.H>
#include <LIBGS.H>
#include <LIBGTE.H>
#include <LIBSPU.H>
#include <STRINGS.H>
#include "MAIN.H"
#include "OBA.H"
#include "OMA.H"
#include "EM_SUB.H"
#include "SCA.H"
#include "SPL_AUTO.H"
#include "SUB.H"
#include "flag.h"
#include "SPL_TBL.H"

/* Oma_ck_oba - 0x80036ef8
   Enemy/player AT box vs. object model box.
   Flg 0: push the enemy out of the object.
   Flg 1: push the object out of the enemy.
   Flg 2: hit test only.
   Returns 1 on contact.
*/
/* DS 0x80036ef8 (Oma_ck_oba) */
/* STRICT */
ULONG Oma_ck_oba(ENEMY_WORK *pEm, OBJ_MODEL_WORK *pOm, ULONG Flg)
{
	static ULONG Y_flg_old;     /* DS 0x800c3b38 */

	LONG    Dx, Dy, Dz;
	LONG    Wx, Wy, Wz;
	LONG    Y_flg;
	LONG    Dold;
	LONG    Dd;         /* enemy box coordinate minus its previous-frame value on the axis */
	LONG    Push;

	if (pEm->Be_flg & 0x40)
		return 0;
	if (pOm->Be_flg & 2)
		return 0;

	Dx = pOm->Atd[0].X - pEm->Atd[0].X;
	Dz = pOm->Atd[0].Z - pEm->Atd[0].Z;
	/* DS adds both box sizes to the At_w value in place (Wz is reused as the scratch) */
	Wz = pEm->Atd[0].At_w;
	Wx = Wz + pOm->Atd[0].W;
	Wz += pOm->Atd[0].D;
	if ((ULONG)(Dx + Wx) > (ULONG)(Wx << 1))
		return 0;
	/* DS forms Dz + Wz before Wz * 2 here */
	if ((ULONG)(Dz + Wz) > (ULONG)(Wz << 1))
		return 0;

	Dy    = pOm->Atd[0].Y - pEm->Atd[0].Y;
	Wy    = pEm->Atd[0].At_h + pOm->Atd[0].At_h;
	Y_flg = (ULONG)(Dy + Wy) < (ULONG)(Wy << 1);
	if (!Y_flg)
		return 0;

	if (Flg == 2)
		return 1;

	pEm->At_obj_no = pOm - G.Ob_model;
	pOm->At_em_no  = pEm->Work_no;

	Dold      = pOm->Old_y2 - pEm->Old_y2;
	Y_flg_old = (ULONG)(Dold + Wy) < (ULONG)(Wy << 1);

	/* the objects overlap vertically now but did not last frame: resolve on the Y axis */
	if ((Y_flg_old ^ Y_flg) & Y_flg)
	{
		if (Flg)
		{
			pOm->Pos_y = pEm->Atd[0].Y - pOm->Atd[0].Ofs_y + (Dy < 0 ? -Wy : Wy);
			pOm->Atd[0].Y = pOm->Pos_y + pOm->Atd[0].Ofs_y;
		}
		else
		{
			pEm->Pos_y = pOm->Atd[0].Y - pEm->Atd[0].Ofs_y + (Dy < 0 ? Wy + 1 : -Wy);
			pEm->Atd[0].Y = pEm->Pos_y + pEm->Atd[0].Ofs_y;
		}
	}
	else
	{
		/* choose the horizontal axis to resolve on */
		if ((ULONG)(pOm->Atd[0].X - pEm->Old_x2 + Wx) > (ULONG)(Wx << 1))
		{
			/* was outside on X last frame */
			Wx++;
			Dd = pEm->Atd[0].X - pEm->Old_x2;
			if (Flg)
			{
				Push = pEm->Atd[0].X + (Dd < 0 ? -Wx : Wx) - pOm->Atd[0].X;
				pOm->Atd[0].X += Push;
				pOm->Pos_x += Push;
			}
			else
			{
				Push = pOm->Atd[0].X + (Dd < 0 ? Wx : -Wx) - pEm->Atd[0].X;
				pEm->Atd[0].X += Push;
				pEm->Pos_x += Push;
			}
			return 1;
		}
		else if ((ULONG)(pOm->Atd[0].Z - pEm->Old_z2 + Wz) > (ULONG)(Wz << 1))
		{
			Wz++;
			Dd = pEm->Atd[0].Z - pEm->Old_z2;
			if (Flg)
			{
				Push = pEm->Atd[0].Z + (Dd < 0 ? -Wz : Wz) - pOm->Atd[0].Z;
				pOm->Atd[0].Z += Push;
				pOm->Pos_z += Push;
			}
			else
			{
				Push = pOm->Atd[0].Z + (Dd < 0 ? Wz : -Wz) - pEm->Atd[0].Z;
				pEm->Atd[0].Z += Push;
				pEm->Pos_z += Push;
			}
		}
		else
		{
			if (abs(Dx * Wz) > abs(Dz * Wx))
			{
				Wx++;
				if (Flg)
				{
					Push = pEm->Atd[0].X + (Dx < 0 ? -Wx : Wx) - pOm->Atd[0].X;
					pOm->Atd[0].X += Push;
					pOm->Pos_x += Push;
				}
				else
				{
					Push = pOm->Atd[0].X + (Dx < 0 ? Wx : -Wx) - pEm->Atd[0].X;
					pEm->Atd[0].X += Push;
					pEm->Pos_x += Push;
				}
			}
			else
			{
				Wz++;
				if (Flg)
				{
					Push = pEm->Atd[0].Z + (Dz < 0 ? -Wz : Wz) - pOm->Atd[0].Z;
					pOm->Atd[0].Z += Push;
					pOm->Pos_z += Push;
				}
				else
				{
					Push = pOm->Atd[0].Z + (Dz < 0 ? Wz : -Wz) - pEm->Atd[0].Z;
					pEm->Atd[0].Z += Push;
					pEm->Pos_z += Push;
				}
			}
		}
	}
	return 1;
}

/* Oma_ck_om - 0x80037258
   Object vs. object: push pOm2 out of pOm. Returns 1 on contact.
*/
/* DS 0x80037258 (Oma_ck_om) */
ULONG Oma_ck_om(OBJ_MODEL_WORK *pOm, OBJ_MODEL_WORK *pOm2)
{
	LONG a, b, c, d, e, f, e2;
	ULONG Flg, Flg_old;
	LONG Bak;

	if (((pOm->Be_flg | pOm2->Be_flg) & 0x40) != 0)
		return 0;
	if ((pOm->Be_flg & pOm2->Be_flg & 0x200000) != 0)
		return 0;

	a = pOm2->Atd[0].X - pOm->Atd[0].X;
	b = pOm2->Atd[0].Z - pOm->Atd[0].Z;
	c = pOm->Atd[0].W + pOm2->Atd[0].W;
	d = pOm->Atd[0].D + pOm2->Atd[0].D;
	/* DS forms a + c before c * 2 (and b + d before d * 2) */
	if ((ULONG)(a + c) > (ULONG)(c * 2))
		return 0;
	if ((ULONG)(b + d) > (ULONG)(d * 2))
		return 0;

	e = pOm2->Atd[0].Y - pOm->Atd[0].Y;
	f = pOm->Atd[0].At_h + pOm2->Atd[0].At_h;
	Flg = (ULONG)(e + f) <= (ULONG)(f * 2);
	if (!Flg)
		return 0;

	e2 = (pOm2->Old_y + pOm2->Atd[0].Ofs_y) - (pOm->Old_y + pOm->Atd[0].Ofs_y);

	Flg_old = (ULONG)(e2 + f) <= (ULONG)(f * 2);
	Flg_old = (Flg_old ^ Flg) & Flg;
	if (Flg_old != 0) {
		/* landed on / hit from below */
		pOm2->Pos_y = pOm->Pos_y + pOm->Atd[0].Ofs_y - pOm2->Atd[0].Ofs_y + (e < 0 ? -1 - f : 1 + f);
	} else {
		/* already overlapping vertically: push horizontally on the shallower axis */
		if (abs(a * d) > abs(b * c)) {
			Bak = pOm2->Pos_x;
			pOm2->Pos_x = pOm->Pos_x + (a < 0 ? -1 - c : 1 + c);
			pOm2->Atd[0].X += pOm2->Pos_x - Bak;
		} else {
			Bak = pOm2->Pos_z;
			pOm2->Pos_z = pOm->Pos_z + (b < 0 ? -1 - d : 1 + d);
			pOm2->Atd[0].Z += pOm2->Pos_z - Bak;
		}
	}

	return 1;	Oma_ck_om( pOm2, pOm );
}

/* Oma_ck_front - 0x80037450
   Is the object directly in front of pEm (used for pushing)?
*/
/* DS 0x80037450 (Oma_ck_front) */
/* STRICT */
ULONG Oma_ck_front(ENEMY_WORK *pEm, OBJ_MODEL_WORK *pOm)
{
	SVECTOR Svec;
	LONG    X, Z;
	LONG    Ax, Az;
	LONG    W, D;

	Svec.vx = (SHORT)((pEm->Atd[0].At_w * 0x78) / 100) + 0x80;
	Svec.vz = 0;
	Rot_vector(pEm->Cdir_y, &Svec, &Svec);
	Svec.vx += pEm->Pos_x;
	Svec.vz += pEm->Pos_z;

	W = pOm->Atd[0].W - 0x80;
	D = pOm->Atd[0].D - 0x80;
	X = pOm->Pos_x - pEm->Pos_x;
	Z = pOm->Pos_z - pEm->Pos_z;
	if (((ULONG)(X + W) > (ULONG)(W * 2)) && ((ULONG)(Z + D) > (ULONG)(D * 2)))
		return 0;

	/* abs() is the DS bgez / move / subu sequence */
	Ax = abs(X);
	Az = abs(Z);
	if (Az < Ax)
	{
		X  = Svec.vx - pOm->Atd[0].X;
		Z  = pEm->Pos_z - pOm->Atd[0].Z;
		D += pEm->Atd[0].W;
	}
	else
	{
		X  = pEm->Pos_x - pOm->Atd[0].X;
		Z  = Svec.vz - pOm->Atd[0].Z;
		W += pEm->Atd[0].W;
	}
	if ((ULONG)(X + W) <= (ULONG)(W << 1))
		return (ULONG)(Z + D) <= (ULONG)(D << 1);
	return 0;
}

/* DS 0x800a2594 (Up_add_tbl) */
SHORT Up_add_tbl[20] = {
	884, 1251, 581, 971, 800, 800, 800, 800,	/* +0x0 */
	800, 800, 800, 800, 800, 800, 800, 800,	/* +0x10 */
	800, 800, 800, 600,	/* +0x20 */
};

/* DS 0x800a25bc - short[20]. Retail indexes Down_add_tbl[Id+8] for Id >= 0x10 (index 24 and up), which reads past this table into Box_sub_tbl at 0x800a25e4. */
SHORT Down_add_tbl[20] = {
	884, 653, 854, 581, 1000, 1000, 1000, 1000,	/* +0x0 */
	1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000,	/* +0x10 */
	1000, 1000, 1000, 600,	/* +0x20 */
};

/* DS 0x800a25e4 (Box_sub_tbl) */
SHORT Box_sub_tbl[20] = {
	-128, -128, -128, -128, -128, -128, -128, -128,
	-128, -128, -128, -128, -128, -128, -128, -128,
	-128, -128, -128, -180
};

/* DS 0x800a260c */
USHORT Up_add_Spl_tbl[32] = {
	0x0320, 0x0320, 0x0320, 0x0320, 0x0320, 0x0258, 0x0320, 0x0320,
	0x0320, 0x0320, 0x0320, 0x0320, 0x0320, 0x0320, 0x0320, 0x0258,
	0x0320, 0x0320, 0x0320, 0x0320, 0x0320, 0x0320, 0x0320, 0x0320,
	0x0320, 0x0320, 0x0320, 0x0320, 0x0320, 0x0320, 0x0320, 0x0258,
};

/* Oma_pl_updown_ck - 0x800375c8
   Player climb-up / jump-down check in front of the player.
   Id indexes Up_add_tbl / Down_add_tbl.
*/
/* DS 0x800375c8 (Oma_pl_updown_ck) */
ULONG Oma_pl_updown_ck(ULONG Id)
{
	SVECTOR         Sv;
	VECTOR          Add_pos;
	register SHORT  Cdir_y;
	register OBJ_MODEL_WORK *pOm;
	register OBJ_MODEL_WORK *pOn_om;
	register ENEMY_WORK     *pPl;
	SHORT           Hit;
	SHORT           Hit_dn;
	SHORT           Bak_y;

	pPl = &G.Player;
	Cdir_y = (pPl->Cdir_y + 0x200) & 0xfc00;

	/* climb up */
	if (pPl->nFloor < 0x1f)
	{
		Sv.vx = Up_add_tbl[Id];
		Sv.vz = 0;
		Rot_vector(Cdir_y, &Sv, &Sv);
		Add_pos.vx = Sv.vx + pPl->Pos_x;
		Add_pos.vy = pPl->Pos_y - 0x708;
		Add_pos.vz = Sv.vz + pPl->Pos_z;
		Hit    = Sca_ck_hit(&Add_pos, 0, 1 << pPl->nFloor, 0x8000);
		pOn_om = Oma_on_check(pPl);
		Hit &= 2;	/* keep only bit 1 of the Sca_ck_hit result */
		/* climb when there is a hit or an object under the player, Sca_get_ground returns a value at or below Add_pos.vy,
		   Ground_in_flg bit 0 is clear and Oma_obj_ck_all finds no object in the way */
		if (((Hit != 0) || (pOn_om != NULL)) && ((SHORT)Sca_get_ground(&Add_pos, pPl->Atd[0].At_w, 0x8000, 0) <= Add_pos.vy) && ((Ground_in_flg & 1) == 0) && (Oma_obj_ck_all(&Add_pos, pPl) == 0))
		{
			/* DS tests pOn_om and stores through the absolute address of Player.pOn_om */
			if (pOn_om != NULL)
				G.Player.pOn_om = pOn_om;
			else
				G.Player.pOn_om = NULL;
			pPl->Routine_1 = 8;
			pPl->Routine_3 = 0;
			pPl->Routine_2 = 0;
			return 1;
		}
	}

	/* jump down */
	Sv.vx = Down_add_tbl[Id];
	Sv.vz = 0;
	Rot_vector(Cdir_y, &Sv, &Sv);
	Add_pos.vx = Sv.vx + pPl->Pos_x;
	Add_pos.vz = Sv.vz + pPl->Pos_z;
	Add_pos.vy = pPl->Pos_y;
	Add_pos.vy = Sca_get_ground(&Add_pos, pPl->Atd[0].At_w, (ULONG)pPl->Sc_id << 8, 0);
	if (Ground_in_pos < Add_pos.vy)
		Add_pos.vy = Ground_in_pos;
	Hit_dn = Sca_ck_hit(&Add_pos, 0, 1 << pPl->nFloor, (ULONG)pPl->Sc_id << 8);

	if (Add_pos.vy > pPl->Pos_y)
	{
		Hit_dn &= 4;	/* keep only bit 2 of the downward Sca_ck_hit result */
		if (Hit_dn != 0 || pPl->pOn_om != NULL)
		{
			for (pOm = G.Ob_model; pOm < G.pObj_work_end; pOm++)
			{
				/* Be_flg bit 0 must be set and bit 1 clear for the object to block the drop;
				   the object the player stands on is skipped */
				if ((pOm->Be_flg & 1) != 0)
				{
					if ((pOm->Be_flg & 2) == 0)
					{
						if (pOm != pPl->pOn_om)
						{
							if (Omd_in_check(&Add_pos, pOm, pPl->Atd[0].At_w, 1) != 0)
								return 0;
							Bak_y      = Add_pos.vy;
							Add_pos.vy = pPl->Pos_y;
							if (Omd_in_check(&Add_pos, pOm, pPl->Atd[0].At_w, 1) != 0)
								return 0;
							Add_pos.vy = Bak_y;
						}
					}
				}
			}
			if (Oma_obj_ck_all(&Add_pos, pPl) == 0)
			{
				if (pPl->pOn_om != NULL)
					pPl->pOn_om = NULL;
				pPl->Routine_1 = 8;
				pPl->Routine_2 = 2;
				pPl->Routine_3 = 0;
				return 1;
			}
		}
	}
	return 0;
}

/* DS 0x800a264c - short[32]; index Id+0x10 */
SHORT Down_add_Spl_tbl[32] = {
	1000, 1000, 1000, 1000, 1000, 600, 1000, 1000,	/* +0x0 */
	1000, 1000, 1000, 1000, 1000, 0, 0, 600,	/* +0x10 */
	1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000,	/* +0x20 */
	1000, 1000, 1000, 1000, 1000, 1000, 1000, 600,	/* +0x30 */
};

/* Oma_Spl_updown_ck - 0x80037940
   Sub-player / enemy climb-up and jump-down check.
*/
/* DS 0x80037940 (Oma_Spl_updown_ck) */
/* STRICT */
ULONG Oma_Spl_updown_ck(ENEMY_WORK *pEm)
{
	SVECTOR         Sv;
	VECTOR          Add_pos;
	SHORT           Cdir_y;
	OBJ_MODEL_WORK  *pOm;
	ULONG           Hit;
	LONG            Bak_y;

	Cdir_y = (pEm->Cdir_y + 0x200) & 0xfc00;

	/* climb up (NOTE: ids >= 0x10 index Up_add_tbl[Id - 4] in the binary) */
	if (pEm->Id < 0x10)
		Sv.vx = Up_add_Spl_tbl[pEm->Id + 0x10];
	else
		Sv.vx = Up_add_tbl[pEm->Id - 4];
	Sv.vz = 0;
	Rot_vector(Cdir_y, &Sv, &Sv);
	Add_pos.vx = Sv.vx + pEm->Pos_x;
	Add_pos.vy = pEm->Pos_y - 0x708;
	Add_pos.vz = Sv.vz + pEm->Pos_z;

	if ((pEm->Id == 0x0f) || (pEm->Id == 0x45) || (pEm->Id == 0x4f))
		Hit = Sca_ck_hit(&Add_pos, 0, 1 << pEm->nFloor, 0x800);
	else
		Hit = Sca_ck_hit(&Add_pos, 0, 1 << pEm->nFloor, 0x1000);

	if (((Hit & 2) != 0) && (pEm->nFloor < 0x1f) && (Add_pos.vy >= (SHORT)Sca_get_ground(&Add_pos, pEm->Atd[0].At_w, (ULONG)pEm->Sc_id << 8, 0)) && ((Ground_in_flg & 1) == 0) && (Oma_obj_ck_all(&Add_pos, pEm) == 0))
	{
		if (((G.Status_flg & STAT_SUB_PLAYER) != 0) && (pEm == G.pEnemy[1]))
			pEm->Routine_1 = 8;
		else if (pEm->Routine_1 == 4)
			pEm->Routine_1 = 0x16;
		else
			pEm->Routine_1 = 0x18;
		pEm->Routine_2 = 0;
		pEm->Routine_3 = 0;
	}
	else
	{
		/* jump down (NOTE: ids >= 0x10 index Down_add_tbl[Id + 8] in the binary) */
		if (pEm->Id < 0x10)
			Sv.vx = Down_add_Spl_tbl[pEm->Id + 0x10];
		else
			Sv.vx = Down_add_tbl[pEm->Id + 8];
		Sv.vz = 0;
		Rot_vector(Cdir_y, &Sv, &Sv);
		Add_pos.vx = Sv.vx + pEm->Pos_x;
		Add_pos.vz = Sv.vz + pEm->Pos_z;
		Add_pos.vy = pEm->Pos_y;
		Add_pos.vy = Sca_get_ground(&Add_pos, pEm->Atd[0].At_w, (ULONG)pEm->Sc_id << 8, 0);

		if ((pEm->Id == 0x0f) || (pEm->Id == 0x45) || (pEm->Id == 0x4f))
			Hit = Sca_ck_hit(&Add_pos, 0, 1 << pEm->nFloor, 0x800);
		else
			Hit = Sca_ck_hit(&Add_pos, 0, 1 << pEm->nFloor, 0x1000);

		if (Add_pos.vy <= pEm->Pos_y)
			return 0;
		if ((Hit & 4) == 0)
			return 0;

		for (pOm = G.Ob_model; pOm < G.pObj_work_end; pOm++)
		{
			if ((pOm->Be_flg & 1) != 0)
			{
				if ((pOm->Be_flg & 2) == 0)
				{
					if (pOm != pEm->pOn_om)
					{
						if (Omd_in_check(&Add_pos, pOm, pEm->Atd[0].At_w, 1) != 0)
							return 0;
						Bak_y      = Add_pos.vy;
						Add_pos.vy = pEm->Pos_y;
						if (Omd_in_check(&Add_pos, pOm, pEm->Atd[0].At_w, 1) != 0)
							return 0;
						Add_pos.vy = (SHORT)Bak_y;
					}
				}
			}
		}
		if (Oma_obj_ck_all(&Add_pos, pEm) != 0)
			goto Fail;

		if (((G.Status_flg & STAT_SUB_PLAYER) != 0) && (pEm == G.pEnemy[1]))
			pEm->Routine_1 = 8;
		else if (pEm->Routine_1 == 4)
			pEm->Routine_1 = 0x17;
		else
			pEm->Routine_1 = 0x19;
		pEm->Routine_2 = 2;
		pEm->Routine_3 = 0;
	}
	*(SHORT *)pEm->Free = pEm->Cdir_y;
	return 1;

	/* every failed check leaves through this single return, which DS places after the epilogue jump */
Fail:
	return 0;
}

/* Oma_front_ck - 0x80037d48
   Is the object directly in front of pEm (used for climbing)?
*/
/* DS 0x80037d48 (Oma_front_ck) */
/* STRICT */
ULONG Oma_front_ck(ENEMY_WORK *pEm, OBJ_MODEL_WORK *pOm)
{
	SVECTOR Svec;
	LONG    X, Z;
	LONG    Ax, Az;
	LONG    W, D;

	Svec.vx = (SHORT)((pEm->Atd[0].At_w * 0x87) / 100) + 0x80;
	Svec.vz = 0;
	Rot_vector(pEm->Cdir_y, &Svec, &Svec);
	Svec.vx += pEm->Pos_x;
	Svec.vz += pEm->Pos_z;

	X = pOm->Pos_x - pEm->Pos_x;
	Z = pOm->Pos_z - pEm->Pos_z;
	W = pOm->Atd[0].W - 0x80;
	D = pOm->Atd[0].D - 0x80;
	if (((ULONG)(X + W) > (ULONG)(W * 2)) && ((ULONG)(Z + D) > (ULONG)(D * 2)))
		return 0;

	/* abs() is the DS bgez / move / subu sequence */
	Ax = abs(X);
	Az = abs(Z);
	if (Az < Ax)
	{
		X = Svec.vx - pOm->Atd[0].X;
		Z = pEm->Pos_z - pOm->Atd[0].Z;
	}
	else
	{
		X = pEm->Pos_x - pOm->Atd[0].X;
		Z = Svec.vz - pOm->Atd[0].Z;
	}
	if ((ULONG)(X + W) <= (ULONG)(W * 2))
		return (ULONG)(Z + D) <= (ULONG)(D * 2);
	return 0;
}

/* Oma_on_check - 0x80037eac
   First climbable object on pEm's floor directly in front of it.
*/
/* DS 0x80037eac (Oma_on_check) */
/* STRICT */
OBJ_MODEL_WORK *Oma_on_check(ENEMY_WORK *pEm)
{
	OBJ_MODEL_WORK  *pOm;

/* Be_flg 0x101 means the object is live (bit 0) and climbable (bit 8). The match also needs the same
 * floor, pEm not already standing on it, and the enemy in front of it. */
	for (pOm = G.Ob_model; pOm < G.pObj_work_end; pOm++)
	{
		if (((pOm->Be_flg & 0x101) == 0x101) && (pEm->nFloor == pOm->nFloor) && (pEm->pOn_om != pOm) && (Oma_front_ck(pEm, pOm) != 0))
			return pOm;
	}
	return NULL;
}

/* Oma_pull - 0x80037f60
   Keep pEm (standing on pOm) on top of the object; when walking off an edge
   that continues onto an adjacent object at the same height, stay on.
*/
/* DS 0x80037f60 (Oma_pull) */
void Oma_pull(ENEMY_WORK *pEm, OBJ_MODEL_WORK *pOm)
{
	/* retail reserves 16 more bytes of locals (Oma_pull frame 104, the rest is caller-save slots); never read */
	register long X, Z, W, D, X2, Z2, Now_at, Old_at;
	register AT_DATA *pOat, *pOat2, *pEat;
	register OBJ_MODEL_WORK *pOm2;
	register long Bak;
	__complex__ unsigned long bounds_address;
	SVECTOR Dead_vec = { 200, 0, 0, 0 };	/* DS builds this from rodata and adds Atd.At_w to vx; never read */
	VECTOR Jump_pos;

	Dead_vec.vx += pEm->Atd[0].At_w;
	if( pEm->Be_flg & 0x40 ) return;
	if( pOm->Be_flg & 2 ) return;

	pEat = pEm->Atd;
	pEm->pOn_om = Oma_get_on_om( pEm, pEat );
	if( pEm->pOn_om != pOm ) return;

	pOat = pOm->Atd;
	X2 = pOat->X - pEm->Atd[0].X;
	Z2 = pOat->Z - pEm->Atd[0].Z;
	D = -( pEm->Atd[0].W >> 1 );
	W = D + pOat->W;
	D += pOat->D;

	/* bit0: off the top on X, bit1: off the top on Z (now / last frame) */
	Now_at = (unsigned long)( X2 + W ) > (unsigned long)( W << 1 );
	if( (unsigned long)( Z2 + D ) > (unsigned long)( D << 1 ) ) Now_at |= 2;

	X = pEm->Old_x2 + pEm->Atd[0].Ofs_x; X = pOat->X - X;
	Z = pEm->Atd[0].Ofs_z; Z = pOat->Z - (pEm->Old_z2 + Z);
	Old_at = (unsigned long)( X + W ) > (unsigned long)( W << 1 );
	if( (unsigned long)( Z + D ) > (unsigned long)( D << 1 ) ) Old_at |= 2;

	{	long WW, DD1, DD2, Flg; __complex__ unsigned long width_pair;
		/* walked off on X: look for a neighbouring object of the same top height along X */
		if( Now_at & 1 ){
			for( pOm2 = G.Ob_model; pOm2 < G.pObj_work_end; pOm2++ ){

				if( pOm2 == pOm ) continue;
				if( ( pOm2->Be_flg & 0x101 ) != 0x101 ) continue;
				if( pOm2->Be_flg & 2 ) continue;

				__real__ bounds_address = (unsigned long)pOm2->Atd; pOat2 = (AT_DATA *)(__real__ bounds_address | (__real__ bounds_address & (unsigned long)Z2)); if( pOat->Y - pOat->At_h != pOm2->Atd[0].Y - pOm2->Atd[0].At_h ) continue;

				DD1 = pOat->D + pOm2->Atd[0].D - pEat->W;
				if( (unsigned long)( pOm2->Atd[0].Z - pOat->Z + DD1 ) >= (unsigned long)( DD1 << 1 ) ) continue;

				DD1 = pOm2->Atd[0].D;
				if( (unsigned long)( pOm2->Atd[0].Z - pEat->Z + DD1 ) > (unsigned long)( DD1 << 1 ) ) continue;

				DD1 = pOat->X; Flg = DD1 - pOm2->Atd[0].X;

				__real__ width_pair = pOat->W; __imag__ width_pair = pOm2->Atd[0].W; __imag__ width_pair |= __imag__ width_pair & 3; WW = __real__ width_pair + __imag__ width_pair + 200;
				if( (unsigned long)( pOm2->Atd[0].X - DD1 + WW ) > (unsigned long)( WW << 1 ) || ( Flg ^= X2 ) <= 0 ) continue;

				DD2 = -( pEat->D >> 1 );
				DD1 = DD2 + pOat->D;
				DD2 += pOm2->Atd[0].D;

				Flg = (unsigned long)( pOat->Z - pEat->Z + DD1 ) < (unsigned long)( DD1 << 1 );
				if( (unsigned long)( pOm2->Atd[0].Z - pEat->Z + DD2 ) < (unsigned long)( DD2 << 1 ) ) Flg |= 2;

				if( Flg == 3 ){

					Bak = pEm->Old_z2 + pEat->Ofs_z;
					Flg = (unsigned long)( pOat->Z - Bak + DD1 ) > (unsigned long)( DD1 << 1 );
					if( (unsigned long)( pOm2->Atd[0].Z - Bak + DD2 ) > (unsigned long)( DD2 << 1 ) ) Flg |= 2;

					if( Flg == 0 ) return;

					Oma_pull_hosei_x( pEm, pOat, X2, W );	return;
				}

				if( Old_at == 0 && ( Flg & 1 ) ){

					Oma_pull_hosei_x( pEm, pOat, X2, W );	return;
				}

				Now_at = 2;

				if( Flg == 1 ){

					__imag__ bounds_address = (unsigned long)pOm2; __real__ bounds_address = ((OBJ_MODEL_WORK *)(__imag__ bounds_address | (__imag__ bounds_address & (unsigned long)Old_at)))->Atd[0].Z - pEat->Z;
					Oma_pull_hosei_z( pEm, pOat2, (long)__real__ bounds_address, D );
					return;
				}

				Bak = pEm->Old_z2 + pEat->Ofs_z;
				if( (unsigned long)( pOat->Z - Bak + DD1 ) < (unsigned long)( DD1 << 1 ) && (unsigned long)( ((OBJ_MODEL_WORK *)(((__imag__ bounds_address = ((unsigned long)pOm2 ^ (unsigned long)Flg) + 4UL) - 4UL) ^ (unsigned long)Flg))->Atd[0].Z - Bak + DD2 ) < (unsigned long)( DD2 << 1 ) ){
					Oma_pull_hosei_z( pEm, pOat, Z2, D );	return;
				}

				if( ( Z2 ^ ( pOat->Z - ((OBJ_MODEL_WORK *)(((__imag__ bounds_address = ((unsigned long)pOm2 ^ (unsigned long)Flg) + 4UL) - 4UL) ^ (unsigned long)Flg))->Atd[0].Z ) ) < 0 )
					Oma_pull_hosei_x( pEm, pOat, X2, W );
			}
		}
	}

	{	long DD, WW1, WW2, Flg; __complex__ unsigned long width_pair;
		/* walked off on Z: look for a neighbouring object of the same top height along Z */
		if( Now_at & 2 ){
			for( pOm2 = G.Ob_model; pOm2 < G.pObj_work_end; pOm2++ ){

				if( pOm2 == pOm ) continue;
				if( ( pOm2->Be_flg & 0x101 ) != 0x101 ) continue;
				if( pOm2->Be_flg & 2 ) continue;

				__real__ bounds_address = (unsigned long)pOm2->Atd; pOat2 = (AT_DATA *)(__real__ bounds_address | (__real__ bounds_address & (unsigned long)pEat)); if( pOat->Y - pOat->At_h != pOm2->Atd[0].Y - pOm2->Atd[0].At_h ) continue;

				WW1 = pOat->W + pOm2->Atd[0].W - pEat->W;
				if( (unsigned long)( pOm2->Atd[0].X - pOat->X + WW1 ) >= (unsigned long)( WW1 << 1 ) ) continue;

				WW1 = pOm2->Atd[0].W;
				if( (unsigned long)( pOm2->Atd[0].X - pEat->X + WW1 ) > (unsigned long)( WW1 << 1 ) ) continue;

				WW2 = pOat->Z; Flg = WW2 - pOm2->Atd[0].Z;

				__real__ width_pair = pOat->D; __imag__ width_pair = pOm2->Atd[0].D; __imag__ width_pair |= __imag__ width_pair & 3; DD = __real__ width_pair + __imag__ width_pair + 200;
				if( (unsigned long)( pOm2->Atd[0].Z - WW2 + DD ) > (unsigned long)( DD << 1 ) || ( Flg ^= Z2 ) <= 0 ) continue;

				WW2 = -( pEat->W >> 1 );
				WW1 = WW2 + pOat->W;
				WW2 += pOm2->Atd[0].W;

				Flg = (unsigned long)( pOat->X - pEat->X + WW1 ) < (unsigned long)( WW1 << 1 );
				if( (unsigned long)( pOm2->Atd[0].X - pEat->X + WW2 ) < (unsigned long)( WW2 << 1 ) ) Flg |= 2;

				if( Flg == 3 ){

					X = pEm->Old_x2 + pEat->Ofs_x;
					Flg = (unsigned long)( pOat->X - X + WW1 ) < (unsigned long)( WW1 << 1 );
					if( (unsigned long)( pOm2->Atd[0].X - X + WW2 ) < (unsigned long)( WW2 << 1 ) ) Flg |= 2;

					if( Flg == 3 ) return;

					Oma_pull_hosei_z( pEm, pOat, Z2, D );	return;
				}

				Now_at = 1;

				if( Old_at == 0 && ( Flg & 1 ) ){

					Oma_pull_hosei_z( pEm, pOat, Z2, D );
					return;
				}

				if( Flg == 1 ){
					__imag__ bounds_address = (unsigned long)pOm2; Oma_pull_hosei_x( pEm, pOat2, ((OBJ_MODEL_WORK *)(__imag__ bounds_address | (__imag__ bounds_address & (unsigned long)X2)))->Atd[0].X - pEat->X, W );
					return;
				}

				X = pEm->Old_x2 + pEat->Ofs_x;
				if( (unsigned long)( pOat->X - X + WW1 ) < (unsigned long)( WW1 << 1 ) && (unsigned long)( ((OBJ_MODEL_WORK *)(((__imag__ bounds_address = ((unsigned long)pOm2 ^ (unsigned long)Flg) + 4UL) - 4UL) ^ (unsigned long)Flg))->Atd[0].X - X + WW2 ) < (unsigned long)( WW2 << 1 ) ){
					Oma_pull_hosei_x( pEm, pOat, X2, W );
					return;
				}
				if( ( X2 ^ ( pOat->X - ((OBJ_MODEL_WORK *)(((__imag__ bounds_address = ((unsigned long)pOm2 ^ (unsigned long)Flg) + 4UL) - 4UL) ^ (unsigned long)Flg))->Atd[0].X ) ) < 0 )
					Oma_pull_hosei_z( pEm, pOat, Z2, D );
			}
		}
	}

	/* just stepped off an edge: pull back onto the top */
	Now_at &= Old_at ^ Now_at;

	if( Now_at & 1 ){
		Bak = pEm->Pos_x;
		pEm->Pos_x = pOat->X - pEat->Ofs_x + ( X2 < 0 ? W : -W );
		pEat->X += pEm->Pos_x - Bak;
	}
	if( Now_at & 2 ){
		Bak = pEm->Pos_z;
		pEm->Pos_z = pOat->Z - pEat->Ofs_z + ( Z2 < 0 ? D : -D );
		pEat->Z += pEm->Pos_z - Bak;
	}
	pEm->pOn_om = Oma_get_on_om( pEm, pEat );
}

/* DS 0x80038664 (Oma_pull_hosei_x) */
/* STRICT */
void Oma_pull_hosei_x(ENEMY_WORK *pEm, AT_DATA *pOat, LONG X2, LONG W)
{
	LONG    Bak;
	AT_DATA *pEat;

	pEat = pEm->Atd;
	Bak  = pEm->Pos_x;
	/* Pos_x is set so that Pos_x + Ofs_x lies W from pOat->X: on the +X side when X2 (pOat->X minus the
	   hit-box X) is negative, otherwise on the -X side. DS computes pOat->X - Ofs_x once, before the X2
	   test (bltz a2 with that subu in its delay slot), then adds W on the taken path and subtracts it on
	   the fall-through path. The conditional W operand gives that order with only the two locals the
	   beta debug data lists for this function (Bak, pEat). */
	pEm->Pos_x = (pOat->X - pEat->Ofs_x) + ((X2 < 0) ? W : -W);
	pEat->X += pEm->Pos_x - Bak;
	pEm->pOn_om = Oma_get_on_om(pEm, pEat);
}

/* DS 0x800386d0 (Oma_pull_hosei_z) */
/* STRICT */
void Oma_pull_hosei_z(ENEMY_WORK *pEm, AT_DATA *pOat, LONG Z2, LONG D)
{
	LONG    Bak, Z;
	AT_DATA *pEat;

	pEat = pEm->Atd;
	Bak  = pEm->Pos_z;
	Z    = pOat->Z - pEat->Ofs_z;
	if (Z2 >= 0)
		pEm->Pos_z = Z - D;
	else
		pEm->Pos_z = Z + D;
	pEat->Z += pEm->Pos_z - Bak;
	pEm->pOn_om = Oma_get_on_om(pEm, pEat);
}

/* Oma_get_on_om - 0x8003873c
   Object whose top pEm is standing on (keeps the current one if none found).
*/
/* DS 0x8003873c (Oma_get_on_om) */
/* STRICT */
OBJ_MODEL_WORK *Oma_get_on_om(ENEMY_WORK *pEm, AT_DATA *pEat)
{
	OBJ_MODEL_WORK  *pOm2;
	LONG            W, D;
	LONG            Flg;

	for (pOm2 = G.Ob_model; pOm2 < G.pObj_work_end; pOm2++)
	{
		if ((pOm2->Be_flg & 0x101) == 0x101)
		{
			if (((pOm2->Be_flg & 2) == 0) && (pEm->Pos_y == pOm2->Atd[0].Y - pOm2->Atd[0].At_h))
			{
				D   = -(LONG)(pEat->W >> 1);
				W   = D + pOm2->Atd[0].W;
				D  += pOm2->Atd[0].D;
				Flg = (ULONG)((pOm2->Atd[0].X - pEat->X) + W) > (ULONG)(W * 2);
				if ((ULONG)((pOm2->Atd[0].Z - pEat->Z) + D) > (ULONG)(D * 2))
					Flg |= 2;
				if (Flg == 0)
					return pOm2;
			}
		}
	}
	return pEm->pOn_om;
}

/* Oma_ob_pull2 - 0x80038818
   Drag pEm back toward the top of pOm by at most Spd per axis.
*/
/* DS 0x80038818 (Oma_ob_pull2) */
/* STRICT */
void Oma_ob_pull2(ENEMY_WORK *pEm, OBJ_MODEL_WORK *pOm, ULONG Id, ULONG Spd)
{
	LONG    X, Z, W, D;
	LONG    Flg;
	ULONG   Spd_x;
	ULONG   Over;

	if ((pEm->Be_flg & 0x40) != 0)
		return;
	if ((pOm->Be_flg & 2) != 0)
		return;

	X = pOm->Atd[0].X - pEm->Atd[0].X;
	Z = pOm->Atd[0].Z - pEm->Atd[0].Z;
	/* DS keeps the half width of pEm in D and adds the W and D box sizes of pOm to it in place */
	D = -(LONG)(pEm->Atd[0].W >> 1);
	W = D + pOm->Atd[0].W;
	D += pOm->Atd[0].D;
	Flg = (ULONG)(X + W) > (ULONG)(W * 2);
	if ((ULONG)(Z + D) > (ULONG)(D * 2))
		Flg |= 2;
	if (Flg == 0)
		return;

	/* abs() is the DS bgez / move / subu sequence; the signed step goes back into X (Z) as in DS */
	if ((Flg & 1) != 0)
	{
		Spd_x = Spd;
		Over = abs(X) - W;
		if (Over < Spd)
			Spd_x = Over;
		X = (X < 0) ? Spd_x : -Spd_x;
		pEm->Pos_x    -= X;
		pEm->Atd[0].X -= X;
	}
	if ((Flg & 2) != 0)
	{
		Over = abs(Z) - D;
		if (Over < Spd)
			Spd = Over;
		Z = (Z < 0) ? Spd : -Spd;
		pEm->Pos_z    -= Z;
		pEm->Atd[0].Z -= Z;
	}
}

/* Omd_in_check - 0x80038950
   Point (with radius R) inside the object's box? Flg != 0 also checks height.
*/
/* DS 0x80038950 (Omd_in_check) */
/* STRICT */
ULONG Omd_in_check(VECTOR *pVec, OBJ_MODEL_WORK *pOm, LONG R, ULONG Flg)
{
	LONG    a, b, c, dx, dz, dy;

	dx = pVec->vx - pOm->Atd[0].X;
	dz = pVec->vz - pOm->Atd[0].Z;
	a = (ULONG)pOm->Atd[0].W + R;
	b = (ULONG)pOm->Atd[0].D + R;
	if ((ULONG)(dx + a) > (ULONG)(a * 2) || (ULONG)(dz + b) > (ULONG)(b * 2))
		return 0;
	if (Flg == 0)
		return 1;
	dy = pVec->vy - pOm->Atd[0].Y;
	c = pOm->Atd[0].At_h - 1;
	if (c < 0 || (ULONG)(dy + c) > (ULONG)(c * 2 + 1))
		return 0;
	return 1;
}

/* Oma_obj_ck_all - 0x800389e8
   Would pEm placed at pPos touch any other live enemy?
*/
/* DS 0x800389e8 (Oma_obj_ck_all) */
/* STRICT */
ULONG Oma_obj_ck_all(VECTOR *pPos, ENEMY_WORK *pEm)
{
	ENEMY_WORK  *pEm2;
	ENEMY_WORK  **ppEm;

	if ((pEm->Be_flg & 2) != 0)
		return 0;
	/* Walk the live enemy pointer list G.pEnemy up to G.ppEnemy_end; DS tests
	   for an empty list once before the loop and again at the bottom. */
	for (ppEm = G.pEnemy; ppEm != G.ppEnemy_end; ppEm++) {
		pEm2 = *ppEm;
		if ((pEm != pEm2) && ((pEm2->Be_flg & 1) != 0) && (Oba_ck_only(pPos, pEm, pEm2) != 0))
			return 1;
	}
	return 0;
}

/* Oma_hit_ck_all - 0x80038a98
   First object model whose box contains pV (with pEm's size).
*/
/* DS 0x80038a98 (Oma_hit_ck_all) */
/* STRICT */
OBJ_MODEL_WORK *Oma_hit_ck_all(VECTOR *pV, ENEMY_WORK *pEm)
{
	ULONG           W, H, D, R;
	ULONG           X, Z;
	OBJ_MODEL_WORK  *pOm;
	LONG            dy, dx;
	AT_DATA         *pEat;

	if ((pEm->Be_flg & 0x40) != 0)
		return NULL;

	pEat = pEm->Atd;
	R    = pEat->W;
	for (pOm = G.Ob_model; pOm < G.pObj_work_end; pOm++)
	{
		if ((pOm->Be_flg & 2) != 0)
			continue;
		/* NOTE: the binary compares the object's X (not Y) against pV->vy here */
		X = pOm->Atd[0].X;
		dy = X - pV->vy;
		H = (ULONG)pEat->At_h + pOm->Atd[0].At_h;
		if ((dy + H) >= (ULONG)(H * 2))
			continue;
		dx = X - pV->vx;
		Z = pOm->Atd[0].Z - pV->vz;
		W = R + pOm->Atd[0].W;
		D = R + pOm->Atd[0].D;
		if (((ULONG)(dx + W) < (ULONG)(W * 2)) && ((ULONG)(Z + D) < (ULONG)(D * 2)))
			return pOm;
	}
	return NULL;
}

/* Om_Jump_ck - 0x80038b84
   Stubbed in DS: only initialises the local jump vector.
*/
/* DS 0x80038b84 (Om_Jump_ck) */
/* STRICT */
void Om_Jump_ck(ENEMY_WORK *pEm)
{
	/* retail reserves 16 bytes below and 16 bytes above the table (Om_Jump_ck frame 40); never read */
	volatile int Rsv_lo[4];
	/* DS 0x80038b84: retail body is empty but reserves a 0x28-byte frame. Stack 0x10-0x17
	   receives the 8-byte vector {200,0,0,0} copied from 0x80010b9c; nothing reads it. DS has one 8-byte constant
	   there, shared with the Dead_vec initialiser of Oma_pull, so both locals are SVECTORs (equal constants of one
	   type share one template). */
	SVECTOR Jump_vec = { 200, 0, 0, 0 };
	volatile int Rsv_hi[4];

	(void)Jump_vec;
}
