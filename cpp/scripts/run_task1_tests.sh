#!/usr/bin/env bash
# Builds the Task 1c test driver and regenerates one text dump per use case
# in test-output/task1/. Exits non-zero if any check failed.
set -euo pipefail

root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
build="$root/build"
out="$root/test-output/task1"

cmake -S "$root" -B "$build" >/dev/null
cmake --build "$build" --target textsearch_driver -j >/dev/null

mkdir -p "$out"
rm -f "$out"/*.txt

status=0
while read -r id slug; do
    file="$out/$(echo "$id" | tr '[:upper:]' '[:lower:]')-$slug.txt"
    if "$build/textsearch_driver" "$id" >"$file" 2>&1; then
        result="ok"
    else
        result="FAILED"
        status=1
    fi
    printf '%-5s %-12s %-6s %s\n' "$id" "$slug" "$result" "${file#"$root"/}"
done < <("$build/textsearch_driver" --list)

exit "$status"
