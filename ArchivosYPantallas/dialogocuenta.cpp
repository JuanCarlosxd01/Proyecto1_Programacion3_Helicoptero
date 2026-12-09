#include "estilovisual.h"
#include "dialogocuenta.h"
#include "cuentausuario.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLineEdit>
#include <QLabel>
#include <QPushButton>
#include <QMessageBox>

DialogoCuenta::DialogoCuenta(QWidget *parent) : QDialog(parent), invitadoActual(false)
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
    mensaje = new QLabel("Inicia sesión, crea una cuenta o continúa como invitado.", this);
    mensaje->setWordWrap(true);
    QPushButton *bIngresar = new QPushButton("INICIAR SESIÓN", this);
    QPushButton *bRegistrar = new QPushButton("CREAR CUENTA", this);
    QPushButton *bInvitado = new QPushButton("CONTINUAR COMO INVITADO", this);
    l->addWidget(t);
    l->addWidget(campoUsuario);
    l->addWidget(campoClave);
    l->addWidget(mensaje);
    l->addWidget(bIngresar);
    l->addWidget(bRegistrar);
    l->addWidget(bInvitado);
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
