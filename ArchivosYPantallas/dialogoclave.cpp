#include "dialogoclave.h"
#include "cuentausuario.h"
#include "estilovisual.h"
#include <QVBoxLayout>
#include <QLineEdit>
#include <QLabel>
#include <QCheckBox>
#include <QPushButton>

DialogoClave::DialogoClave(QString usuario, QWidget *parent) : QDialog(parent)
{
    cuenta = usuario;
    setWindowTitle("Cambiar contraseña");
    setModal(true);
    setMinimumWidth(390);
    setStyleSheet(EstiloVisual::estiloDialogo());

    QVBoxLayout *layout = new QVBoxLayout(this);
    QLabel *titulo = new QLabel("CAMBIAR CONTRASEÑA DE " + usuario.toUpper(), this);
    titulo->setStyleSheet("font-size:18px;font-weight:bold;color:#ffc861;");

    campoActual = new QLineEdit(this);
    campoActual->setPlaceholderText("Contraseña actual");
    campoActual->setEchoMode(QLineEdit::Password);
    campoNueva = new QLineEdit(this);
    campoNueva->setPlaceholderText("Contraseña nueva (mínimo 6 caracteres)");
    campoNueva->setEchoMode(QLineEdit::Password);
    campoConfirmar = new QLineEdit(this);
    campoConfirmar->setPlaceholderText("Repite la contraseña nueva");
    campoConfirmar->setEchoMode(QLineEdit::Password);

    QCheckBox *mostrar = new QCheckBox("Mostrar contraseñas", this);
    mensaje = new QLabel("Escribe tu contraseña actual y después la nueva.", this);
    mensaje->setWordWrap(true);

    QPushButton *botonGuardar = new QPushButton("GUARDAR CONTRASEÑA", this);
    QPushButton *botonCancelar = new QPushButton("CANCELAR", this);

    layout->addWidget(titulo);
    layout->addWidget(campoActual);
    layout->addWidget(campoNueva);
    layout->addWidget(campoConfirmar);
    layout->addWidget(mostrar);
    layout->addWidget(mensaje);
    layout->addWidget(botonGuardar);
    layout->addWidget(botonCancelar);

    connect(mostrar, &QCheckBox::toggled, this, &DialogoClave::mostrarClaves);
    connect(botonGuardar, &QPushButton::clicked, this, &DialogoClave::guardar);
    connect(botonCancelar, &QPushButton::clicked, this, &QDialog::reject);
}

void DialogoClave::mostrarClaves(bool mostrar)
{
    QLineEdit::EchoMode modo = QLineEdit::Password;
    if (mostrar)
        modo = QLineEdit::Normal;
    campoActual->setEchoMode(modo);
    campoNueva->setEchoMode(modo);
    campoConfirmar->setEchoMode(modo);
}

void DialogoClave::guardar()
{
    if (campoNueva->text() != campoConfirmar->text()) {
        mensaje->setText("Las contraseñas nuevas no coinciden.");
        return;
    }
    QString error;
    if (!CuentaUsuario::cambiarClave(cuenta, campoActual->text(), campoNueva->text(), error)) {
        mensaje->setText(error);
        return;
    }
    accept();
}
