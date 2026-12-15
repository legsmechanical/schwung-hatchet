#!/usr/bin/env bash
# Time the amp on the Move itself (one 128-frame block, every voice).
set -e
cd "$(dirname "$0")/.."
MOVE_HOST="${MOVE_HOST:-ableton@move.local}"
mkdir -p build
docker run --rm -v "$PWD:/build" -u "$(id -u):$(id -g)" -w /build hatchet-amp-builder \
    aarch64-linux-gnu-g++ -g -O3 -mcpu=cortex-a72 -ffast-math -std=c++14 -Wno-comment -Isrc/dsp -Isrc/dsp/gx tests/bench.cpp -o build/amp_bench -lm
ssh "$MOVE_HOST" 'mkdir -p /tmp/amp_bench_dir/tests/fixtures'; scp -q tests/fixtures/hatchet_strum.wav "$MOVE_HOST:/tmp/amp_bench_dir/tests/fixtures/"; scp -q build/amp_bench "$MOVE_HOST:/tmp/amp_bench_dir/amp_bench"
ssh "$MOVE_HOST" 'cd /tmp/amp_bench_dir && chmod +x amp_bench && for v in 0 1 2 3 4 5; do ./amp_bench $v; done; cd / && rm -rf /tmp/amp_bench_dir' </dev/null
