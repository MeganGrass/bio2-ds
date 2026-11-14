/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\GAME.H
 */

#ifndef GAME_H
#define GAME_H

#include <LIBGPU.H>
#include "DEF\TYPES.H"
#include "MD_SUB.H"

struct tagECG_POINT
{
    UCHAR Y; // vertical position of this ECG trace point
    UCHAR H; // height of this ECG trace segment
};

struct tagITEM_MIX_DATA
{
    UCHAR Object_item_id; // item id this entry combines with the held item
    UCHAR Mix_type;       // combination result code
    UCHAR Result_item;    // item id produced by the combination
    CHAR Mixed_pix_no;    // icon index for the mixed-item display, -1 if none
};

struct tagITEM_DATA
{
    UCHAR Item_max;            // maximum count holdable for this item
    UCHAR Item_attribute;      // item behaviour flags
    UCHAR Item_num_col;        // column count used when drawing a held count
    UCHAR Item_mix_num;        // number of entries in Item_mix_data
    ITEM_MIX_DATA* Item_mix_data; // combination table for this item
};

struct tagFILE_DATA
{
    USHORT Page_max; // page count of the file, compared with St.F_page_no
    USHORT Back_h;   // background height used by St_init_disp_file
};

struct tagMAP_DATA
{
    UCHAR U;           // texture U coordinate of the room icon
    UCHAR V;           // texture V coordinate of the room icon
    UCHAR W;           // width of the room icon
    UCHAR H;           // height of the room icon
    SHORT C_pos_x;     // room icon centre X position on the map screen
    SHORT C_pos_y;     // room icon centre Y position on the map screen
    SHORT B_pos_x;     // room icon box X position on the map screen
    SHORT B_pos_y;     // room icon box Y position on the map screen
    UCHAR Map_flg;     // room-visible flags for the map display
    UCHAR Change_flag; // set when this room's icon needs to be redrawn
    UCHAR Pl0_flg;     // player 0 has visited this room
    UCHAR Pl1_flg;     // player 1 has visited this room
};

struct tagMAP_STAGE_INFO
{
    MAP_DATA* pMap_data; // this stage's MAP_DATA table
    UCHAR Room_num;      // number of entries in pMap_data
    UCHAR Map;           // map image id used to draw this stage
    USHORT File_no;      // file table index of the map background image
};

/*
    Work area of the status (inventory and item) screen. Sub_rtn0..6 are the
    state routines of the current page, the cursor and item-box fields hold
    the selection, and the *_pos_x/_pos_y pairs are the on-screen positions
    of each panel.
 */
struct tagSTATUS
{
    UCHAR Main_rtn;             // top-level status-screen state routine
    UCHAR Sub_rtn0;             // state routine of panel 0
    UCHAR Sub_rtn1;             // state routine of panel 1
    UCHAR Sub_rtn2;             // state routine of panel 2
    UCHAR Sub_rtn3;             // state routine of panel 3
    UCHAR Sub_rtn4;             // state routine of panel 4
    UCHAR Sub_rtn5;             // state routine of panel 5
    UCHAR Sub_rtn6;             // state routine of panel 6
    UCHAR Equip_item_no;        // item-box index of the currently equipped item
    UCHAR Equip_item_no_old;    // Equip_item_no from the previous frame
    UCHAR Equip_item_id;        // item id of the currently equipped item
    UCHAR Equip_item_id_old;    // Equip_item_id from the previous frame
    UCHAR Icursol_main;         // cursor position on the main item list
    UCHAR Icursol_sub;          // cursor position on the sub item list
    UCHAR Mcursol0;             // cursor position on map panel 0
    UCHAR Mcursol1;             // cursor position on map panel 1
    UCHAR St_type;              // status-screen entry type
    SCHAR F_sel_book;           // selected file-book index, -1 if none
    SCHAR F_sel_file;           // selected file index within the book, -1 if none
    UCHAR F_page_no;            // current page number of the open file
    UCHAR Itembox_tpage;        // texture page of the item-box icons
    UCHAR Fread_char;           // characters revealed so far on the current file page
    UCHAR Exit_flg;             // set when the status screen should close
    UCHAR Same_id_work_no;      // item-box index matching the item being picked up
    UCHAR Using_item_no;        // item-box index of the item currently in use
    UCHAR File_flg;             // file-book open/animation state
    UCHAR Map_no;               // map page currently displayed
    UCHAR Pl_chenge_flg;        // set when the player character is being switched
    SCHAR Add_cp_x0;            // cursor X offset applied to panel 0
    SCHAR Add_cp_y0;            // cursor Y offset applied to panel 0
    SCHAR X0;                   // panel 0 cursor column
    SCHAR Y0;                   // panel 0 cursor row
    SCHAR Add_cp_x1;            // cursor X offset applied to panel 1
    SCHAR Add_cp_y1;            // cursor Y offset applied to panel 1
    SCHAR X1;                   // panel 1 cursor column
    SCHAR Y1;                   // panel 1 cursor row
    UCHAR Ibox_sel;             // selected item-box slot
    SCHAR Ibox_moxe;            // item-box scroll/move direction
    UCHAR Mixed_id;             // item id produced by the current mix
    UCHAR Mixed_pix_no;         // icon index of the current mix result
    UCHAR blink_timer0;         // blink timer for cursor/highlight 0
    UCHAR blink_sw0;            // blink on/off state for highlight 0
    UCHAR blink_timer1;         // blink timer for cursor/highlight 1
    UCHAR blink_sw1;            // blink on/off state for highlight 1
    SHORT Machinegun_trg;       // rapid-fire input trigger counter
    SHORT Goffset_add;          // scroll offset increment applied this frame
    SHORT F_move_x;             // file-page scroll X velocity
    SHORT F_move_y;             // file-page scroll Y velocity
    SHORT Itemlist_pos_x;       // item-list panel X position
    SHORT Itemlist_pos_y;       // item-list panel Y position
    SHORT Message_pos_x;        // message box X position
    SHORT Message_pos_y;        // message box Y position
    SHORT Status_pos_x;         // status panel X position
    SHORT Status_pos_y;         // status panel Y position
    SHORT Sub_pos_x;            // sub panel X position
    SHORT Sub_pos_y;            // sub panel Y position
    SHORT Menu0_pos_x;          // menu 0 panel X position
    SHORT Menu0_pos_y;          // menu 0 panel Y position
    SHORT Menu1_pos_x;          // menu 1 panel X position
    SHORT Menu1_pos_y;          // menu 1 panel Y position
    SHORT Frame_pos_x;          // frame panel X position
    SHORT Frame_pos_y;          // frame panel Y position
    SHORT Ibox_pos_x;           // item-box panel X position
    SHORT Ibox_pos_y;           // item-box panel Y position
    SHORT Map_pos_x;            // map panel X position
    SHORT Map_pos_y;            // map panel Y position
    SHORT Map_offset_x;         // map scroll X offset
    SHORT Map_offset_y;         // map scroll Y offset
    SHORT File_pos_x;           // file panel X position
    SHORT File_pos_y;           // file panel Y position
    SHORT Ecg_x;                // ECG trace scroll X position
    SCHAR Recover_type;         // recovery-item animation type
    SCHAR Ecg_rtn;              // ECG display state routine
    SHORT Heal_x;               // heal-gauge fill X position
    SHORT Cure_y;               // cure-gauge fill Y position
    MODEL_WORK Fmodel[30];      // model-work slots for the status-screen item models
    USHORT Add_life;            // health restored by the item currently in use
    UCHAR dm00;                 // map-hint index; set by St_map_hint, read by the map-room routines
    UCHAR Equip_pending_flg;    // set when Status should restore the pending equip slot on entry
    UCHAR Equip_pending_no;     // item-box index to restore when Equip_pending_flg is set
    UCHAR Equip_pending_id;     // item id to restore when Equip_pending_flg is set
    UCHAR Unknown_e06[2];       // unused; pads Dmode to its original struct offset
    DR_MODE Dmode[24][2];       // door/room display-mode table
};

/*
    run the main per-frame game loop until SYS_IN_GAME clears, dispatching
    the door-transition sequence, the countdown timer and every enemy/player
    update
 */
VOID Game_loop(VOID);

/*
    park until the pad-off stop flag is set, then clear it and end this task
 */
VOID Game_pad_wait_task(VOID);

/*
    run the door-transition sequence into the next room and reposition the
    player at the destination AOT
 */
VOID Set_door(VOID);

/*
    save off the active light-cut slot and raise its colour for the gun light
 */
VOID Gun_light_set(VOID);

/*
    restore the light-cut slot saved by Gun_light_set
 */
VOID Gun_light_reset(VOID);

#endif // GAME_H
