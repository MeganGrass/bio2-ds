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
#define SND_TICK_MODE       4       // SS_TICK50: sequencer tick follows the 50 Hz vertical sync
#define MOVIE_FREE_UNIT     10      // sectors per Movie_tbl.Free unit (PAL: 10 sectors per frame)
#else
#define SND_TICK_MODE       1       // SS_TICK60
#define MOVIE_FREE_UNIT     5       // sectors per Movie_tbl.Free unit (NTSC: 5 sectors per frame)
#endif

#endif      // _REGION_PAL_H_
