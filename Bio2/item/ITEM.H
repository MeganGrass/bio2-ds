/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\item\ITEM.H
 */

#ifndef _ITEM_H_
#define _ITEM_H_

#define ITEM_CNT_GRAY       0x00   // Item_num_col: count in gray
#define ITEM_CNT_RED        0x01   // count in red
#define ITEM_CNT_YELLOW     0x02   // count in yellow
#define ITEM_CNT_GREEN      0x03   // count in green
#define ITEM_CNT_NONE       0x04   // no count shown
#define ITEM_CNT_PERC       0x80   // count is a percentage

#define ITEM_MIX_NONE       0x00   // St.Sub_rtn3 in St_com_mix: no combination, selecting the second item
#define ITEM_MIX_SLIDE      0x01   // cursor box slides to the result
#define ITEM_MIX_PACK       0x02   // close the emptied slot in the list, then return; use/equip also enter here
#define ITEM_MIX_REJECT     0x03   // show the "cannot combine" message, then return to the list
#define ITEM_MIX_CREATE     0x04   // result item replaces the main slot, sub slot emptied; from here on also ITEM_MIX_DATA.Mix_type
#define ITEM_MIX_ADD_MAIN   0x05   // add sub count to main; overflow stays in sub
#define ITEM_MIX_ADD_SUB    0x06   // add main count to sub; overflow stays in main
#define ITEM_MIX_LOAD_MAIN  0x07   // main launcher takes the round in sub, sub becomes the old round
#define ITEM_MIX_LOAD_SUB   0x08   // sub launcher takes the round in main, main becomes the old round
#define ITEM_MIX_CONV_MAIN  0x09   // convert up to 6 rounds in main using sub; no row uses it
#define ITEM_MIX_CONV_SUB   0x0A   // convert up to 6 rounds in sub using main; only Mix_m_a/Mix_m_b, themselves unused
#define ITEM_MIX_HERB       0x0B   // herb combination: confirm message, then ITEM_MIX_CREATE

#define ITEM_ALT_00         0x00   // Item_attribute, also bit number in SaveData.Item_c_flg: no alternate name
#define ITEM_ALT_89         0x01   // Precinct Key -> Spade Key
#define ITEM_ALT_90         0x02   // Precinct Key -> Diamond Key
#define ITEM_ALT_31         0x03   // Small Key -> Desk Key; no Item_data_tbl row uses it
#define ITEM_ALT_91         0x04   // Precinct Key -> Heart Key
#define ITEM_ALT_92         0x05   // Precinct Key -> Club Key
#define ITEM_ALT_51         0x06   // Red Jewel -> Virgin Heart
#define ITEM_ALT_67         0x07   // Crank -> Square Crank
#define ITEM_ALT_93         0x08   // C. Panel Key -> Down Key
#define ITEM_ALT_94         0x09   // C. Panel Key -> Up Key
#define ITEM_ALT_83         0x0A   // Special Key -> Locker Key

#define ITEM_00      0      // item id: no item (empty name)
#define ITEM_01      1      // Knife
#define ITEM_02      2      // Hand Gun
#define ITEM_03      3      // Hand Gun
#define ITEM_04      4      // C. Hand Gun
#define ITEM_05      5      // Magnum
#define ITEM_06      6      // C. Magnum
#define ITEM_07      7      // Shotgun
#define ITEM_08      8      // C. Shotgun
#define ITEM_09      9      // G. Launcher
#define ITEM_10     10      // G. Launcher
#define ITEM_11     11      // G. Launcher
#define ITEM_12     12      // Bow Gun
#define ITEM_13     13      // Colt S.A.A.
#define ITEM_14     14      // Spark Shot
#define ITEM_15     15      // S. Machine Gun
#define ITEM_16     16      // Flamethrower
#define ITEM_17     17      // R. Launcher
#define ITEM_18     18      // Gatling Gun
#define ITEM_19     19      // Hand Gun
#define ITEM_20     20      // H. Gun Bullets
#define ITEM_21     21      // Shotgun Shells
#define ITEM_22     22      // M. Bullets
#define ITEM_23     23      // Fuel
#define ITEM_24     24      // G. Rounds
#define ITEM_25     25      // Flame Rounds
#define ITEM_26     26      // Acid Rounds
#define ITEM_27     27      // M.G. Bullets
#define ITEM_28     28      // S. Shot Bullets
#define ITEM_29     29      // Bow Gun Bolts
#define ITEM_30     30      // Ink Ribbon
#define ITEM_31     31      // Small Key
#define ITEM_32     32      // H. Gun Parts
#define ITEM_33     33      // Magnum Parts
#define ITEM_34     34      // Shotgun Parts
#define ITEM_35     35      // F. Aid Spray
#define ITEM_36     36      // Antivirus bomb
#define ITEM_37     37      // Chemical AC-W24
#define ITEM_38     38      // Green Herb
#define ITEM_39     39      // Red Herb
#define ITEM_40     40      // Blue Herb
#define ITEM_41     41      // Mixed Herb
#define ITEM_42     42      // Mixed Herb
#define ITEM_43     43      // Mixed Herb
#define ITEM_44     44      // Mixed Herb
#define ITEM_45     45      // Mixed Herb
#define ITEM_46     46      // Mixed Herb
#define ITEM_47     47      // Lighter
#define ITEM_48     48      // Lockpick
#define ITEM_49     49      // Picture
#define ITEM_50     50      // Valve Handle
#define ITEM_51     51      // Red Jewel
#define ITEM_52     52      // Red Card Key
#define ITEM_53     53      // Blue Card Key
#define ITEM_54     54      // Serpent Stone
#define ITEM_55     55      // Jaguar Stone
#define ITEM_56     56      // Blue Stone
#define ITEM_57     57      // Blue Stone
#define ITEM_58     58      // Eagle Stone
#define ITEM_59     59      // Bishop Plug
#define ITEM_60     60      // Rook Plug
#define ITEM_61     61      // Knight Plug
#define ITEM_62     62      // King Plug
#define ITEM_63     63      // W. Box Key
#define ITEM_64     64      // Detonator
#define ITEM_65     65      // Plastic Bomb
#define ITEM_66     66      // Bomb & Det.
#define ITEM_67     67      // Crank
#define ITEM_68     68      // Film
#define ITEM_69     69      // Film
#define ITEM_70     70      // Film
#define ITEM_71     71      // Unicorn Medal
#define ITEM_72     72      // Eagle Medal
#define ITEM_73     73      // Wolf Medal
#define ITEM_74     74      // G. Cogwheel
#define ITEM_75     75      // Manhole Opener
#define ITEM_76     76      // Main Fuse
#define ITEM_77     77      // Fuse Case
#define ITEM_78     78      // Vaccine
#define ITEM_79     79      // Vaccine Cart.
#define ITEM_80     80      // Film
#define ITEM_81     81      // Base Vaccine
#define ITEM_82     82      // G-virus
#define ITEM_83     83      // Special Key
#define ITEM_84     84      // Joint S Plug
#define ITEM_85     85      // Joint N Plug
#define ITEM_86     86      // Cord
#define ITEM_87     87      // Picture
#define ITEM_88     88      // Cabin Key
#define ITEM_89     89      // Precinct Key
#define ITEM_90     90      // Precinct Key
#define ITEM_91     91      // Precinct Key
#define ITEM_92     92      // Precinct Key
#define ITEM_93     93      // C. Panel Key
#define ITEM_94     94      // C. Panel Key
#define ITEM_95     95      // P. Room Key
#define ITEM_96     96      // MO disk
#define ITEM_97     97      // Lab Card Key
#define ITEM_98     98      // Master Key
#define ITEM_99     99      // Platform Key

#define ITEM_NO_ITEM        100    // empty row of Item_data_tbl and the name list
#define ITEM_FILE_TOP       104    // name list and picked-up id of file n: ITEM_FILE_TOP + n
#define ITEM_NAME_ALT_TOP   129    // name list: ITEM_NAME_ALT_TOP + ITEM_ALT_* is the alternate name
#define ITEM_ROUND_OFS      (ITEM_24 - ITEM_09)    // grenade launcher id + this = id of its loaded round

#define MUGEN_BIT(id)           (0x80000000UL >> (id))  // SaveData.Weapon_mugen bit of an item id (id 0 is the top bit); a set weapon bit gives infinite ammo

#define MUGEN_CHEAT             ((0xFFFFFFFFUL << (31 - ITEM_23)) & ~MUGEN_BIT(ITEM_18))  // cheat bits: every id up to ITEM_23 except the Gatling Gun

#define MUGEN_MANUAL_AIM_NO     31  // SaveData.Weapon_mugen bit 31 belongs to no weapon
#define MUGEN_MANUAL_AIM        MUGEN_BIT(MUGEN_MANUAL_AIM_NO)  // set = manual aim (no turn toward a target when raising a weapon, L1 ignored while aiming)

#endif      // _ITEM_H_
