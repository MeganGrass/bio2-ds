/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\EM20.H
 */

#ifndef EM20_H
#define EM20_H

#include "TYPES.H"

#include "EM_SUB.H"

#define TYPE_DOG_WALK       0                           // Type: wanders, approaches when the player is near
#define TYPE_DOG_YORI       1                           // approaches the player
#define TYPE_DOG_RUN        2                           // runs at the player
#define TYPE_DOG_WALK2      4                           // wanders, then runs when the player comes close
#define TYPE_DOG_EAT        5                           // eats until the player comes close
#define TYPE_DOG_RUSH       6                           // starts in the rush move (Em20_Move_rush); no room spawns it
#define TYPE_DOG_HOUSE      7                           // house dog: motions, then body-slam leaps
#define TYPE_DOG_HOUSE_LEAP 8                           // house dog: starts in the body-slam leaps
#define TYPE_DOG_OUTSIDE    9                           // runs between areas until it jumps in; no room spawns it
#define TYPE_DOG_SLEEP      (EM_TYPE_LOW_PRIO_FLG | 3)  // asleep until the player comes close; the flag is cleared on waking; no room spawns it
#define TYPE_DOG_RTN_MASK   0x7F                        // Type bits 0-6: index into em20_routine_tbl

#define EM20_SEQ_BLOOD      0x00010000                  // frame word: Em20_mv_eat00 spawns blood
#define EM20_SEQ_BLOOD_EXTRA 0x00020000                // frame word: the same, plus 1 in 4 a second blood effect
#define EM20_SEQ_SE8        0x00040000                  // frame word: Em20_Move plays enemy SE 8

// entry point and player-death handler; OVL_24 builds the disc 2 copy
#ifdef OVL_24
#define EM_MAIN     Em220
#define PLDIE_EM    Pldie_Em220
#else
#define EM_MAIN     Em120
#define PLDIE_EM    Pldie_Em120
#endif

#ifdef LOCALE_JA_JP
#define EM20_BITE_DAMAGE  12    // life taken by a bite; a target with this much or less counts as nearly dead
#else
#define EM20_BITE_DAMAGE  20    // life taken by a bite; a target with this much or less counts as nearly dead
#endif

#define EM20_R1_WALK      0   // Routine_1 of EM_R0_MOVE: wander (Em20_Move_walk)
#define EM20_R1_APPROACH  1   // close in on the target (Em20_Move_yori)
#define EM20_R1_RUN       2   // run at the target (Em20_Move_run)
#define EM20_R1_ATTACK    3   // leaping bite (Em20_Move_atck)
#define EM20_R1_SLEEP     4   // asleep (Em20_Move_sleep)
#define EM20_R1_THREAT    5   // threat motions (Em20_Move_ikaku)
#define EM20_R1_BACK      6   // step back (Em20_Move_back)
#define EM20_R1_CRITICAL  7   // critical bite (Em20_Move_critical)
#define EM20_R1_ESCAPE    8   // run off to another area (Em20_Move_escape)
#define EM20_R1_FLOOROUT  9   // player on another floor (Em20_Move_floorout)
#define EM20_R1_WALK2     10  // wander, then run (Em20_Move_walk2)
#define EM20_R1_DIED      11  // after ROOM_EF_06 (Em20_Move_died)
#define EM20_R1_EAT       12  // eating (Em20_Move_eat)
#define EM20_R1_HOUSE     13  // house dog (Em20_Move_house)
#define EM20_R1_RUSH      14  // rush (Em20_Move_rush)
#define EM20_R1_BODYSLAM  15  // body slam (Em20_Move_bodyatck)
#define EM20_R1_JUMPIN    16  // jump in (Em20_Move_jumpin)

#define EM20_WANDER_STEP    1  // Routine_2 of Em20_rndwalk: walking
#define EM20_WANDER_WAIT    2  // standing
#define EM20_WANDER_AREA    3  // routing to another area
#define EM20_APPROACH_STEP  1  // Routine_2 of Em20_Move_yori: approaching
#define EM20_RUN_CHASE      1  // Routine_2 of Em20_Move_run: chase (Em20_Mv_run10)
#define EM20_RUN_SKID       2  // skid turn (Em20_Mv_run20)
#define EM20_RUN_AREA       3  // run between areas (Em20_Mv_run30)
#define EM20_SKID_SLOW      1  // Routine_3 of Em20_Mv_run20: slowing down; above it speeds up again
#define EM20_AREA_SET       1  // Routine_3 of Em20_Mv_run30: area chosen
#define EM20_THREAT_PLAY    1  // Routine_2 of Em20_Move_ikaku: playing
#define EM20_BACK_STEP      1  // Routine_2 of Em20_Move_back: stepping back
#define EM20_ESCAPE_RUN     1  // Routine_2 of Em20_Move_escape: running
#define EM20_FLOOROUT_WAIT  1  // Routine_2 of Em20_Move_floorout: waiting
#define EM20_DIED_WALK      1  // Routine_2 of Em20_Move_died: walking up
#define EM20_DIED_STAND     2  // standing

#define EM20_ATCK_FLIGHT     1  // Routine_2 of Em20_Move_atck: in the air (Em20_Mv_atck10)
#define EM20_ATCK_LAND       2  // landing (Em20_Mv_atck20)
#define EM20_ATCK_REBOUND    3  // rebound after a bite (Em20_Mv_atck30)
#define EM20_WINDUP_RUN      1  // Routine_3 of Em20_Mv_atck00: wind-up running
#define EM20_LAND_GROUND     1  // Routine_3 of Em20_Mv_jump20 and Em20_Mv_bodyatck30: touched down
#define EM20_REBOUND_AIR     1  // Routine_3 of Em20_Mv_atck30: in the air
#define EM20_REBOUND_GROUND  2  // on the ground
#define EM20_SLEEP_WAIT      1  // Routine_2 of Em20_Move_sleep: waiting (Em20_Mv_sleep10)
#define EM20_SLEEP_RISE      2  // getting up (Em20_Mv_sleep20)
#define EM20_SLEEP_IDLE      3  // awake (Em20_Mv_sleep30)
#define EM20_IDLE_COUNT      1  // Routine_3 of Em20_Mv_sleep30: waiting
#define EM20_CRIT_FINISH     1  // Routine_2 of Em20_Move_critical: second stage (Em20_Mv_critical10)
#define EM20_CRIT_HOLD       1  // Routine_3 of Em20_Mv_critical00: holding
#define EM20_CRIT_LAST       1  // Routine_3 of Em20_Mv_critical10: last motion
#define EM20_EAT_IDLE        1  // Routine_2 of Em20_Move_eat: stop eating (Em20_Mv_sleep30)
#define EM20_EAT_CHEW        1  // Routine_3 of Em20_mv_eat00: eating
#define EM20_EAT_ALERT       2  // pause before getting up
#define EM20_HOUSE_RUN       1  // Routine_2 of Em20_Move_house: running (Em20_mv_house10)
#define EM20_HOUSE_PLAY      1  // Routine_3 of Em20_mv_house00: playing motions
#define EM20_HRUN_CIRCLE     1  // Routine_3 of Em20_mv_house10: circling
#define EM20_HRUN_ALIGN      2  // lining up
#define EM20_HRUN_STRAIGHT   3  // straight to the scenery

#define EM20_RUSH_FLIGHT    1  // Routine_2 of Em20_Move_rush, bodyatck and jumpin: in the air
#define EM20_RUSH_LAND      2  // landing
#define EM20_RUSH_REBOUND   3  // Routine_2 of Em20_Move_bodyatck: rebound off the scenery
#define EM20_RUSH_SET       1  // Routine_3 of Em20_Mv_rush00: start the wind-up
#define EM20_RUSH_WINDUP    2  // wind-up running
#define EM20_JUMPIN_WINDUP  1  // Routine_3 of Em20_Mv_jumpin00: wind-up running

#define EM20_DMG_AIR        1  // Routine_2 of the normal hit: falling (Em20_Dmg_nml10)
#define EM20_DMG_SLIDE      2  // sliding, then down and up (Em20_Dmg_nml20)
#define EM20_DMG_QUICK_UP   3  // gets up at once (Em20_Dmg_nml30)
#define EM20_DMG_REVIVE     4  // Em20_Dmg_nml40; nothing stores it
#define EM20_DOWN_LIE       1  // Routine_3 of Em20_Dmg_nml20: lying
#define EM20_DOWN_RISE      2  // rising
#define EM20_QUICK_UP_PLAY  1  // Routine_3 of Em20_Dmg_nml30: playing
#define EM20_REVIVE_DONE    1  // Routine_3 of Em20_Dmg_nml40: life restored
#define EM20_CMB_AIR        1  // Routine_2 of the combo hit: falling (Em20_Dmg_combo10)
#define EM20_CMB_SLIDE      2  // sliding (Em20_Dmg_combo20)
#define EM20_CMB_DOWN       3  // down (Em20_Dmg_combo30)
#define EM20_CMB_MOVED      1  // Routine_3 of Em20_Dmg_combo10: moved once
#define EM20_CMB_TURNED     1  // Routine_3 of Em20_Dmg_combo20: turned once

#define EM20_DIE_AIR       1  // Routine_2 of the death steps: falling (Em20_Dmg_nml10)
#define EM20_DIE_SLIDE     2  // sliding, then down (Em20_Die_nml20)
#define EM20_DIE_REVIVE    3  // Em20_Dmg_nml40
#define EM20_DIE_LIE       1  // Routine_3 of Em20_Die_nml20: lying
#define EM20_BANG_FALL     1  // Routine_2 of Em20_Die_bang: fall without the head (Em20_Die_bang10)
#define EM20_BANG_CHECKED  1  // Routine_3 of Em20_Die_bang10 in the air: distance checked
#define EM20_BANG_LIE      1  // Routine_3 of Em20_Die_bang10 on the ground: lying
#define EM20_DEAD_DONE     1  // Routine_1 of EM_R0_DEAD: set up
#define EM20_PLDIE_START   0  // player Routine_1 in PLDIE_EM: start
#define EM20_PLDIE_PLAY    1  // playing
#define EM20_PLDIE_END     2  // finished

#define EM20_MOT_RUN             2   // motion number: run straight ahead
#define EM20_MOT_THREAT_A        3   // first threat motion (Em20_Move_ikaku)
#define EM20_MOT_THREAT_B        4   // second threat motion, follows EM20_MOT_THREAT_A
#define EM20_MOT_HOUSE_WALK      11  // house dog: the motion that moves it (Em20_mv_house00)
#define EM20_MOT_RUN_TURN_P      12  // run while Cdir_y is increasing
#define EM20_MOT_RUN_TURN_N      13  // run while Cdir_y is decreasing

typedef struct EM20_FREE
{
    UCHAR Area_keep;    // room area the dog heads for (Rnd_area)
    UCHAR Jump_flg;     // 1 while airborne in a leap or knockback
    SHORT Stress;       // raised by failed attacks and escapes; past 450 forces Spin_flg
    UCHAR Spin_flg;     // 1 requests the skid turn (EM20_RUN_SKID), then cleared
    UCHAR Fix_cnt;      // frames the chase keeps its heading
    UCHAR Hit_type;     // bite result: 0 none yet, 1 normal bite, 2 critical bite
    UCHAR Blood;        // blood effects Set_blood may still spawn
    UCHAR Em_next;      // 1 stops the slide after a knockback; the critical bite also sets it once
    UCHAR Kage_routine; // shadow grow step: 0 start, 1 growing, 2 done
    UCHAR Bang_ok;      // 1 during a leap attack; lets Em20_Die_bang00 burst the head
    UCHAR Combo_flg;    // bits 0-5 hit stage (1 first hit, 2 recovering), bit 6 recovery motion started, bit 7 combo reaction
    SHORT Dash_turn;    // turn-rate limit while running
    UCHAR Kill_ok;      // not used
    UCHAR Target_pl;    // 0 the main player is the target, 1 the sub player
    SHORT Yori_fx;      // approach target offset, x
    SHORT Yori_fz;      // approach target offset, z
    UCHAR No_hit;       // nonzero: Atck_hit_ck reports no hit
    UCHAR House_flg;    // 1 for house dogs (TYPE_DOG_HOUSE, TYPE_DOG_HOUSE_LEAP); blocks the combo reaction
    UCHAR Outside;      // 1 for TYPE_DOG_OUTSIDE: runs between areas until Em20_Mv_jumpin00 clears it
    UCHAR No_atck;      // frames until the next attack in Em20_Mv_run30
    UCHAR Stay;         // updates in a row with XZ unchanged or At_em_no set
    UCHAR No_voice;     // 1 suppresses the death cry
    UCHAR No_fire;      // counted down each update by EM_MAIN; never set
} EM20_FREE;

/*
    per-frame update of a dog, skipped while STOP_EM is set: counts down
    Damage_cnt and No_fire, runs the Routine_0 handler and the collision
    checks, and counts in Stay the updates with no XZ movement

    pEm   dog work
 */
VOID EM_MAIN(ENEMY_WORK* pEm);

/*
    sets up a new dog by Type: clears the Free area, rolls Life, sets shadow,
    hit box and neck data, picks the starting move and registers the
    player-death handler. the At_w width goes to Atd[1], not Atd[0]; TYPE_DOG_HOUSE
    falls through into the TYPE_DOG_HOUSE_LEAP setup; the Free clear writes 12 words from
    Free[1], the last one past Free[]

    pEm   dog work
    Kan   Kan table of the motion
    Seq   Seq table of the motion
 */
static VOID Em20_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs the Routine_1 movement handler, then plays enemy sound 8 when the
    current frame word has EM20_SEQ_SE8

    pEm   dog work
    Kan   Kan table of the motion
    Seq   Seq table of the motion
 */
static VOID Em20_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    random wander: walks straight until scenery contact, picks a random
    room area (1 time in 32 standing for 90 frames first) and heads for it
    until out of contact; now and then spawns a Set_blood effect of type 6

    pEm      dog work
    Kan      Kan table of the motion
    Seq      Seq table of the motion
    returns  Root_ck's result on frames that call it, else 0
 */
static ULONG Em20_rndwalk(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    wanders; on the player's floor, starts the approach (EM20_R1_APPROACH) when the
    player is within 4000, Root_ck returned 1 or ROOM_EF_05 is set, else runs
    (EM20_R1_RUN) on ROOM_PF_STATE_A

    pEm   dog work
    Kan   Kan table of the motion
    Seq   Seq table of the motion
 */
static VOID Em20_Move_walk(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    approach: walks toward the target plus a random offset. within 3000 it
    attacks when facing the target from over 600. a counter built up by
    nearness and ROOM_PF_LOUD_STEP starts a run, as do ROOM_PF_STATE_A
    and ROOM_EF_05

    pEm   dog work
    Kan   Kan table of the motion
    Seq   Seq table of the motion
 */
static VOID Em20_Move_yori(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs the Routine_2 run step, poses the joints and neck, then checks the
    floor and ROOM_EF_06

    pEm   dog work
    Kan   Kan table of the motion
    Seq   Seq table of the motion
 */
static VOID Em20_Move_run(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    run start: sets the run motion and turn step (random if another active
    enemy with id 0x20 exists) and goes to the chase step, or to the
    area-running step when Outside is set

    pEm   dog work
    Kan   Kan table of the motion
    Seq   Seq table of the motion
 */
static VOID Em20_Mv_run00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    chase: runs at the target (holding its heading while Fix_cnt counts
    down). acts on Atck_range_ck: adds Stress on a negative result, escapes
    on -2, attacks on 1. a result of -4 or Stress over 450 starts the skid
    turn. with Fix_cnt running, the target pointer read for the Stress reset
    is uninitialised

    pEm   dog work
    Kan   Kan table of the motion
    Seq   Seq table of the motion
 */
static VOID Em20_Mv_run10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    skid turn: turns toward the target while still moving along the old
    heading, slowing to 10 and then speeding back up. returns to the chase
    step once turned half a circle or aligned

    pEm   dog work
    Kan   Kan table of the motion
    Seq   Seq table of the motion
 */
static VOID Em20_Mv_run20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs between random room areas, veering for 30 frames when stuck, and
    attacks when No_atck is 0 and Atck_range_ck is nonzero (negative codes
    included) or the target is straight ahead. that straight-ahead test
    passes the target's Pos_y as its z

    pEm   dog work
    Kan   Kan table of the motion
    Seq   Seq table of the motion
 */
static VOID Em20_Mv_run30(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs the Routine_2 attack step, aims the neck and calls
    Set_blood(pEm, 4, 0)

    pEm   dog work
    Kan   Kan table of the motion
    Seq   Seq table of the motion
 */
static VOID Em20_Move_atck(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    leap wind-up: after 8 frames launches and raises ROOM_EF_05. its 0x20
    turn for motions 12 and 13 never happens, since Jump_set has already
    changed Move_no

    pEm   dog work
    Kan   Kan table of the motion
    Seq   Seq table of the motion
 */
static VOID Em20_Mv_atck00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    sets the jump speeds, an 8-frame Timer0, motion 20 and the hit-zone bits,
    and clears Hit_type and Blood

    pEm    dog work
    spd_x  forward speed (Spd_x)
    spd_y  vertical speed (Spd_y), negative is up
 */
static VOID Jump_set(ENEMY_WORK* pEm, LONG spd_x, LONG spd_y);

/*
    attack leap: vibrates the pad on a hit. once it stops rising, starts
    the critical bite if Hit_type is 2, else switches to the landing step

    pEm   dog work
    Kan   Kan table of the motion
    Seq   Seq table of the motion
 */
static VOID Em20_Mv_atck10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    one leap frame with gravity and hit test

    pEm      dog work
    Kan      Kan table of the motion
    Seq      Seq table of the motion
    returns  1 when Atck_hit_ck reports hit type 1, -1 once no longer rising
             without it, else 0
 */
static LONG Em20_Mv_jump10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    attack landing: runs the landing step, then returns to running and
    clears Fix_cnt and Hit_type

    pEm   dog work
    Kan   Kan table of the motion
    Seq   Seq table of the motion
 */
static VOID Em20_Mv_atck20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    shared landing: falls to the ground (sound 10), then slides while
    slowing toward speed 240

    pEm      dog work
    Kan      Kan table of the motion
    Seq      Seq table of the motion
    returns  1 when the landing motion ends, else 0
 */
static LONG Em20_Mv_jump20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    rebound after a hit: falls with its motion turned half a circle while
    rotating up to half a circle, then returns to running with a random
    Fix_cnt

    pEm   dog work
    Kan   Kan table of the motion
    Seq   Seq table of the motion
 */
static VOID Em20_Mv_atck30(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs the Routine_2 sleep step

    pEm   dog work
    Kan   Kan table of the motion
    Seq   Seq table of the motion
 */
static VOID Em20_Move_sleep(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    asleep: wakes when L_pl is within 3500 (5000 while the player's Routine_0/1 pair is
    PL_R0_MOVE, PL_R1_MV_RUN). on ROOM_PF_STATE_A or ROOM_EF_05 the first dog wakes at once and
    sets ROOM_EF_07; later ones wake after a random delay

    pEm   dog work
    Kan   Kan table of the motion
    Seq   Seq table of the motion
 */
static VOID Em20_Mv_sleep00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    counts down Timer0, then starts waking

    pEm   dog work
    Kan   Kan table of the motion
    Seq   Seq table of the motion
 */
static VOID Em20_Mv_sleep10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    when the wake motion ends, sets EM_BE_HIT_PART1, clears EM_TYPE_LOW_PRIO_FLG and
    goes to the last sleep step

    pEm   dog work
    Kan   Kan table of the motion
    Seq   Seq table of the motion
 */
static VOID Em20_Mv_sleep20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    plays motion 0 for a random time, then starts the approach (EM20_R1_APPROACH)

    pEm   dog work
    Kan   Kan table of the motion
    Seq   Seq table of the motion
 */
static VOID Em20_Mv_sleep30(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    threat display: plays motion 3 then 4 (with sound 4), then starts
    running

    pEm   dog work
    Kan   Kan table of the motion
    Seq   Seq table of the motion
 */
static VOID Em20_Move_ikaku(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    backs away while turning toward the target for 15 motion frames, then
    starts running when the motion ends

    pEm   dog work
    Kan   Kan table of the motion
    Seq   Seq table of the motion
 */
static VOID Em20_Move_back(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs the first critical-bite stage while Routine_2 is RNO_INIT, else the second

    pEm   dog work
    Kan   Kan table of the motion
    Seq   Seq table of the motion
 */
static VOID Em20_Move_critical(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    critical bite on the main player: first puts the player in routine 6
    with a vibration sequence, then keeps both posed, marking parts at
    motion frames 0x62 and 0x66, until the motion ends. once Timer2 runs
    out (at once if the player's Id is odd) it also sets the death and game
    over flags and ROOM_EF_06 and lets the dog fall

    pEm   dog work
    Kan   Kan table of the motion
    Seq   Seq table of the motion
 */
static VOID Em20_Mv_critical00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    after the bite: plays motion 24, then motion 25 twice, and starts eating

    pEm   dog work
    Kan   Kan table of the motion
    Seq   Seq table of the motion
 */
static VOID Em20_Mv_critical10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    escape: adds 300 Stress and runs toward a random area for a random
    time, then returns to running

    pEm   dog work
    Kan   Kan table of the motion
    Seq   Seq table of the motion
 */
static VOID Em20_Move_escape(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    used while the player is on another floor (Ck_Floor): stands for 60
    frames, then wanders

    pEm   dog work
    Kan   Kan table of the motion
    Seq   Seq table of the motion
 */
static VOID Em20_Move_floorout(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    wanders (the starting move of type 4); on the player's floor, runs when
    within 4000 or on ROOM_EF_05 or ROOM_PF_STATE_A

    pEm   dog work
    Kan   Kan table of the motion
    Seq   Seq table of the motion
 */
static VOID Em20_Move_walk2(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    used once ROOM_EF_06 is set: walks to the player, or to an active
    sub player whose Life is 0, and stops when close and facing or when
    At_em_no is set

    pEm   dog work
    Kan   Kan table of the motion
    Seq   Seq table of the motion
 */
static VOID Em20_Move_died(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs the eating step while Routine_2 is RNO_INIT, else the last sleep step

    pEm   dog work
    Kan   Kan table of the motion
    Seq   Seq table of the motion
 */
static VOID Em20_Move_eat(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    eats (motion 14) until the player is close or ROOM_PF_STATE_A
    disturbs it (after a random delay once ROOM_EF_07 is set); frame
    bits trigger blood effects. does not react while the player's life is
    negative

    pEm   dog work
    Kan   Kan table of the motion
    Seq   Seq table of the motion
 */
static VOID Em20_mv_eat00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    house move: runs the motion step while Routine_2 is RNO_INIT, else the
    running step; then aims the neck

    pEm   dog work
    Kan   Kan table of the motion
    Seq   Seq table of the motion
 */
static VOID Em20_Move_house(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    plays 1-4 random picks of motion 11 or 26, moving only during 11, then
    starts the running step

    pEm   dog work
    Kan   Kan table of the motion
    Seq   Seq table of the motion
 */
static VOID Em20_mv_house00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs in a tight turn for a random time, until the heading is within
    0x780-0x880. then either (7 in 16) starts the body-slam leap or runs
    straight until scenery contact and returns to the motion step

    pEm   dog work
    Kan   Kan table of the motion
    Seq   Seq table of the motion
 */
static VOID Em20_mv_house10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs the Routine_2 rush step, then aims the neck

    pEm   dog work
    Kan   Kan table of the motion
    Seq   Seq table of the motion
 */
static VOID Em20_Move_rush(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    leap wind-up for rush and body slam: waits with Damage_cnt bit 7 set
    while Routine_3 is RNO_INIT; from EM20_RUSH_SET it sets the jump and launches
    after 8 frames

    pEm   dog work
    Kan   Kan table of the motion
    Seq   Seq table of the motion
 */
static VOID Em20_Mv_rush00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    leap with hits disabled (also used by jump-in): switches to the landing
    step once it stops rising

    pEm   dog work
    Kan   Kan table of the motion
    Seq   Seq table of the motion
 */
static VOID Em20_Mv_rush10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    rush landing: then starts running, clearing Damage_cnt bit 7, Fix_cnt
    and No_hit

    pEm   dog work
    Kan   Kan table of the motion
    Seq   Seq table of the motion
 */
static VOID Em20_Mv_rush20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs the Routine_2 body-slam step, then aims the neck

    pEm   dog work
    Kan   Kan table of the motion
    Seq   Seq table of the motion
 */
static VOID Em20_Move_bodyatck(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    body-slam leap with hits disabled: lands once it stops rising; on
    scenery contact reverses and halves its speed, sets Sce_free0 to 1 and
    goes to the rebound step

    pEm   dog work
    Kan   Kan table of the motion
    Seq   Seq table of the motion
 */
static VOID Em20_Mv_bodyatck10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    body-slam landing: then goes to the running step of the house move and
    clears Damage_cnt bit 7

    pEm   dog work
    Kan   Kan table of the motion
    Seq   Seq table of the motion
 */
static VOID Em20_Mv_bodyatck20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    body-slam rebound: falls to the ground while turning up to a quarter
    circle; when the motion ends, goes to the running step of the house move

    pEm   dog work
    Kan   Kan table of the motion
    Seq   Seq table of the motion
 */
static VOID Em20_Mv_bodyatck30(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs the Routine_2 jump-in step

    pEm   dog work
    Kan   Kan table of the motion
    Seq   Seq table of the motion
 */
static VOID Em20_Move_jumpin(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    jump-in wind-up: sets the jump with scenery collision off, clears
    Outside and launches after 8 frames

    pEm   dog work
    Kan   Kan table of the motion
    Seq   Seq table of the motion
 */
static VOID Em20_Mv_jumpin00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    jump-in landing: re-enables scenery collision (the height test compares
    Pos_y with itself plus a negative offset, so it passes at once). when
    the landing ends, takes the player's floor number and starts running,
    clearing Damage_cnt bit 7, Fix_cnt and No_hit

    pEm   dog work
    Kan   Kan table of the motion
    Seq   Seq table of the motion
 */
static VOID Em20_Mv_jumpin20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs the combo handler while Combo_flg bit 7 is set, else the handler
    for damage type Routine_1

    pEm   dog work
    Kan   Kan table of the motion
    Seq   Seq table of the motion
 */
static VOID Em20_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs the Routine_2 normal-hit step

    pEm   dog work
    Kan   Kan table of the motion
    Seq   Seq table of the motion
 */
static VOID Em20_Dmg_nml(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    hit start: picks the knockback direction from the player's heading plus
    a random offset. with Combo_flg set outside the house state, continues
    as a combo; else knocks back in the air or on the ground, with the hit
    motion and blood. plays sound 1 only in the damage routine

    pEm   dog work
    Kan   Kan table of the motion
    Seq   Seq table of the motion
 */
static VOID Em20_Dmg_nml00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    knockback fall: on landing plays sound 11 and goes to the recovery
    step, or at random (2 in 16, if alive and not in a combo or house
    state) sound 10 and the quick recovery

    pEm   dog work
    Kan   Kan table of the motion
    Seq   Seq table of the motion
 */
static VOID Em20_Dmg_nml10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    recovery: while Em_next is 0 slides while slowing to 0 (the hit start
    clears it; a knockback landing, or a further hit that goes straight to
    the combo recovery, sets it). plays the recovery motions, then ends the
    reaction: back to the house move, a threat display if facing the
    target, else backing away

    pEm   dog work
    Kan   Kan table of the motion
    Seq   Seq table of the motion
 */
static VOID Em20_Dmg_nml20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    quick recovery: plays motion 22 from frame 15, then restores the
    full-height box and starts running

    pEm   dog work
    Kan   Kan table of the motion
    Seq   Seq table of the motion
 */
static VOID Em20_Dmg_nml30(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    first call only: re-rolls Life from the standard tables (ignoring
    SYS_WESTERN_VER), clears the hit-zone bits and sets Damage_cnt bit 7

    pEm   dog work
    Kan   Kan table of the motion
    Seq   Seq table of the motion
 */
static VOID Em20_Dmg_nml40(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs the Routine_2 combo step, then makes three Set_blood calls on
    random parts

    pEm   dog work
    Kan   Kan table of the motion
    Seq   Seq table of the motion
 */
static VOID Em20_Dmg_combo(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    a further hit during a reaction: adds blood (more for damage types 15
    and 18; otherwise with sound 1), then continues in the air or on the
    ground after the first hit, or goes to the combo recovery

    pEm   dog work
    Kan   Kan table of the motion
    Seq   Seq table of the motion
 */
static VOID Em20_Dmg_combo00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    airborne combo step: on the first frame moves one randomized step and
    turns a little, then runs the knockback fall

    pEm   dog work
    Kan   Kan table of the motion
    Seq   Seq table of the motion
 */
static VOID Em20_Dmg_combo10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    ground combo step: slides (turning a little at first); when the motion
    ends, goes to the combo recovery

    pEm   dog work
    Kan   Kan table of the motion
    Seq   Seq table of the motion
 */
static VOID Em20_Dmg_combo20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    combo recovery: once per hit, except damage type 12, nudges and turns
    the dog; then runs the normal recovery, clearing Combo_flg bit 6 from
    EM20_DOWN_RISE on

    pEm   dog work
    Kan   Kan table of the motion
    Seq   Seq table of the motion
 */
static VOID Em20_Dmg_combo30(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    sets Blood to 2 - Damage_no / 3 and spawns effects (the loop also sees
    Set_blood lower Blood), then switches to the normal hit

    pEm   dog work
    Kan   Kan table of the motion
    Seq   Seq table of the motion
 */
static VOID Em20_Dmg_gnml(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    as Em20_Dmg_gnml with 4 - Damage_no / 3, and sets Damage_cnt bit 7

    pEm   dog work
    Kan   Kan table of the motion
    Seq   Seq table of the motion
 */
static VOID Em20_Dmg_fire(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    acid hit: recolors a random part, spawns the blood_id_tbl[9] effect
    there, then switches to the normal hit

    pEm   dog work
    Kan   Kan table of the motion
    Seq   Seq table of the motion
 */
static VOID Em20_Dmg_H2SO4(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    electric hit: runs the hit start once, then the normal-hit steps every
    frame, adding two spark effects every third frame

    pEm   dog work
    Kan   Kan table of the motion
    Seq   Seq table of the motion
 */
static VOID Em20_Dmg_spark(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs the Routine_2 step of the second normal-hit table

    pEm   dog work
    Kan   Kan table of the motion
    Seq   Seq table of the motion
 */
static VOID Em20_Dmg_nml2(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    if EM_BE_HIT_PART1 or EM_BE_HIT_PART2 is set and the dog is not jumping,
    pops it into the air; then runs the normal hit start

    pEm   dog work
    Kan   Kan table of the motion
    Seq   Seq table of the motion
 */
static VOID Em20_Dmg_nml2_00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    sets the Atd[0] hit box: a 500-high box with only EM_BE_HIT_PART0, or a
    1000-high box with EM_BE_HIT_PART0 and EM_BE_HIT_PART1

    pEm   dog work
    Type  0 low box, else tall box
 */
static VOID Set_dmghit(ENEMY_WORK* pEm, ULONG Type);

/*
    runs the death handler for damage type Routine_1

    pEm   dog work
    Kan   Kan table of the motion
    Seq   Seq table of the motion
 */
static VOID Em20_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    normal death: uses die_nml_init (by Routine_1) while Routine_2 is RNO_INIT,
    else die_nml_tbl (by Routine_2)

    pEm   dog work
    Kan   Kan table of the motion
    Seq   Seq table of the motion
 */
static VOID Em20_Die_nml(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    death start: sets the dead flag and runs the hit start with Combo_flg
    cleared, plays sound 7 unless No_voice, and stops the dog if the combo
    count was 2

    pEm   dog work
    Kan   Kan table of the motion
    Seq   Seq table of the motion
 */
static VOID Em20_Die_nml00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    death finish: while Em_next is 0 (no fall landing) slides while slowing
    to 0. when the current motion ends plays motion 18, and when that ends
    enters the dead routine

    pEm   dog work
    Kan   Kan table of the motion
    Seq   Seq table of the motion
 */
static VOID Em20_Die_nml20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    head-burst death: runs the Routine_2 step and calls Set_blood on parts
    3 and 2

    pEm   dog work
    Kan   Kan table of the motion
    Seq   Seq table of the motion
 */
static VOID Em20_Die_bang(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    bursts the head only for a jumping dog with Bang_ok, Damage_no below 3,
    and a 3 in 4 roll; if its target is the main player, that player also
    takes the damage reaction. otherwise dies normally

    pEm   dog work
    Kan   Kan table of the motion
    Seq   Seq table of the motion
 */
static VOID Em20_Die_bang00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    disables neck tracking and sets the break-apart flags, motion
    parameters and color on 7 parts from bang_parts_no

    pEm   dog work
 */
static VOID Set_head_bomb(ENEMY_WORK* pEm);

/*
    head-burst fall: falls (stopping forward motion within 1400 of the
    player) until landed, then finishes with motion 18 and enters the dead
    routine

    pEm   dog work
    Kan   Kan table of the motion
    Seq   Seq table of the motion
 */
static VOID Em20_Die_bang10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    gory death: runs the Routine_2 step from die_gnml_tbl and calls
    Set_blood on parts 3 and 2

    pEm   dog work
    Kan   Kan table of the motion
    Seq   Seq table of the motion
 */
static VOID Em20_Die_gnml(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    damage type 9 with Damage_no 3 or more dies normally. otherwise dies
    without the death cry and bursts the head parts; type 9 also tries one
    effect on a random part not already broken off

    pEm   dog work
    Kan   Kan table of the motion
    Seq   Seq table of the motion
 */
static VOID Em20_Die_gnml00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    fire death: dies normally; if Damage_no is below 3 or the damage type is
    16, adds 6 effects and recolors 17 parts dark

    pEm   dog work
    Kan   Kan table of the motion
    Seq   Seq table of the motion
 */
static VOID Em20_Die_fire(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    acid death: dies normally; if Damage_no is below 3, recolors 17 parts
    and adds two effects

    pEm   dog work
    Kan   Kan table of the motion
    Seq   Seq table of the motion
 */
static VOID Em20_Die_H2SO4(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    electric death: runs the Routine_2 step, adding two spark effects every
    other frame

    pEm   dog work
    Kan   Kan table of the motion
    Seq   Seq table of the motion
 */
static VOID Em20_Die_spark(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    electric death start: dies normally, recolors 17 parts and spawns spark
    effects

    pEm   dog work
    Kan   Kan table of the motion
    Seq   Seq table of the motion
 */
static VOID Em20_Die_spark00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Routine_0 EM_R0_SCENARIO handler: does nothing

    pEm   dog work
    Kan   Kan table of the motion
    Seq   Seq table of the motion
 */
static VOID Em20_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    dead routine: sets EM_BE_DYING once, then updates the shadow

    pEm   dog work
    Kan   Kan table of the motion
    Seq   Seq table of the motion
 */
static VOID Em20_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    recolors the shadow, then grows it by 8 per frame for 90 frames

    pEm   dog work
 */
static VOID Em20_Blood_move(ENEMY_WORK* pEm);

/*
    player death by this enemy: starts the death motion with neck tracking
    off, then positions the player from the motion (facing reversed for that
    step, Pos_y on the ground) until it ends

    pEm   the dying player
    Kan   Kan table of the motion
    Seq   Seq table of the motion
 */
VOID PLDIE_EM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs Rot_neck_em on parts 2 and 3, leaving Neck_no 2

    pEm   dog work
 */
static VOID Dog_rot_neck(ENEMY_WORK* pEm);

/*
    raises Spd_x by g up to limit; does nothing at or above limit

    pEm    dog work
    g      step added
    limit  top speed
 */
static VOID Rate_speed_up(ENEMY_WORK* pEm, LONG g, LONG limit);

/*
    lowers Spd_x by g down to limit; does nothing at or below limit

    pEm    dog work
    g      step subtracted
    limit  lowest speed
 */
static VOID Rate_speed_down(ENEMY_WORK* pEm, LONG g, LONG limit);

/*
    picks the run motion by the sign of the turn step; on a change, sets
    Hokan_flg to 15 if it was below 7

    pEm    dog work
    d_tmp  turn step: 0 straight, else the sign picks the turn side
 */
static VOID Set_run_motion(ENEMY_WORK* pEm, SHORT d_tmp);

/*
    attack check against the target

    pEm      dog work
    returns  -2 for a dead target. for a target within 4000 on the same
             floor: -1 if not facing it, -4 if its Damage_cnt bit 7 is set,
             -2 if its Life is EM20_BITE_DAMAGE or less, Cdir_ck passes and
             Stress is below 600, else 1. 0 otherwise
 */
static LONG Atck_range_ck(ENEMY_WORK* pEm);

/*
    bite test against the player or sub player. hits when no hit is recorded,
    the target's Damage_cnt bit 7 is clear, part 4 is within 1000 in XZ (700
    at target Life EM20_BITE_DAMAGE or less) and the dog is on the target's
    floor, under 1800 above its ground. clears Stress, takes EM20_BITE_DAMAGE
    life. a kill with Cdir_ck failing, Target_pl 0 (tested, not pl) and target
    Id not 15 is Hit_type 2 (critical bite); else Hit_type 1 and EM20_ATCK_REBOUND

    pEm      dog work
    pl       0 main player, else sub player
    returns  Hit_type
 */
static ULONG hit_ck_main(ENEMY_WORK* pEm, LONG pl);

/*
    unless No_hit, runs the bite test on the player and, if it has no hit,
    on an active sub player

    pEm      dog work
    returns  Hit_type, or 0
 */
static ULONG Atck_hit_ck(ENEMY_WORK* pEm);

/*
    if Blood is nonzero, spawns one blood_id_tbl[type] effect on a part of
    this dog (of the main player for type 4) and lowers Blood by 1. the
    direction is the facing plus (Rnd() & (Dir * 2 - 1)) - Dir; with Dir 0
    the mask is all ones, so the whole Rnd() value is added

    pEm    dog work
    parts  part number (bit 7 ignored)
    type   blood_id_tbl row
 */
static VOID Set_blood(ENEMY_WORK* pEm, UCHAR parts, UCHAR type);

/*
    puts the player or sub player into the damage routine with Routine_1
    dir + 2, and sets Damage_cnt bit 7

    pl   0 main player, else the sub player
    dir  hit direction from Cdir_ck
 */
static VOID Em20_Pl_to_dmg(ULONG pl, UCHAR dir);

/*
    puts the player or sub player into the death routine

    pl   0 main player, else the sub player
 */
static VOID Em20_Pl_to_die(ULONG pl);

/*
    when the player is on another floor, switches to the floor-out move and
    clears ROOM_EF_05

    pEm   dog work
 */
static VOID Ck_Floor(ENEMY_WORK* pEm);

/*
    switches to move EM20_R1_DIED (Em20_Move_died) when ROOM_EF_06 is set

    pEm   dog work
 */
static VOID Ck_Died(ENEMY_WORK* pEm);

/*
    chooses the target and records it in Target_pl: the player, or an active
    sub player when L_spl's top two bits are 1, or are 2 with the sub player
    nearer than the player and its Life above 20

    pEm      dog work
    returns  the target
 */
static ENEMY_WORK* Get_target_pl(ENEMY_WORK* pEm);

#endif      // EM20_H
