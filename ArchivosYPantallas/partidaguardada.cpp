#include "partidaguardada.h"
#include <fstream>
#include <cstdio>

using namespace std;

string PartidaGuardada::archivo(QString piloto)
{
    string nombre = "partida_";
    for (int i = 0; i < piloto.length(); i++) {
        QChar letra = piloto[i];
        if (letra.unicode() < 128 && letra.isLetterOrNumber())
            nombre = nombre + (char)letra.unicode();
        else
            nombre = nombre + '_';
    }
    return nombre + ".dat";
}

QByteArray PartidaGuardada::leer(QString piloto)
{
    ifstream entrada(archivo(piloto), ios::binary);
    if (!entrada.is_open())
        return QByteArray();

    entrada.seekg(0, ios::end);
    long tamano = (long)entrada.tellg();
    entrada.seekg(0, ios::beg);
    if (tamano <= 0)
        return QByteArray();

    QByteArray datos(tamano, 0);
    entrada.read(datos.data(), tamano);
    entrada.close();
    return datos;
}

bool PartidaGuardada::existe(QString piloto)
{
    ifstream entrada(archivo(piloto), ios::binary);
    return entrada.is_open();
}

bool PartidaGuardada::escribir(QString piloto, QByteArray datos)
{
    ofstream salida(archivo(piloto), ios::binary | ios::trunc);
    if (!salida.is_open())
        return false;
    salida.write(datos.constData(), datos.size());
    salida.close();
    return !salida.fail();
}

void PartidaGuardada::borrar(QString piloto)
{
    remove(archivo(piloto).c_str());
}
