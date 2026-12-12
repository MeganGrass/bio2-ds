/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\flag\FLAG_STOP.H
 */

#ifndef FLAG_STOP_H
#define FLAG_STOP_H

#define STOP_PAD                    (1UL << 24) // G.Stop_flg bits 24-31: G.Key keeps only KEY_PREV/NEXT/CONFIRM/CANCEL; status and config screens and pause blocked (cutscenes)
#define STOP_SCE                    (1UL << 25) // stops the per-frame room script run (Sce_scheduler) and event AOTs (Sce_Event)
#define STOP_BIT26                  (1UL << 26) // no code tests it; named so that STOP_MASK covers bits 24-31
#define STOP_OM                     (1UL << 27) // object-model update gate (Om_move)
#define STOP_ESP                    (1UL << 28) // pauses effect updates in Esp_move, except Ids 0x15, 0x16, 0x1A, 0x1C, 0x28 (and Id 1 in the first pass)
#define STOP_EM                     (1UL << 29) // halts enemy routines; Em_init_move (ROOM.C) clears it while running enemy init
#define STOP_SPL                    (1UL << 30) // stops the sub-player: SPL.C freezes enemy slot 1 by it instead of STOP_EM
#define STOP_PL                     (1UL << 31) // stops the player: Player_move returns, Pl_before tests it; also pauses EM3B's death sequence

#define STOP_MASK                   (STOP_PAD | STOP_SCE | STOP_BIT26 | STOP_OM | \
                                     STOP_ESP | STOP_EM | STOP_SPL | STOP_PL)  // all of bits 24-31

#endif     // FLAG_STOP_H
