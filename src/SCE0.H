/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\SCE0.H
 */

#ifndef SCE0_H
#define SCE0_H

#include "TYPES.H"

#include "EM_SUB.H"

#define SCE_RET_END         0   // opcode handler result: leave the innermost open Ifel block, or end the turn when none is open
#define SCE_RET_NEXT        1   // opcode handler result: run the next opcode now
#define SCE_RET_YIELD       2   // opcode handler result: end the turn, carry on next frame

typedef struct SCE_TASK
{
    UCHAR Routine0;                     // set to 0 by Event_init; not read
    UCHAR Status;                       // 0 idle, nonzero running
    SCHAR Sub_ctr;                      // Gosub depth, index of the per-level arrays below
    UCHAR Task_level;                   // slot number written at setup; not read
    SCHAR Ifel_ctr[4];                  // open if/else depth per Sub_ctr level, -1 none
    SCHAR Loop_ctr[4];                  // open loop/switch/sleep depth per Sub_ctr level, -1 none
    CHAR Loop_if_class[4][4];           // Ifel_ctr saved when a loop or switch opens, restored by Break
    UCHAR* Data;                        // script read position
    UCHAR* Lstack[4][4];                // loop return position (For/Do: body start, While: the While opcode)
    UCHAR* Lbreak[4][4];                // loop or switch exit position, used by Break
    SHORT Lcnt[4][4];                   // remaining loop passes or sleep frames per Sub_ctr/Loop_ctr level
    ULONG Stack[4][8];                  // if-block jump targets per Sub_ctr level
    ULONG* pS_SP;                       // write position in Stack
    UCHAR* Ret_addr[4];                 // Gosub return address per Sub_ctr level
    ENEMY_WORK* pWork;                  // work (player, enemy, object, door) the task drives
    SHORT Spd_x;                        // speed added to the pWork position, X
    SHORT Spd_y;                        // speed added to the pWork position, Y
    SHORT Spd_z;                        // speed added to the pWork position, Z
    SHORT Dspd_x;                       // rotation speed added to the pWork Cdir_x
    SHORT Dspd_y;                       // rotation speed added to the pWork Cdir_y
    SHORT Dspd_z;                       // rotation speed added to the pWork Cdir_z
    SHORT Aspd_x;                       // acceleration added to Spd_x
    SHORT Aspd_y;                       // acceleration added to Spd_y
    SHORT Aspd_z;                       // acceleration added to Spd_z
    SHORT Adspd_x;                      // acceleration added to Dspd_x
    SHORT Adspd_y;                      // acceleration added to Dspd_y
    SHORT Adspd_z;                      // acceleration added to Dspd_z
    ULONG R_no_bak;                     // Routine_0..3 of pWork, saved and restored by Plc_stop
} SCE_TASK;

typedef struct SCENARIO
{
    SCE_TASK Sce_task[14];              // task slots: 0-9 room script, 10-13 door scene
    ULONG Random_base;                  // script random generator state
    UCHAR* pCScd;                       // script being run
    ENEMY_WORK* pC_em;                  // enemy whose model is cached under C_id, C_model_type and C_kind
    POLY_GT4* pMizu_div;                // water division polygon buffer
    UCHAR Type;                         // 0 room script, nonzero door scene script
    UCHAR Cut_old;                      // cut number before the last cut change
    UCHAR C_id;                         // Id of the cached enemy model
    UCHAR C_model_type;                 // Model_type of the cached enemy model
    UCHAR C_kind;                       // kind value of the cached enemy model
    UCHAR Mizu_div_max;                 // water subdivisions allowed per frame
    UCHAR Mizu_div_ctr;                 // water subdivisions used this frame, cleared by Sce_work_clr
    UCHAR Rbj_reset_flg;                // set by Rbj_reset, cleared by Sce_work_clr_set; not read
    UCHAR Se_tmp0;                      // first sound-effect key for em_se_tbl
    UCHAR Se_tmp1;                      // second sound-effect key for em_se_tbl
    UCHAR Se_vol;                       // Volume_Se saved by Se_vol, 0xFF nothing saved
} SCENARIO;

// SCE opcode handler (entry of Sce_jmp_tbl)
typedef ULONG (*SCE_JMP_FUNC)(VOID*);

extern SCENARIO Sce;
extern SCE_JMP_FUNC Sce_jmp_tbl[143];

/*
    sets all 14 task slots idle with no open blocks, Task_level 13 down to 0,
    and seeds Sce.Random_base
 */
VOID Sce_test_init(VOID);

/*
    stores a random byte with exactly four bits set in the BombFlag of Item_flg
    and its complement in the BombFlag of Ex_item_flg; first calls Rnd()
    VSync(-1) % 512 times
 */
VOID Sce_rnd_item_set(VOID);

/*
    looks up the kind byte paired with Id in Em_kind_tbl

    Id        enemy Id
    returns   the kind byte, 0x80 when not found; the loop goes on only while
              the next Id byte is 0xFF, so only the first pair is tested
 */
ULONG Em_kind_search(ULONG Id);

/*
    finds the em_se_tbl pair holding Se_tmp0 (and Se_tmp1 when nonzero), in either
    order. stores its index in G.Em_se_set_no (0xFF when both keys are 0 or no pair
    matches) and sets EM_BE_SND_RELATED on the enabled enemies from G.pEnemy[1]
    whose Se_type is the pair's second member
 */
VOID Sce_se_set(VOID);

/*
    stores a new value in G.SaveData.Sce_random: Rnd() when SYS_EX_BATTLE is set,
    otherwise a step of Sce.Random_base
 */
VOID Sce_rnd_set(VOID);

/*
    clears Be_flg and Free0 of the 32 object model slots, then gives each room
    object model the current tpage/clut and maps its TIM. a model with the same
    TIM as the previous one copies that slot's tpage/clut; one whose TIM pointer
    is the room base gets Be_flg OM_SLOT_FREED instead
 */
VOID Sce_model_init(VOID);

/*
    sets F_atari, U_atari, Use_id and Get_id to -1; clears Room_flg[1], G.Use_flg
    and Sce.Mizu_div_ctr
 */
VOID Sce_work_clr(VOID);

/*
    sets At_obj_no and At_sce_no to 0xFF for the player, the enabled enemies from
    G.pEnemy[2] and the enabled room object models
 */
VOID Sce_work_clr_at(VOID);

/*
    room-change reset: idles task slots 0..9, empties the AOT list, resets the room
    flags, the enemy model and sound caches and the colour-change count, sets Cd.Vol
    to 0x78 and all Pri_be_flg words to ones, clears KAGE_MASK in the player's
    Be_flg and keeps only PL_TYPE_WEP_MASK of its Type
 */
VOID Sce_work_clr_set(VOID);

/*
    clears the 32 G.Sce_aot pointers and G.nSce_aot
 */
VOID Sce_aot_init(VOID);

/*
    starts a task at the beginning of event Evt_no of Sce.pCScd: sets Status to
    running, pS_SP to the Stack of the current Sub_ctr level and Ifel_ctr[0] and
    Loop_ctr[0] to -1 (level 0 whatever Sub_ctr is)

    pSce      task to start
    Evt_no    event index in the script's offset table
 */
VOID Event_init(SCE_TASK* pSce, ULONG Evt_no);

/*
    starts event Evt_no of Sce.pCScd on a task slot, clearing its Sub_ctr and speed
    fields

    Task_level   slot number; from 10 up for a room script (14 up for a door scene)
                 the first idle slot of 2..9 (10..13) is used, the last one if all are busy
    Evt_no       event index in the script's offset table
 */
VOID Event_exec(ULONG Task_level, ULONG Evt_no);

/*
    for each of the Cc_work.Ccol_no colour-change records, calls Col_chg_init when
    Cc_ctr has COL_CHG set, else Tex_chg_init when bit 0x40 is set
 */
VOID Sce_col_chg_init(VOID);

/*
    when STAT_MIRROR_MATRIX is set, builds the mirrored copy of the player model and
    weapon in the work area; body part 11 gets its own model pointers back before
    the copy and the weapon is attached again afterwards
 */
VOID Sce_mirror_init(VOID);

/*
    spawns the sparkle effect on the enabled room object models whose Free0 has
    ITEM_ACTION_80; ITEM_ACTION_SIZE_MASK gives the size 1..3 (0 counts as 1)
 */
VOID Sce_kirakira_set(VOID);

/*
    while STAT_FADE_CK is set (by stage 6 room scripts: green anti-B.O.W. gas tint), sets up
    fade slot 2 again at level 0x800
 */
VOID Sce_fade_ck(VOID);

/*
    returns the Map_flg bit index of a room: MAP_FLG_STGn of the stage plus Room_no;
    there is no default case, so the base is uninitialised for a Stage_no outside 0..6

    Stage_no   stage, 0..6
    Room_no    room number within the stage
 */
INT Stage_room_to_mapno(INT Stage_no, INT Room_no);

/*
    room load: when SYS_EX_BATTLE is set, sets COMMON_FLG_255 if the room's Map_flg
    bit is clear, else clears it. resets the scenario work, runs event 0 of the
    init script (pScdx, task 0) and of the main script (pScd, task 1) for one
    scheduler pass, then runs the sound, colour-change, mirror and sparkle setup
 */
VOID Sce_scheduler_set(VOID);

/*
    per frame: re-applies the room fade, then, unless STOP_SCE is set, starts event
    1 of the room script on task 0 and runs the tasks
 */
VOID Sce_scheduler(VOID);

/*
    runs each active task 0..9 through the opcode table in the ScratchPad:
    SCE_RET_NEXT runs the next opcode, SCE_RET_YIELD ends the task's turn, any other
    result pops the innermost if block's jump target into Data or, with no block open,
    ends the turn. then clears the per-frame work and the At numbers
 */
VOID Sce_scheduler_main(VOID);

#endif      // SCE0_H
