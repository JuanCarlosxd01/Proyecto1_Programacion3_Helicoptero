#ifndef PANTALLAINSTRUCCIONES_H
#define PANTALLAINSTRUCCIONES_H

#include "fondonocturno.h"

class QLabel;
class QHBoxLayout;
class OpcionMenu;

class PantallaInstrucciones : public FondoNocturno
{
    Q_OBJECT

public:
    PantallaInstrucciones(QWidget *parent = nullptr);

signals:
    void volver();

protected:
    void showEvent(QShowEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;

private:
    QLabel *crearEtiqueta(QString texto, QFont fuente, QColor color);
    QWidget *espacio();
    QHBoxLayout *fila(QWidget *a, QWidget *b = nullptr, QWidget *c = nullptr,
                      QWidget *d = nullptr, QWidget *e = nullptr);

    OpcionMenu *botonVolver;
};

#endif
