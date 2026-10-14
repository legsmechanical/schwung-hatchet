#!/usr/bin/env bash
# Time the amp on the Move itself (one 128-frame block, every voice).
set -e
cd "$(dirname "$0")/.."
MOVE_HOST="${MOVE_HOST:-ableton@move.local}"
mkdir -p build
docker run --rm -v "$PWD:/build" -u "$(id -u):$(id -g)" -w /build hatchet-amp-builder \
    aarch64-linux-gnu-g++ -g -O3 -mcpu=cortex-a72 -ffast-math -std=c++14 -Wno-comment -Isrc/dsp tests/bench.cpp -o build/amp_bench -lm
scp -q build/amp_bench "$MOVE_HOST:/tmp/amp_bench"
ssh "$MOVE_HOST" 'chmod +x /tmp/amp_bench; for v in 0 1 2 3 4; do /tmp/amp_bench $v; done; rm -f /tmp/amp_bench' </dev/null
