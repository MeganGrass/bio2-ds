/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\def\VIDEO.H
 */

#ifndef _VIDEO_H_
#define _VIDEO_H_

#include "TYPES.H"

#define SCREEN_X            320                     // displayed picture width in pixels
#define SCREEN_Y            240                     // displayed picture height in pixels
#define ScreenRes           ((SCREEN_Y << 16) | SCREEN_X)   // full screen as a packed RECT w/h word
#define SCREEN_X_RGB24      (SCREEN_X * 3 / 2)      // VRAM width of a 24-bit picture, in 16-bit units
#define ScreenRes24         ((SCREEN_Y << 16) | SCREEN_X_RGB24)  // 24-bit full screen as a packed RECT w/h word
#define ASPECT_X            (SCREEN_X / 2)          // screen centre x (SetGeomOffset)
#define ASPECT_Y            (SCREEN_Y / 2)          // screen centre y (SetGeomOffset)
#define ASPECT_RATIO        (SCREEN_X / SCREEN_Y)   // width over height; integer division, so 1
#define ORTHO_X             320                     // width of the 2D drawing space
#define ORTHO_Y             240                     // height of the 2D drawing space
#define ORTHO_SX            (ORTHO_X / SCREEN_X)    // 2D units per screen pixel, x
#define ORTHO_SY            (ORTHO_Y / SCREEN_Y)    // 2D units per screen pixel, y
#define PROJ_DEF            208                     // SetGeomScreen distance: opening, config, status, die demo and sprites; DOOR_EX limit

#define FOCAL_LEN(px)               ((USHORT)((px) * 128.0 + 0.5))  // RCUT.ViewR from a focal length in pixels, rounded to 1/128; for constants
#define FOCAL_PIXELS(view_r)        ((view_r) >> 7)                 // whole pixels of a ViewR value, as SetGeomScreen takes it

// Television standard: NTSC (60 Hz) by default; uncomment REGION_PAL to build a PAL (50 Hz) executable.
// Only it-IT, de-DE, fr-FR, es-ES and en-GB can be built for PAL; en-US and ja-JP cannot (NTSC movies).
// The makefile looks for a line starting with "#define REGION_PAL": it selects the "Europe area" region string
// and the build\PlayStation\disc-<n>-<locale>-pal output folder.
// PAL changes the video mode and display position (MAIN.C), the sequencer tick (SND.C) and the movie
// start sector unit (MOVIE.C). Caption_print doubles the frame number to match the 15 frames/s PAL movies.

//#define REGION_PAL

#if defined(REGION_PAL) && (defined(LOCALE_JA_JP) || defined(LOCALE_EN_US))
#error REGION_PAL is only for the PAL regions (it-IT, de-DE, fr-FR, es-ES, en-GB)
#endif

// Virgin logo movie played first by Logo (MAIN.C); Movie_tbl holds it in rows 18 and 19
#if defined(LOCALE_IT_IT) || defined(LOCALE_DE_DE) || defined(LOCALE_FR_FR) || defined(LOCALE_ES_ES) || defined(LOCALE_EN_GB)
#define PAL_LOGO
#define PAL_LOGO_STR        18      // Movie_tbl row of VIRGIN_STR
#endif

#ifdef REGION_PAL
#define PAL_SCREEN_Y        0x18    // DISPENV.screen.y: first displayed line of the 288-line picture
#define SND_TICK_MODE       SS_TICK50   // SsSetTickMode: sequencer tick follows the 50 Hz vertical sync
#define MOVIE_FREE_UNIT     10      // sectors per Movie_tbl.Free unit (PAL: 10 sectors per frame)
#else
#define SND_TICK_MODE       SS_TICK60   // SsSetTickMode
#define MOVIE_FREE_UNIT     5       // sectors per Movie_tbl.Free unit (NTSC: 5 sectors per frame)
#endif

#endif      // _VIDEO_H_
