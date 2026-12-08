/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\def\SCENARIO.H
 */

/*
    Scenario-script constants: the named values of the operands of the room-script opcodes
    (SCE0.C, SCE1.C, SCE2.C, SCE_AT.C). Compiled into the game, and read by tools\scd\scd.exe, which
    uses it to name operands in decompiled room scripts and to resolve the names in scripts it
    compiles.

    Every "// @scd <group> <enum|flags>" line starts a group: the #define lines below it, up to
    the next tag, are its members. An enum group is matched by exact value; a flags group is a
    bit mask, written as the members OR'ed together. tools\scd\scd.exe attaches a group to the opcode
    parameters it applies to; the opcode prototypes with their parameters are in tools\scd\SCD_OP.H and
    the operators and variable numbers that are only used by scripts are in tools\scd\SCD_DEF.H.
*/

#ifndef SCENARIO_H
#define SCENARIO_H

// Aot Id (Aot_set, Aot_set_4p, Aot_reset, Door_aot_set*, Item_aot_set*): the kind of trigger area.
// The values index Sce_at_jump_tbl in SCE_AT.C.
// @scd SCE_ID enum
#define SCE_NOTHING   0  // no event
#define SCE_DOOR      1  // door
#define SCE_ITEM      2  // item
#define SCE_NORMAL    3  // generic event
#define SCE_MESSAGE   4  // message display
#define SCE_EVENT     5  // scripted event
#define SCE_FLAG_CHG  6  // flag change
#define SCE_WATER     7  // water
#define SCE_MOVE      8  // move
#define SCE_SAVE      9  // save point
#define SCE_ITEMBOX   10 // item box
#define SCE_DAMAGE    11 // damage
#define SCE_STATUS    12 // status
#define SCE_HIKIDASHI 13 // drawer
#define SCE_WINDOWS   14 // computer

// Aot Type (the Type operand of the Aot_set family): which actors and which approach directions
// trigger the area. SCE_POINT4 is OR'ed into the byte by the handlers of the *_4p opcodes;
// retail bytes have it clear.
// @scd SCE_TYPE flags
#define SAT_AUTO   0x00 // automatic trigger
#define SAT_PL     0x01 // triggered by player
#define SAT_EM     0x02 // triggered by enemy
#define SAT_OM     0x04 // triggered by object models (the Ob_model loop of Sce_at_check)
#define SAT_SU     0x08 // triggered by the sub-player (G.pEnemy[1])
#define SAT_MANUAL 0x10 // manually triggered
#define SAT_FRONT  0x20 // triggers from the front
#define SAT_UNDER  0x40 // triggers from underneath
#define SCE_POINT4 0x80 // Xz[4][2] is used instead of X, Z, W, D

// Aot nFloor operand: the floor level the area is on, or SCE_FLOOR_ANY.
// @scd AOT_FLOOR flags
#define SCE_FLOOR_ANY (1 << 7) // the floor is not compared

// Aot Super operand: the enemy or object the area moves with. This is not the ON_WORLD, ON_PL, ON_EM,
// ON_OM encoding of Super_set.
// @scd AOT_SUPER flags
#define SCE_SUPER_ATTACH  (1 << 7) // X and Z are relative to that work
#define SCE_SUPER_ENEMY   (1 << 6) // the work is G.pEnemy[n] (clear: G.Ob_model[n])
#define SCE_SUPER_NO_MASK 0x3F     // n

// Flag banks (Ck, Set, and the Data0 operand of a SCE_FLAG_CHG Aot). The value indexes Flg_addr[]
// in SCE1.C. Banks 0-2 are 32-bit words addressed by bit index (see SYS_*, STAT_*, STOP_* in FLAG.H).
// @scd FLAG_BANK enum
#define FLAG_SYSTEM     0  // G.System_flg
#define FLAG_STATUS     1  // G.Status_flg
#define FLAG_STOP       2  // G.Stop_flg
#define FLAG_SCENARIO   3  // G.Savedata.Scenario_flg
#define FLAG_COMMON     4  // G.Savedata.Common_flg
#define FLAG_ROOM       5  // G.Savedata.Room_flg
#define FLAG_ENEMY      6  // G.Savedata.Enemy_flg
#define FLAG_ENEMY_2    7  // G.Savedata.Enemy_flg2
#define FLAG_ITEM       8  // G.Savedata.Item_flg
#define FLAG_MAP        9  // G.Savedata.Map_flg
#define FLAG_USE        10 // G.Use_flg
#define FLAG_MESSAGE             11 // Moji.Mess_flg (MESS_ON, MESS_FLG_*)
#define FLAG_ROOM_ENEMY 12 // G.Room_enemy_flg (the high half is Room_player_flg)
#define FLAG_PRI_00     13 // G.SaveData.Pri_be_flg[0][0]
#define FLAG_PRI_01     14 // G.SaveData.Pri_be_flg[1][0]
#define FLAG_PRI_02     15 // G.SaveData.Pri_be_flg[2][0]
#define FLAG_PRI_03     16 // G.SaveData.Pri_be_flg[3][0]
#define FLAG_PRI_04     17 // G.SaveData.Pri_be_flg[4][0]
#define FLAG_PRI_05     18 // G.SaveData.Pri_be_flg[5][0]
#define FLAG_PRI_06     19 // G.SaveData.Pri_be_flg[6][0]
#define FLAG_PRI_07     20 // G.SaveData.Pri_be_flg[7][0]
#define FLAG_PRI_08     21 // G.SaveData.Pri_be_flg[8][0]
#define FLAG_PRI_09     22 // G.SaveData.Pri_be_flg[9][0]
#define FLAG_PRI_10     23 // G.SaveData.Pri_be_flg[10][0]
#define FLAG_PRI_11     24 // G.SaveData.Pri_be_flg[11][0]
#define FLAG_PRI_12     25 // G.SaveData.Pri_be_flg[12][0]
#define FLAG_PRI_13     26 // G.SaveData.Pri_be_flg[13][0]
#define FLAG_PRI_14     27 // G.SaveData.Pri_be_flg[14][0]
#define FLAG_PRI_15     28 // G.SaveData.Pri_be_flg[15][0]
#define FLAG_ZAPPING    29 // G.SaveData.Zapping_flg
#define FLAG_RBJ_SET    30 // G.Rbj_set_flg
#define FLAG_KEY        31 // G.SaveData.Key_flg
#define FLAG_MAP_C      32 // G.SaveData.Map_c_flg[1]
#define FLAG_MAP_I      33 // G.SaveData.Map_i_flg
#define FLAG_ITEM_2     34 // G.SaveData.Item_flg2
#define FLAG_MAP_O      35 // G.SaveData.Map_o_flg
#define FLAG_EX_0       36 // G.SaveData.ExData0[0]
#define FLAG_EX_1       37 // G.SaveData.ExData1[0]
#define FLAG_EX_2       38 // G.SaveData.ExData2[0]
#define FLAG_EX_3       39 // G.SaveData.ExData3[0]

// Comparison operators (Cmp, Member_cmp, Sce_Item_cmp: Operator). The variable or member is the left operand.
// @scd CMP enum
#define EQ      0 // equal
#define GT      1 // greater than
#define GE      2 // greater than or equal
#define LT      3 // less than
#define LE      4 // less than or equal
#define NE      5 // not equal
#define AND     6 // and (true when the bitwise and is not zero)

// Arithmetic operators (Calc, Calc2, Member_calc, Member_calc2: Operator). The variable or member is the destination.
// @scd CALC enum
#define CALC_ADD      0  // add
#define CALC_SUB      1  // subtract
#define CALC_MUL      2  // multiply
#define CALC_DIV      3  // divide
#define CALC_MOD      4  // modulo
#define CALC_OR       5  // or
#define CALC_AND      6  // and
#define CALC_XOR      7  // xor
#define CALC_NOT      8  // not
#define CALC_SL       9  // shift left
#define CALC_SR_16BIT 10 // shift right
#define CALC_SR_32BIT 11 // shift right

// Work kinds: the object a script operates on (Work_set, Se_on, Kage_set, Sce_espr_*). Work_no
// selects the instance: enemy n is G.pEnemy[n + 2], object n is G.Ob_model[n].
// @scd WORK_KIND enum
#define NO_WK                0    // VECTOR (Se_on), GsIDMATRIX (Sce_esp)
#define PL_WK                1    // G.pEnemy[0]
#define SPL_WK               2    // G.pEnemy[1]
#define EM_WK                3    // G.pEnemy[Work_no + 2]
#define OM_WK                4    // G.Ob_model[Work_no]
#define WORK_TYPE_DOOR       5    // pDwork[Work_no]
#define ALL_WK               6    // all work types

// Body-part matrices (Sce_espr_*, Get_matrix in SCE2.C): the value is a body-part base (*_PARTS_WK) OR'ed with
// the part index (bits 0-4) and selects pSin_parts_ptr[index].Workm of the player, the sub-player or
// enemy Work_no. OM_PARTS_WK has no case in Get_matrix and is never used.
// @scd WORK_PARTS enum
#define PL_PARTS_WK          0x80 // G.Player.pSin_parts_ptr
#define SPL_PARTS_WK         0xA0 // G.pEnemy[1]->pSin_parts_ptr
#define EM_PARTS_WK          0xC0 // G.pEnemy[Work_no + 2]->pSin_parts_ptr
#define OM_PARTS_WK          0xE0 // G.Ob_model[Work_no]->pSin_parts_ptr (unhandled)

// Speed registers (Speed_set: Spd_type), twelve consecutive SHORTs of the current work.
// @scd SPEED enum
#define SPD_X         0  // speed, X (added to the position)
#define SPD_Y         1  // speed, Y
#define SPD_Z         2  // speed, Z
#define DSPD_X        3  // delta speed, X (rotation speed, added to Cdir)
#define DSPD_Y        4  // delta speed, Y
#define DSPD_Z        5  // delta speed, Z
#define ASPD_X        6  // additional speed, X (acceleration, added to the speed)
#define ASPD_Y        7  // additional speed, Y
#define ASPD_Z        8  // additional speed, Z
#define ADSPD_X       9  // additional delta speed, X (acceleration, added to the rotation speed)
#define ADSPD_Y       10 // additional delta speed, Y
#define ADSPD_Z       11 // additional delta speed, Z

// Work members (Member_set, Member_set2, Member_copy, Member_cmp, Member_calc, Member_calc2: Member).
// @scd MEMBER enum
#define MEMBER_BE_FLAG0     0  // Be_flg, low half
#define MEMBER_BE_FLAG1     1  // Be_flg, high half
#define MEMBER_ROUTINE0     2  // Routine_0
#define MEMBER_ROUTINE1     3  // Routine_1
#define MEMBER_ROUTINE2     4  // Routine_2
#define MEMBER_ROUTINE3     5  // Routine_3
#define MEMBER_ID           6  // Id
#define MEMBER_TYPE         7  // Type
#define MEMBER_AT_OBJ_NO    8  // At_obj_no
#define MEMBER_AT_SCE_NO    9  // At_sce_no
#define MEMBER_ATTRIBUTE    10 // Attribute
#define MEMBER_POS_X        11 // position, X
#define MEMBER_POS_Y        12 // position, Y
#define MEMBER_POS_Z        13 // position, Z
#define MEMBER_CDIR_X       14 // direction, X
#define MEMBER_CDIR_Y       15 // direction, Y
#define MEMBER_CDIR_Z       16 // direction, Z
#define MEMBER_NFLOOR       17 // nFloor
#define MEMBER_STATUS_FLAG  18 // Status_flg
#define MEMBER_GROUND       19 // Ground
#define MEMBER_DEST_X       20 // destination, X
#define MEMBER_DEST_Z       21 // destination, Z
#define MEMBER_SCE_FLAG     22 // Sce_flg
#define MEMBER_SCE_FREE0    23 // Sce_free0
#define MEMBER_SCE_FREE1    24 // Sce_free1
#define MEMBER_SCE_FREE2    25 // Sce_free2
#define MEMBER_SCE_FREE3    26 // Sce_free3
#define MEMBER_SPD_X_BYTE   27 // Spd_x, low byte
#define MEMBER_SPD_X        28 // speed, X
#define MEMBER_SPD_Y        29 // speed, Y
#define MEMBER_SPD_Z        30 // speed, Z
#define MEMBER_HOKAN_FLAG   31 // Hokan_flg
#define MEMBER_OFS_X        32 // Atd[0].Ofs_x
#define MEMBER_OFS_Y        33 // Atd[0].Ofs_y
#define MEMBER_OFS_Z        34 // Atd[0].Ofs_z
#define MEMBER_AT_W         35 // Atd[0].At_w
#define MEMBER_AT_H         36 // Atd[0].At_h
#define MEMBER_AT_D         37 // Atd[0].At_d
#define MEMBER_PARTS0_POS_Y 38 // Parts0_pos_y
#define MEMBER_SCA_OLD_X    39 // Sca_old_x
#define MEMBER_SCA_OLD_Z    40 // Sca_old_z
#define MEMBER_FREE1        41 // Free[1], low half
#define MEMBER_FREE2        42 // Free[1], high half
#define MEMBER_DAMAGE_CNT   43 // Damage_cnt

// Sound banks (Se_on: VAB). The value is the pEdt_adr[] slot of the bank (SND.C): the door
// bank is slot 0 and the core bank, which holds the menu sounds, is slot 4.
// @scd SE_VAB enum
#define SND_DOOR    0 // door sound bank
#define SND_ARMS    1 // weapons sound bank
#define SND_ROOM    2 // room sound bank
#define SND_ENEM    3 // enemy sound bank
#define SND_CORE    4 // core sound bank

// Door model (Door_aot_set, Door_aot_set_4p: Door_type). Bit 7 is NOBU2.
// @scd DOOR_TYPE enum
#define NORMAL   0 // knob on left, push forward
#define REVERSE  1 // knob on right, pull toward
#define NORMAL2  2 // knob on left, alternate door model
#define REVERSE2 3 // knob on right, alternate door model
#define UP       4 // ascending lift
#define DOWN     5 // descending lift
#define NO_DOOR  6 // no door cutscene

// Door_type flag bit, OR'ed with one DOOR_TYPE value.
// @scd DOOR_FLAG enum
#define NOBU2 0x80 // Nobu2 door model

// Door key (Door_aot_set, Door_aot_set_4p: Key_type). Any other value is the item Id of the required key.
// @scd DOOR_KEY enum
#define DOOR_KEY_TYPE_NONE 0    // no key is required to open door
#define ID_UTIKAGI_O       0xFE // door can be unlocked without a key
#define ID_UTIKAGI_C       0xFF // door is locked from the other side

// Door key id (Door_aot_set, Door_aot_set_4p: Key_id).
// @scd DOOR_KEY_ID flags
#define DOOR_LOCK            (1 << 7) // the door has a lock
#define DOOR_KEY_ID_FLG_MASK 0x3F     // Key_flg bit that records the door as unlocked

// Door texture and sound set (Door_aot_set, Door_aot_set_4p: Dtex_type), the index of Dtex_file[] and
// Dinfo[]. Only the sets with a name are listed.
// @scd DOOR_TEX enum
#define HASIGO 0x16 // ladder (DOOR16.DO2)

// Sub-player routines (Plc_motion, Plc_dest, Plc_gun: the routine operand). The value is stored in
// Routine_1 and indexes Spl_sce[] in SPL_SCE.C.
// @scd PLC_ROUTINE enum
#define MOT_ROOM          0    // Spl_sce00: motion playback, room motion tables
#define MOT_BASE          1    // Spl_sce01: motion playback, tables of the caller
#define MOT_WEAPON        2    // motion playback, sub-player variant 0
#define PLC_MOTION_SUB1   3    // motion playback, sub-player variant 1
#define DEST_WALK         4    // walk/run forward
#define DEST_RUN          5    // run
#define DEST_IDOL         6    // idle
#define DEST_BACK         7    // walk backward
#define DEST_SBACK        8    // walk backward, slow
#define DEST_TURN         9    // Spl_sce09: turn to a direction (Subpl_dir)
#define PLC_MOVE_ROOM     0x0A // Spl_sce_mv04, room tables
#define PLC_MOVE          0x0B // Spl_sce_mv04, tables of the caller
#define PLC_MOVE_SUB0     0x0C // Spl_sce_mv04, sub-player variant 0
#define PLC_MOVE_SUB1     0x0D // Spl_sce_mv04, sub-player variant 1
#define PLC_FORWARD_ALT   0x12 // Spl_sce0e: walk forward, shares the walk table
#define DEST_STOP         0x14 // empty handler; Plc_stop's stop state
#define DEST_DIR          0x15 // Spl_sce12: turn to the angle Dest_x at rate Dest_z

// Neck mode (Plc_neck: Neck_flg). Plc_neck has cases 0-6 only.
// @scd PLC_NECK enum
#define NECK_FRONT     0 // face front
#define NECK_COORD     1 // aim at a coordinate
#define NECK_ANGLE     2 // aim at an angle
#define NECK_YES       3 // nod yes
#define NECK_NO        4 // shake no
#define NECK_TRACE     5 // track target
#define NECK_AUTO      6 // automatic
#define NECK_FREE      7 // free movement (no case in Plc_neck, never used by a script)
#define NECK_INIT      8 // reset to initial pose (no case in Plc_neck, never used by a script)

// Plc_flg Operator: how Num is applied to the Sce_flg of the work.
// @scd PLC_FLG enum
#define PLC_FLG_OR    0 // or
#define PLC_FLG_EQUAL 1 // equal
#define PLC_FLG_XOR   2 // xor

// Plc_rot Free_no: which Sce_free word receives the value.
// @scd PLC_ROT enum
#define PLC_ROT_SCE_FREE0 0 // Sce_free0
#define PLC_ROT_SCE_FREE1 1 // Sce_free1

// Matrix owner (Super_set, Super_on: Work_type; Obj_model_set: Super). Bits 6-7 select the owner,
// bits 0-5 the number of the enemy or object.
// @scd SUPER_KIND enum
#define ON_WORLD 0x00 // GsIDMATRIX
#define ON_PL    0x40 // G.Player
#define ON_EM    0x80 // G.pEnemy[n]
#define ON_OM    0xC0 // G.Ob_model[n]

// Bit 7 of Work_no (Super_set, Super_on) for the player and enemy owners: use sub-part matrix
// pSin_parts_ptr[Work_no & 0x7F] instead of the owner's own matrix.
// @scd SUPER_SUB_PART enum
#define ON_PARTS 0x80 // sub-part of the owner

// Item pickup behaviour (Item_aot_set*: Action). Bit 7 starts a sparkle effect (Sce_kirakira_set)
// whose size is (Action & ITEM_ACTION_SIZE_MASK) >> ITEM_ACTION_SIZE_SHIFT.
// @scd ITEM_ACTION flags
#define ITEM_ACTION_NORMAL 0    // stand to obtain
#define ITEM_ACTION_KNEEL  1    // kneel down to pickup
#define ITEM_ACTION_BE_FLG 2    // G.Ob_model[Om_no].Be_flg = OM_SLOT_FREED
#define ITEM_ACTION_80     0x80 // sparkle effect, size 1
#define ITEM_ACTION_A0     0xA0 // sparkle effect, size 1 (bits 5-6 = 1)
#define ITEM_ACTION_C0     0xC0 // sparkle effect, size 2
#define ITEM_ACTION_E0     0xE0 // sparkle effect, size 3

// Sparkle size field of Action: its mask and position, not values of Action. The group is not
// attached to an opcode parameter.
// @scd ITEM_ACTION_FIELD flags
#define ITEM_ACTION_SIZE_MASK  0x60 // bits 5-6; Sce_kirakira_set and St_get_item take 0 as 1
#define ITEM_ACTION_SIZE_SHIFT 5    // position of the field

// BGM channel (Sce_bgm_control: Work_no; Snd_bgm_ctr).
// @scd BGM_CH enum
#define BGM_MAIN 0 // main BGM channel
#define BGM_SUB0 1 // sub BGM channel 0
#define BGM_SUB1 2 // sub BGM channel 1

// BGM operation (Sce_bgm_control: Op; Snd_bgm_ctr).
// @scd BGM_OP enum
#define BGM_NOP     0 // no operation (the volume and pan still apply)
#define BGM_START   1 // start
#define BGM_STOP    2 // stop
#define BGM_RESTART 3 // resume
#define BGM_PAUSE   4 // pause
#define BGM_FADEOUT 5 // fade out

// BGM program index (Sce_bgm_control: Data0; Snd_bgm_ctr). The same index selects the volume (Data1) and the
// pan (Data2) of the program. 0 is the VAB master, n is program n - 1.
// @scd BGM_PROG enum
#define MAIN_VOL        0 // VAB master
#define PROG0_VOL       1 // program 0
#define PROG1_VOL       2 // program 1
#define PROG2_VOL       3 // program 2
#define BGM_PROG_4      4 // program 3

// Colour channels of a fade (Sce_fade_set: Mask_rgb; Fade_set: Mask).
// @scd FADE_MASK flags
#define FADE_MASK_RED   4 // red channel
#define FADE_MASK_GREEN 2 // green channel
#define FADE_MASK_BLUE  1 // blue channel

// Blend mode of a fade (Sce_fade_set: Hrate; Fade_set: the blend of FADE_ATTR). The value is the
// semi-transparency rate of the draw mode.
// @scd FADE_BLEND enum
#define FADE_BLEND_HALF    0 // 0.5 * background + 0.5 * fade
#define FADE_BLEND_ADD     1 // background + fade
#define FADE_BLEND_SUB     2 // background - fade
#define FADE_BLEND_QUARTER 3 // background + 0.25 * fade

// BGM pan table (Sce_bgmtbl_set: PANVT), OR'ed together with the Main and Sub program numbers
// into one halfword. 0x4000 is not used by any retail script.
// @scd BGM_PAN flags
#define BGM_PANVT_00 0x0000 // pan table value 0
#define BGM_PANVT_01 0x0040 // pan table value 1
#define BGM_PANVT_02 0x4000 // pan table value 2
#define BGM_PANVT_03 0x8000 // pan table value 3
#define BGM_PANVT_04 0xC000 // pan table value 4

// Xa_on Mode: where the XA sector comes from.
// @scd XA_MODE enum
#define XA_MODE_STAGE 0 // G.pXa_sector
#define XA_MODE_OTHER 1 // Xa_sector00

// Parts_set field selector (the byte switched on in Parts_set).
// @scd PARTS_FIELD enum
#define PARTS_RGB0      0 // pSin_parts_ptr[Ptr].Poly_rgb, low half
#define PARTS_RGB1      1 // pSin_parts_ptr[Ptr].Poly_rgb, byte 2
#define PARTS_BE_FLG    2 // pSin_parts_ptr[Ptr].Be_flg, low half
#define PARTS_BE_FLG2   3 // pSin_parts_ptr[Ptr].Be_flg, high half
#define PARTS_DIR_X     4 // pSin_parts_ptr[Ptr]->Cdir_x
#define PARTS_CDIR_Y    5 // pSin_parts_ptr[Ptr]->Cdir_y
#define PARTS_CDIR_Z    6 // pSin_parts_ptr[Ptr]->Cdir_z

// Object model Id (Obj_model_set: Id): selects the per-frame handler in OM.C.
// @scd OM_ID enum
#define NORMAL_OM 0 // normal
#define MIZU      1 // water (Mizu_trans)
#define OM_BOX    2 // pushable box (Om_move_box)

// Object model Be_flg (Obj_model_set: Be_flg). The handler ORs OM_ENABLED into the value.
// @scd OM_BE flags
#define OM_DISABLED         0x00000000      // Be_flg: disabled (zero value, for comparison only)
#define OM_ENABLED          (1UL << 0)      // Be_flg: object is live; almost every object loop/render path gates on this
#define OM_NO_COLLISION     (1UL << 1)      // Be_flg: excluded from push/collision handling
// bit 2 (0x4): unused -- no reference on OBJ_MODEL_WORK.Be_flg (the same bit value is used on unrelated Be_flg fields elsewhere, e.g. PARTS_W/ENEMY_WORK)
#define OM_NO_HIT_TEST      (1UL << 3)      // Be_flg: excluded from Sca_ck_hit_om's collision test
#define OM_FORCE_DRAW       (1UL << 4)      // Be_flg: rendered even when outside the normal visibility check; also marks the object busy during a drawer (Hikidashi) interaction
// bit 5 (0x20): unused -- no reference on OBJ_MODEL_WORK.Be_flg
#define OM_SKIP_OM_HIT      (1UL << 6)      // Be_flg: either object having this bit skips their mutual Oma_ck_om collision check
#define OM_PLAYER_PUSH      (1UL << 7)      // Be_flg: push to move
#define OM_MV               (1UL << 8)      // Be_flg: live (bit 0) + this bit together mean climbable
#define OM_MO               (1UL << 9)      // Be_flg: auto-move when collided
// bits 10-12 (0x400, 0x800, 0x1000): unused -- no reference on OBJ_MODEL_WORK.Be_flg
// bits 13-15 (0x2000, 0x4000, 0x8000): unused on OBJ_MODEL_WORK.Be_flg -- these exact bit values ARE used on other, unrelated Be_flg fields (PARTS_W/ENEMY_WORK), but never referenced by name anywhere, and never on this struct; not named here to avoid conflating the two fields
// bits 16-18 (0x10000, 0x20000, 0x40000): unused -- no reference on OBJ_MODEL_WORK.Be_flg
#define DISP_OFF            (1UL << 19)     // Be_flg of objects, player, partner and enemies: not drawn (Om_trans, Aida_Jh_sort, Jh_sort; Joint_trans2 passes only parts with Be_flg bit 12 or 15)
// bit 20 (0x100000): unused -- no reference on OBJ_MODEL_WORK.Be_flg
#define OM_NO_MUTUAL_HIT    (1UL << 21)     // Be_flg: skips Oma_ck_om only when BOTH objects have this bit set (distinct from OM_SKIP_OM_HIT's either-side opt-out)
// bits 22-30 (0x400000 through 0x40000000): unused -- no reference on OBJ_MODEL_WORK.Be_flg
#define OM_SLOT_FREED       (1UL << 31)     // Be_flg: the whole field is overwritten to just this bit, clearing OM_ENABLED and disabling the slot (e.g. a collected item's object slot)

// Object model Attribute (Obj_model_set: Attribute).
// @scd OM_ATTR flags
#define ABR_0         0x00000000 // Attribute: semi-transparency rate 0 of bits 2-3 (zero value)
// bit 0 (0x1): unused -- no reference on OBJ_MODEL_WORK.Attribute
#define SEMI_ON       (1UL << 1) // Attribute: selects the semi-transparent GPU primitive variant (Toumei) when sorting this object's polygons
#define ABR_1         (1UL << 2) // Attribute: semi-transparency rate 1; bits 2-3 are the 2-bit rate field of the texture page (read together as & 0xC)
#define ABR_2         (1UL << 3) // Attribute: semi-transparency rate 2 of the same field
#define LIGHT_OFF     (1UL << 4) // Attribute: light off
#define OM_DISABLED_2 (1UL << 5) // Attribute: disabled (clears the Be_flg OM_ENABLED bit when set at spawn time)
// bits 6-31 (0x40 and above): unused -- no reference anywhere in Bio2\prog

// Colour / texture change control byte (Obj_model_set, Col_chg_set: Cc_ctr; CC_PARTS_WORK.Cc_ctr).
// Bit 7 selects a colour change, bit 6 a texture change, the low bits the step mode.
// @scd TEX_CTR flags
#define COL_CHG (1 << 7) // colour change
#define TC_LOOP 2        // step mode: the animation wraps and repeats

#endif      // SCENARIO_H
