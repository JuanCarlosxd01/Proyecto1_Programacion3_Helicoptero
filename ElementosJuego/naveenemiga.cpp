#include "naveenemiga.h"
#include <QPainter>
#include <QPolygonF>
#include <cmath>
#include <cstdlib>
NaveEnemiga::NaveEnemiga(double px, double py) : origenY(py), fase((rand()%100)/20.0), recarga(1.0 + (rand()%100)/50.0)
{
    setPos(px,py); setZValue(6);
}
QRectF NaveEnemiga::boundingRect() const { return QRectF(-30,-15,60,30); }
void NaveEnemiga::paint(QPainter *p, const QStyleOptionGraphicsItem *, QWidget *)
{
    p->setPen(QPen(QColor(20,22,32),2)); p->setBrush(QColor(135,55,54));
    QPolygonF ala; ala << QPointF(-5,0) << QPointF(-22,-14) << QPointF(9,-7) << QPointF(20,0) << QPointF(9,7) << QPointF(-22,14);
    p->drawPolygon(ala); p->setBrush(QColor(185,190,198)); p->drawEllipse(-8,-5,18,10);
    p->setBrush(QColor(255,90,65)); p->drawEllipse(17,-3,6,6);
    p->setPen(QPen(QColor(255,160,90),2)); p->drawLine(-24,0,-30,0);
}
void NaveEnemiga::mover()
{
    fase += 0.035; setX(x()-1.55); setY(origenY + sin(fase)*32);
}
bool NaveEnemiga::listaParaDisparar(double objetivoX, double objetivoY)
{
    recarga -= 0.016;
    double dx=objetivoX-x(), dy=objetivoY-y();
    if (recarga<=0 && dx<0 && dx>-520 && dy>-400 && dy<400) { recarga=2.0+(rand()%100)/100.0; return true; }
    return false;
}
