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

// per-model light with distance falloff, 16 bytes. Select_wk.Light[4]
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
    UCHAR Abr;  // semi-transparency on/off, passed to SetSemiTrans
    UCHAR Tp;   // blend mode (abr argument of GetTPage)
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

/*
    message glyph record, 16 bytes. Rec[0] of SELECT_MOJI is the cursor,
    Rec[1..140] are the text characters. Word0 = x (low) / y (high),
    Word1 = w (low) / h (high), Word2 = u (low byte) / v / clut (high half)
 */
struct tagSELECT_MOJI_REC
{
    ULONG Word0;  // x/y packed
    ULONG Word1;  // w/h packed
    ULONG Word2;  // u/v/clut packed
    UCHAR Ot;     // ordering table slot
    UCHAR R;      // added to the SPRT code byte 0x64 (the templates hold 2, semi-transparent)
    UCHAR G;      // grey level, used for r0, g0 and b0
    UCHAR Vis;    // nonzero: the record is drawn
};

// Message window work, 0x9F8 bytes. Pointed to by Select_wk.pMoji
struct tagSELECT_MOJI
{
    UCHAR Col;                  // next column, 0..19
    UCHAR Row;                  // next row
    UCHAR Pad002;                // padding
    UCHAR Blink;                 // cursor blink timer
    UCHAR Text[140];             // 20 x 7 characters, 0x20 = blank
    UCHAR Attr[140];             // Color value stored with each character; no reader found
    UCHAR Wait;                  // per-character delay counter
    UCHAR Color;                 // current colour number ('|' code)
    UCHAR Pad11e[2];             // padding
    UCHAR* pStr;                 // string being printed
    UCHAR* pCur;                 // read position in pStr
    SELECT_MOJI_REC Rec[141];    // glyph records
};

/*
    camera set by Select_view_init and passed to Set_view by Select_pl_trans,
    36 bytes. Eye and Ref are VECTORs; each has a 4-byte pad member
 */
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
    SPRT2 Prim[30];           // sprite slots (0..17 used: scenery, cursor, names); Sp/Dm indexed by Cbuf_id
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
#define SELECT_FLG_LOCK_CURSOR0 (1U << 1)  // blocks moving left from cursor 1 to 0 and hides arrow slot 8 there; set when Select_init hides model 0
#define SELECT_FLG_LOCK_CURSOR3 (1U << 2)  // blocks moving to cursor 3 (left from 0, right from 2) and hides that arrow; set when Select_init hides model 3

/*
    runs the select screen task: each frame calls the Select_main_proc_tbl
    routine for Main_no, then animates and draws the models and the message
    window. never returns here (Select_exit ends the task)
 */
extern VOID Select_main(VOID);

/*
    state 0: resets sound, starts the select BGM, loads the core sound bank, the
    textures and the four player models into the overlay heap, sets up
    sprites, lights and camera, hides and locks the models that
    SaveData.Dummy[1] does not allow, starts a fade and goes to state 1
 */
extern VOID Select_init(VOID);

/*
    sets Poly_rgb of every part of a model to 0, so it is drawn with zero colour
 */
extern VOID Select_pl_hide(ENEMY_WORK* pEm);

/*
    sets the eye and reference point of Select_view
 */
extern VOID Select_view_init(VOID);

/*
    builds the SPRT and DR_MODE primitives of sprite slots 0..17, for both draw
    buffers
 */
extern VOID Select_sprt_init(VOID);

/*
    reads the PLW file Select_tim_cd[Cursor_no] into pWork and uploads its TIM
    image (0x1C x 0x20 halfwords, placed by the model's Tpage) and 16-colour
    CLUT (row 0x1E1 + Clut)
 */
extern VOID Select_pl_tim_load(ENEMY_WORK* pEm, ULONG* pWork);

/*
    reads model file Select_pl_cd[Cursor_no] into pWork, maps its TIM and TMD,
    builds the parts work over the TIM data, sets up Ada's vertex blend (Id 14)
    and loads the PLW texture. returns the next free address
 */
extern ULONG* Select_pl_load(ENEMY_WORK* pEm, ULONG* pWork, UCHAR Tpage, UCHAR Clut);

/*
    uploads a TIM at texture page G.Ctpage and its CLUT at row 480 + G.Cclut,
    advancing both, then loads a second CLUT from word 0x4088 of the file one
    row below
 */
extern VOID Select_mapping_tim(ULONG* pTim);

/*
    reads SELECT_B_TIM into TIMFile and SELECT_W_TIM into the heap base, and
    uploads the latter from texture page 0x1A, CLUT 0x0F
 */
extern VOID Select_bg_load(VOID);

/*
    Claire model setup: sets the Atd[0] box, positions parts 0xF..0x12 and ORs
    0x41 (present, keep Workm) into their Be_flg, and parents part 0x13 on part
    0xB
 */
extern VOID Select_claire_set(ENEMY_WORK* pEm);

/*
    Ada model setup: sets the Atd[0] box and re-parents part 0xF to the root
    part with its Be_flg cleared
 */
extern VOID Select_ada_set(ENEMY_WORK* pEm);

/*
    initialises model No: clears work fields, sets part 8 neck values, applies
    the Claire or Ada setup, places it from Select_pl_init and sets its
    turntable angle. Routine_0 holds No
 */
extern VOID Select_pl_set(ENEMY_WORK* pEm, ULONG No);

/*
    state 2: while the models are not rotating, confirm or START goes to
    state 3, and left or right (held) moves the cursor with wrap-around within
    the lock flags. then runs Select_pl_rot (not on the confirming frame)
 */
extern VOID Select_cursor_move(VOID);

/*
    state 3: starts the chosen model's confirm motion, starts a fade and runs
    frames until Fade_status(0) is nonzero, then starts a second fade and goes
    to state 4
 */
extern VOID Select_decide(VOID);

/*
    queues background slots 0..7, 10 and 11, in states 0..2 the blinking cursor
    arrows (slots 8 and 9, not while rotating), and the name label
 */
extern VOID Select_sprt_disp(VOID);

/*
    queues the up to six name-label sprites of the current scenario
 */
extern VOID Select_name_disp(SELECT_WORK* pSel);

/*
    state 5: starts a BGM fade and at once resets sound with Snd_sys_init2,
    stores the chosen character id in G.Player.Id, resets the background mode,
    signals task 0 and ends this task
 */
extern VOID Select_exit(VOID);

/*
    lights and sorts the GT3 and GT4 polygons of Ada's root part (the
    vertex-blended mesh, which has Be_flg 0x4000, do not draw)
 */
extern VOID Select_ada_disp(ENEMY_WORK* pEm);

/*
    composes the matrices of Ada's parts 0, 1, 2, 5, 9 and 12, runs her five
    vertex-blend groups (MulJh) and draws the result with Select_ada_disp
 */
extern VOID Select_ada_sort(ENEMY_WORK* pEm);

/*
    runs the character's extra per-frame part step: Op_PartsSort05 for Claire
    (Id 1), Select_ada_sort for Ada (Id 14)
 */
extern VOID Select_pl_sort(ENEMY_WORK* pEm);

/*
    runs the light state routine of model Routine_0, moves its light beside the
    model, recomputes it and loads its light and colour matrices
 */
extern VOID Select_light_ctrl(ENEMY_WORK* pEm);

/*
    light state 0 (off): goes to state 1 when the cursor is on this model
 */
extern VOID Select_light_wait(ENEMY_WORK* pEm, ULONG* pLight);

/*
    light state 1: brightens by 0x14 per frame while selected, going to state 2
    once R is 0xDD or more, or to state 3 when deselected
 */
extern VOID Select_light_up(ENEMY_WORK* pEm, SELECT_LIGHT* pLt);

/*
    light state 2 (fully on): goes to state 3 when the model is deselected
 */
extern VOID Select_light_on(ENEMY_WORK* pEm, ULONG* pLight);

/*
    light state 3: dims by 0x14 per frame, going to state 0 once R is 0, or back
    to state 1 when selected again
 */
extern VOID Select_light_down(ENEMY_WORK* pEm, SELECT_LIGHT* pLt);

/*
    initialises a model's light: off, black, Range 8000, placed beside the
    model's starting position
 */
extern VOID Select_light_init(ENEMY_WORK* pEm);

/*
    computes the light direction towards pPos and scales the light colour down
    with horizontal distance, stores both with Select_light_set and sets the
    back colour to 0x40 grey
 */
extern VOID Select_light_calc(LONG* pPos, ENEMY_WORK* pEm);

/*
    writes the normalised direction (times -On) into row 0 of light No's
    direction matrix and the colour (times 16) into column 0 of its colour
    matrix
 */
extern VOID Select_light_set(ULONG No, VECTOR* pVec, UCHAR* pCol);

/*
    builds the model's root rotation, sets the select camera and projection and
    draws its present parts with ko_joint_trans2. Be_flg and pPos are not used
 */
extern VOID Select_pl_trans(ENEMY_WORK* pEm, PARTS_W* pParts, ULONG Be_flg, LONG* pPos);

/*
    for each of the four models updates the light, copies its parts pointer and
    matrix into G.Player, runs Select_pl_sort and draws it; then queues the
    sprites
 */
extern VOID Select_pl_main(VOID);

/*
    advances each model's motion state (Routine_2) with Joint_move for one frame
 */
extern VOID Select_pl_move(VOID);

/*
    state 1: once Fade_status(0) is nonzero, resets the fade and goes to state 2
 */
extern VOID Select_fade_in(VOID);

/*
    state 4: once Fade_status(0) is nonzero, holds fade channel 0 at level
    0x7FFF over the whole screen and goes to state 5
 */
extern VOID Select_fade_out(VOID);

/*
    sets every model's target turntable angle (L_spl) and facing (Fpos_y) for
    the new cursor position, restarts the message text and sets
    SELECT_FLG_ROTATING
 */
extern VOID Select_pl_dir_set(VOID);

/*
    one frame of rotation: moves each model's turntable angle L_pl by 0x40
    towards L_spl, updating its x/z on a radius of 2250, and turns Cdir_y
    towards Fpos_y. clears SELECT_FLG_ROTATING when a model is at its turntable
    target
 */
extern VOID Select_pl_rot(VOID);

/*
    copies one 16-byte record template into a message-window record, adding the
    CLUT of VRAM (0, 0x1EF) to Word2
 */
extern VOID Select_moji_set(ULONG* pDst, ULONG* pSrc);

/*
    builds and queues eight DR_MODE packets (tpage 0x9A) in G.Ot1 slots 0..7.
    they lie sizeof(SELECT_MOJI) past the message work (stride 0x60 per draw
    buffer, 0xC per packet) and are filled from the last one down
 */
extern VOID Select_moji_dm_set(VOID);

/*
    clears the message window and copies the record templates into its 141
    records
 */
extern VOID Select_moji_init(VOID);

/*
    types pStr into the message window, one printable character every Wait
    calls (the whole string at once when Wait is 0). ']' starts a new line,
    '[ddd' sets a pause of ddd calls, '|d' sets the colour number. returns 1
    and sets *pEnd on the call that reaches the end, else 0; does nothing while
    *pEnd is set
 */
extern ULONG Select_moji_print(LONG Wait, UCHAR* pStr, ULONG* pEnd);

/*
    per-frame message script: clears the window, then types the current
    scenario's Select_str lines in turn (six for cursors 0 and 3), and draws
    the window
 */
extern VOID Select_moji_ctrl(VOID);

/*
    fills the text buffer with spaces, clears Attr and resets colour, row and
    column
 */
extern VOID Select_moji_clear(VOID);

/*
    updates the glyph records of the non-space characters and the blinking cursor
    record; Disp sets their visibility
 */
extern VOID Select_moji_update(LONG Disp);

/*
    queues the visible ones among the first Num message records as SPRTs, then
    calls Select_moji_dm_set

    the glyph packets are SPRTs (5 words each) behind the DR_MODE packets of the
    message work, one buffer per draw buffer. record bytes: R is added to the
    SPRT code byte 0x64, G is copied into r0, g0 and b0
 */
extern VOID Select_moji_trans(LONG Num);

extern SELECT_SPRT_DEF Select_sprt_def[12];    // rectangles of sprite slots 0..11, 144 bytes
extern SELECT_PL_INIT Select_pl_init[4];    // starting placement per scenario, 80 bytes
extern ULONG Select_moji_tbl[161][4];    // initial message record templates, 2576 bytes
extern UCHAR Select_str[4][7][30];    // 7 message strings per scenario, 840 bytes
extern ULONG Select_dir_L[4][4];    // [cursor][model] target L_spl, 64 bytes
extern SHORT Select_dir_fpos[4][4];    // [cursor][model] target Fpos_y (facing, eased into Cdir_y), 32 bytes
extern SELECT_NAME_UV Select_name_uv[16];    // name-label sprite sizes and UVs, 96 bytes
extern SELECT_XY Select_sprt_pos[6];    // name label positions, 24 bytes
extern USHORT Select_cur_x[4][2];    // [cursor][slot] cursor arrow x, 16 bytes
extern UCHAR Select_name_idx[4][6];    // Select_name_uv index per scenario and label slot, 0xFF = none, 24 bytes
extern USHORT Select_pl_cd[4];    // CD file of each model, 8 bytes
extern USHORT Select_tim_cd[4];    // PLW file of each model's texture patch, 8 bytes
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
