/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\PSP.H
 */

#ifndef PSP_H
#define PSP_H

#include <LIBGPU.H>
#include <LIBGTE.H>
#include "DEF\TYPES.H"

// The seven structs from MODEL to BOXLINE are not used by any code in the tree.
struct tagMODEL
{
    UCHAR Be_flg;
    UCHAR Free0;
    SHORT speed;
    SHORT speedy;
    SHORT cdir_y;
    SHORT m[3][3];
    LONG Pos_x;
    LONG Pos_y;
    LONG Pos_z;
    SHORT Old_x;
    SHORT Old_y;
    SHORT Old_z;
    MATRIX workm;
    LINE_F2 prim[2][308];  // two sets of 308 line primitives
};

struct tagPSP_DATA
{
    USHORT nPrim;
    USHORT Padd0;
    ULONG pData_adr;
};

struct tagPXPY
{
    USHORT x;
    USHORT y;
};

struct tagGROUPWK
{
    USHORT Nsprite;
    USHORT Cba;
    USHORT Hot_x;
    USHORT Hot_y;
};

struct tagPARTSWK
{
    UCHAR U;
    UCHAR V;
    UCHAR Ofs_x;
    UCHAR Ofs_y;
    USHORT Z;
    USHORT Flag;
    USHORT W;
    USHORT H;
};

struct tagPARTSST
{
    ULONG Be_flg;
    USHORT Id;
    USHORT No;
    SHORT Tbl_x;
    SHORT Tbl_y;
    USHORT Super;
    USHORT mennseki;
    USHORT Hot_x_old;
    USHORT Hot_y_old;
    UCHAR Mag_x;
    UCHAR Mag_y;
    UCHAR Size_x;
    UCHAR Size_y;
    USHORT Nsprite;
    USHORT Cba;
    USHORT Hot_x;
    USHORT Hot_y;
    UCHAR U;
    UCHAR V;
    UCHAR Ofs_x;
    UCHAR Ofs_y;
    USHORT Z;
    USHORT Flag;
    USHORT W;
    USHORT H;
};

struct tagBOXLINE
{
    LINE_F3 Line0;
    LINE_F3 Line1;
};

// Sprite work entry (4 bytes, array at pPsp_work)
struct PSP
{
    UCHAR be_flg;  // bit 0: active; set by Psp_set, replaced by Psp_ctr
    UCHAR id;      // sprite group id (matched against Pri_be_flg)
    SHORT otz;     // ordering table index
};

extern PSP* pPsp_work;         // sprite work table for the current room cut
extern TSPRT* pPsp_prim[2];    // sprite primitive buffers, one per draw buffer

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
