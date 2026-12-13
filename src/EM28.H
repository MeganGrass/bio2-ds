/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\EM28.H
 */

#ifndef EM28_H
#define EM28_H

#include "TYPES.H"

#include "EM_SUB.H"
#include "JOINT.H"

// overlay entry names: EM2800 (OVL_2B) and EM2801
#ifdef OVL_2B
#define EM_MAIN     Em228
#define PLDAMEGE_EM Pldamege_Em228
#define PLDIE_EM    Pldie_Em228
#else
#define EM_MAIN     Em128
#define PLDAMEGE_EM Pldamege_Em128
#define PLDIE_EM    Pldie_Em128
#endif

#define EM28_PARTS_BE_MANUAL_XFORM 0x0040   // PARTS_W.Be_flg: Workm is kept (PARTS_BE_KEEP_WORKM); part 9, which Em28_ude moves by hand
#define EM28_PARTS_BE_FIXED_ROT    0x0200   // no rotation matrix is built (PARTS_BE_NO_ROTMATRIX); parts 10-12 from Em28_dm00 until Em28_ude
#define EM28_PARTS_BE_SELF_SCALE   0x0400   // scaled by its own Size_x/y/z (PARTS_BE_SCALE_SIZE); while parts grow
#define EM28_PARTS_BE_PARENT_SCALE 0x0800   // Workm offset scaled by the parent's Size_x/y/z; follower parts of a growing chain
#define EM28_PARTS_BE_AXIS_SCALE   0x2000   // scaled by Size_x/y/z along world axes (PARTS_BE_WORLD_SCALE); arm debris and death collapse
#define EM28_PARTS_BE_SPIT_GROW    0x4000   // not drawn (PARTS_BE_NO_DRAW); part 2 from Em28_Init, parts 4 and 13-15 until Em28_mv08 grows them

#define EM28_EF_ARM_LOST     0x0001   // EM28_FREE.Etc_flg: Em28_ude: arm just severed, starts the regrow effect
#define EM28_EF_ARM_REGROW   0x0002   // Em28_ude: regrow effect running
#define EM28_EF_SHRINK_DONE  0x0008   // Em28_mv08: head shape finished shrinking
#define EM28_EF_GROW_16Y     0x0010   // Em28_mv08: part 16 Y growth finished
#define EM28_EF_GROW_16XZ    0x0020   // Em28_mv08: part 16 X/Z growth finished
#define EM28_EF_GROW_18Y     0x0040   // Em28_mv08: part 18 Y growth finished
#define EM28_EF_GROW_18XZ    0x0080   // Em28_mv08: part 18 X/Z growth finished
#define EM28_EF_BREATH       0x0100   // breathing morph of part 1 active
#define EM28_EF_KNOCKBACK    0x0200   // Em28_dm00: knockback slide in progress
#define EM28_EF_SPAWNED      0x0400   // Em28_mv06: enemy slot 3 already cleared for the offspring
#define EM28_EF_KNOCKBACK2   0x1000   // Em28_dm01/Em28_dm02: flinch in progress
#define EM28_EF_DIE_RESTORE  0x2000   // Em28_Die: death resumes the saved routine instead of dying
#define EM28_EF_NECK_LOCK    0x4000   // EM_MAIN skips the neck turn

#define TYPE_28_NORMAL  0  // Type: Em28_Move_type00; spawned with it, grows in first (Em28_mv08); also stored once a TYPE_28_WALK work has started
#define TYPE_28_WALK    1  // Type & EM_TYPE_SUB_MASK: starts walking, no grow-in (any other value starts in Routine_1 8)

#define EM28_R1_IDLE       0  // Routine_1 of EM_R0_MOVE: motion 0 (Em28_mv00)
#define EM28_R1_WALK       1  // walk (Em28_mv01)
#define EM28_R1_TURN       2  // turn around (Em28_mv02)
#define EM28_R1_SWIPE      3  // arm swipe (Em28_mv03)
#define EM28_R1_MOTION2    4  // motion 2 (Em28_mv04)
#define EM28_R1_MOTION3    5  // motion 3 (Em28_mv05)
#define EM28_R1_SPAWN      6  // spawn enemy 0x27 (Em28_mv06)
#define EM28_R1_MOTION10   7  // motion 10 (Em28_mv07)
#define EM28_R1_GROW_IN    8  // start-up growth (Em28_mv08)
#define EM28_R1_BACK_WALK  9  // backward walk (Em28_mv09)

#define EM28_MOVE_LOOP     1  // Routine_2 of Em28_mv00-mv02, mv09: after the setup
#define EM28_SWIPE_PLAY    1  // Routine_2 of Em28_mv03: swiping
#define EM28_SWIPE_UNUSED  2  // Em28_mv03 case no code stores
#define EM28_MOTION_PLAY   1  // Routine_2 of Em28_mv04, mv05, mv07: playing the motion
#define EM28_SPAWN_PLAY    1  // Routine_2 of Em28_mv06: spawning
#define EM28_SPAWN_END     2  // Em28_mv06 case no code stores

#define EM28_GROW_TWITCH_WAIT  1  // Routine_2 of Em28_mv08: pause between twitches
#define EM28_GROW_TWITCH       2  // twitch
#define EM28_GROW_HOLD         3  // holds before growing
#define EM28_GROW_BODY         4  // grows the parts
#define EM28_GROW_END          5  // starts walking

#define EM28_ARMLOSS_DETACH       1  // Routine_2 of Em28_dm00: detaching motion
#define EM28_ARMLOSS_STAGGER      2  // staggers about
#define EM28_ARMLOSS_REGROW_INIT  3  // starts motion 11
#define EM28_ARMLOSS_REGROW       4  // motion 11
#define EM28_ARMLOSS_RECOVER      5  // motion 3
#define EM28_FLINCH_PLAY          1  // Routine_2 of Em28_dm01, Em28_dm02: motion 6
#define EM28_FLINCH_PLAY2         2  // Em28_dm02: motion 10

#define EM28_DIE_FALL      1  // Routine_2 of Em28_die00: death motion
#define EM28_DIE_COLLAPSE  2  // flattens
#define EM28_DIE_SPAWN     3  // hides the parts, spawns enemy 0x27
#define EM28_DIE_TWITCH    4  // twitches part 1
#define EM28_DIE_DONE      5  // finished

#define EM28_PLDM_PLAY       1  // Routine_2 of Em28_pldm00: playing
#define EM28_PLDM_SLIDE      1  // Routine_2 of Em28_pldm01: sliding
#define EM28_PLDM_RISE_INIT  2  // starts motion 2
#define EM28_PLDM_RISE       3  // motion 2
#define EM28_PLDM_END        4  // returns to PL_R0_MOVE

typedef struct EM28_FREE
{
    USHORT Ko_timer;    // frames until the spawn (EM28_R1_SPAWN) may start again
    USHORT Re_timer;    // frames the player has been over 0x400 off the facing; high enough starts the turn-around
    UCHAR Kudure_t;     // countdown from a random start; no code acts on it
    UCHAR At_timer;     // frames until the arm swipe may start again, 15 after one
    USHORT Etc_flg;     // EM28_EF_*
    SCHAR Ude_life;     // arm hit points, 6 at the start; 0 severs the arm
    UCHAR Iki_timer;    // breathing step, index into Em28_iki
    SCHAR Dm_cnt;       // damage-reaction counter in bits 0-6; bit 7 set while a reaction runs
    UCHAR Mg_rout0;     // Em28_mgdm step: 0 idle, 1 start, 2 running
    SCHAR Mg_timer0;    // Em28_mgdm step counter
    SHORT Mg_dir;       // Em28_mgdm effect direction, taken from Direction_ck at the start
    UCHAR Fire_c;       // frames until weapon 16 may spawn another Em28_firedm effect, 45 after one
} EM28_FREE;

typedef struct EM28_P_FREE
{
    UCHAR Ude_rout0;    // Em28_ude step, 0-9
} EM28_P_FREE;

/*
    per-frame update: sets the route point toward the player; then, unless
    STOP_EM is set, counts down the timers, runs the Routine_0 handler and the
    eye, breathing, effect and arm updates, turns the neck toward the player,
    places the collision boxes and pushes the enemy out of other enemies

    pEm    enemy work
 */
VOID EM_MAIN(ENEMY_WORK* pEm);

/*
    pTafter_func callback: applies and draws the joint mesh

    pEm    enemy work
 */
static VOID Em28_after(ENEMY_WORK* pEm);

/*
    first-frame setup: Life 600 (easy mode: 450 with SYS_WESTERN_VER, else 400),
    collision boxes, part scales, handlers and the after-draw callback. Type &
    EM_TYPE_SUB_MASK == TYPE_28_WALK starts walking (EM28_R1_WALK) with breathing;
    any other Type shrinks the parts, sets EM_TYPE_SCE_FLG and starts
    EM28_R1_GROW_IN

    pEm    enemy work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em28_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs the Em28_Move_type entry for Type & EM_TYPE_MOVE_MASK

    pEm    enemy work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em28_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs the Routine_1 branch check, then the movement handler for the
    Routine_1 that results

    pEm    enemy work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em28_Move_type00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    as Em28_Move_type00 with the type-1 tables, which are empty

    pEm    enemy work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em28_Move_type01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    always switches to walking (EM28_R1_WALK); the two Goto00_ck results are
    discarded

    pEm    enemy work
 */
static VOID Em28_mv00_br(ENEMY_WORK* pEm);

/*
    plays motion 0 from a random frame; never dispatched, since
    Em28_mv00_br has already switched to EM28_R1_WALK

    pEm    enemy work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em28_mv00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    from walking, picks the next action; later tests override earlier ones.
    turn-around (2): player within 6000 and over 0x4C8 off the facing, with
    Re_timer above 60. spawn (6): Ko_timer 0, under 5 enemies, the point 2000
    ahead clear. arm swipe (3): player ahead within 3500, its Damage_cnt and
    At_timer 0. backward walk (9): player ahead within 2000. also counts
    Re_timer while the player is over 0x400 off, and Kudure_t down

    pEm    enemy work
 */
static VOID Em28_mv01_br(ENEMY_WORK* pEm);

/*
    walks forward with root motion, turning toward the route point while
    Spd_x is above 10; adds 50 to Spd_x while outside the current camera cut's
    quad

    pEm    enemy work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em28_mv01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty

    pEm    enemy work
 */
static VOID Em28_mv02_br(ENEMY_WORK* pEm);

/*
    turn-around: plays motion 8 while turning away from the player, then adds
    a half turn to the facing and walks. sets DIE_RESTORE (a hit clears it,
    see Em28_Damage); meanwhile keeps Dm_cnt set and Ude_life at 1 or more

    pEm    enemy work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em28_mv02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty

    pEm    enemy work
 */
static VOID Em28_mv03_br(ENEMY_WORK* pEm);

/*
    arm swipe: aims during the early frames (walks on if the player gets
    away) and on frames 54-75 hits once if an arm part reaches the player: 30
    damage, the player goes to the enemy-damage or death routine, with
    vibration, sound and effects. turns 0x400 when the motion ends. meanwhile
    keeps Dm_cnt set, Ude_life at 1 or more and At_timer at 15

    pEm    enemy work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em28_mv03(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty

    pEm    enemy work
 */
static VOID Em28_mv04_br(ENEMY_WORK* pEm);

/*
    plays motion 2 with its root motion, then switches to EM28_R1_MOTION3

    pEm    enemy work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em28_mv04(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty

    pEm    enemy work
 */
static VOID Em28_mv05_br(ENEMY_WORK* pEm);

/*
    plays motion 3 with its root motion, then walks (EM28_R1_WALK)

    pEm    enemy work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em28_mv05(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty

    pEm    enemy work
 */
static VOID Em28_mv06_br(ENEMY_WORK* pEm);

/*
    spawns up to three enemy 0x27 works (TYPE_27_EMERGE) at part 4 during motion 5
    (the first without checking the enemy count; this enemy's first spawn also
    frees the work in G.pEnemy[3]), then sets the spawn cooldown and walks, or swipes if
    the player is within 4000 with Damage_cnt 0. meanwhile keeps Dm_cnt set
    and Ude_life at 1 or more

    pEm    enemy work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em28_mv06(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty

    pEm    enemy work
 */
static VOID Em28_mv07_br(ENEMY_WORK* pEm);

/*
    plays motion 10 with its root motion, then walks (EM28_R1_WALK)

    pEm    enemy work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em28_mv07(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty

    pEm    enemy work
 */
static VOID Em28_mv08_br(ENEMY_WORK* pEm);

/*
    start-up sequence: waits for Sce_free0 bit 0, twitches, then grows the
    shrunken parts to full size while reducing the part 1 morph from 0x1000
    to 0 (breathing starts when it gets there), with effects; finally clears
    EM_TYPE_SCE_FLG and walks

    pEm    enemy work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em28_mv08(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    from the backward walk, picks the next action: walk when the player is
    beyond 3500 (overrides the rest), else swipe when the player is ahead
    (Damage_cnt and At_timer 0) with Timer0 under 30, or turn around when
    Re_timer is above 90 and the player is within 5000 and over 0x5F4 off the
    facing.
    Re_timer gains 2 a frame while the player is over 0x400 off

    pEm    enemy work
 */
static VOID Em28_mv09_br(ENEMY_WORK* pEm);

/*
    walks backwards at speed 10 for 130-161 frames, then walks forward; Spd_x
    stays below 11, so no turn toward the player happens

    pEm    enemy work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em28_mv09(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    hit effects for weapon numbers 10 and 16

    pEm    enemy work
 */
static VOID Em28_firedm(ENEMY_WORK* pEm);

/*
    hit effects for weapon number 11, also used by Em28_dm02 for 17

    pEm    enemy work
 */
static VOID Em28_ryudm(ENEMY_WORK* pEm);

/*
    hit effects for weapon number 9

    pEm    enemy work
 */
static VOID Em28_bomdm(ENEMY_WORK* pEm);

/*
    hit effects for weapon number 17

    pEm    enemy work
 */
static VOID Em28_bom2dm(ENEMY_WORK* pEm);

/*
    hit effects for weapon number 14 on several parts

    pEm    enemy work
    Flg    nonzero adds two more effects
 */
static VOID Em28_spdm(ENEMY_WORK* pEm, UCHAR Flg);

/*
    while Mg_rout0 is set (weapon numbers 5 and 6), spawns four effects a
    frame for four frames (one more on the first) along a line from the enemy
    in the direction Mg_dir saved at the start

    pEm    enemy work
 */
static VOID Em28_mgdm(ENEMY_WORK* pEm);

/*
    damage routine (Routine_1 = weapon number). first call: hit effects, arm
    damage (the arm points reach 0 only with the player on one side) and
    DIE_RESTORE cleared. if Dm_cnt is set, the saved routine is restored and
    carries on with no new reaction. otherwise, or when the restored routine
    is itself a damage routine, runs Em28_dm00 if the arm points are 0, else
    the Em28_dm entry for the weapon and Damage_no

    pEm    enemy work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em28_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    arm-loss reaction: detaches the arm and staggers about for 180 frames,
    then signals the regrowth, plays motions 11 and 3 and walks with 6 arm
    points again

    pEm    enemy work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em28_dm00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    arm sequence, called every frame: after ARM_LOST the arm falls and
    bounces, flattens and fades; once part 9's Timer0 reads 255, parts 12
    down to 9 grow back one at a time

    pEm       enemy work
    pP_ptr    arm part, part 9
 */
static VOID Em28_ude(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    flinch: plays motion 6 with its root motion, then walks

    pEm    enemy work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em28_dm01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    heavy flinch (weapon numbers 11, 14 and 17): motion 6, then effects and
    motion 10, then walks; 14 also repeats the Em28_spdm effects. sets
    KNOCKBACK2 and, unlike Em28_dm01, never clears it

    pEm    enemy work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em28_dm02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    death routine: with DIE_RESTORE set, puts Life at 0 and carries on with
    the saved routine; otherwise runs Em28_die00

    pEm    enemy work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em28_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    death: marks the enemy dead, plays the death motion with weapon effects,
    then collapses (flattening the parts, shrinking the boxes, changing colour
    and shadow). finally hides every part but part 1, spawns enemy 0x27 works
    until the enemy count reaches 4, twitches part 1 for 500 frames and then
    stops the breathing animation

    pEm    enemy work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em28_die00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    calls the Em28_sce entry for Routine_1; the table is empty

    pEm    enemy work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em28_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty

    pEm    enemy work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em28_sce00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty; EM_R0_DEAD does nothing

    pEm    enemy work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em28_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player-side handler while held by this enemy: runs the
    Pldamage_Em28_tbl entry for Routine_1; both are Em28_pldm00

    pEm    player work
    Kan    joint table
    Seq    sequence table
 */
VOID PLDAMEGE_EM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    hit player: plays motion Routine_1 and its sound with root motion, then
    returns the player to PL_R0_MOVE

    pEm    player work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em28_pldm00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    backward slide of the player through two motions with decaying speed, then
    back to PL_R0_MOVE with neck rotation left disabled. not referenced

    pEm    player work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em28_pldm01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    calls the Pldie_Em28_tbl entry for Routine_1; the table is empty

    pEm    player work
    Kan    joint table
    Seq    sequence table
 */
VOID PLDIE_EM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    eases the eye texture offsets (v within 3, u within 15) toward their
    targets and shifts the listed polygons of part pP_ptr by this frame's
    change

    pEm       enemy work
    pP_ptr    part whose polygons move, part 1
 */
static VOID Em28_core_me_mv(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

#endif      // EM28_H
