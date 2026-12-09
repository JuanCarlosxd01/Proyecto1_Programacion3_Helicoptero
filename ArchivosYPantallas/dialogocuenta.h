#ifndef DIALOGOCUENTA_H
#define DIALOGOCUENTA_H
#include <QDialog>
class QLineEdit;
class QLabel;
class DialogoCuenta : public QDialog
{
    Q_OBJECT
public:
    explicit DialogoCuenta(QWidget *parent = nullptr, bool permitirInvitado = true,
                           QString sesionActiva = "");
    QString usuario() const;
    bool esInvitado() const;
private slots:
    void registrar();
    void ingresar();
    void invitado();

private:
    QLineEdit *campoUsuario;
    QLineEdit *campoClave;
    QLabel *mensaje;
    QString usuarioActual;
    bool invitadoActual;
};
#endif
