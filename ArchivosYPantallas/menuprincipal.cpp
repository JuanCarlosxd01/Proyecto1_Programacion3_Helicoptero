#include "menuprincipal.h"
#include "opcionmenu.h"
#include "fuentes.h"
#include "paleta.h"
#include <QLabel>
#include <QKeyEvent>
#include <QPainter>
#include <QTime>
#include <cmath>
#include <QVBoxLayout>

MenuPrincipal::MenuPrincipal(QWidget *parent) : FondoNocturno(parent)
{
    etiquetaOperacion =
        crearEtiqueta("OPERACIÓN  NOCHE  ROJA", Fuentes::textoFuerte(16), QColor(199, 211, 154));
    QLabel *titulo = crearEtiqueta("HELICOPTER RESCUE", Fuentes::titulo(65), COLOR_HUESO);
    QLabel *bajada =
        crearEtiqueta("Rescata a los civiles atrapados en la zona de guerra antes de que se acabe el tiempo.",
                      Fuentes::texto(17), COLOR_LAVANDA);
    bajada->setWordWrap(true);
    bajada->setFixedWidth(370);

    botonJugar = new OpcionMenu("JUGAR", this);
    OpcionMenu *botonInstrucciones = new OpcionMenu("INSTRUCCIONES", this);
    OpcionMenu *botonRecords = new OpcionMenu("RECORDS", this);
    OpcionMenu *botonOpciones = new OpcionMenu("OPCIONES", this);
    OpcionMenu *botonSalir = new OpcionMenu("SALIR", this);

    botonCampana = new OpcionMenu("CAMPAÑA (3 NIVELES)", this);
    OpcionMenu *botonContinuar = new OpcionMenu("CONTINUAR PARTIDA", this);
    OpcionMenu *botonLibre = new OpcionMenu("MODO LIBRE", this);
    OpcionMenu *botonVolverJugar = new OpcionMenu("VOLVER", this);

    botonPersonalizar = new OpcionMenu("PERSONALIZACIÓN", this);
    OpcionMenu *botonConfiguracion = new OpcionMenu("AUDIO Y CONFIGURACIÓN", this);
    OpcionMenu *botonCuenta = new OpcionMenu("CAMBIAR CUENTA", this);
    OpcionMenu *botonClave = new OpcionMenu("CAMBIAR CONTRASEÑA", this);
    OpcionMenu *botonCerrarSesion = new OpcionMenu("CERRAR SESIÓN", this);
    OpcionMenu *botonBorrarCuenta = new OpcionMenu("BORRAR CUENTA ACTUAL", this);
    OpcionMenu *botonVolverOpciones = new OpcionMenu("VOLVER", this);

    OpcionMenu *principales[5] = {botonJugar, botonInstrucciones, botonRecords, botonOpciones, botonSalir};
    OpcionMenu *deJugar[4] = {botonCampana, botonContinuar, botonLibre, botonVolverJugar};
    OpcionMenu *deOpciones[7] = {botonPersonalizar, botonConfiguracion, botonCuenta,        botonClave,
                                 botonCerrarSesion, botonBorrarCuenta,  botonVolverOpciones};
    grupoPrincipal = crearGrupo(principales, 5);
    grupoJugar = crearGrupo(deJugar, 4);
    grupoOpciones = crearGrupo(deOpciones, 7);
    grupoActual = grupoPrincipal;

    etiquetaSeccion = crearEtiqueta("", Fuentes::textoFuerte(14), QColor(199, 211, 154));

    QLabel *ayuda = crearEtiqueta("Flechas para elegir, Enter para confirmar, Esc para volver",
                                  Fuentes::texto(13), COLOR_APAGADO);

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(72 - OpcionMenu::SANGRIA, 22, 40, 18);
    layout->setSpacing(2);
    layout->addSpacing(18);
    layout->addWidget(etiquetaOperacion);
    layout->addSpacing(2);
    layout->addWidget(titulo);
    layout->addSpacing(5);
    layout->addWidget(bajada);
    layout->addStretch();
    layout->addWidget(etiquetaSeccion);
    layout->addSpacing(6);
    layout->addWidget(grupoPrincipal);
    layout->addWidget(grupoJugar);
    layout->addWidget(grupoOpciones);
    layout->addStretch();
    layout->addWidget(ayuda);

    connect(botonJugar, SIGNAL(clicked()), this, SLOT(mostrarJugar()));
    connect(botonOpciones, SIGNAL(clicked()), this, SLOT(mostrarOpciones()));
    connect(botonVolverJugar, SIGNAL(clicked()), this, SLOT(mostrarPrincipal()));
    connect(botonVolverOpciones, SIGNAL(clicked()), this, SLOT(mostrarPrincipal()));
    connect(botonCerrarSesion, SIGNAL(clicked()), this, SIGNAL(cerrarSesion()));
    connect(botonBorrarCuenta, SIGNAL(clicked()), this, SIGNAL(borrarCuenta()));
    connect(botonClave, SIGNAL(clicked()), this, SIGNAL(cambiarClave()));

    connect(botonCampana, SIGNAL(clicked()), this, SIGNAL(jugar()));
    connect(botonContinuar, SIGNAL(clicked()), this, SIGNAL(continuarDirecto()));
    connect(botonLibre, SIGNAL(clicked()), this, SIGNAL(modoLibre()));
    connect(botonPersonalizar, SIGNAL(clicked()), this, SIGNAL(personalizacion()));
    connect(botonConfiguracion, SIGNAL(clicked()), this, SIGNAL(configuracion()));
    connect(botonCuenta, SIGNAL(clicked()), this, SIGNAL(cuenta()));
    connect(botonInstrucciones, SIGNAL(clicked()), this, SIGNAL(instrucciones()));
    connect(botonRecords, SIGNAL(clicked()), this, SIGNAL(records()));
    connect(botonSalir, SIGNAL(clicked()), this, SIGNAL(salir()));

    mostrarPrincipal();
}

QWidget *MenuPrincipal::crearGrupo(OpcionMenu **botones, int cantidad)
{
    QWidget *grupo = new QWidget(this);
    QVBoxLayout *lista = new QVBoxLayout(grupo);
    lista->setContentsMargins(0, 0, 0, 0);
    lista->setSpacing(4);
    for (int i = 0; i < cantidad; i++)
        lista->addWidget(botones[i], 0, Qt::AlignLeft);
    return grupo;
}

void MenuPrincipal::mostrarGrupo(QWidget *grupo, OpcionMenu *primero, QString seccion)
{
    grupoPrincipal->setVisible(grupo == grupoPrincipal);
    grupoJugar->setVisible(grupo == grupoJugar);
    grupoOpciones->setVisible(grupo == grupoOpciones);
    grupoActual = grupo;
    etiquetaSeccion->setText(seccion);
    primero->setFocus();
}

void MenuPrincipal::mostrarPrincipal()
{
    mostrarGrupo(grupoPrincipal, botonJugar, "MENÚ DE MANDO");
}

void MenuPrincipal::mostrarJugar()
{
    mostrarGrupo(grupoJugar, botonCampana, "MENÚ DE MANDO  >  JUGAR");
}

void MenuPrincipal::mostrarOpciones()
{
    mostrarGrupo(grupoOpciones, botonPersonalizar, "MENÚ DE MANDO  >  OPCIONES");
}

void MenuPrincipal::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Escape && grupoActual != grupoPrincipal)
        mostrarPrincipal();
    else
        FondoNocturno::keyPressEvent(event);
}

QLabel *MenuPrincipal::crearEtiqueta(QString texto, QFont fuente, QColor color)
{
    QLabel *etiqueta = new QLabel(texto, this);
    etiqueta->setFont(fuente);
    etiqueta->setStyleSheet("color: " + color.name() + "; background: transparent;");
    etiqueta->setContentsMargins(OpcionMenu::SANGRIA, 0, 0, 0);
    return etiqueta;
}

void MenuPrincipal::paintEvent(QPaintEvent *event)
{
    FondoNocturno::paintEvent(event);

    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    QColor oliva(199, 211, 154);
    QColor rojo(214, 48, 40);
    double segundos = QTime::currentTime().msecsSinceStartOfDay() / 1000.0;
    double w = width();
    double h = height();
    double k = w / 1280.0;
    if (h / 800.0 < k)
        k = h / 800.0;
    if (k < 1)
        k = 1;

    p.setPen(Qt::NoPen);
    p.setBrush(QColor(0, 0, 0, 22));
    for (int y = 0; y < h; y = y + 4)
        p.drawRect(QRectF(0, y, w, 1));

    p.setPen(QPen(QColor(199, 211, 154, 150), 2 * k));
    double largo = 34 * k;
    double m = 14 * k;
    p.drawLine(QPointF(m, m), QPointF(m + largo, m));
    p.drawLine(QPointF(m, m), QPointF(m, m + largo));
    p.drawLine(QPointF(w - m, m), QPointF(w - m - largo, m));
    p.drawLine(QPointF(w - m, m), QPointF(w - m, m + largo));
    p.drawLine(QPointF(m, h - m), QPointF(m + largo, h - m));
    p.drawLine(QPointF(m, h - m), QPointF(m, h - m - largo));
    p.drawLine(QPointF(w - m, h - m), QPointF(w - m - largo, h - m));
    p.drawLine(QPointF(w - m, h - m), QPointF(w - m, h - m - largo));

    QRect operacion = etiquetaOperacion->geometry();
    p.fillRect(QRectF(operacion.x() + OpcionMenu::SANGRIA - 12 * k, operacion.y() + operacion.height() * 0.2,
                      5 * k, operacion.height() * 0.6),
               rojo);

    QPointF objetivo(w * 0.80, h * 0.22);
    p.save();
    p.translate(objetivo);
    p.scale(k, k);
    p.rotate(fmod(segundos * 20, 360));
    p.setPen(QPen(QColor(199, 211, 154, 110), 1.5));
    p.setBrush(Qt::NoBrush);
    p.drawEllipse(QPointF(0, 0), 95, 95);
    for (int i = 0; i < 4; i++) {
        p.drawLine(QPointF(0, -105), QPointF(0, -85));
        p.rotate(90);
    }
    p.restore();

    p.save();
    p.translate(objetivo);
    p.scale(k, k);
    p.setPen(QColor(199, 211, 154, 170));
    p.setFont(Fuentes::textoFuerte(10));
    p.drawText(QPointF(70, -84), "OBJ-01  RESCATE");
    p.restore();

    p.save();
    p.translate(w * 0.56, h * 0.11);
    p.scale(k, k);
    p.rotate(-9);
    p.setPen(QPen(QColor(214, 48, 40, 200), 3));
    p.setBrush(Qt::NoBrush);
    p.drawRect(QRectF(-92, -22, 184, 44));
    p.setPen(QPen(QColor(214, 48, 40, 200), 1));
    p.drawRect(QRectF(-86, -16, 172, 32));
    p.setFont(Fuentes::textoFuerte(17));
    p.setPen(QColor(214, 48, 40, 215));
    p.drawText(QRectF(-92, -22, 184, 44), Qt::AlignCenter, "ALTO SECRETO");
    p.restore();

    p.save();
    p.translate(w, h);
    p.scale(k, k);
    p.setFont(Fuentes::textoFuerte(11));
    if (((int)(segundos * 2)) % 2 == 0) {
        p.setPen(Qt::NoPen);
        p.setBrush(rojo);
        p.drawEllipse(QPointF(-210, -58), 5, 5);
    }
    p.setPen(oliva);
    p.drawText(QPointF(-198, -53), "TRANSMISIÓN EN VIVO");
    p.setPen(QColor(199, 211, 154, 160));
    p.drawText(QPointF(-210, -34), "14°38' N   90°30' O   SECTOR 7");
    p.restore();
}

void MenuPrincipal::showEvent(QShowEvent *event)
{
    FondoNocturno::showEvent(event);
    mostrarPrincipal();
}
