#include "pilaeventos.h"

PilaEventos::PilaEventos()
{
    cima = nullptr;
    cantidad = 0;
}

PilaEventos::~PilaEventos()
{
    vaciar();
}

void PilaEventos::apilar(QString texto, int segundo)
{
    NodoEvento *nuevo = new NodoEvento;
    nuevo->texto = texto;
    nuevo->segundo = segundo;
    nuevo->debajo = cima;
    cima = nuevo;
    cantidad++;
}

QString PilaEventos::desapilar()
{
    if (cima == nullptr)
        return "";

    NodoEvento *aux = cima;
    QString texto = aux->texto;
    cima = cima->debajo;
    delete aux;
    cantidad--;
    return texto;
}

NodoEvento *PilaEventos::tope()
{
    return cima;
}

bool PilaEventos::vacia()
{
    return cima == nullptr;
}

int PilaEventos::tamano()
{
    return cantidad;
}

void PilaEventos::vaciar()
{
    while (cima != nullptr) {
        NodoEvento *aux = cima;
        cima = cima->debajo;
        delete aux;
    }
    cantidad = 0;
}
