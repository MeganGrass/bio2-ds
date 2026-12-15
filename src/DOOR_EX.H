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

#include "TYPES.H"

#include <LIBGPU.H>
#include "DOOR.H"

#define OT_DOOR_SPR                 5       // Ot0 layer of the clear logo

typedef struct
{
    POLY_FT4 Ft4;       // logo sprite
    SHORT Dx;           // extra half-width while zooming; negative once done
    SHORT Dy;           // extra half-height, Dx >> 2
} DOOR_EX_LOGO;

typedef struct
{
    UCHAR Unk_0000[0x2A20];        // clear-screen file (STG_NXT) up to the sound block; starts with the TIM
    DOOR_SND_HEAD Snd_head;        // EDT/VH block; the sample body follows it
} DOOR_EX_FILE;

extern DOOR_EX Dworkext;
extern const UCHAR StgNxt[];

/*
    task entry of the Extreme Battle clear sequence: runs the handlers of
    pDoor_proc_tbl_ex from Dworkext.rno up to the NULL entry, then ends the task
 */
VOID Door_main_ex(VOID);

/*
    phase 0: records the clear time in frames and starts a player motion. With
    BombFlag at BOMB_FLG_ALL it only flags a stage hand-over and stores the
    time, rounded down to whole seconds, in Ex_battle and SaveData.Ex_run_time
    [2]. Otherwise it also fades the BGM out, stores the time in [1] or [0] by
    stage, loads the clear screen and its sound, starts XA and sets up the logo
    sprite. Then sets up the camera and light
 */
VOID Door_ex_init(VOID);

/*
    phase 1: animates and draws the player for the remaining cnt frames while
    the camera orbits, with fades 0 and 3 held at level 0x400; then sets cnt to
    60
 */
VOID Door_ex_move(VOID);

/*
    phase 2: draws the held pose for cnt frames, starting a fade when 15
    remain. A stage hand-over then sets the next stage, clears SYS_DOOR and
    ZAPPING_EVENT_63, toggles BombFlag and ends the sequence; otherwise sets
    up the two result text lines. Turns fade 3 off in both cases
 */
VOID Door_ex_end(VOID);

/*
    phase 3: shows the zooming clear logo until the XA track ends
 */
VOID Door_ex_xa_wait(VOID);

/*
    phase 4: formats the clear time, types out the time line and the second
    message line character by character, then blinks the prompt until a pad
    button is pressed. Restarts the play time reference and clears SYS_DOOR and
    ZAPPING_EVENT_63
 */
VOID Door_ex_result(VOID);

/*
    copies the current room cut into Dworkext.rcut and computes the orbit
    parameters of the clear camera
 */
VOID Door_ex_rcut(VOID);

/*
    per-frame camera update: orbits around the player, easing the orbit centre
    and target towards the player's root part, shortens the focal length while
    it exceeds 208 pixels and installs the view matrix
 */
VOID Door_ex_Set_View(VOID);

/*
    clears the four switch-zone points of Ex_battle_cam1 and makes it the
    current camera-switch cut
 */
VOID Door_ex_vcut(VOID);

/*
    rebuilds the current cut's lighting: ambient 0x80, lights 1-2 black, light
    0 grey 0x78 (L 4000) 400 above parts[8] of the player; its z position is
    taken from the part's x translation
 */
VOID Door_ex_lit(VOID);

/*
    stage hand-over: points the pending door AOT at STAGE_7 room 0 with a fixed
    start position and direction
 */
VOID Door_ex_next_set(VOID);

/*
    copies the EDT/VH block out of the clear-screen data (STG_NXT, offset
    0x2A20) to DOOR_SND_HEAD_ADDR, opens it as VAB slot 0 and transfers the
    sample body that follows, waiting for the transfer to finish
 */
VOID Door_ex_snd_load(VOID);

/*
    animates the clear logo: while Dx is not negative it shrinks it by 2 px of
    extra half-width per frame, then keeps the final size and switches to the
    opaque code. Sets fade 0 to level 0x400 (without the blue mask while
    shrinking) and adds the sprite to G.pOt0 entry OT_DOOR_SPR

    pFt4  the logo primitive, Door_ex_mark_state.Ft4
 */
VOID Door_ex_ft4_trans(POLY_FT4* pFt4);

#endif      // DOOR_EX_H
