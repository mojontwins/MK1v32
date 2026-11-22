#!/bin/sh
# Uwol, Quest for Money - Amstrad CPC 464 build (Linux). comp_cpc.bat does the same.
# MK1 v3.2's standard CPC engine (cpcrslib, superbuffer), mode 0, 16 colours.
# The graphics are placeholders made from the ZX ones (tools/uwol_conv.py); pens 1
# and 2 are each room's background colours. The songs are MK1's demo ones.
#
# Needs: the MK1 z88dk for Linux in PATH and the MK1 tools built for Linux in
# $MK1_TOOLS (ene2h, mkts_om, cpctape, cpcdsk). zx0, the snapshot and the LUT
# are the Python versions in ../tools.
#
#   ./comp_cpc.sh               convert resources + compile + snapshot, tape, disk
#   ./comp_cpc.sh justcompile

set -e
game=uwol_cpc
T=${MK1_TOOLS:-../utils}
PY=${PYTHON:-python3}
G=../gfx/cpc
OM="platform=cpc cpcmode=0 pal=$G/pal.png"

cd "$(dirname "$0")"

if [ "$1" != "justcompile" ]; then
	echo "Converting resources"
	$T/ene2h ../enems/enems.ene enems.h 2bytes > /dev/null
	$T/mkts_om $OM mode=chars greyordered in=$G/font.png out=font.bin silent > /dev/null
	# Loading screen (its palette: system/loadpal.inc, from ../tools/uwol_loadpal.py)
	$T/mkts_om platform=cpc cpcmode=0 pal=$G/pal_loading.png mode=scr in=$G/loading.png out=loading.scr silent > /dev/null
	$T/mkts_om $OM mode=strait2x2 greyordered in=$G/work.png out=work.bin silent > /dev/null
	$T/mkts_om $OM mode=sprites in=$G/sprites.png out=sprites.bin mappings=cpc/spriteset_mappings.h max=25 pixelperfectm0 silent > /dev/null
	$T/mkts_om $OM mode=sprites in=$G/sprites_extra.png out=sprites_extra.bin max=2 silent > /dev/null
	$T/mkts_om platform=cpc mode=palsasassembly in=$G/pal.png prefix=my_inks out=cpc/pal.h silent > /dev/null
	for s in title marco ending ending2; do
		$T/mkts_om $OM mode=superbuffer in=$G/$s.png out=$s.bin silent > /dev/null
		$PY ../tools/zx0.py $s.bin ${s}c_cpc.bin > /dev/null
	done
	# The logo: the game palette with olive in pen 2 (custom.h sets it)
	$T/mkts_om platform=cpc cpcmode=0 pal=$G/pal_logo.png mode=superbuffer in=$G/logo.png out=logo.bin silent > /dev/null
	$PY ../tools/zx0.py logo.bin logoc_cpc.bin > /dev/null
	$PY ../tools/defb2bin.py system/cpc_TrPixLutM0.asm trpixlut.bin
	for m in ../ogt/uwol_*.mus; do
		$PY ../tools/zx0.py $m $m.bin > /dev/null
	done
	$PY ../tools/zx0.py trpixlut.bin trpixlutc.bin > /dev/null
fi

echo "Compiling"
zcc +cpc -m -vn -unsigned -zorg=1024 -lcpcrslib_mt -o $game.bin system/tilemap_conf.asm churromain.c -DCPC -DMODE_0
$PY ../tools/mksna.py $game.bin 0x400 -pc 0x400 -o $game.sna > /dev/null
echo "Output: $game.sna ($(wc -c < $game.bin) bytes, 0400-$(printf %04X $((1024 + $(wc -c < $game.bin)))))"

# Tape: system/uwpre.asm (firmware file, RUN"") loads system/uwloader.asm (raw) at
# BA00, which loads the loading screen (zx0, raw), unpacks it to C000, then loads
# the game (zx0, raw) and unpacks it to 0400.
# Disk: RUN"UWOL runs system/uwdisk.asm (UWOL.BIN, at 8000), which loads UWOL.SCR
# (the loading screen) to C000 and UWOLGAME.BIN (the game) to 0400.
$PY ../tools/zx0.py loading.scr.bin loading.zx0 > /dev/null
$PY ../tools/zx0.py $game.bin main.zx0 > /dev/null
SCR=$(wc -c < loading.zx0)
MAIN=$(wc -c < main.zx0)
printf "\tdefc SCR_SIZE = %d\n\tdefc MAIN_SIZE = %d\n\tdefc LOADER_SIZE = 0\n" $SCR $MAIN > system/sizes.inc
(cd system && z80asm -b uwloader.asm)
LDR=$(wc -c < system/uwloader.bin)
printf "\tdefc SCR_SIZE = %d\n\tdefc MAIN_SIZE = %d\n\tdefc LOADER_SIZE = %d\n" $SCR $MAIN $LDR > system/sizes.inc
(cd system && z80asm -b uwpre.asm && z80asm -b uwdisk.asm)
$T/cpctape in=system/uwpre.bin out=$game.cdt mode=fw name=UWOL new > /dev/null
$T/cpctape in=system/uwloader.bin out=$game.cdt mode=raw pause=100 > /dev/null
$T/cpctape in=loading.zx0 out=$game.cdt mode=raw pause=100 > /dev/null
$T/cpctape in=main.zx0 out=$game.cdt mode=raw > /dev/null
$T/cpcdsk out=$game.dsk file1=system/uwdisk.bin,UWOL.BIN,0x8000,0x8000 file2=loading.scr.bin,UWOL.SCR,0xC000,0xC000 file3=$game.bin,UWOLGAME.BIN,0x400,0x400 > /dev/null
rm -f system/*.obj system/*.map system/*.sym system/*.err main.zx0 loading.zx0
echo "Output: $game.cdt (RUN\"\"), $game.dsk (RUN\"UWOL)"
