#include "proyectil.h"
#include <QBrush>
#include <QPen>

Proyectil::Proyectil(double vx, double vy, bool delJugador)
{
    velocidadX = vx;
    velocidadY = vy;
    jugador = delJugador;
    vida = 2.2;

    setRect(-3, -3, 6, 6);
    setPen(Qt::NoPen);
    if (jugador)
        setBrush(QColor(255, 200, 97));
    else
        setBrush(QColor(255, 90, 78));
    setZValue(5);
}

void Proyectil::mover()
{
    moveBy(velocidadX * 0.016, velocidadY * 0.016);
    vida = vida - 0.016;
}

bool Proyectil::expirado()
{
    return vida <= 0;
}

bool Proyectil::esDelJugador()
{
    return jugador;
}
