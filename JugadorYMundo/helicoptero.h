#ifndef HELICOPTERO_H
#define HELICOPTERO_H

#include <QGraphicsItem>
#include <QPointF>

class Helicoptero : public QGraphicsItem
{
public:
    enum class Estado { Volando, Aterrizado, Destruido };

    Helicoptero();

    QRectF boundingRect() const override;
    QPainterPath shape() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *opcion, QWidget *widget) override;

    void actualizar(double dt, double gravedad, const QPointF &viento);
    Estado revisarSuelo(double ySuelo);
    void reiniciar(const QPointF &posicion);
    void recibirDanio(int cantidad);
    void limitarA(const QRectF &zona);

    void setImpulso(bool activo);
    void setDireccion(int dir);

    QPointF velocidad() const;
    double combustible() const;
    int salud() const;
    Estado estado() const;
    double alturaPatines() const;

    static constexpr double TOLERANCIA_ATERRIZAJE = 170.0;

private:
    QPainterPath construirCuerpo() const;
    void girarSuavemente(double dt);
    void gastarCombustible(double dt);

    static constexpr double ESCALA           = 0.42;
    static constexpr double EMPUJE           = 1150.0;
    static constexpr double ACELERACION_H    = 650.0;
    static constexpr double ARRASTRE_V       = 1.1;
    static constexpr double ARRASTRE_H       = 2.2;
    static constexpr double VEL_MAX_V        = 430.0;
    static constexpr double VEL_MAX_H        = 280.0;
    static constexpr double ANGULO_MAX       = 24.0;
    static constexpr double SUAVIZADO_GIRO   = 6.0;
    static constexpr double GASTO_BASE       = 0.8;
    static constexpr double GASTO_IMPULSO    = 2.6;

    QPointF vel;
    bool impulso;
    int direccion;
    double angulo;
    double tanque;
    int vida;
    Estado estadoActual;
    double tiempoRotor;
};

#endif
