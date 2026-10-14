#!/usr/bin/env bash
# Build the HATCHET module for Move (aarch64) in Docker.
set -e
SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
REPO_ROOT="$(dirname "$SCRIPT_DIR")"
IMAGE_NAME="hatchet-builder"      # this module's own tag; move-anything-builder is shared
ID="hatchet"

if [ -z "$CROSS_PREFIX" ] && [ ! -f "/.dockerenv" ]; then
    echo "=== HATCHET Module Build (via Docker) ==="
    if ! docker image inspect "$IMAGE_NAME" &>/dev/null; then
        echo "Building Docker image (first time only)..."
        docker build -t "$IMAGE_NAME" -f "$SCRIPT_DIR/Dockerfile" "$REPO_ROOT"
    fi
    if command -v node >/dev/null 2>&1; then
        node "$REPO_ROOT/tools/gen_module_json.mjs" || exit 1
    else
        echo "WARNING: node not found - module.json NOT regenerated"
    fi
    docker run --rm -v "$REPO_ROOT:/build" -u "$(id -u):$(id -g)" -w /build "$IMAGE_NAME" ./scripts/build.sh
    echo "=== Done ==="
    exit 0
fi

CROSS_PREFIX="${CROSS_PREFIX:-aarch64-linux-gnu-}"
cd "$REPO_ROOT"
rm -rf "dist/$ID"
mkdir -p build "dist/$ID"
# -ffast-math: measured 411 -> 297 us per block on the Move. scripts/test.sh
# builds with it too, so the tests exercise what ships.
${CROSS_PREFIX}g++ -g -O3 -mcpu=cortex-a72 -ffast-math -shared -fPIC -std=c++14 -Wno-comment \
    src/dsp/hatchet_plugin.cpp -o build/dsp.so -Isrc/dsp -lm
cat src/module.json > "dist/$ID/module.json"
cat src/ui.js > "dist/$ID/ui.js"
cat build/dsp.so > "dist/$ID/dsp.so"
chmod +x "dist/$ID/dsp.so"
(cd dist && tar -czf "$ID-module.tar.gz" "$ID/")
ls -la "dist/$ID"
