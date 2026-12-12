/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\EM2D.H
 */
#ifndef EM2D_H
#define EM2D_H

#include "TYPES.H"

#include "EM_SUB.H"

#define EM_FREE_AREA(pEm) ((UCHAR*)&(pEm)->Free[1])    // EM2d_FREE work area, 4 bytes into ENEMY_WORK.Free

// entry names; OVL_30 selects the second copy of this overlay
#ifdef OVL_30
#define EM_MAIN         Em22d
#define PLDIE_EM        Pldie_Em22d
#define PLDAMEGE_EM     Pldamege_Em22d
#else
#define EM_MAIN         Em12d
#define PLDIE_EM        Pldie_Em12d
#define PLDAMEGE_EM     Pldamege_Em12d
#endif

typedef struct EM2d_FREE
{
    SHORT Dir_y;        // spawn facing; the hand returns to it and turns at most 0x180 away from it
    LONG Pos_x;         // spawn position x, restored when the hand comes out
    LONG Pos_z;         // spawn position z
    SHORT Se_first;     // 0 until the hand first comes out (that time plays no sound), then 1
} EM2d_FREE;

/*
    per-frame update: steers toward the player (Root_ck). unless STOP_EM is set it
    counts down G.Room_enemy_flg and the sound cooldown (hands with Type bit 4
    only), runs the Routine_0 handler and pushes the work out of other enemies
    (Oba_ck_em)

    pEm  enemy work
 */
VOID EM_MAIN(ENEMY_WORK* pEm);

/*
    Routine_0 case 0: sets Routine_0 to 1, registers the player-damage handler,
    saves the spawn position and facing, sets Life 250 and a wait of 0-15 in
    Timer0. Type bit 0 picks the hand that is used; the other hand's parts are
    disabled and the used one is hidden. clears G.Room_enemy_flg and the sound
    cooldown, sets the attack box, first motion and shadow

    pEm  enemy work
    Kan  joint (Kan) table pointer, pEm->pKan_t_ptr
    Seq  sequence table pointer, pEm->pSeq_t_ptr
 */
static VOID Em2d_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Routine_0 case 1: runs the Move_type handler picked by Type bit 0

    pEm  enemy work
    Kan  joint (Kan) table pointer, pEm->pKan_t_ptr
    Seq  sequence table pointer, pEm->pSeq_t_ptr
 */
static VOID Em2d_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Type bit 0 clear: runs the Routine_1 branch check, then the move handler for
    the Routine_1 that results

    pEm  enemy work
    Kan  joint (Kan) table pointer, pEm->pKan_t_ptr
    Seq  sequence table pointer, pEm->pSeq_t_ptr
 */
static VOID Em2d_Move_type00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Type bit 0 set: same as Em2d_Move_type00; its tables hold the same handlers

    pEm  enemy work
    Kan  joint (Kan) table pointer, pEm->pKan_t_ptr
    Seq  sequence table pointer, pEm->pSeq_t_ptr
 */
static VOID Em2d_Move_type01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    hidden hand, branch check: from Routine_2 2 on, a player within 2500 and
    0x400 of the facing brings the hand out at the saved position in routine 1.
    otherwise, in Routine_2 2, a player within 3000 and 0x2F8 starts the
    coming-out motion (Routine_2 3). both show the hand and clear Damage_cnt;
    after the first time they play sound 4 if its cooldown is over and restart
    it at 60

    pEm  enemy work
 */
static VOID Em2d_mv00_br(ENEMY_WORK* pEm);

/*
    hidden hand: moves 400 back from the saved position, waits Timer0 frames,
    then idles in Routine_2 2. Routine_2 3 plays the coming-out motion, moving
    forward 50 a frame for its first frames, then goes to routine 1

    pEm  enemy work
    Kan  joint (Kan) table pointer, pEm->pKan_t_ptr
    Seq  sequence table pointer, pEm->pSeq_t_ptr
 */
static VOID Em2d_mv00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    reaching branch check: goes to routine 3 when the used hand's third part is
    within 900 of the player

    pEm  enemy work
 */
static VOID Em2d_mv01_br(ENEMY_WORK* pEm);

/*
    reaching: plays motion 1 or 2 (sometimes with sound 0 or 1) and turns toward
    the player, within 0x180 either side of the spawn facing; goes to routine 5
    when a timer of 60-91 frames runs out

    pEm  enemy work
    Kan  joint (Kan) table pointer, pEm->pKan_t_ptr
    Seq  sequence table pointer, pEm->pSeq_t_ptr
 */
static VOID Em2d_mv01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    routine 2 branch check: empty

    pEm  enemy work
 */
static VOID Em2d_mv02_br(ENEMY_WORK* pEm);

/*
    routine 2: empty

    pEm  enemy work
    Kan  not used
    Seq  not used
 */
static VOID Em2d_mv02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    grab branch check: from motion frame 5, with G.Room_enemy_flg zero, when the
    hand is within 600 of the player: grabs (routine 4, sets the player's
    Damage_cnt bit 7), or goes to routine 6 if that bit was already set

    pEm  enemy work
 */
static VOID Em2d_mv03_br(ENEMY_WORK* pEm);

/*
    grabbing: plays motion 3 while turning toward the player; goes to routine 5
    when the motion ends

    pEm  enemy work
    Kan  joint (Kan) table pointer, pEm->pKan_t_ptr
    Seq  sequence table pointer, pEm->pSeq_t_ptr
 */
static VOID Em2d_mv03(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    routine 4 branch check: empty

    pEm  enemy work
 */
static VOID Em2d_mv04_br(ENEMY_WORK* pEm);

/*
    holding the player: moves the player to the hand and sets its Routine_0 to 5
    with this enemy's sub1 motions; vibrates, and on each motion loop vibrates
    again and plays sound 5 or 7. Timer1 starts at 150 and drops by 1, or 3 on
    struggle input; below 0 the player is released (Routine_2 2),
    G.Room_enemy_flg is set to 120 and the enemy goes to routine 5

    pEm  enemy work
    Kan  joint (Kan) table pointer, pEm->pKan_t_ptr
    Seq  sequence table pointer, pEm->pSeq_t_ptr
 */
static VOID Em2d_mv04(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    routine 5 branch check: empty

    pEm  enemy work
 */
static VOID Em2d_mv05_br(ENEMY_WORK* pEm);

/*
    withdrawing: plays sound 6 and motion 4 while moving backwards; when the
    motion ends hides the hand, sets Life to -1 and goes to routine 7

    pEm  enemy work
    Kan  joint (Kan) table pointer, pEm->pKan_t_ptr
    Seq  sequence table pointer, pEm->pSeq_t_ptr
 */
static VOID Em2d_mv05(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    routine 6 branch check: empty

    pEm  enemy work
 */
static VOID Em2d_mv06_br(ENEMY_WORK* pEm);

/*
    grab refused: plays motion 5 until the player's Damage_cnt bit 7 clears,
    then returns to routine 1

    pEm  enemy work
    Kan  joint (Kan) table pointer, pEm->pKan_t_ptr
    Seq  sequence table pointer, pEm->pSeq_t_ptr
 */
static VOID Em2d_mv06(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    routine 7 branch check: empty

    pEm  enemy work
 */
static VOID Em2d_mv07_br(ENEMY_WORK* pEm);

/*
    routine 7: empty, the hand does nothing once withdrawn

    pEm  enemy work
    Kan  not used
    Seq  not used
 */
static VOID Em2d_mv07(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Routine_0 case 2: runs the Em2d_dm handler for Damage_no; entries 2, 5 and 8
    are null

    pEm  enemy work
    Kan  joint (Kan) table pointer, pEm->pKan_t_ptr
    Seq  sequence table pointer, pEm->pSeq_t_ptr
 */
static VOID Em2d_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    hit reaction: sets Damage_cnt bit 7, goes to routine 5 (withdraw) and plays
    sound 2 or 3

    pEm  enemy work
    Kan  not used
    Seq  not used
 */
static VOID Em2d_dm00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Routine_0 case 3: runs the Em2d_die handler for Damage_no; entries 2, 5 and 8
    are null

    pEm  enemy work
    Kan  joint (Kan) table pointer, pEm->pKan_t_ptr
    Seq  sequence table pointer, pEm->pSeq_t_ptr
 */
static VOID Em2d_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    lethal hit: spawns an effect on the hand, restores Life to 250, sets
    Damage_cnt bit 7, goes to routine 5 (withdraw) and plays sound 2 or 3

    pEm  enemy work
    Kan  not used
    Seq  not used
 */
static VOID Em2d_die00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Routine_0 case 4: calls the Em2d_sce entry for Routine_1; the table is empty

    pEm  enemy work
    Kan  joint (Kan) table pointer, pEm->pKan_t_ptr
    Seq  sequence table pointer, pEm->pSeq_t_ptr
 */
static VOID Em2d_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    scenario routine: empty

    pEm  enemy work
    Kan  not used
    Seq  not used
 */
static VOID Em2d_sce00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Routine_0 case 7: empty

    pEm  enemy work
    Kan  not used
    Seq  not used
 */
static VOID Em2d_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player death handler: calls the Pldie_Em2d_tbl entry for Routine_1; the table
    is empty

    pEm  enemy work
    Kan  joint (Kan) table pointer, pEm->pKan_t_ptr
    Seq  sequence table pointer, pEm->pSeq_t_ptr
 */
VOID PLDIE_EM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    shows or hides the seven parts of a hand; showing also clears EM_BE_DYING
    and hiding sets it

    pEm     enemy work
    L_r     hand, 0 or 1 (row of P_hand)
    On_off  nonzero shows the hand, 0 hides it
 */
static VOID Hand_display(ENEMY_WORK* pEm, UCHAR L_r, UCHAR On_off);

/*
    player damage handler while grabbed: calls the Pldamage_Em2d_tbl entry for
    the player's Routine_1

    pEm  player work
    Kan  joint (Kan) table pointer, pEm->pKan_t_ptr
    Seq  sequence table pointer, pEm->pSeq_t_ptr
 */
VOID PLDAMEGE_EM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    grabbed player: plays motion 0 with one of two sounds, first snapping the
    facing onto the line to the grabber (toward it, or away if the two faced
    within a quarter turn of each other). Routine_2 2, set by the grabber, plays
    the release motion, then the player returns to routine 1 and Damage_cnt bit 7
    is cleared

    pEm  player work
    Kan  joint (Kan) table pointer, pEm->pKan_t_ptr
    Seq  sequence table pointer, pEm->pSeq_t_ptr
 */
static VOID Em2d_pldm00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

#endif      // EM2D_H
