/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\ST_SUB02.H
 */

#ifndef ST_SUB02_H
#define ST_SUB02_H

#include "DEF\TYPES.H"
#include "GAME.H"

// jump table (St_main02), move_tbl (St_get_item) and add (St_get_file) are function-local statics in
// ST_SUB02.C; the header copies were shadowed and removed

// item-mix combination result tables, defined in ST_SUB04.C
extern ITEM_MIX_DATA Mix_nodata;       // "no result" placeholder mix entry
extern ITEM_MIX_DATA Mix_beretta[2];   // combination results for the Beretta handgun
extern ITEM_MIX_DATA Mix_magnam[2];    // combination results for the Magnum
extern ITEM_MIX_DATA Mix_shotgun[2];   // combination results for the shotgun
extern ITEM_MIX_DATA Mix_machinegun;   // combination result for the submachine gun
extern ITEM_MIX_DATA Mix_fire;         // combination result for flame rounds
extern ITEM_MIX_DATA Mix_bowgun;       // combination result for the bowgun
extern ITEM_MIX_DATA Mix_g_n[3];       // combination results for normal gunpowder
extern ITEM_MIX_DATA Mix_g_f[3];       // combination results for flame gunpowder
extern ITEM_MIX_DATA Mix_g_a[3];       // combination results for acid gunpowder
extern ITEM_MIX_DATA Mix_spark;        // combination result for spark rounds
extern ITEM_MIX_DATA Mix_bullet[6];    // combination results for handgun bullets
extern ITEM_MIX_DATA Mix_dot380[2];    // combination results for .380 rounds
extern ITEM_MIX_DATA Mix_shot_dan[3];  // combination results for shotgun shells
extern ITEM_MIX_DATA Mix_arrow[2];     // combination results for crossbow arrows
extern ITEM_MIX_DATA Mix_mag_dan[3];   // combination results for Magnum rounds
extern ITEM_MIX_DATA Mix_nen[2];       // combination results for an unidentified item
extern ITEM_MIX_DATA Mix_battley[2];   // combination results for the battery
extern ITEM_MIX_DATA Mix_g_normal[4];  // combination results for normal grenade rounds
extern ITEM_MIX_DATA Mix_g_fire[4];    // combination results for flame grenade rounds
extern ITEM_MIX_DATA Mix_g_acid[4];    // combination results for acid grenade rounds
extern ITEM_MIX_DATA Mix_ink_ribbon;   // combination result for the ink ribbon
extern ITEM_MIX_DATA Mix_parts_a;      // combination result for part A
extern ITEM_MIX_DATA Mix_parts_b;      // combination result for part B
extern ITEM_MIX_DATA Mix_parts_c[3];   // combination results for part C
extern ITEM_MIX_DATA Mix_g[5];         // combination results for the green herb
extern ITEM_MIX_DATA Mix_r[2];         // combination results for the red herb
extern ITEM_MIX_DATA Mix_b[3];         // combination results for the blue herb
extern ITEM_MIX_DATA Mix_gr;           // combination result for a green+red herb mix
extern ITEM_MIX_DATA Mix_gg[2];        // combination results for a green+green herb mix
extern ITEM_MIX_DATA Mix_gb[2];        // combination results for a green+blue herb mix
extern ITEM_MIX_DATA Mix_p_bomb;       // combination result for the pipe bomb
extern ITEM_MIX_DATA Mix_fuse;         // combination result for the fuse
extern ITEM_MIX_DATA Mix_Jaguar_a;     // combination result for Jaguar object part A
extern ITEM_MIX_DATA Mix_Jaguar_b;     // combination result for Jaguar object part B

// per-stage room-icon map data, defined in ST_SUB04.C
extern MAP_DATA Map_stage1_0[8];
extern MAP_DATA Map_stage1_1[4];
extern MAP_DATA Map_stage1_2[15];
extern MAP_DATA Map_stage1_3[3];
extern MAP_DATA Map_stage2_0[18];
extern MAP_DATA Map_stage2_1[11];
extern MAP_DATA Map_stage3_0[11];
extern MAP_DATA Map_stage4_0[6];
extern MAP_DATA Map_stage4_1[13];
extern MAP_DATA Map_stage5_0[4];
extern MAP_DATA Map_stage5_1[3];
extern MAP_DATA Map_stage5_2[3];
extern MAP_DATA Map_stage5_3[2];
extern MAP_DATA Map_stage6_0[6];
extern MAP_DATA Map_stage6_1[1];
extern MAP_DATA Map_stage6_2[1];
extern MAP_DATA Map_stage6_3[13];
extern MAP_DATA Map_stage6_4[4];
extern MAP_DATA Map_stage6_5[3];
extern MAP_DATA Map_stage7_0[6];
extern MAP_DATA Map_stage7_1[2];

// globals defined in ST_SUB02.C
extern UCHAR Itp_check_sum[]; // per-item checksum table (St_init02 indexes up to 0x67)
extern SHORT yy;              // item/cursor animation Y coordinate (xx is the X counterpart)
extern SHORT xx;              // item/cursor animation X coordinate (yy is the Y counterpart)
extern LONG add_y;            // per-frame Y step applied while an item moves to its pickup slot
extern SHORT f_x;             // item/cursor sprite X position during the pickup animation
extern SHORT f_y;             // item/cursor sprite Y position during the pickup animation
extern UCHAR timer;           // frame counter for the item pickup animation

/*
    item get / file view entry point

    id < 0x68: load and show the item-get screen for item id and wait for the fade in
    id >= 0x68: load and show the save-file document screen for slot (id - 0x68) and
    wait for the fade in
 */
VOID St_init02(VOID);

/*
    item get / check screen, one frame: run the proc for Sub_rtn0 (fade out, fade
    wait, check, item, file), then redraw the item list display while on the
    check/item pages
 */
VOID St_main02(VOID);

/*
    check page: decides what the pickup does

    item 0x52 opens sub-page 0x13; a stackable item (ids 0x14..0x1F) already held
    with room below Item_max merges into its slot; otherwise the result of
    Search_item(1) and the free-space check pick the message, and the item page
    is entered
 */
VOID St_get_check(VOID);

/*
    item page: runs the pickup fly-in animation, then adds the item to the save
    data, sets Get_id, flags the room's item-get bit and, for a glowing pickup,
    kills its ESP effect
 */
VOID St_get_item(VOID);

/*
    draws the file-select header sprites: position, page indicator and the
    prev/next page arrows for the current save-file document page
 */
VOID St_disp_file2(VOID);

/*
    file view page: handles page-turn input and the scroll animation between
    document pages, then falls through to St_disp_file2; case 6 instead performs
    the deferred item pickup bookkeeping (Get_id, item flag, ESP kill)
 */
VOID St_get_file(VOID);

#endif // ST_SUB02_H
