TEMPLATE = app
CONFIG += c++17
CONFIG -= app_bundle
QT += core gui widgets multimedia

TARGET = HelicopterRescue
VERSION = 1.0.0
RC_ICONS = recursos/icono.ico
QMAKE_TARGET_PRODUCT = "Helicopter Rescue"
QMAKE_TARGET_DESCRIPTION = "Helicopter Rescue"

INCLUDEPATH += \
        ArchivosYPantallas \
        ElementosJuego \
        EstructurasDeDatos \
        HiloYLogica \
        JugadorYMundo

SOURCES += \
        ArchivosYPantallas/audiomanager.cpp \
        ArchivosYPantallas/escala.cpp \
        ArchivosYPantallas/avatar.cpp \
        ArchivosYPantallas/iconoperfil.cpp \
        ArchivosYPantallas/dialogoavatar.cpp \
        ArchivosYPantallas/dialogoclave.cpp \
        ArchivosYPantallas/partidaguardada.cpp \
        ArchivosYPantallas/cuentausuario.cpp \
        ArchivosYPantallas/dialogoconfiguracion.cpp \
        ArchivosYPantallas/dialogocuenta.cpp \
        ElementosJuego/naveenemiga.cpp \
        ElementosJuego/particula.cpp \
        ArchivosYPantallas/fondonocturno.cpp \
        ArchivosYPantallas/fuentes.cpp \
        ArchivosYPantallas/gestorarchivos.cpp \
        ArchivosYPantallas/jugador.cpp \
        ArchivosYPantallas/menuprincipal.cpp \
        ArchivosYPantallas/opcionmenu.cpp \
        ArchivosYPantallas/pantallainstrucciones.cpp \
        ArchivosYPantallas/pantallarecords.cpp \
        ArchivosYPantallas/pantallaresultado.cpp \
        ArchivosYPantallas/seleccionmision.cpp \
        ArchivosYPantallas/tecla.cpp \
        ArchivosYPantallas/ventanaprincipal.cpp \
        ElementosJuego/civil.cpp \
        ElementosJuego/enemigo.cpp \
        ElementosJuego/misil.cpp \
        ElementosJuego/plataforma.cpp \
        ElementosJuego/proyectil.cpp \
        EstructurasDeDatos/colamisiles.cpp \
        EstructurasDeDatos/colarescate.cpp \
        EstructurasDeDatos/listaproyectiles.cpp \
        EstructurasDeDatos/pilaeventos.cpp \
        HiloYLogica/hilofisica.cpp \
        HiloYLogica/nivel.cpp \
        JugadorYMundo/helicoptero.cpp \
        JugadorYMundo/obstaculo.cpp \
        JugadorYMundo/terreno.cpp \
        JugadorYMundo/ventanajuego.cpp \
        JugadorYMundo/vistajuego.cpp \
        main.cpp

HEADERS += \
    ArchivosYPantallas/audiomanager.h \
    ArchivosYPantallas/escala.h \
    ArchivosYPantallas/avatar.h \
    ArchivosYPantallas/iconoperfil.h \
    ArchivosYPantallas/dialogoavatar.h \
    ArchivosYPantallas/dialogoclave.h \
    ArchivosYPantallas/cuentausuario.h \
    ArchivosYPantallas/dialogoconfiguracion.h \
    ArchivosYPantallas/dialogocuenta.h \
    ArchivosYPantallas/estilovisual.h \
    ArchivosYPantallas/partidaguardada.h \
    ElementosJuego/naveenemiga.h \
    ElementosJuego/particula.h \
    ElementosJuego/estrella.h \
    ElementosJuego/iconos.h \
    ArchivosYPantallas/fondonocturno.h \
    ArchivosYPantallas/fuentes.h \
    ArchivosYPantallas/gestorarchivos.h \
    ArchivosYPantallas/jugador.h \
    ArchivosYPantallas/menuprincipal.h \
    ArchivosYPantallas/opcionmenu.h \
    ArchivosYPantallas/paleta.h \
    ArchivosYPantallas/pantallainstrucciones.h \
    ArchivosYPantallas/pantallarecords.h \
    ArchivosYPantallas/pantallaresultado.h \
    ArchivosYPantallas/seleccionmision.h \
    ArchivosYPantallas/tecla.h \
    ArchivosYPantallas/ventanaprincipal.h \
    ElementosJuego/civil.h \
    ElementosJuego/enemigo.h \
    ElementosJuego/misil.h \
    ElementosJuego/plataforma.h \
    ElementosJuego/proyectil.h \
    EstructurasDeDatos/colamisiles.h \
    EstructurasDeDatos/colarescate.h \
    EstructurasDeDatos/listaproyectiles.h \
    EstructurasDeDatos/pilaeventos.h \
    HiloYLogica/hilofisica.h \
    HiloYLogica/nivel.h \
    JugadorYMundo/helicoptero.h \
    JugadorYMundo/obstaculo.h \
    JugadorYMundo/terreno.h \
    JugadorYMundo/ventanajuego.h \
    JugadorYMundo/vistajuego.h

RESOURCES += recursos.qrc
