/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\def\ITEM.H
 */

#ifndef _ITEM_H_
#define _ITEM_H_

#define ITEM_CNT_GRAY       0x00   // item count display in gray
#define ITEM_CNT_RED        0x01   // item count display in red
#define ITEM_CNT_YELLOW     0x02   // item count display in yellow
#define ITEM_CNT_GREEN      0x03   // item count display in green
#define ITEM_CNT_NONE       0x04   // item does not have a count display
#define ITEM_CNT_PERC       0x80   // item count is percentage

#define ITEM_MIX_NONE       0x00   // no combination; also the idle selection state of St_com_mix
#define ITEM_MIX_SLIDE      0x01   // St_com_mix state: cursor-box slide animation after an accepted combination
#define ITEM_MIX_PACK       0x02   // St_com_mix state: compact the item list to close the emptied slot, then finish
#define ITEM_MIX_REJECT     0x03   // St_com_mix state: show the "cannot combine" message, then return to selection
#define ITEM_MIX_CREATE     0x04   // assemble a new result item (both slots consumed)
#define ITEM_MIX_ADD_MAIN   0x05   // merge counts, result kept in the main slot
#define ITEM_MIX_ADD_SUB    0x06   // merge counts, result kept in the sub slot
#define ITEM_MIX_LOAD_MAIN  0x07   // load weapon round from sub, result in the main slot
#define ITEM_MIX_LOAD_SUB   0x08   // load weapon round from main, result in the sub slot
#define ITEM_MIX_CONV_MAIN  0x09   // convert grenade round, result in the main slot (no data row uses it)
#define ITEM_MIX_CONV_SUB   0x0A   // convert grenade round, result in the sub slot (unreferenced Mix_m_a/Mix_m_b)
#define ITEM_MIX_HERB       0x0B   // herb combination

#define ITEM_ALT_00         0x00   // item does not have an alternate name after inspection
#define ITEM_ALT_89         0x01   // precinct key -> spade key
#define ITEM_ALT_90         0x02   // precinct key -> diamond key
#define ITEM_ALT_31         0x03   // small key -> desk key // unused?
#define ITEM_ALT_91         0x04   // precinct key -> heart key
#define ITEM_ALT_92         0x05   // precinct key -> club key
#define ITEM_ALT_51         0x06   // red jewel -> virgin heart
#define ITEM_ALT_67         0x07   // crank -> square crank
#define ITEM_ALT_93         0x08   // control panel key -> down key
#define ITEM_ALT_94         0x09   // control panel key -> up key
#define ITEM_ALT_83         0x0A   // special key -> locker key

#define ITEM_00      0      // no item
#define ITEM_01      1      // knife
#define ITEM_02      2      // handgun (h&k)
#define ITEM_03      3      // handgun (browning)
#define ITEM_04      4      // handgun (custom h&k)
#define ITEM_05      5      // magnum
#define ITEM_06      6      // magnum (custom)
#define ITEM_07      7      // shotgun
#define ITEM_08      8      // shotgun (custom)
#define ITEM_09      9      // grenade launcher (explosive)
#define ITEM_10     10      // grenade launcher (fire)
#define ITEM_11     11      // grenade launcher (acid)
#define ITEM_12     12      // crossbow
#define ITEM_13     13      // colt s.a.a.
#define ITEM_14     14      // spark shot
#define ITEM_15     15      // sub machine gun
#define ITEM_16     16      // flamethrower
#define ITEM_17     17      // rocket launcher
#define ITEM_18     18      // gatling gun
#define ITEM_19     19      // handgun (barretta)
#define ITEM_20     20      // handgun ammo
#define ITEM_21     21      // shotgun ammo
#define ITEM_22     22      // magnum ammo
#define ITEM_23     23      // fuel cannister
#define ITEM_24     24      // grenade (explosive)
#define ITEM_25     25      // grenade (fire)
#define ITEM_26     26      // grenade (acid)
#define ITEM_27     27      // sub machine gun ammo
#define ITEM_28     28      // spark shot battery
#define ITEM_29     29      // crossbow ammo
#define ITEM_30     30      // ink ribbon
#define ITEM_31     31      // small key
#define ITEM_32     32      // hand gun parts
#define ITEM_33     33      // magnum parts
#define ITEM_34     34      // shotgun parts
#define ITEM_35     35      // first aid spray
#define ITEM_36     36      // chemical fr-w09
#define ITEM_37     37      // chemical ac-w24
#define ITEM_38     38      // green herb
#define ITEM_39     39      // red herb
#define ITEM_40     40      // blue herb
#define ITEM_41     41      // mixed herb (green + green)
#define ITEM_42     42      // mixed herb (green + red)
#define ITEM_43     43      // mixed herb (green + blue)
#define ITEM_44     44      // mixed herb (green + green + green)
#define ITEM_45     45      // mixed herb (green + green + blue)
#define ITEM_46     46      // mixed herb (green + red + blue)
#define ITEM_47     47      // lighter
#define ITEM_48     48      // lock pick
#define ITEM_49     49      // picture
#define ITEM_50     50      // valve handle
#define ITEM_51     51      // red jewel
#define ITEM_52     52      // red keycard
#define ITEM_53     53      // blue keycard
#define ITEM_54     54      // serpent stone
#define ITEM_55     55      // jaguar stone
#define ITEM_56     56      // jaguar stone 1/2
#define ITEM_57     57      // jaguar stone 2/2
#define ITEM_58     58      // eagle stone
#define ITEM_59     59      // bishop
#define ITEM_60     60      // rook
#define ITEM_61     61      // knight
#define ITEM_62     62      // king
#define ITEM_63     63      // weapon box key
#define ITEM_64     64      // detonator
#define ITEM_65     65      // bomb
#define ITEM_66     66      // bomb and detonator
#define ITEM_67     67      // crank
#define ITEM_68     68      // film
#define ITEM_69     69      // film
#define ITEM_70     70      // film
#define ITEM_71     71      // unicorn medal
#define ITEM_72     72      // eagle medal
#define ITEM_73     73      // wolf medal
#define ITEM_74     74      // gear cogwheel
#define ITEM_75     75      // manhole opener
#define ITEM_76     76      // main fuse
#define ITEM_77     77      // fuse case
#define ITEM_78     78      // vaccine
#define ITEM_79     79      // vaccine cart
#define ITEM_80     80      // film
#define ITEM_81     81      // base vaccine
#define ITEM_82     82      // g-virus
#define ITEM_83     83      // special key
#define ITEM_84     84      // joint s plug
#define ITEM_85     85      // joint n plug
#define ITEM_86     86      // cord
#define ITEM_87     87      // film
#define ITEM_88     88      // cabin key
#define ITEM_89     89      // precinct key (spade)
#define ITEM_90     90      // precinct key (diamond)
#define ITEM_91     91      // precinct key (heart)
#define ITEM_92     92      // precinct key (club)
#define ITEM_93     93      // control panel key (down)
#define ITEM_94     94      // control panel key (up)
#define ITEM_95     95      // personal room key
#define ITEM_96     96      // mo disk
#define ITEM_97     97      // lab card key
#define ITEM_98     98      // master key
#define ITEM_99     99      // platform key

#endif      // _ITEM_H_
