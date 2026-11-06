/*
 * PAD.C - Controller input and vibration module
 * Resident Evil 2 (SLUS-00748) decompilation
 * Source: D:\Bio2\prog\PAD.C
 */
#include "TYPES.H"
#include <LIBGPU.H>
#include <LIBPAD.H>
#include <MALLOC.H>
#include "MOJIDISP.H"
#include "MAIN.H"
#include "PAD.H"
#include "CONFIG.H"
#include "ESP_R.H"
#include "PLAYER.H"
#include "PL_WEP.H"
#include "SCE2.H"
#include "flag.h"

/* DS 0x800c3b40 (Pad_type_old): PAD's whole .bss block in DS (object statics come before the commons), so it is a
 * file static. */
static UCHAR Pad_type_old;

/* DS 0x800e898c (Pl_stk_in) */
UCHAR Pl_stk_in;

/* DS 0x800e8984 (Pad_device_now): pad mode of port 1 from the pad driver (4 digital, 7 analog). Zero at start; DS
 * allocates it with the common symbols in .bss, so it has no initialiser here. */
UCHAR Pad_device_now;

/* Vibration request queues: DS 0x800eaad8 (small motor), 0x800eac28 (large motor). DS allocates them with the
 * common symbols (not in PAD's .bss block), so they are uninitialised globals. */
/* DS 0x800eaad8 (Vib_stack0) */
VIB_REQ Vib_stack0[33];
/* DS 0x800eac28 (Vib_stack1) */
VIB_REQ Vib_stack1[33];

/* Last request slot handed out for the small / large motor queue */
/* DS 0x800a268c (Vib_cur0) */
static VIB_REQ *Vib_cur0 = Vib_stack0;
/* DS 0x800a2690 (Vib_cur1) */
static VIB_REQ *Vib_cur1 = Vib_stack1;

/* DS 0x800a2694 (s__800a2694): pad speed scale, indexed by Ana_mode (12 bytes). Read by the PLAYER.C walk, run, back-walk
 * and turn routines; DS has it in PAD's .data, between Vib_cur1 and Key_type. */
UCHAR  s__800a2694[12] = {
	0x00, 0x10, 0x1f, 0x2d, 0x3a, 0x48, 0x52, 0x5a,
	0x5e, 0x62, 0x69, 0x00,
};

/* DS 0x800a26a0 */
USHORT Key_type[3][16] = {
	{ 0x1000, 0x2000, 0x4000, 0x8000, 0x1000, 0x4000, 0x0040, 0x0040, 0x0008, 0x0080, 0x8000, 0x2000, 0x0040, 0x0010, 0x0020, 0x0000 },
	{ 0x1000, 0x2000, 0x4000, 0x8000, 0x1000, 0x4000, 0x0040, 0x0040, 0x0008, 0x0080, 0x8000, 0x2000, 0x0040, 0x0090, 0x0020, 0x0000 },
	{ 0x1000, 0x2000, 0x4000, 0x8000, 0x1000, 0x4000, 0x0040, 0x0040, 0x0008, 0x0080, 0x8000, 0x2000, 0x0040, 0x0010, 0x0020, 0x0000 },
};

/* DS 0x80038bbc (Pad_set) */
void Pad_set(void)
{
	static int   Stp_bak = 0;	/* G.Stop_flg saved while the game is stopped, DS 0x800a2700 (.data) */
	static UCHAR Key_wait = 1;	/* key-repeat countdown, DS 0x800a2704 (.data, initial value 1) */

	ULONG  Pad_new;				/* value stored to G.Padd by the shared store at padd_store: normal mode or demo playback */
	UINT   Vib = Vib;		/* PadInfoMode(0,2,0); DS leaves it unset (s1) when PadGetState < 2 */
	UINT   State;				/* DS compares it unsigned (sltiu) */
	UCHAR  Cnt;					/* key-bit loop counter */
	UCHAR  Stk_x = Stk_x;			/* analog stick X, Padd_data[0][6] (mode 7 only; unset otherwise in DS) */
	UCHAR  Stk_y = Stk_y;			/* analog stick Y, Padd_data[0][7] (mode 7 only; unset otherwise in DS) */
	UCHAR  Stk_act = Stk_act;			/* stick pushed outside centre this frame */
	LONG   Stk_div;					/* Stk_x as a signed int for the divide by 8 (DS divides as signed int) */
	LONG   Stk_div2;				/* same for the right-hand divide */
	UCHAR  Pow0;				/* small-motor power from SetPadActData */
	UCHAR  Pow1;				/* large-motor power from SetPadActData */
	register GLOBAL *pG = &G;		/* DS keeps the address of G in s4 and reaches G.Dummy8_3 (beyond 32 KB) through it */

	Pl_stk_in = 0;
	State = PadGetState(0);
	if (1 < State)
	{
		Pad_device_now = (char)PadInfoMode(0, 1, 0);
		Vib          = PadInfoMode(0, 2, 0);
		if (Pad_type_old != Pad_device_now)
			Vib_ok_id = 0;

		/* DS has no flag for "pad mode accepted": mode 4 or 7 jumps over the reset below; DS tests mode 4 first */
		if (Pad_device_now == 4)
			;
		else if (Pad_device_now == 7)
		{
			Stk_x = G.Padd_data[0][6];
			Stk_y = G.Padd_data[0][7];
		}
		else
			goto pad_reset;

		if (Vib_ok_id == 0)
		{
			PadSetAct(0, Act_mtr_lv, 2);
			if (State == 2)
				Vib_ok_id = 1;
			else if ((State == 6) && (PadSetActAlign(0, Pad_act_align) != 0))
				Vib_ok_id = 2;
		}
		goto pad_accepted;
	}

pad_reset:
	G.Padd_data[0][3] = 0xff;
	G.Padd_data[0][2] = 0xff;
	G.Padd_data[1][3] = 0xff;
	G.Padd_data[1][2] = 0xff;
	Vib_ok_id = 0;
	Pad_device_now      = 0;
pad_accepted:
	Pad_type_old = Pad_device_now;

	if ((Vib & 0xff) != 0)
	{
		if (pG->Dummy8_3[0] == 0)
		{
			/* DS stores Act_mtr_lv[1] before [0]; the chained assignment keeps that order */
			Act_mtr_lv[0] = Act_mtr_lv[1] = 0;
			if ((((Moji.Mess_flg & 0x80) == 0) || ((G.Status_flg & STAT_CINESCO) != 0)) && ((G.System_flg & SYS_DEMO_MODE) == 0))
			{
				Act_mtr_lv[0] = SetPadActData(Vib_stack0);
				Act_mtr_lv[1] = SetPadActData(Vib_stack1);
			}
		}
	}
	else
	{
		if (pG->Dummy8_3[0] == 0)
		{
			Act_mtr_lv[0] = Act_mtr_lv[1] = 0;
			if ((((Moji.Mess_flg & 0x80) == 0) || ((G.Status_flg & STAT_CINESCO) != 0)) && ((G.System_flg & SYS_DEMO_MODE) == 0))
			{
				Pow0 = SetPadActData(Vib_stack0);
				Pow1 = SetPadActData(Vib_stack1);
				if ((Pow0 != 0) || (Pow1 != 0))
				{
					Act_mtr_lv[0] = 64;
					Act_mtr_lv[1] = 0xff;
				}
			}
		}
	}

	if ((G.Sound_mode & 0x80) != 0)
	{
		Act_mtr_lv[1] = 0;
		Act_mtr_lv[0] = 0;
	}

	G.Padd_trg = G.Padd;

	if ((G.System_flg & SYS_DEMO_MODE) == 0)
	{
		/* Padd_data[0][3] is the left operand of the OR, as in DS; the operand order changes only the compiled code */
		Pad_new = ~((UINT)G.Padd_data[0][3] | ((UINT)G.Padd_data[1][2] * 0x1000000 + (UINT)G.Padd_data[1][3] * 0x10000 + (UINT)G.Padd_data[0][2] * 0x100));
		goto padd_store;
	}
	else
	{
		G.Padd = ~((UINT)G.Padd_data[0][3] | ((UINT)G.Padd_data[1][2] * 0x1000000 + (UINT)G.Padd_data[1][3] * 0x10000 + (UINT)G.Padd_data[0][2] * 0x100));
		if ((((G.Padd_trg ^ G.Padd) & G.Padd & 0xc00) != 0) || ((UINT)G.Pdemo_cnt >= (UINT)demo_tbl0.Pdemo_cnt))
		{
			if (Ex_demo_skip == 0)
			{
				if ((G.System_flg & SYS_IN_GAME) != 0)
				{
					if (G.Pdemo_cnt < demo_tbl0.Pdemo_cnt)
						Main.Padoff_stop_flg[1][1] = 1;
					G.Padd      = 0;
					G.Pdemo_cnt = demo_tbl0.Pdemo_cnt + 1;
				}
				else
					G.System_flg |= SYS_RESET;
			}
		}
		else
		{
			if ((G.System_flg & SYS_IN_GAME) != 0)
			{
				Pad_new = demo_tbl0.Padd[G.Pdemo_cnt++];
padd_store:
				G.Padd = Pad_new;
			}
		}
	}

	if ((G.System_flg & SYS_DEMO_MODE) == 0)
	{
		if ((G.Padd & 0xa000) != 0)
			Pl_stk_in = 1;

		if (Pad_device_now == 7)
		{
			Ana_mode    = 0;
			Stk_act     = 0;

			if (Stk_y < 0x30)
				G.Padd |= 0x1000;
			if (0xd0 < Stk_y)
				G.Padd |= 0x4000;

			if (Stk_x < 0x50)
			{
				if (Stk_x != 0)
				{
					Stk_x       = 0x50 - Stk_x;
					Stk_div     = Stk_x;
					Ana_mode    = Stk_div / 8;
				}
				else
					Ana_mode = 10;
				Stk_act |= 1;
				G.Padd |= 0x8000;
			}

			if (0xb0 < Stk_x)
			{
				if (Stk_x < 0xff)
				{
					Stk_x += 0x50;
					Stk_div2    = Stk_x;
					Ana_mode    = Stk_div2 / 8;
				}
				else
					Ana_mode = 10;
				Stk_act |= 1;
				G.Padd |= 0x2000;
			}

			if ((G.Padd & 0x400) != 0)
				G.Padd |= 0x800;
		}
	}
	else
	{
		Pl_stk_in = 1;
	}

	G.Key_old = G.Key;
	G.Key = 0;
	Cnt   = 0x10;
	do {
		Cnt--;
		if ((G.Padd & Key_type[G.SaveData.Key_idx][Cnt]) != 0)
			G.Key |= 1 << Cnt;
	} while (Cnt != 0);

	if ((G.Stop_flg & 0x1000000) != 0)
	{
		Stp_bak = G.Stop_flg;
		G.Key &= 0x3c00;
	}
	else
	{
		if ((Stp_bak & 0x1000000U) != 0)
		{
			Stp_bak   = 0;
			G.Key_old = G.Key;
		}
	}

	if (((G.System_flg & SYS_DEMO_MODE) == 0) && (Pad_device_now == 7))
	{
		if (Stk_act != 0)
		{
			if (Stk_x != 0xff)
			{
				G.Padd &= 0xffffdfff;
				G.Padd_trg &= 0xffffdfff;
			}
			if (Stk_x != 0)
			{
				G.Padd &= 0xffff7fff;
				G.Padd_trg &= 0xffff7fff;
			}
		}
		else
		{
			if ((G.Key & 10) != 0)
				Ana_mode = 10;
		}
	}

	if (*(signed char *)&Pl_stk_in != 0)	/* DS reads this flag with lb */
		Ana_mode = 10;

	G.Padd_trg  = (G.Padd_trg ^ G.Padd) & G.Padd;
	G.Key_trg   = (G.Key_old ^ G.Key) & G.Key;
	G.Padd2     = (USHORT)(G.Padd >> 0x10);
	G.Padd1_trg = (USHORT)G.Padd_trg;
	G.Padd1     = (USHORT)G.Padd;
	G.Padd2_trg = (USHORT)(G.Padd_trg >> 0x10);

	if ((G.Padd_trg & Main.Pad_rmask) != 0)
		Key_wait     = Main.Pad_wait_time;
	else if (Key_wait != 0)
	{
		if ((G.Padd & Main.Pad_rmask) != 0)
			Key_wait--;
		G.System_flg &= ~SYS_PAD_REPEAT;
		return;
	}
	else
		Key_wait     = Main.Pad_repeat_time;
	G.System_flg |= SYS_PAD_REPEAT;
}


/* Mask -> Main.Pad_rmask, Data low byte -> Pad_wait_time, high byte -> Pad_repeat_time */
/* DS 0x80039464 (Pad_rep_set) */
/* STRICT */
void Pad_rep_set(ULONG Mask, USHORT Data)
{
	Main.Pad_rmask       = Mask;
	/* DS stores both bytes with one sh (wait low byte, repeat high byte) */
	*(USHORT *)&Main.Pad_wait_time = Data;
}

/* DS 0x8003947c (Pad_vib_set0) */
/* STRICT */
void Pad_vib_set0(LONG Time, LONG Attr)
{
	VIB_REQ *pReq = Vib_stack0;	/* DS keeps the queue address in s1 */

	if (((UINT)Pad_vib_count(pReq) < 32) && (Time != 0))
	{
		Vib_cur0        = Pad_vib_get_free(pReq);
		Vib_cur0->Flg   = 1;
		/* Time is assigned before Pow: DS stores Time through the same reload of Vib_cur0 that it
		 * uses for the Pow byte, and reloads Vib_cur0 once more for Delay and Step. */
		Vib_cur0->Time  = (short)Time;
		Vib_cur0->Pow   = (Time != 0);
		Vib_cur0->Delay = Attr;
		Vib_cur0->Step  = 0;
	}
}

/* DS 0x80039514 (Pad_vib_set1); retail body shape (pad.c), our names */
void Pad_vib_set1(LONG Time, LONG Power, LONG Attr)
{
	VIB_REQ *pReq;

	pReq = Vib_stack1;
	if (Pad_vib_count(pReq) < 32 && Time) {
		Vib_cur1 = Pad_vib_get_free(pReq);
		Vib_cur1->Flg = 1;
		Vib_cur1->Time = Time;
		Vib_cur1->Pow = Power;
		Vib_cur1->Delay = Attr;
		Vib_cur1->Step = 0;
	}
}

/* DS 0x800395b8 (Pad_vib_fade_set) */
/* STRICT */
void Pad_vib_fade_set(LONG Time, LONG Pow_st, LONG Pow_ed, LONG Attr)
{
	VIB_REQ *pReq = Vib_stack1;	/* DS keeps the queue address in s2 */
	short    Step;

	if (((UINT)Pad_vib_count(pReq) < 32) && (Time != 0))
	{
		Vib_cur1          = Pad_vib_get_free(pReq);
		Step              = (short)((Pow_ed - Pow_st) * 0x80 / Time);
		Vib_cur1->Flg     = 1;
		Vib_cur1->Time    = (short)Time;
		Vib_cur1->Delay   = Attr;
		Vib_cur1->Pow_cur = (USHORT)(Pow_st << 7);
		Vib_cur1->Step    = Step;
	}
}

/* DS 0x80039694 (Pad_vib_init) */
/* STRICT */
void Pad_vib_init(void)
{
	UINT i;

	for (i = 0; i < 33; i++)
	{
		Vib_stack0[i].Flg = 0;
		Vib_stack1[i].Flg = 0;
	}
	Vib_cur0 = Vib_stack0;
	Vib_cur1 = Vib_stack1;
	Act_mtr_lv[1] = 0;
	Act_mtr_lv[0] = 0;
}

/* Advance active requests one frame, return max motor power */
/* DS 0x800396fc (SetPadActData) */
UCHAR SetPadActData(VIB_REQ *pReq)
{
	UINT   i;
	USHORT Sum;
	UCHAR  Max;
	short  Step;

	Max = 0;
	for (i = 0; i < 32; i++, pReq++)
	{
		if (pReq->Flg == 0)
			continue;
		if (pReq->Delay != 0)
		{
			pReq->Delay--;
			continue;
		}
		if (--pReq->Time == 0)
			pReq->Flg = 0;
		if ((Step = pReq->Step) != 0)
		{
			Sum = pReq->Pow_cur + Step;
			pReq->Pow_cur = Sum;
			pReq->Pow = Sum >> 7;
		}
		if (Max < pReq->Pow)
			Max = pReq->Pow;
	}
	return Max;
}

/* First free slot, or the end sentinel if all 32 are busy */
/* DS 0x800397b8 (Pad_vib_get_free) */
/* STRICT */
VIB_REQ *Pad_vib_get_free(VIB_REQ *pReq)
{
	ULONG i;

	for (i = 0; i < 32; i++, pReq++)
	{
		if (pReq->Flg == 0)
			return pReq;
	}
	return pReq;
}

/* Number of active requests */
/* DS 0x800397e4 (Pad_vib_count) */
/* STRICT */
ULONG Pad_vib_count(VIB_REQ *pReq)
{
	ULONG i;
	int Cnt = 0;

	for (i = 0; i < 32; i++, pReq++)
	{
		if (pReq->Flg != 0)
			Cnt++;
	}
	return Cnt;
}


/* DS 0x800e2a80 (Vib_ok_id) */
UCHAR Vib_ok_id;

/* DS 0x800cbc20 (Act_mtr_lv) */
UCHAR Act_mtr_lv[2];

/* DS 0x800d7654 (Ex_demo_skip) */
UCHAR Ex_demo_skip;
