#include "hilofisica.h"
#include <cmath>
#include <cstdlib>
#include <QRandomGenerator>

const double VELOCIDAD_MISIL = 240;

HiloFisica::HiloFisica(QObject *parent) : QThread(parent)
{
    baseX = 0;
    baseY = 0;
    turbulencia = 0;
    turbulenciaX = 0;
    turbulenciaY = 0;
    objetivoX = 0;
    objetivoY = 0;
    contador = 0;
    heliX = 0;
    heliY = 0;
    senueloActivo = false;
    senueloX = 0;
    senueloY = 0;
    puntosRadar = 0;
    for (int i = 0; i < MAX_MISILES; i++) {
        misilActivo[i] = false;
        misilX[i] = 0;
        misilY[i] = 0;
        misilVX[i] = 0;
        misilVY[i] = 0;
    }
}

HiloFisica::~HiloFisica()
{
    detener();
}

void HiloFisica::configurar(double vientoBaseX, double vientoBaseY, double fuerzaTurbulencia)
{
    mutex.lock();
    baseX = vientoBaseX;
    baseY = vientoBaseY;
    turbulencia = fuerzaTurbulencia;
    turbulenciaX = 0;
    turbulenciaY = 0;
    senueloActivo = false;
    puntosRadar = 0;
    for (int i = 0; i < MAX_MISILES; i++)
        misilActivo[i] = false;
    mutex.unlock();
}

void HiloFisica::ajustarViento(double vientoBaseX, double vientoBaseY, double fuerzaTurbulencia)
{
    mutex.lock();
    baseX = vientoBaseX;
    baseY = vientoBaseY;
    turbulencia = fuerzaTurbulencia;
    mutex.unlock();
}

void HiloFisica::detener()
{
    if (isRunning()) {
        requestInterruption();
        wait();
    }
}

void HiloFisica::enviarHelicoptero(double x, double y)
{
    mutex.lock();
    heliX = x;
    heliY = y;
    mutex.unlock();
}

void HiloFisica::enviarSenuelo(bool activo, double x, double y)
{
    mutex.lock();
    senueloActivo = activo;
    senueloX = x;
    senueloY = y;
    mutex.unlock();
}

void HiloFisica::enviarMisil(int ranura, bool activo, double x, double y, double vx, double vy)
{
    mutex.lock();
    if (activo && !misilActivo[ranura]) {
        misilVX[ranura] = vx;
        misilVY[ranura] = vy;
    }
    misilActivo[ranura] = activo;
    misilX[ranura] = x;
    misilY[ranura] = y;
    mutex.unlock();
}

void HiloFisica::leerMisil(int ranura, double &vx, double &vy)
{
    mutex.lock();
    vx = misilVX[ranura];
    vy = misilVY[ranura];
    mutex.unlock();
}

void HiloFisica::enviarPuntoRadar(int indice, double x, double y)
{
    mutex.lock();
    radarX[indice] = x;
    radarY[indice] = y;
    mutex.unlock();
}

void HiloFisica::setCantidadPuntosRadar(int cantidad)
{
    mutex.lock();
    puntosRadar = cantidad;
    mutex.unlock();
}

void HiloFisica::run()
{
    while (!isInterruptionRequested()) {
        mutex.lock();
        calcularTurbulencia();
        guiarMisiles();
        double vientoX = baseX + turbulenciaX;
        double vientoY = baseY + turbulenciaY;
        double distancia;
        int direccion;
        calcularRadar(distancia, direccion);
        mutex.unlock();

        emit vientoCalculado(vientoX, vientoY);
        emit radarCalculado(distancia, direccion);
        msleep(16);
    }
}

void HiloFisica::calcularTurbulencia()
{
    if (turbulencia <= 0) {
        turbulenciaX = 0;
        turbulenciaY = 0;
        return;
    }

    contador++;
    if (contador >= 60) {
        contador = 0;
        objetivoX = (QRandomGenerator::global()->bounded(200) - 100) / 100.0 * turbulencia;
        objetivoY = (QRandomGenerator::global()->bounded(200) - 100) / 100.0 * turbulencia * 0.8;
    }

    turbulenciaX = turbulenciaX + (objetivoX - turbulenciaX) * 0.04;
    turbulenciaY = turbulenciaY + (objetivoY - turbulenciaY) * 0.04;
}

void HiloFisica::guiarMisiles()
{
    for (int i = 0; i < MAX_MISILES; i++) {
        if (!misilActivo[i])
            continue;

        double objetivoMisilX = heliX;
        double objetivoMisilY = heliY;
        double giro = 0.022;
        if (senueloActivo) {
            objetivoMisilX = senueloX;
            objetivoMisilY = senueloY;
            giro = 0.07;
        }

        double dx = objetivoMisilX - misilX[i];
        double dy = objetivoMisilY - misilY[i];
        double distancia = sqrt(dx * dx + dy * dy);
        if (distancia < 1)
            continue;

        double deseadaX = dx / distancia * VELOCIDAD_MISIL;
        double deseadaY = dy / distancia * VELOCIDAD_MISIL;

        misilVX[i] = misilVX[i] + (deseadaX - misilVX[i]) * giro;
        misilVY[i] = misilVY[i] + (deseadaY - misilVY[i]) * giro;

        double rapidez = sqrt(misilVX[i] * misilVX[i] + misilVY[i] * misilVY[i]);
        if (rapidez > 0) {
            misilVX[i] = misilVX[i] / rapidez * VELOCIDAD_MISIL;
            misilVY[i] = misilVY[i] / rapidez * VELOCIDAD_MISIL;
        }
    }
}

void HiloFisica::calcularRadar(double &distancia, int &direccion)
{
    distancia = -1;
    direccion = 0;

    for (int i = 0; i < puntosRadar; i++) {
        double dx = radarX[i] - heliX;
        double dy = radarY[i] - heliY;
        double d = sqrt(dx * dx + dy * dy);
        if (distancia < 0 || d < distancia) {
            distancia = d;
            if (dx >= 0)
                direccion = 1;
            else
                direccion = -1;
        }
    }
}
