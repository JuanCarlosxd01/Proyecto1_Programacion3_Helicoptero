#ifndef TERRENO_H
#define TERRENO_H

#include <QGraphicsItem>
#include "nivel.h"

const int TAM_BLOQUE = 20;
const int FILAS = 28;
const int COLUMNAS = 120;

enum TipoBloque { AIRE, SUELO, ROCA, EDIFICIO, AZOTEA };
enum TipoZona { ZONA_RESCATE, ZONA_BASE, ZONA_COMBUSTIBLE, ZONA_TORRETA, ZONA_DRON };

class Terreno : public QGraphicsItem
{
public:
    Terreno(Nivel *nivelActual);
    ~Terreno();

    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

    void avanzar(double camaraX);
    bool esSolido(double x, double y);
    double alturaSuelo(double x);
    bool tomarZona(int &tipo, double &x, double &y, double &ancho, int &civiles);

    int getBloques();
    int getLiberadas();

private:
    void generarColumna(int indice, int *columna);
    void empezarEstructura(int indice);

    int **mapa;
    int primeraColumna;
    int liberadas;
    Nivel *nivel;

    int altoSuelo;
    char estructura;
    int anchoEstructura;
    int columnaActual;
    int altoEdificio;
    int posPatron;

    friend class VistaJuego;
    struct ZonaPendiente
    {
        int tipo;
        double x, y, ancho;
        int civiles;
    };
    ZonaPendiente pendientes[COLUMNAS];
    int inicioPendiente = 0;
    int cantidadPendiente = 0;
    bool hayZona;
    int zonaTipo;
    double zonaX;
    double zonaY;
    double zonaAncho;
    int zonaCiviles;
};

#endif
