#!/bin/sh
if [ -z "$HOME" ]; then
    echo "error: need to set HOME environment variable to the path of your home directory (ie. /home/username)"
    exit 1
fi
cd "$(dirname "$0")" || exit 1
exec ./OpenRPGMaker2K3 "$@"
