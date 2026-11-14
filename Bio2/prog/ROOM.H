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

// Counts and pointers for the room currently loaded: sprite and cut totals, and the floor, light and
// block tables read from the room file.
struct tagROOM_WORK
{
    UCHAR nSprite;                     // sprite count
    UCHAR nCut;                        // camera cut count
    UCHAR nOmodel;                     // object-model count
    UCHAR nItem;                       // item count
    UCHAR nDoor;                       // door count
    UCHAR nRoom_at;                    // room-at (aiwork) count
    UCHAR Reverb_lv;                   // SPU reverb level for this room
    UCHAR nSprite_max;                 // maximum sprite count
    ULONG* pEdt0;                      // enemy init-data table
    ULONG* pVh0;                       // VAB header table
    ULONG* pVb0;                       // VAB body table
    ULONG padd0;                       // unused
    ULONG padd1;                       // unused
    ULONG* pRbj_end;                   // one past the end of the RBJ block data
    ULONG* pSca;                       // scare (fixed camera trigger) table
    RCUT* pRcut;                       // camera-cut record table
    VCUT* pVcut;                       // camera-cut vision table
    LIGHT_CUT_DATA* pLight;            // light-cut data table
    MODEL_LINK_INFO* pOmodel;          // object-model link info table
    SHORT* pFloor;                     // floor table
    SHORT* pBlock;                     // block table
    UCHAR* pMessage;                   // message text table
    UCHAR* pMessage_sub;               // secondary message text table
    ULONG* pScrl;                      // scroll (background layer) table
    SHORT* pScdx;                      // SCD execution table
    SHORT* pScd;                       // SCD (room script) code
    ULONG* pEsp_hed;                   // ESP (effect sprite) header table
    ULONG* pEsp_end;                   // one past the end of the ESP header table
    ULONG* pEsp_tim;                   // ESP TIM table
    ULONG* pEsp_tim_end;               // one past the end of the ESP TIM table
    ULONG* pRbj;                       // RBJ (room block) data
    RCUT Cut[1];                       // first camera-cut record
};

// Block (floor-switch) work: display/selection state, per-sub-block flags, and the polygon
// areas and wireframe used to draw and hit-test each sub-block.
struct tagBLOCK_DATA
{
    UCHAR Disp_flg;         // display flag
    UCHAR Dir;              // facing direction
    UCHAR Sel;              // currently selected sub-block
    UCHAR Sel_bit;          // selected sub-block as a bitmask
    CHAR Be_flg[16];        // per-sub-block behaviour flags
    SHORT Pos_x[16][2];     // per-sub-block X position (start, end)
    SHORT Pos_z[16][2];     // per-sub-block Z position (start, end)
    USHORT Dir_bit[16];     // per-sub-block direction bitmask
    USHORT Abut[16];        // per-sub-block adjacency bitmask
    CHAR Main_rtn;          // main routine index
    CHAR Routine_0;         // routine sub-state, byte 0
    CHAR Routine_1;         // routine sub-state, byte 1
    CHAR Routine_2;         // routine sub-state, byte 2
    USHORT Header;          // RDT header index
    USHORT Dummy;           // unused
    USHORT Clut_id;         // CLUT id for the block texture
    LONG Viewx;             // view-space X
    LONG Viewy;             // view-space Y
    LONG Viewz;             // view-space Z
    LONG Gx;                // room-space X
    LONG Gy;                // room-space Y (actually Z in room space)
    UCHAR BIts[16];         // per-sub-block bit flags
    USHORT Io_buff[98];     // RDT block I/O buffer
    POLY_F4 Area[16];       // per-sub-block flat-shaded hit-test quad
    LINE_F2 Waku[4];        // outline wireframe
};

// Floor work: display/selection state, per-sub-floor flags and size, and the polygon
// areas and wireframe used to draw and hit-test each sub-floor.
struct tagFLOOR_DATA
{
    UCHAR Disp_flg;             // display flag
    UCHAR Sel;                  // currently selected sub-floor
    UCHAR Dir;                  // facing direction
    CHAR Be_flg[16];            // per-sub-floor behaviour flags
    SHORT Pos_x[16][2];         // per-sub-floor X position (start, end)
    SHORT Pos_z[16][2];         // per-sub-floor Z position (start, end)
    USHORT Size_x[16];          // per-sub-floor X size
    USHORT Size_z[16];          // per-sub-floor Z size
    USHORT Se_no[16];           // per-sub-floor sound-effect number
    USHORT Floor_height[16];    // per-sub-floor height
    USHORT Header;              // RDT header index
    USHORT Io_buff[98];         // RDT floor I/O buffer
    USHORT Clut_id;             // CLUT id for the floor texture
    CHAR Main_rtn;              // main routine index
    CHAR Routine_0;             // routine sub-state, byte 0
    CHAR Routine_1;             // routine sub-state, byte 1
    UCHAR Dummy00;              // unused
    USHORT Dummy01;             // unused
    LONG Viewx;                 // view-space X
    LONG Viewy;                 // view-space Y
    LONG Viewz;                 // view-space Z
    LONG Gx;                    // room-space X
    LONG Gy;                    // room-space Y (actually Z in room space)
    POLY_F4 Area[16];           // per-sub-floor flat-shaded hit-test quad
    LINE_F2 Waku[4];            // outline wireframe
};

// Light (room lighting) work: mode/state, per-point colour values, and the window and
// colour-swatch polygons used to draw the config-screen light editor.
struct tagLIGHT_DATA
{
    CHAR Main_rtn;               // main routine index
    UCHAR Mode;                  // light edit mode
    UCHAR Disp_flg;              // display flag
    UCHAR Input_mode;            // pad input mode
    UCHAR Timer1;                // state timer 1
    UCHAR Timer2;                // state timer 2
    UCHAR Copy_no;               // light slot being copied from
    UCHAR dm0;                   // unused
    UCHAR Cur_0;                 // cursor position 0
    UCHAR Cur_1;                 // cursor position 1
    UCHAR Cur_2;                 // cursor position 2
    UCHAR Cur_3;                 // cursor position 3
    UCHAR Rtn_0;                 // routine sub-state 0
    UCHAR Rtn_1;                 // routine sub-state 1
    UCHAR Rtn_2;                 // routine sub-state 2
    UCHAR Rtn_3;                 // routine sub-state 3
    SHORT Add;                   // cursor step
    USHORT dm01;                 // unused
    LONG Viewx;                  // view-space X
    LONG Viewy;                  // view-space Y
    LONG Viewz;                  // view-space Z
    LONG Gx;                     // room-space X
    LONG Gy;                     // room-space Y (actually Z in room space)
    LIGHT_CUT_DATA* pCut;        // light-cut data for the current point
    POLY_F4 Dispwin[2];          // display window polygons
    POLY_F4 Mainpwin[2];         // main point window polygons
    POLY_F4 Point[4][2];         // per-point colour swatch polygons
    POLY_F4 Subwin[4][2];        // per-point sub-window polygons
    POLY_F4 Colwin[3][2];        // RGB colour-bar polygons
    DR_MODE Draw_mode[2];        // draw mode for each display buffer
};

// Free work area, used here as the font TIM load buffer (Set_room): the free-work area
// starts at the stage overlay base and runs through the aligned stage size (Set_stage).
#define Free_work_base ((UCHAR*)RDTFile)

extern USHORT Rdt_tbl1[30];  // ROOMxxxx_RDT names (FILECODE.H), room list 1
extern USHORT Rdt_tbl2[28];  // ROOMxxxx_RDT names (FILECODE.H), room list 2
extern USHORT Rdt_tbl3[16];  // ROOMxxxx_RDT names (FILECODE.H), room list 3
extern USHORT Rdt_tbl4[20];  // ROOMxxxx_RDT names (FILECODE.H), room list 4
extern USHORT Rdt_tbl5[12];  // ROOMxxxx_RDT names (FILECODE.H), room list 5
extern USHORT Rdt_tbl6[24];  // ROOMxxxx_RDT names (FILECODE.H), room list 6
extern USHORT Rdt_tbl7[8];   // ROOMxxxx_RDT names (FILECODE.H), room list 7
extern ULONG* Rdt_tbl[7];    // RDT table: 7 pointers, indexed by stage, to Rdt_tbl1..7
extern UCHAR Room_set_task_wait; // wait flag polled by Set_room's Task_sleep loop

/*
    load the current save-data room: reset enemy, status and work state,
    switch player character if needed, read the RDT file, relocate its
    internal pointers, and start the room's scripts and enemies
 */
VOID Set_room(VOID);

/*
    load the current stage overlay and set the free-work area base past it
 */
VOID Set_stage(VOID);

/*
    compact the RBJ block table, dropping entries cleared by Rbj_set_flg,
    and slide the room data that follows down to close the gap
 */
VOID Replace_rdt(VOID);

/*
    run each enemy's init routine once, suspending timer0-driven enemies
    without letting the global stop flag mask their own init call
 */
VOID Em_init_move(VOID);

#endif // ROOM_H
