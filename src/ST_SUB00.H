/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\ST_SUB00.H
 */

#ifndef ST_SUB00_H
#define ST_SUB00_H

#include "TYPES.H"

#define St_map_tbl_start    ((UCHAR*)(map_down_floor + 0x82))   // map_down_floor record 13 Flag (records: 8 bytes from +0x18, Flag at +2), unused
#define St_map_tbl_end      ((UCHAR*)(map_down_floor + 0x1A))   // Flag of record 0, where St_init_map_floor stops

/*
    one-time entry into the main status page: opens the item list and, in easy mode, sets the
    page count of the rookie file (File_data entry 23, 24 on DISC2) from story flags. fades in
    while drawing the page
 */
VOID St_init00(VOID);

/*
    per-frame handler of the main status page: runs the Sub_rtn0 step (fade out, fade wait, menu
    select, item list, map, file), then draws the item list, counts, equipment, ECG, face, message
    and menu
 */
VOID St_main00(VOID);

/*
    top-level menu cursor: left and right move among the four entries (Mcursol0 0 file, 1 map,
    2 item, 3 exit). confirm opens the page or exits; cancel, or the status key (pad 1 START with
    LOCALE_JA_JP) while Exit_flg is 1, exits
 */
VOID St_menu0_select(VOID);

/*
    item list page: moves the inventory cursor (10 is the cell above the list; up from it returns
    to the top menu), opens the command menu of the selected item (ITEM_CMD_*), drives its slide
    steps and runs the chosen command. item 4 has a fourth command that toggles COMMON_FLG_126
 */
VOID St_menu0_item(VOID);

/*
    use or equip the item under the cursor. ids below 0x14 toggle the equipped slot. other ids run
    in steps of Sub_rtn3 (ITEM_USE_*): ids below 0x1E show message 5; healing and curing items
    run an ECG sweep, then clear STATUS_FLG_NEAR_DEATH, add Add_life (capped at Max_life) and
    consume the item (item 0x23 also increments SaveData.Cure_cnt; curing items zero
    Poison_timer). any other id with its Use_flg bit set is stored in SaveData.Use_id and closes
    the status screen, else message 7 is shown
 */
VOID St_com_use_equip(VOID);

/*
    item-mix state machine on Sub_rtn3 (ITEM_MIX_*). ITEM_MIX_NONE moves the second cursor and
    takes the Check_item_mix result as the next step; ITEM_MIX_CREATE..ITEM_MIX_CONV_SUB apply that
    combination (new item, stacking, reloading, conversion); ITEM_MIX_HERB asks for confirmation
    before ITEM_MIX_CREATE; ITEM_MIX_SLIDE and ITEM_MIX_PACK animate the cursor and close the gaps
    in the list; ITEM_MIX_REJECT shows message 2 and returns to the item list. ITEM_MIX_ADD_MAIN
    and ITEM_MIX_ADD_SUB reject only when the slot being filled is an id below 0x14 already at
    Item_max, or item 0x0F at 255
 */
VOID St_com_mix(VOID);

/*
    item-inspect state machine: loads the item picture from ITPS_ITP, slides the frame and
    message in and shows the description (message item id + 0x10). when the message closes, sets
    the Item_c_flg bit numbered by the item's Item_attribute and slides back out. draws the
    picture and frame every call
 */
VOID St_com_inspect(VOID);

/*
    file page of the top-level menu (Sub_rtn1, FILE_STEP_*): loads its models and image; left and
    right turn among the three books, confirm enters a book (tested on its slot 0 only), up and
    down pick a file, confirm opens it, left and right turn its pages. cancel backs out one level,
    from the book level to the top menu. runs the slide animations between these stages and draws
    the frame every call
 */
VOID St_menu0_file(VOID);

/*
    task that reads the image of the selected document from FILES_TIM into ST_LOAD_BUF, then
    exits: the document's first entry when Fread_char is 0, else the entry of page F_page_no
 */
VOID file_moji_load(VOID);

/*
    moves F_sel_file to the next or previous non-empty file-tag slot of the current book,
    wrapping; does nothing if the book is empty

    type      0 next, nonzero previous
 */
VOID move_file_tag(register ULONG type);

/*
    map page of the top-level menu: loads the map of the player's room, then lets the pad browse
    the linked floors until cancel
 */
VOID St_menu0_map(VOID);

/*
    builds two 8 x 8 sprites in ST_SPRT_A for each of the 14 door records of map_down_floor, last
    record first, and sets up the draw mode St.Dmode[19]
 */
VOID St_init_map_floor(VOID);

/*
    adds the door markers of page St.Map_no to the current frame's OT, then the draw mode
    St.Dmode[19]. a marker needs the record to belong to the page, its Map_i_flg bit set, its
    Key_flg bit clear and a Flag byte that allows the scenario; markers are lit or dimmed by
    blink_sw0
 */
VOID St_disp_map_floor(VOID);

/*
    builds the map sprite pool for page St.Map_no, two sprites (one per buffer) for each of: the
    player marker, the two floor-change arrows, the two corner sprites and every room. then builds
    the door markers
 */
VOID St_init_disp_map(VOID);

/*
    draws the map page: the player marker (only on the player's page), the floor-change arrows
    (pages 2 and up, when the linked page's Map_o_flg bit is set), the corner sprites, the rooms
    that the map flags make visible, coloured by their state, and, unless STAT_4TH_SURVIVOR, the
    door markers
 */
VOID St_disp_map(VOID);

/*
    gives the map page of a room; some rooms also depend on the player's floor, the scenario, story
    flags, the previous room (Room_no_old) or bk_cut

    stage     STAGE_n; a stage above STAGE_7 gives page 0
    room      room number within the stage
    returns   map page number (MAP_PAGE_*)
 */
ULONG Check_map_no(register ULONG stage, register ULONG room);

/*
    gives the index of a room in the MAP_DATA table of a map page

    map_no    map page number (MAP_PAGE_*)
    room      room number within the stage
    returns   room index in the page's table; 0 for a page without a case of its own
 */
ULONG Check_room_no(register ULONG map_no, register ULONG room);

/*
    input state of the direct map screen (St_main03): pulses the blink timer and moves between
    linked floors with up and down, loading the new page's image in the next call; cancel or the
    status key (also pad 1 START with LOCALE_JA_JP) sets Sub_rtn0 to ST_FADE_SET
 */
VOID St_menu1_map(VOID);

/*
    one-time entry into the direct map screen: loads the image of the player's map page and builds
    its sprite pool; fades in while drawing it and plays a sound
 */
VOID St_init03(VOID);

/*
    per-frame handler of the direct map screen (fade out, fade wait or St_menu1_map), then draws
    the map (only in MAP_STEP_DIRECT_VIEW) and the wall
 */
VOID St_main03(VOID);

/*
    pulses the blink timer (playing a sound as each falling ramp ends), then draws the map-rooms
    page: the corner sprites, the visible rooms of page St.Map_no with the room St_room_tbl[St.dm00]
    flashing, and, unless STAT_4TH_SURVIVOR, the door markers
 */
VOID St_disp_map_rooms(VOID);

/*
    one-time entry into the map-rooms page: picks the map page from St.dm00, loads its image and
    builds the sprite pool; fades in while drawing it and plays a sound
 */
VOID St_init_map_rooms(VOID);

/*
    input state of the map-rooms page: cancel or the status key (also pad 1 START with LOCALE_JA_JP)
    plays a sound and sets Sub_rtn0 to ST_FADE_SET
 */
VOID St_map_cancel(VOID);

/*
    per-frame handler of the map-rooms page (fade out, fade wait or St_map_cancel), then draws the
    room map and its wall
 */
VOID St_main_map_rooms(VOID);

#endif      // ST_SUB00_H
