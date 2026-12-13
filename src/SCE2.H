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

#include "TYPES.H"

#include "SCE0.H"

typedef struct
{
    UCHAR Head[0x21A0];                                         // start of the ITPS_ITP block; not accessed
    USHORT Item_img[2][30][20];                                 // item icon, 20 x 30 halfwords; [1] only for two-slot items
    UCHAR Tail[0x3000 - 0x21A0 - sizeof(USHORT) * 2 * 30 * 20]; // rest of the 0x3000-byte block; not accessed
} SCE_ITP_BUF;

extern UCHAR Itp_check_sum[];

/*
    plays an SE with Snd_se_stad: bank is record byte 1, halfword +2 gives the SE number (low byte) and 3D mode
    (high byte), halfword +4 the work kind (low byte) and number (high byte) whose position the x/y/z offset
    at +6 is added to. NO_WK uses the offset alone; a kind above OM_WK leaves the work pointer unset

    pSce   script task, Data at the opcode record
 */
ULONG Se_on(SCE_TASK* pSce);

/*
    replaces bits 7-15 of the Id of room collision (SCA_DATA) record byte 1 + 1 with those of the record's Id

    pSce   script task, Data at the opcode record
 */
ULONG Sca_id_set(SCE_TASK* pSce);

/*
    spawns an effect with Esp_call: id (low byte) and type (high byte) from halfword +2, Mag from +6 and direction from +14,
    at the x/y/z offset at +8 on the matrix Get_matrix picks from the work selector at +4

    pSce   script task, Data at the opcode record
 */
ULONG Sce_espr_on(SCE_TASK* pSce);

/*
    as Sce_espr_on through Esp_call2, which also stores record byte 1 as the sprite's Id2 (the value Sce_espr_kill2 matches)

    pSce   script task, Data at the opcode record
 */
ULONG Sce_espr_on2(SCE_TASK* pSce);

/*
    as Sce_espr_on through Esp_call3D, with a second vector that is stored in the sprite's Cdir_x/y/z

    pSce   script task, Data at the opcode record
 */
ULONG Sce_espr3d_on(SCE_TASK* pSce);

/*
    as Sce_espr3d_on through Esp_call3D2, which also stores record byte 1 as the sprite's Id2

    pSce   script task, Data at the opcode record
 */
ULONG Sce_espr3d_on2(SCE_TASK* pSce);

/*
    kills the effects with id record byte 1 and type byte 2 that are attached to the matrix selected by bytes 3 and 4

    pSce   script task, Data at the opcode record
 */
ULONG Sce_espr_kill(SCE_TASK* pSce);

/*
    kills every effect whose Id2 equals record byte 1

    pSce   script task, Data at the opcode record
 */
ULONG Sce_espr_kill2(SCE_TASK* pSce);

/*
    kills all effects attached to the matrix selected by record bytes 1 and 2, or every effect when byte 1 is ALL_WK

    pSce   script task, Data at the opcode record
 */
ULONG Sce_espr_task(SCE_TASK* pSce);

/*
    sets Routine0 (record byte 3) of the effects with id byte 1 and type byte 2 that are attached to the matrix
    selected by bytes 4 and 5

    pSce   script task, Data at the opcode record
 */
ULONG Sce_espr_control(SCE_TASK* pSce);

/*
    finds the matrix of a work or of one of its parts

    Work_kind   without bit 7: NO_WK (GsIDMATRIX), PL_WK, SPL_WK, EM_WK or OM_WK; with bit 7: part Work_kind & 0x1F
                of the work chosen by bits 5-6 (0 player, 1 sub-player, 2 enemy Work_no)
    Work_no     enemy or object-model number
    returns     the matrix; any other kind (including object-model parts) gives an undefined result
 */
MATRIX* Get_matrix(SCHAR Work_kind, SCHAR Work_no);

/*
    puts the work in scenario routine (Routine_0 PL_R0_SCENARIO) with Routine_1 = record byte 1, motion number byte 2 and
    Sce_flg byte 3; clears Move_cnt and Sce_free0/1

    pSce   script task, Data at the opcode record
 */
ULONG Plc_motion(SCE_TASK* pSce);

/*
    sends the work to the destination at +4 with scenario Routine_1 = record byte 2 (not re-armed when SCE_FLG_LOOP_ON
    is set and Routine_1 already matches) and stores Set_flg_no (byte 3). for the walk, run, back, slow-back and turn
    routines Sce_free0, the turn rate, comes from column 1 of the matching SPL_TBL.H table, row Id + 0x10 for Id < 0x10,
    else Id - 0x40. clears Sce_flg and Sce_free1 and copies the destination to Sce_free2/3

    pSce   script task, Data at the opcode record
 */
ULONG Plc_dest(SCE_TASK* pSce);

/*
    puts the work in scenario routine (Routine_0 PL_R0_SCENARIO) with Routine_1 = record byte 1; clears Sce_free0/1

    pSce   script task, Data at the opcode record
 */
ULONG Plc_gun(SCE_TASK* pSce);

/*
    skips the opcode. the volatile stores to a dead local array and the do/while(0) that keeps two constant loads
    ahead of them are needed for the matching build

    pSce   script task, Data at the opcode record
 */
ULONG Plc_gun_eff(SCE_TASK* pSce);

/*
    sets the work's Neck_flg for neck mode record byte 1, stores the three Neck_point values (their meaning depends on the
    mode) and the neck turn steps in part 8's PartsNeck Sce_add_dir_y/z. for NECK_TRACE the first two values are a work type and enemy
    number, turned into a G.pEnemy index in Neck_point_x, with Neck_point_y set to -0x8000

    pSce   script task, Data at the opcode record
 */
ULONG Plc_neck(SCE_TASK* pSce);

/*
    returns the work to Routine_0 PL_R0_MOVE, clears Neck_flg and the Type bits EM_TYPE_SCE_FLG | EM_TYPE_ROOTCK_OFF;
    for Id < 0x10 also clears Type bits 12-15

    pSce   script task, Data at the opcode record
 */
ULONG Plc_ret(SCE_TASK* pSce);

/*
    saves the work's four routine bytes in R_no_bak and sets them to the stop value 0x1404; when they already hold
    0x1404, restores the saved word

    pSce   script task, Data at the opcode record
 */
ULONG Plc_stop(SCE_TASK* pSce);

/*
    assigns, ORs or XORs (record byte 1: PLC_FLG_*) the halfword at +2 into the work's Sce_flg; any other operation
    leaves it unchanged

    pSce   script task, Data at the opcode record
 */
ULONG Plc_flg(SCE_TASK* pSce);

/*
    sets the work's Sce_free0 or Sce_free1, chosen by record byte 1, to the halfword at +2

    pSce   script task, Data at the opcode record
 */
ULONG Plc_rot(SCE_TASK* pSce);

/*
    sets the work's Move_cnt to record byte 1

    pSce   script task, Data at the opcode record
 */
ULONG Plc_cnt(SCE_TASK* pSce);

/*
    creates an enemy work from the SCE_EM_SET record at G.pEnemy[Em_no + 2], loading or reusing its model, unless
    Em_set_flg is not 0xFF and its bit is set in Enemy_flg (Enemy_flg2 from stage index 3 or with STAT_4TH_SURVIVOR)

    pSce   script task, Data at the opcode record
 */
ULONG Sce_em_set(SCE_TASK* pSce);

/*
    Sce_em_set with a chance test. while the room's Map_flg bit is clear, rolls 0..99: below the record's percent value
    sets bit Em_set_flg in Ex_enemy_flg (Ex_enemy_flg2), otherwise in Enemy_flg (Enemy_flg2). then spawns the enemy
    unless that enemy flag bit is set

    pSce   script task, Data at the opcode record
 */
ULONG Sce_em_set2(SCE_TASK* pSce);

/*
    condition: tests the KEY_* mask at +2 against G.Key

    pSce      script task, Data at the opcode record
    returns   record byte 1 when any key of the mask is set, else byte 1 XOR 1
 */
ULONG Sce_key_ck(SCE_TASK* pSce);

/*
    condition: as Sce_key_ck, testing G.Key_trg

    pSce      script task, Data at the opcode record
    returns   record byte 1 when any key of the mask is set, else byte 1 XOR 1
 */
ULONG Sce_trg_ck(SCE_TASK* pSce);

/*
    packs record bytes 1-5 (channel, operation, program, volume + 1, pan + 1) into one code and passes it to Snd_bgm_ctr

    pSce   script task, Data at the opcode record
 */
ULONG Sce_bgm_control(SCE_TASK* pSce);

/*
    changes a room's BGM (Snd_bgm_tbl_set): halfword +2 holds the stage (high byte) and room, +4 the Main (low byte) and
    Sub track numbers, +6 the control bits (BGM_PANVT_*) ORed into them

    pSce   script task, Data at the opcode record
 */
ULONG Sce_bgmtbl_set(SCE_TASK* pSce);

/*
    starts fade slot record byte 1 with FadeSet (blend byte 2, colour mask byte 3, priority 7, level change Add per frame)
    over a 320x240 rectangle. for a nonzero Add the start level is 0 when positive and Add + 0x8000 when negative

    pSce   script task, Data at the opcode record
 */
ULONG Sce_fade_set(SCE_TASK* pSce);

/*
    sets the level of fade slot record byte 1 to Brightness with FadeAdjust (colour 0, no rectangle)

    pSce   script task, Data at the opcode record
 */
ULONG Sce_fade_adjust(SCE_TASK* pSce);

/*
    starts XA playback with Xa_play(record byte 1, halfword +2) and sets STAT_VOICE_OVER

    pSce   script task, Data at the opcode record
 */
ULONG Xa_on(SCE_TASK* pSce);

/*
    sets the XA volume Cd.Vol to record byte 1 when it is below 0x80

    pSce   script task, Data at the opcode record
 */
ULONG Xa_vol(SCE_TASK* pSce);

/*
    first call scales Volume_Se to record byte 1 percent and saves the old value in Sce.Se_vol; the next call restores it

    pSce   script task, Data at the opcode record
 */
ULONG Se_vol(SCE_TASK* pSce);

/*
    shifts all 240 screen lines alike for the frame: line_mode_set(0, OT0_BACK), then line_trans for every line with slide
    -(signed record byte 1) and source line offset signed byte 2, then line_scr_end. line_trans queues nothing when byte 1
    is negative or both values are zero

    pSce   script task, Data at the opcode record
 */
ULONG Sce_shake_on(SCE_TASK* pSce);

/*
    starts a line-scroll primitive chain with line_mode_set(record byte 1, halfword +2)

    pSce   script task, Data at the opcode record
 */
ULONG Sce_line_start(SCE_TASK* pSce);

/*
    queues one screen line's copy with line_trans (line record byte 1, slide and source offsets from +2 and +4)

    pSce   script task, Data at the opcode record
 */
ULONG Sce_line_main(SCE_TASK* pSce);

/*
    closes the line-scroll chain with line_scr_end

    pSce   script task, Data at the opcode record
 */
ULONG Sce_line_end(SCE_TASK* pSce);

/*
    sets Sce.Mizu_div_max to record byte 1 and, if nonzero, takes that many sets of 26 POLY_GT4 (two per cell of 13)
    from G.pFree_work and fills them

    pSce      script task, Data at the opcode record
    returns   SCE_RET_NEXT; when byte 1 is zero Data is not advanced and the script pointer is returned, which the
              schedulers handle as SCE_RET_END
 */
ULONG Mizu_div_set(SCE_TASK* pSce);

/*
    condition: tests whether item record byte 1 is in the inventory

    pSce      script task, Data at the opcode record
    returns   TRUE when present, else FALSE
 */
ULONG Keep_Item_ck(SCE_TASK* pSce);

/*
    condition: compares (operator EQ .. AND in record byte 1) the equipped slot's quantity, 0 with nothing equipped,
    against byte 2

    pSce      script task, Data at the opcode record
    returns   TRUE when the comparison holds, FALSE when it does not, TRUE for any other operator
 */
ULONG Sce_Item_cmp(SCE_TASK* pSce);

/*
    clears the first inventory slot holding item record byte 1, if any, then calls Sort_item

    pSce   script task, Data at the opcode record
 */
ULONG Sce_Item_lost(SCE_TASK* pSce);

/*
    subtracts record byte 2 from the quantity of item byte 1 (8-bit, no underflow check), clears the slot when it
    reaches 0 and calls Sort_item

    pSce   script task, Data at the opcode record
 */
ULONG Sce_Item_lost2(SCE_TASK* pSce);

/*
    makes item record byte 1 the player's weapon (0 unequips): updates the weapon number in Type and St's equip
    slot and id, then calls Weapon_cls and Pl_weapon_ch

    pSce   script task, Data at the opcode record
 */
ULONG Weapon_chg(SCE_TASK* pSce);

/*
    reads the ITPS_ITP block of item record byte 1 into G.pFree_work and calls Set_item with quantity byte 2, which stores
    the item and uploads its icon

    pSce   script task, Data at the opcode record
 */
ULONG Sce_Item_get(SCE_TASK* pSce);

/*
    sets the colour (record bytes 3-5), half size and offset (halfwords +6..+12) of the shadow of the player, sub-player
    or an enemy (kind byte 1, enemy number byte 2); any other kind leaves the shadow pointer unset

    pSce   script task, Data at the opcode record
 */
ULONG Kage_set(SCE_TASK* pSce);

/*
    sets one position axis (record byte 3, MEMBER_POS_*) of light byte 2 in the current camera cut's light data to
    the value at +4

    pSce   script task, Data at the opcode record
 */
ULONG Light_pos_set(SCE_TASK* pSce);

/*
    sets falloff distance L[record byte 1] of the current camera cut's light data to Brightness

    pSce   script task, Data at the opcode record
 */
ULONG Light_kido_set(SCE_TASK* pSce);

/*
    sets the colour (record bytes 2-4) of light byte 1 in the current camera cut

    pSce   script task, Data at the opcode record
 */
ULONG Light_color_set(SCE_TASK* pSce);

/*
    as Light_pos_set, with the camera cut taken from record byte 1

    pSce   script task, Data at the opcode record
 */
ULONG Light_pos_set2(SCE_TASK* pSce);

/*
    sets falloff distance L[record byte 3] of camera cut byte 2 to Brightness

    pSce   script task, Data at the opcode record
 */
ULONG Light_kido_set2(SCE_TASK* pSce);

/*
    sets the colour (record bytes 3-5) of light byte 2 in camera cut byte 1

    pSce   script task, Data at the opcode record
 */
ULONG Light_color_set2(SCE_TASK* pSce);

/*
    sets G.Scrl_y, the screen's vertical scroll offset, from Scrl_y of the record

    pSce   script task, Data at the opcode record
 */
ULONG Sce_scr_move(SCE_TASK* pSce);

/*
    sets or clears flag bit 0x80 of room floor entry record byte 1: byte 2 of 1 clears the bit, anything else sets it.
    out-of-range entries are ignored

    pSce   script task, Data at the opcode record
 */
ULONG Flr_set(SCE_TASK* pSce);

/*
    prepares playback of movie record byte 1 with Init_movie_work

    pSce   script task, Data at the opcode record
 */
ULONG Movie_on(SCE_TASK* pSce);

/*
    makes the work the active partner: Routine_0 PL_R0_MOVE, neck linked to the player, STAT_SUB_PLAYER set, Life taken from
    SaveData.Spl_life with Max_life 200; for Id EMD_45 and EMD_4F also clears SPL_FLG_LEFT_BEHIND (SplFree Move_flg)

    pSce   script task, Data at the opcode record
 */
ULONG Splc_ret(SCE_TASK* pSce);

/*
    hands the partner to the script: scenario routine with Routine_1 DEST_IDLE, neck linked to itself and locked,
    EM_TYPE_SCE_FLG | EM_TYPE_ROOTCK_OFF set, EM_TYPE_AUTO_FLG and STAT_SUB_PLAYER cleared, Life and Max_life -1

    pSce   script task, Data at the opcode record
 */
ULONG Splc_sce(SCE_TASK* pSce);

/*
    sets the sub-player's Life, Max_life and saved SaveData.Spl_life to 200 and clears SaveData.Spl_poison

    pSce   script task, Data at the opcode record
 */
ULONG Evt_next2(SCE_TASK* pSce);

/*
    sets STAT_MIRROR_MATRIX and the mirror axis (record byte 1), plane position and bounds

    pSce   script task, Data at the opcode record
 */
ULONG Mirror_set(SCE_TASK* pSce);

/*
    sets up body part record byte 2 of the work: ORs PARTS_BE_BIT1, PARTS_BE_BOMB and PARTS_BE_KEEP_WORKM into its Be_flg, sets Poly_rgb from bytes 3-5, clears PartsBomb
    Cnt0 and loads V0_x, V0_z, Gxz, V0_y and G from the record

    pSce   script task, Data at the opcode record
 */
ULONG Sce_parts_bomb(SCE_TASK* pSce);

/*
    sets up body part record byte 1 of the work: ORs PARTS_BE_BIT1, PARTS_BE_DOWN, PARTS_BE_KEEP_WORKM and PARTS_BE_OWN_LIGHT into its Be_flg, clears Timer3 and loads Old_x/y/z, Timer1
    and Old_x2/y2/z2 from the record

    pSce   script task, Data at the opcode record
 */
ULONG Sce_parts_down(SCE_TASK* pSce);

/*
    in the first Cc_work colour-change slot owned by the work, sets Cc_ctr to record byte 1 plus its old bits 6-7, and
    Cc_cnt, Cc_wait and Cc_num to bytes 2-4; does nothing when the work owns no slot

    pSce   script task, Data at the opcode record
 */
ULONG Col_chg_set(SCE_TASK* pSce);

/*
    sets the player's life to Max_life and clears Poison_timer and Poison_down

    pSce   script task, Data at the opcode record
 */
ULONG Plc_heal(SCE_TASK* pSce);

/*
    requests the status screen with ST_TYPE_MAP_HINT and St.dm00 = record byte 1 (the room the map screen highlights)

    pSce   script task, Data at the opcode record
 */
ULONG St_map_hint(SCE_TASK* pSce);

/*
    condition: tests the line between G.pEnemy[record byte 1] and G.pEnemy[byte 2] with Sca_ck_line

    pSce      script task, Data at the opcode record
    returns   TRUE when Sca_ck_line finds nothing in the way (returns 0), else FALSE
 */
ULONG Sce_em_pos_ck(SCE_TASK* pSce);

/*
    condition: tests the player's Poison_timer

    pSce      script task, Data at the opcode record
    returns   TRUE while it is nonzero, else FALSE
 */
ULONG Poison_ck(SCE_TASK* pSce);

/*
    clears the player's Poison_timer and Poison_down and resets the player to Routine_0 PL_R0_MOVE

    pSce   script task, Data at the opcode record
 */
ULONG Poison_clr(SCE_TASK* pSce);

/*
    queues a small-motor rumble with Pad_vib_set0(Time, Attr) from the record

    pSce   script task, Data at the opcode record
 */
ULONG Vib_set0(SCE_TASK* pSce);

/*
    queues a large-motor rumble with Pad_vib_set1(Time, Power, Attr); the power is record byte 1

    pSce   script task, Data at the opcode record
 */
ULONG Vib_set1(SCE_TASK* pSce);

/*
    queues a large-motor power ramp with Pad_vib_fade_set(Time, record byte 2, byte 3, Attr)

    pSce   script task, Data at the opcode record
 */
ULONG Vib_fade_set(SCE_TASK* pSce);

#endif      // SCE2_H
