#include "seleccionmision.h"
#include "opcionmenu.h"
#include "gestorarchivos.h"
#include "nivel.h"
#include "fuentes.h"
#include <QKeyEvent>
#include <QLabel>
#include <QLineEdit>
#include <QVBoxLayout>

SeleccionMision::SeleccionMision(QWidget *parent) : FondoNocturno(parent)
{
    setSombraIzquierda(0.8);

    QLabel *titulo = crearEtiqueta("MISIONES", Fuentes::titulo(56), "#efe6d6");
    QLabel *etiquetaNombre = crearEtiqueta("Nombre del piloto", Fuentes::textoFuerte(15), "#b9b2cf");

    campoNombre = new QLineEdit(this);
    campoNombre->setFont(Fuentes::textoFuerte(17));
    campoNombre->setMaxLength(20);
    campoNombre->setFixedWidth(300);
    campoNombre->setPlaceholderText("Escribe tu nombre");
    campoNombre->setStyleSheet("QLineEdit { color: #efe6d6; background: #2a2448; border: 1px solid #4a4270;"
                               " border-radius: 6px; padding: 6px 10px; }"
                               "QLineEdit:focus { border: 1px solid #ff6b2c; }");

    datosPiloto = crearEtiqueta("", Fuentes::texto(13), "#8f89a8");

    Nivel datos;
    datos.cargar(1);
    nivel1 = new OpcionMenu(datos.nombre.toUpper(), this);
    datos.cargar(2);
    nivel2 = new OpcionMenu(datos.nombre.toUpper(), this);
    datos.cargar(3);
    nivel3 = new OpcionMenu(datos.nombre.toUpper(), this);
    botonContinuar = new OpcionMenu("CONTINUAR PARTIDA GUARDADA", this);
    botonVolver = new OpcionMenu("VOLVER", this);

    nivel1->setFont(Fuentes::opcion(24));
    nivel2->setFont(Fuentes::opcion(24));
    nivel3->setFont(Fuentes::opcion(24));
    botonContinuar->setFont(Fuentes::opcion(24));
    botonVolver->setFont(Fuentes::opcion(24));

    descripcion = crearEtiqueta("", Fuentes::texto(14), "#b9b2cf");
    descripcion->setWordWrap(true);
    descripcion->setFixedWidth(480);
    descripcion->setMinimumHeight(60);
    descripcion->setContentsMargins(OpcionMenu::SANGRIA, 0, 0, 0);

    connect(nivel1, SIGNAL(clicked()), this, SLOT(elegirNivel1()));
    connect(nivel2, SIGNAL(clicked()), this, SLOT(elegirNivel2()));
    connect(nivel3, SIGNAL(clicked()), this, SLOT(elegirNivel3()));
    connect(botonContinuar, SIGNAL(clicked()), this, SLOT(elegirContinuar()));
    connect(botonVolver, SIGNAL(clicked()), this, SIGNAL(volver()));
    connect(nivel1, SIGNAL(enfocada()), this, SLOT(describirNivel1()));
    connect(nivel2, SIGNAL(enfocada()), this, SLOT(describirNivel2()));
    connect(nivel3, SIGNAL(enfocada()), this, SLOT(describirNivel3()));
    connect(campoNombre, SIGNAL(textChanged(QString)), this, SLOT(actualizarPiloto()));

    QVBoxLayout *contenido = new QVBoxLayout();
    contenido->setContentsMargins(OpcionMenu::SANGRIA, 0, 0, 0);
    contenido->setSpacing(0);
    contenido->addWidget(titulo);
    contenido->addSpacing(14);
    contenido->addWidget(etiquetaNombre);
    contenido->addSpacing(6);
    contenido->addWidget(campoNombre);
    contenido->addSpacing(6);
    contenido->addWidget(datosPiloto);

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(72 - OpcionMenu::SANGRIA, 40, 40, 24);
    layout->setSpacing(0);
    layout->addLayout(contenido);
    layout->addSpacing(16);
    layout->addWidget(nivel1, 0, Qt::AlignLeft);
    layout->addWidget(nivel2, 0, Qt::AlignLeft);
    layout->addWidget(nivel3, 0, Qt::AlignLeft);
    layout->addWidget(botonContinuar, 0, Qt::AlignLeft);
    layout->addSpacing(8);
    layout->addWidget(descripcion);
    layout->addStretch();
    layout->addWidget(botonVolver, 0, Qt::AlignLeft);
}

QLabel *SeleccionMision::crearEtiqueta(QString texto, QFont fuente, QString color)
{
    QLabel *etiqueta = new QLabel(texto, this);
    etiqueta->setFont(fuente);
    etiqueta->setStyleSheet("color: " + color + "; background: transparent;");
    return etiqueta;
}

void SeleccionMision::preparar(QString ultimoPiloto)
{
    if (ultimoPiloto != "")
        campoNombre->setText(ultimoPiloto);
    actualizarPiloto();
    describir(1);
}

QString SeleccionMision::getPiloto()
{
    QString nombre = campoNombre->text().trimmed();
    if (nombre == "")
        nombre = "Piloto";
    return nombre;
}

void SeleccionMision::actualizarPiloto()
{
    GestorArchivos archivos;
    Jugador jugador = archivos.cargarJugador(getPiloto());

    if (jugador.getPartidas() == 0)
        datosPiloto->setText("Piloto nuevo. Empieza por la Zona Urbana.");
    else
        datosPiloto->setText("Nivel máximo: " + QString::number(jugador.getNivelMaximo())
                             + "     Puntos acumulados: " + QString::number(jugador.getPuntosTotales())
                             + "     Partidas: " + QString::number(jugador.getPartidas()));

    int nivel, rescatados, salud, tiempo, puntos;
    double combustible;
    bool hayPartida = archivos.cargarPartida(getPiloto(), nivel, rescatados, salud, combustible, tiempo, puntos);
    botonContinuar->setVisible(hayPartida);
}

void SeleccionMision::describir(int numero)
{
    Nivel datos;
    datos.cargar(numero);
    descripcion->setText(datos.historia + "\nMeta: " + QString::number(datos.metaCiviles)
                         + " civiles en " + QString::number(datos.tiempoLimite / 60) + " minutos.");
}

void SeleccionMision::elegirNivel1() { emit iniciarNivel(1, getPiloto()); }
void SeleccionMision::elegirNivel2() { emit iniciarNivel(2, getPiloto()); }
void SeleccionMision::elegirNivel3() { emit iniciarNivel(3, getPiloto()); }
void SeleccionMision::elegirContinuar() { emit continuarPartida(getPiloto()); }
void SeleccionMision::describirNivel1() { describir(1); }
void SeleccionMision::describirNivel2() { describir(2); }
void SeleccionMision::describirNivel3() { describir(3); }

void SeleccionMision::showEvent(QShowEvent *event)
{
    FondoNocturno::showEvent(event);
    campoNombre->setFocus();
}

void SeleccionMision::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Escape)
        emit volver();
    else if (event->key() == Qt::Key_Down || event->key() == Qt::Key_Return)
        nivel1->setFocus();
    else
        FondoNocturno::keyPressEvent(event);
}
