#ifndef VISTAJUEGO_H
#define VISTAJUEGO_H

#include <QGraphicsView>
#include <QTimer>
#include "nivel.h"
#include "colarescate.h"
#include "colamisiles.h"
#include "listaproyectiles.h"
#include "pilaeventos.h"

class QGraphicsScene;
class Helicoptero;
class Terreno;
class Plataforma;
class Obstaculo;
class Enemigo;
class Misil;
class HiloFisica;

class VistaJuego : public QGraphicsView
{
    Q_OBJECT

public:
    VistaJuego(QWidget *parent = nullptr);
    ~VistaJuego();

    void iniciar(int numeroNivel, QString nombrePiloto);
    void continuar(int numeroNivel, QString nombrePiloto, int rescatadosGuardados,
                   int saludGuardada, double combustibleGuardado, int tiempoGuardado, int puntosGuardados);
    void detener();

    Nivel *getNivel();
    int getSalud();
    double getCombustible();
    int getTiempoRestante();
    int getRescatados();
    int getABordo();
    int getPuntaje();
    int getDerribos();
    int getImpactos();
    int getSegundos();
    double getVelocidadVertical();
    QString getRadar();
    QString getAviso();
    QString getMotivo();
    bool getGano();
    PilaEventos *getBitacora();
    int getBloquesRam();
    int getColumnasLiberadas();
    int getProyectiles();

signals:
    void cuadroListo();
    void partidaTerminada();
    void salirAlMenu();

protected:
    void keyPressEvent(QKeyEvent *event) override;
    void keyReleaseEvent(QKeyEvent *event) override;
    void focusOutEvent(QFocusEvent *event) override;

private slots:
    void bucle();
    void recibirViento(double x, double y);
    void recibirRadar(double distancia, int direccion);

private:
    void crearMundo();
    void liberarMundo();
    void crearZonasNuevas();
    void revisarTerreno();
    void revisarPlataforma();
    void moverZonas();
    void moverDrones();
    void moverTorretas();
    void moverProyectiles();
    void moverMisiles();
    void disparar();
    void danar(int cantidad, QString causa);
    void registrar(QString texto);
    void mostrarAviso(QString texto);
    void terminar(bool victoria, QString razon);
    void guardarPartida();
    void enviarRadar();

    Nivel nivel;
    QString piloto;

    QGraphicsScene *escena;
    Helicoptero *heli;
    Terreno *terreno;
    HiloFisica *hilo;
    QTimer *timer;

    Plataforma **zonas;
    Obstaculo **drones;
    Enemigo **torretas;
    Misil **misiles;

    ColaRescate cabina;
    ColaMisiles colaMisiles;
    ListaProyectiles proyectiles;
    PilaEventos bitacora;

    double camaraX;
    double tiempoRestante;
    double tiempoJugado;
    double esperaEmbarque;
    double recargaArma;
    double invulnerable;
    double esperaOleada;
    double esperaLanzamiento;
    double esperaSinCombustible;
    double tiempoAviso;
    double tiempoFin;
    double reparacion;
    double relampago;
    double vientoX;
    double vientoY;
    double radarDistancia;
    int radarDireccion;

    int rescatados;
    int puntaje;
    int derribos;
    int impactos;
    int numeroCivil;

    bool teclaArriba;
    bool teclaIzquierda;
    bool teclaDerecha;
    bool teclaDisparo;
    bool pausado;
    bool terminado;
    bool gano;
    bool alertaCombustible;

    QString aviso;
    QString motivo;
    QBrush fondo;
};

#endif
