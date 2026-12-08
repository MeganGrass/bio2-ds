/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\DOOR_EX.H
 */

#ifndef DOOR_EX_H
#define DOOR_EX_H

#include "DEF\TYPES.H"
#include <LIBGPU.H>
#include "DOOR.H"

// "clear" logo sprite and its zoom, one 0x2C byte object
typedef struct
{
    POLY_FT4 Ft4;       // sprite
    SHORT Dx;           // extra half-width while zooming; negative once done
    SHORT Dy;           // extra half-height, Dx >> 2
} DOOR_EX_LOGO;

// clear-screen file (STG_NXT, loaded at DOOR_EX_DATA_ADDR): Door_proc_ex_init maps the TIM at its
// start; the EDT/VH block copied to DOOR_SND_HEAD_ADDR is at offset 0x2A20, the sample body follows it
typedef struct
{
    UCHAR Unk_0000[0x2A20];        // bytes before the sound block (starts with the TIM)
    DOOR_SND_HEAD Snd_head;        // EDT/VH block
} DOOR_EX_FILE;

extern DOOR_EX_WORK Door_exb_work; // Extreme Battle clear-sequence state
// declared ahead of its definition: DOOR_EX.C defines it after Door_proc_ex_init, which reads it, and
// that position fixes its place in the read-only data
extern const UCHAR StgNxt[]; // Cd_read message string for the clear-screen file ("stg.nxt")

/*
    Extreme Battle door sequence driver: walks pDoor_proc_tbl_ex until a
    NULL entry and then exits the task
 */
VOID Door_main_ex(VOID);

/*
    phase 0: records the clear time in frames, starts a player motion and saves
    the time, rounded down to whole seconds, in ExData / ExData3. when the low
    byte of Item_flg[7] is 0xFF it additionally only flags a stage hand-over;
    otherwise it fades the BGM, loads the clear screen files and sound, plays
    XA and sets up the logo sprite. then sets up the camera and light
 */
VOID Door_proc_ex_init(VOID);

/*
    phase 1: for the remaining cnt frames animates and draws the player while
    the camera orbits, with fades 0 and 3 held at level 0x400; then sets cnt to
    60
 */
VOID Door_proc_ex_move(VOID);

/*
    phase 2: draws the held pose for cnt frames, starting a fade when 15
    remain. a stage hand-over then sets the next stage, clears SYS_DOOR_PROCESS
    and ZAPPING_EVENT_63, toggles the low byte of Item_flg[7] and ends the
    sequence; otherwise sets up the two result text lines. turns fade 3 off in
    both cases
 */
VOID Door_proc_ex_end(VOID);

/*
    phase 3: shows the zooming clear logo until the XA track ends
 */
VOID Door_proc_ex_xa_wait(VOID);

/*
    phase 4: formats the clear time, types out the time line and the second
    message line character by character, then blinks the prompt until a pad
    button is pressed; restarts the play time reference and clears
    SYS_DOOR_PROCESS and ZAPPING_EVENT_63
 */
VOID Door_proc_ex_result(VOID);

/*
    copies the current room cut into Door_exb_work.rcut and computes the
    orbit parameters for the clear cinematic
 */
VOID Door_proc_ex_rcut(VOID);

/*
    per-frame camera update: orbits around the player while easing the orbit
    centre / target towards the player's root part, reduces ViewR while ViewR
    >> 7 exceeds 0xD0, and installs the view matrix
 */
VOID Door_proc_ex_Set_View(VOID);

/*
    clears the four switch-zone points of Ex_battle_cam1 and makes it the
    current camera-switch cut
 */
VOID Door_proc_ex_vcut(VOID);

/*
    rebuilds the current cut's lighting: ambient 0x80, light 1-2 colours zero,
    light 0 grey 0x78 (L 4000) 400 above parts[8] of the player; its z position
    is taken from the part's x translation
 */
VOID Door_proc_ex_lit(VOID);

/*
    stage hand-over: points the pending door AOT at stage 6 room 0 with a fixed
    start position and direction
 */
VOID Door_proc_ex_next_set(VOID);

/*
    copies the EDT/VH block out of the clear-screen data (file STG_NXT, offset
    0x2A20) to DOOR_SND_HEAD_ADDR, opens it as VAB slot 0 and transfers the
    sample body that follows, waiting for the transfer to finish
 */
VOID Door_proc_ex_snd_load(VOID);

/*
    shrinks the clear logo sprite, 2 px of extra half-width per frame, until
    that extra reaches -2, then keeps that size and switches to the opaque
    code; sets fade 0 to level 0x400 (without the blue mask while shrinking)
    and always adds the sprite to G.pOt0 entry 5
 */
VOID Door_proc_ex_ft4_trans(POLY_FT4* pFt4);

#endif      // DOOR_EX_H
