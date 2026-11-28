/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\def\MEM_OVL.C
 */

#include "TYPES.H"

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

static ULONG* Rview_adr RDATA = (ULONG*)0x80200000;    // first cell of the table; no code reads it
ULONG* Block_adr RDATA = (ULONG*)0x80200000;    // no code references it
ULONG* Floor_adr RDATA = (ULONG*)0x80200000;    // no code references it
ULONG* T_Psp_adr RDATA = (ULONG*)0x80200000;    // no code references it
ULONG* Light_adr RDATA = (ULONG*)0x80200000;    // no code references it
ULONG* Sc_atari_adr RDATA = (ULONG*)0x80200000;    // no code references it
ULONG* T_Snd_adr RDATA = (ULONG*)0x80200000;    // no code references it
ULONG* T_Esp_adr RDATA = (ULONG*)0x80200000;    // no code references it
ULONG* T_em_set_adr RDATA = (ULONG*)0x80200000;    // no code references it
ULONG* T_sce_at_adr RDATA = (ULONG*)0x80200000;    // no code references it
ULONG* Title_adr RDATA = &_TITLE_obj;     // TITLE.BIN load destination
ULONG* Diedemo_adr RDATA = &_DIEDEMO_obj;    // DIEDEMO.BIN load destination
ULONG* Ending_adr RDATA = &_ENDING_obj;     // ENDING.BIN load destination
ULONG* Mem_card_adr RDATA = &_MEM_CARD_obj;    // MEM_CARD.BIN load destination
ULONG* Select_adr RDATA = &_SELECT_obj;     // SELECT.BIN load destination
ULONG* Config_adr RDATA = &_CONFIG_obj;     // CONFIG.BIN load destination
ULONG* Opening_adr RDATA = &_OPENING_obj;     // OPENING.BIN load destination
CODE_PTR pStage6_sce RDATA = 0;    // set to Stage6_main by STAGE6.C; GAME.C runs it as a task
ULONG* pUnknown RDATA = (ULONG*)0x80703B50;    // fixed RAM pointer, unreferenced by game code
ULONG* Result_adr RDATA = &_RESULT_obj;     // RESULT.BIN load destination
ULONG* Stage_adr RDATA = &_STAGE1_obj;     // STAGE1..STAGE7.BIN load destination
static ULONG* Sbss_adr RDATA = &__sbss_obj;    // address of the __sbss_obj linker symbol; no code reads it
