#ifndef AUDIOMANAGER_H
#define AUDIOMANAGER_H

#include <QObject>
#include <QMediaPlayer>
#include <QAudioOutput>
#include <QSoundEffect>

class AudioManager : public QObject
{
    Q_OBJECT
public:
    static AudioManager *instancia();
    void reproducirMusicaMenu();
    void reproducirMusicaNivel(int nivel);
    void reproducirEfecto(const QString &nombre);
    void iniciarRotor();
    void detenerRotor();
    void setVolumenMusica(int volumen);
    void setVolumenEfectos(int volumen);
    int volumenMusica() const;
    int volumenEfectos() const;
    void alternarMuteMusica();
    void alternarMuteEfectos();
    bool musicaSilenciada() const;
    bool efectosSilenciados() const;

private:
    explicit AudioManager(QObject *parent = nullptr);
    QSoundEffect *crearEfecto(QString archivo);
    void aplicarVolumen();
    void cargarPreferencias();
    QMediaPlayer *musica;
    QAudioOutput *salidaMusica;
    QSoundEffect *aterrizaje;
    QSoundEffect *mayday;
    QSoundEffect *explosion;
    QSoundEffect *victoria;
    QSoundEffect *derrota;
    QSoundEffect *rotor;
    QSoundEffect *disparo;
    QSoundEffect *sangre;
    int nivelMusica;
    int nivelEfectos;
    bool muteMusica;
    bool muteEfectos;
    bool rotorActivo;
};
#endif
