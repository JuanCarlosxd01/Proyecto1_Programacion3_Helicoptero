#include "nivel.h"

Nivel::Nivel()
{
    cargar(1);
}

void Nivel::cargar(int numeroNivel)
{
    if (numeroNivel < 1)
        numeroNivel = 1;
    if (numeroNivel > 3)
        numeroNivel = 3;
    numero = numeroNivel;

    gravedad = 520;
    vientoX = 0;
    vientoY = 0;
    turbulencia = 0;
    combustibleInicial = 100;
    gastoCombustible = 1.0;
    toleranciaAterrizaje = 170;
    hayMisiles = false;
    misilesPorOleada = 0;
    intervaloOleada = 0;

    if (numero == 1) {
        nombre = "Zona Urbana Sitiada";
        historia = "La ciudad quedó atrapada entre dos frentes. Aterriza en las azoteas, "
                   "recoge a los civiles y llévalos a la base de evacuación.";
        patron = "LRLTLBLFLOLELRLTLOLBLF";
        metaCiviles = 5;
        tiempoLimite = 140;
        cadenciaTorreta = 1.5;
        velocidadBala = 280;
        danioBala = 8;
        balasIniciales = 60;
        minasPorZona = 5;
        danioMina = 20;
        probabilidadTorretaTecho = 60;
        colorCielo = QColor(16, 20, 43);
        colorHorizonte = QColor(74, 45, 74);
        colorSuelo = QColor(34, 29, 54);
        colorEdificio = QColor(46, 41, 79);
    } else if (numero == 2) {
        nombre = "Valle de Conflicto";
        historia = "Un viento constante baja por el valle y te empuja hacia los obstáculos. "
                   "El combustible no alcanza: reposta en las estaciones del camino.";
        patron = "LRLFLTLOLBLFLELTRLOLBLFLTLRLOLELBLF";
        metaCiviles = 10;
        tiempoLimite = 200;
        vientoX = 125;
        vientoY = 30;
        combustibleInicial = 60;
        gastoCombustible = 1.35;
        cadenciaTorreta = 1.0;
        velocidadBala = 320;
        danioBala = 11;
        balasIniciales = 90;
        minasPorZona = 6;
        danioMina = 25;
        probabilidadTorretaTecho = 75;
        colorCielo = QColor(18, 29, 44);
        colorHorizonte = QColor(90, 58, 52);
        colorSuelo = QColor(31, 42, 42);
        colorEdificio = QColor(52, 51, 69);
    } else {
        nombre = "Base Enemiga bajo Tormenta";
        historia = "La tormenta cubre la base enemiga. Turbulencias, artillería pesada y "
                   "misiles guiados. Cualquier aterrizaje brusco es fatal.";
        patron = "LRLFLOTBLFLELTRLOLBLTLOLRLFLTLELB";
        metaCiviles = 15;
        tiempoLimite = 260;
        gravedad = 560;
        vientoX = -40;
        turbulencia = 290;
        combustibleInicial = 80;
        gastoCombustible = 1.3;
        toleranciaAterrizaje = 95;
        cadenciaTorreta = 0.7;
        velocidadBala = 380;
        danioBala = 12;
        balasIniciales = -1;
        minasPorZona = 7;
        danioMina = 30;
        probabilidadTorretaTecho = 90;
        hayMisiles = true;
        misilesPorOleada = 4;
        intervaloOleada = 11;
        colorCielo = QColor(10, 13, 22);
        colorHorizonte = QColor(35, 42, 54);
        colorSuelo = QColor(23, 25, 34);
        colorEdificio = QColor(38, 42, 56);
    }
}
