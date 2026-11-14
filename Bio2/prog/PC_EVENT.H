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
    per-frame handler for the DOOR LOCK SERVICE terminal
 */
VOID Computer200(VOID);

/*
    per-frame handler for the fingerprint and guest-registration terminal
 */
VOID Computer613(VOID);

/*
    opens a computer terminal window and resets the shared work area
 */
VOID Computer_init(ULONG Cut_no, ULONG Open_flg);

/*
    closes the current computer terminal window and restores the previous background
 */
VOID Computer_exit(ULONG Close_flg);

// message bytes passed to Cprint by Computer200 (case 5, missing/used-up ID card)
extern const UCHAR s_Pc_event_msg_80010c78[4];

// Computer200 and Computer613 message strings
extern const UCHAR s_DOOR_LOCK_SERVICE________________80010bcc[52];     // "DOOR LOCK SERVICE]..."
extern const UCHAR s_Hall_side_doors___2RELEASED_0__80010c00[36];       // "Hall side doors: |2RELEASED|0]"
extern const UCHAR s_Hall_side_doors___2LOCKED_0__80010c24[36];         // "Hall side doors: |2LOCKED|0]"
extern const UCHAR s__The_doors_can_be_unlocked_by_a___80010c48[48];    // "The doors can be unlocked by a |2CARD KEY|0."
extern const UCHAR s__Checking_up_ID_CARD_025__025__0_80010c7c[44];     // "Checking up ID CARD[025.[025.[025.[025."
extern const UCHAR s__OK__Hall_side_doors_lock_releas_80010ca8[36];     // "OK! Hall side doors lock released."
extern const UCHAR s_press_any_key___80010ccc[16];                      // "press any key]>"
extern const UCHAR s_Register_your_fingerprint___80010d0c[28];          // "Register your fingerprint.]"
extern const UCHAR s_UMBRELLA__RODEM__SYSTEM__Ver_5_0_80010d28[56];     // "UMBRELLA \"RODEM\" SYSTEM] ... Ver 5.0]"
extern const UCHAR s_Culture_Experiment_Room_Staff_Re_80010d60[44];     // "Culture Experiment Room Staff Registry.]]"
extern const UCHAR s_Accessing_020__020__020__020__02_80010d8c[40];     // "Accessing[020.[020.[020.[020.[020.]]"
extern const UCHAR s_Enter_your_user_name__80010db4[24];                // "Enter your user name.]>"
extern const UCHAR s_GUEST_80010dcc[8];                                 // "GUEST"
extern const UCHAR s__1This_name_is_not_in_the_resear_80010dd4[52];     // "|1This name is not in the]researcher data base.|0]"
extern const UCHAR s_Register_your_fingerprint__80010e08[28];           // "Register your fingerprint."
extern const UCHAR s_Please_wait_025__025__025__025___80010e24[40];     // "Please wait[025.[025.[025.[025.[025.]"
extern const UCHAR s_Registration_complete____80010e4c[28];             // "Registration complete.]]"
extern const UCHAR s_Guest_registration_is_valid_for_2_80010e68[44];    // "Guest registration is valid]for 24 hours.]"

// packed message continuation bytes shared by Computer200's messages, indexed via pc_mes_ofs
extern UCHAR pc_mes_data[160];

// byte offsets into pc_mes_data for each Computer200 message's continuation text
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

