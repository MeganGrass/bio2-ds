## Resident Evil 2 DUAL SHOCK Version (1998)
## Complete Decompilation (MIPS R3000A ASM -> C)
## 
## Sony PlayStation (1994)
## SLUS-00748 (Leon), SLUS-00756 (Claire)
## SLPS-01510 (Leon), SLPS-01511 (Claire)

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

## Disc selection: "make" builds disc 1 (Leon, SLUS_007.48); "make DISC=2" builds disc 2 (Claire, SLUS_007.56).
## DISC=2 defines DISC2 for every translation unit; the disc-specific source is under #ifdef DISC2 ... #else ... #endif.
## Each build goes into its own directory, build\PlayStation\disc-<1|2>-<en-us|ja-jp|it-it|de-de|fr-fr|es-es|en-gb>, so building one never touches the
## others (every object is recompiled each run). The exes keep their retail names inside their directory.
## Override the directory with "make OUT=<dir>" (backslash paths, relative to the project root).
## PAD_LIB is the LIBPAD archive in $(CUSTOM_SDK) the build links: USA disc 2 (Claire) has the stock PADPORTD member;
## USA disc 1 (Leon), both Japanese discs and the Italian, German, French, Spanish and United Kingdom disc 1 have the extended one; the Italian, German, French, Spanish and United Kingdom disc 2 follow USA disc 2.
## Locale selection: "make" builds the USA source (LOCALE=EN_US); "make LOCALE=JA_JP" builds the Japanese source:
## disc 1 (SLPS_015.10), or with DISC=2 disc 2 (SLPS_015.11). Every translation unit gets
## -DLOCALE_EN_US, -DLOCALE_JA_JP, -DLOCALE_IT_IT, -DLOCALE_DE_DE, -DLOCALE_FR_FR, -DLOCALE_ES_ES or -DLOCALE_EN_GB; the Japanese source is under #ifdef LOCALE_JA_JP ... #else ...
## #endif. "make LOCALE=IT_IT" builds the Italian source: disc 1 (SLES_009.75), or with DISC=2 disc 2 (SLES_109.75); it takes the USA
## source wherever no #if names LOCALE_IT_IT. "make LOCALE=DE_DE" builds the German source: disc 1 (SLES_009.74), or with DISC=2 disc 2
## (SLES_109.74); it takes the USA source wherever no #if names LOCALE_DE_DE. "make LOCALE=FR_FR" builds the French source: disc 1
## (SLES_009.73), or with DISC=2 disc 2 (SLES_109.73); it takes the USA source wherever no #if names LOCALE_FR_FR.
## "make LOCALE=ES_ES" builds the Spanish source: disc 1 (SLES_009.76), or with DISC=2 disc 2 (SLES_109.76); it takes the USA
## source wherever no #if names LOCALE_ES_ES. "make LOCALE=EN_GB" builds the United Kingdom English source: disc 1 (SLES_009.72), or with
## DISC=2 disc 2 (SLES_109.72); it takes the USA source wherever no #if names LOCALE_EN_GB.
DISC		?=1
LOCALE		?=EN_US
ifeq ($(DISC),2)
DISCOPT		=-DDISC2
EXE_NAME	=SLUS_007.56
PAD_LIB		=LIBPAD_D2.LIB
else ifeq ($(DISC),1)
DISCOPT		=
EXE_NAME	=SLUS_007.48
PAD_LIB		=LIBPAD.LIB
else
$(error DISC must be 1 or 2)
endif

OUT_NAME	=disc-$(DISC)-en-us
CPEOPT		=
ifeq ($(LOCALE),JA_JP)
PAD_LIB		=LIBPAD.LIB
ifeq ($(DISC),2)
EXE_NAME	=SLPS_015.11
else
EXE_NAME	=SLPS_015.10
endif
CPEOPT		=-japan
OUT_NAME	=disc-$(DISC)-ja-jp
else ifeq ($(LOCALE),IT_IT)
ifeq ($(DISC),2)
EXE_NAME	=SLES_109.75
else
EXE_NAME	=SLES_009.75
endif
OUT_NAME	=disc-$(DISC)-it-it
## LOCALE_TEX_PAL selects the code shared by the locales that use the 8x14 TEX_PAL.TIM font, the movie caption tables and the 8 pixel layouts.
DISCOPT		+=-DLOCALE_TEX_PAL
else ifeq ($(LOCALE),DE_DE)
ifeq ($(DISC),2)
EXE_NAME	=SLES_109.74
else
EXE_NAME	=SLES_009.74
endif
OUT_NAME	=disc-$(DISC)-de-de
DISCOPT		+=-DLOCALE_TEX_PAL
else ifeq ($(LOCALE),FR_FR)
ifeq ($(DISC),2)
EXE_NAME	=SLES_109.73
else
EXE_NAME	=SLES_009.73
endif
OUT_NAME	=disc-$(DISC)-fr-fr
DISCOPT		+=-DLOCALE_TEX_PAL
else ifeq ($(LOCALE),ES_ES)
ifeq ($(DISC),2)
EXE_NAME	=SLES_109.76
else
EXE_NAME	=SLES_009.76
endif
OUT_NAME	=disc-$(DISC)-es-es
DISCOPT		+=-DLOCALE_TEX_PAL
else ifeq ($(LOCALE),EN_GB)
ifeq ($(DISC),2)
EXE_NAME	=SLES_109.72
else
EXE_NAME	=SLES_009.72
endif
OUT_NAME	=disc-$(DISC)-en-gb
else ifneq ($(LOCALE),EN_US)
$(error LOCALE must be EN_US, JA_JP, IT_IT, DE_DE, FR_FR, ES_ES or EN_GB)
endif
DISCOPT		+=-DLOCALE_$(LOCALE)

## Television standard: Bio2\def\REGION_PAL.H is the single switch. A PAL build is made by enabling "#define REGION_PAL" there (it
## is not a make option or a Visual Studio configuration). The makefile only has to know, to write the Europe area string into
## the executable header and to keep the PAL build apart from the NTSC one in build\PlayStation\disc-<n>-<locale>-pal.
HASH		:=\#
define NL


endef
ifneq ($(findstring $(NL)$(HASH)define REGION_PAL,$(NL)$(file <Bio2/def/REGION_PAL.H)),)
CPEOPT		=-europe
OUT_NAME	:=$(OUT_NAME)-pal
endif

OUT			?=build\PlayStation\$(OUT_NAME)
OUT			:=$(subst /,\,$(OUT))

## Commandline ##
CCOPT		=-c $(DISCOPT)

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
## deep in the PSYLINK step. Skipped for the "sdklib", "clean" and "checkproj" targets themselves, since none
## needs the custom library to already exist.
ifeq ($(filter sdklib clean checkproj,$(MAKECMDGOALS)),)
ifeq ($(wildcard $(CUSTOM_SDK)/LIBSND.LIB),)
$(error $(CUSTOM_SDK)\LIBSND.LIB not found -- run setup.bat once to build the custom PSY-Q library)
endif
ifeq ($(wildcard $(CUSTOM_SDK)/$(PAD_LIB)),)
$(error $(CUSTOM_SDK)\$(PAD_LIB) not found -- run setup.bat again to rebuild the custom PSY-Q library)
endif
endif
## These targets are commands, not files. Without this, the build\ directory that Visual Studio creates for its
## output would make the "build" target look up to date.
.PHONY: all build checkproj sdklib rebuild clean

all: build

## tools\projcheck.exe lists the files that bio2-ds.vcxproj / bio2-ds.vcxproj.filters are missing or list in error and exits
## nonzero if there are any ("make checkproj"). The build runs it first but only prints its report (the leading "-" ignores
## its exit code), so a stale project file never stops a build.
checkproj:
	tools\projcheck.exe

## tools\gen_serial.exe writes Bio2\def\SERIAL.H. tools\gen_msg.exe writes every Bio2\def\<locale>\MSG_*.H from
## Bio2\data\message\<locale>\MSG_*.TXT and rewrites a header only when its content changes. Both run before any file is compiled.
build:
	-tools\projcheck.exe
	if not exist $(OUT) mkdir $(OUT)
	tools\gen_serial.exe
	tools\gen_msg.exe
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\CD.C -o$(OUT)\CD.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)CONFIG Bio2\prog\CONFIG.C -o$(OUT)\CONFIG.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)DIEDEMO Bio2\prog\DIEDEMO.C -o$(OUT)\DIEDEMO.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)DIEDEMO Bio2\prog\DIESPR.C -o$(OUT)\DIESPR.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\DOOR.C -o$(OUT)\DOOR.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\DOOR_EX.C -o$(OUT)\DOOR_EX.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM1001 Bio2\prog\EM10.C -o$(OUT)\EM1001.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM1000 -DOVL_23 Bio2\prog\EM10.C -o$(OUT)\EM1000.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM2001 Bio2\prog\EM20.C -o$(OUT)\EM2001.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM2000 -DOVL_24 Bio2\prog\EM20.C -o$(OUT)\EM2000.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM2101 Bio2\prog\EM21.C -o$(OUT)\EM2101.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM2100 -DOVL_25 Bio2\prog\EM21.C -o$(OUT)\EM2100.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM2201 Bio2\prog\EM22.C -o$(OUT)\EM2201.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM2200 -DOVL_26 Bio2\prog\EM22.C -o$(OUT)\EM2200.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM2301 -DOVL_09 Bio2\prog\EM23.C -o$(OUT)\EM2301.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM2300 -DOVL_27 Bio2\prog\EM23.C -o$(OUT)\EM2300.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM2401 Bio2\prog\EM24.C -o$(OUT)\EM2401.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM2400 -DOVL_EM24_S0 Bio2\prog\EM24.C -o$(OUT)\EM2400.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM2501 Bio2\prog\EM25.C -o$(OUT)\EM2501.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM2500 -DOVL_28 Bio2\prog\EM25.C -o$(OUT)\EM2500.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM2601 Bio2\prog\EM26.C -o$(OUT)\EM2601.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM2600 -DOVL_29 Bio2\prog\EM26.C -o$(OUT)\EM2600.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM2701 Bio2\prog\EM27.C -o$(OUT)\EM2701.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM2700 -DOVL_2A Bio2\prog\EM27.C -o$(OUT)\EM2700.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM2801 Bio2\prog\EM28.C -o$(OUT)\EM2801.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM2800 -DOVL_2B Bio2\prog\EM28.C -o$(OUT)\EM2800.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM2901 Bio2\prog\EM29.C -o$(OUT)\EM2901.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM2900 -DOVL_2C Bio2\prog\EM29.C -o$(OUT)\EM2900.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM2A01 -DOVL_0F Bio2\prog\EM2A.C -o$(OUT)\EM2A01.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM2A00 -DOVL_2D Bio2\prog\EM2A.C -o$(OUT)\EM2A00.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM2B01 -DOVL_10 Bio2\prog\EM2B.C -o$(OUT)\EM2B01.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM2B00 -DOVL_2E Bio2\prog\EM2B.C -o$(OUT)\EM2B00.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM2C01 Bio2\prog\EM2C.C -o$(OUT)\EM2C01.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM2C00 -DOVL_2F Bio2\prog\EM2C.C -o$(OUT)\EM2C00.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM2D01 Bio2\prog\EM2D.C -o$(OUT)\EM2D01.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM2D00 -DOVL_30 Bio2\prog\EM2D.C -o$(OUT)\EM2D00.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM2E01 Bio2\prog\EM2E.C -o$(OUT)\EM2E01.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM2E00 -DOVL_31 Bio2\prog\EM2E.C -o$(OUT)\EM2E00.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM2F01 Bio2\prog\EM2F.C -o$(OUT)\EM2F01.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM2F00 -DOVL_32 Bio2\prog\EM2F.C -o$(OUT)\EM2F00.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM3001 Bio2\prog\EM30.C -o$(OUT)\EM3001.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM3000 -DOVL_33 Bio2\prog\EM30.C -o$(OUT)\EM3000.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM3101 Bio2\prog\EM31.C -o$(OUT)\EM3101.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM3100 -DOVL_34 Bio2\prog\EM31.C -o$(OUT)\EM3100.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM3301 -DOVL_17 Bio2\prog\EM33.C -o$(OUT)\EM3301.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM3300 -DOVL_35 Bio2\prog\EM33.C -o$(OUT)\EM3300.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM3401 Bio2\prog\EM34.C -o$(OUT)\EM3401.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM3400 -DOVL_36 Bio2\prog\EM34.C -o$(OUT)\EM3400.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM3601 Bio2\prog\EM36.C -o$(OUT)\EM3601.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM3600 -DOVL_37 Bio2\prog\EM36.C -o$(OUT)\EM3600.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM3701 Bio2\prog\EM37.C -o$(OUT)\EM3701.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM3700 -DOVL_38 Bio2\prog\EM37.C -o$(OUT)\EM3700.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM3A01 Bio2\prog\EM3A.C -o$(OUT)\EM3A01.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM3A00 -DOVL_3B Bio2\prog\EM3A.C -o$(OUT)\EM3A00.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM3B01 Bio2\prog\EM3B.C -o$(OUT)\EM3B01.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM3B00 -DOVL_3C Bio2\prog\EM3B.C -o$(OUT)\EM3B00.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM3E01 Bio2\prog\EM3E.C -o$(OUT)\EM3E01.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM3E00 -DOVL_3D Bio2\prog\EM3E.C -o$(OUT)\EM3E00.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM3F01 Bio2\prog\EM3F.C -o$(OUT)\EM3F01.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)EM3F00 -DOVL_3E Bio2\prog\EM3F.C -o$(OUT)\EM3F00.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\EM_SET.C -o$(OUT)\EM_SET.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\EM_SUB.C -o$(OUT)\EM_SUB.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\EM_SUB2.C -o$(OUT)\EM_SUB2.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)ENDING Bio2\prog\ENDING.C -o$(OUT)\ENDING.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\ESP.C -o$(OUT)\ESP.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\ESP_R.C -o$(OUT)\ESP_R.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)STAGE6 Bio2\prog\EX_BATTLE.C -o$(OUT)\EX_BATTLE.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\GAME.C -o$(OUT)\GAME.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\JOINT.C -o$(OUT)\JOINT.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\LINE_SCR.C -o$(OUT)\LINE_SCR.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\MAIN.C -o$(OUT)\MAIN.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\MD_SUB.C -o$(OUT)\MD_SUB.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)MEM_CARD Bio2\prog\MEM_CARD.C -o$(OUT)\MEM_CARD.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\MIZU_SYS.C -o$(OUT)\MIZU_SYS.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\MOJIDISP.C -o$(OUT)\MOJIDISP.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\MONITOR.C -o$(OUT)\MONITOR.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\MOVIE.C -o$(OUT)\MOVIE.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\OBA.C -o$(OUT)\OBA.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\OM.C -o$(OUT)\OM.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\OMA.C -o$(OUT)\OMA.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)OPENING Bio2\prog\OPENING.C -o$(OUT)\OPENING.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\PAD.C -o$(OUT)\PAD.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\PC_EVENT.C -o$(OUT)\PC_EVENT.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\PC_SYS.C -o$(OUT)\PC_SYS.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\PLAYER.C -o$(OUT)\PLAYER.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\PL_WEAPON.C -o$(OUT)\PL_WEP.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\POLY_SUB.C -o$(OUT)\POLY_SUB.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\PSP.C -o$(OUT)\PSP.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)RESULT Bio2\prog\RESULT.C -o$(OUT)\RESULT.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\ROOM.C -o$(OUT)\ROOM.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\ROOT_CK.C -o$(OUT)\ROOT_CK.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\SABUN.C -o$(OUT)\SABUN.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\SCA.C -o$(OUT)\SCA.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\SCE0.C -o$(OUT)\SCE0.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\SCE1.C -o$(OUT)\SCE1.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\SCE2.C -o$(OUT)\SCE2.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\SCE_AT.C -o$(OUT)\SCE_AT.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)SELECT Bio2\prog\SELECT.C -o$(OUT)\SELECT.OBJ
## ASM.S is LF (project source standard); ASPSX 2.56 rejects a bare LF line, so tools\lf2crlf.exe makes a
## CRLF build-only copy first (never written back to the source).
	tools\lf2crlf.exe Bio2\prog\ASM.S $(OUT)\ASM_crlf.s
	aspsx -q -G0 $(OUT)\ASM_crlf.s -o$(OUT)\ASM.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\def\LOADTASK.C -o$(OUT)\LOADTASK.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\SND.C -o$(OUT)\SND.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\SPL.C -o$(OUT)\SPL.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\SPL_AUTO.C -o$(OUT)\SPL_AUTO.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\SPL_SCE.C -o$(OUT)\SPL_SCE.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\SPL_SP.C -o$(OUT)\SPL_SP.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)STAGE1 Bio2\prog\STAGE1.C -o$(OUT)\STAGE1.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)STAGE2 Bio2\prog\STAGE2.C -o$(OUT)\STAGE2.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)STAGE3 Bio2\prog\STAGE3.C -o$(OUT)\STAGE3.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)STAGE4 Bio2\prog\STAGE4.C -o$(OUT)\STAGE4.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)STAGE5 Bio2\prog\STAGE5.C -o$(OUT)\STAGE5.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)STAGE6 Bio2\prog\STAGE6.C -o$(OUT)\STAGE6.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)STAGE7 Bio2\prog\STAGE7.C -o$(OUT)\STAGE7.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\STATUS.C -o$(OUT)\STATUS.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\ST_SUB00.C -o$(OUT)\ST_SUB00.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\ST_SUB01.C -o$(OUT)\ST_SUB01.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\ST_SUB02.C -o$(OUT)\ST_SUB02.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\ST_SUB04.C -o$(OUT)\ST_SUB04.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\SUB.C -o$(OUT)\SUB.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) $(OVLOPT)TITLE Bio2\prog\TITLE.C -o$(OUT)\TITLE.OBJ
	set CCPS_FLAGS=$(CCFLAGS)&& $(CC) $(CCOPT) Bio2\prog\TRANS.C -o$(OUT)\TRANS.OBJ
	tools\gen_overlay_id.exe $(OUT)
	aspsx -q -G0 $(OUT)\STAGE1_id.s -o$(OUT)\STAGE1_id.OBJ
	aspsx -q -G0 $(OUT)\STAGE2_id.s -o$(OUT)\STAGE2_id.OBJ
	aspsx -q -G0 $(OUT)\STAGE3_id.s -o$(OUT)\STAGE3_id.OBJ
	aspsx -q -G0 $(OUT)\STAGE4_id.s -o$(OUT)\STAGE4_id.OBJ
	aspsx -q -G0 $(OUT)\STAGE5_id.s -o$(OUT)\STAGE5_id.OBJ
	aspsx -q -G0 $(OUT)\STAGE6_id.s -o$(OUT)\STAGE6_id.OBJ
	aspsx -q -G0 $(OUT)\STAGE7_id.s -o$(OUT)\STAGE7_id.OBJ
	aspsx -q -G0 $(OUT)\ENDING_id.s -o$(OUT)\ENDING_id.OBJ
	aspsx -q -G0 $(OUT)\TITLE_id.s -o$(OUT)\TITLE_id.OBJ
	aspsx -q -G0 $(OUT)\DIEDEMO_id.s -o$(OUT)\DIEDEMO_id.OBJ
	aspsx -q -G0 $(OUT)\MEM_CARD_id.s -o$(OUT)\MEM_CARD_id.OBJ
	aspsx -q -G0 $(OUT)\CONFIG_id.s -o$(OUT)\CONFIG_id.OBJ
	aspsx -q -G0 $(OUT)\OPENING_id.s -o$(OUT)\OPENING_id.OBJ
	aspsx -q -G0 $(OUT)\SELECT_id.s -o$(OUT)\SELECT_id.OBJ
	aspsx -q -G0 $(OUT)\EM1001_id.s -o$(OUT)\EM1001_id.OBJ
	aspsx -q -G0 $(OUT)\EM1000_id.s -o$(OUT)\EM1000_id.OBJ
	aspsx -q -G0 $(OUT)\EM2001_id.s -o$(OUT)\EM2001_id.OBJ
	aspsx -q -G0 $(OUT)\EM2000_id.s -o$(OUT)\EM2000_id.OBJ
	aspsx -q -G0 $(OUT)\EM2101_id.s -o$(OUT)\EM2101_id.OBJ
	aspsx -q -G0 $(OUT)\EM2100_id.s -o$(OUT)\EM2100_id.OBJ
	aspsx -q -G0 $(OUT)\EM2201_id.s -o$(OUT)\EM2201_id.OBJ
	aspsx -q -G0 $(OUT)\EM2200_id.s -o$(OUT)\EM2200_id.OBJ
	aspsx -q -G0 $(OUT)\EM2301_id.s -o$(OUT)\EM2301_id.OBJ
	aspsx -q -G0 $(OUT)\EM2300_id.s -o$(OUT)\EM2300_id.OBJ
	aspsx -q -G0 $(OUT)\EM2401_id.s -o$(OUT)\EM2401_id.OBJ
	aspsx -q -G0 $(OUT)\EM2400_id.s -o$(OUT)\EM2400_id.OBJ
	aspsx -q -G0 $(OUT)\EM2501_id.s -o$(OUT)\EM2501_id.OBJ
	aspsx -q -G0 $(OUT)\EM2500_id.s -o$(OUT)\EM2500_id.OBJ
	aspsx -q -G0 $(OUT)\EM2601_id.s -o$(OUT)\EM2601_id.OBJ
	aspsx -q -G0 $(OUT)\EM2600_id.s -o$(OUT)\EM2600_id.OBJ
	aspsx -q -G0 $(OUT)\EM2701_id.s -o$(OUT)\EM2701_id.OBJ
	aspsx -q -G0 $(OUT)\EM2700_id.s -o$(OUT)\EM2700_id.OBJ
	aspsx -q -G0 $(OUT)\EM2801_id.s -o$(OUT)\EM2801_id.OBJ
	aspsx -q -G0 $(OUT)\EM2800_id.s -o$(OUT)\EM2800_id.OBJ
	aspsx -q -G0 $(OUT)\EM2901_id.s -o$(OUT)\EM2901_id.OBJ
	aspsx -q -G0 $(OUT)\EM2900_id.s -o$(OUT)\EM2900_id.OBJ
	aspsx -q -G0 $(OUT)\EM2A01_id.s -o$(OUT)\EM2A01_id.OBJ
	aspsx -q -G0 $(OUT)\EM2A00_id.s -o$(OUT)\EM2A00_id.OBJ
	aspsx -q -G0 $(OUT)\EM2B01_id.s -o$(OUT)\EM2B01_id.OBJ
	aspsx -q -G0 $(OUT)\EM2B00_id.s -o$(OUT)\EM2B00_id.OBJ
	aspsx -q -G0 $(OUT)\EM2C01_id.s -o$(OUT)\EM2C01_id.OBJ
	aspsx -q -G0 $(OUT)\EM2C00_id.s -o$(OUT)\EM2C00_id.OBJ
	aspsx -q -G0 $(OUT)\EM2D01_id.s -o$(OUT)\EM2D01_id.OBJ
	aspsx -q -G0 $(OUT)\EM2D00_id.s -o$(OUT)\EM2D00_id.OBJ
	aspsx -q -G0 $(OUT)\EM2E01_id.s -o$(OUT)\EM2E01_id.OBJ
	aspsx -q -G0 $(OUT)\EM2E00_id.s -o$(OUT)\EM2E00_id.OBJ
	aspsx -q -G0 $(OUT)\EM2F01_id.s -o$(OUT)\EM2F01_id.OBJ
	aspsx -q -G0 $(OUT)\EM2F00_id.s -o$(OUT)\EM2F00_id.OBJ
	aspsx -q -G0 $(OUT)\EM3001_id.s -o$(OUT)\EM3001_id.OBJ
	aspsx -q -G0 $(OUT)\EM3000_id.s -o$(OUT)\EM3000_id.OBJ
	aspsx -q -G0 $(OUT)\EM3101_id.s -o$(OUT)\EM3101_id.OBJ
	aspsx -q -G0 $(OUT)\EM3100_id.s -o$(OUT)\EM3100_id.OBJ
	aspsx -q -G0 $(OUT)\EM3301_id.s -o$(OUT)\EM3301_id.OBJ
	aspsx -q -G0 $(OUT)\EM3300_id.s -o$(OUT)\EM3300_id.OBJ
	aspsx -q -G0 $(OUT)\EM3401_id.s -o$(OUT)\EM3401_id.OBJ
	aspsx -q -G0 $(OUT)\EM3400_id.s -o$(OUT)\EM3400_id.OBJ
	aspsx -q -G0 $(OUT)\EM3601_id.s -o$(OUT)\EM3601_id.OBJ
	aspsx -q -G0 $(OUT)\EM3600_id.s -o$(OUT)\EM3600_id.OBJ
	aspsx -q -G0 $(OUT)\EM3701_id.s -o$(OUT)\EM3701_id.OBJ
	aspsx -q -G0 $(OUT)\EM3700_id.s -o$(OUT)\EM3700_id.OBJ
	aspsx -q -G0 $(OUT)\EM3A01_id.s -o$(OUT)\EM3A01_id.OBJ
	aspsx -q -G0 $(OUT)\EM3A00_id.s -o$(OUT)\EM3A00_id.OBJ
	aspsx -q -G0 $(OUT)\EM3B01_id.s -o$(OUT)\EM3B01_id.OBJ
	aspsx -q -G0 $(OUT)\EM3B00_id.s -o$(OUT)\EM3B00_id.OBJ
	aspsx -q -G0 $(OUT)\EM3E01_id.s -o$(OUT)\EM3E01_id.OBJ
	aspsx -q -G0 $(OUT)\EM3E00_id.s -o$(OUT)\EM3E00_id.OBJ
	aspsx -q -G0 $(OUT)\EM3F01_id.s -o$(OUT)\EM3F01_id.OBJ
	aspsx -q -G0 $(OUT)\EM3F00_id.s -o$(OUT)\EM3F00_id.OBJ
	aspsx -q -G0 $(OUT)\EM_BIN_0_id.s -o$(OUT)\EM_BIN_0_id.OBJ
## Makefile.link holds @PSYQ_4_0@/@PSYQ_4_2@ placeholders at rest, same as this file's own PSYQ_* variables
## -- no hardcoded SDK path anywhere except tools\sdkroot.ini -- and @OUT@/@OUTX@ for the output directory (single and
## doubled backslashes, the latter for the quoted file("...") strings), so every object and BIN path follows $(OUT).
## tools\gen_linkscript.exe resolves them to
## real paths in place right before PSYLINK runs (which reads Makefile.link directly and has no variable
## substitution of its own) and puts the placeholders back right after. Deliberately three plain recipe
## lines, not one line wrapping PSYLINK in a helper script or a nested cmd /c: this project's MSYS make
## mangles PSYLINK's own /c /m /n /l flags (rewrites them as POSIX-style paths) the moment PSYLINK is not
## the literal first word of the recipe line, so PSYLINK must be invoked directly, not wrapped in a
## helper script or a nested cmd /c. A failed link therefore leaves Makefile.link resolved (real paths)
## until the next build run, which resolves it again before linking -- harmless, self-correcting.
	tools\gen_linkscript.exe resolve $(OUT) $(PAD_LIB)
	$(LINK) $(LINKOPT) @MAKEFILE.LINK,$(OUT)\SLUS.CPE,$(OUT)\SLUS.SYM,$(OUT)\SLUS.MAP
	tools\gen_linkscript.exe revert $(OUT) $(PAD_LIB)
	$(CPE) $(CPEOPT) $(OUT)\SLUS.CPE $(OUT)\$(EXE_NAME)
	copy /Y $(OUT)\EM2E00.BIN $(OUT)\EM3900.BIN
	copy /Y $(OUT)\EM2E01.BIN $(OUT)\EM3901.BIN

## Builds the custom PSY-Q library (PSYLIB 2.07 from PSY-Q 4.0) into $(CUSTOM_SDK), once -- run this
## via setup.bat, not as part of a normal build. The library copies are made writable first: the SDK
## files are read-only and PSYLIB changes the copy in place. LIBSPU: the 4.0 library with the 3.7
## S_GVA module updated in. PSYLIB /u writes the updated module at the end of the member list;
## Makefile.link explains why that position gives DS's module order.
sdklib:
	if not exist $(CUSTOM_SDK) mkdir $(CUSTOM_SDK)
## LIBSND.LIB is removed first and written by the last step, so a build that stops anywhere leaves none behind,
## and "make" then asks for setup.bat instead of linking against partly built libraries.
	if exist $(CUSTOM_SDK)\LIBSND.LIB del $(CUSTOM_SDK)\LIBSND.LIB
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
## tools\sdk_members.txt (built from C, by tools\sdklibbuild.exe below).
	cd $(CUSTOM_SDK)&& PSYLIB /x $(PSYQ_4_0)\PSX\LIB\LIBSND.LIB SSCLOSE&& PSYLIB /x $(PSYQ_4_0)\PSX\LIB\LIBSND.LIB VOL
## LIBPAD: the 4.2 library with the 4.3 WAITRC2 module updated in (DS's setRC2wait/chkRC2wait match 4.3).
	copy /Y $(PSYQ_4_2)\LIB\LIBPAD.LIB $(CUSTOM_SDK)\LIBPAD.LIB
	attrib -R $(CUSTOM_SDK)\LIBPAD.LIB
	cd $(CUSTOM_SDK)&& PSYLIB /x $(PSYQ_4_3)\PSX\LIB\LIBPAD.LIB WAITRC2&& PSYLIB /u LIBPAD.LIB WAITRC2.OBJ
	del $(CUSTOM_SDK)\WAITRC2.OBJ
## The five LIBCARD 3.7 modules DS links into the MEM_CARD overlay (renamed to MEM_CARD.* below so the MEM_CARD
## group of Makefile.link can include them).
	cd $(CUSTOM_SDK)&& PSYLIB /x $(PSYQ_3_7)\LIB\LIBCARD.LIB C171 C172 CARD A78 A80
## tools\sdklibbuild.exe - builds every tools\sdk_members.txt member, writes $(CUSTOM_SDK)\LIBSND.LIB, patches the LIBSPU/LIBPAD
## rows and the PADPORTD .data fix (USA disc 1 and both Japanese discs) into the libraries copied above, writes
## LIBPAD_D2.LIB (the same LIBPAD with the stock PADPORTD, for USA disc 2), GTEREFS.OBJ and LIBCARD.LIB, and renames the
## five LIBCARD members' sections to MEM_CARD.*
	set SDKLIB_DIR=$(CUSTOM_SDK)&& tools\sdklibbuild.exe

rebuild: clean all
## Removes every build's directory (build\PlayStation, not the rest of build\), $(OUT) if overridden, and the OBJ\PSX
## directories older builds used.
clean:
	if exist build\PlayStation rmdir /s /q build\PlayStation
	if exist OBJ\PSX\DS rmdir /s /q OBJ\PSX\DS
	if exist $(OUT) rmdir /s /q $(OUT)
	if exist OBJ\PSX\BUILD rmdir /s /q OBJ\PSX\BUILD
