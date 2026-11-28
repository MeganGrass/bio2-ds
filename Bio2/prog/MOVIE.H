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

// unused struct; no field is referenced anywhere in the tree
struct tagV_STR
{
    ULONG* Read_buff[2];
    ULONG Start_frame;
    ULONG End_frame;
    LONG* Func1;
    LONG* Func2;
    DVECTOR Read_header[2];
    ULONG Read_id;
    LONG Fd;
    ULONG Is_interleave;
    ULONG Subheader[8];
    ULONG Eof_flg;
};

// per-movie playback parameters, indexed by Movie_id
struct tagMOVIE_TBL
{
    ULONG Filecode;     // floc[] index of the STR file
    USHORT N_frame;     // stream frame number at which playback ends
    USHORT Caption_id;  // not read by any code
    USHORT Cancel;      // non-zero if the pad can skip the movie
    USHORT Disp_w;      // display width
    USHORT Isrgb24;     // 1 if the movie is RGB24, 0 if 16-bit
    USHORT pad_0e;      // padding
    ULONG Pos;          // display position, x | (y << 16)
    USHORT Work_top;    // frame-buffer base: 0 = MOVIE_FRAME_BUF0, 1 = MOVIE_FRAME_BUF1, 2 = G.pFree_work
    USHORT Rl_size;     // run-level buffer size, in bytes
    // flags: 1 background mode 1 while playing and 0 after; 2 inherit the previous movie's skip,
    // and allow skipping from the first frame;
    // 4 save the VRAM in two pieces; 8 play over the game screen; 0x40 black / 0x80 white
    // background after; 0x100 two run-level buffers
    USHORT Attribute;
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
    USHORT Movie_volume;    // playback volume: the table Volume scaled by Volume_Bgm
    UCHAR Rno;              // state index: 0 init, 1 main, 2 exit
    UCHAR Cbuf_id;          // Rl_buff selector
    USHORT Movie_w;         // display width
    UCHAR Movie_sync;       // cleared by Init_movie_work, set by Mdec_callback after a frame's last strip
    UCHAR Status;           // 1 if opening or reading the stream timed out
    UCHAR Eom;              // 0 playing, 1 ended, 2 cancelled or stream time-out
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
    TILE Cinesco[2][2];    // unused
    ULONG Cine_switch;     // unused
    USHORT Pos_x;          // VRAM x of the first strip, set from the stream width (0 for 320, else 0x30)
    USHORT Cur_pos_x;      // current strip upload x position
    USHORT Pos_y;          // y offset of the picture
    USHORT Width;          // strip width in VRAM, in 16-bit units
    USHORT Size;           // decoded strip size, in words
    USHORT Count;          // strips uploaded so far
    USHORT Loop;           // strip count per frame
    USHORT Attribute;      // display/behaviour attribute flags
    USHORT Isrgb24;        // 1 if the movie is RGB24, 0 if 16-bit
};

// current and previous stream frame numbers and the picture height
struct tagVM_FRAME
{
    USHORT No;      // current frame
    USHORT Old_no;  // previous frame
    USHORT Pic_h;   // picture height, the stream height rounded to a multiple of 16
    USHORT Dummy;   // padding (unused)
};

#define MOVIE_RING_SIZE 0x16  // CD stream ring buffer size, in sectors

extern VM_WORK Vm_work;          // active movie playback work area
extern VM_DISP Vm_disp;          // active movie display state
extern VM_FRAME* pVm_frm;        // current frame header, in the reused frame-buffer memory
extern DslFILE* pFile;           // set to the address right after *pVm_frm, never read
extern DslATV* pAtv;             // CD audio mix levels for DsMix, 32 bytes after pVm_frm
extern UCHAR* pMovie_result;     // command result byte, points into Ret_Value
extern UCHAR Ret_Value[8];       // command result staging buffer
extern DslFILTER Channel;        // XA channel/pad filter setting
extern DslLOC Loc;               // disc location used by DsIntToPos/DsRead2
extern MOVIE_TBL Movie_tbl[];    // per-movie playback parameter table

/*
    prepares movie Id for playback: picks the work-buffer base, sets up the
    display fields from Movie_tbl, resets Vm_work for the next playback,
    sets SYS_STR_MOVIE, clearing SYS_XA_MOVIE, and clears the vibration
    queues. on a movie with Attribute flag 2,
    a cancelled previous movie (Eom 2) leaves this one marked ended: without
    flag 8 it is skipped, and with flag 8 it is still opened but ends after its
    first main-state frame
 */
VOID Init_movie_work(ULONG Id);

/*
    runs the movie state machine: calls the handler for Vm_work.Rno, init (0),
    main (1) or exit (2), until Rno reaches 2 or more (a call made with Rno
    already there runs one handler pass). the draw buffer flips after any pass
    that leaves Vm_work.Frame nonzero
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
    stops the stream and XA audio and releases the CD-ROM callbacks
 */
VOID Close_movie(VOID);

#ifdef _MOVIE_C_

/*
    init-state handler: sets the movie volume and opens the stream, first
    saving the VRAM under an RGB24 movie drawn over the game screen
    (Attribute flag 8), then advances to the main state. without flag 8,
    Attribute flag 1 turns fade 0 off and sets background mode 1 once the
    stream is open. goes straight to the exit state, through Movie_end, if the
    open times out, or (without flag 8) if Vm_work.Eom is already set
 */
static VOID Movie_init(VOID);

/*
    main-state handler: decodes and displays one stream frame, clearing the
    target VRAM on the first frames (the first one also starts the XA audio,
    except for movie 0x11). START skips a movie with Movie_cancel set, from
    frame 61, or from the first with Attribute flag 2. on end of movie, skip
    or time-out it sets Vm_work.Eom, and on an odd frame advances to the exit
    state and calls Movie_end
 */
static VOID Movie_main(VOID);

/*
    closes the stream and sets the background for after the movie, as the
    Attribute flags ask (1: mode 0, 0x40: black fill, 0x80: white fill). a
    16-bit movie with flag 8 also sets mode 0 and Main.Bg_chg_flg 2. any other
    movie sets G.Movie_Isrgb24 and Vm_work.Movie_w back to 16-bit, 320 wide,
    which Movie applies to the display while SYS_XA_MOVIE is set; without flag
    8 this also sets SYS_XA_MOVIE
 */
static VOID Movie_end(VOID);

/*
    exit-state handler, one Vm_work.Free0 step per call, ending by clearing
    SYS_STR_MOVIE. RGB24 with Attribute flag 8: step 0 restores the saved VRAM
    (two pieces with flag 4) and sets up a background redraw, step 1 clears
    Main.Bg_chg_flg and SYS_STR_MOVIE. 16-bit with flag 8: does step 1's
    clearing at once. without flag 8: step 1 clears SYS_XA_MOVIE and
    SYS_STR_MOVIE
 */
static VOID Movie_exit(VOID);

/*
    decodes the current run-level buffer into the image buffer and starts
    the strip upload
 */
static VOID RuntoImage(VOID);

/*
    MDEC output callback: services a pending CD streaming interrupt, uploads
    the decoded 16-pixel-wide strip to VRAM and requests the next one, or
    marks the frame synced after the last strip
 */
static VOID Mdec_callback(VOID);

/*
    fades the movie audio in: steps the XA volume from 0 up to
    Vm_work.Movie_volume, with no wait between steps
 */
static VOID Movie_xa_start(VOID);

/*
    fades the movie audio out: steps the XA volume down from
    Vm_work.Movie_volume by 2, then sets it to 0, with no wait between steps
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
