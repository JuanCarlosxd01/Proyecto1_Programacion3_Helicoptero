#ifndef ENEMIGO_H
#define ENEMIGO_H

#include <QGraphicsItem>

class Enemigo : public QGraphicsItem
{
public:
    Enemigo(double cadenciaDisparo);

    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

    bool listoParaDisparar(double objetivoX, double objetivoY);
    void recibirImpacto();
    bool destruido();

private:
    friend class VistaJuego;
    double cadencia;
    double recarga;
    int vida;
    double canonX;
    double canonY;
};

#endif
