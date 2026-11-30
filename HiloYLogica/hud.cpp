#include "hud.h"
#include "pilaeventos.h"
#include "fuentes.h"
#include "paleta.h"
#include <QPainter>
#include <QtMath>

void HUD::barra(QPainter *p, double x, double y, double ancho, const QString &etiqueta,
                double fraccion, const QColor &color) const
{
    p->setFont(Fuentes::textoFuerte(13));
    p->setPen(Paleta::lavanda);
    p->drawText(QPointF(x, y), etiqueta);

    const QRectF fondo(x, y + 6, ancho, 8);
    p->setPen(Qt::NoPen);
    p->setBrush(QColor(0x0b, 0x0a, 0x1a, 200));
    p->drawRoundedRect(fondo, 4, 4);
    p->setBrush(color);
    p->drawRoundedRect(QRectF(fondo.left(), fondo.top(), fondo.width() * qBound(0.0, fraccion, 1.0), fondo.height()), 4, 4);
}

void HUD::radar(QPainter *p, const QPointF &c, const DatosHUD &d) const
{
    const double r = 34;
    p->setPen(QPen(QColor(0x7e, 0xd9, 0x57, 120), 1));
    p->setBrush(QColor(0x0b, 0x0a, 0x1a, 190));
    p->drawEllipse(c, r, r);
    p->drawEllipse(c, r * 0.5, r * 0.5);
    p->drawLine(QPointF(c.x() - r, c.y()), QPointF(c.x() + r, c.y()));
    p->drawLine(QPointF(c.x(), c.y() - r), QPointF(c.x(), c.y() + r));

    if (d.distanciaRescate >= 0.0) {
        const double alcance = qMin(1.0, d.distanciaRescate / 1400.0);
        const double rad = qDegreesToRadians(d.anguloRescate);
        const QPointF punto = c + QPointF(qCos(rad), qSin(rad)) * (r - 4) * qMax(0.25, alcance);
        p->setPen(Qt::NoPen);
        p->setBrush(Paleta::rescate);
        p->drawEllipse(punto, 3.5, 3.5);
    }

    p->setFont(Fuentes::texto(11));
    p->setPen(Paleta::lavanda);
    p->drawText(QRectF(c.x() - 60, c.y() + r + 2, 120, 16), Qt::AlignCenter,
                d.distanciaRescate >= 0.0 ? QString("Rescate a %1 m").arg(int(d.distanciaRescate / 10))
                                          : QString("Sin rescates cerca"));

    if (d.distanciaAmenaza >= 0.0 && d.distanciaAmenaza < 380.0) {
        p->setPen(QColor(0xff, 0x5a, 0x4e));
        p->drawText(QRectF(c.x() - 60, c.y() + r + 16, 120, 16), Qt::AlignCenter, "AMENAZA CERCA");
    }
}

void HUD::dibujar(QPainter *p, const QSizeF &t, const DatosHUD &d, const PilaEventos &bitacora) const
{
    p->setRenderHint(QPainter::Antialiasing);

    p->setPen(Qt::NoPen);
    p->setBrush(QColor(0x10, 0x14, 0x2b, 170));
    p->drawRoundedRect(QRectF(12, 10, 230, 104), 8, 8);

    p->setFont(Fuentes::opcion(16));
    p->setPen(Paleta::hueso);
    p->drawText(QPointF(24, 32), d.nivel.toUpper());

    const QColor colorSalud = d.salud > 50 ? QColor(0x7e, 0xd9, 0x57)
                            : d.salud > 25 ? Paleta::ambar : QColor(0xff, 0x5a, 0x4e);
    barra(p, 24, 52, 200, QString("Salud  %1").arg(d.salud), d.salud / 100.0, colorSalud);
    const QColor colorCombustible = d.combustible > 25 ? QColor(0x5b, 0xc0, 0xeb) : QColor(0xff, 0x5a, 0x4e);
    barra(p, 24, 84, 200, QString("Combustible  %1 %").arg(int(d.combustible)),
          d.combustible / 100.0, colorCombustible);

    const double cx = t.width() / 2.0;
    p->setPen(Qt::NoPen);
    p->setBrush(QColor(0x10, 0x14, 0x2b, 170));
    p->drawRoundedRect(QRectF(cx - 110, 10, 220, 62), 8, 8);

    const int segundos = qMax(0, int(qCeil(d.tiempoRestante)));
    p->setFont(Fuentes::textoFuerte(28));
    p->setPen(d.tiempoRestante < 30 ? QColor(0xff, 0x5a, 0x4e) : Paleta::hueso);
    p->drawText(QRectF(cx - 110, 12, 220, 34), Qt::AlignCenter,
                QString("%1:%2").arg(segundos / 60).arg(segundos % 60, 2, 10, QChar('0')));
    p->setFont(Fuentes::textoFuerte(13));
    p->setPen(Paleta::lavanda);
    p->drawText(QRectF(cx - 110, 46, 220, 20), Qt::AlignCenter,
                QString("Rescatados %1 / %2     A bordo %3 / %4")
                    .arg(d.rescatados).arg(d.meta).arg(d.aBordo).arg(d.capacidad));

    const double derecha = t.width() - 12;
    p->setPen(Qt::NoPen);
    p->setBrush(QColor(0x10, 0x14, 0x2b, 170));
    p->drawRoundedRect(QRectF(derecha - 170, 10, 170, 140), 8, 8);
    p->setFont(Fuentes::textoFuerte(16));
    p->setPen(Paleta::ambar);
    p->drawText(QRectF(derecha - 170, 14, 160, 20), Qt::AlignRight, QString("%1 pts").arg(d.puntaje));
    radar(p, QPointF(derecha - 85, 76), d);

    p->setPen(Qt::NoPen);
    p->setBrush(QColor(0x10, 0x14, 0x2b, 170));
    p->drawRoundedRect(QRectF(12, t.height() - 92, 250, 80), 8, 8);

    const bool peligro = !d.aterrizado && d.velocidadVertical > d.tolerancia;
    p->setFont(Fuentes::textoFuerte(12));
    p->setPen(peligro ? QColor(0xff, 0x5a, 0x4e) : Paleta::lavanda);
    p->drawText(QPointF(24, t.height() - 72),
                QString("Vel. vertical %1 px/s  (máx %2)").arg(int(d.velocidadVertical)).arg(int(d.tolerancia)));
    p->setPen(Paleta::lavanda);
    p->drawText(QPointF(24, t.height() - 54),
                QString("Viento  x %1   y %2").arg(int(d.viento.x())).arg(int(d.viento.y())));
    p->setPen(Paleta::apagado);
    p->setFont(Fuentes::texto(11));
    p->drawText(QPointF(24, t.height() - 36),
                QString("RAM: %1 bloques   liberadas: %2 col.").arg(d.bloquesRam).arg(d.columnasLiberadas));
    p->drawText(QPointF(24, t.height() - 20), QString("Proyectiles activos en lista: %1").arg(d.proyectiles));

    p->setPen(Qt::NoPen);
    p->setBrush(QColor(0x10, 0x14, 0x2b, 170));
    p->drawRoundedRect(QRectF(derecha - 250, t.height() - 92, 250, 80), 8, 8);
    p->setFont(Fuentes::textoFuerte(12));
    p->setPen(Paleta::hueso);
    p->drawText(QPointF(derecha - 238, t.height() - 72), QString("Bitácora (pila: %1)").arg(bitacora.tamano()));
    p->setFont(Fuentes::texto(12));
    int linea = 0;
    for (const NodoEvento *n = bitacora.tope(); n != nullptr && linea < 3; n = n->debajo, ++linea) {
        p->setPen(linea == 0 ? Paleta::lavanda : Paleta::apagado);
        p->drawText(QPointF(derecha - 238, t.height() - 54 + linea * 16),
                    QString("%1s  %2").arg(int(n->segundo)).arg(n->descripcion));
    }

    if (!d.aviso.isEmpty()) {
        p->setFont(Fuentes::textoFuerte(18));
        const double ancho = QFontMetricsF(p->font()).horizontalAdvance(d.aviso) + 40;
        const QRectF caja(cx - ancho / 2, t.height() * 0.30, ancho, 40);
        p->setPen(Qt::NoPen);
        p->setBrush(QColor(0x10, 0x14, 0x2b, 200));
        p->drawRoundedRect(caja, 8, 8);
        p->setPen(Paleta::ambar);
        p->drawText(caja, Qt::AlignCenter, d.aviso);
    }
}
