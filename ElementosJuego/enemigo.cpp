#include "enemigo.h"
#include "estrella.h"
#include "iconos.h"
#include <QPainter>
#include <cmath>
#include <cstdlib>

Enemigo::Enemigo(double cadenciaDisparo)
{
    cadencia = cadenciaDisparo;
    recarga = cadencia * (rand() % 100) / 100.0;
    vida = 4;
    canonX = -17;
    canonY = -17;
    setZValue(3);
}

QRectF Enemigo::boundingRect() const
{
    return QRectF(-30, -60, 60, 60);
}

void Enemigo::paint(QPainter *painter, const QStyleOptionGraphicsItem *, QWidget *)
{
    QColor oliva(78, 86, 40);
    QColor olivaOscuro(50, 56, 28);
    QColor metal(38, 40, 36);
    if (vida <= 3) {
        oliva = QColor(70, 70, 38);
        olivaOscuro = QColor(46, 46, 28);
    }
    if (vida <= 2) {
        oliva = QColor(66, 52, 36);
        olivaOscuro = QColor(44, 34, 26);
    }

    painter->setRenderHint(QPainter::Antialiasing);

    painter->setPen(QPen(metal, 5));
    painter->drawLine(QPointF(0, -26), QPointF(canonX, -26 + canonY));
    painter->setPen(QPen(metal, 7));
    painter->drawLine(QPointF(canonX * 0.85, -26 + canonY * 0.85), QPointF(canonX, -26 + canonY));

    painter->setPen(QPen(QColor(20, 22, 18), 1));
    painter->setBrush(metal);
    painter->drawRoundedRect(QRectF(-26, -10, 52, 10), 5, 5);
    painter->setBrush(QColor(60, 62, 58));
    for (int i = 0; i < 5; i++)
        painter->drawEllipse(QPointF(-19 + i * 9.5, -5), 3.5, 3.5);

    QPolygonF casco;
    casco << QPointF(-22, -10) << QPointF(-17, -21) << QPointF(17, -21) << QPointF(22, -10);
    painter->setBrush(oliva);
    painter->drawPolygon(casco);
    painter->setBrush(olivaOscuro);
    painter->drawEllipse(QRectF(-14, -19, 9, 5));
    painter->drawEllipse(QRectF(6, -17, 8, 4));

    painter->setBrush(oliva);
    painter->drawRoundedRect(QRectF(-12, -33, 24, 13), 6, 6);
    painter->setBrush(olivaOscuro);
    painter->drawRect(QRectF(-4, -36, 8, 3));

    dibujarEstrella(painter, 0, -15, 4.5);

    barraVida(painter, 0, -56, 36, vida, 4);

    if (vida <= 2 && (rand() % 4) != 0) {
        painter->setPen(Qt::NoPen);
        painter->setBrush(QColor(255, 120, 30, 200));
        painter->drawEllipse(QRectF(-8, -42, 8, 10));
        painter->setBrush(QColor(255, 210, 70, 220));
        painter->drawEllipse(QRectF(-6, -38, 4, 5));
    }
}

bool Enemigo::listoParaDisparar(double objetivoX, double objetivoY)
{
    double dx = objetivoX - x();
    double dy = objetivoY - (y() - 26);
    double distancia = sqrt(dx * dx + dy * dy);
    if (distancia > 0) {
        canonX = dx / distancia * 24;
        canonY = dy / distancia * 24;
    }
    update();
    recarga = recarga - 0.016;
    if (recarga <= 0 && distancia < 520 && dy < 20) {
        recarga = cadencia;
        return true;
    }
    return false;
}

void Enemigo::recibirImpacto()
{
    vida--;
    update();
}

bool Enemigo::destruido()
{
    return vida <= 0;
}
