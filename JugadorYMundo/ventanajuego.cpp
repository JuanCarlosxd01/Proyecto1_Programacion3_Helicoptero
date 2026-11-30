#include "ventanajuego.h"
#include "vistajuego.h"
#include "fuentes.h"
#include <QHBoxLayout>
#include <QLabel>
#include <QProgressBar>
#include <QVBoxLayout>

VentanaJuego::VentanaJuego(QWidget *parent) : QWidget(parent)
{
    setAttribute(Qt::WA_StyledBackground, true);
    setStyleSheet("VentanaJuego { background-color: #10142b; }");

    vista = new VistaJuego(this);

    etiquetaNivel = crearEtiqueta("", 15);
    etiquetaNombre = crearEtiqueta("", 13);
    etiquetaTiempo = crearEtiqueta("", 22);
    etiquetaRescate = crearEtiqueta("", 14);
    etiquetaPuntos = crearEtiqueta("", 14);
    etiquetaRadar = crearEtiqueta("", 12);
    etiquetaAviso = crearEtiqueta("", 14);
    etiquetaEvento = crearEtiqueta("", 12);
    etiquetaMemoria = crearEtiqueta("", 12);
    etiquetaPuntos->setStyleSheet("color: #ffc861; background: transparent;");
    etiquetaAviso->setStyleSheet("color: #ffc861; background: transparent;");
    etiquetaEvento->setStyleSheet("color: #b9b2cf; background: transparent;");
    etiquetaNombre->setStyleSheet("color: #b9b2cf; background: transparent;");
    etiquetaMemoria->setStyleSheet("color: #8f89a8; background: transparent;");

    barraSalud = new QProgressBar(this);
    barraSalud->setRange(0, 100);
    barraSalud->setFormat("Salud %v");
    barraSalud->setFixedWidth(150);
    barraSalud->setStyleSheet("QProgressBar { color: white; background: #241f45; border: none; border-radius: 4px; text-align: center; }"
                              "QProgressBar::chunk { background: #7ed957; border-radius: 4px; }");

    barraCombustible = new QProgressBar(this);
    barraCombustible->setRange(0, 100);
    barraCombustible->setFormat("Combustible %v %");
    barraCombustible->setFixedWidth(150);
    barraCombustible->setStyleSheet("QProgressBar { color: white; background: #241f45; border: none; border-radius: 4px; text-align: center; }"
                                    "QProgressBar::chunk { background: #5bc0eb; border-radius: 4px; }");

    QHBoxLayout *fila1 = new QHBoxLayout();
    fila1->addWidget(etiquetaNivel);
    fila1->addSpacing(12);
    fila1->addWidget(barraSalud);
    fila1->addWidget(barraCombustible);
    fila1->addStretch();
    fila1->addWidget(etiquetaRescate);
    fila1->addSpacing(16);
    fila1->addWidget(etiquetaPuntos);
    fila1->addSpacing(16);
    fila1->addWidget(etiquetaTiempo);

    QHBoxLayout *fila2 = new QHBoxLayout();
    fila2->addWidget(etiquetaNombre);
    fila2->addSpacing(20);
    fila2->addWidget(etiquetaAviso);
    fila2->addStretch();
    fila2->addWidget(etiquetaRadar);

    QHBoxLayout *fila3 = new QHBoxLayout();
    fila3->addWidget(etiquetaEvento);
    fila3->addStretch();
    fila3->addWidget(etiquetaMemoria);

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(10, 6, 10, 6);
    layout->setSpacing(4);
    layout->addLayout(fila1);
    layout->addLayout(fila2);
    layout->addWidget(vista, 0, Qt::AlignCenter);
    layout->addLayout(fila3);

    connect(vista, SIGNAL(cuadroListo()), this, SLOT(actualizarHUD()));
    connect(vista, SIGNAL(salirAlMenu()), this, SIGNAL(volverAlMenu()));
    connect(vista, SIGNAL(partidaTerminada()), this, SIGNAL(partidaTerminada()));
}

QLabel *VentanaJuego::crearEtiqueta(QString texto, int tamano)
{
    QLabel *etiqueta = new QLabel(texto, this);
    etiqueta->setFont(Fuentes::textoFuerte(tamano));
    etiqueta->setStyleSheet("color: #efe6d6; background: transparent;");
    return etiqueta;
}

void VentanaJuego::iniciar(int nivel, QString piloto)
{
    vista->iniciar(nivel, piloto);
    actualizarHUD();
}

void VentanaJuego::continuar(int nivel, QString piloto, int rescatados, int salud, double combustible, int tiempo, int puntos)
{
    vista->continuar(nivel, piloto, rescatados, salud, combustible, tiempo, puntos);
    actualizarHUD();
}

void VentanaJuego::detener()
{
    vista->detener();
}

VistaJuego *VentanaJuego::getVista()
{
    return vista;
}

void VentanaJuego::actualizarHUD()
{
    Nivel *nivel = vista->getNivel();
    int tiempo = vista->getTiempoRestante();

    etiquetaNivel->setText("Nivel " + QString::number(nivel->numero));
    etiquetaNombre->setText(nivel->nombre);
    barraSalud->setValue(vista->getSalud());
    barraCombustible->setValue((int)vista->getCombustible());

    QString segundos = QString::number(tiempo % 60);
    if (tiempo % 60 < 10)
        segundos = "0" + segundos;
    etiquetaTiempo->setText(QString::number(tiempo / 60) + ":" + segundos);
    if (tiempo < 30)
        etiquetaTiempo->setStyleSheet("color: #ff5a4e; background: transparent;");
    else
        etiquetaTiempo->setStyleSheet("color: #efe6d6; background: transparent;");

    etiquetaRescate->setText("Rescatados " + QString::number(vista->getRescatados()) + "/"
                             + QString::number(nivel->metaCiviles) + "   A bordo "
                             + QString::number(vista->getABordo()) + "/4");
    etiquetaPuntos->setText(QString::number(vista->getPuntaje()) + " pts");
    etiquetaRadar->setText(vista->getRadar() + "   Vel. vertical "
                           + QString::number((int)vista->getVelocidadVertical()) + " (máx "
                           + QString::number((int)nivel->toleranciaAterrizaje) + ")");
    etiquetaAviso->setText(vista->getAviso());

    NodoEvento *ultimo = vista->getBitacora()->tope();
    if (ultimo != nullptr)
        etiquetaEvento->setText("Último evento: " + ultimo->texto + "   (pila: "
                                + QString::number(vista->getBitacora()->tamano()) + ")");

    etiquetaMemoria->setText("RAM terreno: " + QString::number(vista->getBloquesRam()) + " bloques   liberadas: "
                             + QString::number(vista->getColumnasLiberadas()) + " col.   proyectiles: "
                             + QString::number(vista->getProyectiles()));
}
