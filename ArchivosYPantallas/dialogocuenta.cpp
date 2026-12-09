#include "estilovisual.h"
#include "dialogocuenta.h"
#include "cuentausuario.h"
#include "dialogoavatar.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLineEdit>
#include <QLabel>
#include <QPushButton>
#include <QCheckBox>
#include <QMessageBox>

DialogoCuenta::DialogoCuenta(QWidget *parent, bool permitirInvitado, QString sesionActiva)
    : QDialog(parent), invitadoActual(false)
{
    setWindowTitle("Helicopter Rescue - Cuenta de piloto");
    setModal(true);
    setMinimumWidth(390);
    setStyleSheet(EstiloVisual::estiloDialogo());
    QVBoxLayout *l = new QVBoxLayout(this);
    QLabel *t = new QLabel("IDENTIFICACIÓN DEL PILOTO", this);
    t->setStyleSheet("font-size:18px;font-weight:bold;color:#ffc861;");
    campoUsuario = new QLineEdit(this);
    campoUsuario->setPlaceholderText("Nombre de usuario");
    campoClave = new QLineEdit(this);
    campoClave->setPlaceholderText("Contraseña");
    campoClave->setEchoMode(QLineEdit::Password);
    QCheckBox *mostrarClave = new QCheckBox("Mostrar contraseña", this);
    connect(mostrarClave, &QCheckBox::toggled, this, [this](bool mostrar) {
        campoClave->setEchoMode(mostrar ? QLineEdit::Normal : QLineEdit::Password);
    });
    mensaje = new QLabel("Inicia sesión, crea una cuenta o continúa como invitado.", this);
    mensaje->setWordWrap(true);
    QPushButton *bIngresar = new QPushButton("INICIAR SESIÓN", this);
    QPushButton *bRegistrar = new QPushButton("CREAR CUENTA", this);
    QPushButton *bInvitado = new QPushButton("CONTINUAR COMO INVITADO", this);
    l->addWidget(t);
    if (sesionActiva != "" && permitirInvitado) {
        QPushButton *bSeguir = new QPushButton("SEGUIR COMO " + sesionActiva.toUpper(), this);
        bSeguir->setStyleSheet("background:#23786f;border-color:#68ddc9;");
        l->addWidget(bSeguir);
        connect(bSeguir, &QPushButton::clicked, this, [this, sesionActiva]() {
            usuarioActual = sesionActiva;
            invitadoActual = false;
            accept();
        });
    }
    l->addWidget(campoUsuario);
    l->addWidget(campoClave);
    l->addWidget(mostrarClave);
    l->addWidget(mensaje);
    l->addWidget(bIngresar);
    l->addWidget(bRegistrar);
    l->addWidget(bInvitado);
    if (!permitirInvitado) {
        bInvitado->setVisible(false);
        bRegistrar->setVisible(false);
        mensaje->setText("Inicia sesión con la cuenta de la partida que quieres continuar.");
    }
    connect(bIngresar, &QPushButton::clicked, this, &DialogoCuenta::ingresar);
    connect(bRegistrar, &QPushButton::clicked, this, &DialogoCuenta::registrar);
    connect(bInvitado, &QPushButton::clicked, this, &DialogoCuenta::invitado);
}
QString DialogoCuenta::usuario() const
{
    return usuarioActual;
}
bool DialogoCuenta::esInvitado() const
{
    return invitadoActual;
}
void DialogoCuenta::registrar()
{
    QString error;
    if (!CuentaUsuario::registrar(campoUsuario->text(), campoClave->text(), error)) {
        mensaje->setText(error);
        return;
    }
    usuarioActual = campoUsuario->text().trimmed();
    invitadoActual = false;
    DialogoAvatar selector(this);
    selector.exec();
    CuentaUsuario::guardarAvatar(usuarioActual, selector.elegido());
    accept();
}
void DialogoCuenta::ingresar()
{
    QString error;
    if (!CuentaUsuario::iniciarSesion(campoUsuario->text(), campoClave->text(), error)) {
        mensaje->setText(error);
        return;
    }
    usuarioActual = campoUsuario->text().trimmed();
    invitadoActual = false;
    accept();
}
void DialogoCuenta::invitado()
{
    usuarioActual = "Invitado";
    invitadoActual = true;
    accept();
}
