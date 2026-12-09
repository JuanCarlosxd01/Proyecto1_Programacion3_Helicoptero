#ifndef DIALOGOCLAVE_H
#define DIALOGOCLAVE_H

#include <QDialog>

class QLineEdit;
class QLabel;

class DialogoClave : public QDialog
{
    Q_OBJECT

public:
    DialogoClave(QString usuario, QWidget *parent = nullptr);

private slots:
    void guardar();
    void mostrarClaves(bool mostrar);

private:
    QString cuenta;
    QLineEdit *campoActual;
    QLineEdit *campoNueva;
    QLineEdit *campoConfirmar;
    QLabel *mensaje;
};

#endif
