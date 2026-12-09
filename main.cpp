#include <QApplication>
#include <QDir>
#include <QStandardPaths>
#include <cstdlib>
#include <ctime>
#include "ventanaprincipal.h"
#include "fuentes.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    QApplication::setApplicationName("HelicopterRescue");
    QString carpetaDatos = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir().mkpath(carpetaDatos);
    QDir::setCurrent(carpetaDatos);
    srand(time(nullptr));
    Fuentes::cargar();

    VentanaPrincipal ventana;
    ventana.show();
    return app.exec();
}
