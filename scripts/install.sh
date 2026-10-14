#!/usr/bin/env bash
# Copy the built module to the Move's STOCK Schwung tree. Does not restart anything.
set -e
SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
REPO_ROOT="$(dirname "$SCRIPT_DIR")"
ID="hatchet"
MOVE_HOST="${MOVE_HOST:-ableton@move.local}"
DEST="/data/UserData/schwung/modules/sound_generators/$ID"
cd "$REPO_ROOT"
[ -d "dist/$ID" ] || { echo "Error: dist/$ID not found. Run ./scripts/build.sh first."; exit 1; }
ssh "$MOVE_HOST" "mkdir -p $DEST"
for f in "dist/$ID/"*; do
    fn="$(basename "$f")"
    scp -q "$f" "$MOVE_HOST:$DEST/$fn.new"
    ssh "$MOVE_HOST" "mv -f '$DEST/$fn.new' '$DEST/$fn' && chmod a+rw '$DEST/$fn'"
done
echo "=== Installed to $DEST ==="
