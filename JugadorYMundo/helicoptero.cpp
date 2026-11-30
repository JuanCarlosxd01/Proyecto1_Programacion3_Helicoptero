#include "helicoptero.h"
#include <QPainter>

const double DT = 0.016;
const double EMPUJE = 1150;
const double ACELERACION = 650;
const double ROCE_X = 2.2;
const double ROCE_Y = 1.1;
const double VELOCIDAD_MAX_X = 280;
const double VELOCIDAD_MAX_Y = 430;
const double ALTO_PATAS = 16;

Helicoptero::Helicoptero()
{
    velocidadX = 0;
    velocidadY = 0;
    angulo = 0;
    combustible = 100;
    salud = 100;
    estado = VOLANDO;
    subiendo = false;
    direccion = 0;
    giroRotor = 0;
    setZValue(5);
}

QRectF Helicoptero::boundingRect() const
{
    return QRectF(-44, -18, 84, 36);
}

void Helicoptero::paint(QPainter *painter, const QStyleOptionGraphicsItem *, QWidget *)
{
    QColor cuerpo(59, 53, 98);
    QColor borde(185, 178, 207);
    if (estado == DESTRUIDO) {
        cuerpo = QColor(58, 52, 60);
        borde = QColor(85, 78, 86);
    }

    painter->setPen(QPen(borde, 1));
    painter->setBrush(cuerpo);
    painter->drawRect(-40, -4, 24, 5);
    painter->drawRect(-43, -12, 5, 10);
    painter->drawEllipse(-18, -10, 36, 20);

    painter->setBrush(QColor(143, 184, 216));
    painter->drawEllipse(4, -7, 12, 10);

    painter->setPen(Qt::NoPen);
    painter->setBrush(QColor(255, 107, 44));
    painter->drawRect(-14, 2, 16, 3);

    painter->setPen(QPen(borde, 2));
    painter->drawLine(-10, 10, -12, 16);
    painter->drawLine(10, 10, 12, 16);
    painter->drawLine(-16, 16, 18, 16);
    painter->drawLine(0, -10, 0, -14);

    if (estado != DESTRUIDO) {
        int largo = 34 - (giroRotor % 4) * 9;
        painter->setPen(QPen(QColor(239, 230, 214), 2));
        painter->drawLine(-largo, -14, largo, -14);
    }
}

void Helicoptero::reiniciar(double x, double y, double combustibleInicial)
{
    velocidadX = 0;
    velocidadY = 0;
    angulo = 0;
    combustible = combustibleInicial;
    salud = 100;
    estado = VOLANDO;
    subiendo = false;
    direccion = 0;
    setRotation(0);
    setPos(x, y);
}

void Helicoptero::actualizar(double gravedad, double vientoX, double vientoY, double gasto)
{
    giroRotor++;

    if (estado == DESTRUIDO) {
        velocidadY = velocidadY + gravedad * DT;
        moveBy(0, velocidadY * DT);
        return;
    }

    bool hayEmpuje = subiendo && combustible > 0;

    if (estado == ATERRIZADO) {
        if (!hayEmpuje) {
            update();
            return;
        }
        estado = VOLANDO;
    }

    double aceleracionY = gravedad + vientoY;
    if (hayEmpuje)
        aceleracionY = aceleracionY - EMPUJE;
    double aceleracionX = direccion * ACELERACION + vientoX;

    velocidadX = velocidadX + aceleracionX * DT;
    velocidadY = velocidadY + aceleracionY * DT;

    velocidadX = velocidadX - velocidadX * ROCE_X * DT;
    velocidadY = velocidadY - velocidadY * ROCE_Y * DT;

    if (velocidadX > VELOCIDAD_MAX_X) velocidadX = VELOCIDAD_MAX_X;
    if (velocidadX < -VELOCIDAD_MAX_X) velocidadX = -VELOCIDAD_MAX_X;
    if (velocidadY > VELOCIDAD_MAX_Y) velocidadY = VELOCIDAD_MAX_Y;
    if (velocidadY < -VELOCIDAD_MAX_Y) velocidadY = -VELOCIDAD_MAX_Y;

    moveBy(velocidadX * DT, velocidadY * DT);

    double anguloObjetivo = velocidadX * 0.06 + velocidadY * 0.035;
    if (anguloObjetivo > 24) anguloObjetivo = 24;
    if (anguloObjetivo < -24) anguloObjetivo = -24;
    angulo = angulo + (anguloObjetivo - angulo) * 0.1;
    setRotation(angulo);

    double consumo = 0.5;
    if (subiendo)
        consumo = consumo + 2.0;
    combustible = combustible - consumo * gasto * DT;
    if (combustible < 0)
        combustible = 0;
}

void Helicoptero::revisarSuelo(double ySuelo, double tolerancia)
{
    if (y() + ALTO_PATAS < ySuelo)
        return;

    if (estado == VOLANDO) {
        if (velocidadY > tolerancia) {
            estado = DESTRUIDO;
            salud = 0;
        } else {
            estado = ATERRIZADO;
            angulo = 0;
            setRotation(0);
        }
    }

    velocidadX = 0;
    velocidadY = 0;
    setY(ySuelo - ALTO_PATAS);
}

void Helicoptero::rebotar(int dirX, int dirY)
{
    if (dirX != 0)
        velocidadX = dirX * 150;
    if (dirY != 0)
        velocidadY = dirY * 120;
    moveBy(dirX * 5, dirY * 5);
}

void Helicoptero::recibirDanio(int danio)
{
    if (estado == DESTRUIDO)
        return;
    salud = salud - danio;
    if (salud <= 0) {
        salud = 0;
        estado = DESTRUIDO;
    }
}

void Helicoptero::repostar(double cantidad)
{
    combustible = combustible + cantidad;
    if (combustible > 100)
        combustible = 100;
}

void Helicoptero::reparar(int cantidad)
{
    if (estado == DESTRUIDO)
        return;
    salud = salud + cantidad;
    if (salud > 100)
        salud = 100;
}

void Helicoptero::setSubiendo(bool valor)
{
    subiendo = valor;
}

void Helicoptero::setDireccion(int valor)
{
    direccion = valor;
}

void Helicoptero::setSaludYCombustible(int nuevaSalud, double nuevoCombustible)
{
    salud = nuevaSalud;
    combustible = nuevoCombustible;
}

int Helicoptero::getEstado()
{
    return estado;
}

int Helicoptero::getSalud()
{
    return salud;
}

double Helicoptero::getCombustible()
{
    return combustible;
}

double Helicoptero::getVelocidadX()
{
    return velocidadX;
}

double Helicoptero::getVelocidadY()
{
    return velocidadY;
}

double Helicoptero::getPatas()
{
    return y() + ALTO_PATAS;
}
