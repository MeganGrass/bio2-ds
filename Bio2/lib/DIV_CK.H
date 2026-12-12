/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\lib\DIV_CK.H
 */

#ifndef DIV_CK_H
#define DIV_CK_H

#define DIV_S(res, num, den) ((res) = (num) / (den))   // signed quotient; res receives the result, den is checked for zero and overflow
#define MOD_S(res, num, den) ((res) = (num) % (den))   // signed remainder, same checks as DIV_S
#define DIV_U(res, num, den) ((res) = (num) / (den))   // unsigned quotient; zero check only
#define MOD_U(res, num, den) ((res) = (num) % (den))   // unsigned remainder, same check as DIV_U

#endif      // DIV_CK_H
