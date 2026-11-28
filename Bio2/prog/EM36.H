/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\EM36.H
 */
#ifndef EM36_H
#define EM36_H

#include "DEF\TYPES.H"
#include "MAIN.H"
#include "SPL.H"
#include "DEF\FLAG.H"

// EM36_FREE.Etc_flg bits (struct declared in EM_SUB.H)
#define EM36_ETC_DM_TIMER       0x01    // Dm_timer0/Dm_cnt damage-accumulation countdown is running
#define EM36_ETC_ROUTINE_BUSY   0x02    // set by Em36_mv01, Em36_mv03 and Em36_dm00: a hit does not restart Routine_2
#define EM36_ETC_DYING          0x04    // a fatal hit arrived while busy; death starts once ROUTINE_BUSY clears
#define EM36_ETC_CORE_FIXED     0x08    // set late in the death sequence; EM_MAIN stops picking random eye scroll targets

#ifdef OVL_37
#define EM_MAIN     Em236
#define EM_PLDM     Pldamege_Em236
#define EM_PLDIE    Pldie_Em236
#else
#define EM_MAIN     Em136
#define EM_PLDM     Pldamege_Em136
#define EM_PLDIE    Pldie_Em136
#endif

// calls go through a cast that makes the result SHORT (the shared prototype
// returns LONG); each call site casts its arguments to SHORT
#define Direction_ck ((SHORT (*)())Direction_ck)

/*
    old-style declarations with no parameter list; callees with no declaration
    in scope are implicit int
*/
extern UCHAR Sa_morph_trans(); // blends a part's morph frames into its TMD vertices
extern VOID Pad_vib_set0();    // queues a small-motor vibration (frames, delay)
extern VOID Pad_vib_set1();    // queues a large-motor vibration (frames, power, delay)
extern VOID Pad_vib_fade_set(); // queues a large-motor power ramp (frames, start, end, delay)
extern UCHAR Rnd();            // returns a pseudo-random byte
extern ULONG Joint_move();     // old-style declaration, no parameter list
extern ULONG Jh_set();         // old-style declaration, no parameter list

/*
    per-frame update, skipped while Stop_flg bit 29 is set: runs the damage
    timers, the Routine_0 handler, the eye scroll, quake, pending-death
    effects, sequence sound and the mouth routine (Em37_K on parts[2]), turns
    parts[1] toward the player and updates the hit boxes. the closing
    Oba_ck_hit(player, body) returns 0 without pushing while the body has
    Be_flg bit 2, which Em36_Init sets
*/
VOID EM_MAIN(ENEMY_WORK* pEm);

/*
    pTafter_func hook: runs the vertex-blend update (G5a_Jh_move)
*/
static VOID Em36_after(ENEMY_WORK* pEm);

/*
    initialises a spawned body: life, work variables, eye state, hit boxes,
    player damage/death handlers, shadow, vertex-blend groups (only when
    G.pEnemy[3]->Pos_y is 0) and the links of parts[2..6]; starts at move 02
*/
static VOID Em36_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    dispatches through Em36_Move_type[Type & 0x3F]
*/
static VOID Em36_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    switches to the death routine once a deferred death is no longer busy,
    otherwise runs the Routine_1 branch check and move handler
*/
static VOID Em36_Move_type00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    when the body is past x 9000, an already dead player (Life <= 0,
    Damage_cnt 0) is within 6000 and ahead, and no death is pending: starts
    move 04 and mouth routine 4
*/
static VOID Em36_mv00_br(ENEMY_WORK* pEm);

/*
    idle: sends free tentacles (EM37) into their moves at intervals; once the
    wait has ended it picks move 01 or 03 as soon as none is busy. on entry,
    if x < 8000 or the player is far: goes to move 01 at once when no
    tentacle is busy, else waits 10 frames without sending any
*/
static VOID Em36_mv00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty branch check
 */
static VOID Em36_mv01_br(ENEMY_WORK* pEm);

/*
    advance: puts all tentacles in move 0b, restarting them one at a time in a
    randomly chosen order, while the body moves forward (while x < 12000);
    then sets them to move 0b state 7 and, during motion 2, state 9 in pairs.
    returns to move 00 on frame 85 of motion 2
*/
static VOID Em36_mv01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty branch check
*/
static VOID Em36_mv02_br(ENEMY_WORK* pEm);

/*
    opening sequence: waits for Sce_free0 bit 0, then drives the four
    tentacles through their moves while the body plays its motions; ends in
    move 01
*/
static VOID Em36_mv02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty branch check
 */
static VOID Em36_mv03_br(ENEMY_WORK* pEm);

/*
    retreat: slides toward -x (while x > 4000) at a speed that ramps up and
    back down, sending free tentacles into their moves every 32 frames;
    returns to move 00 when the motion ends
*/
static VOID Em36_mv03(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty branch check
*/
static VOID Em36_mv04_br(ENEMY_WORK* pEm);

/*
    player-killing bite: puts the player into the enemy death routine, spawns
    effects on parts[4], and 150 frames after its first motion ends resets
    the mouth to routine 0 once the first morph weight is below 6000
*/
static VOID Em36_mv04(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty; not in the branch table
*/
static VOID Em36_mv05_br(ENEMY_WORK* pEm);

/*
    empty; not in the move table
*/
static VOID Em36_mv05(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty; not in the branch table
*/
static VOID Em36_mv06_br(ENEMY_WORK* pEm);

/*
    empty; not in the move table
*/
static VOID Em36_mv06(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty; not in the branch table
*/
static VOID Em36_mv07_br(ENEMY_WORK* pEm);

/*
    empty; not in the move table
*/
static VOID Em36_mv07(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty; not in the branch table
*/
static VOID Em36_mv08_br(ENEMY_WORK* pEm);

/*
    empty; not in the move table
*/
static VOID Em36_mv08(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty; not in the branch table
*/
static VOID Em36_mv09_br(ENEMY_WORK* pEm);

/*
    empty; not in the move table
*/
static VOID Em36_mv09(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    hit effects for damage number (Routine_1) 10: eight effects on parts[2]
    around the weapon hit point
*/
static VOID Em36_firedm(ENEMY_WORK* pEm);

/*
    hit effects for damage number 11: six effects on parts[2] around the
    weapon hit point
*/
static VOID Em36_ryudm(ENEMY_WORK* pEm);

/*
    hit effects for damage numbers 9 and 17: two effects on parts[2] at the
    weapon hit point
*/
static VOID Em36_bomdm(ENEMY_WORK* pEm);

/*
    hit effects for damage number 14: eight effects at jittered fixed offsets
    on parts[0] and parts[1]
*/
static VOID Em36_spdm(ENEMY_WORK* pEm);

/*
    damage routine (Routine_1 is the damage number). on the first frame spawns
    the hit effects: except for numbers 9-12 and 16, and only when the x part
    of the player's facing vector is below -64, two go where the facing line
    crosses the plane x = Pos_x + 3183 (z clamped), and two more at attack box
    1 if that z ends between -24000 and -22500. while busy, or while the
    accumulated Em36_Dm_cnt stays under 15, the previous routine is restored.
    a restored move runs at once; while busy any other restored routine goes
    on to Em36_dm00, as does a hit that reaches 15
 */
static VOID Em36_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    stagger: plays motion 8 with its movement, then returns to move 00
*/
static VOID Em36_dm00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    death routine: runs Em36_die00
*/
static VOID Em36_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    state 0 spawns hit effects as Em36_Damage does and sets a 240-frame quake;
    while busy it then marks the death as pending (Life 0) and lets the move
    or stagger continue, otherwise sets Life -1 and Sce_free0 bit 1 and starts
    mouth routine 5. state 1 runs effects along the Em36_die_pos_tbl path, 2
    waits 251 frames (1 and 2 also send free tentacles into move 0e), 3/4
    darken parts 0 and 2, ramp the third morph weight past 0x1000 and lower
    the body, 5 done
 */
static VOID Em36_die00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    dispatches through Em36_sce[Routine_1]; the table has no entries
*/
static VOID Em36_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty; not referenced by any table
*/
static VOID Em36_sce00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    routine 7: does nothing
*/
static VOID Em36_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player damage handler registered in G.pPldamage_Em by Em36_Init;
    dispatches through Pldamage_Em36_tbl[Routine_1] (one entry)
*/
VOID EM_PLDM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty player damage reaction
*/
static VOID Em36_pldm00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty; not referenced by any table
*/
static VOID Em36_pldm01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player death handler registered in G.pPldie_Em by Em36_Init; dispatches
    through Pldie_Em36_tbl[Routine_1] (one entry)
*/
VOID EM_PLDIE(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player's death animation (pEm is the player): eases toward the base
    position while turning to Timer1, then plays out positioned by the
    motion's null point
*/
static VOID Em36_pldie00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    sets up the two vertex-blend (Jh) groups on parts[0] from Mem_top and
    returns the next free address
*/
static ULONG G5a_Jh_init(ENEMY_WORK* pEm, ULONG Mem_top);

/*
    rebuilds the matrices of parts[0..3], blends the two vertex-blend groups
    and draws the result (Jh_sort)
*/
static VOID G5a_Jh_move(ENEMY_WORK* pEm);

/*
    mouth routine: runs Em37_K_tbl[EF->R0] on pP_ptr (parts[2]), then applies
    its morph weights (Sa_morph_trans). SHORTs [6], [8], [10] and [12] of
    pSa_dat_head are the weights of morph blocks 1-4
*/
static VOID Em37_K(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    mouth routine 0, idle: swings weight [6] up and down with acceleration,
    slowing and reversing once it passes 8000 or -548 (it overshoots both).
    starts routine 1 (the bite) when the player is within 6000, ahead and
    undamaged, outside the cooldown and with no death pending; if that player
    is already dead and the body's Life >= 0, starts move 04 and routine 4
    instead
*/
static VOID Em37_K_mv00(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    mouth routine 1, bite: draws back weight [6], then snaps out while the
    body lunges forward and attack box 1 extends. the hit check takes a player
    with Damage_cnt 0, or, if this bite has not hit yet, a living player in
    Routine_0 5 with Routine_1 < 2. then shakes weight [12], releases it and
    returns to routine 0
 */
static VOID Em37_K_mv01(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    mouth routine 2: damped oscillation of weight [8], then routine 0. no code
    in EM36.C sets R0 to 2
*/
static VOID Em37_K_mv02(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    mouth routine 3 (started by Em36_mv02): swings weight [6]; when the
    falling swing has it in 1..2047 switches to replaying the Em37_K_mv03_tbl
    curve in a loop.
    nothing here sets R1 to 3, which would start the states 3-5 twitch
*/
static VOID Em37_K_mv03(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    mouth routine 4 (player killed): draws weight [6] back, then repeatedly
    snaps past 10000 and falls to a random level, with cries, effects and
    vibration
*/
static VOID Em37_K_mv04(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    mouth routine 5 (death): draws weight [6] back, jitters it for 301 frames
    with shrinking effects on parts[4], opens past 12000 and closes to below 0
 */
static VOID Em37_K_mv05(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    writes R to the Routine_0..3 word of all four tentacles (G.pEnemy[3..6])
*/
static VOID Em36_set_em37_all(ULONG R);

/*
    writes R to the Routine_0..3 word of tentacle No (G.pEnemy[No + 3])
*/
static VOID Em36_set_em37_1set(ULONG No, ULONG R);

/*
    counts down Q_timer, requests quakes from it and from Spd_x (above 20
    small, above 120 large) with vibration, and updates STAT_QUAKE_SMALL and
    STAT_QUAKE_LARGE. returns no value although declared INT
*/
static INT Em36_mv_quake(ENEMY_WORK* pEm);

/*
    sets the scroll target of eye No: D_x vertical (Tate_d), D_y horizontal
    (Yoko_d)
*/
static VOID Em36_core_set_dest(UCHAR No, SHORT D_x, SHORT D_y);

/*
    steps eye No toward its target with accelerating, damped and clamped
    motion and scrolls the UVs of its polygons by the change
*/
static VOID Em36_core_me_mv(ENEMY_WORK* pEm, UCHAR No);

/*
    effects for a pending death (EM36_ETC_ROUTINE_BUSY and EM36_ETC_DYING both
    set), sharing one random offset per frame: when Move_cnt & 7 is 0 on parts
    0, 4 and 5; when it is 4 on part 6, then on part 1 with the offset moved
 */
static VOID Em36_die_wait(ENEMY_WORK* pEm);

#endif // EM36_H
