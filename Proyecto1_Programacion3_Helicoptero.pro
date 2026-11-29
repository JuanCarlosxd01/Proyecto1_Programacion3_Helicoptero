TEMPLATE = app
CONFIG += console c++17
CONFIG -= app_bundle
QT += core gui widgets

INCLUDEPATH += \
        ArchivosYPantallas \
        JugadorYMundo

SOURCES += \
        ArchivosYPantallas/fondonocturno.cpp \
        ArchivosYPantallas/fuentes.cpp \
        ArchivosYPantallas/menuprincipal.cpp \
        ArchivosYPantallas/opcionmenu.cpp \
        ArchivosYPantallas/pantallainstrucciones.cpp \
        ArchivosYPantallas/tecla.cpp \
        ArchivosYPantallas/ventanaprincipal.cpp \
        JugadorYMundo/helicoptero.cpp \
        JugadorYMundo/ventanajuego.cpp \
        JugadorYMundo/vistajuego.cpp \
        main.cpp

HEADERS += \
    ArchivosYPantallas/fondonocturno.h \
    ArchivosYPantallas/fuentes.h \
    ArchivosYPantallas/menuprincipal.h \
    ArchivosYPantallas/opcionmenu.h \
    ArchivosYPantallas/paleta.h \
    ArchivosYPantallas/pantallainstrucciones.h \
    ArchivosYPantallas/tecla.h \
    ArchivosYPantallas/ventanaprincipal.h \
    JugadorYMundo/helicoptero.h \
    JugadorYMundo/ventanajuego.h \
    JugadorYMundo/vistajuego.h

RESOURCES += recursos.qrc
