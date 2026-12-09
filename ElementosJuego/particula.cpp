#include "particula.h"
#include <QBrush>
#include <QPen>

Particula::Particula(double vx, double vy, QColor color, double tamano, bool deSangre)
{
    velocidadX = vx;
    velocidadY = vy;
    sangre = deSangre;
    pegada = false;
    vida = 0.9;
    if (sangre)
        vida = 1.4;

    setRect(-tamano / 2, -tamano / 2, tamano, tamano);
    setPen(Qt::NoPen);
    setBrush(color);
    setZValue(7);
}

void Particula::mover()
{
    vida = vida - 0.016;
    if (vida < 0.4)
        setOpacity(vida / 0.4);
    if (pegada)
        return;

    velocidadY = velocidadY + 520 * 0.016;
    moveBy(velocidadX * 0.016, velocidadY * 0.016);
}

void Particula::pegar()
{
    pegada = true;
    velocidadX = 0;
    velocidadY = 0;
    vida = 3.5;
    setZValue(3);
}

bool Particula::expirada()
{
    return vida <= 0;
}

bool Particula::esSangre()
{
    return sangre;
}

bool Particula::estaPegada()
{
    return pegada;
}
