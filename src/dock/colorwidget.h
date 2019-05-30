#ifndef COLORWIDGET_H
#define COLORWIDGET_H

#include <QObject>

#include "kameaccordion/kameaccordion.h"
#include "kamedockwidget.h"

class ColorWidget : public QObject {
    Q_OBJECT

    public:
        explicit ColorWidget(QWidget *parent = 0);
        ~ColorWidget();

        KameAccordion *contents();
        void setDockWidget(KameDockWidget *widget);

    public slots:
        void onSwatchChanged(bool isEnabled);

    protected:
        int createGroup(KameAccordion *accordion, QString title, QString tooltip);
        QFrame *getContent(KameAccordion *accordion, int index);
        void addTopScreenColors();
        void addCursorColors();
        void addFolderColors();
        void addFileColors();
        void addArrowButtonColors();
        void addOpenColors();
        void addCloseColors();
        void addGameTextColors();
        void addBottomScreenColors();
        void addFolderViewColors();
        void addTopCornerButtonColors();
        void addBottomCornerButtonColors();
        void addDemoTextColors();

    private:
        KameAccordion *_accordion;
        KameDockWidget *_dockWidget;
};

#endif // COLORWIDGET_H
