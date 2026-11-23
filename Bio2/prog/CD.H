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
    UCHAR Check_sum_flg;                // bypass checksum when 1
    UCHAR Type;                         // 1=direct read, 2=ring-buffer read
    DslLOC Fpos;                        // current disc position (minute/sec/frame)
    ULONG Fsize;                        // file size in bytes
    ULONG Fsize_now;                    // bytes remaining to read
    ULONG Fsize_read;                   // bytes successfully read so far
    ULONG Fsector;                      // file start sector (absolute)
    USHORT Fsector_num;                 // sectors still to read
    USHORT Fsector_read;                // sectors read so far
    USHORT Fno;                         // floc[] index of the current file
    UCHAR Fsum;                         // expected XOR checksum from floc
    UCHAR Sum;                          // accumulated XOR checksum
    ULONG Sum_cnt;                      // bytes covered by Sum so far
    ULONG Start_sector;                 // XA playback start sector
    ULONG Current_sector;               // current disc sector being processed
    ULONG End_sector;                   // XA playback end sector
    ULONG* Read_adr;                    // destination pointer for direct reads
    UCHAR Use_mode;                     // 0=idle, 1=XA active
    UCHAR Limit_break;                  // frame counter; >0x3C triggers XA timeout
    UCHAR Time_ctr;                     // per-sector stall counter
    UCHAR Status;                       // callback status (0=fail, 1=ok)
    UCHAR Result[12];                   // last CD-ROM callback result bytes
    UCHAR Param[4];                     // CD-ROM command parameter staging
    UCHAR Work_buf[2048];               // sector read scratch buffer
    DslFILTER Filter;                   // XA channel filter
    DslATV Cdvol;                       // CD audio mix levels
    ULONG Vol;                          // current volume (0 - 120)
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

extern const SHORT Xa_no[10]; // per-stage XA file index, by Stage_no + 1 (see Xa_play)

#ifdef DISC2
extern USHORT Xa_sector00[18][3]; // XA file 00 sector table: stage row, then start/end sector
#else
extern USHORT Xa_sector00[16][3]; // XA file 00 sector table: stage row, then start/end sector
#endif

/*
    reset the ring-buffer slot state, initialise the CD-ROM library, set the
    drive mode, and configure the initial volume
 */
VOID Cd_init(VOID);

/*
    per-frame dispatcher; runs the XA state machine when XA is active
 */
VOID Cd_system_control(VOID);

/*
    begin XA audio playback

    mode == 0
        XA file Xa_no[Stage_no + 1] and the stage table G.pXa_sector
        stage 7 only: Xa_no[8] and Xa_sector00 from [13][1]

    mode != 0
        Xa_no[0] and Xa_sector00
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
    on DslComplete, count the completion in CD.Status, clear Limit_break
    and, once the CD-ROM command queue is empty, hands over to Xa_ready_cb;
    otherwise clears Status
 */
VOID Xa_seek(UCHAR intr, UCHAR* result);

/*
    copies the 8 result bytes into CD.Result; on DslComplete, sets Status to 1,
    clears Limit_break, and updates Current_sector, advancing to end state once
    End_sector is reached; otherwise clears Status
 */
VOID Xa_ready_cb(UCHAR intr, UCHAR* result);

/*
    monitor XA playback health and advance to end state on error/timeout
 */
VOID Xa_control_play(VOID);

/*
    stop XA transport and ramp volume back down
 */
VOID Xa_control_end(VOID);

/*
    synchronous (blocking) file read from the CD-ROM

    Mode 0/1:   read floc[File_no] (0 = VSync wait, 1 = Task_sleep wait)
    Mode 2/3:   CD.Fsize/Fsector/Fsum already set by caller

    returns the number of bytes read
 */
ULONG Cd_read(ULONG File_no, ULONG* Address, ULONG Mode, UCHAR* Mess);

/*
    streaming (ring-buffer) file read used for VAB body loads: sectors are
    read into 12 ring slots by Cd_ready_cb and pushed to the SPU here

    returns CD.Fsize_read on success or 0xFFFFFFFF on SPU transfer failure
 */
ULONG Cd_read_s(ULONG File_no, ULONG Mode, ULONG* Address, ULONG Vab_id, UCHAR* Mess);

/*
    copies the 8 result bytes into CD.Result and sets CD.Status to 1 when intr
    is DslComplete, or to 0 otherwise
 */
VOID Cd_cdsync_cb(UCHAR intr, UCHAR* result);

/*
    validates the sector header, copies data into the target buffer (Type==1)
    or into a ring-buffer slot (Type==2) and accumulates the XOR checksum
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
    ramp the CD volume up (mode != 0) or down (mode == 0)
 */
VOID Change_volume(ULONG mode);

#endif      // CD_H