#!/bin/sh
# MTE MK1 v3.2 - Camp Escape - Linux build. comp.bat does the same.
#
# Needs: the MK1 z88dk for Linux in PATH and the native tools in $MK1_TOOLS
# (rle53map_sp, ene2h, ts2bin, sprcnv, png2scr, zx0, msc4, printsize and the
# Churrera's mktap). env/update-msc4.sh builds msc4 from its repository.
#
# Before building: open ../apor/greatesc.apor in Aportador and press Exportar
# (CTRL+E). That writes ../map/mapa.map, ../enems/enems.ene and ../map/behs.txt.
# If you changed tile behaviours, copy behs.txt into comportamiento_tiles in
# config.h.
#
#   ./comp.sh              convert everything, compile, make the .tap
#   ./comp.sh justcompile  only recompile the script and the C code

set -e
cd "$(dirname "$0")"

game=greatesc
om=speccy
T=${MK1_TOOLS:-../utils}

echo "Making $game"

if [ "$1" != "justcompile" ]; then
	$T/rle53map_sp in=../map/mapa.map out=mapa.bin size=6,5 scrsize=15,10 mk1h=mapa.h > /dev/null
	$T/ene2h ../enems/enems.ene enems.h 2bytes > /dev/null

	$T/ts2bin ../gfx/$om/font.png ../gfx/$om/work.png tileset.bin 7 > /dev/null
	$T/sprcnv ../gfx/$om/sprites.png speccy/sprites.h > /dev/null
	$T/png2scr ../gfx/$om/title.png ../gfx/$om/title.scr > /dev/null
	$T/png2scr ../gfx/$om/marco.png ../gfx/$om/marco.scr > /dev/null
	$T/png2scr ../gfx/$om/ending.png ../gfx/$om/ending.scr > /dev/null
	$T/png2scr ../gfx/$om/loading.png loading.bin > /dev/null
	$T/zx0 -f ../gfx/$om/title.scr titlec.bin > /dev/null
	$T/zx0 -f ../gfx/$om/marco.scr marcoc.bin > /dev/null
	$T/zx0 -f ../gfx/$om/ending.scr endingc.bin > /dev/null
fi

echo "Making script"
cd ../script
$T/msc4 in=script.spt v=3 target=zx interpreter=msc4i.asm text=text.bin debug > ../dev/msc.txt || { cd ../dev; echo "SCRIPT ERROR, see msc.txt"; exit 1; }
cp script.spt.bin text.bin ../dev/
mv msc4i.asm ../dev/
cd ../dev

rm -f zcc_opt.def
zcc +zx -m -vn -unsigned -zorg=24200 -lsplib2 -o $game.bin msc4i.asm churromain.c -DSPECCY

$T/printsize $game.bin
$T/mktap -o $game.tap -n $game -c $game.bin -a 24200 -s loading.bin > /dev/null
mkdir -p ../show
cp $game.tap ../show/

echo "Output: ../show/$game.tap"

if [ "$1" != "noclean" ] && [ "$2" != "noclean" ]; then
	rm -f ../gfx/$om/*.scr
	rm -f *.bin
fi
