/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\EM10.H
 */

#ifndef EM10_H
#define EM10_H

#include "DEF\TYPES.H"
#include <LIBETC.H>
#include <LIBGPU.H>
#include <LIBGS.H>
#include <LIBGTE.H>
#include "CONFIG.H"
#include "ROOM.H"
#include "MAIN.H"
#include "EM_SUB.H"
#include "PLAYER.H"
#include "SCA.H"
#include "OMA.H"
#include "JOINT.H"

// no use of this struct or its fields is found in EM10.C or EM10_S0.C; SPL.H declares a different
// layout under the same name
struct SPL_FREE_WORK
{
    SHORT Dest_x;                // no use found
    SHORT Dest_z;                // no use found
    USHORT Move_flg;             // no use found
    UCHAR Spl_dummy000;          // no use found
    UCHAR Spl_dummy001;          // no use found
    ULONG ll;                    // no use found
    ULONG em_ll;                 // no use found
    ULONG Spl_dummy00;           // no use found
    ULONG Spl_dummy01;           // no use found
    ULONG Spl_dummy02;           // no use found
    ULONG Spl_dummy03;           // no use found
};

#ifdef OVL_23
#define EM_MAIN        Em210
#define PLDAMEGE_EM    Pldamege_Em210
#define PLDIE_EM       Pldie_Em210
#else
#define EM_MAIN        Em110
#define PLDAMEGE_EM    Pldamege_Em110
#define PLDIE_EM       Pldie_Em110
#endif

#define Rnd ((INT (*)())Rnd)
#define Dir_pos_ck ((INT (*)())Dir_pos_ck)
#define Cdir_ck ((INT (*)())Cdir_ck)
#define Texture_Move ((INT (*)())Texture_Move)
extern ULONG Pl_life_down(LONG Down_life, ULONG Mode);    // PLAYER.H; applies incoming damage to the player's life
extern ULONG Gacha_ch(VOID);                              // EM_SUB.H; returns nonzero on a button-mash input this frame
extern UCHAR Rnd_area(VOID);                              // ROOT_CK.H; picks a random area number of the current room
extern ULONG Joint_move(ENEMY_WORK* pEm, ULONG Kan_t_ptr, ULONG Seq_t_ptr, ULONG Late_flg);    // JOINT.H; advances the motion sequencer one frame
extern UCHAR Root_ck();    // unprototyped: passes Mode as a full word; Root_ck tests only its low byte
extern VOID Rot_neck_em(ENEMY_WORK* pPm, SHORT Cdir_y);    // EM_SUB.H; turns pPm's neck toward the neck of pPm->pEnemy_ptr
extern VOID Em_seq_sound(ENEMY_WORK* pEm);                 // EM_SUB.H; plays the sound effect encoded in the current animation frame
extern VOID Sca_ck_em(ENEMY_WORK* pEm, ULONG Sc_id);       // OBA.H; collision against the room's SCA (static collision) data
extern VOID Spl_Scenario();                                // SPL_SCE.H; runs a sub-player enemy's scenario step
extern UCHAR Guide_check();    // ROOT_CK.C; unprototyped: passes the long coordinates unnarrowed
extern VOID MulLMatrix(MATRIX* lwm, MATRIX* klwm, MATRIX* nlm);    // MD_SUB.C; used by Em10_ude_down
/*
    advances the motion one frame without posing the parts, returning 1 at
    the end of the cycle; Em10_mv01 and Em10_mv02 call it after Joint_move
    on some frames to step an extra frame
 */
extern ULONG Joint_move_skip(ENEMY_WORK* pEm, ULONG Seq_t_ptr);
extern VOID Pad_vib_set0();        // Dual Shock vibration; unprototyped, passes ints unnarrowed
extern VOID Pad_vib_set1();        // Dual Shock vibration; unprototyped, passes ints unnarrowed
extern VOID Pad_vib_fade_set();    // Dual Shock vibration; unprototyped, passes ints unnarrowed

/*
    per-frame entry point: has Root_ck set Dest_x/z toward the player (or
    G.pEnemy[1] when STAT_SUB_PLAYER is on and L_spl bits 30-31 are 1;
    with STAT_SUB_PLAYER on, a goal in no room area is replaced by the
    player); then, unless G.Stop_flg bit 29 is set, updates the Be_flg pose bits,
    ticks the timers, runs the Routine_0 handler, the torn-arm, neck,
    severed lower body, water-splash and rolling-head updates, the frame's
    sequence sound and collision
 */
VOID EM_MAIN(ENEMY_WORK* pEm);

/*
    sets up a spawned zombie: life from the Em10_life tables, hitbox, Free
    work and per-Id textures; Type & 0x3F picks the start routine and pose
    (odd values give the crawling zombie with half life, except 5 and 7,
    which are rewritten to dormant even types with the head hidden; Type
    bit 0x80 sets it burning); registers the player damage and death
    callbacks
 */
static VOID Em10_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    dispatches through Em10_Move_type, indexed by Type & 0x3F: even values
    run the upright tables, odd values the crawling tables
 */
static VOID Em10_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs the branch-check and step handlers of the upright zombie (even
    Type), both indexed by Routine_1
 */
static VOID Em10_Move_type00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs the branch-check and step handlers of the crawling zombie (odd
    Type), both indexed by Routine_1
 */
static VOID Em10_Move_type01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    with line of sight (Status_flg 0x800): switches to Em10_mv01 when the
    player is under 5000 and within 0x400 of the facing; when the player is
    outside the cone and nearby, switches at random to Em10_mv0e depending
    on G.Room_player_flg
 */
static VOID Em10_mv00_br(ENEMY_WORK* pEm);

/*
    stands in motion 0, sometimes voicing, until Timer0 runs out and the
    visible player is under 7500 (to Em10_mv01); at random walks toward
    Dest_x/z for Timer0 frames before standing again, going to Em10_mv01 if
    the player is under 3000, or visible and under 7500. the walk also
    picks a random room area (Free[0x1D], Free flag 0x400), but Root_ck
    never sees the flag, so the area is not used
 */
static VOID Em10_mv00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    plays the enemy SE whose number is in the sequence word's top nibble,
    when the 0x8000000 flag is set and the number is 0 or 1; called by
    Em10_mv01 and Em10_mv02 just before they skip a motion frame
 */
static VOID Em10_seq_sound(ENEMY_WORK* pEm);

/*
    transitions out of the walk: to Em10_mv10 (sub-player faced and close,
    or player ahead on another floor or with Id 15), to Em10_mv0c on a wall
    hit with Sce_free0 bits 14/15, at random to Em10_mv0e, to the bite
    (Em10_mv03) when the player is just to one side and under 1200, and to
    Em10_mv0a's kneel-down for a player at Life -0x8000
 */
static VOID Em10_mv01_br(ENEMY_WORK* pEm);

/*
    walks toward Dest_x/z, taking timer and turn direction from
    Em10_walk_rnd and sometimes voicing; may switch to Em10_mv02 when the
    player is near. burning zombies and those with Free flag 0x8000 step an
    extra motion frame when Move_cnt % 3 is 2. burning or flag-0x1000
    zombies with Free flag 0x800 lose 1 life and veer every 8th frame until
    they die; flag 0x1000 also veers every frame
 */
static VOID Em10_mv01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    same transitions as Em10_mv01_br, except that there is a single random
    Em10_mv0e test (player under 3000 and outside the facing cone)
 */
static VOID Em10_mv02_br(ENEMY_WORK* pEm);

/*
    second walk (motion FREE_UB(0) + 4) toward Dest_x/z, voicing at the
    start if the cooldown allows; after a wall hit timer expires it turns
    away for a few frames. same life drain as Em10_mv01. returns to
    Em10_mv01 on time-out, when the player is marked hit, or late in the
    timer when the player is far or outside the facing cone
 */
static VOID Em10_mv02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// empty; no transitions
static VOID Em10_mv03_br(ENEMY_WORK* pEm);

/*
    bite attack, upright or crawling (Type & 1): puts the player into the
    matching reaction, applies the damage on the table's frame (button
    mashing shortens the hold); if that kills the player, starts the death
    reaction and goes to Em10_mv08. otherwise the upright zombie staggers
    back, usually falls (Em10_mv06) and can shove another zombie into
    Em10_mv0b; the crawler's head is destroyed or kicked off and it dies
 */
static VOID Em10_mv03(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    crawler: switches to the bite (Routine_1 1) and marks the player hit
    when the player is not already marked hit, under 1300, on the same floor
    and just to one side of the facing; a side is skipped once its arm-gone
    bit (FREE_US(2) 0x20 / 0x40) is set
 */
static VOID Em10_mv04_br(ENEMY_WORK* pEm);

/*
    crawls forward (motion 5); on frames with Spd_x over 20 it turns toward
    Dest_x/z, with an extra turn step every 8 to 15 such frames
 */
static VOID Em10_mv04(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// empty; no transitions
static VOID Em10_mv05_br(ENEMY_WORK* pEm);

// empty; does nothing while active
static VOID Em10_mv05(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// empty; no transitions
static VOID Em10_mv06_br(ENEMY_WORK* pEm);

/*
    knockdown and get-up: falls in one of two poses while the hitbox
    narrows, lies with a low hitbox for a random time, then stands up while
    the hitbox grows back (Free flag 0x10 set) and returns to Em10_mv01
 */
static VOID Em10_mv06(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// empty; no transitions
static VOID Em10_mv07_br(ENEMY_WORK* pEm);

/*
    lies dormant (motion 0x16 or 0x17, damage and neck tracking off) while
    Type bit 0x4000 is set, then stands up and goes to Em10_mv01
 */
static VOID Em10_mv07(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// empty; no transitions
static VOID Em10_mv08_br(ENEMY_WORK* pEm);

/*
    started when a bite kills the player: plays motion 0x18 positioned
    relative to the player, voicing once, then sets Type bit 0x4000 and
    goes to the feeding routine (Em10_mv0a)
 */
static VOID Em10_mv08(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    lying crawler: switches to the bite (Routine_1 1) and marks the player
    hit when under 1300, within 0x200 of the facing, in sight, on the same
    floor and not already marked hit
 */
static VOID Em10_mv09_br(ENEMY_WORK* pEm);

// sets motion 0x17 once and then holds in Routine_2 1; no motion is advanced
static VOID Em10_mv09(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// empty; no transitions
static VOID Em10_mv0a_br(ENEMY_WORK* pEm);

/*
    feeding: loops random motions 18 to 20, spawning an effect at the head
    on flagged frames, until Type bit 0x4000 clears, then stands up and
    goes to Em10_mv01. entered at Routine_2 6 it first plays the stand-up
    motion reversed while turning toward the player
 */
static VOID Em10_mv0a(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// empty; no transitions
static VOID Em10_mv0b_br(ENEMY_WORK* pEm);

/*
    shoved stumble: slides from speed 400, dropping 30 per frame, along the
    facing (Timer3 0) or against it (Timer3 1; Timer3 is set by whoever
    shoved it), with Free flag 8 set;
    when the speed runs out it usually falls into Em10_mv06's knockdown,
    otherwise it finishes the motion and goes to Em10_mv01
 */
static VOID Em10_mv0b(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// empty; no transitions
static VOID Em10_mv0c_br(ENEMY_WORK* pEm);

/*
    turns to the heading in Sce_free0 & 0xFFF, then loops a motion from the
    room's motion tables for 60 to 187 frames and returns to Em10_mv01;
    sets Sce_free1 bit 14 while running and bit 15 on frames whose sequence
    word has 0x10000
 */
static VOID Em10_mv0c(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// empty; no transitions
static VOID Em10_mv0d_br(ENEMY_WORK* pEm);

/*
    lunge to the floor (motion 0x0A, low pose, damage off): from frame 18,
    if the player is close, ahead, on the same floor and not marked hit,
    turns into a crawler and bites; otherwise, when the motion ends, lies
    down in Em10_mv06
 */
static VOID Em10_mv0d(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    during Em10_mv0e's second motion (Routine_2 3, Move_cnt under 11),
    switches to the grab-and-bite routine (Em10_mv03) and marks the player
    hit when the player is under 1300 away, on the same floor, not already
    marked hit, not Id 15, and inside a narrow cone just to one side of pEm's
    facing; each side is skipped once its arm-gone bit (FREE_US(2) 0x20 /
    0x40) is set. same side tests as Em10_mv04_br
 */
static VOID Em10_mv0e_br(ENEMY_WORK* pEm);

/*
    approach: turns toward the player during a first motion (playing a
    sound if its cooldown has run out), then plays a second motion while
    steering toward them and moving forward, returning to the walk routine
    when that motion ends or Move_cnt reaches 25
 */
static VOID Em10_mv0e(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// empty; no transitions
static VOID Em10_mv0f_br(ENEMY_WORK* pEm);

/*
    reinitialises the zombie in place: life from Em10_life, hitbox, Free
    work bytes and the Id 0x1F texture, then resets every part's matrices,
    rotation, colour and flags and hides parts 15 and 16
 */
static VOID Em10_mv0f(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// empty; no transitions
static VOID Em10_mv10_br(ENEMY_WORK* pEm);

/*
    plays motion 0x11, spawning an effect at the head with SE 5 on frame
    10; when it ends, goes back to Routine_1 0 and sets Free[0x26] to 60,
    which holds off the triggers of this routine
 */
static VOID Em10_mv10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// empty; no transitions
static VOID Em10_mv11_br(ENEMY_WORK* pEm);

/*
    holds motion 0 of the room's motion tables until Sce_free0 bit 0 is
    set, plays it through while applying its speed, then turns damage on,
    clears Type bit 0x4000 and Be_flg bit 3 and stands up (Em10_mv06,
    Routine_2 6)
 */
static VOID Em10_mv11(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    hit handling: releases a player held by this zombie; crawlers use
    Em10_haidm and a zombie getting up uses Em10_dm07. may knock the zombie
    down (Em10_mv06) once Free[0xB] is used up; a downed zombie gets the
    damage-id visuals and stands up. otherwise may tear off an arm, then
    dispatches Em10_dm[Routine_1 - 1][Damage_no]
 */
static VOID Em10_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    flinch (redirects to Em10_dm01 once Free[0xA] is 1): voice and hit
    effect, tilts the torso over 3 frames and back over 16, can start the
    bite during the return, then picks the next move routine by distance,
    facing and chance
 */
static VOID Em10_dm00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    knockback: stagger motion picked by hit direction, hit effects and
    trailing effects; damage id 10 ignites, id 11 applies Em10_Ryudm and at
    random marks one arm gone, running Parts_ryu on its two lower parts;
    then goes to Em10_mv01, mv02, mv0d or mv0e
 */
static VOID Em10_dm01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    sets Type bit 0x80 (burning), spawns id 5 effects on the body parts
    present and, unless Routine_1 is 16, darkens the part colours
 */
static VOID Em10_Firedm(ENEMY_WORK* pEm);

/*
    sets Free flags 0x1000 and 0x800 (turning gait and life drain),
    recolours seven parts and spawns id 4 effects at the root and, where
    present, parts 12 and 3
 */
static VOID Em10_Ryudm(ENEMY_WORK* pEm);

/*
    spawns id 5 effects at the root and, if present, part 3, and darkens
    ten part colours
 */
static VOID Em10_Tudm(ENEMY_WORK* pEm);

// spawns seven effects: four at the root with random offsets, one at the root without offset, and one each at parts 9 and 3 using the last offset
static VOID Em10_Spdm(ENEMY_WORK* pEm);

/*
    cuts the body apart: redirects to die03 or die04 depending on flags,
    water, sub-player and chance (Free[0x19] keeps the choice). otherwise
    tilts back and splits it at parts 0/1, dropping the upper body; the
    enemy then continues as a crawler and Free flag 1 starts the severed
    lower body (Em10_Kahannsin_walk)
 */
static VOID Em10_dm02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    plays a stagger motion picked by hit direction, then goes to
    Em10_mv01; no dispatch table in this file refers to it
 */
static VOID Em10_dm03(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    reaction to the part recorded in pDamage_work: a hit on part 3 or 6
    changes Damage_no to 3 (Em10_dm05 from the next frame); otherwise spawns
    an effect there and slides the zombie along the recorded heading with
    a shrinking speed, then goes to Em10_mv01 or mv02. Routine_2 steps 2
    to 5 are never set by this function
 */
static VOID Em10_dm04(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    fall reaction: unless the damage id is 12, half the time detaches part 3
    (hiding part 4), and half of those times also parts 5 and 6 (hiding
    part 7); plays motion 1. a dying zombie survives with 10
    life, except a 1-in-4 death when legs came off; in water or with a sub
    player it goes to Em10_Dead, otherwise it becomes a crawler
 */
static VOID Em10_dm05(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    crawler hit reaction: effect and voice, plays motion 6 and the
    damage-id visuals, then resumes crawling with Type reset to 1
 */
static VOID Em10_dm06(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    hit while getting up: keeps the current motion and tilts the torso in
    two phases with the hit effect and damage-id visuals (negative life is
    raised to 0 with an extra effect). on its first step it copies the last
    frame's routine word (ENEMY_FREE[4]) to ENEMY_FREE[5] if that word's
    Routine_0 is 1. when the motion ends it restores the word in
    ENEMY_FREE[5], adds 1 to its Routine_2 and restores the standing hitbox
 */
static VOID Em10_dm07(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    stagger: motion 28, 29 or 30 with a random hit effect, one nudge away
    from the player, then Em10_mv01, mv02 or (at random, when facing a
    near player) mv0d
 */
static VOID Em10_dm08(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    death handling: counts the kill once, releases a held player and on
    the first step enables cut culling on parts 3, 4, 6, 7 and 8. crawlers
    use Em10_haidie, a zombie getting up Em10_die05, a downed one gets the
    damage-id visuals and goes to Em10_Dead step 9; otherwise dispatches
    Em10_die[Routine_1 - 1][Damage_no]
 */
static VOID Em10_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    collapse in one of two motions (Free flag 0x2000 forces the first)
    with the damage-id visuals and blood while falling; then goes to
    Em10_Dead, or at random (never in water, with a sub player, in the
    second motion or after damage id 11 has set part 8 to Parts_ryu)
    survives as a crawler with 1 life
 */
static VOID Em10_die00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    crawler death: effect, voice and damage-id visuals (Em10_Ryudm is
    skipped when Free flag 0x1000 is already set), plays motion 7, then
    Em10_Dead
 */
static VOID Em10_die01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    usually redirects to Em10_die04, depending on damage id and chance.
    otherwise bursts the head, detaches or hides arm parts, swaps the root
    model for part 16's and staggers by hit direction; then may walk for a
    short time before the final motion; ends in Em10_Dead
 */
static VOID Em10_die02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    bursts the head (part 8), then at random either falls at once or first
    walks toward Dest_x/z for 30 to 93 frames; ends in Em10_Dead
 */
static VOID Em10_die03(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    thrown death: effects toward the player (damage id 12: one at the part
    recorded in pDamage_work), a fall motion picked by relative facing, and
    a slide that slows by 50 per frame; ends in Em10_Dead
 */
static VOID Em10_die04(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    death while getting up: Em10_die05_tbl row Free[0x1C] picks the motion
    by whether the current frame is below the row's threshold; applies the
    damage-id visuals, then goes to Em10_Dead
 */
static VOID Em10_die05(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// scenario state (Routine_0 8): dispatches through Em10_sce, indexed by Routine_1
static VOID Em10_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// plays motion 0, shifting the position to keep foot 1 planted once interpolation ends
static VOID Em10_sce00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// walks toward Dest_x/z, turning 0x24 per frame, at the walk motion's speed
static VOID Em10_sce01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    lunges at the actor G.pEnemy[Sce_free3] until motion frame 17, then plays
    motion 0x18 while putting that actor into Routine_0 4, Routine_1 0x20
    with this zombie's second motion tables; continues at Em10_sce03's
    feeding step
 */
static VOID Em10_sce02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    plays the stand-up motion reversed while turning to the actor
    G.pEnemy[Sce_free3], then loops random feeding motions, spawning an
    effect at the head on flagged frames
 */
static VOID Em10_sce03(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// bursts the head (part 8), plays a fall motion, then goes to Em10_Dead
static VOID Em10_sce04(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    corpse state (Routine_0 7, steps in Routine_1): sets life to -1,
    recolours and grows the shadow, then either rests at once or (1 in 3)
    twitches for a while first; step 9 plays a death motion and restarts.
    a burning corpse darkens, and one in water rises and bobs
 */
static VOID Em10_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player's reaction to a zombie bite (pEm is the player work): dispatches
    through Pldamage_Em10_tbl by Routine_1, then in water splashes when
    Move_cnt & 0xF is 1 and the root part is no more than 500 below the
    water level
 */
VOID PLDAMEGE_EM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player bitten by an upright zombie (pEm->pEnemy_ptr): turns relative to
    it, plays the grab, hold and break-free motions with blood at the head,
    and on frames 9 to 13 of the break-free shoves other zombies in contact
    into Em10_mv0b; then returns the player to normal control
 */
static VOID Em10_pldm00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// empty; Pldamage_Em10_tbl does not refer to it
static VOID Em10_pldm01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player bitten by a crawling zombie: turns relative to it, plays the
    grab and hold (blood at part 3 on motion frames 0 and 3), then the
    break-free motion and motion 9; then returns the player to normal
    control
 */
static VOID Em10_pldm02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player's death by a zombie (pEm is the player work): dispatches through
    Pldie_Em10_tbl by Routine_1, then in water adds a splash and its sound
    when Move_cnt & 0xF is 1 and the root part is no more than 500 below the
    water level
 */
VOID PLDIE_EM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player death by bite: death motion, sound, timed vibration, effects at
    the head and a colour tint on the head and root parts; then sets Life to
    -0x8000 and loops the next motion with random pauses
 */
static VOID Em10_pldie00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs the severed lower body while Free flag 1 is set (state in
    Free[1]): walks it along the heading saved at the split, plays its
    finishing motions and leaves it lying, moving its own shadow; while the
    state is below 4 it also rebuilds Super_matrix from the motion's root
 */
static VOID Em10_Kahannsin_walk(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    rolling-head physics (Free flags 0x80 start, 0x100 running): detaches
    part 8, spins it, applies gravity and bounces it off walls and ground
    with an effect each time; removes it on the third counted impact or
    when it is still inside a wall
 */
static VOID Em10_Kubigoro(ENEMY_WORK* pEm);

// spawns four splash effects at the water level, two at the root part and two offset 300 along the facing, with directions 0x400 apart
static VOID Em10_water(ENEMY_WORK* pEm);

/*
    torn-arm sequence (state in Free[0x24]): hangs arm parts 9..11 or
    12..14 (Free[0x25] bit 1) on the player's root part for up to 60 frames
    with jitter and effects, then drops it with Parts_down physics; drops it
    at once if the hold point is over 800 away horizontally
 */
static VOID Em10_ude_down(ENEMY_WORK* pEm);

#endif      // EM10_H
