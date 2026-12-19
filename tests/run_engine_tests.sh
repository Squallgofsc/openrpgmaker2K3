#!/usr/bin/env bash
set -euo pipefail

repo_root=$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)
cxx=${CXX:-c++}
sanitizer_flags=()
if [[ ${SANITIZE:-0} == 1 ]]; then
    sanitizer_flags=(-fsanitize=address,undefined -fno-omit-frame-pointer)
fi
work_dir=$(mktemp -d "${TMPDIR:-/tmp}/openrpgmaker-engine-tests.XXXXXX")
trap 'rm -rf "$work_dir"' EXIT
read -r -a cflags <<< "$(pkg-config --cflags Qt6Widgets)"
read -r -a libs <<< "$(pkg-config --libs Qt6Widgets)"

"$cxx" -std=c++17 -fPIC "${sanitizer_flags[@]}" -I"$repo_root/src/engine" \
    "${cflags[@]}" "$repo_root/tests/engine_tests.cpp" "$repo_root/src/engine/engine.cpp" \
    "${sanitizer_flags[@]}" "${libs[@]}" -o "$work_dir/engine_tests"
export OPENRPGMAKER_TEST_DATA="$repo_root/data/xmlfiles"
export QT_QPA_PLATFORM=${QT_QPA_PLATFORM:-offscreen}
if command -v timeout >/dev/null 2>&1; then
    timeout 60 "$work_dir/engine_tests"
else
    "$work_dir/engine_tests"
fi

echo "Engine tests passed."
