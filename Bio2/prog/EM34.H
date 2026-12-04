/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\EM34.H
 */
#ifndef EM34_H
#define EM34_H

#include "DEF\TYPES.H"
#include "MAIN.H"
#include "EM_SUB.H"
#include "SPL.H"
#include "DEF\FLAG.H"

// start of this overlay's work area (EM34_FREE): 4 bytes into ENEMY_WORK.Free
#define EM_FREE_AREA(pEm) ((UCHAR*)&(pEm)->Free[1])

// cooldown in frames before the grab attack (Em34_mv0f) can be chosen again: the
// byte that follows the EM34_FREE struct in the work area
#define EM34_GRAB_TIMER(pEm) (EM_FREE_AREA(pEm)[sizeof(EM34_FREE)])

// the casts make the calls in this overlay narrow the four Direction_ck
// arguments to 16 bits; the shared prototype takes LONG
#define Direction_ck(Hx, Hz, Tx, Tz) Direction_ck((SHORT)(Hx), (SHORT)(Hz), (SHORT)(Tx), (SHORT)(Tz))

#ifdef OVL_36
#define EM_MAIN      Em234
#define PLDAMEGE_EM  Pldamege_Em234
#define PLDIE_EM     Pldie_Em234
#else
#define EM_MAIN      Em134
#define PLDAMEGE_EM  Pldamege_Em134
#define PLDIE_EM     Pldie_Em134
#endif

// bit of pEm->pSin_parts_ptr[26].Be_flg (part 26 is this enemy's neck part,
// pEm->Neck_no). PARTS_W.Be_flg bit 0x4000 keeps ko_joint_trans2 from drawing a
// part; part 26 is then drawn by the vertex-blend pass (Em34_after), which runs
// while Type bit 0 is set. set with that bit (Em34_Init for a nonzero spawn
// Type, Em34_mv00 sub-steps 5 and 6); cleared by Em34_Init for spawn Type 0
#define EM34_PARTS_BE_HEAD_GONE  0x4000

struct tagEM34_FREE
{
    SHORT Kabe_dir;          // wall-following target direction (Em34_mv05_dir)
    USHORT Etc_flg;          // misc motion bit flags, see EM34_EF_* below
    UCHAR Dm_timer0;         // damage-reaction step timer
    UCHAR Dm_cnt;            // damage-reaction hit counter
    UCHAR At_timer;          // attack-cooldown timer
    UCHAR Kabe_no;           // wall-following SCA direction index
    UCHAR Mg_rout0;          // breath/smoke-effect routine step
    SCHAR Mg_timer0;   // breath/smoke-effect step timer
    SHORT Mg_dir;            // breath/smoke-effect direction, toward the player
    SHORT Jyu;               // fall-acceleration ramp subtracted from the gravity add
    UCHAR Tj_r;              // jump/trajectory routine selector
    UCHAR Iki;               // breathing-animation step index
    UCHAR Kuchi_r0;          // mouth-motion routine step
    UCHAR Kuchi_r1;          // mouth-motion sub-state
    SHORT Kuchi_t0;          // mouth jaw-open SA-offset step value
    SHORT Kuchi_t1;          // mouth jaw target amount
    CHAR Kuchi_t2;           // mouth-motion wait counter
    SCHAR Kuchi_t3;    // mouth-motion one-shot direction-change flag
    SHORT Kubi_dir_z;        // only cleared at init
    UCHAR J_timer0;          // jump-attack step timer
    UCHAR J_timer1;          // jump-attack secondary step timer
    UCHAR Kuchi_no;          // upper-jaw SA-entry index
    UCHAR Kuchi_no1;         // lower-jaw SA-entry index
    UCHAR Jump_num;          // number of jumps queued
    UCHAR Kin_cnt;           // counts frames with the player near; past 150, with Cu_cnt >= 2, starts routine 0xB01
    USHORT Etc_timer;        // general-purpose motion timer
    UCHAR Cu_cnt;            // attack-choice cooldown counter
    UCHAR Up_cnt;            // times routine 0x501 was chosen; 5 or more can start the jump routine
};

// EM34_FREE.Etc_flg bits (EM34.C)
#define EM34_EF_DM_REACT       0x0001  // EM_MAIN: damage-reaction timer (Dm_timer0/Dm_cnt) is counting down
#define EM34_EF_ATK_HIT        0x0002  // this attack has already landed on the player once; blocks a second hit until the routine restarts
#define EM34_EF_JUMPING        0x0004  // a leap/dive attack is in progress; cleared when the enemy enters the wall/ceiling-dismount routine (Em34_mv06)
#define EM34_EF_WALL_REDIR     0x0008  // the fall has already been redirected into the wall-climb routine (Routine_0 = 0x701); blocks re-triggering it
#define EM34_EF_FALLING        0x0010  // past the jump's apex (Spd_y has turned positive); switches in the falling animation and widens the turn-toward-player rate
#define EM34_EF_ON_LEDGE       0x0020  // landed with Ground == -3600 (a raised ledge); narrows the attack hitbox and changes target/area selection in several routines
#define EM34_EF_WIDE_CK        0x0040  // requests the wider 0x600 Sca_ck_em collision radius for this frame; read once and cleared in EM_MAIN
#define EM34_EF_JUMP_PEND      0x0080  // set when a leap/dive attack launches, cleared by the landing code; while set, Em34_die00 returns to the Tmp_routine attack and runs Em34_Move instead of continuing the death
#define EM34_EF_JUMP_SWAPPED   0x0100  // that Em34_die00 redirect has fired; once this is set and EM34_EF_JUMP_PEND is clear, Em34_Move forces Routine_0 to the death transition
#define EM34_EF_DM_FRAME       0x0200  // set only around the Em34_Move call made from the damage path; lets Em34_mv04 trigger its recoil reaction for the hit just taken
#define EM34_EF_DM_POSE        0x0400  // Em34_dm00's knockback pose is running; gates Em34_Damage_33 from re-dispatching the normal hit reaction while it plays
#define EM34_EF_EYE_FIXED      0x0800  // the death pose has fixed the eye-core targets; disables the random eye-wander destination updates in EM_MAIN
#define EM34_EF_ATK_FULL       0x1000  // the attack hitbox is already full size; disables the gradual Atd width ramp-up in EM_MAIN

// the declarations below with no parameter list, and the callees left with no
// prototype in scope (arguments passed unnarrowed), are part of the matching
// build; keep them as written

/*
    per-frame entry point. sets Dest (Root_ck toward the player; the player's
    position when outside every area) and, unless Stop_flg bit 29 is set, counts
    down the damage and work timers, sizes the shadow (Type bit 0), runs
    Em34_pos_set and the Routine_0 handler, updates the spray effect, mouth,
    neck, eyes and sequence sound, places collision box 1 at part 26, does the
    collision checks against the player and the scenery, grows collision box 0
    back toward 1400 unless EM34_EF_ATK_FULL is set, and hides the shadow
    (Be_flg bit 0x400) while Ground is nonzero
*/
VOID EM_MAIN(ENEMY_WORK* pEm);

/*
    pTafter_func callback of the GAME.C draw loop: while Type bit 0 is set,
    blends and draws part 26 (Em34_Jh_move)
*/
static VOID Em34_after(ENEMY_WORK* pEm);

/*
    Routine_0 case 0: sets life, timers, collision boxes, eyes, shadow,
    player-damage handlers and the vertex-blend buffers. spawn Type 0 sets the
    first form, with its shadow off and waiting in Em34_mv0d (Type becomes
    0x4000); any other Type becomes Type 3, the second form (Type bit 0),
    starting in Em34_mv04 with less life
*/
static VOID Em34_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Routine_0 case 1: dispatches by Type & 0x3F through Em34_Move_type; then,
    if a death deferred by Em34_die00 is pending and the jump has landed
    (JUMP_SWAPPED set, JUMP_PEND clear), switches to the death routine
*/
static VOID Em34_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs the branch function, then the move function, for Routine_1
*/
static VOID Em34_Move_type00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    same code as Em34_Move_type00, using the same two tables
*/
static VOID Em34_Move_type01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    makes two Goto00_ck calls and discards the results; no effect
*/
static VOID Em34_mv00_br(ENEMY_WORK* pEm);

/*
    change to the second form: while invulnerable, with Life reset to 700 (500
    easy), plays the motions that drive the morph weights down and sets Type
    bit 0; then waits for Sce_free0 bit 4 (0x10) before going to Em34_mv03
*/
static VOID Em34_mv00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    mv01 decisions: starts the arm swipes (mv02) when facing the player closer
    than 4000 and At_timer is 0; the back-off walk (mv08), when roughly facing
    the player closer than 2000, wins over it. Life below 700 starts the change
    of form (mv00), makes the enemy invulnerable and wins over both
*/
static VOID Em34_mv01_br(ENEMY_WORK* pEm);

/*
    walks toward Dest; after more than 90 frames against the scenery, steers
    away from the centre of the collision entry it hits for a few frames
*/
static VOID Em34_mv01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    no decisions (empty)
*/
static VOID Em34_mv02_br(ENEMY_WORK* pEm);

/*
    arm swipe with one arm (Timer2: 0 right, 1 left), chaining once into the
    other arm while the player is close and ahead. a hit (Pl_life_down of 15)
    damages or kills the player. returns to mv01, but after a hit or with the
    player dead plays a follow-up motion first; if the player is dead it then
    stays in mv02
*/
static VOID Em34_mv02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    mv03 decisions: from the player's distance, the facing and the timers and
    counters, picks the single attack (mv0e), grab (mv0f), leap (mv05, or mv0c
    while the player's Routine_1 is 5), charge (mv04), listed-point jump
    (mv10) or, with the player dead and close, mv0a. while on the ledge
    (EM34_EF_ON_LEDGE) picks only the leap, the jump (mv0b, Tj_r 5) or mv10
    as Routine_1 17
*/
static VOID Em34_mv03_br(ENEMY_WORK* pEm);

/*
    walks toward Dest, turning only once it has speed (always on the ledge).
    Kin_cnt adds up the frames spent within 3500 of the player off the ledge
    (moving away does not reset it); past 150, with Cu_cnt >= 2, it jumps
    (mv0b) and clears the count
*/
static VOID Em34_mv03(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    no decisions (empty)
*/
static VOID Em34_mv04_br(ENEMY_WORK* pEm);

/*
    charge toward Dest. while fast it hits a player in front of part 10
    (Pl_life_down of 20, never fatal). once within 4500 of the player, or on a
    hit reaction,
    it ends at a later motion loop in mv03 or a jump (mv0b)
*/
static VOID Em34_mv04(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    no decisions (empty)
*/
static VOID Em34_mv05_br(ENEMY_WORK* pEm);

/*
    leap at a point near the player, launched on motion frame 19. can hit from
    frame 16 up to the launch, and near the ground while falling (this one can
    be fatal); turns into the wall jump (mv07) on touching scenery high up while
    not facing the player, and lands into mv06
*/
static VOID Em34_mv05(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    no decisions (empty)
*/
static VOID Em34_mv06_br(ENEMY_WORK* pEm);

/*
    landing: clears the jump flags, sets EM34_EF_ON_LEDGE and shrinks box 0 on
    ground -3600, then returns to mv03, or sometimes to mv0a after a hit
*/
static VOID Em34_mv06(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    no decisions (empty)
*/
static VOID Em34_mv07_br(ENEMY_WORK* pEm);

/*
    wall jump after a leap: turns along the wall while slowing, slides down,
    turns toward the player, then falls, hitting near the ground (can be
    fatal), and lands into mv06. during the fall the horizontal speed is used
    only for the collision check, not added to the position
*/
static VOID Em34_mv07(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    mv08 decisions: starts the arm swipes (mv02) when facing the player at
    2500..4000 and At_timer is 0; Life below 700 starts the change of form
    (mv00) and wins over it
*/
static VOID Em34_mv08_br(ENEMY_WORK* pEm);

/*
    backs away, facing Dest, by playing the walk motion in reverse for 41
    frames, then returns to mv01
*/
static VOID Em34_mv08(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    no decisions (empty)
*/
static VOID Em34_mv09_br(ENEMY_WORK* pEm);

/*
    plays motion 10 once with its root speed, then goes to mv03
*/
static VOID Em34_mv09(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    no decisions (empty)
*/
static VOID Em34_mv0a_br(ENEMY_WORK* pEm);

/*
    plays motion 18 with its root speed, then goes to mv03; repeats while the
    player is dead
*/
static VOID Em34_mv0a(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    no decisions (empty)
*/
static VOID Em34_mv0b_br(ENEMY_WORK* pEm);

/*
    jump in a direction picked by Tj_r (0 at the player, 1-3 at random
    offsets, 4 away, 5 to a ground point in Em34_mv10_downpos), brakes after
    landing, then goes to mv03 (mv04 after a Tj_r 5 jump)
*/
static VOID Em34_mv0b(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    no decisions (empty)
*/
static VOID Em34_mv0c_br(ENEMY_WORK* pEm);

/*
    plays two motions (the second for 31 frames); then jumps (mv0b, Tj_r 4) if
    the player is outside the 0x400 turn window, else enters the leap (mv05) at
    its sub-step 1
*/
static VOID Em34_mv0c(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    no decisions (empty)
*/
static VOID Em34_mv0d_br(ENEMY_WORK* pEm);

/*
    first appearance: waits in place until Sce_free0 bit 0, then shows the
    shadow, drops to the ground, plays the landing motions and goes to mv01
*/
static VOID Em34_mv0d(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    no decisions (empty)
*/
static VOID Em34_mv0e_br(ENEMY_WORK* pEm);

/*
    single attack hitting in front of part 10 (Pl_life_down of 20, can be
    fatal), then back to mv03 or, sometimes after a hit, a jump (mv0b)
*/
static VOID Em34_mv0e(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    no decisions (empty)
*/
static VOID Em34_mv0f_br(ENEMY_WORK* pEm);

/*
    grab: puts the player in the Em34 damage routine (or the death routine when
    the damage kills; Pl_life_down of 70, or of Life - 100 when Life is above
    170), holds the player to this motion with effects and vibration, then sets
    long attack cooldowns and returns to mv03
*/
static VOID Em34_mv0f(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    no decisions (empty)
*/
static VOID Em34_mv10_br(ENEMY_WORK* pEm);

/*
    jump to a point of Em34_mv10_pos picked at random from those Em34_pos_set
    listed (Routine_1 17 jumps lower than 16), then fall and land into mv06
*/
static VOID Em34_mv10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    gives part 19 - Flg * 5 (the end of one arm chain) a colour tint: Be_flg bit
    0x80 makes the draw pass apply Model_color_plus with Free[] values 0x40 and
    0x30. declared INT but returns no value
*/
static INT Em34_Tume_color(ENEMY_WORK* pEm, ULONG Flg);

/*
    damage effects for weapon id 10: six effects on body parts
*/
static VOID Em34_firedm(ENEMY_WORK* pEm);

/*
    damage effects for weapon id 11: six effects on body parts
*/
static VOID Em34_ryudm(ENEMY_WORK* pEm);

/*
    damage effects for weapon id 9: eight effects on body parts
*/
static VOID Em34_bomdm(ENEMY_WORK* pEm);

/*
    damage effects for weapon id 17: fourteen effects on body parts
*/
static VOID Em34_dm_type17(ENEMY_WORK* pEm);

/*
    damage effects for weapon id 14: nine effects with random offsets and three
    more without
*/
static VOID Em34_spdm(ENEMY_WORK* pEm);

/*
    called every frame. after a weapon id 5 or 6 hit sets Mg_rout0, spawns a
    trail of effects at part 9 height, leading away from the player, over three
    frames
*/
static VOID Em34_mgdm(ENEMY_WORK* pEm);

/*
    Routine_0 case 2: Em34_Damage_33 while Type bit 0 is clear, else
    Em34_Damage_34. Routine_1 holds the weapon id
*/
static VOID Em34_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    first-form hit: spawns the hit effects and adds the weapon's Em34_Dm_cnt to
    Dm_cnt. below 12 the interrupted routine is restored and run; otherwise the
    stagger (Em34_dm00) plays. a hit during the stagger continues it
*/
static VOID Em34_Damage_33(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    stagger motion; EM34_EF_DM_POSE is set while it plays, then goes to mv01
    and ends the hit invulnerability
*/
static VOID Em34_dm00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    second-form hit, no stagger: spawns the hit effects, restores the
    interrupted routine (sometimes replacing it with a jump or a leap) and runs
    it with EM34_EF_DM_FRAME set. also adds to Dm_cnt, which it never tests,
    and adds 20 to Etc_timer
*/
static VOID Em34_Damage_34(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty; nothing in EM34.C calls it
*/
static VOID Em34_dm01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Routine_0 case 3: runs Em34_die00
*/
static VOID Em34_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Routine_0 case 4: dispatches Routine_1 through Pldamage_Em34_tbl, the
    player damage handlers, with this enemy's work
*/
static VOID Em34_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty; nothing in EM34.C calls it
*/
static VOID Em34_sce00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Routine_0 case 7: does nothing
*/
static VOID Em34_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player grab reaction (pEm is the player): slides to Base_pos while turning
    to Timer1, follows the motion's null point, is thrown with blood effects,
    gets up and returns to normal control
*/
static VOID Em34_pldm00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty; nothing in EM34.C calls it
*/
static VOID Em34_pldm01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player death from an arm swipe (pEm is the player; Routine_1 is the arm, 0
    right, 1 left): blood effects and vibration while the death motion plays.
    also tints part 0 (Routine_1 0) or part 1. for Routine_1 0 the player's
    part 8 is also re-parented to part 18 of G.pEnemy[2] and given Be_flg bit
    0x4000
*/
static VOID Em34_pldie00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player death from the grab (pEm is the player): slides into place, follows
    the motion's null point, tints several parts, is thrown, then plays a final
    motion from the player's own motion data
*/
static VOID Em34_pldie01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    while Type bit 0 is set, runs the Kuchi_r0 mouth handler on pP_ptr and
    applies its morph weights (Sa_parts_allmv)
*/
static VOID Em34_kuchi_move(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    mouth motion 0: fades two morph weights, then drives one weight at a time
    from the Em34_iki wave, cycling through three of them
*/
static VOID Em34_kuchi_mv0(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    mouth motion 1: opens in stages, then swings between two morph weights
    toward random targets until the wait counter runs out, closes and returns
    to motion 0. no code in EM34.C sets Kuchi_r0 to 1
*/
static VOID Em34_kuchi_mv1(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    mouth motion 2: picks one of two morph weights (and the other as partner),
    raises it, slowly accelerating, to a random target (the partner rises at a
    third of the rate, capped at 0x1000 - target), then goes to motion 6.
    no code in EM34.C sets Kuchi_r0 to 2
*/
static VOID Em34_kuchi_mv2(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    mouth motion 3: drives the chosen weight down to -824 and its partner to 0,
    brings the chosen weight back to 0, then returns to motion 0
*/
static VOID Em34_kuchi_mv3(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    mouth motion 4: as motion 2 with an eight times faster acceleration
*/
static VOID Em34_kuchi_mv4(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    mouth motion 5: lowers both chosen weights to 0, then returns to motion 0
*/
static VOID Em34_kuchi_mv5(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    mouth motion 6: moves the two chosen weights back and forth against each
    other toward random targets; does not leave by itself
*/
static VOID Em34_kuchi_mv6(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    handler this overlay registers in G.pPldamage_Em; pEm is the player.
    dispatches its Routine_1 through Pldamage_Em34_tbl
*/
VOID PLDAMEGE_EM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    handler this overlay registers in G.pPldie_Em; pEm is the player.
    dispatches its Routine_1 through Pldie_Em34_tbl
*/
VOID PLDIE_EM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    sets up the vertex-blend group on part 26 (Jh_set with Em34_jh0_head) at
    Mem_top and returns the next free address
*/
static ULONG Em34_Jh_init(ENEMY_WORK* pEm, ULONG Mem_top);

/*
    blends the vertices of part 26 between parts 10 and 26 and draws it
*/
static VOID Em34_Jh_move(ENEMY_WORK* pEm);

/*
    points pEnemy_ptr at the player and rebuilds the part 26 matrix with a yaw
    toward the player and, while Type bit 0 is set, a Z tilt computed from four
    morph weights of part 10
*/
static VOID Em34_kubi(ENEMY_WORK* pEm);

/*
    death: sets the enemy's death flag (Em_dead_flg_on) and replays the
    second-form hit effects; if a jump is in progress, runs it first and defers
    the death. otherwise sets Sce_free0 bit 2, plays the death motions with blood
    effects, fades the shadow colour, shrinks eight parts, twitches a morph
    weight of part 10 and finally holds the pose
*/
static VOID Em34_die00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    rotates the local speed pSpd by the yaw Dir into pEm->Spd_x/y/z
*/
static VOID Em34_dir_spd(ENEMY_WORK* pEm, SHORT Dir, SVECTOR* pSpd);

/*
    returns the heading along a wall nearer to Cdir_y: with base 0x400 when bit
    0 of Ck is clear, else 0, returns base or base + 0x800
*/
static ULONG Em34_kabe_dir(ENEMY_WORK* pEm, SHORT Ck);

/*
    rebuilds pEm->M and composes into pM the matrix of part 18 through parts 0,
    9, 10 and 15..18
*/
static VOID Em34_hand_right(ENEMY_WORK* pEm, MATRIX* pM);

/*
    rebuilds pEm->M and composes into pM the matrix of part 13 through parts 0,
    9, 10 and 11..13
*/
static VOID Em34_hand_left(ENEMY_WORK* pEm, MATRIX* pM);

/*
    compares the freshly composed matrix of part 19 (Foot_no 0) or 14 with its
    Workm: Mode 0 shifts Pos_x/z by the difference, otherwise its length is
    stored in Spd_x. nothing in EM34.C calls it
*/
static VOID Foot_set_Em34(ENEMY_WORK* pEm, ULONG Mode, ULONG Foot_no);

/*
    steps eye No (Em34_Me) toward its destination, within its limits, and
    scrolls its texture UVs by this frame's movement
*/
static VOID Em34_core_me_mv(ENEMY_WORK* pEm, UCHAR No);

/*
    sets the destination of eye No: D_x vertical (Tate_d), D_y horizontal
    (Yoko_d). the old-style (K&R) declaration and definition are needed by the
    matching build: the arguments are passed as unnarrowed ints
*/
static VOID Em34_core_set_dest();

/*
    writes to pSv->vx/vz the point L from the player toward pEm and returns its
    XZ distance from pEm. with Flg set and that point inside scenery, tries the
    Em34_hosei_pos offsets from the player in order (the last stays if all are
    blocked)
*/
static ULONG Em34_pl_pos(ENEMY_WORK* pEm, SVECTOR* pSv, ULONG L, USHORT Flg);

/*
    chooses area 0 or 1 (random between Pos_x -15000 and -11800), lists in
    Em34_uppos_no the Em34_mv10_pos points of that area (the other area on the
    ledge) that lie within the 0x270 turn window, with their count in
    Em34_uppos, and stores in Em34_pl_downpos_no the Em34_mv10_downpos point of
    the chosen area nearest the player
*/
static VOID Em34_pos_set(ENEMY_WORK* pEm);

#endif    // EM34_H
