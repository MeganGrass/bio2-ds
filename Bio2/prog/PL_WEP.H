/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\PL_WEP.H
 */
#ifndef PL_WEP_H
#define PL_WEP_H
#include "DEF\TYPES.H"
#include "PLAYER.H"
#include "MAIN.H"
#include "PL_WEP2.H"

struct tagATTACK_WEAPON_EM
{
    ULONG Damage;       // three 10-bit damage values at bit n * 10; value n applies when attack
                         // box n of the weapon (ATTACK_WORK3 Off0_x..Off2_x, box 0 nearest) hits
    ULONG SubDamage;     // three 3-bit part damage values at bit n * 3, and three 7-bit
                         // Damage_cnt values at bit 9 + n * 7; n is the attack box as for Damage
    SHORT Jyo_ue;        // upper bound of the top (jyo) reach band
    SHORT Jyo_ge;        // lower bound of the top (jyo) reach band
    SHORT Tyu_ue;        // upper bound of the middle (tyu) reach band
    SHORT Tyu_ge;        // lower bound of the middle (tyu) reach band
    SHORT Ge_ue;         // upper bound of the bottom (ge) reach band
    SHORT Ge_ge;         // lower bound of the bottom (ge) reach band
};

/* Loads the weapon model for the player's current weapon into the parts area. The file comes from
   Plw_no[Id] plus the weapon variant (Type & 0xFFF); Id 15 uses the Plw_no[15] base plus one when a
   variant is set, and Id 8/10 with variant 2 use the PL08W02 file. The data is read with Cd_read and
   the offset table at its head is then resolved against the read buffer. */
VOID Pl_weapon_ch(ENEMY_WORK* pEm);

/*
    No-op weapon-equip init.
*/
VOID Non_init(ENEMY_WORK* pEm);

/* Weapon-equip init for weapon type 2: positions the weapon's hand-hung part
   (parts offset depends on Id) and sets its pSuper/pOya_parts links. */
VOID Plw02_init(ENEMY_WORK* pEm);

/* Weapon-equip init for weapon type 9: places the two parts of the weapon
   onto the hand part and sets their pSuper/pOya_parts links. */
VOID Plw09_init(ENEMY_WORK* pEm);

/* Weapon-equip init for the gatling gun (weapon type 0xC): places all six of
   its parts, each linked to the hand part's matrix. */
VOID Plw0c_init(ENEMY_WORK* pEm);

/* Weapon-equip init for weapon type 0xF: positions the weapon's hand-hung
   part, with a different offset for weapon type 0x10. */
VOID Plw0f_init(ENEMY_WORK* pEm);

/* Weapon-equip init for weapon type 0x12: positions the weapon part and
   clears its timers, with per-Id offset variants. */
VOID Plw12_init(ENEMY_WORK* pEm);

/*
    Releases the weapon's parts allocation from Parts_num.
*/
VOID Weapon_cls(ENEMY_WORK* pEm);

/*
    No-op.
*/
VOID Init_W_Tool(VOID);

/*
    No-op.
*/
VOID W_Tool(VOID);

/*
    Resets At_tbl_top's attack-sequence index and reloads its first timer.
*/
VOID init_Weapon_at(ENEMY_WORK* pEm, ATTACK_WEAPON_TBL* At_tbl_top);

/* Advances At_tbl_top's attack sequence and, on an active attack frame, scans
   the enemy list for a hit and applies its damage. */
ULONG Weapon_at_ck(ENEMY_WORK* pEm, ULONG W_no, ATTACK_WEAPON_TBL* At_tbl_top);

/*
    Resolves an attack-box reach check's min/max Y band from Ck_flg's bit set.
*/
LONG Set_MinMax(ATTACK_WEAPON_EM* pAwe, UCHAR Ck_flg, LONG* pMax, LONG* pMin);

/*
    Checks whether pOm's attack reach box overlaps pPm's position.
*/
ULONG Attack_r_ck0(MODEL_WORK* pOm, MODEL_WORK* pPm, ATTACK_WORK* pAt);

/*
    Checks whether an attack reach box placed at pH/Cdir_y overlaps pT.
*/
ULONG Attack_r_ck1(VECTOR* pH, SHORT Cdir_y, VECTOR* pT, ATTACK_WORK* pAt);

/* Finds the nearest valid enemy target within LL (or the nearest "special"
   target if none in range) and stores it to pEm->pEnemy_ptr. */
ULONG Em_ck(ENEMY_WORK* pEm, ULONG LL);

/* Sets one of pEm's Be_flg hand-height bits (upper/middle/lower) from
   Ck_pos_y against the weapon Type's hand-reach band. */
VOID Hand_ck(ENEMY_WORK* pEm, LONG Ck_pos_y, SHORT Type);

/* Shows the magazine part for the current weapon. Pl_wep_mag_type[weapon - 1] gives the magazine
   slot (plus one) in Pl_mag; the enemy's sin-parts list is offset to that part, with an extra step
   for odd Ids below 10 and for Ids 14 and 65. The part's visibility bits (0x41) are then set. */
VOID Mag_set(ENEMY_WORK* pEm);

/* Runs the ejected-magazine drop/bounce animation for the current weapon's
   magazine part. */
VOID Mag_down(ENEMY_WORK* pEm);

/*
    Clears the gatling-gun barrel's rotation timers.
*/
VOID G_rot_st(ENEMY_WORK* pEm);

/*
    Steps the gatling-gun barrel's rotation through G_rot_data_z while it is spinning up or down.
*/
VOID G_rot(ENEMY_WORK* pEm);

/*
    Starts the gatling-gun loop-fire timer on its part.
*/
VOID Gat_lp_st(ENEMY_WORK* pEm);

/* Advances the gatling-gun barrel's spin speed toward or away from full
   speed and applies the resulting rotation. */
VOID Gat_rot(ENEMY_WORK* pEm);

/*
    Spawns the four water-ripple ESP effects around the player while standing in water.
*/
VOID Pl_water(ENEMY_WORK* pEm);

/*
    No-op pad handler for pl_mv05.
*/
VOID pl_mv05_pad(ENEMY_WORK* pEm, ULONG Key, ULONG Key_trg);

/*
    Dispatches to pl_mv05_w0_tbl[Routine_2] for weapon-mode group 0.
*/
VOID pl_mv05_w0(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG Key);

/* Weapon-mode-0 firing state: inits the weapon, then advances its motion and
   fires its reach/at-check per frame, with an Id-13-specific ESP effect. */
VOID pl_mv05_w0_t2(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG Key);

/*
    Weapon-mode-0 recovery/follow-up state after pl_mv05_w0_t2.
*/
VOID pl_mv05_w0_t6(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG Key);

/*
    Dispatches to pl_mv05_w1_tbl[Routine_2] for weapon-mode group 1.
*/
VOID pl_mv05_w1(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG Key);

/* Weapon-mode-1 firing state: inits the weapon, then advances its motion and
   fires its reach/at-check per frame. */
VOID pl_mv05_w1_t0(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG Key);

/*
    Weapon-mode-1 recovery/follow-up state after pl_mv05_w1_t0.
*/
VOID pl_mv05_w1_t1(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG Key);

/* Weapon-mode-1 knife/melee swing state: advances the swing motion and runs
   the reach/at-check at the swing's active frames. */
VOID pl_mv05_w1_t2(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG Key);

extern UCHAR Pl_vib_tbl[18][6];    // pad-vibration table, row (Type & 0xFFF) - 2

// partial-field access at byte offset 'off' (decompiler _N_M_ form)
#define PL_AT(T, p, off)    (*(T*)((CHAR*)(p) + (off)))

typedef VOID (*PL_WEP_FN)(ENEMY_WORK* pEm);
extern PL_WEP_FN Pl_weapon_init[20];       // weapon-equip init dispatch table, index Type & 0xFFF
extern PL_WEP_FN pl_mv05_t2_init[19];      // weapon-aim init dispatch table, index (Type & 0xFFF) - 1
extern PL_WEP_FN pl_mv05_t2_spr[19];       // weapon-aim sprite dispatch table, index (Type & 0xFFF) - 1
extern const CHAR s_WEP_DATA_80010fe4[];   // Cd_read file name string (.rdata)

VOID Pl_view_esp_set(ENEMY_WORK* pEm, PARTS_W* pParts);    // PLAYER.C
VOID Pad_vib_set0(LONG Time, LONG Attr);                   // PAD.C
VOID Pad_vib_set1(LONG Time, LONG Power, LONG Attr);       // PAD.C
VOID Pad_vib_fade_set(LONG Time, LONG Pow_st, LONG Pow_ed, LONG Attr);    // PAD.C

/*
    Fires the pad vibration for the current weapon type from its Pl_vib_tbl row.
*/
VOID Pl_weapon_vib(ENEMY_WORK* pEm);

// Globals defined in PL_WEP.C
extern ATTACK_WEAPON_EM Em10_damage_tbl[19];       // Em10 attack-damage table
extern ATTACK_WEAPON_EM Em15_damage_tbl[19];       // Em15 attack-damage table
extern ATTACK_WEAPON_EM Em20_damage_tbl[19];       // Em20 attack-damage table
extern ATTACK_WEAPON_EM Em21_damage_tbl[19];       // Em21 attack-damage table
extern ATTACK_WEAPON_EM Em22_damage_tbl[19];       // Em22 attack-damage table
extern ATTACK_WEAPON_EM Em24_damage_tbl[19];       // Em24 attack-damage table
extern ATTACK_WEAPON_EM Em23_damage_tbl[19];       // Em23 attack-damage table
extern ATTACK_WEAPON_EM Em25_damage_tbl[19];       // Em25 attack-damage table
extern ATTACK_WEAPON_EM Em27_damage_tbl[19];       // Em27 attack-damage table
extern ATTACK_WEAPON_EM Em28_damage_tbl[19];       // Em28 attack-damage table
extern ATTACK_WEAPON_EM Em29_damage_tbl[19];       // Em29 attack-damage table
extern ATTACK_WEAPON_EM Em2d_damage_tbl[19];       // Em2d attack-damage table
extern ATTACK_WEAPON_EM Em2a_damage_tbl[19];       // Em2a attack-damage table
extern ATTACK_WEAPON_EM Em2b_damage_tbl[19];       // Em2b attack-damage table
extern ATTACK_WEAPON_EM Em2e_damage_tbl[19];       // Em2e attack-damage table
extern ATTACK_WEAPON_EM Em30_damage_tbl[19];       // Em30 attack-damage table
extern ATTACK_WEAPON_EM Em31_damage_tbl[19];       // Em31 attack-damage table
extern ATTACK_WEAPON_EM Em33_damage_tbl[19];       // Em33 attack-damage table
extern ATTACK_WEAPON_EM Em34_damage_tbl0[19];      // Em34 attack-damage table, variant 0
extern ATTACK_WEAPON_EM Em34_damage_tbl1[19];      // Em34 attack-damage table, variant 1
extern ATTACK_WEAPON_EM Em36_damage_tbl[19];       // Em36 attack-damage table
extern ATTACK_WEAPON_EM Em3a_damage_tbl[19];       // Em3a attack-damage table
extern ATTACK_WEAPON_EM Em3b_damage_tbl[19];       // Em3b attack-damage table
extern ATTACK_WORK3 PLW00_W[3];                    // weapon attack-work table used by Pl_weapon_tbl
extern ATTACK_SEQ PLW00_S[2];                      // weapon attack-sequence table used by Pl_weapon_tbl
extern ATTACK_WORK3 Pl_w0111[5];                   // weapon attack-work table used by Pl_weapon_tbl
extern ATTACK_SEQ Pl_w0111_s1[7];                  // weapon attack-sequence table used by Pl_weapon_tbl
extern ATTACK_WORK3 PLW02_W[3];                    // weapon attack-work table used by Pl_weapon_tbl
extern ATTACK_SEQ PLW02_S[2];                      // weapon attack-sequence table used by Pl_weapon_tbl
extern ATTACK_WORK3 PLW05_W[3];                    // weapon attack-work table used by Pl_weapon_tbl
extern ATTACK_SEQ PLW05_S[2];                      // weapon attack-sequence table used by Pl_weapon_tbl
extern ATTACK_WORK3 PLW13_W[3];                    // weapon attack-work table used by Pl_weapon_tbl
extern ATTACK_SEQ PLW13_S[4];                      // weapon attack-sequence table used by Pl_weapon_tbl
extern ATTACK_WORK3 PLW07_W[3];                    // weapon attack-work table used by Pl_weapon_tbl
extern ATTACK_SEQ PLW07_S[7];                      // weapon attack-sequence table used by Pl_weapon_tbl
extern ATTACK_WORK3 PLW08_W[3];                    // weapon attack-work table used by Pl_weapon_tbl
extern ATTACK_SEQ PLW08_S[9];                      // weapon attack-sequence table used by Pl_weapon_tbl
extern ATTACK_WORK3 PLW0E_W[3];                    // weapon attack-work table used by Pl_weapon_tbl
extern ATTACK_SEQ PLW0E_S[2];                      // weapon attack-sequence table used by Pl_weapon_tbl
extern ATTACK_WORK3 PLW0F_W[3];                    // weapon attack-work table used by Pl_weapon_tbl
extern ATTACK_SEQ PLW0F_S[3];                      // weapon attack-sequence table used by Pl_weapon_tbl
extern ATTACK_WORK3 PLW12_W[3];                    // weapon attack-work table used by Pl_weapon_tbl
extern ATTACK_SEQ PLW12_S[3];                      // weapon attack-sequence table used by Pl_weapon_tbl
extern ATTACK_WEAPON_TBL Pl_weapon_tbl[19][3];     // index (Type & 0xFFF) - 1, then Gun_jtg_bit[..]
extern ATTACK_WEAPON_EM* pEnemy_damage_tbl[48];    // index Id - 0x10
extern ATTACK_WORK3 Pl_w010[5];                    // weapon attack-work table used by Pl_weapon_tbl
extern USHORT Plw_no[16];                          // PLxxWxx_PLW names (FILECODE.H), by enemy Id
extern UCHAR W_at_ck[3][9];                        // weapon-reach distance-band check table
extern SHORT Ghand_len[19][4];                     // weapon hand-position length table, index (Type & 0xFFF) - 1
extern CHAR Mw_ck[16];                             // melee-weapon check table
extern UCHAR Pl_wep_mag_type[21];                  // magazine kind per weapon, index (Type & 0xFFF) - 1
extern PL_MAG_TBL Pl_mag[4];                       // magazine model/part table
extern SHORT G_rot_data_z[20];                     // gatling-gun rotation Z-speed table
#endif // PL_WEP_H
