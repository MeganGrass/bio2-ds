# VM_NO1.S - LIBSND member VM_NO1: vmNoiseOn, key on a voice that plays the SPU noise generator
# Resident Evil 2 (SLUS-00748) decompilation
# Source: D:\Bio2\prog\VM_NO1.S
#
# DS 0x8008310C to 0x800835E7: 311 words, 1244 bytes. The member defines vmNoiseOn and nothing else. It calls
# SpuSetNoiseClock (LIBSPU S_SNC, DS 0x800835E8, linked directly behind this member) and SpuSetNoiseVoice (LIBSPU
# S_SNV, DS 0x80081A00).
# STRICT: all 311 words equal the DS words. The fields the linker fills in (the lui and low-half pairs that address
# data, and the j and jal targets) are written with symbols, so they follow the link layout.
# Checked by linking the member and comparing its 311 words with the DS image word for word, the relocated fields
# masked: no difference, and the member ends exactly where DS has SpuSetNoiseClock.
#
# Assembled with ASPSX 2.56 (-G0) and spliced into LIBSND.LIB in place of the PSY-Q 4.0 Ver 2 member of the same
# name, at the archive position DS has it. The object defines vmNoiseOn only, like the stock member.
#
# Why this member is assembler source: it is a revision of vmNoiseOn that no PSY-Q archive holds. The 4.0 member
# (1220 bytes) patches the noise clock bits and the noise-on registers itself, with stores through the SPU register
# pointer _svm_sreg, and never calls the libspu functions. DS calls SpuSetNoiseClock and SpuSetNoiseVoice. Written
# as C the function compiles to 1240 bytes: DS keeps the byte-masked voice number in the saved register s0 across
# the SpuSetNoiseClock call (frame of 0x30 bytes, saved s0 to s3 and ra), while CC1PSX 2.7.2 keeps it in a0 (frame
# of 0x28 bytes). Assembler source reproduces the DS words exactly.
#
# Who calls it (all three test _svm_cur.tone_vag_idx == 0xFF, the VAG index that marks a noise tone, instead of
# starting a sample with _SsVmKeyOnNow):
#   _SsVmKeyOn  (VM_KEY, DS 0x80082C48)   SsUtKeyOn (UT_KEY, DS 0x80080100)   SsUtKeyOnV (UT_KEYV, DS 0x800805E4)
#
# What it does, as C (voice is the voice number, a char; only its low byte is used):
#
#   void vmNoiseOn(char voice)
#   {
#       ss = &_ss_score[_svm_cur.seq_sep_no & 0xFF][_svm_cur.seq_sep_no >> 8];
#       chL = ((ss->voll * 129 * _svm_cur.mvol) / 127 * _svm_cur.tone_vol) / 127;    // unsigned
#       chR = ((ss->volr * 129 * _svm_cur.mvol) / 127 * _svm_cur.tone_vol) / 127;
#       if (_svm_cur.tone_pan < 64) { chL2 = chL; chR2 = chR * _svm_cur.tone_pan / 63; }
#       else                        { chL2 = chL * (127 - _svm_cur.tone_pan) / 63; chR2 = chR; }
#       if (_svm_cur.mpan < 64) chR2 = chR2 * _svm_cur.mpan / 63;
#       else                    chL2 = chL2 * (127 - _svm_cur.mpan) / 63;
#       if (_svm_cur.pan < 64)  chR2 = _svm_cur.pan * chR2 / 63;
#       else                    chL2 = chL2 * (127 - _svm_cur.pan) / 63;
#       if (_svm_stereo_mono == 1) { if (chL2 < chR2) chL2 = chR2; else chR2 = chL2; }
#       SpuSetNoiseClock((_svm_cur.note - _svm_cur.tone_center) & 0x3F);
#       _svm_sreg_buf[(voice & 0xFF) * 8 + 1] = chR2;
#       _svm_sreg_buf[(voice & 0xFF) * 8 + 0] = chL2;
#       _svm_sreg_dirty[voice & 0xFF] |= 3;
#       if ((voice & 0xFF) < 16) { keyon1 = 1 << (voice & 0xFF); keyon2 = 0; }
#       else                     { keyon1 = 0; keyon2 = 1 << ((voice & 0xFF) - 16); }
#       _svm_voice[voice & 0xFF].unk04 = 10;
#       for (i = 0; i < _SsVmMaxVoice; i++) _svm_voice[i].unk1b &= 1;               // i is a short
#       _svm_voice[voice & 0xFF].unk1b = 2;
#       _svm_okon1 |= keyon1;  _svm_okon2 |= keyon2;
#       _svm_okof1 &= ~_svm_okon1;  _svm_okof2 &= ~_svm_okon2;
#       if (_svm_cur.tone_mode & 4) { _svm_orev1 |= keyon1; _svm_orev2 |= keyon2; }
#       else                        { _svm_orev1 &= ~keyon1; _svm_orev2 &= ~keyon2; }
#       SpuSetNoiseVoice(1, ((keyon2 & 0xFF) << 16) | keyon1);                         // keyon1 is a short
#   }
#
# Divide by a constant. The code never uses a divide instruction. Unsigned x / 127 and x / 63 are
#       t = high word of (x * M);   q = (t + ((x - t) >> 1)) >> s
# with M = 0x02040811 and s = 6 for 127, and M = 0x04104105 and s = 5 for 63. M is the low 32 bits of the 33-bit
# reciprocal (0x102040811, 0x104104105); the subtract, shift and add put the missing top bit back. In the listing
# these are the multu / mfhi / subu / srl / addu / srl groups.
#
# R3000 pipeline rules the listing follows (the assembler runs with noreorder, so every nop and every delay slot
# below is written out, as DS has it):
#   - an instruction that reads the result of a load must not directly follow the load (one nop or other work);
#   - two instructions must separate mfhi/mflo from the next mult/multu, which would overwrite hi/lo.
#
# Registers (numeric, because ASPSX 2.56 rejects the o32 names $v0, $a0, $s0 and $ra; the comments use the o32 names):
#   $2 v0, $3 v1      scratch
#   $4 a0             scratch; argument of SpuSetNoiseClock and of SpuSetNoiseVoice
#   $5 a1             left product, later chL; keyon1 from the key-on bit mask on; second argument of SpuSetNoiseVoice
#   $6 a2             divide constant, loop counter i
#   $7 a3             right product, later chR; keyon2 from the key-on bit mask on
#   $16 s0            voice & 0xFF, set after the SpuSetNoiseClock call
#   $17 s1            right channel volume chR2
#   $18 s2            left channel volume chL2
#   $19 s3            voice as passed in a0
#   $31 ra
#
# Stack frame of 0x30 bytes: 0x00 to 0x0F argument home area of the two calls, 0x18 s0, 0x1C s1, 0x20 s2, 0x24 s3,
# 0x28 ra; 0x10 to 0x17 and 0x2C are unused.

	.set    noreorder
	.set    macro

# struct struct_svm _svm_cur (DS 0x800DCC30): the state of the voice being started, filled in by the caller.
	.equ    SVM_NOTE, 0x02                  # note being played
	.equ    SVM_PAN, 0x05                   # pan of the key-on: 0 left, 64 centre, 127 right
	.equ    SVM_MVOL, 0x0a                  # master volume of the program (ProgAtr.mvol)
	.equ    SVM_MPAN, 0x0b                  # master pan of the program (ProgAtr.mpan)
	.equ    SVM_TONE_VOL, 0x0d              # volume of the tone (VagAtr.vol)
	.equ    SVM_TONE_PAN, 0x0e              # pan of the tone (VagAtr.pan)
	.equ    SVM_TONE_CENTER, 0x10           # centre note of the tone (VagAtr.center)
	.equ    SVM_TONE_MODE, 0x14             # mode bits of the tone (VagAtr.mode), bit 2 (value 4) is reverb on
	.equ    SVM_SEQ_SEP_NO, 0x16            # score position: sequence number in the low byte, separate in the high byte

# struct SeqStruct, 0xB0 bytes, _ss_score[sequence][separate]: the volumes of the score position.
	.equ    SS_VOLL, 0x58                   # left volume, 0 to 127
	.equ    SS_VOLR, 0x5a                   # right volume, 0 to 127

# struct SpuVoice _svm_voice[24] (DS 0x800CBCD0), 0x36 bytes per voice record.
	.equ    VOICE_UNK04, 0x04               # _SsVmKeyOnNow stores the pitch here, key off clears it; the noise voice gets 10
	.equ    VOICE_UNK1B, 0x1d               # voice state: 0 free, 1 allocated, 2 drives the noise generator

# _svm_sreg_buf (DS 0x800DCCB0): shadow of the SPU voice registers, 8 halfwords per voice (16 bytes).
	.equ    SREG_VOLR, 2                    # halfword 1 is the right volume; the left volume, halfword 0, is addressed without an offset

	.text
	.align  2

# DS 0x8008310C (vmNoiseOn)
# Starts voice (a0) on the SPU noise generator: computes the left and right channel volumes from the score position
# and the tone, programs the noise clock from the note, stores the volumes in the voice register shadow, flags the
# voice for key on in okon (cancelling a pending key off), marks it as the noise voice, sets or clears its reverb
# bit from the tone mode and switches the noise generator on for it.
	.globl  vmNoiseOn
	.ent    vmNoiseOn
vmNoiseOn:
	.frame  $sp,48,$31
	.mask   0x800f0000,-8
	.fmask  0x00000000,0

# Prologue. The load of seq_sep_no is scheduled ahead of the stack adjustment.
	lhu     $3,_svm_cur+SVM_SEQ_SEP_NO      # v1 = seq_sep_no
	addiu   $29,$29,-48
	sw      $19,36($29)
	move    $19,$4                          # s3 = voice
	sw      $31,40($29)
	sw      $18,32($29)
	sw      $17,28($29)
	sw      $16,24($29)

# ss = &_ss_score[seq_sep_no & 0xFF][seq_sep_no >> 8]: _ss_score holds one row pointer per sequence (4 bytes
# each); a row is an array of struct SeqStruct, 0xB0 bytes = 11 * 16 each.
	andi    $4,$3,0xff                      # a0 = sequence number
	sll     $4,$4,2                         # a0 = byte offset of the row pointer
	srl     $3,$3,8                         # v1 = separate number
	sll     $2,$3,1                         # v0 = separate * 11, as separate * 3 * 4 - separate
	addu    $2,$2,$3
	sll     $2,$2,2
	subu    $2,$2,$3
	lw      $3,_ss_score($4)                # v1 = the row of the sequence
	sll     $2,$2,4                         # v0 = separate * 0xB0
	addu    $3,$3,$2                        # v1 = ss

# First stage of the channel volumes, left product in a1 and right product in a0:
#   left = ss->voll * 129 * mvol        right = ss->volr * 129 * mvol
# The factor 129 turns the score volume 0 to 127 into the SPU range 0 to 0x3FFF (127 * 129 = 0x3FFF).
	lhu     $2,SS_VOLL($3)                  # v0 = ss->voll
	lbu     $4,_svm_cur+SVM_MVOL            # a0 = mvol
	sll     $5,$2,7                         # a1 = voll * 129, as (voll << 7) + voll
	addu    $5,$5,$2
	mult    $5,$4                           # voll * 129 * mvol
	lhu     $3,SS_VOLR($3)                  # v1 = ss->volr
	mflo    $5                              # a1 = left product
	sll     $2,$3,7                         # v0 = volr << 7
	addu    $7,$2,$3                        # a3 = volr * 129
	mult    $7,$4                           # volr * 129 * mvol
	mflo    $4                              # a0 = right product

# Both products / 127, times the tone volume, / 127 again; the left and right chains are interleaved so that each
# multiply overlaps the other chain. Results: a1 = chL; the last step of chR (the shift) is in the delay slot of
# the tone_pan branch below, so a3 = chR once the branch is decided.
	li      $6,0x02040811                   # a2 = constant for x / 127
	multu   $5,$6                           # left product * constant
	mfhi    $3                              # v1 = t of the left product
	nop
	nop
	multu   $4,$6                           # right product * constant
	lbu     $2,_svm_cur+SVM_TONE_VOL        # v0 = tone_vol
	subu    $5,$5,$3                        # left product - t
	srl     $5,$5,1
	mfhi    $7                              # a3 = t of the right product
	addu    $3,$3,$5
	srl     $5,$3,6                         # a1 = left product / 127
	mult    $5,$2                           # * tone_vol
	subu    $4,$4,$7                        # right product - t
	srl     $4,$4,1
	mflo    $5                              # a1 = left product / 127 * tone_vol
	addu    $7,$7,$4
	srl     $7,$7,6                         # a3 = right product / 127
	mult    $7,$2                           # * tone_vol
	mflo    $2                              # v0 = right product / 127 * tone_vol
	nop
	nop
	multu   $5,$6                           # second division by 127, left
	mfhi    $3
	nop
	nop
	multu   $2,$6                           # second division by 127, right
	lbu     $4,_svm_cur+SVM_TONE_PAN        # a0 = tone_pan
	subu    $5,$5,$3
	srl     $5,$5,1
	addu    $3,$3,$5
	srl     $5,$3,6                         # a1 = chL
	mfhi    $6                              # a2 = t of the right chain
	subu    $2,$2,$6
	srl     $2,$2,1
	addu    $6,$6,$2

# Pan stage 1, the pan of the tone: tone_pan below 64 attenuates the right channel by tone_pan / 63, 64 and above
# attenuates the left channel by (127 - tone_pan) / 63. s2 = chL2 (left), s1 = chR2 (right) from here on.
	sltiu   $2,$4,64                        # tone_pan < 64 ?
	beq     $2,$0,tone_pan_high
	srl     $7,$6,6                         # delay slot, both paths: a3 = chR
	mult    $7,$4                           # chR * tone_pan
	mflo    $2
	li      $3,0x04104105                   # constant for x / 63
	multu   $2,$3
	move    $18,$5                          # s2 = chL2 = chL
	mfhi    $3
	subu    $2,$2,$3
	srl     $2,$2,1
	addu    $3,$3,$2
	j       tone_pan_done
	srl     $17,$3,5                        # delay slot: s1 = chR2 = chR * tone_pan / 63
tone_pan_high:
	li      $2,127
	subu    $2,$2,$4                        # v0 = 127 - tone_pan
	mult    $5,$2                           # chL * (127 - tone_pan)
	mflo    $2
	li      $3,0x04104105
	multu   $2,$3
	move    $17,$7                          # s1 = chR2 = chR
	mfhi    $3
	subu    $2,$2,$3
	srl     $2,$2,1
	addu    $3,$3,$2
	srl     $18,$3,5                        # s2 = chL2 = chL * (127 - tone_pan) / 63
tone_pan_done:

# Pan stage 2, the master pan of the program, same rule on chR2 / chL2.
	lbu     $4,_svm_cur+SVM_MPAN            # a0 = mpan
	nop
	sltiu   $2,$4,64                        # mpan < 64 ?
	beq     $2,$0,mpan_high
	mult    $17,$4                          # delay slot: chR2 * mpan (only used on the fall-through path)
	mflo    $2
	li      $3,0x04104105
	multu   $2,$3
	mfhi    $3
	subu    $2,$2,$3
	srl     $2,$2,1
	addu    $3,$3,$2
	j       mpan_done
	srl     $17,$3,5                        # delay slot: s1 = chR2 * mpan / 63
mpan_high:
	li      $2,127
	subu    $2,$2,$4                        # v0 = 127 - mpan
	mult    $18,$2                          # chL2 * (127 - mpan)
	mflo    $2
	li      $3,0x04104105
	multu   $2,$3
	mfhi    $3
	subu    $2,$2,$3
	srl     $2,$2,1
	addu    $3,$3,$2
	srl     $18,$3,5                        # s2 = chL2 * (127 - mpan) / 63
mpan_done:

# Pan stage 3, the pan of the key-on (_svm_cur.pan). The multiply has the pan first: pan * chR2.
	lbu     $4,_svm_cur+SVM_PAN             # a0 = pan
	nop
	sltiu   $2,$4,64                        # pan < 64 ?
	beq     $2,$0,pan_high
	mult    $4,$17                          # delay slot: pan * chR2 (only used on the fall-through path)
	mflo    $2
	li      $3,0x04104105
	multu   $2,$3
	mfhi    $3
	subu    $2,$2,$3
	srl     $2,$2,1
	addu    $3,$3,$2
	j       pan_done
	srl     $17,$3,5                        # delay slot: s1 = pan * chR2 / 63
pan_high:
	li      $2,127
	subu    $2,$2,$4                        # v0 = 127 - pan
	mult    $18,$2                          # chL2 * (127 - pan)
	mflo    $2
	li      $3,0x04104105
	multu   $2,$3
	mfhi    $3
	subu    $2,$2,$3
	srl     $2,$2,1
	addu    $3,$3,$2
	srl     $18,$3,5                        # s2 = chL2 * (127 - pan) / 63
pan_done:

# Mono output (_svm_stereo_mono == 1): both channels get the larger of the two volumes.
	lh      $3,_svm_stereo_mono
	li      $2,1
	bne     $3,$2,mono_done                 # stereo: keep the channels as they are
	sltu    $2,$18,$17                      # delay slot: chL2 < chR2 ?
	beq     $2,$0,mono_right_from_left
	nop
	j       mono_done
	move    $18,$17                         # delay slot: chL2 < chR2, so chL2 = chR2
mono_right_from_left:
	move    $17,$18                         # chL2 >= chR2, so chR2 = chL2
mono_done:

# SpuSetNoiseClock((note - tone_center) & 0x3F): the noise generator is clocked from the played note relative to the
# centre note of the tone (the 6-bit clock field of the SPU control register).
	lbu     $4,_svm_cur+SVM_NOTE            # a0 = note
	lbu     $2,_svm_cur+SVM_TONE_CENTER     # v0 = tone_center
	nop
	subu    $4,$4,$2
	jal     SpuSetNoiseClock
	andi    $4,$4,0x3f                      # delay slot: clock value 0 to 63

# Voice register shadow: right volume in halfword 1, left volume in halfword 0 of the voice block (voice * 16
# bytes), and bit mask 3 in the dirty flags of the voice, so that _SsVmFlush writes the volumes to the SPU.
	andi    $16,$19,0xff                    # s0 = voice & 0xFF
	sll     $3,$16,4                        # v1 = voice * 16
	sh      $17,_svm_sreg_buf+SREG_VOLR($3)
	lbu     $2,_svm_sreg_dirty($16)
	sh      $18,_svm_sreg_buf($3)
	ori     $2,$2,3
	sb      $2,_svm_sreg_dirty($16)

# Key-on bit masks of the voice: voices 0 to 15 are bit voice of keyon1 (a1), voices 16 to 23 are bit voice - 16 of
# keyon2 (a3), the two halves of the 24-bit voice mask.
	sltiu   $2,$16,16                       # voice < 16 ?
	beq     $2,$0,voice_high
	li      $2,1                            # delay slot, both paths: v0 = 1
	sllv    $5,$2,$16                       # a1 = keyon1 = 1 << voice
	j       voice_bits_done
	move    $7,$0                           # delay slot: a3 = keyon2 = 0
voice_high:
	move    $5,$0                           # a1 = keyon1 = 0
	addiu   $3,$16,-16
	sllv    $7,$2,$3                        # a3 = keyon2 = 1 << (voice - 16)
voice_bits_done:

# _svm_voice[voice].unk04 = 10. The record address is voice * 0x36, built from shifts: voice * 7 * 4 - voice, times 2
# (voice & 0xFF is derived again from s3 here and in the unk1b store below, although s0 still holds it).
	andi    $3,$19,0xff                     # v1 = voice & 0xFF
	sll     $2,$3,3                         # v0 = voice * 8 - voice = voice * 7
	subu    $2,$2,$3
	sll     $2,$2,2                         # * 4 - voice = voice * 27
	subu    $2,$2,$3
	sll     $2,$2,1                         # * 2 = voice * 0x36
	lbu     $4,_SsVmMaxVoice                # a0 = _SsVmMaxVoice
	li      $3,10
	sh      $3,_svm_voice+VOICE_UNK04($2)

# for (i = 0; i < _SsVmMaxVoice; i++) _svm_voice[i].unk1b &= 1;
# Every voice loses the noise-voice state 2 and keeps its allocated bit 0, so at most one voice is marked as the one
# driving the noise generator, which exists once in the SPU. i is a short in a2; the sll that starts its sign
# extension is repeated in the delay slot of the loop branch, so the loop re-enters at the sra.
	beq     $4,$0,unmark_done               # _SsVmMaxVoice == 0: no voices
	move    $6,$0                           # delay slot: a2 = i = 0
	sll     $3,$6,16                        # v1 = i << 16 (first pass)
unmark_loop:
	sra     $3,$3,16                        # v1 = (short) i
	sll     $2,$3,3                         # v0 = i * 0x36, same shifts as above
	subu    $2,$2,$3
	sll     $2,$2,2
	subu    $2,$2,$3
	sll     $2,$2,1
	addiu   $3,$6,1                         # v1 = i + 1
	move    $6,$3                           # a2 = i + 1
	lbu     $4,_svm_voice+VOICE_UNK1B($2)
	sll     $3,$3,16
	andi    $4,$4,1                         # state &= 1
	sb      $4,_svm_voice+VOICE_UNK1B($2)
	lbu     $2,_SsVmMaxVoice                # the limit is read again for every test
	sra     $3,$3,16                        # v1 = (short) (i + 1)
	slt     $3,$3,$2                        # i + 1 < _SsVmMaxVoice ?
	bne     $3,$0,unmark_loop
	sll     $3,$6,16                        # delay slot: v1 = (i + 1) << 16 for the next pass
unmark_done:

# _svm_voice[voice].unk1b = 2: this voice now drives the noise generator.
	andi    $3,$19,0xff                     # v1 = voice & 0xFF
	sll     $2,$3,3                         # v0 = voice * 0x36
	subu    $2,$2,$3
	sll     $2,$2,2
	subu    $2,$2,$3
	sll     $2,$2,1
	li      $3,2
	sb      $3,_svm_voice+VOICE_UNK1B($2)

# Key-on and key-off requests, collected for the next _SsVmFlush:
#   okon |= keyon;   okof &= ~okon     (a key-on cancels a pending key-off of the same voice)
	lhu     $3,_svm_okon1
	lhu     $4,_svm_okon2
	lhu     $2,_svm_okof1
	or      $3,$3,$5                        # okon1 |= keyon1
	or      $4,$4,$7                        # okon2 |= keyon2
	sh      $3,_svm_okon1
	nor     $3,$0,$3                        # v1 = ~okon1
	and     $2,$2,$3                        # okof1 &= ~okon1
	sh      $4,_svm_okon2
	nor     $4,$0,$4                        # a0 = ~okon2
	sh      $2,_svm_okof1
	lhu     $2,_svm_okof2
	lbu     $3,_svm_cur+SVM_TONE_MODE       # v1 = tone_mode
	and     $2,$2,$4                        # okof2 &= ~okon2
	andi    $3,$3,4                         # tone_mode & 4: reverb
	sh      $2,_svm_okof2
	beq     $3,$0,reverb_off
	nor     $3,$0,$5                        # delay slot: v1 = ~keyon1 (used on the reverb-off path)

# tone_mode & 4: orev |= keyon (reverb on for the voice).
	lhu     $2,_svm_orev1
	lhu     $3,_svm_orev2
	or      $2,$2,$5                        # orev1 |= keyon1
	or      $3,$3,$7                        # orev2 |= keyon2
	sh      $2,_svm_orev1
	sh      $3,_svm_orev2
	j       reverb_done
	li      $4,1                            # delay slot: a0 = 1, the on_off argument of SpuSetNoiseVoice

# no reverb in the tone mode: orev &= ~keyon (reverb off for the voice).
reverb_off:
	lhu     $2,_svm_orev1
	nop
	and     $2,$2,$3                        # orev1 &= ~keyon1
	sh      $2,_svm_orev1
	lhu     $2,_svm_orev2
	nor     $3,$0,$7                        # v1 = ~keyon2
	and     $2,$2,$3                        # orev2 &= ~keyon2
	sh      $2,_svm_orev2
	li      $4,1                            # a0 = 1
reverb_done:

# SpuSetNoiseVoice(1, ((keyon2 & 0xFF) << 16) | keyon1): switch the noise generator on for the voice. keyon1 is a
# signed short in the source, so it is sign-extended before the or: for voice 15 (keyon1 = 0x8000, keyon2 = 0) the
# argument is 0xFFFF8000.
	andi    $2,$7,0xff
	sll     $2,$2,16                        # v0 = (keyon2 & 0xFF) << 16
	sll     $5,$5,16
	sra     $5,$5,16                        # a1 = (short) keyon1
	jal     SpuSetNoiseVoice
	or      $5,$2,$5                        # delay slot: a1 = voice mask

# Epilogue.
	lw      $31,40($29)
	lw      $19,36($29)
	lw      $18,32($29)
	lw      $17,28($29)
	lw      $16,24($29)
	addiu   $29,$29,48
	jr      $31
	nop
	.end    vmNoiseOn
