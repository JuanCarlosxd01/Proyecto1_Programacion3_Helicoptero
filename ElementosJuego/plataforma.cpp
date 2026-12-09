#include "plataforma.h"
#include "civil.h"
#include "terreno.h"
#include "fuentes.h"
#include <QPainter>
#include <cmath>

Plataforma::Plataforma(int tipoZona, double ancho)
{
    tipo = tipoZona;
    anchoZona = ancho;
    visitada = false;
    parpadeo = 0;
    setZValue(2);
}

Plataforma::~Plataforma()
{
    esperando.vaciar();
}

QRectF Plataforma::boundingRect() const
{
    return QRectF(0, -50, anchoZona, 70);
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
        painter->fillRect(QRectF(anchoZona - 46, -40, 40, 40), QColor(42, 58, 46));
        painter->fillRect(QRectF(anchoZona - 30, -56, 2, 16), color);
        painter->fillRect(QRectF(anchoZona - 28, -56, 14, 8), color);
    } else if (tipo == ZONA_COMBUSTIBLE) {
        painter->fillRect(QRectF(anchoZona - 18, -26, 14, 26), QColor(42, 52, 74));
        painter->fillRect(QRectF(anchoZona - 15, -22, 8, 6), color);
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
