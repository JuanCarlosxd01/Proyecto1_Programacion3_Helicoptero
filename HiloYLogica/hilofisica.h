#ifndef HILOFISICA_H
#define HILOFISICA_H

#include <QThread>
#include <QMutex>

const int MAX_MISILES = 6;
const int MAX_PUNTOS_RADAR = 8;

class HiloFisica : public QThread
{
    Q_OBJECT

public:
    HiloFisica(QObject *parent = nullptr);
    ~HiloFisica();

    void configurar(double vientoBaseX, double vientoBaseY, double fuerzaTurbulencia);
    void detener();
    void ajustarViento(double vientoBaseX, double vientoBaseY, double fuerzaTurbulencia);

    void enviarHelicoptero(double x, double y);
    void enviarSenuelo(bool activo, double x, double y);
    void enviarMisil(int ranura, bool activo, double x, double y, double vx, double vy);
    void leerMisil(int ranura, double &vx, double &vy);
    void enviarPuntoRadar(int indice, double x, double y);
    void setCantidadPuntosRadar(int cantidad);

signals:
    void vientoCalculado(double vientoX, double vientoY);
    void radarCalculado(double distancia, int direccion);

protected:
    void run() override;

private:
    void calcularTurbulencia();
    void guiarMisiles();
    void calcularRadar(double &distancia, int &direccion);

    QMutex mutex;

    double baseX;
    double baseY;
    double turbulencia;
    double turbulenciaX;
    double turbulenciaY;
    double objetivoX;
    double objetivoY;
    int contador;

    double heliX;
    double heliY;

    bool senueloActivo;
    double senueloX;
    double senueloY;

    bool misilActivo[MAX_MISILES];
    double misilX[MAX_MISILES];
    double misilY[MAX_MISILES];
    double misilVX[MAX_MISILES];
    double misilVY[MAX_MISILES];

    double radarX[MAX_PUNTOS_RADAR];
    double radarY[MAX_PUNTOS_RADAR];
    int puntosRadar;
};

#endif
