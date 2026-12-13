/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\PL_WEP2.H
 */

#ifndef PL_WEP2_H
#define PL_WEP2_H

#include "TYPES.H"

#include "EM_SUB.H"
#include "PL_WEP.H"

#define PartsBow(pParts)  ((PARTS_BOW_FREE_WORK*)(pParts)->Free)  // the arrow state of a bow arrow part (PARTS_W.Free)

typedef struct PARTS_BOW_FREE_WORK
{
    UCHAR R_0;          // 0 launch, 1 flight, 2-3 hit scenery (wobble), 4 remove, 5-6 stuck in enemy, 0xFF free slot
    UCHAR Hit_no;       // index of the hit part in pAe->pSin_parts_ptr
    SHORT Dir_y;        // arrow direction y
    ENEMY_WORK* pAe;    // enemy the arrow hit, NULL if none
} PARTS_BOW_FREE_WORK;

typedef struct BOW_HIT_PARTS
{
    UCHAR Hit0_parts;   // candidate 0 part index
    UCHAR Hit0_ren4;    // not read
    UCHAR Hit1_parts;   // candidate 1 part index
    UCHAR Hit1_ren4;    // not read
    UCHAR Hit2_parts;   // candidate 2 part index
    UCHAR Hit2_ren4;    // not read
    UCHAR Hit3_parts;   // candidate 3 part index
    UCHAR Hit3_ren4;    // not read
} BOW_HIT_PARTS;

typedef VOID (*PL_MV05_FN)(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG Key);

/*
    runs the pl_mv05_w_tbl handler of the player's weapon with the weapon's own
    motion tables, setting STAT_PL_BUSY and STAT_BG_HOLD first. then, if Spd_x
    is 0 and Routine_2 is nonzero or Hokan_flg is 0, calls Foot_set_pl with bit
    7 of Pl_weapon_kyan[weapon - 1][Id & 1]

    pEm       player work
    Kan       unused (pSub0_kan_t_ptr is passed on)
    Seq       unused (pSub0_seq_t_ptr is passed on)
 */
VOID pl_mv05(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq);

/*
    weapon 1 attack set-up: nothing

    pEm       player work
 */
VOID pl_w01_t2_init(ENEMY_WORK* pEm);

/*
    weapon 2 attack set-up: consumes ammo with Tama_decrease_i

    pEm       player work
 */
VOID pl_w02_t2_init(ENEMY_WORK* pEm);

/*
    weapon 3 attack set-up: consumes ammo with Tama_decrease_i

    pEm       player work
 */
VOID pl_w03_t2_init(ENEMY_WORK* pEm);

/*
    weapon 4 attack set-up: nothing (pl_mv05_w4_t2 consumes the ammo)

    pEm       player work
 */
VOID pl_w04_t2_init(ENEMY_WORK* pEm);

/*
    weapon 5 attack set-up: consumes ammo with Tama_decrease_i

    pEm       player work
 */
VOID pl_w05_t2_init(ENEMY_WORK* pEm);

/*
    weapon 6 attack set-up: consumes ammo with Tama_decrease_i

    pEm       player work
 */
VOID pl_w06_t2_init(ENEMY_WORK* pEm);

/*
    weapon 7 attack set-up: consumes ammo with Tama_decrease_i

    pEm       player work
 */
VOID pl_w07_t2_init(ENEMY_WORK* pEm);

/*
    weapon 8 attack set-up: consumes ammo with Tama_decrease_i

    pEm       player work
 */
VOID pl_w08_t2_init(ENEMY_WORK* pEm);

/*
    weapon 9 attack set-up: consumes ammo with Tama_decrease_i

    pEm       player work
 */
VOID pl_w09_t2_init(ENEMY_WORK* pEm);

/*
    weapon 10 attack set-up: consumes ammo with Tama_decrease_i

    pEm       player work
 */
VOID pl_w0a_t2_init(ENEMY_WORK* pEm);

/*
    weapon 11 attack set-up: consumes ammo with Tama_decrease_i

    pEm       player work
 */
VOID pl_w0b_t2_init(ENEMY_WORK* pEm);

/*
    weapon 12 (bow) attack set-up: clears ROOM_PF_STATE_A in G.Room_player_flg,
    readies three arrows (pl_bow_init 0-2) and calls Tama_decrease_i three
    times

    pEm       player work
 */
VOID pl_w0c_t2_init(ENEMY_WORK* pEm);

/*
    weapon 13 attack set-up: consumes ammo with Tama_decrease_i

    pEm       player work
 */
VOID pl_w0d_t2_init(ENEMY_WORK* pEm);

/*
    weapon 14 attack set-up: nothing

    pEm       player work
 */
VOID pl_w0e_t2_init(ENEMY_WORK* pEm);

/*
    weapon 15 attack set-up: nothing

    pEm       player work
 */
VOID pl_w0f_t2_init(ENEMY_WORK* pEm);

/*
    weapon 16 attack set-up: nothing

    pEm       player work
 */
VOID pl_w10_t2_init(ENEMY_WORK* pEm);

/*
    weapon 17 attack set-up: consumes ammo with Tama_decrease_i

    pEm       player work
 */
VOID pl_w11_t2_init(ENEMY_WORK* pEm);

/*
    weapon 18 attack set-up: nothing

    pEm       player work
 */
VOID pl_w12_t2_init(ENEMY_WORK* pEm);

/*
    weapon 1 per-frame routine: when MoveFlag has SEQ_WEP_SE, plays
    the arms bank sound numbered MoveWepSeNo (the frame sound)

    pEm       player work
 */
VOID pl_w01_t2_move(ENEMY_WORK* pEm);

/*
    weapon 2 per-frame routine: spawns effects at Move_cnt 1 and 3

    pEm       player work; effects go on its part 11
 */
VOID pl_w02_t2_move(ENEMY_WORK* pEm);

/*
    weapon 3 per-frame routine: as weapon 2, with another offset at Move_cnt 3

    pEm       player work; effects go on its part 11
 */
VOID pl_w03_t2_move(ENEMY_WORK* pEm);

/*
    weapon 4 per-frame routine: spawns one effect set at Move_cnt 1, 4 and 7
    and another at 3, 6 and 10

    pEm       player work; effects go on its part 11
 */
VOID pl_w04_t2_move(ENEMY_WORK* pEm);

/*
    weapon 5 per-frame routine: spawns effects at Move_cnt 1 and 4

    pEm       player work; effects go on its part 11
 */
VOID pl_w05_t2_move(ENEMY_WORK* pEm);

/*
    weapon 6 per-frame routine: spawns effects at Move_cnt 1 and 4; clears
    STAT_BG_HOLD on every call

    pEm       player work; effects go on its part 11
 */
VOID pl_w06_t2_move(ENEMY_WORK* pEm);

/*
    weapon 7 per-frame routine: spawns effects at Move_cnt 1, 26 and 27; frame
    sound

    pEm       player work; effects go on its part 11
 */
VOID pl_w07_t2_move(ENEMY_WORK* pEm);

/*
    weapon 8 per-frame routine: spawns effects at Move_cnt 1, 5 and 6; clears
    STAT_BG_HOLD on every call

    pEm       player work; effects go on its part 11
 */
VOID pl_w08_t2_move(ENEMY_WORK* pEm);

/*
    weapon 9 per-frame routine: at Move_cnt 1 spawns one effect plus five with
    their speeds overwritten (the x speeds depend on STATUS_FLG_AIM_UP of
    G.Player.Status_flg); at 8, if out of ammo, returns to PL_AIM_READY and zeroes
    the speed; at 10 (9 for Move_no 12) calls G_rot_st and vibrates; frame
    sound

    pEm       player work; effects go on its part 11
 */
VOID pl_w09_t2_move(ENEMY_WORK* pEm);

/*
    weapon 10 per-frame routine: spawns effects at Move_cnt 1; at 8, if out of
    ammo, returns to PL_AIM_READY and zeroes the speed; at 10 (9 for Move_no 12)
    calls G_rot_st and vibrates; frame sound

    pEm       player work; effects go on its part 11
 */
VOID pl_w0a_t2_move(ENEMY_WORK* pEm);

/*
    weapon 11 per-frame routine: same steps as pl_w0a_t2_move

    pEm       player work; effects go on its part 11
 */
VOID pl_w0b_t2_move(ENEMY_WORK* pEm);

/*
    weapon 12 (bow) per-frame routine: frame sound only

    pEm       player work
 */
VOID pl_w0c_t2_move(ENEMY_WORK* pEm);

/*
    weapon 13 per-frame routine: spawns effects at Move_cnt 2

    pEm       player work; effects go on its part 11
 */
VOID pl_w0d_t2_move(ENEMY_WORK* pEm);

/*
    weapon 14 per-frame routine: nothing

    pEm       player work
 */
VOID pl_w0e_t2_move(ENEMY_WORK* pEm);

/*
    weapon 15 per-frame routine: effects and Pl_weapon_vib when Move_cnt % 3 ==
    1, another effect when Move_cnt % 6 == 1

    pEm       player work; effects go on its part 11
 */
VOID pl_w0f_t2_move(ENEMY_WORK* pEm);

/*
    weapon 16 per-frame routine: effect and Game.Plight_flg = 1 when Move_cnt %
    3 == 1; sound and Pl_weapon_vib at Move_cnt 1, sound at 11

    pEm       player work; effects go on its part 11
 */
VOID pl_w10_t2_move(ENEMY_WORK* pEm);

/*
    weapon 17 per-frame routine: spawns effects at Move_cnt 1

    pEm       player work; effects go on its part 11
 */
VOID pl_w11_t2_move(ENEMY_WORK* pEm);

/*
    weapon 18 per-frame routine: effects and Pl_weapon_vib when Move_cnt % 3 ==
    1; when Move_cnt % 6 == 1 (tested twice) two more, the second with a random
    heading

    pEm       player work; effects go on its part 11
 */
VOID pl_w12_t2_move(ENEMY_WORK* pEm);

/*
    PL_AIM_LOWER, lowering the weapon: plays motion 9 backwards, allows turning and
    splash in water; at the end clears the routine bytes, the neck lock flags
    and STAT_BG_HOLD

    pEm       player work
    Kan       motion table for Joint_move (pSub0_kan_t_ptr)
    Seq       motion sequence table for Joint_move (pSub0_seq_t_ptr)
    Key       pad bits (G.Key)
 */
VOID pl_mv05_w1_t3(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG Key);

/*
    PL_AIM_RELOAD: plays motion 16, returns to PL_AIM_READY at its end. sequence
    word bits: SEQ_WEP_SE frame sound; SEQ_WEP_EJECT, if STATUS_FLG_TAMA_CK is set,
    drops the magazine (weapon 13: an effect instead) and clears the flag;
    SEQ_WEP_RELOAD Tama_reload and sets the flag

    pEm       player work
    Kan       motion table for Joint_move (pSub0_kan_t_ptr)
    Seq       motion sequence table for Joint_move (pSub0_seq_t_ptr)
    Key       unused
 */
VOID pl_mv05_w1_t4(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG Key);

/*
    PL_AIM_TURN, change target: picks one with pl_mv05_sub and turns toward it
    until Goto00_ck reports it faced or Timer3 (12) runs out, then returns to
    PL_AIM_READY (at once if there is none)

    pEm       player work
    Kan       unused
    Seq       unused
    Key       unused
 */
VOID pl_mv05_w1_t5(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG Key);

/*
    cycles pEm->pEnemy_ptr: scans the enemies in slot order from after the
    current target, keeping those alive, within Goto00_ck's 0x400 of the
    facing, in line of sight of the player's neck part and without Type bits
    (EM_TYPE_STOP_FLG | EM_TYPE_SCE_FLG). takes the last one found; when that
    is the current target (scanned last), takes the one found before it, if
    any. stores pEm if none

    pEm       player work
 */
VOID pl_mv05_sub(ENEMY_WORK* pEm);

/*
    readies an arrow (two parts) on body part 11 for the first of the six slots
    marked free and returns 1; if none is free, reuses the next of the first
    three slots in turn and returns 0

    pEm       player work
    No        arrow number 0-2; 1 offsets the arrow by +100 in z, 2 by -100
    returns   1 if a free slot was claimed, else 0
 */
UCHAR pl_bow_init(ENEMY_WORK* pEm, ULONG No);

/*
    marks all six arrow slots free, hides them, puts them back on body part 11
    and clears part 11's Timer0 (the slot index)

    pEm       player work
    returns   0
 */
UCHAR pl_bow_clr(ENEMY_WORK* pEm);

/*
    finds the enemy nearest to pV among those alive, without Type bits
    (EM_TYPE_STOP_FLG | EM_TYPE_SCE_FLG | EM_TYPE_LOW_PRIO_FLG), whose direction from pV is
    within Dir of Cdir_y

    pV        arrow position
    Cdir_y    arrow direction y
    Lim       ground distance limit
    Dir       direction tolerance (12-bit)
    returns   the enemy, G.pEm if none
 */
ENEMY_WORK* Bow_Lim_dir_ck(VECTOR* pV, SHORT Cdir_y, ULONG Lim, SHORT Dir);

/*
    one frame of each of the six arrow slots (two parts each): launch, homing
    flight with enemy hit and water splashes, wobble after hitting scenery,
    removal, and sticking in the enemy hit. a launch that is already on the
    ground returns at once, skipping the later slots

    pEm       player work
 */
VOID pl_bow(ENEMY_WORK* pEm);

/*
    steps a direction toward a target: when Tdir is within Add_dir of Pdir
    stores Tdir through pDir and returns 0, else stores Pdir moved one Add_dir
    step toward it and returns 1

    Tdir      target direction (12-bit)
    Pdir      current direction
    Add_dir   tolerance and step size
    pDir      receives the new direction
    returns   0 when the target was reached, else 1
 */
LONG Goto_pro(LONG Tdir, LONG Pdir, LONG Add_dir, SHORT* pDir);

/*
    converts the offset pTs into rotation angles: pRot->vy = heading, pRot->vz
    = elevation minus 0x400 (12-bit), pRot->vx = 0

    pTs       offset vector
    pRot      receives the angles
 */
VOID Bow_3D(SVECTOR* pTs, SVECTOR* pRot);

/*
    returns the 12-bit angle of (Vx, Vz): 0 along +x, 0x400 along -z. for Vx ==
    0 returns 0xC00 if Vz > 0, else 0x400

    Vx        x component
    Vz        z component
 */
SHORT Rot_3D(LONG Vx, LONG Vz);

/*
    tests the attack box at pP against the enemies from G.pEnemy[2] and damages
    the first one hit, or every one hit with W_no bit 16. Damage_no is the
    damage level * 3 plus a height part (1; 0-2 by hit height with bit 17; 0
    with bit 18 for an enemy on G.pEm's floor, ignored with bit 16).

    pP        attack origin
    Cdir_y    attack heading
    pAtw      attack box, widened by the Eff_at_r of each enemy hit
    W_no      bits 0-15 weapon, 28-31 damage level, flags 16-18
    returns   the enemy damaged (the last, with bit 16), 0 if none
 */
ULONG Pos_em_at_ck(VECTOR* pP, SHORT Cdir_y, ATTACK_WORK* pAtw, ULONG W_no);

/*
    tests the player (and the sub-player with STAT_SUB_PLAYER) against the
    point pP, ground range Len and the target's height band, and sets the
    damage routine on a hit. the player takes Down_life through Pl_life_down;
    the sub-player loses it from Life and from G.SaveData.Spl_life. a death
    sets Routine_0 PL_R0_DIE

    pP        attack position
    Len       ground range
    Down_life life lost on a hit
    returns   the last one hit, 0 if none
 */
ULONG Pos_pl_at_ck(VECTOR* pP, ULONG Len, LONG Down_life);

/*
    finds, of the four parts listed in pBow_t[pTa->Id - PLD_COUNT], the one
    nearest pM (|dy| + ground distance)

    pTa       target enemy
    pM        matrix whose translation is the arrow position
    pBow_t    bow hit part table
    returns   the part index with the candidate number in bits 16 and up; 0 for
              Id below PLD_COUNT
 */
ULONG Bow_goto_parts_no(ENEMY_WORK* pTa, MATRIX* pM, BOW_HIT_PARTS* pBow_t);

/*
    runs pl_mv05_w2_tbl[Routine_2] (weapons 15 and 16)

    pEm       player work
    Kan       passed on to the handler
    Seq       passed on to the handler
    Key       passed on to the handler
 */
VOID pl_mv05_w2(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG Key);

/*
    aiming state of the w2, w3 and w5 tables: plays the idle motion of the aim
    angle, follows aim up/down (not weapons 14 and 18) and turning. releasing
    aim goes to PL_AIM_LOWER, L1 to PL_AIM_TURN (not with MUGEN_MANUAL_AIM or both
    SYS_WESTERN_VER and SYS_JAPAN_VER), fire with ammo to PL_AIM_FIRE; a fire
    trigger without ammo goes to PL_AIM_RELOAD or plays arms bank sound 1

    pEm       player work
    Kan       motion table for Joint_move (pSub0_kan_t_ptr)
    Seq       motion sequence table for Joint_move (pSub0_seq_t_ptr)
    Key       pad bits (G.Key)
 */
VOID pl_mv05_w2_t1(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG Key);

/*
    continuous-fire state (weapons 15 and 16): Routine_3 RNO_INIT and PL_AUTO_AIM
    set up; PL_AUTO_FIRE each frame consumes ammo (weapon 15 only when Move_cnt % 3 == 0), runs
    Weapon_at_ck and the t2 routine and follows the aim angle. releasing fire
    or running out of ammo goes to PL_AUTO_STOP..PL_AUTO_DONE (ending motion, fire can
    resume or reload, then PL_AIM_READY); releasing aim goes to PL_AIM_LOWER

    pEm       player work
    Kan       motion table for Joint_move (pSub0_kan_t_ptr)
    Seq       motion sequence table for Joint_move (pSub0_seq_t_ptr)
    Key       pad bits (G.Key)
 */
VOID pl_mv05_w2_t2(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG Key);

/*
    reload state of the w2 table: plays motion 19 and returns to PL_AIM_READY.
    sequence word bits: SEQ_WEP_SE frame sound; SEQ_WEP_EJECT, if STATUS_FLG_TAMA_CK
    is set, Mag_set and clears the flag; SEQ_WEP_RELOAD Tama_reload and sets the flag

    pEm       player work
    Kan       motion table for Joint_move (pSub0_kan_t_ptr)
    Seq       motion sequence table for Joint_move (pSub0_seq_t_ptr)
    Key       unused
 */
VOID pl_mv05_w2_t4(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG Key);

/*
    runs pl_mv05_w3_tbl[Routine_2] (weapon 14)

    pEm       player work
    Kan       passed on to the handler
    Seq       passed on to the handler
    Key       passed on to the handler
 */
VOID pl_mv05_w3(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG Key);

/*
    weapon 14 firing state: looks for a target with Weapon_at_ck (no damage) at
    aim angle index 2, then 1, and stores the result in Sce_free2. with a
    target, at Move_cnt 4 switches to motion 11, consumes ammo again and
    vibrates; spawns the shot effects and handles turning, water and the return
    to PL_AIM_READY

    pEm       player work
    Kan       motion table for Joint_move (pSub0_kan_t_ptr)
    Seq       motion sequence table for Joint_move (pSub0_seq_t_ptr)
    Key       pad bits (G.Key)
 */
VOID pl_mv05_w3_t2(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG Key);

/*
    runs pl_mv05_w4_tbl[Routine_2] (weapon 4)

    pEm       player work
    Kan       passed on to the handler
    Seq       passed on to the handler
    Key       passed on to the handler
 */
VOID pl_mv05_w4(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG Key);

/*
    weapon 4 firing state: fires a shot at Move_cnt 0, 3 and 6 (the later ones
    need the fire key and ammo, else skip to frame 10; with COMMON_FLG_126,
    frame 3 skips to 10). runs Weapon_at_ck every frame, the t2 routine,
    turning and water; returns to PL_AIM_READY at the motion's end or on aim release
    after the Pl_weapon_kyan[][2] frame

    pEm       player work
    Kan       motion table for Joint_move (pSub0_kan_t_ptr)
    Seq       motion sequence table for Joint_move (pSub0_seq_t_ptr)
    Key       pad bits (G.Key)
 */
VOID pl_mv05_w4_t2(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG Key);

/*
    runs pl_mv05_w5_tbl[Routine_2] (weapon 18)

    pEm       player work
    Kan       passed on to the handler
    Seq       passed on to the handler
    Key       passed on to the handler
 */
VOID pl_mv05_w5(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG Key);

/*
    weapon 18 firing state at the level aim: spins up (motion 10), fires each
    frame (motion 11) with Weapon_at_ck and the t2 routine, then winds down
    (motion 13), from where fire can resume or reload; releasing aim while
    firing goes to PL_AIM_LOWER. no ammo is consumed or checked while firing

    pEm       player work
    Kan       motion table for Joint_move (pSub0_kan_t_ptr)
    Seq       motion sequence table for Joint_move (pSub0_seq_t_ptr)
    Key       pad bits (G.Key)
 */
VOID pl_mv05_w5_t2(ENEMY_WORK* pEm, ULONG Kan, ULONG Seq, ULONG Key);

#endif      // PL_WEP2_H
