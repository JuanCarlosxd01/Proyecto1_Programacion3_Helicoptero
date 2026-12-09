#include "civil.h"
#include <QPainter>

Civil::Civil(int numero)
{
    QString nombres[12] = {"Ana",   "Luis",  "Marta", "Pedro", "Sofia", "Carlos",
                           "Lucia", "Jorge", "Elena", "Mateo", "Rosa",  "Hugo"};
    QColor colores[4] = {QColor(255, 107, 44), QColor(126, 217, 87), QColor(91, 192, 235),
                         QColor(245, 197, 66)};

    nombre = nombres[numero % 12];
    ropa = colores[numero % 4];
    movimiento = numero * 5;
    setZValue(3);
}

QRectF Civil::boundingRect() const
{
    return QRectF(-8, -22, 16, 22);
}

void Civil::paint(QPainter *painter, const QStyleOptionGraphicsItem *, QWidget *)
{
    painter->setPen(Qt::NoPen);
    painter->setBrush(QColor(239, 230, 214));
    painter->drawEllipse(-3, -21, 6, 6);
    painter->drawRect(-3, -7, 2, 7);
    painter->drawRect(1, -7, 2, 7);

    painter->setBrush(ropa);
    painter->drawRect(-4, -15, 8, 9);

    painter->setPen(QPen(QColor(239, 230, 214), 2));
    if ((movimiento / 10) % 2 == 0)
        painter->drawLine(4, -14, 7, -20);
    else
        painter->drawLine(4, -14, 8, -16);
}

void Civil::saludar()
{
    movimiento++;
    update();
}

QString Civil::getNombre()
{
    return nombre;
}
