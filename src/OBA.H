/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\OBA.H
 */

#ifndef OBA_H
#define OBA_H

#include "TYPES.H"
#include "EM_SUB.H"

/*
    cylinder-vs-cylinder hit check between every hit box of pEm1 and pEm2:
    pushes pEm2 out of pEm1 along X/Z and stores pEm1's Work_no in its At_em_no.
    Does nothing if either has EM_BE_DYING, both have EM_BE_GRAPPLE_OK, or pEm2
    has EM_BE_FALLING. With EM_BE_EM37_STATE on pEm1 the push is limited to 100,
    except that a positive X push over 100 is kept and sets the Z push to 100.

    pEm1      pushing character
    pEm2      character pushed out
    returns   1 if any pair collided, else 0
 */
ULONG Oba_ck_hit(ENEMY_WORK* pEm1, ENEMY_WORK* pEm2);

/*
    checks a cylinder against the hit boxes of every enemy in G.pEnemy with
    EM_BE_ENABLED set and EM_BE_DYING clear; stops at the first hit

    pPos      cylinder centre
    R         cylinder radius
    H         cylinder half-height
    returns   2 for the player, 1 for another character, 0 if nothing is hit
 */
ULONG Oba_ck_em_at(SVECTOR* pPos, LONG R, LONG H);

/*
    checks whether pEm1 placed at pV would touch pEm2 (first hit box of each);
    0 if either has EM_BE_DYING or both have EM_BE_GRAPPLE_OK

    pV        position of pEm1 to test
    pEm1      first character
    pEm2      second character
    returns   1 on contact, else 0
 */
ULONG Oba_ck_only(VECTOR* pV, ENEMY_WORK* pEm1, ENEMY_WORK* pEm2);

/*
    rotates every hit box offset by the body Y direction (and by pSuper with
    EM_BE_SUPER_MATRIX), stores it in Atw_x/Atw_z and places the box centres
    around pPos

    pEm       character owning the hit boxes
    pPos      centre position
 */
VOID Oba_set_ofs(ENEMY_WORK* pEm, VECTOR* pPos);

/*
    places the hit boxes of pEm at its position, resets At_em_no to 0xFF and
    pushes pEm out of every other enabled enemy

    pEm       character to place and push
 */
VOID Oba_ck_em(ENEMY_WORK* pEm);

/*
    as Oba_ck_em, but also records which enemy slots were hit in At_em_flg
    (bit 15 = slot 0, bit 14 = slot 1, ...)

    pEm       character to place and push
 */
VOID Oba_ck_em2(ENEMY_WORK* pEm);

/*
    collision of pEm against the room's SCA data, using Atd[0] with its W as
    radius; sets Sca_info and pSca_hit_data and clears EM_BE_TERRAIN. With SC_AT
    set or pEm on an object it only clears Sca_info. Always saves Atd[0] X/Z in
    Sca_old_x/z.

    pEm       character to check
    Att       SCA_WEP to SCA_PL bits; SCA_EXCLUDE(SCA_NO_PUSH) is added
 */
VOID Sca_ck_em(ENEMY_WORK* pEm, ULONG Att);

#endif      // OBA_H
