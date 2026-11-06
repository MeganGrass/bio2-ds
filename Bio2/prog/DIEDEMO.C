/*
 * DIEDEMO.C - Death demo overlay (camera / state machine)
 * Resident Evil 2 (SLUS-00748) decompilation
 * Source: D:\Bio2\prog\DIEDEMO.C
 *
 * Overlay DIEDEMO:: 0x80190000 - 0x801938c7 (DS retail)
 *
 * Sprite work (Die_spr_*, Die_blood_*, Die_spr_load, Die_snd_trans) lives in DIESPR.C.
 * Die_demo and the Die_move_* state handlers are defined in Ghidra (DIEDEMO::
 * segment). Their DS addresses are read from Die_move_tbl (DS 0x801936d4) and from
 * MONITOR.C, which match the overlay bytes.
 */

#include "TYPES.H"
#include "MONITOR.H"
#include "CD.H"
#include "ROOM.H"
#include <INLINE_C.H>
#include <LIBGPU.H>
#include <LIBGS.H>
#include <LIBGTE.H>
#include <STRINGS.H>
#include "DIEDEMO.H"
#include "DIESPR.H"
#include "EM_SUB.H"
#include "ESP.H"
#include "JOINT.H"
#include "MAIN.H"
#include "SCE1.H"
#include "SND.H"
#include "SUB.H"
#include "flag.h"

/* Wait count table, DS 0x80193500 (USHORT). Index is the Critical_id index found by Die_move_fade_out
 * (0..14), or 15 for the enemy '4' case with Type bit 0 clear. */
static USHORT Die_wait_tbl[16] = {
	180, 95, 10, 90, 145, 145, 0, 84,
	81, 0, 0, 90, 95, 100, 10, 0
};

/* Cut info table: 15 entries, DS 0x80193520 (fields: Radius, P_radius, Addpos, Prad, P_theta, Mrad, M_theta,
 * P_viewp, Wait_ctr, R_obj, R_ptr, Free) */
static CUTINFO Cutinfo[15] = {
	{ 3000, 8, -5, 2, 600, 2, 1500, -1000, 91, 0, 0, 0 },
	{ 3000, 8, -5, 2, 600, 2, 1500, -1000, 91, 0, 0, 35 },
	{ 3500, 8, -4, 7, 0, -7, 2048, -1000, 96, 0, 0, 35 },
	{ 3500, 10, 20, 4, 600, -4, 1500, -600, 86, 0, 2, 35 },
	{ 3000, 8, 2, 4, 600, -4, 1500, -600, 150, 0, 1, 35 },
	{ 3000, 8, 2, 4, 600, -4, 1500, -600, 120, 0, 8, 35 },
	{ 3000, 8, 2, 4, 600, -4, 1500, -600, 120, 0, 8, 25 },
	{ 3600, 8, 2, 4, 600, -4, 1500, -600, 86, 0, 0, 0 },
	{ 3000, -6, 8, 8, 600, -8, 1500, -600, 82, 0, 0, 0 },
	{ 4000, 8, -10, 12, 600, 12, 1500, -2000, 75, 0, 0, 0 },
	{ 3000, 8, -10, 2, 600, 2, 1500, -600, 83, 0, 0, 35 },
	{ 3000, 8, -10, 2, 600, 2, 1500, -600, 81, 0, 0, 35 },
	{ 3500, 8, -10, 2, 600, 2, 1500, -600, 81, 0, 0, 0 },
	{ 8600, 4, -10, 2, 2148, -2, 1948, 1800, 85, 1, 0, 0 },
	{ 3500, 8, -4, 7, 0, -7, 2048, -1000, 96, 0, 0, 35 }
};

/* Enemy-type to Cutinfo lookup table, DS 0x801936c4; index 14 is searched first, 0xff ends the table */
static UCHAR Critical_id[16] = {
	0x00, 0x10, 0x22, 0x20, 0x30, 0x27, 0x2e, 0x33,
	0x31, 0x23, 0x2a, 0x2b, 0x34, 0x36, 0x24, 0xff
};

/* ------------------------------------------------------------------ */
/* Die_move_tbl: state handlers, DS 0x801936d4 (7 entries, read from   */
/* DIEDEMO.BIN); Diedemo.Rno indexes it                                */
/* ------------------------------------------------------------------ */
static void (*Die_move_tbl[7])(void) = {
	Die_move_fade_out,      /* 0x80190118 state 0 */
	Die_move_delay,         /* 0x80190344 state 1 */
	Die_move_wait,          /* 0x80190388 state 2 */
	Die_move_pause,         /* 0x80190eec state 3 */
	Die_move_main,          /* 0x80190fb0 state 4 */
	Die_move_out,           /* 0x801911a8 state 5 */
	Die_move_end,           /* 0x801912cc state 6 */
};

/* Sub-player speed tables: the static copy this object carries (DS 0x801936f0, 334 bytes, not referenced by its code) */
#include "SPL_TBL.H"

/* Death demo camera / state work, DS 0x80193870 (60 bytes; the beta debug info calls it
 * Diedemo, type DIEDEMO). One object: the retail Spiral_move addresses it through a single
 * base pointer (s1 = &Diedemo, s2 = &Diedemo.Rcut). Old names of the separate statics:
 *   Addpos    Cam_step          0x80193870  camera height step
 *   Rno       Diedemo_routine   0x80193872  state index, indexes Die_move_tbl
 *   Ctr       Diedemo_s_trans   0x80193874  frame counter (Die_move_pause counts it up to
 *                                           Cutinfo.Wait_ctr, Die_move_set_cut clears it);
 *                                           the sound transfer flag is S_trans_flg, 0x801938a5
 *   Rcut      View_p[] = Cam_lx/ly/lz 0x8019387c..84 (eye), View_r[] = Cam_tx/ty/tz
 *             0x80193888..90 (look-at); Set_view(View_p, View_r)
 *   Radius    Cam_radius        0x80193898
 *   Theta     Cam_theta         0x8019389c
 *   Prad      Cam_theta_add     0x8019389e
 *   P_radius  Cam_radius_add    0x801938a0
 *   Daddpos   Cam_step_add      0x801938a6
 * Phase (0x801938a4, +0x34) is the three-frame phase counter; DIESPR.C sets it through Diedemo.
 * +0x38 (0x801938a8) is the SHORT member Wait_ctr, a
 * signed wait counter (Die_move_delay); the Cutinfo pointer is pCam_cutinfo, 0x801938ac.
 * (src-retail/prog/diedemo.h:2042's Ghidra decompile folds this into the struct as a trailing
 * `pCutinfo` member instead -- tried, confirmed empirically worse, see DIEDEMO.H. Keeping the
 * separate static.) */
/* DS 0x80193870 (Diedemo) */
static DIEDEMO Diedemo;

/* Active cutinfo pointer, DS 0x801938ac */
static CUTINFO *pCam_cutinfo;

/* ------------------------------------------------------------------ */
/* Die_demo  DS 0x8019009c..0x801900d8 (16 instructions, frame 24 bytes) */
/* Entry task, started by MONITOR.C. Sets Diedemo.Rno = 0 and           */
/* Diedemo.Ctr = 0, then loops forever: Die_demo_move(); Task_sleep(1). */
/* The loop closes with j 0x801900b4 (delay slot 0x801900c8); the       */
/* epilogue at 0x801900cc..0x801900d8 (ra reload, jr ra) is unreachable */
/* because the loop has no exit, so the function never returns.         */
/* ------------------------------------------------------------------ */
/* DS 0x8019009c (Die_demo) */
/* STRICT */
void Die_demo(void)
{
	Diedemo.Rno = 0;
	Diedemo.Ctr = 0;
	for (;;) {
		Die_demo_move();
		Task_sleep(1);
	}
}

/* Death vcut, DS 0x801938b0 */
static VCUT Dievcut;

/* ------------------------------------------------------------------ */
/* Die_demo_move  DS 0x801900dc                                        */
/* Per-frame dispatcher: calls current state handler                   */
/* ------------------------------------------------------------------ */
/* DS 0x801900dc (Die_demo_move) */
/* STRICT */
void Die_demo_move(void)
{
	(*Die_move_tbl[Diedemo.Rno])();
}

/* ------------------------------------------------------------------ */
/* Die_move_fade_out  DS 0x80190118  (state 0, 139 instructions, to 0x80190344) */
/* Cut setup, Diedemo.Rno == 0. Resets the camera work, takes Wait_ctr from     */
/* Die_wait_tbl by enemy type (only when SYS_DIE_BLOOD), sets STAT_PL_BUSY and   */
/* STAT_CAM_LOCK, then starts the timer-expired XA and pad vibration or clears   */
/* STAT_TIMER. Rno advances by 1 when 0x800 and SYS_DIE_BLOOD are set, else by 2. */
/* The name is from the state table order; the body is decoded from the bytes.   */
/* ------------------------------------------------------------------ */
/* DS 0x80190118 (Die_move_fade_out) */
/* STRICT */
void Die_move_fade_out(void)
{
	ULONG        sys_flg;
	UCHAR        Enem_id;
	signed char  Id_ctr;
	ENEMY_WORK  *pEnem;

	Diedemo.Free    = 0x400;
	Diedemo.Addpos  = 0;
	Diedemo.Ctr     = 0;
	Diedemo.Phase    = 0;
	Diedemo.Daddpos = 0;
	Diedemo.S_trans_flg = 0;
	Id_ctr = 14;

	if ((G.System_flg & SYS_DIE_BLOOD) != 0) {
		pEnem   = (ENEMY_WORK *)G.Player.pEnemy_ptr;
		Enem_id = pEnem->Id;
		if ((Enem_id == 52) && ((pEnem->Type & 1) == 0)) {
			Id_ctr = 15;
		} else if (Enem_id < 32) {
			Id_ctr = 1;
		} else {
			if (Enem_id == 57) {
				Enem_id = 46;
			}
			/* Search Critical_id from index 14 downwards; falls back to 0 */
			while (Critical_id[Id_ctr] != Enem_id) {
				if (Id_ctr <= 0) {
					break;
				}
				Id_ctr--;
			}
		}
		Diedemo.Wait_ctr = Die_wait_tbl[Id_ctr];
	}

	G.Stop_flg |= 0x02000000;
	G.Status_flg |= STAT_PL_BUSY | STAT_CAM_LOCK;
	G.Next_cut_no = (UCHAR)G.SaveData.Cut_no;
	if ((G.System_flg & SYS_TIMER_EXPIRED) != 0) {
		Xa_play(1, 0);
		G.Status_flg |= STAT_XA_VOICE;
		Pad_vib_set0(5, 5);
		Pad_vib_set0(5, 15);
		Pad_vib_set0(10, 25);
		Pad_vib_fade_set(40, 200, 250, 5);
	} else {
		G.Status_flg &= ~STAT_TIMER;
	}

	sys_flg = G.System_flg;
	if ((sys_flg & 0x800) != 0) {
		if ((sys_flg & SYS_DIE_BLOOD) != 0) {
			Diedemo.Rno++;
		} else {
			Diedemo.Rno += 2;
		}
	} else {
		Diedemo.Rno += 2;
	}
}

/* ------------------------------------------------------------------ */
/* Die_move_delay  DS 0x80190344  (state 1)                            */
/* Leaf, no frame (17 instructions, 0x80190344..0x80190384, ends at jr  */
/* ra). Counts Diedemo.Wait_ctr down by one; when the 16-bit value is   */
/* negative afterwards, advances Diedemo.Rno to the next state. The     */
/* name is not in the beta log, so the name is the port's own choice.                 */
/* ------------------------------------------------------------------ */
/* DS 0x80190344 (Die_move_delay) */
/* STRICT */
void Die_move_delay(void)
{
	Diedemo.Wait_ctr--;
	if (Diedemo.Wait_ctr < 0) {
		Diedemo.Rno++;
	}
}

/* ------------------------------------------------------------------ */
/* Die_move_wait  DS 0x80190388  (state 2)                             */
/* Decompile FUN_DIEDEMO__80190388. Fade ramp while Free < 0x7fff; then  */
/* Die_spr_load, Bg_set_mode, Esp_die or Esp_kill_all, the Ob_model flag */
/* loop, the Ob_model[1] flag clear (guarded by the '#' enemy and        */
/* &GsIDMATRIX), Die_move_set_cut or Die_move_set_cut_usual, then Rno    */
/* advances (+1 with SYS_DIE_BLOOD, else +2) and Stop_flg is updated.    */
/* ------------------------------------------------------------------ */
/* DS 0x80190388 (Die_move_wait) */
void Die_move_wait(void)
{
	register ULONG Ctr, Ctr2;
	SHORT           New_addpos;

	if ((USHORT)Diedemo.Free < 0x7fff) {
		/* Ramp: Ctr (speed) += Addpos, Addpos += 24 or 2, Free (position) += Ctr.
		   retail (decompile) computes the new Addpos into a temp, increments
		   Phase, THEN stores Addpos -- the store is deferred past Phase++, not
		   immediately after the add. */
		Diedemo.Ctr = (SHORT)((USHORT)Diedemo.Ctr + (USHORT)Diedemo.Addpos);
		New_addpos = (SHORT)((USHORT)Diedemo.Addpos + ((G.System_flg & SYS_DIE_BLOOD) ? 24 : 2));

		/* Three-frame phase counter in Diedemo.Phase (0x801938a4) */
		Diedemo.Phase++;
		Diedemo.Addpos = New_addpos;
		if (Diedemo.Phase < 3) {
			G.Stop_flg |= 0xff000000;
		} else {
			Diedemo.Phase = 0;
			G.Stop_flg ^= 0xfc000000;
			Snd_bgm_ctr(0x02000000);
			Snd_bgm_ctr(0x12000000);
			Snd_bgm_ctr(0x22000000);
		}

		Diedemo.Free = (SHORT)(Diedemo.Free + Diedemo.Ctr);
		if ((USHORT)Diedemo.Free >= 0x7fff) {
			Diedemo.Free = 0x7fff;
			if (G.System_flg & SYS_TIMER_EXPIRED) {
				if (G.Status_flg & STAT_XA_VOICE) {
					Pad_vib_set1(1, 250, 0);
					Diedemo.Ctr = 1;
					Diedemo.Addpos = 0;
					Diedemo.Free = 0x7ffe;
				} else {
					Pad_vib_fade_set(60, 250, 120, 0);
				}
			}
		}
		Fade_set(0x100, 0, 7, 3);
		Fade_adjust(0, Diedemo.Free, 0x00ffffff, NULL);
		return;
	}

	/* Fade finished: load the death sprites, then set the cut */
	Diedemo.Phase = 0;
	G.Dummy8_3[0] = 1;
	Die_spr_load();
	G.Dummy8_3[0] = 0;

	/* Camera sprite on, as the decompile writes it (flag.h SYS_PSP_TRANS = 0x00100000) */
	G.System_flg |= SYS_PSP_TRANS;
	Bg_set_mode(2, 0);
	/* retail (decompile): tests the CLEAR case first (Esp_die), not the set case */
	if ((G.System_flg & SYS_TIMER_EXPIRED) == 0) {
		Esp_die();
	} else {
		Esp_kill_all();
	}

	G.Player.Be_flg |= 0x00000008;
	Ctr = G.pRoom->nOmodel;
	Ctr2 = 0;
	while (Ctr2 < Ctr) {
		G.Ob_model[Ctr2].Be_flg |= 0x80000;
		Ctr2++;
	}

	/* Be_flg 0x00080000 on Ob_model[1] is cleared when the enemy Id is '#' and
	 * Ob_model[1].pSuper is not &GsIDMATRIX (DS 0x800adb44) */
	if (((char)((ENEMY_WORK *)G.Player.pEnemy_ptr)->Id == 35) && ((MATRIX *)G.Ob_model[1].pSuper != &GsIDMATRIX)) {
		G.Ob_model[1].Be_flg &= 0xfff7ffff;
	}

	/* retail (decompile): tests the CLEAR case first (set_cut_usual), not the set case */
	if ((G.System_flg & SYS_DIE_BLOOD) == 0) {
		Die_move_set_cut_usual();
	} else {
		Die_move_set_cut();
	}

	Task_sleep(1);
	Diedemo.Ctr = 0;

	/* retail source order: Rno is written here, before the Stop_flg block;
	   trusting the compiler to defer the actual store on its own. */
	Diedemo.Rno = (USHORT)(Diedemo.Rno + ((G.System_flg & SYS_DIE_BLOOD) ? 1 : 2));
	G.Stop_flg &= 0x03ffffff;
	if ((Diedemo.Phase & 1) == 0) {
		G.Stop_flg |= 0x40000000;
	} else {
		G.Stop_flg |= 0x80000000;
	}
	Fade_set(0x100, -0xbbc, 7, 3);
}

/* ------------------------------------------------------------------ */
/* Die_move_set_cut  DS 0x8019070c                                     */
/* Set up camera cut info by enemy type                                */
/* ------------------------------------------------------------------ */
/* Retail callers use the full word Cdir_ck returns; EM_SUB.H declares a UCHAR result, which adds a byte mask. */
#define Cdir_ck ((long (*)())Cdir_ck)
/* DS 0x8019070c (Die_move_set_cut) */
void Die_move_set_cut(void)
{
	long        Cdir_flg;
	signed char  Id_ctr;
	UCHAR        Enem_id;
	MATRIX      *pMx;
	CUTINFO     *pCut;

	Diedemo.Ctr  = 0;
	Diedemo.Prad = 0;
	Id_ctr = 14;

	Enem_id = ((ENEMY_WORK *)G.Player.pEnemy_ptr)->Id;
	if ((Enem_id == 52) && ((((ENEMY_WORK *)G.Player.pEnemy_ptr)->Type & 1) == 0)) {
		Enem_id = 51;
	}
	if (Enem_id == 57) {
		Enem_id = 46;
	}

	/* Search Critical_id from index 14 downwards; falls back to 0 */
	while (Critical_id[Id_ctr] != Enem_id) {
		if (Id_ctr <= 0) {
			break;
		}
		Id_ctr--;
	}

	pCut             = &Cutinfo[Id_ctr];
	pCam_cutinfo     = pCut;
	Diedemo.Radius   = pCut->Radius;
	Diedemo.P_radius = pCut->P_radius;
	Diedemo.Theta    = G.Player.Cdir_y & 0xfff;

	Cdir_flg = Cdir_ck((ENEMY_WORK *)&G.Player, (ENEMY_WORK *)G.Player.pEnemy_ptr);
	if (Cdir_flg != 0) {
		Diedemo.Theta += pCut->P_theta;
		Diedemo.Prad   = pCut->Prad;
	} else {
		Diedemo.Theta += pCut->M_theta;
		Diedemo.Prad   = pCut->Mrad;
	}

	/* R_obj other than 0 or 1 leaves the look-at matrix unset */
	switch (pCut->R_obj) {
	case 0:
		if ((Diedemo.Phase & 1) == 0) {
			pMx = &G.Player.pSin_parts_ptr[pCut->R_ptr].Workm;
		} else {
			pMx = &G.pEnemy[1]->pSin_parts_ptr[pCut->R_ptr].Workm;
		}
		break;
	case 1:
		pMx = &((ENEMY_WORK *)G.Player.pEnemy_ptr)->pSin_parts_ptr[pCut->R_ptr].Workm;
		break;
	}

	Diedemo.Rcut.View_p[1] = pMx->t[1] + pCut->P_viewp;
	Diedemo.Addpos         = pCut->Addpos;
	Diedemo.Daddpos        = 0;
	Diedemo.Rcut.View_r[0] = pMx->t[0];
	Diedemo.Rcut.View_r[2] = pMx->t[2];
	Diedemo.Rcut.View_r[1] = pMx->t[1] - 300;

	Die_vcut_set();
	Die_enemy_set();
	Die_light_set();
	Spiral_move();
}

/* ------------------------------------------------------------------ */
/* Die_move_set_cut_usual  DS 0x801909c4                               */
/* Set up default camera cut (no specific enemy type)                  */
/* ------------------------------------------------------------------ */
/* DS 0x801909c4 (Die_move_set_cut_usual) */
void Die_move_set_cut_usual(void)
{
	Diedemo.Radius   = 3000;
	Diedemo.Addpos   = 8;
	Diedemo.Daddpos  = 1;
	Diedemo.Prad     = 0x10;
	Diedemo.Ctr      = 0;
	Diedemo.P_radius = 0;
	pCam_cutinfo     = &Cutinfo[0];
	Diedemo.Theta    = G.Player.Cdir_y;
	Diedemo.Rcut.View_p[1] = ((G.Player.pSin_parts_ptr)->Workm).t[1] - 1000;
	Diedemo.Rcut.View_r[0] = ((G.Player.pSin_parts_ptr)->Workm).t[0];
	Diedemo.Rcut.View_r[2] = ((G.Player.pSin_parts_ptr)->Workm).t[2];
	Diedemo.Rcut.View_r[1] = ((G.Player.pSin_parts_ptr)->Workm).t[1] - 300;

	Die_vcut_set();
	Die_enemy_set();
	Die_light_set();
	Spiral_move();
}

/* ------------------------------------------------------------------ */
/* Die_enemy_set  DS 0x80190aa4                                        */
/* Mark enemies near death-point as visible; set Be_flg                */
/* ------------------------------------------------------------------ */
/* DS 0x80190aa4 (Die_enemy_set) */
/* CODEGEN: Same enemy-set logic as DS: the two Phase byte loads read the same Diedemo.Phase field (DS 0x801938a4, ours Diedemo+0x34) and the G loads hit the same addresses, with only constant loads and multiplies moved. */
void Die_enemy_set(void)
{
	int         Dx;
	int         Dz;
	long        Dist;
	ENEMY_WORK *pEm;
	ENEMY_WORK **ppEm;

	if ((G.System_flg & SYS_TIMER_EXPIRED) != 0) {
		ppEm = G.pEnemy + 1;
		if (G.ppEnemy_end != G.pEnemy + 1) {
			do {
				pEm = *ppEm;
				if ((pEm->Be_flg & 1) != 0) {
					pEm->Be_flg |= 0x80000;
				}
				ppEm++;
			} while (ppEm != G.ppEnemy_end);
		}
		G.Player.Be_flg |= 0x80000;
	} else {
		ppEm = G.pEnemy + 1;
		if (G.ppEnemy_end != G.pEnemy + 1) {
			do {
				pEm = *ppEm;
				if ((pEm->Be_flg & 1) != 0) {
					if ((pEm->Type & 0xc400) == 0) {
						if ((Diedemo.Phase & 1) == 0) {
							do {
								Dx = G.Player.Pos_x - pEm->Pos_x;
							} while (0);
							Dz = G.Player.Pos_z - pEm->Pos_z;
							Dist = SquareRoot0(Dx * Dx + Dz * Dz);
							/* Both distance tests share one `Be_flg |= 8` block (near_set), as DS does. */
							if (Dist < 0x1c21) {
								goto near_set;
							}
							if (pEm->Id != 41) {
								pEm->Be_flg |= 0x80000;
							}
						} else {
							Dx = G.pEnemy[1]->Pos_x - pEm->Pos_x;
							Dz = G.pEnemy[1]->Pos_z - pEm->Pos_z;
							Dist = SquareRoot0(Dx * Dx + Dz * Dz);
							if (Dist >= 0x1c21) {
								if (pEm->Id != 41) {
									pEm->Be_flg |= 0x80000;
								}
							} else {
near_set:
								pEm->Be_flg |= 8;
							}
						}
					} else {
						pEm->Be_flg |= 0x80000;
					}
				}
				ppEm++;
			} while (ppEm != G.ppEnemy_end);
		}
		if ((Diedemo.Phase & 1) == 0) {
			*G.Player.pEnemy_ptr = *G.Player.pEnemy_ptr & 0xfff7ffff;
			*G.Player.pEnemy_ptr = *G.Player.pEnemy_ptr | 8;
		} else {
			*G.pEnemy[1]->pEnemy_ptr = *G.pEnemy[1]->pEnemy_ptr & 0xfff7ffff;
			*G.pEnemy[1]->pEnemy_ptr = *G.pEnemy[1]->pEnemy_ptr | 8;
			G.Player.Be_flg |= 0x80000;
			G.pEnemy[1]->Be_flg &= 0xfff7ffff;
		}
	}
}

/* ------------------------------------------------------------------ */
/* Die_light_set  DS 0x80190d7c                                        */
/* Set up lighting for the current cut                                 */
/* ------------------------------------------------------------------ */
/* DS 0x80190d7c (Die_light_set) */
void Die_light_set(void)
{
	PARTS_W        *pPlayerParts;
	short           Cut_idx;
	LIGHT_CUT_DATA *pLc;
	long            Z_pos;
	LIGHT_CUT_DATA *pCut;

	Cut_idx  = G.SaveData.Cut_no;
	pPlayerParts = G.Player.pSin_parts_ptr;
	pLc    = (G.pRoom)->pLight;
	pCut = &pLc[Cut_idx];

	pCut->Pos[2][0] = (short)Diedemo.Rcut.View_r[0] + 500;
	pCut->Pos[2][1] = (short)Diedemo.Rcut.View_r[1] + 3000;
	Z_pos = Diedemo.Rcut.View_r[2];
	pCut->Col[2][0] = 0x84;
	pCut->Col[2][1] = 0x84;
	pCut->Col[2][2] = 0x84;
	pCut->L[2]      = 8000;
	pCut->Pos[2][2] = (short)Z_pos + 500;

	pCut->Pos[0][0] = (short)(pPlayerParts->Workm).t[0];
	pCut->Pos[0][1] = (short)(pPlayerParts->Workm).t[1] - 300;
	Z_pos = (pPlayerParts->Workm).t[2];
	pCut->Col[0][0] = 120;
	pCut->Col[0][1] = 120;
	pCut->Col[0][2] = 120;
	pCut->L[0]      = 4000;
	pCut->Mode[0]   = 0;
	pCut->Col[1][0] = 0;
	pCut->Col[1][1] = 0;
	pCut->Col[1][2] = 0;
	pCut->Pos[0][2] = (short)Z_pos;
}

/* ------------------------------------------------------------------ */
/* Die_vcut_set  DS 0x80190e44                                         */
/* Initialise G.Cccut vcut data from system flags                      */
/* Dievcut.Xz[i][0] and Dievcut.Xz[i][1] are the eight words, i = 0-3.  */
/* ------------------------------------------------------------------ */
/* DS 0x80190e44 (Die_vcut_set) */
/* STRICT */
void Die_vcut_set(void)
{
	/* DS forms the address of Dievcut once, before the flag test; the clearing loop and the final
	 * G.Cccut store use it, while the eight stores of the other branch address the table directly */
	VCUT *pVcut = &Dievcut;
	SHORT i;

	if ((G.System_flg & 0x800) != 0) {
		pVcut->Xz[0][0] = -1;
		pVcut->Xz[0][1] = 1;
		pVcut->Xz[1][0] = -1;
		pVcut->Xz[1][1] = -1;
		pVcut->Xz[2][0] = 1;
		pVcut->Xz[2][1] = 1;
		pVcut->Xz[3][0] = 1;
		pVcut->Xz[3][1] = -1;
	} else {
		for (i = 0; i < 4; i++) {
			pVcut->Xz[i][0] = 0;
			pVcut->Xz[i][1] = 0;
		}
	}
	G.Cccut = pVcut;
}

/* ------------------------------------------------------------------ */
/* State 3, Diedemo.Rno == 3. Starts the death sound transfer once when  */
/* the CD read is idle, runs the spiral camera, and counts Diedemo.Ctr  */
/* up. When Ctr passes pCam_cutinfo->Wait_ctr the camera work is reset  */
/* (Addpos, Prad, P_radius, Ctr) and the state advances to Rno 4.       */
/* Die_snd_trans(0xc68): same size as the Die_move_main call.           */
/* ------------------------------------------------------------------ */
/* DS 0x80190eec (Die_move_pause) */
/* STRICT */
void Die_move_pause(void)
{
	if (Cd.Cd_rtn_no == 0 && Diedemo.S_trans_flg == 0) {
		Die_snd_trans(0xc68);
		Diedemo.S_trans_flg = 1;
	}
	Spiral_move();
	do {
		Diedemo.Ctr++;
	} while (0);
	if ((int)(USHORT)pCam_cutinfo->Wait_ctr < (int)Diedemo.Ctr) {
		Diedemo.P_radius = 0;
		Diedemo.Prad = 0;
		Diedemo.Addpos = 0;
		Diedemo.Ctr = 0;
		Diedemo.Rno++;
	}
}

/* ------------------------------------------------------------------ */
/* State 4, Diedemo.Rno == 4. Per-frame light fade of the current cut   */
/* (G.pRoom->pLight[G.SaveData.Cut_no]) while G.System_flg SYS_DIE_BLOOD */
/* is set, sprite and camera update, and the Rno 4 -> 5 change at       */
/* Ctr == 0xaa. Sets DIESPR Blood_flg each frame.                       */
/* Die_snd_trans(0xc68): same size as the Die_move_pause call.          */
/* ------------------------------------------------------------------ */
/* DS 0x80190fb0 (Die_move_main) */
/* STRICT */
void Die_move_main(void)
{
	SHORT          Cut_idx;
	LIGHT_CUT_DATA *pCut;

	Cut_idx = G.SaveData.Cut_no;
	pCut = &G.pRoom->pLight[Cut_idx];
	if ((G.System_flg & SYS_DIE_BLOOD) != 0) {
		if ((USHORT)Diedemo.Ctr - 6U < 4U) {
			pCut->Col[2][0] = 0xff;
			pCut->Col[2][1] = 0;
			pCut->Col[2][2] = 0;
			pCut->L[2] = 20000;
		} else if ((USHORT)Diedemo.Ctr - 10U < 0xbU) {
			pCut->Col[2][0] -= 12;
			pCut->Col[2][1] += 0x0d;
			pCut->Col[2][2] += 0x0d;
			pCut->L[2] -= 0x4b0;
		}
	}
	if (Diedemo.Ctr == 0) {
		while (Cd.Cd_rtn_no != 0) {
			Task_sleep(1);
		}
		if ((G.System_flg & SYS_DIE_BLOOD) != 0 && Diedemo.S_trans_flg == 0) {
			Die_snd_trans(0xc68);
			Diedemo.S_trans_flg = 1;
		}
		Die_spr_init();
	}
	Die_spr_move();
	Spiral_move();
	Diedemo.Ctr++;
	if (Diedemo.Ctr == 0xaa) {
		Diedemo.Addpos = 10;
		Diedemo.Daddpos = 2;
		Diedemo.Prad = 0x10;
		Diedemo.Ctr = 0;
		Diedemo.Rno++;
	}
	((DIESPR *)Die_spr_work)->Blood_flg = 1;
	pCut->Col[0][0] = 60;
	pCut->Col[0][1] = 60;
	pCut->Col[0][2] = 60;
}

/* ------------------------------------------------------------------ */
/* State 5, Diedemo.Rno == 5. Runs the sprite and spiral camera, starts   */
/* the screen fade-in at Ctr == 0x6e, advances Rno after Ctr 0xa2, and    */
/* darkens the current cut's first light entry: each colour byte loses 1  */
/* (saturating at 0) and L[0] loses 100 (not below 0).                    */
/* ------------------------------------------------------------------ */
/* DS 0x801911a8 (Die_move_out) */
void Die_move_out(void)
{
	SHORT          Cut_idx;
	USHORT         L_cur;
	USHORT         L_new;
	LIGHT_CUT_DATA *pCut;

	Cut_idx = G.SaveData.Cut_no;
	pCut = &G.pRoom->pLight[Cut_idx];
	Die_spr_move();
	Spiral_move();
	Diedemo.Ctr++;
	if (Diedemo.Ctr == 0x6e) {
		Fade_set(0x200, 0x200, 7, 3);
	}
	if (Diedemo.Ctr > 0xa2) {
		Diedemo.Rno++;
	}
	pCut->Col[0][0] = (pCut->Col[0][0] != 0) ? (pCut->Col[0][0] - 1) : 0;
	pCut->Col[0][1] = (pCut->Col[0][1] != 0) ? (pCut->Col[0][1] - 1) : 0;
	pCut->Col[0][2] = (pCut->Col[0][2] != 0) ? (pCut->Col[0][2] - 1) : 0;
	L_cur = pCut->L[0];
	pCut->L[0] = (L_cur > 100) ? (L_cur - 100) : L_cur;
}

/* ------------------------------------------------------------------ */
/* State 6, end of the death demo. Diedemo.Rno = 0, clears SYS_IN_GAME,   */
/* SYS_PSP_TRANS and SYS_DIE_BLOOD in G.System_flg (three separate masks  */
/* 0xfffffeff, 0xffefffff, 0xbfffffff, one load and one store),         */
/* then Snd_sys_init2 and Task_exit.                                      */
/* ------------------------------------------------------------------ */
/* DS 0x801912cc (Die_move_end) */
/* STRICT */
void Die_move_end(void)
{
	Diedemo.Rno = 0;
	G.System_flg &= ~SYS_DIE_BLOOD;
	G.System_flg &= ~SYS_PSP_TRANS;
	G.System_flg &= ~SYS_IN_GAME;
	Snd_sys_init2();
	Task_exit();
}

/* ------------------------------------------------------------------ */
/* Spiral_move  DS 0x80191328                                          */
/* Compute spiral camera position and install view matrix              */
/* ------------------------------------------------------------------ */
/* DS 0x80191328 (Spiral_move) */
void Spiral_move(void)
{
	int          Trig_val;
	int          View_y;
	long         Mx_z;
	MATRIX      *pMx;
	DIEDEMO     *pDiedemo;
	RCUT        *pRcut;
	MATRIX      *pWs;

	pDiedemo = &Diedemo;
	pRcut = &pDiedemo->Rcut;
	pDiedemo->Radius -= pDiedemo->P_radius;
	switch (pCam_cutinfo->R_obj) {
	case 0:
		if ((Diedemo.Phase & 1) == 0) {
			pMx = &G.Player.pSin_parts_ptr[pCam_cutinfo->R_ptr].Workm;
		} else {
			pMx = &G.pEnemy[1]->pSin_parts_ptr[pCam_cutinfo->R_ptr].Workm;
		}
		break;
	case 1:
		pMx = &((ENEMY_WORK *)G.Player.pEnemy_ptr)->pSin_parts_ptr[pCam_cutinfo->R_ptr].Workm;
		break;
	}

	pRcut->View_p[1] -= pDiedemo->Addpos;
	pDiedemo->Addpos += pDiedemo->Daddpos;

	Trig_val = rcos((int)(short)pDiedemo->Theta);
	pRcut->View_p[0] = pMx->t[0] + (pDiedemo->Radius * Trig_val >> 0xc);

	Trig_val = rsin((int)(short)pDiedemo->Theta);
	Mx_z = pMx->t[2];
	pDiedemo->Theta = (pDiedemo->Theta - pDiedemo->Prad) & 0xfff;
	pRcut->View_p[2] = Mx_z - (pDiedemo->Radius * Trig_val >> 0xc);

	pRcut->View_r[0] = pRcut->View_r[0] + (pMx->t[0] - pRcut->View_r[0]) / 0x1e;
	pRcut->View_r[2] = pRcut->View_r[2] + (pMx->t[2] - pRcut->View_r[2]) / 0x1e;
	View_y = pRcut->View_r[1] + 300;
	pRcut->View_r[1] = pRcut->View_r[1] + (pMx->t[1] - View_y) / 5;

	Set_view(pRcut->View_p, pRcut->View_r);
	SetGeomScreen(0xd0);
	pWs = &GsWSMATRIX;
	gte_SetRotMatrix((MATRIX *)&GsWSMATRIX);
	gte_SetTransMatrix((MATRIX *)pWs);
}
