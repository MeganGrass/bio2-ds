/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\ESP.H
 */

#ifndef ESP_H
#define ESP_H

#include "DEF\TYPES.H"

#if defined(_MSC_VER)
#pragma pack(push, 1)
#endif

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

// animation frame entry (8 bytes); Time is at +2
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
    UCHAR Free0;           // 0x02 - frame/step counter; see Esp_01..Esp_22
    UCHAR Free1;           // 0x03 - timer / step counter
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
    USHORT Free4;          // 0x14 - low half; the 4-byte word at 0x14..0x17 is the ground height, see ESP_GROUND_Y() in ESP_R.H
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

#if defined(_MSC_VER)
#pragma pack(pop)
#endif

// ESP_PM_MATW/VRES/TMP (used by Esp_pos_matrix) sit in the PS1 ScratchPad: matw at 0x1F800000, vres at 0x1F800020, tmp at 0x1F80002C.
#define ESP_PM_MATW ((MATRIX*)(ScratchPad + 0x00))
#define ESP_PM_VRES ((VECTOR*)(ScratchPad + 0x20))
#define ESP_PM_TMP  ((SVECTOR*)(ScratchPad + 0x2C))

extern ESP_WORK* pESP;         // currently dispatched effect slot
extern UCHAR Espid[16];        // loaded effect-data IDs (0xFF = unused)
extern ULONG* pEspdt[64];      // per-ID effect data-table pointers
extern ULONG* pEspmv[64];      // per-ID effect move-table pointers
extern ESP_WORK Esp[96];       // effect sprite slot pool
extern VOID* Esp_tblj[96];     // per-routine-index dispatch table

/*
    load ESP data table entries starting at ptr8/ptr32 into pEspdt/pEspmv,
    numbering them from type; returns the count loaded
 */
extern UCHAR Esp_data_set0(UCHAR* ptr8, ULONG* ptr32, ULONG addr, ULONG type);

/*
    load TIM textures for ESP sprites into VRAM, patching each entry's clut/tpage
 */
static VOID Esp_data_set1(ULONG* plong, ULONG* ptr);

/*
    initialise the ESP system from the core (CORE00.ESP) CD file
 */
extern UCHAR Esp_init_C(VOID);

/*
    initialise the ESP system from the current room's data
 */
extern UCHAR Esp_init_R(VOID);

/*
    spawn an effect with Be_flg 0xA003; bit = Id << 24 | Type << 16 | Mag
 */
extern UCHAR Esp_call(ULONG bit, LONG dir_y, MATRIX* pmat, SVECTOR* svec);

/*
    spawn an effect with Be_flg 0x4000
 */
extern UCHAR Esp_call3(ULONG bit, LONG dir_y, MATRIX* pmat, SVECTOR* svec);

/*
    Esp_call with DirY / Id2 packed in dir_y_id2 (DirY high 16 bits, Id2 low 8 bits)
 */
extern UCHAR Esp_call2(ULONG bit, ULONG dir_y_id2, MATRIX* pmat, SVECTOR* svec);

/*
    Esp_call plus Cdir_x/y/z taken from dsv
 */
extern UCHAR Esp_call3D(ULONG bit, LONG dir_y, MATRIX* pmat, SVECTOR* svec, SVECTOR* dsv);

/*
    Esp_call3D with DirY / Id2 packed in dir_y_id2 (DirY high 16 bits, Id2 low 8 bits)
 */
extern UCHAR Esp_call3D2(ULONG bit, ULONG dir_y_id2, MATRIX* pmat, SVECTOR* svec, SVECTOR* dsv);

/*
    kill all ESP slots matching id, tp (and optionally pmat)
 */
extern UCHAR Esp_kill(UCHAR id, UCHAR tp, MATRIX* pmat);

/*
    kill all ESP slots whose ID byte matches id2
 */
extern UCHAR Esp_kill2(ULONG id2);

/*
    clear Routine0/Routine1/Be_flg of all 96 slots
 */
extern VOID Esp_kill_all(VOID);

/*
    kill all active ESP slots that are not in a "dying" state
 */
extern VOID Esp_die(VOID);

/*
    set Routine0 for all ESP slots matching id, tp (and optionally pmat)
 */
extern UCHAR Esp_ctrl(UCHAR id, UCHAR tp, USHORT rtn, MATRIX* pmat);

/*
    set Routine0 for a single ESP slot by work-number index
 */
extern ULONG Esp_ctrl2(USHORT wk_no, USHORT rtn);

/*
    set Transx/Free2 (X magnitude/sine) for all matching ESP slots
 */
extern UCHAR Esp_ctrl3(UCHAR id, UCHAR tp, USHORT magx, USHORT sinx, MATRIX* pmat);

/*
    set Transy/Free3 (Y magnitude/sine) for all matching ESP slots
 */
extern UCHAR Esp_ctrl4(UCHAR id, UCHAR tp, USHORT magy, USHORT siny, MATRIX* pmat);

/*
    per-frame ESP update: tick all active slots via Esp_tblj dispatch, respecting
    G.Stop_flg to restrict which types are updated when the game is paused
 */
extern VOID Esp_move(VOID);

/*
    update position/frame for the current pESP slot; Run_rtn0 != 0 runs Routine0 first
 */
extern VOID Esp_pos(LONG Run_rtn0);

/*
    copy pMat into the slot matrix when Be_flg & 0x800, place the effect from
    Mov/Hot/t[] through the GTE (Be_flg & 0x400 selects the unrotated branch,
    otherwise the identity matrix is rotated by DirY), and save Pos to Old
 */
extern VOID Esp_pos_matrix(VOID);

#endif // ESP_H
