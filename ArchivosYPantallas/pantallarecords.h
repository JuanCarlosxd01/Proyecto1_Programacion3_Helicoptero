#ifndef PANTALLARECORDS_H
#define PANTALLARECORDS_H

#include "fondonocturno.h"

class QLabel;
class OpcionMenu;

class PantallaRecords : public FondoNocturno
{
    Q_OBJECT

public:
    PantallaRecords(QWidget *parent = nullptr);
    void actualizar();

signals:
    void volver();

protected:
    void showEvent(QShowEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;

private:
    QLabel *columnaPuesto;
    QLabel *columnaNombre;
    QLabel *columnaNivel;
    QLabel *columnaPuntos;
    QLabel *columnaTiempo;
    OpcionMenu *botonVolver;
};

#endif
