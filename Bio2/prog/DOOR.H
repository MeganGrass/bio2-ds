/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\DOOR.H
 */

#ifndef DOOR_H
#define DOOR_H

#include "DEF\TYPES.H"
#include <LIBGPU.H>
#include <LIBGTE.H>
#include "MD_SUB.H"
#include "DEF\BYTECODE.H"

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
    USHORT Type;          // Ctr2 value that changes the OT select (DOOR_ATTR2_OT_SWITCH)
    ULONG Sca_info;
    VOID* pSca_hit_data;
    SHORT Sca_old_x;
    SHORT Sca_old_z;
    MATRIX Super_matrix;
    SVECTOR Super_vector;
    USHORT Attribute2;    // door model flags, see DOOR_ATTR2_* below
    USHORT Model_no;      // TMD model index
    USHORT Free;          // brightness ramp counter (DOOR_ATTR2_FRAME_ANIM)
    USHORT Free2;         // current brightness (0..0x100)
};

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

// DOOR_SND_HEAD as raw bytes, for copying the block by structure assignment
typedef struct { UCHAR b[sizeof(DOOR_SND_HEAD)]; } SND_RAW;

// views of the door data loaded at DOOR_DATA_ADDR; raw is 81,336 bytes, the size of the largest DOOR*_DO2 file
typedef union
{
    DOOR_DATA hdr;      // file header view
    UCHAR raw[0x13DB8]; // raw byte view
} DOOR_DATA_BUF;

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

/*
    the four result-screen messages, packed with no padding between them
    (each may start unaligned), so they form one object
 */
typedef struct
{
    UCHAR Time[0x15];   // "clear time" line; digits patched at [0xB..0x12]
    UCHAR Push[0x12];   // "press button" prompt
    UCHAR Line1a[0x1F]; // second line, shown when (Door_exb_work.flg & 0x1F) == 0
    UCHAR Line1b[0x1E]; // second line, shown when (Door_exb_work.flg & 0x1F) != 0
} DOOR_EX_MESS;

typedef VOID (*DOOR_PROC)(VOID);
typedef VOID (*EM_TRANS_FUNC)(ENEMY_WORK* pEm);

typedef ULONG DOOR_PACKET_HALF[0x1400];     // double-buffered prepacket area: the second half starts 0x1400 ULONGs (0x5000 bytes) into pPrepacket

// externs

/*
    pDoor and Door_init_flg are DOOR.C file statics: Door_init_flg is 1 from
    the start of Door_init until the door TMD is mapped, and Door_snd_trans
    waits for it to clear
 */
extern DOOR_WORK* pDwork[10]; // door work slot pointers, set by Door_init

// tagDOOR_WORK.Attribute2 bits
#define DOOR_ATTR2_PARENT_MASK      0x000F       // door slot used as parent while DOOR_ATTR2_PARENT is set
#define DOOR_ATTR2_PARENT           (1 << 4)     // Door_model_set parents the slot to that slot's Workm instead of GsWSMATRIX
#define DOOR_ATTR2_SUBDIV_ACTIVE    (1 << 5)     // enables vertex subdivision (DivideGT3) for this door's polygons
// bits 6-7 select the ordering table; DoorSort sets no table pointer when both are clear
#define DOOR_ATTR2_OT_LO            (1 << 6)     // low bit of the select
#define DOOR_ATTR2_OT_HI            (1 << 7)     // high bit of the select, the one DOOR_ATTR2_OT_SWITCH changes
#define DOOR_ATTR2_OT_MASK          (DOOR_ATTR2_OT_LO | DOOR_ATTR2_OT_HI)
#define DOOR_ATTR2_OT_2             DOOR_ATTR2_OT_LO  // G.pOt2 at OTZ >> 12
#define DOOR_ATTR2_OT_1_NEAR        DOOR_ATTR2_OT_HI  // G.pOt1 from entry DOOR_OT_NEAR_ENTRY at OTZ >> 7
#define DOOR_ATTR2_OT_1             DOOR_ATTR2_OT_MASK  // G.pOt1 at OTZ >> 7
#define DOOR_ATTR2_FRAME_ANIM       (1 << 8)     // enables the Free/Free2 triangle-wave brightness animation counter
// bit 9: no use found
#define DOOR_ATTR2_OT_SWITCH        (1 << 10)    // when Ctr2 == Type, DoorSort clears DOOR_ATTR2_OT_HI if the select is DOOR_ATTR2_OT_1, else sets it
#define DOOR_ATTR2_EXIT_SOUND       (1 << 11)    // Door_model_set sets pDoor->Sound_flg, so Door_exit plays the door sound
#define DOOR_ATTR2_BRIGHT_AMBIENT   (1 << 12)    // selects a brighter (0x88,0x88,0x88) vs dimmer (0x44,0x44,0x44) ambient back color
#define DOOR_ATTR2_PERSPECTIVE_WARP (1 << 13)    // scales vertex z by Sce_work[0] / 256, in the TMD vertex table
#define DOOR_ATTR2_COLOR_ALT        (1 << 14)    // semi-transparent polygon code (0x36, not 0x34)
#define DOOR_ATTR2_VLOOP_GATE       (1 << 15)    // when clear in slot 0, Door_move sets Main.Vloop = 0
#define DOOR_ATTR2_COLOR_SHIFT      13           // brings DOOR_ATTR2_COLOR_ALT down to the polygon code bit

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
    DOOR_ATTR2_VLOOP_GATE clear; then, while script task 10 is active, runs the
    door script and draws the door once a frame, zeroing DSce_work[1] whenever
    STAT_DOOR_LOAD is clear; prints the lock message for Dtex_type 0x32 / 0x34
    during part of the animation (the 0x34 message is two lines, one in the
    Japanese build)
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

#ifdef _DOOR_C_

/*
    selects this frame's subdivision packet buffer and zeroes Ctr1; then for
    each active door slot, builds the rotation M, sets the back colour and
    light matrices (the light matrix uses Workm as left by the previous
    update), steps the brightness animation, rebuilds Workm from the parent
    matrix and calls DoorSort to sort its polygons
 */
static VOID Door_Trans(VOID);

#endif // _DOOR_C_

/*
    GTE polygon transform, back-face cull, lighting and OT sort for one door
    model; front faces with OTZ below 64 are not linked. handles subdivision
    (DivideGT3) and the vertex z scale when their Attribute2 flags are set, and
    changes the OT select for DOOR_ATTR2_OT_SWITCH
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
    if COMMON_FLG_BGM_UNLOCKED is clear and 7 or more of the item flags 0xF8..0xFF are
    set, sets COMMON_FLG_BGM_UNLOCKED and patches the BGM room table through
    Snd_bgm_tbl_set
 */
VOID Bgm_unlock_ck(VOID);

u_long* DivideGT3(SVECTOR* v0, SVECTOR* v1, SVECTOR* v2, u_long* uv0, u_long* uv1, u_long* uv2, CVECTOR* rgb0, CVECTOR* rgb1, CVECTOR* rgb2, POLY_GT3* s, u_long* ot, DIVPOLYGON3* divp); // libgte function, not declared in LIBGTE.H

#endif // DOOR_H
