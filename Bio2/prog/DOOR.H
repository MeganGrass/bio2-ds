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

// types migrated from DATA.H

struct tagMOJIDISP
{
    DR_MODE Moji_mode[2][16];   // message-box GPU draw mode primitives, double buffered
    SPRT Prim_sprt[2][256];     // glyph sprite primitives, double buffered
    SPRT_8 Prim_sprt_8[2][384]; // 8bpp CLUT glyph sprite primitives, double buffered (0x1800 bytes per CLUT bank)
    SPRT* pPrim14_cur;          // current write position in Prim_sprt
    SPRT_8* pPrim8_cur;         // current write position in Prim_sprt_8
    UCHAR Moji_buff[768];       // glyph bitmap work buffer
    UCHAR* pBuff_ptr;           // current write position in Moji_buff
    UCHAR Mess_flg;             // message display state, see MESS_FLG_* below
    UCHAR Mess_r_no0;           // room number the message was shown for
    UCHAR Mess_type;            // message box type
    UCHAR Mess_item;            // item id associated with the message
    UCHAR Mess_wait;            // frames to wait before advancing
    SCHAR Mess_time;            // frames remaining the message stays on screen
    UCHAR Mcol_init;            // initial message box color
    UCHAR Mcol_next;            // next message box color
    UCHAR* Mess_top;            // pointer to the start of the message text
    UCHAR* Mess_end;            // pointer to the end of the message text
    UCHAR* Mess_svp;            // saved text pointer (resume position)
    USHORT Mess_pos_x;          // message box X position
    USHORT Mess_pos_y;          // message box Y position
    USHORT Pos_x_def;           // default message box X position
    USHORT Pos_y_def;           // default message box Y position
    USHORT Mess_attr;           // message box draw attribute flags
    SCHAR Timer;                // message display timer
    UCHAR dummy0;               // unused
    ULONG Stop_keep;            // saved frame-stop state
    ULONG Stop_data;            // frame-stop data value
};

// tagMOJIDISP.Mess_flg bits
#define MESS_FLG_SEL_MASK   0x0F  // low nibble: chosen branch-dialogue option index (a value, not independent flags)
#define MESS_FLG_MORE_TEXT  0x40  // more message text remains after the current chunk; keeps the display advancing
#define MESS_FLG_ACTIVE     0x80  // master flag: message/branch box is active; gates pad input and cutscene behavior in several other files

struct tagKO_TBL
{
    USHORT ko_num;   // entry count
    USHORT ko_t_off; // table offset
};

struct tagSCE_EM_SET_WORK
{
    UCHAR Com;        // scene script opcode
    UCHAR Nop;        // padding byte (no-op)
    SCHAR Em_no;      // enemy slot index (signed)
    UCHAR Id;         // enemy id
    USHORT Type;      // enemy type
    UCHAR nFloor;     // floor number
    UCHAR Sound_flg;  // enemy sound flag
    UCHAR Model_type; // enemy model type
    UCHAR Em_set_flg; // enemy spawn flags
    SHORT Pos_x;      // spawn position x
    SHORT Pos_y;      // spawn position y
    SHORT Pos_z;      // spawn position z
    SHORT Cdir_y;     // spawn direction
    SHORT Motion;     // initial motion id
    SHORT Ctr_flg;    // initial counter/flag value
    UCHAR _pad16;     // spawn chance in percent, read by Sce_em_set2
};

// structures

/*
    per-door instance work area (0x14C bytes); offsets follow the Door_init,
    Door_Trans, DoorSort, Door_model_set and Door_model_init disassembly.
    0x010..0x083 is laid out like MODEL_WORK and is passed as such to
    DoorSort / PresetObjectGT3_neo
 */
struct tagDOOR_WORK
{
    ULONG Be_flg;         // door active flag, set by the scene script
    UCHAR Routine_0;      // per-slot routine state byte
    UCHAR Routine_1;      // per-slot routine state byte
    UCHAR Routine_2;      // per-slot routine state byte
    UCHAR Routine_3;      // per-slot routine state byte
    UCHAR Id;             // door identifier
    UCHAR Sc_id;          // scene id
    UCHAR At_obj_no;      // AOT object number this door responds to
    UCHAR At_sce_no;      // AOT scene id
    UCHAR Work_no;        // work slot number
    UCHAR At_em_no;       // AOT enemy number
    USHORT At_em_flg;     // AOT enemy flags
    ULONG Attribute;      // door attribute flags; MODEL_WORK starts here
    ULONG* pTmd;          // TMD model data pointer
    ULONG* pPacket;       // GPU packet buffer pointer
    ULONG* pTmd2;         // secondary TMD model data pointer
    ULONG* pPacket2;      // secondary GPU packet buffer pointer
    SHORT M[3][3];        // rotation part of a MATRIX, whose t[] is Pos_x/y/z
    SHORT _pad36;         // alignment pad
    LONG Pos_x;           // world position x
    LONG Pos_y;           // world position y
    LONG Pos_z;           // world position z
    SHORT Old_x;          // previous frame position x
    SHORT Old_y;          // previous frame position y
    SHORT Old_z;          // previous frame position z
    SHORT Old_x2;         // previous-previous frame position x
    SHORT Old_y2;         // previous-previous frame position y
    SHORT Old_z2;         // previous-previous frame position z
    USHORT dummy00;       // unused
    USHORT _pad52;        // alignment pad
    MATRIX Workm;         // working world transform matrix
    SHORT Cdir_x;         // direction vector x
    SHORT Cdir_y;         // direction vector y
    SHORT Cdir_z;         // direction vector z
    USHORT dummy01;       // unused
    ULONG Poly_rgb;       // CVECTOR: r, g, b, code
    ULONG* pSuper;        // parent MATRIX
    AT_DATA Atd[4];       // AOT trigger data for this slot
    UCHAR Tpage;          // texture page
    UCHAR Clut;           // CLUT index
    UCHAR nFloor;         // floor number
    UCHAR Parts_num;      // TMD part count
    ULONG* pKan_t_ptr;    // joint table pointer
    SHORT Water;          // water-surface flag/height
    USHORT Type;          // Ctr2 value that toggles OT mode (attr 0x400)
    USHORT Sca_info_lo;   // collision info, low word
    USHORT Sca_info_hi;   // door timer compared with DOOR.Ctr2 (DoorSort)
    VOID* pSca_hit_data;  // collision hit data pointer
    SHORT Sca_old_x;      // previous collision position x
    SHORT Sca_old_z;      // previous collision position z
    MATRIX Super_matrix;  // parent-relative transform matrix
    SVECTOR Super_vector; // parent-relative translation vector
    USHORT Attribute2;    // door model flags, see DOOR_ATTR2_* below
    USHORT Model_no;      // TMD model index
    USHORT Free;          // brightness ramp counter (attr 0x100)
    USHORT Free2;         // current brightness (0..0x100)
};

// tagDOOR_WORK.Attribute2 bits -- every bit mapped against current Bio2\prog usage (2026-11-13)
// bits 0-4 (0x1-0x10): unused -- no reference found in Bio2\prog
#define DOOR_ATTR2_SUBDIV_ACTIVE   0x0020  // enables vertex subdivision (DivideGT3) for this door's polygons
// bits 6-7 (0x40/0x80) form a 2-bit OT-layer select, not independent flags: 0x40 = far layer (G.pOt2);
// 0x80 = near-entry layer (G.pOt1); 0xC0 = direct layer (G.pOt1); auto-toggled between 0xC0 and 0x80
// by the DOOR_ATTR2_ANIM_CLAMP_GATE logic below
#define DOOR_ATTR2_FRAME_ANIM      0x0100  // enables the Free/Free2 triangle-wave brightness animation counter
// bit 9 (0x200): unused -- no reference found in Bio2\prog
#define DOOR_ATTR2_ANIM_CLAMP_GATE 0x0400  // when set and Ctr2==Type, engages the OT-layer clamp that toggles the 0xC0/0x80 field above
#define DOOR_ATTR2_BRIGHT_AMBIENT  0x1000  // selects a brighter (0x88,0x88,0x88) vs dimmer (0x44,0x44,0x44) ambient back color
#define DOOR_ATTR2_PERSPECTIVE_WARP 0x2000 // applies a Z-scale warp to the GTE vertices before projection
#define DOOR_ATTR2_COLOR_ALT       0x4000  // selects an alternate polygon color code; consumed only as (Attribute2 >> 13) & 2, never a raw & 0x4000 test
#define DOOR_ATTR2_VLOOP_GATE      0x8000  // when clear, forces Main.Vloop = 0

// main door object (0x24C bytes)
struct tagDOOR
{
    ULONG* pPrepacket;    // double-buffered GPU packet area
    ULONG* pTmd_adr;      // door TMD data
    POLY_GT3* pPackettop; // current packet write position
    DIVPOLYGON3 Divp;     // DivideGT3 subdivision parameters
    ULONG* pEdh_offset;   // not referenced in this file pair
    ULONG* pVb_offset;    // not referenced in this file pair
    USHORT Ctr1;          // back-face culled polygon count (DoorSort)
    USHORT Ctr2;          // per-frame animation counter
    SVECTOR V0;           // saved vertex 0 for DivideGT3
    SVECTOR V1;           // saved vertex 1 for DivideGT3
    SVECTOR V2;           // saved vertex 2 for DivideGT3
    USHORT Sound_flg;     // door-close sound pending flag
    USHORT Div_max;       // not referenced in this file pair
};

// per-texture-type CD layout (12 bytes)
struct tagDOOR_INFO
{
    USHORT Sound_size;   // door sound bank size in bytes
    USHORT Data_size;    // door texture/model data size in bytes
    ULONG Sector_offset; // sound bank sector offset within the file
    UCHAR Sound_sum;     // door sound bank checksum
    UCHAR Data_sum;      // door texture/model data checksum
    USHORT Free;         // unused
};

/*
    door data file header, loaded to the fixed Door_data buffer by
    Door_texture_load; the two words are file-relative offsets, relocated by
    Door_init
 */
struct tagDOOR_DATA
{
    ULONG pTmd;   // TMD model offset, relocated to an absolute pointer
    ULONG pTim;   // TIM texture offset, relocated to an absolute pointer
    UCHAR Scd[1]; // door scenario script (Sce.pCScd)
};

// EDT/VH block copied to Door_snd_head before opening the door VAB (0xC38 bytes)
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

// the door file header followed immediately by the texture and sound block (81,336 bytes, the largest DOOR*_DO2 file)
typedef union
{
    DOOR_DATA hdr;      // file header view
    UCHAR raw[0x13DB8]; // raw byte view
} DOOR_DATA_BUF;

extern const RCUT Door_camera; // Door_init camera initialiser (rodata)

// Extreme Battle door sequence (DOOR_EX.C)

/*
    Extreme Battle clear-sequence state (one 0x4C-byte object); Set_door
    (GAME.C) reads Door_exb_work.rno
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
    UCHAR flg;        // 0x40 zapping, 0x80 fade done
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
    iterates the door process table and calls each registered handler
 */
VOID Door_main(VOID);

/*
    initialises the door system: loads texture, sets up DOOR_WORK array,
    maps TMD, configures view and saves door type in DSce_work
 */
VOID Door_init(VOID);

/*
    main door update loop: waits for vblank, drives scene scheduler, renders
    door, optionally prints lock text, then sleeps one frame
 */
VOID Door_move(VOID);

/*
    drives the door scene script interpreter for slots 10-13
 */
VOID Door_scheduler_main(VOID);

/*
    tears down the door task: waits for fade, triggers fade-out, plays
    door-close sound, signals main loop, clears system flag
 */
VOID Door_exit(VOID);

/*
    builds each active door's lighting/world transform matrices and calls
    DoorSort to sort its polygons
 */
static VOID Door_Trans(VOID);

/*
    GTE polygon transform, back-face cull, lighting and OT sort for one door
    model; handles subdivision (DivideGT3) when the flag is set
 */
VOID DoorSort(MODEL_WORK* mw, DOOR_WORK* pDoorwork, TMD_MEM* Tmd);

/*
    binds a DOOR_WORK slot to a TMD model and allocates packet memory
 */
VOID Door_model_init(DOOR_WORK* pTmpDwork, ULONG Model_no);

/*
    scene-script opcode handler: reads model parameters from script data and
    configures the corresponding DOOR_WORK slot
 */
ULONG Door_model_set(SCE_TASK* pSce);

/*
    loads the door sound bank from CD into the SPU and opens it as a VAB;
    retries on timeout, and defers Bg_set_mode until the data is ready
 */
VOID Door_snd_trans(VOID);

/*
    issues a CD read for the door texture data into the work buffer
 */
VOID Door_texture_load(VOID);

/*
    once 7 or more of the item flags 0xF8..0xFF are set, sets Common_flg
    0xFC and unlocks the extra BGM table entries
 */
VOID Bgm_unlock_ck(VOID);

u_long* DivideGT3(SVECTOR* v0, SVECTOR* v1, SVECTOR* v2, u_long* uv0, u_long* uv1, u_long* uv2, CVECTOR* rgb0, CVECTOR* rgb1, CVECTOR* rgb2, POLY_GT3* s, u_long* ot, DIVPOLYGON3* divp); // libgte function, not declared in LIBGTE.H

// Extreme Battle door sequence (DOOR_EX.C; its own object in DS, between MOVIE and OBA)

/*
    Extreme Battle door sequence driver: walks pDoor_proc_tbl_ex until a
    NULL entry and then exits the task
 */
VOID Door_main_ex(VOID);

/*
    phase 0: records the clear time, starts the player's end motion, loads
    the clear logo / sound data (scenario clear only) and sets up the
    cinematic camera and light
 */
VOID Door_proc_ex_init(VOID);

/*
    phase 1: plays the exit motion while the camera orbits, fading in
 */
VOID Door_proc_ex_move(VOID);

/*
    phase 2: holds the final pose and fades out; scenario clear sets up the
    two result text lines, zapping jumps straight to the next stage
 */
VOID Door_proc_ex_end(VOID);

/*
    phase 3: shows the zooming clear logo until the XA track ends
 */
VOID Door_proc_ex_xa_wait(VOID);

/*
    phase 4: types out the clear time and rank lines character by character,
    then waits for a button press
 */
VOID Door_proc_ex_result(VOID);

/*
    copies the current room cut into Door_exb_work.rcut and computes the
    orbit parameters for the clear cinematic
 */
VOID Door_proc_ex_rcut(VOID);

/*
    per-frame camera update: orbits around the player while easing the
    orbit centre / target towards the player's root part
 */
VOID Door_proc_ex_Set_View(VOID);

/*
    clears the four switch-zone points of Ex_battle_cam1 and makes it the
    current camera-switch cut
 */
VOID Door_proc_ex_vcut(VOID);

/*
    rebuilds the current cut's lighting: white ambient, lights 1-2 off,
    light 0 white (L 4000) just above the player's head (parts[8])
 */
VOID Door_proc_ex_lit(VOID);

/*
    zapping hand-over: points the pending AOT at stage 6 room 0 start
 */
VOID Door_proc_ex_next_set(VOID);

/*
    copies the EDT/VH block out of the clear-screen data (file 0xDC, offset
    0x2A20) to Door_snd_head and opens it as VAB slot 0
 */
VOID Door_proc_ex_snd_load(VOID);

/*
    zooms the clear logo sprite in by 2 px per frame, then holds it opaque;
    always adds it to OT level 5
 */
VOID Door_proc_ex_ft4_trans(POLY_FT4* pFt4);

extern DOOR_PROC pDoor_proc_tbl[4]; // Door_init/Door_move/Door_exit dispatch table (DOOR.C)

#endif // DOOR_H
