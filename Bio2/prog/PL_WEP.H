/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\PL_WEP.H
 */

#ifndef PL_WEP_H
#define PL_WEP_H

#include "DEF\TYPES.H"
#include "STATUS.H"

// box tested by Attack_r_ck0 / Attack_r_ck1
struct tagATTACK_WORK
{
    SHORT Off_x;    // local X of the box's near edge (Attack_r_ck1; the box turns with Cdir_y)
    SHORT Off_z;    // negated local Z of the box centre
    SHORT R_x;      // a quarter of the box length along local X, from Off_x
    SHORT Half_R_z; // a quarter of the box half width along local Z
};

// Attack structs used by the weapon tables (Pl_weapon_tbl and the data in def\ATTACK.H)
struct tagATTACK_SEQ
{
    UCHAR Tbl_no;   // At_work_top row; 0xFF = no hit check on this step, 0xFE = restart at step 0
    UCHAR Timer;    // Attw_timer value loaded when the step starts; Weapon_at_ck does nothing while it is 0xFF
};

struct tagATTACK_WEAPON_TBL
{
    ATTACK_WORK3* At_work_top;   // weapon's attack-work table
    ATTACK_SEQ* At_seq_top;      // weapon's attack-sequence table
};

struct tagATTACK_WORK3
{
    UCHAR Status;        // status flag; unused in this source tree
    UCHAR Ck_kin;        // near box check mode for Set_MinMax; 0 = box not tested
    UCHAR Ck_tyu;        // mid box check mode, as Ck_kin
    UCHAR Ck_en;         // far box check mode, as Ck_kin
    SHORT Off0_x;        // near-range hit box X offset
    SHORT Off0_z;        // near-range hit box Z offset
    SHORT R0_x;          // near-range hit box X radius
    SHORT Half0_R_z;     // near-range hit box half Z radius
    SHORT Off1_x;        // mid-range hit box X offset
    SHORT Off1_z;        // mid-range hit box Z offset
    SHORT R1_x;          // mid-range hit box X radius
    SHORT Half1_R_z;     // mid-range hit box half Z radius
    SHORT Off2_x;        // far-range hit box X offset
    SHORT Off2_z;        // far-range hit box Z offset
    SHORT R2_x;          // far-range hit box X radius
    SHORT Half2_R_z;     // far-range hit box half Z radius
};

// ejected magazine settings (Pl_mag, PL_WEP.C)
struct tagPL_MAG_TBL
{
    UCHAR Parts_no; // player model part that is ejected
    CHAR V_y;       // initial vertical speed
    UCHAR V_xz;     // initial horizontal speed
    UCHAR Flg;      // bounce/placement flags, stored into the part's Timer3
    SHORT Dir;      // heading offset added to the player's Cdir_y
};

struct tagATTACK_WEAPON_EM
{
    ULONG Damage;       // three 10-bit damage values at bit n * 10. n: for Weapon_at_ck the attack box
                         // (ATTACK_WORK3 Off0_x..Off2_x), for Pos_em_at_ck W_no bits 28-31
    ULONG SubDamage;     // three 3-bit part damage values at bit n * 3 (Weapon_at_ck), and three
                         // 7-bit Damage_cnt values at bit 9 + n * 7 (Pos_em_at_ck always uses n = 0)
    SHORT Jyo_ue;        // upper edge (smaller y) of the top (jyo) height band
    SHORT Jyo_ge;        // lower edge (larger y) of the top (jyo) height band
    SHORT Tyu_ue;        // upper edge of the middle (tyu) height band
    SHORT Tyu_ge;        // lower edge of the middle (tyu) height band
    SHORT Ge_ue;         // upper edge of the bottom (ge) height band
    SHORT Ge_ge;         // lower edge of the bottom (ge) height band
};

// declared only: no code uses this type
struct tagATTACK_WEAPON_EM_REN
{
    SHORT Tyu_ue;
    SHORT Tyu_ge;
};

typedef VOID (*PL_WEP_FN)(ENEMY_WORK* pEm);

// Globals defined in PL_WEP.C

extern ATTACK_WEAPON_TBL Pl_weapon_tbl[19][3];     // index (Type & 0xFFF) - 1, then Gun_jtg_bit[..]
extern ATTACK_WEAPON_EM Em34_damage_tbl0[19];      // first-form damage table, stored into pEnemy_damage_tbl by EM34
extern ATTACK_WEAPON_EM Em34_damage_tbl1[19];      // second-form damage table, stored into pEnemy_damage_tbl by EM34
extern ATTACK_WEAPON_EM* pEnemy_damage_tbl[48];    // per-enemy damage tables, indexed by Id - 0x10 (def\ATTACK.H)
extern UCHAR Gun_jtg_bit[5];                       // Pl_weapon_tbl column by aim-angle index (1, 2, 4 give 0, 1, 2)

// partial-field access at byte offset 'off'
#define PL_AT(T, p, off)    (*(T*)((CHAR*)(p) + (off)))

/*
    load the model file of the player's weapon after the first 20 parts
    at G.pPl_emd_top: file Plw_no[Id] + (Type & 0xFFF); Id 15 adds only
    1 when the weapon number is nonzero; without DISC2, Id 8/10 with
    weapon 2 load PL08W02_PLW. set the pSub0 seq/kan table pointers,
    upload its TIM and CLUT, build the weapon parts (adding them to
    Parts_num), give body part 11 the first one's model and packets and
    run Pl_weapon_init[Type & 0xFFF]
 */
VOID Pl_weapon_ch(ENEMY_WORK* pEm);

/*
    weapon-equip set-up that does nothing
 */
VOID Non_init(ENEMY_WORK* pEm);

/*
    equip set-up for weapons 2-6: hang the extra weapon part (16; 20 for
    odd Id below 10; 17 for Id 14) hidden under body part 11. weapon 2
    also edits Pl_weapon_kyan[1][0]: sets bit 7, or stores 3 for Id 8/10
    (the 3 stays until stored over, later calls only add bit 7)
 */
VOID Plw02_init(ENEMY_WORK* pEm);

/*
    equip set-up for weapons 9-11: hang two weapon parts (from 20, or 17
    for Id 14) under body part 11, the first shown with Timer3 = 0xFF,
    the second hidden
 */
VOID Plw09_init(ENEMY_WORK* pEm);

/*
    equip set-up for weapon 12 (bow): set up six pairs of parts (from 20,
    or 17 for Id 14). the first of each pair hangs under body part 11 and
    has its first Free byte set to 0xFF (slot free), the second hangs
    under the first. only the first pair's Be_flg is cleared
 */
VOID Plw0c_init(ENEMY_WORK* pEm);

/*
    equip set-up for weapons 15 and 16: hang the extra weapon part (16;
    20 for odd Id below 10; 17 for Id 14) hidden under body part 11, at
    another offset for weapon 16
 */
VOID Plw0f_init(ENEMY_WORK* pEm);

/*
    equip set-up for weapon 18: hang the weapon part (16; 20 for odd Id
    below 10; 17 for Id 14) under body part 11, shown, with timers and
    angles cleared and a per-Id offset. the identity matrix is always
    copied into part 16's M, whichever part is chosen
 */
VOID Plw12_init(ENEMY_WORK* pEm);

/*
    subtract the weapon's part count (half the object count read from
    before body part 11's pTmd) from Parts_num
 */
VOID Weapon_cls(ENEMY_WORK* pEm);

/*
    empty function
 */
VOID Init_W_Tool(VOID);

/*
    empty function
 */
VOID W_Tool(VOID);

/*
    when G.Enemy_num is nonzero, rewind pEm's attack sequence to step 0
    and load that step's timer
 */
VOID init_Weapon_at(ENEMY_WORK* pEm, ATTACK_WEAPON_TBL* At_tbl_top);

/*
    one frame of a weapon attack. W_no bits 16 and up are the damage
    table row (weapon number - 1). steps the attack sequence, tests the
    three attack boxes against each enemy from G.pEnemy[2] (skipping
    inactive and dead ones, a nonzero Damage_cnt, Type bits (EM_TYPE_STOP_FLG | EM_TYPE_SCE_FLG) and
    a blocked line of sight) and picks the nearest one hit. with W_no
    bit 15 returns that enemy (0 if none) without damaging it (tested
    enemies' Damage_flg is still rewritten); otherwise applies damage
    and sets its damage state. for row 0x12 the damage comes from row 4
    or row 1 at random, and Routine_1 is then set as for row 5 or row 2.
    returns 0 when idle (or no enemies), 0xFF on no hit, else the part
    code + 1 of the last part hit, which can belong to a farther enemy.
    Rnd() is read as a full word (declared int in this object)
 */
ULONG Weapon_at_ck(ENEMY_WORK* pEm, ULONG W_no, ATTACK_WEAPON_TBL* At_tbl_top);

/*
    set *pMax / *pMin to the top and bottom y of the height band selected
    by the lowest set bit of Ck_flg (bits 0-2: Ge band moved down 2/3,
    1/3, 0 of its height; 3: Tyu; 4-6: Jyo moved up 0, 1/3, 2/3).
    returns (top - bottom) / 3 of the base band, a negative value.
    Ck_flg must not be 0 (the bit search would not end); with bit 7
    alone no output is set and the return value is uninitialised
 */
LONG Set_MinMax(ATTACK_WEAPON_EM* pAwe, UCHAR Ck_flg, LONG* pMax, LONG* pMin);

/*
    return 1 if pPm's x/z lies inside the rectangle pAt describes in
    pOm's M frame: x from Off_x to Off_x + 4 * R_x, z within
    4 * Half_R_z of -Off_z. y is not tested
 */
ULONG Attack_r_ck0(MODEL_WORK* pOm, MODEL_WORK* pPm, ATTACK_WORK* pAt);

/*
    as Attack_r_ck0, for a rectangle framed at point pH with heading
    Cdir_y, testing the point pT
 */
ULONG Attack_r_ck1(VECTOR* pH, SHORT Cdir_y, VECTOR* pT, ATTACK_WORK* pAt);

/*
    store in pEm->pEnemy_ptr the nearest live enemy with a clear line of
    sight, within ground distance LL (0: any distance). enemies with
    Type bit 0x2000 are used only when no other qualifies, and LL does
    not limit them. returns 1, or 0 after storing pEm itself
 */
ULONG Em_ck(ENEMY_WORK* pEm, ULONG LL);

/*
    replace the EM_BE_AIM_MASK field by one bit comparing Ck_pos_y with weapon
    Type's height window. its base is (Pos_y + the Ghand_len hand
    height) * Parts0_pos_y / 4096, its edges Ghand_len [0] and [1] from
    there (Id 14 with weapon 13 uses row 12, column 2): EM_BE_AIM_UP above
    it, bit 29 below it, bit 30 inside
 */
VOID Hand_ck(ENEMY_WORK* pEm, LONG Ck_pos_y, SHORT Type);

/*
    start the magazine drop, if Pl_wep_mag_type[weapon - 1] is nonzero:
    take the part of that Pl_mag entry (+4 for odd Id below 10, +1 for
    Id 14 or 65), set Be_flg bits 0x41, place it from body part 11 and
    set its fall speed, one bounce, flags and ground-plane velocity
 */
VOID Mag_set(ENEMY_WORK* pEm);

/*
    one frame of the magazine drop started by Mag_set: while the part's
    Be_flg bit 0 is set, fall, bounce once at the saved ground height
    (clearing bit 0 on the next contact), and tumble and drift (before
    the bounce only with Pl_mag Flg bit 0). Flg bit 1 reverses the
    drift at the bounce half the time
 */
VOID Mag_down(ENEMY_WORK* pEm);

/*
    clear Timer0, Timer2 and Timer3 of part 20 (17 for Id 14), which
    restarts G_rot from the first table entry
 */
VOID G_rot_st(ENEMY_WORK* pEm);

/*
    for weapons 9-11: unless the part's Timer3 is 0xFF, set Cdir_z of
    part 20 (17 for Id 14) to the next G_rot_data_z entry; the 0x8000
    entry sets the angle to 0 and Timer3 to 0xFF
 */
VOID G_rot(ENEMY_WORK* pEm);

/*
    set Timer2 of the gatling part (16; 20 for odd Id below 10; 17 for
    Id 14), so the next Gat_rot speeds the spin up
 */
VOID Gat_lp_st(ENEMY_WORK* pEm);

/*
    for weapon 18: raise the spin speed by 0x20 (max 0x200) if
    Gat_lp_st was called, else lower it by 8 (min 0), turn the part's
    Cdir_y by it and clear the request
 */
VOID Gat_rot(ENEMY_WORK* pEm);

/*
    spawn four effects at height pEm->Water under part 0, heading
    Cdir_y minus a random amount and four different offsets.
    Rnd() is read as a full word (declared int in this object)
 */
VOID Pl_water(ENEMY_WORK* pEm);

/*
    empty pad handler for pl_mv05
 */
VOID pl_mv05_pad(ENEMY_WORK* pEm, ULONG Key, ULONG Key_trg);

/*
    run pl_mv05_w0_tbl[Routine_2] (weapon 1)
 */
VOID pl_mv05_w0(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG Key);

/*
    weapon 1 attack state: play the swing for the aim angle, test the
    blade point with Pos_em_at_ck during Move_cnt 7-11, spawn water,
    hit and (Id 13) other effects. if a point ahead of it meets the
    ground in Move_cnt 7-12, go to pl_mv05_w0_t6. ends in state 1 when
    the motion finishes or the aim key is released late enough.
    Rnd() is read as a full word (declared int in this object)
 */
VOID pl_mv05_w0_t2(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG Key);

/*
    weapon 1 state after the blade meets the ground: play the motion set
    by pl_mv05_w0_t2, then return to state 1
 */
VOID pl_mv05_w0_t6(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG Key);

/*
    run pl_mv05_w1_tbl[Routine_2]
 */
VOID pl_mv05_w1(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG Key);

/*
    weapon-raising state, first in every pl_mv05 table: start motion 9
    at level aim and pick a target with Em_ck (weapon 1: within 5000,
    or 30000 in two stage/room cases). turn toward it unless
    MUGEN_MANUAL_AIM or both SYS_ALT_DATA_SET and SYS_ALT_DEATH_FX
    are set. the aim-down trigger picks again once within 3000. allows
    turning and goes to state 1 at the motion's end; except for weapons
    14 and 17 up/down can cut it short. splashes in water.
    Rnd() is read as a full word (declared int in this object)
 */
VOID pl_mv05_w1_t0(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG Key);

/*
    aiming state: play the idle motion of the aim angle, follow up/down
    (not weapon 17, which instead sets STAT_TAMA_PENDING each frame)
    and turning. releasing aim goes to state 3, L1 to state 5 (not with
    MUGEN_MANUAL_AIM or both SYS_ALT_DATA_SET and SYS_ALT_DEATH_FX),
    fire with ammo to state 2; a fire trigger without ammo goes to
    reload state 4 or plays arms bank sound 1 (always for weapons
    9-11)
 */
VOID pl_mv05_w1_t1(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG Key);

/*
    firing state: on entry run the weapon's t2 init, pick the attack
    table from the hand height, and start effects and vibration. each
    frame run Weapon_at_ck (not for weapons 9-12), the weapon's t2
    routine, turning and water effects; weapons 6 and 8 (except Id 11)
    also move by the motion's speed. return to state 1 at the motion's
    end or on aim release after the Pl_weapon_kyan[][2] frame (that
    release frame skips the t2 routine and water effects).
    Rnd() is read as a full word (declared int in this object)
 */
VOID pl_mv05_w1_t2(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG Key);

/*
    queue the weapon's Pl_vib_tbl row: a small-motor vibration, a
    large-motor one and a large-motor fade delayed by the second one's
    time. uses Type unmasked
 */
VOID Pl_weapon_vib(ENEMY_WORK* pEm);

#endif // PL_WEP_H
