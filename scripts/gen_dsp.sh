#!/usr/bin/env bash
# Regenerate src/dsp/generated/ from the Faust source. Workstation only
# (brew install faust); the build container has just a cross compiler.
# -double: Guitarix's tone stacks need it (single precision cancels).
set -e
SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
cd "$(dirname "$SCRIPT_DIR")/src/dsp"
command -v faust >/dev/null 2>&1 || { echo "error: faust not found (brew install faust)"; exit 1; }
echo "Faust: $(faust --version | head -1)"
for v in clean chime crunch lead metal heavy; do
    cls="DSP_Amp_$v"
    faust -double --check-table 0 --timeout 0 --process-name process -lang cpp \
        --import-dir faust -cn "$cls" -o "generated/dsp_amp_$v.hpp" "faust/amp_$v.dsp"
done
echo "Done."
