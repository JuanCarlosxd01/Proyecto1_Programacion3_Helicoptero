#include "colamisiles.h"
#include "misil.h"

ColaMisiles::ColaMisiles()
{
    frente = nullptr;
    ultimo = nullptr;
    cantidad = 0;
}

ColaMisiles::~ColaMisiles()
{
    vaciar();
}

void ColaMisiles::encolar(Misil *misil)
{
    NodoMisil *nuevo = new NodoMisil;
    nuevo->misil = misil;
    nuevo->siguiente = nullptr;

    if (frente == nullptr) {
        frente = nuevo;
        ultimo = nuevo;
    } else {
        ultimo->siguiente = nuevo;
        ultimo = nuevo;
    }
    cantidad++;
}

Misil *ColaMisiles::desencolar()
{
    if (frente == nullptr)
        return nullptr;

    NodoMisil *aux = frente;
    Misil *misil = aux->misil;
    frente = frente->siguiente;
    if (frente == nullptr)
        ultimo = nullptr;

    delete aux;
    cantidad--;
    return misil;
}

bool ColaMisiles::vacia()
{
    return frente == nullptr;
}

int ColaMisiles::tamano()
{
    return cantidad;
}

void ColaMisiles::vaciar()
{
    while (frente != nullptr) {
        NodoMisil *aux = frente;
        frente = frente->siguiente;
        delete aux->misil;
        delete aux;
    }
    ultimo = nullptr;
    cantidad = 0;
}
