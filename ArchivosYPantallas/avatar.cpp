#include "avatar.h"
#include <QPainter>
#include <QPainterPath>

void Avatar::dibujar(QPainter *p, QRectF area, int tipo)
{
    p->save();
    p->setRenderHint(QPainter::Antialiasing);
    p->translate(area.center());
    double escala = qMin(area.width(), area.height()) / 100.0;
    p->scale(escala, escala);

    QColor fondo(60, 70, 80);
    if (tipo == AVATAR_PINGUINO)
        fondo = QColor(70, 120, 150);
    else if (tipo == AVATAR_ELEFANTE)
        fondo = QColor(150, 110, 80);
    else if (tipo == AVATAR_PERRO)
        fondo = QColor(90, 140, 90);
    else if (tipo == AVATAR_GATO)
        fondo = QColor(140, 90, 130);
    p->setPen(QPen(QColor(230, 240, 230), 3));
    p->setBrush(fondo);
    p->drawEllipse(QPointF(0, 0), 48, 48);

    QPainterPath circulo;
    circulo.addEllipse(QPointF(0, 0), 46, 46);
    p->setClipPath(circulo);
    p->setPen(Qt::NoPen);

    if (tipo == AVATAR_PINGUINO)
        pinguino(p);
    else if (tipo == AVATAR_ELEFANTE)
        elefante(p);
    else if (tipo == AVATAR_PERRO)
        perro(p);
    else if (tipo == AVATAR_GATO)
        gato(p);
    else
        invitado(p);
    p->restore();
}

QString Avatar::nombre(int tipo)
{
    if (tipo == AVATAR_PINGUINO)
        return "Pingüino";
    if (tipo == AVATAR_ELEFANTE)
        return "Elefante";
    if (tipo == AVATAR_PERRO)
        return "Perro";
    if (tipo == AVATAR_GATO)
        return "Gato";
    return "Invitado";
}

void Avatar::pinguino(QPainter *p)
{
    p->setBrush(QColor(25, 28, 34));
    p->drawEllipse(QPointF(0, 20), 34, 40);
    p->drawEllipse(QPointF(0, -8), 28, 26);
    p->setBrush(QColor(240, 240, 235));
    p->drawEllipse(QPointF(0, 28), 22, 30);
    p->drawEllipse(QPointF(-9, -6), 10, 11);
    p->drawEllipse(QPointF(9, -6), 10, 11);
    p->setBrush(QColor(20, 20, 24));
    p->drawEllipse(QPointF(-8, -6), 4, 5);
    p->drawEllipse(QPointF(8, -6), 4, 5);
    QPolygonF pico;
    pico << QPointF(-7, 4) << QPointF(7, 4) << QPointF(0, 13);
    p->setBrush(QColor(245, 160, 40));
    p->drawPolygon(pico);
    QPainterPath casco;
    casco.moveTo(-32, -16);
    casco.cubicTo(-32, -50, 32, -50, 32, -16);
    casco.lineTo(38, -12);
    casco.lineTo(-38, -12);
    casco.closeSubpath();
    p->setBrush(QColor(84, 96, 48));
    p->drawPath(casco);
    p->setBrush(QColor(60, 70, 34));
    p->drawRect(QRectF(-38, -16, 76, 5));
    p->setPen(QPen(QColor(60, 70, 34), 2));
    p->drawLine(QPointF(-26, -12), QPointF(-18, 6));
    p->drawLine(QPointF(26, -12), QPointF(18, 6));
}

void Avatar::elefante(QPainter *p)
{
    p->setBrush(QColor(150, 155, 165));
    p->drawEllipse(QPointF(-30, 0), 22, 28);
    p->drawEllipse(QPointF(30, 0), 22, 28);
    p->setBrush(QColor(170, 175, 185));
    p->drawEllipse(QPointF(0, -4), 28, 30);
    p->setBrush(QColor(200, 150, 160));
    p->drawEllipse(QPointF(-30, 0), 13, 18);
    p->drawEllipse(QPointF(30, 0), 13, 18);
    QPainterPath trompa;
    trompa.moveTo(-8, 8);
    trompa.cubicTo(-10, 30, -4, 44, 10, 46);
    trompa.lineTo(12, 38);
    trompa.cubicTo(4, 36, 6, 24, 8, 8);
    trompa.closeSubpath();
    p->setBrush(QColor(170, 175, 185));
    p->drawPath(trompa);
    p->setBrush(QColor(245, 240, 225));
    p->drawEllipse(QPointF(-14, 16), 4, 9);
    p->drawEllipse(QPointF(14, 16), 4, 9);
    p->setBrush(QColor(20, 20, 24));
    p->drawEllipse(QPointF(-10, -8), 4, 5);
    p->drawEllipse(QPointF(10, -8), 4, 5);
}

void Avatar::perro(QPainter *p)
{
    p->setBrush(QColor(120, 80, 45));
    p->drawEllipse(QPointF(-28, 0), 12, 26);
    p->drawEllipse(QPointF(28, 0), 12, 26);
    p->setBrush(QColor(190, 140, 85));
    p->drawEllipse(QPointF(0, -2), 28, 30);
    p->setBrush(QColor(235, 210, 170));
    p->drawEllipse(QPointF(0, 14), 17, 14);
    p->setBrush(QColor(20, 20, 24));
    p->drawEllipse(QPointF(0, 8), 7, 5);
    p->drawEllipse(QPointF(-10, -8), 4, 5);
    p->drawEllipse(QPointF(10, -8), 4, 5);
    p->setBrush(QColor(230, 90, 100));
    p->drawEllipse(QPointF(0, 26), 5, 7);
    p->setPen(QPen(QColor(20, 20, 24), 2));
    p->drawLine(QPointF(0, 12), QPointF(0, 20));
}

void Avatar::gato(QPainter *p)
{
    QPolygonF orejaIzquierda;
    orejaIzquierda << QPointF(-26, -10) << QPointF(-22, -42) << QPointF(-4, -24);
    QPolygonF orejaDerecha;
    orejaDerecha << QPointF(26, -10) << QPointF(22, -42) << QPointF(4, -24);
    p->setBrush(QColor(230, 150, 70));
    p->drawPolygon(orejaIzquierda);
    p->drawPolygon(orejaDerecha);
    p->drawEllipse(QPointF(0, 2), 30, 28);
    p->setBrush(QColor(250, 200, 200));
    QPolygonF dentroIzquierda;
    dentroIzquierda << QPointF(-22, -16) << QPointF(-20, -34) << QPointF(-10, -24);
    QPolygonF dentroDerecha;
    dentroDerecha << QPointF(22, -16) << QPointF(20, -34) << QPointF(10, -24);
    p->drawPolygon(dentroIzquierda);
    p->drawPolygon(dentroDerecha);
    p->setBrush(QColor(120, 200, 90));
    p->drawEllipse(QPointF(-11, -2), 6, 7);
    p->drawEllipse(QPointF(11, -2), 6, 7);
    p->setBrush(QColor(20, 20, 24));
    p->drawEllipse(QPointF(-11, -2), 2, 6);
    p->drawEllipse(QPointF(11, -2), 2, 6);
    p->setBrush(QColor(240, 120, 140));
    QPolygonF nariz;
    nariz << QPointF(-4, 8) << QPointF(4, 8) << QPointF(0, 13);
    p->drawPolygon(nariz);
    p->setPen(QPen(QColor(250, 240, 230), 1.5));
    p->drawLine(QPointF(-6, 12), QPointF(-28, 8));
    p->drawLine(QPointF(-6, 14), QPointF(-28, 16));
    p->drawLine(QPointF(6, 12), QPointF(28, 8));
    p->drawLine(QPointF(6, 14), QPointF(28, 16));
}

void Avatar::invitado(QPainter *p)
{
    p->setBrush(QColor(150, 165, 175));
    p->drawEllipse(QPointF(0, -10), 16, 16);
    p->drawEllipse(QPointF(0, 36), 30, 28);
}
