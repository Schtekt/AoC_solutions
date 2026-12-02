#!/usr/bin/env bash
# Build (incrementally) and run. All arguments are passed to the aoc binary.
#
#   scripts/run.sh                 latest day, real input, debug build
#   scripts/run.sh 3 -e            day 3 of latest year, example.txt
#   AOC_PRESET=release scripts/run.sh 2024 15
set -euo pipefail

root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
preset="${AOC_PRESET:-debug}"

cd "$root"
if [[ ! -f "Build/$preset/build.ninja" ]]; then
    cmake --preset "$preset" > /dev/null
fi
cmake --build --preset "$preset"
exec "Build/$preset/aoc" "$@"
