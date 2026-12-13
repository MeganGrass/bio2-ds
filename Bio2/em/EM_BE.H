/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\em\EM_BE.H
 */

#ifndef EM_BE_H
#define EM_BE_H

#define EmFree(p) ((ULONG*)((UCHAR*)(p)->Free + 4))      // pointer to the EMxx_FREE or SPL_FREE struct, 4 bytes into p->Free
#define SetActorState(r0, r1, r2) (((r2) << 16) + ((r1) << 8) + (r0))  // Routine_0-3 as one word, Routine_3 0; an argument over 8 bits carries into the next byte

#define SetActorSubState(lo, hi) (((hi) << 8) + (lo))  // two adjacent routine bytes as one halfword
#define RNO_INIT             0                     // Routine_1-3: the first state or step, which sets up; also a halfword or byte clear
#define EM_R0_INIT           0                     // ENEMY_WORK.Routine_0, index into the overlay's EMxx_routine_0 table: set up
#define EM_R0_MOVE           1                     // normal behaviour
#define EM_R0_DAMAGE         2                     // hit reaction
#define EM_R0_DIE            3                     // dying
#define EM_R0_SCENARIO       4                     // scripted movement (the zombies use EM10_R0_SCENARIO)
#define EM_R0_DEAD           7                     // corpse

#define EM_BE_ENABLED          (1UL << 0)   // Be_flg (shared with PLAYER_WORK): slot in use; GAME.C and the collision loops skip works without it
#define EM_BE_DYING            (1UL << 1)   // Oba_ck_hit and Oba_ck_only skip a pair if either work has it
#define EM_BE_FALLING          (1UL << 2)   // Oba_ck_hit never pushes this work (as its pEm2)
#define SC_AT                  (1UL << 3)   // Sca_ck_em skips the scenery collision check
#define EM_BE_OBJ_INTERACT     (1UL << 6)   // Oma object-model collision checks return early
#define KAGE_MASK              (1UL << 10)  // shadow off: (Be_flg & KAGE_MASK) >> EM_BE_SHADOW_SHIFT is the Flg of MulKage
#define EM_BE_SHADOW_SHIFT     9            // brings KAGE_MASK down to the MulKage Flg value
#define EM_BE_JOINT_EXTRA      (1UL << 11)  // Joint_trans2 scales the model uniformly by Size
#define EM_BE_GRAPPLE_OK       (1UL << 12)  // Oba_ck_hit and Oba_ck_only skip a pair when both works have it
#define EM_BE_SND_RELATED      (1UL << 13)  // Snd_se_enem adds 0x10 to the sound number
#define EM_BE_TERRAIN          (1UL << 14)  // set by SCA.C when its check moves the work in z; cleared by Sca_ck_em
#define EM_BE_NO_STUCK_EFFECT  (1UL << 16)  // PL_WEP2.C spawns no effect where its projectile sticks into the work
#define EM_BE_SCRIPTED         (1UL << 17)  // set by Sce_Move (SCE_AT.C) when it displaces the work
#define EM_BE_ONE_SHOT         (1UL << 18)  // Op_PartsSort05/06 skip rebuilding M from Cdir
#define EM_BE_EM37_STATE       (1UL << 20)  // EM37.C state; Oba_ck_hit limits the push-out when pEm1 has it

#define EM_BE_EFF_CLUT_LO     (1UL << 22)  // Be_flg bits 22-23, CLUT number of effects spawned on the work: low bit
#define EM_BE_EFF_CLUT_HI     (1UL << 23)  // high bit
#define EM_BE_EFF_CLUT_SHIFT  19           // brings the number down to the CLUT field of an ESP effect type

#define EM_BE_SUPER_TRANS   (1UL << 24)  // Be_flg bits 24-25, use of the pSuper matrix: with EM_BE_SUPER_MATRIX, Joint_trans2 also passes the translation through pSuper
#define EM_BE_SUPER_MATRIX  (1UL << 25)  // Joint_trans2 and Oba_set_ofs compose the work's rotation with the pSuper matrix

#define EM_BE_HIT_PART0       (1UL << 26)                                            // Be_flg bits 26-28, hit parts of a weapon target tested against W_at_ck (PL_WEP.C): part 0; SPL_AUTO.C target searches also test it
#define EM_BE_HIT_PART1       (1UL << 27)                                            // part 1
#define EM_BE_HIT_PART2       (1UL << 28)                                            // part 2; PL_WEP2.C tests it when choosing Damage_no
#define EM_BE_HIT_PART_MASK   (EM_BE_HIT_PART0 | EM_BE_HIT_PART1 | EM_BE_HIT_PART2)  // the three hit-part bits
#define EM_BE_HIT_PART_SHIFT  26                                                     // brings the field down to the W_at_ck bits

#define EM_BE_AIM_DOWN   (1UL << 29)                                        // Be_flg bits 29-31, gun joint-target Jtg_no (from Status_flg STATUS_FLG_AIM_MASK or Hand_ck): 1
#define EM_BE_AIM_LEVEL  (1UL << 30)                                        // Jtg_no 2
#define EM_BE_AIM_UP     (1UL << 31)                                        // Jtg_no 4
#define EM_BE_AIM_MASK   (EM_BE_AIM_DOWN | EM_BE_AIM_LEVEL | EM_BE_AIM_UP)  // the three Jtg_no bits
#define EM_BE_AIM_SHIFT  29                                                 // brings the field down to Jtg_no

#define EM_TYPE_AUTO_FLG      (1 << 10)  // ENEMY_WORK.Type high bits: partner work; Spl_Init sets STAT_SUB_PLAYER for it
#define EM_TYPE_ROOTCK_OFF    (1 << 12)  // Root_ck copies the target to Dest without routing
#define EM_TYPE_LOW_PRIO_FLG  (1 << 13)  // target searches take it only with no other target, or skip it; EM10 crawlers, sleeping dogs
#define EM_TYPE_SCE_FLG       (1 << 14)  // scripted work; Root_ck does no routing, target searches skip it
#define EM_TYPE_STOP_FLG      (1 << 15)  // GAME.C skips the work's routine; target searches skip it

#define EM_TYPE_AIM_DOWN  (1 << 0)  // with EM_TYPE_LOW_PRIO_FLG: the SPL_AUTO.C partner AI still shoots the work, aiming down; TYPE_ZON_CRAWL is this bit

#define EM_TYPE_RTN_MASK     0xF     // ENEMY_WORK.Type low fields, per overlay: bits 0-3, initial routine or placement
#define EM_TYPE_MOVE_MASK    0x3F    // bits 0-5, index into the overlay's Move_type table
#define EM_TYPE_BYTE_MASK    0xFF    // bits 0-7, the low byte (EM2F, EM33)
#define EM_TYPE_SUB_MASK     0xFFF   // bits 0-11, the whole sub-type; ANDing with it clears bits 12-15
#define EM_TYPE_FLG_MASK     0xF000  // bits 12-15, kept when an overlay clears its sub-type
#define EM_TYPE_PLACE_SHIFT  8       // brings the EM22/EM24 placement field (bits 8-11) down
#define EM_TYPE_PLACE_MASK   0xF     // after the shift: start hit box and orientation (EM22, EM24)

#define EM_TYPE_PLACE_FLOOR    0  // EM22/EM24 placement field: on the floor
#define EM_TYPE_PLACE_WALL0    1  // on a wall, wall direction (Timer3) 0
#define EM_TYPE_PLACE_WALL2    2  // on a wall, wall direction 2; no room spawns it
#define EM_TYPE_PLACE_WALL3    3  // on a wall, wall direction 3; no room spawns it
#define EM_TYPE_PLACE_WALL1    4  // on a wall, wall direction 1
#define EM_TYPE_PLACE_CEILING  5  // upside down on the ceiling

#define TYPE_26_HIDDEN      0         // Id 0x26 Type low byte (EM26.C, spawned by EM25.C): hidden, Life -1, EM_TYPE_SCE_FLG set
#define TYPE_26_IDLE        1         // stays in Em26_Mv_dummy; no room or code spawns it
#define TYPE_26_WALK        2         // starts walking
#define TYPE_26_SWIM        3         // starts swimming
#define TYPE_26_FALL        4         // starts falling with Spd_x 200
#define TYPE_26_FALL_WATER  5         // as TYPE_26_FALL, spawned in water
#define TYPE_26_WATER       (1 << 0)  // ORed into TYPE_26_WALK or TYPE_26_FALL by an enemy 0x25 in water

#define TYPE_27_EMERGE  2  // Id 0x27 Type (EM27.C, spawned by EM28.C): comes out of part 4 of G.pEnemy[2] (Em27_mv06)
#define TYPE_27_CRAWL   3  // starts crawling (Em27_mv01)

#define TYPE_2F_PART_OFS  1  // Id 0x2F Type low byte of a hand (EM2F.C, spawned by EM2E.C): followed plant body part + this

#define TYPE_34_CHANGED  (1 << 0)  // Id 0x34 Type bit 0: set once its morph has played (EM34.C); DIEDEMO.C uses the EMD_33 demo while clear

#define SCE_FLG_CLEAR             0           // Sce_flg (ENEMY_WORK, PLAYER_WORK), scripted-movement options: none set
#define SCE_FLG_FOOT_LOCK_R       (1UL << 0)  // Foot_set_pl keeps foot 0 (parts 2-4) planted after every Spl_Scenario call
#define SCE_FLG_FOOT_LOCK_L       (1UL << 1)  // Foot_set_pl keeps foot 1 (parts 5-7) planted after every Spl_Scenario call
#define SCE_FLG_LOOP_ON           (1UL << 2)  // a finished motion or move stays in its routine; Plc_dest does not restart it
#define SCE_FLG_DOUBLE_SPEED      (1UL << 3)  // Spl_sce_mv00/04 advance the motion a second time per call
#define SCE_FLG_HALF_SPEED        (1UL << 4)  // the Routine_1 handler runs only while SCE_FLG_HALF_SPEED_PHASE is clear
#define SCE_FLG_HALF_SPEED_PHASE  (1UL << 5)  // inverted on every Spl_Scenario call
#define SCE_FLG_NO_HOKAN          (1UL << 6)  // Spl_sce_mv00/04 start with PL_HOKAN_NONE instead of PL_HOKAN_NORMAL
#define SCE_FLG_REVERSE           (1UL << 7)  // Spl_sce_mv00/04 play the motion backwards (JOINT_REV; also Spd_get's R_flg)
#define SCE_FLG_SPD_INIT          (1UL << 8)  // Spl_sce_mv04 calls Spd_get on entry

#define MODEL_TYPE_TEX_MASK        0x3F  // ENEMY_WORK.Model_type, from SCE_EM_SET.Model_type: texture variant of enemy Id 0x1F; 0 = none given
#define MODEL_TYPE_SHARE_PL_ANIM   0x40  // Emd_load drops the model's base animations and uses the player's
#define MODEL_TYPE_SHARE_SUB_ANIM  0x80  // sub0/sub1 animations come from the previous spawn's model

#define MODEL_TYPE_SHARE_MASK  (MODEL_TYPE_SHARE_PL_ANIM | MODEL_TYPE_SHARE_SUB_ANIM)  // either: no random texture variant

#define STATUS_FLG_TAMA_CK     (1U << 0)   // ENEMY_WORK.Status_flg (shared with PLAYER_WORK): set and cleared by the PL_WEP2.C firing code, also set by PLAYER.C and STATUS.C
#define STATUS_FLG_JUST_HIT    (1U << 1)   // set by PLAYER.C damage routines; tested and cleared by SCE_AT.C
#define STATUS_FLG_BIT9        (1U << 9)   // cleared on the player by ROOM.C and OM.C
#define STATUS_FLG_BIT10       (1U << 10)  // cleared on the player by ROOM.C and OM.C
#define STATUS_FLG_ROOT_CK     (1U << 11)  // Root_ck sets it while the neck-to-neck line to the player is clear
#define STATUS_FLG_NEAR_DEATH  (1U << 12)  // near-death state on the player path (PLAYER.C; ST_SUB00.C also clears it)

#define STATUS_FLG_AIM_DOWN   (1U << 13)                                                        // Status_flg bits 13-15, gun joint-target Jtg_no mirrored into Be_flg EM_BE_AIM_*: 1, aiming down (KEY_AIM_DOWN held)
#define STATUS_FLG_AIM_LEVEL  (1U << 14)                                                        // Jtg_no 2: neither KEY_AIM_UP nor KEY_AIM_DOWN held
#define STATUS_FLG_AIM_UP     (1U << 15)                                                        // Jtg_no 4: aiming up (KEY_AIM_UP held)
#define STATUS_FLG_AIM_MASK   (STATUS_FLG_AIM_DOWN | STATUS_FLG_AIM_LEVEL | STATUS_FLG_AIM_UP)  // the three Jtg_no bits
#define STATUS_FLG_AIM_SHIFT  13                                                                // brings the field down to Jtg_no
#define STATUS_FLG_AIM_UP_NO  15                                                                // bit number of STATUS_FLG_AIM_UP

#define NECK_FLG_DISABLE          (1UL << 0)  // Neck_flg (ENEMY_WORK, PLAYER_WORK; read in EM_SUB.C): skip neck rotation entirely
#define NECK_FLG_LOCK_BODY_YAW    (1UL << 1)  // yaw follows the body's facing, ignoring the look-at target
#define NECK_FLG_CUSTOM_TARGET    (1UL << 2)  // aim at Neck_point_x/y/z; y 0x8000: neck of G.pEnemy[x], x 0x15: the work's own neck
#define NECK_FLG_FIXED_ANGLE      (1UL << 3)  // yaw and pitch taken from Neck_point_y/z, no look-at calculation
#define NECK_FLG_FREEZE_PITCH     (1UL << 4)  // pitch stays at the joint's current Cdir_z
#define NECK_FLG_PITCH_TURN_AWAY  (1UL << 5)  // nodding pitch: Neck_point_x counts swings, y is the goal, z is nonzero once started
#define NECK_FLG_YAW_TURN_AWAY    (1UL << 6)  // side-to-side yaw, Neck_point_x/y/z used the same way
#define NECK_FLG_SCE_SPEED        (1UL << 7)  // use the Sce_add_dir_y/z turn steps; Rot_neck keeps its own target

#define DAMAGE_FLG_HIT_FRONT         (1UL << 5)  // Damage_flg (shared with PLAYER_WORK; bits 5-7 from ang_dif = attack direction minus target Cdir_y): front hit, |ang_dif| < 0x400; selects the knockback direction
#define DAMAGE_FLG_HIT_LEFT          (1UL << 6)  // hit on the left, ang_dif in [0xA00,0xE00); with HIT_RIGHT, picks the death effect part
#define DAMAGE_FLG_HIT_RIGHT         (1UL << 7)  // hit on the right, ang_dif in [0x200,0x600); with HIT_LEFT, picks the death effect part
#define DAMAGE_FLG_FIXED_CLEAR_MASK  0xFF00U     // clears the three bits above, keeps the hit_flg payload
#define DAMAGE_FLG_NONE              0           // no bit set; stored by Pl_init, Spl_Init and Select_pl_set

#define DAMAGE_CNT_NONE  0x00  // Damage_cnt (shared with PLAYER_WORK): no count and no hold
#define DAMAGE_CNT_MASK  0x7F  // frames left in bits 0-6; Player_move and the enemy mains count it down while nonzero
#define DAMAGE_CNT_HOLD  0x80  // stays set until code clears it; Sce_Damage and the bite/grab checks skip the target

#endif      // EM_BE_H
