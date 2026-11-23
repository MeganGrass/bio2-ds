/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\PL_WEP2.H
 */

#ifndef PL_WEP2_H
#define PL_WEP2_H

#include "DEF\TYPES.H"
#include "PLAYER.H"
#include "PL_WEP.H"

/*
    Bow attack hit table: for each of the four hit frames, the parts
    index (HitN_parts) and the ren4 index (HitN_ren4) that the hit
    test checks.
 */
struct tagBOW_HIT_PARTS
{
    UCHAR Hit0_parts;   // frame 0 parts index
    UCHAR Hit0_ren4;    // frame 0 ren4 index
    UCHAR Hit1_parts;   // frame 1 parts index
    UCHAR Hit1_ren4;    // frame 1 ren4 index
    UCHAR Hit2_parts;   // frame 2 parts index
    UCHAR Hit2_ren4;    // frame 2 ren4 index
    UCHAR Hit3_parts;   // frame 3 parts index
    UCHAR Hit3_ren4;    // frame 3 ren4 index
};

// pl_mv05_t2_init and pl_mv05_t2_spr (declared in PL_WEP.H) are the per-weapon t2 routine tables used here

/*
    Player weapon-motion dispatcher. Status_flg bits 0xC0 are set first
    (weapon in use), then the handler for the weapon type (Type & 0xFFF)
    runs. When the player is standing still (Spd_x == 0) a footstep is
    played (Foot_set_pl); its third argument is bit 7 of
    Pl_weapon_kyan[Type - 1][Id & 1]. The low 7 bits of the same bytes
    are the Move_cnt limits that the weapon handlers compare against.
 */
VOID pl_mv05(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// t2 weapon init table

/*
    No per-equip init for weapon type 1.
*/
VOID pl_w01_t2_init(ENEMY_WORK* pEm);

/*
    Init for weapon type 2: calls Tama_decrease_i for this weapon type.
*/
VOID pl_w02_t2_init(ENEMY_WORK* pEm);

/*
    Init for weapon type 3: calls Tama_decrease_i for this weapon type.
*/
VOID pl_w03_t2_init(ENEMY_WORK* pEm);

/*
    No per-equip init for weapon type 4.
*/
VOID pl_w04_t2_init(ENEMY_WORK* pEm);

/*
    Init for weapon type 5: calls Tama_decrease_i for this weapon type.
*/
VOID pl_w05_t2_init(ENEMY_WORK* pEm);

/*
    Init for weapon type 6: calls Tama_decrease_i for this weapon type.
*/
VOID pl_w06_t2_init(ENEMY_WORK* pEm);

/*
    Init for weapon type 7: calls Tama_decrease_i for this weapon type.
*/
VOID pl_w07_t2_init(ENEMY_WORK* pEm);

/*
    Init for weapon type 8: calls Tama_decrease_i for this weapon type.
*/
VOID pl_w08_t2_init(ENEMY_WORK* pEm);

/*
    Init for weapon type 9: calls Tama_decrease_i for this weapon type.
*/
VOID pl_w09_t2_init(ENEMY_WORK* pEm);

/*
    Init for weapon type 0xA: calls Tama_decrease_i for this weapon type.
*/
VOID pl_w0a_t2_init(ENEMY_WORK* pEm);

/*
    Init for weapon type 0xB: calls Tama_decrease_i for this weapon type.
*/
VOID pl_w0b_t2_init(ENEMY_WORK* pEm);

/* Init for the bow (weapon type 0xC): inits all three bow parts (pl_bow_init)
   and decrements ammo three times (Tama_decrease_i). */
VOID pl_w0c_t2_init(ENEMY_WORK* pEm);

/*
    Init for weapon type 0xD: calls Tama_decrease_i for this weapon type.
*/
VOID pl_w0d_t2_init(ENEMY_WORK* pEm);

/*
    No per-equip init for weapon type 0xE.
*/
VOID pl_w0e_t2_init(ENEMY_WORK* pEm);

/*
    No per-equip init for weapon type 0xF.
*/
VOID pl_w0f_t2_init(ENEMY_WORK* pEm);

/*
    No per-equip init for weapon type 0x10.
*/
VOID pl_w10_t2_init(ENEMY_WORK* pEm);

/*
    Init for weapon type 0x11: calls Tama_decrease_i for this weapon type.
*/
VOID pl_w11_t2_init(ENEMY_WORK* pEm);

/*
    No per-equip init for weapon type 0x12.
*/
VOID pl_w12_t2_init(ENEMY_WORK* pEm);

// t2 weapon move table
/*
    Plays the sound for this motion frame when the frame word has bit
    0x100000 set; the sound number is the frame's 0xF0000 nibble on top
    of the 0x1000001 base.
 */
VOID pl_w01_t2_move(ENEMY_WORK* pEm);

/*
    Weapon-2 per-frame ESP: muzzle dust at Move_cnt 1 and 3.
*/
VOID pl_w02_t2_move(ENEMY_WORK* pEm);

/*
    Weapon-3 per-frame ESP: muzzle dust at Move_cnt 1 and 3.
*/
VOID pl_w03_t2_move(ENEMY_WORK* pEm);

/*
    Weapon-4 per-frame ESP: muzzle dust at Move_cnt 1/4/7 and 3/6/10.
*/
VOID pl_w04_t2_move(ENEMY_WORK* pEm);

/*
    Weapon-5 per-frame ESP: muzzle dust at Move_cnt 1 and 4.
*/
VOID pl_w05_t2_move(ENEMY_WORK* pEm);

/*
    Weapon-6 per-frame ESP: muzzle dust at Move_cnt 1 and 4; clears STAT_BG_HOLD.
*/
VOID pl_w06_t2_move(ENEMY_WORK* pEm);

/* Weapon-7 per-frame ESP: muzzle dust at Move_cnt 1/26/27, plus the shared
   frame-sound check. */
VOID pl_w07_t2_move(ENEMY_WORK* pEm);

/*
    Weapon-8 per-frame ESP: muzzle dust at Move_cnt 1/5/6; clears STAT_BG_HOLD.
*/
VOID pl_w08_t2_move(ENEMY_WORK* pEm);

/* Weapon-9 per-frame ESP: five staggered muzzle-flash puffs at Move_cnt 1,
   gatling-start rotation/vibration at a Move_no-dependent frame, and the
   shared frame-sound check. */
VOID pl_w09_t2_move(ENEMY_WORK* pEm);

/* Weapon-0xA per-frame ESP: muzzle flash at Move_cnt 1, ammo-empty speed
   clear at Move_cnt 8, gatling-start rotation/vibration, and the shared
   frame-sound check. */
VOID pl_w0a_t2_move(ENEMY_WORK* pEm);

/*
    Same per-frame handling as pl_w0a_t2_move for weapon 0xB.
*/
VOID pl_w0b_t2_move(ENEMY_WORK* pEm);

/*
    Bow per-frame handling: only the shared frame-sound check.
*/
VOID pl_w0c_t2_move(ENEMY_WORK* pEm);

/*
    Weapon-0xD per-frame ESP at Move_cnt 2.
*/
VOID pl_w0d_t2_move(ENEMY_WORK* pEm);

/*
    No per-frame handling for weapon 0xE.
*/
VOID pl_w0e_t2_move(ENEMY_WORK* pEm);

/* Weapon-0xF per-frame ESP and vibration at Move_cnt % 3 == 1, plus a second
   ESP at Move_cnt % 6 == 1. */
VOID pl_w0f_t2_move(ENEMY_WORK* pEm);

/* Weapon-0x10 (flashlight) per-frame ESP and Plight_flg at Move_cnt % 3 == 1,
   plus sound at Move_cnt 1 and 11. */
VOID pl_w10_t2_move(ENEMY_WORK* pEm);

/*
    Weapon-0x11 per-frame ESP at Move_cnt 1.
*/
VOID pl_w11_t2_move(ENEMY_WORK* pEm);

/* Weapon-0x12 (gatling) per-frame ESP/vibration at Move_cnt % 3 == 1, plus a
   randomized second ESP at Move_cnt % 6 == 1. */
VOID pl_w12_t2_move(ENEMY_WORK* pEm);

// pl_mv05 weapon state sub-routines

/* Weapon-mode-1 state 3 (crossbow/bow water wade): plays water ESP effects
   near the feet, then steers toward the target and runs Joint_move. */
VOID pl_mv05_w1_t3(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG Key);

/* Weapon-mode-1 state 4 (reload): runs Joint_move, then on its finish frame
   either sets up the next magazine/ammo pickup or starts Tama_reload. */
VOID pl_mv05_w1_t4(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG Key);

/* Weapon-mode-1 state 5 (homing follow): picks a target via pl_mv05_sub, goes
   toward it with Goto00 while a timer runs, then advances to the finish state. */
VOID pl_mv05_w1_t5(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG Key);

/* Picks the next enemy target for pl_mv05_w1_t5 by scanning the enemy list
   for the closest valid, visible target not already engaged. */
VOID pl_mv05_sub(ENEMY_WORK* pEm);

// bow subsystem

/* Allocates and places one of the bow's six arrow parts (reusing a free one
   if any, else the next in round-robin order) for shot slot No. */
UCHAR pl_bow_init(ENEMY_WORK* pEm, ULONG No);

/*
    Resets all six of the bow's arrow parts to their unused, parked state.
*/
UCHAR pl_bow_clr(ENEMY_WORK* pEm);

/* Finds the nearest valid enemy target within Lim of pV, along direction Dir
   from Cdir_y, for the bow to aim at. */
ENEMY_WORK* Bow_Lim_dir_ck(VECTOR* pV, SHORT Cdir_y, ULONG Lim, SHORT Dir);

/* Runs one frame of each active bow arrow's state machine: launch, flight and
   homing, ground/wall impact, stick-in-target, and removal. */
VOID pl_bow(ENEMY_WORK* pEm);

// 3D aiming helpers

/* Steps Pdir by Add_dir toward Tdir, snapping straight to Tdir when already
   within one step; stores the result through pDir. */
LONG Goto_pro(LONG Tdir, LONG Pdir, LONG Add_dir, SHORT* pDir);

/*
    Converts a 3D offset vector pTs into yaw/pitch angles in pRot.
*/
VOID Bow_3D(SVECTOR* pTs, SVECTOR* pRot);

/*
    Computes the arctangent-based direction angle for a 2D offset (Vx, Vz).
*/
SHORT Rot_3D(LONG Vx, LONG Vz);

/* Scans the enemy list for an attack-box hit at pP/Cdir_y and applies W_no's
   damage to the first (or, with bit 0x10000 set, the matching) target. */
ULONG Pos_em_at_ck(VECTOR* pP, SHORT Cdir_y, ATTACK_WORK* pAtw, ULONG W_no);

/* Scans the enemy list for a target within Len of pP and applies Down_life
   either to that enemy (co-op partner) or to the player's own life. */
ULONG Pos_pl_at_ck(VECTOR* pP, ULONG Len, LONG Down_life);

/*
    Finds which of pTa's four bow-hit parts (from pBow_t) is closest to pM.
*/
ULONG Bow_goto_parts_no(ENEMY_WORK* pTa, MATRIX* pM, BOW_HIT_PARTS* pBow_t);

// Dispatch function type for the pl_mv05 tables (ENEMY_WORK from TYPES.H)
typedef VOID (*PL_MV05_FN)(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG Key);

// pl_mv05 dispatch tables
extern PL_MV05_FN pl_mv05_w_tbl[20];   // index (Type & 0xFFF) - 1
extern PL_MV05_FN pl_mv05_w2_tbl[];    // index Routine_2
extern PL_MV05_FN pl_mv05_w3_tbl[];    // index Routine_2
extern PL_MV05_FN pl_mv05_w0_tbl[7];   // index Routine_2
extern PL_MV05_FN pl_mv05_w1_tbl[6];   // index Routine_2
extern PL_MV05_FN pl_mv05_w4_tbl[];    // index Routine_2
extern PL_MV05_FN pl_mv05_w5_tbl[];    // index Routine_2

// pl_mv05 weapon-mode dispatchers

/*
    Dispatches to pl_mv05_w2_tbl[Routine_2] for weapon-mode group 2.
*/
VOID pl_mv05_w2(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG Key);

/*
    Weapon-mode-2 aim/ready state: handles weapon-switch and reload keys,
    steers the player, and runs Joint_move.
*/
VOID pl_mv05_w2_t1(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG Key);

/*
    Weapon-mode-2 firing state: inits the weapon on entry, fires its
    reach/at-check and per-frame routine, and handles the weapon-switch,
    reload and fire-release keys across its sub-states.
*/
VOID pl_mv05_w2_t2(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG Key);

/*
    Weapon-mode-2 reload/recovery state: runs Joint_move and, on its finish
    frame, sets up the magazine swap.
*/
VOID pl_mv05_w2_t4(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG Key);

/*
    Dispatches to pl_mv05_w3_tbl[Routine_2] for weapon-mode group 3.
*/
VOID pl_mv05_w3(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG Key);

/* Weapon-mode-3 (shotgun-style) firing state: inits and fires the weapon's
   at-check across two hit slots, plays its ESP effects, and steers the
   player while water-wading. */
VOID pl_mv05_w3_t2(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG Key);

/*
    Dispatches to pl_mv05_w4_tbl[Routine_2] for weapon-mode group 4.
*/
VOID pl_mv05_w4(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG Key);

/*
    Weapon-mode-4 firing state: inits the weapon, fires its at-check and
    per-frame routine, and steers the player while water-wading.
*/
VOID pl_mv05_w4_t2(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG Key);

/*
    Dispatches to pl_mv05_w5_tbl[Routine_2] for weapon-mode group 5.
*/
VOID pl_mv05_w5(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG Key);

/* Weapon-mode-5 (gatling) firing state: inits and spins up the gatling gun,
   fires its at-check and per-frame routine, and handles the reload and
   fire-release keys across its sub-states. */
VOID pl_mv05_w5_t2(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG Key);

// Globals defined in PL_WEP2.C
extern ATTACK_WORK3 Pl_w011[5];                // weapon 01 attack-work table, variant 1
extern ATTACK_SEQ Pl_w01_s1[7];                // weapon 01 attack-sequence table 1
extern ATTACK_SEQ Pl_w01_s0[7];                // weapon 01 attack-sequence table 0
extern ATTACK_WORK3 Pl_w012[5];                // weapon 01 attack-work table, variant 2
extern ATTACK_SEQ Pl_w01_s2[7];                // weapon 01 attack-sequence table 2
extern BOW_HIT_PARTS Pl_bow_hit_parts[48];     // bow hit-frame parts/ren4 index table
extern UCHAR Pl_weapon_kyan[19][3];            // per-weapon flags, row (Type & 0xFFF) - 1: [Id & 1] Foot_set_pl flag (bit 7) + volume (low 7 bits), [2] kyan-timer threshold
extern UCHAR Gun_jtg_bit[5];                   // Pl_weapon_tbl column select for a gun's judgement state
extern SHORT Bow_Room509[4];                   // stage 0x90004 bow aim-correction box, checked by Hani_ck
#endif // PL_WEP2_H
