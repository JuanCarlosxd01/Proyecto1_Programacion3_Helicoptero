#ifndef PILAEVENTOS_H
#define PILAEVENTOS_H

#include <QString>

struct NodoEvento
{
    QString texto;
    int segundo;
    NodoEvento *debajo;
};

class PilaEventos
{
public:
    PilaEventos();
    ~PilaEventos();

    void apilar(QString texto, int segundo);
    QString desapilar();
    NodoEvento *tope();
    bool vacia();
    int tamano();
    void vaciar();

private:
    NodoEvento *cima;
    int cantidad;
};

#endif
