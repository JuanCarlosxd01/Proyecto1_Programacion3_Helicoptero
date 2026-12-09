#ifndef ICONOPERFIL_H
#define ICONOPERFIL_H

#include <QWidget>

class IconoPerfil : public QWidget
{
    Q_OBJECT

public:
    IconoPerfil(QWidget *parent = nullptr);
    void setPerfil(QString nombre, int avatar, bool invitado);
    void setEscala(double factor);

signals:
    void pulsado();

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;

private:
    QString nombre;
    int avatar;
    bool invitado;
};

#endif
