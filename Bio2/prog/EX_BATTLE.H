/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\EX_BATTLE.H
 */

#ifndef EX_BATTLE_H
#define EX_BATTLE_H

#include "DEF\TYPES.H"

// Ex_Battle_obj_tbl entry: one quad of the briefing, a subtitle or a tile of TV static
typedef struct
{
    UCHAR disp;         // bit 0: drawn
    UCHAR type;         // bit 4: static (8-bit texture page, random palette); 0 or 1: subtitle
    UCHAR unused;       // never read
    UCHAR spr_no;       // Ex_Battle_spr_tbl index
    USHORT x;           // screen position of the top left corner
    USHORT y;
} EX_BATTLE_OBJ;

// Stage6 (STAGE6.C) stores Ex_Battle_main here and GAME.C starts it as a task. The cell is defined in
// def\LOADTASK.C and declared here because def\LOADTASK.H holds a table that only MONITOR.C may include
extern CODE_PTR pEx_battle;

/*
    the Extreme Battle opening briefing, run as task 1 through pEx_battle.
    Ex_Battle_init sets the screen up and starts the voice,
    Ex_Battle_update plays the briefing and ends the task through
    Ex_Battle_exit.
 */
VOID Ex_Battle_main(VOID);

#ifdef _EX_BATTLE_C_

/*
    takes over the screen: suspends the game task, switches to a black
    background and one frame per VSync, resets the work data, loads the three
    textures, starts the voice track and turns off fade slots 0-3. after 90
    frames it sets up fade slot 0 for Ex_Battle_update.
 */
static VOID Ex_Battle_init(VOID);

/*
    hands the screen back and ends the task: stops the voice if it is still
    playing, restores the room's light pointer, cut, projection, background
    and frame rate, starts the room's music, clears the stop flags, resumes
    the game task and restarts the play-time clock.
 */
static VOID Ex_Battle_exit(VOID);

/*
    one frame of the picture's schedule. phase 0 shows and hides the six
    subtitles at fixed frame counts (visible in the Japanese build only) and
    changes to phase 1 on frame 2525. phase 1 flickers the TV static on, with
    a new CLUT offset every frame and a sound on its first, and leaves it on
    from its 60th frame.
 */
static VOID Ex_Battle_scene_ctrl(VOID);

/*
    the briefing's main loop, one pass a frame: handles the START skip and
    the fade-out, types the current page of 10 lines one character at a time,
    redraws the finished lines, then runs Ex_Battle_scene_ctrl and
    Ex_Battle_draw.
    each line but a page's last is followed by a 21-frame pause, and a page by
    a 60-frame wait and a fade-out (quick after page 1, slow after page 2).
    when page 1 has faded it starts page 2 in the same frame; when page 2 has
    faded, or after START, it calls Ex_Battle_exit.
 */
static VOID Ex_Battle_update(VOID);

/*
    builds a quad for every object whose disp bit 0 is set, in this display
    buffer's block of Ex_Battle_poly_buf.
 */
static VOID Ex_Battle_draw(VOID);

/*
    for each object: writes disp to it if its bit of
    Ex_Battle_obj_target is set, otherwise clears it if clr_other is
    nonzero (every caller passes 0). except in the Japanese build, then hides
    every object that is not static.
 */
static VOID Ex_Battle_set_disp(UCHAR disp, CHAR clr_other);

#endif      // _EX_BATTLE_C_

#endif // EX_BATTLE_H
