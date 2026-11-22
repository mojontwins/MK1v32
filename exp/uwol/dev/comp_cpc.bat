@echo off
rem Uwol, Quest for Money - Amstrad CPC build (Windows). comp_cpc.sh does the same.
rem MK1 v3.2's standard CPC engine (cpcrslib, superbuffer), mode 0, 16 colours.
rem The graphics are placeholders made from the ZX ones (tools\uwol_conv.py); pens 1
rem and 2 are each room's background colours. The songs are MK1's demo ones.
rem
rem cpctape.exe and cpcdsk.exe are MK1 tools (utils\*.bas: compile them once with
rem fbc cpctape.bas cmdlineparser.bas, same for cpcdsk); the loaders are z80asm's.
rem
rem   comp_cpc.bat               convert resources + compile + snapshot, tape, disk
rem   comp_cpc.bat justcompile

set game=uwol_cpc
set G=..\gfx\cpc
set OM=platform=cpc cpcmode=0 pal=%G%\pal.png
cd /d %~dp0

if [%1]==[justcompile] goto :compile

echo Converting resources
..\utils\ene2h.exe ..\enems\enems.ene enems.h 2bytes > nul
..\utils\mkts_om.exe %OM% mode=chars greyordered in=%G%\font.png out=font.bin silent > nul
rem Loading screen (its palette: system\loadpal.inc, from ..\tools\uwol_loadpal.py)
..\utils\mkts_om.exe platform=cpc cpcmode=0 pal=%G%\pal_loading.png mode=scr in=%G%\loading.png out=loading.scr silent > nul
..\utils\mkts_om.exe %OM% mode=strait2x2 greyordered in=%G%\work.png out=work.bin silent > nul
..\utils\mkts_om.exe %OM% mode=sprites in=%G%\sprites.png out=sprites.bin mappings=cpc\spriteset_mappings.h max=25 pixelperfectm0 silent > nul
..\utils\mkts_om.exe %OM% mode=sprites in=%G%\sprites_extra.png out=sprites_extra.bin max=2 silent > nul
..\utils\mkts_om.exe platform=cpc mode=palsasassembly in=%G%\pal.png prefix=my_inks out=cpc\pal.h silent > nul
for %%s in (title marco ending ending2) do (
	..\utils\mkts_om.exe %OM% mode=superbuffer in=%G%\%%s.png out=%%s.bin silent > nul
	if exist %%sc_cpc.bin del %%sc_cpc.bin
	..\utils\zx0.exe %%s.bin %%sc_cpc.bin > nul
)
rem The logo: the game palette with olive in pen 2 (custom.h sets it)
..\utils\mkts_om.exe platform=cpc cpcmode=0 pal=%G%\pal_logo.png mode=superbuffer in=%G%\logo.png out=logo.bin silent > nul
if exist logoc_cpc.bin del logoc_cpc.bin
..\utils\zx0.exe logo.bin logoc_cpc.bin > nul
..\utils\pasmo.exe system\cpc_TrPixLutM0.asm trpixlut.bin > nul
for %%m in (..\ogt\uwol_*.mus) do (
	if exist %%m.bin del %%m.bin
	..\utils\zx0.exe %%m %%m.bin > nul
)
if exist trpixlutc.bin del trpixlutc.bin
..\utils\zx0.exe trpixlut.bin trpixlutc.bin > nul

:compile
echo Compiling
zcc +cpc -m -vn -unsigned -zorg=1024 -lcpcrslib_mt -o %game%.bin system\tilemap_conf.asm churromain.c -DCPC -DMODE_0 || goto :error
..\utils\printsize.exe %game%.bin
if exist %game%.sna del %game%.sna
..\utils\cpctbin2sna.exe %game%.bin 0x400 -pc 0x400 -o %game%.sna > nul
echo Output: %game%.sna

rem Tape: system\uwpre.asm (firmware file, RUN"") loads system\uwloader.asm (raw) at
rem BA00, which loads the loading screen (zx0, raw), unpacks it to C000, then loads
rem the game (zx0, raw) and unpacks it to 0400.
rem Disk: RUN"UWOL runs system\uwdisk.asm (UWOL.BIN, at 8000), which loads UWOL.SCR
rem (the loading screen) to C000 and UWOLGAME.BIN (the game) to 0400.
if exist main.zx0 del main.zx0
if exist loading.zx0 del loading.zx0
..\utils\zx0.exe loading.scr.bin loading.zx0 > nul
..\utils\zx0.exe %game%.bin main.zx0 > nul
for %%I in (loading.zx0) do set SCR=%%~zI
for %%I in (main.zx0) do set MAIN=%%~zI
(echo 	defc SCR_SIZE = %SCR%& echo 	defc MAIN_SIZE = %MAIN%& echo 	defc LOADER_SIZE = 0) > system\sizes.inc
pushd system
z80asm -b uwloader.asm || (popd & goto :error)
popd
for %%I in (system\uwloader.bin) do set LDR=%%~zI
(echo 	defc SCR_SIZE = %SCR%& echo 	defc MAIN_SIZE = %MAIN%& echo 	defc LOADER_SIZE = %LDR%) > system\sizes.inc
pushd system
z80asm -b uwpre.asm || (popd & goto :error)
z80asm -b uwdisk.asm || (popd & goto :error)
popd
..\utils\cpctape.exe in=system\uwpre.bin out=%game%.cdt mode=fw name=UWOL new > nul
..\utils\cpctape.exe in=system\uwloader.bin out=%game%.cdt mode=raw pause=100 > nul
..\utils\cpctape.exe in=loading.zx0 out=%game%.cdt mode=raw pause=100 > nul
..\utils\cpctape.exe in=main.zx0 out=%game%.cdt mode=raw > nul
..\utils\cpcdsk.exe out=%game%.dsk file1=system\uwdisk.bin,UWOL.BIN,0x8000,0x8000 file2=loading.scr.bin,UWOL.SCR,0xC000,0xC000 file3=%game%.bin,UWOLGAME.BIN,0x400,0x400 > nul
del system\*.obj system\*.map system\*.sym system\*.err main.zx0 loading.zx0 2> nul
echo Output: %game%.cdt (RUN""), %game%.dsk (RUN"UWOL)
goto :end

:error
echo ERROR
exit /b 1

:end
