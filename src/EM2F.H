/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\EM2F.H
 */
#ifndef EM2F_H
#define EM2F_H

#include "TYPES.H"

#include "EM_SUB.H"
#include "JOINT.H"
#include "PLAYER.H"

// overlay entry point name
#ifdef OVL_32
#define EM_MAIN Em22f
#else
#define EM_MAIN Em12f
#endif

#define TYPE_2F_HOLE       0x20       // Type low byte from this value: floor-hole ivy (ROOM60A0)
#define TYPE_2F_HOLE_DEAD  0x21       // floor-hole ivy with Life -1 that does not attack (ROOM60E0)
#define TYPE_2F_BIT10      (1 << 10)  // Type: set with EM_TYPE_SCE_FLG by Em2f_Dead; the hide mask in DIEDEMO.C includes it (as EM_TYPE_AUTO_FLG) but also tests EM_TYPE_SCE_FLG

#define EM2F_SEQ_EV0       0x00010000    // frame word, event 0: move_atck20 reverses the sweep, Em2f_dmg_omake10 ends the swing
#define EM2F_SEQ_HIT       0x00020000    // frame word: hit window, Atck_hit_ck until one hit

#define EM2F_R1_IDLE0    0  // Routine_1 of EM_R0_MOVE: idle, motion 0 (Em2f_move_taiki)
#define EM2F_R1_IDLE1    1  // idle, motion 1
#define EM2F_R1_IDLE2    2  // idle, motion 2; the state the other moves return to
#define EM2F_R1_ATTACK   3  // lash at the target (Em2f_move_atck)
#define EM2F_R1_NECK     4  // point at the target and hang down (Em2f_move_neck)
#define EM2F_R1_FLINCH   5  // flinch (Em2f_move_dmg)
#define EM2F_R1_COLOR    6  // start the colour fade (Em2f_move_color)
#define EM2F_R1_IVYFALL  7  // hang with Set_dirz 0x400 (Em2f_move_ivyfall)
#define EM2F_R1_GAS      8  // sickened (Em2f_move_gas)
#define EM2F_R1_HOLE     9  // floor-hole ivy (Em2f_move_hole)

#define EM2F_DMG_DOWN   0  // Routine_1 of EM_R0_DAMAGE: knocked down (Em2f_dmg_down)
#define EM2F_DMG_FALL   1  // falls off (Em2f_dmg_fall)
#define EM2F_DMG_OMAKE  2  // keeps attacking from the floor (Em2f_dmg_omake)
#define EM2F_DMG_OKI    3  // gets up (Em2f_dmg_oki)
#define EM2F_DMG_H2SO4  4  // acid (Em2f_dmg_H2SO4)
#define EM2F_DMG_CUT    5  // cut apart (Em2f_dmg_cut)

#define EM2F_IDLE_PLAY    1  // Routine_2 of Em2f_move_taiki: playing
#define EM2F_ATCK_DELAY   1  // Routine_2 of Em2f_move_atck: delay running (move_atck10)
#define EM2F_ATCK_SWING   2  // swinging (move_atck20)
#define EM2F_NECK_LOWER   1  // Routine_2 of Em2f_move_neck: lowering
#define EM2F_NECK_HOLD    2  // holding until Req_att is set
#define EM2F_NECK_RAISE   3  // raising
#define EM2F_NECK_DONE    4  // stays in the move
#define EM2F_FLINCH_PLAY  1  // Routine_2 of Em2f_move_dmg: playing
#define EM2F_GAS_HOLD     1  // Routine_2 of Em2f_move_gas: set up
#define EM2F_HOLE_IDLE    0  // Routine_2 of Em2f_move_hole: idle (Em2f_move_hole00)
#define EM2F_HOLE_ATTACK  1  // attacking (Em2f_move_hole10)
#define EM2F_HOLE_PLAY    1  // Routine_3 of the two floor-hole steps: motion started

#define EM2F_DOWN_SWING    1  // Routine_2 of Em2f_dmg_down: swinging out
#define EM2F_DOWN_DROP     2  // swinging back until part 2 reaches the ground
#define EM2F_DOWN_LAND     3  // finishing motion 1
#define EM2F_DOWN_SETTLE   4  // playing motion 3
#define EM2F_DOWN_DONE     5  // stays down
#define EM2F_FALL_DROP     1  // Routine_2 of Em2f_dmg_fall: falling
#define EM2F_FALL_LANDED   2  // on the ground
#define EM2F_OMAKE_WAIT    0  // Routine_2 of Em2f_dmg_omake: wait step (Em2f_dmg_omake00)
#define EM2F_OMAKE_ATTACK  1  // attack step (Em2f_dmg_omake10)
#define EM2F_OMAKE_STOP    2  // no more attacks
#define EM2F_WAIT_PAUSE    1  // Routine_3 of Em2f_dmg_omake00: random pause
#define EM2F_WAIT_PLAY     2  // playing motion 3
#define EM2F_SWING_OUT     1  // Routine_3 of Em2f_dmg_omake10: swinging down
#define EM2F_SWING_BACK    2  // swinging back
#define EM2F_SWING_END     3  // finishing motion 3
#define EM2F_OKI_LOWER     1  // Routine_2 of Em2f_dmg_oki: lowering Set_dirz
#define EM2F_ACID_SHRINK   1  // Routine_2 of Em2f_dmg_H2SO4: shrinking
#define EM2F_ACID_DONE     2  // shrunk
#define EM2F_CUT_DONE      1  // Routine_2 of Em2f_dmg_cut: pieces set up
#define EM2F_FIRE_BURN     1  // Routine_2 of Em2f_Die_fire: burning

typedef struct
{
    UCHAR Hand_no;     // slot index of this hand
    UCHAR Att;         // attribute bits matched against the plant's Req_att; bit 1 swing side, bit 0 sweep sign
    SHORT Set_fx;      // attach offset x; rotated by On_Ivyparts, the result is unused
    SHORT Set_fy;      // attach offset y
    SHORT Set_fz;      // attach offset z
    SHORT Set_dir;     // heading offset added to the plant's Cdir_y
    UCHAR No_atck;     // attack cooldown, counted down per frame
    UCHAR Act_type;    // 1 on the hand picked at spawn, else 0; some moves clear bit 7
    SHORT Base_dir;    // rest value of Set_dir
    SHORT Set_dirz;    // pitch offset added to the plant's Cdir_z
    UCHAR On_flg;      // only cleared at init
    UCHAR Hit_flg;     // set once the current swing needs no more hit checks
    UCHAR Col_flg;     // set by Em2f_move_color; EM_MAIN fades the colour once the plant's Die_cnt is nonzero
    UCHAR Sick_flg;    // set by Em2f_move_gas
    UCHAR Set60A;      // nonzero for a floor-hole ivy (Type low byte TYPE_2F_HOLE or more)
    UCHAR Rno2_stk;    // Routine_2 saved by Em2f_move_hole
    UCHAR Rno3_stk;    // Routine_3 saved by Em2f_move_hole
    UCHAR Em_keep;     // attack repeats left in Em2f_dmg_omake10
    UCHAR Cut_flg;     // follows Em_keep (not in EM2F_FREE); set by Em2f_dmg_cut, Iv_Jh_move then does nothing
} EM2F_FREE_R;

/*
    per-frame entry point of one ivy part; does nothing while STOP_EM is set.
    Counts down Damage_cnt and No_atck, runs the Routine_0 handler, fades the colour
    of a hand with Col_flg once its plant is dying, then does the object and scene
    collision checks

    pEm   enemy work
 */
VOID EM_MAIN(ENEMY_WORK* pEm);

/*
    post-motion callback (pTafter_func); runs Iv_Jh_move

    pEm   enemy work
 */
static VOID Em2f_after(ENEMY_WORK* pEm);

/*
    Routine_0 EM_R0_INIT: sets the hit box and a random motion frame, then by the Type low byte.
    0 creates a shadow, sets up the shared joint-blend arrays and clears
    Em2f_die_nml_cnt; below TYPE_2F_HOLE attaches a hand to its plant body; otherwise sets
    up a floor-hole ivy in move routine EM2F_R1_HOLE

    pEm   enemy work
    Kan   kan data
    Seq   sequence table
 */
static VOID Em2f_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Routine_0 EM_R0_MOVE: runs Em2f_Mv_dummy for Type low byte 0, else Em2f_Mv_move

    pEm   enemy work
    Kan   kan data
    Seq   sequence table
 */
static VOID Em2f_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    move handler of the Type 0 part; does nothing

    pEm   enemy work
    Kan   kan data
    Seq   sequence table
 */
static VOID Em2f_Mv_dummy(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs the Routine_1 move. Then, unless it is a floor-hole ivy and while the plant
    body's Hand_req is nonzero, calls Set_req with (Hand_req & 0x7F) - 1 if that
    differs from Routine_1 and Req_att selects this hand (equal to Hand_no when
    Hand_req bit 7 is set, else a bit in common with Att)

    pEm   enemy work
    Kan   kan data
    Seq   sequence table
 */
static VOID Em2f_Mv_move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    moves EM2F_R1_IDLE0..IDLE2: on entry returns Set_dir/Set_dirz to rest and starts motion
    Routine_1 at a frame offset by Hand_no; then plays it

    pEm   enemy work
    Kan   kan data
    Seq   sequence table
 */
static VOID Em2f_move_taiki(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    move EM2F_R1_ATTACK: runs the Routine_2 step and sets Hit_flg while the plant's
    target has DAMAGE_CNT_HOLD set

    pEm   enemy work
    Kan   kan data
    Seq   sequence table
 */
static VOID Em2f_move_atck(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    attack step RNO_INIT: sets a delay of Hand_no * 2 plus 1..4 updates

    pEm   enemy work
    Kan   kan data
    Seq   sequence table
 */
static VOID move_atck00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    attack step EM2F_ATCK_DELAY: when the delay ends, starts motion 4 and stores in Timer1 a
    swing heading 90 degrees to a side of the plant's (random side when Att is 3), plus the step
    of Goto00_ck toward the target (0, 0x100 or -0x100)

    pEm   enemy work
    Kan   kan data
    Seq   sequence table
 */
static VOID move_atck10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    attack step EM2F_ATCK_SWING: swings along Timer1 while sweeping Set_dirz, with a 5-damage
    hit check in the sequence's hit window; calls move_atck20_0 when the motion ends

    pEm   enemy work
    Kan   kan data
    Seq   sequence table
 */
static VOID move_atck20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    returns to idle move EM2F_R1_IDLE2 and clears Act_type bit 7, if Routine_0 is still
    EM_R0_MOVE

    pEm   enemy work
 */
static VOID move_atck20_0(ENEMY_WORK* pEm);

/*
    empty; not in move_atck_tbl

    pEm   enemy work
    Kan   kan data
    Seq   sequence table
 */
static VOID move_atck30(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    move EM2F_R1_NECK: points the hand at the bearing the target had on entry and lowers
    Set_dirz by random steps to -0x400 or below, holds there until the plant's
    Req_att is nonzero, then raises it to 0 or above and stays in this move; makes
    no hit check

    pEm   enemy work
    Kan   kan data
    Seq   sequence table
 */
static VOID Em2f_move_neck(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    move EM2F_R1_FLINCH: plays motion 5 at the rest direction, then returns to idle
    move EM2F_R1_IDLE2

    pEm   enemy work
    Kan   kan data
    Seq   sequence table
 */
static VOID Em2f_move_dmg(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    move EM2F_R1_COLOR: sets Col_flg, steps the motion once and clears Act_type bit 7; goes to
    move EM2F_R1_GAS if Sick_flg is set, else idle move EM2F_R1_IDLE2

    pEm   enemy work
    Kan   kan data
    Seq   sequence table
 */
static VOID Em2f_move_color(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    move EM2F_R1_IVYFALL: plays the current motion with Set_dirz held at 0x400

    pEm   enemy work
    Kan   kan data
    Seq   sequence table
 */
static VOID Em2f_move_ivyfall(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    move EM2F_R1_GAS: on entry sets Sick_flg and Set_dirz 0x400 and steps motion 0 once; the
    hand with Act_type 1 and no Col_flg goes to damage reaction EM2F_DMG_OMAKE (Em2f_dmg_omake)

    pEm   enemy work
    Kan   kan data
    Seq   sequence table
 */
static VOID Em2f_move_gas(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    move EM2F_R1_HOLE, floor-hole ivy: runs the idle or attack step and saves Routine_2/3. When
    Sce_free0 is 1 or ROOM_EF_04 is set, starts the fire death

    pEm   enemy work
    Kan   kan data
    Seq   sequence table
 */
static VOID Em2f_move_hole(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    floor-hole idle: plays motion 1 or 2; starts the attack when the player is
    within 2000 and No_atck is 0, except for TYPE_2F_HOLE_DEAD

    pEm   enemy work
    Kan   kan data
    Seq   sequence table
 */
static VOID Em2f_move_hole00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    floor-hole attack: plays motion 4 at heading 0x400, with a 1-damage hit check in
    the hit window; at its end returns to idle at heading 0x800 with a 30..45
    cooldown

    pEm   enemy work
    Kan   kan data
    Seq   sequence table
 */
static VOID Em2f_move_hole10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Routine_0 EM_R0_DAMAGE: runs the Em2f_dmg_tbl reaction for Routine_1

    pEm   enemy work
    Kan   kan data
    Seq   sequence table
 */
static VOID Em2f_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    reaction EM2F_DMG_DOWN: spins the vine while swinging Set_dirz out to 0x400 and back until
    part 2 reaches the plant's ground height, then finishes motion 1 and plays
    motion 3. The hand with Act_type 1 and no Col_flg goes on to EM2F_DMG_OMAKE with
    Em_keep 2; the others stay down

    pEm   enemy work
    Kan   kan data
    Seq   sequence table
 */
static VOID Em2f_dmg_down(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    reaction EM2F_DMG_FALL: bleeds and falls under gravity to the ground, then plays motion 2

    pEm   enemy work
    Kan   kan data
    Seq   sequence table
 */
static VOID Em2f_dmg_fall(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    reaction EM2F_DMG_OMAKE: runs the wait or attack step while Routine_2 is below
    EM2F_OMAKE_STOP. With
    Sick_flg set, a plant Hand_req of 7 returns the hand to Routine_0 EM_R0_MOVE and 0x45
    starts EM2F_DMG_H2SO4, both through Em2f_move_color

    pEm   enemy work
    Kan   kan data
    Seq   sequence table
 */
static VOID Em2f_dmg_omake(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    EM2F_DMG_OMAKE wait step: plays motion 3 after random pauses; starts the attack step
    when the plant's target is within 1000 and No_atck is 0

    pEm   enemy work
    Kan   kan data
    Seq   sequence table
 */
static VOID Em2f_dmg_omake00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    EM2F_DMG_OMAKE attack step: swings Set_dirz toward 0x800 with a 5-damage hit window
    and back. Em_keep then drops to 0 if Hit_flg is set (a hit, or a target that
    could not be damaged), else counts down; while nonzero it returns to the wait
    step with a 60 cooldown, else stops (EM2F_OMAKE_STOP)

    pEm   enemy work
    Kan   kan data
    Seq   sequence table
 */
static VOID Em2f_dmg_omake10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    reaction EM2F_DMG_OKI: lowers Set_dirz from 0x400 to 0, then returns to
    Routine_0 EM_R0_MOVE, move EM2F_R1_IDLE0

    pEm   enemy work
    Kan   kan data
    Seq   sequence table
 */
static VOID Em2f_dmg_oki(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    reaction EM2F_DMG_H2SO4, acid: tints the three parts, bleeds and shrinks Size from 0x1000 to
    0xA00, then sets the parts up for Parts_ryu (PARTS_BE_RYU)

    pEm   enemy work
    Kan   kan data
    Seq   sequence table
 */
static VOID Em2f_dmg_H2SO4(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    reaction EM2F_DMG_CUT, cut: sets Cut_flg and turns the three parts into flying pieces
    (PARTS_BE_BIT1, PARTS_BE_BOMB, PARTS_BE_KEEP_WORKM), tinted and bleeding

    pEm   enemy work
    Kan   kan data
    Seq   sequence table
 */
static VOID Em2f_dmg_cut(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Routine_0 EM_R0_DIE: for a floor-hole ivy only, runs em2f_die_tbl for Routine_1 - 1

    pEm   enemy work
    Kan   kan data
    Seq   sequence table
 */
static VOID Em2f_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    non-fire death, the ivy survives: sets Life to 1, counts the call (see
    Em2f_die_nml_cnt), restores move routine EM2F_R1_HOLE with the saved Routine_2/3 and runs it

    pEm   enemy work
    Kan   kan data
    Seq   sequence table
 */
static VOID Em2f_Die_nml(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    fire death: sets the death flag and ROOM_EF_04, sounding only if the bit was
    clear; shrinks Size to 0 while fading and bleeding every 12 updates, then
    enters Routine_0 EM_R0_DEAD

    pEm   enemy work
    Kan   kan data
    Seq   sequence table
 */
static VOID Em2f_Die_fire(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Routine_0 EM_R0_SCENARIO: empty

    pEm   enemy work
    Kan   kan data
    Seq   sequence table
 */
static VOID Em2f_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Routine_0 EM_R0_DEAD: sets Type bits EM_TYPE_SCE_FLG | TYPE_2F_BIT10

    pEm   enemy work
    Kan   kan data
    Seq   sequence table
 */
static VOID Em2f_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    copies the world position of a part into pSv and returns the part

    pTg   enemy work owning the part
    pSv   receives the part position
    no    part index
 */
static PARTS_W* Get_parts_pos(ENEMY_WORK* pTg, SVECTOR* pSv, ULONG no);

/*
    puts the hand at plant body part (Type low byte - TYPE_2F_PART_OFS) and sets its angles from the
    plant's plus Set_dir/Set_dirz

    pEm    enemy work
    mode   nonzero also adds the part's own angles
 */
static VOID On_Ivyparts(ENEMY_WORK* pEm, ULONG mode);

/*
    hit test of parts 1 and 2 against the player or sub-player while its Life is not
    negative: on the same floor within 700, takes dmg damage and plays a hit
    sound. Life-down result 0 or 1 puts the target in the damage routine (1 also
    sets ROOM_EF_05), 2 in the death routine

    pEm       enemy work
    pl        0 player, nonzero sub-player
    dmg       damage taken
    returns   -1 target has DAMAGE_CNT_HOLD set (no damage), 1 hit, 0 no hit
 */
static LONG hit_ck_main(ENEMY_WORK* pEm, LONG pl, SHORT dmg);

/*
    runs hit_ck_main on the player, then on the sub-player if STAT_SUB_PLAYER is set

    pEm       enemy work
    dmg       damage taken
    returns   first nonzero hit_ck_main result, else 0
 */
static LONG Atck_hit_ck(ENEMY_WORK* pEm, SHORT dmg);

/*
    puts pPl into the damage routine, sets DAMAGE_CNT_HOLD and vibrates the pad

    pPl   player or sub-player
    dir   damage direction, stored in Routine_1
 */
static VOID Em2f_Pl_to_dmg(PLAYER_WORK* pPl, UCHAR dir);

/*
    puts pPl into the death routine

    pPl   player or sub-player
 */
static VOID Em2f_Pl_to_die(PLAYER_WORK* pPl);

/*
    without bit 0x40 switches to move routine req; with it, to damage reaction req & 0xF

    pEm   enemy work
    req   move routine, or 0x40 plus damage reaction
 */
static VOID Set_req(ENEMY_WORK* pEm, UCHAR req);

/*
    steps each colour channel of the three parts' Poly_rgb one toward 0; clears the
    top byte

    pEm   enemy work
 */
static VOID Pcolor_dec(ENEMY_WORK* pEm);

/*
    spawns the blood_id_tbl[type] effect on the matrix of part parts

    pEm     enemy work
    parts   part index the effect attaches to
    type    blood_id_tbl index 0..5
 */
static VOID Set_blood(ENEMY_WORK* pEm, UCHAR parts, UCHAR type);

/*
    sets up the Iv_jh0 and Iv_jh1 joint-blend arrays at Mem_top

    pEm       enemy work
    Mem_top   free work address to build the arrays at
    returns   next free address
 */
static ULONG Iv_Jh_init(ENEMY_WORK* pEm, ULONG Mem_top);

/*
    unless Cut_flg is set, blends the joint vertices and queues the mesh for drawing

    pEm   enemy work
 */
static VOID Iv_Jh_move(ENEMY_WORK* pEm);

#endif      // EM2F_H
