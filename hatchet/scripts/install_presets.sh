#!/usr/bin/env bash
# Install the Hatchet full-rig patches (presets/patches/hatchet_*.json, from
# presets/gen_presets.py) to the Move's patch folder; dAVEBOx's is a symlink to
# it. Replaces old library patches (hatchet_*), touches nothing else. No restart.
# PLAYER's presets are BUILT INTO the module (gen_presets.py writes its
# presets.h): rebuild and install schwung-hatchet-player for those.
set -e
cd "$(dirname "$0")/.."
MOVE_HOST="${MOVE_HOST:-ableton@move.local}"
CDIR=/data/UserData/schwung/patches
ssh "$MOVE_HOST" "mkdir -p '$CDIR' && cd '$CDIR' && rm -f hatchet_*.json"
scp -q presets/patches/hatchet_*.json "$MOVE_HOST:$CDIR/"
ssh "$MOVE_HOST" "chmod a+rw '$CDIR'/hatchet_*.json; echo \$(ls '$CDIR'/hatchet_*.json | wc -l) full-rig patches"
