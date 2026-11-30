#ifndef COLAMISILES_H
#define COLAMISILES_H

class Misil;

struct NodoMisil
{
    Misil *misil;
    NodoMisil *siguiente;
};

class ColaMisiles
{
public:
    ColaMisiles();
    ~ColaMisiles();

    void encolar(Misil *misil);
    Misil *desencolar();
    bool vacia();
    int tamano();
    void vaciar();

private:
    NodoMisil *frente;
    NodoMisil *ultimo;
    int cantidad;
};

#endif
