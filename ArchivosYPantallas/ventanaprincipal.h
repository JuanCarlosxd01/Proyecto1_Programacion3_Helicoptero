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
class IconoPerfil;

class VentanaPrincipal : public QWidget
{
    Q_OBJECT

public:
    VentanaPrincipal(QWidget *parent = nullptr);

protected:
    void closeEvent(QCloseEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;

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
    void cerrarSesion();
    void borrarCuenta();
    void cambiarClave();
    void clicPerfil();
    void cambioDePantalla(int indice);

private:
    QStackedWidget *pantallas;
    MenuPrincipal *menu;
    PantallaInstrucciones *instrucciones;
    SeleccionMision *seleccion;
    PantallaResultado *resultado;
    PantallaRecords *records;
    VentanaJuego *juego;

    void actualizarPerfil();
    void lanzarModoLibre();
    void colocarPerfil();

    IconoPerfil *perfil;
    QString pilotoActual;
    int nivelActual;
    bool invitadoActual;
    double escalaActual;
};

#endif
