#!/bin/sh
rm -f OpenRPGMaker2K3
qmake6 OpenRPGMaker2K3.pro
make "$@"
notify-send "Open RPG Maker 2K3 finished compiling"
