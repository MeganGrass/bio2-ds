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

#include "TYPES.H"

#include "EM\EM_BE.H"
#include "EM_SUB.H"
#include "SCA.H"

#define EM25_R1_IDLE            0   // ENEMY_WORK.Routine_1 of EM_R0_MOVE on the floor and ceiling: idle
#define EM25_R1_WALK_FAST       1   // walk, Em25_mv01_tbl row 0
#define EM25_R1_WALK_MID        2   // walk, row 1
#define EM25_R1_WALK_SLOW       3   // walk, row 2
#define EM25_R1_TURN_RANDOM     4   // turn in a random direction
#define EM25_R1_TURN_FAST       5   // turn toward the target, fast
#define EM25_R1_TURN_SLOW       6   // turn toward the target, slow
#define EM25_R1_CHARGE          7   // charge
#define EM25_R1_SPIT            8   // poison spit
#define EM25_R1_LEAP            9   // leap
#define EM25_R1_TO_WALL         10  // ceiling: move onto the wall
#define EM25_R1_PARTNER_TURN    11  // ceiling: turn toward the partner and walk

#define EM25_WALL_START         0   // Routine_1 of EM_R0_MOVE on a wall (Place 2 and 3): first frame
#define EM25_WALL_CRAWL         1   // crawl
#define EM25_WALL_WAIT          2   // wait
#define EM25_WALL_AIM           3   // turn sideways toward the player
#define EM25_WALL_CLIMB         4   // turn head down and climb down
#define EM25_WALL_TO_CEILING    5   // back up to the ceiling
#define EM25_WALL_CHARGE        6   // charge
#define EM25_WALL_SPIT          7   // poison spit

#define EM25_DEAD_TWITCH        0   // Routine_1 of EM_R0_DEAD: motion playing
#define EM25_DEAD_PAUSE         1   // pause before motion 13 again

#define EM25_IDLE_WAIT          1   // Routine_2 of Em25_mv_taiki: waiting

#define EM25_WALK_LOOP          1   // Routine_2 of Em25_mv01: walking

#define EM25_TURN_LOOP          1   // Routine_2 of Em25_mv04 and Em25_mv05: turning
#define EM25_TURN_END           2   // turn done (Em25_mv05)

#define EM25_CHARGE_STEP        1   // Routine_2 of Em25_mv07 and Em25_mv071: step forward
#define EM25_CHARGE_TURN_SETUP  2   // start turning
#define EM25_CHARGE_TURN        3   // turn toward the target
#define EM25_CHARGE_RUN_SETUP   4   // start the rush
#define EM25_CHARGE_RUN         5   // rushing
#define EM25_CHARGE_STOP_SETUP  6   // start recovering
#define EM25_CHARGE_STOP        7   // recovering
#define EM25_CHARGE_END         8   // back to idle

#define EM25_SPIT_PLAY          1   // Routine_2 of Em25_mv08: spitting
#define EM25_SPIT_END           2   // back to idle
#define EM25_SPIT_SP            3   // Em25_mv08sp; never stored

#define EM25_SPITSP_AIM         1   // Routine_3 of Em25_mv08sp: wait for EM25_SEQ_SPIT
#define EM25_SPITSP_PLAY        2   // rest of the motion
#define EM25_SPITSP_DONE        3   // finished

#define EM25_LEAP_AIR           1   // Routine_2 of Em25_mv09: in the air
#define EM25_LEAP_END           2   // back to idle

#define EM25_TOWALL_TURN        1   // Routine_2 of Em25_mv0a: turn to Sc_dir
#define EM25_TOWALL_STEP_SETUP  2   // start stepping onto the wall
#define EM25_TOWALL_STEP        3   // stepping onto the wall

#define EM25_PARTNER_TURN_LOOP  1   // Routine_2 of Em25_mv0b: walking

#define EM25_CRAWL_LOOP         1   // Routine_2 of Em25_Mv_wall10: crawling

#define EM25_WAIT_LOOP          1   // Routine_2 of Em25_Mv_wall200: waiting

#define EM25_AIM_CRAWL_SETUP    1   // Routine_2 of Em25_Mv_wall30: start a turn step
#define EM25_AIM_CRAWL          2   // turning
#define EM25_AIM_PAUSE          3   // pause

#define EM25_CLIMB_TURN_SETUP   1   // Routine_2 of Em25_Mv_wall40: start turning
#define EM25_CLIMB_TURN         2   // turning head down
#define EM25_CLIMB_PAUSE        3   // pause
#define EM25_CLIMB_BLOCKED      4   // wait while ROOM_EF_05 is set
#define EM25_CLIMB_DOWN_SETUP   5   // start climbing down
#define EM25_CLIMB_DOWN         6   // climbing down

#define EM25_TOCEIL_WAIT        1   // Routine_2 of Em25_Mv_wall50: wait for the partner to move away
#define EM25_TOCEIL_MOVE        2   // moving onto the ceiling

#define EM25_WCHARGE_START      1   // Routine_2 of Em25_Mv_wall60: start motion
#define EM25_WCHARGE_RUN        2   // rushing
#define EM25_WCHARGE_STOP       3   // recovering

#define EM25_WSPIT_AIM          1   // Routine_2 of Em25_Mv_wall70: turn and spit
#define EM25_WSPIT_END          2   // rest of the motion

#define EM25_DM_PLAY            1   // Routine_2 of Em25_dm_nml00 and Em25_dm_ftl00: motion playing
#define EM25_DM_END             2   // motion done

#define EM25_FALL_AIR           1   // Routine_2 of the ceiling and wall falls: falling
#define EM25_FALL_LAND          2   // landed

#define EM25_DIE_PLAY           1   // Routine_2 of the floor deaths: motion playing

#define EM25_DEAD_STARTED       1   // Routine_2 of Em25_Dead: corpse set up

typedef struct EM25_FREE
{
    SHORT at_cnt;           // attack cooldown, frames
    SHORT Flip;             // heading offset for Add_speedXZ: 0 on the floor, 0x800 on the ceiling and walls
    SHORT sch_flg;          // while nonzero sc_timer counts; never written, so always 0
    SHORT sc_timer;         // counts while sch_flg is set; otherwise cleared
    UCHAR Foot_flg;         // bit n set = leg n broken off
    UCHAR Foot_cnt;         // legs still attached, 8 at start; a leg breaks only while this is 3 or more
    UCHAR Place;            // 0 floor, 1 ceiling, 2 and 3 wall; index into Em25_move_tbl
    UCHAR Jump_flg;         // 1 during the fall after heavy damage or death; not read
    UCHAR Die_weak;         // set after a first death (Life reset to 1); the next death takes the weak path
    UCHAR Kage_routine;     // shadow state, see Em25_kage_move
    SHORT Sc_dir;           // wall-side angle: set by Ck_lock_wall, advanced by Em25_wall_rot; target heading of Em25_mv0a
    SCA_DATA* pWall;        // wall collision data the enemy is locked against
    LONG Down_point;        // Pos_y at which the wall climb in Em25_Mv_wall40 stops
    UCHAR Wall_pos;         // wall side 0..3 (Cdir_y = Wall_pos * 0x400)
    UCHAR Em_next;          // Routine_1 to switch to when Em25_Mv_wall10 ends
    UCHAR Nowall_cnt;       // countdown, 150 after reaching the ceiling; no wall search while nonzero
    UCHAR Rno1_bak;         // saved Routine_1
    UCHAR Rno2_bak;         // saved Routine_2
    UCHAR Rno3_bak;         // saved Routine_3
    UCHAR Cont_flg;         // 1 during a wall move; damage handlers then resume the Rno*_bak routine
    UCHAR Target_pl;        // 0 = target G.Player, nonzero = sub-player
    UCHAR Foot_se;          // index into foot_se_tbl, cycles 0-2
    UCHAR No_redie;         // set by the H2SO4 death; skips the Life 1 / Die_weak reset
    SCHAR Hitline;          // last contact: negative = water, positive = ground (Ck_land)
    UCHAR Spark_cnt;        // frames of spark effect left
    UCHAR Dmg_type;         // Routine_1 when the damage or death started (compared with ITEM_*)
    UCHAR No_fire;          // frames before Em25_dm_fire2 may spray blood again
    UCHAR Water_rno;        // Em25_float_move step: 0 off, 1 start, 2 sink and rise, 3 bob
    UCHAR Water_flt;        // body floats on the water; EM_MAIN keeps it at the surface while stopped
    ENEMY_WORK* pPartner;   // another Em25 found in the room at init, or 0
    SHORT Float_ofs;        // vertical offset from Water + 70 while sinking and rising
} EM25_FREE;

#define EF_OF(pE)   ((EM25_FREE*)&(pE)->Free[1])   // EM25_FREE view of pE->Free[1]
#define EF          EF_OF(pEm)

#define TYPE_25_FLOOR         0   // Type & EM_TYPE_RTN_MASK: floor
#define TYPE_25_TENJO         2   // ceiling; no room spawns it
#define TYPE_25_TENJO_NO_FALL 3   // ceiling with TYPE_25_NO_FALL, the ceiling spider rooms spawn
#define TYPE_25_WALL0         4   // wall, Wall_pos 0 (first of 4-11); no room spawns it
#define TYPE_25_WALL0_NO_FALL 5   // wall, Wall_pos 0, with TYPE_25_NO_FALL; no room spawns it
#define TYPE_25_WALL1         6   // wall, Wall_pos 1; no room spawns it
#define TYPE_25_WALL1_NO_FALL 7   // wall, Wall_pos 1, with TYPE_25_NO_FALL; no room spawns it
#define TYPE_25_WALL2         8   // wall, Wall_pos 2; no room spawns it
#define TYPE_25_WALL2_NO_FALL 9   // wall, Wall_pos 2, with TYPE_25_NO_FALL; ROOM3020
#define TYPE_25_WALL3         10  // wall, Wall_pos 3; no room spawns it
#define TYPE_25_WALL3_NO_FALL 11  // wall, Wall_pos 3, with TYPE_25_NO_FALL; ROOM4050 and ROOMD050

#define TYPE_25_NO_FALL    (1 << 0)  // Type: heavy damage on a wall or ceiling spawns children without the fall; every such spider in the rooms has it
#define TYPE_25_WALL_SHIFT 1         // two wall codes per Wall_pos
#define TYPE_25_DOWN_MASK  0xF0      // Type bits 4-7: Down_point of a wall spider in 1800 steps, 0 = -3960
#define TYPE_25_DOWN_SHIFT 4         // brings TYPE_25_DOWN_MASK down

#define EM25_BLOOD_ROW       0x7F       // Set_blood type: blood_id_tbl row
#define EM25_BLOOD_AT_WATER  (1 << 7)   // Set_blood type: world placement only, Y is moved to Water

#define EM25_POISON_TYPE     0x7F       // Set_poison Type: effect type byte, ESP_TYPE()
#define EM25_POISON_WORLD    (1 << 7)   // Set_poison Type: spawn at a world position, not on the part matrix

#define EM25_SEQ_SPIT        0x00010000 // frame word: Em25_mv08sp spits
#define EM25_SEQ_FTL_END     0x00040000 // frame word: heavy floor death enters EM_R0_DEAD
#define EM25_SEQ_DIE_END     0x00080000 // frame word: normal floor death and ceiling/wall death falls enter EM_R0_DEAD
#define EM25_SEQ_FOOT_SE     0x00100000 // frame word: Set_foot_se plays a footstep SE

#ifdef OVL_28
#define EM_MAIN     Em225   // entry point name in the OVL_28 build
#else
#define EM_MAIN     Em125   // entry point name otherwise
#endif

/*
    per-frame entry: unless stopped, ticks the counters, runs Em25_routine_0[Routine_0], then
    updates nFloor, collision, shadow and sparks. while stopped with Water_flt set, puts Pos_y
    at the smaller of Water_ck() + 70 and Ground

    pEm       enemy work
 */
VOID EM_MAIN(ENEMY_WORK* pEm);

/*
    EM_R0_INIT: sets random life, hit counters, work area, neck, shadow, hitbox and partner
    (another enemy 0x25), and Place and orientation from Type & EM_TYPE_RTN_MASK

    pEm       enemy work
    Kan       joint table, pEm->pKan_t_ptr
    Seq       sequence table, pEm->pSeq_t_ptr
 */
static VOID Em25_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    EM_R0_MOVE: picks the target, runs the move for Place, sets the gun hit zones, ticks the
    cooldowns and, while sch_flg is clear, saves Routine_1..3 in Rno*_bak

    pEm       enemy work
    Kan       joint table, pEm->pKan_t_ptr
    Seq       sequence table, pEm->pSeq_t_ptr
 */
static VOID Em25_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    floor move: runs Em25_floor_tbl[Routine_1]

    pEm       enemy work
    Kan       joint table, pEm->pKan_t_ptr
    Seq       sequence table, pEm->pSeq_t_ptr
 */
static VOID Em25_Move_floor(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    idle: plays motion 0 for a random time, then starts mv01 or mv04 (EM25_R1_WALK_FAST or EM25_R1_TURN_RANDOM)

    pEm       enemy work
    Kan       joint table, pEm->pKan_t_ptr
    Seq       sequence table, pEm->pSeq_t_ptr
 */
static VOID Em25_mv_taiki(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    floor idle: runs Em25_mv_taiki, then from the target's distance and angle, ROOM_PF_STATE_A
    and chance may start a turn (mv05), leap (mv09), charge (mv07) or spit (mv08)

    pEm       enemy work
    Kan       joint table, pEm->pKan_t_ptr
    Seq       sequence table, pEm->pSeq_t_ptr
 */
static VOID Em25_mv000(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    walk using the Em25_mv01_tbl row of Routine_1, steering toward the target at the Em25_foot_set
    speed plus the row's bonus; ends when a random timer runs out or, on the floor, the target
    is within 1500

    pEm       enemy work
    Kan       joint table, pEm->pKan_t_ptr
    Seq       sequence table, pEm->pSeq_t_ptr
 */
static VOID Em25_mv01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    turns in place in a random direction (reversed off the floor) for a random time

    pEm       enemy work
    Kan       joint table, pEm->pKan_t_ptr
    Seq       sequence table, pEm->pSeq_t_ptr
 */
static VOID Em25_mv04(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    turns toward the target, motion and step chosen by Routine_1 (EM25_R1_TURN_FAST or EM25_R1_TURN_SLOW), until within one step
    or Timer1 runs out

    pEm       enemy work
    Kan       joint table, pEm->pKan_t_ptr
    Seq       sequence table, pEm->pSeq_t_ptr
 */
static VOID Em25_mv05(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    floor charge: steps forward, turns toward the target, then rushes it until timeout, contact,
    losing the 0x200 aim or a melee hit; recovers and sets at_cnt

    pEm       enemy work
    Kan       joint table, pEm->pKan_t_ptr
    Seq       sequence table, pEm->pSeq_t_ptr
 */
static VOID Em25_mv07(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    poison spit: calls Set_poison when motion 11 starts and returns to idle when it ends.
    the EM25_SPIT_SP case (Em25_mv08sp) is never entered from here

    pEm       enemy work
    Kan       joint table, pEm->pKan_t_ptr
    Seq       sequence table, pEm->pSeq_t_ptr
 */
static VOID Em25_mv08(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    spit stepped by Routine_3: plays motion 10 and spits at sequence flag
    EM25_SEQ_SPIT (aimed by Get_wallshot on the walls)

    pEm       enemy work
    Kan       joint table, pEm->pKan_t_ptr
    Seq       sequence table, pEm->pSeq_t_ptr
    returns   1 once Routine_3 reaches EM25_SPITSP_DONE, else 0
 */
static LONG Em25_mv08sp(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    leap: sets Spd along a random heading about a quarter turn (0x380 + Rnd(), plus 0x800 half
    the time) from the direction to the target; then steers toward the target and moves along
    Cdir_y + Flip + that heading

    pEm       enemy work
    Kan       joint table, pEm->pKan_t_ptr
    Seq       sequence table, pEm->pSeq_t_ptr
 */
static VOID Em25_mv09(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    ceiling move: runs Em25_ceiling_tbl[Routine_1]

    pEm       enemy work
    Kan       joint table, pEm->pKan_t_ptr
    Seq       sequence table, pEm->pSeq_t_ptr
 */
static VOID Em25_Move_ceiling(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    ceiling idle: like Em25_mv000 without the far-off-angle turn; may also start a walk

    pEm       enemy work
    Kan       joint table, pEm->pKan_t_ptr
    Seq       sequence table, pEm->pSeq_t_ptr
 */
static VOID Em25_mv001(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    ceiling walk: Em25_mv01 plus collision checks. on an SCA_EM_WALL hit nothing more happens.
    on an SCA_EM hit: turns toward a wall partner within 2500 (mv0b); else, with Nowall_cnt
    and ROOM_EF_05 both clear, starts the move to a wall (mv0a) only if one qualifies
    (Wall_pos is overwritten by the search even when none does); else turns (mv04)

    pEm       enemy work
    Kan       joint table, pEm->pKan_t_ptr
    Seq       sequence table, pEm->pSeq_t_ptr
 */
static VOID Em25_mv011(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    ceiling charge: like Em25_mv07 but spits on the first rush frame and every 12 after, has
    no melee check and sets at_cnt to 60 instead of 15

    pEm       enemy work
    Kan       joint table, pEm->pKan_t_ptr
    Seq       sequence table, pEm->pSeq_t_ptr
 */
static VOID Em25_mv071(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    ceiling to wall: turns to Sc_dir, plays motion 14, then moves onto the wall (Place 2)

    pEm       enemy work
    Kan       joint table, pEm->pKan_t_ptr
    Seq       sequence table, pEm->pSeq_t_ptr
 */
static VOID Em25_mv0a(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    walks for 60 frames, turning toward pPartner by the step chosen at the start; stops moving
    on scenery contact

    pEm       enemy work
    Kan       joint table, pEm->pKan_t_ptr
    Seq       sequence table, pEm->pSeq_t_ptr
 */
static VOID Em25_mv0b(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Place 2: runs move_wall_tbl[Routine_1]

    pEm       enemy work
    Kan       joint table, pEm->pKan_t_ptr
    Seq       sequence table, pEm->pSeq_t_ptr
 */
static VOID Em25_Move_walldown(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    wall setup: orients Cdir by Wall_pos, sets the wall hitbox, clears Sc_dir, hides the shadow
    and starts motion 0

    pEm       enemy work
    Kan       joint table, pEm->pKan_t_ptr
    Seq       sequence table, pEm->pSeq_t_ptr
 */
static VOID Em25_wall_init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    wall start after the ceiling move: runs Em25_wall_init; if the target is over 3500 lower
    and the crawl time is not 0, crawls first (EM25_WALL_CRAWL, then
    EM25_WALL_WAIT), else waits (EM25_WALL_WAIT)

    pEm       enemy work
    Kan       joint table, pEm->pKan_t_ptr
    Seq       sequence table, pEm->pSeq_t_ptr
 */
static VOID Em25_Mv_wall000(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    crawls along the wall for Timer0 frames, then sets Routine_1 = Em_next

    pEm       enemy work
    Kan       joint table, pEm->pKan_t_ptr
    Seq       sequence table, pEm->pSeq_t_ptr
 */
static VOID Em25_Mv_wall10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    waits Timer0 frames, then sometimes spits (wall70) when within 3000, else turns (wall30)

    pEm       enemy work
    Kan       joint table, pEm->pKan_t_ptr
    Seq       sequence table, pEm->pSeq_t_ptr
 */
static VOID Em25_Mv_wall200(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    turns on the wall toward the target's side in bursts with pauses; charges (wall60) when
    Sc_dir reaches the +/-0x400 goal, or spits (wall70) if already aligned at the start

    pEm       enemy work
    Kan       joint table, pEm->pKan_t_ptr
    Seq       sequence table, pEm->pSeq_t_ptr
 */
static VOID Em25_Mv_wall30(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    turns on the wall to Sc_dir 0x800, waits while ROOM_EF_05 is set, then sets it, climbs to
    Down_point and goes to wall50. with Em_next 0 the turn step is random and pauses are
    interleaved; a pause starting on the frame the turn completes replaces the wait or climb

    pEm       enemy work
    Kan       joint table, pEm->pKan_t_ptr
    Seq       sequence table, pEm->pSeq_t_ptr
 */
static VOID Em25_Mv_wall40(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    waits while a partner on the ceiling is within 2500, then crawls from the wall onto the
    ceiling (Place 1)

    pEm       enemy work
    Kan       joint table, pEm->pKan_t_ptr
    Seq       sequence table, pEm->pSeq_t_ptr
 */
static VOID Em25_Mv_wall50(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    charges along the wall until an edge, contact or melee hit, then goes to wall40

    pEm       enemy work
    Kan       joint table, pEm->pKan_t_ptr
    Seq       sequence table, pEm->pSeq_t_ptr
 */
static VOID Em25_Mv_wall60(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    turns toward the target for up to 16 frames, spits along Get_wallshot, then goes to wall40.
    the EM25_SPIT_SP case (Em25_mv08sp) is never entered from here

    pEm       enemy work
    Kan       joint table, pEm->pKan_t_ptr
    Seq       sequence table, pEm->pSeq_t_ptr
 */
static VOID Em25_Mv_wall70(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    wall spit heading: Wall_pos * 0x400 plus 3/4 of Sc_dir (negated for Wall_pos 0)

    pEm       enemy work
    returns   heading 0..0xFFF
 */
static SHORT Get_wallshot(ENEMY_WORK* pEm);

/*
    Place 3: runs move_wallset_tbl[Routine_1]

    pEm       enemy work
    Kan       joint table, pEm->pKan_t_ptr
    Seq       sequence table, pEm->pSeq_t_ptr
 */
static VOID Em25_Move_wallset(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    first move of a wall placement: Em25_wall_init, then EM25_WALL_WAIT (Em25_Mv_wall201)

    pEm       enemy work
    Kan       joint table, pEm->pKan_t_ptr
    Seq       sequence table, pEm->pSeq_t_ptr
 */
static VOID Em25_Mv_wall001(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    waits until the target is within 7200 or near the wall's face coordinate, then spits
    (within 3000) or turns

    pEm       enemy work
    Kan       joint table, pEm->pKan_t_ptr
    Seq       sequence table, pEm->pSeq_t_ptr
 */
static VOID Em25_Mv_wall201(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    EM_R0_DAMAGE: saves Routine_1 as Dmg_type on the first frame, caches the water height and
    runs Em25_dm[Routine_1 - 1]

    pEm       enemy work
    Kan       joint table, pEm->pKan_t_ptr
    Seq       sequence table, pEm->pSeq_t_ptr
 */
static VOID Em25_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    light damage: runs dmg_nml_tbl[Place]

    pEm       enemy work
    Kan       joint table, pEm->pKan_t_ptr
    Seq       sequence table, pEm->pSeq_t_ptr
 */
static VOID Em25_dm_nml(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    stagger: blood (unless Dmg_type is ITEM_01), plays motion 1, then leaps (mv09) or picks a
    move from next_rtn_tbl

    pEm       enemy work
    Kan       joint table, pEm->pKan_t_ptr
    Seq       sequence table, pEm->pSeq_t_ptr
 */
static VOID Em25_dm_nml00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    light damage on the ceiling: with Cont_flg set resumes the saved move, else as
    Em25_dm_nml00

    pEm       enemy work
    Kan       joint table, pEm->pKan_t_ptr
    Seq       sequence table, pEm->pSeq_t_ptr
 */
static VOID Em25_dm_nml10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    light damage on a wall: blood (unless Dmg_type is ITEM_01), then with Cont_flg set resumes
    the saved move, else sets Em_next 1 and goes to wall40

    pEm       enemy work
    Kan       joint table, pEm->pKan_t_ptr
    Seq       sequence table, pEm->pSeq_t_ptr
 */
static VOID Em25_dm_nml20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    heavy damage: runs dmg_ftl_tbl[Place]

    pEm       enemy work
    Kan       joint table, pEm->pKan_t_ptr
    Seq       sequence table, pEm->pSeq_t_ptr
 */
static VOID Em25_dm_ftl(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    heavy damage on the floor: Foot_break_set, plays motion 1, then leaps (mv09)

    pEm       enemy work
    Kan       joint table, pEm->pKan_t_ptr
    Seq       sequence table, pEm->pSeq_t_ptr
 */
static VOID Em25_dm_ftl00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    heavy damage on the ceiling: with Cont_flg set breaks a leg and resumes the saved move;
    else falls (dm_ftl11_tbl) or, with TYPE_25_NO_FALL set, runs Em25_dm_ftl12

    pEm       enemy work
    Kan       joint table, pEm->pKan_t_ptr
    Seq       sequence table, pEm->pSeq_t_ptr
 */
static VOID Em25_dm_ftl10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    starts the ceiling fall: downward speed, hit zones off, invulnerable, breaks a leg and
    spawns 1 or 2 children

    pEm       enemy work
    Kan       joint table, pEm->pKan_t_ptr
    Seq       sequence table, pEm->pSeq_t_ptr
 */
static VOID Em25_dm_ftl110(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    falls while rolling 0x800 about z; at Ground restores the hit zones, plays the landing
    sound and, once the roll is done, starts motion 9

    pEm       enemy work
    Kan       joint table, pEm->pKan_t_ptr
    Seq       sequence table, pEm->pSeq_t_ptr
 */
static VOID Em25_dm_ftl111(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    when the landing motion ends, returns to the floor (Place 0, EM_R0_MOVE) and ends the
    invulnerability

    pEm       enemy work
    Kan       joint table, pEm->pKan_t_ptr
    Seq       sequence table, pEm->pSeq_t_ptr
 */
static VOID Em25_dm_ftl112(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    ceiling heavy damage with TYPE_25_NO_FALL set: spawns 1 or 2 children on the first frame, then
    runs Em25_dm_ftl00

    pEm       enemy work
    Kan       joint table, pEm->pKan_t_ptr
    Seq       sequence table, pEm->pSeq_t_ptr
 */
static VOID Em25_dm_ftl12(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    heavy damage on a wall: with Cont_flg set breaks a leg and resumes the saved move; else
    falls (dm_ftl21_tbl) or, with TYPE_25_NO_FALL set, breaks a leg, spawns children and goes to
    wall40 with Em_next 1

    pEm       enemy work
    Kan       joint table, pEm->pKan_t_ptr
    Seq       sequence table, pEm->pSeq_t_ptr
 */
static VOID Em25_dm_ftl20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    starts the wall fall: Em25_dm_ftl110, then sets the along-body speed and the rotation
    offsets for Em25_dm_ftl211

    pEm       enemy work
    Kan       joint table, pEm->pKan_t_ptr
    Seq       sequence table, pEm->pSeq_t_ptr
 */
static VOID Em25_dm_ftl210(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    accelerates along the wall until 400 above Ground, then lands upright, starts motion 9 and
    moves on to Em25_dm_ftl112

    pEm       enemy work
    Kan       joint table, pEm->pKan_t_ptr
    Seq       sequence table, pEm->pSeq_t_ptr
 */
static VOID Em25_dm_ftl211(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    on the first frame sprays blood and, when a D_life counter is negative, breaks a leg and
    resets the counters; then Em25_dm_nml

    pEm       enemy work
    Kan       joint table, pEm->pKan_t_ptr
    Seq       sequence table, pEm->pSeq_t_ptr
 */
static VOID Em25_dm_combo(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    sets Routine_1 to ITEM_07, runs Em25_dm_ftl, then sprays blood from up to 2 - Damage_no / 3
    random visible parts

    pEm       enemy work
    Kan       joint table, pEm->pKan_t_ptr
    Seq       sequence table, pEm->pSeq_t_ptr
 */
static VOID Em25_dm_gnml(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    sprays blood from up to 5 random visible parts, then handles it as light damage
    (Routine_1 set to ITEM_02)

    pEm       enemy work
    Kan       joint table, pEm->pKan_t_ptr
    Seq       sequence table, pEm->pSeq_t_ptr
 */
static VOID Em25_dm_fire(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    marks a random leg broken (while Foot_cnt >= 3) and sets up its outer part's effect fields,
    tints the leg's first part, sprays blood, then handles it as light damage

    pEm       enemy work
    Kan       joint table, pEm->pKan_t_ptr
    Seq       sequence table, pEm->pSeq_t_ptr
 */
static VOID Em25_dm_H2SO4(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    starts the spark effect for 20 frames, then handles it as heavy damage (Routine_1 set to
    ITEM_07)

    pEm       enemy work
    Kan       joint table, pEm->pKan_t_ptr
    Seq       sequence table, pEm->pSeq_t_ptr
 */
static VOID Em25_dm_spark(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    sprays blood at most once per 30 frames, then resumes the saved move

    pEm       enemy work
    Kan       joint table, pEm->pKan_t_ptr
    Seq       sequence table, pEm->pSeq_t_ptr
 */
static VOID Em25_dm_fire2(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    EM_R0_DIE: saves Dmg_type, caches the water height, runs em25_die_tbl[Routine_1 - 1],
    floats the body and sets the enemy-dead flag

    pEm       enemy work
    Kan       joint table, pEm->pKan_t_ptr
    Seq       sequence table, pEm->pSeq_t_ptr
 */
static VOID Em25_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    normal death: runs die_nml_tbl[Place], or Em25_Die_nml30 if Die_weak

    pEm       enemy work
    Kan       joint table, pEm->pKan_t_ptr
    Seq       sequence table, pEm->pSeq_t_ptr
 */
static VOID Em25_Die_nml(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    floor death: plays motion 12; at sequence flag EM25_SEQ_DIE_END starts floating if
    in water and enters EM_R0_DEAD, setting Life 1 and Die_weak unless No_redie

    pEm       enemy work
    Kan       joint table, pEm->pKan_t_ptr
    Seq       sequence table, pEm->pSeq_t_ptr
 */
static VOID Em25_Die_nml00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    ceiling death: runs die_nml10_tbl[Routine_2]

    pEm       enemy work
    Kan       joint table, pEm->pKan_t_ptr
    Seq       sequence table, pEm->pSeq_t_ptr
 */
static VOID Em25_Die_nml10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    starts the ceiling death fall: downward speed, Pos_y moved down 800, blood

    pEm       enemy work
    Kan       joint table, pEm->pKan_t_ptr
    Seq       sequence table, pEm->pSeq_t_ptr
 */
static VOID Em25_Die_nml100(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    falls under gravity until Ck_land hits water or ground, then switches to the floor, plays
    the landing sound and calls Em25_Die_nml1010

    pEm       enemy work
    Kan       joint table, pEm->pKan_t_ptr
    Seq       sequence table, pEm->pSeq_t_ptr
 */
static VOID Em25_Die_nml101(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    landing: releases ROOM_EF_05 if Cont_flg; unless Hitline is positive, spawns eight splashes
    around part 0 at water height and starts floating

    pEm       enemy work
 */
static VOID Em25_Die_nml1010(ENEMY_WORK* pEm);

/*
    last step of the ceiling and wall death falls, normal and heavy: at sequence flag
    EM25_SEQ_DIE_END enters EM_R0_DEAD, setting Life 1 and Die_weak unless No_redie

    pEm       enemy work
    Kan       joint table, pEm->pKan_t_ptr
    Seq       sequence table, pEm->pSeq_t_ptr
 */
static VOID Em25_Die_nml102(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    wall death: runs die_nml20_tbl[Routine_2]

    pEm       enemy work
    Kan       joint table, pEm->pKan_t_ptr
    Seq       sequence table, pEm->pSeq_t_ptr
 */
static VOID Em25_Die_nml20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    starts the wall death fall: along-body speed, rotation offsets, blood

    pEm       enemy work
    Kan       joint table, pEm->pKan_t_ptr
    Seq       sequence table, pEm->pSeq_t_ptr
 */
static VOID Em25_Die_nml200(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    accelerates along the wall until Ck_land (400 offset), then lands upright on Place 0, plays
    the landing sound and calls Em25_Die_nml1010

    pEm       enemy work
    Kan       joint table, pEm->pKan_t_ptr
    Seq       sequence table, pEm->pSeq_t_ptr
 */
static VOID Em25_Die_nml201(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    death of a Die_weak body: motion 13, 1-4 children, blood, then EM_R0_DEAD

    pEm       enemy work
    Kan       joint table, pEm->pKan_t_ptr
    Seq       sequence table, pEm->pSeq_t_ptr
 */
static VOID Em25_Die_nml30(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    heavy death: runs die_ftl_tbl[Place], or Em25_Die_ftl30 if Die_weak

    pEm       enemy work
    Kan       joint table, pEm->pKan_t_ptr
    Seq       sequence table, pEm->pSeq_t_ptr
 */
static VOID Em25_Die_ftl(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    heavy floor death: breaks off part 19 and spawns 6-9 children; at sequence flag
    EM25_SEQ_FTL_END starts floating if in water and enters EM_R0_DEAD

    pEm       enemy work
    Kan       joint table, pEm->pKan_t_ptr
    Seq       sequence table, pEm->pSeq_t_ptr
 */
static VOID Em25_Die_ftl00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    heavy ceiling death: on the first frame breaks off part 19 and spawns children, then runs
    Em25_Die_nml10

    pEm       enemy work
    Kan       joint table, pEm->pKan_t_ptr
    Seq       sequence table, pEm->pSeq_t_ptr
 */
static VOID Em25_Die_ftl10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    heavy wall death: runs die_ftl20_tbl[Routine_2]

    pEm       enemy work
    Kan       joint table, pEm->pKan_t_ptr
    Seq       sequence table, pEm->pSeq_t_ptr
 */
static VOID Em25_Die_ftl20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    starts the heavy wall death fall, breaking off part 19 and spawning children

    pEm       enemy work
    Kan       joint table, pEm->pKan_t_ptr
    Seq       sequence table, pEm->pSeq_t_ptr
 */
static VOID Em25_Die_ftl200(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    heavy death of a Die_weak body: motion 13, 6-9 children, breaks off part 19, then
    EM_R0_DEAD

    pEm       enemy work
    Kan       joint table, pEm->pKan_t_ptr
    Seq       sequence table, pEm->pSeq_t_ptr
 */
static VOID Em25_Die_ftl30(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    disables neck rotation, sets part 19 up to break off and sprays blood from it

    pEm       enemy work
 */
static VOID Die_break_set(ENEMY_WORK* pEm);

/*
    on a first death's first frame sprays blood from the body and random parts, then runs
    Em25_Die_ftl

    pEm       enemy work
    Kan       joint table, pEm->pKan_t_ptr
    Seq       sequence table, pEm->pSeq_t_ptr
 */
static VOID Em25_Die_gnml(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    on a first death's first frame sprays blood and darkens the model, then runs Em25_Die_nml

    pEm       enemy work
    Kan       joint table, pEm->pKan_t_ptr
    Seq       sequence table, pEm->pSeq_t_ptr
 */
static VOID Em25_Die_fire(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    on a first death's first frame sets effect fields on part 19, recolors the model, sprays
    blood and sets No_redie; then Em25_Die_nml

    pEm       enemy work
    Kan       joint table, pEm->pKan_t_ptr
    Seq       sequence table, pEm->pSeq_t_ptr
 */
static VOID Em25_Die_H2SO4(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    on a first death recolors the model and starts sparks; sets Routine_1 to ITEM_02 and runs
    Em25_Die_nml

    pEm       enemy work
    Kan       joint table, pEm->pKan_t_ptr
    Seq       sequence table, pEm->pSeq_t_ptr
 */
static VOID Em25_Die_spark(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    EM_R0_SCENARIO: empty

    pEm       not used
    Kan       not used
    Seq       not used
 */
static VOID Em25_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    EM_R0_DEAD: when the current motion ends, restarts motion 13 after a random delay,
    repeatedly; on the first frame starts the shadow's death states (Kage_routine 2). floats
    the body if it landed in water and sets its hit-zone bits

    pEm       enemy work
    Kan       joint table, pEm->pKan_t_ptr
    Seq       sequence table, pEm->pSeq_t_ptr
 */
static VOID Em25_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    shadow state by Kage_routine: 0 shown unless over water, 1 hidden, 2-4 once dead and off
    water, recolored and widened for 90 frames

    pEm       enemy work
 */
static VOID Em25_kage_move(ENEMY_WORK* pEm);

/*
    while Water_rno is set: sinks the body below the water line, lets it rise to the surface,
    then bobs it. without water, puts it on the ground and clears Water_flt

    pEm       enemy work
 */
static VOID Em25_float_move(ENEMY_WORK* pEm);

/*
    sets Spd_x from the planar distance between foot part Flg * 8 + 4 in the current pose and at
    its last world position; 0 if Foot_flg bit Flg * 4 is set

    pEm       enemy work
    Flg       foot selector, 0 or 1
 */
static VOID Em25_foot_set(ENEMY_WORK* pEm, UCHAR Flg);

/*
    turn step toward the target, or off the floor toward the target's point mirrored through the
    enemy; does not change Cdir_y

    pEm       enemy work
    rr        turn step size
    returns   0 or +/-rr
 */
static SHORT Em25_goto00(ENEMY_WORK* pEm, SHORT rr);

/*
    searches the current collision hits for a wall on the faced side whose Floor value is at
    least -Pos_y / 1800; overwrites pWall and Sc_dir for each hit tried

    pEm       enemy work
    returns   found wall side + 1, or 0
 */
static ULONG Ck_lock_wall(ENEMY_WORK* pEm);

/*
    turns by rot in the wall plane (Cdir_y, or Cdir_x on even Wall_pos) and adds the same
    amount to Sc_dir. for Wall_pos 0, rot is negated for both

    pEm       enemy work
    rot       turn amount
 */
static VOID Em25_wall_rot(ENEMY_WORK* pEm, SHORT rot);

/*
    adds Spd_x/y/z, rotated by Cdir plus the given angle offsets, to Pos_x/y/z

    pEm       enemy work
    rx        angle offset added to Cdir_x
    ry        angle offset added to Cdir_y
    rz        angle offset added to Cdir_z
 */
static VOID Em25_add_speed(ENEMY_WORK* pEm, LONG rx, LONG ry, LONG rz);

/*
    checks whether the enemy is near the end of pWall that Scdir leads to

    pEm       enemy work
    Scdir     +/-0x400, turn direction along the wall
    returns   nonzero if within 2500 of that end
 */
static LONG Ck_wall_edge(ENEMY_WORK* pEm, SHORT Scdir);

/*
    checks whether the target's Z (odd dir) or X (even dir) is within 3000 of
    Sca_get_pos(dir, pSc)

    pEm       enemy work
    pSc       wall collision data
    dir       wall side 0..3
    returns   1 if near, else 0
 */
static LONG Ck_near_wall(ENEMY_WORK* pEm, SCA_DATA* pSc, SHORT dir);

/*
    checks for a collision hit of radius r on a wall other than pWall whose Floor value is at
    least -Pos_y / 1800

    pEm       enemy work
    r         collision radius
    returns   1 if found, else 0
 */
static LONG Ck_wall_other(ENEMY_WORK* pEm, SHORT r);

/*
    turn step toward the target as seen from heading Wall_pos * 0x400

    pEm       enemy work
    rot       turn step size
    returns   0 or +/-rot
 */
static SHORT Ck_wall_to_pl(ENEMY_WORK* pEm, SHORT rot);

/*
    spawns the blood_id_tbl[type & EM25_BLOOD_ROW] effect on part `parts`, attached to it or at a
    Place-dependent offset (at water height if type has EM25_BLOOD_AT_WATER). the effect direction
    is computed from the enemy's position to itself, so it never varies

    pEm       enemy work
    parts     part index
    type      EM25_BLOOD_ROW row, EM25_BLOOD_AT_WATER flag
 */
static VOID Set_blood(ENEMY_WORK* pEm, UCHAR parts, UCHAR type);

/*
    spawns a poison effect (id 0x1D) aimed along Dir: attached to part 0, or with
    EM25_POISON_WORLD placed in the world at an offset rotated by Cdir

    pEm       enemy work
    Type      EM25_POISON_TYPE effect type byte, EM25_POISON_WORLD flag
    Dir       effect direction
 */
static VOID Set_poison(ENEMY_WORK* pEm, ULONG Type, SHORT Dir);

/*
    if player pl is within R and not invulnerable, calls its life-down function with 20, starts
    its damage or death routine

    pEm       enemy work
    pl        0 = player, else sub-player
    R         attack distance
    returns   1 if it hit, else 0
 */
static ULONG atck_ck_main(ENEMY_WORK* pEm, ULONG pl, LONG R);

/*
    melee check on the player, then on the sub-player if present, within height H. plays a hit
    sound (and vibration for the player) on the first hit

    pEm       enemy work
    R         attack distance
    H         maximum height difference
    returns   1 on a hit, else 0
 */
static ULONG Em25_atck_ck(ENEMY_WORK* pEm, LONG R, LONG H);

/*
    breaks off a random leg. if that leg is gone or Foot_cnt < 3, sprays blood from part 19
    instead; does nothing for Dmg_type ITEM_14

    pEm       enemy work
    returns   0 if a leg broke off, else 1
 */
static LONG Foot_break_set(ENEMY_WORK* pEm);

/*
    spawns up to cnt enemies of id 0x26 here and runs each once, keeping under 18 of them.
    does nothing for Dmg_type ITEM_14, and usually nothing in EX Battle

    pEm       enemy work
    type      Type of the children; TYPE_26_WATER is also set when in water
    cnt       number to spawn
 */
static VOID Em25_Set_child(ENEMY_WORK* pEm, USHORT type, UCHAR cnt);

/*
    puts player pl into damage routine dir + 2 and makes it invulnerable

    pl        0 = player, else sub-player
    dir       hit direction from Cdir_ck
 */
static VOID Em25_Pl_to_dmg(ULONG pl, UCHAR dir);

/*
    puts player pl into its death routine

    pl        0 = player, else sub-player
 */
static VOID Em25_Pl_to_die(ULONG pl);

/*
    sets Target_pl and returns the target: the sub-player if present, closer than the player and
    ranked 1 in L_spl bits 30-31, else the player

    pEm       enemy work
    returns   target work
 */
static ENEMY_WORK* Get_target_pl(ENEMY_WORK* pEm);

/*
    at sequence flag EM25_SEQ_FOOT_SE plays the next foot_se_tbl sound, or sound 10 if Water
    is nonzero

    pEm       enemy work
 */
static VOID Set_foot_se(ENEMY_WORK* pEm);

/*
    sets the poly color of parts 0-19

    pEm       enemy work
    Rgb       poly color
 */
static VOID Chg_modelcol(ENEMY_WORK* pEm, ULONG Rgb);

/*
    tests Pos_y + Fe against the water surface when it is above Ground, else against Ground.
    on contact snaps Pos_y (plus Fw or Fg) and sets Hitline

    pEm       enemy work
    Fe        offset added to Pos_y for the test
    Fg        offset added to Ground when snapping
    Fw        offset added to Water when snapping
    returns   -1 water contact, 1 ground contact, 0 none
 */
static LONG Ck_land(ENEMY_WORK* pEm, LONG Fe, LONG Fg, LONG Fw);

/*
    counts Spark_cnt down; on every other frame spawns spark effects on up to 3 random
    biripos_tbl parts

    pEm       enemy work
 */
static VOID Em25_spark_move(ENEMY_WORK* pEm);

/*
    sets the Be_flg gun hit-zone bits from Place and, on walls, the height difference to the
    player

    pEm       enemy work
 */
static VOID Set_gunrange(ENEMY_WORK* pEm);

#endif      // EM25_H
