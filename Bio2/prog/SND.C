/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\SND.C
 */
#include "DEF\TYPES.H"
extern SCHAR Vab_id[];    // no size here: CCPSX then keeps Vab_id addresses in registers across neighbouring accesses
#include <LIBCD.H>
#include <LIBDS.H>
#include <LIBGPU.H>
#include <LIBGS.H>
#include <LIBGTE.H>
#include <LIBSND.H>
#include <LIBSPU.H>
// Detailed voice-volume calls, not declared by LIBSND.H
extern SHORT SsUtGetDetVVol(SHORT vc, SHORT* detvoll, SHORT* detvolr);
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
#include "DIEDEMO.H"
#include "MOVIE.H"
#include "PL_WEP.H"
#include "ROOM.H"
#include "SCE2.H"
#include "DEF\FILECODE.H"
#include "DEF\FLAG.H"
#include "DEF\DIV_CK.H"

// per-enemy-type SE CD file location table
tagfpos EnemSE_floc[146] =
{
    { 0x00000CA8, 0x0000, 0x00, 0x00 },
    { 0x00011FE0, 0x0002, 0x00, 0x09 },
    { 0x00000CA8, 0x0026, 0x00, 0x00 },
    { 0x000128E0, 0x0028, 0x00, 0x36 },
    { 0x00000CA8, 0x004E, 0x00, 0x00 },
    { 0x00012810, 0x0050, 0x00, 0x1B },
    { 0x00000CA8, 0x0076, 0x00, 0x00 },
    { 0x00012ED0, 0x0078, 0x00, 0x5F },
    { 0x00000CA8, 0x009E, 0x00, 0x00 },
    { 0x00011B90, 0x00A0, 0x00, 0x75 },
    { 0x00000CA8, 0x00C4, 0x00, 0x00 },
    { 0x000124C0, 0x00C6, 0x00, 0x7A },
    { 0x00000CA8, 0x00EB, 0x00, 0x00 },
    { 0x0000F8F0, 0x00ED, 0x00, 0x7E },
    { 0x00000CA8, 0x010D, 0x00, 0x00 },
    { 0x0000BCF0, 0x010F, 0x00, 0x38 },
    { 0x00000CA8, 0x0127, 0x00, 0x00 },
    { 0x00015150, 0x0129, 0x00, 0x26 },
    { 0x00000CA8, 0x0154, 0x00, 0x00 },
    { 0x00015150, 0x0156, 0x00, 0x26 },
    { 0x00000CA8, 0x0181, 0x00, 0x00 },
    { 0x00007E50, 0x0183, 0x00, 0x5E },
    { 0x00000CA8, 0x0193, 0x00, 0x00 },
    { 0x000096D0, 0x0195, 0x00, 0x77 },
    { 0x00000CA8, 0x01A8, 0x00, 0x00 },
    { 0x00006880, 0x01AA, 0x00, 0x20 },
    { 0x00000CA8, 0x01B8, 0x00, 0x00 },
    { 0x000180E0, 0x01BA, 0x00, 0x56 },
    { 0x00000CA8, 0x01EB, 0x00, 0x00 },
    { 0x0000F0C0, 0x01ED, 0x00, 0x24 },
    { 0x00000CA8, 0x020C, 0x00, 0x00 },
    { 0x00016400, 0x020E, 0x00, 0x3E },
    { 0x00000EA8, 0x023B, 0x00, 0x00 },
    { 0x000094A0, 0x023D, 0x00, 0x53 },
    { 0x00000CA8, 0x0250, 0x00, 0x00 },
    { 0x0000F430, 0x0252, 0x00, 0x12 },
    { 0x00000CA8, 0x0271, 0x00, 0x00 },
    { 0x000102C0, 0x0273, 0x00, 0x1C },
    { 0x00000CA8, 0x0294, 0x00, 0x00 },
    { 0x0001ECC0, 0x0296, 0x00, 0x5C },
    { 0x00000CA8, 0x02D4, 0x00, 0x00 },
    { 0x0001DD20, 0x02D6, 0x00, 0x1A },
    { 0x00000CA8, 0x0312, 0x00, 0x00 },
    { 0x0001FE00, 0x0314, 0x00, 0x72 },
    { 0x00000CA8, 0x0354, 0x00, 0x00 },
    { 0x0000DA70, 0x0356, 0x00, 0x10 },
    { 0x00000EA8, 0x0372, 0x00, 0x00 },
    { 0x0001D8B0, 0x0374, 0x00, 0x1F },
    { 0x00000EA8, 0x03B0, 0x00, 0x00 },
    { 0x00019530, 0x03B2, 0x00, 0x25 },
    { 0x00000EA8, 0x03E5, 0x00, 0x00 },
    { 0x00017A10, 0x03E7, 0x00, 0x2A },
    { 0x00000CA8, 0x0417, 0x00, 0x00 },
    { 0x0000D950, 0x0419, 0x00, 0x63 },
    { 0x00000CA8, 0x0435, 0x00, 0x00 },
    { 0x000014A0, 0x0437, 0x00, 0x2C },
    { 0x00000EA8, 0x043A, 0x00, 0xFF },
    { 0x00005E50, 0x043C, 0x00, 0x3B },
    { 0x00000EA8, 0x0448, 0x00, 0xFF },
    { 0x00005E30, 0x044A, 0x00, 0x01 },
    { 0x00000EA8, 0x0456, 0x00, 0xFF },
    { 0x00007100, 0x0458, 0x00, 0x04 },
    { 0x00000EA8, 0x0467, 0x00, 0xFF },
    { 0x00006130, 0x0469, 0x00, 0x22 },
    { 0x00000EA8, 0x0476, 0x00, 0x00 },
    { 0x0001D1A0, 0x0478, 0x00, 0x28 },
    { 0x00000EA8, 0x04B3, 0x00, 0x00 },
    { 0x0001C770, 0x04B5, 0x00, 0x67 },
    { 0x00000EA8, 0x04EE, 0x00, 0x00 },
    { 0x0001C770, 0x04F0, 0x00, 0x67 },
    { 0x00000EA8, 0x0529, 0x00, 0x00 },
    { 0x00019D50, 0x052B, 0x00, 0x32 },
    { 0x00000EA8, 0x055F, 0x00, 0x00 },
    { 0x0001D890, 0x0561, 0x00, 0x66 },
    { 0x00000EA8, 0x059D, 0x00, 0x00 },
    { 0x000191A0, 0x059F, 0x00, 0x1F },
    { 0x00000EA8, 0x05D2, 0x00, 0x00 },
    { 0x000180E0, 0x05D4, 0x00, 0x3B },
    { 0x00000EA8, 0x0605, 0x00, 0x00 },
    { 0x0001C1B0, 0x0607, 0x00, 0x4E },
    { 0x00000EA8, 0x0640, 0x00, 0x00 },
    { 0x0001C770, 0x0642, 0x00, 0x67 },
    { 0x00000EA8, 0x067B, 0x00, 0x00 },
    { 0x0001DD80, 0x067D, 0x00, 0x0A },
    { 0x00000EA8, 0x06B9, 0x00, 0x00 },
    { 0x0001DFB0, 0x06BB, 0x00, 0x2A },
    { 0x00000EA8, 0x06F7, 0x00, 0x00 },
    { 0x00019AA0, 0x06F9, 0x00, 0x0B },
    { 0x00000EA8, 0x072D, 0x00, 0x00 },
    { 0x000189E0, 0x072F, 0x00, 0x3E },
    { 0x00000EA8, 0x0761, 0x00, 0x00 },
    { 0x0001C770, 0x0763, 0x00, 0x67 },
    { 0x00000EA8, 0x079C, 0x00, 0x00 },
    { 0x00013850, 0x079E, 0x00, 0x20 },
    { 0x00000CA8, 0x07C6, 0x00, 0x00 },
    { 0x00012810, 0x07C8, 0x00, 0x1B },
    { 0x00000EA8, 0x07EE, 0x00, 0x00 },
    { 0x0001BEB0, 0x07F0, 0x00, 0x64 },
    { 0x00000EA8, 0x0828, 0x00, 0x00 },
    { 0x0001D1A0, 0x082A, 0x00, 0x28 },
    { 0x00000EA8, 0x0865, 0x00, 0x00 },
    { 0x0001D1A0, 0x0867, 0x00, 0x28 },
    { 0x00000EA8, 0x08A2, 0x00, 0x00 },
    { 0x0001D2D0, 0x08A4, 0x00, 0x7E },
    { 0x00000EA8, 0x08DF, 0x00, 0x00 },
    { 0x0001D3A0, 0x08E1, 0x00, 0x53 },
    { 0x00000EA8, 0x091C, 0x00, 0x00 },
    { 0x00019D50, 0x091E, 0x00, 0x34 },
    { 0x00000EA8, 0x0952, 0x00, 0x00 },
    { 0x00018C90, 0x0954, 0x00, 0x02 },
    { 0x00000EA8, 0x0986, 0x00, 0x00 },
    { 0x00018530, 0x0988, 0x00, 0x03 },
    { 0x00000EA8, 0x09B9, 0x00, 0x00 },
    { 0x0001BC60, 0x09BB, 0x00, 0x20 },
    { 0x00000EA8, 0x09F3, 0x00, 0x00 },
    { 0x00017C90, 0x09F5, 0x00, 0x6F },
    { 0x00000EA8, 0x0A25, 0x00, 0x00 },
    { 0x000185C0, 0x0A27, 0x00, 0x6D },
    { 0x00000EA8, 0x0A58, 0x00, 0x00 },
    { 0x0001F710, 0x0A5A, 0x00, 0x0F },
    { 0x00000EA8, 0x0A99, 0x00, 0x00 },
    { 0x0000C980, 0x0A9B, 0x00, 0x52 },
    { 0x00000EA8, 0x0AB5, 0x00, 0x00 },
    { 0x0001CA00, 0x0AB7, 0x00, 0x65 },
    { 0x00000EA8, 0x0AF1, 0x00, 0x00 },
    { 0x00014C30, 0x0AF3, 0x00, 0x31 },
    { 0x00000EA8, 0x0B1D, 0x00, 0x00 },
    { 0x00013B70, 0x0B1F, 0x00, 0x3C },
    { 0x00000EA8, 0x0B47, 0x00, 0x00 },
    { 0x00011E20, 0x0B49, 0x00, 0x58 },
    { 0x00000EA8, 0x0B6D, 0x00, 0x00 },
    { 0x00010890, 0x0B6F, 0x00, 0x3F },
    { 0x00000EA8, 0x0B91, 0x00, 0x00 },
    { 0x0000F7D0, 0x0B93, 0x00, 0x4D },
    { 0x00000CA8, 0x0BB2, 0x00, 0x00 },
    { 0x0000F430, 0x0BB4, 0x00, 0x12 },
    { 0x00000CA8, 0x0BD3, 0x00, 0x00 },
    { 0x0000F430, 0x0BD5, 0x00, 0x12 },
    { 0x00000EA8, 0x0BF4, 0x00, 0x00 },
    { 0x00012DF0, 0x0BF6, 0x00, 0x60 },
    { 0x00000EA8, 0x0C1C, 0x00, 0x00 },
    { 0x0001D5C0, 0x0C1E, 0x00, 0x30 },
    { 0x00000EA8, 0x0C59, 0x00, 0x00 },
    { 0x0001C500, 0x0C5B, 0x00, 0x12 },
    { 0x00000EA8, 0x0C94, 0x00, 0xFF },
    { 0x00017060, 0x0C96, 0x00, 0x37 }
};

ULONG Cd_watchdog_cnt = 0;    // CD stall counter, bumped by Snd_cd_watchdog

// left/right volume table, indexed by direction
UCHAR LRVT[128] =
{
    0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7E, 0x7E, 0x7E, 0x7E, 0x7E, 0x7D, 0x7D, 0x7D, 0x7D, 0x7C,
    0x7C, 0x7C, 0x7B, 0x7B, 0x7B, 0x7A, 0x7A, 0x79, 0x79, 0x78, 0x77, 0x76, 0x75, 0x74, 0x73, 0x72,
    0x71, 0x70, 0x6F, 0x6E, 0x6D, 0x6C, 0x6B, 0x6A, 0x69, 0x68, 0x67, 0x66, 0x65, 0x64, 0x63, 0x62,
    0x61, 0x60, 0x5F, 0x5E, 0x5D, 0x5C, 0x5B, 0x5A, 0x59, 0x58, 0x57, 0x56, 0x55, 0x54, 0x53, 0x52,
    0x51, 0x50, 0x4F, 0x4E, 0x4D, 0x4C, 0x4B, 0x4A, 0x49, 0x48, 0x47, 0x46, 0x45, 0x44, 0x43, 0x42,
    0x41, 0x40, 0x3F, 0x3E, 0x3D, 0x3C, 0x3B, 0x3A, 0x39, 0x38, 0x37, 0x36, 0x35, 0x34, 0x33, 0x32,
    0x31, 0x30, 0x2F, 0x2E, 0x2D, 0x2C, 0x2B, 0x2A, 0x29, 0x28, 0x27, 0x26, 0x25, 0x24, 0x23, 0x22,
    0x21, 0x20, 0x1F, 0x1E, 0x1D, 0x1C, 0x1B, 0x1A, 0x19, 0x18, 0x17, 0x16, 0x15, 0x14, 0x13, 0x12
};

// pan attenuation table, indexed by 3D distance index
UCHAR PANVT[128] =
{
    0x00, 0x02, 0x04, 0x06, 0x08, 0x0A, 0x0C, 0x0E, 0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17,
    0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F, 0x20, 0x21, 0x22, 0x23, 0x23, 0x24, 0x24, 0x25,
    0x25, 0x26, 0x26, 0x27, 0x27, 0x28, 0x28, 0x29, 0x29, 0x29, 0x2A, 0x2A, 0x2A, 0x2B, 0x2B, 0x2B,
    0x2C, 0x2C, 0x2C, 0x2D, 0x2D, 0x2D, 0x2E, 0x2E, 0x2E, 0x2F, 0x2F, 0x2F, 0x30, 0x30, 0x30, 0x31,
    0x31, 0x31, 0x32, 0x32, 0x32, 0x33, 0x33, 0x33, 0x34, 0x34, 0x34, 0x35, 0x35, 0x35, 0x36, 0x36,
    0x36, 0x37, 0x37, 0x37, 0x38, 0x38, 0x38, 0x39, 0x39, 0x39, 0x3A, 0x3A, 0x3A, 0x3B, 0x3B, 0x3B,
    0x3C, 0x3C, 0x3C, 0x3D, 0x3D, 0x3D, 0x3E, 0x3E, 0x3E, 0x3F, 0x3F, 0x3F, 0x40, 0x40, 0x40, 0x41,
    0x41, 0x41, 0x42, 0x42, 0x42, 0x43, 0x43, 0x43, 0x44, 0x44, 0x44, 0x45, 0x45, 0x45, 0x45, 0x46
};

// Bgm_room_tbl base index per stage
UCHAR nroom[8] =
{
    0x00, 0x1F, 0x3D, 0x4D, 0x60, 0x6C, 0x86, 0x00,
};

// COREnn_EDH names (FILECODE.H), by core_type_no
USHORT Core_edh[24] =
{
    CORE00_EDH, CORE01_EDH, CORE00_EDH, CORE01_EDH,
    CORE00_EDH, CORE01_EDH, CORE00_EDH, CORE01_EDH,
    CORE00_EDH, CORE01_EDH, CORE00_EDH, CORE0B_EDH,
    CORE0C_EDH, CORE0D_EDH, CORE0E_EDH, CORE0F_EDH,
    CORE10_EDH, CORE11_EDH, CORE12_EDH, CORE13_EDH,
    CORE14_EDH, CORE15_EDH, CORE00_EDH, CORE00_EDH,
};

// COREnn_VB names (FILECODE.H), by core_type_no
USHORT Core_vbd[24] =
{
    CORE00_VB, CORE01_VB, CORE00_VB, CORE01_VB,
    CORE00_VB, CORE01_VB, CORE00_VB, CORE01_VB,
    CORE00_VB, CORE01_VB, CORE00_VB, CORE0B_VB,
    CORE0C_VB, CORE0D_VB, CORE0E_VB, CORE0F_VB,
    CORE10_VB, CORE11_VB, CORE12_VB, CORE13_VB,
    CORE14_VB, CORE15_VB, CORE00_VB, CORE00_VB,
};

// ARMSnn_EDH names (FILECODE.H), by arms_type_no
USHORT Arms_edh[20] =
{
    ARMS01_EDH, ARMS01_EDH, ARMS02_EDH, ARMS03_EDH,
    ARMS04_EDH, ARMS05_EDH, ARMS06_EDH, ARMS07_EDH,
    ARMS08_EDH, ARMS09_EDH, ARMS0A_EDH, ARMS0B_EDH,
    ARMS0C_EDH, ARMS0D_EDH, ARMS0E_EDH, ARMS0F_EDH,
    ARMS10_EDH, ARMS11_EDH, ARMS12_EDH, ARMS13_EDH,
};

UCHAR Fade_rtn;    // BGM fade state (0 idle, 1 fading, 2 done)
EDT_TABLE_WORK* pEdt_adr[6];    // per-bank EDT table pointers (zero until each bank loads)
UCHAR Fade_time;    // BGM fade time countdown
INT Sesz;    // 3D SE distance index (0..0x7F)

VOID Snd_sys_init(VOID)
{
    LONG i;

    Snd_sys_init_sub();
    SsInit();
    SsSetTableSize((CHAR*)Seq_table, 3, 1);
    SsSetTickMode(1);
    SsUtSetReverbType(3);
    do
    {
        i = SpuClearReverbWorkArea(3);
    } while (i == -1);
    SsUtReverbOn();
    SsUtSetReverbDepth(RevD_vol.left, RevD_vol.right);
    SsSetReservedVoice(22);
    Snd_sys_start(1);
    return;
}

VOID Snd_vab_close(INT Slot, INT Flg)
{
    if (Flg != 0)
    {
        SsVabClose((SHORT)(SCHAR)Vab_id[Slot]);
        // stores -1 as a signed byte, so the element is written through a signed char pointer
        *((SCHAR*)&Vab_id[Slot]) = -1;
    }
    return;
}

VOID Snd_sys_init2(VOID)
{
    /* Both walks are index loops on one unsigned counter: CCPSX turns each into pointer steps and removes
       the counter, since an unsigned counter gives the end test used in both loops. */
    ULONG cnt0;

    RoomVbSize = 0;
    MainVbSize = 0;
    Reverb_flg = 0;
    /* Release the three sequence slots: a slot in use (Flg set) is stopped if SsIsEos reports it still playing
       and its Flg is cleared; an open slot (Seq_no >= 0) is closed and marked free with -1. */
    for (cnt0 = 0; cnt0 < 3; cnt0++)
    {
        if (Seq_ctr[cnt0].Flg != 0)
        {
            if (SsIsEos((SHORT)Seq_ctr[cnt0].Seq_no, 0) != 0)
            {
                SsSeqStop((SHORT)Seq_ctr[cnt0].Seq_no);
            }
            Seq_ctr[cnt0].Flg = 0;
        }
        if (Seq_ctr[cnt0].Seq_no >= 0)
        {
            SsSeqClose((SHORT)Seq_ctr[cnt0].Seq_no);
            Seq_ctr[cnt0].Seq_no = -1;
        }
    }
    SsUtAllKeyOff(0);
    /* Close every open VAB slot (Vab_id[0..6]); -1 is kept in one saved register for both the compare and the
       store, so the element is written through a signed char pointer -- an unsigned store would need a second
       constant (255). */
    for (cnt0 = 0; cnt0 < 7; cnt0++)
    {
        if ((SCHAR)Vab_id[cnt0] != -1)
        {
            SsVabClose((SHORT)(SCHAR)Vab_id[cnt0]);
            *((SCHAR*)&Vab_id[cnt0]) = -1;
        }
    }
    return;
}

VOID Snd_sys_Allvoff(VOID)
{
    SsUtAllKeyOff(0);
    return;
}

VOID Snd_sys_init_sub(VOID)
{
    INT i;

    Snd_fade_state = 0;
    Fade_time = 0;
    Snd_sys_once = 0;
    Snd_cd_on = 0;
    *(ULONG*)&Main_vol = 0x7F007F;
    *(ULONG*)&Rev_vol = 0x400040;
    *(ULONG*)&RevD_vol = 0x400040;
    *(ULONG*)&Cd_vol = 0x7F007F;
    *((SCHAR*)&Vab_id[3]) = -1;
    *((SCHAR*)&Vab_id[2]) = -1;
    *((SCHAR*)&Vab_id[1]) = -1;
    *((SCHAR*)&Vab_id[0]) = -1;
    *((SCHAR*)&Vab_id[6]) = -1;
    *((SCHAR*)&Vab_id[5]) = -1;
    *((SCHAR*)&Vab_id[4]) = -1;
    i = 24;
    do
    {
        i--;
        *(USHORT*)&Se_pri[i] = 0;
        *(ULONG*)(sel_no + i * 0x20) = 0;
        *(ULONG*)(sel_no + i * 0x20 + 4) = 0;
        *(ULONG*)(sel_no + i * 0x20 + 8) = 0;
        *(ULONG*)(sel_no + i * 0x20 + 12) = 0;
        *(ULONG*)(sel_no + i * 0x20 + 16) = 0;
        *(ULONG*)(sel_no + i * 0x20 + 20) = 0;
        *(ULONG*)(sel_no + i * 0x20 + 24) = 0;
        *(ULONG*)(sel_no + i * 0x20 + 28) = 0;
    } while (i != 0);
    pEdt_adr[0] = (EDT_TABLE_WORK*)0x801FB700;    // door sound bank buffer, addressed by a fixed-RAM constant
    pEdt_adr[1] = (EDT_TABLE_WORK*)Arms_edt_buf;
    pEdt_adr[5] = 0;
    pEdt_adr[3] = 0;
    pEdt_adr[2] = 0;
    return;
}

VOID Snd_key_off_all(VOID)
{
    INT i;
    INT Ofs;
    ULONG voice_bit;
    SpuVoiceAttr Voice_info;

    i = 24;
    do
    {
        i--;
        voice_bit = 1 << i;
        if (SpuGetKeyStatus(voice_bit) != 0)
        {
            Voice_info.voice = voice_bit;
            SpuGetVoiceAttr(&Voice_info);
            // Voice_info.addr: SPU start address field
            if ((ULONG)(Voice_info.addr - 0x14441) < 169999)
            {
                SpuSetKey(0, voice_bit);
            }
        }
    } while (i != 0);
    /* Second walk over the 24 sel_no request records (0x20 bytes each), from record 23 down to record 0.
       Each field is reached as sel_no + field + offset. */
    i = 24;
    do
    {
        i--;
        Ofs = i * 0x20;
        if ((*(SHORT*)(sel_no + Ofs + 4) != 4) || (sel_no[Ofs + 1] != 3))
        {
            sel_no[Ofs] = 0;
            *(SHORT*)(sel_no + Ofs + 0x12) = 0;
        }
    } while (i != 0);
    return;
}

VOID Snd_sys_init_sub2(VOID)
{
    INT k;

    RoomVbSize = 0;
    MainVbSize = 0;
    Bgm.Sub = 0xFF;
    Bgm.Main = 0xFF;
    /* Walks the three SEQCTR entries from the last one down. Each entry is written as two words: Flg (0), Ctrl,
       Seq_no and Vab_id (0xFF, -1) as 0xFFFFFF00, and Vol.left and Vol.right (0x6E) as 0x006E006E. */
    k = 3;
    do
    {
        k--;
        *(ULONG*)&Seq_ctr[k] = 0xFFFFFF00;
        *(ULONG*)&Seq_ctr[k].Vol = 0x006E006E;
    } while (k != 0);
    return;
}

VOID Snd_sys_start(UCHAR ck)
{
    if (ck != 0)
    {
        SsStart();
    }
    SsSetMVol(Main_vol.left, Main_vol.right);
    SsSetRVol(Rev_vol.left, Rev_vol.right);
    SsSetSerialAttr(0, 0, 0);
    SsSetSerialVol(0, Cd_vol.left, Cd_vol.right);
    return;
}

VOID Snd_sys_stereo(UCHAR sorm)
{
    DslATV volume[2];

    if ((sorm & 1) != 0)
    {
        Cd_set_stereo(0);
        SsSetMono();
        volume[0].val0 = 63;
        volume[0].val1 = 63;
        volume[0].val2 = 63;
        volume[0].val3 = 63;
    }
    else
    {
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

VOID Snd_sys_core_set(UCHAR core_type_no, UCHAR sw)
{
    register ULONG Size;
    register UCHAR* pData;
    register ULONG Retry;
    register ULONG Retry2;

    Snd_cd_on = 1;
    Retry = 0;
    Retry2 = 0;
retry:
    Task_sleep(1);
    SpuSetTransferMode(0);
    if (((SCHAR*)Vab_id)[4] != -1)
    {
        SsVabClose(((SCHAR*)Vab_id)[4]);
        ((SCHAR*)Vab_id)[4] = -1;
    }
    pData = Core_edt_buf;
    pEdt_adr[4] = (EDT_TABLE_WORK*)pData;
    Size = Cd_read(Core_edh[core_type_no], (ULONG*)pData, 1, (UCHAR*)"              CORE EDH");
    pVh_tbl[4] = (ULONG*)(pData + *(ULONG*)(pData + Size - 8));
    do
    {
        Task_sleep(1);
    } while (SsVabTransCompleted(0) == 0);
    ((SCHAR*)Vab_id)[4] = SsVabOpenHeadSticky((UCHAR*)pVh_tbl[4], 4, 0x1020);
    if (((SCHAR*)Vab_id)[4] == -1)
    {
        Retry++;
        Snd_vab_close(4, 0);
        if (Retry == 8) goto give_up;
        goto retry;
    }
    Retry = 0;
    if (sw == 4)
    {
        Cd_read(Core_vbd[core_type_no], (ULONG*)0x80198000, 0, (UCHAR*)"              CORE VBD");
        if (SsVabTransBody((UCHAR*)0x80198000, ((SCHAR*)Vab_id)[4]) == -1)
        {
            Retry2++;
            Snd_vab_close(((SCHAR*)Vab_id)[4], 0x1020);
            if (Retry2 != 8) goto retry;
give_up:
            Task_sleep(1);
            return;
        }
        Cd_watchdog_cnt = 0;
        while (SsVabTransCompleted(0) == 0)
        {
            Snd_cd_watchdog();
            Task_sleep(1);
        }
    }
    else
    {
        if (Cd_read_s(Core_vbd[core_type_no], 0, (ULONG*)0x801BFA14, ((SCHAR*)Vab_id)[4], (UCHAR*)"              CORE VBD") == -1) goto retry;
        Pl_set_packet();
    }
    Task_sleep(1);
    Snd_cd_on = 0;
}

/* The oversize-VAB wait loop reuses VbSize itself as its own countdown, keeping it live
   across the Task_sleep call in a callee-saved register. */
VOID Snd_sys_arms_set(UCHAR arms_type_no)
{
    SHORT sts;
    ULONG cd_ret;
    INT vab_off;
    register ULONG VbSize;
    register UCHAR* pData;
    INT retry_cnt;

    Snd_cd_on = 1;
    retry_cnt = 0;
retry:
    Task_sleep(1);
    SpuSetTransferMode(0);
    if ((SCHAR)Vab_id[1] != -1)
    {
        SsVabClose((SHORT)(SCHAR)Vab_id[1]);
        *((SCHAR*)&Vab_id[1]) = -1;
    }
    pData = Arms_edt_buf;
    cd_ret = Cd_read((UINT)((USHORT*)Arms_edh)[arms_type_no], (ULONG*)pData, 1, (UCHAR*)"              ARMS EDT");
    vab_off = EDT_VAB_OFS(pData, cd_ret);
    pVh_tbl[1] = (ULONG*)(pData + vab_off);
    VbSize = ((VabHdr*)pVh_tbl[1])->fsize;
    VbSize -= 0xA10 + ((UINT)((VabHdr*)pVh_tbl[1])->ps << 9);
    VbSize &= 0xFFFFFFF0;
    if (36000 < VbSize)
    {
        VbSize = 0x96;
        do
        {
            Task_sleep(1);
            VbSize--;
        } while (VbSize != 0);
        return;
    }
    do
    {
        Task_sleep(1);
        sts = SsVabTransCompleted(0);
    } while (sts == 0);
    sts = SsVabOpenHeadSticky((UCHAR*)pVh_tbl[1], 1, 0xB7A0);
    Vab_id[1] = (CHAR)sts;
    if ((INT)(SCHAR)Vab_id[1] == -1)
    {
        retry_cnt++;
        Snd_vab_close(1, 0);
        if (retry_cnt == 8)
        {
            Task_sleep(1);
            return;
        }
        goto retry;
    }
    retry_cnt = 0;
    cd_ret = Cd_read_s((UINT)((USHORT*)Arms_vbd)[arms_type_no], 0, (ULONG*)0x801BFA14, (INT)(SCHAR)Vab_id[1], (UCHAR*)"              ARMS VBD");    // 0x801BFA14 is the Font_tim_buf scratch buffer
    if (cd_ret != 0xFFFFFFFF)
    {
        Pl_set_packet();
        Task_sleep(1);
        Snd_cd_on = 0;
        return;
    }
    goto retry;
}

/* The header loads for Reverb_flg and RoomVbSize come first, then the room EDT pointer goes to
   pEdt_adr[2] and pEdt_adr[5] (two stores of one value, slot 5 first), then the VAB header pointer
   to pVh_tbl[2]. */
VOID Snd_sys_room_set(VOID)
{
    SHORT sts;
    INT retry_cnt;
    INT trans_cnt;

    Snd_cd_on = 1;
    retry_cnt = 0;
    trans_cnt = 0;
retry:
    Task_sleep(1);
    SpuSetTransferMode(0);
    Snd_key_off_all();
    if ((SCHAR)Vab_id[2] != -1)
    {
        SsVabClose((SHORT)(SCHAR)Vab_id[2]);
        *((SCHAR*)&Vab_id[2]) = -1;
    }
    if ((SCHAR)Vab_id[3] != -1)
    {
        SsVabClose((SHORT)(SCHAR)Vab_id[3]);
        *((SCHAR*)&Vab_id[3]) = -1;
    }
    if ((G.pRoom)->pVh0 == (ULONG*)0x0)
    {
        RoomVbSize = 0;
        return;
    }
    Reverb_flg = (G.pRoom)->Reverb_lv << 2;
    RoomVbSize = ((VabHdr*)(G.pRoom)->pVh0)->fsize;
    RoomVbSize -= 0xA20 + (((VabHdr*)(G.pRoom)->pVh0)->ps << 9);
    RoomVbSize &= ~0xF;
    pEdt_adr[2] = pEdt_adr[5] = (EDT_TABLE_WORK*)(G.pRoom)->pEdt0;
    pVh_tbl[2] = (G.pRoom)->pVh0;
    do
    {
        Task_sleep(1);
        sts = SsVabTransCompleted(0);
    } while (sts == 0);
    sts = SsVabOpenHeadSticky((UCHAR*)pVh_tbl[2], 2, 0x14440);
    Vab_id[2] = (CHAR)sts;
    if ((SCHAR)Vab_id[2] == -1)
    {
        retry_cnt++;
        Snd_vab_close(2, 0);
        if (retry_cnt == 8) goto room_load_done;
        goto retry;
    }
    retry_cnt = 0;
    sts = SsVabTransBody((UCHAR*)(G.pRoom)->pVb0, (SHORT)(SCHAR)Vab_id[2]);
    if (sts == -1)
    {
        trans_cnt++;
        Snd_vab_close((INT)(SCHAR)Vab_id[2], 0x14440);
        if (trans_cnt != 8) goto retry;
room_load_done:
        Task_sleep(1);
        return;
    }
    Cd_watchdog_cnt = 0;
    while (sts = SsVabTransCompleted(0), sts == 0)
    {
        Snd_cd_watchdog();
        Task_sleep(1);
    }
    Task_sleep(1);
    Snd_cd_on = 0;
    return;
}

VOID Snd_sys_enem_set(VOID)
{
    SHORT sts;
    ULONG cd_ret;
    ULONG snd_buf;
    UINT enem_type_no;
    INT retry_cnt;

    Snd_cd_on = 1;
    retry_cnt = 0;
retry:
    Task_sleep(1);
    SpuSetTransferMode(0);
    enem_type_no = (UINT)G.Em_se_set_no;
    snd_buf = 0x14440;
    snd_buf += RoomVbSize;
    if ((SCHAR)Vab_id[3] != -1)
    {
        SsVabClose((SHORT)(SCHAR)Vab_id[3]);
        *((SCHAR*)&Vab_id[3]) = -1;
    }
    if (enem_type_no == 0xFF) return;
    pEdt_adr[3] = (EDT_TABLE_WORK*)0x801F8E10;    // Enemy_edt, fixed RAM
    Cd.Fsize = EnemSE_floc[enem_type_no * 2].size;
    Cd.Fno = ENEMSE_VBS;
    Cd.Fsector = ((UINT)floc[ENEMSE_VBS].sector + (UINT)floc[ENEMSE_VBS].sec_high * 0x10000) +
                 ((UINT)EnemSE_floc[enem_type_no * 2].sector + (UINT)EnemSE_floc[enem_type_no * 2].sec_high * 0x10000);
    Cd.Fsum = EnemSE_floc[enem_type_no * 2].sum;
    cd_ret = Cd_read(ENEMSE_VBS, (ULONG*)0x801F8E10, 3, (UCHAR*)"              ENEM EDT");    // Enemy_edt, fixed RAM
    pVh_tbl[3] = (ULONG*)((UCHAR*)0x801F8E10 + EDT_VAB_OFS((UCHAR*)0x801F8E10, cd_ret));    // Enemy_edt, fixed RAM
    do
    {
        Task_sleep(1);
        sts = SsVabTransCompleted(0);
    } while (sts == 0);
    sts = SsVabOpenHeadSticky((UCHAR*)pVh_tbl[3], 3, snd_buf);
    Vab_id[3] = (CHAR)sts;
    if ((SCHAR)Vab_id[3] == -1)
    {
        retry_cnt++;
        Snd_vab_close(3, 0);
        if (retry_cnt == 8)
        {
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
    snd_buf = Cd_read_s(ENEMSE_VBS, 1, (ULONG*)0x801BFA14, (INT)(SCHAR)Vab_id[3], (UCHAR*)"              ENEM VBD");    // 0x801BFA14 is the Font_tim_buf scratch buffer
    if (snd_buf != 0xFFFFFFFF)
    {
        Pl_set_packet();
        Task_sleep(1);
        Snd_cd_on = 0;
        return;
    }
    goto retry;
}

VOID Snd_sys_pset(VOID)
{
    SHORT sts;

    if ((SCHAR)Vab_id[2] != -1)
    {
        SsVabClose((SHORT)(SCHAR)Vab_id[2]);
        *((SCHAR*)&Vab_id[2]) = -1;
    }
    pEdt_adr[2] = pEdt_adr[5] = (EDT_TABLE_WORK*)(G.pRoom)->pEdt0;
    pVh_tbl[2] = (G.pRoom)->pVh0;
    do
    {
        sts = SsVabFakeHead((UCHAR*)pVh_tbl[2], 2, 0x14440);
        Vab_id[2] = (CHAR)sts;
    } while ((SCHAR)Vab_id[2] == -1);
    do
    {
        sts = SsVabFakeBody((SHORT)(SCHAR)Vab_id[2]);
        Vab_id[2] = (CHAR)sts;
    } while ((SCHAR)Vab_id[2] == -1);
    return;
}

VOID Snd_bgm_data(USHORT* pTbl)
{
    USHORT* pDst;
    USHORT* pSrc;
    INT cnt0;

    cnt0 = 0x8E;
    pDst = (USHORT*)&G.SaveData.F_atari;
    pSrc = pTbl + 0x8E;
    do
    {
        pDst = pDst + -1;
        pSrc = pSrc + -1;
        cnt0 = cnt0 + -1;
        *pDst = *pSrc;
    } while (cnt0 != 0);
    return;
}

VOID Snd_bgm_set(VOID)
{
    UCHAR bgm_Main;
    USHORT bgm_Sub;
    BOOL changed;
    SCHAR res;
    USHORT vol16;

    if ((G.System_flg & SYS_DEMO_MODE) == 0)
    {
        pBgm = &Bgm_room_tbl[nroom[G.SaveData.Stage_no]];
        pBgm = pBgm + G.SaveData.Room_no;
        bgm_Main = pBgm->Main;
        bgm_Sub = pBgm->Sub;
        if (Snd_fade_state != 0)
        {
            do
            {
                Task_sleep(1);
            } while (Snd_fade_state != 0);
        }
        if ((bgm_Main & 0x3F) != (Bgm.Main & 0x3F))
        {
            changed = 1;
            res = Snd_bgm_main();
            if (res != 0)
            {
                Seq_ctr[0].Ctrl = 0xFF;
            }
            else
            {
                Seq_ctr[0].Ctrl = bgm_Main >> 6;
            }
        }
        else
        {
            changed = 0;
            if (bgm_Main >> 6 != 0)
            {
                if ((Seq_ctr[0].Flg != 0) && (Seq_ctr[0].Flg != 0xFF))
                {
                    SsSeqSetDecrescendo((SHORT)(SCHAR)Seq_ctr[0].Seq_no, 0x7F, 0x5A);
                    Seq_ctr[0].Flg = 15;
                }
            }
            else if (Seq_ctr[0].Flg == 2)
            {
                if (-1 < (SCHAR)Seq_ctr[0].Seq_no)
                {
                    SsSeqPlay((SHORT)(SCHAR)Seq_ctr[0].Seq_no, 0, 1);
                    vol16 = (USHORT)
                            ((((INT)Seq_ctr[0].Vol.left * (INT)Volume_Bgm) / 100) * 0x10000 >> 0x10);
                    SsSeqSetVol((SHORT)(SCHAR)Seq_ctr[0].Seq_no, vol16, vol16);
                }
                Seq_ctr[0].Ctrl = 0;
            }
        }
        if (((bgm_Sub & 0x3F) != (Bgm.Sub & 0x3F)) || (changed == 1))
        {
            res = Snd_bgm_sub();
            if (res != 0)
            {
                Seq_ctr[1].Ctrl = 0xFF;
                Seq_ctr[2].Ctrl = 0xFF;
            }
            else
            {
                Seq_ctr[1].Ctrl = bgm_Sub >> 6 & 1;
                Seq_ctr[2].Ctrl = bgm_Sub >> 7;
            }
        }
        else
        {
            if (((bgm_Sub >> 6 & 1) != 0) && (Seq_ctr[1].Flg != 0))
            {
                SsSeqSetDecrescendo((SHORT)(SCHAR)Seq_ctr[1].Seq_no, 0x7F, 0x5A);
            }
            if (((bgm_Sub >> 7) != 0) && (Seq_ctr[2].Flg != 0))
            {
                SsSeqSetDecrescendo((SHORT)(SCHAR)Seq_ctr[2].Seq_no, 0x7F, 0x5A);
            }
        }
        Bgm = *pBgm;
    }
    return;
}

VOID Snd_bgm_ck(VOID)
{
    INT wait_cnt;

    if ((G.System_flg & SYS_DEMO_MODE) == 0)
    {
        pBgm = &Bgm_room_tbl[nroom[G.SaveData.Stage_no]];
        pBgm = pBgm + G.SaveData.Room_no;
        if ((pBgm->Main & 0x3F) != (Bgm.Main & 0x3F))
        {
            Snd_bgm_fade_ON(90, 22);
        }
        else
        {
            if ((pBgm->Sub & 0x3F) != (Bgm.Sub & 0x3F))
            {
                if ((Seq_ctr[1].Flg == 1) && (SsIsEos((SHORT)(SCHAR)Seq_ctr[1].Seq_no, 0) != 0))
                {
                    SsSeqSetDecrescendo((SHORT)(SCHAR)Seq_ctr[1].Seq_no, 0x7F, 0x5A);
                    Seq_ctr[1].Flg = 50;
                }
                if ((Seq_ctr[2].Flg == 1) && (SsIsEos((SHORT)(SCHAR)Seq_ctr[2].Seq_no, 0) != 0))
                {
                    SsSeqSetDecrescendo((SHORT)(SCHAR)Seq_ctr[2].Seq_no, 0x7F, 0x5A);
                    Seq_ctr[2].Flg = 50;
                }
            }
            wait_cnt = 0x5A;
            do
            {
                wait_cnt--;
                Task_sleep(1);
            } while (wait_cnt != 0);
        }
    }
    return;
}

VOID Snd_bgm_play_ck(VOID)
{
    if ((G.System_flg & SYS_DEMO_MODE) == 0)
    {
        if (((Seq_ctr[0].Ctrl != 0xFF) && (Seq_ctr[0].Ctrl == 0)) && (-1 < (SCHAR)Seq_ctr[0].Seq_no))
        {
            SsSeqReplay((SHORT)(SCHAR)Seq_ctr[0].Seq_no);
            Seq_ctr[0].Flg = 1;
        }
        if (((Seq_ctr[1].Ctrl != 0xFF) && (Seq_ctr[1].Ctrl == 0)) && (-1 < (SCHAR)Seq_ctr[1].Seq_no))
        {
            SsSeqReplay((SHORT)(SCHAR)Seq_ctr[1].Seq_no);
            Seq_ctr[1].Flg = 1;
        }
        if (((Seq_ctr[2].Ctrl != 0xFF) && (Seq_ctr[2].Ctrl == 0)) && (-1 < (SCHAR)Seq_ctr[2].Seq_no))
        {
            SsSeqReplay((SHORT)(SCHAR)Seq_ctr[2].Seq_no);
            Seq_ctr[2].Flg = 1;
        }
    }
    return;
}

LONG Snd_bgm_main(VOID)
{
    register UCHAR* pDatam;
    register UCHAR* pDatam2;
    register UCHAR* pVhm;
    register UCHAR* pVbm;
    register ULONG* pSeqm;
    register ULONG Size;
    register ULONG Retry;
    register ULONG Retry2;
    USHORT vol16;

    if ((G.System_flg & SYS_DEMO_MODE) == 0)
    {
        Snd_cd_on = 1;
        Retry = 0;
        Retry2 = 0;
main_bgm_retry:
        Task_sleep(1);
        SpuSetTransferMode(0);
        MainVbSize = 0;
        if (-1 < (SCHAR)Seq_ctr[0].Seq_no)
        {
            if (Seq_ctr[0].Flg != 0)
            {
                if (SsIsEos((SHORT)(SCHAR)Seq_ctr[0].Seq_no, 0) != 0)
                {
                    SsSeqStop((SHORT)(SCHAR)Seq_ctr[0].Seq_no);
                }
                Seq_ctr[0].Flg = 0;
            }
            SsSeqClose((SHORT)(SCHAR)Seq_ctr[0].Seq_no);
            Seq_ctr[0].Seq_no = -1;
        }
        if ((SCHAR)Vab_id[5] != -1)
        {
            SsVabClose((SHORT)(SCHAR)Vab_id[5]);
            *((SCHAR*)&Vab_id[5]) = -1;
        }
        if (pBgm->Main == 0xFF) return -1;
        if (-1 < (SCHAR)Seq_ctr[1].Seq_no)
        {
            if (Seq_ctr[1].Flg != 0)
            {
                if (SsIsEos((SHORT)(SCHAR)Seq_ctr[1].Seq_no, 0) != 0)
                {
                    SsSeqStop((SHORT)(SCHAR)Seq_ctr[1].Seq_no);
                }
                Seq_ctr[1].Flg = 0;
            }
            SsSeqClose((SHORT)(SCHAR)Seq_ctr[1].Seq_no);
            Seq_ctr[1].Seq_no = -1;
        }
        if (-1 < (SCHAR)Seq_ctr[2].Seq_no)
        {
            if (Seq_ctr[2].Flg != 0)
            {
                if (SsIsEos((SHORT)(SCHAR)Seq_ctr[2].Seq_no, 0) != 0)
                {
                    SsSeqStop((SHORT)(SCHAR)Seq_ctr[2].Seq_no);
                }
                Seq_ctr[2].Flg = 0;
            }
            SsSeqClose((SHORT)(SCHAR)Seq_ctr[2].Seq_no);
            Seq_ctr[2].Seq_no = -1;
        }
        if ((SCHAR)Vab_id[6] != -1)
        {
            SsVabClose((SHORT)(SCHAR)Vab_id[6]);
            *((SCHAR*)&Vab_id[6]) = -1;
        }
        pDatam = G.pFree_work;
        pDatam += 0x10;
        pDatam2 = (UCHAR*)((UINT)pDatam & 0xFFFFFFF0);
        Size = Cd_read((UINT)((USHORT*)Main_bgm)[pBgm->Main & 0x3F], (ULONG*)pDatam2, 1, (UCHAR*)"              MAIN BGM");
        if (Size == 0xFFFFFFFF) return -1;
        pDatam = pDatam2 + Size;
        pDatam -= 4;
        pSeqm = (ULONG*)Bgm_main_vh_buf;
        pSeqm = (ULONG*)(*(ULONG*)pDatam + (ULONG)pSeqm);
        pDatam -= 4;
        pVhm = Bgm_main_vh_buf;
        pVhm = (UCHAR*)(*(ULONG*)pDatam + (ULONG)pVhm);
        pVh_tbl[5] = (ULONG*)pVhm;
        pDatam -= 4;
        pVbm = pDatam2;
        pVbm += *(ULONG*)pDatam;
        Memcpy(Bgm_main_vh_buf, pDatam2, *(ULONG*)pDatam);
        MainVbSize = ((VabHdr*)pVh_tbl[5])->fsize;
        MainVbSize -= 0xA20 + ((UINT)((VabHdr*)pVh_tbl[5])->ps << 9);
        if (MainVbSize > 0x38800)
        {
            MainVbSize = 0x96;
            do
            {
                Task_sleep(1);
                MainVbSize--;
            } while (MainVbSize != 0);
            return -1;
        }
        do
        {
            Task_sleep(1);
        } while (SsVabTransCompleted(0) == 0);
        Vab_id[5] = (CHAR)SsVabOpenHeadSticky(pVhm, 5, 0x42FC0);
        if ((SCHAR)Vab_id[5] == -1)
        {
            Retry++;
            Snd_vab_close(5, 0);
            if (Retry == 8) goto main_bgm_giveup;
            goto main_bgm_retry;
        }
        Retry = 0;
        if (SsVabTransBody(pVbm, (SHORT)(SCHAR)Vab_id[5]) == -1)
        {
            Retry2++;
            Snd_vab_close((INT)(SCHAR)Vab_id[5], 0x42FC0);
            if (Retry2 != 8) goto main_bgm_retry;
main_bgm_giveup:
            Task_sleep(1);
            return;    // returns whatever the last call left in v0 on this path; callers only test for 0
        }
        Cd_watchdog_cnt = 0;
        while (SsVabTransCompleted(0) == 0)
        {
            Snd_cd_watchdog();
            Task_sleep(1);
        }
        Seq_ctr[0].Seq_no = (CHAR)SsSeqOpen(pSeqm, (SHORT)(SCHAR)Vab_id[5]);
        if (-1 < (SCHAR)Seq_ctr[0].Seq_no)
        {
            SsSeqPlay((SHORT)(SCHAR)Seq_ctr[0].Seq_no, 0, 1);
            vol16 = (USHORT)
                    ((((INT)Seq_ctr[0].Vol.left * (INT)Volume_Bgm) / 100) * 0x10000 >> 0x10);
            SsSeqSetVol((SHORT)(SCHAR)Seq_ctr[0].Seq_no, vol16, vol16);
        }
        Seq_ctr[0].Flg = 0;
        Task_sleep(1);
        Snd_cd_on = 0;
        return 0;
    }
}

LONG Snd_bgm_sub(VOID)
{
    register UCHAR* pData;
    register UCHAR* pData2;
    register UCHAR* pVh;
    register UCHAR* pVb;
    register ULONG* pSeq0;
    register ULONG* pSeq1;
    register ULONG Size;
    register ULONG Retry;
    register ULONG Retry2;
    register ULONG snd_buf;
    USHORT vol16;

    if ((G.System_flg & SYS_DEMO_MODE) == 0)
    {
        Snd_cd_on = 1;
        Retry = 0;
        Retry2 = 0;
sub_bgm_retry:
        Task_sleep(1);
        SpuSetTransferMode(0);
        if (-1 < (SCHAR)Seq_ctr[1].Seq_no)
        {
            if (Seq_ctr[1].Flg != 0)
            {
                if (SsIsEos((SHORT)(SCHAR)Seq_ctr[1].Seq_no, 0) != 0)
                {
                    SsSeqStop((SHORT)(SCHAR)Seq_ctr[1].Seq_no);
                }
                Seq_ctr[1].Flg = 0;
            }
            SsSeqClose((SHORT)(SCHAR)Seq_ctr[1].Seq_no);
            Seq_ctr[1].Seq_no = -1;
        }
        if (-1 < (SCHAR)Seq_ctr[2].Seq_no)
        {
            if (Seq_ctr[2].Flg != 0)
            {
                if (SsIsEos((SHORT)(SCHAR)Seq_ctr[2].Seq_no, 0) != 0)
                {
                    SsSeqStop((SHORT)(SCHAR)Seq_ctr[2].Seq_no);
                }
                Seq_ctr[2].Flg = 0;
            }
            SsSeqClose((SHORT)(SCHAR)Seq_ctr[2].Seq_no);
            Seq_ctr[2].Seq_no = -1;
        }
        if ((SCHAR)Vab_id[6] != -1)
        {
            SsVabClose((SHORT)(SCHAR)Vab_id[6]);
            *((SCHAR*)&Vab_id[6]) = -1;
        }
        if (pBgm->Sub == 0xFF) return -1;
        pData = G.pFree_work;
        pData += 0x10;
        pData2 = (UCHAR*)((UINT)pData & 0xFFFFFFF0);
        Size = Cd_read((UINT)((USHORT*)Sub_bgm)[pBgm->Sub & 0x3F], (ULONG*)pData2, 1, (UCHAR*)"              SUB BGM");
        if (Size == 0xFFFFFFFF) return -1;
        pData = pData2 + Size;
        pSeq0 = (ULONG*)Bgm_sub_vh_buf;
        pData -= 8;
        pSeq1 = (ULONG*)Bgm_sub_vh_buf;
        pSeq1 = (ULONG*)(*(ULONG*)pData + (ULONG)pSeq1);
        pData -= 4;
        pVh = (UCHAR*)(*(ULONG*)pData + (ULONG)pSeq0);
        pVh_tbl[6] = (ULONG*)pVh;
        pData -= 4;
        pVb = pData2;
        pVb += *(ULONG*)pData;
        Memcpy(Bgm_sub_vh_buf, pData2, *(ULONG*)pData);
        snd_buf = ((VabHdr*)pVh_tbl[6])->fsize;
        snd_buf -= 0xA20 + ((UINT)((VabHdr*)pVh_tbl[6])->ps << 9);
        snd_buf += MainVbSize;
        if (snd_buf > 0x38800)
        {
            snd_buf = 0x96;
            do
            {
                snd_buf--;
            } while (snd_buf != 0);
            return -1;
        }
        snd_buf = 0x42FC0;
        snd_buf = MainVbSize + snd_buf;
        do
        {
            Task_sleep(1);
        } while (SsVabTransCompleted(0) == 0);
        Vab_id[6] = (CHAR)SsVabOpenHeadSticky(pVh, 6, snd_buf);
        if ((SCHAR)Vab_id[6] == -1)
        {
            Retry++;
            Snd_vab_close(6, 0);
            if (Retry == 8) goto sub_bgm_giveup;
            goto sub_bgm_retry;
        }
        Retry = 0;
        if (SsVabTransBody(pVb, (SHORT)(SCHAR)Vab_id[6]) == -1)
        {
            Retry2++;
            Snd_vab_close((INT)(SCHAR)Vab_id[6], snd_buf);
            if (Retry2 != 8) goto sub_bgm_retry;
sub_bgm_giveup:
            Task_sleep(1);
            return;    // returns whatever the last call left in v0 on this path; callers only test for 0
        }
        Cd_watchdog_cnt = 0;
        while (SsVabTransCompleted(0) == 0)
        {
            Snd_cd_watchdog();
            Task_sleep(1);
        }
        Seq_ctr[1].Seq_no = (CHAR)SsSeqOpen(pSeq0, (SHORT)(SCHAR)Vab_id[6]);
        if (-1 < (SCHAR)Seq_ctr[1].Seq_no)
        {
            SsSeqPlay((SHORT)(SCHAR)Seq_ctr[1].Seq_no, 0, 1);
            vol16 = (USHORT)
                    ((((INT)Seq_ctr[1].Vol.left * (INT)Volume_Bgm) / 100) * 0x10000 >> 0x10);
            SsSeqSetVol((SHORT)(SCHAR)Seq_ctr[1].Seq_no, vol16, vol16);
        }
        Seq_ctr[2].Seq_no = (CHAR)SsSeqOpen(pSeq1, (SHORT)(SCHAR)Vab_id[6]);
        if (-1 < (SCHAR)Seq_ctr[2].Seq_no)
        {
            SsSeqPlay((SHORT)(SCHAR)Seq_ctr[2].Seq_no, 0, 1);
            vol16 = (USHORT)
                    ((((INT)Seq_ctr[2].Vol.left * (INT)Volume_Bgm) / 100) * 0x10000 >> 0x10);
            SsSeqSetVol((SHORT)(SCHAR)Seq_ctr[2].Seq_no, vol16, vol16);
        }
        Seq_ctr[1].Flg = 0;
        Seq_ctr[2].Flg = 0;
        Snd_cd_on = 0;
        return 0;
    }
}

VOID Snd_bgm_fade_ON(UCHAR time, UCHAR mode)
{
    if ((G.System_flg & SYS_DEMO_MODE) == 0)
    {
        Snd_fade_state = 1;
        Fade_mode = mode;
        Fade_time = time;
        if (Seq_ctr[0].Flg == 1)
        {
            SsSeqSetDecrescendo((SHORT)(SCHAR)Seq_ctr[0].Seq_no, 0x7F, (UINT)time);
        }
        if (Seq_ctr[1].Flg == 1)
        {
            SsSeqSetDecrescendo((SHORT)(SCHAR)Seq_ctr[1].Seq_no, 0x7F, (UINT)Fade_time);
        }
        if (Seq_ctr[2].Flg == 1)
        {
            SsSeqSetDecrescendo((SHORT)(SCHAR)Seq_ctr[2].Seq_no, 0x7F, (UINT)Fade_time);
        }
    }
    return;
}

static VOID Snd_bgm_fade(VOID)
{
    INT cnt;

    if ((G.System_flg & SYS_DEMO_MODE) == 0)
    {
        switch (Snd_fade_state)
        {
        case 0:
            if (Seq_ctr[0].Flg >= 6)
            {
                if (--Seq_ctr[0].Flg == 5)
                {
                    Seq_ctr[0].Flg = 0;
                    if (SsIsEos(Seq_ctr[0].Seq_no, 0))
                    {
                        SsSeqStop(Seq_ctr[0].Seq_no);
                    }
                }
            }
            if (Seq_ctr[1].Flg >= 6)
            {
                if (--Seq_ctr[1].Flg == 5)
                {
                    Seq_ctr[1].Flg = 0;
                    if (SsIsEos(Seq_ctr[1].Seq_no, 0))
                    {
                        SsSeqStop(Seq_ctr[1].Seq_no);
                    }
                }
            }
            if (Seq_ctr[2].Flg >= 6)
            {
                if (--Seq_ctr[2].Flg == 5)
                {
                    Seq_ctr[2].Flg = 0;
                    if (SsIsEos(Seq_ctr[2].Seq_no, 0))
                    {
                        SsSeqStop(Seq_ctr[2].Seq_no);
                    }
                }
            }
            break;
        case 1:
            Fade_time--;
            if (Fade_mode == 0x18)
            {
                Main_vol.left = Main_vol.left * 98 / 100;
                Main_vol.right = Main_vol.right * 98 / 100;
                SsSetMVol(Main_vol.left, Main_vol.right);
            }
            if (Fade_time == 1)
            {
                cnt = 3;
                do
                {
                    cnt--;
                    if (Seq_ctr[cnt].Flg != 0)
                    {
                        Seq_ctr[cnt].Flg = 0;
                        if (SsIsEos(Seq_ctr[cnt].Seq_no, 0))
                        {
                            SsSeqStop(Seq_ctr[cnt].Seq_no);
                        }
                    }
                } while (cnt != 0);
                if (Fade_mode == 0x18)
                {
                    *(LONG*)&Main_vol = 0x7F007F;
                    SsSetMVol(Main_vol.left, Main_vol.right);
                }
                Snd_fade_state = 2;
            }
            break;
        case 2:
            SsUtAllKeyOff(0);
            while (SpuClearReverbWorkArea(3) == -1)
            {
            }
            Fade_time = 0;
            Snd_fade_state = 0;
            break;
        }
    }
}

// VAB header view used by Snd_bgm_ctr (ProgAtr[] is 0x10 bytes each, program numbers are 1-based).
typedef struct
{
    UCHAR Unk_00;       // +0x00 unused
    UCHAR Mvol;         // +0x01 program volume
    UCHAR Unk_02[2];    // +0x02 unused
    UCHAR Pan;          // +0x04 program pan
    UCHAR Unk_05[11];   // +0x05 unused
} SND_PROG_ATR;

typedef struct
{
    UCHAR Unk_00[0x18];       // +0x00 unused
    UCHAR Mvol;               // +0x18 main volume
    UCHAR Pan;                // +0x19 main pan
    UCHAR Unk_1a[6];          // +0x1A unused
    SND_PROG_ATR Prog[16];    // +0x20 per-program attribute table
} SND_VAB_HDR;

VOID Snd_bgm_ctr(ULONG code)
{
    USHORT vol16;
    UCHAR ch;
    UCHAR cmd;
    UCHAR idx;
    UCHAR vol;
    UCHAR pan;
    ULONG* pVh;
    SND_PROG_ATR* pVh_prog;

    if ((G.System_flg & SYS_DEMO_MODE) != 0)
    {
        return;
    }
    ch = code >> 0x1C;
    cmd = code >> 0x18 & 0xF;
    idx = code >> 0x10;
    vol = code >> 8;
    pan = code;
    if (Seq_ctr[ch].Ctrl == 0xFF)
    {
        return;
    }
    if (Seq_ctr[ch].Seq_no == -1)
    {
        return;
    }
    if (ch != 0)
    {
        pVh = pVh_tbl[6];
    }
    else
    {
        pVh = pVh_tbl[5];
    }
    switch (cmd)
    {
    // the jump table has an entry for index 0; it leads to the same exit as the end of the switch
    case 0:
        break;
    case 1:
        vol16 = (USHORT)
                ((((INT)Seq_ctr[ch].Vol.left * (INT)Volume_Bgm) / 100) * 0x10000 >> 0x10);
        SsSeqSetVol(Seq_ctr[ch].Seq_no, vol16, vol16);
        SsSeqPlay(Seq_ctr[ch].Seq_no, 1, 1);
        Seq_ctr[ch].Flg = 1;
        break;
    case 2:
        if (Seq_ctr[ch].Flg == 0)
        {
            break;
        }
        if (SsIsEos(Seq_ctr[ch].Seq_no, 0) != 0)
        {
            SsSeqSetVol(Seq_ctr[ch].Seq_no, 0, 0);
            SsSeqStop(Seq_ctr[ch].Seq_no);
        }
        Seq_ctr[ch].Flg = 2;
        break;
    case 3:
        vol16 = (USHORT)
                ((((INT)Seq_ctr[ch].Vol.left * (INT)Volume_Bgm) / 100) * 0x10000 >> 0x10);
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
        SsSeqSetDecrescendo(Seq_ctr[ch].Seq_no, 0x7F, 0x5A);
        Seq_ctr[ch].Flg = 50;
    }
    if (vol != 0)
    {
        vol--;
        pVh_prog = ((SND_VAB_HDR*)pVh)->Prog;
        if (idx != 0)
        {
            pVh_prog[idx - 1].Mvol = vol;
        }
        else
        {
            ((SND_VAB_HDR*)pVh)->Mvol = vol;
        }
    }
    if (pan != 0)
    {
        pVh_prog = ((SND_VAB_HDR*)pVh)->Prog;
        if (idx != 0)
        {
            pVh_prog[idx - 1].Pan = pan - 1;
        }
        else
        {
            ((SND_VAB_HDR*)pVh)->Pan = pan - 1;
        }
    }
    return;
}

VOID Snd_bgm_tbl_set(ULONG code)
{
    BGMCTR* pTbl;

    pTbl = &Bgm_room_tbl[PANVT[(code >> 0x18) + 0x7F]];
    // BGMCTR is 2 bytes: entry n starts at byte offset n << 1, with n = (code >> 16) & 0xFF.
    *(SHORT*)((UCHAR*)pTbl + ((code >> 0x10 & 0xFF) << 1)) = (SHORT)code;
    return;
}

/* Sound-effect request record: 0x20 bytes, one per SE channel. sel_no holds 24 of them;
   channel ch_idx is at sel_no + ch_idx * 0x20. */
typedef struct
{
    CHAR active;        // +0x00 channel active flag
    CHAR se_no;         // +0x01 SE number
    UCHAR Unk_02[2];    // +0x02 not read by Snd_se_call
    SHORT vab_type;     // +0x04 vab type (read as INT, SHORT and USHORT views)
    SHORT Pno;          // +0x06 program number, SsUtKeyOn arg 2
    SHORT Tno;          // +0x08 tone number, SsUtKeyOn arg 3
    SHORT note;         // +0x0A note, SsUtKeyOn arg 4
    SHORT Unk_0c;       // +0x0C fine tune, SsUtKeyOn arg 5
    USHORT pan_left;    // +0x0E pan volume left
    USHORT pan_right;   // +0x10 pan volume right
    SHORT flg_3D;       // +0x12 0 = use pan, else Snd_se_3D flag
    LONG Pos_x;         // +0x14 position x for Snd_se_3D
    LONG Pos_y;         // +0x18 position y
    LONG Pos_z;         // +0x1C position z
} SND_SEL_REC;

VOID Snd_se_stad(ULONG bits, VECTOR* pVec)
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
    register VagAtr* pVag;
    register UCHAR* pVh;
    register EDT_TABLE_WORK* pEdt_ent;
    register ULONG ofs_a;
    register SND_SEL_REC* pRec;

    bank = bits >> 24;
    if (((SCHAR*)Vab_id)[bank] == -1) return;
    vab_type = ((SCHAR*)Vab_id)[bank];
    SENo_b = (bits >> 16) & 0xFF;
    flg3d = bits & 0xFF;
    pEdt_ent = pEdt_adr[bank];
    pEdt_ent += SENo_b;
    if (*(LONG*)pEdt_ent == -1) return;
    if (pEdt_ent->id_check & 0x80)
    {
        vab_type = pEdt_ent->id_check & 0x7F;
    }
    pVh = (UCHAR*)pVh_tbl[bank];
    vch = pEdt_ent->monopoly & 0x1F;
    Tno = pEdt_ent->tone_pri >> 4;
    extra_cnt = pEdt_ent->monopoly >> 5;
    Pno = pEdt_ent->pan_prog & 0x7F;
    pVag = (VagAtr*)(pVh + ((Pno << 9) + ({ (Tno << 5) + 0x820; })));
    pri_lo = pEdt_ent->tone_pri & 0xF;
    if (vab_type == 4 && SENo_b >= 4)
    {
        pVag->mode &= ~4;
    }
    else if (vab_type == 2)
    {
        if ((pVag->mode & 4) && Reverb_flg)
        {
            pVag->mode |= Reverb_flg;
        }
        else
        {
            pVag->mode &= ~4;
        }
    }
    else
    {
        if (Reverb_flg && vab_type)
        {
            pVag->mode |= Reverb_flg;
        }
        else
        {
            pVag->mode &= ~4;
        }
    }
    vab_flg = pVag->mode;
    if (Snd_se_pri_ck((UCHAR)vch, pri_lo)) return;

    ofs_a = 1;
    Se_pri[vch].Pri = pri_lo & 7;
    Se_pri[vch].Vch = vch;
    pRec = (SND_SEL_REC*)sel_no + vch;
    do { pRec->se_no = SENo_b; } while (0);
    pRec->active = ofs_a;
    pRec->vab_type = vab_type;
    do
    {
        pRec->Pno = Pno;
        pRec->Tno = Tno;
    } while (0);
    pRec->note = pVag->min;
    pRec->Unk_0c = pVag->shift;
    pRec->pan_left = pVag->vol;
    pRec->pan_right = pVag->vol;
    pRec->Pos_x = pVec->vx;
    pRec->Pos_y = pVec->vy;
    pRec->Pos_z = pVec->vz;
    pRec->flg_3D = flg3d;
    while (extra_cnt)
    {
        extra_cnt--;
        vch++;
        Tno++;
        pVh = (UCHAR*)pVh_tbl[bank];
        ofs_a = (Tno << 5) + 0x820;
        pVag = (VagAtr*)(pVh + ((Pno << 9) + ofs_a));
        pVag->mode = vab_flg;
        Se_pri[vch].Pri = pri_lo & 7;
        Se_pri[vch].Vch = vch;
        pRec = (SND_SEL_REC*)sel_no + vch;
        pRec->se_no = SENo_b;
        pRec->active = 1;
        pRec->vab_type = vab_type;
        pRec->Pno = Pno;
        pRec->Tno = Tno;
        pRec->note = pVag->min;
        pRec->Unk_0c = pVag->shift;
        pRec->pan_left = pVag->vol;
        pRec->pan_right = pVag->vol;
        pRec->Pos_x = pVec->vx;
        pRec->Pos_y = pVec->vy;
        pRec->Pos_z = pVec->vz;
        pRec->flg_3D = flg3d;
    }
}

VOID Snd_se_enem(UCHAR SENo, ENEMY_WORK* pEm)
{
    register ULONG Pno;
    register ULONG Tno;
    register ULONG extra_cnt;
    register ULONG vch;
    register ULONG pri_lo;
    register LONG vab_type;
    register VagAtr* pVag;
    register EDT_TABLE_WORK* pEdt_ent;
    register ULONG ofs_a;
    register SND_SEL_REC* pRec;

    if (pEm->Be_flg & 0x2000)
    {
        SENo += 0x10;
    }
    pEdt_ent = pEdt_adr[3];
    vab_type = ((SCHAR*)Vab_id)[3];
    pEdt_ent += SENo;
    if (*(LONG*)pEdt_ent == -1 || vab_type == -1) return;
    if (pEdt_ent->id_check & 0x80)
    {
        vab_type = pEdt_ent->id_check & 0x7F;
    }
    pri_lo = pEdt_ent->tone_pri & 0xF;
    vch = pEdt_ent->monopoly & 0x1F;
    if (Snd_se_pri_ck((UCHAR)vch, pri_lo)) return;
    pRec = (SND_SEL_REC*)pVh_tbl[3];
    Pno = pEdt_ent->pan_prog & 0x7F;
    Tno = pEdt_ent->tone_pri >> 4;
    extra_cnt = pEdt_ent->monopoly >> 5;
    ofs_a = (Tno << 5) + 0x820;
    pVag = (VagAtr*)((UCHAR*)pRec + ((Pno << 9) + ofs_a));
    if (Reverb_flg)
    {
        pVag->mode |= Reverb_flg;
    }
    else
    {
        pVag->mode &= ~4;
    }
    Se_pri[vch].Pri = pri_lo & 7;
    Se_pri[vch].Vch = vch;
    pRec = (SND_SEL_REC*)sel_no + vch;
    pRec->se_no = SENo;
    pRec->active = 1;
    pRec->vab_type = vab_type;
    pRec->Pno = Pno;
    pRec->Tno = Tno;
    pRec->note = pVag->min;
    pRec->Unk_0c = pVag->shift;
    pRec->pan_left = pVag->vol;
    pRec->pan_right = pVag->vol;
    pRec->Pos_x = pEm->Pos_x;
    pRec->Pos_y = pEm->Pos_y;
    pRec->Pos_z = pEm->Pos_z;
    pRec->flg_3D = 1;
    while (extra_cnt)
    {
        extra_cnt--;
        vch++;
        Tno++;
        pRec = (SND_SEL_REC*)pVh_tbl[3];
        ofs_a = (Tno << 5) + 0x820;
        pVag = (VagAtr*)((UCHAR*)pRec + ((Pno << 9) + ofs_a));
        if (Reverb_flg)
        {
            pVag->mode |= Reverb_flg;
        }
        else
        {
            pVag->mode &= ~4;
        }
        Se_pri[vch].Pri = pri_lo & 7;
        Se_pri[vch].Vch = vch;
        pRec = (SND_SEL_REC*)sel_no + vch;
        pRec->se_no = SENo;
        pRec->active = 1;
        pRec->vab_type = vab_type;
        pRec->Pno = Pno;
        pRec->Tno = Tno;
        pRec->note = pVag->min;
        pRec->Unk_0c = pVag->shift;
        pRec->pan_left = pVag->vol;
        pRec->pan_right = pVag->vol;
        pRec->Pos_x = pEm->Pos_x;
        pRec->Pos_y = pEm->Pos_y;
        pRec->Pos_z = pEm->Pos_z;
        pRec->flg_3D = 1;
    }
}


// Floor_check is called undeclared (implicit int), so its UCHAR result is used without a byte mask.
#define FLOOR_CHECK_INT(x, z, n)    (((INT (*)(LONG, LONG, ULONG))Floor_check)((x), (z), (n)))

VOID Snd_se_walk(no, lr, pEm)
USHORT no;
USHORT lr;
ENEMY_WORK* pEm;
{
    register USHORT kutu;
    register ULONG Pno;
    register ULONG Tno;
    register ULONG Sch;
    register ULONG Pri;
    register LONG Vid;
    SVECTOR stsvec;
    register UCHAR* pVh;
    register VagAtr* pVag;
    register EDT_TABLE_WORK* pSseff;
    register SND_SEL_REC* pReq;
    register PARTS_W* pParts;
    USHORT floor_mask;

    if (pEm->Id == 0x0D)
    {
        Sch = (lr != 4);
        pSseff = pEdt_adr[4];
        Vid = ((SCHAR*)Vab_id)[4];
        kutu = 11;
        pVh = (UCHAR*)pVh_tbl[4];
    }
    else
    {
        kutu = FLOOR_CHECK_INT(pEm->Pos_x, pEm->Pos_z, pEm->nFloor);
        pSseff = pEdt_adr[2];
        Vid = ((SCHAR*)Vab_id)[2];
        pVh = (UCHAR*)pVh_tbl[2];
        if (pEm->Id >= 0x10)
        {
            Sch = (lr == 4) ? 2 : 3;
        }
        else
        {
            Sch = (lr != 4);
        }
    }
    if (pEm->Water)
    {
        kutu = 0x1A;
        pParts = pEm->pSin_parts_ptr;
        pSseff = pEdt_adr[2];
        Vid = ((SCHAR*)Vab_id)[2];
        pParts++;
        pVh = (UCHAR*)pVh_tbl[2];
        stsvec.vy = pEm->Water - pParts->Workm.t[1];
        if (lr == 4)
        {
            stsvec.vz = -0xA0;
        }
        else
        {
            stsvec.vz = 0xA0;
        }
        if (pEm->Id == 0x0F)
        {
            if (stsvec.vy < 500)
            {
                pVag = (VagAtr*)1;    // keeps step number 1 in the register pVag gets later
                if (no == 0)
                {
                    Pad_vib_fade_set(1, 0x82, 0x64, 0);
                    Pad_vib_fade_set(9, 0x55, 0x0A, 1);
                }
                if (no == (ULONG)pVag)
                {
                    Pad_vib_fade_set(3, 0x32, 0x64, 0);
                    Pad_vib_fade_set(5, 0x55, 0, 3);
                }
            }
            stsvec.vy += 100;
            if (no == 0)
            {
                stsvec.vx = 100;
                Esp_call(0x1A000E00, G.Player.Cdir_y, &pParts->Workm, &stsvec);
                stsvec.vx = 0;
                Esp_call(0x1A000C00, G.Player.Cdir_y + 0x400, &pParts->Workm, &stsvec);
                Esp_call(0x1A000C00, G.Player.Cdir_y + 0xC00, &pParts->Workm, &stsvec);
            }
            if (no == 1)
            {
                stsvec.vx = 300;
                Esp_call(0x1A001200, G.Player.Cdir_y, &pParts->Workm, &stsvec);
                stsvec.vx = 0;
                Esp_call(0x1A000E00, G.Player.Cdir_y + 0x400, &pParts->Workm, &stsvec);
                Esp_call(0x1A000E00, G.Player.Cdir_y + 0xC00, &pParts->Workm, &stsvec);
            }
        }
        else
        {
            if (stsvec.vy < 1200 && pEm->Id < 0x10)
            {
                if (no == 0)
                {
                    Pad_vib_fade_set(1, 0x82, 0x64, 0);
                    Pad_vib_fade_set(9, 0x55, 0x0A, 1);
                }
                if (no == 1)
                {
                    Pad_vib_fade_set(3, 0x32, 0x64, 0);
                    Pad_vib_fade_set(5, 0x55, 0x0A, 3);
                }
            }
            if (no == 0)
            {
                stsvec.vx = 200;
                Esp_call(0x1A000E00, G.Player.Cdir_y, &pParts->Workm, &stsvec);
                stsvec.vx = 0;
                Esp_call(0x1A000C00, G.Player.Cdir_y + 0x400, &pParts->Workm, &stsvec);
                Esp_call(0x1A000C00, G.Player.Cdir_y + 0xC00, &pParts->Workm, &stsvec);
            }
            if (no == 1)
            {
                stsvec.vx = 600;
                Esp_call(0x1A001600, G.Player.Cdir_y, &pParts->Workm, &stsvec);
                stsvec.vx = 0;
                Esp_call(0x1A001100, G.Player.Cdir_y + 0x400, &pParts->Workm, &stsvec);
                Esp_call(0x1A001100, G.Player.Cdir_y + 0xC00, &pParts->Workm, &stsvec);
            }
        }
    }
    floor_mask = kutu & 0x7F;
    if (pEm->pOn_om)
    {
        no = 6;
    }
    else
    {
        no += floor_mask;
    }
    pSseff += no;
    if (*(LONG*)pSseff == -1 || Vid == -1) return;
    Pri = pSseff->tone_pri & 0xF;
    Pri--;
    if (Snd_se_pri_ck(Sch, Pri & 0xFF))
    {
        Sch = 0x17;
    }
    Pno = pSseff->pan_prog & 0x7F;
    Tno = pSseff->tone_pri >> 4;
    // GNU statement expression keeps Pno << 9 ahead of Tno << 5
    pVag = (VagAtr*)(pVh + ((Pno << 9) + ({ (Tno << 5) + 0x820; })));
    if (Reverb_flg)
    {
        pVag->mode |= Reverb_flg;
    }
    else
    {
        pVag->mode &= ~4;
    }
    Se_pri[Sch].Pri = Pri & 7;
    Se_pri[Sch].Vch = Sch;
    pReq = (SND_SEL_REC*)sel_no + Sch;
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

VOID Snd_se_call(VOID)
{
    register ULONG cnt;
    register SND_SEL_REC* pR;
    register LONG Status;
    SpuVoiceAttr Attr;    // unused, reserves 0x40 bytes of frame
    SHORT Vol_l;
    SHORT Vol_r;

    cnt = 24;
    pR = (SND_SEL_REC*)sel_no + cnt;
    do
    {
        pR--;
        cnt--;
        if (pR->active)
        {
            if (pR->flg_3D)
            {
                Snd_se_3D((VECTOR*)&pR->Pos_x, pR->flg_3D);
                if (*(LONG*)&pR->vab_type == 1)
                {
                    Pan_vol.left += 10;
                    if (Pan_vol.left > 0x7F)
                    {
                        Pan_vol.left = 0x7F;
                    }
                    Pan_vol.right += 10;
                    if (Pan_vol.right > 0x7F)
                    {
                        Pan_vol.right = 0x7F;
                    }
                }
            }
            else
            {
                Pan_vol.left = pR->pan_left;
                Pan_vol.right = pR->pan_right;
            }
            if (Volume_Se)
            {
                Pan_vol.left = Pan_vol.left * Volume_Se / 100;
                Pan_vol.right = Pan_vol.right * Volume_Se / 100;
                if (Se_pri[cnt].Vch < 0x10)
                {
                    SsUtKeyOn(pR->vab_type, pR->Pno, pR->Tno, pR->note, pR->Unk_0c, Pan_vol.left, Pan_vol.right);
                    pR->active = 0;
                }
                else if (pR->vab_type == 2 && pR->se_no == 0)
                {
                    SsUtGetDetVVol(Se_pri[cnt].Vch, &Vol_l, &Vol_r);
                    Vol_l = Vol_l * 90 / 100;
                    Vol_r = Vol_r * 90 / 100;
                    SsUtSetDetVVol(Se_pri[cnt].Vch, Vol_l, Vol_r);
                    if (++pR->active == 16)
                    {
                        pR->active = 0;
                    }
                    Se_pri[cnt].Pri = 0;
                }
                else
                {
                    SsUtKeyOnV(Se_pri[cnt].Vch, pR->vab_type, pR->Pno, pR->Tno, pR->note, pR->Unk_0c, Pan_vol.left, Pan_vol.right);
                    pR->active = 0;
                }
            }
            else
            {
                pR->active = 0;
            }
        }
        if (cnt < 0x16)
        {
            Se_pri[cnt].Pri = 0;
        }
        else
        {
            Status = SpuGetKeyStatus(1 << cnt);
            if (Status == 3 || Status == 0)
            {
                Se_pri[cnt].Pri = 0;
            }
        }
    } while (cnt);
    Snd_bgm_fade();
}

UCHAR Snd_se_pri_ck(UCHAR Sv_ch, UCHAR Sv_pri)
{
    BOOL preempt;

    if ((Sv_pri & 7) < Se_pri[Sv_ch].Pri)
    {
        preempt = 1;
    }
    else
    {
        preempt = 0;
        if (Se_pri[Sv_ch].Pri == (Sv_pri & 7))
        {
            if (Sv_pri & 8)
            {
                preempt = 1;
            }
        }
    }
    return preempt;
}

VOID Snd_se_3D(VECTOR* pVec, INT flg_3D)
{
    register LONG ck_flg0;
    register LONG ck_flg1;
    register LONG vol0;
    register LONG vol1;
    register RCUT* pView;
    VECTOR Pos;

    pView = &(G.pRoom)->pRcut[G.SaveData.Cut_no];
    Pos.vx = abs(pView->View_p[0] - pVec->vx);
    Pos.vy = abs(pView->View_p[1] - pVec->vy);
    Pos.vz = abs(pView->View_p[2] - pVec->vz);

    Sesz = SquareRoot0(Pos.vy * Pos.vy + SquareRoot0(Pos.vx * Pos.vx + Pos.vz * Pos.vz) * SquareRoot0(Pos.vx * Pos.vx + Pos.vz * Pos.vz)) / 250;
    if (Sesz > 0x7F)
    {
        Sesz = 0x7F;
    }

    vol0 = Snd_se_dir_ck(pView->View_p[0], pView->View_p[2], pVec->vx, pVec->vz);
    vol1 = Snd_se_dir_ck(pView->View_p[0], pView->View_p[2], pView->View_r[0], pView->View_r[2]);
    vol0 -= Snd_se_dir_ck(0, 0, pView->View_p[0], pView->View_p[2]);
    vol1 -= Snd_se_dir_ck(0, 0, pView->View_p[0], pView->View_p[2]);
    if (vol0 < vol1)
    {
        Sedir = vol0 - (vol1 - 0x1000);
    }
    else
    {
        Sedir = vol0 - vol1;
    }

    if (Sedir == 0 || Sedir == 0x1000 || Sedir == 0x800)
    {
        Pan_vol.left = Pan_vol.right = 0x7F;
    }
    else
    {
        if (Sedir & 0x800)
        {
            ck_flg0 = 1;
            ck_flg1 = 0;
        }
        else
        {
            ck_flg0 = 0;
            ck_flg1 = 1;
        }
        Sedir &= 0x7FF;
        if (Sedir & 0x400)
        {
            Sedir = 0x800 - Sedir;
        }
        Sedir /= 8;
        vol0 = 0x7F;
        vol1 = LRVT[Sedir];
        Pan_vol.right = ck_flg0 * vol1 + ck_flg1 * vol0;
        Pan_vol.left = ck_flg0 * vol0 + ck_flg1 * vol1;
    }
    Sedir2 = Sedir;

    if (Pan_vol.left > PANVT[Sesz])
    {
        Pan_vol.left -= PANVT[Sesz];
    }
    if (Pan_vol.right > PANVT[Sesz])
    {
        Pan_vol.right -= PANVT[Sesz];
    }

    Pos.vx = pVec->vx;
    Pos.vy = pVec->vy - 1500;
    Pos.vz = pVec->vz;

    if (flg_3D != 2 && Sca_ck_line((VECTOR*)pView->View_p, &Pos, 0x8400, 1))
    {
        Pan_vol.left = Pan_vol.left * 65 / 100;
        Pan_vol.right = Pan_vol.right * 65 / 100;
    }
    if (Pan_vol.left > 0x7F)
    {
        Pan_vol.left = 0x7F;
    }
    if (Pan_vol.right > 0x7F)
    {
        Pan_vol.right = 0x7F;
    }
}

SHORT Snd_se_dir_ck(LONG B_x, LONG B_z, LONG T_x, LONG T_z)
{
    SHORT base_ang;
    USHORT ang;
    INT slope;
    INT cang;
    INT dx;
    INT dz;

    dx = T_x - B_x;
    dz = T_z - B_z;
    if (dx != 0)
    {
        slope = dz * 0x1000;
        DIV_S(slope, slope, dx);    // div with zero and overflow break checks
        do { cang = catan(slope); } while (0);
        base_ang = 0x1000;
        if (dx < 0)
        {
            base_ang = 0x800;
        }
        ang = (base_ang - (SHORT)cang) & 0xFFF;
    }
    else
    {
        ang = 0x400;
        if (0 < dz)
        {
            ang = 0xC00;
        }
    }
    return ang;
}

VOID Snd_bgm_pause(INT Resume)
{
    INT i;
    INT pause_flg;
    USHORT Vol;

    pause_flg = 5;
    i = 3;
    do
    {
        i--;
        if (Resume != 0)
        {
            if (Seq_ctr[i].Flg == pause_flg)
            {
                Vol = (USHORT)(((INT)Seq_ctr[i].Vol.left * (INT)Volume_Bgm) / 100);
                SsSeqSetVol((SHORT)(SCHAR)Seq_ctr[i].Seq_no, Vol, Vol);
                SsSeqReplay((SHORT)(SCHAR)Seq_ctr[i].Seq_no);
                Seq_ctr[i].Flg = 1;
            }
        }
        else if ((Seq_ctr[i].Flg == 1) && (SsIsEos((SHORT)(SCHAR)Seq_ctr[i].Seq_no, 0) != 0))
        {
            SsSeqSetVol((SHORT)(SCHAR)Seq_ctr[i].Seq_no, 0, 0);
            SsSeqPause((SHORT)(SCHAR)Seq_ctr[i].Seq_no);
            Seq_ctr[i].Flg = pause_flg;
        }
    } while (i != 0);
    return;
}

VOID Snd_cd_watchdog(VOID)
{
    Cd_watchdog_cnt++;
    if (100 < Cd_watchdog_cnt)
    {
        EnterCriticalSection();
        DeliverEvent(0xF0000009, 0x20);
        ExitCriticalSection();
    }
    return;
}

// ARMSnn_VB names (FILECODE.H), by arms_type_no
USHORT Arms_vbd[20] =
{
    ARMS01_VB, ARMS01_VB, ARMS02_VB, ARMS03_VB,
    ARMS04_VB, ARMS05_VB, ARMS06_VB, ARMS07_VB,
    ARMS08_VB, ARMS09_VB, ARMS0A_VB, ARMS0B_VB,
    ARMS0C_VB, ARMS0D_VB, ARMS0E_VB, ARMS0F_VB,
    ARMS10_VB, ARMS11_VB, ARMS12_VB, ARMS13_VB,
};

// MAINnn_BGM names (FILECODE.H), by pBgm->Main
USHORT Main_bgm[64] =
{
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

// SUB_nn_BGM names (FILECODE.H), by pBgm->Sub
USHORT Sub_bgm[64] =
{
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

UCHAR Reverb_flg;    // room reverb depth, shifted into pVag->mode

SHORT Snd_sys_once;    // sound-system one-time init guard

UCHAR Fade_mode;    // active BGM fade mode

ULONG MainVbSize;    // main BGM VAB body size

ULONG RoomVbSize;    // room VAB body size

SHORT Sedir;    // current 3D SE direction value

SHORT Sedir2;    // last computed 3D SE direction value

UCHAR* BgmSadr;    // unused leftover global; no code references it

UCHAR Bgm_sw;    // unused leftover global; sound calls are guarded by G.System_flg & SYS_DEMO_MODE instead

SndVolume Seqvol[3];    // unused leftover global; no code references it

SndVolume Cd_vol;    // CD audio volume

SEENTRY Se_pri[24];    // per-channel SE priority/voice-channel table

SndVolume Pan_vol;    // current SE pan volume (left/right)

SndVolume Rev_vol;    // reverb volume

BGMCTR Bgm;    // currently playing BGM main/sub id pair

SndVolume RevD_vol;    // reverb depth volume

SndVolume Main_vol;    // BGM main volume

ULONG Snd_cd_on;    // set while a sound-bank CD transfer is in progress

CHAR Seq_table[528];    // SS_SEQ_TABSIZ (176) * 3 sequences * 1 track, the size SsSetTableSize(Seq_table, 3, 1) needs

// Enemy_edt (0xEA8 bytes) is fixed RAM, not a .bss object: Snd_sys_enem_set addresses it through the literal 0x801F8E10.

SCHAR Vab_id[7];    // per-bank VAB slot id (-1 = closed), one per pEdt_adr bank

UCHAR sel_no[0x300];    // 24 SE request records of 0x20 bytes each

ULONG* pVh_tbl[8];    // per-bank VAB header pointers

SEQCTR Seq_ctr[3];    // BGM sequencer channel control (0 = main, 1/2 = sub)

BGMCTR* pBgm;    // current room's BGM table entry

UCHAR Volume_Se;    // SE master volume (percent)

UCHAR Volume_Bgm;    // BGM master volume (percent)
