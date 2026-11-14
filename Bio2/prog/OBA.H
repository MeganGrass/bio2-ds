/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\OBA.H
 */

#ifndef OBA_H
#define OBA_H

#include "DEF\TYPES.H"

/*
    cylinder-vs-cylinder hit check between every AT box of pEm1 and pEm2;
    pushes pEm2 out of pEm1; returns 1 if any pair collided
 */
ULONG Oba_ck_hit(ENEMY_WORK* pEm1, ENEMY_WORK* pEm2);

/*
    point (cylinder of radius R / half-height H) vs. every live enemy AT
    box; returns 2 if it hit the player, 1 if it hit another enemy, 0 if
    nothing
 */
ULONG Oba_ck_em_at(SVECTOR* pPos, LONG R, LONG H);

/*
    check whether pEm1 placed at pV would touch pEm2 (first AT box only)
 */
ULONG Oba_ck_only(VECTOR* pV, ENEMY_WORK* pEm1, ENEMY_WORK* pEm2);

/*
    rotate every AT box offset by the body Y direction (and super matrix)
    and place the boxes around pPos
 */
VOID Oba_set_ofs(ENEMY_WORK* pEm, VECTOR* pPos);

/*
    push pEm out of every other live enemy
 */
VOID Oba_ck_em(ENEMY_WORK* pEm);

/*
    as Oba_ck_em, but also records which enemy slots were hit in
    At_em_flg (bit 15 = slot 0, bit 14 = slot 1, ...)
 */
VOID Oba_ck_em2(ENEMY_WORK* pEm);

/*
    collision against the room's SCA (static collision) data
 */
VOID Sca_ck_em(ENEMY_WORK* pEm, ULONG Sc_id);

#endif      // OBA_H
