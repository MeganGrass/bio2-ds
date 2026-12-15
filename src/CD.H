/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\CD.H
 */

#ifndef CD_H
#define CD_H

#include "TYPES.H"

#include <LIBDS.H>

#define CD_SECTOR           2048    // bytes per CD-ROM sector

#define CD_READ_VSYNC           0   // Cd_read Mode: floc[File_no], wait with VSync
#define CD_READ_TASK            1   // floc[File_no], wait with Task_sleep
#define CD_READ_PRE_VSYNC       2   // size, sector and sum preset in Cd by the caller, VSync
#define CD_READ_PRE_TASK        3   // preset, Task_sleep

#define CD_STREAM_FILE          0   // Cd_read_s Mode: position and size of floc[File_no]
#define CD_STREAM_PRE           1   // preset in Cd by the caller

#define DiscLBA0(f)         (((f).sec_high << 16) + (f).sector)     // absolute start sector of an fpos f
#define DiscLBA1(f)         ((f).sector + ((f).sec_high << 16))     // same value as DiscLBA0, operands swapped

#define CD_RING_BUFFERS     12      // ring slots of 2048 bytes

#define CD_RING_EMPTY       0   // Cd.Ring_status[]: free, Cd_ready_cb may copy a sector into it
#define CD_RING_FULL        1   // holds a sector Cd_read_s has not yet passed to the SPU

#define CD_USE_NONE         0   // Cd.Use_mode: not in use
#define CD_USE_XA           1   // XA playback: set by Xa_play, cleared by Xa_control_stop

#define CD_RTN_DONE         0   // Cd.Cd_rtn_no: no read running (also after Cd_read_s gives up on an SPU transfer)
#define CD_RTN_BUSY         1   // reading
#define CD_RTN_ERR_DISK     2   // Cd_ready_cb: the drive reported a disk error
#define CD_RTN_ERR_SECTOR   3   // Cd_ready_cb: the sector delivered is not the one expected
#define CD_RTN_ERR_SUM      4   // checksum mismatch after the read (Cd_read ignores it with CD_SUM_IGNORE)
#define CD_RTN_ERR_OVERRUN  5   // Cd_ready_cb: the next ring slot is still full (Cd_read_s)
#define CD_RTN_ERR_STOPPED  6   // the drive stopped reading; Cd_read also: not ready for over 600 polls

#define CD_STATUS_FAIL      0   // Cd.Status: the last callback was not DslComplete (also the start value in Xa_play)
#define CD_STATUS_OK        1   // DslComplete; Xa_seek increments it instead, so any other value is good too

#define XA_RTN_STOP         0   // Cd.Xa_rtn_no, Xa_control_stop: XA not playing
#define XA_RTN_INIT         1   // Xa_control_init: waiting for the start commands of Xa_play
#define XA_RTN_PLAY         2   // Xa_control_play: playing
#define XA_RTN_END          3   // Xa_control_end: stop the drive, then XA_RTN_STOP

#define XA_SEG_CHAN         0   // XA segment table entry: channel
#define XA_SEG_START        1   // start, in XA_SEG_UNIT sectors
#define XA_SEG_LEN          2   // length, in XA_SEG_UNIT sectors
#define XA_SEG_WORDS        3   // USHORTs per entry
#define XA_SEG_UNIT         16  // sectors per unit of start and length
#define XA_END_MARGIN       30  // sectors End_sector stops short of the segment end

#define CD_TYPE_XA          0   // Cd.Type, Xa_play: XA audio, nothing for Cd_ready_cb to copy
#define CD_TYPE_DIRECT      1   // Cd_read: sectors are copied to Read_adr
#define CD_TYPE_RING        2   // Cd_read_s: sectors are copied to the ring slots at Buff_adr

#define CD_RAMP_DOWN        0   // Change_volume: from Cd.Vol down to 0
#define CD_RAMP_UP          1   // from 0 up to Cd.Vol (any nonzero value)

#define CD_MONO             0   // Cd.Stereo_flg, Cd_set_stereo mode (any value but CD_STEREO)
#define CD_STEREO           1

#define CD_SUM_STEP         512 // bytes between the words XORed into Cd.Sum

#define CD_SUM_CHECK        0   // Cd.Check_sum_flg: verify the checksum (the value outside the background image read)
#define CD_SUM_IGNORE       1   // accept a mismatch (nothing sets it)
#define CD_SUM_CHECK_BS     2   // set around the background image (BS) read; verifies like CD_SUM_CHECK

typedef struct CD
{
    UCHAR Cd_rtn_no;                    // data-read state, CD_RTN_*
    UCHAR Xa_rtn_no;                    // XA playback state, XA_RTN_*
    UCHAR Check_sum_flg;                // CD_SUM_*
    UCHAR Type;                         // kind of transfer, CD_TYPE_*
    DslLOC Fpos;                        // disc position (minute/second/sector) passed to seek/read commands
    ULONG Fsize;                        // file size in bytes
    ULONG Fsize_now;                    // bytes remaining to read
    ULONG Fsize_read;                   // bytes successfully read so far
    ULONG Fsector;                      // file start sector (absolute)
    USHORT Fsector_num;                 // sectors still to read
    USHORT Fsector_read;                // sectors read so far (only counted)
    USHORT Fno;                         // file number, stored by Cd_read/Cd_read_s and by some of their callers
    UCHAR Fsum;                         // expected checksum, from floc[] or set by the caller
    UCHAR Sum;                          // XOR of the low byte of every 128th word of the data read
    ULONG Sum_cnt;                      // bytes covered by Sum so far
    ULONG Start_sector;                 // XA playback start sector
    ULONG Current_sector;               // current disc sector being processed
    ULONG End_sector;                   // XA playback end sector
    ULONG* Read_adr;                    // destination pointer for direct reads
    UCHAR Use_mode;                     // CD_USE_*
    UCHAR Limit_break;                  // calls of Xa_control_play since the last good callback; >60 ends XA
    UCHAR Time_ctr;                     // cleared at the start of each file read, not used elsewhere
    UCHAR Status;                       // CD_STATUS_*
    UCHAR Result[12];                   // [0..7] last callback result; [5..8] read as a DslLOC by Xa_ready_cb
    UCHAR Param[4];                     // not used
    UCHAR Work_buf[CD_SECTOR];          // sector read scratch buffer
    DslFILTER Filter;                   // XA channel filter
    DslATV Cdvol;                       // CD audio mix levels
    ULONG Vol;                          // CD mix volume used by Cd_set_stereo/Change_volume, 120 after Cd_init
    ULONG* Buff_adr;                    // ring-buffer base address
    UCHAR Read_ctr;                     // ring-buffer write head (sector intake)
    UCHAR Write_ctr;                    // ring-buffer read head (SPU output)
    UCHAR First_flg;                    // 0 until the first ring slot is consumed
    UCHAR Stereo_flg;                   // CD_STEREO or CD_MONO
    UCHAR Ring_status[CD_RING_BUFFERS]; // per-slot state, CD_RING_EMPTY or CD_RING_FULL
    USHORT Ring_size[CD_RING_BUFFERS];  // byte count of data in each ring slot
} CD;

typedef struct
{
    USHORT no[9];   // floc[] indices of the XA files, copied from Xa_no
} XA_NO_COPY;

extern CD Cd;
extern fpos floc[];

/*
    reset the ring slots, initialise the CD-ROM library (double speed, no
    callbacks), clear STAT_VOICE_OVER, reset the read and XA state and set
    stereo output at volume 120
 */
VOID Cd_init(VOID);

/*
    per-frame dispatcher; runs Xa_control while XA is in use
 */
VOID Cd_system_control(VOID);

/*
    start XA playback of one segment and queue the CD-ROM commands; sets
    STAT_VOICE_OVER and ramps the volume up

    mode      XA_MODE_STAGE: XA file Xa_no[Stage_no + 1] with table G.pXa_sector
                  (STAGE_8: Xa_no[8] with Xa_sector08)
              XA_MODE_OTHER (any nonzero): Xa_no[0] with Xa_sector00
    no        segment index in the table; an entry is {channel, start, length},
              start and length in units of 16 sectors, the channel is also added
              to the sector position, the end is set 30 sectors short of the segment end
 */
VOID Xa_play(ULONG mode, ULONG no);

/*
    stop XA serial output, ramp the volume down, go to XA_RTN_END
 */
VOID Xa_error(VOID);

/*
    run the handler of the current Xa_rtn_no through the jump table
 */
VOID Xa_control(VOID);

/*
    end XA use: clear Use_mode, Limit_break and STAT_VOICE_OVER, set XA_RTN_STOP
 */
VOID Xa_control_stop(VOID);

/*
    wait (VSync) until the CD-ROM command queue drains, then go to XA_RTN_PLAY
 */
VOID Xa_control_init(VOID);

/*
    CD sync callback while the XA start commands run; copies result into Cd.Result.
    On DslComplete it increments Status, clears Limit_break and, once the command
    queue is empty, installs Xa_ready_cb; otherwise sets CD_STATUS_FAIL

    intr      CD-ROM interrupt status (DslComplete or other)
    result    8 result bytes of the command
 */
VOID Xa_seek(UCHAR intr, UCHAR* result);

/*
    CD sync callback during XA playback; copies result into Cd.Result.
    On DslComplete it sets CD_STATUS_OK, clears Limit_break, sets Current_sector
    from result bytes 5-7 and goes to XA_RTN_END once End_sector is reached;
    otherwise sets CD_STATUS_FAIL

    intr      CD-ROM interrupt status (DslComplete or other)
    result    8 result bytes of the command
 */
VOID Xa_ready_cb(UCHAR intr, UCHAR* result);

/*
    XA play state: while the drive is ready, requests the play position on every
    other call. Goes to XA_RTN_END when the drive is ready and Status is
    CD_STATUS_FAIL, when Current_sector is before Start_sector, or after more
    than 60 calls without Limit_break being cleared
 */
VOID Xa_control_play(VOID);

/*
    XA_RTN_END handler: remove the sync callback, pause the drive, go to
    XA_RTN_STOP, clear STAT_VOICE_OVER, turn serial input off, ramp the volume down
 */
VOID Xa_control_end(VOID);

/*
    blocking file read from the CD-ROM; a failed read is restarted until it succeeds

    File_no   floc[] index (modes 0/1); stored in Cd.Fno
    Address   destination buffer
    Mode      CD_READ_*
    Mess      not used
    returns   number of bytes read
 */
ULONG Cd_read(ULONG File_no, ULONG* Address, ULONG Mode, UCHAR* Mess);

/*
    streaming file read for VAB body loads; Cd_ready_cb fills 12 ring slots of
    2048 bytes at Address, this function sends them to the SPU; a failed disc
    read is restarted

    File_no   floc[] index (CD_STREAM_FILE); stored in Cd.Fno
    Mode      CD_STREAM_*
    Address   ring-buffer base, 12 * 2048 bytes
    Vab_id    VAB the body is loaded into
    Mess      not used
    returns   Cd.Fsize_read, or 0xFFFFFFFF when an SPU transfer fails
 */
ULONG Cd_read_s(ULONG File_no, ULONG Mode, ULONG* Address, ULONG Vab_id, UCHAR* Mess);

/*
    CD sync callback during file reads; copies result into Cd.Result and sets
    Cd.Status to CD_STATUS_OK on DslComplete, otherwise CD_STATUS_FAIL

    intr      CD-ROM interrupt status
    result    8 result bytes of the command
 */
VOID Cd_cdsync_cb(UCHAR intr, UCHAR* result);

/*
    CD data-ready callback: checks the sector position, copies the data to
    Read_adr (CD_TYPE_DIRECT) or a ring slot (CD_TYPE_RING), accumulates the XOR
    checksum and removes itself after the last sector. Sets Cd_rtn_no to
    CD_RTN_ERR_DISK, CD_RTN_ERR_SECTOR or CD_RTN_ERR_OVERRUN on failure

    intr      DslDataReady to copy a sector, DslDiskError for a disk error; others ignored
    result    not used
 */
VOID Cd_ready_cb(UCHAR intr, UCHAR* result);

/*
    select stereo or mono output, then apply the current Cd.Vol

    mode      CD_STEREO; anything else (CD_MONO) = mono
 */
VOID Cd_set_stereo(ULONG mode);

/*
    program the CD audio mix levels with DsMix

    vol       volume 0-255; stereo uses vol on L->L and R->R,
              mono uses vol / 2 on all four paths
 */
VOID Set_volume(ULONG vol);

/*
    ramp the CD mix volume in steps without delay; Cd.Vol is not changed

    mode      CD_RAMP_UP (any nonzero): from 0 up to Cd.Vol
              CD_RAMP_DOWN: from Cd.Vol down to 0
 */
VOID Change_volume(ULONG mode);

#endif      // CD_H
