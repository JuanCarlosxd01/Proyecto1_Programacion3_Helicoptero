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
    void cerrarSesion();
    void borrarCuenta();
    void cambiarClave();

protected:
    void showEvent(QShowEvent *event) override;
    void paintEvent(QPaintEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;

private slots:
    void mostrarPrincipal();
    void mostrarJugar();
    void mostrarOpciones();

private:
    QLabel *crearEtiqueta(QString texto, QFont fuente, QColor color);
    QWidget *crearGrupo(OpcionMenu **botones, int cantidad);
    void mostrarGrupo(QWidget *grupo, OpcionMenu *primero, QString seccion);

    QWidget *grupoPrincipal;
    QWidget *grupoJugar;
    QWidget *grupoOpciones;
    QWidget *grupoActual;
    QLabel *etiquetaSeccion;
    QLabel *etiquetaOperacion;
    OpcionMenu *botonJugar;
    OpcionMenu *botonCampana;
    OpcionMenu *botonPersonalizar;
};

#endif
