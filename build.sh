#!/usr/bin/env bash
# Configure and build the project using the MSVC toolchain (same as VS).
# Usage: ./build.sh [-r]   (default: Debug, -r: Release)
set -euo pipefail

cd "$(dirname "${BASH_SOURCE[0]}")"

usage()
{
	echo "Usage: ./build.sh [-r]"
	echo
	echo "Options:"
	echo "  -r    Build Release (maximum optimization)"
	echo "  -h    Show this help and exit"
	echo
	echo "Without options, builds Debug."
}

CONFIG="Debug"
while getopts ":rh" opt; do
	case "$opt" in
		r) CONFIG="Release" ;;
		h) usage; exit 0 ;;
		*) echo "error: unknown option '-$OPTARG'" >&2; usage >&2; exit 1 ;;
	esac
done

BUILD_DIR="out/build/x64-$CONFIG"
VSWHERE="/c/Program Files (x86)/Microsoft Visual Studio/Installer/vswhere.exe"

if [ ! -f "$VSWHERE" ]; then
	echo "error: vswhere.exe not found; is Visual Studio installed?" >&2
	exit 1
fi

VS_PATH="$("$VSWHERE" -latest -products '*' \
	-requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 \
	-property installationPath | tr -d '\r')"

if [ -z "$VS_PATH" ]; then
	echo "error: no Visual Studio installation with the C++ toolchain found" >&2
	exit 1
fi

VSDEVCMD="$(cygpath -w "$VS_PATH/Common7/Tools/VsDevCmd.bat")"

# cmd.exe mangles quoted arguments passed from bash, so drive the build from a
# temporary batch file kept inside out/ (no spaces in its path). The file is
# generated on every run and deleted afterwards, so out/ may be missing (e.g.
# after a clean) and is recreated here.
mkdir -p out
SCRIPT="out/build-msvc.bat"
cat > "$SCRIPT" <<EOF
@echo off
call "$VSDEVCMD" -arch=x64 -host_arch=x64 >nul || exit /b 1
cmake -S . -B $BUILD_DIR -G Ninja -DCMAKE_BUILD_TYPE=$CONFIG || exit /b 1
cmake --build $BUILD_DIR || exit /b 1
EOF

trap 'rm -f "$SCRIPT"' EXIT

cmd.exe //c "$(cygpath -w "$PWD/$SCRIPT")"

# Record which config was built last so run.sh doesn't have to guess from
# file timestamps (an up-to-date build leaves the exe untouched).
printf '%s\n' "$CONFIG" > out/build/last-config

echo "Build succeeded: $BUILD_DIR/AoC.exe"
