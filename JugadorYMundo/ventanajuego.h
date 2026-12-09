#ifndef VENTANAJUEGO_H
#define VENTANAJUEGO_H

#include <QWidget>

class QLabel;
class QProgressBar;
class VistaJuego;

class VentanaJuego : public QWidget
{
    Q_OBJECT

public:
    VentanaJuego(QWidget *parent = nullptr);

    void iniciar(int nivel, QString piloto);
    void iniciarLibre(QString piloto);
    void continuar(int nivel, QString piloto, int rescatados, int salud, double combustible, int tiempo,
                   int puntos);
    void detener();
    VistaJuego *getVista();

signals:
    void volverAlMenu();
    void partidaTerminada();

private slots:
    void actualizarHUD();
    void mostrarPausa();

private:
    QLabel *crearEtiqueta(QString texto, int tamano);

    VistaJuego *vista;
    bool dialogoPausaAbierto = false;
    QLabel *etiquetaNivel;
    QLabel *etiquetaNombre;
    QProgressBar *barraSalud;
    QProgressBar *barraCombustible;
    QLabel *etiquetaTiempo;
    QLabel *etiquetaRescate;
    QLabel *etiquetaPuntos;
    QLabel *etiquetaRadar;
    QLabel *etiquetaAviso;
    QLabel *etiquetaEvento;
    QLabel *etiquetaMemoria;
    bool tiempoEnRojo;
};

#endif
