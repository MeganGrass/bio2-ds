/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\MEM_CARD.C
 */

#include "DEF\TYPES.H"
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
#include "DEF\CONTROLLER.H"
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
#include "DEF\FILECODE.H"
#include "DEF\FLAG.H"

// Mess_text through Mcard are declared inline here, rather than grouped as a separate
// data block, to match the original emission order of this overlay's .rdata/.bss.

UCHAR Mess_text[1092] =
{
    0x20, 0x4B, 0x00, 0x4A, 0x4B, 0x50, 0x00, 0x4F, 0x3D, 0x52, 0x41, 0xFE, 0x00, 0x20, 0x4B, 0x00,
    0x4A, 0x4B, 0x50, 0x00, 0x48, 0x4B, 0x3D, 0x40, 0xFE, 0x00, 0x29, 0x41, 0x49, 0x4B, 0x4E, 0x55,
    0x00, 0x3F, 0x3D, 0x4E, 0x40, 0x00, 0x0D, 0xFE, 0x00, 0x29, 0x41, 0x49, 0x4B, 0x4E, 0x55, 0x00,
    0x3F, 0x3D, 0x4E, 0x40, 0x00, 0x0E, 0xFE, 0x00, 0x20, 0x4B, 0x00, 0x4A, 0x4B, 0x50, 0xFE, 0x00,
    0x2F, 0x3D, 0x52, 0x41, 0x00, 0x4B, 0x4A, 0x00, 0x3F, 0x3D, 0x4E, 0x40, 0x00, 0x0D, 0x00, 0x4B,
    0x4E, 0x00, 0x0E, 0xFE, 0x00, 0x28, 0x4B, 0x3D, 0x40, 0x00, 0x42, 0x4E, 0x4B, 0x49, 0x00, 0x3F,
    0x3D, 0x4E, 0x40, 0x00, 0x0D, 0x00, 0x4B, 0x4E, 0x00, 0x0E, 0xFE, 0x00, 0x1F, 0x44, 0x41, 0x3F,
    0x47, 0x45, 0x4A, 0x43, 0x00, 0x49, 0x41, 0x49, 0x4B, 0x4E, 0x55, 0x00, 0x3F, 0x3D, 0x4E, 0x40,
    0x38, 0x4F, 0xFE, 0x00, 0x2B, 0x52, 0x41, 0x4E, 0x53, 0x4E, 0x45, 0x50, 0x41, 0x1B, 0xFE, 0x00,
    0x35, 0x41, 0x4F, 0xFE, 0x00, 0x2A, 0x4B, 0xFE, 0x00, 0x22, 0x4B, 0x4E, 0x49, 0x3D, 0x50, 0x50,
    0x45, 0x4A, 0x43, 0x00, 0x45, 0x4F, 0x00, 0x4E, 0x41, 0x4D, 0x51, 0x45, 0x4E, 0x41, 0x40, 0xFE,
    0x00, 0x22, 0x4B, 0x4E, 0x49, 0x3D, 0x50, 0x00, 0x50, 0x44, 0x45, 0x4F, 0x00, 0x3F, 0x3D, 0x4E,
    0x40, 0xFE, 0x00, 0x20, 0x4B, 0x00, 0x4A, 0x4B, 0x50, 0x00, 0x42, 0x4B, 0x4E, 0x49, 0x3D, 0x50,
    0x00, 0x50, 0x44, 0x45, 0x4F, 0x00, 0x3F, 0x3D, 0x4E, 0x40, 0xFE, 0x00, 0x31, 0x4F, 0x41, 0x00,
    0x49, 0x41, 0x49, 0x4B, 0x4E, 0x55, 0x00, 0x3F, 0x3D, 0x4E, 0x40, 0xFE, 0x00, 0x20, 0x4B, 0x4A,
    0x3A, 0x50, 0x00, 0x51, 0x4F, 0x41, 0x00, 0x49, 0x41, 0x49, 0x4B, 0x4E, 0x55, 0x00, 0x3F, 0x3D,
    0x4E, 0x40, 0xFE, 0x00, 0x2A, 0x4B, 0x53, 0x00, 0x48, 0x4B, 0x3D, 0x40, 0x45, 0x4A, 0x43, 0x01,
    0x01, 0x01, 0xFE, 0x00, 0x2A, 0x4B, 0x00, 0x20, 0x3D, 0x50, 0x3D, 0xFE, 0x00, 0x1D, 0x4E, 0x41,
    0x00, 0x55, 0x4B, 0x51, 0x00, 0x4F, 0x51, 0x4E, 0x41, 0x00, 0x50, 0x4B, 0x00, 0x41, 0x54, 0x45,
    0x50, 0xFE, 0x00, 0x53, 0x45, 0x50, 0x44, 0x4B, 0x51, 0x50, 0x00, 0x4F, 0x3D, 0x52, 0x45, 0x4A,
    0x43, 0x1B, 0xFE, 0x00, 0x22, 0x3D, 0x45, 0x48, 0x41, 0x40, 0x00, 0x50, 0x4B, 0x00, 0x42, 0x4B,
    0x4E, 0x49, 0x3D, 0x50, 0x00, 0x50, 0x44, 0x41, 0x00, 0x3F, 0x3D, 0x4E, 0x40, 0xFE, 0x00, 0x1D,
    0x3F, 0x3F, 0x41, 0x4F, 0x4F, 0x00, 0x41, 0x4E, 0x4E, 0x4B, 0x4E, 0xFE, 0x00, 0x2A, 0x4B, 0x00,
    0x41, 0x49, 0x4C, 0x50, 0x55, 0x00, 0x3E, 0x48, 0x4B, 0x3F, 0x47, 0xFE, 0x00, 0x30, 0x44, 0x41,
    0x4E, 0x41, 0x00, 0x3D, 0x4E, 0x41, 0x00, 0x4A, 0x4B, 0x00, 0x42, 0x45, 0x48, 0x41, 0x4F, 0xFE,
    0x00, 0x29, 0x41, 0x49, 0x4B, 0x4E, 0x55, 0x00, 0x3F, 0x3D, 0x4E, 0x40, 0x00, 0x45, 0x4F, 0x00,
    0x4A, 0x4B, 0x50, 0x00, 0x45, 0x4A, 0x4F, 0x41, 0x4E, 0x50, 0x41, 0x40, 0xFE, 0x00, 0x22, 0x3D,
    0x45, 0x48, 0x00, 0x45, 0x4A, 0x00, 0x4F, 0x3D, 0x52, 0x41, 0xFE, 0x00, 0x22, 0x3D, 0x45, 0x48,
    0x00, 0x45, 0x4A, 0x00, 0x4F, 0x3D, 0x52, 0x41, 0xFE, 0x00, 0x30, 0x44, 0x45, 0x4F, 0x00, 0x40,
    0x3D, 0x50, 0x3D, 0x00, 0x45, 0x4F, 0x00, 0x1F, 0x48, 0x3D, 0x45, 0x4E, 0x41, 0x3A, 0x4F, 0x00,
    0x40, 0x3D, 0x50, 0x3D, 0xFE, 0x00, 0x30, 0x44, 0x45, 0x4F, 0x00, 0x40, 0x3D, 0x50, 0x3D, 0x00,
    0x45, 0x4F, 0x00, 0x28, 0x41, 0x4B, 0x4A, 0x3A, 0x4F, 0x00, 0x40, 0x3D, 0x50, 0x3D, 0xFE, 0x00,
    0x22, 0x4B, 0x4E, 0x49, 0x3D, 0x50, 0x50, 0x45, 0x4A, 0x43, 0x00, 0x45, 0x4F, 0x00, 0x4E, 0x41,
    0x4D, 0x51, 0x45, 0x4E, 0x41, 0x40, 0xFE, 0x00, 0x2A, 0x4B, 0x50, 0x00, 0x21, 0x34, 0x00, 0x3E,
    0x3D, 0x50, 0x50, 0x48, 0x41, 0x00, 0x40, 0x3D, 0x50, 0x3D, 0xFE, 0x00, 0x28, 0x41, 0x4B, 0x4A,
    0x1D, 0x00, 0x00, 0xFE, 0x00, 0x1F, 0x48, 0x3D, 0x45, 0x4E, 0x41, 0x1D, 0xFE, 0x00, 0x28, 0x41,
    0x4B, 0x4A, 0x1E, 0x00, 0x00, 0xFE, 0x00, 0x1F, 0x48, 0x3D, 0x45, 0x4E, 0x41, 0x1E, 0xFE, 0x00,
    0x24, 0x51, 0x4A, 0x47, 0x00, 0x00, 0x00, 0xFE, 0x00, 0x30, 0x4B, 0x42, 0x51, 0x00, 0x00, 0x00,
    0xFE, 0x00, 0x28, 0x41, 0x4B, 0x4A, 0x0C, 0x00, 0x00, 0xFE, 0x00, 0x1F, 0x48, 0x3D, 0x45, 0x4E,
    0x41, 0x0C, 0xFE, 0x00, 0x1D, 0x40, 0x3D, 0x0C, 0x00, 0x00, 0x00, 0xFE, 0x00, 0x1F, 0x44, 0x4E,
    0x45, 0x4F, 0x0C, 0x00, 0xFE, 0x00, 0x1B, 0x1B, 0x1B, 0x00, 0x00, 0x00, 0x00, 0xFE, 0x00, 0x38,
    0x0C, 0x0C, 0x38, 0x33, 0x3D, 0x45, 0x50, 0x45, 0x4A, 0x43, 0x00, 0x2E, 0x4B, 0x4B, 0x49, 0xFE,
    0x00, 0x24, 0x3D, 0x48, 0x48, 0xFE, 0x00, 0x20, 0x3D, 0x4E, 0x47, 0x00, 0x2E, 0x4B, 0x4B, 0x49,
    0xFE, 0x00, 0x2F, 0x50, 0x4B, 0x4E, 0x41, 0x4E, 0x4B, 0x4B, 0x49, 0x00, 0x28, 0xFE, 0x00, 0x2F,
    0x50, 0x4B, 0x4E, 0x41, 0x4E, 0x4B, 0x4B, 0x49, 0x00, 0x2E, 0xFE, 0x00, 0x1F, 0x4B, 0x4A, 0x50,
    0x4E, 0x4B, 0x48, 0x00, 0x2E, 0x4B, 0x4B, 0x49, 0x0D, 0xFE, 0x00, 0x1F, 0x4B, 0x4A, 0x50, 0x4E,
    0x4B, 0x48, 0x00, 0x2E, 0x4B, 0x4B, 0x49, 0x0E, 0xFE, 0x00, 0x33, 0x3D, 0x50, 0x41, 0x4E, 0x00,
    0x2C, 0x4B, 0x4B, 0x48, 0xFE, 0x00, 0x22, 0x3D, 0x3F, 0x50, 0x4B, 0x4E, 0x55, 0xFE, 0x00, 0x2C,
    0x51, 0x49, 0x4C, 0x00, 0x2E, 0x4B, 0x4B, 0x49, 0xFE, 0x00, 0x2F, 0x41, 0x3F, 0x51, 0x4E, 0x45,
    0x50, 0x55, 0x00, 0x2E, 0x4B, 0x4B, 0x49, 0xFE, 0x00, 0x29, 0x4B, 0x4A, 0x45, 0x50, 0x4B, 0x4E,
    0x00, 0x2E, 0x4B, 0x4B, 0x49, 0xFE, 0x00, 0x23, 0x51, 0x4A, 0x00, 0x2F, 0x44, 0x4B, 0x4C, 0xFE,
    0x00, 0x1F, 0x3D, 0x3E, 0x45, 0x4A, 0xFE, 0x00, 0x30, 0x4E, 0x3D, 0x45, 0x4A, 0xFE, 0x00, 0x2F,
    0x3F, 0x41, 0x4A, 0x3D, 0x4E, 0x45, 0x4B, 0x00, 0x0D, 0x4F, 0x50, 0xFE, 0x00, 0x2F, 0x3F, 0x41,
    0x4A, 0x3D, 0x4E, 0x45, 0x4B, 0x00, 0x0E, 0x4A, 0x40, 0xFE, 0x00, 0x10, 0x50, 0x44, 0x00, 0x2F,
    0x51, 0x4E, 0x52, 0x45, 0x52, 0x4B, 0x4E, 0xFE, 0x00, 0x21, 0x34, 0x00, 0x1E, 0x3D, 0x50, 0x50,
    0x48, 0x41, 0x00, 0x0D, 0xFE, 0x00, 0x21, 0x34, 0x00, 0x1E, 0x3D, 0x50, 0x50, 0x48, 0x41, 0x00,
    0x0E, 0xFE, 0x00, 0x21, 0x34, 0x00, 0x1E, 0x3D, 0x50, 0x50, 0x48, 0x41, 0x00, 0x0F, 0xFE, 0x00,
    0xEE, 0x16, 0x16, 0xFE, 0x00, 0x16, 0xEE, 0x17, 0xFE, 0x00, 0x2B, 0x4E, 0x45, 0x43, 0x45, 0x4A,
    0x3D, 0x48, 0xFE, 0x00, 0x1D, 0x4E, 0x4E, 0x3D, 0x4A, 0x43, 0x41, 0xFE, 0x00, 0x2B, 0x4E, 0x45,
    0x43, 0x45, 0x4A, 0x3D, 0x48, 0x00, 0x40, 0x3D, 0x50, 0x3D, 0xFE, 0x00, 0x1D, 0x4E, 0x4E, 0x3D,
    0x4A, 0x43, 0x41, 0x00, 0x40, 0x3D, 0x50, 0x3D, 0xFE, 0x00, 0x2A, 0x4B, 0x4E, 0x49, 0x3D, 0x48,
    0x00, 0x3D, 0x4A, 0x40, 0x00, 0x21, 0x3D, 0x4F, 0x55, 0x00, 0x40, 0x3D, 0x50, 0x3D, 0xFE, 0x00,
    0x42, 0x4B, 0x4E, 0x00, 0x2B, 0x4E, 0x45, 0x43, 0x45, 0x4A, 0x3D, 0x48, 0x00, 0x43, 0x3D, 0x49,
    0x41, 0xFE, 0x00, 0x2E, 0x4B, 0x4B, 0x47, 0x45, 0x41, 0x00, 0x40, 0x3D, 0x50, 0x3D, 0xFE, 0x00,
    0x42, 0x4B, 0x4E, 0x00, 0x1D, 0x4E, 0x4E, 0x3D, 0x4A, 0x43, 0x41, 0x00, 0x43, 0x3D, 0x49, 0x41,
    0xFE, 0x00, 0x2A, 0x4B, 0x53, 0x00, 0x2F, 0x3D, 0x52, 0x45, 0x4A, 0x43, 0x01, 0x01, 0x01, 0xFE,
    0x00, 0x20, 0x4B, 0x4A, 0x3A, 0x50, 0x00, 0x4C, 0x51, 0x48, 0x48, 0x00, 0x4B, 0x51, 0x50, 0x00,
    0x50, 0x44, 0x41, 0x00, 0x49, 0x41, 0x49, 0x4B, 0x4E, 0x55, 0x00, 0x3F, 0x3D, 0x4E, 0x40, 0xFE,
    0x00, 0x00, 0x00, 0x00
};

USHORT Mess_offs[76] =
{
    0x0000, 0x000D, 0x001A, 0x0029, 0x0038, 0x0040, 0x0055, 0x006C,
    0x0084, 0x0090, 0x0095, 0x0099, 0x00B1, 0x00C3, 0x00DC, 0x00ED,
    0x0104, 0x0114, 0x011D, 0x0133, 0x0144, 0x015F, 0x016D, 0x017D,
    0x0191, 0x01AE, 0x01BC, 0x01CA, 0x01E6, 0x0200, 0x0218, 0x022C,
    0x0235, 0x023E, 0x0247, 0x0250, 0x0259, 0x0262, 0x026B, 0x0274,
    0x027D, 0x0286, 0x028F, 0x0293, 0x02A1, 0x02A7, 0x02B2, 0x02BF,
    0x02CC, 0x02DB, 0x02EA, 0x02F6, 0x02FF, 0x030A, 0x0319, 0x0327,
    0x0331, 0x0338, 0x033F, 0x034D, 0x035B, 0x0369, 0x0376, 0x0383,
    0x0390, 0x0395, 0x039A, 0x03A4, 0x03AD, 0x03BC, 0x03CA, 0x03E0,
    0x03F3, 0x0400, 0x0412, 0x0421
};

// byte table, 34 entries; the 2 zero bytes after it are alignment before pMwork
UCHAR Mc_wait_tbl[34] =
{
    0x0A, 0x10, 0x0C, 0x12, 0x0C, 0x0F, 0x0B, 0x0D, 0x14, 0x13, 0x0D, 0x0C, 0x12, 0x10, 0x11, 0x13,
    0x0E, 0x12, 0x0E, 0x12, 0x0C, 0x14, 0x0E, 0x12, 0x10, 0x11, 0x13, 0x0E, 0x12, 0x0E, 0x12, 0x0C,
    0x14, 0x0E
};

MWORK* pMwork = &Mcard;

UCHAR Mc_area_name[21][29] =
{
    { 0x82, 0x76, 0x82, 0x81, 0x82, 0x89, 0x82, 0x94, 0x82, 0x89, 0x82, 0x8E, 0x82, 0x87, 0x81, 0x40,
      0x82, 0x71, 0x82, 0x8F, 0x82, 0x8F, 0x82, 0x8D, 0x81, 0x40, 0x00, 0x00, 0x00 },
    { 0x82, 0x67, 0x82, 0x81, 0x82, 0x8C, 0x82, 0x8C, 0x81, 0x40, 0x81, 0x40, 0x81, 0x40, 0x81, 0x40,
      0x81, 0x40, 0x81, 0x40, 0x81, 0x40, 0x81, 0x40, 0x81, 0x40, 0x00, 0x00, 0x00 },
    { 0x82, 0x63, 0x82, 0x81, 0x82, 0x92, 0x82, 0x8B, 0x81, 0x40, 0x82, 0x71, 0x82, 0x8F, 0x82, 0x8F,
      0x82, 0x8D, 0x81, 0x40, 0x81, 0x40, 0x81, 0x40, 0x81, 0x40, 0x00, 0x00, 0x00 },
    { 0x82, 0x72, 0x82, 0x94, 0x82, 0x8F, 0x82, 0x92, 0x82, 0x85, 0x82, 0x92, 0x82, 0x8F, 0x82, 0x8F,
      0x82, 0x8D, 0x81, 0x40, 0x82, 0x6B, 0x81, 0x40, 0x81, 0x40, 0x00, 0x00, 0x00 },
    { 0x82, 0x72, 0x82, 0x94, 0x82, 0x8F, 0x82, 0x92, 0x82, 0x85, 0x82, 0x92, 0x82, 0x8F, 0x82, 0x8F,
      0x82, 0x8D, 0x81, 0x40, 0x82, 0x71, 0x81, 0x40, 0x81, 0x40, 0x00, 0x00, 0x00 },
    { 0x82, 0x62, 0x82, 0x8F, 0x82, 0x8E, 0x82, 0x94, 0x82, 0x92, 0x82, 0x8F, 0x82, 0x8C, 0x81, 0x40,
      0x82, 0x71, 0x82, 0x8F, 0x82, 0x8F, 0x82, 0x8D, 0x82, 0x50, 0x00, 0x00, 0x00 },
    { 0x82, 0x62, 0x82, 0x8F, 0x82, 0x8E, 0x82, 0x94, 0x82, 0x92, 0x82, 0x8F, 0x82, 0x8C, 0x81, 0x40,
      0x82, 0x71, 0x82, 0x8F, 0x82, 0x8F, 0x82, 0x8D, 0x82, 0x51, 0x00, 0x00, 0x00 },
    { 0x82, 0x76, 0x82, 0x81, 0x82, 0x94, 0x82, 0x85, 0x82, 0x92, 0x81, 0x40, 0x82, 0x6F, 0x82, 0x8F,
      0x82, 0x8F, 0x82, 0x8C, 0x81, 0x40, 0x81, 0x40, 0x81, 0x40, 0x00, 0x00, 0x00 },
    { 0x82, 0x65, 0x82, 0x81, 0x82, 0x83, 0x82, 0x94, 0x82, 0x8F, 0x82, 0x92, 0x82, 0x99, 0x81, 0x40,
      0x81, 0x40, 0x81, 0x40, 0x81, 0x40, 0x81, 0x40, 0x81, 0x40, 0x00, 0x00, 0x00 },
    { 0x82, 0x6F, 0x82, 0x95, 0x82, 0x8D, 0x82, 0x90, 0x81, 0x40, 0x82, 0x71, 0x82, 0x8F, 0x82, 0x8F,
      0x82, 0x8D, 0x81, 0x40, 0x81, 0x40, 0x81, 0x40, 0x81, 0x40, 0x00, 0x00, 0x00 },
    { 0x82, 0x72, 0x82, 0x85, 0x82, 0x83, 0x82, 0x95, 0x82, 0x92, 0x82, 0x89, 0x82, 0x94, 0x82, 0x99,
      0x81, 0x40, 0x82, 0x71, 0x82, 0x8F, 0x82, 0x8F, 0x82, 0x8D, 0x00, 0x00, 0x00 },
    { 0x82, 0x6C, 0x82, 0x8F, 0x82, 0x8E, 0x82, 0x89, 0x82, 0x94, 0x82, 0x8F, 0x82, 0x92, 0x81, 0x40,
      0x82, 0x71, 0x82, 0x8F, 0x82, 0x8F, 0x82, 0x8D, 0x81, 0x40, 0x00, 0x00, 0x00 },
    { 0x82, 0x66, 0x82, 0x95, 0x82, 0x8E, 0x81, 0x40, 0x82, 0x72, 0x82, 0x88, 0x82, 0x8F, 0x82, 0x90,
      0x81, 0x40, 0x81, 0x40, 0x81, 0x40, 0x81, 0x40, 0x81, 0x40, 0x00, 0x00, 0x00 },
    { 0x82, 0x62, 0x82, 0x81, 0x82, 0x82, 0x82, 0x89, 0x82, 0x8E, 0x81, 0x40, 0x81, 0x40, 0x81, 0x40,
      0x81, 0x40, 0x81, 0x40, 0x81, 0x40, 0x81, 0x40, 0x81, 0x40, 0x00, 0x00, 0x00 },
    { 0x82, 0x73, 0x82, 0x92, 0x82, 0x81, 0x82, 0x89, 0x82, 0x8E, 0x81, 0x40, 0x81, 0x40, 0x81, 0x40,
      0x81, 0x40, 0x81, 0x40, 0x81, 0x40, 0x81, 0x40, 0x81, 0x40, 0x00, 0x00, 0x00 },
    { 0x82, 0x72, 0x82, 0x83, 0x82, 0x85, 0x82, 0x8E, 0x82, 0x81, 0x82, 0x92, 0x82, 0x89, 0x82, 0x8F,
      0x81, 0x40, 0x82, 0x50, 0x82, 0x93, 0x82, 0x94, 0x81, 0x40, 0x00, 0x00, 0x00 },
    { 0x82, 0x72, 0x82, 0x83, 0x82, 0x85, 0x82, 0x8E, 0x82, 0x81, 0x82, 0x92, 0x82, 0x89, 0x82, 0x8F,
      0x81, 0x40, 0x82, 0x51, 0x82, 0x8E, 0x82, 0x84, 0x81, 0x40, 0x00, 0x00, 0x00 },
    { 0x82, 0x53, 0x82, 0x94, 0x82, 0x88, 0x81, 0x40, 0x82, 0x72, 0x82, 0x95, 0x82, 0x92, 0x82, 0x96,
      0x82, 0x89, 0x82, 0x96, 0x82, 0x8F, 0x82, 0x92, 0x81, 0x40, 0x00, 0x00, 0x00 },
    { 0x82, 0x64, 0x82, 0x77, 0x81, 0x40, 0x82, 0x61, 0x82, 0x81, 0x82, 0x94, 0x82, 0x94, 0x82, 0x8C,
      0x82, 0x85, 0x81, 0x40, 0x82, 0x50, 0x81, 0x40, 0x81, 0x40, 0x00, 0x00, 0x00 },
    { 0x82, 0x64, 0x82, 0x77, 0x81, 0x40, 0x82, 0x61, 0x82, 0x81, 0x82, 0x94, 0x82, 0x94, 0x82, 0x8C,
      0x82, 0x85, 0x81, 0x40, 0x82, 0x51, 0x81, 0x40, 0x81, 0x40, 0x00, 0x00, 0x00 },
    { 0x82, 0x64, 0x82, 0x77, 0x81, 0x40, 0x82, 0x61, 0x82, 0x81, 0x82, 0x94, 0x82, 0x94, 0x82, 0x8C,
      0x82, 0x85, 0x81, 0x40, 0x82, 0x52, 0x81, 0x40, 0x81, 0x40, 0x00, 0x00, 0x00 }
};

UCHAR Mess_ctrl[6] =
{
    0xFE, 0xFD, 0xFB, 0xFA, 0xF9, 0xF8
};


UCHAR Mc_slot_ofs[16] =
{
    0x04, 0x06, 0x04, 0x06, 0x04, 0x06, 0x04, 0x06,
    0x04, 0x06, 0x00, 0x05, 0x00, 0x00, 0x03, 0x00
};

static UCHAR Mc_prev_slot; // uninitialised; the first byte of the overlay .bss, ahead of Mcard

MWORK Mcard; // memory card work block, the last item of the overlay file

VOID Mem_card(VOID)
{
    ULONG Level;

    if (Task_status(0) == 1)
    {
        Task_suspend(0);
        Card_access();
        Level = 0;
    }
    else
    {
        if (Task_status(2) != 1)
        {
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

// Walks message Msg: sums glyph advances (msg_space width for codes below 0x57 when Mode != 0,
// otherwise a fixed 14 px advance). Control codes listed in Mess_ctrl skip their operand bytes;
// code 0 ends the string. Returns the left X origin that centres the text in 320 px.
static INT Mess_center_x(INT Msg, INT Mode)
{
    INT Width;
    UINT Ch;
    UINT Ctrl;
    UCHAR* pChar;

    Width = 0;
    pChar = &Mess_text[Mess_offs[Msg]];
    for (;;)
    {
        Ch = *pChar;
        if (Ch >= 0xEE)
        {
            for (Ctrl = 0; Ctrl < 6; Ctrl++)
            {
                if (*pChar == Mess_ctrl[Ctrl])
                {
                    if (Ctrl == 0)
                    {
                        goto Done;
                    }
                    pChar++;
                    break;
                }
            }
        }
        else
        {
            if (Mode != 0 && Ch < 0x57)
            {
                Width += (SCHAR)msg_space[Ch * 2 + 1];
            }
            else
            {
                Width += 0xE;
            }
        }
        pChar++;
    }
Done:
    return (SHORT)((0x140 - Width) >> 1);
}

// Return pixel width of message Msg (same walk as Mess_center_x).
static INT Mess_width(INT Msg)
{
    INT Width;
    UINT Ch;
    UINT Ctrl;
    UCHAR* pChar;

    Width = 0;
    pChar = &Mess_text[Mess_offs[Msg]];
    for (;;)
    {
        Ch = *pChar;
        if (Ch >= 0xEE)
        {
            for (Ctrl = 0; Ctrl < 6; Ctrl++)
            {
                if (*pChar == Mess_ctrl[Ctrl])
                {
                    if (Ctrl == 0)
                    {
                        goto Done;
                    }
                    pChar++;
                    break;
                }
            }
        }
        else
        {
            if (Ch < 0x57)
            {
                Width += (SCHAR)msg_space[Ch * 2 + 1];
            }
            else
            {
                Width += 0xE;
            }
        }
        pChar++;
    }
Done:
    return (SHORT)Width;
}

// Main memory card menu state machine.
VOID Card_access(VOID)
{
    register UCHAR Rno;
    CHAR rpt_cnt;
    register UCHAR blink_cnt;
    register MWORK* pMc;
    register UCHAR err_code;
    CFILE_INFO File_info;
    register UCHAR cursor;
    UCHAR cursor_max;
    UCHAR cursor_prev;
    CHAR msg_buf[72];
    UCHAR item_bak[48];
    UCHAR equip_bak;
    UCHAR Mode;
    UCHAR i;
    UCHAR sel_cursor;
    CHAR title_bak[24];
    SAVE_BLOCK* pSave_info;
    BOOL ready;
    INT i_tmp;
    UINT res;
    CHAR* pattern;
    CHAR c_tmp;
    register ULONG X;

    Rno = SLOT_CHECK;
    blink_cnt = 0;
    pMc = pMwork;
    cursor = 0;
    Mode = (G.System_flg >> 10) & 1;
    G.System_flg &= ~SYS_CARD_LOAD;
    Cardaccess_init(Mode);
    pMc->Pad_stop = 1;
    pMc->Card_err_flg = 0;
    pMc->Card_ready = 0;
    do
    {
        pMc->Card_poll_req = 0;
        if (pMc->Pad_stop == 0)
        {
            if ((G.Padd1_trg & (PAD_UP | PAD_DOWN)) != 0)
            {
                rpt_cnt = 6;
            }
            else
            {
                if (rpt_cnt != 0)
                {
                    goto rpt_dec;
                }
                rpt_cnt = 2;
            }
            if (Rno == SEL_SLOT)
            {
                if ((G.Padd1 & PAD_UP) != 0)
                {
                    blink_cnt = 0;
                    cursor--;
                    Snd_se_stad(0x4040000, (VECTOR*)0x0);
                }
                if ((G.Padd1 & PAD_DOWN) != 0)
                {
                    blink_cnt = 0;
                    cursor++;
                    Snd_se_stad(0x4040000, (VECTOR*)0x0);
                }
                if ((SCHAR)cursor < 0)
                {
                    cursor = cursor_max;
                }
                if (cursor_max < cursor)
                {
                    cursor = 0;
                }
            }
            else
            {
                if (Rno == FILE_SEL)
                {
                    if (((G.Padd1 & PAD_UP) != 0) && (cursor == 0))
                    {
                        if (pMc->Scrl_ofs != 0)
                        {
                            Rno = SCRL_UP;
                            blink_cnt = 0;
                            pMc->Scrl_ofs--;
                            pMc->Scrl_slide_y = -20;
                            Snd_se_stad(0x4040000, (VECTOR*)0x0);
                            goto cursor_range;
                        }
                        if ((G.Padd1_trg & PAD_UP) != 0)
                        {
                            Rno = PAGE_CHANGE;
                            cursor = 4;
                            blink_cnt = 0;
                            pMc->Scrl_ofs = 10;
                            pMc->Pad_stop = 1;
                            Snd_se_stad(0x4040000, (VECTOR*)0x0);
                            goto cursor_range;
                        }
                    }
                    if (((G.Padd1 & PAD_DOWN) != 0) && (cursor == 4))
                    {
                        if (pMc->Scrl_ofs < 10)
                        {
                            pMc->Scrl_ofs++;
                            Rno = SCRL_DOWN;
                            blink_cnt = 0;
                            Snd_se_stad(0x4040000, (VECTOR*)0x0);
                            goto cursor_range;
                        }
                        if ((G.Padd1_trg & PAD_DOWN) != 0)
                        {
                            Rno = PAGE_CHANGE;
                            cursor = 0;
                            blink_cnt = 0;
                            pMc->Scrl_ofs = 0;
                            pMc->Pad_stop = 1;
                            Snd_se_stad(0x4040000, (VECTOR*)0x0);
                            goto cursor_range;
                        }
                    }
                }
                if (((G.Padd1 & PAD_UP) != 0) && (cursor != 0))
                {
                    blink_cnt = 0;
                    cursor--;
                    Snd_se_stad(0x4040000, (VECTOR*)0x0);
                }
                if (((G.Padd1 & PAD_DOWN) != 0) && (cursor < cursor_max))
                {
                    blink_cnt = 0;
                    cursor++;
                    Snd_se_stad(0x4040000, (VECTOR*)0x0);
                }
            }
cursor_range:
            if ((cursor_max != 0) && (cursor_max < cursor))
            {
                cursor = cursor_max;
            }
            pMc->Blink_phase = 0;
            goto pad_done;
rpt_dec:
            rpt_cnt--;
        }
pad_done:
        if (cursor != cursor_prev)
        {
            blink_cnt = 0;
        }
        blink_cnt = (blink_cnt + 1) & 0x1F;
        pMc->Blink_phase = (CHAR)(blink_cnt >> 4);
        cursor_prev = cursor;
        switch (Rno)
        {
        case SLOT_CHECK:
            {
                ULONG X;
                X = Wslot_check();
                if (X == 1 || X == 2)
                {
                    pMc->Port = X & 1;
                    if (pMc->Win_show_flg != 0)
                    {
                        cursor = 0;
                        blink_cnt = 0;
                        Rno = IDENT_SEL;
                        break;
                    }
                    Rno = NOW_CHECKING;
                    break;
                }
                if (X == 3)
                {
                    pMc->Port = 0;
                    Rno = ERR_MESS;
                    err_code = 4;
                    break;
                }
            }
            Rno = SEL_SLOT;
            blink_cnt = 0;
            pMc->Pad_stop = 0;
            cursor = 0;
            break;
        case USE_CARD:
            cursor_max = 1;
            if (((G.Key_trg & KEY_CONFIRM) != 0) || ((G.Padd_trg & PAD_START) != 0))
            {
                if (cursor == 1)
                {
                    goto cancel_snd;
                }
                Snd_se_stad(0x4060000, (VECTOR*)0x0);
                Rno = SLOT_CHECK;
                cursor = 0;
                pMc->Pad_stop = cursor_max;
            }
            else if ((G.Key_trg & KEY_CANCEL) != 0)
            {
                goto cancel_snd;
            }
            break;
        case SEL_SLOT:
            cursor_max = 2;
            if (((G.Key_trg & KEY_CONFIRM) != 0) || ((G.Padd_trg & PAD_START) != 0))
            {
                if (cursor == 2)
                {
                    goto cancel_snd;
                }
                Snd_se_stad(0x4060000, (VECTOR*)0x0);
                pMc->Port = cursor;
                pMc->Pad_stop = 1;
                if (pMc->Win_show_flg == 0)
                {
                    Rno = NOW_CHECKING;
                }
                else
                {
                    cursor = 0;
                    blink_cnt = 0;
                    Rno = IDENT_SEL;
                }
            }
            else if ((G.Key_trg & KEY_CANCEL) != 0)
            {
                goto cancel_snd;
            }
            break;
        case ERR_MESS:
            cursor_max = 0;
            cursor = 0;
            if ((UCHAR)(err_code - 2) < 2U)
            {
                pMc->Unk_11d5 = 1;
            }
            if (((G.Key_trg & (KEY_CONFIRM | KEY_CANCEL)) != 0) || ((G.Padd_trg & PAD_START) != 0))
            {
                Snd_se_stad(0x4050000, (VECTOR*)0x0);
                Rno = USE_CARD;
                pMc->Pad_stop = 0;
                pMc->Scrl_slide_y = 0;
                pMc->Scrl_ofs = 0;
                goto clear_flag_11d5;
            }
            break;
        case CHECK_WAIT:
            Rno = NOW_CHECKING;
            break;
        case NOW_CHECKING:
            i_tmp = Mess_center_x(0x4B, 1);
            Rno = CARD_CHECK;
            Mess_print((INT)(SHORT)i_tmp, 0xB2, Mess_text + Mess_offs[7], 0x4002);
            i_tmp = Mess_center_x(0x4B, 1);
            Mess_print((INT)(SHORT)i_tmp, 0xC0, Mess_text + Mess_offs[75], 0x4002);
            Task_sleep(1);
            break;
        case CARD_CHECK:
            cursor_max = 5;
            pMc->Pad_stop = 0;
            err_code = Card_check(pMc->Port);
            if (err_code != 0)
            {
                switch (err_code)
                {
                case 1:
                case 2:
                    Rno = ERR_MESS;
                    err_code = 4;
                    break;
                case 3:
                    Rno = ERR_MESS;
                    err_code = 1;
                    break;
                }
            }
            else
            {
                err_code = Card_format_check(pMc->Port);
                if (err_code == 0)
                {
                    err_code = Check_card(pMc->F_num);
                    Card_search(pMc->Port, &File_info, "");
                    pMc->Card_total_size = File_info.total_size;
                }
                switch (err_code)
                {
                case 1:
                    Rno = ERR_MESS;
                    err_code = 4;
                    break;
                case 0:
                    if (Mode == 1)
                    {
                        Rno = ERR_MESS;
                        if (pMc->File_info.num == 0)
                        {
                            err_code = 3;
                            break;
                        }
                    }
                    if (Mode == 0)
                    {
                        if (pMc->File_info.num == 0)
                        {
                            Rno = ERR_MESS;
                            if (pMc->Card_total_size == 0x1E000)
                            {
                                err_code = 2;
                                break;
                            }
                        }
                    }
                    blink_cnt = 0;
                    cursor = G.Save_cursor & 0xF;
                    Rno = FILE_SEL;
                    pMc->Scrl_ofs = G.Save_cursor >> 4;
                    break;
                case 2:
                    if (Mode == 1)
                    {
                        Rno = ERR_MESS;
                        err_code = 9;
                    }
                    else
                    {
                        cursor = 1;
                        Rno = FORMAT_CHECK;
                    }
                    break;
                case 3:
                    Rno = ERR_MESS;
                    err_code = 1;
                    break;
                }
            }
            break;
        case FILE_SEL:
            cursor_max = 4;
            pMc->Unk_11d5 = 1;
            G.Save_cursor = cursor | pMc->Scrl_ofs << 4;
            if (((G.Key_trg & KEY_CONFIRM) != 0) || ((G.Padd_trg & PAD_START) != 0))
            {
                Snd_se_stad(0x4060000, (VECTOR*)0x0);
                sel_cursor = cursor;
                if (pMwork->Ident_sel != 0)
                {
                    c_tmp = pMc->Port;
                    pattern = "BASLUS-00748*";
                }
                else
                {
                    c_tmp = pMc->Port;
                    pattern = "BASLUS-00421*";
                }
                Card_search(c_tmp, &File_info, pattern);
                if (File_info.num == 0)
                {
                    VSync(0);
                    err_code = Card_check(pMc->Port);
                    Rno = ERR_MESS;
                    if (err_code != 0)
                    {
                        err_code = 4;
                        goto clear_flag_11d5;
                    }
                }
                Rno = READY;
                pMc->Pad_stop = 1;
                goto clear_flag_11d5;
            }
            else if ((G.Key_trg & KEY_CANCEL) != 0)
            {
                Snd_se_stad(0x4050000, (VECTOR*)0x0);
                blink_cnt = 0;
                if (pMc->Win_show_flg != 0)
                {
                    cursor = pMc->Ident_sel;
                    Rno = IDENT_SEL;
                }
                else
                {
                    Rno = OTHER_SLOT;
                }
                goto clear_flag_11d5;
            }
            else
            {
                ready = Card_poll(pMc->Port);
                if (ready == 0)
                {
                    break;
                }
                Rno = ERR_MESS;
                err_code = 4;
                pMc->Port = 0;
                goto clear_flag_11d5;
            }
            break;
        case READY:
            cursor = sel_cursor;
            if (Mode == 0)
            {
                strcpy(title_bak, File_info.title[cursor + pMc->Scrl_ofs]);
                i = 0;
                do
                {
                    File_info.title[cursor + pMc->Scrl_ofs][i] = 0;
                    i++;
                } while (i < 0x16);
                if (pMwork->Ident_sel != 0)
                {
                    memcpy(File_info.title[cursor + pMc->Scrl_ofs], "BASLUS-0074800", 15);
                }
                else
                {
                    memcpy(File_info.title[cursor + pMc->Scrl_ofs], "BASLUS-0042100", 15);
                }
                File_info.title[cursor + pMc->Scrl_ofs][12] += (cursor + pMc->Scrl_ofs) / 10;
                File_info.title[cursor + pMc->Scrl_ofs][13] += (cursor + pMc->Scrl_ofs) % 10;
                File_info.title[cursor + pMc->Scrl_ofs][14] = 0;
                Rno = OVERWRITE;
                if (pMc->F_num[cursor + pMc->Scrl_ofs] < 0xF)
                {
                    pMc->Sel_row_bk = cursor;
                    cursor = 1;
                    pMc->Pad_stop = 0;
                }
                else
                {
                    Rno = SAVE_MESS;
                    if (pMc->Card_total_size == 0x1E000)
                    {
                        err_code = 2;
                        Rno = ERR_MESS2;
                        pMc->Sel_row_bk = cursor;
                    }
                }
                break;
            }
            if (pMc->F_num[cursor + pMc->Scrl_ofs] == 15)
            {
                Rno = ERR_MESS2;
                err_code = 3;
                goto slot_err_show;
            }
            pSave_info = (SAVE_BLOCK*)((UCHAR*)pMc->Save_info + (cursor + pMc->Scrl_ofs) * 0x80);
            if ((G.System_flg & SYS_EX_BATTLE) != 0)
            {
                if ((pSave_info->Status_bak & 0x4000) == 0)
                {
                    Rno = ERR_MESS2;
                    err_code = 10;
                    goto slot_err_show;
                }
            }
            else if (((pSave_info->Status_bak & 0x4000) == 0) && (1 < (UINT)(pSave_info->Pl_id - 0xC)) && ((pSave_info->Pl_id & 1) != 0))
            {
                Rno = ERR_MESS2;
                err_code = 7;
                goto slot_err_show;
            }
            goto slot_ok;
slot_err_show:
            pMc->Pad_stop = 0;
            pMc->Sel_row_bk = cursor;
            break;
slot_ok:
            i_tmp = Mess_center_x(0x4B, 1);
            Rno = LOAD;
            Mess_print((INT)(SHORT)i_tmp, 0xBA, Mess_text + Mess_offs[16], 0x4002);
            i_tmp = Mess_center_x(0x4B, 1);
            Mess_print((INT)(SHORT)i_tmp, 0xCA, Mess_text + Mess_offs[75], 0x4002);
            break;
        case SAVE_MESS:
            i_tmp = Mess_center_x(0x4B, 1);
            Rno = SAVE_MESS2;
            Mess_print((INT)(SHORT)i_tmp, 0xB2, Mess_text + Mess_offs[74], 0x4002);
            i_tmp = Mess_center_x(0x4B, 1);
            Mess_print((INT)(SHORT)i_tmp, 0xC0, Mess_text + Mess_offs[75], 0x4002);
            break;
        case SAVE_MESS2:
            i_tmp = Mess_center_x(0x4B, 1);
            Rno = SAVE;
            Mess_print((INT)(SHORT)i_tmp, 0xB2, Mess_text + Mess_offs[74], 0x4002);
            i_tmp = Mess_center_x(0x4B, 1);
            Mess_print((INT)(SHORT)i_tmp, 0xC0, Mess_text + Mess_offs[75], 0x4002);
            break;
        case SAVE:
            // item_idx and item_num are scoped to this one-pass block.
            do
            {
                LONG item_idx;
                UCHAR item_num;

                Memcpy(item_bak, G.SaveData.Item_work, 0x2C);
                equip_bak = G.SaveData.Equip_no;
                item_idx = Search_item_id(0x1E);
                cursor = sel_cursor;
                item_num = G.SaveData.Item_work[item_idx].Num - 1;
                G.SaveData.Item_work[item_idx].Num = item_num;
                if (item_num == 0)
                {
                    G.SaveData.Item_work[item_idx].Id = 0;
                    G.SaveData.Item_work[item_idx].Size = 0;
                    Sort_item();
                }
            } while (0);
            G.SaveData.Save_cnt++;
            Save_push();
            Memcpy(&pMc->Save_info[cursor + pMc->Scrl_ofs], &G.SaveData.Game_play_time, 0x80);
            Card_mess_make(msg_buf, (ULONG)&G.SaveData, cursor + pMc->Scrl_ofs);
            err_code = Card_write(&G.SaveData, pMc->Port, ((CHAR*)File_info.title) + (cursor + pMc->Scrl_ofs) * 0x16, msg_buf, 0x800);
            if (err_code != 0)
            {
                G.SaveData.Save_cnt--;
                Memcpy(G.SaveData.Item_work, item_bak, 0x2C);
                G.SaveData.Equip_no = equip_bak;
                err_code = 5;
                Rno = ERR_MESS;
                pMc->Pad_stop = 0;
                break;
            }
            pMc->F_num[cursor + pMc->Scrl_ofs] = 0;
            pMc->Msg_idx = -1;
            pMc->Anim_step = 0;
            Rno = SAVE_DEMO;
            pMc->Anim_wait = Mc_wait_tbl[0] >> 1;
        case SAVE_DEMO:
            pMc->Anim_wait--;
            if (pMc->Anim_wait == 0)
            {
                pMc->Msg_idx++;
                if ((SCHAR)pMc->Msg_idx < 0)
                {
                    goto exit_card;
                }
                pMc->Anim_step++;
                pMc->Anim_wait = Mc_wait_tbl[pMc->Anim_step] >> 1;
            }
            break;
        case LOAD:
            Rno = LOAD2;
            break;
        case LOAD2:
            cursor = sel_cursor;
            res = Card_read(&pMc->Card_save, pMc->File_info.title[pMc->F_num[cursor + pMc->Scrl_ofs]], 0x800, 0);
            err_code = 6;
            if ((res & 0xFF) != 0)
            {
                Rno = ERR_MESS2;
                pMc->Sel_row_bk = cursor;
                pMc->Pad_stop = 0;
                break;
            }
            memcpy16((ULONG*)&G.SaveData, (ULONG*)&pMc->Card_save, 0x798);
            if ((UINT)(G.SaveData.Pl_id - 0xC) < 2)
            {
                X = G.System_flg & ~SYS_TOFU_SURVIVOR;
                G.System_flg = X | SYS_TIMER;
                G.Next_cut_no = (UCHAR)G.SaveData.Cut_no;
                err_code = 1;
                if (G.SaveData.Pl_id == 0xD)
                {
                    G.System_flg = X | SYS_TOFU_SURVIVOR | SYS_TIMER;
                }
            }
            else
            {
                G.Status_flg = G.SaveData.Status_bak;
                if ((G.SaveData.Status_bak & 0x4000) != 0)
                {
                    G.ExData[3] = G.SaveData.Pl_id;
                    G.ExData[1] = (UCHAR)G.SaveData.Dummy[1];
                    G.ExData[2] = (UCHAR)G.SaveData.Sce_timer;
                    Memcpy(G.ExData + 4, G.SaveData.ExData3 + 8, 0x3C);
                }
                if ((G.System_flg & SYS_EX_BATTLE) == 0)
                {
                    if ((G.Status_flg & STAT_EX_SAVE) == 0)
                    {
                        goto load_pop_exit;
                    }
                }
                else if (Flg_ck(G.SaveData.Common_flg, 0xFE) != 0)
                {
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
        case FORMAT_CHECK:
            cursor_max = 1;
            if (((G.Key_trg & KEY_CONFIRM) == 0) && ((G.Padd_trg & PAD_START) == 0))
            {
                if ((G.Key_trg & KEY_CANCEL) != 0)
                {
                    Snd_se_stad(0x4050000, (VECTOR*)0x0);
                    Rno = SLOT_CHECK;
                    cursor = 0;
                    pMc->Pad_stop = cursor_max;
                }
                ready = Card_poll(pMc->Port);
                if (ready != 0)
                {
                    pMc->Port = 0;
                    Rno = ERR_MESS;
                    err_code = 4;
                }
                break;
            }
            if (cursor == 0)
            {
                Snd_se_stad(0x4060000, (VECTOR*)0x0);
                Rno = FORMAT;
            }
            else
            {
                Snd_se_stad(0x4050000, (VECTOR*)0x0);
                cursor = 0;
                Rno = USE_CARD;
            }
            break;
        case FORMAT:
            res = Card_check(pMc->Port);
            if ((res & 0xFF) == 0)
            {
                err_code = Card_format_check(pMc->Port);
                if (err_code == 2)
                {
                    res = Card_format(pMc->Port);
                    Rno = NOW_CHECKING;
                    if (res == 0)
                    {
                        G.Save_cursor = 0;
                        pMc->Pad_stop = 1;
                        break;
                    }
                }
                err_code = 0;
                Rno = ERR_MESS;
            }
            else
            {
                err_code = (UINT)((res & 0xFF) == 1) << 2;
                cursor = 0;
                Rno = ERR_MESS;
            }
            break;
        case ERR_MESS2:
            cursor = 0;
            cursor_max = 0;
            if (((G.Key_trg & (KEY_CONFIRM | KEY_CANCEL)) != 0) || ((G.Padd_trg & PAD_START) != 0))
            {
                pMc->Pad_stop = 0;
                Snd_se_stad(0x4040000, (VECTOR*)0x0);
                Rno = FILE_SEL;
                if (err_code == 2)
                {
                    Rno = USE_CARD;
                    pMc->Scrl_slide_y = 0;
                    pMc->Scrl_ofs = 0;
                }
                else
                {
                    cursor_max = pMc->Sel_row_bk;
                    cursor = cursor_max;
                    blink_cnt = 0;
                }
            }
            i_tmp = Mess_center_x(err_code + 0x14, 1);
            Mess_print((INT)(SHORT)i_tmp, 0xC4, Mess_text + Mess_offs[20 + err_code], 0x4012);
            ready = Card_poll(pMc->Port);
            if (ready != 0)
            {
                pMc->Port = 0;
                Rno = ERR_MESS;
                err_code = 4;
            }
            break;
        case OVERWRITE:
            cursor_max = 1;
            if (((G.Key_trg & KEY_CONFIRM) != 0) || ((G.Padd_trg & PAD_START) != 0))
            {
                if (cursor == 0)
                {
                    Snd_se_stad(0x4060000, (VECTOR*)0x0);
                    blink_cnt = 0;
                    pMc->Pad_stop = cursor_max;
                    Rno = SAVE_MESS;
                }
                else
                {
                    Snd_se_stad(0x4050000, (VECTOR*)0x0);
                    Rno = FILE_SEL;
                    blink_cnt = 0;
                }
                cursor_max = pMc->Sel_row_bk;
                cursor = cursor_max;
                break;
            }
            if ((G.Key_trg & KEY_CANCEL) != 0)
            {
                Snd_se_stad(0x4050000, (VECTOR*)0x0);
                Rno = FILE_SEL;
                cursor_max = pMc->Sel_row_bk;
                cursor = cursor_max;
                blink_cnt = 0;
            }
            ready = Card_poll(pMc->Port);
            if (ready != 0)
            {
                pMc->Port = 0;
                Rno = ERR_MESS;
                err_code = 4;
            }
            break;
        case SCRL_UP:
            pMc->Scrl_slide_y += 0x14;
            if (pMc->Scrl_slide_y == 0)
            {
scroll_done:
                Rno = FILE_SEL;
                blink_cnt = 0;
            }
            break;
        case SCRL_DOWN:
            pMc->Scrl_slide_y -= 0x14;
            if (pMc->Scrl_slide_y == -0x14)
            {
                pMc->Scrl_slide_y = 0;
                goto scroll_done;
            }
            break;
        case PAGE_CHANGE:
            Rno = FILE_SEL;
            blink_cnt = 0;
            pMc->Pad_stop = 0;
            break;
        case OTHER_SLOT:
            // check the other slot (Port ^ 1): if a card answers there the menu
            // returns to the slot select (state 0), otherwise it leaves
            res = Card_check(pMc->Port ^ 1);
            cursor = 0;
            if (res != 0)
            {
                goto card_chk_err;
            }
            Rno = SLOT_CHECK;
            break;
        case EXIT_CHECK:
            cursor_max = 1;
            if ((G.Key_trg & KEY_CONFIRM) != 0)
            {
                res = cursor;
                cursor = 0;
                if (res == 0)
                {
                    goto exit_snd;
                }
                Snd_se_stad(0x4060000, (VECTOR*)0x0);
                Rno = SLOT_CHECK;
            }
            if ((G.Key_trg & KEY_CANCEL) != 0)
            {
                Snd_se_stad(0x4060000, (VECTOR*)0x0);
                Rno = SLOT_CHECK;
            }
            break;
        case IDENT_SEL:
            pMc->Pad_stop = 0;
            cursor_max = 1;
            if (((G.Key_trg & KEY_CONFIRM) != 0) || ((G.Padd_trg & PAD_START) != 0))
            {
                Snd_se_stad(0x4060000, (VECTOR*)0x0);
                pMc->Ident_sel = cursor;
                Rno = NOW_CHECKING;
                pMc->Pad_stop = cursor_max;
            }
            else if ((G.Key_trg & KEY_CANCEL) != 0)
            {
                Snd_se_stad(0x4050000, (VECTOR*)0x0);
                Rno = OTHER_SLOT;
                blink_cnt = 0;
clear_flag_11d5:
                pMc->Unk_11d5 = 0;
            }
        }
disp:
        Card_mess_disp(Rno, Mode, cursor, err_code);
        pMc->Card_ready = 0;
        if (pMc->Card_poll_req != 0)
        {
            i_tmp = Get_card_event();
            if (i_tmp == 1)
            {
                pMc->Card_ready = 1;
            }
            do
            {
                i_tmp = VSync(1);
            } while (i_tmp < 300);
        }
        Task_sleep(1);
    } while (1);
cancel_snd:
    if (pMc->Card_err_flg == 0)
    {
        Snd_se_stad(0x4050000, (VECTOR*)0x0);
    }
exit_check:
    if ((Mode != 0) || ((G.System_flg & SYS_ENDING) == 0))
    {
        goto exit_mode_ck;
    }
    Rno = EXIT_CHECK;
    cursor = 1;
    goto disp;
card_chk_err:
    pMc->Card_err_flg = 1;
    goto cancel_snd;
exit_snd:
    Snd_se_stad(0x4050000, (VECTOR*)0x0);
    goto exit_card;
exit_mode_ck:
    if (Mode == 1)
    {
        G.System_flg |= SYS_CARD_LOAD;
    }
exit_card:
    Cardaccess_exit(Mode);
}

VOID Cardaccess_init(CHAR Mode)
{
    RECT Rc;
    ULONG Status;
    INT Width;
    INT Centre;
    SHORT Pos;
    MWORK* pMw;

    pMw = pMwork;
    Fade_set(0x101, 0, 7, 3);
    Fade_adjust(1, 0, 0, (RECT*)0);
    Fade_set(0x102, 0, 7, 3);
    Fade_adjust(2, 0, 0, (RECT*)0);
    Fade_set(0x103, 0, 7, 1);
    Fade_adjust(3, 0, 0, (RECT*)0);
    Memclr(pMw, 0x47B);
    Main.Vloop = 2;
    Cd_read(TYPE00_PIX, (ULONG*)0x80198000, 0, (UCHAR*)"MEMORY CARD BG");
    Bg_set_mode(0, 0);
    Fade_set(0x200, -0x1800, 7, 1);
    while (Status = Fade_status(0), Status == 0)
    {
        Task_sleep(1);
    }

    // Four draw-move records: Scrl_mask[row][col]
    Width = Mess_width(0x22);
    Rc.x = (SHORT)((0x68 - (SHORT)Width) / 2);
    Width = Mess_width(0x22);
    Rc.w = 0x140 - (0x68 - (SHORT)Width) / 2 * 2;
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
    pMw->Bg_rect.x = (SHORT)((0x68 - (SHORT)Width) / 2) - 4;
    pMw->Bg_rect.y = 0x32;
    Width = Mess_width(0x22);
    pMw->Bg_rect.w = (SHORT)Width + 0xE2;
    pMw->Bg_rect.h = 0x6A;

    pMw->Win_kido = 0;
    Centre = Mess_center_x(0x46, 1);
    Pos = (SHORT)Centre - 11;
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
    if (Mode == 0 || (G.System_flg & SYS_EX_BATTLE) != 0)
    {
        pMw->Win_show_flg = 0;
    }
    pMw->Ident_sel = 0;
    if ((G.System_flg & (SYS_EX_BATTLE | SYS_ARRANGE)) != 0)
    {
        pMw->Ident_sel = 1;
    }
    Task_sleep(2);
}

VOID Cardaccess_exit(INT Param)
{
    ULONG Status;

    Fade_off(1);
    Fade_off(2);
    Fade_off(3);
    Fade_set(0x200, 0x1800, 7, 1);
    while (Status = Fade_status(0), Status == 0)
    {
        Task_sleep(1);
    }
    Fade_set(0x200, 0, 7, 1);
    Fade_adjust(0, 0x7FFF, 0xFFFFFF, (RECT*)0);
    Task_sleep(1);
    if (Param == 0 && (G.System_flg & SYS_ENDING) == 0)
    {
        Main.Vloop = 2;
        Main.Bg_chg_flg = 2;
    }
}

VOID Card_mess_disp(INT Rno, INT Mode, UINT Cursor, INT Err_code)
{
    ULONG i;
    ULONG Kido_flg;
    ULONG No;
    ULONG Col;
    MWORK* p;
    UCHAR Mess_work[67];
    SAVE_BLOCK* pSave_info;
    UCHAR Disp_ofs;
    UCHAR* pMes;
    UCHAR End_flg;
    ULONG Win_flg;

    p = pMwork;
    Kido_flg = 0;
    Win_flg = 0;
    switch (Rno)
    {
    case SLOT_CHECK:
        break;
    case SEL_SLOT:
        if (Mode == 0)
        {
            Mess_print((SHORT)Mess_center_x(5, 1), 0x40, MESS_STR(5), 0x4002);
            Mess_print((SHORT)Mess_center_x(3, 1), 0x90, MESS_STR(0), 0x4002);
        }
        else
        {
            Mess_print((SHORT)Mess_center_x(6, 1), 0x40, MESS_STR(6), 0x4002);
            Mess_print((SHORT)Mess_center_x(3, 1), 0x90, MESS_STR(1), 0x4002);
        }
        Mess_print((SHORT)Mess_center_x(3, 1), 0x60, MESS_STR(2), 0x4002);
        Mess_print((SHORT)Mess_center_x(3, 1), 0x78, MESS_STR(3), 0x4002);
        Cursor_disp((SHORT)Mess_center_x(3, 1) - 0x10, Cursor * 0x18 + 0x60);
        break;
    case IDENT_SEL:
        Mess_print((SHORT)Mess_center_x(0x46, 1) - 0x13, 0x2C, MESS_STR(68), 0x4002);
        Mess_print((SHORT)Mess_center_x(0x46, 1) - 5, 0x40, MESS_STR(70), 0x4002);
        Mess_print((SHORT)Mess_center_x(0x46, 1) - 5, 0x54, MESS_STR(71), 0x4002);
        Mess_print((SHORT)Mess_center_x(0x46, 1) - 0x13, 0x78, MESS_STR(69), 0x4002);
        Mess_print((SHORT)Mess_center_x(0x46, 1) - 5, 0x8C, MESS_STR(72), 0x4002);
        Mess_print((SHORT)Mess_center_x(0x46, 1) - 5, 0xA0, MESS_STR(73), 0x4002);
        Win_flg = 1;
        if (pMwork->Blink_phase == 0)
        {
            if (Cursor != 0)
            {
                ((PRINT14_VA)Print14)((SHORT)Mess_center_x(0x46, 1) - 0x21, 0x78, 0, 0, (UCHAR*)"&", 0);
            }
            else
            {
                ((PRINT14_VA)Print14)((SHORT)Mess_center_x(0x46, 1) - 0x21, 0x2C, 0, 0, (UCHAR*)"&", 0);
            }
        }
        break;
    case OVERWRITE:
        Mess_print((SHORT)Mess_center_x(8, 1), 0xB2, MESS_STR(8), 0x4012);
        Mess_print(0x8B, 0xC4, MESS_STR(9), 0x4002);
        Mess_print(0x8B, 0xD6, MESS_STR(10), 0x4002);
        Cursor_disp(0x7B, Cursor * 0x12 + 0xC4);
        ((PRINT14_VA)Print14)((0x68 - (SHORT)Mess_width(0x22)) / 2 - 7, p->Sel_row_bk * 0x14 + 0x38, 3, 0, (UCHAR*)"&", 0);
    case FILE_SEL:
    case READY:
    case SAVE_MESS:
    case SAVE_MESS2:
    case SAVE:
    case SAVE_DEMO:
    case LOAD:
    case ERR_MESS2:
    case SCRL_UP:
    case SCRL_DOWN:
        Card_blink_head(Mode);
        for (i = 0; i < ((p->Scrl_slide_y != 0) ? 6 : 5); i++)
        {
            Col = 0;
            if (Rno == SCRL_DOWN)
            {
                No = i + p->Scrl_ofs - 1;
            }
            else
            {
                No = i + p->Scrl_ofs;
            }
            if (No < 9)
            {
                Mess_work[0] = 0;
            }
            else
            {
                Mess_work[0] = (No + 1) / 10 + 12;
            }
            Mess_work[1] = (No + 1) % 10 + 12;
            Mess_work[2] = 0xFE;
            Mess_print((0x68 - (SHORT)Mess_width(0x22)) / 2 + 2, p->Scrl_slide_y + (i * 0x14 + 0x38), Mess_work, 0x4002);
            Mess_work[0] = 1;
            Mess_work[1] = 0xFE;
            Mess_print((0x68 - (SHORT)Mess_width(0x22)) / 2 + 0x19, p->Scrl_slide_y + (i * 0x14 + 0x38), Mess_work, 2);
            if (p->F_num[No] < 0xF)
            {
                pSave_info = &p->Save_info[No];
                if (pSave_info->Status_bak & 0x40000000)
                {
                    if (pSave_info->Pl_id & 1)
                    {
                        Col = 2;
                        Memcpy(Mess_work, MESS_STR(34), 14);
                    }
                    else
                    {
                        Col = 4;
                        Memcpy(Mess_work, MESS_STR(33), 14);
                    }
                }
                else
                {
                    if (pSave_info->Pl_id & 1)
                    {
                        Col = 2;
                        Memcpy(Mess_work, MESS_STR(32), 14);
                    }
                    else
                    {
                        Col = 4;
                        Memcpy(Mess_work, MESS_STR(31), 14);
                    }
                }
                if (pSave_info->Status_bak & 0x4000000)
                {
                    Col = 0;
                }
                if (pSave_info->Status_bak & 0x4000)
                {
                    if (pSave_info->Pl_id == 0)
                    {
                        Memcpy(Mess_work, MESS_STR(37), 14);
                    }
                    else
                    {
                        Memcpy(Mess_work, MESS_STR(38), 14);
                    }
                    if (pSave_info->Pl_id == 11)
                    {
                        Memcpy(Mess_work, MESS_STR(40), 14);
                    }
                    if (pSave_info->Pl_id == 14)
                    {
                        Memcpy(Mess_work, MESS_STR(39), 14);
                    }
                    if (pSave_info->Pl_id == 0x10)
                    {
                        Memcpy(Mess_work, MESS_STR(41), 14);
                        Col = 1;
                    }
                    else
                    {
                        // reuses pMes as a pointer instead of indexing Mess_work directly
                        pMes = Mess_work;
                        pMes += Mc_slot_ofs[pSave_info->Pl_id];
                        *pMes += pSave_info->Dummy16_lo;
                        Col = 1;
                    }
                }
                if (pSave_info->Pl_id == 12)
                {
                    Col = 3;
                    Memcpy(Mess_work, MESS_STR(35), 14);
                }
                if (pSave_info->Pl_id == 13)
                {
                    Col = 0;
                    Memcpy(Mess_work, MESS_STR(36), 14);
                }
                pMes = Mess_work;
                Disp_ofs = 0;
                while (*pMes != 0xFE)
                {
                    pMes++;
                    Disp_ofs++;
                }
                // x = (0x68 - W) / 2 + 0x25 + W
                Memcpy(&Mess_work[Disp_ofs], MESS_STR(42), 4);
                Mess_work[Disp_ofs + 1] += pSave_info->Save_cnt / 10;
                Mess_work[Disp_ofs + 2] += pSave_info->Save_cnt % 10;
                Memcpy(&Mess_work[Disp_ofs + 4], MESS_STR(43 + pSave_info->Save_area), 0x18);
                if ((Rno == SAVE_DEMO) && (i == Cursor))
                {
                    End_flg = 0;
                    if (p->Anim_wait == 1)
                    {
                        End_flg = (Mess_work[p->Msg_idx + 1] == 0xFE);
                    }
                    if (p->Msg_idx >= 0)
                    {
                        if (((UCHAR)(Mess_work[p->Msg_idx] + 0x12) < 2) || (Mess_work[p->Msg_idx] == 0xF0))
                        {
                            p->Msg_idx = p->Msg_idx + 1;
                        }
                        if (Mc_prev_slot != p->Msg_idx)
                        {
                            if (Mess_work[p->Msg_idx] != 0)
                            {
                                Snd_se_stad(0x2220000, (VECTOR*)0);
                            }
                            else
                            {
                                Snd_se_stad(0x2240000, (VECTOR*)0);
                                p->Anim_wait = 10;
                            }
                        }
                        Mess_work[p->Msg_idx + 1] = 0xFE;
                    }
                    else
                    {
                        Mess_work[0] = 0xFE;
                    }
                    if (Disp_ofs <= p->Msg_idx)
                    {
                        Mess_print((0x68 - (SHORT)Mess_width(0x22)) / 2 + 0x25 + (SHORT)Mess_width(0x22), p->Scrl_slide_y + (i * 0x14 + 0x38), &Mess_work[Disp_ofs], 0x4002);
                    }
                    if (End_flg)
                    {
                        p->Msg_idx = -2;
                    }
                }
                else
                {
                    Mess_print((0x68 - (SHORT)Mess_width(0x22)) / 2 + 0x25 + (SHORT)Mess_width(0x22), p->Scrl_slide_y + (i * 0x14 + 0x38), &Mess_work[Disp_ofs], 0x4002);
                }
                Mess_work[Disp_ofs] = 0xFE;
                Mess_work[Disp_ofs + 1] = 0;
            }
            else
            {
                if (p->Card_total_size == 0x1E000)
                {
                    Col = 3;
                }
                Memcpy(Mess_work, MESS_STR(17), 0xF);
            }
            Mess_print((0x68 - (SHORT)Mess_width(0x22)) / 2 + 0x25, p->Scrl_slide_y + (i * 0x14 + 0x38), Mess_work, Col << 4 | 0x4002);
        }
        if (p->Port == 0)
        {
            Mess_print((SHORT)Mess_center_x(2, 1), 0x14, MESS_STR(2), 0x4002);
        }
        else
        {
            Mess_print((SHORT)Mess_center_x(3, 1), 0x14, MESS_STR(3), 0x4002);
        }
        if ((Rno != ERR_MESS2) && (Rno != OVERWRITE) && (Rno != SAVE_DEMO))
        {
            Cursor_disp((0x68 - (SHORT)Mess_width(0x22)) / 2 - 7, Cursor * 0x14 + 0x38);
        }
        if ((Rno == ERR_MESS2) && ((Err_code == 2) || (Err_code == 3) || (Err_code == 7) || (Err_code == 8)))
        {
            ((PRINT14_VA)Print14)((0x68 - (SHORT)Mess_width(0x22)) / 2 - 7, p->Sel_row_bk * 0x14 + 0x38, 3, 0, (UCHAR*)"&", 0);
        }
        Kido_flg = 1;
        if (Rno != SAVE_DEMO)
        {
            if (p->Scrl_slide_y != 0)
            {
                if (Main.pDb->Draw.ofs[1] == 0xF0)
                {
                    AddPrim(G.pOt0 + 1, &p->Scrl_mask[0][1]);
                    AddPrim(G.pOt0 + 1, &p->Scrl_mask[1][1]);
                }
                else
                {
                    AddPrim(G.pOt0 + 1, &p->Scrl_mask[0][0]);
                    AddPrim(G.pOt0 + 1, &p->Scrl_mask[1][0]);
                }
            }
            Mess_work[0] = 0xFE;
            Mess_work[1] = 0xFE;
            p->Arrow_tmr++;
            if (p->Arrow_tmr > 0x1F)
            {
                p->Arrow_tmr = 0;
            }
            if ((p->Arrow_tmr < 0x10) || (p->Scrl_slide_y != 0))
            {
                if (p->Scrl_ofs != 0)
                {
                    Mess_work[0] = 0x9C;
                    Mess_print(0x99, 0x24, Mess_work, 2);
                }
                if (p->Scrl_ofs < 10)
                {
                    Mess_work[0] = 11;
                    Mess_print(0x99, 0x9C, Mess_work, 2);
                }
            }
        }
        break;
    case FORMAT_CHECK:
        if (p->Port == 0)
        {
            Mess_print((SHORT)Mess_center_x(2, 1), 0x14, MESS_STR(2), 0x4002);
        }
        else
        {
            Mess_print((SHORT)Mess_center_x(3, 1), 0x14, MESS_STR(3), 0x4002);
        }
        Mess_print((SHORT)Mess_center_x(0xB, 1), 0x40, MESS_STR(11), 0x4012);
        Mess_print((SHORT)Mess_center_x(0xD, 1), 0x60, MESS_STR(12), 0x4002);
        Mess_print((SHORT)Mess_center_x(0xD, 1), 0x78, MESS_STR(13), 0x4002);
        Cursor_disp((SHORT)Mess_center_x(0xD, 1) - 0x10, Cursor * 0x18 + 0x60);
        Card_blink_head(Mode);
        break;
    case USE_CARD:
        Mess_print((SHORT)Mess_center_x(0xF, 1), 0x60, MESS_STR(14), 0x4002);
        Mess_print((SHORT)Mess_center_x(0xF, 1), 0x78, MESS_STR(15), 0x4002);
        Cursor_disp((SHORT)Mess_center_x(0xF, 1) - 0x10, Cursor * 0x18 + 0x60);
        break;
    case ERR_MESS:
        if (Err_code != 4)
        {
            if (pMwork->Port == 0)
            {
                Mess_print((SHORT)Mess_center_x(2, 1), 0x14, MESS_STR(2), 0x4002);
            }
            else
            {
                Mess_print((SHORT)Mess_center_x(3, 1), 0x14, MESS_STR(3), 0x4002);
            }
        }
        Card_blink_head(Mode);
        Mess_print((SHORT)Mess_center_x(Err_code + 0x14, 1), 0x60, MESS_STR(Err_code + 20), 0x4012);
        break;
    case EXIT_CHECK:
        Mess_print((SHORT)Mess_center_x(0x12, 1), 0x40, MESS_STR(18), 0x4012);
        Mess_print((SHORT)Mess_center_x(0x12, 1), 0x54, MESS_STR(19), 0x4012);
        Mess_print((SHORT)Mess_center_x(10, 1), 0x74, MESS_STR(9), 0x4002);
        Mess_print((SHORT)Mess_center_x(10, 1), 0x8C, MESS_STR(10), 0x4002);
        Cursor_disp((SHORT)Mess_center_x(10, 1) - 0x10, Cursor * 0x18 + 0x74);
        break;
    }
    if (Kido_flg)
    {
        p->Bg_kido += 3;
        if (p->Bg_kido > 0x1E)
        {
            p->Bg_kido = 0x1E;
        }
    }
    else
    {
        p->Bg_kido = 0;
    }
    if (Win_flg == 0)
    {
        p->Win_kido = 0;
    }
    else
    {
        p->Win_kido += 3;
        if (p->Win_kido > 0x1E)
        {
            p->Win_kido = 0x1E;
        }
    }
    Mc_prev_slot = p->Msg_idx;
    Fade_adjust(1, p->Win_kido << 7, 0, &p->Win_rect[0]);
    Fade_adjust(2, p->Win_kido << 7, 0, &p->Win_rect[1]);
    Fade_adjust(3, p->Bg_kido << 7, 0, &p->Bg_rect);
}

VOID Cursor_disp(ULONG X, ULONG Y)
{
    if (pMwork->Blink_phase == 0)
    {
        ((PRINT14_VA)Print14)(X, Y, 0, 0, (UCHAR*)"&", 0);
    }
}

VOID Search_f_num(UCHAR* F_num)
{
    UINT i;
    UINT Slot;

    for (i = 0; i < 15; i++)
    {
        F_num[i] = 0xF;
    }
    for (i = 0; i < 15; i++)
    {
        if (pMwork->File_info.num <= i)
        {
            return;
        }
        Slot = (pMwork->File_info.title[i][12] - 48) * 10 + pMwork->File_info.title[i][13] - 48;
        F_num[Slot] = (UCHAR)i;
    }
}

INT Check_card(UCHAR* F_num)
{
    UINT i;
    UINT Status;
    MWORK* p;

    p = pMwork;
    if (p->Ident_sel != 0)
    {
        Card_search(p->Port, &p->File_info, "BASLUS-00748*");
    }
    else
    {
        Card_search(p->Port, &p->File_info, "BASLUS-00421*");
    }
    Search_f_num(F_num);

    if (p->File_info.num != 0)
    {
        for (i = 0; i < 15; i++)
        {
            if (F_num[i] != 0xF)
            {
                if (Card_read(&p->Card_save.Game_play_time, p->File_info.title[F_num[i]], 0x80, 0x200) != 0)
                {
                    goto Failed;
                }
                Memcpy(&p->Save_info[i], &p->Card_save.Game_play_time, 0x80);
            }
        }
        return 0;
    }

Failed:
    Status = Card_check(p->Port);
    if (Status != 0)
    {
        if (Status == 3)
        {
            return 3;
        }
        return Card_format_check(p->Port);
    }
    return 0;
}

VOID Card_blink_head(ULONG Mode)
{
    MWORK* pMw;
    SCHAR Phase;

    pMw = pMwork;
    Phase = pMw->Mark_pulse + pMw->Mark_step;
    pMw->Mark_pulse = Phase;
    if (Phase == 0x0F || Phase == 0)
    {
        pMw->Mark_step *= -1;
    }
    if (pMw->Ident_sel != 0)
    {
        Mess_print(0x16, ((INT)((UINT)pMw->Mark_pulse << 24) >> 27) + 0x24, &Mess_text[Mess_offs[67]], 0x44002);
    }
    else
    {
        Mess_print(0x16, ((INT)((UINT)pMw->Mark_pulse << 24) >> 27) + 0x24, &Mess_text[Mess_offs[66]], 0x44002);
    }
}

BOOL Card_poll(INT Port)
{
    MWORK* pMw;

    pMw = pMwork;
    if (_card_info(Port << 4) != 0)
    {
        pMw->Card_poll_req = 1;
        return pMw->Card_ready != 0;
    }
    return 0;
}

UINT Wslot_check(VOID)
{
    UCHAR Slot0;
    UINT Slot1;

    Mess_print((SHORT)Mess_center_x(0x4B, 1), 0xB2, MESS_STR(7), 0x4002);
    Mess_print((SHORT)Mess_center_x(0x4B, 1), 0xC0, MESS_STR(75), 0x4002);
    Task_sleep(2);
    Slot0 = Card_check(0) & 1;
    Slot1 = Card_check(1);
    return Slot0 | ((Slot1 & 1) << 1);
}

// Memory card save header: 0x26 bytes of icon/status, then the 0x1B-byte save area name
#define MC_HDR_NAME_OFS 0x26

VOID Card_mess_make(VOID* Mess, ULONG Save_data, CHAR Cursor)
{
    tagGLOBAL* pG;

    (VOID)Save_data;
    pG = &G;
    Cursor++;

    if ((G.System_flg & SYS_EX_BATTLE) != 0)
    {
        if ((pG->SaveData.Pl_id & 1) != 0)
        {
            Memcpy(Mess, "\x82\x71\x82\x64\x82\x51\x81\x40\x81\x40\x82\x4f\x82\x4f\x81\x44\x82\x62\x82\x8c\x82\x81\x82\x89\x82\x92\x82\x85\x82\x4f\x81\x5e\x82\x4f\x82\x4f\x81\x5e", 0x26);
        }
        else
        {
            Memcpy(Mess, "\x82\x71\x82\x64\x82\x51\x81\x40\x81\x40\x82\x4f\x82\x4f\x81\x44\x82\x6b\x82\x85\x82\x8f\x82\x8e\x81\x40\x81\x40\x82\x4f\x81\x5e\x82\x4f\x82\x4f\x81\x5e", 0x26);
        }
        if (pG->SaveData.Pl_id == 0x0B)
        {
            Memcpy(Mess, "\x82\x71\x82\x64\x82\x51\x81\x40\x81\x40\x82\x4f\x82\x4f\x81\x44\x82\x62\x82\x88\x82\x92\x82\x89\x82\x93\x81\x40\x82\x4f\x81\x5e\x82\x4f\x82\x4f\x81\x5e", 0x26);
        }
        if (pG->SaveData.Pl_id == 0x0E)
        {
            Memcpy(Mess, "\x82\x71\x82\x64\x82\x51\x81\x40\x81\x40\x82\x4f\x82\x4f\x81\x44\x82\x60\x82\x84\x82\x81\x81\x40\x81\x40\x81\x40\x82\x4f\x81\x5e\x82\x4f\x82\x4f\x81\x5e", 0x26);
        }
        if (pG->SaveData.Pl_id == 0x10)
        {
            Memcpy(Mess, "\x82\x71\x82\x64\x82\x51\x81\x40\x81\x40\x82\x4f\x82\x4f\x81\x44\x81\x48\x81\x48\x81\x48\x81\x48\x81\x48\x81\x48\x81\x48\x81\x5e\x82\x4f\x82\x4f\x81\x5e", 0x26);
        }
        else
        {
            ((UCHAR*)Mess)[0x1D] = ((UCHAR*)Mess)[0x1D] + (CHAR)pG->SaveData.Sce_timer;
        }
    }
    else
    {
        if (G.SaveData.Pl_id != 0xC && G.SaveData.Pl_id != 0xD)
        {
            if ((G.SaveData.Status_bak & 0x40000000) != 0)
            {
                if ((G.SaveData.Pl_id & 1) != 0)
                {
                    Memcpy(Mess, "\x82\x71\x82\x64\x82\x51\x81\x40\x81\x40\x82\x4f\x82\x4f\x81\x44\x82\x62\x82\x8c\x82\x81\x82\x89\x82\x92\x82\x85\x82\x61\x81\x5e\x82\x4f\x82\x4f\x81\x5e", 0x26);
                }
                else
                {
                    Memcpy(Mess, "\x82\x71\x82\x64\x82\x51\x81\x40\x81\x40\x82\x4f\x82\x4f\x81\x44\x82\x6b\x82\x85\x82\x8f\x82\x8e\x82\x61\x81\x40\x81\x40\x81\x5e\x82\x4f\x82\x4f\x81\x5e", 0x26);
                }
            }
            else if ((G.SaveData.Pl_id & 1) != 0)
            {
                Memcpy(Mess, "\x82\x71\x82\x64\x82\x51\x81\x40\x81\x40\x82\x4f\x82\x4f\x81\x44\x82\x62\x82\x8c\x82\x81\x82\x89\x82\x92\x82\x85\x82\x60\x81\x5e\x82\x4f\x82\x4f\x81\x5e", 0x26);
            }
            else
            {
                Memcpy(Mess, "\x82\x71\x82\x64\x82\x51\x81\x40\x81\x40\x82\x4f\x82\x4f\x81\x44\x82\x6b\x82\x85\x82\x8f\x82\x8e\x82\x60\x81\x40\x81\x40\x81\x5e\x82\x4f\x82\x4f\x81\x5e", 0x26);
            }
        }
        else if (G.SaveData.Pl_id == 0xC)
        {
            Memcpy(Mess, "\x82\x71\x82\x64\x82\x51\x81\x40\x81\x40\x82\x4f\x82\x4f\x81\x44\x82\x67\x82\x95\x82\x8e\x82\x8b\x81\x40\x81\x40\x81\x40\x81\x5e\x82\x4f\x82\x4f\x81\x5e", 0x26);
        }
        else
        {
            Memcpy(Mess, "\x82\x71\x82\x64\x82\x51\x81\x40\x81\x40\x82\x4f\x82\x4f\x81\x44\x82\x73\x82\x8f\x82\x86\x82\x95\x81\x40\x81\x40\x81\x40\x81\x5e\x82\x4f\x82\x4f\x81\x5e", 0x26);
        }
    }
    if ((UCHAR)Cursor >= 10)
    {
        ((UCHAR*)Mess)[0x0B] = ((UCHAR*)Mess)[0x0B] + (UCHAR)Cursor / 10;
    }
    else
    {
        Memcpy((UCHAR*)Mess + 10, "\x81\x40", 2);
    }
    if ((pG->SaveData.Status_bak & 0x4000000) != 0)
    {
        Memcpy((UCHAR*)Mess + 8, "\x82\x64", 2);
    }
    if ((pG->SaveData.Status_bak & 0x20000000) != 0)
    {
        Memcpy((UCHAR*)Mess + 8, "\x82\x71", 2);
    }
    if ((pG->SaveData.Status_bak & 2) != 0)
    {
        Memcpy((UCHAR*)Mess + 8, "\x82\x74", 2);
    }
    if ((pG->SaveData.Status_bak & 0x4000) != 0)
    {
        Memcpy((UCHAR*)Mess + 8, "\x82\x61", 2);
    }
    ((UCHAR*)Mess)[0x0D] = ((UCHAR*)Mess)[0x0D] + (UCHAR)Cursor % 10;
    ((UCHAR*)Mess)[0x21] = ((UCHAR*)Mess)[0x21] + (CHAR)(pG->SaveData.Save_cnt / 10);
    ((UCHAR*)Mess)[0x23] = ((UCHAR*)Mess)[0x23] + (CHAR)(pG->SaveData.Save_cnt % 10);
    Memcpy((UCHAR*)Mess + MC_HDR_NAME_OFS, Mc_area_name[pG->SaveData.Save_area], 0x1B);
}

VOID Save_push(VOID)
{
    INT Now;
    ULONG* pSys_flg;
    tagGLOBAL* pG;

    pG = &G;
    G.SaveData.Pl_id = G.Player.Id;
    G.SaveData.Pl_pos_x = (SHORT)G.Player.Pos_x;
    G.SaveData.Pl_pos_y = (SHORT)G.Player.Pos_y;
    G.SaveData.Pl_pos_z = (SHORT)G.Player.Pos_z;
    G.SaveData.Dummy0 = G.Player.Cdir_y;

    if ((G.System_flg & SYS_ENDING) != 0)
    {
        G.SaveData.Game_play_time = 0;
    }
    else
    {
        Now = VSync(-1);
        pG->SaveData.Game_play_time += Now - G.Game_time_offset;
        G.Game_time_offset = VSync(-1);
    }

    pSys_flg = &G.System_flg;
    pG->SaveData.Equip_id = St.Equip_item_id;
    pG->SaveData.Equip_no = St.Equip_item_no;

    if ((*pSys_flg & SYS_EX_BATTLE) != 0)
    {
        G.Status_flg |= STAT_EX_SAVE;
        pG->SaveData.Dummy16 = pG->SaveData.Sce_timer;
        Memcpy(pG->SaveData.ExData3 + 8, pG->ExData + 4, 0x3C);
    }
    if ((*pSys_flg & SYS_EASY_MODE) != 0)
    {
        G.Status_flg |= STAT_EASY_MODE;
    }
    if ((*pSys_flg & SYS_ARRANGE) != 0)
    {
        G.Status_flg |= STAT_ARRANGE_SAVED;
    }
    if ((*pSys_flg & SYS_ALT_DATA_SET) != 0)
    {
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

VOID Load_pop(VOID)
{
    G.Status_flg = G.SaveData.Status_bak;
    if ((G.SaveData.Status_bak & 0x4000000) != 0)
    {
        G.System_flg |= SYS_EASY_MODE;
    }
    if ((G.SaveData.Status_bak & 0x20000000) != 0)
    {
        G.System_flg |= SYS_ARRANGE;
    }
    if ((G.SaveData.Status_bak & 2) != 0)
    {
        G.System_flg |= SYS_ALT_DATA_SET;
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

VOID Clear_event(VOID)
{
    TestEvent(Ev0);
    TestEvent(Ev1);
    TestEvent(Ev2);
    TestEvent(Ev3);
}

VOID Clear_event2(VOID)
{
    TestEvent(Ev10);
    TestEvent(Ev11);
    TestEvent(Ev13);
}

ULONG Card_write(VOID* Head, CHAR Port, CHAR* Name, CHAR* Title, UINT Cap)
{
    UCHAR Verify[512];
    CHAR Fname[32];
    INT Fd;
    INT Try;
    UINT Wrote;
    UINT Attempt;
    LONG Got;
    UINT Blocks;

    memcpy(Fname, Mc_fname_tmpl, 6);
    memset(Fname + 6, 0, 26);

    Blocks = Cap >> 13;
    if ((Cap & 0x1FFF) != 0)
    {
        ((_CARD*)Head)->blockEntry = Blocks + 1;
    }
    else
    {
        ((_CARD*)Head)->blockEntry = Blocks;
    }
    Fname[2] += Port;
    strcpy(Fname + 5, Name);
    strcpy(((_CARD*)Head)->title, Title);

    Fd = open(Fname, ((UINT)((_CARD*)Head)->blockEntry << 16) | 0x200);
    close(Fd);

    for (Attempt = 0; Attempt < 3; Attempt++)
    {
        for (Try = 3; (Fd = open(Fname, 2)) == -1; )
        {
            if (--Try == 0)
            {
                return 1;
            }
        }
        for (Try = 3; (Wrote = write(Fd, Head, Cap)) != Cap; )
        {
            if (--Try == 0)
            {
                return 2;
            }
        }
        close(Fd);

        Fd = open(Fname, 1);
        if (Fd == -1)
        {
            return 2;
        }
        Got = read(Fd, Verify, 0x200);
        close(Fd);

        if (Got == 0x200)
        {
            return 0;
        }
    }
    return 2;
}

ULONG Card_read(VOID* Head, CHAR* Name, size_t Cap, off_t Offset)
{
    CHAR Fname[32];
    INT Fd;
    UINT Attempt;

    memcpy(Fname, Mc_fname_tmpl, 6);
    memset(Fname + 6, 0, 26);
    Fname[2] += pMwork->Port;
    strcpy(Fname + 5, Name);

    for (Attempt = 0; Attempt < 3; Attempt++)
    {
        Fd = open(Fname, 1);
        if (Fd != -1 && lseek(Fd, Offset, 0) != -1 && read(Fd, Head, Cap) == Cap)
        {
            close(Fd);
            return 0;
        }
    }
    return 2;
}

VOID Card_search(CHAR Port, CFILE_INFO* Buff, CHAR* Pattern)
{
    struct DIRENTRY Dir;
    CHAR Fname[32];
    UINT i;

    memcpy(Fname, Mc_fname_tmpl, 6);
    memset(Fname + 6, 0, 26);
    strcpy(Fname + 5, Pattern);
    Fname[2] += Port;

    Buff->num = 0;
    Buff->total_size = 0;
    if (firstfile(Fname, &Dir) == &Dir)
    {
        do
        {
            strcpy((CHAR*)Buff->title[Buff->num], (CHAR*)Dir.name);
            Buff->size[Buff->num] = Dir.size;
            Buff->total_size += Dir.size;
            Buff->num++;
        } while (nextfile(&Dir) == &Dir);
    }

    for (i = 0; i < 15; i++)
    {
        if (i < Buff->num)
        {
            Buff->title[i][20] = 0;
        }
        else
        {
            Buff->title[i][0] = 0;
        }
    }
}

UINT Card_check(INT Port)
{
    INT Tries;
    UINT Status;
    UINT Last;

    Tries = 8;
    Last = 0xFF;
    Clear_event();
    do
    {
        if (_card_info(Port << 4) != 0)
        {
            Status = Get_card_event();
            if (Status == 3)
            {
                return 3;
            }
            if ((Status & 1) == 0 && Status == Last)
            {
                break;
            }
            Last = Status;
        }
    } while (--Tries != 0);

    if (Status == 2)
    {
        Card_clear(Port);
        Status = 0;
    }
    return Status;
}

INT Card_format_check(INT Port)
{
    INT Tries;
    INT Event;

    // Event is left unassigned until the first card event sets it.
    Tries = 3;
    Clear_event();
    do
    {
        if (_card_load(Port << 4) != 0)
        {
            Event = Get_card_event();
            if (Event == 0)
            {
                return 0;
            }
        }
    } while (--Tries != 0);
    return Event;
}

UINT Card_format(INT Port)
{
    UCHAR Key[6];

    memcpy(Key, Mc_fname_tmpl, 6);
    Key[2] += Port;
    return format((CHAR*)Key) ^ 1;
}

ULONG Get_card_event(VOID)
{
    INT Tries;

    Tries = 249999;
    do
    {
        if (TestEvent(Ev0) != 0)
        {
            return 0;
        }
        if (TestEvent(Ev1) != 0)
        {
            return 1;
        }
        if (TestEvent(Ev2) != 0)
        {
            return 2;
        }
    } while (TestEvent(Ev3) == 0 && --Tries != 0);
    return 3;
}

ULONG Get_card_event2(VOID)
{
    INT Tries;

    for (Tries = 249999; Tries != 0; Tries--)
    {
        if (TestEvent(Ev10) != 0)
        {
            return 0;
        }
        if (TestEvent(Ev11) != 0)
        {
            return 1;
        }
        if (TestEvent(Ev13) != 0)
        {
            return 2;
        }
    }
    return 3;
}

INT Card_clear(INT Port)
{
    INT Tries;
    INT Event;

    Tries = 10;
    Event = 2;
    Clear_event2();
    do
    {
        if (_card_clear(Port << 4) != 0)
        {
            Event = Get_card_event2();
            if (Event == 0)
            {
                break;
            }
        }
    } while (--Tries != 0);
    return Event;
}

// Card file name template, "bu00" plus 2 bytes of port/slot digits: 6 content bytes
// followed by 2 uninitialized alignment-pad bytes left by the assembler.
const UCHAR Mc_fname_tmpl[8] =
{
    0x62, 0x75, 0x30, 0x30, 0x3A, 0x00, 0x00, 0xE0
};
