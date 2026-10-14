#!/usr/bin/env bash
# Regenerate src/dsp/generated/ from the Faust source. Workstation only
# (brew install faust); the build container has just a cross compiler.
set -e
SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
cd "$(dirname "$SCRIPT_DIR")/src/dsp"
command -v faust >/dev/null 2>&1 || { echo "error: faust not found (brew install faust)"; exit 1; }
echo "Faust: $(faust --version | head -1)"
faust --check-table 0 --timeout 0 --process-name process -lang cpp \
    --import-dir faust -cn DSP_Guitar -dlt 65536 \
    -o generated/dsp_guitar.hpp faust/guitar.dsp
echo "Done."
