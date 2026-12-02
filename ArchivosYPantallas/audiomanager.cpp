#include "audiomanager.h"
#include <QSettings>
#include <QUrl>
#include <QCoreApplication>

AudioManager::AudioManager(QObject *parent) : QObject(parent)
{
    musica = new QMediaPlayer(this);
    salidaMusica = new QAudioOutput(this);
    musica->setAudioOutput(salidaMusica);
    efectos = new QMediaPlayer(this);
    salidaEfectos = new QAudioOutput(this);
    efectos->setAudioOutput(salidaEfectos);
    rotor = new QMediaPlayer(this);
    salidaRotor = new QAudioOutput(this);
    rotor->setAudioOutput(salidaRotor);
    nivelMusica = 65;
    nivelEfectos = 80;
    muteMusica = false;
    muteEfectos = false;
    rotorActivo = false;
    cargarPreferencias();
}

AudioManager *AudioManager::instancia()
{
    static AudioManager *gestor = new AudioManager(QCoreApplication::instance());
    return gestor;
}

void AudioManager::cargarPreferencias()
{
    QSettings s("HelicopterRescue", "HelicopterRescue");
    nivelMusica = s.value("audio/musica", 65).toInt();
    nivelEfectos = s.value("audio/efectos", 80).toInt();
    muteMusica = s.value("audio/muteMusica", false).toBool();
    muteEfectos = s.value("audio/muteEfectos", false).toBool();
    salidaMusica->setVolume(muteMusica ? 0.0 : nivelMusica / 100.0);
    salidaEfectos->setVolume(muteEfectos ? 0.0 : nivelEfectos / 100.0);
    salidaRotor->setVolume(muteEfectos ? 0.0 : (nivelEfectos / 100.0) * 0.45);
}

void AudioManager::reproducirMusicaMenu()
{
    const QUrl fuente("qrc:/audio/musica_menu.mp3");
    if (musica->source() != fuente) {
        musica->setSource(fuente);
        musica->setLoops(QMediaPlayer::Infinite);
    }
    if (musica->playbackState() != QMediaPlayer::PlayingState) musica->play();
}

void AudioManager::reproducirMusicaNivel(int nivel)
{
    QString archivo = nivel == 1 ? ":/audio/musica_juego.mp3" :
                      nivel == 2 ? ":/audio/musica_juego_2.mp3" : ":/audio/musica_juego_3.mp3";
    QUrl fuente = QUrl(QString("qrc") + archivo.mid(1));
    if (musica->source() != fuente) {
        musica->setSource(fuente);
        musica->setLoops(QMediaPlayer::Infinite);
    }
    musica->play();
}

void AudioManager::reproducirEfecto(const QString &recurso)
{
    if (muteEfectos || nivelEfectos == 0) return;
    efectos->stop();
    efectos->setSource(QUrl("qrc:/audio/" + recurso));
    efectos->play();
}

void AudioManager::setVolumenMusica(int v)
{
    nivelMusica = qBound(0, v, 100);
    salidaMusica->setVolume(muteMusica ? 0.0 : nivelMusica / 100.0);
    QSettings("HelicopterRescue", "HelicopterRescue").setValue("audio/musica", nivelMusica);
}
void AudioManager::iniciarRotor()
{
    if (rotor->source().isEmpty()) { rotor->setSource(QUrl("qrc:/audio/helices_del_heli.mp3")); rotor->setLoops(QMediaPlayer::Infinite); }
    rotorActivo = true;
    if (!muteEfectos && nivelEfectos > 0) rotor->play();
}
void AudioManager::detenerRotor() { rotorActivo = false; rotor->stop(); }

void AudioManager::setVolumenEfectos(int v)
{
    nivelEfectos = qBound(0, v, 100);
    salidaEfectos->setVolume(muteEfectos ? 0.0 : nivelEfectos / 100.0);
    salidaRotor->setVolume(muteEfectos ? 0.0 : (nivelEfectos / 100.0) * 0.45);
    QSettings("HelicopterRescue", "HelicopterRescue").setValue("audio/efectos", nivelEfectos);
}
int AudioManager::volumenMusica() const { return nivelMusica; }
int AudioManager::volumenEfectos() const { return nivelEfectos; }
void AudioManager::alternarMuteMusica() { muteMusica = !muteMusica; salidaMusica->setVolume(muteMusica ? 0.0 : nivelMusica / 100.0); QSettings("HelicopterRescue", "HelicopterRescue").setValue("audio/muteMusica", muteMusica); }
void AudioManager::alternarMuteEfectos() { muteEfectos = !muteEfectos; salidaEfectos->setVolume(muteEfectos ? 0.0 : nivelEfectos / 100.0); salidaRotor->setVolume(muteEfectos ? 0.0 : (nivelEfectos / 100.0) * 0.45); if (muteEfectos) rotor->stop(); else if (rotorActivo && !rotor->source().isEmpty()) rotor->play(); QSettings("HelicopterRescue", "HelicopterRescue").setValue("audio/muteEfectos", muteEfectos); }
bool AudioManager::musicaSilenciada() const { return muteMusica; }
bool AudioManager::efectosSilenciados() const { return muteEfectos; }
