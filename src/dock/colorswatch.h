#ifndef COLORSWATCH_H
#define COLORSWATCH_H

#include <QAbstractButton>

#include "accordionwidget.h"

class ColorSwatch : public QAbstractButton {
    Q_OBJECT
    public:
        explicit ColorSwatch(QWidget *parent = 0);
        ~ColorSwatch();

        void setColor(QColor value);
        QColor color();
        void setShowAlpha(bool value);
        void setAccordionWidget(AccordionWidget *value);

    signals:
        void stateChanged(bool isEnabled);

    public slots:
        void selectColor();

    protected:
        void paintEvent(QPaintEvent *event);

    private:
        QColor _color;
        bool _showAlpha;
        AccordionWidget *_accordionwidget;
};

#endif // COLORSWATCH_H
