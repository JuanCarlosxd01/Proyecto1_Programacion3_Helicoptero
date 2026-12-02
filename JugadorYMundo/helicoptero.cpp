#include "helicoptero.h"
#include <QPainter>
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
    return QRectF(-48, -20, 90, 39);
}

void Helicoptero::paint(QPainter *painter, const QStyleOptionGraphicsItem *, QWidget *)
{
    QColor cuerpo = EstiloVisual::colorSkin(skin);
    QColor borde("#c7e0e9");
    painter->setRenderHint(QPainter::Antialiasing);
    if (estado == DESTRUIDO) {
        cuerpo = QColor(58, 52, 60);
        borde = QColor(85, 78, 86);
    }

    painter->setPen(QPen(borde, 1));
    painter->setBrush(cuerpo);
    QLinearGradient metal(0,-12,0,12);
    metal.setColorAt(0,cuerpo.lighter(150)); metal.setColorAt(.45,cuerpo); metal.setColorAt(1,cuerpo.darker(180));
    painter->setBrush(metal); QPainterPath cola;
    cola.moveTo(-15,-5); cola.lineTo(-39,-8); cola.lineTo(-45,-13); cola.lineTo(-42,3); cola.lineTo(-15,6); cola.closeSubpath(); painter->drawPath(cola);
    QPainterPath fuselaje; fuselaje.moveTo(-20,4); fuselaje.cubicTo(-24,-9,-8,-13,4,-12); fuselaje.cubicTo(23,-12,30,-2,25,7); fuselaje.cubicTo(20,12,-10,13,-20,4); fuselaje.closeSubpath(); painter->drawPath(fuselaje);
    QLinearGradient cristal(0,-9,12,8); cristal.setColorAt(0,QColor("#b9edff")); cristal.setColorAt(1,QColor("#163951")); painter->setBrush(cristal);
    painter->drawRoundedRect(QRectF(3,-9,17,12),4,4);
    painter->drawRoundedRect(QRectF(-12,-8,11,9),2,2);
    painter->setPen(QPen(QColor("#163242"),1)); painter->drawLine(9,-8,12,3);
    painter->setPen(Qt::NoPen); painter->setBrush(QColor("#f7f7ef")); painter->drawRect(-13,5,12,2);
    painter->drawRect(-8,2,2,8);
    painter->setBrush(QColor("#72ffd3")); painter->drawEllipse(QPointF(23,6),2,2);

    painter->setPen(Qt::NoPen);
    painter->setBrush(cuerpo.lighter(130));
    painter->drawRect(-14, 2, 16, 3);

    painter->setPen(QPen(borde, 2));
    painter->drawLine(-10, 10, -12, 16);
    painter->drawLine(10, 10, 12, 16);
    painter->drawLine(-16, 16, 18, 16);
    painter->drawLine(0, -10, 0, -14);

    if (estado != DESTRUIDO) {
        // Rotor principal con desenfoque visual y giro continuo.
        painter->save();
        painter->translate(0, -14);
        painter->rotate(giroRotor * 18.0);
        painter->setPen(QPen(QColor(239, 230, 214, 210), 2));
        painter->drawLine(-35, 0, 35, 0);
        painter->setPen(QPen(QColor(185, 178, 207, 105), 1));
        painter->drawLine(-28, -3, 28, -3);
        painter->drawLine(-28, 3, 28, 3);
        painter->restore();

        // Rotor de cola animado.
        painter->save();
        painter->translate(-42, -8);
        painter->rotate(giroRotor * 45.0);
        painter->setPen(QPen(QColor(239, 230, 214), 1.5));
        painter->drawLine(-5, 0, 5, 0);
        painter->drawLine(0, -5, 0, 5);
        painter->restore();

        if (salud < 40 && (giroRotor % 6) < 3) {
            painter->setPen(Qt::NoPen);
            painter->setBrush(QColor(255, 105, 35, 190));
            painter->drawEllipse(-22, -18, 9, 8);
            painter->setBrush(QColor(255, 205, 65, 210));
            painter->drawEllipse(-20, -16, 5, 5);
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
