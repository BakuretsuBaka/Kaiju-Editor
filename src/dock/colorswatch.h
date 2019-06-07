#ifndef COLORSWATCH_H
#define COLORSWATCH_H

#include <QAbstractButton>
#include "QtColorWidgets/color_dialog.hpp"

#include "accordionwidget.h"

using namespace color_widgets;

class ColorSwatch : public QAbstractButton {
    Q_OBJECT
    public:
        explicit ColorSwatch(QWidget *parent = 0);
        ~ColorSwatch();

        void setColor(QColor value);
        QColor color();
        void setShowAlpha(bool value);
        void setAccordionWidget(AccordionWidget *value);
        ColorDialog *dialog();

    signals:
        void stateChanged(bool isEnabled);

    public slots:
        void selectColor();
        void colorSelected(QColor color);
        void dialogCleanup(int result);

    protected:
        void paintEvent(QPaintEvent *event);

    private:
        QColor _color;
        bool _showAlpha;
        AccordionWidget *_accordionwidget;
        ColorDialog *_dialog;
};

#endif // COLORSWATCH_H
