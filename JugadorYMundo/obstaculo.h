#ifndef OBSTACULO_H
#define OBSTACULO_H

#include <QGraphicsItem>

class Obstaculo : public QGraphicsItem
{
public:
    Obstaculo(double centroY, double amplitud);

    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

    void mover();

private:
    friend class VistaJuego;
    int variante = 0;
    double centro;
    double amplitud;
    double tiempo;
};

#endif
