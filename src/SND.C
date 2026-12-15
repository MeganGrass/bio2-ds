/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\SND.C
 */

#define _SND_C_

#define EM_SUB_TU_RND_ALT_DECL
#define SCE_AT_TU_ALT_DECL

#include "EM\EM_BE.H"
#include "PL\PL_BE.H"
#include "TYPES.H"
#include "VIDEO.H"
#include <KERNEL.H>
#include <LIBDS.H>
#include <LIBGTE.H>
#include <LIBSND.H>
#include <LIBSPU.H>
#include "SND.H"
#include "CD.H"
#include "DOOR.H"
#include "EM_SUB.H"
#include "ESP.H"
#include "JOINT.H"
#include "MAIN.H"
#include "MD_SUB.H"
#include "MONITOR.H"
#include "PAD.H"
#include "PLAYER.H"
#include "ROOM.H"
#include "SCA.H"
#include "SCE_AT.H"
#include "SUB.H"
#include "MATRIX.H"
#include "LIB\DIV_CK.H"
#include "FILE\FILECODE.H"
#include "FLAG\FLAG_SND_MODE.H"
#include "FLAG\FLAG_SYSTEM.H"
#include "MEM_MAP.H"
#include "PL\PL_ID.H"
#include "SCE\SCE_SND.H"

#include "EM\EM_SE_FPOS.H"

// Snd_cd_on is not built for Japanese disc 1
#if !defined(LOCALE_JA_JP) || defined(DISC2)
#define SND_HAS_CD_ON
#endif

#ifndef LOCALE_JA_JP
ULONG Cd_watchdog_cnt = 0;    // frames waited for a VAB transfer, see Snd_cd_watchdog
#endif

// volume of the attenuated side in Snd_se_3D, indexed by the off-axis angle / 8
UCHAR LRVT[128] =
{
    0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7E, 0x7E, 0x7E, 0x7E, 0x7E, 0x7D, 0x7D, 0x7D, 0x7D, 0x7C,   // 0 //
    0x7C, 0x7C, 0x7B, 0x7B, 0x7B, 0x7A, 0x7A, 0x79, 0x79, 0x78, 0x77, 0x76, 0x75, 0x74, 0x73, 0x72,   // 16 //
    0x71, 0x70, 0x6F, 0x6E, 0x6D, 0x6C, 0x6B, 0x6A, 0x69, 0x68, 0x67, 0x66, 0x65, 0x64, 0x63, 0x62,   // 32 //
    0x61, 0x60, 0x5F, 0x5E, 0x5D, 0x5C, 0x5B, 0x5A, 0x59, 0x58, 0x57, 0x56, 0x55, 0x54, 0x53, 0x52,   // 48 //
    0x51, 0x50, 0x4F, 0x4E, 0x4D, 0x4C, 0x4B, 0x4A, 0x49, 0x48, 0x47, 0x46, 0x45, 0x44, 0x43, 0x42,   // 64 //
    0x41, 0x40, 0x3F, 0x3E, 0x3D, 0x3C, 0x3B, 0x3A, 0x39, 0x38, 0x37, 0x36, 0x35, 0x34, 0x33, 0x32,   // 80 //
    0x31, 0x30, 0x2F, 0x2E, 0x2D, 0x2C, 0x2B, 0x2A, 0x29, 0x28, 0x27, 0x26, 0x25, 0x24, 0x23, 0x22,   // 96 //
    0x21, 0x20, 0x1F, 0x1E, 0x1D, 0x1C, 0x1B, 0x1A, 0x19, 0x18, 0x17, 0x16, 0x15, 0x14, 0x13, 0x12    // 112 //
};

// volume subtracted in Snd_se_3D, indexed by the distance index Sesz
UCHAR PANVT[128] =
{
    0x00, 0x02, 0x04, 0x06, 0x08, 0x0A, 0x0C, 0x0E, 0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17,   // 0 //
    0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F, 0x20, 0x21, 0x22, 0x23, 0x23, 0x24, 0x24, 0x25,   // 16 //
    0x25, 0x26, 0x26, 0x27, 0x27, 0x28, 0x28, 0x29, 0x29, 0x29, 0x2A, 0x2A, 0x2A, 0x2B, 0x2B, 0x2B,   // 32 //
    0x2C, 0x2C, 0x2C, 0x2D, 0x2D, 0x2D, 0x2E, 0x2E, 0x2E, 0x2F, 0x2F, 0x2F, 0x30, 0x30, 0x30, 0x31,   // 48 //
    0x31, 0x31, 0x32, 0x32, 0x32, 0x33, 0x33, 0x33, 0x34, 0x34, 0x34, 0x35, 0x35, 0x35, 0x36, 0x36,   // 64 //
    0x36, 0x37, 0x37, 0x37, 0x38, 0x38, 0x38, 0x39, 0x39, 0x39, 0x3A, 0x3A, 0x3A, 0x3B, 0x3B, 0x3B,   // 80 //
    0x3C, 0x3C, 0x3C, 0x3D, 0x3D, 0x3D, 0x3E, 0x3E, 0x3E, 0x3F, 0x3F, 0x3F, 0x40, 0x40, 0x40, 0x41,   // 96 //
    0x41, 0x41, 0x42, 0x42, 0x42, 0x43, 0x43, 0x43, 0x44, 0x44, 0x44, 0x45, 0x45, 0x45, 0x45, 0x46    // 112 //
};

#include "ROOM\ROOM_COUNT.H"

#include "FILE\FILE_SND.H"

UCHAR Fade_rtn;                 // BGM fade state: BGM_FADE_*
EDT_TABLE_WORK* pEdt_adr[6];    // EDT table per bank (SE_BANK_*), zero until loaded; [5] copies the room's
UCHAR Fade_time;                // BGM fade countdown
INT Sesz;                       // 3D SE distance index (0..127)

#include "FILE\FILE_ARMS.H"

#include "FILE\FILE_BGM.H"

UCHAR Reverb_flg;       // room Reverb_lv << 2, ORed into SE tone modes (VagAtr.mode)
SHORT Snd_sys_once;     // cleared by Snd_sys_init_sub, never read
UCHAR Fade_mode;        // mode of the running BGM fade
ULONG MainVbSize;       // main BGM VAB body size
ULONG RoomVbSize;       // room VAB body size
SHORT Sedir;            // 3D SE angle value, set by Snd_se_3D
SHORT Sedir2;           // copy of Sedir, never read
UCHAR* BgmSadr;         // unused
UCHAR Bgm_sw;           // unused
SndVolume Seqvol[3];    // unused
SndVolume Cd_vol;       // CD audio volume
SEENTRY Se_pri[24];     // priority and voice channel per SE channel
SndVolume Pan_vol;      // left and right volume of the SE being keyed
SndVolume Rev_vol;      // reverb volume (SsSetRVol)
BGMCTR Bgm;             // BGMCTR last applied by Snd_bgm_set
SndVolume RevD_vol;     // reverb depth (SsUtSetReverbDepth)
SndVolume Main_vol;     // master volume (SsSetMVol)
#ifdef SND_HAS_CD_ON
ULONG Snd_cd_on;        // set while a sound-bank CD transfer is in progress
#endif
CHAR Seq_table[528];    // sequence table for SsSetTableSize(Seq_table, 3, 1): 176 bytes per sequence
SCHAR Vab_id[7];        // open VAB id per bank, -1 = closed (SE_BANK_*, VAB_BGM_*)
REQUEST Entory[24];     // SE request record per SE channel
ULONG* pVh_tbl[8];      // VAB header pointer per bank, indexed like Vab_id
SEQCTR Seq_ctr[3];      // BGM sequence control: 0 main, 1 and 2 sub
BGMCTR* pBgm;           // BGM entry the loaders read: the room's table entry or a caller's own
UCHAR Volume_Se;        // SE master volume (percent)
UCHAR Volume_Bgm;       // BGM master volume (percent)

VOID Snd_sys_init(VOID)
{
    LONG i; // SpuClearReverbWorkArea result

    Snd_sys_init_sub();
    SsInit();
    SsSetTableSize((CHAR*)Seq_table, 3, 1);
    SsSetTickMode(SND_TICK_MODE);
    SsUtSetReverbType(SS_REV_TYPE_STUDIO_B);
    do
    {
        i = SpuClearReverbWorkArea(SPU_REV_MODE_STUDIO_B);
    } while (i == SPU_ERROR);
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
        // -1 is stored through a signed char pointer
        *((SCHAR*)&Vab_id[Slot]) = -1;
    }
    return;
}

VOID Snd_sys_init2(VOID)
{
    // unsigned counter: CCPSX turns both walks into pointer steps
    ULONG cnt0;    // slot index

    RoomVbSize = 0;
    MainVbSize = 0;
    Reverb_flg = 0;
    // stop and close the sequences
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
    // signed char store: -1 shares the register of the compare, an unsigned store would need 255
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
    INT i; // channel index, counted down

    Fade_rtn = BGM_FADE_IDLE;
    Fade_time = 0;
    Snd_sys_once = 0;
#ifdef SND_HAS_CD_ON
    Snd_cd_on = 0;
#endif
    *(ULONG*)&Main_vol = 0x7F007F;
    *(ULONG*)&Rev_vol = 0x400040;
    *(ULONG*)&RevD_vol = 0x400040;
    *(ULONG*)&Cd_vol = 0x7F007F;
    *((SCHAR*)&Vab_id[SE_BANK_ENEMY]) = -1;
    *((SCHAR*)&Vab_id[SE_BANK_ROOM]) = -1;
    *((SCHAR*)&Vab_id[SE_BANK_ARMS]) = -1;
    *((SCHAR*)&Vab_id[SE_BANK_DOOR]) = -1;
    *((SCHAR*)&Vab_id[VAB_BGM_SUB]) = -1;
    *((SCHAR*)&Vab_id[VAB_BGM_MAIN]) = -1;
    *((SCHAR*)&Vab_id[SE_BANK_CORE]) = -1;
    i = 24;
    do
    {
        i--;
        *(USHORT*)&Se_pri[i] = 0;
        *(ULONG*)((UCHAR*)Entory + i * 0x20) = 0;
        *(ULONG*)((UCHAR*)Entory + i * 0x20 + 4) = 0;
        *(ULONG*)((UCHAR*)Entory + i * 0x20 + 8) = 0;
        *(ULONG*)((UCHAR*)Entory + i * 0x20 + 12) = 0;
        *(ULONG*)((UCHAR*)Entory + i * 0x20 + 16) = 0;
        *(ULONG*)((UCHAR*)Entory + i * 0x20 + 20) = 0;
        *(ULONG*)((UCHAR*)Entory + i * 0x20 + 24) = 0;
        *(ULONG*)((UCHAR*)Entory + i * 0x20 + 28) = 0;
    } while (i != 0);
    pEdt_adr[SE_BANK_DOOR] = (EDT_TABLE_WORK*)DOOR_SND_HEAD_ADDR;
    pEdt_adr[SE_BANK_ARMS] = (EDT_TABLE_WORK*)ARMS_EDT_BUF;
    pEdt_adr[SE_BANK_ROOM_COPY] = 0;
    pEdt_adr[SE_BANK_ENEMY] = 0;
    pEdt_adr[SE_BANK_ROOM] = 0;
    return;
}

VOID Snd_key_off_all(VOID)
{
    INT i;                   // voice index, counted down
    INT Ofs;                 // byte offset of record i in Entory
    ULONG voice_bit;         // SPU voice mask for voice i
    SpuVoiceAttr Voice_info; // only its start address is used

    i = 24;
    do
    {
        i--;
        voice_bit = SPU_KEYCH(i);
        if (SpuGetKeyStatus(voice_bit) != SPU_OFF)
        {
            Voice_info.voice = voice_bit;
            SpuGetVoiceAttr(&Voice_info);
            // sample lies in SPU RAM 0x14441..0x3DC4F, the room and enemy VAB area
            if (Voice_info.addr >= 0x14441 && Voice_info.addr <= 0x3DC4F)
            {
                SpuSetKey(SPU_OFF, voice_bit);
            }
        }
    } while (i != 0);
    // clear Be_flg and flg_3D of every request except Vid 4 / SENo 3; fields are reached by byte offset
    i = 24;
    do
    {
        i--;
        Ofs = i * 32;
        if ((*(SHORT*)((UCHAR*)Entory + Ofs + 4) != 4) || (((UCHAR*)Entory)[Ofs + 1] != 3))
        {
            ((UCHAR*)Entory)[Ofs] = 0;
            *(SHORT*)((UCHAR*)Entory + Ofs + 0x12) = 0;
        }
    } while (i != 0);
    return;
}

VOID Snd_sys_init_sub2(VOID)
{
    INT k; // Seq_ctr index, counted down

    RoomVbSize = 0;
    MainVbSize = 0;
    Bgm.Sub = 0xFF;
    Bgm.Main = 0xFF;
    // two words per entry: 0xFFFFFF00 (Flg 0, Ctrl 0xFF, Seq_no -1, Vab_id -1) and 0x006E006E (Vol)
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
    SsSetSerialAttr(SS_SERIAL_A, SS_MIX, SS_SOFF);
    SsSetSerialVol(SS_SERIAL_A, Cd_vol.left, Cd_vol.right);
    return;
}

VOID Snd_sys_stereo(UCHAR sorm)
{
    DslATV volume[2]; // DsMix attributes; only element 0 is written

    if ((sorm & SOUND_MODE_MONO) != 0)
    {
        Cd_set_stereo(CD_MONO);
        SsSetMono();
        volume[0].val0 = 63;
        volume[0].val1 = 63;
        volume[0].val2 = 63;
        volume[0].val3 = 63;
    }
    else
    {
        Cd_set_stereo(CD_STEREO);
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
    register ULONG Size;   // Cd_read size of the EDH file
    register UCHAR* pData; // EDH load buffer, CORE_EDT_BUF
    register ULONG Retry;  // header open failures, gives up at 8
    register ULONG Retry2; // body transfer failures (SsVabTransBody path), gives up at 8

#ifdef SND_HAS_CD_ON
    Snd_cd_on = 1;
#endif
    Retry = 0;
    Retry2 = 0;
retry:
    Task_sleep(1);
    SpuSetTransferMode(SPU_TRANSFER_BY_DMA);
    if (((SCHAR*)Vab_id)[SE_BANK_CORE] != -1)
    {
        SsVabClose(((SCHAR*)Vab_id)[SE_BANK_CORE]);
        ((SCHAR*)Vab_id)[SE_BANK_CORE] = -1;
    }
    pData = CORE_EDT_BUF;
    pEdt_adr[SE_BANK_CORE] = (EDT_TABLE_WORK*)pData;
    Size = Cd_read(Core_edh[core_type_no], (ULONG*)pData, CD_READ_TASK, (UCHAR*)"              CORE EDH");
    pVh_tbl[SE_BANK_CORE] = (ULONG*)(pData + *(ULONG*)(pData + Size - 8));
    do
    {
        Task_sleep(1);
    } while (SsVabTransCompleted(SS_IMEDIATE) == 0);
    ((SCHAR*)Vab_id)[SE_BANK_CORE] = SsVabOpenHeadSticky((UCHAR*)pVh_tbl[SE_BANK_CORE], SE_BANK_CORE, 0x1020);
    if (((SCHAR*)Vab_id)[SE_BANK_CORE] == -1)
    {
        Retry++;
        Snd_vab_close(4, 0);
        if (Retry == 8) goto give_up;
        goto retry;
    }
    Retry = 0;
    if (sw == 4)
    {
        Cd_read(Core_vbd[core_type_no], (ULONG*)CORE_VB_BUF, CD_READ_VSYNC, (UCHAR*)"              CORE VBD");
        if (SsVabTransBody(CORE_VB_BUF, ((SCHAR*)Vab_id)[SE_BANK_CORE]) == -1)
        {
            Retry2++;
            Snd_vab_close(((SCHAR*)Vab_id)[SE_BANK_CORE], 0x1020);
            if (Retry2 != 8) goto retry;
give_up:
            Task_sleep(1);
            return;    // Snd_cd_on stays set
        }
#ifndef LOCALE_JA_JP
        Cd_watchdog_cnt = 0;
#endif
        while (SsVabTransCompleted(SS_IMEDIATE) == 0)
        {
#ifndef LOCALE_JA_JP
            Snd_cd_watchdog();
#endif
            Task_sleep(1);
        }
    }
    else
    {
        if (Cd_read_s(Core_vbd[core_type_no], CD_STREAM_FILE, VB_STREAM_BUF, ((SCHAR*)Vab_id)[SE_BANK_CORE], (UCHAR*)"              CORE VBD") == -1) goto retry;
        Pl_set_packet();
    }
    Task_sleep(1);
#ifdef SND_HAS_CD_ON
    Snd_cd_on = 0;
#endif
}

VOID Snd_sys_arms_set(UCHAR arms_type_no)
{
    SHORT sts;             // open and transfer status
    ULONG cd_ret;          // Cd_read size, then the Cd_read_s result (0xFFFFFFFF = failed)
    INT vab_off;           // VAB header offset in the EDT
    register ULONG VbSize; // VAB body size, reused as the wait countdown
    register UCHAR* pData; // EDT load buffer, ARMS_EDT_BUF
    INT retry_cnt;         // header open failures, gives up at 8

#ifdef SND_HAS_CD_ON
    Snd_cd_on = 1;
#endif
    retry_cnt = 0;
retry:
    Task_sleep(1);
    SpuSetTransferMode(SPU_TRANSFER_BY_DMA);
    if ((SCHAR)Vab_id[SE_BANK_ARMS] != -1)
    {
        SsVabClose((SHORT)(SCHAR)Vab_id[SE_BANK_ARMS]);
        *((SCHAR*)&Vab_id[SE_BANK_ARMS]) = -1;
    }
    pData = ARMS_EDT_BUF;
    cd_ret = Cd_read((UINT)((USHORT*)Arms_edh)[arms_type_no], (ULONG*)pData, CD_READ_TASK, (UCHAR*)"              ARMS EDT");
    vab_off = EDT_VAB_OFS(pData, cd_ret);
    pVh_tbl[SE_BANK_ARMS] = (ULONG*)(pData + vab_off);
    VbSize = ((VabHdr*)pVh_tbl[SE_BANK_ARMS])->fsize;
    // header size is 0xA10 + ps * 512 here, 0xA20 + ps * 512 in the other loaders
    VbSize -= 0xA10 + ((UINT)((VabHdr*)pVh_tbl[SE_BANK_ARMS])->ps << 9);
    VbSize &= 0xFFFFFFF0;
    if (36000 < VbSize)
    {
        // body too large: wait 150 frames and give up (Snd_cd_on stays set); VbSize is the countdown (saved register across Task_sleep)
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
        sts = SsVabTransCompleted(SS_IMEDIATE);
    } while (sts == 0);
    sts = SsVabOpenHeadSticky((UCHAR*)pVh_tbl[SE_BANK_ARMS], SE_BANK_ARMS, 0xB7A0);
    Vab_id[SE_BANK_ARMS] = (CHAR)sts;
    if ((INT)(SCHAR)Vab_id[SE_BANK_ARMS] == -1)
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
    cd_ret = Cd_read_s((UINT)((USHORT*)Arms_vbd)[arms_type_no], CD_STREAM_FILE, VB_STREAM_BUF, (INT)(SCHAR)Vab_id[SE_BANK_ARMS], (UCHAR*)"              ARMS VBD");
    if (cd_ret != 0xFFFFFFFF)
    {
        Pl_set_packet();
        Task_sleep(1);
#ifdef SND_HAS_CD_ON
        Snd_cd_on = 0;
#endif
        return;
    }
    goto retry;
}

VOID Snd_sys_room_set(VOID)
{
    SHORT sts;     // open and transfer status
    INT retry_cnt; // header open failures, gives up at 8
    INT trans_cnt; // body transfer failures, gives up at 8

#ifdef SND_HAS_CD_ON
    Snd_cd_on = 1;
#endif
    retry_cnt = 0;
    trans_cnt = 0;
retry:
    Task_sleep(1);
    SpuSetTransferMode(SPU_TRANSFER_BY_DMA);
    Snd_key_off_all();
    if ((SCHAR)Vab_id[SE_BANK_ROOM] != -1)
    {
        SsVabClose((SHORT)(SCHAR)Vab_id[SE_BANK_ROOM]);
        *((SCHAR*)&Vab_id[SE_BANK_ROOM]) = -1;
    }
    if ((SCHAR)Vab_id[SE_BANK_ENEMY] != -1)
    {
        SsVabClose((SHORT)(SCHAR)Vab_id[SE_BANK_ENEMY]);
        *((SCHAR*)&Vab_id[SE_BANK_ENEMY]) = -1;
    }
    if ((G.pRoom)->pVh0 == NULL)
    {
        RoomVbSize = 0;
        return;
    }
    Reverb_flg = (G.pRoom)->Reverb_lv << 2;
    RoomVbSize = ((VabHdr*)(G.pRoom)->pVh0)->fsize;
    RoomVbSize -= 0xA20 + (((VabHdr*)(G.pRoom)->pVh0)->ps << 9);
    RoomVbSize &= ~0xF;
    pEdt_adr[SE_BANK_ROOM] = pEdt_adr[SE_BANK_ROOM_COPY] = (EDT_TABLE_WORK*)(G.pRoom)->pEdt0;
    pVh_tbl[SE_BANK_ROOM] = (G.pRoom)->pVh0;
    do
    {
        Task_sleep(1);
        sts = SsVabTransCompleted(SS_IMEDIATE);
    } while (sts == 0);
    sts = SsVabOpenHeadSticky((UCHAR*)pVh_tbl[SE_BANK_ROOM], SE_BANK_ROOM, 0x14440);
    Vab_id[SE_BANK_ROOM] = (CHAR)sts;
    if ((SCHAR)Vab_id[SE_BANK_ROOM] == -1)
    {
        retry_cnt++;
        Snd_vab_close(2, 0);
        if (retry_cnt == 8) goto room_load_done;
        goto retry;
    }
    retry_cnt = 0;
    sts = SsVabTransBody((UCHAR*)(G.pRoom)->pVb0, (SHORT)(SCHAR)Vab_id[SE_BANK_ROOM]);
    if (sts == -1)
    {
        trans_cnt++;
        Snd_vab_close((INT)(SCHAR)Vab_id[SE_BANK_ROOM], 0x14440);
        if (trans_cnt != 8) goto retry;
room_load_done:
        Task_sleep(1);
        return;
    }
#ifndef LOCALE_JA_JP
    Cd_watchdog_cnt = 0;
#endif
    while (sts = SsVabTransCompleted(SS_IMEDIATE), sts == 0)
    {
#ifndef LOCALE_JA_JP
        Snd_cd_watchdog();
#endif
        Task_sleep(1);
    }
    Task_sleep(1);
#ifdef SND_HAS_CD_ON
    Snd_cd_on = 0;
#endif
    return;
}

VOID Snd_sys_enem_set(VOID)
{
    SHORT sts;         // open and transfer status
    ULONG cd_ret;      // Cd_read size of the enemy EDT
    ULONG snd_buf;     // SPU address of the enemy VAB (0x14440 + RoomVbSize), then the Cd_read_s result (0xFFFFFFFF = failed)
    UINT enem_type_no; // enemy SE set from G.Em_se_set_no; 0xFF = none (returns with Snd_cd_on still set)
    INT retry_cnt;     // header open failures, gives up at 8

#ifdef SND_HAS_CD_ON
    Snd_cd_on = 1;
#endif
    retry_cnt = 0;
retry:
    Task_sleep(1);
    SpuSetTransferMode(SPU_TRANSFER_BY_DMA);
    enem_type_no = (UINT)G.Em_se_set_no;
    snd_buf = 0x14440;
    snd_buf += RoomVbSize;
    if ((SCHAR)Vab_id[SE_BANK_ENEMY] != -1)
    {
        SsVabClose((SHORT)(SCHAR)Vab_id[SE_BANK_ENEMY]);
        *((SCHAR*)&Vab_id[SE_BANK_ENEMY]) = -1;
    }
    if (enem_type_no == 0xFF) return;
    pEdt_adr[SE_BANK_ENEMY] = (EDT_TABLE_WORK*)ENEMY_EDT_BUF;
    Cd.Fsize = EnemSE_floc[enem_type_no * 2].size;
    Cd.Fno = ENEMSE_VBS;
    Cd.Fsector = DiscLBA1(floc[ENEMSE_VBS]) +
                 DiscLBA1(EnemSE_floc[enem_type_no * 2]);
    Cd.Fsum = EnemSE_floc[enem_type_no * 2].sum;
    cd_ret = Cd_read(ENEMSE_VBS, (ULONG*)ENEMY_EDT_BUF, CD_READ_PRE_TASK, (UCHAR*)"              ENEM EDT");
    pVh_tbl[SE_BANK_ENEMY] = (ULONG*)(ENEMY_EDT_BUF + EDT_VAB_OFS(ENEMY_EDT_BUF, cd_ret));
    do
    {
        Task_sleep(1);
        sts = SsVabTransCompleted(SS_IMEDIATE);
    } while (sts == 0);
    sts = SsVabOpenHeadSticky((UCHAR*)pVh_tbl[SE_BANK_ENEMY], SE_BANK_ENEMY, snd_buf);
    Vab_id[SE_BANK_ENEMY] = (CHAR)sts;
    if ((SCHAR)Vab_id[SE_BANK_ENEMY] == -1)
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
    Cd.Fsector = DiscLBA1(floc[ENEMSE_VBS]) +
                 DiscLBA1(EnemSE_floc[enem_type_no * 2 | 1]);
    Cd.Fsum = EnemSE_floc[enem_type_no * 2 | 1].sum;
    snd_buf = Cd_read_s(ENEMSE_VBS, CD_STREAM_PRE, VB_STREAM_BUF, (INT)(SCHAR)Vab_id[SE_BANK_ENEMY], (UCHAR*)"              ENEM VBD");
    if (snd_buf != 0xFFFFFFFF)
    {
        Pl_set_packet();
        Task_sleep(1);
#ifdef SND_HAS_CD_ON
        Snd_cd_on = 0;
#endif
        return;
    }
    goto retry;
}

VOID Snd_sys_pset(VOID)
{
    SHORT sts; // SsVabFakeHead and SsVabFakeBody status

    if ((SCHAR)Vab_id[SE_BANK_ROOM] != -1)
    {
        SsVabClose((SHORT)(SCHAR)Vab_id[SE_BANK_ROOM]);
        *((SCHAR*)&Vab_id[SE_BANK_ROOM]) = -1;
    }
    pEdt_adr[SE_BANK_ROOM] = pEdt_adr[SE_BANK_ROOM_COPY] = (EDT_TABLE_WORK*)(G.pRoom)->pEdt0;
    pVh_tbl[SE_BANK_ROOM] = (G.pRoom)->pVh0;
    do
    {
        sts = SsVabFakeHead((UCHAR*)pVh_tbl[SE_BANK_ROOM], SE_BANK_ROOM, 0x14440);
        Vab_id[SE_BANK_ROOM] = (CHAR)sts;
    } while ((SCHAR)Vab_id[SE_BANK_ROOM] == -1);
    do
    {
        sts = SsVabFakeBody((SHORT)(SCHAR)Vab_id[SE_BANK_ROOM]);
        Vab_id[SE_BANK_ROOM] = (CHAR)sts;
    } while ((SCHAR)Vab_id[SE_BANK_ROOM] == -1);
    return;
}

VOID Snd_bgm_data(USHORT* pTbl)
{
    USHORT* pDst; // write cursor, walks back from &G.SaveData.F_atari and so fills Bgm_tbl, which precedes it
    USHORT* pSrc; // read cursor, walks back from the end of the source table
    INT cnt0;     // entries left

    cnt0 = RDT_COUNT;
    pDst = (USHORT*)&G.SaveData.F_atari;
    pSrc = pTbl + RDT_COUNT;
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
    UCHAR bgm_Main; // Main byte of the room's entry
    USHORT bgm_Sub; // Sub byte of the room's entry, zero-extended
    BOOL changed;   // 1 when the main track changed and was reloaded
    SCHAR res;      // load result, nonzero = failed
    USHORT vol16;   // sequence volume scaled by Volume_Bgm

    if (!SysFlag(SYS_DEMO_MODE))
    {
        pBgm = &Bgm_room_tbl[nroom[G.SaveData.Stage_no]];
        pBgm = pBgm + G.SaveData.Room_no;
        bgm_Main = pBgm->Main;
        bgm_Sub = pBgm->Sub;
        if (Fade_rtn != BGM_FADE_IDLE)
        {
            do
            {
                Task_sleep(1);
            } while (Fade_rtn != BGM_FADE_IDLE);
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
                    SsSeqSetDecrescendo((SHORT)(SCHAR)Seq_ctr[0].Seq_no, 127, 90);
                    Seq_ctr[0].Flg = 15;
                }
            }
            else if (Seq_ctr[0].Flg == 2)
            {
                if (-1 < (SCHAR)Seq_ctr[0].Seq_no)
                {
                    SsSeqPlay((SHORT)(SCHAR)Seq_ctr[0].Seq_no, SSPLAY_PAUSE, 1);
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
                SsSeqSetDecrescendo((SHORT)(SCHAR)Seq_ctr[1].Seq_no, 127, 90);
            }
            if (((bgm_Sub >> 7) != 0) && (Seq_ctr[2].Flg != 0))
            {
                SsSeqSetDecrescendo((SHORT)(SCHAR)Seq_ctr[2].Seq_no, 127, 90);
            }
        }
        Bgm = *pBgm;
    }
    return;
}

VOID Snd_bgm_ck(VOID)
{
    INT wait_cnt; // frames left of the 90-frame wait

    if (!SysFlag(SYS_DEMO_MODE))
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
                    SsSeqSetDecrescendo((SHORT)(SCHAR)Seq_ctr[1].Seq_no, 127, 90);
                    Seq_ctr[1].Flg = 50;
                }
                if ((Seq_ctr[2].Flg == 1) && (SsIsEos((SHORT)(SCHAR)Seq_ctr[2].Seq_no, 0) != 0))
                {
                    SsSeqSetDecrescendo((SHORT)(SCHAR)Seq_ctr[2].Seq_no, 127, 90);
                    Seq_ctr[2].Flg = 50;
                }
            }
            wait_cnt = 90;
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
    if (!SysFlag(SYS_DEMO_MODE))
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
    register UCHAR* pDatam;  // cursor into the loaded BGM file, stepping back over the footer
    register UCHAR* pDatam2; // 16-byte aligned start of the loaded file
    register UCHAR* pVhm;    // VAB header in the VH buffer
    register UCHAR* pVbm;    // VAB body in the loaded file
    register ULONG* pSeqm;   // sequence data in the VH buffer
    register ULONG Size;     // Cd_read size (0xFFFFFFFF = failed)
    register ULONG Retry;    // header open failures, gives up at 8
    register ULONG Retry2;   // body transfer failures, gives up at 8
    USHORT vol16;            // sequence volume scaled by Volume_Bgm

    if (!SysFlag(SYS_DEMO_MODE))
    {
#ifdef SND_HAS_CD_ON
        Snd_cd_on = 1;
#endif
        Retry = 0;
        Retry2 = 0;
main_bgm_retry:
        Task_sleep(1);
        SpuSetTransferMode(SPU_TRANSFER_BY_DMA);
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
        if ((SCHAR)Vab_id[VAB_BGM_MAIN] != -1)
        {
            SsVabClose((SHORT)(SCHAR)Vab_id[VAB_BGM_MAIN]);
            *((SCHAR*)&Vab_id[VAB_BGM_MAIN]) = -1;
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
        if ((SCHAR)Vab_id[VAB_BGM_SUB] != -1)
        {
            SsVabClose((SHORT)(SCHAR)Vab_id[VAB_BGM_SUB]);
            *((SCHAR*)&Vab_id[VAB_BGM_SUB]) = -1;
        }
        pDatam = G.pFree_work;
        pDatam += 0x10;
        pDatam2 = (UCHAR*)((UINT)pDatam & 0xFFFFFFF0);
        Size = Cd_read((UINT)((USHORT*)Main_bgm)[pBgm->Main & 0x3F], (ULONG*)pDatam2, CD_READ_TASK, (UCHAR*)"              MAIN BGM");
        if (Size == 0xFFFFFFFF) return -1;
        pDatam = pDatam2 + Size;
        pDatam -= 4;
        pSeqm = (ULONG*)BGM_MAIN_VH_BUF;
        pSeqm = (ULONG*)(*(ULONG*)pDatam + (ULONG)pSeqm);
        pDatam -= 4;
        pVhm = BGM_MAIN_VH_BUF;
        pVhm = (UCHAR*)(*(ULONG*)pDatam + (ULONG)pVhm);
        pVh_tbl[VAB_BGM_MAIN] = (ULONG*)pVhm;
        pDatam -= 4;
        pVbm = pDatam2;
        pVbm += *(ULONG*)pDatam;
        Memcpy(BGM_MAIN_VH_BUF, pDatam2, *(ULONG*)pDatam);
        MainVbSize = ((VabHdr*)pVh_tbl[VAB_BGM_MAIN])->fsize;
        MainVbSize -= 0xA20 + ((UINT)((VabHdr*)pVh_tbl[VAB_BGM_MAIN])->ps << 9);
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
        } while (SsVabTransCompleted(SS_IMEDIATE) == 0);
        Vab_id[VAB_BGM_MAIN] = (CHAR)SsVabOpenHeadSticky(pVhm, VAB_BGM_MAIN, 0x42FC0);
        if ((SCHAR)Vab_id[VAB_BGM_MAIN] == -1)
        {
            Retry++;
            Snd_vab_close(5, 0);
            if (Retry == 8) goto main_bgm_giveup;
            goto main_bgm_retry;
        }
        Retry = 0;
        if (SsVabTransBody(pVbm, (SHORT)(SCHAR)Vab_id[VAB_BGM_MAIN]) == -1)
        {
            Retry2++;
            Snd_vab_close((INT)(SCHAR)Vab_id[VAB_BGM_MAIN], 0x42FC0);
            if (Retry2 != 8) goto main_bgm_retry;
main_bgm_giveup:
            Task_sleep(1);
            return;    // return value undefined; callers test only for 0
        }
#ifndef LOCALE_JA_JP
        Cd_watchdog_cnt = 0;
#endif
        while (SsVabTransCompleted(SS_IMEDIATE) == 0)
        {
#ifndef LOCALE_JA_JP
            Snd_cd_watchdog();
#endif
            Task_sleep(1);
        }
        Seq_ctr[0].Seq_no = (CHAR)SsSeqOpen(pSeqm, (SHORT)(SCHAR)Vab_id[VAB_BGM_MAIN]);
        if (-1 < (SCHAR)Seq_ctr[0].Seq_no)
        {
            SsSeqPlay((SHORT)(SCHAR)Seq_ctr[0].Seq_no, SSPLAY_PAUSE, 1);
            vol16 = (USHORT)
                    ((((INT)Seq_ctr[0].Vol.left * (INT)Volume_Bgm) / 100) * 0x10000 >> 0x10);
            SsSeqSetVol((SHORT)(SCHAR)Seq_ctr[0].Seq_no, vol16, vol16);
        }
        Seq_ctr[0].Flg = 0;
        Task_sleep(1);
#ifdef SND_HAS_CD_ON
        Snd_cd_on = 0;
#endif
        return 0;
    }
}

LONG Snd_bgm_sub(VOID)
{
    register UCHAR* pData;  // cursor into the loaded BGM file, stepping back over the footer
    register UCHAR* pData2; // 16-byte aligned start of the loaded file
    register UCHAR* pVh;    // VAB header in the VH buffer
    register UCHAR* pVb;    // VAB body in the loaded file
    register ULONG* pSeq0;  // first sequence (Seq_ctr[1]) in the VH buffer
    register ULONG* pSeq1;  // second sequence (Seq_ctr[2]) in the VH buffer
    register ULONG Size;    // Cd_read size (0xFFFFFFFF = failed)
    register ULONG Retry;   // header open failures, gives up at 8
    register ULONG Retry2;  // body transfer failures, gives up at 8
    register ULONG snd_buf; // SPU address of the sub VAB; first the VAB size for the overflow test
    USHORT vol16;           // sequence volume scaled by Volume_Bgm

    if (!SysFlag(SYS_DEMO_MODE))
    {
#ifdef SND_HAS_CD_ON
        Snd_cd_on = 1;
#endif
        Retry = 0;
        Retry2 = 0;
sub_bgm_retry:
        Task_sleep(1);
        SpuSetTransferMode(SPU_TRANSFER_BY_DMA);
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
        if ((SCHAR)Vab_id[VAB_BGM_SUB] != -1)
        {
            SsVabClose((SHORT)(SCHAR)Vab_id[VAB_BGM_SUB]);
            *((SCHAR*)&Vab_id[VAB_BGM_SUB]) = -1;
        }
        if (pBgm->Sub == 0xFF) return -1;
        pData = G.pFree_work;
        pData += 0x10;
        pData2 = (UCHAR*)((UINT)pData & 0xFFFFFFF0);
        Size = Cd_read((UINT)((USHORT*)Sub_bgm)[pBgm->Sub & 0x3F], (ULONG*)pData2, CD_READ_TASK, (UCHAR*)"              SUB BGM");
        if (Size == 0xFFFFFFFF) return -1;
        pData = pData2 + Size;
        pSeq0 = (ULONG*)BGM_SUB_VH_BUF;
        pData -= 8;
        pSeq1 = (ULONG*)BGM_SUB_VH_BUF;
        pSeq1 = (ULONG*)(*(ULONG*)pData + (ULONG)pSeq1);
        pData -= 4;
        pVh = (UCHAR*)(*(ULONG*)pData + (ULONG)pSeq0);
        pVh_tbl[VAB_BGM_SUB] = (ULONG*)pVh;
        pData -= 4;
        pVb = pData2;
        pVb += *(ULONG*)pData;
        Memcpy(BGM_SUB_VH_BUF, pData2, *(ULONG*)pData);
        snd_buf = ((VabHdr*)pVh_tbl[VAB_BGM_SUB])->fsize;
        snd_buf -= 0xA20 + ((UINT)((VabHdr*)pVh_tbl[VAB_BGM_SUB])->ps << 9);
        snd_buf += MainVbSize;
        if (snd_buf > 0x38800)
        {
            // unlike the Snd_bgm_main wait, this countdown does not sleep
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
        } while (SsVabTransCompleted(SS_IMEDIATE) == 0);
        Vab_id[VAB_BGM_SUB] = (CHAR)SsVabOpenHeadSticky(pVh, VAB_BGM_SUB, snd_buf);
        if ((SCHAR)Vab_id[VAB_BGM_SUB] == -1)
        {
            Retry++;
            Snd_vab_close(6, 0);
            if (Retry == 8) goto sub_bgm_giveup;
            goto sub_bgm_retry;
        }
        Retry = 0;
        if (SsVabTransBody(pVb, (SHORT)(SCHAR)Vab_id[VAB_BGM_SUB]) == -1)
        {
            Retry2++;
            Snd_vab_close((INT)(SCHAR)Vab_id[VAB_BGM_SUB], snd_buf);
            if (Retry2 != 8) goto sub_bgm_retry;
sub_bgm_giveup:
            Task_sleep(1);
            return;    // return value undefined; callers test only for 0
        }
#ifndef LOCALE_JA_JP
        Cd_watchdog_cnt = 0;
#endif
        while (SsVabTransCompleted(SS_IMEDIATE) == 0)
        {
#ifndef LOCALE_JA_JP
            Snd_cd_watchdog();
#endif
            Task_sleep(1);
        }
        Seq_ctr[1].Seq_no = (CHAR)SsSeqOpen(pSeq0, (SHORT)(SCHAR)Vab_id[VAB_BGM_SUB]);
        if (-1 < (SCHAR)Seq_ctr[1].Seq_no)
        {
            SsSeqPlay((SHORT)(SCHAR)Seq_ctr[1].Seq_no, SSPLAY_PAUSE, 1);
            vol16 = (USHORT)
                    ((((INT)Seq_ctr[1].Vol.left * (INT)Volume_Bgm) / 100) * 0x10000 >> 0x10);
            SsSeqSetVol((SHORT)(SCHAR)Seq_ctr[1].Seq_no, vol16, vol16);
        }
        Seq_ctr[2].Seq_no = (CHAR)SsSeqOpen(pSeq1, (SHORT)(SCHAR)Vab_id[VAB_BGM_SUB]);
        if (-1 < (SCHAR)Seq_ctr[2].Seq_no)
        {
            SsSeqPlay((SHORT)(SCHAR)Seq_ctr[2].Seq_no, SSPLAY_PAUSE, 1);
            vol16 = (USHORT)
                    ((((INT)Seq_ctr[2].Vol.left * (INT)Volume_Bgm) / 100) * 0x10000 >> 0x10);
            SsSeqSetVol((SHORT)(SCHAR)Seq_ctr[2].Seq_no, vol16, vol16);
        }
        Seq_ctr[1].Flg = 0;
        Seq_ctr[2].Flg = 0;
#ifdef SND_HAS_CD_ON
        Snd_cd_on = 0;
#endif
        return 0;
    }
}

VOID Snd_bgm_fade_ON(UCHAR time, UCHAR mode)
{
    if (!SysFlag(SYS_DEMO_MODE))
    {
        Fade_rtn = BGM_FADE_RUN;
        Fade_mode = mode;
        Fade_time = time;
        if (Seq_ctr[0].Flg == 1)
        {
            SsSeqSetDecrescendo((SHORT)(SCHAR)Seq_ctr[0].Seq_no, 127, (UINT)time);
        }
        if (Seq_ctr[1].Flg == 1)
        {
            SsSeqSetDecrescendo((SHORT)(SCHAR)Seq_ctr[1].Seq_no, 127, (UINT)Fade_time);
        }
        if (Seq_ctr[2].Flg == 1)
        {
            SsSeqSetDecrescendo((SHORT)(SCHAR)Seq_ctr[2].Seq_no, 127, (UINT)Fade_time);
        }
    }
    return;
}

static VOID Snd_bgm_fade(VOID)
{
    INT cnt; // Seq_ctr index, counted down

    if (!SysFlag(SYS_DEMO_MODE))
    {
        switch (Fade_rtn)
        {
        case BGM_FADE_IDLE:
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
        case BGM_FADE_RUN:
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
                Fade_rtn = BGM_FADE_DONE;
            }
            break;
        case BGM_FADE_DONE:
            SsUtAllKeyOff(0);
            while (SpuClearReverbWorkArea(SPU_REV_MODE_STUDIO_B) == SPU_ERROR)
            {
            }
            Fade_time = 0;
            Fade_rtn = BGM_FADE_IDLE;
            break;
        }
    }
}

VOID Snd_bgm_ctr(ULONG code)
{
    USHORT vol16;      // sequence volume scaled by Volume_Bgm
    UCHAR ch;          // channel, code bits 28-31
    UCHAR cmd;         // operation, code bits 24-27
    UCHAR idx;         // program index, code bits 16-23
    UCHAR vol;         // volume + 1, code bits 8-15
    UCHAR pan;         // pan + 1, code bits 0-7
    ULONG* pVh;        // VAB header of the channel's bank
    ProgAtr* pVh_prog; // program attribute table of the VAB header

    if (SysFlag(SYS_DEMO_MODE))
    {
        return;
    }
    ch = code >> BGM_CH_SFT;
    cmd = code >> BGM_OP_SFT & 0xF;
    idx = code >> BGM_PROG_SFT;
    vol = code >> BGM_VOL_SFT;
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
        pVh = pVh_tbl[VAB_BGM_SUB];
    }
    else
    {
        pVh = pVh_tbl[VAB_BGM_MAIN];
    }
    switch (cmd)
    {
    // explicit BGM_NOP gives the jump table an entry for 0
    case BGM_NOP:
        break;
    case BGM_START:
        vol16 = (USHORT)
                ((((INT)Seq_ctr[ch].Vol.left * (INT)Volume_Bgm) / 100) * 0x10000 >> 0x10);
        SsSeqSetVol(Seq_ctr[ch].Seq_no, vol16, vol16);
        SsSeqPlay(Seq_ctr[ch].Seq_no, SSPLAY_PLAY, 1);
        Seq_ctr[ch].Flg = 1;
        break;
    case BGM_STOP:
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
    case BGM_RESTART:
        vol16 = (USHORT)
                ((((INT)Seq_ctr[ch].Vol.left * (INT)Volume_Bgm) / 100) * 0x10000 >> 0x10);
        SsSeqSetVol(Seq_ctr[ch].Seq_no, vol16, vol16);
        SsSeqReplay(Seq_ctr[ch].Seq_no);
        Seq_ctr[ch].Flg = 1;
        break;
    case BGM_PAUSE:
        SsSeqSetVol(Seq_ctr[ch].Seq_no, 0, 0);
        SsSeqPause(Seq_ctr[ch].Seq_no);
        Seq_ctr[ch].Flg = 4;
        break;
    case BGM_FADEOUT:
        SsSeqSetDecrescendo(Seq_ctr[ch].Seq_no, 127, 90);
        Seq_ctr[ch].Flg = 50;
    }
    if (vol != 0)
    {
        vol--;
        pVh_prog = (ProgAtr*)((VabHdr*)pVh + 1);
        if (idx != 0)
        {
            pVh_prog[idx - 1].mvol = vol;
        }
        else
        {
            ((VabHdr*)pVh)->mvol = vol;
        }
    }
    if (pan != 0)
    {
        pVh_prog = (ProgAtr*)((VabHdr*)pVh + 1);
        if (idx != 0)
        {
            pVh_prog[idx - 1].mpan = pan - 1;
        }
        else
        {
            ((VabHdr*)pVh)->pan = pan - 1;
        }
    }
    return;
}

VOID Snd_bgm_tbl_set(ULONG code)
{
    BGMCTR* pTbl; // first entry of the stage's rooms

    pTbl = &Bgm_room_tbl[nroom[(code >> BGMTBL_STAGE_SFT) - 1]];
    // entry n is at byte n << 1; Main and Sub are stored together as one halfword
    *(SHORT*)((UCHAR*)pTbl + (((code >> BGMTBL_ROOM_SFT) & 0xFF) << 1)) = (SHORT)code;
    return;
}

VOID Snd_se_stad(ULONG bits, VECTOR* pVec)
{
    register ULONG bank;               // bits 24-31 of bits
    register ULONG SENo_b;             // bits 16-23 of bits
    register ULONG flg3d;              // bits 0-7 of bits
    register UCHAR Pno;                // program number from the EDT entry
    register ULONG Tno;                // tone number from the EDT entry
    register ULONG extra_cnt;          // extra consecutive tones to start
    register ULONG vch;                // voice channel, advanced for each extra tone
    register ULONG pri_lo;             // EDT priority nibble: bits 0-2 priority, bit 3 refuse on a tie
    register LONG vab_type;            // VAB id of the bank; bit 7 of the EDT id_check overrides it
    register ULONG vab_flg;            // VagAtr mode with reverb applied, copied to the extra tones
    register VagAtr* pVag;             // tone attribute of the SE in the VAB header
    register UCHAR* pVh;               // VAB header of the bank
    register EDT_TABLE_WORK* pEdt_ent; // EDT entry of the SE
    register ULONG ofs_a;              // scratch: the active flag, then the tone attribute offset
    register REQUEST* pRec;            // request record being filled

    bank = bits >> SE_BANK_SFT;
    if (((SCHAR*)Vab_id)[bank] == -1) return;
    vab_type = ((SCHAR*)Vab_id)[bank];
    SENo_b = (bits >> SE_NO_SFT) & 0xFF;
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
    if (vab_type == SE_BANK_CORE && SENo_b >= SOUND_CORE_DRY_NO)
    {
        pVag->mode &= ~4;
    }
    else if (vab_type == SE_BANK_ROOM)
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
        if (Reverb_flg && vab_type != SE_BANK_DOOR)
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
    pRec = &Entory[vch];
    do
    {
        pRec->SENo = SENo_b;
    } while (0);
    pRec->Be_flg = ofs_a;
    pRec->Vid = vab_type;
    do
    {
        pRec->Pno = Pno;
        pRec->Tno = Tno;
    } while (0);
    pRec->Not = pVag->min;
    pRec->Fin = pVag->shift;
    pRec->Vol = pVag->vol;
    pRec->Vor = pVag->vol;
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
        pRec = &Entory[vch];
        pRec->SENo = SENo_b;
        pRec->Be_flg = 1;
        pRec->Vid = vab_type;
        pRec->Pno = Pno;
        pRec->Tno = Tno;
        pRec->Not = pVag->min;
        pRec->Fin = pVag->shift;
        pRec->Vol = pVag->vol;
        pRec->Vor = pVag->vol;
        pRec->Pos_x = pVec->vx;
        pRec->Pos_y = pVec->vy;
        pRec->Pos_z = pVec->vz;
        pRec->flg_3D = flg3d;
    }
}

VOID Snd_se_enem(UCHAR SENo, ENEMY_WORK* pEm)
{
    register ULONG Pno;                // program number from the EDT entry
    register ULONG Tno;                // tone number from the EDT entry
    register ULONG extra_cnt;          // extra consecutive tones to start
    register ULONG vch;                // voice channel, advanced for each extra tone
    register ULONG pri_lo;             // EDT priority nibble: bits 0-2 priority, bit 3 refuse on a tie
    register LONG vab_type;            // VAB id of the enemy bank; bit 7 of the EDT id_check overrides it
    register VagAtr* pVag;             // tone attribute of the SE in the VAB header
    register EDT_TABLE_WORK* pEdt_ent; // EDT entry of the SE
    register ULONG ofs_a;              // tone attribute offset in the VAB header
    register REQUEST* pRec;            // VAB header of the enemy bank, then the request record being filled

    if (pEm->Be_flg & EM_BE_SND_RELATED)
    {
        SENo += 0x10;
    }
    pEdt_ent = pEdt_adr[SE_BANK_ENEMY];
    vab_type = ((SCHAR*)Vab_id)[SE_BANK_ENEMY];
    pEdt_ent += SENo;
    if (*(LONG*)pEdt_ent == -1 || vab_type == -1) return;
    if (pEdt_ent->id_check & 0x80)
    {
        vab_type = pEdt_ent->id_check & 0x7F;
    }
    pri_lo = pEdt_ent->tone_pri & 0xF;
    vch = pEdt_ent->monopoly & 0x1F;
    if (Snd_se_pri_ck((UCHAR)vch, pri_lo)) return;
    pRec = (REQUEST*)pVh_tbl[SE_BANK_ENEMY];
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
    pRec = &Entory[vch];
    pRec->SENo = SENo;
    pRec->Be_flg = 1;
    pRec->Vid = vab_type;
    pRec->Pno = Pno;
    pRec->Tno = Tno;
    pRec->Not = pVag->min;
    pRec->Fin = pVag->shift;
    pRec->Vol = pVag->vol;
    pRec->Vor = pVag->vol;
    pRec->Pos_x = pEm->Pos_x;
    pRec->Pos_y = pEm->Pos_y;
    pRec->Pos_z = pEm->Pos_z;
    pRec->flg_3D = SE_3D;
    while (extra_cnt)
    {
        extra_cnt--;
        vch++;
        Tno++;
        pRec = (REQUEST*)pVh_tbl[SE_BANK_ENEMY];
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
        pRec = &Entory[vch];
        pRec->SENo = SENo;
        pRec->Be_flg = 1;
        pRec->Vid = vab_type;
        pRec->Pno = Pno;
        pRec->Tno = Tno;
        pRec->Not = pVag->min;
        pRec->Fin = pVag->shift;
        pRec->Vol = pVag->vol;
        pRec->Vor = pVag->vol;
        pRec->Pos_x = pEm->Pos_x;
        pRec->Pos_y = pEm->Pos_y;
        pRec->Pos_z = pEm->Pos_z;
        pRec->flg_3D = SE_3D;
    }
}

VOID Snd_se_walk(INT No, INT Lr, ENEMY_WORK* pEm)
{
    USHORT no = No;                  // step number, narrowed from No
    USHORT lr = Lr;                  // foot, narrowed from Lr
    register USHORT kutu;            // base EDT entry: Floor_check result, SOUND_CORE_WALK_NO for Id 0x0D, 0x1A in water
    register ULONG Pno;              // program number from the EDT entry
    register ULONG Tno;              // tone number from the EDT entry
    register ULONG Sch;              // SE channel of this step
    register ULONG Pri;              // EDT priority nibble
    register LONG Vid;               // VAB id of the footstep bank
    SVECTOR stsvec;                  // splash effect offset from the foot part
    register UCHAR* pVh;             // VAB header of the footstep bank
    register VagAtr* pVag;           // tone attribute of the SE in the VAB header
    register EDT_TABLE_WORK* pSseff; // EDT table of the footstep bank, then the selected entry
    register REQUEST* pReq;          // request record being filled
    register PARTS_W* pParts;        // part 1 of the work, splash origin for either foot
    USHORT floor_mask;               // kutu & 0x7F, added to no to pick the EDT entry (entry 6 while pOn_om is set)

    if (pEm->Id == PLD_0D)
    {
        Sch = (lr != PARTS_FOOT_R);
        pSseff = pEdt_adr[SE_BANK_CORE];
        Vid = ((SCHAR*)Vab_id)[SE_BANK_CORE];
        kutu = SOUND_CORE_WALK_NO;
        pVh = (UCHAR*)pVh_tbl[SE_BANK_CORE];
    }
    else
    {
        kutu = Floor_check(pEm->Pos_x, pEm->Pos_z, pEm->nFloor);
        pSseff = pEdt_adr[SE_BANK_ROOM];
        Vid = ((SCHAR*)Vab_id)[SE_BANK_ROOM];
        pVh = (UCHAR*)pVh_tbl[SE_BANK_ROOM];
        if (pEm->Id >= PLD_COUNT)
        {
            Sch = (lr == PARTS_FOOT_R) ? 2 : 3;
        }
        else
        {
            Sch = (lr != PARTS_FOOT_R);
        }
    }
    // in water: room bank, pad vibration and splash effects, whose direction always comes from G.Player.Cdir_y
    if (pEm->Water)
    {
        kutu = 0x1A;
        pParts = pEm->pSin_parts_ptr;
        pSseff = pEdt_adr[SE_BANK_ROOM];
        Vid = ((SCHAR*)Vab_id)[SE_BANK_ROOM];
        pParts++;
        pVh = (UCHAR*)pVh_tbl[SE_BANK_ROOM];
        stsvec.vy = pEm->Water - pParts->Workm.t[1];
        if (lr == PARTS_FOOT_R)
        {
            stsvec.vz = -160;
        }
        else
        {
            stsvec.vz = 160;
        }
        if (pEm->Id == PLD_0F)
        {
            if (stsvec.vy < 500)
            {
                pVag = (VagAtr*)STEP_RUN;    // keeps STEP_RUN in the register pVag gets later
                if (no == STEP_WALK)
                {
                    Pad_vib_fade_set(1, 130, 100, 0);
                    Pad_vib_fade_set(9, 85, 10, 1);
                }
                if (no == (ULONG)pVag)
                {
                    Pad_vib_fade_set(3, 50, 100, 0);
                    Pad_vib_fade_set(5, 85, 0, 3);
                }
            }
            stsvec.vy += 100;
            if (no == STEP_WALK)
            {
                stsvec.vx = 100;
                EspCall(0x1A, 0, 0, 0xE00, G.Player.Cdir_y, &pParts->Workm, &stsvec);
                stsvec.vx = 0;
                EspCall(0x1A, 0, 0, 0xC00, G.Player.Cdir_y + ANGLE_90, &pParts->Workm, &stsvec);
                EspCall(0x1A, 0, 0, 0xC00, G.Player.Cdir_y + ANGLE_270, &pParts->Workm, &stsvec);
            }
            if (no == STEP_RUN)
            {
                stsvec.vx = 300;
                EspCall(0x1A, 0, 0, 0x1200, G.Player.Cdir_y, &pParts->Workm, &stsvec);
                stsvec.vx = 0;
                EspCall(0x1A, 0, 0, 0xE00, G.Player.Cdir_y + ANGLE_90, &pParts->Workm, &stsvec);
                EspCall(0x1A, 0, 0, 0xE00, G.Player.Cdir_y + ANGLE_270, &pParts->Workm, &stsvec);
            }
        }
        else
        {
            if (stsvec.vy < 1200 && pEm->Id < PLD_COUNT)
            {
                if (no == STEP_WALK)
                {
                    Pad_vib_fade_set(1, 130, 100, 0);
                    Pad_vib_fade_set(9, 85, 10, 1);
                }
                if (no == STEP_RUN)
                {
                    Pad_vib_fade_set(3, 50, 100, 0);
                    Pad_vib_fade_set(5, 85, 10, 3);
                }
            }
            if (no == STEP_WALK)
            {
                stsvec.vx = 200;
                EspCall(0x1A, 0, 0, 0xE00, G.Player.Cdir_y, &pParts->Workm, &stsvec);
                stsvec.vx = 0;
                EspCall(0x1A, 0, 0, 0xC00, G.Player.Cdir_y + ANGLE_90, &pParts->Workm, &stsvec);
                EspCall(0x1A, 0, 0, 0xC00, G.Player.Cdir_y + ANGLE_270, &pParts->Workm, &stsvec);
            }
            if (no == STEP_RUN)
            {
                stsvec.vx = 600;
                EspCall(0x1A, 0, 0, 0x1600, G.Player.Cdir_y, &pParts->Workm, &stsvec);
                stsvec.vx = 0;
                EspCall(0x1A, 0, 0, 0x1100, G.Player.Cdir_y + ANGLE_90, &pParts->Workm, &stsvec);
                EspCall(0x1A, 0, 0, 0x1100, G.Player.Cdir_y + ANGLE_270, &pParts->Workm, &stsvec);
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
    // a step refused on its own channel goes to channel 23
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
    pReq = &Entory[Sch];
    pReq->SENo = no;
    pReq->Be_flg = 1;
    pReq->Vid = Vid;
    pReq->Pno = Pno;
    pReq->Tno = Tno;
    pReq->Not = pVag->min + Rnd() % 2;
    pReq->Fin = pVag->shift;
    pReq->Vol = pVag->vol;
    pReq->Vor = pVag->vol;
    pReq->Pos_x = pEm->Pos_x;
    pReq->Pos_y = pEm->Pos_y;
    pReq->Pos_z = pEm->Pos_z;
    pReq->flg_3D = SE_3D;
}

VOID Snd_se_call(VOID)
{
    register ULONG cnt;   // channel index, counted down
    register REQUEST* pR; // request record being processed
    register LONG Status; // SPU key status of voice cnt
    SpuVoiceAttr Attr;    // unused, reserves stack frame
    SHORT Vol_l;          // left volume read back from the voice
    SHORT Vol_r;          // right volume read back from the voice

    cnt = 24;
    pR = &Entory[cnt];
    do
    {
        pR--;
        cnt--;
        if (pR->Be_flg)
        {
            if (pR->flg_3D)
            {
                Snd_se_3D((VECTOR*)&pR->Pos_x, pR->flg_3D);
                // the LONG covers Vid and Pno: boost only for Vid 1, Pno 0
                if (*(LONG*)&pR->Vid == 1)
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
                Pan_vol.left = pR->Vol;
                Pan_vol.right = pR->Vor;
            }
            if (Volume_Se)
            {
                Pan_vol.left = Pan_vol.left * Volume_Se / 100;
                Pan_vol.right = Pan_vol.right * Volume_Se / 100;
                if (Se_pri[cnt].Vch < 0x10)
                {
                    SsUtKeyOn(pR->Vid, pR->Pno, pR->Tno, pR->Not, pR->Fin, Pan_vol.left, Pan_vol.right);
                    pR->Be_flg = 0;
                }
                else if (pR->Vid == 2 && pR->SENo == 0)
                {
                    SsUtGetDetVVol(Se_pri[cnt].Vch, &Vol_l, &Vol_r);
                    Vol_l = Vol_l * 90 / 100;
                    Vol_r = Vol_r * 90 / 100;
                    SsUtSetDetVVol(Se_pri[cnt].Vch, Vol_l, Vol_r);
                    if (++pR->Be_flg == 16)
                    {
                        pR->Be_flg = 0;
                    }
                    Se_pri[cnt].Pri = 0;
                }
                else
                {
                    SsUtKeyOnV(Se_pri[cnt].Vch, pR->Vid, pR->Pno, pR->Tno, pR->Not, pR->Fin, Pan_vol.left, Pan_vol.right);
                    pR->Be_flg = 0;
                }
            }
            else
            {
                pR->Be_flg = 0;
            }
        }
        if (cnt < 0x16)
        {
            Se_pri[cnt].Pri = 0;
        }
        else
        {
            Status = SpuGetKeyStatus(SPU_KEYCH(cnt));
            if (Status == SPU_ON_ENV_OFF || Status == SPU_OFF)
            {
                Se_pri[cnt].Pri = 0;
            }
        }
    } while (cnt);
    Snd_bgm_fade();
}

UCHAR Snd_se_pri_ck(UCHAR Sv_ch, UCHAR Sv_pri)
{
    BOOL preempt; // 1 when the request must be refused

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
    register LONG ck_flg0; // 1 when the right channel is attenuated (Sedir bit 0x800)
    register LONG ck_flg1; // 1 when the left channel is attenuated
    register LONG vol0;    // angle camera to source minus angle origin to camera; later full volume (127)
    register LONG vol1;    // angle camera to look-at minus the same base angle; later the attenuated volume (LRVT)
    register RCUT* pView;  // camera of the current cut
    VECTOR Pos;            // absolute camera-to-source distance, later the line-of-sight end point

    pView = &(G.pRoom)->pRcut[G.SaveData.Cut_no];
    Pos.vx = abs(pView->View_p[0] - pVec->vx);
    Pos.vy = abs(pView->View_p[1] - pVec->vy);
    Pos.vz = abs(pView->View_p[2] - pVec->vz);

    Sesz = SquareRoot0(Pos.vy * Pos.vy + SquareRoot0(Pos.vx * Pos.vx + Pos.vz * Pos.vz) * SquareRoot0(Pos.vx * Pos.vx + Pos.vz * Pos.vz)) / 250;
    if (Sesz > 0x7F)
    {
        Sesz = 127;
    }

    vol0 = Snd_se_dir_ck(pView->View_p[0], pView->View_p[2], pVec->vx, pVec->vz);
    vol1 = Snd_se_dir_ck(pView->View_p[0], pView->View_p[2], pView->View_r[0], pView->View_r[2]);
    vol0 -= Snd_se_dir_ck(0, 0, pView->View_p[0], pView->View_p[2]);
    vol1 -= Snd_se_dir_ck(0, 0, pView->View_p[0], pView->View_p[2]);
    if (vol0 < vol1)
    {
        Sedir = vol0 - (vol1 - ANGLE_360);
    }
    else
    {
        Sedir = vol0 - vol1;
    }

    if (Sedir == 0 || Sedir == ANGLE_360 || Sedir == ANGLE_180)
    {
        Pan_vol.left = Pan_vol.right = 0x7F;
    }
    else
    {
        if (Sedir & ANGLE_180)
        {
            ck_flg0 = 1;
            ck_flg1 = 0;
        }
        else
        {
            ck_flg0 = 0;
            ck_flg1 = 1;
        }
        Sedir &= (ANGLE_180 - 1);
        if (Sedir & ANGLE_90)
        {
            Sedir = ANGLE_180 - Sedir;
        }
        // an angle of exactly 0x400 gives index 128, one past the end of LRVT
        Sedir /= 8;
        vol0 = 127;
        vol1 = LRVT[Sedir];
        Pan_vol.right = ck_flg0 * vol1 + ck_flg1 * vol0;
        Pan_vol.left = ck_flg0 * vol0 + ck_flg1 * vol1;
    }
    Sedir2 = Sedir;

    // a side whose volume is not above the distance attenuation keeps its volume unchanged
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

    if (flg_3D != SE_3D_NO_LOS && Sca_ck_line((VECTOR*)pView->View_p, &Pos, SCA_PL | SCA_EM, SCA_LINE_3D))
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
    SHORT base_ang; // 0x1000, or 0x800 when dx is negative
    USHORT ang;     // resulting angle, 0..0xFFF
    INT slope;      // dz * ONE / dx
    INT cang;       // catan of slope
    INT dx;         // x delta from B to T
    INT dz;         // z delta from B to T

    dx = T_x - B_x;
    dz = T_z - B_z;
    if (dx != 0)
    {
        slope = dz * ONE;
        DIV_S(slope, slope, dx);    // div with zero and overflow break checks
        do
        {
            cang = catan(slope);
        } while (0);
        base_ang = ANGLE_360;
        if (dx < 0)
        {
            base_ang = ANGLE_180;
        }
        ang = (base_ang - (SHORT)cang) & ANGLE_MASK;
    }
    else
    {
        ang = ANGLE_90;
        if (0 < dz)
        {
            ang = ANGLE_270;
        }
    }
    return ang;
}

#ifndef LOCALE_JA_JP
VOID Snd_bgm_pause(INT Resume)
{
    INT i;         // Seq_ctr index, counted down
    INT pause_flg; // Flg value of a paused sequence
    USHORT Vol;    // sequence volume scaled by Volume_Bgm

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
        DeliverEvent(HwSPU, EvSpCOMP);
        ExitCriticalSection();
    }
    return;
}
#endif
