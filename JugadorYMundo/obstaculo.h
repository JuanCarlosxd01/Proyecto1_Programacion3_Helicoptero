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
    void perseguir(double objetivoX, double objetivoY);
    void activarCuenta();
    bool cuentaTerminada();
    bool esDron();
    bool esMinaDeTiempo();

private:
    friend class VistaJuego;
    int variante = 0;
    double centro;
    double amplitud;
    double tiempo;
    bool persiguiendo = false;
    int vida = 2;
    bool cuentaActiva = false;
    double cuenta = 3.0;
};

#endif
