#include "dialogoavatar.h"
#include "avatar.h"
#include "estilovisual.h"
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QLabel>
#include <QToolButton>
#include <QPixmap>
#include <QPainter>

DialogoAvatar::DialogoAvatar(QWidget *parent) : QDialog(parent)
{
    seleccion = AVATAR_PINGUINO;
    setWindowTitle("Ícono de perfil");
    setModal(true);
    setStyleSheet(EstiloVisual::estiloDialogo());

    QVBoxLayout *layout = new QVBoxLayout(this);
    QLabel *titulo = new QLabel("ELIGE EL ÍCONO DE TU PERFIL", this);
    titulo->setStyleSheet("font-size:18px;font-weight:bold;color:#c7d39a;");
    layout->addWidget(titulo);

    QHBoxLayout *fila = new QHBoxLayout();
    for (int i = 0; i < 4; i++) {
        QPixmap imagen(110, 110);
        imagen.fill(Qt::transparent);
        QPainter pintor(&imagen);
        Avatar::dibujar(&pintor, QRectF(5, 5, 100, 100), i);
        pintor.end();

        QToolButton *boton = new QToolButton(this);
        boton->setText(Avatar::nombre(i));
        boton->setIcon(QIcon(imagen));
        boton->setIconSize(QSize(90, 90));
        boton->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
        boton->setMinimumSize(130, 140);
        boton->setCursor(Qt::PointingHandCursor);
        boton->setStyleSheet("QToolButton{background:#193346;color:#eef8ff;border:1px solid #385a6c;"
                             "border-radius:8px;padding:8px;font-weight:bold;}"
                             "QToolButton:hover{background:#245369;border-color:#65dece;}");
        connect(boton, &QToolButton::clicked, this, [this, i]() {
            seleccion = i;
            accept();
        });
        fila->addWidget(boton);
    }
    layout->addLayout(fila);
}

int DialogoAvatar::elegido()
{
    return seleccion;
}
