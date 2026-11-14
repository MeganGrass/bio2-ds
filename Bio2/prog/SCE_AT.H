/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\SCE_AT.H
 */
#ifndef SCE_AT_H
#define SCE_AT_H
#include <LIBGPU.H>
#include "DEF\TYPES.H"
#include "SCE1.H"

struct tagBOX
{
    SHORT X;    // position
    SHORT Z;    // position
    USHORT W;   // width
    USHORT D;   // depth
};

struct tagIN_DOOR_WORK
{
    SHORT Next_pos_x;    // player position after the door
    SHORT Next_pos_y;    // player position after the door
    SHORT Next_pos_z;    // player position after the door
    SHORT Next_cdir_y;   // player direction after the door
    UCHAR Next_stage;    // room id after the door
    UCHAR Next_room;     // room id after the door
    UCHAR Next_cut;      // camera cut after the door
    UCHAR Next_nfloor;   // floor number after the door
    UCHAR Dtex_type;     // door texture type
    UCHAR Door_type;     // door open/close style
    UCHAR Knock_type;    // knock sound type
    UCHAR Key_id;        // Key_flg bit (0x80 set = locked); usage-verified in Sce_Door
    UCHAR Key_type;      // DOOR_KEY_TYPE_* or an item id; usage-verified in Sce_Door
    UCHAR Free;          // padding
};

struct tagSCE_ITEM_DATA
{
    SHORT Data0;    // item id; usage-verified in Hikidashi_entrance
    SHORT Data1;    // special-case value (2 for item 0x1E); usage-verified in Sce_Item
    SHORT Data2;    // taken-flag index into Item_flg/Item_flg2; usage-verified in Sce_Hikidashi
    UCHAR Om_no;    // index of the item's object model; usage-verified in Sce_Hikidashi
    UCHAR Free;     // action flags (bit 0 = ITEM_ACTION_KNEEL); usage-verified in Sce_Item
};

struct tagAOT_DATA
{
    UCHAR Be_flg;        // enabled flags
    UCHAR Ck_bit;        // check bit
    UCHAR Stage_bak;     // saved stage number
    UCHAR Room_bak;      // saved room number
    ULONG Data[44];      // AOT-specific data words
};

/* action-trigger (ATE) work used by the scene at-trigger checks: a main routine and sub routines, the
   selection state, and the menu position and view fields used by the screens it opens. */
struct tagATE
{
    UCHAR Main_rtn;              // main routine state
    UCHAR Sub_rtn0;              // sub-routine state
    UCHAR Sub_rtn1;              // sub-routine state
    UCHAR Sub_rtn2;              // sub-routine state
    UCHAR Sub_rtn3;              // sub-routine state
    UCHAR Sub_rtn4;              // sub-routine state
    UCHAR Sub_rtn5;              // sub-routine state
    CHAR At_no;                  // selected AOT index
    UCHAR Base_pos_no;           // base position number
    UCHAR View_mode;             // view mode
    UCHAR View_rtn;              // view routine state
    UCHAR Bit_no;                // selected flag bit
    UCHAR List_no;               // selected list entry
    UCHAR Win_rtn;               // window routine state
    UCHAR Padd1;                 // padding
    UCHAR Padd2;                 // padding
    SHORT Menu_x;                // menu screen position
    SHORT Menu_y;                // menu screen position
    SHORT Menu_w;                // menu screen size
    SHORT Menu_h;                // menu screen size
    SHORT Y_h;                   // menu row height
    SHORT Pos[4][2];             // menu entry positions
    LONG Viewx;                  // view camera position
    LONG Viewy;                  // view camera position
    LONG Viewz;                  // view camera position
    LONG Gx;                     // view look-at point
    LONG Gy;                     // view look-at point
    UCHAR Stage_no_old;          // saved stage number before the view
    UCHAR Room_no_old;           // saved room number before the view
    UCHAR Cut_no_old;            // saved camera cut before the view
    UCHAR nFloor_old;            // saved floor number before the view
    SHORT Pos_x_old;             // saved player position before the view
    SHORT Pos_y_old;             // saved player position before the view
    SHORT Pos_z_old;             // saved player position before the view
    SHORT Cdir_y_old;            // saved player direction before the view
    POLY_F4 Tview[32][2];        // view-mode selection polygons
    POLY_F4 Point[2];            // selection-marker polygons
    POLY_F4 Bottom[2];           // frame polygons
    POLY_F4 Top[2];              // frame polygons
    LINE_F2 Waku[2][2][4];       // frame outline lines
    LINE_F2 Point2[2][4];        // selection-marker outline lines
    DR_MODE Draw_mode[2];        // GPU draw mode for the menu
    TILE Menu_prim[2];           // menu background tile
    UCHAR Aot_data_be[16];       // enabled flags for CAot_data
    AOT_DATA Aot_data[16][32];   // per-room AOT data
    AOT_DATA CAot_data[32];      // current room's AOT data
    AOT_DATA* pCAot;             // AOT data currently selected
};

struct tagMACRO_TBL
{
    ULONG Offset;     // byte offset into the macro buffer
    USHORT Length;    // entry length
    USHORT Num;       // entry count
};

struct tagMACRO_WORK
{
    USHORT nAt_id;          // entry count
    USHORT nFlg;            // entry count
    USHORT nEvt;            // entry count
    USHORT nIid;            // entry count
    USHORT nMap;            // entry count
    USHORT nFile;           // entry count
    USHORT nImax;           // entry count
    USHORT nIflg;           // entry count
    USHORT nDtex;           // entry count
    USHORT nDtype;          // entry count
    MACRO_TBL* pAt_id;      // table of AOT id macros
    MACRO_TBL* pFlg;        // table of flag macros
    MACRO_TBL* pEvt;        // table of event macros
    MACRO_TBL* pIid;        // table of item id macros
    MACRO_TBL* pMap;        // table of map macros
    MACRO_TBL* pFile;       // table of file macros
    MACRO_TBL* pImax;       // table of max-count macros
    MACRO_TBL* pIflg;       // table of item-flag macros
    MACRO_TBL* pDtex;       // table of door-texture macros
    MACRO_TBL* pDtype;      // table of door-type macros
    MACRO_TBL* pMtbl;       // overall macro table
    UCHAR* pBuff;           // raw macro source buffer
};

// AOT handler (entries of Sce_at_jump_tbl); argument = AOT data part
typedef ULONG (*SCE_AT_FUNC)(VOID* pAot);

extern SCE_AOT* pCAot;                        // AOT currently being handled by an at-trigger function
extern ULONG Old_Fatari;                      // F_atari saved before the hit test, restored by Nothing
extern ULONG Old_Uatari;                      // U_atari saved before the hit test, restored by Nothing
extern SCE_AT_FUNC Sce_at_jump_tbl[15];       // AOT handler table, indexed by SCE_AOT.Id

/*
    tests every registered AOT whose type matches attribute against pEm. AOT type SCE_UNDER is
    tested at pEm's position (sets U_atari); SCE_FRONT is tested 620 units in front (sets F_atari).
    auto_flg selects SCE_MANUAL (action button) or 0: with auto_flg == 0, every hit's handler is
    called and 0 is returned; with auto_flg != 0, only the first hit with a nonzero Id is handled
    and its result is returned.
*/
ULONG Sce_at_check(ENEMY_WORK* pEm, ULONG attribute, ULONG auto_flg);

/*
    undoes the atari values set by the hit test (AOT 0x00).
*/
ULONG Nothing(VOID* pAot);

/*
    door (AOT 0x01): starts the door demo if the door is already unlocked, otherwise tries to
    unlock it with the required key.
*/
ULONG Sce_Door(VOID* pAot);

/*
    front function for Sce_Door: decrements the used key and, once it runs out, asks whether
    to discard it.
*/
VOID Key_lost(VOID);

/*
    item pickup (AOT 0x02): returns 1 if the player picks it up with an animation (Free bit
    ITEM_ACTION_KNEEL), 0 if the status screen opens directly.
*/
ULONG Sce_Item(VOID* pAot);

/*
    no action (AOT 0x03).
*/
ULONG Sce_Normal(VOID* pAot);

/*
    shows a message (AOT 0x04): Data0 is the message number, Data1 the attribute (+0x300),
    Data2 the mode.
*/
ULONG Sce_Message(VOID* pAot);

/*
    starts a script event (AOT 0x05) on task level Data0, using the byte at offset 3 as the
    event number.
*/
ULONG Sce_Event(VOID* pAot);

/*
    changes a flag bit (AOT 0x06): Data0 selects the flag table, Data1 the bit number, Data2
    turns it on or off.
*/
ULONG Sce_Flg_chg(VOID* pAot);

/*
    sets the water depth of the checked work (AOT 0x07).
*/
ULONG Sce_Water(VOID* pAot);

/*
    moves the checked work by (Data0, Data1, Data2) (AOT 0x08).
*/
ULONG Sce_Move(VOID* pAot);

/*
    typewriter (AOT 0x09): starts Save_entrance as the back function.
*/
ULONG Sce_Save(VOID* pAot);

/*
    back function for Sce_Save: asks whether to save if an ink ribbon (item 0x1E) is carried.
*/
VOID Save_entrance(VOID);

/*
    item box (AOT 0x0A): Data0 is the lid object model, Data1 the tpage; starts
    Item_box_entrance as the back function.
*/
ULONG Sce_Itembox(VOID* pAot);

/*
    back function for Sce_Itembox: opens the item box lid by rotating its object model, then
    starts the status screen in item box mode.
*/
VOID Item_box_entrance(VOID);

/*
    damages the checked work by Data1 (AOT 0x0B); Data0 is the damage type. Knocks the work
    away from the AOT centre and rumbles the pad.
*/
ULONG Sce_Damage(VOID* pAot);

/*
    opens the status screen (AOT 0x0C).
*/
ULONG Sce_Status(VOID* pAot);

/*
    locked drawer or desk (AOT 0x0D): Data0 is the Key_flg bit that unlocks it, Data1 the
    index of the item AOT inside, Data2 the close-up camera cut.
*/
ULONG Sce_Hikidashi(VOID* pAot);

/*
    front function for Sce_Hikidashi: cases 1-2 ask whether to use the key and consume it;
    cases 0x23 and up wait through the camera close-up, then open the status screen on the
    item inside (5) or close the drawer again (4).
*/
VOID Hikidashi_entrance(VOID);

/*
    opens a window (AOT 0x0E); the window number is byte 2 times 16 plus byte 0.
*/
ULONG Sce_Windows(VOID* pAot);

/*
    runs the per-frame AOT checks for the player, every live enemy, every active object model
    and the partner. The player also gets a manual check while the inspect status is on; each
    owner's water flag is reset before its check so a stale flag can't survive into the next
    frame.
*/
VOID Sce_at(VOID);

/*
    returns the water depth of the first water AOT (Id SCE_WATER) containing (Pos_x, Pos_z),
    or 0.
*/
LONG Water_ck(LONG Pos_x, LONG Pos_z);

/*
    returns the floor (sound) type at (check_x, check_z) on floor nfloor, scanning the room's
    floor table backwards; defaults to 0x1D.
*/
UCHAR Floor_check(LONG check_x, LONG check_z, ULONG nfloor);

#endif // SCE_AT_H
