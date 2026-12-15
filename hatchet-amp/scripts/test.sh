#!/usr/bin/env bash
# Native test of the module, no device needed. Built with the same
# -ffast-math as the device build, so the tests exercise what ships.
set -e
cd "$(dirname "$0")/.."
mkdir -p build
"${CXX:-c++}" -std=c++14 -O2 -ffast-math -Wno-comment -Isrc/dsp -Isrc/dsp/gx tests/amp_test.cpp -o build/amp_test -lm
exec ./build/amp_test "$@"
