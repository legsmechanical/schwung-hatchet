#!/usr/bin/env bash
# Copy the HATCHET preset library (presets/patches/hatchet_*.json, from
# presets/gen_presets.py) to the Move's patch folder. dAVEBOx's patches folder
# is a symlink to the same one. Touches only hatchet_* files: a library file
# that is no longer generated is removed, nothing else is. No restart.
set -e
cd "$(dirname "$0")/.."
MOVE_HOST="${MOVE_HOST:-ableton@move.local}"
DEST=/data/UserData/schwung/patches
ls presets/patches/hatchet_*.json >/dev/null
ssh "$MOVE_HOST" "mkdir -p $DEST && cd $DEST && for f in hatchet_*.json; do [ -f \"\$f\" ] && mv \"\$f\" \"\$f.old\"; done; true"
scp -q presets/patches/hatchet_*.json "$MOVE_HOST:$DEST/"
ssh "$MOVE_HOST" "cd $DEST && rm -f hatchet_*.json.old && chmod a+rw hatchet_*.json && ls hatchet_*.json | wc -l"
echo "=== presets installed to $DEST ==="
