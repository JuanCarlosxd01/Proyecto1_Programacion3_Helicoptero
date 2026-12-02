#ifndef MISIL_H
#define MISIL_H

#include <QGraphicsRectItem>

class Misil : public QGraphicsRectItem
{
public:
    Misil();

    void lanzar(double x, double y);
    void mover();
    void setVelocidad(double vx, double vy);
    double getVelocidadX();
    double getVelocidadY();
    bool expirado();

    int ranura;

private:
    friend class VistaJuego;
    double velocidadX;
    double velocidadY;
    double vida;
};

#endif
