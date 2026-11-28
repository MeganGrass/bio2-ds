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
    One scenario (event script) task. Data is the script read position; Lstack/Lbreak/Lcnt and Ifel_ctr/
    Loop_ctr track nested blocks, Stack/pS_SP hold the jump targets of open if blocks and Ret_addr the
    subroutine return addresses. The speed fields are applied to the work the script drives (pWork).
 */
struct tagSCE_TASK
{
    UCHAR Routine0;                    // zeroed by Event_init; no reader found
    UCHAR Status;                      // 0 = task idle, nonzero = running
    SCHAR Sub_ctr;                      // nested Gosub depth, indexes the per-level arrays below
    UCHAR Task_level;                  // slot number written at setup (Sce_test_init writes it reversed); no reader found
    SCHAR Ifel_ctr[4];                  // per-Sub_ctr nested if/else depth, -1 = no open block
    SCHAR Loop_ctr[4];                  // per-Sub_ctr nested loop/switch/sleep depth, -1 = none open
    CHAR Loop_if_class[4][4];           // Ifel_ctr saved when a loop or switch opens, restored by Break
    UCHAR* Data;                        // current script read position
    UCHAR* Lstack[4][4];                // position a loop returns to (For/Do: body start, While: the While opcode)
    UCHAR* Lbreak[4][4];                // loop or switch exit position, used by Break
    SHORT Lcnt[4][4];                   // remaining loop passes or sleep frames per Sub_ctr/Loop_ctr level
    ULONG Stack[4][8];                  // per-Sub_ctr stack of if-block jump targets
    ULONG* pS_SP;                       // current write position into Stack
    UCHAR* Ret_addr[4];                 // Gosub return address per Sub_ctr level
    ENEMY_WORK* pWork;                  // player/enemy/object/door work this task drives
    SHORT Spd_x;                        // speed added to pWork position, X
    SHORT Spd_y;                        // speed added to pWork position, Y
    SHORT Spd_z;                        // speed added to pWork position, Z
    SHORT Dspd_x;                       // rotation speed added to pWork Cdir_x
    SHORT Dspd_y;                       // rotation speed added to pWork Cdir_y
    SHORT Dspd_z;                       // rotation speed added to pWork Cdir_z
    SHORT Aspd_x;                       // acceleration added to Spd_x
    SHORT Aspd_y;                       // acceleration added to Spd_y
    SHORT Aspd_z;                       // acceleration added to Spd_z
    SHORT Adspd_x;                      // rotation acceleration added to Dspd_x
    SHORT Adspd_y;                      // rotation acceleration added to Dspd_y
    SHORT Adspd_z;                      // rotation acceleration added to Dspd_z
    ULONG R_no_bak;                     // Routine_0..3 of pWork, saved and restored by Plc_stop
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
    UCHAR Mizu_div_max;                 // limit on water subdivisions per frame (MIZU_SYS.C)
    UCHAR Mizu_div_ctr;                 // water subdivisions used so far, cleared by Sce_work_clr
    UCHAR Rbj_reset_flg;                // set by the Rbj_reset opcode, cleared by Sce_work_clr_set; no reader found
    UCHAR Se_tmp0;                      // first sound-effect lookup key (em_se_tbl)
    UCHAR Se_tmp1;                      // second sound-effect lookup key (em_se_tbl)
    UCHAR Se_vol;                       // Volume_Se saved by the Se_vol opcode, 0xFF = nothing saved
};

extern SCENARIO Sce;                    // scenario state, sizeof(SCENARIO) 5236; zero-initialised
extern ULONG Padd2_mode;                // pad2 input mode; unused in this source tree
extern UCHAR em_se_tbl[200];            // enemy sound-effect pair table, read by Sce_se_set
extern SCE_JMP_FUNC Sce_jmp_tbl[143];   // script opcode handler table; the room schedulers copy it to the ScratchPad
extern UCHAR Em_kind_tbl[];             // enemy Id -> kind byte lookup table, searched by Em_kind_search

/*
    sets up all 14 task slots as idle with no open blocks and seeds
    Sce.Random_base. Task_level is written in descending order, 13 down to 0
 */
VOID Sce_test_init(VOID);

/*
    calls Rnd() VSync(-1) % 512 times, then builds a random 8-bit mask with
    exactly four bits set; stores it in the low byte of Item_flg[7] and its
    complement in the low byte of ExData0[7]
 */
VOID Sce_rnd_item_set(VOID);

/*
    returns the kind byte paired with Id in Em_kind_tbl, or 0x80 if not
    found. the loop continues only while the next Id byte is 0xFF, so only
    the first pair is tested
 */
ULONG Em_kind_search(ULONG Id);

/*
    finds the em_se_tbl pair that holds Se_tmp0 (and Se_tmp1 when that is
    nonzero), in either order, stores its index in G.Em_se_set_no and sets
    Be_flg 0x2000 on the live enemies (G.pEnemy[1] on) whose Se_type is the
    key matching the pair's second member. G.Em_se_set_no is 0xFF when both
    keys are 0 or no pair matches
 */
VOID Sce_se_set(VOID);

/*
    stores a new value in G.SaveData.Sce_random: from Rnd() when
    SYS_EX_BATTLE is set, otherwise by stepping Sce.Random_base
 */
VOID Sce_rnd_set(VOID);

/*
    clears Be_flg and Free0 of the 32 object model slots, then gives each
    room object model the current tpage/clut and maps its TIM. a model with
    the same TIM as the previous one copies that slot's tpage/clut; one whose
    TIM pointer equals the room base gets Be_flg 0x80000000 instead
 */
VOID Sce_model_init(VOID);

/*
    sets F_atari, U_atari, Use_id and Get_id to -1 and clears Room_flg[1],
    G.Use_flg and Sce.Mizu_div_ctr
 */
VOID Sce_work_clr(VOID);

/*
    sets At_obj_no and At_sce_no to 0xFF for the player, the live enemies
    from G.pEnemy[2] on and the live room object models
 */
VOID Sce_work_clr_at(VOID);

/*
    room-change reset: idles task slots 0..9, empties the AOT list, resets
    the room flags, the enemy model and sound caches, the colour-change count
    and Cd.Vol, sets all Pri_be_flg words to ones, and clears player Be_flg
    0x400 and the high four Type bits
 */
VOID Sce_work_clr_set(VOID);

/*
    clears the 32 G.Sce_aot pointers and G.nSce_aot
 */
VOID Sce_aot_init(VOID);

/*
    marks a task running at the start of event Evt_no of Sce.pCScd: resets
    pS_SP to the current Sub_ctr level's stack and sets Ifel_ctr[0] and
    Loop_ctr[0] to -1 (always level 0)
 */
VOID Event_init(SCE_TASK* pSce, ULONG Evt_no);

/*
    starts event Evt_no on task slot Task_level, clearing its Sub_ctr and
    speed fields. a Task_level of 10 or more for a room script (14 or more
    for a door scene) picks the first idle slot of 2..9 (10..13); if all
    are busy the last one is reused
 */
VOID Event_exec(ULONG Task_level, ULONG Evt_no);

/*
    for each of the Cc_work.Ccol_no colour-change records, calls
    Col_chg_init when Cc_ctr bit 0x80 is set, else Tex_chg_init when bit
    0x40 is set
 */
VOID Sce_col_chg_init(VOID);

/*
    when STAT_MIRROR_MATRIX is set, builds the mirrored copy of the player
    model and weapon in the work area, restoring body part 11's own model
    pointers before copying and re-attaching the weapon afterwards
 */
VOID Sce_mirror_init(VOID);

/*
    spawns the sparkle effect on the live room object models whose Free0
    (the item action byte) has bit 0x80 set; bits 0x60 select the effect
    type for size 1..3 (0 counts as 1)
 */
VOID Sce_kirakira_set(VOID);

/*
    while STAT_ROOM_FADE is set, sets up fade slot 2 again at level 0x800
 */
VOID Sce_fade_chk(VOID);

/*
    returns the Map_flg bit index of a room: the stage's base number plus
    Room_no. there is no default case, so the base is uninitialised for a
    Stage_no outside 0..6
 */
INT Stage_room_to_mapno(INT Stage_no, INT Room_no);

/*
    room load: when SYS_EX_BATTLE is set, sets or clears Common_flg bit 0xFF
    according to whether the room's Map_flg bit is clear. then resets the
    scenario work, runs event 0 of the init script (pScdx, task 0) and of the
    main script (pScd, task 1) for one scheduler pass, and runs the sound,
    colour-change, mirror and sparkle setup
 */
VOID Sce_scheduler_set(VOID);

/*
    per frame: re-applies the room fade, then, unless Stop_flg bit 0x2000000
    is set, starts event 1 of the room script on task 0 and runs the tasks
 */
VOID Sce_scheduler(VOID);

/*
    runs each active task 0..9 through the opcode table in the ScratchPad.
    a handler returns 1 to run the next opcode and 2 to yield; any other
    value pops the innermost if block's jump target into Data and continues,
    or ends the task's turn when no if block is open. then clears the
    per-frame work and the At numbers
 */
VOID Sce_scheduler_main(VOID);

#endif // SCE0_H
