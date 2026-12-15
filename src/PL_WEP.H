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

#include "TYPES.H"

#include "EM_SUB.H"
#include "MD_SUB.H"
#include "STATUS.H"

#define PL_AT(T, p, off)    (*(T*)((CHAR*)(p) + (off)))    // *(T*) view of p at byte offset off

#define WEP_AT(wep_no, jtg)    ((((wep_no) - 1) << 16) | (jtg))    // Weapon_at_ck W_no: damage-table row wep_no - 1 in bits 16 up, aim index jtg low
#define WEP_AT_NO_DAMAGE       0x8000                                // W_no flag: find the enemy hit without damaging it

#define WEP_BAND_GE_DN2         0   // Set_MinMax band number: Ge band moved down 2/3 of its height
#define WEP_BAND_GE_DN1         1   // Set_MinMax band number: Ge band moved down 1/3
#define WEP_BAND_GE             2   // Set_MinMax band number: Ge band
#define WEP_BAND_TYU            3   // Set_MinMax band number: Tyu band; also selects W_at_ck row 1
#define WEP_BAND_JYO            4   // Set_MinMax band number: Jyo band
#define WEP_BAND_JYO_UP1        5   // Set_MinMax band number: Jyo band moved up 1/3
#define WEP_BAND_JYO_UP2        6   // Set_MinMax band number: Jyo band moved up 2/3

#define WEP_CK_NONE             0x00    // ATTACK_WORK3 Ck_* bits: box not tested
#define WEP_CK_GE_DN2           (1 << WEP_BAND_GE_DN2)
#define WEP_CK_GE_DN1           (1 << WEP_BAND_GE_DN1)
#define WEP_CK_GE               (1 << WEP_BAND_GE)
#define WEP_CK_TYU              (1 << WEP_BAND_TYU)
#define WEP_CK_JYO              (1 << WEP_BAND_JYO)
#define WEP_CK_JYO_UP1          (1 << WEP_BAND_JYO_UP1)
#define WEP_CK_JYO_UP2          (1 << WEP_BAND_JYO_UP2)
#define WEP_CK_UNSET            0x80    // selects no band: Set_MinMax sets no output

// W_at_ck row of a box from its Ck_* bits
#define SetWepCkRow(row, ck)    \
    if ((ck) & WEP_CK_TYU)      \
    {                           \
        row = 1;                \
    }                           \
    else                        \
    {                           \
        row = 0;                \
    }

typedef struct ATTACK_WORK
{
    SHORT Off_x;        // local X of the box's near edge
    SHORT Off_z;        // local Z of the box centre, negated
    SHORT R_x;          // box length along local X / 4
    SHORT Half_R_z;     // box half width along local Z / 4
} ATTACK_WORK;

typedef struct ATTACK_SEQ
{
    UCHAR Tbl_no;       // At_work_top row; 0xFF: no hit check on this step, 0xFE: restart at step 0
    UCHAR Timer;        // loaded into Attw_timer when the step starts; Weapon_at_ck does nothing while that is 0xFF
} ATTACK_SEQ;

typedef struct ATTACK_WORK3
{
    UCHAR Status;       // not read by any code
    UCHAR Ck_kin;       // near box: WEP_CK_* height-band bits for Set_MinMax
    UCHAR Ck_tyu;       // mid box, as Ck_kin
    UCHAR Ck_en;        // far box, as Ck_kin
    SHORT Off0_x;       // near box Off_x
    SHORT Off0_z;       // near box Off_z
    SHORT R0_x;         // near box R_x
    SHORT Half0_R_z;    // near box Half_R_z
    SHORT Off1_x;       // mid box Off_x
    SHORT Off1_z;       // mid box Off_z
    SHORT R1_x;         // mid box R_x
    SHORT Half1_R_z;    // mid box Half_R_z
    SHORT Off2_x;       // far box Off_x
    SHORT Off2_z;       // far box Off_z
    SHORT R2_x;         // far box R_x
    SHORT Half2_R_z;    // far box Half_R_z
} ATTACK_WORK3;

typedef struct ATTACK_WEAPON_TBL
{
    ATTACK_WORK3* At_work_top;  // hit boxes, indexed by ATTACK_SEQ.Tbl_no
    ATTACK_SEQ* At_seq_top;     // attack steps
} ATTACK_WEAPON_TBL;

typedef struct PL_MAG_TBL
{
    UCHAR Parts_no;     // body part index of the ejected magazine part
    CHAR V_y;           // initial vertical speed
    UCHAR V_xz;         // initial horizontal speed
    UCHAR Flg;          // stored in Timer3: bit 0 tumble before the bounce, bit 1 reverse the drift at the bounce half the time
    SHORT Dir;          // heading offset added to the player's Cdir_y
} PL_MAG_TBL;

typedef struct ATTACK_WEAPON_EM
{
    ULONG Damage;       // three 10-bit damages, level n at bit n * 10 (n: attack box in Weapon_at_ck, W_no bits 28-31 in Pos_em_at_ck)
    ULONG SubDamage;    // three 3-bit part damages at bit n * 3, then three 7-bit Damage_cnt values at bit 9 + n * 7 (Pos_em_at_ck: n = 0)
    SHORT Jyo_ue;       // top (jyo) height band, upper edge (smaller y)
    SHORT Jyo_ge;       // top (jyo) height band, lower edge (larger y)
    SHORT Tyu_ue;       // middle (tyu) height band, upper edge
    SHORT Tyu_ge;       // middle (tyu) height band, lower edge
    SHORT Ge_ue;        // bottom (ge) height band, upper edge
    SHORT Ge_ge;        // bottom (ge) height band, lower edge
} ATTACK_WEAPON_EM;

typedef struct ATTACK_WEAPON_EM_REN
{
    SHORT Tyu_ue;       // as ATTACK_WEAPON_EM.Tyu_ue; the type is not used
    SHORT Tyu_ge;       // as ATTACK_WEAPON_EM.Tyu_ge
} ATTACK_WEAPON_EM_REN;

typedef VOID (*PL_WEP_FN)(ENEMY_WORK* pEm);

extern ATTACK_WEAPON_TBL Pl_weapon_tbl[19][3];
extern ATTACK_WEAPON_EM Em34_damage_tbl0[19];
extern ATTACK_WEAPON_EM Em34_damage_tbl1[19];
extern ATTACK_WEAPON_EM* pEnemy_damage_tbl[48];
extern UCHAR Gun_jtg_bit[5];

/*
    load the weapon model (file Plw_no[Id] + weapon number) after the 20 body parts at G.pPl_emd_top,
    upload its texture and palette, build its parts (added to Parts_num), give body part 11 the first
    part's model and packets and run Pl_weapon_init[weapon]. also sets the pSub0 seq/kan table pointers.
    Id 15 loads Plw_no[15] + 1 for any weapon; without DISC2, Id 8 and 10 with weapon 2 load PL08W02_PLW

    pEm    player work
 */
VOID Pl_weapon_ch(ENEMY_WORK* pEm);

/*
    weapon set-up that does nothing

    pEm    unused
 */
VOID Non_init(ENEMY_WORK* pEm);

/*
    set-up for weapons 2-6: hang the extra weapon part (16; 20 for odd Id below 10; 17 for Id 14),
    hidden, under body part 11. weapon 2 also changes Pl_weapon_kyan[1][0]: bit 7 is set, or the
    byte becomes 3 for Id 8 and 10

    pEm    player work
 */
VOID Plw02_init(ENEMY_WORK* pEm);

/*
    set-up for weapons 9-11: hang two weapon parts (from 20; from 17 for Id 14) under body part 11,
    the first shown with Timer3 = 255, the second hidden

    pEm    player work
 */
VOID Plw09_init(ENEMY_WORK* pEm);

/*
    set-up for weapon 12 (bow): hang six pairs of parts (from 20; from 17 for Id 14). the first of
    each pair hangs under body part 11 with PartsBow R_0 set to 0xFF (free slot), the second under the
    first. only the first pair's Be_flg is cleared

    pEm    player work
 */
VOID Plw0c_init(ENEMY_WORK* pEm);

/*
    set-up for weapons 15 and 16: hang the extra weapon part (16; 20 for odd Id below 10; 17 for
    Id 14), hidden, under body part 11, at another offset for weapon 16

    pEm    player work
 */
VOID Plw0f_init(ENEMY_WORK* pEm);

/*
    set-up for weapon 18: hang the weapon part (16; 20 for odd Id below 10; 17 for Id 14), shown,
    under body part 11 with a per-Id offset and timers and angles cleared. the identity matrix is
    always copied into part 16's M, whichever part is used

    pEm    player work
 */
VOID Plw12_init(ENEMY_WORK* pEm);

/*
    remove the weapon's parts from Parts_num (half the object count stored before body part 11's pTmd)

    pEm    player work
 */
VOID Weapon_cls(ENEMY_WORK* pEm);

/*
    does nothing
 */
VOID Init_W_Tool(VOID);

/*
    does nothing
 */
VOID W_Tool(VOID);

/*
    restart the attack sequence at step 0 and load its timer; does nothing when G.Enemy_num is 0

    pEm           attacker
    At_tbl_top    attack tables of the weapon, a Pl_weapon_tbl entry
 */
VOID init_Weapon_at(ENEMY_WORK* pEm, ATTACK_WEAPON_TBL* At_tbl_top);

/*
    run one frame of a weapon attack: step the sequence, test its three boxes against each live enemy
    from G.pEnemy[2] on (not those with Damage_cnt set, Type bits EM_TYPE_STOP_FLG or EM_TYPE_SCE_FLG,
    or a blocked line of sight) and damage the nearest one hit. for row 18 the damage row is 4 or 1
    at random, with Routine_1 set as for row 5 or 2

    pEm           attacker, holds the sequence state
    W_no          WEP_AT(); with WEP_AT_NO_DAMAGE nothing is damaged
    At_tbl_top    attack tables of the weapon, a Pl_weapon_tbl entry
    returns       0 when idle, 0xFF on no hit, else part code + 1 of the last part matched (may be a
                  farther enemy); with WEP_AT_NO_DAMAGE the enemy hit, 0 if none
 */
ULONG Weapon_at_ck(ENEMY_WORK* pEm, ULONG W_no, ATTACK_WEAPON_TBL* At_tbl_top);

/*
    get the height band selected by the lowest set bit of Ck_flg: WEP_CK_GE_DN2, _DN1 and _GE are the
    Ge band moved down by 2/3, 1/3 and 0 of its height, WEP_CK_TYU the Tyu band, WEP_CK_JYO, _UP1
    and _UP2 the Jyo band moved up by 0, 1/3 and 2/3. WEP_CK_NONE never ends; WEP_CK_UNSET alone
    sets no output and leaves the return value undefined

    pAwe      damage-table row holding the bands
    Ck_flg    WEP_CK_* bits, see above
    pMax      receives the top y of the band
    pMin      receives the bottom y of the band
    returns   (top - bottom) / 3 of the unmoved band, a negative value
 */
LONG Set_MinMax(ATTACK_WEAPON_EM* pAwe, UCHAR Ck_flg, LONG* pMax, LONG* pMin);

/*
    test whether pPm's x/z lies inside the rectangle pAt describes in pOm's M frame: x from Off_x to
    Off_x + 4 * R_x, z within 4 * Half_R_z of -Off_z. y is not tested

    pOm        model whose M matrix frames the rectangle
    pPm        model tested, by Pos_x and Pos_z
    pAt        rectangle
    returns    1 inside, else 0
 */
ULONG Attack_r_ck0(MODEL_WORK* pOm, MODEL_WORK* pPm, ATTACK_WORK* pAt);

/*
    as Attack_r_ck0, with the rectangle framed at point pH (x/z) and heading Cdir_y, testing point pT

    pH         origin of the rectangle frame
    Cdir_y     heading of the rectangle frame
    pT         point tested (x/z)
    pAt        rectangle
    returns    1 inside, else 0
 */
ULONG Attack_r_ck1(VECTOR* pH, SHORT Cdir_y, VECTOR* pT, ATTACK_WORK* pAt);

/*
    store in pEm->pEnemy_ptr the nearest live enemy with a clear line of sight, closer than LL.
    enemies with EM_TYPE_LOW_PRIO_FLG are chosen only when no other qualifies, and LL does not limit them

    pEm        player work
    LL         ground distance limit; 0 = any distance
    returns    1 when an enemy was stored, 0 when pEm itself was stored
 */
ULONG Em_ck(ENEMY_WORK* pEm, ULONG LL);

/*
    replace the EM_BE_AIM_MASK field of Be_flg with one bit comparing Ck_pos_y with the height window
    of weapon Type. the window base is (Pos_y + hand height) * Parts0_pos_y / ONE, with hand height
    Ghand_len column 2 + Mw_ck[Id] (Id 14 with weapon 13 uses column 2), and its edges are Ghand_len
    columns 0 and 1 from there: EM_BE_AIM_UP above it, EM_BE_AIM_DOWN below it, else EM_BE_AIM_LEVEL

    pEm         player work
    Ck_pos_y    y to compare
    Type        weapon number, 1-based
 */
VOID Hand_ck(ENEMY_WORK* pEm, LONG Ck_pos_y, SHORT Type);

/*
    start the magazine drop when Pl_wep_mag_type[weapon - 1] is nonzero: take the part of that Pl_mag
    entry (+4 for odd Id below 10, +1 for Id 14 and 65), set PARTS_BE_PRESENT and PARTS_BE_KEEP_WORKM, place it from body
    part 11 and set its fall speed, one bounce, flags and ground-plane velocity

    pEm    player work
 */
VOID Mag_set(ENEMY_WORK* pEm);

/*
    run one frame of the magazine drop started by Mag_set while the part has PARTS_BE_PRESENT: fall,
    bounce once at the saved ground height (PARTS_BE_PRESENT is cleared on the next contact), tumble and drift
    (before the bounce only with Pl_mag Flg bit 0). Flg bit 1 reverses the drift at the bounce half
    the time

    pEm    player work
 */
VOID Mag_down(ENEMY_WORK* pEm);

/*
    clear Timer0, Timer2 and Timer3 of part 20 (17 for Id 14), which restarts G_rot at its first entry

    pEm    player work
 */
VOID G_rot_st(ENEMY_WORK* pEm);

/*
    for weapons 9-11: unless the part's Timer3 is 255, set Cdir_z of part 20 (17 for Id 14) to the
    next G_rot_data_z entry; the 0x8000 entry sets the angle to 0 and Timer3 to 255

    pEm    player work
 */
VOID G_rot(ENEMY_WORK* pEm);

/*
    set Timer2 of the gatling part (16; 20 for odd Id below 10; 17 for Id 14), so the next Gat_rot
    speeds the spin up

    pEm    player work
 */
VOID Gat_lp_st(ENEMY_WORK* pEm);

/*
    for weapon 18: raise the spin speed by 32 (max 512) if Gat_lp_st was called, else lower it
    by 8 (min 0), turn the part's Cdir_y by it and clear the request

    pEm    player work
 */
VOID Gat_rot(ENEMY_WORK* pEm);

/*
    spawn four effects at height pEm->Water under part 0, with heading Cdir_y minus a random
    amount and four different offsets

    pEm    player work
 */
VOID Pl_water(ENEMY_WORK* pEm);

/*
    pad handler of pl_mv05 that does nothing

    pEm        unused
    Key        unused
    Key_trg    unused
 */
VOID pl_mv05_pad(ENEMY_WORK* pEm, ULONG Key, ULONG Key_trg);

/*
    run pl_mv05_w0_tbl[Routine_2] (weapon 1)

    pEm    player work
    Kan    motion table for Joint_move (pSub0_kan_t_ptr)
    Seq    motion sequence table for Joint_move (pSub0_seq_t_ptr)
    Key    pad bits (G.Key)
 */
VOID pl_mv05_w0(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG Key);

/*
    weapon 1 attack state: play the swing for the aim angle, test the blade point with Pos_em_at_ck
    during Move_cnt 7-11 and spawn water, hit and (Id 13) other effects. if a point ahead of it meets
    the ground in Move_cnt 7-12, go to pl_mv05_w0_t6. ends in PL_AIM_READY when the motion finishes or
    the aim key is released late enough

    pEm    player work
    Kan    motion table for Joint_move (pSub0_kan_t_ptr)
    Seq    motion sequence table for Joint_move (pSub0_seq_t_ptr)
    Key    pad bits (G.Key)
 */
VOID pl_mv05_w0_t2(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG Key);

/*
    weapon 1 state after the blade meets the ground: play the motion set by pl_mv05_w0_t2, then
    return to PL_AIM_READY

    pEm    player work
    Kan    motion table for Joint_move (pSub0_kan_t_ptr)
    Seq    motion sequence table for Joint_move (pSub0_seq_t_ptr)
    Key    unused
 */
VOID pl_mv05_w0_t6(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG Key);

/*
    run pl_mv05_w1_tbl[Routine_2]

    pEm    player work
    Kan    motion table for Joint_move (pSub0_kan_t_ptr)
    Seq    motion sequence table for Joint_move (pSub0_seq_t_ptr)
    Key    pad bits (G.Key)
 */
VOID pl_mv05_w1(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG Key);

/*
    weapon-raising state, first in every pl_mv05 table: start motion 9 at level aim and pick a target
    with Em_ck (weapon 1: within 5000, or 30000 in two stage/room cases). turn toward it unless
    MUGEN_MANUAL_AIM or both SYS_WESTERN_VER and SYS_JAPAN_VER are set. the aim-down trigger picks
    once more within 3000. allow turning, go to PL_AIM_READY at the motion's end; except for weapons 14 and
    17, aim up/down can cut it short. splash in water

    pEm    player work
    Kan    motion table for Joint_move (pSub0_kan_t_ptr)
    Seq    motion sequence table for Joint_move (pSub0_seq_t_ptr)
    Key    pad bits (G.Key)
 */
VOID pl_mv05_w1_t0(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG Key);

/*
    aiming state: play the idle motion of the aim angle, follow aim up/down (not weapon 17, which
    sets STAT_TAMA_CK each frame) and turning. releasing aim goes to PL_AIM_LOWER, L1 to PL_AIM_TURN (not
    with MUGEN_MANUAL_AIM or both SYS_WESTERN_VER and SYS_JAPAN_VER), fire with ammo to PL_AIM_FIRE; a
    fire trigger without ammo goes to PL_AIM_RELOAD or plays arms bank sound 1 (always for weapons
    9-11)

    pEm    player work
    Kan    motion table for Joint_move (pSub0_kan_t_ptr)
    Seq    motion sequence table for Joint_move (pSub0_seq_t_ptr)
    Key    pad bits (G.Key)
 */
VOID pl_mv05_w1_t1(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG Key);

/*
    firing state: on entry run the weapon's t2 init, pick the attack table from the hand height and
    start effects and vibration. each frame run Weapon_at_ck (not for weapons 9-12), the weapon's t2
    routine, turning and water effects; weapons 6 and 8 (except Id 11) also move by the motion's
    speed. return to PL_AIM_READY at the motion's end, or on aim release after the Pl_weapon_kyan[][2]
    frame (that frame skips the t2 routine and water effects)

    pEm    player work
    Kan    motion table for Joint_move (pSub0_kan_t_ptr)
    Seq    motion sequence table for Joint_move (pSub0_seq_t_ptr)
    Key    pad bits (G.Key)
 */
VOID pl_mv05_w1_t2(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG Key);

/*
    queue the Pl_vib_tbl row of the weapon: a small-motor vibration, a large-motor one and a
    large-motor fade delayed by the large-motor time. the row comes from Type unmasked

    pEm    player work
 */
VOID Pl_weapon_vib(ENEMY_WORK* pEm);

#endif      // PL_WEP_H
