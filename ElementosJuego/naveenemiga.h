#ifndef NAVEEKEMIGA_H
#define NAVEEKEMIGA_H
#include <QGraphicsItem>
class NaveEnemiga : public QGraphicsItem
{
public:
    NaveEnemiga(double x, double y);
    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;
    void mover();
    bool listaParaDisparar(double objetivoX, double objetivoY);

private:
    friend class VistaJuego;
    double origenY;
    double fase;
    double recarga;
    int vida = 3;
};
#endif
