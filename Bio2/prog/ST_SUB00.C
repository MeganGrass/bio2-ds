/*
 * ST_SUB00.C - Status screen sub-menus: items, files and map
 * Resident Evil 2 (SLUS-00748) decompilation
 * Source: D:\Bio2\prog\ST_SUB00.C
 */
#include "TYPES.H"
#include <ASM.H>
#include <LIBGPU.H>
#include <LIBGTE.H>
#include <LIBSPU.H>
#include "ST_SUB00.H"
#include "CD.H"
#include "EM_SUB.H"
#include "ESP_R.H"
#include "GAME.H"
#include "MAIN.H"
#include "MD_SUB.H"
#include "MOJIDISP.H"
#include "MONITOR.H"
#include "SND.H"
#include "STATUS.H"
#include "ST_SUB04.H"
#include "SUB.H"
#include "DOOR.H"
#include "ST_SUB02.H"
#include "FILECODE.H"
#include "flag.h"

/* DS 0x8019c300 (St_tmd_a, 0x64c bytes) and DS 0x8019c94c (St_tmd_b, 0x8c bytes) are fixed RAM, not .bss objects: St_menu0_file copies into them and maps them through the literal addresses. */
/* DS 0x8019d000 (St_sprt_b): map sprite pool. DS has no pointer variable for it in .data; the users form the address
 * as a constant. */

/* file-level data used only in this file */
/* DS 0x800c3bd0 (shot) */
static UCHAR shot;

/* DS 0x800a9414 (maps_floc) */
tagfpos maps_floc[20] = {
	{ 0x00008000, 0x0000, 0x00, 0x50 },
	{ 0x00008000, 0x0010, 0x00, 0x60 },
	{ 0x00008000, 0x0020, 0x00, 0x49 },
	{ 0x00008000, 0x0030, 0x00, 0x3d },
	{ 0x00008000, 0x0040, 0x00, 0x0e },
	{ 0x00008000, 0x0050, 0x00, 0x86 },
	{ 0x00008000, 0x0060, 0x00, 0xc4 },
	{ 0x00008000, 0x0070, 0x00, 0x44 },
	{ 0x00008000, 0x0080, 0x00, 0x27 },
	{ 0x00008000, 0x0090, 0x00, 0xbe },
	{ 0x00008000, 0x00a0, 0x00, 0x8d },
	{ 0x00008000, 0x00b0, 0x00, 0x8d },
	{ 0x00008000, 0x00c0, 0x00, 0xc9 },
	{ 0x00008000, 0x00d0, 0x00, 0xf4 },
	{ 0x00008000, 0x00e0, 0x00, 0xf0 },
	{ 0x00008000, 0x00f0, 0x00, 0xf0 },
	{ 0x00008000, 0x0100, 0x00, 0xb0 },
	{ 0x00008000, 0x0110, 0x00, 0xf4 },
	{ 0x00008000, 0x0120, 0x00, 0x07 },
	{ 0x00008000, 0x0130, 0x00, 0x00 }
};

/* DS 0x800a94b4 (fits_floc) */
tagfpos fits_floc[191] = {
	{ 0x0000ca60, 0x0000, 0x00, 0x36 },
	{ 0x00004840, 0x001a, 0x00, 0x98 },
	{ 0x00004840, 0x0024, 0x00, 0x83 },
	{ 0x00004840, 0x002e, 0x00, 0xf7 },
	{ 0x00004840, 0x0038, 0x00, 0x30 },
	{ 0x00004840, 0x0042, 0x00, 0x53 },
	{ 0x00004840, 0x004c, 0x00, 0x48 },
	{ 0x0000da60, 0x0056, 0x00, 0x79 },
	{ 0x00005840, 0x0072, 0x00, 0xaf },
	{ 0x00005840, 0x007e, 0x00, 0x73 },
	{ 0x00005840, 0x008a, 0x00, 0xc0 },
	{ 0x00005840, 0x0096, 0x00, 0x65 },
	{ 0x00005840, 0x00a2, 0x00, 0xc6 },
	{ 0x00005840, 0x00ae, 0x00, 0x3b },
	{ 0x0000da60, 0x00ba, 0x00, 0x4f },
	{ 0x00005840, 0x00d6, 0x00, 0x00 },
	{ 0x00005840, 0x00e2, 0x00, 0xed },
	{ 0x0000da60, 0x00ee, 0x00, 0x28 },
	{ 0x00005840, 0x010a, 0x00, 0xf3 },
	{ 0x00005840, 0x0116, 0x00, 0xb4 },
	{ 0x00005840, 0x0122, 0x00, 0x10 },
	{ 0x0000da60, 0x012e, 0x00, 0x1f },
	{ 0x00005840, 0x014a, 0x00, 0xa3 },
	{ 0x00005840, 0x0156, 0x00, 0x1f },
	{ 0x00005840, 0x0162, 0x00, 0x14 },
	{ 0x00005840, 0x016e, 0x00, 0x84 },
	{ 0x00005840, 0x017a, 0x00, 0x24 },
	{ 0x00005840, 0x0186, 0x00, 0xd8 },
	{ 0x00005840, 0x0192, 0x00, 0x96 },
	{ 0x00005840, 0x019e, 0x00, 0xdf },
	{ 0x00005840, 0x01aa, 0x00, 0x67 },
	{ 0x00005840, 0x01b6, 0x00, 0xd0 },
	{ 0x0000da60, 0x01c2, 0x00, 0x7f },
	{ 0x00005840, 0x01de, 0x00, 0x90 },
	{ 0x00005840, 0x01ea, 0x00, 0x6f },
	{ 0x00005840, 0x01f6, 0x00, 0xf0 },
	{ 0x00005840, 0x0202, 0x00, 0x19 },
	{ 0x00005840, 0x020e, 0x00, 0xf2 },
	{ 0x00005840, 0x021a, 0x00, 0xa9 },
	{ 0x00005840, 0x0226, 0x00, 0x14 },
	{ 0x00005840, 0x0232, 0x00, 0x88 },
	{ 0x00005840, 0x023e, 0x00, 0x10 },
	{ 0x00005840, 0x024a, 0x00, 0x15 },
	{ 0x0000da60, 0x0256, 0x00, 0xf2 },
	{ 0x00005840, 0x0272, 0x00, 0x90 },
	{ 0x00005840, 0x027e, 0x00, 0x6f },
	{ 0x00005840, 0x028a, 0x00, 0xf0 },
	{ 0x00005840, 0x0296, 0x00, 0x19 },
	{ 0x00005840, 0x02a2, 0x00, 0xf2 },
	{ 0x00005840, 0x02ae, 0x00, 0xa9 },
	{ 0x00005840, 0x02ba, 0x00, 0x14 },
	{ 0x00005840, 0x02c6, 0x00, 0x88 },
	{ 0x00005840, 0x02d2, 0x00, 0x10 },
	{ 0x00005840, 0x02de, 0x00, 0x15 },
	{ 0x0000ca60, 0x02ea, 0x00, 0x96 },
	{ 0x00004840, 0x0304, 0x00, 0x18 },
	{ 0x00004840, 0x030e, 0x00, 0x44 },
	{ 0x00004840, 0x0318, 0x00, 0x89 },
	{ 0x00004840, 0x0322, 0x00, 0x4c },
	{ 0x00004840, 0x032c, 0x00, 0x10 },
	{ 0x00004840, 0x0336, 0x00, 0xf3 },
	{ 0x00004840, 0x0340, 0x00, 0x4b },
	{ 0x0000ca60, 0x034a, 0x00, 0xc3 },
	{ 0x00004840, 0x0364, 0x00, 0x18 },
	{ 0x00004840, 0x036e, 0x00, 0xf3 },
	{ 0x00004840, 0x0378, 0x00, 0x78 },
	{ 0x00004840, 0x0382, 0x00, 0xc8 },
	{ 0x00004840, 0x038c, 0x00, 0x10 },
	{ 0x0000da60, 0x0396, 0x00, 0x1f },
	{ 0x00005840, 0x03b2, 0x00, 0xa3 },
	{ 0x00005840, 0x03be, 0x00, 0x80 },
	{ 0x00005840, 0x03ca, 0x00, 0xc6 },
	{ 0x00005840, 0x03d6, 0x00, 0x20 },
	{ 0x00005840, 0x03e2, 0x00, 0xf8 },
	{ 0x00005840, 0x03ee, 0x00, 0x03 },
	{ 0x00005840, 0x03fa, 0x00, 0xc0 },
	{ 0x0000c260, 0x0406, 0x00, 0xb5 },
	{ 0x00004040, 0x041f, 0x00, 0x10 },
	{ 0x00004040, 0x0428, 0x00, 0x26 },
	{ 0x0000ba60, 0x0431, 0x00, 0x65 },
	{ 0x00003840, 0x0449, 0x00, 0x98 },
	{ 0x00003840, 0x0451, 0x00, 0x10 },
	{ 0x00003840, 0x0459, 0x00, 0x10 },
	{ 0x0000ba60, 0x0461, 0x00, 0xec },
	{ 0x00003840, 0x0479, 0x00, 0x98 },
	{ 0x00003840, 0x0481, 0x00, 0x10 },
	{ 0x00003840, 0x0489, 0x00, 0x74 },
	{ 0x00003840, 0x0491, 0x00, 0xc9 },
	{ 0x0000ba60, 0x0499, 0x00, 0x32 },
	{ 0x00003840, 0x04b1, 0x00, 0x98 },
	{ 0x00003840, 0x04b9, 0x00, 0x10 },
	{ 0x00003840, 0x04c1, 0x00, 0xa8 },
	{ 0x0000ca60, 0x04c9, 0x00, 0x03 },
	{ 0x00004840, 0x04e3, 0x00, 0xa3 },
	{ 0x00004840, 0x04ed, 0x00, 0xfb },
	{ 0x00004840, 0x04f7, 0x00, 0x6c },
	{ 0x00004840, 0x0501, 0x00, 0xe3 },
	{ 0x0000da60, 0x050b, 0x00, 0x04 },
	{ 0x00005840, 0x0527, 0x00, 0x95 },
	{ 0x00005840, 0x0533, 0x00, 0x43 },
	{ 0x00005840, 0x053f, 0x00, 0xdb },
	{ 0x00005840, 0x054b, 0x00, 0x48 },
	{ 0x00005840, 0x0557, 0x00, 0x63 },
	{ 0x00005840, 0x0563, 0x00, 0x06 },
	{ 0x00005840, 0x056f, 0x00, 0x49 },
	{ 0x00005840, 0x057b, 0x00, 0xb3 },
	{ 0x00005840, 0x0587, 0x00, 0x58 },
	{ 0x0000da60, 0x0593, 0x00, 0x6a },
	{ 0x00005840, 0x05af, 0x00, 0x93 },
	{ 0x00005840, 0x05bb, 0x00, 0x31 },
	{ 0x00005840, 0x05c7, 0x00, 0x34 },
	{ 0x00005840, 0x05d3, 0x00, 0x6d },
	{ 0x00005840, 0x05df, 0x00, 0x29 },
	{ 0x00005840, 0x05eb, 0x00, 0xe1 },
	{ 0x00005840, 0x05f7, 0x00, 0x8a },
	{ 0x0000da60, 0x0603, 0x00, 0x18 },
	{ 0x00005840, 0x061f, 0x00, 0xb6 },
	{ 0x00005840, 0x062b, 0x00, 0x03 },
	{ 0x00005840, 0x0637, 0x00, 0xf8 },
	{ 0x00005840, 0x0643, 0x00, 0x94 },
	{ 0x00005840, 0x064f, 0x00, 0x59 },
	{ 0x00005840, 0x065b, 0x00, 0xb8 },
	{ 0x00005840, 0x0667, 0x00, 0xbf },
	{ 0x00005840, 0x0673, 0x00, 0xe3 },
	{ 0x00005840, 0x067f, 0x00, 0xdc },
	{ 0x00005840, 0x068b, 0x00, 0xc0 },
	{ 0x0000da60, 0x0697, 0x00, 0x71 },
	{ 0x00005840, 0x06b3, 0x00, 0x95 },
	{ 0x00005840, 0x06bf, 0x00, 0xe2 },
	{ 0x00005840, 0x06cb, 0x00, 0x4c },
	{ 0x00005840, 0x06d7, 0x00, 0x80 },
	{ 0x00005840, 0x06e3, 0x00, 0x84 },
	{ 0x00005840, 0x06ef, 0x00, 0x88 },
	{ 0x0000ba60, 0x06fb, 0x00, 0xb1 },
	{ 0x00003840, 0x0713, 0x00, 0x24 },
	{ 0x00003840, 0x071b, 0x00, 0x10 },
	{ 0x0000da60, 0x0723, 0x00, 0x50 },
	{ 0x00005840, 0x073f, 0x00, 0x8e },
	{ 0x00005840, 0x074b, 0x00, 0x23 },
	{ 0x00005840, 0x0757, 0x00, 0x34 },
	{ 0x00005840, 0x0763, 0x00, 0x82 },
	{ 0x00005840, 0x076f, 0x00, 0x27 },
	{ 0x00005840, 0x077b, 0x00, 0xfe },
	{ 0x00005840, 0x0787, 0x00, 0x18 },
	{ 0x0000da60, 0x0793, 0x00, 0xca },
	{ 0x00005840, 0x07af, 0x00, 0xa3 },
	{ 0x00005840, 0x07bb, 0x00, 0x12 },
	{ 0x00005840, 0x07c7, 0x00, 0x75 },
	{ 0x00005840, 0x07d3, 0x00, 0x2b },
	{ 0x00005840, 0x07df, 0x00, 0x5a },
	{ 0x00005840, 0x07eb, 0x00, 0x8b },
	{ 0x0000da60, 0x07f7, 0x00, 0x4c },
	{ 0x00005840, 0x0813, 0x00, 0x57 },
	{ 0x00005840, 0x081f, 0x00, 0x54 },
	{ 0x00005840, 0x082b, 0x00, 0x7b },
	{ 0x00005840, 0x0837, 0x00, 0xb8 },
	{ 0x00005840, 0x0843, 0x00, 0xd5 },
	{ 0x0000da60, 0x084f, 0x00, 0xd1 },
	{ 0x00005840, 0x086b, 0x00, 0x93 },
	{ 0x00005840, 0x0877, 0x00, 0x91 },
	{ 0x00005840, 0x0883, 0x00, 0xc2 },
	{ 0x00005840, 0x088f, 0x00, 0xf8 },
	{ 0x00005840, 0x089b, 0x00, 0x8b },
	{ 0x00005840, 0x08a7, 0x00, 0x14 },
	{ 0x00005840, 0x08b3, 0x00, 0x18 },
	{ 0x00005840, 0x08bf, 0x00, 0xf7 },
	{ 0x00005840, 0x08cb, 0x00, 0x2d },
	{ 0x00005840, 0x08d7, 0x00, 0xd9 },
	{ 0x00005840, 0x08e3, 0x00, 0xb0 },
	{ 0x00005840, 0x08ef, 0x00, 0x51 },
	{ 0x00005840, 0x08fb, 0x00, 0x52 },
	{ 0x00005840, 0x0907, 0x00, 0xa3 },
	{ 0x00005840, 0x0913, 0x00, 0x10 },
	{ 0x00005840, 0x091f, 0x00, 0x33 },
	{ 0x0000da60, 0x092b, 0x00, 0xd1 },
	{ 0x00005840, 0x0947, 0x00, 0x93 },
	{ 0x00005840, 0x0953, 0x00, 0x43 },
	{ 0x00005840, 0x095f, 0x00, 0xf8 },
	{ 0x00005840, 0x096b, 0x00, 0x91 },
	{ 0x00005840, 0x0977, 0x00, 0x5c },
	{ 0x00005840, 0x0983, 0x00, 0x8f },
	{ 0x00005840, 0x098f, 0x00, 0xaf },
	{ 0x00005840, 0x099b, 0x00, 0x29 },
	{ 0x00005840, 0x09a7, 0x00, 0x59 },
	{ 0x00005840, 0x09b3, 0x00, 0x75 },
	{ 0x00005840, 0x09bf, 0x00, 0x52 },
	{ 0x00005840, 0x09cb, 0x00, 0x3d },
	{ 0x00005840, 0x09d7, 0x00, 0xa3 },
	{ 0x00005840, 0x09e3, 0x00, 0x10 },
	{ 0x00005840, 0x09ef, 0x00, 0x52 },
	{ 0x00005840, 0x09fb, 0x00, 0x10 }
};

/* DS 0x8006a574 (St_init00) */
/* STRICT */
VOID St_init00(VOID)
{
	register STATUS *pSt;
	ULONG flg_ret;

	pSt = &St;

	pSt->Main_rtn = 1;
	St.Sub_rtn0 = 3;
	St.Mixed_id = 0;
	St.Mixed_pix_no = 0;
	if ((G.Status_flg & STAT_EASY_MODE) != 0) {
		/* Page_max of File_data[23] (DS 0x800AA1A0) is set from the story flags; Back_h is not written */
		File_data[23].Page_max = 2;
		flg_ret = Flg_ck(G.SaveData.Common_flg, 0xf);
		if (flg_ret != 0) {
			File_data[23].Page_max = 3;
		}
		flg_ret = Flg_ck(G.SaveData.Map_flg, 0x40);
		if (flg_ret != 0) {
			File_data[23].Page_max = 5;
		}
		flg_ret = Flg_ck(G.SaveData.Map_flg, 0x3c);
		if (flg_ret != 0) {
			File_data[23].Page_max = 6;
		}
		flg_ret = Flg_ck(G.SaveData.Map_flg, 0x4f);
		if (flg_ret != 0) {
			File_data[23].Page_max = 8;
		}
		flg_ret = Flg_ck(G.SaveData.Map_flg, 0x5a);
		if (flg_ret != 0) {
			File_data[23].Page_max = 9;
		}
		flg_ret = Flg_ck(G.SaveData.Map_flg, 0x69);
		if (flg_ret != 0) {
			File_data[23].Page_max = 11;
		}
		flg_ret = Flg_ck(G.SaveData.Item_flg2, 0x2b);
		if (flg_ret != 0) {
			File_data[23].Page_max = 12;
		}
		flg_ret = Flg_ck(G.SaveData.Scenario_flg, 0x24);
		if (flg_ret != 0) {
			File_data[23].Page_max = 14;
		}
	}
	Fade_set(0x200, -0x1800, 7, 1);
	do {
		Task_sleep(1);
		St_disp_itemlist();
		St_disp_num();
		St_disp_equip();
		flg_ret = Check_pl_life();
		St_disp_ECG(flg_ret);
		St_disp_face();
		St_disp_message();
		St_disp_menu0();
		St_disp_name(0x10, 0xaf, 2, G.SaveData.Item_work[pSt->Icursol_main].Id);
		St_disp_cursol0(G.SaveData.Item_work[pSt->Icursol_main].Size);
		flg_ret = Fade_status(0);
	} while (flg_ret == 0);
}

/* Main status page, one frame: run the proc for Sub_rtn0 (fade out, fade wait, menu select, item menu, map,
 * file), then draw the item list, count, equipped item, ECG (health line), face, message and the menu. */
/* DS 0x8006a774 (St_main00) */
/* STRICT */
VOID St_main00(VOID)
{
	static CODE_PTR Status_menu0_proc_tbl[6] = {St_fade_out_set, St_fade_out_wait, St_menu0_select, St_menu0_item, St_menu0_map, St_menu0_file};

	((CODE_PTR)((Status_menu0_proc_tbl)[St.Sub_rtn0]))();
	St_disp_itemlist();
	St_disp_num();
	St_disp_equip();
	St_disp_ECG(Check_pl_life());
	St_disp_face();
	St_disp_message();
	St_disp_menu0();
}

/* Top-level menu cursor. Pad bit 0x2000 increments Mcursol0 and 0x8000 decrements it, over the four
 * entries (0..3); a move plays the select sound. The pad is read only while System_flg bit 31 is set.
 * Key trigger 0x1000 opens the chosen page (Sub_rtn0 = 5 - Mcursol0). */
/* DS 0x8006a7f0 (St_menu0_select) */
/* STRICT */
VOID St_menu0_select(VOID)
{
	register STATUS *pSt;				// 4208 bytes
	register GLOBAL *pG;				// 35412 bytes
	register ULONG c_old;

	pSt = &St;
	pG  = &G;

	c_old = pSt->Mcursol0;
	pSt->Exit_flg = 1;
	if ((int)pG->System_flg < 0) {
		if (((pG->Padd1 & 0x2000) != 0) && (pSt->Mcursol0 < 3)) {
			pSt->Mcursol0++;
		}
		if (((pG->Padd1 & 0x8000) != 0) && (pSt->Mcursol0 != 0)) {
			pSt->Mcursol0--;
		}
		if (c_old != pSt->Mcursol0) {
			Snd_se_stad(0x4040000, (VECTOR *)0);
		}
	}
	if ((pG->Key_trg & 0x1000) != 0) {
		switch (pSt->Mcursol0) {
		case 0:
		case 1:
		case 2:
			pSt->Sub_rtn0 = 5 - pSt->Mcursol0;
			pSt->Sub_rtn1 = 0;
			pSt->Sub_rtn2 = 0;
			pSt->Sub_rtn3 = 0;
			pSt->Sub_rtn4 = 0;
			pSt->Sub_rtn5 = 0;
			pSt->Sub_rtn6 = 0;
			pSt->Icursol_main = 0;
			Snd_se_stad(0x4060000, (VECTOR *)0);
			break;
		case 3:
			pSt->Sub_rtn0 = 0;
			Snd_se_stad(0x4050000, (VECTOR *)0);
			break;
		}
	}
	if ((pG->Key_trg & 0x2000) != 0) {
		Snd_se_stad(0x4050000, (VECTOR *)0);
		pSt->Sub_rtn0 = 0;
	}
	if (((G.Key_trg & 0x4000) != 0) && (St.Exit_flg == 1)) {
		Snd_se_stad(0x4050000, (VECTOR *)0);
		St.Sub_rtn0 = 0;
	}
}

/* DS 0x8006a994 (St_menu0_item) */
/* STRICT */
VOID St_menu0_item(VOID)
{
	STATUS *pSt = &St;
	tagGLOBAL *pG = &G;
	UCHAR c_old;
	UCHAR new_cur;
	UCHAR item_id;
	ULONG tmp_u;
	ULONG tmp_v;

	switch (pSt->Sub_rtn1) {
	case 0:
		/* DS reads the old cursor before the Exit_flg store; the later Icursol_main reads are separate loads */
		c_old = pSt->Icursol_main;
		pSt->Exit_flg = 1;
		if ((int)G.System_flg < 0) {
			if (((pG->Padd1 & 0x2000) != 0) && ((int)pSt->Icursol_main < (int)(pG->SaveData.Max_item_num - 1))) {
				if (pG->SaveData.Item_work[pSt->Icursol_main].Size == 1) {
					pSt->Icursol_main++;
				}
				pSt->Icursol_main++;
			}
			if (((pG->Padd1 & 0x8000) != 0) && (pSt->Icursol_main != 0) && (pSt->Icursol_main != 10)) {
				tmp_v = pSt->Icursol_main;
				if (pG->SaveData.Item_work[tmp_v].Size == 2) {
					if (tmp_v == 1) {
						new_cur = pSt->Icursol_main + 1;
					} else {
						new_cur = pSt->Icursol_main - 1;
					}
					pSt->Icursol_main = new_cur;
				}
				pSt->Icursol_main--;
			}
			if ((pG->Padd1 & 0x4000) != 0) {
				if ((int)pSt->Icursol_main < (int)(pG->SaveData.Max_item_num - 2)) {
					pSt->Icursol_main += 2;
				} else if (pSt->Icursol_main == 10) {
					pSt->Icursol_main = 1;
				}
			}
			if (((pG->Padd1 & 0x1000) != 0) && (pSt->Icursol_main == 10)) {
				pSt->Sub_rtn0 = 2;
				Snd_se_stad(0x4050000, (VECTOR *)0);
				goto St_lbl_name;
			}
			if ((pG->Padd1 & 0x1000) != 0) {
				if (pSt->Icursol_main < 2) {
					new_cur = 10;
				} else {
					new_cur = pSt->Icursol_main - 2;
				}
				pSt->Icursol_main = new_cur;
			}
			if (c_old != pSt->Icursol_main) {
				Snd_se_stad(0x4040000, (VECTOR *)0);
			}
		}
		if (((pG->Key_trg & 0x1000) != 0) && (pG->SaveData.Item_work[pSt->Icursol_main].Id != 0)) {
			shot = 0;
			item_id = pG->SaveData.Item_work[pSt->Icursol_main].Id;
			if (item_id < 0x14) {
				tmp_u = 1;
				if (item_id == 4) {
					tmp_u = Flg_ck(G.SaveData.Common_flg, 0x7e);
					tmp_u = (tmp_u != 0) << 1;
					St_init_disp_menu1(tmp_u | 1, 1);
					shot = 1;
				} else {
					St_init_disp_menu1(tmp_u, 0);
				}
			} else {
				St_init_disp_menu1(0, 0);
			}
			Snd_se_stad(0x4060000, (VECTOR *)0);
			pSt->Sub_rtn1 = 3;
			pSt->Sub_rtn2 = 0;
			pSt->Menu1_pos_x += 0x41;
		} else if ((pG->Key_trg & 0x2000) != 0) {
			Snd_se_stad(0x4050000, (VECTOR *)0);
			pSt->Sub_rtn0 = 2;
		} else if (((G.Key_trg & 0x4000) != 0) && (St.Exit_flg == 1)) {
			Snd_se_stad(0x4050000, (VECTOR *)0);
			St.Sub_rtn0 = 0;
		}
	St_lbl_name:
		St_disp_name(0x10, 0xaf, 2, pG->SaveData.Item_work[pSt->Icursol_main].Id);
		goto St_lbl_afbc;
	case 1:
		pSt->Exit_flg = 1;
		if ((int)G.System_flg < 0) {
			if (shot != 0) {
				if (((pG->Padd1 & 0x4000) != 0) && (pSt->Mcursol1 == 0)) {
					pSt->Mcursol1 = 3;
				} else if ((pG->Padd1 & 0x4000) != 0) {
					pSt->Mcursol1--;
				}
				if (((pG->Padd1 & 0x1000) != 0) && (pSt->Mcursol1 == 3)) {
					pSt->Mcursol1 = 0;
				} else if ((pG->Padd1 & 0x1000) != 0) {
					pSt->Mcursol1++;
				}
			} else {
				if (((pG->Padd1 & 0x4000) != 0) && (pSt->Mcursol1 == 1)) {
					pSt->Mcursol1 = 3;
				} else if ((pG->Padd1 & 0x4000) != 0) {
					pSt->Mcursol1--;
				}
				if (((pG->Padd1 & 0x1000) != 0) && (pSt->Mcursol1 == 3)) {
					pSt->Mcursol1 = 1;
				} else if ((pG->Padd1 & 0x1000) != 0) {
					pSt->Mcursol1++;
				}
			}
			if ((pG->Padd1 & 0x5000) != 0) {
				Snd_se_stad(0x4040000, (VECTOR *)0);
			}
		}
		if ((pG->Key_trg & 0x1000) != 0) {
			pSt->Sub_rtn1 = 2;
			pSt->Sub_rtn3 = 0;
			pSt->Sub_rtn2 = pSt->Mcursol1;
			pSt->Icursol_sub = pSt->Icursol_main;
			Snd_se_stad(0x4060000, (VECTOR *)0);
		} else if ((pG->Key_trg & 0x2000) != 0) {
			pSt->Sub_rtn1 = 4;
			pSt->Sub_rtn2 = 0;
			Snd_se_stad(0x4050000, (VECTOR *)0);
		}
		St_disp_menu1(shot);
		break;
	case 2:
		St_disp_menu1(shot);
		switch (pSt->Sub_rtn2) {
		case 0:
			tmp_u = Flg_ck(G.SaveData.Common_flg, 0x7e);
			if (tmp_u != 0) {
				Flg_off(G.SaveData.Common_flg, 0x7e);
				tmp_v = 0;
			} else {
				Flg_on(G.SaveData.Common_flg, 0x7e);
				tmp_v = 2;
			}
			St_init_disp_menu1(tmp_v | 1, 1);
			pSt->Mcursol1 = 0;
			pSt->Sub_rtn1 = 1;
			pSt->Sub_rtn2 = 0;
			break;
		case 1:
			St_com_mix();
			break;
		case 2:
			St_com_inspect();
			break;
		case 3:
			St_com_use_equip();
			break;
		}
		goto St_lbl_afbc;
	case 3:
		if (pSt->Sub_rtn2++ > 3) {
			pSt->Sub_rtn1 = 1;
			pSt->Sub_rtn2 = 0;
		}
		pSt->Menu1_pos_x -= 13;
		St_disp_menu1(shot);
		break;
	case 4:
		if (pSt->Sub_rtn2++ > 3) {
			pSt->Sub_rtn1 = 0;
			pSt->Sub_rtn2 = 0;
		}
		pSt->Menu1_pos_x += 13;
		St_disp_menu1(shot);
		break;
	default:
		goto St_lbl_afbc;
	}
St_lbl_afbc:
	St_disp_cursol0(pG->SaveData.Item_work[pSt->Icursol_main].Size);
}

/* DS 0x8006affc (St_com_use_equip) */
VOID St_com_use_equip(VOID)
{
	register STATUS *pSt;
	register tagGLOBAL *pG;
	register ULONG item_id;

	pSt = &St;
	pG = &G;

	pSt->Exit_flg = 0;

	if (pG->SaveData.Item_work[pSt->Icursol_main].Id < 0x14) {
		pSt->Sub_rtn1 = 4;
		pSt->Sub_rtn2 = 0;

		if (pSt->Equip_item_no == pSt->Icursol_main) {
			pSt->Equip_item_no = 0x80;
			pSt->Equip_item_id = 0;
		} else {
			pSt->Equip_item_no = pSt->Icursol_main;
			pSt->Equip_item_id = pG->SaveData.Item_work[pSt->Icursol_main].Id;
		}
	} else {
		switch (pSt->Sub_rtn3) {
		case 0:
			if ((item_id = pG->SaveData.Item_work[pSt->Icursol_main].Id) < 0x1e) {
				Mess_set(0xaf0010, 0xe400, 5, 0);
				pSt->Sub_rtn3 = 1;
				break;
			}
			item_id -= 35;
			switch (item_id) {
			case 0:
				pG->SaveData.Cure_cnt++;
				pSt->Add_life = pG->Player.Max_life;
			recover:
				pSt->Recover_type = 1;
				pSt->Sub_rtn3 = 4;
				break;
			case 3:
				pSt->Add_life = pG->Player.Max_life >> 2;
				goto recover;
			case 5:
				pSt->Add_life = 0;
				pG->Player.Poison_timer = 0;
				pSt->Recover_type = 2;
				pSt->Sub_rtn3 = 4;
				break;
			case 6:
				pSt->Add_life = pG->Player.Max_life >> 1;
				goto recover;
			case 8:
				pSt->Add_life = pG->Player.Max_life >> 2;
				goto recover_cure;
			case 7:
			case 9:
				pSt->Add_life = pG->Player.Max_life;
				goto recover;
			case 10:
				pSt->Add_life = pG->Player.Max_life >> 1;
				goto recover_cure;
			case 11:
				pSt->Add_life = pG->Player.Max_life;
			recover_cure:
				pG->Player.Poison_timer = 0;
				pSt->Recover_type = 3;
				pSt->Sub_rtn3 = 4;
				break;
			default:
				if (Flg_ck(G.Use_flg, pG->SaveData.Item_work[pSt->Icursol_main].Id)) {
					pSt->Sub_rtn3 = 3;
					break;
				} else {
					Mess_set(0xaf0010, 0xe400, 7, 0);
					pSt->Sub_rtn3 = 1;
				}
			}
			break;
		case 1:
			if ((Moji.Mess_flg & 0x80) == 0) {
				pSt->Sub_rtn1 = 4;
				pSt->Sub_rtn2 = 0;
			}
			break;
		case 2:
			Set_iwork(pSt->Icursol_main, 0, 0, 0);
			Pix_clear((pSt->Icursol_main >> 1) + pSt->Icursol_main);
			pSt->Sub_rtn2 = 1;
			pSt->Sub_rtn3 = 2;
			pSt->Sub_rtn5 = 0;
			pSt->Sub_rtn4 = 0;
			break;
		case 3:
			pG->SaveData.Use_id = pG->SaveData.Item_work[pSt->Icursol_main].Id;
			pSt->Sub_rtn0 = 0;
			break;
		case 4:
			if (pSt->Recover_type == 0) {
				pSt->Sub_rtn3 = 2;
				pG->Player.Status_flg &= 0xefff;
				pG->Player.Life += pSt->Add_life;
				if (pG->Player.Life >= pG->Player.Max_life) {
					pG->Player.Life = pG->Player.Max_life;
				}
			}
			break;
		}
	}
}

/* DS 0x8006b358 (St_com_mix) */
VOID St_com_mix(VOID)
{
	STATUS *pSt = &St;
	tagGLOBAL *pG = &G;
	register ULONG id_main;
	register ULONG id_sub;
	UCHAR tmp_c;
	LONG empty_cnt;
	ULONG idx_sub;
	ULONG tmp_v;
	/* mix_id is left unset on purpose: DS never initialises it (the decompile shows an unassigned callee-saved
	 * register) and cases 9 and 10 assign it only for the items 0x24 and 0x25 */
	UCHAR mix_id;
	register ULONG sum_num;
	ULONG old_cur;
	ULONG mv_idx;
	ULONG chg_idx;
	ULONG tmp_x;
	ULONG se_bits;
	ULONG pix_no;
	ULONG mix_rtn;

	id_main = pG->SaveData.Item_work[pSt->Icursol_main].Id;
	id_sub = pG->SaveData.Item_work[pSt->Icursol_sub].Id;
	sum_num = (ULONG)pG->SaveData.Item_work[pSt->Icursol_main].Num + (ULONG)pG->SaveData.Item_work[pSt->Icursol_sub].Num;
	pSt->Exit_flg = 0;
	switch (pSt->Sub_rtn3) {
	case 0:
		old_cur = pSt->Icursol_sub;
		if ((int)G.System_flg < 0) {
			if (((pG->Padd1 & 0x2000) != 0) && ((int)old_cur < (int)(pG->SaveData.Max_item_num - 1))) {
				if (pG->SaveData.Item_work[old_cur].Size == 1) {
					pSt->Icursol_sub++;
				}
				pSt->Icursol_sub++;
			}
			if (((pG->Padd1 & 0x8000) != 0) && (pSt->Icursol_sub != 0) && (pSt->Icursol_sub != 10)) {
				idx_sub = pSt->Icursol_sub;
				if (pG->SaveData.Item_work[idx_sub].Size == 2) {
					if (idx_sub == 1) {
						tmp_c = pSt->Icursol_sub + 1;
					} else {
						tmp_c = pSt->Icursol_sub - 1;
					}
					pSt->Icursol_sub = tmp_c;
				}
				pSt->Icursol_sub--;
			}
			if ((pG->Padd1 & 0x4000) != 0) {
				if ((int)pSt->Icursol_sub < (int)(pG->SaveData.Max_item_num - 2)) {
					pSt->Icursol_sub += 2;
				} else if (pSt->Icursol_sub == 10) {
					pSt->Icursol_sub = 1;
				}
			}
			if (((pG->Padd1 & 0x1000) != 0) && (pSt->Icursol_sub != 10)) {
				if (pSt->Icursol_sub < 2) {
					tmp_c = 10;
				} else {
					tmp_c = pSt->Icursol_sub - 2;
				}
				pSt->Icursol_sub = tmp_c;
			}
			if (old_cur != pSt->Icursol_sub) {
				Snd_se_stad(0x4040000, (VECTOR *)0);
			}
		}
		if ((pG->Key_trg & 0x1000) != 0) {
			mix_rtn = Check_item_mix();
			pSt->Sub_rtn3 = (UCHAR)mix_rtn;
			se_bits = 0x4070000;
			if ((mix_rtn & 0xff) != 0) {
				se_bits = 0x4060000;
			}
			Snd_se_stad(se_bits, (VECTOR *)0);
		} else if ((pG->Key_trg & 0x2000) != 0) {
			Snd_se_stad(0x4050000, (VECTOR *)0);
			pSt->Sub_rtn1 = 1;
			pSt->Sub_rtn2 = 0;
			pSt->Sub_rtn3 = 0;
		}
		St_disp_cursol1(pG->SaveData.Item_work[pSt->Icursol_sub].Size);
		St_disp_name(0x10, 0xaf, 2, pG->SaveData.Item_work[pSt->Icursol_sub].Id);
		break;
	case 1:
		if (pSt->Sub_rtn4++ < 10) {
			pSt->X0 += pSt->Add_cp_x0;
			pSt->Y0 += pSt->Add_cp_y0;
			pSt->X1 += pSt->Add_cp_x1;
			pSt->Y1 += pSt->Add_cp_y1;
			St_disp_cursol1(pG->SaveData.Item_work[pSt->Icursol_sub].Size);
		} else {
			if (pSt->Sub_rtn5 != 0) {
				pSt->Icursol_main = pSt->Icursol_sub;
			}
			pSt->Sub_rtn3++;
			pSt->Y1 = 0;
			pSt->X1 = 0;
			pSt->Y0 = 0;
			pSt->X0 = 0;
			pSt->Add_cp_y1 = 0;
			pSt->Add_cp_x1 = 0;
			pSt->Add_cp_y0 = 0;
			pSt->Add_cp_x0 = 0;
			pSt->Sub_rtn4 = 0;
			pSt->Sub_rtn5 = 0;
			return;
		}
		break;
	case 2:
		pSt->Sub_rtn4++;
		if (pSt->Sub_rtn4 < 4) {
			if (pSt->Sub_rtn5 == 0) {
				return;
			}
		} else {
			mv_idx = Search_item(0);
			if (mv_idx < 9) {
				empty_cnt = Search_item(1);
				tmp_v = mv_idx + 1;
				if ((int)mv_idx < (int)((ULONG)pG->SaveData.Max_item_num - empty_cnt)) {
					pix_no = (int)tmp_v / 2 + 1;
					tmp_x = pix_no + mv_idx;
					Pix_move(tmp_x, (int)mv_idx / 2 + mv_idx);
					pG->SaveData.Item_work[mv_idx].Id = pG->SaveData.Item_work[mv_idx + 1].Id;
					pG->SaveData.Item_work[mv_idx].Num = pG->SaveData.Item_work[mv_idx + 1].Num;
					pG->SaveData.Item_work[mv_idx].Size = pG->SaveData.Item_work[mv_idx + 1].Size;
					pSt->Sub_rtn4 = 0;
					if (pSt->Equip_item_no == tmp_v) {
						pSt->Equip_item_no--;
					}
					Pix_clear(tmp_x);
					Set_iwork(tmp_v, 0, 0, 0);
					if (pSt->Sub_rtn5 == 0) {
						return;
					}
				}
			}
		}
		pSt->Sub_rtn1 = 4;
		pSt->Sub_rtn5 = 0;
		pSt->Sub_rtn4 = 0;
		pSt->Sub_rtn3 = 0;
		pSt->Sub_rtn2 = 0;
		break;
	case 3:
		if (pSt->Sub_rtn4++ == 0) {
			Mess_set(0xaf0010, 0xe400, 2, 0);
		} else {
			if ((Moji.Mess_flg & 0x80) == 0) {
				pSt->Sub_rtn4 = 0;
				pSt->Sub_rtn3 = 0;
				pSt->Sub_rtn2 = 0;
				pSt->Sub_rtn1 = 0;
			}
		}
		break;
	case 4:
		Cd_read(MIX_PIX, (ULONG *)St_load_buf, 0, (UCHAR *)"MIX ITP");
		Pix_trans((pSt->Icursol_main >> 1) + pSt->Icursol_main, (ULONG *)((UCHAR *)St_load_buf + pSt->Mixed_pix_no * 0x4b0));
		pG->SaveData.Item_work[pSt->Icursol_main].Id = pSt->Mixed_id;
		pG->SaveData.Item_work[pSt->Icursol_main].Num = Item_data_tbl[pSt->Mixed_id].Item_max;
		if (pSt->Icursol_main == pSt->Equip_item_no) {
			pSt->Equip_item_id = pSt->Mixed_id;
		}
		if (pSt->Icursol_sub == pSt->Equip_item_no) {
			pSt->Equip_item_no = pSt->Icursol_main;
			pSt->Equip_item_id = pSt->Mixed_id;
		}
		Set_iwork(pSt->Icursol_sub, 0, 0, 0);
		Pix_clear((pSt->Icursol_sub >> 1) + pSt->Icursol_sub);
		pSt->Sub_rtn3 = 1;
		pSt->Sub_rtn5 = 0;
		pSt->Sub_rtn4 = 0;
		Check_cursol_distance(0);
		break;
	case 5:
		if ((pG->SaveData.Item_work[pSt->Icursol_main].Num == Item_data_tbl[id_main].Item_max) &&
			(pG->SaveData.Item_work[pSt->Icursol_main].Id < 0x14)) {
			pSt->Sub_rtn3 = 3;
			pSt->Sub_rtn4 = 0;
			break;
		} else if ((pG->SaveData.Item_work[pSt->Icursol_main].Id == 0x0f) && (pG->SaveData.Item_work[pSt->Icursol_main].Num == 0xff)) {
			pSt->Sub_rtn3 = 3;
			pSt->Sub_rtn4 = 0;
			break;
		}
		if (sum_num <= Item_data_tbl[id_main].Item_max) {
			Set_iwork_num(pSt->Icursol_main, sum_num);
			Set_iwork(pSt->Icursol_sub, 0, 0, 0);
			Pix_clear((pSt->Icursol_sub >> 1) + pSt->Icursol_sub);
		} else {
			Set_iwork_num(pSt->Icursol_main, Item_data_tbl[id_main].Item_max);
			pG->SaveData.Item_work[pSt->Icursol_sub].Num = sum_num - Item_data_tbl[id_main].Item_max;
		}
		pSt->Sub_rtn3 = 1;
		pSt->Sub_rtn5 = 0;
		pSt->Sub_rtn4 = 0;
		Check_cursol_distance(0);
		break;
	case 6:
		if ((pG->SaveData.Item_work[pSt->Icursol_sub].Num == Item_data_tbl[id_sub].Item_max) &&
			(pG->SaveData.Item_work[pSt->Icursol_sub].Id < 0x14)) {
			pSt->Sub_rtn3 = 3;
			pSt->Sub_rtn4 = 0;
			break;
		} else if ((pG->SaveData.Item_work[pSt->Icursol_sub].Id == 0x0f) && (pG->SaveData.Item_work[pSt->Icursol_sub].Num == 0xff)) {
			pSt->Sub_rtn3 = 3;
			pSt->Sub_rtn4 = 0;
			break;
		}
		if (sum_num <= Item_data_tbl[id_sub].Item_max) {
			Set_iwork_num(pSt->Icursol_sub, sum_num);
			Set_iwork(pSt->Icursol_main, 0, 0, 0);
			Pix_clear((pSt->Icursol_main >> 1) + pSt->Icursol_main);
		} else {
			Set_iwork_num(pSt->Icursol_sub, Item_data_tbl[id_sub].Item_max);
			pG->SaveData.Item_work[pSt->Icursol_main].Num = sum_num - Item_data_tbl[id_sub].Item_max;
		}
		pSt->Sub_rtn3 = 1;
		pSt->Sub_rtn4 = 0;
		pSt->Sub_rtn5 = 1;
		Check_cursol_distance(1);
		break;
	case 7:
		Cd_read(MIX_PIX, (ULONG *)St_load_buf, 0, (UCHAR *)"MIX ITP");
		mix_id = pG->SaveData.Item_work[pSt->Icursol_main].Id;
		pG->SaveData.Item_work[pSt->Icursol_main].Id = pG->SaveData.Item_work[pSt->Icursol_sub].Id - 15;
		if (pSt->Equip_item_no == pSt->Icursol_main) {
			pSt->Equip_item_id = pG->SaveData.Item_work[pSt->Equip_item_no].Id;
		}
		pG->SaveData.Item_work[pSt->Icursol_sub].Id = mix_id + 0x0f;
		mix_id = pG->SaveData.Item_work[pSt->Icursol_main].Num;
		pG->SaveData.Item_work[pSt->Icursol_main].Num = pG->SaveData.Item_work[pSt->Icursol_sub].Num;
		pG->SaveData.Item_work[pSt->Icursol_sub].Num = mix_id;
		chg_idx = pSt->Icursol_sub;
		if (pG->SaveData.Item_work[chg_idx].Num != 0) {
			Pix_trans((pSt->Icursol_sub >> 1) + chg_idx, (ULONG *)((UCHAR *)St_load_buf + pSt->Mixed_pix_no * 0x4b0));
		} else {
			Set_iwork(chg_idx, 0, 0, 0);
			Pix_clear((pSt->Icursol_sub >> 1) + pSt->Icursol_sub);
		}
		pSt->Sub_rtn3 = 1;
		pSt->Sub_rtn5 = 0;
		pSt->Sub_rtn4 = 0;
		Check_cursol_distance(0);
		break;
	case 8:
		Cd_read(MIX_PIX, (ULONG *)St_load_buf, 0, (UCHAR *)"MIX ITP");
		Pix_trans((pSt->Icursol_main >> 1) + pSt->Icursol_main, (ULONG *)((UCHAR *)St_load_buf + pSt->Mixed_pix_no * 0x4b0));
		mix_id = pG->SaveData.Item_work[pSt->Icursol_sub].Id;
		pG->SaveData.Item_work[pSt->Icursol_sub].Id = pG->SaveData.Item_work[pSt->Icursol_main].Id - 15;
		if (pSt->Equip_item_no == pSt->Icursol_sub) {
			pSt->Equip_item_id = pG->SaveData.Item_work[pSt->Equip_item_no].Id;
		}
		pG->SaveData.Item_work[pSt->Icursol_main].Id = mix_id + 0x0f;
		mix_id = pG->SaveData.Item_work[pSt->Icursol_main].Num;
		pG->SaveData.Item_work[pSt->Icursol_main].Num = pG->SaveData.Item_work[pSt->Icursol_sub].Num;
		pG->SaveData.Item_work[pSt->Icursol_sub].Num = mix_id;
		chg_idx = pSt->Icursol_main;
		if (pG->SaveData.Item_work[chg_idx].Num != 0) {
			Pix_trans((pSt->Icursol_main >> 1) + chg_idx, (ULONG *)((UCHAR *)St_load_buf + pSt->Mixed_pix_no * 0x4b0));
		} else {
			Set_iwork(chg_idx, 0, 0, 0);
			Pix_clear((pSt->Icursol_main >> 1) + pSt->Icursol_main);
		}
		pSt->Sub_rtn3 = 1;
		pSt->Sub_rtn5 = 0;
		pSt->Sub_rtn4 = 0;
		Check_cursol_distance(1);
		break;
	case 9:
		Cd_read(MIX_PIX, (ULONG *)St_load_buf, 0, (UCHAR *)"MIX ITP");
		if (pG->SaveData.Item_work[pSt->Icursol_sub].Id == 0x24) {
			mix_id = 0x19;
		}
		if (pG->SaveData.Item_work[pSt->Icursol_sub].Id == 0x25) {
			mix_id = 0x1a;
		}
		if (pG->SaveData.Item_work[pSt->Icursol_main].Num < 7) {
			pG->SaveData.Item_work[pSt->Icursol_main].Id = mix_id;
			Pix_trans((pSt->Icursol_main >> 1) + pSt->Icursol_main, (ULONG *)((UCHAR *)St_load_buf + pSt->Mixed_pix_no * 0x4b0));
			Set_iwork(pSt->Icursol_sub, 0, 0, 0);
			Pix_clear((pSt->Icursol_sub >> 1) + pSt->Icursol_sub);
		} else {
			pG->SaveData.Item_work[pSt->Icursol_main].Num -= 6;
			pG->SaveData.Item_work[pSt->Icursol_sub].Id = mix_id;
			pG->SaveData.Item_work[pSt->Icursol_sub].Num = 6;
			Pix_trans((pSt->Icursol_sub >> 1) + pSt->Icursol_sub, (ULONG *)((UCHAR *)St_load_buf + pSt->Mixed_pix_no * 0x4b0));
		}
		Check_cursol_distance(0);
		pSt->Sub_rtn3 = 1;
		pSt->Sub_rtn5 = 0;
		pSt->Sub_rtn4 = 0;
		break;
	case 10:
		Cd_read(MIX_PIX, (ULONG *)St_load_buf, 0, (UCHAR *)"MIX ITP");
		if (pG->SaveData.Item_work[pSt->Icursol_main].Id == 0x24) {
			mix_id = 0x19;
		}
		if (pG->SaveData.Item_work[pSt->Icursol_main].Id == 0x25) {
			mix_id = 0x1a;
		}
		if (pG->SaveData.Item_work[pSt->Icursol_sub].Num < 7) {
			pG->SaveData.Item_work[pSt->Icursol_sub].Id = mix_id;
			Pix_trans((pSt->Icursol_sub >> 1) + pSt->Icursol_sub, (ULONG *)((UCHAR *)St_load_buf + pSt->Mixed_pix_no * 0x4b0));
			Set_iwork(pSt->Icursol_main, 0, 0, 0);
			Pix_clear((pSt->Icursol_main >> 1) + pSt->Icursol_main);
		} else {
			pG->SaveData.Item_work[pSt->Icursol_sub].Num -= 6;
			pG->SaveData.Item_work[pSt->Icursol_main].Id = mix_id;
			pG->SaveData.Item_work[pSt->Icursol_main].Num = 6;
			Pix_trans((pSt->Icursol_main >> 1) + pSt->Icursol_main, (ULONG *)((UCHAR *)St_load_buf + pSt->Mixed_pix_no * 0x4b0));
		}
		Check_cursol_distance(0);
		pSt->Sub_rtn3 = 1;
		pSt->Sub_rtn5 = 0;
		pSt->Sub_rtn4 = 0;
		break;
	case 11:
		if (pSt->Sub_rtn4 == 0) {
			Mess_set(0xaf0010, 0xe400, 0xb, 0);
			pSt->Sub_rtn4++;
		} else if ((Moji.Mess_flg & 0x80) == 0) {
			if ((Moji.Mess_flg & 1) == 0) {
				pSt->Sub_rtn3 = 4;
			} else {
				pSt->Sub_rtn5 = 0;
				pSt->Sub_rtn4 = 0;
				pSt->Sub_rtn3 = 0;
			}
		}
		St_disp_cursol1(pG->SaveData.Item_work[pSt->Icursol_sub].Size);
		break;
	}
}

/* DS 0x8006c2b0 (St_com_inspect) */
VOID St_com_inspect(VOID)
{
	STATUS *pSt;
	ULONG item_id;
	ULONG mess_no;

	pSt = &St;
	item_id = G.SaveData.Item_work[St.Icursol_main].Id;
	St.Exit_flg = 0;
	mess_no = item_id + 0x10;
	switch (St.Sub_rtn3) {
	case 0:
		Cd.Fno = ITPS_ITP;
		Cd.Fsize = 0x3000;
		Cd.Fsector = (floc[ITPS_ITP].sec_high << 16) + floc[ITPS_ITP].sector;
		Cd.Fsector += G.SaveData.Item_work[pSt->Icursol_main].Id * 6;
		Cd.Fsum = Itp_check_sum[G.SaveData.Item_work[pSt->Icursol_main].Id];
		Cd_read(ITPS_ITP, (ULONG *)0x801A0000, 2, (UCHAR *)"ITP");
		*(USHORT *)&G.Ctpage = 0x817;
		Mapping_tim((ULONG *)0x801A0000);
		St_init_disp_frame(0);
		St_init_disp_itp(0);
		pSt->Frame_pos_y = 0x102;
		pSt->Sub_rtn3++;
		pSt->Sub_rtn4 = 0;
		/* falls through */
	case 1:
		pSt->Message_pos_x -= 12;
		/* falls through */
	case 2:
		if (++pSt->Sub_rtn4 >= 5) {
			pSt->Sub_rtn3++;
			pSt->Sub_rtn4 = 0;
		}
		pSt->Message_pos_x += 6;
		pSt->Message_pos_y += 8;
		pSt->Menu1_pos_x += 8;
		pSt->Sub_pos_x -= 6;
		break;
	case 3:
		if (++pSt->Sub_rtn4 >= 7) {
			pSt->Sub_rtn3++;
			pSt->Sub_rtn4 = 0;
		}
		pSt->Frame_pos_y -= 15;
		break;
	case 4:
		pSt->Frame_pos_y -= 15;
		pSt->Message_pos_x -= 12;
		/* falls through */
	case 5:
		if (++pSt->Sub_rtn4 >= 5) {
			pSt->Sub_rtn3++;
			pSt->Sub_rtn4 = 0;
		}
		pSt->Message_pos_x += 6;
		pSt->Message_pos_y -= 8;
		break;
	case 6:
		if (++pSt->Sub_rtn4 >= 9) {
			Mess_set(0xAF0010, 0xE400, mess_no, 0);
			pSt->Sub_rtn3++;
		}
		break;
	case 7:
		if (!(Moji.Mess_flg & 0x80)) {
			Snd_se_stad(0x04050000, 0);
			Flg_on(G.SaveData.Item_c_flg, Item_data_tbl[item_id].Item_attribute);
			pSt->Sub_rtn3 = 8;
			pSt->Sub_rtn4 = 0;
		}
		break;
	case 8:
		pSt->Message_pos_x -= 12;
		/* falls through */
	case 9:
		if (++pSt->Sub_rtn4 >= 5) {
			pSt->Sub_rtn3++;
			pSt->Sub_rtn4 = 0;
		}
		pSt->Message_pos_x += 6;
		pSt->Message_pos_y += 8;
		break;
	case 10:
		if (++pSt->Sub_rtn4 >= 7) {
			pSt->Sub_rtn3++;
			pSt->Sub_rtn4 = 0;
		}
		pSt->Frame_pos_y += 15;
		break;
	case 11:
		pSt->Frame_pos_y += 15;
		pSt->Message_pos_x -= 12;
		/* falls through */
	case 12:
		if (++pSt->Sub_rtn4 >= 5) {
			pSt->Sub_rtn3++;
			pSt->Sub_rtn4 = 0;
		}
		pSt->Message_pos_x += 6;
		pSt->Message_pos_y -= 8;
		pSt->Sub_pos_x += 6;
		break;
	case 13:
		pSt->Sub_rtn1 = pSt->Sub_rtn2 = pSt->Sub_rtn3 = 0;
		pSt->Sub_rtn4 = 0;
		break;
	}
	St_disp_itp(0);
	St_disp_frame(0);
}

/* DS 0x8006c6e4 (St_menu0_file) */
VOID St_menu0_file(VOID)
{
	static UCHAR add[12] = {1, 2, 4, 6, 8, 10, 16, 32, 48, 64, 96, 112};
	register MODEL_WORK *pOm;
	register GLOBAL *pG;
	register STATUS *pSt;
	register ULONG *pw;
	register ULONG page_max;
	register ULONG old_file;
	register ULONG i;
	register ULONG j;
	__complex__ unsigned long page_address;		/* retail: consumed second-upload address encoding */

	pG = &G;
	pSt = &St;
	pw = (ULONG *)St_tmd_c;

	St.Exit_flg = 0;

	switch (St.Sub_rtn1) {

	case 0:
		Cd_read(ST_FILE_TS, (ULONG *)St_load_buf, 0, (UCHAR *)"FILE TIM TM2");

		*(USHORT *)&G.Ctpage = 0x0917;
		Mapping_tim((ULONG *)St_load_buf);

		Memcpy((UCHAR *)0x8019c300, (St_load_buf + 0x4e20), 0x64c);
		Mapping_tmd(1, (ULONG *)0x8019c300, 0x17, 9);

		Memcpy((UCHAR *)0x8019c94c, (St_load_buf + 0x546c), 0x8c);
		Mapping_tmd(1, (ULONG *)0x8019c94c, 0x17, 9);

		i = 3;
		while (i) {
			i--;
			pOm = &St.Fmodel[i * 10];

			pOm->pTmd = (ULONG *)0x8019c30c;
			pOm->pTmd2 = (ULONG *)0x8019c328;
			pOm->Poly_rgb = 0x808080;

			pOm->Old_x = pOm->Pos_x = 0;
			pOm->Old_y = pOm->Pos_y = 0;
			pOm->Old_z = pOm->Pos_z = 0;

			pOm->Cdir_x = 0;
			pOm->Cdir_y = 0xc00;
			pOm->Cdir_z = 0;
			pOm->pSuper = (ULONG *)&GsIDMATRIX;
			*(MATRIX *)pOm->M = GsIDMATRIX;

			pw = (ULONG *)PresetObjectGT3_neo(pOm, pw, 0);

			pw = (ULONG *)PresetObjectGT4_neo(pOm, pw, 0);

			((int (*)())Texture_Move)(pOm, 0x17, 0, i + 0x1e9);

			j = 8;
			while (j) {
				j--;
				pOm = &St.Fmodel[i * 10 + j + 1];

				pOm->pTmd = (ULONG *)0x8019c958;
				pOm->pTmd2 = (ULONG *)0x8019c974;
				pOm->Poly_rgb = 0x808080;

				pOm->Cdir_x = pOm->Old_x = pOm->Pos_x = 0;
				pOm->Cdir_y = pOm->Old_y = pOm->Pos_y = 0;
				pOm->Cdir_z = pOm->Old_z = pOm->Pos_z = 0;

				pOm->pSuper = (ULONG *)St.Fmodel[i * 10].M;
				*(MATRIX *)pOm->M = GsIDMATRIX;

				pw = (ULONG *)PresetObjectGT3_neo(pOm, pw, 0);

				pw = (ULONG *)PresetObjectGT4_neo(pOm, pw, 0);
			}
		}

		St_init_disp_frame(1);
		St_init_disp_filesel();

		pSt->Frame_pos_y = 0x11e;
		pSt->F_move_x = 0x400;

		pSt->F_sel_book = 0;
		pSt->F_sel_file = 0;
		pSt->Goffset_add = 0;

		if (G.SaveData.File_tag_bk[pSt->F_sel_book * 8] != 0xff) {
			pSt->F_sel_file = 0;
		} else {
			move_file_tag(0);
		}

		pSt->Sub_rtn1 = 1;
		pSt->Sub_rtn2 = 0;

	case 1:
		if (pSt->Sub_rtn2++ >= 12) {
			pSt->Sub_rtn1 = 3;
			pSt->Sub_rtn2 = 0;
		}
		pSt->Message_pos_y += (pSt->Sub_rtn2 + 1) * 2;
		pSt->Frame_pos_y -= (pSt->Sub_rtn2 + 2) * 2;
		pSt->Sub_pos_x -= 6;
		St_disp_filesel();
		ST_Om_trans();
		break;
	case 2:
		if (pSt->Sub_rtn2++ >= 12) {
			pSt->Sub_rtn0 = 2;
			pSt->Sub_rtn1 = 0;
			pSt->Sub_rtn2 = 0;
		}
		pSt->Message_pos_y -= 14;
		pSt->Frame_pos_y += 13;
		pSt->Sub_pos_x += 6;
		St_disp_filesel();
		ST_Om_trans();
		break;
	case 3:
		if (G.System_flg & 0x80000000) {
			if (pG->Padd1 & 0x8000) {
				pSt->Sub_rtn1 = 4;
				Snd_se_stad(0x040a0000, (VECTOR *)0);
			}
			if (pG->Padd1 & 0x2000) {
				pSt->Sub_rtn1 = 5;
				Snd_se_stad(0x040a0000, (VECTOR *)0);
			}
		}
		if (pG->Key_trg & 0x1000 && G.SaveData.File_tag_bk[pSt->F_sel_book * 8] != 0xff) {
			pSt->F_page_no = 0;
			pSt->Sub_rtn1 = 6;
			Snd_se_stad(0x04060000, (VECTOR *)0);
		} else if (pG->Key_trg & 0x2000) {
			pSt->Sub_rtn1 = 2;
			Snd_se_stad(0x04050000, (VECTOR *)0);
		}
		St_disp_filesel();
		ST_Om_trans();
		break;
	case 4:
	case 5:
		if (pSt->Sub_rtn2++ >= 12) {
			if (pSt->Sub_rtn1 == 4) {
				pSt->F_sel_book--;
				if (pSt->F_sel_book < 0) pSt->F_sel_book = 2;
			} else {
				pSt->F_sel_book++;
				if (pSt->F_sel_book >= 3) pSt->F_sel_book = 0;
			}
			if (G.SaveData.File_tag_bk[pSt->F_sel_book * 8] != 0xff)
				pSt->F_sel_file = 0;
			else
				move_file_tag(0);
			pSt->F_move_x = 0x400;
			pSt->F_move_y = 0;
			pSt->Sub_rtn1 = 3;
			pSt->Sub_rtn2 = 0;
			pSt->Sub_rtn3 = 0;
			if (pG->Padd1 & 0x8000) {
				pSt->Sub_rtn1 = 4;
				Snd_se_stad(0x040a0000, (VECTOR *)0);
			}
			if (pG->Padd1 & 0x2000) {
				pSt->Sub_rtn1 = 5;
				Snd_se_stad(0x040a0000, (VECTOR *)0);
			}
		} else {
			if (pSt->Sub_rtn1 == 4)
				pSt->F_move_x -= pSt->Sub_rtn2 * 16;
			else
				pSt->F_move_x += pSt->Sub_rtn2 * 16;
		}
		St_disp_filesel();
		ST_Om_trans();
		break;
	case 6:
		if (pSt->Sub_rtn2++ >= 11) {
			pSt->Sub_rtn1 = 8;
			pSt->Sub_rtn2 = 0;
		} else
			pSt->Goffset_add += (SHORT)(pSt->Sub_rtn2 * 4 + 20);
		ST_Om_trans();
		break;
	case 7:
		if (pSt->Sub_rtn2++ >= 11) {
			pSt->Sub_rtn1 = 3;
			pSt->Sub_rtn2 = 0;
		} else
			pSt->Goffset_add -= (SHORT)(pSt->Sub_rtn2 * 4 + 20);
		ST_Om_trans();
		break;
	case 8:
	case 9:
		if (pSt->Sub_rtn2++ >= 11) {
			if (pSt->Sub_rtn1 == 8)
				pSt->Sub_rtn1 = 10;
			else
				pSt->Sub_rtn1 = 7;
			pSt->Sub_rtn2 = 0;
		}
		ST_Om_trans();
		break;
	case 10:
		old_file = pSt->F_sel_file;
		if (G.System_flg & 0x80000000) {
			if (pG->Padd1 & 0x1000) move_file_tag(1);
			if (pG->Padd1 & 0x4000) move_file_tag(0);
			if (old_file != pSt->F_sel_file)
				Snd_se_stad(0x04040000, (VECTOR *)0);
		}
		if (pG->Key_trg & 0x1000 && G.SaveData.File_tag_bk[pSt->F_sel_book * 8 + pSt->F_sel_file] != 0xff) {
			pSt->F_page_no = 0;
			pSt->Sub_rtn1 = 11;
			St_init_disp_file();
			pSt->Fread_char = 0;
			Task_execute(2, file_moji_load);
			Snd_se_stad(0x04060000, (VECTOR *)0);
		} else if (pG->Key_trg & 0x2000) {
			pSt->Sub_rtn1 = 9;
			Snd_se_stad(0x04050000, (VECTOR *)0);
		}
		St_disp_name(0x10, 0xcb, 2, G.SaveData.File_tag_bk[pSt->F_sel_book * 8 + pSt->F_sel_file] + 0x68);
		ST_Om_trans();
		break;
	case 11:
		if (pSt->Sub_rtn2++ >= 14) {
			if (Task_status(2)) {
				pSt->Sub_rtn2 = 14;
				break;
			}
			*(USHORT *)&G.Ctpage = 0x0917;
			Mapping_tim((ULONG *)St_load_buf);
			__real__ page_address = ((ULONG)&G.Ctpage + 0x10000UL) ^ (ULONG)pSt;
			*(USHORT *)((__real__ page_address ^ (ULONG)pSt) - 0x10000UL) = 0x0A17;
			Mapping_tim((ULONG *)St_load_buf2);
			pSt->Sub_rtn1 = 16;
			pSt->Sub_rtn2 = 0;
			pSt->File_pos_x = 0x138;
			Snd_se_stad(0x04080000, (VECTOR *)0);
			Bg_set_mode(2, 0);
			break;
		} else {
			pSt->Frame_pos_y += 0x16;
			pSt->Status_pos_x -= 0x16;
			pSt->Menu0_pos_y -= 0x13;
			pSt->Itemlist_pos_x += 0x15;
			pSt->Message_pos_y += 0x15;
		}
		ST_Om_trans();
		break;
	case 12:
RTN_8:
		if (pSt->Sub_rtn2++ >= 13) {
			Bg_set_mode(2, 0x200808);
			pSt->Sub_rtn1 = 10;
			pSt->Sub_rtn2 = 0;
			pSt->Frame_pos_y -= 0x16;
			pSt->Status_pos_x += 0x16;
			pSt->Menu0_pos_y += 0x13;
			pSt->Itemlist_pos_x -= 0x15;
			pSt->Message_pos_y -= 0x15;
		} else {
			pSt->Frame_pos_y -= 0x16;
			pSt->Status_pos_x += 0x16;
			pSt->Menu0_pos_y += 0x13;
			pSt->Itemlist_pos_x -= 0x15;
			pSt->Message_pos_y -= 0x15;
		}
		ST_Om_trans();
		break;
	case 13:
		page_max = File_data[(UINT)G.SaveData.File_tag_bk[St.F_sel_book * 8 + St.F_sel_file]].Page_max;
		if (pSt->blink_sw0) {
			if (pSt->blink_timer0 < 10) pSt->blink_sw0 = 0;
			pSt->blink_timer0 -= 2;
		} else {
			if (pSt->blink_timer0 >= 0x33) pSt->blink_sw0 = 1;
			pSt->blink_timer0 += 2;
		}
		if (pG->Key_trg & 0x2000) {
			Cd_read(ST_FILE_TS, (ULONG *)St_load_buf, 0, (UCHAR *)"FILE TIM TM2");
			*(USHORT *)&G.Ctpage = 0x0917;
			Mapping_tim((ULONG *)St_load_buf);
			pSt->Sub_rtn1 = 12;
			Snd_se_stad(0x04050000, (VECTOR *)0);
			goto RTN_8;
		}
		if (G.System_flg & 0x80000000) {
			if (pG->Padd1 & 0xa000) do {
				if (pG->Padd1 & 0x2000) {
					if (pSt->F_page_no < page_max) {
						pSt->F_page_no++;
						pSt->Sub_rtn1 = 15;
						goto file_page_load;	/* shared page-load tail */
					}
					{
						pSt->Sub_rtn1 = 14;
						Snd_se_stad(0x04040000, (VECTOR *)0);
					}
				}
				if (pG->Padd1 & 0x8000 && pSt->F_page_no) {
					pSt->F_page_no--;
					pSt->Sub_rtn1 = 17;
file_page_load:
					switch (0) default: Snd_se_stad(0x04080000, (VECTOR *)0);
					pSt->Fread_char = 1;
					Task_execute(2, file_moji_load);
				}
			} while (0);
		}
		St_disp_file();
		break;
	case 14:
		if (pG->Key_trg & 0x3000) {
			Cd_read(ST_FILE_TS, (ULONG *)St_load_buf, 0, (UCHAR *)"FILE TIM TM2");
			*(USHORT *)&G.Ctpage = 0x0917;
			Mapping_tim((ULONG *)St_load_buf);
			pSt->Sub_rtn1 = 12;
			Snd_se_stad(0x04060000, (VECTOR *)0);
			goto RTN_8;
		}
		if (G.System_flg & 0x80000000 && pG->Padd1 & 0x8000) {
			pSt->Sub_rtn1 = 13;
			pSt->blink_sw0 = 0;
			pSt->blink_timer0 = 2;
		}
		St_disp_file();
		break;
	case 15:
	case 16:
		if (pSt->Sub_rtn2++ >= 11) {
			if (pSt->Sub_rtn1 == 15) {
				{
					if (Task_status(2)) { pSt->Sub_rtn2 = 14; goto W_EXIT; }
				}
				*(USHORT *)&G.Ctpage = 0x0A17;
				Mapping_tim((ULONG *)St_load_buf);
				pSt->File_pos_x = 0x138;
				pSt->Sub_rtn1 = 16;
			} else
				pSt->Sub_rtn1 = 13;
			pSt->Sub_rtn2 = 0;
			pSt->blink_sw0 = 0;
			pSt->blink_timer0 = 2;
		} else {
			if (pSt->Sub_rtn1 == 15)
				pSt->File_pos_x -= add[pSt->Sub_rtn2];
			else
				pSt->File_pos_x -= add[11 - pSt->Sub_rtn2];
		}
		St_disp_file();
		break;
	case 17:
	case 18:
		if (pSt->Sub_rtn2++ >= 11) {
			if (pSt->Sub_rtn1 == 17) {
				{
					if (Task_status(2)) { pSt->Sub_rtn2 = 14; goto W_EXIT; }
				}
				*(USHORT *)&G.Ctpage = 0x0A17;
				Mapping_tim((ULONG *)St_load_buf);
				pSt->File_pos_x = -0x106;
				pSt->Sub_rtn1 = 18;
			} else
				pSt->Sub_rtn1 = 13;
			pSt->Sub_rtn2 = 0;
			pSt->blink_sw0 = 0;
			pSt->blink_timer0 = 2;
		} else {
			if (pSt->Sub_rtn1 == 17)
				pSt->File_pos_x += add[pSt->Sub_rtn2];
			else
				pSt->File_pos_x += add[11 - pSt->Sub_rtn2];
		}
W_EXIT:
		St_disp_file();
	}
	St_disp_frame(1);
}

/* DS 0x8006d444 (file_moji_load) */
/* STRICT */
VOID file_moji_load(VOID)
{
	static UCHAR File_offset[25] = {0x00, 0x07, 0x0e, 0x11, 0x15, 0x20, 0x2b, 0x36, 0x3e, 0x44, 0x4c, 0x4f, 0x53, 0x58, 0x5c, 0x61, 0x6b, 0x73, 0x7e, 0x85, 0x88, 0x90, 0x97, 0x9d, 0xae};
	ULONG tmp;
	ULONG idx;

	tmp = (UINT)File_offset[G.SaveData.File_tag_bk[St.F_sel_book * 8 + (int)St.F_sel_file]];
	if (St.Fread_char != 0) {
		idx = tmp + 1;
		tmp = idx + (UINT)St.F_page_no;
	}
	Cd.Fno = FILES_TIM;
	Cd.Fsector = (ULONG)floc[FILES_TIM].sec_high * 0x10000 + (ULONG)floc[FILES_TIM].sector;
	Cd.Fsize = fits_floc[tmp].size;
	Cd.Fsum = fits_floc[tmp].sum;
	Cd.Fsector += (ULONG)fits_floc[tmp].sec_high * 0x10000 + (ULONG)fits_floc[tmp].sector;
	Cd_read(FILES_TIM, (ULONG *)St_load_buf, 3, (UCHAR *)"FILE ETC");
	Task_exit();
}

/* DS rebuilds the File_tag_bk address and the 0xff constant on every pass of the two file-search loops (no hoisting), the
   shape cc1psx produces for a backward goto and not for a do/while. */
/* DS 0x8006d550 (move_file_tag) */
/* STRICT */
VOID move_file_tag(register ULONG type)
{
	register STATUS *pSt = &St;
	ULONG i;
	ULONG cnt;
	ULONG base;

	i = 8;
	cnt = 0;
	base = St.F_sel_book * 8;
	do {
		i--;
		if (G.SaveData.File_tag_bk[base + i] != 0xff) {
			cnt++;
		}
	} while (i != 0);
	if (cnt != 0) {
		if (type != 0) {
prev_file:
			pSt->F_sel_file--;
			if (pSt->F_sel_file < 0) {
				pSt->F_sel_file = 7;
			}
			if (G.SaveData.File_tag_bk[base + pSt->F_sel_file] == 0xff) {
				goto prev_file;
			}
		} else {
next_file:
			pSt->F_sel_file++;
			if (pSt->F_sel_file > 7) {
				pSt->F_sel_file = 0;
			}
			if (G.SaveData.File_tag_bk[base + pSt->F_sel_file] == 0xff) {
				goto next_file;
			}
		}
	}
}

/* DS 0x800a9aec (map_up_floor) */
UCHAR map_up_floor[24] = {
	0x00, 0x00, 0x03, 0x04, 0x00, 0x02, 0x00, 0x00, 0x07, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0d, 0x0e,
	0x0f, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};

/* The 24 down-floor links, then (from DS 0x800a9b1c) the 14 eight-byte door records that
 * St_init_map_floor and St_disp_map_floor read through map_down_floor + tbl_ofs (St_map_tbl_start / St_map_tbl_end walk the
 * Flag bytes). Record = { Key_flg, Map_no, Flag (0x40 / 0x80 select the scenario), Tex, X (16-bit LE), Y (16-bit LE) }; the
 * field meanings come from how the two functions use the bytes. The code reaches the records only at constant offsets from this
 * table (Map_char_tbl follows at 0x800a9b8c), so they are kept in this one 136-byte array. */
/* DS 0x800a9b04 (map_down_floor) */
UCHAR map_down_floor[136] = {
	0x00, 0x00, 0x05, 0x02, 0x03, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0e, 0x0f, 0x10,
	0x11, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x04, 0x02, 0x03, 0x01, 0xf4, 0x00, 0x87, 0x00,
	0x13, 0x02, 0x02, 0x01, 0xf4, 0x00, 0x5b, 0x00,
	0x0c, 0x02, 0x02, 0x00, 0xd3, 0x00, 0x7a, 0x00,
	0x0d, 0x02, 0x01, 0x00, 0xc9, 0x00, 0x52, 0x00,
	0x08, 0x02, 0x01, 0x00, 0x65, 0x00, 0x6c, 0x00,
	0x05, 0x02, 0x00, 0x00, 0x37, 0x00, 0x8c, 0x00,
	0x09, 0x03, 0x80, 0x00, 0x40, 0x00, 0x9f, 0x00,
	0x0e, 0x05, 0x02, 0x01, 0xf7, 0x00, 0x89, 0x00,
	0x0e, 0x05, 0x02, 0x01, 0xf9, 0x00, 0x89, 0x00,
	0x16, 0x0d, 0x01, 0x00, 0xb0, 0x00, 0x7b, 0x00,
	0x16, 0x0d, 0x01, 0x00, 0xb0, 0x00, 0x7d, 0x00,
	0x18, 0x10, 0x42, 0x00, 0x94, 0x00, 0x35, 0x00,
	0x15, 0x10, 0x00, 0x01, 0xcb, 0x00, 0xac, 0x00,
	0x17, 0x11, 0x00, 0x00, 0x47, 0x00, 0x3c, 0x00
};

/* DS 0x800a9b8c */
static UCHAR Map_char_tbl[2][4] = {{0x00, 0x00, 0x60, 0x20}, {0x60, 0x00, 0x20, 0x30}};

/* Map page of the top-level menu. Sub_rtn1 is the page step. Step 0 finds the map for the current stage and
 * room (Check_map_no), loads its image (MAPS_PIX) into St_load_buf and moves on to step 1. */
/* DS 0x8006d650 (St_menu0_map) */
/* STRICT */
VOID St_menu0_map(VOID)
{
	UCHAR old_map;
	USHORT file_no;
	ULONG chk;
	RECT rect;
	/* DS keeps St and G in registers (s0, s1) here; pG serves only Padd1 and Key_trg, the other G members are absolute */
	STATUS *pSt = &St;
	GLOBAL *pG = &G;

	pSt->Exit_flg = 0;
	switch (pSt->Sub_rtn1) {
	case 0:
		chk = Check_map_no(G.SaveData.Stage_no, G.SaveData.Room_no);
		pSt->Map_no = (UCHAR)chk;
		file_no = Map_info[chk & 0xff].File_no;
		Cd.Fno = MAPS_PIX;
		/* DS stores the floc base sector first, then adds the maps_floc sector (two stores) */
		Cd.Fsector = (ULONG)floc[MAPS_PIX].sec_high * 0x10000 + (ULONG)floc[MAPS_PIX].sector;
		Cd.Fsize = maps_floc[file_no].size;
		Cd.Fsum = maps_floc[file_no].sum;
		Cd.Fsector += (ULONG)maps_floc[file_no].sec_high * 0x10000 + (ULONG)maps_floc[file_no].sector;
		Cd_read(MAPS_PIX, (ULONG *)St_load_buf, 2, (UCHAR *)"MAP FILE");
		rect.x = 0x1c0;
		rect.y = 0x100;
		rect.w = 0x40;
		rect.h = 0x100;
		LoadImage(&rect, (ULONG *)St_load_buf);
		DrawSync(0);
		pSt->Sub_rtn1 = 1;
		pSt->Sub_rtn2 = 0;
		pSt->Map_offset_x = 0;
		pSt->Map_offset_y = 0;
		St_init_disp_map();
		break;
	case 1:
		if (0xc < pSt->Sub_rtn2++) {
			pSt->Sub_rtn1 = 3;
			pSt->Sub_rtn2 = 0;
			Snd_se_stad(0x4090000, (VECTOR *)0);
		}
		pSt->Status_pos_x -= 0x16;
		pSt->Menu0_pos_y -= 0x13;
		pSt->Itemlist_pos_x += 0x15;
		pSt->Message_pos_y += 0x15;
		break;
	case 2:
		if (0xc < pSt->Sub_rtn2++) {
			pSt->Sub_rtn0 = 2;
			pSt->Sub_rtn1 = 0;
			pSt->Sub_rtn2 = 0;
		}
		pSt->Status_pos_x += 0x16;
		pSt->Menu0_pos_y += 0x13;
		pSt->Itemlist_pos_x -= 0x15;
		pSt->Message_pos_y -= 0x15;
		break;
	case 3:
		old_map = pSt->Map_no;
		if (pSt->blink_sw0 != 0) {
			if (pSt->blink_timer0 < 10) {
				pSt->blink_sw0 = 0;
			}
			pSt->blink_timer0 -= 2;
		} else {
			if (0x50 < pSt->blink_timer0) {
				pSt->blink_sw0 = 1;
			}
			pSt->blink_timer0 += 2;
		}
		if (((int)G.System_flg < 0) && (1 < pSt->Map_no)) {
			if (((pG->Padd1 & 0x1000) != 0) && (1 < map_up_floor[pSt->Map_no]) && (Flg_ck(&G.SaveData.Map_o_flg, map_up_floor[pSt->Map_no]) != 0)) {
				pSt->Map_no = map_up_floor[pSt->Map_no];
			}
			if (((pG->Padd1 & 0x4000) != 0) && (1 < map_down_floor[pSt->Map_no]) && (Flg_ck(&G.SaveData.Map_o_flg, map_down_floor[pSt->Map_no]) != 0)) {
				pSt->Map_no = map_down_floor[pSt->Map_no];
			}
			if (old_map != pSt->Map_no) {
				pSt->Sub_rtn1 = 4;
				Snd_se_stad(0x4040000, (VECTOR *)0);
			}
		}
		if ((pG->Key_trg & 0x2000) != 0) {
			pSt->Sub_rtn1 = 2;
			Snd_se_stad(0x4050000, (VECTOR *)0);
		}
		if (pSt->Sub_rtn1 == 3) {
			St_disp_map();
		}
		break;
	case 4:
		file_no = Map_info[pSt->Map_no].File_no;
		Cd.Fno = MAPS_PIX;
		Cd.Fsector = (ULONG)floc[MAPS_PIX].sec_high * 0x10000 + (ULONG)floc[MAPS_PIX].sector;
		Cd.Fsize = maps_floc[file_no].size;
		Cd.Fsum = maps_floc[file_no].sum;
		Cd.Fsector += (ULONG)maps_floc[file_no].sec_high * 0x10000 + (ULONG)maps_floc[file_no].sector;
		Cd_read(MAPS_PIX, (ULONG *)St_load_buf, 2, (UCHAR *)"MAP FILE");
		rect.x = 0x1c0;
		rect.y = 0x100;
		rect.w = 0x40;
		rect.h = 0x100;
		LoadImage(&rect, (ULONG *)St_load_buf);
		DrawSync(0);
		St_init_disp_map();
		pSt->blink_timer0 = 2;
		pSt->blink_sw0 = 0;
		pSt->Sub_rtn1 = 3;
		break;
	}
	St_disp_wall();
}

/* DS 0x8006db44 (St_init_map_floor) */
/* STRICT */
VOID St_init_map_floor(VOID)
{
	SPRT *sp;
	UCHAR *pMapTbl;
	int tbl_ofs;
	int col_cnt;
	UCHAR map_bits;
	SHORT sz;
	register UCHAR ccode;
	register UCHAR grey;
	register UCHAR tex_v;

	sp = (SPRT *)St_sprt_a;
	/* the sprite code, grey level and texture row are loop constants kept in registers, loaded before the walkers are set up (DS) */
	ccode = 0x64;
	grey = 0x80;
	tex_v = 0xf8;
	/* both walkers step down by 8 at the top of the pass: the first pass reads map_down_floor + 0x82 (St_map_tbl_start) with
	 * tbl_ofs 0x68, the last pass map_down_floor + 0x1a (St_map_tbl_end) */
	pMapTbl = (UCHAR *)(map_down_floor + 0x8a);
	tbl_ofs = 0x70;
	do {
		pMapTbl -= 8;
		tbl_ofs -= 8;
		col_cnt = 2;
		do {
			setlen(sp, 4);
			setcode(sp, ccode);
			sp->r0 = grey;
			sp->g0 = grey;
			sp->b0 = grey;
			if (map_down_floor[tbl_ofs + 0x1b] != 0) {
				do { map_bits = *pMapTbl; } while (0);
				do { sp->v0 = tex_v; } while (0);
				sp->u0 = (map_bits & 3) << 3;
			} else {
				map_bits = *pMapTbl;
				sp->v0 = tex_v;
				sp->u0 = (map_bits & 3) * 8 + 0x20;
			}
			sp->x0 = *(SHORT *)(map_down_floor + tbl_ofs + 0x1c);
			sp->y0 = *(SHORT *)(map_down_floor + tbl_ofs + 0x1e);
			/* DS loads the size 8 inside the loop; the empty asm after the stores sets sz a second time so the load is not treated as loop invariant */
			sz = 8;
			sp->w = sz;
			sp->h = sz;
			asm("" : "=r" (sz) : "0" (sz));
			sp->clut = GetClut(0x100, 0x1fc);
			sp++;
			col_cnt--;
		} while (col_cnt != 0);
	} while (pMapTbl != (UCHAR *)St_map_tbl_end);
	SetDrawMode((DR_MODE *)&St.Dmode[0x13][0], 0, 0, 0x17, (RECT *)0);
	SetDrawMode((DR_MODE *)&St.Dmode[0x13][1], 0, 0, 0x17, (RECT *)0);
}

/* DS 0x8006dcc0 (St_disp_map_floor) */
/* STRICT */
VOID St_disp_map_floor(VOID)
{
	SPRT *sp;
	ULONG *ot;
	ULONG rem_cnt;
	ULONG idx;

	ot = G.Ot0[G.Cbuf_id] + 4;
	sp = (SPRT *)St_sprt_a;
	rem_cnt = 0xe;
	if (G.Cbuf_id != 0) {
		sp++;
	}
	do {
		rem_cnt--;
		if (St.blink_sw0 != 0) {
			setRGB0(sp, 0x80, 0x80, 0x80);
		} else {
			setRGB0(sp, 0x50, 0x50, 0x50);
		}
		if (Flg_ck(&G.SaveData.Map_i_flg, St.Map_no) != 0) {
			idx = rem_cnt * 8;
			if ((map_down_floor[idx + 0x19] == St.Map_no) && (Flg_ck(G.SaveData.Key_flg, map_down_floor[idx + 0x18]) == 0)) {
				if ((G.Status_flg & STAT_SCENARIO_B) == 0) {
					if ((map_down_floor[idx + 0x1a] & 0x40) == 0) {
						AddPrim(ot, (ULONG *)sp);
					}
				} else {
					if (((int)G.Status_flg < 0) && ((map_down_floor[idx + 0x1a] & 0x40) != 0)) {
						goto next_row;
					}
					if ((map_down_floor[idx + 0x1a] & 0x80) == 0) {
						AddPrim(ot, (ULONG *)sp);
					}
				}
			}
		}
next_row:
		sp += 2;
	} while (rem_cnt != 0);
	AddPrim(ot, (ULONG *)&St.Dmode[0x13][G.Cbuf_id]);
}

/* DS 0x8006dea0 (St_init_disp_map) */
/* STRICT */
VOID St_init_disp_map(VOID)
{
	SPRT *sp;
	ULONG i;
	ULONG j;
	ULONG n;
	ULONG no;
	MAP_DATA *pRoomTbl;
	ULONG room_cnt;

	no = St.Map_no;
	sp = (SPRT *)0x8019d000;	/* DS 0x8019d000 (St_sprt_b), addressed by constant */
	j = 2;
	do {
		setSprt(sp);
		setSemiTrans(sp, 1);
		sp->r0 = 0x80;
		sp->g0 = 0x80;
		sp->b0 = 0x80;
		sp->u0 = 0;
		sp->v0 = 0;
		sp->w = 0x0c;
		sp->h = 0x0c;
		sp->clut = GetClut(0x100, 0x1ec);
		do { j--; } while (0); 
		sp++;
	} while (j != 0);
	do { n = 2; } while (0); 
	do {
		n--;
		j = 2;
		do {
			setSprt(sp);
			setSemiTrans(sp, 1);
			sp->r0 = 0x80;
			sp->g0 = 0x80;
			sp->b0 = 0x80;
			sp->u0 = n * 0x0e;
			sp->v0 = 0x0c;
			sp->w = 0x0e;
			sp->h = 0x0c;
			sp->clut = GetClut(0x100, 0x1ec);
			sp++;
			j--;
		} while (j != 0);
	} while (n != 0);
	i = 2;
	do {
		i--;
		j = 2;
		do {
			setSprt(sp);
			setSemiTrans(sp, 1);
			sp->r0 = 0x80;
			sp->g0 = 0x80;
			sp->b0 = 0x80;
			sp->u0 = Map_char_tbl[i][0];
			sp->v0 = Map_char_tbl[i][1];
			sp->w = Map_char_tbl[i][2];
			sp->h = Map_char_tbl[i][3];
			sp->clut = GetClut(0x100, 0x1f1);
			sp++;
			j--;
		} while (j != 0);
	} while (i != 0);
	room_cnt = Map_info[no].Room_num;
	pRoomTbl = Map_info[no].pMap_data;
	do {
		room_cnt--;
		j = 2;
		do {
			setSprt(sp);
			setSemiTrans(sp, 1);
			sp->r0 = 0x80;
			sp->g0 = 0x80;
			sp->b0 = 0x80;
			sp->u0 = pRoomTbl[room_cnt].U;
			sp->v0 = pRoomTbl[room_cnt].V;
			sp->w = (USHORT)pRoomTbl[room_cnt].W;
			sp->h = (USHORT)pRoomTbl[room_cnt].H;
			sp->clut = GetClut(0x100, 0x1f2);
			sp++;
			j--;
		} while (j != 0);
	} while (room_cnt != 0);
	St_init_map_floor();
}

/* Draws the map page: the player marker, the two floor-change lines (map pages 2 and up), two page sprites behind a draw-mode
 * packet, then one sprite per room of the current map. All sprites come from one pool walked with the single pointer "sp"
 * (0x28 bytes per entry); the room loop decrements "i" first and indexes pMap[i], so one running pointer serves the room table. */
/* DS 0x8006e120 (St_disp_map) */
VOID St_disp_map(VOID)
{
	register SPRT *sp;
	register ULONG *pOt;
	register STATUS *pSt;
	register MAP_DATA *pMap_data;
	ULONG now_room;
	ULONG now_map;
	register ULONG col;
	register ULONG i;

	sp = (SPRT *)0x8019d000;	/* DS 0x8019d000 (St_sprt_b), addressed by constant */
	pOt = G.Ot0[G.Cbuf_id] + 5;
	pSt = &St;
	now_map = Check_map_no(G.SaveData.Stage_no, G.SaveData.Room_no);
	if (G.Cbuf_id) sp++;
	now_room = Check_room_no(St.Map_no, G.SaveData.Room_no);
	pMap_data = Map_info[St.Map_no].pMap_data;
	if (St.Map_no == now_map) {
		St.Map_pos_x = (G.Player.Pos_x + 28000) / 450;
		St.Map_pos_y = -((G.Player.Pos_z + 28000) / 450);
		St.Map_pos_x += St.Map_offset_x;
		St.Map_pos_y += St.Map_offset_y;
		i = ((G.Player.Cdir_y + 0x100) >> 9) & 7;
		setUV0(sp, i * 12, 0);
		i = St.blink_timer0 + 0x28;
		setRGB0(sp, i, i, i);
		setXY0(sp, St.Map_pos_x + pMap_data[now_room].B_pos_x, St.Map_pos_y + pMap_data[now_room].B_pos_y);
		AddPrim(pOt, sp);
	}
	sp += 2;
	if (pSt->Map_no >= 2) {
		i = 2;
		while (i) {
			i--;
			setXY0(sp, 0x98, i * 194 + 20);
			if (pSt->blink_sw0)
				setRGB0(sp, 0x40, 0x40, 0x40);
			else
				setRGB0(sp, 0x80, 0x80, 0x80);
			if (i) {
				if (map_down_floor[pSt->Map_no] >= 2) {
					if (Flg_ck(&G.SaveData.Map_o_flg, map_down_floor[pSt->Map_no]))
						do { AddPrim(pOt, sp); } while (0);
				}
			} else {
				if (map_up_floor[pSt->Map_no] >= 2) {
					if (Flg_ck(&G.SaveData.Map_o_flg, map_up_floor[pSt->Map_no]))
						do { AddPrim(pOt, sp); } while (0);
				}
			}
			sp += 2;
		}
	} else
		sp += 4;
	AddPrim(pOt, &St.Dmode[23][G.Cbuf_id]);
	i = 2;
	while (i) {
		i--;
		setXY0(sp, i * 240 + 10, i * 5 + 16);
		AddPrim(pOt, sp);
		sp += 2;
	}
	i = Map_info[pSt->Map_no].Room_num;
	do {
		i--;
		setXY0(sp, pMap_data[i].C_pos_x + pSt->Map_offset_x, pMap_data[i].C_pos_y + pSt->Map_offset_y);
		if (pSt->Map_no == 2 && i == 14) {
			if (G.SaveData.Room_no == 14) {
				if (Flg_ck(&G.SaveData.Map_c_flg[1], 8)) {
					if (Flg_ck(&G.SaveData.Map_c_flg[1], 0xC)) {
						col = 0x1FA;
						setUV0(sp, pMap_data[14].U, 0x50);
					} else {
						col = 0x1FE;
						setUV0(sp, pMap_data[14].U, 0x98);
					}
				}
				if (Flg_ck(&G.SaveData.Map_c_flg[1], 9)) {
					if (Flg_ck(&G.SaveData.Map_c_flg[1], 0xB)) {
						col = 0x1FA;
						setUV0(sp, pMap_data[i].U, 0x98);
					} else {
						col = 0x1FE;
						setUV0(sp, pMap_data[i].U, 0x50);
					}
				}
			} else {
				if (!Flg_ck(G.SaveData.Map_flg, 0x2C) && !Flg_ck(&G.SaveData.Map_i_flg, Map_info[pSt->Map_no].Map)) goto next;
				if (Flg_ck(&G.SaveData.Map_c_flg[1], 0xB)) {
					setUV0(sp, pMap_data[14].U, 0x98);
					if (Flg_ck(&G.SaveData.Map_c_flg[1], 0xC)) col = 0x1F5; else col = 0x1FD;
				} else {
					setUV0(sp, pMap_data[14].U, 0x50);
					if (Flg_ck(&G.SaveData.Map_c_flg[1], 0xC)) col = 0x1FD; else col = 0x1F2;
				}
			}
			goto put;
		}
		if (Flg_ck(&G.SaveData.Map_c_flg[1], pMap_data[i].Change_flag))
			col = 0x1FA;
		else col = 0x1F5;
		if (pSt->Map_no == now_map)
			if (i == now_room)
				col++;
		if (Flg_ck(&G.SaveData.Map_i_flg, Map_info[pSt->Map_no].Map)) {
			if (Flg_ck(G.SaveData.Map_flg, pMap_data[i].Map_flg) == 0) {
				{
					register ULONG tmp;
					if (G.Player.Id & 1)
						tmp = pMap_data[i].Pl1_flg;
					else
						tmp = pMap_data[i].Pl0_flg;
					if (tmp & 1 && !(G.Status_flg & STAT_SCENARIO_B)) goto next;
					if (tmp & 2 && G.Status_flg & STAT_SCENARIO_B) goto next;
					if (Flg_ck(&G.SaveData.Map_c_flg[1], pMap_data[i].Change_flag))
						col = 0x1F7; else col = 0x1F2;
				}
			}
		}
		else if (Flg_ck(G.SaveData.Map_flg, pMap_data[i].Map_flg) == 0) goto next;
put:
		sp->clut = GetClut(0x100, col);
		do { do { AddPrim(pOt, sp); } while (0); } while (0);
next:
		sp += 2;
	} while (i);
	AddPrim(pOt, &St.Dmode[22][G.Cbuf_id]);
	if (!(G.Status_flg & STAT_SPECIAL_RUN)) St_disp_map_floor();
}

/* Map page number of room "room" in stage "stage"; stages above 6 return 0.
 * DS keeps one "return 5" block, placed at the end of case 1; both "return 5" exits of case 2 branch to it. */
/* DS 0x8006e7f0 (Check_map_no) */
ULONG Check_map_no(register ULONG stage, register ULONG room)
{
	/* DS reads the player floor once on entry and keeps it in a register for stages 0, 3 and 5 */
	ULONG floor_no = G.Player.nFloor;

	switch (stage) {
	case 0:
		if ((room == 0x11) || (room == 0x17) || ((room == 0x12) && (floor_no == 3))) {
			return 4;
		}
		if (room < 4) {
			return 0;
		}
		if (room < 8) {
			return 1;
		}
		if (room < 0x16) {
			return 3;
		}
		if (room == 0x16) {
			if (floor_no == 4) {
				return 3;
			}
			return 2;
		}
		return 0;
	case 1:
		if (room == 0x1b) {
			return 3;
		}
		if (room >= 0x11) {
			return 5;
		}
		return 2;
	case 2:
		if ((room < 2) || (room == 8)) {
			return 5;
		}
		return 6;
	case 3:
		if ((room == 0) && (floor_no > 3)) {
			return 7;
		}
		if ((room == 1) && (floor_no > 3)) {
			return 7;
		}
		if ((room == 3) && (floor_no > 3)) {
			return 7;
		}
		if ((room == 0xb) || (room == 2) || (room == 9)) {
			return 7;
		}
		return 8;
	case 4:
		if (room < 3) {
			return 9;
		}
		if (room == 8) {
			return 9;
		}
		if (((G.Status_flg & STAT_SCENARIO_B) != 0) && (room == 3)) {
			if (Flg_ck(G.SaveData.Common_flg, 0x62) != 0) {
				return 10;
			}
			return 0xb;
		}
		if (room == 5) {
			if ((G.Status_flg & STAT_SCENARIO_B) != 0) {
				if (Flg_ck(G.SaveData.Common_flg, 0xbe) != 0) {
					return 0xd;
				}
			} else {
				if (Flg_ck(G.SaveData.Common_flg, 0xbe) != 0) {
					return 0x10;
				}
			}
			if (Flg_ck(G.SaveData.Common_flg, 99) != 0) {
				return 0xc;
			}
		}
		if (room > 5) {
			if (room == 9) {
				return 0xc;
			}
			return 0xb;
		}
		return 10;
	case 5:
		if (room == 1) {
			if (G.SaveData.Room_no_old == 0x602) {
				return 0xd;
			}
			return 0x10;
		}
		if ((room == 3) && (floor_no < 3)) {
			return 0xe;
		}
		if ((room == 0xe) && (bk_cut == 1)) {
			return 0x11;
		}
		if (room > 4) {
			if (room == 5) {
				return 0xf;
			}
			if (room < 0x12) {
				return 0x10;
			}
			return 0x11;
		}
		return 0xd;
	case 6:
		if (Flg_ck(G.SaveData.Common_flg, 0x89) != 0) {
			return 0x13;
		}
		return 0x12;
	default:
		return 0;
	}
}

/* Room index of room number "room" within map page "map_no"; a page number without a table returns 0.
 * DS keeps one "return room" block, placed behind the room < 2 test of case 8: the jump table enters it for cases 0x0d and 0x12
 * and the room > 0x10 test of case 8 branches to it. One "return 2" block sits at the end of case 0x10 and case 5 branches to it. */
/* DS 0x8006eae8 (Check_room_no) */
/* STRICT */
ULONG Check_room_no(register ULONG map_no, register ULONG room)
{
	switch (map_no) {
	case 0:
		if (room > 0x17) {
			return room - 0x14;
		}
		return room;
	case 2:
		if (room == 0x16) {
			return 0x11;
		}
		return room;
	case 3:
		if (room == 0x1b) {
			return 0xe;
		}
		if (room > 0x11) {
			room--;
		}
		return room - 8;
	case 4:
		if (room == 0x17) {
			room = 0x10;
		}
		return room - 0x10;
	case 5:
		if (room == 8) {
			goto ret_two;
		}
		if (room > 0x18) {
			return room - 0x10;
		}
		if (room < 0x11) {
			return room;
		}
		return room - 0xe;
	case 6:
		if (room > 8) {
			return room - 3;
		}
		return room - 2;
	case 7:
		if (room == 9) {
			return 4;
		}
		if (room == 0xb) {
			return 5;
		}
		return room;
	case 8:
		if (room >= 2) {
			goto case8_ranges;
		}
	case 0xd:
	case 0x12:
	ret_room:
		return room;
	case8_ranges:
		if (room < 6) {
			return room - 1;
		}
		if (room < 9) {
			return room - 2;
		}
		if (room < 0xb) {
			return room - 3;
		}
		if (room > 0x10) {
			goto ret_room;
		}
	case 1:
		return room - 4;
	case 9:
		if (room == 8) {
			return 3;
		}
		return room;
	case 10:
		return room - 3;
	case 0xb:
		if (room != 3) {
			return room - 5;
		}
		return 0;
	case 0xc:
		return room != 9;
	case 0x10:
		if (room == 5) {
			return 0xc;
		}
		if (room == 1) {
			return 0xb;
		}
		if (room != 0x11) {
			return room - 6;
		}
	ret_two:
		return 2;
	case 0x11:
		if (room == 0xe) {
			return 6;
		}
		return room - 0x12;
	case 0x13:
		return room != 3;
	default:
		return 0;
	}
}

/* Map page of the top-level menu (floor browsing). Step 0 blinks the cursor, switches the floor with the up and down
 * pad buttons and leaves on cancel; step 1 loads the image (MAPS_PIX) of the newly selected floor into St_load_buf.
 * DS keeps St and G in registers (s0, s1) here; pG serves only Padd1 and the second Key_trg read, while System_flg and
 * the first Key_trg read are absolute in DS. */
/* DS 0x8006ecb8 (St_menu1_map) */
/* STRICT */
VOID St_menu1_map(VOID)
{
	auto RECT rect;
	register STATUS *pSt = &St;
	register GLOBAL *pG = &G;
	register ULONG old_map_no;
	register ULONG file_no;

	switch (pSt->Sub_rtn1) {
	case 0:
		old_map_no = pSt->Map_no;
		if (pSt->blink_sw0 != 0) {
			if (pSt->blink_timer0 < 10) {
				pSt->blink_sw0 = 0;
			}
			pSt->blink_timer0 -= 2;
		} else {
			if (0x50 < pSt->blink_timer0) {
				pSt->blink_sw0 = 1;
			}
			pSt->blink_timer0 += 2;
		}
		if (((int)G.System_flg < 0) && (1 < pSt->Map_no)) {
			if (((pG->Padd1 & 0x1000) != 0) && (1 < map_up_floor[pSt->Map_no]) && (Flg_ck(&G.SaveData.Map_o_flg, map_up_floor[pSt->Map_no]) != 0)) {
				pSt->Map_no = map_up_floor[pSt->Map_no];
			}
			if (((pG->Padd1 & 0x4000) != 0) && (1 < map_down_floor[pSt->Map_no]) && (Flg_ck(&G.SaveData.Map_o_flg, map_down_floor[pSt->Map_no]) != 0)) {
				pSt->Map_no = map_down_floor[pSt->Map_no];
			}
			if (old_map_no != pSt->Map_no) {
				pSt->Sub_rtn1 = 1;
				Snd_se_stad(0x4040000, (VECTOR *)0);
				return;
			}
		}
		if (((G.Key_trg & 0x4000) != 0) || ((pG->Key_trg & 0x6000) != 0)) {
			Snd_se_stad(0x4050000, (VECTOR *)0);
			pSt->Sub_rtn0 = 0;
		}
		break;
	case 1:
		file_no = Map_info[pSt->Map_no].File_no;
		Cd.Fno = MAPS_PIX;
		/* DS stores the floc base sector first, then adds the maps_floc sector (two stores) */
		Cd.Fsector = (ULONG)floc[MAPS_PIX].sec_high * 0x10000 + (ULONG)floc[MAPS_PIX].sector;
		Cd.Fsize = maps_floc[file_no].size;
		Cd.Fsum = maps_floc[file_no].sum;
		Cd.Fsector += (ULONG)maps_floc[file_no].sec_high * 0x10000 + (ULONG)maps_floc[file_no].sector;
		Cd_read(MAPS_PIX, (ULONG *)St_load_buf, 2, (UCHAR *)"MAP FILE");
		rect.x = 0x1c0;
		rect.y = 0x100;
		rect.w = 0x40;
		rect.h = 0x100;
		LoadImage(&rect, (ULONG *)St_load_buf);
		DrawSync(0);
		St_init_disp_map();
		pSt->blink_sw0 = 0;
		pSt->blink_timer0 = 2;
		pSt->Sub_rtn1 = 0;
		break;
	}
}

/* DS 0x8006efd8 (St_init03) */
/* STRICT */
VOID St_init03(VOID)
{
	register ULONG file_no;
	auto RECT rect;

	St.Main_rtn = 1;
	St.Sub_rtn0 = 2;
	St.Map_no = (UCHAR)Check_map_no((int)G.SaveData.Stage_no, (int)G.SaveData.Room_no);
	file_no = Map_info[St.Map_no].File_no;
	Cd.Fno = MAPS_PIX;
	/* DS stores the floc base sector first, then adds the maps_floc sector (two stores) */
	Cd.Fsector = (ULONG)floc[MAPS_PIX].sec_high * 0x10000 + (ULONG)floc[MAPS_PIX].sector;
	Cd.Fsize = maps_floc[file_no].size;
	Cd.Fsum = maps_floc[file_no].sum;
	Cd.Fsector += (ULONG)maps_floc[file_no].sec_high * 0x10000 + (ULONG)maps_floc[file_no].sector;
	Cd_read(MAPS_PIX, (ULONG *)St_load_buf, 2, (UCHAR *)"MAP FILE");
	rect.x = 0x1c0;
	rect.y = 0x100;
	rect.w = 0x40;
	rect.h = 0x100;
	LoadImage(&rect, (ULONG *)St_load_buf);
	DrawSync(0);
	St.Map_offset_x = 0;
	St.Map_offset_y = 0;
	St_init_disp_map();
	Fade_set(0x200, -0x1800, 7, 1);
	do {
		Task_sleep(1);
		St_disp_map();
		St_disp_wall();
	} while (Fade_status(0) == 0);
	Snd_se_stad(0x4090000, (VECTOR *)0x0);
}

/* DS 0x8006f164 (St_main03) */
/* STRICT */
VOID St_main03(VOID)
{
	static CODE_PTR Status_direct_map_proc_tbl[3] = {St_fade_out_set, St_fade_out_wait, St_menu1_map};

	((CODE_PTR)((Status_direct_map_proc_tbl)[St.Sub_rtn0]))();
	if (St.Sub_rtn1 == 0) {
		St_disp_map();
	}
	St_disp_wall();
}

/* Draws the map room cells, the blinking cursor and the room change flags. */
/* DS 0x8006f1c4 (St_disp_map_rooms) */
VOID St_disp_map_rooms(VOID)
{
	register SPRT *sp; register ULONG *pOt; register STATUS *pSt;
	register MAP_DATA *pMap_data; ULONG now_room;
	register ULONG col, i;

	sp = (SPRT *)0x8019D000;
	pOt = G.Ot0[G.Cbuf_id] + 5;
	do {}while(0); /* St_disp_map_rooms: keeps sched1 from issuing the blink-test load ahead of pOt */

	pSt = &St; /* blink group through pSt: CSE folds each access to its own absolute address */
	if (pSt->blink_sw0) {
		if (pSt->blink_timer0 < 10) {
			Snd_se_stad(0x022B0000, (VECTOR *)0);
			pSt->blink_sw0 = 0;
		}
		pSt->blink_timer0 -= 2;
	} else {
		if (pSt->blink_timer0 >= 0x51) pSt->blink_sw0 = 1;
		pSt->blink_timer0 += 2;
	}

	if (G.Cbuf_id) sp++;
	sp += 6;

	pSt = &St;
	now_room = Check_room_no(pSt->Map_no, St_room_tbl[pSt->dm00]);
	pMap_data = Map_info[pSt->Map_no].pMap_data;

	i = 2;
	while (i) {
		i--;
		setXY0(sp, i * 240 + 10, i * 5 + 16);
		AddPrim(pOt, sp);
		sp += 2;
	}

	pSt = &St;
	i = Map_info[pSt->Map_no].Room_num;
	do {
		i--;

		setXY0(sp, pMap_data[i].C_pos_x + St.Map_offset_x, pMap_data[i].C_pos_y + St.Map_offset_y);

		if (St.Map_no == 2 && i == 14) {

			if (G.SaveData.Room_no == 14) {

				if (Flg_ck(&G.SaveData.Map_c_flg[1], 8)) {

					if (Flg_ck(&G.SaveData.Map_c_flg[1], 0xC)) {
						col = 0x1FA;
						setUV0(sp, pMap_data[14].U, 0x50);
					} else {
						col = 0x1FE;
						setUV0(sp, pMap_data[14].U, 0x98);
					}
				}
				if (Flg_ck(&G.SaveData.Map_c_flg[1], 9)) {

					if (Flg_ck(&G.SaveData.Map_c_flg[1], 0xB)) {
						col = 0x1FA;
						setUV0(sp, pMap_data[i].U, 0x98);
					} else {
						col = 0x1FE;
						setUV0(sp, pMap_data[i].U, 0x50);
					}
				}
			} else {
				if (!Flg_ck(G.SaveData.Map_flg, 0x2C)) goto next;

				if (Flg_ck(&G.SaveData.Map_c_flg[1], 0xB)) {
					setUV0(sp, pMap_data[14].U, 0x98);
					if (Flg_ck(&G.SaveData.Map_c_flg[1], 0xC)) col = 0x1F5; else col = 0x1FD; /* col set after the call's argument moves: sched2 then leaves a0 = s6 in the delay slot as retail */
				} else {
					setUV0(sp, pMap_data[14].U, 0x50);
					if (Flg_ck(&G.SaveData.Map_c_flg[1], 0xC)) col = 0x1FD; else col = 0x1F2;
				}
			}
			goto put;
		}

		if (Flg_ck(&G.SaveData.Map_c_flg[1], pMap_data[i].Change_flag))
			col = 0x1FA;
		else col = 0x1F5;

		if (i == now_room) {
			if (St.blink_sw0) {
				if (Flg_ck(&G.SaveData.Map_c_flg[1], pMap_data[i].Change_flag))
					col = 0x1F7; else col = 0x1F2;
			} else
				col++;
			goto put;
		}

		if (Flg_ck(&G.SaveData.Map_i_flg, Map_info[St.Map_no].Map)) {

			if (Flg_ck(G.SaveData.Map_flg, pMap_data[i].Map_flg) == 0) {

				{ register ULONG tmp;

					if (G.Player.Id & 1)
						tmp = pMap_data[i].Pl1_flg;
					else
						tmp = pMap_data[i].Pl0_flg;

					if (tmp & 1 && !(G.Status_flg & STAT_SCENARIO_B)) goto next;

					if (tmp & 2 && G.Status_flg & STAT_SCENARIO_B) goto next;

					if (Flg_ck(&G.SaveData.Map_c_flg[1], pMap_data[i].Change_flag))
						col = 0x1F7; else col = 0x1F2;
				}
			}
		}
		else if (Flg_ck(G.SaveData.Map_flg, pMap_data[i].Map_flg) == 0) goto next;

put:	sp->clut = GetClut(0x100, col);
		AddPrim(pOt, sp);
next:	sp += 2;
	} while (i);
	AddPrim(pOt, (ULONG *)&St.Dmode[0x16][G.Cbuf_id]);
	if (!(G.Status_flg & STAT_SPECIAL_RUN)) St_disp_map_floor();
}

/* DS 0x800a9ba0 (St_room_tbl) */
UCHAR St_room_tbl[5] = {
	0x16, 0x0a, 0x1a, 0x07, 0x08
};

/* DS 0x800a9ba8 (Status_direct_map_proc_tbl2) */
void (*Status_direct_map_proc_tbl2[3])(void) = {
	St_fade_out_set,
	St_fade_out_wait,
	St_map_cancel
};

/* DS 0x8006f6a8 (St_init_map_rooms) */
/* STRICT: 116/116, EXACT. Retail's own equivalent logic is not missing or inlined -- it is retail's
 * St_init04 (src-retail/prog/st_sub00.c:2678), under retail's dispatch-index naming convention
 * rather than this tree's descriptive one; a cross-reference comment this project wrote earlier,
 * inside St_init04, already pointed back here. The only fix needed was reordering two independent
 * field stores to retail's order, `St.Sub_rtn0 = 2;` before `St.blink_sw0 = 1;` (both already
 * correct in value, just swapped in sequence from retail's). */
VOID St_init_map_rooms(VOID)
{
	RECT Rect;
	USHORT File_no;
	ULONG Fade_st;
	STATUS *pSt = &St;

	pSt->Main_rtn = 1;
	St.Sub_rtn0 = 2;
	St.blink_sw0 = 1;
	St.Map_offset_x = 0;
	St.Map_offset_y = 0;
	St.blink_timer0 = 10;
	switch (St.dm00) {
	case 0:
		pSt->Map_no = 5;
		break;
	case 2:
		pSt->Map_no = 5;
		break;
	case 3:
		pSt->Map_no = 0x10;
		break;
	case 1:
	case 4:
		pSt->Map_no = 3;
		break;
	}
	File_no = Map_info[pSt->Map_no].File_no;
	Cd.Fno = MAPS_PIX;
	/* DS stores the floc base sector first, then adds the maps_floc sector (two stores) */
	Cd.Fsector = (ULONG)floc[MAPS_PIX].sec_high * 0x10000 + (ULONG)floc[MAPS_PIX].sector;
	Cd.Fsize = maps_floc[File_no].size;
	Cd.Fsum = maps_floc[File_no].sum;
	Cd.Fsector += (ULONG)maps_floc[File_no].sec_high * 0x10000 + (ULONG)maps_floc[File_no].sector;
	Cd_read(MAPS_PIX, (ULONG *)St_load_buf, 2, (UCHAR *)"MAP FILE");
	Rect.x = 0x1c0;
	Rect.y = 0x100;
	Rect.w = 0x40;
	Rect.h = 0x100;
	LoadImage(&Rect, (ULONG *)St_load_buf);
	DrawSync(0);
	St_init_disp_map();
	Fade_set(0x200, -0x1800, 7, 1);
	do {
		Task_sleep(1);
		St_disp_map_rooms();
		St_disp_wall();
		Fade_st = Fade_status(0);
	} while (Fade_st == 0);
	Snd_se_stad(0x4090000, (VECTOR *)0);
}

/* DS 0x8006f878 (St_map_cancel) */
/* STRICT */
VOID St_map_cancel(VOID)
{
	if ((G.Key_trg & 0x6000) != 0) {
		Snd_se_stad(0x4050000, (VECTOR *)0);
		St.Sub_rtn0 = 0;
	}
}

/* DS 0x8006f8b4 (St_main_map_rooms) */
/* STRICT */
VOID St_main_map_rooms(VOID)
{
	((CODE_PTR)(((ULONG *)Status_direct_map_proc_tbl2)[St.Sub_rtn0]))();
	St_disp_map_rooms();
	St_disp_wall();
}
