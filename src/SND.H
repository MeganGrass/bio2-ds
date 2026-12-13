/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *  SLPS-01510 (Leon), SLPS-01511 (Claire)
 *
 *  D:\Bio2\prog\SND.H
 */

#ifndef SND_H
#define SND_H

#include "TYPES.H"

#include <LIBSND.H>
#include "EM_SUB.H"

#define BGM_NONE            0xFF    // BGMCTR.Main and Sub: no BGM (the track number is bits 0-5)

#define BGM_FADE_IDLE       0       // Fade_rtn: no BGM fade-out
#define BGM_FADE_RUN        1       // Snd_bgm_fade_ON started one
#define BGM_FADE_DONE       2       // faded out; the next Snd_bgm_fade keys all off and goes idle

#define BGM_ROOM(main, sub)         ((USHORT)(((sub) << 8) | (main)))   // BGMCTR as the Bgm_tbl halfword: Main low byte, Sub high byte
#define SetBgm(bgm, main, sub)      (*(USHORT*)(bgm) = BGM_ROOM(main, sub))   // writes the BGMCTR at bgm in one halfword store

#define BGM_WAIT_MAIN       0x40    // BGMCTR wait bit, Main bit 6: Seq_ctr[0].Ctrl = 1, so Snd_bgm_play_ck leaves it paused until a script starts it
#define BGM_WAIT_SUB0       0x40    // Sub bit 6: sub channel 0, BGM_SUB0 (Seq_ctr[1].Ctrl = 1)
#define BGM_WAIT_SUB1       0x80    // Sub bit 7: sub channel 1, BGM_SUB1 (Seq_ctr[2].Ctrl = 1)
#define BGM_WAIT_SUB        (BGM_WAIT_SUB0 | BGM_WAIT_SUB1)     // both sub channels

#define Bgm_room_tbl ((BGMCTR*)G.SaveData.Bgm_tbl)  // Bgm_tbl of the save data as a BGMCTR array, indexed nroom[Stage_no] + Room_no

#define BGM_CH_SFT          28      // Snd_bgm_ctr code: shift of the channel
#define BGM_OP_SFT          24      // shift of the operation (BGM_*, sce\SCE_SND.H)
#define BGM_PROG_SFT        16      // shift of the program
#define BGM_VOL_SFT         8       // shift of volume + 1; pan + 1 is bits 0-7
#define BGM_CTR(ch, op)     (((ch) << BGM_CH_SFT) | ((op) << BGM_OP_SFT))   // Snd_bgm_ctr code that leaves volume and pan alone
#define SndBgmCtr(ch, op)   Snd_bgm_ctr(BGM_CTR(ch, op))                    // Snd_bgm_ctr with BGM_CTR

#define BGMTBL_STAGE_SFT    24      // Snd_bgm_tbl_set code: shift of the stage (STAGE_n, stored + 1)
#define BGMTBL_ROOM_SFT     16      // shift of the room number
#define BGMTBL_SUB_SFT      8       // shift of the BGMCTR Sub (above Main); Main is bits 0-7
#define BGMTBL_CODE(stage, main, sub)  ((((stage) + 1) << BGMTBL_STAGE_SFT) | ((sub) << BGMTBL_SUB_SFT) | (main))  // code without the room
#define SndBgmTblSet(stage, room, main, sub)  Snd_bgm_tbl_set(((room) << BGMTBL_ROOM_SFT) | BGMTBL_CODE(stage, main, sub))  // Snd_bgm_tbl_set with the room added

#ifndef LOCALE_JA_JP
#define BGM_PAUSE_ON        0       // Snd_bgm_pause: pause the playing sequences
#define BGM_PAUSE_OFF       1       // Snd_bgm_pause: resume the paused ones
#endif      // LOCALE_JA_JP

#define SE_BANK_SFT         24      // SE code (Snd_se_stad argument 1): shift of the bank
#define SE_NO_SFT           16      // shift of the SE number
#define SE_BANK(bank)       ((bank) << SE_BANK_SFT)     // bank field
#define SE_NO(no)           ((no) << SE_NO_SFT)         // SE number field, an entry of the bank's EDT table
#define SE_STAD(bank, no, mode)  (SE_BANK(bank) | SE_NO(no) | (mode))   // whole SE code; mode is bits 0-7
#define SoundEffect(bank, no, mode, pVec)  Snd_se_stad(SE_STAD(bank, no, mode), pVec)   // Snd_se_stad from the three fields of the code

#define SE_BANK_DOOR        0       // bank: index of Vab_id, pEdt_adr and pVh_tbl, same as the scripts' SND_* (sce\SCE_SND.H)
#define SE_BANK_ARMS        1       // weapon
#define SE_BANK_ROOM        2
#define SE_BANK_ENEMY       3
#define SE_BANK_CORE        4       // the death demo loads its own sounds here
#define SE_BANK_ROOM_COPY   5       // pEdt_adr only: the room EDT again
#define VAB_BGM_MAIN        5       // Vab_id and pVh_tbl only
#define VAB_BGM_SUB         6       // Vab_id and pVh_tbl only

#define CORE_VB_STREAM      0       // Snd_sys_core_set sw: stream the VB from disc
#define CORE_VB_STREAM_ROOM 1       // same as CORE_VB_STREAM; passed by the room load
#define CORE_VB_READ        4       // read the whole VB into CORE_VB_BUF, then transfer it

#define SE_2D               0       // REQUEST.flg_3D: the tone's own volume, position ignored
#define SE_3D               1       // panned and attenuated from the camera, muffled when blocked
#define SE_3D_NO_LOS        2       // as SE_3D without the line-of-sight test

#define SOUND_CORE_CURSOR       0x04    // SoundEffect no with SE_BANK_CORE (bank reloaded per screen): menu cursor move (SE_2D)
#define SOUND_CORE_CANCEL       0x05    // menu cancel
#define SOUND_CORE_CONFIRM      0x06    // menu confirm
#define SOUND_CORE_REJECT       0x07    // status screen: items cannot be combined
#define SOUND_CORE_PAGE         0x08    // file reader: file shown, page turned
#define SOUND_CORE_MAP          0x09    // map screen shown
#define SOUND_CORE_FILE_BOOK    0x0A    // file list: another book
#define SOUND_CORE_TYPE         0x10    // player select screen: typed text
#define SOUND_CORE_TITLE_DECIDE 0x00    // title screens: choice taken
#define SOUND_CORE_DIE          0x00    // death demo
#define SOUND_CORE_PL0          0x00    // player damage and death routines, played SE_3D at the character
#define SOUND_CORE_PL1          0x01
#define SOUND_CORE_PL2          0x02
#define SOUND_CORE_PL3          0x03

#define SOUND_CORE_DRY_NO       4       // core bank entry numbers used on their own; Snd_se_stad: entries from this number on play without reverb
#define SOUND_CORE_WALK_NO      11      // Snd_se_walk: first footstep entry for Id 0x0D

#define STEP_WALK               0       // Snd_se_walk No: walking step
#define STEP_RUN                1       // running step: larger splash in water
#define STEP_FALL               2       // body hitting the floor; the callers give Lr 0

#define EDT_VAB_OFS(buf, len)    (*(INT*)((UCHAR*)(buf) + (len) - 8))   // EDT footer: VAB header offset, word 8 bytes before the end (len = bytes read)

typedef struct EDT_TABLE_WORK
{
    UCHAR id_check; // bit 7: bits 0-6 replace the VAB id; the whole entry 0xFFFFFFFF is empty
    UCHAR pan_prog; // bits 0-6: VAB program number
    UCHAR tone_pri; // high nibble: tone number; low nibble: priority (bits 0-2), refuse on a tie (bit 3)
    UCHAR monopoly; // bits 0-4: SE channel (not used by Snd_se_walk); bits 5-7: extra consecutive tones (Snd_se_stad, Snd_se_enem)
} EDT_TABLE_WORK;

typedef struct SEQCTR
{
    UCHAR Flg;      // 0 loaded or stopped, 1 playing, 2 stopped, 4 paused, 5 paused by Snd_bgm_pause, 6+ fade countdown (15 or 50)
    UCHAR Ctrl;     // 0xFF: disabled; 0: Snd_bgm_play_ck resumes it; other: wait bits of the room's BGMCTR
    SCHAR Seq_no;   // SsSeqOpen sequence number, -1 when closed
    SCHAR Vab_id;   // set to -1 by Snd_sys_init_sub2; no other access
    SndVolume Vol;  // sequence volume before Volume_Bgm scaling (only left is used)
} SEQCTR;

typedef struct BGMCTR
{
    UCHAR Main; // bits 0-5: Main_bgm index; bits 6-7: Seq_ctr[0].Ctrl; 0xFF: no main BGM
    UCHAR Sub;  // bits 0-5: Sub_bgm index; bit 6: Seq_ctr[1].Ctrl; bit 7: Seq_ctr[2].Ctrl; 0xFF: no sub BGM
} BGMCTR;

typedef struct SEENTRY
{
    UCHAR Pri; // priority (0-7) of the SE holding the channel, 0 once released
    UCHAR Vch; // channel number; Snd_se_call lets SsUtKeyOn pick the voice below 16, else keys on this voice
} SEENTRY;

typedef struct REQUEST
{
    CHAR Be_flg;        // +0x00 request pending; also a fade counter up to 16 for Vid 2 / SENo 0 on channels 16 and up
    CHAR SENo;          // +0x01 SE number
    UCHAR Unk_02[2];    // +0x02 not accessed
    SHORT Vid;          // +0x04 VAB id (Snd_se_call also reads it with Pno as a LONG)
    SHORT Pno;          // +0x06 program number
    SHORT Tno;          // +0x08 tone number
    SHORT Not;          // +0x0A note
    SHORT Fin;          // +0x0C fine tune
    SHORT Vol;          // +0x0E left volume
    SHORT Vor;          // +0x10 right volume
    SHORT flg_3D;       // +0x12 0: use Vol and Vor; else the mode for Snd_se_3D
    LONG Pos_x;         // +0x14 source position x
    LONG Pos_y;         // +0x18 source position y
    LONG Pos_z;         // +0x1C source position z
} REQUEST;

typedef struct SNDEFF
{
    USHORT flg;     // flags
    USHORT gyo;     // row
    UCHAR ID;       // id
    UCHAR NO;       // number
    UCHAR PRI;      // priority
    UCHAR CH;       // channel
    SHORT RVOL;     // right volume
    SHORT LVOL;     // left volume
} SNDEFF;

typedef struct BGM_FOOTER
{
    INT cd_size;    // bytes of the file copied to the VH buffer, also the VAB body offset in the file (footer: main at file end - 12, sub at - 16)
    INT vab_off;    // VAB header offset in the VH buffer
    INT seq_off;    // sequence offset in the VH buffer (the second sequence of a sub BGM)
} BGM_FOOTER;

extern EDT_TABLE_WORK* pEdt_adr[6];
extern UCHAR Fade_rtn;
extern SCHAR Vab_id[7];
extern ULONG* pVh_tbl[8];
extern SEQCTR Seq_ctr[3];
extern UCHAR Volume_Se;
extern UCHAR Volume_Bgm;
extern BGMCTR* pBgm;
#ifndef LOCALE_JA_JP
extern ULONG Cd_watchdog_cnt;
#endif

/*
    initialises the sound system: resets the sound state, libsnd, sequence table, reverb and reserved
    voices, then starts it with Snd_sys_start(1)
 */
VOID Snd_sys_init(VOID);

/*
    closes the VAB Vab_id[Slot] and marks it -1, only when Flg is nonzero

    Slot      index into Vab_id
    Flg       nonzero closes the VAB; 0 does nothing
 */
VOID Snd_vab_close(INT Slot, INT Flg);

/*
    stops and closes the three BGM sequences, keys off all voices, closes all seven VAB slots and
    clears RoomVbSize, MainVbSize and Reverb_flg
 */
VOID Snd_sys_init2(VOID);

/*
    keys off all voices
 */
VOID Snd_sys_Allvoff(VOID);

/*
    resets the fade state, Snd_sys_once, Snd_cd_on (not built in Japanese disc 1) and the default volumes,
    marks all VAB slots closed without closing them, clears Se_pri and Entory, and sets the door and arms
    EDT pointers while zeroing those of banks 2, 3 and 5
 */
VOID Snd_sys_init_sub(VOID);

/*
    keys off the playing voices whose sample lies in SPU RAM 0x14441..0x3DC4F and cancels every SE
    request record except those with Vid 4 and SENo 3
 */
VOID Snd_key_off_all(VOID);

/*
    clears RoomVbSize and MainVbSize, sets Bgm to no BGM and resets the three Seq_ctr entries (closed,
    disabled, volume 0x6E)
 */
VOID Snd_sys_init_sub2(VOID);

/*
    applies Main_vol, Rev_vol and the CD serial volume Cd_vol, and switches serial A mixing off

    ck        nonzero calls SsStart first
 */
VOID Snd_sys_start(UCHAR ck);

/*
    sets CD and SPU output to stereo or mono and the CD audio mix to match

    sorm      SOUND_MODE_MONO set = mono, else stereo
 */
VOID Snd_sys_stereo(UCHAR sorm);

/*
    loads a core sound bank (EDT, then VB) into VAB slot 4; gives up after 8 VAB failures, stream
    failures retry without limit

    core_type_no  index of the bank's EDT and VB files
    sw            CORE_VB_READ: read the whole VB into CORE_VB_BUF and transfer it
                  CORE_VB_STREAM, CORE_VB_STREAM_ROOM: stream it with Cd_read_s through VB_STREAM_BUF, then Pl_set_packet
 */
VOID Snd_sys_core_set(UCHAR core_type_no, UCHAR sw);

/*
    loads an arms sound bank (EDT, then streamed VB) into VAB slot 1 and calls Pl_set_packet; gives up
    on a VB over 36000 bytes or after 8 header open failures

    arms_type_no  index of the bank's EDT and VB files
 */
#ifdef SND_TU_ARMS_SET_ALT_DECL
VOID Snd_sys_arms_set(INT arms_type_no);
#else
VOID Snd_sys_arms_set(UCHAR arms_type_no);
#endif

/*
    keys off with Snd_key_off_all, closes the room and enemy VABs and, if the room has a VAB header,
    sets Reverb_flg and RoomVbSize and loads the room's in-memory EDT and VB into VAB slot 2
 */
VOID Snd_sys_room_set(VOID);

/*
    closes the enemy VAB and, unless G.Em_se_set_no is 0xFF, loads that set's EDT and VB from ENEMSE_VBS
    into VAB slot 3, placed in SPU RAM after the room VB
 */
VOID Snd_sys_enem_set(VOID);

/*
    reopens room VAB slot 2 with SsVabFakeHead and SsVabFakeBody, without a sample transfer, retrying
    until both succeed
 */
VOID Snd_sys_pset(VOID);

/*
    copies RDT_COUNT halfwords into G.SaveData.Bgm_tbl; no caller

    pTbl      source table
 */
VOID Snd_bgm_data(USHORT* pTbl);

/*
    sets the BGM of the current room (not in demo mode): waits for a running fade, then compares the
    room's entry with Bgm. a changed main track reloads main and sub, a changed sub track reloads sub.
    an unchanged track with wait bits fades out; an unchanged main without them restarts a stopped
    sequence (Flg 2) paused for Snd_bgm_play_ck. stores the entry in Bgm
 */
VOID Snd_bgm_set(VOID);

/*
    not in demo mode: if the room's main track differs from Bgm, starts a 90-frame fade (mode 22) and
    returns. otherwise fades the playing sub sequences if the sub track differs, then sleeps 90 frames
    whether or not it differs
 */
VOID Snd_bgm_ck(VOID);

/*
    not in demo mode: resumes every open BGM sequence whose Ctrl is 0 and sets its Flg to 1
 */
VOID Snd_bgm_play_ck(VOID);

/*
    not in demo mode: closes the main BGM and, unless pBgm->Main is 0xFF, also the sub BGM, then loads
    Main_bgm[pBgm->Main & 0x3F] into VAB slot 5 and opens its sequence paused

    returns   0 on success, -1 when there is no track, the read fails or the VB is too large; after the
              VAB retries run out the value is undefined, and in demo mode nothing is returned
 */
LONG Snd_bgm_main(VOID);

/*
    as Snd_bgm_main for the sub BGM: closes sequences 1 and 2 and VAB slot 6, loads
    Sub_bgm[pBgm->Sub & 0x3F] above the main VB and opens both sequences paused

    returns   as Snd_bgm_main
 */
LONG Snd_bgm_sub(VOID);

/*
    not in demo mode: starts a fade, a decrescendo of the playing sequences that Snd_bgm_fade runs down

    time      fade length, counted down once per frame
    mode      0x18 also fades the master volume
 */
VOID Snd_bgm_fade_ON(UCHAR time, UCHAR mode);

#ifdef _SND_C_

/*
    per-frame BGM fade step, called from Snd_se_call (nothing in demo mode).
    idle: counts down fading Seq_ctr.Flg values and stops those sequences.
    fading: runs Fade_time down to 1 (scaling the master volume by 98/100 per call in mode 0x18),
    then stops the sequences and restores the master volume.
    done: keys off all voices, clears the reverb work area and goes idle
 */
static VOID Snd_bgm_fade(VOID);

#endif      // _SND_C_

/*
    not in demo mode: applies a BGM control code to a channel that is enabled and open. the volume and
    pan are applied whatever the operation; both sub channels use the same VAB

    code      bits 28-31  channel (BGM_MAIN, BGM_SUB0, BGM_SUB1)
              bits 24-27  operation (BGM_NOP ... BGM_FADEOUT)
              bits 16-23  program (0 = MAIN_VOL, the whole VAB; n = program n - 1)
              bits 8-15   volume + 1 of that program, written into the VAB header (0 = unchanged)
              bits 0-7    pan + 1, as the volume
 */
VOID Snd_bgm_ctr(ULONG code);

/*
    changes the BGM of one room: stores a BGMCTR in the Bgm_room_tbl entry of the stage and room. the
    table is part of G.SaveData, so the change is saved. it takes effect the next time the entry is read
    (Snd_bgm_ck, Snd_bgm_set). stage and room are not range checked

    code      bits 24-31  stage, STAGE_n + 1
              bits 16-23  room number
              bits 0-15   BGMCTR to store: Main in the low byte, Sub in the high byte
 */
VOID Snd_bgm_tbl_set(ULONG code);

/*
    queues an SE from a bank's EDT table: fills the request records of the entry's channel and its
    extra tones. does nothing when the bank is closed, the entry is empty or the priority check
    refuses it

    bits      bits 24-31  bank (Vab_id index)
              bits 16-23  SE number
              bits 0-7    3D mode (SE_2D, SE_3D, SE_3D_NO_LOS)
    pVec      source position
 */
#ifdef SCE2_TU_SND_SE_STAD_ALT_DECL
INT Snd_se_stad(ULONG bits, VECTOR* pVec);
#else
VOID Snd_se_stad(ULONG bits, VECTOR* pVec);
#endif

/*
    queues an enemy-bank SE at pEm's position as a 3D sound, unless the entry is empty, the bank is
    closed or the priority check refuses it

    SENo      SE number; 0x10 is added when EM_BE_SND_RELATED is set in pEm
    pEm       enemy that makes the sound
 */
VOID Snd_se_enem(UCHAR SENo, ENEMY_WORK* pEm);

/*
    queues a footstep of pEm as a 3D sound with a random 0/1 added to the note. the entry depends on
    the floor, water or pOn_om; Id 0x0D uses the core bank when out of water. in water it also spawns
    splash effects and, in shallow enough water, rumbles the pad

    No        STEP_WALK, STEP_RUN or STEP_FALL, added to the floor's base entry
    Lr        foot: 4 or 7 for the player and partner; picks the channel and the splash side
    pEm       walking character
 */
VOID Snd_se_walk(INT No, INT Lr, ENEMY_WORK* pEm);

/*
    per-frame SE dispatcher: keys on (or fades) every pending request, with 3D panning and Volume_Se
    scaling (requests are dropped when Volume_Se is 0). releases the priority of channels 0..21 every
    call and of 22 and 23 once SpuGetKeyStatus returns 0 or 3, then runs Snd_bgm_fade
 */
VOID Snd_se_call(VOID);

/*
    checks a request against the priority held by its channel

    Sv_ch     SE channel
    Sv_pri    priority: bits 0-2 priority, bit 3 refuse on a tie
    returns   1 when the request must be refused: its priority is below the channel's, or equal with
              bit 3 set; else 0
 */
UCHAR Snd_se_pri_ck(UCHAR Sv_ch, UCHAR Sv_pri);

/*
    sets Pan_vol for a source heard from the current cut's camera: pan from the angle between the source
    and the view direction, minus a distance attenuation, and 65 percent when a line check from the
    camera is blocked. also sets Sesz, Sedir and Sedir2

    pVec      source position
    flg_3D    SE_3D_NO_LOS skips the line check
 */
VOID Snd_se_3D(VECTOR* pVec, INT flg_3D);

/*
    direction angle from B to T in the x/z plane

    B_x       base x
    B_z       base z
    T_x       target x
    T_z       target z
    returns   angle 0..0xFFF
 */
#if defined(SND_TU_ALT_DECL)
INT Snd_se_dir_ck(LONG B_x, LONG B_z, LONG T_x, LONG T_z);
#else
SHORT Snd_se_dir_ck(LONG B_x, LONG B_z, LONG T_x, LONG T_z);
#endif

#ifndef LOCALE_JA_JP
/*
    pauses the BGM sequences that are playing (Flg 5), or resumes the ones it paused

    Resume    BGM_PAUSE_ON pauses, BGM_PAUSE_OFF resumes
 */
VOID Snd_bgm_pause(INT Resume);

/*
    counts Cd_watchdog_cnt up; on every call past 100 it delivers the SPU command-completed event
    (0xF0000009, 0x20)
 */
VOID Snd_cd_watchdog(VOID);
#endif      // LOCALE_JA_JP

#endif      // SND_H
