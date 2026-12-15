/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\CD.C
 */

#include "TYPES.H"
#include <KERNEL.H>
#include <LIBAPI.H>
#include <LIBDS.H>
#include <LIBETC.H>
#include <LIBGS.H>
#include <LIBSND.H>
#include "CD.H"
#include "MAIN.H"
#include "MONITOR.H"
#include "SUB.H"
#include "FILE\FILECODE.H"
#include "FLAG\FLAG_STATUS.H"
#include "SCE\SCE_SND.H"

#include "FILE\FILE_XA.H"     // position of this include fixes the data order within the object

#include "FILE\FILE_LOC.H"    // position of this include fixes the data order within the object

#include "STAGE\STAGE.H"
#include "STAGE\STG0_XA.H"    // position of this include fixes the data order within the object

#include "STAGE\STG8_XA.H"    // position of this include fixes the data order within the object

#include "SERIAL.H"       // position of this include fixes the data order within the object

ULONG Unknown_cd_01 = 0;    // unused
ULONG Unknown_cd_02 = 0;    // unused

static ULONG Cd_time_out_clr = 0;   // cleared on timeout (write-only)
static INT Cd_time_out = 0;         // Cd_read polls with the drive not ready, over 600 fails the attempt

CD Cd;                              // CD and XA transfer state

#ifndef LOCALE_JA_JP
ULONG Cd_wait_busy;     // polls of SsVabTransCompleted in Cd_read_s; over 3000 forces an event
#endif

VOID Cd_init(VOID)
{
    ULONG i;
    static UCHAR cdmode = DslModeSpeed;     // DslSetmode argument
    CD* pCd = &Cd;

    for (i = CD_RING_BUFFERS; i != 0; )
    {
        i--;
        pCd->Ring_status[i] = CD_RING_EMPTY;
        pCd->Ring_size[i] = 0;
    }

    while (DsInit() == 0);

    G.Status_flg &= ~STAT_VOICE_OVER;

    DsSetDebug(0);

    DsReadyCallback(NULL);
    DsSyncCallback(NULL);

    while (DsCommand(DslSetmode, &cdmode, NULL, -1) == 0);

    pCd->Cd_rtn_no = CD_RTN_DONE;
    pCd->Xa_rtn_no = XA_RTN_STOP;
    pCd->Use_mode = CD_USE_NONE;
    pCd->Vol = 120;

    Cd_set_stereo(CD_STEREO);
}

VOID Cd_system_control(VOID)
{
    if (Cd.Use_mode == CD_USE_XA)
    {
        Xa_control();
    }
}

VOID Xa_play(ULONG mode, ULONG no)
{
    ULONG file_no;                  // floc[] index of the XA file
    USHORT* pwd;                    // {channel, start, length} entry of segment 'no'
    XA_NO_COPY Xa_file;             // copy of the first 9 entries of Xa_no
    static UCHAR cdmode = DslModeSpeed | DslModeRT | DslModeSF;     // DslSetmode argument for XA streaming
    CD* pCd = &Cd;

    Xa_file = *(XA_NO_COPY*)Xa_no;

    if (mode != XA_MODE_STAGE)
    {
        pwd = Xa_sector00[0];
        file_no = Xa_file.no[0];
    }
    else
    {
        file_no = Xa_file.no[G.SaveData.Stage_no + 1];
        pwd = G.pXa_sector;

        if (G.SaveData.Stage_no == STAGE_8)
        {
            pwd = Xa_sector08[0];
            file_no = Xa_file.no[STAGE_8 + 1];
        }
    }

    pwd += no * XA_SEG_WORDS;

    pCd->Filter.file = 1;
    pCd->Filter.chan = (UCHAR)pwd[XA_SEG_CHAN];

    pCd->Start_sector = DiscLBA0(floc[file_no]);
    pCd->End_sector = pCd->Start_sector;

    pCd->Start_sector += (ULONG)pwd[XA_SEG_START] * XA_SEG_UNIT + pwd[XA_SEG_CHAN];
    pCd->End_sector += ((ULONG)pwd[XA_SEG_START] + pwd[XA_SEG_LEN]) * XA_SEG_UNIT + pwd[XA_SEG_CHAN] - XA_END_MARGIN;

    Cd.Current_sector = pCd->Start_sector;
    DsIntToPos(Cd.Start_sector, &Cd.Fpos);

    SsSetSerialAttr(SS_SERIAL_A, SS_MIX, SS_SON);

    pCd->Xa_rtn_no = XA_RTN_INIT;
    pCd->Limit_break = 0;
    pCd->Type = CD_TYPE_XA;
    Cd.Status = CD_STATUS_FAIL;
    pCd->Use_mode = CD_USE_XA;

    Change_volume(CD_RAMP_UP);

    G.Status_flg |= STAT_VOICE_OVER;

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

    Change_volume(CD_RAMP_DOWN);

    Cd.Xa_rtn_no = XA_RTN_END;
}

VOID Xa_control(VOID)
{
    static CODE_PTR xa_control_tbl[4] =
    {
        Xa_control_stop,    // XA_RTN_STOP
        Xa_control_init,    // XA_RTN_INIT
        Xa_control_play,    // XA_RTN_PLAY
        Xa_control_end,     // XA_RTN_END
    };

    xa_control_tbl[Cd.Xa_rtn_no]();
}

VOID Xa_control_stop(VOID)
{
    Cd.Use_mode = CD_USE_NONE;
    Cd.Xa_rtn_no = XA_RTN_STOP;
    Cd.Limit_break = 0;

    G.Status_flg &= ~STAT_VOICE_OVER;
}

VOID Xa_control_init(VOID)
{
    INT play_state = XA_RTN_PLAY;   // Xa_rtn_no value once the start commands are done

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
    ULONG i;            // result byte index, counting down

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
        Cd.Status = CD_STATUS_FAIL;
    }
}

VOID Xa_ready_cb(UCHAR intr, UCHAR* result)
{
    ULONG i;            // result byte index, counting down

    i = 7;
    do
    {
        Cd.Result[i] = result[i];
    } while (i-- != 0);

    if (intr == DslComplete)
    {
        Cd.Status = CD_STATUS_OK;
        Cd.Limit_break = 0;
        Cd.Result[8] = 0;
        Cd.Current_sector = DsPosToInt((DslLOC*)&Cd.Result[5]);

        if (Cd.End_sector <= Cd.Current_sector)
        {
            Cd.Xa_rtn_no = XA_RTN_END;
        }
    }
    else
    {
        Cd.Status = CD_STATUS_FAIL;
    }
}

VOID Xa_control_play(VOID)
{
    static UCHAR xacontrol_cdmode = 0;      // toggled on each ready poll; DslGetlocP is issued when it becomes 1

    if (DsSystemStatus() == DslReady)
    {
        xacontrol_cdmode ^= 1;

        if (xacontrol_cdmode != 0)
        {
            while (DsCommand(DslGetlocP, NULL, NULL, -1) == 0);
        }

        if (Cd.Status == CD_STATUS_FAIL)
        {
            Cd.Xa_rtn_no = XA_RTN_END;
        }
    }

    if (Cd.Current_sector < Cd.Start_sector)
    {
        Cd.Xa_rtn_no = XA_RTN_END;
    }

    Cd.Limit_break++;
    if (Cd.Limit_break > 60)
    {
        Cd.Xa_rtn_no = XA_RTN_END;
    }
}

VOID Xa_control_end(VOID)
{
    DsSyncCallback(NULL);

    while (DsCommand(DslPause, NULL, NULL, -1) == 0);

    Cd.Xa_rtn_no = XA_RTN_STOP;

    G.Status_flg &= ~STAT_VOICE_OVER;

    SsSetSerialAttr(SS_SERIAL_A, SS_MIX, SS_SOFF);

    Change_volume(CD_RAMP_DOWN);
}

ULONG Cd_read(ULONG File_no, ULONG* Address, ULONG Mode, UCHAR* Mess)
{
    static UCHAR cdmode = DslModeSpeed | DslModeSize1;      // DslSetmode argument
    CD* pCd = &Cd;
    INT Ret;                // DsCommand result (0: not accepted, reissued), later the DsSystemStatus result
    ULONG Old_mode;         // Mode as passed in, restored on each retry

    Old_mode = Mode;

retry:

    Mode = Old_mode;

    if (Mode < CD_READ_PRE_VSYNC)
    {
        pCd->Fsum = floc[File_no].sum;
        pCd->Fsize = floc[File_no].size;
        pCd->Fsector = DiscLBA0(floc[File_no]);
    }
    else
    {
        Mode -= CD_READ_PRE_VSYNC;
    }

    Cd_time_out = 0;

    pCd->Cd_rtn_no = CD_RTN_BUSY;
    pCd->Type = CD_TYPE_DIRECT;
    pCd->Fno = (USHORT)File_no;
    pCd->Read_adr = Address;
    pCd->Fsector_read = 0;
    pCd->Fsize_read = 0;
    pCd->Limit_break = 0;
    pCd->Sum_cnt = 0;
    pCd->Sum = 0;
    pCd->Time_ctr = 0;
    pCd->Fsector_num = (USHORT)((pCd->Fsize + CD_SECTOR - 1) / CD_SECTOR);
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
                pCd->Cd_rtn_no = CD_RTN_ERR_STOPPED;
            }
            else if (pCd->Fsize_now == 0 && pCd->Fsector_num == 0)
            {
                if (Cd.Sum == Cd.Fsum || Cd.Check_sum_flg == CD_SUM_IGNORE)
                {
                    pCd->Cd_rtn_no = CD_RTN_DONE;
                }
                else
                {
                    pCd->Cd_rtn_no = CD_RTN_ERR_SUM;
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
                pCd->Cd_rtn_no = CD_RTN_ERR_STOPPED;
            }
        }

        if (Mode != CD_READ_VSYNC)
        {
            Task_sleep(1);
        }
        else
        {
            VSync(0);
        }

        if (pCd->Cd_rtn_no > CD_RTN_BUSY)
        {
            goto retry;
        }

        if (pCd->Cd_rtn_no == CD_RTN_DONE)
        {
            return pCd->Fsize_read;
        }
    }
}

ULONG Cd_read_s(ULONG File_no, ULONG Mode, ULONG* Address, ULONG Vab_id, UCHAR* Mess)
{
    static UCHAR cdmode = DslModeSpeed | DslModeSize1;      // DslSetmode argument
    INT i;                  // ring slot index, then the SsVabTransBodyPartly result
    CD* pCd = &Cd;
    ULONG Old_mode;         // Mode as passed in, restored on each retry

    Old_mode = Mode;

retry:

    {
        if (Old_mode == CD_STREAM_FILE)
        {
            pCd->Fsum = floc[File_no].sum;
            pCd->Fsize = floc[File_no].size;
            pCd->Fsector = DiscLBA0(floc[File_no]);
        }

        for (i = 0; i < CD_RING_BUFFERS; i++)
        {
            pCd->Ring_status[i] = CD_RING_EMPTY;
            pCd->Ring_size[i] = 0;
        }

#ifndef LOCALE_JA_JP
        Cd_wait_busy = 0;
#endif
        pCd->Cd_rtn_no = CD_RTN_BUSY;
        pCd->Type = CD_TYPE_RING;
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
        pCd->Fsector_num = (USHORT)((pCd->Fsize + CD_SECTOR - 1) / CD_SECTOR);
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
                    pCd->Cd_rtn_no = CD_RTN_ERR_STOPPED;
                }
                else if (pCd->Fsize_now == 0 && pCd->Fsector_num == 0)
                {
                    if (Cd.Sum == Cd.Fsum)
                    {
                        pCd->Cd_rtn_no = CD_RTN_DONE;
                    }
                    else
                    {
                        pCd->Cd_rtn_no = CD_RTN_ERR_SUM;
                    }

                    pCd->Limit_break = 0;

                    while (DsCommand(DslPause, NULL, NULL, -1) == 0);
                }
            }

            while (pCd->Ring_status[pCd->Write_ctr] != CD_RING_EMPTY)
            {
                if (pCd->First_flg != 0)
                {
#ifdef LOCALE_JA_JP
                    while (SsVabTransCompleted(SS_IMEDIATE) == 0);
#else
                    Cd_wait_busy = 0;

                    while (SsVabTransCompleted(SS_IMEDIATE) == 0)
                    {
                        if (Cd_wait_busy++ > 3000)
                        {
                            EnterCriticalSection();
                            DeliverEvent(HwSPU, EvSpCOMP);
                            ExitCriticalSection();
                        }
                    }
#endif
                }
                else
                {
                    pCd->First_flg = 1;
                }

                i = (SHORT)SsVabTransBodyPartly((UCHAR*)(pCd->Buff_adr + pCd->Write_ctr * SECTOR_SIZE), pCd->Ring_size[pCd->Write_ctr], (SHORT)Vab_id);

                if (i == (LONG)Vab_id)
                {
#ifdef LOCALE_JA_JP
                    while (SsVabTransCompleted(SS_IMEDIATE) == 0);
#else
                    Cd_wait_busy = 0;

                    while (SsVabTransCompleted(SS_IMEDIATE) == 0)
                    {
                        if (Cd_wait_busy++ > 3000)
                        {
                            EnterCriticalSection();
                            DeliverEvent(HwSPU, EvSpCOMP);
                            ExitCriticalSection();
                        }
                    }
#endif
                }

                if (i == -1)
                {
                    goto spu_error;
                }

                pCd->Ring_status[pCd->Write_ctr] = CD_RING_EMPTY;
                pCd->Write_ctr++;
                if (pCd->Write_ctr == CD_RING_BUFFERS)
                {
                    pCd->Write_ctr = 0;
                }
            }

            Task_sleep(1);

            if (pCd->Cd_rtn_no > CD_RTN_BUSY)
            {
                goto retry;
            }

            if (pCd->Cd_rtn_no == CD_RTN_DONE)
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

    pCd->Cd_rtn_no = CD_RTN_DONE;

    return 0xFFFFFFFF;
}

VOID Cd_cdsync_cb(UCHAR intr, UCHAR* result)
{
    ULONG i;            // result byte index, counting down

    i = 7;
    do
    {
        Cd.Result[i] = result[i];
    } while (i-- != 0);

    if (intr == DslComplete)
    {
        Cd.Status = CD_STATUS_OK;
    }
    else
    {
        Cd.Status = CD_STATUS_FAIL;
    }
}

VOID Cd_ready_cb(UCHAR intr, UCHAR* result)
{
    CD* pCd = &Cd;
    ULONG read_num;     // ring slot that receives this sector (Read_ctr on entry)
    ULONG* sum_ck;      // checksum read pointer
    ULONG i;            // CD_SUM_STEP chunks left to checksum in this sector
    ULONG Size;         // bytes of the file's last sector

    i = CD_SECTOR / CD_SUM_STEP;
    read_num = pCd->Read_ctr;

    if (intr == DslDiskError)
    {
        DsSyncCallback(NULL);
        DsReadyCallback(NULL);

        pCd->Cd_rtn_no = CD_RTN_ERR_DISK;

        return;
    }

    if (intr != DslDataReady)
    {
        return;
    }

    while (DsGetSector(pCd->Work_buf, 3) == 0);

    if (pCd->Current_sector != DsPosToInt((DslLOC*)pCd->Work_buf))
    {
        pCd->Cd_rtn_no = CD_RTN_ERR_SECTOR;
        return;
    }

    pCd->Current_sector++;
    pCd->Limit_break = 0;
    pCd->Fsector_num--;
    pCd->Fsector_read++;

    if (Cd.Type == CD_TYPE_DIRECT)
    {
        if (pCd->Fsize_now > CD_SECTOR)
        {
            while (DsGetSector(pCd->Read_adr, SECTOR_SIZE) == 0);

            pCd->Fsize_now -= CD_SECTOR;
            pCd->Fsize_read += CD_SECTOR;

            sum_ck = pCd->Read_adr;

            do
            {
                pCd->Sum ^= (UCHAR)*sum_ck;
                sum_ck += CD_SUM_STEP / sizeof(ULONG);
                pCd->Sum_cnt += CD_SUM_STEP;
            } while (--i != 0);

            pCd->Read_adr += SECTOR_SIZE;
        }
        else
        {
            while (DsGetSector(pCd->Work_buf, SECTOR_SIZE) == 0);

            sum_ck = (ULONG*)pCd->Work_buf;

            Memcpy(pCd->Read_adr, pCd->Work_buf, pCd->Fsize_now);

            pCd->Fsize_read += pCd->Fsize_now;
            pCd->Fsize_now = 0;

            do
            {
                pCd->Sum ^= (UCHAR)*sum_ck;
                sum_ck += CD_SUM_STEP / sizeof(ULONG);
                pCd->Sum_cnt += CD_SUM_STEP;
            } while (pCd->Sum_cnt < pCd->Fsize_read);

            DsReadyCallback(NULL);
        }
    }
    else if (Cd.Type == CD_TYPE_RING)
    {
        if (pCd->Ring_status[read_num] != CD_RING_EMPTY)
        {
            pCd->Cd_rtn_no = CD_RTN_ERR_OVERRUN;
            return;
        }

        while (DsGetSector(pCd->Buff_adr + read_num * SECTOR_SIZE, SECTOR_SIZE) == 0);

        pCd->Ring_status[read_num] = CD_RING_FULL;

        if (pCd->Fsize_now > CD_SECTOR)
        {
            pCd->Fsize_now -= CD_SECTOR;
            pCd->Ring_size[read_num] = CD_SECTOR;

            sum_ck = pCd->Buff_adr + read_num * SECTOR_SIZE;

            pCd->Fsize_read += CD_SECTOR;

            do
            {
                pCd->Sum ^= (UCHAR)*sum_ck;
                sum_ck += CD_SUM_STEP / sizeof(ULONG);
                pCd->Sum_cnt += CD_SUM_STEP;
            } while (--i != 0);
        }
        else
        {
            pCd->Ring_size[read_num] = (USHORT)pCd->Fsize_now;
            Size = pCd->Fsize_now;

            sum_ck = pCd->Buff_adr + read_num * SECTOR_SIZE;

            pCd->Fsize_read += Size;
            pCd->Fsize_now = 0;

            do
            {
                pCd->Sum ^= (UCHAR)*sum_ck;
                sum_ck += CD_SUM_STEP / sizeof(ULONG);
                pCd->Sum_cnt += CD_SUM_STEP;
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
    if (mode == CD_STEREO)
    {
        Cd.Stereo_flg = CD_STEREO;
    }
    else
    {
        Cd.Stereo_flg = CD_MONO;
    }

    Set_volume(Cd.Vol);
}

VOID Set_volume(ULONG vol)
{
    if (Cd.Stereo_flg == CD_STEREO)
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
    LONG i;             // volume level

    if (mode == CD_RAMP_DOWN)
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
