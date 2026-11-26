/*
 *  Resident Evil (1996) room scripts: named operand values for tools\scd.exe
 *
 *  Included by every decompiled RE1 script ("#pragma scd game re1", re1pc, re1sat, re1nds, re1oct ...).
 *  The decompiler writes these names for the operands bound to their group (scd_core.c, re1_use); a number
 *  is always valid in their place. scd.exe has a copy of this file built in for when it is not found.
 *  The values follow the handlers of the RE1 interpreter (re1-clean: scd.c, sce_at.c, re1_flags.h).
 */

#ifndef SCD_RE1_H
#define SCD_RE1_H

/* Ck / Set: the flag bank (high byte of the first halfword). */
// @scd FLG_BANK enum
#define FLG_SCENARIO        0   /* scenario flags */
#define FLG_SCENARIO2       1   /* scenario flags, second set */
#define FLG_LOCK            2   /* door locks */
#define FLG_ENEMY           3   /* enemies killed */
#define FLG_SYSTEM          4   /* g_SysFlags */
#define FLG_GAME            5   /* g_GameStateFlags */
#define FLG_UPDATE          6   /* g_UpdateFlags */
#define FLG_ROOM_ITEM       7   /* items still in their room */
#define FLG_ROOM            8   /* room flags */
#define FLG_ITEM_USE        9   /* item use */
#define FLG_PLAYER_BUSY     10  /* Ck only: the player is busy (hit state bit 7); no bank */

/* Set: what is done to the bit; Sce_espr_control: what is done to the effects' draw flags. */
// @scd SET_OP enum
#define SET_ON              0
#define SET_OFF             1
#define SET_TOGGLE          2

/* Byte_ck, Cmp, Item_count_ck, Obj_field_ck (and the DS Sce_work_ck): current value <op> operand. */
// @scd CMP enum
#define CMP_EQ              0
#define CMP_GT              1
#define CMP_GE              2
#define CMP_LT              3
#define CMP_LE              4
#define CMP_NE              5
#define CMP_AND             6   /* DS Sce_work_ck only: (current & operand) != 0 */

/* Sce_key_ck: game action bits of g_PadHeld (re1_flags.h). */
// @scd PAD flags
#define PAD_FORWARD         0x1
#define PAD_RIGHT           0x2
#define PAD_BACK            0x4
#define PAD_LEFT            0x8
#define PAD_AIM_UP          0x10
#define PAD_AIM_DOWN        0x20
#define PAD_FIRE            0x40
#define PAD_ACTION          0x80
#define PAD_AIM             0x100
#define PAD_RUN             0x200
#define PAD_CONFIRM         0x4000
#define PAD_CANCEL          0x8000

/* Aot_set, Aot_reset, Aot_arm, Aot_on, Sce_Item_get: the area handler (Sce_at_jump_tbl index). */
// @scd AOT_TYPE enum
#define AOT_NONE            0
#define AOT_DOOR            1   /* Sce_Door */
#define AOT_MESSAGE         2   /* Sce_Message */
#define AOT_KEY             3   /* include_key: needs the equipped item */
#define AOT_ITEM            4   /* Sce_Item */
#define AOT_STAIRS_X        5   /* staircase along x */
#define AOT_STAIRS_Z        6   /* staircase along z */
#define AOT_FLAG_CHG        7   /* Sce_Flg_chg */
#define AOT_ITEMBOX         8   /* Sce_Itembox */
#define AOT_EVENT           9   /* Sce_Event: starts an event script */
#define AOT_NORMAL          10  /* Sce_Normal */
#define AOT_WATER           11  /* Sce_Water */
#define AOT_LADDER          12  /* set_ladder_zone */
#define AOT_ROOM_FLAG       13  /* set_room_event_flag */
#define AOT_DRAWER          14  /* Sce_Hikidashi */
#define AOT_KEY_PICKUP      15  /* pickup_key_event */
#define AOT_SAVE            16  /* Sce_Save: typewriter */
#define AOT_SLOPE           17  /* slope_height_update */

/* Sce_fade_set: the colour channels the fade keeps. */
// @scd FADE_MASK flags
#define FADE_B              0x1
#define FADE_G              0x2
#define FADE_R              0x4

/* Mirror_set: g_GameStateFlags bits 0-1. */
// @scd MIRROR flags
#define MIRROR_ON           0x1
#define MIRROR_AXIS         0x2

/* Se_on: where the sound plays. */
// @scd SE_WHERE enum
#define SE_AT_XZ            0   /* at the x / z operands */
#define SE_AT_PLAYER        1
#define SE_AT_ENEMY         2   /* at the enemy of the slot operand */
#define SE_NO_POSITION      3

/* Player_dist_ck: what the distance is measured to. */
// @scd DIST_TARGET enum
#define DIST_ENEMY          0
#define DIST_OBJECT         1
#define DIST_ITEM_MODEL     2

/* Obj_flag_set: which model table. */
// @scd MODEL_TABLE enum
#define MODEL_OBJECT        0
#define MODEL_ITEM          1

/* Item_record_transfer: the direction. */
// @scd ITEM_XFER enum
#define XFER_TO_BYTE        0   /* record count -> state byte */
#define XFER_TO_RECORD      1   /* state byte -> record */
#define XFER_FROM_INVENTORY 2   /* inventory -> both */

/* Cut_auto: the camera lock. */
// @scd ONOFF enum
#define OFF                 0
#define ON                  1

#endif
