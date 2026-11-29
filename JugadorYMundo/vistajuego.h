#ifndef VISTAJUEGO_H
#define VISTAJUEGO_H

#include <QGraphicsView>
#include <QElapsedTimer>
#include <QTimer>

class QGraphicsScene;
class QGraphicsRectItem;
class QGraphicsSimpleTextItem;
class QKeyEvent;
class Helicoptero;

class VistaJuego : public QGraphicsView
{
    Q_OBJECT

public:
    explicit VistaJuego(QWidget *parent = nullptr);

    void iniciar();
    void detener();

signals:
    void volverAlMenu();

protected:
    void keyPressEvent(QKeyEvent *event) override;
    void keyReleaseEvent(QKeyEvent *event) override;
    void drawBackground(QPainter *painter, const QRectF &rect) override;
    void resizeEvent(QResizeEvent *event) override;

private slots:
    void bucleJuego();

private:
    void reiniciar();
    void actualizarPanel();
    void aplicarControles();

    static constexpr int    ANCHO    = 900;
    static constexpr int    ALTO     = 560;
    static constexpr double Y_SUELO  = ALTO - 48;
    static constexpr double GRAVEDAD = 520.0;

    QGraphicsScene *escena;
    Helicoptero *helicoptero;
    QGraphicsRectItem *suelo;
    QGraphicsSimpleTextItem *panel;
    QGraphicsSimpleTextItem *mensaje;

    QTimer temporizador;
    QElapsedTimer reloj;
    qint64 ultimoTick;

    bool teclaArriba;
    bool teclaIzquierda;
    bool teclaDerecha;
};

#endif
