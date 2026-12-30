#!/bin/sh
# MTE MK1 v3.2 - Ramiro el Vampiro en "No tiene un respiro" - Linux build. comp.bat does the same.
#
#   ./comp.sh [zx|cpc]              convert everything, compile, make the .tap (ZX)
#                                   or the .sna and the .cdt (CPC, mode 1, placeholder gfx)
#   ./comp.sh [zx|cpc] justcompile  only recompile the script and the C code
#
# zx is the default. comp_cpc.sh is comp.sh cpc.
#
# Needs: the MK1 z88dk for Linux in PATH and the native tools in $MK1_TOOLS
# (rle53map_sp, ene2h, ts2bin, sprcnv, png2scr, mkts_om, zx0, zx7, msc4, pasmo,
# imanol, printsize, cpctbin2sna, cpc2cdt and the Churrera's mktap).
# env/update-msc4.sh builds msc4 from its repository.
#
# Map, enemies and behaviours: export apor/ramiro1.apor from Aportador first
# (and copy behs.txt into comportamiento_tiles in config.h).

set -e
cd "$(dirname "$0")"

game=ramiro1
om=zx
case "$1" in zx|cpc) om=$1; shift ;; esac
mode=1
T=${MK1_TOOLS:-../utils}

echo "Making $game ($om)"

if [ "$1" != "justcompile" ]; then
	$T/rle53map_sp in=../map/mapa.MAP out=mapa.bin size=15,2 scrsize=15,10 mk1h=mapa.h > /dev/null
	$T/ene2h ../enems/enems.ene enems.h 2bytes > /dev/null

	if [ $om = zx ]; then
		$T/ts2bin ../gfx/speccy/font.png ../gfx/speccy/work.png tileset.bin 7 > /dev/null
		$T/sprcnv ../gfx/speccy/sprites.png speccy/sprites.h > /dev/null
		$T/png2scr ../gfx/speccy/title.png ../gfx/speccy/title.scr > /dev/null
		$T/png2scr ../gfx/speccy/ending.png ../gfx/speccy/ending.scr > /dev/null
		$T/png2scr ../gfx/speccy/loading.png loading.bin > /dev/null
		$T/zx0 -f ../gfx/speccy/title.scr titlec.bin > /dev/null
		$T/zx0 -f ../gfx/speccy/ending.scr endingc.bin > /dev/null
	else
		P="platform=cpc cpcmode=$mode pal=../gfx/cpc/pal.png"
		$T/mkts_om $P mode=chars greyordered in=../gfx/cpc/font.png out=font.bin silent > /dev/null
		$T/mkts_om $P mode=strait2x2 greyordered in=../gfx/cpc/work.png out=work.bin silent > /dev/null
		$T/mkts_om $P mode=sprites in=../gfx/cpc/sprites.png out=sprites.bin mappings=cpc/spriteset_mappings.h max=16 pixelperfectm1lut silent > /dev/null
		$T/mkts_om platform=cpc mode=palsasassembly in=../gfx/cpc/pal.png prefix=my_inks out=cpc/pal.h silent > /dev/null
		$T/mkts_om $P mode=superbuffer in=../gfx/cpc/ending.png out=ending.bin silent > /dev/null
		$T/mkts_om $P mode=superbuffer in=../gfx/cpc/title.png out=title.bin silent > /dev/null
		$T/zx0 -f title.bin titlec.bin > /dev/null
		$T/zx0 -f ending.bin endingc.bin > /dev/null
	fi
fi

echo "Making script"
cd ../script
$T/msc4 in=$game.spt v=3 target=$om interpreter=msc4i.asm text=text.bin debug > ../dev/msc.txt
cp $game.spt.bin ../dev/script.spt.bin
cp text.bin ../dev/
mv msc4i.asm ../dev/
cd ../dev

if [ $om = zx ]; then
	zcc +zx -m -vn -unsigned -zorg=24200 -lsplib2 -o $game.bin msc4i.asm churromain.c -DSPECCY
	$T/printsize $game.bin
	$T/mktap -o $game.tap -n $game -c $game.bin -a 24200 -s loading.bin > /dev/null
	echo "Output: $game.tap"
	exit 0
fi

$T/pasmo system/cpc_TrPixLutM$mode.asm trpixlut.bin
$T/zx0 -f trpixlut.bin trpixlutc.bin > /dev/null 2>&1

zcc +cpc -m -vn -unsigned -zorg=1024 -lcpcrslib_mt -o $game.bin system/tilemap_conf.asm msc4i.asm churromain.c -DCPC -DMODE_$mode
$T/printsize $game.bin

rm -f $game.sna
$T/cpctbin2sna $game.bin 0x400 -pc 0x400 -o $game.sna
echo "Output: $game.sna"

$T/mkts_om platform=cpc cpcmode=0 pal=../gfx/cpc/pal_loading.png mode=scr in=../gfx/cpc/loading.png out=loading.bin silent > /dev/null
rm -f loading.c.bin $game.c.bin
$T/zx7 loading.bin loading.c.bin > /dev/null
$T/zx7 $game.bin $game.c.bin > /dev/null
$T/imanol in=system/loadercpc.asm-orig out=system/loadercpc.asm scrc_size=?loading.c.bin mainbin_size=?$game.c.bin loading_palette=!../gfx/cpc/pal_loading.png loader_mode=0 > /dev/null
$T/pasmo system/loadercpc.asm loader.bin > /dev/null
$T/imanol in=system/preloadercpc.asm-orig out=system/preloadercpc.asm loader_size=?loader.bin loader_mode=0 > /dev/null
$T/pasmo system/preloadercpc.asm preloader.bin > /dev/null
rm -f $game.cdt
$T/cpc2cdt -r $game -m cpc -l 1024 -x 1024 -p 2000 preloader.bin $game.cdt > /dev/null
$T/cpc2cdt -r LOADER -m raw1full -rl 740 -p 2000 loader.bin $game.cdt > /dev/null
$T/cpc2cdt -r SCR -m raw1full -rl 740 -p 2000 loading.c.bin $game.cdt > /dev/null
$T/cpc2cdt -r MAIN -m raw1full -rl 740 -p 2000 $game.c.bin $game.cdt > /dev/null
echo "Output: $game.cdt"
