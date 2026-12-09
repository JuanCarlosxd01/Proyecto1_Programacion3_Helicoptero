#include "obstaculo.h"
#include "estrella.h"
#include <QPainter>
#include <cmath>
#include <cstdlib>

Obstaculo::Obstaculo(double centroY, double amplitudMovimiento)
{
    centro = centroY;
    amplitud = amplitudMovimiento;
    tiempo = rand() % 100;
    setZValue(4);
    setY(centro);
}

QRectF Obstaculo::boundingRect() const
{
    return QRectF(-16, -16, 32, 32);
}

void Obstaculo::paint(QPainter *painter, const QStyleOptionGraphicsItem *, QWidget *)
{
    painter->setRenderHint(QPainter::Antialiasing);
    bool encendida = ((int)(tiempo * 4)) % 2 == 0;

    if (variante == 1) {
        painter->setPen(QPen(QColor(22, 24, 18), 1));
        painter->setBrush(QColor(78, 86, 40));
        painter->drawRoundedRect(QRectF(-13, -6, 26, 12), 4, 4);
        painter->setPen(QPen(QColor(36, 38, 34), 2));
        painter->drawLine(QPointF(-15, -10), QPointF(-6, -10));
        painter->drawLine(QPointF(6, -10), QPointF(15, -10));
        painter->drawLine(QPointF(-10, -10), QPointF(-10, -6));
        painter->drawLine(QPointF(10, -10), QPointF(10, -6));
        dibujarEstrella(painter, -5, 0, 3.5);
        painter->setBrush(encendida ? QColor(255, 50, 40) : QColor(90, 24, 20));
        painter->drawEllipse(QPointF(7, 0), 2.5, 2.5);
        return;
    }

    painter->setPen(QPen(QColor(40, 42, 36), 3));
    for (int i = 0; i < 8; i++) {
        double angulo = i * 3.14159 / 4;
        painter->drawLine(QPointF(cos(angulo) * 9, sin(angulo) * 9),
                          QPointF(cos(angulo) * 15, sin(angulo) * 15));
    }

    painter->setPen(QPen(QColor(22, 24, 18), 1));
    painter->setBrush(QColor(70, 78, 38));
    painter->drawEllipse(QRectF(-10, -10, 20, 20));
    painter->setBrush(QColor(48, 54, 28));
    painter->drawEllipse(QRectF(-7, 2, 8, 5));

    dibujarEstrella(painter, 0, -1, 5);

    painter->setBrush(encendida ? QColor(255, 50, 40) : QColor(90, 24, 20));
    painter->drawEllipse(QPointF(0, -9), 2.5, 2.5);
}

void Obstaculo::mover()
{
    tiempo = tiempo + 0.016;
    setY(centro + sin(tiempo * 1.4) * amplitud);
}
