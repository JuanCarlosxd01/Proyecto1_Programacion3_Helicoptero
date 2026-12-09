#include "pantallainstrucciones.h"
#include "opcionmenu.h"
#include "tecla.h"
#include "fuentes.h"
#include "paleta.h"
#include <QGridLayout>
#include <QHBoxLayout>
#include <QKeyEvent>
#include <QLabel>
#include <QVBoxLayout>

PantallaInstrucciones::PantallaInstrucciones(QWidget *parent) : FondoNocturno(parent)
{
    setSombraIzquierda(0.78);

    QLabel *titulo = crearEtiqueta("INSTRUCCIONES", Fuentes::titulo(48), COLOR_HUESO);

    QGridLayout *controles = new QGridLayout();
    controles->setHorizontalSpacing(24);
    controles->setVerticalSpacing(6);
    controles->setColumnMinimumWidth(0, 150);
    for (int i = 0; i < 6; i++)
        controles->setRowMinimumHeight(i, 36);

    controles->addWidget(crearEtiqueta("Elevar", Fuentes::textoFuerte(16), COLOR_HUESO), 0, 0);
    controles->addLayout(fila(new Tecla("W", this), espacio(), new Tecla(Tecla::Arriba, this)), 0, 1);

    controles->addWidget(crearEtiqueta("Moverse", Fuentes::textoFuerte(16), COLOR_HUESO), 1, 0);
    controles->addLayout(fila(new Tecla("A", this), new Tecla("D", this), espacio(),
                              new Tecla(Tecla::Izquierda, this), new Tecla(Tecla::Derecha, this)),
                         1, 1);

    controles->addWidget(crearEtiqueta("Apuntar", Fuentes::textoFuerte(16), COLOR_HUESO), 2, 0);
    controles->addWidget(crearEtiqueta("Cursor del mouse", Fuentes::texto(15), COLOR_LAVANDA), 2, 1);

    controles->addWidget(crearEtiqueta("Disparar", Fuentes::textoFuerte(16), COLOR_HUESO), 3, 0);
    controles->addWidget(crearEtiqueta("Espacio / clic izquierdo", Fuentes::texto(15), COLOR_LAVANDA), 3, 1);

    controles->addWidget(crearEtiqueta("Pausa y guardar", Fuentes::textoFuerte(16), COLOR_HUESO), 4, 0);
    controles->addLayout(fila(new Tecla("Esc", this), new Tecla("P", this)), 4, 1);

    controles->addWidget(crearEtiqueta("Reiniciar", Fuentes::textoFuerte(16), COLOR_HUESO), 5, 0);
    controles->addLayout(fila(new Tecla("R", this)), 5, 1);

    QLabel *subtitulo = crearEtiqueta("Cómo se juega", Fuentes::textoFuerte(17), COLOR_HUESO);
    QLabel *objetivo = crearEtiqueta(
        "Mantén la tecla para subir y suéltala para bajar. Apunta con el mouse y dispara con espacio o clic. "
        "Aterriza suave en las azoteas R para subir hasta 4 civiles y llévalos a la base H, donde también "
        "reparas. "
        "En las estaciones F recargas combustible (cada vez 20% menos), hasta 15 balas y 1 bengala. Las "
        "minas no se "
        "destruyen. "
        "Si matas a 3 civiles pierdes. En el nivel 3 usa B para soltar bengalas contra los misiles. "
        "Un aterrizaje brusco destruye el helicóptero.",
        Fuentes::texto(15), COLOR_LAVANDA);
    objetivo->setWordWrap(true);
    objetivo->setFixedWidth(560);

    botonVolver = new OpcionMenu("VOLVER", this);
    connect(botonVolver, SIGNAL(clicked()), this, SIGNAL(volver()));

    QVBoxLayout *contenido = new QVBoxLayout();
    contenido->setContentsMargins(OpcionMenu::SANGRIA, 0, 0, 0);
    contenido->setSpacing(0);
    contenido->addWidget(titulo);
    contenido->addSpacing(12);
    contenido->addLayout(controles);
    contenido->addSpacing(16);
    contenido->addWidget(subtitulo);
    contenido->addSpacing(8);
    contenido->addWidget(objetivo);
    contenido->addStretch();

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(72 - OpcionMenu::SANGRIA, 28, 40, 20);
    layout->setSpacing(0);
    layout->addLayout(contenido, 1);
    layout->addWidget(botonVolver, 0, Qt::AlignLeft);
}

QLabel *PantallaInstrucciones::crearEtiqueta(QString texto, QFont fuente, QColor color)
{
    QLabel *etiqueta = new QLabel(texto, this);
    etiqueta->setFont(fuente);
    etiqueta->setStyleSheet("color: " + color.name() + "; background: transparent;");
    return etiqueta;
}

QWidget *PantallaInstrucciones::espacio()
{
    QWidget *separador = new QWidget(this);
    separador->setFixedWidth(14);
    return separador;
}

QHBoxLayout *PantallaInstrucciones::fila(QWidget *a, QWidget *b, QWidget *c, QWidget *d, QWidget *e)
{
    QHBoxLayout *layout = new QHBoxLayout();
    layout->setSpacing(6);
    QWidget *elementos[5] = {a, b, c, d, e};
    for (int i = 0; i < 5; i++) {
        if (elementos[i] != nullptr)
            layout->addWidget(elementos[i]);
    }
    layout->addStretch();
    return layout;
}

void PantallaInstrucciones::showEvent(QShowEvent *event)
{
    FondoNocturno::showEvent(event);
    botonVolver->setFocus();
}

void PantallaInstrucciones::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Escape)
        emit volver();
    else
        FondoNocturno::keyPressEvent(event);
}
