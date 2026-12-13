/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\EM37_RNO.H
 */

#ifndef EM37_RNO_H
#define EM37_RNO_H

#define EM37_R1_HIDDEN            0   // ENEMY_WORK.Routine_1 of EM_R0_MOVE (Em37_mv_type00): hidden idle
#define EM37_R1_REACH             1   // reach at the player, no hit
#define EM37_R1_CURL              2   // swing and curl
#define EM37_R1_STRIKE            3   // strike at the slot angle
#define EM37_R1_WRITHE            4   // idle writhing
#define EM37_R1_STRETCH           5   // stretch out, then writhe
#define EM37_R1_SHRINK            6   // shrink away
#define EM37_R1_TURN              7   // turn to the player
#define EM37_R1_BOOT              8   // start-up sequence
#define EM37_R1_WHIP              9   // whip at the slot pose
#define EM37_R1_SWAY              10  // sway at the slot pose
#define EM37_R1_SWING             11  // swing at a random pose
#define EM37_R1_SWEEP             12  // sweep, no hit
#define EM37_R1_GRAB              13  // grab
#define EM37_R1_DEATH             14  // death
#define EM37_R1_WAIT              15  // held at full length

#define EM37_HIDDEN_IDLE          1   // Routine_2 of Em37_mv00: hidden

#define EM37_REACH_HALF           1   // Routine_2 of Em37_mv01: stretch to half length
#define EM37_REACH_FULL           2   // stretch to full length
#define EM37_REACH_HOLD           3   // hold
#define EM37_REACH_RETRACT        4   // retract

#define EM37_CURL_EXTEND          1   // Routine_2 of Em37_mv02: stretch out
#define EM37_CURL_SWING_OUT       2   // full length swing starts
#define EM37_CURL_SWING           3   // swing
#define EM37_CURL_COIL            4   // curl back
#define EM37_CURL_RETRACT         5   // retract

#define EM37_STRIKE_REACH         1   // Routine_2 of Em37_mv03: stretch out
#define EM37_STRIKE_EXTEND        2   // strike motion, to full length
#define EM37_STRIKE_HIT           3   // strike with hit test
#define EM37_STRIKE_RETRACT       4   // retract

#define EM37_WRITHE_LOOP          1   // Routine_2 of Em37_mv04: writhing

#define EM37_STRETCH_HALF         1   // Routine_2 of Em37_mv05: stretch to half length
#define EM37_STRETCH_FULL         2   // stretch to full length

#define EM37_SHRINK_LOOP          1   // Routine_2 of Em37_mv06: shrinking

#define EM37_TURN_LOOP            1   // Routine_2 of Em37_mv07: turning

#define EM37_BOOT_START           1   // Routine_2 of Em37_mv08: start (set by Em36)
#define EM37_BOOT_STRETCH         2   // stretch out
#define EM37_BOOT_JOLT_SETUP      3   // start the jolt
#define EM37_BOOT_JOLT            4   // jolt in x
#define EM37_BOOT_HOLD            5   // wait
#define EM37_BOOT_SHAKE           6   // shake (set by Em36)
#define EM37_BOOT_SHAKE_END       7   // shake over
#define EM37_BOOT_SHRINK          8   // shrink while turning (set by Em36)
#define EM37_BOOT_END             9   // stopped

#define EM37_WHIP_HALF            1   // Routine_2 of Em37_mv09: stretch to half length
#define EM37_WHIP_FULL            2   // stretch to full length
#define EM37_WHIP_SWING           3   // swing
#define EM37_WHIP_COIL_SETUP      4   // start the curl
#define EM37_WHIP_COIL            5   // curl back
#define EM37_WHIP_HOLD            6   // wait
#define EM37_WHIP_SHAKE           7   // shake (set by Em36)
#define EM37_WHIP_SHAKE_END       8   // shake over
#define EM37_WHIP_RETRACT         9   // retract (set by Em36)
#define EM37_WHIP_END             10  // stopped

#define EM37_SWAY_HALF            1   // Routine_2 of Em37_mv0a: stretch to half length
#define EM37_SWAY_FULL            2   // stretch to full length
#define EM37_SWAY_LOOP            3   // swaying
#define EM37_SWAY_ALT_SETUP       4   // start motion 7 or 8 (set from outside)
#define EM37_SWAY_ALT             5   // motion 7 or 8

#define EM37_SWING_HALF           1   // Routine_2 of Em37_mv0b: stretch to half length
#define EM37_SWING_FULL           2   // stretch to full length
#define EM37_SWING_LASH           3   // swing
#define EM37_SWING_COIL_SETUP     4   // start the curl
#define EM37_SWING_COIL           5   // curl back
#define EM37_SWING_HOLD           6   // wait
#define EM37_SWING_SHAKE          7   // shake (set by Em36)
#define EM37_SWING_SHAKE_END      8   // shake over
#define EM37_SWING_REGROW         9   // grow back (set by Em36)
#define EM37_SWING_RETRACT        10  // retract

#define EM37_SWEEP_STRETCH        1   // Routine_2 of Em37_mv0c: stretch out
#define EM37_SWEEP_PLAY           2   // motion 22
#define EM37_SWEEP_RETRACT_SETUP  3   // start the retract
#define EM37_SWEEP_RETRACT        4   // retract

#define EM37_GRAB_HALF            1   // Routine_2 of Em37_mv0d: stretch out
#define EM37_GRAB_FULL            2   // stretch to full length
#define EM37_GRAB_ATCK            3   // motion with hit test
#define EM37_GRAB_RETRACT_SETUP   4   // start the retract
#define EM37_GRAB_RETRACT         5   // retract

#define EM37_DEATH_STRETCH        1   // Routine_2 of Em37_mv0e: stretch out
#define EM37_DEATH_FULL           2   // stretch to full length
#define EM37_DEATH_WRITHE         3   // writhe
#define EM37_DEATH_FALL           4   // fall and bounce
#define EM37_DEATH_DARKEN         5   // darken
#define EM37_DEATH_FLATTEN        6   // flatten and fade
#define EM37_DEATH_END            7   // finished

#define EM37_WAIT_PLAY            1   // Routine_2 of Em37_mv0f: motion 13
#define EM37_WAIT_END             2   // switch to the start-up

#define EM37_PLDM_HIT_0           0   // player Routine_1 of PL_R0_EM_DAMAGE (Pldamage_Em37_tbl): hit, first side
#define EM37_PLDM_HIT_1           1   // hit, other side
#define EM37_PLDM_SLIDE           2   // slid to the wall
#define EM37_PLDM_KNOCK           3   // knocked down
#define EM37_PLDM_KNOCK_STEP      4   // knocked down, with footsteps

#define EM37_PLDM_HIT_PUSH        1   // player Routine_2 of Em37_pldm00: pushed
#define EM37_PLDM_HIT_END         2   // recover

#define EM37_PLDM_SLIDE_START     1   // player Routine_2 of Em37_pldm01: start motion 2
#define EM37_PLDM_SLIDE_MOVE      2   // slide until a wall is hit
#define EM37_PLDM_SLIDE_CRASH     3   // hit the wall
#define EM37_PLDM_SLIDE_DOWN      4   // motion 1
#define EM37_PLDM_SLIDE_GETUP     5   // motion 6 backwards

#define EM37_PLDM_KNOCK_PUSH      1   // player Routine_2 of func_801046AC and Em37_pldm03: pushed
#define EM37_PLDM_KNOCK_LIE       2   // motion 3, timed
#define EM37_PLDM_KNOCK_RISE      3   // motion 1
#define EM37_PLDM_KNOCK_GETUP     4   // motion 6 backwards

#endif      // EM37_RNO_H
