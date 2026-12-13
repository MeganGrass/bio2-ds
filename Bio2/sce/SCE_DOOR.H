/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\sce\SCE_DOOR.H
 */

#ifndef _SCE_DOOR_H_
#define _SCE_DOOR_H_

// Door_type model (Door_aot_set*)
// @scd DOOR_TYPE enum
#define NORMAL   0      // knob on left
#define REVERSE  1      // knob on right
#define NORMAL2  2      // as NORMAL, alternate model
#define REVERSE2 3      // as REVERSE, alternate model
#define UP       4      // lift up
#define DOWN     5      // lift down
#define NO_DOOR  6      // no door cutscene; no US room script uses it

// Door_type flag, OR'ed with a DOOR_TYPE value
// @scd DOOR_FLAG enum
#define NOBU2 0x80      // Nobu2 door model

// Door Key_type (Door_aot_set*); any other value is the item id of the key
// @scd DOOR_KEY enum
#define DOOR_KEY_TYPE_NONE         0        // no key item
#define DOOR_KEY_TYPE_INNER_OPEN   0xFE     // unlocks without a key
#define DOOR_KEY_TYPE_INNER_LOCKED 0xFF     // cannot be opened from this side

// Door Key_id (Door_aot_set*)
// @scd DOOR_KEY_ID flags
#define DOOR_LOCK            (1 << 7)       // the door has a lock
#define DOOR_KEY_ID_FLG_MASK 0x3F           // Key_flg bit that records the door as unlocked

// Door Dtex_type (Door_aot_set*): index of Dtex_file[] and Dinfo[]; only named sets are listed
// @scd DOOR_TEX enum
#define DOOR_TEX_LADDER 0x16                // ladder (DOOR16.DO2)

#endif      // _SCE_DOOR_H_
