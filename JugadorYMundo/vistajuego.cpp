#include "vistajuego.h"
#include "helicoptero.h"
#include "fuentes.h"
#include "paleta.h"
#include <QGraphicsScene>
#include <QGraphicsRectItem>
#include <QGraphicsSimpleTextItem>
#include <QKeyEvent>
#include <QLinearGradient>
#include <QPainter>

VistaJuego::VistaJuego(QWidget *parent)
    : QGraphicsView(parent), ultimoTick(0),
      teclaArriba(false), teclaIzquierda(false), teclaDerecha(false)
{
    escena = new QGraphicsScene(0, 0, ANCHO, ALTO, this);
    setScene(escena);

    setRenderHint(QPainter::Antialiasing);
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setFrameShape(QFrame::NoFrame);
    setViewportUpdateMode(QGraphicsView::FullViewportUpdate);
    setFocusPolicy(Qt::StrongFocus);

    suelo = escena->addRect(0, Y_SUELO, ANCHO, ALTO - Y_SUELO,
                            QPen(Qt::NoPen), QBrush(QColor(0x1b, 0x17, 0x33)));

    helicoptero = new Helicoptero();
    escena->addItem(helicoptero);

    panel = escena->addSimpleText("");
    panel->setFont(Fuentes::texto(14));
    panel->setBrush(Paleta::lavanda);
    panel->setPos(20, 16);

    mensaje = escena->addSimpleText("");
    mensaje->setFont(Fuentes::titulo(40));
    mensaje->setBrush(Paleta::hueso);

    connect(&temporizador, &QTimer::timeout, this, &VistaJuego::bucleJuego);
    temporizador.setInterval(16);

    reiniciar();
}

void VistaJuego::iniciar()
{
    reiniciar();
    reloj.start();
    ultimoTick = 0;
    temporizador.start();
    setFocus();
}

void VistaJuego::detener()
{
    temporizador.stop();
}

void VistaJuego::reiniciar()
{
    teclaArriba = teclaIzquierda = teclaDerecha = false;
    helicoptero->reiniciar(QPointF(180, Y_SUELO - 10));
    helicoptero->revisarSuelo(Y_SUELO);
    mensaje->setText("");
    actualizarPanel();
}

void VistaJuego::aplicarControles()
{
    helicoptero->setImpulso(teclaArriba);
    helicoptero->setDireccion((teclaDerecha ? 1 : 0) - (teclaIzquierda ? 1 : 0));
}

void VistaJuego::bucleJuego()
{
    const qint64 ahora = reloj.elapsed();
    double dt = (ahora - ultimoTick) / 1000.0;
    ultimoTick = ahora;
    dt = qMin(dt, 0.05);

    aplicarControles();
    helicoptero->actualizar(dt, GRAVEDAD, QPointF(0, 0));

    helicoptero->limitarA(QRectF(50, 30, ANCHO - 100, ALTO));

    const Helicoptero::Estado antes = helicoptero->estado();
    const Helicoptero::Estado ahoraEstado = helicoptero->revisarSuelo(Y_SUELO);

    if (antes != Helicoptero::Estado::Destruido && ahoraEstado == Helicoptero::Estado::Destruido) {
        mensaje->setText("ACCIDENTE");
        mensaje->setPos((ANCHO - mensaje->boundingRect().width()) / 2, ALTO / 2 - 60);
    }

    actualizarPanel();
}

void VistaJuego::actualizarPanel()
{
    QString estado;
    switch (helicoptero->estado()) {
    case Helicoptero::Estado::Volando:    estado = "Volando"; break;
    case Helicoptero::Estado::Aterrizado: estado = "Aterrizado"; break;
    case Helicoptero::Estado::Destruido:  estado = "Destruido  (R para reiniciar)"; break;
    }

    panel->setText(QString("Velocidad vertical: %1 px/s   (aterrizaje seguro: menos de %2)\n"
                           "Combustible: %3 %\n"
                           "Salud: %4\n"
                           "Estado: %5")
                       .arg(helicoptero->velocidad().y(), 0, 'f', 0)
                       .arg(Helicoptero::TOLERANCIA_ATERRIZAJE, 0, 'f', 0)
                       .arg(helicoptero->combustible(), 0, 'f', 0)
                       .arg(helicoptero->salud())
                       .arg(estado));
}

void VistaJuego::keyPressEvent(QKeyEvent *event)
{
    if (event->isAutoRepeat())
        return;

    switch (event->key()) {
    case Qt::Key_Up:
    case Qt::Key_W:
        teclaArriba = true;
        break;
    case Qt::Key_Left:
    case Qt::Key_A:
        teclaIzquierda = true;
        break;
    case Qt::Key_Right:
    case Qt::Key_D:
        teclaDerecha = true;
        break;
    case Qt::Key_R:
        reiniciar();
        break;
    case Qt::Key_Escape:
        emit volverAlMenu();
        break;
    default:
        QGraphicsView::keyPressEvent(event);
    }
}

void VistaJuego::keyReleaseEvent(QKeyEvent *event)
{
    if (event->isAutoRepeat())
        return;

    switch (event->key()) {
    case Qt::Key_Up:
    case Qt::Key_W:
        teclaArriba = false;
        break;
    case Qt::Key_Left:
    case Qt::Key_A:
        teclaIzquierda = false;
        break;
    case Qt::Key_Right:
    case Qt::Key_D:
        teclaDerecha = false;
        break;
    default:
        QGraphicsView::keyReleaseEvent(event);
    }
}

void VistaJuego::drawBackground(QPainter *p, const QRectF &rect)
{
    p->fillRect(rect, Paleta::nocheAlta);

    QLinearGradient cielo(0, 0, 0, ALTO);
    cielo.setColorAt(0.0, Paleta::nocheAlta);
    cielo.setColorAt(0.6, Paleta::indigo);
    cielo.setColorAt(1.0, QColor(0x4a, 0x2d, 0x4a));
    p->fillRect(sceneRect(), cielo);
}

void VistaJuego::resizeEvent(QResizeEvent *event)
{
    QGraphicsView::resizeEvent(event);
    fitInView(sceneRect(), Qt::KeepAspectRatio);
}
