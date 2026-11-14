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
    SHORT Off_x;    // attack box offset, X
    SHORT Off_z;    // attack box offset, Z
    SHORT R_x;      // attack box radius, X/Z
    SHORT Half_R_z; // attack box half-radius, Z
};

// dispatch through the routine table: Esp_tblj[idx]()
#define ESP_TBLJ_CALL(idx) (((VOID (*)(VOID))Esp_tblj[(idx)])())

// ground height cached in the 4-byte word at ESP_WORK+0x14
#define ESP_GROUND_Y(p) (*(LONG*)&(p)->Free4)

// Rnd() is masked to 0..255 and declared UCHAR; some callers divide its
// result with a signed multiply-high sequence, so those calls go through
// Rnd_s32() (Rnd seen as LONG-returning).
extern UCHAR Rnd(VOID);
#define Rnd_s32() (((LONG (*)(VOID))Rnd)())

extern const ATTACK_WORK Esp_aw_0e;    // Esp_0e attack box
extern const ATTACK_WORK Esp_aw_0f;    // Esp_0f attack box
extern const ATTACK_WORK Esp_aw_18;    // Esp_18 attack box
extern const ATTACK_WORK Esp_aw_28;    // Esp_28 attack box
extern const ATTACK_WORK Esp_aw_2f[2]; // Esp_2f attack boxes (copied to a stack array Pos_em_at_ck updates)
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
    loads the next move-sequence step and the animation time from the frame
 */
VOID Esp_01(VOID);

/*
    as Esp_01, with the animation frame picked at random from Free0 to
    Free0 + Free5
 */
VOID Esp_02(VOID);

/*
    steps the move sequence when the Free1 counter reaches 0
 */
VOID Esp_03(VOID);

/*
    advances via Esp_01 when the Free1 counter reaches 0
 */
VOID Esp_04(VOID);

/*
    ground/water check; dispatches by ground contact
 */
VOID Esp_05(VOID);

/*
    counts Free0 down; at zero, kills the effect
 */
VOID Esp_06(VOID);

/*
    starts a sound (plus the light flag when Padd0 is 0), then runs Esp_01
 */
VOID Esp_07(VOID);

/*
    random scatter of animation, position and hot-spot
 */
VOID Esp_08(VOID);

/*
    Transx += 0x100, then runs Esp_14
 */
VOID Esp_09(VOID);

/*
    random speed kick (not for Type 6)
 */
VOID Esp_0a(VOID);

/*
    scales Free0, Add_y/z and the speeds by Mag/3000
 */
VOID Esp_0b(VOID);

/*
    spawns a child effect per frame until Padd2 runs out
 */
VOID Esp_0c(VOID);

/*
    sets Be_flg to 0xA003, Routine0 = 0
 */
VOID Esp_0d(VOID);

/*
    seven-state sequence on Free0: debris burst on the player and scene
    fades with a timed Kido ramp
 */
VOID Esp_0e(VOID);

/*
    ground/water test; bounce or hit, then dispatch
 */
VOID Esp_0f(VOID);

/*
    snaps to ground, stores the ground height, sets the routine state
 */
VOID Esp_10(VOID);

/*
    player-type dependent setup, then runs Esp_0f
 */
VOID Esp_11(VOID);

/*
    Transx += 0x100
 */
VOID Esp_12(VOID);

/*
    per-frame timer, then fade/scale sub-states by Padd0
 */
VOID Esp_13(VOID);

/*
    ground probe; on ground contact clears Routine0
 */
VOID Esp_14(VOID);

/*
    counts Free0 down, emitting a call every other frame
 */
VOID Esp_15(VOID);

/*
    emits one call scaled by Mag
 */
VOID Esp_16(VOID);

/*
    emits one fixed call
 */
VOID Esp_17(VOID);

/*
    bounds check, enemy hit test and ground bounce
 */
VOID Esp_18(VOID);

/*
    water surface: kills the effect when under the water line
 */
VOID Esp_19(VOID);

/*
    integrates Transx and Transy by Free3 / Free4
 */
VOID Esp_1a(VOID);

/*
    switches to sprite set 0x3A/0x1C with a random frame
 */
VOID Esp_1b(VOID);

/*
    ground / water / fall checks, then dispatch
 */
VOID Esp_1c(VOID);

/*
    emits a trail call every 15 frames while moving; ground test
 */
VOID Esp_1d(VOID);

/*
    steps Esp_02, then picks a random life
 */
VOID Esp_1e(VOID);

/*
    counts down Padd1, then emits hit calls and moves to Routine1 0x35
 */
VOID Esp_1f(VOID);

/*
    player proximity: damage/poison/vibration, or drift
 */
VOID Esp_20(VOID);

/*
    counts down Free1 (random re-arm at 0); Anm_cnt 0x12 -> 0x0B
 */
VOID Esp_21(VOID);

/*
    waits for Free3 to arm, then launches a random velocity
 */
VOID Esp_22(VOID);

/*
    kills the effect: clears the routine and flag
 */
VOID Esp_23(VOID);

/*
    randomizes speed XZ, restores position from Old_*, sets Padd2
 */
VOID Esp_24(VOID);

/*
    resets the sequence to index 6, reloads the animation time, masks flg
 */
VOID Esp_25(VOID);

/*
    clears Add_x, Speed_x and Free1
 */
VOID Esp_26(VOID);

/*
    spawns a sub-effect with the identity matrix
 */
VOID Esp_27(VOID);

/*
    attack check at Pos_y - 100; calls Esp_32 on hit
 */
VOID Esp_28(VOID);

/*
    spawns three sub-effects at random angles
 */
VOID Esp_29(VOID);

/*
    spawns two more sub-effects
 */
VOID Esp_2a(VOID);

/*
    resets to sequence 0x1E, Pos_y from ground; masks flg
 */
VOID Esp_2b(VOID);

/*
    bounce: scales the speeds, random Speed_z, plays a sound
 */
VOID Esp_2c(VOID);

/*
    bounce (mirror): negates Speed_x, random Speed_z, plays a sound
 */
VOID Esp_2d(VOID);

/*
    resets state, random Add_x / Padd1, clears Free3 bit 0
 */
VOID Esp_2e(VOID);

/*
    multi-step explosion: sound, attack checks, sub-effects, steps Free3
    1..4 then ends
 */
VOID Esp_2f(VOID);

/*
    large explosion: sparks, spawn calls, Pos_em checks, restores the
    saved t[] vector
 */
VOID Esp_30(VOID);

/*
    staged burst: sounds, two attack checks, timed sub-effects
 */
VOID Esp_31(VOID);

/*
    hit reaction: Free0 = 0x40, clears Add_x / Free1 / Speed_x, clears
    Free3 bit 1
 */
VOID Esp_32(VOID);

/*
    sound and one spawn call, then resets motion and routine
 */
VOID Esp_33(VOID);

/*
    sound, anim 0x0D with Anm_time 2, spawn call, then idle
 */
VOID Esp_34(VOID);

/*
    ground / water / player-contact check; vibrates on player contact,
    else dispatches by ground state
 */
VOID Esp_35(VOID);

/*
    snaps to ground, then Routine1 0x38 and Cdir_y from Free3
 */
VOID Esp_36(VOID);

/*
    fades Transx / grows Transy; first 20 steps count Padd0
 */
VOID Esp_37(VOID);

/*
    player contact (vibrate / poison), else ground probe and dispatch
 */
VOID Esp_38(VOID);

/*
    water / ground clamp; while Transy is low, boosts and calls Esp_34,
    else decays
 */
VOID Esp_39(VOID);

/*
    two-phase fade of Transx / Transy, Padd1 frame counter
 */
VOID Esp_3a(VOID);

/*
    Esp_02 step, Padd0 = 2, random Padd1 in 10..13
 */
VOID Esp_3b(VOID);

/*
    Mag += 0x87
 */
VOID Esp_3c(VOID);

/*
    after frame 5, sound + spawn + vibrate when the player is near
 */
VOID Esp_3d(VOID);

/*
    fan of 19 spawn calls along Hot_* with random Cdir_y/z
 */
VOID Esp_3e(VOID);

/*
    ground probe (0x80 flag); clears Be_flg bit 13 when grounded
 */
VOID Esp_3f(VOID);

/*
    stops vertical motion, snaps Pos_y to ground, clears Free3 bit 0
 */
VOID Esp_40(VOID);

/*
    anim countdown in Free1; on expiry sets flags and random fade
 */
VOID Esp_41(VOID);

/*
    dispatches Free0 while far below the player; else grows Transx and
    Transy
 */
VOID Esp_42(VOID);

/*
    below the water line: resets routine and spawns one call
 */
VOID Esp_43(VOID);

/*
    enemy-attack proximity (Oba_ck_em_at) with vibration and ground/water
    checks; otherwise two random spawn calls
 */
VOID Esp_44(VOID);

/*
    three-shot spray with fading Mag; Free0 / Free1 countdown
 */
VOID Esp_45(VOID);

/*
    counts down Free0; hit / ground / water test sets Free0 = 6 and
    Free1 = 1, then a spark call at Free0 == 3; the second spark call
    depends on an unset kind
 */
VOID Esp_46(VOID);

/*
    spawns child Esp entries every 4th frame, each advanced by the frame
    count, until the child hits ground or water; then sets self to
    Routine0 0x55
 */
VOID Esp_47(VOID);

/*
    Esp_01 step, then random Transx, Anm_cnt (+0/1), Cdir_x/y
 */
VOID Esp_48(VOID);

/*
    when the animation reaches Free0: Add_y -1, Add_x -3, halves Speed_x
    and clears Routine0
 */
VOID Esp_49(VOID);

/*
    ten spawn calls with Type-derived bits and random direction, then
    clears the routine
 */
VOID Esp_4a(VOID);

/*
    flag-gated emitter: 5-frame spawn cadence, Transx decay and Free4
    countdown
 */
VOID Esp_4b(VOID);

/*
    player proximity (300): poison / vibration or flag, then one spawn
    call
 */
VOID Esp_4c(VOID);

/*
    six-shot spray from Hot_* with Mag-scaled bits and random angles;
    the Pos-side vy steps by Mag/15
 */
VOID Esp_4d(VOID);

/*
    Esp_02 step, then scales Add_* and Speed_* by Mag / 3000
 */
VOID Esp_4e(VOID);

/*
    decays Transx/Transy; when the player is within 600, sets Padd0 and
    fires a spark, then poison / vibrate
 */
VOID Esp_4f(VOID);

/*
    resets to anim 10 with Transx/Transy 0x1000; Padd0 selects a launch
    (Cdir_x 0x400 / 0xC00) or a one-shot sound + spawn
 */
VOID Esp_50(VOID);

/*
    Esp_01 step, then two spawns with Padd0 1 / 2 and fixed Cdir values
 */
VOID Esp_51(VOID);

/*
    five-state burst sequence on Free0 (0..4): Hot_y steps and spawn
    calls keyed on Type & 0xF8
 */
VOID Esp_52(VOID);

/*
    underwater spawn when below the water line, then idle
 */
VOID Esp_53(VOID);

/*
    clears the routine and flag, then one spawn call
 */
VOID Esp_54(VOID);

/*
    every 4th frame (Free3 & 3 == 0) spawns from Hot_*; advances
 */
VOID Esp_55(VOID);

/*
    spawns from the Free0 state with random direction; Free0 0/1/3
 */
VOID Esp_56(VOID);

/*
    ground / water landing: sets animation 8, clamps Pos_y to the ground
 */
VOID Esp_57(VOID);

/*
    empty (vibration stub in retail)
 */
VOID Esp_58(VOID);

/*
    empty (vibration stub in retail)
 */
VOID Esp_59(VOID);

/*
    empty (vibration stub in retail)
 */
VOID Esp_5a(VOID);

/*
    empty (vibration stub in retail)
 */
VOID Esp_5b(VOID);

/*
    empty (vibration stub in retail)
 */
VOID Esp_5c(VOID);

/*
    empty (vibration stub in retail)
 */
VOID Esp_5d(VOID);

/*
    empty (vibration stub in retail)
 */
VOID Esp_5e(VOID);

/*
    empty (vibration stub in retail)
 */
VOID Esp_5f(VOID);

#endif // ESP_R_H
