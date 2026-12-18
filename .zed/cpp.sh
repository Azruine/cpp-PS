#!/usr/bin/env bash
set -euo pipefail
cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.."

action=${1:?Expected build, run, time, memory or profile}
mode=${2:-files}

# Zed exports the active file to both tasks and debugger build steps.
source_file=${ZED_RELATIVE_FILE:?Open a CMake source file in Zed}
source_file=${source_file//\\//}
case "$source_file" in
    src/temp.c) target=tempc ;;
    src/temp.cpp|src/temp_leetcode.cpp|src/testcasegen.cpp) target=${ZED_STEM:?} ;;
    *) echo "No CMake target for $source_file" >&2; exit 2 ;;
esac

# Keep Zed's build flags independent of the VS Code CMake cache.
build=build/zed-debug
profile=OFF
if [[ $action == profile ]]; then
    build=build/zed-profile
    profile=ON
fi
if [[ ! -f $build/build.ninja ]]; then
    cmake -S . -B "$build" -G Ninja -DCMAKE_BUILD_TYPE=Debug \
        -DCMAKE_C_COMPILER=/usr/local/bin/gcc -DCMAKE_CXX_COMPILER=/usr/local/bin/g++ \
        -DCMAKE_EXPORT_COMPILE_COMMANDS=ON \
        -DC_FLAG_PROFILE="$profile" -DCXX_FLAG_PROFILE="$profile"
fi
cmake --build "$build" --target "$target"
binary="$build/$target"
export PATH="$PATH:$PWD/$build"

dir=io
if [[ $mode == practice ]]; then dir=dataStructure; fi
input="$dir/$target.input.txt"
output="$dir/$target.output.txt"
if [[ $mode == files || $mode == practice ]]; then
    if [[ ! -f $input || ! -r $input ]]; then
        echo "Missing input file: $input" >&2
        exit 1
    fi
fi
if [[ $action == build ]]; then
    # The debugger knows the filename, but temp.c and temp.cpp share a stem.
    # Keep their launch paths separate, including file and practice I/O.
    launch="$build/launch/${source_file##*/}"
    mkdir -p -- "$launch"
    ln -sfnT "$PWD/$binary" "$launch/program"
    ln -sfnT "$PWD/$input" "$launch/$dir.in"
    ln -sfnT "$PWD/$output" "$launch/$dir.out"
    exit 0
fi

if [[ $action == profile ]]; then
    # Avoid overwriting an existing gmon.out in the project root.
    tmp=$(mktemp -d "$build/gprof.XXXXXXXX")
    trap 'rm -f -- "$tmp"/gmon.*; rmdir -- "$tmp"' EXIT
    GMON_OUT_PREFIX="$PWD/$tmp/gmon" "$binary" < "$input" > /dev/null
    gprof "$binary" "$tmp"/gmon.* > "$target.gprof.txt"
    echo "Profile: $target.gprof.txt"
    exit 0
fi

case "$action" in
    run) cmd=("$binary") ;;
    time) cmd=(/usr/bin/time -p "$binary") ;;
    memory) cmd=(/usr/bin/time -f 'Max Memory Usage: %M KB  User: %U s  System: %S s  Elapsed: %E' "$binary") ;;
    *) echo "Unknown action: $action" >&2; exit 2 ;;
esac
case "$mode" in
    files|practice) "${cmd[@]}" < "$input" > "$output" ;;
    output) "${cmd[@]}" > "$output" ;;
    terminal) exec "${cmd[@]}" ;;
    *) echo "Unknown I/O mode: $mode" >&2; exit 2 ;;
esac
echo "Output: $output"
