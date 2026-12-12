/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\sce\SCE_OPERATOR.H
 */

#ifndef _SCE_OPERATOR_H_
#define _SCE_OPERATOR_H_

// Comparison operator (Cmp, Member_cmp, Sce_Item_cmp: Operator); the variable or member is the left operand
// @scd CMP enum
#define EQ  0   // equal
#define GT  1   // greater than
#define GE  2   // greater than or equal
#define LT  3   // less than
#define LE  4   // less than or equal
#define NE  5   // not equal
#define AND 6   // true when the bitwise and is not zero

// Arithmetic operator (Calc, Calc2, Member_calc, Member_calc2: Operator); the variable or member is the destination
// @scd CALC enum
#define CALC_ADD      0     // add
#define CALC_SUB      1     // subtract
#define CALC_MUL      2     // multiply
#define CALC_DIV      3     // divide
#define CALC_MOD      4     // modulo
#define CALC_OR       5     // bitwise or
#define CALC_AND      6     // bitwise and
#define CALC_XOR      7     // bitwise xor
#define CALC_NOT      8     // bitwise not (operand ignored)
#define CALC_SL       9     // shift left
#define CALC_SR_16BIT 10    // shift right, destination read as unsigned 16-bit
#define CALC_SR_32BIT 11    // shift right, destination read as signed

#endif      // _SCE_OPERATOR_H_
