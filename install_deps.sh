#!/bin/sh
# FR : installe les dépendances de compilation (Debian/Ubuntu).
# EN : installs the build dependencies (Debian/Ubuntu).
# Usage : ./install_deps.sh
if ! command -v apt-get >/dev/null 2>&1; then
    echo "FR : apt-get introuvable. Voir README.md pour les dépendances (Qt6, SDL2, SDL2_mixer)."
    echo "EN : apt-get not found. See README.md for the dependencies (Qt6, SDL2, SDL2_mixer)."
    exit 1
fi
if [ "$(id -u)" -eq 0 ]; then SUDO=""; else SUDO="sudo"; fi
$SUDO apt-get update && $SUDO apt-get install -y \
    build-essential pkg-config qt6-base-dev qmake6 \
    qt6-tools-dev qt6-tools-dev-tools qt6-l10n-tools \
    libsdl2-dev libsdl2-mixer-dev
