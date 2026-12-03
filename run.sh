#!/usr/bin/env bash
# Run the most recently built AoC.exe (any config under out/build/).
set -euo pipefail

cd "$(dirname "${BASH_SOURCE[0]}")"

EXE="$(ls -t out/build/*/AoC.exe 2>/dev/null | head -n 1 || true)"

if [ -z "$EXE" ]; then
	echo "error: no AoC.exe found under out/build/; run ./build.sh first" >&2
	exit 1
fi

echo "Running $EXE"
# Run from the executable's directory; puzzle input arrives via stdin, not data/.
cd "$(dirname "$EXE")"
exec ./AoC.exe "$@"
