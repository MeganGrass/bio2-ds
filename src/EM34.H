/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\EM34.H
 */

#ifndef EM34_H
#define EM34_H

#include "TYPES.H"

#include "EM\EM_BE.H"
#include "EM_SUB.H"
#include "JOINT.H"
#include "SCE1.H"

#define EM_FREE_AREA(pEm) ((UCHAR*)&(pEm)->Free[1])    // start of the EM34_FREE work area, 4 bytes into ENEMY_WORK.Free

// entry names; OVL_36 selects the second copy of this overlay
#ifdef OVL_36
#define EM_MAIN      Em234
#define PLDAMEGE_EM  Pldamege_Em234
#define PLDIE_EM     Pldie_Em234
#else
#define EM_MAIN      Em134
#define PLDAMEGE_EM  Pldamege_Em134
#define PLDIE_EM     Pldie_Em134
#endif

#define TYPE_34_1ST_FORM  0    // Id 0x34 spawn Type: first form
#define TYPE_34_2ND_FORM  3    // Type stored for any nonzero spawn value (rooms use 2 and 3): second form, no random jumps

#define EM34_PARTS_BE_HEAD_GONE  0x4000    // part 26 Be_flg: PARTS_BE_NO_DRAW, drawn by Em34_after instead

#define EM34_EF_DM_REACT       0x0001  // EM34_FREE.Etc_flg: Dm_timer0 / Dm_cnt are counting down (EM_MAIN)
#define EM34_EF_ATK_HIT        0x0002  // an attack hit the player; mv02, mv04, mv06 and mv0e read it to pick the follow-up
#define EM34_EF_JUMPING        0x0004  // leaping or jumping; cleared on landing (mv06, mv0b); blocks the random jump in Em34_Damage_34
#define EM34_EF_WALL_REDIR     0x0008  // mv05 already switched to the wall jump (mv07); cleared on landing
#define EM34_EF_FALLING        0x0010  // past the apex of a leap or jump (Spd_y > 0); mv05 then hits near the ground and turns faster
#define EM34_EF_ON_LEDGE       0x0020  // on the ledge (Ground -3600); mv06 shrinks box 0, mv03_br, mv03, mv05 and Em34_pos_set branch on it
#define EM34_EF_WIDE_CK        0x0040  // adds SCA_EM_WALL to the Sca_ck_em mask for one frame; EM_MAIN reads and clears it
#define EM34_EF_JUMP_PEND      0x0080  // a leap or jump is in the air; Em34_die00 then runs Em34_Move instead of starting the death
#define EM34_EF_JUMP_SWAPPED   0x0100  // Em34_die00 deferred the death; with JUMP_PEND clear, Em34_Move starts the death routine
#define EM34_EF_DM_FRAME       0x0200  // set around the Em34_Move call in Em34_Damage_34; mv04 reacts to the hit just taken
#define EM34_EF_DM_POSE        0x0400  // the Em34_dm00 stagger is playing; Em34_Damage_33 continues it instead of a new reaction
#define EM34_EF_EYE_FIXED      0x0800  // death pose fixed the eye targets; EM_MAIN stops the random eye wander
#define EM34_EF_ATK_FULL       0x1000  // box 0 keeps its size; EM_MAIN does not grow it

#define EM34_SEQ_EVENT         0x00010000  // frame word: trigger frame (hit test or footfall, by handler)

#define EM34_SCE_APPEAR    0x0001  // Sce_free0, set by the script: Em34_mv0d appears
#define EM34_SCE_2ND_FORM  0x0002  // set by the overlay, read by the room: second form
#define EM34_SCE_DYING     0x0004  // set by Em34_die00, read by the room
#define EM34_SCE_CHANGED   0x0008  // set by Em34_mv00 when the change of form ends, read by the room
#define EM34_SCE_RESUME    0x0010  // set by the script: Em34_mv00 goes to mv03

#define EM34_R1_CHANGE              0   // ENEMY_WORK.Routine_1 of EM_R0_MOVE (Em34_mv_type00): change to the second form
#define EM34_R1_WALK                1   // first form walk
#define EM34_R1_SWIPE               2   // arm swipe
#define EM34_R1_CHASE               3   // second form walk
#define EM34_R1_CHARGE              4   // charge
#define EM34_R1_LEAP                5   // leap at the player
#define EM34_R1_LAND                6   // landing
#define EM34_R1_WALL_JUMP           7   // jump off a wall
#define EM34_R1_BACK_OFF            8   // back off
#define EM34_R1_MOT10               9   // play motion 10
#define EM34_R1_MOT18               10  // play motion 18
#define EM34_R1_JUMP                11  // jump
#define EM34_R1_WINDUP              12  // two motions, then jump or leap
#define EM34_R1_APPEAR              13  // first appearance
#define EM34_R1_ATCK                14  // single attack
#define EM34_R1_GRAB                15  // grab
#define EM34_R1_POINT_JUMP          16  // jump to a listed point
#define EM34_R1_LEDGE_JUMP          17  // lower jump to a listed point

#define EM34_CHANGE_FALL            1   // Routine_2 of Em34_mv00: motion 11
#define EM34_CHANGE_SWELL_SETUP     2   // start the swelling
#define EM34_CHANGE_SWELL           3   // swelling
#define EM34_CHANGE_MORPH_SETUP     4   // start the morph
#define EM34_CHANGE_MORPH           5   // morphing
#define EM34_CHANGE_ROAR_SETUP      6   // start motion 10
#define EM34_CHANGE_ROAR            7   // motion 10
#define EM34_CHANGE_IDLE_SETUP      8   // start motion 5
#define EM34_CHANGE_IDLE            9   // wait for EM34_SCE_RESUME

#define EM34_WALK_LOOP              1   // Routine_2 of Em34_mv01: walking

#define EM34_SWIPE_ATCK             1   // Routine_2 of Em34_mv02: swiping
#define EM34_SWIPE_FOLLOW_SETUP     2   // start the follow-up motion
#define EM34_SWIPE_FOLLOW           3   // follow-up motion
#define EM34_SWIPE_STAY             4   // player dead: stay

#define EM34_CHASE_LOOP             1   // Routine_2 of Em34_mv03: walking

#define EM34_CHARGE_LOOP            1   // Routine_2 of Em34_mv04: charging

#define EM34_LEAP_LAUNCH            1   // Routine_2 of Em34_mv05 and Em34_mv10: wait for the launch frame
#define EM34_LEAP_RISE              2   // rising
#define EM34_LEAP_FALL_SETUP        3   // start the fall motion
#define EM34_LEAP_FALL              4   // falling

#define EM34_LAND_PLAY              1   // Routine_2 of Em34_mv06: landing motion
#define EM34_LAND_END               2   // leave

#define EM34_WALL_TURN              1   // Routine_2 of Em34_mv07: turn along the wall
#define EM34_WALL_FALL              2   // fall

#define EM34_BACK_LOOP              1   // Routine_2 of Em34_mv08: backing away

#define EM34_MOT10_PLAY             1   // Routine_2 of Em34_mv09: playing

#define EM34_MOT18_PLAY             1   // Routine_2 of Em34_mv0a: playing

#define EM34_JUMP_LAUNCH            1   // Routine_2 of Em34_mv0b: wait for the launch frame
#define EM34_JUMP_RISE              2   // rising
#define EM34_JUMP_AIR               3   // in the air
#define EM34_JUMP_BRAKE             4   // brake after landing

#define EM34_WINDUP_FIRST           1   // Routine_2 of Em34_mv0c: first motion
#define EM34_WINDUP_SECOND          2   // second motion
#define EM34_WINDUP_LEAP            3   // jump or leap

#define EM34_APPEAR_SHOW            1   // Routine_2 of Em34_mv0d: shown
#define EM34_APPEAR_DROP            2   // drop
#define EM34_APPEAR_LAND            3   // landing motion
#define EM34_APPEAR_STAND_SETUP     4   // start motion 9
#define EM34_APPEAR_STAND           5   // motion 9
#define EM34_APPEAR_END             6   // to the walk

#define EM34_ATCK_PLAY              1   // Routine_2 of Em34_mv0e: attacking

#define EM34_GRAB_HOLD              1   // Routine_2 of Em34_mv0f: holding the player

#define EM34_DM_STAGGER             1   // Routine_2 of Em34_dm00: staggering

#define EM34_DIE_TWITCH             1   // Routine_2 of Em34_die00: motion 17
#define EM34_DIE_MELT               2   // melting
#define EM34_DIE_END                3   // finished

#define EM34_PLDIE_SWIPE_R          0   // player Routine_1 of PL_R0_EM_DIE: right arm swipe
#define EM34_PLDIE_SWIPE_L          1   // left arm swipe
#define EM34_PLDIE_GRAB             2   // grab

#define EM34_PLDM_HOLD              1   // player Routine_2 of Em34_pldm00: grabbed
#define EM34_PLDM_THRASH            2   // shaken
#define EM34_PLDM_DROP_SETUP        3   // start motion 2
#define EM34_PLDM_DROP              4   // motion 2
#define EM34_PLDM_UP_SETUP          5   // start motion 6
#define EM34_PLDM_UP                6   // motion 6 backwards

#define EM34_PLDIE_SWIPE_FALL       1   // player Routine_2 of Em34_pldie00: motion playing
#define EM34_PLDIE_SWIPE_DONE       2   // empty

#define EM34_PLDIE_GRAB_HOLD        1   // player Routine_2 of Em34_pldie01: grabbed
#define EM34_PLDIE_GRAB_THRASH      2   // shaken
#define EM34_PLDIE_GRAB_DROP_SETUP  3   // start motion 2
#define EM34_PLDIE_GRAB_DROP        4   // motion 2
#define EM34_PLDIE_GRAB_SLUMP       5   // rest of motion 2
#define EM34_PLDIE_GRAB_END         6   // empty

typedef struct EM34_FREE
{
    SHORT Kabe_dir;          // wall heading from Em34_kabe_dir, used by mv07
    USHORT Etc_flg;          // EM34_EF_*
    UCHAR Dm_timer0;         // frames until Dm_cnt drops by 1, reloaded to 15
    UCHAR Dm_cnt;            // accumulated hit weight (Em34_Dm_cnt); 12 triggers the stagger
    UCHAR At_timer;          // arm-swipe cooldown, counts down in EM_MAIN
    UCHAR Kabe_no;           // wall side from Sca_get_dir, index of Em34_mv05_dir
    UCHAR Mg_rout0;          // spray effect step of Em34_mgdm: 0 idle, 1 start, 2 running
    SCHAR Mg_timer0;         // spray effect step counter
    SHORT Mg_dir;            // spray direction, toward the player at the start
    SHORT Jyu;               // gravity ramp: Spd_y += 120 - Jyu (140 in mv0b), Jyu += 2 per frame
    UCHAR Tj_r;              // mv0b jump direction, 0-5
    UCHAR Iki;               // index into Em34_iki, 0-63
    UCHAR Kuchi_r0;          // mouth motion number, index of Em34_kuchi_move_tbl
    UCHAR Kuchi_r1;          // mouth motion step
    SHORT Kuchi_t0;          // mouth motion speed
    SHORT Kuchi_t1;          // mouth morph weight target
    CHAR Kuchi_t2;           // mouth motion wait counter
    SCHAR Kuchi_t3;          // mouth motion 6: 0 speeding up, 1 slowing down
    SHORT Kubi_dir_z;        // cleared by Em34_Init, never read
    UCHAR J_timer0;          // jump cooldown, counts down in EM_MAIN
    UCHAR J_timer1;          // cooldown after an mv0b jump; blocks the random jump in Em34_Damage_34
    UCHAR Kuchi_no;          // mouth morph weight, 5 or 6 (SA entry = Kuchi_no * 2)
    UCHAR Kuchi_no1;         // partner mouth morph weight, 11 - Kuchi_no
    UCHAR Jump_num;          // jumps left to make on the ledge (mv10)
    UCHAR Kin_cnt;           // frames with the player within 3500 off the ledge; past 150 with Cu_cnt >= 2 starts mv0b
    USHORT Etc_timer;        // chase timer; large values force a charge, leap or jump
    UCHAR Cu_cnt;            // single attacks left before the next grab, set after a grab
    UCHAR Up_cnt;            // times mv05 was chosen by mv03_br; 5 or more can start the jump (mv10)
} EM34_FREE;

#define EM34_GRAB_TIMER(pEm) (EM_FREE_AREA(pEm)[sizeof(EM34_FREE)])    // frames before the grab (Em34_mv0f) can be chosen again; the byte after EM34_FREE

/*
    per-frame update. sets Dest toward the player (Root_ck; the player's position
    when outside every area). unless STOP_EM is set it then runs the timers, the
    Routine_0 handler, mouth, neck, eyes, sequence sound, and the hit and scenery
    checks, and grows collision box 0 toward 1400 unless EM34_EF_ATK_FULL is set.
    KAGE_MASK is set while Ground is nonzero

    pEm  enemy work
 */
VOID EM_MAIN(ENEMY_WORK* pEm);

/*
    pTafter_func callback of the GAME.C draw loop: while Type bit 0 is set, blends
    and draws part 26 (Em34_Jh_move)

    pEm  enemy work
 */
static VOID Em34_after(ENEMY_WORK* pEm);

/*
    EM_R0_INIT: sets life, timers, collision boxes, eyes, shadow, the player
    damage handlers and the vertex-blend buffers. spawn Type 0 is the first form,
    waiting in Em34_mv0d (Type becomes 0x4000); any other Type becomes Type 3, the
    second form, in Em34_mv04 with Life 700 (500 easy)

    pEm  enemy work
    Kan  joint (Kan) table pointer, pEm->pKan_t_ptr
    Seq  sequence table pointer, pEm->pSeq_t_ptr
 */
static VOID Em34_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    EM_R0_MOVE: dispatches by Type & 0x3F through Em34_Move_type. then, if a
    death deferred by Em34_die00 is pending and the jump has landed (JUMP_SWAPPED
    set, JUMP_PEND clear), switches to the death routine

    pEm  enemy work
    Kan  joint (Kan) table pointer, pEm->pKan_t_ptr
    Seq  sequence table pointer, pEm->pSeq_t_ptr
 */
static VOID Em34_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs the branch function, then the move function, for Routine_1

    pEm  enemy work
    Kan  joint (Kan) table pointer, pEm->pKan_t_ptr
    Seq  sequence table pointer, pEm->pSeq_t_ptr
 */
static VOID Em34_Move_type00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    same code as Em34_Move_type00, using the same two tables

    pEm  enemy work
    Kan  joint (Kan) table pointer, pEm->pKan_t_ptr
    Seq  sequence table pointer, pEm->pSeq_t_ptr
 */
static VOID Em34_Move_type01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    makes two Goto00_ck calls and discards the results; no effect

    pEm  enemy work
 */
static VOID Em34_mv00_br(ENEMY_WORK* pEm);

/*
    change to the second form: while invulnerable, with Life reset to 700 (500
    easy), plays the motions that drive the morph weights down and sets Type bit 0;
    then waits for Sce_free0 bit 4 (0x10) before going to Em34_mv03

    pEm  enemy work
    Kan  joint (Kan) table pointer, pEm->pKan_t_ptr
    Seq  sequence table pointer, pEm->pSeq_t_ptr
 */
static VOID Em34_mv00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    mv01 decisions: starts the arm swipes (mv02) when facing the player closer than
    4000 and At_timer is 0; the back-off walk (mv08), when roughly facing the
    player closer than 2000, wins over it. Life below 700 starts the change of form
    (mv00), makes the enemy invulnerable and wins over both

    pEm  enemy work
 */
static VOID Em34_mv01_br(ENEMY_WORK* pEm);

/*
    walks toward Dest; after more than 90 frames against the scenery, steers away
    from the centre of the collision entry it hits for 8 frames

    pEm  enemy work
    Kan  joint (Kan) table pointer, pEm->pKan_t_ptr
    Seq  sequence table pointer, pEm->pSeq_t_ptr
 */
static VOID Em34_mv01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    no decisions (empty)

    pEm  enemy work
 */
static VOID Em34_mv02_br(ENEMY_WORK* pEm);

/*
    arm swipe with one arm (Timer2: 0 right, 1 left), chaining once into the other
    arm while the player is close and ahead. a hit (Pl_life_down of 15) damages or
    kills the player. returns to mv01; after a hit or with the player dead it plays
    a follow-up motion first, and with the player dead it then stays in mv02

    pEm  enemy work
    Kan  joint (Kan) table pointer, pEm->pKan_t_ptr
    Seq  sequence table pointer, pEm->pSeq_t_ptr
 */
static VOID Em34_mv02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    mv03 decisions: from the player's distance, the facing and the timers and
    counters, picks the single attack (mv0e), grab (mv0f), leap (mv05, or mv0c while
    the player's Routine_1 is PL_R1_MV_AIM), charge (mv04), listed-point jump (mv10)
    or, with the player dead and close, mv0a. on the ledge (EM34_EF_ON_LEDGE) it
    picks only the leap, the jump (mv0b, Tj_r 5) or mv10 as EM34_R1_LEDGE_JUMP

    pEm  enemy work
 */
static VOID Em34_mv03_br(ENEMY_WORK* pEm);

/*
    walks toward Dest, turning only once it has speed (always on the ledge). Kin_cnt
    adds up the frames spent within 3500 of the player off the ledge (moving away
    does not reset it); past 150, with Cu_cnt >= 2, it jumps (mv0b) and clears it

    pEm  enemy work
    Kan  joint (Kan) table pointer, pEm->pKan_t_ptr
    Seq  sequence table pointer, pEm->pSeq_t_ptr
 */
static VOID Em34_mv03(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    no decisions (empty)

    pEm  enemy work
 */
static VOID Em34_mv04_br(ENEMY_WORK* pEm);

/*
    charge toward Dest. while fast it hits a player in front of part 10 (Pl_life_down
    of 20, never fatal). once within 4500 of the player, or on a hit reaction, it
    ends at a later motion loop in mv03 or a jump (mv0b)

    pEm  enemy work
    Kan  joint (Kan) table pointer, pEm->pKan_t_ptr
    Seq  sequence table pointer, pEm->pSeq_t_ptr
 */
static VOID Em34_mv04(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    no decisions (empty)

    pEm  enemy work
 */
static VOID Em34_mv05_br(ENEMY_WORK* pEm);

/*
    leap at a point near the player, launched on motion frame 19. can hit from frame
    16 up to the launch, and near the ground while falling (this one can be fatal);
    turns into the wall jump (mv07) on touching scenery high up while not facing the
    player, and lands into mv06

    pEm  enemy work
    Kan  joint (Kan) table pointer, pEm->pKan_t_ptr
    Seq  sequence table pointer, pEm->pSeq_t_ptr
 */
static VOID Em34_mv05(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    no decisions (empty)

    pEm  enemy work
 */
static VOID Em34_mv06_br(ENEMY_WORK* pEm);

/*
    landing: clears the jump flags, sets EM34_EF_ON_LEDGE and shrinks box 0 on ground
    -3600, then returns to mv03, or sometimes to mv0a after a hit

    pEm  enemy work
    Kan  joint (Kan) table pointer, pEm->pKan_t_ptr
    Seq  sequence table pointer, pEm->pSeq_t_ptr
 */
static VOID Em34_mv06(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    no decisions (empty)

    pEm  enemy work
 */
static VOID Em34_mv07_br(ENEMY_WORK* pEm);

/*
    wall jump after a leap: turns along the wall while slowing, slides down, turns
    toward the player, then falls, hitting near the ground (can be fatal), and lands
    into mv06. during the fall the horizontal speed is used only for the collision
    check, not added to the position

    pEm  enemy work
    Kan  joint (Kan) table pointer, pEm->pKan_t_ptr
    Seq  sequence table pointer, pEm->pSeq_t_ptr
 */
static VOID Em34_mv07(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    mv08 decisions: starts the arm swipes (mv02) when facing the player at
    2500..4000 and At_timer is 0; Life below 700 starts the change of form (mv00)
    and wins over it

    pEm  enemy work
 */
static VOID Em34_mv08_br(ENEMY_WORK* pEm);

/*
    backs away, facing Dest, by playing the walk motion in reverse for 41 frames,
    then returns to mv01

    pEm  enemy work
    Kan  joint (Kan) table pointer, pEm->pKan_t_ptr
    Seq  sequence table pointer, pEm->pSeq_t_ptr
 */
static VOID Em34_mv08(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    no decisions (empty)

    pEm  enemy work
 */
static VOID Em34_mv09_br(ENEMY_WORK* pEm);

/*
    plays motion 10 once with its root speed, then goes to mv03

    pEm  enemy work
    Kan  joint (Kan) table pointer, pEm->pKan_t_ptr
    Seq  sequence table pointer, pEm->pSeq_t_ptr
 */
static VOID Em34_mv09(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    no decisions (empty)

    pEm  enemy work
 */
static VOID Em34_mv0a_br(ENEMY_WORK* pEm);

/*
    plays motion 18 with its root speed, then goes to mv03; repeats while the player
    is dead

    pEm  enemy work
    Kan  joint (Kan) table pointer, pEm->pKan_t_ptr
    Seq  sequence table pointer, pEm->pSeq_t_ptr
 */
static VOID Em34_mv0a(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    no decisions (empty)

    pEm  enemy work
 */
static VOID Em34_mv0b_br(ENEMY_WORK* pEm);

/*
    jump in a direction picked by Tj_r (0 at the player, 1-3 at random offsets, 4
    away, 5 to a ground point in Em34_mv10_downpos), brakes after landing, then goes
    to mv03 (mv04 after a Tj_r 5 jump)

    pEm  enemy work
    Kan  joint (Kan) table pointer, pEm->pKan_t_ptr
    Seq  sequence table pointer, pEm->pSeq_t_ptr
 */
static VOID Em34_mv0b(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    no decisions (empty)

    pEm  enemy work
 */
static VOID Em34_mv0c_br(ENEMY_WORK* pEm);

/*
    plays two motions (the second for 31 frames); then jumps (mv0b, Tj_r 4) if the
    player is outside the 0x400 turn window, else enters the leap (mv05) at
    EM34_LEAP_LAUNCH

    pEm  enemy work
    Kan  joint (Kan) table pointer, pEm->pKan_t_ptr
    Seq  sequence table pointer, pEm->pSeq_t_ptr
 */
static VOID Em34_mv0c(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    no decisions (empty)

    pEm  enemy work
 */
static VOID Em34_mv0d_br(ENEMY_WORK* pEm);

/*
    first appearance: waits in place until Sce_free0 bit 0, then shows the shadow,
    drops to the ground, plays the landing motions and goes to mv01

    pEm  enemy work
    Kan  joint (Kan) table pointer, pEm->pKan_t_ptr
    Seq  sequence table pointer, pEm->pSeq_t_ptr
 */
static VOID Em34_mv0d(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    no decisions (empty)

    pEm  enemy work
 */
static VOID Em34_mv0e_br(ENEMY_WORK* pEm);

/*
    single attack hitting in front of part 10 (Pl_life_down of 20, can be fatal),
    then back to mv03 or, if EM34_EF_ATK_HIT is set, sometimes a jump (mv0b)

    pEm  enemy work
    Kan  joint (Kan) table pointer, pEm->pKan_t_ptr
    Seq  sequence table pointer, pEm->pSeq_t_ptr
 */
static VOID Em34_mv0e(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    no decisions (empty)

    pEm  enemy work
 */
static VOID Em34_mv0f_br(ENEMY_WORK* pEm);

/*
    grab: puts the player in the Em34 damage routine (or the death routine when the
    damage kills; Pl_life_down of 70, or of Life - 100 when Life is above 170),
    holds the player to this motion with effects and vibration, then sets long
    attack cooldowns and returns to mv03

    pEm  enemy work
    Kan  joint (Kan) table pointer, pEm->pKan_t_ptr
    Seq  sequence table pointer, pEm->pSeq_t_ptr
 */
static VOID Em34_mv0f(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    no decisions (empty)

    pEm  enemy work
 */
static VOID Em34_mv10_br(ENEMY_WORK* pEm);

/*
    jump to a point of Em34_mv10_pos picked at random from those Em34_pos_set
    listed (EM34_R1_LEDGE_JUMP jumps lower than EM34_R1_POINT_JUMP), then fall and land into mv06

    pEm  enemy work
    Kan  joint (Kan) table pointer, pEm->pKan_t_ptr
    Seq  sequence table pointer, pEm->pSeq_t_ptr
 */
static VOID Em34_mv10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    tints the end part of an arm chain (part 19 - Flg * 5): PARTS_BE_COLOR_PLUS with
    Color1 RGB(64, 0, 0) and Color2 RGB(48, 0, 0). declared INT but returns no value

    pEm  enemy work
    Flg  arm, 0 right (part 19), 1 left (part 14)
 */
static INT Em34_Tume_color(ENEMY_WORK* pEm, ULONG Flg);

/*
    spawns six hit effects for weapon id 10, on parts 10, 0, 5, 1, 15 and 12

    pEm  enemy work
 */
static VOID Em34_firedm(ENEMY_WORK* pEm);

/*
    spawns six hit effects for weapon id 11, on parts 10, 0, 5, 26, 16 and 1

    pEm  enemy work
 */
static VOID Em34_ryudm(ENEMY_WORK* pEm);

/*
    spawns eight hit effects for weapon id 9, on parts 10, 0, 15, 5, 2, 0, 15 and 4

    pEm  enemy work
 */
static VOID Em34_bomdm(ENEMY_WORK* pEm);

/*
    spawns fourteen hit effects on body parts for weapon id 17

    pEm  enemy work
 */
static VOID Em34_dm_type17(ENEMY_WORK* pEm);

/*
    spawns hit effects for weapon id 14: nine with random offsets and three more without

    pEm  enemy work
 */
static VOID Em34_spdm(ENEMY_WORK* pEm);

/*
    called every frame. after a weapon id 5 or 6 hit sets Mg_rout0, spawns a trail of
    effects at part 9 height, leading away from the player, over three frames

    pEm  enemy work
 */
static VOID Em34_mgdm(ENEMY_WORK* pEm);

/*
    EM_R0_DAMAGE: Em34_Damage_33 while Type bit 0 is clear, else Em34_Damage_34.
    Routine_1 holds the weapon id

    pEm  enemy work
    Kan  joint (Kan) table pointer, pEm->pKan_t_ptr
    Seq  sequence table pointer, pEm->pSeq_t_ptr
 */
static VOID Em34_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    first-form hit: spawns the hit effects and adds the weapon's Em34_Dm_cnt to
    Dm_cnt. below 12 the interrupted routine is restored and run; otherwise the
    stagger (Em34_dm00) plays. a hit during the stagger continues it

    pEm  enemy work
    Kan  joint (Kan) table pointer, pEm->pKan_t_ptr
    Seq  sequence table pointer, pEm->pSeq_t_ptr
 */
static VOID Em34_Damage_33(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    stagger motion; EM34_EF_DM_POSE is set while it plays, then goes to mv01 and
    ends the hit invulnerability

    pEm  enemy work
    Kan  joint (Kan) table pointer, pEm->pKan_t_ptr
    Seq  sequence table pointer, pEm->pSeq_t_ptr
 */
static VOID Em34_dm00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    second-form hit, no stagger: spawns the hit effects, restores the interrupted
    routine (sometimes replacing it with a jump or a leap) and runs it with
    EM34_EF_DM_FRAME set. also adds to Dm_cnt, which it never tests, and adds 20 to
    Etc_timer

    pEm  enemy work
    Kan  joint (Kan) table pointer, pEm->pKan_t_ptr
    Seq  sequence table pointer, pEm->pSeq_t_ptr
 */
static VOID Em34_Damage_34(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty; nothing in EM34.C calls it

    pEm  enemy work
    Kan  joint (Kan) table pointer, pEm->pKan_t_ptr
    Seq  sequence table pointer, pEm->pSeq_t_ptr
 */
static VOID Em34_dm01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    EM_R0_DIE: runs Em34_die00

    pEm  enemy work
    Kan  joint (Kan) table pointer, pEm->pKan_t_ptr
    Seq  sequence table pointer, pEm->pSeq_t_ptr
 */
static VOID Em34_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    death: sets the enemy's death flag (Em_dead_flg_on) and replays the second-form
    hit effects; if a jump is in progress, runs it first and defers the death.
    otherwise sets Sce_free0 bit 2, plays the death motions with blood effects,
    fades the shadow colour, shrinks eight parts, twitches a morph weight of part 10
    and finally holds the pose

    pEm  enemy work
    Kan  joint (Kan) table pointer, pEm->pKan_t_ptr
    Seq  sequence table pointer, pEm->pSeq_t_ptr
 */
static VOID Em34_die00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    EM_R0_SCENARIO: calls Pldamage_Em34_tbl[Routine_1] with this enemy's work

    pEm  enemy work
    Kan  joint (Kan) table pointer, pEm->pKan_t_ptr
    Seq  sequence table pointer, pEm->pSeq_t_ptr
 */
static VOID Em34_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty; nothing in EM34.C calls it

    pEm  enemy work
    Kan  joint (Kan) table pointer, pEm->pKan_t_ptr
    Seq  sequence table pointer, pEm->pSeq_t_ptr
 */
static VOID Em34_sce00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    EM_R0_DEAD: does nothing

    pEm  enemy work
    Kan  joint (Kan) table pointer, pEm->pKan_t_ptr
    Seq  sequence table pointer, pEm->pSeq_t_ptr
 */
static VOID Em34_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    handler this overlay registers in G.pPldamage_Em; dispatches the player's
    Routine_1 through Pldamage_Em34_tbl

    pEm  the player
    Kan  joint (Kan) table pointer, pEm->pKan_t_ptr
    Seq  sequence table pointer, pEm->pSeq_t_ptr
 */
VOID PLDAMEGE_EM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player grab reaction: slides to Base_pos while turning to Timer1, follows the
    motion's null point, is thrown with blood effects, gets up and returns to normal
    control

    pEm  the player
    Kan  joint (Kan) table pointer, pEm->pKan_t_ptr
    Seq  sequence table pointer, pEm->pSeq_t_ptr
 */
static VOID Em34_pldm00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty; nothing in EM34.C calls it

    pEm  the player
    Kan  joint (Kan) table pointer, pEm->pKan_t_ptr
    Seq  sequence table pointer, pEm->pSeq_t_ptr
 */
static VOID Em34_pldm01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    handler this overlay registers in G.pPldie_Em; dispatches the player's Routine_1
    through Pldie_Em34_tbl

    pEm  the player
    Kan  joint (Kan) table pointer, pEm->pKan_t_ptr
    Seq  sequence table pointer, pEm->pSeq_t_ptr
 */
VOID PLDIE_EM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player death from an arm swipe (Routine_1 EM34_PLDIE_SWIPE_R or EM34_PLDIE_SWIPE_L): blood
    effects and vibration while the death motion plays. also tints part 0
    (EM34_PLDIE_SWIPE_R) or part 1. for EM34_PLDIE_SWIPE_R the player's part 8 is also re-parented
    to part 18 of G.pEnemy[2] and given PARTS_BE_NO_DRAW

    pEm  the player
    Kan  joint (Kan) table pointer, pEm->pKan_t_ptr
    Seq  sequence table pointer, pEm->pSeq_t_ptr
 */
static VOID Em34_pldie00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player death from the grab: slides into place, follows the motion's null point,
    tints several parts, is thrown, then plays a final motion from the player's own
    motion data

    pEm  the player
    Kan  joint (Kan) table pointer, pEm->pKan_t_ptr
    Seq  sequence table pointer, pEm->pSeq_t_ptr
 */
static VOID Em34_pldie01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    returns the heading along a wall nearer to Cdir_y: base 0x400 when bit 0 of Ck
    is clear, else 0; the result is base or base + 0x800

    pEm  enemy work
    Ck   wall side index (Kabe_no & 1)
 */
static ULONG Em34_kabe_dir(ENEMY_WORK* pEm, SHORT Ck);

/*
    rebuilds pEm->M and composes into pM the matrix of part 18 through parts 0, 9,
    10 and 15..18

    pEm  enemy work
    pM   receives the composed matrix
 */
static VOID Em34_hand_right(ENEMY_WORK* pEm, MATRIX* pM);

/*
    rebuilds pEm->M and composes into pM the matrix of part 13 through parts 0, 9,
    10 and 11..13

    pEm  enemy work
    pM   receives the composed matrix
 */
static VOID Em34_hand_left(ENEMY_WORK* pEm, MATRIX* pM);

/*
    compares the freshly composed matrix of part 19 (Foot_no 0) or 14 with its
    Workm. nothing in EM34.C calls it

    pEm      enemy work
    Mode     0 shifts Pos_x/z by the difference, else its length is stored in Spd_x
    Foot_no  0 part 19, else part 14
 */
static VOID Foot_set_Em34(ENEMY_WORK* pEm, ULONG Mode, ULONG Foot_no);

/*
    while Type bit 0 is set, runs the Kuchi_r0 mouth handler and applies its morph
    weights (Sa_parts_allmv)

    pEm     enemy work
    pP_ptr  part 10, the mouth part
 */
static VOID Em34_kuchi_move(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    mouth motion 0: fades two morph weights, then drives one weight at a time from
    the Em34_iki wave, cycling through three of them

    pEm     enemy work
    pP_ptr  part 10, the mouth part
 */
static VOID Em34_kuchi_mv0(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    mouth motion 1: opens in stages, then swings between two morph weights toward
    random targets until the wait counter runs out, closes and returns to motion 0.
    no code in EM34.C sets Kuchi_r0 to 1

    pEm     enemy work
    pP_ptr  part 10, the mouth part
 */
static VOID Em34_kuchi_mv1(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    mouth motion 2: picks one of two morph weights (and the other as partner),
    raises it, slowly accelerating, to a random target (the partner rises at a third
    of the rate, capped at 0x1000 - target), then goes to motion 6. no code in
    EM34.C sets Kuchi_r0 to 2

    pEm     enemy work
    pP_ptr  part 10, the mouth part
 */
static VOID Em34_kuchi_mv2(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    mouth motion 3: drives the chosen weight down to -824 and its partner to 0,
    brings the chosen weight back to 0, then returns to motion 0

    pEm     enemy work
    pP_ptr  part 10, the mouth part
 */
static VOID Em34_kuchi_mv3(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    mouth motion 4: as motion 2 with an eight times faster acceleration

    pEm     enemy work
    pP_ptr  part 10, the mouth part
 */
static VOID Em34_kuchi_mv4(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    mouth motion 5: lowers both chosen weights to 0, then returns to motion 0

    pEm     enemy work
    pP_ptr  part 10, the mouth part
 */
static VOID Em34_kuchi_mv5(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    mouth motion 6: moves the two chosen weights back and forth against each other
    toward random targets; does not leave by itself

    pEm     enemy work
    pP_ptr  part 10, the mouth part
 */
static VOID Em34_kuchi_mv6(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    points pEnemy_ptr at the player and rebuilds the part 26 matrix with a yaw
    toward the player and, while Type bit 0 is set, a Z tilt computed from four
    morph weights of part 10

    pEm  enemy work
 */
static VOID Em34_kubi(ENEMY_WORK* pEm);

/*
    rotates the local speed pSpd by the yaw Dir into pEm->Spd_x/y/z

    pEm   enemy work
    Dir   yaw, 0..0xFFF
    pSpd  local speed vector
 */
static VOID Em34_dir_spd(ENEMY_WORK* pEm, SHORT Dir, SVECTOR* pSpd);

/*
    sets up the vertex-blend group on part 26 (Jh_set with Em34_jh0_head) at
    Mem_top and returns the next free address

    pEm      enemy work
    Mem_top  first free work address (G.pFree_work)
    returns  next free address
 */
static ULONG Em34_Jh_init(ENEMY_WORK* pEm, ULONG Mem_top);

/*
    blends the vertices of part 26 between parts 10 and 26 and draws it

    pEm  enemy work
 */
static VOID Em34_Jh_move(ENEMY_WORK* pEm);

/*
    steps eye No toward its destination, within its limits, and scrolls its texture
    UVs by this frame's movement

    pEm  enemy work
    No   eye, 0-2 (Em34_Me)
 */
static VOID Em34_core_me_mv(ENEMY_WORK* pEm, UCHAR No);

/*
    sets the destination of an eye

    No   eye, 0-2 (Em34_Me)
    D_x  vertical destination (Tate_d)
    D_y  horizontal destination (Yoko_d)
 */
static VOID Em34_core_set_dest(UCHAR No, SHORT D_x, SHORT D_y);

/*
    writes to pSv->vx/vz the point L from the player toward pEm and returns its XZ
    distance from pEm. with Flg set and that point inside scenery, tries the
    Em34_hosei_pos offsets from the player in order (the last stays if all are
    blocked)

    pEm      enemy work
    pSv      receives the point (vx, vz)
    L        distance of the point from the player
    Flg      nonzero to avoid scenery
    returns  XZ distance from pEm to the point
 */
static ULONG Em34_pl_pos(ENEMY_WORK* pEm, SVECTOR* pSv, ULONG L, USHORT Flg);

/*
    chooses area 0 or 1 (random between Pos_x -15000 and -11800), lists in
    Em34_uppos_no the Em34_mv10_pos points of that area (the other area on the
    ledge) that lie within the 0x270 turn window, with their count in Em34_uppos,
    and stores in Em34_pl_downpos_no the Em34_mv10_downpos point of the chosen area
    nearest the player

    pEm  enemy work
 */
static VOID Em34_pos_set(ENEMY_WORK* pEm);

#endif      // EM34_H
