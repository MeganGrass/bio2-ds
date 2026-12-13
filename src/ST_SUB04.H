/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\ST_SUB04.H
 */

#ifndef ST_SUB04_H
#define ST_SUB04_H

#include "TYPES.H"

#include "MD_SUB.H"
#include "STATUS.H"

#define FILE_BOOK_CENTER_X  114                         // screen x of the file-book models' projection centre
#define FILE_BOOK_CENTER_Y  70                          // its y, below St.Frame_pos_y

#define Item(id)    (Item_data_tbl[(id)])   // Item_data_tbl row of item id
#define Memo(no)    (File_data[(no)])       // File_data row of file number no
#define Map(no)     (Map_info[(no)])        // Map_info row of map page no

typedef union
{
    POLY_FT4 ft4[2];    // itp display: one item polygon per draw buffer
    SPRT sp[4];         // file select display: 2 arrows x 2 draw buffers
} ST_POOL_C000;

extern ITEM_DATA Item_data_tbl[101];
extern FILE_DATA File_data[25];
extern MAP_STAGE_INFO Map_info[20];

/*
    sets up the 160 number sprites (8 x 9 pixels)
 */
VOID St_init_disp_num(VOID);

/*
    draws the counts of the inventory slots and the equipped item and, on the item box
    screen (ST_TYPE_ITEM_BOX), of the visible and incoming box rows
 */
VOID St_disp_num(VOID);

/*
    draws a count as up to three decimal digit sprites without leading zeros, plus a suffix
    glyph, each 7 pixels right of the last, into ordering table slot 3

    sp        first of the 8 sprite slots to use
    in        value to draw, 0..254; 255 draws a fixed two-glyph pair instead
    pos       (x << 16) + y of the first glyph
    mode      bits 0-3 CLUT row; bits 16-23 suffix glyph (0 = none); bit 4 set draws the
              two-glyph pair like in = 255; (mode & 0x7F) == 4 draws nothing
    returns   address of the sprite 8 slots after sp
 */
ULONG print_num(SPRT* sp, ULONG in, ULONG pos, ULONG mode);

/*
    sets up the cursor 0 sprites, resets its blink and position state and clears Mcursol0
 */
VOID St_init_disp_cursol0(VOID);

/*
    draws cursor 0 at item list slot Icursol_main; its brightness pulses while Sub_rtn1 is
    ITEM_STEP_LIST (BOX_STEP_LIST) and is fixed at 0x3C otherwise

    type      Size of the item in the slot (0..2), selects the cursor shape
 */
VOID St_disp_cursol0(ULONG type);

/*
    sets up the cursor 1 sprites, resets its blink and position state and copies Mcursol0
    into Mcursol1
 */
VOID St_init_disp_cursol1(VOID);

/*
    draws cursor 1 at item list slot Icursol_sub and pulses its brightness

    type      Size of the item in the slot (0..2), selects the cursor shape
 */
VOID St_disp_cursol1(ULONG type);

/*
    sets up the face and sub-face sprites; the face texture depends on G.Player.Id
 */
VOID St_init_disp_face(VOID);

/*
    draws the face panel sprites, and the sub-face sprites when St_type is ST_TYPE_MAIN and
    STAT_SUB_PLAYER is set
 */
VOID St_disp_face(VOID);

/*
    sets up the message box sprites and its translucent background polygons and resets the
    box position
 */
VOID St_init_disp_message(VOID);

/*
    draws the message box sprites and background polygons at the current position
 */
VOID St_disp_message(VOID);

/*
    sets up the status frame sprites and background polygons and resets the frame position

    type      0 = short frame (6 sprites), else tall frame (17 sprites)
 */
VOID St_init_disp_frame(ULONG type);

/*
    draws the status frame sprites at the current position

    type      0 = short frame, which also gets its background polygon; else tall frame
 */
VOID St_disp_frame(ULONG type);

/*
    sets up the menu 0 sprites, resets its position and sets Mcursol0 to 2
 */
VOID St_init_disp_menu0(VOID);

/*
    draws the top menu sprites. Of its four entries only Mcursol0's is lit (reddish once
    Sub_rtn0 >= ST_MENU_ITEM); all are dimmed when St_type is not ST_TYPE_MAIN
 */
VOID St_disp_menu0(VOID);

/*
    sets up the item command menu sprites (entries 0-3 are the commands, entries 4-7 the
    other sprites), resets its position and sets Mcursol1 to ITEM_CMD_USE

    ctype     bit 0 picks the texture of entry 3, bit 1 that of entry 0
    wtype     non-zero adds a ninth entry (8)
 */
VOID St_init_disp_menu1(ULONG ctype, ULONG wtype);

/*
    draws the item command menu, darkening the Mcursol1 entry

    wtype     as passed to St_init_disp_menu1
 */
VOID St_disp_menu1(ULONG wtype);

/*
    sets up the item list sprites and resets its position
 */
VOID St_init_disp_itemlist(VOID);

/*
    draws the item list frame and background sprites, sized by the save data's Max_item_num
 */
VOID St_disp_itemlist(VOID);

/*
    sets up the equip sprites
 */
VOID St_init_disp_equip(VOID);

/*
    draws the equipped item's frame and icon sprites
 */
VOID St_disp_equip(VOID);

/*
    sets up the 70 wall sprites (35 per draw buffer), each a 48 x 48 cell
 */
VOID St_init_disp_wall(VOID);

/*
    draws the 7 x 5 wall sprite grid for the current buffer
 */
VOID St_disp_wall(VOID);

/*
    sets up the ECG sprites and trace lines, sets the status panel position and resets the
    ECG and recovery state
 */
VOID St_init_disp_ECG(VOID);

/*
    draws the ECG panel: the animation chosen by Recover_type (ECG_ANIM_TRACE the waveform
    of the condition, ECG_ANIM_HEAL heal sweep, ECG_ANIM_CURE poison cure sweep,
    ECG_ANIM_HEAL_CURE both; a finished sweep returns to ECG_ANIM_TRACE), then the condition
    label and the panel frame

    type      player condition, PL_COND_*
 */
VOID St_disp_ECG(ULONG type);

/*
    sets up the item picture sprites

    type      non-zero also sets up the picture polygons and the sprites at ST_ITEMGET_SPRT
              and resets the pickup animation state (f_x, f_y, xx, yy, timer)
 */
VOID St_init_disp_itp(ULONG type);

/*
    draws the item picture sprite in the frame

    type      0 = at x offset 50; non-zero = at x offset 16, and while Sub_rtn1 is
              GET_STEP_MOVE also the moving picture polygon at offset (f_x, f_y) from the
              frame position, sized xx by yy
 */
VOID St_disp_itp(ULONG type);

/*
    sets up the file select page arrow sprites
 */
VOID St_init_disp_filesel(VOID);

/*
    draws the file select page arrow sprites; the one for the current FILE_STEP_BOOK_PREV
    or FILE_STEP_BOOK_NEXT step is highlighted
 */
VOID St_disp_filesel(VOID);

/*
    sets up the open document's page image sprites (the part above and the part below the
    split at the file's Back_h) and its two page arrow sprites, and resets the page position
 */
VOID St_init_disp_file(VOID);

/*
    draws the open document's page image sprites, the next-page arrow or, on the last page,
    the end mark (only in FILE_STEP_PAGE and FILE_STEP_PAGE_END) and the previous-page arrow
    (FILE_STEP_PAGE, past page 0)
 */
VOID St_disp_file(VOID);

/*
    sets the file select view, draws the three book models and, for each occupied file slot,
    its slot model; the selected slot gets its own CLUT
 */
VOID ST_Om_trans(VOID);

/*
    positions, lights and sorts one file select model into the display list

    pOm       model to draw
    type      0 = book no, placed on a ring that turns with the book selection and moves with
              Sub_rtn1 and Goffset_add; else file slot no, placed in a vertical row
    no        book number (type 0) or file slot number within the book
 */
VOID model_disp(MODEL_WORK* pOm, ULONG type, ULONG no);

#endif      // ST_SUB04_H
