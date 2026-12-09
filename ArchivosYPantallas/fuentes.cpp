#include "fuentes.h"
#include <QFontDatabase>
#include <QStringList>

QString Fuentes::familiaTitulo = "";
QString Fuentes::familiaOpcion = "";
QString Fuentes::familiaTexto = "";
QString Fuentes::familiaTextoFuerte = "";

QString Fuentes::registrar(QString ruta)
{
    int id = QFontDatabase::addApplicationFont(ruta);
    if (id < 0)
        return "";
    QStringList familias = QFontDatabase::applicationFontFamilies(id);
    if (familias.isEmpty())
        return "";
    return familias.at(0);
}

QFont Fuentes::crear(QString familia, int tamano, double espacio)
{
    QFont fuente;
    if (familia != "")
        fuente.setFamily(familia);
    fuente.setPixelSize(tamano);
    fuente.setLetterSpacing(QFont::AbsoluteSpacing, espacio);
    return fuente;
}

void Fuentes::cargar()
{
    familiaTitulo = registrar(":/recursos/fuentes/vanguardcf-heavy.otf");
    familiaOpcion = registrar(":/recursos/fuentes/vanguardcf-bold.otf");
    familiaTexto = registrar(":/recursos/fuentes/clashdisplay-medium.otf");
    familiaTextoFuerte = registrar(":/recursos/fuentes/clashdisplay-semibold.otf");
}

QFont Fuentes::titulo(int tamano)
{
    return crear(familiaTitulo, tamano, 1.0);
}
QFont Fuentes::opcion(int tamano)
{
    return crear(familiaOpcion, tamano, 1.5);
}
QFont Fuentes::texto(int tamano)
{
    return crear(familiaTexto, tamano, 0.2);
}
QFont Fuentes::textoFuerte(int tamano)
{
    return crear(familiaTextoFuerte, tamano, 0.3);
}
