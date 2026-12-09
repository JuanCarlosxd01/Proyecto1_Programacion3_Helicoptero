#include "plataforma.h"
#include "civil.h"
#include "terreno.h"
#include "fuentes.h"
#include "iconos.h"
#include <QPainter>
#include <cmath>

Plataforma::Plataforma(int tipoZona, double ancho)
{
    tipo = tipoZona;
    anchoZona = ancho;
    visitada = false;
    conBengalas = false;
    parpadeo = 0;
    setZValue(2);
}

Plataforma::~Plataforma()
{
    esperando.vaciar();
}

QRectF Plataforma::boundingRect() const
{
    return QRectF(0, -96, anchoZona, 116);
}

void Plataforma::paint(QPainter *painter, const QStyleOptionGraphicsItem *, QWidget *)
{
    QColor color(255, 107, 44);
    QString letra = "R";
    if (tipo == ZONA_BASE) {
        color = QColor(126, 217, 87);
        letra = "H";
    } else if (tipo == ZONA_COMBUSTIBLE) {
        color = QColor(91, 192, 235);
        letra = "F";
    }

    painter->fillRect(QRectF(4, 0, anchoZona - 8, 2), color);

    if ((parpadeo / 20) % 2 == 0) {
        painter->setPen(Qt::NoPen);
        painter->setBrush(color);
        painter->drawEllipse(QPointF(4, -2), 3, 3);
        painter->drawEllipse(QPointF(anchoZona - 4, -2), 3, 3);
    }

    painter->setPen(color);
    painter->setFont(Fuentes::opcion(14));
    painter->drawText(QRectF(anchoZona / 2 - 10, 2, 20, 18), Qt::AlignCenter, letra);

    if (tipo == ZONA_BASE) {
        painter->setRenderHint(QPainter::Antialiasing);
        painter->fillRect(QRectF(18, -56, 3, 56), QColor(60, 66, 58));
        painter->fillRect(QRectF(92, -56, 3, 56), QColor(60, 66, 58));
        QRectF cartel(8, -86, 98, 32);
        painter->setPen(QPen(color, 2));
        painter->setBrush(QColor(14, 30, 20, 235));
        painter->drawRoundedRect(cartel, 4, 4);
        painter->fillRect(QRectF(cartel.x(), cartel.y() - 11, cartel.width(), 11), color);
        painter->setPen(QColor(14, 30, 20));
        painter->setFont(Fuentes::textoFuerte(7));
        painter->drawText(QRectF(cartel.x(), cartel.y() - 11, cartel.width(), 11), Qt::AlignCenter,
                          "REPARACIÓN Y RESCATE");
        double centroY = cartel.y() + 17;
        iconoCorazon(painter, cartel.x() + 22, centroY, 22, QColor(255, 74, 61));
        painter->setPen(QPen(color, 3));
        painter->drawLine(QPointF(cartel.x() + 42, centroY), QPointF(cartel.x() + 54, centroY));
        painter->drawLine(QPointF(cartel.x() + 48, centroY - 6), QPointF(cartel.x() + 48, centroY + 6));
        iconoCivil(painter, cartel.x() + 76, centroY, 22, QColor(103, 217, 203));
        painter->fillRect(QRectF(anchoZona - 46, -40, 40, 40), QColor(42, 58, 46));
        painter->fillRect(QRectF(anchoZona - 30, -56, 2, 16), color);
        painter->fillRect(QRectF(anchoZona - 28, -56, 14, 8), color);
    } else if (tipo == ZONA_COMBUSTIBLE) {
        painter->fillRect(QRectF(anchoZona - 18, -26, 14, 26), QColor(42, 52, 74));
        painter->fillRect(QRectF(anchoZona - 15, -22, 8, 6), color);

        painter->setRenderHint(QPainter::Antialiasing);
        painter->fillRect(QRectF(18, -56, 3, 56), QColor(60, 66, 58));
        painter->fillRect(QRectF(anchoZona - 32, -56, 3, 30), QColor(60, 66, 58));
        QRectF cartel(8, -86, anchoZona - 26, 32);
        painter->setPen(QPen(color, 2));
        painter->setBrush(QColor(14, 26, 34, 235));
        painter->drawRoundedRect(cartel, 4, 4);
        painter->fillRect(QRectF(cartel.x(), cartel.y() - 11, cartel.width(), 11), color);
        painter->setPen(QColor(14, 26, 34));
        painter->setFont(Fuentes::textoFuerte(7));
        painter->drawText(QRectF(cartel.x(), cartel.y() - 11, cartel.width(), 11), Qt::AlignCenter,
                          "RECARGA");
        double centroY = cartel.y() + 17;
        if (conBengalas) {
            iconoBidon(painter, cartel.x() + cartel.width() * 0.2, centroY, 20, color);
            iconoBala(painter, cartel.x() + cartel.width() * 0.5, centroY, 20, QColor(255, 200, 97));
            iconoBengala(painter, cartel.x() + cartel.width() * 0.8, centroY, 20);
        } else {
            iconoBidon(painter, cartel.x() + cartel.width() * 0.3, centroY, 20, color);
            iconoBala(painter, cartel.x() + cartel.width() * 0.7, centroY, 20, QColor(255, 200, 97));
        }
    }
}

void Plataforma::agregarCivil(Civil *civil)
{
    esperando.encolar(civil);
    ordenarCiviles();
}

Civil *Plataforma::subirCivil()
{
    Civil *civil = esperando.desencolar();
    ordenarCiviles();
    return civil;
}

Civil *Plataforma::civilTocado(QGraphicsItem *bala)
{
    NodoRescate *nodo = esperando.primero();
    while (nodo != nullptr) {
        if (nodo->civil->collidesWithItem(bala))
            return nodo->civil;
        nodo = nodo->siguiente;
    }
    return nullptr;
}

void Plataforma::quitarCivil(Civil *civil)
{
    if (esperando.quitar(civil)) {
        delete civil;
        ordenarCiviles();
    }
}

int Plataforma::civilesEsperando()
{
    return esperando.tamano();
}

void Plataforma::ordenarCiviles()
{
    int posicion = 0;
    NodoRescate *nodo = esperando.primero();
    while (nodo != nullptr) {
        nodo->civil->setPos(x() + anchoZona - 14 - posicion * 13, y());
        posicion++;
        nodo = nodo->siguiente;
    }
}

void Plataforma::animar()
{
    parpadeo++;
    NodoRescate *nodo = esperando.primero();
    while (nodo != nullptr) {
        nodo->civil->saludar();
        nodo = nodo->siguiente;
    }
    update();
}

bool Plataforma::estaEncima(double xHelicoptero, double patas)
{
    bool dentro = xHelicoptero >= x() && xHelicoptero <= x() + anchoZona;
    bool tocando = fabs(patas - y()) < 8;
    return dentro && tocando;
}

int Plataforma::getTipo()
{
    return tipo;
}

double Plataforma::getAncho()
{
    return anchoZona;
}
