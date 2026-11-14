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

extern SHORT Move_x;   // item box shimmer offset
extern USHORT sw;      // shimmer direction flag

/*
    load the item image set, set up the item box and item work, and fade
    in while running the item box display
*/
VOID St_init01(VOID);

/*
    run the current item-box sub-state, then draw the item box, item list,
    count, equipped item and message line
*/
VOID St_main01(VOID);

/*
    menu step of the item box: advance into the item list on confirm,
    cancel back to the status screen menu
*/
VOID St_select_menu_m(VOID);

/*
    item-box selection state machine: cursor movement, scroll-by-five,
    exchange and message wait states
*/
VOID St_select_item_m(VOID);

/*
    move the item under the cursor to or from the item box, merging into
    a matching stack when possible
*/
VOID Exchange_item(VOID);

/*
    build the item box sprite, poly and line primitive templates and set
    the item box screen position
*/
VOID St_init_itembox(VOID);

/*
    draw the item box background, cursor, scroll arrows, item icons,
    names and highlight bars
*/
VOID St_disp_itembox(VOID);

#endif // ST_SUB01_H
