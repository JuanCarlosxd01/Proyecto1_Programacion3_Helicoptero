#ifndef JUGADOR_H
#define JUGADOR_H

#include <QString>

class Jugador
{
public:
    Jugador();

    void setNombre(QString nuevoNombre);
    void setDatos(int nivel, int puntos, int partidas);
    void registrarPartida(int nivelJugado, bool gano, int puntos);

    QString getNombre();
    int getNivelMaximo();
    int getPuntosTotales();
    int getPartidas();

private:
    QString nombre;
    int nivelMaximo;
    int puntosTotales;
    int partidas;
};

#endif
