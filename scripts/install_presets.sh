#!/usr/bin/env bash
# Install the HATCHET preset library (presets/gen_presets.py) on the Move:
#   presets/player/*.json    -> /data/UserData/schwung/presets/hatchet-player/  (PLAYER's own list)
#   presets/patches/*.json   -> /data/UserData/schwung/patches/                  (full rigs)
# dAVEBOx's presets and patches folders are symlinks to these. Only the
# library's own files are written: presets you saved yourself are untouched,
# and old library patches (hatchet_*) are replaced. No restart.
set -e
cd "$(dirname "$0")/.."
MOVE_HOST="${MOVE_HOST:-ableton@move.local}"
PDIR=/data/UserData/schwung/presets/hatchet-player
CDIR=/data/UserData/schwung/patches
ssh "$MOVE_HOST" "mkdir -p '$PDIR' '$CDIR' && cd '$CDIR' && rm -f hatchet_*.json"
scp -q presets/player/*.json "$MOVE_HOST:$PDIR/"
scp -q presets/patches/hatchet_*.json "$MOVE_HOST:$CDIR/"
ssh "$MOVE_HOST" "chmod a+rw '$PDIR'/*.json '$CDIR'/hatchet_*.json; echo \$(ls '$PDIR' | wc -l) PLAYER presets, \$(ls '$CDIR'/hatchet_*.json | wc -l) full-rig patches"
