/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\EM2A.H
 */
#ifndef EM2A_H
#define EM2A_H

#include "DEF\TYPES.H"

struct tagEM2A_FREE
{
    ULONG Rno_bak;          // last update's Routine_0..3 word; Mot_play_init compares it to force a motion restart
    SHORT Pold_x;           // previous-frame position used for pushback, x
    SHORT Pold_z;           // previous-frame position used for pushback, z
    CODE_PTR Dm_eff_func;   // damage-effect callback, called each update while non-null
    USHORT Attribute;       // behavior bit flags, see EM2A_ATTR_* below
    USHORT Old_dis;         // distance moved since the last frame
    UCHAR Dm_eff_rtn;       // damage-effect routine step
    UCHAR Dm_wep;           // weapon type that caused the current damage, from Routine_1
    UCHAR LRpunch_wait;     // left/right punch attack cooldown
    UCHAR Cfpunch_wait;     // charge/front punch attack cooldown
    UCHAR Att_w_wait;        // frames before Em2a_att_w may be entered again
    UCHAR Att_c_wait;        // frames before Em2a_att_c may be entered again
    UCHAR Damage_no;        // no access found; the overlay uses ENEMY_WORK.Damage_no
    UCHAR Damage_old;       // saves ENEMY_WORK.Damage_no across a damage-effect step
    DM_ESP2* pEsp2;         // current entry in Spark_tbl for Dm_eff_spark
    ULONG Buf0;             // S_rnd seed state, word 0
    ULONG Buf1;             // S_rnd seed state, word 1
};

#ifdef LOCALE_JA_JP
#define EM2A_MV_NUM  18    // entries in Em2a_mv_br and Em2a_mv
#else
#define EM2A_MV_NUM  19    // entries in Em2a_mv_br and Em2a_mv
#endif

#define EF(p) ((EM2A_FREE*)((UCHAR*)(p)->Free + 4))    // this overlay's work area, starting 4 bytes into ENEMY_WORK.Free

#ifdef OVL_2D
#define Em12a          Em22a
#define Em12a_Pldamage Em22a_Pldamage
#endif

// EM2A_FREE.Attribute bits (EM2A.C). Only these two are tested on their own; the others are written
// by the 0x06/0x4B/0x1A type composites in Em2a_Init, or (bit 0x20, Em2a_brain) never tested
#define EM2A_ATTR_VARIANT2      0x0040  // Em2a_Init: tags a case-2 (Type&0x300==0x200) enemy; Em2a_brain then clears bit 0x20 instead of setting it half the time when queuing the close-range punch
#define EM2A_ATTR_SND_SUPPRESS  0x0080  // Em12a: when set, skips the per-frame Em_seq_sound call; no setter found

// ---- functions of EM2A.C ----

/*
    the overlay's per-frame entry point: updates the steering point with
    Root_ck; unless STOP_ENEMY_MOVE is set, also counts down Damage_cnt,
    dispatches Routine_0, counts down the attack timers, runs the pending
    damage effect, plays sequence sounds (unless EM2A_ATTR_SND_SUPPRESS),
    does the collision checks and stores in Old_dis the distance from
    Old_x/Old_z
 */
VOID Em12a(ENEMY_WORK* pEm);

/*
    post-motion callback (pTafter_func): blends the joint meshes and queues
    them for drawing with Ty_Jh_move
 */
static VOID Em2a_after(ENEMY_WORK* pEm);

/*
    Routine_0 = 0: sets up the enemy. swaps the main and sub0 motion tables
    unless Type & 0xF is 7, registers the player-damage entry, picks the
    starting routine and Life (by Type bits 0x300, overridden in some
    rooms), clears the timers and sets up neck tracking, the joint meshes,
    the hit box and the shadow
 */
static VOID Em2a_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Routine_0 = 1: runs the break and move handlers for Routine_1, then
    calls Mot_play_init so a changed routine restarts its motion, and saves
    the routine word
 */
static VOID Em2a_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    picks an attack from the distance, direction, cooldowns and the player's
    life and damage state, and may turn toward the destination. does nothing
    while the player's Life is negative or its Routine_0/Routine_1 are 5/1
 */
static VOID Em2a_brain(ENEMY_WORK* pEm);

/*
    idle break: does nothing
 */
static VOID Em2a_taiki_br(ENEMY_WORK* pEm);

/*
    idle: does nothing
 */
static VOID Em2a_taiki(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    walk break: does nothing
 */
static VOID Em2a_walk_br(ENEMY_WORK* pEm);

/*
    walks (motion 1) toward the destination, turning off a wall it stays
    against; runs Em2a_brain and switches to Em2a_walkf when the player is
    farther than a limit set by Type bits 0x300, or to Em2a_where when the
    player's Life is negative (LOCALE_JA_JP has no Life test and no
    Em2a_where)
 */
static VOID Em2a_walk(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    walk-fast break: does nothing
 */
static VOID Em2a_walkf_br(ENEMY_WORK* pEm);

/*
    runs (motion 8) toward the destination with the same wall escape; runs
    Em2a_brain and switches back to Em2a_walk when a living player is within
    0xED8
 */
static VOID Em2a_walkf(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    close-attack break: does nothing
 */
static VOID Em2a_att_c_br(ENEMY_WORK* pEm);

/*
    close attack (motion 2): gives up if the player gets out of reach during
    the first 0x33 frames; a hit by part 12 damages the player by 50, and if
    that kills, sets game over, starts Em2a_pl_dm_c on the player and
    switches to Em2a_cri
 */
static VOID Em2a_att_c(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    right-arm swipe break: does nothing
 */
static VOID Em2a_att2_r_br(ENEMY_WORK* pEm);

/*
    right-arm swipe (motion 6, part 12): a hit damages the player by 20;
    starts LRpunch_wait when the motion ends
 */
static VOID Em2a_att2_r(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    left-arm swipe break: does nothing
 */
static VOID Em2a_att2_l_br(ENEMY_WORK* pEm);

/*
    left-arm swipe (motion 7, part 15): a hit damages the player by 20;
    starts LRpunch_wait when the motion ends
 */
static VOID Em2a_att2_l(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    wide-attack break: does nothing
 */
static VOID Em2a_att_w_br(ENEMY_WORK* pEm);

/*
    wide attack (motion 12, part 12): a hit puts the player in damage
    routine 2 with two effects and 40 damage; starts Att_w_wait when the
    motion ends
 */
static VOID Em2a_att_w(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    throw-attack break: does nothing
 */
static VOID Em2a_att_t_br(ENEMY_WORK* pEm);

/*
    throw attack (motion 15, part 15): a hit turns the player toward the
    enemy, sets its damage routine and deals 10. Routine_2 = 2 holds a
    second hit at frame 0x16, but nothing in this function advances to it
 */
static VOID Em2a_att_t(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    long-range attack break: does nothing
 */
static VOID Em2a_att_cf_br(ENEMY_WORK* pEm);

/*
    long-range attack (motion 3, part 12): starts Cfpunch_wait, turns toward
    the player and deals 30 damage on a hit
 */
static VOID Em2a_att_cf(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    scripted-scene 117 break: does nothing
 */
static VOID Em2a_117_br(ENEMY_WORK* pEm);

/*
    scripted scene 117: when Sce_free0 is set, locks the camera, places the
    enemy and plays motion 14; at frame 0x33 holds the frame for 10 updates
    while moving 1000 up each one, setting Sce_free1 after the last, then
    moves the enemy to a second position and clears EM_TYPE_SCE_FLG.
    switches to walking when the motion ends
 */
static VOID Em2a_117(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    scripted-scene 30a break: does nothing
 */
static VOID Em2a_30a_br(ENEMY_WORK* pEm);

/*
    scripted scene 30a, stepped by bits of Sce_free0: motion 1, then room
    motion 0, then motion 1 from then on
 */
static VOID Em2a_30a(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    scripted-scene 602 break: does nothing
 */
static VOID Em2a_602_br(ENEMY_WORK* pEm);

/*
    scripted scene 602: when Sce_free0 is set, drops the enemy from
    Pos_y -4000 to 0 holding a frame of motion 14, finishes the motion and
    switches to walking once Sce_free1 is set
 */
static VOID Em2a_602(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    scripted-scene 507 break: does nothing
 */
static VOID Em2a_507_br(ENEMY_WORK* pEm);

/*
    scripted scene 507, stepped by bits of Sce_free0: motion 1, then motion
    12 held near its start and then played out, then walking when bit 3 is
    set; bit 3 at the start skips straight to that last step
 */
static VOID Em2a_507(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    scripted-scene 604l break: does nothing
 */
static VOID Em2a_604l_br(ENEMY_WORK* pEm);

/*
    scripted scene 604l, stepped by Sce_free0 values 1..8: drops the enemy
    from above, then chains overlay and room motions with two half turns
 */
static VOID Em2a_604l(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    scripted-scene 604c break: does nothing
 */
static VOID Em2a_604c_br(ENEMY_WORK* pEm);

/*
    scripted scene 604c, stepped by Sce_free0 values: chains overlay and
    room motions, with a half turn and later a quarter turn
 */
static VOID Em2a_604c(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    scripted-scene 20d break: does nothing
 */
static VOID Em2a_20d_br(ENEMY_WORK* pEm);

/*
    scripted scene 20d: when Sce_free0 is 1, plays motion 16 from frame
    0x1A, then clears EM_TYPE_SCE_FLG and switches to walking
 */
static VOID Em2a_20d(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    kill-sequence break: does nothing
 */
static VOID Em2a_cri_br(ENEMY_WORK* pEm);

/*
    kill sequence started by Em2a_att_c on a lethal hit: draws the player to
    a point in front of the enemy and plays motions 2, 12 (with the strike
    effect, sounds and vibration) and 13
 */
static VOID Em2a_cri(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    scripted-scene 612 break: does nothing
 */
static VOID Em2a_612_br(ENEMY_WORK* pEm);

/*
    scripted scene 612: sets Attribute bit 0x80 and poses motion 0; once
    Sce_free0 is set plays it until Sce_free0 is 2, then stops
 */
static VOID Em2a_612(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

#ifndef LOCALE_JA_JP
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
#endif

/*
    player reaction 2, the death started by Em2a_att_c: turns the player
    toward or away from the enemy by their relative facing and plays a
    sequence of motions with death sounds, with no exit
 */
static VOID Em2a_pl_dm_c(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    sets Damage_no for a new hit: 3 (knockdown) when Life is below 20000;
    otherwise 4 (no reaction) three calls in four, else 1 if Damage_flg has
    DAMAGE_FLG_HIT_FRONT and 0 if not
 */
static VOID Em2a_damage_ck(ENEMY_WORK* pEm);

/*
    Routine_0 = 2: for a new hit (Routine_1 not 0xFF) saves the weapon type,
    starts its damage effect and picks Damage_no; then runs the Damage_no
    reaction
 */
static VOID Em2a_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Damage_no 0, hit without DAMAGE_FLG_HIT_FRONT: plays motion 4 or 5 at
    random while turning toward the player, then walks
 */
static VOID Em2a_dm_f(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Damage_no 1, hit with DAMAGE_FLG_HIT_FRONT: plays motion 9, then walks
 */
static VOID Em2a_dm_b(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Damage_no 3, death: sets the dead flag and plays motion 10; when
    Sce_free0 is set poses the first frame of motion 11, and when it is set
    again plays that motion and stays down
 */
static VOID Em2a_dm_down(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Damage_no 4, no reaction: restores the routine word from Tmp_routine and
    runs that move handler at once; switches to walking if the saved routine
    is not a move
 */
static VOID Em2a_dm_no(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    sets Damage_no to 0 on entering the death routine
 */
static VOID Em2a_die_ck(ENEMY_WORK* pEm);

/*
    Routine_0 = 3: runs Em2a_die_ck once, then calls through
    Em2a_die[Damage_no]; that table has no entries
 */
static VOID Em2a_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player-damage entry point, called with the player's work as pEm: runs
    the Em2a_pldm_tbl handler selected by the player's Routine_1
 */
VOID Em12a_Pldamage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player reaction 0, chosen by Pl_dm_set for a hit point not behind the
    way the player faces: slides backward on the enemy's sub1 motions 2 and
    3, then returns control
 */
static VOID Em2a_pl_dm(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player reaction 1, chosen by Pl_dm_set when the player faces away from
    the hit point: slides forward on sub1 motions 4, 1 and 6 (the last with
    the player's own tables), then returns control
 */
static VOID Em2a_pl_dm_b(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Routine_0 = 4: empty
 */
static VOID Em2a_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Routine_0 = 7: empty
 */
static VOID Em2a_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

// ---- functions of EM2A_SUB.C ----

/*
    sets up the five joint-blend heads Ty_jh0..4 on the enemy's part 0 mesh,
    allocating their arrays at Mem_top; returns the next free address
 */
static ULONG Ty_Jh_init(ENEMY_WORK* pEm, ULONG Mem_top);

/*
    blends the joint vertices and normals of the five heads (MulJh), then
    queues the mesh for drawing (Jh_sort)
 */
static VOID Ty_Jh_move(ENEMY_WORK* pEm);

/*
    saves part Parts_no's x/z in Pold_x/Pold_z, and returns 1 when Move_cnt
    is in Start..End and the player is within At_dis of that part; returns 1
    only once until Timer0 is cleared. returns 0 without saving when the
    player's Life is negative (not tested with LOCALE_JA_JP)
 */
static ULONG Em2a_Att_ck(ENEMY_WORK* pEm, ULONG Parts_no, USHORT Start, USHORT End, ULONG At_dis);

/*
    swipe hit test, once until Timer0 is cleared: with Move_cnt in
    Start..End, L_pl must be below the mean of the enemy's distances to part
    Parts_no's current and saved x/z plus (At_w + 500) / 2, and the player's
    direction must lie in the arc swept between those two points, widened by
    At_dis angle units on each side. saves the part's x/z unless the player's
    Life is negative (not tested with LOCALE_JA_JP)
 */
static ULONG Att_ck2(ENEMY_WORK* pEm, ULONG Parts_no, USHORT Start, USHORT End, ULONG At_dis, ULONG At_w);

/*
    takes Att off the player's life with Pl_life_down; on a death sets the
    player's routine word to 3
 */
static VOID Em2a_add_dm(ULONG Att);

/*
    returns 1 on one random call in each run of N calls, else 0. *pBuf
    counts the calls left and *pBuf2 holds the shifting bit
 */
static ULONG S_rnd(UCHAR N, ULONG* pBuf, ULONG* pBuf2);

/*
    returns the direction to the player relative to the enemy's facing, in
    -0x7FF..0x800
 */
static LONG Get_dir_pl(ENEMY_WORK* pEm);

/*
    puts the player into routine 2, with Routine_1 0 or 1 from Cdir_ck's
    facing test, and records pEm as its enemy; sets no return value
 */
static LONG Pl_dm_set_normal(ENEMY_WORK* pEm);

/*
    puts the player into routine 5 (Em12a_Pldamage) with pEm as its enemy
    and pEm's sub1 motion tables. pSv is the part's earlier position: if
    the player's heading is within 90 degrees of the direction from that
    point to the player's Old_x/Old_z (it faces away from the point),
    Routine_1 is 1 and the player takes a 0x200 turn step toward pEm's
    heading, else 0 and a step toward the opposite one. also overwrites
    pSv's x/z with the player's position plus (facing away) or minus the
    movement of part Parts_no from that point; sets no return value
 */
static LONG Pl_dm_set(ENEMY_WORK* pEm, SVECTOR* pSv, ULONG Parts_no);

/*
    restarts the damage-effect step and spawns the blood, flame or spark
    effect for weapon Dm_wep (some weapons have none); sets no return value
 */
static ULONG Dm_eff(ENEMY_WORK* pEm);

/*
    spawns No effects (Id, Type, Zoom) at random Blood_tbl entries. Atr bit 1
    limits them to one 18-entry half chosen by relative facing; bit 0 further
    limits them to a 6-entry block chosen by Damage_no % 3
 */
static VOID Dm_eff_blood(ENEMY_WORK* pEm, ULONG No, ULONG Id, ULONG Type, ULONG Zoom, ULONG Atr);

/*
    blood effect for weapons 15 and 18: spawns once, then as Dm_eff_func
    spawns again at steps 4, 7 and 10 if KEY_AIM_FIRE is held, using the
    Damage_no saved at the start
 */
static VOID Dm_eff_0f(ENEMY_WORK* pEm);

/*
    spawns No effects from consecutive DM_ESP entries, adding a random 0..510
    to Zoom; no caller in this overlay
 */
static VOID Dm_eff_disp(ENEMY_WORK* pEm, ULONG No, ULONG Id, ULONG Type, ULONG Zoom, DM_ESP* pEsp);

/*
    spawns all seven Flame_tbl effects at once, each entry's Dir_y going in
    the low half of the effect code
 */
static VOID Dm_eff_flame(ENEMY_WORK* pEm);

/*
    spark effect: the first call installs itself as Dm_eff_func; each later
    call consumes one chain of Spark_tbl entries (one entry each in this
    table), spawning those without Next_flg bit 1, and uninstalls itself
    after the 24th such call
 */
static VOID Dm_eff_spark(ENEMY_WORK* pEm);

/*
    turns Cdir_y away from the point (Vec_x, Vec_z) by at most Add_dir; a
    negative Add_dir turns toward it
 */
static VOID Goto00_r(ENEMY_WORK* pEm, LONG Vec_x, LONG Vec_z, SHORT Add_dir);

/*
    returns the turn sign, -1 or 1, that steers away from the centre of the
    pSca_hit_data rectangle; does not check that pointer
 */
static LONG Sca_escape(ENEMY_WORK* pEm);

#endif // EM2A_H
