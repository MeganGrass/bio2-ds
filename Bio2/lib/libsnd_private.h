/* libsnd_private.h - private declarations shared by the project's LIBSND
 * members. */
#ifndef LIBSND_PRIVATE_H
#define LIBSND_PRIVATE_H

#define NUM_VOICES 24

#ifndef SEQ_STRUCT_DEFINED
#define SEQ_STRUCT_DEFINED
struct SeqStruct
{
    /* 0x00 */ unsigned char* unk0;         // read pointer
    /* 0x04 */ unsigned char* read_pos;     // sequence start, which Snd_SetPlayMode rewinds to
    /* 0x08 */ unsigned char* next_sep_pos; // next pointer
    /* 0x0C */ unsigned char* loop_pos;     // loop start
    /* 0x10 */ unsigned char unk10;         // +0x10..+0x13 is the sequence-end pointer
    /* 0x11 */ unsigned char unk11;         // sequence-end pointer
    /* 0x12 */ unsigned char channel;       // sequence-end pointer; not accessed through this name
    /* 0x13 */ unsigned char unk13;         // sequence-end pointer
    /* 0x14 */ unsigned char play_mode;     // set to 1 by Snd_SetPlayMode, 0 when the sequence stops
    /* 0x15 */ unsigned char unk15;         // unidentified
    /* 0x16 */ unsigned char unk16;         // running status
    /* 0x17 */ unsigned char unk17;         // current MIDI channel
    /* 0x18 */ unsigned char unk18;         // unidentified
    /* 0x19 */ unsigned char unk19;         // unidentified
    /* 0x1A */ unsigned char unk1A;         // unidentified
    /* 0x1B */ unsigned char unk1B;         // unidentified
    /* 0x1C */ unsigned char unk1C;         // zeroed by _SsSeqGetEof on a repeat
    /* 0x1D */ unsigned char unk1D;         // unidentified
    /* 0x1E */ unsigned char unk1E;         // unidentified
    /* 0x1F */ unsigned char unk1F;         // unidentified
    /* 0x20 */ unsigned char unk20;         // requested play count, 0 = endless
    /* 0x21 */ unsigned char unk21;         // plays completed
    /* 0x22 */ unsigned char unk22;         // next sequence number, 0xFF = none
    /* 0x23 */ unsigned char unk23;         // next sep number
    /* 0x24 */ unsigned short unk24;        // unidentified
    /* 0x26 */ unsigned char unk26;         // VAB id
    /* 0x27 */ unsigned char panpot[16];    // pan per channel
    /* 0x37 */ unsigned char programs[16];  // program per channel
    /* 0x47 */ unsigned char unk47;         // unidentified
    /* 0x48 */ short vol_l;                 // crescendo/decrescendo: limit for elapsed ticks * rate (negative rates)
    /* 0x4A */ short vol_r;                 // crescendo/decrescendo: counter lowered by each step
    /* 0x4C */ short unk4C;                 // crescendo/decrescendo rate, see _SsSndCrescendo
    /* 0x4E */ short unk4E;                 // unidentified
    /* 0x50 */ short unk50;                 // unidentified
    /* 0x52 */ short unk52;                 // tick count
    /* 0x54 */ short unk54;                 // tick length
    /* 0x56 */ short unk56;                 // unidentified
    /* 0x58 */ unsigned short voll;         // left volume; _SsVmSetSeqVol compares it unsigned and caps it at 127
    /* 0x5A */ unsigned short volr;         // right volume, capped the same way
    /* 0x5C */ short unk5C;                 // left volume read back at the end of each crescendo/decrescendo call
    /* 0x5E */ short unk5E;                 // right volume, same
    /* 0x60 */ short vol[16];               // volume per channel
    /* 0x80 */ unsigned long unk80;         // low halfword: one bit per channel, a set bit blocks key-on (_SsNoteOn)
    /* 0x84 */ long unk84;                  // unidentified
    /* 0x88 */ long delta_value;            // zeroed by _SsSeqGetEof on a repeat
    /* 0x8C */ long unk8c;                  // unidentified
    /* 0x90 */ long unk90;                  // delta time
    /* 0x94 */ unsigned long unk94;         // unidentified
    /* 0x98 */ unsigned int flags;          // 0x10 = crescendo, 0x20 = decrescendo; 1/2/4/8/0x200/0x400 are play-mode bits
    /* 0x9C */ int v_time_l;                // crescendo/decrescendo total ticks
    /* 0xA0 */ int v_time_r;                // crescendo/decrescendo remaining ticks
    /* 0xA4 */ unsigned long unkA4;         // unidentified
    /* 0xA8 */ long unkA8;                  // unidentified
    /* 0xAC */ long unkAC;                  // unidentified
};
#endif

extern struct SeqStruct* _ss_score[32];
extern long _snd_ev_flag;

struct SpuVoice
{
    /* 0x00 */ short unk0;            // VAG index being played, 0xFF = noise tone
    /* 0x02 */ short unk2;            // age: _SsVmAlloc increments every voice's and zeroes the chosen one's
    /* 0x04 */ short unk04;           // pitch set by _SsVmKeyOnNow, 10 for a noise voice, cleared on key off
    /* 0x06 */ unsigned short unk6;   // envelope level read by _SsVmFlush; _SsVmDoAllocate presets 0x7FFF
    /* 0x08 */ short unk8;            // key-on volume of a sequence note
    /* 0x0A */ char unka;             // key-on pan
    /* 0x0B */ char unkb;             // unidentified
    /* 0x0C */ short unkc;            // score channel of a sequence note, indexes SeqStruct.vol[]
    /* 0x0E */ short note;            // key-on note
    /* 0x10 */ short unke;            // seq_sep_no that keyed the voice (0x21 from SsUtKeyOn/V and _SsVmSeKeyOn)
    /* 0x12 */ short unk10;           // _svm_cur.field_7_fake_program at key on: 16-tone block index into _svm_tn
    /* 0x14 */ short prog;            // key-on program
    /* 0x16 */ short tone;            // key-on tone
    /* 0x18 */ short vabId;           // key-on VAB id
    /* 0x1A */ short unk18;           // priority
    /* 0x1C */ unsigned char pad4[1]; // padding
    /* 0x1D */ unsigned char unk1b;   // 0 = free, 1 = allocated, 2 = noise voice
    /* 0x1E */ short auto_vol;        // nonzero: _SsVmFlush calls _autovol for the voice
    /* 0x20 */ short unk1e;           // +0x20..+0x26: _SsVmInit clears them, no other access in these members
    /* 0x22 */ short unk20;           // see unk1e
    /* 0x24 */ short unk22;           // see unk1e
    /* 0x26 */ short start_vol;       // see unk1e
    /* 0x28 */ short end_vol;         // no access in these members
    /* 0x2A */ short auto_pan;        // nonzero: _SsVmFlush calls _autopan for the voice
    /* 0x2C */ short unk2a;           // +0x2C..+0x32: _SsVmInit clears them, no other access in these members
    /* 0x2E */ short unk2c;           // see unk2a
    /* 0x30 */ short unk2e;           // see unk2a
    /* 0x32 */ short start_pan;       // see unk2a
    /* 0x34 */ short end_pan;         // no access in these members
};

struct struct_svm
{
    /* 0x00 */ char prog_tones;           // tone count of the program
    /* 0x01 */ char vabId;                // VAB id
    /* 0x02 */ char note;                 // note
    /* 0x03 */ char fine;                 // fine pitch
    /* 0x04 */ char volume;               // key-on volume
    /* 0x05 */ char pan;                  // key-on pan
    /* 0x06 */ char prog;                 // program
    /* 0x07 */ char field_7_fake_program; // program number used to look up the tone in _svm_tn
    /* 0x08 */ char field_8_unknown;      // unidentified
    /* 0x09 */ char field_0x9;            // unidentified
    /* 0x0A */ char mvol;                 // program master volume
    /* 0x0B */ char mpan;                 // program master pan
    /* 0x0C */ char tone;                 // tone index
    /* 0x0D */ char tone_vol;             // tone volume
    /* 0x0E */ char tone_pan;             // tone pan
    /* 0x0F */ char tone_prior;           // tone priority
    /* 0x10 */ char tone_center;          // tone centre note
    /* 0x11 */ unsigned char tone_shift;  // tone fine shift
    /* 0x12 */ char tone_min;             // tone lowest note
    /* 0x13 */ char tone_max;             // tone highest note
    /* 0x14 */ unsigned char tone_mode;   // tone mode
    /* 0x15 */ unsigned char pad;         // padding
    /* 0x16 */ short seq_sep_no;          // score: sequence in the low byte, SEP in the high byte
    /* 0x18 */ short tone_vag_idx;        // tone VAG index
    /* 0x1A */ short voice;               // voice number
    /* 0x1C */ short voiceOffset;         // voice * 8, index into _svm_sreg_buf
    /* 0x1E */ short field_0x1E;          // _svm_tn index set by _SsVmDoAllocate
};

extern struct SpuVoice _svm_voice[NUM_VOICES];
extern struct struct_svm _svm_cur;
extern char _SsVmMaxVoice;

typedef struct VabHdr
{
    long form;                // format id
    long ver;                 // version
    long id;                  // VAB id
    unsigned long fsize;      // file size
    unsigned short reserved0; // reserved
    unsigned short ps;        // program count
    unsigned short ts;        // tone count
    unsigned short vs;        // VAG count
    unsigned char mvol;       // master volume
    unsigned char pan;        // master pan
    unsigned char attr1;      // user attribute 1
    unsigned char attr2;      // user attribute 2
    unsigned long reserved1;  // reserved
} VabHdr;

typedef struct ProgAtr
{
    unsigned char tones;     // tone count
    unsigned char mvol;      // program volume
    unsigned char prior;     // priority
    unsigned char mode;      // mode
    unsigned char mpan;      // program pan
    char reserved0;          // reserved
    short attr;              // attribute
    unsigned long reserved1; // reserved
    unsigned long reserved2; // reserved
} ProgAtr;

typedef struct VagAtr
{
    unsigned char prior;     // priority
    unsigned char mode;      // mode
    unsigned char vol;       // volume
    unsigned char pan;       // pan
    unsigned char center;    // centre note
    unsigned char shift;     // fine shift
    unsigned char min;       // lowest note
    unsigned char max;       // highest note
    unsigned char vibW;      // vibrato width
    unsigned char vibT;      // vibrato time
    unsigned char porW;      // portamento width
    unsigned char porT;      // portamento time
    unsigned char pbmin;     // pitch bend down range
    unsigned char pbmax;     // pitch bend up range
    unsigned char reserved1; // reserved
    unsigned char reserved2; // reserved
    unsigned short adsr1;    // ADSR1
    unsigned short adsr2;    // ADSR2
    short prog;              // program number
    short vag;               // VAG index
    short reserved[4];       // reserved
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
extern short _svm_sreg_buf[NUM_VOICES * 8];
extern char _svm_sreg_dirty[NUM_VOICES];

#include <LIBSPU.H>

union SpuUnion
{
    volatile unsigned short raw[0x100]; // SPU register block (0x1F801C00), 16-bit registers
};

extern union SpuUnion* _spu_RXX;
extern unsigned short _spu_voice_centerNote[];

/*
    store voll/volr as the score volume (each capped at 127), then recompute the left/right volume
    shadow registers of every voice below _SsVmMaxVoice that was keyed with seq_sep_no, and mark
    them dirty.  calls _SsVmVSetUp for each such voice, passing the record's vabId and unk10 (not
    prog), and ignores the result

    seq_sep_no  score: sequence in the low byte, SEP in the high byte
    voll        new left volume
    volr        new right volume
    arg3        ignored
    returns     seq_sep_no
 */
short _SsVmSetSeqVol(short seq_sep_no, unsigned short voll, unsigned short volr, short arg3);

/*
    latch seq_sep_no in _svm_cur and copy the score volume to *voll / *volr

    seq_sep_no  score: sequence in the low byte, SEP in the high byte
    voll        receives the left volume
    volr        receives the right volume
    returns     seq_sep_no
 */
short _SsVmGetSeqVol(short seq_sep_no, short* voll, short* volr);

/*
    latch seq_sep_no in _svm_cur and return the score's left volume

    seq_sep_no  score: sequence in the low byte, SEP in the high byte
 */
short _SsVmGetSeqLVol(short seq_sep_no);

/*
    latch seq_sep_no in _svm_cur and return the score's right volume

    seq_sep_no  score: sequence in the low byte, SEP in the high byte
 */
short _SsVmGetSeqRVol(short seq_sep_no);

/*
    call _SsVmKeyOffNow for every voice below _SsVmMaxVoice that was keyed with seq_sep_no

    seq_sep_no  score: sequence in the low byte, SEP in the high byte
 */
void _SsVmSeqKeyOff(short seq_sep_no);

/*
    pick a free voice; otherwise, among the voices of the lowest priority not above the current
    tone's priority, the one with the smallest envelope level (on a tie, the greatest age).
    a picked voice gets age 0 and the tone's priority (all others age by 1), and SPU noise is
    switched off if it was the noise voice.  auto_pan of the returned index is cleared even when
    none was picked (with _SsVmMaxVoice 24 that index is past the end of _svm_voice)

    (unnamed)   ignored; UT_KEY and VM_KEY pass an argument
    returns     the voice number (_SsVmMaxVoice when none)
 */
char _SsVmAlloc(int);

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
    initialise the voice manager: clear the register shadow and VAB bookkeeping, call
    SpuInitMalloc, then for each voice reset its record, load silent SPU attributes through
    sub_8007F478 and call _SsVmKeyOffNow.  finally reset the key and reverb masks (_svm_okof2 is
    not cleared) and mode variables, and call _SsVmFlush

    voiceCount  number of voices to manage, at most 24
 */
void _SsVmInit(unsigned char voiceCount);

/*
    not defined in these members.  SsUtKeyOn, SsUtKeyOnV and _SsVmKeyOn treat a nonzero return as
    failure, and on success go on to read the VAB tables and _svm_cur for vabId / prog;
    _SsVmPitchBend and _SsVmSetSeqVol ignore the result

    vabId       VAB id
    prog        program number
    returns     0 on success
 */
int _SsVmVSetUp(short vabId, short prog);

/*
    note on: key each tone chosen by _SsVmSelectToneAndVag on a voice from _SsVmAlloc.  voll == 0
    does _SsVmKeyOff instead

    seq_sep_no  score; 0x21 for keys not played from a sequence
    vabId       VAB id
    prog        program number
    note        MIDI note
    voll        volume, scaled by the score's channel volume unless seq_sep_no is 0x21
    volr        used as the pan
    returns     mask of voices keyed, -1 on failure; for voll == 0, the _SsVmKeyOff count
 */
int _SsVmKeyOn(short seq_sep_no, short vabId, short prog, unsigned short note, unsigned short voll, unsigned short volr);

/*
    key off every voice whose note, prog, seq_sep_no and vabId all match (noise voices through
    sub_80083638)

    seq_sep_no  score that keyed the voice
    vabId       VAB id
    prog        program number
    note        MIDI note
    returns     number of voices matched
 */
int _SsVmKeyOff(short seq_sep_no, short vabId, short prog, unsigned short note);

/*
    start sample voice _svm_cur.voice: compute left/right volume from the VAB, program, tone and
    pans (for seq_sep_no other than 0x21 also scaled by the score volume, then squared), put the
    volumes and pitch in the register shadow (pitch also in the record's unk04), set or clear the
    voice's reverb bit from the tone mode and queue its key on, cancelling a pending key off

    vagCount    ignored
    pitch       SPU pitch value
 */
void _SsVmKeyOnNow(unsigned char vagCount, unsigned short pitch);

/*
    key off voice _svm_cur.voice: clear its state, pitch and VAG index, queue the key off and
    cancel pending key-ons that have a queued key off

    mode        ignored
 */
void _SsVmKeyOffNow(int mode);

/*
    if the voice was keyed with this seq_sep_no, vabId and prog, set its shadow pitch for bend
    value pbend; on a match _svm_cur.tone and voice are also set.  the tone is looked up with the
    current _svm_cur.field_7_fake_program, not the record's unk10

    voice       voice number
    seq_sep_no  score that keyed the voice
    vabId       VAB id
    prog        program number
    pbend       pitch bend value, 0x40 = none; range from the tone's pbmax / pbmin
    returns     1 on a match, else 0
 */
short _SsVmPBVoice(short voice, short seq_sep_no, short vabId, short prog, unsigned short pbend);

/*
    does nothing
 */
void KeyOnCheck(void);

/*
    not defined in these members.  sub_8007F478 passes it a voice's start-address (pos | 3) or
    loop-address (pos | 7) register index and the address

    offset      SPU register index
    unit        address value
 */
unsigned long _spu_FsetRXXa(unsigned long offset, unsigned long unit);

/*
    _spu_note2pitch by address name; UT_AKO calls it as _spu_note2pitch, nothing here uses this one

    (unnamed)   four unsigned short parameters, unused
 */
unsigned short sub_80079BD0(unsigned short, unsigned short, unsigned short, unsigned short);

/*
    SPU voice-attribute setter: for each of the 24 voices selected in attr->voice, write the
    fields selected by attr->mask (mask 0 = all fields) to the SPU registers through _spu_RXX
    (sample_note only goes to _spu_voice_centerNote; the note field writes the pitch computed from
    it), then spin in a short delay loop.  also called by _SsVmFlush and _SsVmInit

    attr        voice selection, field mask and values
 */
void sub_8007F478(SpuVoiceAttr* attr);

/*
    for each voice below _SsVmMaxVoice: reset part of its record, load silent attributes through
    sub_8007F478 and call _SsVmKeyOffNow

    mode        ignored
 */
void SsUtAllKeyOff(short mode);

/*
    start voice (set up by the caller in _svm_cur) on the SPU noise generator

    voice       voice number
 */
void vmNoiseOn(char voice);

/*
    address-named note2pitch2; not used in these members

    note        MIDI note
    fine        fine pitch
 */
unsigned short func_80083010(unsigned short note, unsigned short fine);

/*
    not defined in these members; _SsVmKeyOn passes the result to _SsVmKeyOnNow as the pitch
 */
unsigned short note2pitch(void);

/*
    not defined in these members; SsUtKeyOn, SsUtKeyOnV and _SsVmPBVoice use the result for note
    and fine as an SPU pitch

    note        MIDI note
    fine        fine pitch
 */
unsigned short note2pitch2(unsigned short note, unsigned short fine);

/*
    stop a noise voice: clear the voice record's pitch and state and switch SPU noise off for all
    24 voices.  no key off is queued and the record's VAG index is left as it is.  called by
    _SsVmKeyOff and SsUtKeyOff for a voice whose VAG index is 0xFF

    voice       voice number
 */
void sub_80083638(char voice);

/*
    one crescendo tick for a score (flags bit 0x10); v_time_r counts the remaining ticks.
    rate unk4C > 0: every unk4C ticks lower vol_r by 1 and, while it is above 0, raise the volume
    by 1.  rate < 0: every tick add unk4C to vol_r and, unless it went below 0, raise the volume
    by -unk4C while elapsed ticks * -unk4C is below vol_l.  the volume is set to 127 when the
    rise would take both channels to 127 or more, or vol_r goes below 0.  rate 0 only counts
    ticks.  the bit is cleared when the ticks run out, vol_r drops to 0 or below, or the volume
    is set to 127.  the current volume is read into unk5C/unk5E on every call

    sep_access_num  SEP number of the score
    seq_num         sequence number of the score
 */
void _SsSndCrescendo(short sep_access_num, short seq_num);

/*
    one decrescendo tick (flags bit 0x20), using the same fields and vol_r / vol_l conditions as
    _SsSndCrescendo: lower the volume by 1 every unk4C ticks, or by -unk4C every tick; if vol_r
    goes below 0 the volume is set to 0.  a step that finds either channel already at 0 ends the
    ramp instead.  with a negative rate the step is not clamped at 0: a negative result is
    taken as unsigned by _SsVmSetSeqVol and capped at 127

    sep_access_num  SEP number of the score
    seq_num         sequence number of the score
 */
void _SsSndDecrescendo(short sep_access_num, short seq_num);

/*
    MIDI note-on for the score's current channel, using that channel's program and pan.  velocity
    0 is a key-off; otherwise the key-on is skipped while the channel's bit is set in the halfword
    channel mask at score+0x80

    sep_no      SEP number of the score
    seq_no      sequence number of the score
    note        MIDI note
    vol         velocity, 0 = key off
 */
void _SsNoteOn(short sep_no, short seq_no, unsigned char note, unsigned char vol);

/*
    set the score volume: when the score's flags word is exactly 1 it goes through
    _SsVmSetSeqVol, otherwise it is only stored in voll/volr

    sep_access_num  SEP number of the score
    seq_num         sequence number of the score
    voll            left volume
    volr            right volume
 */
void _SsSndSetVol(short sep_access_num, short seq_num, short voll, short volr);

/*
    set the volume of a plain sequence: _SsSndSetVol with sep 0

    seq_access_num  sequence number
    voll            left volume
    volr            right volume
 */
void SsSeqSetVol(short seq_access_num, short voll, short volr);

/*
    set the volume of one sequence of a SEP

    sep_access_num  SEP number
    seq_num         sequence number within the SEP
    voll            left volume
    volr            right volume
 */
void SsSepSetVol(short sep_access_num, short seq_num, short voll, short volr);

/*
    run one tick of one sequence: count down the pending delta time, or, once it is within one
    tick's length, read events until their deltas fill the tick and keep the remainder.  the
    early return in that second case can never be taken

    seq         sequence number
    sep         SEP number
 */
void _SsSeqPlay(short seq, short sep);

/*
    handle the end of a sequence: count the play and rewind (to the loop start when flags bit
    0x400 is set) while plays remain; otherwise stop, start the queued next sep if any, and key off
    the sequence's voices (_SsVmSeqKeyOff runs twice when a next sep was started)

    seq         sequence number
    sep         SEP number
    dummy       ignored
 */
void _SsSeqGetEof(short seq, short sep, unsigned char dummy);

/*
    read one MIDI event (with running status) and dispatch it through SsFCALL.  0xA0 and 0xD0
    status bytes are not handled: no data is consumed and the running status is unchanged

    seq         sequence number
    sep         SEP number
    returns     1 for the end-of-track meta event; -1, after calling _SsSeqGetEof, when the byte
                just read is the one at the sequence-end pointer and flags has both bits of
                0x401; else 0
 */
int _SsGetSeqData(short seq, short sep);

/*
    not defined in these members; reads a variable-length MIDI delta time

    seq         sequence number
    sep         SEP number
    returns     delta time in ticks
 */
long _SsReadDeltaValue(short seq, short sep);

/*
    not defined in these members; switches to the queued next sequence when a sequence ends

    seq         sequence number
    sep         SEP number
 */
void _SsSndNextSep(short seq, short sep);

/*
    not defined in these members; called by the decrescendo setup with the lower of the two volumes

    sep_access_num  SEP number
    seq_num         sequence number
    vol             target volume
    v_time          duration in ticks
 */
void _SsSndSetVolData(short sep_access_num, short seq_num, short vol, long v_time);

/*
    not defined in these members; fills the tone and VAG index lists for the current key-on

    toneIdx     receives the tone indexes
    vagIdx      receives the VAG indexes
    returns     number of entries filled
 */
unsigned char _SsVmSelectToneAndVag(unsigned char* toneIdx, unsigned char* vagIdx);

/*
    not defined in these members; _SsVmInit calls it with 0

    flag        transfer flag
 */
void _spu_setInTransfer(long flag);

#endif
