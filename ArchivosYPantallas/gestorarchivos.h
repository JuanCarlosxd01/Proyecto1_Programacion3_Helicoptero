#ifndef GESTORARCHIVOS_H
#define GESTORARCHIVOS_H

#include <QString>
#include <string>
#include "jugador.h"

const int MAX_REGISTROS = 100;

struct Registro
{
    QString nombre;
    int nivel;
    int puntos;
    int segundos;
};

class GestorArchivos
{
public:
    Jugador cargarJugador(QString nombre);
    void guardarJugador(Jugador jugador);

    void agregarRecord(QString nombre, int nivel, int puntos, int segundos, bool libre = false);
    int leerRecords(Registro registros[], int maximo, bool libre = false);

    void guardarPartida(QString nombre, int nivel, int rescatados, int salud, double combustible, int tiempo,
                        int puntos);
    bool cargarPartida(QString nombre, int &nivel, int &rescatados, int &salud, double &combustible,
                       int &tiempo, int &puntos);
    void borrarPartida(QString nombre);
    void borrarTodo();
    void borrarPartidasGuardadas();

private:
    std::string convertir(QString nombre);
};

#endif
