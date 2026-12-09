#ifndef VENTANAJUEGO_H
#define VENTANAJUEGO_H

#include <QWidget>

class QLabel;
class QPushButton;
class QResizeEvent;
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

protected:
    void resizeEvent(QResizeEvent *event) override;

private slots:
    void actualizarHUD();
    void mostrarPausa();

private:
    QLabel *crearEtiqueta(QString texto, int tamano);

    VistaJuego *vista;
    bool dialogoPausaAbierto = false;
    QLabel *etiquetaNivel;
    QLabel *etiquetaNombre;
    QLabel *etiquetaEvento;
    QLabel *etiquetaMemoria;
    QPushButton *botonPausa;
};

#endif
