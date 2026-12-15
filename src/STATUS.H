/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\STATUS.H
 */

#ifndef STATUS_H
#define STATUS_H

#include "MATRIX.H"
#include "TYPES.H"

#include <LIBGPU.H>

typedef struct ITEM_WORK
{
    UCHAR Id;       // item id, 0 = empty slot
    UCHAR Num;      // item count, 0xFF = unlimited
    UCHAR Size;     // 0 single slot, 1/2 first/second half of a two-slot item, 3 two-slot item in one item-box slot
    UCHAR dummy;    // padding
} ITEM_WORK;

// ITEM_WORK must precede these includes: headers they lead to hold it by value (GAME.H PDEMO)
#include "EM_SUB.H"
#include "MD_SUB.H"
#include "MOJIDISP.H"

#define Inventory(i)                (G.SaveData.Item_work[(i)])        // slot i of the inventory
#define Storage(i)                  (G.SaveData.Item_boxwork[(i)])     // slot i of the item box
#define pInventory(i)               (pG->SaveData.Item_work[(i)])      // Inventory through the local pG (= &G)
#define pStorage(i)                 (pG->SaveData.Item_boxwork[(i)])   // Storage through the local pG

#define ITEM_SLOT_PERSONAL          10  // Item_work slot outside the inventory: ITEM_47 lighter or ITEM_48 lockpick

#define PL_COND_FINE                0   // Check_pl_life result and St_disp_ECG type (waveform, colour, label): Life above half of Max_life
#define PL_COND_CAUTION0            1   // half of Max_life or less, Life 41 or more
#define PL_COND_CAUTION1            2   // half of Max_life or less, Life 21..40
#define PL_COND_DANGER              3   // half of Max_life or less, Life below 21
#define PL_COND_POISON              4   // poisoned, whatever Life is
#define PL_COND_NUM                 5   // number of conditions

#define ECG_ANIM_TRACE              0   // St.Recover_type: waveform of the player condition; a finished sweep returns here
#define ECG_ANIM_HEAL               1   // green sweep: the item restores life
#define ECG_ANIM_CURE               2   // blue sweep: the item cures poison
#define ECG_ANIM_HEAL_CURE          3   // yellow sweep: the item restores life and cures poison

#define FILE_BOOK_NUM               3                                   // books in G.SaveData.File_tag_bk
#define FILE_BOOK_FILES             8                                   // file slots per book, each a File_data index or FILE_TAG_NONE
#define FILE_TAG_NUM                (FILE_BOOK_NUM * FILE_BOOK_FILES)   // slots in all
#define FILE_BOOK_ANGLE             (ANGLE_360 / FILE_BOOK_NUM)         // turn between books on the carousel
#define FILE_TAG_NONE               0xFF                                // free slot

#define FILE_NO_ROOKIE_1            23   // Rookie file, page count follows the story flags: first disc
#define FILE_NO_ROOKIE_2            24   // Rookie file: second disc

#define INIT_ITEM_ROWS              11                      // Status_init init_item_tbl: rows per set, one per inventory slot 0..10
#define INIT_ITEM_LEON              (0 * INIT_ITEM_ROWS)    // first row of each set: Leon
#define INIT_ITEM_CLAIRE            (1 * INIT_ITEM_ROWS)    // Claire
#define INIT_ITEM_HUNK              (2 * INIT_ITEM_ROWS)    // Hunk
#define INIT_ITEM_TOFU              (3 * INIT_ITEM_ROWS)    // Tofu
#define INIT_ITEM_EX_LEON           (4 * INIT_ITEM_ROWS)    // Extreme Battle Leon
#define INIT_ITEM_EX_CLAIRE         (5 * INIT_ITEM_ROWS)    // Extreme Battle Claire
#define INIT_ITEM_EX_ADA            (6 * INIT_ITEM_ROWS)    // Extreme Battle Ada
#define INIT_ITEM_EX_CHRIS          (7 * INIT_ITEM_ROWS)    // Extreme Battle Chris
#define INIT_ITEM_SET_NUM           8                       // sets in the table

#define OT_CURSOR                   2       // status screen Ot0 layer: cursors, ECG line, first menu
#define OT_NUM                      3       // item counts, item-box preview
#define OT_EQUIP                    4       // equipped weapon, map doors
#define OT_LIST                     5       // item list, map rooms, file pages
#define OT_PANEL                    6       // face, message box, frame, second menu
#define OT_WALL                     7       // wallpaper

#define MESS_ATTR_STATUS            (MESS_ATTR_SPEEDUP | MOJI_PROPORTIONAL | MESS_ATTR_SEL_SE | MESS_SRC_SUB)    // Mess_set Attr of the status screens' item messages

#define ST_TYPE_MAIN                0   // St.St_type (screen the task was started for, first index of Status_proc_tbl; St_exit resets it here): inventory screen with its map and file pages
#define ST_TYPE_ITEM_BOX            1   // item box
#define ST_TYPE_ITEM_GET            2   // item or file pickup
#define ST_TYPE_MAP                 3   // map on its own (Japanese version: the status key)
#define ST_TYPE_MAP_HINT            4   // map shown by a room script (St_map_hint), page chosen by St.dm00

#define ST_PHASE_INIT               0   // St.Main_rtn (second index of Status_proc_tbl): St_init*
#define ST_PHASE_MAIN               1   // St_main*, once per frame
#define ST_PHASE_EXIT               2   // St_exit

#define ST_FADE_SET                 0   // St.Sub_rtn0 (values are fixed: arithmetic and order tests), every screen: start the fade-out
#define ST_FADE_WAIT                1   // every screen: wait for it, then ST_PHASE_EXIT
#define ST_MENU_SELECT              2   // ST_TYPE_MAIN: top menu
#define ST_MENU_ITEM                3   // ST_TYPE_MAIN: item list
#define ST_MENU_MAP                 4   // ST_TYPE_MAIN: map
#define ST_MENU_FILE                5   // ST_TYPE_MAIN: file list
#define ST_BOX_MENU                 2   // ST_TYPE_ITEM_BOX: button above the item list
#define ST_BOX_ITEM                 3   // ST_TYPE_ITEM_BOX: item and box selection
#define ST_GET_CHECK                2   // ST_TYPE_ITEM_GET: decide how the item goes into the inventory
#define ST_GET_ITEM                 3   // ST_TYPE_ITEM_GET: item pickup
#define ST_GET_FILE                 4   // ST_TYPE_ITEM_GET: file pickup
#define ST_MAP_VIEW                 2   // ST_TYPE_MAP
#define ST_HINT_VIEW                2   // ST_TYPE_MAP_HINT

#define ITEM_CMD_BURST              0   // St.Mcursol1 (copied to St.Sub_rtn2 while the command runs; also sprite indexes, values fixed): toggle COMMON_FLG_126, only offered for item id 4
#define ITEM_CMD_MIX                1   // combine
#define ITEM_CMD_INSPECT            2   // examine
#define ITEM_CMD_USE                3   // use or equip

#define FILE_STEP_INIT              0    // St.Sub_rtn1 in St_menu0_file (order tests, values fixed): load the models and images
#define FILE_STEP_OPEN              1    // file screen slides in
#define FILE_STEP_CLOSE             2    // file screen slides out, back to the top menu
#define FILE_STEP_BOOK_SELECT       3    // choose a book
#define FILE_STEP_BOOK_PREV         4    // turn to the previous book
#define FILE_STEP_BOOK_NEXT         5    // turn to the next book
#define FILE_STEP_ZOOM_IN           6    // zoom toward the chosen book
#define FILE_STEP_ZOOM_OUT          7    // zoom back out
#define FILE_STEP_BOOK_OPEN         8    // open the book
#define FILE_STEP_BOOK_CLOSE        9    // close the book
#define FILE_STEP_FILE_SELECT       10   // choose a file
#define FILE_STEP_READ_IN           11   // clear the panels and wait for the file to load
#define FILE_STEP_READ_OUT          12   // bring the panels back
#define FILE_STEP_PAGE              13   // reading a page
#define FILE_STEP_PAGE_END          14   // right was pressed on the last page
#define FILE_STEP_NEXT_OUT          15   // old page slides out while the next one loads; waits for the load
#define FILE_STEP_NEXT_IN           16   // next page slides in; also how the first page arrives
#define FILE_STEP_PREV_OUT          17   // old page slides out while the previous one loads
#define FILE_STEP_PREV_IN           18   // previous page slides in

#define ST_STATE_CLEAR              0   // value Status, Status_init_m and St_menu0_select clear St.Sub_rtn1..6 to (Sub_rtn0 clears to ST_FADE_SET)

#define ITEM_STEP_LIST              0   // St.Sub_rtn1 in St_menu0_item (switched on, values fixed): move the cursor; confirm opens the command menu
#define ITEM_STEP_COMMAND           1   // command menu (Mcursol1 chooses an ITEM_CMD_*)
#define ITEM_STEP_RUN               2   // run the chosen command (ITEM_CMD_* in St.Sub_rtn2)
#define ITEM_STEP_SLIDE_IN          3   // command menu slides in, then ITEM_STEP_COMMAND
#define ITEM_STEP_SLIDE_OUT         4   // command menu slides out, then ITEM_STEP_LIST

#define ITEM_STEP_CMD_BEGIN         0   // St.Sub_rtn3 set by St_menu0_item when a command starts: first step (ITEM_USE_CHECK, ITEM_MIX_NONE or ITEM_INSPECT_LOAD)

#define BOX_STEP_LIST               0   // St.Sub_rtn1 in St_select_item_m, also read by St_disp_itembox and St_disp_num (switched on, values fixed): cursor in the carried item list (St_disp_cursol0 blinks it only then)
#define BOX_STEP_BOX                1   // item box shown: up/down scrolls, L1/R1 jump five slots, confirm exchanges
#define BOX_STEP_SCROLL_UP          2   // box scrolls up one slot in 6 frames (St.Sub_rtn2 counts), then BOX_STEP_BOX
#define BOX_STEP_SCROLL_DOWN        3   // box scrolls down one slot (6 frames), then BOX_STEP_BOX
#define BOX_STEP_EXCHANGE           4   // run Exchange_item for one frame, then BOX_STEP_LIST
#define BOX_STEP_NO_SPACE           5   // Exchange_item found no room for a 2-slot item: wait for the message to end, then BOX_STEP_BOX

#define ITEM_USE_CHECK              0   // St.Sub_rtn3 in St_com_use_equip: decide the effect of the item (message, heal, cure, or use elsewhere)
#define ITEM_USE_MESSAGE            1   // wait for the "cannot use" message to close, then ITEM_STEP_SLIDE_OUT
#define ITEM_USE_REMOVE             2   // item used up: clear its slot and hand over to St_com_mix (ITEM_MIX_PACK)
#define ITEM_USE_FADE               3   // item acts outside the status screen: store Use_id and fade out
#define ITEM_USE_HEAL               4   // healing or curing item: wait for the ECG animation to reach the trace, then add the life

#define MIX_FOCUS_MAIN              0   // St.Sub_rtn5 in St_com_mix (also set by St_com_use_equip), cursor target when ITEM_MIX_SLIDE ends: main cursor stays on its slot
#define MIX_FOCUS_SUB               1   // main cursor moves to the second slot (set by ITEM_MIX_ADD_SUB)

#define MIX_MSG_PENDING             0   // St.Sub_rtn4 in ITEM_MIX_REJECT and ITEM_MIX_HERB (a frame counter in the other states): message not shown yet; the ++ in those states makes it non-zero once it is up

#define ITEM_INSPECT_LOAD           0    // St.Sub_rtn3 in St_com_inspect (steps advance with ++ and fall through, values fixed): load the item picture and set up the frames, then run the next two steps in the same frame
#define ITEM_INSPECT_OPEN_FIRST     1    // panels slide in with an extra Message_pos_x step per frame, 5 frames from the load frame
#define ITEM_INSPECT_OPEN_SLIDE     2    // panels slide for 5 frames
#define ITEM_INSPECT_FRAME_UP       3    // picture frame moves up for 7 frames
#define ITEM_INSPECT_TEXT_FIRST     4    // frame keeps rising, message panel slides in with the extra Message_pos_x step, 5 frames
#define ITEM_INSPECT_TEXT_SLIDE     5    // message panel slides for 5 frames
#define ITEM_INSPECT_WAIT           6    // wait 9 frames, then start the item description message
#define ITEM_INSPECT_READ           7    // wait for the message to close, then mark the item as inspected (Item_c_flg)
#define ITEM_INSPECT_CLOSE_FIRST    8    // panels slide out with an extra Message_pos_x step per frame, 5 frames
#define ITEM_INSPECT_CLOSE_SLIDE    9    // panels slide for 5 frames
#define ITEM_INSPECT_FRAME_DOWN     10   // picture frame moves down for 7 frames
#define ITEM_INSPECT_RESTORE_FIRST  11   // frame keeps falling, panels slide back with the extra Message_pos_x step, 5 frames
#define ITEM_INSPECT_RESTORE_SLIDE  12   // panels slide back for 5 frames
#define ITEM_INSPECT_DONE           13   // clear Sub_rtn1 to Sub_rtn4: back to the item list

#define MAP_STEP_LOAD               0   // St.Sub_rtn1 in St_menu0_map (Sub_rtn2 is the slide frame counter): load the map page of the player's room
#define MAP_STEP_SLIDE_IN           1   // menu panels slide out and the map slides in
#define MAP_STEP_SLIDE_OUT          2   // map slides out, back to the top menu
#define MAP_STEP_VIEW               3   // browse the map; up and down change floor
#define MAP_STEP_RELOAD             4   // load the image of the newly chosen floor

#define MAP_STEP_DIRECT_VIEW        0   // St.Sub_rtn1 in St_menu1_map (ST_TYPE_MAP, ST_TYPE_MAP_HINT): browse the map; up and down change floor (St_main03 draws the map only here)
#define MAP_STEP_DIRECT_RELOAD      1   // load the image of the newly chosen floor

#define GET_STEP_MESSAGE            0    // St.Sub_rtn1 in St_get_item (entered at GET_STEP_ASK or GET_STEP_KEY_WAIT by St_get_check; GET_STEP_MOVE falls into GET_STEP_STORE, values fixed): wait for the message to close, then leave (no room, or the item was just stored)
#define GET_STEP_ASK                1    // wait for the answer to the pickup message: yes starts the move, no the decline delay
#define GET_STEP_MOVE               2    // item picture moves and shrinks to its slot (St_disp_itp draws it only here); after 18 frames GET_STEP_STORE
#define GET_STEP_STORE              3    // put the item in the inventory (or add to the held stack), set the item flag, show the picked-up message
#define GET_STEP_DECLINE_1          4    // answer was no: 14 one-frame steps (4..17), then GET_STEP_LEAVE
#define GET_STEP_DECLINE_2          5    // decline delay, frame 2 of 14
#define GET_STEP_DECLINE_3          6    // decline delay, frame 3 of 14
#define GET_STEP_DECLINE_4          7    // decline delay, frame 4 of 14
#define GET_STEP_DECLINE_5          8    // decline delay, frame 5 of 14
#define GET_STEP_DECLINE_6          9    // decline delay, frame 6 of 14
#define GET_STEP_DECLINE_7          10   // decline delay, frame 7 of 14
#define GET_STEP_DECLINE_8          11   // decline delay, frame 8 of 14
#define GET_STEP_DECLINE_9          12   // decline delay, frame 9 of 14
#define GET_STEP_DECLINE_10         13   // decline delay, frame 10 of 14
#define GET_STEP_DECLINE_11         14   // decline delay, frame 11 of 14
#define GET_STEP_DECLINE_12         15   // decline delay, frame 12 of 14
#define GET_STEP_DECLINE_13         16   // decline delay, frame 13 of 14
#define GET_STEP_DECLINE_14         17   // decline delay, frame 14 of 14, then GET_STEP_LEAVE
#define GET_STEP_LEAVE              18   // cancel sound, ST_FADE_SET
#define GET_STEP_KEY_WAIT           19   // special key item: Sub_rtn2 counts 52 frames, then GET_STEP_KEY_MOVE
#define GET_STEP_KEY_MOVE           20   // special key item: start the move to slot 10, then GET_STEP_MOVE

#define GET_SLOT_NEW                0   // St.Sub_rtn2 in St_get_check and St_get_item (a frame counter in GET_STEP_KEY_WAIT): the item takes a free slot (Search_item)
#define GET_SLOT_STACK              1   // add to the held stack in St.Same_id_work_no

#define GET_FILE_STEP_PAGE          0   // St.Sub_rtn1 in St_get_file (St_init02 starts it at GET_FILE_STEP_NEXT_IN; St_disp_file2 does order tests, values fixed): a page is shown; left or right turns it, cancel closes
#define GET_FILE_STEP_PAGE_END      1   // right was pressed on the last page; left goes back, confirm or cancel closes
#define GET_FILE_STEP_NEXT_OUT      2   // old page slides out while the next one loads; waits for the load
#define GET_FILE_STEP_NEXT_IN       3   // next page slides in; also how the first page arrives
#define GET_FILE_STEP_PREV_OUT      4   // old page slides out while the previous one loads; waits for the load
#define GET_FILE_STEP_PREV_IN       5   // previous page slides in
#define GET_FILE_STEP_CLOSE         6   // after the message closes: record the file pickup and leave

#define FILE_LOAD_WAIT              14   // St.Sub_rtn2 in St_menu0_file and St_get_file while a page load is unfinished; not below the slide length, so the slide-done branch reruns

#ifdef LOCALE_JA_JP
#define ST_EXIT_TRG                 KeyTrgPad1(PAD_START)   // button that closes the status screen
#else
#define ST_EXIT_TRG                 KeyPress(KEY_STATUS)   // button that closes the status screen
#endif

typedef struct ECG_POINT
{
    UCHAR Y;    // y offset of the trace segment in the status panel
    UCHAR H;    // height of the trace segment
} ECG_POINT;

typedef struct ITEM_MIX_DATA
{
    UCHAR Object_item_id;   // item id this entry combines with the held item
    UCHAR Mix_type;         // combination result code (ITEM_MIX_*), returned by Check_item_mix
    UCHAR Result_item;      // item id produced
    CHAR Mixed_pix_no;      // picture index of the result in ST_LOAD_BUF (0x4B0 bytes each, COMMON\DATA\MIX.PIX)
} ITEM_MIX_DATA;

typedef struct ITEM_DATA
{
    UCHAR Item_max;                 // maximum count holdable
    UCHAR Item_attribute;           // G.SaveData.Item_c_flg bit number; when non-zero and set, an alternate name is shown
    UCHAR Item_num_col;             // print_num mode of the held count; bit 7 adds suffix glyph 10, bit 4 follows Weapon_mugen
    UCHAR Item_mix_num;             // entry count of Item_mix_data
    ITEM_MIX_DATA* Item_mix_data;   // combination table
} ITEM_DATA;

typedef struct FILE_DATA
{
    USHORT Page_max;    // page count, compared with St.F_page_no
    USHORT Back_h;      // height of the 128-wide background sprites; the 256-wide ones get 256 - Back_h (St_init_disp_file)
} FILE_DATA;

typedef struct MAP_DATA
{
    UCHAR U;            // texture U of the room sprite
    UCHAR V;            // texture V of the room sprite
    UCHAR W;            // width of the room sprite
    UCHAR H;            // height of the room sprite
    SHORT C_pos_x;      // room sprite X on the map screen, before Map_offset_x
    SHORT C_pos_y;      // room sprite Y on the map screen, before Map_offset_y
    SHORT B_pos_x;      // X added to the player marker while the player is in this room
    SHORT B_pos_y;      // Y added to the player marker while the player is in this room
    UCHAR Map_flg;      // MAP_FLG_*: G.SaveData.Map_flg bit that must be set to draw the room as visited
    UCHAR Change_flag;  // MAP_C_FLG_*: G.SaveData.Map_c_flg bit that changes the room's CLUT; MAP_C_FLG_NONE for none
    UCHAR Pl0_flg;      // player Id bit 0 clear, page's Map_i_flg bit set, room's Map_flg bit clear: bit 0 hides it outside scenario B, bit 1 in scenario B
    UCHAR Pl1_flg;      // as Pl0_flg, for players with Id bit 0 set
} MAP_DATA;

typedef struct MAP_STAGE_INFO
{
    MAP_DATA* pMap_data;    // MAP_DATA table of the map page
    UCHAR Room_num;         // entry count of pMap_data
    UCHAR Map;              // G.SaveData.Map_i_flg bit number of the page
    USHORT File_no;         // maps_floc index of the page's MAPS_PIX image
} MAP_STAGE_INFO;

typedef struct STATUS
{
    UCHAR Main_rtn;             // phase, ST_PHASE_*
    UCHAR Sub_rtn0;             // state of the screen, ST_FADE_* / ST_MENU_* / ST_BOX_* / ST_GET_* / ST_MAP_VIEW / ST_HINT_VIEW
    UCHAR Sub_rtn1;             // step of the screen's handler (ITEM_STEP_*, BOX_STEP_*, MAP_STEP_*, FILE_STEP_*, GET_STEP_*, GET_FILE_STEP_*)
    UCHAR Sub_rtn2;             // frame counter; ITEM_CMD_* while an item command runs; GET_SLOT_* in the pickup
    UCHAR Sub_rtn3;             // step of the item command (ITEM_USE_*, ITEM_MIX_*, ITEM_INSPECT_*); pickup: frames left of the picture's move
    UCHAR Sub_rtn4;             // mix and inspect: frame counter; mix: also message-shown marker (MIX_MSG_PENDING)
    UCHAR Sub_rtn5;             // mix: MIX_FOCUS_*, cursor target when the slide ends
    UCHAR Sub_rtn6;             // only ever cleared (ST_STATE_CLEAR)
    UCHAR Equip_item_no;        // slot of the equipped item, 0x80 = none
    UCHAR Equip_item_no_old;    // Equip_item_no on status-screen entry (0x80 after a pending restore)
    UCHAR Equip_item_id;        // item id of the equipped item
    UCHAR Equip_item_id_old;    // Equip_item_id on status-screen entry (0 after a pending restore)
    UCHAR Icursol_main;         // item list cursor
    UCHAR Icursol_sub;          // second item list cursor, picks the item to mix with
    UCHAR Mcursol0;             // top menu cursor
    UCHAR Mcursol1;             // item command menu cursor
    UCHAR St_type;              // ST_TYPE_*, first index of Status_proc_tbl
    SCHAR F_sel_book;           // selected file book, 0..2
    SCHAR F_sel_file;           // selected file in the book, 0..7
    UCHAR F_page_no;            // page of the open file
    UCHAR Itembox_tpage;        // G.Ob_model index whose texture page the item-box screen uses
    UCHAR Fread_char;           // 0: file_moji_load reads the file's first entry; else the entry of page F_page_no
    UCHAR Exit_flg;             // 1 while the status key may back out of the current menu
    UCHAR Same_id_work_no;      // slot holding the same item as the one picked up
    UCHAR Using_item_no;        // unused
    UCHAR File_flg;             // set while St_get_file shows a picked-up file; St_main02 then skips the panels
    UCHAR Map_no;               // map page shown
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
    UCHAR blink_timer0;         // pulsing brightness 0
    UCHAR blink_sw0;            // ramp direction of blink_timer0 (non-zero = falling)
    UCHAR blink_timer1;         // pulsing brightness 1
    UCHAR blink_sw1;            // ramp direction of blink_timer1
    SHORT Machinegun_trg;       // call counter of Tama_decrease_i for item ids 0x0F, 0x10 and 0x12; every 8th call uses a round
    SHORT Goffset_add;          // accumulated view offset of the file-book screen
    SHORT F_move_x;             // Z rotation added to the file-book models
    SHORT F_move_y;             // only ever cleared
    SHORT Itemlist_pos_x;       // item-list panel X
    SHORT Itemlist_pos_y;       // item-list panel Y
    SHORT Message_pos_x;        // message box X
    SHORT Message_pos_y;        // message box Y
    SHORT Status_pos_x;         // status panel X
    SHORT Status_pos_y;         // status panel Y
    SHORT Sub_pos_x;            // sub panel X
    SHORT Sub_pos_y;            // sub panel Y
    SHORT Menu0_pos_x;          // menu 0 panel X
    SHORT Menu0_pos_y;          // menu 0 panel Y
    SHORT Menu1_pos_x;          // menu 1 panel X
    SHORT Menu1_pos_y;          // menu 1 panel Y
    SHORT Frame_pos_x;          // frame panel X
    SHORT Frame_pos_y;          // frame panel Y
    SHORT Ibox_pos_x;           // item-box panel X
    SHORT Ibox_pos_y;           // item-box panel Y
    SHORT Map_pos_x;            // player marker X on the map screen
    SHORT Map_pos_y;            // player marker Y on the map screen
    SHORT Map_offset_x;         // map scroll X offset
    SHORT Map_offset_y;         // map scroll Y offset
    SHORT File_pos_x;           // file panel X
    SHORT File_pos_y;           // file panel Y
    SHORT Ecg_x;                // sweep head of the normal ECG trace, 0..127
    SCHAR Recover_type;         // ECG animation, ECG_ANIM_*
    SCHAR Ecg_rtn;              // set when a recovery sweep is done; the next frame returns to the normal trace
    SHORT Heal_x;               // sweep head of ECG_ANIM_HEAL and ECG_ANIM_HEAL_CURE
    SHORT Cure_y;               // sweep head of ECG_ANIM_CURE
    MODEL_WORK Fmodel[30];      // file-book models, 10 per book: slot 0 is the parent of file slots 1..8
    USHORT Add_life;            // life restored by the item in use
    UCHAR dm00;                 // map-hint index; set by St_map_hint, read by the map-room routines
    UCHAR Equip_pending_flg;    // set when Status should restore the pending equip slot on entry
    UCHAR Equip_pending_no;     // item slot to restore when Equip_pending_flg is set
    UCHAR Equip_pending_id;     // item id to restore when Equip_pending_flg is set
    UCHAR Unknown_e06[2];       // unused; pads Dmode to its struct offset
    DR_MODE Dmode[24][2];       // status-screen draw-mode primitives, one per draw buffer
} STATUS;

extern STATUS St;
extern UCHAR bk_cut;

/*
    sets up a new game's inventory: the starting items by game mode and player, the equipped item, an empty
    item box and file list, the slot count and flags, then the easy-mode and arrange-mode additions
    (mostly into the item box)
 */
VOID Status_init(VOID);

/*
    loads the status-screen TIMs and the icons of the 10 inventory slots, sets up St.Dmode, resets the St
    routine state and adjusts map layout entries and map flags for the game mode. sets STATUS_FLG_TAMA_CK
    when the equipped slot's count is nonzero, and MUGEN_MANUAL_AIM when Key_idx is not KEY_TYPE_C
    (not in LOCALE_JA_JP)
 */
VOID Status_init_m(VOID);

/*
    status-screen task: suspends task 0, saves the room light and cut, installs its own light, builds the
    panels, then calls Status_proc_tbl[St_type][Main_rtn] once per frame forever
 */
VOID Status(VOID);

/*
    leaves the status screen: restores the player texture VRAM area; for used key items 0x32, 0x43 and 0x4B
    stores the equipment away (Equip_pending fields); reloads the player's weapon when St_type is
    ST_TYPE_ITEM_BOX; applies an equipment change to Player.Type; restores the background, geometry,
    camera cut and light, resumes task 0 and ends the status task
 */
VOID St_exit(VOID);

/*
    starts a fade-out on fade slot 0 (step 6144) and sets Sub_rtn0 to ST_FADE_WAIT
 */
VOID St_fade_out_set(VOID);

/*
    once fade slot 0 reports finished, rewrites it with no step and level 0x7FFF and sets Main_rtn to
    ST_PHASE_EXIT
 */
VOID St_fade_out_wait(VOID);

/*
    for player ids 0x0E (Ada) and 0x0F (Sherry), backs up the inventory, slot count and equip slot and loads
    that player's starting items. for any other id, if a backup exists (COMMON_FLG_127), restores
    slots 0..9, the count and equip slot, sets slot 10 to item 0x30 (odd id) or 0x2F and clears the flag

    pl_id    player id (PLD_*)
 */
VOID St_chenge_pl(register ULONG pl_id);

/*
    reloads the player file for its TIM only; the TMD pointers are rebuilt into the model copy that
    Player_set left at PL_MODEL_COPY_BUF (same +3 / +10 word offsets as Player_set)

    pEm    player work, Id selects the file
 */
VOID pl_tim_load(register ENEMY_WORK* pEm);

/*
    stores file_no in the first free (FILE_TAG_NONE) File_tag_bk slot

    file_no    file number
    returns    slot index; when all FILE_TAG_NUM slots are used nothing is stored and the function has no
               return statement
 */
ULONG St_file_set(register ULONG file_no);

/*
    sets the current room's Map_flg bit (stage base + Room_no) and the Map_o_flg bit given by Check_map_no
 */
VOID St_room_set(VOID);

/*
    draws an item name; when the item's attribute nibble is nonzero and that Item_c_flg bit is set, draws
    name ITEM_NAME_ALT_TOP + nibble instead

    x     x of the first glyph
    y     y of the glyphs
    at    text attribute; MOJI_PROPORTIONAL is added
    id    item id
 */
VOID St_disp_name(register LONG x, register LONG y, register ULONG at, register ULONG id);

/*
    writes the id, count and size of an inventory slot

    no      slot index
    id      item id
    num     item count
    size    ITEM_WORK Size
 */
VOID Set_iwork(register ULONG no, register ULONG id, register ULONG num, register ULONG size);

/*
    sets the count of an inventory slot and of the other slot of a two-slot item (no + 1 for Size 1,
    no - 1 for Size 2)

    no     slot index
    num    item count
 */
VOID Set_iwork_num(register ULONG no, register ULONG num);

/*
    returns the player's condition: PL_COND_POISON when Poison_timer is nonzero; else PL_COND_FINE when
    Life is above half of Max_life, else PL_COND_CAUTION0 (Life 41 or more), PL_COND_CAUTION1 (21..40) or
    PL_COND_DANGER (below 21). Life is compared unsigned, so a negative Life counts as above half

    returns    PL_COND_*
 */
ULONG Check_pl_life(VOID);

/*
    tells whether an item takes two slots

    id         item id
    returns    1 for ids 0x0E..0x12 (Set_item stores them in two slots), else 0
 */
ULONG Check_item_space(register ULONG id);

/*
    looks up the sub-cursor item in the main-cursor item's mix table; on a match stores St.Mixed_id and
    St.Mixed_pix_no

    returns    the Mix_type of the match; 0 when there is none, the sub slot is empty or both cursors are on
               the same slot
 */
ULONG Check_item_mix(VOID);

/*
    scans the first Max_item_num inventory slots

    type       0: find the first empty slot; nonzero: count the empty slots
    returns    type 0: first empty slot, or -1; else the number of empty slots
 */
LONG Search_item(register ULONG type);

/*
    finds the first inventory slot holding an item

    id         item id
    returns    slot index, or -1
 */
LONG Search_item_id(register ULONG id);

/*
    closes the gap at the first empty slot (only that one): moves the later slots and their icons down and
    adjusts the equip and pending slot numbers. when the first empty slot is 9, only clears slot 9 and its
    icon; when it is the last of Max_item_num slots and below 9, slot Max_item_num (outside the list) is
    moved down into it
 */
VOID Sort_item(VOID);

/*
    shifts the inventory by two slots, with their icons, and adjusts the equip slot (unequips it when it
    moved out)

    type    1: move up to open slots 0 and 1 (the last two are lost); else: move down and clear the last two
            slots (their icon cells are fixed at 11 and 12)
 */
VOID Shift_item(register ULONG type);

/*
    adds an item. ids 0x0E..0x12 shift the list up and fill slots 0 and 1 (Size 1 and 2) with two 300-word
    icons from adr; others go in the first empty slot with one icon. the empty slot search result is not
    checked

    id     item id
    num    item count
    adr    icon image, 300 words (a second one follows for two-slot items)
 */
VOID Set_item(register ULONG id, register ULONG num, register ULONG* adr);

/*
    uploads an icon image (20x30 VRAM units) to icon cell set_no: three cells per row, at VRAM x 640,
    660 and 680, rows from y 256

    set_no       icon cell
    data_addr    image data
 */
VOID Pix_trans(register ULONG set_no, register ULONG* data_addr);

/*
    as Pix_trans, but into a second cell grid at VRAM x 448, 468 and 488 (the item-box screen calls
    this). for ids 0x0E..0x12 also fills cell set_no + 1: first with the same image, then with the one
    0x56 icons further on

    set_no       icon cell
    id           item id
    data_addr    image data
 */
VOID Pix_trans_pl(register ULONG set_no, register ULONG id, register ULONG* data_addr);

/*
    copies icon cell base onto icon cell object in VRAM (Pix_trans cell grid)

    base      source cell
    object    destination cell
 */
VOID Pix_move(register ULONG base, register ULONG object);

/*
    clears an icon cell of the Pix_trans grid by copying the 20x30 VRAM block at (680, 256), cell 2 of
    that grid, over it

    set_no    icon cell
 */
VOID Pix_clear(register ULONG set_no);

/*
    saves or restores the VRAM rectangle (448, 256, 64 x 256) in ST_PLTEX_BUF

    type    0: save; nonzero: restore
 */
VOID St_pltex_operation(register ULONG type);

/*
    tells whether a weapon can fire: for ids 0x0F and 0x11 with an equipped count of 0xFF, for an
    unlimited-ammo weapon, or when the equipped count is nonzero (at least 3 for id 0x0E). sets
    STAT_INF_WEAPON_USED for the 0xFF cases and for id 0x12 with its unlimited bit

    id         weapon item id
    returns    nonzero when it can fire
 */
ULONG Tama_ck_i(register ULONG id);

/*
    consumes ammo for a shot. unlimited weapons and a count of 0xFF consume nothing. ids 0x0F, 0x10 and
    0x12 act on every 8th call only, and then take 2 rounds (returning 0 when only 1 was left). id 0x0E
    takes 1, or 2 when flag is nonzero, with no empty check. other ids take 1

    id         weapon item id
    flag       nonzero: id 0x0E takes 2 rounds
    returns    0 when out of ammo, else 1
 */
ULONG Tama_decrease_i(register ULONG id, register ULONG flag);

/*
    tells whether the equipped weapon can be reloaded

    returns    1 when the inventory holds the item of the weapon's first mix entry and the equipped id is not
               0x11, else 0 (returned in a full word, LONG, not UCHAR)
 */
LONG Tama_reload_ck(VOID);

/*
    moves up to Item_max rounds from the ammo item into the equipped weapon, adding them to its current
    count (the sum is not limited to Item_max); removes the ammo item when it is used up
 */
VOID Tama_reload(VOID);

/*
    sets the per-frame step of a sliding item cursor from the two cursor slots

    type    nonzero: sets Add_cp_x0/y0, with Y = 3 * (sub row - main row); 0: sets Add_cp_x1/y1, with
            Y = 3 * (main row - sub row)
 */
VOID Check_cursol_distance(register ULONG type);

#endif      // STATUS_H
