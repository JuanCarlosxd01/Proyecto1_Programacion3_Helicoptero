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
