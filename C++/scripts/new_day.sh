#!/usr/bin/env bash
# Scaffold a new day from templates/ and try to fetch its input.
#
# Usage: scripts/new_day.sh [year] [day]   (defaults to today's puzzle, US Eastern time)
#
# Creates:
#   src/<year>/Day<day>/Day<day>.{h,cpp}     (registered automatically via AOC_REGISTER)
#   Resources/<year>/day_<day>/example.txt   (empty; paste the example from the puzzle text)
#   Resources/<year>/day_<day>/input.txt     (if a session cookie is configured)
set -euo pipefail

root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
year="${1:-$(TZ=America/New_York date +%Y)}"
day="${2:-$(TZ=America/New_York date +%-d)}"
day="$((10#$day))"

src="$root/src/$year/Day$day"
if [[ -e "$src/Day$day.cpp" ]]; then
    echo "$src/Day$day.cpp already exists, not overwriting." >&2
else
    mkdir -p "$src"
    for ext in h cpp; do
        sed -e "s/{{YEAR}}/$year/g" -e "s/{{DAY}}/$day/g" \
            "$root/templates/Day.$ext" > "$src/Day$day.$ext"
    done
    echo "Created $src/Day$day.{h,cpp}"
    # Reconfigure so the new file shows up in compile_commands.json (IntelliSense) right away.
    if [[ -d "$root/Build/debug" ]] && command -v cmake > /dev/null; then
        (cd "$root" && cmake --preset debug > /dev/null) || true
    fi
fi

res="$root/Resources/$year/day_$day"
mkdir -p "$res"
touch "$res/example.txt"
echo "Example input goes in $res/example.txt"

"$root/scripts/fetch_input.sh" "$year" "$day" || echo "(Input not fetched; run scripts/fetch_input.sh $year $day later.)"
