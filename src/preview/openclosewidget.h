#ifndef OPENCLOSEWIDGET_H
#define OPENCLOSEWIDGET_H

#include <QFrame>

#include "openclosebutton.h"

class OpenCloseWidget : public QFrame {
    Q_OBJECT

    public:
        explicit OpenCloseWidget(QWidget *parent = 0);
        ~OpenCloseWidget();

        void showFolder();
        void showGrid();
        void reset();

    public slots:
        void onCursorChange(QWidget *icon);

    private:
        OpenCloseButton *_flexbutton;
        OpenCloseButton *_leftbutton;
        OpenCloseButton *_closebutton;
};

#endif // OPENCLOSEWIDGET_H
