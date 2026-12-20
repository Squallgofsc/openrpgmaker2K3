TEMPLATE = lib
TARGET = $$qtLibraryTarget(importrm2k3characterspritesheet)
DEPENDPATH += .
INCLUDEPATH += ../importerplugin \
               ../../
CONFIG += plugin debug link_pkgconfig
QT += widgets
PKGCONFIG += sdl2 SDL2_mixer
contains(QT_ARCH, x86_64) {
	DESTDIR = $$PWD/../../../../data/importers64
	DEFINES += ARCH_TYPE=\\\"64\\\"
} else {
	DESTDIR = $$PWD/../../../../data/importers32
	DEFINES += ARCH_TYPE=\\\"32\\\"
}
LIBS =  ../libimporterplugin.a
PRE_TARGETDEPS +=  ../libimporterplugin.a

# Input
HEADERS += importrm2k3characterspritesheet.h
SOURCES += importrm2k3characterspritesheet.cpp

win32 {
	DEFINES -= UNICODE _UNICODE
}
INCLUDEPATH += $$OUT_PWD/../../
