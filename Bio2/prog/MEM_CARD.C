/*
 * MEM_CARD.C - Memory card access module (MEMCARD overlay)
 * Resident Evil 2 (SLUS-00748) decompilation
 * Source: D:\Bio2\prog\MEM_CARD.C
 */

#include "TYPES.H"
#include <KERNEL.H>
#include <LIBCD.H>
#include <LIBETC.H>
#include <LIBGPU.H>
#include <LIBGTE.H>
#include <LIBSND.H>
#include <LIBSPU.H>
#include <MEMORY.H>
#include <STRINGS.H>
#include <TYPES.H>
#include "MAIN.H"
#include "CONFIG.H"
#include "SLD.H"
#include "MEM_CARD.H"
#include "CD.H"
#include "ESP_R.H"
#include "MAIN.H"
#include "MOJIDISP.H"
#include "MONITOR.H"
#include "SCE1.H"
#include "SND.H"
#include "STATUS.H"
#include "ST_SUB04.H"
#include "SUB.H"
#include "TITLE.H"
#include "DOOR.H"
#include "GAME.H"
#include "FILECODE.H"
#include "flag.h"

/* Mc_search_pat, Mc_name_tmpl, Card_font and the 16 Mc_icon_* tables used to be named globals
 * here. Retail has none of them as file-scope globals (see src-retail/prog/mem_card.c --
 * nothing between Mc_prev_slot and Mem_card()): they are anonymous string literals
 * used directly inside Card_access, Mess_disp/Cursor_disp and Card_mess_make. Promoting them
 * to named globals here made the compiler emit all of this data immediately after the overlay
 * header instead of spread through .rdata interleaved with those functions' own code, shifting
 * everything from the icon tables onward by ~0x110 bytes relative to retail. Moved inline
 * 2026-11-06 to match retail's actual emission order (overlay_diff_regions.pl MEM_CARD). */


/* DS 0x801c3e1c (Mess_text) */
UCHAR Mess_text[1092] = {
	0x20, 0x4b, 0x00, 0x4a, 0x4b, 0x50, 0x00, 0x4f, 0x3d, 0x52, 0x41, 0xfe, 0x00, 0x20, 0x4b, 0x00,
	0x4a, 0x4b, 0x50, 0x00, 0x48, 0x4b, 0x3d, 0x40, 0xfe, 0x00, 0x29, 0x41, 0x49, 0x4b, 0x4e, 0x55,
	0x00, 0x3f, 0x3d, 0x4e, 0x40, 0x00, 0x0d, 0xfe, 0x00, 0x29, 0x41, 0x49, 0x4b, 0x4e, 0x55, 0x00,
	0x3f, 0x3d, 0x4e, 0x40, 0x00, 0x0e, 0xfe, 0x00, 0x20, 0x4b, 0x00, 0x4a, 0x4b, 0x50, 0xfe, 0x00,
	0x2f, 0x3d, 0x52, 0x41, 0x00, 0x4b, 0x4a, 0x00, 0x3f, 0x3d, 0x4e, 0x40, 0x00, 0x0d, 0x00, 0x4b,
	0x4e, 0x00, 0x0e, 0xfe, 0x00, 0x28, 0x4b, 0x3d, 0x40, 0x00, 0x42, 0x4e, 0x4b, 0x49, 0x00, 0x3f,
	0x3d, 0x4e, 0x40, 0x00, 0x0d, 0x00, 0x4b, 0x4e, 0x00, 0x0e, 0xfe, 0x00, 0x1f, 0x44, 0x41, 0x3f,
	0x47, 0x45, 0x4a, 0x43, 0x00, 0x49, 0x41, 0x49, 0x4b, 0x4e, 0x55, 0x00, 0x3f, 0x3d, 0x4e, 0x40,
	0x38, 0x4f, 0xfe, 0x00, 0x2b, 0x52, 0x41, 0x4e, 0x53, 0x4e, 0x45, 0x50, 0x41, 0x1b, 0xfe, 0x00,
	0x35, 0x41, 0x4f, 0xfe, 0x00, 0x2a, 0x4b, 0xfe, 0x00, 0x22, 0x4b, 0x4e, 0x49, 0x3d, 0x50, 0x50,
	0x45, 0x4a, 0x43, 0x00, 0x45, 0x4f, 0x00, 0x4e, 0x41, 0x4d, 0x51, 0x45, 0x4e, 0x41, 0x40, 0xfe,
	0x00, 0x22, 0x4b, 0x4e, 0x49, 0x3d, 0x50, 0x00, 0x50, 0x44, 0x45, 0x4f, 0x00, 0x3f, 0x3d, 0x4e,
	0x40, 0xfe, 0x00, 0x20, 0x4b, 0x00, 0x4a, 0x4b, 0x50, 0x00, 0x42, 0x4b, 0x4e, 0x49, 0x3d, 0x50,
	0x00, 0x50, 0x44, 0x45, 0x4f, 0x00, 0x3f, 0x3d, 0x4e, 0x40, 0xfe, 0x00, 0x31, 0x4f, 0x41, 0x00,
	0x49, 0x41, 0x49, 0x4b, 0x4e, 0x55, 0x00, 0x3f, 0x3d, 0x4e, 0x40, 0xfe, 0x00, 0x20, 0x4b, 0x4a,
	0x3a, 0x50, 0x00, 0x51, 0x4f, 0x41, 0x00, 0x49, 0x41, 0x49, 0x4b, 0x4e, 0x55, 0x00, 0x3f, 0x3d,
	0x4e, 0x40, 0xfe, 0x00, 0x2a, 0x4b, 0x53, 0x00, 0x48, 0x4b, 0x3d, 0x40, 0x45, 0x4a, 0x43, 0x01,
	0x01, 0x01, 0xfe, 0x00, 0x2a, 0x4b, 0x00, 0x20, 0x3d, 0x50, 0x3d, 0xfe, 0x00, 0x1d, 0x4e, 0x41,
	0x00, 0x55, 0x4b, 0x51, 0x00, 0x4f, 0x51, 0x4e, 0x41, 0x00, 0x50, 0x4b, 0x00, 0x41, 0x54, 0x45,
	0x50, 0xfe, 0x00, 0x53, 0x45, 0x50, 0x44, 0x4b, 0x51, 0x50, 0x00, 0x4f, 0x3d, 0x52, 0x45, 0x4a,
	0x43, 0x1b, 0xfe, 0x00, 0x22, 0x3d, 0x45, 0x48, 0x41, 0x40, 0x00, 0x50, 0x4b, 0x00, 0x42, 0x4b,
	0x4e, 0x49, 0x3d, 0x50, 0x00, 0x50, 0x44, 0x41, 0x00, 0x3f, 0x3d, 0x4e, 0x40, 0xfe, 0x00, 0x1d,
	0x3f, 0x3f, 0x41, 0x4f, 0x4f, 0x00, 0x41, 0x4e, 0x4e, 0x4b, 0x4e, 0xfe, 0x00, 0x2a, 0x4b, 0x00,
	0x41, 0x49, 0x4c, 0x50, 0x55, 0x00, 0x3e, 0x48, 0x4b, 0x3f, 0x47, 0xfe, 0x00, 0x30, 0x44, 0x41,
	0x4e, 0x41, 0x00, 0x3d, 0x4e, 0x41, 0x00, 0x4a, 0x4b, 0x00, 0x42, 0x45, 0x48, 0x41, 0x4f, 0xfe,
	0x00, 0x29, 0x41, 0x49, 0x4b, 0x4e, 0x55, 0x00, 0x3f, 0x3d, 0x4e, 0x40, 0x00, 0x45, 0x4f, 0x00,
	0x4a, 0x4b, 0x50, 0x00, 0x45, 0x4a, 0x4f, 0x41, 0x4e, 0x50, 0x41, 0x40, 0xfe, 0x00, 0x22, 0x3d,
	0x45, 0x48, 0x00, 0x45, 0x4a, 0x00, 0x4f, 0x3d, 0x52, 0x41, 0xfe, 0x00, 0x22, 0x3d, 0x45, 0x48,
	0x00, 0x45, 0x4a, 0x00, 0x4f, 0x3d, 0x52, 0x41, 0xfe, 0x00, 0x30, 0x44, 0x45, 0x4f, 0x00, 0x40,
	0x3d, 0x50, 0x3d, 0x00, 0x45, 0x4f, 0x00, 0x1f, 0x48, 0x3d, 0x45, 0x4e, 0x41, 0x3a, 0x4f, 0x00,
	0x40, 0x3d, 0x50, 0x3d, 0xfe, 0x00, 0x30, 0x44, 0x45, 0x4f, 0x00, 0x40, 0x3d, 0x50, 0x3d, 0x00,
	0x45, 0x4f, 0x00, 0x28, 0x41, 0x4b, 0x4a, 0x3a, 0x4f, 0x00, 0x40, 0x3d, 0x50, 0x3d, 0xfe, 0x00,
	0x22, 0x4b, 0x4e, 0x49, 0x3d, 0x50, 0x50, 0x45, 0x4a, 0x43, 0x00, 0x45, 0x4f, 0x00, 0x4e, 0x41,
	0x4d, 0x51, 0x45, 0x4e, 0x41, 0x40, 0xfe, 0x00, 0x2a, 0x4b, 0x50, 0x00, 0x21, 0x34, 0x00, 0x3e,
	0x3d, 0x50, 0x50, 0x48, 0x41, 0x00, 0x40, 0x3d, 0x50, 0x3d, 0xfe, 0x00, 0x28, 0x41, 0x4b, 0x4a,
	0x1d, 0x00, 0x00, 0xfe, 0x00, 0x1f, 0x48, 0x3d, 0x45, 0x4e, 0x41, 0x1d, 0xfe, 0x00, 0x28, 0x41,
	0x4b, 0x4a, 0x1e, 0x00, 0x00, 0xfe, 0x00, 0x1f, 0x48, 0x3d, 0x45, 0x4e, 0x41, 0x1e, 0xfe, 0x00,
	0x24, 0x51, 0x4a, 0x47, 0x00, 0x00, 0x00, 0xfe, 0x00, 0x30, 0x4b, 0x42, 0x51, 0x00, 0x00, 0x00,
	0xfe, 0x00, 0x28, 0x41, 0x4b, 0x4a, 0x0c, 0x00, 0x00, 0xfe, 0x00, 0x1f, 0x48, 0x3d, 0x45, 0x4e,
	0x41, 0x0c, 0xfe, 0x00, 0x1d, 0x40, 0x3d, 0x0c, 0x00, 0x00, 0x00, 0xfe, 0x00, 0x1f, 0x44, 0x4e,
	0x45, 0x4f, 0x0c, 0x00, 0xfe, 0x00, 0x1b, 0x1b, 0x1b, 0x00, 0x00, 0x00, 0x00, 0xfe, 0x00, 0x38,
	0x0c, 0x0c, 0x38, 0x33, 0x3d, 0x45, 0x50, 0x45, 0x4a, 0x43, 0x00, 0x2e, 0x4b, 0x4b, 0x49, 0xfe,
	0x00, 0x24, 0x3d, 0x48, 0x48, 0xfe, 0x00, 0x20, 0x3d, 0x4e, 0x47, 0x00, 0x2e, 0x4b, 0x4b, 0x49,
	0xfe, 0x00, 0x2f, 0x50, 0x4b, 0x4e, 0x41, 0x4e, 0x4b, 0x4b, 0x49, 0x00, 0x28, 0xfe, 0x00, 0x2f,
	0x50, 0x4b, 0x4e, 0x41, 0x4e, 0x4b, 0x4b, 0x49, 0x00, 0x2e, 0xfe, 0x00, 0x1f, 0x4b, 0x4a, 0x50,
	0x4e, 0x4b, 0x48, 0x00, 0x2e, 0x4b, 0x4b, 0x49, 0x0d, 0xfe, 0x00, 0x1f, 0x4b, 0x4a, 0x50, 0x4e,
	0x4b, 0x48, 0x00, 0x2e, 0x4b, 0x4b, 0x49, 0x0e, 0xfe, 0x00, 0x33, 0x3d, 0x50, 0x41, 0x4e, 0x00,
	0x2c, 0x4b, 0x4b, 0x48, 0xfe, 0x00, 0x22, 0x3d, 0x3f, 0x50, 0x4b, 0x4e, 0x55, 0xfe, 0x00, 0x2c,
	0x51, 0x49, 0x4c, 0x00, 0x2e, 0x4b, 0x4b, 0x49, 0xfe, 0x00, 0x2f, 0x41, 0x3f, 0x51, 0x4e, 0x45,
	0x50, 0x55, 0x00, 0x2e, 0x4b, 0x4b, 0x49, 0xfe, 0x00, 0x29, 0x4b, 0x4a, 0x45, 0x50, 0x4b, 0x4e,
	0x00, 0x2e, 0x4b, 0x4b, 0x49, 0xfe, 0x00, 0x23, 0x51, 0x4a, 0x00, 0x2f, 0x44, 0x4b, 0x4c, 0xfe,
	0x00, 0x1f, 0x3d, 0x3e, 0x45, 0x4a, 0xfe, 0x00, 0x30, 0x4e, 0x3d, 0x45, 0x4a, 0xfe, 0x00, 0x2f,
	0x3f, 0x41, 0x4a, 0x3d, 0x4e, 0x45, 0x4b, 0x00, 0x0d, 0x4f, 0x50, 0xfe, 0x00, 0x2f, 0x3f, 0x41,
	0x4a, 0x3d, 0x4e, 0x45, 0x4b, 0x00, 0x0e, 0x4a, 0x40, 0xfe, 0x00, 0x10, 0x50, 0x44, 0x00, 0x2f,
	0x51, 0x4e, 0x52, 0x45, 0x52, 0x4b, 0x4e, 0xfe, 0x00, 0x21, 0x34, 0x00, 0x1e, 0x3d, 0x50, 0x50,
	0x48, 0x41, 0x00, 0x0d, 0xfe, 0x00, 0x21, 0x34, 0x00, 0x1e, 0x3d, 0x50, 0x50, 0x48, 0x41, 0x00,
	0x0e, 0xfe, 0x00, 0x21, 0x34, 0x00, 0x1e, 0x3d, 0x50, 0x50, 0x48, 0x41, 0x00, 0x0f, 0xfe, 0x00,
	0xee, 0x16, 0x16, 0xfe, 0x00, 0x16, 0xee, 0x17, 0xfe, 0x00, 0x2b, 0x4e, 0x45, 0x43, 0x45, 0x4a,
	0x3d, 0x48, 0xfe, 0x00, 0x1d, 0x4e, 0x4e, 0x3d, 0x4a, 0x43, 0x41, 0xfe, 0x00, 0x2b, 0x4e, 0x45,
	0x43, 0x45, 0x4a, 0x3d, 0x48, 0x00, 0x40, 0x3d, 0x50, 0x3d, 0xfe, 0x00, 0x1d, 0x4e, 0x4e, 0x3d,
	0x4a, 0x43, 0x41, 0x00, 0x40, 0x3d, 0x50, 0x3d, 0xfe, 0x00, 0x2a, 0x4b, 0x4e, 0x49, 0x3d, 0x48,
	0x00, 0x3d, 0x4a, 0x40, 0x00, 0x21, 0x3d, 0x4f, 0x55, 0x00, 0x40, 0x3d, 0x50, 0x3d, 0xfe, 0x00,
	0x42, 0x4b, 0x4e, 0x00, 0x2b, 0x4e, 0x45, 0x43, 0x45, 0x4a, 0x3d, 0x48, 0x00, 0x43, 0x3d, 0x49,
	0x41, 0xfe, 0x00, 0x2e, 0x4b, 0x4b, 0x47, 0x45, 0x41, 0x00, 0x40, 0x3d, 0x50, 0x3d, 0xfe, 0x00,
	0x42, 0x4b, 0x4e, 0x00, 0x1d, 0x4e, 0x4e, 0x3d, 0x4a, 0x43, 0x41, 0x00, 0x43, 0x3d, 0x49, 0x41,
	0xfe, 0x00, 0x2a, 0x4b, 0x53, 0x00, 0x2f, 0x3d, 0x52, 0x45, 0x4a, 0x43, 0x01, 0x01, 0x01, 0xfe,
	0x00, 0x20, 0x4b, 0x4a, 0x3a, 0x50, 0x00, 0x4c, 0x51, 0x48, 0x48, 0x00, 0x4b, 0x51, 0x50, 0x00,
	0x50, 0x44, 0x41, 0x00, 0x49, 0x41, 0x49, 0x4b, 0x4e, 0x55, 0x00, 0x3f, 0x3d, 0x4e, 0x40, 0xfe,
	0x00, 0x00, 0x00, 0x00
};

/* DS 0x801c4260 (Mess_offs) */
USHORT Mess_offs[76] = {
	0x0000, 0x000d, 0x001a, 0x0029, 0x0038, 0x0040, 0x0055, 0x006c,
	0x0084, 0x0090, 0x0095, 0x0099, 0x00b1, 0x00c3, 0x00dc, 0x00ed,
	0x0104, 0x0114, 0x011d, 0x0133, 0x0144, 0x015f, 0x016d, 0x017d,
	0x0191, 0x01ae, 0x01bc, 0x01ca, 0x01e6, 0x0200, 0x0218, 0x022c,
	0x0235, 0x023e, 0x0247, 0x0250, 0x0259, 0x0262, 0x026b, 0x0274,
	0x027d, 0x0286, 0x028f, 0x0293, 0x02a1, 0x02a7, 0x02b2, 0x02bf,
	0x02cc, 0x02db, 0x02ea, 0x02f6, 0x02ff, 0x030a, 0x0319, 0x0327,
	0x0331, 0x0338, 0x033f, 0x034d, 0x035b, 0x0369, 0x0376, 0x0383,
	0x0390, 0x0395, 0x039a, 0x03a4, 0x03ad, 0x03bc, 0x03ca, 0x03e0,
	0x03f3, 0x0400, 0x0412, 0x0421
};

/* DS 0x801c42f8 (Mc_wait_tbl) - byte table, 34 entries; the 2 zero bytes after it are alignment before pMwork */
UCHAR Mc_wait_tbl[34] = {
	0x0a, 0x10, 0x0c, 0x12, 0x0c, 0x0f, 0x0b, 0x0d, 0x14, 0x13, 0x0d, 0x0c, 0x12, 0x10, 0x11, 0x13,
	0x0e, 0x12, 0x0e, 0x12, 0x0c, 0x14, 0x0e, 0x12, 0x10, 0x11, 0x13, 0x0e, 0x12, 0x0e, 0x12, 0x0c,
	0x14, 0x0e
};

/* DS 0x801c431c (pMwork) */
MWORK *pMwork = &Mcard;

/* DS 0x801c4320 (Mc_area_name) */
UCHAR Mc_area_name[21][29] = {
	{ 0x82, 0x76, 0x82, 0x81, 0x82, 0x89, 0x82, 0x94, 0x82, 0x89, 0x82, 0x8e, 0x82, 0x87, 0x81, 0x40,
	  0x82, 0x71, 0x82, 0x8f, 0x82, 0x8f, 0x82, 0x8d, 0x81, 0x40, 0x00, 0x00, 0x00 },
	{ 0x82, 0x67, 0x82, 0x81, 0x82, 0x8c, 0x82, 0x8c, 0x81, 0x40, 0x81, 0x40, 0x81, 0x40, 0x81, 0x40,
	  0x81, 0x40, 0x81, 0x40, 0x81, 0x40, 0x81, 0x40, 0x81, 0x40, 0x00, 0x00, 0x00 },
	{ 0x82, 0x63, 0x82, 0x81, 0x82, 0x92, 0x82, 0x8b, 0x81, 0x40, 0x82, 0x71, 0x82, 0x8f, 0x82, 0x8f,
	  0x82, 0x8d, 0x81, 0x40, 0x81, 0x40, 0x81, 0x40, 0x81, 0x40, 0x00, 0x00, 0x00 },
	{ 0x82, 0x72, 0x82, 0x94, 0x82, 0x8f, 0x82, 0x92, 0x82, 0x85, 0x82, 0x92, 0x82, 0x8f, 0x82, 0x8f,
	  0x82, 0x8d, 0x81, 0x40, 0x82, 0x6b, 0x81, 0x40, 0x81, 0x40, 0x00, 0x00, 0x00 },
	{ 0x82, 0x72, 0x82, 0x94, 0x82, 0x8f, 0x82, 0x92, 0x82, 0x85, 0x82, 0x92, 0x82, 0x8f, 0x82, 0x8f,
	  0x82, 0x8d, 0x81, 0x40, 0x82, 0x71, 0x81, 0x40, 0x81, 0x40, 0x00, 0x00, 0x00 },
	{ 0x82, 0x62, 0x82, 0x8f, 0x82, 0x8e, 0x82, 0x94, 0x82, 0x92, 0x82, 0x8f, 0x82, 0x8c, 0x81, 0x40,
	  0x82, 0x71, 0x82, 0x8f, 0x82, 0x8f, 0x82, 0x8d, 0x82, 0x50, 0x00, 0x00, 0x00 },
	{ 0x82, 0x62, 0x82, 0x8f, 0x82, 0x8e, 0x82, 0x94, 0x82, 0x92, 0x82, 0x8f, 0x82, 0x8c, 0x81, 0x40,
	  0x82, 0x71, 0x82, 0x8f, 0x82, 0x8f, 0x82, 0x8d, 0x82, 0x51, 0x00, 0x00, 0x00 },
	{ 0x82, 0x76, 0x82, 0x81, 0x82, 0x94, 0x82, 0x85, 0x82, 0x92, 0x81, 0x40, 0x82, 0x6f, 0x82, 0x8f,
	  0x82, 0x8f, 0x82, 0x8c, 0x81, 0x40, 0x81, 0x40, 0x81, 0x40, 0x00, 0x00, 0x00 },
	{ 0x82, 0x65, 0x82, 0x81, 0x82, 0x83, 0x82, 0x94, 0x82, 0x8f, 0x82, 0x92, 0x82, 0x99, 0x81, 0x40,
	  0x81, 0x40, 0x81, 0x40, 0x81, 0x40, 0x81, 0x40, 0x81, 0x40, 0x00, 0x00, 0x00 },
	{ 0x82, 0x6f, 0x82, 0x95, 0x82, 0x8d, 0x82, 0x90, 0x81, 0x40, 0x82, 0x71, 0x82, 0x8f, 0x82, 0x8f,
	  0x82, 0x8d, 0x81, 0x40, 0x81, 0x40, 0x81, 0x40, 0x81, 0x40, 0x00, 0x00, 0x00 },
	{ 0x82, 0x72, 0x82, 0x85, 0x82, 0x83, 0x82, 0x95, 0x82, 0x92, 0x82, 0x89, 0x82, 0x94, 0x82, 0x99,
	  0x81, 0x40, 0x82, 0x71, 0x82, 0x8f, 0x82, 0x8f, 0x82, 0x8d, 0x00, 0x00, 0x00 },
	{ 0x82, 0x6c, 0x82, 0x8f, 0x82, 0x8e, 0x82, 0x89, 0x82, 0x94, 0x82, 0x8f, 0x82, 0x92, 0x81, 0x40,
	  0x82, 0x71, 0x82, 0x8f, 0x82, 0x8f, 0x82, 0x8d, 0x81, 0x40, 0x00, 0x00, 0x00 },
	{ 0x82, 0x66, 0x82, 0x95, 0x82, 0x8e, 0x81, 0x40, 0x82, 0x72, 0x82, 0x88, 0x82, 0x8f, 0x82, 0x90,
	  0x81, 0x40, 0x81, 0x40, 0x81, 0x40, 0x81, 0x40, 0x81, 0x40, 0x00, 0x00, 0x00 },
	{ 0x82, 0x62, 0x82, 0x81, 0x82, 0x82, 0x82, 0x89, 0x82, 0x8e, 0x81, 0x40, 0x81, 0x40, 0x81, 0x40,
	  0x81, 0x40, 0x81, 0x40, 0x81, 0x40, 0x81, 0x40, 0x81, 0x40, 0x00, 0x00, 0x00 },
	{ 0x82, 0x73, 0x82, 0x92, 0x82, 0x81, 0x82, 0x89, 0x82, 0x8e, 0x81, 0x40, 0x81, 0x40, 0x81, 0x40,
	  0x81, 0x40, 0x81, 0x40, 0x81, 0x40, 0x81, 0x40, 0x81, 0x40, 0x00, 0x00, 0x00 },
	{ 0x82, 0x72, 0x82, 0x83, 0x82, 0x85, 0x82, 0x8e, 0x82, 0x81, 0x82, 0x92, 0x82, 0x89, 0x82, 0x8f,
	  0x81, 0x40, 0x82, 0x50, 0x82, 0x93, 0x82, 0x94, 0x81, 0x40, 0x00, 0x00, 0x00 },
	{ 0x82, 0x72, 0x82, 0x83, 0x82, 0x85, 0x82, 0x8e, 0x82, 0x81, 0x82, 0x92, 0x82, 0x89, 0x82, 0x8f,
	  0x81, 0x40, 0x82, 0x51, 0x82, 0x8e, 0x82, 0x84, 0x81, 0x40, 0x00, 0x00, 0x00 },
	{ 0x82, 0x53, 0x82, 0x94, 0x82, 0x88, 0x81, 0x40, 0x82, 0x72, 0x82, 0x95, 0x82, 0x92, 0x82, 0x96,
	  0x82, 0x89, 0x82, 0x96, 0x82, 0x8f, 0x82, 0x92, 0x81, 0x40, 0x00, 0x00, 0x00 },
	{ 0x82, 0x64, 0x82, 0x77, 0x81, 0x40, 0x82, 0x61, 0x82, 0x81, 0x82, 0x94, 0x82, 0x94, 0x82, 0x8c,
	  0x82, 0x85, 0x81, 0x40, 0x82, 0x50, 0x81, 0x40, 0x81, 0x40, 0x00, 0x00, 0x00 },
	{ 0x82, 0x64, 0x82, 0x77, 0x81, 0x40, 0x82, 0x61, 0x82, 0x81, 0x82, 0x94, 0x82, 0x94, 0x82, 0x8c,
	  0x82, 0x85, 0x81, 0x40, 0x82, 0x51, 0x81, 0x40, 0x81, 0x40, 0x00, 0x00, 0x00 },
	{ 0x82, 0x64, 0x82, 0x77, 0x81, 0x40, 0x82, 0x61, 0x82, 0x81, 0x82, 0x94, 0x82, 0x94, 0x82, 0x8c,
	  0x82, 0x85, 0x81, 0x40, 0x82, 0x52, 0x81, 0x40, 0x81, 0x40, 0x00, 0x00, 0x00 }
};

/* DS 0x801c4584 (Mess_ctrl) */
UCHAR Mess_ctrl[6] = {
	0xfe, 0xfd, 0xfb, 0xfa, 0xf9, 0xf8
};

/* Print14 forwards &pPtr to Print_main; DS passes one extra zero word after the string (sw zero,0x14(sp)). */
typedef long (*PRINT14_VA)(ULONG x, ULONG y, ULONG c, ULONG p, UCHAR *pPtr, ...);

/* DS 0x801c458c (Mc_slot_ofs) */
UCHAR Mc_slot_ofs[16] = {
	0x04, 0x06, 0x04, 0x06, 0x04, 0x06, 0x04, 0x06,
	0x04, 0x06, 0x00, 0x05, 0x00, 0x00, 0x03, 0x00
};

/* DS 0x801c45a0 (Mc_prev_slot) - uninitialised; the first byte of the overlay .bss, ahead of Mcard */
static UCHAR Mc_prev_slot;

/* DS 0x801c45a8 (Mcard) - memory card work block, 0x11ec bytes, the last item of the overlay file */
MWORK Mcard;

/* ------------------------------------------------------------------ */
/* Mem_card — MEMCARD overlay task entry                                */
/* ------------------------------------------------------------------ */
/* If Task_status(0) returns 1, the task suspends level 0, runs Card_access
 * and signals level 0. Otherwise, if Task_status(2) returns 1, it suspends level 2, runs Card_access,
 * clears Main.Bg_chg_flg and signals level 2. If neither status is 1 it returns without signalling.
 * Both signalling paths end with Task_exit. */
/* DS 0x801bfd14 (Mem_card) */
/* STRICT */
void Mem_card(void)
{
	ULONG Level;

	if (Task_status(0) == 1) {
		Task_suspend(0);
		Card_access();
		Level = 0;
	} else {
		if (Task_status(2) != 1) {
			return;
		}
		Task_suspend(2);
		Card_access();
		Main.Bg_chg_flg = 0;
		Level = 2;
	}
	Task_signal(Level);
	Task_exit();
}

/* ------------------------------------------------------------------ */
/* Static helpers (no PSYQ symbol records; Ghidra MEMCARD::801bfd9c */
/* and MEMCARD::801bfe5c)                                           */
/* ------------------------------------------------------------------ */

/* Walks message Msg: sums glyph advances (msg_space width for codes
 * below 0x57 when Mode != 0, otherwise a fixed 14 px advance). Control
 * codes listed in Mess_ctrl skip their operand bytes; code 0 ends the
 * string. Returns the left X origin that centres the text in 320 px. */
/* DS 0x801bfd9c (Mess_center_x) */
/* STRICT */
static int Mess_center_x(int Msg, int Mode)
{
	int Width;
	UINT Ch;
	UINT Ctrl;
	UCHAR *pChar;

	Width = 0;
	pChar = &Mess_text[Mess_offs[Msg]];
	for (;;) {
		Ch = *pChar;
		if (Ch >= 0xEE) {
			for (Ctrl = 0; Ctrl < 6; Ctrl++) {
				if (*pChar == Mess_ctrl[Ctrl]) {
					if (Ctrl == 0) {
						goto Done;
					}
					pChar++;
					break;
				}
			}
		} else {
			if (Mode != 0 && Ch < 0x57) {
				Width += (signed char)msg_space[Ch * 2 + 1];
			} else {
				Width += 0xE;
			}
		}
		pChar++;
	}
Done:
	return (short)((0x140 - Width) >> 1);
}

/* Return pixel width of message Msg (same walk as Mess_center_x). */
/* DS 0x801bfe5c (Mess_width) */
/* STRICT */
static int Mess_width(int Msg)
{
	int Width;
	UINT Ch;
	UINT Ctrl;
	UCHAR *pChar;

	Width = 0;
	pChar = &Mess_text[Mess_offs[Msg]];
	for (;;) {
		Ch = *pChar;
		if (Ch >= 0xEE) {
			for (Ctrl = 0; Ctrl < 6; Ctrl++) {
				if (*pChar == Mess_ctrl[Ctrl]) {
					if (Ctrl == 0) {
						goto Done;
					}
					pChar++;
					break;
				}
			}
		} else {
			if (Ch < 0x57) {
				Width += (signed char)msg_space[Ch * 2 + 1];
			} else {
				Width += 0xE;
			}
		}
		pChar++;
	}
Done:
	return (short)Width;
}

/* ------------------------------------------------------------------ */
/* Card_access — main memory card menu state machine                    */
/* ------------------------------------------------------------------ */
/* Callees and call counts are the same as in retail. Rno is a UCHAR register
 * that is only ever assigned constants (the retail call to Card_mess_disp passes it without a mask); X, i and
 * c_tmp are the temporaries of the states. State 6 tests the Card_check result as `if (err != 0) switch (err)`
 * with the case 0 body after the switch bodies (retail: beq, dead beq, slti, bne chain); the 25-state switch on Rno is a jump table. The exit code (cancel_snd, exit_check,
 * exit_card) sits after the loop as in retail. The pad repeat counter rpt_cnt is stored directly in the two arms
 * (6 after a new press, 2 otherwise) and its decrement sits behind the pad block, as in retail. The frame is 664
 * bytes here against 672 in retail: retail spills the item_bak pointer (0x270) and reserves one more 8-byte spill
 * slot (0x268) that no instruction reads. cursor_max is a spilled local as in retail (with rpt_cnt, cursor_prev,
 * equip_bak, Mode and sel_cursor): the do { } while (0) around the item part of state 0xb raises the loop depth of
 * its references, which changes the allocator priorities so that cursor_max loses its register.
 *
 * Wave 22 declaration-order reconciliation (full retail read, lines 274-923 of src-retail/prog/mem_card.c):
 * mapped every one of retail's 17 top-level locals plus its two block-scoped ones (unsigned long X inside
 * case SLOT_CHECK, long D0 inside case SAVE) against this tree's declaration list, then tested the ordering/
 * grouping lever in four separate, independently rebuilt-and-gated steps, each confirmed byte-for-byte
 * IDENTICAL to the pre-change OBJ (not just equal words_diff -- the full overlay_diff_regions dump matched
 * region-for-region): (1) reordering the flat declaration list into retail's exact relative sequence; (2)
 * moving item_idx/item_num into block scope inside the state-0xb do{} (matching retail's own block-scoped
 * D0 there) instead of leaving them top-level; (3) reordering the four earliest assignments (Rno=0,
 * blink_cnt=0, pMc=pMwork, cursor=0) to match retail's four declaration-initializer positions (Rno0, Ccnt,
 * p, Cursor are retail's only initialized locals, interleaved with uninitialized Key_wait/Err_code/Finfo);
 * (4) eliminating the single-use u_tmp temporary in state LOAD's Flg_ck check so that statement matches
 * retail's exact "else if( Flg_ck(...) ) goto pop;" inline shape with no named local at all. None of these
 * moved a single word -- this GCC 2.95.2 -O2 configuration evidently normalises/CSEs these particular
 * source-level shapes away before register allocation ever sees them, so neither declaration position nor
 * declaration scope nor first-assignment order is, by itself, the lever that decides blink_cnt's register
 * letter or item_bak's spill-vs-keep outcome for this function. A fifth step -- reverting case FILE_SEL's
 * merged Card_search(c_tmp, &File_info, pattern) call back to retail's literal two-call-sites-per-branch
 * source shape (removing pattern/c_tmp) -- was also tried and made things measurably WORSE (2564 -> 3646
 * words_diff) and was reverted; the merged single-call form with the pattern/c_tmp temporaries is therefore
 * load-bearing here (most likely because retail's own compiler cross-jump-merges the two call sites the
 * same way, the same mechanism noted in retail's own source comment about the SLOT_CHECK/FORMAT_CHECK/
 * ERR_MESS2/OVERWRITE Card_poll tails), and must not be undone by a future pass chasing this same lead. */
/* DS 0x801bff10 (Card_access) */
/* CODEGEN: same states, calls and stores as DS; register allocation differs, ours keeps item_bak in a register (DS spills it) and the frame is 8 bytes smaller; it compiles to 1350 words where DS has 1355 */
void Card_access(void)
{
	/* Declaration order below follows retail's Card_access exactly: Rno0, Key_wait, Ccnt, p,
	 * Err_code, Finfo, Cursor, Cursor_range, Cursor_old, Card_mess, Item_work_bak, Equip_no_bak,
	 * Mode, i, Dcursor, Fname_bak, pSave_info -- then this tree's extra non-retail temporaries
	 * (retail inlines each of these at its point of use instead of naming it) in their original
	 * relative order, so none of them claims an early pseudo-register ahead of a real retail local. */
	register UCHAR Rno;
	char rpt_cnt;
	register UINT blink_cnt;
	register MWORK *pMc;
	register UCHAR err_code;
	CFILE_INFO File_info;
	register UCHAR cursor;
	UCHAR cursor_max;
	UCHAR cursor_prev;
	char msg_buf [72];
	UCHAR item_bak [48];
	UCHAR equip_bak;
	UCHAR Mode;
	UCHAR i;
	UCHAR sel_cursor;
	char title_bak [24];
	SAVE_BLOCK *pSave_info;
	BOOL ready;
	int i_tmp;
	UINT res;
	char *pattern;
	char c_tmp;
	register ULONG X;
	UCHAR *pItem_bak;

	/* Assignment order below follows retail's own init order exactly: Rno0=SLOT_CHECK, Ccnt=0,
	 * p=pMwork, Cursor=0 are retail's four declaration initializers (interleaved with the
	 * uninitialized Key_wait/Err_code/Finfo at positions 2/5/6), so the first value each gets
	 * is assigned in that same relative order here even though none of ours use an initializer. */
	Rno = 0;
	blink_cnt = 0;
	pMc = pMwork;
	cursor = 0;
	Mode = (G.System_flg >> 10) & 1;
	G.System_flg &= ~SYS_CARD_LOAD;
	Cardaccess_init(Mode);
	pMc->Pad_stop = 1;
	pMc->Card_err_flg = 0;
	pMc->Card_ready = 0;
	do {
		pMc->Card_poll_req = 0;
		if (pMc->Pad_stop == 0) {
			if ((G.Padd1_trg & 0x5000) != 0) {
				rpt_cnt = 6;
			} else {
				if (rpt_cnt != 0) {
					goto rpt_dec;
				}
				rpt_cnt = 2;
			}
			if (Rno == 2) {
				if ((G.Padd1 & 0x1000) != 0) {
					blink_cnt = 0;
					cursor--;
					Snd_se_stad(0x4040000, (VECTOR *)0x0);
				}
				if ((G.Padd1 & 0x4000) != 0) {
					blink_cnt = 0;
					cursor++;
					Snd_se_stad(0x4040000, (VECTOR *)0x0);
				}
				if ((signed char)cursor < 0) {
					cursor = cursor_max;
				}
				if (cursor_max < cursor) {
					cursor = 0;
				}
			} else {
				if (Rno == 7) {
					if (((G.Padd1 & 0x1000) != 0) && (cursor == 0)) {
						if (pMc->Scrl_ofs != 0) {
							Rno = 0x13;
							blink_cnt = 0;
							pMc->Scrl_ofs--;
							pMc->Scrl_slide_y = -20;
							Snd_se_stad(0x4040000, (VECTOR *)0x0);
							goto cursor_range;
						}
						if ((G.Padd1_trg & 0x1000) != 0) {
							Rno = 0x15;
							cursor = 4;
							blink_cnt = 0;
							pMc->Scrl_ofs = 10;
							pMc->Pad_stop = 1;
							Snd_se_stad(0x4040000, (VECTOR *)0x0);
							goto cursor_range;
						}
					}
					if (((G.Padd1 & 0x4000) != 0) && (cursor == 4)) {
						if (pMc->Scrl_ofs < 10) {
							pMc->Scrl_ofs++;
							Rno = 0x14;
							blink_cnt = 0;
							Snd_se_stad(0x4040000, (VECTOR *)0x0);
							goto cursor_range;
						}
						if ((G.Padd1_trg & 0x4000) != 0) {
							Rno = 0x15;
							cursor = 0;
							blink_cnt = 0;
							pMc->Scrl_ofs = 0;
							pMc->Pad_stop = 1;
							Snd_se_stad(0x4040000, (VECTOR *)0x0);
							goto cursor_range;
						}
					}
				}
				if (((G.Padd1 & 0x1000) != 0) && (cursor != 0)) {
					blink_cnt = 0;
					cursor--;
					Snd_se_stad(0x4040000, (VECTOR *)0x0);
				}
				if (((G.Padd1 & 0x4000) != 0) && (cursor < cursor_max)) {
					blink_cnt = 0;
					cursor++;
					Snd_se_stad(0x4040000, (VECTOR *)0x0);
				}
			}
cursor_range:
			if ((cursor_max != 0) && (cursor_max < cursor)) {
				cursor = cursor_max;
			}
			pMc->Blink_phase = 0;
			goto pad_done;
rpt_dec:
			rpt_cnt--;
		}
pad_done:
		if (cursor != cursor_prev) {
			blink_cnt = 0;
		}
		blink_cnt = (blink_cnt + 1) & 0x1f;
		pMc->Blink_phase = (char)(blink_cnt >> 4);
		cursor_prev = cursor;
		switch (Rno) {
		case SLOT_CHECK:
			{
				ULONG X;
				X = Wslot_check();
				if (X == 1 || X == 2) {
					pMc->Port = X & 1;
					if (pMc->Win_show_flg != 0) {
						cursor = 0;
						blink_cnt = 0;
						Rno = 0x18;
						break;
					}
					Rno = 5;
					break;
				}
				if (X == 3) {
					goto card_err_clear;
				}
			}
			Rno = 2;
			blink_cnt = 0;
			pMc->Pad_stop = 0;
			cursor = 0;
			break;
		case 1:
			cursor_max = 1;
			if (((G.Key_trg & 0x1000) != 0) || ((G.Padd_trg & 0x800) != 0)) {
				if (cursor == 1) goto cancel_snd;
				Snd_se_stad(0x4060000, (VECTOR *)0x0);
				Rno = 0;
				cursor = 0;
				pMc->Pad_stop = cursor_max;
			} else if ((G.Key_trg & 0x2000) != 0) {
				goto cancel_snd;
			}
			break;
		case SEL_SLOT:
			cursor_max = 2;
			if (((G.Key_trg & 0x1000) != 0) || ((G.Padd_trg & 0x800) != 0)) {
				if (cursor == 2) goto cancel_snd;
				Snd_se_stad(0x4060000, (VECTOR *)0x0);
				pMc->Port = cursor;
				pMc->Pad_stop = 1;
				if (pMc->Win_show_flg == 0) {
					Rno = 5;
				} else {
					cursor = 0;
					blink_cnt = 0;
					Rno = 0x18;
				}
			} else if ((G.Key_trg & 0x2000) != 0) {
				goto cancel_snd;
			}
			break;
		case ERR_MESS:
			cursor_max = 0;
			cursor = 0;
			if ((UCHAR)(err_code - 2) < 2U) {
				pMc->Unk_11d5 = 1;
			}
			if (((G.Key_trg & 0x3000) != 0) || ((G.Padd_trg & 0x800) != 0)) {
				Snd_se_stad(0x4050000, (VECTOR *)0x0);
				Rno = 1;
				pMc->Pad_stop = 0;
				pMc->Scrl_slide_y = 0;
				pMc->Scrl_ofs = 0;
				goto clear_flag_11d5;
			}
			break;
		case 4:
			Rno = 5;
			break;
		case 5:
			i_tmp = Mess_center_x(0x4b, 1);
			Rno = 6;
			Mess_print((int)(short)i_tmp, 0xb2, Mess_text + Mess_offs[7], 0x4002);
			i_tmp = Mess_center_x(0x4b, 1);
			Mess_print((int)(short)i_tmp, 0xc0, Mess_text + Mess_offs[75], 0x4002);
			Task_sleep(1);
			break;
		case 6:
			cursor_max = 5;
			pMc->Pad_stop = 0;
			err_code = Card_check(pMc->Port);
			if (err_code != 0) {
				switch (err_code) {
				case 1:
				case 2:
					Rno = 3;
					err_code = 4;
					break;
				case 3:
					Rno = 3;
					err_code = 1;
					break;
				}
			} else {
				err_code = Card_format_check(pMc->Port);
				if (err_code == 0) {
					err_code = Check_card(pMc->F_num);
					Card_search(pMc->Port, &File_info, "");
					pMc->Card_total_size = File_info.total_size;
				}
				switch (err_code) {
				case 1:
					Rno = 3;
					err_code = 4;
					break;
				case 0:
					if (Mode == 1) {
						Rno = 3;
						if (pMc->File_info.num == 0) {
							err_code = 3;
							break;
						}
					}
					if (Mode == 0) {
						if (pMc->File_info.num == 0) {
							Rno = 3;
							if (pMc->Card_total_size == 0x1e000) {
								err_code = 2;
								break;
							}
						}
					}
					blink_cnt = 0;
					cursor = G.Save_cursor & 0xf;
					Rno = 7;
					pMc->Scrl_ofs = G.Save_cursor >> 4;
					break;
				case 2:
					if (Mode == 1) {
						Rno = 3;
						err_code = 9;
					} else {
						cursor = 1;
						Rno = 0xf;
					}
					break;
				case 3:
					Rno = 3;
					err_code = 1;
					break;
				}
			}
			break;
		case 7:
			cursor_max = 4;
			pMc->Unk_11d5 = 1;
			G.Save_cursor = cursor | pMc->Scrl_ofs << 4;
			if (((G.Key_trg & 0x1000) != 0) || ((G.Padd_trg & 0x800) != 0)) {
				Snd_se_stad(0x4060000, (VECTOR *)0x0);
				sel_cursor = cursor;
				if (pMwork->Ident_sel != 0) {
					c_tmp = pMc->Port;
					pattern = "BASLUS-00748*";
				} else {
					c_tmp = pMc->Port;
					pattern = "BASLUS-00421*";
				}
				Card_search(c_tmp, &File_info, pattern);
				if (File_info.num == 0) {
					VSync(0);
					err_code = Card_check(pMc->Port);
					Rno = 3;
					if (err_code != 0) {
						err_code = 4;
						goto clear_flag_11d5;
					}
				}
				Rno = 8;
				pMc->Pad_stop = 1;
				goto clear_flag_11d5;
			} else if ((G.Key_trg & 0x2000) != 0) {
				Snd_se_stad(0x4050000, (VECTOR *)0x0);
				blink_cnt = 0;
				if (pMc->Win_show_flg != 0) {
					cursor = pMc->Ident_sel;
					Rno = 0x18;
				} else {
					Rno = 0x16;
				}
				goto clear_flag_11d5;
			} else {
				ready = Card_poll(pMc->Port);
				if (ready == 0) break;
				Rno = 3;
				err_code = 4;
				pMc->Port = 0;
				goto clear_flag_11d5;
			}
			break;
		case 8:
			cursor = sel_cursor;
			if (Mode == 0) {
				strcpy(title_bak, File_info.title[cursor + pMc->Scrl_ofs]);
				i = 0;
				do {
					File_info.title[cursor + pMc->Scrl_ofs][i] = 0;
					i++;
				} while (i < 0x16);
				if (pMwork->Ident_sel != 0) {
					memcpy(File_info.title[cursor + pMc->Scrl_ofs], "BASLUS-0074800", 15);
					} else {
					memcpy(File_info.title[cursor + pMc->Scrl_ofs], "BASLUS-0042100", 15);
					}
				File_info.title[cursor + pMc->Scrl_ofs][12] += (cursor + pMc->Scrl_ofs) / 10;
				File_info.title[cursor + pMc->Scrl_ofs][13] += (cursor + pMc->Scrl_ofs) % 10;
				File_info.title[cursor + pMc->Scrl_ofs][14] = 0;
				Rno = 0x12;
				if ((UCHAR)pMc->F_num[cursor + (UCHAR)pMc->Scrl_ofs] < 0xf) {
					pMc->Sel_row_bk = cursor;
					cursor = 1;
					pMc->Pad_stop = 0;
				} else {
					Rno = 9;
					if (pMc->Card_total_size == 0x1e000) {
						err_code = 2;
						Rno = 0x11;
						pMc->Sel_row_bk = cursor;
					}
				}
				break;
			}
			if (pMc->F_num[cursor + (UCHAR)pMc->Scrl_ofs] == 15) {
				Rno = 0x11;
				err_code = 3;
				goto slot_err_show;
			}
			pSave_info = (SAVE_BLOCK *)((UCHAR *)pMc->Save_info + (cursor + (UCHAR)pMc->Scrl_ofs) * 0x80);
			if ((G.System_flg & SYS_EX_BATTLE) != 0) {
				if ((pSave_info->Status_bak & 0x4000) == 0) {
					Rno = 0x11;
					err_code = 10;
					goto slot_err_show;
				}
			} else if (((pSave_info->Status_bak & 0x4000) == 0) && (1 < (UINT)(pSave_info->Pl_id - 0xc)) && ((pSave_info->Pl_id & 1) != 0)) {
				Rno = 0x11;
				err_code = 7;
				goto slot_err_show;
			}
			goto slot_ok;
slot_err_show:
			pMc->Pad_stop = 0;
			pMc->Sel_row_bk = cursor;
			break;
slot_ok:
			i_tmp = Mess_center_x(0x4b, 1);
			Rno = 0xd;
			Mess_print((int)(short)i_tmp, 0xba, Mess_text + Mess_offs[16], 0x4002);
			i_tmp = Mess_center_x(0x4b, 1);
			Mess_print((int)(short)i_tmp, 0xca, Mess_text + Mess_offs[75], 0x4002);
			break;
		case 9:
			i_tmp = Mess_center_x(0x4b, 1);
			Rno = 10;
			Mess_print((int)(short)i_tmp, 0xb2, Mess_text + Mess_offs[74], 0x4002);
			i_tmp = Mess_center_x(0x4b, 1);
			Mess_print((int)(short)i_tmp, 0xc0, Mess_text + Mess_offs[75], 0x4002);
			break;
		case 10:
			i_tmp = Mess_center_x(0x4b, 1);
			Rno = 0xb;
			Mess_print((int)(short)i_tmp, 0xb2, Mess_text + Mess_offs[74], 0x4002);
			i_tmp = Mess_center_x(0x4b, 1);
			Mess_print((int)(short)i_tmp, 0xc0, Mess_text + Mess_offs[75], 0x4002);
			break;
		case 0xb:
			/* The block is a loop of one pass: the compiler weights its references by the loop depth (see the function header).
			 * item_idx and item_num are declared here, block-scoped, matching retail's own block-scoped "long D0" inside this
			 * same SAVE case (retail: "case SAVE: { long D0; ... } Save_cnt++; ..."). */
			do {
				long item_idx;
				UCHAR item_num;

				pItem_bak = item_bak;
				Memcpy(pItem_bak, G.SaveData.Item_work, 0x2c);
				equip_bak = G.SaveData.Equip_no;
				item_idx = Search_item_id(0x1e);
				cursor = sel_cursor;
				item_num = G.SaveData.Item_work[item_idx].Num - 1;
				G.SaveData.Item_work[item_idx].Num = item_num;
				if (item_num == 0) {
					G.SaveData.Item_work[item_idx].Id   = 0;
					G.SaveData.Item_work[item_idx].Size = 0;
					Sort_item();
				}
			} while (0);
			G.SaveData.Save_cnt++;
			Save_push();
			Memcpy(&pMc->Save_info[cursor + (UCHAR)pMc->Scrl_ofs], &G.SaveData.Game_play_time, 0x80);
			Card_mess_make(msg_buf, (ULONG)&G.SaveData,cursor + pMc->Scrl_ofs);
			err_code = Card_write(&G.SaveData, pMc->Port, ((char *)File_info.title) + (cursor + (UCHAR)pMc->Scrl_ofs) * 0x16, msg_buf, 0x800);
			if (err_code != 0) {
				err_code = 5;
				G.SaveData.Save_cnt--;
				Memcpy(G.SaveData.Item_work, pItem_bak, 0x2c);
				Rno = 3;
				G.SaveData.Equip_no = equip_bak;
				pMc->Pad_stop = 0;
				break;
			}
			pMc->F_num[cursor + (UCHAR)pMc->Scrl_ofs] = 0;
			pMc->Msg_idx = -1;
			pMc->Anim_step = 0;
			Rno = 0xc;
			pMc->Anim_wait = Mc_wait_tbl[0] >> 1;
		case 0xc:
			pMc->Anim_wait--;
			if (pMc->Anim_wait == 0) {
				pMc->Msg_idx++;
				if ((signed char)pMc->Msg_idx < 0)
					goto exit_card;
				pMc->Anim_step++;
				pMc->Anim_wait = Mc_wait_tbl[pMc->Anim_step] >> 1;
			}
			break;
		case 0xd:
			Rno = 0xe;
			break;
		case LOAD:
			cursor = sel_cursor;
			res = Card_read(&pMc->Card_save, pMc->File_info.title[(UINT)(UCHAR)pMc->F_num[cursor + (UCHAR)pMc->Scrl_ofs]], 0x800, 0);
			err_code = 6;
			if ((res & 0xff) != 0) {
				Rno = 0x11;
				pMc->Sel_row_bk = cursor;
				pMc->Pad_stop = 0;
				break;
			}
			memcpy16((ULONG *)&G.SaveData, (ULONG *)&pMc->Card_save, 0x798);
			if ((UINT)(G.SaveData.Pl_id - 0xc) < 2) {
				X = G.System_flg & ~SYS_TOFU_SURVIVOR;
				G.System_flg = X | SYS_TIMER;
				G.Next_cut_no = (UCHAR)G.SaveData.Cut_no;
				err_code = 1;
				if (G.SaveData.Pl_id == 0xd) {
					G.System_flg = X | SYS_TOFU_SURVIVOR | SYS_TIMER;
				}
			} else {
				G.Status_flg = G.SaveData.Status_bak;
				if ((G.SaveData.Status_bak & 0x4000) != 0) {
					G.ExData[3] = G.SaveData.Pl_id;
					G.ExData[1] = (UCHAR)G.SaveData.Dummy[1];
					G.ExData[2] = (UCHAR)G.SaveData.Sce_timer;
					Memcpy(G.ExData + 4, G.SaveData.ExData3 + 8, 0x3c);
				}
				if ((G.System_flg & SYS_EX_BATTLE) == 0) {
					if ((G.Status_flg & STAT_EX_SAVE) == 0) goto load_pop_exit;
				} else if (Flg_ck(G.SaveData.Common_flg, 0xfe) != 0) {
					goto load_pop_exit;
				}
				G.System_flg |= SYS_EX_BATTLE;
				G.Next_cut_no = (UCHAR)G.SaveData.Cut_no;
				err_code = 1;
			}
			goto exit_check;
load_pop_exit:
			Load_pop();
			goto exit_card;
		case 0xf:
			cursor_max = 1;
			if (((G.Key_trg & 0x1000) == 0) && ((G.Padd_trg & 0x800) == 0)) {
				if ((G.Key_trg & 0x2000) != 0) {
					Snd_se_stad(0x4050000, (VECTOR *)0x0);
					Rno = 0;
					cursor = 0;
					pMc->Pad_stop = cursor_max;
				}
				goto card_poll_wait;
			}
			if (cursor == 0) {
				Snd_se_stad(0x4060000, (VECTOR *)0x0);
				Rno = 0x10;
			} else {
				Snd_se_stad(0x4050000, (VECTOR *)0x0);
				cursor = 0;
				Rno = 1;
			}
			break;
		case CARD_CHECK:
			res = Card_check(pMc->Port);
			if ((res & 0xff) == 0) {
				err_code = Card_format_check(pMc->Port);
				if (err_code == 2) {
					res = Card_format(pMc->Port);
					Rno = 5;
					if (res == 0) {
						G.Save_cursor = 0;
						pMc->Pad_stop = 1;
						break;
					}
				}
				err_code = 0;
				Rno = 3;
			} else {
				err_code = (UINT)((res & 0xff) == 1) << 2;
				cursor = 0;
				Rno = 3;
			}
			break;
		case 0x11:
			cursor = 0;
			cursor_max = 0;
			if (((G.Key_trg & 0x3000) != 0) || ((G.Padd_trg & 0x800) != 0)) {
				pMc->Pad_stop = 0;
				Snd_se_stad(0x4040000, (VECTOR *)0x0);
				Rno = 7;
				if (err_code == 2) {
					Rno = 1;
					pMc->Scrl_slide_y = 0;
					pMc->Scrl_ofs = 0;
				} else {
					cursor_max = pMc->Sel_row_bk;
					cursor = cursor_max;
					blink_cnt = 0;
				}
			}
			i_tmp = Mess_center_x(err_code + 0x14, 1);
			Mess_print((int)(short)i_tmp, 0xc4, Mess_text + Mess_offs[20 + err_code], 0x4012);
			goto card_poll_wait;
		case 0x12:
			cursor_max = 1;
			if (((G.Key_trg & 0x1000) != 0) || ((G.Padd_trg & 0x800) != 0)) {
				if (cursor == 0) {
					Snd_se_stad(0x4060000, (VECTOR *)0x0);
					blink_cnt = 0;
					pMc->Pad_stop = cursor_max;
					Rno = 9;
				} else {
					Snd_se_stad(0x4050000, (VECTOR *)0x0);
					Rno = 7;
					blink_cnt = 0;
				}
				cursor_max = pMc->Sel_row_bk;
				cursor = cursor_max;
				break;
			}
			if ((G.Key_trg & 0x2000) != 0) {
				Snd_se_stad(0x4050000, (VECTOR *)0x0);
				Rno = 7;
				cursor_max = pMc->Sel_row_bk;
				cursor = cursor_max;
				blink_cnt = 0;
			}
card_poll_wait:
			ready = Card_poll(pMc->Port);
			if (ready == 0) break;
card_err_clear:
			pMc->Port = 0;
			Rno = 3;
			err_code = 4;
			break;
		case SCRL_UP:
			pMc->Scrl_slide_y += 0x14;
			if (pMc->Scrl_slide_y == 0) {
scroll_done:
				Rno = 7;
				blink_cnt = 0;
			}
			break;
		case SCRL_DOWN:
			pMc->Scrl_slide_y -= 0x14;
			if (pMc->Scrl_slide_y == -0x14) {
				pMc->Scrl_slide_y = 0;
				goto scroll_done;
			}
			break;
		case 0x15:
			Rno = 7;
			blink_cnt = 0;
			pMc->Pad_stop = 0;
			break;
		case 0x16:
			/* Retail checks the other slot (Port ^ 1): if a card answers there the
			 * menu returns to the slot select (state 0), otherwise it leaves. */
			res = Card_check(pMc->Port ^ 1);
			cursor = 0;
			if (res != 0) goto card_chk_err;
			Rno = 0;
			break;
		case 0x17:
			cursor_max = 1;
			if ((G.Key_trg & 0x1000) != 0) {
				res = cursor;
				cursor = 0;
				if (res == 0) goto exit_snd;
				Snd_se_stad(0x4060000, (VECTOR *)0x0);
				Rno = 0;
			}
			if ((G.Key_trg & 0x2000) != 0) {
				Snd_se_stad(0x4060000, (VECTOR *)0x0);
				Rno = 0;
			}
			break;
		case 0x18:
			pMc->Pad_stop = 0;
			cursor_max = 1;
			if (((G.Key_trg & 0x1000) != 0) || ((G.Padd_trg & 0x800) != 0)) {
				Snd_se_stad(0x4060000, (VECTOR *)0x0);
				pMc->Ident_sel = cursor;
				Rno = 5;
				pMc->Pad_stop = cursor_max;
			} else if ((G.Key_trg & 0x2000) != 0) {
				Snd_se_stad(0x4050000, (VECTOR *)0x0);
				Rno = 0x16;
				blink_cnt = 0;
clear_flag_11d5:
				pMc->Unk_11d5 = 0;
			}
		}
disp:
		Card_mess_disp(Rno, Mode, cursor, err_code);
		pMc->Card_ready = 0;
		if (pMc->Card_poll_req != 0) {
			i_tmp = Get_card_event();
			if (i_tmp == 1) {
				pMc->Card_ready = 1;
			}
			do {
				i_tmp = VSync(1);
			} while (i_tmp < 300);
		}
		Task_sleep(1);
	} while (1);
cancel_snd:
	if (pMc->Card_err_flg == 0) {
		Snd_se_stad(0x4050000, (VECTOR *)0x0);
	}
exit_check:
	if ((Mode != 0) || ((G.System_flg & SYS_ENDING) == 0)) goto exit_mode_ck;
	Rno = 0x17;
	cursor = 1;
	goto disp;
card_chk_err:
	pMc->Card_err_flg = 1;
	goto cancel_snd;
exit_snd:
	Snd_se_stad(0x4050000, (VECTOR *)0x0);
	goto exit_card;
exit_mode_ck:
	if (Mode == 1) {
		G.System_flg |= SYS_CARD_LOAD;
	}
exit_card:
	Cardaccess_exit(Mode);
}

/* ------------------------------------------------------------------ */
/* Cardaccess_init — set up the memory-card screen: fades, background   */
/* load, draw areas and cursor positions. Mode 0 clears the flag that  */
/* lets the cursor move on entry. (Ghidra MEMCARD::801c143c)        */
/* ------------------------------------------------------------------ */
/* DS 0x801c143c (Cardaccess_init) */
/* STRICT */
void Cardaccess_init(char Mode)
{
	RECT Rc;
	ULONG Status;
	int Width;
	int Centre;
	short Pos;
	MWORK *pMw;

	pMw = pMwork;
	Fade_set(0x101, 0, 7, 3);
	Fade_adjust(1, 0, 0, (RECT *)0);
	Fade_set(0x102, 0, 7, 3);
	Fade_adjust(2, 0, 0, (RECT *)0);
	Fade_set(0x103, 0, 7, 1);
	Fade_adjust(3, 0, 0, (RECT *)0);
	Memclr(pMw, 0x47B);
	Main.Vloop = 2;
	Cd_read(TYPE00_PIX, (ULONG *)0x80198000 /* DS 0x80198000 (Bg_img_buf) */, 0,(UCHAR *)"MEMORY CARD BG");
	Bg_set_mode(0, 0);
	Fade_set(0x200, -0x1800, 7, 1);
	while (Status = Fade_status(0), Status == 0) {
		Task_sleep(1);
	}

	/* Four draw-move records: Scrl_mask[row][col] */
	Width = Mess_width(0x22);
	Rc.x = (short)((0x68 - (short)Width) / 2);
	Width = Mess_width(0x22);
	Rc.w = 0x140 - (0x68 - (short)Width) / 2 * 2;
	Rc.y = 0x114;
	Rc.h = 0xE;
	SetDrawMove(&pMw->Scrl_mask[0][0], &Rc, Rc.x, 0x24);
	Rc.y = 0x18C;
	Rc.h = 0x14;
	SetDrawMove(&pMw->Scrl_mask[1][0], &Rc, Rc.x, 0x9C);
	Rc.y = 0x24;
	Rc.h = 0xE;
	SetDrawMove(&pMw->Scrl_mask[0][1], &Rc, Rc.x, 0x114);
	Rc.y = 0x9C;
	Rc.h = 0x14;
	SetDrawMove(&pMw->Scrl_mask[1][1], &Rc, Rc.x, 0x18C);

	pMw->Bg_kido = 0;
	Width = Mess_width(0x22);
	pMw->Bg_rect.x = (short)((0x68 - (short)Width) / 2) - 4;
	pMw->Bg_rect.y = 0x32;
	Width = Mess_width(0x22);
	pMw->Bg_rect.w = (short)Width + 0xE2;
	pMw->Bg_rect.h = 0x6A;

	pMw->Win_kido = 0;
	Centre = Mess_center_x(0x46, 1);
	Pos = (short)Centre - 11;
	pMw->Win_rect[1].x = Pos;
	pMw->Win_rect[0].x = Pos;
	pMw->Win_rect[0].y = 0x3C;
	pMw->Win_rect[1].y = 0x88;
	pMw->Win_rect[1].w = 0xE6;
	pMw->Win_rect[0].w = 0xE6;
	pMw->Win_rect[1].h = 0x2A;
	pMw->Win_rect[0].h = 0x2A;

	pMw->Mark_step = 1;
	pMw->Win_show_flg = 1;
	pMw->Scrl_ofs = 0;
	pMw->Scrl_slide_y = 0;
	pMw->Arrow_tmr = 0;
	pMw->Pad_stop = 0;
	pMw->Unk_11d5 = 0;
	pMw->Mark_pulse = 0;
	if (Mode == 0 || (G.System_flg & SYS_EX_BATTLE) != 0) {
		pMw->Win_show_flg = 0;
	}
	pMw->Ident_sel = 0;
	if ((G.System_flg & (SYS_EX_BATTLE | SYS_ARRANGE)) != 0) {
		pMw->Ident_sel = 1;
	}
	Task_sleep(2);
}

/* ------------------------------------------------------------------ */
/* Cardaccess_exit — fade the card screen out and, unless Param is 0 or */
/* the system flag 0x200000 is set, request the Vloop and background    */
/* change. (Ghidra MEMCARD::801c1754)                               */
/* ------------------------------------------------------------------ */
/* DS 0x801c1754 (Cardaccess_exit) */
/* STRICT */
void Cardaccess_exit(int Param)
{
	ULONG Status;

	Fade_off(1);
	Fade_off(2);
	Fade_off(3);
	Fade_set(0x200, 0x1800, 7, 1);
	while (Status = Fade_status(0), Status == 0) {
		Task_sleep(1);
	}
	Fade_set(0x200, 0, 7, 1);
	Fade_adjust(0, 0x7FFF, 0xFFFFFF, (RECT *)0);
	Task_sleep(1);
	if (Param == 0 && (G.System_flg & SYS_ENDING) == 0) {
		Main.Vloop = 2;
		Main.Bg_chg_flg = 2;
	}
}

/* ------------------------------------------------------------------ */
/* Mess_disp — memory-card menu display dispatcher (overlay version)    */
/* ------------------------------------------------------------------ */
/* The frame is 152 bytes here against 184 in retail. Callees
 * are the retail calls (Card_blink_head in case 3, case 0xf and the 0x12/7..0x14 list);
 * the compiler here merges one of retail's 35 Mess_center_x call sites. The
 * case bodies follow the retail layout (2, 0x18, 0x12, 7.., 0xf, 1, 3, 0x17).
 * Retail spills the copies of Rno, Cursor and Err_code, the row counter and
 * the animation flag into 8-byte spaced slots (0x60..0x80) instead of the
 * argument home slots and 4-byte slots used here. */
/* DS 0x801c1824 (Card_mess_disp) */
void Card_mess_disp(int Rno, int Mode, UINT Cursor, int Err_code)
{
	ULONG i;
	ULONG Kido_flg;
	ULONG No;
	ULONG Col;
	MWORK *p;
	UCHAR Mess_work[67];
	SAVE_BLOCK *pSave_info;
	UCHAR Disp_ofs;
	UCHAR *pMes;
	UCHAR End_flg;
	ULONG Win_flg;

	p = pMwork;
	Kido_flg = 0;
	Win_flg = 0;
	switch (Rno) {
	case 0:
		break;
	case SEL_SLOT:
		if (Mode == 0) {
			Mess_print((short)Mess_center_x(5, 1), 0x40, MESS_STR(5), 0x4002);
			Mess_print((short)Mess_center_x(3, 1), 0x90, MESS_STR(0), 0x4002);
		} else {
			Mess_print((short)Mess_center_x(6, 1), 0x40, MESS_STR(6), 0x4002);
			Mess_print((short)Mess_center_x(3, 1), 0x90, MESS_STR(1), 0x4002);
		}
		Mess_print((short)Mess_center_x(3, 1), 0x60, MESS_STR(2), 0x4002);
		Mess_print((short)Mess_center_x(3, 1), 0x78, MESS_STR(3), 0x4002);
		Cursor_disp((short)Mess_center_x(3, 1) - 0x10, Cursor * 0x18 + 0x60);
		break;
	case 0x18:
		Mess_print((short)Mess_center_x(0x46, 1) - 0x13, 0x2c, MESS_STR(68), 0x4002);
		Mess_print((short)Mess_center_x(0x46, 1) - 5, 0x40, MESS_STR(70), 0x4002);
		Mess_print((short)Mess_center_x(0x46, 1) - 5, 0x54, MESS_STR(71), 0x4002);
		Mess_print((short)Mess_center_x(0x46, 1) - 0x13, 0x78, MESS_STR(69), 0x4002);
		Mess_print((short)Mess_center_x(0x46, 1) - 5, 0x8c, MESS_STR(72), 0x4002);
		Mess_print((short)Mess_center_x(0x46, 1) - 5, 0xa0, MESS_STR(73), 0x4002);
		Win_flg = 1;
		if (pMwork->Blink_phase == 0) {
			if (Cursor != 0) {
				((PRINT14_VA)Print14)((short)Mess_center_x(0x46, 1) - 0x21, 0x78, 0, 0, (UCHAR *)"&", 0);
			} else {
				((PRINT14_VA)Print14)((short)Mess_center_x(0x46, 1) - 0x21, 0x2c, 0, 0, (UCHAR *)"&", 0);
			}
		}
		break;
	case 0x12:
		Mess_print((short)Mess_center_x(8, 1), 0xb2, MESS_STR(8), 0x4012);
		Mess_print(0x8b, 0xc4, MESS_STR(9), 0x4002);
		Mess_print(0x8b, 0xd6, MESS_STR(10), 0x4002);
		Cursor_disp(0x7b, Cursor * 0x12 + 0xc4);
		((PRINT14_VA)Print14)((0x68 - (short)Mess_width(0x22)) / 2 - 7, p->Sel_row_bk * 0x14 + 0x38, 3, 0, (UCHAR *)"&", 0);
	case 7:
	case 8:
	case 9:
	case 10:
	case 0xb:
	case 0xc:
	case 0xd:
	case 0x11:
	case SCRL_UP:
	case SCRL_DOWN:
		Card_blink_head(Mode);
		for (i = 0; i < ((p->Scrl_slide_y != 0) ? 6 : 5); i++) {
			Col = 0;
			if (Rno == 0x14) {
				No = i + p->Scrl_ofs - 1;
			} else {
				No = i + p->Scrl_ofs;
			}
			if (No < 9) {
				Mess_work[0] = 0;
			} else {
				Mess_work[0] = (No + 1) / 10 + 12;
			}
			Mess_work[2] = 0xfe;
			Mess_work[1] = (No + 1) % 10 + 12;
			do {
				Mess_print((0x68 - (short)Mess_width(0x22)) / 2 + 2, p->Scrl_slide_y + (i * 0x14 + 0x38), Mess_work, 0x4002);
			} while (0);
			Mess_work[0] = 1;
			Mess_work[1] = 0xfe;
			Mess_print((0x68 - (short)Mess_width(0x22)) / 2 + 0x19, p->Scrl_slide_y + (i * 0x14 + 0x38), Mess_work, 2);
			if (p->F_num[No] < 0xf) {
				pSave_info = &p->Save_info[No];
				if (pSave_info->Status_bak & 0x40000000) {
					if (pSave_info->Pl_id & 1) {
						Col = 2;
						Memcpy(Mess_work, MESS_STR(34), 14);
					} else {
						Col = 4;
						Memcpy(Mess_work, MESS_STR(33), 14);
					}
				} else {
					if (pSave_info->Pl_id & 1) {
						Col = 2;
						Memcpy(Mess_work, MESS_STR(32), 14);
					} else {
						Col = 4;
						Memcpy(Mess_work, MESS_STR(31), 14);
					}
				}
				if (pSave_info->Status_bak & 0x4000000) {
					Col = 0;
				}
				if (pSave_info->Status_bak & 0x4000) {
					if (pSave_info->Pl_id == 0) {
						Memcpy(Mess_work, MESS_STR(37), 14);
					} else {
						Memcpy(Mess_work, MESS_STR(38), 14);
					}
					if (pSave_info->Pl_id == 11) {
						Memcpy(Mess_work, MESS_STR(40), 14);
					}
					if (pSave_info->Pl_id == 14) {
						Memcpy(Mess_work, MESS_STR(39), 14);
					}
					if (pSave_info->Pl_id == 0x10) {
						do {
							Memcpy(Mess_work, MESS_STR(41), 14);
						} while (0);
						Col = 1;
					} else {
						do {
							Mess_work[Mc_slot_ofs[pSave_info->Pl_id]] += pSave_info->Dummy16_lo;
						} while (0);
						Col = 1;
					}
				}
				if (pSave_info->Pl_id == 12) {
					Col = 3;
					Memcpy(Mess_work, MESS_STR(35), 14);
				}
				if (pSave_info->Pl_id == 13) {
					Col = 0;
					Memcpy(Mess_work, MESS_STR(36), 14);
				}
				pMes = Mess_work;
				Disp_ofs = 0;
				while (*pMes != 0xfe) {
					pMes++;
					Disp_ofs++;
				}
				Memcpy(&Mess_work[Disp_ofs], MESS_STR(42), 4);
				Mess_work[Disp_ofs + 1] += pSave_info->Save_cnt / 10;
				Mess_work[Disp_ofs + 2] += pSave_info->Save_cnt % 10;
				Memcpy(&Mess_work[Disp_ofs + 4], MESS_STR(43 + pSave_info->Save_area), 0x18);
				if ((Rno == 0xc) && (i == Cursor)) {
					End_flg = 0;
					if (p->Anim_wait == 1) {
						End_flg = (Mess_work[(signed char)p->Msg_idx + 1] == 0xfe);
					}
					if ((signed char)p->Msg_idx >= 0) {
						if (((UCHAR)(Mess_work[(signed char)p->Msg_idx] + 0x12) < 2) || (Mess_work[(signed char)p->Msg_idx] == 0xf0)) {
							p->Msg_idx = (signed char)p->Msg_idx + 1;
						}
						if (Mc_prev_slot != (signed char)p->Msg_idx) {
							if (Mess_work[(signed char)p->Msg_idx] != 0) {
								Snd_se_stad(0x2220000, (VECTOR *)0);
							} else {
								Snd_se_stad(0x2240000, (VECTOR *)0);
								p->Anim_wait = 10;
							}
						}
						Mess_work[(signed char)p->Msg_idx + 1] = 0xfe;
					} else {
						Mess_work[0] = 0xfe;
					}
					if (Disp_ofs <= (signed char)p->Msg_idx) {
						Mess_print((0x68 - (short)Mess_width(0x22)) / 2 + (short)Mess_width(0x22) + 0x25, p->Scrl_slide_y + (i * 0x14 + 0x38), &Mess_work[Disp_ofs], 0x4002);
					}
					if (End_flg) {
						p->Msg_idx = 0xfe;
					}
				} else {
					Mess_print((0x68 - (short)Mess_width(0x22)) / 2 + (short)Mess_width(0x22) + 0x25, p->Scrl_slide_y + (i * 0x14 + 0x38), &Mess_work[Disp_ofs], 0x4002);
				}
				Mess_work[Disp_ofs] = 0xfe;
				Mess_work[Disp_ofs + 1] = 0;
			} else {
				if (p->Card_total_size == 0x1e000) {
					Col = 3;
				}
				Memcpy(Mess_work, MESS_STR(17), 0xf);
			}
			Mess_print((0x68 - (short)Mess_width(0x22)) / 2 + 0x25, p->Scrl_slide_y + (i * 0x14 + 0x38), Mess_work, Col << 4 | 0x4002);
		}
		if (p->Port == 0) {
			Mess_print((short)Mess_center_x(2, 1), 0x14, MESS_STR(2), 0x4002);
		} else {
			Mess_print((short)Mess_center_x(3, 1), 0x14, MESS_STR(3), 0x4002);
		}
		if ((Rno != 0x11) && (Rno != 0x12) && (Rno != 0xc)) {
			Cursor_disp((0x68 - (short)Mess_width(0x22)) / 2 - 7, Cursor * 0x14 + 0x38);
		}
		if ((Rno == 0x11) && ((Err_code == 2) || (Err_code == 3) || (Err_code == 7) || (Err_code == 8))) {
			((PRINT14_VA)Print14)((0x68 - (short)Mess_width(0x22)) / 2 - 7, p->Sel_row_bk * 0x14 + 0x38, 3, 0, (UCHAR *)"&", 0);
		}
		Kido_flg = 1;
		if (Rno != 0xc) {
			if (p->Scrl_slide_y != 0) {
				if (Main.pDb->Draw.ofs[1] == 0xf0) {
					AddPrim(G.pOt0 + 1, &p->Scrl_mask[0][1]);
					AddPrim(G.pOt0 + 1, &p->Scrl_mask[1][1]);
				} else {
					AddPrim(G.pOt0 + 1, &p->Scrl_mask[0][0]);
					AddPrim(G.pOt0 + 1, &p->Scrl_mask[1][0]);
				}
			}
			Mess_work[0] = 0xfe;
			Mess_work[1] = 0xfe;
			p->Arrow_tmr++;
			if (p->Arrow_tmr > 0x1f) {
				p->Arrow_tmr = 0;
			}
			if ((p->Arrow_tmr < 0x10) || (p->Scrl_slide_y != 0)) {
				if (p->Scrl_ofs != 0) {
					Mess_work[0] = 0x9c;
					Mess_print(0x99, 0x24, Mess_work, 2);
				}
				if (p->Scrl_ofs < 10) {
					Mess_work[0] = 11;
					Mess_print(0x99, 0x9c, Mess_work, 2);
				}
			}
		}
		break;
	case 0xf:
		if (p->Port == 0) {
			Mess_print((short)Mess_center_x(2, 1), 0x14, MESS_STR(2), 0x4002);
		} else {
			Mess_print((short)Mess_center_x(3, 1), 0x14, MESS_STR(3), 0x4002);
		}
		Mess_print((short)Mess_center_x(0xb, 1), 0x40, MESS_STR(11), 0x4012);
		Mess_print((short)Mess_center_x(0xd, 1), 0x60, MESS_STR(12), 0x4002);
		Mess_print((short)Mess_center_x(0xd, 1), 0x78, MESS_STR(13), 0x4002);
		Cursor_disp((short)Mess_center_x(0xd, 1) - 0x10, Cursor * 0x18 + 0x60);
		Card_blink_head(Mode);
		break;
	case 1:
		Mess_print((short)Mess_center_x(0xf, 1), 0x60, MESS_STR(14), 0x4002);
		Mess_print((short)Mess_center_x(0xf, 1), 0x78, MESS_STR(15), 0x4002);
		Cursor_disp((short)Mess_center_x(0xf, 1) - 0x10, Cursor * 0x18 + 0x60);
		break;
	case ERR_MESS:
		if (Err_code != 4) {
			if (pMwork->Port == 0) {
				Mess_print((short)Mess_center_x(2, 1), 0x14, MESS_STR(2), 0x4002);
			} else {
				Mess_print((short)Mess_center_x(3, 1), 0x14, MESS_STR(3), 0x4002);
			}
		}
		Card_blink_head(Mode);
		Mess_print((short)Mess_center_x(Err_code + 0x14, 1), 0x60, MESS_STR(Err_code + 20), 0x4012);
		break;
	case 0x17:
		Mess_print((short)Mess_center_x(0x12, 1), 0x40, MESS_STR(18), 0x4012);
		Mess_print((short)Mess_center_x(0x12, 1), 0x54, MESS_STR(19), 0x4012);
		Mess_print((short)Mess_center_x(10, 1), 0x74, MESS_STR(9), 0x4002);
		Mess_print((short)Mess_center_x(10, 1), 0x8c, MESS_STR(10), 0x4002);
		Cursor_disp((short)Mess_center_x(10, 1) - 0x10, Cursor * 0x18 + 0x74);
		break;
	}
	if (Kido_flg) {
		p->Bg_kido += 3;
		if (p->Bg_kido > 0x1e) {
			p->Bg_kido = 0x1e;
		}
	} else {
		p->Bg_kido = 0;
	}
	if (Win_flg == 0) {
		p->Win_kido = 0;
	} else {
		p->Win_kido += 3;
		if (p->Win_kido > 0x1e) {
			p->Win_kido = 0x1e;
		}
	}
	Mc_prev_slot = p->Msg_idx;
	Fade_adjust(1, p->Win_kido << 7, 0, &p->Win_rect[0]);
	Fade_adjust(2, p->Win_kido << 7, 0, &p->Win_rect[1]);
	Fade_adjust(3, p->Bg_kido << 7, 0, &p->Bg_rect);
}

/* ------------------------------------------------------------------ */
/* Cursor_disp — print the cursor glyph at (X, Y) when the card screen  */
/* is in its non-busy display state (Ghidra MEMCARD::801c2ac4)      */
/* ------------------------------------------------------------------ */
/* DS 0x801c2ac4 (Cursor_disp) */
/* STRICT */
void Cursor_disp(ULONG X, ULONG Y)
{
	if (pMwork->Blink_phase == 0) {
		((PRINT14_VA)Print14)(X, Y, 0, 0, (UCHAR *)"&", 0);
	}
}

/* ------------------------------------------------------------------ */
/* Search_f_num — fill F_num[0..14] with the slot index of each save    */
/* file, indexed by its two-digit number in the file title (0xF = none) */
/* (Ghidra MEMCARD::801c2b0c)                                       */
/* ------------------------------------------------------------------ */
/* DS 0x801c2b0c (Search_f_num) */
/* STRICT */
void Search_f_num(UCHAR *F_num)
{
	UINT i;
	UINT Slot;

	for (i = 0; i < 15; i++) {
		F_num[i] = 0xF;
	}
	for (i = 0; i < 15; i++) {
		if (pMwork->File_info.num <= i) {
			return;
		}
		Slot = (pMwork->File_info.title[i][12] - 48) * 10 + pMwork->File_info.title[i][13] - 48;
		F_num[Slot] = (UCHAR)i;
	}
}

/* ------------------------------------------------------------------ */
/* Check_card — enumerate this game's save files on the card in the     */
/* current port and load each one's 128-byte save block into Save_info  */
/* (Ghidra MEMCARD::801c2b98)                                       */
/* ------------------------------------------------------------------ */
/* DS 0x801c2b98 (Check_card) */
/* STRICT */
int Check_card(UCHAR *F_num)
{
	UINT i;
	UINT Status;
	MWORK *p;

	p = pMwork;
	if (p->Ident_sel != 0) {
		Card_search(p->Port, &p->File_info, "BASLUS-00748*");
	} else {
		Card_search(p->Port, &p->File_info, "BASLUS-00421*");
	}
	Search_f_num(F_num);

	if (p->File_info.num != 0) {
		for (i = 0; i < 15; i++) {
			if (F_num[i] != 0xF) {
				if (Card_read(&p->Card_save.Game_play_time, p->File_info.title[F_num[i]], 0x80, 0x200) != 0) {
					goto Failed;
				}
				Memcpy(&p->Save_info[i], &p->Card_save.Game_play_time, 0x80);
			}
		}
		return 0;
	}

Failed:
	Status = Card_check(p->Port);
	if (Status != 0) {
		if (Status == 3) {
			return 3;
		}
		return Card_format_check(p->Port);
	}
	return 0;
}

/* ------------------------------------------------------------------ */
/* Card_blink_head — advance the blink phase of the slot-select marker  */
/* and redraw it (Ghidra MEMCARD::801c2cdc)                         */
/* ------------------------------------------------------------------ */
/* DS 0x801c2cdc (Card_blink_head) */
/* STRICT */
void Card_blink_head(void)
{
	MWORK *pMw;
	signed char Phase;

	pMw = pMwork;
	Phase = pMw->Mark_pulse + pMw->Mark_step;
	pMw->Mark_pulse = Phase;
	if (Phase == 0x0F || Phase == 0) {
		pMw->Mark_step *= -1;
	}
	if (pMw->Ident_sel != 0) {
		Mess_print(0x16, ((int)((UINT)pMw->Mark_pulse << 24) >> 27) + 0x24, &Mess_text[Mess_offs[67]], 0x44002);
	} else {
		Mess_print(0x16, ((int)((UINT)pMw->Mark_pulse << 24) >> 27) + 0x24, &Mess_text[Mess_offs[66]], 0x44002);
	}
}

/* ------------------------------------------------------------------ */
/* Card_poll — return nonzero when the card on Port has an event ready  */
/* (Ghidra MEMCARD::801c2d9c)                                       */
/* ------------------------------------------------------------------ */
/* DS 0x801c2d9c (Card_poll) */
/* STRICT */
BOOL Card_poll(int Port)
{
	MWORK *pMw;

	pMw = pMwork;
	if (_card_info(Port << 4) != 0) {
		pMw->Card_poll_req = 1;
		return pMw->Card_ready != 0;
	}
	return 0;
}

/* ------------------------------------------------------------------ */
/* Wslot_check — show the slot prompt and test both card slots; bit 0   */
/* of the result is slot 1 present, bit 1 is slot 2 present             */
/* (Ghidra MEMCARD::801c2de8)                                       */
/* ------------------------------------------------------------------ */
/* DS 0x801c2de8 (Wslot_check) */
/* STRICT */
UINT Wslot_check(void)
{
	UCHAR Slot0;
	UINT Slot1;

	Mess_print((short)Mess_center_x(0x4B, 1), 0xB2, MESS_STR(7), 0x4002);
	Mess_print((short)Mess_center_x(0x4B, 1), 0xC0, MESS_STR(75), 0x4002);
	Task_sleep(2);
	Slot0 = Card_check(0) & 1;
	Slot1 = Card_check(1);
	return Slot0 | ((Slot1 & 1) << 1);
}

/* ------------------------------------------------------------------ */
/* Card_mess_make — fill the 38-byte card-file icon header Mess for the */
/* slot with cursor index Cursor: icon by character and status, the    */
/* save count, the save area name and the play-time marks. Save_data   */
/* is not read by the retail code.                                      */
/* (Ghidra MEMCARD::801c2e90)                                       */
/* ------------------------------------------------------------------ */
/* Memory card save header: 0x26 bytes of icon/status, then the 0x1B-byte save area name */
#define MC_HDR_NAME_OFS		0x26

/* DS 0x801c2e90 (Card_mess_make) */
void Card_mess_make(void *Mess, ULONG Save_data, char Cursor)
{
	UCHAR *Hdr;
	UCHAR Num;
	tagGLOBAL *pG;

	(void)Save_data;
	Hdr = (UCHAR *)Mess;
	Num = (UCHAR)(Cursor + 1);
	pG = &G;

	if ((G.System_flg & SYS_EX_BATTLE) != 0) {
		if ((pG->SaveData.Pl_id & 1) != 0) {
			Memcpy(Hdr, "\x82\x71\x82\x64\x82\x51\x81\x40\x81\x40\x82\x4f\x82\x4f\x81\x44\x82\x62\x82\x8c\x82\x81\x82\x89\x82\x92\x82\x85\x82\x4f\x81\x5e\x82\x4f\x82\x4f\x81\x5e", 0x26);
		} else {
			Memcpy(Hdr, "\x82\x71\x82\x64\x82\x51\x81\x40\x81\x40\x82\x4f\x82\x4f\x81\x44\x82\x6b\x82\x85\x82\x8f\x82\x8e\x81\x40\x81\x40\x82\x4f\x81\x5e\x82\x4f\x82\x4f\x81\x5e", 0x26);
		}
		if (pG->SaveData.Pl_id == 0x0B) {
			Memcpy(Hdr, "\x82\x71\x82\x64\x82\x51\x81\x40\x81\x40\x82\x4f\x82\x4f\x81\x44\x82\x62\x82\x88\x82\x92\x82\x89\x82\x93\x81\x40\x82\x4f\x81\x5e\x82\x4f\x82\x4f\x81\x5e", 0x26);
		}
		if (pG->SaveData.Pl_id == 0x0E) {
			Memcpy(Hdr, "\x82\x71\x82\x64\x82\x51\x81\x40\x81\x40\x82\x4f\x82\x4f\x81\x44\x82\x60\x82\x84\x82\x81\x81\x40\x81\x40\x81\x40\x82\x4f\x81\x5e\x82\x4f\x82\x4f\x81\x5e", 0x26);
		}
		if (pG->SaveData.Pl_id == 0x10) {
			Memcpy(Hdr, "\x82\x71\x82\x64\x82\x51\x81\x40\x81\x40\x82\x4f\x82\x4f\x81\x44\x81\x48\x81\x48\x81\x48\x81\x48\x81\x48\x81\x48\x81\x48\x81\x5e\x82\x4f\x82\x4f\x81\x5e", 0x26);
		} else {
			Hdr[0x1D] = Hdr[0x1D] + (char)pG->SaveData.Sce_timer;
		}
	} else {
		if (G.SaveData.Pl_id != 0xC && G.SaveData.Pl_id != 0xD) {
			if ((G.SaveData.Status_bak & 0x40000000) != 0) {
				if ((G.SaveData.Pl_id & 1) != 0) {
					Memcpy(Hdr, "\x82\x71\x82\x64\x82\x51\x81\x40\x81\x40\x82\x4f\x82\x4f\x81\x44\x82\x62\x82\x8c\x82\x81\x82\x89\x82\x92\x82\x85\x82\x61\x81\x5e\x82\x4f\x82\x4f\x81\x5e", 0x26);
				} else {
					Memcpy(Hdr, "\x82\x71\x82\x64\x82\x51\x81\x40\x81\x40\x82\x4f\x82\x4f\x81\x44\x82\x6b\x82\x85\x82\x8f\x82\x8e\x82\x61\x81\x40\x81\x40\x81\x5e\x82\x4f\x82\x4f\x81\x5e", 0x26);
				}
			} else if ((G.SaveData.Pl_id & 1) != 0) {
				Memcpy(Hdr, "\x82\x71\x82\x64\x82\x51\x81\x40\x81\x40\x82\x4f\x82\x4f\x81\x44\x82\x62\x82\x8c\x82\x81\x82\x89\x82\x92\x82\x85\x82\x60\x81\x5e\x82\x4f\x82\x4f\x81\x5e", 0x26);
			} else {
				Memcpy(Hdr, "\x82\x71\x82\x64\x82\x51\x81\x40\x81\x40\x82\x4f\x82\x4f\x81\x44\x82\x6b\x82\x85\x82\x8f\x82\x8e\x82\x60\x81\x40\x81\x40\x81\x5e\x82\x4f\x82\x4f\x81\x5e", 0x26);
			}
		} else if (G.SaveData.Pl_id == 0xC) {
			Memcpy(Hdr, "\x82\x71\x82\x64\x82\x51\x81\x40\x81\x40\x82\x4f\x82\x4f\x81\x44\x82\x67\x82\x95\x82\x8e\x82\x8b\x81\x40\x81\x40\x81\x40\x81\x5e\x82\x4f\x82\x4f\x81\x5e", 0x26);
		} else {
			Memcpy(Hdr, "\x82\x71\x82\x64\x82\x51\x81\x40\x81\x40\x82\x4f\x82\x4f\x81\x44\x82\x73\x82\x8f\x82\x86\x82\x95\x81\x40\x81\x40\x81\x40\x81\x5e\x82\x4f\x82\x4f\x81\x5e", 0x26);
		}
	}
	if (Num >= 10) {
		Hdr[0x0B] = Hdr[0x0B] + Num / 10;
	} else {
		Memcpy(Hdr + 10, "\x81\x40", 2);
	}
	if ((pG->SaveData.Status_bak & 0x4000000) != 0) {
		Memcpy(Hdr + 8, "\x82\x64", 2);
	}
	if ((pG->SaveData.Status_bak & 0x20000000) != 0) {
		Memcpy(Hdr + 8, "\x82\x71", 2);
	}
	if ((pG->SaveData.Status_bak & 2) != 0) {
		Memcpy(Hdr + 8, "\x82\x74", 2);
	}
	if ((pG->SaveData.Status_bak & 0x4000) != 0) {
		Memcpy(Hdr + 8, "\x82\x61", 2);
	}
	Hdr[0x0D] = Hdr[0x0D] + Num % 10;
	Hdr[0x21] = Hdr[0x21] + (char)(pG->SaveData.Save_cnt / 10);
	Hdr[0x23] = Hdr[0x23] + (char)(pG->SaveData.Save_cnt % 10);
	Memcpy(Hdr + MC_HDR_NAME_OFS, Mc_area_name[pG->SaveData.Save_area], 0x1B);
}

/* ------------------------------------------------------------------ */
/* Save_push — copy the current game state into G.SaveData before a     */
/* save. Accumulates play time, sets status bits and copies player,     */
/* equipment, volume and key settings. (Ghidra MEMCARD::801c3228)   */
/* ------------------------------------------------------------------ */
/* DS 0x801c3228 (Save_push) */
void Save_push(void)
{
	int Now;
	ULONG *pSys_flg;
	tagGLOBAL *pG;

	/* DS keeps the address of G in a register for the SaveData stores below. */
	pG = &G;
	G.SaveData.Pl_id = G.Player.Id;
	G.SaveData.Pl_pos_x = (short)G.Player.Pos_x;
	G.SaveData.Pl_pos_y = (short)G.Player.Pos_y;
	G.SaveData.Pl_pos_z = (short)G.Player.Pos_z;
	G.SaveData.Dummy0 = G.Player.Cdir_y;

	if ((G.System_flg & SYS_ENDING) != 0) {
		G.SaveData.Game_play_time = 0;
	} else {
		Now = VSync(-1);
		G.SaveData.Game_play_time = (Now - G.Game_time_offset) + G.SaveData.Game_play_time;
		do {
			G.Game_time_offset = VSync(-1);
		} while (0);
	}

	pSys_flg = &G.System_flg;
	pG->SaveData.Equip_id = St.Equip_item_id;
	pG->SaveData.Equip_no = St.Equip_item_no;

	if ((*pSys_flg & SYS_EX_BATTLE) != 0) {
		G.Status_flg |= STAT_EX_SAVE;
		pG->SaveData.Dummy16 = pG->SaveData.Sce_timer;
		Memcpy(pG->SaveData.ExData3 + 8, pG->ExData + 4, 0x3C);
	}
	if ((*pSys_flg & SYS_EASY_MODE) != 0) {
		G.Status_flg |= STAT_EASY_MODE;
	}
	if ((*pSys_flg & SYS_ARRANGE) != 0) {
		G.Status_flg |= STAT_ARRANGE_SAVED;
	}
	if ((*pSys_flg & 0x40) != 0) {
		G.Status_flg |= STAT_QUAKE_RASTA;
	}

	pG->SaveData.Status_bak = pG->Status_flg;
	pG->SaveData.Pl_life = pG->Player.Life;
	pG->SaveData.Pl_poison_down = pG->Player.Poison_down;
	pG->SaveData.Pl_poison_timer = pG->Player.Poison_timer;
	pG->SaveData.Vol_Se = Volume_Se;
	pG->SaveData.Vol_Bgm = Volume_Bgm;
	pG->SaveData.Stereo = pG->Sound_mode;
	pG->SaveData.Key_idx = Main.Key_idx;
}

/* ------------------------------------------------------------------ */
/* Load_pop — restore game state from G.SaveData after a load. Inverse  */
/* of Save_push. (Ghidra MEMCARD::801c348c)                         */
/* ------------------------------------------------------------------ */
/* DS 0x801c348c (Load_pop) */
/* STRICT */
void Load_pop(void)
{
	G.Status_flg = G.SaveData.Status_bak;
	if ((G.SaveData.Status_bak & 0x4000000) != 0) {
		G.System_flg |= SYS_EASY_MODE;
	}
	if ((G.SaveData.Status_bak & 0x20000000) != 0) {
		G.System_flg |= SYS_ARRANGE;
	}
	if ((G.SaveData.Status_bak & 2) != 0) {
		G.System_flg |= 0x40;
	}

	G.Next_cut_no = (UCHAR)G.SaveData.Cut_no;
	Snd_sys_stereo(G.SaveData.Stereo);
	St.Equip_item_id = G.SaveData.Equip_id;
	St.Equip_item_no = G.SaveData.Equip_no;
	G.Player.Life = G.SaveData.Pl_life;
	G.Player.Poison_down = G.SaveData.Pl_poison_down;
	G.Player.Poison_timer = G.SaveData.Pl_poison_timer;
	Volume_Se = G.SaveData.Vol_Se;
	Volume_Bgm = G.SaveData.Vol_Bgm;
	G.Sound_mode = G.SaveData.Stereo;
	Main.Key_idx = G.SaveData.Key_idx;
}

/* ------------------------------------------------------------------ */
/* Clear_event_wait — discard four pending card events                  */
/* (Ghidra MEMCARD::801c35d8)                                       */
/* ------------------------------------------------------------------ */
/* DS 0x801c35d8 (Clear_event_wait) */
/* STRICT */
void Clear_event_wait(void)
{
	TestEvent(Ev0);
	TestEvent(Ev1);
	TestEvent(Ev2);
	TestEvent(Ev3);
}

/* ------------------------------------------------------------------ */
/* Clear_event_wait2 — discard three pending card events                */
/* (Ghidra MEMCARD::801c3630)                                       */
/* ------------------------------------------------------------------ */
/* DS 0x801c3630 (Clear_event_wait2) */
/* STRICT */
void Clear_event_wait2(void)
{
	TestEvent(Ev10);
	TestEvent(Ev11);
	TestEvent(Ev13);
}

/* ------------------------------------------------------------------ */
/* Card_write — write a save header and body to the card file in slot   */
/* Port, then read the first 512 bytes back to verify it.               */
/* Head is a _CARD header; Cap is the body size in bytes (8 KB blocks   */
/* are derived from it). Retries three times; returns 0 on success,     */
/* 1 if the file cannot be opened, 2 on write or verify failure.        */
/* (Ghidra MEMCARD::801c3678)                                       */
/* ------------------------------------------------------------------ */
/* DS 0x801c3678 (Card_write) */
ULONG Card_write(void *Head, char Port, char *Name, char *Title, UINT Cap)
{
	UCHAR Verify[512];
	char Fname[32];
	int Fd;
	int Try;
	UINT Wrote;
	UINT Attempt;
	long Got;
	UINT Blocks;

	memcpy(Fname, Mc_fname_tmpl, 6);
	memset(Fname + 6, 0, 26);

	Blocks = Cap >> 13;
	if ((Cap & 0x1FFF) != 0) {
		((_CARD *)Head)->blockEntry = Blocks + 1;
	} else {
		((_CARD *)Head)->blockEntry = Blocks;
	}
	Fname[2] += Port;
	strcpy(Fname + 5, Name);
	strcpy(((_CARD *)Head)->title, Title);

	Fd = open(Fname, ((UINT)((_CARD *)Head)->blockEntry << 16) | 0x200);
	close(Fd);

	for (Attempt = 0; Attempt < 3; Attempt++) {
		for (Try = 3; (Fd = open(Fname, 2)) == -1; ) {
			if (--Try == 0) {
				return 1;
			}
		}
		for (Try = 3; (Wrote = write(Fd, Head, Cap)) != Cap; ) {
			if (--Try == 0) {
				return 2;
			}
		}
		close(Fd);

		Fd = open(Fname, 1);
		if (Fd == -1) {
			return 2;
		}
		Got = read(Fd, Verify, 0x200);
		close(Fd);

		if (Got == 0x200) {
			return 0;
		}
	}
	return 2;
}

/* ------------------------------------------------------------------ */
/* Card_read — read Cap bytes at Offset from the card file named Name   */
/* in the current port. Up to three attempts; returns 0 on success,     */
/* 2 on failure. (Ghidra MEMCARD::801c382c)                         */
/* ------------------------------------------------------------------ */
/* DS 0x801c382c (Card_read) */
ULONG Card_read(void *Head, char *Name, size_t Cap, off_t Offset)
{
	char Fname[32];
	int Fd;
	UINT Attempt;

	memcpy(Fname, Mc_fname_tmpl, 6);
	memset(Fname + 6, 0, 26);
	Fname[2] += pMwork->Port;
	strcpy(Fname + 5, Name);

	for (Attempt = 0; Attempt < 3; Attempt++) {
		Fd = open(Fname, 1);
		if (Fd != -1 && lseek(Fd, Offset, 0) != -1 && read(Fd, Head, Cap) == Cap) {
			close(Fd);
			return 0;
		}
	}
	return 2;
}

/* ------------------------------------------------------------------ */
/* Card_search — list the save files on card Port whose names match     */
/* Pattern into Buff (title, size, count, total size).                  */
/* (Ghidra MEMCARD::801c394c)                                       */
/* ------------------------------------------------------------------ */
/* DS 0x801c394c (Card_search) */
void Card_search(char Port, CFILE_INFO *Buff, char *Pattern)
{
	struct DIRENTRY Dir;
	char Fname[32];
	UINT i;

	memcpy(Fname, Mc_fname_tmpl, 6);
	memset(Fname + 6, 0, 26);
	strcpy(Fname + 5, Pattern);
	Fname[2] += Port;

	Buff->num = 0;
	Buff->total_size = 0;
	if (firstfile(Fname, &Dir) == &Dir) {
		do {
			strcpy((char *)Buff->title[Buff->num], (char *)Dir.name);
			Buff->size[Buff->num] = Dir.size;
			Buff->total_size += Dir.size;
			Buff->num++;
		} while (nextfile(&Dir) == &Dir);
	}

	for (i = 0; i < 15; i++) {
		if (i < Buff->num) {
			Buff->title[i][20] = 0;
		} else {
			Buff->title[i][0] = 0;
		}
	}
}

/* ------------------------------------------------------------------ */
/* Card_check — poll card status on Port until it settles. Returns 3 if */
/* an event reports a bad card. A settled status of 2 runs Card_clear   */
/* and reports 0; any other settled status is returned as is.           */
/* (Ghidra MEMCARD::801c3a98)                                       */
/* ------------------------------------------------------------------ */
/* DS 0x801c3a98 (Card_check) */
/* STRICT */
UINT Card_check(int Port)
{
	int Tries;
	UINT Status;
	UINT Last;

	Tries = 8;
	Last = 0xFF;
	Clear_event_wait();
	do {
		if (_card_info(Port << 4) != 0) {
			Status = Get_card_event();
			if (Status == 3) {
				return 3;
			}
			if ((Status & 1) == 0 && Status == Last) {
				break;
			}
			Last = Status;
		}
	} while (--Tries != 0);

	if (Status == 2) {
		Card_clear(Port);
		Status = 0;
	}
	return Status;
}

/* ------------------------------------------------------------------ */
/* Card_format_check — returns 0 when the card on Port loads cleanly,   */
/* otherwise the last event code after three tries.                     */
/* (Ghidra MEMCARD::801c3b50)                                       */
/* ------------------------------------------------------------------ */
/* DS 0x801c3b50 (Card_format_check) */
/* STRICT */
int Card_format_check(int Port)
{
	int Tries;
	int Event;

	/* DS leaves Event unassigned until the first card event (s1 is not set before the loop). */
	Tries = 3;
	Clear_event_wait();
	do {
		if (_card_load(Port << 4) != 0) {
			Event = Get_card_event();
			if (Event == 0) {
				return 0;
			}
		}
	} while (--Tries != 0);
	return Event;
}

/* ------------------------------------------------------------------ */
/* Card_format — format the card on Port. Returns 1 on success, 0 on    */
/* failure (the libcard format result is inverted). The 6-byte key is   */
/* the card name head with the port number added to byte 2.            */
/* (Ghidra MEMCARD::801c3bc4)                                       */
/* ------------------------------------------------------------------ */
/* DS 0x801c3bc4 (Card_format) */
/* STRICT */
UINT Card_format(int Port)
{
	UCHAR Key[6];

	memcpy(Key, Mc_fname_tmpl, 6);
	Key[2] += Port;
	return format((char *)Key) ^ 1;
}

/* ------------------------------------------------------------------ */
/* Get_card_event — wait for one of four card events. Returns the index */
/* of the event that fired; 3 on timeout (about 250000 polls).          */
/* (Ghidra MEMCARD::801c3c1c)                                       */
/* ------------------------------------------------------------------ */
/* DS 0x801c3c1c (Get_card_event) */
/* STRICT */
ULONG Get_card_event(void)
{
	int Tries;

	Tries = 249999;
	do {
		if (TestEvent(Ev0) != 0) {
			return 0;
		}
		if (TestEvent(Ev1) != 0) {
			return 1;
		}
		if (TestEvent(Ev2) != 0) {
			return 2;
		}
	} while (TestEvent(Ev3) == 0 && --Tries != 0);
	return 3;
}

/* ------------------------------------------------------------------ */
/* Get_card_event2 — wait for one of three card events. Returns the     */
/* index of the event that fired; 3 on timeout (about 250000 polls).    */
/* (Ghidra MEMCARD::801c3cb4)                                       */
/* ------------------------------------------------------------------ */
/* DS 0x801c3cb4 (Get_card_event2) */
/* STRICT */
ULONG Get_card_event2(void)
{
	int Tries;

	for (Tries = 249999; Tries != 0; Tries--) {
		if (TestEvent(Ev10) != 0) {
			return 0;
		}
		if (TestEvent(Ev11) != 0) {
			return 1;
		}
		if (TestEvent(Ev13) != 0) {
			return 2;
		}
	}
	return 3;
}

/* ------------------------------------------------------------------ */
/* Card_clear — erase the card on Port, retrying up to ten times. Returns */
/* 0 on success, otherwise the last event code.                         */
/* (Ghidra MEMCARD::801c3d34)                                       */
/* ------------------------------------------------------------------ */
/* DS 0x801c3d34 (Card_clear) */
/* STRICT */
int Card_clear(int Port)
{
	int Tries;
	int Event;

	Tries = 10;
	Event = 2;
	Clear_event_wait2();
	do {
		if (_card_clear(Port << 4) != 0) {
			Event = Get_card_event2();
			if (Event == 0) {
				break;
			}
		}
	} while (--Tries != 0);
	return Event;
}

/* DS 0x801bfd0c (Mc_fname_tmpl) */
const UCHAR Mc_fname_tmpl[6] = {
	0x62, 0x75, 0x30, 0x30, 0x3a, 0x00
};
