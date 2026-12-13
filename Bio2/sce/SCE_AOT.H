/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\sce\SCE_AOT.H
 */

#ifndef _SCE_AOT_H_
#define _SCE_AOT_H_

// "// @scd <group> <enum|flags>" starts a group of the defines below it, read by tools\scd\scd.exe:
// an enum group matches exact values, a flags group is a bit mask

// Aot Id: kind of trigger area, index of Sce_at_jump_tbl (Aot_set*, Aot_reset, Door_aot_set*, Item_aot_set*)
// @scd SCE_ID enum
#define SCE_NOTHING   0     // inert
#define SCE_DOOR      1     // door
#define SCE_ITEM      2     // item pickup
#define SCE_NORMAL    3     // zone marker: no action; the hit test still records At_sce_no and F_atari/U_atari
#define SCE_MESSAGE   4     // show a message
#define SCE_EVENT     5     // start a script event
#define SCE_FLAG_CHG  6     // set or clear a flag bit
#define SCE_WATER     7     // set the water level of the work
#define SCE_MOVE      8     // move the work; no US room script places one
#define SCE_SAVE      9     // typewriter save
#define SCE_ITEMBOX   10    // item box
#define SCE_DAMAGE    11    // damage the work
#define SCE_STATUS    12    // open the status screen
#define SCE_HIKIDASHI 13    // drawer
#define SCE_WINDOWS   14    // window screen

// Aot Type (Aot_set family, Type operand): which actors and approach directions trigger the area
// @scd SCE_TYPE flags
#define SAT_AUTO   0x00     // trigger without an inspect key
#define SAT_PL     0x01     // player
#define SAT_EM     0x02     // enemy
#define SAT_OM     0x04     // object model
#define SAT_SPL    0x08     // sub-player (G.pEnemy[1])
#define SAT_MANUAL 0x10     // only on the inspect key
#define SAT_FRONT  0x20     // tested at a point in front of the actor
#define SAT_UNDER  0x40     // tested at the actor's own position
#define SAT_POINT4 0x80     // area is the quad Xz[4][2] instead of X, Z, W, D; set by the *_4p opcodes

#define AotType(pAot, mask)         ((pAot)->Type & (mask))  // Type bits of pAot selected by mask (SAT_*)

// Aot nFloor
// @scd AOT_FLOOR flags
#define SCE_FLOOR_ANY (1 << 7)  // floor is not compared; otherwise bits 0-6 are the floor

// Aot Super: the enemy or object the area moves with (not the ON_* encoding of Super_set)
// @scd AOT_SUPER flags
#define SCE_SUPER_ATTACH  (1 << 7)  // X and Z are relative to that work
#define SCE_SUPER_ENEMY   (1 << 6)  // the work is G.pEnemy[n]; clear: G.Ob_model[n]
#define SCE_SUPER_NO_MASK 0x3F      // n

#endif      // _SCE_AOT_H_
