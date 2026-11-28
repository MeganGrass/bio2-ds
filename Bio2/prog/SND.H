/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\SND.H
 */
#ifndef SND_H
#define SND_H
#include <LIBGS.H>
#include <LIBSND.H>
#include "DEF\TYPES.H"
#include "CD.H"
#include "CONFIG.H"

struct tagEDT_TABLE_WORK
{
    UCHAR id_check; // with bit 7 set, bits 0-6 replace the VAB id; a whole entry of 0xFFFFFFFF is empty
    UCHAR pan_prog; // bits 0-6: VAB program number
    UCHAR tone_pri; // high nibble: tone number; low nibble: priority (bits 0-2) and drop-on-tie (bit 3)
    UCHAR monopoly; // bits 0-4: SE channel (not used by Snd_se_walk); bits 5-7: extra consecutive tones (Snd_se_stad / Snd_se_enem)
};
typedef struct tagEDT_TABLE_WORK EDT_TABLE_WORK;

struct tagSEQCTR
{
    UCHAR Flg;     // sequence state: 0 loaded or stopped, 1 playing, 2 stopped by control command 2, 4 paused by
                   // command 4, 5 paused by Snd_bgm_pause; 6 and up is a fade countdown (set to 15 or 50) that stops
                   // the sequence and becomes 0 on reaching 5. Snd_bgm_set also tests for 0xFF
    UCHAR Ctrl;    // 0xFF: disabled (Snd_bgm_ctr and Snd_bgm_play_ck skip it); 0: Snd_bgm_play_ck resumes it; otherwise
                   // the control bits of the room's BGM byte
    SCHAR Seq_no;  // SsSeqOpen sequence number, -1 when the slot is closed
    SCHAR Vab_id;  // set to -1 by Snd_sys_init_sub2; no other access found
    SndVolume Vol; // sequence volume before Volume_Bgm scaling (SND.C uses only left)
};

struct tagBGMCTR
{
    UCHAR Main; // bits 0-5: Main_bgm index; bits 6-7: Seq_ctr[0].Ctrl value; 0xFF: no main BGM
    UCHAR Sub;  // bits 0-5: Sub_bgm index; bit 6: Seq_ctr[1].Ctrl; bit 7: Seq_ctr[2].Ctrl; 0xFF: no sub BGM
};

struct tagSEENTRY
{
    UCHAR Pri; // priority (0-7) of the SE holding the channel, 0 once released
    UCHAR Vch; // channel number; Snd_se_call lets SsUtKeyOn choose the voice below 16, else keys on this voice
};

// Sound-effect request, 0x20 bytes. Entory (SND.C) holds 24, one per SE channel.
struct tagREQUEST
{
    CHAR Be_flg;        // +0x00 request pending; also a fade counter up to 16 for Vid 2 / SENo 0 on channels 16 and up
    CHAR SENo;          // +0x01 SE number
    UCHAR Unk_02[2];    // +0x02 no access by name found
    SHORT Vid;          // +0x04 VAB id (Snd_se_call also reads it as a LONG together with Pno)
    SHORT Pno;          // +0x06 program number, SsUtKeyOn arg 2
    SHORT Tno;          // +0x08 tone number, SsUtKeyOn arg 3
    SHORT Not;          // +0x0A note, SsUtKeyOn arg 4
    SHORT Fin;          // +0x0C fine tune, SsUtKeyOn arg 5
    SHORT Vol;          // +0x0E left volume
    SHORT Vor;          // +0x10 right volume
    SHORT flg_3D;       // +0x12 0 = use Vol/Vor; else passed to Snd_se_3D (2 skips its line-of-sight test)
    LONG Pos_x;         // +0x14 position x for Snd_se_3D
    LONG Pos_y;         // +0x18 position y
    LONG Pos_z;         // +0x1C position z
};

// no code uses this struct; the field notes only expand the member names
struct tagSNDEFF
{
    USHORT flg;     // flags
    USHORT gyo;     // row
    UCHAR ID;       // id
    UCHAR NO;       // number
    UCHAR PRI;      // priority
    UCHAR CH;       // channel
    SHORT RVOL;     // right volume
    SHORT LVOL;     // left volume
};

/* Per-room BGM table: index = nroom[Stage_no] + Room_no.
 * Alias of G.SaveData.Bgm_tbl. */
#define Bgm_room_tbl ((BGMCTR*)G.SaveData.Bgm_tbl)

// EDT file footer: the VAB header offset is the word 8 bytes before the end of the file (cd_ret = bytes read)
#define EDT_VAB_OFS(buf, len)    (*(INT*)((UCHAR*)(buf) + (len) - 8))

/*
    BGM file footer: three words counted back from the end of the file read by
    Cd_read. the main BGM footer starts at cd_ret-12; the sub BGM footer starts
    at cd_ret-16, its last word is not read, and its first sequence is at
    offset 0 of the VH buffer. SND.C reads the words by pointer and does not use
    this type
 */
typedef struct BGM_FOOTER
{
    INT cd_size;    // bytes of the file to copy into the VH buffer; also the VAB body offset in the file
    INT vab_off;    // VAB header offset in the VH buffer
    INT seq_off;    // sequence offset in the VH buffer (the second sequence in a sub BGM)
} BGM_FOOTER;

/* pEdt_adr[6] holds one EDT table pointer per sound bank: [0] door bank, [1] arms bank, [2] room bank
 * and [5] its copy (G.pRoom->pEdt0), [3] enemy bank, [4] core bank (the death sound bank overwrites it
 * with the arms buffer). */
extern EDT_TABLE_WORK* pEdt_adr[6];    // per-bank EDT table pointers
extern UCHAR Fade_rtn;                 // BGM fade state (0 idle, 1 fading, 2 done)
extern UCHAR Fade_time;                // BGM fade time countdown
extern INT Sesz;                       // 3D SE distance index (0..0x7F)
extern ULONG Cd_watchdog_cnt;          // CD stall counter, bumped by Snd_cd_watchdog
extern ULONG* Bg_img_buf;              // no definition or use found

// Globals defined in SND.C
extern tagfpos EnemSE_floc[146];    // enemy SE bank CD locations, EDT and VB entry per set
extern UCHAR LRVT[128];             // volume of the attenuated side, indexed by off-axis angle / 8
extern UCHAR PANVT[128];            // volume subtracted by distance, indexed by Sesz
extern UCHAR nroom[8];              // Bgm_room_tbl base index per stage
extern USHORT Core_edh[24];         // COREnn_EDH names (FILECODE.H), by core_type_no
extern USHORT Core_vbd[24];         // COREnn_VB names (FILECODE.H), by core_type_no
extern USHORT Arms_edh[20];         // ARMSnn_EDH names (FILECODE.H), by arms_type_no
extern USHORT Arms_vbd[20];         // ARMSnn_VB names (FILECODE.H), by arms_type_no
extern USHORT Main_bgm[64];         // MAINnn_BGM names (FILECODE.H), by pBgm->Main
extern USHORT Sub_bgm[64];          // SUB_nn_BGM names (FILECODE.H), by pBgm->Sub
extern UCHAR Reverb_flg;            // room Reverb_lv << 2, ORed into SE tone modes (VagAtr.mode)
extern SHORT Sedir2;                // copy of Sedir stored by Snd_se_3D; no reader found
extern SCHAR Vab_id[7];             // open VAB ids (-1 = closed): 0 door, 1 arms, 2 room, 3 enemy, 4 core, 5 main BGM, 6 sub BGM
extern SndVolume Cd_vol;            // CD audio volume
extern SEENTRY Se_pri[24];          // per-channel SE priority/voice-channel table
extern REQUEST Entory[24];          // 24 SE request records of 0x20 bytes each
extern SndVolume Pan_vol;           // left/right volume of the SE request being processed
extern ULONG* pVh_tbl[8];           // per-bank VAB header pointers, indexed like Vab_id
extern SEQCTR Seq_ctr[3];           // BGM sequencer channel control (0 = main, 1/2 = sub)
extern SndVolume Rev_vol;           // reverb volume (SsSetRVol)
extern UCHAR Volume_Se;             // SE master volume (percent)
extern UCHAR Volume_Bgm;            // BGM master volume (percent)
extern SHORT Snd_sys_once;          // cleared by Snd_sys_init_sub; no reader found
extern BGMCTR Bgm;                  // BGMCTR last applied by Snd_bgm_set
extern SndVolume RevD_vol;          // reverb depth (SsUtSetReverbDepth)
extern SndVolume Main_vol;          // master volume (SsSetMVol)
extern UCHAR Fade_mode;             // BGM fade mode; 0x18 also fades the master volume
extern BGMCTR* pBgm;                // BGM entry the loaders read: the room's table entry or a caller's own
extern ULONG Snd_cd_on;             // set by the sound loaders; some of their early returns leave it set
extern CHAR Seq_table[528];         // SsSetTableSize work area (3 sequences, 1 track each)
extern ULONG MainVbSize;            // main BGM VAB body size
extern ULONG RoomVbSize;            // room VAB body size
extern SHORT Sedir;                 // current 3D SE direction value

/*
    resets sound state with Snd_sys_init_sub, then initialises libsnd, the
    sequence table, tick mode, reverb (type 3, work area cleared) and reserved
    voices (22), and starts the system with Snd_sys_start(1)
 */
VOID Snd_sys_init(VOID);

/*
    when Flg is nonzero, closes the VAB Vab_id[Slot] and marks the entry -1;
    does nothing when Flg is 0
 */
VOID Snd_vab_close(INT Slot, INT Flg);

/*
    stops and closes the three BGM sequences, keys off all voices, closes all
    seven VAB slots and clears RoomVbSize, MainVbSize and Reverb_flg
 */
VOID Snd_sys_init2(VOID);

/*
    keys off all voices
 */
VOID Snd_sys_Allvoff(VOID);

/*
    resets fade state, Snd_sys_once, Snd_cd_on and the default volumes, marks
    all VAB slots closed (without closing them), clears Se_pri and Entory, and
    sets the door and arms EDT pointers while zeroing those of banks 2, 3
    and 5
 */
VOID Snd_sys_init_sub(VOID);

/*
    keys off the playing voices whose sample lies in SPU RAM 0x14441..0x3DC4F
    and cancels every SE request record except those with Vid 4 and SENo 3
 */
VOID Snd_key_off_all(VOID);

/*
    clears RoomVbSize and MainVbSize, sets the playing BGM pair to none and
    resets the three Seq_ctr entries (closed, disabled, volume 0x6E)
 */
VOID Snd_sys_init_sub2(VOID);

/*
    calls SsStart when ck is nonzero, applies Main_vol, Rev_vol and the CD
    serial volume Cd_vol, and switches serial A mixing off
 */
VOID Snd_sys_start(UCHAR ck);

/*
    sets CD and SPU output to mono when bit 0 of sorm is set, else stereo
 */
VOID Snd_sys_stereo(UCHAR sorm);

/*
    loads core sound bank core_type_no (EDT, then VB) into VAB slot 4. sw 4
    reads the whole VB into TIMFile and transfers it; any other value streams
    it with Cd_read_s through VBFile and then calls Pl_set_packet. gives up
    after 8 VAB failures; stream failures retry without limit
 */
VOID Snd_sys_core_set(UCHAR core_type_no, UCHAR sw);

/*
    loads arms sound bank arms_type_no (EDT, then streamed VB) into VAB slot 1
    and calls Pl_set_packet. gives up on a VB over 36000 bytes or after 8
    header open failures
 */
VOID Snd_sys_arms_set(UCHAR arms_type_no);

/*
    keys off with Snd_key_off_all, closes the room and enemy VABs and, if the
    room has a VAB header, sets Reverb_flg and RoomVbSize and loads the room's
    in-memory EDT/VB into VAB slot 2
 */
VOID Snd_sys_room_set(VOID);

/*
    closes the enemy VAB and, unless G.Em_se_set_no is 0xFF, loads that set's
    EDT and VB from ENEMSE_VBS into VAB slot 3, placed in SPU RAM after the
    room VB
 */
VOID Snd_sys_enem_set(VOID);

/*
    reopens room VAB slot 2 with SsVabFakeHead / SsVabFakeBody, without any
    sample transfer, retrying until both succeed
 */
VOID Snd_sys_pset(VOID);

/*
    copies 142 halfwords from pTbl into G.SaveData.Bgm_tbl; no caller found
 */
VOID Snd_bgm_data(USHORT* pTbl);

/*
    outside demo mode: waits for any fade, then compares the current room's BGM
    entry with Bgm. a changed track is reloaded (a main change reloads the sub
    BGM too); for an unchanged one the room byte's control bits start a
    decrescendo (main with no control bits: a sequence in state 2 is restarted
    paused for Snd_bgm_play_ck). stores the entry in Bgm
 */
VOID Snd_bgm_set(VOID);

/*
    outside demo mode: if the room's main track differs from the one in Bgm,
    starts a 90-frame fade (mode 22) and returns. otherwise starts a
    decrescendo on the playing sub sequences if the sub track differs, then
    sleeps 90 frames whether or not it differs
 */
VOID Snd_bgm_ck(VOID);

/*
    outside demo mode, resumes every open BGM sequence whose Ctrl is 0 and sets
    its Flg to 1
 */
VOID Snd_bgm_play_ck(VOID);

/*
    outside demo mode: closes the main BGM and, unless pBgm->Main is 0xFF, also
    the sub BGM, then loads Main_bgm[pBgm->Main & 0x3F] into VAB slot 5 and
    opens its sequence paused. returns 0 on success and -1 when there is no
    track, the read fails or the VB is too large; no value is set after the
    VAB retries run out or in demo mode
 */
LONG Snd_bgm_main(VOID);

/*
    as Snd_bgm_main for the sub BGM: closes sequences 1 and 2 and VAB slot 6,
    loads Sub_bgm[pBgm->Sub & 0x3F] above the main VB and opens both sequences
    paused
 */
LONG Snd_bgm_sub(VOID);

/*
    outside demo mode, starts a fade: a decrescendo over time on the playing
    sequences, run down by Snd_bgm_fade; mode 0x18 also fades the master volume
 */
VOID Snd_bgm_fade_ON(UCHAR time, UCHAR mode);

/*
    per-frame BGM fade step, called from Snd_se_call (nothing in demo mode).
    idle: counts down fading Seq_ctr.Flg values and stops those sequences.
    fading: runs Fade_time down to 1 (scaling the master volume by 98/100 per
    call in mode 0x18), then stops the sequences and restores the master
    volume. done: keys off all voices, clears the reverb work area and goes
    idle
 */
static VOID Snd_bgm_fade(VOID);

/*
    outside demo mode, applies a BGM control code to a channel that is enabled
    and open: bits 28-31 channel, 24-27 command (1 play, 2 stop, 3 resume,
    4 pause, 5 decrescendo), 16-23 program (0 = whole VAB), 8-15 volume + 1 and
    0-7 pan + 1 written into the VAB header (0 = leave unchanged)
 */
VOID Snd_bgm_ctr(ULONG code);

/*
    stores bits 0-15 of code (low byte Main, high byte Sub) into the
    Bgm_room_tbl entry of stage (bits 24-31, minus 1) and room (bits 16-23)
 */
VOID Snd_bgm_tbl_set(ULONG code);

/*
    SCE2.C defines SCE2_TU_SND_SE_STAD_IMPLICIT_INT to see an unprototyped int
    declaration of Snd_se_stad, which its matching build needs; every other
    file sees the VOID prototype
 */
#ifdef SCE2_TU_SND_SE_STAD_IMPLICIT_INT
int Snd_se_stad();
#else
/*
    queues an SE from a bank's EDT table: bits 24-31 bank (Vab_id index), 16-23
    SE number, 0-7 flg_3D; pVec is the source position. fills the request
    record(s) of the entry's channel and any extra tones; does nothing when the
    bank is closed, the entry is empty or the priority check refuses it
 */
VOID Snd_se_stad(ULONG bits, VECTOR* pVec);
#endif

/*
    queues SE SENo (+0x10 when Be_flg bit 0x2000 is set) of the enemy bank at
    pEm's position as a 3D sound, unless the entry is empty, the bank is closed
    or the priority check refuses it
 */
VOID Snd_se_enem(UCHAR SENo, ENEMY_WORK* pEm);

/*
    Snd_se_walk(USHORT no, USHORT lr, ENEMY_WORK* pEm): queues footstep no of
    pEm as a 3D sound with a random 0/1 added to the note. lr (4 or 7 from the
    player and partner code) picks the channel and the splash side. the entry
    depends on the floor, water or pOn_om; Id 0x0D uses the core bank when out
    of water. in water it also spawns splash effects and, in shallow enough
    water, rumbles the pad. old-style definition: callers pass the arguments
    unnarrowed
 */
VOID Snd_se_walk();

/*
    per-frame SE dispatcher: keys on (or fades) every pending request, with 3D
    panning and Volume_Se scaling (requests are dropped when Volume_Se is 0).
    releases the priority of channels 0..21 every call and of 22 and 23 once
    SpuGetKeyStatus returns 0 or 3, then runs Snd_bgm_fade
 */
VOID Snd_se_call(VOID);

/*
    returns 1 when a request of priority Sv_pri must be refused on channel
    Sv_ch: its low 3 bits are below the channel's current priority, or equal to
    it with bit 3 set. returns 0 when it may use the channel
 */
UCHAR Snd_se_pri_ck(UCHAR Sv_ch, UCHAR Sv_pri);

/*
    sets Pan_vol for a source at pVec heard from the current cut's camera: pan
    from the angle between the source and the view direction, minus a distance
    attenuation, and 65 percent when a line check from the camera is blocked
    (skipped for flg_3D 2). also sets Sesz, Sedir and Sedir2
 */
VOID Snd_se_3D(VECTOR* pVec, INT flg_3D);

/*
    returns the direction angle (0..0xFFF) from B to T in the x/z plane
 */
SHORT Snd_se_dir_ck(LONG B_x, LONG B_z, LONG T_x, LONG T_z);

/*
    with Resume 0, pauses the BGM sequences that are playing (Flg 5); otherwise
    resumes the ones it paused
 */
VOID Snd_bgm_pause(INT Resume);

/*
    counts Cd_watchdog_cnt up; on every call past 100 it delivers the SPU
    command-completed event (0xF0000009, 0x20)
 */
VOID Snd_cd_watchdog(VOID);

#endif // SND_H
