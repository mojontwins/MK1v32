#!/bin/sh
# MTE MK1 v3.2 - Camp Escape - Linux build (Python ports of the tools in
# ../utils/py + z88dk 1.10 built for Linux).
#
#   ./comp.sh              export the .apor, convert everything, compile, make the .tap
#   ./comp.sh justcompile  only recompile the script and the C code
#
# Set Z88DK to the z88dk10 directory (with linbin/, lib/, include/).

set -e
cd "$(dirname "$0")"

game=greatesc
PY="python3 -I"
U=../utils/py
# msc4 for Linux: env/update-msc4.sh builds it from its repository
MSC4=${MK1_TOOLS:-$PWD/../utils}/msc4
[ -x "$MSC4" ] || { echo "There is no $MSC4: run env/update-msc4.sh DIR, and set MK1_TOOLS to DIR"; exit 1; }
Z88DK=${Z88DK:-$HOME/z88dk10-orig}
export PATH="$Z88DK/linbin:$Z88DK/bin:$PATH"
export ZCCCFG="$Z88DK/lib/config/"
export Z80_OZFILES="$Z88DK/lib/"

echo "Making $game"

if [ "$1" != "justcompile" ]; then
	# Map, enemies and tile behaviours come from the Aportador project.
	if [ -f ../apor/$game.apor ]; then
		$PY $U/apor2mk1.py ../apor/$game.apor
		# Copy the behaviours exported by Aportador into config.h
		$PY - <<'EOF'
import re
behs = open('../map/behs.txt').read().strip().split(',')[:48]
behs = [b.strip() for b in behs]
rows = [', '.join(behs[i:i + 16]) for i in range(0, 48, 16)]
new = 'unsigned char comportamiento_tiles [] = {\n\t' + ',\n\t'.join(rows) + '\n};'
s = open('config.h').read()
s2 = re.sub(r'unsigned char comportamiento_tiles \[\] = \{.*?\};', new, s, flags=re.S)
if s2 != s:
	open('config.h', 'w').write(s2)
	print('config.h: comportamiento_tiles updated from behs.txt')
EOF
	fi

	$PY $U/mk1data.py rle53map in=../map/mapa.map out=mapa.bin size=6,5 scrsize=15,10 mk1h=mapa.h
	$PY $U/mk1data.py ene2h ../enems/enems.ene enems.h 2bytes

	$PY $U/zxgfx.py ts2bin ../gfx/speccy/font.png ../gfx/speccy/work.png tileset.bin 7
	$PY $U/zxgfx.py sprcnv ../gfx/speccy/sprites.png speccy/sprites.h
	$PY $U/zxgfx.py png2scr ../gfx/speccy/title.png ../gfx/speccy/title.scr
	$PY $U/zxgfx.py png2scr ../gfx/speccy/marco.png ../gfx/speccy/marco.scr
	$PY $U/zxgfx.py png2scr ../gfx/speccy/ending.png ../gfx/speccy/ending.scr
	$PY $U/zxgfx.py png2scr ../gfx/speccy/loading.png loading.bin
	$PY $U/zx0.py ../gfx/speccy/title.scr titlec.bin
	$PY $U/zx0.py ../gfx/speccy/marco.scr marcoc.bin
	$PY $U/zx0.py ../gfx/speccy/ending.scr endingc.bin
fi

echo "Making script"
cd ../script
"$MSC4" in=script.spt v=3 target=zx interpreter=msc4i.asm text=text.bin debug > ../dev/msc.txt || { tail -20 ../dev/msc.txt; exit 1; }
cp script.spt.bin text.bin ../dev/
mv msc4i.asm ../dev/
cd ../dev

rm -f zcc_opt.def
zcc +zx -m -vn -unsigned -zorg=24200 -lsplib2 -o $game.bin msc4i.asm churromain.c -DSPECCY
$PY $U/mk1data.py printsize $game.bin
$PY $U/mk1data.py mktap $game.tap $game system/loader.bas loading.bin:32768 $game.bin:24200
mkdir -p ../show
cp $game.tap ../show/
echo "Output: ../show/$game.tap"
