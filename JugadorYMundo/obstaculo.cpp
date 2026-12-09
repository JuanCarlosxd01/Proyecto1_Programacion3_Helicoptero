#include "obstaculo.h"
#include "estrella.h"
#include "iconos.h"
#include <QPainter>
#include <cmath>
#include <cstdlib>

Obstaculo::Obstaculo(double centroY, double amplitudMovimiento)
{
    centro = centroY;
    amplitud = amplitudMovimiento;
    tiempo = rand() % 100;
    setZValue(4);
    setY(centro);
}

QRectF Obstaculo::boundingRect() const
{
    return QRectF(-20, -20, 40, 40);
}

void Obstaculo::paint(QPainter *painter, const QStyleOptionGraphicsItem *, QWidget *)
{
    painter->setRenderHint(QPainter::Antialiasing);
    bool encendida = ((int)(tiempo * 4)) % 2 == 0;

    if (variante == 2) {
        painter->setPen(QPen(QColor(30, 26, 10), 2));
        painter->setBrush(cuentaActiva && encendida ? QColor(255, 200, 40) : QColor(190, 150, 30));
        painter->drawEllipse(QRectF(-14, -14, 28, 28));
        painter->setPen(QPen(QColor(30, 26, 10), 3));
        for (int i = 0; i < 4; i++) {
            double angulo = i * 3.14159 / 2 + 3.14159 / 4;
            painter->drawLine(QPointF(cos(angulo) * 13, sin(angulo) * 13),
                              QPointF(cos(angulo) * 19, sin(angulo) * 19));
        }
        painter->setPen(Qt::NoPen);
        painter->setBrush(QColor(20, 20, 20));
        painter->drawRoundedRect(QRectF(-9, -8, 18, 16), 3, 3);
        painter->setPen(cuentaActiva ? QColor(255, 60, 40) : QColor(120, 40, 30));
        QFont fuente = painter->font();
        fuente.setPixelSize(14);
        fuente.setBold(true);
        painter->setFont(fuente);
        QString texto = "3";
        if (cuentaActiva)
            texto = QString::number((int)ceil(cuenta));
        painter->drawText(QRectF(-9, -8, 18, 16), Qt::AlignCenter, texto);
        return;
    }

    if (variante == 1) {
        painter->setPen(QPen(QColor(22, 24, 18), 1));
        painter->setBrush(QColor(78, 86, 40));
        painter->drawRoundedRect(QRectF(-13, -6, 26, 12), 4, 4);
        painter->setPen(QPen(QColor(36, 38, 34), 2));
        painter->drawLine(QPointF(-15, -10), QPointF(-6, -10));
        painter->drawLine(QPointF(6, -10), QPointF(15, -10));
        painter->drawLine(QPointF(-10, -10), QPointF(-10, -6));
        painter->drawLine(QPointF(10, -10), QPointF(10, -6));
        dibujarEstrella(painter, -5, 0, 3.5);
        painter->setBrush(encendida || persiguiendo ? QColor(255, 50, 40) : QColor(90, 24, 20));
        painter->drawEllipse(QPointF(7, 0), 2.5, 2.5);
        if (persiguiendo) {
            painter->setPen(QPen(QColor(255, 60, 40, 180), 2));
            painter->setBrush(Qt::NoBrush);
            painter->drawEllipse(QRectF(-16, -12, 32, 24));
            barraVida(painter, 0, -19, 26, vida, 2);
        }
        return;
    }

    painter->setPen(QPen(QColor(40, 42, 36), 3));
    for (int i = 0; i < 8; i++) {
        double angulo = i * 3.14159 / 4;
        painter->drawLine(QPointF(cos(angulo) * 9, sin(angulo) * 9),
                          QPointF(cos(angulo) * 15, sin(angulo) * 15));
    }

    painter->setPen(QPen(QColor(22, 24, 18), 1));
    painter->setBrush(QColor(70, 78, 38));
    painter->drawEllipse(QRectF(-10, -10, 20, 20));
    painter->setBrush(QColor(48, 54, 28));
    painter->drawEllipse(QRectF(-7, 2, 8, 5));

    dibujarEstrella(painter, 0, -1, 5);

    painter->setBrush(encendida ? QColor(255, 50, 40) : QColor(90, 24, 20));
    painter->drawEllipse(QPointF(0, -9), 2.5, 2.5);
}

void Obstaculo::mover()
{
    tiempo = tiempo + 0.016;
    if (cuentaActiva)
        cuenta = cuenta - 0.016;
    if (persiguiendo)
        return;
    setY(centro + sin(tiempo * 1.4) * amplitud);
}

void Obstaculo::perseguir(double objetivoX, double objetivoY)
{
    persiguiendo = true;
    double dx = objetivoX - x();
    double dy = objetivoY - y();
    double distancia = sqrt(dx * dx + dy * dy);
    if (distancia < 1)
        return;
    moveBy(dx / distancia * 120 * 0.016, dy / distancia * 120 * 0.016);
}

void Obstaculo::activarCuenta()
{
    cuentaActiva = true;
}

bool Obstaculo::cuentaTerminada()
{
    return cuentaActiva && cuenta <= 0;
}

bool Obstaculo::esDron()
{
    return variante == 1;
}

bool Obstaculo::esMinaDeTiempo()
{
    return variante == 2;
}
