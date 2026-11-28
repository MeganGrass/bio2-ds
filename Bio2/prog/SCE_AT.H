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
    SHORT X;    // corner X (smallest)
    SHORT Z;    // corner Z (smallest)
    USHORT W;   // width
    USHORT D;   // depth
};

struct tagIN_DOOR_WORK
{
    SHORT Next_pos_x;    // player position after the door
    SHORT Next_pos_y;    // player position after the door
    SHORT Next_pos_z;    // player position after the door
    SHORT Next_cdir_y;   // player direction after the door
    UCHAR Next_stage;    // stage after the door (GAME.C takes it modulo 9)
    UCHAR Next_room;     // room number after the door
    UCHAR Next_cut;      // camera cut after the door
    UCHAR Next_nfloor;   // floor number after the door
    UCHAR Dtex_type;     // door texture type (Dinfo index)
    UCHAR Door_type;     // door style DOOR_*, bit 7 = DOOR_NOBU2
    UCHAR Knock_type;    // not read by any C code in Bio2
    UCHAR Key_id;        // bit 7: needs unlocking; bits 0-5: Key_flg bit that records it unlocked
    UCHAR Key_type;      // DOOR_KEY_TYPE_* or the item id of the key
    UCHAR Free;          // padding
};

struct tagSCE_ITEM_DATA
{
    SHORT Data0;    // item id
    SHORT Data1;    // item count (Sce_Item forces 2 for item 0x1E under SYS_ALT_DATA_SET)
    SHORT Data2;    // taken-flag index into Item_flg/Item_flg2
    UCHAR Om_no;    // index of the item's object model
    UCHAR Free;     // action flags (bit 0 = ITEM_ACTION_KNEEL)
};

// used only inside ATE, which no code in Bio2 uses
struct tagAOT_DATA
{
    UCHAR Be_flg;
    UCHAR Ck_bit;
    UCHAR Stage_bak;
    UCHAR Room_bak;
    ULONG Data[44];
};

// no code in Bio2 uses this struct
struct tagATE
{
    UCHAR Main_rtn;
    UCHAR Sub_rtn0;
    UCHAR Sub_rtn1;
    UCHAR Sub_rtn2;
    UCHAR Sub_rtn3;
    UCHAR Sub_rtn4;
    UCHAR Sub_rtn5;
    CHAR At_no;
    UCHAR Base_pos_no;
    UCHAR View_mode;
    UCHAR View_rtn;
    UCHAR Bit_no;
    UCHAR List_no;
    UCHAR Win_rtn;
    UCHAR Padd1;
    UCHAR Padd2;
    SHORT Menu_x;
    SHORT Menu_y;
    SHORT Menu_w;
    SHORT Menu_h;
    SHORT Y_h;
    SHORT Pos[4][2];
    LONG Viewx;
    LONG Viewy;
    LONG Viewz;
    LONG Gx;
    LONG Gy;
    UCHAR Stage_no_old;
    UCHAR Room_no_old;
    UCHAR Cut_no_old;
    UCHAR nFloor_old;
    SHORT Pos_x_old;
    SHORT Pos_y_old;
    SHORT Pos_z_old;
    SHORT Cdir_y_old;
    POLY_F4 Tview[32][2];
    POLY_F4 Point[2];
    POLY_F4 Bottom[2];
    POLY_F4 Top[2];
    LINE_F2 Waku[2][2][4];
    LINE_F2 Point2[2][4];
    DR_MODE Draw_mode[2];
    TILE Menu_prim[2];
    UCHAR Aot_data_be[16];
    AOT_DATA Aot_data[16][32];
    AOT_DATA CAot_data[32];
    AOT_DATA* pCAot;
};

// no code in Bio2 uses this struct
struct tagMACRO_TBL
{
    ULONG Offset;
    USHORT Length;
    USHORT Num;
};

// no code in Bio2 uses this struct
struct tagMACRO_WORK
{
    USHORT nAt_id;
    USHORT nFlg;
    USHORT nEvt;
    USHORT nIid;
    USHORT nMap;
    USHORT nFile;
    USHORT nImax;
    USHORT nIflg;
    USHORT nDtex;
    USHORT nDtype;
    MACRO_TBL* pAt_id;
    MACRO_TBL* pFlg;
    MACRO_TBL* pEvt;
    MACRO_TBL* pIid;
    MACRO_TBL* pMap;
    MACRO_TBL* pFile;
    MACRO_TBL* pImax;
    MACRO_TBL* pIflg;
    MACRO_TBL* pDtex;
    MACRO_TBL* pDtype;
    MACRO_TBL* pMtbl;
    UCHAR* pBuff;
};

// AOT handler (entries of Sce_at_jump_tbl); argument = AOT data part
typedef ULONG (*SCE_AT_FUNC)(VOID* pAot);

extern SCE_AOT* pCAot;                        // AOT currently being handled by an at-trigger function
extern ULONG Old_Fatari;                      // F_atari saved before the hit test, restored by Nothing
extern ULONG Old_Uatari;                      // U_atari saved before the hit test, restored by Nothing
extern SCE_AT_FUNC Sce_at_jump_tbl[15];       // AOT handler table, indexed by SCE_AOT.Id

/*
    tests every registered AOT whose Type shares a bit with attribute, on pEm's floor, against
    pEm (also stored in G.pEm). SCE_UNDER AOTs are tested at pEm's position (sets U_atari);
    SCE_FRONT ones 620 units in front (sets F_atari). auto_flg selects SCE_MANUAL (action
    button) or 0: with auto_flg == 0, every hit's handler is called and 0 is returned; with
    auto_flg != 0, only the first hit with a nonzero Id is handled and its result is returned.
*/
ULONG Sce_at_check(ENEMY_WORK* pEm, ULONG attribute, ULONG auto_flg);

/*
    undoes the atari values set by the hit test (AOT 0x00).
*/
ULONG Nothing(VOID* pAot);

/*
    door (AOT 0x01): starts the door demo if the door needs no key or is already unlocked.
    otherwise unlocks it (without entering) when it opens from this side or the player has the
    key, or shows the locked message. does nothing while the player stands on an object model,
    and only shows message 8 while a live partner has bit 0x2000 set in Free[2]. returns 0.
*/
ULONG Sce_Door(VOID* pAot);

/*
    front function for Sce_Door: after the message, decrements the used key and, once it runs
    out, asks whether to discard it; a refusal leaves a count of 1.
*/
VOID Key_lost(VOID);

/*
    item pickup (AOT 0x02): returns 1 if the player picks it up with an animation (Free bit
    ITEM_ACTION_KNEEL), 0 if the status screen opens directly.
*/
ULONG Sce_Item(VOID* pAot);

/*
    does nothing and returns 0 (AOT 0x03).
*/
ULONG Sce_Normal(VOID* pAot);

/*
    shows a message (AOT 0x04): Data0 is the message number, Data1 the attribute (+0x300),
    Data2 the high half of the stop-flag mask.
*/
ULONG Sce_Message(VOID* pAot);

/*
    starts a script event (AOT 0x05) on task slot Data0, using the byte at offset 3 as the
    event number; does nothing while Stop_flg bit 0x2000000 is set.
*/
ULONG Sce_Event(VOID* pAot);

/*
    changes a flag bit (AOT 0x06): Data0 selects the flag table, Data1 the bit number, Data2
    turns it on or off.
*/
ULONG Sce_Flg_chg(VOID* pAot);

/*
    sets the checked work's water-surface Y (Water) to Data0 (AOT 0x07).
*/
ULONG Sce_Water(VOID* pAot);

/*
    moves the checked work by (Data0, Data1, Data2) (AOT 0x08).
*/
ULONG Sce_Move(VOID* pAot);

/*
    typewriter (AOT 0x09): stores the save-area number, stops the game and starts
    Save_entrance as the back function. reads pCAot->Data rather than the argument.
*/
ULONG Sce_Save(VOID* pAot);

/*
    back function for Sce_Save: asks whether to save if an ink ribbon (item 0x1E) is carried,
    and on yes starts the fade and sets SYS_SAVE_GAME; otherwise restores Stop_flg.
*/
VOID Save_entrance(VOID);

/*
    item box (AOT 0x0A): Data0 is the lid object model, Data1 the tpage; starts
    Item_box_entrance as the back function. reads pCAot->Data rather than the argument.
*/
ULONG Sce_Itembox(VOID* pAot);

/*
    back function for Sce_Itembox: opens the item box lid by rotating its object model, then
    starts the status screen in item box mode and, a few frames later, resets the lid angle.
*/
VOID Item_box_entrance(VOID);

/*
    damages the checked work by Data1 (AOT 0x0B). if Life drops below 0 it goes to routine 3;
    otherwise to routine 2 with Routine_1 = Data0, knocked away from the centre of pCAot's box,
    with pad vibration. skipped while Damage_cnt bit 7 is set; Status_flg bit 1 absorbs one
    hit. returns 1.
*/
ULONG Sce_Damage(VOID* pAot);

/*
    opens the status screen (AOT 0x0C).
*/
ULONG Sce_Status(VOID* pAot);

/*
    locked drawer or desk (AOT 0x0D): Data0 is the Key_flg bit that unlocks it, Data1 the
    index of the item AOT inside, Data2 the close-up camera cut. once unlocked it shows the
    close-up and starts the item pickup; while locked it offers the key if carried.
*/
ULONG Sce_Hikidashi(VOID* pAot);

/*
    front function for Sce_Hikidashi: steps 1-2 ask whether to use the key and consume it
    (nothing is consumed when Item_work[10] holds item 0x30). for the close-up, started at
    0x23, other steps count down once per call to 5, which opens the status screen on the item
    inside; step 4 waits for it to close, then unlocks the camera and clears the drawer
    model's Be_flg bits 0x11.
*/
VOID Hikidashi_entrance(VOID);

/*
    opens a window (AOT 0x0E); the window number is byte 2 times 16 plus byte 0.
*/
ULONG Sce_Windows(VOID* pAot);

/*
    unless the player is dead, runs the per-frame AOT checks for the player, every live enemy,
    every enabled room object model and the partner. the player also gets a manual check first
    while STAT_INSPECT is on. each work's Water is zeroed before its automatic checks (the
    player's before both checks).
*/
VOID Sce_at(VOID);

/*
    returns Data0 (the water-surface Y) of the first water AOT (Id SCE_WATER) containing
    (Pos_x, Pos_z), or 0. floor and Super are ignored.
*/
LONG Water_ck(LONG Pos_x, LONG Pos_z);

/*
    returns the floor (sound) type at (check_x, check_z) on floor nfloor, scanning the room's
    floor table backwards; records with bit 7 of the floor field set are skipped. defaults to
    0x1D.
*/
UCHAR Floor_check(LONG check_x, LONG check_z, ULONG nfloor);

#endif // SCE_AT_H
