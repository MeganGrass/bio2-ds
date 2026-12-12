/* midiread.c - LIBSND member MIDIREAD: _SsSeqPlay, _SsSeqGetEof, _SsGetSeqData.
 * It declares its own 0xB0-byte view of the sequence record; libsnd_private.h has the full one.
 * Library flags: -O2 -G0 -funsigned-char. */

#define SEQ_STRUCT_DEFINED   // keeps libsnd_private.h from declaring SeqStruct

struct SeqStruct
{
    /* 0x00 */ unsigned char* read_ptr;      // next byte to read
    /* 0x04 */ unsigned char* seq_start;     // start of the sequence data
    /* 0x08 */ unsigned char* next_ptr;      // rewind point, set on a counted repeat and at the stop; not read here
    /* 0x0C */ unsigned char* loop_start;    // loop point, used instead of seq_start when flags has 0x400
    /* 0x10 */ unsigned char* seq_end;       // last byte of the sequence; with flags 0x401, reading it ends the pass
    /* 0x14 */ unsigned char play_mode;      // set to 0 when the sequence stops
    /* 0x15 */ unsigned char pad15;          // padding
    /* 0x16 */ unsigned char running_status; // MIDI running status: 0x90, 0xB0, 0xC0, 0xE0 or 0xFF (meta)
    /* 0x17 */ unsigned char channel;        // MIDI channel of the last status byte
    /* 0x18 */ unsigned char pad18[4];       // padding
    /* 0x1C */ unsigned char unk1C;          // zeroed on a repeat
    /* 0x1D */ unsigned char pad1D[3];       // padding
    /* 0x20 */ unsigned char repeat_count;   // requested plays, 0 = endless
    /* 0x21 */ unsigned char repeat_cur;     // plays completed
    /* 0x22 */ unsigned char next_seq;       // sequence to start at the stop, 0xFF = none
    /* 0x23 */ unsigned char next_sep;       // SEP of next_seq
    /* 0x24 */ unsigned char pad24[0x2C];    // padding
    /* 0x50 */ short unk50;                  // not used here
    /* 0x52 */ short tick_count;             // > 0 counts down; 0 reloads from tick_len, delta_time - 1; < 0 delta_time - tick_len
    /* 0x54 */ short tick_len;               // delta-time length of one tick; reload value of tick_count
    /* 0x56 */ unsigned char pad56[0x32];    // padding
    /* 0x88 */ long unk88;                   // zeroed on a repeat
    /* 0x8C */ long pad8C;                   // padding
    /* 0x90 */ long delta_time;              // delta time left before the next event
    /* 0x94 */ long pad94;                   // padding
    /* 0x98 */ unsigned long flags;          // 0x400 loops from loop_start; the stop clears 0x1, 0x2, 0x8 and sets 0x4, 0x200
    /* 0x9C */ unsigned char pad9C[0x14];    // padding
};

#include "libsnd_private.h"

struct SsFCALLt
{
    void (*noteon)(short, short, unsigned char, unsigned char); // seq, sep, note, velocity
    void (*programchange)(short, short, unsigned char);         // seq, sep, program
    void (*pitchbend)(short, short);                            // seq, sep
    void (*metaevent)(short, short, unsigned char);             // seq, sep, meta event type
    void (*control)(short, short, unsigned char);               // seq, sep, controller number
};

extern struct SsFCALLt SsFCALL;
extern struct SeqStruct* _ss_score[32];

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
        {
            sc->read_ptr = sc->loop_start;
        }
        else
        {
            sc->read_ptr = sc->seq_start;
        }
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
        {
            sc->next_ptr = sc->loop_start;
        }
        else
        {
            sc->next_ptr = sc->seq_start;
        }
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
