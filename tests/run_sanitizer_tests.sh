#!/usr/bin/env bash
set -euo pipefail

repo_root=$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)
build_dir=${1:-"$repo_root/build-sanitizer"}
mkdir -p "$build_dir"

cd "$build_dir"
qmake6 "$repo_root/OpenRPGMaker2K3.pro" \
    "QMAKE_CFLAGS+=-fsanitize=address,undefined -fno-omit-frame-pointer" \
    "QMAKE_CXXFLAGS+=-fsanitize=address,undefined -fno-omit-frame-pointer" \
    "QMAKE_LFLAGS+=-fsanitize=address,undefined"
make -j"${JOBS:-2}"

cd "$repo_root"
export QT_QPA_PLATFORM=offscreen
export ASAN_OPTIONS=detect_leaks=0:halt_on_error=1
export UBSAN_OPTIONS=halt_on_error=1:print_stacktrace=1
SANITIZE=1 bash tests/run_randommap_tests.sh "$build_dir"
SANITIZE=1 bash tests/run_importer_tests.sh "$build_dir"
SANITIZE=1 bash tests/run_engine_tests.sh
SANITIZE=1 bash tests/run_ui_tests.sh "$build_dir"
"$repo_root/OpenRPGMaker2K3Engine" --check data/xmlfiles

echo "ASan/UBSan tests passed."
