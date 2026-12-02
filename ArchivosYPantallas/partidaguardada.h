#ifndef PARTIDAGUARDADA_H
#define PARTIDAGUARDADA_H
#include <QSettings>
#include <QCryptographicHash>
#include <QDataStream>
#include <QBuffer>

// Archivo de preferencias local por usuario; el estado se codifica como bloque binario.
namespace PartidaGuardada {
inline QString clave(const QString &piloto) {
    return "partida/v2/" + QString::fromLatin1(QCryptographicHash::hash(piloto.toUtf8(), QCryptographicHash::Sha256).toHex());
}
inline QByteArray leer(const QString &piloto) {
    return QSettings(QSettings::IniFormat,QSettings::UserScope,"HelicopterRescue","HelicopterRescue").value(clave(piloto)).toByteArray();
}
inline bool existe(const QString &piloto) { return !leer(piloto).isEmpty(); }
inline bool escribir(const QString &piloto, const QByteArray &datos) {
    QSettings s(QSettings::IniFormat,QSettings::UserScope,"HelicopterRescue","HelicopterRescue");
    s.setValue(clave(piloto),datos); s.sync(); return s.status()==QSettings::NoError;
}
inline void borrar(const QString &piloto) {
    QSettings s(QSettings::IniFormat,QSettings::UserScope,"HelicopterRescue","HelicopterRescue");s.remove(clave(piloto));s.sync();
}
}
#endif
