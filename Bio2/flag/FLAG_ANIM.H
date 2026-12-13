/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\flag\FLAG_ANIM.H
 */

#ifndef FLAG_ANIM_H
#define FLAG_ANIM_H

#define MoveFlag(pEm, mask)     (*(pEm)->pNow_seq & (mask))                             // the flag bits selected by mask in the current frame word of the motion
#define MoveWord(pEm)           (*(pEm)->pNow_seq)                                      // the whole frame word: bits 0-11 keyframe, the rest frame flags
#define SEQ_KEY_MASK            0x00000FFF                                              // frame word: keyframe number in the Kan data
#define SEQ_NULL_SKIP           0x00008000                                              // frame word: get_null_pos reads the next word without this bit instead

#define SEQ_STEP_FOOT           0x00002000                                              // player/partner: foot of the step; alone, it gates Foot_set_pl in PLAYER.C
#define SEQ_STEP_FOOT_SFT       13                                                      // shift of SEQ_STEP_FOOT
#define SEQ_STEP                0x00004000                                              // player/partner: footstep on this frame (Snd_se_walk)
#define MoveStepFoot(pEm)       (MoveFlag(pEm, SEQ_STEP_FOOT) >> SEQ_STEP_FOOT_SFT)     // foot 0 (right) or 1 (left); PartsFoot gives its part number

#define SEQ_WEP_SE              0x00100000                                              // weapon motion: play the arms bank SE numbered by bits 16-19
#define SEQ_WEP_EJECT           0x00200000                                              // weapon motion: magazine drop (ITEM_13: an effect) if STATUS_FLG_TAMA_CK is set
#define SEQ_WEP_RELOAD          0x00400000                                              // weapon motion: Tama_reload point
#define SEQ_WEP_SE_NO_SFT       16                                                      // shift of the weapon SE number
#define MoveWepSeNo(pEm)        ((MoveWord(pEm) >> SEQ_WEP_SE_NO_SFT) & 0xF)            // weapon SE number of this frame

#define SEQ_EM_SE               0x08000000                                              // enemy motion: play the enemy bank SE numbered by bits 28-31
#define SEQ_EM_SE_NO_SFT        28                                                      // shift of the enemy SE number
#define SEQ_EM_SE_MASK          0xF8000000                                              // enemy SE request bit and number together
#define SEQ_EM_SE_REQ(no)       (SEQ_EM_SE | ((ULONG)(no) << SEQ_EM_SE_NO_SFT))         // value under SEQ_EM_SE_MASK that requests enemy SE no
#define MoveEmSeNo(pEm)         (MoveWord(pEm) >> SEQ_EM_SE_NO_SFT)                     // enemy SE number of this frame

#endif      // FLAG_ANIM_H
