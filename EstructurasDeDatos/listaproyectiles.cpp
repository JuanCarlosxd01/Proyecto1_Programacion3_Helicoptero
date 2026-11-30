#include "listaproyectiles.h"
#include "proyectil.h"

ListaProyectiles::ListaProyectiles()
{
    cabeza = nullptr;
    cantidad = 0;
}

ListaProyectiles::~ListaProyectiles()
{
    vaciar();
}

void ListaProyectiles::insertar(Proyectil *proyectil)
{
    NodoProyectil *nuevo = new NodoProyectil;
    nuevo->proyectil = proyectil;
    nuevo->siguiente = cabeza;
    cabeza = nuevo;
    cantidad++;
}

NodoProyectil *ListaProyectiles::eliminar(NodoProyectil *anterior, NodoProyectil *actual)
{
    NodoProyectil *siguiente = actual->siguiente;

    if (anterior == nullptr)
        cabeza = siguiente;
    else
        anterior->siguiente = siguiente;

    delete actual->proyectil;
    delete actual;
    cantidad--;
    return siguiente;
}

NodoProyectil *ListaProyectiles::primero()
{
    return cabeza;
}

int ListaProyectiles::tamano()
{
    return cantidad;
}

void ListaProyectiles::vaciar()
{
    while (cabeza != nullptr) {
        NodoProyectil *aux = cabeza;
        cabeza = cabeza->siguiente;
        delete aux->proyectil;
        delete aux;
    }
    cantidad = 0;
}
