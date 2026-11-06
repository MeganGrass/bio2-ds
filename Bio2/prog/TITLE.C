/*
 * TITLE.C - Title screen, menus and Ex sub-routines
 * Resident Evil 2 (SLUS-00748) decompilation
 * Source: D:\Bio2\prog\TITLE.C
 */
#include "TYPES.H"
#include "GAME.H"
#include "MAIN.H"
#include "CONFIG.H"
#include "SLD.H"
#include <LIBETC.H>
#include <LIBGPU.H>
#include <LIBGTE.H>
#include "TITLE.h"
#include "CD.H"
#include "EM_SET.H"
#include "EM_SUB.H"
#include "ESP.H"
#include "ESP_R.H"
#include "GAME.H"
#include "MAIN.H"
#include "MOJIDISP.H"
#include "MONITOR.H"
#include "MOVIE.H"
#include "PAD.H"
#include "PLAYER.H"
#include "ROOM.H"
#include "SCE0.H"
#include "SND.H"
#include "SPL.H"
#include "STATUS.H"
#include "SUB.H"
#include "DOOR.H"
#include "PL_WEP.H"
#include "SCE2.H"
#include "FILECODE.H"
#include "flag.h"
#include "SPL_TBL.H"

/* DS 0x80196594 (Card_head): memory card file header template ("SC", 3 icon frames, Shift-JIS title, CLUT, 3 icon bitmaps); no code of this overlay reads it. */
ULONG Card_head[128] = {
	0x01134353, 0x43836f83, 0x51824983, 0x58836583,
	0x66836783, 0x5e835b81, 0x00000000, 0x00000000,
	0x00000000, 0x00000000, 0x00000000, 0x00000000,
	0x00000000, 0x00000000, 0x00000000, 0x00000000,
	0x00000000, 0x00000000, 0x00000000, 0x00000000,
	0x00000000, 0x00000000, 0x00000000, 0x00000000,
	0x4b5f0000, 0x267736fc, 0x012d0171, 0x7de07000,
	0x58000000, 0x03c07800, 0x001e7bc0, 0x03de781e,
	0x05500000, 0x00000550, 0x55550000, 0x00005555,
	0x55450000, 0x00055445, 0x53355000, 0x00554334,
	0x54135000, 0x00544114, 0x41113000, 0x05341111,
	0x11411031, 0x05211141, 0x24111253, 0x55551114,
	0x11255555, 0x02215521, 0x22311200, 0x55551132,
	0x41111555, 0x03214311, 0x11112400, 0x04213422,
	0x11124000, 0x00321122, 0x12232300, 0x03432211,
	0x33422230, 0x32224333, 0x00044330, 0x32334000,
	0x05500000, 0x00000550, 0x55550000, 0x00005555,
	0x55450000, 0x00055445, 0x53355000, 0x00554334,
	0x54135000, 0x00544114, 0x41113000, 0x05341111,
	0x11411300, 0x05211141, 0x24111321, 0x55551114,
	0x11255555, 0x02215521, 0x22311200, 0x55551132,
	0x41111555, 0x03214311, 0x11112400, 0x04213422,
	0x11124000, 0x00321122, 0x12232300, 0x03432211,
	0x33422230, 0x32224333, 0x00044330, 0x32334000,
	0x05500000, 0x00000550, 0x55550000, 0x00005555,
	0x55450000, 0x00055445, 0x53355000, 0x00554334,
	0x54135000, 0x00544114, 0x41113000, 0x05341111,
	0x11411300, 0x05211141, 0x24111300, 0x55551114,
	0x11255555, 0x02215521, 0x22311231, 0x55551132,
	0x41111555, 0x03214311, 0x11112400, 0x04213422,
	0x11124000, 0x00321122, 0x12232300, 0x03432211,
	0x33422230, 0x32224333, 0x00044330, 0x32334000
};

/* TITLE overlay data (declared extern in TITLE.H). ROM items carry the TITLE.BIN bytes at their DS address; RAM items are zero-initialised. */


/* DS 0x80196794 (Open_msg_00) */
UCHAR Open_msg_00[] = {
	0xfa, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x30, 0x44, 0x41, 0x55, 0x00, 0x53, 0x41,
	0x4e, 0x41, 0x00, 0x4c, 0x3d, 0x4e, 0x50, 0x41, 0x40, 0x00, 0x3e, 0x55, 0xfc, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x3d, 0x4a, 0x00, 0x51, 0x4a, 0x41, 0x4f, 0x3f, 0x3d, 0x4c, 0x3d, 0x3e,
	0x48, 0x41, 0x00, 0x40, 0x41, 0x4f, 0x50, 0x45, 0x4a, 0x55, 0x01, 0xfa, 0x01, 0xfd, 0x73, 0xfa,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x30, 0x44, 0x45, 0x4f, 0x00, 0x45, 0x4f, 0x00, 0x46,
	0x51, 0x4f, 0x50, 0x00, 0x50, 0x44, 0x41, 0x00, 0x3e, 0x41, 0x43, 0x45, 0x4a, 0x4a, 0x45, 0x4a,
	0x43, 0xfc, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x4b, 0x42, 0x00, 0x50, 0x44, 0x41, 0x45, 0x4e,
	0x00, 0x53, 0x4b, 0x4e, 0x4f, 0x50, 0x00, 0x4a, 0x45, 0x43, 0x44, 0x50, 0x49, 0x3d, 0x4e, 0x41,
	0x01, 0xfa, 0x01, 0xfe, 0x73, 0xfa, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x1d, 0x50, 0x00, 0x50, 0x44, 0x41, 0x00, 0x4f, 0x3d, 0x49, 0x41, 0x00, 0x50, 0x45, 0x49,
	0x41, 0x18, 0xfc, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x3d, 0x50, 0x00,
	0x50, 0x44, 0x41, 0x00, 0x4f, 0x3d, 0x49, 0x41, 0x00, 0x4c, 0x48, 0x3d, 0x3f, 0x41, 0x01, 0xfa,
	0x01, 0xfd, 0x5a, 0xfa, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x35, 0x4b,
	0x51, 0x00, 0x44, 0x3d, 0x52, 0x41, 0x00, 0x50, 0x4b, 0x00, 0x4f, 0x51, 0x4e, 0x52, 0x45, 0x52,
	0x41, 0xfc, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x50, 0x44, 0x45, 0x4f, 0x00,
	0x4a, 0x45, 0x43, 0x44, 0x50, 0x49, 0x3d, 0x4e, 0x41, 0xfa, 0x01, 0xfd, 0x5a, 0xfa, 0x00, 0xfc,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x50, 0x4b, 0x00, 0x47, 0x4a, 0x4b, 0x53, 0x00,
	0x50, 0x44, 0x41, 0x00, 0x50, 0x4e, 0x51, 0x41, 0x00, 0x41, 0x4a, 0x40, 0x01, 0xfa, 0x01, 0xfe,
	0x32, 0xfa, 0x00, 0xfc, 0x00, 0x00, 0x00, 0x00, 0x35, 0x4b, 0x51, 0x00, 0x4b, 0x4a, 0x3f, 0x41,
	0x00, 0x3d, 0x43, 0x3d, 0x45, 0x4a, 0x00, 0x4f, 0x50, 0x41, 0x4c, 0x4c, 0x41, 0x40, 0x00, 0x45,
	0x4a, 0x50, 0x4b, 0xfa, 0x01, 0xfd, 0x3c, 0xfa, 0x00, 0xfc, 0x00, 0x00, 0x00, 0x00, 0x50, 0x44,
	0x41, 0x00, 0x53, 0x4b, 0x4e, 0x48, 0x40, 0x00, 0x4b, 0x42, 0x00, 0x4f, 0x51, 0x4e, 0x52, 0x45,
	0x52, 0x3d, 0x48, 0x00, 0x44, 0x4b, 0x4e, 0x4e, 0x4b, 0x4e, 0x01, 0xfa, 0x01, 0xfd, 0x3c, 0xfa,
	0x00, 0xfc, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x23, 0x4b, 0x4b, 0x40, 0x00, 0x48, 0x51, 0x3f, 0x47, 0x01, 0x01, 0x01, 0xfa, 0x01, 0xfe, 0x23,
	0xfa, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x22, 0x45, 0x43,
	0x44, 0x50, 0x45, 0x4a, 0x43, 0x00, 0x42, 0x4b, 0x41, 0x4f, 0x00, 0x45, 0x4f, 0xfc, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x4a, 0x4b, 0x50, 0x00, 0x50, 0x44, 0x41,
	0x00, 0x4b, 0x4a, 0x48, 0x55, 0x00, 0x53, 0x3d, 0x55, 0xfa, 0x01, 0xfd, 0x73, 0xfa, 0x00, 0xfc,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x50, 0x4b, 0x00, 0x4f, 0x51, 0x4e, 0x52, 0x45,
	0x52, 0x41, 0x00, 0x50, 0x44, 0x45, 0x4f, 0x00, 0x44, 0x4b, 0x4e, 0x4e, 0x4b, 0x4e, 0x01, 0xfa,
	0x01, 0xfe, 0x73, 0xfa, 0x00, 0xfc, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x23, 0x01, 0x01, 0x01, 0x00, 0x23, 0x3b, 0x32, 0x45, 0x4e, 0x51, 0x4f, 0x01, 0x01,
	0x01, 0xfa, 0x01, 0xfd, 0x73, 0xfa, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x25, 0x00, 0x44, 0x3d, 0x52, 0x41, 0x00, 0x50, 0x4b, 0x00, 0x3e, 0x4e, 0x45, 0x4a,
	0x43, 0x00, 0x45, 0x50, 0xfc, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x50, 0x4b, 0x00, 0x31, 0x49, 0x3e, 0x4e, 0x41, 0x48, 0x48, 0x3d, 0x01, 0x01, 0x01, 0xfa, 0x01,
	0xfe, 0x73, 0xfa, 0x00, 0x00, 0x00, 0x00, 0x00, 0x30, 0x44, 0x41, 0x00, 0x4b, 0x4a, 0x48, 0x55,
	0x00, 0x50, 0x44, 0x45, 0x4a, 0x43, 0x00, 0x50, 0x44, 0x3d, 0x50, 0x00, 0x49, 0x3d, 0x50, 0x50,
	0x41, 0x4e, 0x4f, 0xfc, 0x00, 0x00, 0x00, 0x00, 0x4a, 0x4b, 0x53, 0x00, 0x45, 0x4f, 0x00, 0x55,
	0x4b, 0x51, 0x4e, 0x00, 0x42, 0x45, 0x43, 0x44, 0x50, 0x45, 0x4a, 0x43, 0x00, 0x4f, 0x4c, 0x45,
	0x4e, 0x45, 0x50, 0x01, 0xfa, 0x01, 0xfd, 0x73, 0xfa, 0x00, 0x00, 0x00, 0x00, 0x00, 0x35, 0x4b,
	0x51, 0x4e, 0x00, 0x3d, 0x3f, 0x50, 0x45, 0x4b, 0x4a, 0x4f, 0x00, 0x53, 0x45, 0x48, 0x48, 0x00,
	0x40, 0x41, 0x50, 0x41, 0x4e, 0x49, 0x45, 0x4a, 0x41, 0xfc, 0x00, 0x00, 0x00, 0x00, 0x50, 0x44,
	0x41, 0x00, 0x42, 0x3d, 0x50, 0x41, 0x00, 0x4b, 0x42, 0x00, 0x3d, 0x48, 0x48, 0x00, 0x44, 0x51,
	0x49, 0x3d, 0x4a, 0x47, 0x45, 0x4a, 0x40, 0x01, 0xfa, 0x01, 0xfe, 0x73
};

/* DS 0x80196a70 (Open_msg_ptr) */
USHORT Open_msg_ptr[6] = { 0x0000, 0x0085, 0x0121, 0x0190, 0x01f3, 0x0252 };

// --- Ex overlay sub-routines (Title_ex_main rtn table) ---

static VOID Ex_fade(VOID);
static VOID Ex_rtn1(VOID);
static VOID Ex_pl_sel(VOID);
static VOID Ex_mode_sel(VOID);
static VOID Ex_mode_wait(VOID);

/* DS 0x80196a7c (Title_ex_tbl): dispatch table of the extra-mode sub-routines, indexed by Ti.Ex_rtn in Title_ex_main. */
/* Retail Title_ex_tbl at 0x80196a7c, 4 entries (TITLE.BIN offset 0x6a7c):
   [0] 0x80190300 Ex_fade, [1] 0x801903fc Ex_rtn1, [2] 0x80190438 Ex_pl_sel, [3] 0x80190b84 Ex_mode_wait */
static VOID * Title_ex_tbl[4] = { (VOID *)Ex_fade, (VOID *)Ex_rtn1, (VOID *)Ex_pl_sel, (VOID *)Ex_mode_wait };

/* DS 0x80196a8c (Ex_battle_life) */
UCHAR Ex_battle_life[] = {
	0x00, 0x01, 0x00, 0x01, 0x00, 0x01, 0x00, 0x01, 0x00, 0x01, 0x00, 0x03, 0x00, 0x00, 0x02, 0x00
};

/* DS 0x80196a9c (Moji_tile_tbl) */
TILE Moji_tile_tbl[4] = {
	{ 0x00000000, 0x00, 0x00, 0x00, 0x00, 0, 0, 320, 40 },
	{ 0x00000000, 0x00, 0x00, 0x00, 0x00, 0, 0, 320, 40 },
	{ 0x00000000, 0x00, 0x00, 0x00, 0x00, 0, 200, 320, 40 },
	{ 0x00000000, 0x00, 0x00, 0x00, 0x00, 0, 200, 320, 40 }
};

/* DS 0x80196adc (Moji_work_tbl) */
T_MOJI_TBL Moji_work_tbl[62] = {
	{ 33, 132, 256, 16, 0x00, 0x20, 0x08, 0x1e, 0x01, 0x01 },
	{ 33, 133, 256, 16, 0x00, 0x20, 0x08, 0x1e, 0x01, 0x02 },
	{ 32, 148, 256, 16, 0x00, 0x10, 0x08, 0x1e, 0x01, 0x01 },
	{ 32, 149, 256, 16, 0x00, 0x10, 0x08, 0x1e, 0x01, 0x02 },
	{ 32, 164, 256, 16, 0x00, 0x70, 0x08, 0x1e, 0x01, 0x01 },
	{ 32, 165, 256, 16, 0x00, 0x70, 0x08, 0x1e, 0x01, 0x02 },
	{ 32, 180, 256, 16, 0x00, 0x30, 0x08, 0x1e, 0x01, 0x01 },
	{ 32, 181, 256, 16, 0x00, 0x30, 0x08, 0x1e, 0x01, 0x02 },
	{ 40, 152, 128, 16, 0x00, 0x90, 0x08, 0x1e, 0x01, 0x01 },
	{ 40, 153, 128, 16, 0x00, 0x90, 0x08, 0x1e, 0x01, 0x02 },
	{ 168, 152, 256, 16, 0x80, 0x90, 0x08, 0x1e, 0x01, 0x01 },
	{ 168, 153, 256, 16, 0x80, 0x90, 0x08, 0x1e, 0x01, 0x02 },
	{ 32, 172, 256, 16, 0x00, 0xb0, 0x08, 0x1e, 0x01, 0x01 },
	{ 32, 173, 256, 16, 0x00, 0xb0, 0x08, 0x1e, 0x01, 0x02 },
	{ 32, 152, 256, 16, 0x00, 0x80, 0x08, 0x1e, 0x01, 0x01 },
	{ 32, 153, 256, 16, 0x00, 0x80, 0x08, 0x1e, 0x01, 0x02 },
	{ 32, 172, 256, 16, 0x00, 0xb0, 0x08, 0x1e, 0x01, 0x01 },
	{ 32, 173, 256, 16, 0x00, 0xb0, 0x08, 0x1e, 0x01, 0x02 },
	{ 32, 152, 128, 16, 0x00, 0xc0, 0x08, 0x1e, 0x01, 0x01 },
	{ 32, 153, 128, 16, 0x00, 0xc0, 0x08, 0x1e, 0x01, 0x02 },
	{ 160, 152, 256, 16, 0x80, 0xc0, 0x08, 0x1e, 0x01, 0x01 },
	{ 160, 153, 256, 16, 0x80, 0xc0, 0x08, 0x1e, 0x01, 0x02 },
	{ 32, 172, 256, 16, 0x00, 0xd0, 0x08, 0x1e, 0x01, 0x01 },
	{ 32, 173, 256, 16, 0x00, 0xd0, 0x08, 0x1e, 0x01, 0x02 },
	{ 320, 102, 128, 24, 0x80, 0x70, 0x08, 0x1e, 0x00, 0x00 },
	{ 32, 172, 256, 16, 0x00, 0xc0, 0x08, 0x1e, 0x01, 0x01 },
	{ 32, 173, 256, 16, 0x00, 0xc0, 0x08, 0x1e, 0x01, 0x02 },
	{ 32, 192, 256, 16, 0x00, 0xb0, 0x08, 0x1e, 0x01, 0x01 },
	{ 32, 193, 256, 16, 0x00, 0xb0, 0x08, 0x1e, 0x01, 0x02 },
	{ 32, 198, 256, 24, 0x00, 0x58, 0x08, 0x1e, 0x00, 0x00 },
	{ 100, 40, 75, 40, 0x00, 0x00, 0x0b, 0x1c, 0x01, 0x01 },
	{ 25, 80, 128, 56, 0x00, 0x28, 0x0b, 0x1c, 0x01, 0x01 },
	{ 153, 80, 128, 56, 0x00, 0x60, 0x0b, 0x1c, 0x01, 0x01 },
	{ 281, 80, 12, 56, 0x00, 0x98, 0x0b, 0x1c, 0x01, 0x01 },
	{ 150, 20, 128, 200, 0x80, 0x00, 0x0b, 0x1d, 0x01, 0x01 },
	{ 18, 76, 128, 80, 0x00, 0x00, 0x0a, 0x1f, 0x01, 0x02 },
	{ 146, 76, 128, 80, 0x00, 0x50, 0x0a, 0x1f, 0x01, 0x02 },
	{ 274, 76, 128, 80, 0x00, 0xa0, 0x0a, 0x1f, 0x01, 0x02 },
	{ 156, 108, 96, 24, 0x20, 0xa0, 0x0a, 0x1f, 0x01, 0x01 },
	{ 252, 108, 56, 24, 0x20, 0xb8, 0x0a, 0x1f, 0x01, 0x01 },
	{ 156, 108, 96, 24, 0x20, 0xd0, 0x0a, 0x1f, 0x01, 0x02 },
	{ 252, 108, 56, 24, 0x20, 0xe8, 0x0a, 0x1f, 0x01, 0x02 },
	{ 34, 152, 256, 16, 0x00, 0x20, 0x08, 0x1e, 0x01, 0x01 },
	{ 34, 153, 256, 16, 0x00, 0x20, 0x08, 0x1e, 0x01, 0x02 },
	{ 32, 168, 256, 16, 0x00, 0xc0, 0x08, 0x1e, 0x01, 0x01 },
	{ 32, 169, 256, 16, 0x00, 0xc0, 0x08, 0x1e, 0x01, 0x02 },
	{ 32, 184, 256, 16, 0x00, 0xe0, 0x08, 0x1e, 0x01, 0x01 },
	{ 32, 185, 256, 16, 0x00, 0xe0, 0x08, 0x1e, 0x01, 0x02 },
	{ 32, 200, 256, 16, 0x00, 0xb0, 0x08, 0x1e, 0x01, 0x01 },
	{ 32, 201, 256, 16, 0x00, 0xb0, 0x08, 0x1e, 0x01, 0x02 },
	{ 0, 8, 256, 88, 0x00, 0x00, 0x0b, 0x1c, 0x01, 0x01 },
	{ 184, 8, 256, 88, 0x00, 0x58, 0x0b, 0x1c, 0x01, 0x01 },
	{ 0, 8, 256, 88, 0x00, 0x00, 0x0b, 0x1c, 0x01, 0x01 },
	{ 184, 8, 256, 88, 0x00, 0x58, 0x0b, 0x1c, 0x01, 0x01 },
	{ 96, 172, 32, 16, 0x40, 0xf0, 0x08, 0x1e, 0x01, 0x01 },
	{ 96, 173, 32, 16, 0x40, 0xf0, 0x08, 0x1e, 0x01, 0x02 },
	{ 144, 172, 32, 16, 0x70, 0xf0, 0x08, 0x1e, 0x01, 0x01 },
	{ 144, 173, 32, 16, 0x70, 0xf0, 0x08, 0x1e, 0x01, 0x02 },
	{ 192, 172, 32, 16, 0xa0, 0xf0, 0x08, 0x1e, 0x01, 0x01 },
	{ 192, 173, 32, 16, 0xa0, 0xf0, 0x08, 0x1e, 0x01, 0x02 },
	{ 32, 192, 256, 16, 0x00, 0xb0, 0x08, 0x1e, 0x01, 0x01 },
	{ 32, 193, 256, 16, 0x00, 0xb0, 0x08, 0x1e, 0x01, 0x02 }
};

/* Ex_mode_sel_flg, Ex_room_work, Sel_mode_flg, Rookie_flg_bak, Game_mode_flg and Sound_sel_flg all moved
 * 2026-11-06 from file-scope globals here to function-local statics in their owning functions (Ex_mode_sel,
 * Title, Title_sel_mode x2, Title_game_mode_sel, Title_sel_sound). Retail's own title.c declares every one
 * of them `static` INSIDE its owning function, never at file scope -- see retail's own explanatory comment
 * at title.c:301-309: ASPSX places a function's .lcomm statics at the point gcc emits that function (so
 * their .bss order follows compilation order, not name-hash order), and only genuine file-scope externs
 * (Frame_d, Ti) are hashed into the common pool afterward. Declaring these six here as plain extern-in-
 * header globals put all of them in PSYLINK's name-hash-ordered common pool instead, along with Ti/Frame_d
 * -- scrambling the relative order of all eight and landing Ti 0x70 (112) bytes before retail's real
 * 0x80197000, which (since Ti.* is read/written everywhere in this file) was the single largest
 * contributor to this file's word-diff count. None of the six is referenced outside TITLE.C (verified,
 * grep -r). See each owning function below for its new local declaration. */

/* DS 0x80196fa0 (Frame_d), 96 bytes. Renamed from the project's own "Info_dr_mode" 2026-11-06: this is a
 * true file-scope common (not moved to a local static like the five above), and PSYLINK hashes commons by
 * name -- "Info_dr_mode" landed in a different bucket than retail's "Frame_d" and came out AFTER Ti in this
 * file's tiny 2-symbol common pool instead of before it, same class of bug as the documented "G shift"
 * main-EXE sagas. See TITLE.H for the extern. */
DR_MODE Frame_d[2][4];

/* DS 0x80197000 (Ti) */
TITLE_WORK Ti;

/* One 0x40-byte prim cell of the Title prim buffer (Prim_work_buf). Spr[] at +0x00/+0x14 (SPRT stride 0x14 with Cbuf_id), Dr[] at +0x28/+0x34 (DR_MODE stride 0xc with Cbuf_id). 0x28 + 0x18 = 0x40, the cell stride used by Moji_set_work. */
struct TITLE_PRIM {
	SPRT Spr[2];
	DR_MODE Dr[2];
};
typedef struct TITLE_PRIM TITLE_PRIM;

// --- forward declarations for static helpers ---
static VOID Title_moji_disp(ULONG Cur, ULONG Pass_mask, LONG Disp_dist, LONG Disp_dir);
static VOID Title_mode_disp(LONG Mode, LONG Sel_no);
static LONG Title_fade_wait(LONG Mirror);
static VOID Title_bg_init(VOID);
static VOID Title_game_mode_sel(VOID);
static VOID Title_logo_disp(ULONG Kido_a, ULONG Kido_b, LONG Semi_trans);
static VOID Title_bg_disp(VOID);
static VOID Title_moji_tile(VOID);
static VOID Moji_mode_disp(LONG Mode);
static VOID Moji_spy_disp(VOID);
static VOID Title_disp_flicker(VOID);

// --- Spy overlay sub-routines (Title_spy_main rtn table) ---
static VOID Spy_sub0(VOID);
static VOID Spy_sel(VOID);
static VOID Title_information(VOID);

// -------------------------------------------------------

/* DS 0x801900ec (Title_ex_init) */
/* STRICT */
VOID Title_ex_init(VOID)
{
	TITLE_WORK *ti = &Ti;

	Main.Vloop = 0;
	G.System_flg |= SYS_EX_BATTLE;
	Snd_sys_core_set(20, 0);
	Cd_read(EXTITLE1_TIM, (ULONG *)0x8011a000 /* DS 0x8011a000 (Tex_tim_buf) */, 0, (UCHAR *)"Extitle1");
	*(USHORT *)&G.Ctpage = 0x1c0b;	/* Ctpage 11 and Cclut 28: one halfword store in DS */
	Mapping_tim((ULONG *)0x8011a000 /* DS 0x8011a000 (Tex_tim_buf) */);
	Main.Scrl_type = 1;
	Fade_set(0x203, 0, 7, 0);
	Fade_adjust(3, 0x7c00, 0, (RECT *)0x0);
	Cd_read(EXTITLE_TIM, (ULONG *)0x80198000 /* DS 0x80198000 (Bg_img_buf) */, 0, (UCHAR *)"Extitle");
	Moji_set_work();
	Ti.Kido = 0xf8;
	Ti.Disp_add = 2;
	Ti.Bg_y = 0xf0;
	Ti.Fade_val = 0;
	Ti.Fade_add = 0;
	Ti.Fade_val2 = 0;
	Ti.Cur = 0;
	Ti.Add = 0;
	Ti.Disp_cnt = 0;
	Ti.Sub_rtn0 = 0;
	Ti.Sub_rtn1 = 0;
	Ti.Sub_rtn2 = 0;
	Ti.Sub_rtn3 = 0;
	Ti.Moji_kido = 0;
	Ti.Moji_kido2 = 0;
	Ti.Tile_kido = 0;
	Ti.Bg_cnt = -1;
	ti->Main_rtn++;
	G.SaveData.Dummy[1] = (USHORT)G.ExData[1];
	Bg_set_mode(0, 0);
	Fade_off(0);
	Fade_off(1);
	Fade_off(2);
	Fade_set(0x203, 0, 7, 0);
	Fade_adjust(3, 0x7c00, 0, (RECT *)0x0);
}

/* DS 0x801902c4 (Title_ex_main) */
/* STRICT */
VOID Title_ex_main(VOID)
{
	(*(VOID (*)(VOID))Title_ex_tbl[Ti.Sub_rtn0])();
}

/* DS 0x80190300 (Ex_fade) */
/* STRICT */
static VOID Ex_fade(VOID)
{
	TITLE_WORK *ti = &Ti;

	Fade_adjust(3, (LONG)ti->Kido << 7, 0, (RECT *)0x0);
	if ((G.Padd1_trg & 0x9ff) != 0) {
		ti->Timer = 0x20;
		ti->Sub_rtn1 = 1;
	}
	if (ti->Sub_rtn1 == 0) {
		ti->Kido = ti->Kido + -4;
	} else {
		ti->Kido = ti->Kido + -0x20;
	}
	if (ti->Kido < 1) {
		if (ti->Sub_rtn1 == 0) {
			ti->Timer = 0x20;
		}
		ti->Kido = 0;
		ti->Sub_rtn1 = 0;
		ti->Sub_rtn0++;
		Fade_off(3);
	}
	Title_moji_disp(0, (ULONG)ti->Sub_rtn1, 0, 0);
}

/* DS 0x801903fc (Ex_rtn1) */
/* STRICT */
static VOID Ex_rtn1(VOID)
{
	(*(VOID (*)(VOID))(&Title_ex_tbl[2])[Ti.Sub_rtn1])();
}

/* DS 0x80190438 (Ex_pl_sel) */
/* STRICT */
static VOID Ex_pl_sel(VOID)
{
	TITLE_WORK *ti = &Ti;

	switch (ti->Sub_rtn2) {
	case 0:
		if (ti->Timer == 0) {
			ti->Sub_rtn2++;
		}
		Title_moji_disp((ULONG)ti->Cur, 3, 0, 0);
		break;
	case 1:
		if ((int)G.System_flg < 0) {
			if (((G.Padd1 & 0x1000) != 0) && (ti->Cur != 0)) {
				Snd_se_stad(0x4040000, (VECTOR *)0x0);
				ti->Cur--;
			}
			if (((G.Padd1 & 0x4000) != 0) && (ti->Cur < 3)) {
				Snd_se_stad(0x4040000, (VECTOR *)0x0);
				ti->Cur++;
			}
		}
		if (((G.Key_trg & 0x1000) != 0) || ((G.Padd_trg & 0x800) != 0)) {
			switch (ti->Cur) {
			case 1:
				if (G.ExData[1] == 0) {
					ti->Ex_cur = 0;
					ti->Sub_rtn1 = 1;
					ti->Sub_rtn2 = 0;
					Pad_vib_set0(7, 0);
					Pad_vib_set1(9, 0xff, 0);
					Pad_vib_fade_set(4, 0xff, 0x3c, 10);
				} else {
					Snd_se_stad(0x4060000, (VECTOR *)0x0);
					ti->Sub_rtn2 = 2;
				}
				break;
			case 3:
				Snd_se_stad(0x4050000, (VECTOR *)0x0);
				ti->Sub_rtn1 = 1;
				ti->Sub_rtn2 = 0;
				break;
			case 2:
				Snd_se_stad(0x4060000, (VECTOR *)0x0);
				ti->Sub_rtn1 = 1;
				ti->Sub_rtn2 = 0;
				break;
			default:
				Pad_vib_set0(7, 0);
				Pad_vib_set1(9, 0xff, 0);
				Pad_vib_fade_set(4, 0xff, 0x3c, 10);
				ti->Sub_rtn1 = 1;
				ti->Sub_rtn2 = 0;
				break;
			}
		}
		Title_disp_flicker();
		Title_moji_disp((ULONG)ti->Cur, 3, 0, 0);
		break;
	case 2:
		Ex_mode_sel();
		break;
	}
}

/* DS 0x801906d8 (Ex_mode_sel) */
/* STRICT */
static VOID Ex_mode_sel(VOID)
{
	static ULONG Ex_mode_sel_flg;	/* DS 0x80196f08, function-local static (retail title.c:469) */
	register LONG i;
	register LONG j;
	TITLE_WORK *ti = &Ti;

	switch (ti->Sub_rtn3) {
	case 0:
		ti->Moji_kido = 0x80;
		ti->Ex_rtn = 0;
		ti->Moji_move_cnt = 0;
		ti->Moji_kido2 = 0;
		ti->Disp_cnt = 0;
		ti->Disp_add = 2;
		ti->Cur = 0;
		ti->Ex_cur = 0;
		Ex_mode_sel_flg = 0;
		ti->Sub_rtn3 = 1;
		if (G.ExData[1] >= 2) {
			for (i = 0; i < 2; i++) {
				for (j = 0; j < 2; j++) {
					ti->Prim[54 + i].Spr[j].x0 = 0x60;
					ti->Prim[56 + i].Spr[j].x0 = 0x90;
					ti->Prim[58 + i].Spr[j].x0 = 0xc0;
				}
			}
		} else {
			for (i = 0; i < 2; i++) {
				for (j = 0; j < 2; j++) {
					ti->Prim[54 + i].Spr[j].x0 = 0x78;
					ti->Prim[56 + i].Spr[j].x0 = 0xa8;
					ti->Prim[58 + i].Spr[j].x0 = 0x140;
				}
			}
		}
		/* fall through */
	case 1:
		ti->Moji_kido -= 16;
		ti->Moji_kido2 += 16;
		if (++ti->Moji_move_cnt == 8) {
			ti->Moji_kido = 0;
			ti->Moji_kido2 = 0x80;
			ti->Sub_rtn3++;
		}
		break;
	case 2:
		if ((ti->Cur == 0) && ((int)G.System_flg < 0)) {
			if (((G.Padd1 & 0x8000) != 0) && (ti->Ex_cur != 0)) {
				Snd_se_stad(0x4040000, (VECTOR *)0x0);
				ti->Ex_cur--;
			}
			if (((G.Padd1 & 0x2000) != 0) && (ti->Ex_cur < G.ExData[1])) {
				Snd_se_stad(0x4040000, (VECTOR *)0x0);
				ti->Ex_cur++;
			}
		}
		if (((G.Padd1_trg & 0x1000) != 0) && (ti->Cur != 0)) {
			Snd_se_stad(0x4040000, (VECTOR *)0x0);
			ti->Cur--;
		}
		if (((G.Padd1_trg & 0x4000) != 0) && (ti->Cur == 0)) {
			Snd_se_stad(0x4040000, (VECTOR *)0x0);
			ti->Cur++;
		}
		if (((G.Key_trg & 0x1000) != 0) || ((G.Padd_trg & 0x800) != 0)) {
			if (ti->Cur == 0) {
				ti->Sub_rtn3 = 4;
				Pad_vib_set0(7, 0);
				Pad_vib_set1(9, 0xff, 0);
				Pad_vib_fade_set(4, 0xff, 0x3c, 10);
			} else {
				Snd_se_stad(0x4050000, (VECTOR *)0x0);
				ti->Sub_rtn3 = 3;
			}
		} else {
			if ((G.Key_trg & 0x2000) != 0) {
				Snd_se_stad(0x4050000, (VECTOR *)0x0);
				ti->Sub_rtn3 = 3;
			}
			Title_disp_flicker();
		}
		break;
	case 3:
		Ex_mode_sel_flg = 1;
		ti->Disp_add = 2;
		ti->Disp_cnt = 0;
		ti->Moji_kido += 16;
		ti->Moji_kido2 -= 16;
		if (--ti->Moji_move_cnt == 0) {
			ti->Moji_kido = 0x80;
			ti->Moji_kido2 = 0;
			ti->Cur = 1;
			ti->Sub_rtn2 = 1;
			ti->Sub_rtn3 = 0;
		}
		break;
	case 4:
		if (Title_fade_wait(0) == 0) break;
		ti->Sub_rtn3++;
		break;
	case 5:
		ti->Main_rtn = 2;
		ti->Sub_rtn0 = 3;
		G.System_flg |= SYS_NEW_GAME;
		break;
	}
	Title_mode_disp((LONG)ti->Cur, (LONG)ti->Ex_cur);
	Title_moji_disp(1, 3, 0x18, Ex_mode_sel_flg);
}

/* DS 0x80190b84 (Ex_mode_wait) */
/* STRICT */
static VOID Ex_mode_wait(VOID)
{
	TITLE_WORK *ti = &Ti;
	LONG fade_done;
	ULONG *pSt;

	switch (ti->Sub_rtn2) {
	case 0:
		Ti.Ex_rtn = 0;
		ti->Sub_rtn2++;
	case 1:
		if (ti->Cur < 2) {
			fade_done = Title_fade_wait(0);
		} else {
			fade_done = Title_fade_wait(1);
		}
		if (fade_done != 0) {
			ti->Sub_rtn2++;
		}
		break;
	case 2:
		switch (ti->Cur) {
		case 1:
			ti->Main_rtn = 2;
			ti->Sub_rtn0 = 3;
			G.System_flg |= SYS_NEW_GAME;
			break;
		case 0:
			ti->Main_rtn = 2;
			ti->Sub_rtn0 = 2;
			break;
		case 2:
			ti->Main_rtn = 7;
			break;
		case 3:
			pSt = &G.Status_flg;
			G.SaveData.Status_bak = 0;
			*pSt = 0;
			Memclr(pSt, 0x1419);
			G.System_flg &= ~SYS_EX_BATTLE;
			Snd_sys_core_set(17, 0);
			Title_bg_reload();
			ti->Main_rtn = 1;
			break;
		}
		break;
	}
	Title_moji_disp((ULONG)ti->Cur, 3, 0, 0);
}

/* DS 0x80190d34 (Title_moji_disp) */
static VOID Title_moji_disp(ULONG Cur, ULONG Pass_mask, LONG Disp_dist, LONG Disp_dir)
{
	/* retail reserves 16 more bytes of locals (Title_moji_disp frame 80); never read */
	volatile int Rsv[4];
	register ULONG i;
	register TITLE_WORK *ti = &Ti;
	USHORT timer_dec;
	LONG disp_fp;
	SHORT disp_ofs;
	// display helper for moji (text sprite) overlay
	// sets Y positions, brightness, and queues primitives for each moji entry
	// Pass_mask selects which display passes are active (bit flags)
	// Disp_dist = displacement magnitude, Disp_dir = direction flag

	if ((Pass_mask & 1) != 0) {
		if (Ti.Timer != 0) {
			timer_dec = Ti.Timer - 1;
			disp_fp = (ULONG)timer_dec * ((ULONG)timer_dec << 7);
			Ti.Timer = timer_dec;
			disp_ofs = (SHORT)(disp_fp / 0x400);
			Title_prim[50].Spr[G.Cbuf_id].x0 = -disp_ofs;
			Title_prim[51].Spr[G.Cbuf_id].x0 = 0xbc - disp_ofs;
			Title_prim[52].Spr[G.Cbuf_id].x0 = disp_ofs;
			Title_prim[53].Spr[G.Cbuf_id].x0 = disp_ofs + 0xbc;
			if (Ti.Timer == 0) {
				for (i = 0; i < 4; i++) {
					do {
						do {
							Title_prim[50 + i].Spr[G.Cbuf_id].x0 = Title_prim[50 + i].Spr[G.Cbuf_id ^ 1].x0;
						} while (0);
					} while (0);
				}
			}
			for (i = 0; i < 4; i++) {
				do {
					Title_prim[50 + i].Spr[G.Cbuf_id].b0 = 0x80;
				} while (0);
				Title_prim[50 + i].Spr[G.Cbuf_id].g0 = 0x80;
				Title_prim[50 + i].Spr[G.Cbuf_id].r0 = 0x80;
			}
		} else {
			if (Title_prim[52].Spr[G.Cbuf_id].r0 != 0) {
				for (i = 0; i < 2; i++) {
					Title_prim[52 + i].Spr[G.Cbuf_id].r0 -= 8;
					Title_prim[52 + i].Spr[G.Cbuf_id].g0 = Title_prim[52 + i].Spr[G.Cbuf_id].b0 = Title_prim[52 + i].Spr[G.Cbuf_id].r0;
					Title_prim[52 + i].Spr[G.Cbuf_id ^ 1].r0 -= 8;
				}
			}
		}
		AddPrim(G.pOt1 + 4, (VOID *)&Title_prim[50].Spr[G.Cbuf_id]);
		AddPrim(G.pOt1 + 4, (VOID *)&Title_prim[51].Spr[G.Cbuf_id]);
		AddPrim(G.pOt1 + 4, (VOID *)&Title_prim[52].Spr[G.Cbuf_id]);
		AddPrim(G.pOt1 + 4, (VOID *)&Title_prim[53].Spr[G.Cbuf_id]);
		AddPrim(G.pOt1 + 4, (VOID *)&Title_prim[50].Dr[G.Cbuf_id]);
	}
	if ((Ti.Timer == 0) && ((Pass_mask & 2) != 0)) {
		// draw moji selection sprites (4 rows x 2 entries), inline in the binary
		ULONG move_pos;
		ULONG row;
		ULONG col;

		if (Disp_dir == 0) {
			move_pos = 8 - ti->Moji_move_cnt;
		} else {
			move_pos = ti->Moji_move_cnt;
		}
		for (row = 0; row < 4; row++) {
			LONG row_base = row * 2;
			SHORT disp_ofs = (SHORT)(((ULONG)Disp_dist * move_pos * move_pos * move_pos * move_pos) >> 12);
			for (col = 0; col < 2; col++) {
				LONG idx = row_base + 0x2a + col;
				SPRT *p = &Title_prim[idx].Spr[G.Cbuf_id];
				LONG ent_idx = row_base + col;
				UCHAR kido = ti->Moji_kido;

				// y position comes from Moji_work_tbl[idx].y (T_MOJI_TBL stride 14, base 80196ADC)
				p->y0 = Moji_work_tbl[idx].y;
				p->b0 = 0x80;
				p->g0 = 0x80;
				p->r0 = 0x80;
				if (ti->Moji_move_cnt != 0) {
					if (row == Cur) {
						if (Disp_dir == 0) {
							p->y0 = p->y0 - ((SHORT)Disp_dist - disp_ofs);
						} else {
							p->y0 -= disp_ofs;
						}
					} else {
						p->b0 = kido;
						p->g0 = kido;
						p->r0 = kido;
					}
				}
				if (row == Cur) {
					if (ti->Moji_move_cnt == 8) {
						/* cell (ent_idx + 42): col 0 of row r is cell 2r, the same cell as ent_idx */
						SPRT *q = &Title_prim[ent_idx + 42].Spr[G.Cbuf_id];
						q->clut = 0x7f80;
					} else {
						CHAR c;
						Title_prim[ent_idx + 42].Spr[G.Cbuf_id].clut = 0x7f80;
						c = (CHAR)(ti->Disp_cnt + 0x80);
						p->b0 = c;
						p->g0 = c;
						p->r0 = c;
					}
				} else {
					SPRT *q = &Title_prim[ent_idx + 42].Spr[G.Cbuf_id];
					q->clut = 0x7f8c;
				}
				AddPrim(G.pOt1 + 1, (VOID *)p);
				do {
					AddPrim(G.pOt1 + 1, (VOID *)&Title_prim[idx].Dr[G.Cbuf_id]);
				} while (0);
			}
		}
	}
}

/* DS 0x80191400 (Title_mode_disp) */
/* STRICT */
static VOID Title_mode_disp(LONG Mode, LONG Sel_no)
{
	/* Draws the eight mode-menu moji (4 rows x 2 cells, Title_prim cells 54..61) with the base brightness Ti.Moji_kido2 and then highlights the
	 * selected cell: cell 54 + Sel_no * 2 for Mode 0, cell 60 otherwise (clut 0x7f80, brightness Moji_kido2 + Disp_cnt).
	 * Retail forms the cell address through Ti (ti->Prim) for the colour stores and the AddPrim calls and through the Title_prim global for the
	 * clut stores, and indexes the loop cell as j * 2 + 54 + i; G is read directly (the compiler hoists its Cbuf_id address out of the loop). */
	register ULONG i;
	register ULONG j;
	UCHAR kido2;
	CHAR disp_col;
	SPRT *pPrim;
	TITLE_WORK *ti;

	ti = &Ti;
	for (j = 0; j < 4; j++) {
		for (i = 0; i < 2; i++) {
			kido2 = ti->Moji_kido2;
			pPrim = &ti->Prim[j * 2 + 54 + i].Spr[G.Cbuf_id];
			pPrim->b0 = ti->Moji_kido2;
			pPrim->g0 = kido2;
			pPrim->r0 = kido2;
			Title_prim[j * 2 + i + 54].Spr[G.Cbuf_id].clut = 0x7f8c;
			AddPrim(G.pOt1 + 1, (VOID *)&ti->Prim[j * 2 + 54 + i].Spr[G.Cbuf_id]);
			AddPrim(G.pOt1 + 1, (VOID *)&ti->Prim[j * 2 + 54 + i].Dr[G.Cbuf_id]);
		}
	}
	if (Mode != 0) {
		Title_prim[60].Spr[G.Cbuf_id].clut = 0x7f80;
		pPrim = &ti->Prim[60].Spr[G.Cbuf_id];
	} else {
		Title_prim[Sel_no * 2 + 54].Spr[G.Cbuf_id].clut = 0x7f80;
		pPrim = &ti->Prim[Sel_no * 2 + 54].Spr[G.Cbuf_id];
	}
	disp_col = ti->Moji_kido2 + ti->Disp_cnt;
	pPrim->b0 = disp_col;
	pPrim->g0 = disp_col;
	pPrim->r0 = disp_col;
}

/* Extra-mode result: loads overlay 7 into a new task (Task_lexecute), waits one frame and moves the title
 * state machine to Main_rtn 5, clearing the tile fade and background counters. */
/* DS 0x80191628 (Ex_battle_result) */
/* STRICT */
VOID Ex_battle_result(VOID)
{
	Task_lexecute(2, 7);
	Task_sleep(1);
	Ti.Main_rtn = 5;
	Ti.Tile_kido = 0;
	Ti.Bg_cnt = 0;
}

/* DS 0x80191670 (Title_fade_wait) */
/* STRICT: retail duplicates the fade_status/Fade_set/Fade_adjust/return-1 tail in BOTH switches (case 3 of the
 * Mirror==0 switch, case 1 of the Mirror!=0 switch) instead of merging them through a shared goto label. The
 * merged form below used to compile 4 words (16 bytes) SMALLER than DS (98 vs 102) -- this is exactly why
 * Title_main_select and everything after it in this file linked 16 bytes early. Restoring retail's literal
 * duplicated shape (two independent switches, each ending in its own break, no fade_check: label) recovers
 * the 4 words. */
static LONG Title_fade_wait(LONG Mirror)
{
	TITLE_WORK *ti = &Ti;

	if (Mirror == 0) {
		switch (Ti.Ex_rtn) {
		case 0:
			Snd_se_stad(0x4000000, (VECTOR *)0x0);
			Fade_set(0x100, -0x800, 7, 1);
			Ti.Ex_rtn++;
		case 1:
			if (Fade_status(0) != 0) {
				ti->Ex_rtn++;
			}
			break;
		case 2:
			Fade_set(0x200, 0x80, 7, 1);
			Fade_adjust(0, 0x1000, 0x101010, (RECT *)0x0);
			Ti.Ex_rtn++;
		case 3:
			if (Fade_status(0) != 0) {
				Fade_set(0x200, 0, 7, 1);
				Fade_adjust(0, 0x7fff, 0xffffff, (RECT *)0x0);
				return 1;
			}
			break;
		}
	} else {
		switch (Ti.Ex_rtn) {
		case 0:
			Fade_set(0x200, 0x1800, 7, 1);
			Fade_adjust(0, 0x200, 0x101010, (RECT *)0x0);
			Ti.Ex_rtn++;
		case 1:
			if (Fade_status(0) != 0) {
				Fade_set(0x200, 0, 7, 1);
				Fade_adjust(0, 0x7fff, 0xffffff, (RECT *)0x0);
				return 1;
			}
			break;
		}
	}
	return 0;
}

/* Title overlay entry, once per frame. Ti.Main_rtn picks the state: 0 Capcom logo, 1 title init, 2 title
 * main, 3 and 4 spy screen, 5 and 6 extra-mode screen, 7 extra-mode result. */
/* DS 0x80191808 (Title) */
/* STRICT */
VOID Title(VOID)
{
	/* DS 0x80196f0c (Ex_room_work): ROOM_WORK block (0x84 bytes) that Title hands to Snd_sys_room_set
	 * through G.pRoom. Retail's own local is `static ROOM_WORK Ex_room_head;`, declared first in this
	 * function -- moved here 2026-11-06 from a file-scope global (see TITLE.C/TITLE.H), which had put it
	 * in PSYLINK's name-hash-ordered common pool instead of this fixed, encounter-order .bss slot. */
	static ROOM_WORK Ex_room_work;

	/* Retail Title_rtn_tbl at 0x80196e40, 8 entries (TITLE.BIN offset 0x6e40), indexed by Ti.Main_rtn */
	static VOID * Title_rtn_tbl[8] = { (VOID *)Capcom_logo, (VOID *)Title_init, (VOID *)Title_main,
		(VOID *)Title_spy_init, (VOID *)Title_spy_main, (VOID *)Title_ex_init, (VOID *)Title_ex_main,
		(VOID *)Ex_battle_result };

	ULONG read_size;

	Pad_rep_set(0xf000, 0x60a);
	Ti.Main_rtn = 0;
	Title_prim = (TITLE_PRIM *)0x8018f040;	/* DS 0x8018f040 (Prim_work_buf), addressed by constant */
	Moji_set_work();
	/* ExData[0] set means the extra-mode data is present: start in the extra-mode result state and load
	 * the ROOM800.SND sound block (DS 0x80168000, Ex_room_snd_buf, addressed by constant) into the free work
	 * area before the title runs; the read is repeated while Cd_read returns 0xffffffff. */
	if (G.ExData[0] != 0) {
		Ti.Main_rtn = 7;
		Snd_sys_core_set(17, 0);
		G.pFree_work = (UCHAR *)0x80168000;
		do {
			read_size = Cd_read(ROOM800_SND, (ULONG *)G.pFree_work, 1, (UCHAR *)"ROOM800_SND_LD");
		} while (read_size == 0xffffffff);
		Ex_room_work.Reverb_lv = 0;
		Ex_room_work.pVh0 = (ULONG *)0x801680c0;
		Ex_room_work.pEdt0 = (ULONG *)0x80168000;
		Ex_room_work.pVb0 = (ULONG *)0x80168ce0;
		G.pFree_work += read_size;
		G.pRoom = &Ex_room_work;
		Snd_sys_room_set();
		Title_bg_load();
	}
	do {
		(*(VOID (*)(VOID))Title_rtn_tbl[Ti.Main_rtn])();
		Task_sleep(1);
	} while (1);
}

/* DS 0x80191958 (Capcom_logo) */
/* STRICT */
VOID Capcom_logo(VOID)
{
	Snd_sys_init2();
	Snd_sys_core_set(17, 0);
	Main.Padoff_stop_flg[0][1] = 2;
	Task_sleep(1);
	if ((G.System_flg & SYS_INTRO_PENDING) != 0) {
		Title_bg_load();
		while (Main.Padoff_stop_flg[0][1] != 0) {
			Task_sleep(1);
		}
		Init_movie_work(0);
		while ((G.System_flg & SYS_STR_MOVIE) != 0) {
			Task_sleep(1);
		}
		Title_bg_reload();
		if (Main.Padoff_stop_flg[1][1] == 2) {
			G.System_flg &= ~SYS_INTRO_PENDING;
		}
	} else {
		Title_bg_load();
		Title_bg_reload();
	}
	Main.Scrl_type = 1;
	Ti.Main_rtn = 1;
	if ((G.System_flg & SYS_TIMER) != 0) {
		Ti.Main_rtn = 3;
	}
	if ((G.System_flg & SYS_EX_BATTLE) != 0) {
		Ti.Main_rtn = 5;
	}
}

/* DS 0x80191aa8 (Title_bg_load) */
/* STRICT */
VOID Title_bg_load(VOID)
{
	Cd_read(TIT_BG_TIM, (ULONG *)0x80132420 /* DS 0x80132420 (Title_bg_work_buf) */, 0, (UCHAR *)"Title BG");
	Cd_read(TMOJI_TIM, (ULONG *)0x8011a000 /* DS 0x8011a000 (Tex_tim_buf) */, 0, (UCHAR *)"Tmoji BG");
	*(USHORT *)&G.Ctpage = 0x1e08;	/* Ctpage 8 and Cclut 30: one halfword store in DS */
	Mapping_tim((ULONG *)0x8011a000 /* DS 0x8011a000 (Tex_tim_buf) */);
}

/* DS 0x80191b10 (Title_bg_reload) */
/* STRICT */
VOID Title_bg_reload(VOID)
{
	memcpy16((ULONG *)0x80198000 /* DS 0x80198000 (Bg_img_buf) */, (ULONG *)0x80132420 /* DS 0x80132420 (Title_bg_work_buf) */, 0x25814);
}

/* DS 0x80191b44 (Title_init) */
VOID Title_init(VOID)
{
	register ULONG i;
	register ULONG j;
	TILE *pTile;
	TITLE_WORK *ti = &Ti;

	SetGeomOffset(0xa0, 0x78);
	Ti.Bg_y = -0x2e;
	Ti.Bg_cnt = -1;
	Main.Scrl_type = 1;
	Main.Vloop = 0;
	Ti.Sel_mode = 0;
	Ti.Cur = 0;
	Ti.Disp_cnt = 0;
	Ti.Disp_add = 1;
	Ti.Sub_rtn0 = 0;
	Ti.Sub_rtn1 = 0;
	Ti.Sub_rtn2 = 0;
	Ti.Sub_rtn3 = 0;
	Ti.Stereo_bak = 0;
	Ti.Timer = 0;
	Ti.Rookie_cnt = 0;
	Ti.Rookie_flg = 0;
	Ti.Tile_kido = 0;
	Ti.Fade_val = 0;
	Ti.Fade_add = 0x20;
	Ti.Fade_val2 = 0;
	if ((G.System_flg & SYS_INTRO_PENDING) != 0) {
		G.System_flg &= ~SYS_INTRO_PENDING;
		Bg_set_mode(2, 0);
		Title_bg_reload();
		Fade_set(0x100, 0, 7, 1);
		Fade_adjust(0, 0x7f80, 0, (RECT *)0x0);
		Ti.Bg_y = 0xf0;
		Ti.Sub_rtn0 = 6;
	} else {
		Bg_set_mode(0, 0);
		Title_bg_reload();
		Fade_set(0x200, 0, 7, 1);
		Fade_adjust(0, 0x7c00, 0, (RECT *)0x0);
		Ti.Add = -0x400;
		Ti.Kido = 0x7c00;
		Ti.Sub_rtn0 = 1;
	}
	for (i = 0; i < 2; i++) {
		for (j = 0; j < 2; j++) {
			pTile = Moji_tile_tbl + j;
			SetTile(pTile + i * 2);
			SetSemiTrans(pTile + i * 2, 1);
		}
	}
	SetDrawMode((DR_MODE *)&ti->Moji0, 0, 0, 200, (RECT *)0x0);
	SetDrawMode((DR_MODE *)&ti->Moji1, 0, 0, 200, (RECT *)0x0);
	Moji_set_work();
	ti->Main_rtn++;
	if ((G.Sound_mode & 0x20) != 0) {
		G.SaveData.Weapon_mugen |= 0xffffdf00;
	} else {
		G.SaveData.Weapon_mugen &= 0x2001;
	}
}

/* DS 0x80191df8 (Title_main) */
/* STRICT */
VOID Title_main(VOID)
{
	/* Retail Title_main_tbl at 0x80196e60, 7 entries (TITLE.BIN offset 0x6e60); entry [4] is 0x80192ac8 Title_game_mode_sel. */
	static VOID * Title_main_tbl[7] = { (VOID *)Title_main_wait, (VOID *)Title_main_select,
		(VOID *)Title_main_load, (VOID *)Title_main_game, (VOID *)Title_game_mode_sel,
		(VOID *)Title_main_option, (VOID *)Title_bg_init };

	(*(VOID (*)(VOID))Title_main_tbl[Ti.Sub_rtn0])();
	Title_bg_disp();
}

/* DS 0x80196e7c (Title_spy_tbl): dispatch table of the spy-mode sub-routines (Spy_sub0, Spy_sel) called by Title_spy_main. */
/* Retail Title_spy_tbl at 0x80196e7c, 2 entries: Spy_sub0 (0x801934bc), Spy_sel (0x801936bc).
   0x80196e84 is Info_tile, not a table entry. */
static VOID * Title_spy_tbl[2] = { (VOID *)Spy_sub0, (VOID *)Spy_sel };

/* DS 0x80196e84 (Info_tile) */
TILE Info_tile[2][4] = {
	{
		{ 0x00000000, 0x64, 0x64, 0x64, 0x00, 0, 24, 20, 195 },
		{ 0x00000000, 0x64, 0x64, 0x64, 0x00, 152, 24, 168, 195 },
		{ 0x00000000, 0x00, 0x00, 0x00, 0x00, 0, 0, 0, 0 },
		{ 0x00000000, 0x00, 0x00, 0x00, 0x00, 0, 0, 0, 0 }
	},
	{
		{ 0x00000000, 0x64, 0x64, 0x64, 0x00, 0, 24, 20, 195 },
		{ 0x00000000, 0x64, 0x64, 0x64, 0x00, 152, 24, 168, 195 },
		{ 0x00000000, 0x00, 0x00, 0x00, 0x00, 0, 0, 0, 0 },
		{ 0x00000000, 0x00, 0x00, 0x00, 0x00, 0, 0, 0, 0 }
	}
};

/* Pointers to buffers outside the overlay image (RAM addresses of DS). Retail addresses them with immediates and holds no variable,
 * so they follow the last initialised table to keep the retail data addresses. */
/* DS 0x80132420 (Title_bg_work_buf) */
ULONG *Title_bg_work_buf = (ULONG *)0x80132420;
/* DS 0x8018d270 (Init_tbl_buf) */
UCHAR *Init_tbl_buf = (UCHAR *)0x8018d270;

/* Start the game from the title: Task_chain replaces this task with Game_loop. */
/* DS 0x80191e3c (Title_main_game) */
/* STRICT */
VOID Title_main_game(VOID)
{
	Task_chain(Game_loop);
}

/* DS 0x80191e64 (Title_main_wait) */
/* STRICT */
VOID Title_main_wait(VOID)
{
	ULONG fade_sts;
	register TITLE_WORK *ti = &Ti;
	register USHORT *pTrg;

	ti->Kido += ti->Add;
	Fade_set(0x200, 0, 7, 1);
	Fade_adjust(0, (LONG)ti->Kido, 0, (RECT *)0x0);
	fade_sts = Fade_status(0);
	if (fade_sts != 0) {
		ti->Add = 0;
		ti->Kido = -1;
	}
	pTrg = &G.Padd1_trg;
	if ((*pTrg & 0x9ff) == 0) {
		fade_sts = Fade_status(0);
		if (fade_sts == 0) goto fade_busy;
		if ((*pTrg & 0x9ff) != 0) goto skip_fade;
	} else {
skip_fade:
		Ti.Fade_val2 = 0x80;
		Ti.Fade_val = 0x80;
		Ti.Fade_add = 0;
		if ((*pTrg & 0x9ff) != 0) {
			Snd_se_stad(0x4060000, (VECTOR *)0x0);
		}
	}
	ti->Add = -0x1000;
	ti->Timer = 0;
	ti->Sub_rtn0 = 1;
	ti->Sub_rtn1 = 0;
	ti->Sub_rtn2 = 0;
fade_busy:
	Moji_License();
}

/* DS 0x80191f94 (Title_bg_init) */
/* STRICT */
static VOID Title_bg_init(VOID)
{
	TITLE_WORK *ti = &Ti;

	switch (Ti.Sub_rtn1) {
	case 0:
		Bg_set_mode(0, 0);
		Ti.Tile_kido = 0x36;
		Ti.Bg_cnt = 0x16;
		Ti.Bg_y = 0;
		Ti.Sub_rtn1 = 1;
	case 1:
		ti->Sub_rtn0 = 1;
		ti->Sub_rtn1 = 0;
		break;
	case 2:
		Ti.Sub_rtn0 = 1;
		Ti.Sub_rtn1 = 0;
		break;
	}
	Title_moji_tile();
}

/* DS 0x80192058 (Title_main_select) */
/* STRICT */
VOID Title_main_select(VOID)
{
	ULONG fade_sts;
	ULONG Kido;

	Ti.Kido += Ti.Add;
	Fade_set(0x200, 0, 7, 1);
	Kido = (ULONG)Ti.Kido;
	Fade_adjust(0, Kido, 0, (RECT *)0x0);
	fade_sts = Fade_status(0);
	if (fade_sts != 0) {
		Ti.Add = 0;
		Ti.Kido = -1;
	}
	Ti.Timer++;
	if (Ti.Timer >= 0x708) {
		if (Ti.Timer == 0x708) {
			Ti.Add = 0x100;
			Ti.Kido = 0;
		} else {
			fade_sts = Fade_status(0);
			if (fade_sts != 0) {
				Fade_set(0x200, 0, 7, 1);
				Fade_adjust(0, 0x7fff, 0, (RECT *)0x0);
				G.System_flg |= SYS_DEMO_MODE;
				Cd_read(G.Dummy8[2] + PDEMO00_DAT, (ULONG *)&demo_tbl0, 0, (UCHAR *)"PDEM_DAT");
				G.Dummy8[2]++;
				if (2 < G.Dummy8[2]) {
					G.Dummy8[2] = 0;
				}
				Ti.Sub_rtn0 = 3;
			}
		}
		if ((G.Padd1_trg & 0x9ff) != 0) {
			Snd_se_stad(0x4050000, (VECTOR *)0x0);
			Ti.Timer = 0;
			Ti.Add = -0x1000;
			Ti.Sub_rtn2 = 0;
		}
	} else {
		if (G.Padd1_trg != 0) {
			Ti.Fade_val2 = 0x80;
			Ti.Fade_val = 0x80;
			Ti.Fade_add = 0;
			Ti.Timer = 0;
		}
		switch (Ti.Sub_rtn1) {
		case 0:
			Title_sel_menu();
			break;
		case 1:
			Title_sel_mode();
			break;
		case 2:
			Title_sel_sound();
			break;
		case 4:
			Title_game_mode_sel();
			break;
		case 3:
			Ti.Sub_rtn0 = Ti.Sel_mode + 2;
			if (Ti.Sub_rtn0 != 5) {
				Snd_se_stad(0x4000000, (VECTOR *)0x0);
				Fade_set(0x100, -0x800, 7, 1);
				while (fade_sts = Fade_status(0), fade_sts == 0) {
					Moji_Sel();
					Title_bg_disp();
					Task_sleep(1);
				}
				Fade_set(0x200, 0x80, 7, 1);
				Fade_adjust(0, 0x200, 0x101010, (RECT *)0x0);
				while (fade_sts = Fade_status(0), fade_sts == 0) {
					Moji_Sel();
					Title_bg_disp();
					Task_sleep(1);
				}
			} else {
				Snd_se_stad(0x4060000, (VECTOR *)0x0);
				Fade_set(0x200, 0x1800, 7, 1);
				Fade_adjust(0, 0x200, 0x101010, (RECT *)0x0);
				while (1) {
					fade_sts = Fade_status(0);
					if (fade_sts != 0) break;
					Title_bg_disp();
					Moji_Sel();
					Task_sleep(1);
				}
			}
			Fade_set(0x200, 0, 7, 1);
			Fade_adjust(0, 0x7fff, 0xffffff, (RECT *)0x0);
			Task_sleep(1);
			break;
		}
	}
	Moji_License();
}

/* DS 0x80192410 (Moji_Sel) */
/* STRICT */
VOID Moji_Sel(VOID)
{
	ULONG Mode;

	Moji_License();
	if (((G.System_flg & SYS_ARRANGE) != 0) || ((G.System_flg & 0x840) == 0x840)) {
		Moji_Game_mode((ULONG)Ti.Cur);
		Moji_SelectMode(2, 2, 0x21, 0);
	} else {
		if (Ti.Sel_mode == 1) {
			Moji_mode_disp((LONG)Ti.Cur);
			Moji_SelectMode(1, 1, 0x14, 0);
		} else {
			Mode = (ULONG)Ti.Cur;
			Moji_SelectMode(Mode, Mode, 0, 0);
		}
	}
}

/* DS 0x801924c8 (Title_sel_menu) */
/* STRICT */
VOID Title_sel_menu(VOID)
{
	TITLE_WORK *ti = &Ti;

	switch (Ti.Sub_rtn2) {
	case 0:
		Ti.Disp_add = 2;
		Ti.Moji_move_cnt = 0;
		Ti.Disp_cnt = 0;
		Ti.Sub_rtn2 = 1;
	case 1:
		break;
	default:
		return;
	}
	if ((int)G.System_flg < 0) {
		if (((G.Padd1 & 0x4000) != 0) && (ti->Cur < 3)) {
			ti->Cur++;
			Snd_se_stad(0x4040000, (VECTOR *)0x0);
		}
		if (((G.Padd1 & 0x1000) != 0) && (ti->Cur != 0)) {
			ti->Cur--;
			Snd_se_stad(0x4040000, (VECTOR *)0x0);
		}
	}
	Title_disp_flicker();
	Moji_SelectMode((ULONG)ti->Cur, 0, 0, 0);
	if (((G.Key_trg & 0x1000) == 0) && ((G.Padd_trg & 0x800) == 0)) {
		return;
	}
	switch (ti->Cur) {
	case 0:
		ti->Sel_mode = 0;
		ti->Sub_rtn1 = 3;
		ti->Sub_rtn2 = 0;
		Pad_vib_set0(7, 0);
		Pad_vib_set1(9, 0xff, 0);
		Pad_vib_fade_set(4, 0xff, 0x3c, 10);
		break;
	case 1:
		Snd_se_stad(0x4060000, (VECTOR *)0x0);
		ti->Cur = 0;
		ti->Sub_rtn1 = 1;
		ti->Sub_rtn2 = 0;
		ti->Rookie_cnt = 0;
		break;
	case 2:
		Snd_se_stad(0x4060000, (VECTOR *)0x0);
		ti->Sel_mode = 2;
		ti->Cur = 0;
		ti->Sub_rtn1 = 4;
		ti->Sub_rtn2 = 0;
		ti->Rookie_cnt = 0;
		break;
	case 3:
		ti->Sel_mode = 3;
		ti->Sub_rtn1 = 3;
		ti->Sub_rtn2 = 0;
		break;
	default:
		break;
	}
}

/* DS 0x801926e0 (Title_sel_mode) */
/* STRICT */
VOID Title_sel_mode(VOID)
{
	static ULONG Sel_mode_flg;	/* DS 0x80196f90, function-local static (retail title.c:1211, "Flg") */
	static ULONG Rookie_flg_bak;	/* DS 0x80196f94, function-local static (retail title.c:1211, "Rookie_bak") */
	TITLE_WORK *ti = &Ti;

	switch (ti->Sub_rtn2) {
	case 0:
		ti->Moji_kido = 0x80;
		ti->Disp_add = 2;
		ti->Moji_move_cnt = 0;
		ti->Moji_kido2 = 0;
		ti->Disp_cnt = 0;
		Sel_mode_flg = 0;
		ti->Sub_rtn2 = 1;
		Rookie_flg_bak = ti->Rookie_flg;
	case 1:
		ti->Moji_kido -= 16;
		ti->Moji_kido2 += 16;
		if (++ti->Moji_move_cnt == 8) {
			ti->Moji_kido = 0;
			ti->Moji_kido2 = 0x80;
			ti->Sub_rtn2++;
		}
		break;
	case 2:
		if ((LONG)G.System_flg < 0) {
			if (((G.Padd1 & 0x4000) != 0) && (ti->Cur == 0)) {
				ti->Cur++;
				Snd_se_stad(0x4040000, (VECTOR *)0x0);
			}
			if (((G.Padd1 & 0x1000) != 0) && (ti->Cur != 0)) {
				ti->Cur--;
				Snd_se_stad(0x4040000, (VECTOR *)0x0);
			}
		}
		if (ti->Cur == 0) {
			if (((G.Padd1_trg & 0x8000) != 0) && (ti->Rookie_flg == 1)) {
				ti->Rookie_flg = 0;
				Snd_se_stad(0x4040000, (VECTOR *)0x0);
			}
			if (((G.Padd1_trg & 0x2000) != 0) && (ti->Rookie_flg == 0)) {
				ti->Rookie_flg = 1;
				Snd_se_stad(0x4040000, (VECTOR *)0x0);
			}
		}
		Title_disp_flicker();
		if ((G.Key_trg & 0x2000) != 0) {
			Snd_se_stad(0x4050000, (VECTOR *)0x0);
			ti->Sub_rtn2 = 3;
			ti->Rookie_flg = Rookie_flg_bak;
		}
		if (((G.Key_trg & 0x1000) != 0) || ((G.Padd_trg & 0x800) != 0)) {
			switch (ti->Cur) {
			case 0:
				G.System_flg |= SYS_NEW_GAME;
				if (ti->Rookie_flg == 1) {
					G.System_flg |= SYS_EASY_MODE;
				}
				ti->Sel_mode = 1;
				ti->Sub_rtn1 = 3;
				Pad_vib_set0(7, 0);
				Pad_vib_set1(9, 0xff, 0);
				Pad_vib_fade_set(4, 0xff, 0x3c, 10);
				break;
			case 1:
				Snd_se_stad(0x4050000, (VECTOR *)0x0);
				ti->Sub_rtn2 = 3;
				ti->Rookie_flg = 0;
				break;
			}
		}
		break;
	case 3:
		Sel_mode_flg = 1;
		ti->Disp_cnt = 0;
		ti->Moji_move_cnt--;
		ti->Moji_kido += 16;
		ti->Moji_kido2 -= 16;
		if (ti->Moji_move_cnt == 0) {
			ti->Moji_kido = 0x80;
			ti->Moji_kido2 = 0;
			ti->Cur = 1;
			ti->Sub_rtn1 = 0;
			ti->Sub_rtn2 = 0;
			ti->Sub_rtn3 = 0;
		}
		break;
	}
	Moji_mode_disp((LONG)ti->Cur);
	Moji_SelectMode(1, 1, 0x14, Sel_mode_flg);
}

/* DS 0x80192ac8 (Title_game_mode_sel) */
/* STRICT */
static VOID Title_game_mode_sel(VOID)
{
	static ULONG Game_mode_flg;	/* DS 0x80196f98, function-local static (retail title.c:1304, "Flg") */
	TITLE_WORK *ti = &Ti;

	switch (ti->Sub_rtn2) {
	case 0:
		ti->Moji_kido = 0x80;
		ti->Disp_add = 2;
		ti->Moji_move_cnt = 0;
		ti->Moji_kido2 = 0;
		ti->Disp_cnt = 0;
		Game_mode_flg = 0;
		ti->Sub_rtn2 = 1;
	case 1:
		ti->Moji_kido -= 16;
		ti->Moji_kido2 += 16;
		if (++ti->Moji_move_cnt == 8) {
			ti->Moji_kido = 0;
			ti->Moji_kido2 = 0x80;
			ti->Sub_rtn2++;
		}
		break;
	case 2:
		if ((LONG)G.System_flg < 0) {
			if (((G.Padd1 & 0x4000) != 0) && (ti->Cur == 0)) {
				ti->Cur++;
				Snd_se_stad(0x4040000, (VECTOR *)0x0);
			}
			if (((G.Padd1 & 0x1000) != 0) && (ti->Cur != 0)) {
				ti->Cur--;
				Snd_se_stad(0x4040000, (VECTOR *)0x0);
			}
		}
		Title_disp_flicker();
		if ((G.Key_trg & 0x2000) != 0) {
			Snd_se_stad(0x4050000, (VECTOR *)0x0);
			ti->Sub_rtn2 = 3;
		}
		if (((G.Key_trg & 0x1000) != 0) || ((G.Padd_trg & 0x800) != 0)) {
			if (ti->Cur == 0) {
				ti->Sel_mode = 1;
				ti->Sub_rtn1 = 3;
				G.System_flg |= SYS_ARRANGE | SYS_EASY_MODE;
				G.System_flg |= SYS_NEW_GAME;
				Pad_vib_set0(7, 0);
				Pad_vib_set1(9, 0xff, 0);
				Pad_vib_fade_set(4, 0xff, 0x3c, 10);
			} else {
				Snd_se_stad(0x4050000, (VECTOR *)0x0);
				ti->Sub_rtn2 = 3;
			}
		}
		break;
	case 3:
		Game_mode_flg = 1;
		ti->Disp_cnt = 0;
		ti->Moji_move_cnt--;
		ti->Moji_kido += 16;
		ti->Moji_kido2 -= 16;
		if (ti->Moji_move_cnt == 0) {
			ti->Moji_kido = 0x80;
			ti->Moji_kido2 = 0;
			ti->Cur = 2;
			ti->Sub_rtn1 = 0;
			ti->Sub_rtn2 = 0;
			ti->Sub_rtn3 = 0;
		}
		break;
	}
	Moji_Game_mode((ULONG)ti->Cur);
	Moji_SelectMode(2, 2, 0x21, Game_mode_flg);
}

/* DS 0x80192df8 (Title_sel_sound) */
/* STRICT */
VOID Title_sel_sound(VOID)
{
	static ULONG Sound_sel_flg;	/* DS 0x80196f9c, function-local static (retail title.c:1380, "Flg") */
	TITLE_WORK *ti = &Ti;

	switch (ti->Sub_rtn2) {
	case 0:
		ti->Moji_kido = 0x80;
		ti->Disp_add = 2;
		ti->Moji_move_cnt = 0;
		ti->Moji_kido2 = 0;
		ti->Disp_cnt = 0;
		Sound_sel_flg = 0;
		ti->Sub_rtn2 = 1;
	case 1:
		ti->Moji_kido -= 16;
		ti->Moji_kido2 += 16;
		if (++ti->Moji_move_cnt == 8) {
			ti->Moji_kido = 0;
			ti->Moji_kido2 = 0x80;
			ti->Sub_rtn2++;
		}
		break;
	case 2:
		if ((G.Padd1_trg & 0x4000) != 0) {
			if (ti->Cur == 0) {
				ti->Cur++;
				Snd_se_stad(0x4040000, (VECTOR *)0x0);
			}
		}
		if ((G.Padd1_trg & 0x1000) != 0) {
			if (ti->Cur != 0) {
				ti->Cur--;
				Snd_se_stad(0x4040000, (VECTOR *)0x0);
			}
		}
		if (ti->Cur == 0) {
			if (((G.Padd1_trg & 0x8000) != 0) && ((G.Sound_mode & 1) != 0)) {
				G.Sound_mode &= 0xfe;
				Snd_se_stad(0x4040000, (VECTOR *)0x0);
			}
			if (((G.Padd1_trg & 0x2000) != 0) && ((G.Sound_mode & 1) == 0)) {
				G.Sound_mode |= 1;
				Snd_se_stad(0x4040000, (VECTOR *)0x0);
			}
		}
		Title_disp_flicker();
		if ((G.Key_trg & 0x2000) != 0) {
			Snd_se_stad(0x4050000, (VECTOR *)0x0);
			ti->Sub_rtn2 = 3;
			G.Sound_mode = ti->Stereo_bak;
		}
		if (((G.Key_trg & 0x1000) != 0) || ((G.Padd_trg & 0x800) != 0)) {
			Snd_sys_stereo(G.Sound_mode);
			if (ti->Cur == 0) {
				Snd_se_stad(0x4060000, (VECTOR *)0x0);
			} else {
				Snd_se_stad(0x4050000, (VECTOR *)0x0);
			}
			ti->Sub_rtn2 = 3;
		}
		break;
	case 3:
		Sound_sel_flg = 1;
		ti->Disp_cnt = 0;
		ti->Disp_add = 2;
		ti->Moji_move_cnt--;
		ti->Moji_kido += 16;
		ti->Moji_kido2 -= 16;
		if (ti->Moji_move_cnt == 0) {
			ti->Moji_kido = 0x80;
			ti->Moji_kido2 = 0;
			ti->Cur = 2;
			ti->Sub_rtn1 = 0;
			ti->Sub_rtn2 = 0;
		}
		break;
	}
	Moji_Sound((ULONG)ti->Cur);
	Moji_SelectMode(2, 2, 0x2f, Sound_sel_flg);
}

/* DS 0x8019315c (Title_main_load) */
/* STRICT */
VOID Title_main_load(VOID)
{
	ULONG sys_flg;
	ULONG new_flg;

	Main.Scrl_type = 0;
	G.System_flg |= SYS_CARD_LOAD;
	Task_lexecute(1, 1);
	Task_sleep(1);
	sys_flg = G.System_flg;
	Main.Scrl_type = 1;
	if ((sys_flg & SYS_CARD_LOAD) != 0) {
		new_flg = sys_flg & ~SYS_CARD_LOAD;
		G.System_flg = new_flg;
		if ((sys_flg & SYS_TIMER) != 0) {
			Ti.Main_rtn = 3;
		} else if ((new_flg & SYS_EX_BATTLE) != 0) {
			Ti.Main_rtn = 5;
		} else {
			Title_bg_reload();
			Ti.Main_rtn = 1;
		}
	} else {
		G.System_flg = sys_flg & ~SYS_NEW_GAME;
		Ti.Sub_rtn0 = 3;
	}
}

/* DS 0x80193250 (Title_main_option) */
/* STRICT */
VOID Title_main_option(VOID)
{
	/* DS keeps the address of G.System_flg in a register for both updates */
	ULONG *pFlg = &G.System_flg;

	*pFlg |= SYS_CONFIG;
	Task_lexecute(1, 4);
	Task_sleep(1);
	Main.Scrl_type = 1;
	*pFlg &= ~SYS_CONFIG;
	Title_bg_reload();
	Ti.Main_rtn = 1;
}

// --- Title_spy (spy/tofu overlay) ---

/* DS 0x801932d0 (Title_main_information) */
/* STRICT */
VOID Title_main_information(VOID)
{
}

/* DS 0x801932d8 (Title_spy_init) */
/* STRICT */
VOID Title_spy_init(VOID)
{
	TITLE_WORK *ti = &Ti;

	Main.Vloop = 0;
	if ((G.System_flg & SYS_TOFU_SURVIVOR) != 0) {
		Snd_sys_core_set(19, 0);
		/* Tex_tim_buf (DS 0x8011a000) addressed by constant */
		Cd_read(TOFULOGO_TIM, (ULONG *)0x8011a000, 0, (UCHAR *)"Toufu logo");
	} else {
		Snd_sys_core_set(18, 0);
		Cd_read(SPY_LOGO_TIM, (ULONG *)0x8011a000, 0, (UCHAR *)"Spy logo");
	}
	/* retail stores Ctpage (low byte 11) and Cclut (high byte 28) as one halfword */
	*(USHORT *)&G.Ctpage = 0x1c0b;
	Mapping_tim((ULONG *)0x8011a000);
	Main.Scrl_type = 1;
	Fade_set(0x203, 0, 7, 0);
	Fade_adjust(3, 0x7c00, 0, (RECT *)0x0);
	if ((G.System_flg & SYS_TOFU_SURVIVOR) != 0) {
		/* Bg_img_buf (DS 0x80198000) addressed by constant */
		Cd_read(TITLE_O2_TIM, (ULONG *)0x80198000, 0, (UCHAR *)"Title_o2");
	} else {
		Cd_read(TITLE_O_TIM, (ULONG *)0x80198000, 0, (UCHAR *)"Title_o");
	}
	Moji_set_work();
	ti->Disp_add = 2;
	ti->Bg_y = 0xf0;
	ti->Fade_val = 0;
	ti->Fade_add = 0;
	ti->Fade_val2 = 0;
	ti->Cur = 0;
	ti->Add = 0;
	ti->Kido = 0;
	ti->Disp_cnt = 0;
	ti->Sub_rtn0 = 0;
	ti->Sub_rtn1 = 0;
	ti->Sub_rtn2 = 0;
	ti->Sub_rtn3 = 0;
	ti->Moji_kido = 0;
	ti->Moji_kido2 = 0;
	ti->Tile_kido = 0;
	ti->Bg_cnt = -1;
	ti->Main_rtn++;
	Bg_set_mode(0, 0);
	Fade_off(0);
}

/* DS 0x80193480 (Title_spy_main) */
/* STRICT */
VOID Title_spy_main(VOID)
{
	(*(VOID (*)(VOID))Title_spy_tbl[Ti.Sub_rtn0])();
}

/* DS 0x801934bc (Spy_sub0) */
/* STRICT */
static VOID Spy_sub0(VOID)
{
	TITLE_WORK *ti = &Ti;

	Fade_adjust(3, 0x7c00, 0, (RECT *)0x0);
	switch (ti->Sub_rtn1) {
	case 0:
		ti->Moji_kido += 2;
		Title_logo_disp(0, ti->Moji_kido, 1);
		if (ti->Moji_kido >= 0x80) {
			ti->Moji_kido = 0x80;
			ti->Sub_rtn1++;
		}
		break;
	case 1:
		ti->Moji_kido2++;
		Title_logo_disp(ti->Moji_kido2, 0x80, 1);
		if (ti->Moji_kido2 >= 0x80) {
			ti->Moji_kido2 = 0x80;
			ti->Add = -0x100;
			ti->Kido = 0x5a00;
			ti->Sub_rtn1++;
		}
		break;
	case 2:
		Title_logo_disp(0x80, 0x80, 1);
		ti->Kido += ti->Add;
		Fade_adjust(3, ti->Kido, 0, (RECT *)0x0);
		if (Fade_status(3) != 0) {
			Snd_se_stad(0x4060000, (VECTOR *)0x0);
			ti->Kido = -1;
			ti->Add = 0;
			ti->Sub_rtn0 = 1;
		}
		break;
	}
	if ((G.Padd1_trg & 0x9ff) != 0) {
		Snd_se_stad(0x4060000, (VECTOR *)0x0);
		ti->Add = -0x1000;
		ti->Sub_rtn0++;
		if (ti->Kido == 0) {
			ti->Kido = 0x5a00;
		}
	}
}

/* DS 0x801936bc (Spy_sel) */
/* STRICT */
static VOID Spy_sel(VOID)
{
	TITLE_WORK *ti = &Ti;

	ti->Kido += ti->Add;
	Fade_adjust(3, ti->Kido, 0, (RECT *)0x0);
	if (Fade_status(3) != 0) {
		ti->Add = 0;
		ti->Kido = -1;
	}
	if (((G.Key_trg & 0x1000) != 0) || ((G.Padd_trg & 0x800) != 0)) {
		if (Fade_status(3) != 0) {
			if (ti->Cur == 0) {
				ti->Main_rtn = 2;
				ti->Sub_rtn0 = 3;
				G.System_flg |= SYS_NEW_GAME;
				if ((G.System_flg & SYS_TOFU_SURVIVOR) != 0) {
					Pad_vib_set0(7, 0);
					Pad_vib_set1(9, 0xff, 0);
					Pad_vib_fade_set(4, 0xff, 0x3c, 10);
					Pad_vib_set1(0x14, 0x78, 0x1e);
					Pad_vib_fade_set(0x10, 0x78, 0x32, 0x32);
				} else {
					Pad_vib_set0(7, 0);
					Pad_vib_set1(9, 0xff, 0);
					Pad_vib_fade_set(4, 0xff, 0x3c, 10);
				}
				Snd_se_stad(0x4000000, (VECTOR *)0x0);
				Fade_set(0x100, -0x800, 7, 1);
				while (Fade_status(0) == 0) {
					Title_logo_disp(0x80, 0x80, 0);
					Moji_spy_disp();
					Task_sleep(1);
				}
				Fade_set(0x200, 0x80, 7, 1);
			} else {
				ti->Main_rtn = 1;
				Snd_se_stad(0x4050000, (VECTOR *)0x0);
				G.System_flg &= ~SYS_TIMER;
				G.System_flg &= ~SYS_TOFU_SURVIVOR;
				Fade_set(0x200, 0x1800, 7, 1);
			}
			Fade_adjust(0, 0x200, 0x101010, (RECT *)0x0);
			while (Fade_status(0) == 0) {
				Title_logo_disp(0x80, 0x80, 0);
				Moji_spy_disp();
				Task_sleep(1);
			}
			Fade_set(0x200, 0, 7, 1);
			Fade_adjust(0, 0x7fff, 0xffffff, (RECT *)0x0);
			Task_sleep(1);
			if (ti->Cur != 0) {
				Snd_sys_core_set(17, 0);
			}
			Title_bg_reload();
			return;
		}
		ti->Add = -0x1000;
	}
	Title_disp_flicker();
	if (((G.Padd1_trg & 0x1000) != 0) && (ti->Cur == 1)) {
		Snd_se_stad(0x4040000, (VECTOR *)0x0);
		ti->Cur = 0;
	}
	if (((G.Padd1_trg & 0x4000) != 0) && (ti->Cur == 0)) {
		Snd_se_stad(0x4040000, (VECTOR *)0x0);
		ti->Cur = 1;
	}
	ti->Moji_kido += 16;
	if (ti->Moji_kido >= 0x80) {
		ti->Moji_kido = 0x80;
	}
	ti->Moji_kido2 += 16;
	if (ti->Moji_kido2 >= 0x80) {
		ti->Moji_kido2 = 0x80;
	}
	Title_logo_disp(ti->Moji_kido2, ti->Moji_kido, 1);
	Moji_spy_disp();
}

/* DS 0x80193a7c (Title_information) */
/* STRICT */
static VOID Title_information(VOID)
{
	ULONG fade_sts;
	LONG i;
	LONG j;
	LONG state;
	LONG choice;
	LONG move_cnt;
	LONG ofs_x;
	LONG side;

	Task_suspend(0);
	Fade_set(0x200, 0x555, 7, 0);
	Fade_adjust(0, 0, 0, (RECT *)0x0);
	while (1) {
		fade_sts = Fade_status(0);
		if (fade_sts != 0) break;
		Task_sleep(1);
	}
	for (i = 0; i < 2; i++) {
		for (j = 0; j < 2; j++) {
			USHORT tpage;
			SetTile(&Info_tile[i][j]);
			SetSemiTrans(&Info_tile[i][j], 1);
			tpage = GetTPage(1, 2, 0x200, 0);
			SetDrawMode(&Frame_d[i][j], 0, 0, (ULONG)tpage, (RECT *)0x0);
		}
	}
	/* DS repeats the setup below with a backward jump, not a loop; move_cnt is first assigned in state 1. */
Title_info_restart:
	{
		Fade_set(0x200, -0x554, 7, 0);
		Fade_adjust(0, 0, 0, (RECT *)0x0);
		side = 0;
		ofs_x = 0;
		state = 0;
		choice = 0;
		while (1) {
			switch (state) {
			case 0:
				fade_sts = Fade_status(0);
				if (fade_sts != 0) {
					state = 1;
				}
				break;
			case 1:
				move_cnt = 8;
				if ((side == 0) && ((G.Padd1_trg & 0x2000) != 0)) {
					Snd_se_stad(0x4040000, (VECTOR *)0x0);
					state = 2;
				}
				if ((side == 1) && ((G.Padd1_trg & 0x8000) != 0)) {
					Snd_se_stad(0x4040000, (VECTOR *)0x0);
					state = 3;
				}
				if (((G.Key_trg & 0x1000) != 0) || ((G.Padd_trg & 0x800) != 0)) {
					if (side == 0) {
						Snd_se_stad(0x4060000, (VECTOR *)0x0);
						choice = 1;
					} else {
						Snd_se_stad(0x4060000, (VECTOR *)0x0);
						choice = 2;
					}
					state = 4;
				}
				if ((G.Key_trg & 0x2000) != 0) {
					Snd_se_stad(0x4050000, (VECTOR *)0x0);
					Ti.Main_rtn = 1;
					state = 4;
				}
				break;
			case 2:
				side = 1;
				ofs_x = 0x94 - (0x94 * move_cnt * move_cnt * move_cnt * move_cnt) / 0x1000;
				move_cnt--;
				if (move_cnt < 0) {
					state = 0;
				}
				break;
			case 3:
				side = 0;
				ofs_x = (0x94 * move_cnt * move_cnt * move_cnt * move_cnt) / 0x1000;
				move_cnt--;
				if (move_cnt < 0) {
					state = 0;
				}
				break;
			case 4:
				Fade_set(0x200, 0x555, 7, 0);
				Fade_adjust(0, 0, 0, (RECT *)0x0);
				state = 5;
				/* fall through */
			case 5:
				fade_sts = Fade_status(0);
				if (fade_sts != 0) {
					Bg_set_mode(2, 0);
					switch (choice) {
					case 1:
						state = 6;
						Init_movie_work(5);
						break;
					case 2:
						G.System_flg |= SYS_TIMER;
						/* fall through */
					case 0:
						Task_signal(0);
						Task_exit();
						break;
					}
				}
				break;
			case 6:
				while ((G.System_flg & SYS_STR_MOVIE) != 0) {
					Task_sleep(1);
				}
				Bg_set_mode(0, 0);
				Fade_adjust(0, 0x7fff, 0xffffff, (RECT *)0x0);
				goto Title_info_restart;
			}
			Info_tile[G.Cbuf_id][0].w = ofs_x + 0x14;
			Info_tile[G.Cbuf_id][1].x0 = ofs_x + 0x98;
			Info_tile[G.Cbuf_id][1].w = 0xa8 - ofs_x;
			for (i = 0; i < 2; i++) {
				AddPrim(G.pOt1 + 1, &Info_tile[G.Cbuf_id][i]);
				AddPrim(G.pOt1 + 1, &Frame_d[G.Cbuf_id][i]);
			}
			Task_sleep(1);
		}
	}
}

/* DS 0x80193fb4 (Init_tbl_load) */
/* CODEGEN: Same Cd_read and memcpy16 calls, arguments, global stores and table offset as DS; the table base and string pointer are materialised in other registers and at other points. */
VOID Init_tbl_load(VOID)
{
	G.pFree_work = (UCHAR *)0x8011a000 /* DS 0x8011a000 (Tex_tim_buf) */;
	Cd_read(INIT_TBL_DAT, (ULONG *)0x8018d270 /* DS 0x8018d270 (Init_tbl_buf) */, 0, (UCHAR *)"Init tbl");
	memcpy16((ULONG *)&G.SaveData, (ULONG *)((UCHAR *)0x8018d270 /* DS 0x8018d270 (Init_tbl_buf) */ + (ULONG)G.Dummy8[1] * 0x798), 0x798);
}

/* DS 0x80194040 (Moji_set_work) */
/* STRICT */
VOID Moji_set_work(VOID)
{
	register ULONG i;
	register ULONG j;
	USHORT tpage;
	SPRT *p;
	TITLE_PRIM *pp;
	DR_MODE *dr;

	for (j = 0; j < 2; j++) {
		for (i = 0; i < 0x3e; i++) {
			pp = &Title_prim[i];
			p = &pp->Spr[j];
			dr = &pp->Dr[j];
			*(UINT *)&p->r0 = 0x808080;	/* r0, g0, b0 = 0x80, code = 0 (DS: one sw at +4) */
			p->x0 = Moji_work_tbl[i].x;
			p->y0 = Moji_work_tbl[i].y;
			p->w  = Moji_work_tbl[i].w;
			p->h  = Moji_work_tbl[i].h;
			p->u0 = Moji_work_tbl[i].u;
			p->v0 = Moji_work_tbl[i].v;
			p->clut = (Moji_work_tbl[i].clut_y + 0x1e0) * 0x40;
			SetSprt(p);
			SetSemiTrans(p, (ULONG)Moji_work_tbl[i].flag);
			tpage = GetTPage(1, (ULONG)Moji_work_tbl[i].rate, (ULONG)Moji_work_tbl[i].clut_x << 6, 0);
			SetDrawMode(dr, 0, 0, (ULONG)tpage, (RECT *)0x0);
		}
	}
	if ((G.System_flg & SYS_TOFU_SURVIVOR) != 0) {
		TITLE_PRIM *pt = Title_prim;
		pt[34].Spr[0].x0 += 0x10;
		pt[34].Spr[0].y0 = pt[34].Spr[0].y0 + -4;
		pt[34].Spr[1].x0 += 0x10;
		pt[34].Spr[1].y0 = pt[34].Spr[1].y0 + -4;
	}
}

/* Draws the four menu rows of two sprites each. Mode is the highlighted row, No the row that slides, Dis the slide distance scaled by the fourth power of move_pos, and Flg selects which way move_pos counts. */
/* DS 0x80194240 (Moji_SelectMode) */
/* STRICT */
VOID Moji_SelectMode(ULONG Mode, ULONG No, ULONG Dis, ULONG Flg)
{
	ULONG row_idx;
	ULONG col_idx;
	ULONG move_pos;
	UCHAR kido_save;
	CHAR disp_col;
	SPRT *p;

	if (Flg != 0) {
		move_pos = Ti.Moji_move_cnt;
	} else {
		move_pos = 8 - Ti.Moji_move_cnt;
	}
	for (row_idx = 0; row_idx < 4; row_idx++) {
		for (col_idx = 0; col_idx < 2; col_idx++) {
			p = &Title_prim[row_idx * 2 + col_idx].Spr[G.Cbuf_id];
			p->y0 = Moji_work_tbl[row_idx * 2 + col_idx].y;
			p->b0 = 0x80;
			p->g0 = 0x80;
			p->r0 = 0x80;
			if (Ti.Moji_move_cnt != 0) {
				if (row_idx == No) {
					if (Flg != 0) {
						p->y0 -= Dis * move_pos * move_pos * move_pos * move_pos >> 0xc;
					} else {
						p->y0 -= Dis - (Dis * move_pos * move_pos * move_pos * move_pos >> 0xc);
					}
				} else {
					kido_save = Ti.Moji_kido;
					p->b0 = kido_save;
					p->g0 = kido_save;
					p->r0 = kido_save;
				}
			}
			/* DS tests the column against 0 in front of the highlight stores and builds the same cell in both arms */
			if (row_idx == Mode) {
				if (Ti.Moji_move_cnt == 8) {
					if (col_idx == 0) {
						Title_prim[row_idx * 2 + col_idx].Spr[G.Cbuf_id].clut = 0x7f80;
					} else {
						Title_prim[row_idx * 2 + col_idx].Spr[G.Cbuf_id].clut = 0x7f80;
					}
				} else {
					if (col_idx == 0) {
						Title_prim[row_idx * 2 + col_idx].Spr[G.Cbuf_id].clut = 0x7f80;
					} else {
						Title_prim[row_idx * 2 + col_idx].Spr[G.Cbuf_id].clut = 0x7f80;
					}
					disp_col = Ti.Disp_cnt + 0x80;
					p->b0 = disp_col;
					p->g0 = disp_col;
					p->r0 = disp_col;
				}
			} else {
				Title_prim[row_idx * 2 + col_idx].Spr[G.Cbuf_id].clut = 0x7f8c;
			}
			AddPrim(G.pOt1 + 1, p);
			AddPrim(G.pOt1 + 1, (VOID *)&Title_prim[row_idx * 2 + col_idx].Dr[G.Cbuf_id]);
		}
	}
}

/* DS 0x80194568 (Moji_mode_disp) */
/* STRICT */
static VOID Moji_mode_disp(LONG Mode)
{
	register ULONG i;
	register ULONG j;
	register LONG k;
	register SPRT *pSp;
	UCHAR kido;
	CHAR disp_col;
	LONG cell;
	LONG ofs;

	for (i = 0; i < 3; i++) {
		for (j = 0; j < 2; j++) {
			cell = j + 8;
			pSp = &Title_prim[i * 2 + cell].Spr[G.Cbuf_id];
			kido = Ti.Moji_kido2;
			pSp->b0 = kido;
			pSp->g0 = kido;
			pSp->r0 = kido;
		}
	}
	/* DS tests the column against 0 in front of the highlight stores and builds the same cell expression in both arms (the taken arm is simplified to j = 0). Row is only set for Mode 0 and 1, as in DS. */
	for (j = 0; j < 2; j++) {
		switch (Mode) {
		case 0:
			if (Ti.Rookie_flg == 1) {
				Title_prim[j + 8].Spr[G.Cbuf_id].clut = 0x7f8c;
				if (j == 0) {
					Title_prim[j + 10].Spr[G.Cbuf_id].clut = 0x7f80;
				} else {
					Title_prim[j + 10].Spr[G.Cbuf_id].clut = 0x7f80;
				}
				k = 1;
			} else {
				Title_prim[j + 10].Spr[G.Cbuf_id].clut = 0x7f8c;
				if (j == 0) {
					Title_prim[j + 8].Spr[G.Cbuf_id].clut = 0x7f80;
				} else {
					Title_prim[j + 8].Spr[G.Cbuf_id].clut = 0x7f80;
				}
				k = 0;
			}
			Title_prim[j + 12].Spr[G.Cbuf_id].clut = 0x7f8c;
			break;
		case 1:
			Title_prim[j + 8].Spr[G.Cbuf_id].clut = 0x7f8c;
			Title_prim[j + 10].Spr[G.Cbuf_id].clut = 0x7f8c;
			if (j == 0) {
				Title_prim[j + 12].Spr[G.Cbuf_id].clut = 0x7f80;
			} else {
				Title_prim[j + 12].Spr[G.Cbuf_id].clut = 0x7f8c;
			}
			k = 2;
			break;
		}
	}
	pSp = &Title_prim[k * 2 + 8].Spr[G.Cbuf_id];
	disp_col = Ti.Moji_kido2 + Ti.Disp_cnt;
	pSp->b0 = disp_col;
	pSp->g0 = disp_col;
	pSp->r0 = disp_col;
	for (i = 0; i < 3; i++) {
		for (j = 0, ofs = i * 2; j < 2; j++) {
			LONG c3 = j + 8;

			AddPrim(G.pOt1 + 1, (VOID *)&Title_prim[ofs + c3].Spr[G.Cbuf_id]);
			AddPrim(G.pOt1 + 1, (VOID *)&Title_prim[ofs + c3].Dr[G.Cbuf_id]);
		}
	}
}

/* DS 0x80194910 (Moji_Game_mode) */
/* STRICT */
VOID Moji_Game_mode(register ULONG Mode)
{
	register ULONG i;
	register ULONG j;
	register ULONG k;
	register SPRT *pSp;
	UCHAR kido;
	CHAR disp_col;
	LONG cell;
	LONG ofs;

	for (i = 0; i < 2; i++) {
		for (j = 0; j < 2; j++) {
			cell = j + 14;
			pSp = &Title_prim[i * 2 + cell].Spr[G.Cbuf_id];
			kido = Ti.Moji_kido2;
			pSp->b0 = kido;
			pSp->g0 = kido;
			pSp->r0 = kido;
		}
	}
	/* DS tests the column against 0 in front of the highlight stores and builds the same cell expression in both arms (the taken arm is simplified to j = 0). Row is only set for Mode 0 and 1, as in DS. */
	for (j = 0; j < 2; j++) {
		switch (Mode) {
		case 0:
			if (j == 0) {
				Title_prim[j + 14].Spr[G.Cbuf_id].clut = 0x7f80;
			} else {
				Title_prim[j + 14].Spr[G.Cbuf_id].clut = 0x7f80;
			}
			k = 0;
			Title_prim[j + 16].Spr[G.Cbuf_id].clut = 0x7f8c;
			break;
		case 1:
			Title_prim[j + 14].Spr[G.Cbuf_id].clut = 0x7f8c;
			if (j == 0) {
				Title_prim[j + 16].Spr[G.Cbuf_id].clut = 0x7f80;
			} else {
				Title_prim[j + 14].Spr[G.Cbuf_id].clut = 0x7f80;
			}
			k = 1;
			break;
		}
	}
	pSp = &Title_prim[k * 2 + 14].Spr[G.Cbuf_id];
	disp_col = Ti.Moji_kido2 + Ti.Disp_cnt;
	pSp->b0 = disp_col;
	pSp->g0 = disp_col;
	pSp->r0 = disp_col;
	for (i = 0; i < 2; i++) {
		for (j = 0, ofs = i * 2; j < 2; j++) {
			LONG c3 = j + 14;

			AddPrim(G.pOt1 + 1, (VOID *)&Title_prim[ofs + c3].Spr[G.Cbuf_id]);
			AddPrim(G.pOt1 + 1, (VOID *)&Title_prim[ofs + c3].Dr[G.Cbuf_id]);
		}
	}
}

/* DS 0x80194bd0 (Moji_Sound) */
/* STRICT */
VOID Moji_Sound(register ULONG Mode)
{
	register ULONG i;
	register ULONG j;
	register ULONG k;
	register SPRT *pSp;
	UCHAR kido;
	CHAR disp_col;
	LONG cell;
	LONG ofs;

	for (i = 0; i < 3; i++) {
		for (j = 0; j < 2; j++) {
			cell = j + 18;
			pSp = &Title_prim[i * 2 + cell].Spr[G.Cbuf_id];
			kido = Ti.Moji_kido2;
			pSp->b0 = kido;
			pSp->g0 = kido;
			pSp->r0 = kido;
		}
	}
	/* DS tests the column against 0 in front of the highlight stores and builds the same cell expression in both arms (the taken arm is simplified to j = 0). */
	for (j = 0; j < 2; j++) {
		if (Mode == 0) {
			if ((G.Sound_mode & 1) != 0) {
				Title_prim[j + 18].Spr[G.Cbuf_id].clut = 0x7f8c;
				if (j == 0) {
					Title_prim[j + 20].Spr[G.Cbuf_id].clut = 0x7f80;
				} else {
					Title_prim[j + 20].Spr[G.Cbuf_id].clut = 0x7f80;
				}
				k = 1;
			} else {
				if (j == 0) {
					Title_prim[j + 18].Spr[G.Cbuf_id].clut = 0x7f80;
				} else {
					Title_prim[j + 18].Spr[G.Cbuf_id].clut = 0x7f80;
				}
				k = 0;
				Title_prim[j + 20].Spr[G.Cbuf_id].clut = 0x7f8c;
			}
			Title_prim[j + 22].Spr[G.Cbuf_id].clut = 0x7f8c;
		} else {
			Title_prim[j + 18].Spr[G.Cbuf_id].clut = 0x7f8c;
			Title_prim[j + 20].Spr[G.Cbuf_id].clut = 0x7f8c;
			if (j == 0) {
				Title_prim[j + 22].Spr[G.Cbuf_id].clut = 0x7f80;
			} else {
				Title_prim[j + 22].Spr[G.Cbuf_id].clut = 0x7f8c;
			}
			k = 2;
		}
	}
	pSp = &Title_prim[k * 2 + 18].Spr[G.Cbuf_id];
	disp_col = Ti.Moji_kido2 + Ti.Disp_cnt;
	pSp->b0 = disp_col;
	pSp->g0 = disp_col;
	pSp->r0 = disp_col;
	for (i = 0; i < 3; i++) {
		for (j = 0, ofs = i * 2; j < 2; j++) {
			LONG c3 = j + 18;

			AddPrim(G.pOt1 + 1, (VOID *)&Title_prim[ofs + c3].Spr[G.Cbuf_id]);
			AddPrim(G.pOt1 + 1, (VOID *)&Title_prim[ofs + c3].Dr[G.Cbuf_id]);
		}
	}
}

/* DS 0x80194f6c (Moji_spy_disp) */
/* CODEGEN: Same loop bodies, AddPrim and SetDrawMode calls and byte stores as DS; DS counts its inner loop from 25 to 26 where ours counts 0 to 1 and adds 25, and the counter updates sit at other points. */
static VOID Moji_spy_disp(VOID)
{
	register ULONG i;
	register ULONG j;
	register SPRT *pSp;
	CHAR disp_col;
	LONG cell;

	/* DS keeps this empty double loop */
	for (i = 0; i < 2; i++) {
		for (j = 0; j < 2; j++) {
		}
	}

	for (i = 0; i < 2; i++) {
		for (j = 0; j < 2; j++) {
			cell = j + 25;
			pSp = &Title_prim[i * 2 + cell].Spr[G.Cbuf_id];
			pSp->b0 = 0x80;
			pSp->g0 = 0x80;
			pSp->r0 = 0x80;
			/* DS tests the column against 0 and builds the same cell in both arms */
			if (i == Ti.Cur) {
				if (j == 0) {
					Title_prim[i * 2 + j + 25].Spr[G.Cbuf_id].clut = 0x7f80;
				} else {
					Title_prim[i * 2 + j + 25].Spr[G.Cbuf_id].clut = 0x7f80;
				}
				disp_col = Ti.Disp_cnt + 0x80;
				pSp->b0 = disp_col;
				pSp->g0 = disp_col;
				pSp->r0 = disp_col;
			} else {
				Title_prim[i * 2 + j + 25].Spr[G.Cbuf_id].clut = 0x7f8c;
			}
			AddPrim(G.pOt1 + 1, (VOID *)&Title_prim[i * 2 + cell].Spr[G.Cbuf_id]);
			AddPrim(G.pOt1 + 1, (VOID *)&Title_prim[i * 2 + cell].Dr[G.Cbuf_id]);
		}
	}
}

/* DS 0x80195160 (Title_logo_disp) */
/* STRICT */
static VOID Title_logo_disp(ULONG Kido_a, ULONG Kido_b, LONG Semi_trans)
{
	/* Queues the four logo sprite tiles Title_prim[30..33] (brightness Kido_a, semi-transparency Semi_trans)
	 * and the sprite Title_prim[34] (brightness Kido_b) of the current frame buffer, each with its DR_MODE packet. */
	SPRT *pPrim;
	ULONG cnt;

	cnt = 0;
	do {
		pPrim = &Title_prim[cnt + 30].Spr[G.Cbuf_id];
		pPrim->r0 = pPrim->g0 = pPrim->b0 = Kido_a;
		SetSemiTrans(pPrim, Semi_trans);
		AddPrim(G.pOt1 + 2, pPrim);
		AddPrim(G.pOt1 + 2, (VOID *)&Title_prim[cnt + 30].Dr[G.Cbuf_id]);
		cnt++;
	} while (cnt < 4);
	pPrim = &Title_prim[34].Spr[G.Cbuf_id];
	pPrim->r0 = pPrim->g0 = pPrim->b0 = Kido_b;
	AddPrim(G.pOt1 + 2, pPrim);
	AddPrim(G.pOt1 + 2, (VOID *)&Title_prim[34].Dr[G.Cbuf_id]);
}

// --- static display helpers ---

/* DS 0x801952d8 (Moji_License) */
/* STRICT */
VOID Moji_License(VOID)
{
	/* DS keeps the addresses of G.pOt1 and Ti.Prim in registers and reloads both values for each AddPrim */
	ULONG **ppOt = &G.pOt1;
	TITLE_PRIM **ppPrim = &Ti.Prim;

	AddPrim(*ppOt + 1, (VOID *)&(*ppPrim)[29].Spr[G.Cbuf_id]);
	AddPrim(*ppOt + 1, (VOID *)&(*ppPrim)[29].Dr[G.Cbuf_id]);
	Moji_Sample();
}


/* DS 0x80195370 (Moji_Sample) */
/* STRICT */
VOID Moji_Sample(VOID)
{
	/* DS keeps the addresses of G.pOt1 and Ti.Prim in registers and reloads both values for each AddPrim */
	ULONG **ppOt = &G.pOt1;
	TITLE_PRIM **ppPrim = &Ti.Prim;

	AddPrim(*ppOt + 1, (VOID *)&(*ppPrim)[24].Spr[G.Cbuf_id]);
	AddPrim(*ppOt + 1, (VOID *)&(*ppPrim)[24].Dr[G.Cbuf_id]);
}

/* DS 0x80195400 (Title_bg_disp) */
static VOID Title_bg_disp(VOID)
{
	/* Moves the three Title_prim tiles 35-37 up by 0x2e pixels (y0 = Ti.Bg_y + 0x4c, Bg_y 0 to -0x2e) while Ti.Bg_cnt counts
	 * down, then (Bg_cnt < 0 and Main.Fade[0].Kido < 1) steps the two fade levels
	 * Ti.Fade_val / Ti.Fade_val2 and queues the sprite pairs 38/39 and 40/41 with those
	 * brightness values. Retail reloads Title_prim and Cbuf_id from memory around every
	 * store and call, and keeps the prim buffer pointer in a register only for the
	 * brightness stores at the end, which tp and p38 reproduce. */
	TITLE_PRIM *tp;
	TITLE_PRIM *p38;
	SPRT *pSpr;
	UCHAR bright;
	LONG tmp_i;

	if (Ti.Tile_kido != 0) {
		Ti.Tile_kido = Ti.Tile_kido + -2;
	}
	if (-1 < Ti.Bg_cnt) {
		Ti.Bg_cnt--;
		tmp_i = Ti.Bg_cnt;
		Ti.Bg_y = (SHORT)((tmp_i * 0x2e * tmp_i) / 0x1e4) + -0x2e;
	}
	Title_prim[35].Spr[G.Cbuf_id].y0 = Ti.Bg_y + 0x4c;
	Title_prim[36].Spr[G.Cbuf_id].y0 = Ti.Bg_y + 0x4c;
	Title_prim[37].Spr[G.Cbuf_id].y0 = Ti.Bg_y + 0x4c;
	AddPrim(G.pOt0 + 3, (VOID *)&Title_prim[35].Spr[G.Cbuf_id]);
	AddPrim(G.pOt0 + 3, (VOID *)&Title_prim[35].Dr[G.Cbuf_id]);
	AddPrim(G.pOt0 + 3, (VOID *)&Title_prim[36].Spr[G.Cbuf_id]);
	AddPrim(G.pOt0 + 3, (VOID *)&Title_prim[36].Dr[G.Cbuf_id]);
	AddPrim(G.pOt0 + 3, (VOID *)&Title_prim[37].Spr[G.Cbuf_id]);
	AddPrim(G.pOt0 + 3, (VOID *)&Title_prim[37].Dr[G.Cbuf_id]);
	if ((Ti.Bg_cnt < 0) && (Main.Fade[0].Kido < 1)) {
		if (Ti.Fade_val < 0x100) {
			Ti.Fade_val += (USHORT)Ti.Fade_add;
			if (Ti.Fade_val2 < 0x80) {
				Ti.Fade_val2 += (USHORT)Ti.Fade_add;
			}
			if (Ti.Fade_val == 0x100) {
				Ti.Fade_val = 0xff;
				Ti.Fade_add = -4;
			}
		}
		if ((Ti.Fade_add < 0) && (Ti.Fade_val == 0x7f)) {
			Ti.Fade_add = 0;
			Ti.Fade_val = 0x80;
			Ti.Fade_val2 = 0x80;
		}
	}
	tp = Title_prim;
	p38 = tp + 38;
	if (0 < Ti.Fade_val) {
		bright = (UCHAR)Ti.Fade_val;
		pSpr = &p38->Spr[G.Cbuf_id];
		pSpr->b0 = bright; pSpr->g0 = bright; pSpr->r0 = bright;
		bright = (UCHAR)Ti.Fade_val;
		pSpr = &tp[39].Spr[G.Cbuf_id];
		pSpr->b0 = (UCHAR)Ti.Fade_val; pSpr->g0 = bright; pSpr->r0 = bright;
		AddPrim(G.pOt0 + 2, (VOID *)&Title_prim[38].Spr[G.Cbuf_id]);
		AddPrim(G.pOt0 + 2, (VOID *)&Title_prim[39].Spr[G.Cbuf_id]);
		AddPrim(G.pOt0 + 2, (VOID *)&Title_prim[38].Dr[G.Cbuf_id]);
	}
	if (0 < Ti.Fade_val2) {
		bright = (UCHAR)Ti.Fade_val2;
		pSpr = &tp[40].Spr[G.Cbuf_id];
		pSpr->b0 = bright; pSpr->g0 = bright; pSpr->r0 = bright;
		bright = (UCHAR)Ti.Fade_val2;
		pSpr = &tp[41].Spr[G.Cbuf_id];
		pSpr->b0 = (UCHAR)Ti.Fade_val2; pSpr->g0 = bright; pSpr->r0 = bright;
		AddPrim(G.pOt0 + 3, (VOID *)&Title_prim[40].Spr[G.Cbuf_id]);
		AddPrim(G.pOt0 + 3, (VOID *)&Title_prim[41].Spr[G.Cbuf_id]);
		AddPrim(G.pOt0 + 3, (VOID *)&Title_prim[40].Dr[G.Cbuf_id]);
	}
}

/* DS 0x80195940 (Title_moji_tile) */
/* STRICT */
static VOID Title_moji_tile(VOID)
{
	/* Sets the brightness of the two Moji_tile_tbl tiles of the current frame buffer ([Cbuf_id] and [Cbuf_id + 2]) and queues them, plus the DR_MODE
	 * packet of Ti.Moji0, when Ti.Tile_kido is positive. Retail reads Cbuf_id and pOt0 as absolute addresses at every use (lui + lbu / lw, no base
	 * register); the local G pointer reproduces that. */
	UCHAR bright;
	ULONG cbuf_idx;
	TILE *pTile0;
	TILE *pTile2;
	tagGLOBAL *pg;

	pg = &G;
	cbuf_idx = (ULONG)pg->Cbuf_id;
	pTile0 = Moji_tile_tbl + cbuf_idx;
	pTile2 = Moji_tile_tbl + cbuf_idx + 2;
	bright = (UCHAR)Ti.Tile_kido;
	pTile2->r0 = bright;
	pTile2->g0 = bright;
	pTile2->b0 = bright;
	pTile0->r0 = bright;
	pTile0->g0 = bright;
	pTile0->b0 = bright;
	if (0 < Ti.Tile_kido) {
		AddPrim(pg->pOt0 + 4, pTile0);
		AddPrim(pg->pOt0 + 4, pTile2);
		SetDrawMode((DR_MODE *)(&Ti.Moji0 + pg->Cbuf_id), 0, 0, 200, (RECT *)0x0);
		AddPrim(pg->pOt0 + 4, &Ti.Moji0 + pg->Cbuf_id);
	}
}

/* DS 0x80195a38 (Title_game_init) */
VOID Title_game_init(VOID)
{
	register tagGLOBAL *g;

	Game.Doordemo_flg = 3;
	Ex_demo_skip = 1;
	Main.Scrl_type = 0;
	Bg_set_mode(2, 0);
	Fade_off(0);
	g = &G;
	g->SaveData.Stereo = (g->SaveData.Stereo | G.Sound_mode) & 1;
	if ((int)G.Status_flg < 0) {
		G.Dummy8[1] = 2;
	} else {
		G.Dummy8[1] = 0;
	}
	if ((G.Status_flg & STAT_SCENARIO_B) != 0) {
		g->Dummy8[1]++;
	}
	if ((G.System_flg & SYS_TIMER) != 0) {
		g->Dummy8[1] = 4;
		G.Status_flg |= STAT_SPECIAL_RUN;
	}
	if ((G.System_flg & SYS_EX_BATTLE) != 0) {
		g->Dummy8[1] = 5;
	}
	if ((G.System_flg & (SYS_EX_BATTLE | SYS_NEW_GAME)) == (SYS_EX_BATTLE | SYS_NEW_GAME)) {
		Task_lexecute(1, 3);
	}
	Task_sleep(1);
	if ((G.System_flg & (SYS_EX_BATTLE | SYS_DEMO_MODE | SYS_TIMER)) == 0) {
		Task_lexecute(1, 5);
		Task_sleep(1);
	}
	if ((G.System_flg & SYS_NEW_GAME) != 0) {
		if ((G.System_flg & SYS_TIMER) != 0) {
			Mess_set(0xb40000, 0x4c02, (ULONG)&Open_msg_00[Open_msg_ptr[4]], 0);
		} else if ((G.System_flg & SYS_EX_BATTLE) == 0) {
			Mess_set(0xb40000, 0x4c02, (ULONG)&Open_msg_00[Open_msg_ptr[0]], 0);
		}
	} else {
		if ((G.System_flg & SYS_EX_BATTLE) != 0) {
			Mess_set(0xb40000, 0x4c02, (ULONG)&Open_msg_00[Open_msg_ptr[5]], 0);
		} else if ((G.System_flg & SYS_DEMO_MODE) != 0) {
			Mess_set(0xb40000, 0x4c02, (ULONG)&Open_msg_00[Open_msg_ptr[3]], 0);
		} else if ((ULONG)(g->SaveData.Save_area - 0xf) < 2) {
			if ((G.Status_flg & STAT_SCENARIO_B) == 0) {
				Mess_set(0xb40000, 0x4c02, (ULONG)&Open_msg_00[Open_msg_ptr[0]], 0);
			} else {
				Mess_set(0xb40000, 0x4c02, (ULONG)&Open_msg_00[Open_msg_ptr[1]], 0);
			}
		} else {
			Mess_set(0xb40000, 0x4c02, (ULONG)&Open_msg_00[Open_msg_ptr[2]], 0);
		}
	}
	if ((G.System_flg & SYS_NEW_GAME) != 0) {
		if ((G.System_flg & SYS_EASY_MODE) != 0) {
			G.Status_flg |= STAT_EASY_MODE;
		}
		Init_tbl_load();
		if ((G.System_flg & SYS_TIMER) != 0) {
			g->SaveData.Stage_no = 2;
			g->SaveData.Room_no = 4;
			g->SaveData.Cut_no = 3;
			g->Player.Pos_x = -0x1cff;
			g->Player.Pos_y = 0;
			g->Player.Pos_z = -0x5fac;
			g->Player.Cdir_y = 0x800;
			g->Player.nFloor = 0;
			if ((G.System_flg & SYS_TOFU_SURVIVOR) != 0) {
				g->Player.Id = 13;
				g->Player.Life = 400;
			} else {
				g->Player.Id = 12;
				g->Player.Life = 200;
			}
		} else if ((G.System_flg & SYS_EX_BATTLE) != 0) {
			g->SaveData.Player_life = (SHORT)*(Ex_battle_life + (ULONG)g->Player.Id);
			g->SaveData.Dummy[1] = (USHORT)g->ExData[1];
			g->SaveData.Sce_timer = Ti.Ex_cur + 1;
			Memcpy(g->SaveData.ExData3 + 8, g->ExData + 4, 0x3c);
			g->SaveData.Stage_no = 5;
			g->Font_type = 9;
			g->SaveData.Room_no = 0x12;
			g->SaveData.Cut_no = 1;
			g->Player.Pos_x = -0x450a;
			g->Player.Pos_z = -0x1ef3;
			g->Player.Cdir_y = -0x6ab;
			g->Player.Pos_y = 0;
			g->Player.nFloor = 0;
			g->Player.Life = 200;
			Sce_rnd_item_set();
		} else {
			if ((G.Status_flg & STAT_SCENARIO_B) == 0) {
				g->Player.Pos_x = 0x4972;
				g->Player.Pos_z = -0xc5c;
				g->SaveData.Stage_no = 0;
				g->SaveData.Room_no = 0;
				g->Player.Cdir_y = 0x800;
			} else {
				g->SaveData.Room_no = 4;
				g->Player.Pos_x = -0x4600;
				g->Player.Pos_z = -0x54da;
				g->SaveData.Stage_no = 0;
				g->Player.Cdir_y = 400;
			}
			g->SaveData.Cut_no = 0;
			g->Player.Pos_y = 0;
			g->Player.nFloor = 0;
			g->SaveData.Dummy[0] = 200;
			g->SaveData.Dummy1[1] = 0;
			g->Player.Id = 0;
			if ((int)G.Status_flg < 0) {
				g->Player.Id = 1;
			}
			g->SaveData.Pl_life = 200;
			g->Player.Life = 200;
		}
		g->Player.Poison_timer = 0;
		g->Player.Poison_down = 0;
		g->Player.Old_x = g->Player.Sca_old_x = (SHORT)g->Player.Pos_x;
		g->Player.Old_z = g->Player.Sca_old_x = (SHORT)g->Player.Pos_z;
		g->Player.Ground = (SHORT)g->Player.Pos_y;
		g->SaveData.Key_idx = Main.Key_idx;
		Status_init();
	} else {
		if ((G.System_flg & SYS_DEMO_MODE) != 0) {
			G.System_flg &= ~SYS_EASY_MODE;
			g->SaveData.Max_item_num = 8;
			G.Status_flg &= ~STAT_EASY_MODE;
			g->SaveData.Stage_no = (SHORT)demo_tbl0.Stage_no;
			g->SaveData.Room_no = (SHORT)demo_tbl0.Room_no;
			g->SaveData.Cut_no = (SHORT)demo_tbl0.Cut_no;
			g->SaveData.Equip_id = demo_tbl0.Equip_id;
			St.Equip_item_id = g->SaveData.Equip_id;
			g->SaveData.Equip_no = demo_tbl0.Equip_no;
			St.Equip_item_no = g->SaveData.Equip_no;
			g->Player.Id = demo_tbl0.Player_id;
			g->Player.Pos_x = (LONG)demo_tbl0.Pos_x;
			g->Player.Pos_y = (LONG)demo_tbl0.Pos_y;
			g->Player.Pos_z = (LONG)demo_tbl0.Pos_z;
			g->Player.Cdir_y = demo_tbl0.Cdir_y;
			/* floor number: DS divides the signed height by -0x708 (1800) */
			g->Player.nFloor = demo_tbl0.Pos_y / -0x708;
			Memcpy(g->SaveData.Item_work, demo_tbl0.Item_wk, 0x2c);
			g->SaveData.Pl_life = 200;
			g->Player.Life = g->SaveData.Pl_life;
			Main.Padoff_stop_flg[1][1] = 0;
			Key_idx_last_2 = g->SaveData.Key_idx;
			g->SaveData.Key_idx = demo_tbl0.Key_idx;
		} else {
			g->Player.Id = g->SaveData.Pl_id;
			g->Player.Pos_x = (LONG)g->SaveData.Pl_pos_x;
			g->Player.Pos_y = (LONG)g->SaveData.Pl_pos_y;
			g->Player.Pos_z = (LONG)g->SaveData.Pl_pos_z;
			g->Player.Cdir_y = g->SaveData.Dummy0;
			g->Player.Life = g->SaveData.Pl_life;
			/* floor number: DS divides the signed height by -0x708 (1800) */
			g->Player.nFloor = g->SaveData.Pl_pos_y / -0x708;
			if ((G.System_flg & SYS_EX_BATTLE) != 0) {
				g->Font_type = 9;
			}
		}
		g->SaveData.Room_no_old = 0xff;
	}
	Status_init_m();
	if ((g->Sound_mode & 0x20) != 0) {
		g->SaveData.Weapon_mugen |= 0xffffdf00;
	} else {
		g->SaveData.Weapon_mugen &= 0x2001;
	}
	/* DS calls Snd_sys_core_set inline at each arm (no shared core-type local, no label); a value
	 * outside 0..5, or an Ex battle life class outside 0..3, simply skips the call by falling
	 * through the switch to Snd_sys_init_sub2() below -- there is no default case either place */
	switch (g->Dummy8[1]) {
	case 0:
	case 1:
		Snd_sys_core_set(0, 4);
		break;
	case 2:
	case 3:
		Snd_sys_core_set(1, 4);
		break;
	case 4:
		if ((G.System_flg & SYS_TOFU_SURVIVOR) != 0) {
			Snd_sys_core_set(13, 4);
		} else {
			Snd_sys_core_set(12, 4);
		}
		break;
	case 5:
		switch (Ex_battle_life[g->Player.Id]) {
		case 0:
			Snd_sys_core_set(0, 4);
			break;
		case 1:
			Snd_sys_core_set(1, 4);
			break;
		case 2:
			Snd_sys_core_set(14, 4);
			break;
		case 3:
			Snd_sys_core_set(11, 4);
			break;
		}
		break;
	}
	Snd_sys_init_sub2();
	Esp_init_C();
	Em_move_tbl_set();
	Set_stage();
	g->pEnemy[0] = (ENEMY_WORK *)&g->Player;
	g->Player.Be_flg = 1;
	g->pFree_work = g->pFree_work_head;
	SetSpadStack();
	Player_set((ENEMY_WORK *)&g->Player);
	ResetSpadStack();
	Spl_set();
	Kage_work_init();
	Kage_work9_init();
	Sce_test_init();
	Set_room();
	while ((Moji.Mess_flg & 0x80) != 0) {
		Task_sleep(1);
	}
	G.System_flg |= SYS_IN_GAME;
	g->Game_time_offset = VSync(-1);
	Main.Vloop = 2;
	Bg_set_mode(0, 0);
	Main.Bg_chg_flg = 1;
	Cut_change((int)g->SaveData.Cut_no);
	Cut_check(1);
	Ex_demo_skip = 0;
}

/* DS 0x801963f4 (Title_disp_flicker) */
/* CODEGEN: Same byte add, compare and store as DS; DS sign-extends the byte before negating while ours negates the zero-extended byte, and sb keeps the same low byte, it compiles to 18 words where DS has 20. */
static VOID Title_disp_flicker(VOID)
{
	Ti.Disp_cnt += Ti.Disp_add;
	if ((Ti.Disp_cnt == 0) || (0x30 < Ti.Disp_cnt)) {
		Ti.Disp_add = -Ti.Disp_add;
	}
}
