#include "pantallarecords.h"
#include "opcionmenu.h"
#include "gestorarchivos.h"
#include "fuentes.h"
#include <QHBoxLayout>
#include <QKeyEvent>
#include <QLabel>
#include <QVBoxLayout>
#include <QMessageBox>

PantallaRecords::PantallaRecords(QWidget *parent) : FondoNocturno(parent)
{
    setSombraIzquierda(0.9);
    setMostrarHelicoptero(false);

    QLabel *titulo = new QLabel("MEJORES PUNTAJES", this);
    titulo->setFont(Fuentes::titulo(56));
    titulo->setStyleSheet("color: #e8f4fa; background: transparent;");

    QLabel *tituloCampana = new QLabel("CAMPAÑA", this);
    tituloCampana->setFont(Fuentes::textoFuerte(18));
    tituloCampana->setStyleSheet("color: #c7d39a; background: transparent;");
    QLabel *tituloLibre = new QLabel("MODO LIBRE", this);
    tituloLibre->setFont(Fuentes::textoFuerte(18));
    tituloLibre->setStyleSheet("color: #ff8a5a; background: transparent;");
    QLayout *tablaCampana = crearTabla(campana);
    QLayout *tablaLibre = crearTabla(libre);

    botonVolver = new OpcionMenu("VOLVER", this);
    botonVolver->setFont(Fuentes::textoFuerte(16));
    connect(botonVolver, SIGNAL(clicked()), this, SIGNAL(volver()));

    botonBorrar = new OpcionMenu("BORRAR DATOS GUARDADOS", this);
    botonBorrar->setFont(Fuentes::textoFuerte(16));
    connect(botonBorrar, SIGNAL(clicked()), this, SLOT(borrarDatos()));

    QVBoxLayout *contenido = new QVBoxLayout();
    contenido->setContentsMargins(OpcionMenu::SANGRIA, 0, 0, 0);
    contenido->addWidget(titulo);
    contenido->addSpacing(10);
    contenido->addWidget(tituloCampana);
    contenido->addLayout(tablaCampana);
    contenido->addSpacing(14);
    contenido->addWidget(tituloLibre);
    contenido->addLayout(tablaLibre);

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(72 - OpcionMenu::SANGRIA, 40, 40, 24);
    layout->addLayout(contenido);
    layout->addStretch();
    layout->addWidget(botonBorrar, 0, Qt::AlignLeft);
    layout->addWidget(botonVolver, 0, Qt::AlignLeft);
}

void PantallaRecords::borrarDatos()
{
    QMessageBox::StandardButton respuesta = QMessageBox::question(
        this, "Borrar datos guardados",
        "Se borrarán todos los récords, el progreso de los pilotos y las partidas guardadas.\n"
        "Las cuentas de usuario se conservan. Esta acción no se puede deshacer.\n\n¿Continuar?");
    if (respuesta != QMessageBox::Yes)
        return;
    GestorArchivos archivos;
    archivos.borrarTodo();
    actualizar();
    QMessageBox::information(this, "Borrar datos guardados", "Se borraron todos los datos guardados.");
}

QLayout *PantallaRecords::crearTabla(QLabel *columnas[5])
{
    QHBoxLayout *tabla = new QHBoxLayout();
    for (int i = 0; i < 5; i++) {
        columnas[i] = new QLabel(this);
        columnas[i]->setFont(Fuentes::texto(15));
        columnas[i]->setStyleSheet("color: #e8f4fa; background: transparent;");
        columnas[i]->setAlignment(Qt::AlignTop | Qt::AlignLeft);
        tabla->addWidget(columnas[i]);
        tabla->addSpacing(30);
    }
    tabla->addStretch();
    return tabla;
}

void PantallaRecords::llenarTabla(QLabel *columnas[5], bool esLibre)
{
    GestorArchivos archivos;
    Registro registros[MAX_REGISTROS];
    int total = archivos.leerRecords(registros, MAX_REGISTROS, esLibre);

    QString puestos = "#\n";
    QString nombres = "Piloto\n";
    QString niveles = esLibre ? "Fase\n" : "Nivel\n";
    QString puntos = "Puntaje\n";
    QString tiempos = "Tiempo\n";

    if (total == 0)
        nombres = nombres + "Todavía no hay partidas registradas.";

    for (int i = 0; i < total && i < 5; i++) {
        QString segundos = QString::number(registros[i].segundos % 60);
        if (registros[i].segundos % 60 < 10)
            segundos = "0" + segundos;

        puestos = puestos + QString::number(i + 1) + "\n";
        nombres = nombres + registros[i].nombre + "\n";
        niveles = niveles + QString::number(registros[i].nivel) + "\n";
        puntos = puntos + QString::number(registros[i].puntos) + "\n";
        tiempos = tiempos + QString::number(registros[i].segundos / 60) + ":" + segundos + "\n";
    }

    columnas[0]->setText(puestos);
    columnas[1]->setText(nombres);
    columnas[2]->setText(niveles);
    columnas[3]->setText(puntos);
    columnas[4]->setText(tiempos);
}

void PantallaRecords::actualizar()
{
    llenarTabla(campana, false);
    llenarTabla(libre, true);
}

void PantallaRecords::showEvent(QShowEvent *event)
{
    FondoNocturno::showEvent(event);
    actualizar();
    botonVolver->setFocus();
}

void PantallaRecords::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Escape)
        emit volver();
    else
        FondoNocturno::keyPressEvent(event);
}
