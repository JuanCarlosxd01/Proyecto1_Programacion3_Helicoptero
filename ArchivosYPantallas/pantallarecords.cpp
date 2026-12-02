#include "pantallarecords.h"
#include "opcionmenu.h"
#include "gestorarchivos.h"
#include "fuentes.h"
#include <QHBoxLayout>
#include <QKeyEvent>
#include <QLabel>
#include <QVBoxLayout>

PantallaRecords::PantallaRecords(QWidget *parent) : FondoNocturno(parent)
{
    setSombraIzquierda(0.9);
    setMostrarHelicoptero(false);

    QLabel *titulo = new QLabel("MEJORES PUNTAJES", this);
    titulo->setFont(Fuentes::titulo(56));
    titulo->setStyleSheet("color: #e8f4fa; background: transparent;");

    columnaPuesto = new QLabel(this);
    columnaNombre = new QLabel(this);
    columnaNivel = new QLabel(this);
    columnaPuntos = new QLabel(this);
    columnaTiempo = new QLabel(this);

    QLabel *columnas[5] = {columnaPuesto, columnaNombre, columnaNivel, columnaPuntos, columnaTiempo};
    QHBoxLayout *tabla = new QHBoxLayout();
    for (int i = 0; i < 5; i++) {
        columnas[i]->setFont(Fuentes::texto(15));
        columnas[i]->setStyleSheet("color: #e8f4fa; background: transparent;");
        columnas[i]->setAlignment(Qt::AlignTop | Qt::AlignLeft);
        tabla->addWidget(columnas[i]);
        tabla->addSpacing(30);
    }
    tabla->addStretch();

    botonVolver = new OpcionMenu("VOLVER", this);
    botonVolver->setFont(Fuentes::textoFuerte(16));
    connect(botonVolver, SIGNAL(clicked()), this, SIGNAL(volver()));

    QVBoxLayout *contenido = new QVBoxLayout();
    contenido->setContentsMargins(OpcionMenu::SANGRIA, 0, 0, 0);
    contenido->addWidget(titulo);
    contenido->addSpacing(14);
    contenido->addLayout(tabla);

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(72 - OpcionMenu::SANGRIA, 40, 40, 24);
    layout->addLayout(contenido);
    layout->addStretch();
    layout->addWidget(botonVolver, 0, Qt::AlignLeft);
}

void PantallaRecords::actualizar()
{
    GestorArchivos archivos;
    Registro registros[MAX_REGISTROS];
    int total = archivos.leerRecords(registros, MAX_REGISTROS);

    QString puestos = "#\n";
    QString nombres = "Piloto\n";
    QString niveles = "Nivel\n";
    QString puntos = "Puntaje\n";
    QString tiempos = "Tiempo\n";

    if (total == 0)
        nombres = nombres + "Todavía no hay partidas registradas.";

    for (int i = 0; i < total && i < 10; i++) {
        QString segundos = QString::number(registros[i].segundos % 60);
        if (registros[i].segundos % 60 < 10)
            segundos = "0" + segundos;

        puestos = puestos + QString::number(i + 1) + "\n";
        nombres = nombres + registros[i].nombre + "\n";
        niveles = niveles + QString::number(registros[i].nivel) + "\n";
        puntos = puntos + QString::number(registros[i].puntos) + "\n";
        tiempos = tiempos + QString::number(registros[i].segundos / 60) + ":" + segundos + "\n";
    }

    columnaPuesto->setText(puestos);
    columnaNombre->setText(nombres);
    columnaNivel->setText(niveles);
    columnaPuntos->setText(puntos);
    columnaTiempo->setText(tiempos);
}

void PantallaRecords::showEvent(QShowEvent *event)
{
    FondoNocturno::showEvent(event);
    actualizar();
    botonVolver->setFocus();
}

void PantallaRecords::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Escape)
        emit volver();
    else
        FondoNocturno::keyPressEvent(event);
}
