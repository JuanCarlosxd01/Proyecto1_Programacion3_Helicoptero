#include "helicoptero.h"
#include "paleta.h"
#include <QPainter>
#include <QPainterPath>
#include <QtMath>

Helicoptero::Helicoptero()
    : vel(0, 0), impulso(false), direccion(0), angulo(0.0),
      tanque(100.0), vida(100), estadoActual(Estado::Volando), tiempoRotor(0.0)
{
    setScale(ESCALA);
}

QRectF Helicoptero::boundingRect() const
{
    return QRectF(-120, -40, 216, 74);
}

QPainterPath Helicoptero::construirCuerpo() const
{
    QPainterPath cuerpo;
    cuerpo.moveTo(42, 4);
    cuerpo.cubicTo(42, -16, 22, -24, -2, -24);
    cuerpo.cubicTo(-26, -24, -36, -12, -36, 0);
    cuerpo.cubicTo(-36, 12, -22, 18, 0, 18);
    cuerpo.lineTo(28, 18);
    cuerpo.cubicTo(38, 18, 42, 12, 42, 4);
    return cuerpo;
}

QPainterPath Helicoptero::shape() const
{
    QPainterPath forma = construirCuerpo();

    QPainterPath cola;
    cola.moveTo(-24, -10);
    cola.lineTo(-104, -14);
    cola.lineTo(-104, -8);
    cola.lineTo(-24, 4);
    cola.closeSubpath();
    forma.addPath(cola);

    forma.addRect(QRectF(-30, 18, 74, 12));
    return forma;
}

void Helicoptero::paint(QPainter *p, const QStyleOptionGraphicsItem *, QWidget *)
{
    p->setRenderHint(QPainter::Antialiasing);

    const bool roto = estadoActual == Estado::Destruido;
    const QColor carroceria = roto ? QColor(0x3a, 0x34, 0x3c) : QColor(0x3b, 0x35, 0x62);
    const QColor borde = roto ? QColor(0x55, 0x4e, 0x56) : Paleta::lavanda;

    p->setPen(QPen(borde, 1.6));
    p->setBrush(carroceria);

    QPainterPath cola;
    cola.moveTo(-24, -10);
    cola.lineTo(-104, -14);
    cola.lineTo(-104, -8);
    cola.lineTo(-24, 4);
    cola.closeSubpath();
    p->drawPath(cola);

    QPainterPath aleta;
    aleta.moveTo(-96, -12);
    aleta.lineTo(-110, -34);
    aleta.lineTo(-116, -34);
    aleta.lineTo(-108, -9);
    aleta.closeSubpath();
    p->drawPath(aleta);

    p->drawPath(construirCuerpo());

    QPainterPath cabina;
    cabina.moveTo(38, 2);
    cabina.cubicTo(37, -12, 24, -19, 8, -19);
    cabina.lineTo(8, 2);
    cabina.closeSubpath();
    p->setPen(Qt::NoPen);
    p->setBrush(roto ? QColor(0x22, 0x20, 0x26) : QColor(0x8f, 0xb8, 0xd8, 200));
    p->drawPath(cabina);

    if (!roto) {
        p->setBrush(Paleta::rescate);
        p->drawRect(QRectF(-34, 4, 38, 5));
    }

    p->setPen(QPen(borde, 3, Qt::SolidLine, Qt::RoundCap));
    p->drawLine(QPointF(24, 18), QPointF(26, 28));
    p->drawLine(QPointF(-14, 18), QPointF(-16, 28));
    p->drawLine(QPointF(-30, 28), QPointF(44, 28));

    p->setPen(QPen(borde, 4, Qt::SolidLine, Qt::RoundCap));
    p->drawLine(QPointF(0, -24), QPointF(0, -31));

    if (!roto) {
        p->setPen(Qt::NoPen);
        p->setBrush(QColor(0xef, 0xe6, 0xd6, 35));
        p->drawEllipse(QPointF(0, -32), 92, 5);

        p->setPen(QPen(Paleta::hueso, 2.6, Qt::SolidLine, Qt::RoundCap));
        for (int i = 0; i < 2; ++i) {
            double largo = 92 * qCos(tiempoRotor * 38.0 + i * M_PI / 2.0);
            p->drawLine(QPointF(-largo, -32), QPointF(largo, -32));
        }

        p->setPen(QPen(QColor(0xef, 0xe6, 0xd6, 90), 1.5));
        p->setBrush(Qt::NoBrush);
        p->drawEllipse(QPointF(-108, -12), 10, 10);

        p->setPen(Qt::NoPen);
        p->setBrush(Paleta::ambar);
        p->drawEllipse(QPointF(22, 20), 3.6, 3.0);
    }
}

void Helicoptero::setImpulso(bool activo)
{
    impulso = activo;
}

void Helicoptero::setDireccion(int dir)
{
    direccion = qBound(-1, dir, 1);
}

void Helicoptero::actualizar(double dt, double gravedad, const QPointF &viento)
{
    if (estadoActual == Estado::Destruido) {
        vel.setY(vel.y() + gravedad * dt);
        vel.setX(vel.x() * (1.0 - qMin(1.0, ARRASTRE_H * dt)));
        moveBy(vel.x() * dt, vel.y() * dt);
        return;
    }

    tiempoRotor += dt;
    const bool hayEmpuje = impulso && tanque > 0.0;

    if (estadoActual == Estado::Aterrizado) {
        if (!hayEmpuje) {
            update();
            return;
        }
        estadoActual = Estado::Volando;
    }

    double ay = gravedad + viento.y();
    if (hayEmpuje)
        ay -= EMPUJE;
    double ax = direccion * ACELERACION_H + viento.x();

    vel.setY(vel.y() + ay * dt);
    vel.setX(vel.x() + ax * dt);

    vel.setY(vel.y() - vel.y() * ARRASTRE_V * dt);
    vel.setX(vel.x() - vel.x() * ARRASTRE_H * dt);

    vel.setY(qBound(-VEL_MAX_V, vel.y(), VEL_MAX_V));
    vel.setX(qBound(-VEL_MAX_H, vel.x(), VEL_MAX_H));

    moveBy(vel.x() * dt, vel.y() * dt);

    girarSuavemente(dt);
    gastarCombustible(dt);
}

void Helicoptero::girarSuavemente(double dt)
{
    double objetivo = vel.x() * 0.06 + vel.y() * 0.035;
    objetivo = qBound(-ANGULO_MAX, objetivo, ANGULO_MAX);
    angulo += (objetivo - angulo) * qMin(1.0, SUAVIZADO_GIRO * dt);
    setRotation(angulo);
}

void Helicoptero::gastarCombustible(double dt)
{
    double gasto = GASTO_BASE;
    if (impulso)
        gasto += GASTO_IMPULSO;
    tanque = qMax(0.0, tanque - gasto * dt);
}

Helicoptero::Estado Helicoptero::revisarSuelo(double ySuelo)
{
    const double exceso = alturaPatines() - ySuelo;
    if (exceso < 0.0)
        return estadoActual;

    if (estadoActual == Estado::Volando) {
        if (vel.y() > TOLERANCIA_ATERRIZAJE) {
            estadoActual = Estado::Destruido;
            vida = 0;
        } else {
            estadoActual = Estado::Aterrizado;
            angulo = 0.0;
            setRotation(0.0);
        }
    }

    vel = QPointF(0, 0);
    setY(y() - (alturaPatines() - ySuelo));
    return estadoActual;
}

double Helicoptero::alturaPatines() const
{
    const double izquierdo = mapToScene(QPointF(-30, 28)).y();
    const double derecho = mapToScene(QPointF(44, 28)).y();
    return qMax(izquierdo, derecho);
}

void Helicoptero::recibirDanio(int cantidad)
{
    if (estadoActual == Estado::Destruido)
        return;
    vida = qMax(0, vida - cantidad);
    if (vida == 0)
        estadoActual = Estado::Destruido;
}

void Helicoptero::limitarA(const QRectF &zona)
{
    if (x() < zona.left()) {
        setX(zona.left());
        vel.setX(qMax(0.0, vel.x()));
    } else if (x() > zona.right()) {
        setX(zona.right());
        vel.setX(qMin(0.0, vel.x()));
    }
    if (y() < zona.top()) {
        setY(zona.top());
        vel.setY(qMax(0.0, vel.y()));
    }
}

void Helicoptero::reiniciar(const QPointF &posicion)
{
    vel = QPointF(0, 0);
    impulso = false;
    direccion = 0;
    angulo = 0.0;
    tanque = 100.0;
    vida = 100;
    estadoActual = Estado::Volando;
    tiempoRotor = 0.0;
    setRotation(0.0);
    setPos(posicion);
}

QPointF Helicoptero::velocidad() const { return vel; }
double Helicoptero::combustible() const { return tanque; }
int Helicoptero::salud() const { return vida; }
Helicoptero::Estado Helicoptero::estado() const { return estadoActual; }
