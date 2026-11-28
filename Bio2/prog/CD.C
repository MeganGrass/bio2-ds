/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\CD.C
 */

#include "DEF\TYPES.H"
#include "MAIN.H"
#include <LIBAPI.H>
#include <LIBCD.H>
#include <LIBDS.H>
#include <LIBETC.H>
#include <LIBGPU.H>
#include <LIBGS.H>
#include <LIBSND.H>
#include <LIBSPU.H>
#include "CD.H"
#include "MONITOR.H"
#include "STATUS.H"
#include "SUB.H"
#include "DOOR.H"
#include "GAME.H"
#include "DEF\FILECODE.H"
#include "DEF\FLAG.H"

// XA file code list
const SHORT Xa_no[10] =
{
    VOICE00_XAS,    // 0 //
    VOICE01_XAS,    // 1 //
    VOICE02_XAS,    // 2 //
    VOICE03_XAS,    // 3 //
    VOICE04_XAS,    // 4 //
    VOICE05_XAS,    // 5 //
    VOICE06_XAS,    // 6 //
    VOICE07_XAS,    // 7 //
    VOICE08_XAS,    // 8 //
    0               // 9 //
};

#include "DEF\FILE_LOC.H"   // position of this include fixes the data order within the object

// XA file 00 segment table: {channel, start, length} per entry (see Xa_play)
#ifdef DISC2
USHORT Xa_sector00[18][3] =
{
    { 5, 86, 37 },      // 0  //
    { 3, 60, 54 },      // 1  //
    { 0, 0, 131 },      // 2  //
    { 3, 0, 60 },       // 3  //
    { 2, 0, 67 },       // 4  //
    { 4, 0, 51 },       // 5  //
    { 5, 46, 40 },      // 6  //
    { 2, 67, 64 },      // 7  //
    { 3, 114, 16 },     // 8  //
    { 5, 0, 46 },       // 9  //
    { 6, 37, 34 },      // 10 //
    { 6, 0, 37 },       // 11 //
    { 1, 0, 111 },      // 12 //
    { 4, 51, 51 },      // 13 //
    { 1, 111, 19 },     // 14 //
    { 0, 1, 131 },      // 15 //
    { 66, 1, 0 },       // 16 //
    { 131, 0, 0 }       // 17 //
};
#else
USHORT Xa_sector00[16][3] =
{
    { 3, 40, 37 },      // 0  //
    { 2, 0, 54 },       // 1  //
    { 0, 0, 131 },      // 2  //
    { 1, 67, 60 },      // 3  //
    { 1, 0, 67 },       // 4  //
    { 2, 54, 51 },      // 5  //
    { 3, 0, 40 },       // 6  //
    { 4, 0, 29 },       // 7  //
    { 4, 58, 28 },      // 8  //
    { 3, 112, 18 },     // 9  //
    { 4, 29, 29 },      // 10 //
    { 3, 77, 35 },      // 11 //
    { 2, 105, 19 },     // 12 //
    { 0, 1, 131 },      // 13 //
    { 66, 1, 0 },       // 14 //
    { 131, 0, 0 }       // 15 //
};
#endif

ULONG Unknown_cd_00 = 0x1D5;    // unused

#include "DEF\SERIAL.H"     // position of this include fixes the data order within the object

ULONG Unknown_cd_01 = 0;    // unused
ULONG Unknown_cd_02 = 0;    // unused

static ULONG Cd_time_out_clr = 0;   // cleared on timeout (write-only)
static INT Cd_time_out = 0;         // Cd_read polls with the drive not ready, over 600 fails the attempt

tagCD Cd;   // global CD/XA transfer state

ULONG Cd_wait_busy;     // SsVabTransCompleted stall counter, reset before each wait in Cd_read_s

VOID Cd_init(VOID)
{
    ULONG i;            // ring-slot index being cleared
    static UCHAR cdmode = DslModeSpeed;    // double-speed mode for DsCommand(DslSetmode)
    tagCD* pCd = &Cd;                      // local alias for global Cd state

    for (i = CD_RING_BUFFERS; i != 0; )
    {
        i--;
        pCd->Ring_status[i] = 0;
        pCd->Ring_size[i] = 0;
    }

    while (DsInit() == 0);

    G.Status_flg &= ~STAT_XA_VOICE;

    DsSetDebug(0);

    DsReadyCallback(NULL);
    DsSyncCallback(NULL);

    while (DsCommand(DslSetmode, &cdmode, NULL, -1) == 0);

    pCd->Cd_rtn_no = 0;
    pCd->Xa_rtn_no = 0;
    pCd->Use_mode = 0;
    pCd->Vol = 120;

    Cd_set_stereo(1);
}

VOID Cd_system_control(VOID)
{
    if (Cd.Use_mode == 1)
    {
        Xa_control();
    }
}

typedef struct { USHORT no[9]; } XA_NO_COPY;

VOID Xa_play(ULONG mode, ULONG no)
{
    ULONG file_no;      // XA file code resolved into floc[]
    USHORT* pwd;        // pointer to the {channel, start, length} entry for segment 'no'
    XA_NO_COPY Xa_file; // local copy of the first 9 entries of Xa_no
    static UCHAR cdmode = DslModeSpeed | DslModeRT | DslModeSF;        // CD mode flags for XA streaming
    tagCD* pCd = &Cd;   // local alias for global Cd state

    Xa_file = *(XA_NO_COPY*)Xa_no;

    if (mode != 0)
    {
        pwd = Xa_sector00[0];
        file_no = Xa_file.no[0];
    }
    else
    {
        file_no = Xa_file.no[G.SaveData.Stage_no + 1];
        pwd = G.pXa_sector;

        if (G.SaveData.Stage_no == 7)
        {
#ifdef DISC2
            pwd = &Xa_sector00[15][1];
#else
            pwd = &Xa_sector00[13][1];
#endif
            file_no = Xa_file.no[8];
        }
    }

    pwd += no * 3;

    pCd->Filter.file = 1;
    pCd->Filter.chan = (UCHAR)pwd[0];

    pCd->Start_sector = (ULONG)floc[file_no].sec_high * 0x10000 + floc[file_no].sector;
    pCd->End_sector = pCd->Start_sector;

    pCd->Start_sector += (ULONG)pwd[1] * 0x10 + pwd[0];
    pCd->End_sector += ((ULONG)pwd[1] + pwd[2]) * 0x10 + pwd[0] - 0x1E;

    Cd.Current_sector = pCd->Start_sector;
    DsIntToPos(Cd.Start_sector, &Cd.Fpos);

    SsSetSerialAttr(SS_SERIAL_A, SS_MIX, SS_SON);

    pCd->Xa_rtn_no = 1;
    pCd->Limit_break = 0;
    pCd->Type = 0;
    Cd.Status = 0;
    pCd->Use_mode = 1;

    Change_volume(1);

    G.Status_flg |= STAT_XA_VOICE;

    DsFlush();
    DsSyncCallback(Xa_seek);

    while (DsCommand(DslPause, NULL, NULL, -1) == 0);
    while (DsCommand(DslSetfilter, &Cd.Filter.file, NULL, -1) == 0);
    while (DsCommand(DslSetmode, &cdmode, NULL, -1) == 0);
    while (DsCommand(DslSeekL, &Cd.Fpos.minute, NULL, -1) == 0);
    while (DsCommand(DslReadS, &Cd.Fpos.minute, NULL, -1) == 0);
}

VOID Xa_error(VOID)
{
    SsSetSerialAttr(SS_SERIAL_A, SS_MIX, SS_SOFF);

    Change_volume(0);

    Cd.Xa_rtn_no = 3;
}

VOID Xa_control(VOID)
{
    static CODE_PTR xa_control_tbl[4] =
    {
        Xa_control_stop,
        Xa_control_init,
        Xa_control_play,
        Xa_control_end,
    };

    xa_control_tbl[Cd.Xa_rtn_no]();
}

VOID Xa_control_stop(VOID)
{
    Cd.Use_mode = 0;
    Cd.Xa_rtn_no = 0;
    Cd.Limit_break = 0;

    G.Status_flg &= ~STAT_XA_VOICE;
}

VOID Xa_control_init(VOID)
{
    INT play_state = 2;     // Xa_rtn_no value that marks XA playback as started

    do
    {
        VSync(0);

        if (DsQueueLen() == 0)
        {
            Cd.Xa_rtn_no = play_state;
        }
    } while (Cd.Xa_rtn_no != play_state);
}

VOID Xa_seek(UCHAR intr, UCHAR* result)
{
    ULONG i;            // byte index into the 8-byte DsCommand result, counting down

    i = 7;

    do
    {
        Cd.Result[i] = result[i];
    } while (i-- != 0);

    if (intr == DslComplete)
    {
        Cd.Status++;
        Cd.Limit_break = 0;

        if (DsQueueLen() == 0)
        {
            DsSyncCallback(Xa_ready_cb);
        }
    }
    else
    {
        Cd.Status = 0;
    }
}

VOID Xa_ready_cb(UCHAR intr, UCHAR* result)
{
    ULONG i;            // byte index into the 8-byte DsCommand result, counting down

    i = 7;
    do
    {
        Cd.Result[i] = result[i];
    } while (i-- != 0);

    if (intr == DslComplete)
    {
        Cd.Status = 1;
        Cd.Limit_break = 0;
        Cd.Result[8] = 0;
        Cd.Current_sector = DsPosToInt((DslLOC*)&Cd.Result[5]);

        if (Cd.End_sector <= Cd.Current_sector)
        {
            Cd.Xa_rtn_no = 3;
        }
    }
    else
    {
        Cd.Status = 0;
    }
}

VOID Xa_control_play(VOID)
{
    static UCHAR xacontrol_cdmode = 0;     // toggled on each ready poll; DslGetlocP is issued when it becomes 1

    if (DsSystemStatus() == DslReady)
    {
        xacontrol_cdmode ^= 1;

        if (xacontrol_cdmode != 0)
        {
            while (DsCommand(DslGetlocP, NULL, NULL, -1) == 0);
        }

        if (Cd.Status == 0)
        {
            Cd.Xa_rtn_no = 3;
        }
    }

    if (Cd.Current_sector < Cd.Start_sector)
    {
        Cd.Xa_rtn_no = 3;
    }

    Cd.Limit_break++;
    if (Cd.Limit_break > 60)
    {
        Cd.Xa_rtn_no = 3;
    }
}

VOID Xa_control_end(VOID)
{
    DsSyncCallback(NULL);

    while (DsCommand(DslPause, NULL, NULL, -1) == 0);

    Cd.Xa_rtn_no = 0;

    G.Status_flg &= ~STAT_XA_VOICE;

    SsSetSerialAttr(SS_SERIAL_A, SS_MIX, SS_SOFF);

    Change_volume(0);
}

ULONG Cd_read(ULONG File_no, ULONG* Address, ULONG Mode, UCHAR* Mess)
{
    static UCHAR cdmode = DslModeSpeed | DslModeSize1;     // CD read-speed/sector-size mode flags
    tagCD* pCd = &Cd;   // local alias for global Cd state
    INT Ret;            // DsCommand return value (0: not accepted, reissued), later the DsSystemStatus result
    ULONG Old_mode;     // caller's original Mode, restored on each retry since Mode is consumed below

    Old_mode = Mode;

retry:

    Mode = Old_mode;

    if (Mode < 2)
    {
        pCd->Fsum = floc[File_no].sum;
        pCd->Fsize = floc[File_no].size;
        pCd->Fsector = (ULONG)floc[File_no].sec_high * 0x10000 + floc[File_no].sector;
    }
    else
    {
        Mode -= 2;
    }

    Cd_time_out = 0;

    pCd->Cd_rtn_no = 1;
    pCd->Type = 1;
    pCd->Fno = (USHORT)File_no;
    pCd->Read_adr = Address;
    pCd->Fsector_read = 0;
    pCd->Fsize_read = 0;
    pCd->Limit_break = 0;
    pCd->Sum_cnt = 0;
    pCd->Sum = 0;
    pCd->Time_ctr = 0;
    pCd->Fsector_num = (USHORT)((pCd->Fsize + 0x7FF) >> 11);
    pCd->Current_sector = pCd->Fsector;
    pCd->Fsize_now = pCd->Fsize;

    DsFlush();
    DsIntToPos(pCd->Current_sector, &Cd.Fpos);
    DsSyncCallback(Cd_cdsync_cb);

    do { Ret = DsCommand(DslPause, NULL, NULL, -1); } while (Ret == 0);
    do { Ret = DsCommand(DslSetmode, &cdmode, NULL, -1); } while (Ret == 0);
    do { Ret = DsCommand(DslSeekL, &Cd.Fpos.minute, NULL, -1); } while (Ret == 0);

    DsReadyCallback(Cd_ready_cb);

    do { Ret = DsCommand(DslReadN, &Cd.Fpos.minute, NULL, -1); } while (Ret == 0);

    while (1)
    {
        Ret = DsSystemStatus();

        if (Ret == DslReady)
        {
            if ((DsStatus() & DslStatRead) == 0)
            {
                pCd->Cd_rtn_no = 6;
            }
            else if (pCd->Fsize_now == 0 && pCd->Fsector_num == 0)
            {
                if (Cd.Sum == Cd.Fsum || Cd.Check_sum_flg == 1)
                {
                    pCd->Cd_rtn_no = 0;
                }
                else
                {
                    pCd->Cd_rtn_no = 4;
                }

                pCd->Limit_break = 0;

                do { Ret = DsCommand(DslPause, NULL, NULL, -1); } while (Ret == 0);
            }
        }
        else
        {
            Cd_time_out++;
            if (Cd_time_out > 600)
            {
                Cd_time_out_clr = 0;
                pCd->Cd_rtn_no = 6;
            }
        }

        if (Mode != 0)
        {
            Task_sleep(1);
        }
        else
        {
            VSync(0);
        }

        if (pCd->Cd_rtn_no > 1)
        {
            goto retry;
        }

        if (pCd->Cd_rtn_no == 0)
        {
            return pCd->Fsize_read;
        }
    }
}

ULONG Cd_read_s(ULONG File_no, ULONG Mode, ULONG* Address, ULONG Vab_id, UCHAR* Mess)
{
    static UCHAR cdmode = DslModeSpeed | DslModeSize1;     // CD read-speed/sector-size mode flags
    INT i;              // reused: ring-buffer loop index, then SsVabTransBodyPartly's return code
    tagCD* pCd = &Cd;   // local alias for global Cd state
    ULONG Old_mode;     // caller's original Mode, restored on each retry

    Old_mode = Mode;

retry:

    {
        if (Old_mode == 0)
        {
            pCd->Fsum = floc[File_no].sum;
            pCd->Fsize = floc[File_no].size;
            pCd->Fsector = (ULONG)floc[File_no].sec_high * 0x10000 + floc[File_no].sector;
        }

        for (i = 0; i < CD_RING_BUFFERS; i++)
        {
            pCd->Ring_status[i] = 0;
            pCd->Ring_size[i] = 0;
        }

        Cd_wait_busy = 0;

        pCd->Cd_rtn_no = 1;
        pCd->Type = 2;
        pCd->Fno = (USHORT)File_no;
        pCd->Buff_adr = Address;
        pCd->Fsector_read = 0;
        pCd->Fsize_read = 0;
        pCd->Limit_break = 0;
        pCd->Sum_cnt = 0;
        pCd->Sum = 0;
        pCd->Write_ctr = 0;
        pCd->Read_ctr = 0;
        pCd->First_flg = 0;
        pCd->Time_ctr = 0;
        pCd->Fsector_num = (USHORT)((pCd->Fsize + 0x7FF) >> 11);
        pCd->Current_sector = pCd->Fsector;
        pCd->Fsize_now = pCd->Fsize;

        DsFlush();
        DsIntToPos(pCd->Current_sector, &Cd.Fpos);
        DsSyncCallback(Cd_cdsync_cb);

        while (DsCommand(DslPause, NULL, NULL, -1) == 0);
        while (DsCommand(DslSetmode, &cdmode, NULL, -1) == 0);
        while (DsCommand(DslSeekL, &Cd.Fpos.minute, NULL, -1) == 0);

        DsReadyCallback(Cd_ready_cb);

        while (DsCommand(DslReadN, &Cd.Fpos.minute, NULL, -1) == 0);

        while (1)
        {
            if (DsSystemStatus() == DslReady)
            {
                if ((DsStatus() & DslStatRead) == 0)
                {
                    pCd->Cd_rtn_no = 6;
                }
                else if (pCd->Fsize_now == 0 && pCd->Fsector_num == 0)
                {
                    if (Cd.Sum == Cd.Fsum)
                    {
                        pCd->Cd_rtn_no = 0;
                    }
                    else
                    {
                        pCd->Cd_rtn_no = 4;
                    }

                    pCd->Limit_break = 0;

                    while (DsCommand(DslPause, NULL, NULL, -1) == 0);
                }
            }

            while (pCd->Ring_status[pCd->Write_ctr] != 0)
            {
                if (pCd->First_flg != 0)
                {
                    Cd_wait_busy = 0;

                    while (SsVabTransCompleted(SS_IMEDIATE) == 0)
                    {
                        if (Cd_wait_busy++ > 3000)
                        {
                            EnterCriticalSection();
                            DeliverEvent(0xF0000009, 0x20);
                            ExitCriticalSection();
                        }
                    }
                }
                else
                {
                    pCd->First_flg = 1;
                }

                i = (SHORT)SsVabTransBodyPartly((UCHAR*)(pCd->Buff_adr + pCd->Write_ctr * 0x200), pCd->Ring_size[pCd->Write_ctr], (SHORT)Vab_id);

                if (i == (LONG)Vab_id)
                {
                    Cd_wait_busy = 0;

                    while (SsVabTransCompleted(SS_IMEDIATE) == 0)
                    {
                        if (Cd_wait_busy++ > 3000)
                        {
                            EnterCriticalSection();
                            DeliverEvent(0xF0000009, 0x20);
                            ExitCriticalSection();
                        }
                    }
                }

                if (i == -1)
                {
                    goto spu_error;
                }

                pCd->Ring_status[pCd->Write_ctr] = 0;
                pCd->Write_ctr++;
                if (pCd->Write_ctr == CD_RING_BUFFERS)
                {
                    pCd->Write_ctr = 0;
                }
            }

            Task_sleep(1);

            if (pCd->Cd_rtn_no > 1)
            {
                goto retry;
            }

            if (pCd->Cd_rtn_no == 0)
            {
                return pCd->Fsize_read;
            }
        }
    }

spu_error:

    DsSyncCallback(NULL);
    DsReadyCallback(NULL);

    while (SsVabTransCompleted(SS_IMEDIATE) == 0);

    Task_sleep(30);

    pCd->Cd_rtn_no = 0;

    return 0xFFFFFFFF;
}

VOID Cd_cdsync_cb(UCHAR intr, UCHAR* result)
{
    ULONG i;            // byte index into the 8-byte DsCommand result, counting down

    i = 7;
    do
    {
        Cd.Result[i] = result[i];
    } while (i-- != 0);

    if (intr == DslComplete)
    {
        Cd.Status = 1;
    }
    else
    {
        Cd.Status = 0;
    }
}

VOID Cd_ready_cb(UCHAR intr, UCHAR* result)
{
    tagCD* pCd = &Cd;   // local alias for global Cd state
    ULONG read_num;     // snapshot of pCd->Read_ctr: ring slot that receives this sector
    ULONG* sum_ck;      // walking pointer used to XOR-checksum the sector data just read
    ULONG i;            // count of 0x200-byte chunks left to checksum in this sector
    ULONG Size;         // byte count of the file's last sector, read into this ring slot

    i = 4;
    read_num = pCd->Read_ctr;

    if (intr == DslDiskError)
    {
        DsSyncCallback(NULL);
        DsReadyCallback(NULL);

        pCd->Cd_rtn_no = 2;

        return;
    }

    if (intr != DslDataReady)
    {
        return;
    }

    while (DsGetSector(pCd->Work_buf, 3) == 0);

    if (pCd->Current_sector != DsPosToInt((DslLOC*)pCd->Work_buf))
    {
        pCd->Cd_rtn_no = 3;
        return;
    }

    pCd->Current_sector++;
    pCd->Limit_break = 0;
    pCd->Fsector_num--;
    pCd->Fsector_read++;

    if (Cd.Type == 1)
    {
        if (pCd->Fsize_now > 0x800)
        {
            while (DsGetSector(pCd->Read_adr, 0x200) == 0);

            pCd->Fsize_now -= 0x800;
            pCd->Fsize_read += 0x800;

            sum_ck = pCd->Read_adr;

            do
            {
                pCd->Sum ^= (UCHAR)*sum_ck;
                sum_ck += 0x80;
                pCd->Sum_cnt += 0x200;
            } while (--i != 0);

            pCd->Read_adr += 0x200;
        }
        else
        {
            while (DsGetSector(pCd->Work_buf, 0x200) == 0);

            sum_ck = (ULONG*)pCd->Work_buf;

            Memcpy(pCd->Read_adr, pCd->Work_buf, pCd->Fsize_now);

            pCd->Fsize_read += pCd->Fsize_now;
            pCd->Fsize_now = 0;

            do
            {
                pCd->Sum ^= (UCHAR)*sum_ck;
                sum_ck += 0x80;
                pCd->Sum_cnt += 0x200;
            } while (pCd->Sum_cnt < pCd->Fsize_read);

            DsReadyCallback(NULL);
        }
    }
    else if (Cd.Type == 2)
    {
        if (pCd->Ring_status[read_num] != 0)
        {
            pCd->Cd_rtn_no = 5;
            return;
        }

        while (DsGetSector(pCd->Buff_adr + read_num * 0x200, 0x200) == 0);

        pCd->Ring_status[read_num] = 1;

        if (pCd->Fsize_now > 0x800)
        {
            pCd->Fsize_now -= 0x800;
            pCd->Ring_size[read_num] = 0x800;

            sum_ck = pCd->Buff_adr + read_num * 0x200;

            pCd->Fsize_read += 0x800;

            do
            {
                pCd->Sum ^= (UCHAR)*sum_ck;
                sum_ck += 0x80;
                pCd->Sum_cnt += 0x200;
            } while (--i != 0);
        }
        else
        {
            pCd->Ring_size[read_num] = (USHORT)pCd->Fsize_now;
            Size = pCd->Fsize_now;

            sum_ck = pCd->Buff_adr + read_num * 0x200;

            pCd->Fsize_read += Size;
            pCd->Fsize_now = 0;

            do
            {
                pCd->Sum ^= (UCHAR)*sum_ck;
                sum_ck += 0x80;
                pCd->Sum_cnt += 0x200;
            } while (pCd->Sum_cnt < pCd->Fsize_read);

            DsReadyCallback(NULL);
        }

        pCd->Read_ctr++;

        if (pCd->Read_ctr == CD_RING_BUFFERS)
        {
            pCd->Read_ctr = 0;
        }
    }
}

VOID Cd_set_stereo(ULONG mode)
{
    if (mode == 1)
    {
        Cd.Stereo_flg = 1;
    }
    else
    {
        Cd.Stereo_flg = 0;
    }

    Set_volume(Cd.Vol);
}

VOID Set_volume(ULONG vol)
{
    if (Cd.Stereo_flg == 1)
    {
        Cd.Cdvol.val0 = (UCHAR)vol;
        Cd.Cdvol.val1 = 0;
        Cd.Cdvol.val2 = (UCHAR)vol;
        Cd.Cdvol.val3 = 0;
    }
    else
    {
        Cd.Cdvol.val0 = (UCHAR)(vol >> 1);
        Cd.Cdvol.val1 = (UCHAR)(vol >> 1);
        Cd.Cdvol.val2 = (UCHAR)(vol >> 1);
        Cd.Cdvol.val3 = (UCHAR)(vol >> 1);
    }

    DsMix(&Cd.Cdvol);
}

VOID Change_volume(ULONG mode)
{
    LONG i;             // volume level while ramping

    if (mode == 0)
    {
        for (i = (LONG)Cd.Vol; i >= 0; i--)
        {
            Set_volume(i);
        }
    }
    else
    {
        i = 0;
        do
        {
            Set_volume(i);
            i++;
        } while ((ULONG)i <= Cd.Vol);
    }
}
