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

#include "TYPES.H"

typedef struct PSP
{
    UCHAR be_flg;   // bit 0: active; Psp_set sets 1, Psp_ctr stores any value
    UCHAR id;       // sprite group id, tested against the cut's Pri_be_flg
    SHORT otz;      // OT index
} PSP;

typedef struct GROUPWK
{
    USHORT Nsprite; // sprite records in the group
    USHORT Cba;     // not read (Psp_set uses CLUT id 0x7800)
    SHORT Hot_x;    // x offset added to each record's Ofs_x
    SHORT Hot_y;    // y offset added to each record's Ofs_y
} GROUPWK;

typedef struct PARTSWK
{
    UCHAR U;        // source u (read with V as one halfword)
    UCHAR V;        // source v
    UCHAR Ofs_x;    // x relative to the group's Hot_x
    UCHAR Ofs_y;    // y relative to the group's Hot_y
    USHORT Z;       // OT index
    USHORT Flag;    // width and height of a square sprite; 0: W and H follow
    USHORT W;       // width, only when Flag == 0 (else the record is 8 bytes)
    USHORT H;       // height, only when Flag == 0
} PARTSWK;

/*
    reserves the sprite work table (nSprite_max PSP entries) from the free
    work area
 */
VOID Psp_init0(VOID);

/*
    reserves the two sprite primitive buffers (nSprite_max TSPRTs each) from
    the free work area
 */
VOID Psp_init1(VOID);

/*
    loads the current cut's sprite table: sets pRoom->nSprite (0 when the table
    starts with 0xFFFFFFFF), marks the work entries active with their OT index
    and group id (counting down from the group count to 1), and writes each
    sprite's colour, position, uv and size into both primitive buffers

    the table is a word holding the group count (low half) and total sprite
    count (high half), one GROUPWK per group, then the PARTSWK records
 */
VOID Psp_set(VOID);

/*
    sets the geometry offset to (160, 120) and adds every active sprite whose
    group bit is set in the cut's Pri_be_flg to the OT
 */
VOID Psp_trans(VOID);

/*
    sets be_flg of every sprite in a group; no caller found

    psp_id    sprite group id
    st        new be_flg value
 */
VOID Psp_ctr(UCHAR psp_id, UCHAR st);

#endif      // PSP_H
