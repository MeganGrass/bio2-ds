/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\EM2E.H
 */
#ifndef EM2E_H
#define EM2E_H

#include "DEF\TYPES.H"
#include "MAIN.H"
#include "EM_SUB.H"
#include "PLAYER.H"
#include "ROOM.H"

#ifdef OVL_31
#define EM_MAIN      Em22e            // overlay 0x31's entry point
#define PLDAMEGE_EM  Pldamage_Em22e   // overlay 0x31's player-damage callback
#define PLDIE_EM     Pldie_Em22e      // overlay 0x31's player-death callback
#else
#define EM_MAIN      Em12e            // overlay 0x13's entry point
#define PLDAMEGE_EM  Pldamage_Em12e   // overlay 0x13's player-damage callback
#define PLDIE_EM     Pldie_Em12e      // overlay 0x13's player-death callback
#endif

#define Cdir_ck ((LONG (*)())Cdir_ck)            // EM_SUB.H's prototype narrows this to UCHAR
#define Rot_neck_em ((CODE_PTR)Rot_neck_em)      // EM_SUB.H's prototype narrows this call's return
#define Goto00_ck ((LONG (*)())Goto00_ck)        // EM_SUB.H's prototype narrows this to UCHAR
#define Rnd ((LONG (*)())Rnd)                    // EM_SUB.H's prototype narrows this to UCHAR

// functions owned elsewhere
extern VOID Pad_vib_set0(LONG Time, LONG Attr);                                               // starts a single vibration pulse
extern VOID Pad_vib_set1(LONG Time, LONG Power, LONG Attr);                                   // starts a vibration pulse at a given power
extern VOID Pad_vib_fade_set(LONG Time, LONG Pow_st, LONG Pow_ed, LONG Attr);                 // starts a vibration pulse that fades between two power levels
extern ENEMY_WORK *Set_enemy_work(UCHAR Id);                                                  // allocates and initialises a new enemy work slot
extern ULONG Spl_life_down(ENEMY_WORK *pEm, LONG Down_life, ULONG Mode);                      // applies damage to a twin's sub-player enemy
extern ULONG Joint_move(ENEMY_WORK *pEm, ULONG Kan_t_ptr, ULONG Seq_t_ptr, ULONG Late_flg);   // advances the joint animation, returns nonzero at sequence end
extern ULONG Flg_ck(ULONG* p, ULONG x);                                                       // tests a bit in a scenario flag word

/*
    this overlay's own entry point
*/
VOID EM_MAIN(ENEMY_WORK *pEm);

/*
    clears per-instance state and sets up life, hands and the initial move table for a new Ivy
*/
static VOID Em2e_Init(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    per-frame think: runs the current movement routine, rotates the neck and updates the flower bloom
*/
static VOID Em2e_Move(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    idle routine: raises up from rest, then waits for the target to come close before standing
*/
static VOID Em2e_Mv_taiki(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    switches to the gas-death or open-mouth routine once the fire death counter saturates
*/
static VOID Fire_die_ck(ENEMY_WORK *pEm);

/*
    walk routine: paths toward the target, then settles and re-paths on a timer
*/
static VOID Em2e_Mv_walk(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    shared walk tail: checks for a grab or an attack opportunity once close enough
*/
static VOID Mv_walk00(ENEMY_WORK *pEm);

/*
    chooses the next attack routine (neck grab, catch, bite or poison) based on range and state
*/
static VOID Em2e_atck_ck(ENEMY_WORK *pEm);

/*
    reverse routine: dispatches to the lean-back or spin-around sub-routine
*/
static VOID Em2e_Mv_reverse(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    leans away from the target, then settles back once the lean animation ends
*/
static VOID Em2e_Mv_rev00(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    flips the facing side and clears the attack cooldowns after a reversal
*/
static VOID Mv_rev00_0(ENEMY_WORK *pEm);

/*
    spins to face the other way, then runs the shared reversal finish
*/
static VOID Em2e_Mv_rev10(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    turns in place toward the target by a timed rotation, then resumes walking
*/
static VOID Em2e_Mv_turn(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    struck routine: dispatches to the current hit-reaction sub-routine, then checks for fire death
*/
static VOID Em2e_Mv_struck(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    enters the hit-reaction animation and stops in place
*/
static VOID Em2e_Mv_struck000(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    arm-swing hit reaction: paths toward the target and checks for an arm hit each swing
*/
static VOID Em2e_Mv_struck001(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    rolls fresh attack cooldowns and returns to walking once a hit reaction ends
*/
static VOID Mv_struck001_0(ENEMY_WORK *pEm);

/*
    lunging hit reaction: advances until the lunge animation ends, then checks for an arm hit
*/
static VOID Em2e_Mv_struck002(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    poison routine: dispatches to the current poison-breath sub-routine
*/
static VOID Em2e_Mv_poison(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    sets up the poison-breath animation, skipping the charge phase if no flower is attached
*/
static VOID Em2e_Mv_poison00(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    grows the attached flower, then fires the poison cloud once the charge animation signals
*/
static VOID Em2e_Mv_poison10(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    same growth-then-fire sequence as Em2e_Mv_poison10, for the case with no flower yet attached
*/
static VOID Em2e_Mv_poison20(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    rolls the poison cooldown and returns to walking after the poison cloud is released
*/
static VOID Em2e_Mv_poison30(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    neck-grab routine: dispatches to the current neck-grab sub-routine, then locks out other attacks
*/
static VOID Em2e_Mv_neck(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    drags the grabbed player along until they are both close and facing, then begins the finisher
*/
static VOID Em2e_Mv_neck00(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    plays the neck-grab finisher animation and vibration cues
*/
static VOID Em2e_Mv_neck10(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    plays the neck snap, applies its damage and blood effects, then starts the flower regrowing
*/
static VOID Em2e_Mv_neck20(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    mouth-open routine: opens the mouth, drops occasional blood, then returns to combat once it closes
*/
static VOID Em2e_Mv_open(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    fall routine: dispatches to the current fall sub-routine, then locks out other attacks
*/
static VOID Em2e_Mv_fall(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    enters the fall, choosing to land soon or wait depending on range and target state
*/
static VOID Em2e_Mv_fall00(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    free-falls under gravity until the enemy reaches the ground
*/
static VOID Em2e_Mv_fall10(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    plays the landing and recovery animation after a fall
*/
static VOID Em2e_Mv_fall20(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    gas-cloud routine: breathes an expanding and contracting gas cloud
*/
static VOID Em2e_Mv_gas(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    catch routine: dispatches to the current catch sub-routine, then locks out other attacks
*/
static VOID Em2e_Mv_catch(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    grabs the player into the catch hold
*/
static VOID Em2e_Mv_catch00(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    holds the player and periodically bites, applying damage until the hold ends
*/
static VOID Em2e_Mv_catch10(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    releases the player from the catch hold and resumes walking
*/
static VOID Em2e_Mv_catch20(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    move routine: dispatches to its two sub-routines
*/
static VOID func_801030DC(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    move sub-routine: waits for a scenario flag before continuing
*/
static VOID func_80103118(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    move sub-routine: plays a timed animation, then an idle loop until a scenario trigger
*/
static VOID func_8010319C(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    damage dispatch: runs the damage-type routine, then updates neck rotation and flower bloom
*/
static VOID Em2e_Damage(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    normal hit reaction: plays a blood mark, a hit sound, and resumes the interrupted routine
*/
static VOID Em2e_dmg_nml(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    fatal-class hit reaction: knocks back before resuming the interrupted routine
*/
static VOID Em2e_dmg_ftl(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    combo hit reaction: plays combo blood marks and a hit sound
*/
static VOID Em2e_dmg_combo(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    grab-vulnerable hit reaction: plays a head blood mark, then the normal hit reaction
*/
static VOID Em2e_dmg_gnml(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    scatters a run of fire-mark blood effects starting from a random table offset
*/
static VOID Set_dmg_fire(ENEMY_WORK *pEm, ULONG type, LONG max);

/*
    fire hit reaction: adds fire marks, then the normal hit reaction
*/
static VOID Em2e_dmg_fire(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    acid hit reaction: the normal hit reaction, plus a hand request and fire marks
*/
static VOID Em2e_dmg_H2SO4(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    electric hit reaction: sparking blood marks, a shock timer, then the normal hit reaction
*/
static VOID Em2e_dmg_spark(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    second fire hit reaction: adds fire marks once per cooldown, then the normal hit reaction
*/
static VOID Em2e_dmg_fire2(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    death dispatch: runs the death-type routine, rotates the neck, then marks the enemy dead
*/
static VOID Em2e_Die(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    normal death: enters the death pose, then plays its ending animation
*/
static VOID Em2e_Die_nml(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    enters the death pose and clears any pending twin-enemy grab state
*/
static VOID Em2e_Die_nml00(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    plays the death pose's animation out to its final hand-position signal
*/
static VOID Em2e_Die_nml10(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    marks a run of parts as breakable debris with an outward launch velocity
*/
static VOID Break_parts(ENEMY_WORK *pEm, ULONG st, ULONG ed);

/*
    fatal-class death: the normal death pose, plus a blood mark and breaking parts
*/
static VOID Em2e_Die_ftl(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    grab-vulnerable death: the shared gnml death body, plus a hand request
*/
static VOID Em2e_Die_gnml(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    shared death body for the grab-vulnerable deaths: the normal death pose, a blood mark and breaking parts
*/
static VOID func_80103E78(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    fire death: burns with fire marks, fading its color, with a longer fade when already sick
*/
static VOID Em2e_Die_fire(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    acid death: the normal death pose, a hand request, fire marks and a color change on all parts
*/
static VOID Em2e_Die_H2SO4(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    electric death: the normal death pose, sparking blood marks and a color change on all parts
*/
static VOID Em2e_Die_spark(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    fades every part's color toward black by one step
*/
static VOID Pcolor_dec(ENEMY_WORK *pEm);

/*
    second grab-vulnerable death: the shared gnml death body, plus a random choice of parts to break
*/
static VOID func_801042AC(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    scenario routine: no-op
*/
static VOID Em2e_Scenario(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    player-damage callback: dispatches to the current damage-to-player sub-routine
*/
VOID PLDAMEGE_EM(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    damages the player with an impaling lunge whose offset eases toward the target
*/
static VOID Em2e_Pl_dmg00(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    damages the player with a slower lunge, then applies a hit effect partway through
*/
static VOID Em2e_Pl_dmg10(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    damages the player by flinging them away along the enemy's facing direction
*/
static VOID Em2e_Pl_dmg20(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    player-death callback: dispatches to the current death-of-player sub-routine
*/
static VOID PLDIE_EM(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    plays the player's death-by-impale animation
*/
static VOID Em2e_Pl_die00(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    plays the player's death-by-lunge animation in two timed phases
*/
static VOID Em2e_Pl_die10(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    plays the player's death-by-fling animation
*/
static VOID Em2e_Pl_die20(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    dead-state think: clears the fire death counter and moves the shadow
*/
static VOID Em2e_Dead(ENEMY_WORK *pEm, ULONG Kan, ULONG Seq);

/*
    grows the dead enemy's shadow for a short time after death
*/
static VOID Em2e_kage_move(ENEMY_WORK *pEm);

/*
    flower think: dispatches to the current flower growth-state sub-routine
*/
static VOID Em2e_Move_flower(ENEMY_WORK *pEm);

/*
    flower state with no growth: does nothing
*/
static VOID Em2e_Mv_flower00(ENEMY_WORK *pEm, EM2E_FREE *pFp);

/*
    grows the flower bloom rate toward fully open
*/
static VOID Em2e_Mv_flower10(ENEMY_WORK *pEm, EM2E_FREE *pFp);

/*
    shrinks the flower bloom rate back toward closed, then clears the bloom flag
*/
static VOID Em2e_Mv_flower20(ENEMY_WORK *pEm, EM2E_FREE *pFp);

/*
    picks the nearer player or twin enemy as this enemy's current target
*/
static PLAYER_WORK *Get_target_pl(ENEMY_WORK *pEm);

/*
    applies an arm hit's damage to one target if it is within range and eligible
*/
static LONG Arm_ck_main(ENEMY_WORK *pEm, PLAYER_WORK *pTg, ULONG No, LONG R);

/*
    checks every arm hit box against both players, applying damage on the first hit found
*/
static LONG Arm_hit_ck(ENEMY_WORK *pEm);

/*
    puts the player into their hit-by-enemy reaction state
*/
static VOID Em2e_Pl_to_dmg(PLAYER_WORK *pPl, UCHAR dir);

/*
    puts the player into their killed-by-enemy state
*/
static VOID Em2e_Pl_to_die(PLAYER_WORK *pPl);

/*
    orients the three flower parts' petals by the current bloom rate
*/
static VOID Set_flower(ENEMY_WORK *pEm);

/*
    switches to the mouth-open routine once life drops below half, if eligible
*/
static ULONG Head_open_ck(ENEMY_WORK *pEm);

/*
    starts a hand swipe at the target once in range and off cooldown
*/
static ULONG Hand_atck_ck(ENEMY_WORK *pEm);

/*
    spawns a blood or damage effect of the given type at a body part
*/
static VOID Set_blood(ENEMY_WORK *pEm, UCHAR parts, UCHAR type);

/*
    cuts off one of the attached hand enemies by its slot id, if not already gone
*/
static LONG Cut_hand(ENEMY_WORK *pEm, ULONG Id);

/*
    tests whether a body part's position is within range of either player's hit check
*/
static LONG Ck_schit_parts(ENEMY_WORK *pEm, ULONG no, LONG r);

/*
    turns the enemy toward a destination, compensating for the current facing reversal
*/
static SHORT Em2e_goto00_ck(ENEMY_WORK *pEm, LONG dx, LONG dz, SHORT rot);

/*
    rebuilds the composed world matrices for this enemy's body-part chain
*/
static VOID Get_workm(ENEMY_WORK *pEm);

/*
    places the enemy at a fixed offset from the twin enemy currently holding it
*/
static VOID Catch_pos_set(ENEMY_WORK *pEm, ENEMY_WORK *pTg, LONG Ofs);

/*
    turns the enemy to face the player from a given body part's position, returning the distance
*/
static SHORT Parts_to_pl(ENEMY_WORK* pEm, ULONG No, SHORT Rot, LONG* Dist);

/*
    obstacle check variant used while this enemy must not be pushed by other enemies
*/
static VOID Oba_ck_em2e(ENEMY_WORK *pEm);

#endif // EM2E_H
