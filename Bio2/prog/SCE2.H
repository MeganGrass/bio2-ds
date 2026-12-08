/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\SCE2.H
 */

#ifndef SCE2_H
#define SCE2_H

#include "DEF\TYPES.H"

/*
    layout of the 0x3000-byte ITPS_ITP block that Sce_Item_get loads at
    G.pFree_work. Set_item receives the Item_img address and uploads from it,
    through Pix_trans, a rectangle 20 halfwords wide by 30 lines and, for items
    that take two slots, a second one 1200 bytes further in. Only Item_img is
    used through this type.
 */
typedef struct
{
    UCHAR Head[0x21A0];                   // not accessed through this struct
    USHORT Item_img[2][30][20];           // two icon images of 20 x 30 halfwords
    UCHAR Tail[0x3000 - 0x21A0 - sizeof(USHORT) * 2 * 30 * 20];    // not accessed through this struct
} SCE_ITP_BUF;

extern UCHAR Itp_check_sum[]; // checksum of each item picture, indexed by item id (def\ITP_SUM.H)

/*
    script opcode handlers (entries of Sce_jmp_tbl, SCE0.C). pSce->Data points
    at the opcode byte; "byte n" and "halfword +n" below are offsets from it.
    each handler advances pSce->Data past its record and returns 1 (run the
    next opcode) unless its comment says otherwise. "the work" is pSce->pWork.
 */

/*
    requests SE through Snd_se_stad (bank = byte 1, SE number and 3D flag =
    low and high byte of halfword +2) at the x/y/z offset in the record,
    relative to the work picked by halfword +4 (kind in the low byte, number
    in the high byte). NO_WK uses the offset alone; kinds above
    OM_WK leave the work pointer unset
 */
ULONG Se_on(SCE_TASK* pSce);

/*
    replaces bits 7..15 of the Id of room collision (SCA_DATA) entry byte 1
 */
ULONG Sca_id_set(SCE_TASK* pSce);

/*
    spawns an effect with Esp_call: id, type and Mag from the record, attached
    to the Get_matrix result, with an x/y/z offset and a direction
 */
ULONG Sce_espr_on(SCE_TASK* pSce);

/*
    as Sce_espr_on through Esp_call2, which also stores record byte 1 as the
    sprite's Id2 (the value Sce_espr_kill2 matches)
 */
ULONG Sce_espr_on2(SCE_TASK* pSce);

/*
    as Sce_espr_on through Esp_call3D, with a second vector that is stored in
    the sprite's Cdir_x/y/z
 */
ULONG Sce_espr3d_on(SCE_TASK* pSce);

/*
    as Sce_espr3d_on through Esp_call3D2, which also stores record byte 1 as
    the sprite's Id2
 */
ULONG Sce_espr3d_on2(SCE_TASK* pSce);

/*
    kills the effects with id byte 1 and type byte 2 that are attached to the
    matrix selected by bytes 3 and 4
 */
ULONG Sce_espr_kill(SCE_TASK* pSce);

/*
    kills every effect whose Id2 equals byte 1
 */
ULONG Sce_espr_kill2(SCE_TASK* pSce);

/*
    kills all effects attached to the matrix selected by bytes 1 and 2, or
    every effect when byte 1 is ALL_WK
 */
ULONG Sce_espr_task(SCE_TASK* pSce);

/*
    sets Routine0 (byte 3) of the effects with id byte 1 and type byte 2 that
    are attached to the matrix selected by bytes 4 and 5
 */
ULONG Sce_espr_control(SCE_TASK* pSce);

/*
    returns a matrix. without bit 7, Work_kind is a work kind (NO_WK .. ALL_WK): GsIDMATRIX,
    player, sub-player, enemy Work_no or object Work_no. with bit 7, it is the
    work matrix of part (Work_kind & 0x1F) of the player, sub-player or enemy
    Work_no, chosen by bits 5..6. other values set no return value or leave
    the work pointer unset (object parts are not handled)
 */
MATRIX* Get_matrix(SCHAR Work_kind, SCHAR Work_no);

/*
    puts the work in scenario routine byte 1 (Routine_0 4) with motion number
    byte 2 and Sce_flg byte 3; clears Move_cnt and Sce_free0/1
 */
ULONG Plc_motion(SCE_TASK* pSce);

/*
    sends the work to a destination point with scenario routine byte 2 (not
    re-armed when SCE_FLG_LOOP_ON is set and Routine_1 already matches), and
    stores Set_flg_no (byte 3). for the walk, run, back, slow-back and turn
    routines Sce_free0, the turn rate, comes from column 1 of the matching
    SPL_TBL.H table, row Id + 0x10 for Id < 0x10, else Id - 0x40. clears
    Sce_flg and Sce_free1, and copies the destination to Sce_free2/3
 */
ULONG Plc_dest(SCE_TASK* pSce);

/*
    puts the work in scenario routine byte 1 (Routine_0 4) and clears
    Sce_free0/1
 */
ULONG Plc_gun(SCE_TASK* pSce);

/*
    skips the one-byte opcode with no other effect than nine volatile stores to
    a local array that is never read. the stores, and the do/while(0) that
    keeps the loads of 0x25D and 0x91 ahead of them, are needed for the
    matching build
 */
ULONG Plc_gun_eff(SCE_TASK* pSce);

/*
    sets the work's Neck_flg for neck mode byte 1, stores the three Neck_point
    values (their meaning depends on the mode) and the neck turn steps in part
    8's Free[6]. for NECK_TRACE the first two
    values are a work type and enemy number, turned into a G.pEnemy index in
    Neck_point_x, with Neck_point_y set to -0x8000
 */
ULONG Plc_neck(SCE_TASK* pSce);

/*
    returns the work to Routine_0 1, clears Neck_flg and clears Type bits
    EM_TYPE_SCE_FLG | EM_TYPE_ROOTCK_OFF; for Id < 0x10 clears Type bits 12..15 as well
 */
ULONG Plc_ret(SCE_TASK* pSce);

/*
    saves the work's four routine bytes in R_no_bak and sets them to the stop
    value 0x1404; when they already hold 0x1404, restores the saved word
 */
ULONG Plc_stop(SCE_TASK* pSce);

/*
    ORs, assigns or XORs (byte 1) the halfword at +2 into the work's Sce_flg
 */
ULONG Plc_flg(SCE_TASK* pSce);

/*
    sets the work's Sce_free0 or Sce_free1, chosen by byte 1
 */
ULONG Plc_rot(SCE_TASK* pSce);

/*
    sets the work's Move_cnt to byte 1
 */
ULONG Plc_cnt(SCE_TASK* pSce);

/*
    creates an enemy work from the SCE_EM_SET record (22 bytes consumed)
    at G.pEnemy[Em_no + 2], loading or reusing its model, unless Em_set_flg is
    not 0xFF and its bit is set in Enemy_flg (Enemy_flg2 from stage index 3 or
    with STAT_SPECIAL_RUN)
 */
ULONG Sce_em_set(SCE_TASK* pSce);

/*
    Sce_em_set with a chance test (24-byte record). while the room's Map_flg
    bit is clear, rolls 0..99: below the record's percent value sets bit
    Em_set_flg in ExData2 (ExData3), otherwise in Enemy_flg (Enemy_flg2).
    then spawns the enemy unless that enemy flag bit is set
 */
ULONG Sce_em_set2(SCE_TASK* pSce);

/*
    returns byte 1 when any key in the mask at +2 is set in G.Key, otherwise
    byte 1 XOR 1
 */
ULONG Sce_key_ck(SCE_TASK* pSce);

/*
    as Sce_key_ck, testing G.Key_trg
 */
ULONG Sce_trg_ck(SCE_TASK* pSce);

/*
    packs bytes 1..5 into one code and passes it to Snd_bgm_ctr
 */
ULONG Sce_bgm_control(SCE_TASK* pSce);

/*
    builds a code from the halfwords at +2, +4 and +6 and passes it to
    Snd_bgm_tbl_set to patch a room's BGM table entry
 */
ULONG Sce_bgmtbl_set(SCE_TASK* pSce);

/*
    starts fade slot byte 1 with Fade_set (blend byte 2, colour mask byte 3,
    priority 7) over a 320x240 rectangle. for a nonzero step the start
    brightness is 0 when positive and step + 0x8000 when negative
 */
ULONG Sce_fade_set(SCE_TASK* pSce);

/*
    sets the brightness of fade channel byte 1 with Fade_adjust (colour 0,
    full-screen rectangle)
 */
ULONG Sce_fade_adjust(SCE_TASK* pSce);

/*
    starts XA playback with Xa_play(byte 1, halfword +2) and sets
    STAT_XA_VOICE
 */
ULONG Xa_on(SCE_TASK* pSce);

/*
    sets the XA volume Cd.Vol to byte 1 when it is below 0x80
 */
ULONG Xa_vol(SCE_TASK* pSce);

/*
    first call scales Volume_Se to byte 1 percent and saves the old value in
    Sce.Se_vol; the next call restores it
 */
ULONG Se_vol(SCE_TASK* pSce);

/*
    shifts all 240 screen lines alike for the frame: line_mode_set(0, 7), then
    line_trans for every line with slide -(signed byte 1) and source line
    offset signed byte 2, then line_scr_end. line_trans queues nothing when
    byte 1 is negative or both values are zero
 */
ULONG Sce_shake_on(SCE_TASK* pSce);

/*
    starts a line-scroll primitive chain with line_mode_set(byte 1,
    halfword +2)
 */
ULONG Sce_line_start(SCE_TASK* pSce);

/*
    queues one screen line's copy with line_trans (line byte 1, slide and
    source offsets from +2 and +4)
 */
ULONG Sce_line_main(SCE_TASK* pSce);

/*
    closes the line-scroll chain with line_scr_end
 */
ULONG Sce_line_end(SCE_TASK* pSce);

/*
    sets Sce.Mizu_div_max to byte 1 and, if nonzero, takes that many sets of
    26 POLY_GT4 (two per cell of 13) from G.pFree_work and fills them. when
    byte 1 is zero it does not advance pSce->Data and returns the script
    pointer instead of 1
 */
ULONG Mizu_div_set(SCE_TASK* pSce);

/*
    returns 1 when item byte 1 is in the inventory, 0 otherwise
 */
ULONG Keep_Item_ck(SCE_TASK* pSce);

/*
    returns the comparison (EQ .. AND in byte 1) of the equipped slot's quantity
    (0 with nothing equipped) against byte 2
 */
ULONG Sce_Item_cmp(SCE_TASK* pSce);

/*
    clears the first inventory slot holding item byte 1, if any, then calls
    Sort_item
 */
ULONG Sce_Item_lost(SCE_TASK* pSce);

/*
    subtracts byte 2 from the quantity of item byte 1 (8-bit, no underflow
    check), clears the slot when it reaches 0 and calls Sort_item
 */
ULONG Sce_Item_lost2(SCE_TASK* pSce);

/*
    makes item byte 1 the player's weapon (0 unequips): updates the weapon
    number in Type and St's equip slot/id, then calls Weapon_cls and
    Pl_weapon_ch
 */
ULONG Weapon_chg(SCE_TASK* pSce);

/*
    reads item byte 1's block of ITPS_ITP into G.pFree_work and calls Set_item
    with quantity byte 2, which stores the item and uploads its icon(s)
 */
ULONG Sce_Item_get(SCE_TASK* pSce);

/*
    sets the colour, half size and offset of the shadow of the player,
    sub-player or an enemy
 */
ULONG Kage_set(SCE_TASK* pSce);

/*
    sets one position axis (byte 3, MEMBER_POS_*) of light byte 2 in the
    current camera cut's light data to the value at +4
 */
ULONG Light_pos_set(SCE_TASK* pSce);

/*
    sets falloff distance L[byte 1] of the current camera cut's light data
 */
ULONG Light_kido_set(SCE_TASK* pSce);

/*
    sets the colour (bytes 2..4) of light byte 1 in the current camera cut
 */
ULONG Light_color_set(SCE_TASK* pSce);

/*
    as Light_pos_set, with the camera cut taken from byte 1
 */
ULONG Light_pos_set2(SCE_TASK* pSce);

/*
    sets falloff distance L[byte 3] of camera cut byte 2 to the value at +4
 */
ULONG Light_kido_set2(SCE_TASK* pSce);

/*
    sets the colour (bytes 3..5) of light byte 2 in camera cut byte 1
 */
ULONG Light_color_set2(SCE_TASK* pSce);

/*
    sets G.Scrl_y, the screen's vertical scroll offset, from halfword +2
 */
ULONG Sce_scr_move(SCE_TASK* pSce);

/*
    sets or clears flag bit 0x80 of room floor entry byte 1: byte 2 of 1
    clears the bit, anything else sets it. out-of-range entries are ignored
 */
ULONG Flr_set(SCE_TASK* pSce);

/*
    prepares playback of movie byte 1 with Init_movie_work
 */
ULONG Movie_on(SCE_TASK* pSce);

/*
    makes the work the active partner: Routine_0 1, neck linked to the player,
    sets STAT_SUB_PLAYER, takes Life from SaveData.Dummy[0] with Max_life 200;
    for Id 0x45 and 0x4F also clears bit 0x2000 of the halfword at Free[2]
 */
ULONG Splc_ret(SCE_TASK* pSce);

/*
    hands the partner to the script: scenario routine 6, neck linked to itself
    and locked, EM_TYPE_SCE_FLG | EM_TYPE_ROOTCK_OFF set and EM_TYPE_AUTO_FLG cleared, STAT_SUB_PLAYER
    cleared, Life and Max_life -1
 */
ULONG Splc_sce(SCE_TASK* pSce);

/*
    sets the sub-player's Life, Max_life and saved SaveData.Dummy[0] to 200
    and clears SaveData.Dummy1[1]
 */
ULONG Evt_next2(SCE_TASK* pSce);

/*
    sets STAT_MIRROR_MATRIX and the mirror axis (byte 1), plane position and
    bounds
 */
ULONG Mirror_set(SCE_TASK* pSce);

/*
    sets up body part byte 2 of the work: ORs 0x4A into its Be_flg, sets
    Poly_rgb from bytes 3..5, clears Free[4] and loads Free[0], [2], [6], [1]
    and [3] from the record
 */
ULONG Sce_parts_bomb(SCE_TASK* pSce);

/*
    sets up body part byte 1 of the work: ORs 0x1062 into its Be_flg, clears
    Timer3 and loads Old_x/y/z, Timer1 and Old_x2/y2/z2 from the record
 */
ULONG Sce_parts_down(SCE_TASK* pSce);

/*
    in the first Cc_work colour-change slot owned by the work, sets the low 6
    bits of Cc_ctr (byte 1) and Cc_cnt, Cc_wait and Cc_num (bytes 2..4)
 */
ULONG Col_chg_set(SCE_TASK* pSce);

/*
    sets the player's life to Max_life and clears Poison_timer and Poison_down
 */
ULONG Plc_heal(SCE_TASK* pSce);

/*
    requests the status screen with ST_TYPE_MAP_HINT and St.dm00 = byte 1 (the
    room the map screen highlights)
 */
ULONG St_map_hint(SCE_TASK* pSce);

/*
    returns 1 when Sca_ck_line finds nothing between the positions of
    G.pEnemy[byte 1] and G.pEnemy[byte 2], else 0
 */
ULONG Sce_em_pos_ck(SCE_TASK* pSce);

/*
    returns 1 while the player's Poison_timer is nonzero, else 0
 */
ULONG Poison_ck(SCE_TASK* pSce);

/*
    clears the player's Poison_timer and Poison_down and resets the player to
    Routine_0 1
 */
ULONG Poison_clr(SCE_TASK* pSce);

/*
    queues a small-motor rumble with Pad_vib_set0(Time, Attr)
 */
ULONG Vib_set0(SCE_TASK* pSce);

/*
    queues a large-motor rumble with Pad_vib_set1(Time, byte 1 power, Attr)
 */
ULONG Vib_set1(SCE_TASK* pSce);

/*
    queues a large-motor power ramp with Pad_vib_fade_set(Time, byte 2,
    byte 3, Attr)
 */
ULONG Vib_fade_set(SCE_TASK* pSce);

#endif // SCE2_H
