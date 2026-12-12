/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\flag\FLAG_KEY.H
 */

#ifndef FLAG_KEY_H
#define FLAG_KEY_H

#define DOOR_LOCK_0             0   // Key_flg bit (bank FLAG_KEY), one per lock, set once open; number = door Key_id or drawer data word; unused
#define DOOR_LOCK_1             1   // locked drawer, room 201 (Small Key or Lockpick)
#define DOOR_LOCK_2             2   // locked drawer, room 113 (Small Key or Lockpick)
#define DOOR_LOCK_3             3   // door between rooms 202 and 209 (no key): locked from 202, unlocked from 209
#define DOOR_LOCK_4             4   // door, room 20B (Precinct Key, item 91); a room 304 script also sets it
#define DOOR_LOCK_5             5   // door, room 204 (Precinct Key, item 89)
#define DOOR_LOCK_6             6   // unused
#define DOOR_LOCK_7             7   // unused
#define DOOR_LOCK_8             8   // door, room 207 (Precinct Key, item 90)
#define DOOR_LOCK_9             9   // door, room 114 (Precinct Key, item 89); a room 304 script also sets it
#define DOOR_LOCK_10            10  // door, room 105 to 106 (Cabin Key, item 88)
#define DOOR_LOCK_11            11  // unused
#define DOOR_LOCK_12            12  // door, room 20C (Precinct Key, item 92)
#define DOOR_LOCK_13            13  // door, room 20C (Precinct Key, item 90)
#define DOOR_LOCK_14            14  // door, room 211 (Precinct Key, item 92)
#define DOOR_LOCK_15            15  // door between rooms 200 and 202 (no key): locked from 200, unlocked from 202
#define DOOR_LOCK_16            16  // door between rooms 109 and 116 (no key): locked from 116, unlocked from 109; tested by a room 109 script
#define DOOR_LOCK_17            17  // door between rooms 200 and 20A (no key): unlocked from 20A or a room 200 script; while set, Computer200 (PC_EVENT.C) skips the first part of the unlock in scenario B
#define DOOR_LOCK_18            18  // drawer, room 10E: its script sets it on creating the drawer, no key needed
#define DOOR_LOCK_19            19  // door, room 20F (Precinct Key, item 92)
#define DOOR_LOCK_20            20  // door between rooms 609 and 60B (no key): locked from 60B, unlocked from 609
#define DOOR_LOCK_21            21  // door, room 60C (Lab Card Key, item 97)
#define DOOR_LOCK_22            22  // door, room 603 (P. Room Key, item 95)
#define DOOR_LOCK_23            23  // door, room 614 (Lab Card Key, item 97)
#define DOOR_LOCK_24            24  // door, room 606 (Master Key, item 98)
#define DOOR_LOCK_25            25  // unused
#define DOOR_LOCK_26            26  // door, room 700 to 701 (Platform Key, item 99)
#define DOOR_LOCK_27            27  // drawer, room 115: its script sets it before creating the drawer, no key needed
#define DOOR_LOCK_28            28  // unused
#define DOOR_LOCK_29            29  // unused
#define DOOR_LOCK_30            30  // unused
#define DOOR_LOCK_31            31  // unused
#define DOOR_LOCK_32            32  // unused
#define DOOR_LOCK_33            33  // unused
#define DOOR_LOCK_34            34  // unused
#define DOOR_LOCK_35            35  // unused
#define DOOR_LOCK_36            36  // unused
#define DOOR_LOCK_37            37  // unused
#define DOOR_LOCK_38            38  // unused
#define DOOR_LOCK_39            39  // unused
#define DOOR_LOCK_40            40  // unused
#define DOOR_LOCK_41            41  // unused
#define DOOR_LOCK_42            42  // unused
#define DOOR_LOCK_43            43  // unused
#define DOOR_LOCK_44            44  // unused
#define DOOR_LOCK_45            45  // unused
#define DOOR_LOCK_46            46  // unused
#define DOOR_LOCK_47            47  // unused
#define DOOR_LOCK_48            48  // unused
#define DOOR_LOCK_49            49  // unused
#define DOOR_LOCK_50            50  // unused
#define DOOR_LOCK_51            51  // unused
#define DOOR_LOCK_52            52  // unused
#define DOOR_LOCK_53            53  // unused
#define DOOR_LOCK_54            54  // unused
#define DOOR_LOCK_55            55  // unused
#define DOOR_LOCK_56            56  // unused
#define DOOR_LOCK_57            57  // unused
#define DOOR_LOCK_58            58  // unused
#define DOOR_LOCK_59            59  // unused
#define DOOR_LOCK_60            60  // unused
#define DOOR_LOCK_61            61  // unused
#define DOOR_LOCK_62            62  // unused
#define DOOR_LOCK_63            63  // unused

#endif      // FLAG_KEY_H
