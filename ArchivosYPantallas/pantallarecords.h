#ifndef PANTALLARECORDS_H
#define PANTALLARECORDS_H

#include "fondonocturno.h"

class QLabel;
class QLayout;
class OpcionMenu;

class PantallaRecords : public FondoNocturno
{
    Q_OBJECT

public:
    PantallaRecords(QWidget *parent = nullptr);
    void actualizar();

signals:
    void volver();

private slots:
    void borrarDatos();

protected:
    void showEvent(QShowEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;

private:
    QLayout *crearTabla(QLabel *columnas[5]);
    void llenarTabla(QLabel *columnas[5], bool libre);

    QLabel *campana[5];
    QLabel *libre[5];
    OpcionMenu *botonVolver;
    OpcionMenu *botonBorrar;
};

#endif
