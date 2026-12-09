#ifndef HELICOPTERO_H
#define HELICOPTERO_H

#include <QGraphicsItem>

enum EstadoHelicoptero { VOLANDO, ATERRIZADO, DESTRUIDO };

class Helicoptero : public QGraphicsItem
{
public:
    Helicoptero();

    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

    void setSkin(int valor)
    {
        skin = qBound(0, valor, 3);
        update();
    }
    void animarRotor()
    {
        giroRotor++;
        update();
    }
    void reiniciar(double x, double y, double combustibleInicial);
    void actualizar(double gravedad, double vientoX, double vientoY, double gasto);
    void revisarSuelo(double ySuelo, double tolerancia);
    void rebotar(int dirX, int dirY);
    void recibirDanio(int danio);
    void repostar(double cantidad, double limite);
    void frenarX();
    void frenarY();
    void rebotarTecho();
    void reparar(int cantidad);

    void setSubiendo(bool valor);
    void setDireccion(int valor);
    void setSaludYCombustible(int nuevaSalud, double nuevoCombustible);

    int getEstado();
    int getSalud();
    double getCombustible();
    double getVelocidadX();
    double getVelocidadY();
    double getPatas();

private:
    friend class VistaJuego;
    double velocidadX;
    double velocidadY;
    double angulo;
    double combustible;
    int salud;
    int estado;
    bool subiendo;
    int direccion;
    int giroRotor;
    int skin = 0;
};

#endif
