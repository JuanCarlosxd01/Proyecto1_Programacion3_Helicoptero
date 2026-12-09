#ifndef ESTRELLA_H
#define ESTRELLA_H

#include <QPainter>
#include <QPolygonF>
#include <cmath>

inline void dibujarEstrella(QPainter *painter, double x, double y, double radio)
{
    QPolygonF puntos;
    for (int i = 0; i < 10; i++) {
        double r = radio;
        if (i % 2 == 1)
            r = radio * 0.42;
        double angulo = -3.14159 / 2 + i * 3.14159 / 5;
        puntos << QPointF(x + cos(angulo) * r, y + sin(angulo) * r);
    }
    painter->setPen(Qt::NoPen);
    painter->setBrush(QColor(205, 32, 32));
    painter->drawPolygon(puntos);
}

#endif
