#!/usr/bin/env bash
# Run the AoC.exe from the most recently built config (see out/build/last-config).
# Override the config with: AOC_CONFIG=Release ./run.sh 2026 8 2
set -euo pipefail

cd "$(dirname "${BASH_SOURCE[0]}")"

CONFIG="${AOC_CONFIG:-$(cat out/build/last-config 2>/dev/null || true)}"

if [ -n "$CONFIG" ] && [ -f "out/build/x64-$CONFIG/AoC.exe" ]; then
	EXE="out/build/x64-$CONFIG/AoC.exe"
else
	# Fallback for builds made before last-config existed.
	EXE="$(ls -t out/build/*/AoC.exe 2>/dev/null | head -n 1 || true)"
fi

if [ -z "$EXE" ]; then
	echo "error: no AoC.exe found under out/build/; run ./build.sh first" >&2
	exit 1
fi

echo "Running $EXE"
# Run from the executable's directory; puzzle input arrives via stdin, not data/.
cd "$(dirname "$EXE")"
exec ./AoC.exe "$@"
