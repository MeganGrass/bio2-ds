/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\sce\SCE_OM.H
 */

#ifndef _SCE_OM_H_
#define _SCE_OM_H_

// Object model Id (Obj_model_set: Id): selects the handler in OM.C
// @scd OM_ID enum
#define NORMAL_OM 0     // plain object
#define MIZU      1     // water (Mizu_trans)
#define OM_BOX    2     // pushable box (Om_move_box)

// Object model Be_flg (Obj_model_set: Be_flg); the handler ORs OM_ENABLED into the value
// @scd OM_BE flags
#define OM_DISABLED         0x00000000      // disabled (zero value, for comparison only)
#define OM_ENABLED          (1UL << 0)      // live; most object paths test it
#define OM_NO_COLLISION     (1UL << 1)      // excluded from push and collision handling
#define OM_NO_HIT_TEST      (1UL << 3)      // excluded from Sca_ck_hit_om
#define OM_FORCE_DRAW       (1UL << 4)      // drawn even outside the visibility check; Sce_Hikidashi sets it on the drawer's item
#define OM_SKIP_OM_HIT      (1UL << 6)      // either object having it skips their Oma_ck_om check
#define OM_PLAYER_PUSH      (1UL << 7)      // the player can push it
#define OM_MV               (1UL << 8)      // with OM_ENABLED: climbable
#define OM_MO               (1UL << 9)      // auto-move when collided
#define DISP_OFF            (1UL << 19)     // not drawn (objects, player, partner and enemies)
#define OM_NO_MUTUAL_HIT    (1UL << 21)     // skips Oma_ck_om only when both objects have it
#define OM_SLOT_FREED       (1UL << 31)     // whole field set to this bit: slot freed (a collected item's object)

// Object model Attribute (Obj_model_set: Attribute)
// @scd OM_ATTR flags
#define ABR_0         0x00000000    // semi-transparency rate 0 of bits 2-3 (zero value)
#define SEMI_ON       (1UL << 1)    // semi-transparent polygons
#define ABR_1         (1UL << 2)    // semi-transparency rate 1; bits 2-3 are the tpage rate field
#define ABR_2         (1UL << 3)    // semi-transparency rate 2
#define LIGHT_OFF     (1UL << 4)    // unlit
#define OM_DISABLED_2 (1UL << 5)    // clears OM_ENABLED of Be_flg when the object is set

// Colour / texture change control (Obj_model_set, Col_chg_set: Cc_ctr)
// @scd TEX_CTR flags
#define COL_CHG (1 << 7)    // colour change; bit 6 is texture change, the low bits the step mode
#define TC_LOOP 2           // step mode: wraps and repeats

#endif      // _SCE_OM_H_
