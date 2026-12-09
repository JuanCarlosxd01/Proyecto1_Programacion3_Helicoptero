#include "misil.h"
#include <QBrush>
#include <QPen>
#include <cmath>
#include <cstdlib>
#include <QPainter>
#include <QPolygonF>

Misil::Misil()
{
    ranura = -1;
    velocidadX = -240;
    velocidadY = 0;
    vida = 9;

    setRect(-17, -5, 30, 10);
    setZValue(6);
}

void Misil::paint(QPainter *painter, const QStyleOptionGraphicsItem *, QWidget *)
{
    painter->setRenderHint(QPainter::Antialiasing);

    painter->setPen(Qt::NoPen);
    painter->setBrush(QColor(255, 150, 40, 200));
    double largo = 5 + rand() % 5;
    painter->drawEllipse(QRectF(-11 - largo, -2.5, largo + 2, 5));

    painter->setPen(QPen(QColor(22, 24, 18), 1));
    painter->setBrush(QColor(78, 86, 40));
    painter->drawRect(QRectF(-10, -2.5, 17, 5));

    QPolygonF punta;
    punta << QPointF(7, -2.5) << QPointF(12, 0) << QPointF(7, 2.5);
    painter->setBrush(QColor(190, 30, 30));
    painter->drawPolygon(punta);
    painter->drawRect(QRectF(0, -2.5, 2, 5));

    QPolygonF aleta;
    aleta << QPointF(-10, -2.5) << QPointF(-12, -5) << QPointF(-6, -2.5);
    painter->setBrush(QColor(50, 56, 28));
    painter->drawPolygon(aleta);
    QPolygonF aleta2;
    aleta2 << QPointF(-10, 2.5) << QPointF(-12, 5) << QPointF(-6, 2.5);
    painter->drawPolygon(aleta2);
}

void Misil::lanzar(double x, double y)
{
    setPos(x, y);
    velocidadX = -240;
    velocidadY = 0;
    vida = 9;
}

void Misil::mover()
{
    moveBy(velocidadX * 0.016, velocidadY * 0.016);
    setRotation(atan2(velocidadY, velocidadX) * 180 / 3.14159);
    vida = vida - 0.016;
}

void Misil::setVelocidad(double vx, double vy)
{
    velocidadX = vx;
    velocidadY = vy;
}

double Misil::getVelocidadX()
{
    return velocidadX;
}

double Misil::getVelocidadY()
{
    return velocidadY;
}

bool Misil::expirado()
{
    return vida <= 0;
}
