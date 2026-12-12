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

#include "TYPES.H"

#include "MEM_MAP.H"

#define ESP_BE_ANIM         0x0001  // ESP_WORK.Be_flg: Esp_pos steps the animation
#define ESP_BE_MOVE         0x0002  // Esp_pos adds Speed to Mov and Add to Speed
#define ESP_BE_HIT          0x0080  // set by Esp_0f on a hit or when its timer ends; tested by Esp_30/31
#define ESP_BE_ROT3D        0x0200  // drawn as a quad rotated by Cdir (Esp_trans_3d)
#define ESP_BE_LOCAL        0x0400  // Pos = m * (Hot + Mov) + t, else Mov turned by DirY + m * Hot + t
#define ESP_BE_FOLLOW       0x0800  // *pMat is copied to m/t every frame
#define ESP_BE_SEMI         0x1000  // drawn semi-transparent
#define ESP_BE_DISP         0x2000  // drawn (together with ESP_BE_ACTIVE)
#define ESP_BE_PENDING      0x4000  // set by Esp_call3; Esp_move turns it into ESP_BE_SPAWN
#define ESP_BE_ACTIVE       0x8000  // routines and Esp_pos run

#define ESP_BE_FREE         0                                   // Be_flg: free slot
#define ESP_BE_RUN          (ESP_BE_MOVE | ESP_BE_ANIM)         // moves and animates
#define ESP_BE_DRAW         (ESP_BE_ACTIVE | ESP_BE_DISP)       // runs and is drawn
#define ESP_BE_SPAWN        (ESP_BE_DRAW | ESP_BE_RUN)          // set by Esp_call/call2/call3D/call3D2

#define ESP_RTN_NONE        0x00    // Routine0/Routine1 (also indices in Free0/Free1), ESP_RTN_nn runs Esp_nn: Esp_00, does nothing
#define ESP_RTN_01          0x01    // Esp_01
#define ESP_RTN_05          0x05    // Esp_05
#define ESP_RTN_0F          0x0F    // Esp_0f
#define ESP_RTN_13          0x13    // Esp_13
#define ESP_RTN_16          0x16    // Esp_16
#define ESP_RTN_1C          0x1C    // Esp_1c
#define ESP_RTN_1D          0x1D    // Esp_1d
#define ESP_RTN_23          0x23    // Esp_23
#define ESP_RTN_2A          0x2A    // Esp_2a
#define ESP_RTN_2F          0x2F    // Esp_2f
#define ESP_RTN_30          0x30    // Esp_30
#define ESP_RTN_31          0x31    // Esp_31
#define ESP_RTN_35          0x35    // Esp_35
#define ESP_RTN_38          0x38    // Esp_38
#define ESP_RTN_39          0x39    // Esp_39
#define ESP_RTN_3A          0x3A    // Esp_3a
#define ESP_RTN_40          0x40    // Esp_40
#define ESP_RTN_44          0x44    // Esp_44
#define ESP_RTN_54          0x54    // Esp_54
#define ESP_RTN_55          0x55    // Esp_55

#define ESP_RTN_WORD(p) (*(ULONG*)&(p)->Routine0)   // Routine0, Routine1, Free0 and Free1 as one ULONG

#define ESP_FLASH_START     0       // Esp_0e state (Free0): sound, hit test, sparks, screen fade on
#define ESP_FLASH_STEP1     1       // fade brightness step
#define ESP_FLASH_STEP2     2       // fade brightness step
#define ESP_FLASH_OFF       3       // fade off
#define ESP_FLASH_RESTART   4       // fade on again
#define ESP_FLASH_STEP5     5       // fade brightness step
#define ESP_FLASH_END       6       // fade off, slot freed
#define ESP_FLASH_DONE      7       // does nothing

#define ESP_STEP_START      0       // Esp_2f/30/31 (Free3) and Esp_52 (Free0) step
#define ESP_STEP_1          1       // Esp_30 frees the slot here
#define ESP_STEP_2          2
#define ESP_STEP_3          3
#define ESP_STEP_END        4

#define ESP_BOUNCE_WAIT     0       // Esp_22 state (Free3): waiting for Speed_y < 1
#define ESP_BOUNCE_ARMED    1       // waiting for Speed_y < Padd2, then bounce

#define ESP_COPY_ONCE       0       // Esp_0c (Free2): one copy at frame Free0; any other value counts copies in Padd0

#define ESP_BLAST_RAISED    0xFF    // Esp_2f/31 (Free2): Pos_y moves up as the blast steps; Esp_31 also leaves Add_x 0

#define ESP_SPRAY_INIT      0       // Esp_45 (Free0): first call, sets Be_flg and Free1
#define ESP_SPRAY_RUN       1       // running

#define ESP_SHOT_FLYING     0       // Esp_46 (Free1): tests water, enemies and ground
#define ESP_SHOT_HIT        1       // after contact

#define ESP_WK_ROOT         0       // ESP_WORK.Wk_no: no parent (parent slots are 1..95)

#define ESP_ID_BLOOD        0x00    // ESP_WORK.Id (0..7 come from CORE00.ESP, the rest from the room): enemy blood; survives Esp_die
#define ESP_ID_GUNFIRE      0x01    // runs under STOP_ESP in the first pass of Esp_move
#define ESP_ID_02           0x02    // killed by EM2B
#define ESP_ID_03           0x03    // killed by EM2B
#define ESP_ID_FIRE         0x05    // flames; ESP_TYPE(2, 0) and ESP_TYPE(3, 0) survive Esp_die
#define ESP_ID_15           0x15    // runs under STOP_ESP
#define ESP_ID_16           0x16    // runs under STOP_ESP
#define ESP_ID_SPLASH       0x1A    // spawned where an effect meets water; runs under STOP_ESP
#define ESP_ID_DROP         0x1C    // runs under STOP_ESP
#define ESP_ID_SPIT         0x1D    // enemy spit; Esp_05 still runs Free0 after the water kill
#define ESP_ID_28           0x28    // runs under STOP_ESP

#define ESP_ID2_NONE        0       // ESP_WORK.Id2: no group
#define ESP_ID2_EM2B_SHOT1  0x80    // EM2B launcher shot effects, killed at the next cut
#define ESP_ID2_EM2B_SHOT2  0x81    // EM2B launcher shot effect
#define ESP_ID2_EM2B_SHOT3  0x82    // EM2B launcher shot effect
#define ESP_ID2_EM2B_FLAME  0x90    // EM2B flame, + flame index

#define EspMat              ((MATRIX*)(SCRATCHPAD + 0x00))      // 0x1F800000: Esp_pos_matrix work area, rotation matrix applied to the movement
#define EspPos              ((VECTOR*)(SCRATCHPAD + 0x20))      // 0x1F800020: rotated vector read back from the GTE
#define EspOfs              ((SVECTOR*)(SCRATCHPAD + 0x2C))     // 0x1F80002C: hot spot plus movement, fed to the GTE (also used by Gun_light_set)

#define EspData(pData)      ((ESP_DATA_HDR*)(pData))            // ESP_DATA_HDR view of a pEspdt[] entry

#define ESP_ID_SHIFT        24      // Esp_call* bit argument: id in the top byte
#define ESP_TYPE_SHIFT      16      // type byte below the id, Mag in the low 16 bits
#define ESP_BIT(id, type, mag)  (((id) << ESP_ID_SHIFT) | ((type) << ESP_TYPE_SHIFT) | (mag))   // Esp_call* bit argument

#define ESP_TYPE_CLUT_SHIFT 3       // ESP_WORK.Type: move table in the low 3 bits, CLUT number above (each step adds 0x40 to the CLUT)
#define ESP_TYPE_MOVE       0x07    // move table mask
#define ESP_TYPE_CLUT       0xF8    // CLUT number mask

#define ESP_TYPE(move, clut)    (((clut) << ESP_TYPE_CLUT_SHIFT) + (move))   // type byte from a move table number and a CLUT number

#define ESP_TYPE_POISON     ESP_TYPE(0, 1)      // type bit tested by Esp_20/38 to poison on a hit (also the low CLUT bit)

#define ESP_DIR_SHIFT       16      // dir_y_id2 argument of Esp_call2/Esp_call3D2: DirY in the high 16 bits
#define ESP_DIR_ID2(dir_y, id2)  (((ULONG)(dir_y) << ESP_DIR_SHIFT) | (id2))   // dir_y_id2 from DirY and Id2 (low 8 bits)

#define EspCall(id, move, clut, mag, dir_y, pmat, svec) \
    Esp_call(ESP_BIT(id, ESP_TYPE(move, clut), mag), dir_y, pmat, svec)
#define EspCall2(id, move, clut, mag, dir_y_id2, pmat, svec) \
    Esp_call2(ESP_BIT(id, ESP_TYPE(move, clut), mag), dir_y_id2, pmat, svec)
#define EspCall3(id, move, clut, mag, dir_y, pmat, svec) \
    Esp_call3(ESP_BIT(id, ESP_TYPE(move, clut), mag), dir_y, pmat, svec)
#define EspCall3D(id, move, clut, mag, dir_y, pmat, svec, dsv) \
    Esp_call3D(ESP_BIT(id, ESP_TYPE(move, clut), mag), dir_y, pmat, svec, dsv)
#define EspCall3D2(id, move, clut, mag, dir_y_id2, pmat, svec, dsv) \
    Esp_call3D2(ESP_BIT(id, ESP_TYPE(move, clut), mag), dir_y_id2, pmat, svec, dsv)

#define EspCallT(id, type, mag, dir_y, pmat, svec) \
    Esp_call(ESP_BIT(id, type, mag), dir_y, pmat, svec)
#define EspCall2T(id, type, mag, dir_y_id2, pmat, svec) \
    Esp_call2(ESP_BIT(id, type, mag), dir_y_id2, pmat, svec)
#define EspCall3T(id, type, mag, dir_y, pmat, svec) \
    Esp_call3(ESP_BIT(id, type, mag), dir_y, pmat, svec)
#define EspCall3DT(id, type, mag, dir_y, pmat, svec, dsv) \
    Esp_call3D(ESP_BIT(id, type, mag), dir_y, pmat, svec, dsv)
#define EspCall3D2T(id, type, mag, dir_y_id2, pmat, svec, dsv) \
    Esp_call3D2(ESP_BIT(id, type, mag), dir_y_id2, pmat, svec, dsv)

typedef struct MSEQUENCE
{
    UCHAR Routine0;      // 0x00 loads Routine0
    UCHAR Routine1;      // 0x01 loads Routine1
    UCHAR Free0;         // 0x02 loads Free0
    UCHAR Free1;         // 0x03 loads Free1
    USHORT Transx;       // 0x04 loads Transx
    USHORT Transy;       // 0x06 loads Transy
    SCHAR Add_x;         // 0x08 loads Add_x
    SCHAR Add_y;         // 0x09 loads Add_y
    SCHAR Add_z;         // 0x0A loads Add_z
    UCHAR Free2;         // 0x0B loads Free2
    SHORT Speed_x;       // 0x0C loads Speed_x
    SHORT Speed_y;       // 0x0E loads Speed_y
    SHORT Speed_z;       // 0x10 loads Speed_z
    USHORT Free3;        // 0x12 loads Free3
    USHORT Free4;        // 0x14 loads Free4
    USHORT Free5;        // 0x16 loads Free5
} MSEQUENCE;

typedef struct SSEQUENCE
{
    UCHAR pGp;           // 0x00 first sprite group of the frame (SPRITEGp index); jump target when Time is 0xFF
    UCHAR nSpr;          // 0x01 sprite count
    UCHAR Time;          // 0x02 frame duration; 0xFF jumps to frame pGp; 0 with pGp 0 ends the effect
    UCHAR Twh;           // 0x03 sprite size in texels
    SHORT Hotx;          // 0x04 hot spot X (not read)
    SHORT Hoty;          // 0x06 hot spot Y (not read)
} SSEQUENCE;

typedef struct SPRITEGp
{
    UCHAR U;             // texture U coordinate
    UCHAR V;             // texture V coordinate
    SCHAR Ofsx;          // X offset from the hot spot
    SCHAR Ofsy;          // Y offset from the hot spot
} SPRITEGp;

typedef struct ESP_WORK
{
    UCHAR Routine0;        // 0x00 Esp_tblj index (ESP_RTN_*) run each frame by Esp_move
    UCHAR Routine1;        // 0x01 Esp_tblj index (ESP_RTN_*) run by Esp_pos once Pos is computed
    UCHAR Free0;           // 0x02 per-routine scratch: animation frame, routine index, countdown, counter or state
    UCHAR Free1;           // 0x03 per-routine scratch: timer, routine index or flag
    USHORT Transx;         // 0x04 sprite width scale
    USHORT Transy;         // 0x06 sprite height scale
    SCHAR Add_x;           // 0x08 added to Speed_x each frame (ESP_BE_MOVE)
    SCHAR Add_y;           // 0x09 added to Speed_y each frame
    SCHAR Add_z;           // 0x0A added to Speed_z each frame
    UCHAR Free2;           // 0x0B per-routine parameter; Esp_01/02/03 add it to Mov_cnt
    SHORT Speed_x;         // 0x0C added to Mov_x each frame (ESP_BE_MOVE)
    SHORT Speed_y;         // 0x0E added to Mov_y each frame
    SHORT Speed_z;         // 0x10 added to Mov_z each frame
    USHORT Free3;          // 0x12 per-routine scratch: Be_flg value for Esp_01/02/0e, state or counter
    USHORT Free4;          // 0x14 per-routine scratch (Esp_01/02 OR it into Tpage); with Free5 the ESP_GROUND_Y word
    USHORT Free5;          // 0x16 per-routine scratch (Esp_02 random frame range); with Free4 the ESP_GROUND_Y word
    USHORT Be_flg;         // 0x18 ESP_BE_* bits; ESP_BE_FREE marks a free slot
    UCHAR Wk_no;           // 0x1A Esp[] index of the parent slot; ESP_WK_ROOT for the first slot of an effect
    SCHAR Padd0;           // 0x1B 0 at spawn; per-routine counter or routine offset
    UCHAR Id;              // 0x1C effect id (ESP_ID_*); indexes pEspdt/pEspmv
    UCHAR Id2;             // 0x1D group tag for Esp_kill2 (ESP_ID2_*)
    UCHAR Type;            // 0x1E ESP_TYPE(move, clut) byte; its CLUT part is added to Clut at spawn
    UCHAR Mov_cnt;         // 0x1F index of the current entry in pMoveseq
    UCHAR Anm_time;        // 0x20 frames left in the current animation step
    UCHAR Anm_cnt;         // 0x21 current animation step in pAnmseq
    SHORT DirY;            // 0x22 rotation about Y applied to Mov
    SHORT Mov_x;           // 0x24 movement offset, advanced by Speed (ESP_BE_MOVE)
    SHORT Mov_y;           // 0x26 movement offset Y
    SHORT Mov_z;           // 0x28 movement offset Z
    USHORT Tpage;          // 0x2A texture page
    SHORT Hot_x;           // 0x2C hot spot offset X
    SHORT Hot_y;           // 0x2E hot spot offset Y
    SHORT Hot_z;           // 0x30 hot spot offset Z
    USHORT Clut;           // 0x32 CLUT id
    SHORT Pos_x;           // 0x34 position computed by Esp_pos_matrix
    SHORT Pos_y;           // 0x36 position Y
    SHORT Pos_z;           // 0x38 position Z
    USHORT Mag;            // 0x3A size factor, low 16 bits of the Esp_call* bit argument
    SHORT Old_x;           // 0x3C Pos of the previous frame
    SHORT Old_y;           // 0x3E previous Pos Y
    SHORT Old_z;           // 0x40 previous Pos Z
    SHORT Padd1;           // 0x42 1 at spawn; per-routine
    SHORT Cdir_x;          // 0x44 rotation for ESP_BE_ROT3D, from the dsv of Esp_call3D*
    SHORT Cdir_y;          // 0x46 rotation Y
    SHORT Cdir_z;          // 0x48 rotation Z
    SHORT Padd2;           // 0x4A 0 at spawn; per-routine
    SHORT m[3][3];         // 0x4C rotation matrix, with t copied from *pMat at spawn (ESP_BE_FOLLOW: every frame)
    SHORT Padd3;           // 0x5E padding
    LONG t[3];             // 0x60 translation
    MATRIX* pMat;          // 0x6C matrix passed to Esp_call*; Esp_kill and Esp_ctrl match on it
    SSEQUENCE* pAnmseq;    // 0x70 animation frames
    SPRITEGp* pSprg;       // 0x74 sprite groups
    MSEQUENCE* pMoveseq;   // 0x78 move entries of this slot's group
} ESP_WORK;

typedef struct
{
    USHORT Ndat;           // number of animation entries
    USHORT Unk_02;         // number of SPRITEGp entries that follow them (the move table comes after)
    USHORT Clut;           // copied into ESP_WORK.Clut
    USHORT Tpage;          // copied into ESP_WORK.Tpage
    SSEQUENCE Anmseq[1];   // animation entries; Anmseq[0].Time is copied into ESP_WORK.Anm_time
} ESP_DATA_HDR;

typedef struct
{
    ULONG w[(sizeof(ESP_WORK) - sizeof(MSEQUENCE)) / 4];   // ESP_WORK from Be_flg on as words; assigned as one block
} ESP_BODY_W;

extern ESP_WORK* pESP;
extern ESP_WORK Esp[96];
extern CODE_PTR Esp_tblj[96];

/*
    clear all effect slots, load the CORE00.ESP effects into Espid[0..7] and reset the pEspdt/pEspmv tables
    to -1

    returns   not set
 */
UCHAR Esp_init_C(VOID);

/*
    clear all effect slots, unregister the room effects (Espid[8..15]) and, when the current room has
    effect data, register it and load its textures

    returns   not set
 */
UCHAR Esp_init_R(VOID);

/*
    register up to 8 effects: store their ids in Espid[type..] and point pEspdt/pEspmv at each data block
    and move table

    ptr8      effect ids, ended by 0xFF
    ptr32     last word of the offset table; the offset of entry n is read from ptr32[-n]
    addr      base address added to each offset
    type      first Espid index to fill (0 = CORE00.ESP effects, 8 = room effects)
    returns   number of effects registered
 */
UCHAR Esp_data_set0(UCHAR* ptr8, ULONG* ptr32, ULONG addr, ULONG type);

#ifdef _ESP_C_

/*
    load the TIM of each room effect (Espid[8..]) into VRAM and store its CLUT and texture page in the
    effect's data block

    plong     end of the TIM offset table; the offset of TIM n is read from plong[-(n + 1)]
    ptr       base address added to each offset
 */
static VOID Esp_data_set1(ULONG* plong, ULONG* ptr);

#endif      // _ESP_C_

/*
    spawn an effect with Be_flg ESP_BE_SPAWN, one slot per move group of the selected move table

    bit       ESP_BIT(id, type, mag)
    dir_y     initial DirY
    pmat      matrix copied into the slot (m, t) and kept in pMat
    svec      hot spot offset (Hot_x/y/z); NULL = 0
    returns   first slot index; 0xFF when no slot is free, 0xFE when the pool runs out for a later group
 */
UCHAR Esp_call(ULONG bit, LONG dir_y, MATRIX* pmat, SVECTOR* svec);

/*
    as Esp_call, and set Cdir_x/y/z of every slot from dsv

    bit       ESP_BIT(id, type, mag)
    dir_y     initial DirY
    pmat      matrix copied into the slot (m, t) and kept in pMat
    svec      hot spot offset (Hot_x/y/z); NULL = 0
    dsv       Cdir_x/y/z
    returns   as Esp_call
 */
UCHAR Esp_call3D(ULONG bit, LONG dir_y, MATRIX* pmat, SVECTOR* svec, SVECTOR* dsv);

/*
    as Esp_call3D, with DirY and Id2 given in dir_y_id2

    bit         ESP_BIT(id, type, mag)
    dir_y_id2   DirY in the high 16 bits, Id2 in the low 8 bits (ESP_DIR_ID2)
    pmat        matrix copied into the slot (m, t) and kept in pMat
    svec        hot spot offset (Hot_x/y/z); NULL = 0
    dsv         Cdir_x/y/z
    returns     as Esp_call
 */
UCHAR Esp_call3D2(ULONG bit, ULONG dir_y_id2, MATRIX* pmat, SVECTOR* svec, SVECTOR* dsv);

/*
    as Esp_call, with DirY and Id2 given in dir_y_id2

    bit         ESP_BIT(id, type, mag)
    dir_y_id2   DirY in the high 16 bits, Id2 in the low 8 bits (ESP_DIR_ID2)
    pmat        matrix copied into the slot (m, t) and kept in pMat
    svec        hot spot offset (Hot_x/y/z); NULL = 0
    returns     as Esp_call
 */
UCHAR Esp_call2(ULONG bit, ULONG dir_y_id2, MATRIX* pmat, SVECTOR* svec);

/*
    as Esp_call, with Be_flg ESP_BE_PENDING: Esp_move turns it into ESP_BE_SPAWN and runs Routine0 in its
    second pass

    bit       ESP_BIT(id, type, mag)
    dir_y     initial DirY
    pmat      matrix copied into the slot (m, t) and kept in pMat
    svec      hot spot offset (Hot_x/y/z); NULL = 0
    returns   as Esp_call
 */
UCHAR Esp_call3(ULONG bit, LONG dir_y, MATRIX* pmat, SVECTOR* svec);

/*
    free every slot with the given Id and Type (and pMat, unless pmat is NULL), clearing Routine0/1

    id        ESP_WORK.Id to match
    tp        ESP_WORK.Type to match
    pmat      pMat to match; NULL = any
    returns   not set
 */
UCHAR Esp_kill(UCHAR id, UCHAR tp, MATRIX* pmat);

/*
    free every slot whose Id2 equals id2, clearing Routine0/1

    id2       ESP_WORK.Id2 to match
    returns   not set
 */
UCHAR Esp_kill2(ULONG id2);

/*
    free every slot except ESP_ID_BLOOD and ESP_ID_FIRE with Type ESP_TYPE(2, 0) or ESP_TYPE(3, 0)
 */
VOID Esp_die(VOID);

/*
    clear Routine0, Routine1 and Be_flg of all 96 slots
 */
VOID Esp_kill_all(VOID);

/*
    set Routine0 of every slot with the given Id and Type (and pMat, unless pmat is NULL)

    id        ESP_WORK.Id to match
    tp        ESP_WORK.Type to match
    rtn       new Routine0 (ESP_RTN_*)
    pmat      pMat to match; NULL = any
    returns   not set
 */
UCHAR Esp_ctrl(UCHAR id, UCHAR tp, USHORT rtn, MATRIX* pmat);

/*
    set Routine0 of one slot

    wk_no     slot index in Esp[]
    rtn       new Routine0 (ESP_RTN_*)
    returns   wk_no * sizeof(ESP_WORK); no caller uses it
 */
ULONG Esp_ctrl2(USHORT wk_no, USHORT rtn);

/*
    set Transx and Free2 of every slot with the given Id and Type (and pMat, unless pmat is NULL)

    id        ESP_WORK.Id to match
    tp        ESP_WORK.Type to match
    magx      new Transx
    sinx      low byte stored in Free2
    pmat      pMat to match; NULL = any
    returns   always 0 (the loop-continue flag after the last slot)
 */
UCHAR Esp_ctrl3(UCHAR id, UCHAR tp, USHORT magx, USHORT sinx, MATRIX* pmat);

/*
    set Transy and Free3 of every slot with the given Id and Type (and pMat, unless pmat is NULL)

    id        ESP_WORK.Id to match
    tp        ESP_WORK.Type to match
    magy      new Transy
    siny      new Free3
    pmat      pMat to match; NULL = any
    returns   always 0 (the loop-continue flag after the last slot)
 */
UCHAR Esp_ctrl4(UCHAR id, UCHAR tp, USHORT magy, USHORT siny, MATRIX* pmat);

/*
    per-frame update of all slots, in two passes. Pass 1 runs Routine0 of ESP_BE_ACTIVE slots; a slot whose
    parent (Wk_no, unless ESP_WK_ROOT) is free is cleared first. Pass 2 turns ESP_BE_PENDING slots into
    ESP_BE_SPAWN and runs their Routine0, then runs Esp_pos(0) on ESP_BE_ACTIVE slots.
    With STOP_ESP set only ESP_ID_15, 16, SPLASH, DROP and 28 run, plus ESP_ID_GUNFIRE in pass 1.
 */
VOID Esp_move(VOID);

/*
    update the slot pESP: compute Pos, run Routine1, move (ESP_BE_MOVE) and step the animation (ESP_BE_ANIM)

    Run_rtn0  nonzero runs Routine0 first (Esp_move passes 0)
 */
VOID Esp_pos(LONG Run_rtn0);

/*
    compute Pos of the slot pESP through the GTE and save the old Pos to Old: with ESP_BE_LOCAL
    m * (Hot + Mov) + t, otherwise Mov turned about Y by DirY, plus m * Hot + t; ESP_BE_FOLLOW first copies
    *pMat into m/t
 */
VOID Esp_pos_matrix(VOID);

#endif      // ESP_H
