/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\EM27.H
 */
#ifndef EM27_H
#define EM27_H

#include "DEF\TYPES.H"
#include "PAD.H"

#ifdef OVL_2A
#define EM_MAIN         Em227
#define PLDAMEGE_EM     Pldamege_Em227
#define PLDIE_EM        Pldie_Em227
#else
#define EM_MAIN         Em127
#define PLDAMEGE_EM     Pldamege_Em127
#define PLDIE_EM        Pldie_Em127
#endif

#include "MAIN.H"
#include "EM_SUB.H"
#include "PLAYER.H"
#include "ROOM.H"
#include "OMA.H"
#include "SCA.H"

// calls made without a parameter list (arguments are not narrowed), as the matching build needs
#define Rnd ((INT (*)())Rnd)
#define Goto00 ((INT (*)())Goto00)

// PARTS_W.Be_flg bits used by EM27.C. JOINT.C acts on all three when it draws a part
#define EM27_PARTS_BE_COLOR_TINT    0x0080  // Model_color_plus is applied with the Free[0] and Free[2] words as its two colour arguments; set by Em27_pldm00
#define EM27_PARTS_BE_SHRINK_SCALE  0x2000  // the part is drawn scaled by Size_x/y/z along world axes; set by Em27_die00
#define EM27_PARTS_BE_HIDDEN        0x4000  // the part is not drawn; set or cleared by Em27_Init, Em27_mv03, Em27_mv04 and Em27_mv06

struct tagEM27_FREE
{
    SHORT Drf_0;        // Cdir_y delay line output, used as the drift heading; takes Drf_1
    SHORT Drf_1;        // delay line, takes Drf_2
    SHORT Drf_2;        // delay line, takes Drf_3
    SHORT Drf_3;        // ends each shift holding Drf_6
    SHORT Drf_4;        // the shift assigns it to Drf_3 and straight back, so its value never changes
    SHORT Drf_5;        // not touched by the shift
    SHORT Drf_6;        // delay line, takes Drf_7
    SHORT Drf_7;        // delay line input, takes the current Cdir_y
    SHORT Dir_h;        // direction from the player to this enemy, relative to the player's facing, then adjusted
    SHORT Hajiki;       // grab countdown, reduced by 16 times Em27_gacha_ch; below 0 breaks the grab
    USHORT Etc_flg;     // misc motion bit flags, see EM27_EF_* below
};

// EM27_FREE.Etc_flg bits (EM27.C)
#define EM27_EF_FATAL        0x0001  // Em27_mv04: Life dropped below 0 during the grab attack; forces the harder release toss and the death-landing routine (0x103) instead of the normal recovery (0x101)


// ---- functions of EM27.C ----

/*
    per-frame entry: sets the route point toward the player (Root_ck); then,
    unless G.Stop_flg bit 29 is set, counts down Damage_cnt, runs the
    Routine_0 handler, shifts the facing history (Drf_*), plays the motion
    sound and does the box placement and scenery collision
 */
VOID EM_MAIN(ENEMY_WORK* pEm);

/*
    sets Life 1-2, the attack box and shadow, then by the low 12 bits of Type:
    0 is hidden and stays in the empty routine 0; 1 is hidden, hands its sub1
    motions to G.pEnemy[2] and starts in routine 3, which later rides it;
    2 starts shrunken and partly hidden on part 4 of
    G.pEnemy[2] (routine 6); 3 starts in routine 1 with Life 2-3. registers
    the player-damage and player-death handlers
 */
static VOID Em27_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    calls Em27_Move_type00 for every Type
 */
static VOID Em27_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs the Routine_1 branch check, then the move handler
 */
static VOID Em27_Move_type00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty
 */
static VOID Em27_mv00_br(ENEMY_WORK* pEm);

/*
    empty
 */
static VOID Em27_mv00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    switches to the leap (routine 2) when the player is within 3000 and 0x80
    of the facing
 */
static VOID Em27_mv01_br(ENEMY_WORK* pEm);

/*
    crawls with a pulsing speed and a swaying turn toward the route point
    (one frame in four it may also turn 0x20 away from the player), moving
    along the delayed facing Drf_0; each time Timer0 expires it may
    switch to routine 5 or 7. dies (stomped) if the player is within 400 with
    G.Room_player_flg bit 1 or 2 set
 */
static VOID Em27_mv01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty
 */
static VOID Em27_mv02_br(ENEMY_WORK* pEm);

/*
    leaps toward the player under gravity and on landing goes to routine 1 or
    7; coming within 700 while the player's Damage_cnt is 0 latches on
    (routine 4)
 */
static VOID Em27_mv02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty
 */
static VOID Em27_mv03_br(ENEMY_WORK* pEm);

/*
    sequence carried on G.pEnemy[2]: Sce_free0 bit 0 sets that actor's
    Routine_0 to 8 and shows parts 5-9; later steps (some entered only by a
    Routine_2 written outside this file) hide or show parts, move along the
    actor's part 0, leap off, and crawl toward (Sce_free0, Sce_free1)
 */
static VOID Em27_mv03(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty
 */
static VOID Em27_mv04_br(ENEMY_WORK* pEm);

/*
    attack on the player: spirals up and circles them, puts the player into
    the grabbed routine, moves to player part 8 and attacks (Pl_life_down 10)
    at the cost of one point of its own Life, then leaps off; it dies on
    landing if that Life went below 0. before the attack, struggle input wears
    down Hajiki, and below 0 forces the leap off; G.Room_enemy_flg bit 0 or
    the player's Damage_cnt bit 7 forces it at any earlier stage, the attack
    included. leaping off sets Room_enemy_flg bit 0 until motion frame 1 and,
    if Damage_cnt bit 7 is clear, puts the player into the release stage even
    if never grabbed. if the damage kills the player, plays the death sequence
 */
static VOID Em27_mv04(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    returns the struggle strength: 1 for an aim, run, aim-fire or direction
    key trigger, plus 3 while G.Room_player_flg bit 1 is set
 */
static ULONG Em27_gacha_ch(VOID);

/*
    empty
 */
static VOID Em27_mv05_br(ENEMY_WORK* pEm);

/*
    crawls at the player while slowing, then waits, turning only while far
    off the player's direction; then either returns to routine 1 or turns
    away while speeding up to 100 before returning. can be stomped as in
    Em27_mv01
 */
static VOID Em27_mv05(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty
 */
static VOID Em27_mv06_br(ENEMY_WORK* pEm);

/*
    emergence from part 4 of G.pEnemy[2]: slides out along it, showing hidden
    parts, drops to the ground, then jitters while growing and darkening, and
    goes to routine 1. can be stomped in that last stage
 */
static VOID Em27_mv06(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty
 */
static VOID Em27_mv07_br(ENEMY_WORK* pEm);

/*
    crawls at the player while slowing to a stop and waits; if the player is
    within 2500 it plays motion 13 while moving forward, else returns to
    routine 1 when the wait ends. can be stomped as in Em27_mv01
 */
static VOID Em27_mv07(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    sets the enemy's x/z to distance L from the player along heading Dir
 */
static VOID Em27_pl_on(ENEMY_WORK* pEm, ULONG L, SHORT Dir);

/*
    empty
 */
static VOID Em27_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs the Em27_die entry for Routine_1 - 1
 */
static VOID Em27_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    death: spawns effects (extra ones for Routine_1 9-11, 14, 16 and 17),
    slides to a stop, then flattens the parts while changing their colour and
    the shadow, and goes to Em27_Dead. while above the ground it also drops
    100 per frame
 */
static VOID Em27_die00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty
 */
static VOID Em27_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    fades the body (semi-transparent from frame 31) and the shadow, then frees
    the enemy work and the shadow
 */
static VOID Em27_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player-side handler while grabbed (pEm is the player work): runs the
    Pldamage_Em27_tbl entry for Routine_1
 */
VOID PLDAMEGE_EM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    grabbed player: plays the motion for each stage of the player's Routine_2,
    started by Em27_mv04 and advanced here: struggle, release (ends in
    Routine_0 1), and the death stages, which tint parts 0 and 8, spawn
    effects and end in Routine_0 7
 */
static VOID Em27_pldm00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    calls the Pldie_Em27_tbl entry for Routine_1; the table is empty
 */
VOID PLDIE_EM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

#endif // EM27_H
