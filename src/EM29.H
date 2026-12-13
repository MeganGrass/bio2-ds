/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\EM29.H
 */

#ifndef EM29_H
#define EM29_H

#include "TYPES.H"

#include "EM_SUB.H"
#include "JOINT.H"

// overlay entry names: EM2900 (OVL_2C) and EM2901
#ifdef OVL_2C
#define EM_MAIN Em229
#define EM_PLDM Em229_Pldm
#else
#define EM_MAIN Em129
#define EM_PLDM Em129_Pldm
#endif

#define EM29_ATTR_GRAB_ACTIVE  0x0001   // EM29_FREE.Attribute: Em29_fly: heading for or holding a grab target; cleared on abort and on landing in Em29_fall
#define EM29_ATTR_GRAB_HIT     0x0002   // Em29_fly: within 200 of the hold point; skips homing; the radius abort clears it
#define EM29_ATTR_FOOT_KILLED  0x0004   // EM_MAIN: killed by the player's foot; Em29_die_ck picks the underfoot death
#define EM29_ATTR_FLYING       0x0008   // set while idle, running or flying, cleared by a grab; gates the EM_MAIN x clamp and foot check

#define EM29_R1_IDLE      0    // Routine_1 of EM_R0_MOVE: idle (Em29_taiki)
#define EM29_R1_RUN       1    // crawls around the circle (Em29_run)
#define EM29_R1_FLY       2    // flies at the player (Em29_fly)
#define EM29_R1_HOLD      3    // clings to the player (Em29_hold)
#define EM29_R1_FALL      4    // falls off (Em29_fall)
#define EM29_DIE_LATCHED  255  // Routine_1 after Em29_Die has spawned the hit effect

#define EM29_IDLE_MOT1    0  // Routine_2 of Em29_taiki: motion 1
#define EM29_IDLE_MOT0    1  // motion 0
#define EM29_RUN_CHOOSE   1  // Routine_2 of Em29_run: picks the next action
#define EM29_RUN_LOOP     2  // runs to the heading
#define EM29_FLY_TAKEOFF  1  // Routine_2 of Em29_fly: takes off
#define EM29_FLY_CHASE    2  // flies at the hold point
#define EM29_HOLD_CLING   1  // Routine_2 of Em29_hold: clinging
#define EM29_FALL_DROP    1  // Routine_2 of Em29_fall: dropping

#define EM29_DIE_FALL    1  // Routine_2 of Em29_die0: falling
#define EM29_DIE_LAND    2  // landed, motion 4
#define EM29_DIE_SETTLE  3  // settles onto the circle
#define EM29_DIE_DONE    4  // finished
#define EM29_CRUSH_HOLD  1  // Routine_2 of Em29_die1: holds the frame
#define EM29_PL00_MOT0   1  // Routine_2 of Em29_Pl00: motion 0
#define EM29_PL00_MOT1   2  // motion 1
#define EM29_PL0F_PLAY   1  // Routine_2 of Em29_Pl0f: motion 15

typedef struct EM29_FREE
{
    SHORT R;               // orbit angle around the circle centre (y -1800, z -25200)
    SHORT Spd_r;           // orbit angular speed
    SHORT Dest_dir;        // heading Em29_run turns toward
    USHORT Attribute;      // EM29_ATTR_*
    SHORT Dest_x;          // hold point in world space, x
    SHORT Dest_y;          // hold point in world space, y
    SHORT Dest_z;          // hold point in world space, z
    UCHAR Target_no;       // current hold point, index into Hold_tbl
    UCHAR Foot_die_flg;    // 1 once the player's foot has killed it
    UCHAR Spark_timer;     // frames until the spark effect; it spawns at 1
} EM29_FREE;

typedef struct HOLD_TBL
{
    USHORT Parts_no;    // player part the hold point attaches to
    SHORT Pos_x;        // position in the part's space, x
    SHORT Pos_y;        // position in the part's space, y
    SHORT Pos_z;        // position in the part's space, z
    SHORT Dir_x;        // rotation, x
    SHORT Dir_y;        // rotation, y
    SHORT Dir_z;        // rotation, z
} HOLD_TBL;

/*
    per-frame roach update. while any roach holds, the one in G.pEnemy[2] drives the
    vibration and a holding roach is pinned to its hold point, even while stopped.
    unless STOP_EM is set it also counts down Damage_cnt, runs the routine and
    motion sound, and while EM29_ATTR_FLYING is set clamps x to -27000..-7300 and
    kills the roach underfoot (player within 550 with Routine_1 EM29_R1_RUN to
    EM29_R1_FALL, roach Pos_y over the player's Pos_y - 32). once a hold has killed
    the player (Critical_flg), a roach without GRAB_ACTIVE is forced to fly. finally
    runs the spark effect and places the attack box

    pEm    enemy work
 */
VOID EM_MAIN(ENEMY_WORK* pEm);

/*
    first-frame setup: Life 10, registers the player-damage handler, resets
    the shared hold variables, hides parts 2 and 3, places the roach on the
    orbit circle with a random facing, sets up its attack box and shadow

    pEm    enemy work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em29_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs the Routine_1 branch check, then the movement handler

    pEm    enemy work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em29_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty

    pEm    enemy work
 */
static VOID Em29_taiki_br(ENEMY_WORK* pEm);

/*
    idle: plays motion 1; when it ends, switches to run or plays motion 0
    (EM29_IDLE_MOT0). each call of motion 0 that does not end it switches to run
    or returns to motion 1; when it ends, motion 1 resumes

    pEm    enemy work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em29_taiki(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty

    pEm    enemy work
 */
static VOID Em29_run_br(ENEMY_WORK* pEm);

/*
    crawls around the circle: at random returns to idle (or, from above
    y -1800, sometimes takes off), else picks a heading near its facing,
    accelerates to speed 140 and turns toward it, moving along x and around
    the circle; once on the heading it chooses again

    pEm    enemy work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em29_run(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty

    pEm    enemy work
 */
static VOID Em29_fly_br(ENEMY_WORK* pEm);

/*
    takes off and flies at a hold point on the player, kept within 1800 of the
    circle centre. within 200 of the point (XZ distance and height) it joins
    the holders; if the player's Damage_cnt is 0 it also puts the player into
    the grabbed routine, or kills the player instead once Hold_time has
    reached 226. it returns to idle when it is outside that radius after 90
    frames or with GRAB_HIT still set

    pEm    enemy work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em29_fly(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty

    pEm    enemy work
 */
static VOID Em29_hold_br(ENEMY_WORK* pEm);

/*
    clings to a player part for 90-105 frames (8 counted per frame with a new
    pad press), then falls unless Critical_flg is set; the last one off
    returns the player to standing. advances Hold_time while 3 or more hold

    pEm    enemy work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em29_hold(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty

    pEm    enemy work
 */
static VOID Em29_fall_br(ENEMY_WORK* pEm);

/*
    detaches at the hold point, moves away from the player while falling, and
    on reaching the ground frees its hold slot, returns to the circle and idles

    pEm    enemy work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em29_fall(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    sets Damage_no to 1 if the roach was killed underfoot, else 0

    pEm    enemy work
 */
static VOID Em29_die_ck(ENEMY_WORK* pEm);

/*
    on the first call spawns the hit effect for the number in Routine_1, sets
    Routine_1 to EM29_DIE_LATCHED and picks Damage_no; every call runs that death
    handler

    pEm    enemy work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em29_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty

    pEm    enemy work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em29_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty

    pEm    enemy work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em29_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    normal death: falls until it reaches the ground (ground heights of -7200
    or less are ignored), shows parts 2 and 3, plays motion 4 and is
    re-projected onto the circle each frame until its z stops changing

    pEm    enemy work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em29_die0(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    underfoot death: plays sound 2, shows parts 2 and 3, spawns an effect at
    the roach and holds the first frame of motion 4

    pEm    enemy work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em29_die1(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player-side handler while grabbed: Em29_Pl0f when G.Player.Id is 15, else
    Em29_Pl00

    pEm    player work
    Kan    joint table
    Seq    sequence table
 */
VOID EM_PLDM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    plays player motion 0 with a sound, then motion 1 repeatedly

    pEm    player work
    Kan    joint table
    Seq    sequence table
 */
static VOID Em29_Pl00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    plays motion 15 from the room motion tables with a sound

    pEm    player work
    Kan    unused
    Seq    unused
 */
static VOID Em29_Pl0f(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    projects the roach onto the radius-1800 circle centred at y -1800,
    z -25200 (setting the orbit angle R from its current y/z) and rotates its
    super matrix to match

    pEm    enemy work
 */
static VOID Em29_Dir_set(ENEMY_WORK* pEm);

/*
    claims a free hold slot in Hold_info: up to 32 random tries, then the
    first free one. the second path ORs the slot number, not its bit, into
    Hold_info

    returns   slot number 0-31; no value if every slot is in use
 */
static ULONG Em29_sel_hold(VOID);

/*
    spawns the hit effect for weapon number Wep_no: none for 1, 12 or numbers
    outside 1-19, and 14 only starts Spark_timer

    pEm       enemy work
    Wep_no    weapon number
    returns   no value
 */
static ULONG Dm_eff(ENEMY_WORK* pEm, ULONG Wep_no);

/*
    spawns an effect on part 0 with a random yaw

    pEm       enemy work
    Id        effect id
    Type      effect type byte (ESP_TYPE)
    Z         effect magnification
    returns   no value
 */
static ULONG Dm_eff_disp(ENEMY_WORK* pEm, ULONG Id, ULONG Type, ULONG Z);

/*
    sets PARTS_BE_BIT1, PARTS_BE_BOMB and PARTS_BE_KEEP_WORKM in a part's Be_flg
    and fills its PartsBomb values to start its explosion motion; not called

    pEm       enemy work
    pP_ptr    part to explode
    returns   no value
 */
static ULONG Dm_eff_explosion(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

#endif      // EM29_H
