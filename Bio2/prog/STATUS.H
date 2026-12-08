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

#include "DEF\TYPES.H"
#include <LIBGPU.H>

// defined ahead of GAME.H, whose tagPDEMO holds ITEM_WORK by value
struct tagITEM_WORK
{
    UCHAR Id;       // item id, 0 means the slot is empty
    UCHAR Num;      // item count (0xFF for an unlimited/infinite item)
    UCHAR Size;     // 0 single slot, 1/2 first/second half of a two-slot item, 3 two-slot item held in one item-box slot
    UCHAR dummy;    // padding byte
};

#include "MD_SUB.H"

// player condition returned by Check_pl_life, the type argument of St_disp_ECG: it selects the ECG
// waveform (Ecg_line_tbl), its colour (Ecg_col_tbl) and the condition label
#define PL_COND_FINE        0   // Life above half of Max_life
#define PL_COND_CAUTION0    1   // half of Max_life or less, 41 or more
#define PL_COND_CAUTION1    2   // half of Max_life or less, 21..40
#define PL_COND_DANGER      3   // half of Max_life or less, below 21
#define PL_COND_POISON      4   // poisoned, whatever Life is
#define PL_COND_NUM         5

// St.Recover_type: animation of the ECG panel drawn by St_disp_ECG. a finished sweep goes back to
// ECG_ANIM_TRACE
#define ECG_ANIM_TRACE      0   // waveform of the player condition
#define ECG_ANIM_HEAL       1   // green sweep: the item restores life
#define ECG_ANIM_CURE       2   // blue sweep: the item cures poison
#define ECG_ANIM_HEAL_CURE  3   // yellow sweep: the item restores life and cures poison

struct tagECG_POINT
{
    UCHAR Y; // y offset of this ECG trace segment within the status panel
    UCHAR H; // height of this ECG trace segment
};

struct tagITEM_MIX_DATA
{
    UCHAR Object_item_id; // item id this entry combines with the held item
    UCHAR Mix_type;       // combination result code (ITEM_MIX_*), returned by Check_item_mix
    UCHAR Result_item;    // item id produced by the combination
    CHAR Mixed_pix_no;    // index of the result's picture in ST_LOAD_BUF (0x4B0 bytes each from COMMON\DATA\MIX.PIX)
};

struct tagITEM_DATA
{
    UCHAR Item_max;            // maximum count holdable for this item
    UCHAR Item_attribute;      // G.SaveData.Item_c_flg bit number; when non-zero and set, an alternate item name is shown
    UCHAR Item_num_col;        // print_num mode for the held count; bit 7 adds suffix glyph 10, bit 4 follows Weapon_mugen
    UCHAR Item_mix_num;        // number of entries in Item_mix_data
    ITEM_MIX_DATA* Item_mix_data; // combination table for this item
};

// the file list (G.SaveData.File_tag_bk): FILE_BOOK_NUM books of FILE_BOOK_FILES slots, each slot holding
// a file number (index into File_data; the item name is ITEM_FILE_TOP + number) or FILE_TAG_NONE
#define FILE_BOOK_NUM       3
#define FILE_BOOK_FILES     8
#define FILE_TAG_NUM        (FILE_BOOK_NUM * FILE_BOOK_FILES)
#define FILE_TAG_NONE       0xFF    // free slot
// the file numbers that the code names: "Rookie files", whose page count follows the story flags
#define FILE_NO_ROOKIE_1    23      // first disc
#define FILE_NO_ROOKIE_2    24      // second disc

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
// St.St_type: which screen the status task was asked for, first index of Status_proc_tbl.  it is set
// before STAT_STATUS_SCREEN takes effect, and St_exit puts it back to ST_TYPE_MAIN
#define ST_TYPE_MAIN        0   // inventory screen, with its map and file pages
#define ST_TYPE_ITEM_BOX    1   // item box
#define ST_TYPE_ITEM_GET    2   // picking up an item or a file
#define ST_TYPE_MAP         3   // map on its own (Japanese version: the status key)
#define ST_TYPE_MAP_HINT    4   // map shown by a room script (St_map_hint), page chosen by St.dm00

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
    UCHAR St_type;              // ST_TYPE_*, first index of Status_proc_tbl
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
    SCHAR Recover_type;         // ECG animation, ECG_ANIM_*
    SCHAR Ecg_rtn;              // set when a recovery sweep is done; the next frame returns to the normal trace
    SHORT Heal_x;               // sweep head of ECG_ANIM_HEAL and ECG_ANIM_HEAL_CURE
    SHORT Cure_y;               // sweep head of ECG_ANIM_CURE
    MODEL_WORK Fmodel[30];      // file-book models, 10 slots per book: slot 0 is the parent of file slots 1..8
    USHORT Add_life;            // health restored by the item currently in use
    UCHAR dm00;                 // map-hint index; set by St_map_hint, read by the map-room routines
    UCHAR Equip_pending_flg;    // set when Status should restore the pending equip slot on entry
    UCHAR Equip_pending_no;     // item-box index to restore when Equip_pending_flg is set
    UCHAR Equip_pending_id;     // item id to restore when Equip_pending_flg is set
    UCHAR Unknown_e06[2];       // unused; pads Dmode to its struct offset
    DR_MODE Dmode[24][2];       // status-screen draw-mode primitives, one per draw buffer
};

extern STATUS St;                      // status-screen state: equipment, cursors, task sub-state
extern UCHAR bk_cut;                   // camera-cut index saved while the status screen is up

/*
    sets up a new game's inventory: picks a starting list by game mode and player, sets the
    equipped item, clears the item box and file list, sets the slot count and flags, then
    applies the easy-mode and arrange-mode additions (mostly into the item box)
*/
VOID Status_init(VOID);

/*
    loads the status-screen TIMs and the icons of the 10 inventory slots, sets up St.Dmode,
    resets St routine state, sets player STATUS_FLG_TAMA_CK when the equipped slot's count is
    nonzero and MUGEN_MANUAL_AIM when Key_idx is not 2 (that bit is not set with
    LOCALE_JA_JP), and adjusts map layout entries and map flags for the game mode
*/
VOID Status_init_m(VOID);

/*
    status-screen task: suspends task 0, saves the room light and cut, installs its own light,
    builds the panels, then calls Status_proc_tbl[St_type][Main_rtn] once per frame forever
*/
VOID Status(VOID);

/*
    leaves the status screen: restores the player texture VRAM area; for used key items
    0x32/0x43/0x4B stores the equipment away (in the Equip_pending fields); reloads the player's
    weapon when St_type is ST_TYPE_ITEM_BOX; applies an equipment change to Player.Type; restores the
    background, geometry, camera cut and light, resumes task 0 and ends the status task
*/
VOID St_exit(VOID);

/*
    starts a fade-out on fade slot 0 (step 0x1800) and sets Sub_rtn0 to 1
*/
VOID St_fade_out_set(VOID);

/*
    once fade slot 0 reports finished, rewrites it with no step, level 0x7FFF and sets
    Main_rtn to 2 (St_exit)
*/
VOID St_fade_out_wait(VOID);

/*
    for player ids 0x0E and 0x0F, backs up the inventory, slot count and equip slot and loads
    that player's starting list. for any other id, if a backup exists (COMMON_FLG_ITEM_BACKUP),
    restores slots 0..9, the count and equip slot and sets slot 10 to item 0x30 (odd id) or
    0x2F, then clears the flag
*/
VOID St_chenge_pl(register ULONG pl_id);

/*
    reloads the player file only for its TIM; the TMD pointers are rebuilt into the model
    copy that Player_set left at PL_MODEL_COPY_BUF (same +3 / +10 word offsets as
    Player_set)
*/
VOID pl_tim_load(register ENEMY_WORK* pEm);

/*
    stores file_no in the first free (FILE_TAG_NONE) File_tag_bk slot and returns the slot index.
    when all FILE_TAG_NUM are used nothing is stored and there is no return statement
*/
ULONG St_file_set(register ULONG file_no);

/*
    sets the current room's Map_flg bit (stage base + Room_no) and the Map_o_flg bit given
    by Check_map_no
*/
VOID St_room_set(VOID);

/*
    draws item id's name with attribute at | MOJI_PROPORTIONAL. when the item's attribute nibble is
    nonzero and that Item_c_flg bit is set, draws name ITEM_NAME_ALT_TOP + nibble instead
*/
VOID St_disp_name(register LONG x, register LONG y, register ULONG at, register ULONG id);

/*
    writes an item-work slot's id, count and size
*/
VOID Set_iwork(register ULONG no, register ULONG id, register ULONG num, register ULONG size);

/*
    sets an item-work slot's count, including the paired slot of a two-slot item (slot
    no + 1 for Size 1, the preceding slot no - 1 for Size 2); stores num as passed (no
    UCHAR mask)
*/
VOID Set_iwork_num(register ULONG no, register ULONG num);

/*
    returns the player's condition, PL_COND_*: PL_COND_POISON when Poison_timer is
    nonzero; else PL_COND_FINE when Life is above half of Max_life, else
    PL_COND_CAUTION0 (Life 41 or more), PL_COND_CAUTION1 (21..40) or PL_COND_DANGER
    (below 21). Life is compared unsigned, so a negative Life counts as above half
*/
ULONG Check_pl_life(VOID);

/*
    returns 1 for item ids 0x0E..0x12, which Set_item stores in two slots, else 0
*/
ULONG Check_item_space(register ULONG id);

/*
    looks up the sub-cursor item in the main-cursor item's mix table. on a match stores
    St.Mixed_id and St.Mixed_pix_no and returns the mix type; returns 0 when there is no
    match, the sub slot is empty or both cursors are on the same slot
*/
ULONG Check_item_mix(VOID);

/*
    scans the first Max_item_num slots. type 0: returns the first empty slot, or -1. type
    nonzero: returns the number of empty slots
*/
LONG Search_item(register ULONG type);

/*
    returns the slot index holding the given item id, or -1
*/
LONG Search_item_id(register ULONG id);

/*
    closes the gap at the first empty slot (only that one): moves the later slots and their
    icons down and adjusts the equip and pending slot numbers. when the first empty slot is
    9, only clears slot 9 and its icon; when it is the last of Max_item_num slots and below
    9, slot Max_item_num (outside the list) is moved down into it
*/
VOID Sort_item(VOID);

/*
    type 1: moves slots and icons up by two to open slots 0 and 1 (the last two are lost).
    otherwise: moves them down by two and clears the last two slots. adjusts the equip slot,
    or unequips when it was moved out. the icon cells cleared by the second case are fixed at
    11 and 12
*/
VOID Shift_item(register ULONG type);

/*
    adds an item. ids 0x0E..0x12 shift the list up and fill slots 0 and 1 (Size 1 and 2) with
    two 300-word icons from adr; others go in the first empty slot with one icon. the empty
    slot search result is not checked
*/
VOID Set_item(register ULONG id, register ULONG num, register ULONG* adr);

/*
    uploads an icon image (20x30 VRAM units) to icon cell set_no: three cells per row, at
    VRAM x 0x280, 0x294 and 0x2A8, rows from y 0x100
*/
VOID Pix_trans(register ULONG set_no, register ULONG* data_addr);

/*
    as Pix_trans, but into a second cell grid at VRAM x 0x1C0, 0x1D4 and 0x1E8 (the
    item-box screen calls this). for ids 0x0E..0x12 also fills cell set_no + 1: first with
    the same image, then with the one 0x56 icons further on
*/
VOID Pix_trans_pl(register ULONG set_no, register ULONG id, register ULONG* data_addr);

/*
    copies icon cell base onto cell object in VRAM (Pix_trans cell grid)
*/
VOID Pix_move(register ULONG base, register ULONG object);

/*
    clears icon cell set_no of the Pix_trans grid by copying the 20x30 VRAM block at
    (0x2A8, 0x100), which is cell 2 of that grid, over it
*/
VOID Pix_clear(register ULONG set_no);

/*
    type 0 saves the VRAM rectangle (0x1C0, 0x100, 0x40 x 0x100) to ST_PLTEX_BUF; nonzero
    restores it
*/
VOID St_pltex_operation(register ULONG type);

/*
    returns nonzero when weapon id can fire: for ids 0x0F and 0x11 with an equipped count of
    0xFF, for an unlimited-ammo weapon, or when the equipped count is nonzero (at least 3 for
    id 0x0E). sets STAT_INF_AMMO for the 0xFF cases and for id 0x12 with its unlimited bit
*/
ULONG Tama_ck_i(register ULONG id);

/*
    consumes ammo for a shot; returns 0 when out of ammo, else 1. unlimited weapons and a
    count of 0xFF consume nothing. ids 0x0F, 0x10 and 0x12 act on every 8th call only, and
    then take 2 rounds (returning 0 when only 1 was left). id 0x0E takes 1, or 2 when flag is
    nonzero, with no empty check. other ids take 1
*/
ULONG Tama_decrease_i(register ULONG id, register ULONG flag);

/*
    returns 1 when the inventory holds the item of the equipped weapon's first mix entry and
    the equipped id is not 0x11, else 0. returns the 0 or 1 in a full word (LONG, not UCHAR)
*/
LONG Tama_reload_ck(VOID);

/*
    moves up to Item_max rounds from the ammo item into the equipped weapon, adding them to
    its current count (the sum is not limited to Item_max); removes the ammo item when it is
    used up
*/
VOID Tama_reload(VOID);

/*
    sets the per-frame step of a sliding item cursor from the two cursor slots. type nonzero
    sets Add_cp_x0/y0, with Y = 3 * (sub row - main row); type 0 sets Add_cp_x1/y1, with
    Y = 3 * (main row - sub row)

    loads the Item_work Size once, before the Icursol_main parity test, and keeps the
    cursor index of the selected slot in a register for the whole arm; the Add_cp_y*
    calculation reads both cursors again after the Add_cp_x* store
*/
VOID Check_cursol_distance(register ULONG type);

// button that closes the status screen
#ifdef LOCALE_JA_JP
#define ST_EXIT_TRG (G.Padd1_trg & PAD_START)
#else
#define ST_EXIT_TRG (G.Key_trg & KEY_STATUS)
#endif

#endif // STATUS_H
