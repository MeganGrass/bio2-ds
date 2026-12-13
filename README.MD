<div align="center">
  <h1 style="margin-bottom:0">Resident Evil 2 DUAL SHOCK Version (1998)
  <br>Complete Decompilation (MIPS R3000A ASM -> C)
  </h1>
</div>

## About
- Almost all symbols were manually extracted from a [prerelease beta disc](https://tcrf.net/Proto:Resident_Evil_2_(PlayStation)/October_31,_1997_Prototype), dated October 31, 1997 (file: *MAIN.SYM*). The retail versions include some new functions and overlays, so some minor creative liberties had to be taken, but *only* for functions/structs/etc that did not have a symbol match to the beta build. During the reverse engineering process, the original developer's naming conventions were always strictly followed when forced to innovate. All symbols were manually mapped into IDA Pro around the year 2010, then eventually into Ghidra when that became available
- Every Resident Evil (aka BioHazard) game that initially launched on the Sony PlayStation (1994), excluding Gun Survivor, is an iteration of the same engine. The symbol file has been used as a base for mapping many other games over the years (RE1, 1.5, 2 and 3) across multiple platforms (PS1, GC, DC, PC, etc) and spawned many personal projects focused on RE modification. Some symbols were even retrieved from the retail DreamCast version of BioHazard 3 Last Escape, where uncompiled room scripts can be found. Everything was done with love, gradually over the course of many years when I found the free time and interest to do so. Some source files that I created for [other](https://github.com/MeganGrass/bioclone-remake) [projects](https://github.com/MeganGrass/Resident-Evil-2-Starter-Kit) and [other platforms](https://github.com/MeganGrass/RE2-Mod-SDK-Ext) are used in this repo
- I've completely lost the time required to manually export the disassembly by hand into something tangible for others. I finally used GhidraMCP with Claude (Haiku/Ultracode), asked it to export the disassembly to C, spent a few hours making sure everything was correct and matching my flawed interpretation of the Ghidra disassembly database. It's not perfect. I wasn't able to fully map only a couple structures before this, and my documentation request didn't turn out stellar at all, but the code is human-readable with all ported symbols and fairly easy to follow.
- Both Disc 1 (Leon) and Disc 2 (Claire) for different locales (en-US and ja-JP) are supported. Other (en-gb, fr-fr, de-de, it-it, es-es) locales are also supported, but are not fully tested. Both main executables and all overlays are completely decompiled and byte-matching. The *only* exclusion is a completely unreferenced serial string that is auto-generated at compile time (`CAPCOM-Jul 21 1998-12:41:47-CAPCOM` is updated with the current compile date/time).
- This project is currently undergoing several refactors, mainly to eliminate the use of magic numbers, and is not yet in a final/archive state.

## Build
- Sony PlayStation SDK (aka PSY-Q) is required
- manually set `tools\sdkroot.ini` with local PSY-Q SDK paths

### Windows
- run setup.bat to build the custom SDK
- run build.bat to build the executable. alternatively, build with provided Visual Studio solution

## Copyright Notice
Sony PlayStation is Copyright (©) [Sony Computer Entertainment Inc.](https://sonyinteractive.com/)

All rights, including the copyrights of game, scenario, music and program are reserved by [CAPCOM Co., Ltd.](https://www.capcom.com/)