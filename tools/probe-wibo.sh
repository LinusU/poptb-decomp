#!/bin/sh
set -eu

if [ "$#" -ne 3 ]; then
    echo "Usage: tools/probe-wibo.sh WIBO MSVC_ROOT NEW_BUILD_DIR" >&2
    exit 2
fi

runner=$(command -v "$1")
runner=$(CDPATH= cd -- "$(dirname "$runner")" && pwd -P)/$(basename "$runner")
msvc=$(CDPATH= cd -- "$2" && pwd -P)
tool_dir=$(CDPATH= cd -- "$(dirname "$0")" && pwd -P)

mkdir -p -- "$(dirname "$3")"
mkdir -- "$3"
output=$(CDPATH= cd -- "$3" && pwd -P)
cp "$tool_dir/probe.c" "$output/"

unset CL _CL_ LINK _LINK_ LIBPATH
INCLUDE=$("$runner" path -w "$msvc/include")
LIB=$("$runner" path -w "$msvc/lib")
PATH="$msvc/bin:$PATH"
export INCLUDE LIB PATH

"$runner" -C "$output" "$msvc/bin/CL.EXE" /nologo /c /O2 /MT /Zi \
    /Fdprobe-compile.pdb /Foprobe.obj probe.c
"$runner" -C "$output" "$msvc/bin/LINK.EXE" /nologo /subsystem:console \
    /incremental:no /debug /pdb:probe.pdb /out:probe.exe probe.obj
test -s "$output/probe.pdb"
"$runner" "$output/probe.exe"
