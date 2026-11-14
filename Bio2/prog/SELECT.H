/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\SELECT.H
 */
#ifndef SELECT_H
#define SELECT_H
#include "DEF\TYPES.H"
#if defined(_MSC_VER)
#pragma pack(push, 1)
#endif

// Spot light, 16 bytes. Select_wk.Light[4]
struct tagSELECT_LIGHT
{
    LONG Wait;      // state index into Select_light_proc_tbl
    UCHAR On;       // intensity multiplier
    UCHAR R;        // colour
    UCHAR G;        // colour
    UCHAR B;        // colour
    SHORT X;        // position
    SHORT Y;        // position
    SHORT Z;        // position
    USHORT Range;   // falloff radius
};

// Scenery sprite definition, 12 bytes. Select_sprt_def[12]
struct tagSELECT_SPRT_DEF
{
    SHORT X;    // screen position
    SHORT Y;    // screen position
    SHORT W;    // size
    SHORT H;    // size
    UCHAR U;    // texture coordinate
    UCHAR V;    // texture coordinate
    UCHAR Abr;  // semi-transparency mode
    UCHAR Tp;   // texture page
};

// Scenario placement, 20 bytes. Select_pl_init[4]
struct tagSELECT_PL_INIT
{
    LONG Pos_x;      // starting position
    LONG Pos_y;      // starting position
    LONG Pos_z;      // starting position
    SHORT Cdir_x;    // starting direction
    SHORT Cdir_y;    // starting direction
    SHORT Cdir_z;    // starting direction
    UCHAR Id;        // character id
    UCHAR Pad13;     // padding
};

// Name label glyph, 6 bytes. Select_name_uv[16]
struct tagSELECT_NAME_UV
{
    SHORT W;   // size
    SHORT H;   // size
    UCHAR U;   // texture coordinate
    UCHAR V;   // texture coordinate
};

// Generic x/y pair, 4 bytes
struct tagSELECT_XY
{
    SHORT X;   // position
    SHORT Y;   // position
};

/* Message glyph record, 16 bytes. Rec[0] of SELECT_MOJI is the cursor,
 * Rec[1..140] are the text characters. Word0 = x (low) / y (high),
 * Word1 = w (low) / h (high), Word2 = u (low byte) / v / clut (high half). */
struct tagSELECT_MOJI_REC
{
    ULONG Word0;  // x/y packed
    ULONG Word1;  // w/h packed
    ULONG Word2;  // u/v/clut packed
    UCHAR Ot;     // ordering table slot
    UCHAR R;      // colour
    UCHAR G;      // colour
    UCHAR Vis;    // visible flag
};

// Message window work, 0x9F8 bytes. Pointed to by Select_wk.pMoji
struct tagSELECT_MOJI
{
    UCHAR Col;                  // next column, 0..19
    UCHAR Row;                  // next row
    UCHAR Pad002;                // padding
    UCHAR Blink;                 // cursor blink timer
    UCHAR Text[140];             // 20 x 7 characters, 0x20 = blank
    UCHAR Attr[140];             // colour of each character
    UCHAR Wait;                  // per-character delay counter
    UCHAR Color;                 // current colour ('|' code)
    UCHAR Pad11e[2];             // padding
    UCHAR* pStr;                 // string being printed
    UCHAR* pCur;                 // read position in pStr
    SELECT_MOJI_REC Rec[141];    // glyph records
};

/* Sprite slot, 0x40 bytes: one SPRT and one DR_MODE per draw buffer. Select_wk.Prim[30];
 * accessed as Prim[slot].Sp[Cbuf_id] and Prim[slot].Dr[Cbuf_id]. */
typedef struct tagSELECT_PRIM SELECT_PRIM;
struct tagSELECT_PRIM
{
    SPRT Sp[2];       // one per draw buffer
    DR_MODE Dr[2];    // one per draw buffer
};

/* Camera used by Select_view_init and Select_pl_trans (Set_view arguments), 36 bytes.
 * Eye and Ref are VECTORs; each has a 4-byte pad member. */
typedef struct tagSELECT_VIEW SELECT_VIEW;
struct tagSELECT_VIEW
{
    LONG Unk;      // zeroed by Select_view_init, not otherwise used
    VECTOR Eye;    // Set_view position
    VECTOR Ref;    // Set_view reference
};

// Overlay work block, 0x7D0 bytes
struct tagSELECT_WORK
{
    UCHAR Main_no;            // main state, index into Select_main_proc_tbl
    UCHAR Pad001;             // cleared by Select_main, otherwise unused
    UCHAR Moji_no;            // message script state
    UCHAR Pad003;             // cleared by Select_main, otherwise unused
    SELECT_PRIM Prim[30];     // sprite slots (0..17 used: scenery, cursor, names)
    SCHAR Cursor_no;          // selected scenario 0..3
    UCHAR Blink_cnt;          // cursor blink brightness
    UCHAR Blink_dir;          // cursor blink direction
    UCHAR Flg;                // SELECT_FLG_* (rotating/cursor-lock bits)
    UCHAR* pHeap;             // bump pointer for loaded model data
    SELECT_MOJI* pMoji;       // message window work
    SELECT_LIGHT Light[4];    // per-model light state
};

// tagSELECT_WORK.Flg bits
#define SELECT_FLG_ROTATING     (1U << 0)  // set while a cursor move is turning the models to face the new selection; blocks pad input in Select_cursor_move until Select_pl_rot clears it
#define SELECT_FLG_LOCK_CURSOR0 (1U << 1)  // blocks the cursor reaching slot 0 (and hides its up-arrow); set when Select_init hides model 0
#define SELECT_FLG_LOCK_CURSOR3 (1U << 2)  // blocks the cursor reaching slot 3 (and hides its arrow); set when Select_init hides model 3

/*
    initialises and runs the select screen's state machine
*/
extern VOID Select_main(VOID);

/* sets up the select screen: loads the background and the four player models, builds their
 * ENEMY_WORK blocks and camera, hides any locked models, and starts the fade in */
extern VOID Select_init(VOID);

/*
    zeroes the colour of every part of a model so it draws invisibly
*/
extern VOID Select_pl_hide(ENEMY_WORK* pEm);

/*
    sets the camera eye and reference point used by the select screen
*/
extern VOID Select_view_init(VOID);

/*
    builds the SPRT and DR_MODE primitives for every sprite slot, for both draw buffers
*/
extern VOID Select_sprt_init(VOID);

/*
    loads a model's texture from the CD and maps its name-plate and cursor-lock rectangles into VRAM
*/
extern VOID Select_pl_tim_load(ENEMY_WORK* pEm, ULONG* pWork);

/*
    loads a model's data from the CD, links its parts and joints, and loads its texture
*/
extern ULONG* Select_pl_load(ENEMY_WORK* pEm, ULONG* pWork, UCHAR Tpage, UCHAR Clut);

/*
    maps a TIM image into VRAM at the next free texture page and CLUT row
*/
extern VOID Select_mapping_tim(ULONG* pTim);

/*
    loads the background image and the common model texture from the CD
*/
extern VOID Select_bg_load(VOID);

/*
    sets Claire's attack dimensions and holster-parts placement
*/
extern VOID Select_claire_set(ENEMY_WORK* pEm);

/*
    sets Ada's attack dimensions and gun-parts placement
*/
extern VOID Select_ada_set(ENEMY_WORK* pEm);

/* initialises a model's shared fields, applies its character-specific setup, and places it
 * at its scenario position */
extern VOID Select_pl_set(ENEMY_WORK* pEm, ULONG No);

/*
    moves the scenario cursor with the pad, respecting the lock flags, and confirms a selection
*/
extern VOID Select_cursor_move(VOID);

/*
    starts the model's confirm animation, waits for the screen to fade out, then advances state
*/
extern VOID Select_decide(VOID);

/*
    queues the background sprites, the blinking cursor arrow and the name label for drawing
*/
extern VOID Select_sprt_disp(VOID);

/*
    queues the name-label sprite for the current scenario
*/
extern VOID Select_name_disp(SELECT_WORK* pSel);

/*
    fades the music out, sets the chosen character and leaves the select screen
*/
extern VOID Select_exit(VOID);

/*
    sorts and queues Ada's extra Judgement Hand polygons for drawing
*/
extern VOID Select_ada_disp(ENEMY_WORK* pEm);

/*
    builds Ada's matrices and sorts the Judgement Hand parts before drawing
*/
extern VOID Select_ada_sort(ENEMY_WORK* pEm);

/*
    sorts a model's extra parts for drawing, if its character needs it
*/
extern VOID Select_pl_sort(ENEMY_WORK* pEm);

/*
    runs a model's light fade state machine and rebuilds its light matrices
*/
extern VOID Select_light_ctrl(ENEMY_WORK* pEm);

/*
    turns a light on once its model becomes the selected cursor
*/
extern VOID Select_light_wait(ENEMY_WORK* pEm, ULONG* pLight);

/*
    fades a light in while its model is selected, then starts the fade-out wait
*/
extern VOID Select_light_up(ENEMY_WORK* pEm, SELECT_LIGHT* pLt);

/*
    turns a light off once its model is no longer selected
*/
extern VOID Select_light_on(ENEMY_WORK* pEm, ULONG* pLight);

/*
    fades a light out once its model is deselected
*/
extern VOID Select_light_down(ENEMY_WORK* pEm, SELECT_LIGHT* pLt);

/*
    sets a model's light to its starting colour and position
*/
extern VOID Select_light_init(ENEMY_WORK* pEm);

/*
    computes a model's light direction and colour from its distance to the light
*/
extern VOID Select_light_calc(LONG* pPos, ENEMY_WORK* pEm);

/*
    writes a light's direction and colour into its matrices
*/
extern VOID Select_light_set(ULONG No, VECTOR* pVec, UCHAR* pCol);

/*
    builds a model's rotation matrix and transforms its parts for drawing
*/
extern VOID Select_pl_trans(ENEMY_WORK* pEm, PARTS_W* pParts, ULONG Be_flg, LONG* pPos);

/*
    updates every model's light, matrix, parts and transform for one frame
*/
extern VOID Select_pl_main(VOID);

/*
    advances each model's joint animation state machine for one frame
*/
extern VOID Select_pl_move(VOID);

/*
    advances to cursor control once the opening fade-in finishes
*/
extern VOID Select_fade_in(VOID);

/*
    starts the screen fade-out once the confirm fade finishes
*/
extern VOID Select_fade_out(VOID);

/*
    sets every model's turntable and name-plate targets for the new cursor position and locks input
*/
extern VOID Select_pl_dir_set(VOID);

/*
    eases every model's turntable angle and name-plate position towards its target
*/
extern VOID Select_pl_rot(VOID);

/*
    copies one glyph template into a message-window record
*/
extern VOID Select_moji_set(ULONG* pDst, ULONG* pSrc);

/*
    builds the draw-mode packets for the message window's glyph primitives
*/
extern VOID Select_moji_dm_set(VOID);

/*
    clears the message window and fills its records with the glyph template
*/
extern VOID Select_moji_init(VOID);

/*
    prints one line of text into the message window, one character per call
*/
extern ULONG Select_moji_print(LONG Wait, UCHAR* pStr, ULONG* pEnd);

/*
    prints the current scenario's description one line at a time
*/
extern VOID Select_moji_ctrl(VOID);

/*
    clears the message window's text and attribute buffers
*/
extern VOID Select_moji_clear(VOID);

/*
    rebuilds the message window's glyph records and blinking cursor from its text buffer
*/
extern VOID Select_moji_update(LONG Disp);

/*
    queues the message window's glyph sprites for drawing
*/
extern VOID Select_moji_trans(LONG Num);

extern SELECT_SPRT_DEF Select_sprt_def[12];    // scenery sprite rectangles, 144 bytes
extern SELECT_PL_INIT Select_pl_init[4];    // starting placement per scenario, 80 bytes
extern ULONG Select_moji_tbl[161][4];    // glyph template per character, 2576 bytes
extern UCHAR Select_str[4][7][30];    // 7 message lines per scenario, 840 bytes
extern ULONG Select_dir_L[4][4];    // [cursor][model] target L_spl, 64 bytes
extern SHORT Select_dir_fpos[4][4];    // [cursor][model] target Fpos_y, 32 bytes
extern SELECT_NAME_UV Select_name_uv[16];    // name-label glyph UVs, 96 bytes
extern SELECT_XY Select_sprt_pos[6];    // name label positions, 24 bytes
extern USHORT Select_cur_x[4][2];    // [cursor][slot] cursor arrow x, 16 bytes
extern UCHAR Select_name_idx[4][6];    // name glyph index per scenario, 0xFF = none, 24 bytes
extern USHORT Select_pl_cd[4];    // CD file of each model, 8 bytes
extern USHORT Select_tim_cd[4];    // CD file of each texture, 8 bytes
extern VOID* Select_main_proc_tbl[6];    // main state routines, 24 bytes
extern VOID* Select_light_proc_tbl[4];    // light state routines, 16 bytes
extern ULONG Select_moji_end;    // message print finished flag
extern SELECT_VIEW Select_view;    // camera for Set_view, 36 bytes
extern SELECT_WORK Select_wk;    // overlay work block, 0x7D0 bytes
extern MATRIX Select_light_mtx[4];    // light direction matrix, 128 bytes
extern MATRIX Select_light_col[4];    // light colour matrix, 128 bytes

#if defined(_MSC_VER)
#pragma pack(pop)
#endif

#endif // SELECT_H
