#!/bin/sh
# The CPC build: comp.sh cpc (comp_cpc.bat does the same with comp.bat)
#   ./comp_cpc.sh [justcompile]
exec sh "$(dirname "$0")/comp.sh" cpc "$@"
