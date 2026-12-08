# VM_SEQ.S - LIBSND member VM_SEQ: _SsVmSetSeqVol and the _SsVmGetSeq*Vol / _SsVmSeqKeyOff helpers.
# Resident Evil 2 Dual Shock (SLUS-00748) decompilation.
# SLPS-01510 (Leon), SLPS-01511 (Claire)
#
# Assembler source because _SsVmSetSeqVol needs two local register allocations that CC1PSX 2.7.2
# does not produce from the C form (an inline-asm register bind changes more code than it fixes):
#   cluster A (the (unk8*vol[])/0x7F*0x3FFF chain): the /0x7F quotient is in a0 and the *0x3FFF temp
#             in v0; CC1PSX swaps them into v0/a0.
#   cluster B (right = (base * score volr) / 0x7F): the shared base value is in a1 and the score's
#             volr in v1; CC1PSX uses v1 and a0.
# The file is the compiler-emitted assembly for the C body with only those register fields
# rewritten.
# Assembled with ASPSX 2.56 (-G0) and spliced into LIBSND.LIB.
    .file   1 "Bio2/prog/asm/VM_SEQ.C"

gcc2_compiled.:

__gnu_compiled_c:

    .text

    .align  2

# short _SsVmSetSeqVol(seq_sep_no, voll, volr, arg3): stores voll / volr as the volume of score
# _ss_score[low byte][high byte], each capped at 127.  Then, for every voice below _SsVmMaxVoice
# keyed with seq_sep_no, calls _SsVmVSetUp(record vabId, record unk10) and recomputes its volume:
#   base = unk8 * score vol[unkc] / 127 * (_svm_vh->mvol * 0x3FFF) / (127 * 127),
#          then * program mvol * tone vol / (127 * 127)
#   left / right = base * score voll / volr / 127
# The tone pan, program pan and key-on pan (record unka) each attenuate one side by pan / 63 (below
# 64) or (127 - pan) / 63; with _svm_stereo_mono == 1 both sides take the larger value; each side is
# squared and divided by 0x3FFF, put in the voice's register shadow and marked dirty (bits 3).
# arg3 is ignored.  Returns seq_sep_no.
    .globl  _SsVmSetSeqVol

    .ent    _SsVmSetSeqVol

_SsVmSetSeqVol:

    .frame  $sp,72,$31              # vars= 24, regs= 7/0, args= 16, extra= 0

    .mask   0x803f0000,-8

    .fmask  0x00000000,0

    subu    $sp,$sp,72

    andi    $7,$4,0x00ff

    sll     $7,$7,2

    andi    $3,$4,0xff00

    sra     $3,$3,8

    sll     $2,$3,1

    addu    $2,$2,$3

    sll     $2,$2,2

    subu    $2,$2,$3

    sw      $31,64($sp)

    sw      $21,60($sp)

    sw      $20,56($sp)

    sw      $19,52($sp)

    sw      $18,48($sp)

    sw      $17,44($sp)

    sw      $16,40($sp)

    lw      $3,_ss_score($7)

    sll     $2,$2,4

    addu    $18,$3,$2

    sh      $5,88($18)

    lhu     $2,88($18)

    move    $21,$4

    sltu    $2,$2,127

    .set    noreorder

    .set macro

    bne     $2,$0,$L2

    sh      $6,90($18)

    .set    macro

    .set    reorder



    li      $2,0x0000007f           # 127

    sh      $2,88($18)

$L2:

    lhu     $2,90($18)

    #nop

    sltu    $2,$2,127

    .set    noreorder

    .set macro

    bne     $2,$0,$L3

    li      $2,0x0000007f           # 127

    .set    macro

    .set    reorder



    sh      $2,90($18)

$L3:

    lbu     $2,_SsVmMaxVoice

    #nop

    .set    noreorder

    .set macro

    beq     $2,$0,$L5

    move    $17,$0

    .set    macro

    .set    reorder



    li      $20,0x02040000          # 33816576

    ori     $20,$20,0x0811

    li      $19,-2113404928                 # 0x82080000

    ori     $19,$19,0x2083

    sll     $3,$17,16

$L20:

    sra     $3,$3,16

    sll     $2,$3,3

    subu    $2,$2,$3

    sll     $2,$2,2

    subu    $2,$2,$3

    sll     $16,$2,1

    lh      $3,_svm_voice+16($16)

    sll     $2,$21,16

    sra     $2,$2,16

    .set    noreorder

    .set macro

    bne     $3,$2,$L19

    addu    $2,$17,1

    .set    macro

    .set    reorder



    lh      $4,_svm_voice+24($16)

    lh      $5,_svm_voice+18($16)

    jal     _SsVmVSetUp

    lh      $2,_svm_voice+12($16)

    lh      $3,_svm_voice+8($16)

    sll     $2,$2,1

    addu    $2,$2,$18

    lh      $2,96($2)

    #nop

    mult    $3,$2

    mflo    $3

    #nop

    li      $2,-2130575360                  # 0x81020000

    ori     $2,$2,0x0409

    mult    $3,$2

    mfhi    $7

    #nop

    #nop

    addu    $4,$7,$3
    sra     $4,$4,6
    sra     $3,$3,31

    subu    $4,$4,$3
    lw      $3,_svm_vh

    sll     $2,$4,14
    lbu     $3,24($3)

    subu    $2,$2,$4
    mult    $3,$2
    mflo    $3

    #nop

    li      $2,-2113536000                  # 0x82060000

    ori     $2,$2,0x1029

    mult    $3,$2

    lh      $2,_svm_voice+20($16)

    lw      $4,_svm_pg

    sll     $2,$2,4

    addu    $2,$2,$4

    lbu     $2,1($2)

    mfhi    $7

    #nop

    #nop

    addu    $5,$7,$3

    sra     $5,$5,13

    sra     $3,$3,31

    subu    $4,$5,$3

    mult    $4,$2

    lh      $6,_svm_voice+18($16)

    lh      $2,_svm_voice+22($16)

    sll     $6,$6,4

    addu    $6,$6,$2

    lw      $2,_svm_tn

    sll     $6,$6,5

    addu    $6,$6,$2

    mflo    $3

    #nop

    lbu     $2,2($6)

    #nop

    mult    $3,$2

    mflo    $2

    #nop

    li      $3,0x040c0000           # 67895296

    ori     $3,$3,0x2051

    multu   $2,$3

    mfhi    $3

    #nop

    #nop

    subu    $2,$2,$3

    srl     $2,$2,1

    addu    $3,$3,$2

    lhu     $2,88($18)

    srl     $5,$3,13
    mult    $5,$2
    mflo    $2

    #nop

    lhu     $3,90($18)
    #nop

    mult    $5,$3
    mflo    $3

    #nop

    #nop

    multu   $2,$20

    mfhi    $4

    #nop

    #nop

    multu   $3,$20

    subu    $2,$2,$4

    srl     $2,$2,1

    addu    $4,$4,$2

    srl     $4,$4,6

    mfhi    $5

    #nop

    #nop

    subu    $3,$3,$5

    srl     $3,$3,1

    addu    $5,$5,$3

    lbu     $3,3($6)

    #nop

    sltu    $2,$3,64

    .set    noreorder

    .set macro

    beq     $2,$0,$L9

    srl     $5,$5,6

    .set    macro

    .set    reorder



    mult    $5,$3

    mflo    $2

    #nop

    li      $3,0x04100000           # 68157440

    ori     $3,$3,0x4105

    multu   $2,$3

    mfhi    $3

    #nop

    #nop

    subu    $2,$2,$3

    srl     $2,$2,1

    addu    $3,$3,$2

    .set    noreorder

    .set macro

    j       $L10

    srl     $7,$3,5

    .set    macro

    .set    reorder



$L9:

    li      $2,0x0000007f           # 127

    subu    $2,$2,$3

    mult    $4,$2

    mflo    $2

    #nop

    li      $3,0x04100000           # 68157440

    ori     $3,$3,0x4105

    multu   $2,$3

    move    $7,$5

    mfhi    $3

    #nop

    #nop

    subu    $2,$2,$3

    srl     $2,$2,1

    addu    $3,$3,$2

    srl     $4,$3,5

$L10:

    sll     $3,$17,16

    sra     $3,$3,16

    sll     $2,$3,3

    subu    $2,$2,$3

    sll     $2,$2,2

    subu    $2,$2,$3

    sll     $2,$2,1

    lh      $2,_svm_voice+20($2)

    lw      $3,_svm_pg

    sll     $2,$2,4

    addu    $2,$2,$3

    lbu     $5,4($2)

    #nop

    sltu    $2,$5,64

    .set    noreorder

    .set macro

    beq     $2,$0,$L11

    andi    $2,$7,0xffff

    .set    macro

    .set    reorder



    mult    $2,$5

    mflo    $2

    #nop

    #nop

    mult    $2,$19

    mfhi    $9

    #nop

    #nop

    addu    $2,$9,$2

    .set    noreorder

    .set macro

    j       $L12

    srl     $7,$2,5

    .set    macro

    .set    reorder



$L11:

    andi    $3,$4,0xffff

    li      $2,0x0000007f           # 127

    subu    $2,$2,$5

    mult    $3,$2

    mflo    $3

    #nop

    #nop

    mult    $3,$19

    mfhi    $9

    #nop

    #nop

    addu    $2,$9,$3

    sra     $2,$2,5

    sra     $3,$3,31

    subu    $4,$2,$3

$L12:

    sll     $2,$17,16

    sra     $2,$2,16

    sll     $3,$2,3

    subu    $3,$3,$2

    sll     $3,$3,2

    subu    $3,$3,$2

    sll     $3,$3,1

    lbu     $5,_svm_voice+10($3)

    #nop

    sltu    $2,$5,64

    .set    noreorder

    .set macro

    beq     $2,$0,$L13

    andi    $2,$7,0xffff

    .set    macro

    .set    reorder



    mult    $2,$5

    mflo    $2

    #nop

    #nop

    mult    $2,$19

    mfhi    $9

    #nop

    #nop

    addu    $2,$9,$2

    .set    noreorder

    .set macro

    j       $L14

    srl     $7,$2,5

    .set    macro

    .set    reorder



$L13:

    andi    $3,$4,0xffff

    li      $2,0x0000007f           # 127

    subu    $2,$2,$5

    mult    $3,$2

    mflo    $3

    #nop

    #nop

    mult    $3,$19

    mfhi    $9

    #nop

    #nop

    addu    $2,$9,$3

    sra     $2,$2,5

    sra     $3,$3,31

    subu    $4,$2,$3

$L14:

    lh      $3,_svm_stereo_mono

    li      $2,0x00000001           # 1

    .set    noreorder

    .set macro

    bne     $3,$2,$L15

    andi    $3,$7,0xffff

    .set    macro

    .set    reorder



    andi    $2,$4,0xffff

    sltu    $2,$2,$3

    beq     $2,$0,$L16

    .set    noreorder

    .set macro

    j       $L15

    move    $4,$7

    .set    macro

    .set    reorder



$L16:

    move    $7,$4

$L15:

    andi    $4,$4,0xffff

    mult    $4,$4

    mflo    $4

    #nop

    andi    $3,$7,0xffff

    mult    $3,$3

    mflo    $3

    #nop

    li      $2,-2147352576                  # 0x80020000

    ori     $2,$2,0x0009

    mult    $3,$2

    mfhi    $7

    #nop

    sll     $5,$17,16

    mult    $4,$2

    sra     $5,$5,16

    sll     $6,$5,4

    addu    $2,$7,$3

    sra     $2,$2,13

    sra     $3,$3,31

    subu    $7,$2,$3

    sh      $7,_svm_sreg_buf+2($6)

    lbu     $3,_svm_sreg_dirty($5)

    #nop

    ori     $3,$3,0x0003

    sb      $3,_svm_sreg_dirty($5)

    mfhi    $8

    #nop

    #nop

    addu    $2,$8,$4

    sra     $2,$2,13

    sra     $4,$4,31

    subu    $4,$2,$4

    sh      $4,_svm_sreg_buf($6)

    addu    $2,$17,1

$L19:

    move    $17,$2

    sll     $2,$2,16

    lbu     $3,_SsVmMaxVoice

    sra     $2,$2,16

    slt     $2,$2,$3

    .set    noreorder

    .set macro

    bne     $2,$0,$L20

    sll     $3,$17,16

    .set    macro

    .set    reorder



$L5:

    sll     $2,$21,16

    sra     $2,$2,16

    lw      $31,64($sp)

    lw      $21,60($sp)

    lw      $20,56($sp)

    lw      $19,52($sp)

    lw      $18,48($sp)

    lw      $17,44($sp)

    lw      $16,40($sp)

    addu    $sp,$sp,72

    j       $31

    .end    _SsVmSetSeqVol

    .align  2

# short _SsVmGetSeqVol(seq_sep_no, short *voll, short *volr): latches seq_sep_no in
# _svm_cur.seq_sep_no, copies the score's left / right volume to *voll / *volr and returns
# seq_sep_no.
    .globl  _SsVmGetSeqVol

    .ent    _SsVmGetSeqVol

_SsVmGetSeqVol:

    .frame  $sp,0,$31               # vars= 0, regs= 0/0, args= 0, extra= 0

    .mask   0x00000000,0

    .fmask  0x00000000,0

    andi    $2,$4,0x00ff

    sll     $2,$2,2

    lw      $3,_ss_score($2)

    la      $7,_svm_cur+22

    sh      $4,0($7)

    andi    $4,$4,0xff00

    sra     $4,$4,8

    sll     $2,$4,1

    addu    $2,$2,$4

    sll     $2,$2,2

    subu    $2,$2,$4

    sll     $2,$2,4

    addu    $3,$3,$2

    lhu     $2,88($3)

    #nop

    sh      $2,0($5)

    lhu     $2,90($3)

    #nop

    sh      $2,0($6)

    lh      $2,0($7)

    j       $31

    .end    _SsVmGetSeqVol

    .align  2

# short _SsVmGetSeqLVol(seq_sep_no): latches seq_sep_no in _svm_cur.seq_sep_no and returns the
# score's left volume.
    .globl  _SsVmGetSeqLVol

    .ent    _SsVmGetSeqLVol

_SsVmGetSeqLVol:

    .frame  $sp,0,$31               # vars= 0, regs= 0/0, args= 0, extra= 0

    .mask   0x00000000,0

    .fmask  0x00000000,0

    andi    $2,$4,0x00ff

    sll     $2,$2,2

    lw      $3,_ss_score($2)

    sh      $4,_svm_cur+22

    andi    $4,$4,0xff00

    sra     $4,$4,8

    sll     $2,$4,1

    addu    $2,$2,$4

    sll     $2,$2,2

    subu    $2,$2,$4

    sll     $2,$2,4

    addu    $3,$3,$2

    lh      $2,88($3)

    j       $31

    .end    _SsVmGetSeqLVol

    .align  2

# short _SsVmGetSeqRVol(seq_sep_no): latches seq_sep_no in _svm_cur.seq_sep_no and returns the
# score's right volume.
    .globl  _SsVmGetSeqRVol

    .ent    _SsVmGetSeqRVol

_SsVmGetSeqRVol:

    .frame  $sp,0,$31               # vars= 0, regs= 0/0, args= 0, extra= 0

    .mask   0x00000000,0

    .fmask  0x00000000,0

    andi    $2,$4,0x00ff

    sll     $2,$2,2

    lw      $3,_ss_score($2)

    sh      $4,_svm_cur+22

    andi    $4,$4,0xff00

    sra     $4,$4,8

    sll     $2,$4,1

    addu    $2,$2,$4

    sll     $2,$2,2

    subu    $2,$2,$4

    sll     $2,$2,4

    addu    $3,$3,$2

    lh      $2,90($3)

    j       $31

    .end    _SsVmGetSeqRVol

    .align  2

# void _SsVmSeqKeyOff(seq_sep_no): for every voice below _SsVmMaxVoice keyed with seq_sep_no, sets
# _svm_cur.voice to it and calls _SsVmKeyOffNow(0).
    .globl  _SsVmSeqKeyOff

    .ent    _SsVmSeqKeyOff

_SsVmSeqKeyOff:

    .frame  $sp,32,$31              # vars= 0, regs= 3/0, args= 16, extra= 0

    .mask   0x80030000,-8

    .fmask  0x00000000,0

    lbu     $2,_SsVmMaxVoice

    subu    $sp,$sp,32

    sw      $16,16($sp)

    move    $16,$0

    sw      $31,24($sp)

    .set    noreorder

    .set macro

    beq     $2,$0,$L26

    sw      $17,20($sp)

    .set    macro

    .set    reorder



    sll     $2,$4,16

    sra     $17,$2,16

    andi    $2,$16,0x00ff

$L31:

    sll     $3,$2,3

    subu    $3,$3,$2

    sll     $3,$3,2

    subu    $3,$3,$2

    sll     $3,$3,1

    lh      $2,_svm_voice+16($3)

    #nop

    .set    noreorder

    .set macro

    bne     $2,$17,$L27

    andi    $2,$16,0x00ff

    .set    macro

    .set    reorder



    sh      $2,_svm_cur+26

    .set    noreorder

    .set macro

    jal     _SsVmKeyOffNow

    move    $4,$0

    .set    macro

    .set    reorder



$L27:

    addu    $16,$16,1

    lbu     $3,_SsVmMaxVoice

    andi    $2,$16,0x00ff

    sltu    $2,$2,$3

    .set    noreorder

    .set macro

    bne     $2,$0,$L31

    andi    $2,$16,0x00ff

    .set    macro

    .set    reorder



$L26:

    lw      $31,24($sp)

    lw      $17,20($sp)

    lw      $16,16($sp)

    addu    $sp,$sp,32

    j       $31

    .end    _SsVmSeqKeyOff
