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

/* Item ids (Used_item_ck, Picked_item_ck, Keep_Item_ck, Equipped_item_ck, Item_count_ck, Sce_Item_lost,
   Item_aot_set, the key of Door_aot_set). 0x01..0x31 and 0x3E..0x4B are the canonical names of re1-clean
   src-pc/include/re1_flags.h; the keys 0x32..0x3D and the files are named after the item name table of the
   PlayStation releases (the game shows g_ItemNames[id - 1]). */
// @scd ITEM enum
#define ITEM_NONE                  0x00
#define ITEM_COMBAT_KNIFE          0x01
#define ITEM_BERETTA               0x02
#define ITEM_SHOTGUN               0x03
#define ITEM_DUMDUM_COLT           0x04
#define ITEM_COLT_PYTHON           0x05
#define ITEM_FLAMETHROWER          0x06
#define ITEM_BAZOOKA_ACID          0x07
#define ITEM_BAZOOKA_EXPLOSIVE     0x08
#define ITEM_BAZOOKA_FLAME         0x09
#define ITEM_ROCKET_LAUNCHER       0x0A
#define ITEM_CLIP                  0x0B
#define ITEM_SHELLS                0x0C
#define ITEM_DUMDUM_ROUNDS         0x0D
#define ITEM_MAGNUM_ROUNDS         0x0E
#define ITEM_FLAMETHROWER_FUEL     0x0F
#define ITEM_EXPLOSIVE_ROUNDS      0x10
#define ITEM_ACID_ROUNDS           0x11
#define ITEM_FLAME_ROUNDS          0x12
#define ITEM_EMPTY_BOTTLE          0x13
#define ITEM_WATER                 0x14
#define ITEM_UMB_NO_2              0x15
#define ITEM_UMB_NO_4              0x16
#define ITEM_UMB_NO_7              0x17
#define ITEM_UMB_NO_13             0x18
#define ITEM_YELLOW_6              0x19
#define ITEM_NP_003                0x1A
#define ITEM_VJOLT                 0x1B
#define ITEM_BROKEN_SHOTGUN        0x1C
#define ITEM_SQUARE_CRANK          0x1D
#define ITEM_HEX_CRANK             0x1E
#define ITEM_WOOD_EMBLEM           0x1F
#define ITEM_GOLD_EMBLEM           0x20
#define ITEM_BLUE_JEWEL            0x21
#define ITEM_RED_JEWEL             0x22
#define ITEM_MUSIC_NOTES           0x23
#define ITEM_WOLF_MEDAL            0x24
#define ITEM_EAGLE_MEDAL           0x25
#define ITEM_CHEMICAL              0x26
#define ITEM_BATTERY               0x27
#define ITEM_MO_DISK               0x28
#define ITEM_WIND_CREST            0x29
#define ITEM_FLARE                 0x2A
#define ITEM_SLIDES                0x2B
#define ITEM_MOON_CREST            0x2C
#define ITEM_STAR_CREST            0x2D
#define ITEM_SUN_CREST             0x2E
#define ITEM_INK_RIBBON            0x2F
#define ITEM_LIGHTER               0x30
#define ITEM_LOCKPICK              0x31
#define ITEM_SWORD_KEY             0x33    /* SWORD KEY */
#define ITEM_ARMOR_KEY             0x34    /* ARMOR KEY */
#define ITEM_SHIELD_KEY            0x35    /* SHIELD KEY */
#define ITEM_HELMET_KEY            0x36    /* HELMET KEY */
#define ITEM_MASTER_KEY            0x37    /* MASTER KEY */
#define ITEM_CLOSET_KEY            0x38    /* CLOSET KEY */
#define ITEM_002_KEY               0x39    /* 002 KEY */
#define ITEM_003_KEY               0x3A    /* 003 KEY */
#define ITEM_C_ROOM_KEY            0x3B    /* C. ROOM KEY */
#define ITEM_P_ROOM_KEY            0x3C    /* P. ROOM KEY */
#define ITEM_DESK_KEY              0x3D    /* DESK KEY */
#define ITEM_RED_BOOK              0x3E
#define ITEM_DOOM_BOOK_A           0x3F
#define ITEM_DOOM_BOOK_B           0x40
#define ITEM_FIRST_AID_SPRAY       0x41
#define ITEM_SERUM                 0x42
#define ITEM_RED_HERB              0x43
#define ITEM_GREEN_HERB            0x44
#define ITEM_BLUE_HERB             0x45
#define ITEM_MIXED_HERB_RG         0x46
#define ITEM_MIXED_HERB_GG         0x47
#define ITEM_MIXED_HERB_GB         0x48
#define ITEM_MIXED_HERB_RGB        0x49
#define ITEM_MIXED_HERB_GGG        0x4A
#define ITEM_MIXED_HERB_GGB        0x4B
#define ITEM_COM_RADIO             0x4D    /* COM. RADIO */
#define ITEM_RESEARCHERS_WILL      0x5F    /* RESEARCHER'S WILL */
#define ITEM_RESEARCHERS_WILL_2    0x60    /* RESEARCHER'S WILL */
#define ITEM_KEEPERS_DIARY         0x61    /* KEEPER'S DIARY */
#define ITEM_ORDERS                0x62    /* ORDERS */
#define ITEM_PASS_NUMBER           0x63    /* PASS NUMBER */
#define ITEM_PLANT42_REPORT        0x64    /* PLANT42 REPORT */
#define ITEM_FAX                   0x65    /* FAX */
#define ITEM_SCRAPBOOK             0x66    /* SCRAPBOOK */
#define ITEM_SECURITY_SYSTEM       0x67    /* SECURITY SYSTEM */
#define ITEM_RESEARCHERS_LETTER    0x68    /* RESEARCHER'S LETTER */
#define ITEM_V_JOLT_REPORT         0x69    /* "V-JOLT" REPORT */
#define ITEM_BARRYS_PICTURE        0x6A    /* BARRY'S PICTURE */
#define ITEM_PASS_CODE01           0x6B    /* PASS CODE01 */
#define ITEM_PASS_CODE02           0x6C    /* PASS CODE02 */
#define ITEM_PASS_CODE03           0x6D    /* PASS CODE03 */
#define ITEM_BOTANY_BOOK           0x6E    /* BOTANY BOOK */

/* Sce_em_set: the enemy / NPC table index (Em_tbl, re1_flags.h). */
// @scd EM_ID enum
#define EM_ID_ZOMBIE_0             0x00
#define EM_ID_ZOMBIE_1             0x01
#define EM_ID_CERBERUS             0x02
#define EM_ID_WEB_SPINNER          0x03
#define EM_ID_BLACK_TIGER          0x04
#define EM_ID_CROW                 0x05
#define EM_ID_HUNTER               0x06
#define EM_ID_WASP                 0x07
#define EM_ID_PLANT42              0x08
#define EM_ID_CHIMERA              0x09
#define EM_ID_ADDER                0x0A
#define EM_ID_NEPTUNE              0x0B
#define EM_ID_TYRANT_1             0x0C
#define EM_ID_YAWN_1               0x0D
#define EM_ID_PLANT42_ROOTS        0x0E
#define EM_ID_MONSTER_PLANT        0x0F
#define EM_ID_TYRANT_2             0x10
#define EM_ID_ZOMBIE_LAB           0x11
#define EM_ID_YAWN_2               0x12
#define EM_ID_SPIDERWEB            0x13
#define EM_ID_COMP_ARM_R           0x14
#define EM_ID_COMP_ARM_L           0x15
#define EM_ID_SPL_BASE             0x16

/* Sce_em_set: the behaviour flags (Be_flg low byte). */
// @scd BE flags
#define BE_ALIVE                   0x01
#define BE_TRANS                   0x02
#define BE_INVISIBLE               0x04
#define BE_DEAD                    0x08
#define BE_DISABLED                0x10
#define BE_SHADOW                  0x20
#define BE_NO_HIT                  0x40
#define BE_ACTIVE                  0x80

#endif
