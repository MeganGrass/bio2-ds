# scd — room script (SCD) editor, compiler and decompiler

`tools\scd.exe` decompiles the room scripts of an RDT room file to C, compiles that C back to the exact
bytes, and writes the result into a copy of the room. It reads and writes **Resident Evil 2 Dual Shock**
(the game of this repository) and **Resident Evil (1996)** on PlayStation, PC, Saturn and Nintendo DS,
including the 1995 samples.

The library is `scd_core.c` (interface and API documentation in `scd_core.h`), the command line is
`scd_cli.c`, the editor is the other `scd_*.c` files. The format details are in the comments at the top
of `scd_core.c` and next to each game profile at its end.

## Build

```
tools\build_scd.bat                 writes tools\scd.exe
tools\build_scd.bat <out.exe>       writes another file
tools\build_scd.bat test            builds the library tests (tmp\scd\scd_apitest.exe)
```

Visual Studio 2022 (or its Build Tools) is required: `cl` on `PATH`, or `SCD_VCVARS` set to `vcvars64.bat`.
The build must stay warning-free at `/W4`.

## Use

```
scd [-I <dir>]... [-G <game>] -d <in.rdt|in.scd> <out.c>       decompile to C
scd [-I <dir>]... [-G <game>] -c <in.c> <out.scd>              compile to a bare SCD
scd [-I <dir>]... [-G <game>] -c <in.c> <base.rdt> <out.rdt>   compile and write into a copy of base.rdt
scd [-G <game>] -x <in.rdt> <out.scd>                          extract the bare SCD
scd [-G <game>] -i <in.scd> <base.rdt> <out.rdt>               insert a bare SCD into a copy of base.rdt
scd [-G <game>] -t <in.rdt|dir>...                             self-test: decompile, compile, write, compare
scd [file.rdt|file.scd|file.c]...                              the editor
```

`-c` with a base room prints the new size, the sector checksum and the sector count, because the game
checks them against its file table (RE2 `FILE_LOC.H`; RE1 `g_CdFileTable`).

## Games

Without `-G`, a room file is recognised by its header and a source file by its line
`#pragma scd game <name>`, which `scd -d` writes (a source without it is RE2).

| `-G` | Game and discs | Notes |
|---|---|---|
| `re2ds` | Resident Evil 2 Dual Shock (default) | init block `+0x48`, event block `+0x4C` |
| `re1` | Resident Evil, PlayStation: original, Director's Cut, Dual Shock, Trial Edition, beta 1996-01-31, sample 1996-02-08, all regions | init `+0x60`, main `+0x64`, events `+0x68` |
| `re1pc` | Resident Evil, PC | PC rooms have the PlayStation header: give `-G re1pc` (opcodes `0x4F` / `0x50` are the costume opcodes) |
| `re1sat` | Resident Evil, Saturn | rooms are LZ-packed; the scripts are read from and written to the unpacked room, which is packed again |
| `re1nds` | Resident Evil: Deadly Silence, Nintendo DS (USA ARM9 handlers) | init `+0x58`, main `+0x5C`, events `+0x60`; rooms are entries of `cpac_stage*.bin` |
| `re1oct` / `re1oct2` | sample 1995-10-04 (Japan), first / second character's scripts | init / main `+0x60` / `+0x64`, events `+0x70`; second set `+0x68` / `+0x6C`, events `+0x74` |
| `re1aug` / `re1aug2` | sample 1995-08-04 (Japan), first / second script pair | load / enter scripts `+0x90` / `+0x94` and `+0x98` / `+0x9C`; no event table in the rooms |

## Headers

The decompiler writes names from the headers in `Bio2\prog\def`; a number is always valid in place of
a name. Headers are searched next to the input file, then in each `-I` directory, then in
`..\Bio2\prog\def` relative to `scd.exe`.

- RE2 scripts include `SCENARIO.H`, `SCD_DEF.H` and `SCD_OP.H`. `scd -g <file>` writes the
  declarations of `SCD_OP.H` from the opcode table.
- RE1 scripts include `SCD_RE1.H`: flag banks, operators, area types, items, enemies and more, each
  group marked `// @scd <group>`. `scd.exe` carries a copy (the "BEGIN generated from" block in
  `scd_core.c`) and needs no header folder for RE1; regenerate that block after editing the header.

## RE1 source

```c
#pragma scd game re1
#include "SCD_RE1.H"

void sce_init(void) { ... }        /* init script, block 0;  sce_init_01, ... the next blocks */
void sce_main_00(void) { ... }     /* main script blocks */
const void* sce_event_table[] = { sce_event_00, 0, ... };
void sce_event_00(void) { ... }    /* event scripts, by table index */
```

- Init and main are chains of length-prefixed blocks: one function per block.
- RE1 has only `Ifel_ck` / `Else_ck` / `Endif`. A script whose if / else nests is written as C
  `if` / `else`; otherwise it is written flat, with `Ifel_ck(label)`, `Else_ck(label)`, `Endif()` and labels.
- `Se_on`, `Enemy_prop_set` and `Player_prop_set` change length with an operand. Each length is its
  own name (`Se_on6`, `Enemy_prop_set4` / `Enemy_prop_set8`, `Player_prop_set2`); the compiler refuses a
  form that does not match its operands.
- Event scripts use their own statements: `Evt_sleep(n)`, `Evt_wait_message()`, `Evt_yield()`,
  `return`, `for` repeat loops, `do { } while (Op(...))`, `Evt_scd { block { ... } }` for an embedded
  script chain, `Evt_op(Op(...))` for one instruction, and the animation / movement commands. The
  complete list is the "RE1 event scripts" comment in `scd_core.c`.
- Bytes that are not in the form the game's own tools wrote are kept as `raw(...)`, so every room
  compiles back to its exact bytes.
- A bare RE1 SCD (`-x`, `-c` to `.scd`) is the `SCD1` file the tool writes: a 32-byte header, then the
  init, main and event sections.

## Verified results

`scd -t` over every room file (a file without scripts is a placeholder and is reported as
"not an RDT"). Every room listed compiles back to its exact bytes. No script or event script is written
as raw bytes as a whole; the last column counts single event statements kept as `raw(...)`.

| Disc | Rooms with scripts | Init / main scripts | Event scripts | Raw event statements |
|---|---:|---:|---:|---:|
| RE2 Dual Shock USA, Leon / Claire | 250 / 250 | 2,568 / 2,516 | — | — |
| RE1 original USA, Japan, Europe | 320 each | 513 each | 1,965 each | 47 each |
| RE1 original France / Germany | 322 / 318 | 515 / 513 | 1,965 each | 47 each |
| RE1 Director's Cut USA / Japan | 334 each | 551 each | 2,192 / 2,199 | 57 each |
| RE1 Director's Cut Europe, France, Germany | 334 each | 551 each | 2,196 each | 57 each |
| RE1 Dual Shock USA / Japan | 334 / 344 | 551 / 568 | 2,200 / 2,261 | 51 each |
| RE1 Trial Edition (Japan) | 97 | 146 | 556 | 31 |
| RE1 beta 1996-01-31 / sample 1996-02-08 | 320 / 320 | 507 / 511 | 1,914 / 1,934 | 47 / 49 |
| RE1 PC USA (`-G re1pc`) | 320 | 513 | 1,969 | 47 |
| RE1 Saturn USA | 335 | 529 | 1,990 | 47 |
| RE1 Deadly Silence USA | 337 | 568 | 2,191 | 67 |
| RE1 sample 1995-10-04 (`re1oct` / `re1oct2`) | 25 / 25 | 103 / 105 | 24 / 39 | 10 / 33 |
| RE1 sample 1995-08-04 (`re1aug` / `re1aug2`) | 16 / 16 | 53 / 53 | — | — |

A Saturn room written back decompresses to exactly the right bytes, but its compressed stream is not
byte-identical to the disc file (2 of 335 unchanged rooms repack identically).
