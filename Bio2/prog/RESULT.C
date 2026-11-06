/*
 * RESULT.C - Result screen task: score, rank and text display
 * Resident Evil 2 (SLUS-00748) decompilation
 * Source: D:\Bio2\prog\RESULT.C
 */
#include "TYPES.H"
#include "MAIN.H"
#include "CONFIG.H"
#include "SLD.H"
#include <ASM.H>
#include <LIBGPU.H>
#include <LIBGS.H>
#include <LIBGTE.H>
#include <LIBSND.H>
#include <MALLOC.H>
#include "RESULT.H"
#include "CD.H"
#include "DIESPR.H"
#include "MAIN.H"
#include "MONITOR.H"
#include "SND.H"
#include "ST_SUB00.H"
#include "SUB.H"
#include "DIEDEMO.H"
#include "DOOR.H"
#include "FILECODE.H"
#include "flag.h"

/* Result overlay work table (declared extern in RESULT.H) */

/* DS 0x8015981C (Result_str_buf) */
UCHAR Result_str_buf[164] = {
	0x1a, 0x1a, 0x27, 0x1a, 0x1a, 0x27, 0x1a, 0x1a, 0xff, 0x1a, 0x1a, 0x27, 0x1a, 0x1a, 0x27, 0x1a,
	0x1a, 0xff, 0x1a, 0x1a, 0x27, 0x1a, 0x1a, 0x27, 0x1a, 0x1a, 0xff, 0x1a, 0x1a, 0x27, 0x1a, 0x1a,
	0x27, 0x1a, 0x1a, 0xff, 0x1a, 0x1a, 0x27, 0x1a, 0x1a, 0x27, 0x1a, 0x1a, 0xff, 0x1a, 0x1a, 0x27,
	0x1a, 0x1a, 0x27, 0x1a, 0x1a, 0xff, 0x1a, 0x1a, 0x27, 0x1a, 0x1a, 0x27, 0x1a, 0x1a, 0xff, 0x1a,
	0x1a, 0x27, 0x1a, 0x1a, 0x27, 0x1a, 0x1a, 0xff, 0x1a, 0x1a, 0x27, 0x1a, 0x1a, 0x27, 0x1a, 0x1a,
	0xff, 0x1a, 0x1a, 0x27, 0x1a, 0x1a, 0x27, 0x1a, 0x1a, 0xff, 0x1a, 0x1a, 0x27, 0x1a, 0x1a, 0x27,
	0x1a, 0x1a, 0xff, 0x1a, 0x1a, 0x27, 0x1a, 0x1a, 0x27, 0x1a, 0x1a, 0xff, 0x0b, 0x04, 0x0e, 0x0d,
	0xff, 0x02, 0x0b, 0x00, 0x08, 0x11, 0x04, 0xff, 0x00, 0x03, 0x00, 0xff, 0x02, 0x07, 0x11, 0x08,
	0x12, 0xff, 0x0d, 0x0e, 0x29, 0x03, 0x00, 0x13, 0x00, 0xff, 0x0b, 0x15, 0x1b, 0xff, 0x0b, 0x15,
	0x1c, 0xff, 0x0b, 0x15, 0x1d, 0xff, 0x2e, 0xff, 0x2f, 0xff, 0x30, 0xff, 0x31, 0xff, 0x3d, 0xff,
	0x3e, 0xff, 0x41, 0xff,
};

/* DS 0x801598C0 (Result_str_ofs) */
USHORT Result_str_ofs[28] = {
	0x0000, 0x0009, 0x0012, 0x001b, 0x0024, 0x002d, 0x0036, 0x003f,
	0x0048, 0x0051, 0x005a, 0x0063, 0x006c, 0x0071, 0x0078, 0x007c,
	0x0082, 0x008a, 0x008e, 0x0092, 0x0096, 0x0098, 0x009a, 0x009c,
	0x009e, 0x00a0, 0x00a2, 0x0000,
};

/* DS 0x801598F8 (Result_row_y) */
USHORT Result_row_y[3] = {
	0x0060, 0x003c, 0x0030,
};

/* DS 0x80159900 (Result_row_y2) */
USHORT Result_row_y2[3] = {
	0x0000, 0x0092, 0x006a,
};

/* DS 0x80159908 (Result_time_ofs) */
USHORT Result_time_ofs[12] = {
	0x0012, 0x0024, 0x0030, 0x003a,
	0x000f, 0x001e, 0x0028, 0x0030,
	0x000c, 0x0018, 0x0020, 0x0026,
};

/* DS 0x80159920 (Result_glyph) */
UCHAR Result_glyph[66][4] = {
	{ 0x00, 0x00, 0x0d, 0x0e }, { 0x0f, 0x00, 0x0d, 0x0e }, { 0x1d, 0x00, 0x0d, 0x0e }, { 0x2b, 0x00, 0x0d, 0x0e },
	{ 0x3a, 0x00, 0x0b, 0x0e }, { 0x47, 0x00, 0x0b, 0x0e }, { 0x54, 0x00, 0x0e, 0x0e }, { 0x71, 0x20, 0x0c, 0x0e },
	{ 0x66, 0x00, 0x06, 0x0e }, { 0x80, 0x20, 0x0a, 0x0e }, { 0x70, 0x00, 0x0d, 0x0e }, { 0x7f, 0x00, 0x0b, 0x0e },
	{ 0x8c, 0x00, 0x0e, 0x0e }, { 0x9a, 0x00, 0x0d, 0x0e }, { 0xa8, 0x00, 0x0e, 0x0e }, { 0xb7, 0x00, 0x0b, 0x0e },
	{ 0x8c, 0x20, 0x0e, 0x0e }, { 0xc5, 0x00, 0x0d, 0x0e }, { 0xd4, 0x00, 0x0a, 0x0e }, { 0xe1, 0x00, 0x0c, 0x0e },
	{ 0xee, 0x00, 0x0d, 0x0e }, { 0x00, 0x0e, 0x0e, 0x0e }, { 0x0e, 0x0e, 0x0e, 0x0e }, { 0x1c, 0x0e, 0x0e, 0x0e },
	{ 0x2a, 0x0e, 0x0e, 0x0e }, { 0x9c, 0x20, 0x0a, 0x0e }, { 0x38, 0x0e, 0x0e, 0x0e }, { 0x46, 0x0e, 0x0e, 0x0e },
	{ 0x54, 0x0e, 0x0e, 0x0e }, { 0x62, 0x0e, 0x0e, 0x0e }, { 0x70, 0x0e, 0x0e, 0x0e }, { 0x7e, 0x0e, 0x0e, 0x0e },
	{ 0x8c, 0x0e, 0x0e, 0x0e }, { 0x9a, 0x0e, 0x0e, 0x0e }, { 0xa8, 0x0e, 0x0e, 0x0e }, { 0xb6, 0x0e, 0x0e, 0x0e },
	{ 0xc4, 0x0e, 0x0a, 0x0e }, { 0xd5, 0x0e, 0x08, 0x0e }, { 0xe0, 0x0e, 0x0e, 0x0e }, { 0xf0, 0x0e, 0x0a, 0x0e },
	{ 0x98, 0x20, 0x0a, 0x0e }, { 0xf1, 0x20, 0x08, 0x0e }, { 0x00, 0x20, 0x2a, 0x0e }, { 0x38, 0x20, 0x2a, 0x0e },
	{ 0x00, 0x2e, 0x2a, 0x0e }, { 0x2a, 0x30, 0x2a, 0x0e }, { 0x00, 0x4c, 0x68, 0x24 }, { 0x88, 0x50, 0x68, 0x14 },
	{ 0x54, 0x30, 0x8c, 0x08 }, { 0x00, 0x70, 0xc8, 0x18 }, { 0x01, 0x3e, 0x0b, 0x0b }, { 0x0e, 0x3e, 0x0b, 0x0b },
	{ 0x1d, 0x3e, 0x0b, 0x0b }, { 0x2c, 0x3e, 0x0b, 0x0b }, { 0x38, 0x3e, 0x0b, 0x0b }, { 0x47, 0x3e, 0x0b, 0x0b },
	{ 0x54, 0x3e, 0x0b, 0x0b }, { 0x62, 0x3e, 0x0b, 0x0b }, { 0x70, 0x3e, 0x0b, 0x0b }, { 0x7f, 0x3e, 0x0b, 0x0b },
	{ 0xf0, 0x10, 0x0a, 0x0c }, { 0x00, 0x88, 0x50, 0x0c }, { 0x50, 0x88, 0x48, 0x0c }, { 0xa6, 0x20, 0x0d, 0x0e },
	{ 0x8c, 0x3e, 0x0b, 0x0b }, { 0x00, 0x98, 0x99, 0x14 },
};

/* DS 0x80159A28 (Result_state_tbl) */
VOID *Result_state_tbl[4] = {
	(VOID *)Result_init,	/* 0: RESULT::801580cc */
	(VOID *)Result_fade_wait,	/* 1: RESULT::801581ac */
	(VOID *)Result_main,	/* 2: RESULT::801581dc */
	(VOID *)Result_exit,	/* 3: RESULT::801583e0 */
};

/* DS 0x80159A38 (Result_sel_tbl) */
VOID *Result_sel_tbl[4] = {
	(VOID *)Result_sel_rtn,	/* 0: RESULT::80158218 */
	(VOID *)Result_rank_main,	/* 1: RESULT::80158240 */
	(VOID *)Result_score_main,	/* 2: RESULT::8015829c */
	(VOID *)Result_bgm_end,	/* 3: RESULT::80158310 */
};


/* DS 0x80159A48 (Result_prim): 2 x 128 POLY_FT4 = 10240 bytes, one buffer per G.Cbuf_id */
static POLY_FT4 Result_prim[2][128];

/* The frame timer, state index and selector index of the result screen. DS packs them in four bytes (Result_timer
 * 0x8015C248, Result_state 0x8015C24A, Result_sel 0x8015C24B). CONFIRMED (not just inferred) via Ghidra HTTP
 * disassembly of the real retail binary across all 10 functions that touch any of the three: every one of them
 * addresses the field it needs with its OWN fresh lui+immediate relocation against Result_ctl+offset -- e.g.
 * Result_sel_rtn is "lui at,0x8016 / sb v0,-0x3db5(at)" (Sel, offset 3), Result_rank_main is "lui
 * at,0x8016 / sb v0,-0x3db6(at)" (State, offset 2) -- and NEVER reuses an already-live base register for a
 * second field, even within the same function/same basic block (Result_task's own zero-clear of
 * Timer/State/Sel is the clearest case: it loads s0 = &Result_ctl for the Timer store, then redoes two
 * MORE fresh lui's for State and Sel instead of using the already-live s0+2/s0+3 -- this compiler's -O2 does
 * not CSE separate struct-field stores to a static struct across statements, so a struct and "3 separate
 * globals" are CODEGEN-INDISTINGUISHABLE here; a true 3-separate-globals rewrite was tried and reverted --
 * see note below, this stays a struct because the struct is what keeps the four bytes packed with no gaps).
 * NOTE (tried and reverted): replacing this struct with three independent top-level statics does NOT
 * reproduce DS's packed layout under this compiler -- each separate scalar static (even UCHAR) lands in its
 * own 4-byte-aligned bss slot (confirmed empirically: a 3-global version measured Timer/State/Sel 4 bytes
 * apart each, not DS's packed +0/+2/+3), costing +8 bytes of bss and moving the file further from retail's
 * size, not closer. The struct is the only representation that both packs correctly AND matches retail's
 * per-field relocation pattern once the SOURCE avoids hoisting a field pointer before other fields' stores
 * (see Result_task below for the one place that mattered). */
typedef struct {
	SHORT Timer;	/* +0, DS 0x8015C248 (Result_timer) */
	UCHAR State;	/* +2, DS 0x8015C24A (Result_state), index into Result_state_tbl */
	UCHAR Sel;	/* +3, DS 0x8015C24B (Result_sel), index into Result_sel_tbl */
	UCHAR Pad[4];	/* +4, DS 0x8015C24C. The comment above Result_moji below (retail source,
			 * src-retail/prog/result.c) says this exact span -- 0x8015C24C..0x8015C24F --
			 * is "never referenced by the overlay". Confirmed independently from this file's
			 * own bss size: with no pad here at all, this build's bss came out exactly 4 bytes
			 * (1 word) short of DS, which pushed Result_moji, and the file's size/every later
			 * overlay address, 4 bytes early. Content/meaning unknown; kept only for size. */
} RESULT_CTL;

/* DS 0x8015C248 (Result_ctl) */
static RESULT_CTL Result_ctl;

/* DS 0x8015C250 (Result_moji) */
static RESULT_MOJI Result_moji[32];

/* Result screen task. Result_state_tbl runs one state per frame (init, fade wait, main, BGM end, exit)
 * and the loop stops when the state reaches 4. The task holds slot 0 suspended while it runs. */
/* DS 0x80158020 (Result_task) */
/* CODEGEN: retail stores State and Sel "absolutely" (its own fresh lui+immediate, confirmed via Ghidra
 * HTTP disassembly of the real retail binary) instead of reusing the Timer base register +2/+3, costing
 * DS 1 extra word (43 vs this file's 42) even though both reach the same three addresses -- this
 * compiler's -O2 does not CSE separate struct-field stores to a static struct across statements,
 * so it is not about struct-vs-globals (tried a 3-separate-globals rewrite and reverted, see the
 * comment above Result_ctl) and not about hoisting pState before the clears either (tried moving
 * the pState assignment after Task_suspend, exactly matching DS's sequencing -- byte-for-byte
 * identical output either way). This 1-word/4-byte shortfall is the start of the constant address
 * offset every later lui/addiu in this file shows relative to DS; confirmed intractable at the C
 * level, not retried without new evidence. */
VOID Result_task(VOID)
{
	UCHAR *pState;

	Result_ctl.Timer = 0;
	Result_ctl.State = 0;
	Result_ctl.Sel = 0;
	Task_suspend(0);
	pState = &Result_ctl.State;
	do {
		((VOID (*)(VOID))Result_state_tbl[*pState])();
		Result_moji_draw();
		Task_sleep(1);
	} while (*pState < 4);
	Task_signal(0);
	Task_exit();
}

/* DS 0x801580cc (Result_init) */
/* STRICT */
VOID Result_init(VOID)
{
	RESULT_MOJI *pMoji;

	pMoji = &Result_moji[31];
	Main.Vloop = 0;
	/* clears Flg of entries 31 down to 0 (loop ends at the address of entry -1) */
	do {
		pMoji->Flg = 0;
		pMoji--;
	} while (pMoji != &Result_moji[-1]);
	Bg_set_mode(2, 0);
	Cd_read(RESULT_TIM, (ULONG *)0x80198000 /* DS 0x80198000 (Bg_img_buf) */, 0, (UCHAR *)"Result");
	Task_sleep(1);
	Cd_read(RES_MOJI_TIM, (ULONG *)0x8011a000 /* DS 0x8011a000 (Tex_tim_buf) */, 0, (UCHAR *)"Result Moji");
	*(USHORT *)&G.Ctpage = 0x1b15;
	Mapping_tim((ULONG *)0x8011a000 /* DS 0x8011a000 (Tex_tim_buf) */);
	Task_sleep(1);
	Fade_set(0x200, -0x200, 7, 1);
	Main.Scrl_type = 1;
	Bg_set_mode(0, 0);
	Result_ctl.State = 1;
}

/* DS 0x801581ac (Result_fade_wait) */
/* STRICT */
VOID Result_fade_wait(VOID)
{
	if (Fade_status(0) != 0) {
		Result_ctl.State = 2;
	}
}

/* DS 0x801581dc (Result_main) */
/* STRICT */
VOID Result_main(VOID)
{
	((VOID (*)(VOID))Result_sel_tbl[Result_ctl.Sel])();
}

/* DS 0x80158218 (Result_sel_rtn) */
/* STRICT */
VOID Result_sel_rtn(VOID)
{
	RESULT_EX *pEx;

	pEx = (RESULT_EX *)G.ExData;
	if (pEx->Valid != 0) {
		Result_ctl.Sel = 2;
	}
	else {
		Result_ctl.Sel = 1;
	}
}

/* Rank page: once the rank timeline has finished, a confirm press (pad mask 0x8e0) fades out and moves
 * to state 3. */
/* DS 0x80158240 (Result_rank_main) */
/* STRICT */
VOID Result_rank_main(VOID)
{
	ULONG done;

	done = Result_rank_timeline();
	if (done != 0 && (G.Padd1_trg & 0x8e0) != 0) {
		Fade_set(0x200, 0x400, 7, 1);
		Result_ctl.State = 3;
	}
}

/* Score page: after the score timeline finishes, a confirm press (pad mask 0x8e0) starts the result BGM fade
 * and fades the screen, then waits 0x5a frames (Result_ctl.Timer) in selection 3. */
/* DS 0x8015829c (Result_score_main) */
/* STRICT */
VOID Result_score_main(VOID)
{
	ULONG done;

	done = Result_score_timeline();
	if (done != 0 && (G.Padd1_trg & 0x8e0) != 0) {
		Snd_bgm_fade_ON(0x5a, 0x18);
		Fade_set(0x200, 0x400, 7, 1);
		Result_ctl.Sel = 3;
		Result_ctl.Timer = 0x5a;
	}
}

/* Wait for the fade, clear the Result_moji slots, then count Result_ctl.Timer down. When the timer runs out
 * the BGM sequencer is reset to its defaults (main and sub bank 0xff, full volume) and the state moves to 3. */
/* DS 0x80158310 (Result_bgm_end) */
/* STRICT */
VOID Result_bgm_end(VOID)
{
	SHORT old;
	SHORT *pTimer;
	RESULT_MOJI *pMoji = &Result_moji[31];

	if (Fade_status(0) != 0) {
		do {
			pMoji->Flg = 0;
			pMoji--;
		} while (pMoji != &Result_moji[-1]);
		Bg_set_mode(2, 0);
	}
	pTimer = &Result_ctl.Timer;
	old = *pTimer;
	*pTimer = old - 1;
	if (old <= 0) {
		G.pFree_work = RESULT_FREE_WORK_BASE;
		pBgm->Main = 0xff;
		pBgm->Sub = 0xff;
		Seq_ctr[0].Ctrl = 0;
		Seq_ctr[0].Vol.left = 100;
		Seq_ctr[0].Vol.right = 100;
		Snd_bgm_main();
		Result_ctl.State = 3;
	}
}

/* DS 0x801583e0 (Result_exit) */
/* STRICT */
VOID Result_exit(VOID)
{
	RESULT_EX *pEx;
	RESULT_MOJI *pMoji;

	pMoji = &Result_moji[31];
	if (Fade_status(0) != 0) {
		pEx = (RESULT_EX *)G.ExData;
		if (pEx->Valid != 0) {
			Bg_set_mode(2, 0);
		}
		Fade_set(0x200, 0, 7, 1);
		Fade_adjust(0, 0x7fff, 0xffffff, NULL);
		if (pEx->Valid != 0) {
			Result_inittbl_load();
			pEx->Valid = 0;
			G.SaveData.Save_cnt = 0xffff;
			G.SaveData.Dummy[1] = pEx->Variant;
			G.SaveData.Save_area = pEx->Variant + 0x12;
			G.SaveData.Sce_timer = (pEx->Cur_rec == 1) ? 2 : 3;
			G.Player.Id = 0x10;
			Main.Scrl_type = 0;
			G.System_flg |= SYS_ENDING;
			Task_lexecute(1, 1);
			Task_sleep(1);
			Main.Scrl_type = 1;
			G.System_flg &= ~SYS_ENDING;
		}
		else {
			/* clears Flg of entries 31 down to 0 (loop ends at the address of entry -1) */
			do {
				pMoji->Flg = 0;
				pMoji--;
			} while (pMoji != &Result_moji[-1]);
		}
		Result_ctl.State = 4;
	}
}

/* Claims the first free entry (or the one-past-end slot at 0x8015C3C4 when the
 * table is full, as the original does) and fills it from X, Y, string and mode. */
/* DS 0x8015855c (Result_moji_set) */
/* STRICT */
VOID Result_moji_set(LONG X, LONG Y, UCHAR Str_no, ULONG Mode)
{
	RESULT_MOJI *pMoji;
	RESULT_MOJI *pEnd;

	pMoji = Result_moji;
	pEnd = pMoji + 31;
	/* Bottom-tested search for a free slot (Flg == 0); when all 31 are in use the walk ends at pEnd, as in DS. */
Loop:
	if (pMoji->Flg != 0) {
		pMoji++;
		if (pMoji != pEnd) {
			goto Loop;
		}
	}

	pMoji->Flg |= RESULT_MOJI_USE;
	pMoji->Ot_no = (UCHAR)(Mode >> 8);
	pMoji->Dummy = (UCHAR)(Mode >> 16);
	pMoji->X = X;
	pMoji->Y = Y;
	pMoji->Str_no = Str_no;
	pMoji->Rgb = 0x00808080;

	if ((Mode & 0x80) == 0) {
		if ((Mode & 1) != 0) {
			pMoji->Flg |= RESULT_MOJI_F1;
		}
		if ((Mode & 2) != 0) {
			pMoji->Rgb = 0;
			pMoji->Flg |= RESULT_MOJI_FADE_IN;
		}
		else if ((Mode & 4) != 0) {
			pMoji->Flg |= RESULT_MOJI_FADE_OUT;
		}
		else if ((Mode & 8) != 0) {
			pMoji->Rgb = 0;
			pMoji->Flg |= RESULT_MOJI_FADE_IN | RESULT_MOJI_FAST;
		}
	}
}

/* Ramps each active entry's colour, then emits one POLY_FT4 per glyph into
 * Result_prim[G.Cbuf_id] and adds it to the OT at G.pOt1 + Ot_no. */
/* DS 0x80158634 (Result_moji_draw) */
VOID Result_moji_draw(VOID)
{
	RESULT_MOJI *pMoji;
	POLY_FT4 *pPrim;
	UCHAR *pStr;
	LONG code;
	LONG rgb;
	LONG semi;
	UCHAR Ot;
	USHORT x;
	USHORT y;
	USHORT x2;
	USHORT y2;
	UCHAR u2;
	UCHAR v2;
	UCHAR *pGlyph;

	pPrim = Result_prim[G.Cbuf_id];
	pMoji = Result_moji;
	do {
		if (pMoji->Flg != 0) {
			if ((pMoji->Flg & RESULT_MOJI_USE) == 0) {
				continue;
			}

			code = 0x2c000000;
			pStr = &Result_str_buf[Result_str_ofs[pMoji->Str_no]];
			Ot = pMoji->Ot_no;
			if ((pMoji->Flg & RESULT_MOJI_FADE_OUT) != 0) {
				pMoji->Rgb -= 0x80808;
				code = 0x2e000000;
				if ((pMoji->Flg & RESULT_MOJI_FAST) == 0) {
					pMoji->Rgb -= 0x80808;
					if ((LONG)pMoji->Rgb < 0x80808) {
						pMoji->Rgb = 0;
						pMoji->Flg = 0;
						goto Next;
					}
				}
				else {
					pMoji->Rgb -= 0x40404;
					if ((LONG)pMoji->Rgb < 0x404040) {
						pMoji->Flg = (pMoji->Flg & 0xf7) | RESULT_MOJI_FADE_IN;
					}
				}
			}

			if ((pMoji->Flg & RESULT_MOJI_FADE_IN) != 0) {
				code = 0x2e000000;
				if ((pMoji->Flg & RESULT_MOJI_FAST) != 0) {
					pMoji->Rgb += 0x40404;
				}
				else {
					pMoji->Rgb += 0x80808;
				}
				if ((LONG)pMoji->Rgb > 0x80807f) {
					pMoji->Flg |= RESULT_MOJI_HOLD;
					pMoji->Flg &= 0xfb;
					if ((pMoji->Flg & RESULT_MOJI_FAST) != 0) {
						pMoji->Flg |= RESULT_MOJI_FADE_OUT;
					}
					else {
						pMoji->Rgb = 0x00808080;
					}
					code = 0x2c000000;
				}
			}

			rgb = pMoji->Rgb;
			x = pMoji->X;
			y = pMoji->Y;
			code += rgb;
			while (*pStr != 0xff) {
				pGlyph = Result_glyph[*pStr];
				x2 = x + pGlyph[2];
				y2 = y + pGlyph[3];
				u2 = pGlyph[0] + pGlyph[2];
				v2 = pGlyph[1] + pGlyph[3];

				SetPolyFT4(pPrim);
				pPrim->x0 = x;
				*(LONG *)&pPrim->r0 = code;
				pPrim->y0 = y;
				pPrim->u0 = pGlyph[0];
				pPrim->v0 = pGlyph[1];
				pPrim->clut = GetClut(0, 0x1fb);
				pPrim->x1 = x2;
				pPrim->y1 = y;
				pPrim->u1 = u2;
				pPrim->v1 = pGlyph[1];
				pPrim->tpage = GetTPage(1, 0, 0x140, 0x100);
				pPrim->x2 = x;
				pPrim->y2 = y2;
				pPrim->u2 = pGlyph[0];
				pPrim->v2 = v2;
				pPrim->x3 = x2;
				pPrim->y3 = y2;
				pPrim->u3 = u2;
				pPrim->v3 = v2;
				if ((pMoji->Flg & RESULT_MOJI_FADE_IN) == 0) {
					semi = (pMoji->Flg >> 1) & 1;
				}
				else {
					semi = 1;
				}
				do {
					SetSemiTrans(pPrim, semi);
				} while (0);
				pStr++;
				AddPrim(G.pOt1 + Ot, pPrim++);
				x += pGlyph[2];
			}
		}
Next:
		pMoji++;
	} while (pMoji != &Result_moji[31]);
}

/* Returns 1 once Result_ctl.Timer passes 0x5A. */
/* DS 0x801589e4 (Result_rank_timeline) */
/* STRICT */
ULONG Result_rank_timeline(VOID)
{
	switch (Result_ctl.Timer) {
	case 0:
		Result_moji_set(0x6c, 8, 0x14, 0x100);
		break;
	case 0x1e:
		Result_rank_name_set();
		break;
	case 0x3c:
		Result_rank_time_set();
		break;
	}

	if (Result_ctl.Timer > 0x5a) {
		return 1;
	}
	Result_ctl.Timer++;
	return 0;
}

/* DS 0x80158a9c (Result_rank_name_set) */
/* STRICT */
VOID Result_rank_name_set(VOID)
{
	RESULT_EX *pEx;
	UCHAR name[3];
	UCHAR label[3];
	UCHAR variant;
	ULONG i;
	ULONG y0;
	ULONG y1;

	pEx = (RESULT_EX *)G.ExData;
	for (i = 0; i < 3; i++) {
		name[i] = pEx->Rec[i].Rank + 0xc;
		label[i] = (UCHAR)(i + 0x11);
	}

	variant = pEx->Variant;
	y0 = Result_row_y[variant];
	y1 = Result_row_y2[variant];

	switch (variant) {
	case 2:
		if (pEx->Rec[2].Recorded != 0) {
			Result_moji_set(0x20, 0xb0, name[2], 0x102);
		}
		Result_moji_set(0x20, 0xa0, label[2], 0x102);
		/* fall through */
	case 1:
		if (pEx->Rec[1].Recorded != 0) {
			Result_moji_set(0x20, y1 + 0x10, name[1], 0x102);
		}
		Result_moji_set(0x20, y1, label[1], 0x102);
		/* fall through */
	case 0:
		if (pEx->Rec[0].Recorded != 0) {
			Result_moji_set(0x20, y0 + 0x10, name[0], 0x102);
		}
		Result_moji_set(0x20, y0, label[0], 0x102);
		break;
	}
}

/* DS 0x80158bfc (Result_rank_time_set) */
/* STRICT */
VOID Result_rank_time_set(VOID)
{
	RESULT_EX *pEx;
	ULONG off[4];
	ULONG sum[3];
	ULONG i;
	ULONG j;
	ULONG y0;
	ULONG y1;

	pEx = (RESULT_EX *)G.ExData;
	for (i = 0; i < 3; i++) {
		sum[i] = 0;
		for (j = 0; j < 3; j++) {
			sum[i] += pEx->Rec[i].Time[j];
		}
	}

	y0 = Result_row_y[pEx->Variant];
	y1 = Result_row_y2[pEx->Variant];
	for (i = 0; i < 4; i++) {
		off[i] = Result_time_ofs[pEx->Variant * 4 + i];
	}

	switch (pEx->Variant) {
	case 2:
		Result_moji_set(0xac, 0xa2, (UCHAR)Result_time_moji_set(pEx->Rec[2].Time[0], 8), 0x102);
		Result_moji_set(0xac, 0xae, (UCHAR)Result_time_moji_set(pEx->Rec[2].Time[1], 9), 0x102);
		Result_moji_set(0xac, 0xba, (UCHAR)Result_time_moji_set(pEx->Rec[2].Time[2], 10), 0x102);
		Result_moji_set(0x92, 0xc2, 0x16, 0x102);
		Result_moji_set(0xa0, 200, (UCHAR)Result_time_moji_set(sum[2], 11), 0x102);
		/* fall through */
	case 1:
		Result_moji_set(0xac, y1, (UCHAR)Result_time_moji_set(pEx->Rec[1].Time[0], 4), 0x102);
		Result_moji_set(0xac, y1 + off[0], (UCHAR)Result_time_moji_set(pEx->Rec[1].Time[1], 5), 0x102);
		Result_moji_set(0xac, y1 + off[1], (UCHAR)Result_time_moji_set(pEx->Rec[1].Time[2], 6), 0x102);
		Result_moji_set(0x92, y1 + off[2], 0x16, 0x102);
		Result_moji_set(0xa0, y1 + off[3], (UCHAR)Result_time_moji_set(sum[1], 7), 0x102);
		/* fall through */
	case 0:
		Result_moji_set(0xac, y0, (UCHAR)Result_time_moji_set(pEx->Rec[0].Time[0], 0), 0x102);
		Result_moji_set(0xac, y0 + off[0], (UCHAR)Result_time_moji_set(pEx->Rec[0].Time[1], 1), 0x102);
		Result_moji_set(0xac, y0 + off[1], (UCHAR)Result_time_moji_set(pEx->Rec[0].Time[2], 2), 0x102);
		Result_moji_set(0x92, y0 + off[2], 0x16, 0x102);
		Result_moji_set(0xa0, y0 + off[3], (UCHAR)Result_time_moji_set(sum[0], 3), 0x102);
		break;
	}
}

/* Returns 1 once Result_ctl.Timer passes 0xC8. Text is placed by timer value. */
/* DS 0x80158ef4 (Result_score_timeline) */
/* CODEGEN/BUG FIX (root-caused via src-retail/prog/result.c statement-by-statement plus a direct instruction-
 * for-instruction disassembly comparison of this function in both builds, not just Ghidra's decompile):
 * retail's actual source does NOT fold cases 0x1e/0x3c/0x5a/0x78 through a shared tail_x/tail_y/tail_glyph
 * triple at all -- each case calls Result_moji_set(x,y,glyph,0x102) INLINE with its own literal/computed
 * arguments and then plain "break"s, the same as every other case. The single shared "jal Result_moji_set"
 * Ghidra's decompile shows (and which the previous wave read as proof the SOURCE must pre-build the merge)
 * is CCPSX's OWN cross-jump pass finding that these four cases' FINAL call happens to be byte-identical
 * (same callee, same 4th argument 0x102, only a0/a1/a2 differ and those are set immediately beforehand) --
 * the exact same "decompile shows a merge that is not in the source" trap already closed for Title_game_init
 * in wave 20. Pre-building the merge by hand was worse than a missed byte-match: it was a live FUNCTIONAL
 * BUG. A C switch with no "default:" falls through, when no case matches, to whatever follows the switch
 * body -- and this file's "Result_moji_set(tail_x, tail_y, tail_glyph, 0x102);" sat directly there,
 * unguarded, so on every frame where Result_ctl.Timer matched none of 0/0x1e/0x3c/0x5a/0x78/0x96/0xb4
 * (the large majority of frames) this called Result_moji_set with three fully UNINITIALIZED locals.
 * Confirmed directly: disassembling this build's own compiled output showed the "Timer doesn't match
 * 0 or 0x1e" fallthrough path jumping straight into the shared tail-call block, where retail's real
 * binary jumps straight to the Timer-check epilogue instead, calling nothing. Restoring retail's literal
 * repeated-call shape below removes the bug and also lets CCPSX re-discover the SAME narrow, single-call
 * cross-jump merge retail's compiler found (confirmed by re-disassembling this function after the change:
 * the four cases' final calls land on one shared "jal", exactly matching DS), closing 1 of this function's
 * 2 missing words (the other is the separate mode_glyph switch fix just below). Together these close the
 * function's own 2-word/8-byte oversize that had been silently shifting every function/global from here
 * to EOF by -8 on top of Result_task's separate, already-closed -4. */
ULONG Result_score_timeline(VOID)
{
	RESULT_EX *pEx;
	RESULT_REC *pRec;
	ULONG rec_total;
	ULONG run_total;
	ULONG i;
	UCHAR mode_glyph;
	UCHAR rec_glyph;
	UCHAR rank_glyph;

	pEx = (RESULT_EX *)G.ExData;
	rec_glyph = pEx->Cur_rec + 0x10;
	pRec = &pEx->Rec[(UCHAR)(pEx->Cur_rec - 1)];
	rank_glyph = pRec->Rank + 0xc;
	rec_total = 0;
	run_total = 0;
	for (i = 0; i < 3; i++) {
		rec_total += pRec->Time[i];
		run_total += pEx->Run[i];
	}

	/* the original leaves mode_glyph unset when Mode > 3. Retail's source reads this one field as the
	 * raw global "G.ExData.Mode" instead of through pG (every other ExData field in this function, both
	 * before and after this switch, goes through the pointer) -- confirmed via Ghidra HTTP disassembly
	 * of the real retail binary: this is the only ExData access in the whole function with its own fresh
	 * lui+lbu against G's absolute address instead of reusing the already-live base register. Re-applying
	 * the cast straight to G.ExData here (not through pEx) reproduces that one-off redundant address
	 * computation; reading it through pEx like every other field costs this function a real word. */
	switch (((RESULT_EX *)G.ExData)->Mode) {
	case 0:
		mode_glyph = 0x0c;
		break;
	case 1:
		mode_glyph = 0x0d;
		break;
	case 2:
		mode_glyph = 0x0e;
		break;
	case 3:
		mode_glyph = 0x0f;
		break;
	}

	switch (Result_ctl.Timer) {
	case 0:
		Result_moji_set(0x6c, 8, 0x14, 0x100);
		break;
	case 0x1e:
		Result_moji_set(0x20, 0x30, 0x18, 0x102);
		Result_moji_set(0x20, 0x40, rec_glyph, 0x102);
		if (pRec->Recorded != 0) {
			Result_moji_set(0x20, 0x50, rank_glyph, 0x102);
		}
		Result_moji_set(0xac, 0x30, (UCHAR)Result_time_moji_set(pRec->Time[0], 0), 0x102);
		Result_moji_set(0x20, 0x84, 0x19, 0x102);
		Result_moji_set(0x20, 0x94, rec_glyph, 0x102);
		Result_moji_set(0x20, 0xa4, mode_glyph, 0x102);
		Result_moji_set(0xac, 0x84, (UCHAR)Result_time_moji_set(pEx->Run[0], 4), 0x102);
		break;
	case 0x3c:
		Result_moji_set(0xac, 0x40, (UCHAR)Result_time_moji_set(pRec->Time[1], 1), 0x102);
		Result_moji_set(0xac, 0x94, (UCHAR)Result_time_moji_set(pEx->Run[1], 5), 0x102);
		break;
	case 0x5a:
		Result_moji_set(0xac, 0x50, (UCHAR)Result_time_moji_set(pRec->Time[2], 2), 0x102);
		Result_moji_set(0xac, 0xa4, (UCHAR)Result_time_moji_set(pEx->Run[2], 6), 0x102);
		break;
	case 0x78:
		Result_moji_set(0x90, 0x5a, 0x16, 0x102);
		Result_moji_set(0x90, 0xae, 0x16, 0x102);
		break;
	case 0x96:
		Result_moji_set(0xa0, 0x62, (UCHAR)Result_time_moji_set(rec_total, 3), 0x102);
		Result_moji_set(0xa0, 0xb6, (UCHAR)Result_time_moji_set(run_total, 7), 0x10a);
		break;
	case 0xb4:
		if (pEx->Cur_rec == 3) {
			Result_moji_set(0x60, 0xcc, 0x1a, 0x109);
		}
		else if (pEx->Variant < pEx->Cur_rec) {
			Result_moji_set(0x40, 0xcc, 0x17, 0x109);
			pEx->Variant++;
		}
		if (run_total < rec_total || pRec->Recorded == 0) {
			Result_moji_set(0x28, 0xb4, 0x15, 0x109);
			*(USHORT *)&pRec->Rank = pEx->Mode;
			pRec->Recorded = 1;
			pRec->Time[0] = pEx->Run[0];
			pRec->Time[1] = pEx->Run[1];
			pRec->Time[2] = pEx->Run[2];
		}
		break;
	}

	if (Result_ctl.Timer > 0xc8) {
		return 1;
	}
	Result_ctl.Timer++;
	return 0;
}

/* Writes an "HH:MM:SS" glyph string (60 Hz frame count input) into string Slot
 * and returns Slot. Slots 3, 7 and 11 use the alternate glyph set. */
/* DS 0x8015934c (Result_time_moji_set) */
/* Wave-19's "redundant reload" theory (kept here for the record) turned out not to be the gap: a direct
 * disassembly of OUR OWN build (via DUMPOBJ on RESULT.OBJ plus a decode of OBJ\PSX\BUILD\RESULT.BIN) shows
 * the lhu-every-store pattern was ALREADY present on our side, identical in shape to DS -- both sides reload
 * Result_str_ofs[Slot] from memory for every single character store. That was never the difference.
 *
 * The real gap, found by reading F:\Games\BioHazard\Bio2\SLUS_00748\src\src-retail\prog\result.c (the
 * project's byte-matching retail source) statement-by-statement against this function: retail's source
 * shape differs from what was here in three ways, all restored below --
 *   1) hour/min/sec/h10/h1/m10/m1/s10/s1 are SHORT in retail, not LONG-with-a-cast; rem is declared with
 *      its initializer ("ULONG rem = Time;"), not assigned later; and retail's declaration order is
 *      hour,min,sec,h10,h1,m10,m1,s10,s1,rem (rem LAST), not rem right after sec.
 *   2) retail's arithmetic for the normal-time case interleaves differently and uses compound ops/modulo:
 *      "rem -= hour*216000; min = rem/3600; h10 = hour/10; rem -= min*3600; sec = rem/60; h1 = hour%10;
 *      m10 = min/10; m1 = min%10; s10 = sec/10; s1 = sec%10;" -- not min/sec computed first, h10/h1/m10
 *      computed after, nor the subtraction form for the ones digits.
 *   3) retail's hour>=100 branch (the "###" / ";;;" glyph case) ends with its OWN "return Slot;" right
 *      after the inner Slot==3||7||11 if/else, instead of falling through to share the function's final
 *      return with the hour<100 path. With this early return, that if/else + return is a small, self-
 *      contained subtree, and CCPSX's own jump/cross-jump pass then merges the two branches' identical
 *      position-3/4/6/7 store instructions (lui/addu/sb -- identical regardless of which branch set a0/a1)
 *      into one shared tail reached by a jump from the earlier branch and by fall-through from the later
 *      one, which plain-C register pressure analysis alone would not have predicted. Restoring the early
 *      return (and nothing else about the stores themselves -- same values, same order, same offsets) lets
 *      the compiler find that same merge on our side. This closed the function exactly to DS's 289 words;
 *      no __asm__ barrier was needed anywhere. */
ULONG Result_time_moji_set(ULONG Time, ULONG Slot)
{
	SHORT hour;
	SHORT min;
	SHORT sec;
	SHORT h10;
	SHORT h1;
	SHORT m10;
	SHORT m1;
	SHORT s10;
	SHORT s1;
	ULONG rem = Time;

	if (Time) {
		hour = Time / 216000;
		if (hour >= 100) {
			if (Slot == 3 || Slot == 7 || Slot == 11) {
				Result_str_buf[Result_str_ofs[Slot] + 0] = 0x23;
				Result_str_buf[Result_str_ofs[Slot] + 1] = 0x23;
				Result_str_buf[Result_str_ofs[Slot] + 3] = 0x1f;
				Result_str_buf[Result_str_ofs[Slot] + 4] = 0x23;
				Result_str_buf[Result_str_ofs[Slot] + 6] = 0x1f;
				Result_str_buf[Result_str_ofs[Slot] + 7] = 0x23;
			}
			else {
				Result_str_buf[Result_str_ofs[Slot] + 0] = 0x3b;
				Result_str_buf[Result_str_ofs[Slot] + 1] = 0x3b;
				Result_str_buf[Result_str_ofs[Slot] + 3] = 0x37;
				Result_str_buf[Result_str_ofs[Slot] + 4] = 0x3b;
				Result_str_buf[Result_str_ofs[Slot] + 6] = 0x37;
				Result_str_buf[Result_str_ofs[Slot] + 7] = 0x3b;
			}
			return Slot;
		}
		else {
			rem -= hour * 216000;
			min = rem / 3600;
			h10 = hour / 10;
			rem -= min * 3600;
			sec = rem / 60;
			h1 = hour % 10;
			m10 = min / 10;
			m1 = min % 10;
			s10 = sec / 10;
			s1 = sec % 10;
			if (Slot == 3 || Slot == 7 || Slot == 11) {
				Result_str_buf[Result_str_ofs[Slot] + 0] = h10 + 0x1a;
				Result_str_buf[Result_str_ofs[Slot] + 1] = h1 + 0x1a;
				Result_str_buf[Result_str_ofs[Slot] + 3] = m10 + 0x1a;
				Result_str_buf[Result_str_ofs[Slot] + 4] = m1 + 0x1a;
				Result_str_buf[Result_str_ofs[Slot] + 6] = s10 + 0x1a;
				Result_str_buf[Result_str_ofs[Slot] + 7] = s1 + 0x1a;
			}
			else {
				Result_str_buf[Result_str_ofs[Slot] + 0] = h10 + 0x32;
				Result_str_buf[Result_str_ofs[Slot] + 1] = h1 + 0x32;
				Result_str_buf[Result_str_ofs[Slot] + 2] = 0x3c;
				Result_str_buf[Result_str_ofs[Slot] + 3] = m10 + 0x32;
				Result_str_buf[Result_str_ofs[Slot] + 4] = m1 + 0x32;
				Result_str_buf[Result_str_ofs[Slot] + 5] = 0x3c;
				Result_str_buf[Result_str_ofs[Slot] + 6] = s10 + 0x32;
				Result_str_buf[Result_str_ofs[Slot] + 7] = s1 + 0x32;
			}
		}
	}
	else {
		if (Slot == 3 || Slot == 7 || Slot == 11) {
			Result_str_buf[Result_str_ofs[Slot] + 0] = 0x3f;
			Result_str_buf[Result_str_ofs[Slot] + 1] = 0x3f;
			Result_str_buf[Result_str_ofs[Slot] + 3] = 0x3f;
			Result_str_buf[Result_str_ofs[Slot] + 4] = 0x3f;
			Result_str_buf[Result_str_ofs[Slot] + 6] = 0x3f;
			Result_str_buf[Result_str_ofs[Slot] + 7] = 0x3f;
		}
		else {
			Result_str_buf[Result_str_ofs[Slot] + 0] = 0x40;
			Result_str_buf[Result_str_ofs[Slot] + 1] = 0x40;
			Result_str_buf[Result_str_ofs[Slot] + 2] = 0x3c;
			Result_str_buf[Result_str_ofs[Slot] + 3] = 0x40;
			Result_str_buf[Result_str_ofs[Slot] + 4] = 0x40;
			Result_str_buf[Result_str_ofs[Slot] + 5] = 0x3c;
			Result_str_buf[Result_str_ofs[Slot] + 6] = 0x40;
			Result_str_buf[Result_str_ofs[Slot] + 7] = 0x40;
		}
	}
	return Slot;
}

/* DS 0x801597d0 (Result_inittbl_load) */
/* STRICT */
VOID Result_inittbl_load(VOID)
{
	Cd_read(INIT_TBL_DAT, (ULONG *)0x8011a000 /* DS 0x8011a000 (Tex_tim_buf) */, 0, (UCHAR *)"Init tbl");
	memcpy16((ULONG *)&G.SaveData, RESULT_SAVE_INIT_SRC, 0x798);
}
