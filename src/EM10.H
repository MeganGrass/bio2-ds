/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\EM10.H
 */

#ifndef EM10_H
#define EM10_H

#include "TYPES.H"

#include "EM_SUB.H"
#include "ROOT_CK.H"
#include "EM\EM_BE.H"

#define EM10_EF_LOWER       0x0001  // EM10_FREE.Etc_flg: the severed lower body walks (Em10_Kahannsin_walk); set by Em10_dm02
#define EM10_EF_DOWN        0x0002  // knocked down, lying or getting up; a hit makes it stand up
#define EM10_EF_POSE_B      0x0004  // second fall pose: motion 22 not 23 (Em10_mv07, Em10_Dead), Mot_dm 0 in Em10_mv06; set at init for AO types
#define EM10_EF_SHOVE       0x0008  // shoved stumble (Em10_mv0b); Em10_mv03 and Em10_pldm00 do not shove it again
#define EM10_EF_GETUP       0x0010  // getting up (Em10_mv06, Em10_mv0a): a hit goes to Em10_dm07, death to Em10_die05
#define EM10_EF_ARM_L       0x0020  // no bite on the Cdir_y + 0x100 side; set when parts 9..11 are knocked off (Em10_Damage) or parts 12..14 are torn (Em10_mv03)
#define EM10_EF_ARM_R       0x0040  // no bite on the Cdir_y - 0x100 side; set when parts 12..14 are knocked off (Em10_Damage) or parts 9..11 are torn (Em10_mv03)
#define EM10_EF_HEAD_ST     0x0080  // rolling head requested (Em10_mv03); Em10_Kubigoro swaps it for EM10_EF_HEAD_FLY
#define EM10_EF_HEAD_FLY    0x0100  // the detached head (part 8) is rolling (Em10_Kubigoro)
#define EM10_EF_NECK_LOCK   0x0200  // EM_MAIN sets NECK_FLG_LOCK_BODY_YAW; set while knocked down, cleared by Em10_mv06 and Em10_Die
#define EM10_EF_ROAM        0x0400  // walking to a random area (Em10_mv00); passed to Root_ck, which reads it as 0
#define EM10_EF_BURN        0x0800  // burning: with TYPE_ZON_FIRE_FLG or EM10_EF_RYUDM, 1 life per 8th A_timer frame
#define EM10_EF_RYUDM       0x1000  // set by Em10_Ryudm with EM10_EF_BURN; the gait veers every frame, the death is ITEM_11
#define EM10_EF_DRAIN_DEAD  0x2000  // the fire drain took Life below 0; Em10_die00 then uses its first motion
#define EM10_EF_DIE_COUNTED 0x4000  // Em10_Die has counted this zombie in Zonbi_cnt
#define EM10_EF_FAST        0x8000  // extra motion frame when Move_cnt % 3 == 2 (Em10_mv01, Em10_mv02); Id 0x11, some zombies with SYS_WESTERN_VER

#define EM10_UDE_FLG_FACE   0x01    // EM10_FREE.Ude_flg: Cdir_ck result; the arm's Old_y2 gets + 0x800 when clear
#define EM10_UDE_FLG_ARM    0x02    // torn arm: set parts 12..14, clear parts 9..11

#define TYPE_ZON_FIRE_FLG (1 << 7)               // Type: burning
#define TYPE_ZON_AO       (EM_TYPE_SCE_FLG | 2)  // dormant, motion 22
#define TYPE_ZON_UTU      (EM_TYPE_SCE_FLG | 4)  // dormant, motion 23
#define TYPE_ZON_AODIE    (EM_TYPE_SCE_FLG | 5)  // TYPE_ZON_AO with Life -1
#define TYPE_ZON_UTUDIE   (EM_TYPE_SCE_FLG | 7)  // TYPE_ZON_UTU with Life -1

#ifdef OVL_23
#define EM_MAIN        Em210
#define PLDAMEGE_EM    Pldamege_Em210
#define PLDIE_EM       Pldie_Em210
#else
#define EM_MAIN        Em110
#define PLDAMEGE_EM    Pldamege_Em110
#define PLDIE_EM       Pldie_Em110
#endif

typedef struct EM10_FREE
{
    UCHAR Walk_no;        // walk motion, 0 or 2; the second walk is + 4
    UCHAR Kahan_r0;       // severed lower body state, 0..8
    USHORT Etc_flg;       // EM10_EF_*
    UCHAR K_move_no;      // lower body motion number (JointMoveP)
    UCHAR K_move_cnt;     // lower body motion frame (JointMoveP)
    UCHAR K_hokan_flg;    // lower body interpolation flag (JointMoveP)
    UCHAR K_timer0;       // lower body countdown
    USHORT K_dir_y;       // lower body heading, Cdir_y when the body was cut in two
    UCHAR Dm_r0;          // 1 once Dm_cnt ran out; the next run-out knocks the zombie down
    UCHAR Dm_cnt;         // knockdown counter, signed; 16..31, 32..47 for the SYS_WESTERN_VER fast zombies
    ULONG* pK_kage;       // lower body shadow work
    ULONG Old_r;          // Routine_0..3 word of the previous frame, stored by EM_MAIN
    ULONG Next_r;         // Routine_0..3 word Em10_dm07 restores
    UCHAR Hanare_cnt;     // countdown; ROOM_EF_08 is set in Room_enemy_flg while nonzero
    UCHAR Die_r0;         // death variant: 0 none, 1 Em10_die04, 2 Em10_die03
    SHORT Ground;         // floor y when cut in two (Em10_dm02)
    UCHAR Mot_dm;         // Em10_die05_tbl row for a death while getting up, 0..2
    UCHAR Rnd_area;       // random room area from Rnd_area(); unused by Root_ck
    USHORT A_timer;       // EM_MAIN frame counter; paces the fire damage
    UCHAR W_timer;        // Em10_Dead water bob phase: 0 start, 0x80..0xBF running
    UCHAR Dam_s;          // voice cooldown, 150 after a groan
    UCHAR Fire_c;         // ITEM_16 hits taken; the zombie ignites at 9
    UCHAR Ude_down;       // torn arm: countdown from 60
    UCHAR Ude_down_r0;    // torn arm state: 0 idle, 1 start, 2 hanging, 3 detach, 4 done
    UCHAR Ude_flg;        // EM10_UDE_FLG_*
    UCHAR Ude_lock;       // countdown from 60 set by Em10_mv10; blocks its triggers
    UCHAR Pad27;          // unused
    SHORT U_pos_x;        // torn arm: anchor x, half the arm end's x in the player's root space
    SHORT U_pos_y;        // torn arm: anchor y, the arm end's y in the player's root space + 200
    SHORT U_pos_z;        // torn arm: anchor z, half the arm end's z in the player's root space
} EM10_FREE;

struct SPL_FREE_WORK
{
    SHORT Dest_x;          // unused
    SHORT Dest_z;          // unused
    USHORT Move_flg;       // unused
    UCHAR Spl_dummy000;    // unused
    UCHAR Spl_dummy001;    // unused
    ULONG ll;              // unused
    ULONG em_ll;           // unused
    ULONG Spl_dummy00;     // unused
    ULONG Spl_dummy01;     // unused
    ULONG Spl_dummy02;     // unused
    ULONG Spl_dummy03;     // unused
};

#define EF(p) ((EM10_FREE*)ENEMY_FREE(p))  // EM10_FREE of the zombie p

/*
    per-frame update of a zombie: sets Dest_x/Dest_z with Root_ck toward the player
    (G.pEnemy[1] when STAT_SUB_PLAYER is on and L_spl bits 30-31 are 1), then, unless
    STOP_EM is set, runs the Routine_0 handler and the torn arm, neck, severed lower
    body, water splash and rolling head updates, then the sequence sound and the
    collision checks

    pEm   zombie work
 */
VOID EM_MAIN(ENEMY_WORK* pEm);

/*
    start a zombie: random life (easy and SYS_WESTERN_VER tables, +15 under 4 enemies),
    hitbox, Free work, Id textures, then the start routine and pose by Type & 0x3F:
    2 and 4 dormant (Em10_mv07), 5 and 7 the same with Life -1, 6 walking, 8 feeding,
    0xA waiting for the script (Em10_mv11); odd Type is the crawler with half life.
    TYPE_ZON_FIRE_FLG sets it burning. Registers PLDAMEGE_EM and PLDIE_EM

    pEm   zombie work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em10_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    dispatch by Type & 0x3F through Em10_Move_type: even upright, odd crawling

    pEm   zombie work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em10_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    call the branch check, then the step handler of the upright zombie, both by Routine_1

    pEm   zombie work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em10_Move_type00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    call the branch check, then the step handler of the crawler, both by Routine_1

    pEm   zombie work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em10_Move_type01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    with line of sight (STATUS_FLG_ROOT_CK): go to Em10_mv01 when the player is under
    5000 away and within 0x400 of the facing; go to Em10_mv0e at random when the player
    is near and outside the facing cone, depending on G.Room_player_flg

    pEm   zombie work
 */
static VOID Em10_mv00_br(ENEMY_WORK* pEm);

/*
    stand in motion 0, voicing now and then, until Timer0 runs out with the player
    visible under 7500 (Em10_mv01); at random walk toward Dest_x/Dest_z for Timer0
    frames, going to Em10_mv01 when the player is under 3000, or visible under 7500

    pEm   zombie work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em10_mv00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    play the enemy SE numbered by the top nibble of the current sequence word when bit
    0x8000000 is set and the number is 0 or 1; called by Em10_mv01 and Em10_mv02 before
    they skip a motion frame

    pEm   zombie work
 */
static VOID Em10_seq_sound(ENEMY_WORK* pEm);

/*
    leave the walk: to Em10_mv10 (sub-player faced and close, or player ahead on
    another floor or Id 15), to Em10_mv0c on a wall hit with Sce_free0 bits 14/15, at
    random to Em10_mv0e, to the bite (Em10_mv03) when the player is just to one side
    and under 1200 away, to the feeding Em10_mv0a for a player at Life -0x8000

    pEm   zombie work
 */
static VOID Em10_mv01_br(ENEMY_WORK* pEm);

/*
    walk toward Dest_x/Dest_z; the Em10_walk_rnd segments bend the heading and voice at
    random; at times switch to Em10_mv02 when the player is near. Burning or
    EM10_EF_FAST zombies step an extra motion frame when Move_cnt % 3 is 2. While
    burning (TYPE_ZON_FIRE_FLG or EM10_EF_RYUDM) with EM10_EF_BURN, every 8th A_timer
    frame costs 1 life and veers it, dying at Life < 0; EM10_EF_RYUDM also veers every frame

    pEm   zombie work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em10_mv01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    as Em10_mv01_br, with a single random Em10_mv0e test (player under 3000 away and
    outside the facing cone)

    pEm   zombie work
 */
static VOID Em10_mv02_br(ENEMY_WORK* pEm);

/*
    second walk (motion Walk_no + 4) toward Dest_x/Dest_z, voicing at the start when
    Dam_s allows; after a wall hit it turns away for a few frames. Same life drain as
    Em10_mv01. Back to Em10_mv01 when Timer0 runs out, the player is held, or with
    Timer0 under 120 when the player is over 5000 away or outside the facing cone

    pEm   zombie work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em10_mv02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty branch check

    pEm   zombie work
 */
static VOID Em10_mv03_br(ENEMY_WORK* pEm);

/*
    bite, upright or crawling (Type & 1): put the player into the matching reaction
    and apply the damage on the table's frame (button mashing shortens the hold). When
    that kills the player, start the death reaction and go to Em10_mv08. Otherwise the
    upright zombie staggers back, usually falls (Em10_mv06) and can shove another zombie
    into Em10_mv0b; the crawler's head is destroyed or kicked off and it dies

    pEm   zombie work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em10_mv03(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    crawler: start the bite (Routine_1 1) and hold the player when it is not held,
    under 1300 away, on the same floor and just to one side of the facing; a side is
    skipped when EM10_EF_ARM_L / EM10_EF_ARM_R is set

    pEm   zombie work
 */
static VOID Em10_mv04_br(ENEMY_WORK* pEm);

/*
    crawl forward (motion 5); while Spd_x is over 20 turn toward Dest_x/Dest_z, with an
    extra turn step every 8 to 15 such frames

    pEm   zombie work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em10_mv04(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty branch check

    pEm   zombie work
 */
static VOID Em10_mv05_br(ENEMY_WORK* pEm);

/*
    empty step handler

    pEm   zombie work
    Kan   not used
    Seq   not used
 */
static VOID Em10_mv05(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty branch check

    pEm   zombie work
 */
static VOID Em10_mv06_br(ENEMY_WORK* pEm);

/*
    knockdown and get-up: fall in one of two poses while the hitbox narrows, lie with a
    low hitbox for a random time, then stand up (EM10_EF_GETUP) while the hitbox grows
    back and return to Em10_mv01

    pEm   zombie work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em10_mv06(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty branch check

    pEm   zombie work
 */
static VOID Em10_mv07_br(ENEMY_WORK* pEm);

/*
    lie dormant (motion 22 or 23, DAMAGE_CNT_HOLD, neck tracking off) while
    EM_TYPE_SCE_FLG is set, then stand up and go to Em10_mv01

    pEm   zombie work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em10_mv07(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty branch check

    pEm   zombie work
 */
static VOID Em10_mv08_br(ENEMY_WORK* pEm);

/*
    start after a bite kills the player: play motion 24 placed relative to the player,
    voicing once, then set EM_TYPE_SCE_FLG and go to the feeding Em10_mv0a

    pEm   zombie work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em10_mv08(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    lying crawler: start the bite (Routine_1 1) and hold the player when it is not
    held, under 1300 away, within 0x200 of the facing, in sight and on the same floor

    pEm   zombie work
 */
static VOID Em10_mv09_br(ENEMY_WORK* pEm);

/*
    set motion 23 once, then hold in Routine_2 1

    pEm   zombie work
    Kan   not used
    Seq   not used
 */
static VOID Em10_mv09(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty branch check

    pEm   zombie work
 */
static VOID Em10_mv0a_br(ENEMY_WORK* pEm);

/*
    feeding: loop random motions 18 to 20, spawning an effect at the head on frames
    flagged 0x10000, until EM_TYPE_SCE_FLG clears; then stand up and go to Em10_mv01.
    Entered at Routine_2 6 it first plays the stand-up motion reversed while turning
    toward the player

    pEm   zombie work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em10_mv0a(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty branch check

    pEm   zombie work
 */
static VOID Em10_mv0b_br(ENEMY_WORK* pEm);

/*
    shoved stumble (EM10_EF_SHOVE): slide from speed 400, losing 30 per frame, along
    the facing (Timer3 0) or against it (Timer3 1, set by the zombie that shoved it).
    When the speed runs out it usually falls (Em10_mv06), else finishes the motion
    and goes to Em10_mv01

    pEm   zombie work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em10_mv0b(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty branch check

    pEm   zombie work
 */
static VOID Em10_mv0c_br(ENEMY_WORK* pEm);

/*
    turn to the heading in Sce_free0 & 0xFFF, then loop a motion from the room's motion
    tables for 60 to 187 frames and go to Em10_mv01; Sce_free1 bit 14 is set while
    running, bit 15 on frames whose sequence word has 0x10000

    pEm   zombie work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em10_mv0c(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty branch check

    pEm   zombie work
 */
static VOID Em10_mv0d_br(ENEMY_WORK* pEm);

/*
    lunge to the floor (motion 10, DAMAGE_CNT_HOLD): from frame 18, when the player is
    near, ahead, on the same floor and not held, turn into a crawler and bite; else
    lie down (Em10_mv06) when the motion ends

    pEm   zombie work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em10_mv0d(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    during the second motion of Em10_mv0e (Routine_2 3, Move_cnt under 11), start the
    bite (Em10_mv03) and hold the player when it is not held, under 1300 away, on the
    same floor, not Id 15 and just to one side of the facing; a side is skipped when
    EM10_EF_ARM_L / EM10_EF_ARM_R is set

    pEm   zombie work
 */
static VOID Em10_mv0e_br(ENEMY_WORK* pEm);

/*
    approach: turn toward the player in a first motion (voicing when Dam_s allows),
    then play a second motion steering toward the player and moving forward; back to
    the walk when it ends or Move_cnt reaches 25

    pEm   zombie work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em10_mv0e(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty branch check

    pEm   zombie work
 */
static VOID Em10_mv0f_br(ENEMY_WORK* pEm);

/*
    reinitialise the zombie in place: life from Em10_life, hitbox, Free work and the Id
    0x1F texture, then reset every part's matrices, rotation, colour and flags and
    hide parts 15 and 16

    pEm   zombie work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em10_mv0f(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty branch check

    pEm   zombie work
 */
static VOID Em10_mv10_br(ENEMY_WORK* pEm);

/*
    play motion 17, spawning an effect at the head with SE 5 on frame 10; when it ends
    return to Routine_1 0 and set Ude_lock to 60

    pEm   zombie work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em10_mv10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty branch check

    pEm   zombie work
 */
static VOID Em10_mv11_br(ENEMY_WORK* pEm);

/*
    hold motion 0 of the room's motion tables until Sce_free0 bit 0 is set, play it
    through applying its speed, then clear DAMAGE_CNT_HOLD, EM_TYPE_SCE_FLG and SC_AT
    and stand up (Em10_mv06, Routine_2 6)

    pEm   zombie work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em10_mv11(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    hit handling: release a player held by this zombie; crawlers use Em10_haidm, a
    zombie getting up Em10_dm07. Knock the zombie down (Em10_mv06) when Dm_cnt has run
    out; a downed zombie gets the damage-id visuals and stands up. Otherwise may tear
    off an arm, then dispatch Em10_dm[Routine_1 - 1][Damage_no]

    pEm   zombie work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em10_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    flinch (Em10_dm01 once Dm_r0 is 1): voice and hit effect, tilt the torso over 3
    frames and back over 16, may start the bite during the return, then pick the next
    routine by distance, facing and chance

    pEm   zombie work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em10_dm00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    knockback: stagger motion by hit direction with hit and trailing effects; damage
    id ITEM_10 ignites, ITEM_11 applies Em10_Ryudm and at random loses an arm
    (EM10_EF_ARM_L / EM10_EF_ARM_R); then go to Em10_mv01, Em10_mv02, Em10_mv0d or
    Em10_mv0e

    pEm   zombie work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em10_dm01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    set TYPE_ZON_FIRE_FLG, spawn id 5 effects on the body parts present and, unless
    Routine_1 is ITEM_16, darken the part colours

    pEm   zombie work
 */
static VOID Em10_Firedm(ENEMY_WORK* pEm);

/*
    set EM10_EF_RYUDM and EM10_EF_BURN, recolour seven parts and spawn id 4 effects at
    the root and, where present, parts 12 and 3

    pEm   zombie work
 */
static VOID Em10_Ryudm(ENEMY_WORK* pEm);

/*
    spawn id 5 effects at the root and, if present, part 3, and darken ten part colours

    pEm   zombie work
 */
static VOID Em10_Tudm(ENEMY_WORK* pEm);

/*
    spawn seven effects: four at the root with random offsets, one at the root, one
    each at parts 9 and 3 using the last offset

    pEm   zombie work
 */
static VOID Em10_Spdm(ENEMY_WORK* pEm);

/*
    cut the body apart: go to Em10_die03 or Em10_die04 depending on aim, water,
    sub-player and chance (Die_r0 keeps the choice); otherwise tilt back and split
    at parts 0/1, dropping the upper body. The zombie continues as a crawler and
    EM10_EF_LOWER starts the severed lower body (Em10_Kahannsin_walk)

    pEm   zombie work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em10_dm02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    play a stagger motion by hit direction, then go to Em10_mv01; no table refers to it

    pEm   zombie work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em10_dm03(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    reaction to the part recorded in pDamage_work: a hit on part 3 or 6 sets Damage_no
    to 3 (Em10_dm05 from the next frame); otherwise spawn an effect there and slide
    along the recorded heading with shrinking speed, then go to Em10_mv01 or
    Em10_mv02. Routine_2 steps 2 to 5 are never entered

    pEm   zombie work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em10_dm04(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    fall reaction: unless the damage id is ITEM_12, half the time part 3 comes off
    (part 4 hidden) and half of those times parts 5 and 6 too (part 7 hidden); plays
    motion 1. A zombie dying from the hit stays alive with Life 10, except a 1-in-4
    death when part 3 came off; in water or with a sub player it goes to Em10_Dead,
    otherwise it becomes a crawler

    pEm   zombie work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em10_dm05(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    crawler hit reaction: effect and voice, motion 6 and the damage-id visuals, then
    resume crawling with Type 1

    pEm   zombie work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em10_dm06(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    hit while getting up: keep the motion and tilt the torso in two phases with the hit
    effect and damage-id visuals (negative life is raised to 0 with an extra effect).
    On the first step Old_r is copied to Next_r when its Routine_0 is 1; when the
    motion ends Next_r is restored with Routine_2 + 1 and the standing hitbox returns

    pEm   zombie work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em10_dm07(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    stagger: motion 28, 29 or 30 with a random hit effect and a nudge away from the
    player, then Em10_mv01, Em10_mv02 or, at random with a near player ahead, Em10_mv0d

    pEm   zombie work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em10_dm08(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    death handling: count the kill once, release a held player and, on the first step,
    set PARTS_BE_CUT_CK on parts 3, 4, 6, 7 and 8. Crawlers use Em10_haidie, a zombie
    getting up Em10_die05; a downed one gets the damage-id visuals and goes to
    Em10_Dead step 9; otherwise dispatch Em10_die[Routine_1 - 1][Damage_no]

    pEm   zombie work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em10_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    collapse in one of two motions (EM10_EF_DRAIN_DEAD forces the first) with the
    damage-id visuals and blood while falling; then go to Em10_Dead. At random (1 in
    4; not in water, with a sub player, after the second motion or after an ITEM_11
    hit burned the head) it survives as a crawler with Life 1

    pEm   zombie work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em10_die00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    crawler death: effect, voice and damage-id visuals (no Em10_Ryudm when
    EM10_EF_RYUDM is already set), motion 7, then Em10_Dead

    pEm   zombie work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em10_die01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    usually go to Em10_die04, depending on damage id and chance; otherwise burst the
    head, detach or hide arm parts, swap the root model for part 16's and stagger by
    hit direction, then may walk a short time before the final motion; ends in Em10_Dead

    pEm   zombie work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em10_die02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    burst the head (part 8), then at random fall at once or first walk toward
    Dest_x/Dest_z for 30 to 93 frames; ends in Em10_Dead

    pEm   zombie work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em10_die03(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    thrown death: effects toward the player (damage id ITEM_12: one at the part
    recorded in pDamage_work), a fall motion by relative facing and a slide losing 50
    speed per frame; ends in Em10_Dead

    pEm   zombie work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em10_die04(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    death while getting up: the Em10_die05_tbl row Mot_dm picks the motion by whether
    Move_cnt is below the row's threshold; applies the damage-id visuals, then Em10_Dead

    pEm   zombie work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em10_die05(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    scenario state (Routine_0 8): dispatch through Em10_sce by Routine_1

    pEm   zombie work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em10_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    play motion 0, keeping foot 1 planted once interpolation ends

    pEm   zombie work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em10_sce00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    walk toward Dest_x/Dest_z, turning 0x24 per frame, at the walk motion's speed

    pEm   zombie work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em10_sce01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    lunge at the actor G.pEnemy[Sce_free3] until motion frame 17, then play motion 24
    while putting that actor into the scenario routine (SplRoutine 4, 0x20) with this
    zombie's sub-motion 1 tables; continues at the feeding step of Em10_sce03

    pEm   zombie work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em10_sce02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    play the stand-up motion reversed while turning to the actor G.pEnemy[Sce_free3],
    then loop random feeding motions, spawning an effect at the head on frames flagged
    0x10000

    pEm   zombie work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em10_sce03(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    burst the head (part 8), play a fall motion, then go to Em10_Dead

    pEm   zombie work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em10_sce04(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    corpse state (Routine_0 7, steps in Routine_1): set Life to -1, recolour and grow
    the shadow, then rest at once or (1 in 3) twitch for a while first; step 9 plays a
    death motion and restarts. A burning corpse darkens, one in water rises and bobs

    pEm   zombie work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em10_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player's reaction to a zombie bite: dispatch through Pldamage_Em10_tbl by
    Routine_1, then in water splash (Em10_water) when Move_cnt & 0xF is 1 and the root
    part is no more than 500 below the water level

    pEm   player work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
VOID PLDAMEGE_EM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player bitten by an upright zombie (pEm->pEnemy_ptr): turn relative to it, play the
    grab, hold and break-free motions with blood at the head and, on break-free frames
    9 to 13, shove other zombies in contact into Em10_mv0b; then return the player to
    normal control

    pEm   player work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em10_pldm00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty; Pldamage_Em10_tbl does not refer to it

    pEm   player work
    Kan   not used
    Seq   not used
 */
static VOID Em10_pldm01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player bitten by a crawler: turn relative to it, play the grab and hold (blood at
    part 3 on motion frames 0 and 3), the break-free motion and motion 9; then return
    the player to normal control

    pEm   player work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em10_pldm02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player's death by a zombie: dispatch through Pldie_Em10_tbl by Routine_1, then in
    water add a splash and its sound when Move_cnt & 0xF is 1 and the root part is no
    more than 500 below the water level

    pEm   player work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
VOID PLDIE_EM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player death by bite: death motion, sound, timed pad vibration, effects at the
    head and a colour tint on the head and root parts; then set Life to -0x8000 and
    loop the next motion with random pauses

    pEm   player work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em10_pldie00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    run the severed lower body while EM10_EF_LOWER is set (state in Kahan_r0): walk it
    along the heading K_dir_y, play its finishing motions and leave it lying, moving
    its own shadow; below state 4 it also rebuilds Super_matrix from the motion's root

    pEm   zombie work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em10_Kahannsin_walk(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    rolling-head physics (EM10_EF_HEAD_ST start, EM10_EF_HEAD_FLY running): detach
    part 8, spin it, apply gravity and bounce it off walls and ground with an effect
    each time; remove it on the third counted impact or when it is still inside a wall

    pEm   zombie work
 */
static VOID Em10_Kubigoro(ENEMY_WORK* pEm);

/*
    spawn four splash effects at the water level: two at the root part and two offset
    300 along the facing, with directions 0x400 apart

    pEm   zombie work
 */
static VOID Em10_water(ENEMY_WORK* pEm);

/*
    torn-arm sequence (state in Ude_down_r0): hang the arm parts 9..11 or 12..14
    (EM10_UDE_FLG_ARM) on the player's root part for up to 60 frames with jitter and
    effects, then let it fall; at once when the hold point is over 800 away
    horizontally

    pEm   zombie work
 */
static VOID Em10_ude_down(ENEMY_WORK* pEm);

#endif      // EM10_H
