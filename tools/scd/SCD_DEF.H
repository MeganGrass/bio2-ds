/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  tools\scd\SCD_DEF.H
 */

/*
    Constants of the room-script language (SCD): the operators, flag banks, variable numbers and operand
    values that the opcodes of SCD_OP.H take. Every room script decompiled by scd.exe includes this file
    and SCD_OP.H.

    The constants are split by owner (this file and SCD_OP.H are in tools\scd, the others in Bio2):

        sce\SCE_*.H      compiled into the game: Aot ids and types (SCE_AOT.H), flag banks (SCE_FLAG.H),
                         comparison and arithmetic operators (SCE_OPERATOR.H), work kinds, members and
                         speed (SCE_WORK.H), and sound, door, item, object, fade and sub-player values
                         (SCE_SND.H, SCE_DOOR.H, SCE_ITEM.H, SCE_OM.H, SCE_FADE.H, SCE_PLC.H)
        this file        what only scripts need: the Set operators and on/off values (OFF, ON, SET_TOGGLE),
                         the task slot (TASK_*), the scenario variable numbers (group SCE_VAR) and the
                         sub-player movement flags
        flag\FLAG_*.H    the bit names of the flag banks: FLAG_SYSTEM.H (FLAG_SYSTEM, SYS_*),
                         FLAG_STATUS.H (FLAG_STATUS, STAT_*), FLAG_STOP.H (FLAG_STOP, STOP_*),
                         FLAG_MESSAGE.H (FLAG_MESSAGE, MESS_*), FLAG_ROOM_EM.H and FLAG_ROOM_PL.H
                         (FLAG_ROOM_ENEMY, ROOM_EF_*, ROOM_PF_*), FLAG_ZAPPING.H (FLAG_ZAPPING, ZAPPING_EVENT_*)
        input\PAD_DEF.H  the pad key masks (KEY_*) of Sce_key_ck and Sce_trg_ck

    "// @scd <group> <enum|flags>" starts a group of constants; scd.exe reads these lines. An enum group
    is matched by exact value, a flags group is a bit mask written as its members OR'ed together. A value
    that no member covers stays a plain number, and any number is valid in place of a name.

    Bit numbers: Ck and Set take a bit index counted from the most significant bit. Index n tests the mask
    (0x80000000 >> n) of a 32-bit word, so STOP_PAD (1UL << 24) is bit 7 of FLAG_STOP. The names in
    flag\FLAG_*.H are masks, so a script converts one with BIT(mask):

        Ck(FLAG_STOP, BIT(STOP_PAD), ON)          the same as Ck(FLAG_STOP, 7, ON)
        Set(FLAG_STATUS, BIT(STAT_CINESCO), ON)   the same as Set(FLAG_STATUS, 27, ON)

    BIT is a constant expression of the compiler and of scd.exe alike, so the script is plain C. It takes
    a mask with exactly one of the 32 low bits set, a name or a number (BIT(0x40)). The names a script
    can use, by bank:

        FLAG_SYSTEM      SYS_*            BIT(SYS_WESTERN_VER)
        FLAG_STATUS      STAT_*           BIT(STAT_CINESCO)
        FLAG_STOP        STOP_*           BIT(STOP_PAD)
        FLAG_MESSAGE     MESS_*           BIT(MESS_CANCEL)
        FLAG_ROOM_ENEMY  ROOM_EF_*        BIT(ROOM_EF_04)                Room_enemy_flg, the low half of the word
                         ROOM_PF_*        BIT(ROOM_PF_STATE_A << 16)     Room_player_flg, the high half
        FLAG_ZAPPING     ZAPPING_EVENT_*  the value is the bit index already: ZAPPING_EVENT_5, no BIT

    The argument of BIT is always the mask of the whole 32-bit word, which is why the ROOM_PF_* masks
    (the bits of a 16-bit field) are shifted into the high half.

    The same bit operand appears in the payload of a SCE_FLAG_CHG trigger area (Data0 is the bank, Data1
    the bit). scd.exe checks that a name belongs to the bank of its operand and refuses a mask name written
    without BIT(), because it would be taken as an index. A bit without a name of the prefixes above, and
    every bit of the other banks, is written as a number.
 */

#ifndef SCD_DEF_H
#define SCD_DEF_H

#include "../../Bio2/sce/SCE_AOT.H"
#include "../../Bio2/sce/SCE_DOOR.H"
#include "../../Bio2/sce/SCE_FADE.H"
#include "../../Bio2/sce/SCE_FLAG.H"
#include "../../Bio2/sce/SCE_ITEM.H"
#include "../../Bio2/sce/SCE_OM.H"
#include "../../Bio2/sce/SCE_OPERATOR.H"
#include "../../Bio2/sce/SCE_PLC.H"
#include "../../Bio2/sce/SCE_SND.H"
#include "../../Bio2/sce/SCE_WORK.H"
#include "../../Bio2/flag/FLAG_SYSTEM.H"
#include "../../Bio2/flag/FLAG_STATUS.H"
#include "../../Bio2/flag/FLAG_STOP.H"
#include "../../Bio2/flag/FLAG_MESSAGE.H"
#include "../../Bio2/flag/FLAG_ROOM_EM.H"
#include "../../Bio2/flag/FLAG_ROOM_PL.H"
#include "../../Bio2/flag/FLAG_ZAPPING.H"
#include "../../Bio2/input/PAD_DEF.H"

// Bit index of a flag mask, counted from the most significant bit of the 32-bit word: BIT(1UL << 31) is 0,
// BIT(1UL << 0) is 31. The mask must have exactly one bit set. Ck, Set and the SCE_FLAG_CHG payload take the result.
#define BIT(mask) (31 - (((mask) & 0xAAAAAAAAUL) != 0) - 2 * (((mask) & 0xCCCCCCCCUL) != 0) \
                      - 4 * (((mask) & 0xF0F0F0F0UL) != 0) - 8 * (((mask) & 0xFF00FF00UL) != 0) \
                      - 16 * (((mask) & 0xFFFF0000UL) != 0))

// Set operators (Set: Operator; the Data2 operand of a SCE_FLAG_CHG Aot): clear, set or invert the bit
// selected by Flag and Bit. The Aot handler treats every nonzero Data2 as ON.
// @scd SET_OP enum
#define OFF        0 // off: clear the bit (Set), or test for clear (Ck)
#define ON         1 // on: set the bit (Set), or test for set (Ck)
#define SET_TOGGLE 7 // invert the bit

// On/off values (Ck: OnOff, Cut_auto, Flr_set). Ck tests for the bit being set when OnOff is nonzero and
// for it being clear when OnOff is 0. Cut_auto: 1 clears STAT_CAM_LOCK (automatic camera cuts), any other
// value sets it.
// @scd ONOFF enum
#define OFF 0 // off: clear the bit (Set), or test for clear (Ck)
#define ON  1 // on: set the bit (Set), or test for set (Ck)

// Script task slot (Evt_exec: Task_level). Slots 0-9 are the room script tasks; slots 0 and 1 are
// the per-frame and the room-entry task and are never picked automatically.
// @scd TASK_LEVEL enum
#define TASK_ANY 0xFF // the first free slot of 2-9 (the last one is reused when all are busy)

// Scenario variables (Cmp, Save, Copy, Calc, Calc2, Work_copy, Member_set2, Member_copy, Member_calc2, Switch,
// For2: the Flag and Work_no operands). The number indexes one run of SHORTs that starts at
// G.SaveData.F_atari (the order of the fields of the save data in MEM_CARD.H). Switch and For2 index
// from F_atari; the other handlers address the cell as Sce_work[number - 4], so numbers 0-3 reach the
// four SHORTs in front of Sce_work.
// All variables are signed 16 bit.
// @scd SCE_VAR enum
#define VAR_F_ATARI          0x00 // F_atari: front collision of the last Aot test, reset to -1 every frame
#define VAR_U_ATARI          0x01 // U_atari: collision at the actor position, reset to -1 every frame
#define USE_ID               0x02 // Use_id: item Id the player used on the area, reset to -1 every frame
#define VAR_GET_ID           0x03 // Get_id: item Id the player picked up, reset to -1 every frame
#define VAR_SCE_WORK_0       0x04 // Sce_work[0]: general script variable
#define VAR_SCE_WORK_1       0x05 // Sce_work[1]
#define VAR_SCE_WORK_2       0x06 // Sce_work[2]
#define VAR_SCE_WORK_3       0x07 // Sce_work[3]
#define VAR_SCE_WORK_4       0x08 // Sce_work[4]
#define VAR_SCE_WORK_5       0x09 // Sce_work[5]
#define VAR_SCE_WORK_6       0x0A // Sce_work[6]
#define VAR_SCE_WORK_7       0x0B // Sce_work[7]
#define VAR_DSCE_WORK_0      0x0C // DSce_work[0]: door scene variable; DOOR.C loads [0]-[3] from the door record
#define VAR_DSCE_WORK_1      0x0D // DSce_work[1]
#define VAR_DSCE_WORK_2      0x0E // DSce_work[2]
#define VAR_DSCE_WORK_3      0x0F // DSce_work[3]
#define VAR_TMP_0            0x10 // Sce_tmp_work[0]: scratch variable
#define VAR_TMP_1            0x11 // Sce_tmp_work[1]
#define VAR_TMP_2            0x12 // Sce_tmp_work[2]
#define VAR_TMP_3            0x13 // Sce_tmp_work[3]
#define VAR_TMP_4            0x14 // Sce_tmp_work[4]
#define VAR_TMP_5            0x15 // Sce_tmp_work[5]
#define VAR_TMP_6            0x16 // Sce_tmp_work[6]
#define VAR_TMP_7            0x17 // Sce_tmp_work[7]
#define VAR_STAGE_NO         0x18 // Stage_no: current stage
#define VAR_ROOM_NO          0x19 // Room_no: current room
#define CUT_NO               0x1A // Cut_no: current camera cut
#define ROOM_NO_OLD          0x1B // Room_no_old: room the player came from
#define CUT_NO_OLD           0x1C // Cut_no_old: previous camera cut
#define RANDOM               0x1D // Sce_random: new random value every frame and on every Sce_rnd
#define VAR_PLAYER_LIFE      0x1E // Player_life: in Extreme Battle the life class that selects the starting item set
#define VAR_TIMER            0x1F // Sce_timer: not counted by engine code; TITLE.C, RESULT.C, ENDING.C store a level number
#define CHG_PL               0x20 // Change_player: player Id ROOM.C switches to at room load
#define VAR_DEF_EM_SET       0x21 // Def_em_set: set to -1 at room start; no other engine use
#define VAR_DEF_AOT_SET      0x22 // Def_aot_set: set to -1 at room start; no other engine use
#define CDOWN_TIMER          0x23 // Count_down_timer: game timer in seconds, counted by Game_loop

// Sub-player movement flags (Plc_motion: Sce_flg; Plc_flg: Num): the bits of the Sce_flg word of the
// sub-player work, the same names and values as in Bio2\em\EM_BE.H.
// @scd SCE_FLG flags
#ifndef SCE_FLG_FOOT_LOCK_R
#define SCE_FLG_FOOT_LOCK_R      (1UL << 0) // Foot_set_pl keeps foot 0 (parts 2-4) planted after every Spl_Scenario call
#define SCE_FLG_FOOT_LOCK_L      (1UL << 1) // Foot_set_pl keeps foot 1 (parts 5-7) planted after every Spl_Scenario call
#define SCE_FLG_LOOP_ON          (1UL << 2) // a finished motion or move stays in its routine; Plc_dest does not restart it
#define SCE_FLG_DOUBLE_SPEED     (1UL << 3) // Spl_sce_mv00/04 advance the motion a second time per call
#define SCE_FLG_HALF_SPEED       (1UL << 4) // the Routine_1 handler runs only while SCE_FLG_HALF_SPEED_PHASE is clear
#define SCE_FLG_HALF_SPEED_PHASE (1UL << 5) // inverted on every Spl_Scenario call
#define SCE_FLG_NO_HOKAN         (1UL << 6) // Spl_sce_mv00/04 start with PL_HOKAN_NONE instead of PL_HOKAN_NORMAL
#define SCE_FLG_REVERSE          (1UL << 7) // Spl_sce_mv00/04 play the motion backwards (JOINT_REV; also Spd_get's R_flg)
#define SCE_FLG_SPD_INIT         (1UL << 8) // Spl_sce_mv04 calls Spd_get on entry
#endif

#endif      // SCD_DEF_H
