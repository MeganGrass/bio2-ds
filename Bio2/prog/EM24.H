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
    UCHAR Wall_dir_new;       // wall direction chosen by Wall_turn_init (XORed with 2), read by Wall_turning/Wall_turn_end
    UCHAR Sence_lv;           // sense level: 1 or 2, 0 when cleared
    UCHAR Tongue_Rno;         // Em24_tongue_move state
    UCHAR Kage_Rno;           // Shadow_move state
    USHORT Kage_x;            // shadow half-width at full size
    USHORT Kage_z;            // shadow half-depth at full size
    SCA_DATA* pSca_dat;       // wall collision data stored by the wall functions; nonzero selects damage/death state 5
    SCA_DATA* pDest_wall;     // unused in this overlay
    ENEMY_WORK* pTarget;      // current target, usually the player
    USHORT Attribute;         // state bits, see EM24_ATTR_*
    UCHAR At_cnt;             // attack cooldown, ticked down once per frame in EM_MAIN
    UCHAR Wep_no;             // Routine_1 value of the hit being reacted to (indexes Wep_blood_tbl)
    UCHAR Wall_at;            // signed Cdir_y step used by Em24_Wall_escape, 0 = not chosen
    UCHAR Wep_bak;            // unused in this overlay
    UCHAR Gun_area;           // hit-area selector passed to Gunarea_chg
    UCHAR Dm_eff_rtn;         // step counter for the function in Dm_eff_func
    SHORT Dest_x;             // wall-turn destination X
    SHORT Dest_y;             // wall-turn destination Y
    SHORT Dest_z;             // wall-turn destination Z
    SHORT Sca_ofs;            // forward offset from part 1 to EM_MAIN's scenery collision anchor
    CODE_PTR Dm_eff_func;    // damage-effect function run once per frame while set
    UCHAR Tongue_cnt;          // tongue counter: start delay frames, then SA weight index (4..10, 11 = done)
    SCHAR Leap_spd_x_step;          // leap: signed Spd_x step added each frame
    SHORT Leap_spd_y_step;          // leap: Spd_y step added each frame (gravity)
    SHORT Leap_ground_y;          // Pos_y saved when the leap starts; height to land on
} EM24_FREE;

#define EM24_ATTR_DISPATCH_LOCK    0x0001  // set by Em24_damage_after_ck (mv13 branch) and around Em24_dm_no's move call, cleared there and at the end of Em24_mv0f; makes Em24_search_lv0/lv1 return the player and blocks Em24_mv0f's far-ahead leap/tongue roll
#define EM24_ATTR_ATTACK_MOVE      0x0002  // posture flag, mostly set with Gun_area 4 and cleared with 3; Em24_mv08/mv09/mv0a test it to choose whether motion 6 plays first
#define EM24_ATTR_MUTE_SEQ_SOUND   0x0004  // EM_MAIN: suppresses the per-frame Em_seq_sound call; never set in this overlay
#define EM24_ATTR_WALL_XZ_DONE     0x0010  // Wall_turning: skip the XZ approach; set when either its XZ or its Y approach arrives, and by Wall_turn_init without hit data
#define EM24_ATTR_WALL_Y_DONE      0x0020  // Wall_turning: skip the Y approach; set only by Wall_turn_init with hit data
#define EM24_ATTR_DAMAGE_IMMUNE    0x0040  // Em24_damage_ck: forces Damage_no to 0; never set in this overlay
#define EM24_ATTR_SCA_RESYNC       0x0100  // EM_MAIN: skips this frame's Sca_ck_em and resyncs Sca_old_x/Sca_old_z, then clears the bit; never set in this overlay
#define EM24_ATTR_LEAP_FALLING     0x0200  // set when Em24_mv0a's flight starts, cleared on landing or by a damage reaction; never tested

#ifdef OVL_EM24_S0
#define EM_MAIN  Em224
#define EM_PLDM  Em224_Pldm
#else
#define EM_MAIN  Em124
#define EM_PLDM  Em124_Pldm
#endif

#define Cdir_ck ((ULONG (*)())Cdir_ck)                                   // called through an unprototyped function pointer
#define Rot_vector ((CODE_PTR)Rot_vector)                                // called through a CODE_PTR cast
#define Sca_get_dir ((INT (*)())Sca_get_dir)                             // called through an unprototyped function pointer
#define Direction_ck ((SHORT (*)(SHORT, SHORT, SHORT, SHORT))Direction_ck)  // called with halfword arguments

extern VOID Pad_vib_set0(LONG Time, LONG Attr);                         // PAD.C
extern VOID Pad_vib_fade_set(LONG Time, LONG Pow_st, LONG Pow_ed, LONG Attr);  // PAD.C
extern ULONG Flg_ck(ULONG* p, ULONG x);                                 // SUB.C

/*
    probes the point at offset pSv. when Get_axis of the super matrix is 0, returns whether
    Sca_ck_hit hits there; otherwise returns 1 if the point is past the ground or ceiling height,
    storing that height in EF->Dest_y. no caller in this file
*/
static ULONG Wall_turn_ck(ENEMY_WORK* pEm, SVECTOR* pSv);

/*
    sets the wall-turn destination and Wall_dir_new from the first collision hit, or from
    Get_axis and Dest_y when there is none; sets Be_flg 0x8. no caller in this file
*/
static VOID Wall_turn_init(ENEMY_WORK* pEm);

/*
    steps Pos toward the wall-turn destination and turns toward Wall_dir_new; arrival on Y sets
    the XZ done bit instead of the Y one. no caller in this file
*/
static VOID Wall_turning(ENEMY_WORK* pEm);

/*
    sets Pos_x/Pos_z to the wall-turn destination plus the rotated corner offset and adds the
    offset's y to Pos_y (Dest_y is not used), loads Add_dir from Axis_add_tbl and clears
    Be_flg 0x8. no caller in this file
*/
static VOID Wall_turn_end(ENEMY_WORK* pEm);

/*
    tests walls at offset pFront_pos, setting Timer2 to that offset's heading quadrant. returns
    0x40000000 for no hit, or the direction (0-3) of a new wall on the other axis from Timer3;
    else 0x80000000, plus 0x20000000 for a hit without Id bit 0x200. every new wall is stored
    in EF->pSca_dat; snaps Pos_x or Pos_z to it when it is hit again. no caller in this file
*/
static LONG Em24_wall_hosei(ENEMY_WORK* pEm, SVECTOR* pFront_pos);

/*
    runs the tongue sequence (EF->Tongue_Rno): after a delay shows part 22 and drives its SA
    block weights, then hides it and clears Tongue_flg. always returns 0
*/
static ULONG Em24_tongue_move(ENEMY_WORK* pEm);

/*
    draw callback for the shadow: while EF->Kage_Rno is 0, scales it by height above ground;
    from 1 on, moves it to part 2, sets Be_flg 0xA, then widens it for 112 frames, recoloring
    it for the first 15. while Life > 0, spawns an effect on part 9 at random (1 in 32)
*/
static VOID Shadow_move(ENEMY_WORK* pEm);

/*
    returns a target or 0: G.pEnemy[At_em_no] when At_em_no is 0 or 1, or the player if the
    room flags for its distance band are set; both set Sence_lv 1. returns the player outright
    under the dispatch lock, 0 if the player is dead or Routine_0 is 7 (which clears Sence_lv)
*/
static ENEMY_WORK* Em24_search_lv0(ENEMY_WORK* pEm);

/*
    like Em24_search_lv0 with shorter distance bands and Sence_lv 2 (1 under the dispatch lock);
    within 3000 it tests G.Player.Routine_1 instead of room flags
*/
static ENEMY_WORK* Em24_search_lv1(ENEMY_WORK* pEm);

/*
    sets nOba to 2 and fills Eff_at_r, Atd[0] and Atd[1]
*/
static VOID Em24_Atd_set_1(ENEMY_WORK* pEm);

/*
    sets nOba to 3 and fills Eff_at_r and Atd[0..2]
*/
static VOID Em24_Atd_set_2(ENEMY_WORK* pEm);

/*
    shifts Pos_x/Pos_z so that part Foot_no * 4 + 16, recomputed from the current pose, stays at
    its last world position. no caller in this file
*/
static VOID Em24_Foot_set(ENEMY_WORK* pEm, ULONG Foot_no);

/*
    spawns pWb->Num blood effects at random Blood_point_tbl rows (Ofs_b rows when Front_flg is
    nonzero), restarts Dm_eff_rtn, then by EF->Wep_no recolors the parts and/or starts the
    spark effect. returns no value
*/
static INT Blood_move(ENEMY_WORK* pEm, WEP_BLOOD* pWb, ULONG Front_flg);

/*
    with Dm_eff_rtn 0, installs itself in Dm_eff_func; each later call spawns the next
    Spark_tbl group (nothing for a skipped entry), and the 16th of these removes it. the table
    cursor is one static shared by all enemies of this overlay
*/
static VOID Dm_eff_spark(ENEMY_WORK* pEm);

/*
    replaces Be_flg bits 26-28 (gun hit areas) according to Id (0-5); Id 4 depends on the
    player type
*/
static VOID Gunarea_chg(ENEMY_WORK* pEm, ULONG Id);

/*
    sets the poly color of the first Num parts to r, g, b
*/
static VOID Color_chg(ENEMY_WORK* pEm, ULONG Num, ULONG r, ULONG g, ULONG b);

/*
    if the point 1800 ahead hits a wall, adds a step of +/-Spd to Cdir_y (chosen at first
    contact, reversed by Flg) and returns 1; otherwise clears EF->Wall_at and returns 0
*/
static ULONG Em24_Wall_escape(ENEMY_WORK* pEm, SHORT Spd, ULONG Flg);

/*
    sets PARTS_BE_CUT_CK (0x8000) on the first 22 parts; Em24_Die calls it once at death
*/
static VOID Em24_set_cut_ck(ENEMY_WORK* pEm);

/*
    empty; no caller in this file
*/
static VOID Em24_no_br(ENEMY_WORK* pEm);

/*
    move 0x00: with a target from Em24_search_lv0, switches to mv0e (level 1) or mv0f (level 2);
    otherwise walks, turning at walls and restarting its motions at random
*/
static VOID Em24_mv00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    move 0x02: turns toward the target while moving at quarter speed for one motion, plays
    motion 4 for 5 frames, then goes to mv0f
*/
static VOID Em24_mv02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    move 0x03: plays motion 6 in reverse while turning toward the target, then goes to mv05
*/
static VOID Em24_mv03(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    move 0x04: plays motion 5 once, then goes to mv00
*/
static VOID Em24_mv04(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    move 0x05: without a target, waits in motion 4 for Em24_search_lv0 (mv04 after 121 frames).
    with one, steps backward while turning toward it: to mv13 if more than 0x200 off (the turn
    step is then read unset, and a zero there picks mv02 instead), mv02 once aligned,
    restarting when Routine_3 (waiting frames plus frames at 4000 or more) passes 0x20
*/
static VOID Em24_mv05(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    move 0x06: plays motion 1 in reverse with its root speed; with At_cnt clear and the player
    within 2000, goes to mv09 if roughly facing the target, else mv02. mv0f at motion frame 0x2E
*/
static VOID Em24_mv06(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    move 0x08, tongue attack: gives up to mv0f if the tongue is taken, else runs it while
    turning to the target; on frames 18-25 counted from the start of the move (Routine_3), one
    facing hit within Tongue_hit_l reach damages the player
*/
static VOID Em24_mv08(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    move 0x09, close attack: moves in while turning; on attack frames 2-6 one hit (facing,
    within 2800) damages the player. goes to mv0f when the motion ends
*/
static VOID Em24_mv09(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    move 0x0A, leap attack: jumps toward the target; in flight (motion frames 11-14) one close,
    roughly frontal hit takes 80 or 100 life, leaving at least 40 unless it kills.
    goes to mv0f after landing
*/
static VOID Em24_mv0a(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Dm_eff_func for the leap hit: every other call spawns an effect on the player at the next of
    four offsets rotated by G.Player.Timer0 << 11 (Em24_mv0a sets Timer0 only on a kill);
    removes itself after 7 calls
*/
static VOID Dm_eff_bite_blood(ENEMY_WORK* pEm);

/*
    move 0x0B: waits for its trigger (Sce_free0 for Type low nibble 1, else Sence_lv 2 or a
    target from Em24_search_lv0), then drops, resets the super matrix, lands at y 0 and goes
    to mv00
*/
static VOID Em24_mv0b(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    move 0x0F, move selector: picks the next move from distance, angle, cooldown and chance
    (mv0e if the target is dead) and runs it in the same frame
*/
static VOID Em24_mv0f(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    move 0x0C: plays motion 6 from frame 5, then walks toward the target; to mv0f when close
    (under 2500 or 2000), to mv00 if beyond 8000 when the walk motion ends
*/
static VOID Em24_mv0c(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    move 0x0E: plays motion 4 twice, then goes to mv04; from the 11th frame, goes to mv0f as
    soon as Em24_search_lv1 finds a target
*/
static VOID Em24_mv0e(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    move 0x13: moves forward turning toward the target; to mv0f when the motion ends, to mv14
    beyond 4000, to mv09 within 2000 with At_cnt clear
*/
static VOID Em24_mv13(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    move 0x14: moves toward the target or the Dest_x/z route point, steering off sustained
    scenery contact; to mv0f within 2200, to mv00 when Timer0 reaches 180 (it counts twice
    per frame once contact has lasted 6 frames)
*/
static VOID Em24_mv14(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    move 0x17: like Em24_mv0b but always waits for Sce_free0, with Type bit 0x4000 set while
    waiting
*/
static VOID Em24_mv17(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    per-frame entry: updates the route, then unless stopped ticks counters, dispatches by
    Routine_0, applies hit areas and super-matrix rotation, runs the tongue, sound and damage
    effect, and does the enemy and scenery collision checks
*/
VOID EM_MAIN(ENEMY_WORK* pEm);

/*
    initializes the enemy: random life (table by System_flg, lowered by 40 or 30 when
    Common_flg bit 0xA4 is set), EM_PLDM into G.pPldamage_Em[20], neck, tongue part, work
    fields, shadow, initial Routine_1 by Type & 0xF, and hitboxes and orientation by
    (Type >> 8) & 0xF
*/
static VOID Em24_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Routine_0 1: dispatches to Em24_mv by Routine_1
*/
static VOID Em24_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Routine_0 2: on a new hit saves the weapon number, targets the player with Sence_lv 2,
    frees an owned tongue and calls Em24_damage_ck (a nonzero Damage_no also clears Be_flg 0xE
    and some Attribute bits); then runs Em24_dm[Damage_no]
*/
static VOID Em24_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    sets Damage_no from the weapon number and relative heading (5 when pSca_dat is set or the
    enemy is above ground, 0 when immune); weapons 10 and 17 also set or clear
    DAMAGE_FLG_HIT_FRONT from the heading. unlisted weapon numbers leave Damage_no as it was;
    state 2 is never chosen here
*/
static VOID Em24_damage_ck(ENEMY_WORK* pEm);

/*
    damage state 0: restores Tmp_routine with a hit sound and blood and runs that move at once;
    goes to death if Life < 0
*/
static VOID Em24_dm_no(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    damage state 1: turns once, by up to 0x80, toward the target's heading (its reverse
    without DAMAGE_FLG_HIT_FRONT) and slides along the target's heading while decelerating,
    then picks a move or dies
*/
static VOID Em24_dm_s(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    damage state 2: knocked along X or Z by Timer3 direction. it falls while the next step
    stays above y 0 (otherwise Pos_y = Ground); once Pos_y reaches Leap_ground_y, restores the
    floor hitboxes and gets up. with Life < 0 it then increments Routine_2 instead
*/
static VOID Em24_dm_fall(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    damage state 3 (headings differ): turns once, by up to 0x80, toward the reverse of the
    target's heading and is pushed along the target's heading in motion 9, holds Timer0
    frames, then recovers. with Life < 0 it increments Routine_2 and restarts at Routine_3 0
*/
static VOID Em24_dm_lf(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    damage state 4 (headings match): turns once, by up to 0x80, toward the target's heading
    and is pushed along it in motion 0x0A, then plays motion 5 in reverse and picks a move.
    with Life < 0 it instead increments Routine_2 and restarts at Routine_3 0
*/
static VOID Em24_dm_lb(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    damage state 6 (weapons 10 and 17): same steps as Em24_dm_s
*/
static VOID Em24_dm_flame(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    damage state 5: falls to Leap_ground_y, restores the floor hitboxes and gets up; with
    Life < 0 it increments Routine_2 instead (used by Em24_die_wall_v)
*/
static VOID Em24_dm_up(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    picks the next move after a damage reaction, by distance and whether the target faces
    this enemy
*/
static VOID Em24_damage_after_ck(ENEMY_WORK* pEm);

/*
    sets Damage_no to the death state: 5 when pSca_dat is set or above ground, else 1 if the
    player's heading is within 0x400 of this enemy's, else 0
*/
static VOID Em24_die_ck(ENEMY_WORK* pEm);

/*
    Routine_0 3: on entry marks the enemy dead and picks the state with Em24_die_ck; then runs
    Em24_die[Damage_no]
*/
static VOID Em24_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    death state 0: frees the tongue (whichever enemy holds it), plays motion 0x14, then motion
    0x0B, then starts the spreading shadow
*/
static VOID Em24_die_f(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    death state 1: plays motion 0x15, then starts the spreading shadow
*/
static VOID Em24_die_b(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    death state 5: falls with Em24_dm_up, then plays motion 0x0B and starts the spreading shadow
*/
static VOID Em24_die_wall_v(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player-damage callback; dispatches through Em24_pldm_tbl by Routine_1, and the table is
    empty
*/
VOID EM_PLDM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    converts the part-space offset pSvec to a world position and spawns an effect there.
    no caller in this file
*/
static VOID Set_esp_w(ENEMY_WORK* pEm, ULONG Id, ULONG Type, ULONG Zoom, ULONG Cdir_y, ULONG Parts_no, SVECTOR* pSvec);

/*
    spawns an effect attached to part Parts_no at part-space offset pSvec
*/
static VOID Set_esp_s(ENEMY_WORK* pEm, ULONG Id, ULONG Type, ULONG Zoom, ULONG Cdir_y, ULONG Parts_no, SVECTOR* pSvec);

/*
    returns the signed angle from the enemy's heading to the player
*/
static LONG Get_dir_pl(ENEMY_WORK* pEm);

#endif // EM24_H
