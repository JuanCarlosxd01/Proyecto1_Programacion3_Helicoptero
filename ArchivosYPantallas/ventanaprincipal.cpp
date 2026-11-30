#include "ventanaprincipal.h"
#include "menuprincipal.h"
#include "pantallainstrucciones.h"
#include "seleccionmision.h"
#include "pantallaresultado.h"
#include "pantallarecords.h"
#include "ventanajuego.h"
#include "vistajuego.h"
#include "gestorarchivos.h"
#include <QCloseEvent>
#include <QStackedWidget>
#include <QVBoxLayout>

VentanaPrincipal::VentanaPrincipal(QWidget *parent) : QWidget(parent)
{
    setWindowTitle("Helicopter Rescue");
    setFixedSize(920, 660);
    nivelActual = 1;

    menu = new MenuPrincipal(this);
    instrucciones = new PantallaInstrucciones(this);
    seleccion = new SeleccionMision(this);
    resultado = new PantallaResultado(this);
    records = new PantallaRecords(this);
    juego = new VentanaJuego(this);

    pantallas = new QStackedWidget(this);
    pantallas->addWidget(menu);
    pantallas->addWidget(instrucciones);
    pantallas->addWidget(seleccion);
    pantallas->addWidget(resultado);
    pantallas->addWidget(records);
    pantallas->addWidget(juego);
    pantallas->setCurrentWidget(menu);

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->addWidget(pantallas);

    connect(menu, SIGNAL(jugar()), this, SLOT(mostrarSeleccion()));
    connect(menu, SIGNAL(instrucciones()), this, SLOT(mostrarInstrucciones()));
    connect(menu, SIGNAL(records()), this, SLOT(mostrarRecords()));
    connect(menu, SIGNAL(salir()), this, SLOT(close()));

    connect(instrucciones, SIGNAL(volver()), this, SLOT(mostrarMenu()));
    connect(records, SIGNAL(volver()), this, SLOT(mostrarMenu()));
    connect(seleccion, SIGNAL(volver()), this, SLOT(mostrarMenu()));
    connect(seleccion, SIGNAL(iniciarNivel(int,QString)), this, SLOT(jugarNivel(int,QString)));
    connect(seleccion, SIGNAL(continuarPartida(QString)), this, SLOT(continuarPartida(QString)));

    connect(juego, SIGNAL(volverAlMenu()), this, SLOT(salirDelJuego()));
    connect(juego, SIGNAL(partidaTerminada()), this, SLOT(finalizarPartida()));

    connect(resultado, SIGNAL(siguienteNivel()), this, SLOT(siguienteNivel()));
    connect(resultado, SIGNAL(reintentar()), this, SLOT(reintentarNivel()));
    connect(resultado, SIGNAL(irAlMenu()), this, SLOT(mostrarMenu()));
}

void VentanaPrincipal::mostrarMenu()
{
    pantallas->setCurrentWidget(menu);
}

void VentanaPrincipal::mostrarSeleccion()
{
    seleccion->preparar(pilotoActual);
    pantallas->setCurrentWidget(seleccion);
}

void VentanaPrincipal::mostrarInstrucciones()
{
    pantallas->setCurrentWidget(instrucciones);
}

void VentanaPrincipal::mostrarRecords()
{
    pantallas->setCurrentWidget(records);
}

void VentanaPrincipal::jugarNivel(int nivel, QString piloto)
{
    pilotoActual = piloto;
    nivelActual = nivel;
    pantallas->setCurrentWidget(juego);
    juego->iniciar(nivel, piloto);
}

void VentanaPrincipal::continuarPartida(QString piloto)
{
    GestorArchivos archivos;
    int nivel, rescatados, salud, tiempo, puntos;
    double combustible;

    if (!archivos.cargarPartida(piloto, nivel, rescatados, salud, combustible, tiempo, puntos))
        return;

    archivos.borrarPartida(piloto);
    pilotoActual = piloto;
    nivelActual = nivel;
    pantallas->setCurrentWidget(juego);
    juego->continuar(nivel, piloto, rescatados, salud, combustible, tiempo, puntos);
}

void VentanaPrincipal::salirDelJuego()
{
    juego->detener();
    pantallas->setCurrentWidget(menu);
}

void VentanaPrincipal::finalizarPartida()
{
    VistaJuego *vista = juego->getVista();
    GestorArchivos archivos;

    archivos.agregarRecord(pilotoActual, nivelActual, vista->getPuntaje(), vista->getSegundos());

    Jugador jugador = archivos.cargarJugador(pilotoActual);
    jugador.registrarPartida(nivelActual, vista->getGano(), vista->getPuntaje());
    archivos.guardarJugador(jugador);

    resultado->mostrar(vista->getGano(), vista->getMotivo(), nivelActual, vista->getNivel()->nombre,
                       vista->getRescatados(), vista->getNivel()->metaCiviles, vista->getPuntaje(),
                       vista->getSegundos(), vista->getDerribos(), vista->getImpactos(), vista->getSalud(),
                       vista->getBitacora());
    pantallas->setCurrentWidget(resultado);
}

void VentanaPrincipal::siguienteNivel()
{
    jugarNivel(nivelActual + 1, pilotoActual);
}

void VentanaPrincipal::reintentarNivel()
{
    jugarNivel(nivelActual, pilotoActual);
}

void VentanaPrincipal::closeEvent(QCloseEvent *event)
{
    juego->detener();
    QWidget::closeEvent(event);
}
