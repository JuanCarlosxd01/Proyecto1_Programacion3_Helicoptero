#ifndef MENUPRINCIPAL_H
#define MENUPRINCIPAL_H

#include "fondonocturno.h"

class QLabel;
class OpcionMenu;

class MenuPrincipal : public FondoNocturno
{
    Q_OBJECT

public:
    MenuPrincipal(QWidget *parent = nullptr);

signals:
    void jugar();
    void instrucciones();
    void records();
    void salir();
    void configuracion();
    void cuenta();
    void modoLibre();
    void personalizacion();
    void continuarDirecto();

protected:
    void showEvent(QShowEvent *event) override;

private:
    QLabel *crearEtiqueta(QString texto, QFont fuente, QColor color);

    OpcionMenu *botonJugar;
};

#endif
