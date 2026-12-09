#include "fondonocturno.h"
#include "paleta.h"
#include "estilovisual.h"
#include "helicoptero.h"
#include <QLinearGradient>
#include <QPainter>
#include <QPainterPath>
#include <QRadialGradient>
#include <cmath>
#include <cstdlib>
#include <ctime>

const double BASE_MONTANA[4] = {0.64, 0.72, 0.82, 0.93};
const double ALTO_MONTANA[4] = {0.20, 0.16, 0.12, 0.09};
const QColor COLOR_MONTANA[4] = {QColor(58, 44, 79), QColor(42, 34, 68), QColor(27, 23, 51),
                                 QColor(17, 14, 36)};

FondoNocturno::FondoNocturno(QWidget *parent) : QWidget(parent)
{
    tiempo = 0;
    sombraIzquierda = 0.62;
    mostrarHelicoptero = true;
    luzX = 0;
    animacion.setInterval(33);
    connect(&animacion, SIGNAL(timeout()), this, SLOT(avanzar()));
}

void FondoNocturno::setSombraIzquierda(double fraccion)
{
    sombraIzquierda = fraccion;
}

void FondoNocturno::setMostrarHelicoptero(bool mostrar)
{
    mostrarHelicoptero = mostrar;
}

void FondoNocturno::showEvent(QShowEvent *event)
{
    QWidget::showEvent(event);
    animacion.start();
}

void FondoNocturno::hideEvent(QHideEvent *event)
{
    QWidget::hideEvent(event);
    animacion.stop();
}

void FondoNocturno::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);
    construirEscena();
}

void FondoNocturno::avanzar()
{
    tiempo = tiempo + 0.033;
    update();
}

double FondoNocturno::alturaMontana(int capa, double x)
{
    double u = x / width() * 6.2831;
    double f = 0.9 + capa * 0.25;
    double fase = capa * 2.3;

    double grande = 1 - fabs(sin(u * f + fase));
    double media = 1 - fabs(sin(u * f * 2.3 + fase * 1.7 + 0.8));
    double detalle = 0.5 + 0.5 * sin(u * f * 7.1 + fase * 3.1);

    double valor = 0.62 * grande * grande + 0.28 * media + 0.10 * detalle;
    return height() * BASE_MONTANA[capa] - height() * ALTO_MONTANA[capa] * valor * 1.5;
}

void FondoNocturno::pintarMontana(QPainter &pintor, int capa)
{
    QPainterPath forma;
    forma.moveTo(0, height());
    for (int x = 0; x <= width() + 4; x = x + 4)
        forma.lineTo(x, alturaMontana(capa, x));
    forma.lineTo(width(), height());
    forma.closeSubpath();
    pintor.fillPath(forma, COLOR_MONTANA[capa]);
}

void FondoNocturno::construirEscena()
{
    int w = width();
    int h = height();
    if (w <= 0 || h <= 0)
        return;

    escena = QPixmap(w, h);
    QPainter pintor(&escena);
    pintor.setRenderHint(QPainter::Antialiasing);

    EstiloVisual::paisaje(pintor, QRectF(0, 0, w, h), 1);
    QLinearGradient oscuridad(0, 0, w, 0);
    oscuridad.setColorAt(0, QColor("#0a1724"));
    oscuridad.setColorAt(.47, QColor(10, 23, 36, 190));
    oscuridad.setColorAt(1, QColor(10, 23, 36, 10));
    pintor.fillRect(0, 0, w, h, oscuridad);
    pintor.end();

    primerPlano = QPixmap(w, h);
    primerPlano.fill(Qt::transparent);
    QPainter pintor2(&primerPlano);
    pintor2.setRenderHint(QPainter::Antialiasing);

    pintor2.end();
}

void FondoNocturno::dibujarReflector(QPainter &pintor, double x, double y)
{
    luzX = width() * (0.74 + 0.20 * sin(tiempo * 0.57));
    double luzY = alturaMontana(2, luzX) + 10;
    double ancho = height() * 0.13;

    QPainterPath cono;
    cono.moveTo(x - 3, y);
    cono.lineTo(luzX - ancho, luzY);
    cono.lineTo(luzX + ancho, luzY);
    cono.lineTo(x + 3, y);
    cono.closeSubpath();

    QLinearGradient luz(x, y, luzX, luzY);
    luz.setColorAt(0.0, QColor(255, 200, 97, 110));
    luz.setColorAt(1.0, QColor(255, 200, 97, 20));
    pintor.fillPath(cono, luz);

    pintor.setPen(Qt::NoPen);
    pintor.setBrush(QColor(255, 200, 97, 70));
    pintor.drawEllipse(QPointF(luzX, luzY), ancho * 1.3, ancho * 0.35);

    double balizaX = width() * 0.86;
    double balizaY = alturaMontana(2, balizaX) + 4;
    bool encendida = ((int)(tiempo * 10)) % 14 < 3;
    if (fabs(luzX - balizaX) < ancho)
        encendida = true;
    if (encendida) {
        pintor.setBrush(QColor(255, 107, 44, 90));
        pintor.drawEllipse(QPointF(balizaX, balizaY), 12, 12);
        pintor.setBrush(QColor(255, 140, 80));
        pintor.drawEllipse(QPointF(balizaX, balizaY), 3, 3);
    }
}

void FondoNocturno::dibujarHelicoptero(QPainter &pintor, double x, double y)
{
    pintor.save();
    pintor.translate(x, y);
    pintor.scale(3.2, 3.2);
    pintor.rotate(-5);
    Helicoptero modelo;
    modelo.setSkin(EstiloVisual::skin());
    for (int i = 0; i < int(tiempo * 30) % 20; i++)
        modelo.animarRotor();
    modelo.paint(&pintor, nullptr, nullptr);
    pintor.restore();
}

void FondoNocturno::paintEvent(QPaintEvent *)
{
    if (escena.isNull())
        construirEscena();

    QPainter pintor(this);
    pintor.setRenderHint(QPainter::Antialiasing);
    pintor.drawPixmap(0, 0, escena);

    double heliX = width() * 0.80;
    double heliY = height() * 0.22 + 4 * sin(tiempo * 1.3);
    if (mostrarHelicoptero)
        dibujarReflector(pintor, heliX - 22, heliY + 20);

    pintor.drawPixmap(0, 0, primerPlano);

    QLinearGradient sombra(0, 0, width() * sombraIzquierda, 0);
    sombra.setColorAt(0.0, QColor(8, 19, 30, 210));
    sombra.setColorAt(0.55, QColor(8, 19, 30, 120));
    sombra.setColorAt(1.0, QColor(8, 19, 30, 0));
    pintor.fillRect(rect(), sombra);

    if (mostrarHelicoptero)
        dibujarHelicoptero(pintor, heliX, heliY);
}
