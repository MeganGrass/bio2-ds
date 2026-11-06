/*
 * GAME.C - Main game loop and per-frame game control
 * Resident Evil 2 (SLUS-00748) decompilation
 * Source: D:\Bio2\prog\GAME.C
 */
#include "TYPES.H"
#include "CONFIG.H"
#include <LIBGPU.H>
#include <LIBGS.H>
#include <LIBGTE.H>
#include "GAME.h"
#include "JOINT.H"
#include "DOOR.H"
#include "EM_SUB.H"
#include "ESP.H"
#include "ESP_R.H"
#include "LINE_SCR.H"
#include "MAIN.H"
#include "MD_SUB.H"
#include "MOJIDISP.H"
#include "MONITOR.H"
#include "OBA.H"
#include "OM.H"
#include "PAD.H"
#include "PC_SYS.H"
#include "PLAYER.H"
#include "PSP.H"
#include "ROOM.H"
#include "SCA.H"
#include "SCE0.H"
#include "SCE_AT.H"
#include "SND.H"
#include "STAGE6.H"
#include "STATUS.H"
#include "ST_SUB00.H"
#include "SUB.H"
#include "TRANS.H"
#include "TITLE.H"
#include "flag.h"

/* Print14 takes a format and its arguments as consecutive words after pPtr (DS 0x8002fa28 forwards &pPtr to Print_main). */
typedef long (*PRINT14_VA)(ULONG x, ULONG y, ULONG c, ULONG p, UCHAR *pPtr, ...);

/* Value passed as the last Print14 word of the running countdown display, indexed by the colour step (DS 0x8009d9e8).
 * DS keeps it in .data, not .rdata: no const. */
static signed char Timer_col_tbl[9] = { 0, 3, 6, 1, 4, 7, 2, 5, 9 };

/* DS 0x80025794 (Game_loop) */
VOID Game_loop(VOID) {
	register tagGLOBAL *pG = &G;
	static INT Stop_bak;		/* DS 0x800c3a88 */
	static ULONG Status_bak;	/* DS 0x800c3a8c: Status_flg of the previous frame */
	register SHORT Time_cnt;
	register SHORT Col;

	Title_game_init();
	Task_sleep(1);
	Time_cnt = 0;
	G.Stop_flg = 0;
	Stop_bak = 0;
	Col = 8;
	if (!(G.System_flg & SYS_EX_BATTLE)) goto first;
	if (!Flg_ck(G.SaveData.Common_flg, 0xfe)) {
		Task_execute(1, (VOID *)Stage6_main_ptr);
		Flg_on(G.SaveData.Common_flg, 0xfe);
	}
	goto first;
	do {
		*(ULONG *)&Game.Move_flg = 0;
		if (Main.Padoff_stop_flg[0][0]) goto trans;
		if (G.System_flg & SYS_TIMER_EXPIRED) {
			if (++Time_cnt == 16) {
				Task_lexecute(1, 2);
				Moji.Mess_flg = 0;
				Time_cnt = -30000;
			}
			goto trans;
		}
		if (G.System_flg & SYS_DEMO_MODE) {
			if (!Game.Doordemo_flg && pG->Pdemo_cnt > demo_tbl0.Pdemo_cnt) {
				pG->SaveData.Key_idx = Key_idx_last_2;
				G.Stop_flg |= 0xff000000;
				if (Main.Padoff_stop_flg[1][1])
					Fade_set(0x200, 0x800, 7, 1);
				else
					Fade_set(0x200, 0x200, 7, 1);
				Game.Doordemo_flg = 2;
			}
		}
		switch (Game.Doordemo_flg) {
		case 1:
			if (Moji.Mess_flg & 0x80) break;
			if (!Fade_status(0)) break;
			G.Stop_flg |= 0xff000000;
			if (!(G.Status_flg & STAT_STATUS_SCREEN) && !(G.System_flg & SYS_SAVE_GAME)) {
				if (G.System_flg & SYS_EX_BATTLE) {
					if (*(UCHAR *)&pG->SaveData.Item_flg[7] == 0xff)
						Flg_on(pG->SaveData.Zapping_flg, 0x3f);
					if ((G.System_flg & SYS_EX_BATTLE) && Flg_ck(pG->SaveData.Zapping_flg, 0x3f))
						goto ex_door;
				}
				G.System_flg |= SYS_FADE_OUT;
				Bg_set_mode(1, 0);
ex_door:
				pG->Stop_flg = 0;
				Stop_bak = 0;
				G.System_flg |= SYS_DOOR_INIT;
				Set_door();
				goto fade_in;
			}
			Fade_set(0x200, 0x1800, 7, 1);
			Game.Doordemo_flg = 2;
		case 2:
			if (!Fade_status(0)) break;
			Fade_set(0x200, 0, 7, 1);
			Fade_adjust(0, 0x7fff, 0xffffff, (RECT *)NULL);
			Task_sleep(2);
			if ((G.System_flg & SYS_DEMO_MODE) && pG->Pdemo_cnt > demo_tbl0.Pdemo_cnt) {
				Snd_key_off_all();
				goto exit_loop;
			}
			pG->Stop_flg = 0;
			Stop_bak = 0;
			G.System_flg |= SYS_DOOR_INIT;
			if (G.Status_flg & STAT_STATUS_SCREEN) {
				if (G.System_flg & SYS_CONFIG) {
					G.System_flg &= ~SYS_CONFIG;
					Task_lexecute(1, 4);
					Task_sleep(1);
					Pl_set_packet();
				} else {
					Task_execute(1, Status);
					Task_sleep(1);
				}
				Stop_bak = *(ULONG *)&Game.Stop_bak;
				*(ULONG *)&Game.Stop_bak = 0;
				G.Status_flg &= ~STAT_PL_BUSY;
				G.Status_flg &= ~STAT_STATUS_SCREEN;
			} else if (G.System_flg & SYS_SAVE_GAME) {
				G.System_flg &= ~SYS_SAVE_GAME;
				Task_lexecute(1, 1);
				Stop_bak = *(ULONG *)&Game.Stop_bak;
				*(ULONG *)&Game.Stop_bak = 0;
				Task_sleep(1);
				G.System_flg &= ~SYS_CARD_LOAD;
				Pl_set_packet();
				Game.Doordemo_flg = 3; goto first;
			}
			Task_sleep(1);
			Game.Doordemo_flg = 3;
		case 3:
first:
			pG->pEm = (ENEMY_WORK *)&pG->Player;
			*(LONG *)&pG->Player.Routine_0 = 0;
			Player_move((ENEMY_WORK *)&pG->Player);
fade_in:
			Stop_bak |= pG->Stop_flg;
			G.System_flg &= ~SYS_DOOR_INIT;
			G.Stop_flg |= 0xef000000;
			Fade_set(0x200, -0x1800, 7, 1);
			if ((G.System_flg & SYS_TIMER) && *(ULONG *)&pG->SaveData.Stage_no == 0x1c0000) {
				if (Time_cnt == 0) {
					pG->SaveData.Count_down_timer--;
					Time_cnt = 29;
				} else
					Time_cnt--;
				Col = Time_cnt;
			}
			Game.Doordemo_flg = 5;
			break;
		case 4:
			Game.Doordemo_flg = 5;
			G.Stop_flg |= 0xff000000;
			break;
		case 5:
			if (!Fade_status(0)) {
				Game.Doordemo_flg = 0;
				pG->Stop_flg = Stop_bak;
			}
			break;
		case 6:
			while (Game.Doordemo_flg == 6) Task_sleep(1);
			break;
		case 7:
			Task_execute(1, Windows);
			Game.Doordemo_flg = 0;
			goto loop_end;
		}
		if (G.Status_flg & 0x1000000) goto ev_check;
		if (G.Status_flg & STAT_TIMER) {
			register ULONG Flg = 1;
			if (G.System_flg & SYS_TIMER) {
				if (Time_cnt >= 30 || !(Status_bak & STAT_TIMER)) {
					Time_cnt = 0;
					Col = 0;
					pG->SaveData.Count_down_timer++;
				}
				/* Print14 words are passed on the stack as in DS (see PRINT14_VA) */
				((PRINT14_VA)Print14)(0x68, 0x20, 0, 2, (UCHAR *)"%2d^%d%d=%d%d", (SHORT)(pG->SaveData.Count_down_timer / 60), (SHORT)((pG->SaveData.Count_down_timer % 60) / 10), (SHORT)((pG->SaveData.Count_down_timer % 60) % 10), (SHORT)(Time_cnt / 3), Timer_col_tbl[(SHORT)(Col % 9)]);
				if (pG->SaveData.Count_down_timer == 5999 && Time_cnt == 27) goto col_reset;
				if (!Game.Doordemo_flg && Fade_status(0) && *(ULONG *)&pG->SaveData.Stage_no != 0x1c0000)
					Col = ++Time_cnt;
				goto normal;
			}
			if (Time_cnt >= 30 || !(Status_bak & STAT_TIMER)) {
				Time_cnt = 0;
				Col = 8;
				pG->SaveData.Count_down_timer--;
			}
			if (pG->SaveData.Count_down_timer < 60) Flg = 2;
			if (pG->SaveData.Count_down_timer >= 0) {
				((PRINT14_VA)Print14)(0x68, 0x20, Flg, 2, (UCHAR *)"%2d^%d%d=%d%d", (SHORT)(pG->SaveData.Count_down_timer / 60), (SHORT)((pG->SaveData.Count_down_timer % 60) / 10), (SHORT)((pG->SaveData.Count_down_timer % 60) % 10), 9 - (SHORT)(Time_cnt / 3), Col);
			} else {
				Print14(0x68, 0x20, 2, 0, (UCHAR *)" 0^00=00");
			}
			if (pG->SaveData.Count_down_timer < 0) {
				if (!Game.Doordemo_flg && Fade_status(0) && !Task_status(1)) {
					G.Status_flg &= ~STAT_TIMER;
					Time_cnt = 0;
					G.System_flg |= SYS_TIMER_EXPIRED;
					Col = 0;
				}
				goto trans;
			}
			if (!Game.Doordemo_flg && Fade_status(0)) {
				Time_cnt++;
				if ((Col -= 3) <= 0)
col_reset:
					Col = 8;
			}
		}
normal:
		Status_bak = pG->Status_flg;
		if (pG->Front_func) ((CODE_PTR)(pG->Front_func))();
		if (!(G.Status_flg & STAT_CAM_LOCK)) Cut_check(0);
		Sce_scheduler();
		if (!Task_status(1)) {
			if (pG->SaveData.Cut_no == pG->Next_cut_no && !Main.Bg_chg_flg && !Game.Doordemo_flg && !(G.Status_flg & STAT_PL_BUSY) && !(G.Stop_flg & 0x1000000) && !pG->Player.Damage_cnt && !(G.System_flg & (SYS_GAME_OVER | 0x200))) {
				if ((G.Padd1_trg & 0x100) && !(G.Status_flg & STAT_STATUS_SCREEN)) {
					G.System_flg |= SYS_CONFIG;
					G.Status_flg |= STAT_STATUS_SCREEN;
				}
				if ((G.Key_trg & 0x4000) && !(G.Status_flg & STAT_CINESCO)) G.Status_flg |= STAT_STATUS_SCREEN;
				if (G.Status_flg & STAT_STATUS_SCREEN) {
					G.Status_flg |= STAT_PL_BUSY;
					Game.Doordemo_flg = 1;
					Game.Stop_bak = pG->Stop_flg;
					G.Stop_flg |= 0xff000000;
					if (St.St_type != 2) {
						Snd_se_stad(0x4060000, (VECTOR *)NULL);
					}
					goto trans;
				}
			}
		}
		{
			register ENEMY_WORK *pEm, **ppEm;
			register LONG x, z;
			register ENEMY_WORK *pPl;

			SetSpadStack();
			*(ULONG *)&Game.Move_flg |= 1;
			pPl = (ENEMY_WORK *)&pG->Player;
			pG->Room_enemy_flg &= 0xff;
			for (ppEm = &pG->pEnemy[1]; ppEm != pG->ppEnemy_end; ppEm++) {
				pG->pEm = pEm = *ppEm;
				if ((pEm->Be_flg & 1) && !(pEm->Type & 0x8000)) {
					x = pEm->Pos_x - pPl->Pos_x;
					z = pEm->Pos_z - pPl->Pos_z;
					pEm->L_pl = SquareRoot0(x * x + z * z);
					((CODE_PTR)pG->Em_move_tbl[pEm->Id - 0x10])(pEm);
				}
			}
			pG->pEm = pEm = (ENEMY_WORK *)&pG->Player;
			if (!(pG->Player.Type & 0x8000)) {
				static VECTOR V;	/* DS 0x800c3a90 */
				Player_move(pEm);
				Oba_ck_em2(pEm);
				Sca_ck_em(pEm, 0x8000);
				Set_front_pos(pEm);
				V.vx = pG->Player.Fpos_x;
				V.vz = pG->Player.Fpos_z;
				pG->Player.Sca_info |= Sca_ck_hit(&V, 0x1c2, 1 << pG->Player.nFloor, 0x8000) << 16;
			}
		}
		Om_move();
		Sce_at();
		if (pG->Back_func) ((CODE_PTR)(pG->Back_func))();
		ResetSpadStack();
ev_check:
		if ((G.System_flg & SYS_GAME_OVER) && !Task_status(1) && !Main.Bg_chg_flg && G.SaveData.Cut_no == G.Next_cut_no) {
			Task_lexecute(1, 2);
			G.System_flg &= ~SYS_GAME_OVER;
		}
trans:
		if (G.Status_flg & STAT_MIRROR_MATRIX) {
			Mirror_matrix_set();
		}
		if (!(G.System_flg & SYS_PSP_TRANS)) Psp_trans();
		SetSpadStack();
		if (Game.Plight_flg & 1) Gun_light_set();
		{
			register ENEMY_WORK *pEm, **ppEm;
			for (ppEm = &pG->pEnemy[0]; ppEm != pG->ppEnemy_end; ppEm++) {
				pG->pEm = pEm = *ppEm;
				if (pEm->Be_flg & 1) {
					register KAGE_WORK *pKage = (KAGE_WORK *)pEm->pKage_work;
					if (pEm == (ENEMY_WORK *)&pG->Player) {
						static VECTOR Kpos;	/* DS 0x800c3aa0 */
						static SVECTOR Kofs;	/* DS 0x800c3ab0 */
						Kofs.vx = pG->Player.Kage_ofs;
						Kofs.vz = 0;
						Rot_vector(pG->Player.Cdir_y, &Kofs, &Kofs);
						Kpos.vx = pKage->pPos->vx + Kofs.vx;
						Kpos.vy = pKage->pPos->vy;
						Kpos.vz = pKage->pPos->vz + Kofs.vz;
						pG->Player.Ground = (SHORT)Sca_get_ground(&Kpos, 0, (UINT)pG->Player.Sc_id << 8, 0);
					} else {
						pEm->Ground = (SHORT)Sca_get_ground(pKage->pPos, 0, (UINT)pEm->Sc_id << 8, 0);
					}
					if (pEm->pTbefore_func) ((CODE_PTR)(pEm->pTbefore_func))(pEm);
					Joint_trans2(pEm, pEm->pSin_parts_ptr, pEm->Be_flg, (VECTOR *)&pEm->Pos_x);
					if (G.Status_flg & STAT_MIRROR_MATRIX) {
						Mirror_trans(pEm);
					}
					MulKage(pKage, pEm->Ground, pEm->Cdir_y, (pEm->Be_flg & 0x400) >> 9);
					if (pEm->pTafter_func) ((CODE_PTR)(pEm->pTafter_func))(pEm);
					pEm->Old_x = pEm->Pos_x;
					pEm->Old_y = pEm->Pos_y;
					pEm->Old_z = pEm->Pos_z;
					pEm->Old_x2 = pEm->Atd[0].X;
					pEm->Old_y2 = pEm->Atd[0].Y;
					pEm->Old_z2 = pEm->Atd[0].Z;
				}
			}
		}
		if (Game.Plight_flg) Gun_light_reset();
		Kage_work_sort();
		Kage_work9_sort();
		Om_trans();
		if (*(ULONG *)&Game.Move_flg) Esp_move();
		Prim_trans();
		Scr_effect();
		ResetSpadStack();
loop_end:
		if (G.System_flg & SYS_ENDING) Bg_set_mode(2, 0);
		Task_sleep(1);
		if (G.System_flg & SYS_ENDING) Task_lchain(6);
	} while (G.System_flg & SYS_IN_GAME);
	if (!(G.System_flg & SYS_TIMER) && !(G.Status_flg & STAT_SCENARIO_B) && (G.System_flg & 0x20080) == 0x20000 && !Flg_ck(pG->SaveData.Common_flg, 6) && !pG->SaveData.Save_cnt)
		G.System_flg |= 0x80;
exit_loop:
	Pad_vib_init();
	Bg_set_mode(2, 0);
	if ((G.System_flg & SYS_DEMO_MODE) && !Main.Padoff_stop_flg[1][1]) {
		Init_global();
		Main.Padoff_stop_flg[0][1] = 0;
		G.System_flg |= SYS_INTRO_PENDING;
		Task_execute(1, Game_pad_wait_task);
	} else {
		Main.Padoff_stop_flg[1][1] = 1;
		Init_global();
	}
	Task_lchain(0);
}

/* DS 0x80026b2c (Game_pad_wait_task) */
/* STRICT */
VOID Game_pad_wait_task(VOID) {
	/* park until the pad-off stop flag is set, then clear it and end this task */
	while (Main.Padoff_stop_flg[0][1] == 0) {
		Task_sleep(1);
	}
	Main.Padoff_stop_flg[0][1] = 0;
	Task_exit();
}

/* DS 0x80026b7c (Set_door) */
VOID Set_door(VOID) {
	tagGLOBAL *pG;	/* DS holds &G in a register for the first block */

	Pad_vib_init();
	pG = &G;
	if (G.System_flg & SYS_EX_BATTLE)
		Bgm_unlock_ck();
	G.System_flg |= SYS_DOOR_PROCESS;
	if (!(G.System_flg & SYS_EX_BATTLE) || !Flg_ck(pG->SaveData.Zapping_flg, 0x3f)) {
		Bg_set_mode(2, 0);
		Task_execute(1, Door_main);
		Task_sleep(1);
		Door_snd_trans();
		Task_sleep(1);
	} else {
		Door_exb_work.rno = 0;
		G.Next_cut_no = G.SaveData.Cut_no;
		Task_execute(1, Door_main_ex);
		while (G.System_flg & SYS_DOOR_PROCESS) {
			if (Door_exb_work.rno == 4) break;
			Task_sleep(1);
		}
	}
	G.Player.Pos_x = G.Player.Sca_old_x = G.Player.Old_x = G.pSce_aot_on->Next_pos_x;
	G.Player.Pos_y = G.Player.Old_y = G.pSce_aot_on->Next_pos_y;
	G.Player.Pos_z = G.Player.Sca_old_z = G.Player.Old_z = G.pSce_aot_on->Next_pos_z;
	G.Player.Cdir_y = G.pSce_aot_on->Next_cdir_y;
	G.Player.nFloor = G.pSce_aot_on->Next_nfloor;
	G.Player.Ground = -(G.Player.nFloor * 1800);
	G.SaveData.Cut_no = G.Next_cut_no = G.pSce_aot_on->Next_cut;
	G.SaveData.Room_no_old = G.SaveData.Room_no + (G.SaveData.Stage_no + 1) * 256;
	G.SaveData.Room_no = G.pSce_aot_on->Next_room;
	if (G.SaveData.Stage_no != G.pSce_aot_on->Next_stage % 9) {
		G.SaveData.Stage_no = G.pSce_aot_on->Next_stage % 9;
		Set_stage();
	}
	while (G.Status_flg & STAT_DOOR_LOAD) {
		Task_sleep(1);
	}
	Snd_bgm_ck();
	Kage_work_init();
	Kage_work9_init();
	Set_room();
	while (G.System_flg & SYS_DOOR_PROCESS) {
		Task_sleep(1);
	}
	Bg_set_mode(0, 0);
	Cut_check(1);
	Main.Bg_chg_flg = 1;
	Task_sleep(1);
	if (G.Status_flg & STAT_DOOR_BG_CLEAR) {
		Bg_set_mode(2, 0);
		G.Status_flg &= ~STAT_DOOR_BG_CLEAR;
	}
}

/* DS 0x80026ed8 (Gun_light_set) */
/* STRICT */
VOID Gun_light_set(VOID) {
	LIGHT_CUT_DATA * pLight;	/* reg 17 - 40 bytes */
	SVECTOR * pV;

	pLight = G.pRoom->pLight + G.SaveData.Cut_no;
	Memcpy(Game.Plight_bak, pLight, 0x28);
	pLight->Mode[2] = 0;
	pLight->L[2] = 1;
	pV = ESP_PM_TMP;
	pV->vx = 0x4b0;		/* DS stores the 16-bit value (0xb0 | 4 << 8) in one sh */
	ESP_PM_TMP->vz = 0;
	Rot_vector(G.Player.Cdir_y, pV, pV);
	Game.Plight_pos.vy = -0x960;
	Game.Plight_col[0] = 0xff;
	Game.Plight_col[1] = 0xe6;
	Game.Plight_col[2] = 0xa0;
	Game.Plight_pos.vx = G.Player.Pos_x + pV->vx;
	Game.Plight_pos.vz = G.Player.Pos_z + ESP_PM_TMP->vz;
	switch (Game.Plight_cnt) {	/* DS tests 0, then 1, then leaves */
	case 0:
		if (pLight->Col[2][0] < 0xff) {	/* DS: sltiu 0xff */
			pLight->Col[2][0] = 0xff;
		}
		if (pLight->Col[2][1] < Game.Plight_col[1]) {
			pLight->Col[2][1] = Game.Plight_col[1];
		}
		if (pLight->Col[2][2] < Game.Plight_col[2]) {
			pLight->Col[2][2] = Game.Plight_col[2];
		}
		Game.Plight_cnt++;
		break;
	case 1:
		{
			UCHAR Col_lvl = 0x7f;	/* Col[2][0] is raised to this level when lower */
			if (pLight->Col[2][0] < Col_lvl) {
				pLight->Col[2][0] = Col_lvl;
			}
		}
		if (pLight->Col[2][1] < Game.Plight_col[1] >> 1) {
			pLight->Col[2][1] = Game.Plight_col[1] >> 1;
		}
		if (pLight->Col[2][2] < Game.Plight_col[2] >> 1) {
			pLight->Col[2][2] = Game.Plight_col[2] >> 1;
		}
		Game.Plight_cnt++;
		break;
	}
	pLight->Pos[2][0] = Game.Plight_pos.vx;
	pLight->Pos[2][1] = Game.Plight_pos.vy;
	pLight->Pos[2][2] = Game.Plight_pos.vz;
	pLight->L[2] = 6000;
}

/* DS 0x800270ec (Gun_light_reset) */
/* STRICT */
VOID Gun_light_reset(VOID) {
	/* restore the 0x28-byte light cut saved in Plight_bak into the current cut's slot; the active-light
	 * counters are cleared only when more than one light was used */
	Memcpy(&G.pRoom->pLight[G.SaveData.Cut_no], Game.Plight_bak, 0x28);
	if (Game.Plight_cnt >= 2) {
		Game.Plight_flg = 0;
		Game.Plight_cnt = 0;
	}
}

/* DS 0x800df348 (Game) */
tagGAME Game;

/* DS 0x800df390 (demo_tbl0) */
PDEMO demo_tbl0;

/* DS 0x800dfad6 (Key_idx_last_2) */
UCHAR Key_idx_last_2;
