#include "cuentausuario.h"
#include <QSettings>
#include <QCryptographicHash>
#include <QUuid>

QString CuentaUsuario::hashClave(const QString &clave, const QString &sal)
{
    QByteArray datos = (sal + ":" + clave + ":" + sal).toUtf8();
    for (int i = 0; i < 50000; ++i)
        datos = QCryptographicHash::hash(datos, QCryptographicHash::Sha256);
    return QString::fromLatin1(datos.toHex());
}
bool CuentaUsuario::registrar(const QString &usuario, const QString &clave, QString &error)
{
    QString u = usuario.trimmed();
    if (u.length() < 3 || u.contains('/') || u.contains('\\')) {
        error = "El usuario debe tener al menos 3 caracteres y no contener / ni \\\\.";
        return false;
    }
    if (clave.length() < 6) {
        error = "La contraseña debe tener al menos 6 caracteres.";
        return false;
    }
    QSettings s("HelicopterRescue", "HelicopterRescue");
    s.beginGroup("cuentas");
    if (s.contains(u + "/hash")) {
        s.endGroup();
        error = "Ese usuario ya existe.";
        return false;
    }
    QString sal = QUuid::createUuid().toString(QUuid::WithoutBraces);
    s.setValue(u + "/sal", sal);
    s.setValue(u + "/hash", hashClave(clave, sal));
    s.endGroup();
    return true;
}
bool CuentaUsuario::iniciarSesion(const QString &usuario, const QString &clave, QString &error)
{
    QSettings s("HelicopterRescue", "HelicopterRescue");
    s.beginGroup("cuentas");
    QString sal = s.value(usuario.trimmed() + "/sal").toString();
    QString guardado = s.value(usuario.trimmed() + "/hash").toString();
    s.endGroup();
    if (guardado.isEmpty() || sal.isEmpty() || guardado != hashClave(clave, sal)) {
        error = "Usuario o contraseña incorrectos.";
        return false;
    }
    return true;
}

int CuentaUsuario::avatar(const QString &usuario)
{
    QSettings s("HelicopterRescue", "HelicopterRescue");
    return s.value("cuentas/" + usuario.trimmed() + "/avatar", 0).toInt();
}

void CuentaUsuario::guardarAvatar(const QString &usuario, int avatar)
{
    QSettings s("HelicopterRescue", "HelicopterRescue");
    s.setValue("cuentas/" + usuario.trimmed() + "/avatar", avatar);
}

void CuentaUsuario::borrar(const QString &usuario)
{
    QSettings s("HelicopterRescue", "HelicopterRescue");
    s.remove("cuentas/" + usuario.trimmed());
}

bool CuentaUsuario::cambiarClave(const QString &usuario, const QString &vieja, const QString &nueva,
                                 QString &error)
{
    if (!iniciarSesion(usuario, vieja, error)) {
        error = "La contraseña actual no es correcta.";
        return false;
    }
    if (nueva.length() < 6) {
        error = "La contraseña nueva debe tener al menos 6 caracteres.";
        return false;
    }
    QSettings s("HelicopterRescue", "HelicopterRescue");
    QString sal = QUuid::createUuid().toString(QUuid::WithoutBraces);
    s.setValue("cuentas/" + usuario.trimmed() + "/sal", sal);
    s.setValue("cuentas/" + usuario.trimmed() + "/hash", hashClave(nueva, sal));
    return true;
}
