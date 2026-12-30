@echo off
rem Trabajo Basura - Windows build. comp.sh does the same.
rem
rem   comp.bat [zx|cpc] [justcompile] [noclean]
rem
rem cpc if no machine is given. justcompile: don't convert the resources again.
rem noclean: keep the intermediate .bin files.

set game=tb3
set om=cpc
if [%1]==[zx] goto :setom
if [%1]==[cpc] goto :setom
goto :omset
:setom
set om=%1
shift
:omset
set gfx=%om%
if [%om%]==[zx] set gfx=speccy
set mode=0

if [%mode%]==[0] goto :setmode0 
set mainspritesetmode=pixelperfectm%mode%lut
goto :set
:setmode0
set mainspritesetmode=pixelperfectm%mode%
:set

echo Making %game% (%om%)

if [%1]==[justcompile] goto :compile

..\utils\rle53map_sp.exe in=..\map\mapa.map out=mapa.bin size=5,4 scrsize=15,10 tlock=15 mk1h=mapa.h mk1locks fixmappy > nul
..\utils\ene2h.exe ..\enems\enems.ene enems.h 2bytes  > nul

if [%om%]==[cpc] goto :cpcgfx

..\utils\ts2bin.exe ..\gfx\%gfx%\font.png ..\gfx\%gfx%\work.png tileset.bin 7 > nul
..\utils\sprcnv.exe ..\gfx\%gfx%\sprites.png speccy\sprites.h  > nul
..\utils\png2scr.exe ..\gfx\%gfx%\title.png ..\gfx\%gfx%\title.scr  > nul
..\utils\png2scr.exe ..\gfx\%gfx%\marco.png ..\gfx\%gfx%\marco.scr  > nul
..\utils\png2scr.exe ..\gfx\%gfx%\ending.png ..\gfx\%gfx%\ending.scr  > nul
..\utils\png2scr.exe ..\gfx\%gfx%\loading.png loading.bin  > nul
if exist titlec.bin del titlec.bin
..\utils\zx0.exe ..\gfx\%gfx%\title.scr titlec.bin  > nul
if exist marcoc.bin del marcoc.bin
..\utils\zx0.exe ..\gfx\%gfx%\marco.scr marcoc.bin  > nul
if exist endingc.bin del endingc.bin
..\utils\zx0.exe ..\gfx\%gfx%\ending.scr endingc.bin  > nul
goto :compile

:cpcgfx
..\utils\mkts_om.exe platform=cpc cpcmode=%mode% pal=..\gfx\%gfx%\pal.png mode=chars greyordered in=..\gfx\%gfx%\font.png out=font.bin silent > nul
..\utils\mkts_om.exe platform=cpc cpcmode=%mode% pal=..\gfx\%gfx%\pal.png mode=strait2x2 greyordered in=..\gfx\%gfx%\work.png out=work.bin silent > nul
..\utils\mkts_om.exe platform=cpc cpcmode=%mode% pal=..\gfx\%gfx%\pal.png mode=sprites in=..\gfx\%gfx%\sprites.png out=sprites.bin mappings=cpc\spriteset_mappings.h max=16 %mainspritesetmode% silent > nul
..\utils\mkts_om.exe platform=cpc cpcmode=%mode% pal=..\gfx\%gfx%\pal.png mode=sprites in=..\gfx\%gfx%\sprites_extra.png out=sprites_extra.bin max=2 silent > nul
..\utils\mkts_om.exe platform=cpc cpcmode=%mode% pal=..\gfx\%gfx%\pal.png mode=sprites in=..\gfx\%gfx%\sprites_bullet.png out=sprites_bullet.bin metasize=1,1 max=1 silent > nul
..\utils\mkts_om.exe platform=cpc cpcmode=%mode% pal=..\gfx\%gfx%\pal.png mode=sprites in=..\gfx\%gfx%\sprites_sword.png out=sprites_sword.bin metasize=1,1 max=4 silent > nul
..\utils\mkts_om.exe platform=cpc mode=palsasassembly in=..\gfx\%gfx%\pal.png prefix=my_inks out=cpc\pal.h silent > nul 

..\utils\mkts_om.exe platform=cpc cpcmode=%mode% pal=..\gfx\%gfx%\pal.png mode=superbuffer in=..\gfx\%gfx%\marco.png out=marco.bin silent > nul
..\utils\mkts_om.exe platform=cpc cpcmode=%mode% pal=..\gfx\%gfx%\pal.png mode=superbuffer in=..\gfx\%gfx%\ending.png out=ending.bin silent > nul
..\utils\mkts_om.exe platform=cpc cpcmode=%mode% pal=..\gfx\%gfx%\pal.png mode=superbuffer in=..\gfx\%gfx%\title.png out=title.bin silent > nul
if exist titlec.bin del titlec.bin
..\utils\zx0.exe title.bin titlec.bin > nul
if exist marcoc.bin del marcoc.bin
..\utils\zx0.exe marco.bin marcoc.bin > nul
if exist endingc.bin del endingc.bin
..\utils\zx0.exe ending.bin endingc.bin > nul

:compile 

echo Making script
cd ..\script
..\utils\msc4.exe in=script.spt v=3 target=%om% interpreter=msc4i.asm debug >..\dev\msc.txt
copy script.spt.bin ..\dev > nul
move msc4i.asm ..\dev > nul
cd ..\dev

if [%om%]==[cpc] goto :cpccomp

rem Add msc4i.asm to the list of compiled sources if using scripting!
zcc +zx -m -vn -unsigned -zorg=24200 -lsplib2 -o %game%.bin msc4i.asm churromain.c -DSPECCY > nul
zcc +zx -a -vn -unsigned -zorg=24200 -lsplib2 -o %game%.asm msc4i.asm churromain.c -DSPECCY > nul
if %errorlevel% neq 0 goto :error

..\utils\printsize.exe %game%.bin
..\utils\bas2tap.exe -q -e -a10 -s"%game%" system/loader.bas %game%.tap  > nul
..\utils\bin2tap.exe -o %game%.tap -a 32768 -append loading.bin  > nul
..\utils\bin2tap.exe -o %game%.tap -a 24200 -append %game%.bin  > nul

echo Output: %game%.tap

goto :noerror

:cpccomp
..\utils\pasmo.exe system\cpc_TrPixLutM%mode%.asm trpixlut.bin
if exist trpixlutc.bin del trpixlutc.bin
..\utils\zx0.exe trpixlut.bin trpixlutc.bin > nul 2> nul
..\utils\wyzTrackerParser.exe ..\ogt\instrumentos.asm wyz\instrumentos.h

rem Add msc4i.asm to the list of compiled sources if using scripting!
zcc +cpc -m -vn -unsigned -zorg=1024 -lcpcrslib_mt -o %game%.bin system\tilemap_conf.asm msc4i.asm churromain.c -DCPC -DMODE_%mode% > nul
zcc +cpc -a -vn -unsigned -zorg=1024 -lcpcrslib_mt -o %game%.asm system\tilemap_conf.asm msc4i.asm churromain.c -DCPC -DMODE_%mode% > nul
if %errorlevel% neq 0 goto :error

..\utils\printsize.exe %game%.bin

if exist %game%.sna del %game%.sna
..\utils\cpctbin2sna.exe %game%.bin 0x400 -pc 0x400 -o %game%.sna
echo Output: %game%.sna

..\utils\mkts_om.exe platform=cpc cpcmode=%mode% pal=..\gfx\%gfx%\pal_loading.png mode=scr in=..\gfx\%gfx%\loading.png out=loading.bin silent > nul
if exist loading.c.bin del loading.c.bin
..\utils\zx7.exe loading.bin loading.c.bin > nul
if exist %game%.c.bin del %game%.c.bin
..\utils\zx7.exe %game%.bin %game%.c.bin > nul

..\utils\imanol.exe in=system\loadercpc.asm-orig out=system\loadercpc.asm ^
	scrc_size=?loading.c.bin ^
	mainbin_size=?%game%.c.bin ^
	loading_palette=!..\gfx\%gfx%\pal_loading.png ^
	loader_mode=0 > nul
rem The border colours while loading (system\loadercpc.asm-orig has the default)
..\utils\pasmo.exe --equ COLORES_CARGA=445Fh system\loadercpc.asm loader.bin  > nul

..\utils\imanol.exe in=system\preloadercpc.asm-orig out=system\preloadercpc.asm ^
	loader_size=?loader.bin ^
	loader_mode=0 > nul
..\utils\pasmo.exe system\preloadercpc.asm preloader.bin  > nul

if exist %game%.cdt del %game%.cdt
..\utils\cpc2cdt.exe -r %game% -m cpc -l 1024 -x 1024 -p 2000 preloader.bin %game%.cdt > nul
..\utils\cpc2cdt.exe -r LOADER -m raw1full -rl 740 -p 2000 loader.bin %game%.cdt > nul
..\utils\cpc2cdt.exe -r SCR -m raw1full -rl 740 -p 2000 loading.c.bin %game%.cdt > nul
..\utils\cpc2cdt.exe -r MAIN -m raw1full -rl 740 -p 2000 %game%.c.bin %game%.cdt > nul
echo Output: %game%.cdt

goto :noerror

:error
echo ERROR

:noerror

if [%1]==[noclean] goto :end 
if [%2]==[noclean] goto :end 

del ..\gfx\%gfx%\*.scr > nul 2> nul
del *.bin >nul

:end
