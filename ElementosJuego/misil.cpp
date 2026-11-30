#include "misil.h"
#include <QBrush>
#include <QPen>
#include <cmath>

Misil::Misil()
{
    ranura = -1;
    velocidadX = -240;
    velocidadY = 0;
    vida = 9;

    setRect(-10, -3, 20, 6);
    setPen(QPen(QColor(26, 26, 32), 1));
    setBrush(QColor(200, 200, 208));
    setZValue(6);
}

void Misil::lanzar(double x, double y)
{
    setPos(x, y);
    velocidadX = -240;
    velocidadY = 0;
    vida = 9;
}

void Misil::mover()
{
    moveBy(velocidadX * 0.016, velocidadY * 0.016);
    setRotation(atan2(velocidadY, velocidadX) * 180 / 3.14159);
    vida = vida - 0.016;
}

void Misil::setVelocidad(double vx, double vy)
{
    velocidadX = vx;
    velocidadY = vy;
}

double Misil::getVelocidadX()
{
    return velocidadX;
}

double Misil::getVelocidadY()
{
    return velocidadY;
}

bool Misil::expirado()
{
    return vida <= 0;
}
