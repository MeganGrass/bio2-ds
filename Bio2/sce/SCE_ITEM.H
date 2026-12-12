/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\sce\SCE_ITEM.H
 */

#ifndef _SCE_ITEM_H_
#define _SCE_ITEM_H_

// Item Action (Item_aot_set*); bit 7 starts a sparkle effect (Sce_kirakira_set)
// @scd ITEM_ACTION flags
#define ITEM_ACTION_NORMAL 0        // stand to obtain
#define ITEM_ACTION_KNEEL  1        // kneel to pick up
#define ITEM_ACTION_BE_FLG 2        // free the item's object model slot (OM_SLOT_FREED)
#define ITEM_ACTION_80     0x80     // sparkle, size 1
#define ITEM_ACTION_A0     0xA0     // sparkle, size field 1
#define ITEM_ACTION_C0     0xC0     // sparkle, size 2
#define ITEM_ACTION_E0     0xE0     // sparkle, size 3

// Sparkle size field of Action (not a value of Action; no opcode parameter uses this group)
// @scd ITEM_ACTION_FIELD flags
#define ITEM_ACTION_SIZE_MASK  0x60 // bits 5-6; size 0 counts as 1
#define ITEM_ACTION_SIZE_SHIFT 5    // position of the field

#endif      // _SCE_ITEM_H_
