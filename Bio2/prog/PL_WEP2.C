/*
 * PL_WEP2.C - Player weapon attack routines (per-weapon, bow gun)
 * Resident Evil 2 (SLUS-00748) decompilation
 * Source: D:\Bio2\prog\PL_WEP2.C
 */

#include "TYPES.H"
#include "CD.H"
#include "MAIN.H"
#include <LIBCD.H>
#include <LIBGS.H>
#include <LIBGTE.H>
#include "PL_WEP2.H"
#include "EM_SUB.H"
#include "ESP.H"
#include "ESP_R.H"
#include "JOINT.H"
#include "MD_SUB.H"
#include "PAD.H"
#include "PLAYER.H"
#include "PL_WEP.H"
#include "SCA.H"
#include "SCE_AT.H"
#include "SND.H"
#include "STATUS.H"
#include "GAME.H"
#include "SCE2.H"
#include "SUB.H"
#include "flag.h"
#include "DIVCHK.H"


/*
 * pl_mv05
 * line = 18, file = D:\Bio2\prog\PL_WEP2.C
 */
/* Player weapon-motion dispatcher. Status_flg bits 0xc0 are set first (weapon in use), then the handler
 * for the weapon type (Type & 0xfff) runs. When the player is standing still (Spd_x == 0) a footstep is
 * played (Foot_set_pl); its third argument is bit 7 of Pl_weapon_kyan[Type - 1][Id & 1]. The low 7 bits
 * of the same bytes are the Move_cnt limits that the weapon handlers compare against. */
/* DS 0x80043df8 (pl_mv05) */
/* STRICT */
VOID pl_mv05(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq)
{
	G.Status_flg |= 0xc0;
	pl_mv05_w_tbl[(pEm->Type & 0xfff) - 1](pEm, (ULONG)pEm->pSub0_kan_t_ptr, (ULONG)pEm->pSub0_seq_t_ptr, G.Key);
	if ((pEm->Spd_x == 0) && ((pEm->Routine_2 != 0 || (pEm->Hokan_flg == 0)))) {
		Foot_set_pl(pEm, 0, (ULONG)(Pl_weapon_kyan[(pEm->Type & 0xfff) - 1][pEm->Id & 1] >> 7));
	}
	return;
}

/*
 * pl_w01_t2_init
 * line = 47, file = D:\Bio2\prog\PL_WEP2.C
 */
/* DS 0x80043ecc (pl_w01_t2_init) */
/* STRICT */
VOID pl_w01_t2_init(ENEMY_WORK *pEm)
{
	return;
}

/*
 * pl_w02_t2_init
 * line = 51, file = D:\Bio2\prog\PL_WEP2.C
 */
/* Init for weapon type 2: calls Tama_decrease_i for this weapon type. */
/* DS 0x80043ed4 (pl_w02_t2_init) */
/* STRICT */
VOID pl_w02_t2_init(ENEMY_WORK *pEm)
{
	Tama_decrease_i(pEm->Type & 0xfff, 0);
	return;
}

/*
 * pl_w03_t2_init
 * line = 57, file = D:\Bio2\prog\PL_WEP2.C
 */
/* DS 0x80043efc (pl_w03_t2_init) */
/* STRICT */
VOID pl_w03_t2_init(ENEMY_WORK *pEm)
{
	Tama_decrease_i(pEm->Type & 0xfff, 0);
	return;
}

/*
 * pl_w04_t2_init
 * line = 62, file = D:\Bio2\prog\PL_WEP2.C
 */
/* DS 0x80043f24 (pl_w04_t2_init) */
/* STRICT */
VOID pl_w04_t2_init(ENEMY_WORK *pEm)
{
	return;
}

/*
 * pl_w05_t2_init
 * line = 69, file = D:\Bio2\prog\PL_WEP2.C
 */
/* DS 0x80043f2c (pl_w05_t2_init) */
/* STRICT */
VOID pl_w05_t2_init(ENEMY_WORK *pEm)
{
	Tama_decrease_i(pEm->Type & 0xfff, 0);
	return;
}

/*
 * pl_w06_t2_init
 * line = 74, file = D:\Bio2\prog\PL_WEP2.C
 */
/* DS 0x80043f54 (pl_w06_t2_init) */
/* STRICT */
VOID pl_w06_t2_init(ENEMY_WORK *pEm)
{
	Tama_decrease_i(pEm->Type & 0xfff, 0);
	return;
}

/*
 * pl_w07_t2_init
 * line = 79, file = D:\Bio2\prog\PL_WEP2.C
 */
/* DS 0x80043f7c (pl_w07_t2_init) */
/* STRICT */
VOID pl_w07_t2_init(ENEMY_WORK *pEm)
{
	Tama_decrease_i(pEm->Type & 0xfff, 0);
	return;
}

/*
 * pl_w08_t2_init
 * line = 84, file = D:\Bio2\prog\PL_WEP2.C
 */
/* DS 0x80043fa4 (pl_w08_t2_init) */
/* STRICT */
VOID pl_w08_t2_init(ENEMY_WORK *pEm)
{
	Tama_decrease_i(pEm->Type & 0xfff, 0);
	return;
}

/*
 * pl_w09_t2_init
 * line = 89, file = D:\Bio2\prog\PL_WEP2.C
 */
/* DS 0x80043fcc (pl_w09_t2_init) */
/* STRICT */
VOID pl_w09_t2_init(ENEMY_WORK *pEm)
{
	Tama_decrease_i(pEm->Type & 0xfff, 0);
	return;
}

/*
 * pl_w0a_t2_init
 * line = 94, file = D:\Bio2\prog\PL_WEP2.C
 */
/* DS 0x80043ff4 (pl_w0a_t2_init) */
/* STRICT */
VOID pl_w0a_t2_init(ENEMY_WORK *pEm)
{
	Tama_decrease_i(pEm->Type & 0xfff, 0);
	return;
}

/*
 * pl_w0b_t2_init
 * line = 99, file = D:\Bio2\prog\PL_WEP2.C
 */
/* DS 0x8004401c (pl_w0b_t2_init) */
/* STRICT */
VOID pl_w0b_t2_init(ENEMY_WORK *pEm)
{
	Tama_decrease_i(pEm->Type & 0xfff, 0);
	return;
}

/*
 * pl_w0c_t2_init
 * line = 104, file = D:\Bio2\prog\PL_WEP2.C
 */
/* DS 0x80044044 (pl_w0c_t2_init) */
/* STRICT */
VOID pl_w0c_t2_init(ENEMY_WORK *pEm)
{
	G.Room_player_flg &= 0xfffe;
	pl_bow_init(pEm, 0);
	pl_bow_init(pEm, 1);
	pl_bow_init(pEm, 2);
	Tama_decrease_i(pEm->Type & 0xfff, 0);
	Tama_decrease_i(pEm->Type & 0xfff, 0);
	Tama_decrease_i(pEm->Type & 0xfff, 0);
	return;
}

/*
 * pl_w0d_t2_init
 * line = 117, file = D:\Bio2\prog\PL_WEP2.C
 */
/* DS 0x800440cc (pl_w0d_t2_init) */
/* STRICT */
VOID pl_w0d_t2_init(ENEMY_WORK *pEm)
{
	Tama_decrease_i(pEm->Type & 0xfff, 0);
	return;
}

/*
 * pl_w0e_t2_init
 * line = 122, file = D:\Bio2\prog\PL_WEP2.C
 */
/* DS 0x800440f4 (pl_w0e_t2_init) */
/* STRICT */
VOID pl_w0e_t2_init(ENEMY_WORK *pEm)
{
	return;
}

/*
 * pl_w0f_t2_init
 * line = 127, file = D:\Bio2\prog\PL_WEP2.C
 */
/* DS 0x800440fc (pl_w0f_t2_init) */
/* STRICT */
VOID pl_w0f_t2_init(ENEMY_WORK *pEm)
{
	return;
}

/*
 * pl_w10_t2_init
 * line = 132, file = D:\Bio2\prog\PL_WEP2.C
 */
/* DS 0x80044104 (pl_w10_t2_init) */
/* STRICT */
VOID pl_w10_t2_init(ENEMY_WORK *pEm)
{
	return;
}

/*
 * pl_w11_t2_init
 * line = 137, file = D:\Bio2\prog\PL_WEP2.C
 */
/* DS 0x8004410c (pl_w11_t2_init) */
/* STRICT */
VOID pl_w11_t2_init(ENEMY_WORK *pEm)
{
	Tama_decrease_i(pEm->Type & 0xfff, 0);
	return;
}

/*
 * pl_w12_t2_init
 * line = 142, file = D:\Bio2\prog\PL_WEP2.C
 */
/* DS 0x80044134 (pl_w12_t2_init) */
/* STRICT */
VOID pl_w12_t2_init(ENEMY_WORK *pEm)
{
	return;
}

/*
 * pl_w01_t2_move
 * line = 148, file = D:\Bio2\prog\PL_WEP2.C
 */
/* Plays the sound for this motion frame when the frame word has bit 0x100000 set; the sound number is
 * the frame's 0xf0000 nibble on top of the 0x1000001 base. */
/* DS 0x8004413c (pl_w01_t2_move) */
/* STRICT */
VOID pl_w01_t2_move(ENEMY_WORK *pEm)
{
	if ((*pEm->pNow_seq & 0x100000) != 0) {
		Snd_se_stad((*pEm->pNow_seq & 0xf0000) | 0x1000001, (VECTOR *)&pEm->Pos_x);
	}
	return;
}

/*
 * pl_w02_t2_move
 * line = 157, file = D:\Bio2\prog\PL_WEP2.C
 */
/* DS 0x8004418c (pl_w02_t2_move) */
/* STRICT */
VOID pl_w02_t2_move(ENEMY_WORK *pEm)
{
	PARTS_W *pParts;
	SVECTOR esp_vec;

	if (pEm->Move_cnt == 1) {
		pParts = pEm->pSin_parts_ptr;
		/* DS keeps one register: the part array base is replaced by the address of the Workm of part 0xb (lw, then a single addiu 1964) */
		pParts = (PARTS_W *)&pParts[0xb].Workm;
		esp_vec.vx = 0x8a;
		esp_vec.vy = 0x267;
		esp_vec.vz = 8;
		Esp_call(0x30a0e00, 0, (MATRIX *)pParts, &esp_vec);
		Esp_call(0x1000e00, 0, (MATRIX *)pParts, &esp_vec);
	}
	if (pEm->Move_cnt == 3) {
		pParts = pEm->pSin_parts_ptr;
		pParts = (PARTS_W *)&pParts[0xb].Workm;
		esp_vec.vx = 0x15e;
		esp_vec.vy = 0x28;
		esp_vec.vz = -0xf;
		Esp_call(0x3080900, 0, (MATRIX *)pParts, &esp_vec);
		Esp_call(0x3080900, 0, (MATRIX *)pParts, &esp_vec);
		Esp_call(0x2000700, (SHORT)((USHORT)G.Player.Cdir_y + 0x514), (MATRIX *)pParts, &esp_vec);
	}
	return;
}

/*
 * pl_w03_t2_move
 * line = 180, file = D:\Bio2\prog\PL_WEP2.C
 */
/* DS 0x8004429c (pl_w03_t2_move) */
/* STRICT */
VOID pl_w03_t2_move(ENEMY_WORK *pEm)
{
	PARTS_W *pParts;
	SVECTOR esp_vec;

	if (pEm->Move_cnt == 1) {
		pParts = pEm->pSin_parts_ptr;
		/* DS keeps one register: the part array base is replaced by the address of the Workm of part 0xb (lw, then a single addiu 1964) */
		pParts = (PARTS_W *)&pParts[0xb].Workm;
		esp_vec.vx = 0x8a;
		esp_vec.vy = 0x267;
		esp_vec.vz = 8;
		Esp_call(0x30a0e00, 0, (MATRIX *)pParts, &esp_vec);
		Esp_call(0x1000e00, 0, (MATRIX *)pParts, &esp_vec);
	}
	if (pEm->Move_cnt == 3) {
		pParts = pEm->pSin_parts_ptr;
		pParts = (PARTS_W *)&pParts[0xb].Workm;
		esp_vec.vx = 0xa0;
		esp_vec.vy = 200;
		esp_vec.vz = 0x3c;
		Esp_call(0x3080900, 0, (MATRIX *)pParts, &esp_vec);
		Esp_call(0x3080900, 0, (MATRIX *)pParts, &esp_vec);
		Esp_call(0x2000700, (SHORT)((USHORT)G.Player.Cdir_y + 0x514), (MATRIX *)pParts, &esp_vec);
	}
	return;
}

/*
 * pl_w04_t2_move
 * line = 203, file = D:\Bio2\prog\PL_WEP2.C
 */
/* DS 0x800443ac (pl_w04_t2_move) */
/* STRICT */
VOID pl_w04_t2_move(ENEMY_WORK *pEm)
{
	PARTS_W *pParts;
	SVECTOR esp_vec;

	if (((pEm->Move_cnt == 1) || (pEm->Move_cnt == 4)) || (pEm->Move_cnt == 7)) {
		pParts = pEm->pSin_parts_ptr;
		/* DS keeps one register: the part array base is replaced by the address of the Workm of part 0xb (lw, then a single addiu 1964) */
		pParts = (PARTS_W *)&pParts[0xb].Workm;
		esp_vec.vx = 0x78;
		esp_vec.vy = 600;
		esp_vec.vz = -0x8a;
		Esp_call(0x30a0d00, 0, (MATRIX *)pParts, &esp_vec);
		Esp_call(0x1000d00, 0, (MATRIX *)pParts, &esp_vec);
	}
	if (((pEm->Move_cnt == 3) || (pEm->Move_cnt == 6)) || (pEm->Move_cnt == 10)) {
		pParts = pEm->pSin_parts_ptr;
		pParts = (PARTS_W *)&pParts[0xb].Workm;
		esp_vec.vx = 0xa0;
		esp_vec.vy = 200;
		esp_vec.vz = 0x3c;
		Esp_call(0x3080900, 0, (MATRIX *)pParts, &esp_vec);
		Esp_call(0x3080900, 0, (MATRIX *)pParts, &esp_vec);
		Esp_call(0x2000700, (SHORT)((USHORT)G.Player.Cdir_y + 0x514), (MATRIX *)pParts, &esp_vec);
	}
	return;
}

/*
 * pl_w05_t2_move
 * line = 226, file = D:\Bio2\prog\PL_WEP2.C
 */
/* DS 0x800444e0 (pl_w05_t2_move) */
/* STRICT */
VOID pl_w05_t2_move(ENEMY_WORK *pEm)
{
	PARTS_W *pParts;
	SVECTOR esp_vec;

	if (pEm->Move_cnt == 1) {
		pParts = pEm->pSin_parts_ptr;
		esp_vec.vx = 0x6e;
		esp_vec.vy = 0x29e;
		esp_vec.vz = -10;
		/* DS keeps one register: the part array base is replaced by the address of the Workm of part 0xb (lw, then a single addiu 1964) */
		pParts = (PARTS_W *)&pParts[0xb].Workm;
		Esp_call(0x30a1400, 0, (MATRIX *)pParts, &esp_vec);
		Esp_call(0x1001d00, 0, (MATRIX *)pParts, &esp_vec);
	}
	if (pEm->Move_cnt == 4) {
		pParts = pEm->pSin_parts_ptr;
		esp_vec.vx = 0x14a;
		esp_vec.vy = 0x32;
		esp_vec.vz = 0;
		pParts = (PARTS_W *)&pParts[0xb].Workm;
		Esp_call(0x3080900, 0, (MATRIX *)pParts, &esp_vec);
		Esp_call(0x3080900, 0, (MATRIX *)pParts, &esp_vec);
		Esp_call(0x2000900, (SHORT)((USHORT)G.Player.Cdir_y + 0x694), (MATRIX *)pParts, &esp_vec);
	}
	return;
}

/*
 * pl_w06_t2_move
 * line = 249, file = D:\Bio2\prog\PL_WEP2.C
 */
/* DS 0x800445ec (pl_w06_t2_move) */
/* STRICT */
VOID pl_w06_t2_move(ENEMY_WORK *pEm)
{
	PARTS_W *pParts;
	SVECTOR esp_vec;

	if (pEm->Move_cnt == 1) {
		pParts = pEm->pSin_parts_ptr;
		/* DS keeps one register: the part array base is replaced by the address of the Workm of part 0xb (lw, then a single addiu 1964) */
		pParts = (PARTS_W *)&pParts[0xb].Workm;
		esp_vec.vx = 0x82;
		esp_vec.vy = 900;
		esp_vec.vz = -10;
		Esp_call(0x30a1800, 0, (MATRIX *)pParts, &esp_vec);
		Esp_call(0x1002000, 0, (MATRIX *)pParts, &esp_vec);
		esp_vec.vy = 0x44c;
		Esp_call(0x1023000, 0, (MATRIX *)pParts, &esp_vec);
	}
	if (pEm->Move_cnt == 4) {
		pParts = pEm->pSin_parts_ptr;
		pParts = (PARTS_W *)&pParts[0xb].Workm;
		esp_vec.vx = 0x14a;
		esp_vec.vy = 0x32;
		esp_vec.vz = 0;
		Esp_call(0x3080900, 0, (MATRIX *)pParts, &esp_vec);
		Esp_call(0x3080900, 0, (MATRIX *)pParts, &esp_vec);
		Esp_call(0x2000900, (SHORT)((USHORT)G.Player.Cdir_y + 0x694), (MATRIX *)pParts, &esp_vec);
	}
	G.Status_flg &= ~STAT_BG_HOLD;
	return;
}

/*
 * pl_w07_t2_move
 * line = 275, file = D:\Bio2\prog\PL_WEP2.C
 */
/* DS 0x80044730 (pl_w07_t2_move) */
/* STRICT */
VOID pl_w07_t2_move(ENEMY_WORK *pEm)
{
	PARTS_W *pParts;
	SVECTOR esp_vec;

	if (pEm->Move_cnt == 1) {
		pParts = pEm->pSin_parts_ptr;
		/* DS keeps one register: the part array base is replaced by the address of the Workm of part 0xb (lw, then a single addiu 1964) */
		pParts = (PARTS_W *)&pParts[0xb].Workm;
		esp_vec.vx = 0x96;
		esp_vec.vy = 0x514;
		esp_vec.vz = 0;
		Esp_call(0x1001d00, 0, (MATRIX *)pParts, &esp_vec);
		Esp_call(0x1041000, 0, (MATRIX *)pParts, &esp_vec);
		Esp_call(0x30c1800, 0, (MATRIX *)pParts, &esp_vec);
		esp_vec.vy = 0x708;
		Esp_call(0x30e1000, 0, (MATRIX *)pParts, &esp_vec);
		Esp_call(0x1025000, 0, (MATRIX *)pParts, &esp_vec);
		esp_vec.vy = 0x8fc;
		Esp_call(0x30e1d00, 0, (MATRIX *)pParts, &esp_vec);
	}
	if (pEm->Move_cnt == 26) {
		pParts = pEm->pSin_parts_ptr;
		pParts = (PARTS_W *)&pParts[0xb].Workm;
		esp_vec.vx = 0xb8;
		esp_vec.vy = 0x22e;
		esp_vec.vz = -0x50;
		Esp_call(0x3080d00, 0, (MATRIX *)pParts, &esp_vec);
		Esp_call(0x2020900, (SHORT)((USHORT)G.Player.Cdir_y + 0x514), (MATRIX *)pParts, &esp_vec);
	}
	if (pEm->Move_cnt == 27) {
		PARTS_W *pParts_b;

		pParts_b = pEm->pSin_parts_ptr;
		esp_vec.vx = 0xb8;
		esp_vec.vy = 0x21a;
		esp_vec.vz = -0x50;
		Esp_call(0x3080d00, 0, &pParts_b[0xb].Workm, &esp_vec);
	}
	if ((*pEm->pNow_seq & 0x100000) != 0) {
		Snd_se_stad((*pEm->pNow_seq & 0xf0000) | 0x1000001, (VECTOR *)&pEm->Pos_x);
	}
	return;
}

/*
 * pl_w08_t2_move
 * line = 319, file = D:\Bio2\prog\PL_WEP2.C
 */
/* DS 0x80044908 (pl_w08_t2_move) */
/* STRICT */
VOID pl_w08_t2_move(ENEMY_WORK *pEm)
{
	PARTS_W *pParts;
	SVECTOR esp_vec;

	if (pEm->Move_cnt == 1) {
		pParts = pEm->pSin_parts_ptr;
		/* DS keeps one register: the part array base is replaced by the address of the Workm of part 0xb (lw, then a single addiu 1964) */
		pParts = (PARTS_W *)&pParts[0xb].Workm;
		esp_vec.vx = 0x30c;
		esp_vec.vy = 0x532;
		esp_vec.vz = 0;
		Esp_call(0x1002900, 0, (MATRIX *)pParts, &esp_vec);
		Esp_call(0x1041600, 0, (MATRIX *)pParts, &esp_vec);
		Esp_call(0x1054000, 0, (MATRIX *)pParts, &esp_vec);
		Esp_call(0x30c1600, 0, (MATRIX *)pParts, &esp_vec);
		esp_vec.vx = 0x3bf;
		esp_vec.vy = 0x65e;
		Esp_call(0x30e0e00, 0, (MATRIX *)pParts, &esp_vec);
		Esp_call(0x1041800, 0, (MATRIX *)pParts, &esp_vec);
		esp_vec.vx = 0x4e5;
		esp_vec.vy = 0x852;
		Esp_call(0x30e1600, 0, (MATRIX *)pParts, &esp_vec);
		Esp_call(0x1035900, 0, (MATRIX *)pParts, &esp_vec);
		Esp_call(0x1041a00, 0, (MATRIX *)pParts, &esp_vec);
		esp_vec.vx = 0x646;
		esp_vec.vy = 0xaaa;
		Esp_call(0x30e2000, 0, (MATRIX *)pParts, &esp_vec);
	}
	if (pEm->Move_cnt == 5) {
		pParts = pEm->pSin_parts_ptr;
		pParts = (PARTS_W *)&pParts[0xb].Workm;
		esp_vec.vx = 0xb8;
		esp_vec.vy = 0x22e;
		esp_vec.vz = -0x50;
		Esp_call(0x3080d00, 0, (MATRIX *)pParts, &esp_vec);
		Esp_call(0x2020900, (SHORT)((USHORT)G.Player.Cdir_y + 0x514), (MATRIX *)pParts, &esp_vec);
	}
	if (pEm->Move_cnt == 6) {
		PARTS_W *pParts_b;

		pParts_b = pEm->pSin_parts_ptr;
		esp_vec.vx = 0xb8;
		esp_vec.vy = 0x21a;
		esp_vec.vz = -0x50;
		Esp_call(0x3080d00, 0, &pParts_b[0xb].Workm, &esp_vec);
	}
	G.Status_flg &= ~STAT_BG_HOLD;
	return;
}

/*
 * pl_w09_t2_move
 * line = 362 (approx), file = D:\Bio2\prog\PL_WEP2.C
 */
/* DS 0x80044b44 (pl_w09_t2_move) */
VOID pl_w09_t2_move(ENEMY_WORK *pEm)
{
	SHORT spd_x;
	UCHAR esp_idx;
	ULONG tama_ck;
	UINT trg_cnt;
	MATRIX *pMtx;
	ULONG esp_no;
	UCHAR Pl_idx;
	SVECTOR esp_vec;
	/* DS 0x80011030: 12-byte initialiser template in .rdata, block-copied into the local (lwl/lwr pairs) */
	SHORT mv_tbl[2][3] = { { 0, -120, -240 }, { 250, 200, 150 } };

	/* table base kept in a saved register, as in the DS routine */
	if (pEm->Move_cnt == 1) {
		Pl_idx = (ULONG)(G.Player.Status_flg >> 0xf);
		pMtx = &pEm->pSin_parts_ptr[0xb].Workm;
		esp_vec.vx = 120;
		esp_vec.vy = 1200;
		esp_vec.vz = 0;
		Esp_call(0x1002000, 0, pMtx, &esp_vec);
		esp_idx = Esp_call(0x20c0a00, pEm->Cdir_y, pMtx, &esp_vec);
		esp_no = (ULONG)esp_idx;
		if (esp_no < 0xff) {
			Esp[esp_no].Add_x = -10;
			spd_x = mv_tbl[Pl_idx][0];
			Esp[esp_no].Speed_y = 600;
			Esp[esp_no].Speed_z = 0;
			Esp[esp_no].Speed_x = spd_x;
		}
		esp_idx = Esp_call(0x20c0a00, pEm->Cdir_y, pMtx, &esp_vec);
		esp_no = (ULONG)esp_idx;
		if (esp_no < 0xff) {
			Esp[esp_no].Add_x = -20;
			spd_x = mv_tbl[Pl_idx][1];
			Esp[esp_no].Speed_y = 400;
			Esp[esp_no].Speed_z = 100;
			Esp[esp_no].Speed_x = spd_x;
		}
		esp_idx = Esp_call(0x20c0a00, pEm->Cdir_y, pMtx, &esp_vec);
		esp_no = (ULONG)esp_idx;
		if (esp_no < 0xff) {
			Esp[esp_no].Add_x = -20;
			spd_x = mv_tbl[Pl_idx][1];
			Esp[esp_no].Speed_y = 400;
			Esp[esp_no].Speed_z = -100;
			Esp[esp_no].Speed_x = spd_x;
		}
		esp_idx = Esp_call(0x20c0a00, pEm->Cdir_y, pMtx, &esp_vec);
		esp_no = (ULONG)esp_idx;
		if (esp_no < 0xff) {
			Esp[esp_no].Add_x = -40;
			spd_x = mv_tbl[Pl_idx][2];
			Esp[esp_no].Speed_y = 250;
			Esp[esp_no].Speed_z = 50;
			Esp[esp_no].Speed_x = spd_x;
		}
		esp_idx = Esp_call(0x20c0a00, pEm->Cdir_y, pMtx, &esp_vec);
		esp_no = (ULONG)esp_idx;
		if (esp_no < 0xff) {
			Esp[esp_no].Add_x = -40;
			spd_x = mv_tbl[Pl_idx][2];
			Esp[esp_no].Speed_y = 250;
			Esp[esp_no].Speed_z = -50;
			Esp[esp_no].Speed_x = spd_x;
		}
	}
	if (pEm->Move_cnt == 8) {
		tama_ck = Tama_ck_i(pEm->Type & 0xfff);
		if (tama_ck == 0) {
			*(USHORT *)&pEm->Routine_2 = 0x1;		/* Routine_2 1, Routine_3 0 (DS: one sh at +0x6) */
			*(UINT *)&pEm->Spd_x = 0;		/* Spd_x and Spd_y (DS: one sw at +0x144) */
			pEm->Spd_z = 0;
		}
	}
	trg_cnt = 10;
	if (pEm->Move_no == 12) {
		trg_cnt = 9;
	}
	if (pEm->Move_cnt == trg_cnt) {
		G_rot_st(pEm);
		Pad_vib_set0(3, 0);
		Pad_vib_set1(5, 0x96, 0x11);
	}
	if ((*pEm->pNow_seq & 0x100000) != 0) {
		Snd_se_stad((*pEm->pNow_seq & 0xf0000) | 0x1000001, (VECTOR *)&pEm->Pos_x);
	}
	return;
}

/*
 * pl_w0a_t2_move
 * line = (approx 430), file = D:\Bio2\prog\PL_WEP2.C
 */
/* DS 0x80044f44 (pl_w0a_t2_move) */
/* STRICT */
VOID pl_w0a_t2_move(ENEMY_WORK *pEm)
{
	UCHAR mv_cnt;
	MATRIX *pMtx;
	SVECTOR esp_vec;

	if (pEm->Move_cnt == 1) {
		pMtx = &pEm->pSin_parts_ptr[0xb].Workm;
		esp_vec.vx = 0x78;
		esp_vec.vy = 0x4b0;
		esp_vec.vz = 0;
		Esp_call(0x1002000, 0, pMtx, &esp_vec);
		Esp_call(0x20c1000, pEm->Cdir_y, pMtx, &esp_vec);
		Esp_call(0x3081200, 0, pMtx, &esp_vec);
	}
	if ((pEm->Move_cnt == 8) && Tama_ck_i(pEm->Type & 0xfff) == 0) {
		*(USHORT *)&pEm->Routine_2 = 0x0001;		/* Routine_2 1, Routine_3 0 (DS: one sh at +0x6) */
		*(ULONG *)&pEm->Spd_x = 0;		/* Spd_x and Spd_y, one sw at +0x144 (DS: sw zero) */
		pEm->Spd_z = 0;
	}
	mv_cnt = 10;
	if (pEm->Move_no == 12) {
		mv_cnt = 9;
	}
	if (pEm->Move_cnt == mv_cnt) {
		G_rot_st(pEm);
		Pad_vib_set0(3, 0);
		Pad_vib_set1(5, 0x96, 0x11);
	}
	if ((*pEm->pNow_seq & 0x100000) != 0) {
		Snd_se_stad((*pEm->pNow_seq & 0xf0000) | 0x1000001, (VECTOR *)&pEm->Pos_x);
	}
	return;
}

/*
 * pl_w0b_t2_move
 * line = (approx 455), file = D:\Bio2\prog\PL_WEP2.C
 */
/* DS 0x80045090 (pl_w0b_t2_move) */
/* STRICT */
VOID pl_w0b_t2_move(ENEMY_WORK *pEm)
{
	UCHAR mv_cnt;
	MATRIX *pMtx;
	SVECTOR esp_vec;

	if (pEm->Move_cnt == 1) {
		pMtx = &pEm->pSin_parts_ptr[0xb].Workm;
		esp_vec.vx = 0x78;
		esp_vec.vy = 0x4b0;
		esp_vec.vz = 0;
		Esp_call(0x1002000, 0, pMtx, &esp_vec);
		Esp_call(0x20c1000, pEm->Cdir_y, pMtx, &esp_vec);
		Esp_call(0x3081200, 0, pMtx, &esp_vec);
	}
	if ((pEm->Move_cnt == 8) && (Tama_ck_i(pEm->Type & 0xfff) == 0)) {
		*(USHORT *)&pEm->Routine_2 = 0x0001;		/* Routine_2 1, Routine_3 0 (DS: one sh at +0x6) */
		*(ULONG *)&pEm->Spd_x = 0;		/* Spd_x and Spd_y, one sw at +0x144 (DS: sw zero) */
		pEm->Spd_z = 0;
	}
	mv_cnt = 10;
	if (pEm->Move_no == 12) {
		mv_cnt = 9;
	}
	if (pEm->Move_cnt == mv_cnt) {
		G_rot_st(pEm);
		Pad_vib_set0(3, 0);
		Pad_vib_set1(5, 0x96, 0x11);
	}
	if ((*pEm->pNow_seq & 0x100000) != 0) {
		Snd_se_stad((*pEm->pNow_seq & 0xf0000) | 0x1000001, (VECTOR *)&pEm->Pos_x);
	}
	return;
}

/*
 * pl_w0c_t2_move
 * line = 469, file = D:\Bio2\prog\PL_WEP2.C
 */
/* DS 0x800451dc (pl_w0c_t2_move) */
/* STRICT */
VOID pl_w0c_t2_move(ENEMY_WORK *pEm)
{
	if ((*pEm->pNow_seq & 0x100000) != 0) {
		Snd_se_stad((*pEm->pNow_seq & 0xf0000) | 0x1000001, (VECTOR *)&pEm->Pos_x);
	}
	return;
}

/*
 * pl_w0d_t2_move
 * line = 478, file = D:\Bio2\prog\PL_WEP2.C
 */
/* DS 0x8004522c (pl_w0d_t2_move) */
/* STRICT */
VOID pl_w0d_t2_move(ENEMY_WORK *pEm)
{
	MATRIX *pMtx;
	SVECTOR esp_vec;
	SVECTOR esp_rot;

	if (pEm->Move_cnt == 2) {
		/* DS loads pSin_parts_ptr before it stores esp_vec, so the matrix pointer is set first */
		pMtx = &pEm->pSin_parts_ptr[0xb].Workm;
		esp_vec.vx = 0x82;
		esp_vec.vy = 0x2da;
		esp_vec.vz = 0;
		Esp_call(0x1001000, 0, pMtx, &esp_vec);
		esp_vec.vy = 0x118;
		Esp_call(0x1041000, 0, pMtx, &esp_vec);
		/* DS narrows the direction to 16 bits at the call (lhu, addiu, sll 16, sra 16) */
		Esp_call(0x1061000, (SHORT)(pEm->Cdir_y + 0x800), pMtx, &esp_vec);
		Esp_call(0x30a0c00, 0, pMtx, &esp_vec);
		esp_vec.vy = 0x33e;
		Esp_call(0x30c1000, 0, pMtx, &esp_vec);
		esp_vec.vy = 0x38e;
		esp_rot.vz = 0x400;
		esp_rot.vx = 0;
		esp_rot.vy = 0;
		Esp_call3D(0x1073000, 0, pMtx, &esp_vec, &esp_rot);
	}
	return;
}

/*
 * pl_w0e_t2_move
 * line = 488, file = D:\Bio2\prog\PL_WEP2.C
 */
/* DS 0x8004534c (pl_w0e_t2_move) */
/* STRICT */
VOID pl_w0e_t2_move(ENEMY_WORK *pEm)
{
	return;
}

/*
 * pl_w0f_t2_move
 * line = 493, file = D:\Bio2\prog\PL_WEP2.C
 */
/* DS 0x80045354 (pl_w0f_t2_move) */
/* STRICT */
VOID pl_w0f_t2_move(ENEMY_WORK *pEm)
{
	MATRIX *pMat;
	PARTS_W *pParts;
	SVECTOR svec;

	if ((ULONG)pEm->Move_cnt % 3 == 1) {
		pParts = pEm->pSin_parts_ptr + 0xb;
		svec.vx = 0x46;
		svec.vy = 1000;
		if (G.Player.Id >= 4) {
			svec.vz = -100;
		} else {
			svec.vz = -0x3c;
		}
		pMat = &pParts->Workm;
		Esp_call(0x1011000, 0, pMat, &svec);
		Esp_call(0x30c1000, 0, pMat, &svec);
		Pl_weapon_vib(pEm);
	}
	if ((ULONG)pEm->Move_cnt % 6 == 1) {
		PARTS_W *pParts_b;

		pParts_b = pEm->pSin_parts_ptr;
		svec.vx = 0xaa;
		svec.vy = 0x118;
		svec.vz = 0x50;
		Esp_call(0x2010900, (SHORT)((USHORT)G.Player.Cdir_y + 0x4b0), &pParts_b[0xb].Workm, &svec);
	}
	return;
}

/*
 * pl_w10_t2_move
 * line = 522, file = D:\Bio2\prog\PL_WEP2.C
 */
/* DS 0x800454a0 (pl_w10_t2_move) */
/* STRICT */
VOID pl_w10_t2_move(ENEMY_WORK *pEm)
{
	SVECTOR esp_vec;

	if ((ULONG)pEm->Move_cnt % 3 == 1) {
		MATRIX *pMtx;

		pMtx = &pEm->pSin_parts_ptr[0xb].Workm;
		esp_vec.vx = 0x96;
		esp_vec.vy = 0x4b0;
		esp_vec.vz = 0;
		Esp_call(0x31d1200, G.Player.Cdir_y, pMtx, &esp_vec);
		Game.Plight_flg = 1;
	}
	if (pEm->Move_cnt == 1) {
		Snd_se_stad(0x1000001, (VECTOR *)&pEm->pSin_parts_ptr[0xb].Pos_x);
		Pl_weapon_vib(pEm);
	}
	if (pEm->Move_cnt == 11) {
		Snd_se_stad(0x10b0001, (VECTOR *)&pEm->pSin_parts_ptr[0xb].Pos_x);
	}
	return;
}

/*
 * pl_w11_t2_move
 * line = 543, file = D:\Bio2\prog\PL_WEP2.C
 */
/* DS 0x80045588 (pl_w11_t2_move) */
/* STRICT */
VOID pl_w11_t2_move(ENEMY_WORK *pEm)
{
	MATRIX *pMtx;
	SVECTOR esp_vec;

	if (pEm->Move_cnt == 1) {
		pMtx = &pEm->pSin_parts_ptr[0xb].Workm;
		esp_vec.vx = 0;
		esp_vec.vy = 0x44c;
		esp_vec.vz = 0;
		Esp_call(0x1002000, 0, pMtx, &esp_vec);
		Esp_call(0x20d1000, pEm->Cdir_y, pMtx, &esp_vec);
		Esp_call(0x30a1a00, 0, pMtx, &esp_vec);
		esp_vec.vx = 300;
		esp_vec.vy = -900;
		Esp_call(0x30a1500, 0, pMtx, &esp_vec);
	}
	return;
}

/*
 * pl_w12_t2_move
 * line = 562, file = D:\Bio2\prog\PL_WEP2.C
 */
/* DS 0x80045648 (pl_w12_t2_move) */
/* STRICT */
VOID pl_w12_t2_move(ENEMY_WORK *pEm)
{
	LONG rnd_r;
	MATRIX *pMtx;
	PARTS_W *pP_ptr;
	SVECTOR esp_vec;
	SVECTOR esp_rot;

	if ((ULONG)pEm->Move_cnt % 3 == 1) {
		pP_ptr = pEm->pSin_parts_ptr;
		pMtx = &pP_ptr[0xb].Workm;
		esp_vec.vx = -200;
		esp_vec.vy = 0x4ce;
		esp_vec.vz = 0;
		esp_rot.vx = 0;
		esp_rot.vy = -200;
		esp_rot.vz = 0x400;
		Esp_call(0x1001000, 0, pMtx, &esp_vec);
		Esp_call(0x30c0a00, 0, pMtx, &esp_vec);
		esp_vec.vx = -0x96;
		esp_vec.vy = 0x5d2;
		Esp_call3D(0x1075000, 0, pMtx, &esp_vec, &esp_rot);
		Pl_weapon_vib(pEm);
	}
	if ((ULONG)pEm->Move_cnt % 6 == 1) {
		pMtx = &pEm->pSin_parts_ptr[0xb].Workm;
		esp_vec.vx = -200;
		esp_vec.vy = 400;
		esp_vec.vz = 0;
		Esp_call(0x30c1200, 0, pMtx, &esp_vec);
		if ((ULONG)pEm->Move_cnt % 6 == 1) {
			pP_ptr = pEm->pSin_parts_ptr;
			esp_vec.vy = 0x82;
			esp_vec.vx = -200;
			esp_vec.vz = 0x14;
			/* Rnd() is read through a LONG-returning type: the result is not masked after the call, and % 10
			 * below is a signed divide. */
			rnd_r = ((LONG (*)(VOID))Rnd)();
			/* DS adds 0xa00 to the random step (rnd_r % 10 * 0x14) first and then adds the lhu of G.Player.Cdir_y;
			 * only the low 16 bits reach Esp_call, sign-extended by the (SHORT) cast. */
			Esp_call(0x2010a00, (SHORT)(G.Player.Cdir_y + 0xa00 + (rnd_r % 10) * 0x14), &pP_ptr[0xb].Workm, &esp_vec);
		}
	}
	return;
}

/*
 * pl_mv05_w1_t3
 * line = 600, file = D:\Bio2\prog\PL_WEP2.C
 */
/* DS 0x80045850 (pl_mv05_w1_t3) */
/* STRICT */
VOID pl_mv05_w1_t3(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq, ULONG Key)
{
	LONG rnd_r;
	ULONG ck_ret;
	PARTS_W *pP_ptr;
	SVECTOR esp_vec;

	if (pEm->Routine_3 == 0) {
		pEm->Routine_3 = 1;
		*(UINT *)&pEm->Move_no = 0xF0109;		/* Move_no 9, Move_cnt 1, Hokan_flg 15, Mplay_flg 0 (DS: one sw at +0x14c) */
	}
	if (pEm->Water != 0) {
		pP_ptr = pEm->pSin_parts_ptr;
		esp_vec.vx = 0;
		esp_vec.vy = 200;
		esp_vec.vz = 0;
		if ((int)pEm->Water < pP_ptr[0xb].Workm.t[1] + 300) {
			/* DS takes Rnd()'s result straight from v0 with no andi 0xff after the call: the call is made through a
			 * LONG-returning type, as in pl_mv05_w1_t2 (Rnd already returns a value in 0..255). */
			rnd_r = ((LONG (*)(VOID))Rnd)();
			Esp_call((rnd_r * 4 + 0x60c) | 0x1a000000, pEm->Cdir_y, &pP_ptr[0xb].Workm, &esp_vec);
		}
		pP_ptr = pEm->pSin_parts_ptr;
		if ((int)pEm->Water < pP_ptr[0xe].Workm.t[1] + 300) {
			rnd_r = ((LONG (*)(VOID))Rnd)();
			Esp_call((rnd_r * 4 + 0x60c) | 0x1a000000, pEm->Cdir_y, &pP_ptr[0xe].Workm, &esp_vec);
		}
	}
	if ((Key & 8) != 0) {
		pEm->Cdir_y = pEm->Cdir_y + -0x40;
	}
	if ((Key & 2) != 0) {
		pEm->Cdir_y += 0x40;
	}
	ck_ret = Joint_move(pEm, Kan, Seq, 0x10100);
	if (ck_ret != 0) {
		*(UINT *)&pEm->Routine_0 = 0x1;		/* Routine_0 1, Routine_1 0, Routine_2 0, Routine_3 0 (DS: one sw at +0x4) */
		pEm->Neck_flg &= 0xed;
		G.Status_flg &= ~STAT_BG_HOLD;
	}
	return;
}

/*
 * pl_mv05_w1_t4
 * line = 664, file = D:\Bio2\prog\PL_WEP2.C
 */
/* DS 0x800459e4 (pl_mv05_w1_t4) */
/* STRICT */
VOID pl_mv05_w1_t4(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq, ULONG Key)
{
	ULONG ck_ret;
	PARTS_W *pP_ptr;
	SVECTOR esp_vec;

	if (pEm->Routine_3 == 0) {
		pEm->Routine_3 = 1;
		*(UINT *)&pEm->Move_no = 0x70010;		/* Move_no 16, Move_cnt 0, Hokan_flg 7, Mplay_flg 0 (DS: one sw at +0x14c) */
	}
	ck_ret = Joint_move(pEm, Kan, Seq, 0x200);
	if (ck_ret != 0) {
		*(USHORT *)&pEm->Routine_2 = 0x0001;		/* Routine_2 1, Routine_3 0 (DS: one sh at +0x6) */
	}
	if ((*pEm->pNow_seq & 0x100000) != 0) {
		Snd_se_stad((*pEm->pNow_seq & 0xf0000) | 0x1000001, (VECTOR *)&pEm->Pos_x);
	}
	if (((*pEm->pNow_seq & 0x200000) != 0) && ((pEm->Status_flg & 1) != 0)) {
		if ((pEm->Type & 0xfff) == 0xd) {
			/* DS reads pSin_parts_ptr into a2 before the three esp_vec stores and adds the
			   Workm offset of part 11 in the Esp_call delay slot. */
			pP_ptr = pEm->pSin_parts_ptr;
			esp_vec.vx = 100;
			esp_vec.vy = 0xdc;
			esp_vec.vz = 0;
			Esp_call(0x2070800, pEm->Cdir_y, &pP_ptr[0xb].Workm, &esp_vec);
		} else {
			Mag_set(pEm);
		}
		pEm->Status_flg &= 0xfffe;
	}
	if ((*pEm->pNow_seq & 0x400000) != 0) {
		Tama_reload();
		pEm->Status_flg |= 1;
	}
	return;
}

/*
 * pl_mv05_w1_t5
 * line = 696, file = D:\Bio2\prog\PL_WEP2.C
 */
/* DS 0x80045b38 (pl_mv05_w1_t5) */
/* STRICT */
VOID pl_mv05_w1_t5(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq, ULONG Key)
{
	CHAR tmr_old;
	LONG ck_ret;
	ENEMY_WORK *pTgt;

	switch (pEm->Routine_3) {
	case 0:
		pEm->Routine_3 = 1;
		pl_mv05_sub(pEm);
		pTgt = (ENEMY_WORK *)pEm->pEnemy_ptr;
		if (pTgt == pEm) goto end_state;
		*(UINT *)&pEm->Move_no = 0xF0309;		/* Move_no 9, Move_cnt 3, Hokan_flg 15, Mplay_flg 0 (DS: one sw at +0x14c) */
		pEm->Timer3 = 12;
	case 1:
		pTgt = (ENEMY_WORK *)pEm->pEnemy_ptr;
		if (pTgt != pEm) {
			Goto00(pEm, pTgt->Pos_x, pTgt->Pos_z, 0xd8);
		}
		ck_ret = Goto00_ck(pEm, pTgt->Pos_x, pTgt->Pos_z, 0x10);
		if (ck_ret == 0) {
			*(USHORT *)&pEm->Routine_2 = 0x0001;		/* Routine_2 1, Routine_3 0 (DS: one sh at +0x6) */
		}
		tmr_old = pEm->Timer3;
		pEm->Timer3 = tmr_old - 1;
		if (tmr_old != 0) {
			return;
		}
	end_state:
		*(USHORT *)&pEm->Routine_2 = 0x0001;		/* Routine_2 1, Routine_3 0 (DS: one sh at +0x6) */
	default:
		return;
	}
}

/*
 * pl_mv05_sub
 * line = 735, file = D:\Bio2\prog\PL_WEP2.C
 */
/* DS 0x80045c10 (pl_mv05_sub) */
VOID pl_mv05_sub(ENEMY_WORK *pEm)
{
	register ULONG Num;
	register ULONG Max;
	register ULONG i = 2;
	register ULONG Ok = 0;
	register ULONG No = 0;
	register ULONG Mok = 0;
	register ULONG W_num;
	register ENEMY_WORK *pE;
	VECTOR V;

	Num = G.Enemy_num;

	Max = Num;
	if (Num == 0) {
		pEm->pEnemy_ptr = (ULONG *)pEm;
		return;
	}
	do {
		pE = G.pEnemy[i];
		if (pE->Be_flg & 1) {
			Ok++;
			Num--;
			if ((ENEMY_WORK *)pEm->pEnemy_ptr == pE) break;
		}
		i++;
	} while (Num != 0);

	W_num = i;

	i = W_num + 1;
	if (Max == Ok) {
		i = 2;
	}

	Num = Max;
	do {
		pE = G.pEnemy[i];
		if (pE->Be_flg & 1) {
			V.vx = pE->Atd[0].X;
			V.vy = pE->pSin_parts_ptr[pEm->Neck_no].Workm.t[1];
			V.vz = pE->Atd[0].Z;

			Num--;
			if (pE->Life >= 0 && Goto00_ck(pEm, pE->Pos_x, pE->Pos_z, 0x400) == 0
				&& Sca_ck_line((VECTOR *)pEm->pSin_parts_ptr[pEm->Neck_no].Workm.t, &V, 0x80, 1) == 0
				&& (pE->Type & 0xc000) == 0) {
				Mok = No;
				No = i;
			}
		}

		if (&G.pEnemy[i] == G.ppEnemy_end) {
			i = 2;
		} else {
			i++;
		}
	} while (Num != 0);

	if (No == 0) {
		/* DS reaches this store from the Enemy_num == 0 test and from the No == 0 test. */
		pEm->pEnemy_ptr = (ULONG *)pEm;
		return;
	}

	if (W_num == No && Mok != 0) No = Mok;

	pEm->pEnemy_ptr = (ULONG *)G.pEnemy[No];
}

/*
 * pl_bow_init
 * line = 823, file = D:\Bio2\prog\PL_WEP2.C
 */
/* DS 0x80045e78 (pl_bow_init) */
UCHAR pl_bow_init(ENEMY_WORK *pEm, ULONG No)
{
	PARTS_W *pO;
	PARTS_W *pOya;
	PARTS_W *pHand;
	ULONG loop_cnt = 6;
	ULONG bow_idx;

	pO = pEm->pSin_parts_ptr + 0x14;
	if (pEm->Id == 14) {
		pO = pEm->pSin_parts_ptr + 0x11;
	}
	pHand = pEm->pSin_parts_ptr + 0xb;

	bow_idx = 0;
	do {
		if (((PARTS_BOW_FREE_WORK *)pO->Free)->R_0 == 0xff) {
			((PARTS_BOW_FREE_WORK *)pO->Free)->R_0 = 0;
			pO->Be_flg = 1;
			pO->Pos_x = 200;
			pO[1].Be_flg = 1;
			pO->Pos_y = 0x390;
			pO->Pos_z = 0;
			if (No == 1) {
				pO->Pos_z = 100;
			}
			if (No == 2) {
				pO->Pos_z = -100;
			}
			*(ULONG *)&pO->M[0][0] = 0x1000;
			*(ULONG *)&pO->M[0][2] = 0;
			*(ULONG *)&pO->M[1][1] = 0x1000;
			*(ULONG *)&pO->M[2][0] = 0;
			*(ULONG *)&pO->M[2][2] = 0x1000;
			CompM((MATRIX *)pO->pSuper, (MATRIX *)pO->M, &pO->Workm);
			pO->Rot_y = pEm->Cdir_y;
			pOya = pEm->pSin_parts_ptr + 0xb;
			pO->Be_flg = 1;
			pO->pSuper = (ULONG *)&pOya->Workm;
			pO->pOya_parts = (ULONG *)pOya;
			pHand->Timer0 = bow_idx;
			return 1;
		}
		pO += 2;
		bow_idx++;
	} while (--loop_cnt);

	pHand->Timer0++;
	if ((short)pHand->Timer0 > 2) {
		pHand->Timer0 = 0;
	}
	pO = pEm->pSin_parts_ptr + 0x14 + (short)pHand->Timer0 * 2;
	if (pEm->Id == 14) {
		pO -= 3;
	}
	((PARTS_BOW_FREE_WORK *)pO->Free)->R_0 = 0;
	pO->Be_flg = 1;
	pO[1].Be_flg = 1;
	pO->Rot_y = pEm->Cdir_y;
	pOya = pEm->pSin_parts_ptr + 0xb;
	pO->Be_flg = 1;
	pO->pSuper = (ULONG *)&pOya->Workm;
	pO->pOya_parts = (ULONG *)pOya;
	pO->Be_flg |= 0x40;
	*(ULONG *)&pO->M[0][0] = 0x1000;
	*(ULONG *)&pO->M[0][2] = 0;
	*(ULONG *)&pO->M[1][1] = 0x1000;
	*(ULONG *)&pO->M[2][0] = 0;
	*(ULONG *)&pO->M[2][2] = 0x1000;
	pO->Pos_x = 200;
	pO->Pos_y = 0x390;
	pO->Pos_z = 0;
	if (No == 1) {
		pO->Pos_z = 100;
	}
	if (No == 2) {
		pO->Pos_z = -100;
	}
	CompM((MATRIX *)pO->pSuper, (MATRIX *)pO->M, &pO->Workm);
	return 0;
}

/*
 * pl_bow_clr
 * line = 896, file = D:\Bio2\prog\PL_WEP2.C
 */
/* DS 0x800460ac (pl_bow_clr) */
UCHAR pl_bow_clr(ENEMY_WORK *pEm)
{
	PARTS_W *pP_base;
	MATRIX *m0;
	PARTS_W *pP_ptr;
	INT loop_cnt;

	loop_cnt = 6;
	pP_ptr = pEm->pSin_parts_ptr + 0x14;
	if (pEm->Id == 14) {
		pP_ptr = pEm->pSin_parts_ptr + 0x11;
	}
	do {
		*(UCHAR *)&pP_ptr->Free[0] = 0xff;
		pP_ptr->Be_flg = 0;
		m0 = (MATRIX *)pP_ptr->pSuper;
		pP_ptr[1].Be_flg = 0;
		*(ULONG *)&pP_ptr->M[0][0] = 0x1000;
		*(ULONG *)&pP_ptr->M[0][2] = 0;
		*(ULONG *)&pP_ptr->M[1][1] = 0x1000;
		*(ULONG *)&pP_ptr->M[2][0] = 0;
		*(ULONG *)&pP_ptr->M[2][2] = 0x1000;
		CompM(m0, (MATRIX *)pP_ptr->M, &pP_ptr->Workm);
		pP_ptr->Rot_y = pEm->Cdir_y;
		pP_base = pEm->pSin_parts_ptr;
		pP_ptr->pSuper = (ULONG *)&pP_base[0xb].Workm;
		pP_ptr->pOya_parts = &pP_base[0xb].Be_flg;
		pP_ptr += 2;
		loop_cnt = loop_cnt + -1;
	} while (loop_cnt != 0);
	pP_base = pEm->pSin_parts_ptr;
	pP_base[0xb].Timer0 = 0;
	return 0;
}

/*
 * Bow_Lim_dir_ck
 * line = 930, file = D:\Bio2\prog\PL_WEP2.C
 */
/* DS 0x8004618c (Bow_Lim_dir_ck) */
/* STRICT */
ENEMY_WORK *Bow_Lim_dir_ck(VECTOR *pV, SHORT Cdir_y, ULONG Lim, SHORT Dir)
{
	SHORT Tdir;
	INT dx;
	ULONG best_dist;
	INT dz;
	ULONG dist;
	LONG ret;
	ENEMY_WORK *pTgt;
	ENEMY_WORK **ppTgt;
	ENEMY_WORK *pBest;
	INT dif_xz[2];
	tagGLOBAL *pG = &G;

	pBest = (ENEMY_WORK *)0x0;
	if (G.Enemy_num != 0) {
		/* DS copies Lim into the best-distance register only after the Enemy_num test (0x800461dc) */
		best_dist = Lim;
		ppTgt = pG->pEnemy + 2;
		do {
			pTgt = *ppTgt;
			/* DS skips a target through separate branches to the pointer increment */
			if (((pTgt->Be_flg & 1) == 0) || ((pTgt->Type & 0xe000) != 0)) {
				ppTgt++;
				continue;
			}
			dx = pV->vx - pTgt->Pos_x;
			dz = pV->vz - pTgt->Pos_z;
			dif_xz[0] = dx;
			dist = SquareRoot0(dx * dx + dz * dz);
			Tdir = Direction_ck(pV->vx, pV->vz, pTgt->Pos_x, pTgt->Pos_z);
			if (pTgt->Life < 0) {
				ppTgt++;
				continue;
			}
			ret = Goto_pro(Tdir, Cdir_y, Dir, (SHORT *)dif_xz);
			if ((ret == 0) && (dist < best_dist)) {
				best_dist = dist;
				pBest = pTgt;
			}
			ppTgt++;
		} while (ppTgt != pG->ppEnemy_end);
		if (pBest != (ENEMY_WORK *)0x0) {
			return pBest;
		}
	}
	return G.pEm;
}

/* pl_bow walks the bow parts two at a time through pP_bow; DS keeps the Free area, the world matrix and its translation as separate loop pointers (pBow_w, pBow_wm, pBow_pos), which are the same addresses as the fields of *pP_bow. */
#define pBow_w	((SHORT *)pP_bow->Free)
#define pBow_wm	(&pP_bow->Workm)
#define pBow_pos	((VECTOR *)((int)(pP_bow->Workm).t))
#define Rnd_s32()	(((LONG (*)(VOID))Rnd)())

/*
 * pl_bow
 * line = 1023, file = D:\Bio2\prog\PL_WEP2.C
 */
/* DS 0x80046304 (pl_bow) */
/* STRICT: 784/784, EXACT. Rewritten to retail's actual structure (src-retail/prog/pl_wep2.c:1234),
 * direct PARTS_W field access through pP_ptr plus a BF macro for PARTS_BOW_FREE_WORK (matching
 * pl_bow_clr's own idiom), retail's exact local list/types/declaration order/register qualifiers,
 * and retail's exact per-case statement order. Case1's +12/case5's -8/case6's -4 byte imbalance
 * (which cancelled in the whole-function total but left cases 2-5 starting 12 bytes after their
 * retail addresses) was NOT an immediate-cast question: it was (1) five Rnd() calls across case1's
 * water Esp_call sites and case5/6's hit-effect Esp_call using the plain UCHAR Rnd() prototype
 * (each costing one extra `andi v0,v0,0xff` after the jal that retail never has) instead of this
 * file's own pre-existing Rnd_s32() macro, already defined above and #undef'd below this function;
 * and (2) case1's first Esp_call site, and case5/6's `(USHORT)BF->Dir_y - 0x800`, missing the
 * `(SHORT)((USHORT)x +/- 0x800)` truncate-and-resign idiom (lhu/sll16/sra16) retail's other sites
 * already use. The last single-word residue was pP_ptr->Timer2 (PARTS_W, plain CHAR, unsigned under
 * this project's -funsigned-char) read via lbu where retail's water-block check needs lb; a value
 * cast, `(signed char)pP_ptr->Timer2`, still compiled to lbu here, so the read uses the pointer
 * form `*(signed char *)&pP_ptr->Timer2` instead, which does produce lb. */
#define BF	((PARTS_BOW_FREE_WORK *)pP_ptr->Free)
VOID pl_bow(ENEMY_WORK *pEm)
{
	register PARTS_W *pP_ptr;
	register PARTS_W *pP_tgt;
	register PARTS_W *pO;
	register ULONG loop_cnt = 6;
	SVECTOR spd_vec;
	SVECTOR dpos_vec;
	MATRIX mtx_rot;
	UCHAR add_flg = 1;
	SVECTOR dir_vec;
	/* DS carries an SVECTOR here that is never read back; removing it shifts
	 * every later local's stack slot, so it stays even though nothing in
	 * this function uses it (src-retail/prog/pl_wep2.c:1241, the unused Ps). */
	SVECTOR dead_vec;
	SVECTOR ang_tgt;
	SVECTOR ang_cur;
	SHORT goto_out;
	register SHORT water_h;
	register ULONG rng_no;
	register ENEMY_WORK *pTgt;

	/* DS 0x8001103c: 8-byte initialiser template in .rdata (Off_x -500, Off_z 0, R_x 375, Half_R_z 25), block-copied into the local */
	ATTACK_WORK atk_wk = { -500, 0, 375, 25 };

	pP_ptr = pEm->pSin_parts_ptr + 0x14;
	if (pEm->Id == 14) {
		pP_ptr = pEm->pSin_parts_ptr + 0x11;
	}

	do {
		if (BF->R_0 != 0xff) {
		switch (BF->R_0) {
		case 0:
			pP_ptr->Be_flg |= 0x8040;
			BF->R_0 = 1;
			pP_ptr[1].Be_flg |= 0x8000;

			pP_ptr->Be_flg |= 0x400;
			pP_ptr->Size_x = 0x1000;
			pP_ptr->Size_y = 0x2000;
			pP_ptr->Size_z = 0x1000;
			pP_ptr[1].Be_flg |= 0x400;
			pP_ptr[1].Size_x = 0x1000;
			pP_ptr[1].Size_y = 0x2000;
			pP_ptr[1].Size_z = 0x1000;

			pP_ptr->Timer0 = 10;
			pP_ptr->Timer1 = 0;
			pP_ptr->Timer2 = 0;

			spd_vec.vx = 0;
			spd_vec.vz = 20 - (Rnd() & 1) * 40;
			if (pP_ptr->Pos_z == -100) {
				spd_vec.vx = 100;
				spd_vec.vz = 30 - (Rnd() & 1) * 60;
			}
			if (pP_ptr->Pos_z == 100) {
				spd_vec.vx = -100;
				spd_vec.vz = 30 - (Rnd() & 1) * 60;
			}

			spd_vec.vy = 0;
			RotMatrix(&spd_vec, &mtx_rot);
			MulMatrix(&pP_ptr->Workm, &mtx_rot);

			Sca_get_ground((VECTOR *)pP_ptr->Workm.t, 200, 0x2000, 0);

			if (Ground_in_flg) {
				BF->R_0 = 2;
				return;
			}

			add_flg = 0;

		case 1:
			spd_vec.vx = 0;
			spd_vec.vy = 800;
			spd_vec.vz = 0;
			ApplyMatrixSV(&pP_ptr->Workm, &spd_vec, &dpos_vec);
			pP_ptr->Workm.t[0] += dpos_vec.vx;
			pP_ptr->Workm.t[1] += dpos_vec.vy;
			pP_ptr->Workm.t[2] += dpos_vec.vz;

			if (!add_flg) {
				pP_ptr->Workm.t[0] -= dpos_vec.vx;
				pP_ptr->Workm.t[1] -= dpos_vec.vy;
				pP_ptr->Workm.t[2] -= dpos_vec.vz;
			}

			Bow_3D(&dpos_vec, &ang_cur);

			BF->Dir_y = ang_cur.vy;

			if (!pP_ptr->Pos_z) {
				pTgt = Bow_Lim_dir_ck((VECTOR *)pP_ptr->Workm.t, ang_cur.vy, 10000, 800);
			} else {
				pTgt = Bow_Lim_dir_ck((VECTOR *)pP_ptr->Workm.t, ang_cur.vy, 5000, 800);
			}

			rng_no = (USHORT)Bow_goto_parts_no(pTgt, &pP_ptr->Workm, Pl_bow_hit_parts);

			pP_tgt = pTgt->pSin_parts_ptr + rng_no;
			dir_vec.vx = (pP_tgt->Workm.t[0] - pP_ptr->Workm.t[0]) >> 3;
			dir_vec.vy = (pP_tgt->Workm.t[1] - pP_ptr->Workm.t[1]) >> 3;
			dir_vec.vz = (pP_tgt->Workm.t[2] - pP_ptr->Workm.t[2]) >> 3;
			Bow_3D(&dir_vec, &ang_tgt);

			if (pTgt != pEm && pP_ptr->Timer0) {
				Goto_pro(ang_tgt.vy, ang_cur.vy, 0x20, &goto_out);
				ang_cur.vy = goto_out;
				Goto_pro(ang_tgt.vz, ang_cur.vz, 0x58, &goto_out);
				ang_cur.vz = goto_out;
				RotMatrix(&ang_cur, &pP_ptr->Workm);

				pP_ptr->Timer0 -= 1;
			}

			Sca_get_ground((VECTOR *)pP_ptr->Workm.t, 100, 0x2000, 0);

			if (Ground_in_flg) {
				BF->R_0 = 2;
			}

			if (pP_ptr->Workm.t[1] < Ceiling) {
				BF->R_0 = 2;
			}

			if (pP_ptr->Workm.t[0] < -30000 || pP_ptr->Workm.t[0] > 30000) {
				BF->R_0 = 2;
				pP_ptr->Timer1 = 1;
			}
			if (pP_ptr->Workm.t[1] < -30000 || pP_ptr->Workm.t[1] > 30000) {
				BF->R_0 = 2;
				pP_ptr->Timer1 = 1;
			}
			if (pP_ptr->Workm.t[2] < -30000 || pP_ptr->Workm.t[2] > 30000) {
				BF->R_0 = 2;
				pP_ptr->Timer1 = 1;
			}

			BF->pAe = (ENEMY_WORK *)Pos_em_at_ck((VECTOR *)pP_ptr->Workm.t, pP_ptr->Rot_y, &atk_wk, 12);

			if (BF->pAe) {
				rng_no = Bow_goto_parts_no(BF->pAe, &pP_ptr->Workm, Pl_bow_hit_parts);
				rng_no &= 0xffff;
			}

			water_h = Water_ck(pP_ptr->Workm.t[0], pP_ptr->Workm.t[2]);
			if (water_h) {
				if (water_h < pP_ptr->Workm.t[1]) {
					/* DS reloads ang_cur.vy fresh for each of these four Esp_call
					 * sites (its address escaped earlier, through &ang_cur) and
					 * widens it the same way on all four: lhu, +0x800, then
					 * sll/sra 16 to truncate-and-resign, i.e. (SHORT)((USHORT)
					 * ang_cur.vy + 0x800) even on the first call. DS also takes
					 * Rnd() as a signed int here (no andi 0xff after the jal),
					 * so every one of these five Rnd() calls goes through
					 * Rnd_s32() (see its #define above pl_bow): confirmed by
					 * pulling case1's own byte range from both binaries via the
					 * switch's jump table at 0x80011044 and disassembling it
					 * (Ghidra HTTP) word by word -- a plain Rnd() call here
					 * costs one extra andi v0,v0,0xff that retail never emits. */
					Esp_call(0x1a000000 | (Rnd_s32() * 2 + 0x418), (SHORT)((USHORT)ang_cur.vy + 0x800), &pP_ptr->Workm, 0);

					spd_vec.vy = 200;
					Esp_call(0x1a000000 | (Rnd_s32() * 2 + 0x418), (SHORT)((USHORT)ang_cur.vy + 0x800), &pP_ptr->Workm, &spd_vec);

					spd_vec.vy = 400;
					Esp_call(0x1a000000 | (Rnd_s32() * 2 + 0x418), (SHORT)((USHORT)ang_cur.vy + 0x800), &pP_ptr->Workm, &spd_vec);

					spd_vec.vy = 600;
					Esp_call(0x1a000000 | (Rnd_s32() * 2 + 0x418), (SHORT)((USHORT)ang_cur.vy + 0x800), &pP_ptr->Workm, &spd_vec);
				}

				/* DS reads this one through a signed char lvalue (lb, not lbu
				 * -- PARTS_W.Timer2 is plain CHAR/unsigned by project default;
				 * a plain (signed char) value-cast still compiled to lbu here,
				 * so the pointer-reinterpretation lvalue form is required. */
				if (!*(signed char *)&pP_ptr->Timer2 && water_h < pP_ptr->Workm.t[1]) {
					pP_ptr->Timer2 = 1;
					spd_vec.vx = pP_ptr->Workm.t[0];
					spd_vec.vy = water_h;
					spd_vec.vz = pP_ptr->Workm.t[2];
					Esp_call(0x1a050000 | (Rnd_s32() * 2 + 0x418), 0, &GsIDMATRIX, &spd_vec);
				}
			}

			if (BF->pAe) {
				BF->R_0 = 5;
				BF->Hit_no = rng_no;

				BF->pAe->pBow_hit_parts = pP_ptr;
				if (BF->pAe->Id == 33) {
					BF->pAe->Spd_x = dpos_vec.vx;
					BF->pAe->Spd_y = dpos_vec.vy;
					BF->pAe->Spd_z = dpos_vec.vz;
				}
			}

			break;

		case 2:
			pP_ptr->Be_flg &= ~0x400;
			pP_ptr[1].Be_flg &= ~0x400;

			if (!pP_ptr->Timer1) {
				Snd_se_stad(0x10a0001, (VECTOR *)pP_ptr->Workm.t);
			}

			pP_ptr->Timer0 = 20;
			BF->R_0 = 3;

			pP_ptr[1].Be_flg = 0;

			pP_ptr->Timer3 = pP_ptr->Workm.t[1];
			/* Timer1 is a signed counter in DS (li -1, lb); the field is declared plain char, so it is accessed through signed char lvalues. */
			pP_ptr->Timer1 = -1;

			spd_vec.vx = 0;
			spd_vec.vy = 400;
			spd_vec.vz = 0;
			ApplyMatrixSV(&pP_ptr->Workm, &spd_vec, &dpos_vec);
			spd_vec.vx = pP_ptr->Workm.t[0] += dpos_vec.vx;
			spd_vec.vy = pP_ptr->Workm.t[1] += dpos_vec.vy;
			spd_vec.vz = pP_ptr->Workm.t[2] += dpos_vec.vz;

		case 3:
			spd_vec.vx = 0;
			spd_vec.vy = pP_ptr->Timer0 * (pP_ptr->Timer1 << 3);
			spd_vec.vz = pP_ptr->Timer0 * (pP_ptr->Timer1 << 3);
			RotMatrix(&spd_vec, &mtx_rot);
			MulMatrix0(&pP_ptr->Workm, &mtx_rot, &pP_ptr->Workm);
			pP_ptr->Timer1 *= -1;

			if ((USHORT)pP_ptr->Timer0-- == 0) {
				BF->R_0 = 4;
			}

			if (*(int *)&G.SaveData.Stage_no == 0x90004) {
				if (!Hani_ck((VECTOR *)pP_ptr->Workm.t, Bow_Room509)) {
					pP_ptr->Workm.t[1] -= 180;
				}
			}

			break;

		case 4:
			pP_ptr->Be_flg = 0;
			pP_ptr[1].Be_flg = 0;
			BF->R_0 = 0xff;

			pO = pEm->pSin_parts_ptr + 0xb;
			pP_ptr->pSuper = (ULONG *)&pO->Workm;
			pP_ptr->pOya_parts = (ULONG *)pO;
			pP_ptr->Be_flg |= 0x40;
			pP_ptr->Pos_x = 200;
			pP_ptr->Pos_y = 0x390;
			pP_ptr->Pos_z = 0;

			break;

		case 5:
			pP_ptr->Be_flg &= ~0x400;
			pP_ptr->Timer0 = 75;
			pP_ptr[1].Be_flg &= ~0x400;
			if (BF->pAe->Id == 0x36 || BF->pAe->Id == 35) {
				pP_ptr->Timer0 = 10;
			}
			if (BF->pAe->Id == 38) {
				pP_ptr->Timer0 = 0;
			}
			BF->R_0 = 6;

			pP_ptr->Timer3 = pP_ptr->Workm.t[1];
			pP_ptr->Timer1 = -1;

			pP_tgt = BF->pAe->pSin_parts_ptr + BF->Hit_no;
			dir_vec.vx = pP_tgt->Workm.t[0] - pP_ptr->Workm.t[0];
			dir_vec.vy = pP_tgt->Workm.t[1] - pP_ptr->Workm.t[1];
			dir_vec.vz = pP_tgt->Workm.t[2] - pP_ptr->Workm.t[2];
			Bow_3D(&dir_vec, &ang_tgt);
			RotMatrix(&ang_tgt, &pP_ptr->Workm);

			rng_no = SquareRoot0(dir_vec.vx * dir_vec.vx + dir_vec.vz * dir_vec.vz);
			rng_no = SquareRoot0(rng_no * rng_no + dir_vec.vy * dir_vec.vy);

			spd_vec.vx = 0;
			spd_vec.vy = (rng_no >> 2) * 3;
			spd_vec.vz = 0;
			ApplyMatrixSV(&pP_ptr->Workm, &spd_vec, &dpos_vec);
			pP_ptr->Workm.t[0] += dpos_vec.vx;
			pP_ptr->Workm.t[1] += dpos_vec.vy;
			pP_ptr->Workm.t[2] += dpos_vec.vz;

			Snd_se_stad(0x10f0001, (VECTOR *)pP_ptr->Workm.t);

			pO = BF->pAe->pSin_parts_ptr + BF->Hit_no;
			MulLMatrix(&pO->Workm, &pP_ptr->Workm, (MATRIX *)pP_ptr->M);
			pP_ptr->pSuper = (ULONG *)&pO->Workm;
			pP_ptr->pOya_parts = (ULONG *)pO;
			pP_ptr->Be_flg &= ~0x40;
			if (!(BF->pAe->Be_flg & 0x10000)) {
				pO = BF->pAe->pSin_parts_ptr + BF->Hit_no;
				spd_vec.vx = pP_ptr->Pos_x;
				spd_vec.vy = pP_ptr->Pos_y;
				spd_vec.vz = pP_ptr->Pos_z;
				/* DS also widens this one through the lhu/+-0x800/sll16/sra16
				 * truncate-and-resign idiom (confirmed by disassembly, same
				 * as the case1 water calls above): (SHORT)((USHORT)BF->Dir_y
				 * - 0x800), not a bare (USHORT) subtraction. */
				Esp_call(((BF->pAe->Be_flg >> 19) & 0x18) << 16 | 0x1bb8, (SHORT)((USHORT)BF->Dir_y - 0x800), &pO->Workm, &spd_vec);
			}

		case 6:
			if ((USHORT)pP_ptr->Timer0-- == 0) {
				BF->R_0 = 4;
			}

			if (!(pP_ptr->Timer0 & 3) && !(BF->pAe->Be_flg & 0x10000)) {
				pO = BF->pAe->pSin_parts_ptr + BF->Hit_no;
				spd_vec.vx = pP_ptr->Pos_x;
				spd_vec.vy = pP_ptr->Pos_y;
				spd_vec.vz = pP_ptr->Pos_z;
				/* Same truncate-and-resign cast as case5 above, plus the same
				 * Rnd_s32() reasoning as the case1 water calls: DS takes this
				 * Rnd() as a signed int (no andi 0xff after the jal). */
				Esp_call(((BF->pAe->Be_flg >> 19) & 0x18) << 16 | (Rnd_s32() + 0x200) * 2, (SHORT)((USHORT)BF->Dir_y - 0x800), &pO->Workm, &spd_vec);
			}
		}
		}
		pP_ptr++;
		pP_ptr++;
		/* [INFERRED] empty block (retail-lane ruling): keeps the pointer step
		 * ahead of the counter reload at the bottom of the loop
		 * (src-retail/prog/pl_wep2.c:1675-1676). */
		do {
		} while (0);
	} while (--loop_cnt);
}

#undef pBow_w
#undef pBow_wm
#undef pBow_pos
#undef Rnd_s32

/*
 * Goto_pro
 * line = 1523, file = D:\Bio2\prog\PL_WEP2.C
 */
/* DS 0x80046f44 (Goto_pro) */
/* STRICT */
LONG Goto_pro(LONG Tdir, LONG Pdir, LONG Add_dir, SHORT *pDir)
{
	LONG ang_diff;
	SHORT new_dir;

	/* DS copies Tdir into its own register (v1) before the difference is
	   formed in the Tdir argument register; new_dir is that SHORT copy and
	   later carries the stepped direction that is stored through pDir. */
	new_dir = Tdir;
	ang_diff = (Add_dir + (Tdir - Pdir)) & 0xfff;
	if (ang_diff < ((SHORT)Add_dir << 1)) {
		/* close enough: snap straight to the target direction */
		*pDir = new_dir;
		return 0;
	}
	/* step one Add_dir: Pdir - Add_dir by default, Pdir + Add_dir (written as
	   Pdir - Add_dir + Add_dir * 2, as DS computes it) when the offset
	   difference is 0x800 or less */
	Pdir = Pdir - Add_dir;
	new_dir = Pdir;
	if ((ULONG)ang_diff < 0x801) {
		new_dir = Pdir + Add_dir * 2;
	}
	*pDir = new_dir;
	return 1;
}

/*
 * Bow_3D
 * line = 1550, file = D:\Bio2\prog\PL_WEP2.C
 */
/* DS 0x80046f98 (Bow_3D) */
/* STRICT */
VOID Bow_3D(SVECTOR *pTs, SVECTOR *pRot)
{
	SHORT rot_y;
	SHORT rot_x;
	LONG Vx;

	rot_y = Rot_3D((INT)pTs->vx, (INT)pTs->vz);
	Vx = SquareRoot0((INT)pTs->vx * (INT)pTs->vx + (INT)pTs->vz * (INT)pTs->vz);
	rot_x = Rot_3D(Vx, -(INT)pTs->vy);
	pRot->vx = 0;
	pRot->vy = rot_y;
	pRot->vz = (rot_x - 0x400U) & 0xfff;
	return;
}

/*
 * Rot_3D
 * line = 1570, file = D:\Bio2\prog\PL_WEP2.C
 */
/* DS 0x80047030 (Rot_3D) */
/* STRICT */
SHORT Rot_3D(LONG Vx, LONG Vz)
{
	LONG Kakudo;

	Kakudo = 0x400;
	if (0 < Vz) {
		Kakudo = 0xc00;
	}
	if (Vx != 0) {
		Kakudo = catan((Vz << 0xc) / Vx);
		/* DS selects 0x1000 or 0x800 as the base and masks the difference to
		 * 12 bits; 0x1000 & 0xfff is 0, so a non-negative Vx gives -atan. */
		return (((Vx < 0) ? 0x800 : 0x1000) - Kakudo) & 0xfff;
	}
	return Kakudo;
}

/*
 * Pos_em_at_ck
 * line = 1598, file = D:\Bio2\prog\PL_WEP2.C
 */
/* DS 0x800470c0 (Pos_em_at_ck) */
ULONG Pos_em_at_ck(VECTOR *pP, SHORT Cdir_y, ATTACK_WORK *pAtw, ULONG W_no)
{
	tagGLOBAL *pG = &G;
	ENEMY_WORK **ppTgt;
	ULONG dmg_lv;
	ENEMY_WORK *pHit = 0, *pTgt;
	ULONG Ck;
	LONG ang_dif;
	ATTACK_WEAPON_EM *pAwe;

	if (G.Enemy_num) {
		dmg_lv = W_no >> 0x1c;
		ppTgt = &pG->pEnemy[2];
		do {
			pTgt = *ppTgt;
			/* DS 0x8004712c..0x800471a4: the five target tests are separate branches to the skip block at 0x8004740c */
			if (!(pTgt->Be_flg & 1)) {
				ppTgt++;
				continue;
			}
			if (pTgt->Damage_cnt) {
				ppTgt++;
				continue;
			}
			if (pTgt->Life < 0) {
				ppTgt++;
				continue;
			}
			if (pTgt->Type & 0xc000) {
				ppTgt++;
				continue;
			}
			pTgt->Damage_flg &= 0xff00;
			Ck = pTgt->Pos_y + pTgt->Atd[0].Ofs_y + (100 + pTgt->Atd[0].At_h) - pP->vy;
			if (Ck < (pTgt->Atd[0].At_h + 100) * 2) {
				pAtw->Half_R_z += pTgt->Eff_at_r >> 2;
				pAtw->R_x += pTgt->Eff_at_r >> 2;
				if (Attack_r_ck1(pP, Cdir_y, (VECTOR *)pTgt->Atd, pAtw)) {
					pTgt->Damage_flg |= 1;
					pHit = pTgt;
					if (W_no & 0x10000) {
						pAwe = pEnemy_damage_tbl[pHit->Id - 0x10];
						pAwe += (W_no & 0xffff) - 1;
						pHit->Life -= (pAwe->Damage >> (dmg_lv * 10)) & 0x3ff;
						if (*(long *)&pHit->Routine_0 != 0xc02)
							pHit->Tmp_routine = *(long *)&pHit->Routine_0;
						*(long *)&pHit->Routine_0 = 2;		/* Routine_0 2, Routine_1 0, Routine_2 0, Routine_3 0 (DS: one sw at +0x4) */
						if (pHit->Life < 0)
							*(long *)&pHit->Routine_0 = 3;		/* Routine_0 3, Routine_1 0, Routine_2 0, Routine_3 0 (DS: one sw at +0x4) */
						pHit->Damage_no = 1;
						if (W_no & 0x20000) {
							ang_dif = pHit->Atd[0].Ofs_y >> 1;
							if (pHit->Pos_y + ang_dif < pP->vy)
								pHit->Damage_no = 0;
							if (pHit->Be_flg & 0x10000000)
								if (pP->vy < pHit->Pos_y + ang_dif * 2 + ang_dif)
									pHit->Damage_no = 2;
						}
						pHit->Damage_no += dmg_lv * 3;
						pHit->Routine_1 = W_no;
						pHit->Damage_cnt &= 0x80;
						pHit->Damage_cnt |= (pAwe->SubDamage >> 9) & 0x7f;
						ang_dif = Direction_ck(pP->vx, pP->vz, pHit->Pos_x, pHit->Pos_z);
						ang_dif -= pHit->Cdir_y;
						if (((ang_dif + 0x400) & 0xfff) < 0x800)
							pHit->Damage_flg |= 0x20;
						if (((ang_dif + 0x600) & 0xfff) < 0x400)
							pHit->Damage_flg |= 0x40;
						if (((ang_dif - 0x200) & 0xfff) < 0x400)
							pHit->Damage_flg |= 0x80;
						ppTgt++;
						continue;
					}
					break;
				} else {
					pAtw->Half_R_z -= pTgt->Eff_at_r >> 2;
					pAtw->R_x -= pTgt->Eff_at_r >> 2;
				}
			}
			ppTgt++;
		} while (ppTgt != pG->ppEnemy_end);

		if (W_no & 0x10000)
			return (ULONG)pHit;

		if (pHit) {
			pAwe = pEnemy_damage_tbl[pHit->Id - 0x10];
			pAwe += (W_no & 0xffff) - 1;
			pHit->Life -= (pAwe->Damage >> (dmg_lv * 10)) & 0x3ff;
			if (*(long *)&pHit->Routine_0 != 0xc02 && *(long *)&pHit->Routine_0 != 0xc03)
				pHit->Tmp_routine = *(long *)&pHit->Routine_0;
			*(long *)&pHit->Routine_0 = 2;		/* Routine_0 2, Routine_1 0, Routine_2 0, Routine_3 0 (DS: one sw at +0x4) */
			if (pHit->Life < 0)
				*(long *)&pHit->Routine_0 = 3;		/* Routine_0 3, Routine_1 0, Routine_2 0, Routine_3 0 (DS: one sw at +0x4) */
			pHit->Damage_no = 1;
			if (W_no & 0x20000) {
				ang_dif = pHit->Atd[0].Ofs_y >> 1;
				if (pHit->Pos_y + ang_dif < pP->vy)
					pHit->Damage_no = 0;
				if (pHit->Be_flg & 0x10000000)
					if (pP->vy < pHit->Pos_y + ang_dif * 2 + ang_dif)
						pHit->Damage_no = 2;
			}
			if ((W_no & 0x40000) && pHit->nFloor == G.pEm->nFloor)
				pHit->Damage_no = 0;
			pHit->Damage_no += dmg_lv * 3;
			pHit->Routine_1 = W_no;
			pHit->Damage_cnt &= 0x80;
			pHit->Damage_cnt |= (pAwe->SubDamage >> 9) & 0x7f;
			ang_dif = Direction_ck(pP->vx, pP->vz, pHit->Pos_x, pHit->Pos_z);
			ang_dif -= pHit->Cdir_y;
			if (((ang_dif + 0x400) & 0xfff) < 0x800)
				pHit->Damage_flg |= 0x20;
			if (((ang_dif + 0x600) & 0xfff) < 0x400)
				pHit->Damage_flg |= 0x40;
			if (((ang_dif - 0x200) & 0xfff) < 0x400)
				pHit->Damage_flg |= 0x80;
			return (ULONG)pHit;
		}
	}
	return 0;
}

/*
 * Pos_pl_at_ck
 * line = 1829, file = D:\Bio2\prog\PL_WEP2.C
 */
/* DS 0x80047664 (Pos_pl_at_ck) */
/* STRICT */
ULONG Pos_pl_at_ck(VECTOR *pP, ULONG Len, LONG Down_life)
{
	INT dx;
	SHORT ofs_y;
	INT dz;
	ULONG life_ret;
	ENEMY_WORK **ppTgt;
	ULONG at_h;
	LONG idx_zero;
	ULONG at_h_raw;
	ENEMY_WORK *pHit;
	ENEMY_WORK *pTgt;
	INT loop_cnt;
	INT idx;

	pHit = (ENEMY_WORK *)0x0;
	idx = 0;
	loop_cnt = 1;
	if ((G.Status_flg & STAT_SUB_PLAYER) != 0) {
		loop_cnt = 2;
	}
	ppTgt = G.pEnemy;
	do {
		pTgt = *ppTgt;
		/* Each of the four target tests is its own branch to the pointer and index increment, as in DS */
		if ((pTgt->Be_flg & 1) == 0) {
			ppTgt++;
			idx++;
			continue;
		}
		if (pTgt->Damage_cnt != 0) {
			ppTgt++;
			idx++;
			continue;
		}
		if (pTgt->Life < 0) {
			ppTgt++;
			idx++;
			continue;
		}
		if ((pTgt->Type & 0xc000) != 0) {
			ppTgt++;
			idx++;
			continue;
		}
		pTgt->Damage_flg = pTgt->Damage_flg & 0xff00;
		at_h_raw = (ULONG)pTgt->Atd[0].At_h;
		at_h = at_h_raw;
		ofs_y = pTgt->Atd[0].Ofs_y;
		if (((pTgt->Pos_y + (INT)ofs_y + at_h) - pP->vy < at_h << 1) &&
		    (dx = pP->vx - pTgt->Pos_x, dz = pP->vz - pTgt->Pos_z,
		     at_h = SquareRoot0(dx * dx + dz * dz), at_h < Len)) {
			pHit = pTgt;
			*(UINT *)&pHit->Routine_0 = 0x2;		/* Routine_0 2, Routine_1 0, Routine_2 0, Routine_3 0 (DS: one sw at +0x4) */
			idx_zero = 0 == idx;
			if (!idx_zero) {
				pHit->Life = pHit->Life - (SHORT)Down_life;
				G.SaveData.Dummy[0] = G.SaveData.Dummy[0] - (SHORT)Down_life;
				if (pHit->Life < 0) {
					*(UINT *)&pHit->Routine_0 = 0x3;		/* Routine_0 3, Routine_1 0, Routine_2 0, Routine_3 0 (DS: one sw at +0x4) */
				}
			} else {
				life_ret = Pl_life_down(Down_life, 0);
				if (life_ret == 2) {
					*(UINT *)&pHit->Routine_0 = 0x3;		/* Routine_0 3, Routine_1 0, Routine_2 0, Routine_3 0 (DS: one sw at +0x4) */
				}
			}
		}
		idx++;
		ppTgt++;
	} while (--loop_cnt != 0);
	return (ULONG)pHit;
}

/*
 * Bow_goto_parts_no
 * line = 1913, file = D:\Bio2\prog\PL_WEP2.C
 */
/* DS 0x80047858 (Bow_goto_parts_no) */
ULONG Bow_goto_parts_no(ENEMY_WORK *pTa, MATRIX *pM, BOW_HIT_PARTS *pBow_t)
{
	register ULONG dy, loop_cnt, hit_idx;
	register BOW_HIT_PARTS *pBow_hit;
	register PARTS_W *pP_tgt;
	register ULONG Hit_no;
	register ULONG best_dist = 0x7fffffff;
	LONG dx;
	LONG dz;
	LONG dist;

	if (pTa->Id < 0x10) {
		return 0;
	}

	pBow_hit = pBow_t + (pTa->Id - 0x10);

	loop_cnt = 4;
	hit_idx = 0;
	do {
		pP_tgt = &pTa->pSin_parts_ptr[pBow_hit->Hit0_parts];

		dx = pP_tgt->Workm.t[0] - pM->t[0];
		dz = pP_tgt->Workm.t[2] - pM->t[2];
		dist = dx * dx + dz * dz;

		dy = abs(pP_tgt->Workm.t[1] - pM->t[1]);
		dy += SquareRoot0(dist);

		if (dy < best_dist) {
			best_dist = dy;
			Hit_no = pBow_hit->Hit0_parts | (hit_idx << 16);
		}

		pBow_hit = (BOW_HIT_PARTS *)&pBow_hit->Hit1_parts;

		hit_idx++;
	} while (--loop_cnt);

	return Hit_no;
}

/*
 * pl_mv05_w2
 * line = 1974, file = D:\Bio2\prog\PL_WEP2.C
 */
/* DS 0x8004799c (pl_mv05_w2) */
/* STRICT */
VOID pl_mv05_w2(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq, ULONG Key)
{
	pl_mv05_w2_tbl[pEm->Routine_2](pEm, Kan, Seq, Key);
	return;
}

/*
 * pl_mv05_w2_t1
 * line = 1983, file = D:\Bio2\prog\PL_WEP2.C
 */
/* DS 0x800479d8 (pl_mv05_w2_t1) */
/* STRICT: mv_idx declared register and immediately before the mv_tbl[] array, matching retail's own
 * declaration order — codegen only. */
VOID pl_mv05_w2_t1(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq, ULONG Key)
{
	register USHORT mv_idx;
	/* DS 0x80011060: 10-byte initialiser template in .rdata, block-copied into the local (lwl/lwr, lh, swl/swr, sh) */
	USHORT mv_tbl[5] = { 0, 18, 12, 0, 15 };
	USHORT wep_type;
	ULONG tama_ck;
	ULONG reload_ck;

	mv_idx = pEm->Status_flg >> 0xd;
	if (pEm->Routine_3 == 0) {
		pEm->Routine_3 = 1;
		*(INT *)&pEm->Move_no = (SHORT)mv_tbl[mv_idx] + 0x70000;
		G.Room_player_flg |= 0x18;
	}
	if ((Key & 0x100) == 0) {
		*(USHORT *)&pEm->Routine_2 = 0x3;		/* Routine_2 3, Routine_3 0 (DS: one sh at +0x6) */
		return;
	}
	wep_type = pEm->Type & 0xfff;
	if ((wep_type != 0xe) && (wep_type != 0x12)) {
		if (((Key & 0x10) != 0) && ((pEm->Status_flg & 0x8000) == 0)) {
			pEm->Routine_3 = 0;
			pEm->Status_flg = (pEm->Status_flg & 0x1fff) | 0x8000;
			return;
		}
		if (((Key & 0x20) != 0) && ((pEm->Status_flg & 0x2000) == 0)) {
			pEm->Routine_3 = 0;
			pEm->Status_flg = (pEm->Status_flg & 0x1fff) | 0x2000;
			return;
		}
		if (((Key & 0x30) == 0) && ((pEm->Status_flg & 0x4000) == 0)) {
			pEm->Routine_3 = 0;
			pEm->Status_flg = (pEm->Status_flg & 0x1fff) | 0x4000;
			return;
		}
	}
	if ((((G.SaveData.Weapon_mugen & 1) == 0) && ((G.System_flg & 0x840) != 0x840)) && ((G.Padd1_trg & 4) != 0)) {
		*(USHORT *)&pEm->Routine_2 = 0x5;		/* Routine_2 5, Routine_3 0 (DS: one sh at +0x6) */
	}
	if ((Key & 0x40) != 0) {
		tama_ck = Tama_ck_i(pEm->Type & 0xfff);
		if (tama_ck != 0) {
			*(USHORT *)&pEm->Routine_2 = 0x2;		/* Routine_2 2, Routine_3 0 (DS: one sh at +0x6) */
			return;
		}
		if ((G.Key_trg & 0x40) != 0) {
			reload_ck = Tama_reload_ck();
			if (reload_ck != 0) {
				*(USHORT *)&pEm->Routine_2 = 0x4;		/* Routine_2 4, Routine_3 0 (DS: one sh at +0x6) */
			} else {
				Snd_se_stad(0x1010001, (VECTOR *)&pEm->Pos_x);
			}
		}
	}
	if ((Key & 8) != 0) {
		pEm->Cdir_y = pEm->Cdir_y + -0x40;
	}
	if ((Key & 2) != 0) {
		pEm->Cdir_y += 0x40;
	}
	Joint_move(pEm, Kan, Seq, 0x200);
	return;
}

/*
 * pl_mv05_w2_t2
 * line = 2122, file = D:\Bio2\prog\PL_WEP2.C
 */
/* DS 0x80047c6c (pl_mv05_w2_t2) */
/* STRICT */
VOID pl_mv05_w2_t2(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq, ULONG Key)
{
	USHORT mv_no_tp;
	ULONG reload_ck;
	ULONG ck_ret;
	ULONG wep_type;
	ULONG wep_no;
	UCHAR jtg_idx;
	/* DS 0x8001106c: 10-byte initialiser template in .rdata, block-copied into the local */
	USHORT mv_tbl[5] = { 0, 16, 10, 0, 13 };
	/* DS 0x80011078: second 10-byte template, block-copied into the second local */
	SHORT mv_tbl2[5] = { 0, 17, 11, 0, 14 };

	Hand_ck(pEm, *(LONG *)&pEm->pSin_parts_ptr[0xe].Workm.t[1], pEm->Type & 0xfff);
	jtg_idx = pEm->Be_flg >> 0x1d;
	switch(pEm->Routine_3) {
	case 0:
		*(INT *)&pEm->Move_no = (SHORT)mv_tbl[(ULONG)(pEm->Status_flg >> 0xd)] + 0x70000;
		pl_mv05_t2_init[(pEm->Type & 0xfff) - 1](pEm);
		Pad_vib_fade_set(10, 0, Pl_vib_tbl[(pEm->Type & 0xfff) - 2][2], 0);
	case 1:
		mv_no_tp = mv_tbl[(ULONG)(pEm->Status_flg >> 0xd)];
		pEm->Hokan_flg = 7;
		pEm->Move_no = (UCHAR)mv_no_tp;
		/* &Pl_weapon_tbl[(Type & 0xfff) - 1][Gun_jtg_bit[..]]. DS builds the address as row + (column + base): the row offset
		 * (Type * 3 << 3) first, then the column offset (Gun_jtg_bit[..] << 3) added to the table base less one row
		 * (0x800a68e8; the compiler folds the - 1 of the row index into the base), and the row is added last (here in the
		 * delay slot of the jal). The other callers in this file use the same form. */
		init_Weapon_at(pEm, &Pl_weapon_tbl[(pEm->Type & 0xfff) - 1][Gun_jtg_bit[jtg_idx]]);
		pEm->Routine_3 = 2;
		pEm->Timer3 = 9;
	case 2:
		wep_type = pEm->Type & 0xfff;
		if (wep_type == 0xf) {
			if ((ULONG)pEm->Move_cnt % 3 == 0) {
				ck_ret = Tama_decrease_i(0xf, 0);
				if (ck_ret == 0) {
					pEm->Routine_3 = 3;
					return;
				}
			}
		} else {
			ck_ret = Tama_decrease_i(wep_type, 0);
			if (ck_ret == 0) {
				pEm->Routine_3 = 3;
				return;
			}
		}
		G.Room_player_flg |= 1;
		wep_no = pEm->Type & 0xfff;
		Weapon_at_ck(pEm, (wep_no - 1) * 0x10000 | jtg_idx, &Pl_weapon_tbl[wep_no - 1][Gun_jtg_bit[jtg_idx]]);
		Joint_move(pEm, Kan, Seq, 0x200);
		/* per-frame routine of the weapon: pl_mv05_t2_spr[Type - 1], DS table base 0x800a6fdc + Type * 4 */
		pl_mv05_t2_spr[(pEm->Type & 0xfff) - 1](pEm);
		if ((Key & 0x100) == 0) {
			*(USHORT *)&pEm->Routine_2 = 0x3;		/* Routine_2 3, Routine_3 0 (DS: one sh at +0x6) */
			return;
		}
		if (((Key & 0x10) != 0) && ((pEm->Status_flg & 0x8000) == 0)) {
			pEm->Routine_3 = 1;
			pEm->Status_flg = (pEm->Status_flg & 0x1fff) | 0x8000;
			if ((pEm->Type & 0xfff) == 0x10) {
				Snd_se_stad(0x10d0001, (VECTOR *)&pEm->Pos_x);
				Pad_vib_set0(4, 0);
				Pad_vib_set1(5, 0xfa, 0);
			}
		}
		else if (((Key & 0x20) != 0) && ((pEm->Status_flg & 0x2000) == 0)) {
			pEm->Routine_3 = 1;
			pEm->Status_flg = (pEm->Status_flg & 0x1fff) | 0x2000;
			if ((pEm->Type & 0xfff) == 0x10) {
				Snd_se_stad(0x10d0001, (VECTOR *)&pEm->Pos_x);
				Pad_vib_set0(4, 0);
				Pad_vib_set1(5, 0xfa, 0);
			}
		}
		else {
			if (((Key & 0x30) == 0) && ((pEm->Status_flg & 0x4000) == 0)) {
				pEm->Routine_3 = 1;
				pEm->Status_flg = (pEm->Status_flg & 0x1fff) | 0x4000;
				if ((pEm->Type & 0xfff) == 0x10) {
					Snd_se_stad(0x10d0001, (VECTOR *)&pEm->Pos_x);
				}
				return;
			}
			if ((Key & 0x40) == 0) {
				pEm->Routine_3 = 3;
				return;
			}
			if (((pEm->Water != 0) && (pEm->Water < pEm->Ground)) && ((pEm->Move_cnt & 3) == 0)) {
				Pl_water(pEm);
			}
			break;
		}
		return;
	case 3:
		*(INT *)&pEm->Move_no = mv_tbl2[(ULONG)(pEm->Status_flg >> 0xd)] + 0x70000;
		pEm->Routine_3 = 4;
	case 4:
		ck_ret = Joint_move(pEm, Kan, Seq, 0x200);
		pEm->Routine_3 = pEm->Routine_3 + (CHAR)ck_ret;
		if ((Key & 0x40) != 0) {
			ck_ret = Tama_ck_i(pEm->Type & 0xfff);
			if (ck_ret != 0) {
				*(USHORT *)&pEm->Routine_2 = 0x102;		/* Routine_2 2, Routine_3 1 (DS: one sh at +0x6) */
				return;
			}
			if ((G.Key_trg & 0x40) != 0) {
				reload_ck = Tama_reload_ck();
				if (reload_ck == 0) {
					Snd_se_stad(0x1010001, (VECTOR *)&pEm->Pos_x);
				} else {
					*(USHORT *)&pEm->Routine_2 = 0x4;		/* Routine_2 4, Routine_3 0 (DS: one sh at +0x6) */
				}
			}
		}
		break;
	case 5:
		*(USHORT *)&pEm->Routine_2 = 0x1;		/* Routine_2 1, Routine_3 0 (DS: one sh at +0x6) */
		break;
	}
	if ((Key & 8) != 0) {
		pEm->Cdir_y = pEm->Cdir_y + -0x20;
	}
	if ((Key & 2) == 0) {
		return;
	}
	pEm->Cdir_y += 0x20;
	return;
}


/*
 * pl_mv05_w2_t4
 * line = 2310, file = D:\Bio2\prog\PL_WEP2.C
 */
/* DS 0x800481cc (pl_mv05_w2_t4) */
/* STRICT */
VOID pl_mv05_w2_t4(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq, ULONG Key)
{
	ULONG ck_ret;

	if (pEm->Routine_3 == 0) {
		pEm->Routine_3 = 1;
		*(UINT *)&pEm->Move_no = 0x70013;		/* Move_no 19, Move_cnt 0, Hokan_flg 7, Mplay_flg 0 (DS: one sw at +0x14c) */
	}
	ck_ret = Joint_move(pEm, Kan, Seq, 0x200);
	if (ck_ret != 0) {
		*(USHORT *)&pEm->Routine_2 = 0x0001;		/* Routine_2 1, Routine_3 0 (DS: one sh at +0x6) */
	}
	if ((*pEm->pNow_seq & 0x100000) != 0) {
		Snd_se_stad((*pEm->pNow_seq & 0xf0000) | 0x1000001, (VECTOR *)&pEm->Pos_x);
	}
	if (((*pEm->pNow_seq & 0x200000) != 0) && ((pEm->Status_flg & 1) != 0)) {
		Mag_set(pEm);
		pEm->Status_flg &= 0xfffe;
	}
	if ((*pEm->pNow_seq & 0x400000) != 0) {
		Tama_reload();
		pEm->Status_flg |= 1;
	}
	return;
}

/*
 * pl_mv05_w3
 * line = 2359, file = D:\Bio2\prog\PL_WEP2.C
 */
/* DS 0x800482d8 (pl_mv05_w3) */
/* STRICT */
VOID pl_mv05_w3(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq, ULONG Key)
{
	pl_mv05_w3_tbl[pEm->Routine_2](pEm, Kan, Seq, Key);
	return;
}

/*
 * pl_mv05_w3_t2
 * line = 2367, file = D:\Bio2\prog\PL_WEP2.C
 */
/* DS 0x80048314 (pl_mv05_w3_t2) */
VOID pl_mv05_w3_t2(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq, ULONG Key)
{
	UCHAR sub_st;
	ULONG ck_ret;
	INT hit_res;
	INT hit_res2;
	ATTACK_WEAPON_TBL *At_tbl_top;
	SVECTOR esp_vec;
	/* DS 0x8001109c: 3-byte initialiser template in .rdata, byte-copied (lb/sb) into the local; indexed by sub_st */
	UCHAR jtg_tbl[3] = { 4, 1, 2 };
	UCHAR jtg_sel;

	switch (pEm->Routine_3) {
	case 0:
		pEm->Routine_3 = 1;
		*(UINT *)&pEm->Move_no = 0x7000A;		/* Move_no 10, Move_cnt 0, Hokan_flg 7, Mplay_flg 0 (DS: one sw at +0x14c) */
		G.Room_player_flg |= 1;
		pl_mv05_t2_init[(pEm->Type & 0xfff) - 1](pEm);
		sub_st = 2;		/* local the callee cannot reach: stored after the call, which puts this store in the call's delay slot as DS does */
		do {
			jtg_sel = jtg_tbl[sub_st];
			At_tbl_top = &Pl_weapon_tbl[(pEm->Type & 0xfff) - 1][Gun_jtg_bit[jtg_sel]];
			init_Weapon_at(pEm, At_tbl_top);
			ck_ret = Weapon_at_ck(pEm, ((pEm->Type & 0xfff) - 1) * 0x10000 | (ULONG)jtg_sel | 0x8000, At_tbl_top);
			*(ULONG *)&pEm->Sce_free2 = ck_ret;
			if (ck_ret != 0) break;
		} while (--sub_st != 0);
		Tama_decrease_i(pEm->Type & 0xfff, 0);
		Pad_vib_set0(3, 0);
		Pad_vib_set1(5, 0x96, 0);
	case 1:
		ck_ret = Joint_move(pEm, Kan, Seq, 0x200);
		if (ck_ret != 0) {
			*(USHORT *)&pEm->Routine_2 = 0x0001;		/* Routine_2 1, Routine_3 0 (DS: one sh at +0x6) */
		}
		if ((pEm->Move_cnt == 4) && (hit_res = *(INT *)&pEm->Sce_free2, hit_res != 0)) {
			pEm->Routine_3 = 2;
			*(UINT *)&pEm->Move_no = 0xB;		/* Move_no 11, Move_cnt 0, Hokan_flg 0, Mplay_flg 0 (DS: one sw at +0x14c) */
			Tama_decrease_i(pEm->Type & 0xfff, 1);
			Pl_weapon_vib(pEm);
		}
		if (pEm->Move_cnt == 1) {
			PARTS_W *pParts;

			pParts = pEm->pSin_parts_ptr;
			esp_vec.vx = 0x82;
			esp_vec.vy = 0x514;
			esp_vec.vz = 0;
			Esp_call(0x1281800, 0, &pParts[0xb].Workm, &esp_vec);
			if ((pEm->Move_cnt == 1) && (hit_res2 = *(INT *)&pEm->Sce_free2, hit_res2 == 0)) {
				PARTS_W *pParts_b;

				pParts_b = pEm->pSin_parts_ptr;
				esp_vec.vx = 0x82;
				esp_vec.vy = 0x6b8;
				esp_vec.vz = 0;
				Esp_call(0x6031000, pEm->Cdir_y, &pParts_b[0xb].Workm, &esp_vec);
			}
		}
		if ((((pEm->Water != 0) && (pEm->Water < pEm->Ground)) && (pEm->Move_cnt < 6)) && ((pEm->Move_cnt & 1) != 0)) {
			Pl_water(pEm);
		}
		break;
	case 2:
		Spd_get(pEm, Kan, Seq, 0);
		ck_ret = Joint_move(pEm, Kan, Seq, 0x200);
		if (ck_ret != 0) {
			*(USHORT *)&pEm->Routine_2 = 0x0001;		/* Routine_2 1, Routine_3 0 (DS: one sh at +0x6) */
			*(UINT *)&pEm->Spd_x = 0;		/* Spd_x and Spd_y (DS: one sw at +0x144) */
			pEm->Spd_z = 0;
		}
		Add_speedXZ(pEm, 0);
		if ((0x14 < pEm->Move_cnt) && ((Key & 0x100) == 0)) {
			*(USHORT *)&pEm->Routine_2 = 0x0001;		/* Routine_2 1, Routine_3 0 (DS: one sh at +0x6) */
			*(UINT *)&pEm->Spd_x = 0;		/* Spd_x and Spd_y (DS: one sw at +0x144) */
			pEm->Spd_z = 0;
			return;
		}
		if ((((pEm->Water != 0) && (pEm->Water < pEm->Ground)) && (pEm->Move_cnt < 6)) && ((pEm->Move_cnt & 1) != 0)) {
			Pl_water(pEm);
		}
		if (pEm->Move_cnt == 1) {
			PARTS_W *pParts_c;

			pParts_c = pEm->pSin_parts_ptr;
			esp_vec.vx = 0x82;
			esp_vec.vy = 0x6b8;
			esp_vec.vz = 0;
			Esp_call(0x6021000, pEm->Cdir_y, &pParts_c[0xb].Workm, &esp_vec);
		}
		G.Status_flg &= ~STAT_BG_HOLD;
		break;
	}
	if ((Key & 8) != 0) {
		pEm->Cdir_y = pEm->Cdir_y + -8;
	}
	if ((Key & 2) != 0) {
		pEm->Cdir_y += 8;
	}
	if (((Key & 0x100) == 0) && ((Pl_weapon_kyan[(pEm->Type & 0xfff) - 1][2] & 0x7f) < pEm->Move_cnt)) {
		*(USHORT *)&pEm->Routine_2 = 0x0001;		/* Routine_2 1, Routine_3 0 (DS: one sh at +0x6) */
	}
	return;
}


/*
 * pl_mv05_w4
 * line = 2534, file = D:\Bio2\prog\PL_WEP2.C
 */
/* DS 0x8004879c (pl_mv05_w4) */
/* STRICT */
VOID pl_mv05_w4(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq, ULONG Key)
{
	pl_mv05_w4_tbl[pEm->Routine_2](pEm, Kan, Seq, Key);
	return;
}

/*
 * pl_mv05_w4_t2
 * line = 2545, file = D:\Bio2\prog\PL_WEP2.C
 */
/* DS 0x800487d8 (pl_mv05_w4_t2) */
/* STRICT */
VOID pl_mv05_w4_t2(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq, ULONG Key)
{
	ULONG ck_ret;
	ULONG wep_type;
	UCHAR mv_cnt;
	UCHAR jtg_idx;
	/* DS 0x80011010: 10-byte initialiser template in .rdata, block-copied into the local (lwl/lwr, lh, swl/swr, sh) */
	USHORT mv_tbl[5] = { 0, 14, 10, 0, 12 };

	if (pEm->Routine_3 == 0) {
		pEm->Routine_3 = 1;
		*(INT *)&pEm->Move_no =
			 *(SHORT *)((int)mv_tbl + (ULONG)(pEm->Status_flg >> 0xd) * 2) + 0x70000;
		G.Room_player_flg |= 1;
		pl_mv05_t2_init[(pEm->Type & 0xfff) - 1](pEm);
		*(UINT *)&pEm->Spd_x = 0;		/* Spd_x and Spd_y (DS: one sw at +0x144) */
		pEm->Spd_z = 0;
	}
	Hand_ck(pEm, pEm->pSin_parts_ptr[0xe].Workm.t[1], pEm->Type & 0xfff);
	jtg_idx = pEm->Be_flg >> 0x1d;
	if (Flg_ck(G.SaveData.Common_flg, 0x7e) != 0 && pEm->Move_cnt == 3) {
		pEm->Move_cnt = 10;
		pEm->Hokan_flg = 3;
	}
	mv_cnt = pEm->Move_cnt;
	if (mv_cnt != 0) {
		if ((mv_cnt != 3) && (mv_cnt != 6)) goto skip_shot_init;
		if (((Key & 0x40) == 0) || (ck_ret = Tama_ck_i(pEm->Type & 0xfff), ck_ret == 0)) {
			pEm->Move_cnt = 10;
			pEm->Hokan_flg = 3;
			goto skip_shot_init;
		}
	}
	do {
		init_Weapon_at(pEm, &Pl_weapon_tbl[(pEm->Type & 0xfff) - 1][Gun_jtg_bit[jtg_idx]]);
	} while (0);
	Tama_decrease_i(pEm->Type & 0xfff, 0);
	Pl_view_esp_set(pEm, pEm->pSin_parts_ptr + 0xb);
	Pl_weapon_vib(pEm);
skip_shot_init:
	wep_type = pEm->Type & 0xfff;
	Weapon_at_ck(pEm, (wep_type - 1) * 0x10000 | jtg_idx, &Pl_weapon_tbl[wep_type - 1][Gun_jtg_bit[jtg_idx]]);
	if ((Key & 8) != 0) {
		pEm->Cdir_y = pEm->Cdir_y + -8;
	}
	if ((Key & 2) != 0) {
		pEm->Cdir_y += 8;
	}
	if (((Key & 0x100) == 0) && ((Pl_weapon_kyan[(pEm->Type & 0xfff) - 1][2] & 0x7f) < pEm->Move_cnt)) {
		*(USHORT *)&pEm->Routine_2 = 0x0001;		/* Routine_2 1, Routine_3 0 (DS: one sh at +0x6) */
		*(UINT *)&pEm->Spd_x = 0;		/* Spd_x and Spd_y (DS: one sw at +0x144) */
		pEm->Spd_z = 0;
	} else {
		ck_ret = Joint_move(pEm, Kan, Seq, 0x200);
		if (ck_ret != 0) {
			*(USHORT *)&pEm->Routine_2 = 0x0001;		/* Routine_2 1, Routine_3 0 (DS: one sh at +0x6) */
			*(UINT *)&pEm->Spd_x = 0;		/* Spd_x and Spd_y (DS: one sw at +0x144) */
			pEm->Spd_z = 0;
		}
		if ((((pEm->Water != 0) && (pEm->Water < pEm->Ground)) && (pEm->Move_cnt < 6)) && ((pEm->Move_cnt & 1) != 0)) {
			Pl_water(pEm);
		}
		/* per-frame routine of the weapon: pl_mv05_t2_spr[Type - 1], DS table base 0x800a6fdc + Type * 4 */
		pl_mv05_t2_spr[(pEm->Type & 0xfff) - 1](pEm);
	}
	return;
}

/*
 * pl_mv05_w5
 * line = 2702, file = D:\Bio2\prog\PL_WEP2.C
 */
/* DS 0x80048b50 (pl_mv05_w5) */
/* STRICT */
VOID pl_mv05_w5(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq, ULONG Key)
{
	pl_mv05_w5_tbl[pEm->Routine_2](pEm, Kan, Seq, Key);
	return;
}

/*
 * pl_mv05_w5_t2
 * line = 2710, file = D:\Bio2\prog\PL_WEP2.C
 */
/* DS 0x80048b8c (pl_mv05_w5_t2) */
/* STRICT */
VOID pl_mv05_w5_t2(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq, ULONG Key)
{
	ULONG reload_ck;
	ULONG wep_type;
	ULONG ck_ret;
	UCHAR jtg_idx;

	jtg_idx = 2;
	switch(pEm->Routine_3) {
	case 0:
		*(UINT *)&pEm->Move_no = 0x7000a;		/* Move_no 10, Move_cnt 0, Hokan_flg 7, Mplay_flg 0 (DS: one sw at +0x14c) */
		pEm->Status_flg |= 0x4000;
		pl_mv05_t2_init[(pEm->Type & 0xfff) - 1](pEm);
		init_Weapon_at(pEm, &Pl_weapon_tbl[(pEm->Type & 0xfff) - 1][Gun_jtg_bit[jtg_idx]]);
		pEm->Routine_3 = 1;
		Snd_se_stad(0x10b0001, (VECTOR *)&pEm->Pos_x);
		Pad_vib_fade_set(0xf, 0, Pl_vib_tbl[(pEm->Type & 0xfff) - 2][2], 0);
	case 1:
		Gat_lp_st(pEm);
		ck_ret = Joint_move(pEm, Kan, Seq, 0x200);
		if (ck_ret != 0) {
			*(UINT *)&pEm->Move_no = 0x7000b;		/* Move_no 11, Move_cnt 0, Hokan_flg 7, Mplay_flg 0 (DS: one sw at +0x14c) */
			pEm->Routine_3 = 2;
		}
		break;
	case 2:
		Gat_lp_st(pEm);
		G.Room_player_flg |= 1;
		wep_type = pEm->Type & 0xfff;
		Weapon_at_ck(pEm, (wep_type - 1) * 0x10000 | jtg_idx, &Pl_weapon_tbl[wep_type - 1][Gun_jtg_bit[jtg_idx]]);
		Joint_move(pEm, Kan, Seq, 0x200);
		/* per-frame routine of the weapon: pl_mv05_t2_spr[Type - 1], DS table base 0x800a6fdc + Type * 4 */
		pl_mv05_t2_spr[(pEm->Type & 0xfff) - 1](pEm);
		if ((Key & 0x100) == 0) {
			*(USHORT *)&pEm->Routine_2 = 0x0003;		/* Routine_2 3, Routine_3 0 (DS: one sh at +0x6) */
			Snd_se_stad(0x10c0001, (VECTOR *)&pEm->Pos_x);
			return;
		}
		if ((Key & 0x40) == 0) {
			pEm->Routine_3 = 3;
			return;
		}
		if (((pEm->Water != 0) && (pEm->Water < pEm->Ground)) && ((pEm->Move_cnt & 3) == 0)) {
			Pl_water(pEm);
		}
		break;
	case 3:
		*(UINT *)&pEm->Move_no = 0x7000d;		/* Move_no 13, Move_cnt 0, Hokan_flg 7, Mplay_flg 0 (DS: one sw at +0x14c) */
		pEm->Routine_3 = 4;
		pEm->Spd_x = 0;
		Snd_se_stad(0x10c0001, (VECTOR *)&pEm->Pos_x);
	case 4:
		ck_ret = Joint_move(pEm, Kan, Seq, 0x200);
		pEm->Routine_3 = pEm->Routine_3 + (CHAR)ck_ret;
		if ((Key & 0x40) != 0) {
			ck_ret = Tama_ck_i(pEm->Type & 0xfff);
			if (ck_ret != 0) {
				*(USHORT *)&pEm->Routine_2 = 0x0102;		/* Routine_2 2, Routine_3 1 (DS: one sh at +0x6) */
				return;
			}
			if ((G.Key_trg & 0x40) != 0) {
				reload_ck = Tama_reload_ck();
				if (reload_ck == 0) {
					Snd_se_stad(0x1010001, (VECTOR *)&pEm->Pos_x);
				} else {
					*(USHORT *)&pEm->Routine_2 = 0x0004;		/* Routine_2 4, Routine_3 0 (DS: one sh at +0x6) */
					break;
				}
			}
		}
		break;
	case 5:
		*(USHORT *)&pEm->Routine_2 = 0x0001;		/* Routine_2 1, Routine_3 0 (DS: one sh at +0x6) */
		break;
	}
	if ((Key & 8) != 0) {
		pEm->Cdir_y = pEm->Cdir_y + -8;
	}
	if ((Key & 2) != 0) {
		pEm->Cdir_y += 8;
	}
	return;
}
