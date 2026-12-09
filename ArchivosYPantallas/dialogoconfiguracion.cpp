#include "estilovisual.h"
#include "dialogoconfiguracion.h"
#include "audiomanager.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QSlider>
#include <QPushButton>

DialogoConfiguracion::DialogoConfiguracion(QWidget *parent) : QDialog(parent)
{
    setWindowTitle("Configuración");
    setMinimumWidth(430);
    setStyleSheet(EstiloVisual::estiloDialogo());
    AudioManager *a = AudioManager::instancia();
    QVBoxLayout *l = new QVBoxLayout(this);
    QLabel *titulo = new QLabel("AUDIO", this);
    titulo->setStyleSheet("font-size:20px;font-weight:bold;color:#ffc861;");
    l->addWidget(titulo);
    QHBoxLayout *fm = new QHBoxLayout();
    fm->addWidget(new QLabel("Música", this));
    musica = new QSlider(Qt::Horizontal, this);
    musica->setRange(0, 100);
    musica->setValue(a->volumenMusica());
    muteMusica = new QPushButton(this);
    fm->addWidget(musica, 1);
    fm->addWidget(muteMusica);
    l->addLayout(fm);
    QHBoxLayout *fe = new QHBoxLayout();
    fe->addWidget(new QLabel("Efectos", this));
    efectos = new QSlider(Qt::Horizontal, this);
    efectos->setRange(0, 100);
    efectos->setValue(a->volumenEfectos());
    muteEfectos = new QPushButton(this);
    fe->addWidget(efectos, 1);
    fe->addWidget(muteEfectos);
    l->addLayout(fe);
    QPushButton *cerrar = new QPushButton("GUARDAR Y VOLVER", this);
    l->addWidget(cerrar);
    connect(musica, &QSlider::valueChanged, a, &AudioManager::setVolumenMusica);
    connect(efectos, &QSlider::valueChanged, a, &AudioManager::setVolumenEfectos);
    connect(muteMusica, &QPushButton::clicked, this, [this, a]() {
        a->alternarMuteMusica();
        actualizarIconos();
    });
    connect(muteEfectos, &QPushButton::clicked, this, [this, a]() {
        a->alternarMuteEfectos();
        actualizarIconos();
    });
    connect(cerrar, &QPushButton::clicked, this, &QDialog::accept);
    actualizarIconos();
}
void DialogoConfiguracion::actualizarIconos()
{
    AudioManager *a = AudioManager::instancia();
    muteMusica->setText((a->musicaSilenciada() || a->volumenMusica() == 0) ? "🔇" : "🔊");
    muteEfectos->setText((a->efectosSilenciados() || a->volumenEfectos() == 0) ? "🔇" : "🔊");
    muteMusica->setToolTip("Silenciar/activar música");
    muteEfectos->setToolTip("Silenciar/activar efectos");
}
