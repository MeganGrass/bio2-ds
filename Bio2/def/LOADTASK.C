/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\def\LOADTASK.C
 */

#include "TYPES.H"
#include "DEF\MEM_MAP.H"

#define RDATA RAM_SECTION(".rdata")

extern ULONG _TITLE_obj;    // TITLE.BIN load address symbol
extern ULONG _DIEDEMO_obj;    // DIEDEMO.BIN load address symbol
extern ULONG _ENDING_obj;    // ENDING.BIN load address symbol
extern ULONG _MEM_CARD_obj;    // MEM_CARD.BIN load address symbol
extern ULONG _SELECT_obj;    // SELECT.BIN load address symbol
extern ULONG _CONFIG_obj;    // CONFIG.BIN load address symbol
extern ULONG _OPENING_obj;    // OPENING.BIN load address symbol
extern ULONG _STAGE1_obj;    // STAGE1.BIN load address symbol
extern ULONG _RESULT_obj;    // RESULT.BIN load address symbol
extern ULONG __sbss_obj;    // .sbss address symbol

static ULONG* Rview_adr RDATA = KSEG0_DEBUG;    // first cell of the table; no code reads it
ULONG* Block_adr RDATA = KSEG0_DEBUG;    // no code references it
ULONG* Floor_adr RDATA = KSEG0_DEBUG;    // no code references it
ULONG* T_Psp_adr RDATA = KSEG0_DEBUG;    // no code references it
ULONG* Light_adr RDATA = KSEG0_DEBUG;    // no code references it
ULONG* Sc_atari_adr RDATA = KSEG0_DEBUG;    // no code references it
ULONG* T_Snd_adr RDATA = KSEG0_DEBUG;    // no code references it
ULONG* T_Esp_adr RDATA = KSEG0_DEBUG;    // no code references it
ULONG* T_em_set_adr RDATA = KSEG0_DEBUG;    // no code references it
ULONG* T_sce_at_adr RDATA = KSEG0_DEBUG;    // no code references it
ULONG* Title_adr RDATA = &_TITLE_obj;     // TITLE.BIN load destination
ULONG* Diedemo_adr RDATA = &_DIEDEMO_obj;    // DIEDEMO.BIN load destination
ULONG* Ending_adr RDATA = &_ENDING_obj;     // ENDING.BIN load destination
ULONG* Mem_card_adr RDATA = &_MEM_CARD_obj;    // MEM_CARD.BIN load destination
ULONG* Select_adr RDATA = &_SELECT_obj;     // SELECT.BIN load destination
ULONG* Config_adr RDATA = &_CONFIG_obj;     // CONFIG.BIN load destination
ULONG* Opening_adr RDATA = &_OPENING_obj;     // OPENING.BIN load destination
CODE_PTR pEx_battle RDATA = 0;     // set to Ex_Battle_main by STAGE6.C; GAME.C runs it as a task
ULONG* pUnknown RDATA = UNKNOWN_ADDR;    // fixed RAM pointer, unreferenced by game code
ULONG* Result_adr RDATA = &_RESULT_obj;     // RESULT.BIN load destination
ULONG* Stage_adr RDATA = &_STAGE1_obj;     // STAGE1..STAGE7.BIN load destination
static ULONG* Sbss_adr RDATA = &__sbss_obj;    // address of the __sbss_obj linker symbol; no code reads it
