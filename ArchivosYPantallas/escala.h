#ifndef ESCALA_H
#define ESCALA_H

class QWidget;
class QLayout;

class Escala
{
public:
    static void aplicar(QWidget *raiz, double factor);

private:
    static void escalarWidget(QWidget *widget, double factor);
    static void escalarLayout(QLayout *layout, double factor);
};

#endif
