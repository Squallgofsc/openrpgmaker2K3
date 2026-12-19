#!/usr/bin/env bash
set -euo pipefail

repo_root=$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)
build_dir=${1:-"$repo_root/build"}
export QT_QPA_PLATFORM=${QT_QPA_PLATFORM:-offscreen}

bash "$repo_root/tests/run_randommap_tests.sh" "$build_dir"
bash "$repo_root/tests/run_importer_tests.sh" "$build_dir"
bash "$repo_root/tests/run_engine_tests.sh"
bash "$repo_root/tests/run_ui_tests.sh" "$build_dir"

echo "All test suites passed."
