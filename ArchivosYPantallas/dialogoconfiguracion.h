#ifndef DIALOGOCONFIGURACION_H
#define DIALOGOCONFIGURACION_H
#include <QDialog>
class QSlider;
class QPushButton;
class DialogoConfiguracion : public QDialog
{
    Q_OBJECT
public:
    explicit DialogoConfiguracion(QWidget *parent = nullptr);

private:
    QSlider *musica;
    QSlider *efectos;
    QPushButton *muteMusica;
    QPushButton *muteEfectos;
    void actualizarIconos();
};
#endif
