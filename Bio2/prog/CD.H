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

#include "DEF\TYPES.H"
#include <LIBDS.H>

struct fpos
{
    ULONG size;         // byte size of the file
    USHORT sector;      // low 16 bits of the start sector
    UCHAR sec_high;     // high 8 bits of the start sector
    UCHAR sum;          // file checksum
};

// start sector of a file location entry (struct fpos), joined from its two fields. both macros give the
// same value; CD_LBA_LOW reads the low field first, as DOOR.C and SND.C do, and so compiles differently
#define CD_LBA(f)           (((f).sec_high << 16) + (f).sector)
#define CD_LBA_LOW(f)       ((f).sector + ((f).sec_high << 16))

#define CD_RING_BUFFERS 12

// Cd.Ring_status[]: state of a ring slot of Cd_read_s
#define CD_RING_EMPTY       0   // free: Cd_ready_cb may copy a sector into it
#define CD_RING_FULL        1   // holds a sector Cd_read_s has not yet passed to the SPU

// Cd.Use_mode: what Cd_system_control runs each frame
#define CD_USE_NONE         0   // nothing
#define CD_USE_XA           1   // Xa_control, set by Xa_play and ended by Xa_control_stop

// Cd.Cd_rtn_no: state of the file read of Cd_read and Cd_read_s.  both restart the read on any value
// above CD_RTN_BUSY
#define CD_RTN_DONE         0   // no read running (also after Cd_read_s gives up on an SPU transfer)
#define CD_RTN_BUSY         1   // reading
#define CD_RTN_ERR_DISK     2   // Cd_ready_cb: the drive reported a disk error
#define CD_RTN_ERR_SECTOR   3   // Cd_ready_cb: the sector delivered is not the one expected
#define CD_RTN_ERR_SUM      4   // checksum mismatch after the read (Cd_read allows it when Check_sum_flg is CD_SUM_IGNORE)
#define CD_RTN_ERR_OVERRUN  5   // Cd_ready_cb: the next ring slot is still full (Cd_read_s)
#define CD_RTN_ERR_STOPPED  6   // the drive stopped reading; Cd_read also: not ready for over 600 polls

// Cd.Status: result of the last CD command callback, read by Xa_control_play only
#define CD_STATUS_FAIL      0   // it was not DslComplete (also the value Xa_play starts with)
#define CD_STATUS_OK        1   // DslComplete; Xa_seek counts upwards instead, so any other value is good too

// Cd.Xa_rtn_no: XA playback state, the index into the handler table of Xa_control
#define XA_RTN_STOP         0   // Xa_control_stop: XA not playing
#define XA_RTN_INIT         1   // Xa_control_init: waiting for the start commands of Xa_play
#define XA_RTN_PLAY         2   // Xa_control_play: playing
#define XA_RTN_END          3   // Xa_control_end: stop the drive, then XA_RTN_STOP

// Cd.Type: transfer set up by the last Xa_play, Cd_read or Cd_read_s; Cd_ready_cb picks the target by it
#define CD_TYPE_XA          0   // Xa_play: XA audio, nothing for Cd_ready_cb to copy
#define CD_TYPE_DIRECT      1   // Cd_read: sectors are copied to Read_adr
#define CD_TYPE_RING        2   // Cd_read_s: sectors are copied to the ring slots at Buff_adr

// Cd.Check_sum_flg: whether Cd_read rereads a file whose checksum does not match.  Cd_read_s checks
// whatever the value is
#define CD_SUM_CHECK        0   // check; the value outside the background image read
#define CD_SUM_IGNORE       1   // accept a mismatch; nothing sets this value
#define CD_SUM_CHECK_BS     2   // set around the background image (BS) read; checks like CD_SUM_CHECK

struct tagCD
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
    USHORT Fsector_read;                // sectors read so far (counted, no reader found)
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
    UCHAR Time_ctr;                     // cleared at the start of each file read, no other use found
    UCHAR Status;                       // CD_STATUS_*
    UCHAR Result[12];                   // [0..7] last callback result; [5..8] read as a DslLOC by Xa_ready_cb
    UCHAR Param[4];                     // no use found
    UCHAR Work_buf[2048];               // sector read scratch buffer
    DslFILTER Filter;                   // XA channel filter
    DslATV Cdvol;                       // CD audio mix levels
    ULONG Vol;                          // CD mix volume used by Cd_set_stereo/Change_volume, 120 after Cd_init
    ULONG* Buff_adr;                    // ring-buffer base address
    UCHAR Read_ctr;                     // ring-buffer write head (sector intake)
    UCHAR Write_ctr;                    // ring-buffer read head (SPU output)
    UCHAR First_flg;                    // 0 until the first ring slot is consumed
    UCHAR Stereo_flg;                   // 1=stereo output, 0=mono
    UCHAR Ring_status[CD_RING_BUFFERS]; // per-slot state, CD_RING_EMPTY or CD_RING_FULL
    USHORT Ring_size[CD_RING_BUFFERS];  // byte count of data in each ring slot
};

typedef struct { USHORT no[9]; } XA_NO_COPY;

extern tagCD Cd; // global CD/XA transfer state

extern fpos floc[]; // CD file location table (size/sector/checksum per file), defined in FILE_LOC.H

/*
    clear the ring-buffer slots, initialise the CD-ROM library with no
    callbacks, set double-speed mode, reset the read/XA state and set stereo
    output at volume 120
 */
VOID Cd_init(VOID);

/*
    per-frame dispatcher; runs the XA state machine when XA is active
 */
VOID Cd_system_control(VOID);

/*
    begin XA audio playback of segment 'no' and queue the CD-ROM commands

    mode == 0
        XA file Xa_no[Stage_no + 1] and the stage table G.pXa_sector
        Stage_no 7 only: Xa_no[8] and Xa_sector08

    mode != 0
        Xa_no[0] and Xa_sector00

    a table entry is {channel, start, length}; start and length are in units
    of 16 sectors, the channel is also added to the sector position, and the
    end position is set 30 sectors short of the segment end
 */
VOID Xa_play(ULONG mode, ULONG no);

/*
    stop XA serial output, ramp volume down, go to XA_RTN_END
 */
VOID Xa_error(VOID);

/*
    dispatch to the current XA state handler via the jump table
 */
VOID Xa_control(VOID);

/*
    clears XA use/return state, Limit_break, and the active-XA-voice status flag
 */
VOID Xa_control_stop(VOID);

/*
    wait until the CD-ROM command queue drains, then advance to XA_RTN_PLAY
 */
VOID Xa_control_init(VOID);

/*
    CD sync callback while the XA start commands run: copies the 8 result
    bytes into Cd.Result; on DslComplete, counts the completion in Cd.Status,
    clears Limit_break and, once the CD-ROM command queue is empty, hands over
    to Xa_ready_cb; otherwise sets Status to CD_STATUS_FAIL
 */
VOID Xa_seek(UCHAR intr, UCHAR* result);

/*
    CD sync callback during XA playback: copies the 8 result bytes into
    Cd.Result; on DslComplete, sets Status to CD_STATUS_OK, clears Limit_break and sets
    Current_sector from result bytes 5-7, advancing to XA_RTN_END once
    End_sector is reached; otherwise sets it to CD_STATUS_FAIL
 */
VOID Xa_ready_cb(UCHAR intr, UCHAR* result);

/*
    XA play state: while the drive is ready, requests the play position on
    every other such call; advances to XA_RTN_END if the drive is ready and
    Status is CD_STATUS_FAIL, if Current_sector is before Start_sector, or after more than
    60 calls without Limit_break being cleared
 */
VOID Xa_control_play(VOID);

/*
    XA_RTN_END handler: removes the sync callback, pauses the drive, returns to
    XA_RTN_STOP, clears the XA voice flag, turns CD serial input off and ramps
    the volume down
 */
VOID Xa_control_end(VOID);

/*
    synchronous (blocking) file read from the CD-ROM into Address; a failed
    read is restarted until it succeeds

    Mode 0/1:   read floc[File_no] (0 = VSync wait, 1 = Task_sleep wait)
    Mode 2/3:   Cd.Fsize/Fsector/Fsum already set by caller
                (2 = VSync wait, 3 = Task_sleep wait)

    Mess is not used; returns the number of bytes read
 */
ULONG Cd_read(ULONG File_no, ULONG* Address, ULONG Mode, UCHAR* Mess);

/*
    streaming (ring-buffer) file read used for VAB body loads: sectors are
    read into 12 ring slots of 2048 bytes at Address by Cd_ready_cb and
    pushed to the SPU here for VAB Vab_id; a failed disc read is restarted

    Mode 0 reads floc[File_no]; otherwise Cd.Fsize/Fsector/Fsum are already
    set by the caller. Mess is not used

    returns Cd.Fsize_read on success or 0xFFFFFFFF on SPU transfer failure
 */
ULONG Cd_read_s(ULONG File_no, ULONG Mode, ULONG* Address, ULONG Vab_id, UCHAR* Mess);

/*
    CD sync callback during file reads: copies the 8 result bytes into
    Cd.Result and sets Cd.Status to CD_STATUS_OK when intr is DslComplete, or to
    CD_STATUS_FAIL otherwise
 */
VOID Cd_cdsync_cb(UCHAR intr, UCHAR* result);

/*
    CD data-ready callback: validates the sector header, copies data into the
    target buffer (CD_TYPE_DIRECT) or into a ring-buffer slot (CD_TYPE_RING) and
    accumulates the XOR checksum; removes itself after the last sector

    sets Cd_rtn_no to CD_RTN_ERR_DISK, CD_RTN_ERR_SECTOR or
    CD_RTN_ERR_OVERRUN
 */
VOID Cd_ready_cb(UCHAR intr, UCHAR* result);

/*
    select stereo (mode==1) or mono output, then apply the current volume
 */
VOID Cd_set_stereo(ULONG mode);

/*
    program the CD audio mix levels via DsMix

    stereo:     L->L / R->R at full 'vol', no cross-mix
    mono:       all four paths at vol/2
 */
VOID Set_volume(ULONG vol);

/*
    step the CD mix from 0 up to Cd.Vol (mode != 0) or from Cd.Vol down to 0
    (mode == 0), with no delay between steps; Cd.Vol is not changed
 */
VOID Change_volume(ULONG mode);

#endif      // CD_H
