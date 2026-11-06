/*
 * ST_SUB04.C - Status screen display routines (menus, items, files, ECG)
 * Resident Evil 2 (SLUS-00748) decompilation
 * Source: D:\Bio2\prog\ST_SUB04.C
 */
#include "TYPES.H"
#include <ASM.H>
#include <LIBCD.H>
#include <LIBGPU.H>
#include <LIBGS.H>
#include <LIBGTE.H>
#include <LIBSPU.H>
#include "ST_SUB04.h"
#include "CD.H"
#include "EM_SUB.H"
#include "GAME.H"
#include "JOINT.H"
#include "MD_SUB.H"
#include "STATUS.H"
#include "ST_SUB00.H"
#include "ST_SUB02.H"
#include "SUB.H"
#include "MAIN.H"
#include "flag.h"

/* Status display primitive pools (fixed RAM). DS has no pointer variables for them in .data: every user forms
 * the address as a constant (lui/ori or lui/addiu). Pool, DS address and element type:
 *   St_pool_c000      0x8019c000  ST_POOL_C000
 *   St_num_sprt       0x80199600  SPRT
 *   St_prim_e         0x80198100  SPRT
 *   St_prim_f         0x80198180  LINE_F2
 *   St_face_sprt      0x80198700  SPRT
 *   St_face_sprt2     0x80198a00  SPRT
 *   St_frame_f4       0x80198c00  POLY_F4
 *   St_frame_sprt     0x80198c80  SPRT
 *   St_prim_d         0x80199200  SPRT
 *   St_equip_sprt     0x8019a600  SPRT
 *   St_itemlist_sprt  0x8019ac00  SPRT
 *   St_message_f4     0x8019b200  POLY_F4
 *   St_message_sprt   0x8019b280  SPRT
 *   St_menu0_sprt     0x8019b800  SPRT
 *   St_menu1_sprt     0x8019ba00  SPRT
 *   St_cursol0_sprt   0x8019bc00  SPRT
 *   St_cursol1_sprt   0x8019bd00  SPRT
 *   St_pool_c100      0x8019c100  SPRT
 *   St_itp_sprt       0x8019c200  SPRT
 *   St_itemget_sprt   0x8019c228  SPRT
 */

/* Item mix, item data and stage map tables, retail .data 0x800a9ce8-0x800aaad7 (moved here from */
/* ST_SUB02.C, STATUS.C and ST_SUB00.C: the beta log places these data in ST_SUB04.C) */
/* DS 0x800a9ce8 (Mix_nodata) */
ITEM_MIX_DATA Mix_nodata = { 0x00, 0x00, 0x00, 0x00 };

/* DS 0x800a9cec (Mix_beretta) */
ITEM_MIX_DATA Mix_beretta[2] = {
	{ 0x14, 0x05, 0x02, -1 },
	{ 0x20, 0x04, 0x04, 0x00 }
};

/* DS 0x800a9cf4 (Mix_magnam) */
ITEM_MIX_DATA Mix_magnam[2] = {
	{ 0x16, 0x05, 0x05, -1 },
	{ 0x21, 0x04, 0x06, 0x01 }
};

/* DS 0x800a9cfc (Mix_shotgun) */
ITEM_MIX_DATA Mix_shotgun[2] = {
	{ 0x15, 0x05, 0x07, -1 },
	{ 0x22, 0x04, 0x08, 0x02 }
};

/* DS 0x800a9d04 (Mix_machinegun) */
ITEM_MIX_DATA Mix_machinegun = { 0x1b, 0x05, 0x0f, -1 };

/* DS 0x800a9d08 (Mix_fire) */
ITEM_MIX_DATA Mix_fire = { 0x17, 0x05, 0x10, -1 };

/* DS 0x800a9d0c (Mix_bowgun) */
ITEM_MIX_DATA Mix_bowgun = { 0x1d, 0x05, 0x0c, -1 };

/* DS 0x800a9d10 (Mix_g_n) */
ITEM_MIX_DATA Mix_g_n[3] = {
	{ 0x18, 0x05, 0x09, -1 },
	{ 0x19, 0x07, 0x09, 0x03 },
	{ 0x1a, 0x07, 0x09, 0x03 }
};

/* DS 0x800a9d1c (Mix_g_f) */
ITEM_MIX_DATA Mix_g_f[3] = {
	{ 0x19, 0x05, 0x0a, -1 },
	{ 0x18, 0x07, 0x0a, 0x04 },
	{ 0x1a, 0x07, 0x0a, 0x04 }
};

/* DS 0x800a9d28 (Mix_g_a) */
ITEM_MIX_DATA Mix_g_a[3] = {
	{ 0x1a, 0x05, 0x0b, -1 },
	{ 0x18, 0x07, 0x0b, 0x05 },
	{ 0x19, 0x07, 0x0b, 0x05 }
};

/* DS 0x800a9d34 (Mix_spark) */
ITEM_MIX_DATA Mix_spark = { 0x1c, 0x05, 0x0e, -1 };

/* DS 0x800a9d38 (Mix_bullet) */
ITEM_MIX_DATA Mix_bullet[6] = {
	{ 0x02, 0x06, 0x02, -1 },
	{ 0x03, 0x06, 0x03, -1 },
	{ 0x04, 0x06, 0x04, -1 },
	{ 0x0d, 0x06, 0x0d, -1 },
	{ 0x13, 0x06, 0x13, -1 },
	{ 0x14, 0x05, 0x14, -1 }
};

/* DS 0x800a9d50 (Mix_dot380) */
ITEM_MIX_DATA Mix_dot380[2] = {
	{ 0x0f, 0x06, 0x0f, -1 },
	{ 0x1b, 0x05, 0x1b, -1 }
};

/* DS 0x800a9d58 (Mix_shot_dan) */
ITEM_MIX_DATA Mix_shot_dan[3] = {
	{ 0x07, 0x06, 0x07, -1 },
	{ 0x08, 0x06, 0x08, -1 },
	{ 0x15, 0x05, 0x15, -1 }
};

/* DS 0x800a9d64 (Mix_arrow) */
ITEM_MIX_DATA Mix_arrow[2] = {
	{ 0x0c, 0x06, 0x0c, -1 },
	{ 0x1d, 0x05, 0x1d, -1 }
};

/* DS 0x800a9d6c (Mix_mag_dan) */
ITEM_MIX_DATA Mix_mag_dan[3] = {
	{ 0x05, 0x06, 0x05, -1 },
	{ 0x06, 0x06, 0x06, -1 },
	{ 0x16, 0x05, 0x16, -1 }
};

/* DS 0x800a9d78 (Mix_nen) */
ITEM_MIX_DATA Mix_nen[2] = {
	{ 0x10, 0x06, 0x10, -1 },
	{ 0x17, 0x05, 0x17, -1 }
};

/* DS 0x800a9d80 (Mix_battley) */
ITEM_MIX_DATA Mix_battley[2] = {
	{ 0x0e, 0x06, 0x0e, -1 },
	{ 0x1c, 0x05, 0x1c, -1 }
};

/* DS 0x800a9d88 (Mix_g_normal) */
ITEM_MIX_DATA Mix_g_normal[4] = {
	{ 0x09, 0x06, 0x09, -1 },
	{ 0x0a, 0x08, 0x09, 0x04 },
	{ 0x0b, 0x08, 0x09, 0x05 },
	{ 0x18, 0x05, 0x18, -1 }
};

/* DS 0x800a9d98 (Mix_g_fire) */
ITEM_MIX_DATA Mix_g_fire[4] = {
	{ 0x0a, 0x06, 0x0a, -1 },
	{ 0x09, 0x08, 0x0a, 0x03 },
	{ 0x0b, 0x08, 0x0a, 0x05 },
	{ 0x19, 0x05, 0x19, -1 }
};

/* DS 0x800a9da8 (Mix_g_acid) */
ITEM_MIX_DATA Mix_g_acid[4] = {
	{ 0x0b, 0x06, 0x0b, -1 },
	{ 0x09, 0x08, 0x0b, 0x03 },
	{ 0x0a, 0x08, 0x0b, 0x04 },
	{ 0x1a, 0x05, 0x1a, -1 }
};

/* DS 0x800a9db8 (Mix_ink_ribbon) */
ITEM_MIX_DATA Mix_ink_ribbon = { 0x1e, 0x05, 0x1e, -1 };

/* DS 0x800a9dbc (Mix_parts_a) */
ITEM_MIX_DATA Mix_parts_a = { 0x02, 0x04, 0x04, 0x00 };

/* DS 0x800a9dc0 (Mix_parts_b) */
ITEM_MIX_DATA Mix_parts_b = { 0x05, 0x04, 0x06, 0x01 };

/* DS 0x800a9dc4 (Mix_parts_c) */
ITEM_MIX_DATA Mix_parts_c[3] = {
	{ 0x07, 0x04, 0x08, 0x02 },
	{ 0x18, 0x0a, 0x19, 0x04 },
	{ 0x18, 0x0a, 0x1a, 0x05 }
};

/* DS 0x800a9dd0 (Mix_g) */
ITEM_MIX_DATA Mix_g[5] = {
	{ 0x27, 0x0b, 0x2a, 0x08 },
	{ 0x26, 0x0b, 0x29, 0x09 },
	{ 0x28, 0x0b, 0x2b, 0x0a },
	{ 0x29, 0x0b, 0x2c, 0x0b },
	{ 0x2b, 0x0b, 0x2d, 0x0c }
};

/* DS 0x800a9de4 (Mix_r) */
ITEM_MIX_DATA Mix_r[2] = {
	{ 0x26, 0x0b, 0x2a, 0x08 },
	{ 0x2b, 0x0b, 0x2e, 0x0d }
};

/* DS 0x800a9dec (Mix_b) */
ITEM_MIX_DATA Mix_b[3] = {
	{ 0x26, 0x0b, 0x2b, 0x0a },
	{ 0x2a, 0x0b, 0x2e, 0x0d },
	{ 0x29, 0x0b, 0x2d, 0x0c }
};

/* DS 0x800a9df8 (Mix_gr) */
ITEM_MIX_DATA Mix_gr = { 0x28, 0x0b, 0x2e, 0x0d };

/* DS 0x800a9dfc (Mix_gg) */
ITEM_MIX_DATA Mix_gg[2] = {
	{ 0x28, 0x0b, 0x2d, 0x0c },
	{ 0x26, 0x0b, 0x2c, 0x0b }
};

/* DS 0x800a9e04 (Mix_gb) */
ITEM_MIX_DATA Mix_gb[2] = {
	{ 0x27, 0x0b, 0x2e, 0x0d },
	{ 0x26, 0x0b, 0x2d, 0x0c }
};

/* DS 0x800a9e0c (Mix_p_bomb) */
ITEM_MIX_DATA Mix_p_bomb = { 0x40, 0x04, 0x42, 0x06 };

/* DS 0x800a9e10 (Mix_fuse) */
ITEM_MIX_DATA Mix_fuse = { 0x41, 0x04, 0x42, 0x06 };

/* DS 0x800a9e14 (Mix_Jaguar_a) */
ITEM_MIX_DATA Mix_Jaguar_a = { 0x39, 0x04, 0x37, 0x07 };

/* DS 0x800a9e18 (Mix_Jaguar_b) */
ITEM_MIX_DATA Mix_Jaguar_b = { 0x38, 0x04, 0x37, 0x07 };

/* DS 0x800a9e1c (Item_data_tbl) */
ITEM_DATA Item_data_tbl[101] = {
	{ 0x00, 0x00, 0x04, 0x00, &Mix_nodata },
	{ 0x01, 0x00, 0x04, 0x00, &Mix_nodata },
	{ 0x12, 0x00, 0x00, 0x02, Mix_beretta },
	{ 0x0d, 0x00, 0x00, 0x01, Mix_beretta },
	{ 0x12, 0x00, 0x00, 0x01, Mix_beretta },
	{ 0x08, 0x00, 0x00, 0x02, Mix_magnam },
	{ 0x08, 0x00, 0x00, 0x01, Mix_magnam },
	{ 0x05, 0x00, 0x00, 0x02, Mix_shotgun },
	{ 0x07, 0x00, 0x00, 0x01, Mix_shotgun },
	{ 0xfa, 0x00, 0x03, 0x03, Mix_g_n },
	{ 0xfa, 0x00, 0x01, 0x03, Mix_g_f },
	{ 0xfa, 0x00, 0x02, 0x03, Mix_g_a },
	{ 0x12, 0x00, 0x00, 0x01, &Mix_bowgun },
	{ 0x06, 0x00, 0x00, 0x01, Mix_beretta },
	{ 0x64, 0x00, 0x80, 0x01, &Mix_spark },
	{ 0x64, 0x00, 0x80, 0x01, &Mix_machinegun },
	{ 0x64, 0x00, 0x81, 0x01, &Mix_fire },
	{ 0x04, 0x00, 0x00, 0x00, &Mix_nodata },
	{ 0x64, 0x00, 0x80, 0x00, &Mix_nodata },
	{ 0x0f, 0x00, 0x00, 0x01, Mix_beretta },
	{ 0xfa, 0x00, 0x03, 0x06, Mix_bullet },
	{ 0xfa, 0x00, 0x03, 0x03, Mix_shot_dan },
	{ 0xfa, 0x00, 0x03, 0x03, Mix_mag_dan },
	{ 0x64, 0x00, 0x81, 0x02, Mix_nen },
	{ 0xfa, 0x00, 0x03, 0x04, Mix_g_normal },
	{ 0xfa, 0x00, 0x01, 0x04, Mix_g_fire },
	{ 0xfa, 0x00, 0x02, 0x04, Mix_g_acid },
	{ 0x64, 0x00, 0x83, 0x02, Mix_dot380 },
	{ 0x64, 0x00, 0x83, 0x02, Mix_battley },
	{ 0xf0, 0x00, 0x03, 0x02, Mix_arrow },
	{ 0xfa, 0x00, 0x00, 0x01, &Mix_ink_ribbon },
	{ 0xfa, 0x00, 0x00, 0x00, &Mix_nodata },
	{ 0x01, 0x00, 0x04, 0x01, &Mix_parts_a },
	{ 0x01, 0x00, 0x04, 0x01, &Mix_parts_b },
	{ 0x01, 0x00, 0x04, 0x01, Mix_parts_c },
	{ 0x01, 0x00, 0x04, 0x00, &Mix_nodata },
	{ 0x01, 0x00, 0x04, 0x00, &Mix_nodata },
	{ 0x01, 0x00, 0x04, 0x00, &Mix_nodata },
	{ 0x01, 0x00, 0x04, 0x05, Mix_g },
	{ 0x01, 0x00, 0x04, 0x02, Mix_r },
	{ 0x01, 0x00, 0x04, 0x03, Mix_b },
	{ 0x01, 0x00, 0x04, 0x02, Mix_gg },
	{ 0x01, 0x00, 0x04, 0x01, &Mix_gr },
	{ 0x01, 0x00, 0x04, 0x02, Mix_gb },
	{ 0x01, 0x00, 0x04, 0x00, &Mix_nodata },
	{ 0x01, 0x00, 0x04, 0x00, &Mix_nodata },
	{ 0x01, 0x00, 0x04, 0x00, &Mix_nodata },
	{ 0x01, 0x00, 0x04, 0x00, &Mix_nodata },
	{ 0x01, 0x00, 0x04, 0x00, &Mix_nodata },
	{ 0x01, 0x00, 0x04, 0x00, &Mix_nodata },
	{ 0x01, 0x00, 0x04, 0x00, &Mix_nodata },
	{ 0x01, 0x06, 0x04, 0x00, &Mix_nodata },
	{ 0x01, 0x00, 0x04, 0x00, &Mix_nodata },
	{ 0x01, 0x00, 0x04, 0x00, &Mix_nodata },
	{ 0x01, 0x00, 0x04, 0x00, &Mix_nodata },
	{ 0x01, 0x00, 0x04, 0x00, &Mix_nodata },
	{ 0x01, 0x00, 0x04, 0x01, &Mix_Jaguar_a },
	{ 0x01, 0x00, 0x04, 0x01, &Mix_Jaguar_b },
	{ 0x01, 0x00, 0x04, 0x00, &Mix_nodata },
	{ 0x01, 0x00, 0x04, 0x00, &Mix_nodata },
	{ 0x01, 0x00, 0x04, 0x00, &Mix_nodata },
	{ 0x01, 0x00, 0x04, 0x00, &Mix_nodata },
	{ 0x01, 0x00, 0x04, 0x00, &Mix_nodata },
	{ 0x01, 0x00, 0x04, 0x00, &Mix_nodata },
	{ 0x01, 0x00, 0x04, 0x01, &Mix_fuse },
	{ 0x01, 0x00, 0x04, 0x01, &Mix_p_bomb },
	{ 0x01, 0x00, 0x04, 0x00, &Mix_nodata },
	{ 0x01, 0x07, 0x04, 0x00, &Mix_nodata },
	{ 0x01, 0x00, 0x04, 0x00, &Mix_nodata },
	{ 0x01, 0x00, 0x04, 0x00, &Mix_nodata },
	{ 0x01, 0x00, 0x04, 0x00, &Mix_nodata },
	{ 0x01, 0x00, 0x04, 0x00, &Mix_nodata },
	{ 0x01, 0x00, 0x04, 0x00, &Mix_nodata },
	{ 0x01, 0x00, 0x04, 0x00, &Mix_nodata },
	{ 0x01, 0x00, 0x04, 0x00, &Mix_nodata },
	{ 0x01, 0x00, 0x04, 0x00, &Mix_nodata },
	{ 0x01, 0x00, 0x04, 0x00, &Mix_nodata },
	{ 0x01, 0x00, 0x04, 0x00, &Mix_nodata },
	{ 0x01, 0x00, 0x04, 0x00, &Mix_nodata },
	{ 0x01, 0x00, 0x04, 0x00, &Mix_nodata },
	{ 0x01, 0x00, 0x04, 0x00, &Mix_nodata },
	{ 0x01, 0x00, 0x04, 0x00, &Mix_nodata },
	{ 0x01, 0x00, 0x04, 0x00, &Mix_nodata },
	{ 0x01, 0x0a, 0x04, 0x00, &Mix_nodata },
	{ 0x01, 0x00, 0x04, 0x00, &Mix_nodata },
	{ 0x01, 0x00, 0x04, 0x00, &Mix_nodata },
	{ 0x01, 0x00, 0x04, 0x00, &Mix_nodata },
	{ 0x01, 0x00, 0x04, 0x00, &Mix_nodata },
	{ 0x01, 0x00, 0x04, 0x00, &Mix_nodata },
	{ 0x01, 0x01, 0x04, 0x00, &Mix_nodata },
	{ 0x01, 0x02, 0x04, 0x00, &Mix_nodata },
	{ 0x01, 0x04, 0x04, 0x00, &Mix_nodata },
	{ 0x01, 0x05, 0x04, 0x00, &Mix_nodata },
	{ 0x01, 0x08, 0x04, 0x00, &Mix_nodata },
	{ 0x01, 0x09, 0x04, 0x00, &Mix_nodata },
	{ 0x01, 0x00, 0x04, 0x00, &Mix_nodata },
	{ 0x01, 0x00, 0x04, 0x00, &Mix_nodata },
	{ 0x01, 0x00, 0x04, 0x00, &Mix_nodata },
	{ 0x01, 0x00, 0x04, 0x00, &Mix_nodata },
	{ 0x01, 0x00, 0x04, 0x00, &Mix_nodata },
	{ 0x01, 0x00, 0x04, 0x00, &Mix_nodata }
};

/* DS 0x800aa144 (File_data) */
FILE_DATA File_data[25] = {
	{ 0x0005, 0x0070 },
	{ 0x0005, 0x0050 },
	{ 0x0001, 0x0050 },
	{ 0x0002, 0x0050 },
	{ 0x0009, 0x0050 },
	{ 0x0009, 0x0050 },
	{ 0x0009, 0x0050 },
	{ 0x0006, 0x0070 },
	{ 0x0004, 0x0070 },
	{ 0x0004, 0x0050 },
	{ 0x0001, 0x0080 },
	{ 0x0002, 0x0090 },
	{ 0x0003, 0x0090 },
	{ 0x0002, 0x0090 },
	{ 0x0003, 0x0070 },
	{ 0x0008, 0x0050 },
	{ 0x0006, 0x0050 },
	{ 0x0009, 0x0050 },
	{ 0x0005, 0x0050 },
	{ 0x0001, 0x0090 },
	{ 0x0006, 0x0050 },
	{ 0x0005, 0x0050 },
	{ 0x0004, 0x0050 },
	{ 0x0002, 0x0050 },
	{ 0x0002, 0x0050 }
};

/* DS 0x800aa1a8 (Map_stage1_0) */
MAP_DATA Map_stage1_0[8] = {
	{ 0x00, 0x30, 0x6d, 0x56, 0x0069, 0x001b, 0x0056, 0x0063, 0x00, 0x00, 0x00, 0x00 },
	{ 0xa8, 0x80, 0x19, 0x21, 0x0051, 0x004f, 0x0047, 0x0070, 0x01, 0x00, 0x00, 0x00 },
	{ 0x90, 0x10, 0x26, 0x50, 0x0051, 0x0070, 0x004b, 0x00d8, 0x02, 0x00, 0x00, 0x00 },
	{ 0x00, 0x90, 0x7d, 0x29, 0x00a9, 0x00a4, 0x00a5, 0x00c9, 0x03, 0x00, 0x00, 0x00 },
	{ 0x98, 0xa8, 0x2b, 0x49, 0x0028, 0x0077, 0x0021, 0x00bd, 0x18, 0x00, 0x00, 0x00 },
	{ 0x00, 0xc8, 0x42, 0x1a, 0x002b, 0x00bf, -2, 0x00d8, 0x19, 0x00, 0x00, 0x00 },
	{ 0xc8, 0x80, 0x30, 0x0c, 0x005b, 0x00bf, 0x002d, 0x00fc, 0x1a, 0x00, 0x00, 0x00 },
	{ 0x48, 0xc8, 0x48, 0x1c, 0x0078, 0x00bf, 0x0055, 0x00d7, 0x1b, 0x00, 0x00, 0x00 }
};

/* DS 0x800aa228 (Map_stage1_1) */
MAP_DATA Map_stage1_1[4] = {
	{ 0x00, 0x48, 0x7e, 0x1e, 0x003d, 0x0043, 0x0036, 0x005b, 0x04, 0x00, 0x00, 0x00 },
	{ 0x00, 0x20, 0x5d, 0x26, 0x006b, 0x005f, 0x0055, 0x0080, 0x05, 0x00, 0x00, 0x00 },
	{ 0x80, 0x10, 0x18, 0x14, 0x00c7, 0x005f, 0x00c1, 0x00a6, 0x06, 0x00, 0x00, 0x00 },
	{ 0xa0, 0x10, 0x31, 0x4a, 0x00df, 0x005f, 0x00c0, 0x00a4, 0x07, 0x00, 0x00, 0x00 }
};

/* DS 0x800aa268 (Map_stage1_2) */
MAP_DATA Map_stage1_2[15] = {
	{ 0x90, 0x38, 0x36, 0x39, 0x00e3, 0x004b, 0x00db, 0x0082, 0x08, 0x00, 0x00, 0x00 },
	{ 0x80, 0x78, 0x3d, 0x3d, 0x00d8, 0x006c, 0x00d1, 0x00a5, 0x09, 0x00, 0x00, 0x00 },
	{ 0xc8, 0x68, 0x21, 0x63, 0x00cf, 0x0046, 0x00c9, 0x00a3, 0x0a, 0x01, 0x00, 0x00 },
	{ 0x80, 0x10, 0x18, 0x20, 0x00d8, 0x0080, 0x00d0, 0x009d, 0x0b, 0x00, 0x00, 0x00 },
	{ 0x00, 0x58, 0x50, 0x2d, 0x0029, 0x0049, 0x0022, 0x0087, 0x0c, 0x00, 0x00, 0x00 },
	{ 0x28, 0x20, 0x29, 0x28, 0x00b4, 0x0068, 0x00ad, 0x008d, 0x0d, 0x00, 0x01, 0x00 },
	{ 0xe8, 0x38, 0x16, 0x20, 0x00ba, 0x0070, 0x00b3, 0x008b, 0x0e, 0x00, 0x01, 0x00 },
	{ 0xd0, 0x10, 0x1d, 0x1a, 0x00b3, 0x008f, 0x00ad, 0x00a4, 0x0f, 0x00, 0x00, 0x00 },
	{ 0x28, 0x88, 0x54, 0x5a, 0x0064, 0x004d, 0x0071, 0x00a3, 0x10, 0x00, 0x00, 0x00 },
	{ 0x58, 0x38, 0x30, 0x25, 0x0048, 0x006a, 0x0041, 0x008a, 0x12, 0x00, 0x00, 0x00 },
	{ 0xa0, 0xc0, 0x21, 0x3d, 0x0040, 0x006a, 0x003b, 0x00a2, 0x13, 0x00, 0x00, 0x00 },
	{ 0x00, 0x88, 0x23, 0x3a, 0x001f, 0x006d, 0x001c, 0x00a2, 0x14, 0x00, 0x00, 0x00 },
	{ 0xc8, 0x38, 0x18, 0x28, 0x002a, 0x0076, 0x0022, 0x009a, 0x15, 0x00, 0x00, 0x00 },
	{ 0x80, 0xc0, 0x1f, 0x12, 0x00f8, 0x0097, 0x00f2, 0x00a5, 0x81, 0x00, 0x00, 0x00 },
	{ 0xa0, 0x10, 0x30, 0x1d, 0x00b3, 0x004b, 0x00ac, 0x0064, 0x39, 0x02, 0x01, 0x00 }
};

/* DS 0x800aa358 (Map_stage1_3) */
MAP_DATA Map_stage1_3[3] = {
	{ 0x00, 0x20, 0x07, 0x5a, 0x00a8, 0x004b, 0x00a1, 0x00a1, 0x17, 0x00, 0x00, 0x00 },
	{ 0x40, 0x20, 0x14, 0x1f, 0x0096, 0x008b, 0x0090, 0x00a0, 0x11, 0x00, 0x00, 0x00 },
	{ 0x08, 0x20, 0x33, 0x26, 0x0078, 0x0066, 0x0072, 0x0087, 0x80, 0x00, 0x00, 0x00 }
};

/* DS 0x800aa388 (Map_stage2_0) */
MAP_DATA Map_stage2_0[18] = {
	{ 0x00, 0x70, 0x5c, 0x5a, 0x007f, 0x005c, 0x0076, 0x00a9, 0x1e, 0x00, 0x00, 0x00 },
	{ 0x18, 0x50, 0x20, 0x19, 0x0063, 0x008b, 0x005c, 0x00a0, 0x1f, 0x00, 0x00, 0x00 },
	{ 0x80, 0x10, 0x34, 0x26, 0x004f, 0x0073, 0x0048, 0x0098, 0x20, 0x00, 0x00, 0x00 },
	{ 0x40, 0x40, 0x16, 0x1e, 0x0039, 0x007b, 0x0032, 0x0097, 0x21, 0x00, 0x00, 0x00 },
	{ 0xa8, 0x50, 0x35, 0x31, 0x002e, 0x0073, 0x0015, 0x00b4, 0x22, 0x00, 0x00, 0x00 },
	{ 0x60, 0x70, 0x39, 0x2d, 0x002e, 0x0046, 0x0028, 0x006f, 0x23, 0x00, 0x00, 0x00 },
	{ 0x80, 0x38, 0x20, 0x2e, 0x0035, 0x004d, 0x0032, 0x0078, 0x24, 0x00, 0x00, 0x00 },
	{ 0x20, 0x20, 0x1e, 0x2d, 0x0066, 0x0046, 0x005f, 0x0070, 0x25, 0x00, 0x00, 0x00 },
	{ 0x40, 0x20, 0x15, 0x1c, 0x006f, 0x0057, 0x005e, 0x0070, 0x26, 0x00, 0x00, 0x00 },
	{ 0xc0, 0x88, 0x18, 0x12, 0x004f, 0x0061, 0x0047, 0x006f, 0x27, 0x00, 0x00, 0x00 },
	{ 0xb8, 0x10, 0x40, 0x39, 0x00b3, 0x0075, 0x0098, 0x00bd, 0x28, 0x00, 0x00, 0x00 },
	{ 0x60, 0xa0, 0x3d, 0x26, 0x00bf, 0x0088, 0x00b8, 0x00a9, 0x29, 0x00, 0x00, 0x00 },
	{ 0x58, 0x30, 0x28, 0x31, 0x00cb, 0x0050, 0x00c4, 0x007d, 0x2a, 0x00, 0x00, 0x00 },
	{ 0x00, 0x20, 0x1c, 0x26, 0x00d1, 0x005b, 0x00ce, 0x007d, 0x2b, 0x00, 0x00, 0x00 },
	{ 0xe0, 0x50, 0x19, 0x25, 0x00b2, 0x0050, 0x00ac, 0x0071, 0x2c, 0x08, 0x00, 0x00 },
	{ 0xa0, 0x88, 0x19, 0x3a, 0x00f3, 0x0050, 0x00ec, 0x0084, 0x2d, 0x00, 0x00, 0x00 },
	{ 0x00, 0x48, 0x12, 0x20, 0x00f3, 0x005d, 0x00eb, 0x0079, 0x2e, 0x00, 0x00, 0x00 },
	{ 0xc0, 0xa0, 0x13, 0x12, 0x00fb, 0x009c, 0x00e8, 0x00aa, 0x82, 0x00, 0x00, 0x00 }
};

/* DS 0x800aa4a8 (Map_stage2_1) */
MAP_DATA Map_stage2_1[11] = {
	{ 0x50, 0x60, 0x16, 0x1e, 0x008c, 0x004a, 0x0071, 0x0078, 0x3a, 0x00, 0x03, 0x03 },
	{ 0x00, 0x90, 0x1e, 0x1e, 0x0021, 0x0093, 0x001b, 0x00a9, 0x3b, 0x00, 0x00, 0x01 },
	{ 0x20, 0x90, 0x31, 0x26, 0x0098, 0x0042, 0x007d, 0x0078, 0x42, 0x00, 0x03, 0x03 },
	{ 0x80, 0x10, 0x5a, 0x4d, 0x00b8, 0x0057, 0x00b2, 0x009f, 0x2f, 0x00, 0x00, 0x00 },
	{ 0x98, 0x60, 0x2a, 0x2b, 0x00e8, 0x004e, 0x00e2, 0x0075, 0x30, 0x00, 0x00, 0x00 },
	{ 0x58, 0x30, 0x21, 0x2d, 0x00c8, 0x0056, 0x00c2, 0x007f, 0x31, 0x00, 0x00, 0x00 },
	{ 0x80, 0x90, 0x11, 0x1d, 0x00b8, 0x0066, 0x009e, 0x0093, 0x32, 0x00, 0x00, 0x00 },
	{ 0x70, 0x60, 0x1e, 0x27, 0x00f0, 0x008b, 0x00ea, 0x00ae, 0x33, 0x00, 0x00, 0x00 },
	{ 0x00, 0x20, 0x4f, 0x4a, 0x006a, 0x0072, 0x0058, 0x00cf, 0x34, 0x0d, 0x00, 0x00 },
	{ 0x00, 0x70, 0x49, 0x1a, 0x0021, 0x008a, 0x001c, 0x00aa, 0x37, 0x00, 0x00, 0x01 },
	{ 0x58, 0x90, 0x1f, 0x25, 0x004b, 0x0076, 0x002f, 0x00ac, 0x38, 0x00, 0x00, 0x01 }
};

/* DS 0x800aa558 (Map_stage3_0) */
MAP_DATA Map_stage3_0[11] = {
	{ 0x60, 0x30, 0x1a, 0x43, 0x0055, 0x0087, 0x0039, 0x00d8, 0x3c, 0x00, 0x00, 0x01 },
	{ 0x30, 0x20, 0x2f, 0x20, 0x005f, 0x0047, 0x0060, 0x0063, 0x3d, 0x00, 0x00, 0x01 },
	{ 0x80, 0x40, 0x3a, 0x15, 0x0067, 0x0032, 0x0061, 0x0044, 0x3e, 0x00, 0x00, 0x01 },
	{ 0x80, 0x10, 0x4c, 0x2a, 0x008e, 0x0046, 0x0087, 0x006b, 0x3f, 0x00, 0x00, 0x00 },
	{ 0x00, 0x58, 0x20, 0x15, 0x009e, 0x0032, 0x0098, 0x0044, 0x40, 0x00, 0x00, 0x00 },
	{ 0x68, 0x78, 0x28, 0x3e, 0x00d8, 0x0066, 0x00be, 0x00b3, 0x41, 0x00, 0x00, 0x00 },
	{ 0x00, 0x20, 0x1c, 0x31, 0x0086, 0x008b, 0x006d, 0x00cb, 0x43, 0x00, 0x01, 0x00 },
	{ 0x80, 0x58, 0x3a, 0x12, 0x0086, 0x007a, 0x006c, 0x009b, 0x44, 0x00, 0x01, 0x00 },
	{ 0x30, 0x48, 0x28, 0x21, 0x0067, 0x0067, 0x004d, 0x0097, 0x45, 0x04, 0x00, 0x00 },
	{ 0xc8, 0x58, 0x0d, 0x0e, 0x005b, 0x0072, 0x0041, 0x008f, 0x46, 0x00, 0x00, 0x01 },
	{ 0xe0, 0x58, 0x0d, 0x0d, 0x00ec, 0x0087, 0x00d1, 0x00a3, 0x47, 0x00, 0x00, 0x00 }
};

/* DS 0x800aa608 (Map_stage4_0) */
MAP_DATA Map_stage4_0[6] = {
	{ 0xb0, 0x38, 0x2e, 0x1d, 0x00e8, 0x00be, 0x00e2, 0x00d6, 0x48, 0x00, 0x03, 0x00 },
	{ 0xb0, 0x10, 0x26, 0x22, 0x00dc, 0x00a6, 0x00d5, 0x00c4, 0x83, 0x00, 0x03, 0x00 },
	{ 0x38, 0x20, 0x1d, 0x32, 0x0103, 0x005e, 0x00fc, 0x008b, 0x4a, 0x00, 0x00, 0x03 },
	{ 0x80, 0x10, 0x26, 0x22, 0x00f2, 0x004e, 0x00f0, 0x006c, 0x85, 0x00, 0x00, 0x03 },
	{ 0x00, 0x20, 0x32, 0x32, 0x006d, 0x007a, 0x0045, 0x00d1, 0x51, 0x00, 0x00, 0x00 },
	{ 0x78, 0x40, 0x2d, 0x0a, 0x009e, 0x0091, 0x0097, 0x0096, 0x53, 0x00, 0x03, 0x03 }
};

/* DS 0x800aa668 (Map_stage4_1) */
MAP_DATA Map_stage4_1[13] = {
	{ 0xb0, 0x38, 0x28, 0x16, 0x00ee, 0x00be, 0x00e2, 0x00d8, 0x48, 0x00, 0x03, 0x00 },
	{ 0xb0, 0x10, 0x26, 0x22, 0x00dc, 0x00a6, 0x00d5, 0x00c4, 0x84, 0x0a, 0x03, 0x00 },
	{ 0x80, 0x10, 0x26, 0x22, 0x00f2, 0x004e, 0x00f0, 0x006c, 0x86, 0x00, 0x00, 0x03 },
	{ 0xd0, 0x58, 0x25, 0x40, 0x00d9, 0x006b, 0x00d2, 0x00a7, 0x4c, 0x00, 0x00, 0x00 },
	{ 0x00, 0x50, 0x2d, 0x3e, 0x00b1, 0x0066, 0x00aa, 0x009f, 0x4d, 0x00, 0x00, 0x00 },
	{ 0x38, 0x68, 0x39, 0x15, 0x0078, 0x0066, 0x0071, 0x0077, 0x4f, 0x00, 0x00, 0x00 },
	{ 0x00, 0x20, 0x31, 0x24, 0x006d, 0x007a, 0x0044, 0x00d1, 0x50, 0x00, 0x00, 0x00 },
	{ 0x78, 0x68, 0x4e, 0x42, 0x0042, 0x0090, 0x003b, 0x00cd, 0x52, 0x00, 0x00, 0x00 },
	{ 0xe0, 0x10, 0x19, 0x16, 0x0099, 0x00a4, 0x009b, 0x00b5, 0x54, 0x00, 0x03, 0x03 },
	{ 0x38, 0x88, 0x2d, 0x1f, 0x004c, 0x0052, 0x0047, 0x006c, 0x55, 0x00, 0x00, 0x00 },
	{ 0x38, 0x30, 0x3e, 0x2e, 0x004a, 0x0025, 0x0045, 0x004f, 0x56, 0x00, 0x00, 0x00 },
	{ 0x00, 0x98, 0x2c, 0x0a, 0x00b1, 0x00aa, 0x00aa, 0x00b0, 0x57, 0x00, 0x03, 0x03 },
	{ 0x80, 0x38, 0x22, 0x24, 0x0078, 0x00a2, 0x003c, 0x00cd, 0x58, 0x00, 0x00, 0x00 }
};

/* DS 0x800aa738 (Map_stage5_0) */
MAP_DATA Map_stage5_0[4] = {
	{ 0x40, 0x20, 0x1d, 0x0d, 0x0055, 0x0071, 0x004f, 0x0079, 0x59, 0x00, 0x00, 0x00 },
	{ 0x40, 0x38, 0x2a, 0x1a, 0x0055, 0x0064, -3, 0x007a, 0x5a, 0x00, 0x00, 0x00 },
	{ 0x00, 0x20, 0x31, 0x37, 0x007e, 0x005f, 0x0077, 0x0091, 0x5b, 0x00, 0x00, 0x00 },
	{ 0x80, 0x10, 0x37, 0x3f, 0x00ad, 0x0057, 0x00a6, 0x0091, 0x61, 0x00, 0x00, 0x00 }
};

/* DS 0x800aa778 (Map_stage5_1) */
MAP_DATA Map_stage5_1[3] = {
	{ 0x00, 0x20, 0x1a, 0x13, 0x008a, 0x007d, 0x0084, 0x008b, 0x5c, 0x00, 0x00, 0x00 },
	{ 0x80, 0x10, 0x60, 0x30, 0x0078, 0x005a, 0x0071, 0x0085, 0x5d, 0x00, 0x00, 0x00 },
	{ 0x28, 0x20, 0x1c, 0x0a, 0x00b6, 0x006d, 0x00a7, 0x0072, 0x5e, 0x00, 0x00, 0x00 }
};

/* DS 0x800aa7a8 (Map_stage5_2) */
MAP_DATA Map_stage5_2[3] = {
	{ 0x00, 0x20, 0x1a, 0x13, 0x008f, 0x0071, 0x0089, 0x007f, 0x5c, 0x00, 0x00, 0x00 },
	{ 0x80, 0x10, 0x45, 0x24, 0x007d, 0x005a, 0x0076, 0x0079, 0x5f, 0x00, 0x00, 0x00 },
	{ 0x28, 0x20, 0x18, 0x29, 0x00a9, 0x007b, 0x00a3, 0x00a3, 0x60, 0x00, 0x00, 0x00 }
};

/* DS 0x800aa7d8 (Map_stage5_3) */
MAP_DATA Map_stage5_3[2] = {
	{ 0xb0, 0x10, 0x60, 0x30, 0x0078, 0x005a, 0x0042, 0x0085, 0x62, 0x00, 0x00, 0x00 },
	{ 0x28, 0x20, 0x1c, 0x0a, 0x0087, 0x006d, 0x0078, 0x0073, 0x5e, 0x00, 0x00, 0x00 }
};

/* DS 0x800aa7f8 (Map_stage6_0) */
MAP_DATA Map_stage6_0[6] = {
	{ 0x78, 0x50, 0x3f, 0x30, 0x0082, 0x0031, 0x005a, 0x005c, 0x63, 0x00, 0x00, 0x00 },
	{ 0x60, 0x30, 0x10, 0x10, 0x005b, 0x0043, 0x0053, 0x004f, 0x64, 0x00, 0x00, 0x00 },
	{ 0xc0, 0x10, 0x19, 0x35, 0x006a, 0x0045, 0x0052, 0x0081, 0x65, 0x00, 0x00, 0x00 },
	{ 0x80, 0x10, 0x3a, 0x3a, 0x0079, 0x0079, 0x0071, 0x00ae, 0x87, 0x00, 0x00, 0x00 },
	{ 0x00, 0x20, 0x4e, 0x34, 0x00b1, 0x006a, 0x00a8, 0x0099, 0x67, 0x00, 0x00, 0x00 },
	{ 0x00, 0x58, 0x1c, 0x0a, 0x009f, 0x0044, 0x0090, 0x0049, 0x5e, 0x00, 0x00, 0x00 }
};

/* DS 0x800aa858 (Map_stage6_1) */
MAP_DATA Map_stage6_1[1] = {
	{ 0x80, 0x10, 0x42, 0x3a, 0x005c, 0x006a, 0x0057, 0x009f, 0x88, 0x00, 0x00, 0x00 }
};

/* DS 0x800aa868 (Map_stage6_2) */
MAP_DATA Map_stage6_2[1] = {
	{ 0x00, 0x20, 0x4e, 0x34, 0x0080, 0x005a, 0x007c, 0x0089, 0x68, 0x00, 0x00, 0x00 }
};

/* DS 0x800aa878 (Map_stage6_3) */
MAP_DATA Map_stage6_3[13] = {
	{ 0x80, 0x10, 0x57, 0x31, 0x007e, 0x0027, 0x006e, 0x0052, 0x69, 0x00, 0x00, 0x00 },
	{ 0x60, 0x30, 0x16, 0x1b, 0x0087, 0x0023, 0x007e, 0x003c, 0x6a, 0x00, 0x00, 0x00 },
	{ 0x00, 0x20, 0x52, 0x52, 0x0075, 0x0057, 0x006f, 0x00a4, 0x6b, 0x00, 0x00, 0x00 },
	{ 0x88, 0x88, 0x18, 0x1d, 0x003f, 0x0088, 0x0024, 0x00b5, 0x6c, 0x00, 0x00, 0x00 },
	{ 0x68, 0x78, 0x1e, 0x18, 0x0045, 0x0071, 0x002a, 0x0098, 0x6d, 0x00, 0x00, 0x00 },
	{ 0x88, 0x48, 0x34, 0x39, 0x0056, 0x0088, 0x004f, 0x00bd, 0x6e, 0x05, 0x00, 0x00 },
	{ 0xc8, 0x48, 0x35, 0x38, 0x00b2, 0x0088, 0x0066, 0x00bd, 0x6f, 0x06, 0x00, 0x00 },
	{ 0x60, 0x50, 0x1e, 0x22, 0x00cd, 0x0073, 0x00c7, 0x0090, 0x70, 0x00, 0x00, 0x00 },
	{ 0xe0, 0x10, 0x15, 0x26, 0x0089, 0x00ab, 0x0083, 0x00c2, 0x89, 0x00, 0x00, 0x00 },
	{ 0x00, 0x78, 0x2e, 0x2a, 0x009d, 0x00ab, 0x0096, 0x00d3, 0x72, 0x00, 0x00, 0x00 },
	{ 0x38, 0x78, 0x28, 0x22, 0x00cb, 0x00ab, 0x00c6, 0x00c7, 0x73, 0x00, 0x00, 0x00 },
	{ 0xa8, 0x88, 0x10, 0x10, 0x006f, 0x003b, 0x0068, 0x0047, 0x64, 0x00, 0x01, 0x01 },
	{ 0x00, 0xa8, 0x1c, 0x0a, 0x00b3, 0x003a, 0x00a4, 0x003f, 0x5e, 0x00, 0x00, 0x00 }
};

/* DS 0x800aa948 (Map_stage6_4) */
MAP_DATA Map_stage6_4[4] = {
	{ 0x80, 0x10, 0x36, 0x36, 0x0082, 0x0044, 0x0079, 0x0076, 0x75, 0x00, 0x00, 0x00 },
	{ 0x50, 0x30, 0x25, 0x1a, 0x0049, 0x003a, 0x0042, 0x0051, 0x76, 0x00, 0x00, 0x00 },
	{ 0x00, 0x58, 0x45, 0x42, 0x003e, 0x003a, 0x0038, 0x0077, 0x77, 0x00, 0x00, 0x00 },
	{ 0x00, 0x20, 0x42, 0x2c, 0x004e, 0x0068, 0x0047, 0x0090, 0x78, 0x00, 0x00, 0x00 }
};

/* DS 0x800aa988 (Map_stage6_5) */
MAP_DATA Map_stage6_5[3] = {
	{ 0x50, 0x58, 0x5f, 0x47, 0x007e, 0x0078, 0x0078, 0x00ba, 0x79, 0x07, 0x00, 0x00 },
	{ 0xc0, 0x10, 0x2e, 0x3a, 0x00bf, 0x0061, 0x00b1, 0x0096, 0x7a, 0x00, 0x02, 0x02 },
	{ 0xc0, 0x58, 0x17, 0x25, 0x0084, 0x0093, 0x007e, 0x00d4, 0x8a, 0x00, 0x00, 0x00 }
};

/* DS 0x800aa9b8 (Map_stage7_0) */
MAP_DATA Map_stage7_0[6] = {
	{ 0x78, 0x50, 0x39, 0x5a, 0x00bc, 0x0021, 0x0085, 0x009a, 0x7b, 0x00, 0x00, 0x00 },
	{ 0x00, 0x20, 0x3a, 0x3a, 0x0083, 0x0065, 0x0084, 0x009a, 0x7c, 0x00, 0x00, 0x00 },
	{ 0x40, 0x38, 0x2a, 0x29, 0x0063, 0x008a, 0x005d, 0x00ad, 0x7d, 0x00, 0x00, 0x00 },
	{ 0xc0, 0x58, 0x3f, 0x11, 0x00ae, 0x007a, 0x00a6, 0x0086, 0x7e, 0x00, 0x00, 0x00 },
	{ 0x80, 0x10, 0x6b, 0x12, 0x0043, 0x0079, 0x003d, 0x0086, 0x7f, 0x00, 0x00, 0x00 },
	{ 0x40, 0x20, 0x10, 0x0f, 0x00bb, 0x005f, 0x0050, 0x0079, 0x64, 0x00, 0x00, 0x00 }
};

/* DS 0x800aaa18 (Map_stage7_1) */
MAP_DATA Map_stage7_1[2] = {
	{ 0xc0, 0x58, 0x3f, 0x12, 0x00ae, 0x0079, 0x00a6, 0x0086, 0x7e, 0x00, 0x00, 0x00 },
	{ 0x80, 0x10, 0x6b, 0x12, 0x0043, 0x0079, 0x003d, 0x0086, 0x7f, 0x00, 0x00, 0x00 }
};

/* DS 0x800aaa38 (Map_info) */
MAP_STAGE_INFO Map_info[20] = {
	{ Map_stage1_0, 0x08, 0x00, 0x0000 },
	{ Map_stage1_1, 0x04, 0x01, 0x0001 },
	{ Map_stage2_0, 0x12, 0x02, 0x0004 },
	{ Map_stage1_2, 0x0f, 0x03, 0x0002 },
	{ Map_stage1_3, 0x03, 0x04, 0x0003 },
	{ Map_stage2_1, 0x0b, 0x05, 0x0005 },
	{ Map_stage3_0, 0x0b, 0x06, 0x0006 },
	{ Map_stage4_0, 0x06, 0x08, 0x0007 },
	{ Map_stage4_1, 0x0d, 0x07, 0x0008 },
	{ Map_stage5_0, 0x04, 0x09, 0x0009 },
	{ Map_stage5_1, 0x03, 0x0a, 0x000a },
	{ Map_stage5_2, 0x03, 0x0b, 0x000b },
	{ Map_stage5_3, 0x02, 0x0c, 0x000c },
	{ Map_stage6_0, 0x06, 0x0d, 0x000d },
	{ Map_stage6_1, 0x01, 0x0e, 0x000e },
	{ Map_stage6_2, 0x01, 0x0f, 0x000f },
	{ Map_stage6_3, 0x0d, 0x10, 0x0010 },
	{ Map_stage6_4, 0x07, 0x11, 0x0011 },
	{ Map_stage7_0, 0x06, 0x12, 0x0012 },
	{ Map_stage7_1, 0x02, 0x13, 0x0013 }
};

/* DS 0x800aaad8 (Ecg_normal_tbl) */
ECG_POINT Ecg_normal_tbl[80] = {
	{ 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 },
	{ 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0e, 0x00 }, { 0x0d, 0x00 }, { 0x0c, 0x00 },
	{ 0x0c, 0x00 }, { 0x0d, 0x02 }, { 0x0f, 0x03 }, { 0x12, 0x02 }, { 0x14, 0x00 }, { 0x10, 0x04 }, { 0x08, 0x08 }, { 0x05, 0x03 },
	{ 0x04, 0x00 }, { 0x05, 0x03 }, { 0x08, 0x07 }, { 0x0f, 0x04 }, { 0x13, 0x05 }, { 0x18, 0x03 }, { 0x1b, 0x00 }, { 0x19, 0x02 },
	{ 0x15, 0x04 }, { 0x10, 0x05 }, { 0x0e, 0x02 }, { 0x0d, 0x00 }, { 0x0e, 0x02 }, { 0x10, 0x03 }, { 0x13, 0x00 }, { 0x13, 0x00 },
	{ 0x12, 0x00 }, { 0x10, 0x02 }, { 0x0e, 0x02 }, { 0x0d, 0x00 }, { 0x0c, 0x00 }, { 0x0d, 0x00 }, { 0x0e, 0x01 }, { 0x0f, 0x00 },
	{ 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 },
	{ 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 },
	{ 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 },
	{ 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }
};

/* DS 0x800aab78 (Ecg_caution0_tbl) */
ECG_POINT Ecg_caution0_tbl[80] = {
	{ 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 },
	{ 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0e, 0x00 }, { 0x0d, 0x00 }, { 0x0c, 0x00 }, { 0x0c, 0x00 },
	{ 0x0e, 0x00 }, { 0x0d, 0x02 }, { 0x0f, 0x03 }, { 0x12, 0x02 }, { 0x14, 0x00 }, { 0x10, 0x04 }, { 0x08, 0x08 }, { 0x06, 0x02 },
	{ 0x05, 0x00 }, { 0x06, 0x02 }, { 0x08, 0x05 }, { 0x0d, 0x02 }, { 0x0f, 0x00 }, { 0x10, 0x04 }, { 0x14, 0x02 }, { 0x16, 0x00 },
	{ 0x15, 0x00 }, { 0x10, 0x05 }, { 0x0f, 0x00 }, { 0x0e, 0x00 }, { 0x0e, 0x00 }, { 0x0d, 0x00 }, { 0x0d, 0x00 }, { 0x0e, 0x00 },
	{ 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0e, 0x00 }, { 0x0e, 0x00 }, { 0x0e, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 },
	{ 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 },
	{ 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 },
	{ 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 },
	{ 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }
};

/* DS 0x800aac18 (Ecg_caution1_tbl) */
ECG_POINT Ecg_caution1_tbl[80] = {
	{ 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 },
	{ 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x10, 0x00 }, { 0x10, 0x00 }, { 0x11, 0x00 }, { 0x11, 0x00 },
	{ 0x11, 0x00 }, { 0x10, 0x00 }, { 0x0f, 0x00 }, { 0x0e, 0x00 }, { 0x0e, 0x00 }, { 0x0e, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 },
	{ 0x0f, 0x00 }, { 0x0e, 0x00 }, { 0x0b, 0x03 }, { 0x0a, 0x00 }, { 0x09, 0x00 }, { 0x0a, 0x04 }, { 0x0d, 0x03 }, { 0x10, 0x03 },
	{ 0x13, 0x00 }, { 0x14, 0x00 }, { 0x13, 0x00 }, { 0x12, 0x00 }, { 0x10, 0x02 }, { 0x0e, 0x02 }, { 0x0d, 0x00 }, { 0x0c, 0x00 },
	{ 0x0c, 0x00 }, { 0x0c, 0x00 }, { 0x0d, 0x00 }, { 0x0e, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 },
	{ 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 },
	{ 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 },
	{ 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 },
	{ 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }
};

/* DS 0x800aacb8 (Ecg_danger_tbl) */
ECG_POINT Ecg_danger_tbl[80] = {
	{ 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 },
	{ 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 },
	{ 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0e, 0x00 }, { 0x0e, 0x00 }, { 0x0d, 0x00 }, { 0x0d, 0x00 }, { 0x0e, 0x00 },
	{ 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x10, 0x00 }, { 0x11, 0x02 }, { 0x11, 0x00 }, { 0x11, 0x00 }, { 0x0e, 0x03 },
	{ 0x0a, 0x04 }, { 0x09, 0x00 }, { 0x0a, 0x02 }, { 0x0c, 0x03 }, { 0x0f, 0x00 }, { 0x10, 0x00 }, { 0x10, 0x00 }, { 0x10, 0x00 },
	{ 0x10, 0x00 }, { 0x0f, 0x00 }, { 0x0e, 0x00 }, { 0x0d, 0x00 }, { 0x0d, 0x00 }, { 0x0e, 0x00 }, { 0x0e, 0x00 }, { 0x0f, 0x00 },
	{ 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 },
	{ 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 },
	{ 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 },
	{ 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }
};

/* DS 0x800aad58 (Ecg_poison_tbl) */
ECG_POINT Ecg_poison_tbl[80] = {
	{ 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 },
	{ 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 },
	{ 0x0e, 0x01 }, { 0x0d, 0x01 }, { 0x0c, 0x01 }, { 0x0c, 0x01 }, { 0x0d, 0x02 }, { 0x0f, 0x03 }, { 0x12, 0x02 }, { 0x14, 0x01 },
	{ 0x10, 0x04 }, { 0x08, 0x08 }, { 0x05, 0x03 }, { 0x04, 0x01 }, { 0x05, 0x03 }, { 0x08, 0x07 }, { 0x0f, 0x04 }, { 0x13, 0x05 },
	{ 0x18, 0x02 }, { 0x1a, 0x01 }, { 0x19, 0x01 }, { 0x0f, 0x0a }, { 0x0e, 0x01 }, { 0x0f, 0x01 }, { 0x10, 0x02 }, { 0x12, 0x01 },
	{ 0x11, 0x01 }, { 0x0a, 0x07 }, { 0x09, 0x01 }, { 0x0a, 0x02 }, { 0x0c, 0x04 }, { 0x10, 0x01 }, { 0x11, 0x01 }, { 0x12, 0x01 },
	{ 0x12, 0x01 }, { 0x12, 0x01 }, { 0x11, 0x01 }, { 0x10, 0x01 }, { 0x0f, 0x01 }, { 0x0f, 0x01 }, { 0x0f, 0x01 }, { 0x0f, 0x01 },
	{ 0x0f, 0x01 }, { 0x0c, 0x03 }, { 0x0a, 0x02 }, { 0x09, 0x01 }, { 0x0a, 0x06 }, { 0x10, 0x03 }, { 0x13, 0x01 }, { 0x13, 0x01 },
	{ 0x11, 0x02 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 },
	{ 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }, { 0x0f, 0x00 }
};

/* Retail tables (DS addresses in ST_SUB04.H comments); contents are read-only data in retail */
static SHORT N_pos[18][2] = {{6, 24},{46, 24},{6, 54},{46, 54},{6, 84},{46, 84},{6, 114},{46, 114},{6, 144},{46, 144},{46, -14},{-46, -15},{-67, -18},{-67, -18},{-67, 2},{-67, 22},{-67, 42},{-67, 62}};	/* DS 0x800AADF8 */
static UCHAR Cursol0_char_tbl[3][4] = {{208, 0, 22, 34},{210, 0, 40, 34},{230, 0, 22, 34}};	/* DS 0x800AAE40 */
static SHORT Cursol0_pos_tbl[9][2] = {{3, 1},{3, 1},{25, 1},{3, 1},{25, 1},{65, 1},{-37, 1},{-15, 1},{25, 1}};	/* DS 0x800AAE4C */
static UCHAR Cursol1_char_tbl[3][4] = {{160, 0, 22, 30},{180, 0, 22, 30},{236, 36, 20, 20}};	/* DS 0x800AAE70 */
static SHORT Cursol1_pos_tbl[9][2] = {{5, 3},{25, 3},{15, 8},{5, 3},{65, 3},{35, 8},{-35, 3},{25, 3},{-5, 8}};	/* DS 0x800AAE7C */
static UCHAR Face_char_tbl[13][4] = {{0, 200, 39, 10},{0, 214, 39, 20},{0, 235, 39, 20},{56, 164, 39, 4},{56, 168, 39, 2},{56, 171, 39, 4},{106, 92, 4, 59},{106, 152, 4, 59},{107, 242, 16, 14},{107, 242, 16, 14},{107, 242, 16, 14},{56, 178, 7, 7},{56, 178, 7, 7}};	/* DS 0x800AAEA0 */
static UCHAR Face_subchar_tbl[10][4] = {{44, 200, 39, 10},{44, 214, 39, 40},{56, 164, 39, 4},{56, 168, 39, 2},{56, 171, 39, 4},{106, 92, 4, 59},{106, 152, 4, 59},{107, 242, 16, 14},{107, 242, 16, 14},{107, 242, 16, 14}};	/* DS 0x800AAED4 */
static SHORT Face_pos_tbl[13][2] = {{4, 4},{4, 15},{4, 35},{4, 0},{4, 14},{4, 55},{0, 0},{42, 0},{-16, 0},{-16, 16},{-16, 32},{46, 16},{46, 44}};	/* DS 0x800AAEFC */
static SHORT Face_subpos_tbl[10][2] = {{4, 101},{4, 59},{4, 56},{4, 99},{4, 111},{0, 56},{42, 56},{-16, 74},{-16, 88},{-16, 102}};	/* DS 0x800AAF30 */
static UCHAR Message_char_tbl[17][4] = {{0, 147, 83, 4},{0, 88, 128, 4},{0, 151, 83, 4},{0, 84, 128, 4},{123, 92, 5, 26},{123, 151, 5, 23},{123, 174, 5, 26},{123, 233, 5, 23},{107, 242, 8, 14},{80, 155, 16, 9},{80, 155, 16, 9},{80, 155, 16, 9},{80, 155, 16, 9},{80, 155, 16, 9},{80, 155, 16, 9},{80, 155, 16, 9},{80, 155, 16, 9}};	/* DS 0x800AAF58 */
static SHORT Message_pos_tbl[17][2] = {{0, 0},{83, 0},{0, 53},{83, 53},{0, 4},{0, 30},{206, 4},{206, 30},{211, 40},{219, 42},{235, 42},{251, 42},{267, 42},{283, 42},{299, 42},{315, 42},{331, 42}};	/* DS 0x800AAF9C */
static UCHAR Frame_char_tbl[17][4] = {{0, 147, 83, 4},{0, 72, 128, 12},{0, 151, 83, 4},{0, 84, 128, 4},{123, 92, 5, 82},{123, 174, 5, 82},{123, 92, 5, 59},{123, 174, 5, 59},{107, 242, 8, 14},{80, 155, 16, 9},{80, 155, 16, 9},{80, 155, 16, 9},{80, 155, 16, 9},{80, 155, 16, 9},{80, 155, 16, 9},{80, 155, 16, 9},{80, 155, 16, 9}};	/* DS 0x800AAFE0 */
static SHORT Frame_pos_tbl[17][2] = {{0, 0},{83, -8},{0, 85},{83, 85},{0, 4},{206, 4},{0, 86},{206, 86},{211, 132},{219, 134},{235, 134},{251, 134},{267, 134},{283, 134},{299, 134},{315, 134},{331, 134}};	/* DS 0x800AB024 */
static UCHAR Menu0_char_tbl[8][4] = {{0, 46, 47, 10},{48, 46, 47, 10},{96, 46, 47, 10},{144, 46, 47, 10},{0, 164, 52, 12},{3, 164, 49, 12},{3, 164, 49, 12},{3, 164, 52, 12}};	/* DS 0x800AB068 */
static SHORT Menu0_pos_tbl[8][2] = {{53, 1},{102, 1},{151, 1},{200, 1},{49, 0},{101, 0},{150, 0},{199, 0}};	/* DS 0x800AB088 */
static UCHAR Menu1_char_tbl[9][4] = {{192, 56, 48, 16},{144, 56, 48, 16},{96, 56, 48, 16},{48, 56, 48, 16},{0, 176, 56, 13},{0, 189, 56, 21},{0, 189, 56, 21},{0, 189, 56, 21},{0, 189, 56, 21}};	/* DS 0x800AB0A8 */
static SHORT Menu1_pos_tbl[9][2] = {{4, 77},{4, 56},{4, 35},{4, 14},{0, 0},{0, 13},{0, 34},{0, 55},{0, 76}};	/* DS 0x800AB0CC */
static UCHAR Itemlist_char_tbl[7][4] = {{80, 30, 40, 30},{0, 0, 80, 60},{0, 211, 50, 41},{0, 140, 90, 3},{0, 143, 90, 4},{113, 92, 5, 150},{118, 92, 5, 150}};	/* DS 0x800AB0F0 */
static SHORT Itemlist_pos_tbl[7][2] = {{45, -35},{5, 3},{40, -41},{0, 0},{0, 153},{0, 3},{85, 3}};	/* DS 0x800AB10C */
static UCHAR Equip_char_tbl[7][4] = {{0, 150, 80, 30},{0, 0, 40, 30},{0, 155, 80, 3},{0, 158, 80, 6},{91, 164, 5, 39},{96, 164, 5, 39},{50, 211, 11, 39}};	/* DS 0x800AB128 */
static SHORT Equip_pos_tbl[7][2] = {{5, 6},{5, 6},{5, 36},{5, 0},{0, 0},{85, 0},{-7, 0}};	/* DS 0x800AB144 */
/* DS 0x800ab160 (Ecg_col_tbl) */
UCHAR Ecg_col_tbl[5][6] = {
	{ 0x20, 0xff, 0x20, 0x01, 0x08, 0x01 },
	{ 0xff, 0xff, 0x20, 0x08, 0x08, 0x01 },
	{ 0xff, 0x80, 0x20, 0x08, 0x04, 0x01 },
	{ 0xff, 0x20, 0x20, 0x08, 0x01, 0x01 },
	{ 0xff, 0x20, 0xff, 0x08, 0x01, 0x08 }
};

/* DS 0x800ab180 (Ecg_line_tbl) */
ECG_POINT* Ecg_line_tbl[5] = {
	Ecg_normal_tbl, Ecg_caution0_tbl, Ecg_caution1_tbl, Ecg_danger_tbl,
	Ecg_poison_tbl
};

static UCHAR ECG_char_tbl[2][4] = {{0, 92, 99, 46},{0, 0, 46, 11}};	/* DS 0x800AB194 */
static UCHAR Itemget_char[8][4] = {{62, 201, 27, 20},{62, 221, 27, 20},{90, 218, 7, 19},{90, 218, 7, 19},{90, 218, 7, 19},{90, 218, 7, 19},{90, 218, 7, 19},{98, 218, 12, 19}};	/* DS 0x800AB19C */
/* DS 0x800AB1BC (Itemget_pos_tbl): not read by a main-executable code reference found by lui-pair scan; the mockup declares it static in ST_SUB04.C */
static SHORT Itemget_pos_tbl[8][2] __attribute__ ((unused)) = {{148, 90},{175, 90},{150, 130},{158, 130},{166, 130},{174, 130},{182, 130},{190, 130}};
static LONG v_p[3] = {0, 550, 1600};	/* DS 0x800AB1DC */
static LONG v_r[3] = {0, 0, 0};	/* DS 0x800AB1E8 */
static VECTOR pp = {0, 0, 0, 0};	/* DS 0x800AB1F4 */

/* Position word used by print_num: x in the high half, y in the low half (retail adds them inline) */
#define St_num_pos(x, y)	((ULONG)((x) * 0x10000 + y))

/* Mode word for print_num: the item's Num_col, with 10 in bits 16-23 when Num_col bit 7 is set (retail negates the bit and masks with 10) */
#define St_num_mode(col)	((ULONG)(col) | ((-((ULONG)(col) >> 7) & 10) << 16))

/* Set up the 160 number sprites: grey tint (0x80) and an 8 x 9 pixel size. */
/* DS 0x80072c1c (St_init_disp_num) */
/* STRICT */
VOID St_init_disp_num(VOID)
{
	register SPRT *sp;
	register ULONG i;

	sp = (SPRT *)0x80199600;	/* St_num_sprt (DS 0x80199600) */
	i = 160;
	do {
		i--;
		setSprt(sp);
		sp->r0 = 0x80;
		sp->g0 = 0x80;
		sp->b0 = 0x80;
		sp->w = 8;
		sp->h = 9;
		sp++;
	} while (i != 0);
}


/* DS 0x80072c6c (St_disp_num) */
/* STRICT */
VOID St_disp_num(VOID)
{
	register SPRT *sp;
	register STATUS *pSt;
	register ITEM_WORK *i_work;
	register ITEM_DATA *i_data;
	register ULONG i, pps, per;
	register LONG add;

	sp = (SPRT *)0x80199600;	/* St_num_sprt (DS 0x80199600) */
	pSt = &St;
	i_data = Item_data_tbl;
	i = 13;
	pps = 0;

	if (G.Cbuf_id != 0) {
		sp = (SPRT *)0x80199600 + 1;	/* St_num_sprt + 1 */
	}
	/* Slots 12 down to 0: Item_work has 11 entries, so slots 11 and 12 read the first two Item_boxwork entries. */
	do {
		i--;
		i_work = &G.SaveData.Item_work[i];
		per = (i_data[i_work->Id].Item_num_col & 0x80) ? 10 : 0;
		if (i_work->Size == 2 || i >= G.SaveData.Max_item_num) {
			sp += 8;
		} else {
			sp = (SPRT *)print_num(sp, i_work->Num, ((N_pos[i][0] + pSt->Itemlist_pos_x) << 16) + N_pos[i][1] + pSt->Itemlist_pos_y, i_data[i_work->Id].Item_num_col | (per << 16));
		}
	} while (i != 0);

	i_work = &G.SaveData.Item_work[pSt->Equip_item_no];
	if (pSt->Equip_item_no != 0x80) {
		per = (i_data[i_work->Id].Item_num_col & 0x80) ? 10 : 0;
		if (i_work->Size == 0) {
			pps = 20;
		}
		if (pSt->St_type == 1) {
			pps += 54;
		}
		sp = (SPRT *)print_num(sp, i_work->Num, ((N_pos[11][0] + pSt->Itemlist_pos_x + pps) << 16) + (N_pos[11][1] + pSt->Itemlist_pos_y), i_data[i_work->Id].Item_num_col | (per << 16));
	} else {
		sp += 8;
	}

	if (pSt->St_type == 1) {
		if (pSt->Sub_rtn1 == 3) {
			i_work = &G.SaveData.Item_boxwork[(pSt->Ibox_sel + 5) & 0x3f];
			add = 0x52;
		}
		if (pSt->Sub_rtn1 == 2) {
			i_work = &G.SaveData.Item_boxwork[(pSt->Ibox_sel - 1) & 0x3f];
			add = -0x26;
		}
		per = (i_data[i_work->Id].Item_num_col & 0x80) ? 10 : 0;
		if (pSt->Sub_rtn1 == 2 || pSt->Sub_rtn1 == 3) {
			sp = (SPRT *)print_num(sp, i_work->Num, ((N_pos[i + 12][0] + pSt->Itemlist_pos_x) << 16) + (pSt->Itemlist_pos_y + pSt->Ibox_moxe + add), i_data[i_work->Id].Item_num_col | (per << 16));
		}

		i = 5;
		do {
			i--;
			i_work = &G.SaveData.Item_boxwork[(pSt->Ibox_sel + i) & 0x3f];
			per = (i_data[i_work->Id].Item_num_col & 0x80) ? 10 : 0;
			sp = (SPRT *)print_num(sp, i_work->Num, ((N_pos[i + 13][0] + pSt->Itemlist_pos_x) << 16) + N_pos[i + 13][1] + pSt->Itemlist_pos_y + pSt->Ibox_moxe, i_data[i_work->Id].Item_num_col | (per << 16));
		} while (i != 0);
	}
	AddPrim(&G.Ot0[G.Cbuf_id][3], &St.Dmode[13][G.Cbuf_id]);
}

/* Draw a number as digit sprites. The value is split into four decimal digits; mode bits decide whether
 * leading zeros are blanked. Each digit sprite is 7 pixels to the right of the last one, and every sprite is
 * linked into the ordering table at slot 3 of the current buffer. Mode 4 only skips the sprite slots. An input
 * of 0xff draws blank characters instead of digits. The return value is the next free sprite. */
/* DS 0x8007300c (print_num) */
ULONG print_num(SPRT *sp, ULONG in, ULONG pos, ULONG mode)
{
	static UCHAR num[4];
	register ULONG *pOt;
	register ULONG j;
	register ULONG offset_x;

	pOt = &G.Ot0[G.Cbuf_id][3];
	offset_x = 0;
	if ((mode & 0x7F) == 4) {
		return (ULONG)(sp + 8);
	}
	if (in != 255) {	/* 255 shows the dash pair */
		num[3] = in / 100;
		num[2] = in % 100 / 10;
		num[1] = in % 100 % 10;
		num[0] = mode >> 16;
	}
	if (in == 255 || mode & 0x10) {
		j = 2;
		do {
			j--;
			sp->x0 = (pos >> 16) + offset_x;
			sp->y0 = pos;
			sp->u0 = 0x60 - j * 8;
			sp->v0 = 0x1A;
			sp->clut = GetClut(256, (mode & 0xF) + 0x1EC);
			AddPrim(pOt, sp);
			offset_x += 7;
			sp += 2;
		} while (j);
		sp += 4;
	} else {
		j = 4;
		do {
			j--;
			if (num[3] == 0) {
				if (j == 3) goto next;
				if (num[2] == 0 && j == 2) goto next;
			}
			if (num[0] == 0 && j == 0) goto next;
			sp->x0 = (pos >> 16) + offset_x;
			sp->y0 = pos;
			sp->u0 = num[j] << 3;
			sp->v0 = 0x1A;
			sp->clut = GetClut(256, (mode & 0xF) + 0x1EC);
			AddPrim(pOt, sp);
			offset_x += 7;
next:
			sp += 2;
		} while (j);
	}
	return (ULONG)sp;
}

/* DS 0x80073250 (St_init_disp_cursol0) */
/* STRICT */
VOID St_init_disp_cursol0(VOID)
{
	register SPRT *sp;
	register ULONG clut;
	register STATUS *pSt;
	register ULONG i;
	register ULONG j;

	sp = (SPRT *)0x8019bc00;	/* St_cursol0_sprt (DS 0x8019bc00) */
	pSt = &St;
	clut = GetClut(0x100, 0x1eb);
	i = 3;
	do {
		i--;
		j = 2;
		do {
			setSprt(sp);
			sp->r0 = 0x80;
			sp->g0 = 0x80;
			sp->b0 = 0x80;
			sp->u0 = Cursol0_char_tbl[i][0];
			sp->v0 = Cursol0_char_tbl[i][1];
			sp->w = Cursol0_char_tbl[i][2];
			sp->h = Cursol0_char_tbl[i][3];
			sp->clut = clut;
			sp++;
			j--;
		} while (j != 0);
	} while (i != 0);
	pSt->Mcursol0 = 0;
	pSt->blink_sw0 = 0;
	pSt->blink_timer0 = 0x32;
	pSt->Add_cp_y0 = 0;
	pSt->Add_cp_x0 = 0;
	pSt->Y0 = 0;
	pSt->X0 = 0;
}

/* DS 0x80073350 (St_disp_cursol0) */
/* STRICT */
VOID St_disp_cursol0(register ULONG type)
{
	register SPRT *sp;
	register ULONG *ot;
	register STATUS *pSt;
	register LONG x;
	register LONG y;
	register ULONG i;
	register ULONG blink;
	/* im keeps Icursol_main zero-extended in one register: retail compares, masks and shifts it without andi 0xff */
	register ULONG im;

	sp = (SPRT *)0x8019bc00;	/* St_cursol0_sprt (DS 0x8019bc00) */
	i = 3;
	ot = &G.Ot0[G.Cbuf_id][2];
	pSt = &St;
	x = St.Itemlist_pos_x + (signed char)St.X0;
	y = St.Itemlist_pos_y + (signed char)St.Y0;
	type *= 3;
	if (St.Sub_rtn1 != 0) {
		blink = 0x3c;
	} else if (St.blink_sw0 != 0) {
		if (St.blink_timer0 < 0x32) {
			St.blink_sw0 = 0;
		}
		blink = St.blink_timer0 - 3;
	} else {
		if (St.blink_timer0 > 0x78) {
			St.blink_sw0 = 1;
		}
		blink = St.blink_timer0 + 3;
	}
	St.blink_timer0 = blink;
	im = pSt->Icursol_main;
	if (im == 10) {
		x += 0x28;
		y -= 0x26;
	} else {
		x += (im & 1) * 0x28;
		y += (im >> 1) * 0x1e;
	}
	if (G.Cbuf_id != 0) {
		sp++;
	}
	do {
		i--;
		sp->x0 = Cursol0_pos_tbl[i + type][0] + x;
		sp->y0 = Cursol0_pos_tbl[i + type][1] + y;
		sp->r0 = pSt->blink_timer0;
		sp->g0 = pSt->blink_timer0;
		sp->b0 = pSt->blink_timer0;
		AddPrim(ot, sp);
		sp += 2;
	} while (i != 0);
	AddPrim(ot, &St.Dmode[0x8][G.Cbuf_id]);
}

/* DS 0x80073578 (St_init_disp_cursol1) */
/* STRICT */
VOID St_init_disp_cursol1(VOID)
{
	register SPRT *sp;
	register ULONG clut;
	register STATUS *pSt;
	register ULONG i;
	register ULONG j;

	sp = (SPRT *)0x8019bd00;	/* St_cursol1_sprt (DS 0x8019bd00) */
	clut = GetClut(0x100, 0x1eb);
	pSt = &St;
	i = 2;
	do {
		i--;
		j = 2;
		do {
			setSprt(sp);
			sp->r0 = 0x80;
			sp->g0 = 0x80;
			sp->b0 = 0x80;
			sp->u0 = Cursol1_char_tbl[i][0];
			sp->v0 = Cursol1_char_tbl[i][1];
			sp->w = Cursol1_char_tbl[i][2];
			sp->h = Cursol1_char_tbl[i][3];
			sp->clut = clut;
			sp++;
			j--;
		} while (j != 0);
	} while (i != 0);
	pSt->blink_sw1 = 0;
	pSt->blink_timer1 = 0x50;
	pSt->Add_cp_y1 = 0;
	pSt->Add_cp_x1 = 0;
	pSt->Y1 = 0;
	pSt->X1 = 0;
	pSt->Mcursol1 = pSt->Mcursol0;
}

/* DS 0x80073674 (St_disp_cursol1) */
/* STRICT */
VOID St_disp_cursol1(register ULONG type)
{
	register SPRT *sp;
	register ULONG *ot;
	register STATUS *pSt;
	register LONG x;
	register LONG y;
	register ULONG i;
	register ULONG blink;
	/* im keeps Icursol_sub zero-extended in one register: retail compares, masks and shifts it without andi 0xff */
	register ULONG im;

	sp = (SPRT *)0x8019bd00;	/* St_cursol1_sprt (DS 0x8019bd00) */
	i = 2;
	ot = &G.Ot0[G.Cbuf_id][2];
	pSt = &St;
	x = St.Itemlist_pos_x + (signed char)St.X1;
	y = St.Itemlist_pos_y + (signed char)St.Y1;
	type *= 3;
	if (St.blink_sw1 != 0) {
		if (St.blink_timer1 < 0x46) {
			St.blink_sw1 = 0;
		}
		blink = St.blink_timer1 - 3;
	} else {
		if (St.blink_timer1 > 0x7c) {
			St.blink_sw1 = 1;
		}
		blink = St.blink_timer1 + 3;
	}
	St.blink_timer1 = blink;
	im = pSt->Icursol_sub;
	if (im == 10) {
		x += 0x28;
		y -= 0x26;
	} else {
		x += (im & 1) * 0x28;
		y += (im >> 1) * 0x1e;
	}
	if (G.Cbuf_id != 0) {
		sp++;
	}
	do {
		i--;
		sp->x0 = Cursol1_pos_tbl[i + type][0] + x;
		sp->y0 = Cursol1_pos_tbl[i + type][1] + y;
		sp->r0 = pSt->blink_timer1;
		sp->g0 = pSt->blink_timer1;
		sp->b0 = pSt->blink_timer1;
		AddPrim(ot, sp);
		sp += 2;
	} while (i != 0);
	AddPrim(ot, &St.Dmode[0x9][G.Cbuf_id]);
}

/* DS 0x80073880 (St_init_disp_face) */
/* STRICT */
VOID St_init_disp_face(VOID)
{
	register SPRT *sp;
	register ULONG clut;
	register ULONG i;
	register ULONG j;

	sp = (SPRT *)0x80198700;	/* St_face_sprt (DS 0x80198700) */
	clut = GetClut(0, 0x1e4);
	i = 13;
	if (G.Player.Id == 13) {
		Face_char_tbl[0][0] = 0x2a;
		Face_char_tbl[2][0] = 0;
		Face_char_tbl[1][0] = 0;
		Face_char_tbl[2][1] = 0xb4;
		Face_char_tbl[1][1] = 0xb4;
		Face_char_tbl[0][1] = 0xb4;
	} else {
		if (G.Player.Id >= 14) {
			Face_char_tbl[2][0] = 0x2c;
			Face_char_tbl[1][0] = 0x2c;
			Face_char_tbl[0][0] = 0x2c;
		} else if (G.Player.Id == 12) {
			Face_char_tbl[2][0] = 0x58;
			Face_char_tbl[1][0] = 0x58;
			Face_char_tbl[0][0] = 0x58;
		} else {
			Face_char_tbl[2][0] = 0;
			Face_char_tbl[1][0] = 0;
			Face_char_tbl[0][0] = 0;
		}
		Face_char_tbl[0][1] = 200;
		Face_char_tbl[1][1] = 0xd6;
		Face_char_tbl[2][1] = 0xeb;
	}
	do {
		i--;
		j = 2;
		do {
			setSprt(sp);
			sp->r0 = 0x80;
			sp->g0 = 0x80;
			sp->b0 = 0x80;
			sp->u0 = Face_char_tbl[i][0];
			sp->v0 = Face_char_tbl[i][1];
			sp->w = Face_char_tbl[i][2];
			sp->h = Face_char_tbl[i][3];
			sp->clut = clut;
			sp++;
			j--;
		} while (j != 0);
	} while (i != 0);
	sp = (SPRT *)0x80198a00;	/* St_face_sprt2 (DS 0x80198a00) */
	i = 10;
	do {
		i--;
		j = 2;
		do {
			setSprt(sp);
			sp->r0 = 0x80;
			sp->g0 = 0x80;
			sp->b0 = 0x80;
			sp->u0 = Face_subchar_tbl[i][0];
			sp->v0 = Face_subchar_tbl[i][1];
			sp->w = Face_subchar_tbl[i][2];
			sp->h = Face_subchar_tbl[i][3];
			sp->clut = clut;
			sp++;
			j--;
		} while (j != 0);
	} while (i != 0);
}

/* DS 0x80073ab0 (St_disp_face) */
/* STRICT */
VOID St_disp_face(VOID)
{
	register SPRT *sp;
	register SPRT *sp2;
	register ULONG *ot;
	register ULONG j;
	register ULONG k;
	register LONG sx;
	register LONG sy;
	register LONG x1;
	register LONG y1;

	sp = (SPRT *)0x80198700;	/* St_face_sprt (DS 0x80198700) */
	sp2 = (SPRT *)0x80198a00;	/* St_face_sprt2 (DS 0x80198a00) */
	j = 13;
	k = 10;
	ot = &G.Ot0[G.Cbuf_id][6];
	sx = St.Status_pos_x - 0x33;
	sy = St.Status_pos_y - 0xd;
	x1 = St.Sub_pos_x + sx;
	y1 = St.Sub_pos_y + sy + 6;
	if (G.Cbuf_id != 0) {
		sp = (SPRT *)0x80198714;
	}
	do {
		j--;
		sp->x0 = Face_pos_tbl[j][0] + sx;
		sp->y0 = Face_pos_tbl[j][1] + sy;
		AddPrim(ot, sp);
		sp += 2;
	} while (j > 3);
	if (St.St_type == 0 && (G.Status_flg & STAT_SUB_PLAYER) != 0) {
		do {
			k--;
			sp2->x0 = Face_subpos_tbl[k][0] + x1;
			sp2->y0 = Face_subpos_tbl[k][1] + y1;
			AddPrim(ot, sp2);
			sp2 += 2;
		} while (k > 2);
	}
	AddPrim(ot, &St.Dmode[6][G.Cbuf_id]);
	do {
		j--;
		sp->x0 = Face_pos_tbl[j][0] + sx;
		sp->y0 = Face_pos_tbl[j][1] + sy;
		sp->clut = GetClut(0, 0x1e6);
		AddPrim(ot, sp);
		sp += 2;
	} while (j != 0);
	if (St.St_type == 0 && (G.Status_flg & STAT_SUB_PLAYER) != 0) {
		do {
			k--;
			sp2->x0 = Face_subpos_tbl[k][0] + x1;
			sp2->y0 = Face_subpos_tbl[k][1] + y1;
			sp2->clut = GetClut(0, 0x1e6);
			AddPrim(ot, sp2);
			sp2 += 2;
		} while (k != 0);
	}
	AddPrim(ot, &St.Dmode[0x11][G.Cbuf_id]);
}

/* DS 0x80073da0 (St_init_disp_message) */
/* STRICT */
VOID St_init_disp_message(VOID)
{
	register POLY_F4 *pf4;
	register SPRT *sp;
	register STATUS *pSt;
	register ULONG clut;
	register LONG i;
	register LONG j;

	pf4 = (POLY_F4 *)0x8019b200;	/* St_message_f4 (DS 0x8019b200) */
	sp = (SPRT *)0x8019b280;	/* St_message_sprt (DS 0x8019b280) */
	pSt = &St;
	clut = GetClut(0, 0x1e4);
	i = 17;
	do {
		i--;
		j = 2;
		do {
			setSprt(sp);
			sp->r0 = 0x80;
			sp->g0 = 0x80;
			sp->b0 = 0x80;
			sp->u0 = Message_char_tbl[i][0];
			sp->v0 = Message_char_tbl[i][1];
			sp->w = Message_char_tbl[i][2];
			sp->h = Message_char_tbl[i][3];
			sp->clut = clut;
			sp++;
			j--;
		} while (j != 0);
	} while (i != 0);
	i = 2;
	do {
		i--;
		setPolyF4(pf4);
		setSemiTrans(pf4, 1);
		pf4->r0 = 0x10;
		pf4->g0 = 0x10;
		pf4->b0 = 0x10;
		pf4++;
	} while (i != 0);
	pSt->Message_pos_x = 7;
	pSt->Message_pos_y = 0xaa;
}

/* DS 0x80073ed0 (St_disp_message) */
/* STRICT */
VOID St_disp_message(VOID)
{
	register SPRT *sp;
	register POLY_F4 *pf4;
	register ULONG *ot;
	register LONG j;
	register LONG x;
	register LONG y;

	x = St.Message_pos_x;
	y = St.Message_pos_y;
	ot = &G.Ot0[G.Cbuf_id][6];
	pf4 = (POLY_F4 *)0x8019b200;	/* St_message_f4 (DS 0x8019b200) */
	sp = (SPRT *)0x8019b280;	/* St_message_sprt (DS 0x8019b280) */
	if (G.Cbuf_id != 0) {
		pf4 = (POLY_F4 *)0x8019b218;
		sp = (SPRT *)0x8019b294;
	}
	j = 17;
	do {
		j--;
		sp->x0 = Message_pos_tbl[j][0] + x;
		sp->y0 = Message_pos_tbl[j][1] + y;
		AddPrim(ot, sp);
		sp += 2;
	} while (j != 0);
	pf4->x0 = x;
	pf4->y0 = y;
	pf4->x1 = x + 212;
	pf4->y1 = y;
	pf4->x2 = x;
	pf4->y2 = y + 53;
	pf4->x3 = x + 212;
	pf4->y3 = y + 53;
	AddPrim(ot, pf4);
	AddPrim(ot, &St.Dmode[5][G.Cbuf_id]);
}

/* DS 0x80074014 (St_init_disp_frame) */
/* STRICT */
VOID St_init_disp_frame(ULONG type)
{
	register SPRT *sp;
	register POLY_F4 *pf4;
	register ULONG clut;
	register ULONG i;
	register ULONG j;
	register STATUS *status;

	status = &St;
	pf4 = (POLY_F4 *)0x80198c00;	/* St_frame_f4 (DS 0x80198c00) */
	sp = (SPRT *)0x80198c80;	/* St_frame_sprt (DS 0x80198c80) */
	clut = GetClut(0, 0x1e4);
	i = 6;
	if (type != 0) {
		i = 0x11;
	}
	do {
		i--;
		j = 2;
		do {
			setSprt(sp);
			sp->r0 = 0x80;
			sp->g0 = 0x80;
			sp->b0 = 0x80;
			sp->u0 = Frame_char_tbl[i][0];
			sp->v0 = Frame_char_tbl[i][1];
			sp->w = Frame_char_tbl[i][2];
			sp->h = Frame_char_tbl[i][3];
			sp->clut = clut;
			sp++;
			j--;
		} while (j != 0);
	} while (i != 0);
	i = 2;
	do {
		i--;
		setPolyF4(pf4);
		setSemiTrans(pf4, 1);
		pf4->r0 = 0x10;
		pf4->g0 = 0x40;
		pf4->b0 = 0x10;
		pf4++;
	} while (i != 0);
	status->Frame_pos_x = 7;
	status->Frame_pos_y = 0x4e;
}

/* DS 0x80074160 (St_disp_frame) */
/* STRICT */
VOID St_disp_frame(ULONG type)
{
	register SPRT *sp;
	register POLY_F4 *pf4;
	register ULONG *ot;
	register ULONG i;
	register ULONG x;
	register ULONG y;
	register ULONG h_add;

	pf4 = (POLY_F4 *)0x80198c00;	/* DS 0x80198c00 (St_frame_f4 buffer) */
	sp = (SPRT *)0x80198c80;	/* DS 0x80198c80 (St_frame_sprt buffer) */
	i = 6;
	x = St.Frame_pos_x;
	y = St.Frame_pos_y;
	ot = &G.Ot0[G.Cbuf_id][6];
	if (type != 0) {
		i = 17;
		h_add = 0x93;
		Frame_pos_tbl[2][1] = Frame_pos_tbl[3][1] = 0x91;
	} else {
		h_add = 0x5a;
		Frame_pos_tbl[2][1] = Frame_pos_tbl[3][1] = 0x55;
	}
	if (G.Cbuf_id != 0) {
		pf4++;
		sp++;
	}
	do {
		i--;
		sp->x0 = Frame_pos_tbl[i][0] + x;
		sp->y0 = Frame_pos_tbl[i][1] + y;
		AddPrim(ot, sp);
		sp += 2;
	} while (i != 0);
	pf4->x0 = x;
	pf4->y0 = y;
	pf4->x1 = x + 0xd2;
	pf4->y1 = y;
	pf4->x2 = x;
	pf4->y2 = y + h_add;
	pf4->x3 = x + 0xd2;
	pf4->y3 = y + h_add;
	if (type == 0) {
		AddPrim(ot, pf4);
	}
	AddPrim(ot, &St.Dmode[4][G.Cbuf_id]);
}

/* DS 0x80074300 (St_init_disp_menu0) */
/* STRICT */
VOID St_init_disp_menu0(VOID)
{
	register SPRT *sp;
	register STATUS *pSt;
	register ULONG clut;
	register LONG i;
	register LONG j;

	sp = (SPRT *)0x8019b800;	/* St_menu0_sprt (DS 0x8019b800) */
	pSt = &St;
	clut = GetClut(0, 0x1e4);
	i = 8;
	do {
		i--;
		j = 2;
		do {
			setSprt(sp);
			sp->r0 = 0x80;
			sp->g0 = 0x80;
			sp->b0 = 0x80;
			sp->u0 = Menu0_char_tbl[i][0];
			sp->v0 = Menu0_char_tbl[i][1];
			sp->w = Menu0_char_tbl[i][2];
			sp->h = Menu0_char_tbl[i][3];
			sp->clut = clut;
			sp++;
			j--;
		} while (j != 0);
	} while (i != 0);
	pSt->Menu0_pos_x = 0x3b;
	pSt->Menu0_pos_y = 0x10;
	pSt->Mcursol0 = 2;
}

/* DS 0x800743f8 (St_disp_menu0) */
VOID St_disp_menu0(VOID)
{
	UINT y;
	register UINT i;
	SPRT *sp;
	LONG x;
	register ULONG *ot;

	x = St.Menu0_pos_x;
	y = St.Menu0_pos_y;
	ot = &G.Ot0[G.Cbuf_id][2];
	sp = (SPRT *)0x8019b800;	/* St_menu0_sprt (DS 0x8019b800) */
	i = 8;
	if (G.Cbuf_id != 0) {
		sp++;	/* buffer 1 uses the odd SPRT slots (the loops step by two), so it starts one SPRT (0x14 bytes) further on */
	}
	do {
		i--;
		sp->x0 = Menu0_pos_tbl[i][0] + x;
		sp->y0 = Menu0_pos_tbl[i][1] + y;
		AddPrim(ot, sp);
		sp += 2;
	} while (i > 4);
	AddPrim(ot, &St.Dmode[1][G.Cbuf_id]);
	do {
		i--;
		/* The grey (0x28) store is written in the St_type branch and again in the non-cursor branch, as in
		   retail. The St_type branch is tested first, so the 0x28 constant is loaded before 0x80. */
		if (St.St_type != 0) {
			sp->r0 = 0x28;
			sp->g0 = 0x28;
			sp->b0 = 0x28;
		} else {
			if (St.Mcursol0 == i) {
				if (St.Sub_rtn0 >= 3) {
					sp->r0 = 0x80;
					sp->g0 = 0x40;
					sp->b0 = 0x40;
				} else {
					sp->r0 = 0x80;
					sp->g0 = 0x80;
					sp->b0 = 0x80;
				}
			} else {
				sp->r0 = 0x28;
				sp->g0 = 0x28;
				sp->b0 = 0x28;
			}
		}
		sp->x0 = Menu0_pos_tbl[i][0] + x;
		sp->y0 = Menu0_pos_tbl[i][1] + y;
		sp->clut = GetClut(0x100, 0x1f0);
		AddPrim(ot, sp);
		sp += 2;
	} while (i != 0);
	AddPrim(ot, &St.Dmode[0xb][G.Cbuf_id]);
}

/* DS 0x80074610 (St_init_disp_menu1) */
/* STRICT */
VOID St_init_disp_menu1(register ULONG ctype, register ULONG wtype)
{
	register SPRT *sp;
	register ULONG clut;
	register ULONG i;
	register ULONG j;
	register ULONG code;

	sp = (SPRT *)0x8019ba00;	/* St_menu1_sprt (DS 0x8019ba00) */
	clut = GetClut(0, 0x1e4);
	i = (wtype != 0) ? 9 : 8;
	if ((ctype & 1) != 0) {
		Menu1_char_tbl[3][0] = 0;
	} else {
		Menu1_char_tbl[3][0] = 0x30;
	}
	if ((ctype & 2) != 0) {
		Menu1_char_tbl[0][0] = 0x68;
		Menu1_char_tbl[0][1] = 0x13;
	} else {
		Menu1_char_tbl[0][0] = 0xc0;
		Menu1_char_tbl[0][1] = 0x38;
	}
	do {
		i--;
		j = 2;
		do {
			setSprt(sp);
			sp->r0 = 0x80;
			sp->g0 = 0x80;
			sp->b0 = 0x80;
			sp->u0 = Menu1_char_tbl[i][0];
			sp->v0 = Menu1_char_tbl[i][1];
			sp->w = Menu1_char_tbl[i][2];
			sp->h = Menu1_char_tbl[i][3];
			sp->clut = clut;
			sp++;
			j--;
		} while (j != 0);
	} while (i > 4);
	clut = GetClut(0x100, 0x1ea);
	code = 0x64;	/* retail keeps the SPRT code byte in a register for the cursor loop */
	do {
		i--;
		j = 2;
		do {
			setlen(sp, 4);
			setcode(sp, code);
			if (i == (LONG)St.Mcursol1) {
				sp->r0 = 0x40;
				sp->g0 = 0x40;
			} else {
				sp->r0 = 0x80;
				sp->g0 = 0x80;
			}
			sp->b0 = 0x80;
			sp->u0 = Menu1_char_tbl[i][0];
			sp->v0 = Menu1_char_tbl[i][1];
			sp->w = Menu1_char_tbl[i][2];
			sp->h = Menu1_char_tbl[i][3];
			GetClut(0x100, 0x1ea);	/* retail calls GetClut again here and discards the result */
			sp->clut = clut;
			sp++;
			j--;
		} while (j != 0);
	} while (i != 0);
	St.Menu1_pos_x = 0xa2;
	St.Menu1_pos_y = 0x46;
	St.Mcursol1 = 3;
}

/* DS 0x80074888 (St_disp_menu1) */
/* STRICT */
VOID St_disp_menu1(register ULONG wtype)
{
	register SPRT *sp;
	register ULONG *ot;
	register ULONG i;
	register LONG x;
	register LONG y;
	register ULONG cursol;

	x = St.Menu1_pos_x;
	y = St.Menu1_pos_y;
	cursol = St.Mcursol1;
	ot = &G.Ot0[G.Cbuf_id][6];
	sp = (SPRT *)0x8019ba00;	/* St_menu1_sprt (DS 0x8019ba00) */
	if (wtype != 0) {
		Menu1_pos_tbl[0][1] = 0x4d;
		i = 9;
	} else {
		Menu1_pos_tbl[0][1] = 0x38;
		i = 8;
	}
	if (G.Cbuf_id != 0) {
		sp++;
	}
	do {
		i--;
		sp->x0 = Menu1_pos_tbl[i][0] + x;
		sp->y0 = Menu1_pos_tbl[i][1] + y;
		AddPrim(ot, sp);
		sp += 2;
	} while (i > 4);
	AddPrim(ot, &St.Dmode[7][G.Cbuf_id]);
	do {
		i--;
		if (i == cursol) {
			sp->r0 = 0x40;
			sp->g0 = 0x40;
		} else {
			sp->r0 = 0x80;
			sp->g0 = 0x80;
		}
		sp->b0 = 0x80;
		sp->x0 = Menu1_pos_tbl[i][0] + x;
		sp->y0 = Menu1_pos_tbl[i][1] + y;
		sp->clut = GetClut(0x100, 0x1ea);
		AddPrim(ot, sp);
		sp += 2;
	} while (i != 0);
	AddPrim(ot, &St.Dmode[0xc][G.Cbuf_id]);
}

/* DS 0x80074a94 (St_init_disp_itemlist) */
/* STRICT */
VOID St_init_disp_itemlist(VOID)
{
	register SPRT *sp;
	register STATUS *pSt;
	register ULONG clut;
	register ULONG i;
	register ULONG j;

	pSt = &St;
	sp = (SPRT *)0x8019ac00;	/* St_itemlist_sprt (DS 0x8019ac00) */
	clut = GetClut(0, 0x1e4);
	i = 7;
	if (G.Player.Id >= 0xe) {
		Itemlist_char_tbl[0][1] = 0x3c;
	} else {
		Itemlist_char_tbl[0][1] = 0x1e;
	}
	do {
		i--;
		j = 2;
		do {
			setSprt(sp);
			sp->r0 = 0x80;
			sp->g0 = 0x80;
			sp->b0 = 0x80;
			sp->u0 = Itemlist_char_tbl[i][0];
			sp->v0 = Itemlist_char_tbl[i][1];
			sp->w = Itemlist_char_tbl[i][2];
			sp->h = Itemlist_char_tbl[i][3];
			sp->clut = clut;
			sp++;
			j--;
		} while (j != 0);
	} while (i != 0);
	pSt->Itemlist_pos_x = 0xdc;
	pSt->Itemlist_pos_y = 0x46;
}

/* DS 0x80074bb0 (St_disp_itemlist) */
/* CODEGEN: Same item-list sprite stores, Itemlist_pos_tbl and G item reads, sprite loop and tail as DS; the first G read and the sw of the stack argument are ordered differently with the same addresses and values */
VOID St_disp_itemlist(VOID)
{
    register SPRT *sp;
    register ULONG *ot;
    register ULONG j;
    register LONG x;
    register LONG y;
    register ULONG max_num;

    sp = (SPRT *)0x8019ac00;    /* St_itemlist_sprt */
    ot = &G.Ot0[G.Cbuf_id][5];
    x = St.Itemlist_pos_x;
    y = St.Itemlist_pos_y;
    max_num = G.SaveData.Max_item_num;
    j = 7;

    Itemlist_pos_tbl[4][1] = (max_num - 6) * 15 + 0x5D;

    if (G.Cbuf_id) {
        sp++;
    }
    do {
        j--;
        setWH(sp, 5, (max_num >> 1) * 30);
        sp->x0 = Itemlist_pos_tbl[j][0] + x;
        sp->y0 = Itemlist_pos_tbl[j][1] + y;
        AddPrim(ot, sp);
        sp += 2;
    } while (j > 5);

    do {
        j--;
        sp->x0 = Itemlist_pos_tbl[j][0] + x;
        sp->y0 = Itemlist_pos_tbl[j][1] + y;
        if (St.St_type != 1 || j != 2) {
            AddPrim(ot, sp);
        }
        sp += 2;
    } while (j > 2);
    AddPrim(ot, &St.Dmode[2][G.Cbuf_id]);

    do {
        j--;
        sp->x0 = Itemlist_pos_tbl[j][0] + x;
        sp->y0 = Itemlist_pos_tbl[j][1] + y;
        if (j) {
            setWH(sp, 0x50, (max_num >> 1) * 30);
        } else {
            if (G.SaveData.Item_work[10].Id == 0x4E) {
                setUV0(sp, 0x50, 0x5A);
            }
            if (G.SaveData.Item_work[10].Id == 0x52) {
                setUV0(sp, 0x50, 0x78);
            }
        }
        sp->clut = GetClut(0, 0x1E5);
        AddPrim(ot, sp);
        sp += 2;
    } while (j);
    AddPrim(ot, &St.Dmode[14][G.Cbuf_id]);
}

/* DS 0x80074e80 (St_init_disp_equip) */
/* STRICT */
VOID St_init_disp_equip(VOID)
{
	register SPRT *sp;
	register ULONG clut;
	register LONG i;
	register LONG j;

	sp = (SPRT *)0x8019a600;	/* St_equip_sprt (DS 0x8019a600) */
	clut = GetClut(0, 0x1e4);
	i = 7;
	do {
		i--;
		j = 2;
		do {
			setSprt(sp);
			sp->r0 = 0x80;
			sp->g0 = 0x80;
			sp->b0 = 0x80;
			sp->u0 = Equip_char_tbl[i][0];
			sp->v0 = Equip_char_tbl[i][1];
			sp->w = Equip_char_tbl[i][2];
			sp->h = Equip_char_tbl[i][3];
			sp->clut = clut;
			sp++;
			j--;
		} while (j != 0);
	} while (i != 0);
}

/* DS 0x80074f4c (St_disp_equip) */
VOID St_disp_equip(VOID)
{
	register SPRT *sp;
	register ULONG *pOt;
	register ULONG x;
	register ULONG y;
	register ULONG equip_no;
	register ULONG size;
	register ULONG i;
	__complex__ unsigned long equip_field;		/* retail: consumed late equipment address/byte */
	__complex__ unsigned long input_values;		/* retail: consumed prologue inputs */
	__complex__ unsigned long y_value;
	__complex__ unsigned long type_field;		/* retail: consumed type byte */
	__complex__ unsigned short clut_value;		/* retail: actual clut result */

	sp = (SPRT *)0x8019a600;	/* St_equip_sprt (DS 0x8019a600) */
	i = 7;
	__real__ input_values = G.Cbuf_id;
	pOt = &G.Ot0[__real__ input_values][4];
	__imag__ y_value = (ULONG)&St.Equip_item_no;
	__imag__ y_value = *(UCHAR *)__imag__ y_value;
	equip_no = __imag__ y_value;
	equip_no = -(-(equip_no + 256UL) + 256UL);
	__imag__ input_values = (ULONG)&St.Itemlist_pos_x;
	__imag__ input_values = (ULONG)*(SHORT *)__imag__ input_values;
	do {
		__real__ y_value = (ULONG)&St.Itemlist_pos_y;
		__real__ y_value = (ULONG)*(SHORT *)__real__ y_value - 41;
	} while (0);
	y = __real__ y_value;
	size = G.SaveData.Item_work[equip_no].Size;
	x = __imag__ input_values - 52;
	if (__real__ input_values != 0) {
		sp++;
	}
	__real__ type_field = (ULONG)&St.St_type;
	__imag__ type_field = *(UCHAR *)__real__ type_field;
	__real__ type_field = (ULONG)sp;
	if (__imag__ type_field == 1) {
		i = 6;
		x = __imag__ input_values;
		sp = (SPRT *)__real__ type_field + 2;
	}
	x = -(-(x + 256UL) + 256UL);
	pOt = (ULONG *)-(-((ULONG)pOt + 256UL) + 256UL);
	do {
		i--;
		sp->x0 = Equip_pos_tbl[i][0] + x;
		sp->y0 = Equip_pos_tbl[i][1] + y;
		AddPrim(pOt, sp);
		sp += 2;
	} while (i > 2);
	AddPrim(pOt, &St.Dmode[3][G.Cbuf_id]);
	if (size) {
		sp->x0 = Equip_pos_tbl[0][0] + x;
		sp->y0 = Equip_pos_tbl[0][1] + y;
		setWH(sp, 0x50, 0x1E);
		if (size == 2) equip_no--;
	} else {
		sp->x0 = Equip_pos_tbl[0][0] + x + 20;
		sp->y0 = Equip_pos_tbl[0][1] + y;
		setWH(sp, 0x28, 0x1E);
	}
	setUV0(sp, (equip_no % 2) * 40, (equip_no >> 1) * 30);
	__real__ clut_value = GetClut(0, 0x1E5);
	do { sp->clut = __real__ clut_value; } while (0);
	__real__ equip_field = (ULONG)&St.Equip_item_no;
	__imag__ equip_field = *(UCHAR *)__real__ equip_field;
	__real__ equip_field = (ULONG)sp;
	if (__imag__ equip_field != 0x80)
		AddPrim(pOt, (SPRT *)__real__ equip_field);
	sp += 2;
	sp->x0 = Equip_pos_tbl[1][0] + x;
	sp->y0 = Equip_pos_tbl[1][1] + y;
	sp->clut = GetClut(0, 0x1E5);
	AddPrim(pOt, sp);
	AddPrim(pOt, &St.Dmode[16][G.Cbuf_id]);
}

/* Set up the 70 wall sprites: two interleaved sets of 35 (St_disp_wall draws one set per buffer as a 7 x 5 grid),
 * each a grey-tinted (0x80) 48 x 48 cell at texture (0x50, 0x96) with the CLUT at (0, 0x1e5). */
/* DS 0x800751ec (St_init_disp_wall) */
/* STRICT */
VOID St_init_disp_wall(VOID)
{
	register SPRT *sp;
	register ULONG clut;
	register ULONG i;

	clut = GetClut(0, 0x1e5);	/* retail zero-extends the u_short result (andi) and keeps it in v0 through the loop */
	sp = (SPRT *)0x80199200;	/* St_prim_d (DS 0x80199200); retail forms the clut field address 0x8019920e with lui/ori */
	i = 0x46;
	do {
		i--;
		setSprt(sp);
		sp->r0 = 0x80;
		sp->g0 = 0x80;
		sp->b0 = 0x80;
		sp->u0 = 0x50;
		sp->v0 = 0x96;
		sp->w = 0x30;
		sp->h = 0x30;
		sp->clut = clut;
		sp++;
	} while (i != 0);
}

/* DS 0x8007526c (St_disp_wall) */
VOID St_disp_wall(VOID)
{
	register SPRT *sp;
	register ULONG *ot;
	register ULONG i;
	register ULONG j;

	sp = (SPRT *)0x80199200;	/* St_prim_d (DS 0x80199200) */
	ot = &G.Ot0[G.Cbuf_id][7];
	i = 5;

	if (G.Cbuf_id != 0) {
		sp++;
	}
	do {
		i--;
		j = 7;
		do {
			j--;
			sp->x0 = j * 48;
			sp->y0 = i * 48;
			AddPrim(ot, sp);
			sp += 2;
		} while (j != 0);
	} while (i != 0);
	AddPrim(ot, &St.Dmode[0xf][G.Cbuf_id]);
}

/* DS 0x80075360 (St_init_disp_ECG) */
VOID St_init_disp_ECG(VOID)
{
	register SPRT *sp;
	register LINE_F2 *lf;
	register ULONG clut;
	register ULONG i;
	register ULONG j;
	register STATUS *pSt;

	sp = (SPRT *)0x80198100;	/* DS 0x80198100 (St_prim_e) */
	lf = (LINE_F2 *)0x80198180;	/* DS 0x80198180 (St_prim_f) */
	pSt = &St;
	clut = GetClut(0, 0x1e4);

	/* ECG_char_tbl rows are used from row 1 down to row 0; each row fills two sprites */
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
			sp->u0 = ECG_char_tbl[i][0];
			sp->v0 = ECG_char_tbl[i][1];
			sp->w = ECG_char_tbl[i][2];
			sp->h = ECG_char_tbl[i][3];
			sp->clut = clut;
			sp++;
			j--;
		} while (j != 0);
	} while (i != 0);

	for (i = 0x40; i != 0; i--) {
		setLineF2(lf);
		setSemiTrans(lf, 1);
		lf->r0 = 0x80;
		lf->g0 = 0x80;
		lf->b0 = 0x80;
		lf++;
	}
	pSt->Heal_x = 10;
	pSt->Cure_y = 0x46;
	pSt->Status_pos_x = 0x3a;
	pSt->Ecg_x = 0;
	pSt->Ecg_rtn = 0;
	pSt->Recover_type = 0;
	pSt->Status_pos_y = 0x1d;
}

/* DS 0x800754ac (St_disp_ECG) */
VOID St_disp_ECG(register ULONG type)
{
	LINE_F2 *lf;
	register LONG diff;
	ULONG *ot;
	STATUS *pSt;
	register USHORT x;
	register USHORT cv;
	register SPRT *sp;
	ULONG i;
	register ECG_POINT *pTbl;
	SHORT y;

	sp = (SPRT *)0x80198100;
	lf = (LINE_F2 *)0x80198180;
	pTbl = Ecg_line_tbl[type];
	pSt = &St;
	ot = &G.Ot0[G.Cbuf_id][2];
	i = 32;
	if (G.Cbuf_id != 0) {
		lf = (LINE_F2 *)0x80198190;
		sp = (SPRT *)0x80198114;
	}
	St.Ecg_x = (St.Ecg_x + 1) & 0x7f;
	switch (St.Recover_type) {
	case 0:		/* normal trace: 32 fading segments behind Ecg_x */
		do {
			i--;
			diff = pSt->Ecg_x - i;
			if (diff >= 0 && diff < 80) {
				lf->r0 = Ecg_col_tbl[type][0] - Ecg_col_tbl[type][3] * i;
				lf->g0 = Ecg_col_tbl[type][1] - Ecg_col_tbl[type][4] * i;
				lf->b0 = Ecg_col_tbl[type][2] - Ecg_col_tbl[type][5] * i;
				lf->x1 = lf->x0 = pSt->Status_pos_x + 12 + diff;
				y = pTbl[diff].Y + 2 + pSt->Status_pos_y;
				lf->y0 = y;
				lf->y1 = y + pTbl[diff].H;
				AddPrim(ot, lf);
			}
			lf += 2;
		} while (i != 0);
		break;
	case 1:		/* heal: green sweep from left to right */
		if ((signed char)St.Ecg_rtn != 0) {
			St.Heal_x = 10;
			St.Recover_type = 0;
			St.Ecg_rtn = 0;
			St.Ecg_x = 0;
			break;
		}
		St.Heal_x += 3;
		do {
			i--;
			diff = pSt->Heal_x - i;
			if ((ULONG)(diff - 11) < 82) {
				cv = 8 * i;
				lf->r0 = 0x10;
				lf->g0 = ~cv;
				lf->b0 = 0x10;
				/* one sum, stored to x1 and then x0 (retail does not reload Status_pos_x) */
				x = pSt->Status_pos_x + diff;
				lf->x1 = x;
				lf->x0 = x;
				lf->y0 = pSt->Status_pos_y + 4;
				lf->y1 = pSt->Status_pos_y + 35;
				AddPrim(ot, lf);
			}
			lf += 2;
		} while (i != 0);
		if (pSt->Heal_x > 128) {
			pSt->Ecg_rtn = 1;
		}
		break;
	case 2:		/* cure: blue sweep from bottom to top */
		if ((signed char)St.Ecg_rtn != 0) {
			St.Cure_y = 70;
			St.Recover_type = 0;
			St.Ecg_rtn = 0;
			St.Ecg_x = 0;
			break;
		}
		St.Cure_y -= 3;
		do {
			i--;
			diff = pSt->Cure_y - i;
			if ((ULONG)(diff - 3) < 33) {
				lf->g0 = 0x10;
				lf->r0 = 0x10;
				lf->b0 = (UCHAR)(i * 8);
				lf->x0 = pSt->Status_pos_x + 11;
				lf->x1 = pSt->Status_pos_x + 92;
				/* y1 is stored before y0, as in retail */
				y = pSt->Status_pos_y + diff;
				lf->y1 = y;
				lf->y0 = y;
				AddPrim(ot, lf);
			}
			lf += 2;
		} while (i != 0);
		if (pSt->Cure_y <= -21) {
			pSt->Ecg_rtn = 1;
		}
		break;
	case 3:		/* heal: yellow sweep from left to right */
		if ((signed char)St.Ecg_rtn != 0) {
			St.Heal_x = 10;
			St.Recover_type = 0;
			St.Ecg_rtn = 0;
			St.Ecg_x = 0;
			break;
		}
		St.Heal_x += 3;
		do {
			i--;
			diff = pSt->Heal_x - i;
			if ((ULONG)(diff - 11) < 82) {
				cv = i * 8;
				cv = 0xff - cv;
				lf->r0 = cv;
				lf->g0 = cv;
				lf->b0 = 0x10;
				/* one sum, stored to x1 and then x0 (retail does not reload Status_pos_x) */
				x = pSt->Status_pos_x + diff;
				lf->x1 = x;
				lf->x0 = x;
				lf->y0 = pSt->Status_pos_y + 4;
				lf->y1 = pSt->Status_pos_y + 35;
				AddPrim(ot, lf);
			}
			lf += 2;
		} while (i != 0);
		if (pSt->Heal_x > 128) {
			pSt->Ecg_rtn = 1;
		}
		break;
	}
	AddPrim(ot, (ULONG *)&St.Dmode[0x15][G.Cbuf_id]);
	sp->u0 = type * 0x2e;
	sp->v0 = 0x23;
	sp->x0 = pSt->Status_pos_x + 47;
	sp->y0 = pSt->Status_pos_y + 25;
	sp->clut = GetClut(0x100, 0x1eb);
	AddPrim(ot, sp);
	AddPrim(ot, &St.Dmode[0xa][G.Cbuf_id]);
	sp += 2;
	sp->x0 = pSt->Status_pos_x + 2;
	sp->y0 = pSt->Status_pos_y;
	AddPrim(ot, sp);
	AddPrim(ot, &St.Dmode[0][G.Cbuf_id]);
}

/* DS 0x80075a00 (St_init_disp_itp) */
VOID St_init_disp_itp(register ULONG type)
{
	register SPRT *sp;
	register POLY_FT4 *pft4;
	register ULONG i;
	register ULONG j;
	register ULONG k;
	/* setSprt tag length and code, kept in registers across the sprite loops (DS holds 4 and 100 in s6 and s5) */
	register UCHAR clen;
	register UCHAR ccode;

	pft4 = (POLY_FT4 *)0x8019c000;	/* St_pool_c000->ft4 (DS 0x8019c000) */
	k = 2;
	sp = (SPRT *)0x8019c200;	/* St_itp_sprt (DS 0x8019c200) */
	j = 2;
	do {
		j--;
		setSprt(sp);
		setSemiTrans(sp, 1);
		sp->r0 = 0x80;
		sp->g0 = 0x80;
		sp->b0 = 0x80;
		sp->u0 = 0;
		sp->v0 = 0;
		sp->w = 112;
		sp->h = 72;
		sp->clut = GetClut(0, 0x1e8);
		sp++;
	} while (j != 0);
	sp = (SPRT *)0x8019c228;	/* St_itemget_sprt (DS 0x8019c228) */
	if (type != 0) {
		do {
			SetPolyFT4(pft4);
			pft4->u0 = 0;
			pft4->v0 = 0;
			pft4->u1 = 0x70;
			pft4->v1 = 0;
			pft4->u2 = 0;
			pft4->v2 = 0x48;
			pft4->u3 = 0x70;
			pft4->v3 = 0x48;
			pft4->r0 = 0x80;
			pft4->g0 = 0x80;
			pft4->b0 = 0x80;
			setSemiTrans(pft4, 1);
			pft4->clut = GetClut(0, 0x1e8);
			pft4->tpage = GetTPage(1, 0, 0x1c0, 0x100);
			pft4++;
			k--;
		} while (k != 0);
		i = 8;
		clen = 4;
		ccode = 0x64;
		do {
			i--;
			j = 2;
			do {
				setlen(sp, clen);
				setcode(sp, ccode);
				sp->r0 = 0x80;
				sp->g0 = 0x80;
				sp->b0 = 0x80;
				sp->u0 = Itemget_char[i][0];
				sp->v0 = Itemget_char[i][1];
				sp->w = Itemget_char[i][2];
				sp->h = Itemget_char[i][3];
				sp->clut = GetClut(0, 0x1e4);	/* retail calls GetClut for every sprite */
				sp++;
				j--;
			} while (j != 0);
		} while (i != 0);
		f_x = 0x10;
		f_y = 10;
		xx = 0x70;
		yy = 0x48;
		timer = 0;
	}
}

/* DS 0x80075c28 (St_disp_itp) */
/* STRICT */
VOID St_disp_itp(register ULONG type)
{
	register ULONG *pOt;
	register SPRT *sp;
	register POLY_FT4 *pft4;
	register ULONG x;
	register ULONG y;

	pOt = &G.Ot0[G.Cbuf_id][3];
	sp = (SPRT *)0x8019c200;	/* St_itp_sprt (DS 0x8019c200) */
	pft4 = (POLY_FT4 *)0x8019c000;	/* St_pool_c000 ft4 (DS 0x8019c000) */
	/* Frame_pos_x and Frame_pos_y are read as St members: reading Frame_pos_y through a pointer alias builds its address separately and changes the bytes */
	x = St.Frame_pos_x + f_x;
	y = St.Frame_pos_y + f_y;

	if (G.Cbuf_id) {
		sp = (SPRT *)0x8019c214;	/* second St_itp_sprt entry (DS 0x8019c214) */
	}
	if (type) {
		setXY0(sp, St.Frame_pos_x + 16, St.Frame_pos_y + 10);
	} else {
		setXY0(sp, St.Frame_pos_x + 50, St.Frame_pos_y + 10);
	}
	AddPrim(pOt, sp);
	AddPrim(pOt, &St.Dmode[18][G.Cbuf_id]);

	if (type) {
		if (G.Cbuf_id) {
			pft4++;
		}
		setXY4(pft4, x, y, x + xx, y, x, y + yy, x + xx, y + yy);
		if (St.Sub_rtn1 == 2) {
			AddPrim(pOt, pft4);
		}
		AddPrim(pOt, &St.Dmode[7][G.Cbuf_id]);
	}
}

/* DS 0x80075dc4 (St_init_disp_filesel) */
VOID St_init_disp_filesel(VOID)
{
	register SPRT *sp;
	register ULONG i;
	register ULONG j;
	register USHORT clut;

	sp = (SPRT *)0x8019C000;	/* sprite pool at DS 0x8019c000 (DS forms the address with lui/ori) */
	i = 2;

	do{
		i--;
		j = 2;
		do{
			setSprt( sp );
			setSemiTrans( sp, 1 );
			sp->r0 = 0x80;
			sp->g0 = 0x80;
			sp->b0 = 0x80;
			sp->u0 = 0x30 + i * 8;
			sp->v0 = 0x80;
			sp->w = 8;
			sp->h = 8;
			clut = GetClut( 0, 0x1E9 );
			sp->clut = clut;
			sp++;
		}while( --j );
	}while( i );
}

/* DS 0x80075e98 (St_disp_filesel) */
VOID St_disp_filesel(VOID)
{
	register SPRT *sp;
	register ULONG *ot;
	register ULONG i;

	sp = (SPRT *)0x8019C000;	/* sprite pool at DS 0x8019c000 */
	ot = &G.Ot0[G.Cbuf_id][5];
	i = 2;

	if (G.Cbuf_id) {
		sp++;
	}
	do {
		i--;
		if (St.Sub_rtn1 == i + 4) {
			setUV0(sp, 0x10 + i * 16, 0x88);
		} else {
			setUV0(sp, 0x18 + i * 16, 0x88);
		}

		setXY0(sp, St.Frame_pos_x + 19 + i * 186 - 10, St.Frame_pos_y + 54);

		AddPrim(ot, sp);
		sp += 2;
	} while (i != 0);
	AddPrim(ot, &St.Dmode[18][G.Cbuf_id]);
}

/* DS 0x80075fd0 (St_init_disp_file) */
VOID St_init_disp_file(VOID)
{
	register SPRT  *sp;
	register ULONG  h;
	register ULONG  i;
	register ULONG  j;

	i = 2;
	j = G.SaveData.File_tag_bk[St.F_sel_book * 8 + St.F_sel_file];
	h = File_data[j].Back_h;
	sp = (SPRT *)0x8019c100;	/* St_pool_c100 (DS 0x8019c100) */
	do {
		setSprt(sp);
		setSemiTrans(sp, 1);
		setRGB0(sp, 0x80, 0x80, 0x80);
		setUV0(sp, 0, 0);
		setWH(sp, 256, 256 - h);
		sp->clut = GetClut(0, 0x1EA);
		sp++;
	} while (--i);

	i = 2;
	do {
		setSprt(sp);
		setSemiTrans(sp, 1);
		setRGB0(sp, 0x80, 0x80, 0x80);
		setUV0(sp, 0, -h);
		setWH(sp, 0x80, h);
		sp->clut = GetClut(0, 0x1E9);
		sp++;
	} while (--i);

	i = 2;
	do {
		i--;
		j = 2;
		do {
			setSprt(sp);
			setSemiTrans(sp, 1);
			setRGB0(sp, 0x80, 0x80, 0x80);
			setUV0(sp, 0x1C + i * 14, 0x0C);
			setWH(sp, 0x0C, 0x0D);
			sp->clut = GetClut(256, 0x1EC);
			sp++;
		} while (--j);
	} while (i);
	St.File_pos_x = 0x19;
	St.File_pos_y = 0x1E;
}

/* DS 0x800761b8 (St_disp_file) */
/* STRICT */
VOID St_disp_file(VOID)
{
	register SPRT *sp;
	register ULONG *pOt;
	register STATUS *pSt;
	register ULONG page_max;
	register ULONG file_no;

	sp = (SPRT *)0x8019c100;	/* St_pool_c100 (DS 0x8019c100) */
	pOt = &G.Ot0[G.Cbuf_id][5];
	pSt = &St;

	file_no = G.SaveData.File_tag_bk[St.F_sel_book * 8 + St.F_sel_file];
	page_max = File_data[file_no].Page_max;

	if (G.Cbuf_id) {
		sp++;
	}

	setXY0(sp, St.File_pos_x, St.File_pos_y);
	AddPrim(pOt, sp);
	sp += 2;
	AddPrim(pOt, (ULONG *)&St.Dmode[22][G.Cbuf_id]);

	setXY0(sp, 0x64, 0x3C);
	AddPrim(pOt, sp);

	AddPrim(pOt, (ULONG *)&St.Dmode[18][G.Cbuf_id]);
	sp += 2;
	if (St.F_page_no == page_max) {
		setWH(sp, 0x2A, 0x0E);
		setUV0(sp, 0x38, 0x0C);
		setXY0(sp, 0x118, 0x6E);
		sp->clut = GetClut(256, 0x1EA);
		if (St.Sub_rtn1 == 14) {
			setRGB0(sp, 0x80, 0x80, 0x80);
		} else {
			setRGB0(sp, 0x30, 0x30, 0x30);
		}
	} else {
		setWH(sp, 0x0C, 0x0D);
		setUV0(sp, 0x2A, 0x0C);
		setXY0(sp, 0x11A + St.blink_sw0 * 3, 0x6E);
		sp->clut = GetClut(256, 0x1EC);
		if (St.Sub_rtn1 == 13 || St.blink_sw0) {
			setRGB0(sp, 0x80, 0x80, 0x80);
		} else {
			setRGB0(sp, 0x40, 0x40, 0x40);
		}
	}
	if (pSt->Sub_rtn1 == 13 || pSt->Sub_rtn1 == 14) {
		AddPrim(pOt, sp);
	}
	sp += 2;
	if (pSt->Sub_rtn1 == 13 || pSt->blink_sw0) {
		setRGB0(sp, 0x80, 0x80, 0x80);
	} else {
		setRGB0(sp, 0x40, 0x40, 0x40);
	}
	setXY0(sp, 0x0C - pSt->blink_sw0 * 3, 0x6E);
	if (pSt->Sub_rtn1 == 13 && pSt->F_page_no) {
		AddPrim(pOt, sp);
	}
	AddPrim(pOt, (ULONG *)&St.Dmode[23][G.Cbuf_id]);
}

/* DS 0x80076498 (ST_Om_trans) */
/* STRICT */
VOID ST_Om_trans(VOID)
{
	register ULONG no_00;
	register ULONG no;

	no_00 = 3;
	SetGeomOffset(0x72, St.Frame_pos_y + 0x46);
	Set_view(v_p, v_r);
	v_p[1] = 0x226 - St.Goffset_add;
	do {
		no_00--;
		model_disp((MODEL_WORK *)(Cd.Work_buf + no_00 * 0x488 + 0x910), 0, no_00);
		no = 8;
		do {
			no--;
			if (no_00 == St.F_sel_book && no == St.F_sel_file) {
				Texture_Move(&St.Fmodel[no_00 * 10 + no + 1], 0x17, 0, 0x1e9);
			} else {
				Texture_Move(&St.Fmodel[no_00 * 10 + no + 1], 0x17, 0, 0x1ea);
			}
			if (G.SaveData.File_tag_bk[no_00 * 8 + no] != 0xff) {
				model_disp(&St.Fmodel[no_00 * 10 + no + 1], 1, no);
			}
		} while (no != 0);
	} while (no_00 != 0);
}

/* DS 0x80076640 (model_disp) */
VOID model_disp(register MODEL_WORK *pOm, register ULONG type, register ULONG no)
{
	MATRIX *m2;
	MATRIX M;
	MATRIX Mx;
	SVECTOR sv;
	SVECTOR rot;

	if (type != 0) {
		sv.vx = 0;
		rot.vx = 0;
		sv.vy = 0;
		rot.vy = 0;
		sv.vz = 0;
		rot.vz = 0;
		RotMatrix(&rot, &M);
		ApplyMatrix(&M, &sv, (VECTOR *)&sv);
		pOm->Pos_x = (sv.vx + pp.vx - no) - 0x17;
		pOm->Pos_y = sv.vy + pp.vy + no * 0x3e - 0xde;
		pOm->Pos_z = sv.vz + pp.vz + 0xe9;
	} else {
		rot.vx = 0;
		rot.vy = 0;
		rot.vz = St.F_move_x + (St.F_sel_book * 0x555 - no * 0x555);
		RotMatrix(&rot, &M);
		sv.vx = 0x1ae;
		sv.vy = 0;
		sv.vz = 0;
		ApplyMatrix(&M, &sv, (VECTOR *)&sv);
		pOm->Pos_x = sv.vx + pp.vx;
		pOm->Pos_y = sv.vy + pp.vy;
		pOm->Pos_z = sv.vz + pp.vz;
		if (St.Sub_rtn1 == 8) {
			pOm->Cdir_y += 0x26;
		}
		if (St.Sub_rtn1 == 9) {
			pOm->Cdir_y -= 0x26;
		}
		if (St.Sub_rtn1 == 0x0b) {
			pOm->Pos_y += 0x26;
		}
		if (St.Sub_rtn1 == 0x0c) {
			pOm->Pos_y -= 0x26;
		}
		if (St.Sub_rtn1 < 9) {
			if (pOm->Pos_x >= 0) {
				pOm->Pos_x -= (St.Goffset_add + 2) * 2;
				if (pOm->Pos_x <= 0)
					pOm->Pos_x = 0;
			}
			if (pOm->Pos_x <= 0) {
				pOm->Pos_x += (St.Goffset_add + 2) * 2;
				if (pOm->Pos_x >= 0)
					pOm->Pos_x = 0;
			}
		} else {
			pOm->Pos_x = 0;
		}
	}
model_disp_end:
	RotMatrix((SVECTOR *)&pOm->Cdir_x, (MATRIX *)pOm->M);
	m2 = &pOm->Workm;
	CompM((MATRIX *)pOm->pSuper, (MATRIX *)pOm->M, m2);
	Set_light((VECTOR *)&pOm->Workm.t[0]);
	SetColorMatrix((MATRIX *)&COLORMATRIX);
	MulMatrix0((MATRIX *)&LIGHTMATRIX, (MATRIX *)m2, &Mx);
	SetLightMatrix(&Mx);
	CompM(&GsWSMATRIX, m2, &Mx);
	SetRotMatrix(&Mx);
	SetTransMatrix(&Mx);
	SortGT3_neo((TMD_MEM *)pOm->pTmd, (POLY_GT3 *)(pOm->pPacket + G.Cbuf_id * 10), pOm->Poly_rgb, 0);
	SortGT4_neo((TMD_MEM *)pOm->pTmd2, (POLY_GT4 *)(pOm->pPacket2 + G.Cbuf_id * 0xd), pOm->Poly_rgb, 0);
}
