/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\EM2B.H
 */
#ifndef EM2B_H
#define EM2B_H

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
#include "OBA.H"
#include "ESP.H"

#define EF(p) ((EM2B_FREE*)((CHAR*)(p)->Free + 4))    // this overlay's work area, starting 4 bytes into ENEMY_WORK.Free

#ifdef OVL_2E
#define Em12b       Em22b
#define Em12b_Pldm  Em22b_Pldm
#endif

#define Rot_vector ((CODE_PTR)Rot_vector) // no prototype: the direction is passed as an INT, not narrowed to SHORT
#define Cdir_ck ((INT (*)())Cdir_ck)    // no prototype: the project prototype returns UCHAR
#define Gacha_ch ((INT (*)())Gacha_ch)  // no prototype: the project prototype returns ULONG
#define Direction_ck ((SHORT (*)(SHORT, SHORT, SHORT, SHORT))Direction_ck)  // called with halfword args and result: the project prototype uses LONG

struct tagEM2B_FREE
{
    ULONG Rno_bak;          // last update's Routine_0..3 word; Mot_play_init compares it to force a motion restart
    USHORT Attribute;       // behavior bit flags, see EM2B_ATTR_* below
    SCHAR Breast_Rno; // chest-attack routine step
    SCHAR Dm_wep;     // weapon type that caused the current damage, from Routine_1
    CODE_PTR Dm_eff_func;   // damage-effect callback, called each update while non-null
    CODE_PTR At_eff_func;   // attack-effect callback, called while non-null; only ever cleared
    UCHAR Dm_eff_rtn;       // damage-effect routine step
    SCHAR At_eff_rtn; // only cleared at init
    SCHAR At_wait;    // attack-cooldown timer
    SCHAR Old_dir;    // previous-frame direction to the player
    SHORT Pold_x;           // previous arm/limb position used for pushback, x
    SHORT Pold_z;           // previous arm/limb position used for pushback, z
    SHORT Bak_x;            // backed-up position, x
    SHORT Bak_z;            // backed-up position, z
    USHORT Escape_cnt;      // frames since the last successful hit/escape
    UCHAR Fire_light_flg;    // while nonzero Em2b_fire_light_set is called each update
};

// tagEM2B_FREE.Attribute bits
#define EM2B_ATTR_DASH     0x01  // dash attack in progress; suppresses the normal hit-reaction/pain-animation roll while set
#define EM2B_ATTR_AIM_CK   0x02  // gates the aimed-shot interrupt check; set at spawn and never cleared, so the gate is always open
#define EM2B_ATTR_DEAD     0x04  // death sequence has begun; stops the chest/"breast" appendage idle animation
#define EM2B_ATTR_HOLD     0x08  // player has been fatally grabbed; switches to pulling the dying player in for the kill animation instead of applying more incremental damage

struct tagPARTS_FLY
{
    USHORT Parts_no;    // body-part index of the flying/detached part
    SHORT Dir_y;        // flight direction offset added to the enemy's Cdir_y
    SHORT Spd;          // horizontal flight speed
    SHORT Add;          // per-frame acceleration added to Spd
    SHORT Spd_y;        // vertical (fall/bounce) speed
    SHORT Timer;        // frames since launch, drives the gravity/bounce curve
    SHORT Cdirspd;      // part spin speed (Cdir_z)
    SHORT Cdiradd;      // per-frame acceleration added to Cdirspd (bounce direction)
    SHORT Cflg;         // which half-turn the spin is currently in
    SHORT Smoke_flg;    // smoke-trail effect enable flag
};


// functions of EM2B.C

/*
    overwrites light 2 of the current cut with the flame light above the
    enemy, brighter and longer-ranged on the frames when G.Cbuf_id is
    nonzero; called from Em12b while Fire_light_flg is set
 */
static VOID Em2b_fire_light_set(ENEMY_WORK* pEm);

/*
    the overlay's per-frame entry point: updates the steering point with
    Root_ck. unless G.Stop_flg bit 29 is set, it also counts down
    Damage_cnt, then sets or clears its bit 7 by whether G.Player.Type is
    0x11. a STAT_TAMA_PENDING request that passes Tama_ck_i is consumed,
    and starts the death routine if Type bit 0x4000 is clear, KEY_AIM_FIRE
    is held and the player's heading is within 300 of the enemy. then
    clears Sce_free3, runs Routine_0, the chest morph (until
    EM2B_ATTR_DEAD), flame light, sound, effect callbacks and collision,
    sets Sce_free2 once Life is below 20000, floors Life at 10000 and
    steps the At_wait and Escape_cnt timers
 */
VOID Em12b(ENEMY_WORK* pEm);

/*
    Routine_0 = 0: registers the player-damage entry, starts the opening
    routine, sets Life (the Em2b_life value is used in easy mode and the
    _easy one otherwise), the timers and hit box, and creates the flames and
    shadow
 */
static VOID Em2b_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Routine_0 = 1: runs the break and move handlers for Routine_1, then
    calls Mot_play_init so a changed routine restarts its motion, and saves
    the routine word
 */
static VOID Em2b_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    idle break: does nothing
 */
static VOID Em2b_taiki_br(ENEMY_WORK* pEm);

/*
    idle: while Routine_2 is 0, poses frame 10 of motion 5 every update
 */
static VOID Em2b_taiki(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    walk break: does nothing
 */
static VOID Em2b_walk_br(ENEMY_WORK* pEm);

/*
    walks (motion 1) toward the destination and picks the next routine by
    distance, direction, cooldown, the player's life and random rolls: a
    swipe, the double swipe or the dash; Em2a_where once the player's Life is
    negative. sets Sce_free3 while L_pl is above 2800
 */
static VOID Em2b_walk(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    swipe break: does nothing
 */
static VOID Em2a_att_t_br(ENEMY_WORK* pEm);

/*
    swipe (motion 2, part 10), 15 damage: at frame 20 goes on to the grab
    Em2a_att_t2 if it hit and the living player is still in reach, or if
    EM2B_ATTR_HOLD is set; with HOLD it also draws the hit player in
 */
static VOID Em2a_att_t(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    double swipe break: does nothing
 */
static VOID Em2a_att_w_br(ENEMY_WORK* pEm);

/*
    double swipe (motion 4, parts 10 and 16), 25 damage: a surviving player
    is pushed back; a kill sets EM2B_ATTR_HOLD and game over and switches to
    Em2a_critical. goes back to walking if a player with Life above 80 has
    L_pl above 2900 in frames 10..12, or at frame 30 when nothing has hit
 */
static VOID Em2a_att_w(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    dash break: does nothing
 */
static VOID Em2b_dash_br(ENEMY_WORK* pEm);

/*
    dash attack (motion 8): turns toward the player, skipping to frame 27 if
    the player leaves the 700 turn window before it; dust on parts 9..11, and
    a hit by part 10 in frames 27..33 pushes the player back for 30 damage.
    EM2B_ATTR_DASH is set from the start until that skip or the motion's end,
    when it returns to walking
 */
static VOID Em2b_dash(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    grab break: does nothing
 */
static VOID Em2a_att_t2_br(ENEMY_WORK* pEm);

/*
    grab (motion 9, 10 damage); with EM2B_ATTR_HOLD set it draws the player
    in, then starts player reaction 0 (Em2b_pl_die), tints parts 8..11 and
    plays motion 3 before going to Em2a_where
 */
static VOID Em2a_att_t2(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player-dead break: does nothing
 */
static VOID Em2a_where_br(ENEMY_WORK* pEm);

/*
    turns the enemy toward the direction from the player to itself, which
    faces it away from the player; plays motion 1 on the frames when
    G.Cbuf_id is nonzero
 */
static VOID Em2a_where(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    kill set-up break: does nothing
 */
static VOID Em2a_critical_br(ENEMY_WORK* pEm);

/*
    after a double-swipe kill, posing motion 2: for 7 updates draws the
    player to a point 2000 ahead and turns the two toward each other, then
    waits 15 more and starts Em2a_att_t
 */
static VOID Em2a_critical(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    opening break: does nothing
 */
static VOID Em2a_opening_br(ENEMY_WORK* pEm);

/*
    starting routine, stepped by Sce_free0: poses motion 10, turns the flame
    light on at 1, plays motion 10 up to frame 16, then the rest from 2, and
    switches to walking at 3; if the motion ends first it waits 6 updates and
    plays it in reverse
 */
static VOID Em2a_opening(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    for a new hit: clears Escape_cnt, starts the damage effect for weapon
    Dm_wep, and sets Damage_no. outside a dash, weapons 7..9, 11 and 14
    flinch 1 time in 3, weapons 2..4, 10, 12 and 15 never, and any other 1
    time in 4. a flinch is 2 with DAMAGE_FLG_HIT_FRONT, else 1; otherwise
    Damage_no is 0
 */
static VOID Em2b_damage_ck(ENEMY_WORK* pEm);

/*
    Routine_0 = 2: for a new hit (Routine_1 not 0xFF) saves the weapon type
    and calls Em2b_damage_ck; then runs the Damage_no reaction
 */
static VOID Em2b_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Damage_no 0, no reaction: restores the routine word from Tmp_routine and
    runs that move handler at once; switches to walking if the saved routine
    is not a move
 */
static VOID Em2b_dm_no(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Damage_no 1, flinch for a hit without DAMAGE_FLG_HIT_FRONT: plays motion
    6 or 7 at random while turning toward the player, then walks
 */
static VOID Em2b_dm_f(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Damage_no 2, flinch for a hit with DAMAGE_FLG_HIT_FRONT: plays motion 5,
    then walks
 */
static VOID Em2b_dm_b(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Routine_0 = 3: always runs Em2b_dead
 */
static VOID Em2b_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    death scene: parks the enemy and player at fixed spots and forces the
    aim keys. waits for Sce_free1 2 and then 3, cuts the camera while the
    player is moved to 10000, 5000 and 3000 ahead of the enemy with hit
    effects, then blows the enemy apart. when the XA voice ends it sets the
    death flag and restores the player; when Sce_free1 is 4 it restores the
    enemy position and camera and moves the scattered parts there
 */
static VOID Em2b_dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player-damage entry point, called with the player's work as pEm: runs
    the Em2b_pldm_tbl handler selected by the player's Routine_1
 */
VOID Em12b_Pldm(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player reaction 0, the death started by Em2a_att_t2: plays the Kan/Seq
    motion up to frame 108 with effects at the root part and has no exit
 */
static VOID Em2b_pl_die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player reaction 1, chosen by Pl_dm_set_push when the two headings differ
    by more than 90 degrees: knocks the player along the enemy's heading,
    with a separate wall-hit branch, then plays the get-up motions and
    returns control
 */
static VOID Em2b_pl_dm_f(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player reaction 2, chosen by Pl_dm_set_push when the headings are within
    90 degrees: slides the player along the enemy's heading, plays the
    recovery motions and returns control
 */
static VOID Em2b_pl_dm_b(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty and not in Em2b_routine_0
 */
static VOID Em2b_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// functions of EM2B_SUB.C

/*
    detaches the 15 Parts_fly parts for the death blast: reseeds G.Random
    with 0x2DE4, randomises each one's direction, speeds and spin, and resets
    its timer
 */
static VOID Em2b_parts_fly_init(ENEMY_WORK* pEm);

/*
    moves the flying parts one frame: gravity, a damped bounce at height 0,
    spin that settles at angle 0x400 or 0xC00, and horizontal travel
 */
static VOID Em2b_parts_fly_move(ENEMY_WORK* pEm);

/*
    spawns one smoke effect on each flying part with Smoke_flg set
 */
static VOID Em2b_parts_smoke(ENEMY_WORK* pEm);

/*
    shifts the flying parts from the death-scene spot to (x, z), hides those
    Sca_ck_hit reports a hit for, and sets every part's colour to dark grey
 */
static VOID Em2b_parts_fly_end(ENEMY_WORK* pEm, SHORT x, SHORT z);

/*
    swipe hit test with Move_cnt in Start..End, once until Timer0 is cleared:
    L_pl must be below half of (the enemy's distances to part Parts_no now
    and at the saved Pold_x/z, plus 500 + At_w), and the player's direction
    must lie in the arc swept between them, widened by At_dis angle units on
    each side. a hit spawns an effect, sets Timer0 and returns 1. saves the
    part's x/z on every call; does not check the player's life
 */
static ULONG Em2b_att_ck2(ENEMY_WORK* pEm, ULONG Parts_no, USHORT Start, USHORT End, ULONG At_dis, ULONG At_w);

/*
    returns the direction to the player relative to the enemy's facing, in
    -0x7FF..0x800
 */
static LONG Get_dir_pl(ENEMY_WORK* pEm);

/*
    queues a white flat triangle through the three projected points; no
    caller in this overlay
 */
static VOID Set_tri(SVECTOR* pP1, SVECTOR* pP2, SVECTOR* pP3);

/*
    moves the enemy in x/z so that the foot of leg Foot_no (end of the part
    chain 1..3 or 18..20) stays at its Workm position
 */
static VOID Foot_set(ENEMY_WORK* pEm, ULONG Foot_no);

/*
    takes Att off the player's life with Pl_life_down; on a death sets the
    player's routine word to 3; sets no return value
 */
static ULONG Em2b_add_dm(ULONG Att);

/*
    cycles the morph weight of part 5 (the chest) between 0 and 0x1000 with
    eased 10-step ramps and applies it
 */
static VOID Breast_move(ENEMY_WORK* pEm);

/*
    returns 1 on one random call in each run of N calls, else 0. *pBuf
    counts the calls left and *pBuf2 holds the shifting bit
 */
static ULONG S_rnd(UCHAR N, ULONG* pBuf, ULONG* pBuf2);

/*
    spawns an effect in world space at part Parts_no, offset by pSvec rotated
    by the part's matrix
 */
static VOID Set_esp_w(ENEMY_WORK* pEm, ULONG Id, ULONG Type, ULONG Zoom, ULONG Cdir_y, ULONG Parts_no, SVECTOR* pSvec);

/*
    spawns an effect on part Parts_no's matrix with offset pSvec
 */
static VOID Set_esp_s(ENEMY_WORK* pEm, ULONG Id, ULONG Type, ULONG Zoom, ULONG Cdir_y, ULONG Parts_no, SVECTOR* pSvec);

/*
    spawns No effects at random Blood_tbl entries. Atr bit 1 limits them to
    one 18-entry half chosen by relative facing; bit 0 further limits them to
    a 6-entry block chosen by Damage_no % 3; bit 2 attaches them to the part
    matrix instead of placing them in world space
 */
static VOID Dm_eff_blood(ENEMY_WORK* pEm, ULONG No, ULONG Id, ULONG Type, ULONG Zoom, ULONG Atr);

/*
    blood effect for weapons 15 and 18: spawns once, then as Dm_eff_func
    spawns again at steps 4, 7 and 10 if KEY_AIM_FIRE is held, using the
    Damage_no saved at the start
 */
static VOID Dm_eff_0f(ENEMY_WORK* pEm);

/*
    puts the player into routine 2, with Routine_1 0 or 1 from Cdir_ck's
    facing test, and records pEm as its enemy
 */
static VOID Pl_dm_set(ENEMY_WORK* pEm);

/*
    puts the player into routine 5 with pEm as its enemy and pEm's sub1
    motion tables: Routine_1 2 and a turn toward pEm's heading when the two
    headings are within 90 degrees, else Routine_1 1 and a turn to the
    opposite heading (each turn one 0x200 step). Old_x, Old_z and Parts_no
    are not used; sets no return value
 */
static LONG Pl_dm_set_push(ENEMY_WORK* pEm, SHORT Old_x, SHORT Old_z, ULONG Parts_no);

/*
    spark effect: the first call installs itself as Dm_eff_func; each later
    call consumes one chain of Spark_tbl entries (one entry each in this
    table), spawning those without Next_flg bit 1, and uninstalls itself
    after the 21st such call
 */
static VOID Dm_eff_spark(ENEMY_WORK* pEm);

/*
    spawns the 14 Flame_tbl effects on their parts, with Id2 0x90..0x9D so
    Em2b_dead can kill them
 */
static VOID Set_flame(ENEMY_WORK* pEm);

/*
    turns part Parts_no into an exploding piece: sets Be_flg bits 0x4A,
    initialises its Parts_bomb fields, selects Bomb_tbl row 1 from frame 0
    and darkens its colour
 */
static VOID Em_explosion_set(ENEMY_WORK* pEm, ULONG Parts_no);

/*
    multiplies row 0 of Bomb_tbl by 6; no caller in this overlay
 */
static VOID Bomb_tbl_set(VOID);

/*
    divides row 0 of Bomb_tbl by 6; no caller in this overlay
 */
static VOID Bomb_tbl_reset(VOID);

/*
    sets the RGB of part Num's Poly_rgb, keeping the top byte
 */
static VOID Color_chg(ENEMY_WORK* pEm, ULONG Num, ULONG r, ULONG g, ULONG b);

/*
    places the player Dis ahead of the enemy, heading 50 angle units short of
    straight toward it
 */
static VOID Pl_launcher_set(ENEMY_WORK* pEm, ULONG Dis);

/*
    adds pEm's Spd vector, rotated by yaw Dir, to its x/z position (used here
    on the player)
 */
static VOID Add_spdXZ(ENEMY_WORK* pEm, LONG Dir);

#endif // EM2B_H
