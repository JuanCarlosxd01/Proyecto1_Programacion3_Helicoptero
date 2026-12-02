#include "obstaculo.h"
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
    if (variante == 1) {
        painter->setPen(QPen(QColor("#a7c5d8"), 2));
        painter->setBrush(QColor("#263f51"));
        painter->drawRoundedRect(QRectF(-13,-6,26,12), 4,4);
        painter->drawLine(-15,-10,-6,-10); painter->drawLine(6,-10,15,-10);
        painter->drawLine(-10,-10,-10,-6); painter->drawLine(10,-10,10,-6);
        painter->setBrush(QColor("#ffad42")); painter->setPen(Qt::NoPen);
        painter->drawEllipse(QPointF(0,0), 3,3); return;
    }
    painter->setPen(QPen(QColor(90, 90, 104), 3));
    for (int i = 0; i < 8; i++) {
        double angulo = i * 3.14159 / 4;
        painter->drawLine(QPointF(cos(angulo) * 9, sin(angulo) * 9),
                          QPointF(cos(angulo) * 15, sin(angulo) * 15));
    }

    painter->setPen(QPen(QColor(26, 26, 32), 1));
    painter->setBrush(QColor(58, 61, 74));
    painter->drawEllipse(-10, -10, 20, 20);

    painter->setPen(Qt::NoPen);
    if (((int)(tiempo * 4)) % 2 == 0)
        painter->setBrush(QColor(255, 64, 64));
    else
        painter->setBrush(QColor(96, 32, 32));
    painter->drawEllipse(-3, -3, 6, 6);
}

void Obstaculo::mover()
{
    tiempo = tiempo + 0.016;
    setY(centro + sin(tiempo * 1.4) * amplitud);
}
