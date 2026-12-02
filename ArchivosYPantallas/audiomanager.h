#ifndef AUDIOMANAGER_H
#define AUDIOMANAGER_H

#include <QObject>
#include <QMediaPlayer>
#include <QAudioOutput>

class AudioManager : public QObject
{
    Q_OBJECT
public:
    static AudioManager *instancia();
    void reproducirMusicaMenu();
    void reproducirMusicaNivel(int nivel);
    void reproducirEfecto(const QString &recurso);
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
    void cargarPreferencias();
    QMediaPlayer *musica;
    QAudioOutput *salidaMusica;
    QMediaPlayer *efectos;
    QAudioOutput *salidaEfectos;
    QMediaPlayer *rotor;
    QAudioOutput *salidaRotor;
    int nivelMusica;
    int nivelEfectos;
    bool muteMusica;
    bool muteEfectos;
    bool rotorActivo;
};
#endif
