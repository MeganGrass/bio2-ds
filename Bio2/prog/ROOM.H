/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\ROOM.H
 */

#ifndef ROOM_H
#define ROOM_H

#include <LIBGPU.H>
#include "DEF\TYPES.H"
#include "MAIN.H"
#include "MD_SUB.H"
#include "SCE0.H"
#include "SUB.H"

// Room block (G.pRoom->pRbj): word 0 = byte offset of the entry table from pRbj,
// word 1 = entry count. Each 8-byte entry is one block: Data_ofs points at the
// block flags word (kan_t_ptr = that + 4), Seq_ofs at the sequence data.
struct tagRBJ_ENTRY
{
    ULONG Data_ofs; // byte offset of the block flags word (kan_t_ptr = that + 4)
    ULONG Seq_ofs;  // byte offset of the block's sequence data
};
typedef struct tagRBJ_ENTRY RBJ_ENTRY;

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
    MODEL_LINK_INFO* pOmodel;          // object-model link info table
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

// BLOCK_DATA, FLOOR_DATA and LIGHT_DATA are not used by any code in the tree.
struct tagBLOCK_DATA
{
    UCHAR Disp_flg;
    UCHAR Dir;
    UCHAR Sel;
    UCHAR Sel_bit;
    CHAR Be_flg[16];
    SHORT Pos_x[16][2];
    SHORT Pos_z[16][2];
    USHORT Dir_bit[16];
    USHORT Abut[16];
    CHAR Main_rtn;
    CHAR Routine_0;
    CHAR Routine_1;
    CHAR Routine_2;
    USHORT Header;
    USHORT Dummy;
    USHORT Clut_id;
    LONG Viewx;
    LONG Viewy;
    LONG Viewz;
    LONG Gx;
    LONG Gy;
    UCHAR BIts[16];
    USHORT Io_buff[98];
    POLY_F4 Area[16];
    LINE_F2 Waku[4];
};

struct tagFLOOR_DATA
{
    UCHAR Disp_flg;
    UCHAR Sel;
    UCHAR Dir;
    CHAR Be_flg[16];
    SHORT Pos_x[16][2];
    SHORT Pos_z[16][2];
    USHORT Size_x[16];
    USHORT Size_z[16];
    USHORT Se_no[16];
    USHORT Floor_height[16];
    USHORT Header;
    USHORT Io_buff[98];
    USHORT Clut_id;
    CHAR Main_rtn;
    CHAR Routine_0;
    CHAR Routine_1;
    UCHAR Dummy00;
    USHORT Dummy01;
    LONG Viewx;
    LONG Viewy;
    LONG Viewz;
    LONG Gx;
    LONG Gy;
    POLY_F4 Area[16];
    LINE_F2 Waku[4];
};

struct tagLIGHT_DATA
{
    CHAR Main_rtn;
    UCHAR Mode;
    UCHAR Disp_flg;
    UCHAR Input_mode;
    UCHAR Timer1;
    UCHAR Timer2;
    UCHAR Copy_no;
    UCHAR dm0;
    UCHAR Cur_0;
    UCHAR Cur_1;
    UCHAR Cur_2;
    UCHAR Cur_3;
    UCHAR Rtn_0;
    UCHAR Rtn_1;
    UCHAR Rtn_2;
    UCHAR Rtn_3;
    SHORT Add;
    USHORT dm01;
    LONG Viewx;
    LONG Viewy;
    LONG Viewz;
    LONG Gx;
    LONG Gy;
    LIGHT_CUT_DATA* pCut;
    POLY_F4 Dispwin[2];
    POLY_F4 Mainpwin[2];
    POLY_F4 Point[4][2];
    POLY_F4 Subwin[4][2];
    POLY_F4 Colwin[3][2];
    DR_MODE Draw_mode[2];
};

// base of the free work area: the stage overlay loads at RDTFile, and Set_stage sets
// pFree_work_head just past its size rounded up to a word
#define Free_work_base ((UCHAR*)RDTFile)

extern USHORT Rdt_tbl1[30];  // ROOMxxxx_RDT names (FILECODE.H), room list 1
extern USHORT Rdt_tbl2[28];  // ROOMxxxx_RDT names (FILECODE.H), room list 2
extern USHORT Rdt_tbl3[16];  // ROOMxxxx_RDT names (FILECODE.H), room list 3
extern USHORT Rdt_tbl4[20];  // ROOMxxxx_RDT names (FILECODE.H), room list 4
extern USHORT Rdt_tbl5[12];  // ROOMxxxx_RDT names (FILECODE.H), room list 5
extern USHORT Rdt_tbl6[24];  // ROOMxxxx_RDT names (FILECODE.H), room list 6
extern USHORT Rdt_tbl7[8];   // ROOMxxxx_RDT names (FILECODE.H), room list 7
extern ULONG* Rdt_tbl[7];    // RDT table: 7 pointers, indexed by stage, to Rdt_tbl1..7
extern UCHAR Room_set_task_wait; // Set_room sleeps while this is nonzero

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
    call each live enemy's routine once (Type bit 15 and Stop_flg bit 29
    cleared for the duration, then restored); if its Timer0 was nonzero,
    set Routine_0 to 4 with Routine_1, Move_no and Sce_flg taken from
    Timer0 and Timer1, and call it again
 */
VOID Em_init_move(VOID);

#endif // ROOM_H
