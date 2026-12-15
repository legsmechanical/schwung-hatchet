#!/usr/bin/env bash
set -e
cd "$(dirname "$0")/.."
mkdir -p build
"${CXX:-c++}" -std=c++17 -O2 -D_GNU_SOURCE -rdynamic -Isrc/dsp tests/player_test.cpp -o build/player_test -lm -ldl
exec ./build/player_test
