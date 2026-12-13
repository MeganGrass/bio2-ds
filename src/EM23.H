/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\EM23.H
 */
#ifndef EM23_H
#define EM23_H

#include "TYPES.H"

#include "EM_SUB.H"
#include "JOINT.H"

#ifdef OVL_27
#define Em123       Em223
#define Em123_Pldm  Em223_Pldm
#endif

// Bite damage
#ifdef LOCALE_JA_JP
#define EM23_BITE_DAMAGE      40    // life taken by a bite
#define EM23_BITE_DAMAGE_LOW  20    // life taken by a bite with EM23_ATTR_LOW_LIFE set
#else
#define EM23_BITE_DAMAGE      60    // life taken by a bite
#define EM23_BITE_DAMAGE_LOW  30    // life taken by a bite with EM23_ATTR_LOW_LIFE set
#endif

#define EM23_ATTR_CINE        0x02  // EM23_FREE.Attribute: scripted sequence or player grab; Em123 skips Player_stumble_ck while set
#define EM23_ATTR_NECK_TRACK  0x04  // Em123 turns the neck toward the player
#define EM23_ATTR_ESCAPE_SET  0x08  // set in Em23_dm_escape; never read
#define EM23_ATTR_LAST_FORM   0x10  // second turn or last walk; on cut 8 with low life a hit starts Em23_dm_escape or Em23_died
#define EM23_ATTR_LOW_LIFE    0x20  // Life under 25000; the bite takes EM23_BITE_DAMAGE_LOW
#define EM23_ATTR_CAM_SWAP    0x40  // Em23_explosion switched the camera; cleared when it switches back

#define EM23_R1_ENTRANCE                 0    // Routine_1 of EM_R0_MOVE: Em23_ent
#define EM23_R1_WALK                     1    // Em23_walk
#define EM23_R1_RUN                      2    // Em23_run
#define EM23_R1_TURN                     3    // Em23_turn
#define EM23_R1_KILL                     4    // Em23_Chit
#define EM23_R1_HAZIKI                   5    // Em23_haziki
#define EM23_R1_WAIT                     6    // Em23_taiki
#define EM23_R1_LAST                     7    // Em23_last
#define EM23_DM_HANDLED                  255  // Routine_1 of the damage and die states: hit already handled
#define EM23_PL_DIE                      0    // Routine_1 of the player: Em23_pldm_tbl entry, death
#define EM23_PL_STUMBLE                  1    // stumble
#define EM23_PL_BITE_F                   2    // bitten from the front
#define EM23_PL_BITE_B                   3    // bitten from behind
#define EM23_ENT_ENTER                   1    // Routine_2 of Em23_ent: first motion
#define EM23_ENT_TURN                    2    // second motion
#define EM23_TURN_ENTER                  1    // Routine_2 of Em23_turn: turning
#define EM23_TURN_EXIT                   2    // leaving the turn
#define EM23_KILL_GRAB                   1    // Routine_2 of Em23_Chit: grab
#define EM23_KILL_SHAKE                  2    // shake
#define EM23_KILL_HOLD                   3    // hold
#define EM23_LAST_END                    1    // Routine_2 of Em23_last
#define EM23_BURST_FALL                  1    // Routine_2 of Em23_explosion: fall
#define EM23_BURST_NECK_OFF              2    // neck comes off
#define EM23_BURST_DONE                  3    // finished
#define EM23_ESCAPE_WAIT_BG              1    // Routine_2 of Em23_dm_escape: wait for the background
#define EM23_ESCAPE_RETREAT              2    // retreat
#define EM23_ESCAPE_REPEAT               3    // repeat
#define EM23_ESCAPE_DONE                 4    // finished
#define EM23_DIED_WAIT_BG                1    // Routine_2 of Em23_died: wait for the background
#define EM23_DIED_DYING                  2    // dying
#define EM23_DM_FLINCH_PLAY              1    // Routine_2 of Em23_dm
#define EM23_PL_DIE_HOLD                 1    // Routine_2 of Em23_Pl_die: held
#define EM23_PL_DIE_FALL                 2    // falling
#define EM23_PL_DIE_DEAD                 3    // dead
#define EM23_PL_STUMBLE_FALL             1    // Routine_2 of Em23_Pl_stumble: fall
#define EM23_PL_STUMBLE_END              2    // finish
#define EM23_PL_STUMBLE_BLOOD_STAGES     3    // Em23_Pl_stumble: Routine_3 counts up to this
#define EM23_PL_BITE_SLIDE               1    // Routine_2 of Em2a_pl_dm_f and Em2a_pl_dm_b: thrown
#define EM23_PL_BITE_RISE_START          2    // Em2a_pl_dm_f: start rising
#define EM23_PL_BITE_RISE                3    // Em2a_pl_dm_f: rising
#define EM23_PL_BITE_GETUP_START         2    // Em2a_pl_dm_b: start getting up
#define EM23_PL_BITE_RECOVER             4    // recovery; Em23_add_dm stores this
#define EM23_PL_BITE_GETUP               5    // Em2a_pl_dm_b: getting up
#define EM23_PL_BITE_STAND               6    // Em2a_pl_dm_b: motion 6 reversed

#define EM23_MOT_TURN_START              2    // motion number: first half of a turn (Em23_turn)
#define EM23_MOT_TURN_END                3    // second half; Cdir_y then gains ANGLE_90 (also ends Em23_ent)

typedef struct EM23_FREE
{
    USHORT Attribute;       // EM23_ATTR_*
    UCHAR Turn_cnt;         // corner turns started: 1 first, 2 second
    UCHAR Blood_rtn;        // unused
    SHORT Def_x;            // distance left to move along +x during a turn
    SHORT Def_z;            // distance left to move along -z during a turn
    ULONG Rno_bak;          // previous Routine_0..3 word; Mot_play_init restarts the motion when it differs
    CHAR Mouse_rtn;         // Em23_mouse_move bite step, 0 idle
    CHAR Turn_flg;          // 1 while a corner turn plays
    UCHAR Gget_rtn;         // Gas_get object-grab step, 0 idle
    UCHAR Earthquake_ctr;   // Earthquake_move step, 0 idle
    SHORT Mouse_ctr;        // rotation added to part 7 Cdir_z (jaw)
    SHORT Neck_ctr;         // rotation added to part 6 Cdir_z (neck)
    UCHAR Stumble_cnt;      // frames left after contact with the player
    UCHAR Head_rtn;         // Em23_Head_flying step, 0 idle
    UCHAR Dm_timer;         // countdown; while nonzero Em23_damage_ck does not pick the flinch (Damage_no 4)
    UCHAR Dm_flg;           // unused
    UCHAR Dm_rtn_type;      // weapon id of the last hit
    UCHAR Dm_eff_rtn;       // step of the running damage effect
    UCHAR Roar_cnt;         // frames left of the roar; set by a sequence flag
    UCHAR Rensha_cnt;       // rapid-hit window; a hit inside it reuses the previous Blood_tbl row
    CODE_PTR Dm_eff_func;   // damage effect called each update, 0 if none
    UCHAR Bite_wait_cnt;    // frames after the entrance or a bite during which it walks instead of running
} EM23_FREE;

/*
    per-frame update, skipped while STOP_EM is set: runs the Routine_0 handler,
    places the hit boxes from part 7's matrix, tests contact with the other
    enemies, then runs the object grab, mouth and neck, Player_stumble_ck unless
    EM23_ATTR_CINE is set, the quake and roar triggers from sequence flags, and
    counts down the work timers

    pEm    enemy work
 */
VOID Em123(ENEMY_WORK* pEm);

/*
    first-frame setup: registers Em123_Pldm, sets Life (table value + 25000),
    the neck joint, part flags, the player's sub-motion tables, the work fields,
    the collision boxes (nOba 3, but four Atd entries are written) and the shadow

    pEm    enemy work
    Kan    Kan table of the motion
    Seq    Seq table of the motion
 */
static VOID Em23_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs the Em23_mv_br check for Routine_1, forces a motion restart if the
    routine word changed, then runs the Em23_mv routine

    pEm    enemy work
    Kan    Kan table of the motion
    Seq    Seq table of the motion
 */
static VOID Em23_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty branch check for the entrance routine

    pEm    enemy work
 */
static VOID Em23_ent_br(ENEMY_WORK* pEm);

/*
    entrance: waits for Sce_free0, plays motions 6 and 3 as a cutscene with
    camera cuts 0 and 1, then releases control, turns 0x400, enables neck
    tracking and starts walking

    pEm    enemy work
    Kan    unused
    Seq    unused
 */
static VOID Em23_ent(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    branch check for walking and running: tries a bite and starts the corner
    turns at fixed positions (Turn_cnt 1, then 2). with Turn_cnt 1 it returns
    while Stumble_cnt runs, aims the neck at G.Ob_model[1] once ROOM_FLG_1 is
    set, and starts the object grab when ROOM_FLG_0 is set and the object is in
    range. with Gget_rtn 0 or 7 it switches between walking and running by
    Stumble_cnt, L_pl and Bite_wait_cnt

    pEm    enemy work
 */
static VOID Em23_walk_br(ENEMY_WORK* pEm);

/*
    walks: plays motion 0 with its root motion

    pEm    enemy work
    Kan    unused
    Seq    unused
 */
static VOID Em23_walk(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    running branch check with no caller (Em23_mv_br holds Em23_walk_br in the
    running slot): tries a bite, and returns to walking if any of these holds:
    Turn_cnt is 1 and Ob_model[1].Pos_z - Pos_z is under 0x251C; L_pl is under
    90; Bite_wait_cnt is nonzero

    pEm    enemy work
 */
static VOID Em23_run_br(ENEMY_WORK* pEm);

/*
    runs: plays motion 1 and restarts this routine when it ends

    pEm    enemy work
    Kan    unused
    Seq    unused
 */
static VOID Em23_run(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty branch check for turning

    pEm    enemy work
 */
static VOID Em23_turn_br(ENEMY_WORK* pEm);

/*
    turns a corner with motions 2 and 3 (played twice per frame while
    Stumble_cnt runs), adds 0x400 to Cdir_y at the end and goes to walking, or
    to Em23_last after the second turn. meanwhile moves by the remaining
    Def_x/Def_z in steps of 6 and tries a bite

    pEm    enemy work
    Kan    unused
    Seq    unused
 */
static VOID Em23_turn(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty branch check for Em23_Chit

    pEm    enemy work
 */
static VOID Em23_Chit_br(ENEMY_WORK* pEm);

/*
    player-kill cutscene: changes the camera, hides G.Ob_model[1], sets the
    player's Life to -1 and hands the player to Em23_Pl_die, flags game over on
    motion frame 0x0D, then hides the player when motion 5 ends

    pEm    enemy work
    Kan    Kan table of the motion
    Seq    Seq table of the motion
 */
static VOID Em23_Chit(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty

    pEm    enemy work
 */
static VOID Em23_haziki_br(ENEMY_WORK* pEm);

/*
    empty

    pEm    enemy work
    Kan    unused
    Seq    unused
 */
static VOID Em23_haziki(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty

    pEm    enemy work
 */
static VOID Em23_taiki_br(ENEMY_WORK* pEm);

/*
    empty; the routine chosen after Em23_died and for a dead player in
    Em23_last

    pEm    enemy work
    Kan    unused
    Seq    unused
 */
static VOID Em23_taiki(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty branch check for Em23_last

    pEm    enemy work
 */
static VOID Em23_last_br(ENEMY_WORK* pEm);

/*
    last walk after the second turn: plays motion 0 with EM23_ATTR_LAST_FORM
    set and bites; past motion frame 0x42, goes to Em23_Chit if the player is
    alive, else Em23_taiki

    pEm    enemy work
    Kan    unused
    Seq    unused
 */
static VOID Em23_last(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    starts the mouth sequence (Mouse_rtn 1) when G.Player.At_em_flg is set and
    nothing blocks it: a cutscene (STAT_CINESCO), a running sequence, player
    Damage_cnt, a custom neck target, or an object grab under way (Gget_rtn 1-6
    and up from 8)

    pEm    enemy work
 */
static VOID Em23_Bite(ENEMY_WORK* pEm);

/*
    runs the Mouse_rtn sequence: moves the neck and mouth offsets out over two
    eased phases and back over two more, testing the bite hit during the return

    pEm    enemy work
 */
static VOID Em23_mouse_move(ENEMY_WORK* pEm);

/*
    if G.Player.At_em_flg is set and the player's Damage_cnt is 0: starts a
    knockback routine chosen by Cdir_ck, turns the player by up to 0x600 toward
    a fixed heading picked by this enemy's position, damages the player
    (EM23_BITE_DAMAGE_LOW with EM23_ATTR_LOW_LIFE, else EM23_BITE_DAMAGE) and
    starts the blood effect

    pEm       enemy work
    returns   no value (no return statement)
 */
static ULONG Pl_bite_dm(ENEMY_WORK* pEm);

/*
    if the player is within 0x1450 of part 0 and can be hurt, sets their Life to
    -1 and starts Em23_Pl_stumble

    pEm       enemy work
    returns   no value (no return statement)
 */
static ULONG Player_stumble_ck(ENEMY_WORK* pEm);

/*
    steps the Gget_rtn sequence that takes G.Ob_model[1] into the mouth: opens
    the mouth, attaches the object to part 6, moves it into place while working
    the neck and jaw, then keeps it there

    pEm       enemy work
    returns   no value (no return statement)
 */
static ULONG Gas_get(ENEMY_WORK* pEm);

/*
    returns step Ntime's share of Dir on an accelerating (squared) curve over
    Rtime steps; 0 for step 0

    Rtime    number of steps
    Ntime    current step
    Dir      total distance
    returns  amount to add this step
 */
static LONG Em23_get_spd(LONG Rtime, LONG Ntime, LONG Dir);

/*
    as Em23_get_spd on the mirrored, decelerating curve; step 0 returns the
    whole of Dir

    Rtime    number of steps
    Ntime    current step
    Dir      total distance
    returns  amount to add this step
 */
static LONG Em23_get_spd_r(LONG Rtime, LONG Ntime, LONG Dir);

/*
    steps the Earthquake_ctr sequence: pad vibration, then the large and the
    small screen-quake status flags

    pEm    enemy work
 */
static VOID Earthquake_move(ENEMY_WORK* pEm);

/*
    sets EM23_ATTR_LOW_LIFE under 25000 life and picks Damage_no for a hit: 0
    when the player's Life is negative; with Gget_rtn 7 (object held) 1, or 0
    for weapon id 1; else 3 or 2 (scenario B or not) for a hit under 25000 life
    with EM23_ATTR_LAST_FORM on cut 8; else 4 one time in 4 when Turn_flg and
    Dm_timer are 0; else 0

    pEm    enemy work
 */
static VOID Em23_damage_ck(ENEMY_WORK* pEm);

/*
    on a new hit, saves the weapon id, picks Damage_no and rewinds Move_cnt by
    2; every frame runs Em23_damage[Damage_no]

    pEm    enemy work
    Kan    Kan table of the motion
    Seq    Seq table of the motion
 */
static VOID Em23_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    hit without a reaction: plays the hit sound when Roar_cnt and Rensha_cnt
    are both 0, starts the hit effect, restores the saved routine and runs it
    if it is a move routine

    pEm    enemy work
    Kan    Kan table of the motion
    Seq    Seq table of the motion
 */
static VOID Em23_dm_no(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    explosion death: marks the enemy killed, blows up G.Ob_model[1] and part 7
    with effects, quake and vibration (switching the camera on cut 6 or 13 near
    one end), and plays motion 9 while the body moves (Spd_x from -500, applied
    at Cdir_y + 0x800), turns and shrinks to Size 0xD96; then sets ROOM_FLG_30
    and releases the camera lock

    pEm    enemy work
    Kan    unused
    Seq    unused
 */
static VOID Em23_explosion(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    retreat cutscene: after the background hold clears, switches camera, plays
    motion 7 then repeats motion 1, and at its fifth end releases the cutscene
    on cut 8

    pEm    enemy work
    Kan    unused
    Seq    unused
 */
static VOID Em23_dm_escape(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    death cutscene: marks the enemy killed, aims the neck at a fixed point,
    plays motion 8 while moving Pos_z toward 0, then releases the cutscene,
    moves and resizes two collision boxes and goes to Em23_taiki

    pEm    enemy work
    Kan    unused
    Seq    unused
 */
static VOID Em23_died(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    flinch: roar sound (unless one is running) and hit effect, plays motion
    0x0A, then walks

    pEm    enemy work
    Kan    unused
    Seq    unused
 */
static VOID Em23_dm(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    sets Damage_no to 0

    pEm    enemy work
 */
static VOID Em23_die_ck(ENEMY_WORK* pEm);

/*
    calls Em23_die[Damage_no]; the table is empty, so the call reads past it

    pEm    enemy work
    Kan    Kan table of the motion
    Seq    Seq table of the motion
 */
static VOID Em23_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty

    pEm    enemy work
    Kan    unused
    Seq    unused
 */
static VOID Em23_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player-side entry while this enemy controls the player: runs
    Em23_pldm_tbl[Routine_1] on the player work

    pEm    player work
    Kan    Kan table of the motion
    Seq    Seq table of the motion
 */
VOID Em123_Pldm(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player routine for Em23_Chit: queues the vibration pattern, holds the first
    frame of motion 2 until Em23_Chit sets Timer0, then plays the death motion
    placed by the null point and keeps Damage_cnt at 0x80

    pEm    player work
    Kan    Kan table of the motion
    Seq    Seq table of the motion
 */
static VOID Em23_Pl_die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player routine for the fatal contact: sound, vibration and game over;
    spawns three stages of blood, turns the player to face directly away from
    this enemy and plays motion 0

    pEm    player work
    Kan    Kan table of the motion
    Seq    Seq table of the motion
 */
static VOID Em23_Pl_stumble(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player bite reaction when Cdir_ck is 0: slides at negative Spd_x with room
    motion 0x12, then plays motion 0x13 at double speed and returns the player
    to control

    pEm    player work
    Kan    unused
    Seq    unused
 */
static VOID Em2a_pl_dm_f(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player bite reaction when Cdir_ck is nonzero: slides at positive Spd_x with
    room motion 0x14, plays motion 0x11 at double speed, then motion 6 reversed
    and returns the player to control

    pEm    player work
    Kan    unused
    Seq    unused
 */
static VOID Em2a_pl_dm_b(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    spawns six effects on G.Ob_model[1]

    pEm    unused
    Rtn    unused
 */
static VOID Gas_explosion(ENEMY_WORK* pEm, ULONG Rtn);

/*
    spawns six blood effects on three consecutive player parts

    Rtn    stage 0..2, selects the Pos_tbl rows
 */
static VOID Pl_stumble_blood(ULONG Rtn);

/*
    steps Head_rtn: detaches part 7, throws it away from the player, spinning,
    until it reaches Pos_y 0; no caller

    pEm    enemy work
 */
static VOID Em23_Head_flying(ENEMY_WORK* pEm);

/*
    multiplies the 30 entries of Bomb_tbl[0] by 6; no caller
 */
static VOID Em23_Bomb_tbl_set(VOID);

/*
    divides the 30 entries of Bomb_tbl[0] by 6; no caller
 */
static VOID Em23_Bomb_tbl_reset(VOID);

/*
    vibrates the pad and takes Att life from the player; a result of 1 (life
    clamped to 0) sets the player's Routine_2 to 4, 2 (game over) sets the die
    routine

    Att    life to take
 */
static VOID Em23_add_dm(ULONG Att);

/*
    returns 1 on one randomly placed call in each run of N calls; no caller

    N        run length
    pBuf     call countdown; a value over 32 starts a new run
    pBuf2    shifting bit mask
    returns  1 on the chosen call, else 0
 */
static ULONG S_rnd(UCHAR N, ULONG* pBuf, ULONG* pBuf2);

/*
    resets Dm_eff_rtn and starts the hit effects for the weapon id in
    Dm_rtn_type (ids 9-11, 14, 16, 17 and 19 also darken the parts)

    pEm       enemy work
    returns   no value (no return statement)
 */
static ULONG Dm_eff(ENEMY_WORK* pEm);

/*
    spawns No blood effects at random Blood_tbl rows with a random direction

    pEm       enemy work
    No        number of effects
    Id        effect id
    Type      effect type, ESP_TYPE()
    Zoom      effect zoom
    Flg       0 picks from the first 8 rows, nonzero from all 24
    returns   no value (no return statement)
 */
static ULONG Dm_eff_blood(ENEMY_WORK* pEm, ULONG No, ULONG Id, ULONG Type, ULONG Zoom, ULONG Flg);

/*
    spawns one jittered blood effect, reusing the previous Blood_tbl row while
    Rensha_cnt is running

    pEm    enemy work
 */
static VOID Dm_eff_3handgun(ENEMY_WORK* pEm);

/*
    damage effect: the first call installs itself; the next three each spawn an
    effect at the player's upper body, then it removes itself

    pEm    enemy work
 */
static VOID Bite_blood(ENEMY_WORK* pEm);

/*
    damage effect for the explosion: installs itself, spawns effects on parts 6
    and 7 for 8 calls and removes itself when Dm_eff_rtn is 0x40

    pEm    enemy work
 */
static VOID Explosion_blood(ENEMY_WORK* pEm);

/*
    spawns four effects at offsets on part 7

    pEm     enemy work
    Id      effect id
    Type    effect type
 */
static VOID Dm_eff_Frame(ENEMY_WORK* pEm, ULONG Id, ULONG Type);

/*
    damage effect: installs itself, then spawns two blood effects on each of
    the next Num calls

    pEm    enemy work
    Num    number of calls that spawn
 */
static VOID Dm_eff_shotgun(ENEMY_WORK* pEm, ULONG Num);

/*
    sets up part pP_ptr's bomb free work: heading pEm's Cdir_y + 0x800 with
    zero horizontal speed and gravity, vertical speed -10, Bomb_tbl row 1 from
    frame 0; sets PARTS_BE_BIT1, PARTS_BE_BOMB and
    PARTS_BE_KEEP_WORKM and recolours the part

    pEm      enemy work
    pP_ptr   part to throw
 */
static VOID Em_explosion_set(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    damage effect: installs itself, then spawns the next Spark_tbl group on
    each call until Dm_eff_rtn is 0x18. that is more groups than the table
    holds, so the last calls read past it

    pEm    enemy work
 */
static VOID Dm_eff_spark(ENEMY_WORK* pEm);

/*
    sets the polygon RGB of the first Num parts

    pEm    enemy work
    Num    number of parts
    r      red
    g      green
    b      blue
 */
static VOID Color_chg(ENEMY_WORK* pEm, ULONG Num, ULONG r, ULONG g, ULONG b);

/*
    transforms pSvec by part Parts_no's world matrix and spawns effect
    (Id, Type, Zoom) at that world point

    pEm        enemy work
    Id         effect id
    Type       effect type
    Zoom       effect zoom
    Cdir_y     effect direction
    Parts_no   part whose matrix is used
    pSvec      offset in the part's space
 */
static VOID Set_esp_w(ENEMY_WORK* pEm, ULONG Id, ULONG Type, ULONG Zoom, ULONG Cdir_y, ULONG Parts_no, SVECTOR* pSvec);

#endif      // EM23_H
