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
    UCHAR Y; // y offset of this ECG trace segment within the status panel
    UCHAR H; // height of this ECG trace segment
};

struct tagITEM_MIX_DATA
{
    UCHAR Object_item_id; // item id this entry combines with the held item
    UCHAR Mix_type;       // combination result code
    UCHAR Result_item;    // item id produced by the combination
    CHAR Mixed_pix_no;    // index of the result's picture in St_load_buf (0x4B0 bytes each)
};

struct tagITEM_DATA
{
    UCHAR Item_max;            // maximum count holdable for this item
    UCHAR Item_attribute;      // G.SaveData.Item_c_flg bit number; when non-zero and set, an alternate item name is shown
    UCHAR Item_num_col;        // print_num mode for the held count; bit 7 adds suffix glyph 10, bit 4 follows Weapon_mugen
    UCHAR Item_mix_num;        // number of entries in Item_mix_data
    ITEM_MIX_DATA* Item_mix_data; // combination table for this item
};

struct tagFILE_DATA
{
    USHORT Page_max; // page count of the file, compared with St.F_page_no
    USHORT Back_h;   // height of the 128-wide file background sprites; the 256-wide ones get 256 - Back_h (St_init_disp_file)
};

struct tagMAP_DATA
{
    UCHAR U;           // texture U coordinate of the room sprite
    UCHAR V;           // texture V coordinate of the room sprite
    UCHAR W;           // width of the room sprite
    UCHAR H;           // height of the room sprite
    SHORT C_pos_x;     // room sprite X on the map screen, before Map_offset_x
    SHORT C_pos_y;     // room sprite Y on the map screen, before Map_offset_y
    SHORT B_pos_x;     // X added to the player marker position while the player is in this room
    SHORT B_pos_y;     // Y added to the player marker position while the player is in this room
    UCHAR Map_flg;     // G.SaveData.Map_flg bit number tested when drawing the room
    UCHAR Change_flag; // G.SaveData.Map_c_flg[1] bit number that changes the room's CLUT
    UCHAR Pl0_flg;     // player Id bit 0 clear, page's Map_i_flg bit set, room's Map_flg bit clear: bit 0 hides it outside scenario B, bit 1 in scenario B
    UCHAR Pl1_flg;     // as Pl0_flg, for players with Id bit 0 set
};

struct tagMAP_STAGE_INFO
{
    MAP_DATA* pMap_data; // this map page's MAP_DATA table
    UCHAR Room_num;      // number of entries in pMap_data
    UCHAR Map;           // G.SaveData.Map_i_flg bit number tested for this map page
    USHORT File_no;      // maps_floc index of this page's MAPS_PIX image
};

/*
    Work area of the status (inventory and item) screen. Main_rtn and
    Sub_rtn0..6 are its nested state bytes, the cursor and item-box fields
    hold the selection, and most *_pos_x/_pos_y pairs are on-screen panel
    positions.
 */
struct tagSTATUS
{
    UCHAR Main_rtn;             // handler index within Status_proc_tbl[St_type]
    UCHAR Sub_rtn0;             // state of the running handler, e.g. the Status_menu0_proc_tbl index
    UCHAR Sub_rtn1;             // nested state or step counter
    UCHAR Sub_rtn2;             // nested state or step counter
    UCHAR Sub_rtn3;             // nested state or step counter
    UCHAR Sub_rtn4;             // nested state or step counter
    UCHAR Sub_rtn5;             // nested state or flag
    UCHAR Sub_rtn6;             // only ever cleared
    UCHAR Equip_item_no;        // item slot index of the equipped item (0x80 = none)
    UCHAR Equip_item_no_old;    // Equip_item_no on status-screen entry (0x80 after a pending restore)
    UCHAR Equip_item_id;        // item id of the currently equipped item
    UCHAR Equip_item_id_old;    // Equip_item_id on status-screen entry (0 after a pending restore)
    UCHAR Icursol_main;         // item list cursor
    UCHAR Icursol_sub;          // second item list cursor, used to pick the item to mix with
    UCHAR Mcursol0;             // top menu cursor
    UCHAR Mcursol1;             // item command menu cursor
    UCHAR St_type;              // status-screen entry type, first index of Status_proc_tbl
    SCHAR F_sel_book;           // selected file book, 0..2
    SCHAR F_sel_file;           // selected file within the book, 0..7
    UCHAR F_page_no;            // current page number of the open file
    UCHAR Itembox_tpage;        // G.Ob_model index whose texture page the item-box screen uses
    UCHAR Fread_char;           // 0: file_moji_load reads the file's first entry; else the entry of page F_page_no
    UCHAR Exit_flg;             // 1 while the status key may back out of the current menu
    UCHAR Same_id_work_no;      // item slot index matching the item being picked up
    UCHAR Using_item_no;        // no use found
    UCHAR File_flg;             // set while St_get_file shows a picked-up file; St_main02 then skips the panels
    UCHAR Map_no;               // map page currently displayed
    UCHAR Pl_chenge_flg;        // set by ROOM.C on a player change; Status then reloads the item pictures
    SCHAR Add_cp_x0;            // per-frame X step of the first cursor while it slides
    SCHAR Add_cp_y0;            // per-frame Y step of the first cursor while it slides
    SCHAR X0;                   // first cursor X pixel offset
    SCHAR Y0;                   // first cursor Y pixel offset
    SCHAR Add_cp_x1;            // per-frame X step of the second cursor while it slides
    SCHAR Add_cp_y1;            // per-frame Y step of the second cursor while it slides
    SCHAR X1;                   // second cursor X pixel offset
    SCHAR Y1;                   // second cursor Y pixel offset
    UCHAR Ibox_sel;             // selected item-box slot
    SCHAR Ibox_moxe;            // item-box list Y pixel offset while it scrolls
    UCHAR Mixed_id;             // item id produced by the current mix
    UCHAR Mixed_pix_no;         // picture index of the current mix result
    UCHAR blink_timer0;         // pulsing brightness value 0
    UCHAR blink_sw0;            // ramp direction of blink_timer0 (non-zero = falling)
    UCHAR blink_timer1;         // pulsing brightness value 1
    UCHAR blink_sw1;            // ramp direction of blink_timer1
    SHORT Machinegun_trg;       // call counter for item ids 0x0F, 0x10 and 0x12; every 8th call uses a round
    SHORT Goffset_add;          // accumulated view offset of the file-book screen
    SHORT F_move_x;             // Z rotation added to the file-book models
    SHORT F_move_y;             // only ever cleared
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
    SHORT Map_pos_x;            // player marker X on the map screen
    SHORT Map_pos_y;            // player marker Y on the map screen
    SHORT Map_offset_x;         // map scroll X offset
    SHORT Map_offset_y;         // map scroll Y offset
    SHORT File_pos_x;           // file panel X position
    SHORT File_pos_y;           // file panel Y position
    SHORT Ecg_x;                // sweep head of the normal ECG trace, 0..127
    SCHAR Recover_type;         // ECG animation: 0 normal trace, 1..3 recovery sweeps
    SCHAR Ecg_rtn;              // set when a recovery sweep is done; the next frame returns to the normal trace
    SHORT Heal_x;               // sweep head of ECG animations 1 and 3
    SHORT Cure_y;               // sweep head of ECG animation 2
    MODEL_WORK Fmodel[30];      // file-book models, 10 slots per book: slot 0 is the parent of file slots 1..8
    USHORT Add_life;            // health restored by the item currently in use
    UCHAR dm00;                 // map-hint index; set by St_map_hint, read by the map-room routines
    UCHAR Equip_pending_flg;    // set when Status should restore the pending equip slot on entry
    UCHAR Equip_pending_no;     // item-box index to restore when Equip_pending_flg is set
    UCHAR Equip_pending_id;     // item id to restore when Equip_pending_flg is set
    UCHAR Unknown_e06[2];       // unused; pads Dmode to its struct offset
    DR_MODE Dmode[24][2];       // status-screen draw-mode primitives, one per draw buffer
};

/*
    run the main per-frame game loop until SYS_IN_GAME clears or a demo runs
    out: the door-transition sequence, the on-screen timer, enemy/player
    updates and drawing; then reset the globals and chain to task 0. while
    SYS_ENDING is set the loop chains to task 6 instead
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
