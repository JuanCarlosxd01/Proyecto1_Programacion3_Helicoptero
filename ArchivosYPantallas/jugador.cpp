#include "jugador.h"

Jugador::Jugador()
{
    nombre = "Piloto";
    nivelMaximo = 1;
    puntosTotales = 0;
    partidas = 0;
}

void Jugador::setNombre(QString nuevoNombre)
{
    nombre = nuevoNombre;
}

void Jugador::setDatos(int nivel, int puntos, int cantidadPartidas)
{
    nivelMaximo = nivel;
    puntosTotales = puntos;
    partidas = cantidadPartidas;
}

void Jugador::registrarPartida(int nivelJugado, bool gano, int puntos)
{
    partidas++;
    puntosTotales = puntosTotales + puntos;
    if (gano && nivelJugado + 1 > nivelMaximo && nivelJugado < 3)
        nivelMaximo = nivelJugado + 1;
}

QString Jugador::getNombre()
{
    return nombre;
}

int Jugador::getNivelMaximo()
{
    return nivelMaximo;
}

int Jugador::getPuntosTotales()
{
    return puntosTotales;
}

int Jugador::getPartidas()
{
    return partidas;
}
