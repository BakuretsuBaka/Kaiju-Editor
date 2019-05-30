#ifndef COLORSWATCH_H
#define COLORSWATCH_H

#include <QAbstractButton>

#include "colorwidget.h"

class ColorSwatch : public QAbstractButton {
    Q_OBJECT
    public:
        explicit ColorSwatch(QWidget *parent = 0);
        ~ColorSwatch();

        void setColor(QColor value);
        QColor color();
        void setShowAlpha(bool value);
        void setColorWidget(ColorWidget *value);

    signals:
        void stateChanged(bool isEnabled);

    public slots:
        void selectColor();

    protected:
        void paintEvent(QPaintEvent *event);

    private:
        QColor _color;
        bool _showAlpha;
        ColorWidget *_colorWidget;
};

#endif // COLORSWATCH_H
