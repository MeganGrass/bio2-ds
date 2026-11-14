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
#include "DEF\TYPES.H"
#include "CD.H"
#include "CONFIG.H"

struct tagSNDEFF
{
    USHORT flg;     // SE play request flags
    USHORT gyo;     // SE table row/line index
    UCHAR ID;       // SE bank/VAB id
    UCHAR _NO;      // SE number within the bank
    UCHAR PRI;      // priority
    UCHAR CH;       // channel
    SHORT RVOL;     // right volume
    SHORT LVOL;     // left volume
};

/* Per-room BGM table: index = nroom[Stage_no] + Room_no.
 * Alias of G.SaveData.Bgm_tbl. */
#define Bgm_room_tbl ((BGMCTR*)G.SaveData.Bgm_tbl)
#define Snd_fade_state Fade_rtn

// EDT file footer: the VAB header offset is the word 8 bytes before the end of the file (cd_ret = bytes read)
#define EDT_VAB_OFS(buf, len)    (*(INT*)((UCHAR*)(buf) + (len) - 8))

/* BGM file footer: three words counted back from the end of the file read by Cd_read.
 * Main BGM footer starts at cd_ret-12; sub BGM footer starts at cd_ret-16. */
typedef struct BGM_FOOTER
{
    INT cd_size;    // bytes of the file to copy into the VH buffer
    INT vab_off;    // VAB header offset in the VH buffer
    INT seq_off;    // sequence offset in the VH buffer
} BGM_FOOTER;

/* pEdt_adr[6] holds one EDT table pointer per sound bank: [0] door bank, [1] arms bank, [2] room bank
 * and [5] its copy (G.pRoom->pEdt0), [3] enemy bank, [4] core bank (the death sound bank overwrites it
 * with the arms buffer). */
extern EDT_TABLE_WORK* pEdt_adr[6];    // per-bank EDT table pointers
extern UCHAR Fade_rtn;                 // BGM fade state (0 idle, 1 fading, 2 done)
extern UCHAR Fade_time;                // BGM fade time countdown
extern INT Sesz;                       // 3D SE distance index (0..0x7F)
extern ULONG Cd_watchdog_cnt;          // CD stall counter, bumped by Snd_cd_watchdog
extern ULONG* Bg_img_buf;              // shared CD load buffer

// Globals defined in SND.C
extern tagfpos EnemSE_floc[146];    // per-enemy-type SE CD file location table
extern UCHAR LRVT[128];             // left/right volume table, indexed by direction
extern UCHAR PANVT[128];            // pan attenuation table, indexed by 3D distance index
extern UCHAR nroom[8];              // Bgm_room_tbl base index per stage
extern USHORT Core_edh[24];         // COREnn_EDH names (FILECODE.H), by core_type_no
extern USHORT Core_vbd[24];         // COREnn_VB names (FILECODE.H), by core_type_no
extern USHORT Arms_edh[20];         // ARMSnn_EDH names (FILECODE.H), by arms_type_no
extern USHORT Arms_vbd[20];         // ARMSnn_VB names (FILECODE.H), by arms_type_no
extern USHORT Main_bgm[64];         // MAINnn_BGM names (FILECODE.H), by pBgm->Main
extern USHORT Sub_bgm[64];          // SUB_nn_BGM names (FILECODE.H), by pBgm->Sub
extern UCHAR Reverb_flg;            // room reverb depth, shifted into pVag->mode
extern SHORT Sedir2;                // last computed 3D SE direction value
extern SCHAR Vab_id[7];             // per-bank VAB slot id (-1 = closed), one per pEdt_adr bank
extern SndVolume Cd_vol;            // CD audio volume
extern SEENTRY Se_pri[24];          // per-channel SE priority/voice-channel table
extern UCHAR sel_no[0x300];         // 24 SE request records of 0x20 bytes each
extern SndVolume Pan_vol;           // current SE pan volume (left/right)
extern ULONG* pVh_tbl[8];           // per-bank VAB header pointers
extern SEQCTR Seq_ctr[3];           // BGM sequencer channel control (0 = main, 1/2 = sub)
extern SndVolume Rev_vol;           // reverb volume
extern UCHAR Volume_Se;             // SE master volume (percent)
extern UCHAR Volume_Bgm;            // BGM master volume (percent)
extern SHORT Snd_sys_once;          // sound-system one-time init guard
extern BGMCTR Bgm;                  // currently playing BGM main/sub id pair
extern SndVolume RevD_vol;          // reverb depth volume
extern SndVolume Main_vol;          // BGM main volume
extern UCHAR Fade_mode;             // active BGM fade mode
extern BGMCTR* pBgm;                // current room's BGM table entry
extern ULONG Snd_cd_on;             // set while a sound-bank CD transfer is in progress
extern CHAR Seq_table[528];         // SsSetTableSize work area (3 sequences, 1 track each)
extern ULONG MainVbSize;            // main BGM VAB body size
extern ULONG RoomVbSize;            // room VAB body size
extern SHORT Sedir;                 // current 3D SE direction value

/*
    inits the sound engine: reverb, tick mode and the initial voice reservation
*/
VOID Snd_sys_init(VOID);

/*
    closes VAB slot Slot if Flg is set
*/
VOID Snd_vab_close(INT Slot, INT Flg);

/*
    re-inits sequencer/VAB state for a new room, keeping core/arms banks open
*/
VOID Snd_sys_init2(VOID);

/*
    keys off every active SPU voice
*/
VOID Snd_sys_Allvoff(VOID);

/*
    resets fade/volume state and the door/arms EDT bank pointers
*/
VOID Snd_sys_init_sub(VOID);

/*
    closes every SE request record that isn't a held note
*/
VOID Snd_key_off_all(VOID);

/*
    resets the BGM sequencer control block for a new room
*/
VOID Snd_sys_init_sub2(VOID);

/*
    starts the sound engine and applies the saved master/reverb/CD volumes
*/
VOID Snd_sys_start(UCHAR ck);

/*
    switches the CD and SPU output between mono and stereo
*/
VOID Snd_sys_stereo(UCHAR sorm);

/*
    loads a core sound bank's EDT and, if requested, its VB body
*/
VOID Snd_sys_core_set(UCHAR core_type_no, UCHAR sw);

/*
    loads an arms sound bank's EDT and VB body
*/
VOID Snd_sys_arms_set(UCHAR arms_type_no);

/*
    loads the current room's sound bank EDT and VB body
*/
VOID Snd_sys_room_set(VOID);

/*
    loads the current enemy type's SE bank EDT and VB body
*/
VOID Snd_sys_enem_set(VOID);

/*
    opens a fake room VAB head/body so playback can proceed without a real load
*/
VOID Snd_sys_pset(VOID);

/*
    copies a 0x8E-word BGM control table into the save data
*/
VOID Snd_bgm_data(USHORT* pTbl);

/*
    applies the current room's BGM table entry, starting/fading main and sub BGM as needed
*/
VOID Snd_bgm_set(VOID);

/*
    checks the current room's BGM entry against what is playing and starts a fade if it changed
*/
VOID Snd_bgm_ck(VOID);

/*
    replays any BGM channel whose control byte asked for a resume
*/
VOID Snd_bgm_play_ck(VOID);

/*
    loads and plays the main BGM channel for pBgm->Main
*/
LONG Snd_bgm_main(VOID);

/*
    loads and plays the two sub BGM channels for pBgm->Sub
*/
LONG Snd_bgm_sub(VOID);

/*
    starts a BGM fade-out over time frames using the given fade mode
*/
VOID Snd_bgm_fade_ON(UCHAR time, UCHAR mode);

/*
    per-frame BGM fade-out state machine, called from Snd_se_call
*/
static VOID Snd_bgm_fade(VOID);

/*
    applies a packed BGM control code (channel/command/program/volume/pan) to the playing VAB
*/
VOID Snd_bgm_ctr(ULONG code);

/*
    writes a packed BGM control code into the current room's Bgm_room_tbl entry
*/
VOID Snd_bgm_tbl_set(ULONG code);

/* Snd_se_stad: SCE2.C's own TU declares this `extern int Snd_se_stad();` (implicit int, no
 * prototype) rather than including SND.H's VOID prototype; honour that TU-local declaration there
 * so SCE2.C keeps its own call signature while the other SND.H translation units keep the VOID prototype. */
#ifdef SCE2_TU_SND_SE_STAD_IMPLICIT_INT
int Snd_se_stad();
#else
/*
    fills an SE request record for a stationary SE bank entry addressed by bits
*/
VOID Snd_se_stad(ULONG bits, VECTOR* pVec);
#endif

/*
    fills an SE request record for an enemy's SE bank entry
*/
VOID Snd_se_enem(UCHAR SENo, ENEMY_WORK* pEm);

/* fills a footstep SE request record, picking the floor/water/pad-vibration case; old-style
 * definition: callers pass the footstep side unnarrowed */
VOID Snd_se_walk();

/*
    per-frame SE request dispatcher: keys on every pending SE request and ages priorities
*/
VOID Snd_se_call(VOID);

/*
    returns whether a new SE request may preempt channel Sv_ch's current priority
*/
UCHAR Snd_se_pri_ck(UCHAR Sv_ch, UCHAR Sv_pri);

/*
    computes 3D pan/distance volume for a positional SE
*/
VOID Snd_se_3D(VECTOR* pVec, INT flg_3D);

/*
    returns the direction angle (0..0xFFF) from B to T
*/
SHORT Snd_se_dir_ck(LONG B_x, LONG B_z, LONG T_x, LONG T_z);

/*
    pauses or resumes the three BGM sequencer channels
*/
VOID Snd_bgm_pause(INT Resume);

/*
    bumps the CD stall watchdog and raises an event if it has stalled too long
*/
VOID Snd_cd_watchdog(VOID);

#endif // SND_H
