/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\def\BYTECODE.H
 */

#ifndef _BYTECODE_H_
#define _BYTECODE_H_

/*
    script record layouts. pSce->Data points at the record, whose first byte is
    the opcode. The handlers read some bytes and halfwords by raw offset rather
    than through these fields, and some structs are not referenced at all.
    Where a field is read as unsigned in one handler and signed in another, the
    field keeps the type the handler uses so the generated code does not change.
    AT_DATA, at the end, is not a script record: it is the hit box of objects
    and characters.
 */

struct tagSCE_AOT
{
    UCHAR Id;       // handler number SCE_* (index into Sce_at_jump_tbl); SCE_NOTHING marks it inert
    UCHAR Type;     // trigger attribute bits: who triggers it, SCE_MANUAL, SCE_FRONT, SCE_UNDER, SCE_POINT4
    UCHAR nFloor;   // floor number the trigger is active on; bit 7 set = any floor
    UCHAR Super;    // bit 7: X/Z are relative to a work; bit 6: enemy (else object model); bits 0-5: its number
    SHORT X;        // trigger box corner X (with SCE_POINT4, the four X/Z points start here)
    SHORT Z;        // trigger box corner Z
    USHORT W;       // trigger box width
    USHORT D;       // trigger box depth
    USHORT Data[0]; // +0x0C: AOT data, zero-length array
};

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

// area record with a quad boundary, read by SCE_AT.C through casts
struct tagSCE_AOT2
{
    UCHAR Id;         // same four leading bytes as SCE_AOT
    UCHAR Type;       // flags
    UCHAR nFloor;     // floor the area is active on
    UCHAR Super;
    SHORT Xz[4][2];   // area quad, x/z pairs
    USHORT Data[0];   // +0x14: variable-length trailing data
};

// enemy-spawn record applied by the Sce_em_set handlers (SCE2.C)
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

// declared only: no code uses this type
struct tagSEARCH_AOT
{
    UCHAR Id;
    UCHAR Type;
    USHORT Dummy_data;
    SHORT X;
    SHORT Z;
    USHORT W;
    USHORT D;
    USHORT Data0;
    USHORT Data1;
    USHORT Data2;
    USHORT Data3;
};

// declared only: no code uses this type
struct tagIN_DOOR_WORK2
{
    UCHAR Id;
    UCHAR Type;
    UCHAR nFloor;
    UCHAR Super;
    SHORT X;
    SHORT Z;
    USHORT W;
    USHORT D;
    IN_DOOR_WORK in_door;
};

// declared only: no code uses this type
struct tagSCE_AT_DATA
{
    SHORT Data0;
    SHORT Data1;
    SHORT Data2;
};

struct tagSCE_ITEM_DATA
{
    SHORT Data0;    // item id
    SHORT Data1;    // item count (Sce_Item forces 2 for item 0x1E under SYS_ALT_DATA_SET)
    SHORT Data2;    // taken-flag index into Item_flg/Item_flg2
    UCHAR Om_no;    // index of the item's object model
    UCHAR Free;     // action flags (bit 0 = ITEM_ACTION_KNEEL)
};

// Se_on's script record (not referenced: Se_on reads the raw offsets)
typedef struct
{
    UCHAR Dummy[2];    // [0] opcode, [1] SE bank
    SHORT D0;           // low byte SE number, high byte 3D flag
    SHORT D1;           // low byte work kind, high byte work number
    SHORT vx;           // position offset x
    SHORT vy;           // position offset y
    SHORT vz;           // position offset z
} SCE_SE_ON_REC;

// Sca_id_set's script record
typedef struct
{
    UCHAR Dummy[2];    // [0] opcode, [1] SCA entry number
    USHORT Id;          // bits 7..15 replace those of the target SCA_DATA.Id
} SCE_SCA_ID_REC;

// Sce_espr_on's script record
typedef struct
{
    UCHAR Dummy[2];    // [0] opcode, [1] not read
    USHORT D0;          // low byte effect id, high byte effect type
    UCHAR Dummy1[2];   // Get_matrix work kind and number
    USHORT Bit;         // low half of the Esp_call bit word (the sprite's Mag)
    SHORT vx;           // position x
    SHORT vy;           // position y
    SHORT vz;           // position z
    SHORT dir_y;        // Y direction, signed
} SCE_ESPR_REC;

// Sce_espr_on2's script record (as SCE_ESPR_REC but byte 1 is read and dir_y is unsigned)
typedef struct
{
    UCHAR Dummy[2];    // [0] opcode, [1] the sprite's Id2
    USHORT D0;          // low byte effect id, high byte effect type
    UCHAR Dummy1[2];   // Get_matrix work kind and number
    USHORT Bit;         // low half of the Esp_call2 bit word (the sprite's Mag)
    SHORT vx;           // position x
    SHORT vy;           // position y
    SHORT vz;           // position z
    USHORT dir_y;       // Y direction, unsigned
} SCE_ESPR2_REC;

// Sce_espr3d_on's script record (SCE_ESPR_REC with a second vector ahead of dir_y)
typedef struct
{
    UCHAR Dummy[2];    // [0] opcode, [1] not read
    USHORT D0;          // low byte effect id, high byte effect type
    UCHAR Dummy1[2];   // Get_matrix work kind and number
    USHORT Bit;         // low half of the Esp_call3D bit word (the sprite's Mag)
    SHORT vx;           // position x
    SHORT vy;           // position y
    SHORT vz;           // position z
    SHORT Svec2[3];     // second vector, stored by Esp_call3D into the sprite's Cdir_x/y/z
    SHORT dir_y;        // Y direction, signed
} SCE_ESPR3D_REC;

// Sce_espr3d_on2's script record (as SCE_ESPR3D_REC but byte 1 is read and dir_y is unsigned)
typedef struct
{
    UCHAR Dummy[2];    // [0] opcode, [1] the sprite's Id2
    USHORT D0;          // low byte effect id, high byte effect type
    UCHAR Dummy1[2];   // Get_matrix work kind and number
    USHORT Bit;         // low half of the Esp_call3D2 bit word (the sprite's Mag)
    SHORT vx;           // position x
    SHORT vy;           // position y
    SHORT vz;           // position z
    SHORT Svec2[3];     // second vector, stored into the sprite's Cdir_x/y/z
    USHORT dir_y;       // Y direction, unsigned
} SCE_ESPR3D2_REC;

// Plc_dest's script record (Dest_x/Dest_z are kept signed)
typedef struct
{
    UCHAR Dummy[4];    // [0] opcode, [1] not read, [2] Routine_1 value, [3] Set_flg_no
    SHORT Dest_x;       // destination x
    SHORT Dest_z;       // destination z
} SCE_PLC_DEST_REC;

// Plc_neck's script record
typedef struct
{
    UCHAR Dummy[2];    // [0] opcode, [1] neck mode (PLC_NECK_*)
    SHORT Px;           // neck target x (or work type, for PLC_NECK_TRACE)
    SHORT Py;           // neck target y (or enemy number, for PLC_NECK_TRACE)
    SHORT Pz;           // neck target z
    USHORT Attr;        // part-8 attribute halfword
} SCE_PLC_NECK_REC;

// four routine bytes in word order, low byte first; not referenced
typedef struct
{
    UCHAR Routine_0;    // byte 0 (low)
    UCHAR Routine_1;    // byte 1
    UCHAR Routine_2;    // byte 2
    UCHAR Routine_3;    // byte 3 (high)
} SCE_ROUT_BYTES;

// Plc_flg's script record
typedef struct
{
    UCHAR Dummy[2];    // [0] opcode, [1] operation (PLC_FLG_*)
    USHORT Val;         // value to set/OR/XOR into Sce_flg
} SCE_PLC_FLG_REC;

// Plc_rot's script record (Val is kept signed)
typedef struct
{
    UCHAR Dummy[2];    // [0] opcode, [1] target (PLC_ROT_*)
    SHORT Val;          // value to store into Sce_free0 or Sce_free1
} SCE_PLC_ROT_REC;

/*
    layout of the 0x3000-byte ITPS_ITP block that Sce_Item_get loads at
    G.pFree_work. Set_item hands the Item_img address to Pix_trans, which
    uploads a rectangle 20 halfwords wide by 30 lines and, for items that take
    two slots, a second one 1200 bytes further in. Only Item_img is used here.
 */
typedef struct
{
    UCHAR Head[0x21A0];                   // not accessed through this struct
    USHORT Item_img[2][30][20];           // two icon images of 20 x 30 halfwords
    UCHAR Tail[0x3000 - 0x21A0 - sizeof(USHORT) * 2 * 30 * 20];    // not accessed through this struct
} SCE_ITP_BUF;

// Sce_key_ck and Sce_trg_ck's script record
typedef struct
{
    UCHAR Dummy[2];    // [0] opcode, [1] result when a masked key is set
    USHORT Mask;        // pad key mask to test
} SCE_KEY_REC;

// Sce_fade_set's script record
typedef struct
{
    UCHAR Dummy[4];    // [0] opcode, [1] fade channel, [2] Fade_set high byte (Hrate), [3] colour mask
    SHORT Add;          // brightness step per frame, sign-extended
} SCE_FADE_REC;

// Sce_fade_adjust's script record
typedef struct
{
    UCHAR Dummy[2];    // [0] opcode, [1] fade channel
    SHORT Kido;         // fade brightness
} SCE_FADE_ADJ_REC;

// Xa_on's script record
typedef struct
{
    UCHAR Dummy[2];    // [0] opcode, [1] Xa_play mode
    USHORT no;          // XA segment number
} SCE_XA_REC;

// Sce_line_start's script record
typedef struct
{
    UCHAR Dummy[2];    // [0] opcode, [1] line_mode_set ordering table number
    USHORT Prio;        // line_mode_set ordering table slot
} SCE_LINE_START_REC;

// Sce_line_main's script record
typedef struct
{
    UCHAR Dummy[2];    // [0] opcode, [1] screen line number
    SHORT Slide_ofs;    // line_trans slide offset
    SHORT Copy_ofs;     // line_trans copy offset
} SCE_LINE_MAIN_REC;

// Light_pos_set and Light_pos_set2's script record (Val is kept signed)
typedef struct
{
    UCHAR Dummy[4];    // [0] opcode, [1] camera cut (Light_pos_set2 only), [2] light number, [3] axis
    USHORT Val;         // new axis position
} SCE_LIGHT_POS_REC;

// Sce_bgmtbl_set's script record (not referenced: Sce_bgmtbl_set reads the raw offsets)
typedef struct
{
    UCHAR Unk_00[2];    // [0] opcode, [1] not read
    USHORT Unk_02;       // bits 16..31 of the Snd_bgm_tbl_set code: stage + 1 (high byte), room (low byte)
    USHORT Unk_04;       // ORed unshifted into code bits 0..15
    USHORT Unk_06;       // ORed unshifted into code bits 0..15
} SCE_BGMTBL_REC;

// Kage_set's script record (only its size is used; Kage_set reads the raw offsets)
typedef struct
{
    UCHAR Unk_00;    // opcode
    UCHAR Unk_01;    // work kind (WORK_TYPE_*)
    UCHAR Unk_02;    // signed enemy number, used for WORK_TYPE_ENEMY
    UCHAR Unk_03;    // Kage_work_color_set colour byte 0
    UCHAR Unk_04;    // Kage_work_color_set colour byte 1
    UCHAR Unk_05;    // Kage_work_color_set colour byte 2
    USHORT Unk_06;    // shadow Half_x
    USHORT Unk_08;    // shadow Half_z
    USHORT Unk_0a;    // shadow Off_x
    USHORT Unk_0c;    // shadow Off_z
} SCE_KAGE_REC;

// Sce_parts_bomb's script record; the fields are named by the part member each one sets
typedef struct
{
    UCHAR Unk_00;    // opcode
    UCHAR Unk_01;    // not read
    UCHAR Unk_02;    // body-part index
    UCHAR Unk_03;    // colour byte 0
    UCHAR Unk_04;    // colour byte 1
    UCHAR Unk_05;    // colour byte 2
    SHORT Unk_06;     // part Free[0]
    SHORT Unk_08;     // part Free[2]
    SHORT Unk_0a;     // part Free[6]
    SHORT Unk_0c;     // part Free[1]
    SHORT Unk_0e;     // part Free[3]
} SCE_PARTS_BOMB_REC;

// Light_kido_set's script record
typedef struct
{
    UCHAR Dummy[2];    // [0] opcode, [1] light number
    USHORT Val;         // new light intensity
} SCE_LIGHT_KIDO_REC;

// Light_kido_set2's script record
typedef struct
{
    UCHAR Dummy[4];    // [0] opcode, [1] not read, [2] camera cut, [3] light number
    USHORT Val;         // new light intensity
} SCE_LIGHT_KIDO2_REC;

// Sce_scr_move's script record (Scrl_y is kept signed)
typedef struct
{
    UCHAR Dummy[2];    // [0] opcode, [1] not read
    SHORT Scrl_y;       // new vertical scroll offset
} SCE_SCR_MOVE_REC;

// Mirror_set's script record (fields are kept signed)
typedef struct
{
    UCHAR Dummy[2];    // [0] opcode, [1] G.Mirror_flg (mirror plane axis)
    SHORT Mirror_pos;   // mirror plane position
    SHORT Mirror_min;   // mirror lower bound along its other horizontal axis
    SHORT Mirror_max;   // mirror upper bound along its other horizontal axis
} SCE_MIRROR_REC;

// Sce_parts_down's script record; each field is named by the part member it sets, and the +8 field is stored as a byte
typedef struct
{
    UCHAR Dummy[2];    // [0] opcode, [1] body-part index
    SHORT Old_x;        // part Old_x
    SHORT Old_z;        // part Old_z
    SHORT Old_y;        // part Old_y
    SHORT Timer1;       // stored into Timer1 as a byte
    SHORT Old_x2;       // part Old_x2
    SHORT Old_y2;       // part Old_y2
    SHORT Old_z2;       // part Old_z2
} SCE_PARTS_DOWN_REC;

// Sce_em_pos_ck's script record
typedef struct
{
    UCHAR Dummy[4];    // [0] opcode, [1] and [2] G.pEnemy indices, [3] Sca_ck_line Flg
    USHORT Att;         // line-check attribute
} SCE_EM_POS_REC;

// Vib_set0 and Vib_set1's script record
typedef struct
{
    UCHAR Dummy[2];    // [0] opcode, [1] power (Vib_set1 only)
    USHORT Time;         // rumble duration
    USHORT Attr;         // start delay
} SCE_VIB_REC;

// Vib_fade_set's script record
typedef struct
{
    UCHAR Dummy[4];    // [0] opcode, [1] not read, [2] start power, [3] end power
    USHORT Time;         // ramp duration
    USHORT Attr;         // start delay
} SCE_VIB_FADE_REC;

/*
    Forward-jump record of Ifel_ck and Else_ck: the USHORT jump offset is at +2;
    the opcode byte and the byte after it are not read.
*/
typedef struct
{
    UCHAR Dummy[2]; // opcode/operand bytes, not accessed through this struct
    USHORT Ofs; // jump offset: from the record end (Ifel_ck) or its start (Else_ck)
} SCE_JMP_REC;

// Sleep record: the USHORT count is at +2
typedef struct
{
    UCHAR Dummy[2]; // opcode/operand bytes, not accessed through this struct
    USHORT Sleep_cnt; // frames to sleep
} SCE_SLEEP_REC;

// Loop-header record of For: SHORT break offset at +2 and SHORT loop count at +4.
typedef struct
{
    UCHAR Dummy[2]; // opcode/operand bytes, not accessed through this struct
    SHORT Brk_ofs; // offset to the break target from the end of this record
    SHORT Lcnt; // loop count
} SCE_FOR_REC;

// Loop-header record of For2 and While and Do: SHORT break offset at +2.
typedef struct
{
    UCHAR Dummy[2]; // opcode/operand bytes, not accessed through this struct
    SHORT Brk_ofs; // offset to the break target from the end of this record
} SCE_BRK_REC;

/*
    Condition term of While_main: SHORT logic operator at +0
    and the opcode byte of the next term at +2 (dispatched via Sce_jmp_tbl).
*/
typedef struct
{
    SHORT Logic_op; // logic operator joining the following term to the result so far (0 = and, nonzero = or)
    UCHAR Op; // opcode of the next condition term
} SCE_COND_REC;

// Switch head record: USHORT break offset at +2
typedef struct
{
    UCHAR Dummy[2]; // opcode/operand bytes, not accessed through this struct
    USHORT Brk_ofs; // offset to the break target from the end of this record
} SCE_SWITCH_REC;

/*
    Case record: USHORT offset to the next case at +2, SHORT case value at +4;
    the opcode byte at +0 is the case marker.
*/
typedef struct
{
    UCHAR Dummy[2]; // opcode/operand bytes, not accessed through this struct
    USHORT Ofs; // jump offset from the end of this record
    SHORT Val; // case value to compare against
} SCE_CASE_REC;

// Goto record: SHORT jump offset at +4; the bytes at +1 and +2 are read individually
typedef struct
{
    UCHAR Dummy[4]; // opcode/operand bytes, not accessed through this struct
    SHORT Jmp_ofs; // jump offset from this record
} SCE_GOTO_REC;

/*
    Ck record: USHORT flag bit selector at +2. Selector layout: bits 0-4 = bit in the ULONG, bits 5-7 = word index
    (byte offset (Bit >> 3) & 0x1C) inside Flg_addr[Flg_no], bits 8+ = 0 means invert.
*/
typedef struct
{
    UCHAR Dummy[2]; // opcode/operand bytes, not accessed through this struct
    USHORT Bit; // flag bit selector
} SCE_CK_REC;

// Compare record: USHORT comparison word at +2 and USHORT value at +4.
typedef struct
{
    UCHAR Dummy[2]; // opcode/operand bytes, not accessed through this struct
    USHORT Cmp_word; // comparison operator and variable number, packed
    SHORT Cmp_val; // value to compare against
} SCE_CMP_REC;

// Save record: SHORT value at +2
typedef struct
{
    UCHAR Dummy[2]; // opcode/operand bytes, not accessed through this struct
    SHORT Set_val; // value to store
} SCE_SAVE_REC;

// Calc record (also used by Member_calc): USHORT command word at +2 and SHORT immediate at +4.
typedef struct
{
    UCHAR Dummy[2]; // opcode/operand bytes, not accessed through this struct
    USHORT Cmd_word; // operation and destination variable number, packed
    SHORT Imm; // immediate operand
} SCE_CALC_REC;

// Message record: USHORT stop data at +4
typedef struct
{
    UCHAR Dummy[4]; // opcode/operand bytes, not accessed through this struct
    USHORT Stop_hi; // high half of the message stop-flag mask
} SCE_MESSAGE_REC;

// Item_aot record (Item_aot_set and Item_aot_set2): USHORT flag word at +18; the other bytes of the record are read as bytes by the handler.
typedef struct
{
    UCHAR Dummy[18]; // opcode/operand bytes, not accessed through this struct
    USHORT Flg_bit; // flag bit selector
} SCE_ITEM_AOT_REC;

// Item_aot_set_4p record: USHORT flag word at +26
typedef struct
{
    UCHAR Dummy[26]; // opcode/operand bytes, not accessed through this struct
    USHORT Flg_bit; // flag bit selector
} SCE_ITEM_AOT4_REC;

/*
    Aot_reset record: three signed halfwords at +4, +6 and +8 that are copied to +0, +2 and +4 of the data part of the
    aot entry. Their meaning depends on the AOT's handler.
*/
typedef struct
{
    UCHAR Dummy[4]; // opcode/operand bytes, not accessed through this struct
    SHORT Id_type; // new data part halfword 0
    SHORT nFloor; // new data part halfword 1
    SHORT X_s; // new data part halfword 2
} SCE_AOT_RESET_REC;

/*
    Object-model record of Obj_model_set (0x26 bytes). Bytes 1..7 are read as bytes by the handler:
    slot, Id, colour-change control, wait and count, floor, parent selector.
*/
typedef struct
{
    UCHAR Dummy[8]; // opcode/operand bytes, not accessed through this struct
    USHORT Work_d;      // 0x08: Type
    USHORT Be_flg;      // 0x0A
    SHORT Work_a;       // 0x0C: Attribute
    SHORT Work_b;       // 0x0E: Pos_x
    SHORT Pos_y_s;      // 0x10
    SHORT Pos_z;        // 0x12
    SHORT Cdir_x;       // 0x14
    SHORT Cdir_y;       // 0x16
    SHORT Cdir_z;       // 0x18
    SHORT Ofs_x;        // 0x1A
    SHORT Ofs_y;        // 0x1C
    SHORT Ofs_z;        // 0x1E
    SHORT At_w;     // 0x20
    SHORT Box_h;        // 0x22
    SHORT Box_d;        // 0x24
} SCE_OBJ_SET_REC;

// Super_set record: SHORT position at +4..+8 and SHORT direction at +10..+14.
typedef struct
{
    UCHAR Dummy[4]; // opcode/operand bytes, not accessed through this struct
    SHORT Pos_x; // new X position
    SHORT Pos_y; // new Y position
    SHORT Pos_z; // new Z position
    SHORT Cdir_x; // new direction X
    SHORT Cdir_y; // new direction Y
    SHORT Cdir_z; // new direction Z
} SCE_SUPER_SET_REC;

// Super_on record: SHORT location t[] at +4..+8 and SHORT rotation vx, vy, vz at +10..+14.
typedef struct
{
    UCHAR Dummy[4]; // opcode/operand bytes, not accessed through this struct
    SHORT t[3]; // new local-matrix position
    SHORT vx; // new rotation X
    SHORT vy; // new rotation Y
    SHORT vz; // new rotation Z
} SCE_SUPER_ON_REC;

// Super_reset record: SHORT Cdir_x at +2 and SHORT Dir_y_s, Dir_z_s at +4, +6.
typedef struct
{
    UCHAR Dummy[2]; // opcode/operand bytes, not accessed through this struct
    SHORT Cdir_x; // new direction X
    SHORT Dir_y_s; // new direction Y
    SHORT Dir_z_s; // new direction Z
} SCE_SUPER_RESET_REC;

// Parts record: SHORT value at +4
typedef struct
{
    UCHAR Dummy[4]; // opcode/operand bytes, not accessed through this struct
    SHORT Parts_v; // value to store in the parts field
} SCE_PARTS_REC;

// Speed record: USHORT value at +2
typedef struct
{
    UCHAR Dummy[2]; // opcode/operand bytes, not accessed through this struct
    USHORT Spd_val; // speed value
} SCE_SPEED_REC;

// Pos_set record: SHORT Pos_x at +2, SHORT Pos_y_s and Pos_z_s at +4, +6.
typedef struct
{
    UCHAR Dummy[2]; // opcode/operand bytes, not accessed through this struct
    SHORT Pos_x; // new X position
    SHORT Pos_y_s; // new Y position
    SHORT Pos_z_s; // new Z position
} SCE_POS_REC;

// Dir_set record: SHORT Cdir_x at +2, SHORT Dir_y_s and Dir_z_s at +4, +6.
typedef struct
{
    UCHAR Dummy[2]; // opcode/operand bytes, not accessed through this struct
    SHORT Cdir_x; // new direction X
    SHORT Dir_y_s; // new direction Y
    SHORT Dir_z_s; // new direction Z
} SCE_DIR_REC;

// Member_set record: SHORT value at +2
typedef struct
{
    UCHAR Dummy[2]; // opcode/operand bytes, not accessed through this struct
    SHORT D0; // value to store in the member field
} SCE_MEMBER_SET_REC;

// Member_cmp record: USHORT comparison word at +2 and SHORT value at +4.
typedef struct
{
    UCHAR Dummy[2]; // opcode/operand bytes, not accessed through this struct
    USHORT Cmp_word; // comparison operator and variable number, packed
    SHORT Cmp_val; // value to compare against
} SCE_MEMBER_CMP_REC;

// Dir_ck record: SHORT Vec_x at +2, SHORT Vec_z at +4 and SHORT Add_dir at +6
typedef struct
{
    UCHAR Dummy[2]; // opcode/operand bytes, not accessed through this struct
    SHORT Vec_x; // target point X
    SHORT Vec_z; // target point Z
    SHORT Add_dir; // angular tolerance
} SCE_DIR_CK_REC;

// Door_model_set script record (22 bytes), read in place from pSce->Data; field names mirror the DOOR_WORK fields
// the bytes are copied into (Door_model_set does not read Unk_00; Unk_01 selects the pDwork slot)
typedef struct
{
    UCHAR Unk_00;       // the byte at the script cursor (opcode position); not read by Door_model_set
    UCHAR Unk_01;       // pDwork slot index
    UCHAR Id;           // stored as DOOR_WORK Id
    UCHAR Unk_03;       // stored as DOOR_WORK Type
    UCHAR Be_flg;       // stored as DOOR_WORK Be_flg
    UCHAR Unk_05;       // stored as DOOR_WORK Model_no
    USHORT Unk_06;      // stored as DOOR_WORK Attribute2
    SHORT Attribute;    // stored as DOOR_WORK Attribute
    SHORT Pos_x;        // stored as DOOR_WORK Pos_x
    SHORT Pos_y;        // stored as DOOR_WORK Pos_y
    SHORT Pos_z;        // stored as DOOR_WORK Pos_z
    SHORT Cdir_x;       // stored as DOOR_WORK Cdir_x
    USHORT Cdir_y;      // stored as DOOR_WORK Cdir_y
    USHORT Cdir_z;      // stored as DOOR_WORK Cdir_z
} DOOR_MODEL_SET_REC;

// hit box ("atari") of an object or character: centre X/Y/Z, the half-sizes used by the
// collision tests, and the offsets that place the centre relative to the owner's position
struct tagAT_DATA
{
    LONG X;         // hit-box centre X
    LONG Y;         // hit-box centre Y
    LONG Z;         // hit-box centre Z
    USHORT W;       // half-width on X; objects: At_w or At_d by rotation. Sca_ck_em passes it as the radius
    USHORT D;       // half-width on Z
    SHORT Ofs_x;    // local X offset from the owner's position to the centre, before rotation
    SHORT Ofs_z;    // local Z offset, before rotation
    SHORT Ofs_y;    // local Y offset
    USHORT At_w;    // objects: unrotated half-width; characters: radius in character and object checks
    USHORT At_d;    // objects: unrotated half-depth
    USHORT At_h;    // half-height
    SHORT Atw_x;    // current X offset from the owner's position to the centre, rotation applied
    SHORT Atw_z;    // current Z offset, rotation applied
};

#endif      // _BYTECODE_H_
