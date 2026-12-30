#!/bin/sh
# Trabajo Basura - Linux build. comp.bat does the same.
#
#   ./comp.sh [zx|cpc] [justcompile] [noclean]
#
# cpc if no machine is given. justcompile: don't convert the resources again.
# noclean: keep the intermediate .bin files.
#
# Needs: the MK1 z88dk for Linux in PATH and the native tools in $MK1_TOOLS
# (rle53map_sp, ene2h, ts2bin, sprcnv, png2scr, mkts_om, zx0, zx7, msc4, pasmo,
# wyzTrackerParser, imanol, printsize, cpctbin2sna, cpc2cdt and the Churrera's
# mktap).

set -e
cd "$(dirname "$0")"

game=tb3
om=cpc
case "$1" in zx|cpc) om=$1; shift ;; esac
gfx=$om
[ $om = zx ] && gfx=speccy
mode=0
if [ $mode = 0 ]; then mainspritesetmode=pixelperfectm$mode; else mainspritesetmode=pixelperfectm${mode}lut; fi
T=${MK1_TOOLS:-../utils}
# The map is mapa.MAP: Windows doesn't care about the case, Linux does
MAP=$(ls ../map/* | grep -i '/mapa\.map$' | head -1)

echo "Making $game ($om)"

if [ "$1" != "justcompile" ]; then
	$T/rle53map_sp in=$MAP out=mapa.bin size=5,4 scrsize=15,10 tlock=15 mk1h=mapa.h mk1locks fixmappy > /dev/null
	$T/ene2h ../enems/enems.ene enems.h 2bytes > /dev/null

	if [ $om = zx ]; then
		$T/ts2bin ../gfx/$gfx/font.png ../gfx/$gfx/work.png tileset.bin 7 > /dev/null
		$T/sprcnv ../gfx/$gfx/sprites.png speccy/sprites.h > /dev/null
		$T/png2scr ../gfx/$gfx/title.png ../gfx/$gfx/title.scr > /dev/null
		$T/png2scr ../gfx/$gfx/marco.png ../gfx/$gfx/marco.scr > /dev/null
		$T/png2scr ../gfx/$gfx/ending.png ../gfx/$gfx/ending.scr > /dev/null
		$T/png2scr ../gfx/$gfx/loading.png loading.bin > /dev/null
		$T/zx0 -f ../gfx/$gfx/title.scr titlec.bin > /dev/null
		$T/zx0 -f ../gfx/$gfx/marco.scr marcoc.bin > /dev/null
		$T/zx0 -f ../gfx/$gfx/ending.scr endingc.bin > /dev/null
	else
		P="platform=cpc cpcmode=$mode pal=../gfx/$gfx/pal.png"
		$T/mkts_om $P mode=chars greyordered in=../gfx/$gfx/font.png out=font.bin silent > /dev/null
		$T/mkts_om $P mode=strait2x2 greyordered in=../gfx/$gfx/work.png out=work.bin silent > /dev/null
		$T/mkts_om $P mode=sprites in=../gfx/$gfx/sprites.png out=sprites.bin mappings=cpc/spriteset_mappings.h max=16 $mainspritesetmode silent > /dev/null
		$T/mkts_om $P mode=sprites in=../gfx/$gfx/sprites_extra.png out=sprites_extra.bin max=2 silent > /dev/null
		$T/mkts_om $P mode=sprites in=../gfx/$gfx/sprites_bullet.png out=sprites_bullet.bin metasize=1,1 max=1 silent > /dev/null
		$T/mkts_om $P mode=sprites in=../gfx/$gfx/sprites_sword.png out=sprites_sword.bin metasize=1,1 max=4 silent > /dev/null
		$T/mkts_om platform=cpc mode=palsasassembly in=../gfx/$gfx/pal.png prefix=my_inks out=cpc/pal.h silent > /dev/null

		$T/mkts_om $P mode=superbuffer in=../gfx/$gfx/marco.png out=marco.bin silent > /dev/null
		$T/mkts_om $P mode=superbuffer in=../gfx/$gfx/ending.png out=ending.bin silent > /dev/null
		$T/mkts_om $P mode=superbuffer in=../gfx/$gfx/title.png out=title.bin silent > /dev/null
		$T/zx0 -f title.bin titlec.bin > /dev/null
		$T/zx0 -f marco.bin marcoc.bin > /dev/null
		$T/zx0 -f ending.bin endingc.bin > /dev/null
	fi
fi

echo "Making script"
cd ../script
$T/msc4 in=script.spt v=3 target=$om interpreter=msc4i.asm debug > ../dev/msc.txt
cp script.spt.bin ../dev/
mv msc4i.asm ../dev/
cd ../dev

if [ $om = zx ]; then
	zcc +zx -m -vn -unsigned -zorg=24200 -lsplib2 -o $game.bin msc4i.asm churromain.c -DSPECCY
	zcc +zx -a -vn -unsigned -zorg=24200 -lsplib2 -o $game.asm msc4i.asm churromain.c -DSPECCY

	$T/printsize $game.bin
	$T/mktap -o $game.tap -n $game -c $game.bin -a 24200 -s loading.bin > /dev/null

	echo "Output: $game.tap"
else
	$T/pasmo system/cpc_TrPixLutM$mode.asm trpixlut.bin
	$T/zx0 -f trpixlut.bin trpixlutc.bin > /dev/null 2>&1
	$T/wyzTrackerParser ../ogt/instrumentos.asm wyz/instrumentos.h

	zcc +cpc -m -vn -unsigned -zorg=1024 -lcpcrslib_mt -o $game.bin system/tilemap_conf.asm msc4i.asm churromain.c -DCPC -DMODE_$mode
	zcc +cpc -a -vn -unsigned -zorg=1024 -lcpcrslib_mt -o $game.asm system/tilemap_conf.asm msc4i.asm churromain.c -DCPC -DMODE_$mode

	$T/printsize $game.bin

	rm -f $game.sna
	$T/cpctbin2sna $game.bin 0x400 -pc 0x400 -o $game.sna
	echo "Output: $game.sna"

	$T/mkts_om platform=cpc cpcmode=$mode pal=../gfx/$gfx/pal_loading.png mode=scr in=../gfx/$gfx/loading.png out=loading.bin silent > /dev/null
	rm -f loading.c.bin $game.c.bin
	$T/zx7 loading.bin loading.c.bin > /dev/null
	$T/zx7 $game.bin $game.c.bin > /dev/null

	$T/imanol in=system/loadercpc.asm-orig out=system/loadercpc.asm \
		scrc_size=?loading.c.bin \
		mainbin_size=?$game.c.bin \
		loading_palette=!../gfx/$gfx/pal_loading.png \
		loader_mode=0 > /dev/null
	# The border colours while loading (system/loadercpc.asm-orig has the default)
	$T/pasmo --equ COLORES_CARGA=445Fh system/loadercpc.asm loader.bin > /dev/null

	$T/imanol in=system/preloadercpc.asm-orig out=system/preloadercpc.asm \
		loader_size=?loader.bin \
		loader_mode=0 > /dev/null
	$T/pasmo system/preloadercpc.asm preloader.bin > /dev/null

	rm -f $game.cdt
	$T/cpc2cdt -r $game -m cpc -l 1024 -x 1024 -p 2000 preloader.bin $game.cdt > /dev/null
	$T/cpc2cdt -r LOADER -m raw1full -rl 740 -p 2000 loader.bin $game.cdt > /dev/null
	$T/cpc2cdt -r SCR -m raw1full -rl 740 -p 2000 loading.c.bin $game.cdt > /dev/null
	$T/cpc2cdt -r MAIN -m raw1full -rl 740 -p 2000 $game.c.bin $game.cdt > /dev/null
	echo "Output: $game.cdt"
fi

if [ "$1" != "noclean" ] && [ "$2" != "noclean" ]; then
	rm -f ../gfx/$gfx/*.scr
	rm -f *.bin
fi
