TEMPLATE = app
TARGET = OpenRPGMaker2K3Engine
CONFIG += c++17 debug
QT += widgets
INCLUDEPATH += ../common
HEADERS += ../common/localization.h
SOURCES += ../common/localization.cpp
DESTDIR = $$PWD/../../

HEADERS += engine.h
SOURCES += main.cpp \
           engine.cpp
