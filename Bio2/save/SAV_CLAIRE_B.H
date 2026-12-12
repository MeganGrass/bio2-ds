/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\save\SAV_CLAIRE_B.H
 */

#ifndef _SAV_CLAIRE_B_H_
#define _SAV_CLAIRE_B_H_

#include "TYPES.H"

#include "MEM_CARD.H"
#include "SND.H"
#include "PL\PL_ID.H"
#include "ROOM\ROOM.H"
#include "STAGE\STAGE.H"

// initial save data of a new game of Claire, scenario B (INIT_DATA_CLAIRE_B): record 3 of INIT_TBL.DAT, members not listed are 0
SAVE_DATA Sav_claire_b =
{
    {                                       // Card_head
        { 'S', 'C' },                       // magic
        0x11,                               // type: one icon frame
        1,                                  // blockEntry
        { 0 },                              // title, empty
        { 0 },                              // reserve
        {                                   // clut
            0x00, 0x00, 0x21, 0x04, 0xD5, 0x29, 0x93, 0x21, 0x0D, 0x15, 0x57, 0x3A, 0x0A, 0x19, 0x55, 0x3A,
            0xE9, 0x10, 0x8E, 0x21, 0x85, 0x08, 0xAD, 0x31, 0x83, 0x1C, 0x26, 0x4D, 0x4A, 0x31, 0x21, 0x04
        },
        {                                   // icon: frame 0 is 16x16 pixels at 4 bits each, frames 1 and 2 are 0
            {
                0xDD, 0xCD, 0x88, 0xAA, 0xAA, 0x11, 0xAA, 0xD1,  // row 0 //
                0xCD, 0x99, 0x8A, 0x8A, 0x66, 0xAA, 0xA1, 0x1A,  // row 1 //
                0x9C, 0x97, 0xA8, 0x6A, 0xAA, 0xAA, 0x1A, 0xAA,  // row 2 //
                0x78, 0x98, 0x11, 0xAA, 0x66, 0x1A, 0xAA, 0xA1,  // row 3 //
                0x89, 0x19, 0xAA, 0x6A, 0xAA, 0xA6, 0x11, 0xA1,  // row 4 //
                0x98, 0xAA, 0x64, 0x4A, 0xA6, 0xA1, 0x1A, 0xA1,  // row 5 //
                0x9C, 0x4A, 0x44, 0x44, 0x66, 0x1A, 0x11, 0xA1,  // row 6 //
                0x6D, 0xA1, 0x4A, 0xA8, 0xAA, 0x18, 0xAA, 0xA1,  // row 7 //
                0x8D, 0x61, 0x9A, 0x88, 0x8A, 0x14, 0x8A, 0xA1,  // row 8 //
                0x1D, 0x5A, 0x55, 0x48, 0x33, 0x14, 0x1A, 0xA1,  // row 9 //
                0xDD, 0x3A, 0x45, 0x48, 0x32, 0x14, 0x11, 0xA1,  // row 10 //
                0xDD, 0x9A, 0x35, 0x44, 0x44, 0xA4, 0xDA, 0x11,  // row 11 //
                0xDD, 0x8A, 0x83, 0x88, 0x44, 0xA8, 0xDD, 0x11,  // row 12 //
                0xDD, 0xDA, 0x38, 0x44, 0x84, 0xAA, 0x1D, 0x1D,  // row 13 //
                0xDD, 0xDA, 0x41, 0x84, 0xA8, 0xA8, 0x11, 0xD1,  // row 14 //
                0xDD, 0x1D, 0x11, 0xAA, 0x8A, 0xA8, 0x11, 0x11  // row 15 //
            }
        }
    },
    0,                                      // Game_play_time
    216000,                                 // Front_play_time, one hour of frames at 60 a second
    0,                                      // Max_item_num
    0,                                      // Stereo
    PLD_CLAIRE,                             // Pl_id
    AREA_16,                                // Save_area
    100,                                    // Vol_Se, percent
    100,                                    // Vol_Bgm, percent
    0,                                      // Key_idx
    0,                                      // Pl_poison_down
    0,                                      // Pl_poison_timer
    0,                                      // Dummy16
    0,                                      // Status_bak
    0,                                      // Equip_id
    0,                                      // Equip_no
    0,                                      // Pl_life
    0,                                      // Zonbi_cnt
    0,                                      // Cure_cnt
    0,                                      // Save_cnt
    0,                                      // Pl_pos_x
    0,                                      // Pl_pos_y
    0,                                      // Pl_pos_z
    0,                                      // Weapon_mugen
    {                                       // Bgm_tbl: a block per stage, a slot per room (ROOM.H)
        // stage 1
        BGM_ROOM(0x0B, 0x01),                                  // ROOM_100 Back street west //
        BGM_ROOM(BGM_WAIT_MAIN | 0x01, BGM_WAIT_SUB | 0x00),   // ROOM_101 Gun shop //
        BGM_ROOM(0x00, BGM_NONE),                              // ROOM_102 Alley //
        BGM_ROOM(0x00, 0x05),                                  // ROOM_103 Grounds hall //
        BGM_ROOM(0x0B, 0x01),                                  // ROOM_104 Back street east //
        BGM_ROOM(0x00, 0x05),                                  // ROOM_105 Grounds rear //
        BGM_ROOM(BGM_NONE, BGM_WAIT_SUB | 0x03),               // ROOM_106 Hut //
        BGM_ROOM(0x00, 0x05),                                  // ROOM_107 Grounds east //
        BGM_ROOM(0x00, BGM_WAIT_SUB | 0x02),                   // ROOM_108 Rooftop //
        BGM_ROOM(0x08, BGM_WAIT_SUB1 | 0x07),                  // ROOM_109 2F back entrance //
        BGM_ROOM(0x04, BGM_NONE),                              // ROOM_10A Helipad corridor //
        BGM_ROOM(BGM_WAIT_MAIN | 0x16, BGM_WAIT_SUB | 0x04),   // ROOM_10B Art storeroom //
        BGM_ROOM(0x08, BGM_NONE),                              // ROOM_10C 2F staircase //
        BGM_ROOM(BGM_NONE, BGM_NONE),                          // ROOM_10D Chief's corridor //
        BGM_ROOM(BGM_WAIT_MAIN | 0x0A, BGM_WAIT_SUB | 0x09),   // ROOM_10E Reception room //
        BGM_ROOM(0x0C, BGM_NONE),                              // ROOM_10F 2F save room //
        BGM_ROOM(0x05, BGM_NONE),                              // ROOM_110 2F hall //
        BGM_ROOM(BGM_NONE, BGM_WAIT_SUB | 0x0B),               // ROOM_111 Clock stand //
        BGM_ROOM(0x02, BGM_NONE),                              // ROOM_112 Library //
        BGM_ROOM(0x08, BGM_NONE),                              // ROOM_113 T-shaped corridor //
        BGM_ROOM(BGM_NONE, BGM_WAIT_SUB | 0x0A),               // ROOM_114 Reverse U-shaped corridor //
        BGM_ROOM(BGM_WAIT_MAIN | 0x0D, BGM_WAIT_SUB | 0x0C),   // ROOM_115 S.T.A.R.S. room //
        BGM_ROOM(0x2F, BGM_NONE),                              // ROOM_116 Right staircase //
        BGM_ROOM(0x05, BGM_NONE),                              // ROOM_117 3F hall //
        BGM_ROOM(0x00, BGM_NONE),                              // ROOM_118 Extra 2 //
        BGM_ROOM(0x00, BGM_NONE),                              // ROOM_119 Extra 3 //
        BGM_ROOM(0x29, BGM_NONE),                              // ROOM_11A Extra 4 //
        BGM_ROOM(0x00, BGM_NONE),                              // ROOM_11B Extra 5 //
        BGM_ROOM(BGM_NONE, BGM_NONE),                          // ROOM_11C Bonus rooftop //
        BGM_ROOM(BGM_NONE, BGM_NONE),                          // ROOM_11D Alley (backup) //
        BGM_ROOM(BGM_NONE, BGM_NONE),                          // unused slot 30 //
        // stage 2
        BGM_ROOM(0x05, BGM_NONE),                              // ROOM_200 Hall //
        BGM_ROOM(0x07, BGM_NONE),                              // ROOM_201 Waiting room //
        BGM_ROOM(0x06, BGM_NONE),                              // ROOM_202 West office //
        BGM_ROOM(0x07, BGM_NONE),                              // ROOM_203 Document room //
        BGM_ROOM(0x07, BGM_NONE),                              // ROOM_204 L-shaped corridor //
        BGM_ROOM(0x07, BGM_NONE),                              // ROOM_205 In front of the conference room //
        BGM_ROOM(0x07, BGM_WAIT_SUB | 0x08),                   // ROOM_206 Investigation conference room //
        BGM_ROOM(0x07, BGM_NONE),                              // ROOM_207 1F staircase corridor //
        BGM_ROOM(0x0C, BGM_NONE),                              // ROOM_208 Photo darkroom //
        BGM_ROOM(BGM_NONE, BGM_NONE),                          // ROOM_209 Evidence storeroom //
        BGM_ROOM(0x07, BGM_NONE),                              // ROOM_20A Rest corridor //
        BGM_ROOM(0x19, BGM_NONE),                              // ROOM_20B East office //
        BGM_ROOM(0x07, BGM_NONE),                              // ROOM_20C Vertical U-shaped corridor //
        BGM_ROOM(BGM_WAIT_MAIN | 0x1E, BGM_NONE),              // ROOM_20D Press room //
        BGM_ROOM(BGM_NONE, BGM_WAIT_SUB | 0x04),               // ROOM_20E Interrogation room //
        BGM_ROOM(BGM_NONE, BGM_NONE),                          // ROOM_20F Right staircase corridor //
        BGM_ROOM(BGM_NONE, BGM_NONE),                          // ROOM_210 Night duty room //
        BGM_ROOM(0x03, BGM_NONE),                              // ROOM_211 Basement east //
        BGM_ROOM(0x00, BGM_NONE),                              // ROOM_212 Outer moat //
        BGM_ROOM(BGM_NONE, 0x0D),                              // ROOM_213 Machine room //
        BGM_ROOM(0x03, BGM_NONE),                              // ROOM_214 Firearms storeroom //
        BGM_ROOM(BGM_WAIT_MAIN | 0x01, BGM_WAIT_SUB | 0x00),   // ROOM_215 Autopsy room //
        BGM_ROOM(0x03, BGM_NONE),                              // ROOM_216 Underground parking lot //
        BGM_ROOM(BGM_NONE, BGM_NONE),                          // ROOM_217 Rooftop //
        BGM_ROOM(BGM_NONE, BGM_NONE),                          // ROOM_218 Rooftop //
        BGM_ROOM(0x03, BGM_NONE),                              // ROOM_219 Holding cell corridor //
        BGM_ROOM(BGM_NONE, BGM_WAIT_SUB | 0x03),               // ROOM_21A Kennel //
        BGM_ROOM(BGM_NONE, BGM_WAIT_SUB | 0x11),               // ROOM_21B Chief's office //
        BGM_ROOM(BGM_NONE, BGM_NONE),                          // unused slot 28 //
        BGM_ROOM(BGM_NONE, BGM_NONE),                          // unused slot 29 //
        // stage 3
        BGM_ROOM(BGM_WAIT_MAIN | 0x21, BGM_WAIT_SUB | 0x32),   // ROOM_300 Chief's hidden room //
        BGM_ROOM(BGM_NONE, BGM_NONE),                          // ROOM_301 Holding cells //
        BGM_ROOM(0x0F, BGM_NONE),                              // ROOM_302 Sewage treatment basement T //
        BGM_ROOM(BGM_NONE, BGM_NONE),                          // ROOM_303 Leon boss //
        BGM_ROOM(0x0F, BGM_NONE),                              // ROOM_304 Leon exit //
        BGM_ROOM(0x2E, BGM_NONE),                              // ROOM_305 Outer sedimentation basin //
        BGM_ROOM(0x14, BGM_NONE),                              // ROOM_306 Treatment upper room //
        BGM_ROOM(BGM_NONE, 0x14),                              // ROOM_307 Passage under construction //
        BGM_ROOM(0x04, BGM_NONE),                              // ROOM_308 Hidden passage //
        BGM_ROOM(BGM_WAIT_MAIN | 0x10, 0x2E),                  // ROOM_309 Claire boss //
        BGM_ROOM(0x0F, BGM_WAIT_SUB | 0x10),                   // ROOM_30A Claire exit //
        BGM_ROOM(0x0F, BGM_NONE),                              // ROOM_30B Sewage treatment basement 2 //
        BGM_ROOM(0x0C, BGM_NONE),                              // ROOM_30C Sewage treatment save room west //
        BGM_ROOM(0x0C, BGM_NONE),                              // ROOM_30D Sewage treatment save room east //
        BGM_ROOM(BGM_NONE, BGM_NONE),                          // unused slot 14 //
        BGM_ROOM(BGM_NONE, BGM_NONE),                          // unused slot 15 //
        // stage 4
        BGM_ROOM(BGM_NONE, BGM_WAIT_SUB1 | 0x16),              // ROOM_400 Branching passage //
        BGM_ROOM(0x1F, BGM_NONE),                              // ROOM_401 South management room //
        BGM_ROOM(0x0F, BGM_NONE),                              // ROOM_402 L-shaped corridor //
        BGM_ROOM(0x0C, BGM_NONE),                              // ROOM_403 North management room //
        BGM_ROOM(BGM_NONE, BGM_NONE),                          // ROOM_404 T-shaped corridor //
        BGM_ROOM(0x0F, BGM_WAIT_SUB1 | 0x18),                  // ROOM_405 Sewer main A //
        BGM_ROOM(BGM_NONE, BGM_NONE),                          // ROOM_406 Flood passage //
        BGM_ROOM(0x0F, BGM_WAIT_SUB1 | 0x19),                  // ROOM_407 Sewer main B //
        BGM_ROOM(0x14, BGM_WAIT_SUB1 | 0x1A),                  // ROOM_408 Atrium 1F //
        BGM_ROOM(0x14, BGM_WAIT_SUB1 | 0x18),                  // ROOM_409 Atrium 2F //
        BGM_ROOM(BGM_WAIT_MAIN | 0x1A, BGM_NONE),              // ROOM_40A Gas passage //
        BGM_ROOM(0x1B, BGM_WAIT_SUB | 0x03),                   // ROOM_40B Hidden passage //
        BGM_ROOM(0x1F, BGM_WAIT_SUB0 | 0x17),                  // ROOM_40C Dust chute //
        BGM_ROOM(0x17, BGM_NONE),                              // ROOM_40D Cave //
        BGM_ROOM(0x17, BGM_WAIT_SUB | 0x1C),                   // ROOM_40E Underground delivery entrance //
        BGM_ROOM(0x1F, BGM_WAIT_SUB1 | 0x23),                  // ROOM_40F Ventilation shaft //
        BGM_ROOM(0x14, BGM_NONE),                              // ROOM_410 Garbage dump //
        BGM_ROOM(BGM_NONE, BGM_NONE),                          // unused slot 17 //
        BGM_ROOM(BGM_NONE, BGM_NONE),                          // unused slot 18 //
        // stage 5
        BGM_ROOM(0x1C, BGM_NONE),                              // ROOM_500 Ropeway //
        BGM_ROOM(0x0E, BGM_NONE),                              // ROOM_501 Ropeway platform //
        BGM_ROOM(0x0E, BGM_NONE),                              // ROOM_502 Underground passage //
        BGM_ROOM(0x13, BGM_NONE),                              // ROOM_503 Panel room //
        BGM_ROOM(0x13, 0x1F),                                  // ROOM_504 Turntable (with) //
        BGM_ROOM(0x20, BGM_WAIT_SUB | 0x09),                   // ROOM_505 Train //
        BGM_ROOM(0x13, 0x1F),                                  // ROOM_506 Turntable (without) //
        BGM_ROOM(BGM_WAIT_MAIN | 0x1E, 0x21),                  // ROOM_507 Hidden room //
        BGM_ROOM(0x0E, BGM_NONE),                              // ROOM_508 Underground passage B //
        BGM_ROOM(0x20, BGM_WAIT_SUB | 0x24),                   // ROOM_509 Turntable 2 //
        BGM_ROOM(BGM_NONE, BGM_NONE),                          // unused slot 10 //
        BGM_ROOM(BGM_NONE, BGM_NONE),                          // unused slot 11 //
        // stage 6
        BGM_ROOM(BGM_NONE, BGM_WAIT_SUB1 | 0x14),              // ROOM_600 Turntable 2 //
        BGM_ROOM(BGM_NONE, BGM_NONE),                          // ROOM_601 Elevator //
        BGM_ROOM(BGM_NONE, BGM_WAIT_SUB1 | 0x20),              // ROOM_602 Passage //
        BGM_ROOM(BGM_NONE, BGM_WAIT_SUB1 | 0x20),              // ROOM_603 Pump room //
        BGM_ROOM(BGM_WAIT_MAIN | 0x1D, BGM_WAIT_SUB1 | 0x25),  // ROOM_604 Power room upper //
        BGM_ROOM(BGM_NONE, BGM_WAIT_SUB1 | 0x25),              // ROOM_605 Power room S //
        BGM_ROOM(0x22, BGM_NONE),                              // ROOM_606 Turntable B3 //
        BGM_ROOM(0x0C, BGM_NONE),                              // ROOM_607 Security room //
        BGM_ROOM(0x22, BGM_WAIT_SUB1 | 0x27),                  // ROOM_608 Main shaft //
        BGM_ROOM(BGM_NONE, BGM_NONE),                          // ROOM_609 Private room A //
        BGM_ROOM(BGM_NONE, BGM_NONE),                          // ROOM_60A Private room B //
        BGM_ROOM(0x22, BGM_NONE),                              // ROOM_60B Left passage //
        BGM_ROOM(0x22, BGM_NONE),                              // ROOM_60C Right passage //
        BGM_ROOM(BGM_NONE, BGM_NONE),                          // ROOM_60D Freezer room //
        BGM_ROOM(BGM_NONE, BGM_WAIT_SUB1 | 0x14),              // ROOM_60E Top of the stairs //
        BGM_ROOM(0x24, BGM_NONE),                              // ROOM_60F G capsule //
        BGM_ROOM(BGM_NONE, BGM_NONE),                          // ROOM_610 CT scan //
        BGM_ROOM(0x22, BGM_NONE),                              // ROOM_611 Main shaft //
        BGM_ROOM(0x22, BGM_NONE),                              // ROOM_612 Control room //
        BGM_ROOM(0x25, BGM_NONE),                              // ROOM_613 Computer room //
        BGM_ROOM(0x22, BGM_NONE),                              // ROOM_614 T-shaped corridor //
        BGM_ROOM(BGM_NONE, BGM_WAIT_SUB1 | 0x2D),              // ROOM_615 P-4 laboratory //
        BGM_ROOM(0x22, BGM_NONE),                              // ROOM_616 Corridor in front of the storeroom //
        BGM_ROOM(BGM_WAIT_MAIN | 0x12, BGM_WAIT_SUB1 | 0x34),  // ROOM_617 G storeroom //
        BGM_ROOM(BGM_NONE, BGM_NONE),                          // unused slot 24 //
        BGM_ROOM(BGM_NONE, BGM_NONE),                          // unused slot 25 //
        // stage 7
        BGM_ROOM(0x11, BGM_NONE),                              // ROOM_700 Entrance //
        BGM_ROOM(0x11, BGM_NONE),                              // ROOM_701 Platform //
        BGM_ROOM(0x11, BGM_WAIT_SUB1 | 0x2F),                  // ROOM_702 Tyrant room //
        BGM_ROOM(0x11, BGM_NONE),                              // ROOM_703 Train yard //
        BGM_ROOM(0x11, BGM_NONE),                              // ROOM_704 Rail car //
        BGM_ROOM(BGM_NONE, BGM_NONE),                          // unused slot 5 //
        BGM_ROOM(BGM_NONE, BGM_NONE),                          // unused slot 6 //
        BGM_ROOM(0x00, 0x00)                                   // unused slot 7 //
    },                                      // Bgm_tbl
    0,                                      // F_atari
    0,                                      // U_atari
    0,                                      // Use_id
    0,                                      // Get_id
    { 0 },                                  // Sce_work
    { 0 },                                  // DSce_work
    { 0 },                                  // Sce_tmp_work
    STAGE_1,                                // Stage_no
    ROOM_100,                               // Room_no
    0,                                      // Cut_no
    0,                                      // Room_no_old
    0,                                      // Cut_no_old
    0,                                      // Sce_random
    0,                                      // Player_life
    0,                                      // Sce_timer
    0,                                      // Change_player
    0,                                      // Def_em_set
    0,                                      // Def_aot_set
    0                                       // Count_down_timer
};

#endif      // _SAV_CLAIRE_B_H_
