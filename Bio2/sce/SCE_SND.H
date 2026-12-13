/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\sce\SCE_SND.H
 */

#ifndef _SCE_SND_H_
#define _SCE_SND_H_

// Sound bank (Se_on: bank), the SE_BANK_* numbers of SND.H
// @scd SE_VAB enum
#define SND_DOOR 0  // door
#define SND_ARMS 1  // weapons
#define SND_ROOM 2  // room
#define SND_ENEM 3  // enemy
#define SND_CORE 4  // core (menu sounds)

// BGM channel (Sce_bgm_control: Ch; Snd_bgm_ctr)
// @scd BGM_CH enum
#define BGM_MAIN 0  // main BGM
#define BGM_SUB0 1  // sub BGM channel 0
#define BGM_SUB1 2  // sub BGM channel 1

// BGM operation (Sce_bgm_control: Op; Snd_bgm_ctr)
// @scd BGM_OP enum
#define BGM_NOP     0   // none; the volume and pan still apply
#define BGM_START   1   // start
#define BGM_STOP    2   // stop
#define BGM_RESTART 3   // resume
#define BGM_PAUSE   4   // pause
#define BGM_FADEOUT 5   // fade out

// BGM program (Sce_bgm_control: Prog; Snd_bgm_ctr): the program whose volume and pan are set
// @scd BGM_PROG enum
#define MAIN_VOL   0    // VAB master
#define PROG0_VOL  1    // program 0
#define PROG1_VOL  2    // program 1
#define PROG2_VOL  3    // program 2
#define BGM_PROG_4 4    // program 3

// BGM control bits (Sce_bgmtbl_set: Panvt), OR'ed with the Main and Sub track numbers into one BGMCTR halfword; not pan values
// @scd BGM_PAN flags
#define BGM_PANVT_00 0x0000     // none
#define BGM_PANVT_01 0x0040     // Main bit 6: Seq_ctr[0].Ctrl = 1
#define BGM_PANVT_02 0x4000     // Sub bit 6: Seq_ctr[1].Ctrl = 1
#define BGM_PANVT_03 0x8000     // Sub bit 7: Seq_ctr[2].Ctrl = 1
#define BGM_PANVT_04 0xC000     // Sub bits 6 and 7

// Xa_on Mode: XA sector table
// @scd XA_MODE enum
#define XA_MODE_STAGE 0     // G.pXa_sector
#define XA_MODE_OTHER 1     // Xa_sector00 (any nonzero value); no US room script uses it

#endif      // _SCE_SND_H_
