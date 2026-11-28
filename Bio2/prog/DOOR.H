/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\DOOR.H
 */

#ifndef DOOR_H
#define DOOR_H

#include <KERNEL.H>
#include <LIBGPU.H>
#include <LIBGTE.H>
#include "DEF\TYPES.H"
#include "MD_SUB.H"
#include "MAIN.H"
#include "EM_SUB.H"
#include "OMA.H"
#include "SCA.H"
#include "SCE0.H"

struct tagMOJIDISP
{
    DR_MODE Moji_mode[2][16];   // text draw mode primitives, double buffered
    SPRT Prim_sprt[2][256];     // 14-dot glyph sprite primitives, double buffered
    SPRT_8 Prim_sprt_8[2][384]; // 8x8 glyph sprite primitives, double buffered (0x1800 bytes per buffer)
    SPRT* pSprt_keep;           // current write position in Prim_sprt
    SPRT_8* pSprt_8_keep;       // current write position in Prim_sprt_8
    UCHAR Moji_buff[768];       // queued text packets (x, y, attribute, string) from Print_main
    UCHAR* pBuff_ptr;           // current write position in Moji_buff
    UCHAR Mess_flg;             // message display state, see MESS_FLG_* below
    UCHAR Mess_r_no0;           // Mess_disp state number
    UCHAR Mess_type;            // nonzero: holding confirm or cancel speeds up the text
    UCHAR Mess_item;            // item id used when the text's item name code carries id 0
    UCHAR Mess_wait;            // reload value for Mess_time between text steps
    SCHAR Mess_time;            // countdown to the next text step or timeout; also times the cursor blink
    UCHAR Mcol_init;            // set from Mcol_next when text resumes; no reader found
    UCHAR Mcol_next;            // operand of the last 0xF9 (color) code
    UCHAR* Mess_top;            // start of the displayed message text
    UCHAR* Mess_end;            // end of the text revealed so far
    UCHAR* Mess_svp;            // position of the last 0xF8 item name code, used to resume after the name
    USHORT Mess_pos_x;          // x where mess_trans stopped; read by Branch_disp
    USHORT Mess_pos_y;          // current text line y
    USHORT Pos_x_def;           // message left x
    USHORT Pos_y_def;           // message top y
    USHORT Mess_attr;           // message draw attribute flags
    SCHAR Timer;                // frames before a branch prompt accepts confirm
    UCHAR dummy0;               // no use found
    ULONG Stop_keep;            // G.Stop_flg saved when the message was set
    ULONG Stop_data;            // bits ORed into G.Stop_flg when the message starts
};

// tagMOJIDISP.Mess_flg bits
#define MESS_FLG_SEL_MASK   0x0F  // low nibble: chosen branch-dialogue option index (a value, not independent flags)
#define MESS_FLG_MORE_TEXT  0x40  // set once the text scan consumes a nonzero code; only then are steps counted
#define MESS_FLG_ACTIVE     0x80  // master flag: message/branch box is active; gates pad input and cutscene behavior in several other files

// no code uses this struct
struct tagKO_TBL
{
    USHORT ko_num;   // entry count
    USHORT ko_t_off; // table offset
};

struct tagSCE_EM_SET_WORK
{
    UCHAR Com;        // scene script opcode
    UCHAR Nop;        // padding byte (no-op)
    SCHAR Em_no;      // signed; the work slot is Em_no + 2
    UCHAR Id;         // enemy id
    USHORT Type;      // enemy type
    UCHAR nFloor;     // floor number
    UCHAR Sound_flg;  // stored as the enemy's Se_type
    UCHAR Model_type; // enemy model type
    UCHAR Em_set_flg; // bit in the enemy flag array that blocks the spawn when set; 0xFF = none
    SHORT Pos_x;      // spawn position x
    SHORT Pos_y;      // spawn position y
    SHORT Pos_z;      // spawn position z
    SHORT Cdir_y;     // spawn direction
    SHORT Motion;     // stored as the enemy's Timer0
    SHORT Ctr_flg;    // stored as the enemy's Timer1
    UCHAR _pad16;     // spawn chance in percent, read by Sce_em_set2
};

// structures

/*
    per-door instance work area (0x14C bytes). 0x010..0x083 is laid out like
    MODEL_WORK and is passed as such to DoorSort / PresetObjectGT3_neo. a slot
    can also be selected as a script work object (WORK_TYPE_DOOR, SCE1.C).
    members without a comment are not accessed by name in DOOR.C
 */
struct tagDOOR_WORK
{
    ULONG Be_flg;         // nonzero: Door_Trans draws this slot; set by Door_model_set
    UCHAR Routine_0;
    UCHAR Routine_1;
    UCHAR Routine_2;
    UCHAR Routine_3;
    UCHAR Id;             // set by Door_model_set
    UCHAR Sc_id;
    UCHAR At_obj_no;
    UCHAR At_sce_no;
    UCHAR Work_no;
    UCHAR At_em_no;
    USHORT At_em_flg;
    ULONG Attribute;      // model attribute word; MODEL_WORK starts here
    ULONG* pTmd;          // TMD model data pointer
    ULONG* pPacket;       // GPU packet buffer pointer
    ULONG* pTmd2;         // secondary TMD model data pointer
    ULONG* pPacket2;      // secondary GPU packet buffer pointer
    SHORT M[3][3];        // rotation part of a MATRIX, whose t[] is Pos_x/y/z
    SHORT _pad36;         // alignment pad
    LONG Pos_x;           // world position x
    LONG Pos_y;           // world position y
    LONG Pos_z;           // world position z
    SHORT Old_x;
    SHORT Old_y;
    SHORT Old_z;
    SHORT Old_x2;
    SHORT Old_y2;
    SHORT Old_z2;
    USHORT dummy00;
    USHORT _pad52;        // alignment pad
    MATRIX Workm;         // working world transform matrix
    SHORT Cdir_x;         // rotation angle x
    SHORT Cdir_y;         // rotation angle y
    SHORT Cdir_z;         // rotation angle z
    USHORT dummy01;
    ULONG Poly_rgb;       // CVECTOR: r, g, b, code
    ULONG* pSuper;        // parent MATRIX
    AT_DATA Atd[4];
    UCHAR Tpage;
    UCHAR Clut;
    UCHAR nFloor;
    UCHAR Parts_num;
    ULONG* pKan_t_ptr;
    SHORT Water;
    USHORT Type;          // Ctr2 value that changes the OT select (Attribute2 0x400)
    ULONG Sca_info;
    VOID* pSca_hit_data;
    SHORT Sca_old_x;
    SHORT Sca_old_z;
    MATRIX Super_matrix;
    SVECTOR Super_vector;
    USHORT Attribute2;    // door model flags, see DOOR_ATTR2_* below
    USHORT Model_no;      // TMD model index
    USHORT Free;          // brightness ramp counter (attr 0x100)
    USHORT Free2;         // current brightness (0..0x100)
};

// tagDOOR_WORK.Attribute2 bits
// bit 4 (0x10): Door_model_set parents the slot to the Workm of slot (bits 0-3) instead of GsWSMATRIX
#define DOOR_ATTR2_SUBDIV_ACTIVE   0x0020  // enables vertex subdivision (DivideGT3) for this door's polygons
// bits 6-7 (0x40/0x80) form a 2-bit ordering table select: 0x40 = G.pOt2 at OTZ >> 12; 0x80 = G.pOt1
// from entry 511 at OTZ >> 7; 0xC0 = G.pOt1 at OTZ >> 7; DoorSort sets no table pointer for 0x00
#define DOOR_ATTR2_FRAME_ANIM      0x0100  // enables the Free/Free2 triangle-wave brightness animation counter
// bit 9 (0x200): no reference found in Bio2\prog
#define DOOR_ATTR2_ANIM_CLAMP_GATE 0x0400  // when set and Ctr2==Type, clears bit 0x80 if bits 6-7 are 0xC0, else sets it
// bit 11 (0x800): Door_model_set sets pDoor->Sound_flg
#define DOOR_ATTR2_BRIGHT_AMBIENT  0x1000  // selects a brighter (0x88,0x88,0x88) vs dimmer (0x44,0x44,0x44) ambient back color
#define DOOR_ATTR2_PERSPECTIVE_WARP 0x2000 // scales vertex z by Sce_work[0] / 256, in the TMD vertex table
#define DOOR_ATTR2_COLOR_ALT       0x4000  // semi-transparent polygon code (0x36, not 0x34); read as (Attribute2 >> 13) & 2
#define DOOR_ATTR2_VLOOP_GATE      0x8000  // when clear in slot 0, Door_move sets Main.Vloop = 0

// main door object (0x24C bytes)
struct tagDOOR
{
    // GPU packet area; Door_model_init advances it past each model's packets, and Door_Trans uses the
    // space from there on as the two subdivision packet buffers, 0x5000 bytes apart
    ULONG* pPrepacket;
    ULONG* pTmd_adr;      // door TMD data
    POLY_GT3* pPackettop; // subdivision packet write position
    DIVPOLYGON3 Divp;     // DivideGT3 subdivision parameters
    ULONG* pEdh_offset;   // no reference found
    ULONG* pVb_offset;    // no reference found
    USHORT Ctr1;          // triangles DoorSort has processed this frame, culled or not
    USHORT Ctr2;          // per-frame animation counter
    SVECTOR V0;           // saved vertex 0 for DivideGT3
    SVECTOR V1;           // saved vertex 1 for DivideGT3
    SVECTOR V2;           // saved vertex 2 for DivideGT3
    USHORT Sound_flg;     // door-close sound pending flag
    USHORT Div_max;       // no reference found
};

// per-texture-type CD layout (12 bytes)
struct tagDOOR_INFO
{
    USHORT Sound_size;   // door sound bank size in bytes, at the start of the file
    USHORT Data_size;    // door texture/model data size in bytes
    ULONG Sector_offset; // sector offset of the texture/model data within the file
    UCHAR Sound_sum;     // door sound bank checksum
    UCHAR Data_sum;      // door texture/model data checksum
    USHORT Free;         // no use found
};

/*
    door data file header, loaded to DOOR_DATA_ADDR by Door_texture_load; the
    two words are file-relative offsets, relocated by Door_init
 */
struct tagDOOR_DATA
{
    ULONG pTmd;   // TMD model offset, relocated to an absolute pointer
    ULONG pTim;   // TIM texture offset, relocated to an absolute pointer
    UCHAR Scd[1]; // door scenario script (Sce.pCScd)
};

// EDT/VH block copied to DOOR_SND_HEAD_ADDR before opening a VAB in slot 0 (0xC38 bytes)
struct tagDOOR_SND_HEAD
{
    UCHAR Edt[0xC30]; // EDT table
    ULONG Vh_offset;  // offset of the VAB header from the block start
    ULONG Pad;        // unused
};

// one line of the clear-time result text
struct tagDOOR_EX_LINE
{
    SHORT X;    // screen X position
    SHORT Y;    // screen Y position
    SHORT Idx;  // next character to reveal
    USHORT Cnt; // characters left
};

typedef VOID (*DOOR_PROC)(VOID);
typedef VOID (*EM_TRANS_FUNC)(ENEMY_WORK* pEm);

// externs

/*
    pDoor and Door_init_flg are DOOR.C file statics: Door_init_flg is 1 from
    the start of Door_init until the door TMD is mapped, and Door_snd_trans
    waits for it to clear
 */
extern DOOR_WORK* pDwork[10]; // door work slot pointers, set by Door_init

extern UCHAR door_msg[0x3C];  // packed lock-message glyph strings (see door_msg_ptr)
extern USHORT door_msg_ptr[]; // offsets into door_msg for the three lock messages; sized at the definition in DOOR.C
extern MATRIX D_LIGHTMATRIX;  // light transform matrix for door lighting (Door_Trans)
extern MATRIX D_COLORMATRIX;  // color transform matrix for door lighting (Door_Trans)
extern USHORT Dtex_file[56];  // FILECODE indices of the DOOR*_DO2 texture/sound files, by Dtex_type
extern DOOR_INFO Dinfo[55];   // per-texture-type CD layout for Dtex_file, indexed by Dtex_type

// fixed work memory addresses; each is reached through a constant rather than a pointer variable

// views of the door data loaded at DOOR_DATA_ADDR; raw is 81,336 bytes, the size of the largest DOOR*_DO2 file
typedef union
{
    DOOR_DATA hdr;      // file header view
    UCHAR raw[0x13DB8]; // raw byte view
} DOOR_DATA_BUF;

extern const RCUT Door_camera; // Door_init camera initialiser (rodata)

// Extreme Battle door sequence (DOOR_EX.C)

/*
    Extreme Battle clear-sequence state (one 0x4C-byte object); Set_door
    (GAME.C) zeroes Door_exb_work.rno before starting the sequence and then
    polls it for 4
 */
typedef struct
{
    RCUT rcut;        // clear-sequence camera cut
    LONG dist;        // camera-target distance (XZ)
    SHORT dir;        // camera direction (start), read as signed
    USHORT dir_add;   // orbit sweep
    LONG dist_step;   // per-frame distance change
    LONG py_add;      // eye height delta
    LONG ry_add;      // target height delta
    LONG py;          // eye height (start)
    LONG ry;          // target height (start)
    UCHAR cnt;        // frames left in current phase
    UCHAR cnt_max;    // frames in current phase
    UCHAR rno;        // index into pDoor_proc_tbl_ex
    // 0x40 stage hand-over; otherwise bit 0 is set if Stage_no != 5, and 0x80 once the first result
    // line is complete (the one-time background and fade 3 setup is done)
    UCHAR flg;
    LONG cx;          // orbit centre x
    LONG cz;          // orbit centre z
    ULONG clear_time; // clear time in frames
} DOOR_EX_WORK;

extern DOOR_EX_WORK Door_exb_work; // Extreme Battle clear-sequence state
extern VCUT Ex_battle_cam1;        // Extreme Battle camera-switch cut

/*
    the four result-screen messages, packed with no padding between them
    (each may start unaligned), so they form one object
 */
typedef struct
{
    UCHAR Time[0x15];   // "clear time" line; digits patched at [0xB..0x12]
    UCHAR Push[0x12];   // "press button" prompt
    UCHAR Line1a[0x1F]; // second line, shown when (Door_exb_work.flg & 0x1F) == 0
    UCHAR Line1b[0x26]; // second line, shown when (Door_exb_work.flg & 0x1F) != 0
} DOOR_EX_MESS;
extern DOOR_EX_MESS Door_ex_mess; // the four result-screen messages (see DOOR_EX_MESS)

extern const UCHAR StgNxt[]; // Cd_read message string for the clear-screen file ("stg.nxt")

// prototypes

/*
    calls each handler in pDoor_proc_tbl in order; the NULL entry after the last handler
    ends the walk
 */
VOID Door_main(VOID);

/*
    initialises the door sequence: loads the door data, sets SYS_DOOR_PROCESS,
    clears the DOOR_WORK slots, maps its TIM and TMD, resets script task slots
    10-13 and starts event 0 of the door script in slot 10, sets the view and
    black background, and saves the door parameters in DSce_work
 */
VOID Door_init(VOID);

/*
    waits while SYS_FADE_OUT is set and clears Main.Vloop if slot 0 has
    Attribute2 bit 0x8000 clear; then, while script task 10 is active, runs the
    door script and draws the door once a frame, zeroing DSce_work[1] whenever
    STAT_DOOR_LOAD is clear; prints the lock message for Dtex_type 0x32 / 0x34
    during part of the animation
 */
VOID Door_move(VOID);

/*
    runs each active door script task (slots 10-13) until it yields for this
    frame
 */
VOID Door_scheduler_main(VOID);

/*
    waits for fade 0 to finish, blacks the screen, plays the door sound if one
    is pending, sets Main.Vloop to 2, clears SYS_DOOR_PROCESS and ends the task
 */
VOID Door_exit(VOID);

/*
    selects this frame's subdivision packet buffer and zeroes Ctr1; then for
    each active door slot, builds the rotation M, sets the back colour and
    light matrices (the light matrix uses Workm as left by the previous
    update), steps the brightness animation, rebuilds Workm from the parent
    matrix and calls DoorSort to sort its polygons
 */
static VOID Door_Trans(VOID);

/*
    GTE polygon transform, back-face cull, lighting and OT sort for one door
    model; front faces with OTZ below 64 are not linked. handles subdivision
    (DivideGT3) and the vertex z scale when their Attribute2 flags are set, and
    toggles the OT select bits for flag 0x400
 */
VOID DoorSort(MODEL_WORK* mw, DOOR_WORK* pDoorwork, TMD_MEM* Tmd);

/*
    binds a DOOR_WORK slot to TMD model Model_no, sets its colour to grey 0x80
    and builds its packets at pDoor->pPrepacket, advancing that pointer
 */
VOID Door_model_init(DOOR_WORK* pTmpDwork, ULONG Model_no);

/*
    scene-script opcode handler: configures a DOOR_WORK slot from the 22-byte
    record at the script cursor, initialises its model and returns 1
 */
ULONG Door_model_set(SCE_TASK* pSce);

/*
    reads the door sound bank from CD, copies its EDT/VH block to
    DOOR_SND_HEAD_ADDR, reopens VAB slot 0 and transfers the sample body to the
    SPU, restarting on a timeout; blacks the background once if SYS_FADE_OUT is
    clear. STAT_DOOR_LOAD is set while it runs
 */
VOID Door_snd_trans(VOID);

/*
    sets STAT_DOOR_LOAD and reads the active door's texture/model data to
    DOOR_DATA_ADDR
 */
VOID Door_texture_load(VOID);

/*
    if Common_flg 0xFC is clear and 7 or more of the item flags 0xF8..0xFF are
    set, sets Common_flg 0xFC and patches the BGM room table through
    Snd_bgm_tbl_set
 */
VOID Bgm_unlock_ck(VOID);

u_long* DivideGT3(SVECTOR* v0, SVECTOR* v1, SVECTOR* v2, u_long* uv0, u_long* uv1, u_long* uv2, CVECTOR* rgb0, CVECTOR* rgb1, CVECTOR* rgb2, POLY_GT3* s, u_long* ot, DIVPOLYGON3* divp); // libgte function, not declared in LIBGTE.H

// Extreme Battle door sequence (DOOR_EX.C)

/*
    Extreme Battle door sequence driver: walks pDoor_proc_tbl_ex until a
    NULL entry and then exits the task
 */
VOID Door_main_ex(VOID);

/*
    phase 0: records the clear time in frames, starts a player motion and saves
    the time, rounded down to whole seconds, in ExData / ExData3. when the low
    byte of Item_flg[7] is 0xFF it additionally only flags a stage hand-over;
    otherwise it fades the BGM, loads the clear screen files and sound, plays
    XA and sets up the logo sprite. then sets up the camera and light
 */
VOID Door_proc_ex_init(VOID);

/*
    phase 1: for the remaining cnt frames animates and draws the player while
    the camera orbits, with fades 0 and 3 held at level 0x400; then sets cnt to
    60
 */
VOID Door_proc_ex_move(VOID);

/*
    phase 2: draws the held pose for cnt frames, starting a fade when 15
    remain. a stage hand-over then sets the next stage, clears SYS_DOOR_PROCESS
    and Zapping_flg bit 0x3F, toggles the low byte of Item_flg[7] and ends the
    sequence; otherwise sets up the two result text lines. turns fade 3 off in
    both cases
 */
VOID Door_proc_ex_end(VOID);

/*
    phase 3: shows the zooming clear logo until the XA track ends
 */
VOID Door_proc_ex_xa_wait(VOID);

/*
    phase 4: formats the clear time, types out the time line and the second
    message line character by character, then blinks the prompt until a pad
    button is pressed; restarts the play time reference and clears
    SYS_DOOR_PROCESS and Zapping_flg bit 0x3F
 */
VOID Door_proc_ex_result(VOID);

/*
    copies the current room cut into Door_exb_work.rcut and computes the
    orbit parameters for the clear cinematic
 */
VOID Door_proc_ex_rcut(VOID);

/*
    per-frame camera update: orbits around the player while easing the orbit
    centre / target towards the player's root part, reduces ViewR while ViewR
    >> 7 exceeds 0xD0, and installs the view matrix
 */
VOID Door_proc_ex_Set_View(VOID);

/*
    clears the four switch-zone points of Ex_battle_cam1 and makes it the
    current camera-switch cut
 */
VOID Door_proc_ex_vcut(VOID);

/*
    rebuilds the current cut's lighting: ambient 0x80, light 1-2 colours zero,
    light 0 grey 0x78 (L 4000) 400 above parts[8] of the player; its z position
    is taken from the part's x translation
 */
VOID Door_proc_ex_lit(VOID);

/*
    stage hand-over: points the pending door AOT at stage 6 room 0 with a fixed
    start position and direction
 */
VOID Door_proc_ex_next_set(VOID);

/*
    copies the EDT/VH block out of the clear-screen data (file STG_NXT, offset
    0x2A20) to DOOR_SND_HEAD_ADDR, opens it as VAB slot 0 and transfers the
    sample body that follows, waiting for the transfer to finish
 */
VOID Door_proc_ex_snd_load(VOID);

/*
    shrinks the clear logo sprite, 2 px of extra half-width per frame, until
    that extra reaches -2, then keeps that size and switches to the opaque
    code; sets fade 0 to level 0x400 (without the blue mask while shrinking)
    and always adds the sprite to G.pOt0 entry 5
 */
VOID Door_proc_ex_ft4_trans(POLY_FT4* pFt4);

extern DOOR_PROC pDoor_proc_tbl[4]; // Door_init/Door_move/Door_exit dispatch table (DOOR.C)

#endif // DOOR_H
