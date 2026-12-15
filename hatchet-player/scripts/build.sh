#!/usr/bin/env bash
# Build Hatchet PLAYER for Move (aarch64) in Docker.
set -e
SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
REPO_ROOT="$(dirname "$SCRIPT_DIR")"
IMAGE_NAME="hatchet-player-builder"     # this module's own tag; move-anything-builder is shared
ID="hatchet-player"

if [ -z "$CROSS_PREFIX" ] && [ ! -f "/.dockerenv" ]; then
    echo "=== Hatchet PLAYER Build (via Docker) ==="
    docker image inspect "$IMAGE_NAME" &>/dev/null || docker build -t "$IMAGE_NAME" -f "$SCRIPT_DIR/Dockerfile" "$REPO_ROOT"
    # module.json's typed ui_hierarchy is generated from the plugin's own
    # parameter table, by compiling it natively and asking it.
    mkdir -p "$REPO_ROOT/build"
    "${CXX:-c++}" -std=c++14 -O1 -D_GNU_SOURCE -I"$REPO_ROOT/src/dsp" "$REPO_ROOT/tools/dump_params.cpp" -o "$REPO_ROOT/build/dump_params" -lm
    "$REPO_ROOT/build/dump_params" > "$REPO_ROOT/build/params.json"
    node "$REPO_ROOT/tools/gen_module_json.mjs"
    docker run --rm -v "$REPO_ROOT:/build" -u "$(id -u):$(id -g)" -w /build "$IMAGE_NAME" ./scripts/build.sh
    echo "=== Done ==="
    exit 0
fi

CROSS_PREFIX="${CROSS_PREFIX:-aarch64-linux-gnu-}"
cd "$REPO_ROOT"
rm -rf "dist/$ID"; mkdir -p build "dist/$ID"
${CROSS_PREFIX}g++ -g -O2 -mcpu=cortex-a72 -shared -fPIC -std=c++14 -D_GNU_SOURCE src/dsp/player.cpp -o build/dsp.so -Isrc/dsp -lm -ldl
cat src/module.json > "dist/$ID/module.json"
cat src/help.json > "dist/$ID/help.json"
cat src/canvas.js > "dist/$ID/canvas.js"   # the Pattern + Groove widget
cat build/dsp.so > "dist/$ID/dsp.so"; chmod +x "dist/$ID/dsp.so"
(cd dist && tar -czf "$ID-module.tar.gz" "$ID/")
ls -la "dist/$ID"
