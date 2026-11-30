#ifndef FONDONOCTURNO_H
#define FONDONOCTURNO_H

#include <QWidget>
#include <QPixmap>
#include <QTimer>

class FondoNocturno : public QWidget
{
    Q_OBJECT

public:
    FondoNocturno(QWidget *parent = nullptr);

protected:
    void paintEvent(QPaintEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;
    void showEvent(QShowEvent *event) override;
    void hideEvent(QHideEvent *event) override;

    void setSombraIzquierda(double fraccion);
    void setMostrarHelicoptero(bool mostrar);

private slots:
    void avanzar();

private:
    void construirEscena();
    void pintarMontana(QPainter &pintor, int capa);
    double alturaMontana(int capa, double x);
    void dibujarHelicoptero(QPainter &pintor, double x, double y);
    void dibujarReflector(QPainter &pintor, double x, double y);

    QPixmap escena;
    QPixmap primerPlano;
    QTimer animacion;
    double tiempo;
    double sombraIzquierda;
    bool mostrarHelicoptero;
    double luzX;
};

#endif
