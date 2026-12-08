/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\EM25.H
 */
#ifndef EM25_H
#define EM25_H

#include "DEF\TYPES.H"

struct tagEM25_FREE
{
    SHORT at_cnt;        // attack-cooldown counter
    SHORT Flip;          // left/right mirror-turn amount added to Cdir_y
    SHORT sch_flg;       // tested by EM25.C but never written there; while nonzero sc_timer counts
    SHORT sc_timer;      // counts while sch_flg is set; otherwise cleared and the Rno*_bak copies refreshed
    UCHAR Foot_flg;      // per-foot "already played step sound" bit flags
    UCHAR Foot_cnt;      // starts at 8; each new foot effect takes one while it is 3 or more
    UCHAR Place;         // current place/motion state index (Em25_move_tbl)
    UCHAR Jump_flg;      // jump-in-progress flag
    UCHAR Die_weak;       // "weak death" (non-redie) flag
    UCHAR Kage_routine;  // shadow-draw routine selector
    SHORT Sc_dir;        // scripted-turn target direction
    SCA_DATA* pWall;     // SCA wall data this enemy is locked against
    LONG Down_point;     // Y position to settle at when going down/underwater
    UCHAR Wall_pos;      // wall-lock position index
    UCHAR Em_next;       // next motion routine to switch to
    UCHAR Nowall_cnt;     // frames since no wall was found nearby
    UCHAR Rno1_bak;      // saved Routine_1
    UCHAR Rno2_bak;      // saved Routine_2
    UCHAR Rno3_bak;      // saved Routine_3
    UCHAR Cont_flg;      // set by wall moves; damage handlers then resume the routine saved in Rno*_bak
    UCHAR Target_pl;     // 0 = target G.Player, nonzero = target the sub-player
    UCHAR Foot_se;       // footstep sound-effect id
    UCHAR No_redie;      // suppresses the weak-death reaction when set
    SCHAR Hitline; // hit-reaction side: negative = back hit, 0/positive = front hit
    UCHAR Spark_cnt;     // spark-effect frame counter
    UCHAR Dmg_type;      // damage-reaction type, copied from Routine_1
    UCHAR No_fire;       // fire/burn-immunity counter
    UCHAR Water_rno;     // underwater death/sink routine step
    UCHAR Water_flt;         // floating-on-water flag, set once the corpse has gone down in water
    ENEMY_WORK* pPartner;    // another Em25 found in the room at init, or 0 if none
    SHORT Float_ofs;         // accumulated bob offset added to Water + 70 while floating
};

// Em25 work kept in the enemy generic Free[] area; starts 4 bytes after ENEMY_WORK.Free.
#define EF_OF(pE)   ((EM25_FREE*)&(pE)->Free[1])
#define EF          EF_OF(pEm)

// spider Type & 0xF values: where it starts
#define TYPE_25_FLOOR   0
#define TYPE_25_TENJO00 2   // ceiling
#define TYPE_25_WALL00  4   // first wall value (4-11)
#define TYPE_25_WALL10  6

// type argument of Set_blood
#define EM25_BLOOD_ROW       0x7F        // blood_id_tbl row
#define EM25_BLOOD_AT_WATER  (1 << 7)    // world placement only: Y is moved to Water

// Type argument of Set_poison
#define EM25_POISON_TYPE     0x7F        // effect type byte, ESP_TYPE()
#define EM25_POISON_WORLD    (1 << 7)    // spawn at a world position, not on the part matrix

#ifdef OVL_28
#define EM_MAIN     Em225
#else
#define EM_MAIN     Em125
#endif

// functions of EM25.C. in the comments below, Place is 0 floor, 1 ceiling, 2 and 3 wall

/*
    per-frame entry (Em125/Em225): unless stopped, ticks counters, dispatches by Routine_0, then
    updates nFloor, collision, shadow and sparks. while stopped with EF->Water_flt set, sets
    Pos_y to the smaller of Water_ck() + 70 and Ground
*/
VOID EM_MAIN(ENEMY_WORK* pEm);

/*
    initializes the enemy: random life, hit counters, work area, neck, shadow, hitbox, partner
    (another enemy 0x25), and Place and orientation by Type & 0xF
*/
static VOID Em25_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Routine_0 1: picks the target, dispatches by Place, sets the gun range, ticks cooldowns and,
    while sch_flg is clear, saves Routine_1..3 in Rno*_bak
*/
static VOID Em25_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    floor move: dispatches Routine_1 through Em25_floor_tbl
*/
static VOID Em25_Move_floor(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    idle: plays motion 0 for a random time, then starts mv01 or mv04 (Routine_1 1 or 4)
*/
static VOID Em25_mv_taiki(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    floor idle: runs Em25_mv_taiki, then may start a turn (mv05), a leap (mv09), a charge
    (mv07) or a spit (mv08) from the target's distance and angle, the player-fired flag and
    chance
*/
static VOID Em25_mv000(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    walks with the Em25_mv01_tbl row for Routine_1, steering toward the target, at the speed
    from Em25_foot_set plus the row's bonus, until a random timer ends or, on the floor, the
    target is within 1500
*/
static VOID Em25_mv01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    turns in place in a random direction (reversed off the floor) for a random time
*/
static VOID Em25_mv04(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    turns toward the target, with motion and step chosen by Routine_1 (5 or 6), until within one
    step or Timer1 runs out
*/
static VOID Em25_mv05(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    floor charge: steps forward, turns toward the target, then rushes it until timeout, contact,
    losing the 0x200 aim or a melee hit; recovers and sets at_cnt
*/
static VOID Em25_mv07(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    poison spit: calls Set_poison as motion 0x0B starts and returns to idle when it ends.
    Routine_2 3 (Em25_mv08sp) is not set by this function
*/
static VOID Em25_mv08(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    spit stepped by Routine_3: plays motion 0x0A, spits when the sequence flag 0x10000 appears
    (aimed by Get_wallshot on the walls), and returns 1 once Routine_3 reaches 3
*/
static LONG Em25_mv08sp(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    leap: picks a heading about a quarter turn to either side of the target and sets Spd along
    it; while motion 8 plays, steers toward the target and moves by Spd turned again by
    Cdir_y + Flip + that heading
*/
static VOID Em25_mv09(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    ceiling move: dispatches Routine_1 through Em25_ceiling_tbl
*/
static VOID Em25_Move_ceiling(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    ceiling idle: like Em25_mv000 without the far-off-angle turn; may also start a walk
*/
static VOID Em25_mv001(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    ceiling walk: Em25_mv01 plus collision checks (nothing more on a 0x200 hit). at a 0x400
    hit: turns toward a wall partner within 2500 (mv0b); else, with Nowall_cnt and
    Room_enemy_flg 0x20 both clear, starts the move to a wall (mv0a) only if one qualifies
    (Wall_pos is overwritten by the search even when none does); else turns (mv04)
*/
static VOID Em25_mv011(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    ceiling charge: like Em25_mv07 but spits on the first rush frame and every 12 after, has
    no melee check and sets at_cnt to 60 instead of 15
*/
static VOID Em25_mv071(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    ceiling to wall: turns to Sc_dir, plays motion 0x0E, then moves onto the wall (Place 2)
*/
static VOID Em25_mv0a(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    walks for 60 frames, applying each frame the turn step toward pPartner chosen at the start;
    stops moving on scenery contact
*/
static VOID Em25_mv0b(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Place 2: dispatches Routine_1 through move_wall_tbl
*/
static VOID Em25_Move_walldown(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    wall setup: orients Cdir by Wall_pos, sets the wall hitbox, clears Sc_dir, hides the shadow
    and starts motion 0
*/
static VOID Em25_wall_init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    after Em25_wall_init: if the target is over 3500 lower and the computed crawl time is not
    0, crawls first (Routine_1 1, then 2); otherwise waits (Routine_1 2)
*/
static VOID Em25_Mv_wall000(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    crawls along the wall for Timer0 frames, then goes to Routine_1 = EF->Em_next
*/
static VOID Em25_Mv_wall10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    waits Timer0 frames, then sometimes spits (wall70) when within 3000, else turns (wall30)
*/
static VOID Em25_Mv_wall200(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    turns on the wall toward the target's side in bursts with pauses; charges (wall60) when
    Sc_dir reaches the +/-0x400 goal, or spits (wall70) if already aligned at the start
*/
static VOID Em25_Mv_wall30(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    turns on the wall to Sc_dir 0x800, waits while Room_enemy_flg 0x20 is set, then sets that
    flag, climbs to Down_point and goes to wall50. with Em_next 0 the turn step is random and
    pauses are interleaved. a pause starting on the frame the turn completes replaces the
    wait or climb state
*/
static VOID Em25_Mv_wall40(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    waits while a partner on the ceiling is within 2500, then crawls from the wall onto the
    ceiling (Place 1)
*/
static VOID Em25_Mv_wall50(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    charges along the wall until an edge, contact or melee hit, then goes to wall40
*/
static VOID Em25_Mv_wall60(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    turns toward the target for up to 16 frames, spits along Get_wallshot, then goes to wall40.
    Routine_2 3 (Em25_mv08sp) is not set by this function
*/
static VOID Em25_Mv_wall70(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    returns the wall spit heading: Wall_pos * 0x400 plus 3/4 of Sc_dir (negated for Wall_pos 0)
*/
static SHORT Get_wallshot(ENEMY_WORK* pEm);

/*
    Place 3: dispatches Routine_1 through move_wallset_tbl
*/
static VOID Em25_Move_wallset(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    first move of a wall placement: Em25_wall_init, then Em25_Mv_wall201
*/
static VOID Em25_Mv_wall001(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    waits until the target is within 7200 or near the wall's face coordinate, then spits (within
    3000) or turns
*/
static VOID Em25_Mv_wall201(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// functions of EM25_S0.C

/*
    Routine_0 2: saves Routine_1 as Dmg_type, caches the water height and dispatches
    Em25_dm[Routine_1 - 1]
*/
static VOID Em25_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    light damage: dispatches by Place through dmg_nml_tbl
*/
static VOID Em25_dm_nml(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    stagger: blood (unless Dmg_type 1), plays motion 1, then leaps (mv09) or picks a move from
    next_rtn_tbl
*/
static VOID Em25_dm_nml00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    light damage on the ceiling: with Cont_flg set resumes the saved move, else as
    Em25_dm_nml00
*/
static VOID Em25_dm_nml10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    light damage on a wall: blood (unless Dmg_type 1), then with Cont_flg set resumes the saved
    move, else sets Em_next 1 and goes to wall40
*/
static VOID Em25_dm_nml20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    heavy damage: dispatches by Place through dmg_ftl_tbl
*/
static VOID Em25_dm_ftl(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    heavy damage on the floor: Foot_break_set, plays motion 1, then leaps (mv09)
*/
static VOID Em25_dm_ftl00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    heavy damage on the ceiling: with Cont_flg set breaks a leg and resumes the saved move; else
    falls (dm_ftl11_tbl) or, with Type bit 0 set, runs Em25_dm_ftl12
*/
static VOID Em25_dm_ftl10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    starts the ceiling fall: downward speed, hit zones off, invulnerable, breaks a leg and
    spawns 1 or 2 children
*/
static VOID Em25_dm_ftl110(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    falls while rolling by 0x800 about z; at Ground restores hit zones, plays the landing sound
    and, once the roll is done, starts motion 9
*/
static VOID Em25_dm_ftl111(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    when the landing motion ends, returns to the floor (Place 0, Routine_0 1) and ends the
    invulnerability
*/
static VOID Em25_dm_ftl112(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    ceiling heavy damage with Type bit 0 set: spawns 1 or 2 children on the first frame, then runs
    Em25_dm_ftl00
*/
static VOID Em25_dm_ftl12(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    heavy damage on a wall: with Cont_flg set breaks a leg and resumes the saved move; else
    falls (dm_ftl21_tbl) or, with Type bit 0 set, breaks a leg, spawns children and goes to
    wall40 with Em_next 1
*/
static VOID Em25_dm_ftl20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    starts the wall fall: Em25_dm_ftl110, then sets the along-body speed and the rotation
    offsets for Em25_dm_ftl211
*/
static VOID Em25_dm_ftl210(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    accelerates along the wall until 400 above Ground, then lands upright, starts motion 9 and
    moves on to Em25_dm_ftl112
*/
static VOID Em25_dm_ftl211(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    on the first frame sprays blood and, when a D_life counter is negative, breaks a leg and
    resets the counters; then Em25_dm_nml
*/
static VOID Em25_dm_combo(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    sets Routine_1 7, runs Em25_dm_ftl, then sprays blood from up to 2 - Damage_no / 3 random
    visible parts
*/
static VOID Em25_dm_gnml(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    sprays blood from up to 5 random visible parts, then handles it as light damage (Routine_1
    2)
*/
static VOID Em25_dm_fire(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    marks a random leg broken (while Foot_cnt >= 3) and sets up its outer part's effect fields,
    tints the leg's first part, sprays blood, then handles it as light damage
*/
static VOID Em25_dm_H2SO4(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    starts the spark effect for 20 frames, then handles it as heavy damage (Routine_1 7)
*/
static VOID Em25_dm_spark(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    sprays blood at most once per 30 frames, then resumes the saved move
*/
static VOID Em25_dm_fire2(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Routine_0 3: saves Dmg_type, caches the water height, dispatches em25_die_tbl, floats the
    body and sets the enemy-dead flag
*/
static VOID Em25_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    normal death: dispatches by Place through die_nml_tbl, or runs Em25_Die_nml30 if Die_weak
*/
static VOID Em25_Die_nml(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    floor death: plays motion 0x0C; at sequence flag 0x80000 starts floating if in water and
    enters Routine_0 7, setting Life 1 and Die_weak unless No_redie
*/
static VOID Em25_Die_nml00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    ceiling death: dispatches Routine_2 through die_nml10_tbl
*/
static VOID Em25_Die_nml10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    starts the ceiling death fall: downward speed, Pos_y moved down 800, blood
*/
static VOID Em25_Die_nml100(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    falls under gravity until Ck_land hits water or ground, then switches to the floor, plays
    the landing sound and calls Em25_Die_nml1010
*/
static VOID Em25_Die_nml101(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    landing: releases Room_enemy_flg 0x20 if Cont_flg; unless Hitline is positive, spawns eight
    splashes around part 0 at water height and starts floating
*/
static VOID Em25_Die_nml1010(ENEMY_WORK* pEm);

/*
    last step of the ceiling and wall death falls, normal and heavy: at sequence flag 0x80000
    enters Routine_0 7, setting Life 1 and Die_weak unless No_redie
*/
static VOID Em25_Die_nml102(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    wall death: dispatches Routine_2 through die_nml20_tbl
*/
static VOID Em25_Die_nml20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    starts the wall death fall: along-body speed, rotation offsets, blood
*/
static VOID Em25_Die_nml200(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    accelerates along the wall until Ck_land (400 offset), then lands upright on Place 0, plays
    the landing sound and calls Em25_Die_nml1010
*/
static VOID Em25_Die_nml201(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    death of a Die_weak body: motion 0x0D, 1-4 children, blood, then Routine_0 7
*/
static VOID Em25_Die_nml30(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    heavy death: dispatches by Place through die_ftl_tbl, or runs Em25_Die_ftl30 if Die_weak
*/
static VOID Em25_Die_ftl(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    heavy floor death: breaks off part 19 and spawns 6-9 children; at sequence flag 0x40000
    starts floating if in water and enters Routine_0 7
*/
static VOID Em25_Die_ftl00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    heavy ceiling death: on the first frame breaks off part 19 and spawns children, then runs
    Em25_Die_nml10
*/
static VOID Em25_Die_ftl10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    heavy wall death: dispatches Routine_2 through die_ftl20_tbl
*/
static VOID Em25_Die_ftl20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    starts the heavy wall death fall, breaking off part 19 and spawning children
*/
static VOID Em25_Die_ftl200(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    heavy death of a Die_weak body: motion 0x0D, 6-9 children, breaks off part 19, then
    Routine_0 7
*/
static VOID Em25_Die_ftl30(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    disables neck rotation, sets part 19 up to break off and sprays blood from it
*/
static VOID Die_break_set(ENEMY_WORK* pEm);

/*
    on a first death's first frame sprays blood from the body and random parts, then
    Em25_Die_ftl
*/
static VOID Em25_Die_gnml(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    on a first death's first frame sprays blood and darkens the model, then Em25_Die_nml
*/
static VOID Em25_Die_fire(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    on a first death's first frame sets effect fields on part 19, recolors the model, sprays
    blood and sets No_redie; then Em25_Die_nml
*/
static VOID Em25_Die_H2SO4(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    on a first death recolors the model and starts sparks; switches Routine_1 to 2 and runs
    Em25_Die_nml
*/
static VOID Em25_Die_spark(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Routine_0 4: empty
*/
static VOID Em25_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Routine_0 7: when the current motion ends, restarts motion 0x0D after a random delay,
    repeatedly; on the first frame starts the shadow's death states (Kage_routine 2). floats
    the body if it landed in water and sets its hit-zone bits
*/
static VOID Em25_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    shadow state by Kage_routine: 0 shown unless over water, 1 hidden, 2-4 once dead and off
    water, recolored and widened for 90 frames
*/
static VOID Em25_kage_move(ENEMY_WORK* pEm);

/*
    while Water_rno is set: sinks the body below the water line, lets it rise to the surface,
    then bobs it. without water, puts it on the ground and clears Water_flt
*/
static VOID Em25_float_move(ENEMY_WORK* pEm);

/*
    sets Spd_x from the planar distance between foot part Flg * 8 + 4 in the current pose and at
    its last world position; 0 if Foot_flg bit Flg * 4 is set
*/
static VOID Em25_foot_set(ENEMY_WORK* pEm, UCHAR Flg);

/*
    returns the turn step (0 or +/-rr) toward the target, or off the floor toward the target's
    point mirrored through the enemy; does not change Cdir_y
*/
static SHORT Em25_goto00(ENEMY_WORK* pEm, SHORT rr);

/*
    searches the current collision hits for a wall on the faced side whose Floor value is at
    least -Pos_y / 1800; returns its direction + 1, or 0. overwrites pWall and Sc_dir for each
    hit tried
*/
static ULONG Ck_lock_wall(ENEMY_WORK* pEm);

/*
    turns by rot in the wall plane (Cdir_y, or Cdir_x on even Wall_pos) and adds the same
    amount to Sc_dir. for Wall_pos 0, rot is negated for both
*/
static VOID Em25_wall_rot(ENEMY_WORK* pEm, SHORT rot);

/*
    adds Spd_x/y/z, rotated by Cdir plus the given angle offsets, to Pos_x/y/z
*/
static VOID Em25_add_speed(ENEMY_WORK* pEm, LONG rx, LONG ry, LONG rz);

/*
    returns nonzero if the enemy is within 2500 of the end of pWall that Scdir leads to
*/
static LONG Ck_wall_edge(ENEMY_WORK* pEm, SHORT Scdir);

/*
    returns 1 if the target's Z (odd dir) or X (even dir) is within 3000 of
    Sca_get_pos(dir, pSc)
*/
static LONG Ck_near_wall(ENEMY_WORK* pEm, SCA_DATA* pSc, SHORT dir);

/*
    returns 1 if a collision test of radius r hits a wall other than pWall whose Floor value is
    at least -Pos_y / 1800
*/
static LONG Ck_wall_other(ENEMY_WORK* pEm, SHORT r);

/*
    returns the turn step (0 or +/-rot) toward the target as seen from heading Wall_pos * 0x400
*/
static SHORT Ck_wall_to_pl(ENEMY_WORK* pEm, SHORT rot);

/*
    spawns the blood_id_tbl[type & EM25_BLOOD_ROW] effect on part `parts`, attached to it or at a
    Place-dependent offset (at water height if type has bit 0x80). the effect direction is
    computed from the enemy's position to itself, so it never varies
*/
static VOID Set_blood(ENEMY_WORK* pEm, UCHAR parts, UCHAR type);

/*
    spawns a poison effect (id 0x1D) aimed along Dir: attached to part 0, or with Type bit 0x80
    placed in the world at an offset rotated by Cdir
*/
static VOID Set_poison(ENEMY_WORK* pEm, ULONG Type, SHORT Dir);

/*
    if player pl (0 player, else sub-player) is within R and not invulnerable, calls its
    life-down function with 20, starts its damage or death routine and returns 1
*/
static ULONG atck_ck_main(ENEMY_WORK* pEm, ULONG pl, LONG R);

/*
    melee check on the player, then on the sub-player if present, within height H. plays a hit
    sound (and vibration for the player) and returns 1 on the first hit
*/
static ULONG Em25_atck_ck(ENEMY_WORK* pEm, LONG R, LONG H);

/*
    breaks off a random leg and returns 0. if that leg is gone or Foot_cnt < 3, sprays blood
    from part 19 and returns 1; does nothing but return 1 for Dmg_type 14
*/
static LONG Foot_break_set(ENEMY_WORK* pEm);

/*
    spawns up to cnt enemies of id 0x26 here and runs each once, keeping under 18 of them.
    does nothing for Dmg_type 14, and usually nothing in EX Battle
*/
static VOID Em25_Set_child(ENEMY_WORK* pEm, USHORT type, UCHAR cnt);

/*
    puts player pl into damage routine dir + 2 and makes it invulnerable
*/
static VOID Em25_Pl_to_dmg(ULONG pl, UCHAR dir);

/*
    puts player pl into its death routine
*/
static VOID Em25_Pl_to_die(ULONG pl);

/*
    sets Target_pl and returns the target: the sub-player if present, closer than the player and
    ranked 1 in L_spl bits 30-31, else the player
*/
static ENEMY_WORK* Get_target_pl(ENEMY_WORK* pEm);

/*
    at sequence flag 0x100000 plays the next foot_se_tbl sound, or sound 10 if Water is nonzero
*/
static VOID Set_foot_se(ENEMY_WORK* pEm);

/*
    sets the poly color of parts 0-19 to Rgb
*/
static VOID Chg_modelcol(ENEMY_WORK* pEm, ULONG Rgb);

/*
    tests Pos_y + Fe against the water surface when it is above Ground, else against Ground.
    on contact snaps Pos_y (plus Fw or Fg), sets Hitline and returns -1 (water) or 1 (ground);
    else returns 0
*/
static LONG Ck_land(ENEMY_WORK* pEm, LONG Fe, LONG Fg, LONG Fw);

/*
    counts Spark_cnt down; on every other frame spawns spark effects on up to 3 random
    biripos_tbl parts
*/
static VOID Em25_spark_move(ENEMY_WORK* pEm);

/*
    sets the Be_flg gun hit-zone bits from Place and, on walls, the height difference to the
    player
*/
static VOID Set_gunrange(ENEMY_WORK* pEm);

#endif // EM25_H
