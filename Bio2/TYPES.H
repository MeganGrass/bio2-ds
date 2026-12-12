/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\def\TYPES.H
 */

#ifndef TYPES_H
#define TYPES_H

#include <SYS/TYPES.H>
#include <LIBGTE.H>
#include <LIBGPU.H>

#define TRUE 1
#define FALSE 0

#define RAM_SECTION(s) __attribute__ ((section (s)))  // place a variable in section s; makefile.link sets where it goes

typedef char CHAR;
typedef signed char SCHAR;
typedef unsigned char UCHAR;
typedef short SHORT;
typedef unsigned short USHORT;
typedef int INT;
typedef unsigned int UINT;
typedef long int LONG;
typedef unsigned long int ULONG;
typedef long long LONGLONG;
typedef unsigned long long ULONGLONG;

typedef void VOID;

typedef UINT BOOL;

typedef void (*CODE_PTR)();

typedef struct fpos
{
    ULONG size;         // byte size of the file
    USHORT sector;      // low 16 bits of the start sector
    UCHAR sec_high;     // high 8 bits of the start sector
    UCHAR sum;          // file checksum
} fpos;

typedef struct byte_lh
{
    UCHAR low;          // low byte
    UCHAR h;            // high byte
} byte_lh;

typedef union WORK_LH
{
    USHORT l;           // full 16-bit value
    byte_lh hi;         // low/high byte view of the same value
} WORK_LH;

typedef struct TSPRT
{
    DR_MODE mode;       // draw-mode header
    SPRT sprt;          // sprite primitive
} TSPRT;

typedef struct SPRT2
{
    SPRT Sp[2];         // sprite primitives
    DR_MODE Dm[2];      // draw-mode headers
} SPRT2;

typedef struct T_SPR_TBL
{
    USHORT tpage;       // texture page
    USHORT clut;        // CLUT id
    UCHAR u;            // source U origin
    UCHAR v;            // source V origin
    UCHAR uw;           // source U span (u1 = u + uw)
    UCHAR vh;           // source V span (v1 = v + vh)
    UCHAR w;            // destination width
    UCHAR h;            // destination height
} T_SPR_TBL;

typedef struct T_PSPR_TBL
{
    UCHAR tpage;        // texture page x, in 64-pixel units (low four bits)
    UCHAR clut_x;       // CLUT x / 16
    USHORT clut_y;      // CLUT y
    UCHAR u;            // source U origin
    UCHAR v;            // source V origin
    UCHAR tw;           // texture area width
    UCHAR th;           // texture area height
    UCHAR w;            // screen width
    UCHAR h;            // screen height
} T_PSPR_TBL;

typedef struct TCB2
{
    LONG Status;         // task status
    LONG Mode;           // task control mode
    LONG Zero;           // $zero
    LONG At;             // $at
    LONG V0;             // $v0
    LONG V1;             // $v1
    LONG A0;             // $a0
    LONG A1;             // $a1
    LONG A2;             // $a2
    LONG A3;             // $a3
    LONG T0;             // $t0
    LONG T1;             // $t1
    LONG T2;             // $t2
    LONG T3;             // $t3
    LONG T4;             // $t4
    LONG T5;             // $t5
    LONG T6;             // $t6
    LONG T7;             // $t7
    LONG S0;             // $s0
    LONG S1;             // $s1
    LONG S2;             // $s2
    LONG S3;             // $s3
    LONG S4;             // $s4
    LONG S5;             // $s5
    LONG S6;             // $s6
    LONG S7;             // $s7
    LONG T8;             // $t8
    LONG T9;             // $t9
    LONG K0;             // $k0
    LONG K1;             // $k1
    LONG GP;             // $gp
    LONG SP;             // $sp
    LONG FP;             // $fp
    LONG RA;             // $ra
    LONG EPC;            // exception program counter
    LONG MDHI;           // multiply/divide result, high word
    LONG MDLO;           // multiply/divide result, low word
    LONG SR;             // status register
    LONG CAUSE;          // exception cause register
    LONG Dummy0;         // unused
    LONG Dummy1;         // unused
    LONG Dummy2;         // unused
    LONG System[6];      // reserved for system use
} TCB2;

#endif      // TYPES_H
