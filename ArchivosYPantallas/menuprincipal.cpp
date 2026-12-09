#include "menuprincipal.h"
#include "opcionmenu.h"
#include "fuentes.h"
#include "paleta.h"
#include <QLabel>
#include <QVBoxLayout>

MenuPrincipal::MenuPrincipal(QWidget *parent) : FondoNocturno(parent)
{
    QLabel *titulo = crearEtiqueta("HELICOPTER RESCUE", Fuentes::titulo(65), COLOR_HUESO);
    QLabel *bajada =
        crearEtiqueta("Rescata a los civiles atrapados en la zona de guerra antes de que se acabe el tiempo.",
                      Fuentes::texto(17), COLOR_LAVANDA);
    bajada->setWordWrap(true);
    bajada->setFixedWidth(370);

    botonJugar = new OpcionMenu("JUGAR", this);
    OpcionMenu *botonContinuar = new OpcionMenu("CONTINUAR PARTIDA", this);
    OpcionMenu *botonPersonalizar = new OpcionMenu("PERSONALIZACIÓN", this);
    OpcionMenu *botonInstrucciones = new OpcionMenu("INSTRUCCIONES", this);
    OpcionMenu *botonRecords = new OpcionMenu("RECORDS", this);
    OpcionMenu *botonLibre = new OpcionMenu("MODO LIBRE", this);
    OpcionMenu *botonCuenta = new OpcionMenu("CUENTA", this);
    OpcionMenu *botonConfiguracion = new OpcionMenu("CONFIGURACIÓN", this);
    OpcionMenu *botonSalir = new OpcionMenu("SALIR", this);

    QLabel *ayuda =
        crearEtiqueta("Flechas para elegir, Enter para confirmar", Fuentes::texto(13), COLOR_APAGADO);

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(72 - OpcionMenu::SANGRIA, 22, 40, 18);
    layout->setSpacing(2);
    layout->addWidget(titulo);
    layout->addSpacing(5);
    layout->addWidget(bajada);
    layout->addStretch();
    layout->addWidget(botonJugar, 0, Qt::AlignLeft);
    layout->addWidget(botonContinuar, 0, Qt::AlignLeft);
    layout->addWidget(botonPersonalizar, 0, Qt::AlignLeft);
    layout->addWidget(botonInstrucciones, 0, Qt::AlignLeft);
    layout->addWidget(botonRecords, 0, Qt::AlignLeft);
    layout->addWidget(botonLibre, 0, Qt::AlignLeft);
    layout->addWidget(botonCuenta, 0, Qt::AlignLeft);
    layout->addWidget(botonConfiguracion, 0, Qt::AlignLeft);
    layout->addWidget(botonSalir, 0, Qt::AlignLeft);
    layout->addStretch();
    layout->addWidget(ayuda);

    connect(botonContinuar, &OpcionMenu::clicked, this, &MenuPrincipal::continuarDirecto);
    connect(botonPersonalizar, &OpcionMenu::clicked, this, &MenuPrincipal::personalizacion);
    connect(botonJugar, SIGNAL(clicked()), this, SIGNAL(jugar()));
    connect(botonInstrucciones, SIGNAL(clicked()), this, SIGNAL(instrucciones()));
    connect(botonRecords, SIGNAL(clicked()), this, SIGNAL(records()));
    connect(botonLibre, SIGNAL(clicked()), this, SIGNAL(modoLibre()));
    connect(botonCuenta, SIGNAL(clicked()), this, SIGNAL(cuenta()));
    connect(botonConfiguracion, SIGNAL(clicked()), this, SIGNAL(configuracion()));
    connect(botonSalir, SIGNAL(clicked()), this, SIGNAL(salir()));
}

QLabel *MenuPrincipal::crearEtiqueta(QString texto, QFont fuente, QColor color)
{
    QLabel *etiqueta = new QLabel(texto, this);
    etiqueta->setFont(fuente);
    etiqueta->setStyleSheet("color: " + color.name() + "; background: transparent;");
    etiqueta->setContentsMargins(OpcionMenu::SANGRIA, 0, 0, 0);
    return etiqueta;
}

void MenuPrincipal::showEvent(QShowEvent *event)
{
    FondoNocturno::showEvent(event);
    botonJugar->setFocus();
}
