/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\EM30.H
 */
#ifndef EM30_H
#define EM30_H

#include "DEF\TYPES.H"
#include "MAIN.H"
#include "EM_SUB.H"
#include "PLAYER.H"
#include "ROOM.H"
#include "OMA.H"
#include "SCA.H"
#include "DEF\FLAG.H"

// EM_SUB.H declares Rnd returning UCHAR; this overlay calls it unmasked
#define Rnd()    (((INT (*)())Rnd)())

// bits of PARTS_W.Be_flg (JOINT.H)

// ko_joint_trans2 (JOINT.C) scales the part by Size_x/y/z. Em30_Init sets it on the shrunk
// start-up parts and on parts 17 and 18 for Type 2; Em30_mv09 clears it once a part's Size_z
// passes 0x1000
#define EM30_PARTS_BE_SHELL_CLOSED    (1UL << 10)

// ko_joint_trans2 does not draw the part while set. used to hide all but parts 4-6 and 10-15
// (Em30_mv0a, Em30_mv0c), all 16 main parts (Type 5), and parts 16 and 18
#define EM30_PARTS_BE_STOWED          (1UL << 14)

#ifdef OVL_33
#define EM_MAIN        Em230
#define PLDAMEGE_EM    Pldamege_Em230
#define PLDIE_EM       Pldie_Em230
#else
#define EM_MAIN        Em130
#define PLDAMEGE_EM    Pldamege_Em130
#define PLDIE_EM       Pldie_Em130
#endif

struct tagEM30_FREE
{
    UCHAR Dm_timer0;        // damage-reaction step timer
    UCHAR Dm_cnt;           // damage-reaction hit counter
    UCHAR At_timer;         // attack-cooldown timer
    UCHAR Nige;             // flee-destination index (Em30_dest/Em30_dest303)
    USHORT Etc_flg;         // misc motion bit flags, see EM30_EF_* below
    SCHAR Iki_timer;  // breathing-animation step index
    CHAR Me_timer1;         // core "me" sub-motion repeat counter
    UCHAR Me_r_0;           // core "me" sub-motion dispatch index (Em30_core_me_sa_tbl)
    UCHAR Me_r_1;           // core "me" sub-motion state step
    SHORT Me_timer0;        // core "me" sub-motion SA-offset step value
    UCHAR K_timer;          // claw-attack sequence timer
    UCHAR K_seq;            // claw-attack sequence table index
    UCHAR K_zan;            // previous mouth-shape row, used to form the texture delta to the next one
    UCHAR Mg_rout0;         // breath/smoke-effect routine step
    SCHAR Mg_timer0;  // breath/smoke-effect step timer
    SHORT Mg_dir;           // breath/smoke-effect direction, toward the player
    UCHAR Fire_c;           // fire/burn-reaction counter
};

// EM30_FREE.Etc_flg bits (EM30.C)
#define EM30_EF_IKARI          0x0001  // Em30_mv01/02/03/04/05: selects the aggressive "ikari" attack animation/voice; forced on every frame by EM30_EF_LOW_LIFE; cleared in Em30_mv02/03/04 once the grab attack lands
#define EM30_EF_DM_HIT         0x0002  // Em30_Damage: hit-flinch active, Dm_cnt counting down via Dm_timer0 in EM_MAIN
#define EM30_EF_LOW_LIFE       0x0004  // Em30_Damage: latches once Life drops below 200; forces EM30_EF_IKARI on every frame in EM_MAIN
#define EM30_EF_NIGE           0x0008  // Em30_mv08: fleeing to the chosen Nige destination (Em30_dest/Em30_dest303), read by EM_MAIN's root check
#define EM30_EF_DIE_FX         0x0010  // Em30_die00: set entering death; gates the one-shot spray/transition block in Em30_Die
#define EM30_EF_ATK07_QUEUE    0x0020  // Em30_mv06: queues an immediate transition into the Routine_1==7 attack from Em30_mv01_br; consumed in Em30_mv02
#define EM30_EF_IKI            0x0040  // Em30_mv09: breathing/idle "iki" animation active; suppresses EM_MAIN's per-frame Em_seq_sound
#define EM30_EF_DM00           0x0080  // Em30_dm00: knockback reaction in progress; Em30_Damage re-enters dm00's tail while set

// view of a PARTS_W Free area; EM30.C defines the PF macro for it but uses neither member
struct tagEM30_PARTS_FREE
{
    UCHAR r0;    // first byte
    UCHAR r1;    // second byte
};

// ---- functions of EM30.C ----

/*
    per-frame entry point. aims Root_ck at the player, or the flee point while EM30_EF_NIGE
    is set; then, unless G.Stop_flg & 0x20000000, ticks the counters, runs the Routine_0
    handler and the Em30_mgdm spray, turns part 3 toward the player, updates the eye gaze
    and morph on part 4, plays sequence sounds (not under EM30_EF_IKI) and does collision
*/
VOID EM_MAIN(ENEMY_WORK* pEm);

/*
    does nothing; no reference in EM30.C
*/
static VOID Em30_after(ENEMY_WORK* pEm);

/*
    Routine_0 0: sets life (500, or 400 in easy mode), resets the work fields and eye gaze,
    sets the collision box, shadow and player callbacks, and picks the start Routine_1 and
    part setup from Type & 0xFFF. all but types 1 and 3 also get a shrunk body with parts
    6 and 16 swapping models and, if G.pEnemy[2] is active, part 18 attached to its part 8
    (type 5 re-attaches it to its own part 0)
*/
static VOID Em30_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Routine_0 1: runs the Em30_Move_type entry for Type & 0x3F
*/
static VOID Em30_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs the Routine_1 branch check, then the Routine_1 movement routine
*/
static VOID Em30_Move_type00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    as Em30_Move_type00 through the type01 tables, which are empty. not in Em30_Move_type
*/
static VOID Em30_Move_type01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    movement for Type 5: only pulses the morph of part 18 (Em30_syoku)
*/
static VOID Em30_Move_type05(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    calls Goto00_ck twice and discards both results, so it changes nothing
*/
static VOID Em30_mv00_br(ENEMY_WORK* pEm);

/*
    Routine_1 0: plays motion 0 while all 16 parts' sizes, the root height and the morph
    weights of parts 1, 2, 4 and 5 swing back and forth
*/
static VOID Em30_mv00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    from walking, may pick the next routine from the player's distance, facing, At_timer,
    Damage_cnt, the anger and queue flags and random rolls: backing away (mv05), the short
    swipe (mv03), the claw swipe or its variant (mv02) or the finishing attack (mv04)
*/
static VOID Em30_mv01_br(ENEMY_WORK* pEm);

/*
    Routine_1 1, walk toward Dest (angry motion under EM30_EF_IKARI), turning faster when
    far off line; adds 40 to the x speed outside the G.Cccut quad and plays sound 7 at
    random when the motion ends
*/
static VOID Em30_mv01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    does nothing
*/
static VOID Em30_mv02_br(ENEMY_WORK* pEm);

/*
    Routine_1 2 and 7 (variant), claw swipe with a possible follow-up swing: homes on the
    player early on, giving up if it gets out of range or arc, and hits for 30
    non-lethal damage. the claw striking scenery switches to the recoil (mv06)
*/
static VOID Em30_mv02(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    does nothing
*/
static VOID Em30_mv03_br(ENEMY_WORK* pEm);

/*
    Routine_1 3, short swipe: hits for 20 non-lethal damage with a knockback, then walks
*/
static VOID Em30_mv03(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    does nothing
*/
static VOID Em30_mv04_br(ENEMY_WORK* pEm);

/*
    Routine_1 4, finishing attack: walks backwards facing the player until the spacing is
    right (after at least 60 frames), then swings; at the timeout it also swings if the
    spacing was ever right, else walks or goes to mv07. a hit calls Pl_life_down(500) and
    starts the player's death; a missed swing ends in walking or mv07, and a swing into
    scenery in the recoil. after a hit it walks backwards, swings again with effects on the
    player, then finally walks turning away from Dest
*/
static VOID Em30_mv04(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    walks again once the player is beyond 2500 and within the 0x400 turn step
*/
static VOID Em30_mv05_br(ENEMY_WORK* pEm);

/*
    Routine_1 5: walks backwards while turning toward the player for 61 frames, then walks
*/
static VOID Em30_mv05(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    does nothing
*/
static VOID Em30_mv06_br(ENEMY_WORK* pEm);

/*
    Routine_1 6, recoil after the claw strikes scenery: queues the swipe variant, then
    walks, or at random goes to mv07 or straight into the finishing swing
*/
static VOID Em30_mv06(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    does nothing
*/
static VOID Em30_mv07_br(ENEMY_WORK* pEm);

/*
    Routine_1 8: plays motion 0x11, sets EM30_EF_IKARI, then walks
*/
static VOID Em30_mv07(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    does nothing
*/
static VOID Em30_mv08_br(ENEMY_WORK* pEm);

/*
    Routine_1 9, flee: picks the nearest flee point, walks until inside an exit rectangle,
    turns to its heading and walks until it faces it and touches a wall (outside Room_no 3
    also x >= -8499), then plays motion 0x10 with Life -1. Life is held at 0 before that
*/
static VOID Em30_mv08(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    does nothing
*/
static VOID Em30_mv09_br(ENEMY_WORK* pEm);

/*
    Routine_1 10, scripted change of form, started by Sce_free0 bit 0: walks, restores the
    models of parts 6 and 16, grows the body to full size while the morphs, eye and mouth
    animate, then walks and clears Type bit 0x4000
*/
static VOID Em30_mv09(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    does nothing
*/
static VOID Em30_mv0a_br(ENEMY_WORK* pEm);

/*
    Routine_1 11 (Type 2), scripted: shows only parts 4-6 and 10-15, grows part 17, tilts
    it, then drops it from a fixed room position to bounce on the floor and waits,
    oscillating its morph. Sce_free0 bits drive the start, walking, the part 4 morph and
    the eye gaze; also runs the part 18 routine and breathing
*/
static VOID Em30_mv0a(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs the Em30_san_tbl routine for part 18, selected by Dm_timer0
*/
static VOID Em30_san(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    hides the part
*/
static VOID Em30_san_mv00(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    shows the part and oscillates its morph with random effects; after the timed steps in
    Dm_cnt shrinks Size_x below 0 and hides it again
*/
static VOID Em30_san_mv01(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    does nothing
*/
static VOID Em30_san_mv02(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    does nothing
*/
static VOID Em30_mv0b_br(ENEMY_WORK* pEm);

/*
    Routine_1 12 (Type 3), scripted walk stepped by Sce_free0 bits 0-2: waits for bit 0,
    walks, then plays room motion 0, then walks again; breathes throughout
*/
static VOID Em30_mv0b(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    does nothing
*/
static VOID Em30_mv0c_br(ENEMY_WORK* pEm);

/*
    Routine_1 13 (Type 4), scripted: shows only parts 4-6 and 10-15 and steps through
    walking, room motion 0 and walking again on Sce_free0 bits 0, 1, 2 and 4 (the room
    motion step ends with the motion), then stops on motion 0; bits 3 and 5-8 drive the
    part 4 morph and eye gaze; breathes throughout
*/
static VOID Em30_mv0c(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Routine_0 2: on a new hit spawns effects by damage type (Routine_1), starts the eye
    hit reaction (Em30_core_mv01) and latches EM30_EF_LOW_LIFE below 200 life, setting
    Dm_cnt to 50. during a knockback it resumes that knockback. else it adds flinch points
    to Dm_cnt unless angry (type 9: half, twice if Damage_no < 3); under 12 the saved
    routine continues, otherwise the knockback runs
*/
static VOID Em30_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    knockback motion chosen by Cdir_ck against the player; then goes to mv07
*/
static VOID Em30_dm00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    spawns the damage type 10 and 16 effects on parts 0, 2, 5 and 15
*/
static VOID Em30_firedm(ENEMY_WORK* pEm);

/*
    spawns the damage type 11 effects on parts 0, 2, 3 (twice), 5, 7, 10 and 15
*/
static VOID Em30_ryudm(ENEMY_WORK* pEm);

/*
    spawns the damage type 9 effects, two sets on parts 0, 2 and 15
*/
static VOID Em30_bomdm(ENEMY_WORK* pEm);

/*
    spawns the damage type 17 effects on parts 0-3, 5 and 8
*/
static VOID Em30_dm_type17(ENEMY_WORK* pEm);

/*
    spawns the damage type 14 effects: seven at random offsets and three more on parts 1,
    4 and 10
*/
static VOID Em30_spdm(ENEMY_WORK* pEm);

/*
    while Mg_rout0 is set (damage types 5 and 6), spawns eight effects per frame along a
    line running from the enemy away from the player (two more at the first step); stops
    after three frames
*/
static VOID Em30_mgdm(ENEMY_WORK* pEm);

/*
    does nothing; no reference in EM30.C
*/
static VOID Em30_dm01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Routine_0 3: for a new hit after the death has started, spawns the hit effects and
    restores the saved routine; if that is the flee (0x901) it runs Em30_mv08. in every
    other case it runs Em30_die00
*/
static VOID Em30_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    death sequence with Life held at 0: sets the dead flag and EM30_EF_DIE_FX, plays the
    knockback, motion 0x11 and a last claw swipe, then switches to the flee movement
*/
static VOID Em30_die00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Routine_0 4: calls Em30_sce[Routine_1]; the table is empty
*/
static VOID Em30_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    does nothing; no reference in EM30.C
*/
static VOID Em30_sce00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Routine_0 7: does nothing
*/
static VOID Em30_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player-damage callback: dispatches on the player's Routine_1; both table entries are
    Em30_pldm00. pEm is the player work
*/
VOID PLDAMEGE_EM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    plays player motion 0 or 1 (Routine_1) with the player locked and invulnerable, then
    returns the player to normal
*/
static VOID Em30_pldm00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    throws the player backwards at a decaying speed through two motions, then returns the
    player to normal. not in Pldamage_Em30_tbl
*/
static VOID Em30_pldm01(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player-death callback: dispatches on the player's Routine_1 (one entry)
*/
VOID PLDIE_EM(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    player death: sets Life -1, plays motion 7 with sounds, blood effects, tinting of parts
    0 and 8 and a vibration schedule
*/
static VOID Em30_pldie00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    moves the eye gaze toward its destination with acceleration, damping and limits of -17
    to 20, and scrolls the listed eye polygons on pP_ptr by the change
*/
static VOID Em30_core_me_mv(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    steps pSeq, pairs of mouth shape and hold time: when the hold runs out, scrolls the
    mouth polygons on pP_ptr to the next shape. shape 0xFF stops; time 0xFF restarts
*/
static VOID Em30_kuchi_mv(ENEMY_WORK* pEm, PARTS_W* pP_ptr, UCHAR* pSeq);

/*
    runs the eye morph routine selected by Me_r_0
*/
static VOID Em30_core_me_sa(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    does nothing (no eye morph)
*/
static VOID Em30_core_mv00(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    hit reaction: raises the part's morph weight to 0x1000, picks a random gaze, then
    lowers the weight to 0 with increasing speed, recentres the gaze and ends
*/
static VOID Em30_core_mv01(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    death: raises the morph weight to 0xC00, then swings it by 500 per frame, reversing
    every 4 frames, with a new random gaze every frame
*/
static VOID Em30_core_mv02(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    pulses the part's morph weight up past 0x624 and down below 0x200 with a ramping step
    (Timer0); uses pEm->Routine_1 as its state
*/
static VOID Em30_syoku(ENEMY_WORK* pEm, PARTS_W* pP_ptr);

/*
    builds the matrix of part 6 into pM by chaining parts 0, 1, 2, 4, 5 and 6 from pEm->M,
    after refreshing its rotation
*/
static VOID Em30_hand(ENEMY_WORK* pEm, MATRIX* pM);

#endif    // EM30_H
