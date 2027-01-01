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
work_dir=$(mktemp -d "${TMPDIR:-/tmp}/openrpgmaker-ui-tests.XXXXXX")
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
    -I"$repo_root/src/common" \
    "${cflags[@]}" -c "$repo_root/tests/ui_tests.cpp" -o "$work_dir/ui_tests.o"
"$cxx" "${sanitizer_flags[@]}" -o "$work_dir/ui_tests" \
    "$work_dir/ui_tests.o" "${objects[@]}" "${libs[@]}"
export OPENRPGMAKER_TEST_ROOT="$repo_root"
export QT_QPA_PLATFORM=${QT_QPA_PLATFORM:-offscreen}
run_ui_tests() {
    local language=$1
    if command -v timeout >/dev/null 2>&1; then
        OPENRPGMAKER_LANGUAGE="$language" timeout 60 "$work_dir/ui_tests"
    else
        OPENRPGMAKER_LANGUAGE="$language" "$work_dir/ui_tests"
    fi
}
run_ui_tests en
run_ui_tests fr

echo "UI smoke tests passed (English and French)."
