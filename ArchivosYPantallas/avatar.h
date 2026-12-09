#ifndef AVATAR_H
#define AVATAR_H

#include <QString>
#include <QRectF>

class QPainter;

const int AVATAR_PINGUINO = 0;
const int AVATAR_ELEFANTE = 1;
const int AVATAR_PERRO = 2;
const int AVATAR_GATO = 3;

class Avatar
{
public:
    static void dibujar(QPainter *p, QRectF area, int tipo);
    static QString nombre(int tipo);

private:
    static void pinguino(QPainter *p);
    static void elefante(QPainter *p);
    static void perro(QPainter *p);
    static void gato(QPainter *p);
    static void invitado(QPainter *p);
};

#endif
