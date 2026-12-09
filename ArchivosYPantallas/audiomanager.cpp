#include "audiomanager.h"
#include <QSettings>
#include <QUrl>
#include <QCoreApplication>

AudioManager::AudioManager(QObject *parent) : QObject(parent)
{
    musica = new QMediaPlayer(this);
    salidaMusica = new QAudioOutput(this);
    musica->setAudioOutput(salidaMusica);

    aterrizaje = crearEfecto("aterrizaje.wav");
    mayday = crearEfecto("mayday.wav");
    explosion = crearEfecto("explosion.wav");
    victoria = crearEfecto("victoria.wav");
    derrota = crearEfecto("derrota.wav");
    rotor = crearEfecto("rotor.wav");
    disparo = crearEfecto("disparo.wav");
    sangre = crearEfecto("sangre.wav");
    rotor->setLoopCount(QSoundEffect::Infinite);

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

QSoundEffect *AudioManager::crearEfecto(QString archivo)
{
    QSoundEffect *efecto = new QSoundEffect(this);
    efecto->setSource(QUrl("qrc:/audio/" + archivo));
    return efecto;
}

void AudioManager::aplicarVolumen()
{
    salidaMusica->setVolume(muteMusica ? 0.0 : nivelMusica / 100.0);
    double volumen = muteEfectos ? 0.0 : nivelEfectos / 100.0;
    aterrizaje->setVolume(volumen);
    mayday->setVolume(volumen);
    explosion->setVolume(volumen * 0.8);
    victoria->setVolume(volumen);
    derrota->setVolume(volumen);
    rotor->setVolume(volumen * 0.45);
    disparo->setVolume(volumen * 0.55);
    sangre->setVolume(volumen);
}

void AudioManager::cargarPreferencias()
{
    QSettings s("HelicopterRescue", "HelicopterRescue");
    nivelMusica = s.value("audio/musica", 65).toInt();
    nivelEfectos = s.value("audio/efectos", 80).toInt();
    muteMusica = s.value("audio/muteMusica", false).toBool();
    muteEfectos = s.value("audio/muteEfectos", false).toBool();
    aplicarVolumen();
}

void AudioManager::reproducirMusicaMenu()
{
    const QUrl fuente("qrc:/audio/musica_menu.mp3");
    if (musica->source() != fuente) {
        musica->setSource(fuente);
        musica->setLoops(QMediaPlayer::Infinite);
    }
    if (musica->playbackState() != QMediaPlayer::PlayingState)
        musica->play();
}

void AudioManager::reproducirMusicaNivel(int nivel)
{
    QUrl fuente("qrc:/audio/musica_juego_3.mp3");
    if (nivel == 1)
        fuente = QUrl("qrc:/audio/musica_juego.mp3");
    else if (nivel == 2)
        fuente = QUrl("qrc:/audio/musica_juego_2.mp3");
    if (musica->source() != fuente) {
        musica->setSource(fuente);
        musica->setLoops(QMediaPlayer::Infinite);
    }
    musica->play();
}

void AudioManager::reproducirEfecto(const QString &nombre)
{
    if (muteEfectos || nivelEfectos == 0)
        return;

    QSoundEffect *efecto = nullptr;
    if (nombre == "aterrizaje")
        efecto = aterrizaje;
    else if (nombre == "mayday")
        efecto = mayday;
    else if (nombre == "explosion")
        efecto = explosion;
    else if (nombre == "victoria")
        efecto = victoria;
    else if (nombre == "derrota")
        efecto = derrota;
    else if (nombre == "disparo")
        efecto = disparo;
    else if (nombre == "sangre")
        efecto = sangre;

    if (efecto != nullptr) {
        efecto->stop();
        efecto->play();
    }
}

void AudioManager::iniciarRotor()
{
    rotorActivo = true;
    if (!muteEfectos && nivelEfectos > 0 && !rotor->isPlaying())
        rotor->play();
}

void AudioManager::detenerRotor()
{
    rotorActivo = false;
    rotor->stop();
}

void AudioManager::setVolumenMusica(int v)
{
    nivelMusica = qBound(0, v, 100);
    aplicarVolumen();
    QSettings("HelicopterRescue", "HelicopterRescue").setValue("audio/musica", nivelMusica);
}

void AudioManager::setVolumenEfectos(int v)
{
    nivelEfectos = qBound(0, v, 100);
    aplicarVolumen();
    QSettings("HelicopterRescue", "HelicopterRescue").setValue("audio/efectos", nivelEfectos);
}

int AudioManager::volumenMusica() const
{
    return nivelMusica;
}
int AudioManager::volumenEfectos() const
{
    return nivelEfectos;
}

void AudioManager::alternarMuteMusica()
{
    muteMusica = !muteMusica;
    aplicarVolumen();
    QSettings("HelicopterRescue", "HelicopterRescue").setValue("audio/muteMusica", muteMusica);
}

void AudioManager::alternarMuteEfectos()
{
    muteEfectos = !muteEfectos;
    aplicarVolumen();
    if (muteEfectos)
        rotor->stop();
    else if (rotorActivo)
        rotor->play();
    QSettings("HelicopterRescue", "HelicopterRescue").setValue("audio/muteEfectos", muteEfectos);
}

bool AudioManager::musicaSilenciada() const
{
    return muteMusica;
}
bool AudioManager::efectosSilenciados() const
{
    return muteEfectos;
}
