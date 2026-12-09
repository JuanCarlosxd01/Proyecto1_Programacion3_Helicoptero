#ifndef PLATAFORMA_H
#define PLATAFORMA_H

#include <QGraphicsItem>
#include "colarescate.h"

class Plataforma : public QGraphicsItem
{
public:
    Plataforma(int tipoZona, double ancho);
    ~Plataforma();

    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

    void agregarCivil(Civil *civil);
    Civil *subirCivil();
    Civil *civilTocado(QGraphicsItem *bala);
    void quitarCivil(Civil *civil);
    int civilesEsperando();
    void animar();
    bool estaEncima(double x, double patas);

    int getTipo();
    double getAncho();

    bool visitada;
    bool conBengalas;

private:
    friend class VistaJuego;
    void ordenarCiviles();

    int tipo;
    double anchoZona;
    ColaRescate esperando;
    int parpadeo;
};

#endif
