#ifndef NIVEL_H
#define NIVEL_H

#include <QColor>
#include <QString>

class Nivel
{
public:
    Nivel();
    void cargar(int numeroNivel);

    int numero;
    QString nombre;
    QString historia;
    QString patron;

    int metaCiviles;
    int tiempoLimite;
    double gravedad;
    double vientoX;
    double vientoY;
    double turbulencia;
    double combustibleInicial;
    double gastoCombustible;
    double toleranciaAterrizaje;
    double cadenciaTorreta;
    double velocidadBala;
    int danioBala;
    int minasPorZona;
    int danioMina;
    int probabilidadTorretaTecho;
    bool hayMisiles;
    int misilesPorOleada;
    double intervaloOleada;
    int balasIniciales;

    QColor colorCielo;
    QColor colorHorizonte;
    QColor colorSuelo;
    QColor colorEdificio;
};

#endif
