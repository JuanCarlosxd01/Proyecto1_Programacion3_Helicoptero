#ifndef SELECCIONMISION_H
#define SELECCIONMISION_H

#include "fondonocturno.h"

class QLabel;
class QLineEdit;
class OpcionMenu;

class SeleccionMision : public FondoNocturno
{
    Q_OBJECT

public:
    SeleccionMision(QWidget *parent = nullptr);

    void preparar(QString ultimoPiloto, bool invitado);
    QString getPiloto();

signals:
    void iniciarNivel(int nivel, QString piloto);
    void continuarPartida(QString piloto);
    void volver();

protected:
    void showEvent(QShowEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;

private slots:
    void elegirNivel1();
    void elegirNivel2();
    void elegirNivel3();
    void elegirContinuar();
    void describirNivel1();
    void describirNivel2();
    void describirNivel3();
    void actualizarPiloto();

private:
    QLabel *crearEtiqueta(QString texto, QFont fuente, QString color);
    void describir(int numero);

    QLineEdit *campoNombre;
    bool modoInvitado = false;
    QLabel *datosPiloto;
    QLabel *descripcion;
    QLabel *vistaPrevia;
    OpcionMenu *nivel1;
    OpcionMenu *nivel2;
    OpcionMenu *nivel3;
    OpcionMenu *botonContinuar;
    OpcionMenu *botonVolver;
};

#endif
