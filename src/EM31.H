/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\EM31.H
 */
#ifndef EM31_H
#define EM31_H

#include "TYPES.H"

#include "EM_SUB.H"
#include "JOINT.H"

// entry point names of this overlay
#ifdef OVL_34
#define EM_MAIN      Em231
#define EM_PLDAMEGE  Pldamege_Em231
#define EM_PLDIE     Pldie_Em231
#else
#define EM_MAIN      Em131
#define EM_PLDAMEGE  Pldamege_Em131
#define EM_PLDIE     Pldie_Em131
#endif

#ifdef LOCALE_JA_JP
#define EM31_MV02_DAMAGE  15    // life taken by the Em31_mv02 hit
#else
#define EM31_MV02_DAMAGE  20    // life taken by the Em31_mv02 hit
#endif

#define TYPE_31_CHANGED   (1 << 0)    // Id 0x31 Type bit 0: second form, Em31_Move_type01 tables
#define TYPE_31_POP_UP    2           // Type: waits hidden, then pops up at the Em31_mv08_pod points
#define TYPE_31_SCE_LOOP  3           // Type: hidden start, scripted loop (Em31_mv0c)

#define EM31_PARTS_BE_SHELL_CLOSED  (1UL << 10)    // PARTS_W.Be_flg: part scaled by its own Size_x/y/z; Em31_mv0a clears it once the part has grown to ONE
#define EM31_PARTS_BE_STOWED        (1UL << 14)    // PARTS_W.Be_flg: part not drawn; set on all 18 parts for Type 2 and 3

#define EM31_ETC_SKIP_DM_ACCRUAL    (1UL << 0)    // EM31_FREE.Etc_flg: Em31_Damage adds no Dm_cnt; set by Em31_mv08 case 0 and at death, cleared when an attack lands
#define EM31_ETC_DM_COUNTDOWN       (1UL << 1)    // EM_MAIN counts Dm_cnt down, one step each time Dm_timer0 expires
#define EM31_ETC_LIFE_LOW_LATCH     (1UL << 2)    // Em31_Damage saw Life below 200 and set Dm_cnt to 50
#define EM31_ETC_DEATH_SET          (1UL << 4)    // set at death by Em31_die00; never tested
#define EM31_ETC_BREATHING          (1UL << 5)    // EM_MAIN runs the breathing cycle; set by Em31_mv07, cleared at death
#define EM31_ETC_TUME_ARMED         (1UL << 6)    // Em31_Tume_color has tinted the claw parts
#define EM31_ETC_NO_FLINCH          (1UL << 7)    // Em31_Damage runs Em31_Move instead of flinching; set during the hit frames of mv02, mv06, mv0b and all of mv04, mv07
#define EM31_ETC_CORE_EXPOSED       (1UL << 8)    // set when Em31_mv07 ends; until then Em31_die00 holds Life at 10
#define EM31_ETC_FLINCHING          (1UL << 9)    // set when Em31_dm00 starts, cleared at its frame 15

#define EM31_SEQ_HIT                0x00030000     // frame word bits 16-17, only tested together: attack frames (hit checks; mv04 holds the caught player)

#define EM31_SCE_POD_MASK  0x000F  // Sce_free0: Em31_mv08_pod index used with EM31_SCE_WARP
#define EM31_SCE_WARP      0x0010  // Sce_free0, set by the script: Em31_mv08 moves to the pod point and runs mv09
#define EM31_SCE_SINK      0x0020  // Sce_free0: Em31_mv09 waits, sinks slowly and ends in mv08 EM31_T2_WAIT_END
#define EM31_SCE_START     0x0001  // Sce_free0, set by the script: starts Em31_mv0a or mv0c
#define EM31_SCE_READY     0x0002  // Sce_free0, set by Em31_mv0a, read by the room
#define EM31_SCE_DROP      0x0004  // Sce_free0, set by the script: Em31_mv0a drops to the floor

#define EM31_R1_IDLE       0  // Routine_1 of EM_R0_MOVE, Type 0 table: Em31_mv00
#define EM31_R1_WALK       1  // walk (Em31_mv01)
#define EM31_R1_SWING      2  // swing attack (Em31_mv02)
#define EM31_R1_MENACE     3  // motion 23 (Em31_mv03)
#define EM31_R1_GRAB       4  // left-hand grab (Em31_mv04)
#define EM31_R1_BACK       5  // back away (Em31_mv05)
#define EM31_R1_ROAR       6  // transformation roar (Em31_mv07)
#define EM31_R1_SCE        7  // scripted appearance (Em31_mv0a)
#define EM31_R1_CLAW       8  // right-hand swipe (Em31_mv0b)
#define EM31_R1_SCE_LOOP   9  // scripted loop (Em31_mv0c)
#define EM31_R1_T1_ATTACK  2  // Type 1 table: Em31_mv06
#define EM31_R1_T2_WAIT    0  // Type 2 table: Em31_mv08
#define EM31_R1_T2_APPEAR  1  // Type 2 table: Em31_mv09

#define EM31_IDLE_LOOP       1  // Routine_2 of Em31_mv00: looping
#define EM31_WALK_LOOP       1  // Routine_2 of Em31_mv01: walking
#define EM31_SWING_PLAY      1  // Routine_2 of Em31_mv02: swinging
#define EM31_MENACE_PLAY     1  // Routine_2 of Em31_mv03: motion 23
#define EM31_MENACE_SWING    3  // motion 6 swing
#define EM31_BACK_LOOP       1  // Routine_2 of Em31_mv05: backing
#define EM31_T1_ATTACK_PLAY  1  // Routine_2 of Em31_mv06: attacking
#define EM31_ROAR_PLAY       1  // Routine_2 of Em31_mv07: roaring
#define EM31_CLAW_PLAY       1  // Routine_2 of Em31_mv0b: swiping

#define EM31_GRAB_REACH      1  // Routine_2 of Em31_mv04: reaching
#define EM31_GRAB_KILL_INIT  2  // starts the finisher
#define EM31_GRAB_KILL       3  // finisher
#define EM31_GRAB_KILL_END   4  // stays in the last stage
#define EM31_GRAB_CLAW_INIT  5  // starts the right-hand swipe
#define EM31_GRAB_CLAW       6  // right-hand swipe

#define EM31_T2_WAIT_JUMP   1  // Routine_2 of Em31_mv08: jumps to a new point
#define EM31_T2_WAIT_END    2  // ends the enemy
#define EM31_T2_WAIT_TIMER  3  // reloads Timer0; Em31_Init starts here

#define EM31_APPEAR_RISE       1  // Routine_2 of Em31_mv09: rises
#define EM31_APPEAR_CLAW_INIT  2  // starts the second attack
#define EM31_APPEAR_CLAW       3  // second attack
#define EM31_APPEAR_PULL_INIT  4  // starts pulling back
#define EM31_APPEAR_PULL       5  // pulls back
#define EM31_APPEAR_END        6  // back to the wait
#define EM31_APPEAR_HOLD_INIT  7  // EM31_SCE_SINK: starts the wait
#define EM31_APPEAR_HOLD       8  // waits

#define EM31_SCE_STEP_WAIT    1   // Routine_2 of Em31_mv0a: waits for EM31_SCE_START
#define EM31_SCE_STEP_WOBBLE  2   // wobbles
#define EM31_SCE_STEP_GROW    3   // grows parts
#define EM31_SCE_STEP_GROW2   4   // motion 21
#define EM31_SCE_STEP_EYE     5   // moves the eye
#define EM31_SCE_STEP_SWELL   6   // swells the parts
#define EM31_SCE_STEP_HOLD    7   // waits for EM31_SCE_DROP
#define EM31_SCE_STEP_FALL    8   // falls
#define EM31_SCE_STEP_LAND    9   // lands
#define EM31_SCE_STEP_END     10  // starts walking

#define EM31_LOOP_OUT      1  // Routine_2 of Em31_mv0c: room motion, parts 4-8 shown
#define EM31_LOOP_JITTER   2  // jitters
#define EM31_LOOP_IN       3  // second room motion
#define EM31_LOOP_RESTART  4  // hides the parts and starts over

#define EM31_FLINCH_PLAY      1  // Routine_2 of Em31_dm00: flinching
#define EM31_DIE_PLAY         1  // Routine_2 of Em31_die00: motion 10
#define EM31_DIE_SHADOW       2  // grows the shadow
#define EM31_PLDM_HOLD        1  // Routine_2 of Em31_pldm00: holds frame 0
#define EM31_PLDIE_PLAY       1  // Routine_2 of Em31_pldie00: death motion
#define EM31_PLDIE_WAIT_INIT  2  // starts the wait
#define EM31_PLDIE_WAIT       3  // waits
#define EM31_PLDIE_DONE       4  // finished

typedef struct EM31_FREE
{
    UCHAR Dm_timer0;     // frames to the next Dm_cnt step, reloaded to 15
    UCHAR Dm_cnt;        // flinch points added per hit (Em31_Dm_cnt); 12 or more flinches
    UCHAR At_timer;      // attack cooldown, frames
    UCHAR plus_life;     // frames to the next +1 Life regeneration, reloaded to 7
    USHORT Etc_flg;      // EM31_ETC_*
    SCHAR Iki_timer;     // breathing frame 0-63, index of Em31_iki
    CHAR Me_timer1;      // eye morph reversal countdown (Em31_core_mv02)
    UCHAR Me_r_0;        // eye morph routine (Em31_core_me_sa_tbl)
    UCHAR Me_r_1;        // eye morph step
    SHORT Me_timer0;     // eye morph speed, changes by 100 per frame
    USHORT life_timer;   // frames of Life regeneration left; counts down while Life is 500 or less, 0 switches to Type 1
    UCHAR Yane_cnt;      // unused, cleared at init
    UCHAR Yane_no;       // unused, cleared at init; bit 4 set at random for Type 2
    UCHAR ikaku_num;     // threat count, bumped by Em31_mv01_br and Em31_dm00
    UCHAR Mg_rout0;      // spray step: 0 off, 1 start, 2 running
    SCHAR Mg_timer0;     // spray effect counter, 8 per frame
    SHORT Mg_dir;        // spray yaw, the direction to the player at the start
    UCHAR Fire_c;        // frames before the next fire effect on ITEM_16 damage
} EM31_FREE;

/*
    per-frame entry point. runs Root_ck toward the player; unless StopFlag(STOP_EM),
    ticks the timers, regenerates Life (not in easy mode), runs the breathing cycle,
    dispatches Routine_0 and Em31_mgdm, turns part 3 toward the player, updates the eye
    on part 4, plays sequence sounds and does collision

    pEm    enemy work
 */
VOID EM_MAIN(ENEMY_WORK* pEm);

/*
    unused, empty

    pEm    enemy work
 */
static VOID Em31_after(ENEMY_WORK* pEm);

/*
    EM_R0_INIT: sets life (700, 600 in easy mode), the work fields, hit box, player
    callbacks and the starting part scales. starts in EM31_R1_SCE (Em31_mv0a); Type 2
    waits in Em31_mv08 and Type 3 starts in Em31_mv0c, both with every part hidden and
    no shadow

    pEm    enemy work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em31_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    EM_R0_MOVE: runs the Em31_Move_type entry for Type & 0x3F

    pEm    enemy work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em31_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs the Routine_1 branch check, then the Routine_1 movement routine, from the
    Type 0 tables (also used by Type 3)

    pEm    enemy work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em31_Move_type00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    as Em31_Move_type00 with the Type 1 tables. the AI switches to Type 1, starting at
    Em31_mv07, when life_timer runs out or Life drops below 100

    pEm    enemy work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em31_Move_type01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    as Em31_Move_type00 with the Type 2 tables (Em31_mv08 and Em31_mv09)

    pEm    enemy work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em31_Move_type02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    sets Routine_1 to EM31_R1_WALK; both Goto00_ck results are discarded, so
    Em31_mv00 never runs

    pEm    enemy work
 */
static VOID Em31_mv00_br(ENEMY_WORK* pEm);

/*
    starts motion 0 with the body yaw lock cleared, then keeps playing it

    pEm    enemy work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em31_mv00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Type 0 approach AI. life_timer 0 or Life below 100: switches to Type 1 and
    Em31_mv07. facing the player within 1500: picks mv05. otherwise may pick mv02, mv04
    or mv0b from range, bearing, At_timer and the player's Damage_cnt; with the player's
    life 1 to 59 each such pick bumps ikaku_num and becomes mv03 while it is below 3,
    else ikaku_num resets

    pEm    enemy work
 */
static VOID Em31_mv01_br(ENEMY_WORK* pEm);

/*
    Type 1 approach AI: picks mv05 when facing the player within 1500, or
    EM31_R1_T1_ATTACK (mv06) when At_timer and the player's Damage_cnt are 0 and the
    boss faces the player within 3000; the attack wins

    pEm    enemy work
 */
static VOID Em31_mv01_br1(ENEMY_WORK* pEm);

/*
    walks toward the Root_ck waypoint (motion 1, or 2 with a slower turn for odd Type),
    adding to Spd_x while outside the current cut area. when the motion loops, plays
    sound 9 at random (odd Type) or sound 13 on every second loop (even Type)

    pEm    enemy work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em31_mv01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty

    pEm    enemy work
 */
static VOID Em31_mv02_br(ENEMY_WORK* pEm);

/*
    swing attack (motion 6, entered at frame 15 when the player's life is over 60). in
    the sequence's hit frames damages the player for EM31_MV02_DAMAGE near the hand and,
    where the probe below the hand finds ground, spawns ground effects and screen shake.
    at frame 40 with the player within 3000 chains a second swing (motion 7), first
    clearing the player's Damage_cnt if its hold bit is set and the player is alive. ends in mv01;
    aborts early (frames 6 to 18 of the first swing) when the player leaves range or arc

    pEm    enemy work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em31_mv02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    AI during mv03: life_timer 0 or Life below 100 switches to Type 1 and Em31_mv07.
    from frame 11, with the player's Damage_cnt 0, switches to mv04 (clearing ikaku_num)
    when the player in front within 1500 has a Spd_x whose sign matches Cdir_ck
    (positive with 0, negative with nonzero). from frame 26 returns to mv01 once not
    facing the player or beyond 5000

    pEm    enemy work
 */
static VOID Em31_mv03_br(ENEMY_WORK* pEm);

/*
    plays motion 0x17; when it ends within 3400 either continues with the motion 6 swing
    (1 in 4, no hit test, back to mv01 at frame 18) or goes to mv02, else returns to mv01

    pEm    enemy work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em31_mv03(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty

    pEm    enemy work
 */
static VOID Em31_mv04_br(ENEMY_WORK* pEm);

/*
    left-hand grab: the catch does no damage and holds the player at the hand during the
    sequence's hit frames. after a catch, if the player's life is below 21, takes 500
    life and plays the finisher with the player in PL_R0_EM_DIE (the boss stays in its
    last stage); otherwise goes on to a right-hand swipe (15 damage; switches to motion
    0x0B at frame 10 if it has not hit) or, at random, to mv02. a miss returns to mv01

    pEm    enemy work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em31_mv04(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    AI during Type 0 mv05. life_timer 0 or Life below 100: switches to Type 1 and
    Em31_mv07. returns to mv01 when facing the player beyond 2500. picks mv04 when
    facing within 2500 with Timer0 below 10, the player's Damage_cnt 0 and
    ROOM_PF_LOUD_STEP set in Room_player_flg

    pEm    enemy work
 */
static VOID Em31_mv05_br(ENEMY_WORK* pEm);

/*
    Type 1 form: only returns to mv01 when facing the player beyond 2500

    pEm    enemy work
 */
static VOID Em31_mv05_br1(ENEMY_WORK* pEm);

/*
    backs away for 40 frames, playing the walk motion in reverse while turning
    toward the player, then returns to mv01 or, facing the player within 3000, picks
    EM31_R1_SWING or EM31_R1_GRAB at random (always EM31_R1_GRAB once the player's
    life is 0 or less). those are mv02 and mv04 in Type 0, mv06 in Type 1

    pEm    enemy work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em31_mv05(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty

    pEm    enemy work
 */
static VOID Em31_mv06_br(ENEMY_WORK* pEm);

/*
    Type 1 attack (motion 0x0C or 0x0D at random): in the hit frames tests points by
    part 6 and calls Pl_life_down(5, 0) twice; the second result picks the player's
    death or damage routine. ends in mv01

    pEm    enemy work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em31_mv06(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty

    pEm    enemy work
 */
static VOID Em31_mv07_br(ENEMY_WORK* pEm);

/*
    transformation roar (motion 0x0E): effects, part tints, a wider hit box and morph
    changes that start the breathing cycle. holds Life at 9000 while it plays, then
    restores the entry Life capped at 100, sets EM31_ETC_CORE_EXPOSED and returns to mv01

    pEm    enemy work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em31_mv07(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    when Sce_free0 bit 4 is set, switches to Em31_mv09 at the Em31_mv08_pod position
    indexed by Sce_free0 bits 0-3

    pEm    enemy work
 */
static VOID Em31_mv08_br(ENEMY_WORK* pEm);

/*
    Type 2 wait, undamageable. EM31_T2_WAIT_JUMP jumps to a random one of the first
    three Em31_mv08_pod points with a random heading, then reloads a 15-30 frame
    countdown; EM31_T2_WAIT_END sets EM_TYPE_SCE_FLG and Life -1; EM31_T2_WAIT_TIMER
    (where Em31_Init starts it) only reloads Timer0

    pEm    enemy work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em31_mv08(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty

    pEm    enemy work
 */
static VOID Em31_mv09_br(ENEMY_WORK* pEm);

/*
    Type 2 appearance: unhides parts 4-8, adds to Pos_y for five frames and attacks
    with hit tests, then (after a wait if Sce_free0 bit 5 is set) pulls back and
    returns to mv08, hiding the parts again. a Damage_cnt of the boss itself during
    the second attack stage (EM31_APPEAR_CLAW_INIT, EM31_APPEAR_CLAW) starts the
    pull back at once. bit 5 also replaces the fast pull back with Pos_y -= 10 per
    frame and ends in mv08 EM31_T2_WAIT_END

    pEm    enemy work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em31_mv09(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty

    pEm    enemy work
 */
static VOID Em31_mv0a_br(ENEMY_WORK* pEm);

/*
    scripted appearance, stepped by Sce_free0 bits 0 and 2 (sets bit 1 on the way):
    wobbles and grows parts with effects, moves the eye, then drops to the floor and
    returns to mv01. every call writes the breathing curve into the Size of parts 0-2,
    which affects drawing only until EM31_SCE_STEP_HOLD clears their scale bit

    pEm    enemy work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em31_mv0a(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty

    pEm    enemy work
 */
static VOID Em31_mv0b_br(ENEMY_WORK* pEm);

/*
    right-hand swipe (motion 9 from frame 1): 30 damage on a hit, ground effects and
    screen shake. switches to motion 0x0B the first time it reaches frame 10, hit or not
    (a hit does not set Timer3); ends in mv01

    pEm    enemy work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em31_mv0b(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty

    pEm    enemy work
 */
static VOID Em31_mv0c_br(ENEMY_WORK* pEm);

/*
    Type 3 scripted loop: once Sce_free0 bit 0 is set, plays a room motion while moving
    and unhiding parts 4-8, jitters in place, plays a second room motion, hides the
    parts and starts over

    pEm    enemy work
    Kan    unused
    Seq    unused
 */
static VOID Em31_mv0c(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    tints claw parts 6-8 once (EM31_ETC_TUME_ARMED). declared INT, returns nothing

    pEm    enemy work
 */
static INT Em31_Tume_color(ENEMY_WORK* pEm);

/*
    EM_R0_DAMAGE. on RNO_INIT: spawns blood and the effects for the damage type in
    Routine_1 and wakes the eye. if EM31_ETC_FLINCHING is set, restores Tmp_routine and
    runs Em31_dm00. else adds to the flinch count (unless EM31_ETC_SKIP_DM_ACCRUAL) and
    restores Tmp_routine and runs Em31_Move, unless the count is at least 12 and
    EM31_ETC_NO_FLINCH is clear, when it resets the count and runs Em31_dm00. other
    Routine_2 values go straight to Em31_dm00

    pEm    enemy work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em31_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    effects for damage types 10 and 16: one each on parts 2, 0, 5, 15, 13, 10 and 3

    pEm    enemy work
 */
static VOID Em31_firedm(ENEMY_WORK* pEm);

/*
    effects for damage type 11: one each on parts 2, 0, 5, 15, 4 and 10

    pEm    enemy work
 */
static VOID Em31_ryudm(ENEMY_WORK* pEm);

/*
    effects for damage type 9: two each on parts 2, 0, 15 and 4

    pEm    enemy work
 */
static VOID Em31_bomdm(ENEMY_WORK* pEm);

/*
    effects for damage type 17: one each on parts 2, 0, 1, 3, 5 and 10, then a second on
    parts 2 and 0

    pEm    enemy work
 */
static VOID Em31_dm_type17(ENEMY_WORK* pEm);

/*
    effects for damage type 14: at random offsets, two on part 2 and one each on parts
    0, 1, 12, 13, 10, 4 and 16; then one without offset on parts 1, 12 and 4

    pEm    enemy work
 */
static VOID Em31_spdm(ENEMY_WORK* pEm);

/*
    while Mg_rout0 is nonzero (started by damage types 5 and 6), spawns eight effects per
    frame in a line leading away from the player (two more on the first frame), for
    three frames. the Damage_no % 3 test only changes the y of the step, which is unused

    pEm    enemy work
 */
static VOID Em31_mgdm(ENEMY_WORK* pEm);

/*
    flinch: plays motion 3 or 4 by the facing test, bumping ikaku_num, and returns to
    mv01 at frame 15 or when the motion ends. at frame 15, if the damage type in
    Routine_1 is ITEM_14, spawns its effects again

    pEm    enemy work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em31_dm00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    unused, empty

    pEm    enemy work
    Kan    unused
    Seq    unused
 */
static VOID Em31_dm01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    EM_R0_DIE: runs Em31_die00 whatever the damage type

    pEm    enemy work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em31_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    death: spawns hit effects. before EM31_ETC_CORE_EXPOSED it sets Life to 10 and
    returns to the previous routine; otherwise plays motion 0x0A with effects, marks the
    enemy dead, then recolours and enlarges the shadow

    pEm    enemy work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em31_die00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    EM_R0_SCENARIO: calls through Em31_sce[Routine_1], although that table is empty

    pEm    enemy work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em31_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    unused, empty

    pEm    enemy work
    Kan    unused
    Seq    unused
 */
static VOID Em31_sce00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    EM_R0_DEAD: empty

    pEm    enemy work
    Kan    unused
    Seq    unused
 */
static VOID Em31_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player damage callback, stored in G.pPldamage_Em; dispatches on Routine_1 through
    Pldamage_Em31_tbl

    pEm    player work
    Kan    joint table of the enemy's sub1 animation
    Seq    sequence table of the enemy's sub1 animation
 */
VOID EM_PLDAMEGE(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player damage handler: marks the player busy, disables neck rotation, plays a sound,
    then holds frame 0 of motion 0 while turning toward G.pEnemy[2]

    pEm    player work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em31_pldm00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player death callback, stored in G.pPldie_Em; dispatches on Routine_1 through
    Pldie_Em31_tbl

    pEm    player work
    Kan    joint table of the enemy's sub1 animation
    Seq    sequence table of the enemy's sub1 animation
 */
VOID EM_PLDIE(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player death handler: plays the death motion placed by its null point, with effects,
    tints on parts 8 and 0, sounds and vibration

    pEm    player work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em31_pldie00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    moves the eye toward its destination angles (Em31_me_tate_d, Em31_me_yoko_d) and
    scrolls the UVs of the listed eye polygons of pP_ptr by this frame's movement

    pEm      enemy work
    pP_ptr   eye part (part 4)
 */
static VOID Em31_core_me_mv(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    dispatches on Me_r_0 through Em31_core_me_sa_tbl

    pEm      enemy work
    pP_ptr   eye part (part 4)
 */
static VOID Em31_core_me_sa(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    eye morph state 0: does nothing

    pEm      unused
    pP_ptr   unused
 */
static VOID Em31_core_mv00(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    eye morph state 1 (set on damage): raises the part's morph weight to 0x1000, picks a
    random eye destination, lowers the weight back to 0, centres the eye and returns to
    state 0

    pEm      enemy work
    pP_ptr   eye part (part 4)
 */
static VOID Em31_core_mv01(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    eye morph state 2 (set at death): raises the morph weight to 0xC00, then swings it
    down and up by 500 per frame, four frames each way. picks a new random eye
    destination on every call, including while rising

    pEm      enemy work
    pP_ptr   eye part (part 4)
 */
static VOID Em31_core_mv02(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    rebuilds pEm->M and composes the matrices along parts 0, 1, 2, 4, 5, 6 (right hand)

    pEm   enemy work
    pM    receives the hand matrix
 */
static VOID Em31_hand(ENEMY_WORK* pEm, MATRIX* pM);

/*
    as Em31_hand along parts 0, 1, 2, 9, 10, 11 (left hand)

    pEm   enemy work
    pM    receives the hand matrix
 */
static VOID Em31_hand_left(ENEMY_WORK* pEm, MATRIX* pM);

#endif      // EM31_H
