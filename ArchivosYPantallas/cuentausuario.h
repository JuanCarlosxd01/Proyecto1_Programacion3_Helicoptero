#ifndef CUENTAUSUARIO_H
#define CUENTAUSUARIO_H
#include <QString>
class CuentaUsuario
{
public:
    static bool registrar(const QString &usuario, const QString &clave, QString &error);
    static bool iniciarSesion(const QString &usuario, const QString &clave, QString &error);
    static int avatar(const QString &usuario);
    static void guardarAvatar(const QString &usuario, int avatar);
    static void borrar(const QString &usuario);
    static bool cambiarClave(const QString &usuario, const QString &vieja, const QString &nueva,
                             QString &error);

private:
    static QString hashClave(const QString &clave, const QString &sal);
};
#endif
