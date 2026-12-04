/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\EM31.H
 */
#ifndef EM31_H
#define EM31_H

#include "DEF\TYPES.H"
#include "MAIN.H"
#include "EM_SUB.H"
#include "PLAYER.H"
#include "ROOM.H"
#include "OMA.H"
#include "SCA.H"
#include "DEF\FLAG.H"

/* Bits of tagEM31_FREE.Etc_flg, this overlay's misc motion/state bitfield */
#define EM31_ETC_SKIP_DM_ACCRUAL    (1UL << 0)  // stops Em31_Damage adding to Dm_cnt; set by Em31_mv08 case 0 and at the death transition (Em31_die00), cleared when a hit from mv02, mv04 or mv0b lands on the player
#define EM31_ETC_DM_COUNTDOWN       (1UL << 1)  // EM_MAIN is counting Dm_cnt down, one step each time Dm_timer0 expires
#define EM31_ETC_LIFE_LOW_LATCH     (1UL << 2)  // set the first time Em31_Damage sees Life below 200, when it also sets Dm_cnt to 50
#define EM31_ETC_DEATH_SET          (1UL << 4)  // set with EM31_ETC_SKIP_DM_ACCRUAL at the death transition (Em31_die00); not tested in EM31.C
#define EM31_ETC_BREATHING          (1UL << 5)  // EM_MAIN runs the breathing cycle (Iki_timer); set by Em31_mv07, cleared by Em31_die00
#define EM31_ETC_TUME_ARMED         (1UL << 6)  // Em31_Tume_color has already tinted the claw parts
#define EM31_ETC_NO_FLINCH          (1UL << 7)  // while set, Em31_Damage restores Tmp_routine and runs Em31_Move instead of flinching; set during the hit window of mv02/mv06/mv0b and on every frame of mv04 and mv07, cleared when those motions end (mv04 only at the end of its swipe; mv02's early abort does not clear it)
#define EM31_ETC_CORE_EXPOSED       (1UL << 8)  // set when the Em31_mv07 motion ends; until then Em31_die00 sets Life to 10 and returns instead of dying
#define EM31_ETC_FLINCHING          (1UL << 9)  // set when Em31_dm00 starts, cleared at its frame 15

/* Bits of PARTS_W.Be_flg (JOINT.H), file-local to this overlay's parts -- JOINT.H documents that
 * field's meaning as per-overlay */
#define EM31_PARTS_BE_SHELL_CLOSED  (1UL << 10) // ko_joint_trans2 scales the part by its own Size_x/y/z; set at init on parts 3 and 6-8 with Size_y 0x200 (cleared again on 6-8 for Type 2/3). Em31_mv0a grows each of these while the bit is set and clears it once Size_y reaches 0x1000; it also sets it on parts 0-2 (1 and 2 through the literal 0xC00) and clears those at case 7
#define EM31_PARTS_BE_STOWED        (1UL << 14) // part is not drawn (ko_joint_trans2); set on all 18 parts for Type 2/3. Em31_mv09 and Em31_mv0c clear it on parts 4-8 and set it again later; Em31_mv0a hides part 3 (literal 0x4800) and unhides it when it starts to grow

// The project declares Rnd() as UCHAR; the overlay code uses the full int result in register v0 (no zero-extension after the call).
#define Rnd() (((INT (*)())Rnd)())

#ifdef OVL_34
#define EM_MAIN      Em231
#define EM_PLDAMEGE  Pldamege_Em231
#define EM_PLDIE     Pldie_Em231
#else
#define EM_MAIN      Em131
#define EM_PLDAMEGE  Pldamege_Em131
#define EM_PLDIE     Pldie_Em131
#endif

struct tagEM31_FREE
{
    UCHAR Dm_timer0;        // damage-reaction step timer
    UCHAR Dm_cnt;           // damage-reaction hit counter
    UCHAR At_timer;         // attack-cooldown timer
    UCHAR plus_life;        // regeneration tick counter while life is low and life_timer is active
    USHORT Etc_flg;         // misc motion bit flags
    SCHAR Iki_timer;  // breathing-animation step index
    CHAR Me_timer1;         // core "me" sub-motion repeat counter
    UCHAR Me_r_0;           // core "me" sub-motion dispatch index
    UCHAR Me_r_1;           // core "me" sub-motion state step
    SHORT Me_timer0;        // core "me" sub-motion SA-offset step value
    USHORT life_timer;      // frames left during which low-life regeneration is active
    UCHAR Yane_cnt;         // only cleared at init
    UCHAR Yane_no;          // cleared at init and has bit 4 randomly ORed in; no reader found
    UCHAR ikaku_num;        // threat/intimidation-display repeat counter
    UCHAR Mg_rout0;         // breath/smoke-effect routine step
    SCHAR Mg_timer0;  // breath/smoke-effect step timer
    SHORT Mg_dir;           // breath/smoke-effect direction, toward the player
    UCHAR Fire_c;           // fire/burn-reaction counter
};

/*
    per-frame entry: calls Root_ck, then unless Stop_flg bit 0x20000000 is
    set runs the timers, Life regeneration (not in easy mode) and breathing,
    dispatches on Routine_0, then updates the magnum spray, neck, eye,
    sequence sound and collision
 */
VOID EM_MAIN(ENEMY_WORK* pEm);

/*
    callback registered in G.pPldamage_Em, run on the player work;
    dispatches on Routine_1 through Pldamage_Em31_tbl
 */
VOID EM_PLDAMEGE(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    callback registered in G.pPldie_Em, run on the player work; dispatches
    on Routine_1 through Pldie_Em31_tbl
 */
VOID EM_PLDIE(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty; not referenced in EM31.C
 */
static VOID Em31_after(ENEMY_WORK* pEm);

/*
    sets life, work fields, hit box, callbacks and the starting part scales.
    starts in Routine_1 7 (Em31_mv0a); Type 2 instead waits in Em31_mv08
    and Type 3 starts in Em31_mv0c, both with every part hidden and no shadow
 */
static VOID Em31_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    dispatches through Em31_Move_type by Type & 0x3F
 */
static VOID Em31_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs the branch routine, then the move routine, for Routine_1 from the
    Type 0 tables (also used by Type 3)
 */
static VOID Em31_Move_type00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    same with the Type 1 tables; the AI switches to Type 1, starting at
    Em31_mv07, when life_timer runs out or Life drops below 100
 */
static VOID Em31_Move_type01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    same with the Type 2 tables (Em31_mv08 and Em31_mv09)
 */
static VOID Em31_Move_type02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    always sets Routine_1 to 1; the two Goto00_ck results are discarded.
    since the move dispatch re-reads Routine_1, Em31_mv00 is not reached
    through these tables
 */
static VOID Em31_mv00_br(ENEMY_WORK* pEm);

/*
    starts motion 0 with the body yaw lock cleared, then keeps playing it
 */
static VOID Em31_mv00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Type 0 approach AI: switches to Type 1 and Em31_mv07 when life_timer is
    0 or Life < 100. facing the player within 1500 it picks mv05 and
    returns; otherwise it may pick mv02, mv04 or mv0b from range, bearing,
    At_timer and the player's Damage_cnt. when one of those three is picked
    and the player's life is 1..59, ikaku_num is bumped (Em31_dm00 bumps it
    too): below 3 the pick becomes mv03, else the count resets
 */
static VOID Em31_mv01_br(ENEMY_WORK* pEm);

/*
    Type 1 approach AI: picks mv05 when facing the player within 1500, or
    mv06 when At_timer and the player's Damage_cnt are 0 and the boss faces
    the player within 3000 (mv06 wins)
 */
static VOID Em31_mv01_br1(ENEMY_WORK* pEm);

/*
    walks toward the Root_ck waypoint (motion 1, or 2 with a slower turn for
    odd Type), pushing Spd_x up while outside the current cut area. when the
    motion loops, plays sound 9 at random (odd Type) or sound 13 on every
    second loop (even Type)
 */
static VOID Em31_mv01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty
 */
static VOID Em31_mv02_br(ENEMY_WORK* pEm);

/*
    swing attack (motion 6, entered at frame 15 when the player's life is
    over 60): during the sequence's hit frames damages the player for 20
    near the hand, and spawns ground effects and screen shake where the
    probe below the hand finds ground; at frame 40 with the player within
    3000 it chains a second swing (motion 7), first clearing the player's
    Damage_cnt if its bit 7 is set and the player is alive. ends in mv01;
    aborts early (frames 6-18 of the first swing) if the player gets out of
    range or angle
 */
static VOID Em31_mv02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    AI during mv03: switches to Type 1 and mv07 when life_timer is 0 or
    Life < 100; from frame 11, with the player's Damage_cnt 0, switches to
    mv04 (clearing ikaku_num) when the player ahead within 1500 is moving
    toward the boss; from frame 26 returns to mv01 once not facing the
    player or beyond 5000
 */
static VOID Em31_mv03_br(ENEMY_WORK* pEm);

/*
    plays motion 0x17; when it ends within 3400 either continues with the
    motion 6 swing (1 in 4, no hit test, back to mv01 at frame 18) or goes
    to mv02, else returns to mv01
 */
static VOID Em31_mv03(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty
 */
static VOID Em31_mv04_br(ENEMY_WORK* pEm);

/*
    left-hand grab; the catch itself does no damage and holds the player at
    the hand while the sequence's hit frames last. after a catch, if the
    player's life is below 21, takes 500 life and plays the finisher with
    the player in Routine_0 6 (the boss stays in its last stage); otherwise
    goes on to a right-hand swipe (15 damage; switches to motion 0x0B at
    frame 10 if it has not hit), or at random to mv02. a miss returns to
    mv01
 */
static VOID Em31_mv04(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    AI during Type 0 mv05: switches to Type 1 and mv07 when life_timer is 0
    or Life < 100; returns to mv01 when facing the player beyond 2500; picks
    mv04 when facing within 2500 with Timer0 below 10, the player's
    Damage_cnt 0 and Room_player_flg bit 2 set
 */
static VOID Em31_mv05_br(ENEMY_WORK* pEm);

/*
    Type 1 form: only returns to mv01 when facing the player beyond 2500
 */
static VOID Em31_mv05_br1(ENEMY_WORK* pEm);

/*
    backs away for 40 frames, playing the walk motion in reverse while
    turning toward the player, then returns to mv01 or, facing the player
    within 3000, picks Routine_1 2 or 4 (at random; always 4 once the
    player's life is 0 or less)
 */
static VOID Em31_mv05(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty
 */
static VOID Em31_mv06_br(ENEMY_WORK* pEm);

/*
    Type 1 attack (motion 0x0C or 0x0D at random): while the hit frames are
    on, tests points by part 6 and calls Pl_life_down(5, 0) twice; the
    second result picks the player's death or damage routine. ends in mv01
 */
static VOID Em31_mv06(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty
 */
static VOID Em31_mv07_br(ENEMY_WORK* pEm);

/*
    transformation roar (motion 0x0E): effects, part tints, a wider hit box
    and morph changes that start the breathing cycle; holds Life at 9000
    while it plays, then restores the entry Life capped at 100, sets
    EM31_ETC_CORE_EXPOSED and returns to mv01
 */
static VOID Em31_mv07(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    when Sce_free0 bit 4 is set, switches to Em31_mv09 at the
    Em31_mv08_pod position indexed by Sce_free0 bits 0-3
 */
static VOID Em31_mv08_br(ENEMY_WORK* pEm);

/*
    Type 2 wait, undamageable: case 1 jumps to a random one of the first
    three Em31_mv08_pod points with a random heading, then reloads a 15-30
    frame countdown; case 2 sets Type bit 0x4000 and Life -1; case 3 (where
    Em31_Init starts it) only reloads Timer0
 */
static VOID Em31_mv08(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty
 */
static VOID Em31_mv09_br(ENEMY_WORK* pEm);

/*
    Type 2 appearance: unhides parts 4-8, adds to Pos_y for five frames and
    attacks with hit tests, then (after a wait if Sce_free0 bit 5 is set)
    pulls back and returns to mv08, hiding the parts again. if the boss's
    Damage_cnt low bits are set during the second attack stage (Routine_2
    2-3), the pull back starts at once. bit 5 also replaces the fast pull
    back with Pos_y -= 10 per frame and ends in mv08 case 2
 */
static VOID Em31_mv09(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty
 */
static VOID Em31_mv0a_br(ENEMY_WORK* pEm);

/*
    scripted appearance, stepped by Sce_free0 bits 0 and 2 (sets bit 1 on
    the way): wobbles and grows parts with effects, moves the eye, then
    drops to the floor and returns to mv01. every call writes the breathing
    curve into the Size of parts 0-2; it affects drawing only until case 7
    clears their scale bit
 */
static VOID Em31_mv0a(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty
 */
static VOID Em31_mv0b_br(ENEMY_WORK* pEm);

/*
    right-hand swipe (motion 9 from frame 1): 30 damage on a hit, ground
    effects and screen shake; switches to motion 0x0B the first time it
    reaches frame 10, hit or not (a hit does not set Timer3); ends in mv01
 */
static VOID Em31_mv0b(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty
 */
static VOID Em31_mv0c_br(ENEMY_WORK* pEm);

/*
    Type 3 scripted loop: once Sce_free0 bit 0 is set, plays a room motion
    while moving and unhiding parts 4-8, jitters in place, plays a second
    room motion, hides the parts and starts over
 */
static VOID Em31_mv0c(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    once only, enables the colour tint on claw parts 6-8. declared INT but
    returns no value
 */
static INT Em31_Tume_color(ENEMY_WORK* pEm);

/*
    damage routine. on Routine_2 0: spawns blood and the effects for the
    damage type in Routine_1 and wakes the eye. if EM31_ETC_FLINCHING is
    set, restores Tmp_routine and runs Em31_dm00. else adds to the flinch
    count (unless SKIP_DM_ACCRUAL) and restores Tmp_routine and runs
    Em31_Move, unless the count is at least 12 and NO_FLINCH is clear, when
    it resets the count and runs Em31_dm00. other Routine_2 values go
    straight to Em31_dm00
 */
static VOID Em31_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    effects for damage types 10 and 16: one each on parts 2, 0, 5, 15, 13,
    10 and 3
 */
static VOID Em31_firedm(ENEMY_WORK* pEm);

/*
    effects for damage type 11: one each on parts 2, 0, 5, 15, 4 and 10
 */
static VOID Em31_ryudm(ENEMY_WORK* pEm);

/*
    effects for damage type 9: two each on parts 2, 0, 15 and 4
 */
static VOID Em31_bomdm(ENEMY_WORK* pEm);

/*
    effects for damage type 17: one each on parts 2, 0, 1, 3, 5 and 10, then
    a second on parts 2 and 0
 */
static VOID Em31_dm_type17(ENEMY_WORK* pEm);

/*
    effects for damage type 14: at random offsets, two on part 2 and one
    each on parts 0, 1, 12, 13, 10, 4 and 16; then one without offset on
    parts 1, 12 and 4
 */
static VOID Em31_spdm(ENEMY_WORK* pEm);

/*
    while EF->Mg_rout0 is nonzero (started by damage types 5 and 6), spawns
    eight effects per frame in a line leading away from the player (two more
    on the first frame), for three frames. the Damage_no % 3 test only
    changes the unused y of the step vector
 */
static VOID Em31_mgdm(ENEMY_WORK* pEm);

/*
    flinch: plays motion 3 or 4 by the facing test, bumping ikaku_num, and
    returns to mv01 at frame 15 or when the motion ends; at frame 15, if the
    damage type still in Routine_1 is 14, spawns its effects again
 */
static VOID Em31_dm00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty; not referenced in EM31.C
 */
static VOID Em31_dm01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Routine_0 3: runs Em31_die00 whatever the damage type
 */
static VOID Em31_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    death: spawns hit effects; before EM31_ETC_CORE_EXPOSED sets Life to 10
    and returns to the previous routine. otherwise plays motion 0x0A with
    effects, marks the enemy dead, then recolours and enlarges the shadow
 */
static VOID Em31_die00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    calls through Em31_sce[Routine_1], although that table is empty
 */
static VOID Em31_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty; not referenced in EM31.C
 */
static VOID Em31_sce00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty handler for Routine_0 7
 */
static VOID Em31_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player handler: marks the player busy, disables neck rotation, plays a
    sound, then holds frame 0 of motion 0 while turning toward G.pEnemy[2]
 */
static VOID Em31_pldm00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player death handler: plays the death motion placed by its null point,
    with effects, tints on parts 8 and 0, sounds and vibration
 */
static VOID Em31_pldie00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    moves the eye toward its destination angles (Em31_me_tate_d/yoko_d)
    and scrolls the UVs of the listed eye polygons of pP_ptr by this
    frame's movement
 */
static VOID Em31_core_me_mv(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    dispatches on EF->Me_r_0 through Em31_core_me_sa_tbl
 */
static VOID Em31_core_me_sa(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    eye morph state 0: does nothing
 */
static VOID Em31_core_mv00(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    eye morph state 1 (set on damage): raises the part's morph weight to
    0x1000, picks a random eye destination, lowers the weight back to 0,
    centres the eye and returns to state 0
 */
static VOID Em31_core_mv01(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    eye morph state 2 (set at death): raises the morph weight to 0xC00, then
    swings it down and up by 500 per frame, four frames each way. picks a
    new random eye destination on every call, including while rising
 */
static VOID Em31_core_mv02(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    rebuilds pEm->M and returns in pM the matrix composed along parts
    0, 1, 2, 4, 5, 6
 */
static VOID Em31_hand(ENEMY_WORK* pEm, MATRIX* pM);

/*
    the same along parts 0, 1, 2, 9, 10, 11 (left hand)
 */
static VOID Em31_hand_left(ENEMY_WORK* pEm, MATRIX* pM);

#endif    // EM31_H
