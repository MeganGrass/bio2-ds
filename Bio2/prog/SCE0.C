/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\SCE0.C
 */
#include "DEF\TYPES.H"
#include <ASM.H>
#include <LIBETC.H>
#include <LIBGPU.H>
#include <LIBGS.H>
#include <LIBGTE.H>
#include <LIBSPU.H>
#include <MALLOC.H>
#include <STRINGS.H>
#include "ROOM.H"
#include "SLD.H"
#include "SCE0.H"
#include "CD.H"
#include "EM_SUB.H"
#include "ESP.H"
#include "ESP_R.H"
#include "DEF\RND.H"
#include "JOINT.H"
#include "MAIN.H"
#include "MD_SUB.H"
#include "OM.H"
#include "OMA.H"
#include "PL_WEP.H"
#include "SCE1.H"
#include "SCE2.H"
#include "STATUS.H"
#include "SUB.H"
#include "TITLE.H"
#include "GAME.H"
#include "DEF\FLAG.H"
#include "DEF\SCENARIO.H"

// enemy sound-effect pair table, read by Sce_se_set
UCHAR em_se_tbl[200] =
{
    3,     // 0 //
    0,     // 1 //
    5,     // 2 //
    0,     // 3 //
    6,     // 4 //
    0,     // 5 //
    36,    // 6 //
    0,     // 7 //
    46,    // 8 //
    0,     // 9 //
    47,    // 10 //
    0,     // 11 //
    12,    // 12 //
    0,     // 13 //
    13,    // 14 //
    0,     // 15 //
    14,    // 16 //
    0,     // 17 //
    51,    // 18 //
    0,     // 19 //
    15,    // 20 //
    0,     // 21 //
    16,    // 22 //
    0,     // 23 //
    18,    // 24 //
    0,     // 25 //
    19,    // 26 //
    0,     // 27 //
    48,    // 28 //
    0,     // 29 //
    50,    // 30 //
    0,     // 31 //
    20,    // 32 //
    0,     // 33 //
    22,    // 34 //
    0,     // 35 //
    23,    // 36 //
    0,     // 37 //
    24,    // 38 //
    0,     // 39 //
    28,    // 40 //
    0,     // 41 //
    33,    // 42 //
    0,     // 43 //
    35,    // 44 //
    0,     // 45 //
    34,    // 46 //
    0,     // 47 //
    38,    // 48 //
    0,     // 49 //
    39,    // 50 //
    0,     // 51 //
    26,    // 52 //
    0,     // 53 //
    40,    // 54 //
    0,     // 55 //
    0,     // 56 //
    29,    // 57 //
    0,     // 58 //
    30,    // 59 //
    0,     // 60 //
    31,    // 61 //
    0,     // 62 //
    32,    // 63 //
    1,     // 64 //
    2,     // 65 //
    3,     // 66 //
    4,     // 67 //
    3,     // 68 //
    6,     // 69 //
    3,     // 70 //
    42,    // 71 //
    3,     // 72 //
    10,    // 73 //
    3,     // 74 //
    31,    // 75 //
    3,     // 76 //
    32,    // 77 //
    4,     // 78 //
    6,     // 79 //
    5,     // 80 //
    6,     // 81 //
    5,     // 82 //
    10,    // 83 //
    5,     // 84 //
    17,    // 85 //
    5,     // 86 //
    31,    // 87 //
    5,     // 88 //
    32,    // 89 //
    6,     // 90 //
    43,    // 91 //
    6,     // 92 //
    31,    // 93 //
    6,     // 94 //
    32,    // 95 //
    7,     // 96 //
    8,     // 97 //
    7,     // 98 //
    41,    // 99 //
    9,     // 100 //
    41,    // 101 //
    9,     // 102 //
    11,    // 103 //
    9,     // 104 //
    45,    // 105 //
    37,    // 106 //
    31,    // 107 //
    37,    // 108 //
    32,    // 109 //
    42,    // 110 //
    43,    // 111 //
    42,    // 112 //
    44,    // 113 //
    46,    // 114 //
    32,    // 115 //
    47,    // 116 //
    32,    // 117 //
    20,    // 118 //
    21,    // 119 //
    18,    // 120 //
    32,    // 121 //
    28,    // 122 //
    32,    // 123 //
    35,    // 124 //
    31,    // 125 //
    35,    // 126 //
    32,    // 127 //
    49,    // 128 //
    40,    // 129 //
    16,    // 130 //
    31,    // 131 //
    16,    // 132 //
    32,    // 133 //
    22,    // 134 //
    31,    // 135 //
    22,    // 136 //
    32,    // 137 //
    23,    // 138 //
    40,    // 139 //
    19,    // 140 //
    31,    // 141 //
    19,    // 142 //
    32,    // 143 //
    52,    // 144 //
    0,     // 145 //
    255,   // 146 //
    0,     // 147 //
    0,     // 148 //
    0,     // 149 //
    0,     // 150 //
    0,     // 151 //
    1,     // 152 //
    1,     // 153 //
    1,     // 154 //
    1,     // 155 //
    1,     // 156 //
    1,     // 157 //
    1,     // 158 //
    1,     // 159 //
    0,     // 160 //
    0,     // 161 //
    0,     // 162 //
    0,     // 163 //
    0,     // 164 //
    1,     // 165 //
    0,     // 166 //
    1,     // 167 //
    0,     // 168 //
    1,     // 169 //
    0,     // 170 //
    1,     // 171 //
    1,     // 172 //
    0,     // 173 //
    1,     // 174 //
    0,     // 175 //
    1,     // 176 //
    0,     // 177 //
    1,     // 178 //
    0,     // 179 //
    1,     // 180 //
    1,     // 181 //
    0,     // 182 //
    0,     // 183 //
    1,     // 184 //
    1,     // 185 //
    0,     // 186 //
    0,     // 187 //
    0,     // 188 //
    0,     // 189 //
    1,     // 190 //
    1,     // 191 //
    0,     // 192 //
    0,     // 193 //
    1,     // 194 //
    1,     // 195 //
    255,   // 196 //
    0,     // 197 //
    0,     // 198 //
    0      // 199 //

};

// Script opcode handler table, 143 entries (opcodes 0x00..0x8E). Sce_scheduler_set/Sce_scheduler copy it
// into the ScratchPad each frame before running any task.
SCE_JMP_FUNC Sce_jmp_tbl[143] =
{
    (SCE_JMP_FUNC)Nop,              // 0 //
    (SCE_JMP_FUNC)Evt_end,          // 1 //
    (SCE_JMP_FUNC)Evt_next,         // 2 //
    (SCE_JMP_FUNC)Evt_chain,        // 3 //
    (SCE_JMP_FUNC)Evt_exec,         // 4 //
    (SCE_JMP_FUNC)Evt_kill,         // 5 //
    (SCE_JMP_FUNC)Ifel_ck,          // 6 //
    (SCE_JMP_FUNC)Else_ck,          // 7 //
    (SCE_JMP_FUNC)Endif,            // 8 //
    (SCE_JMP_FUNC)Sleep,            // 9 //
    (SCE_JMP_FUNC)Sleeping,         // 10 //
    (SCE_JMP_FUNC)Wsleep,           // 11 //
    (SCE_JMP_FUNC)Wsleeping,        // 12 //
    (SCE_JMP_FUNC)For,              // 13 //
    (SCE_JMP_FUNC)Next,             // 14 //
    (SCE_JMP_FUNC)While,            // 15 //
    (SCE_JMP_FUNC)Ewhile,           // 16 //
    (SCE_JMP_FUNC)Do,               // 17 //
    (SCE_JMP_FUNC)Edwhile,          // 18 //
    (SCE_JMP_FUNC)Switch,           // 19 //
    (SCE_JMP_FUNC)Case,             // 20 //
    (SCE_JMP_FUNC)Default,          // 21 //
    (SCE_JMP_FUNC)Eswitch,          // 22 //
    (SCE_JMP_FUNC)Goto,             // 23 //
    (SCE_JMP_FUNC)Gosub,            // 24 //
    (SCE_JMP_FUNC)Return,           // 25 //
    (SCE_JMP_FUNC)Break,            // 26 //
    (SCE_JMP_FUNC)For2,             // 27 //
    (SCE_JMP_FUNC)Break_point,      // 28 //
    (SCE_JMP_FUNC)Work_copy,        // 29 //
    (SCE_JMP_FUNC)Nop,              // 30 //
    (SCE_JMP_FUNC)Nop,              // 31 //
    (SCE_JMP_FUNC)Nop,              // 32 //
    (SCE_JMP_FUNC)Ck,               // 33 //
    (SCE_JMP_FUNC)Set,              // 34 //
    (SCE_JMP_FUNC)Cmp,              // 35 //
    (SCE_JMP_FUNC)Save,             // 36 //
    (SCE_JMP_FUNC)Copy,             // 37 //
    (SCE_JMP_FUNC)Calc,             // 38 //
    (SCE_JMP_FUNC)Calc2,            // 39 //
    (SCE_JMP_FUNC)Sce_rnd,          // 40 //
    (SCE_JMP_FUNC)Cut_chg,          // 41 //
    (SCE_JMP_FUNC)Cut_old,          // 42 //
    (SCE_JMP_FUNC)Message_on,       // 43 //
    (SCE_JMP_FUNC)Aot_set,          // 44 //
    (SCE_JMP_FUNC)Obj_model_set,    // 45 //
    (SCE_JMP_FUNC)Work_set,         // 46 //
    (SCE_JMP_FUNC)Speed_set,        // 47 //
    (SCE_JMP_FUNC)Add_speed,        // 48 //
    (SCE_JMP_FUNC)Add_aspeed,       // 49 //
    (SCE_JMP_FUNC)Pos_set,          // 50 //
    (SCE_JMP_FUNC)Dir_set,          // 51 //
    (SCE_JMP_FUNC)Member_set,       // 52 //
    (SCE_JMP_FUNC)Member_set2,      // 53 //
    (SCE_JMP_FUNC)Se_on,            // 54 //
    (SCE_JMP_FUNC)Sca_id_set,       // 55 //
    (SCE_JMP_FUNC)Flr_set,          // 56 //
    (SCE_JMP_FUNC)Dir_ck,           // 57 //
    (SCE_JMP_FUNC)Sce_espr_on,      // 58 //
    (SCE_JMP_FUNC)Door_aot_set,     // 59 //
    (SCE_JMP_FUNC)Cut_auto,         // 60 //
    (SCE_JMP_FUNC)Member_copy,      // 61 //
    (SCE_JMP_FUNC)Member_cmp,       // 62 //
    (SCE_JMP_FUNC)Plc_motion,       // 63 //
    (SCE_JMP_FUNC)Plc_dest,         // 64 //
    (SCE_JMP_FUNC)Plc_neck,         // 65 //
    (SCE_JMP_FUNC)Plc_ret,          // 66 //
    (SCE_JMP_FUNC)Plc_flg,          // 67 //
    (SCE_JMP_FUNC)Sce_em_set,       // 68 //
    (SCE_JMP_FUNC)Col_chg_set,      // 69 //
    (SCE_JMP_FUNC)Aot_reset,        // 70 //
    (SCE_JMP_FUNC)Aot_on,           // 71 //
    (SCE_JMP_FUNC)Super_set,        // 72 //
    (SCE_JMP_FUNC)Super_reset,      // 73 //
    (SCE_JMP_FUNC)Plc_gun,          // 74 //
    (SCE_JMP_FUNC)Cut_replace,      // 75 //
    (SCE_JMP_FUNC)Sce_espr_kill,    // 76 //
    (SCE_JMP_FUNC)Door_model_set,   // 77 //
    (SCE_JMP_FUNC)Item_aot_set,     // 78 //
    (SCE_JMP_FUNC)Sce_key_ck,       // 79 //
    (SCE_JMP_FUNC)Sce_trg_ck,       // 80 //
    (SCE_JMP_FUNC)Sce_bgm_control,  // 81 //
    (SCE_JMP_FUNC)Sce_espr_control, // 82 //
    (SCE_JMP_FUNC)Sce_fade_set,     // 83 //
    (SCE_JMP_FUNC)Sce_espr3d_on,    // 84 //
    (SCE_JMP_FUNC)Member_calc,      // 85 //
    (SCE_JMP_FUNC)Member_calc2,     // 86 //
    (SCE_JMP_FUNC)Sce_bgmtbl_set,   // 87 //
    (SCE_JMP_FUNC)Plc_rot,          // 88 //
    (SCE_JMP_FUNC)Xa_on,            // 89 //
    (SCE_JMP_FUNC)Weapon_chg,       // 90 //
    (SCE_JMP_FUNC)Plc_cnt,          // 91 //
    (SCE_JMP_FUNC)Sce_shake_on,     // 92 //
    (SCE_JMP_FUNC)Mizu_div_set,     // 93 //
    (SCE_JMP_FUNC)Keep_Item_ck,     // 94 //
    (SCE_JMP_FUNC)Xa_vol,           // 95 //
    (SCE_JMP_FUNC)Kage_set,         // 96 //
    (SCE_JMP_FUNC)Cut_be_set,       // 97 //
    (SCE_JMP_FUNC)Sce_Item_lost,    // 98 //
    (SCE_JMP_FUNC)Plc_gun_eff,      // 99 //
    (SCE_JMP_FUNC)Sce_espr_on2,     // 100 //
    (SCE_JMP_FUNC)Sce_espr_kill2,   // 101 //
    (SCE_JMP_FUNC)Plc_stop,         // 102 //
    (SCE_JMP_FUNC)Aot_set_4p,       // 103 //
    (SCE_JMP_FUNC)Door_aot_set_4p,  // 104 //
    (SCE_JMP_FUNC)Item_aot_set_4p,  // 105 //
    (SCE_JMP_FUNC)Light_pos_set,    // 106 //
    (SCE_JMP_FUNC)Light_kido_set,   // 107 //
    (SCE_JMP_FUNC)Rbj_reset,        // 108 //
    (SCE_JMP_FUNC)Sce_scr_move,     // 109 //
    (SCE_JMP_FUNC)Parts_set,        // 110 //
    (SCE_JMP_FUNC)Movie_on,         // 111 //
    (SCE_JMP_FUNC)Splc_ret,         // 112 //
    (SCE_JMP_FUNC)Splc_sce,         // 113 //
    (SCE_JMP_FUNC)Super_on,         // 114 //
    (SCE_JMP_FUNC)Mirror_set,       // 115 //
    (SCE_JMP_FUNC)Sce_fade_adjust,  // 116 //
    (SCE_JMP_FUNC)Sce_espr3d_on2,   // 117 //
    (SCE_JMP_FUNC)Sce_Item_get,     // 118 //
    (SCE_JMP_FUNC)Sce_line_start,   // 119 //
    (SCE_JMP_FUNC)Sce_line_main,    // 120 //
    (SCE_JMP_FUNC)Sce_line_end,     // 121 //
    (SCE_JMP_FUNC)Sce_parts_bomb,   // 122 //
    (SCE_JMP_FUNC)Sce_parts_down,   // 123 //
    (SCE_JMP_FUNC)Light_color_set,  // 124 //
    (SCE_JMP_FUNC)Light_pos_set2,   // 125 //
    (SCE_JMP_FUNC)Light_kido_set2,  // 126 //
    (SCE_JMP_FUNC)Light_color_set2, // 127 //
    (SCE_JMP_FUNC)Se_vol,           // 128 //
    (SCE_JMP_FUNC)Sce_Item_cmp,     // 129 //
    (SCE_JMP_FUNC)Sce_espr_task,    // 130 //
    (SCE_JMP_FUNC)Plc_heal,         // 131 //
    (SCE_JMP_FUNC)St_map_hint,      // 132 //
    (SCE_JMP_FUNC)Sce_em_pos_ck,    // 133 //
    (SCE_JMP_FUNC)Poison_ck,        // 134 //
    (SCE_JMP_FUNC)Poison_clr,       // 135 //
    (SCE_JMP_FUNC)Sce_Item_lost2,   // 136 //
    (SCE_JMP_FUNC)Evt_next2,        // 137 //
    (SCE_JMP_FUNC)Vib_set0,         // 138 //
    (SCE_JMP_FUNC)Vib_set1,         // 139 //
    (SCE_JMP_FUNC)Vib_fade_set,     // 140 //
    (SCE_JMP_FUNC)Item_aot_set2,    // 141 //
    (SCE_JMP_FUNC)Sce_em_set2       // 142 //
};

// enemy Id -> kind byte lookup table, searched by Em_kind_search
UCHAR Em_kind_tbl[116] =
{
    0x10,   // 0 //
    0x10,   // 1 //
    0x11,   // 2 //
    0x10,   // 3 //
    0x12,   // 4 //
    0x10,   // 5 //
    0x13,   // 6 //
    0x10,   // 7 //
    0x15,   // 8 //
    0x10,   // 9 //
    0x16,   // 10 //
    0x10,   // 11 //
    0x17,   // 12 //
    0x10,   // 13 //
    0x18,   // 14 //
    0x10,   // 15 //
    0x1E,   // 16 //
    0x10,   // 17 //
    0x1F,   // 18 //
    0x10,   // 19 //
    0x20,   // 20 //
    0x20,   // 21 //
    0x21,   // 22 //
    0x21,   // 23 //
    0x22,   // 24 //
    0x22,   // 25 //
    0x23,   // 26 //
    0x23,   // 27 //
    0x25,   // 28 //
    0x25,   // 29 //
    0x26,   // 30 //
    0x26,   // 31 //
    0x27,   // 32 //
    0x27,   // 33 //
    0x28,   // 34 //
    0x28,   // 35 //
    0x29,   // 36 //
    0x29,   // 37 //
    0x2A,   // 38 //
    0x2A,   // 39 //
    0x2B,   // 40 //
    0x2B,   // 41 //
    0x2C,   // 42 //
    0x2C,   // 43 //
    0x2D,   // 44 //
    0x2D,   // 45 //
    0x2E,   // 46 //
    0x2E,   // 47 //
    0x2F,   // 48 //
    0x2F,   // 49 //
    0x30,   // 50 //
    0x30,   // 51 //
    0x31,   // 52 //
    0x31,   // 53 //
    0x33,   // 54 //
    0x33,   // 55 //
    0x34,   // 56 //
    0x34,   // 57 //
    0x36,   // 58 //
    0x36,   // 59 //
    0x37,   // 60 //
    0x37,   // 61 //
    0x39,   // 62 //
    0x39,   // 63 //
    0x3A,   // 64 //
    0x3A,   // 65 //
    0x3B,   // 66 //
    0x3B,   // 67 //
    0x3E,   // 68 //
    0x3E,   // 69 //
    0x3F,   // 70 //
    0x3F,   // 71 //
    0x40,   // 72 //
    0x40,   // 73 //
    0x41,   // 74 //
    0x51,   // 75 //
    0x42,   // 76 //
    0x50,   // 77 //
    0x43,   // 78 //
    0x51,   // 79 //
    0x44,   // 80 //
    0x50,   // 81 //
    0x45,   // 82 //
    0x45,   // 83 //
    0x46,   // 84 //
    0x50,   // 85 //
    0x47,   // 86 //
    0x51,   // 87 //
    0x48,   // 88 //
    0x50,   // 89 //
    0x49,   // 90 //
    0x51,   // 91 //
    0x4A,   // 92 //
    0x10,   // 93 //
    0x4B,   // 94 //
    0x51,   // 95 //
    0x4F,   // 96 //
    0x45,   // 97 //
    0x50,   // 98 //
    0x50,   // 99 //
    0x51,   // 100 //
    0x51,   // 101 //
    0x54,   // 102 //
    0x50,   // 103 //
    0x55,   // 104 //
    0x51,   // 105 //
    0x58,   // 106 //
    0x50,   // 107 //
    0x59,   // 108 //
    0x51,   // 109 //
    0x5A,   // 110 //
    0x50,   // 111 //
    0x5B,   // 112 //
    0x51,   // 113 //
    0xFF,   // 114 //
    0x00    // 115 //

};

// scenario state, sizeof(SCENARIO) 5236; the file bytes are all zero
SCENARIO Sce;

VOID Sce_test_init(VOID)
{
    ULONG i;            // task level counting down from 13 to 0
    SCE_TASK* pTask;    // task slot being reset

    i = 14;
    pTask = Sce.Sce_task;
    do
    {
        i--;
        pTask->Task_level = (UCHAR)i;
        pTask->Status = 0;
        pTask->Sub_ctr = 0;
        pTask->Ifel_ctr[0] = -1;
        // signed store, -1 loaded once for both counters
        pTask->Loop_ctr[0] = -1;
        pTask++;
    } while (i != 0);
    Sce.Random_base = 0x138201C3;
}

VOID Sce_rnd_item_set(VOID)
{
    ULONG Cnt;  // unsigned count: the pre-decrement copy is tested against zero
    ULONG Bit;  // bit position being decided, 0..7
    ULONG Hit;  // number of bits set so far
    ULONG Mask; // item-flag byte under construction, exactly four bits set

    Cnt = VSync(-1) % 512;
    while (Cnt-- != 0)
    {
        Rnd();
    }

    Mask = 0;
    Hit = 0;
    Bit = 0;
    do  // Bit < 8 is tested at the loop bottom
    {
        if ((Rnd() & 1) != 0)
        {
            Hit++;
            Mask |= 1 << Bit;
            if (Hit == 4)
            {
                break;
            }
        }
        Bit++;
        if (Bit - Hit >= 4)
        {
            // four misses: the remaining bits must all be set
            Mask |= 0xF0 << Hit;
            break;
        }
    } while (Bit < 8);
    *(UCHAR*)&G.SaveData.Item_flg[7] = (UCHAR)Mask;
    *(UCHAR*)&G.SaveData.ExData0[7] = (UCHAR)~Mask;
}

ULONG Em_kind_search(ULONG Id)
{
    UCHAR* p;  // current (Id, kind) pair in Em_kind_tbl

    p = Em_kind_tbl;
    do
    {
        if ((ULONG)p[0] == Id)
        {
            return (ULONG)p[1];
        }
        p += 2;
    } while (p[0] == 0xFF);
    return 0x80;
}

VOID Sce_se_set(VOID)
{
    UCHAR* A0;          // current pair in em_se_tbl
    ULONG i;            // index of the pair A0 points at
    ULONG D0;           // first sound id requested (Se_tmp0)
    ULONG Flg;          // 1 when the match was on the second member of the pair
    ENEMY_WORK* pEm;    // enemy being flagged
    ENEMY_WORK** ppEm;  // walks the enemy pointer table

    if (Sce.Se_tmp0 != 0 || Sce.Se_tmp1 != 0)
    {
        Flg = 0;
        A0 = em_se_tbl;
        D0 = Sce.Se_tmp0;
        i = 0;
        while (A0[0] != 0xFF)
        {
            if (A0[0] == D0 && (Sce.Se_tmp1 == 0 || Sce.Se_tmp1 == A0[1]))
            {
                goto step1;
            }
            if (A0[1] == D0 && (Sce.Se_tmp1 == 0 || Sce.Se_tmp1 == A0[0]))
            {
                goto step0;
            }
            A0 += 2;
            i++;
        }
    }
    G.Em_se_set_no = 0xFF;
    return;

step0:  // matched the second member of the pair
    Flg = 1;
step1:  // i = table index of the pair
    G.Em_se_set_no = i;
    for (ppEm = G.pEnemy + 1; ppEm != G.ppEnemy_end; ppEm++)
    {
        pEm = *ppEm;
        if ((pEm->Be_flg & 1) == 0)
        {
            continue;
        }
        if ((INT)(SCHAR)pEm->Se_type == (INT)Sce.Se_tmp0)
        {
            if (Flg == 1)
            {
                pEm->Be_flg |= 0x2000;
            }
        }
        else if ((INT)(SCHAR)pEm->Se_type == (INT)Sce.Se_tmp1 && !Flg)
        {
            pEm->Be_flg |= 0x2000;
        }
    }
}

VOID Sce_rnd_set(VOID)
{
    ULONG D0;  // new random value stored to Sce_random
    ULONG D1;  // Random_base doubled, used to fold its high half back into the low half

    if (G.System_flg & SYS_EX_BATTLE)
    {
        // the call goes through a ULONG-returning type with no truncation to a byte;
        // Rnd itself already returns 0..255.
        D0 = Rnd_u32();
    }
    else
    {
        D1 = Sce.Random_base << 1;
        D0 = ((Sce.Random_base + (D1 >> 16)) & 0xFFFF) + (D1 & 0xFFFF0000);
        Sce.Random_base = D0;
    }
    G.SaveData.Sce_random = (SHORT)D0;
}

VOID Sce_model_init(VOID)
{
    ULONG S0;               // loop counter (object model slots, then room models)
    UCHAR tpage;            // texture page current when the model is set up
    UCHAR clut;             // CLUT current when the model is set up
    ULONG* pTim;            // TIM the model uses
    OBJ_MODEL_WORK* pOm;    // object model being initialised
    MODEL_LINK_INFO* pMi;   // room's link info for that model
    tagGLOBAL* pG;          // local alias for global game state G

    pG = &G;
    pG->pOld_tim = NULL;
    pG->pOld_tmd = NULL;
    pOm = pG->Ob_model;
    for (S0 = 32; S0 != 0; S0--)
    {
        pOm->Be_flg = 0;
        pOm->Free0 = 0;
        pOm++;
    }

    S0 = (ULONG)pG->pRoom->nOmodel;
    pMi = pG->pRoom->pOmodel;
    pOm = pG->Ob_model;
    for (; S0 != 0; S0--)
    {
        tpage = pG->Ctpage;
        pTim = (ULONG*)pMi->Tim_adr;
        clut = pG->Cclut;
        pOm->Tpage = tpage;
        pOm->Clut = clut;
        if (pG->pOld_tim != pTim)
        {
            pG->pOld_tim = pTim;
            if (pTim != (ULONG*)pG->pRoom)
            {
                Mapping_tim(pTim);
            }
            else
            {
                pOm->Be_flg = 0x80000000;
            }
        }
        else
        {
            // same TIM as the previous model: share its tpage/clut
            pOm->Tpage = pOm[-1].Tpage;
            pOm->Clut = pOm[-1].Clut;
        }
        pOm++;
        pMi++;
    }
}

VOID Sce_work_clr(VOID)
{
    G.SaveData.F_atari = -1;
    G.SaveData.U_atari = -1;
    G.SaveData.Use_id = -1;
    G.SaveData.Get_id = -1;
    G.SaveData.Room_flg[1] = 0;
    G.Use_flg[0] = 0;
    G.Use_flg[1] = 0;
    G.Use_flg[2] = 0;
    G.Use_flg[3] = 0;
    Sce.Mizu_div_ctr = 0;
}

VOID Sce_work_clr_at(VOID)
{
    ENEMY_WORK* pEw;        // enemy being cleared
    ENEMY_WORK** ppEm;      // walks the enemy pointer table
    OBJ_MODEL_WORK* pOm;    // object model being cleared
    OBJ_MODEL_WORK* pOm2;   // end of the room's object models

    *(USHORT*)&G.Player.At_obj_no = 0xFFFF;  // At_obj_no 255, At_sce_no 255 (one halfword store)
    for (ppEm = G.pEnemy + 2; ppEm != G.ppEnemy_end; ppEm++)
    {
        pEw = *ppEm;
        if ((pEw->Be_flg & 1) != 0)
        {
            *(USHORT*)&pEw->At_obj_no = 0xFFFF;  // At_obj_no 255, At_sce_no 255 (one halfword store)
        }
    }
    pOm = G.Ob_model;
    pOm2 = pOm + G.pRoom->nOmodel;
    for (; pOm < pOm2; pOm++)
    {
        if ((pOm->Be_flg & OM_ENABLED) != 0)
        {
            *(USHORT*)&pOm->At_obj_no = 0xFFFF;  // At_obj_no 255, At_sce_no 255 (one halfword store)
        }
    }
}

VOID Sce_work_clr_set(VOID)
{
    ULONG i;                // task index, then word count
    ULONG* A0;              // walks the Pri_be_flg words being filled
    SCE_TASK* pTask;        // task slot being reset
    tagGLOBAL* pG = &G;     // local alias for global game state G

    pTask = Sce.Sce_task;
    for (i = 0; i < 10; i++)
    {
        pTask->Task_level = (UCHAR)i;
        pTask->Status = 0;
        pTask->Sub_ctr = 0;
        pTask->Ifel_ctr[0] = -1;
        // signed store, -1 loaded once for both counters
        pTask->Loop_ctr[0] = -1;
        pTask++;
    }

    Sce_aot_init();
    pG->SaveData.Room_flg[0] = 0;
    Sce.Mizu_div_max = 0;
    Sce.Mizu_div_ctr = 0;
    Sce.Rbj_reset_flg = 0;
    pG->SaveData.Def_em_set = -1;
    pG->SaveData.Def_aot_set = -1;
    pG->Room_enemy_flg = 0;
    pG->Room_player_flg = 0;
    Cc_work.Ctex_old = 0xFF;
    Sce.C_id = 0xFF;
    Sce.C_model_type = 0xFF;
    Sce.C_kind = 0xFF;
    Sce.Se_vol = 0xFF;
    Cc_work.Ccol_no = 0;
    Sce.Se_tmp0 = 0;
    Sce.Se_tmp1 = 0;
    Cd.Vol = 0x78;
    G.Status_flg &= ~STAT_ROOM_ENTRY_B;
    G.Status_flg &= ~STAT_ROOM_ENTRY_A;
    Sce.pC_em = G.pEnemy[2];

    A0 = &G.SaveData.Pri_be_flg[0][0];
    for (i = 0x40; i != 0; i--)
    {
        *A0++ = 0xFFFFFFFF;
    }
    if ((G.Player.Be_flg & 0x400) != 0)
    {
        G.Player.Be_flg &= ~0x400;
    }
    G.Player.Type &= 0xFFF;
}

VOID Sce_aot_init(VOID)
{
    ULONG i;            // slots left to clear
    SCE_AOT** pAot;     // walks the AOT pointer table

    pAot = G.Sce_aot;
    for (i = 32; i != 0; i--)
    {
        *pAot++ = NULL;
    }
    G.nSce_aot = 0;
}

VOID Event_init(SCE_TASK* pSce, ULONG Evt_no)
{
    UCHAR* pScd;  // base of the current script data
    ULONG D0;     // offset of the event's script from pScd

    pScd = Sce.pCScd;
    D0 = ((USHORT*)pScd)[Evt_no];
    pSce->Status = 1;
    pSce->Routine0 = 0;
    pSce->pS_SP = pSce->Stack[(SCHAR)pSce->Sub_ctr];
    /* Loop_ctr is CHAR (unsigned in this build); the stored value loads as -1 (0xFFFF),
       where an unsigned char gives 0xFF. The signed char store and the byte written
       (0xFF) are the same either way. */
    pSce->Ifel_ctr[0] = -1;
    pSce->Loop_ctr[0] = -1;
    pSce->Data = pScd + D0;
}

VOID Event_exec(ULONG Task_level, ULONG Evt_no)
{
    register ULONG* pSpd;       // walks the speed words of the task being cleared
    register ULONG i;           // words left to clear
    register SCENARIO* pSce;    // local alias for global scenario state Sce
    register SCE_TASK* pTask;   // task slot chosen for the event

    pSce = &Sce;

    if (Sce.Type == 0)
    {
        if (Task_level >= 10)
        {
            // first free room-script task 2..9; the last one is reused when all are busy
            Task_level = 2;
            pTask = &pSce->Sce_task[Task_level];

            while (pTask->Status && Task_level != 9)
            {
                Task_level++;
                pTask++;

                if (Task_level >= 10) return;
            }
        }
    }
    else
    {
        if (Task_level >= 14)
        {
            Task_level = 10;
            pTask = &pSce->Sce_task[Task_level];

            for (; pTask->Status && Task_level != 13; pTask++)
            {
                Task_level++;

                if (Task_level >= 14) return;
            }
        }
    }

    pTask = &pSce->Sce_task[Task_level];
    pTask->Sub_ctr = 0;
    // clear Spd_x .. Adspd_z (6 words)
    pSpd = (ULONG*)&pTask->Spd_x;
    i = 6;
    do
    {
        *pSpd++ = 0;
    } while (--i);

    Event_init(pTask, Evt_no);
}

VOID Sce_col_chg_init(VOID)
{
    /* the frame holds one 8-byte local slot above the 16-byte argument area, never read;
       one INT rounds up to that 8-byte slot. */
    volatile INT Rsv[1];  // unused; reserves this stack slot
    ULONG D0;             // number of colour-change entries (Ccol_no)
    ULONG i;              // entry being initialised
    CC_WORK* pCcp;        // entry being tested, stepped one Cc_parts record per entry

    /* the counter is cleared whenever Ccol_no is 0, and i < D0 is tested only at the
       bottom of the loop, so the loop is a do-while under a single guard. */
    D0 = (ULONG)Cc_work.Ccol_no;
    i = 0;
    if (D0 != 0)
    {
        pCcp = &Cc_work;
        do
        {
            if ((pCcp->Cc_parts[0].Cc_ctr & 0x80) != 0)
            {
                Col_chg_init(i, pCcp->Cc_parts);
            }
            else if ((pCcp->Cc_parts[0].Cc_ctr & 0x40) != 0)
            {
                Tex_chg_init(i, pCcp->Cc_parts);
            }
            i++;
            pCcp = (CC_WORK*)&pCcp->Cc_parts[1];
        } while (i < D0);
    }
}

VOID Sce_mirror_init(VOID)
{
    ENEMY_WORK* pEm;    // the player work area, viewed as an enemy work
    PARTS_W* pParts;    // the player's part array

    pEm = (ENEMY_WORK*)&G.Player;
    if ((G.Status_flg & STAT_MIRROR_MATRIX) != 0)
    {
        Weapon_cls(pEm);
        pParts = G.Player.pSin_parts_ptr;
        pParts[11].pTmd = (ULONG*)gpPl_tmd_ptr;
        pParts[11].pTmd2 = (ULONG*)gpPl_tmd2_ptr;
        pParts[11].pPacket = (ULONG*)gpPl_pac_ptr;
        pParts[11].pPacket2 = (ULONG*)gpPl_pac2_ptr;
        G.pFree_work = (UCHAR*)Mirror_model_cp(pEm, (ULONG)G.pFree_work);
        Pl_weapon_ch(pEm);
        G.pFree_work = (UCHAR*)Init_mirror_weapon(pEm, (ULONG)G.pFree_work);
        Mirror_weapon_cp(pEm);
    }
}

VOID Sce_kirakira_set(VOID)
{
    ULONG Cnt;              // number of object models in the room
    ULONG i;                // object model index
    ULONG D0;               // Free0 copy, then the sparkle size 1..3
    SVECTOR Svec;           // sparkle offset passed to Esp_call
    OBJ_MODEL_WORK* pOm;    // object model being tested

    Cnt = G.pRoom->nOmodel;
    for (i = 0; i < Cnt;)
    {
        pOm = &G.Ob_model[i++];
        if ((pOm->Be_flg & OM_ENABLED) == 0)
        {
            continue;
        }
        D0 = pOm->Free0;
        // the field itself is tested, not the copy in D0
        if ((pOm->Free0 & ITEM_ACTION_80) == 0)
        {
            continue;
        }
        D0 = (D0 & 0x60) >> 5;
        Svec.vx = 0;
        Svec.vy = -90;
        Svec.vz = 0;
        if (D0 == 0)
        {
            D0 = 1;
        }
        Esp_call(((D0 * 8 + 7) << 16) | 0x5002800, 0, (MATRIX*)pOm->M, &Svec);
    }
}

VOID Sce_fade_chk(VOID)
{
    if ((G.Status_flg & STAT_ROOM_FADE) != 0)
    {
        Fade_set(0x102, -0x8000, 2, 7);
        Fade_adjust(2, 0x800, 0, NULL);
    }
}

INT Stage_room_to_mapno(INT Stage_no, INT Room_no)
{
    INT Base;  // map number of the stage's first room

    switch (Stage_no)
    {
    case 0:
        Base = 0;
        break;
    case 1:
        Base = 0x1E;
        break;
    case 2:
        Base = 0x3A;
        break;
    case 3:
        Base = 0x48;
        break;
    case 4:
        Base = 0x59;
        break;
    case 5:
        Base = 0x63;
        break;
    case 6:
        Base = 0x7B;
        break;
    }
    return Base + Room_no;
}

VOID Sce_scheduler_set(VOID)
{
    ULONG D0;  // map number of the current room

    if ((G.System_flg & SYS_EX_BATTLE) != 0)
    {
        D0 = Stage_room_to_mapno((INT)G.SaveData.Stage_no, (INT)G.SaveData.Room_no);
        if (Flg_ck(G.SaveData.Map_flg, D0) == 0)
        {
            Flg_on(G.SaveData.Common_flg, 0xFF);
        }
        else
        {
            Flg_off(G.SaveData.Common_flg, 0xFF);
        }
    }
    memcpy16((ULONG*)ScratchPad, (ULONG*)Sce_jmp_tbl, 0x400);
    Sce_rnd_set();
    Sce_work_clr();
    Sce_work_clr_set();
    Sce.Type = 0;
    Sce.pCScd = (UCHAR*)G.pRoom->pScdx;
    Event_exec(0, 0);
    Sce.pCScd = (UCHAR*)G.pRoom->pScd;
    Event_exec(1, 0);
    Sce_scheduler_main();
    Sce_se_set();
    Sce_col_chg_init();
    Sce_mirror_init();
    Sce_kirakira_set();
}

VOID Sce_scheduler(VOID)
{
    Sce_fade_chk();
    if ((G.Stop_flg & 0x2000000) == 0)
    {
        memcpy16((ULONG*)ScratchPad, (ULONG*)Sce_jmp_tbl, 0x400);
        Sce_rnd_set();
        Sce.Type = 0;
        Sce.pCScd = (UCHAR*)G.pRoom->pScd;
        Event_exec(0, 1);
        Sce_scheduler_main();
    }
}

VOID Sce_scheduler_main(VOID)
{
    ULONG D0;           // opcode handler result: 1 = run next opcode, 2 = yield
    ULONG Level;        // task level being run
    SCE_TASK* pSce;     // task slot being run

    for (Level = 0; Level < 10; Level++)
    {
        pSce = &Sce.Sce_task[Level];
        if (pSce->Status == 0)
        {
            continue;
        }
        while (1)
        {
            D0 = ((SCE_JMP_FUNC*)ScratchPad)[*pSce->Data](pSce);
            if (D0 == 1)
            {
                continue;
            }
            if (D0 == 2)
            {
                break;
            }
            if ((SCHAR)pSce->Ifel_ctr[(SCHAR)pSce->Sub_ctr] < 0)
            {
                break;
            }
            pSce->pS_SP--;
            pSce->Data = (UCHAR*)*pSce->pS_SP;
            pSce->Ifel_ctr[(SCHAR)pSce->Sub_ctr]--;
        }
    }
    Sce_work_clr();
    Sce_work_clr_at();
}
