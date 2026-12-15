/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\SELECT.H
 */

#ifndef SELECT_H
#define SELECT_H

#include "TYPES.H"

#include "EM_SUB.H"
#include "JOINT.H"

#define PROJ_SELECT             300        // SetGeomScreen distance of the character select models

#define SELECT_FLG_ROTATING     (1U << 0)  // SELECT.Flg: models are turning to the new selection; pad input is blocked until Select_pl_rot clears it
#define SELECT_FLG_LOCK_CURSOR0 (1U << 1)  // cursor 1 cannot move left to 0 and arrow slot 8 is hidden there; set with model 0 hidden
#define SELECT_FLG_LOCK_CURSOR3 (1U << 2)  // cursor 3 cannot be entered (left from 0, right from 2) and its arrow is hidden; set with model 3 hidden

#define SELECT_MV_PLAY                  1          // Routine_2 of a select model: play the current motion, then idle
#define SELECT_MV_IDLE                  2          // idle loop
#define SELECT_MV_DECIDE                3          // selected motion playing
#define SELECT_MV_DECIDED               4          // selected motion finished

typedef struct SELECT_LIGHT
{
    LONG Wait;      // state, index into Select_light_proc_tbl
    UCHAR On;       // multiplier of the light direction
    UCHAR R;        // light colour red
    UCHAR G;        // light colour green
    UCHAR B;        // light colour blue
    SHORT X;        // light position x
    SHORT Y;        // light position y
    SHORT Z;        // light position z
    USHORT Range;   // falloff radius
} SELECT_LIGHT;

typedef struct S_MOJI_TBL
{
    SHORT X;    // screen x
    SHORT Y;    // screen y
    SHORT W;    // width
    SHORT H;    // height
    UCHAR U;    // texture u
    UCHAR V;    // texture v
    UCHAR Abr;  // semi-transparency on/off, passed to SetSemiTrans
    UCHAR Tp;   // blend mode (abr argument of GetTPage)
} S_MOJI_TBL;

typedef struct SELECT_EM_SET
{
    LONG Pos_x;      // start x
    LONG Pos_y;      // start y
    LONG Pos_z;      // start z
    SHORT Cdir_x;    // start direction x
    SHORT Cdir_y;    // start direction y
    SHORT Cdir_z;    // start direction z
    UCHAR Id;        // character id (PLD_*)
    UCHAR Pad13;     // padding
} SELECT_EM_SET;

typedef struct SELECT_NAME_UV
{
    SHORT W;   // width
    SHORT H;   // height
    UCHAR U;   // texture u
    UCHAR V;   // texture v
} SELECT_NAME_UV;

typedef struct SELECT_XY
{
    SHORT X;   // x
    SHORT Y;   // y
} SELECT_XY;

#define MojiXY(p)   (*(ULONG*)&(p)->x)  // SELECT_MOJI_REC x and y as one word
#define MojiWH(p)   (*(ULONG*)&(p)->w)  // w and h
#define MojiUV(p)   (*(ULONG*)&(p)->u)  // u, v and clut

typedef struct SELECT_MOJI_REC
{
    SHORT x;      // screen x
    SHORT y;      // screen y
    SHORT w;      // width
    SHORT h;      // height
    UCHAR u;      // texture u
    UCHAR v;      // texture v
    USHORT clut;  // texture CLUT id
    UCHAR Ot;     // ordering table slot
    UCHAR R;      // added to the SPRT code byte 0x64 (the templates hold 2, semi-transparent)
    UCHAR G;      // grey level, used for r0, g0 and b0
    UCHAR Vis;    // nonzero: the record is drawn
} SELECT_MOJI_REC;

typedef struct SELECT_MOJI
{
    UCHAR Col;                   // next column, 0..19
    UCHAR Row;                   // next row
    UCHAR Pad002;                // padding
    UCHAR Blink;                 // cursor blink timer
    UCHAR Text[140];             // 20 x 7 characters, 0x20 = blank
    UCHAR Attr[140];             // colour number stored with each character; never read
    UCHAR Wait;                  // per-character delay counter
    UCHAR Color;                 // current colour number ('|' code)
    UCHAR Pad11e[2];             // padding
    UCHAR* pStr;                 // string being printed
    UCHAR* pCur;                 // read position in pStr
    SELECT_MOJI_REC Rec[141];    // glyph records: [0] cursor, [1..140] text characters
} SELECT_MOJI;

typedef struct SELECT_RCUT
{
    LONG Unk;      // zeroed by Select_view_init, not otherwise used
    VECTOR Eye;    // Set_view position
    VECTOR Ref;    // Set_view reference
} SELECT_RCUT;

typedef struct SELECT
{
    UCHAR Main_rtn;           // main state, index into Select_main_proc_tbl
    UCHAR Sub_rtn0;           // cleared by Select_main, otherwise unused
    UCHAR Sub_rtn1;           // message script state, switched on by Select_moji_ctrl
    UCHAR Sub_rtn2;           // cleared by Select_main, otherwise unused
    SPRT2 Prim[30];           // sprite slots (0..17 used: scenery, cursor, names); Sp/Dm indexed by Cbuf_id
    SCHAR Cursor_no;          // selected scenario 0..3
    UCHAR Blink_cnt;          // cursor blink brightness
    UCHAR Blink_dir;          // cursor blink direction
    UCHAR Flg;                // SELECT_FLG_*
    UCHAR* pHeap;             // bump pointer for loaded model data
    SELECT_MOJI* pMoji;       // message window work
    SELECT_LIGHT Light[4];    // per-model light state
} SELECT;

/*
    SELECT.BIN entry point: each frame calls the Select_main_proc_tbl routine for Main_rtn,
    then animates and draws the models and the message window. never returns (Select_exit
    ends the task)
 */
VOID Select_main(VOID);

/*
    state 0: suspend the main task, start the select BGM, load the sound bank, the textures and
    the four player models into the overlay heap, set up sprites, lights and camera, hide and
    lock the models SaveData.Ex_open_level does not allow, start a fade-in and go to state 1
 */
VOID Select_init(VOID);

/*
    set Poly_rgb of every part of a model to 0, so it is drawn black

    pEm         model to hide
 */
VOID Select_pl_hide(ENEMY_WORK* pEm);

/*
    set the eye and reference point of Select_view
 */
VOID Select_view_init(VOID);

/*
    build the SPRT and DR_MODE primitives of sprite slots 0..17, for both draw buffers
 */
VOID Select_sprt_init(VOID);

/*
    read the PLW file Plw_ex_no[Cursor_no] and upload its TIM image (28 x 32 halfwords,
    placed by the model's Tpage) and 16-colour CLUT (row 481 + Clut)

    pEm         model; Tpage and Clut place the upload
    pWork       buffer the file is read into
 */
VOID Select_pl_tim_load(ENEMY_WORK* pEm, ULONG* pWork);

/*
    read model file Pld_ex_no[Cursor_no], map its TIM and TMD, build the parts work over the
    TIM data, set up Ada's vertex blend (Id 14) and load the PLW texture

    pEm         model to fill
    pWork       load address
    Tpage       texture page number of the model
    Clut        CLUT number of the model
    returns     next free address
 */
ULONG* Select_pl_load(ENEMY_WORK* pEm, ULONG* pWork, UCHAR Tpage, UCHAR Clut);

/*
    upload a TIM at texture page G.Ctpage and its CLUT at row 480 + G.Cclut, advancing both,
    then upload a second CLUT from word 0x4088 of the file one row below

    pTim        TIM data
 */
VOID Select_mapping_tim(ULONG* pTim);

/*
    read SELECT_B_TIM into SCRL_BUF and SELECT_W_TIM into the heap base, and upload the
    latter from texture page 26, CLUT 15
 */
VOID Select_bg_load(VOID);

/*
    Claire model setup: set the Atd[0] box, position parts 0xF..0x12, set PARTS_BE_PRESENT and
    PARTS_BE_KEEP_WORKM on them, and parent part 0x13 on part 0xB

    pEm         Claire's model
 */
VOID Select_claire_set(ENEMY_WORK* pEm);

/*
    Ada model setup: set the Atd[0] box and re-parent part 0xF to the root part with its
    Be_flg cleared

    pEm         Ada's model
 */
VOID Select_ada_set(ENEMY_WORK* pEm);

/*
    initialise a model: clear work fields, set the part 8 neck values, apply the Claire or Ada
    setup, place it from Select_pl_init and set its turntable angle

    pEm         model to initialise
    No          model index 0..3; stored in Routine_0
 */
VOID Select_pl_set(ENEMY_WORK* pEm, ULONG No);

/*
    state 2: while the models are not rotating, confirm or START goes to state 3, and left or
    right moves the cursor, wrapping around within the lock flags. then runs Select_pl_rot
    (not on the confirming frame)
 */
VOID Select_cursor_move(VOID);

/*
    state 3: start the chosen model's confirm motion and a fade, run frames until
    Fade_status(0) is nonzero, then start a second fade and go to state 4
 */
VOID Select_decide(VOID);

/*
    queue background slots 0..7, 10 and 11, in states 0..2 the blinking cursor arrows (slots 8
    and 9, not while rotating), and the name label
 */
VOID Select_sprt_disp(VOID);

/*
    queue the up to six name-label sprites of the current scenario

    pSel        select work (Select_wk)
 */
VOID Select_name_disp(SELECT* pSel);

/*
    state 5: start a BGM fade and at once reset sound with Snd_sys_init2, store the chosen
    character id in G.Player.Id, reset the background mode, signal the main task and end this
    task
 */
VOID Select_exit(VOID);

/*
    light and sort the GT3 and GT4 polygons of Ada's root part, the vertex-blended mesh

    pEm         Ada's model
 */
VOID Select_ada_disp(ENEMY_WORK* pEm);

/*
    compose the matrices of Ada's parts 0, 1, 2, 5, 9 and 12, run her five vertex-blend groups
    (MulJh) and draw the result with Select_ada_disp

    pEm         Ada's model
 */
VOID Select_ada_sort(ENEMY_WORK* pEm);

/*
    run the character's extra per-frame part step: Op_PartsSort05 for Claire (Id 1),
    Select_ada_sort for Ada (Id 14)

    pEm         model
 */
VOID Select_pl_sort(ENEMY_WORK* pEm);

/*
    run the light state routine of the model, move its light beside the model, recompute it
    and load its light and colour matrices

    pEm         model; Routine_0 is its light index
 */
VOID Select_light_ctrl(ENEMY_WORK* pEm);

/*
    light state 0 (off): go to state 1 when the cursor is on this model

    pEm         model
    pLight      the light's Wait (state) word
 */
VOID Select_light_wait(ENEMY_WORK* pEm, ULONG* pLight);

/*
    light state 1: brighten by 0x14 per frame while selected, going to state 2 once R is 0xDD
    or more, or to state 3 when deselected

    pEm         model
    pLt         the model's light
 */
VOID Select_light_up(ENEMY_WORK* pEm, SELECT_LIGHT* pLt);

/*
    light state 2 (fully on): go to state 3 when the model is deselected

    pEm         model
    pLight      the light's Wait (state) word
 */
VOID Select_light_on(ENEMY_WORK* pEm, ULONG* pLight);

/*
    light state 3: dim by 0x14 per frame, going to state 0 once R is 0, or back to state 1
    when selected again

    pEm         model
    pLt         the model's light
 */
VOID Select_light_down(ENEMY_WORK* pEm, SELECT_LIGHT* pLt);

/*
    initialise a model's light: off, black, On 1, Range 8000, placed beside the model's
    starting position

    pEm         model; Routine_0 is its light index
 */
VOID Select_light_init(ENEMY_WORK* pEm);

/*
    compute the light direction towards pPos and scale the light colour down with horizontal
    distance, store both with Select_light_set and set the back colour to 64 grey

    pPos        model position (x, y, z)
    pEm         model; Routine_0 is its light index
 */
VOID Select_light_calc(LONG* pPos, ENEMY_WORK* pEm);

/*
    write the normalised direction (times -On) into row 0 of the direction matrix of light No
    and the colour (times 16) into column 0 of its colour matrix

    No          light index 0..3
    pVec        direction from the light to the model
    pCol        colour R, G, B
 */
VOID Select_light_set(ULONG No, VECTOR* pVec, UCHAR* pCol);

/*
    build the model's root rotation, set the select camera and projection and draw its present
    parts with ko_joint_trans2

    pEm         model
    pParts      first part of the model
    Be_flg      not used
    pPos        not used
 */
VOID Select_pl_trans(ENEMY_WORK* pEm, PARTS_W* pParts, ULONG Be_flg, LONG* pPos);

/*
    for each of the four models update the light, copy its parts pointer and matrix into
    G.Player, run Select_pl_sort and draw it; then queue the sprites
 */
VOID Select_pl_main(VOID);

/*
    advance each model's motion state (Routine_2) with JointMove for one frame
 */
VOID Select_pl_move(VOID);

/*
    state 1: once Fade_status(0) is nonzero, reset the fade and go to state 2
 */
VOID Select_fade_in(VOID);

/*
    state 4: once Fade_status(0) is nonzero, hold fade channel 0 at level 0x7FFF over the whole
    screen and go to state 5
 */
VOID Select_fade_out(VOID);

/*
    set every model's target turntable angle (L_spl) and facing (Fpos_y) for the new cursor
    position, restart the message text and set SELECT_FLG_ROTATING
 */
VOID Select_pl_dir_set(VOID);

/*
    one frame of rotation: move each model's turntable angle L_pl by 0x40 towards L_spl,
    updating its x/z on a radius of 2250, and turn Cdir_y towards Fpos_y. clears
    SELECT_FLG_ROTATING when a model is at its turntable target
 */
VOID Select_pl_rot(VOID);

/*
    copy one 16-byte record template into a message-window record, adding the CLUT of VRAM
    (0, 495) to its clut field

    pDst        destination record
    pSrc        template record
 */
VOID Select_moji_set(ULONG* pDst, ULONG* pSrc);

/*
    build and queue eight DR_MODE packets (tpage 0x9A) in G.Ot1 slots 0..7. they lie
    sizeof(SELECT_MOJI) past the message work (stride 0x60 per draw buffer, 0xC per packet)
    and are filled from the last one down
 */
VOID Select_moji_dm_set(VOID);

/*
    clear the message window and copy the record templates into its 141 records
 */
VOID Select_moji_init(VOID);

/*
    type a string into the message window, one printable character every Wait calls. ']'
    starts a new line, '[ddd' sets a pause of ddd calls, '|d' sets the colour number

    Wait        calls per printed character; 0 = the whole string at once
    pStr        string to print
    pEnd        end flag; set to 1 on the call that reaches the end; nothing is done while it is set
    returns     1 on the call that reaches the end, else 0
 */
ULONG Select_moji_print(LONG Wait, UCHAR* pStr, ULONG* pEnd);

/*
    per-frame message script: clear the window, type the current scenario's Select_str lines
    in turn (six for cursors 0 and 3), and draw the window
 */
VOID Select_moji_ctrl(VOID);

/*
    fill the text buffer with spaces, clear Attr and reset colour, row and column
 */
VOID Select_moji_clear(VOID);

/*
    update the glyph records of the non-space characters and the blinking cursor record

    Disp        nonzero = make the records visible
 */
VOID Select_moji_update(LONG Disp);

/*
    queue the visible ones among the first Num message records as SPRTs, then call
    Select_moji_dm_set. the SPRT packets lie behind the DR_MODE packets of the message work,
    0xB04 bytes per draw buffer

    Num         number of records considered
 */
VOID Select_moji_trans(LONG Num);

#endif      // SELECT_H
