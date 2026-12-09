#include "opcionmenu.h"
#include "fuentes.h"
#include "paleta.h"
#include <QPainter>
#include <QLinearGradient>
#include <QKeyEvent>
#include <QFontMetrics>

OpcionMenu::OpcionMenu(const QString &texto, QWidget *parent) : QAbstractButton(parent)
{
    setText(texto);
    setFont(Fuentes::textoFuerte(17));
    setCursor(Qt::PointingHandCursor);
    setFocusPolicy(Qt::StrongFocus);
    setAttribute(Qt::WA_Hover);
}

double OpcionMenu::escala() const
{
    double k = font().pixelSize() / 17.0;
    if (k < 1)
        k = 1;
    return k;
}

QSize OpcionMenu::sizeHint() const
{
    QFontMetrics fm(font());
    double k = escala();
    return QSize(qMax((int)(345 * k), (int)((SANGRIA + 28) * k) + fm.horizontalAdvance(text())),
                 qMax((int)(44 * k), fm.height() + (int)(14 * k)));
}

void OpcionMenu::enterEvent(QEnterEvent *event)
{
    QAbstractButton::enterEvent(event);
    setFocus(Qt::MouseFocusReason);
}

void OpcionMenu::focusInEvent(QFocusEvent *event)
{
    QAbstractButton::focusInEvent(event);
    update();
    emit enfocada();
}

void OpcionMenu::focusOutEvent(QFocusEvent *event)
{
    QAbstractButton::focusOutEvent(event);
    update();
}

void OpcionMenu::keyPressEvent(QKeyEvent *event)
{
    switch (event->key()) {
        case Qt::Key_Return:
        case Qt::Key_Enter:
        case Qt::Key_Space:
            animateClick();
            break;
        case Qt::Key_Down:
            focusNextChild();
            break;
        case Qt::Key_Up:
            focusPreviousChild();
            break;
        default:
            QAbstractButton::keyPressEvent(event);
    }
}

void OpcionMenu::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    p.setRenderHint(QPainter::TextAntialiasing);

    const bool activa = hasFocus() || underMouse();
    QRectF r = rect().adjusted(2, 2, -2, -2);
    QLinearGradient g(r.topLeft(), r.bottomRight());
    g.setColorAt(0, activa ? QColor("#226479") : QColor("#173245"));
    g.setColorAt(1, activa ? QColor("#174755") : QColor("#102536"));
    p.setPen(QPen(activa ? QColor("#70e6d0") : QColor("#36586b"), 1));
    p.setBrush(isDown() ? QBrush(QColor("#2b847d")) : QBrush(g));
    p.drawRoundedRect(r, 8, 8);
    p.setPen(Qt::NoPen);
    p.setBrush(activa ? QColor("#76e9d2") : QColor("#64869b"));
    double k = escala();
    p.drawRoundedRect(QRectF(15 * k, r.center().y() - 8 * k, 4 * k, 16 * k), 2, 2);
    p.setFont(font());
    p.setPen(QColor("#e9f5fc"));
    p.drawText(rect().adjusted((int)(32 * k), 0, (int)(-27 * k), 0), Qt::AlignVCenter | Qt::AlignLeft,
               text());
    p.setPen(QPen(activa ? QColor("#b4fff2") : QColor("#658798"), 2 * k));
    double x = width() - 18 * k;
    double y = height() / 2.0;
    p.drawLine(QPointF(x - 4 * k, y - 4 * k), QPointF(x, y));
    p.drawLine(QPointF(x, y), QPointF(x - 4 * k, y + 4 * k));
}
