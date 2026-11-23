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

// Same layout as EM2F_FREE, with one added byte at Free+0x18.
typedef struct
{
    UCHAR Hand_no;     // which hand/vine slot this part belongs to
    UCHAR Att;         // attack-pattern selector
    SHORT Set_fx;      // local offset x applied in On_Ivyparts
    SHORT Set_fy;      // local offset y applied in On_Ivyparts
    SHORT Set_fz;      // local offset z applied in On_Ivyparts
    SHORT Set_dir;     // direction offset from the parent plant
    UCHAR No_atck;     // attack-cooldown counter
    UCHAR Act_type;    // current action-type bits
    SHORT Base_dir;    // base facing direction
    SHORT Set_dirz;    // vertical/pitch direction offset
    UCHAR On_flg;      // part-on flag
    UCHAR Hit_flg;     // hit-this-attack flag
    UCHAR Col_flg;     // colour-fade active flag
    UCHAR Sick_flg;    // poison-gas sickness flag
    UCHAR Set60A;      // non-attached (floor hole) ivy flag
    UCHAR Rno2_stk;    // Routine_2 saved across Em2f_move_hole
    UCHAR Rno3_stk;    // Routine_3 saved across Em2f_move_hole
    UCHAR Em_keep;     // damage-reaction hold counter
    UCHAR Cut_flg;   // set once the plant body has been cut; Iv_Jh_move skips its joint work
} EM2F_FREE_R;


#ifdef OVL_32
#define EM_MAIN Em22f
#else
#define EM_MAIN Em12f
#endif

#define Direction_ck ((SHORT (*)(SHORT, SHORT, SHORT, SHORT))Direction_ck) // takes/returns 16-bit values here, unlike EM_SUB.H's declaration

extern VOID Em_seq_sound(ENEMY_WORK* pEm); // plays this frame's attached sound effect
extern VOID Em_dead_flg_on(ENEMY_WORK* pEm); // marks the enemy as dead
extern ULONG Esp_call(); // queues a special-effect sprite
extern ULONG Jh_set(); // registers a joint-chain head for MulJh
extern VOID MulJh(); // applies a registered joint chain
extern VOID Aida_Jh_sort(); // sorts joint-chain draw order
extern LONG Goto00_ck(ENEMY_WORK* pEm, LONG Vec_x, LONG Vec_z, SHORT Add_dir); // direction toward a target position
extern UCHAR Rnd(VOID); // pseudo-random byte
extern ULONG Joint_move(ENEMY_WORK* pEm, ULONG Kan_t_ptr, ULONG Seq_t_ptr, ULONG Late_flg); // advances the joint/sequence animation
extern VOID Sca_ck_em(ENEMY_WORK* pEm, ULONG Sc_id); // enemy scenario-event check
extern VOID Kage_work_set(ULONG* pK, ULONG Off, ULONG Half, ULONG Color, VECTOR* pPos); // sets up the shadow work area
extern VOID Oba_ck_em(ENEMY_WORK* pEm); // obstacle/room collision check
extern VOID Pad_vib_set0(); // Dual Shock vibration, pattern 0
extern VOID Pad_vib_set1(); // Dual Shock vibration, pattern 1
extern VOID Flg_on(); // sets a bit in a save-data flag word

/*
    runs this ivy part's per-frame routine dispatch and housekeeping
*/
VOID EM_MAIN(ENEMY_WORK* pEm);

/*
    runs post-animation joint updates; set as pEm->pTafter_func
*/
static VOID Em2f_after(ENEMY_WORK* pEm);

/*
    sets up a freshly spawned ivy part
*/
static VOID Em2f_Init(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    dispatches to the dummy or the attached-part move handler
*/
static VOID Em2f_Move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    empty move handler for the unattached dummy part
*/
static VOID Em2f_Mv_dummy(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs the attached part's move-state table and hand-change requests
*/
static VOID Em2f_Mv_move(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    idle/waiting movement
*/
static VOID Em2f_move_taiki(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs the attack-state table and marks a successful hit
*/
static VOID Em2f_move_atck(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    attack state 0: sets the wind-up timer
*/
static VOID move_atck00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    attack state 1: aims the strike at the current target
*/
static VOID move_atck10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    attack state 2: executes the strike and checks for a hit
*/
static VOID move_atck20(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    resets the move/routine state once move_atck20's strike finishes
*/
static VOID move_atck20_0(ENEMY_WORK* pEm);

/*
    unused attack state (empty body)
*/
static VOID move_atck30(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    neck-whip attack sequence
*/
static VOID Em2f_move_neck(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    knockback movement after taking damage
*/
static VOID Em2f_move_dmg(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    colour-fade recovery movement
*/
static VOID Em2f_move_color(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    falling-ivy movement
*/
static VOID Em2f_move_ivyfall(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    poison-gas release movement
*/
static VOID Em2f_move_gas(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    floor-hole ivy movement dispatch; forces death when the room clears it
*/
static VOID Em2f_move_hole(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    floor-hole idle movement; called with no arguments, reads the
    caller's leftover $a1/$a2 registers as Kan/Seq
*/
static VOID Em2f_move_hole00();

/*
    floor-hole attack movement; called with pEm only, reads the
    caller's leftover $a1/$a2 registers as Kan/Seq
*/
static VOID Em2f_move_hole10();

/*
    runs the damage-reaction table
*/
static VOID Em2f_Damage(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    knockdown damage reaction
*/
static VOID Em2f_dmg_down(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    falling damage reaction
*/
static VOID Em2f_dmg_fall(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    extra damage reaction dispatch (wait/attack sub-states)
*/
static VOID Em2f_dmg_omake(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    extra damage reaction: idle wait sub-state
*/
static VOID Em2f_dmg_omake00(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    extra damage reaction: attack sub-state
*/
static VOID Em2f_dmg_omake10(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    getting-up damage reaction
*/
static VOID Em2f_dmg_oki(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    acid damage reaction: shrinks and discolours the three parts
*/
static VOID Em2f_dmg_H2SO4(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    Em2f_dmg_tbl[5]; sets Cut_flg so Iv_Jh_move skips its joint work,
    and restyles the three ivy parts
*/
static VOID Em2f_dmg_cut(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    runs the death-state table
*/
static VOID Em2f_Die(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    normal death handling
*/
static VOID Em2f_Die_nml(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    fire death handling
*/
static VOID Em2f_Die_fire(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    scenario-event handler (empty body)
*/
static VOID Em2f_Scenario(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    marks the part as fully dead
*/
static VOID Em2f_Dead(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    reads a sin-part's position into a vector and returns the part
*/
static PARTS_W* Get_parts_pos(ENEMY_WORK* pTg, SVECTOR* pSv, ULONG no);

/*
    positions and orients the ivy part relative to its plant body
*/
static VOID On_Ivyparts(ENEMY_WORK* pEm, ULONG mode);

/*
    checks and applies a hit against one target (player or partner)
*/
static LONG hit_ck_main(ENEMY_WORK* pEm, LONG pl, SHORT dmg);

/*
    checks a hit against both players in turn
*/
static LONG Atck_hit_ck(ENEMY_WORK* pEm, SHORT dmg);

/*
    puts the player into the damage reaction
*/
static VOID Em2f_Pl_to_dmg(PLAYER_WORK* pPl, UCHAR dir);

/*
    puts the player into the death reaction
*/
static VOID Em2f_Pl_to_die(PLAYER_WORK* pPl);

/*
    applies a requested hand/routine change
*/
static VOID Set_req(ENEMY_WORK* pEm, UCHAR req);

/*
    fades each part's colour toward black
*/
static VOID Pcolor_dec(ENEMY_WORK* pEm);

/*
    spawns a blood effect at the given part
*/
static VOID Set_blood(ENEMY_WORK* pEm, UCHAR parts, UCHAR type);

/*
    registers the ivy's joint chains with the free-work allocator
*/
static ULONG Iv_Jh_init(ENEMY_WORK* pEm, ULONG Mem_top);

/*
    applies the ivy's joint chains for this frame
*/
static VOID Iv_Jh_move(ENEMY_WORK* pEm);

#endif // EM2F_H
