/*
 * MAIN.C - Main game loop and system module
 * Resident Evil 2 (SLUS-00748) decompilation
 * Source: D:\Bio2\prog\MAIN.C
 */

#include "TYPES.H"
#include "CONFIG.H"
#include "ROOM.H"
#include <LIBETC.H>
#include <LIBGPU.H>
#include <LIBGS.H>
#include <LIBGTE.H>
#include <LIBPAD.H>
#include <LIBPRESS.H>
#include <LIBSND.H>
#include <LIBSPU.H>
#include "MAIN.H"
#include "CD.H"
#include "DIESPR.H"
#include "LINE_SCR.H"
#include "MOJIDISP.H"
#include "MONITOR.H"
#include "MOVIE.H"
#include "PAD.H"
#include "PSP.H"
#include "SCE_AT.H"
#include "SND.H"
#include "SUB.H"
#include "TRANS.H"
#include "DIEDEMO.H"
#include "DOOR.H"
#include "SLD.H"
#include "FILECODE.H"
#include "flag.h"


/* BSS file index = RDT file index - 570 */
#define RDT_BSS_OFS	0x23a

/* DS 0x8009db44 (GsIDMATRIX): LIBGS unit matrix. Defined here in MAIN.C so PSYLINK does not pull
 * GS_123 from LIBGS.LIB. DS has it in .data immediately before LIGHTMATRIX. */
MATRIX GsIDMATRIX = {
	{ { 4096, 0, 0 }, { 0, 4096, 0 }, { 0, 0, 4096 } },
	{ 0, 0, 0 }
};

/* DS 0x8009db64 (LIGHTMATRIX): DS keeps it in .data with zero bytes, so it has an initialiser here. */
MATRIX LIGHTMATRIX = {
	{ { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 } },
	{ 0, 0, 0 }
};

/* DS 0x8009db84 (COLORMATRIX): DS keeps it in .data with zero bytes, so it has an initialiser here. */
MATRIX COLORMATRIX = {
	{ { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 } },
	{ 0, 0, 0 }
};

/* DS 0x8009dba4 (Pad_act_align): actuator alignment table for PadSetActAlign (PAD.C Pad_set). DS has it in
 * MAIN's .data directly after COLORMATRIX (0x8009db84-0x8009dba3); the two bytes after the table are alignment
 * padding before Curtain. */
UCHAR Pad_act_align[6] = {
	0x00, 0x01, 0xff, 0xff, 0xff, 0xff,	/* +0x0 */
};

/* DS 0x8009dbac (Curtain) */
TILE Curtain[2][2] = {
	{ { 0x00000000, 0x00, 0x00, 0x00, 0x00, 0x0000, 0x0000, 0x0140, 0x0018 }, { 0x00000000, 0x00, 0x00, 0x00, 0x00, 0x0000, 0x0000, 0x0140, 0x0018 } },
	{ { 0x00000000, 0x00, 0x00, 0x00, 0x00, 0x0000, 0x00d8, 0x0140, 0x0018 }, { 0x00000000, 0x00, 0x00, 0x00, 0x00, 0x0000, 0x00d8, 0x0140, 0x0018 } }
};

/* DS 0x800dfae0 (Main): main work area (struct tagMAIN, MAIN.H). Zero at start; DS allocates it with the
 * common symbols in .bss, so it has no initialiser here. */
tagMAIN Main;



/* DS stack frame: 0x40 bytes. s0..s4 are saved at sp+0x28..sp+0x38 and ra at sp+0x3c. sp+0x10 is the outgoing
 * fifth argument of two calls: the address of the "Paused" literal (DS 0x800109e0) for Print14 and the null RECT
 * pointer for SetDrawMode. rect is the only local kept in memory: it sits at sp+0x20..0x27, DS copies the 8 bytes of
 * ClearImageRect (DS 0x800109e8) into it with an lwl/lwr + swl/swr pair and passes sp+0x20 to ClearImage.
 * sp+0x14..0x1f is never written. */
/* DS 0x8002aee0 (main) */
/* STRICT */
void main(void)
{
	register tagMAIN *pMain;
	register tagGLOBAL *pG;
	RECT rect_unused;
	ULONG Fade_busy;

	Init_system();
	pMain = &Main;
	pG = &G;
	for (;;) {
frame_start:
		if (pMain->Pollhost_flg != 0) {
			trap(0x400);
		}
		pG->pOt0 = pG->Ot0[pG->Cbuf_id];
		pG->pOt1 = pG->Ot1[pG->Cbuf_id];
		pG->pOt2 = pG->Ot2[pG->Cbuf_id];
		pMain->pDb = pMain->Db + pG->Cbuf_id;
		ClearOTagR(pG->pOt0, 8);
		ClearOTagR(pG->pOt1, 0x400);
		ClearOTagR(pG->pOt2, 0x10);
		if (pG->Padd_data[0][0] == 0xff) {
			pG->Padd_data[0][3] = 0xff;
			pG->Padd_data[0][2] = 0xff;
			pG->Padd_data[1][3] = 0xff;
			pG->Padd_data[1][2] = 0xff;
		}
		if ((G.System_flg & SYS_RESET) != 0) goto frame_reset;
		do {
			if ((G.System_flg & SYS_IN_GAME) != 0 && Main.Bg_chg_flg == 0 && Game.Doordemo_flg == 0 &&
				*(USHORT *)&Cd.Cd_rtn_no == 0 && (G.Stop_flg & 0x1000000) == 0 &&
				(G.System_flg & (SYS_DOOR_PROCESS | SYS_ENDING | SYS_DEMO_MODE | SYS_STR_MOVIE)) == 0 &&
				(G.Status_flg & (STAT_CINESCO | 0x100000)) == 0 &&
				(Main.Padoff_stop_flg[1][0] != 0 || pG->Padd_data[0][0] == 0xff)) {
				if (pMain->Padoff_stop_flg[0][0] < 2) {
					if (pMain->Padoff_stop_flg[0][0] == 0) {
						AddPrim(pG->pOt0 + 1, Pause + pG->Cbuf_id);
						AddPrim(pG->pOt0 + 1, &pMain->Db[pG->Cbuf_id].Pause_Dm);
						Print14(0x87, 0x6b, 0, 0x4000, (UCHAR *)"Paused");
					}
					pMain->Padoff_stop_flg[0][0]++;
					if (Main.Padoff_stop_flg[1][0] != 0) {
						Snd_bgm_pause(0);
						goto frame_update;
					}
				} else {
					*(USHORT *)Main.Padoff_stop_flg[3] = *(USHORT *)Main.Padoff_stop_flg[2];
					*(USHORT *)Main.Padoff_stop_flg[2] = ~((pG->Padd_data[0][2] << 8) | pG->Padd_data[0][3]);
					if ((*(USHORT *)Main.Padoff_stop_flg[2] & 0x400) != 0) {
						*(USHORT *)Main.Padoff_stop_flg[2] |= 0x800;
					}
					*(USHORT *)Main.Padoff_stop_flg[3] = *(USHORT *)Main.Padoff_stop_flg[2] &
						(*(USHORT *)Main.Padoff_stop_flg[3] ^ *(USHORT *)Main.Padoff_stop_flg[2]);
					if ((*(USHORT *)Main.Padoff_stop_flg[3] & 0x800) != 0) {
						Snd_bgm_pause(1);
						Main.Padoff_stop_flg[1][0] = 0;
					}
					Act_mtr_lv[1] = 0;
					Act_mtr_lv[0] = 0;
					VSync(0);
					goto frame_start;
frame_reset:
					{
					/* DS 0x800109e8 (ClearImageRect): the initialiser template, in .rdata after the "Paused" literal */
					RECT rect = { 0x0000, 0x0000, 0x0140, 0x01e0 };

					pG->Padd1 = 0;
					DrawSync(0);
					VSync(0);
					ResetCallback();
					Cd.Cd_rtn_no = 0;
					Cd.Xa_rtn_no = 0;
					ClearImage((RECT *)&rect, 0, 0, 0);
					Bg_set_mode(2, 0);
					Task_kill(0);
					Task_kill(1);
					Task_kill(2);
					Snd_sys_init2();
					SsEnd();
					SsQuit();
					Snd_sys_init();
					Init_global();
					Main.Curtain_kido = 0;
					ClearOTagR(pG->pOt0, 8);
					ClearOTagR(pG->pOt1, 0x400);
					ClearOTagR(pG->pOt2, 0x10);
					Moji_mode_init();
					Trans_pointer_set();
					Task_lexecute(0, 0);
					goto frame_start;
					}
				}
			} else {
				pMain->Padoff_stop_flg[0][0] = 0;
				if (Main.Padoff_stop_flg[1][0] != 0) break;
			}
			Pad_set();
			if ((pG->Padd_trg & 0x800) == 0) break;
			Main.Padoff_stop_flg[1][0] = 1;
			*(USHORT *)Main.Padoff_stop_flg[2] = (USHORT)pG->Padd;
		} while (1);
		Main.Padoff_stop_flg[1][0] = 0;
frame_update:
		Trans_pointer_set();
		Moji_mode_init();
		Scheduler();
		pG->Status_flg &= ~(STAT_INSPECT | 0x100000);
		if ((G.System_flg & SYS_FADE_OUT) != 0) {
			Fade_busy = Fade_status(0);
			if (Fade_busy != 0) {
				DrawSync(0);
				PutDispEnv((DISPENV *)&(pMain->pDb)->Disp);
				SetDrawMode((DR_MODE *)&pMain->Fade[0].Dr_mode[pG->Cbuf_id], 1, 0, 0x40, (RECT *)0x0);
				Fade_adjust(0, 0x1f, 0x80808, (RECT *)0x0);
			}
			AddPrim(pG->pOt0, (void *)&pMain->Fade[0].T[pG->Cbuf_id]);
			AddPrim(pG->pOt0, (void *)&pMain->Fade[0].Dr_mode[pG->Cbuf_id]);
			pMain->Fade[0].Kido--;
			if ((int)((UINT)(USHORT)pMain->Fade[0].Kido << 0x10) < 0) {
				G.System_flg &= ~SYS_FADE_OUT;
			}
			DrawSync(0);
			VSync(0);
			DrawOTag(pG->pOt0 + 7);
		} else {
			Moji_trans_main();
			System_trans();
			Swap_Cbuff();
			Cd_system_control();
		}
	}
}

/* DS 0x800109f0, 0x800109f8, 0x80010a00: three format strings in MAIN's .rdata between the ClearImageRect template
 * and the "TEX TIM" literal of Init_main. No DS code references them. */
static const char Main_dbg_fmt0[] = "%2x:";
static const char Main_dbg_fmt1[] = "%d/%d";
static const char Main_dbg_fmt2[] = "B%2x:";

/* DS 0x8002b48c (Init_system) */
/* STRICT */
void Init_system(void)
{
	tagMAIN *pM;
	tagGLOBAL *pG;
	volatile UCHAR Rsv[24];
	/* retail frame is 0x40 (ra, s0, s1 saved); reserve 24 bytes so this frame matches, never read */

	pM = &Main;
	Init_scheduler();
	pG = &G;				/* DS keeps no address register across the calls: System_flg is a lui/lw ... lui/sw pair */
	pG->System_flg |= 0x40;
	ResetCallback();
	SetGraphDebug(0);
	InitGeom();
	Cd_init();
	SetDefDrawEnv((DRAWENV *)pM, 0, 0, 0x140, 0xf0);
	SetDefDrawEnv((DRAWENV *)&pM->Db[1].Draw, 0, 0xf0, 0x140, 0xf0);
	SetDefDispEnv((DISPENV *)&pM->Db[0].Disp, 0, 0xf0, 0x140, 0xf0);
	SetDefDispEnv((DISPENV *)&pM->Db[1].Disp, 0, 0, 0x140, 0xf0);
	pM->Db[1].Draw.dfe = 1;
	pM->Db[0].Draw.dfe = 1;
	pM->Db[1].Draw.dtd = 0;
	pM->Db[0].Draw.dtd = 0;
	InitCARD(0);
	StartCARD();
	_bu_init();
	pG = &G;				/* DS 0x8002b57c: a1 = G, a0 = G + 0x20cc, a1 = G + 0x20f0 */
	PadInitDirect((char *)pG->Padd_data, (char *)pG->Padd_data[1]);
	PadStartCom();
	SetDrawMode((DR_MODE *)&pM->Db[0].Curtain_Dm, 0, 0, 0xc0, (RECT *)0x0);
	SetDrawMode((DR_MODE *)&pM->Db[1].Curtain_Dm, 0, 0, 0xc0, (RECT *)0x0);
	SetDrawMode((DR_MODE *)&pM->Db[0].Pause_Dm, 0, 0, 0x80, (RECT *)0x0);
	SetDrawMode((DR_MODE *)&pM->Db[1].Pause_Dm, 0, 0, 0x80, (RECT *)0x0);
	Init_global();
	G.Cbuf_id = 0;
	Volume_Se = 100;
	Volume_Bgm = 100;
	G.Sound_mode = 0;
	pM->Key_idx = 0;
	*(ULONG *)&pM->Rect.x = 0;
	*(ULONG *)&pM->Rect.w = 0xf00140;
	Moji_init();
	Trans_work_init();
	Line_work_init();
	Task_execute(0, Init_main);
	Task_execute(1, InitGeom_func);
	Task_execute(2, InitGeom_func);
	ResetGraph(0);
}

/* DS 0x8002b6ac (InitGeom_func) */
/* STRICT */
void InitGeom_func(void)
{
	InitGeom();
	Task_exit();
}

/* DS 0x8002b6d4 (Init_main) */
void Init_main(void)
{
	register int i;
	register int j;
	register tagMAIN *pM = &Main;	/* register-starved: DS rematerialises &Main at each use */

	Snd_sys_init();
	InitGeom();
	Vram_clr(0, 0, 0x400, 0x200);
	SetDispMask(1);
	Bg_set_mode(2, 0);
	for (i = 0; i < 4; i++) {
		for (j = 0; j < 2; j++) {
			pM->Fade[i].T[j].x0 = 0;
			pM->Fade[i].T[j].y0 = 0;
			pM->Fade[i].T[j].w = 0x140;
			pM->Fade[i].T[j].h = 0xf0;
			SetTile(&pM->Fade[i].T[j]);
			SetSemiTrans(&pM->Fade[i].T[j], 1);
			(&pM->Fade[i].T[j])->r0 = 0, (&pM->Fade[i].T[j])->g0 = 0, (&pM->Fade[i].T[j])->b0 = 0;
		}
	}
	Task_sleep(1);
	Main.Padoff_stop_flg[0][1] = 0;
	Task_execute(1, Logo);
	while (!Main.Padoff_stop_flg[0][1])
		Task_sleep(1);
	Card_event_set();
	DecDCTReset(0);
	for (i = 0; i < 2; i++) {
		for (j = 0; j < 2; j++) {
			SetTile(&Curtain[i][j]);
			SetSemiTrans(&Curtain[i][j], 1);
		}
		SetTile(&Pause[i]);
		SetSemiTrans(&Pause[i], 1);
	}
	Cd_read(TEX_TIM, (ULONG *)0x8011a000, 1, (UCHAR *)"TEX TIM");	/* DS 0x8011A000 (Tex_tim_buf), addressed by constant */
	*(USHORT *)&G.Ctpage = 28;	/* Ctpage 28 and Cclut 0: one halfword store in DS */
	Mapping_tim((ULONG *)0x8011a000);
	G.Dummy8[0] = 0;
	G.Sound_mode = 0;
	Snd_sys_stereo(0);
	PadSetMainMode(0, 1, 2);
	G.Random = 0xd2706ca4;
	G.System_flg |= SYS_INTRO_PENDING;
	Task_lchain(0);
}

/* DS stack frame: 0x38 bytes. s0..s5 are saved at sp+0x18..sp+0x2c and ra at sp+0x30. No local variable lives in
 * the frame: sp+0x10 only carries the fifth argument (the height 0xf0) of the seven SetDefDrawEnv and
 * SetDefDispEnv calls. */
/* DS stack frame: 0x38 bytes. s0..s5 are saved at sp+0x18..sp+0x2c and ra at sp+0x30. No local variable lives in
 * the frame: sp+0x10 only carries the fifth argument (the height 0xf0) of the seven SetDefDrawEnv and
 * SetDefDispEnv calls. */
static LONG Scrl_h;
static LONG Scrl_ofs_y;
static RECT Scrl_rect;
static LONG Scrl_flg;
/* DS 0x8002b968 (Swap_Cbuff) */
void Swap_Cbuff(void)
{
	register tagMAIN *pMain = &Main;
	register tagGLOBAL *pG = &G;

	DrawSync(0);
	VSync(Main.Vloop);
	Snd_se_call();
	PutDrawEnv((DRAWENV *)&Main.pDb->Draw);
	PutDispEnv((DISPENV *)&Main.pDb->Disp);
	if (!(G.Status_flg & STAT_BG_HOLD) && G.SaveData.Cut_no != G.Next_cut_no)
		Main.Bg_chg_flg = 1;
	if (G.System_flg & SYS_STR_MOVIE)
		Movie();
	if (!pMain->Bg_mode) {
		if (pMain->Bg_chg_flg) {
			Bg_draw();
			G.Status_flg |= 0x100000;
			if (!pMain->Db[0].Draw.ofs[1]) {
				SetDefDrawEnv((DRAWENV *)&pMain->Db[0].Draw, 0, 240, 320, 240);
				SetDefDrawEnv((DRAWENV *)&pMain->Db[1].Draw, 0, 0, 320, 240);
				SetDefDispEnv((DISPENV *)&pMain->Db[0].Disp, 0, 0, 320, 240);
				SetDefDispEnv((DISPENV *)&pMain->Db[1].Disp, 0, 240, 320, 240);
			} else {
				SetDefDrawEnv((DRAWENV *)&pMain->Db[0].Draw, 0, 0, 320, 240);
				SetDefDrawEnv((DRAWENV *)&pMain->Db[1].Draw, 0, 240, 320, 240);
				SetDefDispEnv((DISPENV *)&pMain->Db[0].Disp, 0, 240, 320, 240);
				SetDefDispEnv((DISPENV *)&pMain->Db[1].Disp, 0, 0, 320, 240);
			}
			pMain->Db[0].Draw.dfe = pMain->Db[1].Draw.dfe = 1;
			pMain->Db[0].Draw.dtd = pMain->Db[1].Draw.dtd = 0;
			if (G.System_flg & SYS_STR_MOVIE) goto movie_draw;
			goto no_draw;
		}
		{
			register ULONG *pAdr;
			register ULONG *pAdr2;

			if (pG->Scrl_flg & 1) {
				pAdr = pG->pRoom->pScrl;
				pAdr2 = (ULONG *)0x80198000;	/* DS 0x80198000 (Bg_img_buf), addressed by constant */
			} else {
				pAdr = (ULONG *)0x80198000;	/* DS 0x80198000 (Bg_img_buf), addressed by constant */
				pAdr2 = pG->pRoom->pScrl;
			}
			if (pMain->Scrl_type) pAdr += 5;
			if (Scrl_ofs_y) {
				Scrl_rect.y = pMain->pDb->Draw.ofs[1];
				Scrl_rect.h = Scrl_ofs_y;
				LoadImage(&Scrl_rect, pAdr);
			}
			Scrl_rect.y = pMain->pDb->Draw.ofs[1] + Scrl_ofs_y;
			Scrl_rect.h = pG->Scrl_y;
			LoadImage(&Scrl_rect, pAdr2 + (Scrl_ofs_y + Scrl_h - pG->Scrl_y) * 160);
			Scrl_rect.y = pMain->pDb->Draw.ofs[1] + Scrl_ofs_y + pG->Scrl_y;
			Scrl_rect.h = Scrl_h - pG->Scrl_y;
			LoadImage(&Scrl_rect, pAdr + Scrl_ofs_y * 160);
			if (Scrl_h != 240) {
				Scrl_rect.y = pMain->pDb->Draw.ofs[1] + Scrl_ofs_y + Scrl_h;
				Scrl_rect.h = 240 - (Scrl_ofs_y + Scrl_h);
				LoadImage(&Scrl_rect, pAdr + (Scrl_ofs_y + Scrl_h) * 160);
			}
		}
	}
	if (pMain->Bg_mode == 2) {
		SetTile((TILE *)&pMain->pDb->Bg_clr);
		AddPrim(pG->pOt2 + 15, &pMain->pDb->Bg_clr);
	}
movie_draw:
	DrawOTag(pG->pOt2 + 15);
	DrawOTag(pG->pOt1 + 1023);
	DrawOTag(pG->pOt0 + 7);
no_draw:
	pG->Cbuf_id ^= 1;
	if (!(G.System_flg & SYS_STR_MOVIE)) pMain->Bg_chg_flg = 0;
}

/* DS 0x8002bda8 (Bg_set_mode) */
/* STRICT */
void Bg_set_mode(ULONG Mode, ULONG Rgb)
{
	tagMAIN *pMain;
	UINT i;

	/* pMain is loaded before the Bg_mode store: the store then addresses Main directly (lui at, sb) as in DS, and the loop indexes Db[i] from pMain (displacements 0x8c/0x90/0x94, pointer advanced by sizeof(DBUF) in the branch delay slot). */
	pMain = &Main;
	Main.Bg_mode = (UCHAR)Mode;
	if (Mode == 2) {
		for (i = 0; i < 2; i++) {
			/* DS fills the TILE with three word stores: r0/g0/b0/code, x0/y0, w/h. */
			*(ULONG *)&pMain->Db[i].Bg_clr.r0 = Rgb;
			*(ULONG *)&pMain->Db[i].Bg_clr.x0 = 0;
			*(ULONG *)&pMain->Db[i].Bg_clr.w  = 0xf00140;
		}
	}
}

/* Fixed RAM buffers addressed by constant in DS Bg_draw (the pointer variables Bs_buf, Bg_img_buf and Bg_tim_buf of MAIN.H hold the same values, DS does not read them here) */
#define BG_BS_BUF		0x80190000	/* DS 0x80190000 (Bs_buf) */
#define BG_BS_INFO_BASE	0x8018fff8	/* Bs_buf - 8: the BS_INFO entry is the last 8 bytes of the chunk */
#define BG_IMG_BUF		0x80198000	/* DS 0x80198000 (Bg_img_buf) */
#define BG_DCT_IN_BUF	0x80199e00	/* Bg_img_buf + 0x1e00 */
#define BG_TIM_BUF		0x801a5800	/* DS 0x801a5800 (Bg_tim_buf) */

/* DS 0x8002bdf4 (Bg_draw) */
void Bg_draw(void)
{
	register tagGLOBAL *pG = &G;
	register LONG i;
	register UCHAR *pBuf;
	register USHORT (*pBsize)[16];
	UCHAR Act[2];	/* saved Dual Shock actuator levels (stack bytes sp+0x10/0x11) */

	/* vibration is stopped while the background loads and restored at the end */
	Act[0] = Act_mtr_lv[0];
	Act[1] = Act_mtr_lv[1];
	Act_mtr_lv[1] = 0;
	Act_mtr_lv[0] = 0;
	if (Main.Bg_chg_flg == 2) goto redraw;

	pG->SaveData.Cut_no_old = pG->SaveData.Cut_no;
	pG->SaveData.Cut_no = pG->Next_cut_no;
	pG->Cccut = Ccut_search(pG->SaveData.Cut_no);

	do { } while (0);	/* empty loop construct at a code-less retail line: its loop notes end the first CSE block, so the G.System_flg constants below stay pG-relative (lw 14732(s2)) as in DS */

	if (!(G.System_flg & SYS_PSP_TRANS)) Psp_set();

	pBsize = (USHORT (*)[16])pG->pBs_size;

	if (G.System_flg & SYS_BS_READ_SKIP) {
		G.System_flg &= ~SYS_BS_READ_SKIP;
		goto tim_desld;
	}

	Cd.Check_sum_flg = 2;
	Cd.Fsize = pBsize[pG->SaveData.Room_no][pG->SaveData.Cut_no];
	Cd.Fno = ((short *)Rdt_tbl[pG->SaveData.Stage_no])[pG->SaveData.Room_no] - RDT_BSS_OFS;
	Cd.Fsum = ((UCHAR (*)[16])pG->pBs_check_sum)[pG->SaveData.Room_no][pG->SaveData.Cut_no];
	Cd.Fsector = (floc[Cd.Fno].sec_high << 16) + floc[Cd.Fno].sector + pG->SaveData.Cut_no * 32;
	Cd_read(Cd.Fno, (ULONG *)BG_BS_BUF, 2, (UCHAR *)"BS");
	Cd.Check_sum_flg = 0;
tim_desld:
	if (*(ULONG *)((UCHAR *)BG_BS_BUF + pBsize[pG->SaveData.Room_no][pG->SaveData.Cut_no] - 4)) {
		Desld_init((ULONG *)BG_TIM_BUF);
		i = *(ULONG *)((UCHAR *)BG_BS_BUF + pBsize[pG->SaveData.Room_no][pG->SaveData.Cut_no] - 8);
		pBuf = (UCHAR *)i;
		do {
			memcpy16((ULONG *)ScratchPad, (ULONG *)(pBuf + BG_BS_BUF), 0x400);
			pBuf += 0x400;
		} while (!Desld_proc());
		{
			register USHORT Tpage_clut = *(USHORT *)&pG->Ctpage;

			*(USHORT *)&G.Ctpage = 21;	/* Ctpage 21 and Cclut 0: one halfword store in DS */
			Mapping_tim((ULONG *)BG_TIM_BUF);
			*(USHORT *)&pG->Ctpage = Tpage_clut;
		}
	}
redraw:
	Rect_bg.x = 0;
	Rect_bg.y = Main.Rect.y = Main.pDb->Draw.ofs[1];

	DecDCTReset(0);
	DecDCToutCallback((void (*)())0x0);
	DecDCTvlc((ULONG *)BG_BS_BUF, (ULONG *)BG_DCT_IN_BUF);
	DecDCTin((ULONG *)BG_DCT_IN_BUF, 0);

	for (i = 0; i < 320; i += 16) {
		DecDCTout((ULONG *)BG_IMG_BUF, 0x780);
		DecDCToutSync(0);
		LoadImage(&Rect_bg, (ULONG *)BG_IMG_BUF);
		Rect_bg.x += 16;
	}

	StoreImage((RECT *)&Main.Rect, (ULONG *)BG_IMG_BUF);
	SetGeomScreen(pG->pRoom->pRcut[pG->SaveData.Cut_no].ViewR >> 7);
	Set_view(pG->pRoom->pRcut[pG->SaveData.Cut_no].View_p, pG->pRoom->pRcut[pG->SaveData.Cut_no].View_r);
	Act_mtr_lv[0] = Act[0];
	Act_mtr_lv[1] = Act[1];
}

/* DS stack frame: 0x28 bytes. s0 and s1 are saved at sp+0x18 and sp+0x1c and ra at sp+0x20. sp+0x10 carries the
 * fifth argument of the two SetDrawMode calls (the null RECT pointer); there is no other stack local. */
/* DS 0x8002c1a0 (Fade_set) */
/* STRICT */
void Fade_set(USHORT A0, short Add, ULONG Mask, ULONG Pri)
{
	FADE    *pF;
	USHORT Kido_bias;

	pF = &Main.Fade[(UCHAR)A0];	/* low byte of A0 selects the fade record; A0 >> 8 goes to Hrate */
	pF->Add   = Add;
	pF->Hrate = (USHORT)(LONG)(A0 >> 8);
	pF->Pri   = Pri;
	if ((Mask & 4) != 0) {
		pF->Mask_r = 0xff;
	} else {
		pF->Mask_r = 0;
	}
	pF->Mask_g = (Mask & 2) == 0 ? 0 : 0xff;
	if ((Mask & 1) != 0) {
		pF->Mask_b = 0xff;
	} else {
		pF->Mask_b = 0;
	}
	SetDrawMode((DR_MODE *)pF->Dr_mode, 1, 0, (UINT)pF->Hrate << 5, (RECT *)0x0);
	SetDrawMode((DR_MODE *)&pF->Dr_mode[1], 1, 0, (UINT)pF->Hrate << 5, (RECT *)0x0);
	/* Rect {0, 0, 0x140, 0xf0}: w and h go out as one word, then x and y */
	*(ULONG *)&pF->Rect.w = 0xf00140;
	*(ULONG *)&pF->Rect.x = 0;
	if (0 > (int)((SHORT)(SHORT)Add << 0x10)) {
		Kido_bias = -0x8000;
		pF->Kido = Add + Kido_bias;
	} else {
		pF->Kido = 0;
	}
}

/* DS addresses everything through one &Main.Fade[No] pointer, copies *Rect as two word moves and
   otherwise stores the default rect {0, 0, 0x140, 0xf0} as two word stores. */
/* DS 0x8002c2b0 (Fade_adjust) */
/* STRICT */
void Fade_adjust(ULONG No, ULONG Kido, ULONG Rgb, RECT *Rect)
{
	ULONG Color;
	UCHAR alpha;
	FADE *pF;

	pF = &Main.Fade[No];
	alpha = pF->T[0].code;
	pF->Kido = (short)Kido;
	Color = Rgb | (UINT)alpha << 0x18;
	*(ULONG *)&pF->T[G.Cbuf_id].r0 = Color;
	if (Rect != (RECT *)0x0) {
		*(ULONG *)&pF->Rect.x = *(ULONG *)&Rect->x;
		*(ULONG *)&pF->Rect.w = *(ULONG *)&Rect->w;
	} else {
		*(ULONG *)&pF->Rect.x = 0;
		*(ULONG *)&pF->Rect.w = 0xf00140;
	}
}

/* DS 0x8002c324 (Fade_off) */
/* STRICT */
void Fade_off(ULONG No)
{
	*(SHORT *)&Main.Fade[No].Kido = -1;
}

/* DS 0x8002c350 (Fade_status) */
/* STRICT */
ULONG Fade_status(ULONG No)
{
	return (UINT)(int)*(short *)&Main.Fade[No].Kido >> 0x1f;
}

/* DS 0x8002c378 (System_trans) */
void System_trans(void)
{
	register LONG i;
	register ULONG mask;
	register FADE *pF = Main.Fade;
	register tagGLOBAL *pG = &G;

	i = 4;
	do {
		if (pF->Kido >= 0) {
			mask = pF->Kido >> 7;

			pF->T[pG->Cbuf_id].r0 = pF->Mask_r & mask;
			pF->T[pG->Cbuf_id].g0 = pF->Mask_g & mask;
			pF->T[pG->Cbuf_id].b0 = pF->Mask_b & mask;
			pF->Kido += pF->Add;
			*(ULONG *)&pF->T[pG->Cbuf_id].x0 = *(ULONG *)&pF->Rect.x;
			*(ULONG *)&pF->T[pG->Cbuf_id].w = *(ULONG *)&pF->Rect.w;
			if (i < 2) {
				AddPrim(pG->pOt2 + pF->Pri, &pF->T[pG->Cbuf_id]);
				AddPrim(pG->pOt2 + pF->Pri, &pF->Dr_mode[pG->Cbuf_id]);
			} else {
				AddPrim(pG->pOt0 + pF->Pri, &pF->T[pG->Cbuf_id]);
				AddPrim(pG->pOt0 + pF->Pri, &pF->Dr_mode[pG->Cbuf_id]);
			}
		}
		pF++;
		i--;
	} while (i > 0);

	if (G.Status_flg & STAT_CINESCO) {
		if (Main.Curtain_kido < 0xF0) {
			Main.Curtain_kido += 0x10;
		}
	} else if (Main.Curtain_kido >= 0x10) {
		Main.Curtain_kido -= 0x10;
	}

	Curtain[0][pG->Cbuf_id].b0 = Curtain[0][pG->Cbuf_id].g0 = Curtain[0][pG->Cbuf_id].r0 =
		Curtain[1][pG->Cbuf_id].b0 = Curtain[1][pG->Cbuf_id].g0 = Curtain[1][pG->Cbuf_id].r0 =
		Main.Curtain_kido;

	if ((G.System_flg & SYS_DOOR_INIT) == 0) {
		if (Main.Curtain_kido) {
			AddPrim(pG->pOt0 + 4, &Curtain[0][pG->Cbuf_id]);
			AddPrim(pG->pOt0 + 4, &Curtain[1][pG->Cbuf_id]);
			AddPrim(pG->pOt0 + 4, &Main.pDb->Curtain_Dm);
		}
	}
}

/* DS 0x8002c610 (Init_global) */
/* STRICT */
void Init_global(void)
{
	Memclr(&G.Status_flg, 0x1419);
	/* Every fade level starts at Kido -1; retail loads -1 once into v0 and stores it to the four Fade Kido halves, Cut_no_old and Room_no_old */
	Main.Fade[0].Kido = -1;
	Main.Fade[1].Kido = -1;
	Main.Fade[2].Kido = -1;
	Main.Fade[3].Kido = -1;
	G.SaveData.Cut_no_old = -1;
	G.SaveData.Room_no_old = -1;
	/* Each pad table row is {0, 0, 0xff, 0xff}: one word store per row, as in retail */
	*(ULONG *)&G.Padd_data[0][0] = 0xffff0000;
	*(ULONG *)&G.Padd_data[1][0] = 0xffff0000;
	Moji.Mess_flg = 0;
	G.System_flg &= (SYS_EX_BATTLE | SYS_TIMER | SYS_TOFU_SURVIVOR | 0x8d0);
	G.SaveData.Key_idx = Main.Key_idx;
}

/* DS 0x8002c6b4 (Cut_check) */
/* STRICT */
ULONG Cut_check(ULONG Flg)
{
	tagGLOBAL *pG;
	VCUT *cp;

	pG = &G;
	for (cp = &pG->Cccut_next[1]; cp->Fcut == pG->Next_cut_no; cp++) {
		if (cp->Be_flg != 0 && (cp->nFloor == 0xFF || cp->nFloor == pG->Player.nFloor) &&
			Hit_ck_point4((VECTOR *)&pG->Player.Pos_x, cp) != 0) {
			Cut_change(cp->Tcut);
			return 1;
		}
	}
	if (Flg != 0) {
		Cut_change(pG->Next_cut_no);
		return 1;
	}
	return 0;
}

/* DS 0x8002c7ac (Cut_change) */
/* STRICT */
void Cut_change(ULONG Fc)
{
	G.Next_cut_no = (UCHAR)Fc;
	G.Cccut_next = Ccut_search(Fc);
}

/* DS 0x8002c7dc (Ccut_search) */
/* STRICT */
VCUT *Ccut_search(ULONG Fc)
{
	VCUT *pCcut;

	pCcut = (G.pRoom)->pVcut;
	while (pCcut->Fcut != Fc) {
		pCcut++;
	}
	return pCcut;
}

/* DS 0x8002c820 (Hit_ck_point4) */
ULONG Hit_ck_point4(VECTOR *p, VCUT *cp)
{
	register LONG x, y, a, b, c, d, e, f;

	e = cp->Xz[0][0];
	f = cp->Xz[0][1];
	x = p->vx - e;
	y = p->vz - f;
	a = cp->Xz[1][0] - e;
	b = cp->Xz[1][1] - f;
	c = cp->Xz[3][0] - e;
	d = cp->Xz[3][1] - f;
	if (a * y > b * x || c * y < d * x) return 0;
	x -= cp->Xz[2][0] - e;
	y -= cp->Xz[2][1] - f;
	a -= cp->Xz[2][0] - e;
	b -= cp->Xz[2][1] - f;
	c -= cp->Xz[2][0] - e;
	d -= cp->Xz[2][1] - f;
	if (a * y < b * x || c * y > d * x) return 0;
	return 1;
}

/* DS 0x8002c904 (Hit_ck_box) */
ULONG Hit_ck_box(VECTOR *p, BOX *q)
{
	if ((ULONG)(p->vx - q->X) > q->W || (ULONG)(p->vz - q->Z) > q->D) return 0;

	return 1;
}

/* DS 0x8002c94c (Card_event_set) */
/* STRICT */
void Card_event_set(void)
{
	EnterCriticalSection();
	Ev0 = OpenEvent(0xf4000001, 4, 0x2000, (long (*)())0x0);
	Ev1 = OpenEvent(0xf4000001, 0x100, 0x2000, (long (*)())0x0);
	Ev2 = OpenEvent(0xf4000001, 0x2000, 0x2000, (long (*)())0x0);
	Ev3 = OpenEvent(0xf4000001, 0x8000, 0x2000, (long (*)())0x0);
	Ev10 = OpenEvent(0xf0000011, 4, 0x2000, (long (*)())0x0);
	Ev11 = OpenEvent(0xf0000011, 0x100, 0x2000, (long (*)())0x0);
	Ev13 = OpenEvent(0xf0000011, 0x8000, 0x2000, (long (*)())0x0);
	ExitCriticalSection();
	EnableEvent(Ev0);
	EnableEvent(Ev1);
	EnableEvent(Ev2);
	EnableEvent(Ev3);
	EnableEvent(Ev10);
	EnableEvent(Ev11);
	EnableEvent(Ev13);
}

/* DS 0x8002cac4 (Logo) */
/* STRICT */
void Logo(void)
{
	Main.Scrl_type = 1;
	Bg_set_mode(0, 0);
	Cd_read(GWARNING_TIM, (unsigned long *)0x80198000, 0, (UCHAR *)"Warning");	/* Bg_img_buf (DS 0x80198000) */
	Fade_set(0x200, -0x400, 7, 0);
	while (Fade_status(0) == 0) {
		Task_sleep(1);
	}
	Main.Padoff_stop_flg[0][1] = 1;
	do {
		Task_sleep(1);
	} while (Main.Padoff_stop_flg[0][1] != 2);
	Fade_set(0x200, 0x400, 7, 0);
	while (Fade_status(0) == 0) {
		Task_sleep(1);
	}
	Main.Scrl_type = 0;
	Bg_set_mode(2, 0);
	Main.Padoff_stop_flg[0][1] = 0;
	Task_exit();
}

/* DS 0x8009dbec (Pause) */
TILE Pause[2] = {
	{ 0x00000000, 0x00, 0x00, 0x00, 0x00, 0x0000, 0x0000, 0x0140, 0x00f0 },
	{ 0x00000000, 0x00, 0x00, 0x00, 0x00, 0x0000, 0x0000, 0x0140, 0x00f0 }
};

/* DS 0x8009dc0c (Scrl_h) */
static LONG Scrl_h = 240;

/* DS 0x8009dc10 (Scrl_ofs_y): scroll offset of the visible block */
static LONG Scrl_ofs_y = 0;

/* DS 0x8009dc14 (Scrl_rect): the RECT Swap_Cbuff sends to LoadImage */
static RECT Scrl_rect = { 0, 0, 320, 240 };

/* DS 0x8009dc1c (Scrl_flg): unused word */
static LONG Scrl_flg = 0;

/* DS 0x8009dc20 (Rect_bg) */
RECT Rect_bg = { 0x0000, 0x0000, 0x0010, 0x00f0 };

/* DS 0x800cc1e8 (G) */
tagGLOBAL G;

/* DS GsWSMATRIX, GsMWSMATRIX: LIBGS world-screen matrices. Defined here so PSYLINK does not pull
 * GS_123 from LIBGS.LIB (GS_123 also provides GsIDMATRIX2, GsWSMATRIX_ORG, Gssub_make_matrix
 * which DS does not use). */
MATRIX GsWSMATRIX;
MATRIX GsMWSMATRIX;

/* DS 0x800d7698 (Ev0) */
ULONG Ev0;

/* DS 0x800d7828 (Ev1) */
ULONG Ev1;

/* DS 0x800d782c (Ev2) */
ULONG Ev2;

/* DS 0x800d7830 (Ev3) */
ULONG Ev3;

/* DS 0x800d8cd4 (Ev10) */
ULONG Ev10;

/* DS 0x800d8cdc (Ev11) */
ULONG Ev11;

/* DS 0x800d8ce0 (Ev13) */
ULONG Ev13;
