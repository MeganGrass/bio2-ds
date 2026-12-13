/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\ovl\TASK_ADDR.C
 */

#include "TYPES.H"
#include "MEM_MAP.H"

#define RAM_SECTION(s) __attribute__ ((section (s)))  // place a variable in section s; makefile.link sets where it goes

#define RDATA RAM_SECTION(".rdata")

extern ULONG _TITLE_obj;
extern ULONG _DIEDEMO_obj;
extern ULONG _ENDING_obj;
extern ULONG _MEM_CARD_obj;
extern ULONG _SELECT_obj;
extern ULONG _CONFIG_obj;
extern ULONG _OPENING_obj;
extern ULONG _STAGE1_obj;
extern ULONG _RESULT_obj;
extern ULONG __sbss_obj;

static ULONG* Rview_adr RDATA = KSEG0_DEBUG; // unreferenced
ULONG* Block_adr RDATA = KSEG0_DEBUG;        // unreferenced
ULONG* Floor_adr RDATA = KSEG0_DEBUG;        // unreferenced
ULONG* T_Psp_adr RDATA = KSEG0_DEBUG;        // unreferenced
ULONG* Light_adr RDATA = KSEG0_DEBUG;        // unreferenced
ULONG* Sc_atari_adr RDATA = KSEG0_DEBUG;     // unreferenced
ULONG* T_Snd_adr RDATA = KSEG0_DEBUG;        // unreferenced
ULONG* T_Esp_adr RDATA = KSEG0_DEBUG;        // unreferenced
ULONG* T_em_set_adr RDATA = KSEG0_DEBUG;     // unreferenced
ULONG* T_sce_at_adr RDATA = KSEG0_DEBUG;     // unreferenced
ULONG* Title_adr RDATA = &_TITLE_obj;        // TITLE.BIN load address
ULONG* Diedemo_adr RDATA = &_DIEDEMO_obj;    // DIEDEMO.BIN load address
ULONG* Ending_adr RDATA = &_ENDING_obj;      // ENDING.BIN load address
ULONG* Mem_card_adr RDATA = &_MEM_CARD_obj;  // MEM_CARD.BIN load address
ULONG* Select_adr RDATA = &_SELECT_obj;      // SELECT.BIN load address
ULONG* Config_adr RDATA = &_CONFIG_obj;      // CONFIG.BIN load address
ULONG* Opening_adr RDATA = &_OPENING_obj;    // OPENING.BIN load address
CODE_PTR pEx_battle RDATA = 0;               // Extreme Battle task entry, set by STAGE6.C, run by GAME.C
ULONG* pUnknown RDATA = UNKNOWN_ADDR;        // fixed RAM address, unreferenced
ULONG* Result_adr RDATA = &_RESULT_obj;      // RESULT.BIN load address
ULONG* Stage_adr RDATA = &_STAGE1_obj;       // STAGE1-STAGE7.BIN load address
static ULONG* Sbss_adr RDATA = &__sbss_obj;  // address of __sbss_obj, unreferenced
