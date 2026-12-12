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

#include "TYPES.H"

#include <LIBGTE.H>
#include "STATUS.H"

typedef struct GAME
{
    UCHAR Doordemo_flg;     // door-transition sequence state, DOORDEMO_*
    UCHAR Plight_flg;       // 1 requests the temporary player light, cleared by Gun_light_reset
    UCHAR Plight_cnt;       // Gun_light_set step 0, 1, then 2 = done
    UCHAR Plight_col[3];    // player light RGB
    ULONG Plight_bak[10];   // copy of the current cut's light data (0x28 bytes), restored by Gun_light_reset
    VECTOR Plight_pos;      // player light position
    ULONG Move_flg;         // bit 0 set when the frame ran the enemy/player update; Esp_move runs while non-zero
    ULONG Stop_bak;         // G.Stop_flg saved when a door, status or save sequence starts
} GAME;

typedef struct PDEMO
{
    UCHAR Stage_no;         // stage index
    UCHAR Room_no;          // room index
    UCHAR Cut_no;           // cut index
    UCHAR Equip_id;         // equipped weapon id
    UCHAR Equip_no;         // equipped weapon slot
    UCHAR Key_idx;          // key config index
    UCHAR Player_id;        // player character id
    UCHAR Dummy;            // unused
    ITEM_WORK Item_wk[11];  // inventory used by the demo
    USHORT Pdemo_cnt;       // number of recorded input frames
    SHORT Pos_x;            // player position x
    SHORT Pos_y;            // player position y
    SHORT Pos_z;            // player position z
    SHORT Cdir_y;           // player direction y
    USHORT Padd[900];       // recorded pad state, one entry per frame
} PDEMO;

extern GAME Game;
extern PDEMO demo_tbl0;
extern UCHAR Key_idx_last_2;

#define Demo demo_tbl0  // name used in code; the variable keeps demo_tbl0 because uninitialised globals are linked in name order

/*
    main game task: runs the per-frame loop (door sequence, countdown timer,
    enemy and player update, drawing) until SYS_IN_GAME clears or a demo ends,
    then resets the globals and chains to the title task; chains to the ending
    task instead while SYS_ENDING is set
    in the Japanese build pad 1 Start also opens the status screen, and the
    status key opens it on the map page (ST_TYPE_MAP)
 */
VOID Game_loop(VOID);

/*
    task that waits for LogoSync to be raised, clears it and ends
 */
VOID Game_pad_wait_task(VOID);

/*
    door transition: runs the door sequence, moves the player and camera cut
    to the destination in G.pSce_aot_on, loading the stage (if it changed)
    and the room
 */
VOID Set_door(VOID);

/*
    switch on the gun light: saves the current cut's light data in Plight_bak
    and turns its third light into a light in front of the player; called each
    frame while Plight_flg bit 0 is set, the colour is raised to full on the
    first call and to half on the second
 */
VOID Gun_light_set(VOID);

/*
    restore the light data saved in Plight_bak into the current cut; clears
    Plight_flg and Plight_cnt once Plight_cnt has reached 2
 */
VOID Gun_light_reset(VOID);

#endif      // GAME_H
