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

extern UCHAR Stage6_poly_tbl[];        // flash object sprite table: tpage, clut, uv, size (10 bytes per entry)
extern UCHAR* Stage6_msg_ptr_tbl[];        // pointers to each message line (entries 3 and 18 are the blank line)
extern UCHAR Stage6_msg_buf_w[];        // message print buffer
extern UCHAR Stage6_rnd_tbl[];        // random clut index table
extern UCHAR Stage6_msg_len_tbl[];        // chars per message line
extern USHORT Stage6_file_tbl[];        // CD file numbers for the 3 stage TIM loads
extern UCHAR Stage6_obj_tbl[];        // flash object table (8 bytes per entry)
extern UCHAR* Stage6_obj_adr_top;        // current object table pointer
extern ULONG Stage6_flash_flg;        // visibility bits for the flash sequence
extern USHORT Stage6_flash_timer_end;        // flash sequence frame counter
extern SHORT Stage6_object_num;        // number of objects
extern USHORT Stage6_flash_ph_0;        // 0: timed sequence, 1: random flicker
extern UCHAR Stage6_rnd_clut_p;        // random clut index
extern UCHAR Stage6_rnd_prev_0;        // previous random clut index
extern SHORT Stage6_fade_step_mode;        // fade step
extern SHORT Stage6_fade_value;        // fade value
extern UCHAR Stage6_fade_num_0;        // Fade_status id
extern UCHAR Stage6_exit_req_type;        // exit requested
extern UCHAR Stage6_dmy_type;        // unreferenced padding byte
extern UCHAR Stage6_cut_sel_0;        // next cut number
extern LIGHT_CUT_DATA* Stage6_light_bak_w;        // saved room light data
extern ULONG Stage6_msg_state_type0;        // message state machine
extern ULONG Stage6_msg_timer;        // message char timer
extern ULONG Stage6_mess_line;        // message line index
extern ULONG Stage6_msg_chr_t;        // char index in line
extern ULONG Stage6_msg_cnt;        // loop index for message draw
extern UCHAR Stage6_msg_bs;        // message table base
extern ULONG Stage6_msg_idx_a;        // message length table index
extern LONG Stage6_f_cnt;        // frame counter
extern UCHAR Stage6_unused_bcdc_min;        // unused
extern UCHAR Stage6_unused_bcd8_end0;        // unused
extern UCHAR Stage6_unused_bcec;        // unused
#ifndef DISC2
extern UCHAR Stage6_data_tail[4];        // trailing image bytes, not read by any code
#endif
extern UCHAR Stage6_dmy_b[34];        // unreferenced padding
extern ULONG Stage6_unused;        // unreferenced
extern USHORT Stage6_unused_bce2;        // unused
extern USHORT Stage6_unused_bc6e_id0;        // unused

// stage main hook word in the image, set in STAGE6.C
extern CODE_PTR pStage6_sce;

/*
    stage 6 main hook: initialises the stage, then runs the per-frame
    update loop (never returns normally).
*/
static VOID Stage6_main(VOID);

/*
    initialises stage 6: suspends the task, sets geometry and screen
    modes, resets the work data, loads the stage's TIM files, plays
    the stage 7 XA cutscene, fades all buffers to black, then starts
    the fade in.
*/
static VOID Stage6_init(VOID);

/*
    waits for the fade to finish and the XA voice to stop, saves the
    exit cut and the room light data back to the room, restores the
    scene's geometry, background and BGM, then ends the task.
*/
static VOID Stage6_exit(VOID);

/*
    runs the flash sequence for the stage's flashing objects: phase 0
    shows or hides object sets at fixed frame counts, phase 1 flickers
    between random clut indices.
*/
static VOID Stage6_flash_ctrl(VOID);

/*
    runs the per-frame stage update: drives the fade, the message
    print state machine and the flash sequence; pressing pad 0x800
    during the timed flash phase starts the exit fade.
*/
static VOID Stage6_update(VOID);

/*
    builds a POLY_FT4 for each visible flash object and adds it to
    this frame's display list.
*/
static VOID Stage6_draw(VOID);

/*
    shows or hides the flash objects: Stage6_flash_flg bit idx selects
    vis_val for object idx, or clears it when clr_flg is set; objects
    whose type byte isn't 16 are always hidden.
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
