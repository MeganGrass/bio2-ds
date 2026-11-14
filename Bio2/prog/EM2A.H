/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\EM2A.H
 */
#ifndef EM2A_H
#define EM2A_H

#include "DEF\TYPES.H"
#include "MAIN.H"
#include "EM_SUB.H"
#include "PLAYER.H"
#include "ROOM.H"
#include "SPL.H"

#define EF(p) ((EM2A_FREE*)((UCHAR*)(p)->Free + 4))    // this overlay's free-work bytes, offset past ENEMY_WORK.Free

#ifdef OVL_2D
#define Em12a          Em22a
#define Em12a_Pldamage Em22a_Pldamage
#endif

#define Cdir_ck      ((LONG (*)())Cdir_ck)                                 // called here for its full-word result
#define Direction_ck ((SHORT (*)(SHORT, SHORT, SHORT, SHORT))Direction_ck) // called here with SHORT arguments and result

extern MATRIX GsIDMATRIX;            // identity matrix used by the ESP calls
extern VOID Pad_vib_set0();          // controller vibration: sets pattern 0
extern VOID Pad_vib_set1();          // controller vibration: sets pattern 1
extern VOID Pad_vib_fade_set();      // controller vibration: sets a fading pattern
extern ULONG Jh_set();       // builds a joint-shape (jh) entry from its head table
extern UCHAR Rnd();          // returns a random byte
extern VOID Goto00(ENEMY_WORK* pEm, LONG Vec_x, LONG Vec_z, SHORT Add_dir);  // turns toward and moves to a point
extern VOID Goto01(ENEMY_WORK* pEm, SHORT Dir, SHORT Add_dir);               // turns toward a direction

// ---- functions of EM2A.C ----

/*
    the overlay's per-frame entry point: dispatches Routine_0 and runs
    shared upkeep (punch/damage timers, damage effect, sound, collision)
*/
VOID Em12a(ENEMY_WORK* pEm);

/*
    dispatches the player-damage callback for the enemy's current attack
*/
VOID Em12a_Pldamage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    advances the joint-shape (Ty_Jh) simulation after the main pose update
*/
static VOID Em2a_after(ENEMY_WORK* pEm);

/*
    sets up a 2A enemy: life table selection, attack box, joint-shape
    data and neck tracking
*/
static VOID Em2a_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs the current move sub-state's break/move pair, then flips the
    motion buffer
*/
static VOID Em2a_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    decides whether to switch the enemy into an attack routine, based on
    distance, direction and the player's life/state
*/
static VOID Em2a_brain(ENEMY_WORK* pEm);

/*
    selects the damage reaction routine based on current life and a
    random check
*/
static VOID Em2a_damage_ck(ENEMY_WORK* pEm);

/*
    applies a pending weapon hit, then dispatches the damage reaction routine
*/
static VOID Em2a_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    clears the pending damage-reaction state before death
*/
static VOID Em2a_die_ck(ENEMY_WORK* pEm);

/*
    dispatches the death reaction routine
*/
static VOID Em2a_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    unused: no scenario routine
*/
static VOID Em2a_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    unused: no dead routine
*/
static VOID Em2a_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    idle break: does nothing
*/
static VOID Em2a_taiki_br(ENEMY_WORK* pEm);

/*
    idle: does nothing
*/
static VOID Em2a_taiki(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    walk break: does nothing
*/
static VOID Em2a_walk_br(ENEMY_WORK* pEm);

/*
    walks the enemy toward its destination, escaping walls, until close
    enough to switch to a run
*/
static VOID Em2a_walk(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    walk-fast break: does nothing
*/
static VOID Em2a_walkf_br(ENEMY_WORK* pEm);

/*
    runs the enemy toward its destination, escaping walls, until close
    enough to switch to a walk
*/
static VOID Em2a_walkf(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    close-attack break: does nothing
*/
static VOID Em2a_att_c_br(ENEMY_WORK* pEm);

/*
    performs the close attack, applying damage and a kill-grab on a lethal hit
*/
static VOID Em2a_att_c(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    right-arm grab-attack break: does nothing
*/
static VOID Em2a_att2_r_br(ENEMY_WORK* pEm);

/*
    performs the right-arm grab attack, applying damage on a hit
*/
static VOID Em2a_att2_r(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    left-arm grab-attack break: does nothing
*/
static VOID Em2a_att2_l_br(ENEMY_WORK* pEm);

/*
    performs the left-arm grab attack, applying damage on a hit
*/
static VOID Em2a_att2_l(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    wide-attack break: does nothing
*/
static VOID Em2a_att_w_br(ENEMY_WORK* pEm);

/*
    performs the wide attack, knocking the player down and pushing a damage
    effect on a hit
*/
static VOID Em2a_att_w(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    throw-attack break: does nothing
*/
static VOID Em2a_att_t_br(ENEMY_WORK* pEm);

/*
    performs the throw attack, downing then follow-up damaging the player
*/
static VOID Em2a_att_t(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    close-follow-attack break: does nothing
*/
static VOID Em2a_att_cf_br(ENEMY_WORK* pEm);

/*
    performs the close follow-up attack, applying damage on a hit
*/
static VOID Em2a_att_cf(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    scripted-scene 117 break: does nothing
*/
static VOID Em2a_117_br(ENEMY_WORK* pEm);

/*
    runs scripted scene 117: repositions the enemy and advances its motion
*/
static VOID Em2a_117(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    scripted-scene 30a break: does nothing
*/
static VOID Em2a_30a_br(ENEMY_WORK* pEm);

/*
    runs scripted scene 30a, following the room's motion data
*/
static VOID Em2a_30a(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    scripted-scene 602 break: does nothing
*/
static VOID Em2a_602_br(ENEMY_WORK* pEm);

/*
    runs scripted scene 602, dropping the enemy into position
*/
static VOID Em2a_602(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    scripted-scene 507 break: does nothing
*/
static VOID Em2a_507_br(ENEMY_WORK* pEm);

/*
    runs scripted scene 507
*/
static VOID Em2a_507(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    scripted-scene 604l break: does nothing
*/
static VOID Em2a_604l_br(ENEMY_WORK* pEm);

/*
    runs scripted scene 604l, following the room's motion data
*/
static VOID Em2a_604l(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    scripted-scene 604c break: does nothing
*/
static VOID Em2a_604c_br(ENEMY_WORK* pEm);

/*
    runs scripted scene 604c, following the room's motion data
*/
static VOID Em2a_604c(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    scripted-scene 20d break: does nothing
*/
static VOID Em2a_20d_br(ENEMY_WORK* pEm);

/*
    runs scripted scene 20d
*/
static VOID Em2a_20d(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    lunge-attack break: does nothing
*/
static VOID Em2a_cri_br(ENEMY_WORK* pEm);

/*
    runs the lunge approach-and-strike sequence toward the player
*/
static VOID Em2a_cri(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    scripted-scene 612 break: does nothing
*/
static VOID Em2a_612_br(ENEMY_WORK* pEm);

/*
    runs scripted scene 612
*/
static VOID Em2a_612(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    where-is-player break: does nothing
*/
static VOID Em2a_where_br(ENEMY_WORK* pEm);

/*
    turns the enemy to face the player
*/
static VOID Em2a_where(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    front-hit stagger reaction
*/
static VOID Em2a_dm_f(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    back-hit stagger reaction
*/
static VOID Em2a_dm_b(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    knockdown reaction: falls, then lies dead
*/
static VOID Em2a_dm_down(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    resumes the move routine interrupted by a non-reaction hit
*/
static VOID Em2a_dm_no(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs the player's right-arm grab-damage sequence
*/
static VOID Em2a_pl_dm(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs the player's left-arm grab-damage sequence
*/
static VOID Em2a_pl_dm_b(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs the player's grab-damage sequence against this enemy
*/
static VOID Em2a_pl_dm_c(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// ---- functions of EM2A_SUB.C ----

/*
    sets up this enemy's joint-shape (jh) tables, returns the next free
    memory top
*/
static ULONG Ty_Jh_init(ENEMY_WORK* pEm, ULONG Mem_top);

/*
    updates and sorts the enemy's joint-shape matrices for this frame
*/
static VOID Ty_Jh_move(ENEMY_WORK* pEm);

/*
    checks whether the attack's motion window and distance to the player hit
*/
static ULONG Em2a_Att_ck(ENEMY_WORK* pEm, ULONG Parts_no, USHORT Start, USHORT End, ULONG At_dis);

/*
    checks a directional grab attack's motion window, distance and facing
    angle against the player
*/
static ULONG Att_ck2(ENEMY_WORK* pEm, ULONG Parts_no, USHORT Start, USHORT End, ULONG At_dis, ULONG At_w);

/*
    applies Att damage to the player, switching it to the death routine on
    a kill
*/
static VOID Em2a_add_dm(ULONG Att);

/*
    returns a shuffled 1-in-N random bit, refilling the bit buffer when it
    runs out
*/
static ULONG S_rnd(UCHAR N, ULONG* pBuf, ULONG* pBuf2);

/*
    returns the enemy's facing-relative direction to the player, as a
    signed offset
*/
static LONG Get_dir_pl(ENEMY_WORK* pEm);

/*
    puts the player into its damage routine, facing toward this enemy
*/
static LONG Pl_dm_set_normal(ENEMY_WORK* pEm);

/*
    puts the player into its grab-damage routine, positioned against the
    given attack part
*/
static LONG Pl_dm_set(ENEMY_WORK* pEm, SVECTOR* pSv, ULONG Parts_no);

/*
    dispatches the damage effect (blood/flame/spark) for the current weapon
*/
static ULONG Dm_eff(ENEMY_WORK* pEm);

/*
    spawns No blood-splatter effects at random points from Blood_tbl
*/
static VOID Dm_eff_blood(ENEMY_WORK* pEm, ULONG No, ULONG Id, ULONG Type, ULONG Zoom, ULONG Atr);

/*
    runs the multi-frame blood effect used for weapons 0x0F/0x12
*/
static VOID Dm_eff_0f(ENEMY_WORK* pEm);

/*
    spawns No effects, stepping through the given DM_ESP table
*/
static VOID Dm_eff_disp(ENEMY_WORK* pEm, ULONG No, ULONG Id, ULONG Type, ULONG Zoom, DM_ESP* pEsp);

/*
    spawns the flame damage effect from Flame_tbl
*/
static VOID Dm_eff_flame(ENEMY_WORK* pEm);

/*
    spawns the spark damage effect from Spark_tbl, one entry per frame
*/
static VOID Dm_eff_spark(ENEMY_WORK* pEm);

/*
    turns the enemy away from (Vec_x, Vec_z) at a limited turn speed
*/
static VOID Goto00_r(ENEMY_WORK* pEm, LONG Vec_x, LONG Vec_z, SHORT Add_dir);

/*
    returns the turn direction (+-1) that escapes the current wall/scan hit
*/
static LONG Sca_escape(ENEMY_WORK* pEm);

#endif // EM2A_H
