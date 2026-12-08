/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\ST_SUB02.H
 */

#ifndef ST_SUB02_H
#define ST_SUB02_H

#include "DEF\TYPES.H"

extern SHORT yy;              // height of the item picture quad, shrunk during the pickup animation (xx is the width)
extern SHORT xx;              // width of the item picture quad (yy is the height)
extern SHORT f_x;             // item picture quad X offset from Frame_pos_x
extern SHORT f_y;             // item picture quad Y offset from Frame_pos_y
extern UCHAR timer;           // frame counter for the item pickup animation

/*
    item get / file view entry point, for id = G.Get_item_id

    id < ITEM_FILE_TOP: load the item picture, build the item-get screen and wait for
    the fade in
    id >= ITEM_FILE_TOP: add file (id - ITEM_FILE_TOP) to the file list with St_file_set, load
    its document screen, wait for the fade in and play a sound
 */
VOID St_init02(VOID);

/*
    item get / file view screen, one frame: run the proc for Sub_rtn0 (fade out,
    fade wait, check, item, file), then, unless File_flg is set, redraw the item
    picture and status panels
 */
VOID St_main02(VOID);

/*
    check page: decides what the pickup does

    item 0x52 (0x4E on DISC2) goes to item page step 0x13 with no message; a
    stackable item (ids 0x14..0x1F) already held in a slot with room for the
    whole picked-up count (held + count <= Item_max) is marked to merge into
    that slot, even with no free slot; otherwise Search_item(1) and
    Check_item_space pick the message and item page step. the item page is
    entered in every case
 */
VOID St_get_check(VOID);

/*
    item page: after a yes answer (or the step 0x13 delay for item 0x52, 0x4E
    on DISC2), animates the item picture into its slot, then adds the item to
    the inventory, clears the AOT id, sets Get_id and the pickup's Item_flg
    (Item_flg2 when Stage_no >= 4) bit, hides its object model and, when its
    effect byte has bit 7 set, calls Esp_kill. after the closing message, or
    when nothing is taken, it leaves the screen
 */
VOID St_get_item(VOID);

/*
    draws the open document: its two page-image sprites, the next-page arrow (or
    the end mark on the last page, both only while Sub_rtn1 < 2) and the
    previous-page arrow (Sub_rtn1 0, past page 0). uses the sprite pool
    ST_POOL_1 that St_init_disp_file fills
 */
VOID St_disp_file2(VOID);

/*
    file view page: handles page-turn input and the scroll animation between
    document pages, then draws with St_disp_file2. step 6 instead waits for
    the closing message, records the pickup (AOT id, Get_id, item flag, object
    model, Esp_kill) and leaves the screen
 */
VOID St_get_file(VOID);

#endif // ST_SUB02_H
