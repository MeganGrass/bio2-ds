/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\EM2E.H
 */

#ifndef EM2E_H
#define EM2E_H

#include "TYPES.H"

#include "EM_SUB.H"
#include "PLAYER.H"

// light hit reaction: table entries 4-7 of em2e_dmg_tbl, run by Em2e_dmg_gnml and Em2e_dmg_fire
#ifdef LOCALE_JA_JP
#define EM2E_DMG_LIGHT  Em2e_dmg_ftl
#else
#define EM2E_DMG_LIGHT  Em2e_dmg_nml
#endif

// entry point and player-damage / player-death callbacks of the overlay
#ifdef OVL_31
#define EM_MAIN      Em22e
#define PLDAMEGE_EM  Pldamage_Em22e
#define PLDIE_EM     Pldie_Em22e
#else
#define EM_MAIN      Em12e
#define PLDAMEGE_EM  Pldamage_Em12e
#define PLDIE_EM     Pldie_Em12e
#endif

#define TYPE_2E_WAIT      2         // Type sub-type, with EM_TYPE_SCE_FLG: idles until Sce_free0
#define TYPE_2E_FALL      4         // starts in Em2e_Mv_fall, falls when a target is near; no room spawns it
#define TYPE_2E_FALL_SCE  5         // starts in Em2e_Mv_fall, falls on Sce_free0; no room spawns it
#define TYPE_2E_GAS       6         // starts in Em2e_Mv_gas
#define TYPE_2E_3HANDS    (1 << 4)  // Type: spawns three hands instead of four
#define TYPE_2E_OPT_MASK  0xF0      // Type bits 4-7, spawn options, cleared by Em2e_Init; rooms set only TYPE_2E_3HANDS

#define EM2E_SEQ_EV0      0x00010000    // frame word, event 0: arm hit test, poison cloud, neck snap on the player, death hand request 0x41
#define EM2E_SEQ_EV1      0x00020000    // frame word, event 1: arm strike recoil test, breath end, neck snap blood, fall-to-walk
#define EM2E_SEQ_EV2      0x00040000    // frame word, event 2: neck snap, second blood on the player

#define EM2E_R1_WAIT      0   // Routine_1 of EM_R0_MOVE: wait for a target (Em2e_Mv_taiki)
#define EM2E_R1_WALK      1   // walk (Em2e_Mv_walk)
#define EM2E_R1_REVERSE   2   // turn the body round (Em2e_Mv_reverse)
#define EM2E_R1_TURN      3   // turn (Em2e_Mv_turn)
#define EM2E_R1_STRIKE    4   // arm strike (Em2e_Mv_struck)
#define EM2E_R1_POISON    5   // poison breath (Em2e_Mv_poison)
#define EM2E_R1_NECK      6   // neck grab (Em2e_Mv_neck)
#define EM2E_R1_OPEN      7   // open the flower (Em2e_Mv_open)
#define EM2E_R1_FALL      8   // drop from above (Em2e_Mv_fall)
#define EM2E_R1_GAS       9   // swell and shrink (Em2e_Mv_gas)
#define EM2E_R1_CATCH     10  // catch and bite (Em2e_Mv_catch)
#define EM2E_R1_SCE_OPEN  11  // scripted opening (Em2e_Mv_0b)

#define EM2E_WAIT_WATCH      1  // Routine_2 of Em2e_Mv_taiki: watching
#define EM2E_WAIT_WAKE       2  // target seen, delay
#define EM2E_WALK_STEP       1  // Routine_2 of Em2e_Mv_walk: walking
#define EM2E_WALK_PRESS_SET  2  // start pressing on
#define EM2E_WALK_PRESS      3  // pressing on
#define EM2E_REV_PLAY        1  // Routine_3 of the reversal steps: playing
#define EM2E_TURN_STEP       1  // Routine_2 of Em2e_Mv_turn: turning
#define EM2E_STRIKE_SWING    1  // Routine_2 of Em2e_Mv_struck: swinging (Em2e_Mv_struck001)
#define EM2E_STRIKE_RECOIL   2  // recoil (Em2e_Mv_struck002)
#define EM2E_RECOIL_PLAY     1  // Routine_3 of Em2e_Mv_struck002: playing
#define EM2E_POISON_BREATH   1  // Routine_2 of Em2e_Mv_poison: breathe (Em2e_Mv_poison10)
#define EM2E_POISON_OPEN     2  // open the flower, then breathe (Em2e_Mv_poison20)
#define EM2E_POISON_END      3  // Em2e_Mv_poison30; nothing stores it
#define EM2E_BREATH_DONE     1  // Routine_3 of Em2e_Mv_poison10: cloud out
#define EM2E_OPEN_SPRAY      1  // Routine_3 of Em2e_Mv_poison20: spray
#define EM2E_OPEN_WAIT       2  // wait for the flower

#define EM2E_NECK_KILL     1  // Routine_2 of Em2e_Mv_neck: finisher (Em2e_Mv_neck10)
#define EM2E_NECK_SNAP     2  // neck snap (Em2e_Mv_neck20)
#define EM2E_NECK_PULL     1  // Routine_3 of Em2e_Mv_neck00: pulling the player in
#define EM2E_KILL_PLAY0    1  // Routine_3 of Em2e_Mv_neck10: first motion
#define EM2E_KILL_PLAY1    2  // second motion
#define EM2E_SNAP_PLAY     1  // Routine_3 of Em2e_Mv_neck20: snapping
#define EM2E_SNAP_AFTER    2  // holding after it
#define EM2E_FALL_DROP     1  // Routine_2 of Em2e_Mv_fall: falling (Em2e_Mv_fall10)
#define EM2E_FALL_LAND     2  // landing (Em2e_Mv_fall20)
#define EM2E_DROP_FALLING  1  // Routine_3 of Em2e_Mv_fall10: falling
#define EM2E_LAND_IMPACT   1  // Routine_3 of Em2e_Mv_fall20: impact
#define EM2E_LAND_RISE     2  // rising
#define EM2E_GAS_SWELL     1  // Routine_2 of Em2e_Mv_gas: growing
#define EM2E_GAS_SHRINK    2  // shrinking
#define EM2E_OPEN_PLAY     1  // Routine_2 of Em2e_Mv_open: opening

#define EM2E_CATCH_HOLD     1  // Routine_2 of Em2e_Mv_catch: hold and bite (Em2e_Mv_catch10)
#define EM2E_CATCH_RELEASE  2  // release (Em2e_Mv_catch20)
#define EM2E_CATCH_PULL     1  // Routine_3 of Em2e_Mv_catch00: pulling in
#define EM2E_HOLD_WAIT      1  // Routine_3 of Em2e_Mv_catch10: wait before the bites
#define EM2E_HOLD_BITE_SET  2  // kill, or start biting
#define EM2E_HOLD_BITE      3  // biting
#define EM2E_RELEASE_PLAY   1  // Routine_3 of Em2e_Mv_catch20: playing
#define EM2E_SCEOPEN_OPEN   1  // Routine_2 of Em2e_Mv_0b: opening (Em2e_Mv_0b10)
#define EM2E_SHUT_SET       1  // Routine_3 of Em2e_Mv_0b00: set up
#define EM2E_SCEOPEN_PLAY   1  // Routine_3 of Em2e_Mv_0b10: opening
#define EM2E_SCEOPEN_HOLD   2  // wait for Sce_free0

#define EM2E_DMGFTL_PLAY  1  // Routine_2 of Em2e_dmg_ftl: playing
#define EM2E_ACID_DONE    1  // Routine_3 of Em2e_dmg_H2SO4 (ja-jp): effects made
#define EM2E_DIE_PLAY     1  // Routine_2 of the deaths: death motion started

#define EM2E_PLDM_PULL      0  // player Routine_1 in PLDAMEGE_EM: pulled in (Em2e_Pl_dmg00)
#define EM2E_PLDM_HELD      1  // held (Em2e_Pl_dmg10)
#define EM2E_PLDM_RELEASE   2  // released (Em2e_Pl_dmg20)
#define EM2E_PULL_PLAY      1  // player Routine_2 of Em2e_Pl_dmg00: playing
#define EM2E_HELD_IDLE      1  // player Routine_2 of Em2e_Pl_dmg10: hanging
#define EM2E_HELD_BITE      2  // bitten; stored by Em2e_Mv_catch10
#define EM2E_HELD_BITE_RUN  1  // player Routine_3 of Em2e_Pl_dmg10: bite running
#define EM2E_FREED_PLAY     1  // player Routine_2 of Em2e_Pl_dmg20: playing
#define EM2E_PLDIE_PULL     0  // player Routine_1 in PLDIE_EM: pulled in (Em2e_Pl_die00)
#define EM2E_PLDIE_FINISH   1  // neck-grab finisher (Em2e_Pl_die10)
#define EM2E_PLDIE_SNAP     2  // neck snap (Em2e_Pl_die20)
#define EM2E_DIE0_PLAY      1  // player Routine_2 of Em2e_Pl_die00: playing
#define EM2E_DIE1_PLAY0     1  // player Routine_2 of Em2e_Pl_die10: first motion
#define EM2E_DIE1_PLAY1     2  // second motion
#define EM2E_DIE2_PLAY      1  // player Routine_2 of Em2e_Pl_die20: playing
#define EM2E_DIE2_DONE      2  // nothing stores it

typedef struct EM2E_HITSIZE
{
    USHORT No;    // body part to hit-test (Arm_ck_main)
    SHORT R;      // hit radius of that part
} EM2E_HITSIZE;

typedef struct EM2E_HAND
{
    UCHAR No;    // followed part; the spawned hand's Type is No + TYPE_2F_PART_OFS
    UCHAR Att;   // copied to the hand's EM2F_FREE.Att
    SHORT Fx;    // copied to the hand's Set_fx
    SHORT Fy;    // copied to the hand's Set_fy
    SHORT Fz;    // copied to the hand's Set_fz
} EM2E_HAND;

/*
    per-frame entry point (skipped while StopFlag(STOP_EM)): clears the hand request, counts down
    Damage_cnt and No_fire, runs the Routine_0 handler, then spark effects, enemy and room
    collision, part matrices and the Stay counter (frames at an unchanged x/z)

    pEm   enemy work
 */
VOID EM_MAIN(ENEMY_WORK *pEm);

/*
    Routine_0 EM_R0_INIT: picks Routine_1 from Type, clears the private work area, rolls life
    (lowered by 20 in easy mode, else 50, if COMMON_FLG_164 is set), sets the collision box,
    tries to spawn four hands (id 0x2F; three with TYPE_2E_3HANDS), installs the player
    callbacks and sets the shadow and, except for TYPE_2E_GAS, the start motion

    pEm   enemy work
    Kan   kan data
    Seq   sequence table
 */
static VOID Em2e_Init(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    Routine_0 EM_R0_MOVE: counts down the cooldowns, picks the target, runs the Routine_1
    movement, the hand-attack check, the flower, neck turn and petal pose, saves the routine
    numbers, drops Twins_flg when the twin's life is negative and clears ROOM_EF_05 while the
    player's life is above 0

    pEm   enemy work
    Kan   kan data
    Seq   sequence table
 */
static VOID Em2e_Move(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    movement EM2E_R1_WAIT, idle (TYPE_2E_WAIT first waits for Sce_free0): waits for a living
    target within 10000, then walks 30 frames later; also checks for the mouth-open switch and
    fire death

    pEm   enemy work
    Kan   kan data
    Seq   sequence table
 */
static VOID Em2e_Mv_taiki(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    when Die_cnt is exactly 0x8000 and the player is alive: starts the fire death (Routine_0
    EM_R0_DIE, Routine_1 ITEM_10), or goes straight to the dead state if Sick_flg is set

    pEm   enemy work
 */
static VOID Fire_die_ck(ENEMY_WORK *pEm);

/*
    movement EM2E_R1_WALK, walk toward the target along a Root_ck route (TYPE_2E_WAIT first
    waits for Sce_free0). when Stick_cnt is 0 it turns without moving for 90 frames with No_atck
    held at 0, then walks again; Stay over 120 in the moving step switches to the turn movement

    pEm   enemy work
    Kan   kan data
    Seq   sequence table
 */
static VOID Em2e_Mv_walk(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    shared tail of walk and turn: plays sequence sounds, starts a reversal when the target is
    within 3000 and behind and No_rev is 0, goes idle if the target is dead, then runs the
    attack, mouth-open and fire-death checks

    pEm   enemy work
 */
static VOID Mv_walk00(ENEMY_WORK *pEm);

/*
    may start an attack movement from range and facing: neck grab (6) on a main player at 0
    life, catch (10), arm strike (4) or poison breath (5). nothing for a dead target; while
    ROOM_EF_07 is set it only holds No_atck and No_catch at 30. while ROOM_EF_05 is set, an
    unreversed enemy targeting the main player (Die_cnt bit 15 clear) can only neck grab, and
    nothing is started while a linked twin is unreversed

    pEm   enemy work
 */
static VOID Em2e_atck_ck(ENEMY_WORK *pEm);

/*
    movement EM2E_R1_REVERSE, reversal: runs Em2e_Mv_rev00 while Routine_2 is RNO_INIT, else
    Em2e_Mv_rev10 (nothing in EM2E.C enters this movement with Routine_2 nonzero)

    pEm   enemy work
    Kan   kan data
    Seq   sequence table
 */
static VOID Em2e_Mv_reverse(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    plays the moving reversal motion, offsetting the collision box against the x speed, and runs
    the reversal finish when the motion ends

    pEm   enemy work
    Kan   kan data
    Seq   sequence table
 */
static VOID Em2e_Mv_rev00(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    reversal finish: toggles Rev_flg, mirrors the collision box offset, sets No_rev, goes to
    walking, may switch to mouth-open or (at random, if the target's Routine_0 is PL_R0_MOVE and
    Routine_1 is PL_R1_MV_RUN) to poison breath, and zeroes No_poison, No_atck and No_catch

    pEm   enemy work
 */
static VOID Mv_rev00_0(ENEMY_WORK *pEm);

/*
    reversal on motion 5, sliding the collision box 43 per frame; at the end sets a random
    No_atck, which the reversal finish then zeroes

    pEm   enemy work
    Kan   kan data
    Seq   sequence table
 */
static VOID Em2e_Mv_rev10(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    movement EM2E_R1_TURN, used when walking stays stuck: rotates away from the target side by 6
    per frame for 171 frames (about a quarter turn) without translating, then walks; runs the
    walk tail every frame

    pEm   enemy work
    Kan   kan data
    Seq   sequence table
 */
static VOID Em2e_Mv_turn(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    movement EM2E_R1_STRIKE, arm strike attack: runs the Routine_2 step, then checks for fire
    death

    pEm   enemy work
    Kan   kan data
    Seq   sequence table
 */
static VOID Em2e_Mv_struck(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    starts the arm strike: motion 2, Dmg_point 15, zero x/z speed, sets ROOM_EF_06, clears the
    hit flag (Timer2)

    pEm   enemy work
    Kan   kan data
    Seq   sequence table
 */
static VOID Em2e_Mv_struck000(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    advances the strike with its motion speed. EM2E_SEQ_EV0 frames test the arm hit boxes until
    one hits; EM2E_SEQ_EV1 clears ROOM_EF_06, bumps both hand cooldowns and switches to step
    EM2E_STRIKE_RECOIL if part 0x11 or 0x17 hits room collision. ends the strike when the motion
    ends. the target turn tests here discard their results

    pEm   enemy work
    Kan   kan data
    Seq   sequence table
 */
static VOID Em2e_Mv_struck001(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    ends an arm strike: random No_atck and No_poison, No_catch 15 if it hit (else 0), restores
    the collision box offset, walks, then runs the mouth-open check

    pEm   enemy work
 */
static VOID Mv_struck001_0(ENEMY_WORK *pEm);

/*
    follow-up strike on motion 6 after the arm hits room collision: moves with the motion speed,
    tests the arm hit boxes on EM2E_SEQ_EV0 frames and ends the strike with the motion

    pEm   enemy work
    Kan   kan data
    Seq   sequence table
 */
static VOID Em2e_Mv_struck002(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    movement EM2E_R1_POISON, poison breath: runs the Routine_2 step

    pEm   enemy work
    Kan   kan data
    Seq   sequence table
 */
static VOID Em2e_Mv_poison(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    picks the poison effect number (Poison_type, plus ESP_TYPE(0, 1) unless Id is 0x2E) and goes
    to step EM2E_POISON_BREATH; if the flower is not open (Flower_flg 0) it goes to step
    EM2E_POISON_OPEN and starts opening it

    pEm   enemy work
    Kan   not used
    Seq   not used
 */
static VOID Em2e_Mv_poison00(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    open-flower breath: spawns the poison cloud at part 11 on EM2E_SEQ_EV0 and ends the
    attack on a later frame with EM2E_SEQ_EV1

    pEm   enemy work
    Kan   kan data
    Seq   sequence table
 */
static VOID Em2e_Mv_poison10(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    closed-flower breath: once the flower has opened, spawns the cloud at part 11 and starts
    closing it; ends the attack when it has closed

    pEm   enemy work
    Kan   kan data
    Seq   sequence table
 */
static VOID Em2e_Mv_poison20(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    ends the breath: No_poison = 60 plus a random extra, zeroes x/z speed and walks

    pEm   enemy work
    Kan   not used
    Seq   not used
 */
static VOID Em2e_Mv_poison30(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    movement EM2E_R1_NECK, neck grab: runs the Routine_2 step and holds both hand cooldowns at 1

    pEm   enemy work
    Kan   kan data
    Seq   sequence table
 */
static VOID Em2e_Mv_neck(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    puts the player into its grabbed-death state, then turns it to face the enemy and pulls it
    in until L_pl is 1500 or less; goes to step EM2E_NECK_KILL once both are done

    pEm   enemy work
    Kan   kan data
    Seq   sequence table
 */
static VOID Em2e_Mv_neck00(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    neck-grab finisher: turns round if Rev_flg is set, closes the flower, sets the player's base
    position and facing, flags game over with death blood, queues vibration and plays motions
    8 and 9, then goes to the neck snap

    pEm   enemy work
    Kan   kan data
    Seq   sequence table
 */
static VOID Em2e_Mv_neck10(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    neck snap: on the EM2E_SEQ_EV* frames hides player part 8 (and 15-18 for Claire), adds
    blood, sound and vibration; afterwards loops motion 0 with the flower fully open

    pEm   enemy work
    Kan   kan data
    Seq   sequence table
 */
static VOID Em2e_Mv_neck20(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    movement EM2E_R1_OPEN: opens the flower with occasional blood; once fully open, walks again
    and clears DAMAGE_CNT_HOLD

    pEm   enemy work
    Kan   kan data
    Seq   sequence table
 */
static VOID Em2e_Mv_open(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    movement EM2E_R1_FALL, drop from above: runs the Routine_2 step and holds both hand
    cooldowns at 1

    pEm   enemy work
    Kan   kan data
    Seq   sequence table
 */
static VOID Em2e_Mv_fall(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    waits with the neck disabled, facing the target; starts the fall on Sce_free0 for
    TYPE_2E_FALL_SCE, otherwise when a living target is within 4000

    pEm   enemy work
    Kan   not used
    Seq   not used
 */
static VOID Em2e_Mv_fall00(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    falls with y speed growing from 0xF0 (plus 0x50 per frame, capped at 0x280) until Pos_y
    reaches Ground, then lands with a sound

    pEm   enemy work
    Kan   not used
    Seq   not used
 */
static VOID Em2e_Mv_fall10(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    re-enables the neck, plays the current motion and then motion 12 reversed, both at two steps
    per frame; EM2E_SEQ_EV1 returns to walking

    pEm   enemy work
    Kan   kan data
    Seq   sequence table
 */
static VOID Em2e_Mv_fall20(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    movement EM2E_R1_GAS: sets Sick_flg, holds the flower at 0x60 and pulses the model Size
    between 0x1000 and 0x1100 by 4 per frame; holds both hand cooldowns and checks for fire
    death

    pEm   enemy work
    Kan   kan data
    Seq   sequence table
 */
static VOID Em2e_Mv_gas(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    movement EM2E_R1_CATCH, catch: runs the Routine_2 step and holds both hand cooldowns at 1

    pEm   enemy work
    Kan   kan data
    Seq   sequence table
 */
static VOID Em2e_Mv_catch(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    puts the player into its enemy-held state, closes the flower (saving Flower_flg) and turns
    the player toward this enemy until the grab motion ends, then sets the player's Cdir_y to the
    enemy's, half a turn off unless Rev_flg is set, and goes to the hold

    pEm   enemy work
    Kan   kan data
    Seq   sequence table
 */
static VOID Em2e_Mv_catch00(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    hold loop of bite cycles, each calling Pl_life_down(20) (which may scale it); Gacha_ch input
    counts down Timer0 to break free. Catch_cnt starts with 3 and the release comes as it
    reaches 0, before a third bite, so at most two bites happen. a bite that leaves the player at
    0 life sets ROOM_EF_05; if it is set and Rev_flg is 0 when the next bite is due, the neck
    snap and game over replace it. a killing bite starts the player's death and goes to the
    release step

    pEm   enemy work
    Kan   kan data
    Seq   sequence table
 */
static VOID Em2e_Mv_catch10(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    plays the release motion with the saved Flower_flg restored; at its end walks again, sets
    attack cooldowns and clears ROOM_EF_07

    pEm   enemy work
    Kan   kan data
    Seq   sequence table
 */
static VOID Em2e_Mv_catch20(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    movement EM2E_R1_SCE_OPEN: runs the Routine_2 step

    pEm   enemy work
    Kan   kan data
    Seq   sequence table
 */
static VOID Em2e_Mv_0b(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    poses motion 12 once, played reversed, and waits until COMMON_FLG_95 is set

    pEm   enemy work
    Kan   kan data
    Seq   sequence table
 */
static VOID Em2e_Mv_0b00(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    plays motion 12 reversed (sending hand request 4 for up to the first 0x33 frames), then loops
    motion 0 until Sce_free0 is set, then walks with No_poison 45

    pEm   enemy work
    Kan   kan data
    Seq   sequence table
 */
static VOID Em2e_Mv_0b10(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    Routine_0 EM_R0_DAMAGE: runs the damage-type routine, the hand-attack check, the flower,
    neck turn and petal pose

    pEm   enemy work
    Kan   kan data
    Seq   sequence table
 */
static VOID Em2e_Damage(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    normal hit reaction: hand request 6 (unless Sick_flg), blood (not for Routine_1 ITEM_01) and
    a hit sound (not for Routine_1 ITEM_16), then at once resumes the saved routine in Routine_0
    EM_R0_MOVE, or walks if the saved Routine_1 was EM2E_R1_WAIT

    pEm   enemy work
    Kan   kan data
    Seq   sequence table
 */
static VOID Em2e_dmg_nml(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    knockback hit reaction: plays a knockback motion chosen by Cdir_ck against the player, with
    blood, sound 11 and hand request 6, then walks. with Sick_flg set it is just the normal
    reaction

    pEm   enemy work
    Kan   kan data
    Seq   sequence table
 */
static VOID Em2e_dmg_ftl(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    combo hit reaction: hand request 6 (unless Sick_flg), one random blood mark (two for
    Routine_1 ITEM_18) and a hit sound, then resumes the saved routine numbers

    pEm   enemy work
    Kan   not used
    Seq   not used
 */
static VOID Em2e_dmg_combo(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    gnml hit reaction: adds a type-2 blood effect on part 11 or 5 while Routine_2 is RNO_INIT,
    then the light reaction (the normal one, the knockback one with LOCALE_JA_JP)

    pEm   enemy work
    Kan   kan data
    Seq   sequence table
 */
static VOID Em2e_dmg_gnml(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    spawns max effects of the given blood type on consecutive fire_rnd_tbl parts from a random
    start of 0-7

    pEm    enemy work
    type   blood_id_tbl index
    max    number of effects
 */
static VOID Set_dmg_fire(ENEMY_WORK *pEm, ULONG type, LONG max);

/*
    fire hit reaction: adds six type-2 effects while Routine_2 is RNO_INIT, then the light
    reaction

    pEm   enemy work
    Kan   kan data
    Seq   sequence table
 */
static VOID Em2e_dmg_fire(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    acid hit reaction: the normal reaction, then a hand request addressed to one random hand of
    0-3 and two type-7 effects. with LOCALE_JA_JP the knockback reaction runs in place of the
    normal one, and the request and effects are made only while Routine_3 is RNO_INIT (it is
    then set to EM2E_ACID_DONE) or Sick_flg is set

    pEm   enemy work
    Kan   kan data
    Seq   sequence table
 */
static VOID Em2e_dmg_H2SO4(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    electric hit reaction: two spark effects and a 15-frame spark timer, then the normal reaction

    pEm   enemy work
    Kan   kan data
    Seq   sequence table
 */
static VOID Em2e_dmg_spark(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    second fire hit reaction: adds six type-2 effects at most once per 60 frames, then the normal
    reaction

    pEm   enemy work
    Kan   kan data
    Seq   sequence table
 */
static VOID Em2e_dmg_fire2(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    Routine_0 EM_R0_DIE: runs the death-type routine, turns the neck and sets the enemy's
    save-data dead flag

    pEm   enemy work
    Kan   kan data
    Seq   sequence table
 */
static VOID Em2e_Die(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    normal death: starts the death motion (with blood on part 10 unless Routine_1 is then
    ITEM_01), then plays it out

    pEm   enemy work
    Kan   kan data
    Seq   sequence table
 */
static VOID Em2e_Die_nml(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    releases a held player, then starts death motion 12, or goes straight to the dead state if
    Sick_flg is set

    pEm   enemy work
    Kan   not used
    Seq   not used
 */
static VOID Em2e_Die_nml00(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    plays the death motion with its speed and sounds, sending hand requests (6, or 0x41 on
    EM2E_SEQ_EV0 frames); enters the dead state when it ends

    pEm   enemy work
    Kan   kan data
    Seq   sequence table
 */
static VOID Em2e_Die_nml10(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    detaches parts st to ed - 1 as flying debris: sets their launch values and tint and stops cut
    culling on them

    pEm   enemy work
    st    first part
    ed    end part, exclusive
 */
static VOID Break_parts(ENEMY_WORK *pEm, ULONG st, ULONG ed);

/*
    death for Routine_1 ITEM_05 to ITEM_08: the normal death plus blood, breaking parts 12-13 or
    6-8 when Damage_no < 3 or the entry Routine_1 was ITEM_06 or ITEM_08

    pEm   enemy work
    Kan   kan data
    Seq   sequence table
 */
static VOID Em2e_Die_ftl(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    gnml death: the shared gnml start plus hand request 0x46 with Req_att a random 0-2 or'ed with
    0x80 (Hand_req bit 7 is clear, so it is matched against the hands' Att bits and 0x80 matches
    neither), then plays the death motion

    pEm   enemy work
    Kan   kan data
    Seq   sequence table
 */
static VOID Em2e_Die_gnml(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    gnml death start: the normal death start with the neck disabled, two blood effects and parts
    12-13 or 6-8 broken off

    pEm   enemy work
    Kan   not used
    Seq   not used
 */
static VOID Em2e_Die_gnml00(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    fire death: adds fire effects, sets Die_cnt and fades the parts. without Sick_flg it plays
    the normal death motion; with it, enters the dead state after 120 frames

    pEm   enemy work
    Kan   kan data
    Seq   sequence table
 */
static VOID Em2e_Die_fire(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    acid death: the normal death plus a hand request, four type-8 effects and a tint on all 26
    parts

    pEm   enemy work
    Kan   kan data
    Seq   sequence table
 */
static VOID Em2e_Die_H2SO4(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    electric death: the normal death plus spark effects, a 45-frame spark timer and a grey tint on
    all 26 parts; keeps Die_cnt at 1

    pEm   enemy work
    Kan   kan data
    Seq   sequence table
 */
static VOID Em2e_Die_spark(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    lowers each colour byte of all 26 parts' Poly_rgb by one, stopping at 0

    pEm   enemy work
 */
static VOID Pcolor_dec(ENEMY_WORK *pEm);

/*
    death for Routine_1 ITEM_17 and ITEM_19: the gnml death start and hand request 0x46, then
    also breaks off parts 14-19 or 20-25 at random with blood, and plays the death motion

    pEm   enemy work
    Kan   kan data
    Seq   sequence table
 */
static VOID func_801042AC(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    Routine_0 EM_R0_SCENARIO: does nothing

    pEm   not used
    Kan   not used
    Seq   not used
 */
static VOID Em2e_Scenario(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    player callback while held by this enemy: runs the pldmg_tbl step for the player's Routine_1

    pEm   player work
    Kan   kan data
    Seq   sequence table
 */
VOID PLDAMEGE_EM(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    player side of the catch start: places the player in front of the grabbing enemy at 1471
    plus 7/8 down to 0/8 of the starting excess distance, and goes to step EM2E_PLDM_HELD when
    the motion ends

    pEm   player work
    Kan   kan data
    Seq   sequence table
 */
static VOID Em2e_Pl_dmg00(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    player side of the hold: eases the distance from 1471 to 1187 over 31 frames; each time
    Routine_2 is set to EM2E_HELD_BITE (a bite) plays the bite sound, blood and vibration

    pEm   player work
    Kan   kan data
    Seq   sequence table
 */
static VOID Em2e_Pl_dmg10(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    player side of the release: moves the player backwards with the motion, clears EM_BE_DYING
    and EM_BE_OBJ_INTERACT once Timer0 reaches 1850, and returns the player to normal at the end

    pEm   player work
    Kan   kan data
    Seq   sequence table
 */
static VOID Em2e_Pl_dmg20(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    player callback while killed by this enemy: runs the pldie_tbl step for the player's Routine_1

    pEm   player work
    Kan   kan data
    Seq   sequence table
 */
static VOID PLDIE_EM(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    player death step EM2E_PLDIE_PULL, used during the neck-grab pull-in: disables the neck and
    plays motion 3

    pEm   player work
    Kan   kan data
    Seq   sequence table
 */
static VOID Em2e_Pl_die00(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    player death step EM2E_PLDIE_FINISH, neck-grab finisher: plays motions 0 and 1 positioned
    from the base position, then goes to step EM2E_PLDIE_SNAP

    pEm   player work
    Kan   kan data
    Seq   sequence table
 */
static VOID Em2e_Pl_die10(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    player death step EM2E_PLDIE_SNAP, neck snap: plays motion 2 positioned from the base
    position and adds Joint_move's end result to Routine_1, which moves it past the end of
    pldie_tbl

    pEm   player work
    Kan   kan data
    Seq   sequence table
 */
static VOID Em2e_Pl_die20(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    Routine_0 EM_R0_DEAD, dead: sets EM_BE_DYING and EM_BE_OBJ_INTERACT, clears Die_cnt and
    updates the shadow

    pEm   enemy work
    Kan   not used
    Seq   not used
 */
static VOID Em2e_Dead(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    recolours the shadow, then widens it by 8 per axis each frame for 90 frames

    pEm   enemy work
 */
static VOID Em2e_kage_move(ENEMY_WORK *pEm);

/*
    runs the flower routine selected by Flower_r0

    pEm   enemy work
 */
static VOID Em2e_Move_flower(ENEMY_WORK *pEm);

/*
    flower state with no growth: does nothing

    pEm   not used
    pFp   not used
 */
static VOID Em2e_Mv_flower00(ENEMY_WORK *pEm, EM2E_FREE *pFp);

/*
    while Flower_r1 is 0, sets Flower_flg and adds Flower_free to Flower_rate; at 0x100 it clamps
    and sets Flower_r1

    pEm   not used
    pFp   private work area of the enemy
 */
static VOID Em2e_Mv_flower10(ENEMY_WORK *pEm, EM2E_FREE *pFp);

/*
    while Flower_r1 is 0, sets Flower_flg and subtracts Flower_free from Flower_rate; at 0 it
    clamps, sets Flower_r1 and clears Flower_flg

    pEm   not used
    pFp   private work area of the enemy
 */
static VOID Em2e_Mv_flower20(ENEMY_WORK *pEm, EM2E_FREE *pFp);

/*
    sets Target_pl and returns the target: the sub-player only when present, one of the two
    distances exceeds 6000, L_spl bits 30-31 are 1 and it is nearer; else the main player

    pEm       enemy work
    returns   target player work
 */
static PLAYER_WORK *Get_target_pl(ENEMY_WORK *pEm);

/*
    if pTg is within R (x/z) of part No, on the same floor and its Damage_cnt bit 7 is clear: if
    alive, takes Dmg_point life and starts its hit reaction or death; then plays the hit sound
    and returns 1. else returns 0

    pEm       enemy work
    pTg       main player or sub-player work
    No        part of pEm to test from
    R         hit radius
    returns   1 on a hit, else 0
 */
static LONG Arm_ck_main(ENEMY_WORK *pEm, PLAYER_WORK *pTg, ULONG No, LONG R);

/*
    tests the four arm hit boxes against the player and any sub-player; returns 1 at the first
    hit

    pEm       enemy work
    returns   1 on a hit, else 0
 */
static LONG Arm_hit_ck(ENEMY_WORK *pEm);

/*
    puts pPl into Routine_0 PL_R0_DAMAGE with Routine_1 = dir + PL_R1_DM_STAGGER_0, makes it
    invulnerable and queues vibration

    pPl   player work
    dir   stagger variant, 0 or 1
 */
static VOID Em2e_Pl_to_dmg(PLAYER_WORK *pPl, UCHAR dir);

/*
    puts pPl into Routine_0 PL_R0_DIE (death), step RNO_INIT

    pPl   player work
 */
static VOID Em2e_Pl_to_die(PLAYER_WORK *pPl);

/*
    while Flower_flg is set, rotates parts 11-13 by Flower_rate

    pEm   enemy work
 */
static VOID Set_flower(ENEMY_WORK *pEm);

/*
    if life is 0 to Life_half, the flower is closed, the player is alive and ROOM_EF_07 is
    clear, switches to the mouth-open movement and returns 1

    pEm       enemy work
    returns   1 if the switch was made, else 0
 */
static ULONG Head_open_ck(ENEMY_WORK *pEm);

/*
    once a living target has stayed within 1500 for Stick_cnt frames, sends hand request 4 to
    hands with Att bit 1 or 2 (1 if the turn step toward the target from Cdir_y is negative,
    ignoring Rev_flg) if that cooldown is 0 and ROOM_EF_07 is clear, setting the cooldown to 15

    pEm       enemy work
    returns   1 if the request was sent, else 0
 */
static ULONG Hand_atck_ck(ENEMY_WORK *pEm);

/*
    spawns the blood_id_tbl effect of the given type at a part, either at its world position or
    attached to its matrix, passing the direction to the current target. some callers pass the
    player work as pEm; its bytes at the Target_pl offset then choose the target

    pEm     enemy work
    parts   part to spawn at
    type    blood_id_tbl index, 0-10
 */
static VOID Set_blood(ENEMY_WORK *pEm, UCHAR parts, UCHAR type);

/*
    if hand Id is still marked in Hand_rest, sends it hand request 0xC2, clears the bit and
    returns 0; else returns 1. not called in EM2E.C

    pEm       enemy work
    Id        hand number, 0-3
    returns   0 if the request was sent, else 1
 */
static LONG Cut_hand(ENEMY_WORK *pEm, ULONG Id);

/*
    room-collision test (Sca_ck_hit) of radius r at part no on the enemy's floor

    pEm       enemy work
    no        part to test at
    r         test radius
    returns   Sca_ck_hit result
 */
static LONG Ck_schit_parts(ENEMY_WORK *pEm, ULONG no, LONG r);

/*
    returns Goto00_ck's turn step toward (dx, dz) with the facing turned half round while Rev_flg
    is set; Cdir_y is left unchanged

    pEm       enemy work
    dx        target x
    dz        target z
    rot       turn step passed to Goto00_ck
    returns   0 when the heading is within one step, else rot or -rot
 */
static SHORT Em2e_goto00_ck(ENEMY_WORK *pEm, LONG dx, LONG dz, SHORT rot);

/*
    rebuilds the world matrices of parts 0, 1, 5, 9, 10, 14, 15, 20 and 21

    pEm   enemy work
 */
static VOID Get_workm(ENEMY_WORK *pEm);

/*
    sets pEm's x/z (the held player) to Ofs from enemy pTg along its neck direction

    pEm   player work
    pTg   grabbing enemy work
    Ofs   distance along the neck direction
 */
static VOID Catch_pos_set(ENEMY_WORK *pEm, ENEMY_WORK *pTg, LONG Ofs);

/*
    measures from part No (adding the neck turn when No > 8): stores the distance to the main
    player in *Dist and returns the turn step toward it; position and facing are restored

    pEm       enemy work
    No        part to measure from
    Rot       turn step passed to Goto00_ck
    Dist      receives the distance to the main player
    returns   0 when the heading is within one step, else Rot or -Rot
 */
static SHORT Parts_to_pl(ENEMY_WORK* pEm, ULONG No, SHORT Rot, LONG* Dist);

/*
    like Oba_ck_em, but pushes pEm only out of active enemies from G.pEnemy[2] on, skipping slots
    0 and 1; used while Nomove_flg is set

    pEm   enemy work
 */
static VOID Oba_ck_em2e(ENEMY_WORK *pEm);

#endif      // EM2E_H
