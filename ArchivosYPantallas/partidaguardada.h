#ifndef PARTIDAGUARDADA_H
#define PARTIDAGUARDADA_H

#include <QString>
#include <QByteArray>
#include <string>

class PartidaGuardada
{
public:
    static QByteArray leer(QString piloto);
    static bool existe(QString piloto);
    static bool escribir(QString piloto, QByteArray datos);
    static void borrar(QString piloto);

private:
    static std::string archivo(QString piloto);
};

#endif
