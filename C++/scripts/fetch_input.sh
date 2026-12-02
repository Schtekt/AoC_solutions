#!/usr/bin/env bash
# Download your puzzle input to Resources/<year>/day_<day>/input.txt.
#
# Usage: scripts/fetch_input.sh [year] [day]   (defaults to today's puzzle, US Eastern time)
#
# Needs your adventofcode.com session cookie, either in $AOC_SESSION or in
# Resources/session.txt (Resources/ is gitignored). Get it from your browser's
# dev tools: Application/Storage -> Cookies -> "session".
# Inputs are cached: an existing input.txt is never re-downloaded.
set -euo pipefail

root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
year="${1:-$(TZ=America/New_York date +%Y)}"
day="${2:-$(TZ=America/New_York date +%-d)}"
day="$((10#$day))" # strip leading zeros

dir="$root/Resources/$year/day_$day"
out="$dir/input.txt"

if [[ -s "$out" ]]; then
    echo "Input already present: $out"
    exit 0
fi

session="${AOC_SESSION:-}"
if [[ -z "$session" && -f "$root/Resources/session.txt" ]]; then
    session="$(tr -d '[:space:]' < "$root/Resources/session.txt")"
fi
if [[ -z "$session" ]]; then
    echo "No session cookie. Set AOC_SESSION or put it in Resources/session.txt" >&2
    exit 1
fi

# AoC asks automated tools to identify themselves; set AOC_USER_AGENT to include your contact info.
user_agent="${AOC_USER_AGENT:-github.com/Schtekt/AoC_solutions C++ input fetcher (curl)}"

mkdir -p "$dir"
tmp="$(mktemp)"
trap 'rm -f "$tmp"' EXIT

status="$(curl -sS -o "$tmp" -w '%{http_code}' \
    -A "$user_agent" \
    --cookie "session=$session" \
    "https://adventofcode.com/$year/day/$day/input")"

if [[ "$status" != "200" ]]; then
    echo "Failed to fetch $year day $day (HTTP $status):" >&2
    head -c 300 "$tmp" >&2; echo >&2
    [[ "$status" == "404" ]] && echo "(Puzzle not unlocked yet? They unlock at midnight US Eastern.)" >&2
    [[ "$status" == "400" || "$status" == "500" ]] && echo "(Session cookie expired or invalid?)" >&2
    exit 1
fi

mv "$tmp" "$out"
trap - EXIT
echo "Saved $out ($(wc -l < "$out") lines)"
