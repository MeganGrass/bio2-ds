/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\ST_SUB01.H
 */

#ifndef ST_SUB01_H
#define ST_SUB01_H

#include "DEF\TYPES.H"

extern SHORT Move_x;   // pulse value 0..0x3F that colours the item box highlight lines
extern USHORT sw;      // pulse direction of Move_x, non-zero = falling

/*
    one-time entry into the item box screen: load the item images, build the
    box primitives, upload the first box icons and fade in while drawing the
    box, item list and cursor
 */
VOID St_init01(VOID);

/*
    set Exit_flg to 1 and run the current item-box sub-state, then draw the
    item box, item list, counts, equipped item and message box
 */
VOID St_main01(VOID);

/*
    state with the cursor on the button above the item list: down moves into
    the list at slot 1; confirm or cancel sets Sub_rtn0 0 to leave the screen
 */
VOID St_select_menu_m(VOID);

/*
    item-box selection state machine (Sub_rtn1): 0 moves the item list cursor
    (confirm goes to 1, up from the top row returns to St_select_menu_m,
    cancel leaves the screen, as does the status key, which skips the
    fade-out); 1 scrolls the box (up/down by one, L1/R1 by five, wrapping at
    64 slots), confirm goes to 4 and cancel back to 0; 2 and 3 animate a
    one-slot scroll; 4 exchanges the items; 5 waits for the message to close.
    draws the item cursor and, except in 5, the cursor item's name
 */
VOID St_select_item_m(VOID);

/*
    exchange the item list cursor slot with box slot Ibox_sel + 2. for box ids
    20..31 the counts are first stacked onto a matching cursor slot (the box
    keeps any excess over Item_max; if the cursor stack is already full the
    two counts are swapped) or, if the cursor slot is empty, added to a
    matching carried stack with room for all of them; otherwise the entries
    are swapped, rearranging the list for 2-slot items (a 2-slot box item
    replacing a 1-slot entry goes into slots 0 and 1). shows message 8 and
    sets Sub_rtn1 5 when that 2-slot item does not fit
 */
VOID Exchange_item(VOID);

/*
    build the item box sprite, poly and line primitive templates and set
    the item box screen position
 */
VOID St_init_itembox(VOID);

/*
    advance the highlight pulse and draw the item box: background bars, frame
    sprites, scroll arrows and marks, the item icon quads and names of the
    visible rows (plus the incoming icon while scrolling), the wrap line and
    two highlight lines
 */
VOID St_disp_itembox(VOID);

#endif // ST_SUB01_H
