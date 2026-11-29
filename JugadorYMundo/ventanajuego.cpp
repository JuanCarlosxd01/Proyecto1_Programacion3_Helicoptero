#include "ventanajuego.h"
#include "vistajuego.h"
#include <QVBoxLayout>

VentanaJuego::VentanaJuego(QWidget *parent)
    : QWidget(parent)
{
    vista = new VistaJuego(this);

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->addWidget(vista);

    connect(vista, &VistaJuego::volverAlMenu, this, &VentanaJuego::volverAlMenu);
}

void VentanaJuego::iniciar()
{
    vista->iniciar();
}

void VentanaJuego::detener()
{
    vista->detener();
}
