/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\PL_WEP2.H
 */

#ifndef PL_WEP2_H
#define PL_WEP2_H

#include "DEF\TYPES.H"
#include "PLAYER.H"
#include "PL_WEP.H"

/*
    bow target table row: four candidate parts of an enemy, from which
    Bow_goto_parts_no picks the nearest. no use of the HitN_ren4 bytes
    found
 */
struct tagBOW_HIT_PARTS
{
    UCHAR Hit0_parts;   // candidate 0 part index
    UCHAR Hit0_ren4;    // no use found
    UCHAR Hit1_parts;   // candidate 1 part index
    UCHAR Hit1_ren4;    // no use found
    UCHAR Hit2_parts;   // candidate 2 part index
    UCHAR Hit2_ren4;    // no use found
    UCHAR Hit3_parts;   // candidate 3 part index
    UCHAR Hit3_ren4;    // no use found
};

// pl_mv05_t2_init and pl_mv05_t2_spr (declared in PL_WEP.H) are the per-weapon t2 routine tables used here

/*
    player weapon motion: set STAT_PL_BUSY and STAT_BG_HOLD and run
    pl_mv05_w_tbl for the weapon (Kan and Seq are replaced by the
    weapon's own motion tables). then, if Spd_x is 0 and Routine_2 is
    nonzero or Hokan_flg is 0, keep a foot planted with Foot_set_pl;
    the foot number is bit 7 of Pl_weapon_kyan[weapon - 1][Id & 1]
 */
VOID pl_mv05(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// t2 weapon init table: attack set-up per weapon

/*
    weapon 1 attack set-up: nothing
 */
VOID pl_w01_t2_init(ENEMY_WORK* pEm);

/*
    weapon 2 attack set-up: consume ammo with Tama_decrease_i
 */
VOID pl_w02_t2_init(ENEMY_WORK* pEm);

/*
    weapon 3 attack set-up: consume ammo with Tama_decrease_i
 */
VOID pl_w03_t2_init(ENEMY_WORK* pEm);

/*
    weapon 4 attack set-up: nothing (pl_mv05_w4_t2 consumes the ammo)
 */
VOID pl_w04_t2_init(ENEMY_WORK* pEm);

/*
    weapon 5 attack set-up: consume ammo with Tama_decrease_i
 */
VOID pl_w05_t2_init(ENEMY_WORK* pEm);

/*
    weapon 6 attack set-up: consume ammo with Tama_decrease_i
 */
VOID pl_w06_t2_init(ENEMY_WORK* pEm);

/*
    weapon 7 attack set-up: consume ammo with Tama_decrease_i
 */
VOID pl_w07_t2_init(ENEMY_WORK* pEm);

/*
    weapon 8 attack set-up: consume ammo with Tama_decrease_i
 */
VOID pl_w08_t2_init(ENEMY_WORK* pEm);

/*
    weapon 9 attack set-up: consume ammo with Tama_decrease_i
 */
VOID pl_w09_t2_init(ENEMY_WORK* pEm);

/*
    weapon 10 attack set-up: consume ammo with Tama_decrease_i
 */
VOID pl_w0a_t2_init(ENEMY_WORK* pEm);

/*
    weapon 11 attack set-up: consume ammo with Tama_decrease_i
 */
VOID pl_w0b_t2_init(ENEMY_WORK* pEm);

/*
    weapon 12 (bow) attack set-up: clear bit 0 of G.Room_player_flg,
    ready three arrows (pl_bow_init 0-2) and call Tama_decrease_i three
    times
 */
VOID pl_w0c_t2_init(ENEMY_WORK* pEm);

/*
    weapon 13 attack set-up: consume ammo with Tama_decrease_i
 */
VOID pl_w0d_t2_init(ENEMY_WORK* pEm);

/*
    weapon 14 attack set-up: nothing
 */
VOID pl_w0e_t2_init(ENEMY_WORK* pEm);

/*
    weapon 15 attack set-up: nothing
 */
VOID pl_w0f_t2_init(ENEMY_WORK* pEm);

/*
    weapon 16 attack set-up: nothing
 */
VOID pl_w10_t2_init(ENEMY_WORK* pEm);

/*
    weapon 17 attack set-up: consume ammo with Tama_decrease_i
 */
VOID pl_w11_t2_init(ENEMY_WORK* pEm);

/*
    weapon 18 attack set-up: nothing
 */
VOID pl_w12_t2_init(ENEMY_WORK* pEm);

// t2 weapon move table: attack per-frame routine per weapon.
// effects are placed relative to body part 11 unless noted

/*
    weapon 1: when the sequence word has bit 0x100000, play sound
    0x1000001 combined with the word's 0xF0000 bits (the "frame sound")
 */
VOID pl_w01_t2_move(ENEMY_WORK* pEm);

/*
    weapon 2: spawn effects at Move_cnt 1 and 3
 */
VOID pl_w02_t2_move(ENEMY_WORK* pEm);

/*
    weapon 3: as weapon 2, with another offset at Move_cnt 3
 */
VOID pl_w03_t2_move(ENEMY_WORK* pEm);

/*
    weapon 4: spawn one effect set at Move_cnt 1, 4 and 7 and another
    at 3, 6 and 10
 */
VOID pl_w04_t2_move(ENEMY_WORK* pEm);

/*
    weapon 5: spawn effects at Move_cnt 1 and 4
 */
VOID pl_w05_t2_move(ENEMY_WORK* pEm);

/*
    weapon 6: spawn effects at Move_cnt 1 and 4; clear STAT_BG_HOLD on
    every call
 */
VOID pl_w06_t2_move(ENEMY_WORK* pEm);

/*
    weapon 7: spawn effects at Move_cnt 1, 26 and 27; frame sound
 */
VOID pl_w07_t2_move(ENEMY_WORK* pEm);

/*
    weapon 8: spawn effects at Move_cnt 1, 5 and 6; clear STAT_BG_HOLD
    on every call
 */
VOID pl_w08_t2_move(ENEMY_WORK* pEm);

/*
    weapon 9: at Move_cnt 1 spawn one effect plus five with their
    speeds overwritten (the x speed set depends on whether
    G.Player.Status_flg bit 15, aim up, is set); at 8, if out of ammo,
    return to state 1 and zero the speed; at 10 (9 for Move_no 12) call
    G_rot_st and vibrate; frame sound
 */
VOID pl_w09_t2_move(ENEMY_WORK* pEm);

/*
    weapon 10: spawn effects at Move_cnt 1; at 8, if out of ammo,
    return to state 1 and zero the speed; at 10 (9 for Move_no 12) call
    G_rot_st and vibrate; frame sound
 */
VOID pl_w0a_t2_move(ENEMY_WORK* pEm);

/*
    weapon 11: same steps as pl_w0a_t2_move
 */
VOID pl_w0b_t2_move(ENEMY_WORK* pEm);

/*
    weapon 12 (bow): frame sound only
 */
VOID pl_w0c_t2_move(ENEMY_WORK* pEm);

/*
    weapon 13: spawn effects at Move_cnt 2
 */
VOID pl_w0d_t2_move(ENEMY_WORK* pEm);

/*
    weapon 14: nothing
 */
VOID pl_w0e_t2_move(ENEMY_WORK* pEm);

/*
    weapon 15: effects and Pl_weapon_vib when Move_cnt % 3 == 1,
    another effect when Move_cnt % 6 == 1
 */
VOID pl_w0f_t2_move(ENEMY_WORK* pEm);

/*
    weapon 16: effect and Game.Plight_flg = 1 when Move_cnt % 3 == 1;
    sound and Pl_weapon_vib at Move_cnt 1, sound at 11
 */
VOID pl_w10_t2_move(ENEMY_WORK* pEm);

/*
    weapon 17: spawn effects at Move_cnt 1
 */
VOID pl_w11_t2_move(ENEMY_WORK* pEm);

/*
    weapon 18: effects and Pl_weapon_vib when Move_cnt % 3 == 1; when
    Move_cnt % 6 == 1 (tested twice) two more, the second with a
    random heading
 */
VOID pl_w12_t2_move(ENEMY_WORK* pEm);

// pl_mv05 weapon state sub-routines

/*
    state 3, lowering the weapon: play motion 9 through Joint_move with
    flags 0x10100 (nonzero high half: sequence read backwards), allow
    turning and splash in water; at the end clear the routine bytes,
    the neck flags set on raising and STAT_BG_HOLD
 */
VOID pl_mv05_w1_t3(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG Key);

/*
    state 4, reload: play motion 16, return to state 1 at its end.
    sequence word bits: 0x100000 frame sound; 0x200000, if Status_flg
    bit 0 is set, drop the magazine (weapon 13: an effect instead) and
    clear the bit; 0x400000 Tama_reload and set the bit
 */
VOID pl_mv05_w1_t4(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG Key);

/*
    state 5, change target: pick one with pl_mv05_sub and turn toward
    it until Goto00_ck reports it faced or Timer3 (12) runs out, then
    return to state 1 (at once if there is none)
 */
VOID pl_mv05_w1_t5(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG Key);

/*
    cycle pEm->pEnemy_ptr: scan the enemies in slot order from after the
    current target, keeping those alive, within Goto00_ck's 0x400 of the
    facing, in line of sight (the target's part pEm->Neck_no is used)
    and without Type bits 0xC000. takes the last one found; when that is
    the current target (scanned last), takes the one found before it,
    if any. stores pEm if none
 */
VOID pl_mv05_sub(ENEMY_WORK* pEm);

// bow subsystem

/*
    ready an arrow (two parts) on body part 11, No 1 / 2 offsetting it
    by +100 / -100 in z: use the first of the six slots marked free and
    return 1; if none, reuse the next of the first three slots in turn
    and return 0
 */
UCHAR pl_bow_init(ENEMY_WORK* pEm, ULONG No);

/*
    mark all six arrow slots free, hide them, put them back on body
    part 11 and clear part 11's Timer0 (the slot index). returns 0
 */
UCHAR pl_bow_clr(ENEMY_WORK* pEm);

/*
    return the enemy nearest to pV (ground distance below Lim) among
    those alive, without Type bits 0xE000, whose direction from pV is
    within Dir of Cdir_y; G.pEm if none
 */
ENEMY_WORK* Bow_Lim_dir_ck(VECTOR* pV, SHORT Cdir_y, ULONG Lim, SHORT Dir);

/*
    one frame of each of the six arrow slots (two parts each): launch,
    homing flight with enemy hit and water splashes, wobble after
    hitting scenery, removal, and sticking in the enemy hit. a launch
    that is already on the ground returns at once, skipping the later
    slots. Rnd() is read as a full word through Rnd_s32() in the water
    and stuck-arrow effects, whose nonzero headings are written as
    (SHORT)((USHORT)x +/- 0x800)
 */
VOID pl_bow(ENEMY_WORK* pEm);

// 3D aiming helpers

/*
    if Tdir is within Add_dir of Pdir, store Tdir through pDir and
    return 0; else store Pdir moved one Add_dir step toward it and
    return 1
 */
LONG Goto_pro(LONG Tdir, LONG Pdir, LONG Add_dir, SHORT* pDir);

/*
    convert the offset pTs into rotation angles: pRot->vy = heading,
    pRot->vz = elevation minus 0x400 (12-bit), pRot->vx = 0
 */
VOID Bow_3D(SVECTOR* pTs, SVECTOR* pRot);

/*
    return the 12-bit angle of (Vx, Vz): 0 along +x, 0x400 along -z.
    for Vx == 0 returns 0xC00 if Vz > 0, else 0x400
 */
SHORT Rot_3D(LONG Vx, LONG Vz);

/*
    test attack box pAtw at pP, heading Cdir_y, against the enemies
    from G.pEnemy[2]. W_no: bits 0-15 weapon number, 28-31 damage
    level. Damage_no is level * 3 plus a height part: 1, or with
    0x20000 0-2 by hit height; 0x40000 forces the height part to 0 for
    an enemy on G.pEm's floor. normally damages the first enemy hit;
    with 0x10000 damages every one hit (ignoring 0x40000). returns the
    enemy damaged (the last, with 0x10000) or 0. pAtw stays widened by
    the Eff_at_r of each enemy hit
 */
ULONG Pos_em_at_ck(VECTOR* pP, SHORT Cdir_y, ATTACK_WORK* pAtw, ULONG W_no);

/*
    test the player (and the sub-player with STAT_SUB_PLAYER) against
    point pP, ground range Len and the target's height band, and set the
    damage routine on a hit. the player takes Down_life through
    Pl_life_down; the sub-player loses it from Life and from
    G.SaveData.Dummy[0]. a death sets routine 3. returns the last one
    hit or 0
 */
ULONG Pos_pl_at_ck(VECTOR* pP, ULONG Len, LONG Down_life);

/*
    of the four parts listed in pBow_t[pTa->Id - 0x10], find the one
    nearest pM (|dy| + ground distance). returns the part index with
    the candidate number in bits 16 and up; 0 for Id below 0x10
 */
ULONG Bow_goto_parts_no(ENEMY_WORK* pTa, MATRIX* pM, BOW_HIT_PARTS* pBow_t);

// Dispatch function type for the pl_mv05 tables (ENEMY_WORK from TYPES.H)
typedef VOID (*PL_MV05_FN)(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG Key);

// pl_mv05 dispatch tables
extern PL_MV05_FN pl_mv05_w_tbl[20];   // index (Type & 0xFFF) - 1
extern PL_MV05_FN pl_mv05_w2_tbl[];    // index Routine_2
extern PL_MV05_FN pl_mv05_w3_tbl[];    // index Routine_2
extern PL_MV05_FN pl_mv05_w0_tbl[7];   // index Routine_2
extern PL_MV05_FN pl_mv05_w1_tbl[6];   // index Routine_2
extern PL_MV05_FN pl_mv05_w4_tbl[];    // index Routine_2
extern PL_MV05_FN pl_mv05_w5_tbl[];    // index Routine_2

// pl_mv05 weapon-mode dispatchers

/*
    run pl_mv05_w2_tbl[Routine_2] (weapons 15 and 16)
 */
VOID pl_mv05_w2(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG Key);

/*
    aiming state of the w2, w3 and w5 tables: play the idle motion of
    the aim angle, follow up/down (not weapons 14 and 18) and turning.
    releasing aim goes to state 3, L1 to state 5 (not with Weapon_mugen
    bit 0 or both SYS_ALT_DATA_SET and SYS_ALT_DEATH_FX), fire with
    ammo to state 2; a fire trigger without ammo goes to reload state 4
    or plays the 0x1010001 sound
 */
VOID pl_mv05_w2_t1(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG Key);

/*
    continuous-fire state (weapons 15 and 16): sub-states 0 and 1 set up
    and fall into 2, which each frame consumes ammo (weapon 15 calls
    only when Move_cnt % 3 == 0), runs Weapon_at_ck and the t2 routine,
    and follows the aim angle. in sub-state 2, releasing the fire key
    or running out of ammo goes to sub-states 3-5 and releasing aim
    goes to state 3. sub-states 3-5 play the ending motion (fire can
    resume or reload) and return to state 1
 */
VOID pl_mv05_w2_t2(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG Key);

/*
    reload state of the w2 table: play motion 19 and return to state 1.
    sequence word bits: 0x100000 frame sound; 0x200000, if Status_flg
    bit 0 is set, Mag_set and clear the bit; 0x400000 Tama_reload and
    set the bit
 */
VOID pl_mv05_w2_t4(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG Key);

/*
    run pl_mv05_w3_tbl[Routine_2] (weapon 14)
 */
VOID pl_mv05_w3(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG Key);

/*
    weapon 14 firing state: look for a target with Weapon_at_ck (no
    damage) at aim angle index 2, then 1, and keep it in Sce_free2.
    with a target, at Move_cnt 4 switch to motion 11, consume ammo again
    and vibrate; spawn the shot effects and handle turning, water and
    the return to state 1
 */
VOID pl_mv05_w3_t2(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG Key);

/*
    run pl_mv05_w4_tbl[Routine_2] (weapon 4)
 */
VOID pl_mv05_w4(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG Key);

/*
    weapon 4 firing state: fire a shot at Move_cnt 0, 3 and 6 (the
    later ones need the fire key and ammo, else skip to frame 10; with
    Common_flg bit 0x7E set, frame 3 always skips to 10). run
    Weapon_at_ck every frame, the t2 routine, turning and water, and
    return to state 1 at the motion's end or on aim release after the
    Pl_weapon_kyan[][2] frame (that release frame skips the motion,
    water and t2 routine)
 */
VOID pl_mv05_w4_t2(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG Key);

/*
    run pl_mv05_w5_tbl[Routine_2] (weapon 18)
 */
VOID pl_mv05_w5(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG Key);

/*
    weapon 18 firing state, at the level aim table: spin up (motion
    10), fire each frame (motion 11) with Weapon_at_ck and the t2
    routine, then wind down (motion 13), from where fire can resume or
    reload; releasing aim while firing goes to state 3. no ammo is
    consumed or checked while firing
 */
VOID pl_mv05_w5_t2(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG Key);

// Globals defined in PL_WEP.C
extern ATTACK_WORK3 Pl_w011[5];                // weapon 1 attack-work table, Pl_weapon_tbl column 1
extern ATTACK_SEQ Pl_w01_s1[7];                // weapon 1 attack sequence, column 1
extern ATTACK_SEQ Pl_w01_s0[7];                // weapon 1 attack sequence, column 2 (with Pl_w010)
extern ATTACK_WORK3 Pl_w012[5];                // weapon 1 attack-work table, Pl_weapon_tbl column 0
extern ATTACK_SEQ Pl_w01_s2[7];                // weapon 1 attack sequence, column 0
extern BOW_HIT_PARTS Pl_bow_hit_parts[48];     // bow target parts, by enemy Id - 0x10
extern UCHAR Pl_weapon_kyan[19][3];            // row weapon - 1. [0]/[1] low 7 bits: Move_cnt after which
                                               // raising can be cut to aim down/up; [Id & 1] bit 7: pl_mv05
                                               // foot number; [2] low 7 bits: Move_cnt after which releasing
                                               // aim ends an attack
extern UCHAR Gun_jtg_bit[5];                   // Pl_weapon_tbl column by aim-angle index (1, 2, 4 give 0, 1, 2)
extern SHORT Bow_Room509[4];                   // Hani_ck box: while Stage_no/Room_no word is 0x90004, a wobbling arrow outside it
                                               // has 180 subtracted from its y each frame
#endif // PL_WEP2_H
