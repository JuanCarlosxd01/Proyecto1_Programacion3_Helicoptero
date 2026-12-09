#include "escala.h"
#include <QWidget>
#include <QLayout>
#include <QVariant>
#include <QMargins>

void Escala::aplicar(QWidget *raiz, double factor)
{
    escalarWidget(raiz, factor);
}

void Escala::escalarWidget(QWidget *widget, double factor)
{
    if (widget->inherits("VentanaJuego") || widget->inherits("QDialog"))
        return;

    if (!widget->property("fuenteBase").isValid()) {
        if (widget->font().pixelSize() > 0) {
            widget->setProperty("fuenteBase", widget->font().pixelSize());
            widget->setProperty("fuenteEnPixeles", true);
        } else {
            widget->setProperty("fuenteBase", widget->font().pointSizeF());
            widget->setProperty("fuenteEnPixeles", false);
        }
    }
    double tamanoFuente = widget->property("fuenteBase").toDouble();
    if (tamanoFuente > 0) {
        QFont fuente = widget->font();
        if (widget->property("fuenteEnPixeles").toBool())
            fuente.setPixelSize((int)(tamanoFuente * factor));
        else
            fuente.setPointSizeF(tamanoFuente * factor);
        widget->setFont(fuente);
    }

    if (!widget->property("anchoBase").isValid()) {
        int ancho = 0;
        int alto = 0;
        if (widget->minimumWidth() == widget->maximumWidth())
            ancho = widget->minimumWidth();
        if (widget->minimumHeight() == widget->maximumHeight())
            alto = widget->minimumHeight();
        widget->setProperty("anchoBase", ancho);
        widget->setProperty("altoBase", alto);
    }
    int anchoBase = widget->property("anchoBase").toInt();
    int altoBase = widget->property("altoBase").toInt();
    if (anchoBase > 0)
        widget->setFixedWidth((int)(anchoBase * factor));
    if (altoBase > 0)
        widget->setFixedHeight((int)(altoBase * factor));

    const QObjectList &hijos = widget->children();
    for (int i = 0; i < hijos.size(); i++) {
        QWidget *hijo = qobject_cast<QWidget *>(hijos[i]);
        if (hijo != nullptr && !hijo->isWindow())
            escalarWidget(hijo, factor);
    }
    if (widget->layout() != nullptr)
        escalarLayout(widget->layout(), factor);
    widget->updateGeometry();
}

void Escala::escalarLayout(QLayout *layout, double factor)
{
    if (!layout->property("espacioBase").isValid()) {
        layout->setProperty("espacioBase", layout->spacing());
        QMargins margenes = layout->contentsMargins();
        layout->setProperty("margenIzquierdo", margenes.left());
        layout->setProperty("margenArriba", margenes.top());
        layout->setProperty("margenDerecho", margenes.right());
        layout->setProperty("margenAbajo", margenes.bottom());
    }
    int espacio = layout->property("espacioBase").toInt();
    if (espacio > 0)
        layout->setSpacing((int)(espacio * factor));
    layout->setContentsMargins((int)(layout->property("margenIzquierdo").toInt() * factor),
                               (int)(layout->property("margenArriba").toInt() * factor),
                               (int)(layout->property("margenDerecho").toInt() * factor),
                               (int)(layout->property("margenAbajo").toInt() * factor));

    for (int i = 0; i < layout->count(); i++) {
        QLayout *interno = layout->itemAt(i)->layout();
        if (interno != nullptr)
            escalarLayout(interno, factor);
    }
    layout->invalidate();
}
