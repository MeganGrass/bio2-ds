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

// item combination tables (Item_data_tbl[].Item_mix_data), defined in ST_SUB04.C. each is listed with
// the ids of the held items that use it
extern ITEM_MIX_DATA Mix_nodata;       // all-zero entry of the items with no combinations
extern ITEM_MIX_DATA Mix_beretta[2];   // items 2, 3, 4, 13 and 19
extern ITEM_MIX_DATA Mix_magnam[2];    // items 5 and 6
extern ITEM_MIX_DATA Mix_shotgun[2];   // items 7 and 8
extern ITEM_MIX_DATA Mix_machinegun;   // item 15
extern ITEM_MIX_DATA Mix_fire;         // item 16
extern ITEM_MIX_DATA Mix_bowgun;       // item 12
extern ITEM_MIX_DATA Mix_g_n[3];       // item 9
extern ITEM_MIX_DATA Mix_g_f[3];       // item 10
extern ITEM_MIX_DATA Mix_g_a[3];       // item 11
extern ITEM_MIX_DATA Mix_spark;        // item 14
extern ITEM_MIX_DATA Mix_bullet[6];    // item 0x14
extern ITEM_MIX_DATA Mix_dot380[2];    // item 0x1B
extern ITEM_MIX_DATA Mix_shot_dan[3];  // item 0x15
extern ITEM_MIX_DATA Mix_arrow[2];     // item 0x1D
extern ITEM_MIX_DATA Mix_mag_dan[3];   // item 0x16
extern ITEM_MIX_DATA Mix_nen[2];       // item 0x17
extern ITEM_MIX_DATA Mix_battley[2];   // item 0x1C
extern ITEM_MIX_DATA Mix_g_normal[4];  // item 0x18
extern ITEM_MIX_DATA Mix_g_fire[4];    // item 0x19
extern ITEM_MIX_DATA Mix_g_acid[4];    // item 0x1A
extern ITEM_MIX_DATA Mix_ink_ribbon;   // item 0x1E
extern ITEM_MIX_DATA Mix_parts_a;      // item 0x20
extern ITEM_MIX_DATA Mix_parts_b;      // item 0x21
extern ITEM_MIX_DATA Mix_parts_c;      // item 0x22
extern ITEM_MIX_DATA Mix_m_a;          // unreferenced mix entry
extern ITEM_MIX_DATA Mix_m_b;          // unreferenced mix entry
extern ITEM_MIX_DATA Mix_g[5];         // item 0x26 (green herb)
extern ITEM_MIX_DATA Mix_r[2];         // item 0x27 (red herb)
extern ITEM_MIX_DATA Mix_b[3];         // item 0x28 (blue herb)
extern ITEM_MIX_DATA Mix_gr;           // item 0x2A (green + red mix)
extern ITEM_MIX_DATA Mix_gg[2];        // item 0x29 (green + green mix)
extern ITEM_MIX_DATA Mix_gb[2];        // item 0x2B (green + blue mix)
extern ITEM_MIX_DATA Mix_p_bomb;       // item 0x41
extern ITEM_MIX_DATA Mix_fuse;         // item 0x40
extern ITEM_MIX_DATA Mix_Jaguar_a;     // item 0x38
extern ITEM_MIX_DATA Mix_Jaguar_b;     // item 0x39

// room sprite tables of the map pages (see Map_info), defined in ST_SUB04.C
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
extern MAP_DATA Map_stage6_4[7];
extern MAP_DATA Map_stage7_0[6];
extern MAP_DATA Map_stage7_1[2];

// Itp_check_sum is defined in SCE2.C with 100 entries (St_init02 can index up to 0x67); the other
// globals here are defined in ST_SUB02.C
extern UCHAR Itp_check_sum[]; // checksum of each item picture, indexed by item id
extern SHORT yy;              // height of the item picture quad, shrunk during the pickup animation (xx is the width)
extern SHORT xx;              // width of the item picture quad (yy is the height)
extern LONG add_y;            // per-frame Y step applied while an item moves to its pickup slot
extern SHORT f_x;             // item picture quad X offset from Frame_pos_x
extern SHORT f_y;             // item picture quad Y offset from Frame_pos_y
extern UCHAR timer;           // frame counter for the item pickup animation

/*
    item get / file view entry point, for id = G.Get_item_id

    id < 0x68: load the item picture, build the item-get screen and wait for
    the fade in
    id >= 0x68: add file (id - 0x68) to the file list with St_file_set, load
    its document screen, wait for the fade in and play a sound
 */
VOID St_init02(VOID);

/*
    item get / file view screen, one frame: run the proc for Sub_rtn0 (fade out,
    fade wait, check, item, file), then, unless File_flg is set, redraw the item
    picture and status panels
 */
VOID St_main02(VOID);

/*
    check page: decides what the pickup does

    item 0x52 (0x4E on DISC2) goes to item page step 0x13 with no message; a
    stackable item (ids 0x14..0x1F) already held in a slot with room for the
    whole picked-up count (held + count <= Item_max) is marked to merge into
    that slot, even with no free slot; otherwise Search_item(1) and
    Check_item_space pick the message and item page step. the item page is
    entered in every case
 */
VOID St_get_check(VOID);

/*
    item page: after a yes answer (or the step 0x13 delay for item 0x52, 0x4E
    on DISC2), animates the item picture into its slot, then adds the item to
    the inventory, clears the AOT id, sets Get_id and the pickup's Item_flg
    (Item_flg2 when Stage_no >= 4) bit, hides its object model and, when its
    effect byte has bit 7 set, calls Esp_kill. after the closing message, or
    when nothing is taken, it leaves the screen
 */
VOID St_get_item(VOID);

/*
    draws the open document: its two page-image sprites, the next-page arrow (or
    the end mark on the last page, both only while Sub_rtn1 < 2) and the
    previous-page arrow (Sub_rtn1 0, past page 0). uses the sprite pool
    St_pool_c100 that St_init_disp_file fills
 */
VOID St_disp_file2(VOID);

/*
    file view page: handles page-turn input and the scroll animation between
    document pages, then draws with St_disp_file2. step 6 instead waits for
    the closing message, records the pickup (AOT id, Get_id, item flag, object
    model, Esp_kill) and leaves the screen
 */
VOID St_get_file(VOID);

#endif // ST_SUB02_H
