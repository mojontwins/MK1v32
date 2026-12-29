#!/bin/sh
# Builds, for Linux, the MK1 tools whose sources gained options for the exp
# games, as build_tools.bat (FreeBASIC: fbc in PATH; if it needs libtinfo.so.5
# etc, LD_LIBRARY_PATH to them). Output in ${MK1_TOOLS:-.}. A tool whose .bas
# isn't here is skipped.
set -e
cd "$(dirname "$0")"
out=${MK1_TOOLS:-.}
[ ! -f ene2h.bas ] || fbc ene2h.bas cmdlineparser.bas mtparser.bas -x $out/ene2h
[ ! -f mapcnv.bas ] || fbc mapcnv.bas -x $out/mapcnv
[ ! -f rle44map_sp.bas ] || fbc rle44map_sp.bas cmdlineparser.bas mtparser.bas -x $out/rle44map_sp
[ ! -f rle53map_sp.bas ] || fbc rle53map_sp.bas cmdlineparser.bas mtparser.bas -x $out/rle53map_sp
[ ! -f rle62map_sp.bas ] || fbc rle62map_sp.bas cmdlineparser.bas mtparser.bas -x $out/rle62map_sp
[ ! -f sprcnv2.bas ] || fbc sprcnv2.bas -x $out/sprcnv2
[ ! -f ts2bin.bas ] || fbc ts2bin.bas -x $out/ts2bin
[ ! -f cpcdsk.bas ] || fbc cpcdsk.bas cmdlineparser.bas mtparser.bas -x $out/cpcdsk
[ ! -f cpctape.bas ] || fbc cpctape.bas cmdlineparser.bas mtparser.bas -x $out/cpctape
echo "Done: ene2h mapcnv rle44map_sp rle53map_sp rle62map_sp sprcnv2 ts2bin cpcdsk cpctape in $out"
