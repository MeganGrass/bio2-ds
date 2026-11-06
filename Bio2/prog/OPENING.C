/*
 * OPENING.C - Opening (intro) scene timelines, sprites and fades
 * Resident Evil 2 (SLUS-00748) decompilation
 * Source: D:\Bio2\prog\OPENING.C
 */
#include "TYPES.H"
#include <ASM.H>
#include <LIBGPU.H>
#include <LIBGS.H>
#include <LIBGTE.H>
#include <LIBSND.H>
#include "OPENING.H"
#include "CD.H"
#include "CONFIG.H"
#include "DIESPR.H"
#include "MAIN.H"
#include "MONITOR.H"
#include "MOVIE.H"
#include "SND.H"
#include "SUB.H"
#include "DIEDEMO.H"
#include "DOOR.H"
#include "FILECODE.H"
#include "flag.h"

/* Overlay data: ROM items take the OPENING.BIN bytes; runtime variables are zero-initialised. */
/* DS 0x801c2068 (Opening_draw_tbl) */
VOID *Opening_draw_tbl[4] = {
	(VOID *)Opening_bg_fade_in,	/* 0 */
	(VOID *)Opening_draw_idle,	/* 1 */
	(VOID *)Opening_bg_fade_out,	/* 2 */
	(VOID *)Opening_exit	/* 3 */
};

/* DS 0x801c2078 (Opening_scene_tbl) */
VOID *Opening_scene_tbl[5] = {
	(VOID *)Opening_timeline_a,	/* 0 */
	(VOID *)Opening_timeline_a,	/* 1 */
	(VOID *)Opening_timeline_b,	/* 2 */
	(VOID *)Opening_timeline_c,	/* 3 */
	(VOID *)Opening_trans_wait	/* 4 */
};

/* DS 0x801c208c (Opening_moji_tbl) */
OP_MOJI_TBL Opening_moji_tbl[14] = {
	{ 0x0005, 0x7800, 0x00, 0x00, 0xa0, 0xa0, 0xa0, 0xa0 },
	{ 0x0006, 0x7800, 0x20, 0x00, 0x9f, 0xa0, 0xa0, 0xa0 },
	{ 0x0007, 0x7800, 0x40, 0x00, 0xa0, 0xa0, 0xa0, 0xa0 },
	{ 0x0008, 0x7800, 0x60, 0x00, 0x9f, 0xa0, 0xa0, 0xa0 },
	{ 0x0015, 0x78c0, 0x00, 0x00, 0xbd, 0xbe, 0xc8, 0xc8 },
	{ 0x000a, 0x7840, 0x00, 0x00, 0xa0, 0xa0, 0xa0, 0xa0 },
	{ 0x000a, 0x7840, 0x00, 0xa0, 0x9f, 0x50, 0xa0, 0xa0 },
	{ 0x000b, 0x7840, 0x20, 0x00, 0xa0, 0xa0, 0xa0, 0xa0 },
	{ 0x000b, 0x7840, 0x20, 0xa0, 0x9f, 0x50, 0xa0, 0x50 },
	{ 0x0016, 0x7900, 0x40, 0x00, 0xbd, 0xbe, 0x14, 0x14 },
	{ 0x000c, 0x7880, 0x40, 0x00, 0xa0, 0xa0, 0xa0, 0xa0 },
	{ 0x000c, 0x7880, 0x40, 0xa0, 0xa0, 0x50, 0xa0, 0x50 },
	{ 0x000d, 0x7880, 0x60, 0x00, 0x9f, 0xa0, 0xa0, 0xa0 },
	{ 0x000d, 0x7880, 0x60, 0xa0, 0x9f, 0x50, 0xa0, 0x50 }
};

/* DS 0x801c2118 (Opening_pict_tbl) */
OP_MOJI_TBL Opening_pict_tbl[22] = {
	{ 0x0018, 0x7940, 0x00, 0x00, 0xff, 0x20, 0xff, 0x20 },
	{ 0x0018, 0x7940, 0x00, 0x20, 0xff, 0x20, 0xff, 0x20 },
	{ 0x0018, 0x7940, 0x00, 0x40, 0xff, 0x20, 0xff, 0x20 },
	{ 0x0018, 0x7940, 0x00, 0x60, 0xff, 0x20, 0xff, 0x20 },
	{ 0x0018, 0x7940, 0x00, 0x80, 0xff, 0x20, 0xff, 0x20 },
	{ 0x0018, 0x7940, 0x00, 0xa0, 0xff, 0x20, 0xff, 0x20 },
	{ 0x0018, 0x7940, 0x00, 0xc0, 0xff, 0x20, 0xff, 0x20 },
	{ 0x0019, 0x7940, 0x00, 0x00, 0xff, 0x20, 0xff, 0x20 },
	{ 0x0019, 0x7940, 0x00, 0x20, 0xff, 0x20, 0xff, 0x20 },
	{ 0x0019, 0x7940, 0x00, 0x40, 0xff, 0x20, 0xff, 0x20 },
	{ 0x0019, 0x7940, 0x00, 0x60, 0xff, 0x20, 0xff, 0x20 },
	{ 0x0019, 0x7940, 0x00, 0x80, 0xff, 0x20, 0xff, 0x20 },
	{ 0x0019, 0x7940, 0x00, 0xa0, 0xff, 0x20, 0xff, 0x20 },
	{ 0x0019, 0x7940, 0x00, 0x00, 0xff, 0x20, 0xff, 0x20 },
	{ 0x0019, 0x7940, 0x00, 0x20, 0xff, 0x20, 0xff, 0x20 },
	{ 0x0019, 0x7940, 0x00, 0x40, 0xff, 0x10, 0xff, 0x10 },
	{ 0x0019, 0x7940, 0x00, 0x50, 0xff, 0x20, 0xff, 0x20 },
	{ 0x0019, 0x7940, 0x00, 0x70, 0xff, 0x10, 0xff, 0x10 },
	{ 0x0019, 0x7940, 0x00, 0x80, 0xff, 0x20, 0xff, 0x20 },
	{ 0x0019, 0x7940, 0x00, 0xa0, 0xff, 0x20, 0xff, 0x20 },
	{ 0x0019, 0x7940, 0x00, 0xc0, 0xff, 0x10, 0xff, 0x10 },
	{ 0x0019, 0x7940, 0x00, 0xd0, 0xff, 0x10, 0xff, 0x10 }
};

/* DS 0x801c21f4 (Opening_sprite_s1) */
OP_WORK Opening_sprite_s1[28] = {
	{ 0x06, 0x10, 0x10, 0x00, 0x0020, 0x00b4, 0x00000000 },
	{ 0x06, 0x10, 0x10, 0x00, 0x0020, 0x00b4, 0x00000000 },
	{ 0x00, 0x00, 0x20, 0x00, 0x0000, 0x000a, 0x00000000 },
	{ 0x00, 0x00, 0x20, 0x01, 0x00a0, 0x000a, 0x00000000 },
	{ 0x00, 0x00, 0x20, 0x02, 0x0000, 0x00aa, 0x00000000 },
	{ 0x00, 0x00, 0x20, 0x03, 0x00a0, 0x00aa, 0x00000000 },
	{ 0x06, 0x11, 0x10, 0x01, 0x0020, 0x00b4, 0x00000000 },
	{ 0x06, 0x11, 0x10, 0x01, 0x0020, 0x00b4, 0x00000000 },
	{ 0x06, 0x12, 0x10, 0x02, 0x0020, 0x00b4, 0x00000000 },
	{ 0x06, 0x12, 0x10, 0x02, 0x0020, 0x00b4, 0x00000000 },
	{ 0x00, 0x20, 0x15, 0x04, 0x00a0, 0x0078, 0x00000000 },
	{ 0x00, 0x01, 0x20, 0x05, 0x0000, 0x0000, 0x00000000 },
	{ 0x00, 0x01, 0x20, 0x06, 0x0000, 0x00a0, 0x00000000 },
	{ 0x00, 0x01, 0x20, 0x07, 0x00a0, 0x0000, 0x00000000 },
	{ 0x00, 0x01, 0x20, 0x08, 0x00a0, 0x00a0, 0x00000000 },
	{ 0x06, 0x13, 0x10, 0x03, 0x0020, 0x00b4, 0x00000000 },
	{ 0x06, 0x13, 0x10, 0x03, 0x0020, 0x00b4, 0x00000000 },
	{ 0x06, 0x14, 0x10, 0x04, 0x0020, 0x00b4, 0x00000000 },
	{ 0x06, 0x14, 0x10, 0x04, 0x0020, 0x00b4, 0x00000000 },
	{ 0x00, 0x20, 0x15, 0x09, 0x00a0, 0x0078, 0x00000000 },
	{ 0x00, 0x02, 0x20, 0x0a, 0x0000, 0x0000, 0x00000000 },
	{ 0x00, 0x02, 0x20, 0x0b, 0x0000, 0x00a0, 0x00000000 },
	{ 0x00, 0x02, 0x20, 0x0c, 0x00a0, 0x0000, 0x00000000 },
	{ 0x00, 0x02, 0x20, 0x0d, 0x00a0, 0x00a0, 0x00000000 },
	{ 0x06, 0x15, 0x10, 0x05, 0x0020, 0x00b4, 0x00000000 },
	{ 0x06, 0x15, 0x10, 0x05, 0x0020, 0x00b4, 0x00000000 },
	{ 0x06, 0x16, 0x10, 0x06, 0x0020, 0x00b4, 0x00000000 },
	{ 0x06, 0x16, 0x10, 0x06, 0x0020, 0x00b4, 0x00000000 }
};

/* DS 0x801c2344 (Opening_sprite_s2) */
OP_WORK Opening_sprite_s2[12] = {
	{ 0x06, 0x10, 0x10, 0x07, 0x0020, 0x00b4, 0x00000000 },
	{ 0x06, 0x10, 0x10, 0x07, 0x0020, 0x00b4, 0x00000000 },
	{ 0x06, 0x11, 0x10, 0x08, 0x0020, 0x00b4, 0x00000000 },
	{ 0x06, 0x11, 0x10, 0x08, 0x0020, 0x00b4, 0x00000000 },
	{ 0x06, 0x12, 0x10, 0x09, 0x0020, 0x00b4, 0x00000000 },
	{ 0x06, 0x12, 0x10, 0x09, 0x0020, 0x00b4, 0x00000000 },
	{ 0x06, 0x13, 0x10, 0x0a, 0x0020, 0x00b4, 0x00000000 },
	{ 0x06, 0x13, 0x10, 0x0a, 0x0020, 0x00b4, 0x00000000 },
	{ 0x06, 0x14, 0x10, 0x0b, 0x0020, 0x00b4, 0x00000000 },
	{ 0x06, 0x14, 0x10, 0x0b, 0x0020, 0x00b4, 0x00000000 },
	{ 0x06, 0x15, 0x10, 0x0c, 0x0020, 0x00b4, 0x00000000 },
	{ 0x06, 0x15, 0x10, 0x0c, 0x0020, 0x00b4, 0x00000000 }
};

/* DS 0x801c23d4 (Opening_sprite_s3) */
OP_WORK Opening_sprite_s3[18] = {
	{ 0x06, 0x10, 0x10, 0x0d, 0x0020, 0x00b4, 0x00000000 },
	{ 0x06, 0x10, 0x10, 0x0d, 0x0020, 0x00b4, 0x00000000 },
	{ 0x06, 0x11, 0x10, 0x0e, 0x0020, 0x00b4, 0x00000000 },
	{ 0x06, 0x11, 0x10, 0x0e, 0x0020, 0x00b4, 0x00000000 },
	{ 0x06, 0x12, 0x10, 0x0f, 0x0020, 0x00c4, 0x00000000 },
	{ 0x06, 0x12, 0x10, 0x0f, 0x0020, 0x00c4, 0x00000000 },
	{ 0x06, 0x13, 0x10, 0x10, 0x0020, 0x00b4, 0x00000000 },
	{ 0x06, 0x13, 0x10, 0x10, 0x0020, 0x00b4, 0x00000000 },
	{ 0x06, 0x14, 0x10, 0x11, 0x0020, 0x00c4, 0x00000000 },
	{ 0x06, 0x14, 0x10, 0x11, 0x0020, 0x00c4, 0x00000000 },
	{ 0x06, 0x15, 0x10, 0x12, 0x0020, 0x00b4, 0x00000000 },
	{ 0x06, 0x15, 0x10, 0x12, 0x0020, 0x00b4, 0x00000000 },
	{ 0x06, 0x16, 0x10, 0x13, 0x0020, 0x00b4, 0x00000000 },
	{ 0x06, 0x16, 0x10, 0x13, 0x0020, 0x00b4, 0x00000000 },
	{ 0x06, 0x17, 0x10, 0x14, 0x0020, 0x00c4, 0x00000000 },
	{ 0x06, 0x17, 0x10, 0x14, 0x0020, 0x00c4, 0x00000000 },
	{ 0x06, 0x18, 0x10, 0x15, 0x0020, 0x00c4, 0x00000000 },
	{ 0x06, 0x18, 0x10, 0x15, 0x0020, 0x00c4, 0x00000000 }
};

/* Cd_read file codes. [0..3] TIM loads at the top of Opening_init; the
 * scene branches load [4], [5], [7], [8] as TIM and [6], [9] into
 * Opening_scene_tim_buf. */
/* DS 0x801c24ac (Opening_cd_no) */
USHORT Opening_cd_no[10] = {
	OPEN00_TIM, OPEN01_TIM, OPEN02_TIM, OPEN03_TIM, OPEN04_TIM,
	OPEN10_TIM, OPEN11_TIM, OPEN12_TIM, OPEN13_TIM, OPEN14_TIM
};

/* Explicitly zero-initialised (not tentative/COMMON): retail's own source does the same (see
 * opening.c's comment at this point) specifically so these land in .data in DECLARATION ORDER at
 * their natural (non-4-byte) alignment, directly after Opening_cd_no. A plain tentative definition
 * (no initialiser) instead becomes a COMMON symbol, which PSYLINK places by NAME HASH order, not
 * declaration order -- scattering every one of these addresses relative to retail (confirmed
 * 2026-11-06: this was the dominant remaining residue in OPENING after the Opening_trans_wait fix,
 * ~280 scattered single-word diffs, each one of these fields' lui/lw-lo16 pairs pointing at the
 * wrong sibling field). */
/* DS 0x801c24c0 (Opening_fade_no) */
UCHAR Opening_fade_no = 0;

/* DS 0x801c24c2 (Opening_seq_no) */
USHORT Opening_seq_no = 0;

/* DS 0x801c24c4 (Opening_frame_cnt) */
ULONG Opening_frame_cnt = 0;

/* DS 0x801c24c8 (Opening_scene_saved) */
USHORT Opening_scene_saved = 0;

/* DS 0x801c24ca (Opening_skip_ok) */
UCHAR Opening_skip_ok = 0;

/* DS 0x801c24cc (Opening_sprite_num) */
SHORT Opening_sprite_num = 0;

/* DS 0x801c24ce (Opening_draw_mode) */
UCHAR Opening_draw_mode = 0;

/* DS 0x801c24d0 (Opening_timer) */
USHORT Opening_timer = 0;

/* DS 0x801c24d2 (Opening_scene_no) */
USHORT Opening_scene_no = 0;

/* DS 0x801c24d4 (Opening_trans_phase) */
UCHAR Opening_trans_phase = 0;

/* DS 0x801c24d8 (Opening_prim) */
POLY_FT4 Opening_prim[2][32] = { 0 };

/* DS 0x801c2ed8 (Opening_sprite_cur) */
OP_WORK *Opening_sprite_cur = 0;

/* DS 0x801c2edc (Opening_scroll_dy) */
SHORT Opening_scroll_dy = 0;

/* DS 0x801c2ede (Opening_blink_dy) */
SHORT Opening_blink_dy = 0;

/* DS 0x801c2ee0 (Opening_scroll_cnt) */
USHORT Opening_scroll_cnt = 0;

/* DS 0x801c2ee2 (Opening_blink_cnt) */
USHORT Opening_blink_cnt = 0;

/* DS 0x801c2ee4 (Opening_bg_flg) */
UCHAR Opening_bg_flg = 0;

/* DS 0x801c2ee8 (Opening_vis_mask) */
ULONG Opening_vis_mask = 0;

/* Local 5-byte table. Opening_init copies two such tables from .rdata at its top (DS 0x801bfa1c, all zero and
 * not read, and DS 0x801bfa24, the Ctpage values 05 0a 15 18 18) and indexes the second one. The "OP_TIM_LD"
 * message of the Cd_read calls follows them in .rdata (DS 0x801bfa2c). */
typedef struct { UCHAR t[5]; } OP_CTPAGE_TBL;

/* Opening main loop, one pass per frame: draw the current draw and scene handlers, draw the sprites,
 * and count frames. After frame 400 the pad 0x800 press skips the intro (phase 0 to 1 starts the
 * BGM fade and jumps to scene 4; phase 2 to 3 finishes the transition). */
/* DS 0x801bfad8 (Opening) */
/* STRICT */
VOID Opening(VOID)
{
	Opening_init();
	do {
		if ((Opening_frame_cnt > 400) && (Opening_skip_ok != 0) && ((G.Padd1 & 0x800) != 0)) {
			if (Opening_trans_phase == 0) {
				Opening_trans_phase = 1;
				if ((G.Status_flg & STAT_XA_VOICE) != 0) {
					Xa_error();
				}
				Snd_bgm_fade_ON(0x78, 0x18);
				Opening_bg_flg = 8;
				((OP_FADE *)Main.Fade)[3].Add = 1;
				Opening_fade_no = 0;
				Opening_bg_fade_out();
				Opening_timer = 0;
				Opening_scene_saved = Opening_scene_no;
				/* retail switch on scene 0-3; any other scene keeps Opening_seq_no */
				switch (Opening_scene_no) {
				case 0:
				case 1:
					Opening_seq_no = 6;
					break;
				case 2:
					Opening_seq_no = 7;
					break;
				case 3:
					Opening_seq_no = 10;
					break;
				}
				Opening_scene_no = 4;
			}
			if (Opening_trans_phase == 2) {
				Opening_trans_phase = 3;
				Opening_scene_saved = 4;
				Opening_scene_no = 4;
				Opening_draw_mode = 3;
			}
		}
		((VOID (*)(VOID))Opening_draw_tbl[Opening_draw_mode])();
		((VOID (*)(VOID))Opening_scene_tbl[Opening_scene_no])();
		Opening_sprite_draw();
		if (++Opening_frame_cnt == 0xffffffff) {
			Opening_frame_cnt = 0x191;
		}
		Task_sleep(1);
	} while (1);
}

/* Transition wait used by the skip path. Sprites flagged with type bit 0x10 are cleared each call. In
 * phase 1 it waits for the fade to finish and the first edit entry to clear, then sets phase 2 with a
 * 0x5a-frame timer and returns to the scene saved before the skip. */
/* DS 0x801bfcfc (Opening_trans_wait) */
/* STRICT: retail's loop is do-while with a pointer increment (pSpr++), not a for-loop over
 * pSpr[i] -- the indexed form costs 2 extra instructions here (8 bytes), which pushed every
 * address after this function in the whole file +8 over retail (root cause of this file's
 * long-standing odd "+9 bytes, not a multiple of 4" baseline; the other +1 was the globals
 * below being COMMON instead of explicit .data -- see the comment above Opening_fade_no).
 * 2026-11-06 fix confirmed OPENING.BIN byte-for-byte identical to retail (0/3381 words). */
VOID Opening_trans_wait(VOID)
{
	UINT i;
	OP_WORK *pSpr;

	pSpr = Opening_sprite_cur;
	i = 0;
	do {
		if ((pSpr->type & 0x10) != 0) {
			pSpr->flg = 0;
		}
		i++;
		pSpr++;
	} while (i < (UINT)(INT)Opening_sprite_num);

	if (Opening_trans_phase == 1) {
		Opening_frame_cnt = 0;
		if ((Fade_rtn == 0) && (Fade_status(0) != 0)) {
			Opening_vis_mask = 0;
			Opening_vis_set(0, 1);
			Opening_trans_phase = 2;
			Opening_timer = 0x5a;
			Opening_scene_no = Opening_scene_saved;
		}
	}
}

/* DS 0x801bfdc8 (Opening_init) */
/* STRICT */
VOID Opening_init(VOID)
{
	/* 40-byte stack gap: retail reserves 40 bytes below its ctpage copy and never reads them; saves already match */
	volatile UCHAR frame_gap[40];
	ULONG cd_ret;
	UCHAR *pFree_bak;
	OP_CTPAGE_TBL cclut = { { 0, 0, 0, 0, 0 } };
	OP_CTPAGE_TBL ctpage = { { 0x05, 0x0a, 0x15, 0x18, 0x18 } };
	/* the loop index and the BGM request occupy the same 2-byte stack slot in the binary */
	union { BGMCTR bgm; USHORT idx; } u;

	Task_suspend(0);
	Bg_set_mode(2, 0);
	G.Status_flg |= STAT_CINESCO;
	SetGeomScreen(0xd0);
	SetGeomOffset(0, 0);
	Opening_skip_ok = 1;
	Opening_draw_mode = 1;
	Main.Vloop = 0;
	Opening_fade_no = 0;
	Opening_seq_no = 0;
	Opening_timer = 0;
	Opening_vis_mask = 0;
	Opening_scroll_cnt = 0;
	Opening_blink_cnt = 0;
	Opening_trans_phase = 0;
	Opening_frame_cnt = 0;

	// Scene selection from System_flg / Status_flg / Save_area
	if ((G.System_flg & SYS_NEW_GAME) != 0) {
		if ((G.System_flg & SYS_TIMER) == 0) {
			if ((G.Status_flg & STAT_PLAYER) != 0) {
				if ((G.Status_flg & STAT_SCENARIO_B) != 0) {
					Opening_scene_no = 3;
				}
				else {
					Opening_scene_no = 1;
				}
			}
			else if ((G.Status_flg & STAT_SCENARIO_B) == 0) {
				Opening_scene_no = 0;
			}
			else {
				Opening_scene_no = 2;
			}
		}
		else {
			Opening_draw_mode = 3;
			Opening_scene_no = 4;
		}
	}
	else if ((G.System_flg & SYS_TIMER) != 0) {
		Opening_draw_mode = 3;
		Opening_scene_no = 4;
	}
	else {
		u.idx = G.SaveData.Save_area - 0xf;
		switch (u.idx) {
		case 0:
			if ((G.Status_flg & STAT_PLAYER) != 0) {
				Opening_scene_no = 1;
			}
			else {
				Opening_scene_no = 0;
			}
			break;
		case 1:
			if ((G.Status_flg & STAT_PLAYER) != 0) {
				Opening_scene_no = 3;
			}
			else {
				Opening_scene_no = 2;
			}
			break;
		default:
			Opening_exit();
			break;
		}
	}
	if ((G.System_flg & SYS_EX_BATTLE) != 0) {
		Opening_draw_mode = 3;
		Opening_scene_no = 4;
	}

	G.Cclut = 0;
	u.idx = 0;
	do {
		do {
			cd_ret = Cd_read(Opening_cd_no[u.idx], Opening_tim_load_buf, 1, (UCHAR *)"OP_TIM_LD");
		} while (cd_ret == 0xffffffff);
		G.Ctpage = ctpage.t[u.idx];
		Mapping_tim(Opening_tim_load_buf);
		Task_sleep(1);
		u.idx++;
	} while (u.idx < 4);

	switch (Opening_scene_no) {
	case 0:
	case 1:
		pFree_bak = G.pFree_work;
		G.pFree_work = (UCHAR *)OPENING_TEX_BUF;
		*(USHORT *)&u.bgm = 0xff2b;	/* Main = 43, Sub = 0xff (DS: one sh) */
		pBgm = &u.bgm;
		Seq_ctr[0].Ctrl = 0;
		Seq_ctr[0].Vol.left = 100;
		Seq_ctr[0].Vol.right = 100;
		Snd_bgm_main();
		Opening_sprite_num = 28;
		Opening_sprite_cur = Opening_sprite_s1;
		G.pFree_work = pFree_bak;
		do {
			cd_ret = Cd_read(Opening_cd_no[5], OPENING_TEX_BUF, 1, (UCHAR *)"OP_TIM_LD");
		} while (cd_ret == 0xffffffff);
		do {
			cd_ret = Cd_read(Opening_cd_no[6], Opening_scene_tim_buf, 1, (UCHAR *)"OP_TIM_LD");
		} while (cd_ret == 0xffffffff);
		break;
	case 2:
		pFree_bak = G.pFree_work;
		G.pFree_work = (UCHAR *)OPENING_TEX_BUF;
		*(USHORT *)&u.bgm = 0xff2c;	/* Main = 44, Sub = 0xff (DS: one sh) */
		pBgm = &u.bgm;
		Seq_ctr[0].Ctrl = 0;
		Seq_ctr[0].Vol.left = 100;
		Seq_ctr[0].Vol.right = 100;
		Snd_bgm_main();
		Opening_sprite_num = 12;
		Opening_sprite_cur = Opening_sprite_s2;
		G.pFree_work = pFree_bak;
		do {
			cd_ret = Cd_read(Opening_cd_no[8], OPENING_TEX_BUF, 1, (UCHAR *)"OP_TIM_LD");
		} while (cd_ret == 0xffffffff);
		do {
			cd_ret = Cd_read(Opening_cd_no[9], Opening_scene_tim_buf, 1, (UCHAR *)"OP_TIM_LD");
		} while (cd_ret == 0xffffffff);
		break;
	case 3:
		do {
			cd_ret = Cd_read(Opening_cd_no[4], Opening_tim_load_buf, 1, (UCHAR *)"OP_TIM_LD");
		} while (cd_ret == 0xffffffff);
		G.Cclut--;
		G.Ctpage = ctpage.t[4];
		Mapping_tim(Opening_tim_load_buf);
		Task_sleep(1);
		pFree_bak = G.pFree_work;
		G.pFree_work = (UCHAR *)OPENING_TEX_BUF;
		*(USHORT *)&u.bgm = 0xff2c;	/* Main = 44, Sub = 0xff (DS: one sh) */
		pBgm = &u.bgm;
		Seq_ctr[0].Ctrl = 0;
		Seq_ctr[0].Vol.left = 100;
		Seq_ctr[0].Vol.right = 100;
		Snd_bgm_main();
		Opening_sprite_num = 18;
		Opening_sprite_cur = Opening_sprite_s3;
		G.pFree_work = pFree_bak;
		do {
			cd_ret = Cd_read(Opening_cd_no[7], OPENING_TEX_BUF, 1, (UCHAR *)"OP_TIM_LD");
		} while (cd_ret == 0xffffffff);
		do {
			cd_ret = Cd_read(Opening_cd_no[9], Opening_scene_tim_buf, 1, (UCHAR *)"OP_TIM_LD");
		} while (cd_ret == 0xffffffff);
		break;
	}
}

/* DS 0x801c0388 (Opening_exit) */
/* STRICT */
VOID Opening_exit(VOID)
{
	BGMCTR bgm;

	/* Top-tested wait loop as in the retail code (test, forward exit, Task_sleep, jump back).
	 * A while() here makes cc1psx loop-optimise it and hoist the global addresses used after
	 * the loop into extra callee-saved registers (frame 56 instead of the retail 32). */
wait_fade:
	if (Fade_status(Opening_fade_no) == 0) {
		Task_sleep(1);
		goto wait_fade;
	}
	if ((G.Status_flg & STAT_XA_VOICE) != 0) {
		Xa_error();
	}
	*(USHORT *)&bgm = 0xffff;	/* Main = Sub = 0xff (DS: one sh) */
	pBgm = &bgm;
	Snd_bgm_main();
	Snd_sys_Allvoff();
	G.Status_flg &= ~STAT_CINESCO;
	Bg_set_mode(2, 0);
	Fade_off(0);
	Fade_off(3);
	((OP_FADE *)Main.Fade)[3].Kido = -1;
	((OP_FADE *)Main.Fade)[3].Add = 0;
	Cd.Vol = 0x78;
	Task_signal(0);
	Task_exit();
}

/* DS 0x801c0474 (Opening_bg_fade_in) */
/* STRICT */
VOID Opening_bg_fade_in(VOID)
{
	if ((Opening_bg_flg & 1) != 0) {
		if (Fade_status(Opening_fade_no) != 0) {
			Opening_draw_mode = 1;
			Opening_bg_flg ^= 1;
		}
	}
	else {
		Fade_set(Opening_fade_no | 0x200, -0x100, 7, 1);
		Opening_draw_mode = 0;
		Opening_bg_flg |= 1;
		Bg_set_mode(0, 0);
	}
}

/* DS 0x801c051c (Opening_bg_fade_out) */
/* STRICT */
VOID Opening_bg_fade_out(VOID)
{
	if ((Opening_bg_flg & 2) != 0) {
		if (Fade_status(Opening_fade_no) != 0) {
			Opening_bg_flg &= 0xfd;
			if ((Opening_bg_flg & 4) != 0) {
				Opening_draw_mode = 3;
				Opening_vis_mask = 0;
				Opening_vis_set(0, 1);
			}
			else {
				if ((Opening_bg_flg & 8) != 0) {
					Opening_draw_mode = 1;
				}
				else {
					Opening_draw_mode = 0;
				}
				Opening_bg_flg &= 0xf7;
			}
			Bg_set_mode(2, 0);
		}
	}
	else {
		Fade_set(Opening_fade_no | 0x200, 0x100, 7, 1);
		Opening_draw_mode = 2;
		Opening_bg_flg |= 2;
	}
}

/* DS 0x801c0630 (Opening_draw_idle) */
/* STRICT */
VOID Opening_draw_idle(VOID)
{
	/* empty draw handler (only a jr ra in the overlay) */
}

/* DS 0x801c0638 (Opening_timeline_a) */
/* STRICT */
VOID Opening_timeline_a(VOID)
{
	switch (Opening_seq_no) {
	case 0:
		Opening_fade_set(3, 0, 0xffffff, NULL);
		Snd_bgm_ctr(0x1000000);
		Cd.Vol = 0x6b;
		Opening_seq_no = 1;
		Opening_timer = 0;
		Opening_fade_no = 3;
		goto next_timer;
	case 1:
		if (Opening_timer == 0xf0) {
			Memcpy(OPENING_BG_BUF, OPENING_TEX_BUF, 0x25800);
			Opening_bg_fade_in();
		}
		if (Opening_timer == 0x1a4) {
			Xa_play(1, 1);
		}
		if (Opening_timer == 0x1ae) {
			Opening_vis_mask = 3;
			Opening_vis_set(7, 1);
		}
		if (Opening_timer == 0x319) {
			Opening_vis_mask = 3;
			Opening_vis_set(0xb, 0);
		}
		if (Opening_timer != 0x337) {
			goto next_timer;
		}
		Opening_bg_fade_out();
		Opening_bg_flg = 8;
		Opening_vis_mask = 0x3c;
		Opening_vis_set(0x17, 0);
		Opening_seq_no = 2;
		Opening_timer = 0;
		break;
	case 2:
		if (Opening_timer == 0x40) {
			Xa_play(1, 2);
		}
		if (Opening_timer == 0x4a) {
			Opening_vis_mask = 0xc0;
			Opening_vis_set(7, 0);
		}
		if (Opening_timer == 0x15d) {
			Opening_vis_mask = 0xc0;
			Opening_vis_set(0xb, 0);
		}
		if (Opening_timer == 0x167) {
			Opening_vis_mask = 0x300;
			Opening_vis_set(7, 0);
		}
		if (Opening_timer == 0x36b) {
			Opening_vis_mask = 0x300;
			Opening_vis_set(0xb, 0);
		}
		if (Opening_timer != 0x389) {
			goto next_timer;
		}
		Opening_vis_mask = 0x3c;
		Opening_vis_set(0x1b, 0);
		Opening_vis_mask = 0x400;
		Opening_vis_set(0x47, 0);
		Opening_seq_no = 3;
		Opening_timer = 0;
		break;
	case 3:
		if (Opening_timer == 0x5e) {
			Opening_vis_mask = 0x7800;
			Opening_vis_set(7, 0);
			Xa_play(1, 3);
		}
		if (Opening_timer == 0x68) {
			Opening_vis_mask = 0x18000;
			Opening_vis_set(7, 0);
		}
		if (Opening_timer == 0xcc) {
			Opening_vis_mask = 0x400;
			Opening_vis_set(0x4b, 0);
		}
		if (Opening_timer == 0x141) {
			Opening_vis_mask = 0x18000;
			Opening_vis_set(0xb, 0);
		}
		if (Opening_timer != 0x15f) {
			goto next_timer;
		}
		Memcpy(OPENING_BG_BUF, Opening_scene_tim_buf, 0x25800);
		Opening_bg_fade_in();
		Opening_vis_mask = 0x7800;
		Opening_vis_set(0xb, 0);
		Opening_seq_no = 4;
		Opening_timer = 0;
		break;
	case 4:
		if (Opening_timer == 0x5e) {
			Opening_vis_mask = 0;
			Opening_vis_set(0, 1);
			Xa_play(1, 4);
		}
		if (Opening_timer == 0x68) {
			Opening_vis_mask = 0x60000;
			Opening_vis_set(7, 0);
		}
		if (Opening_timer == 0x226) {
			Opening_vis_mask = 0x60000;
			Opening_vis_set(0xb, 0);
		}
		if (Opening_timer != 0x244) {
			goto next_timer;
		}
		Opening_bg_fade_out();
		Opening_bg_flg = 8;
		Opening_vis_mask = 0x80000;
		Opening_vis_set(0x27, 0);
		Opening_seq_no = 5;
		Opening_timer = 0;
		break;
	case 5:
		if (Opening_timer == 0x60) {
			Opening_vis_mask = 0xf00000;
			Opening_vis_set(7, 0);
			Xa_play(1, 5);
		}
		if (Opening_timer == 0x6a) {
			Opening_vis_mask = 0x3000000;
			Opening_vis_set(7, 0);
		}
		if (Opening_timer == 0xc9) {
			Opening_vis_mask = 0x3000000;
			Opening_vis_set(0xb, 0);
		}
		if (Opening_timer == 0xd3) {
			Opening_vis_mask = 0xc000000;
			Opening_vis_set(7, 0);
		}
		if (Opening_timer == 0x105) {
			Opening_vis_mask = 0x80000;
			Opening_vis_set(0x2b, 0);
		}
		if (Opening_timer == 0x145) {
			Opening_vis_mask = 0xc000000;
			Opening_vis_set(0xb, 0);
		}
		if (Opening_timer == 0x1bd) {
			Snd_bgm_fade_ON(0x78, 0x18);
			Opening_bg_flg = 8;
			Opening_fade_no = 0;
			Opening_skip_ok = 0;
			Opening_trans_phase = 2;
			Opening_bg_fade_out();
		}
		if ((Opening_timer < 0x1be) || (Fade_status(Opening_fade_no) == 0)) {
			goto next_timer;
		}
		Opening_skip_ok = 1;
		Opening_vis_mask = 0;
		Opening_vis_set(0, 1);
		Opening_seq_no = 6;
		Opening_timer = 0;
		break;
	case 6:
		if ((Opening_timer != 100) || (Fade_rtn != 0)) {
			goto next_timer;
		}
		G.Status_flg &= ~STAT_CINESCO;
		Init_movie_work(3);
		Opening_seq_no = 7;
		Opening_timer = 0;
		break;
	case 7:
		if ((G.System_flg & SYS_STR_MOVIE) != 0) {
			goto next_timer;
		}
		Opening_seq_no = 8;
		Opening_timer = 0;
		break;
	case 8:
		if (Opening_timer != 1) {
			goto next_timer;
		}
		Init_movie_work(0xf);
		Opening_seq_no = 9;
		Opening_timer = 0;
		break;
	case 9:
		if ((G.System_flg & SYS_STR_MOVIE) != 0) {
			goto next_timer;
		}
		Opening_seq_no = 10;
		Opening_timer = 0;
		break;
	case 10:
		if (Opening_timer == 10) {
			Opening_draw_mode = 3;
			Opening_scene_no = 4;
		}
		goto next_timer;
	default:
		goto next_timer;
	}
next_timer:
	Opening_timer++;
}

/* DS 0x801c0d58 (Opening_timeline_b) */
/* STRICT */
VOID Opening_timeline_b(VOID)
{
	switch (Opening_seq_no) {
	case 0:
		Opening_fade_set(3, 0, 0xffffff, NULL);
		Snd_bgm_ctr(0x1000000);
		Cd.Vol = 0x6b;
		Opening_seq_no = 1;
		Opening_timer = 0;
		Opening_fade_no = 3;
		goto next_timer;
	case 1:
		if (Opening_timer == 0xf0) {
			Xa_play(1, 6);
		}
		if (Opening_timer == 0xfa) {
			Opening_vis_mask = 3;
			Opening_vis_set(7, 0);
		}
		if (Opening_timer != 0x20b) {
			goto next_timer;
		}
		Opening_vis_mask = 3;
		Opening_vis_set(0xb, 0);
		Opening_timer = 0;
		Opening_seq_no = 2;
		break;
	case 2:
		if (Opening_timer == 1) {
			Xa_play(1, 7);
		}
		if (Opening_timer == 0xb) {
			Opening_vis_mask = 0xc;
			Opening_vis_set(7, 0);
		}
		if (Opening_timer == 0xbe) {
			Xa_play(1, 8);
		}
		if (Opening_timer != 0x184) {
			goto next_timer;
		}
		Opening_vis_mask = 0xc;
		Opening_vis_set(0xb, 0);
		Memcpy(OPENING_BG_BUF, OPENING_TEX_BUF, 0x25800);
		Opening_bg_fade_in();
		Opening_timer = 0;
		Opening_seq_no = 3;
		break;
	case 3:
		if (Opening_timer == 0x80) {
			Xa_play(1, 9);
		}
		if (Opening_timer == 0x8a) {
			Opening_vis_mask = 0x30;
			Opening_vis_set(7, 0);
		}
		if (Opening_timer == 0x150) {
			Opening_vis_mask = 0x30;
			Opening_vis_set(0xb, 0);
		}
		if (Opening_timer != 0x18c) {
			goto next_timer;
		}
		Opening_bg_fade_out();
		Opening_bg_flg = 8;
		Opening_timer = 0;
		Opening_seq_no = 4;
		break;
	case 4:
		if (Opening_timer == 0x3c) {
			Xa_play(1, 10);
		}
		if (Opening_timer == 0x46) {
			Opening_vis_mask = 0xc0;
			Opening_vis_set(7, 0);
		}
		if (Opening_timer != 0x112) {
			goto next_timer;
		}
		Opening_vis_mask = 0xc0;
		Opening_vis_set(0xb, 0);
		Opening_timer = 0;
		Opening_seq_no = 5;
		break;
	case 5:
		if (Opening_timer == 1) {
			Xa_play(1, 0xb);
		}
		if (Opening_timer == 0xb) {
			Opening_vis_mask = 0x300;
			Opening_vis_set(7, 0);
		}
		if (Opening_timer != 0xfd) {
			goto next_timer;
		}
		Opening_vis_mask = 0x300;
		Opening_vis_set(0xb, 0);
		Memcpy(OPENING_BG_BUF, Opening_scene_tim_buf, 0x25800);
		Opening_bg_fade_in();
		Opening_timer = 0;
		Opening_seq_no = 6;
		break;
	case 6:
		if (Opening_timer == 0x80) {
			Xa_play(1, 0xc);
		}
		if (Opening_timer == 0x8a) {
			Opening_vis_mask = 0xc00;
			Opening_vis_set(7, 0);
		}
		if (Opening_timer == 0x133) {
			Opening_vis_mask = 0xc00;
			Opening_vis_set(0xb, 0);
		}
		if (Opening_timer == 0x205) {
			Snd_bgm_fade_ON(0x78, 0x18);
			Opening_bg_flg = 8;
			Opening_fade_no = 0;
			Opening_bg_fade_out();
			Opening_skip_ok = 0;
			Opening_trans_phase = 2;
		}
		if ((Opening_timer < 0x206) || (Fade_status(Opening_fade_no) == 0)) {
			goto next_timer;
		}
		Opening_vis_mask = 0;
		Opening_vis_set(0, 1);
		Opening_skip_ok = 1;
		Opening_seq_no = 7;
		Opening_timer = 0;
		break;
	case 7:
		if ((Opening_timer != 100) || (Fade_rtn != 0)) {
			goto next_timer;
		}
		G.Status_flg &= ~STAT_CINESCO;
		Init_movie_work(3);
		Opening_seq_no = 8;
		Opening_timer = 0;
		break;
	case 8:
		if ((G.System_flg & SYS_STR_MOVIE) != 0) {
			goto next_timer;
		}
		Opening_seq_no = 9;
		Opening_timer = 0;
		break;
	case 9:
		if (Opening_timer != 1) {
			goto next_timer;
		}
		Init_movie_work(0x10);
		Opening_seq_no = 10;
		Opening_timer = 0;
		break;
	case 10:
		if ((G.System_flg & SYS_STR_MOVIE) != 0) {
			goto next_timer;
		}
		Opening_seq_no = 0xb;
		Opening_timer = 0;
		break;
	case 0xb:
		if (Opening_timer == 10) {
			Opening_draw_mode = 3;
			Opening_scene_no = 4;
		}
		goto next_timer;
	default:
		goto next_timer;
	}
next_timer:
	Opening_timer++;
}

/* DS 0x801c1304 (Opening_timeline_c) */
/* STRICT */
VOID Opening_timeline_c(VOID)
{
	switch (Opening_seq_no) {
	case 0:
		Opening_fade_set(3, 0, 0xffffff, NULL);
		Snd_bgm_ctr(0x1000000);
		Cd.Vol = 0x6b;
		Opening_seq_no = 1;
		Opening_timer = 0;
		Opening_fade_no = 3;
		goto next_timer;
	case 1:
		if (Opening_timer == 0xf0) {
			Xa_play(1, 6);
		}
		if (Opening_timer == 0xfa) {
			Opening_vis_mask = 3;
			Opening_vis_set(7, 0);
		}
		if (Opening_timer != 0x20b) {
			goto next_timer;
		}
		Opening_vis_mask = 3;
		Opening_vis_set(0xb, 0);
		Opening_timer = 0;
		Opening_seq_no = 2;
		break;
	case 2:
		if (Opening_timer == 1) {
			Xa_play(1, 7);
		}
		if (Opening_timer == 0xb) {
			Opening_vis_mask = 0xc;
			Opening_vis_set(7, 0);
		}
		if (Opening_timer != 0x1b6) {
			goto next_timer;
		}
		Opening_vis_mask = 0xc;
		Opening_vis_set(0xb, 0);
		Opening_timer = 0;
		Opening_seq_no = 3;
		break;
	case 3:
		if (Opening_timer == 10) {
			Xa_play(1, 8);
		}
		if (Opening_timer == 0x14) {
			Opening_vis_mask = 0x30;
			Opening_vis_set(7, 0);
		}
		if (Opening_timer != 0x8c) {
			goto next_timer;
		}
		Opening_vis_mask = 0x30;
		Opening_vis_set(0xb, 0);
		Opening_timer = 0;
		Opening_seq_no = 4;
		break;
	case 4:
		if (Opening_timer == 1) {
			Xa_play(1, 9);
		}
		if (Opening_timer == 0xb) {
			Opening_vis_mask = 0xc0;
			Opening_vis_set(7, 0);
		}
		if (Opening_timer != 0x142) {
			goto next_timer;
		}
		Opening_vis_mask = 0xc0;
		Opening_vis_set(0xb, 0);
		Memcpy(OPENING_BG_BUF, OPENING_TEX_BUF, 0x25800);
		Opening_bg_fade_in();
		Opening_timer = 0;
		Opening_seq_no = 5;
		break;
	case 5:
		if (Opening_timer == 0x80) {
			Xa_play(1, 0xe);
		}
		if (Opening_timer != 0x151) {
			goto next_timer;
		}
		Opening_bg_fade_out();
		Opening_bg_flg = 8;
		Opening_timer = 0;
		Opening_seq_no = 6;
		break;
	case 6:
		if (Opening_timer == 0x5a) {
			Xa_play(1, 10);
		}
		if (Opening_timer == 100) {
			Opening_vis_mask = 0x300;
			Opening_vis_set(7, 0);
		}
		if (Opening_timer != 0x150) {
			goto next_timer;
		}
		Opening_vis_mask = 0x300;
		Opening_vis_set(0xb, 0);
		Opening_timer = 0;
		Opening_seq_no = 7;
		break;
	case 7:
		if (Opening_timer == 1) {
			Xa_play(1, 0xb);
		}
		if (Opening_timer == 0xb) {
			Opening_vis_mask = 0xc00;
			Opening_vis_set(7, 0);
		}
		if (Opening_timer != 0x10a) {
			goto next_timer;
		}
		Opening_vis_mask = 0xc00;
		Opening_vis_set(0xb, 0);
		Opening_timer = 0;
		Opening_seq_no = 8;
		break;
	case 8:
		if (Opening_timer == 1) {
			Xa_play(1, 0xc);
		}
		if (Opening_timer == 0xb) {
			Opening_vis_mask = 0x3000;
			Opening_vis_set(7, 0);
		}
		if (Opening_timer == 0x1b9) {
			Opening_vis_mask = 0x3000;
			Opening_vis_set(0xb, 0);
			Memcpy(OPENING_BG_BUF, Opening_scene_tim_buf, 0x25800);
			Opening_bg_fade_in();
		}
		if (Opening_timer == 0x1c3) {
			Opening_vis_mask = 0xc000;
			Opening_vis_set(7, 0);
		}
		if (Opening_timer == 0x2e2) {
			Opening_vis_mask = 0xc000;
			Opening_vis_set(0xb, 0);
		}
		if (Opening_timer != 0x300) {
			goto next_timer;
		}
		Opening_timer = 0;
		Opening_seq_no = 9;
		break;
	case 9:
		if (Opening_timer == 1) {
			Xa_play(1, 0xd);
		}
		if (Opening_timer == 0xb) {
			Opening_vis_mask = 0x30000;
			Opening_vis_set(7, 0);
		}
		if (Opening_timer == 0x181) {
			Opening_vis_mask = 0x30000;
			Opening_vis_set(0xb, 0);
		}
		if (Opening_timer == 0x253) {
			Snd_bgm_fade_ON(0x78, 0x18);
			Opening_bg_flg = 8;
			Opening_fade_no = 0;
			Opening_bg_fade_out();
			Opening_skip_ok = 0;
			Opening_trans_phase = 2;
		}
		if ((Opening_timer < 0x254) || (Fade_status(Opening_fade_no) == 0)) {
			goto next_timer;
		}
		Opening_vis_mask = 0;
		Opening_vis_set(0, 1);
		Opening_skip_ok = 1;
		Opening_seq_no = 10;
		Opening_timer = 0;
		break;
	case 10:
		if ((Opening_timer != 100) || (Fade_rtn != 0)) {
			goto next_timer;
		}
		G.Status_flg &= ~STAT_CINESCO;
		Init_movie_work(3);
		Opening_seq_no = 0xb;
		Opening_timer = 0;
		break;
	case 0xb:
		if ((G.System_flg & SYS_STR_MOVIE) != 0) {
			goto next_timer;
		}
		Opening_seq_no = 0xc;
		Opening_timer = 0;
		break;
	case 0xc:
		if (Opening_timer != 1) {
			goto next_timer;
		}
		Init_movie_work(0x10);
		Opening_seq_no = 0xd;
		Opening_timer = 0;
		break;
	case 0xd:
		if ((G.System_flg & SYS_STR_MOVIE) != 0) {
			goto next_timer;
		}
		Opening_seq_no = 0xe;
		Opening_timer = 0;
		break;
	case 0xe:
		if (Opening_timer == 10) {
			Opening_draw_mode = 3;
			Opening_scene_no = 4;
		}
		goto next_timer;
	default:
		goto next_timer;
	}
next_timer:
	Opening_timer++;
}

/* DS 0x801c1a0c (Opening_sprite_draw) */
/* STRICT */
VOID Opening_sprite_draw(VOID)
{
	UCHAR flg;
	INT u2;
	POLY_FT4 *p;
	INT count;
	OP_WORK *pSpr;
	SHORT y2;
	USHORT y;
	OP_MOJI_TBL *pTbl;
	SHORT tpage_add;
	USHORT x;
	INT v2;
	ULONG code_rgb;
	SHORT x2;

	/* scroll and blink phase counters (2ee0 / 2ee2) */
	if (Opening_scroll_cnt != 0) {
		Opening_scroll_cnt--;
		Opening_scroll_dy = 0;
	}
	else {
		Opening_scroll_cnt = 10;
		Opening_scroll_dy = -1;
	}
	if (Opening_blink_cnt != 0) {
		Opening_blink_cnt--;
		Opening_blink_dy = 0;
	}
	else {
		Opening_blink_cnt = 3;
		Opening_blink_dy = -1;
	}

	pSpr = Opening_sprite_cur;
	count = (INT)Opening_sprite_num;
	p = Opening_prim[G.Cbuf_id];
	do {
		count--;
		if ((pSpr->type & 0x10) != 0) {
			pSpr->flg = 0;
		}
		flg = pSpr->flg;
		if ((flg & 1) != 0) {
			/* types 3..15 reach the draw block without setting pTbl, x, y, tpage_add
			 * or code_rgb: the binary uses whatever the previous sprite left behind */
			switch (pSpr->type >> 4) {
			case 0:
				/* moji: fade in / fade out on the rgb value, optional scroll */
				pTbl = &Opening_moji_tbl[pSpr->no];
				if ((pSpr->flg & 4) != 0) {
					pSpr->rgb += 0x20202;
					if ((INT)pSpr->rgb > 0x60605f) {
						pSpr->rgb = 0x00606060;
						pSpr->flg &= 0xf9;
					}
				}
				if ((pSpr->flg & 8) != 0) {
					pSpr->rgb -= 0x20202;
					if ((INT)pSpr->rgb < 1) {
						pSpr->rgb = 0;
						pSpr->flg &= 0xf7;
					}
				}
				tpage_add = 0xa0;
				code_rgb = (ULONG)pSpr->rgb + 0x2e000000;
				if ((pSpr->flg & 0x10) != 0) {
					pSpr->y += Opening_scroll_dy;
				}
				x = pSpr->x;
				y = pSpr->y;
				break;
			case 1:
				/* picture: fixed grey, moved by x/y directly */
				pSpr->rgb = 0x00808080;
				pTbl = &Opening_pict_tbl[pSpr->no];
				if ((pSpr->flg & 8) != 0) {
					pSpr->flg = 0;
				}
				tpage_add = 0x20;
				x = pSpr->x;
				y = pSpr->y;
				code_rgb = (ULONG)pSpr->rgb + 0x2c000000;
				break;
			case 2:
				/* zoom moji: fade on rgb, w/h scaled by blink_dy, centred on screen */
				pTbl = &Opening_moji_tbl[pSpr->no];
				if ((pSpr->flg & 4) != 0) {
					pSpr->rgb += 0x20202;
					if ((INT)pSpr->rgb > 0x60605f) {
						pSpr->rgb = 0x00606060;
						pSpr->flg &= 0xf9;
					}
				}
				if ((pSpr->flg & 8) != 0) {
					pSpr->rgb -= 0x10101;
					if ((INT)pSpr->rgb < 1) {
						pSpr->rgb = 0;
						pSpr->flg &= 0xf7;
					}
				}
				tpage_add = 0xa0;
				code_rgb = (ULONG)pSpr->rgb + 0x2e000000;
				if ((pSpr->flg & 0x20) != 0) {
					pTbl->w = pTbl->w + Opening_blink_dy * -2;
					pTbl->h = pTbl->h + Opening_blink_dy * -2;
				}
				if ((pSpr->flg & 0x40) != 0) {
					pTbl->w = pTbl->w + Opening_blink_dy * 2;
					pTbl->h = pTbl->h + Opening_blink_dy * 2;
				}
				x = (0x140 - (INT)pTbl->w) / 2;
				y = (0xf0 - (INT)pTbl->h) / 2;
				break;
			}

			x2 = x + pTbl->w;
			y2 = y + pTbl->h;
			u2 = pTbl->u + pTbl->uw;
			v2 = pTbl->v + pTbl->vh;

			SetPolyFT4(p);
			*(ULONG *)&p->r0 = code_rgb;
			p->x0 = (SHORT)x;
			p->y0 = (SHORT)y;
			p->u0 = pTbl->u;
			p->v0 = pTbl->v;
			p->clut = pTbl->clut;
			p->x1 = (SHORT)x2;
			p->y1 = (SHORT)y;
			p->u1 = u2;
			p->v1 = pTbl->v;
			p->tpage = tpage_add + pTbl->tpage;
			p->x2 = (SHORT)x;
			p->y2 = (SHORT)y2;
			p->u2 = pTbl->u;
			p->v2 = v2;
			p->x3 = (SHORT)x2;
			p->y3 = (SHORT)y2;
			p->u3 = u2;
			p->v3 = v2;
			AddPrim(G.pOt1 + pSpr->ot, p);
			p++;
		}
		pSpr++;
	} while (count != 0);
}

/* DS 0x801c1f64 (Opening_vis_set) */
/* STRICT */
VOID Opening_vis_set(UCHAR Flg, UCHAR Clr_sw)
{
	UINT i;
	OP_WORK *pSpr;

	pSpr = Opening_sprite_cur;
	i = 0;
	do {
		if (((Opening_vis_mask >> i) & 1) != 0) {
			pSpr->flg = Flg;
		}
		else if (Clr_sw != 0) {
			pSpr->flg = 0;
		}
		if ((pSpr->type & 0x10) != 0) {
			pSpr->flg = 0;
		}
		i++;
		pSpr++;
	} while (i < (UINT)(INT)Opening_sprite_num);
}

/* DS 0x801c1fe0 (Opening_fade_set) */
/* STRICT */
VOID Opening_fade_set(INT Fade_no, USHORT Ctrl, ULONG Col, ULONG *pPos)
{
	OP_FADE *pF;
	ULONG wh_pack;
	ULONG rgb_code;

	pF = (OP_FADE *)((UCHAR *)Main.Fade + Fade_no * sizeof(OP_FADE));
	rgb_code = Col | ((ULONG)pF->T[0].code << 24);
	pF->Kido = (SHORT)Ctrl;
	*(ULONG *)&pF->T[0].r0 = rgb_code;
	*(ULONG *)&pF->T[1].r0 = rgb_code;
	if (pPos != NULL) {
		*(ULONG *)&pF->T[0].x0 = pPos[0];
		*(ULONG *)&pF->T[0].w = pPos[1];
		*(ULONG *)&pF->T[1].x0 = pPos[0];
		wh_pack = pPos[1];
	}
	else {
		wh_pack = 0x00f00140;
		*(ULONG *)&pF->T[0].x0 = 0;
		*(ULONG *)&pF->T[0].w = 0x00f00140;
		*(ULONG *)&pF->T[1].x0 = 0;
	}
	*(ULONG *)&pF->T[1].w = wh_pack;
}
