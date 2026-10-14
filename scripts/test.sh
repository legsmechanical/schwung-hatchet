#!/usr/bin/env bash
set -e
cd "$(dirname "$0")/.."
mkdir -p build
"${CXX:-c++}" -std=c++17 -O2 -Isrc/dsp tests/player_test.cpp -o build/player_test -lm
exec ./build/player_test
