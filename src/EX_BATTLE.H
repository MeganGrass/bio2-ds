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

#include "TYPES.H"

#define PROJ_EX                     200     // SetGeomScreen distance of the Extreme Battle briefing

#define EX_CHARA_LEON               0       // Extreme Battle character (Chara_no, SaveData.Player_life): Leon
#define EX_CHARA_CLAIRE             1       // Claire
#define EX_CHARA_ADA                2       // Ada
#define EX_CHARA_CHRIS              3       // Chris

typedef struct
{
    UCHAR disp;         // bit 0: drawn
    UCHAR type;         // bit 4: static (8-bit texture page, random palette); 0 or 1: subtitle
    UCHAR unused;       // never read
    UCHAR spr_no;       // Ex_Battle_spr_tbl index
    USHORT x;           // screen x of the top left corner
    USHORT y;           // screen y of the top left corner
} EX_BATTLE_OBJ;

typedef struct EX_RECORD
{
    USHORT Chara_no;    // +0x00 character of the stored run: EX_CHARA_*
    SHORT Recorded;     // +0x02 1 once a run has been stored
    ULONG Time[3];      // +0x04 section times of that run, as EX_BATTLE.Run_time
} EX_RECORD;

typedef struct EX_BATTLE
{
    UCHAR Result_on;    // +0x00 set after an Extreme Battle ending; the title then opens the score page
    UCHAR Open_level;   // +0x01 0-2: levels 1 to Open_level + 1 can be chosen; saved as SaveData.Ex_open_level
    UCHAR Level;        // +0x02 level of the run, 1-3 (SaveData.Sce_timer)
    UCHAR Chara_no;     // +0x03 character of the run as EX_RECORD.Chara_no; a card load leaves a player id here until the ending sets it
    EX_RECORD Rec[3];   // +0x04 best record of each level; Rec[n] is level n + 1; saved as SaveData.Ex_rec
    ULONG Run_time[3];  // +0x34 section times of the run in VSync counts, whole seconds; saved as SaveData.Ex_run_time
} EX_BATTLE;

extern CODE_PTR pEx_battle;

/*
    Extreme Battle opening briefing, run as a task through pEx_battle (set by
    STAGE6.C, started by GAME.C when a new Extreme Battle begins)
    two pages of 10 lines type out over black with a voice track (subtitles
    in the Japanese build), then TV static and a fade-out; START skips ahead
    to the exit
 */
VOID Ex_Battle_main(VOID);

#ifdef _EX_BATTLE_C_

/*
    set up the briefing: suspend the game task, clear the background, load the
    three TIMs, start the voice, switch fade slots 0-3 off, wait 90 frames and
    set fade slot 0 for Ex_Battle_update
 */
static VOID Ex_Battle_init(VOID);

/*
    end the briefing: stop the voice if still playing, restore the room's
    light pointer, cut, projection, background and frame rate, start the room's
    music, clear the stop flags, resume the game task, restart the play-time
    clock and end this task
 */
static VOID Ex_Battle_exit(VOID);

/*
    one frame of the schedule, counted in Ex_b_scene_frame_timer
    phase 0: shows and hides the six subtitles at fixed frames (visible in the
    Japanese build only), then switches to phase 1 at frame 2525
    phase 1: TV static flickers on with a new CLUT offset every frame and a
    sound on its first, and stays on from its 60th frame
 */
static VOID Ex_Battle_scene_ctrl(VOID);

/*
    main loop, one pass per frame: handles the START skip and the fade-out,
    types the current page one character at a time, redraws the finished lines,
    then runs Ex_Battle_scene_ctrl and Ex_Battle_draw
    a line is followed by a 21-frame pause, a page by a 60-frame wait and a
    fade-out (quick after page 1, slow after page 2)
    after page 1 fades it starts page 2 in the same frame; after page 2 or
    START it calls Ex_Battle_exit
 */
static VOID Ex_Battle_update(VOID);

/*
    build a quad in this display buffer's block of Ex_b_poly_buf for every
    object whose disp bit 0 is set
 */
static VOID Ex_Battle_draw(VOID);

/*
    update the disp flag of the objects selected by Ex_b_obj_target (bit n =
    object n); outside the Japanese build then hide every object that is not
    static

    disp        value written to the selected objects
    clr_other   nonzero: also clear the objects not selected (every caller passes 0)
 */
static VOID Ex_Battle_set_disp(UCHAR disp, CHAR clr_other);

#endif      // _EX_BATTLE_C_

#endif      // EX_BATTLE_H
