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

#include "DEF\TYPES.H"
#include "DEF\REGION_PAL.H"
#include <LIBDS.H>
#include <LIBGTE.H>
#include <LIBSND.H>
#include <LIBSPU.H>
#include "SND.H"
#include "CD.H"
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
#include "LIB\DIV_CK.H"
#include "DEF\FILECODE.H"
#include "DEF\FLAG.H"
#include "DEF\MEM_MAP.H"
#include "DEF\SCENARIO.H"

#include "DEF\FPOS_EMSE.H"

// the sound-bank transfer flag Snd_cd_on is not built for Japanese disc 1
#if !defined(LOCALE_JA_JP) || defined(DISC2)
#define SND_HAS_CD_ON
#endif

#ifndef LOCALE_JA_JP
ULONG Cd_watchdog_cnt = 0;    // CD stall counter, bumped by Snd_cd_watchdog
#endif

#include "DEF\SND_3D.H"

#include "DEF\RDT_NROOM.H"

#include "DEF\FILE_SND.H"

UCHAR Fade_rtn;    // BGM fade state (0 idle, 1 fading, 2 done)
EDT_TABLE_WORK* pEdt_adr[6];    // per-bank EDT table pointers (zero until each bank loads)
UCHAR Fade_time;    // BGM fade time countdown
INT Sesz;    // 3D SE distance index (0..0x7F)

#include "DEF\FILE_ARMS.H"

#include "DEF\FILE_BGM.H"

UCHAR Reverb_flg;       // room Reverb_lv << 2, ORed into SE tone modes (VagAtr.mode)
SHORT Snd_sys_once;     // sound-system one-time init guard
UCHAR Fade_mode;        // active BGM fade mode
ULONG MainVbSize;       // main BGM VAB body size
ULONG RoomVbSize;       // room VAB body size
SHORT Sedir;            // current 3D SE direction value
SHORT Sedir2;           // copy of Sedir stored by Snd_se_3D; no reader found
UCHAR* BgmSadr;         // no code references it
UCHAR Bgm_sw;           // no code references it
SndVolume Seqvol[3];    // no code references it
SndVolume Cd_vol;       // CD audio volume
SEENTRY Se_pri[24];     // per-channel SE priority/voice-channel table
SndVolume Pan_vol;      // left/right volume of the SE request being processed
SndVolume Rev_vol;      // reverb volume (SsSetRVol)
BGMCTR Bgm;             // BGMCTR last applied by Snd_bgm_set
SndVolume RevD_vol;     // reverb depth (SsUtSetReverbDepth)
SndVolume Main_vol;     // master volume (SsSetMVol)
#ifdef SND_HAS_CD_ON
ULONG Snd_cd_on;        // set while a sound-bank CD transfer is in progress
#endif
CHAR Seq_table[528];    // SS_SEQ_TABSIZ (176) * 3 sequences * 1 track, the size SsSetTableSize(Seq_table, 3, 1) needs
SCHAR Vab_id[7];        // open VAB ids (-1 = closed): 0 door, 1 arms, 2 room, 3 enemy, 4 core, 5 main BGM, 6 sub BGM
REQUEST Entory[24];     // 24 SE request records of 0x20 bytes each
ULONG* pVh_tbl[8];      // per-bank VAB header pointers
SEQCTR Seq_ctr[3];      // BGM sequencer channel control (0 = main, 1/2 = sub)
BGMCTR* pBgm;           // current room's BGM table entry
UCHAR Volume_Se;        // SE master volume (percent)
UCHAR Volume_Bgm;       // BGM master volume (percent)

VOID Snd_sys_init(VOID)
{
    LONG i;  // result of SpuClearReverbWorkArea, retried until it succeeds

    Snd_sys_init_sub();
    SsInit();
    SsSetTableSize((CHAR*)Seq_table, 3, 1);
    SsSetTickMode(SND_TICK_MODE);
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
    ULONG cnt0;  // sequence slot index

    RoomVbSize = 0;
    MainVbSize = 0;
    Reverb_flg = 0;
    /* release the three sequence slots: a slot with Flg set is stopped if SsIsEos reports it still playing
       and its Flg is cleared; an open slot (Seq_no >= 0) is closed and marked free with -1 */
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
    INT i;  // Se_pri entry index, counted down

    Fade_rtn = 0;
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
    pEdt_adr[SE_BANK_DOOR] = (EDT_TABLE_WORK*)DOOR_SND_HEAD_ADDR;    // door sound bank buffer, addressed by a fixed-RAM constant
    pEdt_adr[SE_BANK_ARMS] = (EDT_TABLE_WORK*)ARMS_EDT_BUF;
    pEdt_adr[SE_BANK_ROOM_COPY] = 0;
    pEdt_adr[SE_BANK_ENEMY] = 0;
    pEdt_adr[SE_BANK_ROOM] = 0;
    return;
}

VOID Snd_key_off_all(VOID)
{
    INT i;  // voice index, counted down
    INT Ofs;    // byte offset of record i in Entory (i * 0x20)
    ULONG voice_bit;    // SPU voice mask for voice i
    SpuVoiceAttr Voice_info;    // SPU attribute readback for the voice; only its start address is used

    i = 24;
    do
    {
        i--;
        voice_bit = 1 << i;
        if (SpuGetKeyStatus(voice_bit) != 0)
        {
            Voice_info.voice = voice_bit;
            SpuGetVoiceAttr(&Voice_info);
            // key off voices whose sample starts in SPU RAM 0x14441..0x3DC4F, where the room and enemy VABs are loaded
            if (Voice_info.addr >= 0x14441 && Voice_info.addr <= 0x3DC4F)
            {
                SpuSetKey(0, voice_bit);
            }
        }
    } while (i != 0);
    /* second walk over the 24 Entory request records (0x20 bytes each), from record 23 down to record 0:
       Be_flg and flg_3D are cleared in every record except those with Vid 4 and SENo 3.
       each field is reached as Entory + record offset + field offset */
    i = 24;
    do
    {
        i--;
        Ofs = i * 0x20;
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
    INT k;  // Seq_ctr slot index, counted down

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
    DslATV volume[2];    // CD audio mix attributes passed to DsMix; only element 0 is written, element 1 is an unused stack slot

    if ((sorm & SOUND_MODE_MONO) != 0)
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
    register ULONG Size;    // byte size returned by Cd_read for the EDH file; locates the trailer words
    register UCHAR* pData;    // load buffer (CORE_EDT_BUF) holding the EDH data and VAB header
    register ULONG Retry;    // VAB header open failure count (gives up at 8; cleared on each successful open)
    register ULONG Retry2;    // VAB body transfer failure count, SsVabTransBody path only (gives up at 8)

#ifdef SND_HAS_CD_ON
    Snd_cd_on = 1;
#endif
    Retry = 0;
    Retry2 = 0;
retry:
    Task_sleep(1);
    SpuSetTransferMode(0);
    if (((SCHAR*)Vab_id)[SE_BANK_CORE] != -1)
    {
        SsVabClose(((SCHAR*)Vab_id)[SE_BANK_CORE]);
        ((SCHAR*)Vab_id)[SE_BANK_CORE] = -1;
    }
    pData = CORE_EDT_BUF;
    pEdt_adr[SE_BANK_CORE] = (EDT_TABLE_WORK*)pData;
    Size = Cd_read(Core_edh[core_type_no], (ULONG*)pData, 1, (UCHAR*)"              CORE EDH");
    pVh_tbl[SE_BANK_CORE] = (ULONG*)(pData + *(ULONG*)(pData + Size - 8));
    do
    {
        Task_sleep(1);
    } while (SsVabTransCompleted(0) == 0);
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
        Cd_read(Core_vbd[core_type_no], (ULONG*)CORE_VB_BUF, 0, (UCHAR*)"              CORE VBD");
        if (SsVabTransBody(CORE_VB_BUF, ((SCHAR*)Vab_id)[SE_BANK_CORE]) == -1)
        {
            Retry2++;
            Snd_vab_close(((SCHAR*)Vab_id)[SE_BANK_CORE], 0x1020);
            if (Retry2 != 8) goto retry;
give_up:
            Task_sleep(1);
            return;    // Snd_cd_on, where built, stays set
        }
#ifndef LOCALE_JA_JP
        Cd_watchdog_cnt = 0;
#endif
        while (SsVabTransCompleted(0) == 0)
        {
#ifndef LOCALE_JA_JP
            Snd_cd_watchdog();
#endif
            Task_sleep(1);
        }
    }
    else
    {
        if (Cd_read_s(Core_vbd[core_type_no], 0, VB_STREAM_BUF, ((SCHAR*)Vab_id)[SE_BANK_CORE], (UCHAR*)"              CORE VBD") == -1) goto retry;
        Pl_set_packet();
    }
    Task_sleep(1);
#ifdef SND_HAS_CD_ON
    Snd_cd_on = 0;
#endif
}

VOID Snd_sys_arms_set(UCHAR arms_type_no)
{
    SHORT sts;    // SPU VAB transfer/open status
    ULONG cd_ret;    // Cd_read result: EDT byte size, then the VBD read result (0xFFFFFFFF = failed)
    INT vab_off;    // offset of the VAB header inside the loaded EDT
    register ULONG VbSize;    // VAB body size in bytes; also reused as the wait countdown
    register UCHAR* pData;    // EDT load buffer (ARMS_EDT_BUF)
    INT retry_cnt;    // VAB open failure count (gives up at 8)

#ifdef SND_HAS_CD_ON
    Snd_cd_on = 1;
#endif
    retry_cnt = 0;
retry:
    Task_sleep(1);
    SpuSetTransferMode(0);
    if ((SCHAR)Vab_id[SE_BANK_ARMS] != -1)
    {
        SsVabClose((SHORT)(SCHAR)Vab_id[SE_BANK_ARMS]);
        *((SCHAR*)&Vab_id[SE_BANK_ARMS]) = -1;
    }
    pData = ARMS_EDT_BUF;
    cd_ret = Cd_read((UINT)((USHORT*)Arms_edh)[arms_type_no], (ULONG*)pData, 1, (UCHAR*)"              ARMS EDT");
    vab_off = EDT_VAB_OFS(pData, cd_ret);
    pVh_tbl[SE_BANK_ARMS] = (ULONG*)(pData + vab_off);
    VbSize = ((VabHdr*)pVh_tbl[SE_BANK_ARMS])->fsize;
    // the header size is taken as 0xA10 + ps * 512 here; the other bank loaders subtract 0xA20 + ps * 512
    VbSize -= 0xA10 + ((UINT)((VabHdr*)pVh_tbl[SE_BANK_ARMS])->ps << 9);
    VbSize &= 0xFFFFFFF0;
    if (36000 < VbSize)
    {
        /* a body over 36000 bytes is not loaded: wait 150 frames and return (Snd_cd_on, where built, stays set).
           the wait loop reuses VbSize as its countdown, keeping it live across the Task_sleep call in a
           callee-saved register */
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
    cd_ret = Cd_read_s((UINT)((USHORT*)Arms_vbd)[arms_type_no], 0, VB_STREAM_BUF, (INT)(SCHAR)Vab_id[SE_BANK_ARMS], (UCHAR*)"              ARMS VBD");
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
    SHORT sts;    // SPU VAB transfer/open status
    INT retry_cnt;    // VAB open failure count (gives up at 8)
    INT trans_cnt;    // VAB body transfer failure count (gives up at 8)

#ifdef SND_HAS_CD_ON
    Snd_cd_on = 1;
#endif
    retry_cnt = 0;
    trans_cnt = 0;
retry:
    Task_sleep(1);
    SpuSetTransferMode(0);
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
    // the room EDT pointer goes to both pEdt_adr[SE_BANK_ROOM] and pEdt_adr[SE_BANK_ROOM_COPY]
    Reverb_flg = (G.pRoom)->Reverb_lv << 2;
    RoomVbSize = ((VabHdr*)(G.pRoom)->pVh0)->fsize;
    RoomVbSize -= 0xA20 + (((VabHdr*)(G.pRoom)->pVh0)->ps << 9);
    RoomVbSize &= ~0xF;
    pEdt_adr[SE_BANK_ROOM] = pEdt_adr[SE_BANK_ROOM_COPY] = (EDT_TABLE_WORK*)(G.pRoom)->pEdt0;
    pVh_tbl[SE_BANK_ROOM] = (G.pRoom)->pVh0;
    do
    {
        Task_sleep(1);
        sts = SsVabTransCompleted(0);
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
    while (sts = SsVabTransCompleted(0), sts == 0)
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
    SHORT sts;    // SPU VAB transfer/open status
    ULONG cd_ret;    // Cd_read result: enemy EDT byte size
    ULONG snd_buf;    // SPU destination address for the enemy VAB (0x14440 + RoomVbSize), then the VBD read result (0xFFFFFFFF = failed)
    UINT enem_type_no;    // enemy SE set index from G.Em_se_set_no (0xFF = none: returns after closing the bank; Snd_cd_on, where built, stays set)
    INT retry_cnt;    // VAB open failure count (gives up at 8)

#ifdef SND_HAS_CD_ON
    Snd_cd_on = 1;
#endif
    retry_cnt = 0;
retry:
    Task_sleep(1);
    SpuSetTransferMode(0);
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
    Cd.Fsector = CD_LBA_LOW(floc[ENEMSE_VBS]) +
                 CD_LBA_LOW(EnemSE_floc[enem_type_no * 2]);
    Cd.Fsum = EnemSE_floc[enem_type_no * 2].sum;
    cd_ret = Cd_read(ENEMSE_VBS, (ULONG*)ENEMY_EDT_BUF, 3, (UCHAR*)"              ENEM EDT");
    pVh_tbl[SE_BANK_ENEMY] = (ULONG*)(ENEMY_EDT_BUF + EDT_VAB_OFS(ENEMY_EDT_BUF, cd_ret));
    do
    {
        Task_sleep(1);
        sts = SsVabTransCompleted(0);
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
    Cd.Fsector = CD_LBA_LOW(floc[ENEMSE_VBS]) +
                 CD_LBA_LOW(EnemSE_floc[enem_type_no * 2 | 1]);
    Cd.Fsum = EnemSE_floc[enem_type_no * 2 | 1].sum;
    snd_buf = Cd_read_s(ENEMSE_VBS, 1, VB_STREAM_BUF, (INT)(SCHAR)Vab_id[SE_BANK_ENEMY], (UCHAR*)"              ENEM VBD");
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
    SHORT sts;    // SPU VAB fake-load status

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
    USHORT* pDst;    // write cursor, walks backwards from &G.SaveData.F_atari and so fills Bgm_tbl, which precedes it
    USHORT* pSrc;    // read cursor into the BGM data table (walks backwards)
    INT cnt0;  // remaining table entries, counted down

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
    UCHAR bgm_Main;    // Main BGM byte of the new room (low 6 bits track, top 2 bits mode)
    USHORT bgm_Sub;    // Sub BGM byte of the new room, zero-extended (low 6 bits track, bit 6 and bit 7 control for Seq_ctr[1] and [2])
    BOOL changed;    // 1 when the main track changed and was reloaded
    SCHAR res;    // BGM load result (nonzero = load failed)
    USHORT vol16;    // sequence volume scaled by Volume_Bgm

    if ((G.System_flg & SYS_DEMO_MODE) == 0)
    {
        pBgm = &Bgm_room_tbl[nroom[G.SaveData.Stage_no]];
        pBgm = pBgm + G.SaveData.Room_no;
        bgm_Main = pBgm->Main;
        bgm_Sub = pBgm->Sub;
        if (Fade_rtn != 0)
        {
            do
            {
                Task_sleep(1);
            } while (Fade_rtn != 0);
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
    INT wait_cnt;    // frames left in the 90-frame wait, run whenever the main track is unchanged (even if the sub track is too)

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
    register UCHAR* pDatam;    // unaligned work-buffer cursor into the loaded BGM file
    register UCHAR* pDatam2;    // 16-byte aligned start of the loaded BGM file
    register UCHAR* pVhm;    // VAB header inside the copied header buffer
    register UCHAR* pVbm;    // VAB body inside the loaded BGM file
    register ULONG* pSeqm;    // sequence data inside the copied header buffer
    register ULONG Size;    // byte size returned by Cd_read (0xFFFFFFFF = failed)
    register ULONG Retry;    // VAB header open failure count (gives up at 8)
    register ULONG Retry2;    // VAB body transfer failure count (gives up at 8)
    USHORT vol16;    // sequence volume scaled by Volume_Bgm

    if ((G.System_flg & SYS_DEMO_MODE) == 0)
    {
#ifdef SND_HAS_CD_ON
        Snd_cd_on = 1;
#endif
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
        Size = Cd_read((UINT)((USHORT*)Main_bgm)[pBgm->Main & 0x3F], (ULONG*)pDatam2, 1, (UCHAR*)"              MAIN BGM");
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
        } while (SsVabTransCompleted(0) == 0);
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
            return;    // returns whatever the last call left in v0 on this path; callers only test for 0
        }
#ifndef LOCALE_JA_JP
        Cd_watchdog_cnt = 0;
#endif
        while (SsVabTransCompleted(0) == 0)
        {
#ifndef LOCALE_JA_JP
            Snd_cd_watchdog();
#endif
            Task_sleep(1);
        }
        Seq_ctr[0].Seq_no = (CHAR)SsSeqOpen(pSeqm, (SHORT)(SCHAR)Vab_id[VAB_BGM_MAIN]);
        if (-1 < (SCHAR)Seq_ctr[0].Seq_no)
        {
            SsSeqPlay((SHORT)(SCHAR)Seq_ctr[0].Seq_no, 0, 1);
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
    register UCHAR* pData;    // unaligned work-buffer cursor into the loaded BGM file
    register UCHAR* pData2;    // 16-byte aligned start of the loaded BGM file
    register UCHAR* pVh;    // VAB header inside the copied header buffer
    register UCHAR* pVb;    // VAB body inside the loaded BGM file
    register ULONG* pSeq0;    // first sequence (Seq_ctr[1]) data inside the copied header buffer
    register ULONG* pSeq1;    // second sequence (Seq_ctr[2]) data inside the copied header buffer
    register ULONG Size;    // byte size returned by Cd_read (0xFFFFFFFF = failed)
    register ULONG Retry;    // VAB header open failure count (gives up at 8)
    register ULONG Retry2;    // VAB body transfer failure count (gives up at 8)
    register ULONG snd_buf;    // SPU destination address of the sub VAB; first used as the VAB size for the overflow test
    USHORT vol16;    // sequence volume scaled by Volume_Bgm

    if ((G.System_flg & SYS_DEMO_MODE) == 0)
    {
#ifdef SND_HAS_CD_ON
        Snd_cd_on = 1;
#endif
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
        if ((SCHAR)Vab_id[VAB_BGM_SUB] != -1)
        {
            SsVabClose((SHORT)(SCHAR)Vab_id[VAB_BGM_SUB]);
            *((SCHAR*)&Vab_id[VAB_BGM_SUB]) = -1;
        }
        if (pBgm->Sub == 0xFF) return -1;
        pData = G.pFree_work;
        pData += 0x10;
        pData2 = (UCHAR*)((UINT)pData & 0xFFFFFFF0);
        Size = Cd_read((UINT)((USHORT*)Sub_bgm)[pBgm->Sub & 0x3F], (ULONG*)pData2, 1, (UCHAR*)"              SUB BGM");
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
        } while (SsVabTransCompleted(0) == 0);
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
            return;    // returns whatever the last call left in v0 on this path; callers only test for 0
        }
#ifndef LOCALE_JA_JP
        Cd_watchdog_cnt = 0;
#endif
        while (SsVabTransCompleted(0) == 0)
        {
#ifndef LOCALE_JA_JP
            Snd_cd_watchdog();
#endif
            Task_sleep(1);
        }
        Seq_ctr[1].Seq_no = (CHAR)SsSeqOpen(pSeq0, (SHORT)(SCHAR)Vab_id[VAB_BGM_SUB]);
        if (-1 < (SCHAR)Seq_ctr[1].Seq_no)
        {
            SsSeqPlay((SHORT)(SCHAR)Seq_ctr[1].Seq_no, 0, 1);
            vol16 = (USHORT)
                    ((((INT)Seq_ctr[1].Vol.left * (INT)Volume_Bgm) / 100) * 0x10000 >> 0x10);
            SsSeqSetVol((SHORT)(SCHAR)Seq_ctr[1].Seq_no, vol16, vol16);
        }
        Seq_ctr[2].Seq_no = (CHAR)SsSeqOpen(pSeq1, (SHORT)(SCHAR)Vab_id[VAB_BGM_SUB]);
        if (-1 < (SCHAR)Seq_ctr[2].Seq_no)
        {
            SsSeqPlay((SHORT)(SCHAR)Seq_ctr[2].Seq_no, 0, 1);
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
    if ((G.System_flg & SYS_DEMO_MODE) == 0)
    {
        Fade_rtn = 1;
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
    INT cnt;  // Seq_ctr slot index, counted down

    if ((G.System_flg & SYS_DEMO_MODE) == 0)
    {
        switch (Fade_rtn)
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
                Fade_rtn = 2;
            }
            break;
        case 2:
            SsUtAllKeyOff(0);
            while (SpuClearReverbWorkArea(3) == -1)
            {
            }
            Fade_time = 0;
            Fade_rtn = 0;
            break;
        }
    }
}

VOID Snd_bgm_ctr(ULONG code)
{
    USHORT vol16;    // sequence volume scaled by Volume_Bgm
    UCHAR ch;    // BGM channel (0 = main, else sub), code bits 28-31
    UCHAR cmd;    // command number, code bits 24-27
    UCHAR idx;    // program index (0 = master), code bits 16-23
    UCHAR vol;    // volume byte, code bits 8-15 (stored +1; 0 = no change)
    UCHAR pan;    // pan byte, code bits 0-7 (stored +1; 0 = no change)
    ULONG* pVh;    // VAB header of the channel's bank (pVh_tbl[VAB_BGM_MAIN] main, pVh_tbl[VAB_BGM_SUB] sub)
    ProgAtr* pVh_prog;         // program attribute table of that VAB header

    if ((G.System_flg & SYS_DEMO_MODE) != 0)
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
    // the explicit BGM_NOP case gives the jump table an entry for index 0, which leaves the switch
    case BGM_NOP:
        break;
    case BGM_START:
        vol16 = (USHORT)
                ((((INT)Seq_ctr[ch].Vol.left * (INT)Volume_Bgm) / 100) * 0x10000 >> 0x10);
        SsSeqSetVol(Seq_ctr[ch].Seq_no, vol16, vol16);
        SsSeqPlay(Seq_ctr[ch].Seq_no, 1, 1);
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
        SsSeqSetDecrescendo(Seq_ctr[ch].Seq_no, 0x7F, 0x5A);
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
    BGMCTR* pTbl;    // first Bgm_room_tbl entry of the stage being patched

    // the index runs past the end of PANVT: nroom follows PANVT in memory, so for a top byte of 1..8 this reads
    // nroom[top byte - 1] (a top byte of 0 reads PANVT[127])
    pTbl = &Bgm_room_tbl[PANVT[(code >> 0x18) + 0x7F]];
    // BGMCTR is 2 bytes: entry n starts at byte offset n << 1, with n = (code >> 16) & 0xFF.
    *(SHORT*)((UCHAR*)pTbl + ((code >> 0x10 & 0xFF) << 1)) = (SHORT)code;
    return;
}

VOID Snd_se_stad(ULONG bits, VECTOR* pVec)
{
    register ULONG bank;    // VAB bank index, bits 24-31 of bits
    register ULONG SENo_b;    // SE number inside the bank, bits 16-23 of bits
    register ULONG flg3d;    // 3D mode flag, bits 0-7 of bits
    register UCHAR Pno;    // program number from the EDT entry
    register ULONG Tno;    // tone number from the EDT entry
    register ULONG extra_cnt;    // number of extra consecutive tones to start
    register ULONG vch;    // voice channel, advanced for each extra tone
    register ULONG pri_lo;    // priority nibble from the EDT entry (bits 0-2 priority, bit 3: dropped on a tie)
    register LONG vab_type;    // VAB id of the bank (the EDT id_check overrides it when bit 7 is set)
    register ULONG vab_flg;    // VagAtr mode flags, with reverb applied, copied to the extra tones
    register VagAtr* pVag;    // tone attribute of the SE inside the VAB header
    register UCHAR* pVh;    // VAB header base of the bank
    register EDT_TABLE_WORK* pEdt_ent;    // EDT entry of the requested SE
    register ULONG ofs_a;    // scratch: the active flag, then the tone attribute offset
    register REQUEST* pRec;        // request record being filled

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
    register ULONG Pno;    // program number from the EDT entry
    register ULONG Tno;    // tone number from the EDT entry
    register ULONG extra_cnt;    // number of extra consecutive tones to start
    register ULONG vch;    // voice channel, advanced for each extra tone
    register ULONG pri_lo;    // priority nibble from the EDT entry (bits 0-2 priority, bit 3: dropped on a tie)
    register LONG vab_type;    // VAB id of the enemy bank (Vab_id[SE_BANK_ENEMY]; the EDT id_check overrides it when bit 7 is set)
    register VagAtr* pVag;    // tone attribute of the SE inside the VAB header
    register EDT_TABLE_WORK* pEdt_ent;    // EDT entry of the requested SE
    register ULONG ofs_a;    // tone attribute offset inside the VAB header
    register REQUEST* pRec;        // VAB header base of the enemy bank, then the request record being filled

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
    USHORT no = No;    // footstep number, narrowed from No
    USHORT lr = Lr;    // foot index, narrowed from Lr
    register USHORT kutu;    // base EDT entry: Floor_check result (SOUND_CORE_WALK_NO for Id 0x0D without Floor_check, 0x1A when Water is nonzero)
    register ULONG Pno;    // program number from the EDT entry
    register ULONG Tno;    // tone number from the EDT entry
    register ULONG Sch;    // SE channel (voice) used for this step
    register ULONG Pri;    // priority nibble from the EDT entry
    register LONG Vid;    // VAB id of the footstep bank
    SVECTOR stsvec;    // offset of the splash effect from the foot part
    register UCHAR* pVh;    // VAB header base of the footstep bank
    register VagAtr* pVag;    // tone attribute of the SE inside the VAB header
    register EDT_TABLE_WORK* pSseff;    // EDT entry table of the footstep bank, then the selected entry
    register REQUEST* pReq;        // request record being filled
    register PARTS_W* pParts;    // part 1 of the work, used as the splash origin for either foot
    USHORT floor_mask;    // kutu & 0x7F, added to the step number no to pick the EDT entry (entry 6 is used instead while pOn_om is set)

    if (pEm->Id == 0x0D)
    {
        Sch = (lr != 4);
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
        if (pEm->Id >= 0x10)
        {
            Sch = (lr == 4) ? 2 : 3;
        }
        else
        {
            Sch = (lr != 4);
        }
    }
    // in water: room bank, pad vibration and splash effects. the effects take their direction from G.Player.Cdir_y
    // whichever work is stepping
    if (pEm->Water)
    {
        kutu = 0x1A;
        pParts = pEm->pSin_parts_ptr;
        pSseff = pEdt_adr[SE_BANK_ROOM];
        Vid = ((SCHAR*)Vab_id)[SE_BANK_ROOM];
        pParts++;
        pVh = (UCHAR*)pVh_tbl[SE_BANK_ROOM];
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
                Esp_call(ESP_BIT(0x1A, ESP_TYPE(0, 0), 0xE00), G.Player.Cdir_y, &pParts->Workm, &stsvec);
                stsvec.vx = 0;
                Esp_call(ESP_BIT(0x1A, ESP_TYPE(0, 0), 0xC00), G.Player.Cdir_y + 0x400, &pParts->Workm, &stsvec);
                Esp_call(ESP_BIT(0x1A, ESP_TYPE(0, 0), 0xC00), G.Player.Cdir_y + 0xC00, &pParts->Workm, &stsvec);
            }
            if (no == 1)
            {
                stsvec.vx = 300;
                Esp_call(ESP_BIT(0x1A, ESP_TYPE(0, 0), 0x1200), G.Player.Cdir_y, &pParts->Workm, &stsvec);
                stsvec.vx = 0;
                Esp_call(ESP_BIT(0x1A, ESP_TYPE(0, 0), 0xE00), G.Player.Cdir_y + 0x400, &pParts->Workm, &stsvec);
                Esp_call(ESP_BIT(0x1A, ESP_TYPE(0, 0), 0xE00), G.Player.Cdir_y + 0xC00, &pParts->Workm, &stsvec);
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
                Esp_call(ESP_BIT(0x1A, ESP_TYPE(0, 0), 0xE00), G.Player.Cdir_y, &pParts->Workm, &stsvec);
                stsvec.vx = 0;
                Esp_call(ESP_BIT(0x1A, ESP_TYPE(0, 0), 0xC00), G.Player.Cdir_y + 0x400, &pParts->Workm, &stsvec);
                Esp_call(ESP_BIT(0x1A, ESP_TYPE(0, 0), 0xC00), G.Player.Cdir_y + 0xC00, &pParts->Workm, &stsvec);
            }
            if (no == 1)
            {
                stsvec.vx = 600;
                Esp_call(ESP_BIT(0x1A, ESP_TYPE(0, 0), 0x1600), G.Player.Cdir_y, &pParts->Workm, &stsvec);
                stsvec.vx = 0;
                Esp_call(ESP_BIT(0x1A, ESP_TYPE(0, 0), 0x1100), G.Player.Cdir_y + 0x400, &pParts->Workm, &stsvec);
                Esp_call(ESP_BIT(0x1A, ESP_TYPE(0, 0), 0x1100), G.Player.Cdir_y + 0xC00, &pParts->Workm, &stsvec);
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
    register ULONG cnt;  // channel index, counted down
    register REQUEST* pR;        // request record being processed
    register LONG Status;    // SPU key status of voice cnt
    SpuVoiceAttr Attr;    // unused, reserves 0x40 bytes of frame
    SHORT Vol_l;    // left volume read back from the voice
    SHORT Vol_r;    // right volume read back from the voice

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
                // the word read covers Vid and Pno, so the boost applies only when Vid is 1 and Pno is 0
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
    BOOL preempt;    // 1 when the new request must be dropped (every caller treats nonzero as refused)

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
    register LONG ck_flg0;    // 1 when the right channel is attenuated (Sedir bit 0x800)
    register LONG ck_flg1;    // 1 when the left channel is attenuated
    register LONG vol0;    // angle camera to SE source, minus the angle world origin to camera; later full volume (0x7F)
    register LONG vol1;    // angle camera to look-at, minus the same base angle; later the attenuated volume (LRVT)
    register RCUT* pView;    // camera of the current cut
    VECTOR Pos;    // absolute camera-to-source distance, later the line-of-sight end point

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
        // an angle of exactly 0x400 gives index 128, one past LRVT (the next byte is PANVT[0], 0)
        Sedir /= 8;
        vol0 = 0x7F;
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

    if (flg_3D != SE_3D_NO_LOS && Sca_ck_line((VECTOR*)pView->View_p, &Pos, 0x8400, 1))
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
    SHORT base_ang;    // 0x1000, or 0x800 when dx is negative
    USHORT ang;    // resulting angle (0..0xFFF)
    INT slope;    // dz * 0x1000 / dx
    INT cang;    // catan of slope
    INT dx;    // X delta from B to T
    INT dz;    // Z delta from B to T

    dx = T_x - B_x;
    dz = T_z - B_z;
    if (dx != 0)
    {
        slope = dz * 0x1000;
        DIV_S(slope, slope, dx);    // div with zero and overflow break checks
        do
        {
            cang = catan(slope);
        } while (0);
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

#ifndef LOCALE_JA_JP
VOID Snd_bgm_pause(INT Resume)
{
    INT i;  // Seq_ctr slot index, counted down
    INT pause_flg;    // Flg value that marks a paused sequence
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
        DeliverEvent(0xF0000009, 0x20);
        ExitCriticalSection();
    }
    return;
}
#endif
