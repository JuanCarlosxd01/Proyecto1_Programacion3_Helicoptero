#ifndef PANTALLARESULTADO_H
#define PANTALLARESULTADO_H

#include "fondonocturno.h"

class QLabel;
class OpcionMenu;
class PilaEventos;

class PantallaResultado : public FondoNocturno
{
    Q_OBJECT

public:
    PantallaResultado(QWidget *parent = nullptr);

    void mostrar(bool gano, QString motivo, int nivel, QString nombreNivel, int rescatados, int meta,
                 int puntos, int segundos, int derribos, int impactos, int salud, PilaEventos *bitacora,
                 int civilesMuertos, int civilesPerdidos);

signals:
    void siguienteNivel();
    void reintentar();
    void irAlMenu();

protected:
    void showEvent(QShowEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;

private:
    QLabel *crearEtiqueta(QString texto, QFont fuente, QString color);

    QLabel *titulo;
    QLabel *subtitulo;
    QLabel *estadisticas;
    QLabel *eventos;
    OpcionMenu *botonSiguiente;
    OpcionMenu *botonReintentar;
    OpcionMenu *botonMenu;
};

#endif
