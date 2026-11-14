## Resident Evil 2 DUAL SHOCK Version (1998)
## Complete Decompilation (MIPS R3000A ASM -> C)
## 
## Sony PlayStation (1994)
## SLUS-00748 (Leon), SLUS-00756 (Claire)

## tools\sdkroot.ini defines local PSY-Q SDK paths
## tools\ccps.exe and tools\sdklibbuild.exe both read sdkroot.ini
-include tools/sdkroot.ini
$(foreach v,PSYQ_4_0 PSYQ_3_7 PSYQ_4_2 PSYQ_4_3 PSYQ_4_0_VER_2,$(if $($(v)),,$(error $(v) is not set -- add it to tools\sdkroot.ini)))
PSYQ_4_0_FWD	:=$(subst \,/,$(PSYQ_4_0))

## location of custom PSY-Q library that was built with setup.bat
CUSTOM_SDK	=tools\custom-sdk
SHELL		:=C:/Windows/System32/cmd.exe

## The devkitPro make is an MSYS program (MAKE_HOST x86_64-pc-msys). MSYS rewrites a lone "/c" argument into the
## path "C:/" before it starts cmd.exe, so cmd.exe gets no /c switch and runs nothing. "//c" reaches cmd.exe as "/c".
## A native Windows make passes "/c" unchanged.
ifneq ($(findstring msys,$(MAKE_HOST))$(findstring cygwin,$(MAKE_HOST)),)
.SHELLFLAGS	:=//c
else
.SHELLFLAGS	:=/c
endif
PATH		:=$(PSYQ_4_0)\PSYQ;$(PATH)
CC			=tools\ccps.exe
LINK		=PSYLINK
CPE			=tools\cpe2exe.exe

## Commandline ##
CCOPT		=-c

## tools\ccps.exe compiles with the PSY-Q 4.0 compiler (COMPILER\CC1PSX.EXE, GNU C 2.7.2.SN32.3.7); the flags are CCFLAGS below,
## passed to it in CCPS_FLAGS (its built-in default is the same string, so the test harness compiles as the Makefile does)
OVLOPT		=-Wa,s

## Every object is compiled at -G 0. At -G 0 cc1psx keeps an object's data, string literals,
## local-initialiser templates and jump tables in source order in one .rdata stream, as DS has them (at -G 16 it
## writes all data before the code, and the jump tables after it). DS has no $gp-relative access; ASPSX runs at -G0.
CCFLAGS		=-O2 -G 0 -membedded-data -Wall -comments-c++

## /n raises PSYLINK 2.52's module limit: the link takes about 190 objects plus the library modules it pulls in
LINKOPT		=/c /m /n 1024 /l $(PSYQ_4_0_FWD)/PSX/LIB

## Project ##
## Catches "forgot to run setup.bat" up front with a clear message, instead of a confusing failure
## deep in the PSYLINK step. Skipped for the "sdklib" and "clean" targets themselves, since neither
## needs the custom library to already exist.
ifeq ($(filter sdklib clean,$(MAKECMDGOALS)),)
ifeq ($(wildcard $(CUSTOM_SDK)/LIBSND.LIB),)
$(error $(CUSTOM_SDK)\LIBSND.LIB not found -- run setup.bat once to build the custom PSY-Q library)
endif
endif
all: build
build:
	if not exist OBJ\PSX\BUILD mkdir OBJ\PSX\BUILD
	tools\gen_serial.exe
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\CD.C -oOBJ\PSX\BUILD\CD.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)CONFIG Bio2\prog\CONFIG.C -oOBJ\PSX\BUILD\CONFIG.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)CONFIG Bio2\prog\def\CONFIG_TAIL0.C -oOBJ\PSX\BUILD\CONFIG_TAIL0.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)DIEDEMO Bio2\prog\def\DIE.C -oOBJ\PSX\BUILD\DIEDEMO.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\DOOR.C -oOBJ\PSX\BUILD\DOOR.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\DOOR_EX.C -oOBJ\PSX\BUILD\DOOR_EX.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM1001 Bio2\prog\EM10.C -oOBJ\PSX\BUILD\EM1001.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM1000 -DOVL_23 Bio2\prog\EM10.C -oOBJ\PSX\BUILD\EM1000.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM2001 Bio2\prog\EM20.C -oOBJ\PSX\BUILD\EM2001.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM2000 -DOVL_24 Bio2\prog\EM20.C -oOBJ\PSX\BUILD\EM2000.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM2101 Bio2\prog\EM21.C -oOBJ\PSX\BUILD\EM2101.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM2100 -DOVL_25 Bio2\prog\EM21.C -oOBJ\PSX\BUILD\EM2100.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM2201 Bio2\prog\EM22.C -oOBJ\PSX\BUILD\EM2201.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM2200 -DOVL_26 Bio2\prog\EM22.C -oOBJ\PSX\BUILD\EM2200.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM2301 -DOVL_09 Bio2\prog\EM23.C -oOBJ\PSX\BUILD\EM2301.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM2300 -DOVL_27 Bio2\prog\EM23.C -oOBJ\PSX\BUILD\EM2300.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM2401 Bio2\prog\EM24.C -oOBJ\PSX\BUILD\EM2401.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM2400 -DOVL_EM24_S0 Bio2\prog\EM24.C -oOBJ\PSX\BUILD\EM2400.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM2501 Bio2\prog\EM25.C -oOBJ\PSX\BUILD\EM2501.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM2500 -DOVL_28 Bio2\prog\EM25.C -oOBJ\PSX\BUILD\EM2500.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM2601 Bio2\prog\EM26.C -oOBJ\PSX\BUILD\EM2601.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM2600 -DOVL_29 Bio2\prog\EM26.C -oOBJ\PSX\BUILD\EM2600.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM2701 Bio2\prog\EM27.C -oOBJ\PSX\BUILD\EM2701.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM2700 -DOVL_2A Bio2\prog\EM27.C -oOBJ\PSX\BUILD\EM2700.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM2801 Bio2\prog\EM28.C -oOBJ\PSX\BUILD\EM2801.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM2800 -DOVL_2B Bio2\prog\EM28.C -oOBJ\PSX\BUILD\EM2800.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM2901 Bio2\prog\EM29.C -oOBJ\PSX\BUILD\EM2901.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM2900 -DOVL_2C Bio2\prog\EM29.C -oOBJ\PSX\BUILD\EM2900.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM2A01 -DOVL_0F Bio2\prog\EM2A.C -oOBJ\PSX\BUILD\EM2A01.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM2A00 -DOVL_2D Bio2\prog\EM2A.C -oOBJ\PSX\BUILD\EM2A00.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM2B01 -DOVL_10 Bio2\prog\EM2B.C -oOBJ\PSX\BUILD\EM2B01.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM2B00 -DOVL_2E Bio2\prog\EM2B.C -oOBJ\PSX\BUILD\EM2B00.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM2C01 Bio2\prog\EM2C.C -oOBJ\PSX\BUILD\EM2C01.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM2C00 -DOVL_2F Bio2\prog\EM2C.C -oOBJ\PSX\BUILD\EM2C00.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM2D01 Bio2\prog\EM2D.C -oOBJ\PSX\BUILD\EM2D01.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM2D00 -DOVL_30 Bio2\prog\EM2D.C -oOBJ\PSX\BUILD\EM2D00.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM2E01 Bio2\prog\EM2E.C -oOBJ\PSX\BUILD\EM2E01.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM2E00 -DOVL_31 Bio2\prog\EM2E.C -oOBJ\PSX\BUILD\EM2E00.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM2F01 Bio2\prog\EM2F.C -oOBJ\PSX\BUILD\EM2F01.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM2F00 -DOVL_32 Bio2\prog\EM2F.C -oOBJ\PSX\BUILD\EM2F00.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM3001 Bio2\prog\EM30.C -oOBJ\PSX\BUILD\EM3001.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM3000 -DOVL_33 Bio2\prog\EM30.C -oOBJ\PSX\BUILD\EM3000.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM3101 Bio2\prog\EM31.C -oOBJ\PSX\BUILD\EM3101.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM3100 -DOVL_34 Bio2\prog\EM31.C -oOBJ\PSX\BUILD\EM3100.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM3301 -DOVL_17 Bio2\prog\EM33.C -oOBJ\PSX\BUILD\EM3301.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM3300 -DOVL_35 Bio2\prog\EM33.C -oOBJ\PSX\BUILD\EM3300.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM3401 Bio2\prog\EM34.C -oOBJ\PSX\BUILD\EM3401.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM3400 -DOVL_36 Bio2\prog\EM34.C -oOBJ\PSX\BUILD\EM3400.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM3601 Bio2\prog\EM36.C -oOBJ\PSX\BUILD\EM3601.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM3600 -DOVL_37 Bio2\prog\EM36.C -oOBJ\PSX\BUILD\EM3600.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM3701 Bio2\prog\EM37.C -oOBJ\PSX\BUILD\EM3701.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM3700 -DOVL_38 Bio2\prog\EM37.C -oOBJ\PSX\BUILD\EM3700.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM3A01 Bio2\prog\EM3A.C -oOBJ\PSX\BUILD\EM3A01.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM3A00 -DOVL_3B Bio2\prog\EM3A.C -oOBJ\PSX\BUILD\EM3A00.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM3B01 Bio2\prog\EM3B.C -oOBJ\PSX\BUILD\EM3B01.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM3B00 -DOVL_3C Bio2\prog\EM3B.C -oOBJ\PSX\BUILD\EM3B00.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM3E01 Bio2\prog\EM3E.C -oOBJ\PSX\BUILD\EM3E01.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM3E00 -DOVL_3D Bio2\prog\EM3E.C -oOBJ\PSX\BUILD\EM3E00.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM3F01 Bio2\prog\EM3F.C -oOBJ\PSX\BUILD\EM3F01.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM3F00 -DOVL_3E Bio2\prog\EM3F.C -oOBJ\PSX\BUILD\EM3F00.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\EM_SET.C -oOBJ\PSX\BUILD\EM_SET.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\EM_SUB.C -oOBJ\PSX\BUILD\EM_SUB.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\EM_SUB2.C -oOBJ\PSX\BUILD\EM_SUB2.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)ENDING Bio2\prog\ENDING.C -oOBJ\PSX\BUILD\ENDING.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\ESP.C -oOBJ\PSX\BUILD\ESP.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\ESP_R.C -oOBJ\PSX\BUILD\ESP_R.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\GAME.C -oOBJ\PSX\BUILD\GAME.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\JOINT.C -oOBJ\PSX\BUILD\JOINT.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\LINE_SCR.C -oOBJ\PSX\BUILD\LINE_SCR.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\MAIN.C -oOBJ\PSX\BUILD\MAIN.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\MD_SUB.C -oOBJ\PSX\BUILD\MD_SUB.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)MEM_CARD Bio2\prog\MEM_CARD.C -oOBJ\PSX\BUILD\MEM_CARD.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\MIZU_SYS.C -oOBJ\PSX\BUILD\MIZU_SYS.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\MOJIDISP.C -oOBJ\PSX\BUILD\MOJIDISP.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\MONITOR.C -oOBJ\PSX\BUILD\MONITOR.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\MOVIE.C -oOBJ\PSX\BUILD\MOVIE.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\OBA.C -oOBJ\PSX\BUILD\OBA.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\OM.C -oOBJ\PSX\BUILD\OM.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\OMA.C -oOBJ\PSX\BUILD\OMA.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)OPENING Bio2\prog\OPENING.C -oOBJ\PSX\BUILD\OPENING.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\PAD.C -oOBJ\PSX\BUILD\PAD.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\PC_EVENT.C -oOBJ\PSX\BUILD\PC_EVENT.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\PC_SYS.C -oOBJ\PSX\BUILD\PC_SYS.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\PLAYER.C -oOBJ\PSX\BUILD\PLAYER.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\def\PL_WEAPON.C -oOBJ\PSX\BUILD\PL_WEP.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\POLY_SUB.C -oOBJ\PSX\BUILD\POLY_SUB.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\PSP.C -oOBJ\PSX\BUILD\PSP.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)RESULT Bio2\prog\RESULT.C -oOBJ\PSX\BUILD\RESULT.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\ROOM.C -oOBJ\PSX\BUILD\ROOM.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\ROOT_CK.C -oOBJ\PSX\BUILD\ROOT_CK.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\SABUN.C -oOBJ\PSX\BUILD\SABUN.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\SCA.C -oOBJ\PSX\BUILD\SCA.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\SCE0.C -oOBJ\PSX\BUILD\SCE0.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\SCE1.C -oOBJ\PSX\BUILD\SCE1.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\SCE2.C -oOBJ\PSX\BUILD\SCE2.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\SCE_AT.C -oOBJ\PSX\BUILD\SCE_AT.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)SELECT Bio2\prog\SELECT.C -oOBJ\PSX\BUILD\SELECT.OBJ
## ASM.S is LF (project source standard); ASPSX 2.56 rejects a bare LF line, so tools\lf2crlf.exe makes a
## CRLF build-only copy first (never written back to the source).
	tools\lf2crlf.exe Bio2\prog\ASM.S OBJ\PSX\BUILD\ASM_crlf.s
	aspsx -q -G0 OBJ\PSX\BUILD\ASM_crlf.s -oOBJ\PSX\BUILD\ASM.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\def\MEM_OVL.C -oOBJ\PSX\BUILD\MEM_OVL.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\SND.C -oOBJ\PSX\BUILD\SND.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\SPL.C -oOBJ\PSX\BUILD\SPL.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\SPL_AUTO.C -oOBJ\PSX\BUILD\SPL_AUTO.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\SPL_SCE.C -oOBJ\PSX\BUILD\SPL_SCE.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\SPL_SP.C -oOBJ\PSX\BUILD\SPL_SP.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)STAGE1 Bio2\prog\STAGE1.C -oOBJ\PSX\BUILD\STAGE1.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)STAGE2 Bio2\prog\STAGE2.C -oOBJ\PSX\BUILD\STAGE2.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)STAGE3 Bio2\prog\STAGE3.C -oOBJ\PSX\BUILD\STAGE3.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)STAGE4 Bio2\prog\STAGE4.C -oOBJ\PSX\BUILD\STAGE4.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)STAGE5 Bio2\prog\STAGE5.C -oOBJ\PSX\BUILD\STAGE5.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)STAGE6 Bio2\prog\STAGE6.C -oOBJ\PSX\BUILD\STAGE6.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)STAGE7 Bio2\prog\STAGE7.C -oOBJ\PSX\BUILD\STAGE7.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\STATUS.C -oOBJ\PSX\BUILD\STATUS.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\ST_SUB00.C -oOBJ\PSX\BUILD\ST_SUB00.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\ST_SUB01.C -oOBJ\PSX\BUILD\ST_SUB01.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\ST_SUB02.C -oOBJ\PSX\BUILD\ST_SUB02.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\ST_SUB04.C -oOBJ\PSX\BUILD\ST_SUB04.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\SUB.C -oOBJ\PSX\BUILD\SUB.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)TITLE Bio2\prog\TITLE.C -oOBJ\PSX\BUILD\TITLE.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\TRANS.C -oOBJ\PSX\BUILD\TRANS.OBJ
	tools\gen_overlay_id.exe
	aspsx -q -G0 OBJ\PSX\BUILD\STAGE1_id.s -oOBJ\PSX\BUILD\STAGE1_id.OBJ
	aspsx -q -G0 OBJ\PSX\BUILD\STAGE2_id.s -oOBJ\PSX\BUILD\STAGE2_id.OBJ
	aspsx -q -G0 OBJ\PSX\BUILD\STAGE3_id.s -oOBJ\PSX\BUILD\STAGE3_id.OBJ
	aspsx -q -G0 OBJ\PSX\BUILD\STAGE4_id.s -oOBJ\PSX\BUILD\STAGE4_id.OBJ
	aspsx -q -G0 OBJ\PSX\BUILD\STAGE5_id.s -oOBJ\PSX\BUILD\STAGE5_id.OBJ
	aspsx -q -G0 OBJ\PSX\BUILD\STAGE6_id.s -oOBJ\PSX\BUILD\STAGE6_id.OBJ
	aspsx -q -G0 OBJ\PSX\BUILD\STAGE7_id.s -oOBJ\PSX\BUILD\STAGE7_id.OBJ
	aspsx -q -G0 OBJ\PSX\BUILD\ENDING_id.s -oOBJ\PSX\BUILD\ENDING_id.OBJ
	aspsx -q -G0 OBJ\PSX\BUILD\TITLE_id.s -oOBJ\PSX\BUILD\TITLE_id.OBJ
	aspsx -q -G0 OBJ\PSX\BUILD\DIEDEMO_id.s -oOBJ\PSX\BUILD\DIEDEMO_id.OBJ
	aspsx -q -G0 OBJ\PSX\BUILD\MEM_CARD_id.s -oOBJ\PSX\BUILD\MEM_CARD_id.OBJ
	aspsx -q -G0 OBJ\PSX\BUILD\CONFIG_id.s -oOBJ\PSX\BUILD\CONFIG_id.OBJ
	aspsx -q -G0 OBJ\PSX\BUILD\OPENING_id.s -oOBJ\PSX\BUILD\OPENING_id.OBJ
	aspsx -q -G0 OBJ\PSX\BUILD\SELECT_id.s -oOBJ\PSX\BUILD\SELECT_id.OBJ
	aspsx -q -G0 OBJ\PSX\BUILD\EM1001_id.s -oOBJ\PSX\BUILD\EM1001_id.OBJ
	aspsx -q -G0 OBJ\PSX\BUILD\EM1000_id.s -oOBJ\PSX\BUILD\EM1000_id.OBJ
	aspsx -q -G0 OBJ\PSX\BUILD\EM2001_id.s -oOBJ\PSX\BUILD\EM2001_id.OBJ
	aspsx -q -G0 OBJ\PSX\BUILD\EM2000_id.s -oOBJ\PSX\BUILD\EM2000_id.OBJ
	aspsx -q -G0 OBJ\PSX\BUILD\EM2101_id.s -oOBJ\PSX\BUILD\EM2101_id.OBJ
	aspsx -q -G0 OBJ\PSX\BUILD\EM2100_id.s -oOBJ\PSX\BUILD\EM2100_id.OBJ
	aspsx -q -G0 OBJ\PSX\BUILD\EM2201_id.s -oOBJ\PSX\BUILD\EM2201_id.OBJ
	aspsx -q -G0 OBJ\PSX\BUILD\EM2200_id.s -oOBJ\PSX\BUILD\EM2200_id.OBJ
	aspsx -q -G0 OBJ\PSX\BUILD\EM2301_id.s -oOBJ\PSX\BUILD\EM2301_id.OBJ
	aspsx -q -G0 OBJ\PSX\BUILD\EM2300_id.s -oOBJ\PSX\BUILD\EM2300_id.OBJ
	aspsx -q -G0 OBJ\PSX\BUILD\EM2401_id.s -oOBJ\PSX\BUILD\EM2401_id.OBJ
	aspsx -q -G0 OBJ\PSX\BUILD\EM2400_id.s -oOBJ\PSX\BUILD\EM2400_id.OBJ
	aspsx -q -G0 OBJ\PSX\BUILD\EM2501_id.s -oOBJ\PSX\BUILD\EM2501_id.OBJ
	aspsx -q -G0 OBJ\PSX\BUILD\EM2500_id.s -oOBJ\PSX\BUILD\EM2500_id.OBJ
	aspsx -q -G0 OBJ\PSX\BUILD\EM2601_id.s -oOBJ\PSX\BUILD\EM2601_id.OBJ
	aspsx -q -G0 OBJ\PSX\BUILD\EM2600_id.s -oOBJ\PSX\BUILD\EM2600_id.OBJ
	aspsx -q -G0 OBJ\PSX\BUILD\EM2701_id.s -oOBJ\PSX\BUILD\EM2701_id.OBJ
	aspsx -q -G0 OBJ\PSX\BUILD\EM2700_id.s -oOBJ\PSX\BUILD\EM2700_id.OBJ
	aspsx -q -G0 OBJ\PSX\BUILD\EM2801_id.s -oOBJ\PSX\BUILD\EM2801_id.OBJ
	aspsx -q -G0 OBJ\PSX\BUILD\EM2800_id.s -oOBJ\PSX\BUILD\EM2800_id.OBJ
	aspsx -q -G0 OBJ\PSX\BUILD\EM2901_id.s -oOBJ\PSX\BUILD\EM2901_id.OBJ
	aspsx -q -G0 OBJ\PSX\BUILD\EM2900_id.s -oOBJ\PSX\BUILD\EM2900_id.OBJ
	aspsx -q -G0 OBJ\PSX\BUILD\EM2A01_id.s -oOBJ\PSX\BUILD\EM2A01_id.OBJ
	aspsx -q -G0 OBJ\PSX\BUILD\EM2A00_id.s -oOBJ\PSX\BUILD\EM2A00_id.OBJ
	aspsx -q -G0 OBJ\PSX\BUILD\EM2B01_id.s -oOBJ\PSX\BUILD\EM2B01_id.OBJ
	aspsx -q -G0 OBJ\PSX\BUILD\EM2B00_id.s -oOBJ\PSX\BUILD\EM2B00_id.OBJ
	aspsx -q -G0 OBJ\PSX\BUILD\EM2C01_id.s -oOBJ\PSX\BUILD\EM2C01_id.OBJ
	aspsx -q -G0 OBJ\PSX\BUILD\EM2C00_id.s -oOBJ\PSX\BUILD\EM2C00_id.OBJ
	aspsx -q -G0 OBJ\PSX\BUILD\EM2D01_id.s -oOBJ\PSX\BUILD\EM2D01_id.OBJ
	aspsx -q -G0 OBJ\PSX\BUILD\EM2D00_id.s -oOBJ\PSX\BUILD\EM2D00_id.OBJ
	aspsx -q -G0 OBJ\PSX\BUILD\EM2E01_id.s -oOBJ\PSX\BUILD\EM2E01_id.OBJ
	aspsx -q -G0 OBJ\PSX\BUILD\EM2E00_id.s -oOBJ\PSX\BUILD\EM2E00_id.OBJ
	aspsx -q -G0 OBJ\PSX\BUILD\EM2F01_id.s -oOBJ\PSX\BUILD\EM2F01_id.OBJ
	aspsx -q -G0 OBJ\PSX\BUILD\EM2F00_id.s -oOBJ\PSX\BUILD\EM2F00_id.OBJ
	aspsx -q -G0 OBJ\PSX\BUILD\EM3001_id.s -oOBJ\PSX\BUILD\EM3001_id.OBJ
	aspsx -q -G0 OBJ\PSX\BUILD\EM3000_id.s -oOBJ\PSX\BUILD\EM3000_id.OBJ
	aspsx -q -G0 OBJ\PSX\BUILD\EM3101_id.s -oOBJ\PSX\BUILD\EM3101_id.OBJ
	aspsx -q -G0 OBJ\PSX\BUILD\EM3100_id.s -oOBJ\PSX\BUILD\EM3100_id.OBJ
	aspsx -q -G0 OBJ\PSX\BUILD\EM3301_id.s -oOBJ\PSX\BUILD\EM3301_id.OBJ
	aspsx -q -G0 OBJ\PSX\BUILD\EM3300_id.s -oOBJ\PSX\BUILD\EM3300_id.OBJ
	aspsx -q -G0 OBJ\PSX\BUILD\EM3401_id.s -oOBJ\PSX\BUILD\EM3401_id.OBJ
	aspsx -q -G0 OBJ\PSX\BUILD\EM3400_id.s -oOBJ\PSX\BUILD\EM3400_id.OBJ
	aspsx -q -G0 OBJ\PSX\BUILD\EM3601_id.s -oOBJ\PSX\BUILD\EM3601_id.OBJ
	aspsx -q -G0 OBJ\PSX\BUILD\EM3600_id.s -oOBJ\PSX\BUILD\EM3600_id.OBJ
	aspsx -q -G0 OBJ\PSX\BUILD\EM3701_id.s -oOBJ\PSX\BUILD\EM3701_id.OBJ
	aspsx -q -G0 OBJ\PSX\BUILD\EM3700_id.s -oOBJ\PSX\BUILD\EM3700_id.OBJ
	aspsx -q -G0 OBJ\PSX\BUILD\EM3A01_id.s -oOBJ\PSX\BUILD\EM3A01_id.OBJ
	aspsx -q -G0 OBJ\PSX\BUILD\EM3A00_id.s -oOBJ\PSX\BUILD\EM3A00_id.OBJ
	aspsx -q -G0 OBJ\PSX\BUILD\EM3B01_id.s -oOBJ\PSX\BUILD\EM3B01_id.OBJ
	aspsx -q -G0 OBJ\PSX\BUILD\EM3B00_id.s -oOBJ\PSX\BUILD\EM3B00_id.OBJ
	aspsx -q -G0 OBJ\PSX\BUILD\EM3E01_id.s -oOBJ\PSX\BUILD\EM3E01_id.OBJ
	aspsx -q -G0 OBJ\PSX\BUILD\EM3E00_id.s -oOBJ\PSX\BUILD\EM3E00_id.OBJ
	aspsx -q -G0 OBJ\PSX\BUILD\EM3F01_id.s -oOBJ\PSX\BUILD\EM3F01_id.OBJ
	aspsx -q -G0 OBJ\PSX\BUILD\EM3F00_id.s -oOBJ\PSX\BUILD\EM3F00_id.OBJ
	aspsx -q -G0 OBJ\PSX\BUILD\EM_BIN_0_id.s -oOBJ\PSX\BUILD\EM_BIN_0_id.OBJ
## Makefile.link holds @PSYQ_4_0@/@PSYQ_4_2@ placeholders at rest, same as this file's own PSYQ_* variables
## -- no hardcoded SDK path anywhere except tools\sdkroot.ini. tools\gen_linkscript.exe resolves them to
## real paths in place right before PSYLINK runs (which reads Makefile.link directly and has no variable
## substitution of its own) and puts the placeholders back right after. Deliberately three plain recipe
## lines, not one line wrapping PSYLINK in a helper script or a nested cmd /c: this project's MSYS make
## mangles PSYLINK's own /c /m /n /l flags (rewrites them as POSIX-style paths) the moment PSYLINK is not
## the literal first word of the recipe line, so PSYLINK must be invoked directly, not wrapped in a
## helper script or a nested cmd /c. A failed link therefore leaves Makefile.link resolved (real paths)
## until the next build run, which resolves it again before linking -- harmless, self-correcting.
	tools\gen_linkscript.exe resolve
	$(LINK) $(LINKOPT) @MAKEFILE.LINK,OBJ\PSX\BUILD\SLUS.CPE,OBJ\PSX\BUILD\SLUS.SYM,OBJ\PSX\BUILD\SLUS.MAP
	tools\gen_linkscript.exe revert
	$(CPE) OBJ\PSX\BUILD\SLUS.CPE OBJ\PSX\BUILD\SLUS_007.48
	copy /Y OBJ\PSX\BUILD\EM2E00.BIN OBJ\PSX\BUILD\EM3900.BIN
	copy /Y OBJ\PSX\BUILD\EM2E01.BIN OBJ\PSX\BUILD\EM3901.BIN

## Builds the custom PSY-Q library (PSYLIB 2.07 from PSY-Q 4.0) into $(CUSTOM_SDK), once -- run this
## via setup.bat, not as part of a normal build. The library copies are made writable first: the SDK
## files are read-only and PSYLIB changes the copy in place. LIBSPU: the 4.0 library with the 3.7
## S_GVA module updated in. PSYLIB /u writes the updated module at the end of the member list;
## Makefile.link explains why that position gives DS's module order.
sdklib:
	if not exist $(CUSTOM_SDK) mkdir $(CUSTOM_SDK)
	copy /Y $(PSYQ_4_0)\PSX\LIB\LIBSPU.LIB $(CUSTOM_SDK)\LIBSPU.LIB
	attrib -R $(CUSTOM_SDK)\LIBSPU.LIB
	cd $(CUSTOM_SDK)&& PSYLIB /x $(PSYQ_3_7)\LIB\LIBSPU.LIB S_GVA&& PSYLIB /u LIBSPU.LIB S_GVA.OBJ
## LIBSPU members Makefile.link includes explicitly, in DS's order (S_GVA is the 3.7 module put in above)
	cd $(CUSTOM_SDK)&& PSYLIB /x LIBSPU.LIB S_CRWA&& PSYLIB /x LIBSPU.LIB SPU&& PSYLIB /x LIBSPU.LIB S_INI&& PSYLIB /x LIBSPU.LIB S_DCB&& PSYLIB /x LIBSPU.LIB S_M_UTIL&& PSYLIB /x LIBSPU.LIB S_SK&& PSYLIB /x LIBSPU.LIB S_GKS&& PSYLIB /x LIBSPU.LIB S_STM&& PSYLIB /x LIBSPU.LIB S_GVA&& PSYLIB /x LIBSPU.LIB S_N2P
## LIBSND: 4.0_Ver_2 base with SSINIT replaced by the PSY-Q 4.0 PSX LIB member (sha E458BC1A = DS), by tools\sdklibbuild.exe.
## UT_AKO: no archive member matches; retail uses -G 0 producing rdata jump tables for volmode cases.
##   Library 3.7/4.0 UT_AKO were built at -G 16 (branches, no jump tables). The -G 0 object is compiled first,
##   then tools\sdklibbuild.exe replaces the 4.0_Ver_2 UT_AKO member in place, at its archive position.
	set CCPS_FLAGS=-O2 -G 0 -membedded-data -funsigned-char&& tools\ccps.exe Bio2\lib\UT_AKO.C -o$(CUSTOM_SDK)\UT_AKO.OBJ
## SSCLOSE and VOL from PSY-Q 4.0 LIBSND, included explicitly by Makefile.link (VOL = DS's 4.0 member). SSDECRES.OBJ comes from
## tmp\sdk_members.txt (built from C, by tools\sdklibbuild.exe below).
	cd $(CUSTOM_SDK)&& PSYLIB /x $(PSYQ_4_0)\PSX\LIB\LIBSND.LIB SSCLOSE&& PSYLIB /x $(PSYQ_4_0)\PSX\LIB\LIBSND.LIB VOL
## LIBPAD: the 4.2 library with the 4.3 WAITRC2 module updated in (DS's setRC2wait/chkRC2wait match 4.3).
	copy /Y $(PSYQ_4_2)\LIB\LIBPAD.LIB $(CUSTOM_SDK)\LIBPAD.LIB
	attrib -R $(CUSTOM_SDK)\LIBPAD.LIB
	cd $(CUSTOM_SDK)&& PSYLIB /x $(PSYQ_4_3)\PSX\LIB\LIBPAD.LIB WAITRC2&& PSYLIB /u LIBPAD.LIB WAITRC2.OBJ
	del $(CUSTOM_SDK)\WAITRC2.OBJ
## The five LIBCARD 3.7 modules DS links into the MEM_CARD overlay (renamed to MEM_CARD.* below so the MEM_CARD
## group of Makefile.link can include them).
	cd $(CUSTOM_SDK)&& PSYLIB /x $(PSYQ_3_7)\LIB\LIBCARD.LIB C171 C172 CARD A78 A80
## tools\sdklibbuild.exe - builds every tmp\sdk_members.txt member, writes $(CUSTOM_SDK)\LIBSND.LIB, patches the LIBSPU/LIBPAD
## rows and the PADPORTD .data fix into the libraries copied above, writes GTEREFS.OBJ and LIBCARD.LIB, and renames the five
## LIBCARD members' sections to MEM_CARD.*
	set SDKLIB_DIR=$(CUSTOM_SDK)&& tools\sdklibbuild.exe

rebuild: clean all
clean:
	if exist OBJ\PSX\BUILD rmdir /s /q OBJ\PSX\BUILD
