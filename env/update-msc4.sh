#!/bin/bash
# Get msc4, the script compiler, from its repository:
#	https://github.com/mojontwins/msc4
# That is the only source of msc4 (every engine shares it): there is no copy of
# the source here, only the msc4.exe in each utils/. To change msc4, change it
# there, and then run this.
#
#	env/update-msc4.sh OUT_DIR [COMMIT]
#
# Builds msc4 for Linux and leaves it in OUT_DIR (the folder in $MK1_TOOLS).
# COMMIT: that version instead of the latest one.
# The msc4.exe of the games are built on Windows: update-msc4.bat.
#
# Needs git and FreeBASIC (fbc in the PATH, or in $FBC).

set -e
URL=https://github.com/mojontwins/msc4
[ -n "$1" ] || { sed -n '2,15s/^# \{0,1\}//p' "$0"; exit 1; }
mkdir -p "$1"
OUT="$(cd "$1" && pwd)"
T="$(mktemp -d)"
trap 'rm -rf "$T"' EXIT

git clone -q "$URL" "$T/msc4"
cd "$T/msc4"
[ -z "$2" ] || git checkout -q "$2"
${FBC:-fbc} -x "$T/msc4.new" msc4.bas mtparser.bas cmdlineparser.bas mt5bitEsc.bas
mv "$T/msc4.new" "$OUT/msc4"
echo "$(strings "$OUT/msc4" 2>/dev/null | grep -m1 '^msc v') $(git rev-parse --short HEAD) -> $OUT/msc4"
