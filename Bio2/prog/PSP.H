/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\PSP.H
 */

#ifndef PSP_H
#define PSP_H

#include "DEF\TYPES.H"

// Sprite work entry (4 bytes, array at pPsp_work)
struct PSP
{
    UCHAR be_flg;  // bit 0: active; set by Psp_set, replaced by Psp_ctr
    UCHAR id;      // sprite group id (matched against Pri_be_flg)
    SHORT otz;     // ordering table index
};

/*
    reserves the sprite work table (nSprite_max 4-byte entries) from the
    free work area
 */
VOID Psp_init0(VOID);

/*
    reserves the two primitive buffers (nSprite_max TSPRTs each) from the
    free work area
 */
VOID Psp_init1(VOID);

/*
    reads the current cut's sprite table: sets pRoom->nSprite (0 if the table
    starts with 0xFFFFFFFF), then fills the work entries as active, with
    their otz and a group id that counts down from the group count (first
    group) to 1, and writes each sprite's colour, position, uv and size into
    both primitive buffers
 */
VOID Psp_set(VOID);

/*
    sets the geometry offset to (160, 120) and adds to the OT every active
    sprite whose group bit is set in the current cut's Pri_be_flg
 */
VOID Psp_trans(VOID);

/*
    sets be_flg of every sprite in group psp_id to st. no caller found
 */
VOID Psp_ctr(UCHAR psp_id, UCHAR st);

#endif // PSP_H
