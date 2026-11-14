/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\TITLE.C
 */
#include "DEF\TYPES.H"
#include "GAME.H"
#include "MAIN.H"
#include "CONFIG.H"
#include "SLD.H"
#include <LIBETC.H>
#include <LIBGPU.H>
#include <LIBGTE.H>
#include "TITLE.H"
#include "CD.H"
#include "EM_SET.H"
#include "EM_SUB.H"
#include "ESP.H"
#include "ESP_R.H"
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
#include "DEF\FILECODE.H"
#include "DEF\FLAG.H"
#include "SPL_TBL.H"
#include "DEF\CONTROLLER.H"

// memory card file header template ("SC", 3 icon frames, Shift-JIS title, CLUT, 3 icon bitmaps); no code of this overlay reads it
ULONG Card_head[128] =
{
    0x01134353, 0x43836F83, 0x51824983, 0x58836583,
    0x66836783, 0x5E835B81, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x4B5F0000, 0x267736FC, 0x012D0171, 0x7DE07000,
    0x58000000, 0x03C07800, 0x001E7BC0, 0x03DE781E,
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

// opening-message text/control-code data, indexed through Open_msg_ptr
UCHAR Open_msg_00[] =
{
    0xFA, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x30, 0x44, 0x41, 0x55, 0x00, 0x53, 0x41,
    0x4E, 0x41, 0x00, 0x4C, 0x3D, 0x4E, 0x50, 0x41, 0x40, 0x00, 0x3E, 0x55, 0xFC, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x3D, 0x4A, 0x00, 0x51, 0x4A, 0x41, 0x4F, 0x3F, 0x3D, 0x4C, 0x3D, 0x3E,
    0x48, 0x41, 0x00, 0x40, 0x41, 0x4F, 0x50, 0x45, 0x4A, 0x55, 0x01, 0xFA, 0x01, 0xFD, 0x73, 0xFA,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x30, 0x44, 0x45, 0x4F, 0x00, 0x45, 0x4F, 0x00, 0x46,
    0x51, 0x4F, 0x50, 0x00, 0x50, 0x44, 0x41, 0x00, 0x3E, 0x41, 0x43, 0x45, 0x4A, 0x4A, 0x45, 0x4A,
    0x43, 0xFC, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x4B, 0x42, 0x00, 0x50, 0x44, 0x41, 0x45, 0x4E,
    0x00, 0x53, 0x4B, 0x4E, 0x4F, 0x50, 0x00, 0x4A, 0x45, 0x43, 0x44, 0x50, 0x49, 0x3D, 0x4E, 0x41,
    0x01, 0xFA, 0x01, 0xFE, 0x73, 0xFA, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x1D, 0x50, 0x00, 0x50, 0x44, 0x41, 0x00, 0x4F, 0x3D, 0x49, 0x41, 0x00, 0x50, 0x45, 0x49,
    0x41, 0x18, 0xFC, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x3D, 0x50, 0x00,
    0x50, 0x44, 0x41, 0x00, 0x4F, 0x3D, 0x49, 0x41, 0x00, 0x4C, 0x48, 0x3D, 0x3F, 0x41, 0x01, 0xFA,
    0x01, 0xFD, 0x5A, 0xFA, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x35, 0x4B,
    0x51, 0x00, 0x44, 0x3D, 0x52, 0x41, 0x00, 0x50, 0x4B, 0x00, 0x4F, 0x51, 0x4E, 0x52, 0x45, 0x52,
    0x41, 0xFC, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x50, 0x44, 0x45, 0x4F, 0x00,
    0x4A, 0x45, 0x43, 0x44, 0x50, 0x49, 0x3D, 0x4E, 0x41, 0xFA, 0x01, 0xFD, 0x5A, 0xFA, 0x00, 0xFC,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x50, 0x4B, 0x00, 0x47, 0x4A, 0x4B, 0x53, 0x00,
    0x50, 0x44, 0x41, 0x00, 0x50, 0x4E, 0x51, 0x41, 0x00, 0x41, 0x4A, 0x40, 0x01, 0xFA, 0x01, 0xFE,
    0x32, 0xFA, 0x00, 0xFC, 0x00, 0x00, 0x00, 0x00, 0x35, 0x4B, 0x51, 0x00, 0x4B, 0x4A, 0x3F, 0x41,
    0x00, 0x3D, 0x43, 0x3D, 0x45, 0x4A, 0x00, 0x4F, 0x50, 0x41, 0x4C, 0x4C, 0x41, 0x40, 0x00, 0x45,
    0x4A, 0x50, 0x4B, 0xFA, 0x01, 0xFD, 0x3C, 0xFA, 0x00, 0xFC, 0x00, 0x00, 0x00, 0x00, 0x50, 0x44,
    0x41, 0x00, 0x53, 0x4B, 0x4E, 0x48, 0x40, 0x00, 0x4B, 0x42, 0x00, 0x4F, 0x51, 0x4E, 0x52, 0x45,
    0x52, 0x3D, 0x48, 0x00, 0x44, 0x4B, 0x4E, 0x4E, 0x4B, 0x4E, 0x01, 0xFA, 0x01, 0xFD, 0x3C, 0xFA,
    0x00, 0xFC, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x23, 0x4B, 0x4B, 0x40, 0x00, 0x48, 0x51, 0x3F, 0x47, 0x01, 0x01, 0x01, 0xFA, 0x01, 0xFE, 0x23,
    0xFA, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x22, 0x45, 0x43,
    0x44, 0x50, 0x45, 0x4A, 0x43, 0x00, 0x42, 0x4B, 0x41, 0x4F, 0x00, 0x45, 0x4F, 0xFC, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x4A, 0x4B, 0x50, 0x00, 0x50, 0x44, 0x41,
    0x00, 0x4B, 0x4A, 0x48, 0x55, 0x00, 0x53, 0x3D, 0x55, 0xFA, 0x01, 0xFD, 0x73, 0xFA, 0x00, 0xFC,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x50, 0x4B, 0x00, 0x4F, 0x51, 0x4E, 0x52, 0x45,
    0x52, 0x41, 0x00, 0x50, 0x44, 0x45, 0x4F, 0x00, 0x44, 0x4B, 0x4E, 0x4E, 0x4B, 0x4E, 0x01, 0xFA,
    0x01, 0xFE, 0x73, 0xFA, 0x00, 0xFC, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x23, 0x01, 0x01, 0x01, 0x00, 0x23, 0x3B, 0x32, 0x45, 0x4E, 0x51, 0x4F, 0x01, 0x01,
    0x01, 0xFA, 0x01, 0xFD, 0x73, 0xFA, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x25, 0x00, 0x44, 0x3D, 0x52, 0x41, 0x00, 0x50, 0x4B, 0x00, 0x3E, 0x4E, 0x45, 0x4A,
    0x43, 0x00, 0x45, 0x50, 0xFC, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x50, 0x4B, 0x00, 0x31, 0x49, 0x3E, 0x4E, 0x41, 0x48, 0x48, 0x3D, 0x01, 0x01, 0x01, 0xFA, 0x01,
    0xFE, 0x73, 0xFA, 0x00, 0x00, 0x00, 0x00, 0x00, 0x30, 0x44, 0x41, 0x00, 0x4B, 0x4A, 0x48, 0x55,
    0x00, 0x50, 0x44, 0x45, 0x4A, 0x43, 0x00, 0x50, 0x44, 0x3D, 0x50, 0x00, 0x49, 0x3D, 0x50, 0x50,
    0x41, 0x4E, 0x4F, 0xFC, 0x00, 0x00, 0x00, 0x00, 0x4A, 0x4B, 0x53, 0x00, 0x45, 0x4F, 0x00, 0x55,
    0x4B, 0x51, 0x4E, 0x00, 0x42, 0x45, 0x43, 0x44, 0x50, 0x45, 0x4A, 0x43, 0x00, 0x4F, 0x4C, 0x45,
    0x4E, 0x45, 0x50, 0x01, 0xFA, 0x01, 0xFD, 0x73, 0xFA, 0x00, 0x00, 0x00, 0x00, 0x00, 0x35, 0x4B,
    0x51, 0x4E, 0x00, 0x3D, 0x3F, 0x50, 0x45, 0x4B, 0x4A, 0x4F, 0x00, 0x53, 0x45, 0x48, 0x48, 0x00,
    0x40, 0x41, 0x50, 0x41, 0x4E, 0x49, 0x45, 0x4A, 0x41, 0xFC, 0x00, 0x00, 0x00, 0x00, 0x50, 0x44,
    0x41, 0x00, 0x42, 0x3D, 0x50, 0x41, 0x00, 0x4B, 0x42, 0x00, 0x3D, 0x48, 0x48, 0x00, 0x44, 0x51,
    0x49, 0x3D, 0x4A, 0x47, 0x45, 0x4A, 0x40, 0x01, 0xFA, 0x01, 0xFE, 0x73
};

// byte offset into Open_msg_00 of each opening message
USHORT Open_msg_ptr[6] =
{
    0x0000, 0x0085, 0x0121, 0x0190, 0x01F3, 0x0252
};

// --- Ex overlay sub-routines (Title_ex_main rtn table) ---

// dispatch table of the extra-mode sub-routines, indexed by Ti.Ex_rtn in Title_ex_main
static VOID* Title_ex_tbl[4] =
{
    (VOID*)Ex_fade,       // 0 //
    (VOID*)Ex_rtn1,       // 1 //
    (VOID*)Ex_pl_sel,     // 2 //
    (VOID*)Ex_mode_wait,  // 3 //
};

// per-character starting life class for extra-mode battles
UCHAR Ex_battle_life[] =
{
    0x00, 0x01, 0x00, 0x01, 0x00, 0x01, 0x00, 0x01, 0x00, 0x01, 0x00, 0x03, 0x00, 0x00, 0x02, 0x00
};

// the two moji background tiles, one pair per frame buffer; indexed as Moji_tile_tbl[i][j] in Title_init
// and Moji_tile_tbl[0/1][Cbuf_id] in Title_moji_tile, with a row stride of 2 TILEs
TILE Moji_tile_tbl[2][2] =
{
    { { 0x00000000, 0x00, 0x00, 0x00, 0x00, 0, 0, 320, 40 }, { 0x00000000, 0x00, 0x00, 0x00, 0x00, 0, 0, 320, 40 } },
    { { 0x00000000, 0x00, 0x00, 0x00, 0x00, 0, 200, 320, 40 }, { 0x00000000, 0x00, 0x00, 0x00, 0x00, 0, 200, 320, 40 } }
};

// per-cell layout for every Title_prim sprite, read by Moji_set_work
T_MOJI_TBL Moji_work_tbl[62] =
{
    { 33, 132, 256, 16, 0x00, 0x20, 0x08, 0x1E, 0x01, 0x01 },
    { 33, 133, 256, 16, 0x00, 0x20, 0x08, 0x1E, 0x01, 0x02 },
    { 32, 148, 256, 16, 0x00, 0x10, 0x08, 0x1E, 0x01, 0x01 },
    { 32, 149, 256, 16, 0x00, 0x10, 0x08, 0x1E, 0x01, 0x02 },
    { 32, 164, 256, 16, 0x00, 0x70, 0x08, 0x1E, 0x01, 0x01 },
    { 32, 165, 256, 16, 0x00, 0x70, 0x08, 0x1E, 0x01, 0x02 },
    { 32, 180, 256, 16, 0x00, 0x30, 0x08, 0x1E, 0x01, 0x01 },
    { 32, 181, 256, 16, 0x00, 0x30, 0x08, 0x1E, 0x01, 0x02 },
    { 40, 152, 128, 16, 0x00, 0x90, 0x08, 0x1E, 0x01, 0x01 },
    { 40, 153, 128, 16, 0x00, 0x90, 0x08, 0x1E, 0x01, 0x02 },
    { 168, 152, 256, 16, 0x80, 0x90, 0x08, 0x1E, 0x01, 0x01 },
    { 168, 153, 256, 16, 0x80, 0x90, 0x08, 0x1E, 0x01, 0x02 },
    { 32, 172, 256, 16, 0x00, 0xB0, 0x08, 0x1E, 0x01, 0x01 },
    { 32, 173, 256, 16, 0x00, 0xB0, 0x08, 0x1E, 0x01, 0x02 },
    { 32, 152, 256, 16, 0x00, 0x80, 0x08, 0x1E, 0x01, 0x01 },
    { 32, 153, 256, 16, 0x00, 0x80, 0x08, 0x1E, 0x01, 0x02 },
    { 32, 172, 256, 16, 0x00, 0xB0, 0x08, 0x1E, 0x01, 0x01 },
    { 32, 173, 256, 16, 0x00, 0xB0, 0x08, 0x1E, 0x01, 0x02 },
    { 32, 152, 128, 16, 0x00, 0xC0, 0x08, 0x1E, 0x01, 0x01 },
    { 32, 153, 128, 16, 0x00, 0xC0, 0x08, 0x1E, 0x01, 0x02 },
    { 160, 152, 256, 16, 0x80, 0xC0, 0x08, 0x1E, 0x01, 0x01 },
    { 160, 153, 256, 16, 0x80, 0xC0, 0x08, 0x1E, 0x01, 0x02 },
    { 32, 172, 256, 16, 0x00, 0xD0, 0x08, 0x1E, 0x01, 0x01 },
    { 32, 173, 256, 16, 0x00, 0xD0, 0x08, 0x1E, 0x01, 0x02 },
    { 320, 102, 128, 24, 0x80, 0x70, 0x08, 0x1E, 0x00, 0x00 },
    { 32, 172, 256, 16, 0x00, 0xC0, 0x08, 0x1E, 0x01, 0x01 },
    { 32, 173, 256, 16, 0x00, 0xC0, 0x08, 0x1E, 0x01, 0x02 },
    { 32, 192, 256, 16, 0x00, 0xB0, 0x08, 0x1E, 0x01, 0x01 },
    { 32, 193, 256, 16, 0x00, 0xB0, 0x08, 0x1E, 0x01, 0x02 },
    { 32, 198, 256, 24, 0x00, 0x58, 0x08, 0x1E, 0x00, 0x00 },
    { 100, 40, 75, 40, 0x00, 0x00, 0x0B, 0x1C, 0x01, 0x01 },
    { 25, 80, 128, 56, 0x00, 0x28, 0x0B, 0x1C, 0x01, 0x01 },
    { 153, 80, 128, 56, 0x00, 0x60, 0x0B, 0x1C, 0x01, 0x01 },
    { 281, 80, 12, 56, 0x00, 0x98, 0x0B, 0x1C, 0x01, 0x01 },
    { 150, 20, 128, 200, 0x80, 0x00, 0x0B, 0x1D, 0x01, 0x01 },
    { 18, 76, 128, 80, 0x00, 0x00, 0x0A, 0x1F, 0x01, 0x02 },
    { 146, 76, 128, 80, 0x00, 0x50, 0x0A, 0x1F, 0x01, 0x02 },
    { 274, 76, 128, 80, 0x00, 0xA0, 0x0A, 0x1F, 0x01, 0x02 },
    { 156, 108, 96, 24, 0x20, 0xA0, 0x0A, 0x1F, 0x01, 0x01 },
    { 252, 108, 56, 24, 0x20, 0xB8, 0x0A, 0x1F, 0x01, 0x01 },
    { 156, 108, 96, 24, 0x20, 0xD0, 0x0A, 0x1F, 0x01, 0x02 },
    { 252, 108, 56, 24, 0x20, 0xE8, 0x0A, 0x1F, 0x01, 0x02 },
    { 34, 152, 256, 16, 0x00, 0x20, 0x08, 0x1E, 0x01, 0x01 },
    { 34, 153, 256, 16, 0x00, 0x20, 0x08, 0x1E, 0x01, 0x02 },
    { 32, 168, 256, 16, 0x00, 0xC0, 0x08, 0x1E, 0x01, 0x01 },
    { 32, 169, 256, 16, 0x00, 0xC0, 0x08, 0x1E, 0x01, 0x02 },
    { 32, 184, 256, 16, 0x00, 0xE0, 0x08, 0x1E, 0x01, 0x01 },
    { 32, 185, 256, 16, 0x00, 0xE0, 0x08, 0x1E, 0x01, 0x02 },
    { 32, 200, 256, 16, 0x00, 0xB0, 0x08, 0x1E, 0x01, 0x01 },
    { 32, 201, 256, 16, 0x00, 0xB0, 0x08, 0x1E, 0x01, 0x02 },
    { 0, 8, 256, 88, 0x00, 0x00, 0x0B, 0x1C, 0x01, 0x01 },
    { 184, 8, 256, 88, 0x00, 0x58, 0x0B, 0x1C, 0x01, 0x01 },
    { 0, 8, 256, 88, 0x00, 0x00, 0x0B, 0x1C, 0x01, 0x01 },
    { 184, 8, 256, 88, 0x00, 0x58, 0x0B, 0x1C, 0x01, 0x01 },
    { 96, 172, 32, 16, 0x40, 0xF0, 0x08, 0x1E, 0x01, 0x01 },
    { 96, 173, 32, 16, 0x40, 0xF0, 0x08, 0x1E, 0x01, 0x02 },
    { 144, 172, 32, 16, 0x70, 0xF0, 0x08, 0x1E, 0x01, 0x01 },
    { 144, 173, 32, 16, 0x70, 0xF0, 0x08, 0x1E, 0x01, 0x02 },
    { 192, 172, 32, 16, 0xA0, 0xF0, 0x08, 0x1E, 0x01, 0x01 },
    { 192, 173, 32, 16, 0xA0, 0xF0, 0x08, 0x1E, 0x01, 0x02 },
    { 32, 192, 256, 16, 0x00, 0xB0, 0x08, 0x1E, 0x01, 0x01 },
    { 32, 193, 256, 16, 0x00, 0xB0, 0x08, 0x1E, 0x01, 0x02 }
};

// Ex_mode_sel_flg, Ex_room_work, Sel_mode_flg, Rookie_flg_bak, Game_mode_flg and Sound_sel_flg are
// function-local statics inside their owning functions (Ex_mode_sel, Title, Title_sel_mode x2,
// Title_game_mode_sel, Title_sel_sound), not file-scope globals; see each owning function below.

DR_MODE Frame_d[2][4];  // draw-mode packets for Info_tile

TITLE_WORK Ti;  // the Title overlay's per-frame work state

// one 0x40-byte prim cell of the Title prim buffer; Spr[] holds the sprite primitives and Dr[] their
// draw-mode packets, one of each per frame buffer
struct TITLE_PRIM
{
    SPRT Spr[2];    // sprite primitives, one per frame buffer
    DR_MODE Dr[2];  // draw-mode packets, one per frame buffer
};
typedef struct TITLE_PRIM TITLE_PRIM;

VOID Title_ex_init(VOID)
{
    TITLE_WORK* ti = &Ti;

    Main.Vloop = 0;
    G.System_flg |= SYS_EX_BATTLE;
    Snd_sys_core_set(20, 0);
    Cd_read(EXTITLE1_TIM, (ULONG*)0x8011A000 /* Tex_tim_buf */, 0, (UCHAR*)"Extitle1");
    *(USHORT*)&G.Ctpage = 0x1C0B;  // sets Ctpage 11 and Cclut 28 in one halfword store
    Mapping_tim((ULONG*)0x8011A000 /* Tex_tim_buf */);
    Main.Scrl_type = 1;
    Fade_set(0x203, 0, 7, 0);
    Fade_adjust(3, 0x7C00, 0, (RECT*)0x0);
    Cd_read(EXTITLE_TIM, (ULONG*)0x80198000 /* Bg_img_buf */, 0, (UCHAR*)"Extitle");
    Moji_set_work();
    Ti.Kido = 0xF8;
    Ti.Disp_add = 2;
    Ti.Bg_y = 0xF0;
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
    Fade_adjust(3, 0x7C00, 0, (RECT*)0x0);
}

VOID Title_ex_main(VOID)
{
    (*(VOID (*)(VOID))Title_ex_tbl[Ti.Sub_rtn0])();
}

static VOID Ex_fade(VOID)
{
    TITLE_WORK* ti = &Ti;

    Fade_adjust(3, (LONG)ti->Kido << 7, 0, (RECT*)0x0);
    if ((G.Padd1_trg & (PAD_START | PAD_L2 | PAD_R2 | PAD_L1 | PAD_R1 | PAD_TRIANGLE | PAD_CIRCLE | PAD_X | PAD_SQUARE | PAD_SELECT)) != 0)
    {
        ti->Timer = 0x20;
        ti->Sub_rtn1 = 1;
    }
    if (ti->Sub_rtn1 == 0)
    {
        ti->Kido = ti->Kido + -4;
    }
    else
    {
        ti->Kido = ti->Kido + -0x20;
    }
    if (ti->Kido < 1)
    {
        if (ti->Sub_rtn1 == 0)
        {
            ti->Timer = 0x20;
        }
        ti->Kido = 0;
        ti->Sub_rtn1 = 0;
        ti->Sub_rtn0++;
        Fade_off(3);
    }
    Title_moji_disp(0, (ULONG)ti->Sub_rtn1, 0, 0);
}

static VOID Ex_rtn1(VOID)
{
    (*(VOID (*)(VOID))(&Title_ex_tbl[2])[Ti.Sub_rtn1])();
}

static VOID Ex_pl_sel(VOID)
{
    TITLE_WORK* ti = &Ti;

    switch (ti->Sub_rtn2)
    {
    case 0:
        if (ti->Timer == 0)
        {
            ti->Sub_rtn2++;
        }
        Title_moji_disp((ULONG)ti->Cur, 3, 0, 0);
        break;
    case 1:
        if ((LONG)G.System_flg < 0)
        {
            if (((G.Padd1 & PAD_UP) != 0) && (ti->Cur != 0))
            {
                Snd_se_stad(0x4040000, (VECTOR*)0x0);
                ti->Cur--;
            }
            if (((G.Padd1 & PAD_DOWN) != 0) && (ti->Cur < 3))
            {
                Snd_se_stad(0x4040000, (VECTOR*)0x0);
                ti->Cur++;
            }
        }
        if (((G.Key_trg & KEY_CONFIRM) != 0) || ((G.Padd_trg & PAD_START) != 0))
        {
            switch (ti->Cur)
            {
            case 1:
                if (G.ExData[1] == 0)
                {
                    ti->Ex_cur = 0;
                    ti->Sub_rtn1 = 1;
                    ti->Sub_rtn2 = 0;
                    Pad_vib_set0(7, 0);
                    Pad_vib_set1(9, 0xFF, 0);
                    Pad_vib_fade_set(4, 0xFF, 0x3C, 10);
                }
                else
                {
                    Snd_se_stad(0x4060000, (VECTOR*)0x0);
                    ti->Sub_rtn2 = 2;
                }
                break;
            case 3:
                Snd_se_stad(0x4050000, (VECTOR*)0x0);
                ti->Sub_rtn1 = 1;
                ti->Sub_rtn2 = 0;
                break;
            case 2:
                Snd_se_stad(0x4060000, (VECTOR*)0x0);
                ti->Sub_rtn1 = 1;
                ti->Sub_rtn2 = 0;
                break;
            default:
                Pad_vib_set0(7, 0);
                Pad_vib_set1(9, 0xFF, 0);
                Pad_vib_fade_set(4, 0xFF, 0x3C, 10);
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

static VOID Ex_mode_sel(VOID)
{
    static ULONG Ex_mode_sel_flg;   // 1 while the selected mode is sliding back out
    register LONG i;
    register LONG j;
    TITLE_WORK* ti = &Ti;

    switch (ti->Sub_rtn3)
    {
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
        if (G.ExData[1] >= 2)
        {
            for (i = 0; i < 2; i++)
            {
                for (j = 0; j < 2; j++)
                {
                    ti->Prim[54 + i].Spr[j].x0 = 0x60;
                    ti->Prim[56 + i].Spr[j].x0 = 0x90;
                    ti->Prim[58 + i].Spr[j].x0 = 0xC0;
                }
            }
        }
        else
        {
            for (i = 0; i < 2; i++)
            {
                for (j = 0; j < 2; j++)
                {
                    ti->Prim[54 + i].Spr[j].x0 = 0x78;
                    ti->Prim[56 + i].Spr[j].x0 = 0xA8;
                    ti->Prim[58 + i].Spr[j].x0 = 0x140;
                }
            }
        }
        /* fall through */
    case 1:
        ti->Moji_kido -= 16;
        ti->Moji_kido2 += 16;
        if (++ti->Moji_move_cnt == 8)
        {
            ti->Moji_kido = 0;
            ti->Moji_kido2 = 0x80;
            ti->Sub_rtn3++;
        }
        break;
    case 2:
        if ((ti->Cur == 0) && ((LONG)G.System_flg < 0))
        {
            if (((G.Padd1 & PAD_LEFT) != 0) && (ti->Ex_cur != 0))
            {
                Snd_se_stad(0x4040000, (VECTOR*)0x0);
                ti->Ex_cur--;
            }
            if (((G.Padd1 & PAD_RIGHT) != 0) && (ti->Ex_cur < G.ExData[1]))
            {
                Snd_se_stad(0x4040000, (VECTOR*)0x0);
                ti->Ex_cur++;
            }
        }
        if (((G.Padd1_trg & PAD_UP) != 0) && (ti->Cur != 0))
        {
            Snd_se_stad(0x4040000, (VECTOR*)0x0);
            ti->Cur--;
        }
        if (((G.Padd1_trg & PAD_DOWN) != 0) && (ti->Cur == 0))
        {
            Snd_se_stad(0x4040000, (VECTOR*)0x0);
            ti->Cur++;
        }
        if (((G.Key_trg & KEY_CONFIRM) != 0) || ((G.Padd_trg & PAD_START) != 0))
        {
            if (ti->Cur == 0)
            {
                ti->Sub_rtn3 = 4;
                Pad_vib_set0(7, 0);
                Pad_vib_set1(9, 0xFF, 0);
                Pad_vib_fade_set(4, 0xFF, 0x3C, 10);
            }
            else
            {
                Snd_se_stad(0x4050000, (VECTOR*)0x0);
                ti->Sub_rtn3 = 3;
            }
        }
        else
        {
            if ((G.Key_trg & KEY_CANCEL) != 0)
            {
                Snd_se_stad(0x4050000, (VECTOR*)0x0);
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
        if (--ti->Moji_move_cnt == 0)
        {
            ti->Moji_kido = 0x80;
            ti->Moji_kido2 = 0;
            ti->Cur = 1;
            ti->Sub_rtn2 = 1;
            ti->Sub_rtn3 = 0;
        }
        break;
    case 4:
        if (Title_fade_wait(0) == 0)
        {
            break;
        }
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

static VOID Ex_mode_wait(VOID)
{
    TITLE_WORK* ti = &Ti;
    LONG fade_done;
    ULONG* pSt;

    switch (ti->Sub_rtn2)
    {
    case 0:
        Ti.Ex_rtn = 0;
        ti->Sub_rtn2++;
    case 1:
        if (ti->Cur < 2)
        {
            fade_done = Title_fade_wait(0);
        }
        else
        {
            fade_done = Title_fade_wait(1);
        }
        if (fade_done != 0)
        {
            ti->Sub_rtn2++;
        }
        break;
    case 2:
        switch (ti->Cur)
        {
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

static VOID Title_moji_disp(ULONG Cur, ULONG Pass_mask, LONG Disp_dist, LONG Disp_dir)
{
    // sets y positions, brightness, and queues primitives for each moji entry.
    // Pass_mask selects which display passes are active (bit flags); Disp_dist is
    // the displacement magnitude and Disp_dir its direction.
    register ULONG i;
    ULONG j;
    TITLE_WORK* ti = &Ti;
    register ULONG Cnt;
    LONG disp_fp;
    LONG quotient;
    SHORT coord;
    register SPRT* pSp;

    if ((Pass_mask & 1) != 0)
    {
        if (Ti.Timer != 0)
        {
            Ti.Timer--;
            disp_fp = Ti.Timer * (Ti.Timer << 7);
            Title_prim[50].Spr[G.Cbuf_id].x0 = -(quotient = disp_fp / 0x400);
            coord = quotient;
            Title_prim[51].Spr[G.Cbuf_id].x0 = 0xBC - (disp_fp / 0x400);
            Title_prim[52].Spr[G.Cbuf_id].x0 = coord;
            {
                ULONG address = G.Cbuf_id * 5UL;
                ULONG base;
                ULONG negative;
                USHORT timer;

                do
                {
                    base = (ULONG)&Title_prim[53];
                    address <<= 2;
                    negative = -address;
                    address = base - negative;
                    ((SPRT*)address)->x0 = quotient + 0xBC;
                    timer = Ti.Timer;
                } while (0);
                if (!timer)
                {
                    for (i = 0; i < 4; i++)
                    {
                        ti->Prim[50 + i].Spr[G.Cbuf_id].x0 = ti->Prim[50 + i].Spr[G.Cbuf_id ^ 1].x0;
                    }
                }
            }
            for (i = 0; i < 4; i++)
            {
                ti->Prim[50 + i].Spr[G.Cbuf_id].r0 = ti->Prim[50 + i].Spr[G.Cbuf_id].g0 = ti->Prim[50 + i].Spr[G.Cbuf_id].b0 = 0x80;
            }
        }
        else
        {
            if (Title_prim[52].Spr[G.Cbuf_id].r0 != 0)
            {
                for (i = 0; i < 2; i++)
                {
                    ti->Prim[52 + i].Spr[G.Cbuf_id].r0 -= 8;
                    ti->Prim[52 + i].Spr[G.Cbuf_id].g0 = ti->Prim[52 + i].Spr[G.Cbuf_id].b0 = ti->Prim[52 + i].Spr[G.Cbuf_id].r0;
                    ti->Prim[52 + i].Spr[G.Cbuf_id ^ 1].r0 -= 8;
                }
            }
        }
        AddPrim(G.pOt1 + 4, (VOID*)&ti->Prim[50].Spr[G.Cbuf_id]);
        AddPrim(G.pOt1 + 4, (VOID*)&ti->Prim[51].Spr[G.Cbuf_id]);
        AddPrim(G.pOt1 + 4, (VOID*)&ti->Prim[52].Spr[G.Cbuf_id]);
        AddPrim(G.pOt1 + 4, (VOID*)&ti->Prim[53].Spr[G.Cbuf_id]);
        AddPrim(G.pOt1 + 4, (VOID*)&ti->Prim[50].Dr[G.Cbuf_id]);
    }

    if ((ti->Timer == 0) && ((Pass_mask & 2) != 0))
    {
        if (Disp_dir != 0)
        {
            Cnt = ti->Moji_move_cnt;
        }
        else
        {
            Cnt = 8 - ti->Moji_move_cnt;
        }
        for (i = 0; i < 4; i++)
        {
            for (j = 0; j < 2; j++)
            {
                pSp = &ti->Prim[i * 2 + 0x2A + j].Spr[G.Cbuf_id];
                pSp->y0 = Moji_work_tbl[i * 2 + 0x2A + j].y;

                pSp->r0 = pSp->g0 = pSp->b0 = 0x80;

                if (ti->Moji_move_cnt != 0)
                {
                    if (i == Cur)
                    {
                        if (Disp_dir != 0)
                        {
                            pSp->y0 -= Disp_dist * Cnt * Cnt * Cnt * Cnt / 4096;
                        }
                        else
                        {
                            pSp->y0 -= Disp_dist - Disp_dist * Cnt * Cnt * Cnt * Cnt / 4096;
                        }
                    }
                    else
                    {
                        pSp->r0 = pSp->g0 = pSp->b0 = ti->Moji_kido;
                    }
                }

                if (i == Cur)
                {
                    if (ti->Moji_move_cnt == 8)
                    {
                        if (j == 0)
                        {
                            Title_prim[i * 2 + 0x2A + j].Spr[G.Cbuf_id].clut = 0x7F80;
                        }
                        else
                        {
                            Title_prim[i * 2 + 0x2A + j].Spr[G.Cbuf_id].clut = 0x7F80;
                        }
                    }
                    else
                    {
                        if (j == 0)
                        {
                            Title_prim[i * 2 + 0x2A + j].Spr[G.Cbuf_id].clut = 0x7F80;
                        }
                        else
                        {
                            Title_prim[i * 2 + 0x2A + j].Spr[G.Cbuf_id].clut = 0x7F80;
                        }
                        pSp->r0 = pSp->g0 = pSp->b0 = ti->Disp_cnt - 0x80;
                    }
                }
                else
                {
                    Title_prim[i * 2 + 0x2A + j].Spr[G.Cbuf_id].clut = 0x7F8C;
                }

                AddPrim(G.pOt1 + 1, (VOID*)pSp);
                AddPrim(G.pOt1 + 1, (VOID*)&ti->Prim[i * 2 + 0x2A + j].Dr[G.Cbuf_id]);
            }
        }
    }
}

static VOID Title_mode_disp(LONG Mode, LONG Sel_no)
{
    // draws the eight mode-menu moji (4 rows x 2 cells, Title_prim cells 54..61) with the base
    // brightness Ti.Moji_kido2 and then highlights the selected cell: cell 54 + Sel_no * 2 for
    // Mode 0, cell 60 otherwise (clut 0x7F80, brightness Moji_kido2 + Disp_cnt)
    register ULONG i;
    register ULONG j;
    UCHAR kido2;
    CHAR disp_col;
    SPRT* pPrim;
    TITLE_WORK* ti;

    ti = &Ti;
    for (j = 0; j < 4; j++)
    {
        for (i = 0; i < 2; i++)
        {
            kido2 = ti->Moji_kido2;
            pPrim = &ti->Prim[j * 2 + 54 + i].Spr[G.Cbuf_id];
            pPrim->b0 = ti->Moji_kido2;
            pPrim->g0 = kido2;
            pPrim->r0 = kido2;
            Title_prim[j * 2 + i + 54].Spr[G.Cbuf_id].clut = 0x7F8C;
            AddPrim(G.pOt1 + 1, (VOID*)&ti->Prim[j * 2 + 54 + i].Spr[G.Cbuf_id]);
            AddPrim(G.pOt1 + 1, (VOID*)&ti->Prim[j * 2 + 54 + i].Dr[G.Cbuf_id]);
        }
    }
    if (Mode != 0)
    {
        Title_prim[60].Spr[G.Cbuf_id].clut = 0x7F80;
        pPrim = &ti->Prim[60].Spr[G.Cbuf_id];
    }
    else
    {
        Title_prim[Sel_no * 2 + 54].Spr[G.Cbuf_id].clut = 0x7F80;
        pPrim = &ti->Prim[Sel_no * 2 + 54].Spr[G.Cbuf_id];
    }
    disp_col = ti->Moji_kido2 + ti->Disp_cnt;
    pPrim->b0 = disp_col;
    pPrim->g0 = disp_col;
    pPrim->r0 = disp_col;
}

VOID Ex_battle_result(VOID)
{
    Task_lexecute(2, 7);
    Task_sleep(1);
    Ti.Main_rtn = 5;
    Ti.Tile_kido = 0;
    Ti.Bg_cnt = 0;
}

static LONG Title_fade_wait(LONG Mirror)
{
    TITLE_WORK* ti = &Ti;

    if (Mirror == 0)
    {
        switch (Ti.Ex_rtn)
        {
        case 0:
            Snd_se_stad(0x4000000, (VECTOR*)0x0);
            Fade_set(0x100, -0x800, 7, 1);
            Ti.Ex_rtn++;
        case 1:
            if (Fade_status(0) != 0)
            {
                ti->Ex_rtn++;
            }
            break;
        case 2:
            Fade_set(0x200, 0x80, 7, 1);
            Fade_adjust(0, 0x1000, 0x101010, (RECT*)0x0);
            Ti.Ex_rtn++;
        case 3:
            if (Fade_status(0) != 0)
            {
                Fade_set(0x200, 0, 7, 1);
                Fade_adjust(0, 0x7FFF, 0xFFFFFF, (RECT*)0x0);
                return 1;
            }
            break;
        }
    }
    else
    {
        switch (Ti.Ex_rtn)
        {
        case 0:
            Fade_set(0x200, 0x1800, 7, 1);
            Fade_adjust(0, 0x200, 0x101010, (RECT*)0x0);
            Ti.Ex_rtn++;
        case 1:
            if (Fade_status(0) != 0)
            {
                Fade_set(0x200, 0, 7, 1);
                Fade_adjust(0, 0x7FFF, 0xFFFFFF, (RECT*)0x0);
                return 1;
            }
            break;
        }
    }
    return 0;
}

VOID Title(VOID)
{
    // room-sound block that Title hands to Snd_sys_room_set through G.pRoom for the extra-mode result sound
    static ROOM_WORK Ex_room_work;

    // dispatch table of the top-level title states, indexed by Ti.Main_rtn
    static VOID* Title_rtn_tbl[8] =
    {
        (VOID*)Capcom_logo,      // 0 //
        (VOID*)Title_init,       // 1 //
        (VOID*)Title_main,       // 2 //
        (VOID*)Title_spy_init,   // 3 //
        (VOID*)Title_spy_main,   // 4 //
        (VOID*)Title_ex_init,    // 5 //
        (VOID*)Title_ex_main,    // 6 //
        (VOID*)Ex_battle_result, // 7 //
    };

    ULONG read_size;

    Pad_rep_set(0xF000, 0x60A);
    Ti.Main_rtn = 0;
    Title_prim = (TITLE_PRIM*)0x8018F040;  // Prim_work_buf, addressed by constant
    Moji_set_work();
    // ExData[0] set means the extra-mode data is present: start in the extra-mode result state and load
    // the ROOM800.SND sound block into the free work area before the title runs; the read is repeated
    // while Cd_read returns 0xFFFFFFFF.
    if (G.ExData[0] != 0)
    {
        Ti.Main_rtn = 7;
        Snd_sys_core_set(17, 0);
        G.pFree_work = (UCHAR*)0x80168000;
        do { read_size = Cd_read(ROOM800_SND, (ULONG*)G.pFree_work, 1, (UCHAR*)"ROOM800_SND_LD"); } while (read_size == 0xFFFFFFFF);
        Ex_room_work.Reverb_lv = 0;
        Ex_room_work.pEdt0 = (ULONG*)0x80168000;
        Ex_room_work.pVh0 = (ULONG*)0x801680C0;
        Ex_room_work.pVb0 = (ULONG*)0x80168CE0;
        G.pFree_work += read_size;
        G.pRoom = &Ex_room_work;
        Snd_sys_room_set();
        Title_bg_load();
    }
    do
    {
        (*(VOID (*)(VOID))Title_rtn_tbl[Ti.Main_rtn])();
        Task_sleep(1);
    } while (1);
}

VOID Capcom_logo(VOID)
{
    Snd_sys_init2();
    Snd_sys_core_set(17, 0);
    Main.Padoff_stop_flg[0][1] = 2;
    Task_sleep(1);
    if ((G.System_flg & SYS_INTRO_PENDING) != 0)
    {
        Title_bg_load();
        while (Main.Padoff_stop_flg[0][1] != 0)
        {
            Task_sleep(1);
        }
        Init_movie_work(0);
        while ((G.System_flg & SYS_STR_MOVIE) != 0)
        {
            Task_sleep(1);
        }
        Title_bg_reload();
        if (Main.Padoff_stop_flg[1][1] == 2)
        {
            G.System_flg &= ~SYS_INTRO_PENDING;
        }
    }
    else
    {
        Title_bg_load();
        Title_bg_reload();
    }
    Main.Scrl_type = 1;
    Ti.Main_rtn = 1;
    if ((G.System_flg & SYS_TIMER) != 0)
    {
        Ti.Main_rtn = 3;
    }
    if ((G.System_flg & SYS_EX_BATTLE) != 0)
    {
        Ti.Main_rtn = 5;
    }
}

VOID Title_bg_load(VOID)
{
    Cd_read(TIT_BG_TIM, (ULONG*)0x80132420 /* Title_bg_work_buf */, 0, (UCHAR*)"Title BG");
    Cd_read(TMOJI_TIM, (ULONG*)0x8011A000 /* Tex_tim_buf */, 0, (UCHAR*)"Tmoji BG");
    *(USHORT*)&G.Ctpage = 0x1E08;  // sets Ctpage 8 and Cclut 30 in one halfword store
    Mapping_tim((ULONG*)0x8011A000 /* Tex_tim_buf */);
}

VOID Title_bg_reload(VOID)
{
    memcpy16((ULONG*)0x80198000 /* Bg_img_buf */, (ULONG*)0x80132420 /* Title_bg_work_buf */, 0x25814);
}

VOID Title_init(VOID)
{
    ULONG i, j;
    TITLE_WORK* ti;

    ti = &Ti;
    SetGeomOffset(0xA0, 0x78);
    Main.Scrl_type = 1;
    Ti.Bg_y = -0x2E;
    Ti.Bg_cnt = -1;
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
    if ((G.System_flg & SYS_INTRO_PENDING) != 0)
    {
        G.System_flg &= ~SYS_INTRO_PENDING;
        Bg_set_mode(2, 0);
        Title_bg_reload();
        Fade_set(0x100, 0, 7, 1);
        Fade_adjust(0, 0x7F80, 0, (RECT*)0x0);
        Ti.Bg_y = 0xF0;
        Ti.Sub_rtn0 = 6;
    }
    else
    {
        Bg_set_mode(0, 0);
        Title_bg_reload();
        Fade_set(0x200, 0, 7, 1);
        Fade_adjust(0, 0x7C00, 0, (RECT*)0x0);
        Ti.Add = -0x400;
        Ti.Kido = 0x7C00;
        Ti.Sub_rtn0 = 1;
    }
    for (i = 0; i < 2; i++)
    {
        for (j = 0; j < 2; j++)
        {
            SetTile(&Moji_tile_tbl[i][j]);
            SetSemiTrans(&Moji_tile_tbl[i][j], 1);
        }
    }
    SetDrawMode((DR_MODE*)&ti->Moji0, 0, 0, 200, (RECT*)0x0);
    SetDrawMode((DR_MODE*)&ti->Moji1, 0, 0, 200, (RECT*)0x0);
    Moji_set_work();
    ti->Main_rtn++;
    if ((G.Sound_mode & 0x20) != 0)
    {
        G.SaveData.Weapon_mugen |= 0xFFFFDF00;
    }
    else
    {
        G.SaveData.Weapon_mugen &= 0x2001;
    }
}

VOID Title_main(VOID)
{
    // dispatch table of the main-menu sub-states, indexed by Ti.Sub_rtn0
    static VOID* Title_main_tbl[7] =
    {
        (VOID*)Title_main_wait,      // 0 //
        (VOID*)Title_main_select,    // 1 //
        (VOID*)Title_main_load,      // 2 //
        (VOID*)Title_main_game,      // 3 //
        (VOID*)Title_game_mode_sel,  // 4 //
        (VOID*)Title_main_option,    // 5 //
        (VOID*)Title_bg_init,        // 6 //
    };

    (*(VOID (*)(VOID))Title_main_tbl[Ti.Sub_rtn0])();
    Title_bg_disp();
}

// dispatch table of the spy-mode sub-routines, indexed by Ti.Sub_rtn0 in Title_spy_main
static VOID* Title_spy_tbl[2] = { (VOID*)Spy_sub0, (VOID*)Spy_sel };

TILE Info_tile[2][4] =
{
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

VOID Title_main_game(VOID)
{
    Task_chain(Game_loop);
}

VOID Title_main_wait(VOID)
{
    ULONG fade_sts;
    register TITLE_WORK* ti = &Ti;
    register USHORT* pTrg;

    ti->Kido += ti->Add;
    Fade_set(0x200, 0, 7, 1);
    Fade_adjust(0, (LONG)ti->Kido, 0, (RECT*)0x0);
    fade_sts = Fade_status(0);
    if (fade_sts != 0)
    {
        ti->Add = 0;
        ti->Kido = -1;
    }
    pTrg = &G.Padd1_trg;
    if ((*pTrg & 0x9FF) == 0)
    {
        fade_sts = Fade_status(0);
        if (fade_sts == 0)
        {
            goto fade_busy;
        }
        if ((*pTrg & 0x9FF) != 0)
        {
            goto skip_fade;
        }
    }
    else
    {
skip_fade:
        Ti.Fade_val2 = 0x80;
        Ti.Fade_val = 0x80;
        Ti.Fade_add = 0;
        if ((*pTrg & 0x9FF) != 0)
        {
            Snd_se_stad(0x4060000, (VECTOR*)0x0);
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

static VOID Title_bg_init(VOID)
{
    TITLE_WORK* ti = &Ti;

    switch (Ti.Sub_rtn1)
    {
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

VOID Title_main_select(VOID)
{
    ULONG fade_sts;
    ULONG Kido;

    Ti.Kido += Ti.Add;
    Fade_set(0x200, 0, 7, 1);
    Kido = (ULONG)Ti.Kido;
    Fade_adjust(0, Kido, 0, (RECT*)0x0);
    fade_sts = Fade_status(0);
    if (fade_sts != 0)
    {
        Ti.Add = 0;
        Ti.Kido = -1;
    }
    Ti.Timer++;
    if (Ti.Timer >= 0x708)
    {
        if (Ti.Timer == 0x708)
        {
            Ti.Add = 0x100;
            Ti.Kido = 0;
        }
        else
        {
            fade_sts = Fade_status(0);
            if (fade_sts != 0)
            {
                Fade_set(0x200, 0, 7, 1);
                Fade_adjust(0, 0x7FFF, 0, (RECT*)0x0);
                G.System_flg |= SYS_DEMO_MODE;
                Cd_read(G.Dummy8[2] + PDEMO00_DAT, (ULONG*)&demo_tbl0, 0, (UCHAR*)"PDEM_DAT");
                G.Dummy8[2]++;
                if (2 < G.Dummy8[2])
                {
                    G.Dummy8[2] = 0;
                }
                Ti.Sub_rtn0 = 3;
            }
        }
        if ((G.Padd1_trg & (PAD_START | PAD_L2 | PAD_R2 | PAD_L1 | PAD_R1 | PAD_TRIANGLE | PAD_CIRCLE | PAD_X | PAD_SQUARE | PAD_SELECT)) != 0)
        {
            Snd_se_stad(0x4050000, (VECTOR*)0x0);
            Ti.Timer = 0;
            Ti.Add = -0x1000;
            Ti.Sub_rtn2 = 0;
        }
    }
    else
    {
        if (G.Padd1_trg != 0)
        {
            Ti.Fade_val2 = 0x80;
            Ti.Fade_val = 0x80;
            Ti.Fade_add = 0;
            Ti.Timer = 0;
        }
        switch (Ti.Sub_rtn1)
        {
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
            if (Ti.Sub_rtn0 != 5)
            {
                Snd_se_stad(0x4000000, (VECTOR*)0x0);
                Fade_set(0x100, -0x800, 7, 1);
                while (fade_sts = Fade_status(0), fade_sts == 0)
                {
                    Moji_Sel();
                    Title_bg_disp();
                    Task_sleep(1);
                }
                Fade_set(0x200, 0x80, 7, 1);
                Fade_adjust(0, 0x200, 0x101010, (RECT*)0x0);
                while (fade_sts = Fade_status(0), fade_sts == 0)
                {
                    Moji_Sel();
                    Title_bg_disp();
                    Task_sleep(1);
                }
            }
            else
            {
                Snd_se_stad(0x4060000, (VECTOR*)0x0);
                Fade_set(0x200, 0x1800, 7, 1);
                Fade_adjust(0, 0x200, 0x101010, (RECT*)0x0);
                while (1)
                {
                    fade_sts = Fade_status(0);
                    if (fade_sts != 0)
                    {
                        break;
                    }
                    Title_bg_disp();
                    Moji_Sel();
                    Task_sleep(1);
                }
            }
            Fade_set(0x200, 0, 7, 1);
            Fade_adjust(0, 0x7FFF, 0xFFFFFF, (RECT*)0x0);
            Task_sleep(1);
            break;
        }
    }
    Moji_License();
}

VOID Moji_Sel(VOID)
{
    ULONG Mode;

    Moji_License();
    if (((G.System_flg & SYS_ARRANGE) != 0) || ((G.System_flg & (SYS_ALT_DATA_SET | SYS_ALT_DEATH_FX)) == (SYS_ALT_DATA_SET | SYS_ALT_DEATH_FX)))
    {
        Moji_Game_mode((ULONG)Ti.Cur);
        Moji_SelectMode(2, 2, 0x21, 0);
    }
    else
    {
        if (Ti.Sel_mode == 1)
        {
            Moji_mode_disp((LONG)Ti.Cur);
            Moji_SelectMode(1, 1, 0x14, 0);
        }
        else
        {
            Mode = (ULONG)Ti.Cur;
            Moji_SelectMode(Mode, Mode, 0, 0);
        }
    }
}

VOID Title_sel_menu(VOID)
{
    TITLE_WORK* ti = &Ti;

    switch (Ti.Sub_rtn2)
    {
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
    if ((LONG)G.System_flg < 0)
    {
        if (((G.Padd1 & PAD_DOWN) != 0) && (ti->Cur < 3))
        {
            ti->Cur++;
            Snd_se_stad(0x4040000, (VECTOR*)0x0);
        }
        if (((G.Padd1 & PAD_UP) != 0) && (ti->Cur != 0))
        {
            ti->Cur--;
            Snd_se_stad(0x4040000, (VECTOR*)0x0);
        }
    }
    Title_disp_flicker();
    Moji_SelectMode((ULONG)ti->Cur, 0, 0, 0);
    if (((G.Key_trg & KEY_CONFIRM) == 0) && ((G.Padd_trg & PAD_START) == 0))
    {
        return;
    }
    switch (ti->Cur)
    {
    case 0:
        ti->Sel_mode = 0;
        ti->Sub_rtn1 = 3;
        ti->Sub_rtn2 = 0;
        Pad_vib_set0(7, 0);
        Pad_vib_set1(9, 0xFF, 0);
        Pad_vib_fade_set(4, 0xFF, 0x3C, 10);
        break;
    case 1:
        Snd_se_stad(0x4060000, (VECTOR*)0x0);
        ti->Cur = 0;
        ti->Sub_rtn1 = 1;
        ti->Sub_rtn2 = 0;
        ti->Rookie_cnt = 0;
        break;
    case 2:
        Snd_se_stad(0x4060000, (VECTOR*)0x0);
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

VOID Title_sel_mode(VOID)
{
    static ULONG Sel_mode_flg;     // 1 while the selected difficulty is sliding back out
    static ULONG Rookie_flg_bak;  // Rookie_flg backup while browsing the sub-menu, restored on cancel
    TITLE_WORK* ti = &Ti;

    switch (ti->Sub_rtn2)
    {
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
        if (++ti->Moji_move_cnt == 8)
        {
            ti->Moji_kido = 0;
            ti->Moji_kido2 = 0x80;
            ti->Sub_rtn2++;
        }
        break;
    case 2:
        if ((LONG)G.System_flg < 0)
        {
            if (((G.Padd1 & PAD_DOWN) != 0) && (ti->Cur == 0))
            {
                ti->Cur++;
                Snd_se_stad(0x4040000, (VECTOR*)0x0);
            }
            if (((G.Padd1 & PAD_UP) != 0) && (ti->Cur != 0))
            {
                ti->Cur--;
                Snd_se_stad(0x4040000, (VECTOR*)0x0);
            }
        }
        if (ti->Cur == 0)
        {
            if (((G.Padd1_trg & PAD_LEFT) != 0) && (ti->Rookie_flg == 1))
            {
                ti->Rookie_flg = 0;
                Snd_se_stad(0x4040000, (VECTOR*)0x0);
            }
            if (((G.Padd1_trg & PAD_RIGHT) != 0) && (ti->Rookie_flg == 0))
            {
                ti->Rookie_flg = 1;
                Snd_se_stad(0x4040000, (VECTOR*)0x0);
            }
        }
        Title_disp_flicker();
        if ((G.Key_trg & KEY_CANCEL) != 0)
        {
            Snd_se_stad(0x4050000, (VECTOR*)0x0);
            ti->Sub_rtn2 = 3;
            ti->Rookie_flg = Rookie_flg_bak;
        }
        if (((G.Key_trg & KEY_CONFIRM) != 0) || ((G.Padd_trg & PAD_START) != 0))
        {
            switch (ti->Cur)
            {
            case 0:
                G.System_flg |= SYS_NEW_GAME;
                if (ti->Rookie_flg == 1)
                {
                    G.System_flg |= SYS_EASY_MODE;
                }
                ti->Sel_mode = 1;
                ti->Sub_rtn1 = 3;
                Pad_vib_set0(7, 0);
                Pad_vib_set1(9, 0xFF, 0);
                Pad_vib_fade_set(4, 0xFF, 0x3C, 10);
                break;
            case 1:
                Snd_se_stad(0x4050000, (VECTOR*)0x0);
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
        if (ti->Moji_move_cnt == 0)
        {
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

static VOID Title_game_mode_sel(VOID)
{
    static ULONG Game_mode_flg;   // 1 while the selected game mode is sliding back out
    TITLE_WORK* ti = &Ti;

    switch (ti->Sub_rtn2)
    {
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
        if (++ti->Moji_move_cnt == 8)
        {
            ti->Moji_kido = 0;
            ti->Moji_kido2 = 0x80;
            ti->Sub_rtn2++;
        }
        break;
    case 2:
        if ((LONG)G.System_flg < 0)
        {
            if (((G.Padd1 & PAD_DOWN) != 0) && (ti->Cur == 0))
            {
                ti->Cur++;
                Snd_se_stad(0x4040000, (VECTOR*)0x0);
            }
            if (((G.Padd1 & PAD_UP) != 0) && (ti->Cur != 0))
            {
                ti->Cur--;
                Snd_se_stad(0x4040000, (VECTOR*)0x0);
            }
        }
        Title_disp_flicker();
        if ((G.Key_trg & KEY_CANCEL) != 0)
        {
            Snd_se_stad(0x4050000, (VECTOR*)0x0);
            ti->Sub_rtn2 = 3;
        }
        if (((G.Key_trg & KEY_CONFIRM) != 0) || ((G.Padd_trg & PAD_START) != 0))
        {
            if (ti->Cur == 0)
            {
                ti->Sel_mode = 1;
                ti->Sub_rtn1 = 3;
                G.System_flg |= SYS_ARRANGE | SYS_EASY_MODE;
                G.System_flg |= SYS_NEW_GAME;
                Pad_vib_set0(7, 0);
                Pad_vib_set1(9, 0xFF, 0);
                Pad_vib_fade_set(4, 0xFF, 0x3C, 10);
            }
            else
            {
                Snd_se_stad(0x4050000, (VECTOR*)0x0);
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
        if (ti->Moji_move_cnt == 0)
        {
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

VOID Title_sel_sound(VOID)
{
    static ULONG Sound_sel_flg;   // 1 while the selected sound setting is sliding back out
    TITLE_WORK* ti = &Ti;

    switch (ti->Sub_rtn2)
    {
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
        if (++ti->Moji_move_cnt == 8)
        {
            ti->Moji_kido = 0;
            ti->Moji_kido2 = 0x80;
            ti->Sub_rtn2++;
        }
        break;
    case 2:
        if ((G.Padd1_trg & PAD_DOWN) != 0)
        {
            if (ti->Cur == 0)
            {
                ti->Cur++;
                Snd_se_stad(0x4040000, (VECTOR*)0x0);
            }
        }
        if ((G.Padd1_trg & PAD_UP) != 0)
        {
            if (ti->Cur != 0)
            {
                ti->Cur--;
                Snd_se_stad(0x4040000, (VECTOR*)0x0);
            }
        }
        if (ti->Cur == 0)
        {
            if (((G.Padd1_trg & PAD_LEFT) != 0) && ((G.Sound_mode & 1) != 0))
            {
                G.Sound_mode &= 0xFE;
                Snd_se_stad(0x4040000, (VECTOR*)0x0);
            }
            if (((G.Padd1_trg & PAD_RIGHT) != 0) && ((G.Sound_mode & 1) == 0))
            {
                G.Sound_mode |= 1;
                Snd_se_stad(0x4040000, (VECTOR*)0x0);
            }
        }
        Title_disp_flicker();
        if ((G.Key_trg & KEY_CANCEL) != 0)
        {
            Snd_se_stad(0x4050000, (VECTOR*)0x0);
            ti->Sub_rtn2 = 3;
            G.Sound_mode = ti->Stereo_bak;
        }
        if (((G.Key_trg & KEY_CONFIRM) != 0) || ((G.Padd_trg & PAD_START) != 0))
        {
            Snd_sys_stereo(G.Sound_mode);
            if (ti->Cur == 0)
            {
                Snd_se_stad(0x4060000, (VECTOR*)0x0);
            }
            else
            {
                Snd_se_stad(0x4050000, (VECTOR*)0x0);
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
        if (ti->Moji_move_cnt == 0)
        {
            ti->Moji_kido = 0x80;
            ti->Moji_kido2 = 0;
            ti->Cur = 2;
            ti->Sub_rtn1 = 0;
            ti->Sub_rtn2 = 0;
        }
        break;
    }
    Moji_Sound((ULONG)ti->Cur);
    Moji_SelectMode(2, 2, 0x2F, Sound_sel_flg);
}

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
    if ((sys_flg & SYS_CARD_LOAD) != 0)
    {
        new_flg = sys_flg & ~SYS_CARD_LOAD;
        G.System_flg = new_flg;
        if ((sys_flg & SYS_TIMER) != 0)
        {
            Ti.Main_rtn = 3;
        }
        else if ((new_flg & SYS_EX_BATTLE) != 0)
        {
            Ti.Main_rtn = 5;
        }
        else
        {
            Title_bg_reload();
            Ti.Main_rtn = 1;
        }
    }
    else
    {
        G.System_flg = sys_flg & ~SYS_NEW_GAME;
        Ti.Sub_rtn0 = 3;
    }
}

VOID Title_main_option(VOID)
{
    ULONG* pFlg = &G.System_flg;  // cached for both the set and the clear below

    *pFlg |= SYS_CONFIG;
    Task_lexecute(1, 4);
    Task_sleep(1);
    Main.Scrl_type = 1;
    *pFlg &= ~SYS_CONFIG;
    Title_bg_reload();
    Ti.Main_rtn = 1;
}

// --- Title_spy (spy/tofu overlay) ---

VOID Title_main_information(VOID)
{
}

VOID Title_spy_init(VOID)
{
    TITLE_WORK* ti = &Ti;

    Main.Vloop = 0;
    if ((G.System_flg & SYS_TOFU_SURVIVOR) != 0)
    {
        Snd_sys_core_set(19, 0);
        // Tex_tim_buf, addressed by constant
        Cd_read(TOFULOGO_TIM, (ULONG*)0x8011A000, 0, (UCHAR*)"Toufu logo");
    }
    else
    {
        Snd_sys_core_set(18, 0);
        Cd_read(SPY_LOGO_TIM, (ULONG*)0x8011A000, 0, (UCHAR*)"Spy logo");
    }
    *(USHORT*)&G.Ctpage = 0x1C0B;  // sets Ctpage 11 and Cclut 28 in one halfword store
    Mapping_tim((ULONG*)0x8011A000);
    Main.Scrl_type = 1;
    Fade_set(0x203, 0, 7, 0);
    Fade_adjust(3, 0x7C00, 0, (RECT*)0x0);
    if ((G.System_flg & SYS_TOFU_SURVIVOR) != 0)
    {
        // Bg_img_buf, addressed by constant
        Cd_read(TITLE_O2_TIM, (ULONG*)0x80198000, 0, (UCHAR*)"Title_o2");
    }
    else
    {
        Cd_read(TITLE_O_TIM, (ULONG*)0x80198000, 0, (UCHAR*)"Title_o");
    }
    Moji_set_work();
    ti->Disp_add = 2;
    ti->Bg_y = 0xF0;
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

VOID Title_spy_main(VOID)
{
    (*(VOID (*)(VOID))Title_spy_tbl[Ti.Sub_rtn0])();
}

static VOID Spy_sub0(VOID)
{
    TITLE_WORK* ti = &Ti;

    Fade_adjust(3, 0x7C00, 0, (RECT*)0x0);
    switch (ti->Sub_rtn1)
    {
    case 0:
        ti->Moji_kido += 2;
        Title_logo_disp(0, ti->Moji_kido, 1);
        if (ti->Moji_kido >= 0x80)
        {
            ti->Moji_kido = 0x80;
            ti->Sub_rtn1++;
        }
        break;
    case 1:
        ti->Moji_kido2++;
        Title_logo_disp(ti->Moji_kido2, 0x80, 1);
        if (ti->Moji_kido2 >= 0x80)
        {
            ti->Moji_kido2 = 0x80;
            ti->Add = -0x100;
            ti->Kido = 0x5A00;
            ti->Sub_rtn1++;
        }
        break;
    case 2:
        Title_logo_disp(0x80, 0x80, 1);
        ti->Kido += ti->Add;
        Fade_adjust(3, ti->Kido, 0, (RECT*)0x0);
        if (Fade_status(3) != 0)
        {
            Snd_se_stad(0x4060000, (VECTOR*)0x0);
            ti->Kido = -1;
            ti->Add = 0;
            ti->Sub_rtn0 = 1;
        }
        break;
    }
    if ((G.Padd1_trg & (PAD_START | PAD_L2 | PAD_R2 | PAD_L1 | PAD_R1 | PAD_TRIANGLE | PAD_CIRCLE | PAD_X | PAD_SQUARE | PAD_SELECT)) != 0)
    {
        Snd_se_stad(0x4060000, (VECTOR*)0x0);
        ti->Add = -0x1000;
        ti->Sub_rtn0++;
        if (ti->Kido == 0)
        {
            ti->Kido = 0x5A00;
        }
    }
}

static VOID Spy_sel(VOID)
{
    TITLE_WORK* ti = &Ti;

    ti->Kido += ti->Add;
    Fade_adjust(3, ti->Kido, 0, (RECT*)0x0);
    if (Fade_status(3) != 0)
    {
        ti->Add = 0;
        ti->Kido = -1;
    }
    if (((G.Key_trg & KEY_CONFIRM) != 0) || ((G.Padd_trg & PAD_START) != 0))
    {
        if (Fade_status(3) != 0)
        {
            if (ti->Cur == 0)
            {
                ti->Main_rtn = 2;
                ti->Sub_rtn0 = 3;
                G.System_flg |= SYS_NEW_GAME;
                if ((G.System_flg & SYS_TOFU_SURVIVOR) != 0)
                {
                    Pad_vib_set0(7, 0);
                    Pad_vib_set1(9, 0xFF, 0);
                    Pad_vib_fade_set(4, 0xFF, 0x3C, 10);
                    Pad_vib_set1(0x14, 0x78, 0x1E);
                    Pad_vib_fade_set(0x10, 0x78, 0x32, 0x32);
                }
                else
                {
                    Pad_vib_set0(7, 0);
                    Pad_vib_set1(9, 0xFF, 0);
                    Pad_vib_fade_set(4, 0xFF, 0x3C, 10);
                }
                Snd_se_stad(0x4000000, (VECTOR*)0x0);
                Fade_set(0x100, -0x800, 7, 1);
                while (Fade_status(0) == 0)
                {
                    Title_logo_disp(0x80, 0x80, 0);
                    Moji_spy_disp();
                    Task_sleep(1);
                }
                Fade_set(0x200, 0x80, 7, 1);
            }
            else
            {
                ti->Main_rtn = 1;
                Snd_se_stad(0x4050000, (VECTOR*)0x0);
                G.System_flg &= ~SYS_TIMER;
                G.System_flg &= ~SYS_TOFU_SURVIVOR;
                Fade_set(0x200, 0x1800, 7, 1);
            }
            Fade_adjust(0, 0x200, 0x101010, (RECT*)0x0);
            while (Fade_status(0) == 0)
            {
                Title_logo_disp(0x80, 0x80, 0);
                Moji_spy_disp();
                Task_sleep(1);
            }
            Fade_set(0x200, 0, 7, 1);
            Fade_adjust(0, 0x7FFF, 0xFFFFFF, (RECT*)0x0);
            Task_sleep(1);
            if (ti->Cur != 0)
            {
                Snd_sys_core_set(17, 0);
            }
            Title_bg_reload();
            return;
        }
        ti->Add = -0x1000;
    }
    Title_disp_flicker();
    if (((G.Padd1_trg & PAD_UP) != 0) && (ti->Cur == 1))
    {
        Snd_se_stad(0x4040000, (VECTOR*)0x0);
        ti->Cur = 0;
    }
    if (((G.Padd1_trg & PAD_DOWN) != 0) && (ti->Cur == 0))
    {
        Snd_se_stad(0x4040000, (VECTOR*)0x0);
        ti->Cur = 1;
    }
    ti->Moji_kido += 16;
    if (ti->Moji_kido >= 0x80)
    {
        ti->Moji_kido = 0x80;
    }
    ti->Moji_kido2 += 16;
    if (ti->Moji_kido2 >= 0x80)
    {
        ti->Moji_kido2 = 0x80;
    }
    Title_logo_disp(ti->Moji_kido2, ti->Moji_kido, 1);
    Moji_spy_disp();
}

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
    Fade_adjust(0, 0, 0, (RECT*)0x0);
    while (1)
    {
        fade_sts = Fade_status(0);
        if (fade_sts != 0)
        {
            break;
        }
        Task_sleep(1);
    }
    for (i = 0; i < 2; i++)
    {
        for (j = 0; j < 2; j++)
        {
            USHORT tpage;
            SetTile(&Info_tile[i][j]);
            SetSemiTrans(&Info_tile[i][j], 1);
            tpage = GetTPage(1, 2, 0x200, 0);
            SetDrawMode(&Frame_d[i][j], 0, 0, (ULONG)tpage, (RECT*)0x0);
        }
    }
    // re-entered by goto below instead of looping; move_cnt is first assigned in state 1
Title_info_restart:
    {
        Fade_set(0x200, -0x554, 7, 0);
        Fade_adjust(0, 0, 0, (RECT*)0x0);
        side = 0;
        ofs_x = 0;
        state = 0;
        choice = 0;
        while (1)
        {
            switch (state)
            {
            case 0:
                fade_sts = Fade_status(0);
                if (fade_sts != 0)
                {
                    state = 1;
                }
                break;
            case 1:
                move_cnt = 8;
                if ((side == 0) && ((G.Padd1_trg & PAD_RIGHT) != 0))
                {
                    Snd_se_stad(0x4040000, (VECTOR*)0x0);
                    state = 2;
                }
                if ((side == 1) && ((G.Padd1_trg & PAD_LEFT) != 0))
                {
                    Snd_se_stad(0x4040000, (VECTOR*)0x0);
                    state = 3;
                }
                if (((G.Key_trg & KEY_CONFIRM) != 0) || ((G.Padd_trg & PAD_START) != 0))
                {
                    if (side == 0)
                    {
                        Snd_se_stad(0x4060000, (VECTOR*)0x0);
                        choice = 1;
                    }
                    else
                    {
                        Snd_se_stad(0x4060000, (VECTOR*)0x0);
                        choice = 2;
                    }
                    state = 4;
                }
                if ((G.Key_trg & KEY_CANCEL) != 0)
                {
                    Snd_se_stad(0x4050000, (VECTOR*)0x0);
                    Ti.Main_rtn = 1;
                    state = 4;
                }
                break;
            case 2:
                side = 1;
                ofs_x = 0x94 - (0x94 * move_cnt * move_cnt * move_cnt * move_cnt) / 0x1000;
                move_cnt--;
                if (move_cnt < 0)
                {
                    state = 0;
                }
                break;
            case 3:
                side = 0;
                ofs_x = (0x94 * move_cnt * move_cnt * move_cnt * move_cnt) / 0x1000;
                move_cnt--;
                if (move_cnt < 0)
                {
                    state = 0;
                }
                break;
            case 4:
                Fade_set(0x200, 0x555, 7, 0);
                Fade_adjust(0, 0, 0, (RECT*)0x0);
                state = 5;
                /* fall through */
            case 5:
                fade_sts = Fade_status(0);
                if (fade_sts != 0)
                {
                    Bg_set_mode(2, 0);
                    switch (choice)
                    {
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
                while ((G.System_flg & SYS_STR_MOVIE) != 0)
                {
                    Task_sleep(1);
                }
                Bg_set_mode(0, 0);
                Fade_adjust(0, 0x7FFF, 0xFFFFFF, (RECT*)0x0);
                goto Title_info_restart;
            }
            Info_tile[G.Cbuf_id][0].w = ofs_x + 0x14;
            Info_tile[G.Cbuf_id][1].x0 = ofs_x + 0x98;
            Info_tile[G.Cbuf_id][1].w = 0xA8 - ofs_x;
            for (i = 0; i < 2; i++)
            {
                AddPrim(G.pOt1 + 1, &Info_tile[G.Cbuf_id][i]);
                AddPrim(G.pOt1 + 1, &Frame_d[G.Cbuf_id][i]);
            }
            Task_sleep(1);
        }
    }
}

VOID Init_tbl_load(VOID)
{
    register GLOBAL* pG = &G;
    UCHAR (*Init_tbl)[0x798] = (UCHAR (*)[0x798])0x8018D270;  // save-data init table buffer

    G.pFree_work = (UCHAR*)0x8011A000;  // Tex_tim_buf
    Cd_read(INIT_TBL_DAT, (ULONG*)Init_tbl, 0, (UCHAR*)"Init tbl");
    memcpy16((ULONG*)&pG->SaveData, (ULONG*)Init_tbl[G.Dummy8[1]], 0x798);
}

VOID Moji_set_work(VOID)
{
    register ULONG i;
    register ULONG j;
    USHORT tpage;
    SPRT* p;
    TITLE_PRIM* pp;
    DR_MODE* dr;

    for (j = 0; j < 2; j++)
    {
        for (i = 0; i < 0x3E; i++)
        {
            pp = &Title_prim[i];
            p = &pp->Spr[j];
            dr = &pp->Dr[j];
            *(UINT*)&p->r0 = 0x808080;  // r0, g0, b0 = 0x80, code = 0, in one store
            p->x0 = Moji_work_tbl[i].x;
            p->y0 = Moji_work_tbl[i].y;
            p->w  = Moji_work_tbl[i].w;
            p->h  = Moji_work_tbl[i].h;
            p->u0 = Moji_work_tbl[i].u;
            p->v0 = Moji_work_tbl[i].v;
            p->clut = (Moji_work_tbl[i].clut_y + 0x1E0) * 0x40;
            SetSprt(p);
            SetSemiTrans(p, (ULONG)Moji_work_tbl[i].flag);
            tpage = GetTPage(1, (ULONG)Moji_work_tbl[i].rate, (ULONG)Moji_work_tbl[i].clut_x << 6, 0);
            SetDrawMode(dr, 0, 0, (ULONG)tpage, (RECT*)0x0);
        }
    }
    if ((G.System_flg & SYS_TOFU_SURVIVOR) != 0)
    {
        TITLE_PRIM* pt = Title_prim;
        pt[34].Spr[0].x0 += 0x10;
        pt[34].Spr[0].y0 = pt[34].Spr[0].y0 + -4;
        pt[34].Spr[1].x0 += 0x10;
        pt[34].Spr[1].y0 = pt[34].Spr[1].y0 + -4;
    }
}

VOID Moji_SelectMode(ULONG Mode, ULONG No, ULONG Dis, ULONG Flg)
{
    ULONG row_idx;
    ULONG col_idx;
    ULONG move_pos;
    UCHAR kido_save;
    CHAR disp_col;
    SPRT* p;

    if (Flg != 0)
    {
        move_pos = Ti.Moji_move_cnt;
    }
    else
    {
        move_pos = 8 - Ti.Moji_move_cnt;
    }
    for (row_idx = 0; row_idx < 4; row_idx++)
    {
        for (col_idx = 0; col_idx < 2; col_idx++)
        {
            p = &Title_prim[row_idx * 2 + col_idx].Spr[G.Cbuf_id];
            p->y0 = Moji_work_tbl[row_idx * 2 + col_idx].y;
            p->b0 = 0x80;
            p->g0 = 0x80;
            p->r0 = 0x80;
            if (Ti.Moji_move_cnt != 0)
            {
                if (row_idx == No)
                {
                    if (Flg != 0)
                    {
                        p->y0 -= Dis * move_pos * move_pos * move_pos * move_pos >> 0xC;
                    }
                    else
                    {
                        p->y0 -= Dis - (Dis * move_pos * move_pos * move_pos * move_pos >> 0xC);
                    }
                }
                else
                {
                    kido_save = Ti.Moji_kido;
                    p->b0 = kido_save;
                    p->g0 = kido_save;
                    p->r0 = kido_save;
                }
            }
            // the column test and cell expression are kept even though both arms are equal here
            if (row_idx == Mode)
            {
                if (Ti.Moji_move_cnt == 8)
                {
                    if (col_idx == 0)
                    {
                        Title_prim[row_idx * 2 + col_idx].Spr[G.Cbuf_id].clut = 0x7F80;
                    }
                    else
                    {
                        Title_prim[row_idx * 2 + col_idx].Spr[G.Cbuf_id].clut = 0x7F80;
                    }
                }
                else
                {
                    if (col_idx == 0)
                    {
                        Title_prim[row_idx * 2 + col_idx].Spr[G.Cbuf_id].clut = 0x7F80;
                    }
                    else
                    {
                        Title_prim[row_idx * 2 + col_idx].Spr[G.Cbuf_id].clut = 0x7F80;
                    }
                    disp_col = Ti.Disp_cnt + 0x80;
                    p->b0 = disp_col;
                    p->g0 = disp_col;
                    p->r0 = disp_col;
                }
            }
            else
            {
                Title_prim[row_idx * 2 + col_idx].Spr[G.Cbuf_id].clut = 0x7F8C;
            }
            AddPrim(G.pOt1 + 1, p);
            AddPrim(G.pOt1 + 1, (VOID*)&Title_prim[row_idx * 2 + col_idx].Dr[G.Cbuf_id]);
        }
    }
}

static VOID Moji_mode_disp(LONG Mode)
{
    register ULONG i;
    register ULONG j;
    register LONG k;
    register SPRT* pSp;
    UCHAR kido;
    CHAR disp_col;
    LONG cell;
    LONG ofs;

    for (i = 0; i < 3; i++)
    {
        for (j = 0; j < 2; j++)
        {
            cell = j + 8;
            pSp = &Title_prim[i * 2 + cell].Spr[G.Cbuf_id];
            kido = Ti.Moji_kido2;
            pSp->b0 = kido;
            pSp->g0 = kido;
            pSp->r0 = kido;
        }
    }
    // the column test and cell expression are kept even though both arms are equal here; row is only set for Mode 0 and 1
    for (j = 0; j < 2; j++)
    {
        switch (Mode)
        {
        case 0:
            if (Ti.Rookie_flg == 1)
            {
                Title_prim[j + 8].Spr[G.Cbuf_id].clut = 0x7F8C;
                if (j == 0)
                {
                    Title_prim[j + 10].Spr[G.Cbuf_id].clut = 0x7F80;
                }
                else
                {
                    Title_prim[j + 10].Spr[G.Cbuf_id].clut = 0x7F80;
                }
                k = 1;
            }
            else
            {
                Title_prim[j + 10].Spr[G.Cbuf_id].clut = 0x7F8C;
                if (j == 0)
                {
                    Title_prim[j + 8].Spr[G.Cbuf_id].clut = 0x7F80;
                }
                else
                {
                    Title_prim[j + 8].Spr[G.Cbuf_id].clut = 0x7F80;
                }
                k = 0;
            }
            Title_prim[j + 12].Spr[G.Cbuf_id].clut = 0x7F8C;
            break;
        case 1:
            Title_prim[j + 8].Spr[G.Cbuf_id].clut = 0x7F8C;
            Title_prim[j + 10].Spr[G.Cbuf_id].clut = 0x7F8C;
            if (j == 0)
            {
                Title_prim[j + 12].Spr[G.Cbuf_id].clut = 0x7F80;
            }
            else
            {
                Title_prim[j + 12].Spr[G.Cbuf_id].clut = 0x7F8C;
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
    for (i = 0; i < 3; i++)
    {
        for (j = 0, ofs = i * 2; j < 2; j++)
        {
            LONG c3 = j + 8;

            AddPrim(G.pOt1 + 1, (VOID*)&Title_prim[ofs + c3].Spr[G.Cbuf_id]);
            AddPrim(G.pOt1 + 1, (VOID*)&Title_prim[ofs + c3].Dr[G.Cbuf_id]);
        }
    }
}

VOID Moji_Game_mode(register ULONG Mode)
{
    register ULONG i;
    register ULONG j;
    register ULONG k;
    register SPRT* pSp;
    UCHAR kido;
    CHAR disp_col;
    LONG cell;
    LONG ofs;

    for (i = 0; i < 2; i++)
    {
        for (j = 0; j < 2; j++)
        {
            cell = j + 14;
            pSp = &Title_prim[i * 2 + cell].Spr[G.Cbuf_id];
            kido = Ti.Moji_kido2;
            pSp->b0 = kido;
            pSp->g0 = kido;
            pSp->r0 = kido;
        }
    }
    // the column test and cell expression are kept even though both arms are equal here; row is only set for Mode 0 and 1
    for (j = 0; j < 2; j++)
    {
        switch (Mode)
        {
        case 0:
            if (j == 0)
            {
                Title_prim[j + 14].Spr[G.Cbuf_id].clut = 0x7F80;
            }
            else
            {
                Title_prim[j + 14].Spr[G.Cbuf_id].clut = 0x7F80;
            }
            k = 0;
            Title_prim[j + 16].Spr[G.Cbuf_id].clut = 0x7F8C;
            break;
        case 1:
            Title_prim[j + 14].Spr[G.Cbuf_id].clut = 0x7F8C;
            if (j == 0)
            {
                Title_prim[j + 16].Spr[G.Cbuf_id].clut = 0x7F80;
            }
            else
            {
                Title_prim[j + 14].Spr[G.Cbuf_id].clut = 0x7F80;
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
    for (i = 0; i < 2; i++)
    {
        for (j = 0, ofs = i * 2; j < 2; j++)
        {
            LONG c3 = j + 14;

            AddPrim(G.pOt1 + 1, (VOID*)&Title_prim[ofs + c3].Spr[G.Cbuf_id]);
            AddPrim(G.pOt1 + 1, (VOID*)&Title_prim[ofs + c3].Dr[G.Cbuf_id]);
        }
    }
}

VOID Moji_Sound(register ULONG Mode)
{
    register ULONG i;
    register ULONG j;
    register ULONG k;
    register SPRT* pSp;
    UCHAR kido;
    CHAR disp_col;
    LONG cell;
    LONG ofs;

    for (i = 0; i < 3; i++)
    {
        for (j = 0; j < 2; j++)
        {
            cell = j + 18;
            pSp = &Title_prim[i * 2 + cell].Spr[G.Cbuf_id];
            kido = Ti.Moji_kido2;
            pSp->b0 = kido;
            pSp->g0 = kido;
            pSp->r0 = kido;
        }
    }
    // the column test and cell expression are kept even though both arms are equal here
    for (j = 0; j < 2; j++)
    {
        if (Mode == 0)
        {
            if ((G.Sound_mode & 1) != 0)
            {
                Title_prim[j + 18].Spr[G.Cbuf_id].clut = 0x7F8C;
                if (j == 0)
                {
                    Title_prim[j + 20].Spr[G.Cbuf_id].clut = 0x7F80;
                }
                else
                {
                    Title_prim[j + 20].Spr[G.Cbuf_id].clut = 0x7F80;
                }
                k = 1;
            }
            else
            {
                if (j == 0)
                {
                    Title_prim[j + 18].Spr[G.Cbuf_id].clut = 0x7F80;
                }
                else
                {
                    Title_prim[j + 18].Spr[G.Cbuf_id].clut = 0x7F80;
                }
                k = 0;
                Title_prim[j + 20].Spr[G.Cbuf_id].clut = 0x7F8C;
            }
            Title_prim[j + 22].Spr[G.Cbuf_id].clut = 0x7F8C;
        }
        else
        {
            Title_prim[j + 18].Spr[G.Cbuf_id].clut = 0x7F8C;
            Title_prim[j + 20].Spr[G.Cbuf_id].clut = 0x7F8C;
            if (j == 0)
            {
                Title_prim[j + 22].Spr[G.Cbuf_id].clut = 0x7F80;
            }
            else
            {
                Title_prim[j + 22].Spr[G.Cbuf_id].clut = 0x7F8C;
            }
            k = 2;
        }
    }
    pSp = &Title_prim[k * 2 + 18].Spr[G.Cbuf_id];
    disp_col = Ti.Moji_kido2 + Ti.Disp_cnt;
    pSp->b0 = disp_col;
    pSp->g0 = disp_col;
    pSp->r0 = disp_col;
    for (i = 0; i < 3; i++)
    {
        for (j = 0, ofs = i * 2; j < 2; j++)
        {
            LONG c3 = j + 18;

            AddPrim(G.pOt1 + 1, (VOID*)&Title_prim[ofs + c3].Spr[G.Cbuf_id]);
            AddPrim(G.pOt1 + 1, (VOID*)&Title_prim[ofs + c3].Dr[G.Cbuf_id]);
        }
    }
}

static VOID Moji_spy_disp(VOID)
{
    register ULONG i;
    register ULONG j;
    register SPRT* pSp;
    CHAR disp_col;

    // deliberately empty
    for (i = 0; i < 2; i++)
    {
        for (j = 0; j < 2; j++)
        {
        }
    }

    for (i = 0; i < 2; i++)
    {
        for (j = 0; j < 2; j++)
        {
            pSp = &Title_prim[i * 2 + 25 + j].Spr[G.Cbuf_id];
            pSp->b0 = 0x80;
            pSp->g0 = 0x80;
            pSp->r0 = 0x80;
            // the column test and cell expression are kept even though both arms are equal here
            if (i == Ti.Cur)
            {
                if (j == 0)
                {
                    Title_prim[i * 2 + 25 + j].Spr[G.Cbuf_id].clut = 0x7F80;
                }
                else
                {
                    Title_prim[i * 2 + 25 + j].Spr[G.Cbuf_id].clut = 0x7F80;
                }
                disp_col = Ti.Disp_cnt + 0x80;
                pSp->b0 = disp_col;
                pSp->g0 = disp_col;
                pSp->r0 = disp_col;
            }
            else
            {
                Title_prim[i * 2 + 25 + j].Spr[G.Cbuf_id].clut = 0x7F8C;
            }
            AddPrim(G.pOt1 + 1, (VOID*)&Title_prim[i * 2 + 25 + j].Spr[G.Cbuf_id]);
            AddPrim(G.pOt1 + 1, (VOID*)&Title_prim[i * 2 + 25 + j].Dr[G.Cbuf_id]);
        }
    }
}

static VOID Title_logo_disp(ULONG Kido_a, ULONG Kido_b, LONG Semi_trans)
{
    SPRT* pPrim;
    ULONG cnt;

    cnt = 0;
    do
    {
        pPrim = &Title_prim[cnt + 30].Spr[G.Cbuf_id];
        pPrim->r0 = pPrim->g0 = pPrim->b0 = Kido_a;
        SetSemiTrans(pPrim, Semi_trans);
        AddPrim(G.pOt1 + 2, pPrim);
        AddPrim(G.pOt1 + 2, (VOID*)&Title_prim[cnt + 30].Dr[G.Cbuf_id]);
        cnt++;
    } while (cnt < 4);
    pPrim = &Title_prim[34].Spr[G.Cbuf_id];
    pPrim->r0 = pPrim->g0 = pPrim->b0 = Kido_b;
    AddPrim(G.pOt1 + 2, pPrim);
    AddPrim(G.pOt1 + 2, (VOID*)&Title_prim[34].Dr[G.Cbuf_id]);
}

// --- static display helpers ---

VOID Moji_License(VOID)
{
    // ppOt/ppPrim: reloaded once per AddPrim call below
    ULONG** ppOt = &G.pOt1;
    TITLE_PRIM** ppPrim = &Ti.Prim;

    AddPrim(*ppOt + 1, (VOID*)&(*ppPrim)[29].Spr[G.Cbuf_id]);
    AddPrim(*ppOt + 1, (VOID*)&(*ppPrim)[29].Dr[G.Cbuf_id]);
    Moji_Sample();
}

VOID Moji_Sample(VOID)
{
    // ppOt/ppPrim: reloaded once per AddPrim call below
    ULONG** ppOt = &G.pOt1;
    TITLE_PRIM** ppPrim = &Ti.Prim;

    AddPrim(*ppOt + 1, (VOID*)&(*ppPrim)[24].Spr[G.Cbuf_id]);
    AddPrim(*ppOt + 1, (VOID*)&(*ppPrim)[24].Dr[G.Cbuf_id]);
}

static VOID Title_bg_disp(VOID)
{
    // moves the three Title_prim tiles 35-37 up by 0x2E pixels (y0 = Ti.Bg_y + 0x4C, Bg_y 0 to -0x2E) while
    // Ti.Bg_cnt counts down, then (Bg_cnt < 0 and Main.Fade[0].Kido < 1) steps the two fade levels
    // Ti.Fade_val / Ti.Fade_val2 and queues the sprite pairs 38/39 and 40/41 with those brightness values
    TITLE_PRIM* pPrim;
    TITLE_PRIM* pP;
    LONG tmp_i;

    if (Ti.Tile_kido != 0)
    {
        Ti.Tile_kido = Ti.Tile_kido + -2;
    }
    if (-1 < Ti.Bg_cnt)
    {
        Ti.Bg_cnt--;
        tmp_i = Ti.Bg_cnt;
        Ti.Bg_y = (SHORT)((tmp_i * 0x2E * tmp_i) / 0x1E4) + -0x2E;
    }
    Title_prim[35].Spr[G.Cbuf_id].y0 = Ti.Bg_y + 0x4C;
    Title_prim[36].Spr[G.Cbuf_id].y0 = Ti.Bg_y + 0x4C;
    Title_prim[37].Spr[G.Cbuf_id].y0 = Ti.Bg_y + 0x4C;
    AddPrim(G.pOt0 + 3, (VOID*)&Title_prim[35].Spr[G.Cbuf_id]);
    AddPrim(G.pOt0 + 3, (VOID*)&Title_prim[35].Dr[G.Cbuf_id]);
    AddPrim(G.pOt0 + 3, (VOID*)&Title_prim[36].Spr[G.Cbuf_id]);
    AddPrim(G.pOt0 + 3, (VOID*)&Title_prim[36].Dr[G.Cbuf_id]);
    AddPrim(G.pOt0 + 3, (VOID*)&Title_prim[37].Spr[G.Cbuf_id]);
    AddPrim(G.pOt0 + 3, (VOID*)&Title_prim[37].Dr[G.Cbuf_id]);
    if ((Ti.Bg_cnt < 0) && (Main.Fade[0].Kido < 1))
    {
        if (Ti.Fade_val < 0x100)
        {
            Ti.Fade_val += (USHORT)Ti.Fade_add;
            if (Ti.Fade_val2 < 0x80)
            {
                Ti.Fade_val2 += (USHORT)Ti.Fade_add;
            }
            if (Ti.Fade_val == 0x100)
            {
                Ti.Fade_val = 0xFF;
                Ti.Fade_add = -4;
            }
        }
        if ((Ti.Fade_add < 0) && (Ti.Fade_val == 0x7F))
        {
            Ti.Fade_add = 0;
            Ti.Fade_val = 0x80;
            Ti.Fade_val2 = 0x80;
        }
    }
    pPrim = Title_prim;
    pP = &pPrim[38];
    if (Ti.Fade_val > 0)
    {
        pP->Spr[G.Cbuf_id].r0 = pP->Spr[G.Cbuf_id].g0 = pP->Spr[G.Cbuf_id].b0 = (UCHAR)Ti.Fade_val;
        pPrim[39].Spr[G.Cbuf_id].r0 = pPrim[39].Spr[G.Cbuf_id].g0 = pPrim[39].Spr[G.Cbuf_id].b0 = (UCHAR)Ti.Fade_val;
        AddPrim(G.pOt0 + 2, (VOID*)&Title_prim[38].Spr[G.Cbuf_id]);
        AddPrim(G.pOt0 + 2, (VOID*)&Title_prim[39].Spr[G.Cbuf_id]);
        AddPrim(G.pOt0 + 2, (VOID*)&Title_prim[38].Dr[G.Cbuf_id]);
    }
    if (Ti.Fade_val2 > 0)
    {
        pPrim[40].Spr[G.Cbuf_id].r0 = pPrim[40].Spr[G.Cbuf_id].g0 = pPrim[40].Spr[G.Cbuf_id].b0 = (UCHAR)Ti.Fade_val2;
        pPrim[41].Spr[G.Cbuf_id].r0 = pPrim[41].Spr[G.Cbuf_id].g0 = pPrim[41].Spr[G.Cbuf_id].b0 = (UCHAR)Ti.Fade_val2;
        AddPrim(G.pOt0 + 3, (VOID*)&Title_prim[40].Spr[G.Cbuf_id]);
        AddPrim(G.pOt0 + 3, (VOID*)&Title_prim[41].Spr[G.Cbuf_id]);
        AddPrim(G.pOt0 + 3, (VOID*)&Title_prim[40].Dr[G.Cbuf_id]);
    }
}

static VOID Title_moji_tile(VOID)
{
    // sets the brightness of the two Moji_tile_tbl tiles of the current frame buffer (row 0's
    // [Cbuf_id] and row 1's [Cbuf_id]) and queues them, plus the DR_MODE packet of Ti.Moji0,
    // when Ti.Tile_kido is positive
    UCHAR bright;
    ULONG cbuf_idx;
    TILE* pTile0;
    TILE* pTile2;
    tagGLOBAL* pg;

    pg = &G;
    cbuf_idx = (ULONG)pg->Cbuf_id;
    pTile0 = &Moji_tile_tbl[0][cbuf_idx];
    pTile2 = &Moji_tile_tbl[1][cbuf_idx];
    bright = (UCHAR)Ti.Tile_kido;
    pTile2->r0 = bright;
    pTile2->g0 = bright;
    pTile2->b0 = bright;
    pTile0->r0 = bright;
    pTile0->g0 = bright;
    pTile0->b0 = bright;
    if (0 < Ti.Tile_kido)
    {
        AddPrim(pg->pOt0 + 4, pTile0);
        AddPrim(pg->pOt0 + 4, pTile2);
        SetDrawMode((DR_MODE*)(&Ti.Moji0 + pg->Cbuf_id), 0, 0, 200, (RECT*)0x0);
        AddPrim(pg->pOt0 + 4, &Ti.Moji0 + pg->Cbuf_id);
    }
}

VOID Title_game_init(VOID)
{
    register tagGLOBAL* g;

    Game.Doordemo_flg = DOORDEMO_PLAYER_RESET;
    Ex_demo_skip = 1;
    Main.Scrl_type = 0;
    Bg_set_mode(2, 0);
    Fade_off(0);
    g = &G;
    g->SaveData.Stereo = (g->SaveData.Stereo | G.Sound_mode) & 1;
    if ((LONG)G.Status_flg < 0)
    {
        G.Dummy8[1] = 2;
    }
    else
    {
        G.Dummy8[1] = 0;
    }
    if ((G.Status_flg & STAT_SCENARIO_B) != 0)
    {
        g->Dummy8[1]++;
    }
    if ((G.System_flg & SYS_TIMER) != 0)
    {
        g->Dummy8[1] = 4;
        G.Status_flg |= STAT_SPECIAL_RUN;
    }
    if ((G.System_flg & SYS_EX_BATTLE) != 0)
    {
        g->Dummy8[1] = 5;
    }
    if ((G.System_flg & (SYS_EX_BATTLE | SYS_NEW_GAME)) == (SYS_EX_BATTLE | SYS_NEW_GAME))
    {
        Task_lexecute(1, 3);
    }
    Task_sleep(1);
    if ((G.System_flg & (SYS_EX_BATTLE | SYS_DEMO_MODE | SYS_TIMER)) == 0)
    {
        Task_lexecute(1, 5);
        Task_sleep(1);
    }
    if ((G.System_flg & SYS_NEW_GAME) != 0)
    {
        if ((G.System_flg & SYS_TIMER) != 0)
        {
            Mess_set(0xB40000, 0x4C02, (ULONG)&Open_msg_00[Open_msg_ptr[4]], 0);
        }
        else if ((G.System_flg & SYS_EX_BATTLE) == 0)
        {
            Mess_set(0xB40000, 0x4C02, (ULONG)&Open_msg_00[Open_msg_ptr[0]], 0);
        }
    }
    else
    {
        if ((G.System_flg & SYS_EX_BATTLE) != 0)
        {
            Mess_set(0xB40000, 0x4C02, (ULONG)&Open_msg_00[Open_msg_ptr[5]], 0);
        }
        else if ((G.System_flg & SYS_DEMO_MODE) != 0)
        {
            Mess_set(0xB40000, 0x4C02, (ULONG)&Open_msg_00[Open_msg_ptr[3]], 0);
        }
        else if ((ULONG)(g->SaveData.Save_area - 0xF) < 2)
        {
            if ((G.Status_flg & STAT_SCENARIO_B) == 0)
            {
                Mess_set(0xB40000, 0x4C02, (ULONG)&Open_msg_00[Open_msg_ptr[0]], 0);
            }
            else
            {
                Mess_set(0xB40000, 0x4C02, (ULONG)&Open_msg_00[Open_msg_ptr[1]], 0);
            }
        }
        else
        {
            Mess_set(0xB40000, 0x4C02, (ULONG)&Open_msg_00[Open_msg_ptr[2]], 0);
        }
    }
    if ((G.System_flg & SYS_NEW_GAME) != 0)
    {
        if ((G.System_flg & SYS_EASY_MODE) != 0)
        {
            G.Status_flg |= STAT_EASY_MODE;
        }
        Init_tbl_load();
        if ((G.System_flg & SYS_TIMER) != 0)
        {
            g->SaveData.Stage_no = 2;
            g->SaveData.Room_no = 4;
            g->SaveData.Cut_no = 3;
            g->Player.Pos_x = -0x1CFF;
            g->Player.Pos_y = 0;
            g->Player.Pos_z = -0x5FAC;
            g->Player.Cdir_y = 0x800;
            g->Player.nFloor = 0;
            if ((G.System_flg & SYS_TOFU_SURVIVOR) != 0)
            {
                g->Player.Id = 13;
                g->Player.Life = 400;
            }
            else
            {
                g->Player.Id = 12;
                g->Player.Life = 200;
            }
        }
        else if ((G.System_flg & SYS_EX_BATTLE) != 0)
        {
            g->SaveData.Player_life = (SHORT)*(Ex_battle_life + (ULONG)g->Player.Id);
            g->SaveData.Dummy[1] = (USHORT)g->ExData[1];
            g->SaveData.Sce_timer = Ti.Ex_cur + 1;
            Memcpy(g->SaveData.ExData3 + 8, g->ExData + 4, 0x3C);
            g->SaveData.Stage_no = 5;
            g->Font_type = 9;
            g->SaveData.Room_no = 0x12;
            g->SaveData.Cut_no = 1;
            g->Player.Pos_x = -0x450A;
            g->Player.Pos_z = -0x1EF3;
            g->Player.Cdir_y = -0x6AB;
            g->Player.Pos_y = 0;
            g->Player.nFloor = 0;
            g->Player.Life = 200;
            Sce_rnd_item_set();
        }
        else
        {
            if ((G.Status_flg & STAT_SCENARIO_B) == 0)
            {
                g->Player.Pos_x = 0x4972;
                g->Player.Pos_z = -0xC5C;
                g->SaveData.Stage_no = 0;
                g->SaveData.Room_no = 0;
                g->SaveData.Cut_no = 0;
                g->Player.Pos_y = 0;
                g->Player.Cdir_y = 0x800;
                g->Player.nFloor = 0;
            }
            else
            {
                g->SaveData.Room_no = 4;
                g->Player.Pos_x = -0x4600;
                g->Player.Pos_z = -0x54DA;
                g->SaveData.Stage_no = 0;
                g->SaveData.Cut_no = 0;
                g->Player.Pos_y = 0;
                g->Player.Cdir_y = 400;
                g->Player.nFloor = 0;
            }
            g->SaveData.Dummy[0] = 200;
            g->SaveData.Dummy1[1] = 0;
            g->Player.Id = 0;
            if ((LONG)G.Status_flg < 0)
            {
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
    }
    else
    {
        if ((G.System_flg & SYS_DEMO_MODE) != 0)
        {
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
            // floor number: signed height divided by -0x708 (1800)
            g->Player.nFloor = demo_tbl0.Pos_y / -0x708;
            Memcpy(g->SaveData.Item_work, demo_tbl0.Item_wk, 0x2C);
            g->SaveData.Pl_life = 200;
            g->Player.Life = g->SaveData.Pl_life;
            Main.Padoff_stop_flg[1][1] = 0;
            Key_idx_last_2 = g->SaveData.Key_idx;
            g->SaveData.Key_idx = demo_tbl0.Key_idx;
        }
        else
        {
            g->Player.Id = g->SaveData.Pl_id;
            g->Player.Pos_x = (LONG)g->SaveData.Pl_pos_x;
            g->Player.Pos_y = (LONG)g->SaveData.Pl_pos_y;
            g->Player.Pos_z = (LONG)g->SaveData.Pl_pos_z;
            g->Player.Cdir_y = g->SaveData.Dummy0;
            g->Player.Life = g->SaveData.Pl_life;
            // floor number: signed height divided by -0x708 (1800)
            g->Player.nFloor = g->SaveData.Pl_pos_y / -0x708;
            if ((G.System_flg & SYS_EX_BATTLE) != 0)
            {
                g->Font_type = 9;
            }
        }
        g->SaveData.Room_no_old = 0xFF;
    }
    Status_init_m();
    if ((g->Sound_mode & 0x20) != 0)
    {
        g->SaveData.Weapon_mugen |= 0xFFFFDF00;
    }
    else
    {
        g->SaveData.Weapon_mugen &= 0x2001;
    }
    // a Dummy8[1] value outside 0..5, or an Ex battle life class outside 0..3, simply skips the
    // call and falls through to Snd_sys_init_sub2() below; there is no default case either place
    switch (g->Dummy8[1])
    {
    case 0:
    case 1:
        Snd_sys_core_set(0, 4);
        break;
    case 2:
    case 3:
        Snd_sys_core_set(1, 4);
        break;
    case 4:
        if ((G.System_flg & SYS_TOFU_SURVIVOR) != 0)
        {
            Snd_sys_core_set(13, 4);
        }
        else
        {
            Snd_sys_core_set(12, 4);
        }
        break;
    case 5:
        switch (Ex_battle_life[g->Player.Id])
        {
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
    g->pEnemy[0] = (ENEMY_WORK*)&g->Player;
    g->Player.Be_flg = 1;
    g->pFree_work = g->pFree_work_head;
    SetSpadStack();
    Player_set((ENEMY_WORK*)&g->Player);
    ResetSpadStack();
    Spl_set();
    Kage_work_init();
    Kage_work9_init();
    Sce_test_init();
    Set_room();
    while ((Moji.Mess_flg & 0x80) != 0)
    {
        Task_sleep(1);
    }
    G.System_flg |= SYS_IN_GAME;
    g->Game_time_offset = VSync(-1);
    Main.Vloop = 2;
    Bg_set_mode(0, 0);
    Main.Bg_chg_flg = 1;
    Cut_change((LONG)g->SaveData.Cut_no);
    Cut_check(1);
    Ex_demo_skip = 0;
}

static VOID Title_disp_flicker(VOID)
{
    Ti.Disp_cnt += Ti.Disp_add;
    if ((Ti.Disp_cnt == 0) || (0x30 < Ti.Disp_cnt))
    {
        Ti.Disp_add *= -1;
    }
}
