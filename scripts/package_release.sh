#!/usr/bin/env bash
set -euo pipefail

repo_root=$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)
platform=${1:-}
version=$(sed -n 's/^PROJECT_VERSION = //p' "$repo_root/VERSION.pri")

if [[ -z "$platform" ]]; then
    echo "Usage: bash scripts/package_release.sh <linux|macos|windows>" >&2
    exit 2
fi
if [[ -z "$version" ]]; then
    echo "PROJECT_VERSION not found in VERSION.pri" >&2
    exit 2
fi

arch=$(uname -m)
case "$arch" in
    x86_64|amd64) arch=x86_64 ;;
    aarch64|arm64) arch=arm64 ;;
esac

name="openrpgmaker2k3-$version-$platform-$arch"
dist_dir="$repo_root/dist"
stage="$dist_dir/$name"
archive="$dist_dir/$name.tar.gz"
if [[ "$platform" == windows ]]; then
    archive="$dist_dir/$name.zip"
fi

rm -rf "$stage"
mkdir -p "$stage"

copy_common_files() {
    cp -R "$repo_root/data" "$stage/data"
    cp "$repo_root/README.md" "$repo_root/COPYING" "$stage/"
}

require_file() {
    if [[ ! -f "$1" ]]; then
        echo "Required build output not found: $1" >&2
        echo "Build the project first with qmake6 and make." >&2
        exit 1
    fi
}

case "$platform" in
    linux)
        require_file "$repo_root/OpenRPGMaker2K3"
        require_file "$repo_root/OpenRPGMaker2K3Engine"
        cp "$repo_root/OpenRPGMaker2K3" "$repo_root/OpenRPGMaker2K3Engine" "$stage/"
        cp "$repo_root/run.sh" "$stage/run.sh"
        chmod +x "$stage/OpenRPGMaker2K3" "$stage/OpenRPGMaker2K3Engine" "$stage/run.sh"
        copy_common_files
        tar -czf "$archive" -C "$dist_dir" "$name"
        ;;
    macos)
        if [[ -d "$repo_root/OpenRPGMaker2K3.app" ]]; then
            cp -R "$repo_root/OpenRPGMaker2K3.app" "$stage/"
        else
            require_file "$repo_root/OpenRPGMaker2K3"
            cp "$repo_root/OpenRPGMaker2K3" "$stage/"
        fi
        if [[ -d "$repo_root/OpenRPGMaker2K3Engine.app" ]]; then
            cp -R "$repo_root/OpenRPGMaker2K3Engine.app" "$stage/"
        else
            require_file "$repo_root/OpenRPGMaker2K3Engine"
            cp "$repo_root/OpenRPGMaker2K3Engine" "$stage/"
        fi
        cp "$repo_root/run.sh" "$stage/run.sh"
        chmod +x "$stage/run.sh"
        copy_common_files
        if command -v macdeployqt >/dev/null 2>&1; then
            if [[ -d "$stage/OpenRPGMaker2K3.app" ]]; then
                macdeployqt "$stage/OpenRPGMaker2K3.app"
            fi
            if [[ -d "$stage/OpenRPGMaker2K3Engine.app" ]]; then
                macdeployqt "$stage/OpenRPGMaker2K3Engine.app"
            fi
        else
            echo "macdeployqt not found; package contains the Qt runtime requirement." >&2
        fi
        tar -czf "$archive" -C "$dist_dir" "$name"
        ;;
    windows)
        require_file "$repo_root/OpenRPGMaker2K3.exe"
        require_file "$repo_root/OpenRPGMaker2K3Engine.exe"
        cp "$repo_root/OpenRPGMaker2K3.exe" "$repo_root/OpenRPGMaker2K3Engine.exe" "$stage/"
        copy_common_files
        printf '@echo off\r\ncd /d "%%~dp0"\r\nstart "" OpenRPGMaker2K3.exe\r\n' > "$stage/run.bat"
        deploy_tool=$(command -v windeployqt6 || command -v windeployqt || true)
        if [[ -z "$deploy_tool" ]]; then
            echo "windeployqt6/windeployqt is required for a Windows package." >&2
            exit 1
        fi
        "$deploy_tool" "$stage/OpenRPGMaker2K3.exe" "$stage/OpenRPGMaker2K3Engine.exe"
        if [[ ! -d /ucrt64/bin ]]; then
            echo "MSYS2 UCRT64 bin directory not found; SDL2 DLLs cannot be copied." >&2
            exit 1
        fi
        for dll in SDL2.dll SDL2_mixer.dll; do
            if [[ ! -f "/ucrt64/bin/$dll" ]]; then
                echo "Required DLL not found: /ucrt64/bin/$dll" >&2
                exit 1
            fi
            cp "/ucrt64/bin/$dll" "$stage/"
        done
        for dll in libgcc_s_seh-1.dll libstdc++-6.dll libwinpthread-1.dll; do
            if [[ -f "/ucrt64/bin/$dll" ]]; then
                cp "/ucrt64/bin/$dll" "$stage/"
            fi
        done
        if ! command -v powershell.exe >/dev/null 2>&1; then
            echo "powershell.exe is required to create the Windows zip package." >&2
            exit 1
        fi
        win_stage=$(cygpath -w "$stage")
        win_archive=$(cygpath -w "$archive")
        powershell.exe -NoProfile -Command "Compress-Archive -Path '$win_stage\\*' -DestinationPath '$win_archive' -Force"
        ;;
    *)
        echo "Unknown platform: $platform (expected linux, macos or windows)" >&2
        exit 2
        ;;
esac

printf 'Package created: %s\n' "$archive"
