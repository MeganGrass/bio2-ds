/*
 * DOOR.C - Door rendering and scheduling module
 * Resident Evil 2 (SLUS-00748) decompilation
 * Source: D:\Bio2\prog\DOOR.C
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

/* The door buffers Door_data (DS 0x801a1000), Door_mem (DS 0x801bd000) and Door_snd_head (DS 0x801fb700) have no
 * pointer variable in DS .data: every user forms the address as a lui/ori constant (DOOR_DATA_ADDR and DOOR_MEM_ADDR
 * in DOOR.H, 0x801fb700 in Door_snd_trans). */

/* DS 0x8009a42c */
UCHAR door_msg[0x3c] = {
	44, 72, 65, 61, 79, 65, 0, 83, 61, 69, 80, 0, 61, 0, 73, 69,
	74, 81, 80, 65, 1, 254, 0, 48, 68, 65, 0, 79, 69, 64, 65, 0,
	76, 61, 63, 71, 0, 69, 79, 0, 62, 65, 69, 74, 67, 254, 0, 65,
	77, 81, 69, 76, 76, 65, 64, 1, 254, 0, 0, 0
};

/* DS 0x8009a468 */
USHORT door_msg_ptr[4] = {
	0, 23, 47, 0
};


/* DS 0x8009a470 (D_LIGHTMATRIX) */
MATRIX D_LIGHTMATRIX = {
	{ { 400, 800, -500 }, { -1800, -1000, -2700 }, { 3500, 6700, 1200 } },
	{ 0, 0, 0 }
};

/* DS 0x8009a490 (D_COLORMATRIX) */
MATRIX D_COLORMATRIX = {
	{ { 1600, 1600, 1600 }, { 1600, 1600, 1600 }, { 1600, 1600, 1600 } },
	{ 0, 0, 0 }
};

/* DS 0x8009a4b0 */
USHORT Dtex_file[56] = {
	DOOR00_DO2, DOOR01_DO2, DOOR02_DO2, DOOR03_DO2,
	DOOR04_DO2, DOOR05_DO2, DOOR06_DO2, DOOR07_DO2,
	DOOR08_DO2, DOOR09_DO2, DOOR0A_DO2, DOOR0B_DO2,
	DOOR0C_DO2, DOOR0D_DO2, DOOR0E_DO2, DOOR0F_DO2,
	DOOR10_DO2, DOOR11_DO2, DOOR12_DO2, DOOR13_DO2,
	DOOR14_DO2, DOOR15_DO2, DOOR16_DO2, DOOR17_DO2,
	DOOR18_DO2, DOOR19_DO2, DOOR1A_DO2, DOOR1B_DO2,
	DOOR1C_DO2, DOOR1D_DO2, DOOR1E_DO2, DOOR1F_DO2,
	DOOR20_DO2, DOOR21_DO2, DOOR22_DO2, DOOR23_DO2,
	DOOR24_DO2, DOOR25_DO2, DOOR26_DO2, DOOR27_DO2,
	DOOR28_DO2, DOOR29_DO2, DOOR2A_DO2, DOOR2B_DO2,
	DOOR2C_DO2, DOOR2D_DO2, DOOR2E_DO2, DOOR2F_DO2,
	DOOR30_DO2, DOOR31_DO2, DOOR32_DO2, DOOR33_DO2,
	DOOR34_DO2, DOOR35_DO2, DOOR36_DO2, DOOR00_DO2,
};

/* DS 0x800c3a80 and 0x800c3a84: DOOR's .bss block, the first one in DS .bss (object statics come before the commons),
 * so both are file statics; only DOOR.C uses them. */
static DOOR *pDoor;
static ULONG Door_init_flg;
static void Door_Trans(void);

/* DS 0x8001082c (Door_camera) */
const RCUT Door_camera = {
	0x0000, 0x642D,
	{ 0x2710, 0x0000, 0x0000 },
	{ 0x0000, 0x0000, 0x0000 },
	0
};

/* DS 0x8009a520 */
DOOR_INFO Dinfo[55] = {
	{ 0x4B08, 0x8DD0, 0x0000000A, 0x9A, 0x42, 0x0000 },
	{ 0x5D78, 0xBA70, 0x0000000C, 0x2E, 0xD0, 0x0000 },
	{ 0x4B08, 0x94F0, 0x0000000A, 0x9A, 0xB3, 0x0000 },
	{ 0x4B08, 0x8E0C, 0x0000000A, 0x9A, 0xBC, 0x0000 },
	{ 0x5D78, 0xAFB8, 0x0000000C, 0x2E, 0xB2, 0x0000 },
	{ 0x4B08, 0xB7EC, 0x0000000A, 0x9A, 0x43, 0x0000 },
	{ 0x4C98, 0x908C, 0x0000000A, 0x85, 0x61, 0x0000 },
	{ 0x4C98, 0x8A64, 0x0000000A, 0x85, 0x36, 0x0000 },
	{ 0x4C98, 0x9528, 0x0000000A, 0x85, 0x95, 0x0000 },
	{ 0x5D78, 0x9510, 0x0000000C, 0x2E, 0xC3, 0x0000 },
	{ 0x59F8, 0xD06C, 0x0000000C, 0x52, 0x24, 0x0000 },
	{ 0x4B08, 0x8E70, 0x0000000A, 0x9A, 0x1D, 0x0000 },
	{ 0x5D48, 0x901C, 0x0000000C, 0x59, 0xB8, 0x0000 },
	{ 0x4B08, 0x91A4, 0x0000000A, 0x9A, 0xDB, 0x0000 },
	{ 0x3A28, 0xAA04, 0x00000008, 0x91, 0x0C, 0x0000 },
	{ 0x2A88, 0x8BCC, 0x00000006, 0xDB, 0x36, 0x0000 },
	{ 0x4B18, 0x8D98, 0x0000000A, 0x97, 0x12, 0x0000 },
	{ 0x5D78, 0x9690, 0x0000000C, 0x2E, 0x3E, 0x0000 },
	{ 0x3B08, 0x8BCC, 0x00000008, 0x9F, 0x4B, 0x0000 },
	{ 0x3DA8, 0x9504, 0x00000008, 0x96, 0xC1, 0x0000 },
	{ 0x5DD8, 0x98D8, 0x0000000C, 0x3D, 0x87, 0x0000 },
	{ 0x5338, 0x9CDC, 0x0000000B, 0xF5, 0xEC, 0x0000 },
	{ 0x2AF8, 0xB5EC, 0x00000006, 0xE8, 0x67, 0x0000 },
	{ 0x5A48, 0x9C50, 0x0000000C, 0x25, 0x5C, 0x0000 },
	{ 0x4B08, 0x8DCC, 0x0000000A, 0x9A, 0x8A, 0x0000 },
	{ 0x5C98, 0xB354, 0x0000000C, 0xAA, 0xA6, 0x0000 },
	{ 0x5338, 0x92FC, 0x0000000B, 0xF5, 0xF4, 0x0000 },
	{ 0x52B8, 0x9F28, 0x0000000B, 0x75, 0x46, 0x0000 },
	{ 0x5CB8, 0x94EC, 0x0000000C, 0x86, 0x13, 0x0000 },
	{ 0x5D78, 0x8D04, 0x0000000C, 0xEB, 0x48, 0x0000 },
	{ 0x5958, 0xBF0C, 0x0000000C, 0x28, 0xF3, 0x0000 },
	{ 0x5298, 0x9878, 0x0000000B, 0xBE, 0x7E, 0x0000 },
	{ 0x5C68, 0x8C0C, 0x0000000C, 0x56, 0x34, 0x0000 },
	{ 0x5C28, 0x8C0C, 0x0000000C, 0x81, 0x34, 0x0000 },
	{ 0x4C98, 0x8654, 0x0000000A, 0x85, 0xC1, 0x0000 },
	{ 0x5338, 0x9AFC, 0x0000000B, 0xF5, 0xDC, 0x0000 },
	{ 0x58C8, 0xA7F4, 0x0000000C, 0xAC, 0x11, 0x0000 },
	{ 0x44D8, 0x85FC, 0x00000009, 0x18, 0x22, 0x0000 },
	{ 0x5548, 0xE5B8, 0x0000000B, 0x17, 0x5A, 0x0000 },
	{ 0x5A88, 0xD2AC, 0x0000000C, 0x1E, 0x8F, 0x0000 },
	{ 0x5A08, 0xB2D4, 0x0000000C, 0xFC, 0x93, 0x0000 },
	{ 0x58C8, 0xBF9C, 0x0000000C, 0xAC, 0x77, 0x0000 },
	{ 0x4028, 0x8754, 0x00000009, 0x62, 0x3F, 0x0000 },
	{ 0x4848, 0x90C0, 0x0000000A, 0x69, 0x18, 0x0000 },
	{ 0x5EF8, 0x9698, 0x0000000C, 0xAF, 0x27, 0x0000 },
	{ 0x58B8, 0xD1A4, 0x0000000C, 0xE3, 0x84, 0x0000 },
	{ 0x4AE8, 0xD7FC, 0x0000000A, 0x4F, 0x9D, 0x0000 },
	{ 0x4C98, 0x8E44, 0x0000000A, 0x85, 0x9F, 0x0000 },
	{ 0x52B8, 0xA4EC, 0x0000000B, 0x75, 0x0B, 0x0000 },
	{ 0x5548, 0xE5B8, 0x0000000B, 0x17, 0xE6, 0x0000 },
	{ 0x5D88, 0x8C0C, 0x0000000C, 0xD1, 0x34, 0x0000 },
	{ 0x48E8, 0xBF3C, 0x0000000A, 0x67, 0x9E, 0x0000 },
	{ 0x5EF8, 0x8C0C, 0x0000000C, 0x70, 0x34, 0x0000 },
	{ 0x4D78, 0xBF18, 0x0000000A, 0x06, 0x4D, 0x0000 },
	{ 0x52F8, 0x8C1C, 0x0000000B, 0x58, 0x50, 0x0000 },
};

/* DS 0x8009a7b4 (pDoor_proc_tbl) */
DOOR_PROC pDoor_proc_tbl[4] = {
	Door_init,
	Door_move,
	Door_exit,
	NULL
};


/* ------------------------------------------------------------------ */
/* Door_main                                                            */
/* Iterates the door process table and calls each registered handler.  */
/* ------------------------------------------------------------------ */
/* DS 0x80013bc4 (Door_main) */
/* STRICT */
void Door_main(void)
{
	register LONG i;

	/* Calls each handler in pDoor_proc_tbl (DS 0x8009a7b4) in order; the NULL entry after the last handler ends the walk. */
	i = 0;
	while (pDoor_proc_tbl[i] != NULL) {
		pDoor_proc_tbl[i]();
		i++;
	}
}

/* ------------------------------------------------------------------ */
/* Door_init                                                            */
/* Initialises the door system: loads texture, sets up DOOR_WORK       */
/* array, maps TMD, configures view and saves door type in DSce_work.  */
/* ------------------------------------------------------------------ */
/* DS 0x80013c1c (Door_init) */
/* STRICT */
void Door_init(void)
{
	register LONG   Ctr;
	register SHORT *a0;
	DOOR_DATA_BUF  *pDoor_data;
	ULONG          *pTim_off;
	ULONG          *pTmd;
	ULONG          *Data_adr;
	SCE_TASK       *pTask;
	/* Camera cut copied from the rodata initialiser (Door_camera, 0x8001082c); Set_view gets its View_p and View_r */
	RCUT            Camera = Door_camera;

	Door_init_flg = 1;
	Door_texture_load();

	pDoor = DOOR_MEM_ADDR;
	G.System_flg |= SYS_DOOR_PROCESS;

	/* The ten DOOR_WORK slots follow the DOOR block, sizeof(DOOR_WORK) bytes each */
	for (Ctr = 9; Ctr >= 0; Ctr--) {
		pDwork[Ctr] = (DOOR_WORK *)((UCHAR *)DOOR_MEM_ADDR + sizeof(DOOR) + Ctr * sizeof(DOOR_WORK));
	}

	/* Zero the 16-bit head of every DOOR_WORK slot up to pDwork[9]->Model_no */
	for (a0 = (SHORT *)pDwork[0]; (UCHAR *)a0 <= (UCHAR *)&pDwork[9]->Model_no; a0++) {
		*a0 = 0;
	}

	/* retail stores Ctpage (low byte) and Cclut (high byte) as one halfword */
	*(USHORT *)&G.Ctpage = 0x1f15;

	/* Relocate the door data header (file-relative offsets) and set up the pre-packet buffer pointer */
	pTim_off = &DOOR_DATA_ADDR->hdr.pTim;
	pDoor_data = DOOR_DATA_ADDR;
	*pTim_off += (ULONG)pDoor_data;
	pDoor_data->hdr.pTmd += (ULONG)pDoor_data;
	pDoor->pPrepacket = (ULONG *)*pTim_off;
	Mapping_tim((ULONG *)*pTim_off);

	pDoor->pTmd_adr = pTmd = (ULONG *)pDoor_data->hdr.pTmd;
	if ((G.pSce_aot_on)->Dtex_type != 40) {
		Mapping_tmd(1, pTmd, 0x15, 0x1f);
	} else {
		Mapping_tmd(1, pTmd, 0, 0);
	}

	Data_adr = pDoor->pTmd_adr;
	Door_init_flg = 0;
	pDoor->Divp.ndiv = 3;
	pDoor->Divp.pih  = 0x140;
	pDoor->Divp.piv  = 0xf0;
	pDoor->Ctr2      = 0;
	pDoor->pTmd_adr  = Data_adr + 3;

	/* Initialise the four scene task slots 10..13 */
	for (Ctr = 10; Ctr < 14; Ctr++) {
		pTask = &Sce.Sce_task[Ctr];
		pTask->Task_level = (UCHAR)Ctr;
		pTask->Status = 0;
		pTask->Sub_ctr = 0;
		*(signed char *)&pTask->Ifel_ctr[0] = -1;
		pTask->Loop_ctr[0] = -1;
	}

	Sce.pCScd = DOOR_DATA_ADDR->hdr.Scd;
	Event_init(Sce.Sce_task + 10, 0);
	SetGeomScreen(0x122);
	Set_view(Camera.View_p, Camera.View_r);
	Bg_set_mode(2, 0);

	G.SaveData.DSce_work[0] = (G.pSce_aot_on)->Door_type & 0xff7f;
	G.SaveData.DSce_work[1] = 1;
	G.SaveData.DSce_work[2] = (G.pSce_aot_on)->Door_type & 0x80;
	G.SaveData.DSce_work[3] = (short)(G.pSce_aot_on)->Dtex_type;

	pDoor->Sound_flg = 0;
}

/* ------------------------------------------------------------------ */
/* Door_move                                                            */
/* Main door update loop: waits for vblank, drives scene scheduler,    */
/* renders door, optionally prints lock text, then sleeps one frame.   */
/* ------------------------------------------------------------------ */
/* DS 0x80013eb4 (Door_move) */
void Door_move(void)
{
	register UINT System_flg;

	/* Wait for any pending system mode transition */
	while ((System_flg = G.System_flg & SYS_FADE_OUT) != 0) {
		Task_sleep(1);
	}

	if ((pDwork[0]->Attribute2 & 0x8000) == 0) {
		Main.Vloop = 0;
	}

	while (Sce.Sce_task[10].Status != 0) {
		if ((G.Status_flg & STAT_DOOR_LOAD) == 0) {
			G.SaveData.DSce_work[1] = 0;
		}
		Door_scheduler_main();
		Door_Trans();

		/* Print lock message overlays. Ctr2 - 0x29 must fall inside a 0xdb-wide window for the text to show;
			 * the lock text is picked from DSce_work[3] (Dtex_type) 0x32 or 0x34 */
		if ((ULONG)(pDoor->Ctr2 - 0x29) < 0xdb) {
			if (G.SaveData.DSce_work[3] == 0x32) {
				Mess_print(0x20, 200, door_msg + door_msg_ptr[0], 0x4000);
			}
			if (G.SaveData.DSce_work[3] == 0x34) {
				Mess_print(0x20, 0xb8, door_msg + door_msg_ptr[1], 0x4000);
				Mess_print(0x20, 200,  door_msg + door_msg_ptr[2], 0x4000);
			}
		}

		pDoor->Ctr2++;
		Task_sleep(1);
	}
}

/* ------------------------------------------------------------------ */
/* Door_scheduler_main                                                  */
/* Drives the door scene script interpreter for slots 10-13.           */
/* ------------------------------------------------------------------ */
/* DS 0x80014058 (Door_scheduler_main) */
/* STRICT */
void Door_scheduler_main(void)
{
	LONG      Ifel_idx;
	ULONG     Op_result;
	SCE_TASK *pSce;
	ULONG     Task_idx;

	Sce.Type  = 0x01;
	Sce.pCScd = DOOR_DATA_ADDR->hdr.Scd;	/* DS lui/ori 0x801a1008 */

	/* DS reloads the constants 1 and 2 and the lui of Sce per iteration (s0-s3 only); the for/continue form
	   keeps CCPSX from holding them in saved registers. */
	for (Task_idx = 10; Task_idx < 0xe; Task_idx++) {
		pSce = &Sce.Sce_task[Task_idx];

		if (pSce->Status == 0) {
			continue;
		}
		while (1) {
			/* run the next opcode: result 1 means "run again now", 2 means "yield until the next frame" */
			Op_result = (*(int (*)(SCE_TASK *))Sce_jmp_tbl[*pSce->Data])(pSce);
			if (Op_result == 1) {
				continue;
			}
			if (Op_result == 2) {
				break;
			}
			/* any other result: a negative if/else counter ends the slot. Otherwise pop a saved address
			 * from the task stack (pS_SP), resume the script there and decrement the open if/else counter */
			if ((signed char)pSce->Ifel_ctr[(signed char)pSce->Sub_ctr] < 0) {
				break;
			}
			Op_result = (ULONG)pSce->pS_SP;
			pSce->pS_SP = (ULONG *)(Op_result - 4);
			Ifel_idx = (signed char)pSce->Sub_ctr;
			pSce->Data = (UCHAR *)*pSce->pS_SP;
			pSce->Ifel_ctr[Ifel_idx]--;
		}
	}
}


/* ------------------------------------------------------------------ */
/* Door_exit                                                            */
/* Tears down the door task: waits for fade, triggers fade-out,        */
/* plays door-close sound, signals main loop, clears system flag.      */
/* ------------------------------------------------------------------ */
/* DS 0x8001417c (Door_exit) */
/* STRICT */
void Door_exit(void)
{
	ULONG Fade_stat;

	/* goto loop: CCPSX does not hoist the lui of pDoor/Main/G into saved registers across it, as in DS (frame [ra] only) */
Door_exit_wait:
	Fade_stat = Fade_status(0);
	if (Fade_stat == 0) {
		Task_sleep(1);
		goto Door_exit_wait;
	}

	Fade_set(0x200, 0, 7, 1);
	Fade_adjust(0, 0x7fff, 0xffffff, (RECT *)0x0);

	if (pDoor->Sound_flg != 0) {
		Snd_se_stad(0x10000, (VECTOR *)&G.Player.Pos_x);
	}

	Main.Vloop   = 0x02;
	G.System_flg &= ~SYS_DOOR_PROCESS;
	Task_exit();
}

/* ------------------------------------------------------------------ */
/* Door_Trans                                                           */
/* GTE lighting pass and polygon sort for all active door work slots.  */
/* ------------------------------------------------------------------ */
/* Double-buffered prepacket area: the second half starts 0x1400 ULONGs (0x5000 bytes) into pPrepacket (retail Door_Trans) */
typedef ULONG DOOR_PACKET_HALF[0x1400];

/* DS 0x80014234 (Door_Trans) */
/* STRICT */
static void Door_Trans(void)
{
	DOOR *pDoor_tmp;
	POLY_GT3 *pPacket_buf;
	register DOOR_WORK *pCdwork;
	register long Slot_idx;
	register MATRIX *pMtx_tmp, *pMtx_work, *pWorkm_mtx;
	MATRIX Temp_matrix; /* DS frame (0x40) reserves this 32-byte light matrix at sp+0x10 (stclmv target) */

	/* Select packet buffer half */
	pDoor_tmp = pDoor;   /* DS loads pDoor once before the branch, then reloads it for Ctr1 */
	if( G.Cbuf_id == 0 ){
		pPacket_buf = (POLY_GT3 *)pDoor_tmp->pPrepacket;
	}else{
		pPacket_buf = (POLY_GT3 *)((DOOR_PACKET_HALF *)pDoor_tmp->pPrepacket)[1];
	}

	pDoor_tmp->pPackettop = pPacket_buf;
	pDoor->Ctr1 = 0;

	/* DS keeps the slot pointer in s0, the counter in s2 and a strength-reduced pointer at pCdwork + 0x14 in s1 (loop.c combines the nonzero-displacement field accesses, Attribute2, Free, Free2, Poly_rgb, pSuper, pTmd, onto it). */
	pCdwork = pDwork[0];
	for( Slot_idx = 0; Slot_idx < 10; Slot_idx++, pCdwork++ ){

		if( pCdwork->Be_flg ){

			/* direction vector is the Cdir_x, Cdir_y, Cdir_z block (starts at Cdir_x, 0x74) */
			RotMatrix( (SVECTOR *)&pCdwork->Cdir_x, pMtx_tmp = (MATRIX *)pCdwork->M );

			/* Set ambient light colour */
			if( pCdwork->Attribute2 & 0x1000 ){
				gte_SetBackColor( 0x88, 0x88, 0x88 );
			}else{
				gte_SetBackColor( 0x44, 0x44, 0x44 );
			}
			gte_SetColorMatrix( &D_COLORMATRIX );

			gte_SetRotMatrix( &D_LIGHTMATRIX );

			/* DS keeps the address of Workm in one register for the whole iteration (a1). */
			pWorkm_mtx = &pCdwork->Workm;
			gte_ldclmv( pWorkm_mtx );
			gte_rtir();
			/* light matrix block: retail frame (0x40) reserves this 32-byte MATRIX at sp+0x10 (stclmv target) */
			pMtx_work = &Temp_matrix;
			gte_stclmv( pMtx_work );
			gte_ldclmv( (MATRIX *)&pWorkm_mtx->m[0][1] );
			gte_rtir();
			gte_stclmv( (MATRIX *)&pMtx_work->m[0][1] );
			gte_ldclmv( (MATRIX *)&pWorkm_mtx->m[0][2] );
			gte_rtir();
			gte_stclmv( (MATRIX *)&pMtx_work->m[0][2] );
			gte_SetLightMatrix( pMtx_work );

			/* Animate door frame counter if animated flag set */
			if( pCdwork->Attribute2 & 0x100 ){
				pCdwork->Free += 8;
				pCdwork->Free &= 0x1FF;
				/* triangle wave 0..0x100 over the 0x200-step counter */
				if( pCdwork->Free & 0x100 ){
					pCdwork->Free2 = 0x100 - ( pCdwork->Free & 0xFF );
				}else{
					pCdwork->Free2 = pCdwork->Free & 0xFF;
				}
				pCdwork->Poly_rgb = ( pCdwork->Free2 << 16 ) | ( pCdwork->Free2 << 8 ) | pCdwork->Free2;
			}

			/* Build world-space transform and sort polygons */
			pMtx_tmp = (MATRIX *)pCdwork->pSuper;
			gte_SetRotMatrix( pMtx_tmp );
			pMtx_work = (MATRIX *)pCdwork->M;
			gte_ldclmv( pMtx_work );
			gte_rtir();
			gte_stclmv( pWorkm_mtx );
			gte_ldclmv( (MATRIX *)&pMtx_work->m[0][1] );
			gte_rtir();
			gte_stclmv( (MATRIX *)&pWorkm_mtx->m[0][1] );
			gte_ldclmv( (MATRIX *)&pMtx_work->m[0][2] );
			gte_rtir();
			gte_stclmv( (MATRIX *)&pWorkm_mtx->m[0][2] );

			gte_SetTransMatrix( pMtx_tmp );
			gte_ldlv0( &pCdwork->Pos_x );
			gte_rt();
			gte_stlvl( pWorkm_mtx->t );

			gte_SetRotMatrix( pWorkm_mtx );
			gte_SetTransMatrix( pWorkm_mtx );

			DoorSort( (MODEL_WORK *)&pCdwork->Attribute, pCdwork, (TMD_MEM *)pCdwork->pTmd );
		}
	}

}

/* ------------------------------------------------------------------ */
/* DoorSort                                                             */
/* GTE polygon transform, back-face cull, lighting and OT sort for     */
/* one door model. Handles subdivision (DivideGT3) when flag set.      */
/* ------------------------------------------------------------------ */
/* Entry index of the 0x80 near band in G.Ot1: DS 0x7fc byte offset / 4 = 511 (DS 0x8001468c DoorSort). */
#define DOOR_OT_NEAR_ENTRY	511
/* DS 0x8001468c (DoorSort) */
/* STRICT */
void DoorSort(MODEL_WORK *mw, DOOR_WORK *pDoorwork, TMD_MEM *Tmd)
{
	register POLY_GT3 *pPoly_cur;
	register SVECTOR  *pVer_base;
	register SVECTOR  *pNor_base;
	register SHORT    *pPrim_iter;         /* prim_top iteration pointer (six halfwords per triangle) */
	register unsigned long Poly_left;
	register unsigned long *pOt_entry;
	register SVECTOR  *s0, *s1, *s2, *s3;
	register unsigned long Mask;
	register unsigned long Vz_temp;
	unsigned long     Ot_work;             /* receives the average Z, then the old OT link entry */
	long              Nclip_z;
	unsigned char     poly_code;
	unsigned long     Tag_word;

	/* Clamp animation counter */
	if (((pDoorwork->Attribute2 & 0x400) != 0) && (pDoor->Ctr2 == pDoorwork->Type)) {
		if ((pDoorwork->Attribute2 & 0xc0) == 0xc0) {
			pDoorwork->Attribute2 &= 0xff7f;
		} else {
			pDoorwork->Attribute2 |= 0x80;
		}
	}

	poly_code = pDoorwork->Attribute2 >> 13;

	pPoly_cur = (POLY_GT3 *)mw->pPacket + G.Cbuf_id;
	pVer_base = (SVECTOR *)Tmd->ver_top;
	pNor_base = (SVECTOR *)Tmd->nor_top;
	pPrim_iter = (SHORT *)Tmd->prim_top;
	Poly_left = Tmd->n_poly;

	((CVECTOR *)&mw->Poly_rgb)->cd = (poly_code & 2) | 0x34;
	gte_ldrgb((CVECTOR *)&mw->Poly_rgb);

	Mask = 0xffffff;
	Tag_word = 0x9000000;

	s3 = pVer_base + pPrim_iter[1];
	s1 = pVer_base + pPrim_iter[3];
	s2 = pVer_base + pPrim_iter[5];

	while (Poly_left != 0) {
		/* Optional Z-scale for perspective warp */
		if ((pDoorwork->Attribute2 & 0x2000) != 0) {
			Vz_temp = s1->vz;
			Vz_temp *= G.SaveData.Sce_work[0];
			Vz_temp = (USHORT)(Vz_temp >> 8);
			s1->vz = Vz_temp;

			Vz_temp = s2->vz;
			Vz_temp *= G.SaveData.Sce_work[0];
			Vz_temp = (USHORT)(Vz_temp >> 8);
			s2->vz = Vz_temp;

			Vz_temp = s3->vz;
			Vz_temp *= G.SaveData.Sce_work[0];
			Vz_temp = (USHORT)(Vz_temp >> 8);
			s3->vz = Vz_temp;
		}

		gte_ldv3(s3, s1, s2);
		gte_rtpt();
		Poly_left--;

		/* Save verts for DivideGT3 if subdivision active */
		if ((pDoorwork->Attribute2 & 0x20) != 0) {
			pDoor->V0 = *s3;
			pDoor->V1 = *s1;
			pDoor->V2 = *s2;
		}

		s0 = pNor_base + pPrim_iter[0];
		s1 = pNor_base + pPrim_iter[2];
		s2 = pNor_base + pPrim_iter[4];

		gte_nclip();

		/* Next triangle record (six halfwords); its vertex index at +2 is fetched right away. */
		pPrim_iter += 6;
		s3 = pVer_base + pPrim_iter[1];

		gte_stopz((long *)&Nclip_z);

		if (Nclip_z < 0) {
			/* Back face: skip lighting, advance vertex pointers */
			pPoly_cur += 2;
			pDoor->Ctr1++;

			s1 = pVer_base + pPrim_iter[3];
			s2 = pVer_base + pPrim_iter[5];

			continue;
		}

		/* Front face: light, project, OT-link */
		gte_ldv3(s0, s1, s2);
		gte_ncct();

		s1 = pVer_base + pPrim_iter[3];
		s2 = pVer_base + pPrim_iter[5];

		gte_stsxy3_gt3(pPoly_cur);
		gte_strgb3_gt3(pPoly_cur);
		gte_avsz3();
		gte_stotz((long *)&Ot_work);

		if (Ot_work >> 6) {
			switch (pDoorwork->Attribute2 & 0xc0) {
			case 0xc0:
				pOt_entry = G.pOt1;
				pOt_entry += Ot_work >> 7;
				break;
			case 0x80:
				pOt_entry = G.pOt1;
				pOt_entry += DOOR_OT_NEAR_ENTRY + (Ot_work >> 7);
				break;
			case 0x40:
				pOt_entry = G.pOt2;
				pOt_entry += Ot_work >> 12;
			}

			if ((pDoorwork->Attribute2 & 0x20) != 0) {
				/* Subdivided polygon via DivideGT3 */
				pDoor->pPackettop = (POLY_GT3 *)DivideGT3(
					&pDoor->V0, &pDoor->V1, &pDoor->V2,
					(u_long *)&pPoly_cur->u0, (u_long *)&pPoly_cur->u1, (u_long *)&pPoly_cur->u2,
					(CVECTOR *)&pPoly_cur->r0, (CVECTOR *)&pPoly_cur->r0, (CVECTOR *)&pPoly_cur->r0,
					pDoor->pPackettop, (u_long *)pOt_entry, &pDoor->Divp);
			} else {
				/* Standard OT link */
				Ot_work = *pOt_entry;
				*pOt_entry = (ULONG)pPoly_cur & Mask;
				*(ULONG *)pPoly_cur = (Ot_work & Mask) | Tag_word;
			}
		}

		pPoly_cur += 2;
		pDoor->Ctr1++;
	}
}

/* ------------------------------------------------------------------ */
/* Door_model_init                                                      */
/* Binds a DOOR_WORK slot to a TMD model and allocates packet memory.  */
/* ------------------------------------------------------------------ */
/* DS 0x80014b40 (Door_model_init) */
/* STRICT */
void Door_model_init(DOOR_WORK *pTmpDwork, ULONG Model_no)
{
	DOOR  *pDoor_cur;
	ULONG *Tmd_adr;

	pDoor_cur  = pDoor;
	Tmd_adr = pDoor->pTmd_adr;

	pTmpDwork->Poly_rgb = 0x808080;
	pTmpDwork->pTmd   = Tmd_adr + Model_no * 0xe;
	pTmpDwork->pTmd2  = Tmd_adr + Model_no * 0xe + 7;

	Tmd_adr = (ULONG *)PresetObjectGT3_neo((MODEL_WORK *)&pTmpDwork->Attribute, pDoor_cur->pPrepacket, 0);
	pDoor->pPrepacket = Tmd_adr;
}

/* ------------------------------------------------------------------ */
/* Door_model_set                                                       */
/* Scene-script opcode handler: reads model parameters from script     */
/* data and configures the corresponding DOOR_WORK slot.               */
/* ------------------------------------------------------------------ */
/* Door_model_set script record (22 bytes), read in place from pSce->Data. Field names are the DOOR_WORK fields the
 * bytes are copied into; Unk_00 is not used and Unk_01 selects the pDwork slot. Retail reads in Door_model_set:
 * 0x80014bb8 lbu +1, 0x80014bd0 lbu +2, 0x80014bdc lbu +3, 0x80014be8 lbu +4, 0x80014bf4 lbu +5, 0x80014c00 lhu +6,
 * 0x80014c0c lh +8, 0x80014c18 lh +0xa, 0x80014c24 lh +0xc, 0x80014c30 lh +0xe, 0x80014c3c lhu +0x10 (the port keeps
 * Cdir_x signed), 0x80014c48 lhu +0x12, 0x80014c58 lhu +0x14; 0x80014cac addiu v0,a1,0x16 is the record size. */
typedef struct {
	UCHAR Unk_00;
	UCHAR Unk_01;
	UCHAR Id;
	UCHAR Unk_03;	/* +3, stored as DOOR_WORK Type at retail 0x80014be4 (sh 0x10e) */
	UCHAR Be_flg;
	UCHAR Unk_05;	/* +5, stored as DOOR_WORK Model_no at retail 0x80014bfc (sh 0x146) */
	USHORT Unk_06;	/* +6, stored as DOOR_WORK Attribute2 at retail 0x80014c08 (sh 0x144) */
	SHORT Attribute;
	SHORT Pos_x;
	SHORT Pos_y;
	SHORT Pos_z;
	SHORT Cdir_x;
	USHORT Cdir_y;
	USHORT Cdir_z;
} DOOR_MODEL_SET_REC;

/* DS 0x80014ba4 (Door_model_set) */
/* STRICT */
ULONG Door_model_set(SCE_TASK *pSce)
{
	USHORT     Attribute2;
	ULONG      Free_flg;
	MATRIX    *pMat;
	DOOR_WORK *pDwork_slot;
	DOOR_MODEL_SET_REC *pData;

	pData = (DOOR_MODEL_SET_REC *)pSce->Data;
	pDwork_slot    = pDwork[pData->Unk_01];

	pDwork_slot->Id                              = pData->Id;
	pDwork_slot->Type                      = (USHORT)pData->Unk_03;
	pDwork_slot->Be_flg                          = (UINT)pData->Be_flg;
	pDwork_slot->Model_no                           = (USHORT)pData->Unk_05;
	/* DS keeps the halfword in a register for the store (lhu, sh) and zero-extends it
	 * once (andi 0xffff) into the word that the three flag tests below share. */
	Attribute2 = pData->Unk_06;
	pDwork_slot->Attribute2                           = Attribute2;
	Free_flg = Attribute2;
	pDwork_slot->Attribute                       = (int)pData->Attribute;
	pDwork_slot->Pos_x                             = (int)pData->Pos_x;
	pDwork_slot->Pos_y                             = (int)pData->Pos_y;
	pDwork_slot->Pos_z                             = (int)pData->Pos_z;
	pDwork_slot->Cdir_x                          = pData->Cdir_x;
	pDwork_slot->Cdir_y                          = pData->Cdir_y;
	pDwork_slot->Cdir_z                          = pData->Cdir_z;

	/* Choose reference matrix: world or parent door slot */
	if ((Free_flg & 0x10) != 0) {
		pMat = &pDwork[Free_flg & 0xf]->Workm;
	} else {
		pMat = &GsWSMATRIX;
	}
	pDwork_slot->pSuper = (ULONG *)pMat;

	if ((Free_flg & 0x800) != 0) {
		pDoor->Sound_flg = 1;
	}

	pSce->Data = (UCHAR *)(pData + 1);
	Door_model_init(pDwork_slot, (UINT)pDwork_slot->Model_no);
	return 1;
}

/* DS 0x801fb700 (Door_snd_head value): retail forms the EDT/VH staging address as a lui/ori constant (no pointer variable is read) */
#define DOOR_SND_HEAD_ADDR ((DOOR_SND_HEAD *)0x801fb700)

/* ------------------------------------------------------------------ */
/* Door_snd_trans                                                       */
/* Loads door sound bank from CD into SPU and opens it as a VAB.       */
/* Retries on timeout; handles Bg_set_mode deferral until data ready.  */
/* ------------------------------------------------------------------ */
/* DS 0x80014cd0 (Door_snd_trans) */
/* STRICT */
void Door_snd_trans(void)
{
	typedef struct { UCHAR b[sizeof(DOOR_SND_HEAD)]; } SND_RAW;
	SHORT        Bg_clr_sw;
	ULONG        Sound_size;
	DOOR_INFO   *pDoor_info;
	UCHAR        Door_no;
	ULONG        File_no;
	ULONG        Wait_ctr;
	UCHAR        Sound_sum;
	SHORT        Vab_ret;
	ULONG       *Address;
	struct tagCD *pCd;
	signed char *pVab;

	Bg_clr_sw = 0;
	/* DS holds &CD in s5 for the whole function. */
	pCd = &Cd;
	Door_no   = (G.pSce_aot_on)->Dtex_type;

/* The three timeout exits jump back here (SpuSetTransferMode), as in DS; there is no outer loop. */
retry:
	SpuSetTransferMode(0);
	pDoor_info = &Dinfo[(G.pSce_aot_on)->Dtex_type];
	G.Status_flg |= STAT_DOOR_LOAD;

	/* Wait for previous texture DMA */
	while (Door_init_flg != 0) {
		Task_sleep(1);
	}

	File_no    = (ULONG)Dtex_file[Door_no];
	Sound_size = (ULONG)pDoor_info->Sound_size;
	/* DS loads Sound_sum with Sound_size and stores it into CD.Fsum after the sector computation. */
	Sound_sum  = pDoor_info->Sound_sum;

	pCd->Fsector = (UINT)floc[File_no].sector +
				 (UINT)floc[File_no].sec_high * 0x10000;

	Address    = (ULONG *)((UCHAR *)DOOR_DATA_ADDR - Sound_size);
	pCd->Fsize   = Sound_size;
	pCd->Fsum    = Sound_sum;

	Cd_read(File_no, Address, 3, (UCHAR *)"DOOR SOUND");

	/* Copy VAB header to staging area */
	*(SND_RAW *)DOOR_SND_HEAD_ADDR = *(SND_RAW *)Address;

	pEdt_adr[0] = (EDT_TABLE_WORK *)DOOR_SND_HEAD_ADDR;
	pVh_tbl[0]  = (ULONG *)((UCHAR *)DOOR_SND_HEAD_ADDR + DOOR_SND_HEAD_ADDR->Vh_offset);

	/* Close previous VAB if open (DS forms &Vab_id once in a saved register for this test) */
	pVab = (signed char *)Vab_id;
	if (*pVab >= 0) {
		SsVabClose((SHORT)*pVab);
		*pVab = -1;
	}

	/* Wait for any pending SPU transfer to complete */
	Wait_ctr = 0;
	while ((Vab_ret = SsVabTransCompleted(0)) == 0) {
		Task_sleep(1);
	}

	/* Open VH with timeout retry */
	do {
		Vab_ret = SsVabOpenHeadSticky((UCHAR *)pVh_tbl[0], 0, 0x3dc50);
		Vab_id[0] = (char)Vab_ret;

		if (((G.System_flg & SYS_FADE_OUT) == 0) && (!Bg_clr_sw)) {
			Bg_set_mode(2, 0);
			Bg_clr_sw = 1;
		}

		Task_sleep(1);
		Wait_ctr++;
		if (0xb4 < Wait_ctr) goto retry;
	} while ((signed char)Vab_id[0] == -1);

	/* Transfer VB body with timeout retry */
	Wait_ctr = 0;
	do {
		Task_sleep(1);
		Wait_ctr++;
		if (0xb4 < Wait_ctr) goto retry;

		Vab_ret = SsVabTransBody((UCHAR *)DOOR_DATA_ADDR + sizeof(DOOR_SND_HEAD) - Sound_size, (SHORT)(signed char)Vab_id[0]);
	} while (Vab_ret == -1);

	/* Restart the watchdog counter that Snd_cd_watchdog bumps (SND.C, DS 0x800a7fac) */
	Cd_watchdog_cnt = 0;
	do {
		Snd_cd_watchdog();
		if (((G.System_flg & SYS_FADE_OUT) == 0) && (!Bg_clr_sw)) {
			Bg_set_mode(2, 0);
			Bg_clr_sw = 1;
		}
		Task_sleep(1);
		Vab_ret = SsVabTransCompleted(0);
	} while (Vab_ret == 0);

	G.Status_flg &= ~STAT_DOOR_LOAD;
}

/* ------------------------------------------------------------------ */
/* Door_texture_load                                                    */
/* Issues a CD read for the door texture data into the work buffer.    */
/* ------------------------------------------------------------------ */
/* DS 0x80015064 (Door_texture_load) */
/* STRICT */
void Door_texture_load(void)
{
	ULONG       Sector;
	ULONG       File_no;
	DOOR_INFO  *pDoor_info;
	UCHAR       Door_no;

	Door_no    = (G.pSce_aot_on)->Dtex_type;
	pDoor_info = &Dinfo[Door_no];
	File_no    = (ULONG)Dtex_file[Door_no];

	Sector     = (UINT)floc[File_no].sector +
				 (UINT)floc[File_no].sec_high * 0x10000;
	Sector    += pDoor_info->Sector_offset;
	Cd.Fsum    = pDoor_info->Data_sum;
	Cd.Fsize   = (ULONG)pDoor_info->Data_size;
	G.Status_flg |= STAT_DOOR_LOAD;
	Cd.Fsector = Sector;

	Cd_read(File_no, (ULONG *)DOOR_DATA_ADDR, 3, (UCHAR *)"DOOR TEXTURE");
}

/* ------------------------------------------------------------------ */
/* Bgm_unlock_ck                                                 80015128 */
/* Retail addition. Once 7 or more of the item flags 0xf8..0xff are    */
/* set, sets Common_flg 0xfc and unlocks the extra BGM table entries.  */
/* ------------------------------------------------------------------ */
/* DS 0x80015128 (Bgm_unlock_ck) */
/* STRICT */
void Bgm_unlock_ck(void)
{
	ULONG Flg_cnt;
	ULONG Flg_no;
	ULONG Bgm_no;

	Flg_cnt = 0;
	if (Flg_ck(G.SaveData.Common_flg, 0xfc) == 0) {
		for (Flg_no = 0xf8; Flg_no < 0x100; Flg_no++) {
			if (Flg_ck(G.SaveData.Item_flg, Flg_no) != 0) {
				Flg_cnt++;
			}
		}
		if (6 < Flg_cnt) {
			Flg_on(G.SaveData.Common_flg, 0xfc);
			Snd_bgm_tbl_set(0x105ff34);
			for (Bgm_no = 7; Bgm_no < 0x18; Bgm_no++) {
				if (Bgm_no == 0xf) {
					Bgm_no = 0x10;
				}
				Snd_bgm_tbl_set(Bgm_no << 0x10 | 0x100ff34);
			}
			for (Bgm_no = 0; Bgm_no < 0x1c; Bgm_no++) {
				if (Bgm_no == 8) {
					Bgm_no = 9;
				}
				if (Bgm_no == 0x17) {
					Bgm_no = 0x19;
				}
				Snd_bgm_tbl_set(Bgm_no << 0x10 | 0x200ff34);
			}
			for (Bgm_no = 0; Bgm_no < 0xc; Bgm_no++) {
				if (Bgm_no == 5) {
					Bgm_no = 7;
				}
				Snd_bgm_tbl_set(Bgm_no << 0x10 | 0x300ff34);
			}
		}
	}
}

/* DS 0x800d4dd8, DOOR_WORK slot pointers (all zero in the EXE image) */
DOOR_WORK *pDwork[10];

/* DS 0x800dbb70 (Fade_rtn): defined in SND.C. This tentative definition is test-only: it makes the object first appear here, ahead of ESP, for the PSYLINK common order. */
UCHAR Fade_rtn;
