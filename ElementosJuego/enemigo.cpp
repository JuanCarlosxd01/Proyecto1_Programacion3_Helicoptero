#include "enemigo.h"
#include <QPainter>
#include <cmath>
#include <cstdlib>

Enemigo::Enemigo(double cadenciaDisparo)
{
    cadencia = cadenciaDisparo;
    recarga = cadencia * (rand() % 100) / 100.0;
    vida = 3;
    canonX = -16;
    canonY = -12;
    setZValue(3);
}

QRectF Enemigo::boundingRect() const
{
    return QRectF(-26, -40, 52, 40);
}

void Enemigo::paint(QPainter *painter, const QStyleOptionGraphicsItem *, QWidget *)
{
    painter->setPen(QPen(QColor(42, 42, 51), 5));
    painter->drawLine(QPointF(0, -14), QPointF(canonX, -14 + canonY));

    QColor color(74, 79, 58);
    if (vida == 2)
        color = QColor(90, 74, 58);
    if (vida == 1)
        color = QColor(106, 58, 50);

    painter->setPen(QPen(QColor(26, 26, 32), 1));
    painter->setBrush(color);
    painter->drawRect(-16, -12, 32, 12);
    painter->drawEllipse(-10, -22, 20, 16);
}

bool Enemigo::listoParaDisparar(double objetivoX, double objetivoY)
{
    double dx = objetivoX - x();
    double dy = objetivoY - (y() - 14);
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
