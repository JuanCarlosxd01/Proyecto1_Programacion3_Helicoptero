#include "vistajuego.h"
#include "helicoptero.h"
#include "terreno.h"
#include "obstaculo.h"
#include "plataforma.h"
#include "civil.h"
#include "enemigo.h"
#include "proyectil.h"
#include "misil.h"
#include "hilofisica.h"
#include "gestorarchivos.h"
#include <QGraphicsScene>
#include <QKeyEvent>
#include <QLinearGradient>
#include <cmath>
#include <cstdlib>

const int ANCHO = 900;
const int ALTO = 560;
const int CAPACIDAD = 4;
const int MAX_ZONAS = 10;
const int MAX_DRONES = 16;
const int MAX_TORRETAS = 10;
const double DT = 0.016;

VistaJuego::VistaJuego(QWidget *parent) : QGraphicsView(parent)
{
    escena = new QGraphicsScene(this);
    escena->setSceneRect(0, 0, 10000000, ALTO);
    setScene(escena);

    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setFrameShape(QFrame::NoFrame);
    setFixedSize(ANCHO, ALTO);
    setFocusPolicy(Qt::StrongFocus);
    setViewportUpdateMode(QGraphicsView::FullViewportUpdate);
    escena->setItemIndexMethod(QGraphicsScene::NoIndex);

    heli = nullptr;
    terreno = nullptr;

    zonas = new Plataforma*[MAX_ZONAS];
    for (int i = 0; i < MAX_ZONAS; i++)
        zonas[i] = nullptr;

    drones = new Obstaculo*[MAX_DRONES];
    for (int i = 0; i < MAX_DRONES; i++)
        drones[i] = nullptr;

    torretas = new Enemigo*[MAX_TORRETAS];
    for (int i = 0; i < MAX_TORRETAS; i++)
        torretas[i] = nullptr;

    misiles = new Misil*[MAX_MISILES];
    for (int i = 0; i < MAX_MISILES; i++)
        misiles[i] = nullptr;

    hilo = new HiloFisica(this);
    connect(hilo, SIGNAL(vientoCalculado(double,double)), this, SLOT(recibirViento(double,double)));
    connect(hilo, SIGNAL(radarCalculado(double,int)), this, SLOT(recibirRadar(double,int)));

    timer = new QTimer(this);
    connect(timer, SIGNAL(timeout()), this, SLOT(bucle()));

    pausado = false;
    terminado = false;
}

VistaJuego::~VistaJuego()
{
    timer->stop();
    liberarMundo();

    delete[] zonas;
    delete[] drones;
    delete[] torretas;
    delete[] misiles;
}

void VistaJuego::liberarMundo()
{
    hilo->detener();

    for (int i = 0; i < MAX_ZONAS; i++) {
        delete zonas[i];
        zonas[i] = nullptr;
    }
    for (int i = 0; i < MAX_DRONES; i++) {
        delete drones[i];
        drones[i] = nullptr;
    }
    for (int i = 0; i < MAX_TORRETAS; i++) {
        delete torretas[i];
        torretas[i] = nullptr;
    }
    for (int i = 0; i < MAX_MISILES; i++) {
        delete misiles[i];
        misiles[i] = nullptr;
    }

    cabina.vaciar();
    colaMisiles.vaciar();
    proyectiles.vaciar();

    delete heli;
    heli = nullptr;
    delete terreno;
    terreno = nullptr;
}

void VistaJuego::iniciar(int numeroNivel, QString nombrePiloto)
{
    timer->stop();
    liberarMundo();
    bitacora.vaciar();

    nivel.cargar(numeroNivel);
    piloto = nombrePiloto;

    camaraX = 0;
    tiempoRestante = nivel.tiempoLimite;
    tiempoJugado = 0;
    esperaEmbarque = 0;
    recargaArma = 0;
    invulnerable = 0;
    esperaOleada = 15;
    esperaLanzamiento = 0;
    esperaSinCombustible = 0;
    tiempoAviso = 0;
    tiempoFin = 0;
    reparacion = 0;
    vientoX = nivel.vientoX;
    vientoY = nivel.vientoY;
    radarDistancia = -1;
    radarDireccion = 0;
    rescatados = 0;
    puntaje = 0;
    derribos = 0;
    impactos = 0;
    numeroCivil = 0;
    teclaArriba = false;
    teclaIzquierda = false;
    teclaDerecha = false;
    teclaDisparo = false;
    pausado = false;
    terminado = false;
    gano = false;
    alertaCombustible = false;
    motivo = "";

    QLinearGradient cielo(0, 0, 0, ALTO);
    cielo.setColorAt(0, nivel.colorCielo);
    cielo.setColorAt(1, nivel.colorHorizonte);
    fondo = QBrush(cielo);
    escena->setBackgroundBrush(fondo);
    relampago = 0;

    crearMundo();
    registrar("Despegue: " + nivel.nombre);
    mostrarAviso("Mantén la flecha arriba para despegar. Espacio para disparar.");

    hilo->configurar(nivel.vientoX, nivel.vientoY, nivel.turbulencia);
    hilo->start();

    centerOn(camaraX + ANCHO / 2, ALTO / 2);
    timer->start(16);
    setFocus();
}

void VistaJuego::continuar(int numeroNivel, QString nombrePiloto, int rescatadosGuardados,
                           int saludGuardada, double combustibleGuardado, int tiempoGuardado, int puntosGuardados)
{
    iniciar(numeroNivel, nombrePiloto);
    rescatados = rescatadosGuardados;
    puntaje = puntosGuardados;
    tiempoRestante = tiempoGuardado;
    heli->setSaludYCombustible(saludGuardada, combustibleGuardado);
    registrar("Partida guardada cargada");
}

void VistaJuego::crearMundo()
{
    terreno = new Terreno(&nivel);
    escena->addItem(terreno);

    heli = new Helicoptero();
    escena->addItem(heli);

    double suelo = terreno->alturaSuelo(180);
    heli->reiniciar(180, suelo - 16, nivel.combustibleInicial);
    heli->revisarSuelo(suelo, 10000);
}

void VistaJuego::detener()
{
    timer->stop();
    hilo->detener();
    pausado = false;
}

void VistaJuego::crearZonasNuevas()
{
    int tipo;
    double x;
    double y;
    double ancho;
    int civiles;

    while (terreno->tomarZona(tipo, x, y, ancho, civiles)) {
        if (tipo == ZONA_RESCATE || tipo == ZONA_BASE || tipo == ZONA_COMBUSTIBLE) {
            for (int i = 0; i < MAX_ZONAS; i++) {
                if (zonas[i] == nullptr) {
                    zonas[i] = new Plataforma(tipo, ancho);
                    zonas[i]->setPos(x, y);
                    escena->addItem(zonas[i]);
                    if (tipo == ZONA_RESCATE) {
                        for (int c = 0; c < civiles; c++) {
                            Civil *civil = new Civil(numeroCivil);
                            numeroCivil++;
                            escena->addItem(civil);
                            zonas[i]->agregarCivil(civil);
                        }
                    }
                    break;
                }
            }
        } else if (tipo == ZONA_TORRETA) {
            for (int i = 0; i < MAX_TORRETAS; i++) {
                if (torretas[i] == nullptr) {
                    torretas[i] = new Enemigo(nivel.cadenciaTorreta);
                    torretas[i]->setPos(x, y);
                    escena->addItem(torretas[i]);
                    break;
                }
            }
        } else if (tipo == ZONA_DRON) {
            int creadas = 0;
            for (int i = 0; i < MAX_DRONES && creadas < nivel.minasPorZona; i++) {
                if (drones[i] == nullptr) {
                    int espacio = (int)(y - 200);
                    if (espacio < 20)
                        espacio = 20;
                    double centro = 80 + rand() % espacio;
                    drones[i] = new Obstaculo(centro, 30 + rand() % 70);
                    drones[i]->setX(x + creadas * 60);
                    escena->addItem(drones[i]);
                    creadas++;
                }
            }
        }
    }
}

void VistaJuego::revisarTerreno()
{
    int estadoAntes = heli->getEstado();
    double suelo1 = terreno->alturaSuelo(heli->x() - 14);
    double suelo2 = terreno->alturaSuelo(heli->x() + 16);
    double suelo = suelo1;
    if (suelo2 < suelo)
        suelo = suelo2;

    heli->revisarSuelo(suelo, nivel.toleranciaAterrizaje);

    if (estadoAntes == VOLANDO && heli->getEstado() == DESTRUIDO) {
        impactos++;
        registrar("Aterrizaje demasiado brusco");
        terminar(false, "Aterrizaje demasiado brusco");
        return;
    }
    if (estadoAntes == VOLANDO && heli->getEstado() == ATERRIZADO)
        esperaEmbarque = 0;

    if (heli->getEstado() == DESTRUIDO || invulnerable > 0)
        return;

    QPointF nariz = heli->mapToScene(36, 0);
    QPointF cola = heli->mapToScene(-42, -6);
    QPointF rotor = heli->mapToScene(0, -16);

    if (terreno->esSolido(nariz.x(), nariz.y())) {
        heli->rebotar(-1, 0);
        danar(15, "Choque contra edificio");
    } else if (terreno->esSolido(cola.x(), cola.y())) {
        heli->rebotar(1, 0);
        danar(15, "Choque con la cola");
    } else if (terreno->esSolido(rotor.x(), rotor.y())) {
        heli->rebotar(0, 1);
        danar(15, "Choque con el rotor");
    }
}

void VistaJuego::revisarPlataforma()
{
    if (heli->getEstado() != ATERRIZADO) {
        esperaEmbarque = 0;
        return;
    }

    Plataforma *zona = nullptr;
    for (int i = 0; i < MAX_ZONAS; i++) {
        if (zonas[i] != nullptr && zonas[i]->estaEncima(heli->x(), heli->getPatas()))
            zona = zonas[i];
    }

    if (heli->getCombustible() <= 0 && (zona == nullptr || zona->getTipo() != ZONA_COMBUSTIBLE)) {
        esperaSinCombustible = esperaSinCombustible + DT;
        mostrarAviso("Sin combustible: no puedes despegar");
        if (esperaSinCombustible > 2.5)
            terminar(false, "Te quedaste sin combustible");
    }

    if (zona == nullptr)
        return;

    if (zona->getTipo() == ZONA_RESCATE && zona->civilesEsperando() > 0) {
        if (cabina.tamano() >= CAPACIDAD) {
            mostrarAviso("Cabina llena: lleva a los civiles a la base H");
            return;
        }
        mostrarAviso("Subiendo civiles...");
        esperaEmbarque = esperaEmbarque + DT;
        if (esperaEmbarque >= 0.55) {
            esperaEmbarque = 0;
            Civil *civil = zona->subirCivil();
            civil->setVisible(false);
            cabina.encolar(civil);
            puntaje = puntaje + 25;
            registrar(civil->getNombre() + " subió a bordo");
        }
    } else if (zona->getTipo() == ZONA_BASE) {
        if (heli->getSalud() < 100) {
            reparacion = reparacion + 12 * DT;
            if (reparacion >= 1) {
                heli->reparar(1);
                reparacion = reparacion - 1;
            }
            if (!zona->visitada) {
                zona->visitada = true;
                registrar("Reparación en la base");
            }
        }
        if (cabina.vacia()) {
            if (rescatados < nivel.metaCiviles)
                mostrarAviso("Busca más civiles en las azoteas R");
            return;
        }
        mostrarAviso("Bajando civiles en la base...");
        esperaEmbarque = esperaEmbarque + DT;
        if (esperaEmbarque >= 0.45) {
            esperaEmbarque = 0;
            Civil *civil = cabina.desencolar();
            QString nombre = civil->getNombre();
            delete civil;
            rescatados++;
            puntaje = puntaje + 150;
            registrar(nombre + " está a salvo");
            if (rescatados >= nivel.metaCiviles)
                terminar(true, "Todos los civiles fueron evacuados");
        }
    } else if (zona->getTipo() == ZONA_COMBUSTIBLE) {
        esperaSinCombustible = 0;
        if (heli->getCombustible() < 100) {
            heli->repostar(30 * DT);
            mostrarAviso("Repostando combustible...");
        }
        if (heli->getCombustible() > 40)
            alertaCombustible = false;
        if (!zona->visitada) {
            zona->visitada = true;
            registrar("Repostaje en estación F");
        }
    }
}

void VistaJuego::moverZonas()
{
    for (int i = 0; i < MAX_ZONAS; i++) {
        if (zonas[i] == nullptr)
            continue;
        zonas[i]->animar();
        if (zonas[i]->x() + zonas[i]->getAncho() < camaraX - 40) {
            if (zonas[i]->civilesEsperando() > 0)
                registrar(QString::number(zonas[i]->civilesEsperando()) + " civil(es) quedaron atrás");
            delete zonas[i];
            zonas[i] = nullptr;
        }
    }
}

void VistaJuego::moverDrones()
{
    for (int i = 0; i < MAX_DRONES; i++) {
        if (drones[i] == nullptr)
            continue;

        drones[i]->mover();
        if (drones[i]->x() < camaraX - 80) {
            delete drones[i];
            drones[i] = nullptr;
        } else if (invulnerable <= 0 && heli->getEstado() != DESTRUIDO && heli->collidesWithItem(drones[i])) {
            int empujeX = 1;
            if (heli->x() < drones[i]->x())
                empujeX = -1;
            int empujeY = 1;
            if (heli->y() < drones[i]->y())
                empujeY = -1;
            heli->rebotar(empujeX, empujeY);
            heli->rebotar(empujeX, empujeY);
            danar(nivel.danioMina, "Choque con mina aérea");
        }
    }
}

void VistaJuego::moverTorretas()
{
    for (int i = 0; i < MAX_TORRETAS; i++) {
        if (torretas[i] == nullptr)
            continue;

        if (torretas[i]->x() < camaraX - 80) {
            delete torretas[i];
            torretas[i] = nullptr;
            continue;
        }

        bool dispara = torretas[i]->listoParaDisparar(heli->x(), heli->y());
        bool visible = torretas[i]->x() < camaraX + ANCHO + 20;
        if (dispara && visible && heli->getEstado() != DESTRUIDO) {
            double bocaX = torretas[i]->x();
            double bocaY = torretas[i]->y() - 14;
            double dx = heli->x() - bocaX;
            double dy = heli->y() - bocaY;
            double distancia = sqrt(dx * dx + dy * dy);
            double vx = dx / distancia * nivel.velocidadBala;
            double vy = dy / distancia * nivel.velocidadBala;

            Proyectil *bala = new Proyectil(vx, vy, false);
            bala->setPos(bocaX, bocaY);
            escena->addItem(bala);
            proyectiles.insertar(bala);
        }
    }
}

void VistaJuego::moverProyectiles()
{
    NodoProyectil *anterior = nullptr;
    NodoProyectil *actual = proyectiles.primero();

    while (actual != nullptr) {
        Proyectil *bala = actual->proyectil;
        bala->mover();

        bool borrar = false;
        if (bala->expirado())
            borrar = true;
        if (bala->x() < camaraX - 40 || bala->x() > camaraX + ANCHO + 60)
            borrar = true;
        if (bala->y() < -40 || bala->y() > ALTO + 40)
            borrar = true;
        if (terreno->esSolido(bala->x(), bala->y()))
            borrar = true;

        if (!borrar && bala->esDelJugador()) {
            for (int i = 0; i < MAX_TORRETAS && !borrar; i++) {
                if (torretas[i] != nullptr && bala->collidesWithItem(torretas[i])) {
                    borrar = true;
                    torretas[i]->recibirImpacto();
                    if (torretas[i]->destruido()) {
                        delete torretas[i];
                        torretas[i] = nullptr;
                        derribos++;
                        puntaje = puntaje + 60;
                        registrar("Torreta enemiga destruida");
                    }
                }
            }
            for (int i = 0; i < MAX_DRONES && !borrar; i++) {
                if (drones[i] != nullptr && bala->collidesWithItem(drones[i]))
                    borrar = true;
            }
            for (int i = 0; i < MAX_MISILES && !borrar; i++) {
                if (misiles[i] != nullptr && bala->collidesWithItem(misiles[i])) {
                    borrar = true;
                    hilo->enviarMisil(i, false, 0, 0, 0, 0);
                    delete misiles[i];
                    misiles[i] = nullptr;
                    derribos++;
                    puntaje = puntaje + 40;
                    registrar("Misil interceptado");
                }
            }
        } else if (!borrar && heli->getEstado() != DESTRUIDO && bala->collidesWithItem(heli)) {
            borrar = true;
            danar(nivel.danioBala, "Impacto de bala");
        }

        if (borrar) {
            actual = proyectiles.eliminar(anterior, actual);
        } else {
            anterior = actual;
            actual = actual->siguiente;
        }
    }
}

void VistaJuego::moverMisiles()
{
    if (!nivel.hayMisiles)
        return;

    esperaOleada = esperaOleada - DT;
    if (esperaOleada <= 0) {
        for (int i = 0; i < nivel.misilesPorOleada; i++)
            colaMisiles.encolar(new Misil());
        esperaOleada = nivel.intervaloOleada;
        registrar("Oleada de " + QString::number(nivel.misilesPorOleada) + " misiles en cola");
        mostrarAviso("¡Misiles entrantes!");
    }

    esperaLanzamiento = esperaLanzamiento - DT;
    if (!colaMisiles.vacia() && esperaLanzamiento <= 0) {
        for (int i = 0; i < MAX_MISILES; i++) {
            if (misiles[i] == nullptr) {
                Misil *misil = colaMisiles.desencolar();
                misil->ranura = i;
                misil->lanzar(camaraX + ANCHO + 30, 90 + rand() % 240);
                escena->addItem(misil);
                misiles[i] = misil;
                hilo->enviarMisil(i, true, misil->x(), misil->y(), misil->getVelocidadX(), misil->getVelocidadY());
                esperaLanzamiento = 1.2;
                break;
            }
        }
    }

    for (int i = 0; i < MAX_MISILES; i++) {
        if (misiles[i] == nullptr)
            continue;

        double vx;
        double vy;
        hilo->leerMisil(i, vx, vy);
        misiles[i]->setVelocidad(vx, vy);
        misiles[i]->mover();

        bool fuera = misiles[i]->expirado() || misiles[i]->x() < camaraX - 120
                     || misiles[i]->y() > ALTO + 60 || misiles[i]->y() < -80
                     || terreno->esSolido(misiles[i]->x(), misiles[i]->y());
        bool golpe = !fuera && heli->getEstado() != DESTRUIDO && misiles[i]->collidesWithItem(heli);

        if (golpe) {
            invulnerable = 0;
            danar(20, "Impacto de misil");
        }
        if (fuera || golpe) {
            hilo->enviarMisil(i, false, 0, 0, 0, 0);
            delete misiles[i];
            misiles[i] = nullptr;
        } else {
            hilo->enviarMisil(i, true, misiles[i]->x(), misiles[i]->y(), vx, vy);
        }
    }
}

void VistaJuego::disparar()
{
    if (recargaArma > 0 || heli->getEstado() != VOLANDO)
        return;

    double radianes = heli->rotation() * 3.14159 / 180;
    double vx = cos(radianes) * 650 + heli->getVelocidadX() * 0.5;
    double vy = sin(radianes) * 650;

    QPointF boca = heli->mapToScene(40, 4);
    Proyectil *bala = new Proyectil(vx, vy, true);
    bala->setPos(boca);
    escena->addItem(bala);
    proyectiles.insertar(bala);
    recargaArma = 0.2;
}

void VistaJuego::danar(int cantidad, QString causa)
{
    if (invulnerable > 0 || heli->getEstado() == DESTRUIDO)
        return;

    heli->recibirDanio(cantidad);
    impactos++;
    invulnerable = 1.0;
    registrar(causa + " (-" + QString::number(cantidad) + ")");

    if (heli->getEstado() == DESTRUIDO)
        terminar(false, "Helicóptero derribado");
}

void VistaJuego::registrar(QString texto)
{
    bitacora.apilar(texto, (int)tiempoJugado);
}

void VistaJuego::mostrarAviso(QString texto)
{
    aviso = texto;
    tiempoAviso = 2;
}

void VistaJuego::terminar(bool victoria, QString razon)
{
    if (terminado)
        return;

    terminado = true;
    gano = victoria;
    motivo = razon;
    teclaArriba = false;
    teclaIzquierda = false;
    teclaDerecha = false;
    teclaDisparo = false;

    if (victoria) {
        tiempoFin = 1.2;
        puntaje = puntaje + (int)tiempoRestante * 3 + heli->getSalud() * 2;
        registrar("Misión completada");
        mostrarAviso("¡Misión completada!");
    } else {
        tiempoFin = 2.0;
        registrar("Misión fallida: " + razon);
        mostrarAviso(razon);
    }
}

void VistaJuego::guardarPartida()
{
    GestorArchivos archivos;
    archivos.guardarPartida(piloto, nivel.numero, rescatados, heli->getSalud(),
                            heli->getCombustible(), (int)tiempoRestante, puntaje);
    detener();
    emit salirAlMenu();
}

void VistaJuego::enviarRadar()
{
    int cantidad = 0;
    bool buscarCiviles = cabina.tamano() < CAPACIDAD;
    bool buscarBase = !cabina.vacia();

    for (int i = 0; i < MAX_ZONAS && cantidad < MAX_PUNTOS_RADAR; i++) {
        if (zonas[i] == nullptr)
            continue;
        bool sirve = false;
        if (zonas[i]->getTipo() == ZONA_RESCATE && buscarCiviles && zonas[i]->civilesEsperando() > 0)
            sirve = true;
        if (zonas[i]->getTipo() == ZONA_BASE && buscarBase)
            sirve = true;
        if (sirve) {
            hilo->enviarPuntoRadar(cantidad, zonas[i]->x() + zonas[i]->getAncho() / 2, zonas[i]->y());
            cantidad++;
        }
    }
    hilo->setCantidadPuntosRadar(cantidad);
}

void VistaJuego::recibirViento(double x, double y)
{
    vientoX = x;
    vientoY = y;
}

void VistaJuego::recibirRadar(double distancia, int direccion)
{
    radarDistancia = distancia;
    radarDireccion = direccion;
}

void VistaJuego::bucle()
{
    if (pausado) {
        emit cuadroListo();
        return;
    }

    if (terminado) {
        tiempoFin = tiempoFin - DT;
        heli->setSubiendo(false);
        heli->actualizar(nivel.gravedad, 0, 0, 0);
        heli->revisarSuelo(terreno->alturaSuelo(heli->x()), 10000);
        moverZonas();
        emit cuadroListo();
        if (tiempoFin <= 0) {
            timer->stop();
            hilo->detener();
            emit partidaTerminada();
        }
        return;
    }

    tiempoJugado = tiempoJugado + DT;
    tiempoRestante = tiempoRestante - DT;
    recargaArma = recargaArma - DT;
    invulnerable = invulnerable - DT;
    tiempoAviso = tiempoAviso - DT;
    if (tiempoAviso <= 0)
        aviso = "";

    if (teclaDisparo)
        disparar();

    heli->setSubiendo(teclaArriba);
    int direccion = 0;
    if (teclaDerecha)
        direccion = 1;
    if (teclaIzquierda)
        direccion = -1;
    heli->setDireccion(direccion);
    heli->actualizar(nivel.gravedad, vientoX, vientoY, nivel.gastoCombustible);

    if (heli->x() < camaraX + 50)
        heli->setX(camaraX + 50);
    if (heli->x() > camaraX + ANCHO - 60)
        heli->setX(camaraX + ANCHO - 60);
    if (heli->y() < 34)
        heli->setY(34);

    if (heli->x() - 330 > camaraX)
        camaraX = heli->x() - 330;
    terreno->avanzar(camaraX);
    crearZonasNuevas();
    hilo->enviarHelicoptero(heli->x(), heli->y());

    revisarTerreno();
    if (!terminado) {
        revisarPlataforma();
        moverZonas();
        moverDrones();
        moverTorretas();
        moverProyectiles();
        moverMisiles();
        enviarRadar();
    }

    if (!alertaCombustible && heli->getCombustible() < 20) {
        alertaCombustible = true;
        registrar("Combustible bajo");
        mostrarAviso("Combustible bajo: busca una estación F");
    }
    if (tiempoRestante <= 0)
        terminar(false, "Se acabó el tiempo");

    if (nivel.numero == 3) {
        if (relampago <= 0 && rand() % 300 == 0) {
            relampago = 0.15;
            escena->setBackgroundBrush(QColor(140, 150, 185));
        } else if (relampago > 0) {
            relampago = relampago - DT;
            if (relampago <= 0)
                escena->setBackgroundBrush(fondo);
        }
    }

    if (invulnerable > 0)
        heli->setOpacity(0.5);
    else
        heli->setOpacity(1.0);

    centerOn(camaraX + ANCHO / 2, ALTO / 2);
    emit cuadroListo();
}

void VistaJuego::keyPressEvent(QKeyEvent *event)
{
    if (event->isAutoRepeat())
        return;

    int tecla = event->key();

    if (pausado) {
        if (tecla == Qt::Key_Escape || tecla == Qt::Key_P)
            pausado = false;
        else if (tecla == Qt::Key_G)
            guardarPartida();
        else if (tecla == Qt::Key_M) {
            detener();
            emit salirAlMenu();
        } else if (tecla == Qt::Key_R)
            iniciar(nivel.numero, piloto);
        return;
    }

    if (tecla == Qt::Key_Up || tecla == Qt::Key_W)
        teclaArriba = true;
    else if (tecla == Qt::Key_Left || tecla == Qt::Key_A)
        teclaIzquierda = true;
    else if (tecla == Qt::Key_Right || tecla == Qt::Key_D)
        teclaDerecha = true;
    else if (tecla == Qt::Key_Space)
        teclaDisparo = true;
    else if (tecla == Qt::Key_R && !terminado)
        iniciar(nivel.numero, piloto);
    else if ((tecla == Qt::Key_Escape || tecla == Qt::Key_P) && !terminado) {
        pausado = true;
        teclaArriba = false;
        teclaIzquierda = false;
        teclaDerecha = false;
        teclaDisparo = false;
    }
}

void VistaJuego::keyReleaseEvent(QKeyEvent *event)
{
    if (event->isAutoRepeat())
        return;

    int tecla = event->key();
    if (tecla == Qt::Key_Up || tecla == Qt::Key_W)
        teclaArriba = false;
    else if (tecla == Qt::Key_Left || tecla == Qt::Key_A)
        teclaIzquierda = false;
    else if (tecla == Qt::Key_Right || tecla == Qt::Key_D)
        teclaDerecha = false;
    else if (tecla == Qt::Key_Space)
        teclaDisparo = false;
}

void VistaJuego::focusOutEvent(QFocusEvent *event)
{
    QGraphicsView::focusOutEvent(event);
    teclaArriba = false;
    teclaIzquierda = false;
    teclaDerecha = false;
    teclaDisparo = false;
    if (timer->isActive() && !terminado)
        pausado = true;
}

Nivel *VistaJuego::getNivel() { return &nivel; }
int VistaJuego::getSalud() { return heli ? heli->getSalud() : 0; }
double VistaJuego::getCombustible() { return heli ? heli->getCombustible() : 0; }
int VistaJuego::getTiempoRestante() { return tiempoRestante > 0 ? (int)ceil(tiempoRestante) : 0; }
int VistaJuego::getRescatados() { return rescatados; }
int VistaJuego::getABordo() { return cabina.tamano(); }
int VistaJuego::getPuntaje() { return puntaje; }
int VistaJuego::getDerribos() { return derribos; }
int VistaJuego::getImpactos() { return impactos; }
int VistaJuego::getSegundos() { return (int)tiempoJugado; }
double VistaJuego::getVelocidadVertical() { return heli ? heli->getVelocidadY() : 0; }
QString VistaJuego::getMotivo() { return motivo; }
bool VistaJuego::getGano() { return gano; }
PilaEventos *VistaJuego::getBitacora() { return &bitacora; }
int VistaJuego::getBloquesRam() { return terreno ? terreno->getBloques() : 0; }
int VistaJuego::getColumnasLiberadas() { return terreno ? terreno->getLiberadas() : 0; }
int VistaJuego::getProyectiles() { return proyectiles.tamano(); }

QString VistaJuego::getRadar()
{
    if (radarDistancia < 0)
        return "Radar: sin objetivos";
    QString lado = "adelante";
    if (radarDireccion < 0)
        lado = "atrás";
    return "Radar: objetivo a " + QString::number((int)(radarDistancia / 10)) + " m " + lado;
}

QString VistaJuego::getAviso()
{
    if (pausado)
        return "PAUSA   Esc: continuar   G: guardar y salir   R: reiniciar   M: menú";
    return aviso;
}
