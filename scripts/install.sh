#!/usr/bin/env bash
# Copy to the Move's stock MIDI FX folder (dAVEBOx's is a link to it). Restarts nothing.
set -e
cd "$(dirname "$0")/.."
ID="hatchet-player"; MOVE_HOST="${MOVE_HOST:-ableton@move.local}"
DEST="/data/UserData/schwung/modules/midi_fx/$ID"
[ -d "dist/$ID" ] || { echo "Run ./scripts/build.sh first."; exit 1; }
ssh "$MOVE_HOST" "mkdir -p $DEST"
for f in "dist/$ID/"*; do fn="$(basename "$f")"; scp -q "$f" "$MOVE_HOST:$DEST/$fn.new"; ssh "$MOVE_HOST" "mv -f '$DEST/$fn.new' '$DEST/$fn' && chmod a+rw '$DEST/$fn'"; done
echo "=== Installed to $DEST ==="
