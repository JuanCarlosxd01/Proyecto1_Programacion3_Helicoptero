#ifndef ESTILOVISUAL_H
#define ESTILOVISUAL_H
#include <QPainter>
#include <QPainterPath>
#include <QLinearGradient>
#include <QRadialGradient>
#include <QSettings>
#include <QPixmap>
#include <cmath>

namespace EstiloVisual {
inline int skin()
{
    return qBound(0, QSettings("HelicopterRescue", "HelicopterRescue").value("visual/skin", 0).toInt(), 3);
}
inline int fondo()
{
    return qBound(0, QSettings("HelicopterRescue", "HelicopterRescue").value("visual/fondo", 0).toInt(), 4);
}
inline QColor colorSkin(int i)
{
    static const QColor colores[] = {QColor("#e88336"), QColor("#4f9992"), QColor("#c7d5e7"),
                                     QColor("#8f7be8")};
    return colores[qBound(0, i, 3)];
}
inline QString estiloDialogo()
{
    return "QDialog{background:#0c1824;color:#e5eff8;} QLabel{color:#c7d9e7;}"
           "QPushButton{background:#193346;color:#eef8ff;border:1px solid "
           "#385a6c;border-radius:8px;padding:11px 18px;font-weight:bold;}"
           "QPushButton:hover,QPushButton:focus{background:#245369;border-color:#65dece;}"
           "QPushButton:pressed{background:#327c80;} QPushButton:disabled{color:#667c88;}"
           "QLineEdit,QComboBox{background:#152d3d;color:#eef8ff;border:1px solid "
           "#426175;border-radius:7px;padding:9px;}"
           "QComboBox QAbstractItemView{background:#142c3b;color:white;selection-background-color:#24616a;}"
           "QSlider::groove:horizontal{height:6px;background:#243e51;border-radius:3px;}"
           "QSlider::sub-page:horizontal{background:#67d9cb;border-radius:3px;}"
           "QSlider::handle:horizontal{background:#e2fffa;width:17px;margin:-6px 0;border-radius:8px;}";
}
inline double modulo(double valor, double divisor)
{
    double r = std::fmod(valor, divisor);
    if (r < 0)
        r = r + divisor;
    return r;
}
inline void pintarCielo(QPainter &p, int tema)
{
    static const char *superior[] = {"#0d2038", "#223d52", "#101929", "#4e3043"};
    static const char *inferior[] = {"#386278", "#8cb8af", "#45526d", "#e59462"};
    p.setRenderHint(QPainter::Antialiasing);
    QLinearGradient cielo(0, 0, 0, 560);
    cielo.setColorAt(0, QColor(superior[tema]));
    cielo.setColorAt(1, QColor(inferior[tema]));
    p.fillRect(QRectF(0, 0, 900, 560), cielo);
    if (tema == 0 || tema == 2) {
        p.setPen(Qt::NoPen);
        for (int i = 0; i < 70; i++) {
            p.setBrush(QColor(213, 235, 255, 50 + (i * 37) % 140));
            p.drawEllipse(QPointF((i * 137 + 31) % 900, (i * 71 + 17) % 250), i % 7 == 0 ? 1.4 : 0.7,
                          i % 7 == 0 ? 1.4 : 0.7);
        }
    }
    QPointF sol(715, 130);
    QRadialGradient halo(sol, 145);
    QColor luz = tema == 3 ? QColor("#ffd29b") : QColor("#d8f5ff");
    QColor a = luz;
    a.setAlpha(85);
    QColor b = luz;
    b.setAlpha(0);
    halo.setColorAt(0, a);
    halo.setColorAt(1, b);
    p.setBrush(halo);
    p.setPen(Qt::NoPen);
    p.drawEllipse(sol, 145, 145);
    p.setBrush(luz);
    p.drawEllipse(sol, tema == 3 ? 42 : 24, tema == 3 ? 42 : 24);
}
inline void paisaje(QPainter &p, const QRectF &r, int tema, double camara = 0)
{
    static const char *montana[] = {"#1d364b", "#365b57", "#232e45", "#63465a"};
    static QPixmap cieloGuardado;
    static int temaGuardado = -1;
    tema = qBound(1, tema, 4) - 1;
    p.save();
    p.translate(r.left(), r.top());
    p.scale(r.width() / 900., r.height() / 560.);

    double escala = p.deviceTransform().m11();
    QSize tamano(qMax(1, int(900 * escala)), qMax(1, int(560 * escala)));
    if (temaGuardado != tema || cieloGuardado.size() != tamano) {
        cieloGuardado = QPixmap(tamano);
        QPainter pc(&cieloGuardado);
        pc.scale(tamano.width() / 900.0, tamano.height() / 560.0);
        pintarCielo(pc, tema);
        pc.end();
        temaGuardado = tema;
    }
    p.drawPixmap(QRectF(0, 0, 900, 560), cieloGuardado, QRectF(cieloGuardado.rect()));

    p.setRenderHint(QPainter::Antialiasing);
    p.setPen(Qt::NoPen);
    for (int capa = 0; capa < 3; capa++) {
        double desplazamiento = camara * (0.12 + capa * 0.13);
        double inicio = std::floor(desplazamiento / 10.0) * 10.0;
        QPainterPath q;
        q.moveTo(-10, 560);
        for (double u = inicio - 10; u <= inicio + 920; u += 10) {
            double x = u - desplazamiento;
            double y = 338 + capa * 53 - 64 * std::abs(std::sin(u / (122. - capa * 12) + capa))
                       - 24 * std::sin(u / 38. + capa);
            q.lineTo(x, y);
        }
        q.lineTo(910, 560);
        q.closeSubpath();
        QColor c(montana[tema]);
        c = c.darker(100 + capa * 30);
        p.fillPath(q, c);
    }
    if (tema == 0 || tema == 3) {
        double desplazamiento = camara * .32;
        int primero = (int)std::floor(desplazamiento / 60.0);
        double corrimiento = modulo(desplazamiento, 60.0);
        for (int i = -1; i < 17; i++) {
            int lugar = primero + i;
            double x = i * 60 - corrimiento;
            int h = 38 + (int)modulo(lugar * 79.0 + 1659.0, 126.0);
            p.fillRect(QRectF(x, 478 - h, 48, h + 82), QColor(12, 28, 43, 205));
            for (int j = 0; j < h - 15; j += 15)
                for (int k = 0; k < 3; k++)
                    if ((int)modulo(lugar + j + k + 30.0, 4.0) == 0)
                        p.fillRect(QRectF(x + 7 + k * 12, 486 - h + j, 4, 6), QColor(240, 194, 126, 105));
        }
    } else if (tema == 1) {
        double desplazamiento = camara * .45;
        int primero = (int)std::floor(desplazamiento / 30.0);
        double corrimiento = modulo(desplazamiento, 30.0);
        p.setBrush(QColor("#193e3b"));
        for (int i = -1; i < 32; i++) {
            int lugar = primero + i;
            double x = i * 30 - corrimiento;
            double y = 430 + modulo(lugar * 19.0, 42.0);
            QPainterPath t;
            t.moveTo(x, y - 65);
            t.lineTo(x - 15, y);
            t.lineTo(x + 16, y);
            t.closeSubpath();
            p.drawPath(t);
        }
    } else {
        p.setPen(QPen(QColor(181, 207, 231, 35), 1));
        for (int i = 0; i < 100; i++) {
            double x = modulo(i * 157 - camara * .2, 920.0);
            int y = (i * 89) % 510;
            p.drawLine(QPointF(x, y), QPointF(x - 10, y + 29));
        }
    }
    QLinearGradient niebla(0, 390, 0, 560);
    niebla.setColorAt(0, QColor(185, 217, 231, 0));
    niebla.setColorAt(.4, QColor(185, 217, 231, 30));
    niebla.setColorAt(1, QColor(12, 25, 38, 120));
    p.fillRect(QRectF(0, 390, 900, 170), niebla);
    p.restore();
}
}
#endif
