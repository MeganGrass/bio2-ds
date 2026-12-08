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

#include "DEF\TYPES.H"
#include "MD_SUB.H"

// cut region record of the room's pVcut table (Ccut_search, Cut_check, Hit_ck_point4).
// the records sharing one Fcut are contiguous: Cut_check skips the first and treats the
// following ones as camera switch regions
struct tagVCUT
{
    UCHAR Be_flg;   // Cut_check ignores a switch region while this is zero
    UCHAR nFloor;   // player floor the switch region applies to, 0xFF for all floors
    UCHAR Fcut;     // cut number the record belongs to
    UCHAR Tcut;     // cut switched to when the player is inside the region
    SHORT Xz[4][2]; // region quad, x/z pairs
};

// light setup for one room cut, stored in the room's light table
struct tagLIGHT_CUT_DATA
{
    UCHAR Mag;         // scale applied to every normalised light direction (negated)
    UCHAR Mode[3];     // per-light mode: 0 = point light, else fixed direction
    UCHAR Col[3][3];   // per-light RGB colour
    UCHAR Ambient[3];  // ambient RGB colour
    SHORT Pos[3][3];   // per-light position (point mode) or direction (fixed mode)
    USHORT L[3];       // per-light falloff distance (point mode)
};

// Room block (G.pRoom->pRbj): word 0 = byte offset of the entry table from pRbj,
// word 1 = entry count. Each 8-byte entry is one block: Data_ofs points at the
// block flags word (kan_t_ptr = that + 4), Seq_ofs at the sequence data.
struct tagRBJ_ENTRY
{
    ULONG Data_ofs; // byte offset of the block flags word (kan_t_ptr = that + 4)
    ULONG Seq_ofs;  // byte offset of the block's sequence data
};

// one object model's entry in the room's link info table (ROOM_WORK.pOmodel)
struct tagMODEL_LINK_INFO
{
    ULONG* Tim_adr;     // TIM (texture) address for the room object model
    ULONG* Tmd_adr;     // TMD (mesh) address for the room object model
};

// header of the loaded room file (RDT) at G.pRoom: counts, then offsets that Set_room turns
// into pointers
struct tagROOM_WORK
{
    UCHAR nSprite;                     // sprite count of the current cut (set by Psp_set)
    UCHAR nCut;                        // camera cut count
    UCHAR nOmodel;                     // object-model count
    UCHAR nItem;                       // no access by name found
    UCHAR nDoor;                       // no access by name found
    UCHAR nRoom_at;                    // no access by name found
    UCHAR Reverb_lv;                   // reverb level (SND.C)
    UCHAR nSprite_max;                 // sprite capacity reserved by Psp_init0/1
    ULONG* pEdt0;                      // room sound EDT table (SND.C)
    ULONG* pVh0;                       // room VAB header
    ULONG* pVb0;                       // room VAB body
    ULONG padd0;                       // no access by name found
    ULONG padd1;                       // no access by name found
    ULONG* pRbj_end;                   // no access by name found
    ULONG* pSca;                       // collision (SCA) data
    RCUT* pRcut;                       // camera-cut record table
    VCUT* pVcut;                       // camera switch region table
    LIGHT_CUT_DATA* pLight;            // light-cut data table
    struct tagMODEL_LINK_INFO* pOmodel; // object-model link info table
    SHORT* pFloor;                     // floor table
    SHORT* pBlock;                     // block table: count, then 6-halfword records (ROOT_CK.C)
    UCHAR* pMessage;                   // message text table
    UCHAR* pMessage_sub;               // message text table MOJIDISP.C uses for the alternate data set
    ULONG* pScrl;                      // scrolling background image data (MAIN.C)
    SHORT* pScdx;                      // room script run once by Sce_scheduler_set
    SHORT* pScd;                       // room script run by Sce_scheduler_set and Sce_scheduler
    ULONG* pEsp_hed;                   // ESP (effect sprite) header table
    ULONG* pEsp_end;                   // end pointer passed to Esp_data_set0
    ULONG* pEsp_tim;                   // ESP TIM table
    ULONG* pEsp_tim_end;               // end pointer passed to Esp_data_set1
    ULONG* pRbj;                       // RBJ (room motion) data
    RCUT Cut[1];                       // first camera-cut record
};

typedef struct tagMODEL_LINK_INFO MODEL_LINK_INFO;
typedef struct tagRBJ_ENTRY RBJ_ENTRY;

// enemy routine, called as G.pEnemy[Id + 0x12](pEm): indexing past pEnemy[34] reaches
// G.Em_move_tbl[Id - 0x10]
typedef VOID (*EM_ROUTINE)(ENEMY_WORK* pEm);

extern ULONG* Rdt_tbl[7];    // RDT table: 7 pointers, indexed by stage, to Rdt_tbl1..7

/*
    load the current save-data room: reset enemy, status and work state,
    switch player character if needed, reload the stage font on a stage
    change, read the RDT file, relocate its internal pointers, and set up
    the cut, effects, sound, player, scripts, motions, sprites and enemies
 */
VOID Set_room(VOID);

/*
    load the current stage overlay, start its task at level 2 and set the
    free-work area base past it
 */
VOID Set_stage(VOID);

/*
    compact the room's RBJ data (nothing if pRbj is null): drop each entry
    whose Rbj_set_flg bit is set (the flag is shifted left once per entry,
    so bit 31 is entry 0), rewrite the entry table after the kept data,
    slide the data from pEdt0 up to pVb0 down to close the gap, adjust
    pEdt0, pVh0 and pFree_work, and call Snd_sys_pset
 */
VOID Replace_rdt(VOID);

/*
    call each live enemy's routine once (EM_TYPE_STOP_FLG and STOP_ENEMY_MOVE
    cleared for the duration, then restored); if its Timer0 was nonzero,
    set Routine_0 to 4 with Routine_1, Move_no and Sce_flg taken from
    Timer0 and Timer1, and call it again
 */
VOID Em_init_move(VOID);

#endif // ROOM_H
