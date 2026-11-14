/*
 *  Resident Evil 2 DUAL SHOCK Version (1998)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  SLUS-00748 (Leon), SLUS-00756 (Claire)
 *
 *  D:\Bio2\prog\def\CONFIG_TAIL0.C
 */

// Link-only padding object for the CONFIG overlay group: a separate translation
// unit linked in purely to occupy one linker section slot, absorbing the one-time
// alignment padding inserted at the transition from the CONFIG BSS commons pool
// into the custom sections that follow, so those sections land at their correct
// offsets. Not decompiled game code.
unsigned char Cnf_tail_pad[4] __attribute__((section("CONFIG.tail0"))) = {0, 0, 0, 0};    // deliberately has no #include; UCHAR (TYPES.H) is unavailable here
