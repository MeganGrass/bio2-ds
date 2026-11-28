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

// Flag byte of the last and of the first of the 14 eight-byte door records that follow the 24 floor
// links of map_down_floor (record 13 at +0x18+0x68+2, record 0 at +0x18+2). St_init_map_floor walks
// down in steps of 8 and stops at St_map_tbl_end; St_map_tbl_start is not used
#define St_map_tbl_start ((UCHAR*)(map_down_floor + 0x82))
#define St_map_tbl_end ((UCHAR*)(map_down_floor + 0x1A))


extern UCHAR St_room_tbl[5];                         // room number per value of St.dm00, used by St_disp_map_rooms
extern fpos maps_floc[20];                           // map page images within MAPS_PIX, indexed by Map_info[].File_no
extern fpos fits_floc[191];                          // document (file item) images within FILES_TIM, indexed through File_offset
extern UCHAR map_up_floor[24];                       // next map page up from each map page, by floor-change link
extern UCHAR map_down_floor[136];                    // 24 down-floor links, then 14 eight-byte door records (Key_flg, Map_no, Flag, Tex, X, Y)
extern VOID (*Status_direct_map_proc_tbl2[3])(VOID); // fade-out/cancel dispatch for the map-rooms sub-page
extern MAP_STAGE_INFO Map_info[20];                  // per-map-page file and room table, indexed by Map_no

/*
    one-time entry into the main status page, starting in the item list. in
    easy mode, first sets Page_max (last page index) of File_data entry 23 (24
    on DISC2) from story flags. then fades in while drawing the item list, counts,
    equipment, ECG, face, message, menu, item name and cursor
 */
VOID St_init00(VOID);

/*
    per-frame dispatch for the main status page (fade out, fade wait, menu
    select, item menu, map or file), then draws the item list, count,
    equipped item, health line, face, message and menu
 */
VOID St_main00(VOID);

/*
    top-level menu cursor: left and right move among the four entries
    (Mcursol0 0 file, 1 map, 2 item, 3 exit). confirm opens the page or
    exits; cancel, or the status key while Exit_flg is 1, exits
 */
VOID St_menu0_select(VOID);

/*
    item-list page: moves the inventory cursor (10 is the extra cell above
    the list; up from it returns to the top menu), opens the use/mix/inspect
    submenu for the selected item, drives its slide-in and slide-out steps
    and runs the chosen command. item 4 gets a fourth command that toggles
    Common_flg 0x7E
 */
VOID St_menu0_item(VOID);

/*
    use/equip command. ids below 0x14 toggle the equipped slot. other ids
    run in steps of Sub_rtn3: ids below 0x1E show message 5; healing and
    poison-cure items start an ECG sweep, then clear Player.Status_flg bit
    12, add Add_life (capped at Max_life) and consume the item (item 0x23
    also increments SaveData.Cure_cnt; the poison-curing ones zero
    Poison_timer at once). any other id with its Use_flg bit set is stored in
    Use_id and closes the status screen, else message 7 is shown
 */
VOID St_com_use_equip(VOID);

/*
    item-mix state machine (step Sub_rtn3): 0 moves the second cursor and
    takes the Check_item_mix result as the next step; 4..10 apply that
    combination (new item, stacking, reloading or swapping counts) and 11
    asks for confirmation before step 4; 1 slides the cursor and 2 closes
    the gaps left in the item list; 3 shows message 2 and returns to the item
    list. steps 5 and 6 go to 3 only when the slot being filled is an id below
    0x14 already at Item_max, or item 0x0F at 255
 */
VOID St_com_mix(VOID);

/*
    item-inspect state machine: loads the item's picture from ITPS_ITP, slides
    the frame and message in and shows the description (message item id +
    0x10). when the message closes, sets the Item_c_flg bit numbered by the
    item's Item_attribute and slides back out. draws the picture and frame
    every call
 */
VOID St_com_inspect(VOID);

/*
    file page of the top-level menu (step Sub_rtn1): loads its models and
    image, then left/right turns among the three books, confirm enters a book
    (tested on its slot 0 only), up/down picks a file and confirm opens it;
    left/right turns the open document's pages. cancel backs out one level,
    from the book level to the top menu. runs the slide animations between
    these stages and draws the frame every call
 */
VOID St_menu0_file(VOID);

/*
    task that reads an image of the selected document from FILES_TIM into
    St_load_buf, then exits: the document's first entry when Fread_char is 0,
    else the entry of page F_page_no
 */
VOID file_moji_load(VOID);

/*
    moves F_sel_file to the next (type != 0: previous) non-empty file-tag
    slot of the current book, wrapping; does nothing if the book is empty
 */
VOID move_file_tag(register ULONG type);

/*
    map page of the top-level menu: loads the map for the current stage and
    room, then lets the pad browse connected floors before returning
 */
VOID St_menu0_map(VOID);

/*
    builds the map sprite pool for page St.Map_no, two sprites (one per
    buffer) for each of: the player marker, the two floor-change arrows, the
    two corner sprites and every room. then builds the door markers
 */
VOID St_init_disp_map(VOID);

/*
    draws the map page: the player marker (only on the player's page), the
    floor-change arrows (pages 2 and up, when the linked page's Map_o_flg bit
    is set), the corner sprites, the rooms that map flags make visible,
    coloured by their state, and, unless STAT_SPECIAL_RUN, the door markers
 */
VOID St_disp_map(VOID);

/*
    map page number of room "room" in stage "stage"; some rooms also depend
    on the player's floor, scenario and story flags, the previous room
    (Room_no_old) or bk_cut. stages above 6 return 0
 */
ULONG Check_map_no(register ULONG stage, register ULONG room);

/*
    room index (into the page's MAP_DATA table) of room number "room" within
    map page "map_no"; a page without a case of its own returns 0
 */
ULONG Check_room_no(register ULONG map_no, register ULONG room);

/*
    input state of the direct map screen (St_main03): pulses the blink timer
    and moves between linked floors with up and down, loading the new page's
    image in the next call; cancel or the status key sets Sub_rtn0 0 to fade
    out
 */
VOID St_menu1_map(VOID);

/*
    one-time entry into the direct map screen: loads the image of the
    player's map page, builds its sprite pool, fades in while drawing it and
    plays a sound
 */
VOID St_init03(VOID);

/*
    per-frame dispatch for the direct map screen (fade out, fade wait or
    St_menu1_map), then draws the map (only while Sub_rtn1 is 0) and the wall
 */
VOID St_main03(VOID);

/*
    one-time entry into the map-rooms page: picks the map page from St.dm00,
    loads its image, builds the sprite pool, fades in while drawing it and
    plays a sound
 */
VOID St_init_map_rooms(VOID);

/*
    per-frame dispatch for the map-rooms page, then draws the room map and
    its wall
 */
VOID St_main_map_rooms(VOID);

/*
    input state of the map-rooms page: cancel or the status key plays a sound
    and sets Sub_rtn0 0 to fade out
 */
VOID St_map_cancel(VOID);

/*
    builds two 8 x 8 sprites in St_sprt_a for each of map_down_floor's 14
    door records, last record first, and sets up the draw mode St.Dmode[19]
 */
VOID St_init_map_floor(VOID);

/*
    adds the door markers of page St.Map_no to the current frame's OT, then
    the draw mode St.Dmode[19]. a marker needs the page's Map_i_flg bit set,
    its Key_flg bit clear and a Flag byte that allows the scenario; all are
    dimmed or lit by blink_sw0
 */
VOID St_disp_map_floor(VOID);

/*
    pulses the blink timer (playing a sound as each falling ramp ends), then
    draws the map-rooms page: the corner sprites, the visible rooms of page
    St.Map_no with the room St_room_tbl[St.dm00] flashing, and, unless
    STAT_SPECIAL_RUN, the door markers
 */
VOID St_disp_map_rooms(VOID);

#endif // ST_SUB00_H
