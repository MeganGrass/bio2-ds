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
extern UCHAR Ecg_col_tbl[5][6];            // ECG trace color deltas, indexed by trace type
extern ECG_POINT* Ecg_line_tbl[5];         // ECG trace tables, indexed by trace type

/*
    set up the 160 number sprites: grey tint and an 8 x 9 pixel size
 */
VOID St_init_disp_num(VOID);

/*
    draw the equip-slot, inventory and (sub-player) item-box numbers
 */
VOID St_disp_num(VOID);

/*
    draw a value as up to four decimal digit sprites, each 7 pixels to the right of the last,
    linked into the ordering table at slot 3 of the current buffer; mode bits decide whether
    leading zeros are blanked, mode 4 only skips the sprite slots, and an input of 0xFF draws
    blank characters instead of digits. returns the next free sprite
 */
ULONG print_num(SPRT* sp, ULONG in, ULONG pos, ULONG mode);

/*
    set up the cursor 0 sprites and reset its blink and position state
 */
VOID St_init_disp_cursol0(VOID);

/*
    draw the cursor 0 sprites and advance its blink timer
 */
VOID St_disp_cursol0(ULONG type);

/*
    set up the cursor 1 sprites and reset its blink and position state
 */
VOID St_init_disp_cursol1(VOID);

/*
    draw the cursor 1 sprites and advance its blink timer
 */
VOID St_disp_cursol1(ULONG type);

/*
    set up the face and sub-face sprites, picking the texture by player id
 */
VOID St_init_disp_face(VOID);

/*
    draw the face sprites, and the sub-face sprites when a sub player is active
 */
VOID St_disp_face(VOID);

/*
    set up the message box sprites and its translucent background polygons
 */
VOID St_init_disp_message(VOID);

/*
    draw the message box sprites and background polygons at the current position
 */
VOID St_disp_message(VOID);

/*
    set up the status frame sprites and background polygons; type selects the
    short or tall frame
 */
VOID St_init_disp_frame(ULONG type);

/*
    draw the status frame sprites and background polygon at the current position
 */
VOID St_disp_frame(ULONG type);

/*
    set up the menu 0 sprites and reset its position and cursor state
 */
VOID St_init_disp_menu0(VOID);

/*
    draw the menu 0 icon and cursor-highlight sprites
 */
VOID St_disp_menu0(VOID);

/*
    set up the menu 1 sprites and their cursor-highlight variants; ctype and wtype
    select the icon textures and sprite count
 */
VOID St_init_disp_menu1(ULONG ctype, ULONG wtype);

/*
    draw the menu 1 icon and cursor-highlight sprites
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
    set up the ECG sprites and trace lines, and reset the ECG and recovery state
 */
VOID St_init_disp_ECG(VOID);

/*
    draw the ECG trace selected by Recover_type (normal, heal, cure or poison
    heal) and the heart icon
 */
VOID St_disp_ECG(ULONG type);

/*
    set up the item-get sprites and polygons; type selects whether the item-get
    display is built
 */
VOID St_init_disp_itp(ULONG type);

/*
    draw the item-get icon sprite, and (type != 0) its background polygon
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
    set up the file background, shadow and page-arrow sprites
 */
VOID St_init_disp_file(VOID);

/*
    draw the file background, title and page-arrow sprites for the current file
 */
VOID St_disp_file(VOID);

/*
    position and draw the file-select model, and its inset model, for every
    book and file slot
 */
VOID ST_Om_trans(VOID);

/*
    position, light and sort one file-select model into the display list;
    type selects the open-book or shelved-book placement
 */
VOID model_disp(MODEL_WORK* pOm, ULONG type, ULONG no);

#endif // ST_SUB04_H
