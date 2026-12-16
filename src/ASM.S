# Resident Evil 2 DUAL SHOCK Version (1998)
# Complete Decompilation (MIPS R3000A ASM -> C)
# 
# Sony PlayStation (1994)
# SLUS-00748 (Leon), SLUS-00756 (Claire)
# SLPS-01510 (Leon), SLPS-01511 (Claire)
# 
# D:\Bio2\prog\ASM.S
#
# first object of the main image, linked at 0x80010000; the code is in .rdata, which Makefile.link places before .text

# Desld is a streamed LZ decompressor. Desld_init starts a stream; Desld_proc decodes the 0x400-byte
# scratchpad window at 0x1f800000 into main RAM and returns 0 when it needs the next window, or 0xffff
# at the 0xff end marker. The state is kept in Desld_st
    .set    noreorder
    .set    noat

    .rdata


# Desld_init(dst $4)
# starts a stream: output goes to dst, src = scratchpad + 6 (the first 6 bytes of the first window are
# skipped), end = scratchpad + 0x400, copy base = Desld_copy, state = 0 (DESLD_ST_START)
    .globl  Desld_init
Desld_init:
    lui     $8,(Desld_st>>16)
    ori     $8,$8,(Desld_st&0xffff)
    lui     $1,0x0
    addiu   $1,$1,0x0              # Desld_st.dst
    addu    $1,$1,$8
    sw      $4,0x0($1)
    lui     $9,0x1f80
    ori     $9,$9,0x0
    addiu   $10,$9,0x6
    lui     $1,0x0
    addiu   $1,$1,0x8              # Desld_st.src
    addu    $1,$1,$8
    sw      $10,0x0($1)
    addiu   $10,$9,0x400
    lui     $1,0x0
    addiu   $1,$1,0x18             # Desld_st.end
    addu    $1,$1,$8
    sw      $10,0x0($1)
    lui     $10,((Desld_copy+0x8000)>>16)
    addiu   $10,$10,(Desld_copy&0xffff)
    lui     $1,0x0
    addiu   $1,$1,0x1c             # Desld_st.copy_base
    addu    $1,$1,$8
    sw      $10,0x0($1)
    lui     $1,0x0
    addiu   $1,$1,0x10             # Desld_st.state
    addu    $1,$1,$8
    sw      $0,0x0($1)
    jr      $31
    lui     $1,0x0

# pre_desld
# second entry, no caller; expects $1 = 0 and $8 = Desld_st, clears Desld_st+0x0c (not read by the
# decoder) and falls through into Desld_proc
    .globl  pre_desld
pre_desld:
    addiu   $1,$1,0xc
    addu    $1,$1,$8
    sw      $0,0x0($1)

# Desld_proc
# decoder entry, called by MAIN.C after each 0x400-byte window is copied to the scratchpad; saves s0-s7
# in Desld_st.saved_regs, keeps ra in s6, loads s3 = copy base, s2 = 32 (block size), t3 = dst cursor,
# t2 = end, then dispatches on Desld_st.state through Desld_resume_tbl
    .globl  Desld_proc
Desld_proc:
    lui     $8,(Desld_st>>16)
    ori     $8,$8,(Desld_st&0xffff)
    lui     $1,0x0
    addiu   $1,$1,0x0              # Desld_st.dst
    addu    $1,$1,$8
    lw      $11,0x0($1)
    lui     $1,0x0
    addiu   $1,$1,0x20             # Desld_st.saved_regs[0]
    addu    $1,$1,$8
    sw      $16,0x0($1)
    lui     $1,0x0
    addiu   $1,$1,0x24             # Desld_st.saved_regs[1]
    addu    $1,$1,$8
    sw      $17,0x0($1)
    lui     $1,0x0
    addiu   $1,$1,0x28             # Desld_st.saved_regs[2]
    addu    $1,$1,$8
    sw      $18,0x0($1)
    lui     $1,0x0
    addiu   $1,$1,0x2c             # Desld_st.saved_regs[3]
    addu    $1,$1,$8
    sw      $19,0x0($1)
    lui     $1,0x0
    addiu   $1,$1,0x30             # Desld_st.saved_regs[4]
    addu    $1,$1,$8
    sw      $20,0x0($1)
    lui     $1,0x0
    addiu   $1,$1,0x34             # Desld_st.saved_regs[5]
    addu    $1,$1,$8
    sw      $21,0x0($1)
    lui     $1,0x0
    addiu   $1,$1,0x38             # Desld_st.saved_regs[6]
    addu    $1,$1,$8
    sw      $22,0x0($1)
    lui     $1,0x0
    addiu   $1,$1,0x3c             # Desld_st.saved_regs[7]
    addu    $1,$1,$8
    sw      $23,0x0($1)
    lui     $1,0x0
    addiu   $1,$1,0x1c             # Desld_st.copy_base
    addu    $1,$1,$8
    lw      $19,0x0($1)
    addu    $22,$0,$31
    addiu   $18,$0,0x20
    lui     $1,0x0
    addiu   $1,$1,0x18             # Desld_st.end
    addu    $1,$1,$8
    lw      $10,0x0($1)
    lui     $1,0x0
    addiu   $1,$1,0x10             # Desld_st.state
    addu    $1,$1,$8
    lw      $12,0x0($1)
    lui     $13,((Desld_resume_tbl+0x8000)>>16)
    addiu   $13,$13,(Desld_resume_tbl&0xffff)
    addu    $13,$12,$13
    lw      $12,0x0($13)
    nop
    jr      $12
    addiu   $17,$0,-256            # s1 = 0xffffff00, mask used below to build off - 2048
# resume table, indexed by Desld_st.state: DESLD_ST_START, _SHORT_TAIL, _LIT_TAIL, _MATCH_LEN, _LONG_LEN (SLD.H)
Desld_resume_tbl:
    .word   Desld_decode
    .word   Desld_resume_short_tail
    .word   Desld_resume_lit_tail
    .word   Desld_resume_match_len
    .word   Desld_resume_long_len

# Desld_decode
# token decoder, the body of Desld_proc. Registers: t1 input cursor, t2 chunk end, t3 output cursor,
# s4 control byte or count, s5 match source. Tokens (c = control byte):
#   bit 4 clear: back-reference of (c & 0xf) + 3 bytes (nibble 15: 18 + one extra byte after the offset
#                byte); source = output cursor + (off - 2048), off = ((c & 0xe0) << 3) | next byte
#   bit 4 set, c != 0xff: literal run of 16 - (c & 0xf) bytes (nibble 0: 16 + one extra byte)
#   c == 0xff: end of stream, returns 0xffff
# At a chunk end, inside or between tokens, it saves the dst cursor and the state and returns 0;
# between tokens src is also reset to the scratchpad base. A cut token saves what its resume needs:
# the control byte or remaining literal count in pending, the match source in src. A literal run that
# ends exactly at the chunk end leaves the state unchanged.
    .globl  Desld_decode
Desld_decode:
    lui     $1,0x0
    addiu   $1,$1,0x8              # Desld_st.src
    addu    $1,$1,$8
    lw      $9,0x0($1)
    lui     $1,0x0
    addiu   $1,$1,0x0              # Desld_st.dst
    addu    $1,$1,$8
    lw      $11,0x0($1)
Desld_next_token:
    lbu     $20,0x0($9)
    addiu   $9,$9,0x1
    andi    $13,$20,0x10
    bne     $13,$0,Desld_literal_token
    nop
    bne     $9,$10,Desld_match_offset
    nop
    lui     $1,0x0
    addiu   $1,$1,0x14             # Desld_st.pending
    addu    $1,$1,$8
    sw      $20,0x0($1)
    jal     Desld_leave
    addiu   $13,$0,0x4
    lui     $1,0x0
    addiu   $1,$1,0x10             # Desld_st.state
    addu    $1,$1,$8
    sw      $13,0x0($1)
    lui     $1,0x0
    addiu   $1,$1,0x0              # Desld_st.dst
    addu    $1,$1,$8
    sw      $11,0x0($1)
    jr      $15
    addiu   $2,$0,0x0
Desld_literal_token:
    addiu   $12,$0,0xFF
    bne     $20,$12,Desld_lit_count
    nop
    ori     $1,$0,0xffff
    add     $2,$0,$1
    jal     Desld_restore
    lui     $1,0x0
    addiu   $1,$1,0x24             # Desld_st.saved_regs[1]
    addu    $1,$1,$8
    lw      $17,0x0($1)
    jr      $15
    ori     $1,$0,0xffff
    add     $2,$0,$1
Desld_resume_match_len:
    lui     $9,0x1f80
    ori     $9,$9,0x0
    lui     $1,0x0
    addiu   $1,$1,0x8              # Desld_st.src
    addu    $1,$1,$8
    lw      $21,0x0($1)
    lui     $1,0x0
    addiu   $1,$1,0x0              # Desld_st.dst
    addu    $1,$1,$8
    lw      $11,0x0($1)
    j       Desld_match_extra
    addiu   $20,$0,0xF
Desld_resume_short_tail:
    lui     $9,0x1f80
    ori     $9,$9,0x0
    lui     $1,0x0
    addiu   $1,$1,0x0              # Desld_st.dst
    addu    $1,$1,$8
    lw      $11,0x0($1)
    lui     $1,0x0
    addiu   $1,$1,0x14             # Desld_st.pending
    addu    $1,$1,$8
    lw      $20,0x0($1)
Desld_match_offset:
    lbu     $13,0x0($9)            # next byte: low 8 bits of off
    andi    $12,$20,0xe0           # top 3 bits of off, from bits 5-7 of the control byte
    or      $12,$12,$17            # merge with the mask: sign-extends off
    sll     $12,$12,0x3            # off - 2048 with the low byte still zero
    or      $13,$12,$13            # off - 2048
    addu    $21,$11,$13            # s5 = match source = dst cursor + (off - 2048)
    andi    $20,$20,0xf            # low nibble is the length code (0-15)
    sltiu   $15,$20,0xf            # 15 means an extra length byte follows
    bne     $0,$15,Desld_match_copy
    addiu   $9,$9,0x1
    bne     $9,$10,Desld_match_extra
    nop
    lui     $1,0x0
    addiu   $1,$1,0x8              # Desld_st.src
    addu    $1,$1,$8
    sw      $21,0x0($1)
    jal     Desld_leave
    addiu   $13,$0,0xC
    lui     $1,0x0
    addiu   $1,$1,0x10             # Desld_st.state
    addu    $1,$1,$8
    sw      $13,0x0($1)
    lui     $1,0x0
    addiu   $1,$1,0x0              # Desld_st.dst
    addu    $1,$1,$8
    sw      $11,0x0($1)
    jr      $15
    addiu   $2,$0,0x0
Desld_match_extra:
    lbu     $13,0x0($9)
    addiu   $9,$9,0x1
    addu    $20,$13,$20
Desld_match_copy:
    jal     Desld_copy_loop
    addiu   $20,$20,0x3
    bne     $9,$10,Desld_next_token
    nop
    lui     $1,0x0
    addiu   $1,$1,0x10             # Desld_st.state
    addu    $1,$1,$8
    sw      $0,0x0($1)
    lui     $1,0x0
    addiu   $1,$1,0x0              # Desld_st.dst
    addu    $1,$1,$8
    sw      $11,0x0($1)
    jal     Desld_leave
    lui     $9,0x1f80
    ori     $9,$9,0x0
    lui     $1,0x0
    addiu   $1,$1,0x8              # Desld_st.src
    addu    $1,$1,$8
    sw      $9,0x0($1)
    jr      $15
    addiu   $2,$0,0x0
Desld_resume_long_len:
    lui     $9,0x1f80
    ori     $9,$9,0x0
    addiu   $21,$9,0x1
    lui     $1,0x0
    addiu   $1,$1,0x0              # Desld_st.dst
    addu    $1,$1,$8
    lw      $11,0x0($1)
    j       Desld_lit_extra
    addiu   $20,$0,0x10
Desld_resume_lit_tail:
    lui     $1,0x0
    addiu   $1,$1,0x0              # Desld_st.dst
    addu    $1,$1,$8
    lw      $11,0x0($1)
    lui     $1,0x0
    addiu   $1,$1,0x14             # Desld_st.pending
    addu    $1,$1,$8
    lw      $20,0x0($1)
    lui     $9,0x1f80
    j       Desld_lit_copy
    ori     $9,$9,0x0
Desld_lit_count:
    # count = 16 - (c & 0xf), by negating the low 5 bits of c
    ori     $20,$20,0xffe0
    xori    $20,$20,0xffff
    addiu   $20,$20,0x1
    addiu   $12,$20,-0x10
    bne     $12,$0,Desld_lit_split
    nop
    bne     $9,$10,Desld_lit_extra
    nop
    jal     Desld_leave
    lui     $1,0x0
    addiu   $1,$1,0x0              # Desld_st.dst
    addu    $1,$1,$8
    sw      $11,0x0($1)
    addiu   $11,$0,0x10
    lui     $1,0x0
    addiu   $1,$1,0x10             # Desld_st.state
    addu    $1,$1,$8
    sw      $11,0x0($1)
    jr      $15
    addiu   $2,$0,0x0
Desld_lit_extra:
    lbu     $13,0x0($9)
    addiu   $9,$9,0x1
    addu    $20,$20,$13
Desld_lit_split:
    addu    $12,$20,$9
    subu    $13,$12,$10
    blez    $13,Desld_lit_copy
    subu    $12,$12,$10
    lui     $1,0x0
    addiu   $1,$1,0x14             # Desld_st.pending
    addu    $1,$1,$8
    sw      $12,0x0($1)
    subu    $20,$10,$9
    beq     $10,$9,Desld_lit_split_done
    add     $21,$9,$0
    jal     Desld_copy_loop
    nop
Desld_lit_split_done:
    jal     Desld_leave
    addiu   $12,$0,0x8
    lui     $1,0x0
    addiu   $1,$1,0x10             # Desld_st.state
    addu    $1,$1,$8
    sw      $12,0x0($1)
    lui     $1,0x0
    addiu   $1,$1,0x0              # Desld_st.dst
    addu    $1,$1,$8
    sw      $11,0x0($1)
    jr      $15
    addiu   $2,$0,0x0
Desld_lit_copy:
    jal     Desld_copy_loop
    add     $21,$9,$0
    addu    $9,$9,$20
    beq     $9,$10,Desld_chunk_end      # run ends at the chunk end: this path skips the state store
    lui     $1,0x0
    addiu   $1,$1,0x10             # Desld_st.state
    addu    $1,$1,$8
    sw      $0,0x0($1)
    j       Desld_next_token
    nop
    lui     $1,0x0                 # unreachable
    addiu   $1,$1,0x10             # Desld_st.state
    addu    $1,$1,$8
    sw      $0,0x0($1)
Desld_chunk_end:
    lui     $1,0x0
    addiu   $1,$1,0x0              # Desld_st.dst
    addu    $1,$1,$8
    sw      $11,0x0($1)
    jal     Desld_leave
    lui     $9,0x1f80
    ori     $9,$9,0x0
    lui     $1,0x0
    addiu   $1,$1,0x8              # Desld_st.src
    addu    $1,$1,$8
    sw      $9,0x0($1)
    jr      $15
    addiu   $2,$0,0x0

# Desld_leave
# called before each return of 0; loads s1 from Desld_st.saved_regs[1] and falls into Desld_restore
    .globl  Desld_leave
Desld_leave:
    lui     $1,0x0
    addiu   $1,$1,0x24             # Desld_st.saved_regs[1]
    addu    $1,$1,$8
    lw      $17,0x0($1)

# Desld_restore
# restore and return: t7 = s6 (the return address Desld_proc saved, used by the decoder's "jr t7"
# exits), restores s0 and s2-s6 from Desld_st.saved_regs, returns through ra
    .globl  Desld_restore
Desld_restore:
    addu    $15,$0,$22
    lui     $1,0x0
    addiu   $1,$1,0x20             # Desld_st.saved_regs[0]
    addu    $1,$1,$8
    lw      $16,0x0($1)
    lui     $1,0x0
    addiu   $1,$1,0x28             # Desld_st.saved_regs[2]
    addu    $1,$1,$8
    lw      $18,0x0($1)
    lui     $1,0x0
    addiu   $1,$1,0x2c             # Desld_st.saved_regs[3]
    addu    $1,$1,$8
    lw      $19,0x0($1)
    lui     $1,0x0
    addiu   $1,$1,0x30             # Desld_st.saved_regs[4]
    addu    $1,$1,$8
    lw      $20,0x0($1)
    lui     $1,0x0
    addiu   $1,$1,0x34             # Desld_st.saved_regs[5]
    addu    $1,$1,$8
    lw      $21,0x0($1)
    lui     $1,0x0
    addiu   $1,$1,0x38             # Desld_st.saved_regs[6]
    addu    $1,$1,$8
    lw      $22,0x0($1)
    jr      $31
    lui     $1,0x0
# restore s7 from Desld_st+0x3c (addiu, addu, lw); never run, they follow the return
    .word   0x2421003C
    .word   0x00280821
    .word   0x8C370000

# Desld_copy_loop
# loop head of Desld_copy: s0 = bytes left to copy (from s4), s2 = block size (32), s3 = Desld_copy.
# Each pass copies min(s0, 32) bytes by jumping into Desld_copy at the matching pair, with s5 and t3
# moved back by the skipped bytes; Desld_copy returns here while s0 is not 0
    .globl  Desld_copy_loop
Desld_copy_loop:
    addu    $16,$20,$0
Desld_copy_pass:
    addu    $12,$16,$0
    subu    $14,$12,$18
    bltz    $14,Desld_copy_enter
    subu    $14,$18,$12
    addiu   $14,$0,0x0
    addiu   $12,$18,0x0
Desld_copy_enter:
    sll     $15,$14,0x3
    sll     $13,$14,0x2
    addu    $15,$15,$13
    addu    $15,$19,$15
    subu    $21,$21,$14
    jr      $15
    subu    $11,$11,$14

# Desld_copy
# unrolled byte copy, 32 lbu/sb pairs (12 bytes of code each) from s5 to t3; the entry point selects
# the first byte. Afterwards source and destination advance by the bytes copied and s0 drops by the
# same count. Forward byte-wise, so an overlapping back-reference behaves like a byte loop
    .globl  Desld_copy
Desld_copy:
    lbu     $13,0x0($21)
    nop
    sb      $13,0x0($11)
    lbu     $13,0x1($21)
    nop
    sb      $13,0x1($11)
    lbu     $13,0x2($21)
    nop
    sb      $13,0x2($11)
    lbu     $13,0x3($21)
    nop
    sb      $13,0x3($11)
    lbu     $13,0x4($21)
    nop
    sb      $13,0x4($11)
    lbu     $13,0x5($21)
    nop
    sb      $13,0x5($11)
    lbu     $13,0x6($21)
    nop
    sb      $13,0x6($11)
    lbu     $13,0x7($21)
    nop
    sb      $13,0x7($11)
    lbu     $13,0x8($21)
    nop
    sb      $13,0x8($11)
    lbu     $13,0x9($21)
    nop
    sb      $13,0x9($11)
    lbu     $13,0xa($21)
    nop
    sb      $13,0xa($11)
    lbu     $13,0xb($21)
    nop
    sb      $13,0xb($11)
    lbu     $13,0xc($21)
    nop
    sb      $13,0xc($11)
    lbu     $13,0xd($21)
    nop
    sb      $13,0xd($11)
    lbu     $13,0xe($21)
    nop
    sb      $13,0xe($11)
    lbu     $13,0xf($21)
    nop
    sb      $13,0xf($11)
    lbu     $13,0x10($21)
    nop
    sb      $13,0x10($11)
    lbu     $13,0x11($21)
    nop
    sb      $13,0x11($11)
    lbu     $13,0x12($21)
    nop
    sb      $13,0x12($11)
    lbu     $13,0x13($21)
    nop
    sb      $13,0x13($11)
    lbu     $13,0x14($21)
    nop
    sb      $13,0x14($11)
    lbu     $13,0x15($21)
    nop
    sb      $13,0x15($11)
    lbu     $13,0x16($21)
    nop
    sb      $13,0x16($11)
    lbu     $13,0x17($21)
    nop
    sb      $13,0x17($11)
    lbu     $13,0x18($21)
    nop
    sb      $13,0x18($11)
    lbu     $13,0x19($21)
    nop
    sb      $13,0x19($11)
    lbu     $13,0x1a($21)
    nop
    sb      $13,0x1a($11)
    lbu     $13,0x1b($21)
    nop
    sb      $13,0x1b($11)
    lbu     $13,0x1c($21)
    nop
    sb      $13,0x1c($11)
    lbu     $13,0x1d($21)
    nop
    sb      $13,0x1d($11)
    lbu     $13,0x1e($21)
    nop
    sb      $13,0x1e($11)
    lbu     $13,0x1f($21)
    nop
    sb      $13,0x1f($11)
    addu    $21,$21,$14
    addu    $21,$21,$12
    addu    $11,$11,$12
    subu    $16,$16,$12
    bne     $16,$0,Desld_copy_pass
    addu    $11,$11,$14
    jr      $31
    nop
# Desld_st, zero-initialised: +0x00 dst, +0x08 src, +0x10 state, +0x14 pending, +0x18 end,
# +0x1c copy base, +0x20 saved s0-s7 (+0x04 and +0x0c unused)
Desld_st:
    .space  64

# memcpy16(dest $4, source $5, size $6)
# copies 16 bytes per pass until source reaches source + size; the test follows the copy, so at least
# one block is copied; size must be a non-zero multiple of 16
    .globl  memcpy16
memcpy16:
    addu    $6,$5,$6
memcpy16_loop:
    lw      $8,0x0($5)
    lw      $9,0x4($5)
    lw      $10,0x8($5)
    lw      $11,0xc($5)
    sw      $8,0x0($4)
    addiu   $5,$5,0x10
    sw      $9,0x4($4)
    sw      $10,0x8($4)
    sw      $11,0xc($4)
    sltu    $2,$5,$6
    bne     $2,$0,memcpy16_loop
    addiu   $4,$4,0x10
    jr      $31
    nop

# setexmask
# executes break 0x406 and returns; no caller
    .globl  setexmask
setexmask:
    break   0x406
    jr      $31
    nop
