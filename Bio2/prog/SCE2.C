/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\SCE2.C
 */
#include "DEF\TYPES.H"
#include <ASM.H>
#include <LIBCD.H>
#include <LIBGPU.H>
#include <LIBGS.H>
#include <LIBGTE.H>
#include <LIBSND.H>
#include "OM.H"
#include "CONFIG.H"
#include "ROOM.H"
#include "ESP.H"        // Esp_call*, Esp_kill*, Esp_ctrl, Esp[]
#include "SCE0.H"       // Em_kind_search, Stage_room_to_mapno
#include "MIZU_SYS.H"   // Div_prim_coord
#include "SCE2.H"
#include "CD.H"
#include "DIEDEMO.H"
#include "DOOR.H"
#include "EM_SET.H"
#include "EM_SUB.H"
#include "ESP_R.H"
#include "DEF\RND.H"
#include "JOINT.H"
#include "LINE_SCR.H"
#include "MAIN.H"
#include "MD_SUB.H"
#include "MOVIE.H"
#include "PAD.H"
#include "PL_WEP.H"
#include "SABUN.H"
#include "SCA.H"
#include "SCE1.H"
/*
    Se_on calls Snd_se_stad through an unprototyped int declaration, not
    SND.H's VOID prototype; the int return changes how the code around the
    call is scheduled, so the matching build needs it (see SND.H).
 */
#define SCE2_TU_SND_SE_STAD_IMPLICIT_INT
#include "SND.H"
#include "SPL.H"
#include "STATUS.H"
#include "SUB.H"
#include "GAME.H"
#include "PLAYER.H"
#include "SPL_SCE.H"
#include "DEF\FILECODE.H"
#include "DEF\FLAG.H"
#include "DEF\SCENARIO.H"
#include "SPL_TBL.H"

// globals owned by SCE2.C

// checksums (Cd.Fsum) of the item TIM blocks in ITPS_ITP, indexed by item Id; read by Sce_Item_get, ST_SUB00.C and ST_SUB02.C
UCHAR Itp_check_sum[100] =
{
    0x2B, // 0 //
    0x0F, // 1 //
    0x94, // 2 //
    0xB6, // 3 //
    0xC9, // 4 //
    0x96, // 5 //
    0xEF, // 6 //
    0xED, // 7 //
    0x52, // 8 //
    0x31, // 9 //
    0x31, // 10 //
    0x31, // 11 //
    0xE0, // 12 //
    0xB2, // 13 //
    0x0A, // 14 //
    0x89, // 15 //
    0xF1, // 16 //
    0xAF, // 17 //
    0x3B, // 18 //
    0xDB, // 19 //
    0x56, // 20 //
    0x0C, // 21 //
    0xDE, // 22 //
    0x82, // 23 //
    0x71, // 24 //
    0x12, // 25 //
    0xA6, // 26 //
    0x0E, // 27 //
    0xAF, // 28 //
    0x8E, // 29 //
    0xBE, // 30 //
    0x1E, // 31 //
    0x69, // 32 //
    0x74, // 33 //
    0x5A, // 34 //
    0x62, // 35 //
    0xF7, // 36 //
    0x6B, // 37 //
    0x3B, // 38 //
    0x4B, // 39 //
    0xCA, // 40 //
    0xF0, // 41 //
    0x9B, // 42 //
    0x8F, // 43 //
    0x3F, // 44 //
    0xC9, // 45 //
    0x25, // 46 //
    0x25, // 47 //
    0x58, // 48 //
    0x28, // 49 //
    0x94, // 50 //
    0x03, // 51 //
    0x9D, // 52 //
    0x5E, // 53 //
    0x97, // 54 //
    0x3F, // 55 //
    0xCA, // 56 //
    0xBB, // 57 //
    0x21, // 58 //
    0x7C, // 59 //
    0x8D, // 60 //
    0xED, // 61 //
    0x68, // 62 //
    0xB7, // 63 //
    0x4B, // 64 //
    0x9D, // 65 //
    0x0F, // 66 //
    0xBF, // 67 //
    0x2B, // 68 //
    0x2B, // 69 //
    0x2B, // 70 //
    0xD1, // 71 //
    0x22, // 72 //
    0x36, // 73 //
    0x5B, // 74 //
    0xCE, // 75 //
    0xFA, // 76 //
    0xFA, // 77 //
    0x29, // 78 //
    0x68, // 79 //
    0x2B, // 80 //
    0xB6, // 81 //
    0x52, // 82 //
    0x28, // 83 //
    0x82, // 84 //
    0x79, // 85 //
    0x94, // 86 //
    0xA1, // 87 //
    0xF2, // 88 //
    0x3B, // 89 //
    0xFD, // 90 //
    0xE9, // 91 //
    0xF2, // 92 //
    0x92, // 93 //
    0x98, // 94 //
    0xD3, // 95 //
    0x9B, // 96 //
    0x78, // 97 //
    0x7C, // 98 //
    0x0F, // 99 //
};
SCE_EM_SET_WORK* pSce_em;    // enemy-spawn record currently being applied

/*
    script record layouts. pSce->Data points at the record, whose first byte is
    the opcode. The handlers read some bytes and halfwords by raw offset rather
    than through these fields, and some structs are not referenced at all.
    Where a field is read as unsigned in one handler and signed in another, the
    field keeps the type the handler uses so the generated code does not change.
 */

// Se_on's script record (not referenced: Se_on reads the raw offsets)
typedef struct
{
    UCHAR Dummy[2];    // [0] opcode, [1] SE bank
    SHORT D0;           // low byte SE number, high byte 3D flag
    SHORT D1;           // low byte work kind, high byte work number
    SHORT vx;           // position offset x
    SHORT vy;           // position offset y
    SHORT vz;           // position offset z
} SCE_SE_ON_REC;

// Sca_id_set's script record
typedef struct
{
    UCHAR Dummy[2];    // [0] opcode, [1] SCA entry number
    USHORT Id;          // bits 7..15 replace those of the target SCA_DATA.Id
} SCE_SCA_ID_REC;

// Sce_espr_on's script record
typedef struct
{
    UCHAR Dummy[2];    // [0] opcode, [1] not read
    USHORT D0;          // low byte effect id, high byte effect type
    UCHAR Dummy1[2];   // Get_matrix work kind and number
    USHORT Bit;         // low half of the Esp_call bit word (the sprite's Mag)
    SHORT vx;           // position x
    SHORT vy;           // position y
    SHORT vz;           // position z
    SHORT dir_y;        // Y direction, signed
} SCE_ESPR_REC;

// Sce_espr_on2's script record (as SCE_ESPR_REC but byte 1 is read and dir_y is unsigned)
typedef struct
{
    UCHAR Dummy[2];    // [0] opcode, [1] the sprite's Id2
    USHORT D0;          // low byte effect id, high byte effect type
    UCHAR Dummy1[2];   // Get_matrix work kind and number
    USHORT Bit;         // low half of the Esp_call2 bit word (the sprite's Mag)
    SHORT vx;           // position x
    SHORT vy;           // position y
    SHORT vz;           // position z
    USHORT dir_y;       // Y direction, unsigned
} SCE_ESPR2_REC;

// Sce_espr3d_on's script record (SCE_ESPR_REC with a second vector ahead of dir_y)
typedef struct
{
    UCHAR Dummy[2];    // [0] opcode, [1] not read
    USHORT D0;          // low byte effect id, high byte effect type
    UCHAR Dummy1[2];   // Get_matrix work kind and number
    USHORT Bit;         // low half of the Esp_call3D bit word (the sprite's Mag)
    SHORT vx;           // position x
    SHORT vy;           // position y
    SHORT vz;           // position z
    SHORT Svec2[3];     // second vector, stored by Esp_call3D into the sprite's Cdir_x/y/z
    SHORT dir_y;        // Y direction, signed
} SCE_ESPR3D_REC;

// Sce_espr3d_on2's script record (as SCE_ESPR3D_REC but byte 1 is read and dir_y is unsigned)
typedef struct
{
    UCHAR Dummy[2];    // [0] opcode, [1] the sprite's Id2
    USHORT D0;          // low byte effect id, high byte effect type
    UCHAR Dummy1[2];   // Get_matrix work kind and number
    USHORT Bit;         // low half of the Esp_call3D2 bit word (the sprite's Mag)
    SHORT vx;           // position x
    SHORT vy;           // position y
    SHORT vz;           // position z
    SHORT Svec2[3];     // second vector, stored into the sprite's Cdir_x/y/z
    USHORT dir_y;       // Y direction, unsigned
} SCE_ESPR3D2_REC;

// Plc_dest's script record (Dest_x/Dest_z are kept signed)
typedef struct
{
    UCHAR Dummy[4];    // [0] opcode, [1] not read, [2] Routine_1 value, [3] Set_flg_no
    SHORT Dest_x;       // destination x
    SHORT Dest_z;       // destination z
} SCE_PLC_DEST_REC;

// Plc_neck's script record
typedef struct
{
    UCHAR Dummy[2];    // [0] opcode, [1] neck mode (PLC_NECK_*)
    SHORT Px;           // neck target x (or work type, for PLC_NECK_TRACE)
    SHORT Py;           // neck target y (or enemy number, for PLC_NECK_TRACE)
    SHORT Pz;           // neck target z
    USHORT Attr;        // part-8 attribute halfword
} SCE_PLC_NECK_REC;

// four routine bytes in word order, low byte first; not referenced
typedef struct
{
    UCHAR Routine_0;    // byte 0 (low)
    UCHAR Routine_1;    // byte 1
    UCHAR Routine_2;    // byte 2
    UCHAR Routine_3;    // byte 3 (high)
} SCE_ROUT_BYTES;

// Plc_flg's script record
typedef struct
{
    UCHAR Dummy[2];    // [0] opcode, [1] operation (PLC_FLG_*)
    USHORT Val;         // value to set/OR/XOR into Sce_flg
} SCE_PLC_FLG_REC;

// Plc_rot's script record (Val is kept signed)
typedef struct
{
    UCHAR Dummy[2];    // [0] opcode, [1] target (PLC_ROT_*)
    SHORT Val;          // value to store into Sce_free0 or Sce_free1
} SCE_PLC_ROT_REC;

/*
    layout of the 0x3000-byte ITPS_ITP block that Sce_Item_get loads at
    G.pFree_work. Set_item hands the Item_img address to Pix_trans, which
    uploads a rectangle 20 halfwords wide by 30 lines and, for items that take
    two slots, a second one 1200 bytes further in. Only Item_img is used here.
 */
typedef struct
{
    UCHAR Head[0x21A0];                   // not accessed through this struct
    USHORT Item_img[2][30][20];           // two icon images of 20 x 30 halfwords
    UCHAR Tail[0x3000 - 0x21A0 - sizeof(USHORT) * 2 * 30 * 20];    // not accessed through this struct
} SCE_ITP_BUF;

// Sce_key_ck and Sce_trg_ck's script record
typedef struct
{
    UCHAR Dummy[2];    // [0] opcode, [1] result when a masked key is set
    USHORT Mask;        // pad key mask to test
} SCE_KEY_REC;

// Sce_fade_set's script record
typedef struct
{
    UCHAR Dummy[4];    // [0] opcode, [1] fade channel, [2] Fade_set high byte (Hrate), [3] colour mask
    SHORT Add;          // brightness step per frame, sign-extended
} SCE_FADE_REC;

// Sce_fade_adjust's script record
typedef struct
{
    UCHAR Dummy[2];    // [0] opcode, [1] fade channel
    SHORT Kido;         // fade brightness
} SCE_FADE_ADJ_REC;

// Xa_on's script record
typedef struct
{
    UCHAR Dummy[2];    // [0] opcode, [1] Xa_play mode
    USHORT no;          // XA segment number
} SCE_XA_REC;

// Sce_line_start's script record
typedef struct
{
    UCHAR Dummy[2];    // [0] opcode, [1] line_mode_set ordering table number
    USHORT Prio;        // line_mode_set ordering table slot
} SCE_LINE_START_REC;

// Sce_line_main's script record
typedef struct
{
    UCHAR Dummy[2];    // [0] opcode, [1] screen line number
    SHORT Slide_ofs;    // line_trans slide offset
    SHORT Copy_ofs;     // line_trans copy offset
} SCE_LINE_MAIN_REC;

// Light_pos_set and Light_pos_set2's script record (Val is kept signed)
typedef struct
{
    UCHAR Dummy[4];    // [0] opcode, [1] camera cut (Light_pos_set2 only), [2] light number, [3] axis
    USHORT Val;         // new axis position
} SCE_LIGHT_POS_REC;

// Sce_bgmtbl_set's script record (not referenced: Sce_bgmtbl_set reads the raw offsets)
typedef struct
{
    UCHAR Unk_00[2];    // [0] opcode, [1] not read
    USHORT Unk_02;       // bits 16..31 of the Snd_bgm_tbl_set code: stage + 1 (high byte), room (low byte)
    USHORT Unk_04;       // ORed unshifted into code bits 0..15
    USHORT Unk_06;       // ORed unshifted into code bits 0..15
} SCE_BGMTBL_REC;

// Kage_set's script record (only its size is used; Kage_set reads the raw offsets)
typedef struct
{
    UCHAR Unk_00;    // opcode
    UCHAR Unk_01;    // work kind (WORK_TYPE_*)
    UCHAR Unk_02;    // signed enemy number, used for WORK_TYPE_ENEMY
    UCHAR Unk_03;    // Kage_work_color_set colour byte 0
    UCHAR Unk_04;    // Kage_work_color_set colour byte 1
    UCHAR Unk_05;    // Kage_work_color_set colour byte 2
    USHORT Unk_06;    // shadow Half_x
    USHORT Unk_08;    // shadow Half_z
    USHORT Unk_0a;    // shadow Off_x
    USHORT Unk_0c;    // shadow Off_z
} SCE_KAGE_REC;

// Sce_parts_bomb's script record; the fields are named by the part member each one sets
typedef struct
{
    UCHAR Unk_00;    // opcode
    UCHAR Unk_01;    // not read
    UCHAR Unk_02;    // body-part index
    UCHAR Unk_03;    // colour byte 0
    UCHAR Unk_04;    // colour byte 1
    UCHAR Unk_05;    // colour byte 2
    SHORT Unk_06;     // part Free[0]
    SHORT Unk_08;     // part Free[2]
    SHORT Unk_0a;     // part Free[6]
    SHORT Unk_0c;     // part Free[1]
    SHORT Unk_0e;     // part Free[3]
} SCE_PARTS_BOMB_REC;

// Light_kido_set's script record
typedef struct
{
    UCHAR Dummy[2];    // [0] opcode, [1] light number
    USHORT Val;         // new light intensity
} SCE_LIGHT_KIDO_REC;

// Light_kido_set2's script record
typedef struct
{
    UCHAR Dummy[4];    // [0] opcode, [1] not read, [2] camera cut, [3] light number
    USHORT Val;         // new light intensity
} SCE_LIGHT_KIDO2_REC;

// Sce_scr_move's script record (Scrl_y is kept signed)
typedef struct
{
    UCHAR Dummy[2];    // [0] opcode, [1] not read
    SHORT Scrl_y;       // new vertical scroll offset
} SCE_SCR_MOVE_REC;

// Mirror_set's script record (fields are kept signed)
typedef struct
{
    UCHAR Dummy[2];    // [0] opcode, [1] G.Mirror_flg (mirror plane axis)
    SHORT Mirror_pos;   // mirror plane position
    SHORT Mirror_min;   // mirror lower bound along its other horizontal axis
    SHORT Mirror_max;   // mirror upper bound along its other horizontal axis
} SCE_MIRROR_REC;

// Sce_parts_down's script record; each field is named by the part member it sets, and the +8 field is stored as a byte
typedef struct
{
    UCHAR Dummy[2];    // [0] opcode, [1] body-part index
    SHORT Old_x;        // part Old_x
    SHORT Old_z;        // part Old_z
    SHORT Old_y;        // part Old_y
    SHORT Timer1;       // stored into Timer1 as a byte
    SHORT Old_x2;       // part Old_x2
    SHORT Old_y2;       // part Old_y2
    SHORT Old_z2;       // part Old_z2
} SCE_PARTS_DOWN_REC;

// Sce_em_pos_ck's script record
typedef struct
{
    UCHAR Dummy[4];    // [0] opcode, [1] and [2] G.pEnemy indices, [3] Sca_ck_line Flg
    USHORT Att;         // line-check attribute
} SCE_EM_POS_REC;

// Vib_set0 and Vib_set1's script record
typedef struct
{
    UCHAR Dummy[2];    // [0] opcode, [1] power (Vib_set1 only)
    USHORT Time;         // rumble duration
    USHORT Attr;         // start delay
} SCE_VIB_REC;

// Vib_fade_set's script record
typedef struct
{
    UCHAR Dummy[4];    // [0] opcode, [1] not read, [2] start power, [3] end power
    USHORT Time;         // ramp duration
    USHORT Attr;         // start delay
} SCE_VIB_FADE_REC;

ULONG Se_on(SCE_TASK* pSce)
{
    register UCHAR* pData;    // script record being decoded (pSce->Data)
    register ULONG D0;    // pData[1]: SE bank
    register ULONG D1;    // halfword at +2: low byte SE number, high byte 3D flag
    register ULONG D2;    // halfword at +4: low byte work kind, high byte work number
    register ULONG Pos_x;    // world X of the referenced work (0 for WORK_TYPE_POSITION), added to the record's x offset
    register ULONG Pos_y;    // world Y of the referenced work (0 for WORK_TYPE_POSITION), added to the record's y offset
    register ULONG Pos_z;    // world Z of the referenced work (0 for WORK_TYPE_POSITION), added to the record's z offset
    register ENEMY_WORK* pW;    // work whose position is the offset origin
    VECTOR Vec;    // final sound position: record offset plus origin

    pData = pSce->Data;
    D0 = pData[1];
    D1 = *(SHORT*)(pData + 2);
    D2 = *(SHORT*)(pData + 4);

    switch (D2 & 0xFF)
    {
    case WORK_TYPE_POSITION:
        Pos_x = 0;
        Pos_y = 0;
        Pos_z = 0;
        goto offset_done;
    case WORK_TYPE_PLAYER:
        pW = G.pEnemy[0];
        break;
    case WORK_TYPE_SUB_PLAYER:
        pW = G.pEnemy[1];
        break;
    case WORK_TYPE_ENEMY:
        pW = G.pEnemy[(D2 >> 8) + 2];
        break;
    case WORK_TYPE_OBJECT:
        pW = (ENEMY_WORK*)&G.Ob_model[D2 >> 8];
        break;
    }
    Pos_x = pW->Pos_x;
    Pos_y = pW->Pos_y;
    Pos_z = pW->Pos_z;
offset_done:

    Vec.vx = *(SHORT*)(pData + 6) + Pos_x;
    Vec.vy = *(SHORT*)(pData + 8) + Pos_y;
    Vec.vz = *(SHORT*)(pData + 10) + Pos_z;

    Snd_se_stad((D0 << 24) | ((D1 & 0xFF) << 16) | (D1 >> 8), &Vec);

    pSce->Data = pData + 12;
    return 1;
}

ULONG Sca_id_set(SCE_TASK* pSce)
{
    UCHAR* pData;    // script record being decoded (pSce->Data)
    SCA_DATA* pSca;    // SCA_DATA record being modified
    ULONG Slot;    // pData[1] + 1: index of the target SCA_DATA record (index 0 is the list header)

    pData = pSce->Data;
    Slot = pData[1] + 1;
    pSca = (SCA_DATA*)G.pRoom->pSca + Slot;
    pSca->Id = (pSca->Id & 0x7F) | (((SCE_SCA_ID_REC*)pData)->Id & 0xFF80);
    pSce->Data = pData + 4;
    return 1;
}

ULONG Sce_espr_on(SCE_TASK* pSce)
{
    register UCHAR* pData;    // script record being decoded (pSce->Data)
    register ULONG D0;    // effect id and type (record +2)
    register LONG D1;    // record +4 work selector, then reused for the halfword at +6 (Mag)
    SVECTOR Svec;    // sprite position offset
    MATRIX* pMat;    // matrix the sprite is attached to

    pData = pSce->Data;
    D0 = *(USHORT*)(pData + 2);
    D1 = *(USHORT*)(pData + 4);

    pMat = Get_matrix(D1 & 0xFF, D1 >> 8);

    D1 = *(USHORT*)(pData + 6);
    Svec.vx = *(USHORT*)(pData + 8);
    Svec.vy = *(USHORT*)(pData + 10);
    Svec.vz = *(USHORT*)(pData + 12);

    // the direction is read signed here
    Esp_call((D0 << 24) | ((D0 >> 8) << 16) | D1, *(SHORT*)(pData + 14), pMat, &Svec);

    pSce->Data = pData + 16;
    return 1;
}

ULONG Sce_espr_on2(SCE_TASK* pSce)
{
    register UCHAR* pData;    // script record being decoded (pSce->Data)
    register ULONG D0;    // effect id and type (record +2)
    register LONG D1;    // record +4 work selector, then reused for the halfword at +6 (Mag)
    ULONG Arg;    // Esp_call2 bit word
    SVECTOR Svec;    // sprite position offset
    MATRIX* pMat;    // matrix the sprite is attached to

    pData = pSce->Data;
    D0 = ((SCE_ESPR2_REC*)pData)->D0;
    D1 = *(USHORT*)(pData + 4);

    pMat = Get_matrix(D1 & 0xFF, D1 >> 8);

    // reads Bit before vx, and builds the Esp_call2 bit word before the SVECTOR copy
    D1 = ((SCE_ESPR2_REC*)pData)->Bit;
    Arg = (D0 << 24) | ((D0 >> 8) << 16) | D1;
    Svec.vx = (USHORT)((SCE_ESPR2_REC*)pData)->vx;
    Svec.vy = (USHORT)((SCE_ESPR2_REC*)pData)->vy;
    Svec.vz = (USHORT)((SCE_ESPR2_REC*)pData)->vz;

    Esp_call2(Arg, ((ULONG)((SCE_ESPR2_REC*)pData)->dir_y << 16) | ((SCE_ESPR2_REC*)pData)->Dummy[1], pMat, &Svec);

    pSce->Data = pData + 16;
    return 1;
}

ULONG Sce_espr3d_on(SCE_TASK* pSce)
{
    UCHAR* pData;    // script record being decoded (pSce->Data)
    ULONG D0;    // effect id and type (record +2)
    INT Mat;    // halfword at +4: low byte work kind, high byte work number
    ULONG Arg;    // Esp_call3D bit word
    MATRIX* pMat;    // matrix the sprite is attached to
    SVECTOR Svec;    // sprite position offset
    SVECTOR Svec2;    // second vector, goes to the sprite's Cdir

    pData = pSce->Data;
    D0 = ((SCE_ESPR3D_REC*)pData)->D0;
    // reads the halfword at +4 once; the two Get_matrix arguments are its low byte and high byte
    Mat = (SHORT)((USHORT*)pData)[2];
    pMat = Get_matrix((SCHAR)Mat, Mat >> 8);
    // builds the Esp_call3D bit word before the SVECTOR copies
    Arg = (D0 << 24) | ((D0 >> 8) << 16) | ((SCE_ESPR3D_REC*)pData)->Bit;
    Svec.vx = ((SCE_ESPR3D_REC*)pData)->vx;
    Svec.vy = ((SCE_ESPR3D_REC*)pData)->vy;
    Svec.vz = ((SCE_ESPR3D_REC*)pData)->vz;
    Svec2.vx = ((SCE_ESPR3D_REC*)pData)->Svec2[0];
    Svec2.vy = ((SCE_ESPR3D_REC*)pData)->Svec2[1];
    Svec2.vz = ((SCE_ESPR3D_REC*)pData)->Svec2[2];
    Esp_call3D(Arg, ((SCE_ESPR3D_REC*)pData)->dir_y, pMat, &Svec, &Svec2);
    pSce->Data = pData + 22;
    return 1;
}

ULONG Sce_espr3d_on2(SCE_TASK* pSce)
{
    UCHAR* pData;    // script record being decoded (pSce->Data)
    ULONG D0;    // effect id and type (record +2)
    INT Mat;    // halfword at +4: low byte work kind, high byte work number
    ULONG Arg;    // Esp_call3D2 bit word
    MATRIX* pMat;    // matrix the sprite is attached to
    SVECTOR Svec;    // sprite position offset
    SVECTOR Svec2;    // second vector, goes to the sprite's Cdir

    pData = pSce->Data;
    D0 = ((SCE_ESPR3D2_REC*)pData)->D0;
    // reads the halfword at +4 once; the two Get_matrix arguments are its low byte and high byte
    Mat = (SHORT)((USHORT*)pData)[2];
    pMat = Get_matrix((SCHAR)Mat, Mat >> 8);
    // builds the Esp_call3D2 bit word before the SVECTOR copies
    Arg = (D0 << 24) | ((D0 >> 8) << 16) | ((SCE_ESPR3D2_REC*)pData)->Bit;
    Svec.vx = ((SCE_ESPR3D2_REC*)pData)->vx;
    Svec.vy = ((SCE_ESPR3D2_REC*)pData)->vy;
    Svec.vz = ((SCE_ESPR3D2_REC*)pData)->vz;
    Svec2.vx = ((SCE_ESPR3D2_REC*)pData)->Svec2[0];
    Svec2.vy = ((SCE_ESPR3D2_REC*)pData)->Svec2[1];
    Svec2.vz = ((SCE_ESPR3D2_REC*)pData)->Svec2[2];
    Esp_call3D2(Arg, ((ULONG)((SCE_ESPR3D2_REC*)pData)->dir_y << 16) | pData[1], pMat, &Svec, &Svec2);
    pSce->Data = pData + 22;
    return 1;
}

ULONG Sce_espr_kill(SCE_TASK* pSce)
{
    UCHAR* pData;    // script record being decoded (pSce->Data)
    MATRIX* pMat;    // matrix whose sprites are killed

    pData = pSce->Data;
    pMat = Get_matrix((SCHAR)pData[3], (SCHAR)pData[4]);
    Esp_kill(pSce->Data[1], pSce->Data[2], pMat);
    pSce->Data += 5;
    return 1;
}

ULONG Sce_espr_kill2(SCE_TASK* pSce)
{
    Esp_kill2((ULONG)pSce->Data[1]);
    pSce->Data += 2;
    return 1;
}

ULONG Sce_espr_task(SCE_TASK* pSce)
{
    UCHAR* pData;    // script record being decoded (pSce->Data)
    MATRIX* pMat;    // matrix whose sprites are killed
    ESP_WORK* pEsp;    // sprite slot being examined (0x60 slots)
    ULONG Kind;    // work kind byte (record +1), WORK_TYPE_ALL kills every sprite
    ULONG i;    // loop counter

    pData = pSce->Data;
    Kind = pData[1];
    if (Kind != WORK_TYPE_ALL)
    {
        pMat = Get_matrix((SCHAR)Kind, (SCHAR)pData[2]);
        for (i = 0; i < 0x60; i++)
        {
            pEsp = &Esp[i];
            if (pEsp->pMat == pMat)
            {
                pEsp->Routine1 = 0;
                pEsp->Routine0 = 0;
                pEsp->Be_flg = 0;
            }
        }
    }
    else
    {
        Esp_kill_all();
    }
    pSce->Data += 3;
    return 1;
}

ULONG Sce_espr_control(SCE_TASK* pSce)
{
    UCHAR* pData;    // script record being decoded (pSce->Data)
    MATRIX* pMat;    // matrix the control command applies to

    pData = pSce->Data;
    pMat = Get_matrix((SCHAR)pData[4], (SCHAR)pData[5]);
    Esp_ctrl(pData[1], pData[2], (USHORT)pData[3], pMat);
    pSce->Data = pData + 6;
    return 1;
}

MATRIX* Get_matrix(SCHAR Work_kind, SCHAR Work_no)
{
    register PARTS_W* pParts;    // body part whose matrix is returned
    register ENEMY_WORK* pEm;    // work that owns the part (selected by bits 5..6 of Work_kind)

    if (!(Work_kind & 0x80))
    {
        switch (Work_kind)
        {
        case WORK_TYPE_POSITION:
            return &GsIDMATRIX;
        case WORK_TYPE_PLAYER:
            return (MATRIX*)G.pEnemy[0]->M;
        case WORK_TYPE_SUB_PLAYER:
            return (MATRIX*)G.pEnemy[1]->M;
        case WORK_TYPE_ENEMY:
            return (MATRIX*)G.pEnemy[Work_no + 2]->M;
        case WORK_TYPE_OBJECT:
            return &G.Ob_model[Work_no].Workm;
        }
    }
    else
    {
        switch ((Work_kind & 0x60) >> 5)
        {
        case 0:
            pEm = G.pEnemy[0];
            break;
        case 1:
            pEm = G.pEnemy[1];
            break;
        case 2:
            pEm = G.pEnemy[Work_no + 2];
            break;
        }
        pParts = &pEm->pSin_parts_ptr[Work_kind & 0x1F];
        return &pParts->Workm;
    }
}

ULONG Plc_motion(SCE_TASK* pSce)
{
    UCHAR* pData;    // script record being decoded (pSce->Data)
    ENEMY_WORK* pEm;    // work being commanded
    UINT Move_no;    // motion number (record +2)
    USHORT Flg;    // initial Sce_flg value (record +3)
    UINT Mode;    // new Routine_1 value (record +1)

    pData = pSce->Data;
    pEm = pSce->pWork;
    // the three record bytes are read before the first store; pSce->Data is reloaded for the advance
    Move_no = pData[2];
    Flg = pData[3];
    Mode = pData[1];
    pEm->Move_cnt = 0;
    pEm->Sce_free0 = 0;
    pEm->Sce_free1 = 0;
    *(ULONG*)&pEm->Routine_0 = (Mode << 8) | 4; // stores the four Routine bytes as one word
    pEm->Move_no = Move_no;
    pEm->Sce_flg = Flg;
    pSce->Data += 4;
    return 1;
}

ULONG Plc_dest(SCE_TASK* pSce)
{
    UCHAR* pData;    // script record being decoded (pSce->Data)
    ENEMY_WORK* pEm;    // work being commanded
    UINT Id;    // work Id; selects the Subpl table row
    UINT Mode;    // new Routine_1 value (record +2)
    UINT Rout;    // new Routine word
    UCHAR Set_no;    // flag number stored into Set_flg_no (record +3)

    pEm = pSce->pWork;
    pData = pSce->Data;
    Id = (UINT)pEm->Id;
    Mode = (UINT)pData[2];
    if (((pEm->Sce_flg & SCE_FLG_HOLD_STEP) == 0) || (pEm->Routine_1 != Mode))
    {
        Rout = (Mode << 8) | 4;
        *(ULONG*)&pEm->Routine_0 = Rout; // stores the four Routine bytes as one word
    }
    if (Id < 0x10)
    {
        switch (Mode)
        {
        case PLC_FORWARD:
        case 0x12:
            pEm->Sce_free0 = (USHORT)Subpl_walk[Id + 0x10][1];
            break;
        case PLC_RUN:
            pEm->Sce_free0 = (USHORT)Subpl_run[Id + 0x10][1];
            break;
        case PLC_BACKWARD:
            pEm->Sce_free0 = (USHORT)Subpl_back[Id + 0x10][1];
            break;
        case PLC_BACKWARD_SLOW:
            pEm->Sce_free0 = (USHORT)Subpl_ato[Id + 0x10][1];
            break;
        case 9:
            pEm->Sce_free0 = (USHORT)Subpl_dir[Id + 0x10][1];
            break;
        }
    }
    else
    {
        switch (Mode)
        {
        case PLC_FORWARD:
        case 0x12:
            pEm->Sce_free0 = (USHORT)Subpl_walk[Id - 0x40][1];
            break;
        case PLC_RUN:
            pEm->Sce_free0 = (USHORT)Subpl_run[Id - 0x40][1];
            break;
        case PLC_BACKWARD:
            pEm->Sce_free0 = (USHORT)Subpl_back[Id - 0x40][1];
            break;
        case PLC_BACKWARD_SLOW:
            pEm->Sce_free0 = (USHORT)Subpl_ato[Id - 0x40][1];
            break;
        case 9:
            pEm->Sce_free0 = (USHORT)Subpl_dir[Id - 0x40][1];
            break;
        }
    }
    Set_no = pData[3];
    pEm->Sce_flg = 0;
    pEm->Sce_free1 = 0;
    pEm->Set_flg_no = Set_no;
    pEm->Dest_x = ((SCE_PLC_DEST_REC*)pData)->Dest_x;
    pEm->Dest_z = ((SCE_PLC_DEST_REC*)pData)->Dest_z;
    pEm->Sce_free2 = pEm->Dest_x;
    pEm->Sce_free3 = pEm->Dest_z;
    pSce->Data = pData + 8;
    return 1;
}

ULONG Plc_gun(SCE_TASK* pSce)
{
    UCHAR* pData;    // script record being decoded (pSce->Data)
    ENEMY_WORK* pEm;    // work being commanded
    UINT Rout;    // new Routine word

    pEm = pSce->pWork;
    pData = pSce->Data;
    Rout = ((UINT)pData[1] << 8) | 4;
    pEm->Sce_free0 = 0;
    pEm->Sce_free1 = 0;
    *(ULONG*)&pEm->Routine_0 = Rout; // stores the four Routine bytes as one word
    pSce->Data += 2;
    return 1;
}

ULONG Plc_gun_eff(SCE_TASK* pSce)
{
    volatile ULONG Dead[3];    // dead stack frame: written, never read
    ULONG v25d;    // constant 0x25D, loaded with inline asm ahead of its stores
    ULONG k91;    // constant 0x91, loaded with inline asm ahead of its stores
    ULONG k32;    // constant -0x32, loaded with inline asm ahead of its stores

    Dead[0] = 0x8C;
    __asm__ volatile ("li %0,0x25D" : "=r"(v25d));
    __asm__ volatile ("li %0,0x91" : "=r"(k91));
    Dead[1] = v25d;
    Dead[1] = 0x1F4;
    Dead[2] = 0;
    Dead[2] = -0x19;
    Dead[1] = 0x109;
    __asm__ volatile ("li %0,-0x32" : "=r"(k32));
    Dead[0] = k91;
    Dead[0] = k91;
    Dead[2] = k32;
    pSce->Data++;
    return 1;
}

ULONG Plc_neck(SCE_TASK* pSce)
{
    ENEMY_WORK* pEm;    // work being commanded
    PARTS_W* pParts;    // part 8 of the work
    ULONG Mode;    // neck mode (record +1)
    LONG Px;    // neck target x, or work type for PLC_NECK_TRACE
    LONG Py;    // neck target y, or enemy number for PLC_NECK_TRACE
    LONG Pz;    // neck target z
    LONG Attr;    // part-8 attribute halfword, sign-extended

    pEm = pSce->pWork;
    Mode = pSce->Data[1];
    pParts = pEm->pSin_parts_ptr + 8;
    pEm->Neck_flg = NECK_FLG_SCE_SPEED;
    Px = ((SCE_PLC_NECK_REC*)pSce->Data)->Px;
    Py = ((SCE_PLC_NECK_REC*)pSce->Data)->Py;
    Pz = ((SCE_PLC_NECK_REC*)pSce->Data)->Pz;
    // the USHORT field is read through a SHORT lvalue, so it stays sign-extended
    Attr = *(SHORT*)&((SCE_PLC_NECK_REC*)pSce->Data)->Attr;

    // the case order here (FRONT, ANGLE, YES, NO, COORD/TRACE, AUTO) fixes the layout of the generated code;
    // other modes leave only NECK_FLG_SCE_SPEED set
    switch (Mode)
    {
    case PLC_NECK_FRONT:
        pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH;
        break;
    case PLC_NECK_ANGLE:
        pEm->Neck_flg |= NECK_FLG_FIXED_ANGLE;
        break;
    case PLC_NECK_YES:
        pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FIXED_ANGLE | NECK_FLG_PITCH_TURN_AWAY;
        break;
    case PLC_NECK_NO:
        pEm->Neck_flg |= NECK_FLG_FIXED_ANGLE | NECK_FLG_FREEZE_PITCH | NECK_FLG_YAW_TURN_AWAY;
        break;
    case PLC_NECK_COORD:
    case PLC_NECK_TRACE:
        pEm->Neck_flg |= NECK_FLG_CUSTOM_TARGET;
        break;
    case PLC_NECK_AUTO:
        pEm->Neck_flg = 0;
        break;
    }
    pEm->Neck_point_x = Px;
    pEm->Neck_point_y = Py;
    pEm->Neck_point_z = Pz;
    if (Mode == PLC_NECK_TRACE)
    {
        // Px is a work type (Py the enemy number); convert it to a G.pEnemy[] index
        switch (pEm->Neck_point_x)
        {
        case WORK_TYPE_PLAYER:
            pEm->Neck_point_x = 0;
            break;
        case WORK_TYPE_SUB_PLAYER:
            pEm->Neck_point_x = 1;
            break;
        default:
            pEm->Neck_point_x = pEm->Neck_point_y + 2;
            break;
        }
        pEm->Neck_point_y = -0x8000;
    }
    // stores the attribute halfword of part 8 as two bytes
    ((UCHAR*)&pParts->Free[6])[0] = (UCHAR)Attr;
    ((UCHAR*)&pParts->Free[6])[1] = (UCHAR)((ULONG)Attr >> 8);
    pSce->Data += 10;
    return 1;
}

ULONG Plc_ret(SCE_TASK* pSce)
{
    ENEMY_WORK* pEm;    // work being returned to its default routine

    pEm = pSce->pWork;
    *(UINT*)&pEm->Routine_0 = 0x1; // Routine_0 1, Routine_1 0, Routine_2 0, Routine_3 0, as one word store
    if (pEm->Id < 0x10)
    {
        pEm->Type &= 0xFFF;
    }
    pEm->Neck_flg = 0;
    pEm->Type &= 0xAFFF;
    pSce->Data++;
    return 1;
}

ULONG Plc_stop(SCE_TASK* pSce)
{
    ULONG Rout;    // current Routine word (four bytes read as one)

    // reads and writes the four Routine bytes as one word
    Rout = *(ULONG*)&pSce->pWork->Routine_0;
    if (Rout == 0x1404)
    {
        // restore the saved routine word
        *(ULONG*)&pSce->pWork->Routine_0 = pSce->R_no_bak;
    }
    else
    {
        // save the current routine word, then set the 0x1404 stop marker
        pSce->R_no_bak = Rout;
        *(ULONG*)&pSce->pWork->Routine_0 = 0x1404;
    }
    pSce->Data++;
    return 1;
}

ULONG Plc_flg(SCE_TASK* pSce)
{
    UCHAR* pData;    // script record being decoded (pSce->Data)
    ENEMY_WORK* pEm;    // work whose Sce_flg is modified
    USHORT Val;    // value to set/OR/XOR into Sce_flg

    pData = pSce->Data;
    Val = ((SCE_PLC_FLG_REC*)pData)->Val;
    /*
        the operation is tested against EQUAL, OR and XOR in that order, with
        the three bodies placed after the tests as OR, EQUAL, XOR; a switch or
        an if chain would lay the code out differently. any other operation
        value leaves Sce_flg unchanged.
    */
    if (pData[1] == PLC_FLG_EQUAL) goto equal;
    if (pData[1] == PLC_FLG_OR) goto or;
    if (pData[1] == PLC_FLG_XOR) goto xor;
    goto done;
or:
    pEm = pSce->pWork;
    pEm->Sce_flg |= Val;
    goto done;
equal:
    pSce->pWork->Sce_flg = Val;
    goto done;
xor:
    pEm = pSce->pWork;
    pEm->Sce_flg ^= Val;
done:
    pSce->Data += 4;
    return 1;
}

ULONG Plc_rot(SCE_TASK* pSce)
{
    UCHAR* pData;    // script record being decoded (pSce->Data)

    pData = pSce->Data;
    switch (pData[1])
    {
    case PLC_ROT_SCE_FREE0:
        pSce->pWork->Sce_free0 = ((SCE_PLC_ROT_REC*)pData)->Val;
        break;
    case PLC_ROT_SCE_FREE1:
        pSce->pWork->Sce_free1 = ((SCE_PLC_ROT_REC*)pData)->Val;
        break;
    }
    pSce->Data += 4;
    return 1;
}

ULONG Plc_cnt(SCE_TASK* pSce)
{
    pSce->pWork->Move_cnt = pSce->Data[1];
    pSce->Data += 2;
    return 1;
}

ULONG Sce_em_set(SCE_TASK* pSce)
{
    register tagGLOBAL* pG = &G;    // local alias for global G state
    register LONG Em_no;    // G.pEnemy index: record Em_no + 2 (-1 gives slot 1, the sub-player)
    register ULONG Mem_top;    // next free work address while the enemy is built
    register ULONG Kind;    // enemy kind from Em_kind_search
    register ENEMY_WORK* pEm;    // work being initialised
    register ENEMY_WORK* pT;    // work of the previous spawn (Sce.pC_em before it is reassigned)
    register ULONG* A0;    // spawn-flag array (Enemy_flg or Enemy_flg2)

    pSce_em = (SCE_EM_SET_WORK*)pSce->Data;

    if (G.SaveData.Stage_no >= 3)
    {
        A0 = G.SaveData.Enemy_flg2;
    }
    else if (G.Status_flg & STAT_SPECIAL_RUN)
    {
        A0 = G.SaveData.Enemy_flg2;
    }
    else
    {
        A0 = G.SaveData.Enemy_flg;
    }

    if (pSce_em->Em_set_flg != 0xFF && Flg_ck(A0, pSce_em->Em_set_flg))
        goto exit;

    Em_bin_load(pSce_em->Id);

    Em_no = pSce_em->Em_no + 2;

    if (Em_no != 1)
    {
        pG->Enemy_num++;
    }

    pEm = pG->pEnemy[Em_no] = (ENEMY_WORK*)pG->pFree_work;
    pEm->Work_no = Em_no;
    pG->pFree_work += sizeof(ENEMY_WORK);

    if (pG->ppEnemy_end < &pG->pEnemy[Em_no + 1])
    {
        pG->ppEnemy_end = &pG->pEnemy[Em_no + 1];
    }

    Mem_top = (ULONG)pG->pFree_work;

    pEm->Be_flg = 1;
    pEm->Se_type = pSce_em->Sound_flg;

    // remember the Sound_flg values for Sce_se_set: the first nonzero one in Se_tmp0, the latest different one in Se_tmp1
    if (Sce.Se_tmp0 != pSce_em->Sound_flg)
    {
        if (Sce.Se_tmp0 != 0)
        {
            Sce.Se_tmp1 = pSce_em->Sound_flg;
        }
        else
        {
            Sce.Se_tmp0 = pSce_em->Sound_flg;
        }
    }
    pEm->Pos_x = pEm->Old_x = pSce_em->Pos_x;
    pEm->Pos_y = pEm->Old_y = pSce_em->Pos_y;
    pEm->Pos_z = pEm->Old_z = pSce_em->Pos_z;
    pEm->Sca_old_x = pSce_em->Pos_x;
    pEm->Sca_old_z = pSce_em->Pos_z;
    pEm->Cdir_x = 0;
    pEm->Cdir_y = pSce_em->Cdir_y;
    pEm->Cdir_z = 0;
    pEm->Id = pSce_em->Id;
    pEm->Type = pSce_em->Type;
    pEm->Em_set_flg = pSce_em->Em_set_flg;
    pEm->Model_type = pSce_em->Model_type;
    pEm->nFloor = pSce_em->nFloor;
    pEm->Ground = -1800 * pSce_em->nFloor;
    *(ULONG*)&pEm->Routine_0 = 0; // the four Routine bytes are cleared with one word store
    pEm->Damage_flg = 0;
    pEm->Damage_cnt = 0;
    pEm->Status_flg = 0;
    pEm->In_screen = 0;
    pEm->Sce_flg = 0;
    pEm->Parts0_pos_y = 0x1000;
    pEm->Sce_free0 = 0;
    pEm->Sce_free1 = 0;
    pEm->Sce_free2 = 0;
    pEm->Sce_free3 = 0;
    pEm->pTbefore_func = 0;
    pEm->pTafter_func = 0;
    pEm->pOn_om = 0;
    pEm->Kage_ofs = 0;
    pEm->Water = 0;
    pEm->L_pl = 0;
    pEm->L_spl = 0;

    if (pEm->Id < 0x40)
    {
        pEm->Sc_id = 4;
    }
    else
    {
        pEm->Sc_id = 0x80;
    }

    pEm->nOba = 0;
    pEm->Atd[0].Ofs_x = 0;
    pEm->Atd[0].Ofs_y = -0x5FA;
    pEm->Atd[0].Ofs_z = 0;
    pEm->Atd[0].At_w = 0x1C2;
    pEm->Atd[0].At_h = 0x5FA;
    pEm->Atd[0].At_d = 0x1C2;
    pEm->Atd[0].W = 0x1C2;
    pEm->Atd[0].D = 0x1C2;

    pEm->Root_ck_cnt = Em_no & 7;

    if (pEm->Id != Sce.C_id)
    {
        Sce.C_id = pEm->Id;
        Sce.C_model_type = pEm->Model_type;
        pT = Sce.pC_em;
        Sce.pC_em = pEm;

        Kind = Em_kind_search(pEm->Id);
        if (Kind != Sce.C_kind)
        {
            pEm->Model_type &= 0x7F;
        }

        Sce.C_kind = Kind;

        Mem_top = Emd_load(Sce.C_id, pEm, Mem_top);
        Sce.Type = 0;
        Sce.pCScd = (UCHAR*)G.pRoom->pScd;

        // pT is the model used by the previous spawn (Sce.pC_em before the reassignment)
        if (pEm->Model_type & 0x80)
        {
            pEm->pSub0_kan_t_ptr = pT->pSub0_kan_t_ptr;
            pEm->pSub0_seq_t_ptr = pT->pSub0_seq_t_ptr;
            pEm->pSub1_kan_t_ptr = pT->pSub1_kan_t_ptr;
            pEm->pSub1_seq_t_ptr = pT->pSub1_seq_t_ptr;
        }
    }
    else
    {
        // same model as the previous spawn: reuse its pointers
        pEm->pKan_t_ptr = Sce.pC_em->pKan_t_ptr;
        pEm->pSeq_t_ptr = Sce.pC_em->pSeq_t_ptr;
        pEm->pTmd = Sce.pC_em->pTmd;
        pEm->pTmd2 = Sce.pC_em->pTmd2;
        pEm->pSub0_kan_t_ptr = Sce.pC_em->pSub0_kan_t_ptr;
        pEm->pSub0_seq_t_ptr = Sce.pC_em->pSub0_seq_t_ptr;
        pEm->pSub1_kan_t_ptr = Sce.pC_em->pSub1_kan_t_ptr;
        pEm->pSub1_seq_t_ptr = Sce.pC_em->pSub1_seq_t_ptr;
        pEm->pSa_dat = Sce.pC_em->pSa_dat;
        pEm->Tpage = Sce.pC_em->Tpage;
        pEm->Clut = Sce.pC_em->Clut;
    }

    Mem_top = PartsWork_set(pEm, Mem_top);
    Mem_top = PartsWork_link(pEm, Mem_top, pEm->pKan_t_ptr, 0);
    Sa_dat_set(pEm, pEm->pSa_dat);
    pG->pFree_work = (UCHAR*)Mem_top;

    if (G.Status_flg & STAT_MIRROR_MATRIX)
    {
        pG->pFree_work = (UCHAR*)Mirror_model_cp(pEm, Mem_top);
    }

    pEm->Move_no = 0;
    pEm->Timer0 = pSce_em->Motion;
    pEm->Timer1 = pSce_em->Ctr_flg;
    if (pEm->Type & 0x4000)
    {
        pEm->Neck_flg = NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH | NECK_FLG_SCE_SPEED;
    }

exit:
    pSce->Data += 22;
    return 1;
}

ULONG Sce_em_set2(SCE_TASK* pSce)
{
    tagGLOBAL* pG = &G;    // local alias for global G state
    ULONG* pFlg; // Enemy_flg / Enemy_flg2 (spawn check)
    ULONG* pExFlg; // ExData2 / ExData3
    ULONG* pTarget;    // flag array that receives the Flg_on
    ULONG Map;    // map number of the current stage and room
    UCHAR Prob;    // threshold for the roll, in percent (record _pad16)
    UCHAR Bit;    // Em_set_flg bit to set
    LONG Rv;    // Rnd() * 100; shifted right 8 gives 0..99

    pSce_em = (SCE_EM_SET_WORK*)pSce->Data;
    /*
        written as in Sce_em_set, for code generation: an if/else-if/else with
        a duplicated body and direct G. accesses, not one OR'd condition
        through pG.
    */
    if (G.SaveData.Stage_no >= 3)
    {
        pFlg = G.SaveData.Enemy_flg2;
        pExFlg = G.SaveData.ExData3;
    }
    else if (G.Status_flg & STAT_SPECIAL_RUN)
    {
        pFlg = G.SaveData.Enemy_flg2;
        pExFlg = G.SaveData.ExData3;
    }
    else
    {
        pFlg = G.SaveData.Enemy_flg;
        pExFlg = G.SaveData.ExData2;
    }
    Map = Stage_room_to_mapno(pG->SaveData.Stage_no, pG->SaveData.Room_no);
    if (Flg_ck(pG->SaveData.Map_flg, Map) == 0)
    {
        Prob = pSce_em->_pad16;
        Rv = Rnd_s32() * 100;
        if (Rv < 0)
        {
            Rv += 0xFF;
        }
        // a roll below Prob sets the bit in the ExData array, otherwise in the enemy flag array (which blocks the
        // spawn below). each branch reloads pSce_em and Em_set_flg and reaches one shared Flg_on call
        pTarget = pExFlg;
        if ((ULONG)(Rv >> 8) < (ULONG)Prob)
        {
            Bit = pSce_em->Em_set_flg;
        }
        else
        {
            do { Bit = pSce_em->Em_set_flg; } while (0);
            pTarget = pFlg;
        }
        Flg_on(pTarget, Bit);
    }
    if ((pSce_em->Em_set_flg == 0xFF) || (Flg_ck(pFlg, pSce_em->Em_set_flg) == 0))
    {
        {
            // Spawn one enemy from the SCE_EM_SET record
            UCHAR* pNext;    // free-work cursor while the enemy is built
            INT Id;    // G.pEnemy index: record Em_no + 2
            UCHAR Ty;    // enemy Id, selects the Sc_id
            UCHAR Se;    // Sound_flg of the record
            ULONG Rv;    // Em_kind_search result, then the PartsWork_set result
            ENEMY_WORK* pEw;    // work being initialised
            ENEMY_WORK* pEm_prev;    // work of the previous spawn (Sce.pC_em before it is reassigned)
            SCE_EM_SET_WORK* pRec;    // alias of the spawn record pSce_em

            Em_bin_load(pSce_em->Id);
            Id = pSce_em->Em_no + 2; // -1 gives slot 1, the sub-player, which is not counted in Enemy_num
            if (Id != 1)
            {
                pG->Enemy_num++;
            }
            pEw = pG->pEnemy[Id] = (ENEMY_WORK*)pG->pFree_work;
            pEw->Work_no = Id;
            pG->pFree_work += sizeof(ENEMY_WORK);
            if (pG->ppEnemy_end < &pG->pEnemy[Id + 1])
            {
                pG->ppEnemy_end = &pG->pEnemy[Id + 1];
            }
            do { do { pNext = pG->pFree_work; } while (0); } while (0);
            pRec = pSce_em; // loaded before the Be_flg store, which fills the load delay slot
            pEw->Be_flg = 1;
            pEw->Se_type = pRec->Sound_flg;

            // same Se_tmp0 / Se_tmp1 bookkeeping as Sce_em_set
            Se = pSce_em->Sound_flg;
            if (Sce.Se_tmp0 != Se)
            {
                if (Sce.Se_tmp0 != 0)
                {
                    Sce.Se_tmp1 = Se;
                }
                else
                {
                    Sce.Se_tmp0 = Se;
                }
            }

            pEw->Pos_x = pEw->Old_x = pSce_em->Pos_x;
            pEw->Pos_y = pEw->Old_y = pSce_em->Pos_y;
            pEw->Pos_z = pEw->Old_z = pSce_em->Pos_z;
            pEw->Sca_old_x = pSce_em->Pos_x;
            pEw->Sca_old_z = pSce_em->Pos_z;
            pEw->Cdir_x = 0;
            pEw->Cdir_y = pSce_em->Cdir_y;
            pEw->Cdir_z = 0;
            pEw->Id = pSce_em->Id;
            pEw->Type = pSce_em->Type;
            pEw->Em_set_flg = pSce_em->Em_set_flg;
            pEw->Model_type = pSce_em->Model_type;
            pEw->nFloor = pSce_em->nFloor;
            pEw->Ground = pSce_em->nFloor * -0x708;
            Ty = pEw->Id;

            *(ULONG*)&pEw->Routine_0 = 0; // clears the four Routine bytes with one word store
            pEw->Damage_flg = 0;
            pEw->Damage_cnt = 0;
            pEw->Status_flg = 0;
            pEw->In_screen = 0;
            pEw->Sce_flg = 0;
            pEw->Parts0_pos_y = 0x1000;
            pEw->Sce_free0 = 0;
            pEw->Sce_free1 = 0;
            pEw->Sce_free2 = 0;
            pEw->Sce_free3 = 0;
            pEw->pTbefore_func = 0;
            pEw->pTafter_func = 0;
            pEw->pOn_om = 0;
            pEw->Kage_ofs = 0;
            pEw->Water = 0;
            pEw->L_pl = 0;
            pEw->L_spl = 0;

            pEw->Sc_id = (Ty < 0x40) ? 4 : 0x80;
            pEw->nOba = 0;
            pEw->Atd[0].Ofs_x = 0;
            pEw->Atd[0].Ofs_y = (SHORT)0xFA06;
            pEw->Atd[0].Ofs_z = 0;
            pEw->Atd[0].At_w = 0x1C2;
            pEw->Atd[0].At_h = 0x5FA;
            pEw->Atd[0].At_d = 0x1C2;
            pEw->Atd[0].W = 0x1C2;
            pEw->Atd[0].D = 0x1C2;
            pEw->Root_ck_cnt = Id & 7;

            if (pEw->Id != Sce.C_id)
            {
                Sce.C_id = pEw->Id;
                Sce.C_model_type = pEw->Model_type;
                pEm_prev = Sce.pC_em;
                Sce.pC_em = pEw;
                Rv = Em_kind_search(pEw->Id);
                if (Rv != Sce.C_kind)
                {
                    pEw->Model_type &= 0x7F; // clears the 0x80 bit when the kind differs from the previous spawn
                }
                Sce.C_kind = (UCHAR)Rv;
                pNext = (UCHAR*)Emd_load(Sce.C_id, pEw, (ULONG)pNext);
                Sce.Type = 0;
                Sce.pCScd = (UCHAR*)G.pRoom->pScd;
                if ((pEw->Model_type & 0x80) != 0) // Model_type 0x80: take the sub-table pointers from the previous model
                {
                    // reads the previous model (pEm_prev = Sce.pC_em before the reassignment)
                    pEw->pSub0_kan_t_ptr = pEm_prev->pSub0_kan_t_ptr;
                    pEw->pSub0_seq_t_ptr = pEm_prev->pSub0_seq_t_ptr;
                    pEw->pSub1_kan_t_ptr = pEm_prev->pSub1_kan_t_ptr;
                    pEw->pSub1_seq_t_ptr = pEm_prev->pSub1_seq_t_ptr;
                }
            }
            else
            {
                // same model as the previous spawn: reuse its pointers
                pEw->pKan_t_ptr = Sce.pC_em->pKan_t_ptr;
                pEw->pSeq_t_ptr = Sce.pC_em->pSeq_t_ptr;
                pEw->pTmd = Sce.pC_em->pTmd;
                pEw->pTmd2 = Sce.pC_em->pTmd2;
                pEw->pSub0_kan_t_ptr = Sce.pC_em->pSub0_kan_t_ptr;
                pEw->pSub0_seq_t_ptr = Sce.pC_em->pSub0_seq_t_ptr;
                pEw->pSub1_kan_t_ptr = Sce.pC_em->pSub1_kan_t_ptr;
                pEw->pSub1_seq_t_ptr = Sce.pC_em->pSub1_seq_t_ptr;
                pEw->pSa_dat = Sce.pC_em->pSa_dat;
                pEw->Tpage = Sce.pC_em->Tpage;
                pEw->Clut = Sce.pC_em->Clut;
            }
            Rv = PartsWork_set(pEw, (ULONG)pNext);
            pNext = (UCHAR*)PartsWork_link(pEw, Rv, pEw->pKan_t_ptr, 0);
            Sa_dat_set(pEw, pEw->pSa_dat);
            pG->pFree_work = pNext;
            if ((G.Status_flg & STAT_MIRROR_MATRIX) != 0)
            {
                pG->pFree_work = (UCHAR*)Mirror_model_cp(pEw, (ULONG)pNext);
            }
            pEw->Move_no = 0;
            pEw->Timer0 = pSce_em->Motion;
            pEw->Timer1 = pSce_em->Ctr_flg;
            if ((pEw->Type & 0x4000) != 0) // Type 0x4000: neck starts with yaw locked, pitch frozen, script speed
            {
                pEw->Neck_flg = NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH | NECK_FLG_SCE_SPEED;
            }
        }
    }
    pSce->Data += 0x18;
    return 1;
}

ULONG Sce_key_ck(SCE_TASK* pSce)
{
    UCHAR* pData;    // script record being decoded (pSce->Data)
    ULONG Res;    // result when the key test passes (record +1), inverted in bit 0 otherwise
    ULONG Ret;    // return value
    ULONG Mask;    // pad key mask to test

    pData = pSce->Data;
    Res = pData[1];
    Mask = ((SCE_KEY_REC*)pData)->Mask;
    pSce->Data = pData + 4;
    if ((G.Key & Mask) != 0)
    {
        Ret = Res;
    }
    else
    {
        Ret = Res ^ 1;
    }
    return Ret;
}

ULONG Sce_trg_ck(SCE_TASK* pSce)
{
    UCHAR* pData;    // script record being decoded (pSce->Data)
    ULONG Res;    // result when the key test passes (record +1)
    ULONG Mask;    // pad key mask to test

    pData = pSce->Data;
    Res = pData[1];
    Mask = ((SCE_KEY_REC*)pData)->Mask;
    pSce->Data = pData + 4;
    if ((G.Key_trg & Mask) == 0)
    {
        return Res ^ 1;
    }
    return Res;
}

ULONG Sce_bgm_control(SCE_TASK* pSce)
{
    UCHAR* pData;    // script record being decoded (pSce->Data)
    ULONG Res;    // return value, always 1

    pData = pSce->Data;
    Snd_bgm_ctr(((UINT)pData[1] << 28) | ((UINT)pData[2] << 24) | ((UINT)pData[3] << 16) | ((UINT)pData[4] << 8) | (UINT)pData[5]);
    Res = 1;
    // empty asm: keeps the return value load ahead of the pointer update
    __asm__ volatile ("" : "=r"(Res) : "0"(Res));
    pSce->Data = pData + 6;
    return Res;
}

ULONG Sce_bgmtbl_set(SCE_TASK* pSce)
{
    register ULONG D0;    // record +2, bits 16..31 of the Snd_bgm_tbl_set code
    register ULONG D1;    // record +4, ORed into the code unshifted
    register ULONG D2;    // record +6, ORed into the code unshifted

    D0 = *(USHORT*)(pSce->Data + 2);
    D1 = *(USHORT*)(pSce->Data + 4);
    D2 = *(USHORT*)(pSce->Data + 6);

    // called as an unprototyped int function, so its result stays live across the call
    ((LONG (*)(ULONG))Snd_bgm_tbl_set)((D0 << 16) | D1 | D2);

    pSce->Data += 8;
    return 1;
}

ULONG Sce_fade_set(SCE_TASK* pSce)
{
    UCHAR* pData;    // script record being decoded (pSce->Data)
    UINT Idx;    // fade channel index (record +1)
    SHORT Add;    // brightness step per frame, signed
    USHORT Add_u;    // Add reinterpreted as unsigned
    SHORT* pFade;    // intensity of the fade channel just set
    RECT Rc;    // full-screen rectangle (320x240) for Fade_adjust

    pData = pSce->Data;
    Idx = pData[1];
    Add = ((SCE_FADE_REC*)pData)->Add;
    Add_u = (USHORT)Add;
    Rc.w = 0x140;
    Rc.x = 0;
    Rc.y = 0;
    Rc.h = 0xF0;
    Fade_set((USHORT)(Idx | (pData[2] << 8)), Add, pData[3], 7);
    Fade_adjust(pData[1], 0, 0, &Rc);
    pFade = &Main.Fade[Idx].Kido;
    if (Add != 0)
    {
        if (Add < 1)
        {
            *pFade = (SHORT)(Add_u - 0x8000);
        }
        else
        {
            *pFade = 0;
        }
    }
    pSce->Data = pData + 6;
    return 1;
}

ULONG Sce_fade_adjust(SCE_TASK* pSce)
{
    UCHAR* pData;    // script record being decoded (pSce->Data)

    pData = pSce->Data;
    Fade_adjust(pData[1], ((SCE_FADE_ADJ_REC*)pData)->Kido, 0, NULL);
    pSce->Data = pData + 4;
    return 1;
}

ULONG Xa_on(SCE_TASK* pSce)
{
    Xa_play(pSce->Data[1], ((SCE_XA_REC*)pSce->Data)->no);
    G.Status_flg |= STAT_XA_VOICE;
    pSce->Data += 4;
    return 1;
}

ULONG Xa_vol(SCE_TASK* pSce)
{
    UCHAR* pData;    // script record being decoded (pSce->Data)

    pData = pSce->Data;
    if (pData[1] < 0x80)
    {
        Cd.Vol = pData[1];
    }
    pSce->Data += 2;
    return 1;
}

ULONG Se_vol(SCE_TASK* pSce)
{
    if (Sce.Se_vol == 0xFF)
    {
        Sce.Se_vol = Volume_Se;
        Volume_Se = (Volume_Se * pSce->Data[1]) / 100;
    }
    else
    {
        Volume_Se = Sce.Se_vol;
        Sce.Se_vol = 0xFF;
    }

    pSce->Data += 2;
    return 1;
}

ULONG Sce_shake_on(SCE_TASK* pSce)
{
    register LONG i;    // loop counter
    register LONG D0;    // horizontal slide (record +1, signed)
    register LONG D1;    // source line offset (record +2, signed)
    register LONG Ofs;    // Y offset of the current draw environment (Main.pDb->Draw)

    D0 = *(SCHAR*)(pSce->Data + 1);
    D1 = *(SCHAR*)(pSce->Data + 2);

    Ofs = Main.pDb->Draw.ofs[1];

    ((LONG (*)(ULONG, ULONG))line_mode_set)(0, 7);
    i = 0;
    while (i != 240)
    {
        LONG Slide = -D0;    // negated slide offset
        ((LONG (*)(LONG, LONG, LONG, LONG))line_trans)(i, Slide, D1, Ofs);

        i++;
    }
    ((LONG (*)(VOID))line_scr_end)();

    pSce->Data += 3;
    return 1;
}

ULONG Sce_line_start(SCE_TASK* pSce)
{
    /*
        line_mode_set is VOID but is called through an int-returning function
        type; the value is ignored.
    */
    ((LONG (*)(ULONG, ULONG))line_mode_set)((UINT)pSce->Data[1], (UINT)((SCE_LINE_START_REC*)pSce->Data)->Prio);
    pSce->Data += 4;
    return 1;
}

ULONG Sce_line_main(SCE_TASK* pSce)
{
    UCHAR* pData;    // script record being decoded (pSce->Data)

    pData = pSce->Data;
    /*
        line_trans is VOID (LINE_SCR.C) but is called through an int-returning
        function type whose result is discarded.
    */
    ((LONG (*)(LONG, LONG, LONG, LONG))line_trans)((UINT)pData[1], (INT)((SCE_LINE_MAIN_REC*)pData)->Slide_ofs, (INT)((SCE_LINE_MAIN_REC*)pData)->Copy_ofs, (INT)(Main.pDb)->Draw.ofs[1]);
    pSce->Data += 6;
    return 1;
}

ULONG Sce_line_end(SCE_TASK* pSce)
{
    ((INT (*)(VOID))line_scr_end)();
    pSce->Data++;
    return 1;
}

ULONG Mizu_div_set(SCE_TASK* pSce)
{
    UCHAR* pPrim0;    // write cursor into the division primitives
    UINT Div_num;    // number of division primitive sets (record +1)
    INT i;    // loop counter
    INT j;    // loop counter
    ULONG Ret;    // pSce->Data first, then 1; stays the script pointer when Div_num is 0

    Ret = (ULONG)pSce->Data;
    Div_num = ((UCHAR*)Ret)[1];
    Sce.Mizu_div_max = Div_num;
    if (Div_num != 0)
    {
        Sce.pMizu_div = (POLY_GT4*)G.pFree_work;
        pPrim0 = G.pFree_work;
        G.pFree_work = G.pFree_work + Div_num * 0x548;
        do
        {
            for (i = 0; i < 13; i++)
            {
                for (j = 2; j != 0; j--)
                {
                    // fills one GT4 division primitive from an 8-byte coord row (x, z for 4 corners): a fixed
                    // tag, code and grey rgb, with u = x*0x7F/0x12 and v = z*7 per vertex
                    ((POLY_GT4*)pPrim0)->tag = 0x0C000000;
                    *(ULONG*)&((POLY_GT4*)pPrim0)->r0 = 0x3E808080;
                    ((POLY_GT4*)pPrim0)->u0 = (UCHAR)(((INT)Div_prim_coord[i][0] * 0x7F) / 0x12);
                    ((POLY_GT4*)pPrim0)->v0 = (UCHAR)(Div_prim_coord[i][1] * 7);
                    *(ULONG*)&((POLY_GT4*)pPrim0)->r1 = 0x00808080;
                    ((POLY_GT4*)pPrim0)->u1 = (UCHAR)(((INT)Div_prim_coord[i][2] * 0x7F) / 0x12);
                    ((POLY_GT4*)pPrim0)->v1 = (UCHAR)(Div_prim_coord[i][3] * 7);
                    *(ULONG*)&((POLY_GT4*)pPrim0)->r2 = 0x00808080;
                    ((POLY_GT4*)pPrim0)->u2 = (UCHAR)(((INT)Div_prim_coord[i][4] * 0x7F) / 0x12);
                    ((POLY_GT4*)pPrim0)->v2 = (UCHAR)(Div_prim_coord[i][5] * 7);
                    *(ULONG*)&((POLY_GT4*)pPrim0)->r3 = 0x00808080;
                    ((POLY_GT4*)pPrim0)->u3 = (UCHAR)(((INT)Div_prim_coord[i][6] * 0x7F) / 0x12);
                    ((POLY_GT4*)pPrim0)->v3 = (UCHAR)(Div_prim_coord[i][7] * 7);
                    pPrim0 = pPrim0 + sizeof(POLY_GT4);
                }
            }
            Div_num--;
        } while (Div_num != 0);
        do { pSce->Data += 2; } while (0);
        Ret = 1;
    }
    return Ret;
}

ULONG Keep_Item_ck(SCE_TASK* pSce)
{
    UCHAR* pData;    // script record being decoded (pSce->Data)
    UINT Id;    // item Id (record +1)
    LONG Idx;    // inventory slot found, negative if the item is absent

    pData = pSce->Data;
    Id = pData[1];
    pSce->Data = pData + 2;
    Idx = Search_item_id(Id);
    return (Idx >= 0) ? 1 : 0;
}

ULONG Sce_Item_cmp(SCE_TASK* pSce)
{
    UCHAR* pData;    // script record being decoded (pSce->Data)
    UCHAR Num;    // quantity of the equipped item (0 if none)
    UCHAR Val;    // comparison operand (record +2)
    ULONG Res;    // result of "Num op Val", op = record +1 (CMP_*); 1 for any other op

    pData = pSce->Data;
    if ((St.Equip_item_no & 0x80) == 0)
    {
        Num = G.SaveData.Item_work[St.Equip_item_no].Num;
    }
    else
    {
        Num = 0;
    }
    // re-reads pSce->Data here instead of using pData + 3
    pSce->Data += 3;
    Val = pData[2];
    switch (pData[1])
    {
    case CMP_EQ:
        Res = (Val == Num);
        break;
    case CMP_GT:
        Res = (Val < Num);
        break;
    case CMP_GE:
        Res = (Num < Val) ^ 1;
        break;
    case CMP_LT:
        Res = (Num < Val);
        break;
    case CMP_LE:
        Res = (Val < Num) ^ 1;
        break;
    case CMP_NE:
        Res = (Val != Num);
        break;
    case CMP_AND:
        Res = ((Val & Num) != 0);
        break;
    default:
        Res = 1;
        break;
    }
    return Res;
}

ULONG Sce_Item_lost(SCE_TASK* pSce)
{
    LONG Idx;    // inventory slot found, negative if the item is absent

    Idx = Search_item_id((UINT)pSce->Data[1]);
    if (Idx >= 0)
    {
        G.SaveData.Item_work[Idx].Id = 0;
        G.SaveData.Item_work[Idx].Num = 0;
        G.SaveData.Item_work[Idx].Size = 0;
    }
    Sort_item();
    pSce->Data += 2;
    return 1;
}

ULONG Sce_Item_lost2(SCE_TASK* pSce)
{
    UCHAR* pData;    // script record being decoded (pSce->Data)
    LONG Idx;    // inventory slot found, negative if the item is absent
    UCHAR Num;    // quantity left after removal

    pData = pSce->Data;
    pSce->Data = pData + 3;
    Idx = Search_item_id((UINT)pData[1]);
    if (Idx >= 0)
    {
        Num = G.SaveData.Item_work[Idx].Num - pData[2];
        G.SaveData.Item_work[Idx].Num = Num;
        if (Num == 0)
        {
            G.SaveData.Item_work[Idx].Id = 0;
            G.SaveData.Item_work[Idx].Num = 0;
            G.SaveData.Item_work[Idx].Size = 0;
        }
        Sort_item();
    }
    return 1;
}

ULONG Weapon_chg(SCE_TASK* pSce)
{
    ULONG Id;    // item Id of the new weapon (0 unequips)
    LONG Idx;    // inventory slot of the new weapon
    ENEMY_WORK* pPl = (ENEMY_WORK*)&G.Player;    // local alias for global G.Player

    Id = pSce->Data[1];
    G.Player.Type = (G.Player.Type & 0xF000) | (USHORT)Id;
    if (Id != 0)
    {
        Idx = Search_item_id(Id);
        St.Equip_item_no = (UCHAR)Idx;
        St.Equip_item_id = Id;
    }
    else
    {
        St.Equip_item_no = 0x80;
        St.Equip_item_id = 0;
    }
    Weapon_cls(pPl);
    Pl_weapon_ch(pPl);
    pSce->Data += 2;
    return 1;
}

ULONG Sce_Item_get(SCE_TASK* pSce)
{
    UINT Id;    // item Id (record +1)

    Id = (UINT)pSce->Data[1];
    Cd.Fno = ITPS_ITP;
    Cd.Fsize = 0x3000;
    Cd.Fsector = (UINT)floc[ITPS_ITP].sec_high * 0x10000 + (UINT)floc[ITPS_ITP].sector + Id * 6;
    Cd.Fsum = Itp_check_sum[Id];
    Cd_read(ITPS_ITP, (ULONG*)G.pFree_work, 2, (UCHAR*)"ITP");
    Set_item(Id, (UINT)pSce->Data[2], (ULONG*)((SCE_ITP_BUF*)G.pFree_work)->Item_img);
    pSce->Data += 3;
    return 1;
}

ULONG Kage_set(SCE_TASK* pSce)
{
    register KAGE_WORK* pKage;    // shadow work of the target
    register ULONG D0;    // shadow colour byte 0
    register ULONG D1;    // shadow colour byte 1
    register ULONG D2;    // shadow colour byte 2

    switch (pSce->Data[1])
    {
    case WORK_TYPE_PLAYER:
        pKage = (KAGE_WORK*)G.pEnemy[0]->pKage_work;
        break;
    case WORK_TYPE_SUB_PLAYER:
        pKage = (KAGE_WORK*)G.pEnemy[1]->pKage_work;
        break;
    case WORK_TYPE_ENEMY:
        pKage = (KAGE_WORK*)G.pEnemy[*(SCHAR*)(pSce->Data + 2) + 2]->pKage_work; // signed index
        break;
    }
    /*
        the shadow pointer is left unassigned for any kind other than 1..3 (no
        NULL initialiser) and is still written through; pSce->Data is reloaded
        before every field, since stores through pKage may alias it.
    */
    D0 = pSce->Data[3];
    D1 = pSce->Data[4];
    D2 = pSce->Data[5];
    // the two arms are identical so GCC's cross-jump pass can merge them into one call
    if (D0 & 0x80)
    {
        ((ULONG (*)(ULONG*, ULONG))Kage_work_color_set)((ULONG*)pKage, D0 | (D1 << 8) | (D2 << 16));
    }
    else
    {
        ((ULONG (*)(ULONG*, ULONG))Kage_work_color_set)((ULONG*)pKage, D0 | (D1 << 8) | (D2 << 16));
    }
    pKage->Half_x = *(USHORT*)(pSce->Data + 6);
    pKage->Half_z = *(USHORT*)(pSce->Data + 8);
    pKage->Off_x = *(USHORT*)(pSce->Data + 10);
    pKage->Off_z = *(USHORT*)(pSce->Data + 12);
    // both arms of this test are identical
    if (pKage->Half_x)
    {
        pSce->Data += sizeof(SCE_KAGE_REC);
        return 1;
    }
    else
    {
        pSce->Data += sizeof(SCE_KAGE_REC);
        return 1;
    }
}

ULONG Light_pos_set(SCE_TASK* pSce)
{
    UCHAR* pData;    // script record being decoded (pSce->Data)
    UCHAR Axis;    // light axis selector (record +3)
    SHORT (*pPos_work)[3];    // light position triple being edited

    pData = pSce->Data;
    pPos_work = (G.pRoom)->pLight[G.SaveData.Cut_no].Pos + pData[2];
    Axis = pData[3];
    switch (Axis)
    {
    case MEMBER_POS_X:
        (*pPos_work)[0] = ((SCE_LIGHT_POS_REC*)pData)->Val;
        break;
    case MEMBER_POS_Y:
        (*pPos_work)[1] = ((SCE_LIGHT_POS_REC*)pData)->Val;
        break;
    case MEMBER_POS_Z:
        (*pPos_work)[2] = ((SCE_LIGHT_POS_REC*)pData)->Val;
        break;
    }
    pSce->Data = pData + 6;
    return 1;
}

ULONG Light_kido_set(SCE_TASK* pSce)
{
    UCHAR* pData;    // script record being decoded (pSce->Data)

    pData = pSce->Data;
    (G.pRoom)->pLight[G.SaveData.Cut_no].L[pData[1]] = ((SCE_LIGHT_KIDO_REC*)pData)->Val;
    pSce->Data = pData + 4;
    return 1;
}

ULONG Light_color_set(SCE_TASK* pSce)
{
    UCHAR* pData;    // script record being decoded (pSce->Data)
    UCHAR (*pCol)[3];    // light colour triple being edited

    pData = pSce->Data;
    pCol = (G.pRoom)->pLight[G.SaveData.Cut_no].Col + pData[1];
    (*pCol)[0] = pData[2];
    (*pCol)[1] = pData[3];
    (*pCol)[2] = pData[4];
    pSce->Data = pData + 6;
    return 1;
}

ULONG Light_pos_set2(SCE_TASK* pSce)
{
    UCHAR* pData;    // script record being decoded (pSce->Data)
    UCHAR Axis;    // light axis selector (record +3)
    SHORT (*pPos_work)[3];    // light position triple being edited

    pData = pSce->Data;
    pPos_work = (G.pRoom)->pLight[pData[1]].Pos + pData[2];
    Axis = pData[3];
    switch (Axis)
    {
    case MEMBER_POS_X:
        (*pPos_work)[0] = ((SCE_LIGHT_POS_REC*)pData)->Val;
        break;
    case MEMBER_POS_Y:
        (*pPos_work)[1] = ((SCE_LIGHT_POS_REC*)pData)->Val;
        break;
    case MEMBER_POS_Z:
        (*pPos_work)[2] = ((SCE_LIGHT_POS_REC*)pData)->Val;
        break;
    }
    pSce->Data = pData + 6;
    return 1;
}

ULONG Light_kido_set2(SCE_TASK* pSce)
{
    UCHAR* pData;    // script record being decoded (pSce->Data)

    pData = pSce->Data;
    (G.pRoom)->pLight[pData[2]].L[pData[3]] = ((SCE_LIGHT_KIDO2_REC*)pData)->Val;
    pSce->Data = pData + 6;
    return 1;
}

ULONG Light_color_set2(SCE_TASK* pSce)
{
    UCHAR* pData;    // script record being decoded (pSce->Data)
    UCHAR (*pCol)[3];    // light colour triple being edited

    pData = pSce->Data;
    pCol = (G.pRoom)->pLight[pData[1]].Col + pData[2];
    (*pCol)[0] = pData[3];
    (*pCol)[1] = pData[4];
    (*pCol)[2] = pData[5];
    pSce->Data = pData + 6;
    return 1;
}

ULONG Sce_scr_move(SCE_TASK* pSce)
{
    G.Scrl_y = ((SCE_SCR_MOVE_REC*)pSce->Data)->Scrl_y;
    pSce->Data += 4;
    return 1;
}

ULONG Flr_set(SCE_TASK* pSce)
{
    USHORT* A0;    // floor block, then the flag word being edited
    ULONG D0;    // floor entry number (record +1)

    /*
        the floor block starts with a USHORT count; entries are 12 bytes
        (6 USHORTs) and the flag word edited here is at +10 of the entry,
        i.e. +12 bytes from the block start for entry 0. the double negation
        in the address expression is a code-generation form.
    */
    A0 = (USHORT*)(G.pRoom)->pFloor;
    D0 = pSce->Data[1];
    if (D0 < *A0)
    {
        A0 = (USHORT*)(-(-((ULONG)A0 + D0 * 12) - 12));
        if (pSce->Data[2] == 1)
        {
            *A0 &= ~0x80;
        }
        else
        {
            *A0 |= 0x80;
        }
    }
    pSce->Data += 3;
    return 1;
}

ULONG Movie_on(SCE_TASK* pSce)
{
    /*
        Init_movie_work is called as if it returned a value, even though
        MOVIE.H declares it VOID; the call goes through a ULONG-returning
        cast here, and the result is not used.
    */
    ((ULONG (*)(ULONG))Init_movie_work)((UINT)pSce->Data[1]);
    pSce->Data += 2;
    return 1;
}

ULONG Splc_ret(SCE_TASK* pSce)
{
    ENEMY_WORK* pEw;    // the task's work

    pEw = pSce->pWork;
    *(UINT*)&pEw->Routine_0 = 0x1; // Routine_0 1, Routine_1 0, Routine_2 0, Routine_3 0, as one word store
    pEw->pEnemy_neck = &G.Player.Be_flg;
    pEw->Neck_flg = 0;
    pEw->Type = (pEw->Type & 0xAFFF) | 0x400;
    G.Status_flg |= STAT_SUB_PLAYER;
    // Life is written before Max_life
    pEw->Life = G.SaveData.Dummy[0];
    pEw->Max_life = 200;
    if ((pEw->Id == 0x45) || (pEw->Id == 0x4F))
    {
        *(USHORT*)&pEw->Free[2] &= 0xDFFF;
    }
    pSce->Data++;
    return 1;
}

ULONG Splc_sce(SCE_TASK* pSce)
{
    ENEMY_WORK* pEw;    // the task's work

    pEw = pSce->pWork;
    *(UINT*)&pEw->Routine_0 = 0x604; // Routine_0 4, Routine_1 6, Routine_2 0, Routine_3 0, as one word store
    pEw->Neck_flg = NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH | NECK_FLG_SCE_SPEED;
    pEw->pEnemy_neck = &pEw->Be_flg;
    pEw->Type = (pEw->Type | 0x5000) & 0xFBFF;
    G.Status_flg &= ~STAT_SUB_PLAYER;
    pEw->Life = -1;
    pEw->Max_life = -1;
    pSce->Data++;
    return 1;
}

ULONG Evt_next2(SCE_TASK* pSce)
{
    G.SaveData.Dummy1[1] = 0;
    G.SaveData.Dummy[0] = 200;
    G.pEnemy[1]->Life = 200;
    G.pEnemy[1]->Max_life = 200;
    pSce->Data++;
    return 1;
}

ULONG Mirror_set(SCE_TASK* pSce)
{
    G.Status_flg |= STAT_MIRROR_MATRIX;
    G.Mirror_flg = pSce->Data[1];
    G.Mirror_pos = ((SCE_MIRROR_REC*)pSce->Data)->Mirror_pos;
    G.Mirror_min = ((SCE_MIRROR_REC*)pSce->Data)->Mirror_min;
    G.Mirror_max = ((SCE_MIRROR_REC*)pSce->Data)->Mirror_max;
    pSce->Data += 8;
    return 1;
}

ULONG Sce_parts_bomb(SCE_TASK* pSce)
{
    SCE_PARTS_BOMB_REC* pData;    // script record being decoded (pSce->Data)
    PARTS_W* pP_ptr;    // body part being set up
    UINT Rgb;    // polygon colour packed as r | g << 8 | b << 16

    pData = (SCE_PARTS_BOMB_REC*)pSce->Data;
    pP_ptr = pSce->pWork->pSin_parts_ptr + pData->Unk_02;
    pP_ptr->Be_flg |= 0x4A;
    Rgb = pData->Unk_03;
    Rgb |= (UINT)pData->Unk_04 << 8;
    Rgb |= (UINT)pData->Unk_05 << 16;
    pP_ptr->Free[4] = 0;
    pP_ptr->Poly_rgb = Rgb;
    pP_ptr->Free[0] = pData->Unk_06;
    pP_ptr->Free[2] = pData->Unk_08;
    pP_ptr->Free[6] = pData->Unk_0a;
    pP_ptr->Free[1] = pData->Unk_0c;
    pP_ptr->Free[3] = pData->Unk_0e;
    pSce->Data += sizeof(SCE_PARTS_BOMB_REC);
    return 1;
}

ULONG Sce_parts_down(SCE_TASK* pSce)
{
    UCHAR* pData;    // script record being decoded (pSce->Data)
    PARTS_W* pP_ptr;    // body part being set up

    pData = pSce->Data;
    pP_ptr = pSce->pWork->pSin_parts_ptr + pData[1];
    pP_ptr->Timer3 = 0;
    pP_ptr->Be_flg |= 0x1062;
    pP_ptr->Old_x = ((SCE_PARTS_DOWN_REC*)pData)->Old_x;
    pP_ptr->Old_z = ((SCE_PARTS_DOWN_REC*)pData)->Old_z;
    pP_ptr->Old_y = ((SCE_PARTS_DOWN_REC*)pData)->Old_y;
    pP_ptr->Timer1 = (CHAR)((SCE_PARTS_DOWN_REC*)pData)->Timer1;
    pP_ptr->Old_x2 = ((SCE_PARTS_DOWN_REC*)pData)->Old_x2;
    pP_ptr->Old_y2 = ((SCE_PARTS_DOWN_REC*)pData)->Old_y2;
    pP_ptr->Old_z2 = ((SCE_PARTS_DOWN_REC*)pData)->Old_z2;
    pSce->Data += 0x10;
    return 1;
}

ULONG Col_chg_set(SCE_TASK* pSce)
{
    CC_PARTS_WORK* pCcp;    // colour-change slot owned by this work
    ULONG D0;    // number of active colour-change slots
    ULONG i;    // loop counter
    UCHAR* pData;    // script record being decoded (pSce->Data)

    D0 = Cc_work.Ccol_no;
    for (i = 0; i < D0; i++)
    {
        pCcp = &Cc_work.Cc_parts[i];
        if ((ENEMY_WORK*)pCcp->pOm == pSce->pWork)
            goto step;
    }
    goto end;
step:
    pData = pSce->Data;
    pCcp->Cc_ctr = pData[1] | (pCcp->Cc_ctr & 0xC0);
    pCcp->Cc_cnt = pData[2];
    pCcp->Cc_wait = pData[3];
    pCcp->Cc_num = pData[4];
end:
    pSce->Data += 5;
    return 1;
}

ULONG Plc_heal(SCE_TASK* pSce)
{
    pSce->Data++;
    G.Player.Poison_timer = 0;
    G.Player.Poison_down = 0;
    G.Player.Life = G.Player.Max_life;
    return 1;
}

ULONG St_map_hint(SCE_TASK* pSce)
{
    St.St_type = 4;
    Game.Doordemo_flg = DOORDEMO_FADE_OUT;
    Game.Stop_bak = G.Stop_flg;
    G.Status_flg |= STAT_STATUS_SCREEN;
    St.dm00 = pSce->Data[1];
    pSce->Data += 2;
    return 1;
}

ULONG Sce_em_pos_ck(SCE_TASK* pSce)
{
    UCHAR* pData;    // script record being decoded (pSce->Data)
    ENEMY_WORK** ppEm1;    // slot of the first work
    ENEMY_WORK** ppEm2;    // slot of the second work
    VECTOR Vec1;    // position of the first work
    VECTOR Vec2;    // position of the second work
    ULONG Res;    // Sca_ck_line result (0 when nothing blocks the line)

    pData = pSce->Data;
    ppEm1 = &G.pEnemy[pData[1]];
    ppEm2 = &G.pEnemy[pData[2]];
    Vec1.vx = (*ppEm1)->Pos_x;
    Vec1.vy = (*ppEm1)->Pos_y;
    Vec1.vz = (*ppEm1)->Pos_z;
    Vec2.vx = (*ppEm2)->Pos_x;
    Vec2.vy = (*ppEm2)->Pos_y;
    Vec2.vz = (*ppEm2)->Pos_z;
    pSce->Data = pSce->Data + 6;
    Res = Sca_ck_line(&Vec1, &Vec2, ((SCE_EM_POS_REC*)pData)->Att, pData[3]);
    return (Res == 0);
}

ULONG Poison_ck(SCE_TASK* pSce)
{
    pSce->Data++;
    return (G.Player.Poison_timer != 0);
}

ULONG Poison_clr(SCE_TASK* pSce)
{
    *(UINT*)&G.Player.Routine_0 = 0x1; // Routine_0 1, Routine_1 0, Routine_2 0, Routine_3 0, as one word store
    pSce->Data++;
    G.Player.Poison_timer = 0;
    G.Player.Poison_down = 0;
    return 1;
}

ULONG Vib_set0(SCE_TASK* pSce)
{
    /*
        Pad_vib_set0 is called as if it returned a value (as if no VOID
        prototype were in scope); it actually returns nothing, so the
        value is unused here.
    */
    ((INT (*)(LONG, LONG))Pad_vib_set0)(((SCE_VIB_REC*)pSce->Data)->Time, ((SCE_VIB_REC*)pSce->Data)->Attr);
    pSce->Data += 6;
    return 1;
}

ULONG Vib_set1(SCE_TASK* pSce)
{
    UCHAR* pData;    // script record being decoded (pSce->Data)

    pData = pSce->Data;
    /*
        Pad_vib_set1 is VOID but is called through a value-returning function
        type; the value is not used. the power is record byte 1.
    */
    ((UCHAR (*)(LONG, LONG, LONG))Pad_vib_set1)(((SCE_VIB_REC*)pData)->Time, pData[1], ((SCE_VIB_REC*)pData)->Attr);
    pSce->Data += 6;
    return 1;
}

ULONG Vib_fade_set(SCE_TASK* pSce)
{
    UCHAR* pData;    // script record being decoded (pSce->Data)

    pData = pSce->Data;
    /*
        Pad_vib_fade_set is treated as a value-returning call here, even
        though PAD.H declares it VOID and it never sets a return value;
        the value is discarded.
    */
    ((LONG (*)(LONG, LONG, LONG, LONG))Pad_vib_fade_set)(((SCE_VIB_FADE_REC*)pData)->Time, pData[2], pData[3], ((SCE_VIB_FADE_REC*)pData)->Attr);
    pSce->Data += 8;
    return 1;
}
