#include "vistajuego.h"
#include "helicoptero.h"
#include "terreno.h"
#include "obstaculo.h"
#include "plataforma.h"
#include "civil.h"
#include "enemigo.h"
#include "proyectil.h"
#include "misil.h"
#include "naveenemiga.h"
#include "particula.h"
#include "hilofisica.h"
#include "gestorarchivos.h"
#include "audiomanager.h"
#include "estilovisual.h"
#include "partidaguardada.h"
#include <QPainter>
#include <QIODevice>
#include <QDataStream>
#include <QCryptographicHash>
#include <QGraphicsScene>
#include <QGraphicsEllipseItem>
#include <QGraphicsLineItem>
#include <QPen>
#include <QBrush>
#include <QMouseEvent>
#include <QResizeEvent>
#include <QKeyEvent>
#include <QLinearGradient>
#include <cmath>
#include <cstdlib>

const int ANCHO = 900;
const int ALTO = 560;
const int CAPACIDAD = 4;
const int MAX_ZONAS = 48;
const int MAX_DRONES = 64;
const int MAX_TORRETAS = 48;
const int MAX_NAVES = 6;
const int MAX_PARTICULAS = 220;
const double DT = 0.016;

VistaJuego::VistaJuego(QWidget *parent) : QGraphicsView(parent)
{
    escena = new QGraphicsScene(this);
    escena->setSceneRect(0, 0, 10000000, ALTO);
    setScene(escena);

    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setFrameShape(QFrame::NoFrame);
    setMinimumSize(640, 400);
    setMouseTracking(true);
    viewport()->setMouseTracking(true);
    setFocusPolicy(Qt::StrongFocus);
    setViewportUpdateMode(QGraphicsView::FullViewportUpdate);
    escena->setItemIndexMethod(QGraphicsScene::NoIndex);
    setRenderHint(QPainter::Antialiasing);

    heli = nullptr;
    terreno = nullptr;
    camaraX = 0;
    maxCamaraX = 0;

    zonas = new Plataforma *[MAX_ZONAS];
    for (int i = 0; i < MAX_ZONAS; i++)
        zonas[i] = nullptr;

    drones = new Obstaculo *[MAX_DRONES];
    for (int i = 0; i < MAX_DRONES; i++)
        drones[i] = nullptr;

    torretas = new Enemigo *[MAX_TORRETAS];
    for (int i = 0; i < MAX_TORRETAS; i++)
        torretas[i] = nullptr;

    naves = new NaveEnemiga *[MAX_NAVES];
    for (int i = 0; i < MAX_NAVES; i++)
        naves[i] = nullptr;

    misiles = new Misil *[MAX_MISILES];
    for (int i = 0; i < MAX_MISILES; i++)
        misiles[i] = nullptr;

    particulas = new Particula *[MAX_PARTICULAS];
    for (int i = 0; i < MAX_PARTICULAS; i++)
        particulas[i] = nullptr;

    hilo = new HiloFisica(this);
    connect(hilo, SIGNAL(vientoCalculado(double, double)), this, SLOT(recibirViento(double, double)));
    connect(hilo, SIGNAL(radarCalculado(double, int)), this, SLOT(recibirRadar(double, int)));

    timer = new QTimer(this);
    timer->setTimerType(Qt::PreciseTimer);
    connect(timer, SIGNAL(timeout()), this, SLOT(bucle()));

    pausado = false;
    cuentaRegresiva = false;
    terminado = false;
    modoLibre = false;
    mira = escena->addEllipse(-12, -12, 24, 24, QPen(QColor(255, 95, 75), 2), QBrush(Qt::NoBrush));
    miraHorizontal = escena->addLine(-18, 0, 18, 0, QPen(QColor(255, 95, 75), 1));
    miraVertical = escena->addLine(0, -18, 0, 18, QPen(QColor(255, 95, 75), 1));
    mira->setZValue(100);
    miraHorizontal->setZValue(100);
    miraVertical->setZValue(100);
    bengala =
        escena->addEllipse(-5, -5, 10, 10, QPen(QColor(255, 240, 180), 2), QBrush(QColor(255, 120, 40)));
    bengala->setZValue(8);
    bengala->setVisible(false);
    acumulado = 0;
}

VistaJuego::~VistaJuego()
{
    timer->stop();
    liberarMundo();

    delete[] zonas;
    delete[] drones;
    delete[] torretas;
    delete[] misiles;
    delete[] naves;
    delete[] particulas;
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
    for (int i = 0; i < MAX_NAVES; i++) {
        delete naves[i];
        naves[i] = nullptr;
    }
    for (int i = 0; i < MAX_PARTICULAS; i++) {
        delete particulas[i];
        particulas[i] = nullptr;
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
    guardadoActual = false;
    modoLibre = false;
    ultimaEscalada = 0;

    camaraX = 0;
    maxCamaraX = 0;
    esperaNave = 12;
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
    balas = nivel.balasIniciales;
    balasEstaVisita = 0;
    esperaBala = 0;
    bengalas = 0;
    if (nivel.hayMisiles)
        bengalas = 4;
    tiempoBengala = 0;
    bengalaVX = 0;
    bengalaVY = 0;
    bengala->setVisible(false);
    civilesMuertos = 0;
    civilesPerdidos = 0;
    limiteRecarga = 100;
    repostando = false;
    teclaArriba = false;
    teclaIzquierda = false;
    teclaDerecha = false;
    teclaDisparo = false;
    pausado = false;
    cuentaRegresiva = false;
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
    aplicarPersonalizacion();
    crearZonasNuevas();
    objetivoMira = QPointF(heli->x() + 350, heli->y());
    registrar("Despegue: " + nivel.nombre);
    mostrarAviso("Mantén la flecha arriba para despegar. Espacio para disparar.");

    hilo->configurar(nivel.vientoX, nivel.vientoY, nivel.turbulencia);
    centerOn(camaraX + ANCHO / 2, ALTO / 2);
    reanudar();
}

void VistaJuego::iniciarLibre(QString nombrePiloto)
{
    iniciar(3, nombrePiloto);
    modoLibre = true;
    tiempoRestante = 36000;
    nivel.metaCiviles = 999999;
    nivel.intervaloOleada = 10;
    mostrarAviso("MODO LIBRE: sobrevive. La dificultad aumenta cada 30 segundos.");
}

void VistaJuego::continuar(int numeroNivel, QString nombrePiloto, int rescatadosGuardados, int saludGuardada,
                           double combustibleGuardado, int tiempoGuardado, int puntosGuardados)
{
    iniciar(numeroNivel, nombrePiloto);
    rescatados = rescatadosGuardados;
    puntaje = puntosGuardados;
    tiempoRestante = tiempoGuardado;
    heli->setSaludYCombustible(saludGuardada, combustibleGuardado);
    guardadoActual = true;
    registrar("Partida guardada cargada");
    reanudar();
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
    AudioManager::instancia()->detenerRotor();
    hilo->detener();
    pausado = false;
    cuentaRegresiva = false;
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
                    double centro = 95 + rand() % qMax(20, espacio - 60);
                    drones[i] = new Obstaculo(centro, 24 + rand() % 45);
                    drones[i]->setX(x + (creadas % 3) * 40);
                    if (creadas % 2)
                        drones[i]->variante = 1;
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
        crearParticulas(heli->x(), heli->y(), 40, false);
        AudioManager::instancia()->reproducirEfecto("explosion");
        terminar(false, "Aterrizaje demasiado brusco");
        return;
    }
    if (estadoAntes == VOLANDO && heli->getEstado() == ATERRIZADO) {
        esperaEmbarque = 0;
        AudioManager::instancia()->reproducirEfecto("aterrizaje");
    }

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
        terminarRecarga();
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

    if (zona == nullptr || zona->getTipo() != ZONA_COMBUSTIBLE)
        terminarRecarga();

    if (zona == nullptr) {
        esperaEmbarque = 0;
        return;
    }

    if (zona->getTipo() == ZONA_RESCATE && zona->civilesEsperando() > 0) {
        if (cabina.tamano() >= CAPACIDAD) {
            mostrarAviso("Cabina llena: lleva a los civiles a la base H");
            return;
        }
        const double centro = zona->x() + zona->getAncho() / 2;
        if (qAbs(heli->x() - centro) > zona->getAncho() * 0.28) {
            esperaEmbarque = 0;
            mostrarAviso("Centra el helicóptero en la zona R (despega y ajusta).");
            return;
        }
        const double duracion = 0.95 + nivel.numero * 0.25;
        mostrarAviso(
            QString("Embarcando civiles • %1%").arg(qMin(100, int(100 * esperaEmbarque / duracion))));
        esperaEmbarque = esperaEmbarque + DT;
        if (esperaEmbarque >= duracion) {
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
        if (esperaEmbarque >= 0.85) {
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
        QString texto = "Tanque al límite de esta recarga: " + QString::number((int)limiteRecarga) + "%";
        if (heli->getCombustible() < limiteRecarga) {
            heli->repostar(30 * DT, limiteRecarga);
            repostando = true;
            texto = "Repostando combustible... máximo " + QString::number((int)limiteRecarga) + "%";
        }

        if (balas >= 0 && balasEstaVisita < 15 && balas < nivel.balasIniciales) {
            esperaBala = esperaBala + DT;
            if (esperaBala >= 0.15) {
                esperaBala = 0;
                balas++;
                balasEstaVisita++;
            }
        }
        if (balasEstaVisita > 0)
            texto = texto + "   Balas +" + QString::number(balasEstaVisita);
        mostrarAviso(texto);
        if (heli->getCombustible() > 40)
            alertaCombustible = false;
        if (!zona->visitada) {
            zona->visitada = true;
            registrar("Repostaje en estación F");
        }
    }
}

void VistaJuego::terminarRecarga()
{
    if (balasEstaVisita > 0)
        registrar("Munición recargada: +" + QString::number(balasEstaVisita));
    balasEstaVisita = 0;
    esperaBala = 0;

    if (!repostando)
        return;
    repostando = false;
    limiteRecarga = limiteRecarga - 20;
    if (limiteRecarga < 20)
        limiteRecarga = 20;
    registrar("Próxima recarga: máximo " + QString::number((int)limiteRecarga) + "%");
}

void VistaJuego::crearParticulas(double x, double y, int cantidad, bool sangre)
{
    QColor coloresFuego[4] = {QColor(255, 210, 70), QColor(255, 130, 30), QColor(200, 50, 30),
                              QColor(70, 70, 70)};
    QColor coloresSangre[3] = {QColor(170, 10, 10), QColor(120, 0, 0), QColor(210, 30, 30)};

    for (int n = 0; n < cantidad; n++) {
        for (int i = 0; i < MAX_PARTICULAS; i++) {
            if (particulas[i] != nullptr)
                continue;

            double angulo = (rand() % 360) * 3.14159 / 180;
            double rapidez = 60 + rand() % 170;
            double vx = cos(angulo) * rapidez;
            double vy = sin(angulo) * rapidez - 80;
            QColor color = coloresFuego[rand() % 4];
            double tamano = 3 + rand() % 4;
            if (sangre) {
                rapidez = 40 + rand() % 110;
                vx = cos(angulo) * rapidez;
                vy = -fabs(sin(angulo) * rapidez) - 40;
                color = coloresSangre[rand() % 3];
                tamano = 2 + rand() % 3;
            }

            particulas[i] = new Particula(vx, vy, color, tamano, sangre);
            particulas[i]->setPos(x, y);
            escena->addItem(particulas[i]);
            break;
        }
    }
}

void VistaJuego::moverParticulas()
{
    for (int i = 0; i < MAX_PARTICULAS; i++) {
        if (particulas[i] == nullptr)
            continue;

        particulas[i]->mover();
        if (particulas[i]->esSangre() && !particulas[i]->estaPegada()
            && terreno->esSolido(particulas[i]->x(), particulas[i]->y() + 2))
            particulas[i]->pegar();

        if (particulas[i]->expirada() || particulas[i]->x() < camaraX - 100
            || particulas[i]->y() > ALTO + 20) {
            delete particulas[i];
            particulas[i] = nullptr;
        }
    }
}

void VistaJuego::moverZonas()
{
    for (int i = 0; i < MAX_ZONAS; i++) {
        if (zonas[i] == nullptr)
            continue;
        zonas[i]->animar();
        if (zonas[i]->x() + zonas[i]->getAncho() < maxCamaraX - 960) {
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
        if (drones[i]->x() < maxCamaraX - 1000) {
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

void VistaJuego::moverNaves()
{
    esperaNave -= DT;
    if (esperaNave <= 0) {
        for (int i = 0; i < MAX_NAVES; ++i) {
            if (naves[i] == nullptr) {
                naves[i] = new NaveEnemiga(camaraX + ANCHO + 55, 80 + rand() % 300);
                escena->addItem(naves[i]);
                break;
            }
        }
        esperaNave = modoLibre ? qMax(4.0, 13.0 - tiempoJugado / 90.0) : (nivel.numero == 3 ? 7.5 : 12.0);
    }
    for (int i = 0; i < MAX_NAVES; ++i) {
        if (!naves[i])
            continue;
        naves[i]->mover();
        if (naves[i]->listaParaDisparar(heli->x(), heli->y())) {
            double dx = heli->x() - naves[i]->x();
            double dy = heli->y() - naves[i]->y();
            double d = sqrt(dx * dx + dy * dy);
            if (d < 1)
                d = 1;
            Proyectil *bala = new Proyectil(dx / d * (nivel.velocidadBala + 40),
                                            dy / d * (nivel.velocidadBala + 40), false);
            bala->setPos(naves[i]->x() - 34, naves[i]->y() + 7);
            escena->addItem(bala);
            proyectiles.insertar(bala);
        }
        if (naves[i]->x() < camaraX - 80) {
            delete naves[i];
            naves[i] = nullptr;
        } else if (invulnerable <= 0 && heli->getEstado() != DESTRUIDO && naves[i]->collidesWithItem(heli)) {
            crearParticulas(naves[i]->x(), naves[i]->y(), 26, false);
            AudioManager::instancia()->reproducirEfecto("explosion");
            danar(18, "Colisión con nave enemiga");
            delete naves[i];
            naves[i] = nullptr;
        }
    }
}

void VistaJuego::moverTorretas()
{
    for (int i = 0; i < MAX_TORRETAS; i++) {
        if (torretas[i] == nullptr)
            continue;

        if (torretas[i]->x() < maxCamaraX - 1000) {
            delete torretas[i];
            torretas[i] = nullptr;
            continue;
        }

        bool dispara = torretas[i]->listoParaDisparar(heli->x(), heli->y());
        bool visible = torretas[i]->x() > camaraX - 30 && torretas[i]->x() < camaraX + ANCHO + 20;
        if (dispara && visible && heli->getEstado() != DESTRUIDO) {
            double bocaX = torretas[i]->x() + torretas[i]->canonX;
            double bocaY = torretas[i]->y() - 26 + torretas[i]->canonY;
            double dx = heli->x() - bocaX;
            double dy = heli->y() - bocaY;
            double distancia = sqrt(dx * dx + dy * dy);
            if (distancia < 1)
                distancia = 1;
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
                        crearParticulas(torretas[i]->x(), torretas[i]->y() - 18, 30, false);
                        AudioManager::instancia()->reproducirEfecto("explosion");
                        delete torretas[i];
                        torretas[i] = nullptr;
                        derribos++;
                        puntaje = puntaje + 60;
                        registrar("Torreta enemiga destruida");
                    }
                }
            }
            for (int i = 0; i < MAX_DRONES && !borrar; i++) {
                if (drones[i] != nullptr && bala->collidesWithItem(drones[i])) {
                    borrar = true;
                    crearParticulas(bala->x(), bala->y(), 4, false);
                }
            }
            for (int i = 0; i < MAX_NAVES && !borrar; i++) {
                if (naves[i] != nullptr && bala->collidesWithItem(naves[i])) {
                    borrar = true;
                    crearParticulas(naves[i]->x(), naves[i]->y(), 30, false);
                    AudioManager::instancia()->reproducirEfecto("explosion");
                    delete naves[i];
                    naves[i] = nullptr;
                    derribos++;
                    puntaje += 75;
                    registrar("Nave enemiga derribada");
                }
            }
            for (int i = 0; i < MAX_ZONAS && !borrar; i++) {
                if (zonas[i] == nullptr || zonas[i]->getTipo() != ZONA_RESCATE)
                    continue;
                Civil *herido = zonas[i]->civilTocado(bala);
                if (herido != nullptr) {
                    borrar = true;
                    QString nombre = herido->getNombre();
                    crearParticulas(herido->x(), herido->y() - 12, 22, true);
                    zonas[i]->quitarCivil(herido);
                    civilesMuertos++;
                    puntaje = puntaje - 100;
                    if (puntaje < 0)
                        puntaje = 0;
                    registrar(nombre + " murió por tu disparo");
                    mostrarAviso("¡Le disparaste a un civil! -100 pts");
                    if (civilesMuertos >= 3)
                        terminar(false, "Mataste a 3 civiles");
                }
            }
            for (int i = 0; i < MAX_MISILES && !borrar; i++) {
                if (misiles[i] != nullptr && bala->collidesWithItem(misiles[i])) {
                    borrar = true;
                    crearParticulas(misiles[i]->x(), misiles[i]->y(), 18, false);
                    AudioManager::instancia()->reproducirEfecto("explosion");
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
        AudioManager::instancia()->reproducirEfecto("mayday");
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
                hilo->enviarMisil(i, true, misil->x(), misil->y(), misil->getVelocidadX(),
                                  misil->getVelocidadY());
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

        bool fuera = misiles[i]->expirado() || misiles[i]->x() < camaraX - 120 || misiles[i]->y() > ALTO + 60
                     || misiles[i]->y() < -80 || terreno->esSolido(misiles[i]->x(), misiles[i]->y());
        bool golpe = !fuera && tiempoBengala <= 0 && heli->getEstado() != DESTRUIDO
                     && misiles[i]->collidesWithItem(heli);

        if (!fuera && !golpe && tiempoBengala > 0) {
            double bx = bengala->x() - misiles[i]->x();
            double by = bengala->y() - misiles[i]->y();
            if (bx * bx + by * by < 40 * 40) {
                crearParticulas(misiles[i]->x(), misiles[i]->y(), 18, false);
                AudioManager::instancia()->reproducirEfecto("explosion");
                puntaje = puntaje + 40;
                registrar("Misil engañado por bengala");
                fuera = true;
            }
        }

        if (golpe) {
            crearParticulas(misiles[i]->x(), misiles[i]->y(), 18, false);
            AudioManager::instancia()->reproducirEfecto("explosion");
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
    if (balas == 0) {
        mostrarAviso("Sin balas");
        return;
    }

    QPointF boca = heli->mapToScene(40, 4);
    double dx = objetivoMira.x() - boca.x();
    double dy = objetivoMira.y() - boca.y();
    double distancia = sqrt(dx * dx + dy * dy);
    if (distancia < 1.0)
        distancia = 1.0;
    double vx = (dx / distancia) * 650 + heli->getVelocidadX() * 0.5;
    double vy = (dy / distancia) * 650;
    Proyectil *bala = new Proyectil(vx, vy, true);
    bala->setPos(boca);
    escena->addItem(bala);
    proyectiles.insertar(bala);
    recargaArma = 0.2;
    if (balas > 0)
        balas--;
}

void VistaJuego::lanzarBengala()
{
    if (bengalas <= 0 || tiempoBengala > 0 || heli->getEstado() != VOLANDO)
        return;

    bengalas--;
    tiempoBengala = 3.0;
    bengalaVX = heli->getVelocidadX() * 0.3 - 60;
    bengalaVY = -40;
    bengala->setPos(heli->x() - 20, heli->y() + 10);
    bengala->setVisible(true);
    registrar("Bengala lanzada");
}

void VistaJuego::moverBengala()
{
    if (tiempoBengala <= 0)
        return;

    tiempoBengala = tiempoBengala - DT;
    bengalaVY = bengalaVY + 120 * DT;
    bengala->moveBy(bengalaVX * DT, bengalaVY * DT);
    if (rand() % 4 == 0)
        crearParticulas(bengala->x(), bengala->y(), 1, false);

    if (tiempoBengala <= 0) {
        bengala->setVisible(false);
        hilo->enviarSenuelo(false, 0, 0);
    } else {
        hilo->enviarSenuelo(true, bengala->x(), bengala->y());
    }
}

void VistaJuego::danar(int cantidad, QString causa)
{
    if (invulnerable > 0 || heli->getEstado() == DESTRUIDO)
        return;

    heli->recibirDanio(cantidad);
    if (heli->getEstado() != DESTRUIDO)
        AudioManager::instancia()->reproducirEfecto("mayday");
    impactos++;
    invulnerable = 1.0;
    registrar(causa + " (-" + QString::number(cantidad) + ")");

    if (heli->getEstado() == DESTRUIDO) {
        crearParticulas(heli->x(), heli->y(), 40, false);
        AudioManager::instancia()->reproducirEfecto("explosion");
        terminar(false, "Helicóptero derribado");
    }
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
    AudioManager::instancia()->detenerRotor();
    gano = victoria;
    motivo = razon;
    teclaArriba = false;
    teclaIzquierda = false;
    teclaDerecha = false;
    teclaDisparo = false;

    if (!victoria && heli->getEstado() == DESTRUIDO && cabina.tamano() > 0) {
        civilesPerdidos = cabina.tamano();
        registrar(QString::number(civilesPerdidos) + " civil(es) a bordo se perdieron");
    }
    tiempoBengala = 0;
    bengala->setVisible(false);
    hilo->enviarSenuelo(false, 0, 0);

    if (victoria)
        AudioManager::instancia()->reproducirEfecto("victoria");
    else
        AudioManager::instancia()->reproducirEfecto("derrota");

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
    if (cuentaRegresiva) {
        double fraccion = qBound(0.0, relojCuenta.elapsed() / 3000.0, 1.0);
        heli->setOpacity(0.18 + 0.82 * fraccion);
        heli->setScale(0.65 + 0.35 * fraccion);
        heli->animarRotor();
        viewport()->update();
        if (fraccion >= 1) {
            cuentaRegresiva = false;
            heli->setOpacity(1);
            heli->setScale(1);
            relojFisica.restart();
            acumulado = 0;
            hilo->start();
            AudioManager::instancia()->iniciarRotor();
            mostrarAviso("¡De nuevo en el aire!");
        }
        return;
    }
    if (pausado)
        return;

    double transcurrido = relojFisica.restart() / 1000.0;
    if (transcurrido > 0.1)
        transcurrido = 0.1;
    acumulado = acumulado + transcurrido;
    while (acumulado > DT / 2) {
        acumulado = acumulado - DT;
        if (!paso())
            return;
    }

    centerOn(camaraX + ANCHO / 2.0, ALTO / 2.0);
    emit cuadroListo();
}

bool VistaJuego::paso()
{
    if (terminado) {
        tiempoFin = tiempoFin - DT;
        heli->setSubiendo(false);
        heli->actualizar(nivel.gravedad, 0, 0, 0);
        heli->revisarSuelo(terreno->alturaSuelo(heli->x()), 10000);
        moverZonas();
        moverParticulas();
        if (tiempoFin <= 0) {
            timer->stop();
            hilo->detener();
            emit partidaTerminada();
            return false;
        }
        return true;
    }

    tiempoJugado = tiempoJugado + DT;
    tiempoRestante = tiempoRestante - DT;
    if (modoLibre && tiempoJugado - ultimaEscalada >= 30.0) {
        ultimaEscalada = tiempoJugado;
        if (nivel.cadenciaTorreta > 0.42)
            nivel.cadenciaTorreta *= 0.88;
        if (nivel.intervaloOleada > 3.0)
            nivel.intervaloOleada *= 0.86;
        if (nivel.misilesPorOleada < 6)
            nivel.misilesPorOleada++;
        if (nivel.velocidadBala < 620)
            nivel.velocidadBala += 25;
        mostrarAviso("¡PELIGRO! La dificultad ha aumentado.");
        registrar("Escalada de dificultad: " + QString::number((int)(tiempoJugado / 30)));
    }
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

    double limiteIzquierdo = qMax(50.0, maxCamaraX - 920.0 + 50.0);
    if (heli->x() < limiteIzquierdo) {
        heli->setX(limiteIzquierdo);
        heli->frenarX();
    }
    if (heli->x() > camaraX + ANCHO - 60) {
        heli->setX(camaraX + ANCHO - 60);
        heli->frenarX();
    }
    if (heli->y() < 34) {
        heli->setY(34);
        heli->frenarY();
    }

    double camaraObjetivo = heli->x() - 330;
    if (camaraObjetivo < 0)
        camaraObjetivo = 0;
    if (camaraObjetivo > maxCamaraX)
        maxCamaraX = camaraObjetivo;
    double limiteRetorno = maxCamaraX - 920.0;
    if (limiteRetorno < 0)
        limiteRetorno = 0;
    if (camaraObjetivo < limiteRetorno)
        camaraObjetivo = limiteRetorno;
    camaraX = camaraX + (camaraObjetivo - camaraX) * 0.2;
    if (camaraX < limiteRetorno)
        camaraX = limiteRetorno;
    terreno->avanzar(camaraX);
    crearZonasNuevas();
    hilo->enviarHelicoptero(heli->x(), heli->y());

    revisarTerreno();
    if (!terminado) {
        revisarPlataforma();
        moverZonas();
        moverDrones();
        moverNaves();
        moverTorretas();
        moverProyectiles();
        moverBengala();
        moverMisiles();
        moverParticulas();
        enviarRadar();
    }

    if (!alertaCombustible && heli->getCombustible() < 20) {
        alertaCombustible = true;
        registrar("Combustible bajo");
        mostrarAviso("Combustible bajo: busca una estación F");
    }
    if (!modoLibre && tiempoRestante <= 0)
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

    return true;
}

void VistaJuego::keyPressEvent(QKeyEvent *event)
{
    if (event->isAutoRepeat())
        return;

    int tecla = event->key();

    if (cuentaRegresiva || pausado || terminado)
        return;
    if (tecla == Qt::Key_Escape || tecla == Qt::Key_P) {
        if (pausar())
            emit pausaSolicitada();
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
    else if (tecla == Qt::Key_B)
        lanzarBengala();
    else if (tecla == Qt::Key_R && !terminado) {
        if (modoLibre)
            iniciarLibre(piloto);
        else
            iniciar(nivel.numero, piloto);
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

void VistaJuego::mouseMoveEvent(QMouseEvent *event)
{
    objetivoMira = mapToScene(event->pos());
    if (mira) {
        mira->setPos(objetivoMira);
        miraHorizontal->setPos(objetivoMira);
        miraVertical->setPos(objetivoMira);
    }
    QGraphicsView::mouseMoveEvent(event);
}

void VistaJuego::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton && !pausado && !cuentaRegresiva && !terminado)
        teclaDisparo = true;
    QGraphicsView::mousePressEvent(event);
}

void VistaJuego::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton)
        teclaDisparo = false;
    QGraphicsView::mouseReleaseEvent(event);
}

void VistaJuego::resizeEvent(QResizeEvent *event)
{
    QGraphicsView::resizeEvent(event);
    if (viewport()->width() > 0 && viewport()->height() > 0) {
        resetTransform();
        double sx = viewport()->width() / (double)ANCHO;
        double sy = viewport()->height() / (double)ALTO;
        double escala = qMin(sx, sy);
        scale(escala, escala);
        centerOn(camaraX + ANCHO / 2.0, ALTO / 2.0);
    }
}

void VistaJuego::focusOutEvent(QFocusEvent *event)
{
    QGraphicsView::focusOutEvent(event);
    teclaArriba = false;
    teclaIzquierda = false;
    teclaDerecha = false;
    teclaDisparo = false;
    if (event->reason() == Qt::ActiveWindowFocusReason && pausar())
        emit pausaSolicitada();
}

Nivel *VistaJuego::getNivel()
{
    return &nivel;
}
int VistaJuego::getSalud()
{
    return heli ? heli->getSalud() : 0;
}
double VistaJuego::getCombustible()
{
    return heli ? heli->getCombustible() : 0;
}
int VistaJuego::getTiempoRestante()
{
    return tiempoRestante > 0 ? (int)ceil(tiempoRestante) : 0;
}
int VistaJuego::getRescatados()
{
    return rescatados;
}
int VistaJuego::getABordo()
{
    return cabina.tamano();
}
int VistaJuego::getPuntaje()
{
    return puntaje;
}
int VistaJuego::getDerribos()
{
    return derribos;
}
int VistaJuego::getImpactos()
{
    return impactos;
}
int VistaJuego::getSegundos()
{
    return (int)tiempoJugado;
}
double VistaJuego::getVelocidadVertical()
{
    return heli ? heli->getVelocidadY() : 0;
}
QString VistaJuego::getMotivo()
{
    return motivo;
}
bool VistaJuego::getGano()
{
    return gano;
}
bool VistaJuego::getModoLibre()
{
    return modoLibre;
}
PilaEventos *VistaJuego::getBitacora()
{
    return &bitacora;
}
int VistaJuego::getBloquesRam()
{
    return terreno ? terreno->getBloques() : 0;
}
int VistaJuego::getColumnasLiberadas()
{
    return terreno ? terreno->getLiberadas() : 0;
}
int VistaJuego::getProyectiles()
{
    return proyectiles.tamano();
}
int VistaJuego::getBalas()
{
    return balas;
}
int VistaJuego::getBengalas()
{
    return bengalas;
}
int VistaJuego::getCivilesMuertos()
{
    return civilesMuertos;
}
int VistaJuego::getCivilesPerdidos()
{
    return civilesPerdidos;
}
int VistaJuego::getLimiteRecarga()
{
    return (int)limiteRecarga;
}

QString VistaJuego::getRadar()
{
    if (radarDistancia < 0)
        return "Radar: sin objetivos";
    QString lado = "adelante";
    if (radarDireccion < 0)
        lado = "atrás";
    return "Radar: " + QString::number((int)(radarDistancia / 10)) + " m " + lado;
}

QString VistaJuego::getAviso()
{
    if (cuentaRegresiva)
        return "PREPARANDO DESPEGUE";
    if (pausado)
        return "MISIÓN EN PAUSA";
    return aviso;
}

void VistaJuego::aplicarPersonalizacion()
{
    temaFondo = EstiloVisual::fondo();
    if (temaFondo == 0)
        temaFondo = nivel.numero;
    if (heli)
        heli->setSkin(EstiloVisual::skin());
    viewport()->update();
}

bool VistaJuego::pausar()
{
    if (!enCurso() || pausado || cuentaRegresiva)
        return false;
    pausado = true;
    teclaArriba = teclaIzquierda = teclaDerecha = teclaDisparo = false;
    timer->stop();
    hilo->detener();
    AudioManager::instancia()->detenerRotor();
    viewport()->update();
    emit cuadroListo();
    return true;
}

void VistaJuego::reanudar()
{
    if (!heli || terminado)
        return;
    timer->stop();
    hilo->detener();
    AudioManager::instancia()->detenerRotor();
    pausado = false;
    cuentaRegresiva = true;
    teclaArriba = teclaIzquierda = teclaDerecha = teclaDisparo = false;
    aplicarPersonalizacion();
    relojCuenta.restart();
    heli->setOpacity(0.18);
    heli->setScale(0.65);
    setFocus(Qt::OtherFocusReason);
    timer->start(16);
    viewport()->update();
}

void VistaJuego::drawBackground(QPainter *painter, const QRectF &rect)
{
    Q_UNUSED(rect);
    QRectF visible = mapToScene(viewport()->rect()).boundingRect();
    EstiloVisual::paisaje(*painter, visible, temaFondo, camaraX);
    if (heli && relampago > 0)
        painter->fillRect(visible, QColor(210, 230, 255, 65));
}

void VistaJuego::drawForeground(QPainter *painter, const QRectF &rect)
{
    Q_UNUSED(rect);
    if (!cuentaRegresiva)
        return;
    painter->save();
    painter->resetTransform();
    QRect r = viewport()->rect();
    painter->fillRect(r, QColor(5, 16, 26, 95));
    QPointF c = r.center();
    painter->setRenderHint(QPainter::Antialiasing);
    painter->setBrush(QColor(9, 27, 40, 230));
    painter->setPen(QPen(QColor("#5fd6c7"), 2));
    painter->drawRoundedRect(QRectF(c.x() - 146, c.y() - 112, 292, 224), 18, 18);
    int quedan = qMax(1, 3 - int(relojCuenta.elapsed() / 1000));
    painter->setFont(QFont("Sans Serif", 13, QFont::DemiBold));
    painter->setPen(QColor("#90cbd6"));
    painter->drawText(QRectF(c.x() - 140, c.y() - 93, 280, 30), Qt::AlignCenter, "REANUDANDO MISIÓN");
    painter->setFont(QFont("Sans Serif", 72, QFont::Bold));
    painter->setPen(QColor("#f1ffff"));
    painter->drawText(QRectF(c.x() - 100, c.y() - 64, 200, 130), Qt::AlignCenter, QString::number(quedan));
    painter->setPen(Qt::NoPen);
    painter->setBrush(QColor("#23475a"));
    painter->drawRoundedRect(QRectF(c.x() - 110, c.y() + 76, 220, 6), 3, 3);
    painter->setBrush(QColor("#62e0c9"));
    painter->drawRoundedRect(
        QRectF(c.x() - 110, c.y() + 76, 220 * qBound(0., relojCuenta.elapsed() / 3000., 1.), 6), 3, 3);
    painter->restore();
}

bool VistaJuego::guardarPartida()
{
    if (!heli || terminado || !pausado)
        return false;
    QByteArray contenido;
    QDataStream s(&contenido, QIODevice::WriteOnly);
    s.setVersion(QDataStream::Qt_6_0);
    s << quint32(0x48525234) << nivel.numero << modoLibre << camaraX << maxCamaraX << tiempoRestante
      << tiempoJugado << rescatados << puntaje << derribos << impactos << numeroCivil << esperaEmbarque
      << recargaArma << invulnerable << esperaOleada << esperaNave << esperaLanzamiento
      << esperaSinCombustible << reparacion << ultimaEscalada << nivel.cadenciaTorreta
      << nivel.intervaloOleada << nivel.misilesPorOleada << nivel.velocidadBala << balas << civilesMuertos
      << limiteRecarga << repostando << balasEstaVisita << esperaBala << bengalas << civilesPerdidos;
    s << heli->pos() << heli->velocidadX << heli->velocidadY << heli->angulo << heli->salud
      << heli->combustible << heli->estado << heli->giroRotor;
    s << terreno->primeraColumna << terreno->liberadas << terreno->altoSuelo << qint8(terreno->estructura)
      << terreno->anchoEstructura << terreno->columnaActual << terreno->altoEdificio << terreno->posPatron;
    for (int c = 0; c < COLUMNAS; c++)
        for (int f = 0; f < FILAS; f++)
            s << terreno->mapa[c][f];
    auto escribirCivil = [&s](Civil *c) {
        s << c->nombre << c->ropa << c->movimiento;
    };
    s << cabina.tamano();
    for (NodoRescate *n = cabina.primero(); n; n = n->siguiente)
        escribirCivil(n->civil);
    for (int i = 0; i < MAX_ZONAS; i++) {
        Plataforma *z = zonas[i];
        s << bool(z);
        if (!z)
            continue;
        s << z->pos() << z->tipo << z->anchoZona << z->visitada << z->parpadeo << z->civilesEsperando();
        for (NodoRescate *n = z->esperando.primero(); n; n = n->siguiente)
            escribirCivil(n->civil);
    }
    for (int i = 0; i < MAX_DRONES; i++) {
        Obstaculo *d = drones[i];
        s << bool(d);
        if (d)
            s << d->pos() << d->centro << d->amplitud << d->tiempo << d->variante;
    }
    for (int i = 0; i < MAX_TORRETAS; i++) {
        Enemigo *e = torretas[i];
        s << bool(e);
        if (e)
            s << e->pos() << e->cadencia << e->recarga << e->vida << e->canonX << e->canonY;
    }
    for (int i = 0; i < MAX_NAVES; i++) {
        NaveEnemiga *n = naves[i];
        s << bool(n);
        if (n)
            s << n->pos() << n->origenY << n->fase << n->recarga;
    }
    for (int i = 0; i < MAX_MISILES; i++) {
        Misil *m = misiles[i];
        s << bool(m);
        if (m)
            s << m->pos() << m->velocidadX << m->velocidadY << m->vida << m->rotation();
    }
    s << colaMisiles.tamano() << proyectiles.tamano();
    for (NodoProyectil *n = proyectiles.primero(); n; n = n->siguiente) {
        Proyectil *p = n->proyectil;
        s << p->pos() << p->velocidadX << p->velocidadY << p->vida << p->jugador;
    }
    s << bitacora.tamano();
    for (NodoEvento *n = bitacora.tope(); n; n = n->debajo)
        s << n->texto << n->segundo;
    if (s.status() != QDataStream::Ok)
        return false;
    QByteArray datos = QCryptographicHash::hash(contenido, QCryptographicHash::Sha256) + contenido;
    if (!PartidaGuardada::escribir(piloto, datos))
        return false;
    guardadoActual = true;
    return true;
}

bool VistaJuego::cargarEstado(QString nombrePiloto)
{
    const QByteArray datos = PartidaGuardada::leer(nombrePiloto);
    if (datos.size() < 40 || datos.size() > 8000000)
        return false;
    const QByteArray contenido = datos.mid(32);
    if (QCryptographicHash::hash(contenido, QCryptographicHash::Sha256) != datos.left(32))
        return false;
    QDataStream s(contenido);
    s.setVersion(QDataStream::Qt_6_0);
    quint32 magia = 0;
    int numero = 0;
    bool libre = false;
    s >> magia >> numero >> libre;
    if (magia != 0x48525234 || numero < 1 || numero > 3)
        return false;
    iniciar(numero, nombrePiloto);
    timer->stop();
    hilo->detener();
    AudioManager::instancia()->detenerRotor();
    liberarMundo();
    bitacora.vaciar();
    crearMundo();
    modoLibre = libre;
    if (libre)
        nivel.metaCiviles = 999999;
    auto fallo = [this]() {
        detener();
        liberarMundo();
        return false;
    };
    s >> camaraX >> maxCamaraX >> tiempoRestante >> tiempoJugado >> rescatados >> puntaje >> derribos
        >> impactos >> numeroCivil >> esperaEmbarque >> recargaArma >> invulnerable >> esperaOleada
        >> esperaNave >> esperaLanzamiento >> esperaSinCombustible >> reparacion >> ultimaEscalada
        >> nivel.cadenciaTorreta >> nivel.intervaloOleada >> nivel.misilesPorOleada >> nivel.velocidadBala
        >> balas >> civilesMuertos >> limiteRecarga >> repostando >> balasEstaVisita >> esperaBala >> bengalas
        >> civilesPerdidos;
    QPointF pos;
    s >> pos >> heli->velocidadX >> heli->velocidadY >> heli->angulo >> heli->salud >> heli->combustible
        >> heli->estado >> heli->giroRotor;
    heli->setPos(pos);
    heli->setRotation(heli->angulo);
    qint8 estructura = 0;
    terreno->prepareGeometryChange();
    s >> terreno->primeraColumna >> terreno->liberadas >> terreno->altoSuelo >> estructura
        >> terreno->anchoEstructura >> terreno->columnaActual >> terreno->altoEdificio >> terreno->posPatron;
    terreno->estructura = char(estructura);
    terreno->cantidadPendiente = 0;
    terreno->inicioPendiente = 0;
    terreno->hayZona = false;
    if (terreno->primeraColumna < 0 || terreno->primeraColumna > 500000 || terreno->posPatron < 0
        || terreno->altoSuelo < 3 || terreno->altoSuelo > 6 || heli->estado < 0 || heli->estado > 1
        || heli->salud <= 0)
        return fallo();
    for (int c = 0; c < COLUMNAS; c++)
        for (int f = 0; f < FILAS; f++)
            s >> terreno->mapa[c][f];
    auto leerCivil = [this, &s]() {
        Civil *c = new Civil(0);
        s >> c->nombre >> c->ropa >> c->movimiento;
        escena->addItem(c);
        return c;
    };
    int cantidad = 0;
    s >> cantidad;
    if (cantidad < 0 || cantidad > CAPACIDAD)
        return fallo();
    for (int i = 0; i < cantidad; i++) {
        Civil *c = leerCivil();
        c->setVisible(false);
        cabina.encolar(c);
    }
    for (int i = 0; i < MAX_ZONAS; i++) {
        bool activo = false;
        s >> activo;
        if (!activo)
            continue;
        int tipo = 0, parpadeo = 0;
        double ancho = 0;
        bool visitada = false;
        s >> pos >> tipo >> ancho >> visitada >> parpadeo >> cantidad;
        if (s.status() != QDataStream::Ok || cantidad < 0 || cantidad > 40 || tipo < ZONA_RESCATE
            || tipo > ZONA_COMBUSTIBLE || ancho < 1 || ancho > 500)
            return fallo();
        Plataforma *z = new Plataforma(tipo, ancho);
        zonas[i] = z;
        escena->addItem(z);
        z->setPos(pos);
        z->visitada = visitada;
        z->parpadeo = parpadeo;
        for (int j = 0; j < cantidad; j++)
            z->agregarCivil(leerCivil());
    }
    for (int i = 0; i < MAX_DRONES; i++) {
        bool activo = false;
        s >> activo;
        if (!activo)
            continue;
        double centro = 0, amplitud = 0, tiempo = 0;
        int variante = 0;
        s >> pos >> centro >> amplitud >> tiempo >> variante;
        if (s.status() != QDataStream::Ok)
            return fallo();
        Obstaculo *d = new Obstaculo(centro, amplitud);
        drones[i] = d;
        d->setPos(pos);
        d->tiempo = tiempo;
        d->variante = variante;
        escena->addItem(d);
    }
    for (int i = 0; i < MAX_TORRETAS; i++) {
        bool activo = false;
        s >> activo;
        if (!activo)
            continue;
        double cadencia = 0, recarga = 0, cx = 0, cy = 0;
        int vida = 0;
        s >> pos >> cadencia >> recarga >> vida >> cx >> cy;
        if (s.status() != QDataStream::Ok)
            return fallo();
        Enemigo *e = new Enemigo(cadencia);
        torretas[i] = e;
        e->setPos(pos);
        e->recarga = recarga;
        e->vida = vida;
        e->canonX = cx;
        e->canonY = cy;
        escena->addItem(e);
    }
    for (int i = 0; i < MAX_NAVES; i++) {
        bool activo = false;
        s >> activo;
        if (!activo)
            continue;
        double origen = 0, fase = 0, recarga = 0;
        s >> pos >> origen >> fase >> recarga;
        if (s.status() != QDataStream::Ok)
            return fallo();
        NaveEnemiga *n = new NaveEnemiga(pos.x(), pos.y());
        naves[i] = n;
        n->origenY = origen;
        n->fase = fase;
        n->recarga = recarga;
        escena->addItem(n);
    }
    hilo->configurar(nivel.vientoX, nivel.vientoY, nivel.turbulencia);
    hilo->enviarHelicoptero(heli->x(), heli->y());
    for (int i = 0; i < MAX_MISILES; i++) {
        bool activo = false;
        s >> activo;
        if (!activo)
            continue;
        double vx = 0, vy = 0, vida = 0, rot = 0;
        s >> pos >> vx >> vy >> vida >> rot;
        if (s.status() != QDataStream::Ok)
            return fallo();
        Misil *m = new Misil();
        misiles[i] = m;
        m->ranura = i;
        m->setPos(pos);
        m->setVelocidad(vx, vy);
        m->vida = vida;
        m->setRotation(rot);
        escena->addItem(m);
        hilo->enviarMisil(i, true, pos.x(), pos.y(), vx, vy);
    }
    int cantMisiles = 0, cantProyectiles = 0;
    s >> cantMisiles >> cantProyectiles;
    if (cantMisiles < 0 || cantMisiles > 10000 || cantProyectiles < 0 || cantProyectiles > 10000)
        return fallo();
    for (int i = 0; i < cantMisiles; i++)
        colaMisiles.encolar(new Misil());
    Proyectil **orden = new Proyectil *[cantProyectiles];
    for (int i = 0; i < cantProyectiles; i++) {
        double vx = 0, vy = 0, vida = 0;
        bool jugador = false;
        s >> pos >> vx >> vy >> vida >> jugador;
        Proyectil *p = new Proyectil(vx, vy, jugador);
        p->setPos(pos);
        p->vida = vida;
        escena->addItem(p);
        orden[i] = p;
    }
    for (int i = cantProyectiles - 1; i >= 0; i--)
        proyectiles.insertar(orden[i]);
    delete[] orden;
    s >> cantidad;
    if (cantidad < 0 || cantidad > 100000)
        return fallo();
    PilaEventos inversa;
    for (int i = 0; i < cantidad; i++) {
        QString texto;
        int segundo = 0;
        s >> texto >> segundo;
        inversa.apilar(texto, segundo);
    }
    while (!inversa.vacia()) {
        NodoEvento *n = inversa.tope();
        bitacora.apilar(n->texto, n->segundo);
        inversa.desapilar();
    }
    if (s.status() != QDataStream::Ok || !s.atEnd())
        return fallo();
    centerOn(camaraX + ANCHO / 2, ALTO / 2);
    enviarRadar();
    guardadoActual = true;
    registrar("Partida restaurada");
    reanudar();
    emit cuadroListo();
    return true;
}
