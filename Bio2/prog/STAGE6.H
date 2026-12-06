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

// Stage6_obj_tbl entry
typedef struct
{
    UCHAR disp;         // bit 0: drawn
    UCHAR type;         // bit 4: 8-bit texture page with the random CLUT offset
    UCHAR unused;
    UCHAR spr_no;       // Stage6_spr_tbl index
    USHORT x;           // screen position of the top left corner
    USHORT y;
} STAGE6_OBJ;

// task entry GAME.C starts; Stage6 stores Stage6_main here. The cell is defined in def\LOADTASK.C and
// declared here because def\LOADTASK.H holds a table that only MONITOR.C may include
extern CODE_PTR pStage6_sce;

#ifdef _STAGE6_C_

/*
    task body GAME.C starts through pStage6_sce: Stage6_init, then
    Stage6_update, which ends the task through Stage6_exit.
*/
static VOID Stage6_main(VOID);

/*
    initialises stage 6: suspends task 0, sets stop flags, background
    mode and geometry, resets the work data, loads the three TIM files,
    starts XA segment 2, turns fade slots 0-3 off in both buffers, waits 90
    frames, then sets up fade slot 0 at level 0 (rate 2, all colours, no
    step).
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
    Stage6_set_disp at fixed frame counts for objects 0-11; none of those
    is type 0x10, so outside the Japanese build they all stay hidden. after frame 0x9DD, phase 1 picks
    a new random CLUT offset every frame and blinks objects 12-19 on a
    fixed schedule (sound at frame 1), leaving 12-19 on from frame 0x3C.
*/
static VOID Stage6_flash_ctrl(VOID);

/*
    main loop, one pass per frame: START during flash phase 0 begins a
    fade-out (step 0x400) with exit requested; adds the fade step to the
    level of fade slot 0; types the current 10-line message page and
    redraws its finished lines; runs the flash sequence and draws. the
    line being typed is printed in attribute 0x4034 and again in 0x4002;
    the 0x4002 copy omits the newest character on that character's first
    frame. a line is followed by a 21-frame pause. 60 frames after a page
    is done a fade-out starts if none is running (step 0x400, or 0x80 when
    exit is requested). when the level is negative it calls Stage6_exit if
    exit is requested, otherwise it restarts with the second page and
    requests exit.
*/
static VOID Stage6_update(VOID);

/*
    builds a POLY_FT4 for each object whose disp bit 0 is set and
    links it at Moji.Moji_mode[Cbuf_id] + 3. type bit 0x10 selects an
    8-bit texture page and adds the random CLUT offset.
*/
static VOID Stage6_draw(VOID);

/*
    for each object: writes disp to its disp byte if its
    Stage6_flash_sel bit is set, else clears it if clr_other is nonzero;
    except in the Japanese build, then hides any object whose type isn't
    0x10.
*/
static VOID Stage6_set_disp(UCHAR disp, CHAR clr_other);

#endif      // _STAGE6_C_

/*
	overlay entry: points the BS size, checksum and XA tables at stage 6's data,
	stores Stage6_main in pStage6_sce, then ends the task.
*/
VOID Stage6(VOID);

#endif // STAGE6_H
