/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\def\SCENARIO.H
 */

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

#define SCE_NOTHING_P  0  // no event
#define SCE_MESSAGE_P  1  // message display
#define SCE_DOOR_P     2  // door
#define SCE_EVENT_P    3  // scripted event
#define SCE_FLAG_CHG_P 4  // flag change
#define SCE_NORMAL_P   5  // generic event
#define SCE_STATUS_P   6  // status
#define SCE_UNKNOWN_P  7  // modify enemy position?
#define SCE_WATER_P    8  // water
#define SCE_ITEM_P     9  // item
#define SCE_DAMAGE_P   10 // damage
#define SCE_MOVE_P     11 // move
#define SCE_STAIRS_X   12 // stairs, X axis
#define SCE_STAIRS_Z   13 // stairs, Z axis

#define SCE_AUTOMATIC 0x00 // automatic trigger
#define SCE_PLAYER    0x01 // triggered by player
#define SCE_ENEMY     0x02 // triggered by enemy
#define SCE_04        0x04 // unknown flag
#define SCE_08        0x08 // unknown flag
#define SCE_MANUAL    0x10 // manually triggered
#define SCE_FRONT     0x20 // triggers from the front
#define SCE_UNDER     0x40 // triggers from underneath
#define SCE_POINT4    0x80 // Xz[4][2] is used instead of X, Z, W, D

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
#define FLAG_MESSAGE    11 // Moji.Mess_flg
#define FLAG_ROOM_ENEMY 12 // G.Room_enemy_flg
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

#define CMP_EQ  0 // equal
#define CMP_GT  1 // greater than
#define CMP_GE  2 // greater than or equal
#define CMP_LT  3 // less than
#define CMP_LE  4 // less than or equal
#define CMP_NE  5 // not equal
#define CMP_AND 6 // and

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

#define WORK_TYPE_POSITION   0    // VECTOR (Se_on), GsIDMATRIX (Sce_esp)
#define WORK_TYPE_PLAYER     1    // G.pEnemy[0]
#define WORK_TYPE_SUB_PLAYER 2    // G.pEnemy[1]
#define WORK_TYPE_ENEMY      3    // G.pEnemy[Work_no]
#define WORK_TYPE_OBJECT     4    // G.Ob_model[Work_no]
#define WORK_TYPE_DOOR       5    // pDwork[Work_no]
#define WORK_TYPE_ALL        6    // all work types
#define WORK_TYPE_PL_PARTS   0x80 // G.Player.pTmd2 (Super_set), G.Player.pSin_parts_ptr (Sce_esp)
#define WORK_TYPE_SPL_PARTS  0xA0 // G.pEnemy[1]->pSin_parts_ptr
#define WORK_TYPE_EM_PARTS   0xC0 // G.pEnemy[Work_no]->pSin_parts_ptr
#define WORK_TYPE_OM_PARTS   0xE0 // G.Ob_model[Work_no]->pSin_parts_ptr

#define SPEED_SPD_X   0  // speed, X
#define SPEED_SPD_Y   1  // speed, Y
#define SPEED_SPD_Z   2  // speed, Z
#define SPEED_DSPD_X  3  // delta speed, X
#define SPEED_DSPD_Y  4  // delta speed, Y
#define SPEED_DSPD_Z  5  // delta speed, Z
#define SPEED_ASPD_X  6  // additional speed, X
#define SPEED_ASPD_Y  7  // additional speed, Y
#define SPEED_ASPD_Z  8  // additional speed, Z
#define SPEED_ADSPD_X 9  // additional delta speed, X
#define SPEED_ADSPD_Y 10 // additional delta speed, Y
#define SPEED_ADSPD_Z 11 // additional delta speed, Z

#define MEMBER_BE_FLAG0     0  // Be_flg[0]
#define MEMBER_BE_FLAG1     1  // Be_flg[1]
#define MEMBER_ROUTINE0     2  // Routine[0]
#define MEMBER_ROUTINE1     3  // Routine[1]
#define MEMBER_ROUTINE2     4  // Routine[2]
#define MEMBER_ROUTINE3     5  // Routine[3]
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
#define MEMBER_NFLOOR       17 // Nfloor
#define MEMBER_STATUS_FLAG  18 // Status_flag
#define MEMBER_GROUND       19 // Ground
#define MEMBER_DEST_X       20 // destination, X
#define MEMBER_DEST_Z       21 // destination, Z
#define MEMBER_SCE_FLAG     22 // Sce_flag
#define MEMBER_SCE_FREE0    23 // Sce_free[0]
#define MEMBER_SCE_FREE1    24 // Sce_free[1]
#define MEMBER_SCE_FREE2    25 // Sce_free[2]
#define MEMBER_SCE_FREE3    26 // Sce_free[3]
#define MEMBER_SPD_X_BYTE   27 // speed X, byte form
#define MEMBER_SPD_X        28 // speed, X
#define MEMBER_SPD_Y        29 // speed, Y
#define MEMBER_SPD_Z        30 // speed, Z
#define MEMBER_HOKAN_FLAG   31 // Hokan_flag
#define MEMBER_OFS_X        32 // offset, X
#define MEMBER_OFS_Y        33 // offset, Y
#define MEMBER_OFS_Z        34 // offset, Z
#define MEMBER_AT_W         35 // At_w
#define MEMBER_AT_H         36 // At_h
#define MEMBER_AT_D         37 // At_d
#define MEMBER_PARTS0_POS_Y 38 // Parts[0] position, Y
#define MEMBER_SCA_OLD_X    39 // previous scale, X
#define MEMBER_SCA_OLD_Z    40 // previous scale, Z
#define MEMBER_FREE1        41 // Free1
#define MEMBER_FREE2        42 // Free2
#define MEMBER_DAMAGE_CNT   43 // Damage_cnt

#define SE_VAB_CORE 0 // core sound bank
#define SE_VAB_ARMS 1 // weapons sound bank
#define SE_VAB_ROOM 2 // room sound bank
#define SE_VAB_ENEM 3 // enemy sound bank
#define SE_VAB_DOOR 4 // door sound bank

#define DOOR_NORMAL   0    // knob on left, push forward
#define DOOR_REVERSE  1    // knob on right, pull toward
#define DOOR_NORMAL2  2    // knob on left, alternate door model
#define DOOR_REVERSE2 3    // knob on right, alternate door model
#define DOOR_UP       4    // ascending lift
#define DOOR_DOWN     5    // descending lift
#define DOOR_NONE     6    // no door cutscene
#define DOOR_NOBU2    0x80 // Nobu2 door model

#define DOOR_KEY_TYPE_NONE   0    // no key is required to open door
#define DOOR_KEY_TYPE_UNLOCK 0xFE // door can be unlocked without a key
#define DOOR_KEY_TYPE_LOCKED 0xFF // door is locked from the other side

#define PLC_NOTHING       0 // no motion
#define PLC_DEATH         1 // death motion
#define PLC_FORWARD       4 // walk/run forward
#define PLC_RUN           5 // run
#define PLC_IDLE          6 // idle
#define PLC_BACKWARD      7 // walk backward
#define PLC_BACKWARD_SLOW 8 // walk backward, slow

#define PLC_NECK_FRONT 0 // face front
#define PLC_NECK_COORD 1 // aim at a coordinate
#define PLC_NECK_ANGLE 2 // aim at an angle
#define PLC_NECK_YES   3 // nod yes
#define PLC_NECK_NO    4 // shake no
#define PLC_NECK_TRACE 5 // track target
#define PLC_NECK_AUTO  6 // automatic
#define PLC_NECK_FREE  7 // free movement
#define PLC_NECK_INIT  8 // reset to initial pose

#define PLC_FLG_OR    0 // or
#define PLC_FLG_EQUAL 1 // equal
#define PLC_FLG_XOR   2 // xor

#define PLC_ROT_SCE_FREE0 0 // Sce_free[0]
#define PLC_ROT_SCE_FREE1 1 // Sce_free[1]

#define SUPER_WORK_TYPE_IDMATRIX 0x00 // GsIDMATRIX
#define SUPER_WORK_TYPE_PLAYER   0x40 // G.Player
#define SUPER_WORK_TYPE_ENEMY    0x80 // G.pEnemy[n] (bit 7 of Sup_no selects pSin_parts_ptr)
#define SUPER_WORK_TYPE_OBJECT   0xC0 // G.Ob_model[n]

#define ITEM_ACTION_NORMAL 0    // stand to obtain
#define ITEM_ACTION_KNEEL  1    // kneel down to pickup
#define ITEM_ACTION_BE_FLG 2    // G.Ob_model[Om_no].Be_flg = 0x80000000
#define ITEM_ACTION_80     0x80 // unknown action
#define ITEM_ACTION_A0     0xA0 // unknown action
#define ITEM_ACTION_C0     0xC0 // unknown action
#define ITEM_ACTION_E0     0xE0 // unknown action

#define BGM_MAIN 0 // main BGM channel
#define BGM_SUB0 1 // sub BGM channel 0
#define BGM_SUB1 2 // sub BGM channel 1

#define BGM_NOP     0 // no operation
#define BGM_START   1 // start
#define BGM_STOP    2 // stop
#define BGM_REPLAY  3 // replay
#define BGM_PAUSE   4 // pause
#define BGM_FADEOUT 5 // fade out

#define MAIN_VOL  0 // main volume
#define PROG0_VOL 1 // program 0 volume
#define PROG1_VOL 2 // program 1 volume
#define PROG2_VOL 3 // program 2 volume

#define FADE_WORK_RED   1 // red channel
#define FADE_WORK_GREEN 2 // green channel
#define FADE_WORK_BLUE  4 // blue channel

#define BGM_PANVT_00 0x0000 // pan table value 0
#define BGM_PANVT_01 0x0040 // pan table value 1
#define BGM_PANVT_02 0x4000 // pan table value 2
#define BGM_PANVT_03 0x8000 // pan table value 3
#define BGM_PANVT_04 0xC000 // pan table value 4

#define XA_MODE_STAGE 0 // G.pXa_sector
#define XA_MODE_OTHER 1 // Xa_sector00

#define PARTS_POLY_RGB0 0 // pSin_parts_ptr[Ptr]->Poly_rgb[0]
#define PARTS_POLY_RGB1 1 // pSin_parts_ptr[Ptr]->Poly_rgb[2]
#define PARTS_BE_FLAG0  2 // pSin_parts_ptr[Ptr]->Be_flg[0]
#define PARTS_BE_FLAG1  3 // pSin_parts_ptr[Ptr]->Be_flg[1]
#define PARTS_CDIR_X    4 // pSin_parts_ptr[Ptr]->Cdir_x
#define PARTS_CDIR_Y    5 // pSin_parts_ptr[Ptr]->Cdir_y
#define PARTS_CDIR_Z    6 // pSin_parts_ptr[Ptr]->Cdir_z

#define OM_NORMAL 0 // normal
#define OM_MIZU   1 // water
#define OM_HIT    2 // can be hit
#define OM_BOX    4 // breakable box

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
#define OM_HIDDEN           (1UL << 19)     // Be_flg: skips rendering entirely in Om_trans; set on every object when the death demo starts
// bit 20 (0x100000): unused -- no reference on OBJ_MODEL_WORK.Be_flg
#define OM_NO_MUTUAL_HIT    (1UL << 21)     // Be_flg: skips Oma_ck_om only when BOTH objects have this bit set (distinct from OM_SKIP_OM_HIT's either-side opt-out)
// bits 22-30 (0x400000 through 0x40000000): unused -- no reference on OBJ_MODEL_WORK.Be_flg
#define OM_SLOT_FREED       (1UL << 31)     // Be_flg: the whole field is overwritten to just this bit, clearing OM_ENABLED and disabling the slot (e.g. a collected item's object slot)

#define OM_LIGHT_ON    0x00000000      // Attribute: light on (zero value, for comparison only)
// bit 0 (0x1): unused -- no reference on OBJ_MODEL_WORK.Attribute
#define OM_SEMI_TRANSP (1UL << 1)      // Attribute: selects the semi-transparent GPU primitive variant (Toumei) when sorting this object's polygons
#define OM_TPAGE_LO    (1UL << 2)      // Attribute: low bit of a 2-bit texture-page/rendering-mode field (always read together with OM_TPAGE_HI as & 0xC, never isolated)
#define OM_TPAGE_HI    (1UL << 3)      // Attribute: high bit of the same 2-bit field as OM_TPAGE_LO
#define OM_LIGHT_OFF   (1UL << 4)      // Attribute: light off
#define OM_DISABLED_2  (1UL << 5)      // Attribute: disabled (clears the Be_flg OM_ENABLED bit when set at spawn time)
// bits 6-31 (0x40 and above): unused -- no reference anywhere in Bio2\prog
