#include "seleccionmision.h"
#include "opcionmenu.h"
#include "gestorarchivos.h"
#include "partidaguardada.h"
#include "estilovisual.h"
#include <QHBoxLayout>
#include "nivel.h"
#include "fuentes.h"
#include <QKeyEvent>
#include <QLabel>
#include <QLineEdit>
#include <QVBoxLayout>

SeleccionMision::SeleccionMision(QWidget *parent) : FondoNocturno(parent)
{
    setSombraIzquierda(0.8);

    QLabel *titulo = crearEtiqueta("MISIONES", Fuentes::titulo(56), "#e8f4fa");
    QLabel *etiquetaNombre = crearEtiqueta("Nombre del piloto", Fuentes::textoFuerte(15), "#acc9da");

    campoNombre = new QLineEdit(this);
    campoNombre->setFont(Fuentes::textoFuerte(17));
    campoNombre->setMaxLength(20);
    campoNombre->setReadOnly(true);
    campoNombre->setFixedWidth(300);
    campoNombre->setPlaceholderText("Escribe tu nombre");
    campoNombre->setStyleSheet("QLineEdit { color: #e8f4fa; background: #2a2448; border: 1px solid #4a4270;"
                               " border-radius: 6px; padding: 6px 10px; }"
                               "QLineEdit:focus { border: 1px solid #ff6b2c; }");

    datosPiloto = crearEtiqueta("", Fuentes::texto(13), "#8cb3c7");

    Nivel datos;
    datos.cargar(1);
    nivel1 = new OpcionMenu("01  |  " + datos.nombre.toUpper(), this);
    datos.cargar(2);
    nivel2 = new OpcionMenu("02  |  " + datos.nombre.toUpper(), this);
    datos.cargar(3);
    nivel3 = new OpcionMenu("03  |  " + datos.nombre.toUpper(), this);
    botonContinuar = new OpcionMenu("CONTINUAR PARTIDA GUARDADA", this);
    botonVolver = new OpcionMenu("VOLVER", this);

    nivel1->setFont(Fuentes::textoFuerte(16));
    nivel2->setFont(Fuentes::textoFuerte(16));
    nivel3->setFont(Fuentes::textoFuerte(16));
    botonContinuar->setFont(Fuentes::textoFuerte(16));
    botonVolver->setFont(Fuentes::textoFuerte(16));

    descripcion = crearEtiqueta("", Fuentes::texto(14), "#acc9da");
    descripcion->setWordWrap(true);
    descripcion->setFixedWidth(480);
    descripcion->setMinimumHeight(105);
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

    QVBoxLayout *layout = new QVBoxLayout();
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
    vistaPrevia = new QLabel(this);
    vistaPrevia->setAlignment(Qt::AlignCenter);
    vistaPrevia->setFixedSize(410, 265);
    vistaPrevia->setStyleSheet("background:#102536;border:1px solid #527887;border-radius:9px;");
    layout->addStretch();
    layout->addWidget(botonVolver, 0, Qt::AlignLeft);
    QHBoxLayout *principal = new QHBoxLayout(this);
    principal->setContentsMargins(0, 0, 32, 0);
    principal->addLayout(layout, 1);
    principal->addWidget(vistaPrevia, 0, Qt::AlignVCenter);
    describir(1);
}

QLabel *SeleccionMision::crearEtiqueta(QString texto, QFont fuente, QString color)
{
    QLabel *etiqueta = new QLabel(texto, this);
    etiqueta->setFont(fuente);
    etiqueta->setStyleSheet("color: " + color + "; background: transparent;");
    return etiqueta;
}

void SeleccionMision::preparar(QString ultimoPiloto, bool invitado)
{
    modoInvitado = invitado;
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

    if (modoInvitado)
        datosPiloto->setText("Modo invitado: tu progreso no se guarda. Crea una cuenta para guardarlo.");
    else if (jugador.getPartidas() == 0)
        datosPiloto->setText("Piloto nuevo. Empieza por la Zona Urbana.");
    else
        datosPiloto->setText("Nivel máximo: " + QString::number(jugador.getNivelMaximo())
                             + "     Puntos acumulados: " + QString::number(jugador.getPuntosTotales())
                             + "     Partidas: " + QString::number(jugador.getPartidas()));

    int nivel, rescatados, salud, tiempo, puntos;
    double combustible;
    bool hayPartida =
        PartidaGuardada::existe(getPiloto())
        || archivos.cargarPartida(getPiloto(), nivel, rescatados, salud, combustible, tiempo, puntos);
    botonContinuar->setVisible(hayPartida && !modoInvitado);
}

void SeleccionMision::describir(int numero)
{
    Nivel datos;
    datos.cargar(numero);
    QPixmap tarjeta(406, 261);
    QPainter p(&tarjeta);
    EstiloVisual::paisaje(p, QRectF(0, 0, 406, 261), numero);
    QLinearGradient velo(0, 120, 0, 261);
    velo.setColorAt(0, QColor(7, 18, 29, 0));
    velo.setColorAt(1, QColor(7, 18, 29, 245));
    p.fillRect(tarjeta.rect(), velo);
    p.setPen(QColor("#85efd7"));
    p.setFont(Fuentes::textoFuerte(14));
    p.drawText(QRect(15, 12, 380, 30), Qt::AlignLeft, QString("OPERACIÓN 0%1").arg(numero));
    p.setFont(Fuentes::textoFuerte(21));
    p.setPen(QColor("#ecf8ff"));
    p.drawText(QRect(15, 180, 376, 42), Qt::AlignLeft | Qt::TextWordWrap, datos.nombre);
    p.setFont(Fuentes::texto(14));
    p.setPen(QColor("#bcdce8"));
    p.drawText(QRect(15, 230, 376, 20), Qt::AlignLeft,
               QString("%1 CIVILES  •  %2 S").arg(datos.metaCiviles).arg(datos.tiempoLimite));
    p.end();
    vistaPrevia->setPixmap(tarjeta);
    descripcion->setText(QString("NIVEL %1  /  ").arg(numero)
                         + (numero == 1   ? "INICIAL"
                            : numero == 2 ? "AVANZADO"
                                          : "EXTREMO")
                         + "\n" + datos.historia + "\nMeta: " + QString::number(datos.metaCiviles)
                         + " civiles en " + QString::number(datos.tiempoLimite) + " segundos.");
}

void SeleccionMision::elegirNivel1()
{
    emit iniciarNivel(1, getPiloto());
}
void SeleccionMision::elegirNivel2()
{
    emit iniciarNivel(2, getPiloto());
}
void SeleccionMision::elegirNivel3()
{
    emit iniciarNivel(3, getPiloto());
}
void SeleccionMision::elegirContinuar()
{
    emit continuarPartida(getPiloto());
}
void SeleccionMision::describirNivel1()
{
    describir(1);
}
void SeleccionMision::describirNivel2()
{
    describir(2);
}
void SeleccionMision::describirNivel3()
{
    describir(3);
}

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
