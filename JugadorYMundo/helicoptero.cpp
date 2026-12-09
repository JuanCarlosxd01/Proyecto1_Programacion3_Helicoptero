#include "helicoptero.h"
#include <QPainter>
#include <cmath>
#include "estilovisual.h"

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
    return QRectF(-52, -24, 98, 44);
}

void Helicoptero::paint(QPainter *painter, const QStyleOptionGraphicsItem *, QWidget *)
{
    QColor cuerpo(28, 30, 34);
    QColor detalle(52, 56, 62);
    QColor borde(78, 84, 92);
    QColor vidrio(70, 96, 112);
    QColor franja = EstiloVisual::colorSkin(skin);
    if (estado == DESTRUIDO) {
        cuerpo = QColor(45, 40, 40);
        detalle = QColor(60, 54, 54);
        vidrio = QColor(40, 40, 44);
        franja = QColor(70, 60, 60);
    }

    painter->setRenderHint(QPainter::Antialiasing);
    painter->setPen(QPen(borde, 1));

    QPolygonF cola;
    cola << QPointF(-14, -5) << QPointF(-44, -7) << QPointF(-44, -2) << QPointF(-14, 3);
    painter->setBrush(cuerpo);
    painter->drawPolygon(cola);

    QPolygonF aleta;
    aleta << QPointF(-36, -6) << QPointF(-45, -18) << QPointF(-41, -18) << QPointF(-31, -6);
    painter->drawPolygon(aleta);
    painter->drawRect(QRectF(-41, -2, 9, 2));

    QPolygonF fuselaje;
    fuselaje << QPointF(-16, -6) << QPointF(-6, -11) << QPointF(14, -11) << QPointF(30, -4) << QPointF(35, 2)
             << QPointF(28, 7) << QPointF(-14, 7);
    painter->drawPolygon(fuselaje);

    QPolygonF cabina;
    cabina << QPointF(2, -10) << QPointF(8, -16) << QPointF(17, -16) << QPointF(27, -5) << QPointF(2, -5);
    painter->setBrush(vidrio);
    painter->drawPolygon(cabina);
    painter->drawLine(QPointF(13, -16), QPointF(13, -5));

    painter->setBrush(detalle);
    painter->drawRect(QRectF(-10, -15, 12, 5));
    painter->drawRect(QRectF(-1, -20, 3, 5));
    painter->drawRect(QRectF(-6, 0, 16, 3));
    painter->drawRoundedRect(QRectF(-4, 3, 12, 5), 2, 2);

    painter->drawEllipse(QPointF(31, 7), 3, 3);
    painter->setPen(QPen(detalle, 2));
    painter->drawLine(QPointF(32, 8), QPointF(41, 8));

    painter->setPen(Qt::NoPen);
    painter->setBrush(franja);
    painter->drawRect(QRectF(-28, -4, 12, 2));

    painter->setPen(QPen(borde, 2));
    painter->drawLine(QPointF(-6, 7), QPointF(-8, 13));
    painter->drawLine(QPointF(20, 7), QPointF(21, 13));
    painter->setBrush(detalle);
    painter->drawEllipse(QPointF(-8, 14), 2, 2);
    painter->drawEllipse(QPointF(21, 14), 2, 2);

    if (estado != DESTRUIDO) {
        double largo = 40 * fabs(cos(giroRotor * 0.35));
        if (largo < 4)
            largo = 4;
        painter->setPen(QPen(QColor(150, 156, 165, 60), 1));
        painter->drawLine(QPointF(-38, -21), QPointF(42, -21));
        painter->setPen(QPen(QColor(15, 15, 18), 3));
        painter->drawLine(QPointF(2 - largo, -21), QPointF(2 + largo, -21));

        painter->save();
        painter->translate(-43, -12);
        painter->rotate(giroRotor * 40.0);
        painter->setPen(QPen(QColor(15, 15, 18), 2));
        painter->drawLine(QPointF(-6, 0), QPointF(6, 0));
        painter->drawLine(QPointF(0, -6), QPointF(0, 6));
        painter->restore();

        if (salud < 40 && (giroRotor % 6) < 3) {
            painter->setPen(Qt::NoPen);
            painter->setBrush(QColor(255, 105, 35, 190));
            painter->drawEllipse(QRectF(-12, -19, 9, 8));
            painter->setBrush(QColor(255, 205, 65, 210));
            painter->drawEllipse(QRectF(-10, -17, 5, 5));
        }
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
    update();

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

    if (velocidadX > VELOCIDAD_MAX_X)
        velocidadX = VELOCIDAD_MAX_X;
    if (velocidadX < -VELOCIDAD_MAX_X)
        velocidadX = -VELOCIDAD_MAX_X;
    if (velocidadY > VELOCIDAD_MAX_Y)
        velocidadY = VELOCIDAD_MAX_Y;
    if (velocidadY < -VELOCIDAD_MAX_Y)
        velocidadY = -VELOCIDAD_MAX_Y;

    moveBy(velocidadX * DT, velocidadY * DT);

    double anguloObjetivo = velocidadX * 0.06 + velocidadY * 0.035;
    if (anguloObjetivo > 24)
        anguloObjetivo = 24;
    if (anguloObjetivo < -24)
        anguloObjetivo = -24;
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

void Helicoptero::repostar(double cantidad, double limite)
{
    combustible = combustible + cantidad;
    if (combustible > limite)
        combustible = limite;
}

void Helicoptero::frenarX()
{
    velocidadX = 0;
}

void Helicoptero::frenarY()
{
    velocidadY = 0;
}

void Helicoptero::rebotarTecho()
{
    velocidadY = 220;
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
