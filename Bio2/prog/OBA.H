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
    cylinder-vs-cylinder hit check between every hit box of pEm1 and pEm2;
    pushes pEm2 out of pEm1 along X/Z and stores pEm1's Work_no in its
    At_em_no; returns 1 if any pair collided. does nothing if either has
    Be_flg bit 1, both have bit 12, or pEm2 has bit 2. with pEm1 bit 20 the
    push is limited to 100, except that a positive X push over 100 is left
    as is and sets the Z push to 100
 */
ULONG Oba_ck_hit(ENEMY_WORK* pEm1, ENEMY_WORK* pEm2);

/*
    point (cylinder of radius R / half-height H) vs. the hit boxes of every
    character in G.pEnemy with Be_flg bit 0 set and bit 1 clear; returns on
    the first hit: 2 for the player, 1 for another character, 0 if nothing
 */
ULONG Oba_ck_em_at(SVECTOR* pPos, LONG R, LONG H);

/*
    returns 1 if pEm1 placed at pV would touch pEm2 (first hit box of each).
    0 if either has Be_flg bit 1 or both have bit 12
 */
ULONG Oba_ck_only(VECTOR* pV, ENEMY_WORK* pEm1, ENEMY_WORK* pEm2);

/*
    rotate every hit box offset by the body Y direction (and by pSuper when
    Be_flg bit 25 is set), store it in Atw_x/Atw_z and place the box centres
    around pPos
 */
VOID Oba_set_ofs(ENEMY_WORK* pEm, VECTOR* pPos);

/*
    place pEm's hit boxes at its position, reset At_em_no to 0xFF and push
    pEm out of every other live character
 */
VOID Oba_ck_em(ENEMY_WORK* pEm);

/*
    as Oba_ck_em, but also records which enemy slots were hit in
    At_em_flg (bit 15 = slot 0, bit 14 = slot 1, ...)
 */
VOID Oba_ck_em2(ENEMY_WORK* pEm);

/*
    collision against the room's SCA (static collision) data, using Atd[0]
    and its W as radius, with Sc_id | 0x1000000 as the Sca_ck_hit flags; sets
    Sca_info and pSca_hit_data and clears Be_flg bit 14. when Be_flg bit 3 is set or
    pEm is on an object, only clears Sca_info. always saves Atd[0] X/Z in
    Sca_old_x/z
 */
VOID Sca_ck_em(ENEMY_WORK* pEm, ULONG Sc_id);

#endif      // OBA_H
