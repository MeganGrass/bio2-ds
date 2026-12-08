/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\def\REGION_PAL.H
 */

#ifndef _REGION_PAL_H_
#define _REGION_PAL_H_

// Television standard of the build.
// 
// NTSC (60 Hz, 240 lines) is the default and the only one the retail Dual Shock discs use.
// 
// To build a PAL (50 Hz) executable, uncomment REGION_PAL. PAL regions can be built for: it-IT, de-DE, fr-FR, es-ES
// and en-GB (these locales do not imply PAL and can be built for NTSC as well). The NTSC regions (en-US and ja-JP)
// cannot be built for PAL: their movies are NTSC and PAL movies cannot be used with them.
//
// The makefile reads this file: a line that starts with "#define REGION_PAL" selects the "Europe area" region string
// in the executable header and puts the build into build\PlayStation\disc-<n>-<locale>-pal.
//
// PAL changes: video mode and display position (MAIN.C), sound sequencer tick (SND.C), movie start-sector unit
// and movie parameters (MOVIE.C, MOVIE_TBL.H).
// 
// With REGION_PAL, the it-IT, de-DE, fr-FR, es-ES and en-GB locales use the movie table of their retail discs, and the
// movie captions are timed in frames of the 15 frames/s PAL movies (Caption_print doubles the frame number, as the
// retail executables do). Without it they use the NTSC movies: the table of en-us, with the captions of the language
// for it-IT, de-DE, fr-FR and es-ES.

//#define REGION_PAL

#if defined(REGION_PAL) && (defined(LOCALE_JA_JP) || defined(LOCALE_EN_US))
#error REGION_PAL is only for the PAL regions (it-IT, de-DE, fr-FR, es-ES, en-GB)
#endif

// The it-IT, de-DE, fr-FR, es-ES and en-GB locales, whichever television standard they are built for, start with the
// Virgin logo movie (MAIN.C, Logo), and Movie_tbl has the movie in rows 18 and 19 to match retail (en-US and ja-JP) order.
#if defined(LOCALE_IT_IT) || defined(LOCALE_DE_DE) || defined(LOCALE_FR_FR) || defined(LOCALE_ES_ES) || defined(LOCALE_EN_GB)
#define PAL_LOGO
#define PAL_LOGO_STR        18      // Movie_tbl row of VIRGIN_STR, played by Logo
#endif

#ifdef REGION_PAL
#define PAL_SCREEN_Y        0x18    // DISPENV.screen.y: first displayed line of the 288-line PAL picture
#define SND_TICK_MODE       4       // SS_TICK50: sequencer tick follows the 50 Hz vertical sync
#define MOVIE_FREE_UNIT     10      // sectors per Movie_tbl.Free unit: PAL movies use 10 sectors per frame
#else
#define SND_TICK_MODE       1       // SS_TICK60
#define MOVIE_FREE_UNIT     5       // sectors per Movie_tbl.Free unit: NTSC movies use 5 sectors per frame
#endif

#endif      // _REGION_PAL_H_
