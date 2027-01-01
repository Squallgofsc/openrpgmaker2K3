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
plugin_lib=$(find "$build_dir/src/editor/importers" -name 'libimporterplugin.a' -print -quit)
if [[ -z "$plugin_lib" ]]; then
    echo "Importer plugin library not found; build the project first." >&2
    exit 2
fi

work_dir=$(mktemp -d "${TMPDIR:-/tmp}/openrpgmaker-importer-tests.XXXXXX")
trap 'rm -rf "$work_dir"' EXIT
read -r -a cflags <<< "$(pkg-config --cflags Qt6Widgets Qt6PrintSupport sdl2 SDL2_mixer)"
read -r -a libs <<< "$(pkg-config --libs Qt6Widgets Qt6PrintSupport sdl2 SDL2_mixer)"
objects=()
while IFS= read -r object; do
    objects+=("$object")
done < <(find "$build_dir/src/editor" -maxdepth 1 -name '*.o' ! -name 'main.o' -print)

"$cxx" -std=c++17 -fPIC "${sanitizer_flags[@]}" \
    -DCOMPILING_EDITOR -DFILE_FORMAT_VERSION=4 -DTODO_LEVEL=0 "-DVERSION=\"$version\"" \
    -I"$build_dir/src/editor" -I"$repo_root/src/editor" \
    -I"$repo_root/src/editor/projectdata" -I"$repo_root/src/editor/ui_files" \
    -I"$repo_root/src/editor/importers/importerplugin" \
    "${cflags[@]}" -c "$repo_root/tests/importer_tests.cpp" \
    -o "$work_dir/importer_tests.o"
"$cxx" "${sanitizer_flags[@]}" -o "$work_dir/importer_tests" \
    "$work_dir/importer_tests.o" "${objects[@]}" "$plugin_lib" "${libs[@]}"

export OPENRPGMAKER_TEST_DATA="$repo_root/data/xmlfiles"
export QT_QPA_PLATFORM=${QT_QPA_PLATFORM:-offscreen}
if command -v timeout >/dev/null 2>&1; then
    timeout 60 "$work_dir/importer_tests"
else
    "$work_dir/importer_tests"
fi

echo "Importer and XML data tests passed."
