#ifndef PROYECTIL_H
#define PROYECTIL_H

#include <QGraphicsEllipseItem>

class Proyectil : public QGraphicsEllipseItem
{
public:
    Proyectil(double vx, double vy, bool delJugador);

    void mover();
    bool expirado();
    bool esDelJugador();

private:
    friend class VistaJuego;
    double velocidadX;
    double velocidadY;
    double vida;
    bool jugador;
};

#endif
