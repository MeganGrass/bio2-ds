/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\def\MEM_OVL.C
 */

#include "TYPES.H"

#define RDATA RAM_SECTION(".rdata")

extern ULONG
    _TITLE_obj,
    _DIEDEMO_obj,
    _ENDING_obj,
    _MEM_CARD_obj,
    _SELECT_obj,
    _CONFIG_obj,
    _OPENING_obj,
    _STAGE1_obj,
    _RESULT_obj,
    __sbss_obj;

static ULONG* Rdata_org RDATA       = (ULONG*)0x80200000;   // 
ULONG* Block_adr RDATA              = (ULONG*)0x80200000;   // 
ULONG* Floor_adr RDATA              = (ULONG*)0x80200000;   // 
ULONG* T_Psp_adr RDATA              = (ULONG*)0x80200000;   // 
ULONG* Light_adr RDATA              = (ULONG*)0x80200000;   // 
ULONG* Sc_atari_adr RDATA           = (ULONG*)0x80200000;   // 
ULONG* T_Snd_adr RDATA              = (ULONG*)0x80200000;   // 
ULONG* T_Esp_adr RDATA              = (ULONG*)0x80200000;   // 
ULONG* T_em_set_adr RDATA           = (ULONG*)0x80200000;   // 
ULONG* T_sce_at_adr RDATA           = (ULONG*)0x80200000;   // 
ULONG* pTitle_adr RDATA             = &_TITLE_obj;          // 
ULONG* Diedemo_adr RDATA            = &_DIEDEMO_obj;        // 
ULONG* pEnding_adr RDATA            = &_ENDING_obj;         // 
ULONG* pMemCard_adr RDATA           = &_MEM_CARD_obj;       // 
ULONG* pSelect_adr RDATA            = &_SELECT_obj;         // 
ULONG* pConfig_adr RDATA            = &_CONFIG_obj;         // 
ULONG* pOpening_adr RDATA           = &_OPENING_obj;        // 
CODE_PTR pStage6_sce RDATA	        = 0;                    // 
ULONG* pUnknown RDATA               = (ULONG*)0x80703b50;   // 
ULONG* pResult_adr RDATA            = &_RESULT_obj;         // 
ULONG* pStage_adr RDATA             = &_STAGE1_obj;         // 
static ULONG* Sbss_org RDATA        = &__sbss_obj;          // 
