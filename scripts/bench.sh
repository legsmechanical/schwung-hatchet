#!/usr/bin/env bash
# Cross-compile tests/bench.cpp, copy it to the Move's /tmp and run it there.
# Touches nothing in the Schwung trees and needs no host restart.
set -e
cd "$(dirname "$0")/.."
MOVE_HOST="${MOVE_HOST:-ableton@move.local}"
mkdir -p build
docker run --rm -v "$PWD:/build" -u "$(id -u):$(id -g)" -w /build hatchet-builder \
    aarch64-linux-gnu-g++ -g -O3 -mcpu=cortex-a72 -ffast-math -std=c++14 -Wno-comment -Isrc/dsp tests/bench.cpp -o build/hatchet_bench -lm
scp -q build/hatchet_bench "$MOVE_HOST:/tmp/hatchet_bench"
ssh "$MOVE_HOST" 'chmod +x /tmp/hatchet_bench; /tmp/hatchet_bench 6; /tmp/hatchet_bench 3; /tmp/hatchet_bench 3 100; /tmp/hatchet_bench 1; /tmp/hatchet_bench 0; rm -f /tmp/hatchet_bench' </dev/null
