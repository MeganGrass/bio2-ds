/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\ROOM.H
 */

#ifndef ROOM_H
#define ROOM_H

#include "TYPES.H"

#define FLOOR_REC_OFF       (1 << 7)    // floor record flag word (+10): record skipped by Floor_check; Flr_set clears or sets it
#define FLOOR_REC_NO_MASK   0x7F        // floor record flag word (+10): floor number

#define RoomFile(stage, room)       (((SHORT*)Rdt_tbl[stage])[room])    // RDT file number of a room in a stage

#define RBJ_PLAYER                  0x1         // RBJ target mask: the player
#define RBJ_ENEMY                   0x1         // RBJ target mask, shifted past the player bits: the next enemy slot
#define RBJ_CH_PL0                  0x1         // RBJ target mask, extra battle: Leon or Chris as the player
#define RBJ_CH_PL1                  0x2         // RBJ target mask, extra battle: Claire or Ada as the player
#define RBJ_4TH_SURVIVOR            0x80000000  // RBJ target mask: the player in the 4th survivor game

typedef struct RCUT
{
    USHORT end_flg; // not used
    USHORT ViewR;   // focal length in pixels, 7 fraction bits (FOCAL_LEN, FOCAL_PIXELS)
    LONG View_p[3]; // camera position
    LONG View_r[3]; // camera look-at point
    ULONG* pSp;     // background sprite group (Set_room turns the file offset into an address)
} RCUT;

// after RCUT: EM_SUB.H reaches MD_SUB.H, which uses it
#include "EM_SUB.H"

typedef struct VCUT
{
    UCHAR Be_flg;   // Cut_check skips the region while 0
    UCHAR nFloor;   // player floor the region applies to, 0xFF = all floors
    UCHAR Fcut;     // cut the record belongs to; the records of one Fcut are contiguous
    UCHAR Tcut;     // cut switched to when the player is inside the region
    SHORT Xz[4][2]; // region quad, x/z pairs
} VCUT;

typedef struct LIGHT_CUT_DATA
{
    UCHAR Mag;        // scale of every normalised light direction (negated)
    UCHAR Mode[3];    // per light: 0 = point light, else fixed direction
    UCHAR Col[3][3];  // per light RGB colour
    UCHAR Ambient[3]; // ambient RGB colour
    SHORT Pos[3][3];  // per light position (point) or direction (fixed)
    USHORT L[3];      // per light falloff distance (point)
} LIGHT_CUT_DATA;

typedef struct RBJ_ENTRY
{
    ULONG Data_ofs; // offset from pRbj of a target mask word, followed by the kan table
    ULONG Seq_ofs;  // offset from pRbj of the sequence table
} RBJ_ENTRY;

typedef struct MODEL_LINK_INFO
{
    ULONG* Tim_adr; // TIM (texture) of the room object model
    ULONG* Tmd_adr; // TMD (mesh) of the room object model
} MODEL_LINK_INFO;

typedef struct ROOM_WORK
{
    UCHAR nSprite;                   // sprite count of the current cut (set by Psp_set)
    UCHAR nCut;                      // camera cut count
    UCHAR nOmodel;                   // object model count
    UCHAR nItem;                     // not used
    UCHAR nDoor;                     // not used
    UCHAR nRoom_at;                  // not used
    UCHAR Reverb_lv;                 // reverb level
    UCHAR nSprite_max;               // sprite capacity reserved by Psp_init0 and Psp_init1
    ULONG* pEdt0;                    // room sound EDT table
    ULONG* pVh0;                     // room VAB header
    ULONG* pVb0;                     // room VAB body
    ULONG padd0;                     // not used
    ULONG padd1;                     // not used
    ULONG* pRbj_end;                 // not used
    ULONG* pSca;                     // collision rectangles (SCA)
    RCUT* pRcut;                     // camera cut records
    VCUT* pVcut;                     // camera switch regions
    LIGHT_CUT_DATA* pLight;          // light data per cut
    struct MODEL_LINK_INFO* pOmodel; // object model link info
    SHORT* pFloor;                   // floor table
    SHORT* pBlock;                   // area count at halfword 0; 6-halfword records from 2: x0 z0 x1 z1, neighbour mask at 5
    UCHAR* pMessage;                 // message text table
    UCHAR* pMessage_sub;             // message text table of the alternate data set
    ULONG* pScrl;                    // scrolling background image
    SHORT* pScdx;                    // script run once by Sce_scheduler_set
    SHORT* pScd;                     // main room script
    ULONG* pEsp_hed;                 // ESP (effect sprite) header table
    ULONG* pEsp_end;                 // end pointer for Esp_data_set0
    ULONG* pEsp_tim;                 // ESP TIM table
    ULONG* pEsp_tim_end;             // end pointer for Esp_data_set1
    ULONG* pRbj;                     // RBJ (room motion) data
    RCUT Cut[1];                     // camera cut records, header ends here
} ROOM_WORK;

typedef VOID (*EM_ROUTINE)(ENEMY_WORK* pEm);

extern ULONG* Rdt_tbl[7];

/*
    loads the room of G.SaveData (Stage_no, Room_no, Cut_no) at pFree_work_head: resets
    enemy, object and status state, switches the player character when
    SaveData.Change_player differs, reloads the stage font on a stage change,
    reads the RDT, relocates its pointers, then sets up the cut, effects,
    sound, player, scripts, motions, sprites and enemies
 */
VOID Set_room(VOID);

/*
    loads the stage overlay of SaveData.Stage_no into task slot TASK_AUX and
    sets pFree_work_head after it, 4-byte aligned
 */
VOID Set_stage(VOID);

/*
    drops the room's RBJ entries whose Rbj_set_flg bit is set (bit 31 is entry
    0), compacts the kept data and entry table, slides the EDT and VAB header
    (pEdt0 up to pVb0) down over the gap, adjusts pEdt0, pVh0 and pFree_work,
    then calls Snd_sys_pset. does nothing when pRbj is null. run by the
    Rbj_reset script command
 */
VOID Replace_rdt(VOID);

/*
    runs the init routine of every enabled enemy, with EM_TYPE_STOP_FLG and
    STOP_EM cleared meanwhile. an enemy whose Timer0 is nonzero then gets
    Routine_0 = PL_R0_SCENARIO, Routine_1 = (Timer0 >> 8) - 1 (the PLC_MOTION
    Routine_1), Move_no = Timer0 low byte and Sce_flg = Timer1, and its routine
    runs a second time
 */
VOID Em_init_move(VOID);

#endif      // ROOM_H
