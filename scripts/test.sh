#!/usr/bin/env bash
# Native test of the wrapper, no device needed.
set -e
cd "$(dirname "$0")/.."
mkdir -p build
"${CXX:-c++}" -std=c++14 -O2 -Wno-comment -Isrc/dsp tests/hatchet_test.cpp -o build/hatchet_test -lm
exec ./build/hatchet_test
