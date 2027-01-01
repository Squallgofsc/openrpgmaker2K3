#!/usr/bin/env bash
set -euo pipefail

repo_root=$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)
build_dir=${1:-"$repo_root/build"}
cxx=${CXX:-c++}
version=$(sed -n 's/^PROJECT_VERSION = //p' "$repo_root/VERSION.pri")
sanitizer_flags=()
if [[ ${SANITIZE:-0} == 1 ]]; then
    sanitizer_flags=(-fsanitize=address,undefined -fno-omit-frame-pointer)
fi

if [[ ! -d "$build_dir/src/editor" ]]; then
    echo "Editor build directory not found: $build_dir/src/editor" >&2
    exit 2
fi

work_dir=$(mktemp -d "${TMPDIR:-/tmp}/openrpgmaker-randommap-tests.XXXXXX")
trap 'rm -rf "$work_dir"' EXIT

read -r -a cflags <<< "$(pkg-config --cflags Qt6Widgets Qt6PrintSupport sdl2 SDL2_mixer)"
read -r -a libs <<< "$(pkg-config --libs Qt6Widgets Qt6PrintSupport sdl2 SDL2_mixer)"
objects=()
while IFS= read -r object; do
    objects+=("$object")
done < <(find "$build_dir/src/editor" -maxdepth 1 -name '*.o' ! -name 'main.o' -print)

if [[ ${#objects[@]} -eq 0 ]]; then
    echo "No editor objects found; build the project first." >&2
    exit 2
fi

"$cxx" -std=c++17 -fPIC "${sanitizer_flags[@]}" \
    -DCOMPILING_EDITOR -DFILE_FORMAT_VERSION=4 -DTODO_LEVEL=0 "-DVERSION=\"$version\"" \
    -I"$build_dir/src/editor" -I"$repo_root/src/editor" \
    -I"$repo_root/src/editor/projectdata" -I"$repo_root/src/editor/ui_files" \
    "${cflags[@]}" -c "$repo_root/tests/randommapgenerator_tests.cpp" \
    -o "$work_dir/randommapgenerator_tests.o"
"$cxx" "${sanitizer_flags[@]}" -o "$work_dir/randommapgenerator_tests" \
    "$work_dir/randommapgenerator_tests.o" "${objects[@]}" "${libs[@]}"

export OPENRPGMAKER_TEST_DATA="$repo_root/data/xmlfiles"
run_case()
{
    local mode=$1
    local seed=$2
    local home="$work_dir/home-$mode-$seed"
    mkdir -p "$home/storage"
    echo "TEST $mode seed=$seed"
    if command -v timeout >/dev/null 2>&1; then
        OPENRPGMAKER_TEST_HOME="$home" timeout 180 "$work_dir/randommapgenerator_tests" "$mode" "$seed"
    else
        OPENRPGMAKER_TEST_HOME="$home" "$work_dir/randommapgenerator_tests" "$mode" "$seed"
    fi
}

run_case world-small 1
run_case world-small 42
run_case world-medium 42
run_case world-large 42
run_case world-extralarge 42
run_case world-huge 123456789
run_case world-huge-repeat 123456789
run_case world-invalid 42
run_case cavern 42
run_case cavern-below 42
run_case dungeon 42
run_case dungeon-below 42
run_case maze-small 1
run_case maze-small 2
run_case maze-small 3
run_case maze-small 4
run_case maze-large 42

echo "Random map generator tests passed."
