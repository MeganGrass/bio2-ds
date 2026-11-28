/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\ST_SUB04.H
 */

#ifndef ST_SUB04_H
#define ST_SUB04_H

#include "DEF\TYPES.H"
#include "GAME.H"

typedef union
{
    POLY_FT4 ft4[2];    // itp display: two item polygons
    SPRT sp[4];         // file select display: 2 x 2 sprites
} ST_POOL_C000;

extern ECG_POINT Ecg_normal_tbl[80];       // normal ECG trace waveform
extern ECG_POINT Ecg_caution0_tbl[80];     // caution ECG trace waveform, variant 0
extern ECG_POINT Ecg_caution1_tbl[80];     // caution ECG trace waveform, variant 1
extern ECG_POINT Ecg_danger_tbl[80];       // danger ECG trace waveform
extern ECG_POINT Ecg_poison_tbl[80];       // poison ECG trace waveform
extern UCHAR Ecg_col_tbl[5][6];            // per trace type: r, g, b, then the amount each drops per trailing segment
extern ECG_POINT* Ecg_line_tbl[5];         // ECG trace tables, indexed by trace type

/*
    set up the 160 number sprites: grey tint and an 8 x 9 pixel size
 */
VOID St_init_disp_num(VOID);

/*
    draw the counts of the inventory slots and the equipped item and, on the
    item box screen (St_type 1), of the visible and incoming box rows
 */
VOID St_disp_num(VOID);

/*
    draw "in" as up to three decimal digit sprites without leading zeros, plus
    the suffix glyph in mode bits 16-23 when non-zero, each 7 pixels to the
    right of the last, into ordering table slot 3. pos is x << 16 plus y;
    mode & 0xF picks the CLUT. when "in" is 0xFF or mode bit 4 is set, a fixed
    two-glyph pair is drawn instead; when (mode & 0x7F) is 4, nothing is
    drawn. returns the address of the sprite 8 slots further on
 */
ULONG print_num(SPRT* sp, ULONG in, ULONG pos, ULONG mode);

/*
    set up the cursor 0 sprites, reset its blink and position state and clear
    Mcursol0
 */
VOID St_init_disp_cursol0(VOID);

/*
    draw cursor 0 at item list slot Icursol_main, shaped for item Size "type";
    its brightness pulses while Sub_rtn1 is 0 and is fixed at 0x3C otherwise
 */
VOID St_disp_cursol0(ULONG type);

/*
    set up the cursor 1 sprites, reset its blink and position state and copy
    Mcursol0 into Mcursol1
 */
VOID St_init_disp_cursol1(VOID);

/*
    draw cursor 1 at item list slot Icursol_sub, shaped for item Size "type",
    and pulse its brightness
 */
VOID St_disp_cursol1(ULONG type);

/*
    set up the face and sub-face sprites, picking the texture by player id
 */
VOID St_init_disp_face(VOID);

/*
    draw the face panel sprites, and the sub-face sprites when St_type is 0 and
    STAT_SUB_PLAYER is set
 */
VOID St_disp_face(VOID);

/*
    set up the message box sprites and its translucent background polygons,
    and reset the box position
 */
VOID St_init_disp_message(VOID);

/*
    draw the message box sprites and background polygons at the current position
 */
VOID St_disp_message(VOID);

/*
    set up the status frame sprites and background polygons and reset the frame
    position; type 0 sets up the short frame's 6 sprites, else all 17 for the
    tall one
 */
VOID St_init_disp_frame(ULONG type);

/*
    draw the status frame sprites at the current position; the background
    polygon is added only for the short frame (type 0)
 */
VOID St_disp_frame(ULONG type);

/*
    set up the menu 0 sprites and reset its position and cursor state
 */
VOID St_init_disp_menu0(VOID);

/*
    draw the top menu sprites. of its four entries only Mcursol0's is lit
    (reddish once Sub_rtn0 >= 3); all are dimmed when St_type is not 0
 */
VOID St_disp_menu0(VOID);

/*
    set up the item command menu sprites (four command entries plus four
    others, five when wtype is non-zero), then reset its position and set
    Mcursol1 to 3. ctype bits 0 and 1 pick the textures of entries 3 and 0
 */
VOID St_init_disp_menu1(ULONG ctype, ULONG wtype);

/*
    draw the item command menu, darkening the Mcursol1 entry; wtype as passed
    to St_init_disp_menu1
 */
VOID St_disp_menu1(ULONG wtype);

/*
    set up the item-list sprites and reset its position
 */
VOID St_init_disp_itemlist(VOID);

/*
    draw the item-list frame and background sprites, sized by the save data's
    max item count
 */
VOID St_disp_itemlist(VOID);

/*
    set up the equip sprites
 */
VOID St_init_disp_equip(VOID);

/*
    draw the equipped item's frame and icon sprites
 */
VOID St_disp_equip(VOID);

/*
    set up the 70 wall sprites: two interleaved sets of 35, each a grey-tinted
    48 x 48 cell
 */
VOID St_init_disp_wall(VOID);

/*
    draw the 7 x 5 wall sprite grid for the current buffer
 */
VOID St_disp_wall(VOID);

/*
    set up the ECG sprites and trace lines, set the status panel position and
    reset the ECG and recovery state
 */
VOID St_init_disp_ECG(VOID);

/*
    draw the ECG panel for condition "type" (Check_pl_life): the animation
    chosen by Recover_type (0 the condition's waveform, 1 heal sweep, 2 poison
    cure sweep, 3 heal and poison cure sweep; a finished sweep returns to 0),
    then the condition label and the panel frame
 */
VOID St_disp_ECG(ULONG type);

/*
    set up the item picture sprites. when type is non-zero, also set up the
    picture quads and the sprites at St_itemget_sprt and reset the pickup
    animation state (f_x, f_y, xx, yy, timer)
 */
VOID St_init_disp_itp(ULONG type);

/*
    draw the item picture sprite in the frame (x offset 16 when type is
    non-zero, else 50). when type is non-zero and Sub_rtn1 is 2, also draw the
    moving picture quad at (f_x, f_y), sized xx by yy
 */
VOID St_disp_itp(ULONG type);

/*
    set up the file-select page-arrow sprites
 */
VOID St_init_disp_filesel(VOID);

/*
    draw the file-select page-arrow sprites
 */
VOID St_disp_filesel(VOID);

/*
    set up the open document's two page-image sprites (sized by the file's
    Back_h) and two page-arrow sprites, and reset the page position
 */
VOID St_init_disp_file(VOID);

/*
    draw the open document's two page-image sprites, the next-page arrow or,
    on the last page, the end mark (only while Sub_rtn1 is 13 or 14) and the
    previous-page arrow (Sub_rtn1 13, past page 0)
 */
VOID St_disp_file(VOID);

/*
    set the file-select view and draw the three book models and, for each
    occupied file slot, its slot model; the selected slot gets its own CLUT
 */
VOID ST_Om_trans(VOID);

/*
    position, light and sort one file-select model into the display list.
    type 0: book "no", placed on a ring that turns with the book selection and
    animated by Sub_rtn1 and Goffset_add; else file slot "no", placed in a
    vertical row
 */
VOID model_disp(MODEL_WORK* pOm, ULONG type, ULONG no);

#endif // ST_SUB04_H
