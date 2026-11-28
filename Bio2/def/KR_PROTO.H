/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\def\KR_PROTO.H
 */

#ifndef KR_PROTO_H
#define KR_PROTO_H

/*
    includes the game headers with the prototypes of the functions below renamed to *_owner, so
    that a file including this header has no prototype for the real names and its calls pass the
    arguments unnarrowed
 */
#define Rnd Rnd_owner
#define Pad_vib_set0 Pad_vib_set0_owner
#define Pad_vib_set1 Pad_vib_set1_owner
#define Pad_vib_fade_set Pad_vib_fade_set_owner
#define Cdir_ck Cdir_ck_owner
#define Goto00 Goto00_owner
#define Joint_move Joint_move_owner
#define Joint_move2 Joint_move2_owner

#include "MAIN.H"
#include "EM_SUB.H"
#include "PLAYER.H"
#include "ROOM.H"
#include "OMA.H"
#include "SCA.H"

#undef Rnd
#undef Pad_vib_set0
#undef Pad_vib_set1
#undef Pad_vib_fade_set
#undef Cdir_ck
#undef Goto00
#undef Joint_move
#undef Joint_move2

#endif      // KR_PROTO_H
