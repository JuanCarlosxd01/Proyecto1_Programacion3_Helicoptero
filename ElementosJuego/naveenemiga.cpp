#include "naveenemiga.h"
#include "estrella.h"
#include "iconos.h"
#include <QPainter>
#include <QPolygonF>
#include <cmath>
#include <cstdlib>
NaveEnemiga::NaveEnemiga(double px, double py)
    : origenY(py), fase((rand() % 100) / 20.0), recarga(1.0 + (rand() % 100) / 50.0)
{
    setPos(px, py);
    setZValue(6);
}
QRectF NaveEnemiga::boundingRect() const
{
    return QRectF(-38, -30, 78, 46);
}

void NaveEnemiga::paint(QPainter *p, const QStyleOptionGraphicsItem *, QWidget *)
{
    QColor oliva(84, 92, 44);
    QColor olivaOscuro(54, 60, 30);
    QColor metal(36, 38, 34);

    p->setRenderHint(QPainter::Antialiasing);
    p->setPen(QPen(QColor(22, 24, 18), 1));

    QPolygonF cola;
    cola << QPointF(12, -7) << QPointF(34, -9) << QPointF(34, -4) << QPointF(12, 1);
    p->setBrush(oliva);
    p->drawPolygon(cola);
    QPolygonF aleta;
    aleta << QPointF(29, -8) << QPointF(34, -19) << QPointF(38, -19) << QPointF(35, -4);
    p->drawPolygon(aleta);

    QPolygonF cuerpo;
    cuerpo << QPointF(-30, 3) << QPointF(-22, -6) << QPointF(-8, -10) << QPointF(12, -9) << QPointF(17, -3)
           << QPointF(13, 5) << QPointF(-24, 8);
    p->drawPolygon(cuerpo);

    p->setPen(Qt::NoPen);
    p->setBrush(olivaOscuro);
    p->drawEllipse(QRectF(-6, -8, 10, 6));
    p->drawEllipse(QRectF(4, -2, 8, 5));
    p->drawEllipse(QRectF(18, -8, 8, 4));

    p->setPen(QPen(QColor(22, 24, 18), 1));
    p->setBrush(QColor(110, 24, 24));
    QPolygonF cabina;
    cabina << QPointF(-26, 1) << QPointF(-20, -6) << QPointF(-12, -8) << QPointF(-11, 0);
    p->drawPolygon(cabina);

    p->setBrush(metal);
    p->drawRect(QRectF(-4, -14, 9, 5));
    p->drawRect(QRectF(-1, -17, 3, 4));
    p->drawRect(QRectF(-6, 2, 18, 3));
    p->drawRoundedRect(QRectF(-4, 5, 13, 5), 2, 2);
    p->setPen(QPen(metal, 2));
    p->drawLine(QPointF(-25, 6), QPointF(-34, 7));

    dibujarEstrella(p, 23, -4, 4);

    double largo = 36 * fabs(cos(fase * 9));
    if (largo < 4)
        largo = 4;
    p->setPen(QPen(QColor(150, 150, 140, 60), 1));
    p->drawLine(QPointF(-34, -18), QPointF(36, -18));
    p->setPen(QPen(QColor(18, 18, 16), 3));
    p->drawLine(QPointF(1 - largo, -18), QPointF(1 + largo, -18));

    p->save();
    p->translate(35, -11);
    p->rotate(fase * 600);
    p->setPen(QPen(QColor(18, 18, 16), 2));
    p->drawLine(QPointF(-5, 0), QPointF(5, 0));
    p->drawLine(QPointF(0, -5), QPointF(0, 5));
    p->restore();

    barraVida(p, 0, -27, 40, vida, 3);
}

void NaveEnemiga::mover()
{
    fase += 0.035;
    setX(x() - 1.55);
    setY(origenY + sin(fase) * 32);
}
bool NaveEnemiga::listaParaDisparar(double objetivoX, double objetivoY)
{
    recarga -= 0.016;
    double dx = objetivoX - x(), dy = objetivoY - y();
    if (recarga <= 0 && dx < 0 && dx > -520 && dy > -400 && dy < 400) {
        recarga = 2.0 + (rand() % 100) / 100.0;
        return true;
    }
    return false;
}
