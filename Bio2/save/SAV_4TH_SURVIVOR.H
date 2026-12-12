/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\save\SAV_4TH_SURVIVOR.H
 */

#ifndef _SAV_4TH_SURVIVOR_H_
#define _SAV_4TH_SURVIVOR_H_

#include "TYPES.H"

#include "MEM_CARD.H"
#include "SND.H"
#include "ROOM\ROOM.H"
#include "STAGE\STAGE.H"

// initial save data of a new game of The 4th Survivor (INIT_DATA_4TH_SURVIVOR): record 4 of INIT_TBL.DAT, members not listed are 0
SAVE_DATA Sav_4th_survivor =
{
    {                                       // Card_head
        { 'S', 'C' },                       // magic
        0x11,                               // type: one icon frame
        1,                                  // blockEntry
        { 0 },                              // title, empty
        { 0 },                              // reserve
        {                                   // clut
            0x00, 0x00, 0x63, 0x0C, 0x42, 0x08, 0x06, 0x00, 0x8A, 0x0C, 0xD6, 0x56, 0x08, 0x1D, 0xCE, 0x31,
            0xC6, 0x14, 0x4A, 0x21, 0x8C, 0x25, 0xAC, 0x2D, 0x0F, 0x3E, 0xA4, 0x10, 0x43, 0x19, 0x00, 0x04
        },
        {                                   // icon: frame 0 is 16x16 pixels at 4 bits each, frames 1 and 2 are 0
            {
                0xEE, 0x12, 0xDD, 0x68, 0x86, 0xDD, 0x21, 0xEE,  // row 0 //
                0xEE, 0x41, 0xD1, 0x68, 0x86, 0x1D, 0x14, 0xEE,  // row 1 //
                0x2E, 0xD1, 0x8D, 0x68, 0x86, 0xD8, 0x1D, 0xE2,  // row 2 //
                0x2E, 0x11, 0x11, 0xDD, 0xDD, 0x11, 0x11, 0xE2,  // row 3 //
                0xDE, 0x68, 0x99, 0x7B, 0xB7, 0x9A, 0x86, 0xED,  // row 4 //
                0x8E, 0x68, 0x99, 0x7B, 0xB7, 0x9A, 0x86, 0xE8,  // row 5 //
                0xDE, 0x2D, 0xFF, 0x81, 0x18, 0xFF, 0xD2, 0xED,  // row 6 //
                0x2E, 0xF1, 0x44, 0x2F, 0xF2, 0x44, 0x1F, 0xE2,  // row 7 //
                0x8E, 0xF2, 0x33, 0x1F, 0xF1, 0x33, 0x2F, 0xE8,  // row 8 //
                0x6E, 0x11, 0xFF, 0x81, 0x18, 0xFF, 0x11, 0xE6,  // row 9 //
                0xDE, 0x12, 0xDD, 0x8D, 0xD8, 0xDD, 0x21, 0xF1,  // row 10 //
                0x6F, 0x2D, 0xDD, 0xD1, 0x1D, 0xDD, 0x82, 0xD8,  // row 11 //
                0xD1, 0xD8, 0x11, 0x96, 0x69, 0x11, 0x9D, 0x66,  // row 12 //
                0x11, 0x1D, 0x62, 0x86, 0x68, 0xD6, 0xAA, 0xD6,  // row 13 //
                0x11, 0x11, 0x61, 0x98, 0x89, 0xD6, 0xA7, 0xD8,  // row 14 //
                0xD1, 0x1D, 0x21, 0xD8, 0x8D, 0xD1, 0xBC, 0xDD  // row 15 //
            }
        }
    },
    0,                                      // Game_play_time
    0,                                      // Front_play_time
    0,                                      // Max_item_num
    0,                                      // Stereo
    0,                                      // Pl_id
    AREA_0,                                 // Save_area
    0,                                      // Vol_Se, percent
    0,                                      // Vol_Bgm, percent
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
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_100 Back street west //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_101 Gun shop //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_102 Alley //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_103 Grounds hall //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_104 Back street east //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_105 Grounds rear //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_106 Hut //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_107 Grounds east //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_108 Rooftop //
        BGM_ROOM(0x28, BGM_NONE),                  // ROOM_109 2F back entrance //
        BGM_ROOM(0x28, BGM_NONE),                  // ROOM_10A Helipad corridor //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_10B Art storeroom //
        BGM_ROOM(0x28, BGM_NONE),                  // ROOM_10C 2F staircase //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_10D Chief's corridor //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_10E Reception room //
        BGM_ROOM(0x28, BGM_NONE),                  // ROOM_10F 2F save room //
        BGM_ROOM(0x28, BGM_NONE),                  // ROOM_110 2F hall //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_111 Clock stand //
        BGM_ROOM(0x28, BGM_NONE),                  // ROOM_112 Library //
        BGM_ROOM(0x28, BGM_NONE),                  // ROOM_113 T-shaped corridor //
        BGM_ROOM(0x28, BGM_NONE),                  // ROOM_114 Reverse U-shaped corridor //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_115 S.T.A.R.S. room //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_116 Right staircase //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_117 3F hall //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_118 Extra 2 //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_119 Extra 3 //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_11A Extra 4 //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_11B Extra 5 //
        BGM_ROOM(0x2D, BGM_WAIT_SUB | 0x31),       // ROOM_11C Bonus rooftop //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_11D Alley (backup) //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // unused slot 30 //
        // stage 2
        BGM_ROOM(0x05, BGM_NONE),                  // ROOM_200 Hall //
        BGM_ROOM(0x28, BGM_NONE),                  // ROOM_201 Waiting room //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_202 West office //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_203 Document room //
        BGM_ROOM(0x28, BGM_NONE),                  // ROOM_204 L-shaped corridor //
        BGM_ROOM(0x28, BGM_NONE),                  // ROOM_205 In front of the conference room //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_206 Investigation conference room //
        BGM_ROOM(0x28, BGM_NONE),                  // ROOM_207 1F staircase corridor //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_208 Photo darkroom //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_209 Evidence storeroom //
        BGM_ROOM(0x27, BGM_NONE),                  // ROOM_20A Rest corridor //
        BGM_ROOM(0x27, BGM_NONE),                  // ROOM_20B East office //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_20C Vertical U-shaped corridor //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_20D Press room //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_20E Interrogation room //
        BGM_ROOM(0x27, BGM_NONE),                  // ROOM_20F Right staircase corridor //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_210 Night duty room //
        BGM_ROOM(0x27, BGM_NONE),                  // ROOM_211 Basement east //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_212 Outer moat //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_213 Machine room //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_214 Firearms storeroom //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_215 Autopsy room //
        BGM_ROOM(0x27, BGM_NONE),                  // ROOM_216 Underground parking lot //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_217 Rooftop //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_218 Rooftop //
        BGM_ROOM(0x27, BGM_NONE),                  // ROOM_219 Holding cell corridor //
        BGM_ROOM(0x27, BGM_NONE),                  // ROOM_21A Kennel //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_21B Chief's office //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // unused slot 28 //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // unused slot 29 //
        // stage 3
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_300 Chief's hidden room //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_301 Holding cells //
        BGM_ROOM(0x27, BGM_NONE),                  // ROOM_302 Sewage treatment basement T //
        BGM_ROOM(0x27, BGM_NONE),                  // ROOM_303 Leon boss //
        BGM_ROOM(BGM_WAIT_MAIN | 0x27, BGM_NONE),  // ROOM_304 Leon exit //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_305 Outer sedimentation basin //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_306 Treatment upper room //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_307 Passage under construction //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_308 Hidden passage //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_309 Claire boss //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_30A Claire exit //
        BGM_ROOM(0x27, BGM_NONE),                  // ROOM_30B Sewage treatment basement 2 //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_30C Sewage treatment save room west //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_30D Sewage treatment save room east //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // unused slot 14 //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // unused slot 15 //
        // stage 4
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_400 Branching passage //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_401 South management room //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_402 L-shaped corridor //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_403 North management room //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_404 T-shaped corridor //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_405 Sewer main A //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_406 Flood passage //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_407 Sewer main B //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_408 Atrium 1F //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_409 Atrium 2F //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_40A Gas passage //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_40B Hidden passage //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_40C Dust chute //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_40D Cave //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_40E Underground delivery entrance //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_40F Ventilation shaft //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_410 Garbage dump //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // unused slot 17 //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // unused slot 18 //
        // stage 5
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_500 Ropeway //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_501 Ropeway platform //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_502 Underground passage //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_503 Panel room //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_504 Turntable (with) //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_505 Train //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_506 Turntable (without) //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_507 Hidden room //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_508 Underground passage B //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_509 Turntable 2 //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // unused slot 10 //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // unused slot 11 //
        // stage 6
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_600 Turntable 2 //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_601 Elevator //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_602 Passage //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_603 Pump room //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_604 Power room upper //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_605 Power room S //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_606 Turntable B3 //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_607 Security room //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_608 Main shaft //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_609 Private room A //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_60A Private room B //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_60B Left passage //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_60C Right passage //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_60D Freezer room //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_60E Top of the stairs //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_60F G capsule //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_610 CT scan //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_611 Main shaft //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_612 Control room //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_613 Computer room //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_614 T-shaped corridor //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_615 P-4 laboratory //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_616 Corridor in front of the storeroom //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_617 G storeroom //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // unused slot 24 //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // unused slot 25 //
        // stage 7
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_700 Entrance //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_701 Platform //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_702 Tyrant room //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_703 Train yard //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // ROOM_704 Rail car //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // unused slot 5 //
        BGM_ROOM(BGM_NONE, BGM_NONE),              // unused slot 6 //
        BGM_ROOM(0x00, 0x00)                       // unused slot 7 //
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

#endif      // _SAV_4TH_SURVIVOR_H_
