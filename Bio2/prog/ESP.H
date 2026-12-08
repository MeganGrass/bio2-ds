/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\ESP.H
 */

#ifndef ESP_H
#define ESP_H

#include "DEF\TYPES.H"
#include "DEF\MEM_MAP.H"

// move-sequence entry (24 bytes); overlays ESP_WORK offsets 0x00..0x17
struct MSEQUENCE
{
    UCHAR Routine0;      // 0x00
    UCHAR Routine1;      // 0x01
    UCHAR Free0;         // 0x02
    UCHAR Free1;         // 0x03
    USHORT Transx;       // 0x04
    USHORT Transy;       // 0x06
    SCHAR Add_x;         // 0x08
    SCHAR Add_y;         // 0x09
    SCHAR Add_z;         // 0x0A
    UCHAR Free2;         // 0x0B
    SHORT Speed_x;       // 0x0C
    SHORT Speed_y;       // 0x0E
    SHORT Speed_z;       // 0x10
    USHORT Free3;        // 0x12
    USHORT Free4;        // 0x14
    USHORT Free5;        // 0x16
};

// animation frame entry (8 bytes). Time at +2 is the frame duration; Time 0xFF jumps to frame pGp, and
// Time 0 with pGp 0 ends the effect (Time 0 with another pGp leaves Anm_time wrapped to 0xFF; see Esp_pos)
struct SSEQUENCE
{
    UCHAR pGp;    // 0x00
    UCHAR nSpr;   // 0x01
    UCHAR Time;   // 0x02
    UCHAR Twh;    // 0x03
    SHORT Hotx;   // 0x04
    SHORT Hoty;   // 0x06
};

struct ESP_WORK
{
    UCHAR Routine0;        // 0x00
    UCHAR Routine1;        // 0x01
    UCHAR Free0;           // 0x02 - per-routine scratch: animation frame, routine index, counter or state
    UCHAR Free1;           // 0x03 - per-routine scratch: timer, counter or routine index
    USHORT Transx;         // 0x04
    USHORT Transy;         // 0x06
    SCHAR Add_x;           // 0x08
    SCHAR Add_y;           // 0x09
    SCHAR Add_z;           // 0x0A
    UCHAR Free2;           // 0x0B
    SHORT Speed_x;         // 0x0C
    SHORT Speed_y;         // 0x0E
    SHORT Speed_z;         // 0x10
    USHORT Free3;          // 0x12
    USHORT Free4;          // 0x14 - per-routine scratch; some routines use the word at 0x14..0x17 as the ground height, see ESP_GROUND_Y() in ESP_R.H
    USHORT Free5;          // 0x16
    USHORT Be_flg;         // 0x18
    UCHAR Wk_no;           // 0x1A
    SCHAR Padd0;           // 0x1B
    UCHAR Id;              // 0x1C
    UCHAR Id2;             // 0x1D
    UCHAR Type;            // 0x1E
    UCHAR Mov_cnt;         // 0x1F
    UCHAR Anm_time;        // 0x20
    UCHAR Anm_cnt;         // 0x21
    SHORT DirY;            // 0x22
    SHORT Mov_x;           // 0x24
    SHORT Mov_y;           // 0x26
    SHORT Mov_z;           // 0x28
    USHORT Tpage;          // 0x2A
    SHORT Hot_x;           // 0x2C
    SHORT Hot_y;           // 0x2E
    SHORT Hot_z;           // 0x30
    USHORT Clut;           // 0x32
    SHORT Pos_x;           // 0x34
    SHORT Pos_y;           // 0x36
    SHORT Pos_z;           // 0x38
    USHORT Mag;            // 0x3A
    SHORT Old_x;           // 0x3C
    SHORT Old_y;           // 0x3E
    SHORT Old_z;           // 0x40
    SHORT Padd1;           // 0x42
    SHORT Cdir_x;          // 0x44
    SHORT Cdir_y;          // 0x46
    SHORT Cdir_z;          // 0x48
    SHORT Padd2;           // 0x4A
    SHORT m[3][3];         // 0x4C
    SHORT Padd3;           // 0x5E
    LONG t[3];             // 0x60
    MATRIX* pMat;          // 0x6C
    SSEQUENCE* pAnmseq;    // 0x70
    SPRITEGp* pSprg;       // 0x74
    MSEQUENCE* pMoveseq;   // 0x78
};

struct tagSPRITEGp
{
    UCHAR U;        // sprite texture U coordinate
    UCHAR V;        // sprite texture V coordinate
    SCHAR Ofsx;     // X offset from the hotspot
    SCHAR Ofsy;     // Y offset from the hotspot
};

// ESP data block header: the first words of a pEspdt[] entry, read as ULONG words so the struct starts at the
// entry address. Clut (+4) and Tpage (+6) are the values Esp_call* copy into ESP_WORK.Clut/Tpage. Anmseq[0] starts
// at +8, so its Time byte is at +10, which Esp_call* copies into ESP_WORK.Anm_time. Ndat 8-byte animation entries
// are followed by Unk_02 4-byte SPRITEGp entries, and then by the move table.
typedef struct
{
    USHORT Ndat;           // number of animation entries
    USHORT Unk_02;         // number of sprite group (SPRITEGp) entries after them
    USHORT Clut;           // copied into ESP_WORK.Clut
    USHORT Tpage;          // copied into ESP_WORK.Tpage
    SSEQUENCE Anmseq[1];   // Anmseq[0].Time copied into ESP_WORK.Anm_time
} ESP_DATA_HDR;

// the part of ESP_WORK after the MSEQUENCE (from Be_flg on); assigning it copies the 0x64 bytes as one block,
// which is how a child slot is made from its parent
typedef struct
{
    ULONG w[(sizeof(ESP_WORK) - sizeof(MSEQUENCE)) / 4];   // raw words of the body
} ESP_BODY_W;

extern ESP_WORK* pESP;         // currently dispatched effect slot
extern ESP_WORK Esp[96];       // effect sprite slot pool
extern CODE_PTR Esp_tblj[96];  // per-routine-index dispatch table

// ESP_PM_MATW/VRES/TMP (used by Esp_pos_matrix; Gun_light_set also uses TMP) sit in the PS1 ScratchPad: matw at 0x1F800000, vres at 0x1F800020, tmp at 0x1F80002C.
#define ESP_PM_MATW ((MATRIX*)(SCRATCHPAD + 0x00))
#define ESP_PM_VRES ((VECTOR*)(SCRATCHPAD + 0x20))
#define ESP_PM_TMP  ((SVECTOR*)(SCRATCHPAD + 0x2C))

// first argument of Esp_call*: effect id, type byte and the value stored in ESP_WORK.Mag
#define ESP_ID_SHIFT        24
#define ESP_TYPE_SHIFT      16
#define ESP_BIT(id, type, mag)  (((id) << ESP_ID_SHIFT) | ((type) << ESP_TYPE_SHIFT) | (mag))

// type byte (ESP_WORK.Type): the move table of the effect in the low 3 bits, above them the CLUT number
// (each step adds 0x40 to the effect's CLUT)
#define ESP_TYPE_CLUT_SHIFT 3
#define ESP_TYPE_MOVE       0x07
#define ESP_TYPE_CLUT       0xF8
#define ESP_TYPE(move, clut)    (((clut) << ESP_TYPE_CLUT_SHIFT) + (move))

/*
    clears Be_flg of all effect slots and resets the id and table arrays, reads
    CORE00.ESP and registers its effects in Espid[0..7]; no return value is set
 */
UCHAR Esp_init_C(VOID);

/*
    clears Be_flg of all effect slots, unregisters the previous room effects and,
    when the current room has effect data, registers it and loads its textures;
    no return value is set, and the only caller discards it
 */
UCHAR Esp_init_R(VOID);

/*
    reads up to 8 effect ids from ptr8 (stopping at 0xFF) into Espid[type..]
    and points pEspdt/pEspmv of each id at its data block and move table;
    the block offsets are read backwards from ptr32 and added to addr.
    returns the count loaded
 */
UCHAR Esp_data_set0(UCHAR* ptr8, ULONG* ptr32, ULONG addr, ULONG type);

#ifdef _ESP_C_

/*
    loads the room effect TIMs (offsets read backwards from plong, relative
    to ptr) into VRAM, stores each CLUT and the low byte of the texture page
    in the effect's data header and adds the VRAM y to its sprite group V
 */
static VOID Esp_data_set1(ULONG* plong, ULONG* ptr);

#endif      // _ESP_C_

/*
    spawns an effect with Be_flg 0xA003, one slot per move group of the
    selected type; bit = ESP_BIT(id, type, mag). returns the first slot,
    0xFF when no slot is free, or 0xFE when the pool runs out for a later group
 */
UCHAR Esp_call(ULONG bit, LONG dir_y, MATRIX* pmat, SVECTOR* svec);

/*
    Esp_call plus Cdir_x/y/z taken from dsv
 */
UCHAR Esp_call3D(ULONG bit, LONG dir_y, MATRIX* pmat, SVECTOR* svec, SVECTOR* dsv);

/*
    Esp_call3D with DirY / Id2 packed in dir_y_id2 (DirY high 16 bits, Id2 low 8 bits)
 */
UCHAR Esp_call3D2(ULONG bit, ULONG dir_y_id2, MATRIX* pmat, SVECTOR* svec, SVECTOR* dsv);

/*
    Esp_call with DirY / Id2 packed in dir_y_id2 (DirY high 16 bits, Id2 low 8 bits)
 */
UCHAR Esp_call2(ULONG bit, ULONG dir_y_id2, MATRIX* pmat, SVECTOR* svec);

/*
    Esp_call with Be_flg 0x4000: Esp_move changes it to 0xA003 and runs
    Routine0 in its second pass
 */
UCHAR Esp_call3(ULONG bit, LONG dir_y, MATRIX* pmat, SVECTOR* svec);

/*
    kill all ESP slots matching id, tp (and pmat, unless it is NULL); no
    return value is set, and the callers discard it
 */
UCHAR Esp_kill(UCHAR id, UCHAR tp, MATRIX* pmat);

/*
    kill all ESP slots whose Id2 byte equals id2; no return value is
    set, and the callers discard it
 */
UCHAR Esp_kill2(ULONG id2);

/*
    clear every ESP slot except those with Id 0, or with Id 5 and Type ESP_TYPE(2, 0) or ESP_TYPE(3, 0)
 */
VOID Esp_die(VOID);

/*
    clear Routine0/Routine1/Be_flg of all 96 slots
 */
VOID Esp_kill_all(VOID);

/*
    set Routine0 for all ESP slots matching id, tp (and optionally pmat);
    no return value is set, and the callers discard it
 */
UCHAR Esp_ctrl(UCHAR id, UCHAR tp, USHORT rtn, MATRIX* pmat);

/*
    set Routine0 for a single ESP slot by work-number index; returns
    wk_no * sizeof(ESP_WORK), untruncated, which no caller in the project
    uses
 */
ULONG Esp_ctrl2(USHORT wk_no, USHORT rtn);

/*
    set Transx = magx and Free2 = low byte of sinx on all slots matching id,
    tp (and pmat, unless it is NULL); returns 0, the finished loop test
 */
UCHAR Esp_ctrl3(UCHAR id, UCHAR tp, USHORT magx, USHORT sinx, MATRIX* pmat);

/*
    set Transy = magy and Free3 = siny on all slots matching id, tp (and
    pmat, unless it is NULL); returns 0, the finished loop test
 */
UCHAR Esp_ctrl4(UCHAR id, UCHAR tp, USHORT magy, USHORT siny, MATRIX* pmat);

/*
    per-frame ESP update: first runs Routine0 of slots with Be_flg bit 15 (a
    slot whose parent slot Wk_no, if not 0, is dead is cleared first, and the
    call then goes to routine 0), then, slot by slot, starts bit 14 slots and
    runs Esp_pos on bit 15 slots, including the ones just started. with
    STOP_ESP_FX set only Ids 0x15, 0x16, 0x1A, 0x1C, 0x28 run, plus
    Id 1 in the first pass
 */
VOID Esp_move(VOID);

/*
    updates the current pESP slot (Run_rtn0 != 0 runs Routine0 first): places
    it, runs Routine1, then integrates motion (Be_flg bit 1) and steps the
    animation (Be_flg bit 0)
 */
VOID Esp_pos(LONG Run_rtn0);

/*
    copies *pMat into the slot matrix when Be_flg & 0x800, saves Pos to Old and
    computes Pos through the GTE: with Be_flg & 0x400, m * (Hot + Mov) + t;
    otherwise (Mov rotated about Y by DirY) + m * Hot + t
 */
VOID Esp_pos_matrix(VOID);

#endif // ESP_H
