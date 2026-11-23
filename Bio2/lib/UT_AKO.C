/* ut_ako.c - reconstruction of the LIBSND member UT_AKO (no PSY-Q archive member
 * matches).  Two functions:
 *   SsUtAllKeyOff  all-voice key off; builds a SpuVoiceAttr and
 *                  calls the setter below instead of writing the SPU
 *                  voice registers itself (archive UT_AKO 4.1/4.2).
 *   sub_8007F478   voice-attribute setter (no symbol for it; the name is a
 *                  placeholder).  Role: a member-private
 *                  copy of the pre-4.0 SpuSetVoiceAttr body (24-voice
 *                  loop over attr->voice, no min/max/nowait), writing
 *                  the SPU through libspu's _spu_RXX.  Also called by
 *                  _SsVmFlush and _SsVmInit.
 * Library flags: -O2 -G0 -funsigned-char. */
#include "libsnd_private.h"

void SsUtAllKeyOff(short mode)
{
    SpuVoiceAttr attr;
    short i;

    attr.mask = SPU_VOICE_VOLL | SPU_VOICE_VOLR | SPU_VOICE_PITCH | SPU_VOICE_WDSA |
            SPU_VOICE_ADSR_ADSR1 | SPU_VOICE_ADSR_ADSR2;
    attr.pitch = 0x1000;
    attr.addr = 0x1000;
    attr.adsr1 = 0x80FF;
    /* volume is stored before adsr2: the stores to 0x18/0x1A must precede the one to 0x4C */
    attr.volume.left = 0;
    attr.volume.right = 0;
    attr.adsr2 = 0x4000;

    for (i = 0; i < _SsVmMaxVoice; i++)
    {
        _svm_voice[i].unk2 = 0x18;
        _svm_voice[i].unk6 = 0;
        _svm_voice[i].unke = 0xFF;
        _svm_voice[i].unk10 = 0;
        _svm_voice[i].prog = 0;
        _svm_voice[i].tone = 0xFF;
        attr.voice = 1 << i;
        sub_8007F478(&attr);
        _svm_cur.voice = i;
        _SsVmKeyOffNow(1);
    }
}

void sub_8007F478(SpuVoiceAttr* attr)
{
    /* Not MMIO: both are volatile stack locals that are re-read after every
     * access (lw after sw), the PsyQ SPU write-settle delay idiom.  Plain locals
     * delete the loop; a long[2] array also changes the code. */
    volatile long i;
    volatile long wait;
    long bSetAll;
    unsigned long mask;
    long voice;
    long pos;
    unsigned short vol;
    unsigned short volmode;
    unsigned short rate;
    unsigned short mode;
    long adsr;

    mask = attr->mask;
    bSetAll = mask == 0;

    for (voice = 0; voice < NUM_VOICES; voice++)
    {
        if ((attr->voice & (1 << voice)) == 0)
            continue;
        pos = voice * 8;

        if (bSetAll || mask & SPU_VOICE_PITCH)
        {
            _spu_RXX->raw[pos + 2] = attr->pitch;
        }
        if (bSetAll || mask & SPU_VOICE_SAMPLE_NOTE)
        {
            _spu_voice_centerNote[voice] = attr->sample_note;
        }
        if (bSetAll || mask & SPU_VOICE_NOTE)
        {
            _spu_RXX->raw[pos + 2] = _spu_note2pitch(
                _spu_voice_centerNote[voice] >> 8, _spu_voice_centerNote[voice] & 0xFF,
                attr->note >> 8, attr->note & 0xFF);
        }

        if (bSetAll || mask & SPU_VOICE_VOLL)
        {
            volmode = 0;
            vol = attr->volume.left & 0x7FFF;
            if (bSetAll || mask & SPU_VOICE_VOLMODEL)
            {
                switch (attr->volmode.left)
                {
                case 1: volmode = 0x8000; break;
                case 2: volmode = 0x9000; break;
                case 3: volmode = 0xA000; break;
                case 4: volmode = 0xB000; break;
                case 5: volmode = 0xC000; break;
                case 6: volmode = 0xD000; break;
                case 7: volmode = 0xE000; break;
                }
            }
            if (volmode != 0)
            {
                if (attr->volume.left >= 0x80)
                {
                    vol = 0x7F;
                }
                else if (attr->volume.left < 0)
                {
                    vol = 0;
                }
            }
            _spu_RXX->raw[pos + 0] = vol | volmode;
        }
        if (bSetAll || mask & SPU_VOICE_VOLR)
        {
            volmode = 0;
            vol = attr->volume.right & 0x7FFF;
            if (bSetAll || mask & SPU_VOICE_VOLMODER)
            {
                switch (attr->volmode.right)
                {
                case 1: volmode = 0x8000; break;
                case 2: volmode = 0x9000; break;
                case 3: volmode = 0xA000; break;
                case 4: volmode = 0xB000; break;
                case 5: volmode = 0xC000; break;
                case 6: volmode = 0xD000; break;
                case 7: volmode = 0xE000; break;
                }
            }
            if (volmode != 0)
            {
                if (attr->volume.right >= 0x80)
                {
                    vol = 0x7F;
                }
                else if (attr->volume.right < 0)
                {
                    vol = 0;
                }
            }
            _spu_RXX->raw[pos + 1] = vol | volmode;
        }

        if (bSetAll || mask & SPU_VOICE_WDSA)
        {
            _spu_FsetRXXa(pos | 3, attr->addr);
        }
        if (bSetAll || mask & SPU_VOICE_LSAX)
        {
            _spu_FsetRXXa(pos | 7, attr->loop_addr);
        }
        if (bSetAll || mask & SPU_VOICE_ADSR_ADSR1)
        {
            _spu_RXX->raw[pos + 4] = attr->adsr1;
        }
        if (bSetAll || mask & SPU_VOICE_ADSR_ADSR2)
        {
            _spu_RXX->raw[pos + 5] = attr->adsr2;
        }

        /* ADSR fields: read, mask, then OR the new bits as separate statements
         * (a single fused expression would OR the new bits first). */
        if (bSetAll || mask & SPU_VOICE_ADSR_AR)
        {
            rate = attr->ar;
            if (rate >= 0x80)
            {
                rate = 0x7F;
            }
            mode = 0;
            if (bSetAll || mask & SPU_VOICE_ADSR_AMODE)
            {
                if (attr->a_mode == 5)
                {
                    mode = 0x80;
                }
            }
            adsr = _spu_RXX->raw[pos + 4];
            adsr &= 0x00FF;
            _spu_RXX->raw[pos + 4] = adsr | ((rate | mode) << 8);
        }
        if (bSetAll || mask & SPU_VOICE_ADSR_DR)
        {
            rate = attr->dr;
            if (rate >= 0x10)
            {
                rate = 0xF;
            }
            adsr = _spu_RXX->raw[pos + 4];
            adsr &= 0xFF0F;
            _spu_RXX->raw[pos + 4] = adsr | (rate << 4);
        }
        if (bSetAll || mask & SPU_VOICE_ADSR_SR)
        {
            rate = attr->sr;
            if (rate >= 0x80)
            {
                rate = 0x7F;
            }
            mode = 0x100;
            if (bSetAll || mask & SPU_VOICE_ADSR_SMODE)
            {
                switch (attr->s_mode)
                {
                case 1: mode = 0; break;
                case 5: mode = 0x200; break;
                case 7: mode = 0x300; break;
                }
            }
            adsr = _spu_RXX->raw[pos + 5];
            adsr &= 0x003F;
            _spu_RXX->raw[pos + 5] = adsr | ((rate | mode) << 6);
        }
        if (bSetAll || mask & SPU_VOICE_ADSR_RR)
        {
            rate = attr->rr;
            if (rate >= 0x20)
            {
                rate = 0x1F;
            }
            mode = 0;
            if (bSetAll || mask & SPU_VOICE_ADSR_RMODE)
            {
                switch (attr->r_mode)
                {
                case 3: break;
                case 7: mode = 0x20; break;
                }
            }
            adsr = _spu_RXX->raw[pos + 5];
            adsr &= 0xFFC0;
            _spu_RXX->raw[pos + 5] = adsr | (rate | mode);
        }
        if (bSetAll || mask & SPU_VOICE_ADSR_SL)
        {
            rate = attr->sl;
            if (rate >= 0x10)
            {
                rate = 0xF;
            }
            adsr = _spu_RXX->raw[pos + 4];
            _spu_RXX->raw[pos + 4] = (adsr & 0xFFF0) | rate;
        }
    }

    wait = 1;
    for (i = 0; i < 2; i++)
    {
        wait *= 13;
    }
}
