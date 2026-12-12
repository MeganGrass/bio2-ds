/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\flag\FLAG_SND_MODE.H
 */

#ifndef FLAG_SND_MODE_H
#define FLAG_SND_MODE_H

#define SOUND_MODE_MONO             (1UL << 0)  // G.Sound_mode (saved as SaveData.Stereo; zeroed only at power-on): mono sound, clear = stereo
#define SOUND_MODE_CHEAT            (1UL << 5)  // infinite-ammo cheat on (MUGEN_CHEAT, item\ITEM.H)
#define SOUND_MODE_MANUAL_AIM       (1UL << 6)  // copy of MUGEN_MANUAL_AIM (item\ITEM.H)
#define SOUND_MODE_VIB_FLG          7           // bit number of SOUND_MODE_PAD_VIB; CONFIG.C shifts by it to pick the vibration sprite
#define SOUND_MODE_PAD_VIB          (1UL << SOUND_MODE_VIB_FLG) // vibration OFF: Pad_set stops both motors

#endif     // FLAG_SND_MODE_H
