/* libsnd_private.h - private declarations shared by the retail LIBSND member
 * reconstructions under src-retail/sdk/libsnd/ (see docs/RETAIL_SDK_C_BRIEF.md).
 * Field names follow the byte-matched psyz libsnd (PsyQ 4.0) where the role is
 * the same; layouts are derived from the retail accesses.  Shared by several
 * agents: ADD declarations, never rewrite this file whole. */
#ifndef RETAIL_LIBSND_PRIVATE_H
#define RETAIL_LIBSND_PRIVATE_H

#define NUM_VOICES 24

/* 0xB0-byte sequence score (retail stride: seq*11*16) */
struct SeqStruct
{
    /* 0x00 */ unsigned char* unk0;
    /* 0x04 */ unsigned char* read_pos;
    /* 0x08 */ unsigned char* next_sep_pos;
    /* 0x0C */ unsigned char* loop_pos;
    /* 0x10 */ unsigned char unk10;
    /* 0x11 */ unsigned char unk11;
    /* 0x12 */ unsigned char channel;
    /* 0x13 */ unsigned char unk13;
    /* 0x14 */ unsigned char play_mode;
    /* 0x15 */ unsigned char unk15;
    /* 0x16 */ unsigned char unk16;
    /* 0x17 */ unsigned char unk17;
    /* 0x18 */ unsigned char unk18;
    /* 0x19 */ unsigned char unk19;
    /* 0x1A */ unsigned char unk1A;
    /* 0x1B */ unsigned char unk1B;
    /* 0x1C */ unsigned char unk1C;
    /* 0x1D */ unsigned char unk1D;
    /* 0x1E */ unsigned char unk1E;
    /* 0x1F */ unsigned char unk1F;
    /* 0x20 */ unsigned char unk20;
    /* 0x21 */ unsigned char unk21;
    /* 0x22 */ unsigned char unk22;
    /* 0x23 */ unsigned char unk23;
    /* 0x24 */ unsigned short unk24;
    /* 0x26 */ unsigned char unk26;
    /* 0x27 */ unsigned char panpot[16];
    /* 0x37 */ unsigned char programs[16];
    /* 0x47 */ unsigned char unk47;
    /* 0x48 */ short vol_l;
    /* 0x4A */ short vol_r;
    /* 0x4C */ short unk4C;
    /* 0x4E */ short unk4E;
    /* 0x50 */ short unk50;
    /* 0x52 */ short unk52;
    /* 0x54 */ short unk54;
    /* 0x56 */ short unk56;
    /* 0x58 */ unsigned short voll; /* unsigned: VM_SEQ caps it with sltiu 0x7F (4.0: 0x80) */
    /* 0x5A */ unsigned short volr;
    /* 0x5C */ short unk5C;
    /* 0x5E */ short unk5E;
    /* 0x60 */ short vol[16];
    /* 0x80 */ unsigned long unk80;
    /* 0x84 */ long unk84;
    /* 0x88 */ long delta_value;
    /* 0x8C */ long unk8c;
    /* 0x90 */ long unk90;
    /* 0x94 */ unsigned long unk94;
    /* 0x98 */ unsigned int flags;
    /* 0x9C */ int v_time_l;
    /* 0xA0 */ int v_time_r;
    /* 0xA4 */ unsigned long unkA4;
    /* 0xA8 */ long unkA8;
    /* 0xAC */ long unkAC;
};

extern struct SeqStruct* _ss_score[32];
extern long _snd_ev_flag;

short _SsVmSetSeqVol(short seq_sep_no, unsigned short voll, unsigned short volr, short arg3); /* VM_SEQ: returns seq_sep_no; retail ignores arg3 */
short _SsVmGetSeqVol(short seq_sep_no, short* voll, short* volr);
short _SsVmGetSeqLVol(short seq_sep_no);
short _SsVmGetSeqRVol(short seq_sep_no);
void _SsVmSeqKeyOff(short seq_sep_no);

/* ---- voice manager (VM_ALOC1/VM_ALOC2/VM_F/VM_INIT agent) ---------------- */

/* 0x36-byte voice-manager record (_svm_voice, retail 0x800CBCD0).  PsyQ 4.0 is
 * 0x34 bytes (psyz struct SpuVoice); retail inserts one halfword at +0x0C, so
 * every psyz field from `note` on sits 2 bytes later (VM_ALOC1 4.0 accesses
 * +0x18/+0x1B/+0x28, retail +0x1A/+0x1D/+0x2A; VM_INIT stores +0x0C). */
struct SpuVoice
{
    /* 0x00 */ short unk0;
    /* 0x02 */ short unk2;
    /* 0x04 */ short unk04;
    /* 0x06 */ unsigned short unk6;
    /* 0x08 */ short unk8;
    /* 0x0A */ char unka;
    /* 0x0B */ char unkb;
    /* 0x0C */ short unkc; /* retail-only field (role unknown) */
    /* 0x0E */ short note;
    /* 0x10 */ short unke;
    /* 0x12 */ short unk10;
    /* 0x14 */ short prog;
    /* 0x16 */ short tone;
    /* 0x18 */ short vabId;
    /* 0x1A */ short unk18; /* priority */
    /* 0x1C */ unsigned char pad4[1];
    /* 0x1D */ unsigned char unk1b;
    /* 0x1E */ short auto_vol;
    /* 0x20 */ short unk1e;
    /* 0x22 */ short unk20;
    /* 0x24 */ short unk22;
    /* 0x26 */ short start_vol;
    /* 0x28 */ short end_vol;
    /* 0x2A */ short auto_pan;
    /* 0x2C */ short unk2a;
    /* 0x2E */ short unk2c;
    /* 0x30 */ short unk2e;
    /* 0x32 */ short start_pan;
    /* 0x34 */ short end_pan;
};

/* current-voice state (_svm_cur, retail 0x800DCC30), psyz layout */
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

char _SsVmAlloc();
void _SsVmDoAllocate(void);
void _SsVmFlush(void);
void _SsVmInit();

/* ---- voice-manager key on/off, pitch bend (VM_KEY/VM_NOWOF/VM_NOWON/VM_PB agent) */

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

int _SsVmVSetUp(short vabId, short prog);
int _SsVmKeyOn(short seq_sep_no, short vabId, short prog, unsigned short note, unsigned short voll, unsigned short volr);
int _SsVmKeyOff(short seq_sep_no, short vabId, short prog, unsigned short note);
void _SsVmKeyOnNow(unsigned char vagCount, unsigned short pitch);
void _SsVmKeyOffNow(int mode);
short _SsVmPBVoice(short voice, short seq_sep_no, short vabId, short prog, unsigned short pbend);

/* ---- SPU voice attributes (UT_AKO agent) --------------------------------- */

/* PsyQ libspu.h SpuVolume / SpuVoiceAttr (0x40 bytes) and its mask bits */
#ifndef RETAIL_SPU_VOICE_ATTR
#define RETAIL_SPU_VOICE_ATTR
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

/* libspu's SPU register block pointer (retail 0x800AB21C -> 0x1F801C00) and
 * per-voice centre notes (retail 0x800AB2B4), psyz libspu_private.h names.
 * The register file is MMIO: volatile halfwords, 8 per voice (16-byte stride). */
union SpuUnion
{
    volatile unsigned short raw[0x100];
};
extern union SpuUnion* _spu_RXX;
extern unsigned short _spu_voice_centerNote[];

unsigned long _spu_FsetRXXa(unsigned long offset, unsigned long unit);
unsigned short sub_80079BD0(unsigned short, unsigned short, unsigned short, unsigned short); /* psyz _spu_note2pitch */
void sub_8007F478(SpuVoiceAttr* attr); /* UT_AKO voice-attribute setter */
void SsUtAllKeyOff(short mode);

/* ---- sequencer/utility members (SSDECRES/MIDINOTE/PLAYMODE/CRES/DECRES/
 * MIDIREAD/SSVOL/UT_KEY/UT_KEYV/UT_VVOL agent) ------------------------------ */
void vmNoiseOn(char voice);
unsigned short func_80083010(unsigned short note, unsigned short fine); /* psyz note2pitch2 */
void sub_80083638(char voice); /* psyz vmNoiseOff */
void SpuGetVoiceVolume(int vNum, short* volL, short* volR);

#endif
