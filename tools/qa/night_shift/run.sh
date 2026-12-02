#!/bin/sh
set -eu
here=$(CDPATH= cd -- "$(dirname "$0")" && pwd)
: "${MGBA_CORE:?Set MGBA_CORE to the absolute path of an mGBA libretro shared library}"
case "$MGBA_CORE" in /*) ;; *) echo "MGBA_CORE must be absolute" >&2; exit 2;; esac
temp=$(mktemp -d)
trap 'rm -rf "$temp"' EXIT
cd "$temp"
cc -O2 "$here/core.c" "$MGBA_CORE" -o core
export DYLD_LIBRARY_PATH="$(dirname "$MGBA_CORE")${DYLD_LIBRARY_PATH:+:$DYLD_LIBRARY_PATH}"
export LD_LIBRARY_PATH="$(dirname "$MGBA_CORE")${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"
python3 "$here/play.py"
python3 "$here/fullbag.py"
python3 "$here/diver.py"
python3 "$here/savecheck.py"
NIGHT_BATTERY=battery.sav python3 "$here/reload.py"
python3 "$here/maps.py"
if [ -n "${LEGACY_BUILD:-}" ]; then
    NIGHT_GAME="$LEGACY_BUILD" python3 "$here/legacy.py"
    NIGHT_BATTERY=legacy.sav python3 "$here/legacy.py"
fi
