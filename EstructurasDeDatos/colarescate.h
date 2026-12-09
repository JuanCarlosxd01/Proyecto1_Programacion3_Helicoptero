#ifndef COLARESCATE_H
#define COLARESCATE_H

class Civil;

struct NodoRescate
{
    Civil *civil;
    NodoRescate *siguiente;
};

class ColaRescate
{
public:
    ColaRescate();
    ~ColaRescate();

    void encolar(Civil *civil);
    Civil *desencolar();
    bool quitar(Civil *civil);
    NodoRescate *primero();
    bool vacia();
    int tamano();
    void vaciar();

private:
    NodoRescate *frente;
    NodoRescate *ultimo;
    int cantidad;
};

#endif
