/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\EM2B.H
 */
#ifndef EM2B_H
#define EM2B_H

#include "DEF\TYPES.H"
#include "ROOM.H"
#include <LIBETC.H>
#include <LIBGPU.H>
#include <LIBGS.H>
#include <LIBGTE.H>
#include "MAIN.H"
#include "EM_SUB.H"
#include "JOINT.H"
#include "PLAYER.H"
#include "SCA.H"
#include "SND.H"
#include "SUB.H"
#include "DEF\FLAG.H"

#define EF(p) ((EM2B_FREE*)((CHAR*)(p)->Free + 4))    // this overlay's private EM2B_FREE fields

#ifdef OVL_2E
#define Em12b       Em22b
#define Em12b_Pldm  Em22b_Pldm
#endif

#define Rot_vector ((CODE_PTR)Rot_vector) // no prototype: the direction is passed as an INT, not narrowed to SHORT
#define Rnd ((UCHAR (*)())Rnd)  // no prototype: the result is not narrowed at the call site
#define Cdir_ck ((INT (*)())Cdir_ck)    // no prototype: the project prototype returns UCHAR
#define Gacha_ch ((INT (*)())Gacha_ch)  // no prototype: the project prototype returns ULONG
#define Direction_ck ((SHORT (*)(SHORT, SHORT, SHORT, SHORT))Direction_ck)  // called with halfword args and result: the project prototype uses LONG

extern VOID Pad_vib_set0(LONG Time, LONG Attr); // pad vibration, constant strength
extern VOID Pad_vib_set1(LONG Time, LONG Power, LONG Attr); // pad vibration, fixed power
extern VOID Pad_vib_fade_set(LONG Time, LONG Pow_st, LONG Pow_ed, LONG Attr);   // pad vibration, fades between two powers
extern MATRIX GsIDMATRIX;   // PlayStation identity matrix
extern SHORT Bomb_tbl[2][30];   // shared bomb-damage table
extern VOID Em_seq_sound(ENEMY_WORK* pEm);  // per-frame motion sound dispatch
extern VOID Oba_ck_em(ENEMY_WORK* pEm); // obstacle check for this enemy
extern VOID Sca_ck_em(ENEMY_WORK* pEm, ULONG Sc_id);    // scenario check for this enemy
extern VOID Em_dead_flg_on(ENEMY_WORK* pEm);    // marks this enemy's death flag
extern UCHAR Esp_call2(ULONG bit, ULONG dir_y_id2, MATRIX* pmat, SVECTOR* svec);    // spawns a particle effect

// functions of EM2B.C

/*
    sets the current cut's third light on the enemy, the flame light,
    brighter when G.Cbuf_id; called from Em12b while EF->Fire_light_flg is set
*/
static VOID Em2b_fire_light_set(ENEMY_WORK* pEm);

/*
    enemy 2B's per-frame entry point: damage/direction bookkeeping, runs the
    current routine, lighting, sound, obstacle and scenario checks, life clamp
*/
VOID Em12b(ENEMY_WORK* pEm);

/*
    initialises enemy 2B: life by difficulty, attack box, flame particles,
    shadow
*/
static VOID Em2b_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs the current movement routine's break handler, then its move routine
*/
static VOID Em2b_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    no-op break handler for the idle routine
*/
static VOID Em2b_taiki_br(ENEMY_WORK* pEm);

/*
    idle routine: resumes the idle motion once Routine_2 clears
*/
static VOID Em2b_taiki(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    no-op break handler for the walk routine
*/
static VOID Em2b_walk_br(ENEMY_WORK* pEm);

/*
    walk routine: picks the next attack, retreats, or keeps approaching the
    player
*/
static VOID Em2b_walk(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    no-op break handler for the tail-swing attack
*/
static VOID Em2a_att_t_br(ENEMY_WORK* pEm);

/*
    tail-swing attack routine
*/
static VOID Em2a_att_t(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    no-op break handler for the double-claw attack
*/
static VOID Em2a_att_w_br(ENEMY_WORK* pEm);

/*
    double-claw attack routine: left/right hit checks, push or launch on a kill
*/
static VOID Em2a_att_w(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    no-op break handler for the dash attack
*/
static VOID Em2b_dash_br(ENEMY_WORK* pEm);

/*
    charging dash attack routine
*/
static VOID Em2b_dash(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    no-op break handler for the grab attack
*/
static VOID Em2a_att_t2_br(ENEMY_WORK* pEm);

/*
    grab attack routine: starts the player's grabbed animation and recolours the
    mouth
*/
static VOID Em2a_att_t2(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    no-op break handler for the turn-to-face routine
*/
static VOID Em2a_where_br(ENEMY_WORK* pEm);

/*
    turns to face the player once
*/
static VOID Em2a_where(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    no-op break handler for the critical-hit cutscene
*/
static VOID Em2a_critical_br(ENEMY_WORK* pEm);

/*
    critical-hit cutscene: pulls the player to a point in front of the enemy
*/
static VOID Em2a_critical(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    no-op break handler for the opening cutscene
*/
static VOID Em2a_opening_br(ENEMY_WORK* pEm);

/*
    opening cutscene routine for this enemy's first appearance
*/
static VOID Em2a_opening(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    picks the damage effect and next damage routine for the pending weapon hit
*/
static VOID Em2b_damage_ck(ENEMY_WORK* pEm);

/*
    latches a pending hit, runs the damage check once, then dispatches the
    damage routine
*/
static VOID Em2b_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    no-damage routine: returns to the saved routine
*/
static VOID Em2b_dm_no(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    front-hit flinch routine
*/
static VOID Em2b_dm_f(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    back-hit flinch routine
*/
static VOID Em2b_dm_b(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    dispatches to the death routine
*/
static VOID Em2b_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    death sequence: cutscene camera moves, explosions, flying parts, restores
    state
*/
static VOID Em2b_dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    dispatches to the player-damage routine for the current pldm state
*/
VOID Em12b_Pldm(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player-damage routine for a lethal hit taken during the grab
*/
static VOID Em2b_pl_die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player-damage routine for a front grab
*/
static VOID Em2b_pl_dm_f(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player-damage routine for a back grab
*/
static VOID Em2b_pl_dm_b(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    unused scenario hook
*/
static VOID Em2b_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// functions of EM2B_SUB.C

/*
    randomises each flying part's spin and speed for the death explosion
*/
static VOID Em2b_parts_fly_init(ENEMY_WORK* pEm);

/*
    advances each flying part's parabolic trajectory and spin for one frame
*/
static VOID Em2b_parts_fly_move(ENEMY_WORK* pEm);

/*
    spawns smoke on each flying part still marked as smoking
*/
static VOID Em2b_parts_smoke(ENEMY_WORK* pEm);

/*
    recentres each flying part on the enemy's restored position and checks the
    floor
*/
static VOID Em2b_parts_fly_end(ENEMY_WORK* pEm, SHORT x, SHORT z);

/*
    hit check for a melee part against the player's last two tracked positions
*/
static ULONG Em2b_att_ck2(ENEMY_WORK* pEm, ULONG Parts_no, USHORT Start, USHORT End, ULONG At_dis, ULONG At_w);

/*
    returns the clamped signed direction from the enemy to the player
*/
static LONG Get_dir_pl(ENEMY_WORK* pEm);

/*
    draws a flat-shaded triangle through the three points for this frame
*/
static VOID Set_tri(SVECTOR* pP1, SVECTOR* pP2, SVECTOR* pP3);

/*
    repositions the enemy so the given foot part stays planted
*/
static VOID Foot_set(ENEMY_WORK* pEm, ULONG Foot_no);

/*
    applies damage to the player, routing to the kill state if it was lethal
*/
static ULONG Em2b_add_dm(ULONG Att);

/*
    animates the chest part's bob during the chase
*/
static VOID Breast_move(ENEMY_WORK* pEm);

/*
    shared weighted coin check: true on average N times out of its cycle
*/
static ULONG S_rnd(UCHAR N, ULONG* pBuf, ULONG* pBuf2);

/*
    spawns a particle effect at a part, offset by a vector in the part's local
    space
*/
static VOID Set_esp_w(ENEMY_WORK* pEm, ULONG Id, ULONG Type, ULONG Zoom, ULONG Cdir_y, ULONG Parts_no, SVECTOR* pSvec);

/*
    spawns a particle effect directly at a part's matrix
*/
static VOID Set_esp_s(ENEMY_WORK* pEm, ULONG Id, ULONG Type, ULONG Zoom, ULONG Cdir_y, ULONG Parts_no, SVECTOR* pSvec);

/*
    spawns blood particles from Blood_tbl, picked by the current hit's
    attributes
*/
static VOID Dm_eff_blood(ENEMY_WORK* pEm, ULONG No, ULONG Id, ULONG Type, ULONG Zoom, ULONG Atr);

/*
    delayed blood-splash follow-up effect
*/
static VOID Dm_eff_0f(ENEMY_WORK* pEm);

/*
    starts the player's damage reaction, picking the side by facing
*/
static VOID Pl_dm_set(ENEMY_WORK* pEm);

/*
    starts the player's push-back damage reaction toward or away from the enemy
*/
static LONG Pl_dm_set_push(ENEMY_WORK* pEm, SHORT Old_x, SHORT Old_z, ULONG Parts_no);

/*
    spawns the spark particle chain from Spark_tbl
*/
static VOID Dm_eff_spark(ENEMY_WORK* pEm);

/*
    spawns the enemy's idle flame particles from Flame_tbl
*/
static VOID Set_flame(ENEMY_WORK* pEm);

/*
    arms a part as an explosion: frame timing, colour, direction
*/
static VOID Em_explosion_set(ENEMY_WORK* pEm, ULONG Parts_no);

/*
    scales the shared bomb-damage table up for this enemy
*/
static VOID Bomb_tbl_set(VOID);

/*
    scales the shared bomb-damage table back down
*/
static VOID Bomb_tbl_reset(VOID);

/*
    recolours a part's polygon, keeping its alpha byte
*/
static VOID Color_chg(ENEMY_WORK* pEm, ULONG Num, ULONG r, ULONG g, ULONG b);

/*
    launches the player a fixed distance in front of the enemy, facing back at
    it
*/
static VOID Pl_launcher_set(ENEMY_WORK* pEm, ULONG Dis);

/*
    adds this enemy's local-space speed to its position, rotated by the given
    direction
*/
static VOID Add_spdXZ(ENEMY_WORK* pEm, LONG Dir);

#endif // EM2B_H
