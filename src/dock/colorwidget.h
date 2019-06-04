#ifndef COLORWIDGET_H
#define COLORWIDGET_H

#include "accordionwidget.h"

class ColorWidget : public AccordionWidget {
    Q_OBJECT

    public:
        explicit ColorWidget(QWidget *parent = 0);
        ~ColorWidget();

    protected:
        void addCursorColors();
        void addFolderColors();
        void addFileColors();
        void addArrowButtonColors();
        void addOpenColors();
        void addCloseColors();
        void addGameTextColors();
        void addFolderViewColors();
        void addTopCornerButtonColors();
        void addBottomCornerButtonColors();
        void addDemoTextColors();
};

#endif // COLORWIDGET_H
