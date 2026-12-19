TEMPLATE = app
TARGET = OpenRPGMaker2K3Engine
CONFIG += c++17 debug
QT += widgets
DESTDIR = $$PWD/../../

HEADERS += engine.h
SOURCES += main.cpp \
           engine.cpp
