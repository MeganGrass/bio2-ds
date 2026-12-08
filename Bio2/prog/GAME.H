/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\GAME.H
 */

#ifndef GAME_H
#define GAME_H

#include "DEF\TYPES.H"
#include <LIBGTE.H>
#include "STATUS.H"

struct tagGAME
{
    UCHAR Doordemo_flg;    // door-transition sequence state, DOORDEMO_* (GAME.H)
    UCHAR Plight_flg;      // non-zero requests the temporary player light (Gun_light_set)
    UCHAR Plight_cnt;      // Gun_light_set step; Gun_light_reset clears the request once it reaches 2
    UCHAR Plight_col[3];   // player-light RGB color
    ULONG Plight_bak[10];  // copy of the room light record of the cut, restored by Gun_light_reset
    VECTOR Plight_pos;     // player-light position
    ULONG Move_flg;        // GAME.C per-frame flags, accessed as a word; only bit 0 is ever set, and
                           // Esp_move runs while the word is non-zero
    ULONG Stop_bak;        // saved G.Stop_flg
};

struct tagPDEMO
{
    UCHAR Stage_no;         // stage index
    UCHAR Room_no;          // room index
    UCHAR Cut_no;           // cut index
    UCHAR Equip_id;         // equipped weapon id
    UCHAR Equip_no;         // equipped weapon slot
    UCHAR Key_idx;          // key-config index
    UCHAR Player_id;        // player character id
    UCHAR Dummy;            // unused
    ITEM_WORK Item_wk[11];  // inventory used by the demo
    USHORT Pdemo_cnt;       // number of recorded input frames
    SHORT Pos_x;            // player position x
    SHORT Pos_y;            // player position y
    SHORT Pos_z;            // player position z
    SHORT Cdir_y;           // player direction y
    USHORT Padd[900];       // recorded pad state, one entry per frame (Pad_set)
};

extern tagGAME Game;             // game-state globals
extern PDEMO demo_tbl0;          // player-demo playback record
extern UCHAR Key_idx_last_2;     // SaveData.Key_idx kept while a player demo uses its own

/*
    run the main per-frame game loop until SYS_IN_GAME clears or a demo runs
    out: the door-transition sequence, the on-screen timer, enemy/player
    updates and drawing; then reset the globals and chain to task 0. while
    SYS_ENDING is set the loop chains to task 6 instead. in the Japanese build
    pad 1 Start also opens the status screen, and the status key opens the
    direct map screen instead (ST_TYPE_MAP)
 */
VOID Game_loop(VOID);

/*
    park until the pad-off stop flag is set, then clear it and end this task
 */
VOID Game_pad_wait_task(VOID);

/*
    run the door sequence, move the player and camera cut to the destination
    given by G.pSce_aot_on and load that stage (if changed) and room
 */
VOID Set_door(VOID);

/*
    save the current camera cut's light data in Plight_bak and turn its third
    light into a gun light placed in front of the player; its colour is raised
    to full on the first frame and to half levels on the second
 */
VOID Gun_light_set(VOID);

/*
    restore the 0x28-byte light cut that Gun_light_set saved in
    Plight_bak into the current cut's slot; Plight_flg and Plight_cnt are
    cleared only once Plight_cnt has reached 2 (Gun_light_set has raised
    the light twice)
 */
VOID Gun_light_reset(VOID);

#endif // GAME_H
