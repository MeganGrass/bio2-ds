/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\ESP_R.H
 */

#ifndef ESP_R_H
#define ESP_R_H

#include "DEF\TYPES.H"

struct tagATTACK_WORK
{
    SHORT Off_x;    // local X of the box's near edge (Attack_r_ck1; the box turns with Cdir_y)
    SHORT Off_z;    // negated local Z of the box centre
    SHORT R_x;      // a quarter of the box length along local X, from Off_x
    SHORT Half_R_z; // a quarter of the box half width along local Z
};

// dispatch through the routine table: Esp_tblj[idx]()
#define ESP_TBLJ_CALL(idx) (((VOID (*)(VOID))Esp_tblj[(idx)])())

// ground height cached in the 4-byte word at ESP_WORK+0x14
#define ESP_GROUND_Y(p) (*(LONG*)&(p)->Free4)

extern const ATTACK_WORK Esp_aw_0e;    // Esp_0e attack box
extern const ATTACK_WORK Esp_aw_0f;    // Esp_0f attack box
extern const ATTACK_WORK Esp_aw_18;    // Esp_18 attack box
extern const ATTACK_WORK Esp_aw_28;    // Esp_28 attack box
extern const ATTACK_WORK Esp_aw_2f[2]; // Esp_2f attack boxes, copied to the stack since Pos_em_at_ck changes R_x/Half_R_z; only [0] is used
extern const ATTACK_WORK Esp_aw_30[2]; // Esp_30/Esp_31 attack boxes
extern const ATTACK_WORK Esp_aw_46;    // Esp_46 attack box

extern ULONG Oba_ck_em_at(SVECTOR* pPos, LONG R, LONG H);
extern ULONG Flg_ck(ULONG* p, ULONG x);

extern VOID Pad_vib_set0(LONG Time, LONG Attr);
extern VOID Pad_vib_fade_set(LONG Time, LONG Pow_st, LONG Pow_ed, LONG Attr);

/*
    no-op
 */
VOID Esp_00(VOID);

/*
    starts a move step: Be_flg = Free3, Tpage |= Free4, animation frame
    Free0, then adds Free2 to Mov_cnt and loads that move entry over the
    slot's first 24 bytes
 */
VOID Esp_01(VOID);

/*
    as Esp_01, with the animation frame picked at random from Free0 to
    Free0 + Free5
 */
VOID Esp_02(VOID);

/*
    counts Free1 down; on a frame where it is already 0, adds Free2 to
    Mov_cnt and loads that move entry
 */
VOID Esp_03(VOID);

/*
    counts Free1 down; on a frame where it is already 0, runs Esp_01
 */
VOID Esp_04(VOID);

/*
    under water: spawns effect 0x1A, clears the slot and, for Id 0x1D, runs
    routine Free0. otherwise runs Free0 when below the ground; with
    Ground_in_flg set runs Free0 if the ground height differs from the cached
    one, else Free1; with neither, caches the ground height
 */
VOID Esp_05(VOID);

/*
    counts Free0 down; once it is 0, kills the effect
 */
VOID Esp_06(VOID);

/*
    adds Free1 to Type and plays a sound at the effect: 0x31F0001 when Padd0
    is not 0, else sound Free5 with Game.Plight_flg set; then runs Esp_01
 */
VOID Esp_07(VOID);

/*
    Esp_01, then random Transx and animation frame offsets, Hot_* moved by
    the signed Free0..Free2, and Cdir_x/y set from Free3/Free4 plus a random
    amount
 */
VOID Esp_08(VOID);

/*
    Transx += 0x100, then runs Esp_14
 */
VOID Esp_09(VOID);

/*
    sets Be_flg 0x8003 and animation frame Free3; unless Type is 6, sets a
    random Speed_z and lowers Speed_y by a random amount
 */
VOID Esp_0a(VOID);

/*
    Esp_01, then scales Add_x/y/z and Speed_x/y/z by Mag / 3000
 */
VOID Esp_0b(VOID);

/*
    spawns a copy of the effect on each call while the animation frame is
    Free0. with Free2 != 0 each copy first counts Padd0 up, none are spawned
    once it reaches 10 and copies past 5 get 80% of Mag; also, past frame
    0x12 Add_y is cleared and Mag shrinks every call, and past frame 0x14
    Speed_y is cleared
 */
VOID Esp_0c(VOID);

/*
    sets Be_flg to 0xA003, Routine0 = 0
 */
VOID Esp_0d(VOID);

/*
    state machine on Free0 (advanced each call): state 0 plays a sound, runs
    Pos_em_at_ck on all enemies with the box placed at the one in
    PL_Hit_em(&G.Player) (not null-checked), spawns a line of sparks toward
    it and starts a screen fade; states 1..5 step the fade brightness (off at
    3, restarted at 4); state 6 ends the fade and kills the effect
 */
VOID Esp_0e(VOID);

/*
    under water: adds 500 to Pos_y, spawns effect 0x1A type 5 and runs
    routine Free0 + Padd0. otherwise counts Free2 down, caches the ground
    height - 10 and hit tests enemies; on a hit or Free2 == 0 sets Be_flg
    bit 7, stores G.Wep_hit_pos and runs Free0 + Padd0; else, with
    Ground_in_flg set, moves back and runs Free1 + Padd0
 */
VOID Esp_0f(VOID);

/*
    caches the ground height under the effect, then sets Routine0 = Free2 and
    Routine1 = 5
 */
VOID Esp_10(VOID);

/*
    sets Padd0 = player Type - 9, routines 0x16 / 0x0F, Be_flg 0xB403, Tpage
    bit 5, animation frame 0x12 and Free2 (10..12 when the player's
    Type & 0x1F is 9, else 15), then runs Esp_0f
 */
VOID Esp_11(VOID);

/*
    Transx += 0x100
 */
VOID Esp_12(VOID);

/*
    while Padd2 != 0 counts Free5 up and runs Esp_28 once it passes 0xF with
    Transx > 0x1000. then by Padd0: 0 clears Routine0 and Be_flg; 1 shrinks
    and 2 grows Transx/Transy for Padd1 frames; 3 waits Padd1 frames. when
    Padd1 runs out the state drops by one
 */
VOID Esp_13(VOID);

/*
    ground probe; when Ground_in_flg is set, clears Routine0 and Be_flg
 */
VOID Esp_14(VOID);

/*
    counts Free0 down; on even counts spawns effect 3 type 9 at Pos with
    Mag + 0xB00 (skipped while the Pos components sum to 0)
 */
VOID Esp_15(VOID);

/*
    spawns effect 3 type 0x0B at Pos with 150% of Mag
 */
VOID Esp_16(VOID);

/*
    spawns effect 3 type 0x0A at Pos with Mag 0x1800
 */
VOID Esp_17(VOID);

/*
    clears Routine0 and Be_flg beyond +-32000 in x or z (and carries on).
    hit tests enemies at Pos and then at ground height (caching ground - 10),
    running routine Free0 on a hit (only the first test stores
    G.Wep_hit_pos); otherwise, with Ground_in_flg set, moves back and runs
    Free1
 */
VOID Esp_18(VOID);

/*
    clears Routine0 and Be_flg when the effect is under water
 */
VOID Esp_19(VOID);

/*
    Transx += Free3, Transy += Free4
 */
VOID Esp_1a(VOID);

/*
    sets Be_flg 0xB003, Tpage bit 5, a random animation frame 0..2, the cached
    ground height, routines 0x3A / 0x1C, Padd0 = 2 and Padd1 = 8..10
 */
VOID Esp_1b(VOID);

/*
    clears Routine0 and Be_flg under water (and carries on), stops a negative
    Speed_x, then probes the ground from 900 above: runs routine Free0 when
    below it. otherwise, with Ground_in_flg set, runs Free0 if the ground
    height changed, else Free1, and then caches the height
 */
VOID Esp_1c(VOID);

/*
    stops Add_x/Speed_x once Speed_x < 1; while Speed_x > 0x3C spawns a trail
    effect when Free0 is a multiple of 15. counts Free0 up and runs routine
    Free1 when a ground probe from 100 above sets Ground_in_flg
 */
VOID Esp_1d(VOID);

/*
    Esp_02, then Padd0 = 2 with Padd1 2..9 when Type is 4, else Padd0 = 3
    with Padd1 700..950 in steps of 50
 */
VOID Esp_1e(VOID);

/*
    counts Padd1 up to 4; then spawns effect 0x0A (while Padd0 < 3, passing
    on Padd0 + 1; from Padd0 0 the child also gets Padd1 = 1), runs Esp_10
    and sets Routine1 0x35
 */
VOID Esp_1f(VOID);

/*
    Pos_pl_at_ck (radius 800, damage 20) on the player and sub-player. on a
    hit: for a player Id, vibrates (and poisons when Type & 8), else with
    Type & 8 sets bit 0 of G.SaveData.Dummy1[1]; then runs routine Free0.
    otherwise grows Transx (first 20 frames, counted in Padd0) and Transy
 */
VOID Esp_20(VOID);

/*
    while Free1 counts down, turns animation frame 0x12 into 0x0B with
    Be_flg 0x8000; at 0 sets Be_flg 0xB803 and Free1 = 60..89
 */
VOID Esp_21(VOID);

/*
    bounce cycle: Free3 is set once Speed_y < 1; then when Speed_y drops
    below Padd2, picks new random speeds, flips Padd1 (the x/z sign), sets
    the next Padd2 threshold and clears Free3
 */
VOID Esp_22(VOID);

/*
    kills the effect: clears Routine0 and Be_flg
 */
VOID Esp_23(VOID);

/*
    sets random Speed_x/y/z (x and z signed by Padd1, which is then negated),
    restores Pos from Old and sets Padd2 from the new Speed_y
 */
VOID Esp_24(VOID);

/*
    clears Routine0/1, Free0/1, Add_x/y and Speed_x/y, sets animation frame 6
    and masks Be_flg with 0xA001
 */
VOID Esp_25(VOID);

/*
    clears Add_x, Speed_x and Free1
 */
VOID Esp_26(VOID);

/*
    sets Routine0 0x54, Routine1 0 and spawns effect 0x14 at Pos
 */
VOID Esp_27(VOID);

/*
    enemy hit test at Pos_y - 100; runs Esp_32 on a hit
 */
VOID Esp_28(VOID);

/*
    spawns effect 9 with types Free0, Free0 + 1 and Free0 + 2 in random
    directions, then sets Routine0 0x2A
 */
VOID Esp_29(VOID);

/*
    spawns effect 9 with types Free0 + 3 and Free0 + 4 in random directions,
    then clears Routine0
 */
VOID Esp_2a(VOID);

/*
    clears Routine0/1, puts Pos_y on the cached ground height, sets animation
    frame 0x1E and clears Be_flg bit 1 (stops motion)
 */
VOID Esp_2b(VOID);

/*
    bounce: sets Free0 = 0x23, Speed_x to 60%, Speed_y to -40%, a random
    Speed_z, and plays sound Free3
 */
VOID Esp_2c(VOID);

/*
    mirrored bounce: sets Free1 = 0x23, negates Speed_x, sets a random
    Speed_z and plays sound Free3
 */
VOID Esp_2d(VOID);

/*
    clears Add_y, Free0 and Speed_y, sets routines 0x13 / 0x1D, Speed_x 0xB4,
    random Add_x (-20..-10) and Padd1 (0x26..0x2D), clears Free3 bit 0
 */
VOID Esp_2e(VOID);

/*
    explosion stepped by Free3: state 0 plays a sound (hit testing enemies
    twice when Type is 0x0C) and spawns three effects; states 1..3 only
    advance; state 4 spawns a last effect and kills the slot. Free2 0xFF
    moves Pos_y up in states 0 and 4
 */
VOID Esp_2f(VOID);

/*
    explosion: state 0 moves the slot's t[] to Pos, plays a sound, hit tests
    enemies twice at that same point and spawns effects and three random
    sparks, then writes the saved translation back; the next state kills the
    slot. Be_flg is set to 0x8000
    just before its bit 7 is tested, so the second hit box branch never runs,
    and the saved translation is returned with 3600 added to y
 */
VOID Esp_30(VOID);

/*
    five-step burst on Free3: state 0 plays a sound, hit tests enemies at two
    heights, sets Speed_y 240 (with Add_x -23 unless Free2 is 0xFF) and
    spawns three effects; states 1..3 spawn one each; state 4 spawns one and
    kills the slot. Free2 0xFF also moves Pos_y up in each state. the Be_flg
    bit 7 branch (second hit box) never runs
 */
VOID Esp_31(VOID);

/*
    sets Free0 = 0x40, clears Add_x / Free1 / Speed_x and Free3 bit 1
    (run by Esp_28 on a hit)
 */
VOID Esp_32(VOID);

/*
    plays a sound, spawns one effect, then clears Add_x/y, Speed_x/y,
    Routine0/1 and Free0/1
 */
VOID Esp_33(VOID);

/*
    plays a sound, sets animation frame 0x0D with Anm_time 2, spawns one
    effect, clears motion and routines and sets Be_flg 0xB001
 */
VOID Esp_34(VOID);

/*
    under water runs routine Free0. otherwise a Pos_pl_at_ck hit (radius 500,
    damage 5) plays a sound and vibrates for a player Id, without dispatching;
    with no hit, runs Free0 when below the ground, else, with Ground_in_flg
    set, runs Free0 if the ground height changed, else Free1, and caches the
    height
 */
VOID Esp_35(VOID);

/*
    runs Esp_10, then sets Routine1 0x38 and Cdir_y = Free3
 */
VOID Esp_36(VOID);

/*
    shrinks Transx and grows Transy: by 1/20 and 9% for the first 20 frames
    (counted in Padd0), then by 1/200 and 1/100
 */
VOID Esp_37(VOID);

/*
    on a Pos_pl_at_ck hit (radius 600, damage 20): for a player Id vibrates
    (and poisons when Type & 8), else with Type & 8 sets bit 0 of
    G.SaveData.Dummy1[1]; then runs routine Free0. otherwise spawns effect 3
    type 0x0F and runs Free0 under water or when a point 700 lower is below
    the ground; else, with Ground_in_flg set, runs Free0 if the ground height
    changed, else Free1, and caches the height
 */
VOID Esp_38(VOID);

/*
    stops vertical motion below water (clamping Pos_y to it) or below ground.
    while Transy > 0x1000: routines 0 / 0x39, Transx grows by a tenth and
    Transy loses 30%; else resets Transx/Transy, grows Mag by 30% and runs
    Esp_34
 */
VOID Esp_39(VOID);

/*
    by Padd0: 0 clears Routine0 and Be_flg; 1 shrinks Transx/Transy for Padd1
    frames, then state 0; 2 grows them for Padd1 frames, then state 1 with
    Padd1 2..3
 */
VOID Esp_3a(VOID);

/*
    Esp_02, then Padd0 = 2 and Padd1 = 10..13
 */
VOID Esp_3b(VOID);

/*
    Mag += 0x87
 */
VOID Esp_3c(VOID);

/*
    after animation frame 5, a Pos_pl_at_ck hit (radius 500, damage 5) plays a
    sound, spawns one effect and vibrates for a player Id
 */
VOID Esp_3d(VOID);

/*
    sets Game.Plight_flg, spawns up to 19 sparks stepping Hot_y by 0x1B0 with
    random Cdir_y/z, then kills the effect
 */
VOID Esp_3e(VOID);

/*
    ground probe with attribute 0x80; clears Be_flg bit 13 when
    Ground_in_flg is set
 */
VOID Esp_3f(VOID);

/*
    clears Add_y, Free0, Speed_y, Routine1 and Free3 bit 0 and puts Pos_y on
    the cached ground height
 */
VOID Esp_40(VOID);

/*
    at animation frame Free0 switches to frame Free2, clears Be_flg 0x2003
    and waits Free1 = 50..99 frames; when the wait ends sets those bits again
    with Transx = Transy = Mag minus 0..90
 */
VOID Esp_41(VOID);

/*
    runs routine Free0 once Pos_y exceeds G.Player.Pos_y + Atd[0].Ofs_y -
    1000 (lower than the point 1000 above that collision centre); else grows
    Transx (first 20 frames, counted in Padd0) and Transy
 */
VOID Esp_42(VOID);

/*
    once Pos_y is less than the Water_ck result (above the surface), kills the
    effect and spawns effect 0x0F type 1 with 140% of Mag and Free0 = 3. the
    result is not checked for 0 (no water), so then any negative Pos_y passes
 */
VOID Esp_43(VOID);

/*
    wraps animation frame 10 to 6. an Oba_ck_em_at hit (vibrating when it is
    the player) stops the effect on frame 0x0B and spawns two sparks;
    otherwise grows Transy, stops on frame 0x0B under water, and stops on
    frame 8 at ground level when below the ground
 */
VOID Esp_44(VOID);

/*
    for 0x5A frames (Free1) spawns three effect 0x26 sparks per frame in
    random directions, shrinking Mag from count 0x40 on, then kills the
    effect; Free0 is the init flag
 */
VOID Esp_45(VOID);

/*
    counts Free0 down (Add_y = -10 at 0). until Free1 is set, tests water,
    enemies and ground (water contact spawns effect 3 type 0x0F; water and
    Ground_in_flg also shrink Mag), and on contact switches to frame 0x0C,
    clears Add_x/y and Speed_x, sets Speed_y 0x14, Free0 = 6 and Free1 = 1;
    afterwards spawns effect 4 type 0x0C at Free0 == 3 plus a second effect
    that depends on a local never set on that path. the water test passes
    Pos_x as z
 */
VOID Esp_46(VOID);

/*
    Esp_01, then in one call spawns effects at every 4th step of a counter,
    runs each through that many Esp_pos updates, and stops when one ends up
    below the water (or, without water, the ground) or the pool is full;
    then sets itself to Routine0 0x55
 */
VOID Esp_47(VOID);

/*
    Esp_01, then random Transx, animation frame (+0/1) and Cdir_x/y, with
    Free0 = 4
 */
VOID Esp_48(VOID);

/*
    when the animation reaches Free0: Add_y -1, Add_x -3, halves Speed_x
    and clears Routine0
 */
VOID Esp_49(VOID);

/*
    spawns ten effect 0x1A sparks (type from Type & 0xF8) in random
    directions, then kills the effect
 */
VOID Esp_4a(VOID);

/*
    emits a type 1 copy of the effect (child Be_flg 0xB803) when Free3 % 5 is
    0, then counts Free3 up. with Common_flg bit 0x76 set, also counts Free4
    up and kills the effect at 0x5B, and Transx shrinks to 80% at each emit
    and is passed to the copy; without it, sets Be_flg 0x8000
 */
VOID Esp_4b(VOID);

/*
    a Pos_pl_at_ck hit (radius 300, damage 5) poisons and vibrates for a
    player Id, else sets bit 0 of G.SaveData.Dummy1[1]; then spawns one effect
 */
VOID Esp_4c(VOID);

/*
    spawns three pairs of effect 0x1A sparks (60%, 80% and 100% of Mag plus
    random), adding Mag / 15 to the spawn y between pairs, then kills the
    effect
 */
VOID Esp_4d(VOID);

/*
    Esp_02, then scales Add_x/y/z and Speed_x/y/z by Mag / 3000
 */
VOID Esp_4e(VOID);

/*
    with Padd0 3 only shrinks Transx and Transy. otherwise grows Transx by 3%
    and runs Pos_pl_at_ck at Old (radius 600, damage 5); on a hit kills the
    effect and vibrates for a player Id, and when Padd0 is 0 also sets its bit
    7, plays a sound and spawns an effect on the target
 */
VOID Esp_4f(VOID);

/*
    sets animation frame 10, Transx/Transy 0x1000, stops motion and clears
    Routine1, then acts on Padd0 & 0x7F. 0..2 set Padd0 = 3: 0 clears Cdir_z,
    plays a sound and spawns an effect (the bit 7 test that would skip this
    follows the Padd0 store and never succeeds); 1 and 2 set Cdir to 0x400 or
    0xC00 / 0x800 / 0. other values do nothing more
 */
VOID Esp_50(VOID);

/*
    Esp_01, sets Cdir_y/z, then spawns two copies with Routine0 1, Padd0 1
    and 2 and fixed Cdir values
 */
VOID Esp_51(VOID);

/*
    five-frame burst on Free0 (0..4): spawns effect 0x1A sparks of types
    based on Type & 0xF8 while Hot_y steps up (states 0..2) and back down
    (3..4); state 4 kills the effect
 */
VOID Esp_52(VOID);

/*
    spawns effect 0x1A type 5 when under water, then kills the effect
 */
VOID Esp_53(VOID);

/*
    kills the effect, then spawns effect 0x14 at Pos
 */
VOID Esp_54(VOID);

/*
    spawns effect 0x1C type 2 at Hot_* when Free3 & 3 is 0, then counts Free3
    up
 */
VOID Esp_55(VOID);

/*
    counts Free0 up, spawning effect 2 type 6 in random directions: one at 0,
    two at 1 and 3, one at 6, which also kills the effect
 */
VOID Esp_56(VOID);

/*
    landing: when under water or below the ground, sets animation frame 8,
    clears the routines, Speed_y and Add_y and puts Pos_y on that surface
 */
VOID Esp_57(VOID);

/*
    empty
 */
VOID Esp_58(VOID);

/*
    empty
 */
VOID Esp_59(VOID);

/*
    empty
 */
VOID Esp_5a(VOID);

/*
    empty
 */
VOID Esp_5b(VOID);

/*
    empty
 */
VOID Esp_5c(VOID);

/*
    empty
 */
VOID Esp_5d(VOID);

/*
    empty
 */
VOID Esp_5e(VOID);

/*
    empty
 */
VOID Esp_5f(VOID);

#endif // ESP_R_H
