/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\PC_EVENT.H
 */

#ifndef PC_EVENT_H
#define PC_EVENT_H

#include "DEF\TYPES.H"

// no code references the MES_*, DUMMY*, E1_* or E2_* enumerators below
enum
{
    MES_A00,
    MES_A10,
    MES_A11,
    MES_A20,
    MES_A21,
    MES_CARD00,
    MES_CARD01,
    MES_CARD10,
    MES_CARD20,
    MES_PRESS,
};

enum
{
    DUMMY0,
    DUMMY1,
    MES_613_0,
    MES_613_1,
    MES_613_2,
    MES_613_3,
    MES_613_4,
    MES_613_5,
    MES_613_6,
    MES_613_7,
    MES_613_8,
    MES_613_9,
};

enum
{
    E1_INIT,
    E1_A1,
    E1_A3,
    E1_A8,
    E1_A9,
    E1_A10,
    E1_A11,
    E1_A12,
    E1_A13,
    E1_PRESS_KEY,
    E1_PRESS_KEY2,
    E1_EXIT,
    E1_EXIT2,
    E1_EXIT3,
};

enum
{
    E2_INIT,
    E2_SET_UP,
    E2_SET_UP2,
    E2_SET_UP3,
    E2_INPUT1,
    E2_INPUT2,
    E2_NO_GUEST,
    E2_GUEST,
    E2_ENTRY_END,
    E2_ENTRY_END2,
    E2_ENTRY_END3,
    E2_EXIT,
    E2_EXIT2,
};

/*
    per-frame handler for the DOOR LOCK SERVICE terminal, stepped by
    G.Up_eve_rtn: shows whether the hall side doors are locked, offers to use
    the ID card (item 0x35), and on use consumes it, sets Common_flg bit 0x46
    and plays the unlock cuts. draws the console and window each frame
 */
VOID Computer200(VOID);

/*
    per-frame handler for the fingerprint and guest-registration terminal,
    stepped by G.Up_eve_rtn: user name entry, where "GUEST" sets
    STAT_GUEST_REG and Common_flg bit 0x5B; when entered with STAT_GUEST_REG
    set it shows the registration-complete pages and clears that flag. draws
    the console and window each frame
 */
VOID Computer613(VOID);

/*
    reset the console, sprites and keyboard cursor in pCom_work, save
    G.Next_cut_no, switch to cut Cut_no and sleep one frame; with Open_flg,
    play a sound and animate the window frame open, sleeping until done
 */
VOID Computer_init(ULONG Cut_no, ULONG Open_flg);

/*
    end the terminal: with Close_flg, play a sound and animate the frame
    closed; then clear the event state, release the work area, restore the
    saved cut, resume task 0 and end this task
 */
VOID Computer_exit(ULONG Close_flg);

// "]" (new line), passed to Cprint by Computer200 state 5 when the ID card is not held or
// Moji.Mess_flg bit 0 is set after the prompt
extern const UCHAR s_Pc_event_msg_80010c78[4];

// Computer200 and Computer613 message strings
extern const UCHAR s_Computer200_header_msg[52];     // "DOOR LOCK SERVICE]..."
extern const UCHAR s_Computer200_hall_doors_released_msg[36];       // "Hall side doors: |2RELEASED|0]"
extern const UCHAR s_Computer200_hall_doors_locked_msg[36];         // "Hall side doors: |2LOCKED|0]"
extern const UCHAR s__The_doors_can_be_unlocked_by_a___80010c48[48];    // "The doors can be unlocked by a |2CARD KEY|0."
extern const UCHAR s_Pc_event_checking_id_card_msg[44];     // "Checking up ID CARD[025.[025.[025.[025."
extern const UCHAR s_Pc_event_doors_lock_released_msg[36];     // "OK! Hall side doors lock released."
extern const UCHAR Pc_event_press_any_key_msg[16];                      // "press any key]>"
extern const UCHAR s_Register_your_fingerprint___80010d0c[28];          // "Register your fingerprint.]"
extern const UCHAR s_UMBRELLA__RODEM__SYSTEM__Ver_5_0_80010d28[56];     // "UMBRELLA \"RODEM\" SYSTEM] ... Ver 5.0]"
extern const UCHAR s_C613_staff_registry_title_msg[44];     // "Culture Experiment Room Staff Registry.]]"
extern const UCHAR s_C613_accessing_msg[40];     // "Accessing[020.[020.[020.[020.[020.]]"
extern const UCHAR s_C613_enter_user_name_msg[24];                // "Enter your user name.]>"
extern const UCHAR s_GUEST_80010dcc[8];                                 // "GUEST"
extern const UCHAR s_Pc_event_name_not_registered_msg[52];     // "|1This name is not in the]researcher data base.|0]"
extern const UCHAR s_Register_your_fingerprint__80010e08[28];           // "Register your fingerprint."
extern const UCHAR s_Please_wait_025__025__025__025___80010e24[40];     // "Please wait[025.[025.[025.[025.[025.]"
extern const UCHAR s_Registration_complete____80010e4c[28];             // "Registration complete.]]"
extern const UCHAR s_C613_guest_reg_valid_24h_msg[44];    // "Guest registration is valid]for 24 hours.]"

// byte data indexed via pc_mes_ofs; Computer200 stores pointers into it that are never read
extern UCHAR pc_mes_data[160];

// byte offsets into pc_mes_data used by Computer200
extern USHORT pc_mes_ofs[10];

// Computer200 state values
enum
{
    C200_INIT = 0x0,
    C200_EXIT_1 = 0xB,
};

// Computer613 state values
enum
{
    C613_ENTER_USER_NAME = 0x4,
    C613_KEYBOARD_NAME = 0x5,
    C613_EXIT_1 = 0xB,
    C613_EXIT_0 = 0xC,
};

#endif // PC_EVENT_H

