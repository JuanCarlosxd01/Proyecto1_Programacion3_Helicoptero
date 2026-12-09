#ifndef VISTAJUEGO_H
#define VISTAJUEGO_H

#include <QGraphicsView>
#include <QTimer>
#include <QPointF>
#include <QElapsedTimer>
#include <QByteArray>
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
class NaveEnemiga;
class Particula;
class HiloFisica;
class QGraphicsEllipseItem;
class QGraphicsLineItem;
class QResizeEvent;
class QMouseEvent;

class VistaJuego : public QGraphicsView
{
    Q_OBJECT

public:
    VistaJuego(QWidget *parent = nullptr);
    ~VistaJuego();

    void iniciar(int numeroNivel, QString nombrePiloto);
    void iniciarLibre(QString nombrePiloto);
    void continuar(int numeroNivel, QString nombrePiloto, int rescatadosGuardados, int saludGuardada,
                   double combustibleGuardado, int tiempoGuardado, int puntosGuardados);
    void detener();
    bool pausar();
    void reanudar();
    bool guardarPartida();
    bool cargarEstado(QString nombrePiloto);
    bool enCurso() const { return heli && !terminado && (timer->isActive() || pausado); }
    bool enCuentaRegresiva() const { return cuentaRegresiva; }
    bool tieneGuardadoActual() const { return guardadoActual; }
    void setPermitirGuardado(bool valor) { permitirGuardado = valor; }
    bool puedeGuardar() const { return permitirGuardado; }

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
    static QString textoDerrota(QString motivo);
    bool getGano();
    bool getModoLibre();
    PilaEventos *getBitacora();
    int getBloquesRam();
    int getColumnasLiberadas();
    int getProyectiles();
    int getBalas();
    int getFaseLibre();
    int getBengalas();
    int getCivilesMuertos();
    int getCivilesPerdidos();
    int getLimiteRecarga();

signals:
    void cuadroListo();
    void partidaTerminada();
    void salirAlMenu();
    void pausaSolicitada();

protected:
    void keyPressEvent(QKeyEvent *event) override;
    void keyReleaseEvent(QKeyEvent *event) override;
    void focusOutEvent(QFocusEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;
    void drawBackground(QPainter *painter, const QRectF &rect) override;
    void drawForeground(QPainter *painter, const QRectF &rect) override;

private slots:
    void bucle();
    void recibirViento(double x, double y);
    void recibirRadar(double distancia, int direccion);

private:
    bool paso();
    void aplicarFaseLibre();
    void subirFaseLibre();
    void dibujarHUD(QPainter *p);
    void dibujarFinal(QPainter *p);
    void lanzarBengala();
    void moverBengala();
    void crearMundo();
    void liberarMundo();
    void crearZonasNuevas();
    void revisarTerreno();
    void revisarPlataforma();
    void moverZonas();
    void moverDrones();
    void moverNaves();
    void moverTorretas();
    void moverProyectiles();
    void moverMisiles();
    void disparar();
    void danar(int cantidad, QString causa);
    void registrar(QString texto);
    void mostrarAviso(QString texto);
    void terminar(bool victoria, QString razon);
    void aplicarPersonalizacion();
    void enviarRadar();
    void terminarRecarga();
    void crearParticulas(double x, double y, int cantidad, bool sangre);
    void moverParticulas();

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
    NaveEnemiga **naves;
    Particula **particulas;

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
    double esperaNave;
    double maxCamaraX;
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
    int balas;
    int balasEstaVisita;
    bool bengalaEstaVisita;
    double esperaBala;
    int bengalas;
    double tiempoBengala;
    double bengalaVX;
    double bengalaVY;
    int civilesMuertos;
    int civilesPerdidos;
    double acumulado;
    double anchoHUD;
    double bloqueoTecho;
    int faseLibre;
    double transicionFondo;
    bool apocalipsis;
    QElapsedTimer relojFisica;
    double limiteRecarga;
    bool repostando;

    bool teclaArriba;
    bool teclaIzquierda;
    bool teclaDerecha;
    bool teclaDisparo;
    bool pausado;
    bool cuentaRegresiva = false;
    bool guardadoActual = false;
    bool permitirGuardado = false;
    QElapsedTimer relojCuenta;
    int temaFondo = 1;
    bool terminado;
    bool gano;
    bool alertaCombustible;

    QString aviso;
    QString motivo;
    QBrush fondo;
    bool modoLibre;
    double ultimaEscalada;
    QPointF objetivoMira;
    QGraphicsEllipseItem *mira;
    QGraphicsLineItem *miraHorizontal;
    QGraphicsLineItem *miraVertical;
    QGraphicsEllipseItem *bengala;
};

#endif
