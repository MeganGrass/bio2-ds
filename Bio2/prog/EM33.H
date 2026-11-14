/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\EM33.H
 */
#ifndef EM33_H
#define EM33_H

#include "DEF\TYPES.H"
#include "MAIN.H"
#include "ROOM.H"
#include "DEF\FLAG.H"


#ifdef OVL_35
#define Em133           Em233
#define Pldamage_Em133  Pldamage_Em233
#define Pldie_Em133     Pldie_Em233
#endif

#define Direction_ck    ((LONG (*)())Direction_ck) // narrower redeclare than EM_SUB.H's
#define Cdir_ck         ((LONG (*)())Cdir_ck)       // narrower redeclare than EM_SUB.H's
#define Rnd             ((LONG (*)())Rnd)           // narrower redeclare than EM_SUB.H's

extern ULONG Joint_move();                              // advances the model/animation joint state for Kan/Seq
extern VOID Rot_neck_em(ENEMY_WORK* pPm, SHORT Cdir_y);  // rotates the neck joint toward Cdir_y
extern VOID Pad_vib_set0();     // Dual Shock vibration: single pulse
extern VOID Pad_vib_set1();     // Dual Shock vibration: pulse with strength/duration
extern VOID Pad_vib_fade_set(); // Dual Shock vibration: fading pulse

/*
    enemy 33 overlay's single per-slot entry point
 */
VOID Em133(ENEMY_WORK* pEm);

/*
    dispatches on Routine_0 to the move/damage/die/scenario/dead handler below
 */
static VOID Em33_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs the current move handler and the jump/turn/attack timers that gate it
 */
static VOID Em33_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    dispatches on Routine_1 to the tojo sub-handlers below
 */
static VOID Em33_Mv_tojo(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    starts the tojo entrance pose, clearing the Free work and growing the body
 */
static VOID Em33_Mv_tojo00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    walks the entrance in, switching to Routine_2 once the scenario flag advances
 */
static VOID Em33_Mv_tojo10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    checks whether the move distance clears the given rate, scaled by difficulty
 */
static ULONG Mv_tojo20_0(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, SHORT Rate);

/*
    fades the arm texture offsets toward the current timer value
 */
static VOID Mv_tojo20_1(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    staged growth/opening sequence that exposes the heart core
 */
static VOID Em33_Mv_tojo20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    finishes the tojo entrance and clears the markers it set
 */
static VOID Em33_Mv_tojo30(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    idle state; waits for the player to come into range before attacking
 */
static VOID Em33_Mv_taiki(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    walk toward the player, turning and attacking when close enough
 */
static VOID Em33_Mv_walk(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    checks whether an attack move should start, from distance and facing
 */
static LONG Mv_atck_ck(ENEMY_WORK* pEm);

/*
    turns to face the player before attacking
 */
static VOID Em33_Mv_turn(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    checks whether to start turning toward the player
 */
static VOID Mv_turn_ck(ENEMY_WORK* pEm);

/*
    dispatches on Routine_1 to the atck sub-handlers below
 */
static VOID Em33_Mv_atck(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    starts an arm attack, picking the attacking arm by turn direction to the player
 */
static VOID Em33_Mv_atck00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs the attack swing and checks the arm hit against the player
 */
static VOID Em33_Mv_atck10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    checks and applies the arm-spark hit against the player
 */
static LONG Arm_spark_ck(ENEMY_WORK* pEm, UCHAR no);

/*
    finishing stage of the arm attack, resets the attack cooldown
 */
static VOID Em33_Mv_atck20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    forces a return to idle once the player is dead
 */
static VOID Mv_kill_ck(ENEMY_WORK* pEm);

/*
    dispatches on Routine_1 to the combo sub-handlers below
 */
static VOID Em33_Mv_combo(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    starts the combo attack, turning to face the player
 */
static VOID Em33_Mv_combo00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs the combo swing, checking each arm hit against the player in turn
 */
static VOID Em33_Mv_combo10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    finishing stage of the combo attack
 */
static VOID Em33_Mv_combo20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    dispatches on Routine_1 to the critical sub-handlers below
 */
static VOID Em33_Mv_critical(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    grabs the player and either breaks the grab or applies the kill/damage hit
 */
static VOID Em33_Mv_critical00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    holds the grabbed player bound to the enemy while it plays the critical move
 */
static VOID Em33_Mv_critical10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    throws the grabbed player off and returns to idle
 */
static VOID Em33_Mv_critical20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    dispatches on Routine_1 to the jump sub-handlers below
 */
static VOID Em33_Mv_jump(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    starts a scripted jump toward the fixed scenario landing point
 */
static VOID Em33_Mv_jump00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    wind-up stage before the jump, timed by distance to the player
 */
static VOID Em33_Mv_jump10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs the jump arc toward the guide area and attacks on landing
 */
static VOID Em33_Mv_jump20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    checks the jump landing/attack condition selected by Type
 */
static LONG jump_ck_main(ENEMY_WORK* pEm, LONG Type);

/*
    checks whether to start a jump attack
 */
static VOID Mv_jump_ck(ENEMY_WORK* pEm);

/*
    staggers away from the player
 */
static VOID Em33_Mv_yoro(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    threatens the player without attacking
 */
static VOID Em33_Mv_ikaku(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    dispatches on Damage_no to the dmg sub-handlers below
 */
static VOID Em33_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    applies the hit effects for a normal-damage reaction and checks the stagger/down thresholds
 */
static VOID Em33_dmg_nml00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    plays the normal-damage recoil and returns to the saved move once it ends
 */
static VOID Em33_dmg_nml10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    normal damage reaction
 */
static VOID Em33_dmg_nml(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    magnum damage reaction
 */
static VOID Em33_dmg_mag(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    combo-weapon damage reaction
 */
static VOID Em33_dmg_combo(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    fire damage reaction
 */
static VOID Em33_dmg_fire(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    acid (H2SO4) damage reaction
 */
static VOID Em33_dmg_H2SO4(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    electric spark damage reaction
 */
static VOID Em33_dmg_spark(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    applies the magnum damage knockback/stagger shared by the dmg handlers
 */
static VOID Em33_magdmg(ENEMY_WORK* pEm);

/*
    rotates the enemy toward its death-fall direction
 */
static LONG Die_move_rot(ENEMY_WORK* pEm, SHORT rot);

/*
    death sequence
 */
static VOID Em33_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    dispatches on Routine_2 to the scripted scenario sub-handlers below
 */
static VOID Em33_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    scripted stage 0; holds the intro pose until the scenario script advances
 */
static VOID Em33_sce00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    scripted stage 1; drops the enemy onto the ground and shakes the screen on landing
 */
static VOID Em33_sce10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    scripted stage 2; walks in and applies the arm hit against the player
 */
static VOID Em33_sce20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    scripted stage 3; jumps away and lands to end the scene
 */
static VOID Em33_sce30(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    scripted stage 4; holds position until the scenario flag marks it complete
 */
static VOID Em33_sce40(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    applies combo-weapon damage from the player's attack
 */
VOID Pldamage_Em133(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    reels the enemy back from the player's push attack
 */
static VOID Em33_pldmg_push(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    plays the enemy's reaction to a combo weapon hit, selected by Routine_1
 */
static VOID Em33_pldmg_combo1(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    kills the enemy from the player's attack
 */
VOID Pldie_Em133(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    dead state; runs after the death sequence finishes
 */
static VOID Em33_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    dispatches on Core_rno0 to the core sub-handlers below
 */
static VOID Em33_Mv_core(ENEMY_WORK* pEm, EM33_FREE* pFp);

/*
    tilts the core up then down while turning the horizontal aim toward the player
 */
static VOID Em33_Mv_core00(ENEMY_WORK* pEm, EM33_FREE* pFp);

/*
    jitters the core's aim by a random offset while idle
 */
static VOID Em33_Mv_core10(ENEMY_WORK* pEm, EM33_FREE* pFp);

/*
    animates the core's exposure scale up then back down, then returns to the default core state
 */
static VOID Em33_Mv_core20(ENEMY_WORK* pEm, EM33_FREE* pFp);

/*
    checks the core's vertical offset against Add
 */
static LONG Ck_core_tate(SHORT Add);

/*
    checks the core's horizontal offset against Add
 */
static LONG Ck_core_yoko(SHORT Add);

/*
    moves the exposed heart core and its hit reaction
 */
static VOID Em33_Mv_heart(ENEMY_WORK* pEm, EM33_FREE* pFp);

/*
    spawns a blood sprite at the given body part
 */
static VOID Set_blood(ENEMY_WORK* pEm, UCHAR parts, UCHAR type);

/*
    applies the enemy's melee attack to the player, facing dir
 */
static VOID Em33_Pl_to_dmg(UCHAR dir);

/*
    applies a damage reaction to the player bound to this enemy's animation
 */
static VOID Em33_Pl_to_dmg2(ENEMY_WORK* pEm, UCHAR Type, UCHAR Dir);

/*
    kills the player from the enemy's attack
 */
static VOID Em33_Pl_to_die(VOID);

/*
    checks whether the enemy's arm touches the player
 */
static LONG Arm_touch_ck(ENEMY_WORK* pEm, ULONG Type);

/*
    checks and applies the arm attack against the player
 */
static LONG Arm_atck_ck(ENEMY_WORK* pEm, ULONG Type);

/*
    checks and applies a combo attack against the player
 */
static LONG Combo_atck_ck(ENEMY_WORK* pEm, ULONG Type);

/*
    checks a scripted hit against the player at distance r
 */
static LONG Ck_schit(ENEMY_WORK* pEm, ULONG no, LONG r);

/*
    moves the core melee part to track the player
 */
static VOID Em33_core_me_mv(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    applies Rate to the given parts/offset texture animation
 */
static VOID Set_sabun(ENEMY_WORK* pEm, ULONG Parts, ULONG Ofs, SHORT Rate);

/*
    screen-shake countdown, called at the end of the Move/Damage/Die/scenario handlers
 */
static VOID Em33_Yure_ck(ENEMY_WORK* pEm);

/*
    spawns a blood sprite at the given body part, offset by pOfs
 */
static VOID Set_blood_ofs(ENEMY_WORK* pEm, UCHAR parts, UCHAR type, SVECTOR* pOfs);

#endif    // EM33_H
