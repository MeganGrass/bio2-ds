/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\EM36.H
 */

#ifndef EM36_H
#define EM36_H

#include "TYPES.H"

#include "EM_SUB.H"
#include "JOINT.H"

#define EM36_ETC_DM_TIMER       0x01    // EM36_FREE.Etc_flg: Dm_cnt is decaying (one step per 16 frames)
#define EM36_ETC_ROUTINE_BUSY   0x02    // a move or stagger is running; a hit resumes the move instead of staggering
#define EM36_ETC_DYING          0x04    // fatal hit taken while busy; death starts once ROUTINE_BUSY clears
#define EM36_ETC_CORE_FIXED     0x08    // death sequence: eyes stop picking random scroll targets

// entry names that differ between the two overlays built from EM36.C
#ifdef OVL_37
#define EM_MAIN     Em236
#define EM_PLDM     Pldamege_Em236
#define EM_PLDIE    Pldie_Em236
#else
#define EM_MAIN     Em136
#define EM_PLDM     Pldamege_Em136
#define EM_PLDIE    Pldie_Em136
#endif

/*
    per-frame update of the body, skipped while STOP_EM is set: damage timers,
    current routine, eye scroll, quake, pending-death effects, mouth, neck
    turn toward the player and hit boxes

    pEm       enemy work
 */
VOID EM_MAIN(ENEMY_WORK* pEm);

/*
    pTafter_func hook: updates the vertex-blend groups (G5a_Jh_move)

    pEm       enemy work
 */
static VOID Em36_after(ENEMY_WORK* pEm);

/*
    spawns the body: life (600, 400 in easy mode), work variables, eyes, hit boxes,
    player damage/death handlers, shadow, vertex-blend groups (only while
    G.pEnemy[3]->Pos_y is 0) and parts[2..6]; starts in move 02

    pEm       enemy work
    Kan       joint table
    Seq       sequence table
 */
static VOID Em36_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs the move handler selected by pEm->Type & 0x3F

    pEm       enemy work
    Kan       joint table, passed on
    Seq       sequence table, passed on
 */
static VOID Em36_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    starts the death routine once a pending death is no longer busy,
    otherwise runs the branch check and move handler of Routine_1

    pEm       enemy work
    Kan       joint table, passed on
    Seq       sequence table, passed on
 */
static VOID Em36_Move_type00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    branch check of move 00: when the body is past x 9000, an already dead
    player (Life <= 0, Damage_cnt 0) is within 6000 and ahead, and no death is
    pending, starts move 04 and mouth routine 4

    pEm       enemy work
 */
static VOID Em36_mv00_br(ENEMY_WORK* pEm);

/*
    idle: sends free tentacles (EM37) into their moves at intervals, then
    picks move 01 or 03 once none is active. when x < 8000 or the player is
    far, goes to move 01 at once if all four are free, else waits 10 frames
    without sending any

    pEm       enemy work
    Kan       joint table
    Seq       sequence table
 */
static VOID Em36_mv00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    branch check of move 01: empty

    pEm       enemy work
 */
static VOID Em36_mv01_br(ENEMY_WORK* pEm);

/*
    advance: restarts the tentacles in move 0b one at a time in random order
    while the body moves forward (x < 12000), then puts them in pairs into
    states 7 and 9; returns to move 00 on frame 85 of motion 2

    pEm       enemy work
    Kan       joint table
    Seq       sequence table
 */
static VOID Em36_mv01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    branch check of move 02: empty

    pEm       enemy work
 */
static VOID Em36_mv02_br(ENEMY_WORK* pEm);

/*
    opening sequence: waits for Sce_free0 bit 0, then drives the four
    tentacles through their moves while the body plays its motions; ends in
    move 01

    pEm       enemy work
    Kan       joint table
    Seq       sequence table
 */
static VOID Em36_mv02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    branch check of move 03: empty

    pEm       enemy work
 */
static VOID Em36_mv03_br(ENEMY_WORK* pEm);

/*
    retreat: slides toward -x (while x > 4000) with a speed that ramps up and
    down, sending free tentacles into their moves every 32 frames; returns
    to move 00 when the motion ends

    pEm       enemy work
    Kan       joint table
    Seq       sequence table
 */
static VOID Em36_mv03(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    branch check of move 04: empty

    pEm       enemy work
 */
static VOID Em36_mv04_br(ENEMY_WORK* pEm);

/*
    player-killing bite: puts the player into the enemy death routine, spawns
    effects on parts[4], and 150 frames after the first motion ends resets the
    mouth to routine 0 once its first morph weight is below 6000

    pEm       enemy work
    Kan       joint table
    Seq       sequence table
 */
static VOID Em36_mv04(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    branch check of move 05: empty, not in the branch table

    pEm       enemy work
 */
static VOID Em36_mv05_br(ENEMY_WORK* pEm);

/*
    move 05: empty, not in the move table

    pEm       enemy work
    Kan       unused
    Seq       unused
 */
static VOID Em36_mv05(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    branch check of move 06: empty, not in the branch table

    pEm       enemy work
 */
static VOID Em36_mv06_br(ENEMY_WORK* pEm);

/*
    move 06: empty, not in the move table

    pEm       enemy work
    Kan       unused
    Seq       unused
 */
static VOID Em36_mv06(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    branch check of move 07: empty, not in the branch table

    pEm       enemy work
 */
static VOID Em36_mv07_br(ENEMY_WORK* pEm);

/*
    move 07: empty, not in the move table

    pEm       enemy work
    Kan       unused
    Seq       unused
 */
static VOID Em36_mv07(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    branch check of move 08: empty, not in the branch table

    pEm       enemy work
 */
static VOID Em36_mv08_br(ENEMY_WORK* pEm);

/*
    move 08: empty, not in the move table

    pEm       enemy work
    Kan       unused
    Seq       unused
 */
static VOID Em36_mv08(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    branch check of move 09: empty, not in the branch table

    pEm       enemy work
 */
static VOID Em36_mv09_br(ENEMY_WORK* pEm);

/*
    move 09: empty, not in the move table

    pEm       enemy work
    Kan       unused
    Seq       unused
 */
static VOID Em36_mv09(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    hit effects for Routine_1 = ITEM_10: eight effects on parts[2] around the
    weapon hit point

    pEm       enemy work
 */
static VOID Em36_firedm(ENEMY_WORK* pEm);

/*
    hit effects for Routine_1 = ITEM_11: six effects on parts[2] around the
    weapon hit point

    pEm       enemy work
 */
static VOID Em36_ryudm(ENEMY_WORK* pEm);

/*
    hit effects for Routine_1 = ITEM_09 and ITEM_17: two effects on parts[2]
    at the weapon hit point

    pEm       enemy work
 */
static VOID Em36_bomdm(ENEMY_WORK* pEm);

/*
    hit effects for Routine_1 = ITEM_14: eight effects at jittered fixed
    offsets on parts[0] and parts[1]

    pEm       enemy work
 */
static VOID Em36_spdm(ENEMY_WORK* pEm);

/*
    damage routine; Routine_1 is the hit type (ITEM_nn). on the first frame
    spawns the hit effects and adds the hit's stagger points (Em36_Dm_cnt) to
    Dm_cnt. while busy, or below 15 points, the previous routine is restored
    and a restored move runs at once. otherwise, and on later frames, runs
    Em36_dm00 (stagger)

    pEm       enemy work
    Kan       joint table, passed on
    Seq       sequence table, passed on
 */
static VOID Em36_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    stagger: plays motion 8 with its movement, then returns to move 00

    pEm       enemy work
    Kan       joint table
    Seq       sequence table
 */
static VOID Em36_dm00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    death routine: runs Em36_die00

    pEm       enemy work
    Kan       joint table, passed on
    Seq       sequence table, passed on
 */
static VOID Em36_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    death sequence (Routine_2). 0: spawns hit effects and a 240-frame quake;
    while busy only marks the death pending (Life 0), otherwise sets Life -1,
    Sce_free0 bit 1 and mouth routine 5. 1: effects along Em36_die_pos_tbl.
    2: waits 251 frames (1 and 2 send free tentacles into move 0e). 3-4:
    darken parts 0 and 2, ramp the third morph weight past 0x1000, lower the
    body. 5: done

    pEm       enemy work
    Kan       joint table
    Seq       sequence table
 */
static VOID Em36_die00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs Em36_sce[Routine_1]; the table is empty

    pEm       enemy work
    Kan       joint table, passed on
    Seq       sequence table, passed on
 */
static VOID Em36_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    scenario routine 0: empty, not in any table

    pEm       enemy work
    Kan       unused
    Seq       unused
 */
static VOID Em36_sce00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    routine 7: does nothing

    pEm       enemy work
    Kan       unused
    Seq       unused
 */
static VOID Em36_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player damage handler, set in G.pPldamage_Em by Em36_Init; runs
    Pldamage_Em36_tbl[Routine_1] (one entry)

    pEm       enemy work
    Kan       joint table, passed on
    Seq       sequence table, passed on
 */
VOID EM_PLDM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player damage reaction: empty

    pEm       enemy work
    Kan       unused
    Seq       unused
 */
static VOID Em36_pldm00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player damage reaction 1: empty, not in any table

    pEm       enemy work
    Kan       unused
    Seq       unused
 */
static VOID Em36_pldm01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player death handler, set in G.pPldie_Em by Em36_Init; runs
    Pldie_Em36_tbl[Routine_1] (one entry)

    pEm       enemy work
    Kan       joint table, passed on
    Seq       sequence table, passed on
 */
VOID EM_PLDIE(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player's death animation: eases toward the base position while turning
    to Timer1, then plays out placed by the motion's null point

    pEm       the player's work, not the enemy's
    Kan       joint table
    Seq       sequence table
 */
static VOID Em36_pldie00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    sets up the two vertex-blend groups on parts[0]

    pEm       enemy work
    Mem_top   start of free work memory
    returns   next free address
 */
static ULONG G5a_Jh_init(ENEMY_WORK* pEm, ULONG Mem_top);

/*
    rebuilds the matrices of parts[0..3], blends the two vertex-blend groups
    and draws the result (Jh_sort)

    pEm       enemy work
 */
static VOID G5a_Jh_move(ENEMY_WORK* pEm);

/*
    mouth routine dispatch: runs Em37_K_tbl[Kuchi_r0], then applies the morph
    weights (SHORT [6], [8], [10], [12] of pSa_dat_head)

    pEm       enemy work
    pP_ptr    mouth part (parts[2])
 */
static VOID Em37_K(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    mouth routine 0, idle: swings weight [6] up and down, reversing past 8000
    and -548. starts routine 1 (bite) when the player is within 6000, ahead,
    undamaged, outside the cooldown and no death is pending; if that player is
    already dead and Life >= 0, starts move 04 and routine 4 instead

    pEm       enemy work
    pP_ptr    mouth part (parts[2])
 */
static VOID Em37_K_mv00(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    mouth routine 1, bite: draws back weight [6], then snaps out while the
    body lunges forward and attack box 1 extends and can hit the player; then
    shakes weight [12], releases it and returns to routine 0

    pEm       enemy work
    pP_ptr    mouth part (parts[2])
 */
static VOID Em37_K_mv01(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    mouth routine 2: damped oscillation of weight [8], then routine 0.
    nothing sets Kuchi_r0 to 2

    pEm       enemy work
    pP_ptr    mouth part (parts[2])
 */
static VOID Em37_K_mv02(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    mouth routine 3 (started by Em36_mv02): swings weight [6]; once the
    falling swing is in 1..2047, loops the Em37_K_mv03_tbl curve. states 3-5
    (a twitch) are never entered

    pEm       enemy work
    pP_ptr    mouth part (parts[2])
 */
static VOID Em37_K_mv03(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    mouth routine 4 (player killed): draws weight [6] back, then repeatedly
    snaps past 10000 and falls to a random level, with cries, effects and
    vibration

    pEm       enemy work
    pP_ptr    mouth part (parts[2])
 */
static VOID Em37_K_mv04(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    mouth routine 5 (death): draws weight [6] back, jitters it for 301 frames
    with shrinking effects on parts[4], opens past 12000 and closes below 0

    pEm       enemy work
    pP_ptr    mouth part (parts[2])
 */
static VOID Em37_K_mv05(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    writes R to the Routine_0..3 word of all four tentacles (G.pEnemy[3..6])

    R         routine word
 */
static VOID Em36_set_em37_all(ULONG R);

/*
    writes R to the Routine_0..3 word of one tentacle

    No        tentacle number 0-3 (G.pEnemy[No + 3])
    R         routine word
 */
static VOID Em36_set_em37_1set(ULONG No, ULONG R);

/*
    counts down Q_timer and requests quakes from it and from Spd_x (above 20
    small, above 120 large) with vibration; updates STAT_QUAKE_SMALL and
    STAT_QUAKE_LARGE

    pEm       enemy work
    returns   no value is returned although declared INT
 */
static INT Em36_mv_quake(ENEMY_WORK* pEm);

/*
    sets the scroll target of an eye

    No        eye 0 or 1
    D_x       vertical target (Tate_d)
    D_y       horizontal target (Yoko_d)
 */
static VOID Em36_core_set_dest(UCHAR No, SHORT D_x, SHORT D_y);

/*
    steps an eye toward its target with accelerating, damped, clamped motion
    and scrolls the UVs of its polygons by the change

    pEm       enemy work
    No        eye 0 or 1
 */
static VOID Em36_core_me_mv(ENEMY_WORK* pEm, UCHAR No);

/*
    effects for a pending death (EM36_ETC_ROUTINE_BUSY and EM36_ETC_DYING
    both set) sharing one random offset per frame: parts 0, 4 and 5 when
    Move_cnt & 7 is 0; part 6, then part 1 with the offset moved, when it is 4

    pEm       enemy work
 */
static VOID Em36_die_wait(ENEMY_WORK* pEm);

#endif      // EM36_H
