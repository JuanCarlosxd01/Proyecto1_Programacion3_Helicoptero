#ifndef HUD_H
#define HUD_H

#include <QColor>
#include <QPointF>
#include <QSizeF>
#include <QString>

class QPainter;
class PilaEventos;

struct DatosHUD
{
    QString nivel;
    int salud;
    double combustible;
    double tiempoRestante;
    int rescatados;
    int meta;
    int aBordo;
    int capacidad;
    int puntaje;
    double velocidadVertical;
    double tolerancia;
    bool aterrizado;
    QPointF viento;
    double distanciaRescate;
    double anguloRescate;
    double distanciaAmenaza;
    int bloquesRam;
    int columnasLiberadas;
    int proyectiles;
    QString aviso;
};

class HUD
{
public:
    void dibujar(QPainter *p, const QSizeF &tamano, const DatosHUD &datos, const PilaEventos &bitacora) const;

private:
    void barra(QPainter *p, double x, double y, double ancho, const QString &etiqueta,
               double fraccion, const QColor &color) const;
    void radar(QPainter *p, const QPointF &centro, const DatosHUD &datos) const;
};

#endif
