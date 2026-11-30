#ifndef FUENTES_H
#define FUENTES_H

#include <QFont>
#include <QString>

class Fuentes
{
public:
    static void cargar();
    static QFont titulo(int tamano);
    static QFont opcion(int tamano);
    static QFont texto(int tamano);
    static QFont textoFuerte(int tamano);

private:
    static QFont crear(QString familia, int tamano, double espacio);
    static QString registrar(QString ruta);

    static QString familiaTitulo;
    static QString familiaOpcion;
    static QString familiaTexto;
    static QString familiaTextoFuerte;
};

#endif
