#ifndef ESTILOVISUAL_H
#define ESTILOVISUAL_H
#include <QPainter>
#include <QPainterPath>
#include <QLinearGradient>
#include <QRadialGradient>
#include <QSettings>
#include <cmath>

namespace EstiloVisual {
inline int skin() { return qBound(0, QSettings("HelicopterRescue","HelicopterRescue").value("visual/skin",0).toInt(), 3); }
inline int fondo() { return qBound(0, QSettings("HelicopterRescue","HelicopterRescue").value("visual/fondo",0).toInt(), 4); }
inline QColor colorSkin(int i) {
    static const QColor colores[] = {QColor("#e88336"),QColor("#4f9992"),QColor("#c7d5e7"),QColor("#8f7be8")};
    return colores[qBound(0,i,3)];
}
inline QString estiloDialogo() {
    return "QDialog{background:#0c1824;color:#e5eff8;} QLabel{color:#c7d9e7;}"
           "QPushButton{background:#193346;color:#eef8ff;border:1px solid #385a6c;border-radius:8px;padding:11px 18px;font-weight:bold;}"
           "QPushButton:hover,QPushButton:focus{background:#245369;border-color:#65dece;}"
           "QPushButton:pressed{background:#327c80;} QPushButton:disabled{color:#667c88;}"
           "QLineEdit,QComboBox{background:#152d3d;color:#eef8ff;border:1px solid #426175;border-radius:7px;padding:9px;}"
           "QComboBox QAbstractItemView{background:#142c3b;color:white;selection-background-color:#24616a;}"
           "QSlider::groove:horizontal{height:6px;background:#243e51;border-radius:3px;}"
           "QSlider::sub-page:horizontal{background:#67d9cb;border-radius:3px;}"
           "QSlider::handle:horizontal{background:#e2fffa;width:17px;margin:-6px 0;border-radius:8px;}";
}
inline void paisaje(QPainter &p, const QRectF &r, int tema, double camara=0) {
    // Pintura procedural: sin archivos externos ni contenedores de entidades.
    static const char *superior[]={"#0d2038","#223d52","#101929","#4e3043"};
    static const char *inferior[]={"#386278","#8cb8af","#45526d","#e59462"};
    static const char *montana[]={"#1d364b","#365b57","#232e45","#63465a"};
    tema=qBound(1,tema,4)-1;
    p.save(); p.setRenderHint(QPainter::Antialiasing); p.translate(r.left(),r.top()); p.scale(r.width()/900.,r.height()/560.);
    QLinearGradient cielo(0,0,0,560); cielo.setColorAt(0,QColor(superior[tema])); cielo.setColorAt(1,QColor(inferior[tema]));
    p.fillRect(QRectF(0,0,900,560),cielo);
    if(tema==0 || tema==2) {
        p.setPen(Qt::NoPen);
        for(int i=0;i<70;i++){p.setBrush(QColor(213,235,255,50+(i*37)%140)); p.drawEllipse(QPointF((i*137+31)%900,(i*71+17)%250), i%7==0?1.4:0.7,i%7==0?1.4:0.7);}
    }
    QPointF sol(715,130); QRadialGradient halo(sol,145);
    QColor luz=tema==3?QColor("#ffd29b"):QColor("#d8f5ff");
    QColor a=luz;a.setAlpha(85); QColor b=luz;b.setAlpha(0);
    halo.setColorAt(0,a);halo.setColorAt(1,b);
    p.setBrush(halo);p.setPen(Qt::NoPen);p.drawEllipse(sol,145,145);
    p.setBrush(luz);p.drawEllipse(sol,tema==3?42:24,tema==3?42:24);
    for(int capa=0;capa<3;capa++){
        QPainterPath q;q.moveTo(0,560);
        for(int x=0;x<=900;x+=10) {double u=x+camara*(0.12+capa*0.13);double y=338+capa*53-64*std::abs(std::sin(u/(122.-capa*12)+capa))-24*std::sin(u/38.+capa);q.lineTo(x,y);}
        q.lineTo(900,560);q.closeSubpath(); QColor c(montana[tema]);c=c.darker(100+capa*30);p.fillPath(q,c);
    }
    if(tema==0 || tema==3){
        for(int i=-1;i<20;i++){double x=i*60-std::fmod(camara*.32,60.);int h=38+(i+21)*79%126;
            p.fillRect(QRectF(x,478-h,48,h+82),QColor(12,28,43,205));
            for(int j=0;j<h-15;j+=15)for(int k=0;k<3;k++)if((i+j+k+30)%4==0)p.fillRect(QRectF(x+7+k*12,486-h+j,4,6),QColor(240,194,126,105));}
    } else if(tema==1) {
        p.setBrush(QColor("#193e3b")); for(int i=0;i<33;i++){double x=i*30-std::fmod(camara*.45,30.); double y=430+(i*19)%42; QPainterPath t;t.moveTo(x,y-65);t.lineTo(x-15,y);t.lineTo(x+16,y);t.closeSubpath();p.drawPath(t);}
    } else {
        p.setPen(QPen(QColor(181,207,231,35),1));for(int i=0;i<100;i++){int x=(i*157+int(camara*.2))%920;int y=(i*89)%510;p.drawLine(x,y,x-10,y+29);}
    }
    QLinearGradient niebla(0,390,0,560);niebla.setColorAt(0,QColor(185,217,231,0));niebla.setColorAt(.4,QColor(185,217,231,30));niebla.setColorAt(1,QColor(12,25,38,120));p.fillRect(QRectF(0,390,900,170),niebla);
    p.restore();
}
}
#endif
