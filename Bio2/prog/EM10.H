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

struct SPL_FREE_WORK
{
    SHORT Dest_x;                // destination X position
    SHORT Dest_z;                // destination Z position
    USHORT Move_flg;             // movement/behavior flag bits
    UCHAR Spl_dummy000;          // unused padding byte
    UCHAR Spl_dummy001;          // unused padding byte
    ULONG ll;                    // cached distance (length) value
    ULONG em_ll;                 // cached distance to another enemy
    ULONG Spl_dummy00;           // unused padding word
    ULONG Spl_dummy01;           // unused padding word
    ULONG Spl_dummy02;           // unused padding word
    ULONG Spl_dummy03;           // unused padding word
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
#define Foot_set_pl ((INT (*)())Foot_set_pl)
#define Goto00 ((INT (*)())Goto00)
#define Goto00_ck ((INT (*)())Goto00_ck)
#define Spd_get ((INT (*)())Spd_get)
#define Add_speedXZ ((INT (*)())Add_speedXZ)
#define Dir_pos_ck ((INT (*)())Dir_pos_ck)
#define Null_pos_set ((INT (*)())Null_pos_set)
#define Set_base_pos ((INT (*)())Set_base_pos)
#define Cdir_ck ((INT (*)())Cdir_ck)
#define Texture_Move ((INT (*)())Texture_Move)
#define Kage_work_set ((INT (*)())Kage_work_set)
#define Em_dead_flg_on ((INT (*)())Em_dead_flg_on)
#define CompM ((INT (*)())CompM)
#define Direction_ck ((INT (*)())Direction_ck)
#define HMatrix ((INT (*)())HMatrix)
#define Cdir_ck2 ((INT (*)())Cdir_ck2)
#define Joint_move_p ((INT (*)())Joint_move_p)
#define MulKage ((INT (*)())MulKage)
#define Sca_get_ground ((INT (*)())Sca_get_ground)
#define Sca_ck_hit ((INT (*)())Sca_ck_hit)
extern ULONG Pl_life_down(LONG Down_life, ULONG Mode);    // PLAYER.H; applies incoming damage to the player's life
extern ULONG Gacha_ch(VOID);                              // EM_SUB.H; returns nonzero on a button-mash input this frame
extern UCHAR Rnd_area(VOID);                              // ROOT_CK.H; picks a random area from the room's area block table
extern ULONG Joint_move(ENEMY_WORK* pEm, ULONG Kan_t_ptr, ULONG Seq_t_ptr, ULONG Late_flg);    // JOINT.H; advances the motion sequencer one frame
extern UCHAR Root_ck();    // unprototyped: retail passes Mode without narrowing
extern VOID Rot_neck_em(ENEMY_WORK* pPm, SHORT Cdir_y);    // EM_SUB.H; tracks another enemy's neck joint
extern VOID Em_seq_sound(ENEMY_WORK* pEm);                 // EM_SUB.H; plays the sound effect encoded in the current animation frame
extern VOID Sca_ck_em(ENEMY_WORK* pEm, ULONG Sc_id);       // OBA.H; collision against the room's SCA (static collision) data
extern VOID Spl_Scenario();                                // SPL_SCE.H; runs a sub-player enemy's scenario step
extern UCHAR Guide_check();    // ROOT_CK.C; unprototyped: retail passes the long coordinates unnarrowed
extern VOID MulLMatrix(MATRIX* lwm, MATRIX* klwm, MATRIX* nlm);    // MD_SUB.C; used by Em10_ude_down
/*
    advances the motion one frame without posing the parts, returning 1 at
    the end of the cycle; used in place of Joint_move where no parts update
    is needed
 */
extern ULONG Joint_move_skip(ENEMY_WORK* pEm, ULONG Seq_t_ptr);
extern VOID Pad_vib_set0();        // Dual Shock vibration; unprototyped, retail passes ints unnarrowed
extern VOID Pad_vib_set1();        // Dual Shock vibration; unprototyped, retail passes ints unnarrowed
extern VOID Pad_vib_fade_set();    // Dual Shock vibration; unprototyped, retail passes ints unnarrowed

/*
    per-frame update: aims at the current target (player or a linked enemy,
    gated by a guide check), runs neck tracking, ticks the cooldown/damage
    timers, dispatches to the current routine, drives arm-lowering and
    underwater sounds, then updates audio and the scale/collision checks
 */
VOID EM_MAIN(ENEMY_WORK* pEm);

/*
    sets up a freshly spawned zombie: rolls life from the difficulty tables,
    inits damage/attack hitboxes and per-enemy fields, special-cases several
    sub-types for starting pose/routine/stats, and registers the
    player-damage/death callbacks
 */
static VOID Em10_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    dispatches to one of the two movement-type handlers based on the low
    bits of Type
 */
static VOID Em10_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs the branch-check and step handler for movement type 0 (idle/patrol
    walk), indexed by the current sub-routine
 */
static VOID Em10_Move_type00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs the branch-check and step handler for movement type 1
    (player-chasing walk), indexed by the current sub-routine
 */
static VOID Em10_Move_type01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    switches to the attack routine when the player is close and visible,
    and randomly to the turn/alert routine when nearby in certain rooms
 */
static VOID Em10_mv00_br(ENEMY_WORK* pEm);

/*
    idle patrol walk: picks a random idle pose and wander duration, plays
    footstep/moan sounds, walks to a random destination, then loops;
    switches to the attack routine if the player closes in
 */
static VOID Em10_mv00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    plays the enemy SE whose number is in the sequence word's top nibble,
    when the 0x8000000 flag is set and the number is 0 or 1; called from
    Em10_mv01's slow-walk step
 */
static VOID func_801016C8(ENEMY_WORK* pEm);

/*
    turns to face a nearby scent/sound source or an out-of-sight player,
    reacts to scare triggers, lunges into a bite when close and facing the
    player, and grabs a downed player when adjacent
 */
static VOID Em10_mv01_br(ENEMY_WORK* pEm);

/*
    player-chasing walk: periodically changes heading via a randomized walk
    table, steers toward the player (closing faster at short range),
    occasionally plays growl/moan sounds, and switches between walk and
    lunge/grope animation by type
 */
static VOID Em10_mv01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    checks distance/facing to trigger a lunge or bite, starts a pursuit
    when the player changes floor, and switches to a scripted death pose
    at the despawn life value
 */
static VOID Em10_mv02_br(ENEMY_WORK* pEm);

/*
    idle swaying loop: picks a random sway direction/duration, advances the
    walk animation and foot movement, periodically groans, drains its own
    life while a scenario flag is set (triggering scripted death at zero),
    and times out back to the previous move
 */
static VOID Em10_mv02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// empty; no transition logic
static VOID Em10_mv03_br(ENEMY_WORK* pEm);

/*
    grab-and-bite attack: locks the player into a matching animation,
    applies bite damage on the right frame (optionally tearing an arm or
    knocking the player down), plays its own hit reaction and fall, then
    gets back up (scenario chance) or attacks a nearby ally while down
 */
static VOID Em10_mv03(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// switches to the attack move and marks the player hit when close enough and facing them
static VOID Em10_mv04_br(ENEMY_WORK* pEm);

/*
    charging run: sets an initial run timer, periodically re-aims toward
    the destination, and advances the running animation/movement each
    frame
 */
static VOID Em10_mv04(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// empty; no transition logic
static VOID Em10_mv05_br(ENEMY_WORK* pEm);

// empty; does nothing while active
static VOID Em10_mv05(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// empty; no transition logic
static VOID Em10_mv06_br(ENEMY_WORK* pEm);

/*
    knocked-down recovery: falls into a left/right lying pose, holds it
    while the hitbox shrinks, groans partway through getting up, grows
    the hitbox back, and flags recovery complete once the stand-up
    animation ends
 */
static VOID Em10_mv06(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// empty; no transition logic
static VOID Em10_mv07_br(ENEMY_WORK* pEm);

/*
    stand-and-attack lurch: picks one of two lurch animations, plays an
    attack sound, raises neck-tracking and damage flags during the swing,
    then clears them and returns to idle
 */
static VOID Em10_mv07(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// empty; no transition logic
static VOID Em10_mv08_br(ENEMY_WORK* pEm);

/*
    grab-and-bite: faces and locks onto the player, plays the bite/grab
    sound and raises the damage flag during the animation, then returns
    to normal AI and marks the attack finished
 */
static VOID Em10_mv08(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    triggers the attack routine and marks the player hit when close,
    facing, and on the same floor, and the player isn't already
    invulnerable
 */
static VOID Em10_mv09_br(ENEMY_WORK* pEm);

// brief transitional step: picks its motion and immediately advances to the next sub-state
static VOID Em10_mv09(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// empty; no transition logic
static VOID Em10_mv0a_br(ENEMY_WORK* pEm);

/*
    walk/stagger loop: picks a random walk animation, plays
    footstep/arm-swing effects while walking, loops, then recovers, drifts
    toward the player at a crawl, and resets to walk again
 */
static VOID Em10_mv0a(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// empty; no transition logic
static VOID Em10_mv0b_br(ENEMY_WORK* pEm);

/*
    lurching charge: picks a stagger animation and initial speed by
    stance, accelerates then decelerates, occasionally groans, and on
    decay switches into an attack lunge with matching flags, resetting
    its stance counter
 */
static VOID Em10_mv0b(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// empty; no interrupt behavior
static VOID Em10_mv0c_br(ENEMY_WORK* pEm);

/*
    wander/sniff: turns to a random heading and walks there, plays an idle
    shuffle for a random duration facing the room's default direction,
    then returns to the normal walk state
 */
static VOID Em10_mv0c(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// empty; no interrupt behavior
static VOID Em10_mv0d_br(ENEMY_WORK* pEm);

/*
    lunge attack: re-aims speed at the player, plays an attack sound, sets
    damage/grapple flags; once the lunge ends, lands the hit and knocks
    the player down if close and undamaged, then moves to recovery
 */
static VOID Em10_mv0d(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    triggers the bite and marks the player hit when in range,
    unobstructed, and turning left or right during the grab hold
 */
static VOID Em10_mv0e_br(ENEMY_WORK* pEm);

/*
    grab-and-hold: approaches and locks onto the player, tracks them
    while holding, plays the bite animation while tracking position, and
    releases back to normal movement once the hold animation or duration
    ends
 */
static VOID Em10_mv0e(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// empty; no interrupt behavior
static VOID Em10_mv0f_br(ENEMY_WORK* pEm);

/*
    initializes a freshly spawned zombie: resets damage/death/timer
    counters, rolls a starting life and idle animation, sets up its
    attack hitbox, applies model-specific position/texture tweaks for
    certain variants, and resets every part's transform/visibility to
    its default pose
 */
static VOID Em10_mv0f(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// empty; no interrupt behavior
static VOID Em10_mv10_br(ENEMY_WORK* pEm);

/*
    head-pop death effect: spawns the gib effect and sound at the head on
    a specific frame, then transitions to the death/disposal routine once
    the animation ends
 */
static VOID Em10_mv10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// empty; placeholder
static VOID Em10_mv11_br(ENEMY_WORK* pEm);

/*
    lurching advance to the target room node: starts the joint move and
    switches state once it finishes, then keeps tracking the node, clears
    damage/timer flags and resets the attack routine on arrival, applying
    horizontal speed throughout
 */
static VOID Em10_mv11(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    top-level hit reaction: clears the player's grab if this zombie held
    them, routes to the burning/drowned handler or a flinch/stagger
    reaction by flag, triggers fire/bleed/head/arm effects by damage
    sub-type, then hands off to the per-damage-stage table indexed by
    damage count
 */
static VOID Em10_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    flinch/stagger: plays a groan and blood-spray effect, rocks the torso
    with a short recoil animation, then on settling randomly picks the
    next action (chase, attack, wander, or idle) by distance and a random
    roll
 */
static VOID Em10_dm00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    heavier knockback: shoves the zombie back with a blood burst,
    optionally ignites it or tears an arm by damage sub-type, then
    recovers into chase, attack, or wander once the knockback settles
 */
static VOID Em10_dm01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    sets the burning flag, spawns randomly placed fire-particle effects
    across the body, and darkens the parts' colors to a charred palette
    (skipped for one zombie variant)
 */
static VOID Em10_Firedm(ENEMY_WORK* pEm);

/*
    applies the gut-exposed look: sets the status flags, recolors the
    torso/head to a bloodied tone, and spawns matching gore effects where
    the parts exist
 */
static VOID Em10_Ryudm(ENEMY_WORK* pEm);

/*
    applies the torn-arm look: spawns a blood-spray effect at the body
    and arm (if present), then recolors the torso/limb parts darker
 */
static VOID Em10_Tudm(ENEMY_WORK* pEm);

// fires a burst of randomly offset blood-splatter particles around the body and limbs
static VOID Em10_Spdm(ENEMY_WORK* pEm);

/*
    death entry: picks the drowning/underwater/falling handler when
    applicable, otherwise plays the death animation and falling-corpse
    physics, spawns blood/debris effects, sets the dead state, and on
    settling resets the corpse's pose/size/collision and switches to the
    lying-dead state
 */
static VOID Em10_dm02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    light-hit reaction: picks a stagger/flinch motion by hit direction,
    plays it through the joint-move stepper, then returns to normal AI
 */
static VOID Em10_dm03(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    arm-bite reaction: swings the bitten limb toward the player via
    matrix rotation, plays an impact sound and a blood effect, settles
    the limb, then returns to normal AI with either outcome branch
 */
static VOID Em10_dm04(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    knockdown reaction: spawns blood-splatter effects (optionally from
    several parts), marks it as freshly killed-looking, plays the fall,
    then either finishes it off (1 HP, crawling state) or lets it
    recover, by water/status and a random roll
 */
static VOID Em10_dm05(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    down-hit reaction: spawns a blood effect, plays a get-up/reaction
    motion, and triggers the matching damage-type side effect (fire, dog,
    or poison) before returning to normal behavior
 */
static VOID Em10_dm06(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    impaled reaction: spawns a blood burst (plus gore if life hit zero),
    applies the matching fire/dog/poison reaction, rotates off the
    impaling object in two phases, restores the hitbox, then hands off
    per the scenario table
 */
static VOID Em10_dm07(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// plays one of eight random stagger/flinch reaction motions, then returns to normal AI
static VOID Em10_dm08(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    top-level death entry: records the kill once, releases the player if
    grabbed, hides now-irrelevant parts, then dispatches to the
    decapitated, underwater, or on-fire handler, or the per-damage-type
    death table by attack type and level
 */
static VOID Em10_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    falling-dead: picks one of two fall motions (a flag can force one),
    spawns a blood effect, plays the matching damage-type reaction,
    occasionally spawns extra blood mid-fall, and on settling either
    stays down or revives into the crawling state on a random chance
 */
static VOID Em10_die00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    falling-dead variant: spawns a blood effect, plays the matching
    damage-type reaction (a flag can suppress the dog reaction), and
    stays down once the fall finishes
 */
static VOID Em10_die01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    knockback/explosive death: on a chance (by attack type) defers to
    the blown-apart handler; otherwise applies the damage reaction,
    launches the body back with a direction-dependent fall, and triggers
    clustered blood/gore effects (some parts randomly suppressed)
 */
static VOID Em10_die02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    50/50 death: either plays a fall animation and head-gib effect into a
    corpse, or shambles toward its destination for a random delay before
    collapsing
 */
static VOID Em10_die03(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    sprays blood outward from the body (reduced if killed while attached
    to another enemy), sets a fall based on facing, and skids to a stop
    as speed decays
 */
static VOID Em10_die04(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    picks a fall motion and blood effect by move-step count and damage
    type (fire, acid, headshot/explosive, or special weapon), then either
    keeps the corpse moving or settles it depending on floor support
 */
static VOID Em10_die05(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// dispatches to the current scripted sub-state via Em10_sce, indexed by Routine_1
static VOID Em10_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// plays a basic walk motion and keeps its feet aligned to the player
static VOID Em10_sce00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// walks to its scripted destination, applying pathfinding and matching speed/animation to the movement
static VOID Em10_sce01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    scripted two-enemy approach: closes on a linked enemy with
    sound/animation, then hands that target over to a linked grab/bite
    sequence once close
 */
static VOID Em10_sce02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    scripted approach to a linked enemy: plays a random idle/attack
    motion once in range, occasionally emitting a particle effect on an
    animation flag
 */
static VOID Em10_sce03(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// plays a fixed fall motion with a head-gib blood effect and settles into a corpse
static VOID Em10_sce04(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    post-death corpse state: marks the enemy dead, clears life, grows
    its shadow, and either collapses immediately or runs a brief
    stagger/twitch sequence (Routine_1) before coming to rest
 */
static VOID Em10_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    dispatches to the current player-damage reaction via Pldamege_Em10_tbl,
    then triggers a water-splash effect roughly every 16 frames while
    near the surface
 */
VOID PLDAMEGE_EM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    basic bite reaction: faces the player, plays the hit motion, spawns
    blood-spray partway through, briefly flags nearby enemies as struck,
    then clears the damage state and re-enables movement
 */
static VOID Em10_pldm00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// empty; no distinct bite animation for this Routine_1 value
static VOID Em10_pldm01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    two-part bite reaction: turns to the player, plays a longer hit
    motion with two blood-spray stages, falls into a shared recovery
    loop (optionally a stagger first), then clears the damage state
 */
static VOID Em10_pldm02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// dispatches to the current death-animation state via Pldie_Em10_tbl, then plays a water-splash effect near the surface
VOID PLDIE_EM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    death-by-bite: sets the death motion, triggers a vibration pattern
    for the bite impact, and spawns blood-spray at two points as the
    body collapses
 */
static VOID Em10_pldie00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    crawling/dragging walk: steps through a small state machine
    alternating stride animations with idle pauses, advances along its
    facing each step, manages an attached shadow, and recomputes the
    world matrix/ground height when not mid-stride
 */
static VOID Em10_Kahannsin_walk(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    severed-head physics: applies gravity/spin, checks ground/wall
    collisions, bounces or reverses velocity on impact, spawns blood on
    each bounce, and removes the head once it stops or gets stuck in
    geometry
 */
static VOID Em10_Kubigoro(ENEMY_WORK* pEm);

// spawns a ring of water-splash particle effects around the zombie, offset in several directions around its facing
static VOID Em10_water(ENEMY_WORK* pEm);

/*
    torn-arm sequence: detaches one arm (parts 9..11 or 12..14, by
    Free[0x25]), attaches it to the player's body matrix for about 60
    frames while trailing blood, then releases it to tumble under simple
    physics
 */
static VOID Em10_ude_down(ENEMY_WORK* pEm);

#endif      // EM10_H
