/* midiread.c - retail LIBSND member MIDIREAD (sequence tick, end-of-sequence handling, MIDI event reader).
 *
 * The retail (Dual Shock USA) image links a MIDIREAD that differs from the PsyQ 4.0 member
 * (config/retail/lib_objects.json: nearest 4.0 MIDIREAD, 1776 vs 1780 bytes): the 4.0 member
 * schedules "sb channel,23(score)" into a branch delay slot and repeats it in the 0xF0 case,
 * retail stores the channel straight after the status test.  Reconstructed as C from the
 * retail instructions, compiled with the library flags (-O2 -G0 -funsigned-char).
 *
 * Members exported (as the stock member): _SsSeqPlay (one tick of one sequence),
 * _SsSeqGetEof (a sequence reached its end: loop or stop), _SsGetSeqData (read one MIDI event).
 * The score is the 0xB0-byte sequence record used by the rest of libsnd (see libsnd_private.h);
 * this member only needs the fields below, so it declares its own view of the record.
 * _SsSeqGetEof takes a third argument that retail passes (the byte after the sequence end /
 * the meta type 0x2F) and ignores. */

/* One sequence record, 0xB0 bytes (retail stride: seq * 11 * 16); only the fields this member uses are named. */
struct SeqStruct
{
    /* 0x00 */ unsigned char* read_ptr;
    /* 0x04 */ unsigned char* seq_start;
    /* 0x08 */ unsigned char* next_ptr;
    /* 0x0C */ unsigned char* loop_start;
    /* 0x10 */ unsigned char* seq_end;
    /* 0x14 */ unsigned char play_mode;
    /* 0x15 */ unsigned char pad15;
    /* 0x16 */ unsigned char running_status;
    /* 0x17 */ unsigned char channel;
    /* 0x18 */ unsigned char pad18[4];
    /* 0x1C */ unsigned char unk1C;
    /* 0x1D */ unsigned char pad1D[3];
    /* 0x20 */ unsigned char repeat_count; /* requested repeats (0 = endless) */
    /* 0x21 */ unsigned char repeat_cur; /* repeats done */
    /* 0x22 */ unsigned char next_seq;
    /* 0x23 */ unsigned char next_sep;
    /* 0x24 */ unsigned char pad24[0x2C];
    /* 0x50 */ short unk50;
    /* 0x52 */ short tick_count;
    /* 0x54 */ short tick_len;
    /* 0x56 */ unsigned char pad56[0x32];
    /* 0x88 */ long unk88;
    /* 0x8C */ long pad8C;
    /* 0x90 */ long delta_time;
    /* 0x94 */ long pad94;
    /* 0x98 */ unsigned long flags;
    /* 0x9C */ unsigned char pad9C[0x14];
};

/* MIDI event callbacks (PsyQ SsFCALL) */
struct SsFCALLt
{
    void (*noteon)(short, short, unsigned char, unsigned char);
    void (*programchange)(short, short, unsigned char);
    void (*pitchbend)(short, short);
    void (*metaevent)(short, short, unsigned char);
    void (*control)(short, short, unsigned char);
};

extern struct SsFCALLt SsFCALL;
extern struct SeqStruct* _ss_score[32];

extern long _SsReadDeltaValue(short seq, short sep);
extern void _SsSndNextSep(short seq, short sep);
extern void _SsVmSeqKeyOff(short seq_sep_no);

void _SsSeqGetEof(short seq, short sep, unsigned char dummy);
int _SsGetSeqData(short seq, short sep);

/* @0x8007E128 */
void _SsSeqPlay(short seq, short sep)
{
    struct SeqStruct* sc = &_ss_score[seq][sep];
    long acc;

    if (sc->delta_time - sc->tick_len > 0)
    {
        if (sc->tick_count > 0)
        {
            sc->tick_count--;
        }
        else if (sc->tick_count == 0)
        {
            sc->tick_count = sc->tick_len;
            sc->delta_time = sc->delta_time - 1;
        }
        else
        {
            sc->delta_time = sc->delta_time - sc->tick_len;
        }
    }
    else
    {
        if (sc->tick_len < sc->delta_time)
            return;
        acc = sc->delta_time;
        do
        {
            do
            {
                _SsGetSeqData(seq, sep);
            } while (sc->delta_time == 0);
            acc += sc->delta_time;
        } while (acc < sc->tick_len);
        sc->delta_time = acc - sc->tick_len;
    }
}

/* @0x8007E230 */
void _SsSeqGetEof(short seq, short sep, unsigned char dummy)
{
    struct SeqStruct* sc = &_ss_score[seq][sep];

    sc->repeat_cur++;
    if (sc->repeat_count == 0)
    {
        sc->unk88 = 0;
        sc->unk1C = 0;
        sc->delta_time = 0;
        if (_ss_score[seq][sep].flags & 0x400)
            sc->read_ptr = sc->loop_start;
        else
            sc->read_ptr = sc->seq_start;
    }
    else if (sc->repeat_cur < sc->repeat_count)
    {
        sc->unk88 = 0;
        sc->unk1C = 0;
        sc->delta_time = 0;
        if (_ss_score[seq][sep].flags & 0x400)
        {
            sc->read_ptr = sc->loop_start;
            sc->next_ptr = sc->loop_start;
        }
        else
        {
            sc->read_ptr = sc->seq_start;
            sc->next_ptr = sc->seq_start;
        }
    }
    else
    {
        _ss_score[seq][sep].flags &= ~1;
        _ss_score[seq][sep].flags &= ~8;
        _ss_score[seq][sep].flags &= ~2;
        _ss_score[seq][sep].flags |= 0x200;
        _ss_score[seq][sep].flags |= 4;
        sc->play_mode = 0;
        if (_ss_score[seq][sep].flags & 0x400)
            sc->next_ptr = sc->loop_start;
        else
            sc->next_ptr = sc->seq_start;
        if (sc->next_seq != 0xFF)
        {
            sc->play_mode = 0;
            _SsSndNextSep(sc->next_seq, sc->next_sep);
            _SsVmSeqKeyOff(seq | (sep << 8));
        }
        _SsVmSeqKeyOff(seq | (sep << 8));
        sc->delta_time = sc->tick_len;
    }
}

/* @0x8007E474 */
int _SsGetSeqData(short seq, short sep)
{
    unsigned char status;
    unsigned char data;
    unsigned char vel;
    unsigned char meta;
    int ret;
    struct SeqStruct* sc = &_ss_score[seq][sep];
    unsigned char* p = sc->read_ptr;

    sc->read_ptr = p + 1;
    status = *p;
    ret = 0;
    if ((_ss_score[seq][sep].flags & 0x401) == 0x401)
    {
        if (sc->read_ptr == sc->seq_end + 1)
        {
            _SsSeqGetEof(seq, sep, sc->seq_end[1]);
            return -1;
        }
    }

    if (status & 0x80)
    {
        sc->channel = status & 0xF;
        switch (status & 0xF0)
        {
        case 0x90:
            sc->running_status = 0x90;
            data = *sc->read_ptr++;
            vel = *sc->read_ptr++;
            sc->delta_time = _SsReadDeltaValue(seq, sep);
            SsFCALL.noteon(seq, sep, data, vel);
            break;
        case 0xB0:
            sc->running_status = 0xB0;
            SsFCALL.control(seq, sep, *sc->read_ptr++);
            break;
        case 0xC0:
            sc->running_status = 0xC0;
            SsFCALL.programchange(seq, sep, *sc->read_ptr++);
            break;
        case 0xE0:
            sc->running_status = 0xE0;
            sc->read_ptr++;
            SsFCALL.pitchbend(seq, sep);
            break;
        case 0xF0:
            sc->running_status = 0xFF;
            meta = *sc->read_ptr++;
            if (meta == 0x2F)
            {
                ret = 1;
                _SsSeqGetEof(seq, sep, 0x2F);
            }
            else
            {
                SsFCALL.metaevent(seq, sep, meta);
            }
            break;
        }
    }
    else
    {
        switch (sc->running_status)
        {
        case 0x90:
            vel = *sc->read_ptr++;
            sc->delta_time = _SsReadDeltaValue(seq, sep);
            SsFCALL.noteon(seq, sep, status, vel);
            break;
        case 0xB0:
            SsFCALL.control(seq, sep, status);
            break;
        case 0xC0:
            SsFCALL.programchange(seq, sep, status);
            break;
        case 0xE0:
            SsFCALL.pitchbend(seq, sep);
            break;
        case 0xFF:
            if (status == 0x2F)
            {
                ret = 1;
                _SsSeqGetEof(seq, sep, 0x2F);
            }
            else
            {
                SsFCALL.metaevent(seq, sep, status);
            }
            break;
        }
    }
    return ret;
}
