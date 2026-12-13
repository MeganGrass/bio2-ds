/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\sce\SCE_SCRIPT.H
 */

#ifndef _SCE_SCRIPT_H_
#define _SCE_SCRIPT_H_

#include "TYPES.H"

// Script records: pSce->Data points at the record, whose first byte is the opcode. sizeof a record is the
// number of bytes its handler advances pSce->Data. The structs are not packed, so a 16-bit value at an odd
// offset is a byte pair. A field keeps the signedness its handler reads it with, for code generation.

typedef struct NOP
{
    UCHAR Opcode;    // opcode
} NOP;

typedef struct EVT_NEXT
{
    UCHAR Opcode;    // opcode
} EVT_NEXT;

typedef struct EVT_EXEC
{
    UCHAR Opcode;        // opcode
    UCHAR Task_level;    // task slot to start the event on
    UCHAR Nop;           // not read
    UCHAR Evt_no;        // event number to start
} EVT_EXEC;

typedef struct EVT_KILL
{
    UCHAR Opcode;        // opcode
    UCHAR Task_level;    // task slot to stop
} EVT_KILL;

typedef struct IFEL_CK
{
    UCHAR Opcode;    // opcode
    UCHAR Nop;       // not read
    USHORT Ofs;      // jump offset from the record end
} IFEL_CK;

typedef struct ELSE_CK
{
    UCHAR Opcode;    // opcode
    UCHAR Nop;       // not read
    USHORT Ofs;      // jump offset from the record start
} ELSE_CK;

typedef struct ENDIF
{
    UCHAR Opcode;    // opcode
    UCHAR Nop;       // not read
} ENDIF;

typedef struct SLEEP
{
    UCHAR Opcode;      // opcode
    UCHAR Sleeping;    // opcode of the Sleeping step that follows
    USHORT Lcnt;       // frames to sleep
} SLEEP;

typedef struct SLEEPING
{
    UCHAR Opcode;     // opcode
    UCHAR Lcnt[2];    // frames to sleep (SLEEP's Lcnt, a byte pair here); not read by Sleeping
} SLEEPING;

typedef struct WSLEEP
{
    UCHAR Opcode;    // opcode
} WSLEEP;

typedef struct WSLEEPING
{
    UCHAR Opcode;    // opcode
} WSLEEPING;

typedef struct FOR
{
    UCHAR Opcode;    // opcode
    UCHAR Nop;       // not read
    SHORT Ofs;       // offset to the break target from the end of this record
    SHORT Lcnt;      // loop count
} FOR;

typedef struct NEXT
{
    UCHAR Opcode;    // opcode
    UCHAR Nop;       // not read
} NEXT;

typedef struct WHILE
{
    UCHAR Opcode;          // opcode
    UCHAR ConditionLen;    // byte length of the condition terms
    SHORT Ofs;             // offset to the break target from the end of this record
} WHILE;

typedef struct SCE_COND
{
    SHORT Logic_op;    // joins the term to the result so far: 0 = and, nonzero = or
    UCHAR Op;          // opcode of the term, dispatched through Sce_jmp_tbl
} SCE_COND;

typedef struct DO
{
    UCHAR Opcode;    // opcode
    UCHAR Nop;       // not read
    SHORT Ofs;       // offset to the break target from the end of this record
} DO;

typedef struct EDWHILE
{
    UCHAR Opcode;          // opcode
    UCHAR ConditionLen;    // byte length of the condition terms
} EDWHILE;

typedef struct SWITCH
{
    UCHAR Opcode;     // opcode
    UCHAR Work_no;    // index of the save halfword switched on, counted from F_atari
    USHORT Ofs;       // offset to the break target from the end of this record
} SWITCH;

typedef struct CASE
{
    UCHAR Opcode;        // case marker
    UCHAR Nop;           // not read
    USHORT Ofs;          // offset to the next case from the end of this record
    SHORT Expression;    // case value to compare against
} CASE;

typedef struct DEFAULT
{
    UCHAR Opcode;    // opcode; 21 in Switch's default marker
    UCHAR Nop;       // not read
} DEFAULT;

typedef struct ESWITCH
{
    UCHAR Opcode;    // opcode; 22 in Switch's end marker
    UCHAR Nop;       // not read
} ESWITCH;

typedef struct GOTO
{
    UCHAR Opcode;      // opcode
    UCHAR Ifel_ctr;    // if/else nesting counter to restore
    UCHAR Loop_ctr;    // loop nesting counter to restore
    UCHAR Nop;         // not read
    SHORT Ofs;         // jump offset from this record
} GOTO;

typedef struct GOSUB
{
    UCHAR Opcode;    // opcode
    UCHAR Evt_no;    // index of the target subroutine in the script offset table
} GOSUB;

typedef struct FOR2
{
    UCHAR Opcode;     // opcode
    UCHAR Nop0;       // not read
    SHORT Ofs;        // offset to the break target from the end of the record
    UCHAR Nop1;       // not read
    UCHAR Work_no;    // index of the save halfword holding the loop count, counted from F_atari
} FOR2;

typedef struct BREAK_POINT
{
    UCHAR Opcode;    // opcode
} BREAK_POINT;

typedef struct WORK_COPY
{
    UCHAR Opcode;      // opcode
    UCHAR Var_no;      // source Sce_work variable number
    UCHAR Dst_ofs;     // byte offset of the destination from the end of this record
    UCHAR Halfword;    // nonzero stores a halfword, zero stores a byte
} WORK_COPY;

typedef struct CK
{
    UCHAR Opcode;        // opcode
    UCHAR Flag;          // flag group (Flg_addr index)
    USHORT Bit_OnOff;    // bits 0-4 bit from the MSB, bits 5-7 word in the flag group, bits 8+ all 0 = invert the result
} CK;

typedef struct SET
{
    UCHAR Opcode;      // opcode
    UCHAR Flag;        // flag group (Flg_addr index)
    UCHAR Bit;         // flag bit number
    UCHAR Operator;    // operation: 0 = clear, 1 = set, 7 = toggle
} SET;

typedef struct CMP
{
    UCHAR Opcode;            // opcode
    UCHAR Nop;               // not read
    USHORT Flag_Operator;    // low byte variable number, high byte comparison operator
    SHORT Num;               // value to compare against
} CMP;

struct SAVE
{
    UCHAR Opcode;    // opcode; no typedef, SAVE is an enum constant in MEM_CARD.H
    UCHAR Flag;      // destination variable number
    SHORT Num;       // value to store
};

typedef struct COPY
{
    UCHAR Opcode;    // opcode
    UCHAR Dst_no;    // destination variable number
    UCHAR Src_no;    // source variable number
} COPY;

typedef struct CALC
{
    UCHAR Opcode;            // opcode
    UCHAR Nop;               // not read
    USHORT Operator_Flag;    // low byte operation, high byte destination variable number
    SHORT Num;               // immediate operand
} CALC;

typedef struct CALC2
{
    UCHAR Opcode;      // opcode
    UCHAR Operator;    // operation (CALC_*)
    UCHAR Dst_no;      // destination variable number
    UCHAR Src_no;      // variable number of the operand
} CALC2;

typedef struct SCE_RND
{
    UCHAR Opcode;    // opcode
} SCE_RND;

#define CUT_NO_MASK    0x7F      // CUT_CHG.Cut_no: cut number
#define CUT_NO_BG_CHG  (1 << 7)  // CUT_CHG.Cut_no: Cut_chg then sets Main.Bg_chg_flg to BG_CHG_NONE

typedef struct CUT_CHG
{
    UCHAR Opcode;    // opcode
    UCHAR Cut_no;    // CUT_NO_MASK: cut number; CUT_NO_BG_CHG: clear Bg_chg_flg afterwards
} CUT_CHG;

typedef struct CUT_OLD
{
    UCHAR Opcode;    // opcode
} CUT_OLD;

typedef struct MESSAGE_ON
{
    UCHAR Opcode;        // opcode
    UCHAR Nop;           // not read
    UCHAR Mess_no;       // message number
    UCHAR Attr;          // message attribute
    USHORT Stop_data;    // high half of the message stop-flag mask
} MESSAGE_ON;

typedef struct SCE_AOT
{
    UCHAR Id;          // handler (SCE_ID, index into Sce_at_jump_tbl); G.Sce_aot points here, at byte 2 of the script record
    UCHAR Type;        // trigger bits, SAT_*
    UCHAR nFloor;      // floor number the trigger is active on; bit 7 set = any floor
    UCHAR Super;       // bit 7: X/Z are relative to a work; bit 6: enemy (else object model); bits 0-5: its number
    SHORT X;           // trigger box corner X (with SAT_POINT4, the four X/Z points start here)
    SHORT Z;           // trigger box corner Z
    USHORT W;          // trigger box width
    USHORT D;          // trigger box depth
    USHORT Data[0];    // +0x0C: AOT data, zero-length array
} SCE_AOT;

typedef struct AOT_SET
{
    UCHAR Opcode;    // opcode
    UCHAR Aot;       // AOT slot number
    UCHAR Id;        // AOT handler number, group SCE_ID
    UCHAR Type;      // AOT trigger attribute bits
    UCHAR nFloor;    // floor number
    UCHAR Super;     // parent work selector
    SHORT X;         // trigger box corner x
    SHORT Z;         // trigger box corner z
    USHORT W;        // trigger box width
    USHORT D;        // trigger box depth
    USHORT Data0;    // AOT data halfword 0; meaning depends on the AOT handler
    USHORT Data1;    // AOT data halfword 1
    USHORT Data2;    // AOT data halfword 2
} AOT_SET;

typedef struct OBJ_MODEL_SET
{
    UCHAR Opcode;       // opcode
    UCHAR Om_no;        // object-model slot
    UCHAR Id;           // object id
    UCHAR Cc_ctr;       // colour-change control
    UCHAR Cc_wait;      // colour-change wait
    UCHAR Cc_num;       // colour-change count
    UCHAR nFloor;       // floor number
    UCHAR Super;        // parent work selector
    USHORT Type;        // object type
    USHORT Be_flg;      // object Be_flg, stored with OM_ENABLED ORed in; a slot with nonzero Be_flg is cleared instead
    SHORT Attribute;    // object attribute
    SHORT Pos_x;        // position x
    SHORT Pos_y;        // position y
    SHORT Pos_z;        // position z
    SHORT Cdir_x;       // direction x
    SHORT Cdir_y;       // direction y
    SHORT Cdir_z;       // direction z
    SHORT Ofs_x;        // hit-box offset x
    SHORT Ofs_y;        // hit-box offset y
    SHORT Ofs_z;        // hit-box offset z
    SHORT At_w;         // hit-box half-width
    SHORT At_h;         // hit-box half-height
    SHORT At_d;         // hit-box half-depth
} OBJ_MODEL_SET;

typedef struct WORK_SET
{
    UCHAR Opcode;       // opcode
    UCHAR Work_kind;    // work kind (PL_WK .. OM_WK, WORK_TYPE_DOOR)
    SCHAR Work_no;      // index within the kind, signed
} WORK_SET;

typedef struct SPEED_SET
{
    UCHAR Opcode;      // opcode
    UCHAR Spd_type;    // index of the speed halfword, counted from Spd_x
    USHORT Num;        // speed value, signed (stored into a SHORT)
} SPEED_SET;

typedef struct ADD_SPEED
{
    UCHAR Opcode;    // opcode
} ADD_SPEED;

typedef struct ADD_ASPEED
{
    UCHAR Opcode;    // opcode
} ADD_ASPEED;

typedef struct POS_SET
{
    UCHAR Opcode;    // opcode
    UCHAR Nop;       // not read
    SHORT Pos_x;     // new X position
    SHORT Pos_y;     // new Y position
    SHORT Pos_z;     // new Z position
} POS_SET;

typedef struct DIR_SET
{
    UCHAR Opcode;    // opcode
    UCHAR Nop;       // not read
    SHORT Cdir_x;    // new direction X
    SHORT Cdir_y;    // new direction Y
    SHORT Cdir_z;    // new direction Z
} DIR_SET;

typedef struct MEMBER_SET
{
    UCHAR Opcode;    // opcode
    UCHAR Member;    // member number
    SHORT Num;       // value to store in the member field
} MEMBER_SET;

typedef struct MEMBER_SET2
{
    UCHAR Opcode;    // opcode
    UCHAR Member;    // member number
    UCHAR Var_no;    // variable number holding the value to store
} MEMBER_SET2;

typedef struct SE_ON
{
    UCHAR Opcode;    // opcode
    UCHAR Bank;      // SE bank
    SHORT Se;        // low byte SE number, high byte 3D flag
    SHORT Work;      // low byte work kind, high byte work number
    SHORT Pos_x;     // x offset from the work's position
    SHORT Pos_y;     // y offset
    SHORT Pos_z;     // z offset
} SE_ON;

typedef struct SCA_ID_SET
{
    UCHAR Opcode;    // opcode
    UCHAR Col_no;    // SCA entry number
    USHORT Id;       // bits 7..15 replace those of the target SCA_DATA.Id
} SCA_ID_SET;

typedef struct FLR_SET
{
    UCHAR Opcode;    // opcode
    UCHAR Flr_no;    // floor entry number
    UCHAR OnOff;     // 1 clears FLOOR_REC_OFF in the entry's flag word, any other value sets it
} FLR_SET;

typedef struct DIR_CK
{
    UCHAR Opcode;     // opcode
    UCHAR Nop;        // not read
    SHORT Vec_x;      // target point X
    SHORT Vec_z;      // target point Z
    SHORT Add_dir;    // angular tolerance
} DIR_CK;

typedef struct SCE_ESPR_ON
{
    UCHAR Opcode;        // opcode
    UCHAR Nop;           // not read
    USHORT Esp_id_dt;    // low byte effect id, high byte effect type
    UCHAR Work_kind;     // Get_matrix work kind
    UCHAR Work_no;       // Get_matrix work number
    USHORT Mag_late;     // the sprite's Mag
    SHORT Svec_x;        // position x
    SHORT Svec_y;        // position y
    SHORT Svec_z;        // position z
    SHORT Dir_y;         // Y direction, signed
} SCE_ESPR_ON;

typedef struct IN_DOOR_WORK
{
    SHORT Next_pos_x;     // player position after the door
    SHORT Next_pos_y;     // player position after the door
    SHORT Next_pos_z;     // player position after the door
    SHORT Next_cdir_y;    // player direction after the door
    UCHAR Next_stage;     // stage after the door (GAME.C takes it modulo 9)
    UCHAR Next_room;      // room number after the door
    UCHAR Next_cut;       // camera cut after the door
    UCHAR Next_nfloor;    // floor number after the door
    UCHAR Dtex_type;      // door texture type (Dinfo index)
    UCHAR Door_type;      // door style, group DOOR_TYPE, bit 7 = NOBU2
    UCHAR Knock_type;     // not read
    UCHAR Key_id;         // bit 7: needs unlocking; bits 0-5: Key_flg bit that records it unlocked
    UCHAR Key_type;       // group DOOR_KEY or the item id of the key
    UCHAR Free;           // padding
} IN_DOOR_WORK;

typedef struct DOOR_AOT_SET
{
    UCHAR Opcode;         // opcode
    UCHAR Aot;            // AOT slot number
    UCHAR Id;             // AOT handler number, group SCE_ID
    UCHAR Type;           // AOT trigger attribute bits
    UCHAR nFloor;         // floor number
    UCHAR Super;          // parent work selector
    SHORT X;              // trigger box corner x
    SHORT Z;              // trigger box corner z
    USHORT W;             // trigger box width
    USHORT D;             // trigger box depth
    IN_DOOR_WORK Door;    // AOT data: destination and lock of the door
} DOOR_AOT_SET;

typedef struct CUT_AUTO
{
    UCHAR Opcode;    // opcode
    UCHAR Auto;      // 1 clears STAT_CAM_LOCK, any other value sets it
} CUT_AUTO;

typedef struct MEMBER_COPY
{
    UCHAR Opcode;    // opcode
    SCHAR Dst_no;    // destination variable number, read signed
    SCHAR Member;    // member number, read signed
} MEMBER_COPY;

typedef struct MEMBER_CMP
{
    UCHAR Opcode;              // opcode
    UCHAR Nop;                 // not read
    USHORT Member_Operator;    // low byte member number, high byte comparison operator
    SHORT Num;                 // value to compare against
} MEMBER_CMP;

typedef struct PLC_MOTION
{
    UCHAR Opcode;       // opcode
    UCHAR Routine_1;    // value for the work's Routine_1
    UCHAR Move_no;      // motion number
    UCHAR Sce_flg;      // initial value of the work's Sce_flg
} PLC_MOTION;

typedef struct PLC_DEST
{
    UCHAR Opcode;        // opcode
    UCHAR Nop;           // not read
    UCHAR Routine_1;     // value for the work's Routine_1
    UCHAR Set_flg_no;    // stored as the work's Set_flg_no
    SHORT Dest_x;        // destination x
    SHORT Dest_z;        // destination z
} PLC_DEST;

typedef struct PLC_NECK
{
    UCHAR Opcode;          // opcode
    UCHAR Neck_flg;        // neck mode (NECK_*)
    SHORT Neck_point_x;    // COORD: target x. TRACE: work type. YES, NO: swing count
    SHORT Neck_point_y;    // COORD: target y. TRACE: enemy number. ANGLE: yaw from the body. YES, NO: overwritten
    SHORT Neck_point_z;    // COORD: target z. ANGLE: pitch. YES, NO: 0, set to 1 when the swing starts
    USHORT Free;           // neck turn steps (not padding): low byte yaw, high byte pitch
} PLC_NECK;

typedef struct PLC_RET
{
    UCHAR Opcode;    // opcode
} PLC_RET;

typedef struct PLC_FLG
{
    UCHAR Opcode;      // opcode
    UCHAR Operator;    // operation (PLC_FLG_*)
    USHORT Num;        // value to set/OR/XOR into Sce_flg
} PLC_FLG;

#define EM_SET_FLG_NONE  0xFF  // SCE_EM_SET.Em_set_flg: the spawn check tests no flag

typedef struct SCE_EM_SET1
{
    UCHAR Opcode;        // opcode; SCE_EM_SET without Rnd_flg and Nop1
    UCHAR Nop;           // not read
    SCHAR Em_no;         // signed; the work slot is Em_no + 2
    UCHAR Id;            // enemy id
    USHORT Type;         // enemy type
    UCHAR nFloor;        // floor number
    UCHAR Sound_flg;     // stored as the enemy's Se_type
    UCHAR Model_type;    // stored as the enemy's Model_type, MODEL_TYPE_*
    UCHAR Em_set_flg;    // bit in the enemy flag array that blocks the spawn when set; EM_SET_FLG_NONE = none
    SHORT Pos_x;         // spawn position x
    SHORT Pos_y;         // spawn position y
    SHORT Pos_z;         // spawn position z
    SHORT Cdir_y;        // spawn direction
    SHORT Motion;        // stored as Timer0; nonzero: Em_init_move starts motion (low byte) in PL_R0_SCENARIO, Routine_1 (high byte) - 1
    SHORT Ctr_flg;       // stored as Timer1; with a nonzero Motion, the Sce_flg of that scripted motion
} SCE_EM_SET1;

typedef struct SCE_EM_SET
{
    UCHAR Opcode;        // opcode
    UCHAR Nop;           // not read
    SCHAR Em_no;         // signed; the work slot is Em_no + 2
    UCHAR Id;            // enemy id
    USHORT Type;         // enemy type
    UCHAR nFloor;        // floor number
    UCHAR Sound_flg;     // stored as the enemy's Se_type
    UCHAR Model_type;    // stored as the enemy's Model_type, MODEL_TYPE_*
    UCHAR Em_set_flg;    // bit in the enemy flag array that blocks the spawn when set; EM_SET_FLG_NONE = none
    SHORT Pos_x;         // spawn position x
    SHORT Pos_y;         // spawn position y
    SHORT Pos_z;         // spawn position z
    SHORT Cdir_y;        // spawn direction
    SHORT Motion;        // stored as Timer0; nonzero: Em_init_move starts motion (low byte) in PL_R0_SCENARIO, Routine_1 (high byte) - 1
    SHORT Ctr_flg;       // stored as Timer1; with a nonzero Motion, the Sce_flg of that scripted motion
    UCHAR Rnd_flg;       // spawn chance in percent, Sce_em_set2 only; 0 or 100 in the records, EB rooms overwrite it (offset 0x16) with Work_copy
    UCHAR Nop1;          // not read; Sce_em_set2 only
} SCE_EM_SET;

typedef struct COL_CHG_SET
{
    UCHAR Opcode;     // opcode
    UCHAR Cc_ctr;     // colour-change control, keeps the slot COL_CHG and 0x40 bits
    UCHAR Cc_cnt;     // colour-change counter
    UCHAR Cc_wait;    // colour-change wait
    UCHAR Cc_num;     // colour-change count
} COL_CHG_SET;

typedef struct AOT_RESET
{
    UCHAR Opcode;    // opcode
    UCHAR Aot;       // AOT slot number, read as signed
    UCHAR Id;        // new AOT handler number
    UCHAR Type;      // new AOT trigger attribute bits
    SHORT Data0;     // new data part halfword 0
    SHORT Data1;     // new data part halfword 1
    SHORT Data2;     // new data part halfword 2
} AOT_RESET;

typedef struct AOT_ON
{
    UCHAR Opcode;    // opcode
    UCHAR Aot;       // AOT slot number
} AOT_ON;

#define ON_KIND_MASK      0xC0  // SUPER_SET/SUPER_ON.Work_type, OBJ_MODEL_SET parent: owner kind, ON_WORLD .. ON_OM
#define ON_NO_MASK        0x3F  // SUPER_SET/SUPER_ON.Work_type, OBJ_MODEL_SET parent: enemy or object number
#define ON_PARTS_NO_MASK  0x7F  // SUPER_SET/SUPER_ON.Work_no: part index, without ON_PARTS

typedef struct SUPER_SET
{
    UCHAR Opcode;       // opcode
    UCHAR Nop;          // not read
    UCHAR Work_type;    // parent: bits 6-7 kind (ON_WORLD .. ON_OM), bits 0-5 enemy or object number
    UCHAR Work_no;      // player and enemy parents: bit 7 selects a part matrix, bits 0-6 the part index
    SHORT Pos_x;        // new X position
    SHORT Pos_y;        // new Y position
    SHORT Pos_z;        // new Z position
    SHORT Cdir_x;       // new direction X
    SHORT Cdir_y;       // new direction Y
    SHORT Cdir_z;       // new direction Z
} SUPER_SET;

typedef struct SUPER_RESET
{
    UCHAR Opcode;    // opcode
    UCHAR Nop;       // not read
    SHORT Cdir_x;    // new direction X
    SHORT Cdir_y;    // new direction Y
    SHORT Cdir_z;    // new direction Z
} SUPER_RESET;

typedef struct PLC_GUN
{
    UCHAR Opcode;       // opcode
    UCHAR Routine_1;    // value for the work's Routine_1 (Routine_0 is set to 4)
} PLC_GUN;

typedef struct CUT_REPLACE
{
    UCHAR Opcode;    // opcode
    UCHAR Cut0;      // first cut number of the pair to swap
    UCHAR Cut1;      // second cut number of the pair to swap
} CUT_REPLACE;

typedef struct SCE_ESPR_KILL
{
    UCHAR Opcode;       // opcode
    UCHAR Esp_id;       // effect id
    UCHAR Esp_type;     // effect type
    UCHAR Work_kind;    // Get_matrix work kind (passed as SCHAR)
    UCHAR Work_no;      // Get_matrix work number, signed (SCHAR)
} SCE_ESPR_KILL;

typedef struct DOOR_MODEL_SET
{
    UCHAR Opcode;         // opcode; not read by Door_model_set
    UCHAR Work_no;        // pDwork slot index
    UCHAR Id;             // stored as DOOR_WORK Id
    UCHAR Type;           // stored as DOOR_WORK Type
    UCHAR Be_flg;         // stored as DOOR_WORK Be_flg
    UCHAR Model_no;       // stored as DOOR_WORK Model_no
    USHORT Attribute2;    // stored as DOOR_WORK Attribute2
    SHORT Attribute;      // stored as DOOR_WORK Attribute
    SHORT Pos_x;          // stored as DOOR_WORK Pos_x
    SHORT Pos_y;          // stored as DOOR_WORK Pos_y
    SHORT Pos_z;          // stored as DOOR_WORK Pos_z
    SHORT Cdir_x;         // stored as DOOR_WORK Cdir_x
    USHORT Cdir_y;        // stored as DOOR_WORK Cdir_y (a SHORT: signed)
    USHORT Cdir_z;        // stored as DOOR_WORK Cdir_z (a SHORT: signed)
} DOOR_MODEL_SET;

typedef struct ITEM_AOT_SET
{
    UCHAR Opcode;       // opcode
    UCHAR Aot;          // AOT slot number
    UCHAR Id;           // AOT handler number, group SCE_ID
    UCHAR Type;         // AOT trigger attribute bits
    UCHAR nFloor;       // floor number
    UCHAR Super;        // parent work selector
    SHORT X;            // trigger box corner x
    SHORT Z;            // trigger box corner z
    USHORT W;           // trigger box width
    USHORT D;           // trigger box depth
    USHORT iItem;       // item id
    USHORT nItem;       // item count
    USHORT Item_flg;    // taken-flag index of the item
    UCHAR Om_no;        // object-model slot of the item (32 or more = none)
    UCHAR Action;       // item action flags (ITEM_ACTION_*)
} ITEM_AOT_SET;

typedef struct SCE_KEY_CK
{
    UCHAR Opcode;    // opcode
    UCHAR Flag;      // result when a masked key is set
    USHORT Key;      // KEY_* action mask to test
} SCE_KEY_CK;

typedef struct SCE_TRG_CK
{
    UCHAR Opcode;      // opcode
    UCHAR Flag;        // result when a masked key is set
    USHORT Key_trg;    // KEY_* action mask to test
} SCE_TRG_CK;

typedef struct SCE_BGM_CONTROL
{
    UCHAR Opcode;    // opcode
    UCHAR Ch;        // BGM channel (BGM_CH), Snd_bgm_ctr code bits 28-31
    UCHAR Op;        // operation (BGM_OP), code bits 24-27
    UCHAR Prog;      // program (BGM_PROG), code bits 16-23
    UCHAR Vol;       // volume + 1, code bits 8-15
    UCHAR Pan;       // pan + 1, code bits 0-7
} SCE_BGM_CONTROL;

typedef struct SCE_ESPR_CONTROL
{
    UCHAR Opcode;       // opcode
    UCHAR Esp_id;       // effect id
    UCHAR Esp_type;     // effect type
    UCHAR Rtn;          // Esp_ctrl routine number
    UCHAR Work_kind;    // Get_matrix work kind (passed as SCHAR)
    UCHAR Work_no;      // Get_matrix work number, signed (SCHAR)
} SCE_ESPR_CONTROL;

typedef struct SCE_FADE_SET
{
    UCHAR Opcode;      // opcode
    UCHAR Work_no;     // fade channel
    UCHAR Hrate;       // Fade_set high byte
    UCHAR Mask_rgb;    // colour mask
    SHORT Add;         // brightness step per frame, sign-extended
} SCE_FADE_SET;

typedef struct SCE_ESPR3D_ON
{
    UCHAR Opcode;        // opcode
    UCHAR Nop;           // not read
    USHORT Esp_id_dt;    // low byte effect id, high byte effect type
    UCHAR Work_kind;     // Get_matrix work kind (passed as SCHAR)
    UCHAR Work_no;       // Get_matrix work number, signed (SCHAR)
    USHORT Mag_late;     // low half of the Esp_call3D bit word (the sprite's Mag)
    SHORT Svec_x;        // position x
    SHORT Svec_y;        // position y
    SHORT Svec_z;        // position z
    SHORT Dsv_x;         // second vector x, stored by Esp_call3D into the sprite's Cdir_x
    SHORT Dsv_y;         // second vector y, stored into Cdir_y
    SHORT Dsv_z;         // second vector z, stored into Cdir_z
    SHORT Dir_y;         // Y direction, signed
} SCE_ESPR3D_ON;

typedef struct MEMBER_CALC
{
    UCHAR Opcode;              // opcode
    UCHAR Nop;                 // not read
    USHORT Operator_Member;    // low byte operation, high byte member number
    SHORT Num;                 // immediate operand
} MEMBER_CALC;

typedef struct MEMBER_CALC2
{
    UCHAR Opcode;      // opcode
    UCHAR Operator;    // operation (CALC_*)
    UCHAR Member;      // member number
    UCHAR Var_no;      // variable number of the operand
} MEMBER_CALC2;

typedef struct SCE_BGMTBL_SET
{
    UCHAR Opcode;         // opcode
    UCHAR Nop;            // not read
    USHORT Stage_room;    // low byte room, high byte stage number from 1
    USHORT Main_sub;      // low byte Main track, high byte Sub track
    USHORT Panvt;         // control bits ORed into the tracks (BGM_PANVT_*)
} SCE_BGMTBL_SET;

typedef struct PLC_ROT
{
    UCHAR Opcode;      // opcode
    UCHAR Free_no;     // target (PLC_ROT_*)
    SHORT Sce_free;    // value to store into Sce_free0 or Sce_free1
} PLC_ROT;

typedef struct XA_ON
{
    UCHAR Opcode;    // opcode
    UCHAR Mode;      // Xa_play mode
    USHORT Num;      // XA segment number
} XA_ON;

typedef struct WEAPON_CHG
{
    UCHAR Opcode;     // opcode
    UCHAR Item_id;    // item id of the new weapon (0 unequips)
} WEAPON_CHG;

typedef struct PLC_CNT
{
    UCHAR Opcode;      // opcode
    UCHAR Move_cnt;    // value for the work's Move_cnt
} PLC_CNT;

typedef struct SCE_SHAKE_ON
{
    UCHAR Opcode;       // opcode
    SCHAR Slide_ofs;    // line_trans slide offset, negated by the handler
    SCHAR Copy_ofs;     // line_trans copy offset
} SCE_SHAKE_ON;

typedef struct MIZU_DIV_SET
{
    UCHAR Opcode;     // opcode
    UCHAR Div_num;    // number of division primitive sets
} MIZU_DIV_SET;

typedef struct KEEP_ITEM_CK
{
    UCHAR Opcode;     // opcode
    UCHAR Item_id;    // item id to look for
} KEEP_ITEM_CK;

typedef struct XA_VOL
{
    UCHAR Opcode;    // opcode
    UCHAR Vol;       // CD volume; 0x80 and above is ignored
} XA_VOL;

typedef struct KAGE_SET
{
    UCHAR Opcode;       // opcode; only sizeof is used, Kage_set reads raw offsets
    UCHAR Work_type;    // work kind (NO_WK .. ALL_WK)
    UCHAR Work_no;      // enemy number for EM_WK, read as signed
    UCHAR R;            // Kage_work_color_set colour byte 0
    UCHAR G;            // Kage_work_color_set colour byte 1
    UCHAR B;            // Kage_work_color_set colour byte 2
    USHORT Half_x;      // shadow Half_x (a SHORT: signed)
    USHORT Half_z;      // shadow Half_z (a SHORT: signed)
    USHORT Off_x;       // shadow Off_x (a SHORT: signed)
    USHORT Off_z;       // shadow Off_z (a SHORT: signed)
} KAGE_SET;

typedef struct CUT_BE_SET
{
    UCHAR Opcode;    // opcode
    UCHAR Fcut;      // from-cut of the first table entry to find
    UCHAR Ofs;       // entries from that one to the entry changed
    UCHAR Be_flg;    // value for its Be_flg
} CUT_BE_SET;

typedef struct SCE_ITEM_LOST
{
    UCHAR Opcode;     // opcode
    UCHAR Item_id;    // item id to remove
} SCE_ITEM_LOST;

typedef struct PLC_GUN_EFF
{
    UCHAR Opcode;    // opcode
} PLC_GUN_EFF;

typedef struct SCE_ESPR_ON2
{
    UCHAR Opcode;        // opcode
    UCHAR Dir_y_id0;     // the sprite's Id2
    USHORT Esp_id_dt;    // low byte effect id, high byte effect type
    UCHAR Work_kind;     // Get_matrix work kind (passed as SCHAR)
    UCHAR Work_no;       // Get_matrix work number, signed (SCHAR)
    USHORT Mag_late;     // low half of the Esp_call2 bit word (the sprite's Mag)
    SHORT Svec_x;        // position x
    SHORT Svec_y;        // position y
    SHORT Svec_z;        // position z
    USHORT Dir_y_id1;    // Y direction; read unsigned, kept in the sprite's SHORT DirY
} SCE_ESPR_ON2;

typedef struct SCE_ESPR_KILL2
{
    UCHAR Opcode;    // opcode
    UCHAR Id2;       // every sprite with this Id2 is killed (Esp_kill2)
} SCE_ESPR_KILL2;

typedef struct PLC_STOP
{
    UCHAR Opcode;    // opcode
} PLC_STOP;

typedef struct AOT_SET_4P
{
    UCHAR Opcode;      // opcode
    UCHAR Aot;         // AOT slot number
    UCHAR Id;          // AOT handler number, group SCE_ID
    UCHAR Type;        // AOT trigger attribute bits
    UCHAR nFloor;      // floor number
    UCHAR Super;       // parent work selector
    SHORT Xz[4][2];    // trigger quad, x/z pairs
    USHORT Data0;      // AOT data halfword 0; meaning depends on the AOT handler
    USHORT Data1;      // AOT data halfword 1
    USHORT Data2;      // AOT data halfword 2
} AOT_SET_4P;

typedef struct DOOR_AOT_SET_4P
{
    UCHAR Opcode;         // opcode
    UCHAR Aot;            // AOT slot number
    UCHAR Id;             // AOT handler number, group SCE_ID
    UCHAR Type;           // AOT trigger attribute bits
    UCHAR nFloor;         // floor number
    UCHAR Super;          // parent work selector
    SHORT Xz[4][2];       // trigger quad, x/z pairs
    IN_DOOR_WORK Door;    // AOT data: destination and lock of the door
} DOOR_AOT_SET_4P;

typedef struct ITEM_AOT_SET_4P
{
    UCHAR Opcode;       // opcode
    UCHAR Aot;          // AOT slot number
    UCHAR Id;           // AOT handler number, group SCE_ID
    UCHAR Type;         // AOT trigger attribute bits
    UCHAR nFloor;       // floor number
    UCHAR Super;        // parent work selector
    SHORT Xz[4][2];     // trigger quad, x/z pairs
    USHORT iItem;       // item id
    USHORT nItem;       // item count
    USHORT Item_flg;    // taken-flag index of the item
    UCHAR Om_no;        // object-model slot of the item (32 or more = none)
    UCHAR Action;       // item action flags (ITEM_ACTION_*)
} ITEM_AOT_SET_4P;

typedef struct LIGHT_POS_SET
{
    UCHAR Opcode;       // opcode
    UCHAR Nop;          // not read
    UCHAR Pos_no;       // light number within the current camera cut
    UCHAR XYZ;          // axis (MEMBER_POS_*)
    USHORT Position;    // new axis position (signed in the light data)
} LIGHT_POS_SET;

typedef struct LIGHT_KIDO_SET
{
    UCHAR Opcode;         // opcode
    UCHAR Brit_no;        // light number within the current camera cut
    USHORT Brightness;    // new falloff distance (LIGHT_CUT_DATA L, point mode)
} LIGHT_KIDO_SET;

typedef struct RBJ_RESET
{
    UCHAR Opcode;    // opcode
} RBJ_RESET;

typedef struct SCE_SCR_MOVE
{
    UCHAR Opcode;    // opcode
    UCHAR Nop;       // not read
    SHORT Scrl_y;    // new vertical scroll offset
} SCE_SCR_MOVE;

typedef struct PARTS_SET
{
    UCHAR Opcode;       // opcode
    UCHAR Nop;          // not read
    UCHAR Ptr;          // body-part index, read as signed
    UCHAR Work_type;    // parts field selector (@scd group PARTS_FIELD, SCE_WORK.H), read as signed
    SHORT Num;          // value to store in the parts field
} PARTS_SET;

typedef struct MOVIE_ON
{
    UCHAR Opcode;      // opcode
    UCHAR Movie_no;    // Init_movie_work movie number
} MOVIE_ON;

typedef struct SPLC_RET
{
    UCHAR Opcode;    // opcode
} SPLC_RET;

typedef struct SPLC_SCE
{
    UCHAR Opcode;    // opcode
} SPLC_SCE;

typedef struct SUPER_ON
{
    UCHAR Opcode;       // opcode
    UCHAR Nop;          // not read
    UCHAR Work_type;    // parent: bits 6-7 kind (ON_WORLD .. ON_OM), bits 0-5 enemy or object number
    UCHAR Work_no;      // player and enemy parents: bit 7 selects a part matrix, bits 0-6 the part index
    SHORT Mat_x;        // new local-matrix position X
    SHORT Mat_y;        // new local-matrix position Y
    SHORT Mat_z;        // new local-matrix position Z
    SHORT Rot_x;        // new rotation X
    SHORT Rot_y;        // new rotation Y
    SHORT Rot_z;        // new rotation Z
} SUPER_ON;

typedef struct MIRROR_SET
{
    UCHAR Opcode;      // opcode
    UCHAR Flag;        // G.Mirror_flg (mirror plane axis)
    SHORT Position;    // mirror plane position
    SHORT Min;         // mirror lower bound along its other horizontal axis
    SHORT Max;         // mirror upper bound along its other horizontal axis
} MIRROR_SET;

typedef struct SCE_FADE_ADJUST
{
    UCHAR Opcode;        // opcode
    UCHAR No;            // fade channel
    SHORT Brightness;    // fade brightness
} SCE_FADE_ADJUST;

typedef struct SCE_ESPR3D_ON2
{
    UCHAR Opcode;        // opcode
    UCHAR Dir_y_id0;     // the sprite's Id2
    USHORT Esp_id_dt;    // low byte effect id, high byte effect type
    UCHAR Work_kind;     // Get_matrix work kind (passed as SCHAR)
    UCHAR Work_no;       // Get_matrix work number, signed (SCHAR)
    USHORT Mag_late;     // low half of the Esp_call3D2 bit word (the sprite's Mag)
    SHORT Svec_x;        // position x
    SHORT Svec_y;        // position y
    SHORT Svec_z;        // position z
    SHORT Dsv_x;         // second vector x, stored into the sprite's Cdir_x
    SHORT Dsv_y;         // second vector y, stored into Cdir_y
    SHORT Dsv_z;         // second vector z, stored into Cdir_z
    USHORT Dir_y_id1;    // Y direction; read unsigned, kept in the sprite's SHORT DirY
} SCE_ESPR3D_ON2;

typedef struct SCE_ITEM_GET
{
    UCHAR Opcode;     // opcode
    UCHAR Item_id;    // item id
    UCHAR Num;        // item count
} SCE_ITEM_GET;

typedef struct SCE_LINE_START
{
    UCHAR Opcode;    // opcode
    UCHAR Ot_no;     // line_mode_set ordering table number
    USHORT Prio;     // line_mode_set ordering table slot
} SCE_LINE_START;

typedef struct SCE_LINE_MAIN
{
    UCHAR Opcode;       // opcode
    UCHAR Line_no;      // screen line number
    SHORT Slide_ofs;    // line_trans slide offset
    SHORT Copy_ofs;     // line_trans copy offset
} SCE_LINE_MAIN;

typedef struct SCE_LINE_END
{
    UCHAR Opcode;    // opcode
} SCE_LINE_END;

typedef struct SCE_PARTS_BOMB
{
    UCHAR Opcode;    // opcode
    UCHAR Nop;       // not read
    UCHAR Ptr;       // body-part index
    UCHAR Poly_R;    // Poly_rgb byte 0
    UCHAR Poly_G;    // Poly_rgb byte 1
    UCHAR Poly_B;    // Poly_rgb byte 2
    SHORT Free0;     // PartsBomb V0_x of the part
    SHORT Free2;     // PartsBomb V0_z of the part
    SHORT Free6;     // PartsBomb Gxz of the part
    SHORT Free1;     // PartsBomb V0_y of the part
    SHORT Free3;     // PartsBomb G of the part
} SCE_PARTS_BOMB;

typedef struct SCE_PARTS_DOWN
{
    UCHAR Opcode;    // opcode
    UCHAR Ptr;       // body-part index
    SHORT Old_x;     // part Old_x
    SHORT Old_z;     // part Old_z
    SHORT Old_y;     // part Old_y
    SHORT Timer1;    // stored into Timer1 as a byte
    SHORT Old_x2;    // part Old_x2
    SHORT Old_y2;    // part Old_y2
    SHORT Old_z2;    // part Old_z2
} SCE_PARTS_DOWN;

typedef struct LIGHT_COLOR_SET
{
    UCHAR Opcode;    // opcode
    UCHAR Col_no;    // light number within the current camera cut
    UCHAR R;         // colour byte 0
    UCHAR G;         // colour byte 1
    UCHAR B;         // colour byte 2
    UCHAR Nop;       // not read
} LIGHT_COLOR_SET;

typedef struct LIGHT_POS_SET2
{
    UCHAR Opcode;       // opcode
    UCHAR Lit_no;       // pLight index (camera cut)
    UCHAR Pos_no;       // light number within that entry
    UCHAR XYZ;          // axis (MEMBER_POS_*)
    USHORT Position;    // new axis position
} LIGHT_POS_SET2;

typedef struct LIGHT_KIDO_SET2
{
    UCHAR Opcode;         // opcode
    UCHAR Nop;            // not read
    UCHAR Lit_no;         // pLight index (camera cut)
    UCHAR Brit_no;        // light number within that entry
    USHORT Brightness;    // new falloff distance (LIGHT_CUT_DATA L, point mode)
} LIGHT_KIDO_SET2;

typedef struct LIGHT_COLOR_SET2
{
    UCHAR Opcode;    // opcode
    UCHAR Lit_no;    // pLight index (camera cut)
    UCHAR Col_no;    // light number within that entry
    UCHAR R;         // colour byte 0
    UCHAR G;         // colour byte 1
    UCHAR B;         // colour byte 2
} LIGHT_COLOR_SET2;

typedef struct SE_VOL
{
    UCHAR Opcode;    // opcode
    UCHAR Rate;      // percent applied to Volume_Se while no volume is saved
} SE_VOL;

typedef struct SCE_ITEM_CMP
{
    UCHAR Opcode;      // opcode
    UCHAR Operator;    // comparison operator (EQ .. AND)
    UCHAR Val;         // value the equipped item's quantity is compared with
} SCE_ITEM_CMP;

typedef struct SCE_ESPR_TASK
{
    UCHAR Opcode;       // opcode
    UCHAR Work_kind;    // Get_matrix work kind; ALL_WK kills every sprite
    UCHAR Work_no;      // Get_matrix work number, signed (SCHAR)
} SCE_ESPR_TASK;

typedef struct PLC_HEAL
{
    UCHAR Opcode;    // opcode
} PLC_HEAL;

typedef struct ST_MAP_HINT
{
    UCHAR Opcode;    // opcode
    UCHAR dm00;      // stored into St.dm00
} ST_MAP_HINT;

typedef struct SCE_EM_POS_CK
{
    UCHAR Opcode;    // opcode
    UCHAR Em_no0;    // G.pEnemy index of the first enemy
    UCHAR Em_no1;    // G.pEnemy index of the second enemy
    UCHAR Flg;       // Sca_ck_line Flg
    USHORT Att;      // line-check attribute
} SCE_EM_POS_CK;

typedef struct POISON_CK
{
    UCHAR Opcode;    // opcode
} POISON_CK;

typedef struct POISON_CLR
{
    UCHAR Opcode;    // opcode
} POISON_CLR;

typedef struct SCE_ITEM_LOST2
{
    UCHAR Opcode;     // opcode
    UCHAR Item_id;    // item id
    UCHAR Num;        // quantity to remove
} SCE_ITEM_LOST2;

typedef struct EVT_NEXT2
{
    UCHAR Opcode;    // opcode
} EVT_NEXT2;

typedef struct VIB_SET0
{
    UCHAR Opcode;    // opcode
    UCHAR Nop;       // not read
    USHORT data0;    // rumble duration
    USHORT data1;    // start delay
} VIB_SET0;

typedef struct VIB_SET1
{
    UCHAR Opcode;    // opcode
    UCHAR Id;        // large-motor power (not an identifier)
    USHORT data0;    // rumble duration
    USHORT data1;    // start delay
} VIB_SET1;

typedef struct VIB_FADE_SET
{
    UCHAR Opcode;    // opcode
    UCHAR Nop;       // not read
    UCHAR data0;     // start power
    UCHAR data1;     // end power
    USHORT data2;    // ramp duration
    USHORT data3;    // start delay
} VIB_FADE_SET;

typedef struct ITEM_AOT_SET2
{
    UCHAR Opcode;       // opcode
    UCHAR Aot;          // AOT slot number
    UCHAR Id;           // AOT handler number, group SCE_ID
    UCHAR Type;         // AOT trigger attribute bits
    UCHAR nFloor;       // floor number
    UCHAR Super;        // parent work selector
    SHORT X;            // trigger box corner x
    SHORT Z;            // trigger box corner z
    USHORT W;           // trigger box width
    USHORT D;           // trigger box depth
    USHORT iItem;       // item id
    USHORT nItem;       // item count
    USHORT Item_flg;    // taken-flag index of the item
    UCHAR Om_no;        // object-model slot of the item (32 or more = none)
    UCHAR Action;       // item action flags (ITEM_ACTION_*)
    UCHAR Rnd_flg;      // percent chance of setting the extra-data flag instead of the taken flag
    UCHAR Nop;          // not read
} ITEM_AOT_SET2;

typedef struct SCE_AOT2
{
    UCHAR Id;          // same four leading bytes as SCE_AOT; the quad variant, read by SCE_AT.C through casts
    UCHAR Type;        // flags
    UCHAR nFloor;      // floor the area is active on
    UCHAR Super;       // as SCE_AOT Super
    SHORT Xz[4][2];    // area quad, x/z pairs
    USHORT Data[0];    // +0x14: variable-length trailing data
} SCE_AOT2;

typedef struct BOX
{
    SHORT X;     // corner X (smallest)
    SHORT Z;     // corner Z (smallest)
    USHORT W;    // width
    USHORT D;    // depth
} BOX;

typedef struct SCE_ITEM_DATA
{
    SHORT iItem;       // item id
    SHORT nItem;       // item count (Sce_Item forces 2 for item 0x1E under SYS_WESTERN_VER)
    SHORT Item_flg;    // taken-flag index into Item_flg/Item_flg2
    UCHAR Om_no;       // index of the item's object model
    UCHAR Action;      // action flags (bit 0 = ITEM_ACTION_KNEEL)
} SCE_ITEM_DATA;

typedef struct AT_DATA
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
} AT_DATA;

#endif      // _SCE_SCRIPT_H_
