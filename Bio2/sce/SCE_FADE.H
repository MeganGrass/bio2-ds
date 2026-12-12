/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\sce\SCE_FADE.H
 */

#ifndef _SCE_FADE_H_
#define _SCE_FADE_H_

// Fade colour channels (Sce_fade_set: Mask_rgb; Fade_set: Mask)
// @scd FADE_MASK flags
#define FADE_MASK_RED   4   // red
#define FADE_MASK_GREEN 2   // green
#define FADE_MASK_BLUE  1   // blue

// Fade blend mode, the semi-transparency rate of the draw mode (Sce_fade_set: Hrate; Fade_set: blend of FADE_ATTR)
// @scd FADE_BLEND enum
#define FADE_BLEND_HALF    0    // 0.5 * background + 0.5 * fade
#define FADE_BLEND_ADD     1    // background + fade
#define FADE_BLEND_SUB     2    // background - fade
#define FADE_BLEND_QUARTER 3    // background + 0.25 * fade

#endif      // _SCE_FADE_H_
