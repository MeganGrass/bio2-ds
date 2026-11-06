/*
 * SND.C - Sound system, BGM and sound effect module
 * Resident Evil 2 (SLUS-00748) decompilation
 * Source: D:\Bio2\prog\SND.C
 */
#include "TYPES.H"
extern CHAR Vab_id[];	/* no size here: CCPSX then keeps Vab_id addresses in registers across neighbouring accesses, as DS does for this module */
#include <LIBCD.H>
#include <LIBDS.H>
#include <LIBGPU.H>
#include <LIBGS.H>
#include <LIBGTE.H>
#include <LIBSND.H>
#include <LIBSPU.H>
/* Detailed voice-volume calls, declared as retail snd.c:103-104 declares them */
extern SHORT SsUtGetDetVVol(SHORT vc, SHORT *detvoll, SHORT *detvolr);
extern SHORT SsUtSetDetVVol(SHORT vc, SHORT detvoll, SHORT detvolr);
#include "CONFIG.H"
#include "SND.H"
#include "PAD.H"
#include "CD.H"
#include "DIESPR.H"
#include "DOOR.H"
#include "EM_SUB.H"
#include "ESP.H"
#include "ESP_R.H"
#include "JOINT.H"
#include "MAIN.H"
#include "MD_SUB.H"
#include "MONITOR.H"
#include "OMA.H"
#include "PLAYER.H"
#include "SCA.H"
#include "SCE_AT.H"
#include "SUB.H"
#include "CONFIG.H"
#include "DIEDEMO.H"
#include "MOVIE.H"
#include "PL_WEP.H"
#include "ROOM.H"
#include "SCE2.H"
#include "FILECODE.H"
#include "flag.h"
#include "DIVCHK.H"


/* DS 0x800a7b1c (EnemSE_floc) */
tagfpos EnemSE_floc[146] = {
	{ 0x00000ca8, 0x0000, 0x00, 0x00 },
	{ 0x00011fe0, 0x0002, 0x00, 0x09 },
	{ 0x00000ca8, 0x0026, 0x00, 0x00 },
	{ 0x000128e0, 0x0028, 0x00, 0x36 },
	{ 0x00000ca8, 0x004e, 0x00, 0x00 },
	{ 0x00012810, 0x0050, 0x00, 0x1b },
	{ 0x00000ca8, 0x0076, 0x00, 0x00 },
	{ 0x00012ed0, 0x0078, 0x00, 0x5f },
	{ 0x00000ca8, 0x009e, 0x00, 0x00 },
	{ 0x00011b90, 0x00a0, 0x00, 0x75 },
	{ 0x00000ca8, 0x00c4, 0x00, 0x00 },
	{ 0x000124c0, 0x00c6, 0x00, 0x7a },
	{ 0x00000ca8, 0x00eb, 0x00, 0x00 },
	{ 0x0000f8f0, 0x00ed, 0x00, 0x7e },
	{ 0x00000ca8, 0x010d, 0x00, 0x00 },
	{ 0x0000bcf0, 0x010f, 0x00, 0x38 },
	{ 0x00000ca8, 0x0127, 0x00, 0x00 },
	{ 0x00015150, 0x0129, 0x00, 0x26 },
	{ 0x00000ca8, 0x0154, 0x00, 0x00 },
	{ 0x00015150, 0x0156, 0x00, 0x26 },
	{ 0x00000ca8, 0x0181, 0x00, 0x00 },
	{ 0x00007e50, 0x0183, 0x00, 0x5e },
	{ 0x00000ca8, 0x0193, 0x00, 0x00 },
	{ 0x000096d0, 0x0195, 0x00, 0x77 },
	{ 0x00000ca8, 0x01a8, 0x00, 0x00 },
	{ 0x00006880, 0x01aa, 0x00, 0x20 },
	{ 0x00000ca8, 0x01b8, 0x00, 0x00 },
	{ 0x000180e0, 0x01ba, 0x00, 0x56 },
	{ 0x00000ca8, 0x01eb, 0x00, 0x00 },
	{ 0x0000f0c0, 0x01ed, 0x00, 0x24 },
	{ 0x00000ca8, 0x020c, 0x00, 0x00 },
	{ 0x00016400, 0x020e, 0x00, 0x3e },
	{ 0x00000ea8, 0x023b, 0x00, 0x00 },
	{ 0x000094a0, 0x023d, 0x00, 0x53 },
	{ 0x00000ca8, 0x0250, 0x00, 0x00 },
	{ 0x0000f430, 0x0252, 0x00, 0x12 },
	{ 0x00000ca8, 0x0271, 0x00, 0x00 },
	{ 0x000102c0, 0x0273, 0x00, 0x1c },
	{ 0x00000ca8, 0x0294, 0x00, 0x00 },
	{ 0x0001ecc0, 0x0296, 0x00, 0x5c },
	{ 0x00000ca8, 0x02d4, 0x00, 0x00 },
	{ 0x0001dd20, 0x02d6, 0x00, 0x1a },
	{ 0x00000ca8, 0x0312, 0x00, 0x00 },
	{ 0x0001fe00, 0x0314, 0x00, 0x72 },
	{ 0x00000ca8, 0x0354, 0x00, 0x00 },
	{ 0x0000da70, 0x0356, 0x00, 0x10 },
	{ 0x00000ea8, 0x0372, 0x00, 0x00 },
	{ 0x0001d8b0, 0x0374, 0x00, 0x1f },
	{ 0x00000ea8, 0x03b0, 0x00, 0x00 },
	{ 0x00019530, 0x03b2, 0x00, 0x25 },
	{ 0x00000ea8, 0x03e5, 0x00, 0x00 },
	{ 0x00017a10, 0x03e7, 0x00, 0x2a },
	{ 0x00000ca8, 0x0417, 0x00, 0x00 },
	{ 0x0000d950, 0x0419, 0x00, 0x63 },
	{ 0x00000ca8, 0x0435, 0x00, 0x00 },
	{ 0x000014a0, 0x0437, 0x00, 0x2c },
	{ 0x00000ea8, 0x043a, 0x00, 0xff },
	{ 0x00005e50, 0x043c, 0x00, 0x3b },
	{ 0x00000ea8, 0x0448, 0x00, 0xff },
	{ 0x00005e30, 0x044a, 0x00, 0x01 },
	{ 0x00000ea8, 0x0456, 0x00, 0xff },
	{ 0x00007100, 0x0458, 0x00, 0x04 },
	{ 0x00000ea8, 0x0467, 0x00, 0xff },
	{ 0x00006130, 0x0469, 0x00, 0x22 },
	{ 0x00000ea8, 0x0476, 0x00, 0x00 },
	{ 0x0001d1a0, 0x0478, 0x00, 0x28 },
	{ 0x00000ea8, 0x04b3, 0x00, 0x00 },
	{ 0x0001c770, 0x04b5, 0x00, 0x67 },
	{ 0x00000ea8, 0x04ee, 0x00, 0x00 },
	{ 0x0001c770, 0x04f0, 0x00, 0x67 },
	{ 0x00000ea8, 0x0529, 0x00, 0x00 },
	{ 0x00019d50, 0x052b, 0x00, 0x32 },
	{ 0x00000ea8, 0x055f, 0x00, 0x00 },
	{ 0x0001d890, 0x0561, 0x00, 0x66 },
	{ 0x00000ea8, 0x059d, 0x00, 0x00 },
	{ 0x000191a0, 0x059f, 0x00, 0x1f },
	{ 0x00000ea8, 0x05d2, 0x00, 0x00 },
	{ 0x000180e0, 0x05d4, 0x00, 0x3b },
	{ 0x00000ea8, 0x0605, 0x00, 0x00 },
	{ 0x0001c1b0, 0x0607, 0x00, 0x4e },
	{ 0x00000ea8, 0x0640, 0x00, 0x00 },
	{ 0x0001c770, 0x0642, 0x00, 0x67 },
	{ 0x00000ea8, 0x067b, 0x00, 0x00 },
	{ 0x0001dd80, 0x067d, 0x00, 0x0a },
	{ 0x00000ea8, 0x06b9, 0x00, 0x00 },
	{ 0x0001dfb0, 0x06bb, 0x00, 0x2a },
	{ 0x00000ea8, 0x06f7, 0x00, 0x00 },
	{ 0x00019aa0, 0x06f9, 0x00, 0x0b },
	{ 0x00000ea8, 0x072d, 0x00, 0x00 },
	{ 0x000189e0, 0x072f, 0x00, 0x3e },
	{ 0x00000ea8, 0x0761, 0x00, 0x00 },
	{ 0x0001c770, 0x0763, 0x00, 0x67 },
	{ 0x00000ea8, 0x079c, 0x00, 0x00 },
	{ 0x00013850, 0x079e, 0x00, 0x20 },
	{ 0x00000ca8, 0x07c6, 0x00, 0x00 },
	{ 0x00012810, 0x07c8, 0x00, 0x1b },
	{ 0x00000ea8, 0x07ee, 0x00, 0x00 },
	{ 0x0001beb0, 0x07f0, 0x00, 0x64 },
	{ 0x00000ea8, 0x0828, 0x00, 0x00 },
	{ 0x0001d1a0, 0x082a, 0x00, 0x28 },
	{ 0x00000ea8, 0x0865, 0x00, 0x00 },
	{ 0x0001d1a0, 0x0867, 0x00, 0x28 },
	{ 0x00000ea8, 0x08a2, 0x00, 0x00 },
	{ 0x0001d2d0, 0x08a4, 0x00, 0x7e },
	{ 0x00000ea8, 0x08df, 0x00, 0x00 },
	{ 0x0001d3a0, 0x08e1, 0x00, 0x53 },
	{ 0x00000ea8, 0x091c, 0x00, 0x00 },
	{ 0x00019d50, 0x091e, 0x00, 0x34 },
	{ 0x00000ea8, 0x0952, 0x00, 0x00 },
	{ 0x00018c90, 0x0954, 0x00, 0x02 },
	{ 0x00000ea8, 0x0986, 0x00, 0x00 },
	{ 0x00018530, 0x0988, 0x00, 0x03 },
	{ 0x00000ea8, 0x09b9, 0x00, 0x00 },
	{ 0x0001bc60, 0x09bb, 0x00, 0x20 },
	{ 0x00000ea8, 0x09f3, 0x00, 0x00 },
	{ 0x00017c90, 0x09f5, 0x00, 0x6f },
	{ 0x00000ea8, 0x0a25, 0x00, 0x00 },
	{ 0x000185c0, 0x0a27, 0x00, 0x6d },
	{ 0x00000ea8, 0x0a58, 0x00, 0x00 },
	{ 0x0001f710, 0x0a5a, 0x00, 0x0f },
	{ 0x00000ea8, 0x0a99, 0x00, 0x00 },
	{ 0x0000c980, 0x0a9b, 0x00, 0x52 },
	{ 0x00000ea8, 0x0ab5, 0x00, 0x00 },
	{ 0x0001ca00, 0x0ab7, 0x00, 0x65 },
	{ 0x00000ea8, 0x0af1, 0x00, 0x00 },
	{ 0x00014c30, 0x0af3, 0x00, 0x31 },
	{ 0x00000ea8, 0x0b1d, 0x00, 0x00 },
	{ 0x00013b70, 0x0b1f, 0x00, 0x3c },
	{ 0x00000ea8, 0x0b47, 0x00, 0x00 },
	{ 0x00011e20, 0x0b49, 0x00, 0x58 },
	{ 0x00000ea8, 0x0b6d, 0x00, 0x00 },
	{ 0x00010890, 0x0b6f, 0x00, 0x3f },
	{ 0x00000ea8, 0x0b91, 0x00, 0x00 },
	{ 0x0000f7d0, 0x0b93, 0x00, 0x4d },
	{ 0x00000ca8, 0x0bb2, 0x00, 0x00 },
	{ 0x0000f430, 0x0bb4, 0x00, 0x12 },
	{ 0x00000ca8, 0x0bd3, 0x00, 0x00 },
	{ 0x0000f430, 0x0bd5, 0x00, 0x12 },
	{ 0x00000ea8, 0x0bf4, 0x00, 0x00 },
	{ 0x00012df0, 0x0bf6, 0x00, 0x60 },
	{ 0x00000ea8, 0x0c1c, 0x00, 0x00 },
	{ 0x0001d5c0, 0x0c1e, 0x00, 0x30 },
	{ 0x00000ea8, 0x0c59, 0x00, 0x00 },
	{ 0x0001c500, 0x0c5b, 0x00, 0x12 },
	{ 0x00000ea8, 0x0c94, 0x00, 0xff },
	{ 0x00017060, 0x0c96, 0x00, 0x37 }
};

/* DS 0x800a7fac (Cd_watchdog_cnt): CD stall counter. DS has it in .data with the value 0, between EnemSE_floc and LRVT */
ULONG Cd_watchdog_cnt = 0;

/* DS 0x800a7fb0 (LRVT) */
UCHAR LRVT[128] = {
	0x7f, 0x7f, 0x7f, 0x7f, 0x7f, 0x7f, 0x7e, 0x7e, 0x7e, 0x7e, 0x7e, 0x7d, 0x7d, 0x7d, 0x7d, 0x7c,
	0x7c, 0x7c, 0x7b, 0x7b, 0x7b, 0x7a, 0x7a, 0x79, 0x79, 0x78, 0x77, 0x76, 0x75, 0x74, 0x73, 0x72,
	0x71, 0x70, 0x6f, 0x6e, 0x6d, 0x6c, 0x6b, 0x6a, 0x69, 0x68, 0x67, 0x66, 0x65, 0x64, 0x63, 0x62,
	0x61, 0x60, 0x5f, 0x5e, 0x5d, 0x5c, 0x5b, 0x5a, 0x59, 0x58, 0x57, 0x56, 0x55, 0x54, 0x53, 0x52,
	0x51, 0x50, 0x4f, 0x4e, 0x4d, 0x4c, 0x4b, 0x4a, 0x49, 0x48, 0x47, 0x46, 0x45, 0x44, 0x43, 0x42,
	0x41, 0x40, 0x3f, 0x3e, 0x3d, 0x3c, 0x3b, 0x3a, 0x39, 0x38, 0x37, 0x36, 0x35, 0x34, 0x33, 0x32,
	0x31, 0x30, 0x2f, 0x2e, 0x2d, 0x2c, 0x2b, 0x2a, 0x29, 0x28, 0x27, 0x26, 0x25, 0x24, 0x23, 0x22,
	0x21, 0x20, 0x1f, 0x1e, 0x1d, 0x1c, 0x1b, 0x1a, 0x19, 0x18, 0x17, 0x16, 0x15, 0x14, 0x13, 0x12
};

/* DS 0x800a8030 (PANVT) */
UCHAR PANVT[128] = {
	0x00, 0x02, 0x04, 0x06, 0x08, 0x0a, 0x0c, 0x0e, 0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17,
	0x18, 0x19, 0x1a, 0x1b, 0x1c, 0x1d, 0x1e, 0x1f, 0x20, 0x21, 0x22, 0x23, 0x23, 0x24, 0x24, 0x25,
	0x25, 0x26, 0x26, 0x27, 0x27, 0x28, 0x28, 0x29, 0x29, 0x29, 0x2a, 0x2a, 0x2a, 0x2b, 0x2b, 0x2b,
	0x2c, 0x2c, 0x2c, 0x2d, 0x2d, 0x2d, 0x2e, 0x2e, 0x2e, 0x2f, 0x2f, 0x2f, 0x30, 0x30, 0x30, 0x31,
	0x31, 0x31, 0x32, 0x32, 0x32, 0x33, 0x33, 0x33, 0x34, 0x34, 0x34, 0x35, 0x35, 0x35, 0x36, 0x36,
	0x36, 0x37, 0x37, 0x37, 0x38, 0x38, 0x38, 0x39, 0x39, 0x39, 0x3a, 0x3a, 0x3a, 0x3b, 0x3b, 0x3b,
	0x3c, 0x3c, 0x3c, 0x3d, 0x3d, 0x3d, 0x3e, 0x3e, 0x3e, 0x3f, 0x3f, 0x3f, 0x40, 0x40, 0x40, 0x41,
	0x41, 0x41, 0x42, 0x42, 0x42, 0x43, 0x43, 0x43, 0x44, 0x44, 0x44, 0x45, 0x45, 0x45, 0x45, 0x46
};

/* DS 0x800A80B0 (nroom): Bgm_room_tbl base index per stage */
UCHAR nroom[8] = {
	0x00, 0x1F, 0x3D, 0x4D, 0x60, 0x6C, 0x86, 0x00,
};

/* DS 0x800A80B8 (Core_edh): COREnn_EDH names (FILECODE.H), by core_type_no */
USHORT Core_edh[24] = {
	CORE00_EDH, CORE01_EDH, CORE00_EDH, CORE01_EDH,
	CORE00_EDH, CORE01_EDH, CORE00_EDH, CORE01_EDH,
	CORE00_EDH, CORE01_EDH, CORE00_EDH, CORE0B_EDH,
	CORE0C_EDH, CORE0D_EDH, CORE0E_EDH, CORE0F_EDH,
	CORE10_EDH, CORE11_EDH, CORE12_EDH, CORE13_EDH,
	CORE14_EDH, CORE15_EDH, CORE00_EDH, CORE00_EDH,
};

/* DS 0x800A80E8 (Core_vbd): COREnn_VB names (FILECODE.H), by core_type_no */
USHORT Core_vbd[24] = {
	CORE00_VB, CORE01_VB, CORE00_VB, CORE01_VB,
	CORE00_VB, CORE01_VB, CORE00_VB, CORE01_VB,
	CORE00_VB, CORE01_VB, CORE00_VB, CORE0B_VB,
	CORE0C_VB, CORE0D_VB, CORE0E_VB, CORE0F_VB,
	CORE10_VB, CORE11_VB, CORE12_VB, CORE13_VB,
	CORE14_VB, CORE15_VB, CORE00_VB, CORE00_VB,
};

/* DS 0x800A8118 (Arms_edh): ARMSnn_EDH names (FILECODE.H), by arms_type_no */
USHORT Arms_edh[20] = {
	ARMS01_EDH, ARMS01_EDH, ARMS02_EDH, ARMS03_EDH,
	ARMS04_EDH, ARMS05_EDH, ARMS06_EDH, ARMS07_EDH,
	ARMS08_EDH, ARMS09_EDH, ARMS0A_EDH, ARMS0B_EDH,
	ARMS0C_EDH, ARMS0D_EDH, ARMS0E_EDH, ARMS0F_EDH,
	ARMS10_EDH, ARMS11_EDH, ARMS12_EDH, ARMS13_EDH,
};

/* DS 0x800dbb78 (pEdt_adr): one EDT table pointer per sound bank (EDT_TABLE_WORK, CONFIG.H; slot use in SND.H). Zero at
 * start; DS allocates it with the common symbols in .bss, so it has no initialiser here. DS words 0x800dbb88 and
 * 0x800dbb8c (named UnkSndFlg0 and UnkSndSysFlg0 before) are its slots [4] and [5], not objects of their own. */
/* DS 0x800dbb70 (Fade_rtn): BGM fade state (0 idle, 1 fading, 2 done), its own object ahead of pEdt_adr */
UCHAR Fade_rtn;
EDT_TABLE_WORK *pEdt_adr[6];
/* DS 0x800dfadf (Fade_time) */
UCHAR Fade_time;
/* DS 0x800e8988 (Sesz) */
INT Sesz;

/* DS 0x80059438 (Snd_sys_init) */
/* STRICT */
void Snd_sys_init(void)
{
	long i;

	Snd_sys_init_sub();
	SsInit();
	SsSetTableSize((char *)Seq_table, 3, 1);
	SsSetTickMode(1);
	SsUtSetReverbType(3);
	do {
		i = SpuClearReverbWorkArea(3);
	} while (i == -1);
	SsUtReverbOn();
	SsUtSetReverbDepth(RevD_vol.left, RevD_vol.right);
	SsSetReservedVoice(22);
	Snd_sys_start(1);
	return;
}

/* DS 0x800594c8 (Snd_vab_close) */
/* STRICT */
void Snd_vab_close(int Slot, int Flg)
{
	if (Flg != 0) {
		SsVabClose((short)(signed char)Vab_id[Slot]);
		/* DS stores the -1 as a signed byte (addiu -1, sb), so the element is written through a signed char pointer */
		*((signed char *)&Vab_id[Slot]) = -1;
	}
	return;
}

/* DS 0x80059514 (Snd_sys_init2) */
/* STRICT */
void Snd_sys_init2(void)
{
	/* Both walks are index loops on one unsigned counter. CCPSX turns each into pointer steps and removes the
	   counter (the beta debug records list no locals for this function); the unsigned counter gives the sltu
	   end test that DS uses in both loops. */
	ULONG cnt0;

	RoomVbSize = 0;
	MainVbSize = 0;
	Reverb_flg = 0;
	/* Release the three sequence slots: a slot in use (Flg set) is stopped if SsIsEos reports it still playing
	   and its Flg is cleared; an open slot (Seq_no >= 0) is closed and marked free with -1. */
	for (cnt0 = 0; cnt0 < 3; cnt0++) {
		if (Seq_ctr[cnt0].Flg != 0) {
			if (SsIsEos((short)Seq_ctr[cnt0].Seq_no, 0) != 0) {
				SsSeqStop((short)Seq_ctr[cnt0].Seq_no);
			}
			Seq_ctr[cnt0].Flg = 0;
		}
		if (Seq_ctr[cnt0].Seq_no >= 0) {
			SsSeqClose((short)Seq_ctr[cnt0].Seq_no);
			Seq_ctr[cnt0].Seq_no = -1;
		}
	}
	SsUtAllKeyOff(0);
	/* Close every open VAB slot (Vab_id[0..6]). DS keeps -1 in one saved register for both the compare and the
	   store, so the element is written through a signed char pointer; an unsigned store needs a second
	   constant (255). DS forms the loop end from the start pointer (addiu s2,s0,7); CCPSX at -G 16 treats the
	   7-byte Vab_id as small data and loads Vab_id+7 as a constant instead. */
	for (cnt0 = 0; cnt0 < 7; cnt0++) {
		if ((signed char)Vab_id[cnt0] != -1) {
			SsVabClose((short)(signed char)Vab_id[cnt0]);
			*((signed char *)&Vab_id[cnt0]) = -1;
		}
	}
	return;
}

/* DS: function at 0x8007f358 (Ghidra label _SpuInit) keys off every voice (54-byte voice stride); LIBSND SsUtAllKeyOff appears to match */
/* DS 0x80059634 (Snd_sys_Allvoff) */
/* STRICT */
void Snd_sys_Allvoff(void)
{
	SsUtAllKeyOff(0);
	return;
}

/* DS 0x80059654 (Snd_sys_init_sub) */
/* STRICT */
void Snd_sys_init_sub(void)
{
	int i;

	Snd_fade_state = 0;
	Fade_time = 0;
	Snd_sys_once = 0;
	Snd_cd_on = 0;
	*(ULONG *)&Main_vol = 0x7f007f;
	*(ULONG *)&Rev_vol = 0x400040;
	*(ULONG *)&RevD_vol = 0x400040;
	*(ULONG *)&Cd_vol = 0x7f007f;
	*((signed char *)&Vab_id[3]) = -1;
	*((signed char *)&Vab_id[2]) = -1;
	*((signed char *)&Vab_id[1]) = -1;
	*((signed char *)&Vab_id[0]) = -1;
	*((signed char *)&Vab_id[6]) = -1;
	*((signed char *)&Vab_id[5]) = -1;
	*((signed char *)&Vab_id[4]) = -1;
	i = 24;
	do {
		i--;
		*(USHORT *)&Se_pri[i] = 0;
		*(ULONG *)(sel_no + i * 0x20) = 0;
		*(ULONG *)(sel_no + i * 0x20 + 4) = 0;
		*(ULONG *)(sel_no + i * 0x20 + 8) = 0;
		*(ULONG *)(sel_no + i * 0x20 + 12) = 0;
		*(ULONG *)(sel_no + i * 0x20 + 16) = 0;
		*(ULONG *)(sel_no + i * 0x20 + 20) = 0;
		*(ULONG *)(sel_no + i * 0x20 + 24) = 0;
		*(ULONG *)(sel_no + i * 0x20 + 28) = 0;
	} while (i != 0);
	pEdt_adr[0] = (EDT_TABLE_WORK *)0x801fb700;	/* DS 0x801fb700 (Door_snd_head buffer, addressed by constant) */
	pEdt_adr[1] = (EDT_TABLE_WORK *)Arms_edt_buf;
	pEdt_adr[5] = 0;
	pEdt_adr[3] = 0;
	pEdt_adr[2] = 0;
	return;
}

/* DS 0x800597a4 (Snd_key_off_all) */
/* STRICT */
void Snd_key_off_all(void)
{
	int i;
	int Ofs;
	ULONG voice_bit;
	SpuVoiceAttr Voice_info;

	i = 24;
	do {
		i--;
		voice_bit = 1 << i;
		if (SpuGetKeyStatus(voice_bit) != 0) {
			Voice_info.voice = voice_bit;
			/* DS: function at 0x8007975c is module S_GVA of the PSY-Q 3.7 LIBSPU, in which SpuGetVoiceAttr appears to match */
			SpuGetVoiceAttr(&Voice_info);
			/* Voice_info.addr: SPU start address field */
			if ((ULONG)(Voice_info.addr - 0x14441) < 169999) {
				SpuSetKey(0, voice_bit);
			}
		}
	} while (i != 0);
	/* Second walk over the 24 sel_no request records (0x20 bytes each), from record 23 down to record 0.
	* The counter counts down and the record offset is i * 0x20. CCPSX turns that offset into its own
	* register (DS v1), which starts at 0x300, loses 0x20 at the top of each pass and ends the loop at 0
	* (bne on v1, with the decrement in the delay slot). Because the offset register is made by loop
	* strength reduction, DS sets it to 0x300 after the two compare constants 4 and 3 have been loaded
	* (0x80059824..0x8005982c), not before them. Each field is reached as sel_no + field + offset. */
	i = 24;
	do {
		i--;
		Ofs = i * 0x20;
		if ((*(short *)(sel_no + Ofs + 4) != 4) || (sel_no[Ofs + 1] != 3)) {
			sel_no[Ofs] = 0;
			*(short *)(sel_no + Ofs + 0x12) = 0;
		}
	} while (i != 0);
	return;
}

/* DS 0x800598a8 (Snd_sys_init_sub2) */
/* STRICT */
void Snd_sys_init_sub2(void)
{
	int k;

	RoomVbSize = 0;
	MainVbSize = 0;
	Bgm.Sub = 0xff;
	Bgm.Main = 0xff;
	/* Walks the three SEQCTR entries from the last one down. Each entry is written as two words: Flg (0), Ctrl,
	 * Seq_no and Vab_id (0xff, -1) as 0xffffff00, and Vol.left and Vol.right (0x6e) as 0x006e006e. */
	k = 3;
	do {
		k--;
		*(ULONG *)&Seq_ctr[k] = 0xffffff00;
		*(ULONG *)&Seq_ctr[k].Vol = 0x006e006e;
	} while (k != 0);
	return;
}

/* DS: function at 0x8007d650 (Ghidra label SpuInitHot) is offset 0x268 of LIBSND module SSSTART, where SsStart appears to match */
/* DS 0x8005990c (Snd_sys_start) */
/* STRICT */
void Snd_sys_start(UCHAR ck)
{
	if (ck != 0) {
		SsStart();
	}
	SsSetMVol(Main_vol.left, Main_vol.right);
	SsSetRVol(Rev_vol.left, Rev_vol.right);
	SsSetSerialAttr(0, 0, 0);
	SsSetSerialVol(0, Cd_vol.left, Cd_vol.right);
	return;
}

/* DS 0x8005998c (Snd_sys_stereo) */
/* STRICT */
void Snd_sys_stereo(UCHAR sorm)
{
	DslATV volume[2];

	if ((sorm & 1) != 0) {
		Cd_set_stereo(0);
		SsSetMono();
		volume[0].val0 = 63;
		volume[0].val1 = 63;
		volume[0].val2 = 63;
		volume[0].val3 = 63;
	} else {
		Cd_set_stereo(1);
		SsSetStereo();
		volume[0].val0 = 127;
		volume[0].val1 = 0;
		volume[0].val2 = 127;
		volume[0].val3 = 0;
	}
	DsMix(volume);
	return;
}

/* DS 0x80059a00 (Snd_sys_core_set) */
/* Ported from retail snd.c. Differences from the previous port: retail keeps every Vab_id read/write
 * plain (no (signed char)/(short) casts and no short temporary for the SsVabOpenHeadSticky result, which
 * retail calls undeclared and stores straight into ((signed char *)Vab_id)[4]); the retry counters live in registers and
 * Retry2 is only bumped on a failed SsVabTransBody; the EDT pointer goes through one pData register. */
void Snd_sys_core_set(UCHAR core_type_no, UCHAR sw)
{
	register ULONG Size;
	register UCHAR *pData;
	register ULONG Retry;
	register ULONG Retry2;

	Snd_cd_on = 1;
	Retry = 0;
	Retry2 = 0;
retry:
	Task_sleep(1);
	SpuSetTransferMode(0);
	if (((signed char *)Vab_id)[4] != -1) {
		SsVabClose(((signed char *)Vab_id)[4]);
		((signed char *)Vab_id)[4] = -1;
	}
	pData = Core_edt_buf;
	pEdt_adr[4] = (EDT_TABLE_WORK *)pData;
	Size = Cd_read(Core_edh[core_type_no], (ULONG *)pData, 1, (UCHAR *)"              CORE EDH");
	pVh_tbl[4] = (ULONG *)(pData + *(ULONG *)(pData + Size - 8));
	do {
		Task_sleep(1);
	} while (SsVabTransCompleted(0) == 0);
	((signed char *)Vab_id)[4] = SsVabOpenHeadSticky((UCHAR *)pVh_tbl[4], 4, 0x1020);
	if (((signed char *)Vab_id)[4] == -1) {
		Retry++;
		Snd_vab_close(4, 0);
		if (Retry == 8) goto give_up;
		goto retry;
	}
	Retry = 0;
	if (sw == 4) {
		Cd_read(Core_vbd[core_type_no], (ULONG *)0x80198000, 0, (UCHAR *)"              CORE VBD");
		if (SsVabTransBody((UCHAR *)0x80198000, ((signed char *)Vab_id)[4]) == -1) {
			Retry2++;
			Snd_vab_close(((signed char *)Vab_id)[4], 0x1020);
			if (Retry2 != 8) goto retry;
give_up:
			Task_sleep(1);
			return;
		}
		Cd_watchdog_cnt = 0;
		while (SsVabTransCompleted(0) == 0) {
			Snd_cd_watchdog();
			Task_sleep(1);
		}
	} else {
		if (Cd_read_s(Core_vbd[core_type_no], 0, (ULONG *)0x801bfa14, ((signed char *)Vab_id)[4], (UCHAR *)"              CORE VBD") == -1) goto retry;
		Pl_set_packet();
	}
	Task_sleep(1);
	Snd_cd_on = 0;
}

/* DS 0x80059c74 (Snd_sys_arms_set) */
/* STRICT: 120/120, EXACT. Three statement-shape fixes, no header change: (1) the two init stores
 * reordered to `Snd_cd_on = 1; retry_cnt = 0;`, matching retail's constant-before-prologue-save
 * order; (2) the VbSize-trim expression combined into retail's single grouped subtraction,
 * `VbSize -= 0xa10 + ((UINT)(...)->ps << 9); VbSize &= 0xfffffff0;` instead of two separate
 * statements; (3) the oversize-VAB wait loop reuses VbSize itself as its own countdown (as retail
 * does, since VbSize's live range then spans the Task_sleep call and forces it into a callee-saved
 * register) instead of a separate `int wait_cnt` local, which is what made the remaining words a
 * pure register-class mismatch (s0 vs v0/v1) rather than a logic difference. */
void Snd_sys_arms_set(UCHAR arms_type_no)
{
	short sts;
	ULONG cd_ret;
	int vab_off;
	register ULONG VbSize;
	register UCHAR *pData;
	int retry_cnt;

	Snd_cd_on = 1;
	retry_cnt = 0;
retry:
	Task_sleep(1);
	SpuSetTransferMode(0);
	if ((signed char)Vab_id[1] != -1) {
		SsVabClose((short)(signed char)Vab_id[1]);
		*((signed char *)&Vab_id[1]) = -1;
	}
	pData = Arms_edt_buf;
	cd_ret = Cd_read((UINT)((USHORT *)Arms_edh)[arms_type_no], (ULONG *)pData, 1, (UCHAR *)"              ARMS EDT");
	vab_off = EDT_VAB_OFS(pData, cd_ret);
	pVh_tbl[1] = (ULONG *)(pData + vab_off);
	VbSize = ((VabHdr *)pVh_tbl[1])->fsize;
	VbSize -= 0xa10 + ((UINT)((VabHdr *)pVh_tbl[1])->ps << 9);
	VbSize &= 0xfffffff0;
	if (36000 < VbSize) {
		VbSize = 0x96;
		do {
			Task_sleep(1);
			VbSize--;
		} while (VbSize != 0);
		return;
	}
	do {
		Task_sleep(1);
		sts = SsVabTransCompleted(0);
	} while (sts == 0);
	sts = SsVabOpenHeadSticky((UCHAR *)pVh_tbl[1], 1, 0xb7a0);
	Vab_id[1] = (char)sts;
	if ((int)(signed char)Vab_id[1] == -1) {
		retry_cnt++;
		Snd_vab_close(1, 0);
		if (retry_cnt == 8) {
			Task_sleep(1);
			return;
		}
		goto retry;
	}
	retry_cnt = 0;
	cd_ret = Cd_read_s((UINT)((USHORT *)Arms_vbd)[arms_type_no], 0, (ULONG *)0x801bfa14, (int)(signed char)Vab_id[1], (UCHAR *)"              ARMS VBD");		/* DS 0x801bfa14 (Font_tim_buf) */
	if (cd_ret != 0xffffffff) {
		Pl_set_packet();
		Task_sleep(1);
		Snd_cd_on = 0;
		return;
	}
	goto retry;
}

/* DS 0x80059e54 (Snd_sys_room_set) */
/* Statement order as in DS: the header loads for Reverb_flg and RoomVbSize come first, then the room EDT pointer goes to
 * pEdt_adr[2] and pEdt_adr[5] (two stores of one value, slot 5 first), then the VAB header pointer to pVh_tbl[2]. The
 * code equals DS apart from address fields. */
void Snd_sys_room_set(void)
{
	short sts;
	int retry_cnt;
	int trans_cnt;

	Snd_cd_on = 1;
	retry_cnt = 0;
	trans_cnt = 0;
retry:
	Task_sleep(1);
	SpuSetTransferMode(0);
	Snd_key_off_all();
	if ((signed char)Vab_id[2] != -1) {
		SsVabClose((short)(signed char)Vab_id[2]);
		*((signed char *)&Vab_id[2]) = -1;
	}
	if ((signed char)Vab_id[3] != -1) {
		SsVabClose((short)(signed char)Vab_id[3]);
		*((signed char *)&Vab_id[3]) = -1;
	}
	if ((G.pRoom)->pVh0 == (ULONG *)0x0) {
		RoomVbSize = 0;
		return;
	}
	Reverb_flg = (G.pRoom)->Reverb_lv << 2;
	RoomVbSize = ((VabHdr *)(G.pRoom)->pVh0)->fsize;
	RoomVbSize -= 0xa20 + (((VabHdr *)(G.pRoom)->pVh0)->ps << 9);
	RoomVbSize &= ~0xf;
	pEdt_adr[2] = pEdt_adr[5] = (EDT_TABLE_WORK *)(G.pRoom)->pEdt0;
	pVh_tbl[2] = (G.pRoom)->pVh0;
	do {
		Task_sleep(1);
		sts = SsVabTransCompleted(0);
	} while (sts == 0);
	sts = SsVabOpenHeadSticky((UCHAR *)pVh_tbl[2], 2, 0x14440);
	Vab_id[2] = (char)sts;
	if ((signed char)Vab_id[2] == -1) {
		retry_cnt++;
		Snd_vab_close(2, 0);
		if (retry_cnt == 8) goto room_load_done;
		goto retry;
	}
	retry_cnt = 0;
	sts = SsVabTransBody((UCHAR *)(G.pRoom)->pVb0, (short)(signed char)Vab_id[2]);
	if (sts == -1) {
		trans_cnt++;
		Snd_vab_close((int)(signed char)Vab_id[2], 0x14440);
		if (trans_cnt != 8) goto retry;
room_load_done:
		Task_sleep(1);
		return;
	}
	Cd_watchdog_cnt = 0;
	while (sts = SsVabTransCompleted(0), sts == 0) {
		Snd_cd_watchdog();
		Task_sleep(1);
	}
	Task_sleep(1);
	Snd_cd_on = 0;
	return;
}

/* DS 0x8005a09c (Snd_sys_enem_set) */
void Snd_sys_enem_set(void)
{
	short sts;
	ULONG cd_ret;
	ULONG snd_buf;
	UINT enem_type_no;
	int retry_cnt;

	Snd_cd_on = 1;
	retry_cnt = 0;
retry:
	Task_sleep(1);
	SpuSetTransferMode(0);
	enem_type_no = (UINT)G.Em_se_set_no;
	snd_buf = 0x14440;
	snd_buf += RoomVbSize;
	if ((signed char)Vab_id[3] != -1) {
		SsVabClose((short)(signed char)Vab_id[3]);
		*((signed char *)&Vab_id[3]) = -1;
	}
	if (enem_type_no == 0xff) return;
	pEdt_adr[3] = (EDT_TABLE_WORK *)0x801f8e10;		/* DS 0x801f8e10 (Enemy_edt) */
	Cd.Fsize = EnemSE_floc[enem_type_no * 2].size;
	Cd.Fno = ENEMSE_VBS;
	Cd.Fsector = ((UINT)floc[ENEMSE_VBS].sector + (UINT)floc[ENEMSE_VBS].sec_high * 0x10000) +
				 ((UINT)EnemSE_floc[enem_type_no * 2].sector + (UINT)EnemSE_floc[enem_type_no * 2].sec_high * 0x10000);
	Cd.Fsum = EnemSE_floc[enem_type_no * 2].sum;
	cd_ret = Cd_read(ENEMSE_VBS, (ULONG *)0x801f8e10, 3, (UCHAR *)"              ENEM EDT");		/* DS 0x801f8e10 (Enemy_edt) */
	pVh_tbl[3] = (ULONG *)((UCHAR *)0x801f8e10 + EDT_VAB_OFS((UCHAR *)0x801f8e10, cd_ret));		/* DS 0x801f8e10 (Enemy_edt) */
	do {
		Task_sleep(1);
		sts = SsVabTransCompleted(0);
	} while (sts == 0);
	sts = SsVabOpenHeadSticky((UCHAR *)pVh_tbl[3], 3, snd_buf);
	Vab_id[3] = (char)sts;
	if ((signed char)Vab_id[3] == -1) {
		retry_cnt++;
		Snd_vab_close(3, 0);
		if (retry_cnt == 8) {
			Task_sleep(1);
			return;
		}
		goto retry;
	}
	retry_cnt = 0;
	Cd.Fsize = EnemSE_floc[enem_type_no * 2 | 1].size;
	Cd.Fno = ENEMSE_VBS;
	Cd.Fsector = ((UINT)floc[ENEMSE_VBS].sector + (UINT)floc[ENEMSE_VBS].sec_high * 0x10000) +
				 ((UINT)EnemSE_floc[enem_type_no * 2 | 1].sector + (UINT)EnemSE_floc[enem_type_no * 2 | 1].sec_high * 0x10000);
	Cd.Fsum = EnemSE_floc[enem_type_no * 2 | 1].sum;
	snd_buf = Cd_read_s(ENEMSE_VBS, 1, (ULONG *)0x801bfa14, (int)(signed char)Vab_id[3], (UCHAR *)"              ENEM VBD");		/* DS 0x801bfa14 (Font_tim_buf) */
	if (snd_buf != 0xffffffff) {
		Pl_set_packet();
		Task_sleep(1);
		Snd_cd_on = 0;
		return;
	}
	goto retry;
}

/* DS 0x8005a338 (Snd_sys_pset) */
/* STRICT */
void Snd_sys_pset(void)
{
	short sts;

	if ((signed char)Vab_id[2] != -1) {
		SsVabClose((short)(signed char)Vab_id[2]);
		*((signed char *)&Vab_id[2]) = -1;
	}
	pEdt_adr[2] = pEdt_adr[5] = (EDT_TABLE_WORK *)(G.pRoom)->pEdt0;
	pVh_tbl[2] = (G.pRoom)->pVh0;
	do {
		sts = SsVabFakeHead((UCHAR *)pVh_tbl[2], 2, 0x14440);
		Vab_id[2] = (char)sts;
	} while ((signed char)Vab_id[2] == -1);
	do {
		sts = SsVabFakeBody((short)(signed char)Vab_id[2]);
		Vab_id[2] = (char)sts;
	} while ((signed char)Vab_id[2] == -1);
	return;
}

/* DS 0x8005a414 (Snd_bgm_data) */
/* STRICT */
void Snd_bgm_data(USHORT *pTbl)
{
	USHORT *pDst;
	USHORT *pSrc;
	int cnt0;

	cnt0 = 0x8e;
	pDst = (USHORT *)&G.SaveData.F_atari;
	pSrc = pTbl + 0x8e;
	do {
		pDst = pDst + -1;
		pSrc = pSrc + -1;
		cnt0 = cnt0 + -1;
		*pDst = *pSrc;
	} while (cnt0 != 0);
	return;
}

/* DS 0x8005a444 (Snd_bgm_set) */
/* STRICT */
void Snd_bgm_set(void)
{
	UCHAR bgm_Main;
	USHORT bgm_Sub;
	BOOL changed;
	signed char res;
	USHORT vol16;

	if ((G.System_flg & SYS_DEMO_MODE) == 0) {
		pBgm = &Bgm_room_tbl[nroom[G.SaveData.Stage_no]];
		pBgm = pBgm + G.SaveData.Room_no;
		bgm_Main = pBgm->Main;
		bgm_Sub = pBgm->Sub;
		if (Snd_fade_state != 0) {
			do {
				Task_sleep(1);
			} while (Snd_fade_state != 0);
		}
		if ((bgm_Main & 0x3f) != (Bgm.Main & 0x3f)) {
			changed = 1;
			res = Snd_bgm_main();
			if (res != 0) {
				Seq_ctr[0].Ctrl = 0xff;
			} else {
				Seq_ctr[0].Ctrl = bgm_Main >> 6;
			}
		} else {
			changed = 0;
			if (bgm_Main >> 6 != 0) {
				if ((Seq_ctr[0].Flg != 0) && (Seq_ctr[0].Flg != 0xff)) {
					SsSeqSetDecrescendo((short)(signed char)Seq_ctr[0].Seq_no, 0x7f, 0x5a);
					Seq_ctr[0].Flg = 15;
				}
			} else if (Seq_ctr[0].Flg == 2) {
				if (-1 < (signed char)Seq_ctr[0].Seq_no) {
					SsSeqPlay((short)(signed char)Seq_ctr[0].Seq_no, 0, 1);
					vol16 = (USHORT)
							((((int)Seq_ctr[0].Vol.left * (int)Volume_Bgm) / 100) * 0x10000 >> 0x10);
					SsSeqSetVol((short)(signed char)Seq_ctr[0].Seq_no, vol16, vol16);
				}
				Seq_ctr[0].Ctrl = 0;
			}
		}
		if (((bgm_Sub & 0x3f) != (Bgm.Sub & 0x3f)) || (changed == 1)) {
			res = Snd_bgm_sub();
			if (res != 0) {
				Seq_ctr[1].Ctrl = 0xff;
				Seq_ctr[2].Ctrl = 0xff;
			} else {
				Seq_ctr[1].Ctrl = bgm_Sub >> 6 & 1;
				Seq_ctr[2].Ctrl = bgm_Sub >> 7;
			}
		} else {
			if (((bgm_Sub >> 6 & 1) != 0) && (Seq_ctr[1].Flg != 0)) {
				SsSeqSetDecrescendo((short)(signed char)Seq_ctr[1].Seq_no, 0x7f, 0x5a);
			}
			if (((bgm_Sub >> 7) != 0) && (Seq_ctr[2].Flg != 0)) {
				SsSeqSetDecrescendo((short)(signed char)Seq_ctr[2].Seq_no, 0x7f, 0x5a);
			}
		}
		Bgm = *pBgm;
	}
	return;
}

/* DS 0x8005a714 (Snd_bgm_ck) */
/* STRICT */
void Snd_bgm_ck(void)
{
	int wait_cnt;

	if ((G.System_flg & SYS_DEMO_MODE) == 0) {
		pBgm = &Bgm_room_tbl[nroom[G.SaveData.Stage_no]];
		pBgm = pBgm + G.SaveData.Room_no;
		if ((pBgm->Main & 0x3f) != (Bgm.Main & 0x3f)) {
			Snd_bgm_fade_ON(90, 22);
		} else {
			if ((pBgm->Sub & 0x3f) != (Bgm.Sub & 0x3f)) {
				if ((Seq_ctr[1].Flg == 1) && (SsIsEos((short)(signed char)Seq_ctr[1].Seq_no, 0) != 0)) {
					SsSeqSetDecrescendo((short)(signed char)Seq_ctr[1].Seq_no, 0x7f, 0x5a);
					Seq_ctr[1].Flg = 50;
				}
				if ((Seq_ctr[2].Flg == 1) && (SsIsEos((short)(signed char)Seq_ctr[2].Seq_no, 0) != 0)) {
					SsSeqSetDecrescendo((short)(signed char)Seq_ctr[2].Seq_no, 0x7f, 0x5a);
					Seq_ctr[2].Flg = 50;
				}
			}
			wait_cnt = 0x5a;
			do {
				wait_cnt--;
				Task_sleep(1);
			} while (wait_cnt != 0);
		}
	}
	return;
}

/* DS 0x8005a888 (Snd_bgm_play_ck) */
/* STRICT */
void Snd_bgm_play_ck(void)
{
	if ((G.System_flg & SYS_DEMO_MODE) == 0) {
		if (((Seq_ctr[0].Ctrl != 0xff) && (Seq_ctr[0].Ctrl == 0)) && (-1 < (signed char)Seq_ctr[0].Seq_no)) {
			SsSeqReplay((short)(signed char)Seq_ctr[0].Seq_no);
			Seq_ctr[0].Flg = 1;
		}
		if (((Seq_ctr[1].Ctrl != 0xff) && (Seq_ctr[1].Ctrl == 0)) && (-1 < (signed char)Seq_ctr[1].Seq_no)) {
			SsSeqReplay((short)(signed char)Seq_ctr[1].Seq_no);
			Seq_ctr[1].Flg = 1;
		}
		if (((Seq_ctr[2].Ctrl != 0xff) && (Seq_ctr[2].Ctrl == 0)) && (-1 < (signed char)Seq_ctr[2].Seq_no)) {
			SsSeqReplay((short)(signed char)Seq_ctr[2].Seq_no);
			Seq_ctr[2].Flg = 1;
		}
	}
	return;
}

/* DS 0x8005a97c (Snd_bgm_main) */
/* STRICT */
LONG Snd_bgm_main(void)
{
	register UCHAR *pDatam;
	register UCHAR *pDatam2;
	register UCHAR *pVhm;
	register UCHAR *pVbm;
	register ULONG *pSeqm;
	register ULONG Size;
	register ULONG Retry;
	register ULONG Retry2;
	USHORT vol16;

	if ((G.System_flg & SYS_DEMO_MODE) == 0) {
		Snd_cd_on = 1;
		Retry = 0;
		Retry2 = 0;
main_bgm_retry:
		Task_sleep(1);
		SpuSetTransferMode(0);
		MainVbSize = 0;
		if (-1 < (signed char)Seq_ctr[0].Seq_no) {
			if (Seq_ctr[0].Flg != 0) {
				if (SsIsEos((short)(signed char)Seq_ctr[0].Seq_no, 0) != 0) {
					SsSeqStop((short)(signed char)Seq_ctr[0].Seq_no);
				}
				Seq_ctr[0].Flg = 0;
			}
			SsSeqClose((short)(signed char)Seq_ctr[0].Seq_no);
			Seq_ctr[0].Seq_no = -1;
		}
		if ((signed char)Vab_id[5] != -1) {
			SsVabClose((short)(signed char)Vab_id[5]);
			*((signed char *)&Vab_id[5]) = -1;
		}
		if (pBgm->Main == 0xff) return -1;
		if (-1 < (signed char)Seq_ctr[1].Seq_no) {
			if (Seq_ctr[1].Flg != 0) {
				if (SsIsEos((short)(signed char)Seq_ctr[1].Seq_no, 0) != 0) {
					SsSeqStop((short)(signed char)Seq_ctr[1].Seq_no);
				}
				Seq_ctr[1].Flg = 0;
			}
			SsSeqClose((short)(signed char)Seq_ctr[1].Seq_no);
			Seq_ctr[1].Seq_no = -1;
		}
		if (-1 < (signed char)Seq_ctr[2].Seq_no) {
			if (Seq_ctr[2].Flg != 0) {
				if (SsIsEos((short)(signed char)Seq_ctr[2].Seq_no, 0) != 0) {
					SsSeqStop((short)(signed char)Seq_ctr[2].Seq_no);
				}
				Seq_ctr[2].Flg = 0;
			}
			SsSeqClose((short)(signed char)Seq_ctr[2].Seq_no);
			Seq_ctr[2].Seq_no = -1;
		}
		if ((signed char)Vab_id[6] != -1) {
			SsVabClose((short)(signed char)Vab_id[6]);
			*((signed char *)&Vab_id[6]) = -1;
		}
		pDatam = G.pFree_work;
		pDatam += 0x10;
		pDatam2 = (UCHAR *)((UINT)pDatam & 0xfffffff0);
		Size = Cd_read((UINT)((USHORT *)Main_bgm)[pBgm->Main & 0x3f], (ULONG *)pDatam2, 1, (UCHAR *)"              MAIN BGM");
		if (Size == 0xffffffff) return -1;
		pDatam = pDatam2 + Size;
		pDatam -= 4;
		pSeqm = (ULONG *)Bgm_main_vh_buf;
		pSeqm = (ULONG *)(*(ULONG *)pDatam + (ULONG)pSeqm);
		pDatam -= 4;
		pVhm = Bgm_main_vh_buf;
		pVhm = (UCHAR *)(*(ULONG *)pDatam + (ULONG)pVhm);
		pVh_tbl[5] = (ULONG *)pVhm;
		pDatam -= 4;
		pVbm = pDatam2;
		pVbm += *(ULONG *)pDatam;
		Memcpy(Bgm_main_vh_buf, pDatam2, *(ULONG *)pDatam);
		MainVbSize = ((VabHdr *)pVh_tbl[5])->fsize;
		MainVbSize -= 0xa20 + ((UINT)((VabHdr *)pVh_tbl[5])->ps << 9);
		if (MainVbSize > 0x38800) {
			MainVbSize = 0x96;
			do {
				Task_sleep(1);
				MainVbSize--;
			} while (MainVbSize != 0);
			return -1;
		}
		do {
			Task_sleep(1);
		} while (SsVabTransCompleted(0) == 0);
		Vab_id[5] = (char)SsVabOpenHeadSticky(pVhm, 5, 0x42fc0);
		if ((signed char)Vab_id[5] == -1) {
			Retry++;
			Snd_vab_close(5, 0);
			if (Retry == 8) goto main_bgm_giveup;
			goto main_bgm_retry;
		}
		Retry = 0;
		if (SsVabTransBody(pVbm, (short)(signed char)Vab_id[5]) == -1) {
			Retry2++;
			Snd_vab_close((int)(signed char)Vab_id[5], 0x42fc0);
			if (Retry2 != 8) goto main_bgm_retry;
main_bgm_giveup:
			Task_sleep(1);
			return;	/* DS returns whatever the last call left in v0 on this path; callers only test for 0 */
		}
		Cd_watchdog_cnt = 0;
		while (SsVabTransCompleted(0) == 0) {
			Snd_cd_watchdog();
			Task_sleep(1);
		}
		Seq_ctr[0].Seq_no = (char)SsSeqOpen(pSeqm, (short)(signed char)Vab_id[5]);
		if (-1 < (signed char)Seq_ctr[0].Seq_no) {
			SsSeqPlay((short)(signed char)Seq_ctr[0].Seq_no, 0, 1);
			vol16 = (USHORT)
					((((int)Seq_ctr[0].Vol.left * (int)Volume_Bgm) / 100) * 0x10000 >> 0x10);
			SsSeqSetVol((short)(signed char)Seq_ctr[0].Seq_no, vol16, vol16);
		}
		Seq_ctr[0].Flg = 0;
		Task_sleep(1);
		Snd_cd_on = 0;
		return 0;
	}
}

/* DS 0x8005ae50 (Snd_bgm_sub) */
/* STRICT */
LONG Snd_bgm_sub(void)
{
	register UCHAR *pData;
	register UCHAR *pData2;
	register UCHAR *pVh;
	register UCHAR *pVb;
	register ULONG *pSeq0;
	register ULONG *pSeq1;
	register ULONG Size;
	register ULONG Retry;
	register ULONG Retry2;
	register ULONG snd_buf;
	USHORT vol16;

	if ((G.System_flg & SYS_DEMO_MODE) == 0) {
		Snd_cd_on = 1;
		Retry = 0;
		Retry2 = 0;
sub_bgm_retry:
		Task_sleep(1);
		SpuSetTransferMode(0);
		if (-1 < (signed char)Seq_ctr[1].Seq_no) {
			if (Seq_ctr[1].Flg != 0) {
				if (SsIsEos((short)(signed char)Seq_ctr[1].Seq_no, 0) != 0) {
					SsSeqStop((short)(signed char)Seq_ctr[1].Seq_no);
				}
				Seq_ctr[1].Flg = 0;
			}
			SsSeqClose((short)(signed char)Seq_ctr[1].Seq_no);
			Seq_ctr[1].Seq_no = -1;
		}
		if (-1 < (signed char)Seq_ctr[2].Seq_no) {
			if (Seq_ctr[2].Flg != 0) {
				if (SsIsEos((short)(signed char)Seq_ctr[2].Seq_no, 0) != 0) {
					SsSeqStop((short)(signed char)Seq_ctr[2].Seq_no);
				}
				Seq_ctr[2].Flg = 0;
			}
			SsSeqClose((short)(signed char)Seq_ctr[2].Seq_no);
			Seq_ctr[2].Seq_no = -1;
		}
		if ((signed char)Vab_id[6] != -1) {
			SsVabClose((short)(signed char)Vab_id[6]);
			*((signed char *)&Vab_id[6]) = -1;
		}
		if (pBgm->Sub == 0xff) return -1;
		pData = G.pFree_work;
		pData += 0x10;
		pData2 = (UCHAR *)((UINT)pData & 0xfffffff0);
		Size = Cd_read((UINT)((USHORT *)Sub_bgm)[pBgm->Sub & 0x3f], (ULONG *)pData2, 1, (UCHAR *)"              SUB BGM");
		if (Size == 0xffffffff) return -1;
		pData = pData2 + Size;
		pSeq0 = (ULONG *)Bgm_sub_vh_buf;
		pData -= 8;
		pSeq1 = (ULONG *)Bgm_sub_vh_buf;
		pSeq1 = (ULONG *)(*(ULONG *)pData + (ULONG)pSeq1);
		pData -= 4;
		pVh = (UCHAR *)(*(ULONG *)pData + (ULONG)pSeq0);
		pVh_tbl[6] = (ULONG *)pVh;
		pData -= 4;
		pVb = pData2;
		pVb += *(ULONG *)pData;
		Memcpy(Bgm_sub_vh_buf, pData2, *(ULONG *)pData);
		snd_buf = ((VabHdr *)pVh_tbl[6])->fsize;
		snd_buf -= 0xa20 + ((UINT)((VabHdr *)pVh_tbl[6])->ps << 9);
		snd_buf += MainVbSize;
		if (snd_buf > 0x38800) {
			snd_buf = 0x96;
			do {
				snd_buf--;
			} while (snd_buf != 0);
			return -1;
		}
		snd_buf = 0x42fc0;
		snd_buf = MainVbSize + snd_buf;
		do {
			Task_sleep(1);
		} while (SsVabTransCompleted(0) == 0);
		Vab_id[6] = (char)SsVabOpenHeadSticky(pVh, 6, snd_buf);
		if ((signed char)Vab_id[6] == -1) {
			Retry++;
			Snd_vab_close(6, 0);
			if (Retry == 8) goto sub_bgm_giveup;
			goto sub_bgm_retry;
		}
		Retry = 0;
		if (SsVabTransBody(pVb, (short)(signed char)Vab_id[6]) == -1) {
			Retry2++;
			Snd_vab_close((int)(signed char)Vab_id[6], snd_buf);
			if (Retry2 != 8) goto sub_bgm_retry;
sub_bgm_giveup:
			Task_sleep(1);
			return;	/* DS returns whatever the last call left in v0 on this path; callers only test for 0 */
		}
		Cd_watchdog_cnt = 0;
		while (SsVabTransCompleted(0) == 0) {
			Snd_cd_watchdog();
			Task_sleep(1);
		}
		Seq_ctr[1].Seq_no = (char)SsSeqOpen(pSeq0, (short)(signed char)Vab_id[6]);
		if (-1 < (signed char)Seq_ctr[1].Seq_no) {
			SsSeqPlay((short)(signed char)Seq_ctr[1].Seq_no, 0, 1);
			vol16 = (USHORT)
					((((int)Seq_ctr[1].Vol.left * (int)Volume_Bgm) / 100) * 0x10000 >> 0x10);
			SsSeqSetVol((short)(signed char)Seq_ctr[1].Seq_no, vol16, vol16);
		}
		Seq_ctr[2].Seq_no = (char)SsSeqOpen(pSeq1, (short)(signed char)Vab_id[6]);
		if (-1 < (signed char)Seq_ctr[2].Seq_no) {
			SsSeqPlay((short)(signed char)Seq_ctr[2].Seq_no, 0, 1);
			vol16 = (USHORT)
					((((int)Seq_ctr[2].Vol.left * (int)Volume_Bgm) / 100) * 0x10000 >> 0x10);
			SsSeqSetVol((short)(signed char)Seq_ctr[2].Seq_no, vol16, vol16);
		}
		Seq_ctr[1].Flg = 0;
		Seq_ctr[2].Flg = 0;
		Snd_cd_on = 0;
		return 0;
	}
}

/* DS 0x8005b2e4 (Snd_bgm_fade_ON) */
/* STRICT */
void Snd_bgm_fade_ON(UCHAR time, UCHAR mode)
{
	if ((G.System_flg & SYS_DEMO_MODE) == 0) {
		Snd_fade_state = 1;
		Fade_mode = mode;
		Fade_time = time;
		if (Seq_ctr[0].Flg == 1) {
			SsSeqSetDecrescendo((short)(signed char)Seq_ctr[0].Seq_no, 0x7f, (UINT)time);
		}
		if (Seq_ctr[1].Flg == 1) {
			SsSeqSetDecrescendo((short)(signed char)Seq_ctr[1].Seq_no, 0x7f, (UINT)Fade_time);
		}
		if (Seq_ctr[2].Flg == 1) {
			SsSeqSetDecrescendo((short)(signed char)Seq_ctr[2].Seq_no, 0x7f, (UINT)Fade_time);
		}
	}
	return;
}

/* DS 0x8005b3b0 (Snd_bgm_fade) */
static void Snd_bgm_fade(void)
{
	int cnt;

	if ((G.System_flg & SYS_DEMO_MODE) == 0) {
		switch (Snd_fade_state) {
		case 0:
			if (Seq_ctr[0].Flg >= 6) {
				if (--Seq_ctr[0].Flg == 5) {
					Seq_ctr[0].Flg = 0;
					if (SsIsEos(Seq_ctr[0].Seq_no, 0)) {
						SsSeqStop(Seq_ctr[0].Seq_no);
					}
				}
			}
			if (Seq_ctr[1].Flg >= 6) {
				if (--Seq_ctr[1].Flg == 5) {
					Seq_ctr[1].Flg = 0;
					if (SsIsEos(Seq_ctr[1].Seq_no, 0)) {
						SsSeqStop(Seq_ctr[1].Seq_no);
					}
				}
			}
			if (Seq_ctr[2].Flg >= 6) {
				if (--Seq_ctr[2].Flg == 5) {
					Seq_ctr[2].Flg = 0;
					if (SsIsEos(Seq_ctr[2].Seq_no, 0)) {
						SsSeqStop(Seq_ctr[2].Seq_no);
					}
				}
			}
			break;
		case 1:
			Fade_time--;
			if (Fade_mode == 0x18) {
				Main_vol.left = Main_vol.left * 98 / 100;
				Main_vol.right = Main_vol.right * 98 / 100;
				SsSetMVol(Main_vol.left, Main_vol.right);
			}
			if (Fade_time == 1) {
				cnt = 3;
				do {
					cnt--;
					if (Seq_ctr[cnt].Flg != 0) {
						Seq_ctr[cnt].Flg = 0;
						if (SsIsEos(Seq_ctr[cnt].Seq_no, 0)) {
							SsSeqStop(Seq_ctr[cnt].Seq_no);
						}
					}
				} while (cnt != 0);
				if (Fade_mode == 0x18) {
					*(long *)&Main_vol = 0x7f007f;
					SsSetMVol(Main_vol.left, Main_vol.right);
				}
				Snd_fade_state = 2;
			}
			break;
		case 2:
			SsUtAllKeyOff(0);
			while (SpuClearReverbWorkArea(3) == -1);
			Fade_time = 0;
			Snd_fade_state = 0;
			break;
		}
	}
}

/* VAB header view used by Snd_bgm_ctr (ProgAtr[] is 0x10 bytes each, program numbers are 1-based).
 * retail Snd_bgm_ctr 8005b6f0: main volume sb +0x18 (8005b99c), main pan sb +0x19 (8005b9cc);
 * program volume sb at ProgAtr +1 (8005b998, entry base -0xf), program pan sb at ProgAtr +4 (8005b9c4, -0xc). */
typedef struct {
	UCHAR Unk_00;
	UCHAR Mvol;					/* +0x01 program volume */
	UCHAR Unk_02[2];
	UCHAR Pan;					/* +0x04 program pan */
	UCHAR Unk_05[11];
} SND_PROG_ATR;

typedef struct {
	UCHAR Unk_00[0x18];
	UCHAR Mvol;					/* +0x18 main volume */
	UCHAR Pan;					/* +0x19 main pan */
	UCHAR Unk_1a[6];
	SND_PROG_ATR Prog[16];		/* +0x20 ProgAtr[16] */
} SND_VAB_HDR;

/* DS 0x8005b6f0 (Snd_bgm_ctr) */
void Snd_bgm_ctr(ULONG code)
{
	USHORT vol16;
	UCHAR ch;
	UCHAR cmd;
	UCHAR idx;
	UCHAR vol;
	UCHAR pan;
	ULONG *pVh;
	SND_PROG_ATR *pVh_prog;

	if ((G.System_flg & SYS_DEMO_MODE) != 0) {
		return;
	}
	ch = code >> 0x1c;
	cmd = code >> 0x18 & 0xf;
	idx = code >> 0x10;
	vol = code >> 8;
	pan = code;
	if (Seq_ctr[ch].Ctrl == 0xff) {
		return;
	}
	if (Seq_ctr[ch].Seq_no == -1) {
		return;
	}
	if (ch != 0) {
		pVh = pVh_tbl[6];
	} else {
		pVh = pVh_tbl[5];
	}
	switch (cmd) {
	/* DS jump table has an entry for index 0; it leads to the same exit as the end of the switch */
	case 0:
		break;
	case 1:
		vol16 = (USHORT)
				((((int)Seq_ctr[ch].Vol.left * (int)Volume_Bgm) / 100) * 0x10000 >> 0x10);
		SsSeqSetVol(Seq_ctr[ch].Seq_no, vol16, vol16);
		SsSeqPlay(Seq_ctr[ch].Seq_no, 1, 1);
		Seq_ctr[ch].Flg = 1;
		break;
	case 2:
		if (Seq_ctr[ch].Flg == 0) break;
		if (SsIsEos(Seq_ctr[ch].Seq_no, 0) != 0) {
			SsSeqSetVol(Seq_ctr[ch].Seq_no, 0, 0);
			SsSeqStop(Seq_ctr[ch].Seq_no);
		}
		Seq_ctr[ch].Flg = 2;
		break;
	case 3:
		vol16 = (USHORT)
				((((int)Seq_ctr[ch].Vol.left * (int)Volume_Bgm) / 100) * 0x10000 >> 0x10);
		SsSeqSetVol(Seq_ctr[ch].Seq_no, vol16, vol16);
		SsSeqReplay(Seq_ctr[ch].Seq_no);
		Seq_ctr[ch].Flg = 1;
		break;
	case 4:
		SsSeqSetVol(Seq_ctr[ch].Seq_no, 0, 0);
		SsSeqPause(Seq_ctr[ch].Seq_no);
		Seq_ctr[ch].Flg = 4;
		break;
	case 5:
		SsSeqSetDecrescendo(Seq_ctr[ch].Seq_no, 0x7f, 0x5a);
		Seq_ctr[ch].Flg = 50;
	}
	if (vol != 0) {
		vol--;
		pVh_prog = ((SND_VAB_HDR *)pVh)->Prog;
		if (idx != 0) {
			pVh_prog[idx - 1].Mvol = vol;
		} else {
			((SND_VAB_HDR *)pVh)->Mvol = vol;
		}
	}
	if (pan != 0) {
		pVh_prog = ((SND_VAB_HDR *)pVh)->Prog;
		if (idx != 0) {
			pVh_prog[idx - 1].Pan = pan - 1;
		} else {
			((SND_VAB_HDR *)pVh)->Pan = pan - 1;
		}
	}
	return;
}

/* DS 0x8005b9f4 (Snd_bgm_tbl_set) */
/* STRICT */
void Snd_bgm_tbl_set(ULONG code)
{
	BGMCTR *pTbl;

	pTbl = &Bgm_room_tbl[PANVT[(code >> 0x18) + 0x7f]];
	/* BGMCTR is 2 bytes: entry n starts at byte offset n << 1, with n = (code >> 16) & 0xff. */
	*(short *)((UCHAR *)pTbl + ((code >> 0x10 & 0xff) << 1)) = (short)code;
	return;
}

/* Sound-effect request record: 0x20 bytes, one per SE channel. sel_no (DS 0x800d4f18) holds
 * 24 of them; channel ch_idx is at sel_no + ch_idx * 0x20. Snd_se_call (DS 0x8005c5e4) reads them through
 * a base at record +0xC (retail s0): active flag lbu 8005c648 (+0), position addiu 8005c66c (+0x14),
 * flg_3D lh 8005c658 (+0x12), pan lhu 8005c6cc and 8005c6d8 (+0xE, +0x10), vab_type lw 8005c670 (+4),
 * key-on args lh 8005c768..8005c774 and lh 8005c764 (+4, +6, +8, +0xA, +0xC), se_no lbu 8005c7a8 (+1).
 * Snd_se_stad (DS 0x8005ba28) fills the same record: vab_type, Pno and note are its locals. */
typedef struct {
	char   active;      /* +0x00 channel active flag */
	char   se_no;       /* +0x01 SE number */
	UCHAR  Unk_02[2];   /* +0x02 not read by Snd_se_call */
	SHORT  vab_type;    /* +0x04 vab type (read as int, short and USHORT views) */
	SHORT  Pno;         /* +0x06 program number, SsUtKeyOn arg 2 */
	SHORT  Tno;         /* +0x08 tone number, SsUtKeyOn arg 3 */
	SHORT  note;        /* +0x0A note, SsUtKeyOn arg 4 */
	SHORT  Unk_0c;      /* +0x0C fine tune, SsUtKeyOn arg 5 (no project name) */
	USHORT pan_left;    /* +0x0E pan volume left */
	USHORT pan_right;   /* +0x10 pan volume right */
	SHORT  flg_3D;      /* +0x12 0 = use pan, else Snd_se_3D flag */
	LONG   Pos_x;       /* +0x14 position x for Snd_se_3D */
	LONG   Pos_y;       /* +0x18 position y */
	LONG   Pos_z;       /* +0x1c position z */
} SND_SEL_REC;

/* DS 0x8005ba28 (Snd_se_stad) */
/* STRICT */
void Snd_se_stad(ULONG bits, VECTOR *pVec)
{
	register ULONG bank;
	register ULONG SENo_b;
	register ULONG flg3d;
	register UCHAR Pno;
	register ULONG Tno;
	register ULONG extra_cnt;
	register ULONG vch;
	register ULONG pri_lo;
	register LONG vab_type;
	register ULONG vab_flg;
	register VagAtr *pVag;
	register UCHAR *pVh;
	register EDT_TABLE_WORK *pEdt_ent;
	register ULONG ofs_a;
	register SND_SEL_REC *pRec;

	bank = bits >> 24;
	if (((signed char *)Vab_id)[bank] == -1) return;
	vab_type = ((signed char *)Vab_id)[bank];
	SENo_b = (bits >> 16) & 0xff;
	flg3d = bits & 0xff;
	pEdt_ent = pEdt_adr[bank];
	pEdt_ent += SENo_b;
	if (*(LONG *)pEdt_ent == -1) return;
	if (pEdt_ent->id_check & 0x80)
		vab_type = pEdt_ent->id_check & 0x7f;
	pVh = (UCHAR *)pVh_tbl[bank];
	vch = pEdt_ent->monopoly & 0x1f;
	Tno = pEdt_ent->tone_pri >> 4;
	extra_cnt = pEdt_ent->monopoly >> 5;
	Pno = pEdt_ent->pan_prog & 0x7f;
	pVag = (VagAtr *)(pVh + ((Pno << 9) + ({ (Tno << 5) + 0x820; })));
	pri_lo = pEdt_ent->tone_pri & 0xf;
	if (vab_type == 4 && SENo_b >= 4) {
		pVag->mode &= ~4;
	} else if (vab_type == 2) {
		if ((pVag->mode & 4) && Reverb_flg) pVag->mode |= Reverb_flg;
		else pVag->mode &= ~4;
	} else {
		if (Reverb_flg && vab_type) pVag->mode |= Reverb_flg;
		else pVag->mode &= ~4;
	}
	vab_flg = pVag->mode;
	if (Snd_se_pri_ck((UCHAR)vch, pri_lo)) return;

	ofs_a = 1;
	Se_pri[vch].Pri = pri_lo & 7;
	Se_pri[vch].Vch = vch;
	pRec = (SND_SEL_REC *)sel_no + vch;
	do { pRec->se_no = SENo_b; } while (0);
	pRec->active = ofs_a;	pRec->vab_type = vab_type;
	do { pRec->Pno = Pno;	pRec->Tno = Tno; } while (0);
	pRec->note = pVag->min;	pRec->Unk_0c = pVag->shift;
	pRec->pan_left = pVag->vol;	pRec->pan_right = pVag->vol;
	pRec->Pos_x = pVec->vx;	pRec->Pos_y = pVec->vy;
	pRec->Pos_z = pVec->vz;	pRec->flg_3D = flg3d;
	while (extra_cnt) {
		extra_cnt--;
		vch++;
		Tno++;
		pVh = (UCHAR *)pVh_tbl[bank];
		ofs_a = (Tno << 5) + 0x820;
		pVag = (VagAtr *)(pVh + ((Pno << 9) + ofs_a));
		pVag->mode = vab_flg;
		Se_pri[vch].Pri = pri_lo & 7;
		Se_pri[vch].Vch = vch;
		pRec = (SND_SEL_REC *)sel_no + vch;
		pRec->se_no = SENo_b;
		pRec->active = 1;	pRec->vab_type = vab_type;
		pRec->Pno = Pno;	pRec->Tno = Tno;
		pRec->note = pVag->min;	pRec->Unk_0c = pVag->shift;
		pRec->pan_left = pVag->vol;	pRec->pan_right = pVag->vol;
		pRec->Pos_x = pVec->vx;	pRec->Pos_y = pVec->vy;
		pRec->Pos_z = pVec->vz;	pRec->flg_3D = flg3d;
	}
}

/* DS 0x8005bd6c (Snd_se_enem) */
/* STRICT */
void Snd_se_enem(UCHAR SENo, ENEMY_WORK *pEm)
{
	register ULONG Pno;
	register ULONG Tno;
	register ULONG extra_cnt;
	register ULONG vch;
	register ULONG pri_lo;
	register LONG vab_type;
	register VagAtr *pVag;
	register EDT_TABLE_WORK *pEdt_ent;
	register ULONG ofs_a;
	register SND_SEL_REC *pRec;

	if (pEm->Be_flg & 0x2000)
		SENo += 0x10;
	pEdt_ent = pEdt_adr[3];
	vab_type = ((signed char *)Vab_id)[3];
	pEdt_ent += SENo;
	if (*(LONG *)pEdt_ent == -1 || vab_type == -1) return;
	if (pEdt_ent->id_check & 0x80)
		vab_type = pEdt_ent->id_check & 0x7f;
	pri_lo = pEdt_ent->tone_pri & 0xf;
	vch = pEdt_ent->monopoly & 0x1f;
	if (Snd_se_pri_ck((UCHAR)vch, pri_lo)) return;
	pRec = (SND_SEL_REC *)pVh_tbl[3];
	Pno = pEdt_ent->pan_prog & 0x7f;
	Tno = pEdt_ent->tone_pri >> 4;
	extra_cnt = pEdt_ent->monopoly >> 5;
	ofs_a = (Tno << 5) + 0x820;
	pVag = (VagAtr *)((UCHAR *)pRec + ((Pno << 9) + ofs_a));
	if (Reverb_flg) pVag->mode |= Reverb_flg;
	else pVag->mode &= ~4;
	Se_pri[vch].Pri = pri_lo & 7;
	Se_pri[vch].Vch = vch;
	pRec = (SND_SEL_REC *)sel_no + vch;
	pRec->se_no = SENo;
	pRec->active = 1;	pRec->vab_type = vab_type;
	pRec->Pno = Pno;	pRec->Tno = Tno;
	pRec->note = pVag->min;	pRec->Unk_0c = pVag->shift;
	pRec->pan_left = pVag->vol;	pRec->pan_right = pVag->vol;
	pRec->Pos_x = pEm->Pos_x;	pRec->Pos_y = pEm->Pos_y;
	pRec->Pos_z = pEm->Pos_z;	pRec->flg_3D = 1;
	while (extra_cnt) {
		extra_cnt--;
		vch++;
		Tno++;
		pRec = (SND_SEL_REC *)pVh_tbl[3];
		ofs_a = (Tno << 5) + 0x820;
		pVag = (VagAtr *)((UCHAR *)pRec + ((Pno << 9) + ofs_a));
		if (Reverb_flg) pVag->mode |= Reverb_flg;
		else pVag->mode &= ~4;
		Se_pri[vch].Pri = pri_lo & 7;
		Se_pri[vch].Vch = vch;
		pRec = (SND_SEL_REC *)sel_no + vch;
		pRec->se_no = SENo;
		pRec->active = 1;	pRec->vab_type = vab_type;
		pRec->Pno = Pno;	pRec->Tno = Tno;
		pRec->note = pVag->min;	pRec->Unk_0c = pVag->shift;
		pRec->pan_left = pVag->vol;	pRec->pan_right = pVag->vol;
		pRec->Pos_x = pEm->Pos_x;	pRec->Pos_y = pEm->Pos_y;
		pRec->Pos_z = pEm->Pos_z;	pRec->flg_3D = 1;
	}
}

/* DS takes the remainder of the Rnd() return register with the signed sequence (no andi 0xff after the jal), so Rnd() is seen as a LONG return here. */
#define Rnd_s32()	(((LONG (*)(VOID))Rnd)())

/* Retail calls Floor_check undeclared (implicit int), so its UCHAR result is used without a byte mask. */
#define FLOOR_CHECK_INT(x, z, n)	(((int (*)(long, long, ULONG))Floor_check)((x), (z), (n)))

/* Old-style definition: the footstep callers (PLAYER pl_mv*, SPL_AUTO Aida_mv*) pass lr unnarrowed (retail computes the side value x * 3 + 4 with sll/addu/addiu;
 * a USHORT prototype would make cc1psx fold it into or/ori). The callee narrows lr itself (andi 0xffff), identical code to the prototyped form. */
/* DS 0x8005c040 (Snd_se_walk) */
/* Ported from retail snd.c (old-style definition kept: callers pass lr unnarrowed). Main size difference:
 * retail reads the foot joint as pParts->Workm.t[1] after pParts++ with NO (short) cast (ours cast adds
 * sll/sra = 8 bytes); retail also keeps all locals in registers, channel/bank selection in the order below,
 * and the request record through one pointer. */
void Snd_se_walk(no, lr, pEm)
USHORT no;
USHORT lr;
ENEMY_WORK *pEm;
{
	register USHORT kutu;
	register ULONG Pno;
	register ULONG Tno;
	register ULONG Sch;
	register ULONG Pri;
	register LONG Vid;
	SVECTOR stsvec;
	register UCHAR *pVh;
	register VagAtr *pVag;
	register EDT_TABLE_WORK *pSseff;
	register SND_SEL_REC *pReq;
	register PARTS_W *pParts;
	USHORT floor_mask;

	if (pEm->Id == 0x0d) {
		Sch = (lr != 4);
		pSseff = pEdt_adr[4];
		Vid = ((signed char *)Vab_id)[4];
		kutu = 11;
		pVh = (UCHAR *)pVh_tbl[4];
	} else {
		kutu = FLOOR_CHECK_INT(pEm->Pos_x, pEm->Pos_z, pEm->nFloor);
		pSseff = pEdt_adr[2];
		Vid = ((signed char *)Vab_id)[2];
		pVh = (UCHAR *)pVh_tbl[2];
		if (pEm->Id >= 0x10) {
			Sch = (lr == 4) ? 2 : 3;
		} else {
			Sch = (lr != 4);
		}
	}
	if (pEm->Water) {
		kutu = 0x1a;
		pParts = pEm->pSin_parts_ptr;
		pSseff = pEdt_adr[2];
		Vid = ((signed char *)Vab_id)[2];
		pParts++;
		pVh = (UCHAR *)pVh_tbl[2];
		stsvec.vy = pEm->Water - pParts->Workm.t[1];
		if (lr == 4) {
			stsvec.vz = -0xa0;
		} else {
			stsvec.vz = 0xa0;
		}
		if (pEm->Id == 0x0f) {
			if (stsvec.vy < 500) {
				pVag = (VagAtr *)1;	/* retail keeps the step number 1 in the register pVag gets later */
				if (no == 0) {
					Pad_vib_fade_set(1, 0x82, 0x64, 0);
					Pad_vib_fade_set(9, 0x55, 0x0a, 1);
				}
				if (no == (ULONG)pVag) {
					Pad_vib_fade_set(3, 0x32, 0x64, 0);
					Pad_vib_fade_set(5, 0x55, 0, 3);
				}
			}
			stsvec.vy += 100;
			if (no == 0) {
				stsvec.vx = 100;
				Esp_call(0x1a000e00, G.Player.Cdir_y, &pParts->Workm, &stsvec);
				stsvec.vx = 0;
				Esp_call(0x1a000c00, G.Player.Cdir_y + 0x400, &pParts->Workm, &stsvec);
				Esp_call(0x1a000c00, G.Player.Cdir_y + 0xc00, &pParts->Workm, &stsvec);
			}
			if (no == 1) {
				stsvec.vx = 300;
				Esp_call(0x1a001200, G.Player.Cdir_y, &pParts->Workm, &stsvec);
				stsvec.vx = 0;
				Esp_call(0x1a000e00, G.Player.Cdir_y + 0x400, &pParts->Workm, &stsvec);
				Esp_call(0x1a000e00, G.Player.Cdir_y + 0xc00, &pParts->Workm, &stsvec);
			}
		} else {
			if (stsvec.vy < 1200 && pEm->Id < 0x10) {
				if (no == 0) {
					Pad_vib_fade_set(1, 0x82, 0x64, 0);
					Pad_vib_fade_set(9, 0x55, 0x0a, 1);
				}
				if (no == 1) {
					Pad_vib_fade_set(3, 0x32, 0x64, 0);
					Pad_vib_fade_set(5, 0x55, 0x0a, 3);
				}
			}
			if (no == 0) {
				stsvec.vx = 200;
				Esp_call(0x1a000e00, G.Player.Cdir_y, &pParts->Workm, &stsvec);
				stsvec.vx = 0;
				Esp_call(0x1a000c00, G.Player.Cdir_y + 0x400, &pParts->Workm, &stsvec);
				Esp_call(0x1a000c00, G.Player.Cdir_y + 0xc00, &pParts->Workm, &stsvec);
			}
			if (no == 1) {
				stsvec.vx = 600;
				Esp_call(0x1a001600, G.Player.Cdir_y, &pParts->Workm, &stsvec);
				stsvec.vx = 0;
				Esp_call(0x1a001100, G.Player.Cdir_y + 0x400, &pParts->Workm, &stsvec);
				Esp_call(0x1a001100, G.Player.Cdir_y + 0xc00, &pParts->Workm, &stsvec);
			}
		}
	}
	floor_mask = kutu & 0x7f;
	if (pEm->pOn_om) {
		no = 6;
	} else {
		no += floor_mask;
	}
	pSseff += no;
	if (*(LONG *)pSseff == -1 || Vid == -1) return;
	Pri = pSseff->tone_pri & 0xf;
	Pri--;
	if (Snd_se_pri_ck(Sch, Pri & 0xff)) Sch = 0x17;
	Pno = pSseff->pan_prog & 0x7f;
	Tno = pSseff->tone_pri >> 4;
	/* retail: GNU statement expression keeps Pno << 9 ahead of Tno << 5 */
	pVag = (VagAtr *)(pVh + ((Pno << 9) + ({ (Tno << 5) + 0x820; })));
	if (Reverb_flg) pVag->mode |= Reverb_flg;
	else pVag->mode &= ~4;
	Se_pri[Sch].Pri = Pri & 7;
	Se_pri[Sch].Vch = Sch;
	pReq = (SND_SEL_REC *)sel_no + Sch;
	pReq->se_no = no;
	pReq->active = 1;
	pReq->vab_type = Vid;
	pReq->Pno = Pno;
	pReq->Tno = Tno;
	pReq->note = pVag->min + Rnd_s32() % 2;
	pReq->Unk_0c = pVag->shift;
	pReq->pan_left = pVag->vol;
	pReq->pan_right = pVag->vol;
	pReq->Pos_x = pEm->Pos_x;
	pReq->Pos_y = pEm->Pos_y;
	pReq->Pos_z = pEm->Pos_z;
	pReq->flg_3D = 1;
}



/* DS 0x8005c5e4 (Snd_se_call) */
/* Ported from retail snd.c. Retail walks the request table with a decrementing record pointer (pR--, cnt--)
 * and addresses Pan_vol, Volume_Se and Se_pri directly (no pPan base local, no vol_scale/vol_l16 temporaries,
 * no volatile Rsv pad); the frame is 0x98 because of the unused SpuVoiceAttr Attr (0x40 bytes) plus two shorts.
 * Needs SND_SEL_REC.active and .se_no to be UCHAR (retail Be_flg / SENo are bytes, lbu/sb). */
void Snd_se_call(void)
{
	register ULONG cnt;
	register SND_SEL_REC *pR;
	register LONG Status;
	SpuVoiceAttr Attr;	/* unused, reserves retail's 0x40 bytes of frame */
	short Vol_l;
	short Vol_r;

	cnt = 24;
	pR = (SND_SEL_REC *)sel_no + cnt;
	do {
		pR--;
		cnt--;
		if (pR->active) {
			if (pR->flg_3D) {
				Snd_se_3D((VECTOR *)&pR->Pos_x, pR->flg_3D);
				if (*(LONG *)&pR->vab_type == 1) {
					Pan_vol.left += 10;
					if (Pan_vol.left > 0x7f) Pan_vol.left = 0x7f;
					Pan_vol.right += 10;
					if (Pan_vol.right > 0x7f) Pan_vol.right = 0x7f;
				}
			} else {
				Pan_vol.left = pR->pan_left;
				Pan_vol.right = pR->pan_right;
			}
			if (Volume_Se) {
				Pan_vol.left = Pan_vol.left * Volume_Se / 100;
				Pan_vol.right = Pan_vol.right * Volume_Se / 100;
				if (Se_pri[cnt].Vch < 0x10) {
					SsUtKeyOn(pR->vab_type, pR->Pno, pR->Tno, pR->note, pR->Unk_0c, Pan_vol.left, Pan_vol.right);
					pR->active = 0;
				} else if (pR->vab_type == 2 && pR->se_no == 0) {
					SsUtGetDetVVol(Se_pri[cnt].Vch, &Vol_l, &Vol_r);
					Vol_l = Vol_l * 90 / 100;
					Vol_r = Vol_r * 90 / 100;
					SsUtSetDetVVol(Se_pri[cnt].Vch, Vol_l, Vol_r);
					if (++pR->active == 16) pR->active = 0;
					Se_pri[cnt].Pri = 0;
				} else {
					SsUtKeyOnV(Se_pri[cnt].Vch, pR->vab_type, pR->Pno, pR->Tno, pR->note, pR->Unk_0c, Pan_vol.left, Pan_vol.right);
					pR->active = 0;
				}
			} else pR->active = 0;
		}
		if (cnt < 0x16) Se_pri[cnt].Pri = 0;
		else {
			Status = SpuGetKeyStatus(1 << cnt);
			if (Status == 3 || Status == 0)
				Se_pri[cnt].Pri = 0;
		}
	} while (cnt);
	Snd_bgm_fade();
}

/* DS 0x8005c92c (Snd_se_pri_ck) */
/* STRICT */
UCHAR Snd_se_pri_ck(UCHAR Sv_ch, UCHAR Sv_pri)
{
	BOOL preempt;

	if ((Sv_pri & 7) < Se_pri[Sv_ch].Pri) {
		preempt = 1;
	} else {
		preempt = 0;
		if (Se_pri[Sv_ch].Pri == (Sv_pri & 7)) {
			if (Sv_pri & 8) {
				preempt = 1;
			}
		}
	}
	return preempt;
}

/* DS 0x8005c970 (Snd_se_3D) */
/* Ported from retail snd.c. Retail has no helper temporaries: abs() builtin into Pos, the distance is one
 * expression (SquareRoot0 twice for the horizontal part, once outside) divided by 250 straight into the
 * distance index, direction values live in registers vol0/vol1, the pan table is indexed with the distance
 * index each time and Pan_vol is addressed as a global (no pPan base register, no empty asm). Retail uses
 * G.Cut_no (ours G.SaveData.Cut_no). */
void Snd_se_3D(VECTOR *pVec, int flg_3D)
{
	register LONG ck_flg0;
	register LONG ck_flg1;
	register LONG vol0;
	register LONG vol1;
	register RCUT *pView;
	VECTOR Pos;

	pView = &(G.pRoom)->pRcut[G.SaveData.Cut_no];
	Pos.vx = abs(pView->View_p[0] - pVec->vx);
	Pos.vy = abs(pView->View_p[1] - pVec->vy);
	Pos.vz = abs(pView->View_p[2] - pVec->vz);

	Sesz = SquareRoot0(Pos.vy * Pos.vy + SquareRoot0(Pos.vx * Pos.vx + Pos.vz * Pos.vz) * SquareRoot0(Pos.vx * Pos.vx + Pos.vz * Pos.vz)) / 250;
	if (Sesz > 0x7f)
		Sesz = 0x7f;

	vol0 = Snd_se_dir_ck(pView->View_p[0], pView->View_p[2], pVec->vx, pVec->vz);
	vol1 = Snd_se_dir_ck(pView->View_p[0], pView->View_p[2], pView->View_r[0], pView->View_r[2]);
	vol0 -= Snd_se_dir_ck(0, 0, pView->View_p[0], pView->View_p[2]);
	vol1 -= Snd_se_dir_ck(0, 0, pView->View_p[0], pView->View_p[2]);
	if (vol0 < vol1) {
		Sedir = vol0 - (vol1 - 0x1000);
	} else {
		Sedir = vol0 - vol1;
	}

	if (Sedir == 0 || Sedir == 0x1000 || Sedir == 0x800) {
		Pan_vol.left = Pan_vol.right = 0x7f;
	} else {
		if (Sedir & 0x800) {
			ck_flg0 = 1;
			ck_flg1 = 0;
		} else {
			ck_flg0 = 0;
			ck_flg1 = 1;
		}
		Sedir &= 0x7ff;
		if (Sedir & 0x400)
			Sedir = 0x800 - Sedir;
		Sedir /= 8;
		vol0 = 0x7f;
		vol1 = LRVT[Sedir];
		Pan_vol.right = ck_flg0 * vol1 + ck_flg1 * vol0;
		Pan_vol.left = ck_flg0 * vol0 + ck_flg1 * vol1;
	}
	Sedir2 = Sedir;

	if (Pan_vol.left > PANVT[Sesz])
		Pan_vol.left -= PANVT[Sesz];
	if (Pan_vol.right > PANVT[Sesz])
		Pan_vol.right -= PANVT[Sesz];

	Pos.vx = pVec->vx;
	Pos.vy = pVec->vy - 1500;
	Pos.vz = pVec->vz;

	if (flg_3D != 2 && Sca_ck_line((VECTOR *)pView->View_p, &Pos, 0x8400, 1)) {
		Pan_vol.left = Pan_vol.left * 65 / 100;
		Pan_vol.right = Pan_vol.right * 65 / 100;
	}
	if (Pan_vol.left > 0x7f)
		Pan_vol.left = 0x7f;
	if (Pan_vol.right > 0x7f)
		Pan_vol.right = 0x7f;
}

/* DS 0x8005cda4 (Snd_se_dir_ck) */
/* STRICT */
short Snd_se_dir_ck(long B_x, long B_z, long T_x, long T_z)
{
	short base_ang;
	USHORT ang;
	int slope;
	int cang;
	int dx;
	int dz;

	dx = T_x - B_x;
	dz = T_z - B_z;
	if (dx != 0) {
		slope = dz * 0x1000;
		DIV_S(slope, slope, dx);	/* DS: div with zero and overflow break checks */
		do { cang = catan(slope); } while (0); 
		base_ang = 0x1000;
		if (dx < 0) {
			base_ang = 0x800;
		}
		ang = (base_ang - (short)cang) & 0xfff;
	} else {
		ang = 0x400;
		if (0 < dz) {
			ang = 0xc00;
		}
	}
	return ang;
}

/* DS 0x8005ce30 (Snd_bgm_pause) */
/* STRICT */
void Snd_bgm_pause(int Resume)
{
	int i;
	int pause_flg;
	USHORT Vol;

	pause_flg = 5;
	i = 3;
	do {
		i--;
		if (Resume != 0) {
			if (Seq_ctr[i].Flg == pause_flg) {
				Vol = (USHORT)(((int)Seq_ctr[i].Vol.left * (int)Volume_Bgm) / 100);
				SsSeqSetVol((short)(signed char)Seq_ctr[i].Seq_no, Vol, Vol);
				SsSeqReplay((short)(signed char)Seq_ctr[i].Seq_no);
				Seq_ctr[i].Flg = 1;
			}
		}
		else if ((Seq_ctr[i].Flg == 1) && (SsIsEos((short)(signed char)Seq_ctr[i].Seq_no, 0) != 0)) {
			SsSeqSetVol((short)(signed char)Seq_ctr[i].Seq_no, 0, 0);
			SsSeqPause((short)(signed char)Seq_ctr[i].Seq_no);
			Seq_ctr[i].Flg = pause_flg;
		}
	} while (i != 0);
	return;
}

/* DS 0x8005cf70 (Snd_cd_watchdog) */
/* STRICT */
void Snd_cd_watchdog(void)
{
	Cd_watchdog_cnt++;
	if (100 < Cd_watchdog_cnt) {
		EnterCriticalSection();
		DeliverEvent(0xf0000009, 0x20);
		ExitCriticalSection();
	}
	return;
}

/* DS 0x800A8140 (Arms_vbd): ARMSnn_VB names (FILECODE.H), by arms_type_no */
USHORT Arms_vbd[20] = {
	ARMS01_VB, ARMS01_VB, ARMS02_VB, ARMS03_VB,
	ARMS04_VB, ARMS05_VB, ARMS06_VB, ARMS07_VB,
	ARMS08_VB, ARMS09_VB, ARMS0A_VB, ARMS0B_VB,
	ARMS0C_VB, ARMS0D_VB, ARMS0E_VB, ARMS0F_VB,
	ARMS10_VB, ARMS11_VB, ARMS12_VB, ARMS13_VB,
};

/* DS 0x800A8168 (Main_bgm): MAINnn_BGM names (FILECODE.H), by pBgm->Main */
USHORT Main_bgm[64] = {
	MAIN00_BGM, MAIN01_BGM, MAIN02_BGM, MAIN03_BGM,
	MAIN04_BGM, MAIN05_BGM, MAIN06_BGM, MAIN07_BGM,
	MAIN08_BGM, MAIN09_BGM, MAIN0A_BGM, MAIN0B_BGM,
	MAIN0C_BGM, MAIN0D_BGM, MAIN0E_BGM, MAIN0F_BGM,
	MAIN10_BGM, MAIN11_BGM, MAIN12_BGM, MAIN13_BGM,
	MAIN14_BGM, MAIN15_BGM, MAIN16_BGM, MAIN17_BGM,
	MAIN18_BGM, MAIN19_BGM, MAIN1A_BGM, MAIN1B_BGM,
	MAIN1C_BGM, MAIN1D_BGM, MAIN1E_BGM, MAIN1F_BGM,
	MAIN20_BGM, MAIN21_BGM, MAIN22_BGM, MAIN23_BGM,
	MAIN24_BGM, MAIN25_BGM, MAIN26_BGM, MAIN27_BGM,
	MAIN28_BGM, MAIN29_BGM, MAIN2A_BGM, MAIN2B_BGM,
	MAIN2C_BGM, MAIN2D_BGM, MAIN2E_BGM, MAIN2F_BGM,
	MAIN30_BGM, MAIN31_BGM, MAIN00_BGM, MAIN33_BGM,
	MAIN34_BGM, MAIN35_BGM, MAIN36_BGM, MAIN37_BGM,
	MAIN38_BGM, MAIN39_BGM, MAIN3A_BGM, MAIN00_BGM,
	MAIN00_BGM, MAIN00_BGM, MAIN00_BGM, MAIN00_BGM,
};

/* DS 0x800A81E8 (Sub_bgm): SUB_nn_BGM names (FILECODE.H), by pBgm->Sub */
USHORT Sub_bgm[64] = {
	SUB_00_BGM, SUB_01_BGM, SUB_02_BGM, SUB_03_BGM,
	SUB_04_BGM, SUB_05_BGM, SUB_06_BGM, SUB_07_BGM,
	SUB_08_BGM, SUB_09_BGM, SUB_0A_BGM, SUB_0B_BGM,
	SUB_0C_BGM, SUB_0D_BGM, SUB_0E_BGM, SUB_0F_BGM,
	SUB_10_BGM, SUB_11_BGM, SUB_12_BGM, SUB_13_BGM,
	SUB_14_BGM, SUB_15_BGM, SUB_16_BGM, SUB_17_BGM,
	SUB_18_BGM, SUB_19_BGM, SUB_1A_BGM, SUB_1B_BGM,
	SUB_1C_BGM, SUB_1D_BGM, SUB_1E_BGM, SUB_1F_BGM,
	SUB_20_BGM, SUB_21_BGM, SUB_22_BGM, SUB_23_BGM,
	SUB_24_BGM, SUB_25_BGM, SUB_26_BGM, SUB_27_BGM,
	SUB_28_BGM, SUB_29_BGM, SUB_2A_BGM, SUB_2B_BGM,
	SUB_2C_BGM, SUB_2D_BGM, SUB_2E_BGM, SUB_2F_BGM,
	SUB_30_BGM, SUB_31_BGM, SUB_32_BGM, SUB_33_BGM,
	SUB_34_BGM, SUB_35_BGM, SUB_36_BGM, SUB_37_BGM,
	SUB_00_BGM, SUB_00_BGM, SUB_00_BGM, SUB_00_BGM,
	SUB_00_BGM, SUB_00_BGM, SUB_00_BGM, SUB_00_BGM,
};

/* DS 0x800c4410 (Reverb_flg) */
UCHAR Reverb_flg;

/* DS 0x800d783c (Snd_sys_once) */
SHORT Snd_sys_once;

/* DS 0x800df340 (Fade_mode) */
UCHAR Fade_mode;

/* DS 0x800eade4 (MainVbSize) */
ULONG MainVbSize;

/* DS 0x800eae40 (RoomVbSize) */
ULONG RoomVbSize;

/* DS 0x800eae98 (Sedir) */
SHORT Sedir;

/* DS 0x800cbc30 (Sedir2) */
SHORT Sedir2;

/* DS 0x800d52f8 (BgmSadr): a Beta object retail keeps although no retail code touches it. It is a 4-byte common (PSYLINK key 167)
   that falls between _svm_vab_tn (153) and Cd (169); Cd is then 8-aligned at 0x800d5300. */
UCHAR *BgmSadr;

/* DS 0x800d4c9a (Bgm_sw): not referenced by any DS code, and the address is the layout slot, not a code reference. A Beta object
   (main-sym: UCHAR, EXT) that DS keeps; the Beta guards its sound calls with this switch, DS guards the same places with
   G.System_flg & SYS_DEMO_MODE. It is a 1-byte common (PSYLINK key 101) that follows Om_fall_dir (key 99, OM.C) in the 8-byte
   slot between _svm_sreg_dirty (95) and Se_pri (104); Se_pri is then 8-aligned at DS 0x800d4ca0. */
UCHAR Bgm_sw;

/* DS 0x800d4e08 (Seqvol): not referenced by any DS code; a Beta object (main-sym: ARY STRUCT of SndVolume x3, EXT)
   that DS keeps. It is a 12-byte common (PSYLINK key 128) that sorts between bk_cut (key 126, STATUS.C) and
   pEspmv (key 129, ESP.C): bk_cut's 1 byte rounds the running pointer up to this object's 8-byte alignment,
   landing it at 0x800d4e08; its 12 bytes then round up again to pEspmv's 8-byte alignment, landing pEspmv at
   0x800d4e18. Confirmed against the retail layout: src-retail/config/symbol_addrs.main.txt has bk_cut=0x800C7400,
   Seqvol=0x800C7408, pEspmv=0x800C7418 (the same +8/+0x10 spacing); rom/psx-b-usa/main-sym.txt's debug symbol
   table gives Seqvol's actual retail type as "ARY STRUCT size 12 dims 1 3", i.e. SndVolume[3]. */
SndVolume Seqvol[3];

/* DS 0x800d4c78 (Cd_vol) */
SndVolume Cd_vol;

/* DS 0x800d4ca0 (Se_pri) */
SEENTRY Se_pri[24];

/* DS 0x800d7598 (Pan_vol) */
SndVolume Pan_vol;

/* DS 0x800d765c (Rev_vol) */
SndVolume Rev_vol;

/* DS 0x800d7856 (Bgm) */
BGMCTR Bgm;

/* DS 0x800d8ce4 (RevD_vol) */
SndVolume RevD_vol;

/* DS 0x800dcb9c (Main_vol) */
SndVolume Main_vol;

/* DS 0x800e2a84 (Snd_cd_on) */
ULONG Snd_cd_on;

/* DS 0x800e8770 (Seq_table) */
CHAR Seq_table[528];	/* SS_SEQ_TABSIZ (176) * 3 sequences * 1 track, the size SsSetTableSize(Seq_table, 3, 1) needs; ends at pAtv (0x800e8980) */

/* DS 0x801f8e10 (Enemy_edt, 0xEA8 bytes) is fixed RAM, not a .bss object: SND.C addresses it through the literal 0x801f8e10 (Snd_sys_enem_set, DS 0x8005a120). */

/* DS 0x800d4c48 (Vab_id) */
CHAR Vab_id[7];

/* DS 0x800d4f18 (sel_no): one 0x300-byte request table of 24 records of 0x20 bytes (record ch at sel_no + ch * 0x20).
 * Retail also labels sel_no + 8 as Entory; that is an alias inside this table, not separate storage. */
UCHAR sel_no[0x300];

/* DS 0x800d75a0 (pVh_tbl) */
ULONG* pVh_tbl[8];

/* DS 0x800d75c0 (Seq_ctr) */
SEQCTR Seq_ctr[3];

/* DS 0x800dfd64 (pBgm) */
BGMCTR* pBgm;

/* DS 0x800e8768 (Volume_Se) */
UCHAR Volume_Se;

/* DS 0x800eae3c (Volume_Bgm) */
UCHAR Volume_Bgm;
