#ifndef ICONOS_H
#define ICONOS_H

#include <QPainter>
#include <QPainterPath>
#include <QPolygonF>
#include <cmath>

inline void iconoCorazon(QPainter *p, double x, double y, double t, QColor color)
{
    QPainterPath camino;
    camino.moveTo(x, y + t * 0.35);
    camino.cubicTo(x - t * 0.5, y - t * 0.1, x - t * 0.25, y - t * 0.5, x, y - t * 0.2);
    camino.cubicTo(x + t * 0.25, y - t * 0.5, x + t * 0.5, y - t * 0.1, x, y + t * 0.35);
    p->setPen(Qt::NoPen);
    p->setBrush(color);
    p->drawPath(camino);
}

inline void iconoBidon(QPainter *p, double x, double y, double t, QColor color)
{
    p->setPen(Qt::NoPen);
    p->setBrush(color);
    p->drawRoundedRect(QRectF(x - t * 0.32, y - t * 0.3, t * 0.64, t * 0.7), t * 0.08, t * 0.08);
    p->drawRect(QRectF(x - t * 0.3, y - t * 0.45, t * 0.22, t * 0.16));
    p->setPen(QPen(color, t * 0.08));
    p->setBrush(Qt::NoBrush);
    p->drawLine(QPointF(x - t * 0.02, y - t * 0.42), QPointF(x + t * 0.25, y - t * 0.42));
    p->setPen(QPen(QColor(20, 24, 30), t * 0.06));
    p->drawLine(QPointF(x - t * 0.2, y - t * 0.15), QPointF(x + t * 0.2, y + t * 0.3));
    p->drawLine(QPointF(x + t * 0.2, y - t * 0.15), QPointF(x - t * 0.2, y + t * 0.3));
}

inline void iconoBala(QPainter *p, double x, double y, double t, QColor color)
{
    QPainterPath punta;
    punta.moveTo(x - t * 0.15, y - t * 0.1);
    punta.quadTo(x, y - t * 0.6, x + t * 0.15, y - t * 0.1);
    punta.closeSubpath();
    p->setPen(Qt::NoPen);
    p->setBrush(color.lighter(130));
    p->drawPath(punta);
    p->setBrush(color);
    p->drawRect(QRectF(x - t * 0.15, y - t * 0.1, t * 0.3, t * 0.5));
    p->setBrush(color.darker(140));
    p->drawRect(QRectF(x - t * 0.18, y + t * 0.36, t * 0.36, t * 0.08));
}

inline void iconoBengala(QPainter *p, double x, double y, double t)
{
    p->setPen(Qt::NoPen);
    p->setBrush(QColor(255, 140, 40, 90));
    p->drawEllipse(QPointF(x, y - t * 0.15), t * 0.4, t * 0.4);
    p->setBrush(QColor(255, 210, 90));
    p->drawEllipse(QPointF(x, y - t * 0.15), t * 0.18, t * 0.18);
    p->setPen(QPen(QColor(255, 210, 90), t * 0.07));
    for (int i = 0; i < 6; i++) {
        double angulo = i * 3.14159 / 3;
        p->drawLine(QPointF(x + cos(angulo) * t * 0.25, y - t * 0.15 + sin(angulo) * t * 0.25),
                    QPointF(x + cos(angulo) * t * 0.42, y - t * 0.15 + sin(angulo) * t * 0.42));
    }
    p->setPen(Qt::NoPen);
    p->setBrush(QColor(190, 40, 30));
    p->drawRect(QRectF(x - t * 0.08, y + t * 0.05, t * 0.16, t * 0.4));
}

inline void iconoCivil(QPainter *p, double x, double y, double t, QColor color)
{
    p->setPen(Qt::NoPen);
    p->setBrush(color);
    p->drawEllipse(QPointF(x, y - t * 0.28), t * 0.16, t * 0.16);
    QPainterPath cuerpo;
    cuerpo.moveTo(x - t * 0.3, y + t * 0.42);
    cuerpo.quadTo(x - t * 0.3, y - t * 0.08, x, y - t * 0.08);
    cuerpo.quadTo(x + t * 0.3, y - t * 0.08, x + t * 0.3, y + t * 0.42);
    cuerpo.closeSubpath();
    p->drawPath(cuerpo);
}

inline void iconoCalavera(QPainter *p, double x, double y, double t, QColor color)
{
    p->setPen(Qt::NoPen);
    p->setBrush(color);
    p->drawEllipse(QPointF(x, y - t * 0.08), t * 0.32, t * 0.3);
    p->drawRoundedRect(QRectF(x - t * 0.18, y + t * 0.1, t * 0.36, t * 0.28), t * 0.05, t * 0.05);
    p->setBrush(QColor(20, 24, 30));
    p->drawEllipse(QPointF(x - t * 0.12, y - t * 0.06), t * 0.08, t * 0.09);
    p->drawEllipse(QPointF(x + t * 0.12, y - t * 0.06), t * 0.08, t * 0.09);
    p->drawRect(QRectF(x - t * 0.02, y + t * 0.22, t * 0.04, t * 0.16));
}

inline void iconoReloj(QPainter *p, double x, double y, double t, QColor color)
{
    p->setPen(QPen(color, t * 0.09));
    p->setBrush(Qt::NoBrush);
    p->drawEllipse(QPointF(x, y), t * 0.38, t * 0.38);
    p->drawLine(QPointF(x, y), QPointF(x, y - t * 0.24));
    p->drawLine(QPointF(x, y), QPointF(x + t * 0.17, y + t * 0.08));
}

inline void iconoInfinito(QPainter *p, double x, double y, double t, QColor color)
{
    p->setPen(QPen(color, t * 0.11));
    p->setBrush(Qt::NoBrush);
    p->drawEllipse(QPointF(x - t * 0.2, y), t * 0.2, t * 0.14);
    p->drawEllipse(QPointF(x + t * 0.2, y), t * 0.2, t * 0.14);
}

inline void iconoFlecha(QPainter *p, double x, double y, double t, int direccion, QColor color)
{
    QPolygonF flecha;
    flecha << QPointF(x + direccion * t * 0.4, y) << QPointF(x - direccion * t * 0.2, y - t * 0.3)
           << QPointF(x - direccion * t * 0.05, y) << QPointF(x - direccion * t * 0.2, y + t * 0.3);
    p->setPen(Qt::NoPen);
    p->setBrush(color);
    p->drawPolygon(flecha);
}

inline void barraVida(QPainter *p, double x, double y, double ancho, int vida, int maximo)
{
    double fraccion = (double)vida / maximo;
    if (fraccion < 0)
        fraccion = 0;
    QColor color(119, 217, 156);
    if (fraccion <= 0.5)
        color = QColor(255, 200, 97);
    if (fraccion <= 0.26)
        color = QColor(255, 74, 61);
    p->setPen(Qt::NoPen);
    p->setBrush(QColor(10, 12, 10, 200));
    p->drawRect(QRectF(x - ancho / 2 - 1, y - 1, ancho + 2, 6));
    p->setBrush(color);
    p->drawRect(QRectF(x - ancho / 2, y, ancho * fraccion, 4));
}

#endif
