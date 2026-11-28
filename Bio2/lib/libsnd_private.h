/* libsnd_private.h - private declarations shared by the project's LIBSND
 * members. */
#ifndef LIBSND_PRIVATE_H
#define LIBSND_PRIVATE_H

#define NUM_VOICES 24

// sequence score record, 0xB0 (11 * 16) bytes; _ss_score[sequence][sep]
struct SeqStruct
{
    /* 0x00 */ unsigned char* unk0; // read pointer (MIDIREAD read_ptr)
    /* 0x04 */ unsigned char* read_pos; // sequence start, which Snd_SetPlayMode rewinds to (MIDIREAD seq_start)
    /* 0x08 */ unsigned char* next_sep_pos; // MIDIREAD next_ptr
    /* 0x0C */ unsigned char* loop_pos; // MIDIREAD loop_start
    /* 0x10 */ unsigned char unk10; // +0x10..+0x13 is MIDIREAD's seq_end pointer
    /* 0x11 */ unsigned char unk11;
    /* 0x12 */ unsigned char channel; // no access through this field; see unk10
    /* 0x13 */ unsigned char unk13;
    /* 0x14 */ unsigned char play_mode; // set to 1 by Snd_SetPlayMode, 0 when the sequence stops
    /* 0x15 */ unsigned char unk15;
    /* 0x16 */ unsigned char unk16; // MIDIREAD running_status
    /* 0x17 */ unsigned char unk17; // current MIDI channel
    /* 0x18 */ unsigned char unk18;
    /* 0x19 */ unsigned char unk19;
    /* 0x1A */ unsigned char unk1A;
    /* 0x1B */ unsigned char unk1B;
    /* 0x1C */ unsigned char unk1C; // zeroed by _SsSeqGetEof on a repeat
    /* 0x1D */ unsigned char unk1D;
    /* 0x1E */ unsigned char unk1E;
    /* 0x1F */ unsigned char unk1F;
    /* 0x20 */ unsigned char unk20; // requested play count, 0 = endless
    /* 0x21 */ unsigned char unk21; // plays completed
    /* 0x22 */ unsigned char unk22; // next sequence number, 0xFF = none
    /* 0x23 */ unsigned char unk23; // next sep number
    /* 0x24 */ unsigned short unk24;
    /* 0x26 */ unsigned char unk26; // VAB id
    /* 0x27 */ unsigned char panpot[16]; // pan per channel
    /* 0x37 */ unsigned char programs[16]; // program per channel
    /* 0x47 */ unsigned char unk47;
    /* 0x48 */ short vol_l; // crescendo/decrescendo: limit for elapsed ticks * rate (negative rates)
    /* 0x4A */ short vol_r; // crescendo/decrescendo: counter lowered by each step
    /* 0x4C */ short unk4C; // crescendo/decrescendo rate, see _SsSndCrescendo
    /* 0x4E */ short unk4E;
    /* 0x50 */ short unk50;
    /* 0x52 */ short unk52; // MIDIREAD tick_count
    /* 0x54 */ short unk54; // MIDIREAD tick_len
    /* 0x56 */ short unk56;
    /* 0x58 */ unsigned short voll; // left volume; _SsVmSetSeqVol compares it unsigned and caps it at 127
    /* 0x5A */ unsigned short volr; // right volume, capped the same way
    /* 0x5C */ short unk5C; // left volume as read back at the end of each crescendo/decrescendo call
    /* 0x5E */ short unk5E; // right volume, same
    /* 0x60 */ short vol[16]; // volume per channel
    /* 0x80 */ unsigned long unk80; // low halfword: one bit per channel, a set bit blocks key-on (_SsNoteOn)
    /* 0x84 */ long unk84;
    /* 0x88 */ long delta_value; // zeroed by _SsSeqGetEof on a repeat
    /* 0x8C */ long unk8c;
    /* 0x90 */ long unk90; // MIDIREAD delta_time
    /* 0x94 */ unsigned long unk94;
    /* 0x98 */ unsigned int flags; // 0x10 = crescendo, 0x20 = decrescendo; 1/2/4/8/0x200/0x400: PLAYMODE, MIDIREAD
    /* 0x9C */ int v_time_l; // crescendo/decrescendo total ticks
    /* 0xA0 */ int v_time_r; // crescendo/decrescendo remaining ticks
    /* 0xA4 */ unsigned long unkA4;
    /* 0xA8 */ long unkA8;
    /* 0xAC */ long unkAC;
};

extern struct SeqStruct* _ss_score[32];
extern long _snd_ev_flag; // SsUtKeyOn/Off(V) return -1 while it is 1, and hold it at 1 while they run

/*
    store voll/volr as the score volume (each capped at 127), then recompute the left/right volume
    shadow registers of every voice below _SsVmMaxVoice that was keyed with seq_sep_no, and mark
    them dirty.  calls _SsVmVSetUp for each such voice, passing the record's vabId and unk10 (not
    prog), and ignores the result.  arg3 is ignored.  returns seq_sep_no
 */
short _SsVmSetSeqVol(short seq_sep_no, unsigned short voll, unsigned short volr, short arg3);

/*
    latch seq_sep_no in _svm_cur and copy the score volume to *voll / *volr.  returns seq_sep_no
 */
short _SsVmGetSeqVol(short seq_sep_no, short* voll, short* volr);

/*
    latch seq_sep_no in _svm_cur and return the score's left volume
 */
short _SsVmGetSeqLVol(short seq_sep_no);

/*
    latch seq_sep_no in _svm_cur and return the score's right volume
 */
short _SsVmGetSeqRVol(short seq_sep_no);

/*
    call _SsVmKeyOffNow for every voice below _SsVmMaxVoice that was keyed with seq_sep_no
 */
void _SsVmSeqKeyOff(short seq_sep_no);

/* voice manager (VM_ALOC1/VM_ALOC2/VM_F/VM_INIT) */

// voice-manager record (_svm_voice), 0x36 bytes
struct SpuVoice
{
    /* 0x00 */ short unk0; // VAG index being played, 0xFF = noise tone
    /* 0x02 */ short unk2; // age: _SsVmAlloc increments every voice's and zeroes the chosen one's
    /* 0x04 */ short unk04; // pitch set by _SsVmKeyOnNow, 10 for a noise voice, cleared on key off
    /* 0x06 */ unsigned short unk6; // envelope level read by _SsVmFlush; _SsVmDoAllocate presets 0x7FFF
    /* 0x08 */ short unk8; // key-on volume of a sequence note
    /* 0x0A */ char unka; // key-on pan
    /* 0x0B */ char unkb;
    /* 0x0C */ short unkc; // score channel of a sequence note, indexes SeqStruct.vol[]
    /* 0x0E */ short note;
    /* 0x10 */ short unke; // seq_sep_no that keyed the voice (0x21 from SsUtKeyOn/V and _SsVmSeKeyOn)
    /* 0x12 */ short unk10; // _svm_cur.field_7_fake_program at key on: 16-tone block index into _svm_tn
    /* 0x14 */ short prog;
    /* 0x16 */ short tone;
    /* 0x18 */ short vabId;
    /* 0x1A */ short unk18; // priority
    /* 0x1C */ unsigned char pad4[1];
    /* 0x1D */ unsigned char unk1b; // 0 = free, 1 = allocated, 2 = noise voice
    /* 0x1E */ short auto_vol; // nonzero: _SsVmFlush calls _autovol for the voice
    /* 0x20 */ short unk1e; // +0x20..+0x26: _SsVmInit clears them, no other access in these members
    /* 0x22 */ short unk20;
    /* 0x24 */ short unk22;
    /* 0x26 */ short start_vol;
    /* 0x28 */ short end_vol; // no access in these members
    /* 0x2A */ short auto_pan; // nonzero: _SsVmFlush calls _autopan for the voice
    /* 0x2C */ short unk2a; // +0x2C..+0x32: _SsVmInit clears them, no other access in these members
    /* 0x2E */ short unk2c;
    /* 0x30 */ short unk2e;
    /* 0x32 */ short start_pan;
    /* 0x34 */ short end_pan; // no access in these members
};

/* current-voice state (_svm_cur) */
struct struct_svm
{
    /* 0x00 */ char prog_tones;
    /* 0x01 */ char vabId;
    /* 0x02 */ char note;
    /* 0x03 */ char fine;
    /* 0x04 */ char volume;
    /* 0x05 */ char pan;
    /* 0x06 */ char prog;
    /* 0x07 */ char field_7_fake_program;
    /* 0x08 */ char field_8_unknown;
    /* 0x09 */ char field_0x9;
    /* 0x0A */ char mvol;
    /* 0x0B */ char mpan;
    /* 0x0C */ char tone;
    /* 0x0D */ char tone_vol;
    /* 0x0E */ char tone_pan;
    /* 0x0F */ char tone_prior;
    /* 0x10 */ char tone_center;
    /* 0x11 */ unsigned char tone_shift;
    /* 0x12 */ char tone_min;
    /* 0x13 */ char tone_max;
    /* 0x14 */ unsigned char tone_mode;
    /* 0x15 */ unsigned char pad;
    /* 0x16 */ short seq_sep_no;
    /* 0x18 */ short tone_vag_idx;
    /* 0x1A */ short voice;
    /* 0x1C */ short voiceOffset;
    /* 0x1E */ short field_0x1E;
};

extern struct SpuVoice _svm_voice[NUM_VOICES];
extern struct struct_svm _svm_cur;
extern char _SsVmMaxVoice;

/*
    pick a free voice; otherwise, among the voices of the lowest priority not above the current
    tone's priority, the one with the smallest envelope level (on a tie, the greatest age).
    returns the voice number (_SsVmMaxVoice when none).  a picked voice gets age 0 and the tone's
    priority (all others age by 1), and SPU noise is switched off if it was the noise voice.
    auto_pan of the returned index is cleared even when none was picked (with _SsVmMaxVoice 24
    that index is past the end of _svm_voice).  UT_KEY and VM_KEY pass an argument, which is
    ignored
 */
char _SsVmAlloc();

/*
    prepare voice _svm_cur.voice (picked by _SsVmAlloc, or given to SsUtKeyOnV): preset its
    envelope level to 0x7FFF, remove it from the envelope history, and put the sample start
    address and ADSR1 / ADSR2 + _svm_damper in the register shadow.  also stores voice * 8 in
    _svm_cur.voiceOffset and the _svm_tn index in field_0x1E.  the tone is looked up with
    _svm_cur.field_7_fake_program (byte 0x07), not prog (byte 0x06)
 */
void _SsVmDoAllocate(void);

/*
    read every voice's envelope and log which are zero and, when _svm_auto_kof_mode is 0, free
    those silent in history entries 0..14 (entry 15 is not tested); drop pending key-ons that also
    have a key off pending; run the auto-volume / auto-pan callbacks; write the dirty shadow
    registers through sub_8007F478; then send the key-off, key-on and reverb masks to SpuSetKey /
    SpuSetReverbVoice and clear the key-off and key-on masks
 */
void _SsVmFlush(void);

/*
    initialise the voice manager for voiceCount voices (at most 24): clear the register shadow and
    VAB bookkeeping, call SpuInitMalloc, then for each voice reset its record, load silent SPU
    attributes through sub_8007F478 and call _SsVmKeyOffNow.  finally reset the key and reverb
    masks (_svm_okof2 is not cleared) and mode variables, and call _SsVmFlush
 */
void _SsVmInit();

/* voice-manager key on/off, pitch bend (VM_KEY/VM_NOWOF/VM_NOWON/VM_PB) */

/* PsyQ LIBSND.H VAB attribute records (sizes 0x20 / 0x10 / 0x20) */
typedef struct VabHdr
{
    long form;
    long ver;
    long id;
    unsigned long fsize;
    unsigned short reserved0;
    unsigned short ps;
    unsigned short ts;
    unsigned short vs;
    unsigned char mvol;
    unsigned char pan;
    unsigned char attr1;
    unsigned char attr2;
    unsigned long reserved1;
} VabHdr;

typedef struct ProgAtr
{
    unsigned char tones;
    unsigned char mvol;
    unsigned char prior;
    unsigned char mode;
    unsigned char mpan;
    char reserved0;
    short attr;
    unsigned long reserved1;
    unsigned long reserved2;
} ProgAtr;

typedef struct VagAtr
{
    unsigned char prior;
    unsigned char mode;
    unsigned char vol;
    unsigned char pan;
    unsigned char center;
    unsigned char shift;
    unsigned char min;
    unsigned char max;
    unsigned char vibW;
    unsigned char vibT;
    unsigned char porW;
    unsigned char porT;
    unsigned char pbmin;
    unsigned char pbmax;
    unsigned char reserved1;
    unsigned char reserved2;
    unsigned short adsr1;
    unsigned short adsr2;
    short prog;
    short vag;
    short reserved[4];
} VagAtr;

extern VabHdr* _svm_vh;
extern ProgAtr* _svm_pg;
extern VagAtr* _svm_tn;
extern short _svm_stereo_mono;
extern unsigned short _svm_okon1;
extern unsigned short _svm_okon2;
extern unsigned short _svm_okof1;
extern unsigned short _svm_okof2;
extern unsigned short _svm_orev1;
extern unsigned short _svm_orev2;
extern short _svm_sreg_buf[NUM_VOICES * 8]; /* SPU voice register shadow, 8 halfwords per voice */
extern char _svm_sreg_dirty[NUM_VOICES];

/*
    not defined in these members.  SsUtKeyOn, SsUtKeyOnV and _SsVmKeyOn treat a nonzero return as
    failure, and on success go on to read the VAB tables and _svm_cur for vabId / prog;
    _SsVmPitchBend and _SsVmSetSeqVol ignore the result
 */
int _SsVmVSetUp(short vabId, short prog);

/*
    note on: key each tone chosen by _SsVmSelectToneAndVag on a voice from _SsVmAlloc.  voll is the
    volume, scaled by the score's channel volume unless seq_sep_no is 0x21; volr is used as the
    pan.  voll == 0 does _SsVmKeyOff instead.  returns the mask of voices keyed, or -1 on setup
    failure, a bad program index or when a tone gets no voice; for voll == 0, the _SsVmKeyOff count
 */
int _SsVmKeyOn(short seq_sep_no, short vabId, short prog, unsigned short note, unsigned short voll, unsigned short volr);

/*
    key off every voice whose note, prog, seq_sep_no and vabId all match (noise voices through
    sub_80083638).  returns the number of voices matched
 */
int _SsVmKeyOff(short seq_sep_no, short vabId, short prog, unsigned short note);

/*
    start sample voice _svm_cur.voice: compute left/right volume from the VAB, program, tone and
    pans (for seq_sep_no other than 0x21 also scaled by the score volume, then squared), put the
    volumes and pitch in the register shadow (pitch also in the record's unk04), set or clear the
    voice's reverb bit from the tone mode and queue its key on, cancelling a pending key off.
    vagCount is ignored
 */
void _SsVmKeyOnNow(unsigned char vagCount, unsigned short pitch);

/*
    key off voice _svm_cur.voice: clear its state, pitch and VAG index, queue the key off and
    cancel pending key-ons that have a queued key off.  mode is ignored
 */
void _SsVmKeyOffNow(int mode);

/*
    if the voice was keyed with this seq_sep_no, vabId and prog, set its shadow pitch for bend
    value pbend (0x40 = none; range from the tone's pbmax / pbmin) and return 1, else return 0.
    the tone is looked up with the current _svm_cur.field_7_fake_program, not the record's unk10;
    on a match _svm_cur.tone and voice are also set
 */
short _SsVmPBVoice(short voice, short seq_sep_no, short vabId, short prog, unsigned short pbend);

/*
    does nothing
 */
void KeyOnCheck(void);

/* SPU voice attributes (UT_AKO) */

/* PsyQ libspu.h SpuVolume / SpuVoiceAttr (0x40 bytes) and its mask bits */
#ifndef SPU_VOICE_ATTR_DEFINED
#define SPU_VOICE_ATTR_DEFINED
typedef struct
{
    short left;
    short right;
} SpuVolume;

typedef struct
{
    /* 0x00 */ unsigned long voice;
    /* 0x04 */ unsigned long mask;
    /* 0x08 */ SpuVolume volume;
    /* 0x0C */ SpuVolume volmode;
    /* 0x10 */ SpuVolume volumex;
    /* 0x14 */ unsigned short pitch;
    /* 0x16 */ unsigned short note;
    /* 0x18 */ unsigned short sample_note;
    /* 0x1A */ short envx;
    /* 0x1C */ unsigned long addr;
    /* 0x20 */ unsigned long loop_addr;
    /* 0x24 */ long a_mode;
    /* 0x28 */ long s_mode;
    /* 0x2C */ long r_mode;
    /* 0x30 */ unsigned short ar;
    /* 0x32 */ unsigned short dr;
    /* 0x34 */ unsigned short sr;
    /* 0x36 */ unsigned short rr;
    /* 0x38 */ unsigned short sl;
    /* 0x3A */ unsigned short adsr1;
    /* 0x3C */ unsigned short adsr2;
} SpuVoiceAttr;

#define SPU_VOICE_VOLL        (1 << 0)
#define SPU_VOICE_VOLR        (1 << 1)
#define SPU_VOICE_VOLMODEL    (1 << 2)
#define SPU_VOICE_VOLMODER    (1 << 3)
#define SPU_VOICE_PITCH       (1 << 4)
#define SPU_VOICE_NOTE        (1 << 5)
#define SPU_VOICE_SAMPLE_NOTE (1 << 6)
#define SPU_VOICE_WDSA        (1 << 7)
#define SPU_VOICE_ADSR_AMODE  (1 << 8)
#define SPU_VOICE_ADSR_SMODE  (1 << 9)
#define SPU_VOICE_ADSR_RMODE  (1 << 10)
#define SPU_VOICE_ADSR_AR     (1 << 11)
#define SPU_VOICE_ADSR_DR     (1 << 12)
#define SPU_VOICE_ADSR_SR     (1 << 13)
#define SPU_VOICE_ADSR_RR     (1 << 14)
#define SPU_VOICE_ADSR_SL     (1 << 15)
#define SPU_VOICE_LSAX        (1 << 16)
#define SPU_VOICE_ADSR_ADSR1  (1 << 17)
#define SPU_VOICE_ADSR_ADSR2  (1 << 18)
#endif

/* libspu's SPU register block pointer (-> 0x1F801C00) and
 * per-voice centre notes.
 * The register file is MMIO: volatile halfwords, 8 per voice (16-byte stride). */
union SpuUnion
{
    volatile unsigned short raw[0x100];
};
extern union SpuUnion* _spu_RXX;
extern unsigned short _spu_voice_centerNote[];

/*
    not defined in these members.  sub_8007F478 passes it a voice's start-address (pos | 3) or
    loop-address (pos | 7) register index and the address
 */
unsigned long _spu_FsetRXXa(unsigned long offset, unsigned long unit);
// _spu_note2pitch by address name; UT_AKO calls it as _spu_note2pitch, nothing here uses this one
unsigned short sub_80079BD0(unsigned short, unsigned short, unsigned short, unsigned short);

/*
    SPU voice-attribute setter: for each of the 24 voices selected in
    attr->voice, write the fields selected by attr->mask (mask 0 = all fields) to the SPU
    registers through _spu_RXX (sample_note only goes to _spu_voice_centerNote; the note field
    writes the pitch computed from it), then spin in a short delay loop.  also called by
    _SsVmFlush and _SsVmInit
 */
void sub_8007F478(SpuVoiceAttr* attr);

/*
    for each voice below _SsVmMaxVoice: reset part of its record, load silent attributes through
    sub_8007F478 and call _SsVmKeyOffNow.  mode is ignored
 */
void SsUtAllKeyOff(short mode);

/* sequencer/utility members (SSDECRES/MIDINOTE/PLAYMODE/CRES/DECRES/
 * MIDIREAD/SSVOL/UT_KEY/UT_KEYV/UT_VVOL) */

/*
    start voice (set up by the caller in _svm_cur) on the SPU noise generator (VM_NO1)
 */
void vmNoiseOn(char voice);

unsigned short func_80083010(unsigned short note, unsigned short fine); // address-named note2pitch2, not used here

/*
    not defined in these members; _SsVmKeyOn passes the result to _SsVmKeyOnNow as the pitch
 */
unsigned short note2pitch(void);

/*
    not defined in these members; SsUtKeyOn, SsUtKeyOnV and _SsVmPBVoice use the result for note
    and fine as an SPU pitch
 */
unsigned short note2pitch2(unsigned short note, unsigned short fine);

/*
    stop a noise voice: clear the voice record's pitch and state and switch SPU
    noise off for all 24 voices.  no key off is queued and the record's VAG index is left as it
    is.  called by _SsVmKeyOff and SsUtKeyOff for a voice whose VAG index is 0xFF
 */
void sub_80083638(char voice);

/*
    not defined in these members.  SsUtGetVVol and SsUtGetDetVVol read a voice's volume with it
 */
void SpuGetVoiceVolume(int vNum, short* volL, short* volR);

/*
    one crescendo tick for a score (flags bit 0x10).  v_time_r counts the remaining ticks.  rate
    unk4C > 0: every unk4C ticks lower vol_r by 1 and, if it is still above 0, raise the volume by
    1.  rate < 0: every tick add unk4C to vol_r and, unless it went below 0, raise the volume by
    -unk4C, but only while elapsed ticks * -unk4C is below vol_l; if that rise would take both
    channels to 127 or more the volume is set to 127.  if vol_r goes below 0 the volume is also
    set to 127.  rate 0 only counts ticks.  the bit is cleared when the ticks run out, when vol_r
    drops to 0 or below, or when the volume is set to 127.  the current volume is read into
    unk5C/unk5E on every call
 */
void _SsSndCrescendo(short sep_access_num, short seq_num);

/*
    one decrescendo tick (flags bit 0x20), using the same fields and vol_r / vol_l conditions as
    _SsSndCrescendo: lower the volume by 1 every unk4C ticks, or by -unk4C every tick; if vol_r
    goes below 0 the volume is set to 0.  a step that finds either channel already at 0 ends the
    ramp instead.  with a negative rate the step is not clamped at 0 and uses the volumes read
    before it, even right after both were set to 0: a negative result is taken as unsigned by
    _SsVmSetSeqVol and capped at 127
 */
void _SsSndDecrescendo(short sep_access_num, short seq_num);

/*
    MIDI note-on for the score's current channel, using that channel's program and pan.  velocity
    0 is a key-off; otherwise the key-on is skipped while the channel's bit is set in the halfword
    channel mask at score+0x80
 */
void _SsNoteOn(short sep_no, short seq_no, unsigned char note, unsigned char vol);

/*
    set the score volume (SsSeqSetVol uses sep 0 of a plain sequence number): when the score's
    flags word is exactly 1 it goes through _SsVmSetSeqVol, otherwise it is only stored in
    voll/volr
 */
void _SsSndSetVol(short sep_access_num, short seq_num, short voll, short volr);
void SsSeqSetVol(short seq_access_num, short voll, short volr);
void SsSepSetVol(short sep_access_num, short seq_num, short voll, short volr);

/*
    run one tick of one sequence: count down the pending delta time, or, once it is within one
    tick's length, read events until their deltas fill the tick and keep the remainder.  the
    early return in that second case can never be taken
 */
void _SsSeqPlay(short seq, short sep);

/*
    handle the end of a sequence: count the play and rewind (to the loop start when flags bit
    0x400 is set) while plays remain; otherwise stop, start the queued next sep if any, and key off
    the sequence's voices (_SsVmSeqKeyOff runs twice when a next sep was started).  the third
    argument is ignored
 */
void _SsSeqGetEof(short seq, short sep, unsigned char dummy);

/*
    read one MIDI event (with running status) and dispatch it through SsFCALL.  returns 1 for the
    end-of-track meta event; -1, after calling _SsSeqGetEof, when the byte just read is the one at
    the sequence-end pointer and flags has both bits of 0x401; else 0.  0xA0 and 0xD0 status bytes
    are not handled: no data is consumed and the running status is unchanged
 */
int _SsGetSeqData(short seq, short sep);

#endif
