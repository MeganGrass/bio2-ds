/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\MOVIE.H
 */

#ifndef MOVIE_H
#define MOVIE_H

#include <LIBGTE.H>
#include "DEF\TYPES.H"

// unused struct, carried over from the original data.h; no field is referenced anywhere in the tree
struct tagV_STR
{
    ULONG* Read_buff[2];     // double-buffered stream read pointers
    ULONG Start_frame;       // stream start frame
    ULONG End_frame;         // stream end frame
    LONG* Func1;             // callback pointer
    LONG* Func2;             // callback pointer
    DVECTOR Read_header[2];  // double-buffered stream header
    ULONG Read_id;           // stream read id
    LONG Fd;                 // stream file descriptor
    ULONG Is_interleave;     // interleaved-stream flag
    ULONG Subheader[8];      // sector subheader bytes
    ULONG Eof_flg;           // end-of-file flag
};

// per-movie playback parameters, indexed by Movie_id
struct tagMOVIE_TBL
{
    ULONG Filecode;     // floc[] index of the STR file
    USHORT N_frame;     // total frame count of the movie
    USHORT Caption_id;  // caption table id (unused)
    USHORT Cancel;      // non-zero if the pad can skip the movie
    USHORT Disp_w;      // display width
    USHORT Isrgb24;     // 1 if the movie is RGB24, 0 if 16-bit
    USHORT pad_0e;      // padding
    ULONG Pos;          // display position, x | (y << 16)
    USHORT Work_top;    // frame-buffer base: 0 = Bg_img_buf, 1 = 0x8014FC20, 2 = G.pFree_work
    USHORT Rl_size;     // run-level buffer size, in bytes
    USHORT Attribute;   // display/behaviour attribute flags
    USHORT Volume;      // percent of Volume_Bgm
    USHORT Free;        // start sector offset, in units of 5 sectors
    USHORT pad_1e;      // padding
};

// movie state machine and stream work area
struct tagVM_WORK
{
    ULONG* Rl_buff[2];      // run-level decode buffers, selected by Cbuf_id
    ULONG* pImage_buff;     // decoded MDEC image output buffer
    USHORT End_frame;       // last frame of the movie
    USHORT Movie_volume;    // current XA volume level
    UCHAR Rno;              // state index: 0 init, 1 main, 2 exit
    UCHAR Cbuf_id;          // Rl_buff/display buffer selector
    USHORT Movie_w;         // display width
    UCHAR Movie_sync;       // set by Mdec_callback when the strip upload finishes
    UCHAR Status;           // 1 if Open_movie timed out
    UCHAR Eom;              // 0 playing, 1 ended, 2 cancelled
    UCHAR Free0;            // Movie_exit state index
    USHORT Frame;           // current frame counter
    USHORT Volume;          // unused
    ULONG Start_sector;     // stream start sector
    USHORT Movie_cancel;    // skip-enable flag, copied from MOVIE_TBL.Cancel
};

// movie on-screen display state
struct tagVM_DISP
{
    RECT Rect;             // MDEC strip upload rect
    TILE Cinesco[2][2];    // letterbox bar tiles (unused)
    ULONG Cine_switch;     // letterbox enable switch (unused)
    USHORT Pos_x;          // display x position
    USHORT Cur_pos_x;      // current strip upload x position
    USHORT Pos_y;          // display y position
    USHORT Width;          // strip width, in pixels
    USHORT Size;           // decoded strip size, in words
    USHORT Count;          // strips uploaded so far
    USHORT Loop;           // strip count per frame
    USHORT Attribute;      // display/behaviour attribute flags
    USHORT Isrgb24;        // 1 if the movie is RGB24, 0 if 16-bit
};

// current and previous decoded frame numbers
struct tagVM_FRAME
{
    USHORT No;      // current frame
    USHORT Old_no;  // previous frame
    USHORT Pic_h;   // decoded picture height
    USHORT Dummy;   // padding (unused)
};

#define MOVIE_RING_SIZE 0x16  // CD stream ring buffer size, in sectors

extern VM_WORK Vm_work;          // active movie playback work area
extern VM_DISP Vm_disp;          // active movie display state
extern VM_FRAME* pVm_frm;        // current frame header, in the reused frame-buffer memory
extern DslFILE* pFile;           // DS file handle, placed right after pVm_frm
extern DslATV* pAtv;             // DS mix/volume handle, placed right after pFile
extern UCHAR* pMovie_result;     // DS command result byte, points into Ret_Value
extern UCHAR Ret_Value[8];       // DS command result staging buffer
extern DslFILTER Channel;        // DS XA channel/pad filter setting
extern DslLOC Loc;               // DS disc location used by DsIntToPos/DsRead2
extern MOVIE_TBL Movie_tbl[];    // per-movie playback parameter table

/*
    picks the frame-buffer base for Id, sets up the display size/position
    and resets Vm_work for the next playback
 */
VOID Init_movie_work(ULONG Id);

/*
    runs the movie state machine until it reaches the exit state
 */
VOID Movie(VOID);

/*
    opens the stream for Id, sets up the run-level/image buffers and waits
    for the first frame; returns 0 on success, 1 on time-out
 */
ULONG Open_movie(ULONG Movie_id);

/*
    decodes and displays the next stream frame; returns 0 while playing,
    1 at end of movie, 2 on stream time-out
 */
ULONG Play_movie(VOID);

/*
    stops the stream and XA audio and releases the DS callbacks
 */
VOID Close_movie(VOID);

#ifdef _MOVIE_C_

/*
    picks the frame-buffer base from MOVIE_TBL.Work_top, sets the display
    size/position/attribute fields from the table entry and resets the
    work area for the next playback
 */
static VOID Movie_init(VOID);

/*
    advances the movie state machine: runs the init/main/exit handler for
    Vm_work.Rno, flips the display buffer after any frame drawn
 */
static VOID Movie_main(VOID);

/*
    restores the VRAM saved under the movie, if any, and clears the
    movie-active flags
 */
static VOID Movie_end(VOID);

/*
    closes the stream and, on an overlay movie, restores the saved VRAM
    in up to two pieces
 */
static VOID Movie_exit(VOID);

/*
    decodes the current run-level buffer into the image buffer and starts
    the strip upload
 */
static VOID RuntoImage(VOID);

/*
    uploads one decoded strip and requests the next, or marks the frame
    synced once the last strip is uploaded
 */
static VOID Mdec_callback(VOID);

/*
    fades the movie XA volume in, one step per VSync
 */
static VOID Movie_xa_start(VOID);

/*
    fades the movie XA volume out, then mutes it
 */
static VOID Movie_xa_stop(VOID);

/*
    sets the XA mix volume for the current channel count (stereo or mono)
 */
static VOID Set_movie_volume2(ULONG Volume);

/*
    sets the CD mode and seeks back to the first file; returns 1 on
    success, 0 on time-out (unused, no callers)
 */
static LONG CdReset2(LONG Mode);

#endif      // _MOVIE_C_

#endif      // MOVIE_H
