#include "ventanajuego.h"
#include "vistajuego.h"
#include "fuentes.h"
#include "estilovisual.h"
#include "audiomanager.h"
#include <QDialog>
#include <QPushButton>
#include <QSlider>
#include <QMessageBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QResizeEvent>
#include <QVBoxLayout>

VentanaJuego::VentanaJuego(QWidget *parent) : QWidget(parent)
{
    setAttribute(Qt::WA_StyledBackground, true);
    setStyleSheet("VentanaJuego { background-color: #0b1c29; }" + EstiloVisual::estiloDialogo());

    vista = new VistaJuego(this);

    etiquetaNivel = crearEtiqueta("", 15);
    etiquetaNombre = crearEtiqueta("", 13);
    etiquetaEvento = crearEtiqueta("", 12);
    etiquetaMemoria = crearEtiqueta("", 12);
    etiquetaNivel->setStyleSheet("color: #c7d39a; background: transparent;");
    etiquetaEvento->setStyleSheet("color: #acc9da; background: transparent;");
    etiquetaNombre->setStyleSheet("color: #acc9da; background: transparent;");
    etiquetaMemoria->setStyleSheet("color: #83a6b7; background: transparent;");

    botonPausa = new QPushButton("Ⅱ  PAUSA", this);
    botonPausa->setFocusPolicy(Qt::NoFocus);
    botonPausa->setCursor(Qt::PointingHandCursor);
    botonPausa->setToolTip("Pausar misión (Esc / P)");
    connect(botonPausa, &QPushButton::clicked, this, [this]() {
        if (vista->pausar())
            mostrarPausa();
    });
    connect(vista, &VistaJuego::pausaSolicitada, this, &VentanaJuego::mostrarPausa, Qt::QueuedConnection);

    QHBoxLayout *fila1 = new QHBoxLayout();
    fila1->addWidget(etiquetaNivel);
    fila1->addSpacing(14);
    fila1->addWidget(etiquetaNombre);
    fila1->addStretch();
    fila1->addWidget(botonPausa);

    QHBoxLayout *fila3 = new QHBoxLayout();
    fila3->addWidget(etiquetaEvento);
    fila3->addStretch();
    fila3->addWidget(etiquetaMemoria);

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(14, 8, 14, 8);
    layout->setSpacing(6);
    layout->addLayout(fila1);
    layout->addWidget(vista, 1);
    layout->addLayout(fila3);

    connect(vista, SIGNAL(cuadroListo()), this, SLOT(actualizarHUD()));
    connect(vista, SIGNAL(salirAlMenu()), this, SIGNAL(volverAlMenu()));
    connect(vista, SIGNAL(partidaTerminada()), this, SIGNAL(partidaTerminada()));
}

QLabel *VentanaJuego::crearEtiqueta(QString texto, int tamano)
{
    QLabel *etiqueta = new QLabel(texto, this);
    etiqueta->setFont(Fuentes::textoFuerte(tamano));
    etiqueta->setStyleSheet("color: #e8f4fa; background: transparent;");
    return etiqueta;
}

void VentanaJuego::iniciar(int nivel, QString piloto)
{
    vista->iniciar(nivel, piloto);
    actualizarHUD();
}

void VentanaJuego::iniciarLibre(QString piloto)
{
    vista->iniciarLibre(piloto);
    actualizarHUD();
}

void VentanaJuego::continuar(int nivel, QString piloto, int rescatados, int salud, double combustible,
                             int tiempo, int puntos)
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
    if (vista->getModoLibre()) {
        etiquetaNivel->setText("MODO LIBRE  FASE " + QString::number(vista->getFaseLibre() + 1));
        if (vista->getFaseLibre() >= 8)
            etiquetaNombre->setText("Pico de dificultad: resiste todo lo que puedas");
        else
            etiquetaNombre->setText("Cada 3 civiles a salvo aparecen más enemigos");
    } else {
        etiquetaNivel->setText("OPERACIÓN  NIVEL " + QString::number(nivel->numero));
        etiquetaNombre->setText(nivel->nombre);
    }

    NodoEvento *ultimo = vista->getBitacora()->tope();
    if (ultimo != nullptr)
        etiquetaEvento->setText("Último evento: " + ultimo->texto
                                + "   (pila: " + QString::number(vista->getBitacora()->tamano()) + ")");

    etiquetaMemoria->setText("RAM terreno: " + QString::number(vista->getBloquesRam())
                             + " bloques   liberadas: " + QString::number(vista->getColumnasLiberadas())
                             + " col.   proyectiles: " + QString::number(vista->getProyectiles()));
}

void VentanaJuego::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);
    double factor = height() / 660.0;
    if (factor < 1)
        factor = 1;
    if (factor > 2.2)
        factor = 2.2;
    etiquetaNivel->setFont(Fuentes::textoFuerte((int)(15 * factor)));
    etiquetaNombre->setFont(Fuentes::textoFuerte((int)(13 * factor)));
    etiquetaEvento->setFont(Fuentes::textoFuerte((int)(12 * factor)));
    etiquetaMemoria->setFont(Fuentes::textoFuerte((int)(12 * factor)));
    botonPausa->setFont(Fuentes::textoFuerte((int)(13 * factor)));
    botonPausa->setMinimumHeight((int)(36 * factor));
}

void VentanaJuego::mostrarPausa()
{
    if (dialogoPausaAbierto || !isVisible() || !vista->enCurso() || vista->enCuentaRegresiva())
        return;
    dialogoPausaAbierto = true;
    QDialog d(this);
    d.setWindowTitle("Control de misión");
    d.setMinimumWidth(460);
    d.setStyleSheet(EstiloVisual::estiloDialogo());
    QVBoxLayout *l = new QVBoxLayout(&d);
    l->setContentsMargins(26, 24, 26, 24);
    l->setSpacing(12);
    QLabel *kicker = new QLabel("CENTRO DE OPERACIONES • HELICOPTER RESCUE", &d);
    kicker->setStyleSheet("color:#68deca;font-size:12px;font-weight:bold;");
    l->addWidget(kicker);
    QLabel *titulo = new QLabel("MISIÓN EN PAUSA", &d);
    titulo->setStyleSheet("font-size:28px;font-weight:bold;color:#e7f9ff;");
    l->addWidget(titulo);
    QLabel *info = new QLabel(QString("Rescatados: %1   |   A bordo: %2   |   Puntos: %3")
                                  .arg(vista->getRescatados())
                                  .arg(vista->getABordo())
                                  .arg(vista->getPuntaje()),
                              &d);
    l->addWidget(info);
    AudioManager *audio = AudioManager::instancia();
    auto volumen = [&](QString nombre, int valor, void (AudioManager::*setter)(int)) {
        QHBoxLayout *fila = new QHBoxLayout();
        QLabel *texto = new QLabel(nombre, &d);
        texto->setMinimumWidth(70);
        fila->addWidget(texto);
        QSlider *s = new QSlider(Qt::Horizontal, &d);
        s->setRange(0, 100);
        s->setValue(valor);
        fila->addWidget(s, 1);
        QLabel *num = new QLabel(QString::number(valor) + "%", &d);
        num->setMinimumWidth(42);
        fila->addWidget(num);
        l->addLayout(fila);
        connect(s, &QSlider::valueChanged, audio, setter);
        connect(s, &QSlider::valueChanged, num, [num](int v) {
            num->setText(QString::number(v) + "%");
        });
    };
    volumen("Música", audio->volumenMusica(), &AudioManager::setVolumenMusica);
    volumen("Efectos", audio->volumenEfectos(), &AudioManager::setVolumenEfectos);
    QPushButton *seguir = new QPushButton("▶  CONTINUAR MISIÓN", &d);
    seguir->setStyleSheet("background:#23786f;border-color:#68ddc9;");
    l->addWidget(seguir);
    QPushButton *guardar = new QPushButton("GUARDAR PARTIDA", &d);
    l->addWidget(guardar);
    QPushButton *cerrar = new QPushButton("GUARDAR Y CERRAR PARTIDA", &d);
    l->addWidget(cerrar);
    QPushButton *menu = new QPushButton("SALIR AL MENÚ SIN GUARDAR", &d);
    l->addWidget(menu);
    QLabel *mensaje = new QLabel("La simulación permanece detenida.", &d);
    mensaje->setWordWrap(true);
    l->addWidget(mensaje);
    if (!vista->puedeGuardar()) {
        guardar->setEnabled(false);
        cerrar->setEnabled(false);
        menu->setText("SALIR AL MENÚ");
        mensaje->setText("Modo invitado: crea una cuenta para poder guardar tu progreso.");
    }
    connect(seguir, &QPushButton::clicked, &d, &QDialog::accept);
    connect(guardar, &QPushButton::clicked, &d, [&]() {
        mensaje->setText(vista->guardarPartida() ? "✓ Partida guardada. Puedes continuar cuando quieras."
                                                 : "No se pudo guardar. Intenta nuevamente.");
    });
    connect(cerrar, &QPushButton::clicked, &d, [&]() {
        if (vista->guardarPartida())
            d.done(2);
        else
            mensaje->setText("No se pudo guardar. Tu partida sigue en pausa.");
    });
    connect(menu, &QPushButton::clicked, &d, [&]() {
        if (QMessageBox::question(&d, "Salir", "¿Volver al menú sin guardar los cambios recientes?")
            == QMessageBox::Yes)
            d.done(2);
    });
    seguir->setFocus();
    int accion = d.exec();
    dialogoPausaAbierto = false;
    if (accion == 2) {
        vista->detener();
        emit volverAlMenu();
        return;
    }
    vista->reanudar();
}
