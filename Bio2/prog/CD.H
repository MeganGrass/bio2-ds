/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\CD.H
 */

#ifndef CD_H
#define CD_H

#include <LIBDS.H>
#include <LIBSPU.H>
#include <LIBSND.H>
#include "DEF\TYPES.H"

struct fpos
{
    ULONG size;         // byte size of the file
    USHORT sector;      // low 16 bits of the start sector
    UCHAR sec_high;     // high 8 bits of the start sector
    UCHAR sum;          // file checksum
};

#define CD_RING_BUFFERS 12

struct tagCD
{
    UCHAR Cd_rtn_no;                    // data-read state: 0=done 1=busy 2..6=error
    UCHAR Xa_rtn_no;                    // XA state: 0=stop 1=init 2=play 3=end
    UCHAR Check_sum_flg;                // Cd_read ignores a checksum mismatch when 1
    UCHAR Type;                         // 0=XA playback, 1=direct read, 2=ring-buffer read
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
    UCHAR Use_mode;                     // 0=idle, 1=XA active
    UCHAR Limit_break;                  // calls of Xa_control_play since the last good callback; >60 ends XA
    UCHAR Time_ctr;                     // cleared at the start of each file read, no other use found
    UCHAR Status;                       // 0 after a failed callback; set to 1 or counted up (Xa_seek) otherwise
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
    UCHAR Ring_status[CD_RING_BUFFERS]; // per-slot filled flag (0=empty, 1=full)
    USHORT Ring_size[CD_RING_BUFFERS];  // byte count of data in each ring slot
};

extern tagCD Cd; // global CD/XA transfer state

extern fpos floc[]; // CD file location table (size/sector/checksum per file), defined in FILE_LOC.H

extern const SHORT Xa_no[10]; // XA voice file codes (see Xa_play for the index used)

#ifdef DISC2
extern USHORT Xa_sector00[18][3]; // XA file 00 segment table: {channel, start, length} per entry
#else
extern USHORT Xa_sector00[16][3]; // XA file 00 segment table: {channel, start, length} per entry
#endif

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
        Stage_no 7 only: Xa_no[8] and Xa_sector00 from [13][1] ([15][1] on disc 2)

    mode != 0
        Xa_no[0] and Xa_sector00

    a table entry is {channel, start, length}; start and length are in units
    of 16 sectors, the channel is also added to the sector position, and the
    end position is set 30 sectors short of the segment end
 */
VOID Xa_play(ULONG mode, ULONG no);

/*
    stop XA serial output, ramp volume down, go to end state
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
    wait until the CD-ROM command queue drains, then advance to play state
 */
VOID Xa_control_init(VOID);

/*
    CD sync callback while the XA start commands run: copies the 8 result
    bytes into Cd.Result; on DslComplete, counts the completion in Cd.Status,
    clears Limit_break and, once the CD-ROM command queue is empty, hands over
    to Xa_ready_cb; otherwise clears Status
 */
VOID Xa_seek(UCHAR intr, UCHAR* result);

/*
    CD sync callback during XA playback: copies the 8 result bytes into
    Cd.Result; on DslComplete, sets Status to 1, clears Limit_break and sets
    Current_sector from result bytes 5-7, advancing to end state once
    End_sector is reached; otherwise clears Status
 */
VOID Xa_ready_cb(UCHAR intr, UCHAR* result);

/*
    XA play state: while the drive is ready, requests the play position on
    every other such call; advances to end state if the drive is ready and
    Status is 0, if Current_sector is before Start_sector, or after more than
    60 calls without Limit_break being cleared
 */
VOID Xa_control_play(VOID);

/*
    XA end state: removes the sync callback, pauses the drive, returns to the
    stop state, clears the XA voice flag, turns CD serial input off and ramps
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
    Cd.Result and sets Cd.Status to 1 when intr is DslComplete, or to 0
    otherwise
 */
VOID Cd_cdsync_cb(UCHAR intr, UCHAR* result);

/*
    CD data-ready callback: validates the sector header, copies data into the
    target buffer (Type==1) or into a ring-buffer slot (Type==2) and
    accumulates the XOR checksum; removes itself after the last sector

    sets Cd_rtn_no to 2 on a disk error, 3 on an unexpected sector position,
    or 5 when the next ring slot is still full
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