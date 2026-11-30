#ifndef LISTAPROYECTILES_H
#define LISTAPROYECTILES_H

class Proyectil;

struct NodoProyectil
{
    Proyectil *proyectil;
    NodoProyectil *siguiente;
};

class ListaProyectiles
{
public:
    ListaProyectiles();
    ~ListaProyectiles();

    void insertar(Proyectil *proyectil);
    NodoProyectil *eliminar(NodoProyectil *anterior, NodoProyectil *actual);
    NodoProyectil *primero();
    int tamano();
    void vaciar();

private:
    NodoProyectil *cabeza;
    int cantidad;
};

#endif
