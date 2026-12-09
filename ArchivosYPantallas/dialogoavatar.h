#ifndef DIALOGOAVATAR_H
#define DIALOGOAVATAR_H

#include <QDialog>

class DialogoAvatar : public QDialog
{
    Q_OBJECT

public:
    DialogoAvatar(QWidget *parent = nullptr);
    int elegido();

private:
    int seleccion;
};

#endif
