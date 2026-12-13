/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\sce\SCE_WORK.H
 */

#ifndef _SCE_WORK_H_
#define _SCE_WORK_H_

// Work kind (Work_set, Se_on, Kage_set, Sce_espr_*): the work a script operates on; Work_no selects the instance
// @scd WORK_KIND enum
#define NO_WK          0 // VECTOR (Se_on), GsIDMATRIX (Sce_espr_*)
#define PL_WK          1 // G.pEnemy[0]
#define SPL_WK         2 // G.pEnemy[1]
#define EM_WK          3 // G.pEnemy[Work_no + 2]; Work_set with Work_no -1 reaches G.pEnemy[1], the sub-player
#define OM_WK          4 // G.Ob_model[Work_no]
#define WORK_TYPE_DOOR 5 // pDwork[Work_no]
#define ALL_WK         6 // every work (Sce_espr_task kills every sprite)

// Body-part matrix (Sce_espr_*, Get_matrix): a *_PARTS_WK base OR'ed with the part index (bits 0-4) selects pSin_parts_ptr[index].Workm
// @scd WORK_PARTS enum
#define PL_PARTS_WK  0x80 // G.pEnemy[0]
#define SPL_PARTS_WK 0xA0 // G.pEnemy[1]
#define EM_PARTS_WK  0xC0 // G.pEnemy[Work_no + 2]
#define OM_PARTS_WK  0xE0 // no case in Get_matrix

// Speed register (Speed_set: Spd_type): twelve consecutive SHORTs of the script task
// @scd SPEED enum
#define SPD_X   0  // speed X, added to the position
#define SPD_Y   1  // speed Y
#define SPD_Z   2  // speed Z
#define DSPD_X  3  // rotation speed X, added to Cdir
#define DSPD_Y  4  // rotation speed Y
#define DSPD_Z  5  // rotation speed Z
#define ASPD_X  6  // acceleration X, added to the speed
#define ASPD_Y  7  // acceleration Y
#define ASPD_Z  8  // acceleration Z
#define ADSPD_X 9  // rotation acceleration X, added to the rotation speed
#define ADSPD_Y 10 // rotation acceleration Y
#define ADSPD_Z 11 // rotation acceleration Z

// Work member (Member_set, Member_set2, Member_copy, Member_cmp, Member_calc, Member_calc2: Member)
// @scd MEMBER enum
#define MEMBER_BE_FLAG0     0  // Be_flg, low half
#define MEMBER_BE_FLAG1     1  // Be_flg, high half
#define MEMBER_ROUTINE0     2  // Routine_0
#define MEMBER_ROUTINE1     3  // Routine_1
#define MEMBER_ROUTINE2     4  // Routine_2
#define MEMBER_ROUTINE3     5  // Routine_3
#define MEMBER_ID           6  // Id
#define MEMBER_TYPE         7  // Type
#define MEMBER_AT_OBJ_NO    8  // At_obj_no
#define MEMBER_AT_SCE_NO    9  // At_sce_no
#define MEMBER_ATTRIBUTE    10 // Attribute
#define MEMBER_POS_X        11 // position, X
#define MEMBER_POS_Y        12 // position, Y
#define MEMBER_POS_Z        13 // position, Z
#define MEMBER_CDIR_X       14 // direction, X
#define MEMBER_CDIR_Y       15 // direction, Y
#define MEMBER_CDIR_Z       16 // direction, Z
#define MEMBER_NFLOOR       17 // nFloor
#define MEMBER_STATUS_FLAG  18 // Status_flg
#define MEMBER_GROUND       19 // Ground
#define MEMBER_DEST_X       20 // destination, X
#define MEMBER_DEST_Z       21 // destination, Z
#define MEMBER_SCE_FLAG     22 // Sce_flg
#define MEMBER_SCE_FREE0    23 // Sce_free0
#define MEMBER_SCE_FREE1    24 // Sce_free1
#define MEMBER_SCE_FREE2    25 // Sce_free2
#define MEMBER_SCE_FREE3    26 // Sce_free3
#define MEMBER_SPD_X_BYTE   27 // Spd_x, low byte
#define MEMBER_SPD_X        28 // speed, X
#define MEMBER_SPD_Y        29 // speed, Y
#define MEMBER_SPD_Z        30 // speed, Z
#define MEMBER_HOKAN_FLAG   31 // Hokan_flg
#define MEMBER_OFS_X        32 // Atd[0].Ofs_x
#define MEMBER_OFS_Y        33 // Atd[0].Ofs_y
#define MEMBER_OFS_Z        34 // Atd[0].Ofs_z
#define MEMBER_AT_W         35 // Atd[0].At_w
#define MEMBER_AT_H         36 // Atd[0].At_h
#define MEMBER_AT_D         37 // Atd[0].At_d
#define MEMBER_PARTS0_POS_Y 38 // Parts0_pos_y
#define MEMBER_SCA_OLD_X    39 // Sca_old_x
#define MEMBER_SCA_OLD_Z    40 // Sca_old_z
#define MEMBER_FREE1        41 // Free[1], low half; zombie: Walk_no (low byte), Kahan_r0
#define MEMBER_FREE2        42 // Free[1], high half; zombie: Etc_flg (EM10_EF_*)
#define MEMBER_DAMAGE_CNT   43 // Damage_cnt

// Super_set, Super_on Work_type (Obj_model_set: Super): bits 6-7 select the owner of the matrix, bits 0-5 the enemy or object number
// @scd SUPER_KIND enum
#define ON_WORLD 0x00 // GsIDMATRIX
#define ON_PL    0x40 // G.Player
#define ON_EM    0x80 // G.pEnemy[n]
#define ON_OM    0xC0 // G.Ob_model[n]

// Super_set, Super_on Work_no, player and enemy owners: bit 7 selects the sub-part matrix pSin_parts_ptr[Work_no & 0x7F]
// @scd SUPER_SUB_PART enum
#define ON_PARTS 0x80 // sub-part of the owner

// Parts_set Work_type: the field of pSin_parts_ptr[Ptr] to store
// @scd PARTS_FIELD enum
#define PARTS_RGB0    0 // Poly_rgb, low half
#define PARTS_RGB1    1 // Poly_rgb, byte 2
#define PARTS_BE_FLG  2 // Be_flg, low half
#define PARTS_BE_FLG2 3 // Be_flg, high half
#define PARTS_DIR_X   4 // Cdir_x
#define PARTS_CDIR_Y  5 // Cdir_y
#define PARTS_CDIR_Z  6 // Cdir_z

#endif      // _SCE_WORK_H_
