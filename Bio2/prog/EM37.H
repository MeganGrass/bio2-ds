/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\EM37.H
 */
#ifndef EM37_H
#define EM37_H

#include "DEF\TYPES.H"
#include "MAIN.H"
#include "PLAYER.H"
#include "ROOM.H"
#include "SPL.H"
#include "DEF\FLAG.H"


/* Bits of tagPARTS_W.Be_flg (JOINT.H) used by this overlay's parts work; JOINT.C's
 * generic ko_joint_trans2 reads these same bit values directly off be_flg, so the
 * meaning below is the true cross-overlay one, not a guess from this file alone --
 * still kept file-local per the per-overlay naming convention. */
#define EM37_PARTS_BE_FREEZE_XFORM      (1UL << 6)   // (0x40) skips ko_joint_trans2's per-frame world-matrix rebuild, reusing whatever matrix the part already has; toggled with EM37_PARTS_BE_HIDDEN by func_80105560 on part 4 (set case 1, cleared case 3) to hold the part's matrix still while it is shown for a 150-frame window
#define EM37_PARTS_BE_SIZE_SCALE        (1UL << 10)  // (0x400) applies this part's own Size_x/y/z as a rotated scale matrix in ko_joint_trans2 (the default joint scale mode); on the base segment (pP_ptr) in Em37_mv0b, cleared alongside EM37_PARTS_BE_SIZE_SCALE_FIXED going into the player-relative resize at Routine_2 case 6, restored once the resize reaches EF->Size_x at case 9
#define EM37_PARTS_BE_POS_SCALE_PARENT  (1UL << 11)  // (0x800) scales this part's own position offset by its parent part's Size_x/y/z in ko_joint_trans2, so the child's attach point follows the parent's stretch; cleared on the base segment's first child (pP_ptr[1]) while the base segment is in its size-scale-fixed resize (Em37_mv0b case 6), restored at case 9; also set at spawn (Em37_Init) on the base segment's three children (0x4800) alongside EM37_PARTS_BE_HIDDEN
#define EM37_PARTS_BE_SIZE_SCALE_FIXED  (1UL << 13)  // (0x2000) applies this part's own Size_x/y/z as a scale with the rotation reset to identity in ko_joint_trans2 (an axis-aligned stretch that ignores the part's own rotation), instead of the default EM37_PARTS_BE_SIZE_SCALE mode; set on the base segment while Em37_mv0b stretches its width toward EF->Size_x based on the player's relative position (Routine_2 cases 6-8), cleared once the target size is reached (case 9)
#define EM37_PARTS_BE_HIDDEN            (1UL << 14)  // (0x4000) skips the normal SortGT3_neo/SortGT4_neo draw path in ko_joint_trans2; set at spawn (Em37_Init) on the base segment and its three children (0x4400/0x4800), and redundantly re-set on the base segment for the Nemoto_no-1 slot in Em37_mv08 (already set from Init, never cleared there); cleared with EM37_PARTS_BE_FREEZE_XFORM by func_80105560 on part 4 to show it for a scripted 150-frame window

#ifdef OVL_38
#define EM_MAIN         Em237
#define PLDAMEGE_EM     Pldamege_Em237
#define PLDIE_EM        Pldie_Em237
#else
#define EM_MAIN         Em137
#define PLDAMEGE_EM     Pldamege_Em137
#define PLDIE_EM        Pldie_Em137
#endif

// cast to the signature this overlay calls Direction_ck with
#define Direction_ck    ((SHORT (*)(SHORT, SHORT, SHORT, SHORT))Direction_ck)

extern VOID Pad_vib_set0();            // starts a fixed vibration pattern
extern VOID Pad_vib_set1();            // starts the alternate vibration pattern
extern VOID Pad_vib_fade_set();        // starts a fading vibration pattern

extern ULONG Joint_move(ENEMY_WORK* pEm, ULONG Kan_t_ptr, ULONG Seq_t_ptr, ULONG Late_flg);        // steps a jointed model's keyframe
extern UCHAR Rnd(VOID);                                                                            // returns a random byte
extern VOID Goto00(ENEMY_WORK* pEm, LONG Vec_x, LONG Vec_z, SHORT Add_dir);                         // turns the enemy toward a point
extern ULONG Jh_set(ENEMY_WORK* pEm, PARTS_W* pH_parts, JH_HEAD* pJhh, ULONG Mem_top);              // builds a jointed-hierarchy model
extern VOID Jh_sort(ENEMY_WORK* pEm, PARTS_W* pP_ptr);                                              // sorts a jointed model's draw order
extern VOID MulJh(ENEMY_WORK* pEm, PARTS_W* pH_parts, JH_HEAD* pJhh);                               // applies joint matrices to a model
extern ULONG Oba_ck_hit(ENEMY_WORK* pEm1, ENEMY_WORK* pEm2);                                        // tests two enemies' hit boxes
extern ULONG PartsWork_set(ENEMY_WORK* pEm, ULONG work_top);                                        // allocates a model's parts work area
extern VOID Snd_se_enem(UCHAR SENo, ENEMY_WORK* pEm);                                                // plays an enemy sound effect
extern ULONG Pl_life_down(LONG Down_life, ULONG Mode);                                               // subtracts from the player's life
extern UCHAR Cdir_ck(ENEMY_WORK* pEm, ENEMY_WORK* pT);                                               // tests the enemy's facing toward a target

/*
    overlay entry point
*/
VOID EM_MAIN(ENEMY_WORK* pEm);

/*
    runs after every state handler
*/
static VOID Em37_after(ENEMY_WORK* pEm);

/*
    sets up a freshly spawned enemy
*/
static VOID Em37_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    move-state dispatcher
*/
static VOID Em37_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// dispatches on Routine_1 to the mv0x_br/mv0x table pair for move pattern group 00
static VOID Em37_Move_type00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// dispatches on Routine_1 to the mv0x_br/mv0x table pair for move pattern group 01
static VOID Em37_Move_type01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

static VOID Em37_mv00_br(ENEMY_WORK* pEm); // empty; no transition logic

// idle pose: sets a wander timer and clears the neck-tracking flag
static VOID Em37_mv00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

static VOID Em37_mv01_br(ENEMY_WORK* pEm); // empty; no transition logic

/*
    aims at the player, grows the tentacle out, holds briefly, then retracts
 */
static VOID Em37_mv01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

static VOID Em37_mv02_br(ENEMY_WORK* pEm); // empty; no transition logic

/*
    grows toward the player, swings and applies a hit reaction while
    extended, then curls back and retracts
 */
static VOID Em37_mv02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

static VOID Em37_mv03_br(ENEMY_WORK* pEm); // empty; no transition logic

/*
    scripted whip strike using a per-slot aim table; swings up and damages
    the player on the downswing, then retracts
 */
static VOID Em37_mv03(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

static VOID Em37_mv04_br(ENEMY_WORK* pEm); // empty; no transition logic

// idle loop: turns toward the player and occasionally repicks a random idle pose
static VOID Em37_mv04(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

static VOID Em37_mv05_br(ENEMY_WORK* pEm); // empty; no transition logic

// grows out toward the player and locks fully extended, ending the move routine
static VOID Em37_mv05(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

static VOID Em37_mv06_br(ENEMY_WORK* pEm); // empty; no transition logic

// retracts from the fully extended pose back to the base, then ends the move routine
static VOID Em37_mv06(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

static VOID Em37_mv07_br(ENEMY_WORK* pEm); // empty; no transition logic

// steers toward a point beside the player while extending, ending once fully extended
static VOID Em37_mv07(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

static VOID Em37_mv08_br(ENEMY_WORK* pEm); // empty; no transition logic

/*
    scripted emergence sequence: grows out at a per-slot pose, shakes in
    place, then retracts
 */
static VOID Em37_mv08(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

static VOID Em37_mv09_br(ENEMY_WORK* pEm); // empty; no transition logic

/*
    scripted strike using a per-slot aim table: grows toward the player,
    curls into a strike while extended, then retracts
 */
static VOID Em37_mv09(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

static VOID Em37_mv0a_br(ENEMY_WORK* pEm); // empty; no transition logic

/*
    idle sway using a per-slot aim table; periodically lunges into a
    scripted strike move and back
 */
static VOID Em37_mv0a(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

static VOID Em37_mv0b_br(ENEMY_WORK* pEm); // empty; no transition logic

/*
    scripted strike: grows toward the player, applies a hit while extended,
    then curls and retracts, scaling back from the size held at the strike
 */
static VOID Em37_mv0b(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

static VOID Em37_mv0c_br(ENEMY_WORK* pEm); // empty; no transition logic

/*
    scripted strike using the whip aim table, offset for this move; grows,
    curls, then retracts
 */
static VOID Em37_mv0c(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

static VOID Em37_mv0d_br(ENEMY_WORK* pEm); // empty; no transition logic

/*
    rises toward the player, grabs and damages them on a scripted frame
    window, then retracts
 */
static VOID Em37_mv0d(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

static VOID Em37_mv0e_br(ENEMY_WORK* pEm); // empty; no transition logic

/*
    rises with spray effects, holds, drops and bounces on the floor, then
    darkens and shrinks away
 */
static VOID Em37_mv0e(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

static VOID func_8010404C(ENEMY_WORK* pEm);                        // empty branch check (name unknown)
static VOID func_80104054(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);  // hidden-wait move, shows the tentacle once Sce_free0 bit 0 is set (name unknown)

/*
    damage-state dispatcher
*/
static VOID Em37_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

static VOID Em37_dm00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq); // empty; no damage reaction for this routine
static VOID Em37_dm01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq); // empty; no damage reaction for this routine

/*
    death-state dispatcher
*/
static VOID Em37_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

static VOID Em37_die00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq); // empty; no death reaction for this routine

/*
    scripted-scenario dispatcher
*/
static VOID Em37_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

static VOID Em37_sce00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq); // empty; no scripted reaction for this routine

/*
    idle handler once the enemy is dead
*/
static VOID Em37_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player-damage-from-this-enemy dispatcher
*/
VOID PLDAMEGE_EM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// pushes the player away from the core along a computed direction, then ends
static VOID Em37_pldm00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// knocks the player back along the floor until they hit a wall, then runs a stand-up sequence
static VOID Em37_pldm01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);
static VOID func_801046AC(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);  // knocks the player away from the core with a push, then a stand-up sequence (name unknown)
static VOID func_801048F4(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);  // knocks the player away from the core with a push, then a stand-up sequence (name unknown)

/*
    player-died-to-this-enemy handler
*/
VOID PLDIE_EM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    builds this enemy's jointed-hierarchy parts transform
*/
static VOID Em37_trans(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    moves this enemy's jointed-hierarchy parts
*/
static VOID Em37_move(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

// builds this enemy's three jointed-hierarchy part groups
static ULONG G5s_Jh_init(ENEMY_WORK* pEm, ULONG Mem_top);

// applies joint matrices to all three jointed-hierarchy part groups and sorts the draw order
static VOID G5s_Jh_move(ENEMY_WORK* pEm);

/*
    turns the enemy toward a point, Y/Z form of Goto00
*/
static VOID Goto00_x(ENEMY_WORK* pEm, LONG Vec_y, LONG Vec_z, SHORT Add_dir);

// builds this enemy's attack-check points along its first two parts and tests them against the player
static VOID Em37_ob_at(ENEMY_WORK* pEm);

// builds attack-check points from the previous enemy's parts and tests them against the player
static VOID Em37_ob_at1(ENEMY_WORK* pEm);

/*
    allocates and links a new enemy work slot
*/
static ENEMY_WORK* EM37_Set_enemy_work(UCHAR Id, ENEMY_WORK* pMoto);

/*
    shakes the room for this enemy's quake effect
*/
static VOID Em37_hari_quake(ENEMY_WORK* pEm);

static VOID func_80105560(ENEMY_WORK* pEm);  // three-step toggle of part 4's Be_flg bits EM37_PARTS_BE_FREEZE_XFORM/EM37_PARTS_BE_HIDDEN, driven by EF->Retail_0B and a timer (name unknown, unreferenced)

#endif      // EM37_H
