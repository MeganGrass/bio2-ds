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

struct tagMODEL
{
    UCHAR Be_flg;          // active flag
    UCHAR Free0;           // unused
    SHORT speed;           // movement speed
    SHORT speedy;          // vertical speed
    SHORT cdir_y;          // current y direction
    SHORT m[3][3];         // rotation matrix
    LONG Pos_x;            // world x position
    LONG Pos_y;            // world y position
    LONG Pos_z;            // world z position
    SHORT Old_x;           // previous x position
    SHORT Old_y;           // previous y position
    SHORT Old_z;           // previous z position
    MATRIX workm;          // GTE work matrix
    LINE_F2 prim[2][308];  // line primitives, per draw buffer
};

struct tagPSP_DATA
{
    USHORT nPrim;      // primitive count
    USHORT Padd0;      // padding/alignment
    ULONG pData_adr;   // primitive buffer address
};

struct tagPXPY
{
    USHORT x;  // x coordinate
    USHORT y;  // y coordinate
};

struct tagGROUPWK
{
    USHORT Nsprite;  // sprite count
    USHORT Cba;      // CLUT/bank address
    USHORT Hot_x;    // hotspot x offset
    USHORT Hot_y;    // hotspot y offset
};

struct tagPARTSWK
{
    UCHAR U;      // texture u coordinate
    UCHAR V;      // texture v coordinate
    UCHAR Ofs_x;  // x offset
    UCHAR Ofs_y;  // y offset
    USHORT Z;     // ordering table index
    USHORT Flag;  // sprite flags
    USHORT W;     // width
    USHORT H;     // height
};

struct tagPARTSST
{
    ULONG Be_flg;        // active flags
    USHORT Id;           // part id
    USHORT No;           // part number
    SHORT Tbl_x;         // table x offset
    SHORT Tbl_y;         // table y offset
    USHORT Super;        // superimpose flag
    USHORT mennseki;     // projected area
    USHORT Hot_x_old;    // previous hotspot x
    USHORT Hot_y_old;    // previous hotspot y
    UCHAR Mag_x;         // x magnification
    UCHAR Mag_y;         // y magnification
    UCHAR Size_x;        // x size
    UCHAR Size_y;        // y size
    USHORT Nsprite;      // sprite count
    USHORT Cba;          // CLUT/bank address
    USHORT Hot_x;        // hotspot x offset
    USHORT Hot_y;        // hotspot y offset
    UCHAR U;             // texture u coordinate
    UCHAR V;             // texture v coordinate
    UCHAR Ofs_x;         // x offset
    UCHAR Ofs_y;         // y offset
    USHORT Z;            // ordering table index
    USHORT Flag;         // sprite flags
    USHORT W;            // width
    USHORT H;            // height
};

struct tagBOXLINE
{
    LINE_F3 Line0;  // first box edge
    LINE_F3 Line1;  // second box edge
};

// Sprite work entry (4 bytes, array at pPsp_work)
struct PSP
{
    UCHAR be_flg;  // bit 0: active, set by Psp_set/Psp_ctr
    UCHAR id;      // sprite group id (matched against Pri_be_flg)
    SHORT otz;     // ordering table index
};

extern PSP* pPsp_work;         // sprite work table for the current room cut
extern TSPRT* pPsp_prim[2];    // active-sprite primitive buffers, one per draw buffer

/*
    Psp_init0 and Psp_init1 reset the sprite tables, Psp_set activates a
    sprite, Psp_ctr updates the state of one group (matched by psp_id), and
    Psp_trans draws the active sprites
 */
VOID Psp_init0(VOID);

/*
    reserves the two primitive buffers from the free work area
 */
VOID Psp_init1(VOID);

/*
    builds the active sprite work entries and primitives for the current
    room cut from the cut sprite table
 */
VOID Psp_set(VOID);

/*
    draws the active sprites matched against Pri_be_flg
 */
VOID Psp_trans(VOID);

/*
    sets the active flag of every sprite in group psp_id to st
 */
VOID Psp_ctr(UCHAR psp_id, UCHAR st);

#endif // PSP_H
