#include "terreno.h"
#include <QPainter>
#include <cstdlib>
#include <cmath>

Terreno::Terreno(Nivel *nivelActual)
{
    nivel = nivelActual;
    primeraColumna = 0;
    liberadas = 0;
    altoSuelo = 4;
    estructura = 'L';
    anchoEstructura = 16;
    columnaActual = 0;
    altoEdificio = 0;
    posPatron = 0;
    hayZona = false;
    zonaTipo = ZONA_DRON;
    zonaX = 0;
    zonaY = 0;
    zonaAncho = 0;
    zonaCiviles = 0;
    setZValue(1);

    mapa = new int*[COLUMNAS];
    for (int i = 0; i < COLUMNAS; i++) {
        mapa[i] = new int[FILAS];
        generarColumna(i, mapa[i]);
    }
}

Terreno::~Terreno()
{
    for (int i = 0; i < COLUMNAS; i++)
        delete[] mapa[i];
    delete[] mapa;
}

void Terreno::avanzar(double camaraX)
{
    int objetivo = (int)(camaraX / TAM_BLOQUE) - 2;
    if (objetivo <= primeraColumna)
        return;

    prepareGeometryChange();
    while (primeraColumna < objetivo) {
        int posicion = primeraColumna % COLUMNAS;
        delete[] mapa[posicion];
        mapa[posicion] = new int[FILAS];
        generarColumna(primeraColumna + COLUMNAS, mapa[posicion]);
        primeraColumna++;
        liberadas++;
    }
}

void Terreno::empezarEstructura(int indice)
{
    estructura = nivel->patron[posPatron % nivel->patron.length()].toLatin1();
    posPatron++;
    columnaActual = 0;
    altoEdificio = 0;
    zonaAncho = 0;
    zonaCiviles = 0;

    int filaSuelo = FILAS - altoSuelo;
    double x = indice * TAM_BLOQUE;

    if (estructura == 'R') {
        anchoEstructura = 6;
        altoEdificio = 4 + rand() % 6;
        hayZona = true;
        zonaTipo = ZONA_RESCATE;
        zonaX = x;
        zonaY = (filaSuelo - altoEdificio) * TAM_BLOQUE;
        zonaAncho = anchoEstructura * TAM_BLOQUE;
        zonaCiviles = 2 + rand() % 3;
    } else if (estructura == 'E') {
        anchoEstructura = 4 + rand() % 2;
        altoEdificio = 8 + rand() % 6;
        if (altoEdificio > filaSuelo - 6)
            altoEdificio = filaSuelo - 6;
        if (rand() % 100 < nivel->probabilidadTorretaTecho) {
            hayZona = true;
            zonaTipo = ZONA_TORRETA;
            zonaX = x + anchoEstructura * TAM_BLOQUE / 2;
            zonaY = (filaSuelo - altoEdificio) * TAM_BLOQUE;
        }
    } else if (estructura == 'T') {
        anchoEstructura = 4;
        hayZona = true;
        zonaTipo = ZONA_TORRETA;
        zonaX = x + 2 * TAM_BLOQUE;
        zonaY = filaSuelo * TAM_BLOQUE;
    } else if (estructura == 'B') {
        anchoEstructura = 8;
        altoEdificio = 1;
        hayZona = true;
        zonaTipo = ZONA_BASE;
        zonaX = x;
        zonaY = (filaSuelo - 1) * TAM_BLOQUE;
        zonaAncho = anchoEstructura * TAM_BLOQUE;
    } else if (estructura == 'F') {
        anchoEstructura = 5;
        altoEdificio = 3;
        hayZona = true;
        zonaTipo = ZONA_COMBUSTIBLE;
        zonaX = x;
        zonaY = (filaSuelo - 3) * TAM_BLOQUE;
        zonaAncho = anchoEstructura * TAM_BLOQUE;
    } else if (estructura == 'O') {
        anchoEstructura = 7;
        hayZona = true;
        zonaTipo = ZONA_DRON;
        zonaX = x + 3 * TAM_BLOQUE;
        zonaY = filaSuelo * TAM_BLOQUE;
    } else {
        estructura = 'L';
        anchoEstructura = 4 + rand() % 5;
    }
}

void Terreno::generarColumna(int indice, int *columna)
{
    if (columnaActual >= anchoEstructura)
        empezarEstructura(indice);

    if (estructura == 'L' && indice > 16 && rand() % 3 == 0) {
        if (rand() % 2 == 0)
            altoSuelo--;
        else
            altoSuelo++;
        if (altoSuelo < 3)
            altoSuelo = 3;
        if (altoSuelo > 6)
            altoSuelo = 6;
    }

    int filaSuelo = FILAS - altoSuelo;
    int filaTecho = filaSuelo - altoEdificio;

    for (int fila = 0; fila < FILAS; fila++) {
        if (fila > filaSuelo)
            columna[fila] = ROCA;
        else if (fila == filaSuelo)
            columna[fila] = SUELO;
        else if (altoEdificio > 0 && fila == filaTecho)
            columna[fila] = AZOTEA;
        else if (altoEdificio > 0 && fila > filaTecho)
            columna[fila] = EDIFICIO;
        else
            columna[fila] = AIRE;
    }

    columnaActual++;
}

bool Terreno::tomarZona(int &tipo, double &x, double &y, double &ancho, int &civiles)
{
    if (!hayZona)
        return false;
    tipo = zonaTipo;
    x = zonaX;
    y = zonaY;
    ancho = zonaAncho;
    civiles = zonaCiviles;
    hayZona = false;
    return true;
}

bool Terreno::esSolido(double x, double y)
{
    int columna = (int)floor(x / TAM_BLOQUE);
    int fila = (int)floor(y / TAM_BLOQUE);

    if (fila >= FILAS)
        return true;
    if (fila < 0)
        return false;
    if (columna < primeraColumna || columna >= primeraColumna + COLUMNAS)
        return false;

    return mapa[columna % COLUMNAS][fila] != AIRE;
}

double Terreno::alturaSuelo(double x)
{
    int columna = (int)floor(x / TAM_BLOQUE);
    if (columna < primeraColumna || columna >= primeraColumna + COLUMNAS)
        return FILAS * TAM_BLOQUE;

    for (int fila = 0; fila < FILAS; fila++) {
        if (mapa[columna % COLUMNAS][fila] != AIRE)
            return fila * TAM_BLOQUE;
    }
    return FILAS * TAM_BLOQUE;
}

int Terreno::getBloques()
{
    return COLUMNAS * FILAS;
}

int Terreno::getLiberadas()
{
    return liberadas;
}

QRectF Terreno::boundingRect() const
{
    return QRectF(primeraColumna * TAM_BLOQUE, 0, COLUMNAS * TAM_BLOQUE, FILAS * TAM_BLOQUE);
}

void Terreno::paint(QPainter *painter, const QStyleOptionGraphicsItem *, QWidget *)
{
    QColor ventanaLuz(255, 200, 97);
    QColor ventanaOscura = nivel->colorEdificio.darker(150);

    for (int c = primeraColumna; c < primeraColumna + COLUMNAS; c++) {
        int *columna = mapa[c % COLUMNAS];
        int x = c * TAM_BLOQUE;

        for (int fila = 0; fila < FILAS; fila++) {
            int y = fila * TAM_BLOQUE;
            int tipo = columna[fila];

            if (tipo == SUELO) {
                painter->fillRect(x, y, TAM_BLOQUE, TAM_BLOQUE, nivel->colorSuelo.lighter(140));
            } else if (tipo == ROCA) {
                painter->fillRect(x, y, TAM_BLOQUE, TAM_BLOQUE, nivel->colorSuelo);
            } else if (tipo == EDIFICIO) {
                painter->fillRect(x, y, TAM_BLOQUE, TAM_BLOQUE, nivel->colorEdificio);
                if ((c + fila) % 3 != 0) {
                    QColor color = ventanaOscura;
                    if ((c * 7 + fila * 3) % 5 == 0)
                        color = ventanaLuz;
                    painter->fillRect(x + 6, y + 5, 8, 10, color);
                }
            } else if (tipo == AZOTEA) {
                painter->fillRect(x, y, TAM_BLOQUE, TAM_BLOQUE, nivel->colorEdificio.lighter(130));
            }
        }
    }
}
