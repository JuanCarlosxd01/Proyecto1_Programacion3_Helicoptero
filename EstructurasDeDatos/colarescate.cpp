#include "colarescate.h"
#include "civil.h"

ColaRescate::ColaRescate()
{
    frente = nullptr;
    ultimo = nullptr;
    cantidad = 0;
}

ColaRescate::~ColaRescate()
{
    vaciar();
}

void ColaRescate::encolar(Civil *civil)
{
    NodoRescate *nuevo = new NodoRescate;
    nuevo->civil = civil;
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

Civil *ColaRescate::desencolar()
{
    if (frente == nullptr)
        return nullptr;

    NodoRescate *aux = frente;
    Civil *civil = aux->civil;
    frente = frente->siguiente;
    if (frente == nullptr)
        ultimo = nullptr;

    delete aux;
    cantidad--;
    return civil;
}

bool ColaRescate::quitar(Civil *civil)
{
    NodoRescate *anterior = nullptr;
    NodoRescate *actual = frente;
    while (actual != nullptr && actual->civil != civil) {
        anterior = actual;
        actual = actual->siguiente;
    }
    if (actual == nullptr)
        return false;

    if (anterior == nullptr)
        frente = actual->siguiente;
    else
        anterior->siguiente = actual->siguiente;
    if (actual == ultimo)
        ultimo = anterior;

    delete actual;
    cantidad--;
    return true;
}

NodoRescate *ColaRescate::primero()
{
    return frente;
}

bool ColaRescate::vacia()
{
    return frente == nullptr;
}

int ColaRescate::tamano()
{
    return cantidad;
}

void ColaRescate::vaciar()
{
    while (frente != nullptr) {
        NodoRescate *aux = frente;
        frente = frente->siguiente;
        delete aux->civil;
        delete aux;
    }
    ultimo = nullptr;
    cantidad = 0;
}
