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

#include "TYPES.H"

extern SHORT yy;
extern SHORT xx;
extern SHORT f_x;
extern SHORT f_y;
extern UCHAR timer;

/*
    item get / file view entry point: loads the screen for the picked-up id G.Get_item_id and
    waits for the fade in

    id < ITEM_FILE_TOP    item picture with the item-get screen
    id >= ITEM_FILE_TOP   file (id - ITEM_FILE_TOP): added to the file list with St_file_set,
                          its document screen shown, page sound played
 */
VOID St_init02(VOID);

/*
    item get / file view screen, one frame: runs the proc for Sub_rtn0 (fade out, fade
    wait, check, item, file), then redraws the item picture and status panels unless
    File_flg is set
 */
VOID St_main02(VOID);

/*
    pickup check: chooses the message and the item page step

    item 0x52 (0x4E on DISC2) goes straight to GET_STEP_KEY_WAIT with no message. A stackable
    item (ids 0x14..0x1F) already held with room for the picked-up count (held + count <=
    Item_max) is marked to merge into that slot, even with no free slot. Otherwise
    Search_item(1) and Check_item_space pick the message and step. Always continues with
    St_get_item
 */
VOID St_get_check(VOID);

/*
    item page: after a yes answer (or the GET_STEP_KEY_WAIT delay for item 0x52, 0x4E on
    DISC2) moves the item picture into its slot, adds the item to the inventory, clears the
    AOT id, sets Get_id and the pickup's item flag (Item_flg2 when Stage_no >= 4), hides its
    object model and, when bit 7 of its effect byte is set, calls Esp_kill. Leaves the
    screen after the closing message, or at once when nothing is taken
 */
VOID St_get_item(VOID);

/*
    draws the open document: its two page sprites from ST_POOL_1 (filled by
    St_init_disp_file), the next-page arrow (or the end mark on the last page; both only
    while Sub_rtn1 < GET_FILE_STEP_NEXT_OUT) and the previous-page arrow (GET_FILE_STEP_PAGE,
    past page 0)
 */
VOID St_disp_file2(VOID);

/*
    file view page: handles page-turn input and the page scroll, then draws with
    St_disp_file2. GET_FILE_STEP_CLOSE instead waits for the closing message, records the
    pickup (AOT id, Get_id, item flag, object model, Esp_kill) and leaves the screen
 */
VOID St_get_file(VOID);

#endif      // ST_SUB02_H
