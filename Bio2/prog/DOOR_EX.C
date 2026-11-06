/*
 * DOOR_EX.C - Extreme Battle door sequence
 * Resident Evil 2 (SLUS-00748) decompilation
 * Source: D:\Bio2\prog\DOOR_EX.C
 *
 * "Ex" in these names refers to Extreme Battle, the bonus mode unlocked by completing the game.
 * Set_door (GAME.C) starts Door_main_ex instead of Door_main when SYS_EX_BATTLE is set and
 * flag 0x3f of Zapping_flg is set.
 * DS links this code as its own object between MOVIE and OBA: Door_main_ex and the twelve
 * Door_proc_ex_* functions (0x800335c0-0x80034ba8), with its .rdata (0x80010af8-0x80010b17),
 * .data (0x800a23c0-0x800a2443) and static .bss (0x800c3ac0-0x800c3af7) at the same link
 * position in each section. The beta has none of this code, so the file name is a project choice.
 * Addresses in the comments are DS addresses from Ghidra.
 */

#include "TYPES.H"
#include "ROOM.H"
#include <ASM.H>
#include <INLINE_C.H>
#include <LIBCD.H>
#include <LIBETC.H>
#include <LIBGPU.H>
#include <LIBGS.H>
#include <LIBGTE.H>
#include <LIBSND.H>
#include <LIBSPU.H>
#include <STDLIB.H>
#include <STRINGS.H>
#include "DOOR.H"
#include "CD.H"
#include "EM_SUB.H"
#include "ESP_R.H"
#include "JOINT.H"
#include "MAIN.H"
#include "MD_SUB.H"
#include "MOJIDISP.H"
#include "MONITOR.H"
#include "OMA.H"
#include "SCE0.H"
#include "SCE1.H"
#include "SND.H"
#include "STATUS.H"
#include "SUB.H"
#include "CONFIG.H"
#include "GAME.H"
#include "FILECODE.H"
#include "flag.h"
#include "DIVCHK.H"

/* DS 0x80190000 (Door_ex_data): the clear-screen file buffer. DS has no pointer variable for it; the users pass the
 * address as a constant. */

/* DS 0x800a23c0-0x800a242b (Door_ex_mess): the four packed result-screen messages, see DOOR_EX_MESS in DOOR.H */
DOOR_EX_MESS Door_ex_mess = {
	/* Time: DS 0x800a23c0 (Door_ex_mess0) */
	{
		0x1F, 0x28, 0x21, 0x1D, 0x2E, 0x00, 0x30, 0x25, 0x29, 0x21, 0x00, 0x0C, 0x0C, 0x16, 0x0C, 0x0C,
		0x16, 0x0C, 0x0C, 0xFE, 0x00
	},
	/* Push: DS 0x800a23d5 (Door_ex_mess_push) */
	{
		0x2C, 0x2E, 0x21, 0x2F, 0x2F, 0x00, 0x1D, 0x2A, 0x35, 0x00, 0x1E, 0x31, 0x30, 0x30, 0x2B, 0x2A,
		0xFE, 0x00
	},
	/* Line1a: DS 0x800a23e7 (Door_ex_mess1a) */
	{
		0x22, 0x45, 0x43, 0x44, 0x50, 0x00, 0x50, 0x4B, 0x00, 0x50, 0x44, 0x41, 0x00, 0x4C, 0x4B, 0x48,
		0x45, 0x3F, 0x41, 0x00, 0x4C, 0x4E, 0x41, 0x3F, 0x45, 0x4A, 0x3F, 0x50, 0x1A, 0xFE, 0x00
	},
	/* Line1b: DS 0x800a2406 (Door_ex_mess1b) */
	{
		0x2B, 0x3E, 0x50, 0x3D, 0x45, 0x4A, 0x00, 0x50, 0x44, 0x41, 0x00, 0x10, 0x00, 0x4F, 0x4C, 0x41,
		0x3F, 0x45, 0x3D, 0x48, 0x00, 0x3E, 0x4B, 0x49, 0x3E, 0x4F, 0x1A, 0xFE, 0x00, 0x00, 0x00, 0x00,
		0x15, 0x00, 0x27, 0x00, 0x46, 0x00
	}
};

/* DS 0x800a242c (pDoor_proc_tbl_ex) */
static DOOR_PROC pDoor_proc_tbl_ex[6] = {
	Door_proc_ex_init,
	Door_proc_ex_move,
	Door_proc_ex_end,
	Door_proc_ex_xa_wait,
	Door_proc_ex_result,
	NULL
};


/* DS 0x800c3ac0 (Door_ex_buf0): result text being revealed. Static: DS keeps it and Door_ex_buf1 in this
 * object's own .bss (0x800c3ac0-0x800c3af7). */
static UCHAR Door_ex_buf0[0x18];

/* DS 0x800c3ad8 (Door_ex_buf1): result text being revealed */
static UCHAR Door_ex_buf1[0x20];

/* ================================================================== */
/* Extreme Battle door sequence: clear time, clear logo and result     */
/* ================================================================== */

/* DS 0x800dcbe0-0x800dcc2b (Door_ex_state; named Door_exb_work here): state of the clear sequence, 0x4c bytes, see DOOR_EX_WORK in DOOR.H. Zero at start, so DS keeps
 * it in .bss; one common object as in DS (the fields are reached absolutely through its symbol). */
DOOR_EX_WORK Door_exb_work;

/* DS 0x800dcc50 (Ex_battle_cam1): zero at start; DS keeps it in .bss, not .data */
VCUT Ex_battle_cam1;

/* "clear" logo sprite and its zoom, one 0x2c byte object */
typedef struct {
	POLY_FT4 Ft4;                   /* 000  sprite                 */
	SHORT    Dx;                    /* 028  zoom (x)               */
	SHORT    Dy;                    /* 02a  zoom (y)               */
} DOOR_EX_LOGO;
/* DS 0x800dcc78 (Door_ex_mark_state) */
DOOR_EX_LOGO Door_ex_mark_state;

/* DS 0x800ead80 and 0x800ead88 (Door_line0, Door_line1): the two result text lines, two separate objects.
 * Declared without a size first: DS addresses them through full address registers, not gp-relative. */
extern DOOR_EX_LINE Door_line0[];
extern DOOR_EX_LINE Door_line1[];
/* DS 0x800ead80 (Door_line0) */
DOOR_EX_LINE        Door_line0[1];
/* DS 0x800ead88 (Door_line1) */
DOOR_EX_LINE        Door_line1[1];

/* ------------------------------------------------------------------ */
/* Door_main_ex                                                  800335c0 */
/* Extreme Battle door sequence driver: walks pDoor_proc_tbl_ex        */
/* until a NULL entry and then exits the task.                          */
/* ------------------------------------------------------------------ */
/* DS 0x800335c0 (Door_main_ex) */
/* STRICT */
void Door_main_ex(void)
{
	while (pDoor_proc_tbl_ex[Door_exb_work.rno] != NULL) {
		(*pDoor_proc_tbl_ex[Door_exb_work.rno])();
		Door_exb_work.rno++;
	}
	Task_exit();
}

/* ------------------------------------------------------------------ */
/* Door_proc_ex_init                                             80033674 */
/* Phase 0: records the clear time, starts the player's end motion,    */
/* loads the clear logo / sound data (scenario clear only) and sets up */
/* the cinematic camera and light.                                      */
/* ------------------------------------------------------------------ */
/* DS 0x80033674 (Door_proc_ex_init) */
/* CODEGEN: Same Door_ex init as DS: flag, count, clear-time and logo fields are written at the same DS addresses 0x800dcc1c to 0x800dcca0, the rcut and TIM strings match, and the G stores and li constants are reordered. */
void Door_proc_ex_init(void)
{
	ENEMY_WORK *pEm;
	DOOR_EX_WORK *pEx;
	UCHAR       Stage_no;

	/* DS passes the CD load addresses 0x80198000 (Bg_img_buf value) and 0x80190000 (Door_ex_data value)
	   as lui/ori constants, not through the pointer variables. */
	pEx = &Door_exb_work;
	pEx->flg = 0;
	pEx->clear_time = (G.SaveData.Game_play_time - G.SaveData.Front_play_time) + VSync(-1) - G.Game_time_offset;
	G.pEm = pEm = G.pEnemy[0];

	if ((UCHAR)G.SaveData.Item_flg[7] == 0xff) {
		/* zapping hand-over: no clear screen, just the exit motion */
		pEx->flg |= 0x40;
		*(UINT *)&pEm->Move_no = 0x70001;		/* Move_no 1, Move_cnt 0, Hokan_flg 7, Mplay_flg 0 */
		Joint_move(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr, 0x200);
		pEx->cnt = pEx->cnt_max = 0x78;
		*(ULONG *)&G.ExData[60] = G.SaveData.ExData3[0x16] = pEx->clear_time / 60 * 60;
	} else {
		Snd_bgm_fade_ON(90, 0x10);
		if ((pEx->flg = (G.SaveData.Stage_no != 5))) {
			*(ULONG *)&G.ExData[56] = G.SaveData.ExData3[0x15] = pEx->clear_time / 60 * 60;
			Cd_read(CLEAR1_PIX, (ULONG *)0x80198000, 0, (UCHAR *)"clear1.tim");
		} else {
			*(ULONG *)&G.ExData[52] = G.SaveData.ExData3[0x14] = pEx->clear_time / 60 * 60;
			Cd_read(CLEAR2_PIX, (ULONG *)0x80198000, 0, (UCHAR *)"clear2.tim");
		}
		*(UINT *)&pEm->Move_no = 0x2;		/* Move_no 2, Move_cnt 0, Hokan_flg 0, Mplay_flg 0 */
		Joint_move(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr, 0x100);

		Cd_read(STG_NXT, (ULONG *)0x80190000, 0, (UCHAR *)StgNxt);
		Door_proc_ex_snd_load();

		Stage_no = G.SaveData.Stage_no;
		G.SaveData.Stage_no = 7;
		Xa_play(0, 0);
		/* retail stores Ctpage (low byte) and Cclut (high byte) as one halfword */
		*(USHORT *)&G.Ctpage = 0x1f15;
		G.SaveData.Stage_no = Stage_no;
		Mapping_tim((ULONG *)0x80190000);

		SetPolyFT4(&Door_ex_mark_state.Ft4);
		Door_ex_mark_state.Ft4.u0 = 0;
		Door_ex_mark_state.Ft4.v0 = 0;
		Door_ex_mark_state.Ft4.u1 = 0xd4;
		Door_ex_mark_state.Ft4.v2 = 0x28;
		Door_ex_mark_state.Ft4.v3 = 0x28;
		Door_ex_mark_state.Ft4.tpage = 0x95;
		Door_ex_mark_state.Ft4.clut  = 0x7fc0;
		Door_ex_mark_state.Dx = 0x36;
		Door_ex_mark_state.Ft4.v1 = 0;
		Door_ex_mark_state.Ft4.u2 = 0;
		Door_ex_mark_state.Ft4.u3 = 0xd4;
		*(ULONG *)&Door_ex_mark_state.Ft4.r0 = 0x2e808080;	/* r0, g0, b0, code as one word store */
		pEx->cnt = pEx->cnt_max = 0x3c;
	}

	Door_proc_ex_rcut();
	Door_proc_ex_vcut();
	Door_proc_ex_Set_View();
	Door_proc_ex_lit();
	Bg_set_mode(1, 0);
}

/* DS 0x80010b10 (StgNxt): .rdata, defined after Door_proc_ex_init so it follows the "clear1.tim" and "clear2.tim"
 * literals of that function, as in DS */
const UCHAR StgNxt[8] = "stg.nxt";

/* ------------------------------------------------------------------ */
/* Door_proc_ex_move                                             800339a4 */
/* Phase 1: plays the exit motion while the camera orbits, fading in.  */
/* ------------------------------------------------------------------ */
/* DS 0x800339a4 (Door_proc_ex_move) */
/* STRICT */
void Door_proc_ex_move(void)
{
	register ENEMY_WORK *pEm;
	DOOR_EX_WORK *pEx = &Door_exb_work;

	pEm   = G.pEnemy[0];
	G.pEm = pEm;

	/* DS works from the base register pEx (flg at +0x3f, cnt at +0x3c); only the decrement at the loop end is a plain global store. */
	{
		while (pEx->cnt != 0) {
			if ((pEx->flg & 0x40) != 0) {
				Joint_move(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr, 0x200);
			} else {
				if (pEx->cnt == 10) {
					*(UINT *)&pEm->Move_no = 0x70001;		/* Move_no 1, Move_cnt 0, Hokan_flg 7, Mplay_flg 0 (DS: one sw at +0x14c) */
					Joint_move(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr, 0x200);
				}
				if (pEx->cnt < 10) {
					Joint_move(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr, 0x200);
				} else {
					Joint_move(pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr, 0x100);
				}
			}

			Fade_set(0x200, 0, 6, 1);
			Fade_adjust(0, 0x400, 0xffffff, NULL);
			Fade_set(0x203, 0, 7, 3);
			Fade_adjust(3, 0x400, 0xffffff, NULL);
			Door_proc_ex_Set_View();

			if (pEm->pTbefore_func != NULL) {
				(*(EM_TRANS_FUNC)pEm->pTbefore_func)(pEm);
			}
			Joint_trans2(pEm, pEm->pSin_parts_ptr, pEm->Be_flg, (VECTOR *)&pEm->Pos_x);
			if (pEm->pTafter_func != NULL) {
				(*(EM_TRANS_FUNC)pEm->pTafter_func)(pEm);
			}
			Task_sleep(1);
			Door_exb_work.cnt--;	/* plain-global decrement: DS hoists &Door_ex_state.cnt into its own register for this store */
		}
	}
	pEx->cnt = 0x3c;
}

/* ------------------------------------------------------------------ */
/* Door_proc_ex_end                                              80033b58 */
/* Phase 2: holds the final pose and fades out. Scenario clear sets up */
/* the two result text lines; zapping jumps straight to the next stage.*/
/* ------------------------------------------------------------------ */
/* DS 0x80033b58 (Door_proc_ex_end) */
/* STRICT */
void Door_proc_ex_end(void)
{
	ENEMY_WORK *pEm;
	DOOR_EX_WORK *pEx = &Door_exb_work;
	pEm   = G.pEnemy[0];
	G.pEm = pEm;

	while (pEx->cnt != 0) {
		if (pEx->cnt == 0xf) {
			Fade_set(0x200, 0x800, 7, 3);
		}
		if (pEm->pTbefore_func != NULL) {
			(*(EM_TRANS_FUNC)pEm->pTbefore_func)(pEm);
		}
		Joint_trans2(pEm, pEm->pSin_parts_ptr, pEm->Be_flg, (VECTOR *)&pEm->Pos_x);
		if (pEm->pTafter_func != NULL) {
			(*(EM_TRANS_FUNC)pEm->pTafter_func)(pEm);
		}
		Task_sleep(1);
		pEx->cnt--;
	}

	if ((pEx->flg & 0x40) != 0) {
		Door_proc_ex_next_set();
		G.System_flg &= ~SYS_DOOR_PROCESS;
		Flg_off(G.SaveData.Zapping_flg, 0x3f);
		pEx->rno = 4;                          /* -> table[5] == NULL: exit */
		G.SaveData.Item_flg[7] ^= 0xff;
		Bg_set_mode(2, 0);
	} else {
		Door_line0[0].X   = 0x36;
		Door_line0[0].Y   = 0x5f;
		Door_line0[0].Cnt = 0x15;
		Door_line1[0].X   = 0x26;
		Door_line1[0].Y   = 0x7b;
		Door_line0[0].Idx = 0;
		Door_line1[0].Idx = 0;
		Door_line1[0].Cnt = 0x1f;
		Bg_set_mode(1, 0);
	}
	Fade_off(3);
}

/* ------------------------------------------------------------------ */
/* Door_proc_ex_xa_wait                                          80033d08 */
/* Phase 3: shows the zooming clear logo until the XA track ends.      */
/* ------------------------------------------------------------------ */
/* DS 0x80033d08 (Door_proc_ex_xa_wait) */
/* STRICT */
void Door_proc_ex_xa_wait(void)
{
	while ((G.Status_flg & STAT_XA_VOICE) != 0) {
		Door_proc_ex_ft4_trans(&Door_ex_mark_state.Ft4);
		Task_sleep(1);
	}
}

/* ------------------------------------------------------------------ */
/* Door_proc_ex_result                                           80033d60 */
/* Phase 4: types out the clear time and rank lines character by      */
/* character, then waits for a button press.                           */
/* ------------------------------------------------------------------ */
/* DS 0x80033d60 (Door_proc_ex_result) */
/* STRICT */
/* CODEGEN label removed: now STRICT (function pointer cast forces unsigned short arg, ori instruction) */
/*
 * extend), this call site with addiu (sign-extends to 0xffffff00); Fade_set stores Add via sh so only the
 * low 16 bits are ever read, so this is harmless, but the root cause is that MAIN.H declares Fade_set's
 * Add parameter SHORT where retail's own extern declares it unsigned short — a shared-header change,
 * not attempted here (every Fade_set caller across the tree would need re-verifying). */
void Door_proc_ex_result(void)
{
	register ULONG  Time;
	register UCHAR *pM;
	register SHORT  Wait;
	register SHORT  i;

	Wait = 0x10;
	/* Cnt is USHORT: Cnt - 1 is compared as an int (no 16-bit sign extension) */
	for (i = 0; i < Door_line0[0].Cnt - 1; i++) Door_ex_buf0[i] = 0;
	for (i = 0; i < Door_line1[0].Cnt - 1; i++) Door_ex_buf1[i] = 0;
	Door_ex_buf1[0] = 0xfe;
	Door_ex_buf0[0] = 0xfe;
	Time = Door_exb_work.clear_time;
	pM = Door_ex_mess.Time; /* pointer-local lever: every glyph store of the time block goes through pM, so CSE folds each to its own absolute address as DS does */
	if (Time > 0x14996c4) Time = 0x14996c4;		/* cap at 99:59:59 */
	pM[0x0c] = pM[0x0e] = pM[0x0f] = pM[0x11] = pM[0x12] = 0xc;
	pM[0x0b] = Time / 0x20f580 + 0xc;
	pM[0x0c] += Time / 0x34bc0 - Time / 0x20f580 * 10;
	pM[0x0e] = Time % 0x34bc0 / 36000 + 0xc;
	pM[0x0f] += Time % 0x34bc0 / 3600 - Time % 0x34bc0 / 36000 * 10;
	pM[0x11] = Time % 3600 / 600 + 0xc;
	pM[0x12] += Time % 3600 / 60 - Time % 3600 / 600 * 10;
	while (1) {
		Door_proc_ex_ft4_trans(&Door_ex_mark_state.Ft4);
		if (Door_line0[0].Cnt) {
			if (Wait == 0) {
				Door_ex_buf0[Door_line0[0].Idx] = Door_ex_mess.Time[Door_line0[0].Idx];
				if (Door_ex_buf0[Door_line0[0].Idx] == 0xfe) {
					Snd_se_stad(0x10000, 0);
					Wait = 6;
				} else {
					Door_ex_buf0[Door_line0[0].Idx + 1] = 0xfe;
					if (Door_ex_buf0[Door_line0[0].Idx] == 0) {
						Snd_se_stad(0x20000, 0);
						Wait = 5;
					} else {
						Snd_se_stad(0, 0);
						Wait = 4;
					}
				}
				Door_line0[0].Idx++;
				Door_line0[0].Cnt--;
			} else
				Wait--;
		} else {
			if (!(Door_exb_work.flg & 0x80)) {
				Bg_set_mode(0, 0);
				((void (*)(USHORT, USHORT, ULONG, ULONG))Fade_set)(0x203, 0xff00, 7, 3);	/* Add is USHORT in DS: ori a1,zero,0xff00 */
				Door_exb_work.flg |= 0x80;
			}
			if (Door_line1[0].Cnt) {
				if (Wait == 0) {
					if (Door_exb_work.flg & 0x1f)
						Door_ex_buf1[Door_line1[0].Idx] = Door_ex_mess.Line1b[Door_line1[0].Idx];
					else
						Door_ex_buf1[Door_line1[0].Idx] = Door_ex_mess.Line1a[Door_line1[0].Idx];
					if (Door_ex_buf1[Door_line1[0].Idx] == 0xfe) {
						Snd_se_stad(0x10000, 0);
						Wait = 6;
						Door_line1[0].Cnt = 1;
					} else {
						Door_ex_buf1[Door_line1[0].Idx + 1] = 0xfe;
						if (Door_ex_buf1[Door_line1[0].Idx] == 0) {
							Snd_se_stad(0x20000, 0);
							Wait = 5;
						} else {
							Snd_se_stad(0, 0);
							Wait = 4;
						}
					}
					Door_line1[0].Idx++;
					Door_line1[0].Cnt--;
				} else
					Wait--;
			}
		}
		Mess_print(Door_line0[0].X, Door_line0[0].Y, Door_ex_buf0, 0x4000);
		Mess_print(Door_line1[0].X, Door_line1[0].Y, Door_ex_buf1, 0x4000);
		if (!Door_line0[0].Cnt && !Door_line1[0].Cnt) {
			if (!(++Wait & 0x10))
				Mess_print(0x3e, 0xb9, Door_ex_mess.Push, 0x4000);
			if (G.Padd1_trg) {
				G.Game_time_offset = VSync(-1);
				G.SaveData.Front_play_time = G.SaveData.Game_play_time;
				break;
			}
		}
		Task_sleep(1);
	}
	G.System_flg &= ~SYS_DOOR_PROCESS;
	Flg_off(G.SaveData.Zapping_flg, 0x3f);
}


/* ------------------------------------------------------------------ */
/* Door_proc_ex_rcut                                             8003432c */
/* Copies the current room cut into Door_exb_work.rcut and computes the    */
/* orbit parameters for the clear cinematic.                            */
/* ------------------------------------------------------------------ */
/* DS 0x8003432c (Door_proc_ex_rcut) */
/* STRICT */
void Door_proc_ex_rcut(void)
{
	RCUT    *pRcut;
	PARTS_W *pParts;
	MATRIX *pWork;
	LONG     Cdir;
	LONG     View_py;
	LONG     View_ry;
	DOOR_EX_WORK *pEx;
	RCUT    *pCut;

	/* DS sets pEx first (the struct copy below stores through it) and loads View_py/View_ry only just before the sqrt,
	   after the dir/dir_add block; Cdir is the (Cdir_y - 300) term, added to dir afterwards. */
	pEx  = &Door_exb_work;
	/* DS adds the scaled cut index (first operand) to the base address, so the sum shares the index register (addu v0,v0,v1). */
	pRcut = (RCUT *)(G.SaveData.Cut_no * sizeof(RCUT) + (ULONG)G.pRoom->pRcut);
	pParts = G.pEnemy[0]->pSin_parts_ptr;
	pWork = &pParts->Workm;

	pEx->rcut = *pRcut;
	pCut = &Door_exb_work.rcut;

	Door_exb_work.dir     = (USHORT)ratan2(Door_exb_work.rcut.View_p[2] - Door_exb_work.rcut.View_r[2], Door_exb_work.rcut.View_p[0] - Door_exb_work.rcut.View_r[0]) & 0xfff;
	/* DS reads Cdir_y with lhu after its Door_ex_state.dir store (an unsigned halfword read through a plain pointer is not scheduled above it). */
	Cdir = *(USHORT *)&G.pEnemy[0]->Cdir_y - 300;
	Door_exb_work.dir_add = (Door_exb_work.dir + Cdir) & 0xfff;
	if ((Door_exb_work.flg & 0x40) != 0) {
		Door_exb_work.dir_add += 0x1000;
	}

	View_py = Door_exb_work.rcut.View_p[1];
	View_ry = Door_exb_work.rcut.View_r[1];
	Door_exb_work.rcut.View_p[1] = 0;
	Door_exb_work.rcut.View_r[1] = 0;
	Door_exb_work.cx   = Door_exb_work.rcut.View_r[0];
	Door_exb_work.cz   = Door_exb_work.rcut.View_r[2];
	Door_exb_work.dist = SquareRoot0((Door_exb_work.rcut.View_p[0] - Door_exb_work.rcut.View_r[0]) * (Door_exb_work.rcut.View_p[0] - Door_exb_work.rcut.View_r[0])
	                             + (Door_exb_work.rcut.View_p[2] - Door_exb_work.rcut.View_r[2]) * (Door_exb_work.rcut.View_p[2] - Door_exb_work.rcut.View_r[2]));
	Door_exb_work.rcut.View_p[1] = View_py;
	Door_exb_work.rcut.View_r[1] = View_ry;

	if ((Door_exb_work.flg & 0x40) != 0) {
		Door_exb_work.dist_step = (Door_exb_work.dist - 2500) >> 1;
	} else {
		DIV_S(Door_exb_work.dist_step, Door_exb_work.dist - 2500, (LONG)Door_exb_work.cnt_max);
	}

	pEx->py     = pCut->View_p[1];
	pEx->ry     = pCut->View_r[1];
	pEx->py_add = pWork->t[1] + 400;
	pEx->py_add -= pCut->View_p[1];
	pEx->ry_add = pWork->t[1] - 200;
	pEx->ry_add -= pCut->View_r[1];
}

/* ------------------------------------------------------------------ */
/* Door_proc_ex_Set_View                                         8003458c */
/* Per-frame camera update: orbits around the player while easing the  */
/* orbit centre / target towards the player's root part.               */
/* ------------------------------------------------------------------ */
/* DS 0x8003458c (Door_proc_ex_Set_View) */
/* STRICT */
void Door_proc_ex_Set_View(void)
{
	PARTS_W *pParts;
	MATRIX  *pWork;
	RCUT    *pRcut;
	DOOR_EX_WORK *pEx;
	LONG     Ang;
	LONG     Tmp;
	LONG     Rate;
	ULONG    Dir;
	LONG     Cs;

	pRcut   = &Door_exb_work.rcut;
	pEx     = &Door_exb_work;
	/* DS keeps the division result in its own register and subtracts 0x400 into Ang afterwards (mflo v0; addiu s0,v0,-1024). */
	DIV_S(Tmp, (LONG)(Door_exb_work.cnt_max - Door_exb_work.cnt) * 0x800, (LONG)Door_exb_work.cnt_max);
	Ang = Tmp - 0x400;
	pParts  = G.pEnemy[0]->pSin_parts_ptr;
	pWork   = &pParts->Workm;
	Rate   = rsin(Ang) + 0x1000;               /* 0..0x2000 ease curve */

	/* DS masks Dir in a second step (subu s1; andi s1,s1,0xfff), which gives Dir its own saved register. */
	Dir = Door_exb_work.dir - ((LONG)(Door_exb_work.dir_add * Rate) >> 13);
	Dir &= 0xfff;

	if ((Door_exb_work.flg & 0x40) != 0) {
		if (Door_exb_work.cnt == 0x50) {
			Door_exb_work.dist_step /= 2;
		}
		Cs = rcos(Ang * 3 + 0xc00);
		Door_exb_work.dist = (Door_exb_work.dist_step * (Cs + 0x1000) >> 12) + 2500;
	} else {
		Door_exb_work.dist -= Door_exb_work.dist_step;
	}

	pRcut->View_p[0] = pEx->cx + (pEx->dist * rcos(Dir) >> 12);
	pRcut->View_p[2] = pEx->cz + (pEx->dist * rsin(Dir) >> 12);
	pRcut->View_p[1] = pEx->py + (pEx->py_add * Rate >> 13);

	pEx->cx += (pWork->t[0] - pEx->cx) / 30;
	pEx->cz += (pWork->t[2] - pEx->cz) / 30;

	pRcut->View_r[0] += (pWork->t[0] - pRcut->View_r[0]) / 30;
	pRcut->View_r[2] += (pWork->t[2] - pRcut->View_r[2]) / 30;
	pRcut->View_r[1]  = pEx->ry + (pEx->ry_add * Rate >> 13);

	Set_view(pRcut->View_p, pRcut->View_r);

	if (0xd0 < (pRcut->ViewR >> 7)) {
		pRcut->ViewR -= 0x80;
	}
	SetGeomScreen(pRcut->ViewR >> 7);

	gte_SetRotMatrix(&GsWSMATRIX);
	gte_SetTransMatrix(&GsWSMATRIX);
}

/* ------------------------------------------------------------------ */
/* Door_proc_ex_vcut                                             800348d0 */
/* Clears the four switch-zone points of Ex_battle_cam1 and makes it   */
/* the current camera-switch cut.                                       */
/* ------------------------------------------------------------------ */
/* DS 0x800348d0 (Door_proc_ex_vcut) */
/* STRICT */
void Door_proc_ex_vcut(void)
{
	VCUT *pVcut = &Ex_battle_cam1;
	SHORT i;

	for (i = 0; i < 4; i++) {
		pVcut->Xz[i][0] = 0;
		pVcut->Xz[i][1] = 0;
	}
	G.Cccut = pVcut;
}

/* ------------------------------------------------------------------ */
/* Door_proc_ex_lit                                              80034918 */
/* Rebuilds the current cut's lighting: white ambient, lights 1-2 off, */
/* light 0 white (L 4000) just above the player's head (parts[8]).     */
/* ------------------------------------------------------------------ */
/* DS 0x80034918 (Door_proc_ex_lit) */
/* STRICT */
void Door_proc_ex_lit(void)
{
	LIGHT_CUT_DATA *pLit;
	MATRIX         *pHead;
	SHORT           i;
	SHORT           j;

	pHead = &G.pEnemy[0]->pSin_parts_ptr[8].Workm;
	pLit  = &G.pRoom->pLight[G.SaveData.Cut_no];

	pLit->Ambient[2] = 0x80;
	pLit->Ambient[1] = 0x80;
	pLit->Ambient[0] = 0x80;

	for (i = 1; i < 3; i++) {
		for (j = 0; j < 3; j++) {
			pLit->Col[i][j] = 0;
		}
	}

	pLit->Col[0][0] = 0x78;
	pLit->Col[0][1] = 0x78;
	pLit->Col[0][2] = 0x78;
	pLit->L[0]      = 4000;
	pLit->Mode[0]   = 0;
	pLit->Pos[0][0] = (SHORT)pHead->t[0];
	pLit->Pos[0][1] = (SHORT)pHead->t[1] - 400;
	pLit->Pos[0][2] = (SHORT)pHead->t[0];  /* sic: binary stores t[0] (x) here too */
}

/* ------------------------------------------------------------------ */
/* Door_proc_ex_next_set                                         80034a04 */
/* Zapping hand-over: points the pending AOT at stage 6 room 0 start.  */
/* ------------------------------------------------------------------ */
/* DS 0x80034a04 (Door_proc_ex_next_set) */
/* STRICT */
void Door_proc_ex_next_set(void)
{
	G.pSce_aot_on->Next_pos_x  = 0x17f4;
	G.pSce_aot_on->Next_pos_y  = 0;
	G.pSce_aot_on->Next_pos_z  = 0x6db5;
	G.pSce_aot_on->Next_cdir_y = 0x400;
	G.pSce_aot_on->Next_nfloor = 0;
	G.pSce_aot_on->Next_cut    = 0;
	G.pSce_aot_on->Next_stage  = 6;
	G.pSce_aot_on->Next_room   = 0;
}

/* ------------------------------------------------------------------ */
/* Door_proc_ex_snd_load                                         80034a84 */
/* Copies the EDT/VH block out of the clear-screen data (file 0xdc,    */
/* offset 0x2a20) to Door_snd_head and opens it as VAB slot 0.         */
/* ------------------------------------------------------------------ */
/* Clear-screen file (Door_ex_data, file 0xdc at DS 0x80190000). The EDT/VH block copied to Door_snd_head starts at file
 * offset 0x2a20 (retail Door_proc_ex_snd_load 0x80034a90: lui a2,0x8019; 0x80034a94: ori a2,a2,0x2a20). The bytes
 * before it are not decoded. */
typedef struct {
	UCHAR Unk_0000[0x2a20];
	DOOR_SND_HEAD Snd_head;
} DOOR_EX_FILE;

/* DS 0x80190000: clear-screen file buffer (Door_ex_data value), 0x801fb700: EDT/VH staging buffer (Door_snd_head value);
 * Door_proc_ex_snd_load forms both as lui/ori constants. */
#define DOOR_EX_DATA_ADDR   ((UCHAR *)0x80190000)
#define DOOR_SND_HEAD_ADDR  ((DOOR_SND_HEAD *)0x801fb700)

/* DS 0x80034a84 (Door_proc_ex_snd_load) */
/* STRICT */
void Door_proc_ex_snd_load(void)
{
	typedef struct { UCHAR b[sizeof(DOOR_SND_HEAD)]; } SND_RAW;

	/* Retail addresses the clear-screen data (0x80190000) and the sound header buffer (0x801fb700) with
	   lui/ori constants; the 0xc38-byte block is copied as an inlined word loop plus lwl/lwr tail, not a
	   call to memcpy (DS has no jal here). */
	*(SND_RAW *)DOOR_SND_HEAD_ADDR = *(SND_RAW *)&((DOOR_EX_FILE *)DOOR_EX_DATA_ADDR)->Snd_head;
	pVh_tbl[0] = (ULONG *)(DOOR_SND_HEAD_ADDR->Vh_offset + (ULONG)DOOR_SND_HEAD_ADDR);

	/* plain CHAR is unsigned by default here; the (signed char *) casts below force signed (lb) reads
	   of Vab_id[0], as DS does */
	if (*(signed char *)&Vab_id[0] >= 0) {
		SsVabClose(*(signed char *)&Vab_id[0]);
		*(signed char *)&Vab_id[0] = -1;
	}
	pEdt_adr[0] = (EDT_TABLE_WORK *)DOOR_SND_HEAD_ADDR;

	do {
		Vab_id[0] = SsVabOpenHeadSticky((UCHAR *)pVh_tbl[0], 0, 0x3dc50);
	} while (*(signed char *)&Vab_id[0] == -1);
	SsVabTransBody((UCHAR *)DOOR_EX_DATA_ADDR + sizeof(DOOR_EX_FILE), *(signed char *)&Vab_id[0]);
	SsVabTransCompleted(1);
}

/* ------------------------------------------------------------------ */
/* Door_proc_ex_ft4_trans                                        80034ba8 */
/* Zooms the clear logo sprite in by 2 px per frame, then holds it     */
/* opaque; always adds it to OT level 5.                               */
/* ------------------------------------------------------------------ */
/* DS 0x80034ba8 (Door_proc_ex_ft4_trans) */
void Door_proc_ex_ft4_trans(POLY_FT4 *pFt4)
{
	if (Door_ex_mark_state.Dx >= 0) {
		Door_ex_mark_state.Dx -= 2;
		Door_ex_mark_state.Dy = Door_ex_mark_state.Dx >> 2;
		Fade_set(0x200, 0, 6, 1);
		Fade_adjust(0, 0x400, 0xffffff, NULL);
		pFt4->x0 = 0x36  - Door_ex_mark_state.Dx;
		pFt4->y0 = 0x30  - Door_ex_mark_state.Dy;
		pFt4->x1 = 0x109 + Door_ex_mark_state.Dx;
		pFt4->y1 = 0x30  - Door_ex_mark_state.Dy;
		pFt4->x2 = 0x36  - Door_ex_mark_state.Dx;
		pFt4->y2 = 0x57  + Door_ex_mark_state.Dy;
		pFt4->x3 = 0x109 + Door_ex_mark_state.Dx;
		pFt4->y3 = 0x57  + Door_ex_mark_state.Dy;
	} else {
		Fade_set(0x200, 0, 7, 1);
		Fade_adjust(0, 0x400, 0xffffff, NULL);
		*(ULONG *)&pFt4->r0 = 0x2c808080;
	}
	AddPrim(G.pOt0 + 5, pFt4);
}
