/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\ST_SUB01.H
 */

#ifndef ST_SUB01_H
#define ST_SUB01_H

#include "TYPES.H"

/*
    one-time entry into the item box screen: loads the item images, builds the box primitives and
    uploads the first box icons; fades in while drawing the box, item list and cursor
 */
VOID St_init01(VOID);

/*
    per-frame handler of the item box screen: sets Exit_flg to 1 and runs the Sub_rtn0 step (fade
    out, fade wait, St_select_menu_m or St_select_item_m), then draws the item box, item list,
    counts, equipped item and message
 */
VOID St_main01(VOID);

/*
    state with the cursor on the button above the item list: down moves into the list at slot 1;
    confirm or cancel sets Sub_rtn0 to ST_FADE_SET to leave the screen
 */
VOID St_select_menu_m(VOID);

/*
    item list and box selection (Sub_rtn1, BOX_STEP_*). BOX_STEP_LIST moves the list cursor: confirm
    goes to BOX_STEP_BOX, up from the top row returns to St_select_menu_m, cancel leaves the screen,
    as does the status key (pad 1 START with LOCALE_JA_JP), which skips the fade-out. BOX_STEP_BOX
    scrolls the box (up and down by one, L1 and R1 by five, wrapping at 64 slots); confirm goes to
    BOX_STEP_EXCHANGE, cancel back to BOX_STEP_LIST. BOX_STEP_SCROLL_UP and BOX_STEP_SCROLL_DOWN
    animate a one-slot scroll. BOX_STEP_EXCHANGE calls Exchange_item. BOX_STEP_NO_SPACE waits for
    the message to close. draws the item cursor and, except in BOX_STEP_NO_SPACE, the cursor item's
    name
 */
VOID St_select_item_m(VOID);

/*
    exchanges the item list cursor slot with box slot Ibox_sel + 2. for box ids 20..31 the counts are
    first stacked onto a matching cursor slot (the box keeps any excess over Item_max; if the cursor
    stack is already full the two counts are swapped) or, if the cursor slot is empty, added to a
    matching carried stack with room for all of them; otherwise the entries are swapped, rearranging
    the list for 2-slot items (a 2-slot box item replacing a 1-slot entry goes into slots 0 and 1).
    shows message 8 and sets Sub_rtn1 to BOX_STEP_NO_SPACE when that 2-slot item does not fit
 */
VOID Exchange_item(VOID);

/*
    builds the item box sprite, poly and line primitive templates and sets the item box screen
    position
 */
VOID St_init_itembox(VOID);

/*
    advances the highlight pulse and draws the item box: background bars, frame sprites, scroll
    arrows and marks, the item icon quads and names of the visible rows (plus the incoming icon
    while scrolling), the wrap line and two highlight lines
 */
VOID St_disp_itembox(VOID);

#endif      // ST_SUB01_H
