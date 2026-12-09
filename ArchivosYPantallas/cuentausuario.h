#ifndef CUENTAUSUARIO_H
#define CUENTAUSUARIO_H
#include <QString>
class CuentaUsuario
{
public:
    static bool registrar(const QString &usuario, const QString &clave, QString &error);
    static bool iniciarSesion(const QString &usuario, const QString &clave, QString &error);

private:
    static QString hashClave(const QString &clave, const QString &sal);
};
#endif
