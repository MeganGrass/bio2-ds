/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\def\BYTECODE.H
 */

#ifndef _BYTECODE_H_
#define _BYTECODE_H_

/*
    script record layouts. pSce->Data points at the record, whose first byte is
    the opcode. The handlers read some bytes and halfwords by raw offset rather
    than through these fields.
    Where a field is read as unsigned in one handler and signed in another, the
    field keeps the type the handler uses so the generated code does not change.
    The records are in Sce_jmp_tbl order (SCE0.C): each is placed at the first
    table entry whose handler uses it. The layouts that no opcode handler uses
    follow them.
 */

// Ifel_ck's script record
struct tagIFEL_CK
{
    UCHAR Opcode;    // opcode
    UCHAR Nop;       // not read
    USHORT Ofs;      // jump offset from the record end
};

// Else_ck's script record
struct tagELSE_CK
{
    UCHAR Opcode;    // opcode
    UCHAR Nop;       // not read
    USHORT Ofs;      // jump offset from the record start
};

// Sleep's script record
struct tagSLEEP
{
    UCHAR Opcode;      // opcode
    UCHAR Sleeping;    // opcode of the Sleeping step that follows
    USHORT Lcnt;       // frames to sleep
};

// For's script record
struct tagFOR
{
    UCHAR Opcode;    // opcode
    UCHAR Nop;       // not read
    SHORT Ofs;       // offset to the break target from the end of this record
    SHORT Lcnt;      // loop count
};

// While's script record
struct tagWHILE
{
    UCHAR Opcode;          // opcode
    UCHAR ConditionLen;    // byte length of the condition terms
    SHORT Ofs;             // offset to the break target from the end of this record
};

/*
    Condition term of While_main: SHORT logic operator at +0
    and the opcode byte of the next term at +2 (dispatched via Sce_jmp_tbl).
*/
struct tagSCE_COND
{
    SHORT Logic_op; // logic operator joining the following term to the result so far (0 = and, nonzero = or)
    UCHAR Op; // opcode of the next condition term
};

// Do's script record
struct tagDO
{
    UCHAR Opcode;    // opcode
    UCHAR Nop;       // not read
    SHORT Ofs;       // offset to the break target from the end of this record
};

// Switch's script record
struct tagSWITCH
{
    UCHAR Opcode;     // opcode
    UCHAR Work_no;    // index of the save halfword switched on, counted from F_atari
    USHORT Ofs;       // offset to the break target from the end of this record
};

// Case's script record
struct tagCASE
{
    UCHAR Opcode;        // case marker
    UCHAR Nop;           // not read
    USHORT Ofs;          // offset to the next case from the end of this record
    SHORT Expression;    // case value to compare against
};

// Goto's script record
struct tagGOTO
{
    UCHAR Opcode;      // opcode
    UCHAR Ifel_ctr;    // if/else nesting counter to restore
    UCHAR Loop_ctr;    // loop nesting counter to restore
    UCHAR Nop;         // not read
    SHORT Ofs;         // jump offset from this record
};

/*
    leading 4 bytes of For2's 6-byte script record; +4 is not read, +5 is the number of the
    variable holding the loop count
 */
struct tagFOR2
{
    UCHAR Opcode;    // opcode
    UCHAR Nop0;      // not read
    SHORT Ofs;       // offset to the break target from the end of the record
};

// Ck's script record
struct tagCK
{
    UCHAR Opcode;        // opcode
    UCHAR Flag;          // flag group (Flg_addr index)
    /*
        bits 0-4 = bit in the ULONG, counted from the most significant bit,
        bits 5-7 = word index (byte offset (value >> 3) & 0x1C) inside the flag group,
        bits 8+ = 0 means invert
    */
    USHORT Bit_OnOff;
};

// Cmp's script record
struct tagCMP
{
    UCHAR Opcode;            // opcode
    UCHAR Nop;               // not read
    USHORT Flag_Operator;    // low byte variable number, high byte comparison operator
    SHORT Num;               // value to compare against
};

// Save's script record (no typedef: SAVE is an enum constant in MEM_CARD.H)
struct tagSAVE
{
    UCHAR Opcode;    // opcode
    UCHAR Flag;      // destination variable number
    SHORT Num;       // value to store
};

// Calc's script record
struct tagCALC
{
    UCHAR Opcode;            // opcode
    UCHAR Nop;               // not read
    USHORT Operator_Flag;    // low byte operation, high byte destination variable number
    SHORT Num;               // immediate operand
};

// Message_on's script record
struct tagMESSAGE_ON
{
    UCHAR Opcode;        // opcode
    UCHAR Nop;           // not read
    UCHAR Mess_no;       // message number
    UCHAR Attr;          // message attribute
    USHORT Stop_data;    // high half of the message stop-flag mask
};

// AOT entry: Aot_set and the other *_aot_set handlers point G.Sce_aot at byte 2 of their script record
struct tagSCE_AOT
{
    UCHAR Id;       // handler number, group SCE_ID (index into Sce_at_jump_tbl); SCE_NOTHING marks it inert
    UCHAR Type;     // trigger attribute bits: who triggers it, SAT_MANUAL, SAT_FRONT, SAT_UNDER, SCE_POINT4
    UCHAR nFloor;   // floor number the trigger is active on; bit 7 set = any floor
    UCHAR Super;    // bit 7: X/Z are relative to a work; bit 6: enemy (else object model); bits 0-5: its number
    SHORT X;        // trigger box corner X (with SCE_POINT4, the four X/Z points start here)
    SHORT Z;        // trigger box corner Z
    USHORT W;       // trigger box width
    USHORT D;       // trigger box depth
    USHORT Data[0]; // +0x0C: AOT data, zero-length array
};

// Obj_model_set's script record
struct tagOBJ_MODEL_SET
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
};

// Speed_set's script record
struct tagSPEED_SET
{
    UCHAR Opcode;      // opcode
    UCHAR Spd_type;    // index of the speed halfword, counted from Spd_x
    USHORT Num;        // speed value, signed (stored into a SHORT)
};

// Pos_set's script record
struct tagPOS_SET
{
    UCHAR Opcode;    // opcode
    UCHAR Nop;       // not read
    SHORT Pos_x;     // new X position
    SHORT Pos_y;     // new Y position
    SHORT Pos_z;     // new Z position
};

// Dir_set's script record
struct tagDIR_SET
{
    UCHAR Opcode;    // opcode
    UCHAR Nop;       // not read
    SHORT Cdir_x;    // new direction X
    SHORT Cdir_y;    // new direction Y
    SHORT Cdir_z;    // new direction Z
};

// Member_set's script record
struct tagMEMBER_SET
{
    UCHAR Opcode;    // opcode
    UCHAR Member;    // member number
    SHORT Num;       // value to store in the member field
};

// Sca_id_set's script record
struct tagSCA_ID_SET
{
    UCHAR Opcode;     // opcode
    UCHAR Col_no;     // SCA entry number
    USHORT Id;        // bits 7..15 replace those of the target SCA_DATA.Id
};

// Dir_ck's script record
struct tagDIR_CK
{
    UCHAR Opcode;     // opcode
    UCHAR Nop;        // not read
    SHORT Vec_x;      // target point X
    SHORT Vec_z;      // target point Z
    SHORT Add_dir;    // angular tolerance
};

// Member_cmp's script record
struct tagMEMBER_CMP
{
    UCHAR Opcode;              // opcode
    UCHAR Nop;                 // not read
    USHORT Member_Operator;    // low byte member number, high byte comparison operator
    SHORT Num;                 // value to compare against
};

// Plc_dest's script record (Dest_x/Dest_z are kept signed)
struct tagPLC_DEST
{
    UCHAR Opcode;        // opcode
    UCHAR Nop;           // not read
    UCHAR Routine_1;     // value for the work's Routine_1
    UCHAR Set_flg_no;    // stored as the work's Set_flg_no
    SHORT Dest_x;        // destination x
    SHORT Dest_z;        // destination z
};

// Plc_neck's script record
struct tagPLC_NECK
{
    UCHAR Opcode;           // opcode
    UCHAR Neck_flg;         // neck mode (NECK_*)
    SHORT Neck_point_x;     // COORD: target x. TRACE: work type. YES, NO: swing count
    SHORT Neck_point_y;     // COORD: target y. TRACE: enemy number. ANGLE: yaw from the body. YES, NO: overwritten
    SHORT Neck_point_z;     // COORD: target z. ANGLE: pitch. YES, NO: 0, set to 1 when the swing starts
    USHORT Free;            // neck turn steps (not padding): low byte yaw, high byte pitch
};

// Plc_flg's script record
struct tagPLC_FLG
{
    UCHAR Opcode;      // opcode
    UCHAR Operator;    // operation (PLC_FLG_*)
    USHORT Num;        // value to set/OR/XOR into Sce_flg
};

// Sce_em_set and Sce_em_set2's script record (SCE2.C); Rnd_flg belongs to Sce_em_set2 only
struct tagSCE_EM_SET
{
    UCHAR Opcode;     // opcode
    UCHAR Nop;        // not read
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
    UCHAR Rnd_flg;    // spawn chance in percent, read by Sce_em_set2
};

/*
    Aot_reset's script record. Data0..Data2 are copied to +0, +2 and +4 of the data part of the aot entry; their
    meaning depends on the AOT's handler.
*/
struct tagAOT_RESET
{
    UCHAR Opcode;    // opcode
    UCHAR Aot;       // AOT slot number, read as signed
    UCHAR Id;        // new AOT handler number
    UCHAR Type;      // new AOT trigger attribute bits
    SHORT Data0;     // new data part halfword 0
    SHORT Data1;     // new data part halfword 1
    SHORT Data2;     // new data part halfword 2
};

// Super_set's script record
struct tagSUPER_SET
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
};

// Super_reset's script record
struct tagSUPER_RESET
{
    UCHAR Opcode;    // opcode
    UCHAR Nop;       // not read
    SHORT Cdir_x;    // new direction X
    SHORT Cdir_y;    // new direction Y
    SHORT Cdir_z;    // new direction Z
};

// Door_model_set's script record, read in place from pSce->Data; most fields are named by the DOOR_WORK field they fill
struct tagDOOR_MODEL_SET
{
    UCHAR Opcode;          // opcode; not read by Door_model_set
    UCHAR Work_no;         // pDwork slot index
    UCHAR Id;              // stored as DOOR_WORK Id
    UCHAR Type;            // stored as DOOR_WORK Type
    UCHAR Be_flg;          // stored as DOOR_WORK Be_flg
    UCHAR Model_no;        // stored as DOOR_WORK Model_no
    USHORT Attribute2;     // stored as DOOR_WORK Attribute2
    SHORT Attribute;       // stored as DOOR_WORK Attribute
    SHORT Pos_x;           // stored as DOOR_WORK Pos_x
    SHORT Pos_y;           // stored as DOOR_WORK Pos_y
    SHORT Pos_z;           // stored as DOOR_WORK Pos_z
    SHORT Cdir_x;          // stored as DOOR_WORK Cdir_x
    USHORT Cdir_y;         // stored as DOOR_WORK Cdir_y (a SHORT: signed)
    USHORT Cdir_z;         // stored as DOOR_WORK Cdir_z (a SHORT: signed)
};

// leading 20 bytes of Item_aot_set's script record; Om_no and Action follow
struct tagITEM_AOT_SET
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
};

// Sce_key_ck's script record
struct tagSCE_KEY_CK
{
    UCHAR Opcode;    // opcode
    UCHAR Flag;      // result when a masked key is set
    USHORT Key;      // KEY_* action mask to test
};

// Sce_trg_ck's script record
struct tagSCE_TRG_CK
{
    UCHAR Opcode;      // opcode
    UCHAR Flag;        // result when a masked key is set
    USHORT Key_trg;    // KEY_* action mask to test
};

// Sce_fade_set's script record
struct tagSCE_FADE_SET
{
    UCHAR Opcode;      // opcode
    UCHAR Work_no;     // fade channel
    UCHAR Hrate;       // Fade_set high byte
    UCHAR Mask_rgb;    // colour mask
    SHORT Add;         // brightness step per frame, sign-extended
};

// Sce_espr3d_on's script record
struct tagSCE_ESPR3D_ON
{
    UCHAR Opcode;         // opcode
    UCHAR Nop;            // not read
    USHORT Esp_id_dt;     // low byte effect id, high byte effect type
    UCHAR Work_kind;      // Get_matrix work kind (passed as SCHAR)
    UCHAR Work_no;        // Get_matrix work number, signed (SCHAR)
    USHORT Mag_late;      // low half of the Esp_call3D bit word (the sprite's Mag)
    SHORT Svec_x;         // position x
    SHORT Svec_y;         // position y
    SHORT Svec_z;         // position z
    SHORT Dsv_x;          // second vector x, stored by Esp_call3D into the sprite's Cdir_x
    SHORT Dsv_y;          // second vector y, stored into Cdir_y
    SHORT Dsv_z;          // second vector z, stored into Cdir_z
    SHORT Dir_y;          // Y direction, signed
};

// Member_calc's script record
struct tagMEMBER_CALC
{
    UCHAR Opcode;              // opcode
    UCHAR Nop;                 // not read
    USHORT Operator_Member;    // low byte operation, high byte member number
    SHORT Num;                 // immediate operand
};

// Plc_rot's script record (Sce_free is kept signed)
struct tagPLC_ROT
{
    UCHAR Opcode;      // opcode
    UCHAR Free_no;     // target (PLC_ROT_*)
    SHORT Sce_free;    // value to store into Sce_free0 or Sce_free1
};

// Xa_on's script record
struct tagXA_ON
{
    UCHAR Opcode;    // opcode
    UCHAR Mode;      // Xa_play mode
    USHORT Num;      // XA segment number
};

// Kage_set's script record (only its size is used; Kage_set reads the raw offsets)
struct tagKAGE_SET
{
    UCHAR Opcode;       // opcode
    UCHAR Work_type;    // work kind (NO_WK .. ALL_WK)
    UCHAR Work_no;      // enemy number for EM_WK, read as signed
    UCHAR R;            // Kage_work_color_set colour byte 0
    UCHAR G;            // Kage_work_color_set colour byte 1
    UCHAR B;            // Kage_work_color_set colour byte 2
    USHORT Half_x;      // shadow Half_x (a SHORT: signed)
    USHORT Half_z;      // shadow Half_z (a SHORT: signed)
    USHORT Off_x;       // shadow Off_x (a SHORT: signed)
    USHORT Off_z;       // shadow Off_z (a SHORT: signed)
};

// Sce_espr_on2's script record
struct tagSCE_ESPR_ON2
{
    UCHAR Opcode;         // opcode
    UCHAR Dir_y_id0;      // the sprite's Id2
    USHORT Esp_id_dt;     // low byte effect id, high byte effect type
    UCHAR Work_kind;      // Get_matrix work kind (passed as SCHAR)
    UCHAR Work_no;        // Get_matrix work number, signed (SCHAR)
    USHORT Mag_late;      // low half of the Esp_call2 bit word (the sprite's Mag)
    SHORT Svec_x;         // position x
    SHORT Svec_y;         // position y
    SHORT Svec_z;         // position z
    USHORT Dir_y_id1;     // Y direction; read unsigned, kept in the sprite's SHORT DirY
};

// leading 28 bytes of Item_aot_set_4p's script record; Om_no and Action follow
struct tagITEM_AOT_SET_4P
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
};

// Light_pos_set's script record (Position is kept signed in the light data)
struct tagLIGHT_POS_SET
{
    UCHAR Opcode;       // opcode
    UCHAR Nop;          // not read
    UCHAR Pos_no;       // light number within the current camera cut
    UCHAR XYZ;          // axis (MEMBER_POS_*)
    USHORT Position;    // new axis position
};

// Light_kido_set's script record
struct tagLIGHT_KIDO_SET
{
    UCHAR Opcode;         // opcode
    UCHAR Brit_no;        // light number within the current camera cut
    USHORT Brightness;    // new falloff distance (LIGHT_CUT_DATA L, point mode)
};

// Sce_scr_move's script record (Scrl_y is kept signed)
struct tagSCE_SCR_MOVE
{
    UCHAR Opcode;    // opcode
    UCHAR Nop;       // not read
    SHORT Scrl_y;    // new vertical scroll offset
};

// Parts_set's script record
struct tagPARTS_SET
{
    UCHAR Opcode;       // opcode
    UCHAR Nop;          // not read
    UCHAR Ptr;          // body-part index, read as signed
    UCHAR Work_type;    // parts field selector (@scd group PARTS_FIELD, SCENARIO.H), read as signed
    SHORT Num;          // value to store in the parts field
};

// Super_on's script record
struct tagSUPER_ON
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
};

// Mirror_set's script record (fields are kept signed)
struct tagMIRROR_SET
{
    UCHAR Opcode;      // opcode
    UCHAR Flag;        // G.Mirror_flg (mirror plane axis)
    SHORT Position;    // mirror plane position
    SHORT Min;         // mirror lower bound along its other horizontal axis
    SHORT Max;         // mirror upper bound along its other horizontal axis
};

// Sce_fade_adjust's script record
struct tagSCE_FADE_ADJUST
{
    UCHAR Opcode;        // opcode
    UCHAR No;            // fade channel
    SHORT Brightness;    // fade brightness
};

// Sce_espr3d_on2's script record
struct tagSCE_ESPR3D_ON2
{
    UCHAR Opcode;         // opcode
    UCHAR Dir_y_id0;      // the sprite's Id2
    USHORT Esp_id_dt;     // low byte effect id, high byte effect type
    UCHAR Work_kind;      // Get_matrix work kind (passed as SCHAR)
    UCHAR Work_no;        // Get_matrix work number, signed (SCHAR)
    USHORT Mag_late;      // low half of the Esp_call3D2 bit word (the sprite's Mag)
    SHORT Svec_x;         // position x
    SHORT Svec_y;         // position y
    SHORT Svec_z;         // position z
    SHORT Dsv_x;          // second vector x, stored into the sprite's Cdir_x
    SHORT Dsv_y;          // second vector y, stored into Cdir_y
    SHORT Dsv_z;          // second vector z, stored into Cdir_z
    USHORT Dir_y_id1;     // Y direction; read unsigned, kept in the sprite's SHORT DirY
};

// Sce_line_start's script record
struct tagSCE_LINE_START
{
    UCHAR Opcode;    // opcode
    UCHAR Ot_no;     // line_mode_set ordering table number
    USHORT Prio;     // line_mode_set ordering table slot
};

// Sce_line_main's script record
struct tagSCE_LINE_MAIN
{
    UCHAR Opcode;       // opcode
    UCHAR Line_no;      // screen line number
    SHORT Slide_ofs;    // line_trans slide offset
    SHORT Copy_ofs;     // line_trans copy offset
};

// Sce_parts_bomb's script record
struct tagSCE_PARTS_BOMB
{
    UCHAR Opcode;    // opcode
    UCHAR Nop;       // not read
    UCHAR Ptr;       // body-part index
    UCHAR Poly_R;    // Poly_rgb byte 0
    UCHAR Poly_G;    // Poly_rgb byte 1
    UCHAR Poly_B;    // Poly_rgb byte 2
    SHORT Free0;     // part Free[0]
    SHORT Free2;     // part Free[2]
    SHORT Free6;     // part Free[6]
    SHORT Free1;     // part Free[1]
    SHORT Free3;     // part Free[3]
};

// Sce_parts_down's script record; each field from +2 is named by the part member it sets
struct tagSCE_PARTS_DOWN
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
};

// Light_pos_set2's script record
struct tagLIGHT_POS_SET2
{
    UCHAR Opcode;       // opcode
    UCHAR Lit_no;       // pLight index (camera cut)
    UCHAR Pos_no;       // light number within that entry
    UCHAR XYZ;          // axis (MEMBER_POS_*)
    USHORT Position;    // new axis position
};

// Light_kido_set2's script record
struct tagLIGHT_KIDO_SET2
{
    UCHAR Opcode;         // opcode
    UCHAR Nop;            // not read
    UCHAR Lit_no;         // pLight index (camera cut)
    UCHAR Brit_no;        // light number within that entry
    USHORT Brightness;    // new falloff distance (LIGHT_CUT_DATA L, point mode)
};

// Sce_em_pos_ck's script record
struct tagSCE_EM_POS_CK
{
    UCHAR Opcode;    // opcode
    UCHAR Em_no0;    // G.pEnemy index of the first enemy
    UCHAR Em_no1;    // G.pEnemy index of the second enemy
    UCHAR Flg;       // Sca_ck_line Flg
    USHORT Att;      // line-check attribute
};

// Vib_set0's script record
struct tagVIB_SET0
{
    UCHAR Opcode;    // opcode
    UCHAR Nop;       // not read
    USHORT data0;    // rumble duration
    USHORT data1;    // start delay
};

// Vib_set1's script record
struct tagVIB_SET1
{
    UCHAR Opcode;    // opcode
    UCHAR Id;        // large-motor power (not an identifier)
    USHORT data0;    // rumble duration
    USHORT data1;    // start delay
};

// Vib_fade_set's script record
struct tagVIB_FADE_SET
{
    UCHAR Opcode;    // opcode
    UCHAR Nop;       // not read
    UCHAR data0;     // start power
    UCHAR data1;     // end power
    USHORT data2;    // ramp duration
    USHORT data3;    // start delay
};

// layouts that no Sce_jmp_tbl handler uses: area data, boxes and AOT data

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
    UCHAR Door_type;     // door style, group DOOR_TYPE, bit 7 = NOBU2
    UCHAR Knock_type;    // not read by any C code in Bio2
    UCHAR Key_id;        // bit 7: needs unlocking; bits 0-5: Key_flg bit that records it unlocked
    UCHAR Key_type;      // group DOOR_KEY or the item id of the key
    UCHAR Free;          // padding
};

struct tagSCE_ITEM_DATA
{
    SHORT iItem;       // item id
    SHORT nItem;       // item count (Sce_Item forces 2 for item 0x1E under SYS_ALT_DATA_SET)
    SHORT Item_flg;    // taken-flag index into Item_flg/Item_flg2
    UCHAR Om_no;       // index of the item's object model
    UCHAR Action;      // action flags (bit 0 = ITEM_ACTION_KNEEL)
};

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
