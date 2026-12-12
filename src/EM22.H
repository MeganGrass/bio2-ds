/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\EM22.H
 */

#ifndef EM22_H
#define EM22_H

#include "TYPES.H"

#include "EM_SUB.H"

// overlay entry points
#ifdef OVL_26
#define EM_MAIN    Em222
#define EM_PLDM    Em222_Pldm
#else
#define EM_MAIN    Em122
#define EM_PLDM    Em122_Pldm
#endif

#define EM22_ATTR_DM_RECOVER       0x0001  // EM22_FREE.Attribute: recovering from a hit: Em22_search_lv0/lv1 return the player, Em22_mv0f picks Em22_mv13 at 4500-6499
#define EM22_ATTR_MOVING           0x0002  // moving posture: Em22_mv01/08/09/0a test it to decide whether the motion 6 transition plays
#define EM22_ATTR_MUTE_SEQ_SOUND   0x0004  // set by Em22_mv12: EM_MAIN skips Em_seq_sound
#define EM22_ATTR_WALL_XZ_DONE     0x0010  // Wall_turning skips the XZ approach; set when either approach arrives and by Wall_turn_init without an SCA hit
#define EM22_ATTR_WALL_Y_DONE      0x0020  // Wall_turning skips the Y approach; set by Wall_turn_init with an SCA hit
#define EM22_ATTR_WALL_CLIMB_UP    0x0040  // first wall turn of Em22_mv01: Em22_damage_ck picks Damage_no 0, Em22_die_ck 3
#define EM22_ATTR_WALL_CLIMB_DOWN  0x0080  // first to second wall turn of Em22_mv01: off the floor Em22_damage_ck picks Damage_no 5, Em22_die_ck 4
#define EM22_ATTR_SKIP_SCA_CK      0x0100  // set by Em22_mv07 after a corner step: EM_MAIN skips Sca_ck_em once and resets Sca_old_x/z from Atd[0]
#define EM22_ATTR_JUMP_FALL        0x0200  // Em22_mv0a airborne: Em22_damage_ck picks Damage_no 7, Em22_die_ck 5

/*
    probes the point pSv in the surface frame

    pEm     enemy work
    pSv     probe offset from the enemy, in its own frame
    returns 1 when blocked: an SCA wall hit when Get_axis is 0, else the point
            below the ground or above the ceiling (that height goes to Dest_y);
            Ceiling is first raised to Ceiling_in_pos if that is larger
 */
static ULONG Wall_turn_ck(ENEMY_WORK* pEm, SVECTOR* pSv);

/*
    starts a surface turn: sets the turn destination (beside the hit SCA
    wall, or a Y level 0x898 short of Dest_y), Wall_dir_new and which of the
    X/Z and Y approaches runs, and sets SC_AT. without an SCA hit, a Get_axis
    result other than 1 or 2 leaves Dir unset

    pEm    enemy work
 */
static VOID Wall_turn_init(ENEMY_WORK* pEm);

/*
    steps toward the turn destination in X/Z and Y and turns toward
    Wall_dir_new. reaching Dest_y sets the X/Z done bit, not the Y one

    pEm    enemy work
 */
static VOID Wall_turning(ENEMY_WORK* pEm);

/*
    ends a surface turn: places the enemy at its offset from the destination,
    sets Add_dir from Axis_add_tbl (EM_MAIN applies the rotation) and clears
    SC_AT

    pEm    enemy work
 */
static VOID Wall_turn_end(ENEMY_WORK* pEm);

/*
    probes ahead for SCA walls and stores the probe heading (0..3) in Timer2;
    while on the same wall, snaps the position onto it

    pEm         enemy work
    pFront_pos  probe offset ahead of the enemy, in its own frame
    returns     0x40000000 when nothing is hit; for a new wall (Id bit 0x200)
                on the other axis, its edge direction; else 0x80000000, plus
                0x20000000 if an entry without Id bit 0x200 was hit
 */
static LONG Em22_wall_hosei(ENEMY_WORK* pEm, SVECTOR* pFront_pos);

/*
    steps the tongue (part 22) by Tongue_Rno: 17-frame delay, extend through
    its morph weights, then retract, hide it and free Tongue_flg

    pEm      enemy work
    returns  always 0
 */
static ULONG Em22_tongue_move(ENEMY_WORK* pEm);

/*
    pTbefore_func: sizes the shadow by the height above the ground; after
    death (Kage_Rno 1) moves it under part 2 and grows and recolours it. while
    Life is above 0, 1 frame in 32 at random spawns an effect at part 9

    pEm    enemy work
 */
static VOID Shadow_move(ENEMY_WORK* pEm);

/*
    finds a target and sets Sence_lv 1 (not on the EM22_ATTR_DM_RECOVER path).
    picks the player when EM22_ATTR_DM_RECOVER is set; G.pEnemy[At_em_no] when
    At_em_no is 0 or 1; else the player on noise in Room_player_flg (read as
    the high half of the ULONG at Room_enemy_flg): closer than 3000
    ROOM_PF_STATE_A, STATE_B, LOUD_STEP or WEAPON_B, farther STATE_A or
    LOUD_STEP

    pEm      enemy work
    returns  the target, or 0 when none, the player is dead or Routine_0 is 7
             (which also clears Sence_lv)
 */
static ENEMY_WORK* Em22_search_lv0(ENEMY_WORK* pEm);

/*
    as Em22_search_lv0 with other distance bands: closer than 3000 needs a
    nonzero player Routine_1, 3000-4999 the four flags, farther
    ROOM_PF_STATE_A or ROOM_PF_LOUD_STEP. a found target sets Sence_lv 2 (1
    for EM22_ATTR_DM_RECOVER)

    pEm      enemy work
    returns  the target, or 0
 */
static ENEMY_WORK* Em22_search_lv1(ENEMY_WORK* pEm);

/*
    sets two collision boxes and Eff_at_r for the floor posture; does not
    clear SC_AT

    pEm    enemy work
 */
static VOID Em22_Atd_set_1(ENEMY_WORK* pEm);

/*
    sets three collision boxes and Eff_at_r for the wall postures

    pEm    enemy work
 */
static VOID Em22_Atd_set_2(ENEMY_WORK* pEm);

/*
    shifts Pos_x/Pos_z so that part Foot_no * 4 + 16, posed from the current
    rotation through its two preceding parts, stays at its current world
    point; no caller

    pEm      enemy work
    Foot_no  foot index; part Foot_no * 4 + 16 is the foot end
 */
static VOID Em22_Foot_set(ENEMY_WORK* pEm, ULONG Foot_no);

/*
    spawns pWb's blood effects at random Blood_point_tbl points, clears
    Dm_eff_rtn and darkens the parts for some weapon ids (14 also starts
    Dm_eff_spark). has no return statement

    pEm        enemy work
    pWb        blood settings, Wep_blood_tbl[Wep_no]
    Front_flg  nonzero picks the Ofs_b point group, 0 the Ofs_f group
 */
static INT Blood_move(ENEMY_WORK* pEm, WEP_BLOOD* pWb, ULONG Front_flg);

/*
    damage effect: the first call installs itself as Dm_eff_func; each later
    call takes the next Spark_tbl group and spawns the unskipped entries;
    removes itself when Dm_eff_rtn is 16

    pEm    enemy work
 */
static VOID Dm_eff_spark(ENEMY_WORK* pEm);

/*
    sets the EM_BE_HIT_PART_MASK field: Id 0 PART2, 1 PART1 + PART2, 2 PART1,
    3 PART0 + PART1, 4 PART0 (PART0 + PART1 when the player's Type is ITEM_07
    or ITEM_08), 5 none

    pEm    enemy work
    Id     hit-part selector, 0-5 (Gun_area)
 */
static VOID Gunarea_chg(ENEMY_WORK* pEm, ULONG Id);

/*
    sets the polygon RGB of the first Num parts

    pEm    enemy work
    Num    number of parts
    r      red
    g      green
    b      blue
 */
static VOID Color_chg(ENEMY_WORK* pEm, ULONG Num, ULONG r, ULONG g, ULONG b);

/*
    turns away from an SCA wall 1800 units ahead: on a hit adds a turn step to
    Cdir_y and returns 1, else clears Wall_at and returns 0. a new step is
    chosen while Wall_at is 0: -Spd only when the heading equals the facing
    away from the wall, else Spd

    pEm      enemy work
    Spd      turn step added to Cdir_y per frame, kept in Wall_at
    Flg      nonzero negates the chosen step
    returns  1 when a wall was hit
 */
static ULONG Em22_Wall_escape(ENEMY_WORK* pEm, SHORT Spd, ULONG Flg);

/*
    sets PARTS_BE_CUT_CK on the first 22 parts; called by Em22_Die at death

    pEm    enemy work
 */
static VOID Em22_set_cut_ck(ENEMY_WORK* pEm);

/*
    empty; no caller

    pEm    enemy work
 */
static VOID Em22_no_br(ENEMY_WORK* pEm);

/*
    patrol: plays motion 3 once, then repeats motion 1 while turning away from
    walls; each time motion 1 ends there is a 1 in 4 chance of starting it
    over. a target found by Em22_search_lv0 goes to Em22_mv0e (Sence_lv 1) or
    Em22_mv0f (Sence_lv 2)

    pEm    enemy work
    Kan    joint table of the current motion
    Seq    sequence table of the current motion
 */
static VOID Em22_mv00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    creeps toward the target at a quarter of motion 2's speed; when the motion
    ends plays motion 4 for 5 frames, then goes to Em22_mv0f

    pEm    enemy work
    Kan    joint table of the current motion
    Seq    sequence table of the current motion
 */
static VOID Em22_mv02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    plays motion 6 in reverse, turning toward the target if there is one, then
    goes to Em22_mv05

    pEm    enemy work
    Kan    joint table of the current motion
    Seq    sequence table of the current motion
 */
static VOID Em22_mv03(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    plays motion 5 once, then goes to Em22_mv00

    pEm    enemy work
    Kan    joint table of the current motion
    Seq    sequence table of the current motion
 */
static VOID Em22_mv04(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    without a target, searches for one (Em22_mv04 after 121 frames). while the
    heading is within 0x200 of the target, backs away at speed 40 while turning
    onto it: aligned goes to Em22_mv02. Routine_3 counts the search frames and
    the frames backed away from 4000 or farther; past 0x20 the routine
    restarts. further off goes to Em22_mv13

    pEm    enemy work
    Kan    joint table of the current motion
    Seq    sequence table of the current motion
 */
static VOID Em22_mv05(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    backs up with motion 1 played in reverse. closer than 2000 with no attack
    cooldown goes to Em22_mv09, or Em22_mv02 when facing more than 0x300 off.
    past 4000 picks Em22_mv0a, Em22_mv14 or Em22_mv08 at random, weighted by the
    target's Life. on motion frame 0x2E goes to Em22_mv0f

    pEm    enemy work
    Kan    joint table of the current motion
    Seq    sequence table of the current motion
 */
static VOID Em22_mv06(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    tongue attack, given up for Em22_mv0f while Tongue_flg is nonzero: on
    Routine_3 counts 18-25, with the target's Damage_cnt 0, the heading within
    0x100 and the target inside the Tongue_hit_l reach, hits once (25 damage)

    pEm    enemy work
    Kan    joint table of the current motion
    Seq    sequence table of the current motion
 */
static VOID Em22_mv08(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    bite with motion 0x15: on Routine_3 counts 2-6, with the target's
    Damage_cnt 0, the heading within 0x154 and the target closer than 2800 and
    alive, hits once (15 damage) with a blood effect at part 13; ends in
    Em22_mv0f

    pEm    enemy work
    Kan    joint table of the current motion
    Seq    sequence table of the current motion
 */
static VOID Em22_mv09(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    advance: plays motion 6 from frame 5, then repeats motion 0 while turning
    toward the target. closer than 2500 goes to Em22_mv0f; when the motion ends,
    farther than 8000 goes to Em22_mv00 with Sence_lv 1 and closer than 2000 to
    Em22_mv0f

    pEm    enemy work
    Kan    joint table of the current motion
    Seq    sequence table of the current motion
 */
static VOID Em22_mv0c(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    plays motion 4 in two steps and ends in Em22_mv04; from the 11th frame
    searches with Em22_search_lv1 every frame and goes to Em22_mv0f once a
    target is found

    pEm    enemy work
    Kan    joint table of the current motion
    Seq    sequence table of the current motion
 */
static VOID Em22_mv0e(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs at the target with motion 1: when the motion ends goes to Em22_mv0f;
    farther than 4000 goes to Em22_mv14; closer than 2000 with no attack
    cooldown goes to Em22_mv09

    pEm    enemy work
    Kan    joint table of the current motion
    Seq    sequence table of the current motion
 */
static VOID Em22_mv13(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs with motion 0x1E, steering at random toward the target or Dest_x/z.
    after 6 frames of SCA contact steers to Dest_x/z, and past 20 uses
    Em22_Wall_escape. goes to Em22_mv00 when Timer0 reaches 180 (it counts
    double while blocked), or Em22_mv0f closer than 2200

    pEm    enemy work
    Kan    joint table of the current motion
    Seq    sequence table of the current motion
 */
static VOID Em22_mv14(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    drop like Em22_mv0b, but waits for Sce_free0 (with EM_TYPE_SCE_FLG set
    while waiting) instead of searching; ends in Em22_mv00

    pEm    enemy work
    Kan    joint table of the current motion
    Seq    sequence table of the current motion
 */
static VOID Em22_mv17(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    per-frame update: Root_ck toward the player, then nothing more while
    STOP_EM is set. counts down Damage_cnt and At_cnt, runs the Routine_0
    handler, sets the hit-part bits, applies a pending Add_dir rotation,
    updates the tongue, sequence sound and damage effect, then does the
    enemy-contact and room (SCA) collision checks

    pEm    enemy work
 */
VOID EM_MAIN(ENEMY_WORK* pEm);

/*
    first-frame setup: sets up the neck and tongue parts, rolls Life from the
    Em22_life tables (SysFlag easy mode and SYS_WESTERN_VER pick the table;
    COMMON_FLG_164 takes off 10, or 20 in easy mode), resets the work fields,
    picks Routine_1 and the surface orientation and hit boxes from Type, sets
    up the shadow and registers EM_PLDM in G.pPldamage_Em

    pEm    enemy work
    Kan    joint table of the current motion
    Seq    sequence table of the current motion
 */
static VOID Em22_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs the move routine Em22_mv[Routine_1]

    pEm    enemy work
    Kan    joint table of the current motion
    Seq    sequence table of the current motion
 */
static VOID Em22_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    heads for the centre of the nearest SCA wall found by Sca_search, turns
    onto it when Wall_turn_ck hits, moves on until the next hit, turns again
    and goes to Em22_mv15. the 180-frame fallback to Em22_mv00 tests Timer0,
    which this routine clears but never advances

    pEm    enemy work
    Kan    joint table of the current motion
    Seq    sequence table of the current motion
 */
static VOID Em22_mv01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    crawls along a wall. when the wall ahead faces the other axis it plays
    motion 0x11 and moves onto it; when no wall is ahead it plays motion 0x10
    and pivots around the end of the current one. goes to Em22_mv0d when a
    target is found or Em22_wall_hosei reports an entry without Id bit 0x200

    pEm    enemy work
    Kan    joint table of the current motion
    Seq    sequence table of the current motion
 */
static VOID Em22_mv07(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    leap attack: winds up (only if EM22_ATTR_MOVING was set), jumps at the
    target and on motion frames 11-14 hits once if its Damage_cnt is 0, its
    bearing is -199..711 and it is within 2200 (100 damage when its life is
    over 110, else 80; a survivor keeps at least 40), then lands and goes to
    Em22_mv0f

    pEm    enemy work
    Kan    joint table of the current motion
    Seq    sequence table of the current motion
 */
static VOID Em22_mv0a(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Dm_eff_func set by the Em22_mv0a hit: on even steps rotates one of four
    offsets by G.Player.Timer0 << 11 and spawns an effect on the player;
    removes itself after 7 steps

    pEm    enemy work
 */
static VOID func_80104204(ENEMY_WORK* pEm);

/*
    waits with motion 3 until Sence_lv is 2 or a target is found, then drops
    under gravity, resets to floor orientation partway down, lands and goes to
    Em22_mv00

    pEm    enemy work
    Kan    joint table of the current motion
    Seq    sequence table of the current motion
 */
static VOID Em22_mv0b(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    leaves a wall: higher than 0x903 above the ground, first repeats motion
    0x1B along the surface; then plays motion 0x1A or 0x0C while closing on
    height Ground - 0x64F, steps 0x64F off the wall onto the floor, and after
    4 frames goes to Em22_mv0e. EM_BE_FALLING, SC_AT and DAMAGE_CNT_HOLD are set
    until the step

    pEm    enemy work
    Kan    joint table of the current motion
    Seq    sequence table of the current motion
 */
static VOID Em22_mv0d(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    chooses the next move routine from the target's distance (bands 2500, 4500,
    6500), bearing and Life, partly at random, and runs it in the same frame
    (unless Routine_1 is 0x0F), then clears EM22_ATTR_DM_RECOVER. a dead target
    or Routine_0 7 picks Em22_mv0e; with Type bit 0x10 and Life under 50 there
    is a 1 in 4 chance of Em22_mv01. farther than 6499 sets Sence_lv 2 unless it
    is already 2 at 10000 or more, which picks Em22_mv0c

    pEm    enemy work
    Kan    joint table of the current motion
    Seq    sequence table of the current motion
 */
static VOID Em22_mv0f(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    scripted drop: holds motion 3 until Sce_free0 is set, falls, resets to
    floor orientation partway down, lands, then waits for Sce_free0 again
    before going to Em22_mv0e

    pEm    enemy work
    Kan    joint table of the current motion
    Seq    sequence table of the current motion
 */
static VOID Em22_mv10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    scripted drop like Em22_mv10, but falls in motion 0x13 without the
    orientation reset and plays enemy sound 2 on landing

    pEm    enemy work
    Kan    joint table of the current motion
    Seq    sequence table of the current motion
 */
static VOID Em22_mv11(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    scripted wait with sequence sound muted: holds the first frame of motion 0
    until Sce_free0 is set, then plays it with its root motion until Sce_free0
    is set again, and stays there

    pEm    enemy work
    Kan    joint table of the current motion
    Seq    sequence table of the current motion
 */
static VOID Em22_mv12(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    turns toward the target in the current surface plane while playing motion
    0; closer than 2500 or after 256 frames sets Sence_lv 2 and goes to
    Em22_mv0b, which then drops at once

    pEm    enemy work
    Kan    joint table of the current motion
    Seq    sequence table of the current motion
 */
static VOID Em22_mv15(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    scripted start: holds motion 0x0E with SC_AT set until Sce_free0 is set,
    plays it while moving Pos_y to 0 from frame 5, then clears SC_AT and Type
    bits 12-15 and goes to Em22_mv05

    pEm    enemy work
    Kan    joint table of the current motion
    Seq    sequence table of the current motion
 */
static VOID Em22_mv16(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    on a new hit (Routine_1 is the weapon id): targets the player, frees the
    tongue if held, sets Sence_lv 2 and picks Damage_no, clearing the wall and
    leap bits of EM22_FREE.Attribute when it is not 0. every frame runs
    Em22_dm[Damage_no]

    pEm    enemy work
    Kan    joint table of the current motion
    Seq    sequence table of the current motion
 */
static VOID Em22_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    sets Damage_no: 0 during a climb-up turn, 7 during a leap, 5 or 2 off the
    floor, else by weapon id and Cdir_ck (some ids at random). ids not listed
    leave Damage_no unchanged

    pEm    enemy work
 */
static VOID Em22_damage_ck(ENEMY_WORK* pEm);

/*
    picks the move routine after a damage reaction. closer than 2500:
    Em22_mv13 (with EM22_ATTR_DM_RECOVER) when the target's heading is within
    0x140 of the licker, else Em22_mv0c or Em22_mv0f at random. farther:
    Em22_mv14 when within 0x1E0, else Em22_mv0c

    pEm    enemy work
 */
static VOID Em22_damage_after_ck(ENEMY_WORK* pEm);

/*
    damage without a reaction: if alive, restores the saved routine word,
    plays the hit sound and blood and runs the restored move routine this
    frame; if dead, goes to the die state with no sound or blood

    pEm    enemy work
    Kan    joint table of the current motion
    Seq    sequence table of the current motion
 */
static VOID Em22_dm_no(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    short knockback: hit sound and blood, one turn step of 0x80 toward the
    target's heading (its reverse without DAMAGE_FLG_HIT_FRONT), then slides
    along the target's heading, slowing, with motion 8; then
    Em22_damage_after_ck or the die state

    pEm    enemy work
    Kan    joint table of the current motion
    Seq    sequence table of the current motion
 */
static VOID Em22_dm_s(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    knocked off a wall: pushes away by the wall direction in Timer3, falls
    under gravity to Pos_y 0, restores the floor hit boxes and gets up, then
    Em22_damage_after_ck. if dead, advances Routine_2 instead of getting up

    pEm    enemy work
    Kan    joint table of the current motion
    Seq    sequence table of the current motion
 */
static VOID Em22_dm_fall(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    knockdown with motion 9: slides while Sca_ofs moves back, holds for a
    random Timer0 (Rnd() & 0x11), gets up with motion 0x16, then
    Em22_damage_after_ck. if dead, advances Routine_2 at the hold

    pEm    enemy work
    Kan    joint table of the current motion
    Seq    sequence table of the current motion
 */
static VOID Em22_dm_lf(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    knockdown with motion 0x0A: slides at speed 100, then 50 from the 4th
    frame, then gets up with motion 5 played in reverse and runs
    Em22_damage_after_ck. if dead, advances Routine_2 instead of getting up

    pEm    enemy work
    Kan    joint table of the current motion
    Seq    sequence table of the current motion
 */
static VOID Em22_dm_lb(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    like Em22_dm_fall, but starts with motion 0x22 and no push; at Routine_3 2
    moves 600 along X or Z by the super matrix's Get_axis2 result. once the
    next step would reach Pos_y 0 it sets Pos_y to Ground, while the landing
    test is still Pos_y >= 0

    pEm    enemy work
    Kan    joint table of the current motion
    Seq    sequence table of the current motion
 */
static VOID Em22_dm_fall_v(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    reaction for weapon ids 10 and 17; its code does the same as Em22_dm_s

    pEm    enemy work
    Kan    joint table of the current motion
    Seq    sequence table of the current motion
 */
static VOID Em22_dm_flame(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Em22_dm[7], hit during the leap: falls to the Ground_y saved by
    Em22_mv0a, restores the floor hit boxes and gets up, like Em22_dm_fall

    pEm    enemy work
    Kan    joint table of the current motion
    Seq    sequence table of the current motion
 */
static VOID Em22_dm_leap(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    sets Damage_no to the Em22_die index: 3 during a climb-up turn, 5 during a
    leap, 4 or 2 off the floor, else 1 or 0 by Cdir_ck against the player

    pEm    enemy work
 */
static VOID Em22_die_ck(ENEMY_WORK* pEm);

/*
    on the first frame marks the enemy killed, flags its parts for cut checks
    and picks the death type; every frame runs Em22_die[Damage_no]

    pEm    enemy work
    Kan    joint table of the current motion
    Seq    sequence table of the current motion
 */
static VOID Em22_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    death with motion 0x1C, stepping Sca_ofs down toward -1000, then motion
    0x0B; then sets Kage_Rno 1 so Shadow_move spreads the shadow

    pEm    enemy work
    Kan    joint table of the current motion
    Seq    sequence table of the current motion
 */
static VOID Em22_die_f(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    death with motion 0x1D while Sca_ofs rises toward -100; then sets
    Kage_Rno 1

    pEm    enemy work
    Kan    joint table of the current motion
    Seq    sequence table of the current motion
 */
static VOID Em22_die_b(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    wall death: falls with Em22_dm_fall, plays the death sound, then motion
    0x0B and sets Kage_Rno 1

    pEm    enemy work
    Kan    joint table of the current motion
    Seq    sequence table of the current motion
 */
static VOID Em22_die_wall(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    death during a climb-up turn: resets the orientation, plays motion 9 then
    0x0B and sets Kage_Rno 1

    pEm    enemy work
    Kan    joint table of the current motion
    Seq    sequence table of the current motion
 */
static VOID Em22_die_climb(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Em22_die_wall using Em22_dm_fall_v for the fall

    pEm    enemy work
    Kan    joint table of the current motion
    Seq    sequence table of the current motion
 */
static VOID Em22_die_wall_v(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty

    pEm    unused
    Kan    unused
    Seq    unused
 */
static VOID Em22_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty

    pEm    unused
    Kan    unused
    Seq    unused
 */
static VOID Em22_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    calls Em22_pldm_tbl[Routine_1]; the table has no entries, so the call
    reads past it

    pEm    enemy work
    Kan    joint table of the current motion
    Seq    sequence table of the current motion
 */
VOID EM_PLDM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Em22_die[5], death during the leap: Em22_die_wall using Em22_dm_leap for
    the fall

    pEm    enemy work
    Kan    joint table of the current motion
    Seq    sequence table of the current motion
 */
static VOID Em22_die_leap(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    transforms pSvec by part Parts_no's world matrix and spawns effect
    (Id, Type, Zoom) at that world point with the identity matrix; no caller

    pEm       enemy work
    Id        effect id
    Type      effect type byte, ESP_TYPE()
    Zoom      effect scale
    Cdir_y    effect direction
    Parts_no  part whose world matrix is used
    pSvec     offset in that part's frame
 */
static VOID Set_esp_w(ENEMY_WORK* pEm, ULONG Id, ULONG Type, ULONG Zoom, ULONG Cdir_y, ULONG Parts_no, SVECTOR* pSvec);

/*
    spawns effect (Id, Type, Zoom) at pSvec on part Parts_no's world matrix

    pEm       enemy work
    Id        effect id
    Type      effect type byte, ESP_TYPE()
    Zoom      effect scale
    Cdir_y    effect direction
    Parts_no  part whose world matrix is used
    pSvec     offset in that part's frame
 */
static VOID Set_esp_s(ENEMY_WORK* pEm, ULONG Id, ULONG Type, ULONG Zoom, ULONG Cdir_y, ULONG Parts_no, SVECTOR* pSvec);

/*
    gets the player's bearing relative to the enemy's heading

    pEm      enemy work
    returns  bearing, -0x7FF..0x800
 */
static LONG Get_dir_pl(ENEMY_WORK* pEm);

#endif      // EM22_H
