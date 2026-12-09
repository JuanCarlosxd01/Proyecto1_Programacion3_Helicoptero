#include "pantallaresultado.h"
#include "opcionmenu.h"
#include "pilaeventos.h"
#include "fuentes.h"
#include "vistajuego.h"
#include <QHBoxLayout>
#include <QKeyEvent>
#include <QLabel>
#include <QVBoxLayout>

PantallaResultado::PantallaResultado(QWidget *parent) : FondoNocturno(parent)
{
    setSombraIzquierda(1.05);
    setMostrarHelicoptero(false);

    titulo = crearEtiqueta("", Fuentes::titulo(60), "#e8f4fa");
    subtitulo = crearEtiqueta("", Fuentes::texto(16), "#acc9da");
    subtitulo->setWordWrap(true);
    subtitulo->setTextFormat(Qt::RichText);
    subtitulo->setFixedWidth(520);
    estadisticas = crearEtiqueta("", Fuentes::textoFuerte(16), "#e8f4fa");
    eventos = crearEtiqueta("", Fuentes::texto(13), "#acc9da");
    eventos->setAlignment(Qt::AlignTop | Qt::AlignLeft);

    botonSiguiente = new OpcionMenu("SIGUIENTE NIVEL", this);
    botonReintentar = new OpcionMenu("REINTENTAR", this);
    botonMenu = new OpcionMenu("MENU PRINCIPAL", this);
    botonSiguiente->setFont(Fuentes::textoFuerte(16));
    botonReintentar->setFont(Fuentes::textoFuerte(16));
    botonMenu->setFont(Fuentes::textoFuerte(16));

    connect(botonSiguiente, SIGNAL(clicked()), this, SIGNAL(siguienteNivel()));
    connect(botonReintentar, SIGNAL(clicked()), this, SIGNAL(reintentar()));
    connect(botonMenu, SIGNAL(clicked()), this, SIGNAL(irAlMenu()));

    QVBoxLayout *izquierda = new QVBoxLayout();
    izquierda->setContentsMargins(OpcionMenu::SANGRIA, 0, 0, 0);
    izquierda->addWidget(titulo);
    izquierda->addWidget(subtitulo);
    izquierda->addSpacing(16);
    izquierda->addWidget(estadisticas);
    izquierda->addStretch();

    QVBoxLayout *derecha = new QVBoxLayout();
    derecha->addWidget(crearEtiqueta("Bitácora de vuelo (pila)", Fuentes::textoFuerte(14), "#e8f4fa"));
    derecha->addWidget(eventos);
    derecha->addStretch();

    QHBoxLayout *arriba = new QHBoxLayout();
    arriba->addLayout(izquierda);
    arriba->addSpacing(30);
    arriba->addLayout(derecha);

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(72 - OpcionMenu::SANGRIA, 40, 40, 24);
    layout->addLayout(arriba);
    layout->addStretch();
    layout->addWidget(botonSiguiente, 0, Qt::AlignLeft);
    layout->addWidget(botonReintentar, 0, Qt::AlignLeft);
    layout->addWidget(botonMenu, 0, Qt::AlignLeft);
}

QLabel *PantallaResultado::crearEtiqueta(QString texto, QFont fuente, QString color)
{
    QLabel *etiqueta = new QLabel(texto, this);
    etiqueta->setFont(fuente);
    etiqueta->setStyleSheet("color: " + color + "; background: transparent;");
    return etiqueta;
}

void PantallaResultado::mostrar(bool gano, QString motivo, int nivel, QString nombreNivel, int rescatados,
                                int meta, int puntos, int segundos, int derribos, int impactos, int salud,
                                PilaEventos *bitacora, int civilesMuertos, int civilesPerdidos)
{
    if (meta == 0) {
        titulo->setText("FIN DE SUPERVIVENCIA");
        titulo->setStyleSheet("color: #ffc861; background: transparent;");
    } else if (gano) {
        titulo->setText("RESCATE EXITOSO");
        titulo->setStyleSheet("color: #7ed957; background: transparent;");
    } else {
        titulo->setText("ACCIDENTE");
        titulo->setStyleSheet("color: #ff5a4e; background: transparent;");
    }

    QString textoSubtitulo = "Nivel " + QString::number(nivel) + ", " + nombreNivel + ". " + motivo + ".";
    if (!gano && meta > 0)
        textoSubtitulo = textoSubtitulo + "<br><br><span style='color:#ff4a3d;'><big>[ "
                         + VistaJuego::textoDerrota(motivo) + " ]</big></span>";
    subtitulo->setText(textoSubtitulo);

    QString minutos = QString::number(segundos / 60);
    QString resto = QString::number(segundos % 60);
    if (segundos % 60 < 10)
        resto = "0" + resto;

    QString lineaRescate =
        meta > 0 ? ("Rescatados:  " + QString::number(rescatados) + " / " + QString::number(meta))
                 : ("Rescates realizados:  " + QString::number(rescatados));
    estadisticas->setText(lineaRescate + "\nPuntaje:  " + QString::number(puntos) + "\nTiempo de vuelo:  "
                          + minutos + ":" + resto + "\nDerribos:  " + QString::number(derribos)
                          + "\nImpactos recibidos:  " + QString::number(impactos)
                          + "\nSalud final:  " + QString::number(salud) + " %"
                          + "\nCiviles muertos por tus disparos:  " + QString::number(civilesMuertos)
                          + "\nCiviles perdidos a bordo:  " + QString::number(civilesPerdidos));

    QString texto = "";
    NodoEvento *nodo = bitacora->tope();
    int lineas = 0;
    while (nodo != nullptr && lineas < 8) {
        texto = texto + QString::number(nodo->segundo) + " s   " + nodo->texto + "\n";
        nodo = nodo->debajo;
        lineas++;
    }
    eventos->setText(texto);

    botonSiguiente->setVisible(gano && nivel < 3);
}

void PantallaResultado::showEvent(QShowEvent *event)
{
    FondoNocturno::showEvent(event);
    if (botonSiguiente->isVisible())
        botonSiguiente->setFocus();
    else
        botonReintentar->setFocus();
}

void PantallaResultado::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Escape)
        emit irAlMenu();
    else
        FondoNocturno::keyPressEvent(event);
}
