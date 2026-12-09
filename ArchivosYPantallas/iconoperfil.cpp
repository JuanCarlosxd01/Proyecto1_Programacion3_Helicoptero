#include "iconoperfil.h"
#include "avatar.h"
#include "fuentes.h"
#include <QPainter>
#include <QMouseEvent>

IconoPerfil::IconoPerfil(QWidget *parent) : QWidget(parent)
{
    nombre = "Invitado";
    avatar = -1;
    invitado = true;
    setCursor(Qt::PointingHandCursor);
    setToolTip("Perfil activo");
    setEscala(1);
}

void IconoPerfil::setPerfil(QString nuevoNombre, int nuevoAvatar, bool esInvitado)
{
    nombre = nuevoNombre;
    avatar = nuevoAvatar;
    invitado = esInvitado;
    if (invitado) {
        nombre = "Invitado";
        avatar = -1;
    }
    update();
}

void IconoPerfil::setEscala(double factor)
{
    setFixedSize((int)(250 * factor), (int)(62 * factor));
}

void IconoPerfil::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    double k = height() / 62.0;

    p.setPen(QPen(QColor(199, 211, 154, 150), 1.5 * k));
    p.setBrush(QColor(8, 16, 14, 200));
    p.drawRoundedRect(QRectF(rect()).adjusted(1, 1, -1, -1), 10 * k, 10 * k);

    Avatar::dibujar(&p, QRectF(8 * k, 6 * k, 50 * k, 50 * k), avatar);

    QFont pequena = Fuentes::textoFuerte((int)(11 * k));
    QFont grande = Fuentes::textoFuerte((int)(16 * k));
    p.setFont(pequena);
    p.setPen(QColor(199, 211, 154));
    p.drawText(QRectF(68 * k, 8 * k, width() - 76 * k, 18 * k), Qt::AlignLeft | Qt::AlignVCenter,
               invitado ? "SIN CUENTA (GUEST)" : "PERFIL ACTIVO");
    p.setFont(grande);
    p.setPen(QColor(239, 230, 214));
    QString texto = QFontMetrics(grande).elidedText(nombre, Qt::ElideRight, (int)(width() - 80 * k));
    p.drawText(QRectF(68 * k, 26 * k, width() - 76 * k, 28 * k), Qt::AlignLeft | Qt::AlignVCenter, texto);
}

void IconoPerfil::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton)
        emit pulsado();
}
