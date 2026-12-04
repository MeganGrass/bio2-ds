/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\EM29.H
 */
#ifndef EM29_H
#define EM29_H

#include "DEF\TYPES.H"
#include "MAIN.H"
#include "EM_SUB.H"
#include "SND.H"

/*
    this overlay calls Rnd() as a plain int-returning function, with no andi
    after the jal, while EM_SUB.H declares it UCHAR; calling it through a
    LONG-returning type reproduces the call without narrowing the result.
 */
#define Rnd() (((LONG (*)(VOID))Rnd)())

#ifdef OVL_2C
#define EM_MAIN Em229
#define EM_PLDM Em229_Pldm
#else
#define EM_MAIN Em129
#define EM_PLDM Em129_Pldm
#endif

struct tagEM29_FREE
{
    SHORT R;               // orbit angle around the perch point
    SHORT Spd_r;           // orbit angular speed
    SHORT Dest_dir;        // destination flight direction
    USHORT Attribute;      // behavior bit flags, see EM29_ATTR_* below
    SHORT Dest_x;          // hold-target destination position, x
    SHORT Dest_y;          // hold-target destination position, y
    SHORT Dest_z;          // hold-target destination position, z
    UCHAR Target_no;       // index into Hold_tbl for the current hold point
    UCHAR Foot_die_flg;    // "killed by foot" death flag
    UCHAR Spark_timer;     // spark-effect frame timer
};

// EM29_FREE.Attribute bits (EM29.C)
#define EM29_ATTR_GRAB_ACTIVE  0x0001  // Em29_fly: approaching/holding a grab target; cleared on abort (in Em29_fly) or on landing from a dropped grab (Em29_fall)
#define EM29_ATTR_GRAB_HIT     0x0002  // Em29_fly: set on getting within 200 of the hold point; homing is skipped while set, and the outer radius check aborts and clears it
#define EM29_ATTR_FOOT_KILLED  0x0004  // EM_MAIN: killed by the player's foot stomp; Em29_die_ck selects the alternate death reaction
#define EM29_ATTR_FLYING       0x0008  // Em29_taiki/run/fly: set while idling/running/flying freely; gates the EM_MAIN position clamp and foot-stomp check; cleared once a grab lands

struct tagHOLD_TBL
{
    USHORT Parts_no;    // player body-part index this hold point attaches to
    SHORT Pos_x;         // hold local position offset, x
    SHORT Pos_y;         // hold local position offset, y
    SHORT Pos_z;         // hold local position offset, z
    SHORT Dir_x;         // hold local rotation, x
    SHORT Dir_y;         // hold local rotation, y
    SHORT Dir_z;         // hold local rotation, z
};


/*
    per-frame roach update. even while stopped: while any roach holds, the one
    in G.pEnemy[2] drives the vibration, and a holding roach is pinned to its
    hold point. unless G.Stop_flg bit 29 is set, it then counts down
    Damage_cnt and runs the routine and motion sound. while EM29_ATTR_FLYING
    is set (idle, run and fly set it; a landed grab clears it) it clamps x to
    -27000..-7300 and the roach can die underfoot (player within 550 with
    Routine_1 1-4, roach y greater than the player's y - 32). after the
    killing hold, a roach without GRAB_ACTIVE is forced into the fly state,
    dead ones included. finally runs the delayed spark effect and places the
    attack box
 */
VOID EM_MAIN(ENEMY_WORK* pEm);

/*
    sets up a roach with Life 10: registers the player-damage handler, resets
    the shared hold variables, hides parts 2 and 3, places it on the orbit
    circle with a random facing, and sets up its attack box and shadow
 */
static VOID Em29_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs the Routine_1 branch check, then the move handler
 */
static VOID Em29_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty
 */
static VOID Em29_taiki_br(ENEMY_WORK* pEm);

/*
    idle: plays motion 1; when it ends, either switches to run or moves to
    Routine_2 1. while motion 0 has not ended, that state lasts one call: it
    switches to run or goes back to motion 1
 */
static VOID Em29_taiki(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty
 */
static VOID Em29_run_br(ENEMY_WORK* pEm);

/*
    crawls around the circle: at random returns to idle (or, from above
    y -1800, sometimes takes off), else picks a heading near its facing,
    accelerates to speed 140 and turns toward it, moving along x and around
    the circle; once on the heading it chooses again
 */
static VOID Em29_run(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty
 */
static VOID Em29_fly_br(ENEMY_WORK* pEm);

/*
    takes off and flies at a hold point on the player, kept within 1800 of the
    circle's axis. within 200 of the point (XZ distance and height) it joins
    the holders; if the player's Damage_cnt is 0 it also puts the player into
    the grabbed routine, or kills the player instead once Hold_time has
    reached 226. it returns to idle when it is outside that radius after 90
    frames or with GRAB_HIT still set
 */
static VOID Em29_fly(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty
 */
static VOID Em29_hold_br(ENEMY_WORK* pEm);

/*
    clings to a player part for 90-105 frames (8 counted per frame with a new
    pad press), then falls unless Critical_flg is set; the last one off returns
    the player to routine 1. advances Hold_time while 3 or more hold
 */
static VOID Em29_hold(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty
 */
static VOID Em29_fall_br(ENEMY_WORK* pEm);

/*
    detaches at the hold point, moves away from the player while falling, and
    on reaching the ground frees its hold slot, returns to the circle and idles
 */
static VOID Em29_fall(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    sets Damage_no to 1 if the roach was killed underfoot, else 0
 */
static VOID Em29_die_ck(ENEMY_WORK* pEm);

/*
    on the first call spawns the hit effect for the number in Routine_1, sets
    Routine_1 to 0xFF and picks Damage_no; every call runs that death handler
 */
static VOID Em29_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty
 */
static VOID Em29_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty
 */
static VOID Em29_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    normal death: falls until it reaches the ground (ground heights of -7200
    or less are ignored), shows parts 2 and 3, plays motion 4 and is
    re-projected onto the circle each frame until its z stops changing
 */
static VOID Em29_die0(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    underfoot death: plays sound 2, shows parts 2 and 3, spawns an effect at
    the roach and holds the first frame of motion 4
 */
static VOID Em29_die1(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player-side handler while grabbed (pEm is the player work): Em29_Pl0f when
    G.Player.Id is 15, else Em29_Pl00
 */
VOID EM_PLDM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    plays player motion 0 with a sound, then motion 1 repeatedly
 */
static VOID Em29_Pl00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    plays motion 15 from the room motion tables with a sound
 */
static VOID Em29_Pl0f(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    projects the roach onto the radius-1800 circle centred at y -1800,
    z -25200 (setting the orbit angle R from its current y/z) and rotates its
    super matrix to match
 */
static VOID Em29_Dir_set(ENEMY_WORK* pEm);

/*
    claims a free hold slot (0-31) in Hold_info: up to 32 random tries, then
    the first free one. the second path ORs the slot number, not its bit, into
    Hold_info. returns no value if every slot is in use
 */
static ULONG Em29_sel_hold(VOID);

/*
    spawns the hit effect for weapon number Wep_no: none for 1, 12 or numbers
    outside 1-19, and 14 only starts Spark_timer. returns no value
 */
static ULONG Dm_eff(ENEMY_WORK* pEm, ULONG Wep_no);

/*
    spawns effect Id << 24 | Type << 16 | Z on part 0 with a random yaw.
    returns no value
 */
static ULONG Dm_eff_disp(ENEMY_WORK* pEm, ULONG Id, ULONG Type, ULONG Z);

/*
    sets Be_flg bits 0x4A and the Free[] parameters on a part, which includes
    the part-explosion bit 0x08. not called; returns no value
 */
static ULONG Dm_eff_explosion(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

#endif // EM29_H
