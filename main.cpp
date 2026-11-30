#include <QApplication>
#include <cstdlib>
#include <ctime>
#include "ventanaprincipal.h"
#include "fuentes.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    srand(time(nullptr));
    Fuentes::cargar();

    VentanaPrincipal ventana;
    ventana.show();
    return app.exec();
}
