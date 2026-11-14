/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\SCE2.H
 */

#ifndef SCE2_H
#define SCE2_H
#include "DEF\TYPES.H"

/* --------------------------------------------------------------------------
 *  Globals owned by SCE2.C
 * ------------------------------------------------------------------------ */
extern UCHAR Itp_check_sum[100];          // item TIM checksums
extern SCE_EM_SET_WORK* pSce_em;          // enemy-spawn record currently being applied

/* --------------------------------------------------------------------------
 *  Functions owned elsewhere, referenced by SCE2.C
 * ------------------------------------------------------------------------ */
VOID Esp_kill_all(VOID);
VOID Pad_vib_set0(LONG Time, LONG Attr);
VOID Pad_vib_set1(LONG Time, LONG Power, LONG Attr);
VOID Pad_vib_fade_set(LONG Time, LONG Pow_st, LONG Pow_ed, LONG Attr);

/* --------------------------------------------------------------------------
 *  Opcode handlers for effects (ESP and 3D sprites), player and enemy
 *  control, sound, lights, items, screen effects, and vibration.
 * ------------------------------------------------------------------------ */

/*
    plays a 3D sound effect at an object/enemy position (+ offset)
*/
ULONG Se_on(SCE_TASK* pSce);

/*
    replaces the upper 9 bits of a collision block's Id
*/
ULONG Sca_id_set(SCE_TASK* pSce);

/*
    starts a 2D ESP sprite effect at a fixed direction
*/
ULONG Sce_espr_on(SCE_TASK* pSce);

/*
    starts a 2D ESP sprite effect with an unsigned direction
*/
ULONG Sce_espr_on2(SCE_TASK* pSce);

/*
    starts a 3D ESP sprite effect at a fixed direction
*/
ULONG Sce_espr3d_on(SCE_TASK* pSce);

/*
    starts a 3D ESP sprite effect with an unsigned direction
*/
ULONG Sce_espr3d_on2(SCE_TASK* pSce);

/*
    kills one matrix's ESP sprite effect
*/
ULONG Sce_espr_kill(SCE_TASK* pSce);

/*
    kills an ESP sprite effect by index
*/
ULONG Sce_espr_kill2(SCE_TASK* pSce);

/*
    runs one step of an ESP sprite effect task
*/
ULONG Sce_espr_task(SCE_TASK* pSce);

/*
    adjusts an in-progress ESP sprite effect
*/
ULONG Sce_espr_control(SCE_TASK* pSce);

/*
    resolves a (kind, no) pair to the matrix of the player, sub-player, an
    enemy, an object, or a body part
*/
MATRIX* Get_matrix(SCHAR Work_kind, SCHAR Work_no);

/*
    sets an enemy's motion number and move flags
*/
ULONG Plc_motion(SCE_TASK* pSce);

/*
    sets an enemy's walk/run/back motion speed and destination
*/
ULONG Plc_dest(SCE_TASK* pSce);

/*
    sets an enemy's aim routine
*/
ULONG Plc_gun(SCE_TASK* pSce);

/*
    reproduces a dead-store sequence from the aim-effect handler
*/
ULONG Plc_gun_eff(SCE_TASK* pSce);

/*
    sets an enemy's neck-tracking mode and target point
*/
ULONG Plc_neck(SCE_TASK* pSce);

/*
    resets an enemy's routine and neck/type flags
*/
ULONG Plc_ret(SCE_TASK* pSce);

/*
    pushes the current routine into R_no_bak, or restores it when the
    routine is already the stop marker
*/
ULONG Plc_stop(SCE_TASK* pSce);

/*
    sets, ORs, or XORs an enemy's Sce_flg
*/
ULONG Plc_flg(SCE_TASK* pSce);

/*
    sets an enemy's Sce_free0 or Sce_free1
*/
ULONG Plc_rot(SCE_TASK* pSce);

/*
    sets an enemy's move counter
*/
ULONG Plc_cnt(SCE_TASK* pSce);

/*
    spawns an enemy from the record's set unless its enemy flag is already
    set
*/
ULONG Sce_em_set(SCE_TASK* pSce);

/*
    rolls a random chance, sets or clears the matching flag, then spawns an
    enemy as Sce_em_set
*/
ULONG Sce_em_set2(SCE_TASK* pSce);

/*
    tests a pad key mask against the held key state
*/
ULONG Sce_key_ck(SCE_TASK* pSce);

/*
    tests a pad key mask against the just-pressed key state
*/
ULONG Sce_trg_ck(SCE_TASK* pSce);

/*
    forwards a BGM control word to the sound driver
*/
ULONG Sce_bgm_control(SCE_TASK* pSce);

/*
    forwards a BGM table-select word to the sound driver
*/
ULONG Sce_bgmtbl_set(SCE_TASK* pSce);

/*
    starts a screen fade and the matching colour-fill rectangle
*/
ULONG Sce_fade_set(SCE_TASK* pSce);

/*
    adjusts an in-progress screen fade's colour-fill rectangle
*/
ULONG Sce_fade_adjust(SCE_TASK* pSce);

/*
    starts XA playback on a track and sets the XA-voice status flag
*/
ULONG Xa_on(SCE_TASK* pSce);

/*
    sets the CD XA volume
*/
ULONG Xa_vol(SCE_TASK* pSce);

/*
    toggles a temporary SE volume scale
*/
ULONG Se_vol(SCE_TASK* pSce);

/*
    runs a screen-shake: 240 line_trans calls with the given amplitude/offset
*/
ULONG Sce_shake_on(SCE_TASK* pSce);

/*
    starts a line-transition screen effect
*/
ULONG Sce_line_start(SCE_TASK* pSce);

/*
    runs one step of a line-transition screen effect
*/
ULONG Sce_line_main(SCE_TASK* pSce);

/*
    ends a line-transition screen effect
*/
ULONG Sce_line_end(SCE_TASK* pSce);

/*
    allocates and fills blocks of water-division polygons in pFree_work
*/
ULONG Mizu_div_set(SCE_TASK* pSce);

/*
    returns 1 when the given item is held, 0 otherwise
*/
ULONG Keep_Item_ck(SCE_TASK* pSce);

/*
    compares the equipped item's count against a value
*/
ULONG Sce_Item_cmp(SCE_TASK* pSce);

/*
    removes an item slot entirely
*/
ULONG Sce_Item_lost(SCE_TASK* pSce);

/*
    removes a count of an item, clearing the slot when it reaches 0
*/
ULONG Sce_Item_lost2(SCE_TASK* pSce);

/*
    equips a weapon item (0 unequips)
*/
ULONG Weapon_chg(SCE_TASK* pSce);

/*
    loads an item TIM from the ITP file and registers its icon(s)
*/
ULONG Sce_Item_get(SCE_TASK* pSce);

/*
    sets an enemy shadow work's colour and UV offsets
*/
ULONG Kage_set(SCE_TASK* pSce);

/*
    sets one axis of a cutscene light's position
*/
ULONG Light_pos_set(SCE_TASK* pSce);

/*
    sets a cutscene light's intensity
*/
ULONG Light_kido_set(SCE_TASK* pSce);

/*
    sets a cutscene light's colour
*/
ULONG Light_color_set(SCE_TASK* pSce);

/*
    sets one axis of an indexed cutscene light's position
*/
ULONG Light_pos_set2(SCE_TASK* pSce);

/*
    sets an indexed cutscene light's intensity
*/
ULONG Light_kido_set2(SCE_TASK* pSce);

/*
    sets an indexed cutscene light's colour
*/
ULONG Light_color_set2(SCE_TASK* pSce);

/*
    sets the screen's vertical scroll offset
*/
ULONG Sce_scr_move(SCE_TASK* pSce);

/*
    sets or clears a room floor entry's flag bit
*/
ULONG Flr_set(SCE_TASK* pSce);

/*
    starts movie playback
*/
ULONG Movie_on(SCE_TASK* pSce);

/*
    splice (partner) return: resets routine, takes the saved life
*/
ULONG Splc_ret(SCE_TASK* pSce);

/*
    splice (partner) departure: resets routine and sub-player status
*/
ULONG Splc_sce(SCE_TASK* pSce);

/*
    restores the sub-player's life to full after an event
*/
ULONG Evt_next2(SCE_TASK* pSce);

/*
    enables mirror-matrix rendering with the given plane
*/
ULONG Mirror_set(SCE_TASK* pSce);

/*
    sets a body part's blown-off colour and shift fields
*/
ULONG Sce_parts_bomb(SCE_TASK* pSce);

/*
    sets a body part's fallen-off position fields
*/
ULONG Sce_parts_down(SCE_TASK* pSce);

/*
    updates the collision-change parameters of the matching Cc_work entry
*/
ULONG Col_chg_set(SCE_TASK* pSce);

/*
    heals the player to full life and clears poison
*/
ULONG Plc_heal(SCE_TASK* pSce);

/*
    shows a map hint on the status screen
*/
ULONG St_map_hint(SCE_TASK* pSce);

/*
    line-checks between two enemies' positions; 1 when clear
*/
ULONG Sce_em_pos_ck(SCE_TASK* pSce);

/*
    returns 1 when the player is poisoned
*/
ULONG Poison_ck(SCE_TASK* pSce);

/*
    clears the player's poison state
*/
ULONG Poison_clr(SCE_TASK* pSce);

/*
    requests a small-motor rumble (Time, Attr)
*/
ULONG Vib_set0(SCE_TASK* pSce);

/*
    requests a large-motor rumble (Time, Power, Attr)
*/
ULONG Vib_set1(SCE_TASK* pSce);

/*
    requests a large-motor rumble ramp (Time, Pow_st, Pow_ed, Attr)
*/
ULONG Vib_fade_set(SCE_TASK* pSce);

#endif // SCE2_H
