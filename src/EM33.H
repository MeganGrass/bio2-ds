/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\EM33.H
 */
#ifndef EM33_H
#define EM33_H

#include "TYPES.H"

#include "EM\EM_BE.H"
#include "EM_SUB.H"
#include "JOINT.H"
#include "STATUS.H"

// EM3300 (OVL_35) entry point names
#ifdef OVL_35
#define Em133           Em233
#define Pldamage_Em133  Pldamage_Em233
#define Pldie_Em133     Pldie_Em233
#endif

// life taken from the player
#ifdef LOCALE_JA_JP
#define EM33_CRITICAL_DAMAGE   5     // grab hit in Em33_Mv_critical00
#define EM33_COMBO_DAMAGE      15    // combo hit
#define EM33_COMBO_DAMAGE_LOW  5     // combo hit with Type bit 1 set
#else
#define EM33_CRITICAL_DAMAGE   10    // grab hit in Em33_Mv_critical00
#define EM33_COMBO_DAMAGE      20    // combo hit
#define EM33_COMBO_DAMAGE_LOW  10    // combo hit with Type bit 1 set
#endif

#define TYPE_33_WAIT   1            // Id 0x33 Type: starts waiting (Em33_Mv_taiki); no room spawns it
#define TYPE_33_SCE    2            // Type sub-type, with EM_TYPE_SCE_FLG | EM_TYPE_LOW_PRIO_FLG: starts in EM_R0_SCENARIO, the scenario (ROOM6141)
#define TYPE_33_BIT10  (1 << 10)    // Type bit set with EM_TYPE_SCE_FLG while jumping; the hide mask in DIEDEMO.C includes it (as EM_TYPE_AUTO_FLG) but also tests EM_TYPE_SCE_FLG

#define EM33_SEQ_EVENT           0x00010000  // frame word: trigger frame (hit test, take-off, next step or head loss, by handler)
#define EM33_SEQ_EVENT2          0x00020000  // frame word: second trigger (Em33_Mv_atck10 follow-up choice, Em33_Mv_critical00 release)
#define EM33_SEQ_TOJO_GROW       0x00040000  // frame word: Em33_Mv_tojo20 starts growing Size
#define EM33_SEQ_TOJO_SFT        16          // shift of the high half, which Em33_Mv_tojo20 compares with 2 and 3
#define EM33_SEQ_HIT_MASK        0x00070000  // frame word: combo hit number (bits 16-18), 0 none
#define EM33_SEQ_HIT_SFT         16          // shift of the combo hit number
#define EM33_SEQ_COMBO_NEXT      0x00080000  // frame word: Em33_Mv_combo00 goes on to motion 12
#define EM33_SEQ_KILL_BLOOD6     0x00100000  // frame word: Em33_Mv_critical10 random blood on part 6
#define EM33_SEQ_KILL_BLOOD15    0x00200000  // frame word: Em33_Mv_critical10 blood on parts 15 and 21, at random 14, 16, 20, 22
#define EM33_SEQ_KILL_TINT       0x00400000  // frame word: Em33_Mv_critical10 recolours parts 14-16 and 20-22
#define EM33_SEQ_ARM_SPARK       0x01000000  // frame word: Arm_spark_ck tests the arm part against the walls
#define EM33_SEQ_CATCH_SFT       20          // shift of catch part number + 1 (bits 20-23), read by Em33_pldmg_combo1

#define EM33_R1_ENTRANCE         0   // ENEMY_WORK.Routine_1 of EM_R0_MOVE (Em33_Move_tbl): entrance
#define EM33_R1_WAIT             1   // stand
#define EM33_R1_WALK             2   // walk
#define EM33_R1_TURN             3   // turn
#define EM33_R1_ATCK             4   // arm swing
#define EM33_R1_COMBO            5   // combo
#define EM33_R1_CRITICAL         6   // grab
#define EM33_R1_JUMP             7   // jump
#define EM33_R1_YORO             8   // stagger
#define EM33_R1_IKAKU            9   // threaten

#define EM33_SCE_CEILING         0   // Routine_1 of EM_R0_SCENARIO: wait out of sight
#define EM33_SCE_DROP            1   // drop down
#define EM33_SCE_SWIPE           2   // swipe
#define EM33_SCE_LEAP_OUT        3   // leap up out of the room
#define EM33_SCE_ABOVE           4   // stay above

#define EM33_TOJO_WALK           1   // Routine_2 of Em33_Mv_tojo: walk in
#define EM33_TOJO_MUTATE         2   // transform
#define EM33_TOJO_END            3   // finish

#define EM33_TOJO_POSED          1   // Routine_3 of Em33_Mv_tojo00: pose set, waiting for Sce_free0 1

#define EM33_MUT_SETUP           1   // Routine_3 of Em33_Mv_tojo20: start the motion
#define EM33_MUT_FLICKER         2   // flicker for 31 frames
#define EM33_MUT_SWING           3   // swing until EM33_SEQ_EVENT
#define EM33_MUT_PART17          4   // morph part 17
#define EM33_MUT_PART10          5   // morph part 10
#define EM33_MUT_PART11          6   // fade part 11
#define EM33_MUT_BODY            7   // morph the other parts
#define EM33_MUT_BODY_END        8   // finish parts 9 and 6
#define EM33_MUT_GROW            9   // grow
#define EM33_MUT_SHRINK          10  // shrink to normal size
#define EM33_MUT_SPIKES          11  // grow parts 20-22
#define EM33_MUT_HOLD            12  // short hold

#define EM33_TOJO_END_WAITED     1   // Routine_3 of Em33_Mv_tojo30: one frame passed

#define EM33_WAIT_LOOP           1   // Routine_2 of Em33_Mv_taiki: standing

#define EM33_WALK_CHASE          1   // Routine_2 of Em33_Mv_walk: walking to the player
#define EM33_WALK_UNSTICK_SETUP  2   // pick a new heading when stuck
#define EM33_WALK_UNSTICK        3   // turn to that heading

#define EM33_TURN_LOOP           1   // Routine_2 of Em33_Mv_turn: turning

#define EM33_ATCK_SWING          1   // Routine_2 of Em33_Mv_atck: swinging
#define EM33_ATCK_CATCH          2   // Em33_Mv_atck20; never stored

#define EM33_ATCK_SECOND         1   // Routine_3 of Em33_Mv_atck: follow-up already decided

#define EM33_ATCK_STARTED        1   // Routine_3 of Em33_Mv_atck20: motion started

#define EM33_COMBO_HITS          1   // Routine_2 of Em33_Mv_combo: combo hits
#define EM33_COMBO_FINISH        2   // finish

#define EM33_COMBO_ATTACK        1   // Routine_3 of Em33_Mv_combo00: first swing
#define EM33_COMBO_RECOVER       2   // recover after a miss

#define EM33_COMBO_HIT_SETUP     1   // Routine_3 of Em33_Mv_combo10: hit counters set

#define EM33_FINISH_ROAR         1   // Routine_3 of Em33_Mv_combo20: finish motion
#define EM33_FINISH_WAIT         2   // stand a while

#define EM33_CRITICAL_KILL       1   // Routine_2 of Em33_Mv_critical: grab kill
#define EM33_CRITICAL_ROAR       2   // roar over the player

#define EM33_CRIT_ROAR           1   // Routine_3 of Em33_Mv_critical00: first motion
#define EM33_CRIT_STRIKE_SETUP   2   // start motion 11
#define EM33_CRIT_STRIKE         3   // strike
#define EM33_CRIT_RECOVER_SETUP  4   // start motion 12
#define EM33_CRIT_RECOVER        5   // recover

#define EM33_KILL_STARTED        1   // Routine_3 of Em33_Mv_critical10: player bound

#define EM33_ROAR_PLAY           1   // Routine_3 of Em33_Mv_critical20: motion 6
#define EM33_ROAR_HOLD           2   // stand

#define EM33_JUMP_ABOVE          1   // Routine_2 of Em33_Mv_jump: out of sight above
#define EM33_JUMP_DOWN           2   // jump down

#define EM33_ASCEND_CROUCH       1   // Routine_3 of Em33_Mv_jump00: crouch
#define EM33_ASCEND_AIR          2   // in the air

#define EM33_ABOVE_STARTED       1   // Routine_3 of Em33_Mv_jump10: moving above the room

#define EM33_DROP_CROUCH         1   // Routine_3 of Em33_Mv_jump20: crouch
#define EM33_DROP_AIR            2   // falling
#define EM33_DROP_LAND           3   // landing

#define EM33_YORO_STAGGER        1   // Routine_2 of Em33_Mv_yoro: staggering
#define EM33_YORO_RECOVER        2   // recovering

#define EM33_IKAKU_LOOP          1   // Routine_2 of Em33_Mv_ikaku: threatening

#define EM33_DIE_STAGGER         1   // Routine_2 of Em33_Die: motion 4
#define EM33_DIE_RUN             2   // run to the chosen heading
#define EM33_DIE_WALL            3   // motion 17 at the wall
#define EM33_DIE_THRASH          4   // motion 18 until three events
#define EM33_DIE_PRE_JUMP        5   // motion 19 until the jump
#define EM33_DIE_JUMP            6   // jumping
#define EM33_DIE_HANG            7   // motion 15 at the top of the jump
#define EM33_DIE_RISE_START      8   // dead: motion 20, rising
#define EM33_DIE_RISE_END        9   // motion 20 end
#define EM33_DIE_DRAG_UP         10  // pulled upward
#define EM33_DIE_GONE            11  // one frame
#define EM33_DIE_DONE            12  // finished, no more blood

#define EM33_CEILING_WAIT        1   // Routine_2 of Em33_sce00: waiting

#define EM33_SCE_DROP_FALL       1   // Routine_2 of Em33_sce10: falling
#define EM33_SCE_DROP_LANDED     2   // landing motion
#define EM33_SCE_DROP_WAIT       3   // stand

#define EM33_SCE_SWIPE_LOOP      1   // Routine_2 of Em33_sce20: swiping

#define EM33_SCE_SWIPE_SE        1   // Routine_3 of Em33_sce20: swipe sound played

#define EM33_SCE_LEAP_WAIT       1   // Routine_2 of Em33_sce30: wait for Sce_free0 3
#define EM33_SCE_LEAP_CROUCH     2   // crouch
#define EM33_SCE_LEAP_AIR        3   // in the air

#define EM33_ABOVE_WAIT          1   // Routine_2 of Em33_sce40: holding

#define EM33_PLDM_PUSH           0   // player Routine_1 of PL_R0_EM_DAMAGE, plus the side: push
#define EM33_PLDM_COMBO          2   // combo hit

#define EM33_PLDM_LOOP           1   // player Routine_2 of the Em33_pldmg handlers: motion playing

#define EM33_PLDIE_START         0   // player Routine_1 in Pldie_Em133: start
#define EM33_PLDIE_PLAY          1   // motion playing

typedef struct EM33_FREE
{
    UCHAR Status;           // walk/turn motion base (motion Status + 1); nonzero makes Mv_atck_ck pick the combo
    UCHAR Biri_cnt;         // frames of shock sparks left
    SHORT Em_keep;          // scratch: turn step, arm index (0 or 1) or target heading, by routine
    UCHAR No_atck[2];       // attack cooldown per arm, in frames
    UCHAR Rno1_stk;         // Routine_1 saved by Em33_Move
    UCHAR Rno2_stk;         // Routine_2 saved by Em33_Move
    UCHAR Rno3_stk;         // Routine_3 saved by Em33_Move
    UCHAR Jump_flg;         // 1 while in a jump or the death leap
    UCHAR Jump_on;          // unused
    UCHAR No_fire;          // cooldown of the damage type 16 sprays, in frames
    UCHAR Turn_on;          // nonzero makes Mv_turn_ck always start a turn
    UCHAR Stay;             // frames spent barely moving against solid collision
    SHORT Dmg_stk;          // stagger budget, 40 at start, lowered per hit; 0 or less starts a stagger
    UCHAR Core_rno0;        // eye routine (Mv_core_tbl index)
    UCHAR Core_rno1;        // eye sub-step
    UCHAR Core_free;        // eye wait or morph counter
    UCHAR No_jump;          // jump cooldown, in frames
    UCHAR Heart_rno0;       // heart pulse step: 0 start, 1 grow, 2 shrink
    UCHAR Heart_stop;       // nonzero holds the heart pulse
    SHORT Heart_size;       // heart pulse morph weight, 0 to 0x2800
    SCHAR Turn_keep;        // side of the last turn, -1 or 1
    UCHAR Turn_rev;         // turns to the same side in a row
    UCHAR Yure_time;        // frames of screen shake left
    UCHAR Yure_type;        // STAT_QUAKE_SMALL_NO or STAT_QUAKE_LARGE_NO: the quake bit set in G.Status_flg
    UCHAR No_yoro;          // nonzero suppresses the stagger
    UCHAR Padd00;           // pad
    SHORT Spdx_stk;         // Spd_x saved by Em33_Move
    SHORT Spdy_stk;         // Spd_y saved by Em33_Move
    SHORT Spdz_stk;         // Spd_z saved by Em33_Move
    UCHAR Mg_r0;            // magnum spray step: 0 idle, 1 start, 2 running
    UCHAR Mg_t0;            // magnum spray effect counter
    SHORT Mg_dir;           // magnum spray direction, toward the player
} EM33_FREE;

/*
    per-frame update, skipped while STOP_EM is set: counts the cooldowns down,
    runs the Routine_0 handler, then neck, shock sparks, eye, heart, magnum
    spray and collision; Stay counts the frames it barely moves against solid

    pEm       enemy work
 */
VOID Em133(ENEMY_WORK* pEm);

/*
    clears the private work, sets life (900, 750 easy), parts, shadow, hit box
    and the player callbacks; TYPE_33_WAIT starts waiting, TYPE_33_SCE (with
    EM_TYPE_SCE_FLG and EM_TYPE_LOW_PRIO_FLG) the scenario, others the entrance

    pEm       enemy work
    Kan       joint motion table pointer
    Seq       sequence table pointer
 */
static VOID Em33_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs Em33_Move_tbl[Routine_1], saves the routine bytes and speed for the
    damage routine, and updates the screen shake

    pEm       enemy work
    Kan       joint motion table pointer
    Seq       sequence table pointer
 */
static VOID Em33_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    entrance: dispatches on Routine_2 through Mv_tojo_tbl

    pEm       enemy work
    Kan       joint motion table pointer
    Seq       sequence table pointer
 */
static VOID Em33_Mv_tojo(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    sets the entrance pose once (scaled model, morph weights, parts 20-22
    flattened, heart stopped, undamageable) and advances when Sce_free0 is 1

    pEm       enemy work
    Kan       joint motion table pointer
    Seq       sequence table pointer
 */
static VOID Em33_Mv_tojo00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    plays and moves by the entrance motion until Sce_free0 is 2

    pEm       enemy work
    Kan       joint motion table pointer
    Seq       sequence table pointer
 */
static VOID Em33_Mv_tojo10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    steps the motion and lowers Timer0 by Rate, not below 0

    pEm       enemy work
    Kan       joint motion table pointer
    Seq       sequence table pointer
    Rate      amount taken off Timer0
    returns   current frame word >> EM33_SEQ_TOJO_SFT
 */
static ULONG Mv_tojo20_0(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, SHORT Rate);

/*
    lowers Timer0 by 0x200, not below 0, and uses it as the morph weight of
    parts 9 and 6

    pEm       enemy work
    Kan       not used
    Seq       not used
 */
static VOID Mv_tojo20_1(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    once Sce_free0 is 3, runs the staged transformation (flickering and
    fading morph weights, model size pulses, heart start, parts 20-22
    growing), then sets Sce_free1 and advances

    pEm       enemy work
    Kan       joint motion table pointer
    Seq       sequence table pointer
 */
static VOID Em33_Mv_tojo20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    one frame later, clears the entrance scaling and morph weights and
    switches to Em33_Mv_taiki, damageable

    pEm       enemy work
    Kan       not used
    Seq       not used
 */
static VOID Em33_Mv_tojo30(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    waits 60 frames in motion 0, then walks

    pEm       enemy work
    Kan       joint motion table pointer
    Seq       sequence table pointer
 */
static VOID Em33_Mv_taiki(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    walks (motion Status + 1), turning toward the Root_ck waypoint while the
    player's life is not negative; when stuck for over 20 frames first turns
    to the area's esc_rot_tbl heading (up to 45 frames); runs the attack,
    turn and jump checks every frame

    pEm       enemy work
    Kan       joint motion table pointer
    Seq       sequence table pointer
 */
static VOID Em33_Mv_walk(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    may switch to the critical, arm attack or combo routine from player
    life, range, bearing and cooldowns; with Status 0 and both arms cooling
    down, clears one cooldown at random

    pEm       enemy work
    returns   1 if it switched routine, -1 if it cleared a cooldown, else 0
 */
static LONG Mv_atck_ck(ENEMY_WORK* pEm);

/*
    turns toward the player at double motion speed until facing or for 32
    frames, then walks, running the attack and jump checks. Turn_rev counts
    turns to the same side as the previous one; at 3 the turn step is
    reversed and the count cleared

    pEm       enemy work
    Kan       joint motion table pointer
    Seq       sequence table pointer
 */
static VOID Em33_Mv_turn(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    switches to the turn routine when a living player within 4500 is off
    the heading, at random or always while Turn_on is set

    pEm       enemy work
 */
static VOID Mv_turn_ck(ENEMY_WORK* pEm);

/*
    dispatches on Routine_2 through Mv_atck_tbl, then sprays blood from the
    attacking arm while Timer3 counts down

    pEm       enemy work
    Kan       joint motion table pointer
    Seq       sequence table pointer
 */
static VOID Em33_Mv_atck(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    starts an arm swing and sets Routine_2 to EM33_ATCK_SWING; unless Routine_3 is set
    (follow-up swing), picks the arm on the player's side and rolls (4 in
    16, in Timer1) whether a follow-up may be tried

    pEm       enemy work
    Kan       joint motion table pointer
    Seq       sequence table pointer
 */
static VOID Em33_Mv_atck00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs the swing with arm hit and spark tests; if a follow-up was rolled,
    on EM33_SEQ_EVENT2 either chains one swing with the other arm or
    sets Turn_on; when the swing ends sets the arm's cooldown (not with
    Turn_on) and No_jump and returns to walking, unless the turn or kill
    check switches routine

    pEm       enemy work
    Kan       joint motion table pointer
    Seq       sequence table pointer
 */
static VOID Em33_Mv_atck10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    on EM33_SEQ_ARM_SPARK, if the part hits the room collision inside a
    fixed X/Z box, plays a sound and spawns type 6 effects on parts
    no-1..no+1

    pEm       enemy work
    no        arm part number
    returns   1 if the effects were spawned, else 0
 */
static LONG Arm_spark_ck(ENEMY_WORK* pEm, UCHAR no);

/*
    resumes the swing motion at a later frame with type 6 effects on the
    arm, then walks with that arm's cooldown at 30. nothing in this file
    selects this stage

    pEm       enemy work
    Kan       joint motion table pointer
    Seq       sequence table pointer
 */
static VOID Em33_Mv_atck20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    when the player's life is negative, switches to Em33_Mv_taiki and sets
    EM_BE_DYING, SC_AT and EM_BE_OBJ_INTERACT

    pEm       enemy work
 */
static VOID Mv_kill_ck(ENEMY_WORK* pEm);

/*
    dispatches on Routine_2 through Mv_combo_tbl

    pEm       enemy work
    Kan       joint motion table pointer
    Seq       sequence table pointer
 */
static VOID Em33_Mv_combo(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    combo opening: a lunge turning by a step chosen at the start; a hit
    goes on to Em33_Mv_combo10, a miss plays motion 12, then sets Status 0
    and No_atck[0] 30 and walks

    pEm       enemy work
    Kan       joint motion table pointer
    Seq       sequence table pointer
 */
static VOID Em33_Mv_combo00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    combo swings: while EM33_SEQ_HIT_MASK bits hold a hit number other than
    the last one that landed, tests that hit, with sound and blood on a hit;
    the first 4 frames spray blood from part 9; runs the spark test
    every frame; goes on to Em33_Mv_combo20 when the motion ends

    pEm       enemy work
    Kan       joint motion table pointer
    Seq       sequence table pointer
 */
static VOID Em33_Mv_combo10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    combo end: plays motion 6, then motion 0 for 31 frames, sets Status 0
    and No_atck[0] 60, and walks (or waits if the player is dead)

    pEm       enemy work
    Kan       joint motion table pointer
    Seq       sequence table pointer
 */
static VOID Em33_Mv_combo20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    dispatches on Routine_2 through Mv_critical_tbl

    pEm       enemy work
    Kan       joint motion table pointer
    Seq       sequence table pointer
 */
static VOID Em33_Mv_critical(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    grab attempt: on a touch, goes to the kill if the player's life is
    below 20 and the player's heading is over a quarter turn from the
    enemy's, otherwise does EM33_CRITICAL_DAMAGE damage (or kills); a miss
    ends in walking

    pEm       enemy work
    Kan       joint motion table pointer
    Seq       sequence table pointer
 */
static VOID Em33_Mv_critical00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    grab kill: binds the player in PL_R0_EM_DIE, sets game over, and plays
    it out with blood and part darkening driven by the sequence flags

    pEm       enemy work
    Kan       joint motion table pointer
    Seq       sequence table pointer
 */
static VOID Em33_Mv_critical10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    after the kill: plays motion 6, then holds motion 0 for good

    pEm       enemy work
    Kan       joint motion table pointer
    Seq       sequence table pointer
 */
static VOID Em33_Mv_critical20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    dispatches on Routine_2 through Mv_jump_tbl

    pEm       enemy work
    Kan       joint motion table pointer
    Seq       sequence table pointer
 */
static VOID Em33_Mv_jump(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    jumps toward the fixed point (5000, -16600), stopping there at height
    -6000 with a screen shake

    pEm       enemy work
    Kan       joint motion table pointer
    Seq       sequence table pointer
 */
static VOID Em33_Mv_jump00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    plays motion 1 until the summed |Spd_x| passes 1/16 of the player's
    distance from (5000, -16600), with Type bits EM_TYPE_SCE_FLG | TYPE_33_BIT10 set

    pEm       enemy work
    Kan       joint motion table pointer
    Seq       sequence table pointer
 */
static VOID Em33_Mv_jump10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    jumps down to the centre of the room block that down_dest_tbl gives for
    the player's area, attacks and shakes the screen on landing, then walks

    pEm       enemy work
    Kan       joint motion table pointer
    Seq       sequence table pointer
 */
static VOID Em33_Mv_jump20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    looks up jump_dest_tbl[enemy area][player area]

    pEm       enemy work
    Type      0 = first 11x11 table, otherwise the second
    returns   table entry; 0 allows a jump
 */
static LONG jump_ck_main(ENEMY_WORK* pEm, LONG Type);

/*
    when the player lives, No_jump is 0 and the jump table entry is 0,
    switches to the jump routine at random (3 in 16); the second table is
    used while Life is below 450 (375 easy)

    pEm       enemy work
 */
static VOID Mv_jump_ck(ENEMY_WORK* pEm);

/*
    stagger motion; part way through either switches to the jump (second
    jump table entry 0) or finishes the motion and walks

    pEm       enemy work
    Kan       joint motion table pointer
    Seq       sequence table pointer
 */
static VOID Em33_Mv_yoro(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    threat motion: sets Status 2 (which makes Mv_atck_ck choose the combo),
    then walks

    pEm       enemy work
    Kan       joint motion table pointer
    Seq       sequence table pointer
 */
static VOID Em33_Mv_ikaku(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    damage routine: Em33_dmg_nml00 on Routine_2 RNO_INIT, else Em33_dmg_nml10;
    then the screen shake update

    pEm       enemy work
    Kan       joint motion table pointer
    Seq       sequence table pointer
 */
static VOID Em33_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs the damage-type effects, restarts the eye flinch and sprays blood
    (not for damage type 1); while jumping, while No_yoro is set or when the
    player's life is below 20, just restores the saved move and runs it;
    else lowers Dmg_stk; at 0 or less it resets Dmg_stk and switches to the
    stagger (Life at or above 600, 500 easy) or, below that Life with Status
    0, to the threat routine; otherwise restores the saved move and runs it

    pEm       enemy work
    Kan       joint motion table pointer
    Seq       sequence table pointer
 */
static VOID Em33_dmg_nml00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    plays and moves by the current motion; when it ends, walks

    pEm       enemy work
    Kan       joint motion table pointer
    Seq       sequence table pointer
 */
static VOID Em33_dmg_nml10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    damage-type handler with no extra effect (empty)

    pEm       not used
    Kan       not used
    Seq       not used
 */
static VOID Em33_dmg_nml(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    starts the Em33_magdmg spray

    pEm       enemy work
    Kan       not used
    Seq       not used
 */
static VOID Em33_dmg_mag(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    for damage types 4, 15 and 18: one blood spray on a random part from
    the Damage_no % 3 group of blood_rnd

    pEm       enemy work
    Kan       not used
    Seq       not used
 */
static VOID Em33_dmg_combo(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    for damage types 9, 10, 16, 17 and 19: 3 blood sprays of type 2 (6 for
    types 10 and 16); type 16 acts at most once per 30 frames

    pEm       enemy work
    Kan       not used
    Seq       not used
 */
static VOID Em33_dmg_fire(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    for damage type 11: 3 sprays of type 4 while in EM_R0_DAMAGE, otherwise
    4 of type 5

    pEm       enemy work
    Kan       not used
    Seq       not used
 */
static VOID Em33_dmg_H2SO4(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    for damage type 14: starts the Biri_cnt sparks (15 frames in EM_R0_DAMAGE, otherwise 45) with 2 or 3 sprays

    pEm       enemy work
    Kan       not used
    Seq       not used
 */
static VOID Em33_dmg_spark(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    while Mg_r0 is nonzero, spawns eight effects per frame in a line
    leading away from the player (two more on the first frame), for three
    frames; the Damage_no % 3 test only changes the unused y of the step
    vector

    pEm       enemy work
 */
static VOID Em33_magdmg(ENEMY_WORK* pEm);

/*
    turns Cdir_y by rot toward the Em_keep heading

    pEm       enemy work
    rot       turn step
    returns   1 (without turning) once less than rot away, else 0
 */
static LONG Die_move_rot(ENEMY_WORK* pEm, SHORT rot);

/*
    death: runs the damage-type effects, staggers, walks along the area's
    escape heading until it meets a wall, plays further motions, leaps and
    falls to Pos_y -1600 or -1500, marks the enemy dead, leaps again, then
    lowers Pos_y by 180 a frame until it is below -13000. sprays blood at
    random until then

    pEm       enemy work
    Kan       joint motion table pointer
    Seq       sequence table pointer
 */
static VOID Em33_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    scenario: dispatches on Routine_1 through Em33_sce_tbl

    pEm       enemy work
    Kan       joint motion table pointer
    Seq       sequence table pointer
 */
static VOID Em33_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    scripted stage 0: sets the starting motion and holds until Sce_free0
    is 1

    pEm       enemy work
    Kan       not used
    Seq       not used
 */
static VOID Em33_sce00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    scripted stage 1: drops to the ground with a sound and screen shake,
    then idles until Sce_free0 is 2

    pEm       enemy work
    Kan       joint motion table pointer
    Seq       sequence table pointer
 */
static VOID Em33_sce10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    scripted stage 2: plays one arm swing, moving by it, with sound and arm
    blood; there is no hit test

    pEm       enemy work
    Kan       joint motion table pointer
    Seq       sequence table pointer
 */
static VOID Em33_sce20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    scripted stage 3: waits for Sce_free0 3, then jumps; past height -9000
    goes to stage 4

    pEm       enemy work
    Kan       joint motion table pointer
    Seq       sequence table pointer
 */
static VOID Em33_sce30(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    scripted stage 4: plays motion 0, setting Sce_free1 to 1 each frame

    pEm       enemy work
    Kan       joint motion table pointer
    Seq       sequence table pointer
 */
static VOID Em33_sce40(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player damage callback, run on the player work; dispatches on Routine_1
    through pldamage_tbl

    pEm       player work
    Kan       passed on as the handler's Seq; the handlers overwrite it
    Seq       passed on as the handler's Kan; the handlers overwrite it
 */
VOID Pldamage_Em133(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player handler: knocks the player along a fixed angle chosen by
    Routine_1, slowing to a stop, until the motion ends

    pEm       player work
    Kan       overwritten with the player's joint motion table pointer
    Seq       overwritten with the player's sequence table pointer
 */
static VOID Em33_pldmg_push(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player handler for combo hits: plays a motion chosen by Routine_1 and
    places the player at the holder's catch part while the holder's
    sequence names one

    pEm       player work
    Kan       overwritten with the player's joint motion table pointer
    Seq       overwritten with the player's sequence table pointer
 */
static VOID Em33_pldmg_combo1(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player death callback: plays the grab death on the player work with
    vibration; on EM33_SEQ_EVENT sprays blood, hides part 8 (and 15-18 for
    odd player Id) and tints parts 0, 9 and 13

    pEm       player work
    Kan       joint motion table pointer
    Seq       sequence table pointer
 */
VOID Pldie_Em133(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty handler for EM_R0_DEAD

    pEm       not used
    Kan       not used
    Seq       not used
 */
static VOID Em33_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    eye motion: dispatches on Core_rno0 through Mv_core_tbl

    pEm       enemy work
    pFp       private work of pEm
 */
static VOID Em33_Mv_core(ENEMY_WORK* pEm, EM33_FREE* pFp);

/*
    sweeps the eye's vertical destination between its limits, pausing at
    random, while stepping the horizontal one toward the player's side

    pEm       enemy work
    pFp       private work of pEm
 */
static VOID Em33_Mv_core00(ENEMY_WORK* pEm, EM33_FREE* pFp);

/*
    after each random wait, moves the eye destination by a random step on
    neither, either or both axes

    pEm       not used
    pFp       private work of pEm
 */
static VOID Em33_Mv_core10(ENEMY_WORK* pEm, EM33_FREE* pFp);

/*
    ramps part 11's morph weight up and back down, then returns to eye
    state 0

    pEm       enemy work
    pFp       private work of pEm
 */
static VOID Em33_Mv_core20(ENEMY_WORK* pEm, EM33_FREE* pFp);

/*
    adds Add to the eye's vertical destination and clamps it to +-15

    Add       step to add
    returns   1 if clamped high, -1 if clamped low, else 0
 */
static LONG Ck_core_tate(SHORT Add);

/*
    the same for the horizontal destination

    Add       step to add
    returns   as Ck_core_tate
 */
static LONG Ck_core_yoko(SHORT Add);

/*
    unless Heart_stop is set, cycles Heart_size and applies it as part 2's
    morph weights

    pEm       enemy work
    pFp       private work of pEm
 */
static VOID Em33_Mv_heart(ENEMY_WORK* pEm, EM33_FREE* pFp);

/*
    spawns the blood_id_tbl[type] effect, directed toward the player, at the
    part's position or attached to its matrix (table Id bit 0x80)

    pEm       enemy work
    parts     part number
    type      blood_id_tbl row
 */
static VOID Set_blood(ENEMY_WORK* pEm, UCHAR parts, UCHAR type);

/*
    as Set_blood with the offset pOfs: added to the part position, or passed
    as the offset on the part matrix

    pEm       enemy work
    parts     part number
    type      blood_id_tbl row
    pOfs      offset from the part
 */
static VOID Set_blood_ofs(ENEMY_WORK* pEm, UCHAR parts, UCHAR type, SVECTOR* pOfs);

/*
    puts the player in the damage routine, Routine_1 = dir + PL_R1_DM_STAGGER_0

    dir       reaction direction
 */
static VOID Em33_Pl_to_dmg(UCHAR dir);

/*
    puts the player in PL_R0_EM_DAMAGE with Routine_1 = Type + Dir, linked to
    this enemy's player motion data

    pEm       enemy work
    Type      reaction group
    Dir       reaction direction
 */
static VOID Em33_Pl_to_dmg2(ENEMY_WORK* pEm, UCHAR Type, UCHAR Dir);

/*
    puts the player in the death routine
 */
static VOID Em33_Pl_to_die(VOID);

/*
    tests whether a living player who is not already reacting is within the
    touch_tbl radius of attack Type's part (XZ), and that part is within
    3300 of the enemy's own height

    pEm       enemy work
    Type      attack type, a touch_tbl row
    returns   1 on a touch, else 0
 */
static LONG Arm_touch_ck(ENEMY_WORK* pEm, ULONG Type);

/*
    on a touch does 20 damage and starts the player's reaction or death

    pEm       enemy work
    Type      attack type, a touch_tbl row
    returns   1 for a reaction, -1 for death, 0 for a miss
 */
static LONG Arm_atck_ck(ENEMY_WORK* pEm, ULONG Type);

/*
    the same for combo hits: EM33_COMBO_DAMAGE_LOW damage if Type & 2,
    else EM33_COMBO_DAMAGE; Type also picks the reaction and sets the
    player's Timer0 to Type & 1

    pEm       enemy work
    Type      attack type, a touch_tbl row
    returns   as Arm_atck_ck
 */
static LONG Combo_atck_ck(ENEMY_WORK* pEm, ULONG Type);

/*
    tests part no with radius r against the room collision on the enemy's
    floor

    pEm       enemy work
    no        part number
    r         radius
    returns   Sca_ck_hit's result
 */
static LONG Ck_schit(ENEMY_WORK* pEm, ULONG no, LONG r);

/*
    moves the eye toward its destination angles and scrolls the UVs of the
    listed eye polygons of pP_ptr by this frame's movement

    pEm       enemy work
    pP_ptr    work of part 11, the eye
 */
static VOID Em33_core_me_mv(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    sets morph weight number Ofs of part Parts to Rate and reblends the part

    pEm       enemy work
    Parts     part number
    Ofs       morph weight number
    Rate      weight, 0 to 0xFFF
 */
static VOID Set_sabun(ENEMY_WORK* pEm, ULONG Parts, ULONG Ofs, SHORT Rate);

/*
    while Yure_time runs, sets the Yure_type quake bit; when it reaches 0
    clears the small and large quake bits

    pEm       enemy work
 */
static VOID Em33_Yure_ck(ENEMY_WORK* pEm);

#endif      // EM33_H
