/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\EM2D.H
 */
#ifndef EM2D_H
#define EM2D_H

#include "DEF\TYPES.H"
#include "MAIN.H"
#include "EM_SUB.H"

// this overlay's own Free[] area starts 4 bytes into the shared ENEMY_WORK.Free
#define EM_FREE_AREA(pEm) ((UCHAR*)&(pEm)->Free[1])

#ifdef OVL_30
#define EM_MAIN         Em22d
#define PLDIE_EM        Pldie_Em22d
#define PLDAMEGE_EM     Pldamege_Em22d
#else
#define EM_MAIN         Em12d
#define PLDIE_EM        Pldie_Em12d
#define PLDAMEGE_EM     Pldamege_Em12d
#endif

// ---- functions owned by other translation units ----
extern ULONG Joint_move();                                      // declared without a parameter list; steps the motion, nonzero when it ends
extern VOID Pad_vib_set0(LONG Time, LONG Attr);                 // queues a small-motor vibration; Attr is the start delay
extern VOID Pad_vib_set1(LONG Time, LONG Power, LONG Attr);     // queues a large-motor vibration at Power; Attr is the start delay
extern VOID Pad_vib_fade_set(LONG Time, LONG Pow_st, LONG Pow_ed, LONG Attr); // queues a large-motor fade from Pow_st to Pow_ed; Attr is the start delay

// ---- functions of EM2D.C ----

/*
    per-frame entry: sets the route point toward the player (Root_ck); then,
    unless G.Stop_flg bit 29 is set, counts down G.Room_enemy_flg and the
    sound cooldown (only for works with Type bit 4), runs the Routine_0
    handler and pushes the work out of other enemies (Oba_ck_em)
 */
VOID EM_MAIN(ENEMY_WORK* pEm);

/*
    sets Routine_0 to 1, registers the player-damage handler, saves the spawn
    position and facing, picks a wait of 0-15 in Timer0, sets Life to 250,
    disables one hand's parts and hides the other (Type bit 0 picks which hand
    is used), clears G.Room_enemy_flg and the sound cooldown, and sets up the
    attack box, first motion and shadow
 */
static VOID Em2d_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs the Move_type handler picked by Type bit 0
 */
static VOID Em2d_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs the Routine_1 branch check, then the move handler for the Routine_1
    that results (Type bit 0 clear)
 */
static VOID Em2d_Move_type00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    as Em2d_Move_type00, for Type bit 0 set; its tables hold the same
    handlers
 */
static VOID Em2d_Move_type01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    from Routine_2 2 on, a player within 2500 and 0x400 of the facing brings
    the hand out at the saved position in routine 1; otherwise, in Routine_2
    2, a player within 3000 and 0x2F8 starts the coming-out motion
    (Routine_2 3). both show the hand and clear Damage_cnt; except the first
    time, they play sound 4 if its cooldown is over and restart it at 60
 */
static VOID Em2d_mv00_br(ENEMY_WORK* pEm);

/*
    waiting routine: moves 400 back from the saved position, waits Timer0
    frames, then idles in Routine_2 2. Routine_2 3 plays the motion, moving
    forward 50 a frame for its first frames, then goes to routine 1
 */
static VOID Em2d_mv00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    switches to routine 3 when the used hand's third part is within 900 of the
    player
 */
static VOID Em2d_mv01_br(ENEMY_WORK* pEm);

/*
    plays motion 1 or 2 (sometimes with sound 0 or 1) and turns toward the
    player, limited to 0x180 either side of the spawn facing; switches to
    routine 5 when a timer of 60-91 frames runs out
 */
static VOID Em2d_mv01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty
 */
static VOID Em2d_mv02_br(ENEMY_WORK* pEm);

/*
    empty
 */
static VOID Em2d_mv02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    from motion frame 5, with G.Room_enemy_flg zero, when the hand is within
    600 of the player: grabs (routine 4, sets the player's Damage_cnt bit 7),
    or goes to routine 6 if that bit was already set
 */
static VOID Em2d_mv03_br(ENEMY_WORK* pEm);

/*
    plays motion 3 while turning toward the player; switches to routine 5
    when the motion ends
 */
static VOID Em2d_mv03(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty
 */
static VOID Em2d_mv04_br(ENEMY_WORK* pEm);

/*
    grab: moves the player to the hand and sets its Routine_0 to 5 with this
    enemy's sub1 motions; vibrates, and on each motion loop vibrates again and
    plays sound 5 or 7.
    Timer1 starts at 150 and drops by 1, or 3 on struggle input; below 0 the
    player is released (Routine_2 2), G.Room_enemy_flg is set to 120 and the
    enemy goes to routine 5
 */
static VOID Em2d_mv04(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty
 */
static VOID Em2d_mv05_br(ENEMY_WORK* pEm);

/*
    withdraws: plays sound 6 and motion 4 while moving backwards; when the
    motion ends hides the hand, sets Life to -1 and goes to routine 7
 */
static VOID Em2d_mv05(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty
 */
static VOID Em2d_mv06_br(ENEMY_WORK* pEm);

/*
    plays motion 5 until the player's Damage_cnt bit 7 clears, then returns
    to routine 1
 */
static VOID Em2d_mv06(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty
 */
static VOID Em2d_mv07_br(ENEMY_WORK* pEm);

/*
    empty: the hand does nothing once in routine 7
 */
static VOID Em2d_mv07(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs the Em2d_dm handler for Damage_no; entries 2, 5 and 8 are null
 */
static VOID Em2d_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    sets Damage_cnt bit 7, switches to routine 5 (withdraw) and plays sound 2
    or 3
 */
static VOID Em2d_dm00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs the Em2d_die handler for Damage_no; entries 2, 5 and 8 are null
 */
static VOID Em2d_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    spawns an effect on the hand, restores Life to 250, sets Damage_cnt bit 7,
    switches to routine 5 (withdraw) and plays sound 2 or 3
 */
static VOID Em2d_die00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    calls the Em2d_sce entry for Routine_1; the table is empty
 */
static VOID Em2d_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty
 */
static VOID Em2d_sce00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty: Routine_0 7 does nothing
 */
static VOID Em2d_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    calls the Pldie_Em2d_tbl entry for Routine_1; the table is empty
 */
VOID PLDIE_EM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    shows (On_off nonzero) or hides the seven parts of hand L_r; showing also
    clears pEm->Be_flg bit 1 and hiding sets it
 */
static VOID Hand_display(ENEMY_WORK* pEm, UCHAR L_r, UCHAR On_off);

/*
    player-side handler while grabbed (pEm is the player work): runs the
    Pldamage_Em2d_tbl entry for Routine_1
 */
VOID PLDAMEGE_EM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    grabbed player: plays motion 0 with one of two sounds, first snapping the
    facing onto the line to the grabber (toward it, or away if the two faced
    within a quarter turn of each other). Routine_2 2 (set by the grabber)
    plays the release motion, then
    the player returns to routine 1 and Damage_cnt bit 7 is cleared
 */
static VOID Em2d_pldm00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

#endif // EM2D_H
