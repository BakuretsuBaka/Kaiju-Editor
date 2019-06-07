#ifndef SWATCHWIDGET_H
#define SWATCHWIDGET_H

#include <QWidget>
#include <QLabel>

#include "colorswatch.h"
#include "accordionwidget.h"

class SwatchWidget : public QWidget {
    Q_OBJECT
    public:
        explicit SwatchWidget(QWidget *parent = 0);
        ~SwatchWidget();

        void setTitle(QString value);
        QColor color();

        void setShowAlpha(bool value);
        void setAccordionWidget(AccordionWidget *value);
        ColorSwatch *swatch();

    private:
        ColorSwatch *_swatch;
        QLabel *_title;
};

#endif // SWATCHWIDGET_H
