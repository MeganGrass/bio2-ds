/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\STATUS.H
 */
#ifndef STATUS_H
#define STATUS_H
#include "DEF\TYPES.H"
#include "GAME.H"
#include "SUB.H"

struct tagITEM_WORK
{
    UCHAR Id;       // item id, 0 means the slot is empty
    UCHAR Num;      // item count (0xFF for an unlimited/infinite item)
    UCHAR Size;     // 0 single slot, 1/2 first/second half of a two-slot item, 3 two-slot item held in one item-box slot
    UCHAR dummy;    // padding byte
};

extern STATUS St;                      // status-screen state: equipment, cursors, task sub-state
extern UCHAR bk_cut;                   // camera-cut index saved while the status screen is up
extern LIGHT_CUT_DATA* bk_light;       // room light-cut pointer saved while the status screen is up
extern UCHAR mugen_sw;                 // declared only: nothing defines or references it

extern ITEM_DATA Item_data_tbl[101];   // item attribute/mix table, defined in ST_SUB04.C
extern FILE_DATA File_data[25];        // document/file data table, defined in ST_SUB04.C

/*
    sets up a new game's inventory: picks a starting list by game mode and player, sets the
    equipped item, clears the item box and file list, sets the slot count and flags, then
    applies the easy-mode and arrange-mode additions (mostly into the item box)
*/
extern VOID Status_init(VOID);

/*
    loads the status-screen TIMs and the icons of the 10 inventory slots, sets up St.Dmode,
    resets St routine state, sets player Status_flg bit 0 when the equipped slot's count is
    nonzero and Weapon_mugen bit 0x1F when Key_idx is not 2, and adjusts map layout entries
    and map flags for the game mode
*/
extern VOID Status_init_m(VOID);

/*
    status-screen task: suspends task 0, saves the room light and cut, installs its own light,
    builds the panels, then calls Status_proc_tbl[St_type][Main_rtn] once per frame forever
*/
extern VOID Status(VOID);

/*
    leaves the status screen: stores the equipment away for key items 0x32/0x43/0x4B, reloads
    the player's weapon if needed, applies an equipment change to Player.Type, restores the
    player texture VRAM area, background, geometry, cut and light, wakes task 0 and ends the
    task
*/
extern VOID St_exit(VOID);

/*
    starts a fade-out on fade slot 0 (step 0x1800) and sets Sub_rtn0 to 1
*/
extern VOID St_fade_out_set(VOID);

/*
    once fade slot 0 reports finished, rewrites it with no step, level 0x7FFF and sets
    Main_rtn to 2 (St_exit)
*/
extern VOID St_fade_out_wait(VOID);

/*
    for player ids 0x0E and 0x0F, backs up the inventory, slot count and equip slot and loads
    that player's starting list. for any other id, if a backup exists (Common_flg 0x7F),
    restores slots 0..9, the count and equip slot and sets slot 10 to item 0x30 (odd id) or
    0x2F, then clears the flag
*/
extern VOID St_chenge_pl(register ULONG pl_id);

/*
    reloads the player file only for its TIM; the TMD pointers are rebuilt into the model
    copy that Player_set left at Pl_model_copy_buf (same +3 / +10 word offsets as
    Player_set)
*/
extern VOID pl_tim_load(register ENEMY_WORK* pEm);

/*
    stores file_no in the first free (0xFF) File_tag_bk slot and returns the slot index.
    when all 24 are used nothing is stored and there is no return statement
*/
extern ULONG St_file_set(register ULONG file_no);

/*
    sets the current room's Map_flg bit (stage base + Room_no) and the Map_o_flg bit given
    by Check_map_no
*/
extern VOID St_room_set(VOID);

/*
    draws item id's name with attribute at | 0x4000. when the item's attribute nibble is
    nonzero and that Item_c_flg bit is set, draws name 0x81 + nibble instead
*/
extern VOID St_disp_name(register LONG x, register LONG y, register ULONG at, register ULONG id);

/*
    writes an item-work slot's id, count and size
*/
extern VOID Set_iwork(register ULONG no, register ULONG id, register ULONG num, register ULONG size);

/*
    sets an item-work slot's count, including the paired slot of a two-slot item (slot
    no + 1 for Size 1, the preceding slot no - 1 for Size 2); stores num as passed (no
    UCHAR mask)
*/
extern VOID Set_iwork_num(register ULONG no, register ULONG num);

/*
    returns the player's condition: 4 when Poison_timer is nonzero; else 0 when Life is above
    half of Max_life, else 1 (Life 41 or more), 2 (21..40) or 3 (below 21)
*/
extern ULONG Check_pl_life(VOID);

/*
    returns 1 for item ids 0x0E..0x12, which Set_item stores in two slots, else 0
*/
extern ULONG Check_item_space(register ULONG id);

/*
    looks up the sub-cursor item in the main-cursor item's mix table. on a match stores
    St.Mixed_id and St.Mixed_pix_no and returns the mix type; returns 0 when there is no
    match, the sub slot is empty or both cursors are on the same slot
*/
extern ULONG Check_item_mix(VOID);

/*
    scans the first Max_item_num slots. type 0: returns the first empty slot, or -1. type
    nonzero: returns the number of empty slots
*/
extern LONG Search_item(register ULONG type);

/*
    returns the slot index holding the given item id, or -1
*/
extern LONG Search_item_id(register ULONG id);

/*
    closes the gap at the first empty slot (only that one): moves the later slots and their
    icons down and adjusts the equip and pending slot numbers. when the first empty slot is
    9, only clears slot 9 and its icon; when it is the last of Max_item_num slots and below
    9, slot Max_item_num (outside the list) is moved down into it
*/
extern VOID Sort_item(VOID);

/*
    type 1: moves slots and icons up by two to open slots 0 and 1 (the last two are lost).
    otherwise: moves them down by two and clears the last two slots. adjusts the equip slot,
    or unequips when it was moved out. the icon cells cleared by the second case are fixed at
    11 and 12
*/
extern VOID Shift_item(register ULONG type);

/*
    adds an item. ids 0x0E..0x12 shift the list up and fill slots 0 and 1 (Size 1 and 2) with
    two 300-word icons from adr; others go in the first empty slot with one icon. the empty
    slot search result is not checked
*/
extern VOID Set_item(register ULONG id, register ULONG num, register ULONG* adr);

/*
    uploads an icon image (20x30 VRAM units) to icon cell set_no: three cells per row, at
    VRAM x 0x280, 0x294 and 0x2A8, rows from y 0x100
*/
extern VOID Pix_trans(register ULONG set_no, register ULONG* data_addr);

/*
    as Pix_trans, but into a second cell grid at VRAM x 0x1C0, 0x1D4 and 0x1E8 (the
    item-box screen calls this). for ids 0x0E..0x12 also fills cell set_no + 1: first with
    the same image, then with the one 0x56 icons further on
*/
extern VOID Pix_trans_pl(register ULONG set_no, register ULONG id, register ULONG* data_addr);

/*
    copies icon cell base onto cell object in VRAM (Pix_trans cell grid)
*/
extern VOID Pix_move(register ULONG base, register ULONG object);

/*
    clears icon cell set_no of the Pix_trans grid by copying the 20x30 VRAM block at
    (0x2A8, 0x100), which is cell 2 of that grid, over it
*/
extern VOID Pix_clear(register ULONG set_no);

/*
    type 0 saves the VRAM rectangle (0x1C0, 0x100, 0x40 x 0x100) to St_pltex_buf; nonzero
    restores it
*/
extern VOID St_pltex_operation(register ULONG type);

/*
    returns nonzero when weapon id can fire: for ids 0x0F and 0x11 with an equipped count of
    0xFF, for an unlimited-ammo weapon, or when the equipped count is nonzero (at least 3 for
    id 0x0E). sets STAT_INF_AMMO for the 0xFF cases and for id 0x12 with its unlimited bit
*/
extern ULONG Tama_ck_i(register ULONG id);

/*
    consumes ammo for a shot; returns 0 when out of ammo, else 1. unlimited weapons and a
    count of 0xFF consume nothing. ids 0x0F, 0x10 and 0x12 act on every 8th call only, and
    then take 2 rounds (returning 0 when only 1 was left). id 0x0E takes 1, or 2 when flag is
    nonzero, with no empty check. other ids take 1
*/
extern ULONG Tama_decrease_i(register ULONG id, register ULONG flag);

/*
    returns 1 when the inventory holds the item of the equipped weapon's first mix entry and
    the equipped id is not 0x11, else 0. returns the 0 or 1 in a full word (LONG, not UCHAR)
*/
extern LONG Tama_reload_ck(VOID);

/*
    moves up to Item_max rounds from the ammo item into the equipped weapon, adding them to
    its current count (the sum is not limited to Item_max); removes the ammo item when it is
    used up
*/
extern VOID Tama_reload(VOID);

/*
    sets the per-frame step of a sliding item cursor from the two cursor slots. type nonzero
    sets Add_cp_x0/y0, with Y = 3 * (sub row - main row); type 0 sets Add_cp_x1/y1, with
    Y = 3 * (main row - sub row)

    loads the Item_work Size once, before the Icursol_main parity test, and keeps the
    cursor index of the selected slot in a register for the whole arm; the Add_cp_y*
    calculation reads both cursors again after the Add_cp_x* store
*/
extern VOID Check_cursol_distance(register ULONG type);

#endif // STATUS_H
