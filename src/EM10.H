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
#include "MATRIX.H"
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

#define EM10_R0_SCENARIO  8  // Em10_Scenario, Routine_1 is EM10_SCE_*

#define EM10_R1_STAND        0   // upright Routine_1 of EM10_R0_MOVE: stand or wander (Em10_mv00)
#define EM10_R1_WALK         1   // walk (Em10_mv01)
#define EM10_R1_WALK2        2   // second walk (Em10_mv02)
#define EM10_R1_BITE         3   // bite (Em10_mv03)
#define EM10_R1_DOWN         5   // knockdown and get-up (Em10_mv06)
#define EM10_R1_BITE_KILL    6   // after a bite kills the player (Em10_mv08)
#define EM10_R1_DORMANT      7   // lie dormant (Em10_mv07)
#define EM10_R1_FEED         8   // feeding (Em10_mv0a)
#define EM10_R1_SHOVED       9   // shoved stumble (Em10_mv0b)
#define EM10_R1_BANG         10  // turn to a heading, then room motions: wall banging (Em10_mv0c)
#define EM10_R1_LUNGE_FALL   11  // lunge to the floor (Em10_mv0d)
#define EM10_R1_APPROACH     12  // turn and close in on the player (Em10_mv0e)
#define EM10_R1_REINIT       13  // reinitialise in place (Em10_mv0f); room scripts store it
#define EM10_R1_HEAD_SPRAY   14  // motion 17 with a head effect on frame 10 (Em10_mv10)
#define EM10_R1_SCE_WAIT     15  // wait for the script (Em10_mv11)
#define EM10_R1_CRAWL_MOVE   0   // crawler Routine_1 of EM10_R0_MOVE: crawl (Em10_mv04)
#define EM10_R1_CRAWL_BITE   1   // crawler bite (Em10_mv03)
#define EM10_R1_CRAWL_LIE    2   // crawler lying in wait (Em10_mv09)
#define EM10_R1_DEAD_MOTION  9   // Em10_Dead step: death motion, then Em10_Dead restarts

#define EM10_SCE_HOLD        0  // Routine_1 of EM10_R0_SCENARIO: play motion 0 (Em10_sce00)
#define EM10_SCE_WALK_DEST   1  // walk toward Dest_x/Dest_z (Em10_sce01)
#define EM10_SCE_LUNGE       2  // lunge at G.pEnemy[Sce_free3] (Em10_sce02)
#define EM10_SCE_FEED        3  // feed, facing G.pEnemy[Sce_free3] (Em10_sce03)
#define EM10_SCE_HEAD_BURST  4  // burst the head, then die (Em10_sce04)

#define EM10_MOT_WALK_A            0  // Walk_no: walk motion of the base set (pKan_t_ptr); + 4 is its second walk
#define EM10_MOT_WALK_B            2  // Walk_no: the other walk motion

#define EM10_STAND_IDLE            1  // Routine_2 of Em10_mv00: stand
#define EM10_STAND_WALK_START      2  // start walking
#define EM10_STAND_WALK            3  // walk a while
#define EM10_WALK_LOOP             1  // Routine_2 of Em10_mv01 and Em10_mv02: walking
#define EM10_BITE_GRAB             1  // Routine_2 of Em10_mv03: lunge and grab
#define EM10_BITE_HOLD_START       2  // start the hold motion
#define EM10_BITE_HOLD             3  // holding
#define EM10_BITE_BREAK_START      4  // start letting go
#define EM10_BITE_BREAK            5  // letting go
#define EM10_BITE_CRAWL_DIE        6  // crawler: dies
#define EM10_BITE_STAGGER_START    7  // upright: start staggering back
#define EM10_BITE_STAGGER          8  // staggering
#define EM10_BITE_END              9  // back to EM10_R1_STAND
#define EM10_CRAWL_LOOP            1  // Routine_2 of Em10_mv04: crawling
#define EM10_DOWN_FALL             1  // Routine_2 of Em10_mv06: falling
#define EM10_DOWN_LIE_START        2  // start lying
#define EM10_DOWN_LIE              3  // lying
#define EM10_DOWN_TWITCH_START     4  // start a twitch
#define EM10_DOWN_TWITCH           5  // twitching
#define EM10_DOWN_GETUP_START      6  // start getting up
#define EM10_DOWN_GETUP            7  // getting up
#define EM10_DOWN_END              8  // up again
#define EM10_DORMANT_LIE           1  // Routine_2 of Em10_mv07: lying dormant
#define EM10_DORMANT_GETUP_START   2  // start getting up
#define EM10_DORMANT_GETUP         3  // getting up
#define EM10_DORMANT_END           4  // up
#define EM10_KILL_PLAY             1  // Routine_2 of Em10_mv08: motion 24
#define EM10_KILL_END              2  // go to feeding
#define EM10_LIE_HOLD              1  // Routine_2 of Em10_mv09: lie in wait
#define EM10_FEED_LOOP             1  // Routine_2 of Em10_mv0a: feeding motion
#define EM10_FEED_NEXT             2  // pick the next feeding motion
#define EM10_FEED_GETUP_START      3  // start getting up
#define EM10_FEED_GETUP            4  // getting up
#define EM10_FEED_GETUP_END        5  // up, back to walking
#define EM10_FEED_SIT_START        6  // start getting down to feed
#define EM10_FEED_SIT              7  // getting down (motion 21 reversed)
#define EM10_FEED_SIT_END          8  // restart from step 0
#define EM10_SHOVE_SLIDE           1  // Routine_2 of Em10_mv0b: sliding
#define EM10_SHOVE_END             2  // finish the motion
#define EM10_BANG_TURN             1  // Routine_2 of Em10_mv0c: turn to the heading
#define EM10_BANG_MOTION_START     2  // start a room motion
#define EM10_BANG_MOTION           3  // loop it
#define EM10_BANG_END              4  // finished
#define EM10_LUNGE_FALL            1  // Routine_2 of Em10_mv0d: lunging
#define EM10_LUNGE_END             2  // lie down
#define EM10_APPROACH_TURN         1  // Routine_2 of Em10_mv0e: turning motion
#define EM10_APPROACH_STEP_START   2  // start the second motion
#define EM10_APPROACH_STEP         3  // closing in
#define EM10_SPRAY_PLAY            1  // Routine_2 of Em10_mv10: motion 17
#define EM10_SCE_WAIT_HOLD         1  // Routine_2 of Em10_mv11: hold the room motion
#define EM10_FLINCH_BEND           1  // Routine_2 of Em10_dm00: tilt the torso
#define EM10_FLINCH_RECOVER        2  // tilt back
#define EM10_FLINCH_END            3  // pick the next routine
#define EM10_KNOCKBACK_PLAY        1  // Routine_2 of Em10_dm01: stagger
#define EM10_KNOCKBACK_END         2  // finished
#define EM10_CUT_STAGGER           1  // Routine_2 of Em10_dm02: stagger and split
#define EM10_CUT_SPLIT             2  // finish as a crawler
#define EM10_DM03_PLAY             1  // Routine_2 of Em10_dm03: stagger
#define EM10_DM03_END              2  // finished
#define EM10_SLIDE_MOVE            1  // Routine_2 of Em10_dm04: sliding
#define EM10_SLIDE_SQUASH_START    2  // never entered
#define EM10_SLIDE_SQUASH          3  // never entered
#define EM10_SLIDE_UNSQUASH_START  4  // never entered
#define EM10_SLIDE_UNSQUASH        5  // never entered
#define EM10_SLIDE_END             6  // back to walking
#define EM10_FALL_PLAY             1  // Routine_2 of Em10_dm05: motion 1
#define EM10_FALL_END              2  // finished
#define EM10_CRAWL_DM_PLAY         1  // Routine_2 of Em10_dm06: motion 6
#define EM10_CRAWL_DM_END          2  // resume crawling
#define EM10_TILT_BEND             1  // Routine_2 of Em10_dm07: tilt the torso
#define EM10_TILT_RECOVER          2  // tilt back
#define EM10_TILT_END              3  // finish the motion
#define EM10_STAGGER_PLAY          1  // Routine_2 of Em10_dm08: stagger
#define EM10_STAGGER_END           2  // finished
#define EM10_DIE_PLAY              1  // Routine_2 of Em10_die00, die01 and die04: death motion
#define EM10_DIE_END               2  // go to EM_R0_DEAD
#define EM10_DIE02_STAGGER         1  // Routine_2 of Em10_die02: stagger
#define EM10_DIE02_CHOOSE          2  // walk on or fall
#define EM10_DIE02_FALL            3  // falling
#define EM10_DIE02_END             4  // go to EM_R0_DEAD
#define EM10_DIE02_WALK_START      5  // start walking headless
#define EM10_DIE02_WALK            6  // walking headless
#define EM10_DIE03_FALL            1  // Routine_2 of Em10_die03: falling
#define EM10_DIE03_END             2  // go to EM_R0_DEAD
#define EM10_DIE03_WALK_START      3  // start walking headless
#define EM10_DIE03_WALK            4  // walking headless
#define EM10_DIE05_FIRST           1  // Routine_2 of Em10_die05: first motion
#define EM10_DIE05_SECOND          2  // second motion
#define EM10_DIE05_END             3  // go to EM_R0_DEAD
#define EM10_SCE_HOLD_PLAY         1  // Routine_2 of Em10_sce00
#define EM10_SCE_WALK_LOOP         1  // Routine_2 of Em10_sce01
#define EM10_SCE_LUNGE_JUMP        1  // Routine_2 of Em10_sce02: lunge
#define EM10_SCE_LUNGE_GRAB_START  2  // take hold of the actor
#define EM10_SCE_LUNGE_GRAB        3  // holding
#define EM10_SCE_LUNGE_END         4  // go to EM10_SCE_FEED
#define EM10_SCE_FEED_SIT          1  // Routine_2 of Em10_sce03: getting down
#define EM10_SCE_FEED_LOOP_START   2  // start a feeding motion
#define EM10_SCE_FEED_LOOP         3  // feeding
#define EM10_SCE_FEED_NEXT         4  // restart
#define EM10_SCE_BURST_FALL        1  // Routine_2 of Em10_sce04: fall
#define EM10_SCE_BURST_END         2  // go to EM_R0_DEAD

#define EM10_DEAD_TWITCH           1  // Routine_1 of EM_R0_DEAD: twitch motion
#define EM10_DEAD_TWITCH_END       2  // pick a short wait
#define EM10_DEAD_TWITCH_WAIT      3  // short wait
#define EM10_DEAD_SLOW_WAIT        4  // wait before a slow twitch
#define EM10_DEAD_SLOW_TWITCH      5  // slow twitch motion
#define EM10_DEAD_SLOW_END         6  // pick a long wait
#define EM10_DEAD_REST             7  // lie still
#define EM10_DEAD_SHADOW           8  // grow the shadow, then rest
#define EM10_DEAD_MOTION_PLAY      10 // play the death motion
#define EM10_DEAD_RESTART          11 // restart from step 0

#define EM10_PLDM_STAND            0  // Routine_1 of the bitten player: upright zombie, + Cdir_ck
#define EM10_PLDM_CRAWL            2  // crawler, + Cdir_ck
#define EM10_PLDM_GRAB             1  // Routine_2 of Em10_pldm00 and Em10_pldm02: grabbed
#define EM10_PLDM_HOLD_START       2  // start the hold motion
#define EM10_PLDM_HOLD             3  // held
#define EM10_PLDM_BREAK_START      4  // start breaking free; Em10_mv03 stores this
#define EM10_PLDM_BREAK            5  // breaking free
#define EM10_PLDM_END              6  // Em10_pldm00: return control
#define EM10_PLDM_FINISH_START     6  // Em10_pldm02: start motion 9
#define EM10_PLDM_FINISH           7  // Em10_pldm02: motion 9
#define EM10_PLDM_CRAWL_END        8  // Em10_pldm02: return control

#define EM10_PLDIE_BITE            1  // Routine_2 of Em10_pldie00: death motion
#define EM10_PLDIE_LOOP_START      2  // start the next motion
#define EM10_PLDIE_LOOP            3  // loop it
#define EM10_PLDIE_PAUSE_START     4  // start a pause
#define EM10_PLDIE_PAUSE           5  // paused
#define EM10_PLDIE_END             6  // stores PL_R0_DEAD

#define EM10_SCE0_BANG_DIR_MASK  ANGLE_MASK                             // Sce_free0: heading Em10_mv0c turns to
#define EM10_SCE0_RELEASE        0x0001                                 // Sce_free0, set by the script: releases Em10_mv11
#define EM10_SCE0_BANG_ALT       0x4000                                 // Sce_free0: Em10_mv0c uses the alternate bang motions
#define EM10_SCE0_BANG           0x8000                                 // Sce_free0: bang without the alternate motions
#define EM10_SCE0_BANG_MASK      (EM10_SCE0_BANG | EM10_SCE0_BANG_ALT)  // either bit: a solid hit while walking starts Em10_mv0c
#define EM10_SCE1_BANGING        0x4000                                 // Sce_free1, set by Em10_mv0c while it runs
#define EM10_SCE1_IMPACT         0x8000                                 // Sce_free1: impact frame (EM10_SEQ_HEAD_ESP), polled by rooms for the sound

#define TYPE_ZON_CRAWL      (1 << 0)               // Type: crawler; odd sub-types take Em10_Move_type01
#define TYPE_ZON_EASY_DOWN  (1 << 6)               // Type: knocked down at Dm_cnt <= 0x17, not 0 (bar ITEM_01); Em10_dm00 never refills Dm_cnt
#define TYPE_ZON_FIRE_FLG   (1 << 7)               // Type: burning
#define TYPE_ZON_CRAWL_LIE  1                      // sub-type: crawler lying in wait (Em10_mv09)
#define TYPE_ZON_AO         (EM_TYPE_SCE_FLG | 2)  // dormant, motion 22
#define TYPE_ZON_CRAWL_MOVE 3                      // sub-type: crawler already crawling (Em10_mv04)
#define TYPE_ZON_UTU        (EM_TYPE_SCE_FLG | 4)  // dormant, motion 23
#define TYPE_ZON_AODIE      (EM_TYPE_SCE_FLG | 5)  // TYPE_ZON_AO with Life -1
#define TYPE_ZON_WALK       6                      // sub-type: starts walking (Em10_mv01)
#define TYPE_ZON_UTUDIE     (EM_TYPE_SCE_FLG | 7)  // TYPE_ZON_UTU with Life -1
#define TYPE_ZON_EAT        8                      // sub-type: feeding (Em10_mv0a)
#define TYPE_ZON_SCE_WAIT   0xA                    // sub-type: waiting for the script (Em10_mv11)

#define EM10_SEQ_HEAD_ESP   0x00010000             // frame word: feeding motions spawn an effect at the head; Em10_mv0c copies it to Sce_free1 bit 15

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

#define EF(p) ((EM10_FREE*)EmFree(p))      // EM10_FREE of the zombie p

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
    play the enemy SE numbered by MoveEmSeNo when the current frame word has SEQ_EM_SE
    and the number is 0 or 1; called by Em10_mv01 and Em10_mv02 before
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
    crawler: start the bite (EM10_R1_CRAWL_BITE) and hold the player when it is not held,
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
    lying crawler: start the bite (EM10_R1_CRAWL_BITE) and hold the player when it is not
    held, under 1300 away, within 0x200 of the facing, in sight and on the same floor

    pEm   zombie work
 */
static VOID Em10_mv09_br(ENEMY_WORK* pEm);

/*
    set motion 23 once, then hold in EM10_LIE_HOLD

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
    flagged EM10_SEQ_HEAD_ESP, until EM_TYPE_SCE_FLG clears; then stand up and go to
    Em10_mv01. Entered at EM10_FEED_SIT_START it first plays the stand-up motion reversed while
    turning toward the player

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
    running, bit 15 on frames whose frame word has EM10_SEQ_HEAD_ESP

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
    during the second motion of Em10_mv0e (EM10_APPROACH_STEP, Move_cnt under 11), start the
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
    return to EM10_R1_STAND and set Ude_lock to 60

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
    and stand up (Em10_mv06, EM10_DOWN_GETUP_START)

    pEm   zombie work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em10_mv11(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    hit handling: release a player held by this zombie; crawlers use Em10_haidm, a
    zombie getting up Em10_dm07. Knock the zombie down (Em10_mv06) when Dm_cnt has run
    out; a downed zombie gets the damage-id visuals and stands up. Otherwise may tear
    off an arm, then dispatch Em10_dm[Routine_1 - ITEM_01][Damage_no]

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
    Em10_mv02. EM10_SLIDE_SQUASH_START to EM10_SLIDE_UNSQUASH are never entered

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
    On the first step Old_r is copied to Next_r when its Routine_0 is EM_R0_MOVE; when the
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
    Em10_Dead at EM10_R1_DEAD_MOTION; otherwise dispatch Em10_die[Routine_1 - ITEM_01][Damage_no]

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
    scenario state (EM10_R0_SCENARIO): dispatch through Em10_sce by Routine_1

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
    while putting that actor into the scenario routine (PL_R0_SCENARIO, PL_R1_SCE_ZOMBIE_BITE) with this
    zombie's sub-motion 1 tables; continues at the feeding step of Em10_sce03

    pEm   zombie work
    Kan   Kan (joint) table address of the motion set in use
    Seq   Seq table address of the same motion set
 */
static VOID Em10_sce02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    play the stand-up motion reversed while turning to the actor G.pEnemy[Sce_free3],
    then loop random feeding motions, spawning an effect at the head on frames flagged
    EM10_SEQ_HEAD_ESP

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
    corpse state (EM_R0_DEAD, steps in Routine_1): set Life to -1, recolour and grow
    the shadow, then rest at once or (1 in 3) twitch for a while first; EM10_R1_DEAD_MOTION plays a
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
