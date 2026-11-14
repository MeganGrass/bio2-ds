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
    UCHAR Size;     // inventory display size: 0 single slot, 1/2 first/second half of a two-slot item
    UCHAR dummy;    // padding byte
};

extern STATUS St;                      // status-screen state: equipment, cursors, task sub-state
extern UCHAR bk_cut;                   // camera-cut index saved while the status screen is up
extern LIGHT_CUT_DATA* bk_light;       // room light-cut pointer saved while the status screen is up
extern UCHAR mugen_sw;                 // unlimited-ammo debug switch

// starting item lists, 11 entries of 3 bytes (Id, Num, Size) per character, packed across 8 characters
extern UCHAR init_item_tbl_Leon[88][3];

// starting item lists for Ada and Sherry, 11 entries of 3 bytes (Id, Num, Size) per character
extern UCHAR init_item_tbl_Ada[22][3];

extern ITEM_DATA Item_data_tbl[101];   // item attribute/mix table, defined in ST_SUB04.C
extern FILE_DATA File_data[25];        // document/file data table, defined in ST_SUB04.C

/*
    sets up a new game's starting inventory and related save-data fields
*/
extern VOID Status_init(VOID);

/*
    loads the status-screen graphics and resets the per-session St fields
*/
extern VOID Status_init_m(VOID);

/*
    status-screen task: sets up display state and runs the state dispatch loop
*/
extern VOID Status(VOID);

/*
    status-screen task exit: applies any equipment change and restores screen state
*/
extern VOID St_exit(VOID);

/*
    starts the status-screen fade-out
*/
extern VOID St_fade_out_set(VOID);

/*
    waits for the fade-out to finish, then advances the main state
*/
extern VOID St_fade_out_wait(VOID);

/*
    swaps the inventory to or from Ada's/Sherry's item list for a player change
*/
extern VOID St_chenge_pl(register ULONG pl_id);

/*
    reloads the player's TIM
*/
extern VOID pl_tim_load(register ENEMY_WORK* pEm);

/*
    records a newly read document in the first free File_tag_bk slot
*/
extern ULONG St_file_set(register ULONG file_no);

/*
    sets the current room's map-visited flag
*/
extern VOID St_room_set(VOID);

/*
    draws an item/examine name, substituting its attribute name if already seen
*/
extern VOID St_disp_name(register LONG x, register LONG y, register ULONG at, register ULONG id);

/*
    writes an item-work slot's id, count and size
*/
extern VOID Set_iwork(register ULONG no, register ULONG id, register ULONG num, register ULONG size);

/*
    sets an item-work slot's count, including the paired slot of a two-slot item
*/
extern VOID Set_iwork_num(register ULONG no, register ULONG num);

/*
    returns the player's life-gauge color stage
*/
extern ULONG Check_pl_life(VOID);

/*
    returns whether an item id is a weapon type with cursor space reserved for its ammo
*/
extern ULONG Check_item_space(register ULONG id);

/*
    checks whether the cursor's two selected items can mix, returning the mix type
*/
extern ULONG Check_item_mix(VOID);

/*
    returns the first empty item slot, or the current item count
*/
extern LONG Search_item(register ULONG type);

/*
    returns the slot index holding the given item id, or -1
*/
extern LONG Search_item_id(register ULONG id);

/*
    removes the empty item slot and closes the gap
*/
extern VOID Sort_item(VOID);

/*
    shifts item-work slots to open or close room for a two-slot item
*/
extern VOID Shift_item(register ULONG type);

/*
    inserts a newly picked-up item into the inventory
*/
extern VOID Set_item(register ULONG id, register ULONG num, register ULONG* adr);

/*
    loads an item icon image into a status-screen slot
*/
extern VOID Pix_trans(register ULONG set_no, register ULONG* data_addr);

/*
    loads an item icon, and its paired slot for a two-slot item, on the player-select screen
*/
extern VOID Pix_trans_pl(register ULONG set_no, register ULONG id, register ULONG* data_addr);

/*
    moves an item icon from one status-screen slot to another
*/
extern VOID Pix_move(register ULONG base, register ULONG object);

/*
    clears an item icon slot to blank
*/
extern VOID Pix_clear(register ULONG set_no);

/*
    saves or restores the player-texture VRAM region used by the status screen
*/
extern VOID St_pltex_operation(register ULONG type);

/*
    checks whether the equipped weapon/ammo has rounds available
*/
extern ULONG Tama_ck_i(register ULONG id);

/*
    consumes ammo for a fired shot, with burst-rate throttling for automatic weapons
*/
extern ULONG Tama_decrease_i(register ULONG id, register ULONG flag);

/*
    checks whether the equipped weapon can be reloaded
*/
extern LONG Tama_reload_ck(VOID);

/*
    reloads the equipped weapon from its ammo item
*/
extern VOID Tama_reload(VOID);

/*
    computes the cursor-highlight offset between two inventory slots
*/
extern VOID Check_cursol_distance(register ULONG type);

#endif // STATUS_H
