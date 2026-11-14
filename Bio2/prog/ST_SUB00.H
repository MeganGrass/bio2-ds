/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\ST_SUB00.H
 */

#ifndef ST_SUB00_H
#define ST_SUB00_H

#include "DEF\TYPES.H"
#include "CD.H"
#include "GAME.H"

// map floor tile walk start / end (stepped by 8): the Flag byte of the last and of the first door record,
// which follow the 24 floor links of map_down_floor (record 13 at +0x18+0x68+2, record 0 at +0x18+2)
#define St_map_tbl_start ((UCHAR*)(map_down_floor + 0x82))
#define St_map_tbl_end ((UCHAR*)(map_down_floor + 0x1A))


extern UCHAR St_room_tbl[5];                         // room index per value of St.dm00, used by St_disp_map_rooms
extern fpos maps_floc[20];                           // CD layout of the map-screen TIM/TM2 images, indexed by Map_info[].File_no
extern fpos fits_floc[191];                          // CD layout of the save-file TIM/TM2 pages, indexed through File_offset
extern UCHAR map_up_floor[24];                       // next map page up from each map page, by floor-change link
extern UCHAR map_down_floor[136];                    // 24 down-floor links, then 14 eight-byte door records (Key_flg, Map_no, Flag, Tex, X, Y)
extern VOID (*Status_direct_map_proc_tbl2[3])(VOID); // fade-out/cancel dispatch for the map-rooms sub-page
extern MAP_STAGE_INFO Map_info[20];                  // per-map-page file and room table, indexed by Map_no

/*
    one-time entry into the main status page: applies the easy-mode item-page
    overrides, then fades in while drawing the item list, count, equipment,
    health line, face, message and menu
 */
VOID St_init00(VOID);

/*
    per-frame dispatch for the main status page (fade out, fade wait, menu
    select, item menu, map or file), then draws the item list, count,
    equipped item, health line, face, message and menu
 */
VOID St_main00(VOID);

/*
    top-level menu cursor: the pad moves the selection among the four entries
    and a trigger opens the chosen page or closes the menu
 */
VOID St_menu0_select(VOID);

/*
    item-list page: moves the inventory cursor, opens the use/mix/inspect
    submenu for the selected item and drives its slide-in and slide-out steps
 */
VOID St_menu0_item(VOID);

/*
    equips or unequips the selected weapon, or applies a usable item (cure,
    recovery or key item use) and advances to its result step
 */
VOID St_com_use_equip(VOID);

/*
    item-mix state machine: moves the second cursor, checks whether the two
    items can mix, then plays out the slide, swap and result steps for every
    mix outcome
 */
VOID St_com_mix(VOID);

/*
    item-inspect state machine: loads and frames the item's ITP image, slides
    the frame and message in, shows the description and slides back out
 */
VOID St_com_inspect(VOID);

/*
    file-select page: loads its models and image, steps the book/file cursor
    and page browser, and drives the slide transitions between its stages
 */
VOID St_menu0_file(VOID);

/*
    background task that reads the glyph TIM for the current save file's
    page text into St_load_buf
 */
VOID file_moji_load(VOID);

/*
    moves F_sel_file to the next (type != 0: previous) non-empty file-tag
    slot of the current book
 */
VOID move_file_tag(register ULONG type);

/*
    map page of the top-level menu: loads the map for the current stage and
    room, then lets the pad browse connected floors before returning
 */
VOID St_menu0_map(VOID);

/*
    builds the fixed map-page sprite pool: the two floor-change arrows, the
    page corner icons and one marker per room of the current map
 */
VOID St_init_disp_map(VOID);

/*
    draws the map page: the player marker, the floor-change arrows, the page
    corner icons and one sprite per room of the current map
 */
VOID St_disp_map(VOID);

/*
    map page number of room "room" in stage "stage"; stages above 6 return 0
 */
ULONG Check_map_no(register ULONG stage, register ULONG room);

/*
    room index of room number "room" within map page "map_no"; a page number
    without a table returns 0
 */
ULONG Check_room_no(register ULONG map_no, register ULONG room);

/*
    map page of the top-level menu's floor browser: blinks the cursor,
    switches floor with the pad and leaves on cancel, then loads the newly
    selected floor's image
 */
VOID St_menu1_map(VOID);

/*
    one-time entry into the floor browser: loads the current map image,
    builds its sprite pool and fades in while drawing it
 */
VOID St_init03(VOID);

/*
    per-frame dispatch for the floor browser (fade out, fade wait or the
    browser itself), then draws the map and its wall
 */
VOID St_main03(VOID);

/*
    one-time entry into the map-rooms page: picks the map for the current
    scenario, loads and shows its image, then fades in while drawing it
 */
VOID St_init_map_rooms(VOID);

/*
    per-frame dispatch for the map-rooms page, then draws the room map and
    its wall
 */
VOID St_main_map_rooms(VOID);

/*
    cancels out of the map-rooms page back to the previous menu
 */
VOID St_map_cancel(VOID);

/*
    builds the sprite pool for the map's floor-connector icons by walking
    map_down_floor's door records
 */
VOID St_init_map_floor(VOID);

/*
    adds the floor-connector sprites, and the map's end-of-list primitive, to
    the current frame's OT
 */
VOID St_disp_map_floor(VOID);

/*
    draws the map-rooms page's room cells, blinking cursor and room-change
    flags
 */
VOID St_disp_map_rooms(VOID);

#endif // ST_SUB00_H
