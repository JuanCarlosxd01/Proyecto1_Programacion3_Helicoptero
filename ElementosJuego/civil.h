#ifndef CIVIL_H
#define CIVIL_H

#include <QGraphicsItem>
#include <QString>

class Civil : public QGraphicsItem
{
public:
    Civil(int numero);

    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

    void saludar();
    QString getNombre();

private:
    friend class VistaJuego;
    QString nombre;
    QColor ropa;
    int movimiento;
};

#endif
