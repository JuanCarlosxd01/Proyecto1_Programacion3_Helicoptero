#ifndef VENTANAPRINCIPAL_H
#define VENTANAPRINCIPAL_H

#include <QWidget>

class QStackedWidget;
class MenuPrincipal;
class PantallaInstrucciones;
class SeleccionMision;
class PantallaResultado;
class PantallaRecords;
class VentanaJuego;

class VentanaPrincipal : public QWidget
{
    Q_OBJECT

public:
    VentanaPrincipal(QWidget *parent = nullptr);

protected:
    void closeEvent(QCloseEvent *event) override;

private slots:
    void mostrarMenu();
    void mostrarSeleccion();
    void mostrarInstrucciones();
    void mostrarRecords();
    void jugarNivel(int nivel, QString piloto);
    void continuarPartida(QString piloto);
    void salirDelJuego();
    void abrirConfiguracion();
    void abrirPersonalizacion();
    void continuarDirecto();
    bool abrirCuenta();
    void iniciarModoLibre();
    void finalizarPartida();
    void siguienteNivel();
    void reintentarNivel();

private:
    QStackedWidget *pantallas;
    MenuPrincipal *menu;
    PantallaInstrucciones *instrucciones;
    SeleccionMision *seleccion;
    PantallaResultado *resultado;
    PantallaRecords *records;
    VentanaJuego *juego;

    QString pilotoActual;
    int nivelActual;
    bool invitadoActual;
};

#endif
