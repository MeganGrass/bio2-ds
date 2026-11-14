/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\EM23.H
 */
#ifndef EM23_H
#define EM23_H

#include "DEF\TYPES.H"
#include "MAIN.H"
#include "EM_SUB.H"
#include "PLAYER.H"
#include "ROOM.H"
#include "DEF\FLAG.H"

#ifdef OVL_27
#define Em123       Em223
#define Em123_Pldm  Em223_Pldm
#endif

#define Cdir_ck ((LONG (*)())Cdir_ck)                                  // this file's callers use the full-word result
#define Direction_ck ((SHORT (*)(SHORT, SHORT, SHORT, SHORT))Direction_ck)  // this file's callers pass and read short values

extern VOID Pad_vib_set0();        // Dual Shock vibration helper
extern VOID Pad_vib_fade_set();    // Dual Shock vibration helper, fades over time
extern VOID Em_seq_sound(ENEMY_WORK* pEm);  // plays this enemy's sequence sound
extern VOID Set_base_pos();        // resets the player's base position for a cutscene
extern VOID Goto01(ENEMY_WORK* pEm, SHORT Dir, SHORT Add_dir);  // turns toward a target direction
extern VOID Cut_change(ULONG Fc);  // switches the active cutscene camera
extern UCHAR Rnd();                // returns a random byte

// ---- functions of EM23.C ----
/*
    per-frame overlay update: dispatches Routine_0, re-aims the neck and mouth,
    clears and restores the super-matrix during the player hit test, and
    advances its damage/stun timers
*/
VOID Em123(ENEMY_WORK* pEm);

// sets up a freshly spawned enemy: life, neck free-work, attack boxes, and kage (shadow) work
static VOID Em23_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// dispatches Routine_1 through the move/border tables
static VOID Em23_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// entering-state border check (no-op)
static VOID Em23_ent_br(ENEMY_WORK* pEm);

// entering-state move routine: status flags and cutscene transition
static VOID Em23_ent(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// walking-state border check: room-exit turns and player-distance checks
static VOID Em23_walk_br(ENEMY_WORK* pEm);

// walking-state move routine
static VOID Em23_walk(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// running-state border check: player-distance checks
static VOID Em23_run_br(ENEMY_WORK* pEm);

// running-state move routine
static VOID Em23_run(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// turning-state border check (no-op)
static VOID Em23_turn_br(ENEMY_WORK* pEm);

// turning-state move routine: biting, motion playback, position correction
static VOID Em23_turn(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// cutscene-hit border check (no-op)
static VOID Em23_Chit_br(ENEMY_WORK* pEm);

// cutscene-hit move routine: takes over the player and cuts the scene
static VOID Em23_Chit(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// unused border check (empty)
static VOID Em23_haziki_br(ENEMY_WORK* pEm);

// unused move routine (empty)
static VOID Em23_haziki(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// unused border check (empty)
static VOID Em23_taiki_br(ENEMY_WORK* pEm);

// unused move routine (empty)
static VOID Em23_taiki(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// final-state border check (no-op)
static VOID Em23_last_br(ENEMY_WORK* pEm);

// final-state move routine: finishing animation and life check
static VOID Em23_last(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// starts the mouth-bite sequence when the player is in range
static VOID Em23_Bite(ENEMY_WORK* pEm);

// advances the mouth-bite animation and neck/mouth aim
static VOID Em23_mouse_move(ENEMY_WORK* pEm);

// applies bite damage to the player and turns them to face the enemy
static ULONG Pl_bite_dm(ENEMY_WORK* pEm);

// knocks the player down when they get too close
static ULONG Player_stumble_ck(ENEMY_WORK* pEm);

// plays the gas-tank grab sequence
static ULONG Gas_get(ENEMY_WORK* pEm);

// eases a value in over Rtime frames
static LONG Em23_get_spd(LONG Rtime, LONG Ntime, LONG Dir);

// eases a value out over Rtime frames
static LONG Em23_get_spd_r(LONG Rtime, LONG Ntime, LONG Dir);

// drives the earthquake rumble and vibration sequence
static VOID Earthquake_move(ENEMY_WORK* pEm);

// picks the damage reaction based on life and current state
static VOID Em23_damage_ck(ENEMY_WORK* pEm);

// dispatches the damage-reaction table
static VOID Em23_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// no-damage reaction: plays the hit sound and returns to the move table
static VOID Em23_dm_no(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// death-by-explosion sequence
static VOID Em23_explosion(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// escape-cutscene reaction after enough damage
static VOID Em23_dm_escape(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// death cutscene
static VOID Em23_died(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// standard damage reaction: hit motion and recovery
static VOID Em23_dm(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// clears the damage index before death
static VOID Em23_die_ck(ENEMY_WORK* pEm);

// dispatches the death table
static VOID Em23_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// dead state (no-op)
static VOID Em23_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// dispatches the player-damage table
VOID Em123_Pldm(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// player-death sequence triggered by this enemy
static VOID Em23_Pl_die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// player-stumble sequence triggered by this enemy
static VOID Em23_Pl_stumble(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// forward player-damage knockback sequence
static VOID Em2a_pl_dm_f(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// backward player-damage knockback sequence
static VOID Em2a_pl_dm_b(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// spawns the gas explosion effects
static VOID Gas_explosion(ENEMY_WORK* pEm, ULONG Rtn);

// spawns blood effects for the player-stumble sequence
static VOID Pl_stumble_blood(ULONG Rtn);

// animates the severed head after an explosion
static VOID Em23_Head_flying(ENEMY_WORK* pEm);

// scales up the shared bomb table while this enemy uses it
static VOID Em23_Bomb_tbl_set(VOID);

// restores the shared bomb table
static VOID Em23_Bomb_tbl_reset(VOID);

// applies vibration feedback and damage to the player
static VOID Em23_add_dm(ULONG Att);

// returns a weighted random bit, refreshing its seed every N calls
static ULONG S_rnd(UCHAR N, ULONG* pBuf, ULONG* pBuf2);

// dispatches the hit-effect table by damage type
static ULONG Dm_eff(ENEMY_WORK* pEm);

// spawns blood-splatter effects
static ULONG Dm_eff_blood(ENEMY_WORK* pEm, ULONG No, ULONG Id, ULONG Type, ULONG Zoom, ULONG Flg);

// spawns a blood effect for repeated handgun hits
static VOID Dm_eff_3handgun(ENEMY_WORK* pEm);

// spawns blood effects for the bite attack
static VOID Bite_blood(ENEMY_WORK* pEm);

// spawns blood and spark effects for the explosion death
static VOID Explosion_blood(ENEMY_WORK* pEm);

// spawns a ring of blood effects around the body
static VOID Dm_eff_Frame(ENEMY_WORK* pEm, ULONG Id, ULONG Type);

// spawns blood effects for a shotgun hit
static VOID Dm_eff_shotgun(ENEMY_WORK* pEm, ULONG Num);

// arms a body part's explosion physics
static VOID Em_explosion_set(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

// spawns electrical spark effects
static VOID Dm_eff_spark(ENEMY_WORK* pEm);

// recolors the body's parts
static VOID Color_chg(ENEMY_WORK* pEm, ULONG Num, ULONG r, ULONG g, ULONG b);

// spawns a particle effect relative to a body part
static VOID Set_esp_w(ENEMY_WORK* pEm, ULONG Id, ULONG Type, ULONG Zoom, ULONG Cdir_y, ULONG Parts_no, SVECTOR* pSvec);

#endif // EM23_H
