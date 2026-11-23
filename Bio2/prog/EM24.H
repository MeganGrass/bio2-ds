/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\EM24.H
 */
#ifndef EM24_H
#define EM24_H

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

typedef struct {
    UCHAR Wall_dir_new;       // wall direction set by Wall_turn_init/Wall_turn_end, XORed with 2
    UCHAR Sence_lv;           // sense level (1 or 2) the current target was found at
    UCHAR Tongue_Rno;         // Em24_tongue_move state
    UCHAR Kage_Rno;           // Shadow_move state
    USHORT Kage_x;            // shadow half-width at full size
    USHORT Kage_z;            // shadow half-depth at full size
    SCA_DATA* pSca_dat;       // collision data hit during a wall check
    SCA_DATA* pDest_wall;     // unused in this overlay
    ENEMY_WORK* pTarget;      // current target, usually the player
    USHORT Attribute;         // state bits read and set across the move/damage handlers
    UCHAR At_cnt;             // attack cooldown, ticked down once per frame in EM_MAIN
    UCHAR Wep_no;             // weapon id of the hit being reacted to
    UCHAR Wall_at;            // wall-escape step speed and direction
    UCHAR Wep_bak;            // unused in this overlay
    UCHAR Gun_area;           // hit-area selector passed to Gunarea_chg
    UCHAR Dm_eff_rtn;         // step counter for the function in Dm_eff_func
    SHORT Dest_x;             // wall-turn destination X
    SHORT Dest_y;             // wall-turn destination Y
    SHORT Dest_z;             // wall-turn destination Z
    SHORT Sca_ofs;            // shadow-cast vertical offset
    CODE_PTR Dm_eff_func;    // damage-effect function run once per frame while set
    UCHAR Tongue_cnt;          // tongue move counter: start delay frames, then SA channel index (4..10)
    SCHAR Leap_spd_x_step;          // leap: signed Spd_x step added each frame
    SHORT Leap_spd_y_step;          // leap: Spd_y step added each frame (gravity)
    SHORT Leap_ground_y;          // Pos_y saved when the leap starts; floor height to land on
} EM24_FREE;

#define EM24_ATTR_DISPATCH_LOCK    0x0001  // held while Em24_mv0f's exit dispatch or Em24_dm_no re-enters a Routine_1 move handler; forces Em24_search_lv0/lv1 to return the player as target, and blocks Em24_mv0f's random retreat roll
#define EM24_ATTR_ATTACK_MOVE      0x0002  // an attack/lunge move state (Gun_area 4) owns Routine_2; cleared when the move returns to the neutral Gun_area 3 approach state
#define EM24_ATTR_MUTE_SEQ_SOUND   0x0004  // EM_MAIN: suppresses the per-frame Em_seq_sound call
#define EM24_ATTR_WALL_XZ_DONE     0x0010  // Wall_turning: the XZ approach to Dest_x/Dest_z has reached its target
#define EM24_ATTR_WALL_Y_DONE      0x0020  // Wall_turning: the Y approach to Dest_y has reached its target
#define EM24_ATTR_DAMAGE_IMMUNE    0x0040  // Em24_damage_ck: forces Damage_no to 0, skipping the hit-reaction selection
#define EM24_ATTR_SCA_RESYNC       0x0100  // EM_MAIN: skips this frame's Sca_ck_em and instead resyncs Sca_old_x/Sca_old_z; cleared immediately after use
#define EM24_ATTR_LEAP_FALLING     0x0200  // Em24_mv0a: the leap attack's falling phase is in progress; cleared on landing

#ifdef OVL_EM24_S0
#define EM_MAIN  Em224
#define EM_PLDM  Em224_Pldm
#else
#define EM_MAIN  Em124
#define EM_PLDM  Em124_Pldm
#endif

#define Rnd ((UCHAR (*)())Rnd)                                           // called without a prototype in scope
#define Cdir_ck ((ULONG (*)())Cdir_ck)                                   // called without a prototype in scope
#define Rot_vector ((CODE_PTR)Rot_vector)                                // called without a prototype in scope
#define Sca_get_dir ((INT (*)())Sca_get_dir)                             // called without a prototype in scope
#define Direction_ck ((SHORT (*)(SHORT, SHORT, SHORT, SHORT))Direction_ck)  // called with halfword arguments

extern VOID Pad_vib_set0(LONG Time, LONG Attr);                         // PAD.C
extern VOID Pad_vib_fade_set(LONG Time, LONG Pow_st, LONG Pow_ed, LONG Attr);  // PAD.C
extern ULONG Flg_ck(ULONG* p, ULONG x);                                 // FLAG.C

/* checks for a wall, floor or ceiling hit along pSv and, for a floor/ceiling hit, records the
    stop height in EF->Dest_y */
static ULONG Wall_turn_ck(ENEMY_WORK* pEm, SVECTOR* pSv);

/* starts a wall-turn: picks a destination position and direction from the hit collision data,
    or from the room axis when there is none */
static VOID Wall_turn_init(ENEMY_WORK* pEm);

/*
    steps toward the wall-turn destination position and turns to face Wall_dir_new
*/
static VOID Wall_turning(ENEMY_WORK* pEm);

/* finishes a wall-turn: snaps to the destination position and advances Add_dir by the wall
    direction's step */
static VOID Wall_turn_end(ENEMY_WORK* pEm);

/*
    corrects heading against a wall ahead of pFront_pos, sliding along it
*/
static LONG Em24_wall_hosei(ENEMY_WORK* pEm, SVECTOR* pFront_pos);

/*
    steps the tongue-lunge animation (EF->Tongue_Rno)
*/
static ULONG Em24_tongue_move(ENEMY_WORK* pEm);

/*
    sizes and positions the shadow sprite under the enemy
*/
static VOID Shadow_move(ENEMY_WORK* pEm);

/*
    looks for a nearby target at sense level 1
*/
static ENEMY_WORK* Em24_search_lv0(ENEMY_WORK* pEm);

/*
    looks for a nearby target at sense level 2
*/
static ENEMY_WORK* Em24_search_lv1(ENEMY_WORK* pEm);

/*
    sets up the single-hitbox attack area
*/
static VOID Em24_Atd_set_1(ENEMY_WORK* pEm);

/*
    sets up the three-hitbox attack area
*/
static VOID Em24_Atd_set_2(ENEMY_WORK* pEm);

/*
    aligns the body position to a planted foot's joint matrix
*/
static VOID Em24_Foot_set(ENEMY_WORK* pEm, ULONG Foot_no);

/* spawns blood effects from Blood_point_tbl for the weapon that hit, and recolors the parts
    Wep_blood_tbl's weapon entry calls for */
static INT Blood_move(ENEMY_WORK* pEm, WEP_BLOOD* pWb, ULONG Front_flg);

/*
    steps the spark damage-effect sequence from Spark_tbl
*/
static VOID Dm_eff_spark(ENEMY_WORK* pEm);

/*
    sets the gun hit-area bits in Be_flg from Id
*/
static VOID Gunarea_chg(ENEMY_WORK* pEm, ULONG Id);

/*
    recolors the first Num parts to r, g, b
*/
static VOID Color_chg(ENEMY_WORK* pEm, ULONG Num, ULONG r, ULONG g, ULONG b);

/*
    steps away from a wall ahead by Spd when one is hit
*/
static ULONG Em24_Wall_escape(ENEMY_WORK* pEm, SHORT Spd, ULONG Flg);

/* sets bit 0x8000 in Be_flg of all 22 parts; called once from Em24_Die when the death
    sequence starts */
static VOID Em24_set_cut_ck(ENEMY_WORK* pEm);

/*
    empty move handler
*/
static VOID Em24_no_br(ENEMY_WORK* pEm);

/*
    patrol move: approaches and faces a found target, or walks a path when none is found
*/
static VOID Em24_mv00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    approaches the target slowly, then turns to face it
*/
static VOID Em24_mv02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    turns to face the target while closing in
*/
static VOID Em24_mv03(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    turns to face the target
*/
static VOID Em24_mv04(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    searches while turning in place, then rotates and steps toward the target once found
*/
static VOID Em24_mv05(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    closes on the target and picks the next attack
*/
static VOID Em24_mv06(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    tongue-lunge attack: extends the tongue and damages the target if it connects
*/
static VOID Em24_mv08(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    bite attack: approaches and damages the target on a short window
*/
static VOID Em24_mv09(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    leap attack: jumps at the target and applies a heavy hit on landing
*/
static VOID Em24_mv0a(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/* damage effect for Em24_mv0a's leap hit: rotates one of four offsets by the player's facing
    and spawns an effect on the player, over several steps */
static VOID Dm_eff_bite_blood(ENEMY_WORK* pEm);

/*
    room-entry drop: falls to the floor, re-orients to it and lands
*/
static VOID Em24_mv0b(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    move selector: picks the next move by distance and angle to the target
*/
static VOID Em24_mv0f(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    approaches and attacks, or backs off at long range
*/
static VOID Em24_mv0c(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    backs away, then re-checks for a target
*/
static VOID Em24_mv0e(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    closes in for an attack, backing off at long range
*/
static VOID Em24_mv13(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    evades while a wall-escape or avoidance timer is running
*/
static VOID Em24_mv14(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/* scenario drop: falls to the floor, re-orients to it and lands, like Em24_mv0b but entered
    directly rather than through the move table */
static VOID Em24_mv17(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    per-frame update: dispatches by Routine_0, then runs the tongue, shadow and hit tests
*/
VOID EM_MAIN(ENEMY_WORK* pEm);

/*
    initializes the enemy's work data, picking a life table and attack hitboxes by Type
*/
static VOID Em24_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    dispatches to Em24_mv by Routine_1
*/
static VOID Em24_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Routine_0 2: picks the damage state from Em24_dm for the current hit, then runs it
*/
static VOID Em24_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    picks the damage state (Em24_dm index) for the current hit
*/
static VOID Em24_damage_ck(ENEMY_WORK* pEm);

/*
    no-reaction damage state: resumes the previous move, with a hit sound and blood effect
*/
static VOID Em24_dm_no(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    light-flinch damage state: knocked back briefly, then resumes
*/
static VOID Em24_dm_s(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    knockdown damage state: falls, lands, then gets back up
*/
static VOID Em24_dm_fall(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    forward-stagger damage state: staggers forward, then recovers
*/
static VOID Em24_dm_lf(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    backward-stagger damage state: staggers back, then recovers
*/
static VOID Em24_dm_lb(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    fire damage state, the same shape as Em24_dm_s
*/
static VOID Em24_dm_flame(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    leap-fall damage state: drops to the ground from the Em24_mv0a leap height, then gets up
*/
static VOID Em24_dm_up(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    chooses the next move after a damage reaction ends
*/
static VOID Em24_damage_after_ck(ENEMY_WORK* pEm);

/*
    picks the death state (Em24_die index) for the current hit
*/
static VOID Em24_die_ck(ENEMY_WORK* pEm);

/*
    Routine_0 3: picks the death state from Em24_die for the current hit, then runs it
*/
static VOID Em24_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    forward death state: falls forward
*/
static VOID Em24_die_f(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    backward death state: falls backward
*/
static VOID Em24_die_b(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    leap-height death state: drops from the Em24_mv0a leap height, then falls backward
*/
static VOID Em24_die_wall_v(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/* player-damage callback; dispatches to Em24_pldm_tbl by Routine_1, which is empty in this
    overlay */
VOID EM_PLDM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    spawns an effect at a world-space offset from a part
*/
static VOID Set_esp_w(ENEMY_WORK* pEm, ULONG Id, ULONG Type, ULONG Zoom, ULONG Cdir_y, ULONG Parts_no, SVECTOR* pSvec);

/*
    spawns an effect at a part-space offset from a part
*/
static VOID Set_esp_s(ENEMY_WORK* pEm, ULONG Id, ULONG Type, ULONG Zoom, ULONG Cdir_y, ULONG Parts_no, SVECTOR* pSvec);

/*
    returns the signed heading difference from the enemy to the player
*/
static LONG Get_dir_pl(ENEMY_WORK* pEm);

#endif // EM24_H
