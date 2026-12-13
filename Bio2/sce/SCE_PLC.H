/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\sce\SCE_PLC.H
 */

#ifndef _SCE_PLC_H_
#define _SCE_PLC_H_

// Sub-player routine (Plc_motion, Plc_dest, Plc_gun): stored in Routine_1, index of Spl_sce[] in SPL_SCE.C
// @scd PLC_ROUTINE enum
#define MOT_ROOM          0     // motion playback, room motion tables
#define MOT_BASE          1     // motion playback, tables of the caller
#define MOT_WEAPON        2     // motion playback, Sub0 tables
#define PLC_MOTION_SUB1   3     // motion playback, Sub1 tables
#define DEST_WALK         4     // walk to Dest
#define DEST_RUN          5     // run to Dest
#define DEST_IDLE         6     // idle
#define DEST_BACK         7     // walk backward to Dest, Subpl_back speed
#define DEST_SBACK        8     // walk backward to Dest, Subpl_ato speed
#define DEST_TURN         9     // turn to face Dest
#define PLC_MOVE_ROOM     0x0A  // Spl_sce_mv04, room tables
#define PLC_MOVE          0x0B  // Spl_sce_mv04, tables of the caller
#define PLC_MOVE_SUB0     0x0C  // Spl_sce_mv04, Sub0 tables
#define PLC_MOVE_SUB1     0x0D  // Spl_sce_mv04, Sub1 tables
#define PLC_FORWARD_ALT   0x12  // as DEST_WALK, and takes stairs on the way
#define DEST_STOP         0x14  // empty handler; set by Plc_stop, or ordered directly with Plc_dest
#define DEST_DIR          0x15  // turn to the angle Dest_x at rate Dest_z

// Neck mode (Plc_neck: Neck_flg)
// @scd PLC_NECK enum
#define NECK_FRONT     0    // face front
#define NECK_COORD     1    // aim at a coordinate
#define NECK_ANGLE     2    // aim at an angle
#define NECK_YES       3    // nod
#define NECK_NO        4    // shake the head
#define NECK_TRACE     5    // track a work
#define NECK_AUTO      6    // automatic
#define NECK_FREE      7    // no case in Plc_neck
#define NECK_INIT      8    // no case in Plc_neck

// Plc_flg Operator: how Num is applied to Sce_flg
// @scd PLC_FLG enum
#define PLC_FLG_OR    0     // or
#define PLC_FLG_EQUAL 1     // assign
#define PLC_FLG_XOR   2     // xor

// Plc_rot Free_no: the Sce_free word that receives the value
// @scd PLC_ROT enum
#define PLC_ROT_SCE_FREE0 0 // Sce_free0: turn step per motion frame, turn rate of scripted walk/run/back/turn
#define PLC_ROT_SCE_FREE1 1 // Sce_free1: turn applied once when the motion ends

#endif      // _SCE_PLC_H_
