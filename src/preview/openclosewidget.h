#ifndef OPENCLOSEWIDGET_H
#define OPENCLOSEWIDGET_H

#include <QFrame>

#include "openclosebutton.h"

class OpenCloseWidget : public QFrame {
    Q_OBJECT

    public:
        explicit OpenCloseWidget(QWidget *parent = 0);
        ~OpenCloseWidget();

    private:
        OpenCloseButton *_flexbutton;
        OpenCloseButton *_leftbutton;
        OpenCloseButton *_closebutton;
};

#endif // OPENCLOSEWIDGET_H
