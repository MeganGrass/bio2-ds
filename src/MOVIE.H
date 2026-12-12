/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\MOVIE.H
 */

#ifndef MOVIE_H
#define MOVIE_H

#include "TYPES.H"

#if defined(LOCALE_JA_JP) || defined(LOCALE_TEX_PAL)
#define CAPTION_NONE        0xFF        // Caption_id of a movie without subtitles
#define CAPTION_RAW         0x80        // Caption_id bit: the caption file is not compressed
#define CAPTION_INDEX       0x7F        // Caption_id bits that index Caption_list
#ifdef LOCALE_DE_DE
#define CAPTION_WORK_OFS    0xCDC0      // caption memory offset from the work base, before the run-level buffer sizes
#else
#define CAPTION_WORK_OFS    0xDDC0      // caption memory offset from the work base, before the run-level buffer sizes
#endif
#define CAPTION_IMAGE_SIZE  0x2000      // pixels in a decompressed subtitle image
#define CAPTION_STEP        0x800       // pixels decompressed per frame
#define CAPTION_WH_RAW      0x00200100  // VRAM w | (h << 16) of an uncompressed image
#define CAPTION_WH          0x00200180  // VRAM w | (h << 16) of a decompressed image
#define CAPTION_TBL_END     0xFFFF      // Start_frame that ends a table
#endif

#define MOVIE_TITLE         0           // Movie_tbl row, named after its STR file; the PAL locales add rows 18, 19 (VIRGIN_STR)
#define MOVIE_R200          1
#define MOVIE_R200_2        2
#define MOVIE_OPN1ST        3
#define MOVIE_R10B          4
#define MOVIE_R200_3        5
#define MOVIE_R505          6
#define MOVIE_R505_2        7           // starts further into the same file
#define MOVIE_R108          8
#define MOVIE_R109          9
#define MOVIE_R204          10
#define MOVIE_R408          11
#define MOVIE_R700          12
#define MOVIE_R703          13
#define MOVIE_R704          14
#define MOVIE_OPN2ND        15
#define MOVIE_OPN2NDR       16
#define MOVIE_R704_2        17          // starts further into the same file

#ifdef LOCALE_DE_DE
#define MOVIE_RING_SIZE     0x14        // CD stream ring buffer size in sectors
#else
#define MOVIE_RING_SIZE     0x16        // CD stream ring buffer size in sectors
#endif

typedef struct CAPTION_TBL
{
    USHORT Start_frame;  // stream frame number it appears at, 0xFFFF ends the table
    UCHAR Disp_count;    // frames it stays up
    UCHAR No;            // not read
    UCHAR Height;        // not read
    UCHAR Pos_x;         // x within the display buffer
    USHORT Pos_y;        // y within the display buffer
} CAPTION_TBL;

typedef struct CAPTION_ID
{
    CAPTION_TBL* pTbl_ptr; // subtitle timing table
    ULONG Filecode;        // floc[] index of the caption image file
    ULONG CaptionBuffId;   // not read
} CAPTION_ID;

typedef struct CAPTION
{
    CAPTION_TBL* pTbl_ptr; // current subtitle
    UCHAR* pBuff;          // next byte of the loaded file
    UCHAR* pSuper_buff;    // image uploaded to VRAM
    ULONG* pAdr;           // not used
    USHORT End_of_jimaku;  // non-zero when there is nothing more to show
    USHORT Decomp_end;     // 0 decompressing, 1-2 drawing, 3-4 erasing, 5 advancing
    ULONG Decomp_size;     // pixels decompressed so far
} CAPTION;

typedef struct MOVIE_TBL
{
    ULONG Filecode;     // floc[] index of the STR file
    USHORT N_frame;     // stream frame number at which playback ends
    USHORT Caption_id;  // Caption_list index with CAPTION_RAW, or CAPTION_NONE; only JA/TEX_PAL builds read it
    USHORT Cancel;      // non-zero if the pad can skip the movie
    USHORT Disp_w;      // display width
    USHORT Isrgb24;     // 1 if the movie is RGB24, 0 if 16-bit
    USHORT pad_0e;      // padding
    ULONG Pos;          // display position, x | (y << 16)
    USHORT Work_top;    // frame-buffer base: 0 MOVIE_FRAME_BUF0, 1 MOVIE_FRAME_BUF1, 2 G.pFree_work
    USHORT Rl_size;     // run-level buffer size in bytes
    USHORT Attribute;   // flags: 1 BG_MODE_NONE while playing, BG_MODE_ROOM after; 2 inherit the previous movie's skip
                        // and allow skipping from the first frame (always in the Japanese build); 4 save the VRAM in
                        // two pieces; 8 play over the game screen; 0x40 black / 0x80 white background after;
                        // 0x100 two run-level buffers
    USHORT Volume;      // percent of Volume_Bgm; the Japanese build uses it as the volume itself
    USHORT Free;        // start sector offset in units of MOVIE_FREE_UNIT sectors
    USHORT pad_1e;      // padding
} MOVIE_TBL;

typedef struct VM_WORK
{
    ULONG* Rl_buff[2];      // run-level decode buffers, selected by Cbuf_id
    ULONG* pImage_buff;     // decoded MDEC image output buffer
    USHORT End_frame;       // last frame of the movie
    USHORT Movie_volume;    // playback volume: table Volume scaled by Volume_Bgm (not in the Japanese build)
    UCHAR Rno;              // state: 0 init, 1 main, 2 exit
    UCHAR Cbuf_id;          // Rl_buff selector
    USHORT Movie_w;         // display width
    UCHAR Movie_sync;       // cleared by Init_movie_work, set by Mdec_callback after a frame's last strip
    UCHAR Status;           // 1 if opening or reading the stream timed out
    UCHAR Eom;              // 0 playing, 1 ended, 2 cancelled or stream time-out
    UCHAR Free0;            // Movie_exit step
    USHORT Frame;           // current frame counter
    USHORT Volume;          // not used
    ULONG Start_sector;     // stream start sector
    USHORT Movie_cancel;    // skip-enable flag, copied from MOVIE_TBL.Cancel
} VM_WORK;

typedef struct VM_DISP
{
    RECT Rect;             // MDEC strip upload rect
    TILE Cinesco[2][2];    // not used
    ULONG Cine_switch;     // not used
    USHORT Pos_x;          // VRAM x of the first strip: 0 for a 320 wide stream, else 0x30
    USHORT Cur_pos_x;      // x of the strip being uploaded
    USHORT Pos_y;          // y offset of the picture
    USHORT Width;          // strip width in VRAM, in 16-bit units
    USHORT Size;           // decoded strip size, in words
    USHORT Count;          // strips uploaded so far
    USHORT Loop;           // strips per frame
    USHORT Attribute;      // MOVIE_TBL.Attribute; a skip sets 0x40 and clears 0x80
    USHORT Isrgb24;        // 1 if the movie is RGB24, 0 if 16-bit
} VM_DISP;

typedef struct VM_FRAME
{
    USHORT No;      // current stream frame
    USHORT Old_no;  // previous stream frame
    USHORT Pic_h;   // picture height: the stream height rounded to a multiple of 16
    USHORT Dummy;   // padding, not used
} VM_FRAME;

/*
    prepares playback of a movie: picks the work-buffer base, sets the display
    fields from Movie_tbl, resets Vm_work, sets SYS_MOVIE (clears
    SYS_MOVIE_UPDATE) and clears the vibration queues. For a movie with
    Attribute flag 2 after a cancelled one (Eom 2), the movie is marked ended:
    skipped without flag 8, else opened but ended after its first main frame.

    Id    Movie_tbl row, MOVIE_*
 */
VOID Init_movie_work(ULONG Id);

/*
    runs the movie state machine (Vm_work.Rno: init, main, exit) until Rno
    reaches 2 or more; a call made with Rno already there runs one handler
    pass. The draw buffer flips after any pass that leaves Vm_work.Frame nonzero
 */
VOID Movie(VOID);

#ifdef _MOVIE_C_

/*
    init state: sets the movie volume and opens the stream, then advances to the
    main state. With Attribute flag 8 and an RGB24 movie the VRAM under it is
    saved first. Without flag 8, flag 1 turns fade 0 off and sets BG_MODE_NONE.
    Goes to the exit state through Movie_end on a stream time-out or (without
    flag 8) if Vm_work.Eom is already set. Starts the subtitles (Caption_set) in
    the builds that have them.
 */
static VOID Movie_init(VOID);

/*
    main state: decodes and displays one stream frame, clearing the target VRAM
    on the first frames (the first also starts the XA audio, except for
    MOVIE_R704_2). START skips a movie with Movie_cancel set, from frame 61 or,
    with Attribute flag 2, from the first (Japanese build: always from the
    first). On end, skip or time-out it sets Vm_work.Eom and, on an odd frame,
    advances to the exit state and calls Movie_end
 */
static VOID Movie_main(VOID);

/*
    closes the stream and sets the background for after the movie from the
    Attribute flags (1 mode 0, 0x40 black, 0x80 white). A 16-bit movie with flag
    8 also sets mode 0 and BG_CHG_REDRAW; any other movie resets G.Movie_Isrgb24
    and Vm_work.Movie_w to 16-bit, 320 wide, which Movie applies while
    SYS_MOVIE_UPDATE is set (set here without flag 8)
 */
static VOID Movie_end(VOID);

/*
    exit state, one Vm_work.Free0 step per call, ending by clearing SYS_MOVIE.
    Flag 8, RGB24: step 0 restores the saved VRAM (two pieces with flag 4) and
    redraws the background, step 1 clears Main.Bg_chg_flg. Flag 8, 16-bit: step
    1's clearing at once. Without flag 8: step 1 clears SYS_MOVIE_UPDATE
 */
static VOID Movie_exit(VOID);

#endif      // _MOVIE_C_

/*
    opens the stream of a movie, sets up the run-level and image buffers and
    waits for the first frame

    Movie_id    Movie_tbl row, MOVIE_*
    returns     0 on success, 1 on time-out
 */
ULONG Open_movie(ULONG Movie_id);

/*
    decodes and displays the next stream frame

    returns   0 while playing, 1 at end of movie, 2 on stream time-out
 */
ULONG Play_movie(VOID);

/*
    stops the stream and XA audio and releases the CD-ROM callbacks
 */
VOID Close_movie(VOID);

#ifdef _MOVIE_C_

/*
    decodes the current run-level buffer into the image buffer and starts the
    strip upload; steps the subtitles (Caption_print) in the builds that have them
 */
static VOID RuntoImage(VOID);

/*
    MDEC output callback: services a pending CD streaming interrupt, uploads the
    decoded strip to VRAM and requests the next one, or marks the frame synced
    after the last strip
 */
static VOID Mdec_callback(VOID);

/*
    fades the movie audio in: steps the XA volume from 0 up to
    Vm_work.Movie_volume, with no wait between steps
 */
static VOID Movie_xa_start(VOID);

/*
    fades the movie audio out: steps the XA volume down from
    Vm_work.Movie_volume by 2, then to 0, with no wait between steps
 */
static VOID Movie_xa_stop(VOID);

/*
    sets the XA mix volume: stereo when G.Sound_mode is 0, else mono at half

    Volume    volume, 0 to Vm_work.Movie_volume
 */
static VOID Set_movie_volume2(ULONG Volume);

/*
    sets the CD mode and seeks back to the first file (no callers)

    Mode      0 double speed, size0 sectors; else double speed, 2340-byte
              sectors with filter
    returns   1 on success, 0 on time-out
 */
static LONG CdReset2(LONG Mode);

#if defined(LOCALE_JA_JP) || defined(LOCALE_TEX_PAL)
/*
    starts the subtitles of a movie: places the caption memory, resets pCaption
    and loads the caption image file. The Japanese build places image and file
    in the caption memory; the others decompress into CAPTION_IMAGE_BUF and load
    a raw file straight there.

    Caption_tbl_no    MOVIE_TBL.Caption_id: Caption_list index with CAPTION_RAW,
                      or CAPTION_NONE for no subtitles
 */
static VOID Caption_set(USHORT Caption_tbl_no);

/*
    per-frame subtitle step: decompresses the current subtitle's image, draws it
    into both display buffers, erases it from both when its time is over and
    advances to the next one

    Frame_no    current stream frame
 */
static VOID Caption_print(ULONG Frame_no);

/*
    expands pixels from pAdr into the image buffer, writing each byte three
    times; two zero bytes are followed by a count of further zero pixels

    pAdr    compressed data
    Size    maximum pixels to expand
 */
static VOID Decomp_caption(UCHAR* pAdr, ULONG Size);
#endif

#endif      // _MOVIE_C_

#endif      // MOVIE_H
