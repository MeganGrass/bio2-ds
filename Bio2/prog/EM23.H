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

#include "DEF\TYPES.H"

struct tagEM23_FREE
{
    USHORT Attribute;      // behavior bit flags, see EM23_ATTR_* below
    UCHAR Turn_cnt;        // scripted-turn step counter
    UCHAR Blood_rtn;       // no access found in EM23.C
    SHORT Def_x;           // scripted destination offset, x
    SHORT Def_z;           // scripted destination offset, z
    ULONG Rno_bak;         // last update's Routine_0..3 word; Mot_play_init compares it to force a motion restart
    CHAR Mouse_rtn;       // mouth-motion routine step
    CHAR Turn_flg;         // turn-in-progress flag
    UCHAR Gget_rtn;        // scripted-event ("get") routine step
    UCHAR Earthquake_ctr;  // Earthquake_move step, 0 = idle
    SHORT Mouse_ctr;       // mouth joint rotation offset
    SHORT Neck_ctr;        // neck joint rotation offset
    UCHAR Stumble_cnt;     // stumble/stagger frame counter
    UCHAR Head_rtn;        // head-motion routine step
    UCHAR Dm_timer;        // countdown; while nonzero the random damage reaction (Damage_no 4) is skipped
    UCHAR Dm_flg;          // only cleared at init in EM23.C
    UCHAR Dm_rtn_type;     // damage-reaction routine type
    UCHAR Dm_eff_rtn;      // damage-effect routine step
    UCHAR Roar_cnt;        // countdown started by a motion sequence flag
    UCHAR Rensha_cnt;      // rapid-hit ("rensha") window; a hit inside it reuses the previous blood table row
    CODE_PTR Dm_eff_func;  // damage-effect callback, called each update while non-null
    UCHAR Bite_wait_cnt;     // frames remaining before the enemy may chase or bite again
};

#ifdef OVL_27
#define Em123       Em223
#define Em123_Pldm  Em223_Pldm
#endif

#ifdef LOCALE_JA_JP
#define EM23_BITE_DAMAGE      40    // life taken by the bite
#define EM23_BITE_DAMAGE_LOW  20    // life taken by the bite with EM23_ATTR_LOW_LIFE set
#else
#define EM23_BITE_DAMAGE      60    // life taken by the bite
#define EM23_BITE_DAMAGE_LOW  30    // life taken by the bite with EM23_ATTR_LOW_LIFE set
#endif

// tagEM23_FREE.Attribute bits
#define EM23_ATTR_CINE        0x02  // busy/scripted-sequence lock, set whenever the enemy enters a cutscene or grabs the player; skips the grab/stumble check while set
#define EM23_ATTR_NECK_TRACK  0x04  // enables head/neck tracking of the player during normal movement; disabled during cutscenes
#define EM23_ATTR_ESCAPE_SET  0x08  // set once during the scripted escape/grab sequence; no read site found in this file
#define EM23_ATTR_LAST_FORM   0x10  // reached the scripted final-turn/last-form point; combined with camera cut 8 to pick the special low-life death animation
#define EM23_ATTR_LOW_LIFE    0x20  // critically low life; halves bite damage dealt and alters the aggro-distance check
#define EM23_ATTR_CAM_SWAP    0x40  // remembers whether the cutscene camera was swapped, so it can be restored

// functions of EM23.C

/*
    per-frame update, skipped while STOP_ENEMY_MOVE is set: runs the
    Routine_0 handler, places the hit boxes using part 7's matrix, resolves
    enemy contact, runs the object grab and mouth, aims the neck while
    EM23_ATTR_NECK_TRACK is set, offsets parts 6 and 7, checks whether the
    player is too close (not during a cutscene), starts the quake and roar
    timers from sequence flags, runs the quake, sequence sound and damage
    effect, and counts down the work timers
 */
VOID Em123(ENEMY_WORK* pEm);

/*
    first-frame setup: registers Em123_Pldm, sets Life (table value + 25000),
    the neck joint, part flags, the player's sub-motion tables, the work
    fields, collision boxes (nOba 3, but four Atd entries are written) and
    the shadow
 */
static VOID Em23_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs the Em23_mv_br check for Routine_1, forces a motion restart if the
    routine word changed, then runs the Em23_mv routine
 */
static VOID Em23_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty branch check for the entrance routine
 */
static VOID Em23_ent_br(ENEMY_WORK* pEm);

/*
    entrance: waits for Sce_free0, plays motions 6 and 3 as a cutscene with
    camera cuts 0 and 1, then releases control, turns 0x400, enables neck
    tracking and starts walking
 */
static VOID Em23_ent(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    branch check for walking and running: tries a bite and starts the turn at
    each of two fixed positions.  between the turns it returns early while
    stumbling, else drives the neck target and, once Room_flg 0 is set,
    starts the object grab by the distance to G.Ob_model[1] and returns.
    otherwise, with Gget_rtn 0 or 7, switches between walking and running by
    Stumble_cnt, L_pl and Bite_wait_cnt
 */
static VOID Em23_walk_br(ENEMY_WORK* pEm);

/*
    walks: plays motion 0 with its root motion
 */
static VOID Em23_walk(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    running branch check with no caller (Em23_mv_br holds Em23_walk_br in the
    running slot): tries a bite, and returns to walking if any of these
    holds: Turn_cnt is 1 and Ob_model[1].Pos_z - Pos_z is under 0x251C;
    L_pl is under 90; Bite_wait_cnt is nonzero
 */
static VOID Em23_run_br(ENEMY_WORK* pEm);

/*
    runs: plays motion 1 and restarts this routine when it ends
 */
static VOID Em23_run(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty branch check for turning
 */
static VOID Em23_turn_br(ENEMY_WORK* pEm);

/*
    turns a corner with motions 2 and 3 (played twice per frame while
    Stumble_cnt runs), adds 0x400 to Cdir_y at the end and goes to walking,
    or to Em23_last after the second turn.  meanwhile moves by the remaining
    Def_x/Def_z in steps of 6 and tries a bite
 */
static VOID Em23_turn(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty branch check for Em23_Chit
 */
static VOID Em23_Chit_br(ENEMY_WORK* pEm);

/*
    player-kill cutscene: changes the camera, hides G.Ob_model[1], sets the
    player's Life to -1 and hands the player to Em23_Pl_die, flags game over
    on motion frame 0x0D, then hides the player when motion 5 ends
 */
static VOID Em23_Chit(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty
 */
static VOID Em23_haziki_br(ENEMY_WORK* pEm);

/*
    empty
 */
static VOID Em23_haziki(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty
 */
static VOID Em23_taiki_br(ENEMY_WORK* pEm);

/*
    empty; the routine chosen after Em23_died and for a dead player in
    Em23_last
 */
static VOID Em23_taiki(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty branch check for Em23_last
 */
static VOID Em23_last_br(ENEMY_WORK* pEm);

/*
    last walk after the second turn: plays motion 0 with
    EM23_ATTR_LAST_FORM set and bites; past motion frame 0x42, goes to
    Em23_Chit if the player is alive, else Em23_taiki
 */
static VOID Em23_last(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    starts the mouth sequence (Mouse_rtn 1) when G.Player.At_em_flg is set,
    no sequence is running and no cutscene (STAT_CINESCO), player Damage_cnt,
    custom neck target or unfinished object grab (Gget_rtn 1-6 and up from 8)
    prevents it
 */
static VOID Em23_Bite(ENEMY_WORK* pEm);

/*
    runs the Mouse_rtn sequence: moves the neck and mouth offsets out over
    two eased phases and back over two more, testing the bite hit during the
    return
 */
static VOID Em23_mouse_move(ENEMY_WORK* pEm);

/*
    if G.Player.At_em_flg is set and the player's Damage_cnt is 0: starts a
    knockback routine chosen by Cdir_ck, turns the player by up to 0x600
    toward a fixed heading picked by this enemy's position, damages them
    (EM23_BITE_DAMAGE_LOW while this enemy has EM23_ATTR_LOW_LIFE, else
    EM23_BITE_DAMAGE) and starts the blood
    effect.  returns no value
 */
static ULONG Pl_bite_dm(ENEMY_WORK* pEm);

/*
    if the player is within 0x1450 of part 0 and can be hurt, sets their Life
    to -1 and starts Em23_Pl_stumble.  returns no value
 */
static ULONG Player_stumble_ck(ENEMY_WORK* pEm);

/*
    steps the Gget_rtn sequence that takes G.Ob_model[1] into the mouth:
    opens the mouth, attaches the object to part 6, moves it into place while
    working the neck and jaw, then keeps it there.  returns no value
 */
static ULONG Gas_get(ENEMY_WORK* pEm);

/*
    returns step Ntime's share of Dir on an accelerating (squared) curve
    over Rtime steps; 0 for step 0
 */
static LONG Em23_get_spd(LONG Rtime, LONG Ntime, LONG Dir);

/*
    as Em23_get_spd on the mirrored, decelerating curve; step 0 returns the
    whole of Dir
 */
static LONG Em23_get_spd_r(LONG Rtime, LONG Ntime, LONG Dir);

/*
    steps the Earthquake_ctr sequence: pad vibration, then the large and the
    small screen-quake status flags
 */
static VOID Earthquake_move(ENEMY_WORK* pEm);

/*
    sets EM23_ATTR_LOW_LIFE under 25000 life and picks Damage_no for a hit:
    0 while the player's life is below 0; with Gget_rtn 7 (object held) 1,
    or 0 for weapon id 1; else 3 or 2 (scenario B or not) for a hit under
    25000 life with LAST_FORM on cut 8; else 4 one time in 4 when Turn_flg
    and Dm_timer are 0; else 0
 */
static VOID Em23_damage_ck(ENEMY_WORK* pEm);

/*
    on a new hit, saves the weapon id, picks Damage_no and rewinds Move_cnt
    by 2; every frame runs Em23_damage[Damage_no]
 */
static VOID Em23_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    hit without a reaction: plays the hit sound when Roar_cnt and Rensha_cnt
    are both 0, starts the hit effect, restores the saved routine and runs it
    if it is a move routine
 */
static VOID Em23_dm_no(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    explosion death: marks the enemy killed, blows up G.Ob_model[1] and part
    7 with effects, quake and vibration (switching the camera on cut 6 or 13
    near one end), and plays motion 9 while the body moves (Spd_x from -500,
    applied at Cdir_y + 0x800), turns and shrinks to Size 0xD96; then sets
    Room_flg 0x1E and releases the camera lock
 */
static VOID Em23_explosion(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    retreat cutscene: after the background hold clears, switches camera,
    plays motion 7 then repeats motion 1, and at its fifth end releases the
    cutscene on cut 8
 */
static VOID Em23_dm_escape(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    death cutscene: marks the enemy killed, aims the neck at a fixed point,
    plays motion 8 while moving Pos_z toward 0, then releases the cutscene,
    moves and resizes two collision boxes and goes to Em23_taiki
 */
static VOID Em23_died(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    flinch: roar sound (unless one is running) and hit effect, plays motion
    0x0A, then walks
 */
static VOID Em23_dm(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    sets Damage_no to 0
 */
static VOID Em23_die_ck(ENEMY_WORK* pEm);

/*
    calls Em23_die[Damage_no]; the table is empty, so the call reads past it
 */
static VOID Em23_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty
 */
static VOID Em23_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player-side entry while this enemy controls the player: runs
    Em23_pldm_tbl[Routine_1] on the player work
 */
VOID Em123_Pldm(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player routine for Em23_Chit: queues the vibration pattern, holds the
    first frame of motion 2 until Em23_Chit sets Timer0, then plays the death
    motion placed by the null point and keeps Damage_cnt at 0x80
 */
static VOID Em23_Pl_die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player routine for the fatal contact: sound, vibration and game over;
    spawns three stages of blood, turns the player to face directly away from
    this enemy and plays motion 0
 */
static VOID Em23_Pl_stumble(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player bite reaction when Cdir_ck is 0: slides at negative Spd_x
    with room motion 0x12, then plays motion 0x13 at double speed and returns
    the player to control
 */
static VOID Em2a_pl_dm_f(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player bite reaction when Cdir_ck is nonzero: slides at positive Spd_x
    with room motion 0x14, plays motion 0x11 at double speed, then motion 6
    reversed and returns the player to control
 */
static VOID Em2a_pl_dm_b(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    spawns six effects on G.Ob_model[1]; reads neither parameter
 */
static VOID Gas_explosion(ENEMY_WORK* pEm, ULONG Rtn);

/*
    spawns six blood effects on three consecutive player parts for stage Rtn
    (0..2)
 */
static VOID Pl_stumble_blood(ULONG Rtn);

/*
    steps Head_rtn: detaches part 7, throws it away from the player,
    spinning, until it reaches Pos_y 0; no caller
 */
static VOID Em23_Head_flying(ENEMY_WORK* pEm);

/*
    multiplies Bomb_tbl[0] by 6; no caller
 */
static VOID Em23_Bomb_tbl_set(VOID);

/*
    divides Bomb_tbl[0] by 6; no caller
 */
static VOID Em23_Bomb_tbl_reset(VOID);

/*
    vibrates the pad and takes Att life from the player; a result of 1 (life
    clamped to 0) sets the player's Routine_2 to 4, 2 (game over) sets the
    die routine
 */
static VOID Em23_add_dm(ULONG Att);

/*
    returns 1 on one randomly placed call in each run of N calls, keeping the
    countdown in *pBuf and the shifting mask in *pBuf2; no caller
 */
static ULONG S_rnd(UCHAR N, ULONG* pBuf, ULONG* pBuf2);

/*
    resets Dm_eff_rtn and starts the hit effects for the weapon id in
    Dm_rtn_type (ids 9-11, 14, 16, 17 and 19 also darken the parts).
    returns no value
 */
static ULONG Dm_eff(ENEMY_WORK* pEm);

/*
    spawns No blood effects at random Blood_tbl rows (the first 8, or all 24
    when Flg is set) with a random direction.  returns no value
 */
static ULONG Dm_eff_blood(ENEMY_WORK* pEm, ULONG No, ULONG Id, ULONG Type, ULONG Zoom, ULONG Flg);

/*
    spawns one jittered blood effect, reusing the previous Blood_tbl row
    while Rensha_cnt is running
 */
static VOID Dm_eff_3handgun(ENEMY_WORK* pEm);

/*
    damage effect: the first call installs itself; the next three each spawn
    an effect at the player's upper body, then it removes itself
 */
static VOID Bite_blood(ENEMY_WORK* pEm);

/*
    damage effect for the explosion: installs itself, spawns effects on
    parts 6 and 7 for 8 calls and removes itself when Dm_eff_rtn is 0x40
 */
static VOID Explosion_blood(ENEMY_WORK* pEm);

/*
    spawns four effects of (Id, Type) at offsets on part 7
 */
static VOID Dm_eff_Frame(ENEMY_WORK* pEm, ULONG Id, ULONG Type);

/*
    damage effect: installs itself, then spawns two blood effects on each of
    the next Num calls
 */
static VOID Dm_eff_shotgun(ENEMY_WORK* pEm, ULONG Num);

/*
    sets up part pP_ptr's bomb free work: heading pEm's Cdir_y + 0x800 with
    zero horizontal speed and gravity, vertical speed -10, Bomb_tbl row 1
    from frame 0; sets Be_flg bits 0x4A and recolours the part
 */
static VOID Em_explosion_set(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    damage effect: installs itself, then spawns the next Spark_tbl group on
    each call until Dm_eff_rtn is 0x18.  that is more groups than the table
    holds, so the last calls read past it
 */
static VOID Dm_eff_spark(ENEMY_WORK* pEm);

/*
    sets the polygon RGB of the first Num parts
 */
static VOID Color_chg(ENEMY_WORK* pEm, ULONG Num, ULONG r, ULONG g, ULONG b);

/*
    transforms pSvec by part Parts_no's world matrix and spawns effect
    (Id, Type, Zoom) at that world point
 */
static VOID Set_esp_w(ENEMY_WORK* pEm, ULONG Id, ULONG Type, ULONG Zoom, ULONG Cdir_y, ULONG Parts_no, SVECTOR* pSvec);

#endif // EM23_H
