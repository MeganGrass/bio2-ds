/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\EM27.H
 */

#ifndef EM27_H
#define EM27_H

#include "TYPES.H"

#include "EM_SUB.H"

// overlay entry points
#ifdef OVL_2A
#define EM_MAIN         Em227
#define PLDAMEGE_EM     Pldamege_Em227
#define PLDIE_EM        Pldie_Em227
#else
#define EM_MAIN         Em127
#define PLDAMEGE_EM     Pldamege_Em127
#define PLDIE_EM        Pldie_Em127
#endif

#define EM27_PARTS_BE_COLOR_TINT    0x0080  // PARTS_W.Be_flg: PARTS_BE_COLOR_PLUS: Model_color_plus with PartsColor Color1/Color2; Em27_pldm00
#define EM27_PARTS_BE_SHRINK_SCALE  0x2000  // PARTS_W.Be_flg: PARTS_BE_WORLD_SCALE: drawn scaled by Size_x/y/z along the world axes; Em27_die00
#define EM27_PARTS_BE_HIDDEN        0x4000  // PARTS_W.Be_flg: PARTS_BE_NO_DRAW: the part is not drawn

#define EM27_EF_FATAL       0x0001  // EM27_FREE.Etc_flg: set by Em27_mv04 when Life fell below 0: stronger leap-off, the landing starts the death routine

typedef struct EM27_FREE
{
    SHORT Drf_0;        // facing history, oldest: heading of the crawl; takes Drf_1
    SHORT Drf_1;        // takes Drf_2
    SHORT Drf_2;        // takes Drf_3
    SHORT Drf_3;        // takes Drf_6
    SHORT Drf_4;        // not changed by the shift
    SHORT Drf_5;        // not touched by the shift
    SHORT Drf_6;        // takes Drf_7
    SHORT Drf_7;        // takes the current Cdir_y
    SHORT Dir_h;        // angle of the enemy around the player, relative to the player's facing
    SHORT Hajiki;       // grab hold: reduced by 16 times Em27_gacha_ch per frame; below 0 breaks the grab
    USHORT Etc_flg;     // EM27_EF_* bits
} EM27_FREE;

/*
    per-frame update: sets the route point toward the player (Root_ck); unless
    STOP_EM is set, also counts down Damage_cnt, runs the Routine_0 handler,
    shifts the facing history Drf_*, plays the sequence sound and runs the box
    placement and scenery collision

    pEm   enemy work
 */
VOID EM_MAIN(ENEMY_WORK* pEm);

/*
    spawn setup: Life 1-2, attack box, shadow and Type |= 0x2000, then by Type & 0xFFF:
    0 hidden, stays in the empty Routine_1 0; 1 hidden, hands its sub1 motion tables
    to G.pEnemy[2] and starts at Routine_1 3, which rides it; 2 starts shrunken
    with parts 1 and 4-9 hidden on part 4 of G.pEnemy[2] (Routine_1 6); 3 starts at
    Routine_1 1 with Life 2-3. Registers PLDAMEGE_EM and PLDIE_EM

    pEm   enemy work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em27_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    run Em27_Move_type00 for every Type

    pEm   enemy work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em27_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    run the branch check, then the step handler, both by Routine_1

    pEm   enemy work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em27_Move_type00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    branch check of Routine_1 0; empty

    pEm   enemy work
 */
static VOID Em27_mv00_br(ENEMY_WORK* pEm);

/*
    step of Routine_1 0; empty

    pEm   enemy work
    Kan   not used
    Seq   not used
 */
static VOID Em27_mv00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    branch check of the crawl: goes to the leap (Routine_1 2) when the player is
    within 3000 and within 0x80 of the facing

    pEm   enemy work
 */
static VOID Em27_mv01_br(ENEMY_WORK* pEm);

/*
    crawl: pulsing speed and a swaying turn toward the route point, one frame in
    four also Goto00 toward the player with limit 0 or -0x20; moves along the
    delayed facing Drf_0. Each time Timer0 expires it may switch to Routine_1 5 or 7.
    Stomped (death routine with blood effects) when the player is within 400
    with ROOM_PF_STATE_B or ROOM_PF_LOUD_STEP set

    pEm   enemy work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em27_mv01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    branch check of the leap; empty

    pEm   enemy work
 */
static VOID Em27_mv02_br(ENEMY_WORK* pEm);

/*
    leap: jumps toward the player under gravity, on landing goes to Routine_1 1
    or 7; within 700 of the player while the player's Damage_cnt is 0 it latches
    on (Routine_1 4)

    pEm   enemy work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em27_mv02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    branch check of the ride; empty

    pEm   enemy work
 */
static VOID Em27_mv03_br(ENEMY_WORK* pEm);

/*
    ride on G.pEnemy[2]: once Sce_free0 bit 0 is set, puts that actor into
    Routine_0 8 and shows parts 5-9. Later stages (some entered only by a
    Routine_2 written outside this file) hide or show parts, follow part 0 of
    G.pEnemy[2], leap off and crawl toward (Sce_free0, Sce_free1)

    pEm   enemy work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em27_mv03(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    branch check of the grab attack; empty

    pEm   enemy work
 */
static VOID Em27_mv04_br(ENEMY_WORK* pEm);

/*
    grab attack: circles the player, grabs it (PL_R0_EM_DAMAGE), attacks from part
    8 (Pl_life_down 10, costs one Life), then leaps off; Life below 0 makes the
    leap stronger and the landing fatal. Struggling (Em27_gacha_ch) wears down
    Hajiki, below 0 forces the leap; so do ROOM_EF_00 and the player's Damage_cnt
    bit 7. The leap sets ROOM_EF_00 until motion frame 1 and, with Damage_cnt bit 7
    clear, puts the player into its release stage. A killing attack plays the death sequence

    pEm   enemy work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em27_mv04(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    struggle strength of the player's input

    returns   1 for a trigger of an aim, run, aim-fire or direction key, plus 3
              while ROOM_PF_STATE_B is set
 */
static ULONG Em27_gacha_ch(VOID);

/*
    branch check of the approach; empty

    pEm   enemy work
 */
static VOID Em27_mv05_br(ENEMY_WORK* pEm);

/*
    approach: crawls at the player while slowing, then waits, turning only while
    far off the player's direction; then either returns to Routine_1 1 or backs
    off while speeding up to 100 and returns. Stomped as in Em27_mv01

    pEm   enemy work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em27_mv05(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    branch check of the emergence; empty

    pEm   enemy work
 */
static VOID Em27_mv06_br(ENEMY_WORK* pEm);

/*
    emergence from part 4 of G.pEnemy[2]: slides out along it, shows the hidden
    parts, drops to the ground, then jitters while growing and darkening and goes
    to Routine_1 1. Stomped in that last stage

    pEm   enemy work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em27_mv06(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    branch check of the wait; empty

    pEm   enemy work
 */
static VOID Em27_mv07_br(ENEMY_WORK* pEm);

/*
    wait: crawls at the player while slowing to a stop; if the player is within
    2500 plays motion 13 while moving forward, else returns to Routine_1 1 when
    the wait ends. Stomped as in Em27_mv01

    pEm   enemy work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em27_mv07(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    set the enemy's x/z to distance L from the player along heading Dir

    pEm   enemy work
    L     distance from the player
    Dir   heading, 0-0xFFF
 */
static VOID Em27_pl_on(ENEMY_WORK* pEm, ULONG L, SHORT Dir);

/*
    damage routine; empty

    pEm   enemy work
    Kan   not used
    Seq   not used
 */
static VOID Em27_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    run Em27_die[Routine_1 - 1]

    pEm   enemy work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em27_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    death: spawns effects (extra ones for Routine_1 9-11, 14, 16 and 17), slides to
    a stop (at once for Routine_1 12), then flattens the parts while darkening them
    and the shadow, and goes to Routine_0 7. While above the ground it also drops
    100 per frame

    pEm   enemy work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em27_die00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    scenario routine; empty

    pEm   enemy work
    Kan   not used
    Seq   not used
 */
static VOID Em27_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    dead routine: fades the body (semi-transparent from frame 31) and the shadow,
    then frees the enemy work and the shadow

    pEm   enemy work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em27_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player-side handler while grabbed: runs Pldamage_Em27_tbl[Routine_1]

    pEm   player work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
VOID PLDAMEGE_EM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    grabbed player: plays the motion for each stage of the player's Routine_2,
    which Em27_mv04 starts and this advances: struggle, release (ends in
    Routine_0 1), and the death stages, which tint parts 0 and 8, spawn effects
    and end in Routine_0 7

    pEm   player work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em27_pldm00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    run Pldie_Em27_tbl[Routine_1]; the table is empty

    pEm   player work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
VOID PLDIE_EM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

#endif      // EM27_H
