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

#include "TYPES.H"

#include <LIBGPU.H>
#include <LIBGTE.H>
#include "EM_SUB.H"
#include "MD_SUB.H"
#include "ROOM.H"
#include "SCE0.H"
#include "SCE\SCE_SCRIPT.H"

#define PROJ_DOOR                   290                                   // SetGeomScreen distance of the door animation

#define DOOR_ATTR2_PARENT_MASK      0x000F                                // DOOR_WORK.Attribute2: parent door slot, used while DOOR_ATTR2_PARENT is set
#define DOOR_ATTR2_PARENT           (1 << 4)                              // Door_model_set parents the slot to that slot's Workm instead of GsWSMATRIX
#define DOOR_ATTR2_SUBDIV_ACTIVE    (1 << 5)                              // DoorSort subdivides the polygons with DivideGT3
#define DOOR_ATTR2_OT_LO            (1 << 6)                              // bits 6-7 select the ordering table; low bit
#define DOOR_ATTR2_OT_HI            (1 << 7)                              // high bit, the one DOOR_ATTR2_OT_SWITCH changes
#define DOOR_ATTR2_OT_MASK          (DOOR_ATTR2_OT_LO | DOOR_ATTR2_OT_HI) // both clear: DoorSort selects no ordering table
#define DOOR_ATTR2_OT_2             DOOR_ATTR2_OT_LO                      // G.pOt2 at OTZ >> 12
#define DOOR_ATTR2_OT_1_NEAR        DOOR_ATTR2_OT_HI                      // G.pOt1 from entry DOOR_OT_NEAR_ENTRY at OTZ >> 7
#define DOOR_ATTR2_OT_1             DOOR_ATTR2_OT_MASK                    // G.pOt1 at OTZ >> 7
#define DOOR_ATTR2_FRAME_ANIM       (1 << 8)                              // Free / Free2 triangle-wave brightness animation
#define DOOR_ATTR2_OT_SWITCH        (1 << 10)                             // at Ctr2 == Type: clears DOOR_ATTR2_OT_HI if the select is DOOR_ATTR2_OT_1, else sets it
#define DOOR_ATTR2_EXIT_SOUND       (1 << 11)                             // Door_model_set sets Sound_flg, so Door_exit plays the door sound
#define DOOR_ATTR2_BRIGHT_AMBIENT   (1 << 12)                             // ambient back colour 136 instead of 68
#define DOOR_ATTR2_PERSPECTIVE_WARP (1 << 13)                             // scales the vertex z by Sce_work[0] / 256 in the TMD vertex table
#define DOOR_ATTR2_COLOR_ALT        (1 << 14)                             // semi-transparent polygon code 0x36 instead of 0x34
#define DOOR_ATTR2_VLOOP_GATE       (1 << 15)                             // clear in slot 0: Door_move sets Main.Vloop to 0

#define DOOR_ATTR2_COLOR_SHIFT      13                                    // shift that brings DOOR_ATTR2_COLOR_ALT down to the polygon code bit

typedef struct DOOR_WORK
{
    ULONG Be_flg;         // nonzero: Door_Trans draws this slot; set by Door_model_set
    UCHAR Routine_0;      // the layout up to Super_vector is ENEMY_WORK's; not accessed by name
    UCHAR Routine_1;      // not accessed by name
    UCHAR Routine_2;      // not accessed by name
    UCHAR Routine_3;      // not accessed by name
    UCHAR Id;             // door model id, set by Door_model_set
    UCHAR Sc_id;          // not accessed by name
    UCHAR At_obj_no;      // not accessed by name
    UCHAR At_sce_no;      // not accessed by name
    UCHAR Work_no;        // not accessed by name
    UCHAR At_em_no;       // not accessed by name
    USHORT At_em_flg;     // not accessed by name
    ULONG Attribute;      // model attribute word; MODEL_WORK starts here (to pSuper), passed to DoorSort and PresetObjectGT3_neo
    ULONG* pTmd;          // GT3 TMD of the model
    ULONG* pPacket;       // GT3 packet buffer
    ULONG* pTmd2;         // GT4 TMD of the model
    ULONG* pPacket2;      // GT4 packet buffer
    SHORT M[3][3];        // rotation part of a MATRIX, whose t[] is Pos_x/y/z
    SHORT _pad36;         // alignment pad
    LONG Pos_x;           // world position x
    LONG Pos_y;           // world position y
    LONG Pos_z;           // world position z
    SHORT Old_x;          // not accessed by name
    SHORT Old_y;          // not accessed by name
    SHORT Old_z;          // not accessed by name
    SHORT Old_x2;         // not accessed by name
    SHORT Old_y2;         // not accessed by name
    SHORT Old_z2;         // not accessed by name
    USHORT dummy00;       // pad
    USHORT _pad52;        // alignment pad
    MATRIX Workm;         // world transform matrix, rebuilt by Door_Trans each frame
    SHORT Cdir_x;         // rotation angle x
    SHORT Cdir_y;         // rotation angle y
    SHORT Cdir_z;         // rotation angle z
    USHORT dummy01;       // pad
    ULONG Poly_rgb;       // CVECTOR: r, g, b, code
    ULONG* pSuper;        // parent MATRIX
    AT_DATA Atd[4];       // not accessed by name
    UCHAR Tpage;          // not accessed by name
    UCHAR Clut;           // not accessed by name
    UCHAR nFloor;         // not accessed by name
    UCHAR Parts_num;      // not accessed by name
    ULONG* pKan_t_ptr;    // not accessed by name
    SHORT Water;          // not accessed by name
    USHORT Type;          // Ctr2 value that changes the OT select (DOOR_ATTR2_OT_SWITCH)
    ULONG Sca_info;       // not accessed by name
    VOID* pSca_hit_data;  // not accessed by name
    SHORT Sca_old_x;      // not accessed by name
    SHORT Sca_old_z;      // not accessed by name
    MATRIX Super_matrix;  // not accessed by name
    SVECTOR Super_vector; // not accessed by name
    USHORT Attribute2;    // DOOR_ATTR2_* flags
    USHORT Model_no;      // TMD model index
    USHORT Free;          // brightness ramp counter, 0..0x1FF (DOOR_ATTR2_FRAME_ANIM)
    USHORT Free2;         // current brightness, 0..0x100
} DOOR_WORK;

typedef struct DOOR
{
    ULONG* pPrepacket;    // next free packet address; Door_Trans builds two subdivision buffers from here, 0x5000 bytes apart
    ULONG* pTmd_adr;      // model table (TMD header skipped), 0xE words per model
    POLY_GT3* pPackettop; // subdivision packet write position
    DIVPOLYGON3 Divp;     // DivideGT3 subdivision parameters
    ULONG* pEdh_offset;   // not accessed by name
    ULONG* pVb_offset;    // not accessed by name
    USHORT Ctr1;          // triangles DoorSort has processed this frame, culled or not
    USHORT Ctr2;          // per-frame animation counter
    SVECTOR V0;           // saved vertex 0 for DivideGT3
    SVECTOR V1;           // saved vertex 1 for DivideGT3
    SVECTOR V2;           // saved vertex 2 for DivideGT3
    USHORT Sound_flg;     // door-close sound pending flag
    USHORT Div_max;       // not accessed by name
} DOOR;

typedef struct DOOR_INFO
{
    USHORT Sound_size;   // door sound bank size in bytes, at the start of the file
    USHORT Data_size;    // door texture/model data size in bytes
    ULONG Sector_offset; // sector offset of the texture/model data within the file
    UCHAR Sound_sum;     // door sound bank checksum
    UCHAR Data_sum;      // door texture/model data checksum
    USHORT Free;         // pad, 0 in every Dinfo entry
} DOOR_INFO;

typedef struct DOOR_DATA
{
    ULONG pTmd;   // TMD model offset in the file; Door_init relocates it to an absolute pointer
    ULONG pTim;   // TIM texture offset in the file; Door_init relocates it to an absolute pointer
    UCHAR Scd[1]; // door scenario script (Sce.pCScd)
} DOOR_DATA;

typedef struct DOOR_SND_HEAD
{
    UCHAR Edt[0xC30]; // EDT table; the whole block is copied through SND_RAW
    ULONG Vh_offset;  // offset of the VAB header from the block start
    ULONG Pad;        // unused
} DOOR_SND_HEAD;

typedef struct DOOR_EX_LINE
{
    SHORT X;    // screen X position
    SHORT Y;    // screen Y position
    SHORT Idx;  // next character to reveal
    USHORT Cnt; // characters left to reveal
} DOOR_EX_LINE;

typedef struct { UCHAR b[sizeof(DOOR_SND_HEAD)]; } SND_RAW;

typedef union
{
    DOOR_DATA hdr;      // file header view
    UCHAR raw[0x13DB8]; // raw byte view; the size of the largest DOOR*_DO2 file (81,336 bytes)
} DOOR_DATA_BUF;

typedef struct
{
    RCUT rcut;        // clear-sequence camera cut
    LONG dist;        // camera-target distance (XZ)
    SHORT dir;        // camera direction at the start
    USHORT dir_add;   // orbit sweep
    LONG dist_step;   // per-frame distance change
    LONG py_add;      // eye height delta
    LONG ry_add;      // target height delta
    LONG py;          // eye height at the start
    LONG ry;          // target height at the start
    UCHAR cnt;        // frames left in the current phase
    UCHAR cnt_max;    // frames the camera ease runs over, set by Door_ex_init
    UCHAR rno;        // index into pDoor_proc_tbl_ex; Set_door (GAME.C) clears it and polls for 4
    UCHAR flg;        // 0x40 stage hand-over, else bit 0 set if Stage_no != STAGE_6; 0x80 once the first result line is done
    LONG cx;          // orbit centre x
    LONG cz;          // orbit centre z
    ULONG clear_time; // clear time in frames
} DOOR_EX;

typedef struct
{
    UCHAR Time[0x15];   // "clear time" line; digits patched at [0xB..0x12]
    UCHAR Push[0x12];   // "press button" prompt
    UCHAR Line1a[0x1F]; // second line, shown when (Dworkext.flg & 0x1F) == 0
    UCHAR Line1b[0x1E]; // second line, shown when (Dworkext.flg & 0x1F) != 0
} DOOR_EX_MESS;

typedef VOID (*DOOR_PROC)(VOID);
typedef VOID (*EM_TRANS_FUNC)(ENEMY_WORK* pEm);

typedef ULONG DOOR_PACKET_HALF[0x1400];     // half of the prepacket area (0x5000 bytes); the second half is the other display buffer's

extern DOOR_WORK* pDwork[10];

/*
    task entry: calls each handler of pDoor_proc_tbl in order, up to the NULL entry
 */
VOID Door_main(VOID);

/*
    starts the door sequence: loads the door data, sets SYS_DOOR, clears the
    DOOR_WORK slots, maps the door TIM and TMD, resets script task slots 10-13
    and starts event 0 of the door script in slot 10, sets the camera and a
    black background and saves the door parameters in DSce_work
 */
VOID Door_init(VOID);

/*
    task handler: waits for SYS_FADE_OUT to clear, then until script task 10
    ends runs the door script and draws the doors once a frame. Clears
    DSce_work[1] while STAT_DOOR_LOAD is clear and prints the lock message of
    Dtex_type 0x32 or 0x34 while Ctr2 is 0x29-0x103
 */
VOID Door_move(VOID);

/*
    runs each active door script task (slots 10-13) until it yields for this
    frame
 */
VOID Door_scheduler_main(VOID);

/*
    task handler: waits for fade 0 to finish, blacks the screen, plays the door
    sound if Sound_flg is set, sets Main.Vloop to 2, clears SYS_DOOR and ends
    the task
 */
VOID Door_exit(VOID);

#ifdef _DOOR_C_

/*
    draws the doors for this frame: selects the subdivision packet buffer, then
    for each active slot builds the rotation M from Cdir, sets the back colour
    and light matrices, steps the brightness animation, rebuilds Workm from the
    parent matrix and calls DoorSort
 */
static VOID Door_Trans(VOID);

#endif      // _DOOR_C_

/*
    transforms, back-face culls, lights and sorts the triangles of one door
    model into the ordering table; front faces with OTZ below 64 are not linked.
    Subdivides, scales the vertex z and changes the OT select according to the
    Attribute2 flags

    mw         model work of the slot (Attribute to pSuper): packets and polygon colour
    pDoorwork  the door slot; its Attribute2 selects the options above
    Tmd        TMD of the slot's model: vertex, normal and primitive tables
 */
VOID DoorSort(MODEL_WORK* mw, DOOR_WORK* pDoorwork, TMD_MEM* Tmd);

/*
    binds a slot to a TMD model, sets its colour to grey 0x80 and builds its
    packets at pDoor->pPrepacket, advancing that pointer

    pTmpDwork  slot to bind
    Model_no   model index into pDoor->pTmd_adr
 */
VOID Door_model_init(DOOR_WORK* pTmpDwork, ULONG Model_no);

/*
    scene-script opcode handler: fills a DOOR_WORK slot from the
    DOOR_MODEL_SET record at pSce->Data, advances Data past it and initialises
    the slot's model

    pSce     running script task
    returns  SCE_RET_NEXT
 */
ULONG Door_model_set(SCE_TASK* pSce);

/*
    reads the door sound bank from CD, copies its EDT/VH block to
    DOOR_SND_HEAD_ADDR, reopens VAB slot 0 and transfers the sample body to the
    SPU; starts over when the VAB open or the body transfer takes over 180
    frames. Waits for Door_init to map the door data and blacks the background
    once if SYS_FADE_OUT is clear. STAT_DOOR_LOAD is set while it runs
 */
VOID Door_snd_trans(VOID);

/*
    sets STAT_DOOR_LOAD and reads the active door's texture/model data to
    DOOR_DATA_ADDR
 */
VOID Door_texture_load(VOID);

/*
    when COMMON_FLG_252 is clear and at least 7 of ITEM_FLG_248..ITEM_FLG_255
    are set, sets COMMON_FLG_252 and sets the BGM of a list of rooms in stages
    1-3 to track 0x34 with no sub BGM
 */
VOID Bgm_unlock_ck(VOID);

/*
    libgte polygon subdivision, not declared in LIBGTE.H: splits a GT3 into
    smaller GT3 packets

    v0, v1, v2        triangle vertices
    uv0, uv1, uv2     u/v words of the vertices
    rgb0, rgb1, rgb2  vertex colours
    s                 where the packets are written
    ot                ordering-table entry the packets are linked into
    divp              subdivision parameters
    returns           address after the last packet written
 */
u_long* DivideGT3(SVECTOR* v0, SVECTOR* v1, SVECTOR* v2, u_long* uv0, u_long* uv1, u_long* uv2, CVECTOR* rgb0, CVECTOR* rgb1, CVECTOR* rgb2, POLY_GT3* s, u_long* ot, DIVPOLYGON3* divp);

#endif      // DOOR_H
