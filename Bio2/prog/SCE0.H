/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\SCE0.H
 */
#ifndef SCE0_H
#define SCE0_H
#include "DEF\TYPES.H"
#include "EM_SUB.H"

struct tagMODEL_LINK_INFO
{
    ULONG* Tim_adr;     // TIM (texture) address for the room object model
    ULONG* Tmd_adr;     // TMD (mesh) address for the room object model
};

/*
    One scenario (event script) task. Data is the script read position, Lstack/Lbreak/Lcnt and Ifel_ctr/
    Loop_ctr track nested blocks, and Stack/pS_SP hold the subroutine return stack. The Spd/Dspd/Aspd fields
    are the speed and its change for the enemy the script drives (pWork).
 */
struct tagSCE_TASK
{
    UCHAR Routine0;                    // current opcode handler index, reset to 0 by Event_init
    UCHAR Status;                      // 0 = task idle, nonzero = running
    SCHAR Sub_ctr;                      // nested Gosub depth, indexes Stack/Ret_addr/Ifel_ctr/Loop_ctr
    UCHAR Task_level;                  // task slot index (room script 0-9, door scene 10-13)
    SCHAR Ifel_ctr[4];                  // per-Sub_ctr nested if/else depth, -1 = no open block
    SCHAR Loop_ctr[4];                  // per-Sub_ctr nested loop depth, -1 = no open loop
    CHAR Loop_if_class[4][4];           // saved Ifel_ctr per loop level, restored when the loop exits
    UCHAR* Data;                        // current script read position
    UCHAR* Lstack[4][4];                // loop body start position per Sub_ctr/Loop_ctr level
    UCHAR* Lbreak[4][4];                // loop exit (break) position per Sub_ctr/Loop_ctr level
    SHORT Lcnt[4][4];                   // remaining iteration count per Sub_ctr/Loop_ctr level
    ULONG Stack[4][8];                  // Gosub return-address stack per Sub_ctr level
    ULONG* pS_SP;                       // current write position into Stack
    UCHAR* Ret_addr[4];                 // Gosub return address per Sub_ctr level
    ENEMY_WORK* pWork;                  // enemy/object/door work this task drives
    SHORT Spd_x;                        // pWork speed, X
    SHORT Spd_y;                        // pWork speed, Y
    SHORT Spd_z;                        // pWork speed, Z
    SHORT Dspd_x;                       // pWork speed delta, X
    SHORT Dspd_y;                       // pWork speed delta, Y
    SHORT Dspd_z;                       // pWork speed delta, Z
    SHORT Aspd_x;                       // pWork angular speed, X
    SHORT Aspd_y;                       // pWork angular speed, Y
    SHORT Aspd_z;                       // pWork angular speed, Z
    SHORT Adspd_x;                      // pWork angular speed delta, X
    SHORT Adspd_y;                      // pWork angular speed delta, Y
    SHORT Adspd_z;                      // pWork angular speed delta, Z
    ULONG R_no_bak;                     // saved Routine_0..3 of pWork, pushed/popped by Plc_stop
};

// SCE opcode handler (entries of Sce_jmp_tbl, copied to the ScratchPad)
typedef ULONG (*SCE_JMP_FUNC)(VOID*);

/*
    Scenario state: the 14 script task slots (the first 10 are for the room script and slots 10..13 for the
    door scene), the current script (pCScd), and the per-room cut, enemy and sound bookkeeping.
 */
struct tagSCENARIO
{
    SCE_TASK Sce_task[14];              // the 14 script task slots
    ULONG Random_base;                  // script random-number generator state
    UCHAR* pCScd;                       // current script buffer
    ENEMY_WORK* pC_em;                  // enemy whose model is cached by the C_id/C_model_type/C_kind keys
    POLY_GT4* pMizu_div;                // water-division polygon buffer
    UCHAR Type;                         // 0 = room script, nonzero = door scene script
    UCHAR Cut_old;                      // low byte of the previous cut number
    UCHAR C_id;                         // Id of the enemy whose model is cached in pC_em
    UCHAR C_model_type;                 // Model_type of the enemy cached in pC_em
    UCHAR C_kind;                       // kind value of the enemy cached in pC_em
    UCHAR Mizu_div_max;                 // water subdivision count for the current effect
    UCHAR Mizu_div_ctr;                 // water subdivision in-progress counter
    UCHAR Rbj_reset_flg;                // rigid body joint reset flag
    UCHAR Se_tmp0;                      // first sound-effect lookup key (em_se_tbl)
    UCHAR Se_tmp1;                      // second sound-effect lookup key (em_se_tbl)
    UCHAR Se_vol;                       // sound effect volume
};

extern SCENARIO Sce;                    // scenario state, sizeof(SCENARIO) 5236; zero-initialised
extern ULONG Padd2_mode;                // pad2 input mode; unused in this source tree
extern UCHAR em_se_tbl[200];            // enemy sound-effect pair table, read by Sce_se_set
extern SCE_JMP_FUNC Sce_jmp_tbl[143];   // script opcode handler table, copied to the ScratchPad each frame
extern UCHAR Em_kind_tbl[];             // enemy Id -> kind byte lookup table, searched by Em_kind_search

/*
    Sce_test_init
    Initialises all 14 SCE task slots and sets the script random seed.
    Note: Task_level is stored in descending order (13..0) across Sce_task[0..13].
 */
VOID Sce_test_init(VOID);

/*
    Sce_rnd_item_set
    Seeds Rnd() from the VSync counter, then builds a random 8-bit mask with
    exactly four bits set (four "hits" out of eight). The mask is stored in
    the low byte of Item_flg[7] and its complement in the low byte of ExData0[7].
    Called from Title_game_init.
 */
VOID Sce_rnd_item_set(VOID);

/*
    Em_kind_search
    Searches Em_kind_tbl (Id, kind byte pairs) for Id and returns the kind.
    Returns 0x80 if not found.
    Note: the loop only continues while the next Id byte is 0xFF, so only
    the first entry is actually tested.
 */
ULONG Em_kind_search(ULONG Id);

/*
    Sce_se_set
    Looks up the Se_tmp0/Se_tmp1 pair in em_se_tbl. If found, the index is
    stored in G.Em_se_set_no and BE_FLG 0x2000 is set on the live enemies
    whose Se_type matches the second member of the pair.
 */
VOID Sce_se_set(VOID);

/*
    Sce_rnd_set
    Updates the script random number each frame.
    Uses Rnd() in debug mode (System_flg 0x1000000), otherwise steps the
    Random_base generator.
 */
VOID Sce_rnd_set(VOID);

/*
    Sce_model_init
    Clears the 32 object model slots and assigns tpage/clut for each room
    object model, mapping its TIM if it differs from the previous one.
 */
VOID Sce_model_init(VOID);

/*
    Sce_work_clr
    Clears per-frame work variables (atari flags, use flags, mizu counter).
 */
VOID Sce_work_clr(VOID);

/*
    Sce_work_clr_at
    Resets At_obj_no / At_sce_no to 0xFF for the player, all live enemies and
    all live object models.
 */
VOID Sce_work_clr_at(VOID);

/*
    Sce_work_clr_set
    Full room-change work reset: task slots 0..9, AOT list, flags,
    enemy/model state, priority Be_flg table.
 */
VOID Sce_work_clr_set(VOID);

/*
    Sce_aot_init
    Clears the G.Sce_aot pointer array and resets G.nSce_aot.
 */
VOID Sce_aot_init(VOID);

/*
    Event_init
    Initialises a SCE task to run event Evt_no of the current script.
 */
VOID Event_init(SCE_TASK* pSce, ULONG Evt_no);

/*
    Event_exec
    Starts event Evt_no on task Task_level. A Task_level outside the
    normal range selects the first free task (2..9 for room scripts,
    10..13 otherwise); if all are busy the last one is reused.
 */
VOID Event_exec(ULONG Task_level, ULONG Evt_no);

/*
    Sce_col_chg_init
    Initialises colour/texture change work for all active CC_WORK entries.
 */
VOID Sce_col_chg_init(VOID);

/*
    Sce_mirror_init
    Builds the mirror (reflected) player model if the mirror flag is set.
 */
VOID Sce_mirror_init(VOID);

/*
    Sce_kirakira_set
    Spawns the sparkle (kirakira) effect on live object models whose Free0
    (the Item_aot_set action byte) has bit 0x80 set; bits 0x60 select the
    effect size (0 -> 1).
 */
VOID Sce_kirakira_set(VOID);

/*
    Sce_fade_chk
    Re-applies the room fade while Status_flg 0x80000 is set.
 */
VOID Sce_fade_chk(VOID);

/*
    Stage_room_to_mapno
    Returns the Map_flg bit index for (Stage_no, Room_no).
    Note: there is no default case. For Stage_no > 6 the jump-table bound
    check branches straight to the return with Base never written, so the
    result is whatever Base held plus Room_no. Stage_no is always 0..6 in play.
 */
INT Stage_room_to_mapno(INT Stage_no, INT Room_no);

/*
    Sce_scheduler_set
    Room-init scheduler: resets work, runs the init (Scdx) and main (Scd)
    scripts once, then runs the post-init helpers.
 */
VOID Sce_scheduler_set(VOID);

/*
    Sce_scheduler
    Per-frame scheduler: runs event 1 of the room script and all live tasks.
 */
VOID Sce_scheduler(VOID);

/*
    Sce_scheduler_main
    Runs tasks 0..9 through the opcode jump table copied to the ScratchPad.
    An opcode returns 1 to continue, 2 to yield; any other value pops the
    script return address (end of a nested if/else block) and continues.
 */
VOID Sce_scheduler_main(VOID);

#endif // SCE0_H
