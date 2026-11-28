/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\STAGE6.H
 */
#ifndef STAGE6_H
#define STAGE6_H

#include "DEF\TYPES.H"
#include "SUB.H"

#if defined(_MSC_VER)
#pragma pack(push, 1)
#endif

extern USHORT Bs_size6[24][16];        // stage 6 BS size table
extern UCHAR Bs_check_sum6[24][16];        // stage 6 BS checksum table
#ifdef DISC2
extern USHORT Xa_sector06[60][3];        // stage 6 XA sector table
#else
extern USHORT Xa_sector06[66][3];        // stage 6 XA sector table
#endif

extern UCHAR Stage6_poly_tbl[];        // flash object sprite table: tpage, clut, uv, uv size, screen size (10 bytes per entry)
extern UCHAR* Stage6_msg_ptr_tbl[];        // pointers to each message line (entries 3 and 18 are the blank line)
extern UCHAR Stage6_msg_buf_w[];        // message print buffer
extern UCHAR Stage6_rnd_tbl[];        // CLUT offsets for the random flicker
extern UCHAR Stage6_msg_len_tbl[];        // per-character typing delay (value + 1 frames)
extern USHORT Stage6_file_tbl[];        // CD file numbers for the 3 stage TIM loads
extern UCHAR Stage6_obj_tbl[];        // flash object table (8 bytes per entry)
extern UCHAR* Stage6_obj_adr_top;        // current object table pointer
extern ULONG Stage6_flash_flg;        // object select mask for Stage6_set_visi
extern USHORT Stage6_flash_timer_end;        // flash sequence frame counter
extern SHORT Stage6_object_num;        // number of objects
extern USHORT Stage6_flash_ph_0;        // 0: timed sequence, 1: random flicker
extern UCHAR Stage6_rnd_clut_p;        // current random CLUT offset
extern UCHAR Stage6_rnd_prev_0;        // previous random CLUT offset
extern SHORT Stage6_fade_step_mode;        // fade level step per frame
extern SHORT Stage6_fade_value;        // level of fade slot 0
extern UCHAR Stage6_fade_num_0;        // fade slot tested by Stage6_exit
extern UCHAR Stage6_exit_req_type;        // nonzero: the next finished fade-out exits
extern UCHAR Stage6_dmy_type;        // unreferenced padding byte
extern UCHAR Stage6_cut_sel_0;        // cut number to restore on exit
extern LIGHT_CUT_DATA* Stage6_light_bak_w;        // saved room pLight pointer
extern ULONG Stage6_msg_state_type0;        // message state machine step
extern ULONG Stage6_msg_timer;        // character delay and pause timer
extern ULONG Stage6_mess_line;        // line index on the current page
extern ULONG Stage6_msg_chr_t;        // char index in line
extern ULONG Stage6_msg_cnt;        // loop index for message draw
extern UCHAR Stage6_msg_bs;        // first message line of the current page
extern ULONG Stage6_msg_idx_a;        // Stage6_msg_len_tbl index
extern LONG Stage6_f_cnt;        // frame counter
extern UCHAR Stage6_unused_bcdc_min;        // written, never read
extern UCHAR Stage6_unused_bcd8_end0;        // written, never read
extern UCHAR Stage6_unused_bcec;        // written, never read
#ifndef DISC2
extern UCHAR Stage6_data_tail[4];        // initialised image bytes, not read by any code
#endif
extern UCHAR Stage6_dmy_b[34];        // unreferenced padding
extern ULONG Stage6_unused;        // unreferenced
extern USHORT Stage6_unused_bce2;        // written, never read
extern USHORT Stage6_unused_bc6e_id0;        // written, never read

// task entry GAME.C starts; Stage6 stores Stage6_main here
extern CODE_PTR pStage6_sce;

/*
    stage 6 task entry: initialises the stage, then runs the per-frame
    update loop, which ends the task through Stage6_exit.
*/
static VOID Stage6_main(VOID);

/*
    initialises stage 6: suspends task 0, sets stop flags, background
    mode and geometry, resets the work data, loads the three TIM files,
    starts XA segment 2, turns fade slots 0-3 off, waits 90 frames, then
    sets up fade slot 0 at level 0 (rate 2, all colours, no step).
*/
static VOID Stage6_init(VOID);

/*
    waits one frame only if the fade is unfinished and Cd.Vol is 0 (the
    call from Stage6_update comes after the fade has finished), calls
    Xa_error if XA is still playing, restores the room's pLight pointer,
    the saved cut, geometry, background mode and BGM, clears Stop_flg,
    signals task 0 and ends the task.
*/
static VOID Stage6_exit(VOID);

/*
    advances the flash sequence by one frame. phase 0 calls
    Stage6_set_visi at fixed frame counts for objects 0-11; none of those
    is type 16, so they all stay hidden. after frame 0x9DD, phase 1 picks
    a new random CLUT offset every frame and blinks objects 12-19 on a
    fixed schedule (sound at frame 1), leaving 12-19 on from frame 0x3C.
*/
static VOID Stage6_flash_ctrl(VOID);

/*
    main loop, one pass per frame: START during flash phase 0 begins a
    fade-out (step 0x400) with exit requested; adds the fade step to the
    level of fade slot 0; types the current 10-line message page and
    redraws its finished lines; runs the flash sequence and draws. 60
    frames after a page is done a fade-out starts if none is running
    (step 0x400, or 0x80 when exit is requested). when the level goes
    negative it calls Stage6_exit if exit is requested, otherwise it
    restarts with the second page and requests exit.
*/
static VOID Stage6_update(VOID);

/*
    builds a POLY_FT4 for each object whose visibility bit 0 is set and
    links it into this frame's Moji ordering table. type bit 0x10 selects
    the 8-bit texture page and adds the random CLUT offset.
*/
static VOID Stage6_draw(VOID);

/*
    for each object: writes vis_val to its visibility byte if its
    Stage6_flash_flg bit is set, else clears it if clr_flg is nonzero;
    then hides any object whose type byte isn't 16.
*/
static VOID Stage6_set_visi(UCHAR vis_val, CHAR clr_flg);

/*
    points the BS size, checksum and XA tables at stage 6's data,
    installs Stage6_main as the stage main hook, then ends the task.
*/
extern VOID Stage6(VOID);

#if defined(_MSC_VER)
#pragma pack(pop)
#endif

#endif // STAGE6_H
