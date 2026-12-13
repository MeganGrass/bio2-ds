/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\EM30.H
 */

#ifndef EM30_H
#define EM30_H

#include "TYPES.H"

#include "EM_SUB.H"
#include "JOINT.H"

// entry point names of this overlay
#ifdef OVL_33
#define EM_MAIN        Em230
#define PLDAMEGE_EM    Pldamege_Em230
#define PLDIE_EM       Pldie_Em230
#else
#define EM_MAIN        Em130
#define PLDAMEGE_EM    Pldamege_Em130
#define PLDIE_EM       Pldie_Em130
#endif

#ifdef LOCALE_JA_JP
#define EM30_MV03_DAMAGE  15    // life taken by the Em30_mv03 hit
#else
#define EM30_MV03_DAMAGE  20    // life taken by the Em30_mv03 hit
#endif

#define TYPE_30_CHANGED         1    // Id 0x30 Type & EM_TYPE_SUB_MASK: full-size body from the start, begins in Em30_mv01
#define TYPE_30_SCE_DROP        2    // scripted drop from a fixed room position (Em30_mv0a)
#define TYPE_30_SCE_WALK        3    // scripted walk (Em30_mv0b)
#define TYPE_30_SCE_WALK_PARTS  4    // scripted walk showing only parts 4-6 and 10-15 (Em30_mv0c)
#define TYPE_30_PART18          5    // only part 18 drawn, attached to its own part 0

#define EM30_PARTS_BE_SHELL_CLOSED    (1UL << 10)    // PARTS_W.Be_flg: part scaled by Size_x/y/z; set on the shrunk start-up parts and parts 17-18 (Type 2)
#define EM30_PARTS_BE_STOWED          (1UL << 14)    // part not drawn

#define EM30_EF_IKARI          0x0001    // EM30_FREE.Etc_flg: angry: angry motions and voice, no flinch points; cleared when an attack lands
#define EM30_EF_DM_HIT         0x0002    // flinch active, Dm_cnt counting down
#define EM30_EF_LOW_LIFE       0x0004    // Life fell below 200; forces EM30_EF_IKARI every frame
#define EM30_EF_NIGE           0x0008    // fleeing to the Nige destination
#define EM30_EF_DIE_FX         0x0010    // dying; gates the one-shot hit effects in Em30_Die
#define EM30_EF_ATK07_QUEUE    0x0020    // Em30_mv06 queued the Routine_1 7 swipe variant
#define EM30_EF_IKI            0x0040    // Em30_mv09 final steps; suppresses Em_seq_sound
#define EM30_EF_DM00           0x0080    // knockback in progress

#define EM30_SEQ_EV0           0x00010000                      // frame word, event 0: in the Em30_mv04 swing, also tests the claw against scenery
#define EM30_SEQ_EV1           0x00020000                      // frame word, event 1: in Em30_mv04, one-shot sound and effects on the player
#define EM30_SEQ_HIT           (EM30_SEQ_EV0 | EM30_SEQ_EV1)   // frame word, either bit: claw attack frames with the hit check

#define EM30_SCE_START         0x0001  // Sce_free0, set by the script: starts Em30_mv09 to mv0c
#define EM30_SCE_STEP1         0x0002  // Em30_mv0b, mv0c: walk to room motion
#define EM30_SCE_STEP2         0x0004  // Em30_mv0b, mv0c: walk again
#define EM30_SCE_STEP3         0x0010  // Em30_mv0c: stop on motion 0
#define EM30_SCE_DROP_SHRINK   0x0002  // Em30_mv0a: shrinks the part 4 morph
#define EM30_SCE_DROP_WALK     0x0004  // Em30_mv0a: walks
#define EM30_SCE_SHRINK        0x0008  // Em30_mv0c: shrinks the part 4 morph
#define EM30_SCE_EYE_YOKO_ADD  0x0020  // Em30_mv0a, mv0c: eye step tate -10, yoko 14
#define EM30_SCE_EYE_YOKO_SUB  0x0040  // eye step tate -10, yoko -14
#define EM30_SCE_EYE_STOP      0x0080  // eye steps 0
#define EM30_SCE_GROW          0x0100  // Em30_mv0a, mv0c: grows the part 4 morph toward 0x1000

#define EM30_R1_IDLE         0   // Routine_1 of EM_R0_MOVE: motion 0 (Em30_mv00)
#define EM30_R1_WALK         1   // walk (Em30_mv01)
#define EM30_R1_CLAW         2   // claw swipe (Em30_mv02)
#define EM30_R1_SHORT_SWIPE  3   // short swipe (Em30_mv03)
#define EM30_R1_FINISH       4   // finishing attack (Em30_mv04)
#define EM30_R1_BACK         5   // back away (Em30_mv05)
#define EM30_R1_RECOIL       6   // recoil off scenery (Em30_mv06)
#define EM30_R1_CLAW2        7   // claw swipe variant (Em30_mv02)
#define EM30_R1_ROAR         8   // motion 17, sets EM30_EF_IKARI (Em30_mv07)
#define EM30_R1_FLEE         9   // flee (Em30_mv08)
#define EM30_R1_CHANGE       10  // scripted change of form (Em30_mv09)
#define EM30_R1_SCE_DROP     11  // scripted drop of part 17 (Em30_mv0a)
#define EM30_R1_SCE_WALK     12  // scripted walk (Em30_mv0b)
#define EM30_R1_SCE_PARTS    13  // scripted walk with parts (Em30_mv0c)

#define EM30_IDLE_LOOP    1  // Routine_2 of Em30_mv00: looping
#define EM30_WALK_LOOP    1  // Routine_2 of Em30_mv01: walking
#define EM30_CLAW_SWING   1  // Routine_2 of Em30_mv02: swiping
#define EM30_SHORT_SWING  1  // Routine_2 of Em30_mv03: swiping
#define EM30_BACK_LOOP    1  // Routine_2 of Em30_mv05: backing
#define EM30_RECOIL_PLAY  1  // Routine_2 of Em30_mv06: recoiling
#define EM30_ROAR_PLAY    1  // Routine_2 of Em30_mv07: roaring

#define EM30_FINISH_SPACE        1   // Routine_2 of Em30_mv04: walks back to range
#define EM30_FINISH_SWING_INIT   2   // starts the swing
#define EM30_FINISH_SWING        3   // swings
#define EM30_FINISH_BACK_INIT    4   // starts walking back
#define EM30_FINISH_BACK         5   // walks back
#define EM30_FINISH_SWING2_INIT  6   // starts the second swing
#define EM30_FINISH_SWING2       7   // second swing
#define EM30_FINISH_MOT19_INIT   8   // starts motion 19
#define EM30_FINISH_MOT19        9   // motion 19
#define EM30_FINISH_LEAVE_INIT   10  // starts walking away
#define EM30_FINISH_LEAVE        11  // walks away from Dest

#define EM30_FLEE_WALK      1  // Routine_2 of Em30_mv08: walks to the flee point
#define EM30_FLEE_TURN      2  // turns and walks to the wall
#define EM30_FLEE_OUT_INIT  3  // starts motion 16
#define EM30_FLEE_OUT       4  // motion 16
#define EM30_FLEE_DONE      5  // finished

#define EM30_CHANGE_WALK   1  // Routine_2 of Em30_mv09: walking
#define EM30_CHANGE_MOT18  2  // motion 18
#define EM30_CHANGE_MOT15  3  // motion 15
#define EM30_CHANGE_GROW   4  // grows to full size; breathing morph below this step
#define EM30_CHANGE_MORPH  5  // morphs, eye and mouth
#define EM30_CHANGE_STEP   6  // motion 19
#define EM30_CHANGE_LEAVE  7  // walks out

#define EM30_DROP_WAIT         1  // Routine_2 of Em30_mv0a: waits for EM30_SCE_START
#define EM30_DROP_GROW         2  // grows part 17
#define EM30_DROP_WOBBLE_INIT  3  // starts the wobble
#define EM30_DROP_WOBBLE       4  // wobbles
#define EM30_DROP_TILT         5  // tilts
#define EM30_DROP_HANG         6  // hangs before the drop
#define EM30_DROP_FALL         7  // falls and bounces
#define EM30_DROP_PULSE_UP     8  // morph rising
#define EM30_DROP_PULSE_DOWN   9  // morph falling

#define EM30_SCEWALK_WALK        1  // Routine_2 of Em30_mv0b, Em30_mv0c: walking
#define EM30_SCEWALK_ROOM_INIT   2  // starts room motion 0
#define EM30_SCEWALK_ROOM        3  // room motion 0
#define EM30_SCEWALK_WALK2_INIT  4  // starts walking again
#define EM30_SCEWALK_WALK2       5  // walking again
#define EM30_SCEWALK_STOP        6  // Em30_mv0c: stopped

#define EM30_KNOCK_PLAY  1  // Routine_2 of Em30_dm00: knockback motion
#define EM30_DIE_KNOCK   1  // Routine_2 of Em30_die00: knockback motion
#define EM30_DIE_ROAR    2  // motion 17
#define EM30_DIE_SWIPE   3  // last claw swipe

#define EM30_PLDM_PLAY       1  // Routine_2 of Em30_pldm00: playing
#define EM30_PLDM_SLIDE      1  // Routine_2 of Em30_pldm01: sliding
#define EM30_PLDM_RISE_INIT  2  // starts motion 2
#define EM30_PLDM_RISE       3  // motion 2
#define EM30_PLDM_END        4  // returns to PL_R0_MOVE
#define EM30_PLDIE_PLAY      1  // Routine_2 of Em30_pldie00: motion 7
#define EM30_PLDIE_DONE      2  // finished

#define EM30_SYOKU_UP             1  // Routine_1 as used by Em30_syoku: weight rising
#define EM30_SYOKU_DOWN           2  // weight falling
#define EM30_PL_DM_KNOCKDOWN_RUN  1  // Routine_2 for PL_R1_DM_KNOCKDOWN: past its first-call setup

typedef struct EM30_FREE
{
    UCHAR Dm_timer0;    // flinch countdown (15 per Dm_cnt step); Em30_san routine index in Em30_mv0a
    UCHAR Dm_cnt;       // flinch points, 12 or more knocks back; Em30_san_mv01 step
    UCHAR At_timer;     // attack cooldown, frames
    UCHAR Nige;         // flee point index (Em30_dest, Em30_dest303)
    USHORT Etc_flg;     // EM30_EF_*
    SCHAR Iki_timer;    // breathing frame 0-63, index of Em30_iki
    CHAR Me_timer1;     // Em30_core_mv02 reversal countdown
    UCHAR Me_r_0;       // eye morph routine (Em30_core_me_sa_tbl)
    UCHAR Me_r_1;       // eye morph step
    SHORT Me_timer0;    // eye morph speed, grows by 100 per frame
    UCHAR K_timer;      // frames left on the current mouth shape
    UCHAR K_seq;        // index of the (shape, time) pair in the mouth sequence
    UCHAR K_zan;        // previous mouth shape
    UCHAR Mg_rout0;     // spray step: 0 off, 1 start, 2 running
    SCHAR Mg_timer0;    // spray effect counter, 8 per frame
    SHORT Mg_dir;       // spray yaw, the direction to the player at the start
    UCHAR Fire_c;       // frames before the next fire effect on ITEM_16 damage
} EM30_FREE;

typedef struct EM30_PARTS_FREE
{
    UCHAR r0;    // unused
    UCHAR r1;    // unused
} EM30_PARTS_FREE;

/*
    per-frame entry point. runs Root_ck toward the player, or the flee point under
    EM30_EF_NIGE; unless StopFlag(STOP_EM), ticks the timers, runs the Routine_0
    handler and Em30_mgdm, turns part 3 toward the player, updates the eye on part 4,
    plays sequence sounds (not under EM30_EF_IKI) and does collision

    pEm    enemy work
 */
VOID EM_MAIN(ENEMY_WORK* pEm);

/*
    unused, empty

    pEm    enemy work
 */
static VOID Em30_after(ENEMY_WORK* pEm);

/*
    EM_R0_INIT: sets life (500, 400 in easy mode), resets the work fields and eye
    gaze, sets the collision box, shadow and player callbacks, and picks the start
    Routine_1 and part setup from Type & 0xFFF. all but types 1 and 3 also get a
    shrunk body with parts 6 and 16 swapping models and, if G.pEnemy[2] is active,
    part 18 attached to its part 8 (type 5 attaches it to its own part 0)

    pEm    enemy work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em30_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    EM_R0_MOVE: runs the Em30_Move_type entry for Type & 0x3F

    pEm    enemy work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em30_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs the Routine_1 branch check, then the Routine_1 movement routine

    pEm    enemy work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em30_Move_type00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    as Em30_Move_type00 through the type01 tables, which are empty; not in Em30_Move_type

    pEm    enemy work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em30_Move_type01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    movement for Type 5: only pulses the morph of part 18 (Em30_syoku)

    pEm    enemy work
    Kan    unused
    Seq    unused
 */
static VOID Em30_Move_type05(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    calls Goto00_ck twice and discards both results, so it changes nothing

    pEm    enemy work
 */
static VOID Em30_mv00_br(ENEMY_WORK* pEm);

/*
    EM30_R1_IDLE: plays motion 0 while all 16 parts' sizes, the root height and the
    morph weights of parts 1, 2, 4 and 5 swing back and forth

    pEm    enemy work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em30_mv00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    from walking, may pick the next routine from the player's distance and facing, At_timer,
    Damage_cnt, the anger and queue flags and random rolls: back away (mv05), short swipe
    (mv03), claw swipe or its variant (mv02) or finishing attack (mv04)

    pEm    enemy work
 */
static VOID Em30_mv01_br(ENEMY_WORK* pEm);

/*
    EM30_R1_WALK: walks toward Dest (angry motion under EM30_EF_IKARI), turning
    faster when far off line; adds 40 to the x speed outside the G.Cccut quad and
    plays sound 7 at random when the motion ends

    pEm    enemy work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em30_mv01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    EM30_R1_CLAW and EM30_R1_CLAW2 branch check; empty

    pEm    enemy work
 */
static VOID Em30_mv02_br(ENEMY_WORK* pEm);

/*
    EM30_R1_CLAW, and EM30_R1_CLAW2 (variant): claw swipe with a possible follow-up
    swing. homes on the player early on, giving up if it gets out of range or arc,
    and hits for 30 non-lethal damage. the claw striking scenery switches to the
    recoil (mv06)

    pEm    enemy work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em30_mv02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    EM30_R1_SHORT_SWIPE branch check; empty

    pEm    enemy work
 */
static VOID Em30_mv03_br(ENEMY_WORK* pEm);

/*
    EM30_R1_SHORT_SWIPE, short swipe: hits for EM30_MV03_DAMAGE non-lethal damage
    with a knockback, then walks

    pEm    enemy work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em30_mv03(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    EM30_R1_FINISH branch check; empty

    pEm    enemy work
 */
static VOID Em30_mv04_br(ENEMY_WORK* pEm);

/*
    EM30_R1_FINISH, finishing attack: walks backwards facing the player until the
    spacing is right (after at least 60 frames), then swings; at the timeout it also
    swings if the spacing was ever right, else walks or goes to mv07. a hit calls
    Pl_life_down(500, 0) and starts the player's death, then it walks backwards,
    swings again with effects on the player and finally walks turning away from
    Dest. a missed swing ends in walking or mv07, a swing into scenery in the recoil
    (mv06)

    pEm    enemy work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em30_mv04(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    returns to walking once the player is over 2500 away and within the 0x400 turn step

    pEm    enemy work
 */
static VOID Em30_mv05_br(ENEMY_WORK* pEm);

/*
    EM30_R1_BACK: walks backwards while turning toward the player for 61 frames,
    then walks

    pEm    enemy work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em30_mv05(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    EM30_R1_RECOIL branch check; empty

    pEm    enemy work
 */
static VOID Em30_mv06_br(ENEMY_WORK* pEm);

/*
    EM30_R1_RECOIL, recoil after the claw strikes scenery: queues the swipe variant,
    then walks, or at random goes to mv07 or straight into the finishing swing

    pEm    enemy work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em30_mv06(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    EM30_R1_ROAR branch check; empty

    pEm    enemy work
 */
static VOID Em30_mv07_br(ENEMY_WORK* pEm);

/*
    EM30_R1_ROAR: plays motion 0x11, sets EM30_EF_IKARI, then walks

    pEm    enemy work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em30_mv07(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    EM30_R1_FLEE branch check; empty

    pEm    enemy work
 */
static VOID Em30_mv08_br(ENEMY_WORK* pEm);

/*
    EM30_R1_FLEE, flee: picks the nearest flee point, walks until inside an exit
    rectangle, turns to its heading and walks until it faces it and touches a wall
    (outside Room_no 3 also x >= -8499), then plays motion 0x10 with Life -1. Life
    is held at 0 before that

    pEm    enemy work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em30_mv08(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    EM30_R1_CHANGE branch check; empty

    pEm    enemy work
 */
static VOID Em30_mv09_br(ENEMY_WORK* pEm);

/*
    EM30_R1_CHANGE, scripted change of form, started by Sce_free0 bit 0: walks,
    restores the models of parts 6 and 16, grows the body to full size while the
    morphs, eye and mouth animate, then walks and clears EM_TYPE_SCE_FLG

    pEm    enemy work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em30_mv09(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    EM30_R1_SCE_DROP branch check; empty

    pEm    enemy work
 */
static VOID Em30_mv0a_br(ENEMY_WORK* pEm);

/*
    EM30_R1_SCE_DROP (Type 2), scripted: shows only parts 4-6 and 10-15, grows part
    17, tilts it, then drops it from a fixed room position to bounce on the floor
    and waits, oscillating its morph. Sce_free0 bits drive the start, walking, the
    part 4 morph and the eye gaze; also runs the part 18 routine and breathing

    pEm    enemy work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em30_mv0a(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs the Em30_san_tbl routine for part 18, selected by Dm_timer0

    pEm      enemy work
    pP_ptr   part 18
 */
static VOID Em30_san(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    hides the part

    pEm      enemy work
    pP_ptr   part to hide
 */
static VOID Em30_san_mv00(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    shows the part and oscillates its morph with random effects; after the timed steps in
    Dm_cnt shrinks Size_x below 0 and hides it again

    pEm      enemy work
    pP_ptr   part to animate
 */
static VOID Em30_san_mv01(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    Em30_san routine 2; empty

    pEm      enemy work
    pP_ptr   part
 */
static VOID Em30_san_mv02(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    EM30_R1_SCE_WALK branch check; empty

    pEm    enemy work
 */
static VOID Em30_mv0b_br(ENEMY_WORK* pEm);

/*
    EM30_R1_SCE_WALK (Type 3), scripted walk stepped by Sce_free0 bits 0-2: waits
    for bit 0, walks until bit 1, plays room motion 0 until bit 2, then walks again;
    breathes throughout

    pEm    enemy work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em30_mv0b(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    EM30_R1_SCE_PARTS branch check; empty

    pEm    enemy work
 */
static VOID Em30_mv0c_br(ENEMY_WORK* pEm);

/*
    EM30_R1_SCE_PARTS (Type 4), scripted: shows only parts 4-6 and 10-15 and steps
    through walking, room motion 0 and walking again on Sce_free0 bits 0, 1, 2 and 4
    (the room motion step ends with the motion), then stops on motion 0; bits 3 and
    5-8 drive the part 4 morph and eye gaze; breathes throughout

    pEm    enemy work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em30_mv0c(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    EM_R0_DAMAGE: on a new hit spawns effects by damage type (Routine_1), starts the
    eye hit reaction (Em30_core_mv01) and latches EM30_EF_LOW_LIFE below 200 life,
    setting Dm_cnt to 50. during a knockback it resumes that knockback. else it adds
    flinch points to Dm_cnt unless angry (type 9: half, or twice that when Damage_no
    < 3); under 12 the saved routine continues, otherwise the knockback runs

    pEm    enemy work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em30_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    knockback motion chosen by Cdir_ck against the player; then goes to mv07

    pEm    enemy work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em30_dm00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    spawns the damage type 10 and 16 effects on parts 0, 2, 5 and 15

    pEm    enemy work
 */
static VOID Em30_firedm(ENEMY_WORK* pEm);

/*
    spawns the damage type 11 effects on parts 0, 2, 3 (twice), 5, 7, 10 and 15

    pEm    enemy work
 */
static VOID Em30_ryudm(ENEMY_WORK* pEm);

/*
    spawns the damage type 9 effects, two sets on parts 0, 2 and 15

    pEm    enemy work
 */
static VOID Em30_bomdm(ENEMY_WORK* pEm);

/*
    spawns the damage type 17 effects on parts 0-3, 5 and 8

    pEm    enemy work
 */
static VOID Em30_dm_type17(ENEMY_WORK* pEm);

/*
    spawns the damage type 14 effects: seven at random offsets and three more on parts 1,
    4 and 10

    pEm    enemy work
 */
static VOID Em30_spdm(ENEMY_WORK* pEm);

/*
    while Mg_rout0 is set (damage types 5 and 6), spawns eight effects per frame along a
    line set by Mg_dir (two more at the first step); stops after three frames

    pEm    enemy work
 */
static VOID Em30_mgdm(ENEMY_WORK* pEm);

/*
    unused, empty

    pEm    enemy work
    Kan    unused
    Seq    unused
 */
static VOID Em30_dm01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    EM_R0_DIE: for a new hit after the death has started, spawns the hit effects and
    restores the saved routine; if that is the flee (EM30_R1_FLEE) it runs Em30_mv08. in every
    other case it runs Em30_die00

    pEm    enemy work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em30_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    death sequence with Life held at 0: sets the dead flag and EM30_EF_DIE_FX, plays the
    knockback, motion 0x11 and a last claw swipe, then switches to the flee movement

    pEm    enemy work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em30_die00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    EM_R0_SCENARIO: calls Em30_sce[Routine_1]; the table is empty

    pEm    enemy work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em30_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    unused, empty

    pEm    enemy work
    Kan    unused
    Seq    unused
 */
static VOID Em30_sce00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    EM_R0_DEAD: does nothing

    pEm    enemy work
    Kan    unused
    Seq    unused
 */
static VOID Em30_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player-damage callback: dispatches on the player's Routine_1; both table entries are
    Em30_pldm00

    pEm    player work
    Kan    joint table
    Seq    sequence table
 */
VOID PLDAMEGE_EM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    plays player motion 0 or 1 (Routine_1) with the player locked and invulnerable, then
    returns the player to normal

    pEm    player work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em30_pldm00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    throws the player backwards at a decaying speed through two motions, then returns the
    player to normal. not in Pldamage_Em30_tbl

    pEm    player work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em30_pldm01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player-death callback: dispatches on the player's Routine_1 (one entry)

    pEm    player work
    Kan    joint table
    Seq    sequence table
 */
VOID PLDIE_EM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player death: sets Life -1, plays motion 7 with sounds, blood effects, tinting of parts
    0 and 8 and a vibration schedule

    pEm    player work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em30_pldie00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    moves the eye gaze toward its destination with acceleration, damping and limits of -17
    to 20, and scrolls the listed eye polygons on pP_ptr by the change

    pEm      enemy work
    pP_ptr   eye part (part 4)
 */
static VOID Em30_core_me_mv(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    steps pSeq, pairs of mouth shape and hold time: when the hold runs out, scrolls the
    mouth polygons on pP_ptr to the next shape. shape 0xFF stops; time 0xFF restarts

    pEm      enemy work
    pP_ptr   head part (part 3)
    pSeq     mouth sequence, (shape, hold time) pairs
 */
static VOID Em30_kuchi_mv(ENEMY_WORK* pEm, PARTS_W* pP_ptr, UCHAR* pSeq);

/*
    runs the eye morph routine selected by Me_r_0

    pEm      enemy work
    pP_ptr   eye part (part 4)
 */
static VOID Em30_core_me_sa(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    does nothing (no eye morph)

    pEm      enemy work
    pP_ptr   eye part
 */
static VOID Em30_core_mv00(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    hit reaction: raises the part's morph weight to ONE, picks a random gaze, then lowers
    the weight to 0 with increasing speed, recentres the gaze and ends

    pEm      enemy work
    pP_ptr   eye part
 */
static VOID Em30_core_mv01(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    death: raises the morph weight to 0xC00, then swings it by 500 per frame, reversing
    every 4 frames, with a new random gaze every frame

    pEm      enemy work
    pP_ptr   eye part
 */
static VOID Em30_core_mv02(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    pulses the part's morph weight up past 0x624 and down below 0x200 with a ramping step
    (Timer0); uses pEm->Routine_1 as its state

    pEm      enemy work
    pP_ptr   part to pulse (part 18)
 */
static VOID Em30_syoku(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    builds the matrix of part 6 into pM by chaining parts 0, 1, 2, 4, 5 and 6 from pEm->M,
    after refreshing its rotation

    pEm   enemy work
    pM    receives the matrix of part 6
 */
static VOID Em30_hand(ENEMY_WORK* pEm, MATRIX* pM);

#endif      // EM30_H
