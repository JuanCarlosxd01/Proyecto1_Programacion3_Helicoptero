#ifndef PARTICULA_H
#define PARTICULA_H

#include <QGraphicsRectItem>

class Particula : public QGraphicsRectItem
{
public:
    Particula(double vx, double vy, QColor color, double tamano, bool deSangre);

    void mover();
    void pegar();
    bool expirada();
    bool esSangre();
    bool estaPegada();

private:
    double velocidadX;
    double velocidadY;
    double vida;
    bool sangre;
    bool pegada;
};

#endif
