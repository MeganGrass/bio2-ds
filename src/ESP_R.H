/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\ESP_R.H
 */

#ifndef ESP_R_H
#define ESP_R_H

#include "TYPES.H"

#include "PL_WEP.H"

#define EspTable(idx) (Esp_tblj[(idx)]())  // calls routine idx of Esp_tblj

#ifdef LOCALE_JA_JP
#define ESP_3E_SPARKS 31  // sparks Esp_3e spawns
#else
#define ESP_3E_SPARKS 19  // sparks Esp_3e spawns
#endif

#define ESP_GROUND_Y(p) (*(LONG*)&(p)->Free4)  // cached ground height, stored over Free4 and Free5

typedef struct
{
    ATTACK_WORK Tbl[2]; // both boxes, copied as one 16-byte block
} ATTACK_WORK_PAIR;

/*
    no-op
 */
VOID Esp_00(VOID);

/*
    start a move step: Be_flg = Free3, Tpage |= Free4, animation frame
    Free0, then Mov_cnt += Free2 and the move entry replaces the slot's
    first 24 bytes
 */
VOID Esp_01(VOID);

/*
    as Esp_01, with the animation frame random in Free0..Free0 + Free5
 */
VOID Esp_02(VOID);

/*
    count Free1 down; once it is 0, Mov_cnt += Free2 and load that move
    entry
 */
VOID Esp_03(VOID);

/*
    count Free1 down; once it is 0, run Esp_01
 */
VOID Esp_04(VOID);

/*
    under water: spawn effect 0x1A, kill the slot and, for ESP_ID_SPIT, run
    routine Free0
    otherwise run Free0 when below the ground; with Ground_in_flg set run
    Free0 if the ground height differs from the cached one, else Free1; with
    neither, cache the ground height
 */
VOID Esp_05(VOID);

/*
    count Free0 down; once it is 0, kill the effect
 */
VOID Esp_06(VOID);

/*
    Type += Free1, then play a sound at the effect (Padd0 != 0: enemy bank
    sound 0x1F; else sound Free5 and Game.Plight_flg = 1) and run Esp_01
 */
VOID Esp_07(VOID);

/*
    Esp_01, then random Transx and animation frame offsets, Hot_* moved by
    the signed Free0..Free2 and Cdir_x/y = Free3/Free4 plus a random amount
 */
VOID Esp_08(VOID);

/*
    Transx += 0x100, then run Esp_14
 */
VOID Esp_09(VOID);

/*
    set Be_flg ESP_BE_ACTIVE | ESP_BE_RUN and animation frame Free3; unless
    Type is ESP_TYPE(6, 0), set a random Speed_z and lower Speed_y by a
    random amount
 */
VOID Esp_0a(VOID);

/*
    Esp_01, then scale Add_x/y/z and Speed_x/y/z by Mag / 3000
 */
VOID Esp_0b(VOID);

/*
    spawn a copy of the effect while the animation frame is Free0
    Free2 = ESP_COPY_ONCE: on every such call
    otherwise: at most 10 copies, counted in Padd0, those past 5 with 80% of
    Mag; past frame 0x12 Add_y is cleared and Mag shrinks every call, past
    0x14 Speed_y is cleared
 */
VOID Esp_0c(VOID);

/*
    set Be_flg to ESP_BE_SPAWN and Routine0 to ESP_RTN_NONE
 */
VOID Esp_0d(VOID);

/*
    flash state machine on Free0 (ESP_FLASH_*), advanced each call
    ESP_FLASH_START: load Be_flg from Free3, play a sound, hit test enemies
    at the position of PL_Hit_em(&G.Player) (not null-checked), spawn a line
    of sparks toward it and start a screen fade
    next states: step the fade brightness, off at ESP_FLASH_OFF, on again at
    ESP_FLASH_RESTART
    ESP_FLASH_END: fade off, kill the effect
 */
VOID Esp_0e(VOID);

/*
    under water: Pos_y += 500, spawn effect 0x1A type 5 and run routine
    Free0 + Padd0
    otherwise count Free2 down, cache the ground height - 10 and hit test
    enemies 1000 above and 1000 below; on a hit or Free2 == 0 set
    ESP_BE_HIT, store G.Wep_hit_pos and run Free0 + Padd0; else, with
    Ground_in_flg set, move back and run Free1 + Padd0
 */
VOID Esp_0f(VOID);

/*
    cache the ground height under the effect, then Routine0 = Free2 and
    Routine1 = ESP_RTN_05
 */
VOID Esp_10(VOID);

/*
    set Padd0 = player Type - 9, routines ESP_RTN_16 / 0F, Be_flg
    ESP_BE_SPAWN | SEMI | LOCAL, Tpage bit 5, animation frame 0x12 and Free2
    (10..12 when the player's Type & 0x1F is 9, else 15), then run Esp_0f
 */
VOID Esp_11(VOID);

/*
    Transx += 0x100
 */
VOID Esp_12(VOID);

/*
    while Padd2 != 0 count Free5 up and run Esp_28 once it passes 0xF with
    Transx > ONE
    then by Padd0: 0 clears Routine0 and Be_flg; 1 shrinks and 2 grows
    Transx/Transy for Padd1 frames; 3 waits Padd1 frames; when Padd1 runs
    out the state drops by one
 */
VOID Esp_13(VOID);

/*
    ground probe; when Ground_in_flg is set, clear Routine0 and Be_flg
 */
VOID Esp_14(VOID);

/*
    count Free0 down; on even counts spawn effect 3 type 9 at Pos with Mag +
    0xB00 (skipped while the Pos components sum to 0)
 */
VOID Esp_15(VOID);

/*
    spawn effect 3 type 0x0B at Pos with 150% of Mag
 */
VOID Esp_16(VOID);

/*
    spawn effect 3 type 0x0A at Pos with Mag 0x1800
 */
VOID Esp_17(VOID);

/*
    clear Routine0 and Be_flg beyond +-32000 in x or z (the routine carries
    on)
    hit test enemies at Pos, then at ground height (caching ground - 10),
    running routine Free0 on a hit (only the first test stores
    G.Wep_hit_pos); otherwise, with Ground_in_flg set, move back and run
    Free1
 */
VOID Esp_18(VOID);

/*
    clear Routine0 and Be_flg when the effect is under water
 */
VOID Esp_19(VOID);

/*
    Transx += Free3, Transy += Free4
 */
VOID Esp_1a(VOID);

/*
    set Be_flg ESP_BE_SPAWN | ESP_BE_SEMI, Tpage bit 5, a random animation
    frame 0..2, the cached ground height, routines ESP_RTN_3A / 1C, Padd0 =
    2 and Padd1 = 8..10
 */
VOID Esp_1b(VOID);

/*
    under water clear Routine0 and Be_flg (the routine carries on); stop a
    negative Speed_x; probe the ground from 900 above and run routine Free0
    when below it
    otherwise, with Ground_in_flg set, run Free0 if the ground height
    changed, else Free1; then cache the height
 */
VOID Esp_1c(VOID);

/*
    stop Add_x/Speed_x once Speed_x < 1; while Speed_x > 0x3C spawn a trail
    effect when Free0 is a multiple of 15
    count Free0 up and run routine Free1 when a ground probe from 100 above
    sets Ground_in_flg
 */
VOID Esp_1d(VOID);

/*
    Esp_02, then Padd0 = 2 with Padd1 2..9 when Type is ESP_TYPE(4, 0), else
    Padd0 = 3 with Padd1 700..950 in steps of 50
 */
VOID Esp_1e(VOID);

/*
    count Padd1 up to 4; then spawn effect 0x0A (while Padd0 < 3, passing on
    Padd0 + 1; from Padd0 0 the child also gets Padd1 = 1), run Esp_10 and
    set Routine1 ESP_RTN_35
 */
VOID Esp_1f(VOID);

/*
    Pos_pl_at_ck (radius 800, damage 20) on the player and sub-player
    on a hit: for a player Id, vibrate (and poison when Type &
    ESP_TYPE_POISON), else with Type & ESP_TYPE_POISON set bit 0 of
    G.SaveData.Spl_poison; then run routine Free0
    otherwise grow Transx (first 20 frames, counted in Padd0) and Transy
 */
VOID Esp_20(VOID);

/*
    while Free1 counts down, turn animation frame 0x12 into 0x0B with Be_flg
    ESP_BE_ACTIVE; at 0 set Be_flg ESP_BE_SPAWN | SEMI | FOLLOW and Free1 =
    60..89
 */
VOID Esp_21(VOID);

/*
    bounce cycle: Free3 becomes ESP_BOUNCE_ARMED once Speed_y < 1; then when
    Speed_y drops below Padd2, pick new random speeds, flip Padd1 (the x/z
    sign), set the next Padd2 threshold and return Free3 to ESP_BOUNCE_WAIT
 */
VOID Esp_22(VOID);

/*
    kill the effect: clear Routine0 and Be_flg
 */
VOID Esp_23(VOID);

/*
    set random Speed_x/y/z (x and z signed by Padd1, which is then negated),
    restore Pos from Old and set Padd2 from the new Speed_y
 */
VOID Esp_24(VOID);

/*
    clear Routine0/1, Free0/1, Add_x/y and Speed_x/y, set animation frame 6
    and keep only ESP_BE_DRAW | ESP_BE_ANIM of Be_flg
 */
VOID Esp_25(VOID);

/*
    clear Add_x, Speed_x and Free1
 */
VOID Esp_26(VOID);

/*
    set Routine0 ESP_RTN_54, Routine1 ESP_RTN_NONE and spawn effect 0x14 at
    Pos
 */
VOID Esp_27(VOID);

/*
    enemy hit test at Pos_y - 100; run Esp_32 on a hit
 */
VOID Esp_28(VOID);

/*
    spawn effect 9 with types Free0, Free0 + 1 and Free0 + 2 in random
    directions, then set Routine0 ESP_RTN_2A
 */
VOID Esp_29(VOID);

/*
    spawn effect 9 with types Free0 + 3 and Free0 + 4 in random directions,
    then clear Routine0
 */
VOID Esp_2a(VOID);

/*
    clear Routine0/1, put Pos_y on the cached ground height, set animation
    frame 0x1E and clear ESP_BE_MOVE (stops motion)
 */
VOID Esp_2b(VOID);

/*
    bounce: set Free0 = ESP_RTN_23, Speed_x to 60%, Speed_y to -40%, a
    random Speed_z, and play sound Free3
 */
VOID Esp_2c(VOID);

/*
    mirrored bounce: set Free1 = ESP_RTN_23, negate Speed_x, set a random
    Speed_z and play sound Free3
 */
VOID Esp_2d(VOID);

/*
    clear Add_y, Free0 and Speed_y, set routines ESP_RTN_13 / 1D, Speed_x
    0xB4, random Add_x (-20..-10) and Padd1 (0x26..0x2D), clear Free3 bit 0
 */
VOID Esp_2e(VOID);

/*
    explosion stepped by Free3 (ESP_STEP_*)
    first step: play a sound (hit testing enemies twice when Type is
    ESP_TYPE(4, 1)) and spawn three effects; the next three only advance;
    ESP_STEP_END spawns a last effect and kills the slot
    Free2 = ESP_BLAST_RAISED moves Pos_y up in the first and last step
 */
VOID Esp_2f(VOID);

/*
    explosion stepped by Free3 (ESP_STEP_*)
    ESP_STEP_START: move the slot's t[] to Pos, play a sound, hit test
    enemies twice at that point, spawn effects and three random sparks, then
    write the saved translation back with 3600 added to y; ESP_STEP_1 kills
    the slot
    the ESP_BE_HIT test follows the store of ESP_BE_ACTIVE, so the second
    hit box never runs
 */
VOID Esp_30(VOID);

/*
    five-step burst stepped by Free3 (ESP_STEP_*)
    first step: play a sound, hit test enemies at two heights, set Speed_y
    240 (and Add_x -23 unless Free2 is ESP_BLAST_RAISED) and spawn three
    effects; the next three spawn one each; ESP_STEP_END spawns one and
    kills the slot
    Free2 = ESP_BLAST_RAISED also moves Pos_y up in each step; the
    ESP_BE_HIT test never succeeds, so the second hit box never runs
 */
VOID Esp_31(VOID);

/*
    set Free0 = ESP_RTN_40, clear Add_x, Free1, Speed_x and Free3 bit 1 (run
    by Esp_28 on a hit)
 */
VOID Esp_32(VOID);

/*
    play a sound, spawn one effect, then clear Add_x/y, Speed_x/y,
    Routine0/1 and Free0/1
 */
VOID Esp_33(VOID);

/*
    play a sound, set animation frame 0x0D with Anm_time 2, spawn one
    effect, clear motion, Routine0/1 and Free0/1 and set Be_flg ESP_BE_DRAW
    | SEMI | ANIM
 */
VOID Esp_34(VOID);

/*
    under water run routine Free0
    otherwise a Pos_pl_at_ck hit (radius 500, damage 5) plays a sound and
    vibrates for a player Id, with no dispatch; with no hit run Free0 when
    below the ground, else, with Ground_in_flg set, Free0 if the ground
    height changed, else Free1; then cache the height
 */
VOID Esp_35(VOID);

/*
    run Esp_10, then set Routine1 ESP_RTN_38 and Cdir_y = Free3
 */
VOID Esp_36(VOID);

/*
    shrink Transx and grow Transy: by 1/20 and 9% for the first 20 frames
    (counted in Padd0), then by 1/200 and 1/100
 */
VOID Esp_37(VOID);

/*
    on a Pos_pl_at_ck hit (radius 600, damage 20): for a player Id vibrate
    (and poison when Type & ESP_TYPE_POISON), else with Type &
    ESP_TYPE_POISON set bit 0 of G.SaveData.Spl_poison; then run routine
    Free0
    otherwise spawn effect 3 type 0x0F and run Free0 under water or when a
    point 700 lower is below the ground; else, with Ground_in_flg set, run
    Free0 if the ground height changed, else Free1; then cache the height
 */
VOID Esp_38(VOID);

/*
    stop vertical motion below water (clamping Pos_y to it) or below ground
    while Transy > ONE: routines ESP_RTN_NONE / 39, Transx grows by a tenth
    and Transy loses 30%; else reset Transx/Transy, grow Mag by 30% and run
    Esp_34
 */
VOID Esp_39(VOID);

/*
    by Padd0: 0 clears Routine0 and Be_flg; 1 shrinks Transx/Transy for
    Padd1 frames, then state 0; 2 grows them for Padd1 frames, then state 1
    with Padd1 2..3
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
    after animation frame 5, a Pos_pl_at_ck hit (radius 500, damage 5) plays
    a sound, spawns one effect and vibrates for a player Id
 */
VOID Esp_3d(VOID);

/*
    set Game.Plight_flg, spawn up to ESP_3E_SPARKS sparks stepping Hot_y by
    0x1B0 with random Cdir_y/z, then kill the effect
 */
VOID Esp_3e(VOID);

/*
    ground probe with attribute 0x80; clear ESP_BE_DISP when Ground_in_flg
    is set
 */
VOID Esp_3f(VOID);

/*
    clear Add_y, Free0, Speed_y, Routine1 and Free3 bit 0 and put Pos_y on
    the cached ground height
 */
VOID Esp_40(VOID);

/*
    at animation frame Free0 switch to frame Free2, clear ESP_BE_DISP and
    ESP_BE_RUN and wait Free1 = 50..99 frames; then set those bits again
    with Transx = Transy = Mag minus 0..90
 */
VOID Esp_41(VOID);

/*
    run routine Free0 once Pos_y exceeds G.Player.Pos_y + Atd[0].Ofs_y -
    1000; else grow Transx (first 20 frames, counted in Padd0) and Transy
 */
VOID Esp_42(VOID);

/*
    once Pos_y is less than the Water_ck result, kill the effect and spawn
    effect 0x0F type 1 with 140% of Mag and Free0 = 3
    the result is not checked for 0 (no water), so then any negative Pos_y
    passes
 */
VOID Esp_43(VOID);

/*
    wrap animation frame 10 to 6
    an Oba_ck_em_at hit (vibrating when it is the player) stops the effect
    on frame 0x0B and spawns two sparks; otherwise grow Transy, stop on
    frame 0x0B under water and on frame 8 at ground level when below the
    ground
 */
VOID Esp_44(VOID);

/*
    for 0x5A frames (Free1) spawn three effect 0x26 sparks per frame in
    random directions, shrinking Mag from count 0x40 on, then kill the
    effect; Free0 is ESP_SPRAY_INIT / ESP_SPRAY_RUN
 */
VOID Esp_45(VOID);

/*
    count Free0 down (Add_y = -10 at 0)
    while Free1 is ESP_SHOT_FLYING: test water, enemies and ground (water
    contact spawns effect 3 type 0x0F; water and Ground_in_flg also shrink
    Mag); on contact switch to frame 0x0C, clear Add_x/y and Speed_x, set
    Speed_y 0x14, Free0 = 6 and Free1 = ESP_SHOT_HIT
    afterwards at Free0 == 3 spawn effect 4 type 0x0C plus a second effect
    that depends on a local never set on that path
    the water test passes Pos_x as z
 */
VOID Esp_46(VOID);

/*
    Esp_01, then in one call spawn effects at every 4th step of a counter,
    age each through that many Esp_pos updates and stop when one ends up
    below the water (or, without water, the ground) or the pool is full;
    then set Routine0 ESP_RTN_55
    each spawned slot has Free3 zeroed while it is aged and then set to 6
 */
VOID Esp_47(VOID);

/*
    Esp_01, then random Transx and animation frame (+0/1), Cdir_x/y =
    Free3/Free4 plus a random amount, and Free0 = 4
 */
VOID Esp_48(VOID);

/*
    when the animation reaches Free0: Add_y -1, Add_x -3, halve Speed_x and
    clear Routine0
 */
VOID Esp_49(VOID);

/*
    spawn ten effect 0x1A sparks (type from Type & ESP_TYPE_CLUT) in random
    directions, then kill the effect
 */
VOID Esp_4a(VOID);

/*
    every 5th call (counted in Free3) emit a type 1 copy of the effect
    (child Be_flg ESP_BE_SPAWN | SEMI | FOLLOW)
    with COMMON_FLG_118 set: also count Free4 up and kill the effect at
    0x5B; each emit shrinks Transx to 80% and passes it to the copy
    without it: set Be_flg ESP_BE_ACTIVE
 */
VOID Esp_4b(VOID);

/*
    a Pos_pl_at_ck hit (radius 300, damage 5) poisons and vibrates for a
    player Id, else sets bit 0 of G.SaveData.Spl_poison; then spawn one
    effect
 */
VOID Esp_4c(VOID);

/*
    spawn three pairs of effect 0x1A sparks (60%, 80% and 100% of Mag plus
    random), adding Mag / 15 to the spawn y between pairs, then kill the
    effect
 */
VOID Esp_4d(VOID);

/*
    Esp_02, then scale Add_x/y/z and Speed_x/y/z by Mag / 3000
 */
VOID Esp_4e(VOID);

/*
    Padd0 3: only shrink Transx and Transy
    otherwise grow Transx by 3% and run Pos_pl_at_ck at Old (radius 600,
    damage 5); on a hit kill the effect and vibrate for a player Id, and
    when Padd0 is 0 also set its bit 7, play a sound and spawn an effect on
    the target
 */
VOID Esp_4f(VOID);

/*
    set animation frame 10, Transx/Transy ONE, stop motion and clear
    Routine1, then act on Padd0 & 0x7F: 0 clears Cdir_z, plays a sound and
    spawns an effect; 1 and 2 set Cdir to 0x400 / 0x800 / 0 or 0xC00 / 0x800
    / 0; other values do nothing more; 0..2 set Padd0 = 3
    the bit 7 test that would skip the sound follows the Padd0 store and
    never succeeds
 */
VOID Esp_50(VOID);

/*
    Esp_01, set Cdir_y/z, then spawn two copies with Routine0 ESP_RTN_01,
    Padd0 1 and 2 and fixed Cdir values
 */
VOID Esp_51(VOID);

/*
    five-frame burst on Free0 (ESP_STEP_*): spawn effect 0x1A sparks of
    types based on Type & ESP_TYPE_CLUT while Hot_y steps up (the first
    three) and back down (the last two); ESP_STEP_END kills the effect
    the first step also saves Hot_y in Free3, which this routine does not
    read
 */
VOID Esp_52(VOID);

/*
    spawn effect 0x1A type 5 when under water, then kill the effect
 */
VOID Esp_53(VOID);

/*
    kill the effect, then spawn effect 0x14 at Pos
 */
VOID Esp_54(VOID);

/*
    spawn effect 0x1C type 2 at Hot_* when Free3 & 3 is 0, then count Free3
    up
 */
VOID Esp_55(VOID);

/*
    count Free0 up, spawning effect 2 type 6 in random directions: one at 0,
    two at 1 and 3, one at 6, which also kills the effect
 */
VOID Esp_56(VOID);

/*
    landing: when under water or below the ground, set animation frame 8,
    clear the routines, Speed_y and Add_y and put Pos_y on that surface
 */
VOID Esp_57(VOID);

/*
    no-op
 */
VOID Esp_58(VOID);

/*
    no-op
 */
VOID Esp_59(VOID);

/*
    no-op
 */
VOID Esp_5a(VOID);

/*
    no-op
 */
VOID Esp_5b(VOID);

/*
    no-op
 */
VOID Esp_5c(VOID);

/*
    no-op
 */
VOID Esp_5d(VOID);

/*
    no-op
 */
VOID Esp_5e(VOID);

/*
    no-op
 */
VOID Esp_5f(VOID);

#endif      // ESP_R_H
