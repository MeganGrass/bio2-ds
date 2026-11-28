/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\EM2F.H
 */
#ifndef EM2F_H
#define EM2F_H

#include "DEF\TYPES.H"
#include "MAIN.H"
#include "SPL.H"

// same layout as EM2F_FREE, with one added byte at offset 0x18 from ENEMY_FREE
typedef struct
{
    UCHAR Hand_no;     // this hand/vine's slot index
    UCHAR Att;         // bits from the plant's hand table: matched against Req_att; bit 1 and bit 0 pick the swing side and sweep sign
    SHORT Set_fx;      // offset x; On_Ivyparts rotates it but discards the result
    SHORT Set_fy;      // offset y, likewise
    SHORT Set_fz;      // offset z, likewise
    SHORT Set_dir;     // heading offset added to the plant body's Cdir_y
    UCHAR No_atck;     // attack-cooldown counter
    UCHAR Act_type;    // 1 on the hand the plant picked at spawn, else 0; bit 7 is cleared by some moves
    SHORT Base_dir;    // rest value for Set_dir
    SHORT Set_dirz;    // pitch offset added to the plant body's Cdir_z
    UCHAR On_flg;      // only cleared at init
    UCHAR Hit_flg;     // set once the current swing needs no more hit checks
    UCHAR Col_flg;     // set by Em2f_move_color; EM_MAIN then fades the colour once the plant's Die_cnt is nonzero
    UCHAR Sick_flg;    // set by Em2f_move_gas
    UCHAR Set60A;      // nonzero for a floor-hole ivy (Type low byte 0x20 or more)
    UCHAR Rno2_stk;    // Routine_2 saved by Em2f_move_hole
    UCHAR Rno3_stk;    // Routine_3 saved by Em2f_move_hole
    UCHAR Em_keep;     // attack repeats left in Em2f_dmg_omake10
    UCHAR Cut_flg;   // set by Em2f_dmg_cut; Iv_Jh_move then does nothing
} EM2F_FREE_R;


#ifdef OVL_32
#define EM_MAIN Em22f
#else
#define EM_MAIN Em12f
#endif

#define Direction_ck ((SHORT (*)(SHORT, SHORT, SHORT, SHORT))Direction_ck) // takes/returns 16-bit values here, unlike EM_SUB.H's declaration

extern VOID Em_seq_sound(ENEMY_WORK* pEm); // plays the sound flagged in the current sequence word
extern VOID Em_dead_flg_on(ENEMY_WORK* pEm); // sets this enemy's saved death flag
extern ULONG Esp_call(); // spawns an effect
extern ULONG Jh_set(); // sets up one JH_HEAD's blend arrays at Mem_top, returns the next free address
extern VOID MulJh(); // blends the vertices and normals of one JH_HEAD
extern VOID Aida_Jh_sort(); // queues the part 0 mesh for drawing
extern LONG Goto00_ck(ENEMY_WORK* pEm, LONG Vec_x, LONG Vec_z, SHORT Add_dir); // turn step toward a position: 0, Add_dir or -Add_dir
extern UCHAR Rnd(VOID); // pseudo-random byte
extern ULONG Joint_move(ENEMY_WORK* pEm, ULONG Kan_t_ptr, ULONG Seq_t_ptr, ULONG Late_flg); // advances the joint/sequence animation
extern VOID Sca_ck_em(ENEMY_WORK* pEm, ULONG Sc_id); // collision against the room's SCA data
extern VOID Kage_work_set(ULONG* pK, ULONG Off, ULONG Half, ULONG Color, VECTOR* pPos); // claims and sets up a shadow slot
extern VOID Oba_ck_em(ENEMY_WORK* pEm); // pushes this enemy out of other live enemies
extern VOID Pad_vib_set0(); // queues a small-motor vibration: (time, delay)
extern VOID Pad_vib_set1(); // queues a large-motor vibration: (time, power, delay)
extern VOID Flg_on(); // sets a bit in a flag array

/*
    per-frame entry point of one ivy; does nothing while G.Stop_flg bit 29
    is set. counts down the timers, dispatches Routine_0, fades a hand with
    Col_flg once its plant is dying, and does the collision checks
 */
VOID EM_MAIN(ENEMY_WORK* pEm);

/*
    post-motion callback (pTafter_func): runs Iv_Jh_move
 */
static VOID Em2f_after(ENEMY_WORK* pEm);

/*
    Routine_0 = 0: sets the hit box and a random motion frame, then by the
    Type low byte: 0 creates a shadow, sets up the shared joint-blend arrays
    and clears Em2f_die_nml_cnt; below 0x20 attaches a hand to its plant
    body; otherwise sets up a floor-hole ivy in move routine 9
 */
static VOID Em2f_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Routine_0 = 1: runs Em2f_Mv_dummy for Type low byte 0, else
    Em2f_Mv_move
 */
static VOID Em2f_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    move handler of the Type 0 part: empty
 */
static VOID Em2f_Mv_dummy(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs the Routine_1 move. then, unless it is a floor-hole ivy and while
    the plant body's Hand_req is nonzero, passes (Hand_req & 0x7F) - 1 to
    Set_req if Routine_1 differs from it and Req_att selects the hand (equal
    to Hand_no when Hand_req bit 7 is set, else a bit in common with Att)
 */
static VOID Em2f_Mv_move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    moves 0..2, idle: on entry returns Set_dir/Set_dirz to rest and starts
    motion Routine_1 at a frame offset by Hand_no; then plays it
 */
static VOID Em2f_move_taiki(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    move 3, attack: runs the Routine_2 step, and sets Hit_flg while the
    plant's target has Damage_cnt bit 7
 */
static VOID Em2f_move_atck(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    attack step 0: sets a delay of Hand_no * 2 plus 1..4 updates
 */
static VOID move_atck00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    attack step 1: when the delay ends, starts motion 4 and stores in Timer1
    a swing heading 90 degrees to a side of the plant's (random side when Att
    is 3), plus Goto00_ck's step of 0, 0x100 or -0x100. that step compares
    the target's bearing with the hand's current Cdir_y, not with Timer1
 */
static VOID move_atck10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    attack step 2: swings along Timer1 while sweeping Set_dirz, checking for
    a 5-damage hit in the sequence's hit window; calls move_atck20_0 when
    the motion ends
 */
static VOID move_atck20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    if Routine_0 is still 1, returns to idle move 2 and clears Act_type
    bit 7
 */
static VOID move_atck20_0(ENEMY_WORK* pEm);

/*
    empty and not in move_atck_tbl
 */
static VOID move_atck30(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    move 4: points the hand at the bearing the target had on entry and lowers
    Set_dirz by random steps to -0x400 or below, holds there until the
    plant's Req_att is nonzero, then raises it to 0 or above and stays in
    this move; makes no hit check
 */
static VOID Em2f_move_neck(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    move 5: plays motion 5 at the rest direction, then returns to idle move 2
 */
static VOID Em2f_move_dmg(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    move 6: sets Col_flg and goes straight on to move 8 if Sick_flg is set,
    else idle move 2
 */
static VOID Em2f_move_color(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    move 7: plays the current motion with Set_dirz held at 0x400
 */
static VOID Em2f_move_ivyfall(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    move 8: on entry sets Sick_flg, holds Set_dirz at 0x400 and steps motion
    0 once; the hand with Act_type 1 and no Col_flg goes to damage reaction 2
    (Em2f_dmg_omake)
 */
static VOID Em2f_move_gas(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    move 9, floor-hole ivy: runs the idle or attack step and saves
    Routine_2/3. when Sce_free0 is 1 or Room_enemy_flg bit 0x10 is set,
    starts the fire death
 */
static VOID Em2f_move_hole(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    floor-hole idle: plays motion 1 or 2; starts the attack when the player
    is within 2000 and No_atck is 0, except for Type 0x2021. declared without
    a prototype and called with no arguments, so pEm, Kan and Seq are what
    is left in the argument registers from Em2f_move_hole
 */
static VOID Em2f_move_hole00();

/*
    floor-hole attack: plays motion 4 at heading 0x400, checking for a
    1-damage hit; at its end returns to idle at heading 0x800 with a 30..45
    cooldown. declared without a prototype and called with pEm only, so Kan
    and Seq are what is left in the argument registers
 */
static VOID Em2f_move_hole10();

/*
    Routine_0 = 2: runs the Em2f_dmg_tbl reaction for Routine_1
 */
static VOID Em2f_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    reaction 0: spins the vine while swinging Set_dirz out to 0x400 and back
    until part 2 reaches the plant's ground height, then finishes motion 1
    and plays motion 3; the hand with Act_type 1 and no Col_flg goes on to
    reaction 2 with Em_keep 2, others stay down
 */
static VOID Em2f_dmg_down(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    reaction 1: bleeds and falls under gravity to the ground, then plays
    motion 2
 */
static VOID Em2f_dmg_fall(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    reaction 2: runs the wait or attack step while Routine_2 is below 2; with
    Sick_flg set, Hand_req 7 returns the hand to Routine_0 = 1 and Hand_req
    0x45 starts reaction 4, both through Em2f_move_color
 */
static VOID Em2f_dmg_omake(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    reaction 2 wait step: plays motion 3 after random pauses; starts the
    attack step when the plant's target is within 1000 and No_atck is 0
 */
static VOID Em2f_dmg_omake00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    reaction 2 attack step: swings Set_dirz toward 0x800 with a 5-damage hit
    window and back. Em_keep then drops to 0 if Hit_flg is set (a hit, or a
    target that could not be damaged), else counts down; while nonzero it
    returns to the wait step with a 60 cooldown, else stops (Routine_2 = 2)
 */
static VOID Em2f_dmg_omake10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    reaction 3: lowers Set_dirz from 0x400 to 0, then returns to move
    routine 0
 */
static VOID Em2f_dmg_oki(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    reaction 4, acid: tints the three parts, bleeds and shrinks Size from
    0x1000 to 0xA00, then sets the parts up for Parts_ryu (Be_flg 0x10)
 */
static VOID Em2f_dmg_H2SO4(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    reaction 5, cut: sets Cut_flg and turns the three parts into
    flying pieces (Be_flg 0x4A), tinted and bleeding
 */
static VOID Em2f_dmg_cut(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Routine_0 = 3: for a floor-hole ivy only, runs em2f_die_tbl for
    Routine_1 - 1
 */
static VOID Em2f_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    non-fire death: the ivy survives. sets Life to 1, counts the call (see
    Em2f_die_nml_cnt), restores move routine 9 with the saved Routine_2/3
    and runs it
 */
static VOID Em2f_Die_nml(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    fire death: sets the death flag and Room_enemy_flg bit 0x10, sounding
    only if the bit was clear; shrinks Size to 0 while fading and bleeding
    every 12 updates, then enters Routine_0 = 7
 */
static VOID Em2f_Die_fire(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Routine_0 = 4: empty
 */
static VOID Em2f_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Routine_0 = 7: sets Type bits 0x4400
 */
static VOID Em2f_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    copies the world position of pTg's part no into pSv and returns the part
 */
static PARTS_W* Get_parts_pos(ENEMY_WORK* pTg, SVECTOR* pSv, ULONG no);

/*
    puts the hand at plant body part (Type low byte - 1) and sets its angles
    from the plant's plus Set_dir/Set_dirz; a nonzero mode also adds the
    part's angles
 */
static VOID On_Ivyparts(ENEMY_WORK* pEm, ULONG mode);

/*
    hit test of parts 1 and 2 against the player (pl = 0) or sub-player, while
    its Life is not negative: on the same floor within 700, returns -1 if the
    target has Damage_cnt bit 7; else takes dmg in mode 1, plays a sound and
    returns 1. life-down result 0 or 1 starts the damage reaction (1 also sets
    Room_enemy_flg bit 0x20) and 2 the death routine, which Pl_life_down
    does not return in mode 1. returns 0 for no hit
 */
static LONG hit_ck_main(ENEMY_WORK* pEm, LONG pl, SHORT dmg);

/*
    hit_ck_main on the player, then on the sub-player if STAT_SUB_PLAYER is
    set; returns the first nonzero result, else 0
 */
static LONG Atck_hit_ck(ENEMY_WORK* pEm, SHORT dmg);

/*
    puts pPl into routine 2 with Routine_1 = dir, sets Damage_cnt bit 7 and
    vibrates the pad
 */
static VOID Em2f_Pl_to_dmg(PLAYER_WORK* pPl, UCHAR dir);

/*
    puts pPl into routine 3, the death routine
 */
static VOID Em2f_Pl_to_die(PLAYER_WORK* pPl);

/*
    without bit 0x40, switches to move routine req; with it, to damage
    reaction req & 0xF
 */
static VOID Set_req(ENEMY_WORK* pEm, UCHAR req);

/*
    steps each colour channel of the three parts' Poly_rgb one toward 0; the
    top byte is cleared
 */
static VOID Pcolor_dec(ENEMY_WORK* pEm);

/*
    spawns the blood_id_tbl[type] effect on the matrix of part parts
 */
static VOID Set_blood(ENEMY_WORK* pEm, UCHAR parts, UCHAR type);

/*
    sets up the Iv_jh0 and Iv_jh1 joint-blend arrays at Mem_top; returns the
    next free address
 */
static ULONG Iv_Jh_init(ENEMY_WORK* pEm, ULONG Mem_top);

/*
    unless Cut_flg is set, blends the joint vertices and queues the mesh for
    drawing
 */
static VOID Iv_Jh_move(ENEMY_WORK* pEm);

#endif // EM2F_H
