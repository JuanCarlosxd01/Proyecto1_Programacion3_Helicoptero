#include "ventanajuego.h"
#include "vistajuego.h"
#include "fuentes.h"
#include "estilovisual.h"
#include "audiomanager.h"
#include <QDialog>
#include <QPushButton>
#include <QSlider>
#include <QMessageBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QProgressBar>
#include <QVBoxLayout>

VentanaJuego::VentanaJuego(QWidget *parent) : QWidget(parent)
{
    setAttribute(Qt::WA_StyledBackground, true);
    setStyleSheet("VentanaJuego { background-color: #0b1c29; }" + EstiloVisual::estiloDialogo());

    vista = new VistaJuego(this);

    etiquetaNivel = crearEtiqueta("", 15);
    etiquetaNombre = crearEtiqueta("", 13);
    etiquetaTiempo = crearEtiqueta("", 22);
    tiempoEnRojo = false;
    etiquetaRescate = crearEtiqueta("", 14);
    etiquetaPuntos = crearEtiqueta("", 14);
    etiquetaRadar = crearEtiqueta("", 12);
    etiquetaAviso = crearEtiqueta("", 14);
    etiquetaEvento = crearEtiqueta("", 12);
    etiquetaMemoria = crearEtiqueta("", 12);
    etiquetaPuntos->setStyleSheet("color: #ffc861; background: transparent;");
    etiquetaAviso->setStyleSheet("color: #ffc861; background: transparent;");
    etiquetaEvento->setStyleSheet("color: #acc9da; background: transparent;");
    etiquetaNombre->setStyleSheet("color: #acc9da; background: transparent;");
    etiquetaMemoria->setStyleSheet("color: #83a6b7; background: transparent;");

    barraSalud = new QProgressBar(this);
    barraSalud->setRange(0, 100);
    barraSalud->setFormat("Salud %v");
    barraSalud->setFixedWidth(150);
    barraSalud->setStyleSheet("QProgressBar { color: white; background: #203d4c; border: none; "
                              "border-radius: 4px; text-align: center; }"
                              "QProgressBar::chunk { background: #77d99c; border-radius: 4px; }");

    barraCombustible = new QProgressBar(this);
    barraCombustible->setRange(0, 100);
    barraCombustible->setFormat("Combustible %v %");
    barraCombustible->setFixedWidth(150);
    barraCombustible->setStyleSheet("QProgressBar { color: white; background: #203d4c; border: none; "
                                    "border-radius: 4px; text-align: center; }"
                                    "QProgressBar::chunk { background: #53c7e1; border-radius: 4px; }");

    QHBoxLayout *fila1 = new QHBoxLayout();
    fila1->addWidget(etiquetaNivel);
    fila1->addSpacing(12);
    fila1->addWidget(barraSalud);
    fila1->addWidget(barraCombustible);
    fila1->addStretch();
    fila1->addWidget(etiquetaRescate);
    fila1->addSpacing(16);
    fila1->addWidget(etiquetaPuntos);
    fila1->addSpacing(16);
    fila1->addWidget(etiquetaTiempo);
    QPushButton *pausa = new QPushButton("Ⅱ  PAUSA", this);
    pausa->setFocusPolicy(Qt::NoFocus);
    pausa->setCursor(Qt::PointingHandCursor);
    pausa->setToolTip("Pausar misión (Esc / P)");
    fila1->addWidget(pausa);
    connect(pausa, &QPushButton::clicked, this, [this]() {
        if (vista->pausar())
            mostrarPausa();
    });
    connect(vista, &VistaJuego::pausaSolicitada, this, &VentanaJuego::mostrarPausa, Qt::QueuedConnection);

    QHBoxLayout *fila2 = new QHBoxLayout();
    fila2->addWidget(etiquetaNombre);
    fila2->addSpacing(20);
    etiquetaAviso->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Preferred);
    fila2->addWidget(etiquetaAviso, 1);
    fila2->addWidget(etiquetaRadar);

    QHBoxLayout *fila3 = new QHBoxLayout();
    fila3->addWidget(etiquetaEvento);
    fila3->addStretch();
    fila3->addWidget(etiquetaMemoria);

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(14, 10, 14, 10);
    layout->setSpacing(7);
    layout->addLayout(fila1);
    layout->addLayout(fila2);
    layout->addWidget(vista, 1);
    layout->addLayout(fila3);

    connect(vista, SIGNAL(cuadroListo()), this, SLOT(actualizarHUD()));
    connect(vista, SIGNAL(salirAlMenu()), this, SIGNAL(volverAlMenu()));
    connect(vista, SIGNAL(partidaTerminada()), this, SIGNAL(partidaTerminada()));
}

QLabel *VentanaJuego::crearEtiqueta(QString texto, int tamano)
{
    QLabel *etiqueta = new QLabel(texto, this);
    etiqueta->setFont(Fuentes::textoFuerte(tamano));
    etiqueta->setStyleSheet("color: #e8f4fa; background: transparent;");
    return etiqueta;
}

void VentanaJuego::iniciar(int nivel, QString piloto)
{
    vista->iniciar(nivel, piloto);
    actualizarHUD();
}

void VentanaJuego::iniciarLibre(QString piloto)
{
    vista->iniciarLibre(piloto);
    actualizarHUD();
}

void VentanaJuego::continuar(int nivel, QString piloto, int rescatados, int salud, double combustible,
                             int tiempo, int puntos)
{
    vista->continuar(nivel, piloto, rescatados, salud, combustible, tiempo, puntos);
    actualizarHUD();
}

void VentanaJuego::detener()
{
    vista->detener();
}

VistaJuego *VentanaJuego::getVista()
{
    return vista;
}

void VentanaJuego::actualizarHUD()
{
    Nivel *nivel = vista->getNivel();
    int tiempo = vista->getModoLibre() ? vista->getSegundos() : vista->getTiempoRestante();

    etiquetaNivel->setText(vista->getModoLibre() ? "MODO LIBRE" : "Nivel " + QString::number(nivel->numero));
    QString textoNombre = nivel->nombre;
    if (vista->getModoLibre())
        textoNombre = "Modo libre";
    textoNombre = textoNombre + "  |  Muertos " + QString::number(vista->getCivilesMuertos()) + "/3";
    if (nivel->hayMisiles)
        textoNombre = textoNombre + "  |  Bengalas " + QString::number(vista->getBengalas()) + " (B)";
    etiquetaNombre->setText(textoNombre);
    barraSalud->setValue(vista->getSalud());
    barraCombustible->setValue((int)vista->getCombustible());

    QString segundos = QString::number(tiempo % 60);
    if (tiempo % 60 < 10)
        segundos = "0" + segundos;
    etiquetaTiempo->setText(QString::number(tiempo / 60) + ":" + segundos);
    bool rojo = !vista->getModoLibre() && tiempo < 30;
    if (rojo != tiempoEnRojo) {
        tiempoEnRojo = rojo;
        if (rojo)
            etiquetaTiempo->setStyleSheet("color: #ff5a4e; background: transparent;");
        else
            etiquetaTiempo->setStyleSheet("color: #e8f4fa; background: transparent;");
    }

    if (vista->getModoLibre())
        etiquetaRescate->setText("Rescates " + QString::number(vista->getRescatados()) + "   A bordo "
                                 + QString::number(vista->getABordo()) + "/4");
    else
        etiquetaRescate->setText("Rescatados " + QString::number(vista->getRescatados()) + "/"
                                 + QString::number(nivel->metaCiviles) + "   A bordo "
                                 + QString::number(vista->getABordo()) + "/4");
    QString textoBalas = "Balas libres";
    if (vista->getBalas() >= 0)
        textoBalas = "Balas " + QString::number(vista->getBalas());
    etiquetaPuntos->setText(QString::number(vista->getPuntaje()) + " pts  |  " + textoBalas + "  |  Recarga "
                            + QString::number(vista->getLimiteRecarga()) + "%");
    etiquetaRadar->setText(vista->getRadar() + "   Vel. vert. "
                           + QString::number((int)vista->getVelocidadVertical()) + " / "
                           + QString::number((int)nivel->toleranciaAterrizaje));
    etiquetaAviso->setText(vista->getAviso());

    NodoEvento *ultimo = vista->getBitacora()->tope();
    if (ultimo != nullptr)
        etiquetaEvento->setText("Último evento: " + ultimo->texto
                                + "   (pila: " + QString::number(vista->getBitacora()->tamano()) + ")");

    etiquetaMemoria->setText("RAM terreno: " + QString::number(vista->getBloquesRam())
                             + " bloques   liberadas: " + QString::number(vista->getColumnasLiberadas())
                             + " col.   proyectiles: " + QString::number(vista->getProyectiles()));
}

void VentanaJuego::mostrarPausa()
{
    if (dialogoPausaAbierto || !isVisible() || !vista->enCurso() || vista->enCuentaRegresiva())
        return;
    dialogoPausaAbierto = true;
    QDialog d(this);
    d.setWindowTitle("Control de misión");
    d.setMinimumWidth(460);
    d.setStyleSheet(EstiloVisual::estiloDialogo());
    QVBoxLayout *l = new QVBoxLayout(&d);
    l->setContentsMargins(26, 24, 26, 24);
    l->setSpacing(12);
    QLabel *kicker = new QLabel("CENTRO DE OPERACIONES • HELICOPTER RESCUE", &d);
    kicker->setStyleSheet("color:#68deca;font-size:12px;font-weight:bold;");
    l->addWidget(kicker);
    QLabel *titulo = new QLabel("MISIÓN EN PAUSA", &d);
    titulo->setStyleSheet("font-size:28px;font-weight:bold;color:#e7f9ff;");
    l->addWidget(titulo);
    QLabel *info = new QLabel(QString("Rescatados: %1   |   A bordo: %2   |   Puntos: %3")
                                  .arg(vista->getRescatados())
                                  .arg(vista->getABordo())
                                  .arg(vista->getPuntaje()),
                              &d);
    l->addWidget(info);
    AudioManager *audio = AudioManager::instancia();
    auto volumen = [&](QString nombre, int valor, void (AudioManager::*setter)(int)) {
        QHBoxLayout *fila = new QHBoxLayout();
        QLabel *texto = new QLabel(nombre, &d);
        texto->setMinimumWidth(70);
        fila->addWidget(texto);
        QSlider *s = new QSlider(Qt::Horizontal, &d);
        s->setRange(0, 100);
        s->setValue(valor);
        fila->addWidget(s, 1);
        QLabel *num = new QLabel(QString::number(valor) + "%", &d);
        num->setMinimumWidth(42);
        fila->addWidget(num);
        l->addLayout(fila);
        connect(s, &QSlider::valueChanged, audio, setter);
        connect(s, &QSlider::valueChanged, num, [num](int v) {
            num->setText(QString::number(v) + "%");
        });
    };
    volumen("Música", audio->volumenMusica(), &AudioManager::setVolumenMusica);
    volumen("Efectos", audio->volumenEfectos(), &AudioManager::setVolumenEfectos);
    QPushButton *seguir = new QPushButton("▶  CONTINUAR MISIÓN", &d);
    seguir->setStyleSheet("background:#23786f;border-color:#68ddc9;");
    l->addWidget(seguir);
    QPushButton *guardar = new QPushButton("GUARDAR PARTIDA", &d);
    l->addWidget(guardar);
    QPushButton *cerrar = new QPushButton("GUARDAR Y CERRAR PARTIDA", &d);
    l->addWidget(cerrar);
    QPushButton *menu = new QPushButton("SALIR AL MENÚ SIN GUARDAR", &d);
    l->addWidget(menu);
    QLabel *mensaje = new QLabel("La simulación permanece detenida.", &d);
    mensaje->setWordWrap(true);
    l->addWidget(mensaje);
    connect(seguir, &QPushButton::clicked, &d, &QDialog::accept);
    connect(guardar, &QPushButton::clicked, &d, [&]() {
        mensaje->setText(vista->guardarPartida() ? "✓ Partida guardada. Puedes continuar cuando quieras."
                                                 : "No se pudo guardar. Intenta nuevamente.");
    });
    connect(cerrar, &QPushButton::clicked, &d, [&]() {
        if (vista->guardarPartida())
            d.done(2);
        else
            mensaje->setText("No se pudo guardar. Tu partida sigue en pausa.");
    });
    connect(menu, &QPushButton::clicked, &d, [&]() {
        if (QMessageBox::question(&d, "Salir", "¿Volver al menú sin guardar los cambios recientes?")
            == QMessageBox::Yes)
            d.done(2);
    });
    seguir->setFocus();
    int accion = d.exec();
    dialogoPausaAbierto = false;
    if (accion == 2) {
        vista->detener();
        emit volverAlMenu();
        return;
    }
    vista->reanudar();
}
