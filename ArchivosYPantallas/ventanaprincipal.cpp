#include "ventanaprincipal.h"
#include "menuprincipal.h"
#include "pantallainstrucciones.h"
#include "seleccionmision.h"
#include "pantallaresultado.h"
#include "pantallarecords.h"
#include "ventanajuego.h"
#include "vistajuego.h"
#include "gestorarchivos.h"
#include "dialogocuenta.h"
#include "dialogoconfiguracion.h"
#include "audiomanager.h"
#include "partidaguardada.h"
#include "estilovisual.h"
#include "helicoptero.h"
#include <QComboBox>
#include <QLabel>
#include <QPainter>
#include <QPushButton>
#include <QMessageBox>
#include <QHBoxLayout>
#include <QCloseEvent>
#include <QStackedWidget>
#include <QVBoxLayout>
#include <QShortcut>
#include <QResizeEvent>
#include "escala.h"
#include "iconoperfil.h"
#include "cuentausuario.h"
#include "dialogoavatar.h"
#include "dialogoclave.h"
#include <QTimer>
#include <QKeySequence>

void VentanaPrincipal::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);
    double factor = width() / 1280.0;
    if (height() / 800.0 < factor)
        factor = height() / 800.0;
    if (factor < 1)
        factor = 1;
    if (factor > 2.5)
        factor = 2.5;
    if (factor - escalaActual > 0.02 || escalaActual - factor > 0.02) {
        escalaActual = factor;
        Escala::aplicar(pantallas, factor);
    }
    colocarPerfil();
}

VentanaPrincipal::VentanaPrincipal(QWidget *parent) : QWidget(parent)
{
    perfil = nullptr;
    escalaActual = 1;
    setWindowTitle("Helicopter Rescue");
    resize(1280, 800);
    QShortcut *pantallaCompleta = new QShortcut(QKeySequence(Qt::Key_F11), this);
    connect(pantallaCompleta, &QShortcut::activated, this, [this]() {
        if (isFullScreen())
            showNormal();
        else
            showFullScreen();
    });
    nivelActual = 1;
    invitadoActual = true;
    escalaActual = 1;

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

    connect(menu, &MenuPrincipal::personalizacion, this, &VentanaPrincipal::abrirPersonalizacion);
    connect(menu, &MenuPrincipal::continuarDirecto, this, &VentanaPrincipal::continuarDirecto);
    connect(menu, SIGNAL(jugar()), this, SLOT(mostrarSeleccion()));
    connect(menu, SIGNAL(instrucciones()), this, SLOT(mostrarInstrucciones()));
    connect(menu, SIGNAL(records()), this, SLOT(mostrarRecords()));
    connect(menu, SIGNAL(configuracion()), this, SLOT(abrirConfiguracion()));
    connect(menu, SIGNAL(cuenta()), this, SLOT(abrirCuenta()));
    connect(menu, SIGNAL(modoLibre()), this, SLOT(iniciarModoLibre()));
    connect(menu, SIGNAL(cerrarSesion()), this, SLOT(cerrarSesion()));
    connect(menu, SIGNAL(borrarCuenta()), this, SLOT(borrarCuenta()));
    connect(menu, SIGNAL(cambiarClave()), this, SLOT(cambiarClave()));

    perfil = new IconoPerfil(this);
    connect(perfil, SIGNAL(pulsado()), this, SLOT(clicPerfil()));
    connect(pantallas, SIGNAL(currentChanged(int)), this, SLOT(cambioDePantalla(int)));
    actualizarPerfil();
    colocarPerfil();
    QTimer::singleShot(300, this, [this]() {
        abrirCuenta();
    });
    connect(menu, SIGNAL(salir()), this, SLOT(close()));

    connect(instrucciones, SIGNAL(volver()), this, SLOT(mostrarMenu()));
    connect(records, SIGNAL(volver()), this, SLOT(mostrarMenu()));
    connect(seleccion, SIGNAL(volver()), this, SLOT(mostrarMenu()));
    connect(seleccion, SIGNAL(iniciarNivel(int, QString)), this, SLOT(jugarNivel(int, QString)));
    connect(seleccion, SIGNAL(continuarPartida(QString)), this, SLOT(continuarPartida(QString)));

    connect(juego, SIGNAL(volverAlMenu()), this, SLOT(salirDelJuego()));
    connect(juego, SIGNAL(partidaTerminada()), this, SLOT(finalizarPartida()));

    connect(resultado, SIGNAL(siguienteNivel()), this, SLOT(siguienteNivel()));
    connect(resultado, SIGNAL(reintentar()), this, SLOT(reintentarNivel()));
    connect(resultado, SIGNAL(irAlMenu()), this, SLOT(mostrarMenu()));
    AudioManager::instancia()->reproducirMusicaMenu();
}

void VentanaPrincipal::abrirConfiguracion()
{
    DialogoConfiguracion dialogo(this);
    dialogo.exec();
}

bool VentanaPrincipal::abrirCuenta()
{
    QString sesion = "";
    if (!invitadoActual)
        sesion = pilotoActual;
    DialogoCuenta dialogo(this, true, sesion);
    if (dialogo.exec() != QDialog::Accepted)
        return false;
    pilotoActual = dialogo.usuario();
    invitadoActual = dialogo.esInvitado();
    actualizarPerfil();
    return true;
}

void VentanaPrincipal::actualizarPerfil()
{
    int avatar = -1;
    if (!invitadoActual)
        avatar = CuentaUsuario::avatar(pilotoActual);
    perfil->setPerfil(pilotoActual, avatar, invitadoActual);
}

void VentanaPrincipal::colocarPerfil()
{
    if (perfil == nullptr)
        return;
    perfil->setEscala(escalaActual);
    perfil->move(width() - perfil->width() - (int)(64 * escalaActual), (int)(22 * escalaActual));
    perfil->raise();
}

void VentanaPrincipal::cambioDePantalla(int)
{
    perfil->setVisible(pantallas->currentWidget() != juego);
    perfil->raise();
}

void VentanaPrincipal::cerrarSesion()
{
    if (invitadoActual) {
        QMessageBox::information(this, "Cerrar sesión", "No hay ninguna cuenta con sesión iniciada.");
        return;
    }
    QString anterior = pilotoActual;
    pilotoActual = "";
    invitadoActual = true;
    actualizarPerfil();
    QMessageBox::information(this, "Cerrar sesión", "Se cerró la sesión de " + anterior + ".");
}

void VentanaPrincipal::borrarCuenta()
{
    if (invitadoActual) {
        QMessageBox::information(this, "Borrar cuenta", "No hay ninguna cuenta con sesión iniciada.");
        return;
    }
    QMessageBox::StandardButton respuesta = QMessageBox::question(
        this, "Borrar cuenta",
        "Se borrará la cuenta " + pilotoActual
            + " y su partida guardada. Esta acción no se puede deshacer.\n\n¿Continuar?");
    if (respuesta != QMessageBox::Yes)
        return;
    QString cuenta = pilotoActual;
    CuentaUsuario::borrar(cuenta);
    PartidaGuardada::borrar(cuenta);
    pilotoActual = "";
    invitadoActual = true;
    actualizarPerfil();
    QMessageBox::information(this, "Borrar cuenta", "La cuenta " + cuenta + " fue borrada.");
}

void VentanaPrincipal::cambiarClave()
{
    if (invitadoActual) {
        QMessageBox::information(this, "Cambiar contraseña", "Primero inicia sesión con una cuenta.");
        return;
    }
    DialogoClave dialogo(pilotoActual, this);
    if (dialogo.exec() == QDialog::Accepted)
        QMessageBox::information(this, "Cambiar contraseña", "La contraseña se cambió correctamente.");
}

void VentanaPrincipal::clicPerfil()
{
    if (invitadoActual) {
        abrirCuenta();
        return;
    }
    DialogoAvatar selector(this);
    if (selector.exec() == QDialog::Accepted) {
        CuentaUsuario::guardarAvatar(pilotoActual, selector.elegido());
        actualizarPerfil();
    }
}

void VentanaPrincipal::iniciarModoLibre()
{
    if (!abrirCuenta())
        return;
    lanzarModoLibre();
}

void VentanaPrincipal::lanzarModoLibre()
{
    nivelActual = 3;
    juego->getVista()->setPermitirGuardado(!invitadoActual);
    pantallas->setCurrentWidget(juego);
    juego->iniciarLibre(pilotoActual);
    AudioManager::instancia()->reproducirMusicaNivel(3);
}

void VentanaPrincipal::mostrarMenu()
{
    juego->detener();
    pantallas->setCurrentWidget(menu);
    AudioManager::instancia()->reproducirMusicaMenu();
}

void VentanaPrincipal::mostrarSeleccion()
{
    if (!abrirCuenta())
        return;
    seleccion->preparar(pilotoActual, invitadoActual);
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
    juego->getVista()->setPermitirGuardado(!invitadoActual);
    pantallas->setCurrentWidget(juego);
    juego->iniciar(nivel, piloto);
    AudioManager::instancia()->reproducirMusicaNivel(nivel);
}

void VentanaPrincipal::continuarPartida(QString piloto)
{
    GestorArchivos archivos;
    int nivel, rescatados, salud, tiempo, puntos;
    double combustible;

    if (invitadoActual) {
        QMessageBox::information(this, "Continuar misión", "Las partidas de invitado no se guardan.");
        return;
    }
    juego->getVista()->setPermitirGuardado(true);
    if (PartidaGuardada::existe(piloto)) {
        pilotoActual = piloto;
        pantallas->setCurrentWidget(juego);
        if (juego->getVista()->cargarEstado(piloto)) {
            nivelActual = juego->getVista()->getNivel()->numero;
            AudioManager::instancia()->reproducirMusicaNivel(nivelActual);
            return;
        }
        mostrarMenu();
        QMessageBox::warning(this, "Partida guardada", "No se pudo restaurar el archivo de partida.");
        return;
    }
    if (!archivos.cargarPartida(piloto, nivel, rescatados, salud, combustible, tiempo, puntos)) {
        QMessageBox::information(this, "Continuar misión", "Este piloto no tiene una partida guardada.");
        return;
    }
    pilotoActual = piloto;
    nivelActual = nivel;
    pantallas->setCurrentWidget(juego);
    juego->continuar(nivel, piloto, rescatados, salud, combustible, tiempo, puntos);
    AudioManager::instancia()->reproducirMusicaNivel(nivel);
}

void VentanaPrincipal::salirDelJuego()
{
    juego->detener();
    pantallas->setCurrentWidget(menu);
    AudioManager::instancia()->reproducirMusicaMenu();
}

void VentanaPrincipal::finalizarPartida()
{
    VistaJuego *vista = juego->getVista();
    GestorArchivos archivos;

    if (vista->tieneGuardadoActual()) {
        PartidaGuardada::borrar(pilotoActual);
        archivos.borrarPartida(pilotoActual);
    }
    if (!invitadoActual && vista->getModoLibre()) {
        archivos.agregarRecord(pilotoActual, vista->getFaseLibre() + 1, vista->getPuntaje(),
                               vista->getSegundos(), true);
    } else if (!invitadoActual) {
        archivos.agregarRecord(pilotoActual, nivelActual, vista->getPuntaje(), vista->getSegundos());
        Jugador jugador = archivos.cargarJugador(pilotoActual);
        jugador.registrarPartida(nivelActual, vista->getGano(), vista->getPuntaje());
        archivos.guardarJugador(jugador);
    }

    resultado->mostrar(vista->getGano(), vista->getMotivo(), nivelActual,
                       vista->getModoLibre() ? "Modo Libre" : vista->getNivel()->nombre,
                       vista->getRescatados(), vista->getModoLibre() ? 0 : vista->getNivel()->metaCiviles,
                       vista->getPuntaje(), vista->getSegundos(), vista->getDerribos(), vista->getImpactos(),
                       vista->getSalud(), vista->getBitacora(), vista->getCivilesMuertos(),
                       vista->getCivilesPerdidos());
    pantallas->setCurrentWidget(resultado);
}

void VentanaPrincipal::siguienteNivel()
{
    jugarNivel(nivelActual + 1, pilotoActual);
}

void VentanaPrincipal::reintentarNivel()
{
    if (juego->getVista()->getModoLibre())
        lanzarModoLibre();
    else
        jugarNivel(nivelActual, pilotoActual);
}

void VentanaPrincipal::closeEvent(QCloseEvent *event)
{
    if (pantallas->currentWidget() == juego && juego->getVista()->enCurso()) {
        VistaJuego *v = juego->getVista();
        if (v->enCuentaRegresiva()) {
            event->ignore();
            return;
        }
        v->pausar();
        if (!v->puedeGuardar()) {
            if (QMessageBox::question(
                    this, "Cerrar juego",
                    "Estás en modo invitado y la partida no se guardará. ¿Cerrar de todos modos?")
                != QMessageBox::Yes) {
                v->reanudar();
                event->ignore();
                return;
            }
            juego->detener();
            QWidget::closeEvent(event);
            return;
        }
        QMessageBox box(QMessageBox::Question, "Cerrar juego", "¿Guardar la misión antes de cerrar?",
                        QMessageBox::Save | QMessageBox::Discard | QMessageBox::Cancel, this);
        int r = box.exec();
        if (r == QMessageBox::Cancel) {
            v->reanudar();
            event->ignore();
            return;
        }
        if (r == QMessageBox::Save && !v->guardarPartida()) {
            QMessageBox::warning(this, "Guardar", "No se pudo guardar la misión.");
            v->reanudar();
            event->ignore();
            return;
        }
    }
    juego->detener();
    QWidget::closeEvent(event);
}

void VentanaPrincipal::continuarDirecto()
{
    DialogoCuenta dialogo(this, false);
    if (dialogo.exec() != QDialog::Accepted)
        return;
    QString cuenta = dialogo.usuario();
    GestorArchivos archivos;
    int nivel, rescatados, salud, tiempo, puntos;
    double combustible;
    if (!PartidaGuardada::existe(cuenta)
        && !archivos.cargarPartida(cuenta, nivel, rescatados, salud, combustible, tiempo, puntos)) {
        QMessageBox::information(this, "Continuar misión",
                                 "La cuenta " + cuenta + " no tiene una partida guardada.");
        return;
    }
    pilotoActual = cuenta;
    invitadoActual = false;
    actualizarPerfil();
    continuarPartida(cuenta);
}

namespace {
class VistaPersonalizacion : public QWidget
{
public:
    int skin = 0, tema = 0;
    explicit VistaPersonalizacion(QWidget *p) : QWidget(p) { setMinimumSize(490, 260); }

protected:
    void paintEvent(QPaintEvent *) override
    {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);
        EstiloVisual::paisaje(p, QRectF(rect()), tema == 0 ? 1 : tema);
        p.setPen(QPen(QColor("#65dccc"), 2));
        p.setBrush(Qt::NoBrush);
        p.drawRoundedRect(QRectF(rect()).adjusted(2, 2, -2, -2), 10, 10);
        p.save();
        p.translate(width() * .52, height() * .48);
        p.scale(4.4, 4.4);
        Helicoptero heli;
        heli.setSkin(skin);
        heli.paint(&p, nullptr, nullptr);
        p.restore();
        p.setFont(QFont("Sans Serif", 11, QFont::DemiBold));
        p.setPen(QColor("#e4f4ff"));
        p.drawText(QRect(15, height() - 37, width() - 30, 24), Qt::AlignLeft, "VISTA PREVIA  /  HANGAR");
    }
};
}

void VentanaPrincipal::abrirPersonalizacion()
{
    QDialog d(this);
    d.setWindowTitle("Hangar de personalización");
    d.setMinimumWidth(560);
    d.setStyleSheet(EstiloVisual::estiloDialogo());
    QVBoxLayout *l = new QVBoxLayout(&d);
    l->setContentsMargins(24, 24, 24, 24);
    l->setSpacing(12);
    QLabel *title = new QLabel("HANGAR  /  PERSONALIZACIÓN", &d);
    title->setStyleSheet("font-size:23px;font-weight:bold;color:#76e2d0;");
    l->addWidget(title);
    VistaPersonalizacion *preview = new VistaPersonalizacion(&d);
    preview->skin = EstiloVisual::skin();
    preview->tema = EstiloVisual::fondo();
    l->addWidget(preview);
    QComboBox *skins = new QComboBox(&d);
    skins->addItem("01 • Negro con franja naranja");
    skins->addItem("02 • Negro con franja jade");
    skins->addItem("03 • Negro con franja plateada");
    skins->addItem("04 • Negro con franja violeta");
    skins->setCurrentIndex(preview->skin);
    QComboBox *fondos = new QComboBox(&d);
    fondos->addItem("Automático según misión");
    fondos->addItem("Ciudad nocturna");
    fondos->addItem("Valle del bosque");
    fondos->addItem("Tormenta");
    fondos->addItem("Atardecer industrial");
    fondos->setCurrentIndex(preview->tema);
    l->addWidget(new QLabel("DISEÑO DEL HELICÓPTERO", &d));
    l->addWidget(skins);
    l->addWidget(new QLabel("PAISAJE DE LA MISIÓN", &d));
    l->addWidget(fondos);
    connect(skins, &QComboBox::currentIndexChanged, preview, [preview](int v) {
        preview->skin = v;
        preview->update();
    });
    connect(fondos, &QComboBox::currentIndexChanged, preview, [preview](int v) {
        preview->tema = v;
        preview->update();
    });
    QHBoxLayout *botones = new QHBoxLayout;
    QPushButton *cancelar = new QPushButton("Cancelar", &d), *aplicar = new QPushButton("Aplicar diseño", &d);
    botones->addWidget(cancelar);
    botones->addWidget(aplicar);
    l->addLayout(botones);
    connect(cancelar, &QPushButton::clicked, &d, &QDialog::reject);
    connect(aplicar, &QPushButton::clicked, &d, &QDialog::accept);
    if (d.exec() == QDialog::Accepted) {
        QSettings s("HelicopterRescue", "HelicopterRescue");
        s.setValue("visual/skin", skins->currentIndex());
        s.setValue("visual/fondo", fondos->currentIndex());
        s.sync();
        menu->update();
    }
}
